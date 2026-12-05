#!/usr/bin/env python3
"""Regenerate compile_commands.json for clangd (Cursor / VS Code)."""

from __future__ import annotations

import json
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SKIP_DIRS = {".git", "libs", "node_modules", ".venv", "build"}
INCLUDES = (
    f"-std=c++26 "
    f"-I{ROOT / 'libs' / 'z3' / 'include'} "
    f"-I{ROOT / 'libs' / 'md5' / 'include'}"
)


def main() -> None:
    entries: list[dict[str, str]] = []
    for dirpath, dirnames, filenames in os.walk(ROOT):
        dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
        for name in filenames:
            if not name.endswith(".cpp"):
                continue
            path = Path(dirpath) / name
            if path == Path(__file__):
                continue
            directory = str(path.parent)
            entries.append(
                {
                    "directory": directory,
                    "file": str(path),
                    "command": f"clang++ {INCLUDES} -c {name}",
                }
            )
    entries.sort(key=lambda e: e["file"])
    out = ROOT / "compile_commands.json"
    out.write_text(json.dumps(entries, indent=2) + "\n", encoding="utf-8")
    print(f"Wrote {len(entries)} entries to {out}")


if __name__ == "__main__":
    main()