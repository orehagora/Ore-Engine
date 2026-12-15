"""tools/game_plan.py path / check / sweep in a scratch library (STREAM_LIBRARY) holding copies of the three library files.

    py -3.9 tests/game_plan_test.py          (prints ok/FAIL lines and RESULT PASS / FAIL)
"""
import copy
import json
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOL = os.path.join(ROOT, "tools", "game_plan.py")
fails = 0


def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    fails += 0 if ok else 1


lib = tempfile.mkdtemp(prefix="game_plan_test_")
env = dict(os.environ, STREAM_LIBRARY=lib)


def run(*args):
    p = subprocess.run([sys.executable, TOOL] + list(args), capture_output=True, text=True, env=env, timeout=60)
    return p.returncode, p.stdout.strip()


try:
    for name in ("mechanics.json", "prompts.json", "genres.json", "titles.json"):
        shutil.copy(os.path.join(ROOT, "library", name), lib)  # read-only copies
    mech = json.load(open(os.path.join(lib, "mechanics.json"), encoding="utf-8"))["mechanics"][0]["id"]
    record = sorted(json.load(open(os.path.join(lib, "prompts.json"), encoding="utf-8"))["game"])[0]
    base = json.load(open(os.path.join(lib, "genres.json"), encoding="utf-8"))["bases"][0]["genre"]

    for prompt, slug in [
        (" WoW! ", "world_of_warcraft"),
        ("BOI", "the_binding_of_isaac_rebirth"),
        ("binding of isaac", "the_binding_of_isaac"),
        ("The Binding of Isaac: Rebirth", "the_binding_of_isaac_rebirth"),
    ]:
        check(run("resolve-title", prompt) == (0, slug), "resolve-title: " + prompt.strip() + " -> " + slug)
    check(run("resolve-title", "wow what a lovely place")[0] == 1, "resolve-title: aliases match whole prompts")

    code, out = run("path", "  Spooky   FOREST walk!! ")
    code2, out2 = run("path", "spooky forest walk!!")
    check(code == 0 and out == out2 and os.path.dirname(out) == os.path.join(lib, "games")
          and os.path.basename(out).startswith("spooky-forest-walk-") and len(os.path.basename(out)) == len("spooky-forest-walk-") + 8 + 5,
          "path: same file for the same normalised prompt, tokens + 8 hex: " + out)
    code, out = run("path", "x" * 70 + " y")
    check(len(os.path.basename(out)) == 60 + 1 + 8 + 5, "path: tokens cut to 60 chars: " + os.path.basename(out))

    good = {"prompt": "Spooky forest walk", "key": "spooky forest walk", "stage": 2, "passed": True, "base_genre": base,
            "title_ref": "slender", "mechanics": [{"id": mech, "from": "base", "score": 70}, {"id": mech, "from": "prompt", "score": 90}],
            "removed": [mech], "features": ["fog that rolls in"], "layout_style": "loop", "ui": {"title": "Pine Hollow"},
            "levels": [{"id": "l1", "name": "The Old Path", "record": record, "goal": "reach the cabin", "needs": [mech], "match": 92}],
            "achievements": ["first steps"], "missing": []}

    def plan(name, change):
        p = copy.deepcopy(good)
        change(p)
        f = os.path.join(lib, "games", name + ".json")
        os.makedirs(os.path.dirname(f), exist_ok=True)
        json.dump(p, open(f, "w", encoding="utf-8"))
        return f

    code, out = run("check", plan("good", lambda p: None))
    check(code == 0, "a good plan passes (title_ref may hold a game name, it is never shown): " + out)
    bad = {
        "unknown mechanic": lambda p: p["mechanics"].append({"id": "no-such-mechanic", "from": "base", "score": 90}),
        "prompts.json game key": lambda p: p["levels"][0].update(record="no such record"),
        "not a base": lambda p: p.update(base_genre="Kart racer"),
        "under 85": lambda p: p["mechanics"].append({"id": mech, "from": "prompt", "score": 84}),
        "match is 89": lambda p: p["levels"][0].update(match=89),
        "missing is not empty": lambda p: p.update(missing=["grappling-hook"]),
        "'doom' on screen": lambda p: p["levels"][0].update(name="Doom Gate"),
        "'zelda' on screen": lambda p: p.update(features=["a zelda-ish sword"]),
        "'minecraft' on screen": lambda p: p.update(ui={"menu": ["Play", "MINECRAFT mode"]}),
    }
    for i, (want, change) in enumerate(bad.items()):
        code, out = run("check", plan("bad%d" % i, change))
        check(code != 0 and want in out and len(out.splitlines()) == 1, "refused (%s): %s" % (want, out))
    code, out = run("check", plan("bad_two", lambda p: p.update(base_genre="nope", missing=["x"])))
    check(code != 0 and len(out.splitlines()) == 2, "one line per problem: " + " | ".join(out.splitlines()))
    code, out = run("check", plan("not_passed", lambda p: (p.update(passed=False, missing=["grappling-hook"]), p["levels"][0].update(match=40, needs=["grappling-hook"]))))
    check(code == 0, "an unpassed plan may have low matches and missing mechanics (needs may name a missing one): " + out)
    fuller = lambda p: (p.update(stage=1, passed=False, title="celeste", missing=["level: areas 2 to 9 (chapters)"],
                                 achievements=[{"kind": "wins", "at": "/wins"}], ui=[{"mechanic": mech, "kind": "bar", "label": "HEALTH"}]),
                        p.update(levels=[{"id": "area1", "name": "Area 1", "level": "res://library/layouts/levels/celeste.json", "match": 0, "needs": []}]))
    code, out = run("check", plan("fuller", fuller))
    check(code == 0, "a stage-1 plan from a known title passes (its area names a converted level, not a record; kinds from titles.json): " + out)
    for want, change in [("does not exist", lambda p: p["levels"][0].update(level="res://library/layouts/levels/nope.json")),
                         ("does not exist", lambda p: p["levels"][0].update(record=record, level="res://library/layouts/levels/nope.json")),
                         ("not in titles.json kinds", lambda p: p.update(achievements=[{"kind": "nope"}])), ("not in titles.json", lambda p: p.update(title="nope"))]:
        code, out = run("check", plan("fuller_bad", lambda p: (fuller(p), change(p))))
        check(code != 0 and want in out and len(out.splitlines()) == 1, "refused (%s): %s" % (want, out))
    os.remove(os.path.join(lib, "games", "fuller_bad.json"))
    plan("stage1", lambda p: p.update(stage=1))
    code, out = run("sweep")
    lines = out.splitlines()
    check(code == 0 and lines[:2] == ["stage 1  PASS  fuller.json", "stage 1  PASS  stage1.json"] and "stage 2  PASS  good.json" in lines and "stage 2  FAIL  bad0.json" in lines
          and len(lines) == len(bad) + 5, "sweep lists every plan by stage with PASS / FAIL: " + " | ".join(lines))
finally:
    shutil.rmtree(lib, ignore_errors=True)
print("RESULT", "PASS" if fails == 0 else "FAIL (%d)" % fails)
sys.exit(1 if fails else 0)
