"""Rebuilds assets/index.json (the lookup the skill searches) from every sidecar .json under assets/.
python tools/make_index.py"""
import glob, json, os
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
ACTORS = {
 "t33_radio": ("woman, shoulder-length swept hair, headset over the ears, field jacket with pockets, scarf, slim trousers, tall boots, clipboard", ["woman", "streamer", "headset", "headphones", "gamer", "jacket", "scarf", "boots", "operator"]),
 "cadet": ("man, short swept hair, uniform jacket with stand-up collar, baggy trousers", ["man", "guy", "uniform", "cadet", "soldier", "student", "plain"]),
 "t35_garage": ("woman, ponytail, short-sleeved open shirt over a vest, wide jeans, spanner", ["woman", "mechanic", "garage", "casual", "jeans", "shirt", "ponytail"]),
 "t34_library": ("woman, dark bob, cardigan, long skirt, book held to the chest", ["woman", "librarian", "teacher", "book", "skirt", "cardigan", "bob"]),
 "t34_signal": ("man, knitted cap, big raincoat, trousers, hand lantern", ["man", "guy", "raincoat", "coat", "beanie", "cap", "lantern", "worker"]),
 "t33_fisher": ("man, beard, knitted cap, jumper, waders with braces, tall boots, fishing rod", ["man", "beard", "fisherman", "beanie", "boots", "rod", "old"]),
 "t32_nurse": ("woman, hair up, nurse dress with apron and cross, white stockings", ["woman", "nurse", "medic", "apron", "dress", "healer"]),
 "t32_guard": ("man, short hair, tunic with a cross strap and belt pouch, tall boots, spear", ["man", "guard", "soldier", "spear", "uniform", "boots"]),
 "t29_sharp": ("woman, blonde bob, sleeveless long tunic with belt, arm wraps, trousers", ["woman", "fighter", "tunic", "sleeveless", "bob"]),
 "t30_mech": ("man, short hair, vest top, goggles round the neck, overalls tied at the waist, gloves, spanner raised", ["man", "guy", "mechanic", "vest", "goggles", "overalls", "muscle"]),
 "t30_bard": ("woman, dark hair, long open coat, scarf, tall boots, lute on the back", ["woman", "bard", "musician", "coat", "lute", "guitar", "boots"]),
 "t28_student": ("young woman, short dark hair, sleeveless short dress with belt, tall boots, hand on hip", ["woman", "girl", "student", "dress", "boots", "young"]),
 "t28_foreman": ("man, short hair, work vest over a shirt, cargo trousers with knee pads, boots, arms folded", ["man", "guy", "worker", "builder", "vest", "cargo", "foreman"]),
 "t27_courier": ("woman, long straight hair, sleeveless top, shorts, long open duster, tall boots", ["woman", "courier", "coat", "shorts", "boots", "long hair"]),
 "t27_merc": ("man, swept hair, short jacket with fur collar, belts, dark trousers, long sword", ["man", "guy", "mercenary", "swordsman", "hero", "jacket", "fur", "sword"]),
 "t26_conductor": ("woman, hair up, long buttoned coat dress, satchel strap, ticket punch raised", ["woman", "conductor", "coat", "uniform", "satchel"]),
 "t25_florist": ("woman, long dark hair, jacket, long apron over a skirt, bunch of flowers, basket", ["woman", "florist", "apron", "flowers", "skirt", "shop"]),
 "t24_doctor": ("woman, bob, long lab coat over scrubs, stethoscope, bag", ["woman", "doctor", "scientist", "lab coat", "coat", "medic"]),
 "t23_instructor": ("man, long hair, long military coat with trim, clipboard", ["man", "instructor", "officer", "teacher", "coat", "uniform", "long hair"]),
 "t3_captain": ("old man, beard, peaked cap, long double-breasted coat, boots", ["man", "captain", "sailor", "old", "beard", "cap", "coat"]),
 "t3_lizard": ("four-legged lizard beast, big hinged jaw with teeth, spiked back, thick tail", ["monster", "enemy", "lizard", "crocodile", "dragon", "beast"]),
 "t2_minotaur": ("bull-headed giant, horns, heavy shoulders, spiked mace", ["monster", "enemy", "boss", "minotaur", "bull", "brute", "mace"]),
}
# What can be taken from each character: hair words, headwear words, and what the face is (for "bearded", "old").
PARTS = {
 "t33_radio": (["shoulder-length", "medium", "swept"], ["headset", "headphones"], ["woman"]),
 "cadet": (["short", "swept", "neat"], [], ["man", "young"]),
 "t35_garage": (["ponytail", "tied back"], [], ["woman"]),
 "t34_library": (["bob", "dark bob"], [], ["woman", "glasses"]),
 "t34_signal": (["short"], ["beanie", "knitted cap", "woolly hat", "wool hat"], ["man"]),
 "t33_fisher": (["short"], ["beanie"], ["man", "beard", "bearded"]),
 "t32_nurse": (["bun", "hair up", "tied up"], [], ["woman"]),
 "t32_guard": (["short", "cropped"], [], ["man", "young"]),
 "t29_sharp": (["bob", "chin-length"], [], ["woman"]),
 "t30_mech": (["short", "crew cut"], [], ["man"]),
 "t30_bard": (["long", "wavy"], [], ["woman"]),
 "t28_student": (["short", "pixie"], [], ["woman", "young", "girl"]),
 "t28_foreman": (["short"], [], ["man", "stubble"]),
 "t27_courier": (["long", "straight", "very long"], [], ["woman"]),
 "t27_merc": (["spiky", "messy", "swept"], [], ["man", "young"]),
 "t26_conductor": (["hair up", "bun"], [], ["woman"]),
 "t25_florist": (["long", "loose"], [], ["woman"]),
 "t24_doctor": (["bob"], [], ["woman"]),
 "t23_instructor": (["long", "flowing"], [], ["man"]),
 "t3_captain": (["short"], ["captain's hat", "peaked cap", "sailor hat", "cap", "hat"], ["man", "old", "beard", "bearded", "grey beard"]),
}
INDEX = os.path.join(ROOT, "assets", "index.json")
old = json.load(open(INDEX, encoding="utf-8")) if os.path.exists(INDEX) else []
index = []
for path in sorted(glob.glob(os.path.join(ROOT, "assets", "*", "*", "*.json"))):
    if os.sep + "_build" + os.sep in path: continue
    d = json.load(open(path, encoding="utf-8"))
    if not isinstance(d, dict): continue  # lists (menus' prompts.json) are not sidecars
    if d.get("name") in ACTORS and not d.get("describe"):
        d["describe"], d["tags"] = ACTORS[d["name"]]
        json.dump(d, open(path, "w", encoding="utf-8"), indent="\t")
    if d.get("name") in PARTS and d.get("hair_tags") != PARTS[d["name"]][0]:
        d["hair_tags"], d["hat_tags"], d["face_tags"] = PARTS[d["name"]]
        json.dump(d, open(path, "w", encoding="utf-8"), indent="\t")
    if d.get("name") in PARTS or "hair_tags" in d:   # characters not in the table carry their own words in the sidecar
        for part, words in zip(("hair", "hat", "head"), PARTS.get(d["name"]) or (d["hair_tags"], d.get("hat_tags", []), d.get("face_tags", []))):
            if words:
                index.append({"name": "%s_of_%s" % (part, d["name"]), "kind": "streamer_part", "part": part, "from": d["path"], "tags": words,
                              **({"needs": d["face_needs"]} if part == "head" and d.get("face_needs") else {})})  # extras painted on the face
        if d.get("glasses_tags"):  # glasses: their own slot (p_glasses* donors), worn with any hat
            index.append({"name": "glasses_of_%s" % d["name"], "kind": "streamer_part", "part": "glasses", "from": d["path"], "tags": d["glasses_tags"]})
        if d.get("acc_tags"):  # accessories (blindfold...): the same kind of slot, parts named acc_*
            index.append({"name": "acc_of_%s" % d["name"], "kind": "streamer_part", "part": "acc", "from": d["path"], "tags": d["acc_tags"]})
    if "name" in d and "path" in d:
        index.append({k: d[k] for k in ("name", "kind", "path", "describe", "tags", "hair_tags", "hat_tags", "face_tags", "glasses_tags", "acc_tags", "legs", "size", "height", "triangles", "rig", "anim", "parts", "skin", "solid", "score", "made_for") if k in d})
# entries added by hand for sidecars deeper than assets/<kind>/<name>/ (portal2 props, ry_* pickups): kept while their model exists
made = {e["name"] for e in index}
index += [e for e in old if e["name"] not in made and e.get("kind") != "streamer_part" and str(e.get("path", "")).startswith("res://")
          and os.path.exists(os.path.join(ROOT, e["path"][len("res://"):]))]
json.dump(index, open(INDEX, "w", encoding="utf-8", newline="\n"), indent="\t")
kinds = {}
for e in index: kinds[e["kind"]] = kinds.get(e["kind"], 0) + 1
print("index:", len(index), "entries", kinds)
