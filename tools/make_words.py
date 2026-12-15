"""Lists the things the library can back in library/words.json "nouns" (run after make_index.py and after a pregen build).

    python tools/make_words.py

noun -> what it is: "preset" (a saved streamer preset or alias), "body" (an actor tag), "hair" / "hat" / "head" /
"glasses" / "acc" (a part's name), "prop" / "level" / "critter" / "pickup" (room and world things by model name), "biome",
or "same as <word>" (engine/core/library.cpp SYNONYMS). Only the "nouns" block is rewritten; the hand-written rest of the file stays
byte for byte. The game reads presets and parts live (prompts.json, index.json); this list is the catalogue.
"""
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
WORDS = os.path.join(ROOT, "library", "words.json")
index = json.load(open(os.path.join(ROOT, "assets", "index.json"), encoding="utf-8"))
lib = json.load(open(os.path.join(ROOT, "library", "prompts.json"), encoding="utf-8"))
src = open(os.path.join(ROOT, "engine", "core", "library.cpp"), encoding="utf-8").read()

nouns = {}
for e in index:
    kind = e.get("kind")
    if kind == "streamer_part":
        for t in e["tags"]:
            nouns.setdefault(t, e["part"])
    elif kind == "actor" and e.get("rig") == "humanoid":
        for t in e.get("tags", []):
            nouns.setdefault(t, "body")
    elif kind in ("prop", "level_piece", "critter", "pickup"):
        nouns.setdefault(e["name"].replace("_", " "), {"level_piece": "level"}.get(kind, kind))
for area in ("game",):
    for r in lib.get(area, {}).values():
        for b in r.get("world", {}).get("biomes", []) + r.get("sandbox", {}).get("biomes", []):
            nouns.setdefault(b["name"], "biome")
for k, r in lib.get("streamer", {}).items():
    if r.get("by") in ("claude", "desk"):
        nouns[k] = "preset"  # a preset wins over a body tag of the same words
m = re.search(r"const Json SYNONYMS = (\{.*?\});\n", src, re.S)
for a, b in re.findall(r'\{"([^"]+)", "([^"]+)"\}', m.group(1) if m else ""):
    nouns.setdefault(a, "same as " + b)

text = open(WORDS, encoding="utf-8").read()
at = text.rfind('\t"nouns":')
block = '\t"nouns": {\n' + ",\n".join("\t\t%s: %s" % (json.dumps(k), json.dumps(nouns[k])) for k in sorted(nouns)) + "\n\t}\n}\n"
open(WORDS, "w", encoding="utf-8").write(text[:at] + block)
json.load(open(WORDS, encoding="utf-8"))  # still valid JSON
kinds = {}
for v in nouns.values():
    kinds[v.split(" ")[0]] = kinds.get(v.split(" ")[0], 0) + 1
print("nouns:", len(nouns), kinds)
