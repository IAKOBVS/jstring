#!/usr/bin/env python3
"""Python build driver for jstring.

Usage:
    python3 build.py build [targets...]
    python3 build.py test [options] [TEST...]
    python3 build.py all
    python3 build.py spec-check
"""

from __future__ import annotations

import argparse
import os
import re
import shlex
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from dataclasses import dataclass
from pathlib import Path
from typing import Callable, Final, Iterable, Sequence, cast

ROOT: Final = Path(__file__).resolve().parent
DEFAULT_BUILD: Final = ROOT / "build"
NINJA_FILE: Final = ROOT / "build.ninja"
PARSER_SRC: Final = (
    ROOT / "scripts/parser/util.c",
    ROOT / "scripts/parser/parser.c",
    ROOT / "scripts/parser/emit.c",
    ROOT / "scripts/parser/main.c",
    ROOT / "scripts/parser/jstrgen.h",
)
TEST_REG_HDR: Final = ROOT / "scripts/test-registry.h"
TEST_REG_SRC: Final = ROOT / "scripts/test-registry.c"
TEST_ROOT: Final = ROOT / "test"
TEST_INCLUDE: Final = TEST_ROOT / "include"
UNIT_ROOT: Final = TEST_ROOT / "unit"
INTEGRATION_ROOT: Final = TEST_ROOT / "integration"
SUPPORT_ROOT: Final = TEST_ROOT / "support"
FUZZ_SRC: Final = SUPPORT_ROOT / "fuzz-regex.c"
DIFF_SRC: Final = (
    INTEGRATION_ROOT / "simd_nosimd_differential/jstr/main.c"
)
EXCLUDED_TESTS: Final = frozenset({DIFF_SRC})
SKIP_WRAPPERS: Final = frozenset(
    {
        ROOT / "include/struct.h",
        ROOT / "include/macros.h",
        ROOT / "include/macros-arch.h",
        ROOT / "include/macros-os.h",
        ROOT / "include/pointer-arith.h",
        ROOT / "include/config.h",
        ROOT / "include/jstr.h",
    }
)
CBASE: Final = "-std=c99 -Wall -Wextra -Wpedantic -Wsign-conversion -fPIC -MMD -MP -D_XOPEN_SOURCE=700"
TEST_VARIANTS: Final = (
    ("v0", "", "fast"),
    ("v1", "-march=native", "fast -march=native"),
    ("v2", "-DJSTR_TEST_SLOW=1", "slow"),
    ("v3", "-DJSTR_TEST_SLOW=1 -march=native", "slow -march=native"),
)
UBSAN_SKIP: Final = "-fno-sanitize=object-size,alignment"
SAN_FLAGS: Final = {
    "asan": "-fsanitize=address,undefined " + UBSAN_SKIP + " -fno-sanitize-recover=all -fno-omit-frame-pointer",
    "tsan": "-fsanitize=thread,undefined " + UBSAN_SKIP + " -fno-sanitize-recover=all -fno-omit-frame-pointer",
}
COVERAGE_CFLAGS: Final = (
    "-O0 -g -fno-inline -fno-default-inline -fPIC --coverage -std=c99 "
    "-Wall -Wextra -Wpedantic -Wsign-conversion -D_XOPEN_SOURCE=700 "
    "-DENABLE_ASSERTS -U__SSE2__ -U__AVX2__ -U__AVX512BW__"
)
BUILD_DEFAULT_TARGETS: Final[list[str]] = ["lib"]


class BuildError(Exception):
    pass


class CliArgs:
    def __init__(self, values: dict[str, object]) -> None:
        self.values = values

    @classmethod
    def from_namespace(cls, ns: argparse.Namespace) -> CliArgs:
        return cls(cast(dict[str, object], vars(ns)))

    def string(self, key: str) -> str:
        value = self.values[key]
        if not isinstance(value, str):
            raise TypeError("expected string for %s" % key)
        return value

    def optional_string(self, key: str) -> str | None:
        value = self.values[key]
        if value is None:
            return None
        if not isinstance(value, str):
            raise TypeError("expected optional string for %s" % key)
        return value

    def integer(self, key: str) -> int:
        value = self.values[key]
        if type(value) is not int:
            raise TypeError("expected integer for %s" % key)
        return value

    def boolean(self, key: str) -> bool:
        value = self.values[key]
        if type(value) is not bool:
            raise TypeError("expected boolean for %s" % key)
        return value

    def strings(self, key: str) -> list[str]:
        value = self.values[key]
        if not isinstance(value, list):
            raise TypeError("expected list for %s" % key)
        result: list[str] = []
        for item in cast(list[object], value):
            if not isinstance(item, str):
                raise TypeError("expected string list for %s" % key)
            result.append(item)
        return result


@dataclass(frozen=True)
class BuildConfig:
    name: str
    prefix: str
    build: Path
    lib_cflags: str
    ldflags: str
    test_sanitize: str


@dataclass
class TestRecord:
    binary: Path
    base: str
    key: str
    variant: str
    label: str
    libdir: Path
    logdir: Path
    timeout: int
    verbose: bool


def compiler() -> str:
    cc = os.environ.get("CC", "cc")
    ccache = os.environ.get("CCACHE", None)
    if ccache is None:
        found = shutil.which("ccache")
        ccache = found or ""
    if ccache and shutil.which(ccache):
        return f"{shutil.which(ccache)} {cc}"
    return cc


def user_cflags() -> str:
    value = os.environ.get("CFLAGS", "-O2").strip()
    return value or "-O2"


def join_tokens(text: str) -> str:
    escaped = text.replace("$", "$$")
    return shlex.join(shlex.split(escaped)) if escaped.strip() else ""


def shq(text: Path | str) -> str:
    return shlex.quote(str(text).replace("$", "$$"))


