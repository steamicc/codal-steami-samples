#!/usr/bin/env python3
"""Write target-locked.json: target.json, with the current commit of each library.

Usage: python3 scripts/snapshot.py v0.2.0

It replaces `build.py -l` of CODAL, which pushes to main: here a snapshot goes through a pull
request (see README.md).
"""

import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def commit(url, name):
    """The commit of a branch or of a tag, on the server."""
    # An annotated tag has a second line, name^{}, with its commit.
    refs = [f"refs/heads/{name}", f"refs/tags/{name}", f"refs/tags/{name}^{{}}"]
    out = subprocess.run(
        ["git", "ls-remote", "--exit-code", url, *refs], check=True, capture_output=True, text=True
    ).stdout
    found = {ref: sha for sha, ref in (line.split() for line in out.splitlines())}
    return found.get(refs[2]) or found.get(refs[1]) or found[refs[0]]


def main():
    if len(sys.argv) != 2 or not re.fullmatch(r"v\d+\.\d+\.\d+", sys.argv[1]):
        sys.exit(__doc__)
    target = json.loads((ROOT / "target.json").read_text(encoding="utf-8"))
    for library in target["libraries"]:
        library["branch"] = commit(library["url"], library["branch"])
        print(library["name"], library["branch"])
    target["snapshot_version"] = sys.argv[1]
    text = json.dumps(target, indent=4, sort_keys=True) + "\n"
    (ROOT / "target-locked.json").write_text(text, encoding="utf-8")


if __name__ == "__main__":
    main()
