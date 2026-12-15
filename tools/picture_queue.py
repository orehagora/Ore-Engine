"""Picture queue: keeps Picture Maker making reference pictures in the background, one at a time.

    python tools/picture_queue.py build            writes library/pregen/PICTURE_QUEUE.json and PICTURE_QUEUE.md
    python tools/picture_queue.py next             the next TODO item
    python tools/picture_queue.py status           counts per stage
    python tools/picture_queue.py run [--only ID]  the loop (one picture at a time until the list is empty)
    python tools/picture_queue.py prompt ID        print one item's prompt (to make it in ChatGPT by hand)
    python tools/picture_queue.py made ID FILE [--by chatgpt]   mark an item DONE from a picture made elsewhere

Stages: 1 a level sheet per genre base that is a place, 2 a level sheet per game title (the owner's prompts first, then
the BUILD_ORDER step order, then by fewest bases needed), 3 HUD icon sheets (from HUD_SHEETS.md) then a player HUD
mock-up per genre then per title, 4 main menu icon sheets (the shared one, then per genre, per title).
Pictures go to library/refs/. Every prompt is built from our own records (genres.json, the breakdowns' sections 1/3/4,
the layouts' zone labels) and checked against tools/level_layout.py banned_words; one that cannot be cleaned is FAILED.
Rebuilding keeps every status. The runner holds library/pregen/picture_queue.lock (its pid) and logs to picture_queue.log.
"""
import ctypes
import glob
import hashlib
import json
import os
import re
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import level_layout  # noqa: E402  (banned_words, breakdown)
import title_playtime  # noqa: E402
from build_title_achievements import lookup as title_achievements  # noqa: E402
from build_title_rosters import lookup as title_roster, section_roles  # noqa: E402
from ore_picture import generate  # noqa: E402

LIB = level_layout.LIBRARY
PRE = os.path.join(LIB, "pregen")
REFS = os.path.join(LIB, "refs")
QUEUE = os.path.join(PRE, "PICTURE_QUEUE.json")
TABLE = os.path.join(PRE, "PICTURE_QUEUE.md")
LOCK = os.path.join(PRE, "picture_queue.lock")
LOG = os.path.join(PRE, "picture_queue.log")
ENDING = ("original designs only; no logos, no trademarks, no game titles, no real character likenesses; "
          "zone labels in plain words")
OWNER_TITLES = ["slay_the_spire", "valorant", "minecraft"]  # the owner's five prompts; the two mixes have no breakdown
PRIVATE = [w for w in [os.environ.get("USERNAME", "").lower(), "e:\\", "e:/", "c:\\", "users\\", "@"] if w]
BELOW_NORMAL = 0x00004000

# Genre bases that are a kind of place: archetype layout (library/layouts/archetypes) and the place in our words.
# Every other base is a system without a place of its own (UI, data, rules, AI, camera) and gets no level sheet.
PLACE = {
    "walking_sim": ("open_world", "an endless calm outdoor land of meadows, woods, ruins and lakes to wander through"),
    "block_sandbox": ("open_world", "an endless world built of chunky cube blocks: grass hills, forests, caves and a small first shelter"),
    "triggers_cutscenes_qte": ("linear_level", "a scripted walk through a tense set-piece path where events fire as you pass"),
    "placed_levels_keys_switches": ("room_chain", "a hand-built level of rooms with coloured key doors, wall switches, lifts and moving platforms"),
    "side_view_mode": ("side_scroll_stage", "a side-on scrolling stage of ledges, pits and platforms read from left to right"),
    "top_down_mode": ("overworld_dungeons", "a top-down overworld of fields and paths leading to a small dungeon"),
    "fixed_and_bank_cameras": ("one_building", "an old house of rooms seen from fixed corner cameras that switch as you move"),
    "platformer_movement": ("hub_and_spokes", "a bright platform course of floating islands, springs, ledges and gaps"),
    "swimming_deep_water": ("islands", "a coast with a deep lagoon, an underwater reef and sunken ruins"),
    "boss_phases": ("linear_level", "a path through a ruined stronghold ending in a big round boss arena"),
    "wave_spawner_director": ("closed_arena", "a walled survival yard where waves of enemies pour in from several gates"),
    "roguelike_run": ("dungeon_floors", "a dungeon floor of rooms and corridors made new each run, with stairs down"),
    "stealth_detection": ("one_building", "a guarded compound of yards, lit corridors and dark corners to sneak through"),
    "cover_shooting": ("linear_level", "a war-torn street of low walls, crates and wrecked cars used as cover"),
    "match_shell_teams_rounds": ("team_objective_map", "a team match map with two spawns, a middle lane and two objective sites"),
    "versus_fighting_core": ("closed_arena", "a one-on-one fighting stage on a flat floor with a scenic backdrop"),
    "vehicle_mover": ("open_world", "open country roads, dirt tracks and jumps for driving a car"),
    "race_manager_ai": ("race_loop", "a closed race circuit with a start line, bends, a boost strip and a shortcut"),
    "road_network_traffic": ("city_grid", "a city of street blocks with traffic, crossings and a police station"),
    "flight_mover": ("mission_field", "a wide airspace over coast, canyons and a small airbase runway"),
    "forced_scroll_stage": ("course", "a stage that scrolls forward on its own over sea and land toward a big boss"),
    "aim_power_shot": ("course", "a short golf hole: tee, fairway, bunkers, water and a flagged green"),
    "ball_sport_team_ai": ("sports_field", "a ball-sport pitch with two goals, lines and a small stand"),
    "board_trick_sports": ("course", "a snowy downhill run with ramps, rails and a finish gate"),
    "creature_collection_party": ("overworld_dungeons", "a country route of tall grass, a small town and a trainer gym"),
    "grid_tactics": ("strategy_map", "a battle ground laid out on a square grid with cover, high ground and two armies"),
    "strategy_base": ("strategy_map", "a strategy map with a home base, resource fields and a rival base"),
    "grid_build_mode": ("build_plot", "an empty plot on a grid beside a road, ready for buildings, paths and walls"),
    "npc_life_sim": ("open_world", "a small village of houses, a square, a shop and fields where villagers live their day"),
    "factory_logistics": ("build_plot", "a factory floor of machines joined by belts, with ore fields and power poles"),
    "tower_defence": ("lanes_map", "a winding enemy lane from an entry gate to a castle, with tower spots beside it"),
    "adventure_interaction": ("room_chain", "a few connected rooms full of objects to look at, take and use"),
    "stalker_threat_ai": ("open_world", "a dark foggy wood at night with a few notes pinned to trees and one hunter"),
    "fishing_minigame": ("islands", "a quiet lake shore with a wooden pier, a boat and reeds"),
    "snap_piece_building": ("build_plot", "a clearing where walls, floors and ramps are snapped together into a base"),
}