def np(path: Path | str) -> str:
    text = str(path)
    if "$" in text or "\n" in text or "\r" in text:
        raise BuildError(f"unsupported character in path: {text!r}")
    return text.replace(":", "$:")


def rel_to(path: Path, root: Path, suffix: str) -> str:
    rel = path.relative_to(root)
    text = str(rel)
    if not text.endswith(suffix):
        raise BuildError(f"unexpected source path: {path}")
    return text[: -len(suffix)]


def testrel(src: Path) -> str:
    return rel_to(src, TEST_ROOT, ".c")


def testkey(src: Path) -> str:
    return testrel(src).replace(os.sep, "_")


def testgroup(src: Path) -> str:
    parts = testrel(src).split(os.sep)
    return "_".join(parts[1:-2]) if len(parts) > 3 else "root"


def testentry(key: str) -> str:
    return "jstr_test_%s_main" % key.replace("-", "_")


def gen_path(hdr: Path, hdrgen: Path) -> Path:
    return hdrgen / hdr.relative_to(ROOT / "include")


@dataclass(frozen=True)
class Sources:
    compiles: tuple[Path, ...]
    gen_csrc: tuple[Path, ...]
    objs: tuple[Path, ...]
    macro_hdrs: tuple[Path, ...]
    int_hdrs: tuple[Path, ...]
    musl_hdrs: tuple[Path, ...]
    reg_hdrs: tuple[Path, ...]
    all_hdrs: tuple[Path, ...]
    testsrc: tuple[Path, ...]
    groups: tuple[str, ...]
    fuzz_tests: frozenset[Path]
    test_argv: frozenset[Path]


def discover() -> Sources:
    include = ROOT / "include"
    top = sorted(include.glob("*.h"))
    compiles = tuple(h for h in top if h not in SKIP_WRAPPERS)
    macro = tuple(sorted(include.glob("macros*.h")))
    internal = tuple(sorted((include / "internal").glob("*.h")))
    musl = tuple(sorted((include / "internal/musl").glob("*.h")))
    macro_set = frozenset(macro)
    regular = tuple(h for h in top if h not in macro_set)
    all_hdrs = macro + internal + musl + regular
    testsrc = tuple(
        sorted(
            p
            for p in [*UNIT_ROOT.rglob("*.c"), *INTEGRATION_ROOT.rglob("*.c")]
            if p not in EXCLUDED_TESTS
        )
    )
    groups = tuple(sorted({testgroup(p) for p in testsrc}))
    fuzz_tests: set[Path] = set()
    test_argv: set[Path] = set()
    for src in testsrc:
        text = src.read_text(encoding="utf-8", errors="replace")
        if "fuzz-regex.h" in text:
            fuzz_tests.add(src)
        if re.search(r"main.int argc", text):
            test_argv.add(src)
    return Sources(
        compiles=compiles,
        gen_csrc=tuple(DEFAULT_BUILD / "src" / (h.stem + ".c") for h in compiles),
        objs=tuple(DEFAULT_BUILD / "obj" / (h.stem + ".o") for h in compiles),
        macro_hdrs=macro,
        int_hdrs=internal,
        musl_hdrs=musl,
        reg_hdrs=regular,
        all_hdrs=all_hdrs,
        testsrc=testsrc,
        groups=groups,
        fuzz_tests=frozenset(fuzz_tests),
        test_argv=frozenset(test_argv),
    )


def make_dirs(paths: Iterable[Path]) -> None:
    for path in set(paths):
        path.mkdir(parents=True, exist_ok=True)


