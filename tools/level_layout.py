"""Level layout pictures: one JSON per layout (for a level-building agent) and the top-down PNG drawn from it (for the owner).

    python tools/level_layout.py render <layout.json> [out.png]   the picture (default: next to the json)
    python tools/level_layout.py check <layout.json>              one line per problem, exit 1 if any
    python tools/level_layout.py sheet <folder> [out.png]         contact sheet of the folder's pictures
    python tools/level_layout.py v2 <layout.json>                 <key>.v2.json + .v2.png: room outlines and props
                                                                  (seeded from the key: a rerun gives the same picture)
STREAM_LIBRARY overrides the library folder (as tools/game_plan.py). Stdlib + PIL only. Every layout is OUR OWN layout
that follows a breakdown's section 4 style rules; it never copies a real game's map, room order, landmarks or names.

The JSON (library/layouts/README.md says the same with an example). Metres; x right, z towards the viewer (the engine's
-z is "forward", drawn up); y up. A room's rect is [x, z, w, d]: its min corner and size. Everything sits on the grid:
rect and polygon corners on multiples of "grid" (2 m, the kit pieces' size), points and link spots on multiples of
grid/2 (a cell's centre or edge).
{
  "key": "dark_souls",                  breakdown file stem (its section 7 names become banned words) or "archetype:<id>"
  "title": "first stage",               what this layout is (shown in the title strip)
  "archetype": "room_chain",            an id from library/layouts/ARCHETYPES.md
  "grid": 2,
  "speed": 4,                           m/s the player covers ground (4 walking, ~25 a car) for the minutes estimate
  "floors": [{"id": "f0", "y": 0, "label": "ground"}, {"id": "f1", "y": 4, "label": "upper"}],
  "rooms": [{"id": "r1", "floor": "f0", "kind": "room", "label": "START HALL", "rect": [0, 0, 12, 10]},
            {"id": "r2", "floor": "f0", "kind": "area", "label": "YARD", "poly": [[12, 0], [40, 0], [40, 20], [12, 20]]}],
      kinds: room corridor area arena hub boss safe shop water track pit building
  "links": [{"from": "r1", "to": "r2", "kind": "door", "at": [12, 5], "key": "A"}],
      kinds: door opening corridor ramp stairs lift gap one_way warp; "oneway": true (or kind one_way) = from -> to only;
      a lock: "key": "A".."D" (a key point), "flag": "<switch point id>", "needs": "<ability>" (an upgrade's "gives")
  "points": [{"kind": "start", "at": [4, 5]}, {"kind": "key", "key": "A", "at": [20, 8]}, ...],
      kinds: start goal key switch upgrade checkpoint pickup hazard npc shop landmark boss spawn; optional "floor"
      (default: the first), "label", "count" (pickups), "id"; a point's room is the room it stands in
  "zones": [{"room": "r2", "enemies": [{"kind": "melee", "count": 4}], "label": "first fight"}],
  "route": ["r1", "r2"],                the intended main route, room ids in order (drawn numbered, dashed)
  "optional": [["r2", "r5"]],           side routes (dotted), each a list of room ids
  "notes": ["pacing ...", "teaches jumping in r2"],
  "mechanics": ["keys-and-doors"],      ids from library/mechanics.json
  "kit": {"skin": "stone", "pieces": ["kit_floor_stone", "kit_wall_stone"]},
  "banned": ["extra", "words"],         added to the banned words
  "props": [{"kind": "crate", "at": [5, 3], "size": [0.86, 0.86], "yaw": 0, "h": 0.84, "room": "r1"}, ...]
      things in the level (v2); kinds and fields: see MODEL / PROP_KINDS below
}
Keys: A red, B blue, C yellow, D green: the engine's key colours (game/level_parts.json "colours").
"""
import glob
import json
import math
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARY = os.environ.get("STREAM_LIBRARY") or os.path.join(os.environ.get("ORE_DATA") or ROOT, "library")

KEY_COLOUR = {"A": "#d8383a", "B": "#3a64d8", "C": "#e8c43a", "D": "#3aae4a"}
KEY_TEXT = {"A": "#c02020", "B": "#2a4cc0", "C": "#9a7400", "D": "#1f8a32"}  # the same hues, dark enough to read on the room fills
ROOM_FILL = {"room": "#ddd5c4", "corridor": "#c4bba9", "area": "#cfe2b8", "arena": "#efcfb4", "hub": "#ecdca2",
             "boss": "#e8b4b4", "safe": "#c6e6d6", "shop": "#c6e6d6", "water": "#b0d0ee", "track": "#c9c9c9",
             "pit": "#8a7a70", "building": "#d2c8dc", "bridge": "#a9a7b6"}
EDGES = {"wall", "drop", "water"}  # a room's edge (its "edge", else the layout's): kit walls, a cliff drop (no walls; a fall
#                                    respawns at the checkpoint), open water
POINT_COLOUR = {"start": "#1f9a46", "goal": "#e0a000", "checkpoint": "#16a0b8", "pickup": "#8a4fd0", "hazard": "#ee6a10",
                "npc": "#2a8a8a", "shop": "#8a5a2a", "landmark": "#20407a", "boss": "#7a1010", "spawn": "#c03030",
                "switch": "#606060", "upgrade": "#d040a0", "key": "#000000"}
ENEMY = "#c03030"
ROUTE = "#111111"
OPTIONAL = "#777777"
LINK_KINDS = {"door", "opening", "corridor", "ramp", "stairs", "lift", "gap", "one_way", "warp"}
POINT_KINDS = set(POINT_COLOUR)
ROOM_KINDS = set(ROOM_FILL)
# Words a label may hold even when a breakdown's section 7 happens to capitalise them.
GENERIC = set("""a an the of and or in on at to for by with from into one two three four five six seven eight nine ten
first second third last new old big small great high low upper lower main side north south east west left right up down
start goal key door gate room hall area arena hub boss shop safe zone checkpoint exit entry entrance lift ramp stairs
corridor yard field track lap road street bridge tower floor basement roof cave mine forest lake river sea island beach
town city village camp base house castle temple tomb dungeon lab office yard garden park plaza square market station
lane jungle pit water fire ice snow sand stone metal wood red blue yellow green black white gold silver dark light
level stage world map game mode story chapter act part round wave run race finish pickup hazard landmark npc spawn
switch lever upgrade enemy enemies loot chest star coin gem orb potion token badge time score boost jump ring ball
""".split())


def _load(f):
    return json.load(open(f, encoding="utf-8"))


# ---------- geometry on the grid ----------

def shape(room):
    """The room's outline as a list of (x, z) corners."""
    if "rect" in room:
        x, z, w, d = room["rect"]
        return [(x, z), (x + w, z), (x + w, z + d), (x, z + d)]
    return [tuple(p) for p in room.get("poly", [])]


def inside(pt, poly):
    x, z = pt
    hit = False
    for i in range(len(poly)):
        (x1, z1), (x2, z2) = poly[i], poly[i - 1]
        if (z1 > z) != (z2 > z) and x < (x2 - x1) * (z - z1) / (z2 - z1) + x1:
            hit = not hit
    return hit


def cells(room, g):
    """The grid cells (i, k) whose centres lie in the room."""
    poly = shape(room)
    if not poly:
        return set()
    xs, zs = [p[0] for p in poly], [p[1] for p in poly]
    out = set()
    for i in range(int(math.floor(min(xs) / g)), int(math.ceil(max(xs) / g))):
        for k in range(int(math.floor(min(zs) / g)), int(math.ceil(max(zs) / g))):
            if inside(((i + 0.5) * g, (k + 0.5) * g), poly):
                out.add((i, k))
    return out


def centre(room, g, cs=None, busy=()):
    cs = cs if cs is not None else cells(room, g)
    if not cs:
        poly = shape(room) or [(0, 0)]
        return (sum(p[0] for p in poly) / len(poly), sum(p[1] for p in poly) / len(poly))
    cx = sum(c[0] for c in cs) / len(cs)
    ck = sum(c[1] for c in cs) / len(cs)
    free = [c for c in cs if c not in busy] or list(cs)  # not on a point's cell, so the route number hides no icon
    best = min(free, key=lambda c: (c[0] - cx) ** 2 + (c[1] - ck) ** 2)  # a cell of the room, nearest its mean
    return ((best[0] + 0.5) * g, (best[1] + 0.5) * g)


def near(at, cs, g):
    """True when a spot is in or on the edge of a room (a cell centre within one cell)."""
    return any(abs((c[0] + 0.5) * g - at[0]) <= g and abs((c[1] + 0.5) * g - at[1]) <= g for c in cs)


class Layout:
    def __init__(self, data):
        self.d = data
        self.g = float(data.get("grid", 2))
        self.floors = data.get("floors") or [{"id": "f0", "y": 0, "label": "ground"}]
        self.floor_ids = [f["id"] for f in self.floors]
        self.rooms = {r["id"]: r for r in data.get("rooms", []) if "id" in r}
        self.cells = {rid: cells(r, self.g) for rid, r in self.rooms.items()}
        self.links = data.get("links", [])
        self.points = data.get("points", [])

    def floor_of(self, thing):
        return thing.get("floor", self.floor_ids[0])

    def room_at(self, pt):
        f = self.floor_of(pt)
        cell = (int(math.floor(pt["at"][0] / self.g)), int(math.floor(pt["at"][1] / self.g)))
        for rid, r in self.rooms.items():
            if self.floor_of(r) == f and cell in self.cells[rid]:
                return rid
        for rid, r in self.rooms.items():  # on an edge
            if self.floor_of(r) == f and near(pt["at"], self.cells[rid], self.g * 0.5):
                return rid
        return None

    def centre(self, rid):
        f = self.floor_of(self.rooms[rid])
        busy = {(int(math.floor(p["at"][0] / self.g)) + dx, int(math.floor(p["at"][1] / self.g)) + dz)
                for p in self.points if p.get("at") and self.floor_of(p) == f for dx in (-1, 0, 1) for dz in (-1, 0, 1)}
        return centre(self.rooms[rid], self.g, self.cells[rid], busy)

    def link_spot(self, a, b):
        for ln in self.links:
            if {ln.get("from"), ln.get("to")} == {a, b} and "at" in ln:
                return tuple(ln["at"])
        return None

    def path_points(self, ids):
        """Room centres and the link spots between them: the drawn route and its length."""
        pts = []
        for i, rid in enumerate(ids):
            if rid not in self.rooms:
                continue
            if i and ids[i - 1] in self.rooms:
                s = self.link_spot(ids[i - 1], rid)
                if s and self.rooms[ids[i - 1]].get("floor") == self.rooms[rid].get("floor"):
                    pts.append((s, self.floor_of(self.rooms[rid])))
            pts.append((self.centre(rid), self.floor_of(self.rooms[rid])))
        return pts

    def walk(self):
        pts = self.path_points(self.d.get("route", []))
        return sum(math.hypot(a[0][0] - b[0][0], a[0][1] - b[0][1]) for a, b in zip(pts, pts[1:]))

    def counts(self):
        enemies = sum(e.get("count", 1) for z in self.d.get("zones", []) for e in z.get("enemies", []))
        locks = sum(1 for ln in self.links if ln.get("key") or ln.get("flag") or ln.get("needs"))
        walk = self.walk()
        minutes = (walk / float(self.d.get("speed", 4)) + 8 * enemies + 25 * locks) / 60.0
        return len(self.rooms), walk, minutes, enemies

    def reach(self):
        """Rooms reachable from START with every key, switch and upgrade picked up on the way; the tokens held."""
        starts = [p for p in self.points if p.get("kind") == "start"]
        if not starts:
            return set(), set()
        room0 = self.room_at(starts[0])
        if room0 is None:
            return set(), set()
        gives = {}
        for p in self.points:
            rid = self.room_at(p)
            tok = {"key": "key:%s" % p.get("key"), "switch": "flag:%s" % p.get("id"), "upgrade": "needs:%s" % p.get("gives")}.get(p.get("kind"))
            if tok and rid:
                gives.setdefault(rid, set()).add(tok)
        seen, held, grew = {room0}, set(), True
        while grew:
            grew = False
            for rid in list(seen):
                if not gives.get(rid, set()) <= held:
                    held |= gives[rid]
                    grew = True
            for ln in self.links:
                need = lock_token(ln)
                if need and need not in held:
                    continue
                a, b = ln.get("from"), ln.get("to")
                pairs = [(a, b)] if (ln.get("oneway") or ln.get("kind") == "one_way") else [(a, b), (b, a)]
                for x, y in pairs:
                    if x in seen and y in self.rooms and y not in seen:
                        seen.add(y)
                        grew = True
        return seen, held