HUD_WORDS = [  # (keyword in our text, HUD element)
    (r"health|hit-points|hearts?|hp\b", "a health bar"), (r"armou?r|shield", "an armour or shield bar"),
    (r"ammo|magazine", "an ammo counter"), (r"stamina", "a stamina bar"), (r"mana|energy", "an energy bar"),
    (r"money|coins|credits|bolts?\b|gold|currency", "a money counter"), (r"weapon wheel", "a weapon wheel"), (r"score", "a score counter"),
    (r"timer|clock|round", "a round or time clock"), (r"minimap|radar|map", "a minimap"),
    (r"lap|position", "a lap and position counter"), (r"speed", "a speedometer"), (r"combo", "a combo counter"),
    (r"boss", "a boss health bar"), (r"lives", "a lives counter"), (r"hotbar|inventory|slot", "an item hotbar"),
    (r"wave", "a wave counter"), (r"abilit|cooldown|skill", "ability icons with cooldowns"),
    (r"hunger|food", "a hunger bar"), (r"compass", "a compass strip"), (r"crosshair|aim", "a crosshair"),
    (r"xp|experience|level-up", "an experience bar"), (r"cards?|hand\b", "a hand of cards with an energy counter"),
]

ICON_STYLE = ("in a late-1990s 32-bit console style: chunky low-resolution pixel art, hard pixel edges, no anti-aliasing, "
              "a limited palette, each icon with a 1-pixel dark outline and simple two-tone shading. A strict grid of "
              "%d columns by %d rows, equal square cells, one icon centred in each cell, the same size, lots of empty "
              "margin, on a flat solid magenta (#FF00FF) background. No text, no letters, no numbers, no labels, no "
              "watermark.")
MENU_ICONS = ("new game sparkle, continue arrow, load folder, save disk; options cog, sound speaker, controls gamepad, "
              "credits scroll; level select map, achievements trophy, character head, quit door")


def now():
    return time.strftime("%Y-%m-%d %H:%M")


def _load(f, default):
    try:
        return json.load(open(f, encoding="utf-8"))
    except (OSError, ValueError):
        return default


def write_json(f, data):
    tmp = f + ".tmp"
    with open(tmp, "w", encoding="utf-8") as fh:
        json.dump(data, fh, indent=1, ensure_ascii=False)
    os.replace(tmp, f)


# ---------- text from our records ----------

def section(text, n):
    m = re.search(r"^## %d\.[^\n]*\n(.*?)(?=^## \d|\Z)" % n, text, re.S | re.M)
    return m.group(1) if m else ""


def clean(s):
    """Our record's words without parentheses, markup, quotes and mid-sentence proper names."""
    s = re.sub(r"\([^)]*\)|\[[^\]]*\]|`[^`]*`|\*\*[^*]+\*\*:?", " ", s)
    s = re.sub(r'"[^"]*"', " ", s)
    s = re.sub(r"(?<=[a-z,;] )[A-Z][\w'&\-]*", "", s)  # capitalised word inside a sentence = a name
    s = re.sub(r"\s+([,;.])", r"\1", re.sub(r"\s+", " ", s))
    return s.strip(" ,;:-.")


def bullets(sec, prefer=()):
    out = [ln.strip()[2:] for ln in sec.splitlines() if ln.strip().startswith("- ")]
    out += [ln.strip() for ln in sec.splitlines() if ln.strip().startswith("**") and not ln.strip().startswith("- ")]
    pick = [b for b in out if any(re.match(r"\*\*%s" % p, b, re.I) for p in prefer)]
    return pick or out[:1]


def first_sentence(s, cap=220):
    s = clean(s)
    s = re.split(r"(?<=[.;])\s", s)[0] if len(s) > cap else s
    return s[:cap].rstrip(" ,;.")


def scrub(text, ban):
    """Drop every clause that holds a banned word."""
    parts = re.split(r"(?<=[,;.])\s+", text)
    return " ".join(p for p in parts if not hits(p, ban)).strip(" ,;.")


_RX = {}


def hits(text, ban):
    key = frozenset(ban)
    if key not in _RX:
        _RX[key] = re.compile(r"(?<![a-z0-9])(%s)(?![a-z0-9])" % "|".join(
            re.escape(w) for w in sorted(ban, key=len, reverse=True)) if ban else r"(?!x)x")
    return sorted(set(m.group(1) for m in _RX[key].finditer(text.lower())))


