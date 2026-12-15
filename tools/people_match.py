"""People -> streamer parts by a straight numbers comparison (no modelling, no pictures, nothing saved as a preset).

python tools/people_match.py   rebuilds library/people_parts.json (what exists, measured from the .glb files),
library/people.json (one record per person) and library/people.md (the table) from library/people_targets.csv.
Reads only: the csv, assets/index.json, the actor .glb files and sidecars. Python 3.9, standard library only.

The graft arithmetic is ps1/ps1_actor.gd `_graft_onto_head` / `_crown` / `tuck_skull` redone here on the .glb data;
tints are stream/library.gd `paint()` (compose() stores skin, hair and clothes colours through it alike).
"""
import csv
import json
import math
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LIB = ROOT / "library"
HEAD_OWN = ["ears", "mouth", "jaw", "nose", "teeth_up", "teeth_low", "beard", "moustache", "brows"]  # ps1_actor.gd
SCALE_MIN = (0.8, 0.85, 0.8)  # library.gd
SCALE_MAX = (1.3, 1.12, 1.3)
PAINT_LIFT = 2.3
SKIN_GROUP = ["head", "neck", "hand", "ears", "mouth"]  # library.gd GROUPS.skin
GROUPS = {  # library.gd GROUPS (garments used here)
    "jacket": ["torso", "uparm", "forearm", "collar", "jacket", "coat", "hood", "lapel", "tunic", "cardi", "sleeve", "duster"],
    "shirt": ["torso", "uparm", "forearm", "collar"],
    "hoodie": ["torso", "uparm", "forearm", "collar", "hood"],
    "top": ["torso", "uparm", "forearm", "collar", "hood", "capelet", "tunic", "cardi", "sleeve"],
    "coat": ["torso", "uparm", "forearm", "collar", "coat", "jacket", "lapel", "duster", "cloak"],
    "jumper": ["torso", "uparm", "forearm", "cardi", "sleeve"],
    "robe": ["robe", "torso", "uparm", "forearm", "collar", "skirt", "hips", "thigh", "capelet"],
    "dress": ["skirt", "torso", "uparm", "forearm", "collar", "hips", "capelet"],
    "trousers": ["hips", "thigh"], "boots": ["foot", "shin", "boot"], "hat": ["hat", "cap"],
}
# target `top` word -> the GROUPS noun its colour goes through, and the words that say a body wears that garment
TOP = {
    "tshirt": ("shirt", ["t-shirt", "tee", "casual", "plain"]),
    "hoodie": ("hoodie", ["hoodie", "hood", "hooded"]),
    "jumper": ("jumper", ["jumper", "sweater", "knit", "cardigan"]),
    "shirt": ("shirt", ["shirt", "flannel"]),
    "jersey": ("shirt", ["jersey", "kit", "sporty", "athlete"]),
    "tank": ("shirt", ["tank top", "vest", "sleeveless"]),
    "vest": ("top", ["vest", "waistcoat", "tank top", "safety vest"]),
    "dress": ("dress", ["dress", "gown", "frock", "pinafore", "dungaree dress"]),
    "coat": ("coat", ["coat", "long coat", "lab coat", "raincoat", "duster"]),
    "suit": ("jacket", ["business", "formal", "tie", "blazer", "gentleman", "dapper"]),
    "jacket": ("jacket", ["jacket", "leather jacket", "denim jacket", "track jacket", "work jacket", "blazer"]),
    "robe": ("robe", ["robe", "kimono", "yukata", "gown"]),
    "uniform": ("jacket", ["uniform", "chef", "racing suit", "officer"]),
    "tracksuit": ("jacket", ["tracksuit", "track jacket"]),
}
TOP_PARTS = {"hoodie": ["hood"], "jumper": ["cardi"], "coat": ["coat", "duster"], "jacket": ["jacket", "lapels"],
             "suit": ["lapels", "tie"], "robe": ["robe"], "vest": ["vest"], "tank": ["vest"]}
NONHUMAN = {"non-human", "monster", "robot", "skeleton", "skull", "creature", "animal", "enemy", "cartoon", "chibi", "cat",
            "bull", "gremlin", "lizard", "minotaur", "android"}
EXTRAS = {"mask", "face mask", "masked", "covered mouth", "monocle", "eye patch", "eyepatch", "scar", "dirt", "cut", "whiskers"}
AGE_TAGS = [(("old", "older", "elderly", "elder", "grandma", "grandpa", "granny", "grandmother", "old woman"), (55, 120)),
            (("middle aged", "middle-aged"), (35, 60)), (("kid", "child"), (0, 13)), (("teen", "teenager"), (12, 19)),
            (("young",), (16, 39)), (("dad",), (30, 60))]
CURL = [(3, ("afro", "fro", "coily", "twists", "dreads", "dreadlocks", "locs", "afro textured", "jaw twists", "short dreads")),
        (2, ("curly", "curls", "curly mop", "frizzy", "frizz", "wild frizzy", "mop", "messy curls")), (1, ("wavy",)),
        (0, ("straight",))]