def emit_rules(
    w: Callable[[str], None],
    cfg: BuildConfig,
    src: Sources,
    cc: str,
    with_tests: bool,
) -> None:
    p = cfg.prefix
    hdrgen = cfg.build / "include/jstr"
    w(f"rule {p}cc_lib")
    w(
        "  command = %s %s -DJSTR_IMPLEMENTATION=1 -MF $out.d -c $in -o $out"
        % (join_tokens(cc), join_tokens(cfg.lib_cflags))
    )
    w("  depfile = $out.d")
    w("  deps = gcc")
    w("")
    w(f"rule {p}ld_lib")
    ldflags = join_tokens(cfg.ldflags)
    prefix = join_tokens(cc) + (" " + ldflags if ldflags else "")
    w("  command = %s -shared -Wl,-soname,libjstr.so -flto -o $out $in" % prefix)
    w("")
    w(f"rule {p}parser")
    w(
        "  command = %s -std=c99 -O2 -Wall -Wextra -Wpedantic "
        "-Wsign-conversion -o $out $in" % join_tokens(cc)
    )
    w("")
    w(f"rule {p}gen_ns")
    w("  command = %s namespace $in > $out" % shq(cfg.build / "bin/jstrgen"))
    w("")
    w(f"rule {p}gen_reg")
    w(
        "  command = %s gen-func $in | %s namespace > $out"
        % (shq(cfg.build / "bin/jstrgen"), shq(cfg.build / "bin/jstrgen"))
    )
    w("")
    w(f"rule {p}gen_src")
    w(
        '  command = printf \'#define JSTR_IMPLEMENTATION 1\\n'
        '#include "../../include/%s"\\n\' "$$(basename $in)" > $out'
    )
    w("")
    w(f"rule {p}setup")
    w("  command = scripts/setup && touch $out")
    w("")
    if not with_tests:
        return
    test_base = (
        "-std=c99 -Wall -Wextra -Wno-unused-result -O2 -g "
        + cfg.test_sanitize
        + " -D_XOPEN_SOURCE=700 -DENABLE_ASSERTS"
    )
    test_iquote = "-iquote %s -iquote %s" % (hdrgen, TEST_INCLUDE)
    for name, flags, _ in TEST_VARIANTS:
        tv = flags.replace("$", "$$")
        for rule, decl in (
            (f"{p}cc_test_{name}", "-DJSTR_DECL_ONLY -include %s %s" % (hdrgen / "jstr.h", test_iquote)),
            (f"{p}cc_test_impl_{name}", "-DJSTR_IMPLEMENTATION=1 -include %s %s" % (hdrgen / "jstr.h", test_iquote)),
        ):
            w(f"rule {rule}")
            w(
                "  command = %s %s %s %s -MMD -MP -MF $out.d -c $in -o $out"
                % (join_tokens(cc), join_tokens(test_base), tv, join_tokens(decl))
            )
            w("  depfile = $out.d")
            w("  deps = gcc")
            w("")
        for rule, decl in (
            (f"{p}cc_suite_test_{name}", "-DJSTR_DECL_ONLY"),
            (f"{p}cc_suite_test_impl_{name}", "-DJSTR_IMPLEMENTATION=1"),
        ):
            w(f"rule {rule}")
            w(
                "  command = %s %s %s %s %s -include %s -Dmain=$test_entry "
                "-DJSTR_TEST_ENTRY=$test_entry "
                '-DJSTR_TEST_KEY=\\"$test_key\\" -DJSTR_TEST_ARGV=$test_argv '
                "-MMD -MP -MF $out.d -c $in -o $out"
                % (
                    join_tokens(cc),
                    join_tokens(test_base),
                    tv,
                    join_tokens(decl),
                    join_tokens("-include %s %s" % (hdrgen / "jstr.h", test_iquote)),
                    shq(TEST_REG_HDR),
                )
            )
            w("  depfile = $out.d")
            w("  deps = gcc")
            w("")
        w(f"rule {p}cc_reg_{name}")
        w(
            "  command = %s %s %s -MMD -MP -MF $out.d -c $in -o $out"
            % (join_tokens(cc), join_tokens(test_base), tv)
        )
        w("  depfile = $out.d")
        w("  deps = gcc")
        w("")
        w(f"rule {p}ld_test_{name}")
        w(
            "  command = %s %s %s $in -L%s -Wl,-rpath,%s -ljstr -o $out"
            % (
                join_tokens(cc),
                join_tokens(test_base),
                tv,
                shq(cfg.build / "lib"),
                shq(cfg.build / "lib"),
            )
        )
        w("")
        w(f"rule {p}ld_test_impl_{name}")
        w(
            "  command = %s %s %s $in -Wl,--allow-multiple-definition -L%s -Wl,-rpath,%s -ljstr -o $out"
            % (
                join_tokens(cc),
                join_tokens(test_base),
                tv,
                shq(cfg.build / "lib"),
                shq(cfg.build / "lib"),
            )
        )
        w("")


def emit_config(
    w: Callable[[str], None],
    cfg: BuildConfig,
    src: Sources,
    cc: str,
    with_tests: bool,
) -> None:
    p = cfg.prefix
    build = cfg.build
    hdrgen = build / "include/jstr"
    objdir = build / "obj"
    srcgen = build / "src"
    libdir = build / "lib"
    bindir = build / "bin"
    test_objdir = build / "test-obj"
    test_bindir = build / "test-bin"
    lib = libdir / "libjstr.so"
    parser = bindir / "jstrgen"
    stamp = build / ".setup-stamp"

    emit_rules(w, cfg, src, cc, with_tests)

    make_dirs(
        [
            objdir,
            libdir,
            srcgen,
            hdrgen,
            bindir,
            test_objdir,
            test_bindir,
            *[p.parent for p in src.gen_csrc],
            *[p.parent for p in src.objs],
            *[gen_path(h, hdrgen).parent for h in src.all_hdrs],
        ]
    )

    w("build %s: %sparser %s" % (np(parser), p, " ".join(np(x) for x in PARSER_SRC)))
    w(
        "build %s: %ssetup %s %s %s"
        % (
            np(stamp),
            p,
            np(ROOT / "include/macros.h"),
            np(ROOT / "include/macros-arch.h"),
            np(ROOT / "include/macros-os.h"),
        )
    )
    w("")

    for hdr in src.compiles:
        w("build %s: %sgen_src %s" % (np(srcgen / (hdr.stem + ".c")), p, np(hdr)))

    objs: list[Path] = []
    for hdr in src.compiles:
        csrc = srcgen / (hdr.stem + ".c")
        obj = objdir / (hdr.stem + ".o")
        w("build %s: %scc_lib %s | %s" % (np(obj), p, np(csrc), np(stamp)))
        objs.append(obj)
    w("")

    for hdr in src.macro_hdrs + src.int_hdrs + src.musl_hdrs:
        w(
            "build %s: %sgen_ns %s | %s"
            % (np(gen_path(hdr, hdrgen)), p, np(hdr), np(parser))
        )
    for hdr in src.reg_hdrs:
        w(
            "build %s: %sgen_reg %s | %s"
            % (np(gen_path(hdr, hdrgen)), p, np(hdr), np(parser))
        )
    w("")

    all_gens = [gen_path(h, hdrgen) for h in src.all_hdrs]
    w("build %s: %sld_lib %s" % (np(lib), p, " ".join(np(o) for o in objs)))
    w("")
    w(f"build {cfg.name}: phony %s" % " ".join(np(g) for g in [*all_gens, lib]))

    if not with_tests:
        return

    testbins: list[str] = []
    suite_members: dict[str, list[Path]] = {g: [] for g in src.groups}
    for test_src in src.testsrc:
        key = testkey(test_src)
        group = testgroup(test_src)
        suite_members[group].append(test_src)
        rule = "cc_suite_test_impl" if group == "impl" else "cc_suite_test"
        for name, _, _ in TEST_VARIANTS:
            obj = test_objdir / f"{key}_{name}.o"
            jstrh = hdrgen / "jstr.h"
            w(
                "build %s: %s%s_%s %s | %s %s || %s"
                % (
                    np(obj),
                    p,
                    rule,
                    name,
                    np(test_src),
                    np(jstrh),
                    np(TEST_REG_HDR),
                    " ".join(np(g) for g in all_gens),
                )
            )
            w("  test_entry = %s" % testentry(key))
            w("  test_key = %s" % key)
            w("  test_argv = %d" % (1 if test_src in src.test_argv else 0))

    for name, _, _ in TEST_VARIANTS:
        w(
            "build %s: %scc_reg_%s %s"
            % (np(test_objdir / f"test-registry_{name}.o"), p, name, np(TEST_REG_SRC))
        )
        w(
            "build %s: %scc_test_%s %s | %s || %s"
            % (
                np(test_objdir / f"fuzz-regex_{name}.o"),
                p,
                name,
                np(FUZZ_SRC),
                np(hdrgen / "jstr.h"),
                " ".join(np(g) for g in all_gens),
            )
        )

    for group in src.groups:
        for name, _, _ in TEST_VARIANTS:
            inputs = [
                np(test_objdir / f"{testkey(test_src)}_{name}.o")
                for test_src in suite_members[group]
            ]
            inputs.append(np(test_objdir / f"test-registry_{name}.o"))
            if any(t in src.fuzz_tests for t in suite_members[group]):
                inputs.append(np(test_objdir / f"fuzz-regex_{name}.o"))
            binp = test_bindir / f"{group}_{name}"
            ld_rule = "ld_test_impl" if group == "impl" else "ld_test"
            w(
                "build %s: %s%s_%s %s || %s"
                % (np(binp), p, ld_rule, name, " ".join(inputs), np(lib))
            )
            testbins.append(np(binp))

    w("")
    testbuild_name = "testbuild" if not p else p.rstrip("_") + "-testbuild"
    w(f"build {testbuild_name}: phony %s" % " ".join(testbins))
    for name, _, _ in TEST_VARIANTS:
        variant_bins = [b for b in testbins if b.endswith("_" + name)]
        w(f"build {testbuild_name}-{name}: phony %s" % " ".join(variant_bins))