_TB = []


def title_ban():
    if not _TB:
        _TB.append(_title_ban())
    return _TB[0]


def _title_ban():
    """Every known game title (full, lower case) on top of banned_words."""
    q = _load(os.path.join(LIB, "titles", "queue.json"), [])
    out = set()
    for g in q:
        for t in [g.get("title", "")] + g.get("aliases", []):
            t = re.sub(r"[^a-z0-9' :&\-]", "", t.lower()).strip()
            if len(t) >= 4:
                out.add(t)
    return out


def zones(layout):
    rooms = {r["id"]: r for r in layout.get("rooms", [])}
    order = layout.get("route") or list(rooms)
    out = []
    for rid in order:
        r = rooms.get(rid)
        if not r:
            continue
        lab = re.sub(r"\([^)]*\)", "", r.get("label") or "").strip().lower()  # unlabelled rooms read as "area": skip
        if lab and lab not in out:
            out.append(lab)
    return out


def zone_rows(layout):
    """Each labelled route room in order: label, size (m), ground height (m) and what stands in it."""
    rooms = {r["id"]: r for r in layout.get("rooms", [])}
    fy = {f["id"]: f.get("y", 0) for f in layout.get("floors", [])}
    enemies = {z["room"]: z.get("enemies", []) for z in layout.get("zones", [])}
    rows, seen = [], set()
    for rid in layout.get("route") or list(rooms):
        r = rooms.get(rid)
        lab = re.sub(r"\([^)]*\)", "", (r or {}).get("label") or "").strip().lower()
        if not r or rid in seen or not lab:
            continue
        seen.add(rid)
        poly = level_layout.shape(r)
        xs, zs = [q[0] for q in poly] or [0], [q[1] for q in poly] or [0]
        things = {}
        for pt in layout.get("points", []):
            if pt.get("at") and level_layout.inside(pt["at"], poly) and pt["kind"] not in ("landmark",):
                things[pt["kind"]] = things.get(pt["kind"], 0) + pt.get("count", 1)
        for e in enemies.get(rid, []):
            k = "%s enemy" % e.get("kind", "melee")
            things[k] = things.get(k, 0) + e.get("count", 1)
        rows.append(dict(label=lab, w=round(max(xs) - min(xs)), d=round(max(zs) - min(zs)), y=fy.get(r.get("floor"), 0),
                         things=", ".join("%d %s" % (n, k[:-1] + "ies" if k.endswith("y") else k + "s") if n > 1 else k for k, n in things.items())))
    return rows


def extent(layout):
    pts = [q for r in layout.get("rooms", []) for q in level_layout.shape(r)]
    if not pts:
        return "the whole first area"
    w = max(q[0] for q in pts) - min(q[0] for q in pts)
    d = max(q[1] for q in pts) - min(q[1] for q in pts)
    return "the whole first area at its full size, about %d x %d m" % (w, d)


def zone_text(rows):
    return "; ".join("%d %s (about %d x %d m, ground at %g m%s)" % (i + 1, z["label"], z["w"], z["d"], z["y"],
                                                                    "; " + z["things"] if z["things"] else "")
                     for i, z in enumerate(rows))


def layout_for(key, arch=None):
    lay = _load(os.path.join(LIB, "layouts", "games", key + ".json"), None)
    if lay:
        return lay
    if not arch:
        amap = _load(os.path.join(LIB, "layouts", "archetypes.json"), {})
        arch = next((a for a, keys in amap.items() if key in keys), "linear_level")
    return _load(os.path.join(LIB, "layouts", "archetypes", arch + ".json"), {})


# ---------- prompts ----------

SHEET = ("(A) top left, the largest part: a %s view of the start area in PS1 style, chunky polygons, low-resolution "
         "pixelated textures, flat painted lighting, slight fog. (B) top right: a 3/4 overhead overview map of the whole "
         "first area with the main route drawn as a bold dashed line, a green start marker, a gold goal marker, numbered "
         "zone circles and a small legend box. (C) below them, a strip of small thumbnails, one per zone, each "
         "labelled with its number and plain zone name. (D) along the bottom, a level-flow strip: the zones as numbered "
         "steps in route order joined by arrows.")


def study_prompt(title, first, view):
    """A study sheet of the ORIGINAL game's first area: names the game on purpose (owner, 30 Nov 2026)."""
    return ("%s (PS1 style) - %s layout: the whole first area as large as it is in that game, every zone, not a "
            "cut-down sample. A wide level design reference sheet on a plain light paper background, in four parts. %s"
            % (title, first, SHEET % view))


def first_area(t):
    """The breakdown's own name for the first level or starting area, else 'starting area'."""
    m = re.search(r"in the order:? ([A-Z][\w'\-]*(?: [A-Z0-9][\w'\-]*)*)", section(t, 4))
    return "first level, %s," % m.group(1) if m else "starting area"


def level_prompt(place, kind, rows, ext, enemies, goal, view):
    rows = rows or [dict(label=z, w=20, d=20, y=0, things="") for z in ("start", "middle", "goal")]
    n = len(rows)
    thumbs = [z["label"] for z in rows]
    zline = zone_text(rows)
    flow = (" (D) along the bottom, a level-flow strip: the zones as numbered steps in route order joined by arrows."
            if n > 4 else "")
    return ("A wide level design reference sheet for an original late-1990s PlayStation 1 era low-poly 3D game, on a plain "
            "light paper background, in four parts. (A) top left, the largest part: a %s view of the start area in PS1 "
            "style, chunky polygons, low-resolution pixelated textures, flat painted lighting, slight fog, a plain original "
            "hero figure. (B) top right: a 3/4 overhead overview map of the whole first area with the main route drawn as "
            "a bold dashed line, a green start marker, a gold goal marker, numbered zone circles and a small legend box. "
            "(C) below them, a strip of %d small thumbnails, one per zone, each labelled with its number and plain zone "
            "name: %s.%s The place: %s. Kind of place: %s. Show %s, every zone, not a cut-down sample. Zones along the "
            "route: %s. Enemies: %s. Goal: %s. %s"
            % (view, n, ", ".join(thumbs), flow, place, kind, ext, zline, enemies, goal, ENDING))