BEARD = [(4, ("long beard", "wizard beard", "big beard", "bushy beard")),
         (3, ("beard", "full beard", "short beard", "bearded", "grey beard")),
         (2, ("moustache", "mustache", "big moustache")), (1, ("stubble", "dark stubble", "grey stubble", "unshaven"))]
# weights of the distances (written into people.json and people.md)
W = {"body": {"build_per_0.1": 1.0, "sex": 3.0, "age": 2.0, "garment": 1.0, "nonhuman": 10.0},
     "head": {"face_hair_per_level": 1.0, "sex": 3.0, "sex_unknown": 1.5, "age": 2.0, "glasses": 1.0, "extras": 1.5, "nonhuman": 10.0},
     "hair": {"reach_per_0.15H": 1.0, "top_per_0.05H": 1.0, "curl_per_step": 1.0, "cover_per_0.25": 1.0},
     "hat_missing": 1.0, "glasses_fallback": 0.5, "clamp_per_0.1": 1.0}
BALD_COVER = {0: 1.0, 1: 0.75, 2: 0.3, 3: 0.0}
HEAD_PER_HEIGHT = 7.6  # a real person's head (crown to chin) is height / 7.6


def res(p):
    return ROOT / p.replace("res://", "")


# ---------------------------------------------------------------- glb
_glb = {}


def glb(path):
    """{name: {"parent", "children", "t", "s", "verts" (mesh-local), "tris"}} (+ "_order": names in file order)."""
    if path in _glb:
        return _glb[path]
    b = res(path).read_bytes()
    n = struct.unpack_from("<I", b, 12)[0]
    g = json.loads(b[20:20 + n])
    binoff = 20 + n + 8
    def acc(i):
        a = g["accessors"][i]
        v = g["bufferViews"][a["bufferView"]]
        comp = {"VEC3": 3, "SCALAR": 1}[a["type"]]
        fmt = {5126: "f", 5123: "H", 5125: "I", 5121: "B"}[a["componentType"]]
        size = struct.calcsize(fmt)
        stride = v.get("byteStride", size * comp)
        base = binoff + v.get("byteOffset", 0) + a.get("byteOffset", 0)
        return [struct.unpack_from("<" + fmt * comp, b, base + k * stride) for k in range(a["count"])]
    nodes = {}
    order = []
    for i, nd in enumerate(g["nodes"]):
        r = nd.get("rotation", [0, 0, 0, 1])
        assert max(abs(r[0]), abs(r[1]), abs(r[2])) < 1e-6, (path, nd["name"], "rotated node: not handled")
        verts, tris = [], []
        if "mesh" in nd:
            for prim in g["meshes"][nd["mesh"]]["primitives"]:
                vs = acc(prim["attributes"]["POSITION"])
                ix = [k[0] for k in acc(prim["indices"])] if "indices" in prim else list(range(len(vs)))
                o = len(verts)
                verts += vs
                tris += [(o + ix[k], o + ix[k + 1], o + ix[k + 2]) for k in range(0, len(ix) - 2, 3)]
        nodes[nd["name"]] = {"i": i, "t": tuple(nd.get("translation", (0, 0, 0))), "s": tuple(nd.get("scale", (1, 1, 1))),
                             "children": [g["nodes"][c]["name"] for c in nd.get("children", [])], "parent": None,
                             "verts": verts, "tris": tris}
        order.append(nd["name"])
    for name, nd in nodes.items():
        for c in nd["children"]:
            nodes[c]["parent"] = name
    nodes["_order"] = order
    _glb[path] = nodes
    return nodes


def subtree(nodes, name):
    out = [name]
    for c in nodes[name]["children"]:
        out += subtree(nodes, c)
    return out


def to_space(nodes, name, upto=None):
    """Offset and scale of node `name`'s mesh space in the space of `upto` (None: the model root)."""
    off, sc = [0.0, 0.0, 0.0], [1.0, 1.0, 1.0]
    n = name
    while n is not None and n != upto:
        nd = nodes[n]
        off = [nd["t"][k] + nd["s"][k] * off[k] for k in range(3)]
        sc = [nd["s"][k] * sc[k] for k in range(3)]
        n = nd["parent"]
    return off, sc


def pts(nodes, names, upto=None):
    out = []
    for n in names:
        o, s = to_space(nodes, n, upto)
        out += [tuple(o[k] + s[k] * v[k] for k in range(3)) for v in nodes[n]["verts"]]
    return out


def box(ps):
    if not ps:
        return None
    return [min(p[k] for p in ps) for k in range(3)], [max(p[k] for p in ps) for k in range(3)]


def size(b):
    return [b[1][k] - b[0][k] for k in range(3)]


def centre(b):
    return [(b[0][k] + b[1][k]) / 2 for k in range(3)]


