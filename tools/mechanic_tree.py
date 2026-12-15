import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "library" / "mechanics.json"
OUT = ROOT / "library" / "MECHANIC_TREE.md"


def build(mechs):
    by_id = {m["id"]: m for m in mechs}
    kids = {i: [] for i in by_id}
    missing = []
    for m in mechs:
        for n in m.get("needs", []):
            if ":" in n:
                continue
            if n in by_id:
                kids[n].append(m["id"])
            else:
                missing.append((m["id"], n))
    roots = [m["id"] for m in mechs if not any(n in by_id for n in m.get("needs", []))]
    return by_id, kids, roots, missing


def label(m):
    return "`%s` (%s, toggle: %s)" % (m["id"], m.get("status", "?"), "`%s`" % m["toggle"] if m.get("toggle") else "NONE")


def walk(i, by_id, kids, depth, path, lines):
    again = i in path
    lines.append("%s- %s%s" % ("  " * depth, label(by_id[i]), " (shown above, loop)" if again else ""))
    if again:
        return
    for k in sorted(kids[i]):
        walk(k, by_id, kids, depth + 1, path | {i}, lines)


def render(mechs):
    by_id, kids, roots, missing = build(mechs)
    lines = ["# Mechanic tree", "",
             "Made by `python tools/mechanic_tree.py` from `library/mechanics.json`; do not edit by hand.", "",
             "A mechanic sits under each mechanic it relies on (`needs`). Switching one off switches off everything under it.",
             "`toggle` is the game-record switch that turns it on or off; NONE means it cannot be switched yet.", ""]
    trunks = sorted(r for r in roots if kids[r])
    leaves = sorted(r for r in roots if not kids[r])
    lines += ["## Trees (%d mechanics that others rely on)" % len(trunks), ""]
    for r in trunks:
        walk(r, by_id, kids, 0, frozenset(), lines)
    lines += ["", "## Stand-alone (%d: rely on nothing, nothing relies on them)" % len(leaves), ""]
    lines += ["- %s" % label(by_id[r]) for r in leaves]
    done = sorted(m["id"] for m in mechs if m.get("status") == "done" and not m.get("toggle"))
    lines += ["", "## Done but no toggle yet (%d)" % len(done), "", ", ".join("`%s`" % d for d in done) or "none"]
    lines += ["", "## Needs that name no mechanic (%d)" % len(missing), ""]
    lines += ["- `%s` needs `%s`" % p for p in sorted(missing)] or ["none"]
    return "\n".join(lines) + "\n"


def selftest():
    mechs = [{"id": "a", "status": "done", "toggle": "x.a"}, {"id": "b", "needs": ["a"], "status": "done"},
             {"id": "c", "needs": ["b", "asset:rock", "ghost"]}, {"id": "d"}]
    by_id, kids, roots, missing = build(mechs)
    assert roots == ["a", "d"] and kids["a"] == ["b"] and kids["b"] == ["c"] and missing == [("c", "ghost")]
    text = render(mechs)
    assert "- `a` (done, toggle: `x.a`)\n  - `b` (done, toggle: NONE)\n    - `c`" in text
    assert "Done but no toggle yet (1)" in text


if __name__ == "__main__":
    selftest()
    mechs = json.loads(SRC.read_text(encoding="utf-8"))["mechanics"]
    text = render(mechs)
    if "--check" in sys.argv:
        sys.exit(0 if OUT.exists() and OUT.read_text(encoding="utf-8") == text else "MECHANIC_TREE.md is out of date: run python tools/mechanic_tree.py")
    OUT.write_text(text, encoding="utf-8")
    print("wrote %s: %d mechanics" % (OUT.relative_to(ROOT), len(mechs)))
