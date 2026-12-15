"""tools/level_layout.py check / render / sheet on small layouts written to a scratch folder.

    py -3.9 tests/level_layout_test.py          (prints ok/FAIL lines and RESULT PASS / FAIL)
"""
import copy
import json
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOL = os.path.join(ROOT, "tools", "level_layout.py")
fails = 0


def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    fails += 0 if ok else 1


def run(*args):
    p = subprocess.run([sys.executable, TOOL] + list(args), capture_output=True, text=True, timeout=120)
    return p.returncode, p.stdout.strip()


GOOD = {
    "key": "archetype:test", "title": "test chain", "archetype": "room_chain", "grid": 2,
    "floors": [{"id": "f0", "y": 0, "label": "ground"}, {"id": "f1", "y": 4, "label": "upper"}],
    "rooms": [
        {"id": "r1", "floor": "f0", "kind": "room", "label": "START ROOM", "rect": [0, 0, 12, 10]},
        {"id": "r2", "floor": "f0", "kind": "corridor", "label": "HALL", "rect": [12, 4, 10, 2]},
        {"id": "r3", "floor": "f0", "kind": "arena", "label": "ARENA", "rect": [22, 0, 14, 14]},
        {"id": "r4", "floor": "f1", "kind": "boss", "label": "TOP ROOM", "rect": [22, 0, 14, 14]},
    ],
    "links": [
        {"from": "r1", "to": "r2", "kind": "door", "at": [12, 5]},
        {"from": "r2", "to": "r3", "kind": "door", "at": [22, 5], "key": "A"},
        {"from": "r3", "to": "r4", "kind": "lift", "at": [34, 12], "oneway": True},
    ],
    "points": [
        {"kind": "start", "at": [3, 3]}, {"kind": "key", "key": "A", "at": [9, 8]},
        {"kind": "checkpoint", "at": [24, 2]}, {"kind": "goal", "floor": "f1", "at": [29, 7]},
        {"kind": "pickup", "at": [16, 5], "count": 3},
    ],
    "zones": [{"room": "r3", "enemies": [{"kind": "melee", "count": 4}]}],
    "route": ["r1", "r2", "r3", "r4"],
    "notes": ["a test"], "mechanics": ["keys-and-doors"],
}