def tuck(verts):
    """tuck_skull: everything above 62% of the head's height pulled in towards its middle, up to 14% at the crown."""
    b = box(verts)
    mid = centre(b)
    h = size(b)[1]
    out = []
    for v in verts:
        t = (v[1] - b[0][1]) / h
        f = min(1.0, max(0.0, (t - 0.62) / 0.3)) * 0.14
        out.append(tuple(v[k] + (mid[k] - v[k]) * f for k in range(3)))
    return out


def crown(head_verts, hair_verts):
    """_crown: the head's box grown by the hair's own mesh (placed, in head space) above the head's middle."""
    b = box(head_verts)
    mid = centre(b)[1]
    return box(head_verts + [p for p in hair_verts if p[1] > mid])


# ---------------------------------------------------------------- measuring
def head_of(nodes):
    return "head" if "head" in nodes else None


def coverage(nodes, head_verts, hair_names):
    """Share of the skull's top (inner 75% of its footprint seen from above) under hair that sits in the top 25%."""
    b = box(head_verts)
    lo, hi = b
    ytop = lo[1] + 0.75 * (hi[1] - lo[1])
    tris = []
    for n in hair_names:
        o, s = to_space(nodes, n, "head")
        vs = [tuple(o[k] + s[k] * v[k] for k in range(3)) for v in nodes[n]["verts"]]
        tris += [(vs[a], vs[c], vs[d]) for a, c, d in nodes[n]["tris"] if max(vs[a][1], vs[c][1], vs[d][1]) >= ytop]
    cx, cz = (lo[0] + hi[0]) / 2, (lo[2] + hi[2]) / 2
    rx, rz = (hi[0] - lo[0]) / 2, (hi[2] - lo[2]) / 2
    def inside(px, pz, t):
        (ax, _, az), (bx, _, bz), (qx, _, qz) = t
        d1 = (px - bx) * (az - bz) - (ax - bx) * (pz - bz)
        d2 = (px - qx) * (bz - qz) - (bx - qx) * (pz - qz)
        d3 = (px - ax) * (qz - az) - (qx - ax) * (pz - az)
        return not ((d1 < 0 or d2 < 0 or d3 < 0) and (d1 > 0 or d2 > 0 or d3 > 0))
    hit = tot = 0
    for i in range(21):
        for j in range(21):
            u, w = i / 10 - 1, j / 10 - 1
            if u * u + w * w > 0.75 ** 2:
                continue
            px, pz = cx + u * rx, cz + w * rz
            tot += 1
            hit += any(min(t[0][0], t[1][0], t[2][0]) <= px <= max(t[0][0], t[1][0], t[2][0]) and
                       min(t[0][2], t[1][2], t[2][2]) <= pz <= max(t[0][2], t[1][2], t[2][2]) and inside(px, pz, t) for t in tris)
    return hit / tot


def words_level(words, table, default=None):
    for lvl, ws in table:
        if any(w in words for w in ws):
            return lvl
    return default


def age_range(tags):
    for ws, r in AGE_TAGS:
        if any(w in tags for w in ws):
            return list(r)
    return None


def sex_of(tags):
    if any(w in tags for w in ("woman", "girl", "heroine", "sorceress")):
        return "f"
    if any(w in tags for w in ("man", "boy", "guy")):
        return "m"
    return None


