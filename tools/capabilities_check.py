"""Has the owner's "Engine capabilites.md" changed since we last folded it into our own docs?

    python tools/capabilities_check.py            prints "unchanged" or the diff (run at every session start)
    python tools/capabilities_check.py --accept   after our docs are updated: remember this version as seen

The owner's file is only ever READ here. Our copy of the last seen version is engine/judging/capabilities_seen.md.
"""
import difflib
import os
import shutil
import sys

from local_paths import local_path

OWNER = os.path.join(local_path("ORE_VAULT", "vault"), "Engine capabilites.md")
SEEN = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "engine", "judging", "capabilities_seen.md")


def lines(path):
    return open(path, encoding="utf-8").read().splitlines() if os.path.exists(path) else []


def main(argv):
    if not os.path.exists(OWNER):
        print("capabilities check: owner's file not found at %s" % OWNER)
        return 1
    if "--accept" in argv:
        shutil.copyfile(OWNER, SEEN)  # copies owner -> ours, never the other way
        print("capabilities check: this version is now the one seen")
        return 0
    diff = list(difflib.unified_diff(lines(SEEN), lines(OWNER), "seen", "owner's file now", lineterm="", n=1))
    if not diff:
        print("capabilities check: Engine capabilites.md unchanged since it was last folded into our docs")
        return 0
    print("capabilities check: the owner CHANGED Engine capabilites.md. Never edit that file. Fold these changes into our own docs "
          "(.claude/agents/ore-game-programmer.md, docs/KNOWN_ISSUES.md owner decisions, the briefs in engine/judging/), then run this with --accept:")
    print("\n".join(diff))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