def emit_nosimd(w: Callable[[str], None], src: Sources, cc: str) -> None:
    build = ROOT / "build-nosimd"
    hdrgen = build / "include/jstr"
    objdir = build / "obj"
    srcgen = build / "src"
    libdir = build / "lib"
    parser = DEFAULT_BUILD / "bin/jstrgen"
    lib = libdir / "libjstr.so"
    make_dirs([hdrgen, objdir, srcgen, libdir, *(gen_path(h, hdrgen).parent for h in src.all_hdrs)])
    w("rule nosimd_cc_lib")
    w(
        "  command = %s %s -DJSTR_IMPLEMENTATION=1 -MMD -MP -MF $out.d -c $in -o $out"
        % (join_tokens(cc), join_tokens(COVERAGE_CFLAGS))
    )
    w("  depfile = $out.d")
    w("  deps = gcc")
    w("")
    w("rule nosimd_ld_lib")
    w("  command = %s --coverage -shared -Wl,-soname,libjstr.so -o $out $in" % join_tokens(cc))
    w("")
    for hdr in src.all_hdrs:
        target = gen_path(hdr, hdrgen)
        rule = "gen_reg" if hdr in src.reg_hdrs else "gen_ns"
        w("build %s: %s %s | %s" % (np(target), rule, np(hdr), np(parser)))
    objs: list[Path] = []
    for hdr in src.compiles:
        csrc = srcgen / (hdr.stem + ".c")
        obj = objdir / (hdr.stem + ".o")
        w("build %s: gen_src %s" % (np(csrc), np(hdr)))
        w("build %s: nosimd_cc_lib %s" % (np(obj), np(csrc)))
        objs.append(obj)
    w("build %s: nosimd_ld_lib %s" % (np(lib), " ".join(np(o) for o in objs)))
    w("")
    w("build nosimd-lib: phony %s" % np(lib))


def emit_analyzer(w: Callable[[str], None], src: Sources, cc: str) -> None:
    cfg = BuildConfig(
        name="analyzer-lib",
        prefix="analyzer_",
        build=ROOT / "build-analyzer",
        lib_cflags=user_cflags() + " -fanalyzer " + CBASE,
        ldflags="",
        test_sanitize="",
    )
    emit_config(w, cfg, src, cc, False)


def emit_differential(w: Callable[[str], None], src: Sources, cc: str) -> None:
    outdir = DEFAULT_BUILD / "simd-differential"
    make_dirs([outdir])
    configs = (
        ("simd", DEFAULT_BUILD),
        ("nosimd", ROOT / "build-nosimd"),
    )
    targets: list[str] = []
    for name, build in configs:
        hdrgen = build / "include/jstr"
        libdir = build / "lib"
        w(f"rule diff_{name}_cc")
        w(
            "  command = %s -std=c99 -O2 -Wall -Wextra -D_XOPEN_SOURCE=700 "
            "-DJSTR_DECL_ONLY -include %s -iquote %s $in -L%s -Wl,-rpath,%s -ljstr -o $out"
            % (
                join_tokens(cc),
                shq(hdrgen / "jstr.h"),
                shq(hdrgen),
                shq(libdir),
                shq(libdir),
            )
        )
        w("")
        exe = outdir / f"driver-{name}"
        w(
            "build %s: diff_%s_cc %s || %s"
            % (np(exe), name, np(DIFF_SRC), "nosimd-lib" if name == "nosimd" else "lib")
        )
        targets.append(np(exe))
    w("")
    w("build simd-diff: phony %s" % " ".join(targets))