def measure(entry):
    nodes = glb(entry["path"])
    names = [n for n in nodes["_order"]]
    allp = pts(nodes, names)
    tb = box(allp)
    m = {"path": entry["path"], "height_sidecar": entry.get("height"), "height": round(tb[1][1] - tb[0][1], 4),
         "parts": names, "tags": entry.get("tags", []), "is_body": bool(entry.get("tags")) and entry.get("rig") == "humanoid",
         "nonhuman": bool(NONHUMAN & set(entry.get("tags", []) + entry.get("face_tags", []))),
         "sex": sex_of(entry.get("tags", []) or entry.get("face_tags", [])),
         "age_range": age_range(entry.get("tags", []) or entry.get("face_tags", [])),
         "head_sex": sex_of(entry.get("face_tags", [])), "head_age_range": age_range(entry.get("face_tags", [])), "skin_list": entry.get("skin", [])}
    arm = [n for n in ("torso", "uparm_L", "uparm_R") if n in nodes]
    if arm:
        sb = box(pts(nodes, arm))
        m["shoulder_w"] = round(size(sb)[0], 4)
        m["torso_d"] = round(size(sb)[2], 4)
    h = head_of(nodes)
    if h:
        hv = nodes[h]["verts"]
        hb = box(hv)
        o, _ = to_space(nodes, h)
        m["head"] = {"w": round(size(hb)[0], 4), "h": round(size(hb)[1], 4), "d": round(size(hb)[2], 4),
                     "centre_body": [round(o[k] + centre(hb)[k], 4) for k in range(3)], "pos_in_parent": list(nodes[h]["t"])}
        kids = nodes[h]["children"]
        m["head_children"] = kids
        m["headwear"] = [k for k in kids if k not in HEAD_OWN + ["hair"]]
        m["glasses_parts"] = [k for k in kids if k.startswith("glasses")]
        hair = subtree(nodes, "hair") if "hair" in kids else []
        m["hair_parts"] = hair
        m["hair_parts_outside_hair"] = [k for k in kids if k.startswith("hair") and k != "hair"]
        if hair:
            hp = pts(nodes, hair, h)
            b2 = box(hp)
            H = size(hb)[1]
            m["hair"] = {"length_m": round(hb[1][1] - b2[0][1], 4), "top_m": round(max(0.0, b2[1][1] - hb[1][1]), 4),
                         "length_H": round((hb[1][1] - b2[0][1]) / H, 3), "top_H": round(max(0.0, b2[1][1] - hb[1][1]) / H, 3),
                         "width_vs_head": round(size(b2)[0] / size(hb)[0], 3), "top_cover": round(coverage(nodes, hv, hair), 3)}
        else:
            m["hair"] = {"length_m": 0.0, "top_m": 0.0, "length_H": 0.0, "top_H": 0.0, "width_vs_head": 0.0, "top_cover": 0.0}
        ht = entry.get("hair_tags", [])
        m["curl"] = words_level(ht, CURL, 0)
        m["curl_from_tags"] = words_level(ht, CURL) is not None
        ft = entry.get("face_tags", [])
        fh = words_level(ft, BEARD)
        if fh is None:
            fh = 3 if "beard" in kids else 2 if "moustache" in kids else 0
        m["face_hair"] = fh
        m["painted_glasses"] = 2 if any(w in ft for w in ("sunglasses", "shades")) else 1 if any("glasses" in w or w == "spectacles" for w in ft) else 0
        m["extras"] = sorted(EXTRAS & set(ft))
    cols = entry.get("parts", {})
    m["colour"] = {"skin": cols.get("head"), "hair": cols.get("hair")}
    for noun, starts in GROUPS.items():
        hit = [p for p in names if any(p.startswith(s) for s in starts) and p not in entry.get("skin", [])]
        if hit:
            m["colour"][noun] = {p: cols.get(p) for p in hit}
    m["hat_tags"] = entry.get("hat_tags", [])
    m["hair_tags"] = entry.get("hair_tags", [])
    m["face_tags"] = entry.get("face_tags", [])
    return m


# ---------------------------------------------------------------- paint (library.gd paint())
def s2l(c):
    return c / 12.92 if c < 0.04045 else ((c + 0.055) / 1.055) ** 2.4


def l2s(c):
    return 12.92 * c if c < 0.0031308 else 1.055 * c ** (1 / 2.4) - 0.055


def paint(hexs):
    rgb = [int(hexs[i:i + 2], 16) / 255 for i in (1, 3, 5)]
    out = [l2s(s2l(c) / PAINT_LIFT) for c in rgb]
    return "#" + "".join("%02x" % max(0, min(255, int(math.floor(c * 255 + 0.5)))) for c in out)


# ---------------------------------------------------------------- assembling (ps1_actor.gd setup)
def graft(recip_head_verts, recip_crown, donor_path, wanted, on_hair):
    """_graft_onto_head: fit = my box / their box, shift = my centre - their centre * fit; each piece p*fit+shift."""
    d = glb(donor_path)
    if "head" not in d:
        return None
    their = d["head"]["verts"]
    if on_hair:
        hair_v = pts(d, ["hair"], "head") if "hair" in d["head"]["children"] else []
        tb = crown(their, hair_v)
        mb = recip_crown
    else:
        tb = box(their)
        mb = box(recip_head_verts)
    fit = [size(mb)[k] / size(tb)[k] for k in range(3)]
    shift = [centre(mb)[k] - centre(tb)[k] * fit[k] for k in range(3)]
    pieces = [c for c in d["head"]["children"] if wanted(c)]
    placed = {}
    for p in pieces:
        t = d[p]["t"]
        placed[p] = [round(t[k] * fit[k] + shift[k], 4) for k in range(3)]
    return {"fit": fit, "shift": shift, "pieces": pieces, "pos": placed, "donor": d}


