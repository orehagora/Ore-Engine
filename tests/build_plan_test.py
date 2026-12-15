"""tools/build_plan.py reads of a breakdown, on short made-up breakdowns injected into the real library read (nothing is written).

    py -3.9 tests/build_plan_test.py          (prints ok/FAIL lines and RESULT PASS / FAIL)
"""
import atexit
import json
import os
import re
import shutil
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import build_plan as B  # noqa: E402

fails = 0


def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    fails += 0 if ok else 1


L = B.Lib()
tmp = tempfile.mkdtemp(prefix="build_plan_test_", dir=os.path.join(ROOT, "tests"))  # same drive: the plan writes paths relative to the repo
atexit.register(shutil.rmtree, tmp, True)  # gone even when a check raises
TABLE = "| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |\n|---|---|---|---|---|\n"


def fake(stem, s1="A made-up game.", s2="1. **Running**: you run.\n", s3="- **Setting**: a forest.", s4="", s6="", s8="", arch="room_chain", pad=160, extra=""):
    body = "# Breakdown: Madeup (2026)\n\n%s\n## 1. Core idea\n\n%s\n\n## 2. Mechanics\n\n%s\n## 3. Themes\n\n%s\n\n## 4. Level layout and count\n\n%s\n\n## 5. AI\n\nnone\n\n" \
           "## 6. Goals and achievements\n\n%s\n\n## 7. Renamed\n\nnone\n\n## 8. Match\n\n%s\n\n## 9. To build\n\nnone\n\n## 10. Not verified\n\n" % (extra, s1, s2, s3, s4, s6, s8)
    body += "filler line\n" * max(0, pad - body.count("\n"))
    p = os.path.join(tmp, stem + ".md")
    open(p, "w", encoding="utf-8").write(body)
    L.files[stem] = p
    L.titles[stem] = {"archetype": arch}
    return B.analyse(L, stem)


# 1. TIME: seconds, and a word between number and unit
for s, want in (("about 30 seconds a run", True), ("10 to 40 real minutes", True), ("5-10 minutes (memory)", True), ("2 hours", True),
                ("a 200 s limit", True), ("about 10 rooms", False)):
    check(bool(B.TIME_RX.search(s)) == want, "TIME %r -> %s" % (s, want))

# 2. HEAD: 115 lines; INSUFFICIENT INFORMATION is never thin for length alone
g = fake("zz_short", pad=100)
check(any("whole breakdown is short" in x for x in g["thin"]), "HEAD: a 100-line file is flagged short")
g = fake("zz_ok", pad=120)
check(not any("whole breakdown is short" in x for x in g["thin"]), "HEAD: a 120-line file is not flagged short")
g = fake("zz_insuf", pad=100, extra="**INSUFFICIENT INFORMATION.** Little is public.\n")
check(g["insufficient"] and not any("whole breakdown is short" in x for x in g["thin"]), "HEAD: INSUFFICIENT INFORMATION -> insufficient, not short")

# 3. GOAL: Goal, Win and Lose on one line; a goal line that names achievements is not cut off
gl = B.goals("## 6. Goals\n\n**Goal**: reach the end. **Win**: the final door. **Lose**: health 0.\n\nAchievements:\n1. Finish the first map.\n")
check([x.split(":")[0] for x in gl] == ["Goal", "Win", "Lose"], "GOAL: three labels on one line -> %s" % [x.split(":")[0] for x in gl])
gl = B.goals("## 6. Goals\n\n- **Goal**: finish every map and earn the achievements.\n\nAchievement kinds:\n1. Finish.\n")
check(len(gl) == 1 and gl[0].startswith("Goal"), "GOAL: a goal line naming achievements is kept")
gl = B.goals("## 6. Goals\n\n- Win: reach the end; Lose: none; die and retry.\n- **Win**: all maps. Lose: health 0.\n")
check([x.split(":")[0] for x in gl] == ["Win", "Lose", "Win", "Lose"], "GOAL: plain labels split too -> %s" % gl)

# 4. ACH1: crafting counts, only/each/all no longer reject, the file's own list wins
check(bool(B.UNIT1.search("Start crafting a first tool")), "ACH1: 'crafting' reads as unit 1")
for a in ("Open the only gate in the first area", "Kill each guard in the first room", "Collect all coins in the first level"):
    check(bool(B.UNIT1.search(a)) and not B.LATER.search(a), "ACH1: %r is a unit 1 achievement" % a)
