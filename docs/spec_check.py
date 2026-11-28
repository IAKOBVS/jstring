#!/usr/bin/env python3
from __future__ import annotations

import re
import sys
from pathlib import Path
from typing import Final

ROOT: Final = Path(__file__).resolve().parent.parent
files = sorted((ROOT / "include").rglob("*.h"))
anchors: dict[str, Path] = {}
errors: list[str] = []

REQUIRED: Final[tuple[str, ...]] = (
    "@brief",
    "@details",
    "@pre",
    "@post",
    "@par Side Effects:",
    "@par Threading and Reentrancy:",
)

# Baseline of 85 exact anchor -> test-stem mappings.  Each spec anchor must be
# directly verified by a dedicated test whose stem is the anchor name with the
# "spec_" prefix removed.  Pinning the exact path (rather than deriving it)
# makes moving, renaming or deleting a test fail spec-check until this table is
# updated, keeping the contract/test traceability explicit.
ANCHOR_TESTS: Final[dict[str, str]] = {
    "spec_JSTR_ATTR_ACCESS_builder": "tests/builder/JSTR_ATTR_ACCESS_builder.c",
    "spec_JSTR_ATTR_ACCESS_string": "tests/string/JSTR_ATTR_ACCESS_string.c",
    "spec_JSTR_CONCAT": "tests/macros/JSTR_CONCAT.c",
    "spec_JSTR_CONCAT_twoway": "tests/internal/musl/JSTR_CONCAT_twoway.c",
    "spec_JSTR_INTERNAL_CAST": "tests/macros/JSTR_INTERNAL_CAST.c",
    "spec_JSTR_INTERNAL_MUSL_FUNC_NAME": "tests/internal/musl/JSTR_INTERNAL_MUSL_FUNC_NAME.c",
    "spec_JSTR_NONNULL": "tests/macros/JSTR_NONNULL.c",
    "spec_JSTR_NONNULL_builder": "tests/builder/JSTR_NONNULL_builder.c",
    "spec_jstr_append_unsafe": "tests/builder/jstr_append_unsafe.c",
    "spec_jstr_bzero": "tests/stdstring/jstr_bzero.c",
    "spec_jstr_cmpeq": "tests/string/jstr_cmpeq.c",
    "spec_jstr_empty": "tests/builder/jstr_empty.c",
    "spec_jstr_ends": "tests/string/jstr_ends.c",
    "spec_jstr_internal_inplace_commit": "tests/internal/inplace/jstr_internal_inplace_commit.c",
    "spec_jstr_internal_inplace_commit_manual": "tests/internal/inplace/jstr_internal_inplace_commit_manual.c",
    "spec_jstr_internal_inplace_commit_ov": "tests/internal/inplace/jstr_internal_inplace_commit_ov.c",
    "spec_jstr_internal_inplace_finalize": "tests/internal/inplace/jstr_internal_inplace_finalize.c",
    "spec_jstr_internal_inplace_init": "tests/internal/inplace/jstr_internal_inplace_init.c",
    "spec_jstr_internal_inplace_rebase": "tests/internal/inplace/jstr_internal_inplace_rebase.c",
    "spec_jstr_internal_inplace_stage": "tests/internal/inplace/jstr_internal_inplace_stage.c",
    "spec_jstr_internal_io_ftw_len": "tests/io/jstr_internal_io_ftw_len.c",
    "spec_jstr_internal_io_ftw_map_callback": "tests/impl/jstr_internal_io_ftw_map_callback.c",
    "spec_jstr_internal_io_ftw_map_child": "tests/impl/jstr_internal_io_ftw_map_child.c",
    "spec_jstr_internal_io_ftw_state_ty": "tests/impl/jstr_internal_io_ftw_state_ty.c",
    "spec_jstr_internal_io_ftw_walk": "tests/impl/jstr_internal_io_ftw_walk.c",
    "spec_jstr_internal_itoa_digit": "tests/itoa/jstr_internal_itoa_digit.c",
    "spec_jstr_internal_memcasechr_musl": "tests/internal/musl/jstr_internal_memcasechr_musl.c",
    "spec_jstr_internal_memcspn_musl": "tests/internal/musl/jstr_internal_memcspn_musl.c",
    "spec_jstr_internal_memrchr_musl": "tests/internal/musl/jstr_internal_memrchr_musl.c",
    "spec_jstr_internal_memrcspn_musl": "tests/internal/musl/jstr_internal_memrcspn_musl.c",
    "spec_jstr_internal_memrspn_musl": "tests/internal/musl/jstr_internal_memrspn_musl.c",
    "spec_jstr_internal_memspn_musl": "tests/internal/musl/jstr_internal_memspn_musl.c",
    "spec_jstr_internal_re_inplace_eflags": "tests/impl/jstr_internal_re_inplace_eflags.c",
    "spec_jstr_internal_re_inplace_scan_guard": "tests/impl/jstr_internal_re_inplace_scan_guard.c",
    "spec_jstr_internal_simd_countchr_len": "tests/internal/simd/jstr_internal_simd_countchr_len.c",
    "spec_jstr_internal_simd_memcasechr": "tests/internal/simd/jstr_internal_simd_memcasechr.c",
    "spec_jstr_internal_simd_memmem": "tests/internal/simd/jstr_internal_simd_memmem.c",
    "spec_jstr_internal_simd_memrchr": "tests/internal/simd/jstr_internal_simd_memrchr.c",
    "spec_jstr_internal_simd_stpcpy": "tests/internal/simd/jstr_internal_simd_stpcpy.c",
    "spec_jstr_internal_simd_strcasechr": "tests/internal/simd/jstr_internal_simd_strcasechr.c",
    "spec_jstr_internal_simd_strcasechrnul": "tests/internal/simd/jstr_internal_simd_strcasechrnul.c",
    "spec_jstr_internal_simd_strchr": "tests/internal/simd/jstr_internal_simd_strchr.c",
    "spec_jstr_internal_simd_strchrnul": "tests/internal/simd/jstr_internal_simd_strchrnul.c",
    "spec_jstr_internal_simd_strncasechr": "tests/internal/simd/jstr_internal_simd_strncasechr.c",
    "spec_jstr_internal_simd_strnchr": "tests/internal/simd/jstr_internal_simd_strnchr.c",
    "spec_jstr_internal_simd_tolower_vec": "tests/internal/simd/jstr_internal_simd_tolower_vec.c",
    "spec_jstr_internal_simd_tolowerstr_len": "tests/internal/simd/jstr_internal_simd_tolowerstr_len.c",
    "spec_jstr_internal_simd_tolowerstr_p": "tests/internal/simd/jstr_internal_simd_tolowerstr_p.c",
    "spec_jstr_internal_simd_toupper_vec": "tests/internal/simd/jstr_internal_simd_toupper_vec.c",
    "spec_jstr_internal_simd_toupperstr_len": "tests/internal/simd/jstr_internal_simd_toupperstr_len.c",
    "spec_jstr_internal_simd_toupperstr_p": "tests/internal/simd/jstr_internal_simd_toupperstr_p.c",
    "spec_jstr_internal_strcasechrnul_musl": "tests/internal/musl/jstr_internal_strcasechrnul_musl.c",
    "spec_jstr_internal_strncasechr_musl": "tests/internal/musl/jstr_internal_strncasechr_musl.c",
    "spec_jstr_internal_strnchr_musl": "tests/internal/musl/jstr_internal_strnchr_musl.c",
    "spec_jstr_io_print": "tests/builder/jstr_io_print.c",
    "spec_jstr_isalnum": "tests/internal/musl/jstr_isalnum.c",
    "spec_jstr_isalpha": "tests/internal/musl/jstr_isalpha.c",
    "spec_jstr_isascii": "tests/internal/musl/jstr_isascii.c",
    "spec_jstr_isblank": "tests/internal/musl/jstr_isblank.c",
    "spec_jstr_iscntrl": "tests/internal/musl/jstr_iscntrl.c",
    "spec_jstr_isdigit": "tests/internal/musl/jstr_isdigit.c",
    "spec_jstr_isgraph": "tests/internal/musl/jstr_isgraph.c",
    "spec_jstr_islower": "tests/internal/musl/jstr_islower.c",
    "spec_jstr_isprint": "tests/internal/musl/jstr_isprint.c",
    "spec_jstr_ispunct": "tests/internal/musl/jstr_ispunct.c",
    "spec_jstr_isspace": "tests/internal/musl/jstr_isspace.c",
    "spec_jstr_isupper": "tests/internal/musl/jstr_isupper.c",
    "spec_jstr_isxdigit": "tests/internal/musl/jstr_isxdigit.c",
    "spec_jstr_memchrnul": "tests/string/jstr_memchrnul.c",
    "spec_jstr_memnchr": "tests/stdstring/jstr_memnchr.c",
    "spec_jstr_mempmove": "tests/stdstring/jstr_mempmove.c",
    "spec_jstr_mempset": "tests/stdstring/jstr_mempset.c",
    "spec_jstr_pushbackn_len_unsafe_p": "tests/builder/jstr_pushbackn_len_unsafe_p.c",
    "spec_jstr_re_verr": "tests/regex/jstr_re_verr.c",
    "spec_jstr_starts": "tests/string/jstr_starts.c",
    "spec_jstr_stpset": "tests/stdstring/jstr_stpset.c",
    "spec_jstr_stpset_len": "tests/stdstring/jstr_stpset_len.c",
    "spec_jstr_strmove_len": "tests/stdstring/jstr_strmove_len.c",
    "spec_jstr_strnchr_len": "tests/stdstring/jstr_strnchr_len.c",
    "spec_jstr_strset": "tests/builder/jstr_strset.c",
    "spec_jstr_strzero": "tests/stdstring/jstr_strzero.c",
    "spec_jstr_tolower": "tests/internal/musl/jstr_tolower.c",
    "spec_jstr_toupper": "tests/internal/musl/jstr_toupper.c",
    "spec_jstr_twoway_get_len": "tests/string/jstr_twoway_get_len.c",
    "spec_jstr_twoway_set_len": "tests/string/jstr_twoway_set_len.c",
}