def assemble(body, swap):
    """The parts the game will show ({name: origin}) and the placements, in the order setup() works."""
    bn = glb(body)
    parts = {n: "body" for n in bn["_order"]}
    head_src = body
    head_nodes = bn
    placed = {}
    head_world, _ = to_space(bn, "head")
    if "head" in swap:
        for n in subtree(bn, "head"):
            parts.pop(n, None)
        dn = glb(swap["head"])
        for n in subtree(dn, "head"):
            parts[n] = "head"
        head_src, head_nodes = swap["head"], dn
        bv, dv = box(bn["head"]["verts"]), box(dn["head"]["verts"])
        placed["head"] = {"offset": [round(v, 4) for v in bn["head"]["t"]], "offset_body": [round(v, 4) for v in head_world],
                          "stretch": [1.0, 1.0, 1.0], "size_vs_own_head": [round(size(dv)[k] / size(bv)[k], 3) for k in range(3)],
                          "note": "the donor head is moved to the body's head position, not stretched"}
    head_verts = list(head_nodes["head"]["verts"])
    kids = head_nodes["head"]["children"]
    hair_verts = pts(head_nodes, ["hair"], "head") if "hair" in kids else []
    has_hair = "hair" in kids
    if "hat" in swap or "hair" in swap:
        for k in kids:
            if k not in HEAD_OWN + ["hair"]:
                for n in subtree(head_nodes, k):
                    parts.pop(n, None)
    if "hair" in swap:
        if has_hair:
            for n in subtree(head_nodes, "hair"):
                parts.pop(n, None)
        g = graft(head_verts, None, swap["hair"], lambda c: c == "hair", False)
        has_hair = False
        hair_verts = []
        if g and g["pieces"]:
            for n in subtree(g["donor"], "hair"):
                parts[n] = "hair"
            has_hair = True
            fit, shift = g["fit"], g["shift"]
            p0 = [g["donor"]["hair"]["t"][k] * fit[k] + shift[k] for k in range(3)]
            s0 = [g["donor"]["hair"]["s"][k] * fit[k] for k in range(3)]
            hair_verts = [tuple(p0[k] + s0[k] * v[k] for k in range(3)) for v in g["donor"]["hair"]["verts"]]
            placed["hair"] = {"offset": [round(v, 4) for v in shift], "stretch": [round(v, 4) for v in fit],
                              "piece_pos_in_head": g["pos"], "offset_body": [round(head_world[k] + shift[k], 4) for k in range(3)]}
            head_verts = tuck(head_verts)  # tuck_skull after new hair
        else:
            placed["hair"] = {"note": "donor has no hair part: the head is left bare"}
    if swap.get("hat", "none") != "none":
        g = graft(head_verts, crown(head_verts, hair_verts) if has_hair else box(head_verts), swap["hat"],
                  lambda c: c not in HEAD_OWN + ["hair"], True)
        for p in g["pieces"]:
            for n in subtree(g["donor"], p):
                parts[n] = "hat"
        placed["hat"] = {"offset": [round(v, 4) for v in g["shift"]], "stretch": [round(v, 4) for v in g["fit"]],
                         "piece_pos_in_head": g["pos"], "offset_body": [round(head_world[k] + g["shift"][k], 4) for k in range(3)]}
    if "glasses" in swap:
        g = graft(head_verts, None, swap["glasses"], lambda c: c.startswith("glasses"), False)
        for p in g["pieces"]:
            for n in subtree(g["donor"], p):
                parts[n] = "glasses"
        placed["glasses"] = {"offset": [round(v, 4) for v in g["shift"]], "stretch": [round(v, 4) for v in g["fit"]],
                             "piece_pos_in_head": g["pos"], "offset_body": [round(head_world[k] + g["shift"][k], 4) for k in range(3)]}
    # the shown hair node and everything under it take the hair colour (set_tints)
    if "hair" in swap:
        hair_set = set(n for n, o in parts.items() if o == "hair")
    else:
        hair_set = set(subtree(head_nodes, "hair")) if "hair" in kids else set()
    return parts, placed, hair_set


# ---------------------------------------------------------------- matching
def body_dist(p, b, med):
    tb = float(p["build"])
    bb = b["build_x"]
    gw = TOP[p["top"]][1]
    gp = TOP_PARTS.get(p["top"], [])
    garment = any(w in b["tags"] for w in gw) or any(n.startswith(s) for n in b["parts"] for s in gp)
    terms = {"build": W["body"]["build_per_0.1"] * abs(tb - bb) / 0.1,
             "sex": W["body"]["sex"] * (b["sex"] is not None and b["sex"] != p["sex"]),
             "age": W["body"]["age"] * (b["age_range"] is not None and not (b["age_range"][0] <= int(p["age"]) <= b["age_range"][1])),
             "garment": W["body"]["garment"] * (not garment),
             "nonhuman": W["body"]["nonhuman"] * b["nonhuman"]}
    return sum(terms.values()), terms


def head_dist(p, h):
    sx = h["head_sex"]  # from the face's own words (face_tags), not the body's
    ar = h["head_age_range"]
    pg = int(p["glasses"])
    terms = {"face_hair": W["head"]["face_hair_per_level"] * abs(int(p["face_hair"]) - h["face_hair"]),
             "sex": W["head"]["sex_unknown"] if sx is None else W["head"]["sex"] * (sx != p["sex"]),
             "age": W["head"]["age"] * (ar is not None and not (ar[0] <= int(p["age"]) <= ar[1])),
             "glasses": W["head"]["glasses"] * (h["painted_glasses"] > 0 and h["painted_glasses"] != pg),
             "extras": W["head"]["extras"] * bool(h["extras"]),
             "nonhuman": W["head"]["nonhuman"] * h["nonhuman"]}
    return sum(terms.values()), terms


