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

if errors:
    for e in errors:
        print(e, file=sys.stderr)
    sys.exit(1)
print(f"spec_check: {len(anchors)} unique anchors")