def top_prompt(place, kind, rows, ext):
    return ("A straight-down top-down level plan, like an architect's plan, of the SAME place as the attached build "
            "sheet if one is attached: %s. Kind of place: %s. Draw %s on a square grid where one square is 2 m, with a "
            "scale bar; the zones numbered and labelled in plain words in route order with the main route as a bold "
            "dashed line, a green start marker and a gold goal marker; the ground height in metres written on each area; "
            "every building, crate cluster, pickup, hazard, enemy spot, vendor, checkpoint and gate drawn as a simple "
            "symbol, with a key box explaining the symbols. Flat clean colours on white, no perspective, no shading. "
            "Zones: %s. %s" % (place, kind, ext, zone_text(rows), ENDING))


def chars_prompt(hero, foes, bosses):
    lines = ["the hero: %s" % hero] + ["enemy %d: %s" % (i + 1, f) for i, f in enumerate(foes)] + \
        ["boss %d: %s" % (i + 1, b) for i, b in enumerate(bosses)]
    return ("A character turnaround sheet for an original late-1990s PlayStation 1 era low-poly 3D game: each character "
            "in a row of three views, front, side and back, standing in a neutral pose, chunky low-poly shapes with flat "
            "colours and small low-resolution textures, on a plain light background, each row labelled with its role in "
            "plain words (hero, enemy 1, boss 1). The characters: %s. %s" % ("; ".join(lines), ENDING))


def hud_prompt(place, elements, view):
    return ("A mock-up of the in-play screen of an original late-1990s PlayStation 1 era low-poly 3D game, one 16:9 "
            "frame: a %s game view of %s fills the screen (chunky polygons, low-resolution pixelated textures, flat "
            "painted lighting), with the player HUD laid over it in the corners and edges: %s. Each HUD piece is crisp "
            "chunky pixel-art interface in one shared colour theme with a short plain word label where it helps "
            "(HEALTH, AMMO, SCORE). %s" % (view, place, "; ".join(elements), ENDING))


def menu_prompt(place):
    return ("A sprite sheet of main menu icons for an original late-1990s console game set in %s, %s The icons, row by "
            "row, left to right, drawn to suit that setting: %s. %s" % (place, ICON_STYLE % (4, 3), MENU_ICONS, ENDING))


def hud_elements(text):
    low = text.lower()
    out = [el for kw, el in HUD_WORDS if re.search(kw, low)]
    return (out or ["a health bar", "a score counter"])[:7]


def title_info(key):
    f = level_layout.breakdown(key)
    t = open(f, encoding="utf-8").read()
    s1, s2, s3, s4, s5, s6 = (section(t, i) for i in range(1, 7))
    place = first_sentence(" ".join(bullets(s3, ("setting", "world", "tone"))[:2]) or s1, 260)
    kind = first_sentence(" ".join(bullets(s4, ("layout style", "style", "shape", "map"))), 260)
    reps = re.findall(r"\|[^|\n]*\|[^|\n]*\|[^|\n]*\|\s*\*\*[^*]+\*\*[^:|\n]*:\s*([^|\n]+)\|", s5)
    enemies = "; ".join(first_sentence(r, 80) for r in reps[:4]) or "a few original creatures"
    g = re.search(r"\*\*Goal\*\*:?\s*([^\n]+)", s6)
    goal = first_sentence(re.split(r"\bLose\b", g.group(1))[0], 160) if g else "reach the goal marker at the end of the route"
    ban = level_layout.banned_words({"key": key, "banned": []}) | title_ban()
    lay = layout_for(key)
    zs = [z for z in zones(lay) if not hits(z, ban)]
    rows = [z for z in zone_rows(lay) if not hits(z["label"], ban)]
    boss_at = s5.find("### Boss")
    foes_txt, boss_txt = (s5[:boss_at], s5[boss_at:]) if boss_at >= 0 else (s5, "")
    rep_rx = r"\|[^|\n]*\|[^|\n]*\|[^|\n]*\|\s*\*\*[^*]+\*\*[^:|\n]*:\s*([^|\n]+)\|"
    foes = [scrub(first_sentence(r.replace("(", "").replace(")", ""), 90), ban) for r in re.findall(rep_rx, foes_txt)[:10]]
    bosses = [scrub(first_sentence(r.replace("(", "").replace(")", ""), 90), ban) for r in re.findall(rep_rx, boss_txt)[:5]]
    hero_row = re.search(r"^\|[^|\n]*(hero|player|protagonist|cast|main character)[^|\n]*\|([^|\n]+)\|", section(t, 7),
                         re.I | re.M)
    hero = scrub(re.sub(r"(?i)^new cast:\s*", "", first_sentence(hero_row.group(2), 160)).split(";")[0], ban) \
        if hero_row else ""
    ui = " ".join(ln for ln in (s2 + section(t, 8)).splitlines() if re.search(r"hud|on screen|interface|\bui\b", ln, re.I))
    view = "first-person" if re.search(r"first-person|first person", s1, re.I) else "third-person"
    return dict(rows=rows, extent=extent(lay), foes=[f for f in foes if f], bosses=[b for b in bosses if b],
                hero=hero or "a plain original hero", first=first_area(t), place=place, kind=kind, enemies=enemies, goal=goal, zones=zs, hud=hud_elements(ui) if len(hud_elements(ui)) >= 3 else hud_elements(ui + " " + s2), view=view,
                ban=ban, title=next((g["title"] for g in _load(os.path.join(LIB, "titles", "queue.json"), [])
                                     if g.get("slug") == key), key.replace("_", " ")))