def lock_token(ln):
    if ln.get("key"):
        return "key:%s" % ln["key"]
    if ln.get("flag"):
        return "flag:%s" % ln["flag"]
    if ln.get("needs"):
        return "needs:%s" % ln["needs"]
    return None


# ---------- banned words ----------

def breakdown(key):
    for sub in ("games", "review"):
        f = os.path.join(LIBRARY, "titles", sub, key + ".md")
        if os.path.exists(f):
            return f
    return None


def banned_words(data):
    """Proper names from the game's breakdown (title, section 7 names, quoted names) and every game-name alias."""
    words = set(w.lower() for w in data.get("banned", []))
    try:
        words |= {a["word"].lower() for a in _load(os.path.join(LIBRARY, "genres.json")).get("aliases", [])}
    except (OSError, ValueError, KeyError):
        pass
    f = breakdown(str(data.get("key", "")))
    if f:
        t = open(f, encoding="utf-8").read()
        m = re.match(r"# Breakdown: (.*?) \(", t)
        if m:
            words |= {w.lower() for w in re.findall(r"[A-Za-z][A-Za-z'\-]{2,}", m.group(1))}
            words.add(m.group(1).lower())
        s7 = re.search(r"## 7\.(.*?)(\n## 8|\Z)", t, re.S)
        if s7:
            body = s7.group(1)
            col1 = [ln.split("|")[1] for ln in body.splitlines() if ln.startswith("|") and ln.count("|") >= 3]
            for cell in col1 + re.findall(r"[Nn]ot-allowed list.*", body):
                words |= {q.lower() for q in re.findall(r'"([^"]{3,40})"', cell)}
                for w in re.findall(r"(?<=[a-z,;(] )[A-Z][A-Za-z'\-]{2,}", cell):  # capitalised, not a cell's first word
                    words.add(w.lower())
    return {w for w in words if w not in GENERIC and len(w) >= 3}


def labels(data):
    out = [r.get("label", "") for r in data.get("rooms", [])] + [p.get("label", "") for p in data.get("points", [])]
    out += [z.get("label", "") for z in data.get("zones", [])] + [f.get("label", "") for f in data.get("floors", [])]
    out += [data.get("title", "")]
    return [s for s in out if s]


# ---------- check ----------

def check(f):
    try:
        data = _load(f)
    except (OSError, ValueError) as e:
        return ["cannot read layout: %s" % e]
    L, bad = Layout(data), []
    g, h = L.g, L.g / 2
    on = lambda v, step: abs(v / step - round(v / step)) < 1e-6
    if not data.get("archetype"):
        bad.append("no archetype")
    fl = set(L.floor_ids)
    for r in data.get("rooms", []):
        rid = r.get("id")
        if not rid:
            bad.append("a room without an id")
            continue
        if r.get("kind", "room") not in ROOM_KINDS:
            bad.append("room %s: unknown kind %r" % (rid, r.get("kind")))
        if L.floor_of(r) not in fl:
            bad.append("room %s: unknown floor %r" % (rid, r.get("floor")))
        if "rect" in r and (len(r["rect"]) != 4 or r["rect"][2] <= 0 or r["rect"][3] <= 0):
            bad.append("room %s: rect must be [x, z, w, d] with w, d > 0" % rid)
        elif not shape(r) or len(shape(r)) < 3:
            bad.append("room %s: no rect or poly" % rid)
        edge = r.get("edge", data.get("edge", "wall"))
        if edge not in EDGES:
            bad.append("room %s: unknown edge %r" % (rid, edge))
        step = g if edge == "wall" else h  # a cliff or shore follows the land: corners on the 1 m half grid
        bad += ["room %s: corner %s off the %g m grid" % (rid, list(p), step) for p in shape(r) if not (on(p[0], step) and on(p[1], step))]
        if not L.cells[rid]:
            bad.append("room %s: smaller than one grid cell" % rid)
    ids = list(L.rooms)
    for i, a in enumerate(ids):
        for b in ids[i + 1:]:
            if L.floor_of(L.rooms[a]) == L.floor_of(L.rooms[b]) and L.cells[a] & L.cells[b]:
                bad.append("rooms %s and %s overlap on floor %s (%d cells)" % (a, b, L.floor_of(L.rooms[a]), len(L.cells[a] & L.cells[b])))
    for ln in L.links:
        name = "link %s-%s" % (ln.get("from"), ln.get("to"))
        if ln.get("kind", "door") not in LINK_KINDS:
            bad.append("%s: unknown kind %r" % (name, ln.get("kind")))
        for end in ("from", "to"):
            if ln.get(end) not in L.rooms:
                bad.append("%s: no room %r" % (name, ln.get(end)))
        if ln.get("key") and ln["key"] not in KEY_COLOUR:
            bad.append("%s: key %r is not A-D" % (name, ln["key"]))
        if ln.get("kind") == "warp":
            continue
        if "at" not in ln:
            bad.append("%s: no 'at' spot" % name)
            continue
        if not (on(ln["at"][0], h) and on(ln["at"][1], h)):
            bad.append("%s: at %s off the %g m half grid" % (name, ln["at"], h))
        for end in ("from", "to"):
            if ln.get(end) in L.rooms and not near(ln["at"], L.cells[ln[end]], g):
                bad.append("%s: at %s is not on room %s" % (name, ln["at"], ln[end]))
    kinds = [p.get("kind") for p in L.points]
    if "start" not in kinds:
        bad.append("START missing")
    if "goal" not in kinds:
        bad.append("GOAL missing")
    for p in L.points:
        name = "%s %s" % (p.get("kind"), p.get("label") or p.get("key") or p.get("id") or p.get("at"))
        if p.get("kind") not in POINT_KINDS:
            bad.append("point %s: unknown kind" % name)
        if L.floor_of(p) not in fl:
            bad.append("point %s: unknown floor %r" % (name, p.get("floor")))
        at = p.get("at")
        if not at or len(at) != 2:
            bad.append("point %s: 'at' must be [x, z]" % name)
            continue
        if not (on(at[0], h) and on(at[1], h)):
            bad.append("point %s: at %s off the %g m half grid" % (name, at, h))
        if L.room_at(p) is None:
            bad.append("point %s: at %s is in no room" % (name, at))
        if p.get("kind") == "key" and p.get("key") not in KEY_COLOUR:
            bad.append("point %s: key must be A-D" % name)
    for z in data.get("zones", []):
        if z.get("room") not in L.rooms:
            bad.append("zone %r: no room %r" % (z.get("label"), z.get("room")))
    for key in ("route",):
        bad += ["route: no room %r" % r for r in data.get(key, []) if r not in L.rooms]
    for side in data.get("optional", []):
        bad += ["optional route: no room %r" % r for r in side if r not in L.rooms]
    seen, held = L.reach()
    goals = [p for p in L.points if p.get("kind") == "goal"]
    if "start" in kinds and seen:
        for p in goals:
            if L.room_at(p) not in seen:
                bad.append("GOAL not reachable from START")
        for ln in L.links:
            tok = lock_token(ln)
            if tok and tok not in held:
                bad.append("soft-lock: %s-%s is locked by %s, which cannot be reached without passing it" % (ln.get("from"), ln.get("to"), tok))
        bad += ["room %s (%s) unreachable from START" % (rid, L.rooms[rid].get("label", "")) for rid in L.rooms if rid not in seen
                and L.rooms[rid].get("kind") != "water"]  # open water is scenery, not a place to reach
    elif "start" in kinds:
        bad.append("START is in no room")
    route = data.get("route", [])
    if route and goals and L.room_at(goals[0]) != route[-1]:
        bad.append("route does not end in the GOAL's room")
    try:
        known = {m["id"] for m in _load(os.path.join(LIBRARY, "mechanics.json"))["mechanics"]}
        bad += ["unknown mechanic %r" % m for m in data.get("mechanics", []) if m not in known]
    except (OSError, ValueError, KeyError):
        pass
    ban = banned_words(data)
    for s in labels(data):
        low = s.lower()
        bad += ["label %r holds the banned word %r (originality rule)" % (s, w) for w in sorted(ban)
                if re.search(r"(?<![a-z0-9])%s(?![a-z0-9])" % re.escape(w), low)]
    return bad + check_props(L, data)


# ---------- v2: room outlines and props (things in the level) ----------
# A prop: {"kind", "type"?, "at": [x, z] (its centre), "size": [w, d] (footprint, m), "yaw": deg (0 faces -z, up in the
# picture; 90 faces -x, the engine's turn), "h": m (height; for platform/stairs/ramp the top above the room floor, for a
# gap its depth, negative), "room"}. A prop's footprint lies in its room and overlaps no other prop.
MODEL = {  # kind[:type] -> asset folder under assets/ (existing models; the sidecar json gives the size)
    "crate": "level/c_crate", "crate_stack": "level/c_crate", "pillar": "level/pillar", "wall": "level/stone_wall_segment",
    "hazard:spikes": "level/hz_spikes", "hazard:saw": "level/hz_saw", "hazard:fire": "level/hz_firepot",
    "hazard:mine": "level/hz_mine", "hazard:pit": "level/hz_pit", "hazard:pendulum": "level/hz_pendulum",
    "pickup:health": "pickups/pk_potion", "pickup:ammo": "pickups/ammo_box", "pickup:coin": "pickups/pk_coin",
    "vendor": "level/market_stall", "checkpoint": "level/checkpoint_flag", "stairs": "level/stairs_block",
    "deco:tree": "level/tree_round", "deco:rock": "level/rock_large", "deco:bush": "level/bush", "deco:barrels": "level/c_barrel",
    "platform": "level/kit_platform_<skin>", "ramp": "level/kit_ramp_<skin>",
    "building:hut": "level/mud_house", "building:house": "level/b_keep", "building:tower": "level/b_tower",
    "building:hangar": "level/b_hangar", "building:hall": "level/b_temple", "arch": "level/dune_arch",
    "pad": "level/landing_pad", "rail": "level/fence_segment", "deco:banner": "level/sg_banner", "deco:outcrop": "level/cliff_face",
}
SOLID = {"crate", "crate_stack", "pillar", "wall", "hazard", "vendor", "deco", "platform", "building", "rail"}  # block walking
PROP_KINDS = SOLID | {"pickup", "ramp", "stairs", "gap", "checkpoint", "spawn", "arch", "pad"}  # arch: walked through; pad: a 0.4 m deck
STEP = 0.6   # a platform this high or lower is stepped onto: it does not block the route
JUMP = 2.5   # a gap whose narrow side is this wide or less is jumped: it does not block the route
N4 = ((1, 0), (-1, 0), (0, 1), (0, -1))
# What a breakdown says the game has (sections 2-5); hazards only from lines that talk about hazards or traps.
FEATURES = {"crates": r"crate|barrel|breakable|supply box", "pickup:health": r"health|heal|medkit|potion",
            "pickup:ammo": r"\bammo", "pickup:coin": r"\bbolts?\b|coin|currency|money|credit|cash|feather",
            "vendor": r"vendor|shop|store|merchant|trader"}
HAZARDS = {"hazard:spikes": r"spike", "hazard:fire": r"lava|fire|flame", "hazard:saw": r"\bsaws?\b|blade",
           "hazard:mine": r"\bmines?\b|explosive", "hazard:pit": r"\bpits?\b|chasm", "hazard:pendulum": r"pendulum|swing"}


def features(key):
    f = breakdown(str(key))
    if not f:
        return set()
    t = open(f, encoding="utf-8").read().lower()
    t = re.split(r"\n## 6\.", t)[0]
    got = {k for k, rx in FEATURES.items() if re.search(rx, t)}
    trap = "\n".join(ln for ln in t.splitlines() if re.search(r"hazard|trap", ln))
    return got | {k for k, rx in HAZARDS.items() if re.search(rx, trap)}


