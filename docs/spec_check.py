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
    "spec_JSTR_ATTR_ACCESS_builder": "test/unit/builder/JSTR_ATTR_ACCESS_builder/JSTR_ATTR_ACCESS_builder.c",
    "spec_JSTR_ATTR_ACCESS_string": "test/unit/string/JSTR_ATTR_ACCESS_string/JSTR_ATTR_ACCESS_string.c",
    "spec_JSTR_CONCAT": "test/unit/macros/JSTR_CONCAT/JSTR_CONCAT.c",
    "spec_JSTR_CONCAT_twoway": "test/unit/internal/musl/JSTR_CONCAT_twoway/JSTR_CONCAT_twoway.c",
    "spec_JSTR_INTERNAL_CAST": "test/unit/macros/JSTR_INTERNAL_CAST/JSTR_INTERNAL_CAST.c",
    "spec_JSTR_INTERNAL_MUSL_FUNC_NAME": "test/unit/internal/musl/JSTR_INTERNAL_MUSL_FUNC_NAME/JSTR_INTERNAL_MUSL_FUNC_NAME.c",
    "spec_JSTR_NONNULL": "test/unit/macros/JSTR_NONNULL/JSTR_NONNULL.c",
    "spec_JSTR_NONNULL_builder": "test/unit/builder/JSTR_NONNULL_builder/JSTR_NONNULL_builder.c",
    "spec_jstr_append_unsafe": "test/unit/builder/jstr_append_unsafe/jstr_append_unsafe.c",
    "spec_jstr_bzero": "test/unit/stdstring/jstr_bzero/jstr_bzero.c",
    "spec_jstr_cmpeq": "test/unit/string/jstr_cmpeq/jstr_cmpeq.c",
    "spec_jstr_empty": "test/unit/builder/jstr_empty/jstr_empty.c",
    "spec_jstr_ends": "test/unit/string/jstr_ends/jstr_ends.c",
    "spec_jstr_internal_inplace_commit": "test/unit/internal/inplace/jstr_internal_inplace_commit/jstr_internal_inplace_commit.c",
    "spec_jstr_internal_inplace_commit_manual": "test/unit/internal/inplace/jstr_internal_inplace_commit_manual/jstr_internal_inplace_commit_manual.c",
    "spec_jstr_internal_inplace_commit_ov": "test/unit/internal/inplace/jstr_internal_inplace_commit_ov/jstr_internal_inplace_commit_ov.c",
    "spec_jstr_internal_inplace_finalize": "test/unit/internal/inplace/jstr_internal_inplace_finalize/jstr_internal_inplace_finalize.c",
    "spec_jstr_internal_inplace_init": "test/unit/internal/inplace/jstr_internal_inplace_init/jstr_internal_inplace_init.c",
    "spec_jstr_internal_inplace_rebase": "test/unit/internal/inplace/jstr_internal_inplace_rebase/jstr_internal_inplace_rebase.c",
    "spec_jstr_internal_inplace_stage": "test/unit/internal/inplace/jstr_internal_inplace_stage/jstr_internal_inplace_stage.c",
    "spec_jstr_internal_io_ftw_len": "test/unit/io/jstr_internal_io_ftw_len/jstr_internal_io_ftw_len.c",
    "spec_jstr_internal_io_ftw_map_callback": "test/unit/impl/jstr_internal_io_ftw_map_callback/jstr_internal_io_ftw_map_callback.c",
    "spec_jstr_internal_io_ftw_map_child": "test/unit/impl/jstr_internal_io_ftw_map_child/jstr_internal_io_ftw_map_child.c",
    "spec_jstr_internal_io_ftw_state_ty": "test/unit/impl/jstr_internal_io_ftw_state_ty/jstr_internal_io_ftw_state_ty.c",
    "spec_jstr_internal_io_ftw_walk": "test/unit/impl/jstr_internal_io_ftw_walk/jstr_internal_io_ftw_walk.c",
    "spec_jstr_internal_itoa_digit": "test/unit/itoa/jstr_internal_itoa_digit/jstr_internal_itoa_digit.c",
    "spec_jstr_internal_memcasechr_musl": "test/unit/internal/musl/jstr_internal_memcasechr_musl/jstr_internal_memcasechr_musl.c",
    "spec_jstr_internal_memcspn_musl": "test/unit/internal/musl/jstr_internal_memcspn_musl/jstr_internal_memcspn_musl.c",
    "spec_jstr_internal_memrchr_musl": "test/unit/internal/musl/jstr_internal_memrchr_musl/jstr_internal_memrchr_musl.c",
    "spec_jstr_internal_memrcspn_musl": "test/unit/internal/musl/jstr_internal_memrcspn_musl/jstr_internal_memrcspn_musl.c",
    "spec_jstr_internal_memrspn_musl": "test/unit/internal/musl/jstr_internal_memrspn_musl/jstr_internal_memrspn_musl.c",
    "spec_jstr_internal_memspn_musl": "test/unit/internal/musl/jstr_internal_memspn_musl/jstr_internal_memspn_musl.c",
    "spec_jstr_internal_re_inplace_eflags": "test/unit/impl/jstr_internal_re_inplace_eflags/jstr_internal_re_inplace_eflags.c",
    "spec_jstr_internal_re_inplace_scan_guard": "test/unit/impl/jstr_internal_re_inplace_scan_guard/jstr_internal_re_inplace_scan_guard.c",
    "spec_jstr_internal_simd_countchr_len": "test/unit/internal/simd/jstr_internal_simd_countchr_len/jstr_internal_simd_countchr_len.c",
    "spec_jstr_internal_simd_memcasechr": "test/unit/internal/simd/jstr_internal_simd_memcasechr/jstr_internal_simd_memcasechr.c",
    "spec_jstr_internal_simd_memmem": "test/unit/internal/simd/jstr_internal_simd_memmem/jstr_internal_simd_memmem.c",
    "spec_jstr_internal_simd_memrchr": "test/unit/internal/simd/jstr_internal_simd_memrchr/jstr_internal_simd_memrchr.c",
    "spec_jstr_internal_simd_stpcpy": "test/unit/internal/simd/jstr_internal_simd_stpcpy/jstr_internal_simd_stpcpy.c",
    "spec_jstr_internal_simd_strcasechr": "test/unit/internal/simd/jstr_internal_simd_strcasechr/jstr_internal_simd_strcasechr.c",
    "spec_jstr_internal_simd_strcasechrnul": "test/unit/internal/simd/jstr_internal_simd_strcasechrnul/jstr_internal_simd_strcasechrnul.c",
    "spec_jstr_internal_simd_strchr": "test/unit/internal/simd/jstr_internal_simd_strchr/jstr_internal_simd_strchr.c",
    "spec_jstr_internal_simd_strchrnul": "test/unit/internal/simd/jstr_internal_simd_strchrnul/jstr_internal_simd_strchrnul.c",
    "spec_jstr_internal_simd_strncasechr": "test/unit/internal/simd/jstr_internal_simd_strncasechr/jstr_internal_simd_strncasechr.c",
    "spec_jstr_internal_simd_strnchr": "test/unit/internal/simd/jstr_internal_simd_strnchr/jstr_internal_simd_strnchr.c",
    "spec_jstr_internal_simd_tolower_vec": "test/unit/internal/simd/jstr_internal_simd_tolower_vec/jstr_internal_simd_tolower_vec.c",
    "spec_jstr_internal_simd_tolowerstr_len": "test/unit/internal/simd/jstr_internal_simd_tolowerstr_len/jstr_internal_simd_tolowerstr_len.c",
    "spec_jstr_internal_simd_tolowerstr_p": "test/unit/internal/simd/jstr_internal_simd_tolowerstr_p/jstr_internal_simd_tolowerstr_p.c",
    "spec_jstr_internal_simd_toupper_vec": "test/unit/internal/simd/jstr_internal_simd_toupper_vec/jstr_internal_simd_toupper_vec.c",
    "spec_jstr_internal_simd_toupperstr_len": "test/unit/internal/simd/jstr_internal_simd_toupperstr_len/jstr_internal_simd_toupperstr_len.c",
    "spec_jstr_internal_simd_toupperstr_p": "test/unit/internal/simd/jstr_internal_simd_toupperstr_p/jstr_internal_simd_toupperstr_p.c",
    "spec_jstr_internal_strcasechrnul_musl": "test/unit/internal/musl/jstr_internal_strcasechrnul_musl/jstr_internal_strcasechrnul_musl.c",
    "spec_jstr_internal_strncasechr_musl": "test/unit/internal/musl/jstr_internal_strncasechr_musl/jstr_internal_strncasechr_musl.c",
    "spec_jstr_internal_strnchr_musl": "test/unit/internal/musl/jstr_internal_strnchr_musl/jstr_internal_strnchr_musl.c",
    "spec_jstr_io_print": "test/unit/builder/jstr_io_print/jstr_io_print.c",
    "spec_jstr_isalnum": "test/unit/internal/musl/jstr_isalnum/jstr_isalnum.c",
    "spec_jstr_isalpha": "test/unit/internal/musl/jstr_isalpha/jstr_isalpha.c",
    "spec_jstr_isascii": "test/unit/internal/musl/jstr_isascii/jstr_isascii.c",
    "spec_jstr_isblank": "test/unit/internal/musl/jstr_isblank/jstr_isblank.c",
    "spec_jstr_iscntrl": "test/unit/internal/musl/jstr_iscntrl/jstr_iscntrl.c",
    "spec_jstr_isdigit": "test/unit/internal/musl/jstr_isdigit/jstr_isdigit.c",
    "spec_jstr_isgraph": "test/unit/internal/musl/jstr_isgraph/jstr_isgraph.c",
    "spec_jstr_islower": "test/unit/internal/musl/jstr_islower/jstr_islower.c",
    "spec_jstr_isprint": "test/unit/internal/musl/jstr_isprint/jstr_isprint.c",
    "spec_jstr_ispunct": "test/unit/internal/musl/jstr_ispunct/jstr_ispunct.c",
    "spec_jstr_isspace": "test/unit/internal/musl/jstr_isspace/jstr_isspace.c",
    "spec_jstr_isupper": "test/unit/internal/musl/jstr_isupper/jstr_isupper.c",
    "spec_jstr_isxdigit": "test/unit/internal/musl/jstr_isxdigit/jstr_isxdigit.c",
    "spec_jstr_memchrnul": "test/unit/string/jstr_memchrnul/jstr_memchrnul.c",
    "spec_jstr_memnchr": "test/unit/stdstring/jstr_memnchr/jstr_memnchr.c",
    "spec_jstr_mempmove": "test/unit/stdstring/jstr_mempmove/jstr_mempmove.c",
    "spec_jstr_mempset": "test/unit/stdstring/jstr_mempset/jstr_mempset.c",
    "spec_jstr_pushbackn_len_unsafe_p": "test/unit/builder/jstr_pushbackn_len_unsafe_p/jstr_pushbackn_len_unsafe_p.c",
    "spec_jstr_re_verr": "test/unit/regex/jstr_re_verr/jstr_re_verr.c",
    "spec_jstr_starts": "test/unit/string/jstr_starts/jstr_starts.c",
    "spec_jstr_stpset": "test/unit/stdstring/jstr_stpset/jstr_stpset.c",
    "spec_jstr_stpset_len": "test/unit/stdstring/jstr_stpset_len/jstr_stpset_len.c",
    "spec_jstr_strmove_len": "test/unit/stdstring/jstr_strmove_len/jstr_strmove_len.c",
    "spec_jstr_strnchr_len": "test/unit/stdstring/jstr_strnchr_len/jstr_strnchr_len.c",
    "spec_jstr_strset": "test/unit/builder/jstr_strset/jstr_strset.c",
    "spec_jstr_strzero": "test/unit/stdstring/jstr_strzero/jstr_strzero.c",
    "spec_jstr_tolower": "test/unit/internal/musl/jstr_tolower/jstr_tolower.c",
    "spec_jstr_toupper": "test/unit/internal/musl/jstr_toupper/jstr_toupper.c",
    "spec_jstr_twoway_get_len": "test/unit/string/jstr_twoway_get_len/jstr_twoway_get_len.c",
    "spec_jstr_twoway_set_len": "test/unit/string/jstr_twoway_set_len/jstr_twoway_set_len.c",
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
    if not rel.startswith(("test/unit/", "test/integration/")) or not rel.endswith(".c"):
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