# len_cm -> how far the hair reaches below the skull top, in head heights. Anchored on the library's own tagged hair
# (measured, people_parts.json): buzz/fade 0.75 (p_buzz), short 0.80-0.88, ears-to-chin bob 1.0 (t24_doctor, p_bob .92),
# shoulder-length 1.3 (s_catfolk, t33_radio, s_wizard), long 1.9 (p_longman), very long 2.8 (s_queen 3.5, h_mage 2.8).
# A real head is shorter against the body than these heads, so the csv's centimetres cannot be used as they are.
LEN_H = [(0, 0.0), (1, 0.75), (3, 0.80), (6, 0.88), (12, 1.0), (25, 1.3), (40, 1.9), (60, 2.8), (100, 4.0)]


def len_to_h(L):
    for (a, x), (b, y) in zip(LEN_H, LEN_H[1:]):
        if L <= b:
            return x + (y - x) * (L - a) / (b - a)
    return LEN_H[-1][1]


def hair_target(p):
    Hp = float(p["height_cm"]) / 100 / HEAD_PER_HEIGHT
    bald = int(p["bald"])
    reach = len_to_h(float(p["len_cm"]))
    return {"length_H": round(reach, 3), "top_H": round(float(p["top_cm"]) / 100 / Hp, 3), "curl": int(p["curl"]),
            "top_cover": BALD_COVER[bald]}


def hair_dist(t, h):
    m = h["hair"]
    terms = {"length": W["hair"]["reach_per_0.15H"] * abs(t["length_H"] - m["length_H"]) / 0.15,
             "top": W["hair"]["top_per_0.05H"] * abs(t["top_H"] - m["top_H"]) / 0.05,
             "curl": W["hair"]["curl_per_step"] * (abs(t["curl"] - h["curl"]) if t["length_H"] > 0 else 0),
             "cover": W["hair"]["cover_per_0.25"] * abs(t["top_cover"] - m["top_cover"]) / 0.25}
    return sum(terms.values()), terms


def ranked(cands, fn, own=None):
    out = []
    for c in cands:
        d, terms = fn(c)
        out.append((round(d, 3), 0 if c["path"] == own else 1, c["order"], c["path"], terms))
    out.sort(key=lambda r: r[:3])
    return out


def pick(rows):
    r = rows[0]
    best = {"path": r[3], "distance": r[0], "terms": {k: round(v, 3) for k, v in r[4].items()}}
    ru = {"path": rows[1][3], "distance": rows[1][0]} if len(rows) > 1 else None
    return best, ru