check(bool(B.LATER.search("Finish all levels on hard")), "ACH1: 'all levels' still waits for later")
s6 = "**Goal**: win.\n\n**Unit 1 must-complete** (each one a check can tell is done):\n- Reach the exit.\n- Pick up the axe;\n- Achievement kinds (our words):\n  1. Finish the first map.\n"
check(B.must_complete("## 6. G\n\n" + s6) == ["Reach the exit", "Pick up the axe"], "ACH1: must-complete list read, stops at the achievement list")
g = fake("zz_mc", s6=s6 + "\nAchievements:\n1. Finish the first map.\n2. Win a match.\n")
check(g["u1"] == ["Reach the exit", "Pick up the axe"], "ACH1: the must-complete list is preferred over the regex")

# 5. Places: unit 1's own row and line; negations; abstract arenas
row = TABLE + "| 1 | Map 1: a moon research base with a hangar | small | about 5-10 minutes | doors |\n| 2-4 | Maps 2-4: a forest | medium | 10 minutes | keys |\n"
g = fake("zz_place", s3="- **Setting**: a forest and a castle.", s4=row + "\n**Unit 1 for our build**: map 1, a small research base.\n")
check(g["u1_places"][:1] == ["sci-fi base"], "PLACE: unit 1 row and line give sci-fi base, not section 3's forest -> %s" % g["u1_places"])
check(g["unit"] == "map" and g["count"] == 4, "UNIT: unit word and count from the table -> %s %s" % (g["unit"], g["count"]))
check(json.loads(re.search(r"```json\n(.*?)\n```", B.plan_md(L, g, {"engine:trial": 1}, {}, {"zz_place": set()}), re.S).group(1))["levels"][0]["minutes"] == "about 5-10 minutes",
      "TIME: unit 1 first-time minutes in the plan file")
g = fake("zz_neg", s4=TABLE + "| 1 | Level 1: a cave, no towns and no castle | small | 5 minutes | x |\n")
check(g["u1_places"] == ["cave"], "PLACE: 'no towns' does not count -> %s" % g["u1_places"])
g = fake("zz_abs", s4=TABLE + "| 1 | Wave 1 (abstract black arena) | 15 chasers | 1 minute | x |\n")
check(g["u1_places"] == [B.ABSTRACT] and not any("place" in x for x in g["thin"]), "PLACE: abstract arena -> %s" % g["u1_places"])

# 6. Sport places only with sport words
check(B.place_hits("Match 1: a tennis court with a net", True) == ["sports ground or track"], "PLACE: tennis court")
check(B.place_hits("Bout 1: the ring in an indoor arena", True, "a boxing game")[:1] == ["sports ground or track"], "PLACE: ring with boxing context")
check("sports ground or track" not in B.place_hits("Downtown: city streets and the ring road", True, "a racing game"), "PLACE: 'ring road' is not a ring")
check("sports ground or track" not in B.place_hits("a field of wheat beside the farm", True), "PLACE: a farm field is no sports field")

# 7. Kind: generated levels are not a fixed chain; the unit word comes from the table
g = fake("zz_gen", s1="Levels are generated each run.", s4=TABLE + "| 1 | Floor 1: a dungeon | 9 rooms | 3 minutes | x |\n", arch="dungeon_floors")
check(g["kind"] == "generated levels" and g["unit"] == "floor", "KIND: generated levels, unit floor -> %s, %s" % (g["kind"], g["unit"]))
g = fake("zz_gen2", s1="Not procedural: every level is hand-built.", arch="dungeon_floors")
check(g["kind"] == "fixed chain", "KIND: 'not procedural' stays a fixed chain")

# 8. Valorant: places from its unit table now that hand.json no longer empties them
g = B.analyse(L, "valorant")
check("city street" in g["u1_places"], "PLACE: valorant unit 1 -> %s" % g["u1_places"])

# 9. Mechanic matching: (new mechanic), bracket stems, name parts of ids without words
s2 = "1. **Spinning blades (new mechanic)**: blades round you.\n2. **Hit things (melee)**: swing.\n3. **Locked doors**: need keys.\n"
g = fake("zz_mech", s2=s2)
ids = [i for i, _ in g["mechs"]]
check(g["new_mechs"] == ["Spinning blades"] and "Spinning blades (new mechanic)" not in g["unmapped"], "MECH: new mechanic listed apart")
check("melee-attack" in ids, "MECH: '(melee)' matches 'melee attacks' by stem")
check("keys-and-doors" in ids, "MECH: 'Locked doors' matches the name part of 'keys and locked doors'")
check(not g["unmapped"], "MECH: nothing unmapped -> %s" % g["unmapped"])

# section 8 share
check(B.share80("## 8. M\n\n**Counts**: 10 rows. At 80 or more: 3 of 10 (30%) (was 1 of 10, 10%).\n")[0] == "30%", "SHARE: section 8 count read")

print("RESULT", "PASS" if fails == 0 else "FAIL (%d)" % fails)