def finish(item, prompt, ban):
    """Scrub banned clauses from the record text; FAILED when a banned or private word is still there."""
    bad = hits(prompt, ban) + [w for w in PRIVATE if w in prompt.lower()]
    if bad:
        item.update(status="FAILED", reason="prompt holds banned or private words: " + ", ".join(bad), tries=0)
    item["prompt"] = prompt
    return item


def make_item(iid, stage, kind, key, prompt_fn, ban, needs):
    try:
        prompt = prompt_fn()
    except Exception as e:  # a breakdown we cannot read: say so, never send
        return {"id": iid, "stage": stage, "kind": kind, "key": key, "prompt": "", "status": "FAILED",
                "reason": "record unreadable: %s" % e, "tries": 0, "out": "", "needs": needs}
    item = {"id": iid, "stage": stage, "kind": kind, "key": key, "out": "%s_%s_ref.png" % (kind, key),
            "status": "TODO", "tries": 0, "needs": needs}
    return finish(item, prompt, ban)


# ---------- list order ----------

def base_order(bases):
    t = open(os.path.join(LIB, "titles", "BUILD_ORDER.md"), encoding="utf-8").read()
    count = {m.group(1): int(m.group(2)) for m in re.finditer(r"\(`(\w+)`\) \| (\d+)", t)}
    first = ["walking_sim", "block_sandbox"]
    return sorted(bases, key=lambda b: (b["id"] not in first, first.index(b["id"]) if b["id"] in first else 0,
                                        -count.get(b["id"], 0)))


def title_order():
    keys = sorted({os.path.basename(f)[:-3] for sub in ("games", "review")
                   for f in glob.glob(os.path.join(LIB, "titles", sub, "*.md"))})
    q = _load(os.path.join(LIB, "titles", "queue.json"), [])
    slug = {g["title"].lower(): g["slug"] for g in q}
    t = open(os.path.join(LIB, "titles", "BUILD_ORDER.md"), encoding="utf-8").read()
    step = {}
    for m in re.finditer(r"^\| (\d+) \| [^|]+ \| ([^|]+) \|", section(t, 2), re.M):
        for name in m.group(2).split(", "):
            s = slug.get(re.sub(r" and \d+ more$", "", name.strip()).lower())
            if s:
                step.setdefault(s, int(m.group(1)))
    need = {}
    for f in glob.glob(os.path.join(LIB, "titles", "tags", "part_*.json")):
        for k, v in _load(f, {}).items():
            need[k] = len(v.get("needs", []))

    def rank(k):
        if k in OWNER_TITLES:
            return (0, OWNER_TITLES.index(k), 0, k)
        return (1, step.get(k, 999), need.get(k, 99), k)
    return sorted(keys, key=rank)


def hud_sheets():
    """The 9 icon sheets of HUD_SHEETS.md: (id, grid cols, rows, icons, needed by)."""
    t = open(os.path.join(PRE, "HUD_SHEETS.md"), encoding="utf-8").read()
    out = []
    for m in re.finditer(r"^\| (\w+) \| [^|]* \| hud_\w+_ref\.png \| (\d+) x (\d+) \| ([^|]+) \| ([^|]+) \|", t, re.M):
        out.append((m.group(1), int(m.group(2)), int(m.group(3)), m.group(4).strip(), m.group(5).strip()))
    return out


