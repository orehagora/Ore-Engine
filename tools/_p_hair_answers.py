"""Hair-part rewrites for the presets a p_* hair part unlocks (library/pregen/answers/streamer.json), and the hair
agent's proposed scores in a separate field "_proposed" (the judge sets "_score"). Re-reads the file right before
writing and changes only these keys of these presets (other agents edit the same file).
python tools/_p_answers.py words            apply REWRITE
python tools/_p_answers.py score file.json  {prompt: [score, why]} -> "_proposed", "_proposed_why"
"""
import json, os, sys
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
PATH = os.path.join(ROOT, "library", "pregen", "answers", "streamer.json")
# prompt: [(old words, new words), ...]
SP = [("spiky hair", "big spiky hair")]
REWRITE = {
    **{p: SP for p in ["jacksepticeye", "mercenary", "swordsman", "guy with white hair", "young swordsman with spiky hair",
                       "guy with blue hair", "man in a green coat", "jrpg mercenary", "anime boy with spiky hair",
                       "chibi platformer hero"]},
    "kid": [("bandana,", "bandana, big spiky hair,")],
    "retro arcade hero": [("red bandana,", "red bandana, big spiky hair,")],
    **{p: [("short hair", "short messy hair")] for p in ["mrbeast", "shroud", "markiplier", "hasanabi", "logan paul", "bear grylls",
                                                         "arnold schwarzenegger", "lionel messi", "the hulk", "bruce lee"]},
    **{p: [("high ponytail hair", "long high ponytail hair")] for p in ["red ninja", "black ninja", "white ninja", "blue ninja"]},
    "ninja": [("high ponytail hair", "long high ponytail hair"), ("long high ponytail hair,", "long high ponytail hair, black hair,")],
    "stealth ninja": [("high ponytail hair", "long high ponytail hair"), ("long high ponytail hair", "long high ponytail hair, black hair")],
    **{p: [("ponytail hair", "long ponytail hair")] for p in ["barista", "female mechanic", "woman with a ponytail"]},
    **{p: [("long braid hair", "thick braid hair")] for p in ["woman in a kimono", "elegant lady", "elsa"]},
    "battle mage with a braid": [("braid hair", "thick braid hair")],
    **{p: [("braid hair", "twin braids hair")] for p in ["witch", "green witch", "sorceress"]},
    **{p: [("long hair", "long straight hair")] for p in ["tyler1", "keanu reeves", "john wick", "rambo"]},
    **{p: [("messy hair", "long messy hair")] for p in ["sleepy streamer in pyjamas", "girl with blue hair", "girl with green hair", "sleepy girl", "girl in a hoodie"]},
    **{p: [("bun hair", "top bun hair")] for p in ["cinderella", "nurse", "paramedic"]},
    "woman in a yellow raincoat": [("hair up", "top bun hair"), ("top bun hair,", "top bun hair, brown hair,")],
    **{p: [("bob hair", "chin bob hair")] for p in ["spy", "stealth agent", "serious agent", "doctor"]},
    **{p: [("short hair", "faded buzz hair")] for p in ["ishowspeed", "ksi", "usain bolt"]},
    "eminem": [("buzz cut hair", "faded buzz hair")],
    **{p: [("quiff hair", "hero curl hair")] for p in ["superhero", "green superhero", "superman"]},
    **{p: [("twists hair, hairband", "jaw twists hair, sports headband"), ("jaw twists hair,", "jaw twists hair, black hair,")] for p in ["footballer", "football striker"]},
    "basketball player": [("hairband, twists hair", "sports headband, jaw twists hair"), ("jaw twists hair,", "jaw twists hair, black hair,")],
    "hero in a cape": [("quiff hair", "hero curl hair"), ("hero curl hair,", "hero curl hair, brown hair,")],
    **{p: [("messy hair", "wild frizzy hair")] for p in ["mad hatter", "mad scientist", "albert einstein"]},
}

if __name__ == "__main__":
    a = json.load(open(PATH, encoding="utf-8"))
    if sys.argv[1] == "words":
        for p, subs in REWRITE.items():
            r = a[p]["rewrite"]
            for old, new in subs:
                if new not in r: r = r.replace(old, new, 1)
            if r != a[p]["rewrite"]: print(p, "->", r)
            a[p]["rewrite"] = r
    else:
        for p, (s, why) in json.load(open(sys.argv[2], encoding="utf-8")).items():
            a[p]["_proposed"], a[p]["_proposed_why"] = s, why
    # the file's own layout: one preset per line
    open(PATH, "w", encoding="utf-8").write("{\n" + ",\n".join(json.dumps(k) + ": " + json.dumps(v) for k, v in a.items()) + "\n}\n")
