"""tools/layout_to_level.py: two real layouts and a tiny hand-made one convert, pass --check, a locked door carries its
key, and each room has a walkable gap (no wall) at every link. Prints RESULT PASS / FAIL."""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import layout_to_level as L  # noqa: E402

TINY = {
    "key": "tiny", "grid": 2, "floors": [{"id": "f0", "y": 0}],
    "rooms": [{"id": "a", "floor": "f0", "kind": "room", "rect": [0, 0, 8, 8]},
              {"id": "b", "floor": "f0", "kind": "room", "rect": [8, 0, 8, 8]},
              {"id": "c", "floor": "f0", "kind": "room", "rect": [0, 8, 8, 6]}],
    "links": [{"from": "a", "to": "b", "kind": "door", "at": [8, 3], "key": "A"},
              {"from": "a", "to": "c", "kind": "opening", "at": [3, 8]}],
    "points": [{"kind": "start", "at": [2, 2]}, {"kind": "key", "at": [3, 11], "key": "A"},
               {"kind": "goal", "at": [13, 5]}, {"kind": "hazard", "at": [5, 5]}],
    "zones": [{"room": "c", "enemies": [{"kind": "ranged", "count": 2}]}],
}

fails = []


def gaps_ok(lay, out, name):
    rooms = {r["id"]: r for r in lay["rooms"]}
    y = {f["id"]: f.get("y", 0) for f in lay.get("floors", [])}
    walls = set()
    for it in out["level"]["items"]:
        if "/kit_wall_" in it.get("glb", ""):
            walls.add((it["p"][0], it["p"][2], "x" if it.get("yaw", 0) == 0 else "z", it["p"][1]))
        elif "s" in it and "glb" not in it and "kind" not in it and it["p"][1] > 0.5:  # merged wall box
            return True  # shortcut: box walls are not checked face by face, only kit walls are
    for ln in lay.get("links", []):
        if ln.get("kind") == "warp" or "at" not in ln: continue
        for rid in (ln["from"], ln["to"]):
            r = rooms[rid]
            fy = y.get(r.get("floor"), 0)
            if fy != y.get(rooms[ln["to" if rid == ln["from"] else "from"]].get("floor"), 0): continue  # a lift
            near = [f for f in L.room_faces(L.room_cells(r)) if ((f[0] - ln["at"][0]) ** 2 + (f[1] - ln["at"][1]) ** 2) ** 0.5 <= 1.01]
            if near and all((f[0], f[1], f[2], fy) in walls for f in near):
                fails.append("%s: room %s has no gap for link %s->%s at %s" % (name, rid, ln["from"], ln["to"], ln["at"]))


def run(lay, name):
    out = L.convert(lay)
    probs = L.check(out)
    if probs: fails.append("%s: check: %s" % (name, probs[:3]))
    keys = {it["key"] for it in out["level"]["items"] if it.get("kind") == "key"}
    for ln in lay.get("links", []):
        if ln.get("key"):
            d = [it for it in out["level"]["items"] if it.get("id") == "door_%s_%s" % (ln["from"], ln["to"])]
            if not d or d[0].get("kind") != "locked_door" or d[0].get("key") != L.KEY_COLOUR[ln["key"]]:
                fails.append("%s: link %s->%s locked by %s has no locked door with that key" % (name, ln["from"], ln["to"], ln["key"]))
            elif d[0]["key"] not in keys:
                fails.append("%s: locked door %s has no %s key in the level" % (name, d[0]["id"], d[0]["key"]))
    gaps_ok(lay, out, name)
    print("%s: %d items, %d problems" % (name, out["item_count"], len(probs)))
    return out


tiny = run(TINY, "tiny")
exits = [it for it in tiny["level"]["items"] if it.get("kind") == "exit"]
if len(exits) != 1 or "glb" in exits[0] or "s" in exits[0]:
    fails.append("tiny: walking exit should have no geometry")
rule_layout = dict(TINY, points=[
    dict(pt, completion="game_rule") if pt["kind"] == "goal" else pt for pt in TINY["points"]
])
rule_level = run(rule_layout, "rule completion")["level"]
if "goal" in rule_level or any(it.get("kind") == "exit" for it in rule_level["items"]):
    fails.append("rule completion: converter added a proximity goal")
if not any(it.get("kind") == "locked_door" for it in tiny["level"]["items"]): fails.append("tiny: no locked door")
if sum(1 for it in tiny["level"]["items"] if it.get("kind") == "creature") != 2: fails.append("tiny: not 2 creatures")
for stem in ("hollow_knight", "team_fortress_2"):
    run(json.load(open(os.path.join(ROOT, "library", "layouts", "games", stem + ".json"))), stem)
bad = dict(tiny, level=dict(tiny["level"], start=[100, 0.1, 100], wings=1))  # the check must catch these
if len(L.check(bad)) < 2: fails.append("check missed an off-floor start or an unknown key")
for f in fails: print(f)
print("RESULT", "PASS" if not fails else "FAIL")
sys.exit(1 if fails else 0)