def build_items():
    genres = _load(os.path.join(LIB, "genres.json"), {})
    ban0 = title_ban()  # the fixed template is ours; record text is scrubbed with the full banned_words set
    items, skipped = [], []
    places = []
    for b in base_order(genres.get("bases", [])):
        if b["id"] not in PLACE:
            skipped.append(b["id"])
            continue
        arch, place = PLACE[b["id"]]
        lay = _load(os.path.join(LIB, "layouts", "archetypes", arch + ".json"), {})
        kind = arch.replace("_", " ")
        ex = ", ".join(b.get("examples", [])[:4])
        needs = "genre base %s%s" % (b["name"], "; games like " + ex if ex else "")
        text = " ".join([b.get("includes", ""), " ".join(b.get("has", []))])
        places.append((b["id"], place, text, needs))
        items.append(make_item("level_" + b["id"], 1, "level", b["id"], lambda p=place, k=kind, l=lay: level_prompt(
            p, k, zone_rows(l), extent(l), "a few original creatures that fit the place",
            "reach the goal marker at the end of the route",
            "first-person" if b["id"] in ("walking_sim", "block_sandbox", "stalker_threat_ai") else "third-person"),
            ban0, needs))
    titles = []
    for k in title_order():
        try:
            info = title_info(k)
        except Exception as e:
            info = {"err": e}
        needs = "title %s%s" % (k, " (the owner's prompt)" if k in OWNER_TITLES else "")
        titles.append((k, info, needs))
        if "err" in info:
            items.append(make_item("level_" + k, 2, "level", k, lambda e=info["err"]: (_ for _ in ()).throw(e), set(), needs))
            continue
        st = make_item("study_" + k, 2, "study", k, lambda i=info: study_prompt(i["title"], i["first"], i["view"]),
                       set(), needs + "; study only, never shipped")
        st["out"] = "study/%s_study.png" % k
        items.append(st)
        items.append(make_item("level_" + k, 2, "level", k, lambda i=info: level_prompt(
            scrub(i["place"], i["ban"]) or "an original game world", scrub(i["kind"], i["ban"]) or "a first area",
            i["rows"], i["extent"], scrub(i["enemies"], i["ban"]) or "a few original creatures",
            scrub(i["goal"], i["ban"]) or "reach the goal", i["view"]), ban0, needs))
        tp = make_item("top_" + k, 2, "top", k, lambda i=info: top_prompt(
            scrub(i["place"], i["ban"]) or "an original game world", scrub(i["kind"], i["ban"]) or "a first area",
            i["rows"] or [dict(label=z, w=20, d=20, y=0, things="") for z in ("start", "middle", "goal")], i["extent"]),
            ban0, needs)
        tp["out"], tp["image"] = "level_%s_top.png" % k, "level_%s_ref.png" % k
        items.append(tp)
        items.append(make_item("chars_" + k, 2, "chars", k, lambda i=info: chars_prompt(
            i["hero"], i["foes"] or ["a small original creature"], i["bosses"]), ban0, needs))
    sheets = hud_sheets()
    for sid, c, r, icons, needs in sheets:
        if sid == "menu":
            continue
        items.append(make_item("hud_" + sid, 3, "hud", sid, lambda c=c, r=r, i=icons: "A sprite sheet of game interface "
                               "icons %s The icons, row by row, left to right: %s. %s" % (ICON_STYLE % (c, r), i, ENDING),
                               ban0, needs))
    for bid, place, text, needs in places:
        items.append(make_item("hudplay_" + bid, 3, "hudplay", bid, lambda p=place, t=text: hud_prompt(
            p, hud_elements(t), "third-person"), ban0, needs))
    for k, info, needs in titles:
        if "err" not in info:
            items.append(make_item("hudplay_" + k, 3, "hudplay", k, lambda i=info: hud_prompt(
                scrub(i["place"], i["ban"]) or "an original game world", i["hud"], i["view"]), ban0, needs))
    for sid, c, r, icons, needs in sheets:
        if sid == "menu":
            items.append(make_item("hud_menu", 4, "hud", "menu", lambda c=c, r=r, i=icons: "A sprite sheet of game "
                                   "interface icons %s The icons, row by row, left to right: %s. %s"
                                   % (ICON_STYLE % (c, r), i, ENDING), ban0, needs))
    for bid, place, text, needs in places:
        items.append(make_item("menu_" + bid, 4, "menu", bid, lambda p=place: menu_prompt(p), ban0, needs))
    for k, info, needs in titles:
        if "err" not in info:
            items.append(make_item("menu_" + k, 4, "menu", k, lambda i=info: menu_prompt(
                scrub(i["place"], i["ban"]) or "an original game world"), ban0, needs))
    return items, skipped


def sane_image(path):
    try:
        from PIL import Image
        with Image.open(path) as im:
            im.verify()
        with Image.open(path) as im:
            w, h = im.size
        return w >= 256 and h >= 256 and os.path.getsize(path) > 8000
    except Exception:
        return False


def build():
    items, skipped = build_items()
    with list_lock():  # a live runner may write the list meanwhile; it re-reads it before each item
        merge_write(items, skipped)
    print("%d items; skipped bases (not a place): %s" % (len(items), ", ".join(skipped)))
    status()


def merge_write(items, skipped):
    old = {i["id"]: i for i in _load(QUEUE, {}).get("items", [])}
    for it in items:
        o = old.get(it["id"])
        if o and o["status"] != "TODO" and not (o["status"] == "FAILED" and o.get("tries", 0) == 0):
            for f in ("status", "since", "reason", "tries", "done", "by"):  # keep runner state; prompt-check fails are redone
                if f in o:
                    it[f] = o[f]
        elif it["status"] == "TODO" and it["out"] and sane_image(os.path.join(REFS, it["out"])):
            it.update(status="DONE", done=now(), reason="file was already on disk")
    seen = set()
    for it in items:
        assert it["out"] not in seen or not it["out"], "two items write " + it["out"]
        seen.add(it["out"])
    write_json(QUEUE, {"_about": __doc__.strip().splitlines()[0], "skipped_bases": skipped, "items": items})
    write_table(items, skipped)


def write_table(items, skipped):
    rows = ["# Picture queue", "", "Made by `python tools/picture_queue.py build`; the runner (`run`) updates the json. "
            "Do not edit by hand while a runner holds `picture_queue.lock`.", "",
            "Genre bases with no level sheet (not a place): " + ", ".join(skipped), "",
            "Feel notes (`study/<key>_feel.md`, written by people from `study/FEEL_TEMPLATE.md`): yes / no per title.", "",
            "| # | id | stage | status | file | feel notes | needed by |", "|---|---|---|---|---|---|---|"]
    for n, it in enumerate(items, 1):
        st = it["status"] + (" " + it["since"] if it["status"] == "IN PROGRESS" else "") + \
            (" (%s, tries %d)" % (it.get("reason", ""), it.get("tries", 0)) if it["status"] == "FAILED" else "")
        feel = ("yes" if os.path.exists(os.path.join(REFS, "study", it["key"] + "_feel.md")) else "no") \
            if it["id"].startswith("study_") else "-"
        rows.append("| %d | %s | %d | %s | %s | %s | %s |" % (n, it["id"], it["stage"], st, it["out"], feel, it["needs"]))
    tmp = TABLE + ".tmp"
    open(tmp, "w", encoding="utf-8").write("\n".join(rows) + "\n")
    os.replace(tmp, TABLE)