def generate(output: Path = NINJA_FILE) -> None:
    src = discover()
    cc = compiler()
    san_flags = SAN_FLAGS["asan"]
    tsan_flags = SAN_FLAGS["tsan"]
    configs = (
        BuildConfig("lib", "", DEFAULT_BUILD, user_cflags() + " " + CBASE, "", os.environ.get("TEST_SANITIZE", "-fsanitize=address")),
        BuildConfig(
            "asan-lib",
            "asan_",
            ROOT / "build-asan-ubsan",
            "-O1 -g -fno-omit-frame-pointer " + san_flags + " " + CBASE + " -DENABLE_ASSERTS",
            san_flags,
            san_flags,
        ),
        BuildConfig(
            "tsan-lib",
            "tsan_",
            ROOT / "build-tsan-ubsan",
            "-O1 -g -fno-omit-frame-pointer " + tsan_flags + " " + CBASE + " -DENABLE_ASSERTS",
            tsan_flags,
            tsan_flags,
        ),
    )
    out: list[str] = []
    w: Callable[[str], None] = out.append
    w("ninja_required_version = 1.7")
    w("")
    for cfg in configs:
        emit_config(w, cfg, src, cc, True)
    emit_nosimd(w, src, cc)
    emit_analyzer(w, src, cc)
    emit_differential(w, src, cc)
    w("rule spec_check_rule")
    w("  command = python3 docs/spec_check.py && touch $out")
    w("")
    w("rule doc_check_rule")
    w("  command = python3 docs/spec_check.py && doxygen docs/Doxyfile && touch $out")
    w("")
    spec_stamp = DEFAULT_BUILD / ".spec-check-stamp"
    doc_stamp = DEFAULT_BUILD / ".doc-check-stamp"
    make_dirs([DEFAULT_BUILD])
    w(
        "build %s: spec_check_rule docs/spec_check.py %s"
        % (np(spec_stamp), " ".join(np(h) for h in sorted((ROOT / "include").rglob("*.h"))))
    )
    w("build spec-check: phony %s" % np(spec_stamp))
    w(
        "build %s: doc_check_rule docs/spec_check.py docs/Doxyfile %s"
        % (np(doc_stamp), " ".join(np(h) for h in sorted((ROOT / "include").rglob("*.h"))))
    )
    w("build doc-check: phony %s" % np(doc_stamp))
    w("")
    w(
        "build all-targets: phony lib testbuild asan-lib asan-testbuild tsan-lib "
        "tsan-testbuild nosimd-lib analyzer-lib simd-diff spec-check"
    )
    w("default lib")
    w("")
    output.write_text("\n".join(out), encoding="utf-8")
    print(
        "build.py: wrote %s (%d suite binaries, %d variants)"
        % (output, len(src.groups) * len(TEST_VARIANTS), len(TEST_VARIANTS)),
        file=sys.stderr,
    )
    if output == NINJA_FILE:
        run(
            [sys.executable, ROOT / "scripts/gen_compile_commands.py", "--no-build"],
            check=False,
        )


def ensure_generated() -> None:
    if not NINJA_FILE.exists():
        generate()


def ninja(args: Sequence[str], jobs: int | None = None, check: bool = True) -> subprocess.CompletedProcess[str]:
    ensure_generated()
    cmd = ["ninja", "-j" + str(jobs or cpu_count()), *args]
    proc = subprocess.run(cmd, cwd=ROOT, text=True)
    if check and proc.returncode != 0:
        raise BuildError("ninja %s failed (%d)" % (" ".join(args), proc.returncode))
    return proc


def cpu_count() -> int:
    return len(os.sched_getaffinity(0)) if hasattr(os, "sched_getaffinity") else os.cpu_count() or 1


def run(
    cmd: Sequence[object],
    *,
    env: dict[str, str] | None = None,
    capture: bool = False,
    check: bool = True,
    cwd: Path = ROOT,
) -> subprocess.CompletedProcess[str]:
    argv = [str(item) for item in cmd]
    proc = subprocess.run(
        argv,
        cwd=cwd,
        env=env,
        text=True,
        stdout=subprocess.PIPE if capture else None,
        stderr=subprocess.PIPE if capture else None,
    )
    if check and proc.returncode != 0:
        raise BuildError("%s failed (%d)" % (" ".join(argv), proc.returncode))
    return proc


def load_times(path: Path) -> dict[str, int]:
    times: dict[str, int] = {}
    if not path.exists():
        return times
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        parts = line.split()
        if len(parts) >= 2:
            try:
                times[parts[1]] = int(parts[0])
            except ValueError:
                continue
    return times


def save_times(path: Path, measured: dict[str, int]) -> None:
    merged = load_times(path)
    merged.update(measured)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(
        "".join(f"{merged[key]} {key}\n" for key in sorted(merged)),
        encoding="utf-8",
    )


def find_tests(cfg: BuildConfig, filters: Sequence[str]) -> list[TestRecord]:
    src = discover()
    records: list[TestRecord] = []
    for source in src.testsrc:
        key = testkey(source)
        if filters:
            normalized = []
            for value in filters:
                value = value.removeprefix("./").removeprefix("tests/").removeprefix("test/")
                value = value.removesuffix(".c").replace("/", "_")
                normalized.append(value)
            if not any(part in key for part in normalized):
                continue
        prefix = testgroup(source)
        for name, _, label in TEST_VARIANTS:
            records.append(
                TestRecord(
                    binary=cfg.build / "test-bin" / f"{prefix}_{name}",
                    base=f"{key}_{name}",
                    key=key,
                    variant=name,
                    label=label,
                    libdir=cfg.build / "lib",
                    logdir=cfg.build / "test-logs",
                    timeout=0,
                    verbose=False,
                )
            )
    return records


