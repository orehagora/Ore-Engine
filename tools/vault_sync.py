"""Keep the owner's Obsidian vault copy of this project's notes current (owner, 29 Nov 2026).

    python tools/vault_sync.py          copy every changed tracked .md file into the vault, same folders
    python tools/vault_sync.py --dry    only say what would be copied

One way only: repo -> vault. Nothing in the vault is deleted, and the owner's own files there are never
written: "Engine capabilites.md" and anything that is not a tracked .md of this repo. This is the ONLY
thing allowed to write under the vault (ORE_VAULT in local_paths.json).
"""
import filecmp
import os
import shutil
import subprocess
import sys

from local_paths import local_path

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VAULT = os.path.normpath(local_path("ORE_VAULT", "vault"))
OWNERS = {"engine capabilites.md"}  # the owner's files in that folder: never touched


def tracked_md():
    out = subprocess.run(["git", "-C", ROOT, "ls-files", "-z", "*.md"], capture_output=True, check=True).stdout
    for rel in out.decode("utf-8").split("\0"):
        # dot-folders (.claude) are hidden in Obsidian and hold agent rules, not notes
        if rel and not rel.startswith(".") and os.path.basename(rel).lower() not in OWNERS:
            yield rel


def main(argv):
    if not os.path.isdir(VAULT):
        print("vault sync: %s not found, nothing copied" % VAULT)
        return 0
    dry, copied = "--dry" in argv, []
    for rel in tracked_md():
        src, dst = os.path.join(ROOT, rel), os.path.join(VAULT, rel)
        assert os.path.commonpath([os.path.abspath(dst), VAULT]) == VAULT, rel  # never outside the project's vault folder
        if not os.path.isfile(src) or (os.path.isfile(dst) and filecmp.cmp(src, dst, shallow=False)):
            continue
        if not dry:
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile(src, dst)
        copied.append(rel)
    print("vault sync: %s%d note(s)%s" % ("would copy " if dry else "copied ", len(copied),
                                           (": " + ", ".join(copied[:6]) + (" ..." if len(copied) > 6 else "")) if copied else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