tmp = tempfile.mkdtemp(prefix="level_layout_test_")
try:
    def write(name, data):
        f = os.path.join(tmp, name + ".json")
        json.dump(data, open(f, "w", encoding="utf-8"))
        return f

    code, out = run("check", write("good", GOOD))
    check(code == 0 and out == "ok", "a good layout passes check (%s)" % out.replace("\n", " | "))

    bad = copy.deepcopy(GOOD)  # the key behind its own door
    bad["points"][1]["at"] = [30, 8]
    code, out = run("check", write("softlock", bad))
    check(code == 1 and "soft-lock" in out, "a key behind its own door is a soft-lock")

    bad = copy.deepcopy(GOOD)
    bad["rooms"][1]["rect"] = [10, 4, 12, 2]
    code, out = run("check", write("overlap", bad))
    check(code == 1 and "overlap" in out, "overlapping rooms fail")

    bad = copy.deepcopy(GOOD)
    bad["links"] = bad["links"][:2]
    code, out = run("check", write("nogoal", bad))
    check(code == 1 and "GOAL not reachable" in out, "an unreachable goal fails")

    bad = copy.deepcopy(GOOD)
    bad["rooms"][0]["rect"] = [1, 0, 11, 10]
    bad["points"] = [p for p in bad["points"] if p["kind"] != "start"]
    code, out = run("check", write("grid", bad))
    check(code == 1 and "off the" in out and "START missing" in out, "off-grid corners and a missing START fail")

    bad = copy.deepcopy(GOOD)
    bad["key"], bad["rooms"][2]["label"] = "dark_souls", "DOOM ARENA"
    code, out = run("check", write("banned", bad))
    check(code == 1 and "banned word" in out, "a game name in a label fails")

    # v2: outlines and props
    code, out = run("v2", write("gen", GOOD))
    v2f = os.path.join(tmp, "gen.v2.json")
    v2 = json.load(open(v2f, encoding="utf-8")) if os.path.exists(v2f) else {}
    check(code == 0 and os.path.getsize(os.path.join(tmp, "gen.v2.png")) > 5000, "v2 writes <key>.v2.json and .v2.png")
    check(any("poly" in r and "rect" not in r for r in v2.get("rooms", [])), "v2 gives at least one room an outline polygon")
    kinds = {p["kind"] for p in v2.get("props", [])}
    check({"spawn", "crate", "checkpoint"} <= kinds and len(v2.get("props", [])) >= 5, "v2 places props, enemy spawns among them (%s)" % sorted(kinds))
    code, out = run("check", v2f)
    check(code == 0 and out == "ok", "the v2 layout passes check: links on shared edges, route walkable (%s)" % out.replace("\n", " | "))
    first = open(v2f, encoding="utf-8").read()
    run("v2", write("gen", GOOD))
    check(open(v2f, encoding="utf-8").read() == first, "v2 is seeded from the key: a rerun gives the same json")

    wall = {"kind": "wall", "at": [17, 5], "size": [2, 2], "yaw": 0, "h": 1.5, "room": "r2"}
    bad = dict(copy.deepcopy(GOOD), props=[wall])
    code, out = run("check", write("blocked", bad))
    check(code == 1 and "route blocked" in out, "a wall across the corridor blocks the route and fails")
    gap = dict(wall, kind="gap", h=-2)
    code, out = run("check", write("gap", dict(copy.deepcopy(GOOD), props=[gap])))
    check(code == 0, "a 2 m jump gap across the corridor does not block it (%s)" % out.replace("\n", " | "))
    crate = {"kind": "crate", "at": [5, 7], "size": [0.9, 0.9], "yaw": 0, "h": 0.8, "room": "r1"}
    code, out = run("check", write("outside", dict(copy.deepcopy(GOOD), props=[dict(crate, at=[50, 50])])))
    check(code == 1 and "outside room" in out, "a prop outside its room fails")
    code, out = run("check", write("overlap2", dict(copy.deepcopy(GOOD), props=[crate, dict(crate, at=[5.5, 7])])))
    check(code == 1 and "overlaps" in out, "overlapping props fail")

    # open air: cliff-drop edges, plateau heights, ramps; the level record gets no walls
    one = copy.deepcopy(GOOD)
    one["floors"], one["rooms"] = one["floors"][:1], one["rooms"][:3]
    one["links"], one["route"] = one["links"][:2], ["r1", "r2", "r3"]
    one["points"][3] = {"kind": "goal", "at": [29, 7]}
    code, out = run("v2", write("air", one), "--open-air")
    air = json.load(open(os.path.join(tmp, "air.v2.json"), encoding="utf-8"))
    ys = [r.get("y") for r in air["rooms"]]
    check(air.get("edge") == "drop" and ys == sorted(ys) and ys[-1] == 4 and any(ln["kind"] == "ramp" for ln in air["links"]),
          "--open-air: every edge a drop, heights rise along the route %s, a ramp where the height steps" % ys)
    code, out = run("check", os.path.join(tmp, "air.v2.json"))
    check(code == 0, "the open-air layout passes check (%s)" % out.replace("\n", " | "))
    rec = os.path.join(tmp, "air_level.json")
    p = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "layout_to_level.py"), os.path.join(tmp, "air.v2.json"), rec],
                       capture_output=True, text=True, timeout=120)
    items = json.load(open(rec))["level"]["items"] if p.returncode == 0 else []
    check(items and not any("kit_wall" in it.get("glb", "") for it in items) and any("kit_ramp" in it.get("glb", "") for it in items),
          "a drop-edged level record has no wall pieces and has its ramps %s" % p.stderr[-300:])
    bad = dict(copy.deepcopy(GOOD), edge="lava")
    code, out = run("check", write("edge", bad))
    check(code == 1 and "unknown edge" in out, "an unknown edge kind fails")

    code, out = run("render", write("pic", GOOD))
    png = os.path.join(tmp, "pic.png")
    check(code == 0 and os.path.exists(png) and os.path.getsize(png) > 5000, "render writes a non-empty PNG")
    code, out = run("sheet", tmp)
    check(code == 0 and os.path.getsize(os.path.join(tmp, "_sheet.png")) > 5000, "sheet writes a contact sheet")
finally:
    shutil.rmtree(tmp, ignore_errors=True)

print("RESULT %s" % ("PASS" if not fails else "FAIL (%d)" % fails))
sys.exit(1 if fails else 0)
