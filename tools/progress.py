#!/usr/bin/env python3
"""Print a progress summary from objdiff's report.

    tools/progress.py [version]   (default: usa; run `ninja report` first)
"""

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# The README's game-only figures: the ARM9 program's game code and overlays
# 0, 1, 2, 5 and 6, from objdiff's report and the function sizes in
# symbols.txt.
GAME_FUNCTIONS = 3665
GAME_CODE_BYTES = 1065540


def count_complete_files(version):
    complete = 0
    total = 0
    for path in (ROOT / "config" / version / "arm9").rglob("delinks.txt"):
        text = path.read_text()
        for match in re.finditer(r"(?m)^(\S+\.c):\n((?:    .*\n?)+)", text):
            total += 1
            if re.search(r"(?m)^\s+complete\b", match.group(2)):
                complete += 1
    return complete, total


def percent(part, whole):
    return f"{part * 100 / whole:.2f}%"


def main():
    version = sys.argv[1] if len(sys.argv) > 1 else "usa"
    report_path = ROOT / f"build/{version}/report.json"
    if not report_path.exists():
        sys.exit(f"{report_path} is missing; run `ninja report` first")
    report = json.loads(report_path.read_text())
    measures = report["measures"]

    game_units = [u for u in report["units"] if not u["name"].startswith("_dsd_gap")]
    matched_functions = sum(int(u["measures"].get("matched_functions", 0) or 0) for u in game_units)
    matched_code = sum(int(u["measures"].get("matched_code", 0) or 0) for u in game_units)
    complete_code = sum(int(u["measures"].get("complete_code", 0) or 0) for u in game_units)
    complete_files, total_files = count_complete_files(version)

    print("Game only (ARM9 game code + overlays 0, 1, 2, 5, 6)")
    print("| Metric | Value |")
    print("|---|---:|")
    print(f"| Matched functions | {matched_functions:,} / {GAME_FUNCTIONS:,} "
          f"({percent(matched_functions, GAME_FUNCTIONS)}) |")
    print(f"| Game code bytes in C | {matched_code:,} / {GAME_CODE_BYTES:,} "
          f"({percent(matched_code, GAME_CODE_BYTES)}) |")
    print(f"| Files marked complete | {complete_files} / {total_files} |")
    print(f"| Linked game code | {complete_code:,} B "
          f"({percent(complete_code, GAME_CODE_BYTES)}) |")
    print()
    print("All modules (objdiff report.json)")
    print("| Metric | Value |")
    print("|---|---:|")
    total_functions = int(measures.get("total_functions", 0))
    total_code = int(measures.get("total_code", 0))
    all_functions = int(measures.get("matched_functions", 0))
    all_code = int(measures.get("matched_code", 0))
    print(f"| Matched functions | {all_functions:,} / {total_functions:,} "
          f"({percent(all_functions, total_functions)}) |")
    print(f"| Matched code | {all_code:,} / {total_code:,} "
          f"({percent(all_code, total_code)}) |")
    print(f"| objdiff complete_code_percent | "
          f"{float(measures.get('complete_code_percent', 0)):.2f}% |")


if __name__ == "__main__":
    main()
