"""tools/make_titles.py: library/titles.json is what the script makes, every entry is well formed, and nothing outside
an entry's keys names a game (originality rule).

    py -3.9 tests/make_titles_test.py          (prints ok/FAIL lines and RESULT PASS / FAIL)
"""
import json
import os
import re
import shutil
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import make_titles as mt  # noqa: E402

fails = 0


def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    fails += 0 if ok else 1


tmp = tempfile.mkdtemp(prefix="make_titles_test_")
try:
    mt.OUT = os.path.join(tmp, "titles.json")
    mt.main()
    made = json.load(open(mt.OUT, encoding="utf-8"))
    kept = json.load(open(os.path.join(ROOT, "library", "titles.json"), encoding="utf-8"))
    check(made == kept, "library/titles.json is what the script makes now (rerun tools/make_titles.py after the breakdowns change)")
    t = made["titles"]
    stems = {os.path.splitext(f)[0] for d in ("games", "review")
             for f in os.listdir(os.path.join(ROOT, "library", "titles", d)) if f.endswith(".md")}
    breakdowns = {stem for stem in stems if not stem.endswith("_source")}
    check(set(t) == breakdowns, "one entry per breakdown (%d of %d)" % (len(t), len(breakdowns)))
    check("portal_2_source" not in t, "the Portal 2 source-study document does not become a catalogue title")
    known = {m["id"] for m in json.load(open(os.path.join(ROOT, "library", "mechanics.json"), encoding="utf-8"))["mechanics"]}
    bad = [s for s, e in t.items() if not e["keys"] or not set(e["mechanics"]) <= known or not set(e["achievements"]) <= set(made["kinds"])
           or (e["level"] and not os.path.exists(os.path.join(ROOT, e["level"][len("res://"):])))]
    check(not bad, "every entry has keys, known mechanic ids, known kinds and a level file that exists: %s" % bad[:5])
    check(set(made["kind_of"]) <= known and set(made["ui_of"]) <= known and all(k in made["kinds"] for ks in made["kind_of"].values() for k in ks),
          "the kind_of and ui_of tables name catalogue mechanics and known kinds")
    c = t["celeste"]
    check(c["archetype"] == "side_scroll_stage" and c["level"] == "res://library/layouts/levels/celeste.json" and "dash" in c["mechanics"]
          and "wins" in c["achievements"], "celeste: side-scroll stage, its converted level, the dash, and a win for the level's goal")
    s = t["slay_the_spire"]
    check({"deck-building", "turn-based"} <= set(s["mechanics"]) and "cards" in s["achievements"] and s["archetype"] == "node_map",
          "slay the spire: deck building and turns, a cards kind, node map")
    aliases = [a["word"].lower() for a in json.load(open(os.path.join(ROOT, "library", "genres.json"), encoding="utf-8"))["aliases"] if len(a["word"]) >= 4]
    names = [(a, re.compile(r"(?<![a-z0-9])%s(?![a-z0-9])" % re.escape(a))) for a in aliases]
    shown = [(stem, m) for stem, e in t.items() for m in e.get("models", [])]
    leaks = [(stem, m) for stem, m in shown if any(rx.search(m.lower()) for _, rx in names)]
    check(not leaks, "no model line names a game (%d lines): %s" % (len(shown), leaks[:3]))
    text = "## 4. Level layout and count\n\n- Style: rooms\n- **Count**: 24 missions in the campaign\n\n## 5. AI\n"
    check(mt.count(text) == {"n": 24, "of": "missions"} and mt.count("## 4. x\n- Count: none stated\n") is None, "section 4 count: 24 missions; none when not stated")
    check(mt.heading("# Breakdown: Don't Starve (2013, x)\n") == "dont starve" and mt.heading("# Rocket League: template breakdown (review)\n") == "rocket league",
          "heading names in the engine's token form")
finally:
    shutil.rmtree(tmp, ignore_errors=True)
print("RESULT", "PASS" if fails == 0 else "FAIL (%d)" % fails)
sys.exit(1 if fails else 0)