def prop_size(key, skin="stone"):
    """[w, d, h] of the model: its sidecar's collision box ("solid"), else its size."""
    folder = MODEL[key].replace("<skin>", skin)
    try:
        s = _load(os.path.join(ROOT, "assets", folder, os.path.basename(folder) + ".json"))
        w, h, d = s.get("solid") or s["size"]
        return [round(w, 2), round(d, 2), round(h, 2)]
    except (OSError, ValueError, KeyError, TypeError):
        return [1.0, 1.0, 1.0]


def foot(p):
    """The prop's footprint box (x0, z0, x1, z1), turned by its yaw."""
    w, d = p.get("size", [1, 1])
    a = math.radians(p.get("yaw", 0))
    c, s = abs(math.cos(a)), abs(math.sin(a))
    W, D = w * c + d * s, w * s + d * c
    return (p["at"][0] - W / 2, p["at"][1] - D / 2, p["at"][0] + W / 2, p["at"][1] + D / 2)


def covered(p, g):
    """The grid cells the footprint overlaps (touching an edge does not count)."""
    x0, z0, x1, z1 = foot(p)
    e = 1e-3
    return {(i, k) for i in range(int(math.floor((x0 + e) / g)), int(math.floor((x1 - e) / g)) + 1)
            for k in range(int(math.floor((z0 + e) / g)), int(math.floor((z1 - e) / g)) + 1)}


def blocks(p):
    k = p.get("kind")
    if k == "platform":
        return p.get("h", 1) > STEP
    if k == "gap":
        return min(p.get("size", [9, 9])) > JUMP
    return k in SOLID


def cell_of(L, rid, at):
    """The room's cell nearest a spot (a link on its edge, a point inside)."""
    return min(L.cells[rid], key=lambda c: ((c[0] + .5) * L.g - at[0]) ** 2 + ((c[1] + .5) * L.g - at[1]) ** 2)


def bfs(cs, a, stop=()):
    """Parent links of a 4-way walk over the cells cs from a."""
    par, todo = {a: None}, [a]
    for c in todo:
        for dx, dz in N4:
            n = (c[0] + dx, c[1] + dz)
            if n in cs and n not in par and n not in stop:
                par[n] = c
                todo.append(n)
    return par


def route_ports(L, data, i):
    """The spots the main route enters and leaves its i-th room by (links, START, GOAL)."""
    route = data.get("route", [])
    rid, out = route[i], []
    for j in (i - 1, i + 1):
        if 0 <= j < len(route):
            s = L.link_spot(route[j], rid)
            if s:
                out.append(s)
    for p in L.points:
        if (p.get("kind") == "start" and i == 0 or p.get("kind") == "goal" and i == len(route) - 1) and L.room_at(p) == rid:
            out.append(tuple(p["at"]))
    return out


def check_props(L, data):
    bad, g, props = [], L.g, data.get("props", [])
    if not props:
        return bad
    boxes = []
    for n, p in enumerate(props):
        name = "prop %d %s" % (n, p.get("kind"))
        if p.get("kind") not in PROP_KINDS:
            bad.append("%s: unknown kind" % name)
        if p.get("room") not in L.rooms:
            bad.append("%s: no room %r" % (name, p.get("room")))
            continue
        if not (isinstance(p.get("at"), list) and len(p["at"]) == 2 and len(p.get("size", [])) == 2):
            bad.append("%s: needs at [x, z] and size [w, d]" % name)
            continue
        if not covered(p, g) <= L.cells[p["room"]]:
            bad.append("%s at %s: outside room %s" % (name, p["at"], p["room"]))
        boxes.append((foot(p), L.floor_of(L.rooms[p["room"]]), name))
    e = 1e-3
    for i, (a, fa, na) in enumerate(boxes):
        for b, fb, nb in boxes[i + 1:]:
            if fa == fb and a[0] < b[2] - e and b[0] < a[2] - e and a[1] < b[3] - e and b[1] < a[3] - e:
                bad.append("%s overlaps %s" % (na, nb))
    stop = {}
    for p in props:
        if blocks(p) and p.get("room") in L.rooms and "at" in p:
            stop.setdefault(p["room"], set()).update(covered(p, g))
    for i, rid in enumerate(data.get("route", [])):
        if rid not in L.rooms or not L.cells[rid]:
            continue
        ports = [cell_of(L, rid, s) for s in route_ports(L, data, i)]
        st = stop.get(rid, set())
        if any(c in st for c in ports):
            bad.append("route blocked in room %s (%s): a prop stands on its way in or out" % (rid, L.rooms[rid].get("label", "")))
        elif ports and not all(c in bfs(L.cells[rid], ports[0], st) for c in ports):
            bad.append("route blocked in room %s (%s): props cut the way through" % (rid, L.rooms[rid].get("label", "")))
    return bad


def _limit(p, pins):
    """Each depth at most its pin's limit plus the distance to the pin (45 degree slopes away from pins)."""
    return [max(0, min([v] + [lim + abs(i - j) for j, lim in pins])) for i, v in enumerate(p)]