def main():
    index = json.loads((ROOT / "assets/index.json").read_text(encoding="utf-8"))
    actors = [e for e in index if e.get("kind") == "actor" and e.get("rig") == "humanoid"]
    parts_idx = [e for e in index if e.get("kind") == "streamer_part"]
    M = {}
    for i, e in enumerate(actors):
        M[e["path"]] = measure(e)
        M[e["path"]]["order"] = i
        M[e["path"]]["name"] = e["name"]
    humans = [m for m in M.values() if m["is_body"] and not m["nonhuman"] and "shoulder_w" in m]
    med_x = sorted(m["shoulder_w"] / m["height"] for m in humans)[len(humans) // 2]
    med_z = sorted(m["torso_d"] / m["height"] for m in humans)[len(humans) // 2]
    for m in M.values():
        if "shoulder_w" in m:
            m["build_x"] = round(m["shoulder_w"] / m["height"] / med_x, 3)
            m["build_z"] = round(m["torso_d"] / m["height"] / med_z, 3)
    by_part = {}
    for e in parts_idx:
        by_part.setdefault(e["part"], []).append(e)
    bodies = [m for m in M.values() if m["is_body"] and "build_x" in m and "head" in m]
    heads = [dict(M[e["from"]], order=k) for k, e in enumerate(by_part["head"]) if not e.get("needs") and e["from"] in M]
    hairs = [dict(M[e["from"]], order=k) for k, e in enumerate(by_part["hair"]) if e["from"] in M]
    (LIB / "people_parts.json").write_text(json.dumps({
        "note": "Measured from the .glb files by tools/people_match.py. Metres in each actor's own space. build_x / build_z = "
                "(shoulder width or torso depth of torso+upper arms) / height, divided by the median of the human bodies "
                "(%.4f and %.4f). Hair: length = skull top down to the lowest hair point, top = hair above the skull, "
                "_H = in head heights; top_cover = share of the skull's top (inner 75%% of its footprint) under hair in the "
                "head's top quarter. Hair = the 'hair' node and everything under it." % (med_x, med_z),
        "median_shoulder_per_height": med_x, "median_depth_per_height": med_z, "actors": M}, indent=1), encoding="utf-8")

    rows = [r for r in csv.reader(open(LIB / "people_targets.csv", encoding="utf-8")) if r and not r[0].startswith("#")]
    head_row = rows[0]
    people = [dict(zip(head_row, r)) for r in rows[1:]]
    out = {}
    hand = {}
    for p in people:
        name = p["name"]
        flags, missing = [], []
        br = ranked(bodies, lambda b: body_dist(p, b, med_x))
        body, body_ru = pick(br)
        B = M[body["path"]]
        hr = ranked(heads, lambda h: head_dist(p, h), own=body["path"])
        head, head_ru = pick(hr)
        ht = hair_target(p)
        rr = ranked(hairs, lambda h: hair_dist(ht, h), own=head["path"])
        hair, hair_ru = pick(rr)
        # hat: the target word against the hat tags, lowest tag position first, then the body's own, then index order
        hw = p["hat"]
        hat = {"path": "none", "distance": 0.0}
        hat_ru = None
        if hw != "none":
            c = sorted((e["tags"].index(hw), 0 if e["from"] == body["path"] else 1, k, e["from"])
                       for k, e in enumerate(by_part.get("hat", [])) if hw in e["tags"])
            if c:
                hat = {"path": c[0][3], "distance": 0.0, "tag_position": c[0][0]}
                hat_ru = {"path": c[1][3], "tag_position": c[1][0]} if len(c) > 1 else None
            else:
                hat = {"path": "none", "distance": W["hat_missing"]}
                missing.append(hw)
        # glasses
        pg = int(p["glasses"])
        gl = {"path": None, "distance": 0.0}
        gl_ru = None
        if pg:
            gc = sorted((abs((2 if "sunglasses" in e["tags"] else 1) - pg), k, e["from"]) for k, e in enumerate(by_part["glasses"]))
            gl = {"path": gc[0][2], "distance": W["glasses_fallback"] * gc[0][0]}
            gl_ru = {"path": gc[1][2], "kind_diff": gc[1][0]}
            if gc[0][0]:
                flags.append("sunglasses fell back to glasses")
            if M[head["path"]].get("painted_glasses") == pg:
                gl = {"path": None, "distance": 0.0, "note": "the chosen face has them painted on"}
        # swap in the shape of a streamer record
        swap = {}
        if head["path"] != body["path"]:
            swap["head"] = head["path"]
        cur = swap.get("head", body["path"])
        if hair["path"] != cur:
            swap["hair"] = hair["path"]
        swap["hat"] = hat["path"]
        if gl["path"]:
            swap["glasses"] = gl["path"]
        # size
        wy = float(p["height_cm"]) / 100 / B["height"]
        wx = float(p["build"]) / B["build_x"]
        wz = float(p["build"]) / B["build_z"]
        want = [round(wx, 3), round(wy, 3), round(wz, 3)]
        raw = [wx, wy, wz]
        lim = [min(SCALE_MAX[k], max(SCALE_MIN[k], raw[k])) for k in range(3)]
        clamped = [round(v, 2) for v in lim]
        clamp_cost = W["clamp_per_0.1"] * sum(abs(raw[k] - lim[k]) for k in range(3)) / 0.1
        if clamp_cost > 0:
            flags.append("size clamped: wanted %s, got %s" % (want, clamped))
        swap["scale"] = clamped
        # colours
        shown, placed, hair_set = assemble(body["path"], swap)
        bare = B["skin_list"]
        tints, wanted = {}, {"skin": p["skin"], "hair": p["hair"], "top": p["top_hex"], "top_group": TOP[p["top"]][0]}
        noun = TOP[p["top"]][0]
        for part, origin in shown.items():
            if origin in ("body", "head") and part not in hair_set and (any(part.startswith(s) for s in SKIN_GROUP) or part in bare):
                tints[part] = paint(p["skin"])
            elif part in hair_set or (origin in ("body", "head") and part.startswith(("beard", "moustache"))):
                tints[part] = paint(p["hair"])
            elif origin == "body" and part not in bare and any(part.startswith(s) for s in GROUPS[noun]):
                tints[part] = paint(p["top_hex"])
        if not any(o == "body" and any(pt.startswith(s) for s in GROUPS[noun]) for pt, o in shown.items()):
            flags.append("top colour reaches no part")
        if len(placed.get("hat", {}).get("piece_pos_in_head", {})) > 1:
            flags.append("the hat donor brings more than one piece: " + ", ".join(placed["hat"]["piece_pos_in_head"]))
        if body["terms"]["nonhuman"] or head["terms"]["nonhuman"]:
            flags.append("non-human part chosen")
        if body["terms"]["sex"] or head["terms"]["sex"] >= W["head"]["sex"]:
            flags.append("sex presentation differs (body or head)")
        if hair["distance"] > 3:
            flags.append("hair far from target")
        if body_ru and body_ru["distance"] - body["distance"] < 0.2:
            flags.append("close call on body")
        total = body["distance"] + head["distance"] + hair["distance"] + hat["distance"] + gl["distance"] + clamp_cost
        rec = {"kind": p["kind"], "actor": body["path"], "swap": swap, "tints": tints,
               "placed": placed, "wanted": {**wanted, "scale": want, "hair_shape": ht, "hat": hw, "glasses": pg, "build": float(p["build"]),
                                             "height_m": float(p["height_cm"]) / 100},
               "distance": {"body": body["distance"], "head": head["distance"], "hair": hair["distance"], "hat": hat["distance"],
                            "glasses": gl["distance"], "clamp": round(clamp_cost, 3), "total": round(total, 3),
                            "terms": {"body": body["terms"], "head": head["terms"], "hair": hair["terms"]}},
               "runner_up": {"body": body_ru, "head": head_ru, "hair": hair_ru, "hat": hat_ru, "glasses": gl_ru},
               "missing": missing, "flags": flags}
        out[name] = rec
        hand[name] = {"body": [(r[3], r[0]) for r in br[:3]], "head": [(r[3], r[0]) for r in hr[:3]],
                      "hair": [(r[3], r[0]) for r in rr[:3]]}
        # checks
        known = set(M)
        assert rec["actor"] in known
        for k in ("head", "hair", "glasses"):
            assert k not in swap or swap[k] in known, (name, k)
        assert swap["hat"] == "none" or swap["hat"] in known
        for t in tints:
            assert t in shown, (name, t)
        assert all(SCALE_MIN[k] <= clamped[k] <= SCALE_MAX[k] for k in range(3))
    meta = {"_about": "Made by tools/people_match.py from library/people_targets.csv by a weighted distance (weights below). "
                      "Nothing here is a preset. `actor`, `swap`, `tints` are in the shape of a library/prompts.json streamer "
                      "record. `placed` is COMPUTED with the arithmetic of engine/core/actor.cpp Actor::graft_onto_head (fit = recipient head "
                      "box / donor head box, offset = recipient centre - donor centre * fit, both in the recipient head's space; "
                      "offset_body adds the head's position in the body; hats are fitted by head + hair above eye level, "
                      "after tuck_skull when hair was swapped). Tints = engine/core/library.cpp Lib::paint(colour) for skin, hair and clothes "
                      "alike (as compose() stores them); wanted colours are in `wanted`. Skin is also written onto a borrowed "
                      "head (compose() would leave a borrowed face its own skin).",
            "_weights": W, "_hair_target": "length_H = len_cm through the table LEN_H %s (anchored on the library's tagged "
                                           "hair); top_H = top_cm / person head height (height / 7.6); top_cover from bald "
                                           "%s; len 0 = no hair (s_strong: a donor with no hair part, so the head is left bare)."
                                           % (LEN_H, BALD_COVER),
            "_scale": "y = person height / body height; x = build / body build_x; z = build / body build_z; clamped to SCALE_MIN/MAX"}
    (LIB / "people.json").write_text(json.dumps({**meta, **out}, indent=1), encoding="utf-8")
    write_md(out, M)
    return out, hand, M


def short(p):
    return "-" if not p else p if p == "none" else p.split("/")[-1].replace(".glb", "")


def write_md(out, M):
    L = ["# People -> streamer parts (numbers only)", "",
         "Made by `python tools/people_match.py` from `library/people_targets.csv`. Distances: see `_weights` in people.json. "
         "Colours are the wanted hex; the stored tint is `paint()` of it (people.json). Scale: wanted -> clamped.", ""]
    kinds = []
    for r in out.values():
        if r["kind"] not in kinds:
            kinds.append(r["kind"])
    for k in kinds:
        L += ["## " + k, "", "| person | body | head | hair | hat | glasses | scale x | scale y | scale z | skin | hair colour | top colour | total |",
              "|---|---|---|---|---|---|---|---|---|---|---|---|---|"]
        for n, r in out.items():
            if r["kind"] != k:
                continue
            s, w = r["swap"], r["wanted"]
            sc = ["%.2f -> %.2f" % (w["scale"][i], s["scale"][i]) for i in range(3)]
            L.append("| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %s | %.2f |" % (
                n, short(r["actor"]), short(s.get("head", r["actor"])), short(s.get("hair", s.get("head", r["actor"]))),
                short(s["hat"]) + (" (missing: %s)" % ", ".join(r["missing"]) if r["missing"] else ""), short(s.get("glasses")),
                sc[0], sc[1], sc[2], w["skin"], w["hair"], w["top"], r["distance"]["total"]))
        L.append("")
    worst = sorted(out.items(), key=lambda kv: -kv[1]["distance"]["total"])[:20]
    L += ["## The 20 worst matches", ""]
    for n, r in worst:
        d = r["distance"]
        L.append("- **%s** %.2f (body %.2f, head %.2f, hair %.2f, hat %.2f, glasses %.2f, clamp %.2f) %s" % (
            n, d["total"], d["body"], d["head"], d["hair"], d["hat"], d["glasses"], d["clamp"], "; ".join(r["flags"])))
    L += ["", "## Missing headwear", ""]
    miss = {}
    for n, r in out.items():
        for w in r["missing"]:
            miss.setdefault(w, []).append(n)
    for w, ns in sorted(miss.items()):
        L.append("- %s: %s" % (w, ", ".join(ns)))
    L += ["", "## Size clamped", ""]
    for n, r in out.items():
        w, s = r["wanted"]["scale"], r["swap"]["scale"]
        if r["distance"]["clamp"] > 0:
            L.append("- %s: wanted %s, got %s (%s, %.2f m)" % (n, w, s, short(r["actor"]), r["wanted"]["height_m"]))
    (LIB / "people.md").write_text("\n".join(L) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
