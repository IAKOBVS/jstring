#!/usr/bin/env python3
"""Generate compile_commands.json from the Ninja build graph."""

from __future__ import annotations

import argparse
import json
import shlex
import subprocess
import sys
from pathlib import Path
from typing import Final, TypedDict, cast

ROOT: Final = Path(__file__).resolve().parent.parent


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

    def boolean(self, key: str) -> bool:
        value = self.values[key]
        if type(value) is not bool:
            raise TypeError("expected boolean for %s" % key)
        return value


class Entry(TypedDict, total=False):
    directory: str
    arguments: list[str]
    file: str
    output: str


def run(cmd: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        cmd,
        cwd=ROOT,
        text=True,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )


def ninja_commands(target: str) -> list[str]:
    proc = run(["ninja", "-t", "commands", target])
    if proc.returncode != 0:
        sys.stderr.write(proc.stderr)
        sys.exit("gen-compile-commands: ninja -t commands %s failed" % target)
    return proc.stdout.splitlines()


def prepare() -> None:
    proc = run([sys.executable, str(ROOT / "build.py"), "build", "lib"])
    if proc.returncode != 0:
        sys.stderr.write(proc.stderr)
        sys.exit("gen-compile-commands: build failed")


def variant_rank(argv: list[str]) -> int:
    slow = any(arg.startswith("-DJSTR_TEST_SLOW") for arg in argv)
    native = "-march=native" in argv
    return (2 if slow else 0) + (1 if native else 0)


def parse_commands(text: str) -> list[Entry]:
    entries: list[Entry] = []
    seen: set[tuple[str, tuple[str, ...]]] = set()

    for line in text.splitlines():
        line = line.strip()
        if not line or "-c" not in line:
            continue
        try:
            argv = shlex.split(line)
        except ValueError:
            continue
        try:
            ci = argv.index("-c")
        except ValueError:
            continue
        if ci + 1 >= len(argv):
            continue
        src = argv[ci + 1]
        if src.startswith("-"):
            continue

        src_path = Path(src)
        src_abs = src_path if src_path.is_absolute() else ROOT / src_path
        if not src_abs.exists():
            continue

        key = (str(src_abs), tuple(argv))
        if key in seen:
            continue
        seen.add(key)

        entry: Entry = {
            "directory": str(ROOT),
            "arguments": argv,
            "file": str(src_abs),
        }
        try:
            oi = argv.index("-o")
        except ValueError:
            oi = -1
        if 0 <= oi < len(argv) - 1:
            out = Path(argv[oi + 1])
            entry["output"] = str(out if out.is_absolute() else ROOT / out)
        entries.append(entry)

    entries.sort(key=lambda e: (e["file"], variant_rank(e["arguments"])))
    return entries


def generate_compile_commands(output: Path, no_build: bool) -> None:
    if not no_build:
        prepare()
    commands = [*ninja_commands("testbuild"), *ninja_commands("lib")]
    entries = parse_commands("\n".join(commands))
    text = json.dumps(entries, indent=2) + "\n"
    if not output.exists() or output.read_text(encoding="utf-8") != text:
        output.write_text(text, encoding="utf-8")
    files = len({entry["file"] for entry in entries})
    print(
        "gen-compile-commands: wrote %s (%d entries, %d files)"
        % (output, len(entries), files),
        file=sys.stderr,
    )


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--output", default=str(ROOT / "compile_commands.json"))
    ap.add_argument("--no-build", action="store_true")
    args = CliArgs.from_namespace(ap.parse_args())
    generate_compile_commands(Path(args.string("output")), args.boolean("no_build"))


if __name__ == "__main__":
    main()