def execute_test(record: TestRecord, stop: threading.Event) -> tuple[str, int, bytes, int]:
    if stop.is_set():
        return ("SKIP", 0, b"", 0)
    env = dict(os.environ)
    env["LD_LIBRARY_PATH"] = str(record.libdir)
    workdir = tempfile.mkdtemp(prefix="jstr-test.", dir=os.environ.get("TMPDIR", "/tmp"))
    started = time.monotonic()
    try:
        cmd = [str(record.binary), record.key]
        if record.timeout > 0:
            cmd = ["timeout", str(record.timeout), *cmd]
        proc = subprocess.run(
            cmd,
            cwd=workdir,
            env=env,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
        )
        elapsed = int((time.monotonic() - started) * 1000)
        return ("PASS" if proc.returncode == 0 else "FAIL", proc.returncode, proc.stdout, elapsed)
    except OSError as exc:
        return ("FAIL", 127, str(exc).encode(), 0)
    finally:
        shutil.rmtree(workdir, ignore_errors=True)


def run_suites(
    cfg: BuildConfig,
    *,
    filters: Sequence[str],
    jobs: int,
    fail_fast: bool,
    timeout: int,
    verbose: bool,
    parser: bool,
    env_overrides: dict[str, str] | None = None,
) -> bool:
    if env_overrides:
        os.environ.update(env_overrides)
    records = find_tests(cfg, filters)
    if not records:
        print("test: no matching tests", file=sys.stderr)
        return False
    if not all(record.binary.exists() for record in records):
        missing = [str(r.binary) for r in records if not r.binary.exists()]
        print("test: missing binaries: %s" % ", ".join(missing[:5]), file=sys.stderr)
        return False
    times_path = cfg.build / "test-times"
    if os.environ.get("JSTR_TEST_NO_TIMES") != "1":
        previous = load_times(times_path)
        records.sort(key=lambda r: previous.get(r.base, 50), reverse=True)
    for record in records:
        record.timeout = timeout
        record.verbose = verbose

    stop = threading.Event()
    passed = 0
    failed = 0
    measured: dict[str, int] = {}
    with ThreadPoolExecutor(max_workers=jobs) as executor:
        futures = {executor.submit(execute_test, record, stop): record for record in records}
        for future in as_completed(futures):
            record = futures[future]
            status, rc, output, elapsed = future.result()
            if status == "SKIP":
                continue
            measured[record.base] = elapsed
            if status == "PASS":
                passed += 1
                stale = record.logdir / f"{record.base}.log"
                stale.unlink(missing_ok=True)
                if verbose:
                    print(f"PASS: {record.key} [{record.label}] ({elapsed}ms)")
                    sys.stdout.write(output.decode("utf-8", errors="replace"))
                else:
                    print(f"PASS: {record.key} [{record.label}]")
            else:
                failed += 1
                record.logdir.mkdir(parents=True, exist_ok=True)
                (record.logdir / f"{record.base}.log").write_bytes(output)
                extra = ""
                if rc == 124:
                    extra = f" (timeout {timeout}s)"
                elif rc > 128:
                    extra = f" (signal {rc - 128})"
                excerpt = output.decode("utf-8", errors="replace").splitlines()[-40:]
                sys.stdout.write("--- output: %s [%s] (%dms) ---\n" % (record.base, record.label, elapsed))
                sys.stdout.write("\n".join(excerpt) + "\n")
                print(f"FAIL: {record.key} [{record.label}]{extra}", flush=True)
                if fail_fast:
                    stop.set()

    if os.environ.get("JSTR_TEST_NO_TIMES") != "1" and measured:
        save_times(times_path, measured)

    parser_ok = True
    if parser:
        parser_runner = ROOT / "scripts/parser/tests/run"
        parser_bin = DEFAULT_BUILD / "bin/jstrgen"
        proc = run([parser_runner, parser_bin], capture=True, check=False)
        sys.stdout.write(proc.stdout)
        sys.stderr.write(proc.stderr)
        parser_ok = proc.returncode == 0
        if not parser_ok:
            print("FAIL: parser tests")

    print(f"\n=== {passed} passed, {failed} failed ===")
    if failed == 0 and parser_ok:
        try:
            record.logdir.rmdir()
        except OSError:
            pass
        print("All test variants passed.")
        return True
    print("Test run failed: %d test(s) failed." % failed, file=sys.stderr)
    return False


def run_differential() -> bool:
    outdir = DEFAULT_BUILD / "simd-differential"
    outputs: dict[str, str] = {}
    for name, build in (("simd", DEFAULT_BUILD), ("nosimd", ROOT / "build-nosimd")):
        env = dict(os.environ)
        env["LD_LIBRARY_PATH"] = str(build / "lib")
        proc = run([outdir / f"driver-{name}"], env=env, capture=True, check=False)
        if proc.returncode != 0:
            sys.stderr.write(proc.stdout + proc.stderr)
            return False
        (outdir / f"{name}.txt").write_text(proc.stdout, encoding="utf-8")
        outputs[name] = proc.stdout
    if outputs["simd"] != outputs["nosimd"]:
        print("simd-nosimd differential mismatch", file=sys.stderr)
        return False
    print("simd-nosimd differential: OK (%d cases)" % len(outputs["simd"].splitlines()))
    return True


