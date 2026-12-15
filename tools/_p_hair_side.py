"""Sets the sidecar words of the p_* hair donors (kept here so a re-export with make_actors.py keeps them: it carries
describe, tags, hair_tags over from the old sidecar). python tools/_p_side.py [name ...]
tags stay EMPTY: a donor is never picked as a body by compose(); only its hair is taken, by hair_tags."""
import json, os, sys
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
SIDE = {
    "p_spiky": ("hair donor: big spiky anime hair, broad spikes fanning up, back and to the sides, short fringe points",
                ["big spiky", "anime spiky", "super spiky", "spiky anime", "jrpg spiky", "anime"]),  # not "spiky hair": a man's short spikes (guy fieri, gordon ramsay) say that too
    "p_crop": ("hair donor: short messy man's crop, tousled tufts on top, short sides, clear forehead (no fringe over the eyes)",
               ["short messy", "messy short", "short crop", "tousled short", "textured", "short textured", "crop"]),
    "p_ponytail": ("hair donor: hair pulled back into a long high ponytail that swings over to one side (seen from the front)",
                   ["long ponytail", "high ponytail", "long high ponytail", "side ponytail", "swinging ponytail"]),
    "p_braid": ("hair donor: centre parting, one thick plaited braid from behind the left ear forward over the shoulder onto the chest",
                ["thick braid", "side braid", "braid over the shoulder", "single braid over the shoulder", "plait over the shoulder"]),
    "p_braids": ("hair donor: centre parting, twin thick plaited braids forward over both shoulders onto the chest",
                 ["twin braids", "two braids", "double braids", "braids", "plaits", "twin plaits"]),
    "p_longman": ("hair donor: long straight hair to the shoulders, centre parting, hanging close to the jaw and neck and behind the shoulders",
                  ["long straight", "long loose", "shoulder-length straight", "long man's", "hanging long"]),
    "p_bedhead": ("hair donor: long messy bed-head, shoulder-length uneven layers with tufts and strands across the face",
                  ["long messy", "messy long", "bed-head long", "messy layered", "unkempt", "dishevelled"]),
    "p_topbun": ("hair donor: hair pulled up tight into a round bun on top of the head (shows above the crown from the front)",
                 ["top bun", "bun on top", "high bun", "topknot bun", "updo bun"]),
    "p_bob": ("hair donor: straight chin-length bob, blunt fringe, full at the sides", ["chin bob", "blunt bob with fringe", "bob with fringe", "chin-length bob"]),
    "p_buzz": ("hair donor: very short buzz cut / fade, a tight cap with the hairline showing", ["faded buzz", "skin fade", "fade", "buzzed", "short fade"]),
    "p_herocurl": ("hair donor: short neat hair swept back with one curl on the forehead", ["hero curl", "kiss curl", "forehead curl", "superhero curl"]),
    "p_twists": ("hair donor: jaw-length twists / short dreadlocks round the face, with a sports headband (the headband is its own headwear)",
                 ["jaw twists", "short dreads", "dread twists", "twisted locks"]),
    "p_frizz": ("hair donor: wild frizzy mad-scientist hair, a receding top and a big frizz round the sides and back", ["wild frizzy", "frizzy", "frizz", "wild white", "mad scientist hair"]),
    # 26 Nov 2026 (owner's characters); first tag = the gear request's name, so the request closes
    "p_longwavy": ("hair donor: waist-length wavy hair, side parting swept off the forehead, thick wavy locks in front of both shoulders and a wavy back mass",
                   ["long wavy hair", "long wavy", "wavy long", "waist-length wavy", "long flowing wavy"]),
    "p_bigafro": ("hair donor: a very large afro wider than the shoulders built from chunky lumps, with a ragged fringe over the brow to the eyes",
                  ["big chunky afro", "chunky afro", "huge afro", "giant afro", "massive afro"]),
    "p_flattop": ("hair donor: short dark hair as a tight flat-topped cap with a square straight hairline and short sides",
                  ["short flat top", "flat top", "flattop", "flat-top", "high top fade"]),
    "p_bigspiky": ("hair donor: a large crown of long flat spikes fanning up and out in every direction, wider than the face, long fringe spikes over the eyes",
                   ["big spiky hair", "huge spiky", "long spiky", "spiky crown", "wild spiky"]),
}
HATS = {"p_twists": ["sports headband", "sweatband"]}
for name in sys.argv[1:] or SIDE:
    p = os.path.join(ROOT, "assets", "actors", name, name + ".json")
    if not os.path.exists(p) or name not in SIDE: print("skip", name); continue
    d = json.load(open(p))
    d["describe"], d["hair_tags"] = SIDE[name]
    d["tags"] = []
    if name in HATS: d["hat_tags"] = HATS[name]
    json.dump(d, open(p, "w"), indent="\t")
    print("ok", name, d["hair_tags"][:2])