def _profile(kind, n, m, rng):
    """How many cells a side of n cells (the room m cells deep) loses at each place along it."""
    if kind == "boss":  # cut corners all round: an eight-sided ring room
        t = min(n, m) // 4
        return [max(0, t - min(i, n - 1 - i)) for i in range(n)]
    if kind == "arena":  # a cell in from the rect, rounded corners, one or two alcoves at full size
        p = [(1 if min(n, m) >= 6 else 0) + max(0, 2 - min(i, n - 1 - i)) for i in range(n)]
        for _ in range(rng.randint(1, 2) if n >= 8 else 0):
            s = rng.randint(2, n - 4)
            p[s] = p[s + 1] = 0
        return p
    if kind in ("room", "safe", "hub"):  # chamfered corners now and then, a notch on a long side
        p = [0] * n
        p[0], p[-1] = rng.random() < .5, rng.random() < .5
        if n >= 6 and m >= 5 and rng.random() < .6:
            s, d, ln = rng.randint(1, n - 4), rng.randint(1, max(1, m // 4)), rng.randint(2, 3)
            p[s:s + ln] = [d] * ln
        return [int(v) for v in p[:n]]
    if kind in ("area", "water"):  # a wandering edge, rounder at the corners
        dmax = max(1, min(n, m) // 6)
        p, v = [], rng.randint(0, dmax)
        while len(p) < n:
            p += [v] * rng.randint(1, max(2, n // 8))
            v = min(dmax, max(0, v + rng.choice((-1, 1)) * rng.randint(1, max(1, dmax // 2))))
        return [max(v, dmax - min(i, n - 1 - i)) for i, v in enumerate(p[:n])]
    return [0] * n


def _bends(n, m, rng):
    """A path's two long sides: stretches where one side comes in, with a full-width stretch between (it stays joined)."""
    a, b, i, cut = [0] * n, [0] * n, 0, False
    while i < n:
        ln = rng.randint(2, 4)
        if cut and m >= 2:
            side = a if rng.random() < .5 else b
            side[i:i + ln] = [rng.randint(1, max(1, m - 1 - (m >= 4)))] * ln
        i, cut = i + ln, not cut
    return a[:n], b[:n]


def trace(cs, g):
    """The outline of a hole-free set of cells as a polygon on the grid, or None."""
    edges = {}
    for i, k in cs:
        for a, b in (((i, k), (i + 1, k)), ((i + 1, k), (i + 1, k + 1)), ((i + 1, k + 1), (i, k + 1)), ((i, k + 1), (i, k))):
            if (b, a) in edges:
                del edges[(b, a)]
            else:
                edges[(a, b)] = True
    nxt = {}
    for a, b in edges:
        if a in nxt:
            return None  # two cells meet only at a corner
        nxt[a] = b
    start = min(nxt)
    loop, v = [start], nxt[start]
    while v != start:
        loop.append(v)
        v = nxt[v]
    if len(loop) != len(nxt):
        return None  # a hole or a second piece
    keep = [p for j, p in enumerate(loop)  # corners only
            if (loop[j - 1][0] - p[0]) * (loop[(j + 1) % len(loop)][1] - p[1]) != (loop[j - 1][1] - p[1]) * (loop[(j + 1) % len(loop)][0] - p[0])]
    return [[_num(x * g), _num(z * g)] for x, z in keep]


def _num(v):
    return int(v) if v == int(v) else v


def outline(L, r, rng):
    """A believable outline for a rect room by its kind: cells cut in from its free sides, never from a side it shares
    with another room, never near a link or a point. Returns a polygon, or None to keep the rect."""
    g, kind = L.g, r.get("kind", "room")
    x, z, w, d = r["rect"]
    i0, k0, nx, nz = int(round(x / g)), int(round(z / g)), int(round(w / g)), int(round(d / g))
    if kind in ("shop", "track", "building", "pit") or min(nx, nz) < 2:
        return None
    own = L.cells[r["id"]]
    others = set()
    for o, ro in L.rooms.items():
        if o != r["id"] and L.floor_of(ro) == L.floor_of(r):
            others |= L.cells[o]
    spots = [ln["at"] for ln in L.links if r["id"] in (ln.get("from"), ln.get("to")) and "at" in ln]
    spots += [p["at"] for p in L.points if p.get("at") and L.room_at(p) == r["id"]]
    spots = [(min(nx - 1, max(0, int((s[0] - x) // g))), min(nz - 1, max(0, int((s[1] - z) // g)))) for s in spots]
    if kind == "corridor":
        if nx >= nz:
            top, bot = _bends(nx, nz, rng)
            left, right = [0] * nz, [0] * nz
        else:
            left, right = _bends(nz, nx, rng)
            top, bot = [0] * nx, [0] * nx
    else:
        top, bot, left, right = _profile(kind, nx, nz, rng), _profile(kind, nx, nz, rng), _profile(kind, nz, nx, rng), _profile(kind, nz, nx, rng)
    # pins: a shared side stays (and slopes away), a spot keeps a cell round it, a corner next to a shared side stays
    sh = lambda i, k: (i0 + i, k0 + k) in others
    top = _limit(top, [(i, 0) for i in range(nx) if sh(i, -1)] + [(-1, -1)] * sh(-1, 0) + [(nx, -1)] * sh(nx, 0)
                 + [(si + o, sk - 1) for si, sk in spots for o in (-1, 0, 1)])
    bot = _limit(bot, [(i, 0) for i in range(nx) if sh(i, nz)] + [(-1, -1)] * sh(-1, nz - 1) + [(nx, -1)] * sh(nx, nz - 1)
                 + [(si + o, nz - sk - 2) for si, sk in spots for o in (-1, 0, 1)])
    left = _limit(left, [(k, 0) for k in range(nz) if sh(-1, k)] + [(-1, -1)] * sh(0, -1) + [(nz, -1)] * sh(0, nz)
                  + [(sk + o, si - 1) for si, sk in spots for o in (-1, 0, 1)])
    right = _limit(right, [(k, 0) for k in range(nz) if sh(nx, k)] + [(-1, -1)] * sh(nx - 1, -1) + [(nz, -1)] * sh(nx - 1, nz)
                   + [(sk + o, nx - si - 2) for si, sk in spots for o in (-1, 0, 1)])
    keep = 1 if kind == "corridor" else 2
    cs = {(i0 + i, k0 + k) for i in range(nx) for k in range(nz)
          if not (k < top[i] or k >= nz - bot[i] or i < left[k] or i >= nx - right[k])}
    for i in range(nx):  # never thinner than keep cells
        col = [c for c in own if c[0] == i0 + i]
        if sum(1 for c in col if c in cs) < min(keep, nz):
            return None
    changed = True
    while changed:  # two cells touching only at a corner: put a cut cell back
        changed = False
        for i, k in list(cs):
            for dx, dz in ((1, 1), (1, -1)):
                if (i + dx, k + dz) in cs and (i + dx, k) not in cs and (i, k + dz) not in cs:
                    cs.add((i + dx, k))
                    changed = True
    if cs == own or len(bfs(cs, min(cs))) != len(cs):
        return None
    return trace(cs, g)


def dress(L, data, rng_for, feats, skin):
    """Props for every room by its kind, the archetype and what the breakdown says the game has; counts follow the
    room's size. Nothing solid goes on the way between a room's links and points, so the route stays walkable.
    Props already in the layout (placed by hand, "hand": true) stay and are built around."""
    g, props = L.g, [p for p in data.get("props", []) if p.get("hand")]
    hand = {}
    for p in props:
        hand.setdefault(p.get("room"), set()).update(covered(p, g))
    route = data.get("route", [])
    zones = {}
    for zn in data.get("zones", []):
        zones.setdefault(zn.get("room"), []).extend(zn.get("enemies", []))
    hazards = sorted(k for k in feats if k.startswith("hazard:"))
    crates = 1.0 if "crates" in feats else 0.4
    outdoor = data.get("archetype") in ("open_world", "open_world_strip", "city_grid", "battle_royale", "course")

    def add(kind, at, size, h, rid, used, typ=None, yaw=0, cells=None):
        p = {"kind": kind}
        if typ:
            p["type"] = typ
        p.update({"at": [round(at[0], 2), round(at[1], 2)], "size": [round(size[0], 2), round(size[1], 2)], "yaw": yaw, "h": h, "room": rid})
        props.append(p)
        used |= cells if cells is not None else covered(p, g)
        return p

    def one(key, c, rid, used, yaw=0):
        if key == "pillar" and L.rooms[rid].get("edge", data.get("edge", "wall")) != "wall":
            key = "deco:rock"  # open air: boulders for cover, not columns
        w, d, h = prop_size(key, skin)
        kind, _, typ = key.partition(":")
        return add(kind, ((c[0] + .5) * g, (c[1] + .5) * g), (min(w, g), min(d, g)), h, rid, used, typ or None, yaw, {c})

    for rid, r in L.rooms.items():
        cs = L.cells[rid]
        if not cs:
            continue
        kind, rng, A = r.get("kind", "room"), rng_for(rid), len(cs)
        spots = [tuple(ln["at"]) for ln in L.links if rid in (ln.get("from"), ln.get("to")) and "at" in ln]
        pts = [p for p in L.points if p.get("at") and L.room_at(p) == rid]
        ports = [cell_of(L, rid, s) for s in spots + [tuple(p["at"]) for p in pts]]
        if not ports:
            ports = [cell_of(L, rid, L.centre(rid))]
        entry = ports[0]
        if rid in route and route.index(rid) > 0:
            s = L.link_spot(route[route.index(rid) - 1], rid)
            entry = cell_of(L, rid, s) if s else entry
        par = bfs(cs, entry)
        path, order = set(ports), []  # the way between the ports; order: its cells walked from the entry
        for c in ports:
            run = []
            while c is not None:
                run.append(c)
                c = par.get(c)
            order += [c2 for c2 in reversed(run) if c2 not in order]
            path |= set(run)
        xs, zs = [c[0] for c in cs], [c[1] for c in cs]
        wide = min(max(xs) - min(xs), max(zs) - min(zs)) >= 4
        near = {(c[0] + dx, c[1] + dz) for c in path for dx in (-1, 0, 1) for dz in (-1, 0, 1)} if wide else set()
        clear = [cell_of(L, rid, s) for s in spots] + [cell_of(L, rid, p["at"]) for p in pts if p.get("kind") != "boss"]
        clear.append(cell_of(L, rid, L.centre(rid)))  # the route's number is drawn there
        portzone = {(c[0] + dx, c[1] + dz) for c in clear for dx in (-1, 0, 1) for dz in (-1, 0, 1)}
        used = set(hand.get(rid, ()))
        free = lambda c: c in cs and c not in used and c not in path and c not in near and c not in portzone
        edge = [c for c in sorted(cs) if any((c[0] + dx, c[1] + dz) not in cs for dx, dz in N4)]
        es = set(edge)
        inner = [c for c in sorted(cs) if c not in es]
        rng.shuffle(edge)
        rng.shuffle(inner)
        corners = [c for c in edge if sum((c[0] + dx, c[1] + dz) not in cs for dx, dz in N4) >= 2]

        def put(key, n, pool, spaced=False, yaw=0):
            got = 0
            for c in pool:
                if got >= n:
                    break
                if free(c) and not (spaced and any((c[0] + dx, c[1] + dz) in used for dx in (-1, 0, 1) for dz in (-1, 0, 1))):
                    one(key, c, rid, used, yaw)
                    got += 1
            return got

        def platform(n, h, centre=None, ramps=1, allow_path=False):
            """An n x n raised block (top h m) and its stairs or ramps on free cells beside it."""
            cand = sorted(cs, key=lambda c: (abs(c[0] - centre[0]) + abs(c[1] - centre[1])) if centre else rng.random())
            for c0 in cand:
                c0 = (c0[0] - n // 2, c0[1] - n // 2) if centre else c0
                b = {(c0[0] + i, c0[1] + k) for i in range(n) for k in range(n)}
                if not b <= cs or b & used or b & portzone or (not allow_path and b & (path | near)):
                    continue
                add("platform", ((c0[0] + n / 2.) * g, (c0[1] + n / 2.) * g), (n * g, n * g), h, rid, used, cells=b)
                sides = [((c0[0] + n // 2, c0[1] - 1), 180), ((c0[0] + n // 2, c0[1] + n), 0),
                         ((c0[0] - 1, c0[1] + n // 2), 270), ((c0[0] + n, c0[1] + n // 2), 90)]
                rng.shuffle(sides)
                got = 0
                for c, yaw in sides:  # yaw: the way up faces the platform
                    if got < ramps and c in cs and c not in used and c not in portzone:
                        if h <= STEP:
                            add("ramp", ((c[0] + .5) * g, (c[1] + .5) * g), (g, g), h, rid, used, yaw=yaw, cells={c})
                        else:
                            w, d, _ = prop_size("stairs")
                            add("stairs", ((c[0] + .5) * g, (c[1] + .5) * g), (w, d), h, rid, used, yaw=yaw, cells={c})
                        got += 1
                return True
            return False

        # points that become props: the checkpoint flag on its spot, the vendor's stall beside the shop
        for p in pts:
            c = (int(p["at"][0] // g), int(p["at"][1] // g))
            if p.get("kind") == "checkpoint" and c in cs and c not in used:
                one("checkpoint", c, rid, used)
            if p.get("kind") == "shop":
                beside = sorted((c2 for c2 in cs if c2 not in path and c2 not in used),
                                key=lambda c2: (c2[0] - c[0]) ** 2 + (c2[1] - c[1]) ** 2)
                if beside:
                    b = beside[0]
                    one("vendor", b, rid, used, int(round(face(b, c) / 90.0)) * 90 % 360)
        # height: a jump gap across a long path; raised blocks in fights and open ground; the boss's ring
        if kind == "corridor" and len(order) >= 8:
            long_x = (max(xs) - min(xs)) >= (max(zs) - min(zs))
            for c in order[len(order) // 3:]:
                line = {c2 for c2 in cs if (c2[0] == c[0] if long_x else c2[1] == c[1])}
                if not line & (used | portzone) and all(c2 not in portzone for c2 in line):
                    span = len(line) * g
                    mid = sum((c2[1] if long_x else c2[0]) for c2 in line) / float(len(line))
                    at = ((c[0] + .5) * g, (mid + .5) * g) if long_x else ((mid + .5) * g, (c[1] + .5) * g)
                    add("gap", at, (g, span) if long_x else (span, g), -2, rid, used, cells=line)
                    break
        if kind == "boss":
            boss = [p for p in pts if p.get("kind") == "boss"]
            ctr = (int(boss[0]["at"][0] // g), int(boss[0]["at"][1] // g)) if boss else cell_of(L, rid, L.centre(rid))
            if platform(3, STEP, ctr, ramps=2, allow_path=True):
                ring = [c for c in cs if max(abs(c[0] - ctr[0]), abs(c[1] - ctr[1])) == 3 and (c[0] + c[1]) % 2 == 0]
                put("pillar", 8, sorted(ring))
        if kind == "arena" and A >= 40:
            platform(2, 1.2)
        if kind == "area" and A >= 300:
            for _ in range(min(4, A // 400) or 1):
                platform(3, 1.2)
        # cover, boxes, hazards, dressing: counts by the room's size
        if kind == "arena":
            put("pillar", A // 24, inner, spaced=True)
            put("wall", A // 50, inner, spaced=True, yaw=rng.choice((0, 90)))
            put("crate", min(10, int(A / 10 * crates)), corners + edge)
            put("crate_stack", min(4, int(A / 30 * crates)), edge)
        elif kind in ("room", "building"):
            put("crate", min(10, int(A / 12 * crates)), corners + edge)
            put("deco:barrels", A // 18, edge)
            if A >= 40:
                put("pillar", A // 40, inner, spaced=True)
        elif kind == "corridor":
            put("crate", min(10, int(A / 8 * crates)), edge)
        elif kind in ("hub", "safe", "shop"):
            put("crate", min(8, int(A / 20 * crates)), corners + edge, spaced=True)
            put("deco:barrels" if not outdoor else "deco:bush", min(12, A // 12), edge, spaced=True)
        elif kind == "boss":
            put("crate", min(4, int(A / 30 * crates)), corners)
        elif kind == "area":
            anywhere = edge + inner
            rng.shuffle(anywhere)  # clumps all over, not a fence along the edge
            put("deco:tree", A // 22, anywhere, spaced=True)
            put("deco:rock", A // 45, anywhere, spaced=True)
            put("deco:bush", A // 45, anywhere, spaced=True)
            if not outdoor:
                put("crate", int(A / 20 * crates), corners + edge)
        if hazards and kind in ("arena", "corridor", "room", "boss", "area"):
            for j in range(min(3, max(1, A // 50) if kind != "area" else A // 300)):
                put(rng.choice(hazards), 1, inner + edge, spaced=True)
        # pickups along the way through
        if order and kind not in ("water", "pit"):
            onway = [c for c in order if c not in used and c not in ports]
            want = []
            if kind in ("arena", "boss", "room", "area") and "pickup:health" in feats:
                want.append("pickup:health")
            if kind in ("arena", "room") and "pickup:ammo" in feats:
                want.append("pickup:ammo")
            if "pickup:coin" in feats:
                want += ["pickup:coin"] * max(1, len(onway) // (5 if kind == "corridor" else 12))
            step = max(1, len(onway) // (len(want) + 1))
            for j, key in enumerate(want):
                if (j + 1) * step < len(onway):
                    one(key, onway[(j + 1) * step], rid, used)
        # enemy spawn spots: spread out, away from the way in, facing it
        n = sum(int(e.get("count", 1)) for e in zones.get(rid, []))
        kinds = [e.get("kind", "melee") for e in zones.get(rid, []) for _ in range(int(e.get("count", 1)))]
        if n:
            far = sorted((c for c in cs if c not in used and c not in ports),
                         key=lambda c: -((c[0] - entry[0]) ** 2 + (c[1] - entry[1]) ** 2))
            pick = []
            for gap_ in (3, 2, 1, 0):  # spread out first; the last pass may use the way through and the doorsteps
                for c in far:
                    if len(pick) < n and c not in pick and all(max(abs(c[0] - o[0]), abs(c[1] - o[1])) > gap_ for o in pick) \
                            and (gap_ == 0 or (c not in path and c not in portzone)):
                        pick.append(c)
            for c, typ in zip(pick, kinds):
                add("spawn", ((c[0] + .5) * g, (c[1] + .5) * g), (1, 1), 0, rid, used, typ=typ, yaw=face(c, entry), cells={c})
    return props


def face(a, b):
    """The yaw (degrees, 0 faces -z, 90 faces -x) that looks from a towards b."""
    return int(round(math.degrees(math.atan2(-(b[0] - a[0]), -(b[1] - a[1]))))) % 360


OPEN_AIR_RISE = 4.0  # m the route climbs from the first room to the last on an open-air layout


def soften(poly, cut):
    """Each corner cut off at most `cut` along both its edges (half an edge at most): grid notches become diagonals.
    With cut = half a cell no cell centre changes side, so the room keeps its cells."""
    res = []
    for j, p in enumerate(poly):
        for q in (poly[j - 1], poly[(j + 1) % len(poly)]):  # the point on the edge in, then the one on the edge out
            n = math.hypot(q[0] - p[0], q[1] - p[1]) or 1
            t = min(cut, n / 2) / n
            v = [_num(round((p[0] + (q[0] - p[0]) * t) * 2) / 2.0), _num(round((p[1] + (q[1] - p[1]) * t) * 2) / 2.0)]
            if not res or v != res[-1]:
                res.append(v)
    return res[:-1] if len(res) > 1 and res[0] == res[-1] else res


def open_air(L, data):
    """The open-air option: every room's edge a cliff drop (no walls), its corners cut to diagonals, the route climbing
    OPEN_AIR_RISE m in whole metres; a link between rooms of different height becomes a ramp."""
    data["edge"] = "drop"
    route = [r for r in data.get("route", []) if r in L.rooms]
    for i, rid in enumerate(route):
        L.rooms[rid].setdefault("y", round(OPEN_AIR_RISE * i / max(1, len(route) - 1)))
    for r in data.get("rooms", []):
        if "y" not in r:  # off the route: the height of the room it hangs from
            nb = [ln["to"] if ln["from"] == r["id"] else ln["from"] for ln in L.links if r["id"] in (ln.get("from"), ln.get("to"))]
            r["y"] = next((L.rooms[n]["y"] for n in nb if "y" in L.rooms.get(n, {})), 0)
        if "poly" in r:
            r["poly"] = soften(r["poly"], L.g / 2)
    for ln in L.links:
        a, b = L.rooms.get(ln.get("from"), {}), L.rooms.get(ln.get("to"), {})
        if a.get("y", 0) != b.get("y", 0) and ln.get("kind") in ("door", "opening", "corridor"):
            ln["kind"] = "ramp"


def make_v2(f, out=None, air=False):
    """<key>.json -> <key>.v2.json (outlines + props, seeded from the key) and its picture <key>.v2.png.
    air (or "edge": "drop" in the layout): the open-air option (open_air above)."""
    import random
    data = _load(f)
    key = str(data.get("key", os.path.basename(f)))
    L = Layout(data)
    for r in data.get("rooms", []):
        if "rect" in r and "poly" not in r:
            poly = outline(L, r, random.Random("%s:%s:outline" % (key, r.get("id"))))
            if poly:
                r["poly"] = poly
                del r["rect"]
            elif air or data.get("edge") == "drop":
                x, z, w, d = r.pop("rect")
                r["poly"] = [[x, z], [x + w, z], [x + w, z + d], [x, z + d]]
    L = Layout(data)
    if air or (data.get("edge") == "drop" and not data.get("traced")):
        open_air(L, data)
        L = Layout(data)
    feats = features(key)
    skin = (data.get("kit") or {}).get("skin") or "stone"
    data["props"] = dress(L, data, lambda rid: random.Random("%s:%s:props" % (key, rid)), feats, skin)
    note = "v2 props by room kind and the breakdown: " + (", ".join(sorted(k.split(":")[-1] for k in feats)) or "nothing named")
    data["notes"] = [n for n in data.get("notes", []) if not n.startswith("v2 props")] + [note]
    out = out or re.sub(r"(\.v2)?\.json$", "", f) + ".v2.json"
    with open(out, "w", encoding="utf-8") as fh:
        json.dump(data, fh, indent=1)
    return out


# ---------- render ----------

def _font(size, bold=False):
    from PIL import ImageFont
    for name in (("arialbd.ttf", "DejaVuSans-Bold.ttf") if bold else ("arial.ttf", "DejaVuSans.ttf")):
        try:
            return ImageFont.truetype(name, size)
        except OSError:
            pass
    return ImageFont.load_default()


def _hex(c, a=255):
    c = c.lstrip("#")
    return (int(c[0:2], 16), int(c[2:4], 16), int(c[4:6], 16), a)


def _mix(a, b, t):
    """Colour a blended t of the way to colour b, as #rrggbb."""
    ca, cb = _hex(a), _hex(b)
    return "#%02x%02x%02x" % tuple(int(ca[i] + (cb[i] - ca[i]) * t) for i in range(3))


def _hits(box, boxes):
    return any(box[0] < b[2] and b[0] < box[2] and box[1] < b[3] and b[1] < box[3] for b in boxes)


def render(f, out=None):
    from PIL import Image, ImageDraw
    data = _load(f)
    L = Layout(data)
    out = out or os.path.splitext(f)[0] + ".png"
    props = [p for p in data.get("props", []) if p.get("room") in L.rooms and p.get("at")]
    W, TOP, LEG, M = (2600 if props else 1600), 118, 340, 34
    floors = L.floor_ids
    allp = [p for r in L.rooms.values() for p in shape(r)] + [tuple(p["at"]) for p in L.points if p.get("at")]
    xs, zs = [p[0] for p in allp] or [0, 10], [p[1] for p in allp] or [0, 10]
    x0, x1, z0, z1 = min(xs) - L.g, max(xs) + L.g, min(zs) - L.g, max(zs) + L.g
    pw = (W - LEG - M * (len(floors) + 1)) / float(len(floors))
    sc = min(pw / (x1 - x0), 1150.0 * W / 1600 / (z1 - z0))
    ph = (z1 - z0) * sc
    cols = 3
    fit = ImageDraw.Draw(Image.new("RGB", (1, 1)))
    entries = [[r if j == 0 else "    " + r for j, r in enumerate(_wrap(fit, s, _font(12), (W - LEG - 2 * M) / cols - 12))]
               for s in room_list(L, data, props)]
    per = (sum(len(e) for e in entries) + cols - 1) // cols
    rows = [[]]  # columns of lines; a room's lines stay in one column
    for e in entries:
        if rows[-1] and len(rows[-1]) + len(e) > per and len(rows) < cols:
            rows.append([])
        rows[-1] += e
    rows = rows if entries else []
    list_h = max(len(c) for c in rows) * 17 + 40 if rows else 0
    H = int(max(TOP + ph + M * 2 + 40 + list_h, TOP + 760))
    img = Image.new("RGBA", (W, H), _hex("#f7f5f0"))
    dr = ImageDraw.Draw(img, "RGBA")
    F = {s: _font(s) for s in (11, 12, 13, 14, 16)}
    B = {s: _font(s, True) for s in (10, 11, 12, 13, 14, 16, 18, 22, 26)}
    taken = []  # text boxes already drawn, per picture (panels never share pixels)
    footnotes = []

    def P(fid, x, z):
        i = floors.index(fid) if fid in floors else 0
        return (M + i * (pw + M) + (x - x0) * sc, TOP + M + 20 + (z - z0) * sc)

    def text(xy, s, font, fill, anchor="la", pad=1, force=False):
        bb = dr.textbbox(xy, s, font=font, anchor=anchor)
        bb = (bb[0] - pad, bb[1] - pad, bb[2] + pad, bb[3] + pad)
        if not force and (_hits(bb, taken) or bb[2] > W - LEG - 2 or bb[0] < 2):
            return False
        dr.text(xy, s, font=font, fill=fill, anchor=anchor)
        taken.append(bb)
        return True

    # title strip
    rooms_n, walk, minutes, enemies = L.counts()
    dr.rectangle([0, 0, W, TOP - 10], fill=_hex("#25303a"))
    dr.text((M, 16), "%s  -  %s" % (data.get("key", "?"), data.get("title", "")), font=B[26], fill="white")
    dr.text((M, 54), "archetype: %s     rooms/areas: %d     main route: %d m     about %.1f min     enemies: %d" % (
        data.get("archetype", "?"), rooms_n, round(walk), minutes, enemies), font=B[16], fill=_hex("#d8e0e8"))
    dr.text((M, 80), "OUR OWN LAYOUT (style rules only, no copied map)   grid %g m   kit skin: %s" % (
        L.g, data.get("kit", {}).get("skin", "-")), font=F[14], fill=_hex("#b8c4cc"))

    edge_of = {rid: r.get("edge", data.get("edge", "wall")) for rid, r in L.rooms.items()}
    air = any(e != "wall" for e in edge_of.values())  # open air: the panel is the chasm below the land
    gridc = "#ffffff" if air else "#000000"
    for fid in floors:  # panels, metre grid, scale bar
        a, b = P(fid, x0, z0), P(fid, x1, z1)
        dr.rectangle([a[0], a[1], b[0], b[1]], fill=_hex("#3a2e48" if air else "#ffffff"), outline=_hex("#b0aaa0"))
        step = L.g if L.g * sc >= 7 else (10 if 10 * sc >= 7 else 50)
        major = step * 5
        v = math.ceil(x0 / step) * step
        while v <= x1:
            p = P(fid, v, z0)[0]
            dr.line([p, a[1], p, b[1]], fill=_hex(gridc, 34 if abs(v / major - round(v / major)) < 1e-6 else 14))
            v += step
        v = math.ceil(z0 / step) * step
        while v <= z1:
            p = P(fid, x0, v)[1]
            dr.line([a[0], p, b[0], p], fill=_hex(gridc, 34 if abs(v / major - round(v / major)) < 1e-6 else 14))
            v += step
        fl = next(x for x in L.floors if x["id"] == fid)
        dr.text((a[0], a[1] - 22), "FLOOR %s  (y %+g m)  %s" % (fid, fl.get("y", 0), fl.get("label", "").upper()), font=B[14], fill=_hex("#25303a"))
        taken.append((a[0], a[1] - 24, a[0] + 330, a[1] - 2))
        bar = next(s for s in (1000, 500, 200, 100, 50, 20, 10, 5, 2) if s * sc <= min(pw * 0.35, 260))
        bx, by = a[0], b[1] + 22  # under the panel, never over a room
        for i in range(5):
            dr.rectangle([bx + i * bar * sc / 5, by, bx + (i + 1) * bar * sc / 5, by + 6], fill="black" if i % 2 == 0 else "white", outline="black")
        dr.text((bx, by - 16), "0", font=F[12], fill="black")
        dr.text((bx + bar * sc, by - 16), "%d m" % bar, font=F[12], fill="black", anchor="ma")

    zone_of = {}
    for z in data.get("zones", []):
        zone_of.setdefault(z.get("room"), []).append(z)
    for rid, r in sorted(L.rooms.items(), key=lambda kv: kv[1].get("y", 0)):  # rooms, low ground first
        poly = [P(L.floor_of(r), *p) for p in shape(r)]
        if len(poly) < 3:
            continue
        kind = r.get("kind", "room")
        soft = kind in ("area", "water", "track")  # open ground: its edge is a soft border, not a wall
        if edge_of[rid] == "drop":  # a cliff: its face shown below the edge, deeper for higher ground
            d = (2.5 + 0.8 * r.get("y", 0)) * sc * 0.5
            for k in range(int(d), 0, -2):
                dr.polygon([(x, z + k) for x, z in poly], fill=_hex(_mix("#8a4a2c", "#3a2018", k / max(d, 1))))
            top = _mix(ROOM_FILL.get(kind, "#dddddd"), "#e8b878", 0.55)
            top = _mix(top, "#fff4dc", min(0.5, 0.07 * r.get("y", 0)))  # higher plateaus lighter
            dr.polygon(poly, fill=_hex(top if kind != "bridge" else "#9a98a8"))
            dr.line(poly + [poly[0]], fill=_hex("#4a2414"), width=3)
            if kind == "bridge":  # railings: posts along the long sides
                for j in range(len(poly)):
                    (ax, az), (bx_, bz) = poly[j], poly[(j + 1) % len(poly)]
                    n = int(math.hypot(bx_ - ax, bz - az) / (2 * sc))
                    if n >= 3:
                        dr.line([ax, az, bx_, bz], fill=_hex("#d8d8e0"), width=3)
                        for t in range(n + 1):
                            px_, pz_ = ax + (bx_ - ax) * t / n, az + (bz - az) * t / n
                            dr.ellipse([px_ - 2.5, pz_ - 2.5, px_ + 2.5, pz_ + 2.5], fill=_hex("#30303a"))
        elif edge_of[rid] == "water" or kind == "water":
            dr.polygon(poly, fill=_hex("#3f7fc8"), outline=_hex("#1f4f8a"))
            dr.line(poly + [poly[0]], fill=_hex("#a8d0f0"), width=2)
        else:
            dr.polygon(poly, fill=_hex(ROOM_FILL.get(kind, "#dddddd")), outline=_hex("#4a4038", 90 if soft else 255))
            dr.line(poly + [poly[0]], fill=_hex("#4a4038", 90 if soft else 255), width=1 if soft else 3)
        if rid in zone_of and not any(p["kind"] == "spawn" and p["room"] == rid for p in props):  # enemy zone: red hatch
            xsP, ysP = [p[0] for p in poly], [p[1] for p in poly]
            for c in L.cells[rid]:
                cx, cz = P(L.floor_of(r), (c[0] + 0.5) * L.g, (c[1] + 0.5) * L.g)
                if (c[0] + c[1]) % 3 == 0:
                    dr.line([cx - L.g * sc / 2, cz + L.g * sc / 2, cx + L.g * sc / 2, cz - L.g * sc / 2], fill=_hex(ENEMY, 70), width=1)
            dr.line(poly + [poly[0]], fill=_hex(ENEMY), width=2)
    heights = []
    for p in sorted(props, key=lambda p: p["kind"] not in ("platform", "gap")):  # ground features under the rest
        fid = L.floor_of(L.rooms[p["room"]])
        fx0, fz0, fx1, fz1 = foot(p)
        a, b = P(fid, fx0, fz0), P(fid, fx1, fz1)
        box = _prop_draw(dr, p, a[0], a[1], b[0], b[1], B)
        taken.append(box)
        if p["kind"] in ("platform", "gap"):  # stairs and ramps show their arrow; the platform carries the number
            heights.append((p, box))
    # reserve the route numbers and point icons first, so room labels go around them
    route_ids = [rid for rid in data.get("route", []) if rid in L.rooms]
    route_at = [P(L.floor_of(L.rooms[rid]), *L.centre(rid)) for rid in route_ids]
    taken += [(x - 11, z - 11, x + 11, z + 11) for x, z in route_at]
    taken += [(P(L.floor_of(p), *p["at"])[0] - 8, P(L.floor_of(p), *p["at"])[1] - 8,
               P(L.floor_of(p), *p["at"])[0] + 8, P(L.floor_of(p), *p["at"])[1] + 8) for p in L.points if p.get("at")]
    for rid, r in L.rooms.items():  # room labels: in a free corner, shrunk to fit; else a numbered footnote
        poly = shape(r)
        cs = L.cells[rid]
        if len(poly) < 3 or not cs or r.get("label") == "":
            continue  # an empty label: a plain cell (maze, tile map)
        fid = L.floor_of(r)
        xs_, zs_ = [p[0] for p in poly], [p[1] for p in poly]
        lab = r.get("label", rid)
        size = "%gx%g m" % (max(xs_) - min(xs_), max(zs_) - min(zs_))
        if "y" in r:
            size = "height %+g m%s" % (r["y"], "" if edge_of[rid] == "wall" else ", %s edge" % edge_of[rid])
        size = "" if props and "y" not in r else size  # the plan is drawn to scale; the list under it gives contents
        z_txt = "" if props else ", ".join("%d %s" % (e.get("count", 1), e.get("kind", "enemy")) for z in zone_of.get(rid, []) for e in z.get("enemies", []))
        done = False
        for fs in (16, 14, 13, 12, 11, 10):
            lines = [(lab, B[fs], _hex("#2a2420"))] + ([(size, F[12 if fs >= 12 else 11], _hex("#5a5048"))] if size else [])
            if z_txt:
                lines.append((z_txt, B[11], _hex(ENEMY)))
            for keep in (len(lines), 2, 1):
                ls = lines[:keep]
                tw = max(dr.textlength(s, font=fo) for s, fo, _ in ls) + 10
                th = sum(fo.size + 3 for _, fo, _ in ls) + 6
                for c in sorted(cs, key=lambda c: (c[1], c[0]))[:400]:  # top rows first
                    ax, az = P(fid, c[0] * L.g, c[1] * L.g)
                    box = (ax, az, ax + tw, az + th)
                    # the whole box must lie on the room's own cells
                    ci0, ci1 = c[0], c[0] + int(math.ceil(tw / (L.g * sc))) - 1
                    ck0, ck1 = c[1], c[1] + int(math.ceil(th / (L.g * sc))) - 1
                    if any((i, k) not in cs for i in range(ci0, ci1 + 1) for k in range(ck0, ck1 + 1)) or _hits(box, taken):
                        continue
                    y = az + 4
                    for s, fo, col in ls:
                        dr.text((ax + 5, y), s, font=fo, fill=col)
                        y += fo.size + 3
                    taken.append(box)
                    done = True
                    if keep < len(lines):
                        footnotes.append("%s: %s" % (lab, "  ".join(s for s, _, _ in lines[keep:])))
                    break
                if done:
                    break
            if done:
                break
        if not done:
            n = len([x for x in footnotes if x.startswith("[")]) + 1
            footnotes.append("[%d] %s  %s%s" % (n, lab, size, ("  (" + z_txt + ")") if z_txt else ""))
            c = min(cs, key=lambda c: (c[1], c[0]))
            ax, az = P(fid, c[0] * L.g, c[1] * L.g)
            text((ax + 2, az + 1), str(n), B[11], _hex("#2a2420"), force=True)

    for p, (bx0, by0, bx1, by1) in heights:  # heights in metres beside each raised or sunk thing
        s = ("GAP %g m, %+g m" % (min(p["size"]), p["h"])) if p["kind"] == "gap" else "%+g m" % p["h"]
        cx, cy = (bx0 + bx1) / 2, (by0 + by1) / 2
        for xy, anc in (((bx1 + 3, cy), "lm"), ((cx, by0 - 2), "md"), ((cx, by1 + 2), "ma"), ((bx0 - 3, cy), "rm")):
            if text(xy, s, B[12], _hex("#1d3d5c" if p["kind"] != "gap" else "#000000"), anchor=anc, pad=1):
                break

    for ln in L.links:  # links
        if ln.get("from") not in L.rooms or ln.get("to") not in L.rooms:
            continue
        ra, rb = L.rooms[ln["from"]], L.rooms[ln["to"]]
        kind = ln.get("kind", "door")
        col = _hex(KEY_COLOUR[ln["key"]]) if ln.get("key") in KEY_COLOUR else _hex("#5a3a1a")
        if kind == "warp" or "at" not in ln:
            pa, pb = P(L.floor_of(ra), *L.centre(ln["from"])), P(L.floor_of(rb), *L.centre(ln["to"]))
            _dashed(dr, pa, pb, _hex("#8040c0"), 2, 6, 6)
            continue
        for fid in {L.floor_of(ra), L.floor_of(rb)}:
            cx, cz = P(fid, *ln["at"])
            other = rb if L.floor_of(ra) == fid else ra
            s = max(5, min(12, L.g * sc * 0.7))
            if kind in ("door", "opening", "corridor", "one_way", "gap"):
                ca, cb = L.centre(ln["from"]), L.centre(ln["to"])
                horiz = abs(cb[0] - ca[0]) < abs(cb[1] - ca[1])  # the bar runs across the way through
                if kind == "gap":
                    dr.ellipse([cx - s, cz - s, cx + s, cz + s], outline=_hex("#000000"), width=2)
                else:
                    w = 3 if kind == "opening" else 6
                    if horiz:
                        dr.rectangle([cx - s, cz - w / 2, cx + s, cz + w / 2], fill=col if kind != "opening" else _hex("#f7f5f0"), outline=_hex("#000000") if ln.get("key") else None)
                    else:
                        dr.rectangle([cx - w / 2, cz - s, cx + w / 2, cz + s], fill=col if kind != "opening" else _hex("#f7f5f0"), outline=_hex("#000000") if ln.get("key") else None)
            elif kind in ("ramp", "stairs"):
                dr.rectangle([cx - s, cz - s, cx + s, cz + s], fill=_hex("#ffffff"), outline=_hex("#303030"), width=2)
                for k in range(3 if kind == "stairs" else 1):
                    o = -s / 2 + k * s / 2 if kind == "stairs" else 0
                    dr.line([cx - s * 0.6, cz + s * 0.3 + o / 2, cx, cz - s * 0.3 + o / 2, cx + s * 0.6, cz + s * 0.3 + o / 2], fill=_hex("#303030"), width=2)
            elif kind == "lift":
                dr.rectangle([cx - s, cz - s, cx + s, cz + s], fill=_hex("#303030"))
                dr.polygon([(cx, cz - s * 0.7), (cx - s * 0.5, cz - s * 0.1), (cx + s * 0.5, cz - s * 0.1)], fill="white")
                dr.polygon([(cx, cz + s * 0.7), (cx - s * 0.5, cz + s * 0.1), (cx + s * 0.5, cz + s * 0.1)], fill="white")
            if L.floor_of(ra) != L.floor_of(rb):
                text((cx + s + 3, cz - 7), "to %s" % L.floor_of(other), B[11], _hex("#303030"))
            if ln.get("key"):
                text((cx + s + 3, cz + 4), "DOOR %s" % ln["key"], B[12], _hex(KEY_TEXT[ln["key"]]))
            elif ln.get("flag"):
                text((cx + s + 3, cz + 4), "GATE (%s)" % ln["flag"], B[11], _hex("#505050"))
            elif ln.get("needs"):
                text((cx + s + 3, cz + 4), "needs %s" % ln["needs"], B[11], _hex(POINT_COLOUR["upgrade"]))
            if ln.get("oneway") or kind == "one_way":
                ca, cb = L.centre(ln["from"]), L.centre(ln["to"])
                dx, dz = cb[0] - ca[0], cb[1] - ca[1]
                n = math.hypot(dx, dz) or 1
                dx, dz = dx / n, dz / n
                tip = (cx + dx * 16, cz + dz * 16)
                dr.line([cx - dx * 10, cz - dz * 10, tip[0], tip[1]], fill=_hex("#000000"), width=3)
                dr.polygon([tip, (tip[0] - dx * 9 - dz * 6, tip[1] - dz * 9 + dx * 6), (tip[0] - dx * 9 + dz * 6, tip[1] - dz * 9 - dx * 6)], fill=_hex("#000000"))

    def route_line(ids, col, dash, gap, width, numbered):
        pts = L.path_points(ids)
        for (a, fa), (b, fb) in zip(pts, pts[1:]):
            if fa == fb:
                _dashed(dr, P(fa, *a), P(fb, *b), _hex(col, 200), width, dash, gap)
        if numbered:
            n = 0
            for rid in ids:
                if rid not in L.rooms:
                    continue
                n += 1
                cx, cz = P(L.floor_of(L.rooms[rid]), *L.centre(rid))
                dr.ellipse([cx - 10, cz - 10, cx + 10, cz + 10], fill=_hex(col), outline="white", width=2)
                dr.text((cx, cz), str(n), font=B[12], fill="white", anchor="mm")
                taken.append((cx - 11, cz - 11, cx + 11, cz + 11))

    for side in data.get("optional", []):
        route_line(side, OPTIONAL, 2, 5, 3, False)
    route_line(data.get("route", []), ROUTE, 10, 7, 3, True)

    for p in L.points:  # points
        if not p.get("at"):
            continue
        kind = p.get("kind")
        cx, cz = P(L.floor_of(p), *p["at"])
        col = _hex(KEY_COLOUR.get(p.get("key"), "#000000")) if kind == "key" else _hex(POINT_COLOUR.get(kind, "#000000"))
        r = 9 if kind in ("start", "goal", "boss") else 7
        _icon(dr, kind, cx, cz, r, col, B)
        taken.append((cx - r - 1, cz - r - 1, cx + r + 1, cz + r + 1))
        lab = {"start": "START", "goal": "GOAL", "key": "KEY %s" % p.get("key", "?"), "checkpoint": "CHECKPOINT",
               "boss": "BOSS", "shop": "SHOP"}.get(kind, "")
        lab = p.get("label") or lab or kind.upper()
        if p.get("count"):
            lab += " x%d" % p["count"]
        font = B[13] if kind in ("start", "goal", "boss", "key") else B[11]
        tcol = _hex(KEY_TEXT.get(p.get("key"), "#000000")) if kind == "key" else (_hex("#8a6000") if kind == "goal" else col)
        for dx, dz, anc in ((r + 4, 0, "lm"), (-r - 4, 0, "rm"), (0, r + 4, "ma"), (0, -r - 4, "md")):
            if text((cx + dx, cz + dz), lab, font, tcol, anchor=anc, pad=2):
                break

    # legend
    lx, ly = W - LEG + 10, TOP + 6
    dr.rectangle([W - LEG, TOP - 10, W, H], fill=_hex("#ece8e0"))
    dr.text((lx, ly), "LEGEND", font=B[16], fill=_hex("#25303a"))
    ly += 26
    used_rooms = sorted({r.get("kind", "room") for r in L.rooms.values()})
    for k in used_rooms:
        dr.rectangle([lx, ly, lx + 22, ly + 14], fill=_hex(ROOM_FILL.get(k, "#dddddd")), outline=_hex("#4a4038"), width=2)
        dr.text((lx + 30, ly), k, font=F[13], fill="black")
        ly += 19
    if data.get("zones"):
        dr.rectangle([lx, ly, lx + 22, ly + 14], outline=_hex(ENEMY), width=2)
        dr.line([lx + 2, ly + 12, lx + 20, ly + 2], fill=_hex(ENEMY, 120))
        dr.text((lx + 30, ly), "enemy zone (kind and count)", font=F[13], fill="black")
        ly += 19
    used_pts = []
    for p in L.points:
        k = p.get("kind") if p.get("kind") != "key" else "key " + str(p.get("key"))
        if k not in used_pts:
            used_pts.append(k)
    for k in used_pts:
        kind = k.split()[0]
        col = _hex(KEY_COLOUR.get(k[-1], "#000")) if kind == "key" else _hex(POINT_COLOUR.get(kind, "#000000"))
        _icon(dr, kind, lx + 11, ly + 7, 7, col, B)
        dr.text((lx + 30, ly), k + (" (engine key colour)" if kind == "key" else ""), font=F[13], fill="black")
        ly += 19
    link_kinds = sorted({ln.get("kind", "door") for ln in L.links})
    if any(ln.get("key") for ln in L.links):
        dr.rectangle([lx + 2, ly + 4, lx + 20, ly + 10], fill=_hex(KEY_COLOUR["A"]), outline="black")
        dr.text((lx + 30, ly), "locked door (opened by its key)", font=F[13], fill="black")
        ly += 19
    for k in link_kinds:
        desc = {"door": "door", "opening": "opening (no door)", "corridor": "doorway into corridor", "ramp": "ramp between levels",
                "stairs": "stairs between floors", "lift": "lift", "gap": "jump gap", "one_way": "one-way drop", "warp": "warp / travel"}[k] if k in LINK_KINDS else k
        if k == "door":
            dr.rectangle([lx + 2, ly + 4, lx + 20, ly + 10], fill=_hex("#5a3a1a"))
        elif k == "warp":
            _dashed(dr, (lx, ly + 7), (lx + 22, ly + 7), _hex("#8040c0"), 2, 4, 4)
        elif k == "lift":
            dr.rectangle([lx + 4, ly, lx + 18, ly + 14], fill=_hex("#303030"))
        elif k in ("ramp", "stairs"):
            dr.rectangle([lx + 4, ly, lx + 18, ly + 14], outline=_hex("#303030"), width=2)
            dr.line([lx + 6, ly + 10, lx + 11, ly + 4, lx + 16, ly + 10], fill=_hex("#303030"), width=2)
        elif k == "gap":
            dr.ellipse([lx + 4, ly, lx + 18, ly + 14], outline="black", width=2)
        else:
            dr.rectangle([lx + 2, ly + 5, lx + 20, ly + 9], fill=_hex("#5a3a1a"))
        dr.text((lx + 30, ly), desc, font=F[13], fill="black")
        ly += 19
    if any(ln.get("oneway") or ln.get("kind") == "one_way" for ln in L.links):
        dr.line([lx + 2, ly + 7, lx + 16, ly + 7], fill="black", width=3)
        dr.polygon([(lx + 22, ly + 7), (lx + 14, ly + 2), (lx + 14, ly + 12)], fill="black")
        dr.text((lx + 30, ly), "one way only", font=F[13], fill="black")
        ly += 19
    _dashed(dr, (lx, ly + 7), (lx + 22, ly + 7), _hex(ROUTE), 3, 6, 4)
    dr.text((lx + 30, ly), "main route (numbered order)", font=F[13], fill="black")
    ly += 19
    if data.get("optional"):
        _dashed(dr, (lx, ly + 7), (lx + 22, ly + 7), _hex(OPTIONAL), 3, 2, 4)
        dr.text((lx + 30, ly), "optional route", font=F[13], fill="black")
        ly += 19
    seen = []
    for p in props:  # one row per kind (and type) of prop, drawn as on the map
        k = (p["kind"], p.get("type") if p["kind"] in ("hazard", "pickup", "deco", "spawn", "building") else None)
        if k not in seen:
            seen.append(k)
    if seen:
        ly += 6
        dr.text((lx, ly), "THINGS (to scale, top-down)", font=B[13], fill=_hex("#25303a"))
        ly += 19
    for kind, typ in sorted(seen, key=lambda k: (k[0], k[1] or "")):
        demo = {"kind": kind, "type": typ, "yaw": 0, "h": 1.2 if kind != "gap" else -2, "size": [1, 1]}
        _prop_draw(dr, demo, lx + 3, ly, lx + 19, ly + 15, B, legend=True)
        dr.text((lx + 30, ly), PROP_TEXT.get(kind, kind).replace("%s", typ or ""), font=F[13], fill="black")
        ly += 19
    ly += 8

    def para(title, lines, fnt=F[12]):
        nonlocal ly
        if not lines:
            return
        dr.text((lx, ly), title, font=B[13], fill=_hex("#25303a"))
        ly += 18
        for s in lines:
            for row in _wrap(dr, s, fnt, LEG - 24):
                if ly > H - 16:
                    return
                dr.text((lx + 4, ly), row, font=fnt, fill=_hex("#30302c"))
                ly += 15
        ly += 6

    para("Small rooms", footnotes)
    para("Notes", data.get("notes", []))
    para("Mechanics", [", ".join(data.get("mechanics", []))])
    kit = data.get("kit", {})
    para("Kit", [", ".join(kit.get("pieces", []))] if kit.get("pieces") else [])
    for ref in data.get("refs", []):  # the reference pictures the layout was traced from, shown with it
        fp = os.path.join(ROOT, ref)
        if os.path.isfile(fp) and ly < H - 120:
            im = Image.open(fp).convert("RGB")
            im.thumbnail((LEG - 24, max(60, (H - ly - 40) // 2)))
            dr.text((lx, ly), "REFERENCE  " + os.path.basename(ref), font=B[11], fill=_hex("#25303a"))
            img.paste(im, (int(lx), int(ly + 15)))
            ly += im.height + 24
    if rows:  # what is in each room, under the map
        y0 = H - list_h + 6
        dr.text((M, y0), "IN EACH ROOM (route order)", font=B[14], fill=_hex("#25303a"))
        cw = (W - LEG - 2 * M) / cols
        for ci, col in enumerate(rows):
            for j, s in enumerate(col):
                dr.text((M + ci * cw, y0 + 22 + j * 17), s, font=F[12], fill=_hex("#30302c"))
    img.convert("RGB").save(out)
    return out


PROP_TEXT = {"crate": "crate (breakable)", "crate_stack": "crate stack, 2 high (breakable)", "pillar": "pillar (cover)",
             "wall": "low wall (cover)", "hazard": "hazard: %s", "pickup": "pickup: %s", "vendor": "vendor stall",
             "checkpoint": "checkpoint flag", "deco": "dressing: %s", "platform": "raised platform, ledge edges (+h m)",
             "ramp": "ramp, rises towards the arrow", "stairs": "stairs, rise towards the arrow", "gap": "gap to jump (width, depth)",
             "spawn": "%s enemy spawn, faces the point",
             "building": "building: %s (obstacle, cover)", "pad": "landing pad (0.4 m deck)", "arch": "rock arch, walk through"}


def _plural(n, noun):
    return "%d %s" % (n, noun if n == 1 else (noun if noun.endswith("s") else noun + ("es" if noun.endswith(("sh", "x")) else "s")))


def room_list(L, data, props):
    """One line per room with props: 'ARENA 1: 6 crates, 2 pillars, 5 melee spawns ...', route order first."""
    if not props:
        return []
    route = [r for r in data.get("route", []) if r in L.rooms]
    out = []
    for rid in route + [r for r in L.rooms if r not in route]:
        got = {}
        for p in props:
            if p["room"] != rid:
                continue
            k, t = p["kind"], p.get("type")
            noun = {"spawn": "%s spawn" % t, "pickup": "%s pickup" % t, "hazard": "%s hazard" % t,
                    "deco": "barrel" if t == "barrels" else t, "building": t or "building",
                    "crate_stack": "crate stack", "checkpoint": "checkpoint"}.get(k, k)
            if k in ("platform", "stairs", "ramp"):
                noun += " %+g m" % p["h"]
            if k == "gap":
                noun = "jump gap %g m" % min(p["size"])
            got[noun] = got.get(noun, 0) + 1
        if got:
            name = L.rooms[rid].get("label") or "%s %s" % (L.rooms[rid].get("kind", "room"), rid)
            parts = []
            for noun, n in got.items():
                w = noun.split(" ")
                parts.append(_plural(n, w[0]) + "".join(" " + x for x in w[1:]) if w[0] in ("platform", "stairs", "ramp", "jump")
                             else _plural(n, noun))
            out.append("%s: %s" % (name, ", ".join(parts)))
    return out


def _prop_draw(dr, p, x0, y0, x1, y1, B, legend=False):
    """A prop's top-down symbol in its pixel box (grown to stay readable); returns the box drawn."""
    k, t = p.get("kind"), p.get("type")
    cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    lo = 9 if k in ("pickup", "spawn", "checkpoint") else 6
    if k == "pickup":  # a round symbol however flat the model's box
        s = max(x1 - x0, y1 - y0)
        x0, x1, y0, y1 = cx - s / 2, cx + s / 2, cy - s / 2, cy + s / 2
    if x1 - x0 < lo:
        x0, x1 = cx - lo / 2, cx + lo / 2
    if y1 - y0 < lo:
        y0, y1 = cy - lo / 2, cy + lo / 2
    r = min(x1 - x0, y1 - y0) / 2
    a = math.radians(p.get("yaw", 0))
    fx, fy = -math.sin(a), -math.cos(a)  # facing, in picture pixels (z is drawn down)
    if k in ("crate", "crate_stack"):
        dr.rectangle([x0, y0, x1, y1], fill=_hex("#b9803e"), outline=_hex("#4a2c0c"), width=2)
        dr.line([x0, y0, x1, y1], fill=_hex("#4a2c0c"), width=1)
        dr.line([x0, y1, x1, y0], fill=_hex("#4a2c0c"), width=1)
        if k == "crate_stack":
            dr.rectangle([x0 + 3, y0 + 3, x1 - 3, y1 - 3], outline=_hex("#4a2c0c"), width=2)
    elif k == "pillar":
        dr.ellipse([x0, y0, x1, y1], fill=_hex("#5d5f6a"), outline=_hex("#000000"), width=2)
    elif k == "wall":
        dr.rectangle([x0, y0, x1, y1], fill=_hex("#44464e"), outline=_hex("#000000"))
    elif k == "hazard":
        dr.rectangle([x0, y0, x1, y1], fill=_hex("#ff7a10"), outline=_hex("#000000"), width=2)
        if t in ("saw", "mine", "fire"):
            dr.ellipse([cx - r * .55, cy - r * .55, cx + r * .55, cy + r * .55], fill=_hex("#c01010" if t == "fire" else "#202020"))
        elif r >= 5:
            dr.text((cx, cy), "!", font=B[10], fill="black", anchor="mm")
    elif k == "pickup":
        col = {"health": "#e02828", "ammo": "#6b7a2a", "coin": "#f0c020"}.get(t, "#8a4fd0")
        dr.ellipse([x0, y0, x1, y1], fill=_hex(col), outline=_hex("#ffffff"), width=2)
        if t == "health":
            dr.line([cx - r * .5, cy, cx + r * .5, cy], fill="white", width=2)
            dr.line([cx, cy - r * .5, cx, cy + r * .5], fill="white", width=2)
    elif k == "vendor":
        dr.rectangle([x0, y0, x1, y1], fill=_hex("#8a4a8a"), outline=_hex("#000000"), width=2)
        dr.text((cx, cy), "$", font=B[11], fill="white", anchor="mm")
    elif k == "checkpoint":
        _icon(dr, "checkpoint", cx, cy, max(5, r), _hex(POINT_COLOUR["checkpoint"]), B)
    elif k == "deco" and t != "outcrop":
        if t == "tree":  # a canopy wider than the trunk that blocks
            q = r if legend else max(r * 2.2, 5)
            dr.ellipse([cx - q, cy - q, cx + q, cy + q], fill=_hex("#3d8b3d", 170), outline=_hex("#1f5a1f"))
            dr.ellipse([cx - 2, cy - 2, cx + 2, cy + 2], fill=_hex("#5a3a1a"))
        elif t == "rock":
            dr.polygon([(x0, cy), (cx - r * .4, y0), (x1, y0 + r * .5), (x1 - r * .2, y1), (cx - r * .5, y1)], fill=_hex("#8f8f8f"), outline=_hex("#3a3a3a"))
        elif t == "bush":
            dr.ellipse([x0, y0, x1, y1], fill=_hex("#7cbf5a"), outline=_hex("#3f7a2a"))
        else:
            dr.ellipse([x0, y0, x1, y1], fill=_hex("#8a5a2a"), outline=_hex("#3a2008"))
    elif k in ("platform", "ramp", "stairs"):
        dr.rectangle([x0, y0, x1, y1], fill=_hex("#b9cde0" if k == "platform" else "#e2eaf1"), outline=_hex("#1d3d5c"), width=3 if k == "platform" else 2)
        if k == "platform" and not legend:  # ledge ticks all round
            n = max(2, int((x1 - x0) / 8))
            for j in range(1, n):
                xx, yy = x0 + (x1 - x0) * j / n, y0 + (y1 - y0) * j / n
                dr.line([xx, y0, xx, y0 + 5], fill=_hex("#1d3d5c"), width=1)
                dr.line([xx, y1, xx, y1 - 5], fill=_hex("#1d3d5c"), width=1)
                dr.line([x0, yy, x0 + 5, yy], fill=_hex("#1d3d5c"), width=1)
                dr.line([x1, yy, x1 - 5, yy], fill=_hex("#1d3d5c"), width=1)
        if k == "stairs":  # treads across the way up
            for j in (-.5, 0, .5):
                ox, oy = fx * r * j, fy * r * j
                dr.line([cx + ox - fy * r * .8, cy + oy + fx * r * .8, cx + ox + fy * r * .8, cy + oy - fx * r * .8], fill=_hex("#1d3d5c"), width=1)
        if k in ("ramp", "stairs"):
            tip = (cx + fx * r * .8, cy + fy * r * .8)
            dr.line([cx - fx * r * .7, cy - fy * r * .7, tip[0], tip[1]], fill=_hex("#1d3d5c"), width=2)
            dr.polygon([tip, (tip[0] - fx * 5 - fy * 4, tip[1] - fy * 5 + fx * 4), (tip[0] - fx * 5 + fy * 4, tip[1] - fy * 5 - fx * 4)], fill=_hex("#1d3d5c"))
    elif k == "gap":
        dr.rectangle([x0, y0, x1, y1], fill=_hex("#1a1a1a"), outline=_hex("#000000"))
        for j in range(1, int((x1 - x0 + y1 - y0) / 6)):  # hatched: a drop; each line x + y = x0 + y0 + o, kept in the box
            o = x0 + y0 + j * 6
            ya, yb = max(y0, o - x1), min(y1, o - x0)
            if ya < yb:
                dr.line([o - ya, ya, o - yb, yb], fill=_hex("#555555"), width=1)
        dr.rectangle([x0, y0, x1, y1], outline=_hex("#000000"), width=2)
    elif k == "building":
        if t == "tower":
            dr.ellipse([x0, y0, x1, y1], fill=_hex("#7a6e96"), outline=_hex("#2a2238"), width=2)
            dr.ellipse([cx - r * .45, cy - r * .45, cx + r * .45, cy + r * .45], fill=_hex("#c8a03c"))
        else:
            dr.rectangle([x0, y0, x1, y1], fill=_hex("#7a6e96"), outline=_hex("#2a2238"), width=2)
            dr.line([x0, cy, x1, cy], fill=_hex("#c8a03c"), width=2)  # roof ridge
            if t == "hangar":  # its wide doorway on the +z side
                dr.rectangle([x0 + (x1 - x0) * .2, y1 - max(3, (y1 - y0) * .12), x1 - (x1 - x0) * .2, y1], fill=_hex("#151018"))
    elif k == "pad":
        q = [(cx + r * math.cos(math.pi / 8 + j * math.pi / 4), cy + r * math.sin(math.pi / 8 + j * math.pi / 4)) for j in range(8)]
        dr.polygon(q, fill=_hex("#8c8c96"), outline=_hex("#e8c43a"))
        dr.ellipse([cx - r * .35, cy - r * .35, cx + r * .35, cy + r * .35], outline=_hex("#e8c43a"), width=2)
    elif k == "arch":  # two legs with the span between: walked through
        lw = (x1 - x0) * .18
        dr.rectangle([x0, y0, x0 + lw, y1], fill=_hex("#8a4a2c"), outline=_hex("#3a2018"))
        dr.rectangle([x1 - lw, y0, x1, y1], fill=_hex("#8a4a2c"), outline=_hex("#3a2018"))
        dr.line([x0 + lw, cy, x1 - lw, cy], fill=_hex("#8a4a2c"), width=3)
    elif k == "deco" and t == "outcrop":
        dr.polygon([(x0, cy), (cx - r * .3, y0), (x1, y0 + (y1 - y0) * .25), (x1, y1 - (y1 - y0) * .2), (cx, y1)], fill=_hex("#9a5030"), outline=_hex("#3a2018"))
    elif k == "spawn":
        col = {"melee": "#c03030", "ranged": "#e06a10"}.get(t, "#9a2a8a")
        q = max(r, 6)
        pts = [(cx + fx * q * 1.2, cy + fy * q * 1.2), (cx - fx * q * .8 - fy * q * .8, cy - fy * q * .8 + fx * q * .8),
               (cx - fx * q * .8 + fy * q * .8, cy - fy * q * .8 - fx * q * .8)]
        dr.polygon(pts, fill=_hex(col), outline=_hex("#ffffff"))
    else:
        dr.rectangle([x0, y0, x1, y1], outline=_hex("#000000"))
    return (x0, y0, x1, y1)


def _wrap(dr, s, font, width):
    rows, cur = [], ""
    for w in s.split():
        t = (cur + " " + w).strip()
        if dr.textlength(t, font=font) > width and cur:
            rows.append(cur)
            cur = w
        else:
            cur = t
    return rows + ([cur] if cur else [])


def _dashed(dr, a, b, col, width, dash, gap):
    n = math.hypot(b[0] - a[0], b[1] - a[1])
    if n < 1:
        return
    dx, dz = (b[0] - a[0]) / n, (b[1] - a[1]) / n
    t = 0.0
    while t < n:
        e = min(n, t + dash)
        dr.line([a[0] + dx * t, a[1] + dz * t, a[0] + dx * e, a[1] + dz * e], fill=col, width=width)
        t = e + gap


def _icon(dr, kind, cx, cz, r, col, B):
    if kind == "start":
        dr.ellipse([cx - r, cz - r, cx + r, cz + r], fill=col, outline="white", width=2)
        dr.polygon([(cx - 3, cz - 5), (cx - 3, cz + 5), (cx + 5, cz)], fill="white")
    elif kind == "goal":
        pts = [(cx + r * 1.2 * math.cos(math.pi / 2 + i * math.pi / 5) * (1 if i % 2 == 0 else 0.45),
                cz - r * 1.2 * math.sin(math.pi / 2 + i * math.pi / 5) * (1 if i % 2 == 0 else 0.45)) for i in range(10)]
        dr.polygon(pts, fill=col, outline=(60, 40, 0, 255))
    elif kind == "key":
        dr.ellipse([cx - r, cz - r, cx + r * 0.4, cz + r * 0.4], fill=col, outline="black", width=2)
        dr.line([cx, cz, cx + r, cz + r], fill="black", width=3)
    elif kind == "checkpoint":
        dr.line([cx - r * 0.5, cz + r, cx - r * 0.5, cz - r], fill="black", width=2)
        dr.polygon([(cx - r * 0.5, cz - r), (cx + r, cz - r * 0.5), (cx - r * 0.5, cz)], fill=col)
    elif kind == "hazard":
        dr.polygon([(cx, cz - r), (cx - r, cz + r * 0.8), (cx + r, cz + r * 0.8)], fill=col, outline="black")
        dr.text((cx, cz + 1), "!", font=B[10], fill="black", anchor="mm")
    elif kind == "pickup":
        dr.ellipse([cx - r * 0.7, cz - r * 0.7, cx + r * 0.7, cz + r * 0.7], fill=col, outline="white", width=2)
    elif kind in ("npc", "shop"):
        dr.ellipse([cx - r * 0.45, cz - r, cx + r * 0.45, cz - r * 0.1], fill=col)
        dr.rectangle([cx - r * 0.7, cz, cx + r * 0.7, cz + r], fill=col)
        if kind == "shop":
            dr.text((cx + r, cz - r), "$", font=B[11], fill=col)
    elif kind == "landmark":
        dr.polygon([(cx, cz - r * 1.2), (cx + r, cz), (cx, cz + r * 1.2), (cx - r, cz)], fill=col, outline="white")
    elif kind == "boss":
        dr.ellipse([cx - r, cz - r, cx + r, cz + r], fill=col, outline="black", width=2)
        dr.text((cx, cz), "B", font=B[12], fill="white", anchor="mm")
    elif kind == "spawn":
        dr.line([cx - r, cz - r, cx + r, cz + r], fill=col, width=3)
        dr.line([cx - r, cz + r, cx + r, cz - r], fill=col, width=3)
    elif kind == "switch":
        dr.rectangle([cx - r * 0.7, cz - r * 0.4, cx + r * 0.7, cz + r * 0.6], fill=col)
        dr.line([cx, cz, cx + r * 0.6, cz - r], fill="black", width=2)
    elif kind == "upgrade":
        dr.rectangle([cx - r * 0.7, cz - r * 0.7, cx + r * 0.7, cz + r * 0.7], fill=col, outline="white", width=2)
        dr.text((cx, cz), "+", font=B[11], fill="white", anchor="mm")
    else:
        dr.ellipse([cx - 4, cz - 4, cx + 4, cz + 4], fill=col)


# ---------- sheet ----------

def sheet(folder, out=None):
    from PIL import Image, ImageDraw
    out = out or os.path.join(folder, "_sheet.png")
    files = [f for f in sorted(glob.glob(os.path.join(folder, "*.png"))) if not os.path.basename(f).startswith("_")]
    if not files:
        raise SystemExit("no pictures in %s" % folder)
    cols, tw = 4, 480
    thumbs = []
    for f in files:  # one at a time: small memory, no heavy CPU
        im = Image.open(f).convert("RGB")
        im.thumbnail((tw, tw * 2))
        thumbs.append((os.path.splitext(os.path.basename(f))[0], im.copy()))
        im.close()
    rows = [thumbs[i:i + cols] for i in range(0, len(thumbs), cols)]
    hs = [max(t[1].height for t in r) + 26 for r in rows]
    S = Image.new("RGB", (cols * (tw + 12) + 12, sum(hs) + 12 * (len(rows) + 1)), (230, 226, 218))
    d = ImageDraw.Draw(S)
    y = 12
    for r, h in zip(rows, hs):
        for i, (name, im) in enumerate(r):
            x = 12 + i * (tw + 12)
            S.paste(im, (x, y + 22))
            d.text((x, y + 2), name, font=_font(15, True), fill=(30, 40, 50))
        y += h + 12
    S.save(out)
    return out


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    if cmd == "render" and len(sys.argv) in (3, 4):
        print(render(sys.argv[2], sys.argv[3] if len(sys.argv) == 4 else None))
    elif cmd == "check" and len(sys.argv) == 3:
        problems = check(sys.argv[2])
        print("\n".join(problems) or "ok")
        sys.exit(1 if problems else 0)
    elif cmd == "sheet" and len(sys.argv) in (3, 4):
        print(sheet(sys.argv[2], sys.argv[3] if len(sys.argv) == 4 else None))
    elif cmd == "v2" and len(sys.argv) >= 3:
        args = [a for a in sys.argv[2:] if a != "--open-air"]
        v2 = make_v2(args[0], args[1] if len(args) > 1 else None, "--open-air" in sys.argv)
        print(v2, render(v2))
    else:
        raise SystemExit("usage: level_layout.py render <layout.json> [out.png] | check <layout.json> | sheet <folder> [out.png]"
                         " | v2 <layout.json> [out.json] [--open-air]")
