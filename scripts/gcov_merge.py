#!/usr/bin/env python3
"""Union gcov text reports produced by different coverage configurations.

Each argument directory holds the *.gcov files of one configuration (as saved
by scripts/coverage when JSTR_COVERAGE_REPORT_DIR is set). Files are matched by
name, executable lines are unioned by line number (max hit count) and branches
by (line, branch index) (max taken percentage). A line or branch that is
covered in any configuration counts as covered.
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

COUNT_RE = re.compile(r"^\s*([0-9]+|#####)\*?:\s*([0-9]+):")
BRANCH_RE = re.compile(r"^branch\s+(\d+)\s+(.*)")
SOURCE_RE = re.compile(r"^\s*-:\s*0:Source:(.*)")

Entry = tuple[str, str, dict[tuple, int], dict[tuple, float]]


def parse_gcov(path: Path) -> Entry:
    # A header included for several function instantiations makes gcov repeat a
    # source line. Keep each occurrence (indexed in order of appearance) so a
    # single variant reproduces the plain gcov report, while a merge can union
    # occurrences across variants without inflating the totals.
    source = path.name
    lines: dict[tuple, int] = {}
    branches: dict[tuple, float] = {}
    occurrences: dict[int, int] = {}
    current = (0, 0)
    with path.open("r", errors="replace") as fh:
        for raw in fh:
            raw = raw.rstrip("\n")
            m = SOURCE_RE.match(raw)
            if m:
                source = m.group(1)
                continue
            m = COUNT_RE.match(raw)
            if m:
                token, line = m.groups()
                line = int(line)
                occ = occurrences.get(line, 0)
                occurrences[line] = occ + 1
                current = (line, occ)
                lines[current] = 0 if token == "#####" else int(token)
                continue
            m = BRANCH_RE.match(raw)
            if m:
                index = int(m.group(1))
                rest = m.group(2)
                if "never executed" in rest:
                    pct = 0.0
                else:
                    pm = re.search(r"taken\s+([0-9.]+)%", rest)
                    pct = float(pm.group(1)) if pm else 0.0
                branches[(current[0], current[1], index)] = pct
    return path.name, source, lines, branches


def totals(entries: list[Entry]) -> tuple[int, int, int, int]:
    lines = branches = taken = covered = 0
    for _, _, lmap, bmap in entries:
        lines += len(lmap)
        covered += sum(1 for c in lmap.values() if c > 0)
        branches += len(bmap)
        taken += sum(1 for p in bmap.values() if p > 0)
    return covered, lines, taken, branches


def pct(num: int, den: int) -> str:
    return "%.1f%%" % (100.0 * num / den) if den else "n/a"


def main(argv: list[str]) -> int:
    roots: list[Path] = []
    for arg in argv[1:]:
        path = Path(arg)
        if not path.is_dir():
            continue
        if any(path.glob("*.gcov")) or not any(p.is_dir() for p in path.iterdir()):
            roots.append(path)
        else:
            # A variants root: merge every configuration subdirectory.
            roots.extend(sorted(p for p in path.iterdir() if p.is_dir()))
    if not roots:
        print("usage: gcov_merge.py VARIANT_DIR...", file=sys.stderr)
        return 2

    merged: dict[str, Entry] = {}
    per_variant: dict[str, list[Entry]] = {}
    for root in roots:
        entries = [parse_gcov(g) for g in sorted(root.glob("*.gcov"))]
        per_variant[root.name] = entries
        for name, source, lmap, bmap in entries:
            if name not in merged:
                merged[name] = (name, source, {}, {})
            _, _, mlmap, mbmap = merged[name]
            for line, count in lmap.items():
                if count > mlmap.get(line, -1):
                    mlmap[line] = count
            for key, p in bmap.items():
                if p > mbmap.get(key, -1.0):
                    mbmap[key] = p

    print("================ Merged coverage ================")
    print("variants: %s" % " ".join(r.name for r in roots))
    print("")
    print("Per variant (library):")
    for name, entries in per_variant.items():
        lib = [e for e in entries if e[0].startswith("lib_")]
        c, t, tk, b = totals(lib)
        print(
            "  %-12s line %6s (%5d/%5d)  branch %6s (%5d/%5d)"
            % (name, pct(c, t), c, t, pct(tk, b), tk, b)
        )

    lib_entries = {n: e for n, e in merged.items() if n.startswith("lib_")}
    test_entries = {n: e for n, e in merged.items() if n.startswith("test_")}

    print("")
    print("Library modules (merged):")
    print("----------------------------------------------------")
    for name in sorted(lib_entries):
        source, _, lmap, bmap = lib_entries[name]
        lines = len(lmap)
        covered = sum(1 for x in lmap.values() if x > 0)
        branches = len(bmap)
        taken = sum(1 for x in bmap.values() if x > 0)
        if not lines:
            continue
        extra = ""
        if branches:
            extra = "  branch %6s (%4d / %5d)" % (
                pct(taken, branches),
                branches - taken,
                branches,
            )
        print(
            "  %-70s line %6s (%4d uncovered / %5d)%s"
            % (source, pct(covered, lines), lines - covered, lines, extra)
        )
    print("----------------------------------------------------")
    c, t, tk, b = totals(list(lib_entries.values()))
    print("MERGED LIBRARY line coverage: %d / %d = %s" % (c, t, pct(c, t)))
    print("MERGED LIBRARY branch coverage: %d / %d = %s" % (tk, b, pct(tk, b)))

    print("")
    print("Test code (merged):")
    print("----------------------------------------------------")
    for name in sorted(test_entries):
        source, _, lmap, _ = test_entries[name]
        lines = len(lmap)
        covered = sum(1 for x in lmap.values() if x > 0)
        if lines and lines - covered:
            print(
                "  %-70s line %6s (%4d uncovered / %5d)"
                % (source, pct(covered, lines), lines - covered, lines)
            )
    print("----------------------------------------------------")
    c, t, tk, b = totals(list(test_entries.values()))
    print("MERGED TEST line coverage: %d / %d = %s" % (c, t, pct(c, t)))
    print("MERGED TEST branch coverage: %d / %d = %s" % (tk, b, pct(tk, b)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
