#!/usr/bin/env python3
"""Run dsd objdiff and mark delinked library units as having no C base.

The game's files live under src/ and are compiled for comparison. Library
objects are delinked from the original and have no compiled object to compare
against, so their base path and decomp.me scratch data are removed here.
"""

import json
import subprocess
import sys
from pathlib import Path


def main() -> None:
    subprocess.run(sys.argv[1:], check=True)
    path = Path("objdiff.json")
    config = json.loads(path.read_text())
    for unit in config["units"]:
        if not (unit["name"].startswith("library/") or unit["name"].startswith("libs/")):
            continue
        unit.pop("base_path", None)
        unit.pop("scratch", None)
        unit.get("metadata", {}).pop("source_path", None)
    path.write_text(json.dumps(config))


if __name__ == "__main__":
    main()