def test_all(args: CliArgs) -> int:
    jobs = args.integer("jobs") or cpu_count()
    if not args.boolean("no_clean"):
        for name in ("build-asan-ubsan", "build-tsan-ubsan"):
            shutil.rmtree(ROOT / name, ignore_errors=True)
    filters = args.strings("tests")
    fail_fast = args.boolean("fail_fast")
    timeout = args.integer("timeout")
    verbose = args.boolean("verbose")
    failed = False
    try:
        print("== default (Ninja) ==")
        ninja(["testbuild"], jobs)
        failed |= not run_suites(
            BuildConfig("lib", "", DEFAULT_BUILD, "", "", ""),
            filters=filters,
            jobs=jobs,
            fail_fast=fail_fast,
            timeout=timeout,
            verbose=verbose,
            parser=True,
        )
        for name in ("asan", "tsan"):
            print("== %s + UBSan ==" % ("ASan" if name == "asan" else "TSan"))
            ninja([f"{name}-lib", f"{name}-testbuild"], jobs)
            env = {
                "ASAN_OPTIONS": "detect_leaks=1:abort_on_error=1",
                "UBSAN_OPTIONS": "halt_on_error=1:print_stacktrace=1",
                "TSAN_OPTIONS": "halt_on_error=1:second_deadlock_stack=1",
            }
            failed |= not run_suites(
                BuildConfig(name, name + "_", ROOT / f"build-{name}-ubsan", "", "", SAN_FLAGS[name]),
                filters=filters,
                jobs=jobs,
                fail_fast=fail_fast,
                timeout=timeout,
                verbose=verbose,
                parser=False,
                env_overrides=env,
            )
        print("== SIMD/no-SIMD differential ==")
        ninja(["nosimd-lib", "simd-diff"], jobs)
        failed |= not run_differential()
        print("== runner selftest ==")
        failed |= run([ROOT / "scripts/test-selftest"], check=False).returncode != 0
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1
    print("test-all: FAILED" if failed else "test-all: OK")
    return 1 if failed else 0


def test_sanitize(args: CliArgs) -> int:
    sanitizer = args.string("sanitizer")
    names = [sanitizer] if sanitizer != "all" else ["asan", "tsan"]
    filters = args.strings("tests")
    jobs = args.integer("jobs") or cpu_count()
    fail_fast = args.boolean("fail_fast")
    timeout = args.integer("timeout")
    verbose = args.boolean("verbose")
    no_clean = args.boolean("no_clean")
    failed = False
    try:
        for name in names:
            print("== %s + UBSan ==" % ("ASan" if name == "asan" else "TSan"))
            if not no_clean:
                shutil.rmtree(ROOT / f"build-{name}-ubsan", ignore_errors=True)
            ninja([f"{name}-lib", f"{name}-testbuild"], jobs)
            env = {
                "ASAN_OPTIONS": "detect_leaks=1:abort_on_error=1",
                "UBSAN_OPTIONS": "halt_on_error=1:print_stacktrace=1",
                "TSAN_OPTIONS": "halt_on_error=1:second_deadlock_stack=1",
            }
            failed |= not run_suites(
                BuildConfig(name, name + "_", ROOT / f"build-{name}-ubsan", "", "", SAN_FLAGS[name]),
                filters=filters,
                jobs=jobs,
                fail_fast=fail_fast,
                timeout=timeout,
                verbose=verbose,
                parser=False,
                env_overrides=env,
            )
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1
    return 1 if failed else 0


def safety(args: CliArgs) -> int:
    jobs = args.integer("jobs") or cpu_count()
    try:
        ninja(["lib"], jobs)
        run(
            [sys.executable, ROOT / "scripts/gen_compile_commands.py", "--no-build"],
            check=False,
        )
        tidy = shutil.which("clang-tidy")
        if tidy is None:
            print("safety: clang-tidy not found", file=sys.stderr)
            return 1
        files = [str(path) for path in discover().gen_csrc]
        return run(
            [tidy, "-p", ROOT, "--checks=-*,clang-analyzer-*", *files],
            check=False,
        ).returncode
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1


def test_one(args: CliArgs) -> int:
    jobs = args.integer("jobs") or cpu_count()
    tmpdir = args.optional_string("tmpdir")
    src_arg = args.string("src")
    flags_arg = args.string("flags")
    try:
        ninja(["lib"], jobs)
        hdrgen = DEFAULT_BUILD / "include/jstr"
        tmp = Path(tmpdir) if tmpdir else Path(tempfile.mkdtemp(prefix="jstr-test1."))
        tmp.mkdir(parents=True, exist_ok=True)
        cc = compiler()
        src = Path(src_arg)
        flags = shlex.split(flags_arg)
        decl = [
            "-DJSTR_DECL_ONLY",
            "-include",
            str(hdrgen / "jstr.h"),
            "-iquote",
            str(hdrgen),
            "-iquote",
            str(TEST_INCLUDE),
        ]
        base = shlex.split(join_tokens(cc)) + ["-std=c99", *flags, *decl]
        obj = tmp / (src.stem + ".o")
        exe = tmp / src.stem
        run([*base, "-c", src, "-o", obj])
        extra: list[str] = []
        if "fuzz-regex.h" in src.read_text(encoding="utf-8", errors="replace"):
            fuzz_obj = tmp / "fuzz-regex.o"
            run([*base, "-c", FUZZ_SRC, "-o", fuzz_obj])
            extra.append(str(fuzz_obj))
        run(
            [
                *shlex.split(join_tokens(cc)),
                "-std=c99",
                *flags,
                obj,
                *extra,
                "-L" + str(DEFAULT_BUILD / "lib"),
                "-Wl,-rpath," + str(DEFAULT_BUILD / "lib"),
                "-ljstr",
                "-o",
                exe,
            ]
        )
        proc = run([exe], check=False)
        if proc.returncode != 0:
            print("FAIL: %s" % src)
            return 1
        print("PASS: %s" % src)
        return 0
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1


def run_bench(args: CliArgs) -> int:
    jobs = args.integer("jobs") or cpu_count()
    extra = args.strings("extra")
    try:
        ninja(["lib"], jobs)
        return run([ROOT / "bench/bench", *extra], check=False).returncode
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1