def status():
    items = _load(QUEUE, {}).get("items", [])
    for s in (1, 2, 3, 4):
        st = [i["status"] for i in items if i["stage"] == s]
        print("stage %d: %d items, %s" % (s, len(st), ", ".join("%s %d" % (k, st.count(k))
                                                                  for k in ("TODO", "IN PROGRESS", "DONE", "FAILED"))))


def pick(items, only=None):
    if only:
        return next((i for i in items if i["id"] == only), None)
    for i in items:
        if i["status"] == "IN PROGRESS" and not runner_alive():
            return i  # left by a dead runner
    return next((i for i in items if i["status"] == "TODO"), None)


def next_cmd():
    it = pick(_load(QUEUE, {}).get("items", []))
    print(json.dumps(it, indent=1) if it else "nothing left")


# ---------- lock ----------

def pid_alive(pid):
    if pid == os.getpid():
        return True
    if os.name != "nt":
        try:
            os.kill(pid, 0)
            return True
        except OSError:
            return False
    k = ctypes.windll.kernel32  # os.kill(pid, 0) would terminate the process on Windows
    h = k.OpenProcess(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
    if not h:
        return False
    code = ctypes.c_ulong()
    k.GetExitCodeProcess(h, ctypes.byref(code))
    k.CloseHandle(h)
    return code.value == 259  # STILL_ACTIVE


def runner_alive():
    try:
        pid = int(open(LOCK).read().split()[0])
    except (OSError, ValueError, IndexError):
        return False
    return pid != os.getpid() and pid_alive(pid)


def take_lock():
    # shortcut: a reused pid of an unrelated live process blocks the runner; delete the lock by hand then
    if os.path.exists(LOCK) and runner_alive():
        return False
    tmp = LOCK + ".%d" % os.getpid()
    open(tmp, "w").write("%d %s\n" % (os.getpid(), now()))
    os.replace(tmp, LOCK)
    return int(open(LOCK).read().split()[0]) == os.getpid()


def drop_lock():
    try:
        if int(open(LOCK).read().split()[0]) == os.getpid():
            os.remove(LOCK)
    except (OSError, ValueError, IndexError):
        pass


# ---------- the loop ----------

class list_lock:
    """A short lock around every read-change-write of the list, shared by build and the runner."""
    def __enter__(self):
        f = QUEUE + ".wlock"
        for _ in range(600):
            try:
                os.close(os.open(f, os.O_CREAT | os.O_EXCL | os.O_WRONLY))
                return self
            except FileExistsError:
                try:
                    if time.time() - os.path.getmtime(f) > 120:  # left by a killed process; a write takes < 1 s
                        os.remove(f)
                        continue
                except OSError:
                    pass
                time.sleep(0.1)
        raise RuntimeError("picture queue list lock held for over a minute: " + f)

    def __exit__(self, *a):
        try:
            os.remove(QUEUE + ".wlock")
        except OSError:
            pass


def until_reset(text, clock=None):
    """Seconds until Worker's 'try again at H:MM AM/PM' (+1 min), 0 when the text gives no time."""
    m = re.search(r"try again at (\d{1,2}):(\d\d) ?([AP]M)", text or "", re.I)
    if not m:
        return 0
    t = time.localtime(clock or time.time())
    h = int(m.group(1)) % 12 + (12 if m.group(3).upper() == "PM" else 0)
    secs = (h * 3600 + int(m.group(2)) * 60) - (t.tm_hour * 3600 + t.tm_min * 60 + t.tm_sec)
    return (secs if secs > 0 else secs + 86400) + 60


def update(iid, **fields):
    """Re-read the list, change one item, write it back atomically (under the list lock, as build)."""
    with list_lock():
        return _update(iid, fields)


def _update(iid, fields):
    data = _load(QUEUE, {})
    for it in data.get("items", []):
        if it["id"] == iid:
            it.update(fields)
            for k in [k for k, v in fields.items() if v is None]:
                it.pop(k, None)
    write_json(QUEUE, data)
    write_table(data["items"], data.get("skipped_bases", []))
    return data


def log(line):
    with open(LOG, "a", encoding="utf-8") as fh:
        fh.write("%s %s\n" % (now(), line))
    print(line, flush=True)


def picture_prompt(item):
    prompt = item["prompt"]
    if item.get("stage") == 2 and item.get("kind") in ("level", "top"):
        key = item["key"]
        try:
            plan = title_playtime.load(LIB)["titles"][key]
            section_id = item.get("section_id") or plan.get("first_map_section", "1")
            timing = title_playtime.section_target(plan, section_id)
        except KeyError as exc:
            raise ValueError(f"Missing play-time plan for {key}") from exc
        try:
            goals = title_achievements(key, LIB)["achievements"]
        except KeyError as exc:
            raise ValueError(f"Missing achievement plan for {key}") from exc
        ban = title_ban()
        sites = list(dict.fromkeys(
            site["site"] for goal in goals for site in goal["locations"]
            if site["section"] == section_id and not hits(site["site"], ban)
        ))
        if sites:
            timing += " Leave space for these playable achievement locations: " + ", ".join(sites[:5]) + "."
        try:
            roster = title_roster(key, LIB)
        except KeyError as exc:
            raise ValueError(f"Missing actor roster for {key}") from exc
        spaces = [space for space in section_roles(roster, section_id) if not hits(space, ban)]
        if spaces:
            timing += " Reserve usable space for " + ", ".join(spaces) + "."
        prompt = timing + " " + prompt
    return prompt


def request(item):
    return picture_prompt(item)


def flux(item, req, out):
    log_path = os.path.join(REFS, item["out"].replace(".png", "_log.txt"))
    os.makedirs(os.path.dirname(log_path), exist_ok=True)
    with open(log_path, "w", encoding="utf-8") as log:
        try:
            reference = os.path.join(REFS, item["image"]) if item.get("image") else None
            generate(req, out, reference, log=log)
        except Exception as error:
            print(error, file=log)
    return open(log_path, encoding="utf-8").read()


LIMIT = re.compile(r"rate.?limit|usage limit|\b429\b|out of images|limit reached|quota|too many requests|try again (later|in)",
                   re.I)


def classify(text, out, last_hash):
    """None when the picture is good, else (kind, reason); kind 'limit' backs off without using a try."""
    path = os.path.join(REFS, out)
    if os.path.exists(path) and sane_image(path):
        h = hashlib.sha1(open(path, "rb").read()).hexdigest()
        if h == last_hash:
            return ("bad", "same picture as the previous one")
        return None
    if LIMIT.search(text or ""):
        return ("limit", "rate limit / out of images: " + LIMIT.search(text).group(0))
    if "NO_IMAGE_TOOL" in (text or "").split("The image:")[-1]:
        return ("limit", "codex says it has no image tool")
    if os.path.exists(path):
        return ("bad", "file is not a sane image")
    return ("bad", "no file written" + (" (timeout)" if "TIMEOUT" in (text or "") else ""))


def run(only=None, gen=flux, sleep=time.sleep, max_tries=3):
    if not take_lock():
        print("another runner is alive (%s); not starting" % open(LOCK).read().strip())
        return 2
    if os.name == "nt":
        k = ctypes.windll.kernel32
        k.SetPriorityClass(k.GetCurrentProcess(), BELOW_NORMAL)
    wait, last_hash = 0, None
    try:
        while True:
            data = _load(QUEUE, {})
            item = pick(data.get("items", []), only)
            if not item or (only and item["status"] == "DONE"):
                log("RUNNER END: nothing left to make" if not only else "RUNNER END: %s done" % only)
                return 0
            try:
                req = request(item)
            except ValueError as exc:
                update(item["id"], status="FAILED", reason=str(exc), since=None)
                log("FAILED %s: %s" % (item["id"], exc))
                if only:
                    return 1
                continue
            t0 = time.time()
            update(item["id"], status="IN PROGRESS", since=now())
            path = os.path.join(REFS, item["out"])
            if os.path.exists(path):
                os.remove(path)  # a rejected earlier try; the build step marks good files DONE before this
            text = gen(item, req, path)
            bad = classify(text, item["out"], last_hash)
            secs = int(time.time() - t0)
            if not bad:
                last_hash = hashlib.sha1(open(path, "rb").read()).hexdigest()
                wait = 0
                update(item["id"], status="DONE", done=now(), since=None, reason=None, by="flux")
                log("DONE %s in %ds -> %s" % (item["id"], secs, item["out"]))
                if only:
                    log("RUNNER END: %s done" % only)
                    return 0
                continue
            kind, reason = bad
            if kind == "limit":
                wait = min(3600, max(300, wait * 2))
                wait = max(wait, until_reset(text))  # "try again at 3:21 PM": no point asking before then
                update(item["id"], status="TODO", since=None, reason=reason)
                log("WAIT %s: %s; sleeping %d s" % (item["id"], reason, wait))
                sleep(wait)
                continue
            tries = item.get("tries", 0) + 1
            if tries >= max_tries:
                update(item["id"], status="FAILED", tries=tries, reason=reason, since=None)
                log("FAILED %s after %d tries: %s" % (item["id"], tries, reason))
                if only:
                    return 1
            else:
                update(item["id"], status="TODO", tries=tries, reason=reason, since=None)
                log("RETRY %s (try %d): %s; sleeping 60 s" % (item["id"], tries, reason))
                sleep(60)
    finally:
        drop_lock()


def made(iid, src, by):
    """Mark an item DONE from a picture made elsewhere (ChatGPT while Worker is at its limit)."""
    it = next((i for i in _load(QUEUE, {}).get("items", []) if i["id"] == iid), None)
    if not it:
        print("no item " + iid)
        return 1
    if not sane_image(src):
        print("not a sane image (needs at least 256 x 256 px and 8 KB): " + src)
        return 1
    out = os.path.join(REFS, it["out"])
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if os.path.abspath(src) != os.path.abspath(out):
        from PIL import Image
        with Image.open(src) as im:  # any format in, png out (the output path says .png)
            im.save(out)
    update(iid, status="DONE", done=now(), since=None, reason=None, by=by)
    log("DONE %s made by %s -> %s" % (iid, by, it["out"]))
    return 0


def main(argv):
    cmd = argv[1] if len(argv) > 1 else "status"
    if cmd == "build":
        return build()
    if cmd == "next":
        return next_cmd()
    if cmd == "status":
        return status()
    if cmd == "prompt":
        it = next((i for i in _load(QUEUE, {}).get("items", []) if i["id"] == argv[2]), None)
        try:
            print(picture_prompt(it) if it else "no item " + argv[2])
        except ValueError as exc:
            print(exc, file=sys.stderr)
            return 1
        return 0 if it else 1
    if cmd == "made":
        return made(argv[2], argv[3], argv[argv.index("--by") + 1] if "--by" in argv else "chatgpt")
    if cmd == "run":
        only = argv[argv.index("--only") + 1] if "--only" in argv else None
        return run(only)
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv) or 0)