for path in files:
    text = path.read_text()
    for m in re.finditer(r"/\*\*([\s\S]*?)\*/", text):
        block = m.group(0)
        anchor: str | None = None
        for am in re.finditer(r"@anchor\s+(spec_\w+)", block):
            anchor = am.group(1)
            if anchor in anchors:
                errors.append(f"duplicate anchor {anchor}: {anchors[anchor]} and {path}")
            else:
                anchors[anchor] = path
        if "@sideeffects" in block:
            errors.append(f"nonstandard @sideeffects in {path}")
        if re.search(r"@thread\s", block):
            errors.append(f"nonstandard @thread in {path}")
        has_side = "@par Side Effects:" in block
        has_thread = "@par Threading and Reentrancy:" in block
        if has_side != has_thread:
            errors.append(f"unpaired @par headings in {path}")
        if anchor is not None:
            for tag in REQUIRED:
                if tag not in block:
                    errors.append(f"{anchor}: missing {tag} in {path}")
            if ("@param " in block) != ("@return" in block):
                errors.append(f"{anchor}: @param/@return must appear together in {path}")

found = set(anchors)
baseline = set(ANCHOR_TESTS)
for anchor in sorted(found - baseline):
    errors.append(f"{anchor}: no baseline test mapping (add to ANCHOR_TESTS and a test)")
for anchor in sorted(baseline - found):
    errors.append(f"{anchor}: baseline mapping has no anchor in include/")
for anchor in sorted(found & baseline):
    rel = ANCHOR_TESTS[anchor]
    stem = anchor.removeprefix("spec_")
    if not rel.startswith("tests/") or not rel.endswith(".c"):
        errors.append(f"{anchor}: invalid test path {rel!r}")
    if Path(rel).stem != stem:
        errors.append(f"{anchor}: test stem mismatch: {rel}")
    if not (ROOT / rel).is_file():
        errors.append(f"{anchor}: missing test file {rel}")

if errors:
    for e in errors:
        print(e, file=sys.stderr)
    sys.exit(1)
print(f"spec_check: {len(anchors)} unique anchors, {len(ANCHOR_TESTS)} mapped tests")