def parser_tests() -> int:
    try:
        proc = run([ROOT / "scripts/parser/tests/run", DEFAULT_BUILD / "bin/jstrgen"])
        sys.stdout.write(proc.stdout)
        return 0
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1


def uninstall(prefix: str) -> int:
    dest = Path(prefix or "/usr/local").resolve()
    include = dest / "include/jstr"
    library = dest / "lib/libjstr.so"
    link = Path("/usr/lib/libjstr.so")
    for path in (include, library):
        if path.is_dir():
            shutil.rmtree(path)
        elif path.exists() or path.is_symlink():
            path.unlink()
    if dest == Path("/usr/local") and link.is_symlink() and link.resolve() == library:
        link.unlink()
    print("uninstall: removed jstring from %s" % dest)
    return 0


def add_test_options(ap: argparse.ArgumentParser) -> None:
    ap.add_argument("-j", "--jobs", type=int, default=0)
    ap.add_argument("-k", "--fail-fast", action="store_true")
    ap.add_argument("--timeout", type=int, default=0)
    ap.add_argument("-v", "--verbose", action="store_true")
    ap.add_argument("--no-clean", action="store_true")
    ap.add_argument("tests", nargs="*")


def main() -> int:
    ap = argparse.ArgumentParser(prog="build.py")
    sub = ap.add_subparsers(dest="command", required=True)

    p_build = sub.add_parser("build")
    p_build.add_argument("targets", nargs="*", default=BUILD_DEFAULT_TARGETS)
    p_build.add_argument("-j", "--jobs", type=int, default=0)

    sub.add_parser("all").add_argument("-j", "--jobs", type=int, default=0)
    p_gen = sub.add_parser("generate")
    p_gen.add_argument("--output", default=str(NINJA_FILE))
    sub.add_parser("clean")
    sub.add_parser("spec-check")
    sub.add_parser("doc-check").add_argument("-j", "--jobs", type=int, default=0)
    p_test = sub.add_parser("test")
    add_test_options(p_test)
    p_san = sub.add_parser("test-sanitize")
    p_san.add_argument("sanitizer", nargs="?", default="all", choices=("asan", "tsan", "all"))
    add_test_options(p_san)
    p_safety = sub.add_parser("safety")
    p_safety.add_argument("-j", "--jobs", type=int, default=0)
    p_one = sub.add_parser("test1")
    p_one.add_argument("src")
    p_one.add_argument("--tmpdir")
    p_one.add_argument("--flags", default="")
    p_one.add_argument("-j", "--jobs", type=int, default=0)
    p_bench = sub.add_parser("bench")
    p_bench.add_argument("-j", "--jobs", type=int, default=0)
    p_bench.add_argument("extra", nargs="*")
    sub.add_parser("parser-test")
    sub.add_parser("test-runner")
    sub.add_parser("setup")
    p_install = sub.add_parser("install")
    p_install.add_argument("prefix", nargs="?", default="")
    p_uninstall = sub.add_parser("uninstall")
    p_uninstall.add_argument("prefix", nargs="?", default="")
    p_cc = sub.add_parser("compile-commands")
    p_cc.add_argument("--output", default=str(ROOT / "compile_commands.json"))
    p_cc.add_argument("--no-build", action="store_true")
    p_cov = sub.add_parser("coverage")
    p_cov.add_argument("extra", nargs="*")
    args = CliArgs.from_namespace(ap.parse_args())
    command = args.string("command")

    try:
        if command == "generate":
            generate(Path(args.string("output")))
            return 0
        if command == "clean":
            for path in (
                DEFAULT_BUILD,
                ROOT / "build-nosimd",
                ROOT / "build-asan-ubsan",
                ROOT / "build-tsan-ubsan",
                ROOT / "build-analyzer",
                ROOT / ".coverage",
                NINJA_FILE,
                ROOT / ".ninja_log",
                ROOT / ".ninja_deps",
            ):
                if path.is_dir():
                    shutil.rmtree(path)
                elif path.exists():
                    path.unlink()
            return 0
        if command == "spec-check":
            return run([sys.executable, ROOT / "docs/spec_check.py"], check=False).returncode
        if command == "doc-check":
            ninja(["doc-check"], args.integer("jobs"))
            return 0
        if command == "build":
            ninja(args.strings("targets"), args.integer("jobs"))
            return 0
        if command == "all":
            ninja(["all-targets"], args.integer("jobs"))
            return 0
        if command == "test":
            return test_all(args)
        if command == "test-sanitize":
            return test_sanitize(args)
        if command == "safety":
            return safety(args)
        if command == "test1":
            return test_one(args)
        if command == "bench":
            return run_bench(args)
        if command == "parser-test":
            ninja(["lib"], 0)
            return parser_tests()
        if command == "test-runner":
            return run([ROOT / "scripts/test-selftest"], check=False).returncode
        if command == "setup":
            ninja(["lib"], 0)
            return 0
        if command == "install":
            ninja(["lib"], 0)
            cmd: list[object] = [ROOT / "scripts/install"]
            prefix = args.string("prefix")
            if prefix:
                cmd.append(prefix)
            run(cmd)
            return 0
        if command == "uninstall":
            return uninstall(args.string("prefix"))
        if command == "compile-commands":
            cc_cmd: list[object] = [
                sys.executable,
                ROOT / "scripts/gen_compile_commands.py",
                "--output",
                args.string("output"),
            ]
            if args.boolean("no_build"):
                cc_cmd.append("--no-build")
            run(cc_cmd)
            return 0
        if command == "coverage":
            return run([ROOT / "scripts/coverage", *args.strings("extra")], check=False).returncode
    except BuildError as exc:
        print("build.py: %s" % exc, file=sys.stderr)
        return 1
    return 2


if __name__ == "__main__":
    sys.exit(main())
