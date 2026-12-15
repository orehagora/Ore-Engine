"""Build plans: the global order of shared work and one plan page per game, from the breakdowns.

    python tools/build_plan.py make <stem>   writes library/build_plans/games/<stem>.md
    python tools/build_plan.py all           every game, plus library/build_plans/ORDER.md and SUMMARY.md
    python tools/build_plan.py check         one line per problem in the written files, exit 1 if any

Reads only (never writes) the breakdowns (library/titles/games, review), library/titles.json, the base tags
(library/titles/tags/part_*.json), library/titles/mechanics_needed.json, library/mechanics.json, library/genres.json,
library/prompts.json, library/layouts/, library/refs/, library/pregen/PICTURE_QUEUE.md, assets/ and the sim check
sources in engine/game/*_checks.cpp. Hand corrections per game live in library/build_plans/hand.json (kept by
hand, read here). Every hour figure is a guess and is written as one. Stdlib only.
"""
import glob
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from make_titles import tokens, section, KIND_OF  # noqa: E402  (the same word rules the stage-one planner uses)

LIB = os.path.join(ROOT, "library")
OUT = os.path.join(LIB, "build_plans")
OWNER = ["slay_the_spire", "valorant", "minecraft", "ratchet_and_clank", "doom"]  # owner's prompts, his order
rd = lambda p: open(p, encoding="utf-8").read()
jl = lambda p: json.load(open(p, encoding="utf-8"))

# ---------- world kinds and code modes ----------
KIND_OF_ARCH = {
    "fixed chain": "linear_level side_scroll_stage room_chain hub_and_spokes interconnected_gated one_building course maze dungeon_floors",
    "tactical arena": "closed_arena team_objective_map battle_royale lanes_map sports_field race_loop strategy_map mission_field",
    "card or screen": "single_screen node_map build_plot",
    "large map": "open_world city_grid islands star_systems overworld_dungeons",
    "infinite": "lane_runner",
}
ARCH_KIND = {a: k for k, v in KIND_OF_ARCH.items() for a in v.split()}
UNIT_OF_KIND = {"fixed chain": "level", "tactical arena": "map", "card or screen": "round or act", "large map": "region", "infinite": "generator rule",
                "generated levels": "generated level (a rule per depth band)"}
# a check file "turns on" a mode when it names that mode's record key (all checks run on the walking-sim template record)
MODE_KEYS = {"fixed level": ["level_file", "traverse", "sections"], "side view": ["side"], "top-down": ["top_down"],
             "forced scroll": ["scroll"], "tactical": ["tactical", "match"], "screen": ["deckrun", "cards", "battle", "grid_board"],
             "block sandbox": ["sandbox"], "walking sim world": []}
# the base's own file and record key (file from each base file's first lines; key from its record switch, checked by grep)
BASE_KEY = {"ui_hud_and_screen_mode": "ui", "cursor_world_picking": "cursor", "dialogue_and_choices": "talk", "triggers_cutscenes_qte": "triggers",
            "checkpoints_and_saves": "saves", "world_clock_calendar_weather": "clock", "inventory_money_shop": "pack",
            "placed_levels_keys_switches": "level_kit", "side_view_mode": "side", "top_down_mode": "top_down", "third_person_camera_and_aim": "orbit",
            "fixed_and_bank_cameras": "cams", "walking_sim_combat_core": "combat", "creature_navigation": "nav", "platformer_movement": "platformer",
            "movement_stances_stamina": "stances", "swimming_deep_water": "swim", "status_effects": "effects", "data_effect_interpreter": "abilities",
            "rpg_character_build": "character", "boss_phases": "bosses", "wave_spawner_director": "waves", "squad_companions_and_revive": "squad",
            "local_multiplayer_split_screen": "seats", "maps_radar_fog": "map", "quest_mission_engine": "quest", "roguelike_run": "run",
            "loot_rarity_generator": "loot", "third_person_melee_combat": "melee", "guns_hitscan_projectile": "guns", "stealth_detection": "stealth",
            "shooter_bot_brain": "bots", "cover_shooting": "cover", "match_shell_teams_rounds": "match", "versus_fighting_core": "versus",
            "vehicle_mover": "vehicles", "race_manager_ai": "race", "road_network_traffic": "roads", "flight_mover": "flight",
            "forced_scroll_stage": "scroll", "rigid_body_and_ball_physics": "physics", "aim_power_shot": "shot", "ball_sport_team_ai": "sport",
            "board_trick_sports": "board", "turn_based_battle_loop": "battle", "card_deck_engine": "cards", "creature_collection_party": "party",
            "grid_tactics": "tactics", "grid_board_puzzle": "grid_board", "strategy_base": "rts", "grid_build_mode": "build", "npc_life_sim": "life",
            "management_economy": "economy", "factory_logistics": "factory", "snap_piece_building": "snap", "tower_defence": "towers",
            "rhythm_chart_engine": "rhythm", "adventure_interaction": "adventure", "stalker_threat_ai": "stalker", "fishing_minigame": "fishing"}
# the audit's doubles (docs/PLAN_FAST_GAMES.md, audit gap 2): mechanic id -> (copies, the one that should win, why)
DOUBLES = {
    "double-jump": ("`platformer.cpp` (record `platformer`, `jumps`) and `traverse.cpp` (record `traverse`, `jumps`)", "platformer.cpp",
                    "it is the platformer_movement base and its auto-player already plans double and triple jumps; traverse keeps only its path links"),
    "checkpoints": ("`progress.cpp` (base checkpoints_and_saves, items with `checkpoint`) and `traverse.cpp` (`checkpoints` list, `checkpoint_r`)", "progress.cpp",
                    "it is the base, saves what a checkpoint restores and has the achievement; traverse should call it on a fall"),
    "breakable-blocks": ("`pieces.cpp` (level items `breakable`, a physics body) and `tactical.cpp` (its own breakable doors); the block sandbox breaks blocks itself", "pieces.cpp + physics.cpp",
                         "level pieces are what level records hold; tactical doors become pieces with `breakable`"),
    "keys-and-doors": ("`pieces.cpp` (doors with keys, the auto-player's map remade) and `tactical.cpp` (map doors) plus `sandbox.cpp toggle_door`", "pieces.cpp",
                       "it is the placed_levels_keys_switches base and already tells creature_navigation when a door moves"),
    "swinging": ("`traverse.cpp` (rope swing, `swing`) and `tactical.cpp` (climb ropes) and `physics.cpp` ropes", "traverse.cpp for swings, one rope piece for climbs",
                 "traverse has the auto-player link; a climb rope should be a level piece both modes read"),
    "melee-attack": ("`melee.cpp` (third_person_melee_combat, walking sim) and the block sandbox's `attack` in `survival.cpp` / `creatures.cpp`", "melee.cpp",
                     "it has the swing arcs, guard and the bot; the sandbox should call it through combat.cpp's shared layer"),
}
# kits per kind of place: words that name it (sections 3-4), asset name patterns, judged state (docs/KNOWN_ISSUES.md, 29 Nov 2026)
PLACES = {
    "rock and cliffs": (r"cliffs?|canyons?|mountains?|ridges?|crags?|boulders?|quarr(y|ies)|rocky", r"cliff|rock|boulder", "partial: terrain sheet 76, not passed"),
    "village or town": (r"villages?|towns?|hamlets?|farms?|cottages?|settlements?", r"house|cottage|tavern|market|well|barn|windmill|mud_house|log_cabin|shop_front", "kit: buildings 81 passed"),
    "fort or castle": (r"castles?|forts?|fortress(es)?|ramparts?|citadels?|palaces?", r"castle|keep|b_tower|gate_tower|stone_wall|iron_gate", "kit: buildings 81 passed"),
    "interiors": (r"interiors?|indoors?|mansions?|hotels?|schools?|offices?|apartments?|kitchens?|bedrooms?|homes?|inside (a|the) (house|building|home)", r"^fu_|kit_wall|bed|desk|sofa|bookshelf", "kit: furniture 84, level kit 80 passed"),
    "city street": (r"city|cities|streets?|downtown|alleys?|urban", r"apartment|skyscraper|street|traffic|bus_|phone_booth|hydrant", "partial: buildings for a city not made; street props not judged"),
    "sci-fi base": (r"(research|military|moon|space) bases?|stations?|labs?|laborator(y|ies)|facilit(y|ies)|spaceships?|hangars?|reactors?|sci-?fi", r"metal|scifi|airlock|reactor|hangar|antenna|cryo|holo", "kit: level kit metal 80 passed"),
    "forest": (r"forests?|woods|jungles?|groves?|trees", r"tree|pine|bush|stump|log", "partial: terrain sheet 76, not passed"),
    "snow and ice": (r"snow\w*|icy|ice (cave|field|level|world)s?|frozen|tundra|arctic|glaciers?", r"snow|^ice|igloo|frozen", "kit: level kit snow 80 passed"),
    "cave": (r"caves?|caverns?|mineshafts?|tunnels?|underground", r"cave|crystal|corridor_stone|mine_cart", "partial: a cave mouth only, no cave inside"),
    "dungeon or crypt": (r"dungeons?|crypts?|catacombs?|tombs?|prisons?|sewers?", r"dungeon|torch_wall|prison|stone", "kit: level kit stone 80 passed"),
    "shore and water": (r"beach(es)?|shores?|coasts?|sea|oceans?|harbou?rs?|islands?|docks?|lakes?|rivers?", r"dock|boat|lighthouse|palm|beach|lily|anchor", "partial: dock and boat; no shore kit, water drawn flat"),
    "sports ground or track": (r"stadiums?|pitch(es)?|(tennis|basketball) courts?|race ?tracks?|circuits?|race ?courses?|(boxing|wrestling) rings?|sports? (ground|field)s?", r"grandstand|bleachers|scoreboard|goal_|track|kerb|start_gantry", "partial: stands and track pieces, not judged as a kit"),
    "desert": (r"deserts?|dunes?|oasis|pyramids?|sands?", r"dune|sandstone|pyramid|cactus", "partial: four pieces, not judged"),
    "space": (r"outer space|planets?|asteroids?|orbit|star systems?|galax(y|ies)", r"planet|asteroid|station_ring|satellite", "partial: three pieces, not judged"),
    "lava and hell": (r"hell|lava|volcan\w*|magma", r"firepot", "none"),
    "abstract arena: no kit": (r"(?!x)x", r"(?!x)x", "kit: none needed (an abstract grid, void or open sky)"),
}
ABSTRACT = "abstract arena: no kit"
ABSTRACT_RX = re.compile(r"\babstract\b|\bvoid\b|\bopen sky\b|\bgrid (arena|maze|board)s?\b|\bblack arena\b|\btile rooms?\b", re.I)
NEG_RX = re.compile(r"\b(?:no|not|without|never|nor)\s+(?:a |an |the |any |kind of )?[\w-]+(?:\s(?:or|and)\s(?!no\b|not\b)[\w-]+)?", re.I)  # "no towns" names no town
SPORT_RX = re.compile(r"tennis|basketball|boxing|wrestl|football|soccer|\brac(e|es|ing)\b|golf|stadium|\bsports?\b|athlet|hockey|volleyball|cricket|baseball", re.I)
SPORT_PLACE = r"courts?|rings?(?! road)|tracks?|pitch(es)?|(?:sports?|playing|football|soccer|baseball) fields?"  # only with sport words near
TIME_RX = re.compile(r"\d+(?:\.\d+)?\s*(?:(?:-|–|to)\s*\d+(?:\.\d+)?\s*)?(?:[a-z]+\s+)?(?:seconds?|secs?\b|minutes?|mins?\b|hours?|hrs?\b)|\d\s*s\b", re.I)
GENERATED_RX = re.compile(r"levels are (?:randomly |procedurally )?generated|procedural(?:ly)?[ -](?:generated )?(?:floors?|levels?|dungeons?)|"
                          r"(?:randomly |procedurally )generated (?:floors?|levels?|dungeons?)|generated (?:dungeon |random )?(?:floors|levels?|dungeons)", re.I)
NUMBER_WORDS = {"one": 1, "two": 2, "three": 3, "four": 4, "five": 5, "six": 6, "seven": 7, "eight": 8, "nine": 9, "ten": 10, "twelve": 12}
UNITS = "levels|stages|missions|maps|areas|chapters|worlds|zones|acts|floors|courses|tracks|cases|days|rooms|regions|islands|dungeons|episodes|arenas|cities|puzzles|nights|rounds|planets|stops"
INFINITE = re.compile(r"\binfinite\b|\bendless (world|terrain|map|land)|procedural(ly)?[ -](generated )?(world|planets?|terrain|galaxy|land)|"
                      r"(world|terrain|galaxy) is (randomly |procedurally )?generated|generated (world|planets?|terrain|galaxy)", re.I)
PLAY_UNIT = "level stage mission chapter planet stop world map course track episode act area zone island region dungeon citie case night day puzzle arena room floor round".split()
PLAY_UNIT_CARD = "act round puzzle level stage day night case world chapter floor".split()
# achievement kind (titles.json "kinds") from an achievement's words; first match wins
ACH_WORDS = [("wins", r"^win\b"), ("boss_down", r"\bboss"), ("mined", r"\btree\b|\bwood\b|\blogs?\b"), ("laps", r"\blaps?\b"), ("bought", r"\bbuy|\bbought|\bshop"), ("crafted", r"\bcraft"),
             ("mined", r"\bmine\b|\bmining|\bdig"), ("tamed", r"\btame|\btaming"), ("caught", r"\bfish|\bcatch|\bcaught"),
             ("talked", r"\btalk|\bspeak|\bdialogue"), ("cards", r"\bcards?\b|\bdeck"), ("eaten", r"\beat\b|\bfood"), ("slept", r"\bsleep"),
             ("placed", r"\bbuild|\bplace"), ("level_up", r"\blevel up|\breach level|\bskill"), ("killed", r"\bkill|\bdefeat|\bdown(ed)?\b|\bslay|\bdestroy"),
             ("collected", r"\bcollect|\bfind|\bpick up|\bgather|\bsecret"), ("level_clear", r"\bfinish|\bclear|\bcomplete|\bexit"),
             ("money", r"\bgold\b|\bcredits?\b|\bmoney|\bcoins?\b|\bearn"), ("discoveries", r"\bdiscover|\bexplore|\bvisit"), ("wins", r"\bwin\b|\bwins\b|\bwon\b|\bbeat\b")]
UNIT1 = re.compile(r"\bfirst\b|\bone (map|level|stage|match|round|run|area|act|planet|fight|battle|race|night|day)\b|\ba (boss|round|match|race|fight|battle)\b|\bwin a\b|\bbeat a\b|\bopen\b|\bpick up\b|\bbuy\b|\bcraft|\bkill (a|an|\d)|\bin (a|one) (level|map|stage|mission|planet|place)\b|\ba number of\b|\bsmash", re.I)
LATER = re.compile(r"\bevery\b|\ball (the |of the )?(levels|maps|stages|worlds|episodes|missions|chapters|secrets|achievements|cards|characters|tracks|courses|bosses|planets|areas)\b|"
                   r"\bwhole\b|\beach (difficulty|level|map|class|character)|\b100\b|\bwithout\b|\bunder .*time|\bhardest|\bnever\b|\bseven\b|\bN\b|difficulty level|\bdaily\b|\bentire\b|\bfull game|\bgame on\b", re.I)
# name parts too common to name a mechanic alone ("attack" in "enemies that chase and attack")
GENERIC = {"object", "switch", "counter", "attack", "spawn", "power", "move", "snow", "fog", "level", "light", "point", "round", "save", "load",
           "human", "lid", "lev", "key", "throw", "get in", "use thing door", "a quest log", "weather rain"}
stem = lambda w: re.sub(r"(ers|ing|es|s)$", "", w) if len(w) > 3 else w
stems = lambda t: " ".join(stem(w) for w in tokens(t).split())

# shared work items: key -> (title, lane, hours guess); base and kit items are made below
FIXED_ITEMS = {
    "engine:trial": ("One engine job, one build: runtime data root, straight-down picture, game answers as record patches with `expect`, human-pace switch (PLAN_FAST_GAMES audit, TRIALS_PLAN order 2)", "engine", 8),
    "merge:doubles": ("Merge the six doubles into one copy each (double jump, checkpoints, breakables, doors, ropes, melee)", "engine", 12),
    "cap:seam": ("Large-map start: a hand-placed set-piece inside generated ground with a clean seam, exits joined to roads (levels.md: not verified)", "engine", 8),
    "cap:spawn": ("Infinite world: spawn-rule search for a new random seed (flat ground, trees, the first structure within set distances)", "engine", 6),
}


class Lib:
    """Everything read once."""

    def __init__(self):
        self.titles = jl(os.path.join(LIB, "titles.json"))["titles"]
        self.files = {os.path.splitext(os.path.basename(f))[0]: f for f in sorted(glob.glob(os.path.join(LIB, "titles", "review", "*.md")))}
        self.files.update({os.path.splitext(os.path.basename(f))[0]: f for f in sorted(glob.glob(os.path.join(LIB, "titles", "games", "*.md")))})
        self.tags = {}
        for f in sorted(glob.glob(os.path.join(LIB, "titles", "tags", "part_*.json"))):
            self.tags.update(jl(f))
        self.needed = {}
        for m in jl(os.path.join(LIB, "titles", "mechanics_needed.json")):
            for s in m.get("slugs", []):
                self.needed.setdefault(s, []).append(m["id"])
        self.cat = {m["id"]: m for m in jl(os.path.join(LIB, "mechanics.json"))["mechanics"]}
        self.words = [(m["id"], {" %s " % w for w in map(tokens, [m["id"].replace("-", " "), m["name"]] + m.get("words", [])) if w}) for m in self.cat.values()]
        # stemmed phrases; an id with no match words also matches each part of its name ("keys and locked doors": keys, locked doors)
        self.stemmed = [(m["id"], {stems(w) for w in [m["id"].replace("-", " "), m["name"]] + m.get("words", []) + (
            [p for p in re.split(r"\s+(?:and|or)\s+|,\s*|/", m["name"]) if len(p.strip()) > 3 and stems(p) not in GENERIC] if not m.get("words") else []) if stems(w)})
                        for m in self.cat.values()]
        g = jl(os.path.join(LIB, "genres.json"))
        self.bases = {b["id"]: b for b in g["bases"] if "genre" not in b}
        self.records = jl(os.path.join(LIB, "prompts.json")).get("game", {})
        self.queue = {}
        for line in rd(os.path.join(LIB, "pregen", "PICTURE_QUEUE.md")).splitlines():
            c = [x.strip() for x in line.split("|")]
            if len(c) > 6 and c[1].isdigit():
                self.queue[c[2]] = c[4]
        self.models = set()
        for sub in ("enemies", "level", "props", "pickups", "actors", "effects"):
            d = os.path.join(ROOT, "assets", sub)
            if os.path.isdir(d):
                self.models |= {os.path.splitext(n)[0] for n in os.listdir(d)}
        self.checks = {os.path.basename(f): rd(f) for f in glob.glob(os.path.join(ROOT, "engine", "game", "*_checks.cpp"))}
        self.checks.update({n: rd(os.path.join(ROOT, "engine", "game", n)) for n in ("sim.cpp", "sim_box.cpp")})
        hp = os.path.join(OUT, "hand.json")
        self.hand = jl(hp) if os.path.exists(hp) else {}
        self._ck = {}

    def checked(self, key, mode):
        """A sim check turns this record key on in this mode (one check file names both); not proof by play."""
        if (key, mode) not in self._ck:
            q = '"%s"' % key
            if mode == "block sandbox":
                hit = any(q in t and (n in ("sandbox_checks.cpp", "sim_box.cpp") or re.search(r'SANDBOX|Block sandbox|"sandbox"|Sandbox ', t))
                          for n, t in self.checks.items())
            else:
                hit = any(q in t and (not MODE_KEYS[mode] or any('"%s"' % k in t for k in MODE_KEYS[mode])) for t in self.checks.values())
            self._ck[(key, mode)] = hit
        return self._ck[(key, mode)]

    def any_check(self, key):
        return any('"%s"' % key in t for t in self.checks.values())


def mech_keys(m):
    keys = {k for rec in (m.get("record") or {}).values() if isinstance(rec, dict) for k in rec}
    keys |= set(re.findall(r'record \\?"([a-z_]+)', m.get("where") or ""))
    return keys - {"ui", "achievements", "pack", "combat", "cursor", "items", "creatures", "level_kit"} or {m["id"].replace("-", "_")}


def match_mech(L, it):
    """Catalogue ids whose phrase appears in a section 2 name (raw or stemmed), or that a bracket word names by stem ("(melee)" -> melee attacks)."""
    s = " %s " % tokens(it)
    s += " ".join(re.sub(r"(ers|ing|s)$", "", w) for w in s.split()) + " "  # teleporters -> teleport
    ids = [i for i, ws in L.words if any(w in s for w in ws)]
    st = " %s " % stems(it)
    ids += [i for i, ws in L.stemmed if i not in ids and any(" %s " % w in st for w in ws)]
    for b in re.findall(r"\(([^)]+)\)", it):
        bs = stems(b).split()
        exact = [i for i, ws in L.stemmed if bs and " ".join(bs) in ws]  # "(shooting)" names the id `shooting`, not every phrase starting so
        ids += [i for i, ws in L.stemmed if i not in ids and (i in exact if exact else bs and any(w.split()[:len(bs)] == bs for w in ws))]
    return ids


def unit_table(text):
    """Section 4's "Units in play order" table: [{n, unit, size, minutes, adds}], [] when there is none."""
    m = re.search(r"^\|\s*#\s*\|\s*Unit[^\n]*\n\|[-| :]+\n((?:\|[^\n]*\n?)+)", section(text, 4), re.M)
    rows = []
    for line in (m.group(1).splitlines() if m else []):
        c = [x.strip() for x in line.strip().strip("|").split("|")]
        if len(c) >= 5:
            rows.append({"n": c[0], "unit": c[1], "size": c[2], "minutes": c[3], "adds": c[4]})
    return rows


def unit1_line(text):
    m = re.search(r"\*\*Unit 1 for our build\*\*:?\s*(.+)", section(text, 4))
    return m.group(1).strip() if m else ""


def must_complete(text):
    """Section 6's own "Unit 1 must-complete" list, [] when there is none."""
    m = re.search(r"\*\*Unit 1 must-complete\*\*[^\n]*\n((?:(?:[-*]|\d+\.)[ \t]+[^\n]+\n?)+)", section(text, 6))  # top-level items only
    out = []
    for x in (re.findall(r"^(?:[-*]|\d+\.)[ \t]+(.+)$", m.group(1), re.M) if m else []):
        if re.match(r"\**achievement", x, re.I):  # the achievement list starts right under it
            break
        out.append(" ".join(x.split()).rstrip(";."))
    return out


def share80(text):
    """Section 8's own share of rows at 80 or more (its **Counts** line), and whether the file says it was rescored."""
    m = re.search(r"^[-*\s]*\**Counts\**:?\**(.*)", section(text, 8), re.M)
    if not m:
        return "", False
    p = re.search(r"(?:at 80 or more|80\+)[^%]*?(\d+(?:\.\d+)?)\s*%", m.group(1), re.I) or re.search(r"(\d+(?:\.\d+)?)\s*%", m.group(1))
    return (p.group(1) + "%" if p else ""), bool(re.search(r"\brescor", text, re.I))


def unit_word(cell):
    """The unit word of a unit-table cell: "Map 1: ..." -> map; "The first location: ..." -> location."""
    c = re.sub(r"[*`]", "", cell).strip()
    m = re.match(r"(?:the |our )?(?:first |opening |starting )?([A-Za-z]+)\s*\d", c, re.I) or re.match(r"(?:the |our )?(?:first |opening |starting )([A-Za-z]+)\b", c, re.I)
    if m:
        return m.group(1).lower().rstrip("s") if m.group(1).lower() not in ("is", "was", "class") else m.group(1).lower()
    m = re.search(r"\b(%s)\b" % UNITS, c, re.I)
    return m.group(1).lower().rstrip("s") if m else ""


def items2(text):
    """Section 2's named mechanics (`**name**:` at the start of a numbered line or bullet)."""
    s2 = section(text, 2)
    bold = [m.group(1).strip() for m in re.finditer(r"^\s*(?:\d+\.|-|\*)\s*\*\*([^*]+?)\*\*", s2, re.M)]
    table = [m.group(1).strip(" *") for m in re.finditer(r"^\|\s*[A-Z]?\d+\s*\|\s*([^|]+?)\s*\|", s2, re.M)]  # | 1 | Name | how |
    coded = [m.group(1).strip(" *") for m in re.finditer(r"^\s*[-*]\s*[A-Z]{1,2}\d+\.?\s+\**([^:*]{2,60}?)\**:", s2, re.M)]  # - V1 Name: text
    return max((bold, table, coded), key=len)


def achievements(text):
    s6 = section(text, 6)
    at = re.search(r"achievement", s6, re.I)
    body = s6[at.start():] if at else s6
    clean = lambda t: re.sub(r"^\*\*([^*]+)\*\*:?\s*", r"\1: ", " ".join(t.split()).strip(" .;")).strip()
    parts = re.split(r"(?:(?<=\s)|^)(\d{1,2})\.\s+", body)
    numbered = [clean(parts[i + 1]) for i in range(1, len(parts) - 1, 2)]
    para = re.split(r"\n\s*\n", body.split(":", 1)[1])[0] if ":" in body.split("\n", 1)[0] + "\n" else ""  # "Achievements: a; b; c" (may wrap)
    semis = [clean(x) for x in re.split(r";" if ";" in para else r",\s+(?![^(]*\))", para)] if para else []
    if len(numbered) < 3:  # "1 Craft the first bench. 2 Survive ..." (numbers with no dot)
        p2 = re.split(r"(?:(?<=[\s.])|^)(\d{1,2})\s+(?=[A-Z])", body)
        numbered = [clean(p2[i + 1]) for i in range(1, len(p2) - 1, 2)]
    bullets = [clean(m.group(1)) for m in re.finditer(r"^\s*[-*]\s+(.+)$", body, re.M)][1 if re.match(r"\s*[-*]", body.split("\n", 1)[0]) else 0:]
    best = max((numbered, semis, bullets), key=len)
    return [x[:200] for x in best if x and len(x) > 3]


def goals(text):
    out = []
    s6 = section(text, 6)
    cut = re.search(r"^[\s\-*#]*\**\s*(achievement|unit 1 must)", s6, re.I | re.M)  # the achievement list, not a goal line that names achievements
    goalish = lambda lab: re.search(r"goal|win|lose|aim|end|victory|loss", lab, re.I)
    plain = r"(?:^|(?<=[.;])\s+)((?:Goals?|Win|Lose|Aim|Victory|Loss)[A-Za-z ]{0,20}?):\s*"  # "Win: a; Lose: b" with no bold
    for line in (s6[:cut.start()] if cut else s6).splitlines():
        line = re.sub(r"^\s*[-*]\s+", "", line).strip()
        labs = list(re.finditer(r"\*\*([A-Za-z ]{2,30}?):?\*\*:?\s*", line))
        if not labs:
            labs = list(re.finditer(plain, line))
        if labs:  # "**Goal**: a. **Win**: b. **Lose**: c." on one line: one entry each
            for k, lab in enumerate(labs):
                body = line[lab.end(): labs[k + 1].start() if k + 1 < len(labs) else len(line)].strip()
                parts = re.split(plain, body)  # a bold Win line that ends in a plain "Lose: ..."
                pairs = [(lab.group(1), parts[0])] + list(zip(parts[1::2], parts[2::2]))
                out += [("%s: %s" % (a, b.strip(" ;"))).strip()[:260] for a, b in pairs if goalish(a) and b.strip(" ;")]
    if not out:  # a goal written as plain prose: its first paragraph
        para = " ".join(re.split(r"\n\s*\n", (s6[:cut.start()] if cut else s6).strip())[0].split())
        if len(para) > 20:
            out.append(para[:260])
    return out


def ach_kind(t):
    for k, rx in ACH_WORDS:
        if re.search(rx, t, re.I):
            return k
    return None


def creatures(text):
    rows = []
    for line in section(text, 5).splitlines():
        if not line.startswith("|"):
            continue
        c = [x.strip() for x in line.strip().strip("|").split("|")]
        if len(c) < 3 or set(c[0]) <= set("-: ") or re.match(r"(in the original|#|item|the original)", c[0], re.I):
            continue
        if not re.match(r"^[A-Z]{0,2}\d+$", c[0]):  # a table with no row numbers: number the rows ourselves
            c[0] = "R%d" % (len(rows) + 1)
        rep = c[-1]
        name = re.search(r"\*\*([^*]+)\*\*", rep)
        models = re.findall(r"`([a-z0-9_]+)`", rep)
        rows.append({"row": c[0], "name": (name.group(1) if name else re.sub(r"[`*\[\]]", "", rep)[:50]).strip(), "models": models,
                     "new": bool(re.search(r"new model|\bnew\b", rep, re.I)), "text": rep})
    return rows


def unit_of(text, kind):
    s4 = section(text, 4)
    found = list(re.finditer(r"\b(\d+|%s)\s+(?:main |short |big |small |hand-built |story |numbered |campaign |open |\w+-themed )?(%s)\b" % ("|".join(NUMBER_WORDS), UNITS), s4, re.I))
    found += [m for m in re.finditer(r"\b()(%s)\s+\d+\s*(?:-|to)\s*(\d+)\b" % UNITS, s4, re.I)]  # "chapters 1-9"
    if found:
        # the game's playable piece: a level-sized word beats an episode (too big) or a room (too small)
        rank = PLAY_UNIT_CARD if kind == "card or screen" else PLAY_UNIT
        m = min(found, key=lambda x: (rank.index(x.group(2).lower().rstrip("s")) if x.group(2).lower().rstrip("s") in rank else 99, x.start()))
        n = (m.group(1) or m.group(3)).lower()
        return m.group(2).lower().rstrip("s").replace("citie", "city").replace("stop", "planet or stop"), NUMBER_WORDS.get(n, int(n) if n.isdigit() else None)
    return UNIT_OF_KIND[kind], None


def lines_like(text, n, rx, k=3, cut=260):
    out = []
    for line in section(text, n).splitlines():
        if re.search(rx, line, re.I) and len(line.strip()) > 12:
            out.append(" ".join(line.split()).lstrip("- ")[:cut])
    return out[:k]


def place_hits(pool, first_only, ctx=""):
    pool = NEG_RX.sub(" ", pool)
    hits = {}
    for name, (words, _, _) in PLACES.items():
        if name == "sports ground or track" and SPORT_RX.search(pool + " " + ctx):
            words += "|" + SPORT_PLACE
        found = [m.start() for m in re.finditer(r"\b(?:%s)\b" % words, pool, re.I)]
        if found:
            hits[name] = (min(found), -len(found)) if first_only else (-len(found), 0)
    return sorted(hits, key=lambda k: hits[k])


def places(text, first_only):
    """Kinds of place: unit 1's own row and "Unit 1 for our build" line when the file has them, else sections 3-4's words."""
    rows, line = unit_table(text), unit1_line(text)
    if first_only and (rows or line):
        pool = line + "\n" + (rows[0]["unit"] if rows else "")
        found = place_hits(pool, True, section(text, 1))
        if found:
            return found[:2]
        if ABSTRACT_RX.search(pool):
            return [ABSTRACT]
    s4 = section(text, 4)
    lines = s4.splitlines()
    s3 = "\n".join(l for l in section(text, 3).splitlines() if re.search(r"setting|first|start|opening|places?\b|biomes?|world", l, re.I))
    head = s3 + "\n" + "\n".join(lines[: max(4, len(lines) // 3)]) + "\n" + "\n".join(
        l for l in lines if re.search(r"\bfirst\b|\bstart|\bopening|\btutorial|\bhub\b|\bscaled for our", l, re.I))
    pool = head if first_only else section(text, 3) + "\n" + s4
    hits = place_hits(pool, first_only, section(text, 1))
    if first_only and not hits:  # fall back to the place the whole of sections 3-4 names most
        return places(text, False)[:1]
    return hits[:2 if first_only else 4]  # first unit: the two named earliest


def record_key(L, stem):
    keys = [tokens(stem.replace("_", " "))] + L.titles.get(stem, {}).get("keys", [])
    return next((k for k in keys if k in L.records), "")


def analyse(L, stem):
    text = rd(L.files[stem])
    t = L.titles.get(stem, {})
    hand = L.hand.get(stem, {})
    arch = t.get("archetype", "")
    kind = ARCH_KIND.get(arch, "large map")
    tags = L.tags.get(stem, {"needs": [], "biggest": "", "own": [], "built": [0, 0]})
    need_bases = [b for b in tags.get("needs", []) if b not in hand.get("drop_bases", [])] + hand.get("add_bases", [])
    s4 = section(text, 4)
    mech = list(dict.fromkeys(L.needed.get(stem, [])))
    named = items2(text)
    unmapped, new_mechs = [], []
    for it in named:
        if re.search(r"\(new mechanic\)", it, re.I):  # the breakdown says no catalogue id covers it
            new_mechs.append(re.sub(r"\s*\(new mechanic\)", "", it, flags=re.I).strip())
            continue
        ids = match_mech(L, it)
        mech += [i for i in ids if i not in mech]
        if not ids:
            unmapped.append(it)
    said = [m for m in INFINITE.finditer(s4 + section(text, 1)) if not re.search(r"\bour\b", (s4 + section(text, 1))[max(0, m.start() - 40):m.start()], re.I)]
    if kind == "large map" and said:  # the original's world is generated (not our own layout suggestion)
        kind = "infinite"
    gen = [m for m in GENERATED_RX.finditer(s4 + section(text, 1) + section(text, 2)) if not re.search(r"\bour\b|\bnot\b|\bno\b", (s4 + section(text, 1) + section(text, 2))[max(0, m.start() - 30):m.start()], re.I)]
    if kind == "fixed chain" and gen:  # levels made by rules each run: no fixed chain to trace
        kind = "generated levels"
    if arch == "lane_runner" and "rhythm_chart_engine" in need_bases:  # a song chart, not an endless run
        kind = "card or screen"
    avatar = {"vehicle_mover", "third_person_camera_and_aim", "walking_sim_combat_core"}
    if arch == "build_plot" and (avatar & set(need_bases) or ("top_down_mode" in need_bases and "cursor_world_picking" not in need_bases)):
        kind = "large map"  # a farm or plot you walk or drive round, not a screen
    kind = hand.get("kind", kind)
    blocky = "block-placing" in mech or bool(re.search(r"voxel|one-metre blocks?|made (entirely )?of (cubic )?blocks|\bblocks? world|cube world", section(text, 1), re.I))
    if kind == "infinite" and blocky:
        mode = "block sandbox"
    elif "side_view_mode" in need_bases:
        mode = "side view"
    elif "top_down_mode" in need_bases:  # a top-down scroller tagged so is not a side view, whatever its archetype
        mode = "top-down"
    elif "forced_scroll_stage" in need_bases:
        mode = "forced scroll"
    elif arch == "side_scroll_stage":
        mode = "side view"
    elif kind == "card or screen":
        mode = "screen"
    elif kind == "tactical arena" and arch != "race_loop":  # a race runs on the walking sim's vehicle mover, not the tactical shooter
        mode = "tactical"
    elif kind == "fixed chain":
        mode = "fixed level"
    else:
        mode = "walking sim world"
    mode = hand.get("mode", mode)
    rows, u1line = unit_table(text), unit1_line(text)
    unit, count = unit_of(text, kind)
    if rows:  # the deepened table names the unit and how many there are
        w = unit_word(rows[0]["unit"])
        nums = [int(x) for r in rows for x in re.findall(r"\d+", r["n"])]
        unit, count = (w.replace("citie", "city") or unit), (max(nums) if nums else count)
    if kind in ("tactical arena", "large map", "infinite") and unit != UNIT_OF_KIND[kind]:  # TRIALS_PLAN: map / region / generator rule
        unit, count = "%s (the breakdown's unit 1 is %s %s)" % (UNIT_OF_KIND[kind], "an" if unit[:1] in "aeiou" else "a", unit), None
    unit = hand.get("unit", unit)
    base_line = re.search(r"\*\*Base it would run on\*\*:?\s*(.+)", section(text, 8))
    ach = achievements(text)
    gl = goals(text)
    mc = must_complete(text)
    u1 = mc or [a for a in ach if UNIT1.search(a) and not LATER.search(a)]
    crs = creatures(text)
    thin = []
    insufficient = "INSUFFICIENT INFORMATION" in text
    if len(text.splitlines()) < 115 and not insufficient:  # TEMPLATE allows 120-200 lines for a small arcade game
        thin.append("the whole breakdown is short (%d lines)" % len(text.splitlines()))
    if len(s4) < 400:
        thin.append("section 4 (layout and count) is short")
    if len(ach) < 8:
        thin.append("section 6 lists %d achievements" % len(ach))
    if len(named) < 6:
        thin.append("section 2 names %d mechanics in the usual `**name**:` form" % len(named))
    if not crs:
        thin.append("section 5 has no numbered creature rows")
    # state of each base and each mechanic in this game's mode
    bases = []
    for b in need_bases:
        if b == "ui_hud_and_screen_mode" and mode != "screen":
            continue
        key = BASE_KEY.get(b, b)
        if L.checked(key, mode):
            st = "checked here"
        elif L.any_check(key):
            st = "exists in another mode"
        else:
            st = "exists, no check found"
        if mode == "block sandbox" and st == "checked here" and not L.checked(key, "block sandbox"):
            st = "exists in another mode"
        bases.append((b, st, L.bases.get(b, {}).get("state", "?")))
    mechs = []
    for i in [x for x in mech if x not in hand.get("drop_mechs", [])]:
        m = L.cat.get(i)
        if not m:
            continue
        genres = set((m.get("record") or {}).keys())
        if i in DOUBLES:
            st = "exists twice"
        elif mode == "block sandbox" and genres and not genres & {"Block sandbox", "any"}:
            st = "exists in another mode (walking sim only)"
        elif mode != "block sandbox" and genres and not genres & {"Walking sim", "any"}:
            st = "exists in another mode (block sandbox only)"
        elif any(L.checked(k, mode) for k in mech_keys(m)):
            st = "checked here"
        elif any(L.any_check(k) for k in mech_keys(m)):
            st = "exists in another mode"
        else:
            st = "exists, no check found"
        mechs.append((i, st))
    u1_places = hand.get("places", places(text, True)) if kind != "card or screen" else []
    later_places = [p for p in places(text, False) if p not in u1_places] if kind != "card or screen" else []
    rk = record_key(L, stem)
    lvl = [p for p in (os.path.join(LIB, "layouts", "levels", stem + ".json"), os.path.join(LIB, "layouts", "levels", stem + ".v2.json")) if os.path.exists(p)]
    sheets = {s: L.queue.get("%s_%s" % (s, stem), "not queued") for s in ("study", "level", "top", "chars")}
    feel = os.path.exists(os.path.join(LIB, "refs", "study", stem + "_feel.md"))
    items = ["engine:trial"]
    if any(st == "exists twice" for _, st in mechs):
        items.append("merge:doubles")
    for b, st, _ in bases:
        items.append("base:%s@%s" % (b, mode))
    if kind == "large map":
        items.append("cap:seam")
    if kind == "infinite":
        items.append("cap:spawn")
    for p in u1_places:
        if not PLACES[p][2].startswith("kit"):
            items.append("kit:" + p)
    heading = text.split("\n", 1)[0].lstrip("# ").replace("Breakdown:", "").strip()
    return {"stem": stem, "text": text, "file": os.path.relpath(L.files[stem], ROOT).replace("\\", "/"), "heading": heading, "arch": arch,
            "kind": kind, "mode": mode, "unit": unit, "count": count, "tags": tags, "bases": bases, "mechs": mechs, "unmapped": unmapped,
            "base_line": base_line.group(1).strip()[:300] if base_line else "", "ach": ach, "goals": gl, "u1": u1, "creatures": crs, "thin": thin,
            "u1_places": u1_places, "later_places": later_places, "record": rk, "level": lvl, "sheets": sheets, "feel": feel, "items": items,
            "hand": hand, "achv_kinds": t.get("achievements", []), "rows": rows, "u1line": u1line, "mc": mc, "new_mechs": new_mechs,
            "insufficient": insufficient, "share": share80(text)}


# ---------- the global order ----------
def short(L, key):
    if key in FIXED_ITEMS:
        return FIXED_ITEMS[key][0].split(": ")[0]
    if key.startswith("kit:"):
        return "Kit for " + key[4:]
    b, mode = key[5:].split("@")
    return "%s in %s" % (L.bases.get(b, {}).get("name", b), mode)


def item_info(L, key, games_by_item):
    if key in FIXED_ITEMS:
        return FIXED_ITEMS[key]
    if key.startswith("kit:"):
        p = key[4:]
        st = PLACES[p][2]
        return ("Kit of level pieces for %s (%s)" % (p, st), "data (models)", 8 if st.startswith("partial") else 16)
    b, mode = key[5:].split("@")
    base = L.bases.get(b, {})
    k = BASE_KEY.get(b, b)
    if L.checked(k, mode):
        h, why = 2, "a sim check turns it on in this mode: prove it with the auto-player and an achievement"
    elif mode == "block sandbox":
        h, why = 12, "port into the block sandbox (its step returns early before most mechanics)"
    else:
        h, why = 6, "built for another mode: port through the shared layer, add a sim check in this mode"
    if base.get("state") == "untested":
        h += 3
        why += "; the base itself is marked untested"
    return ("%s in %s: %s" % (base.get("name", b), mode, why), "engine", h)


def deps(L, key):
    if key == "engine:trial":
        return []
    out = ["engine:trial"]
    if key.startswith("base:"):
        b, mode = key[5:].split("@")
        out += ["base:%s@%s" % (d, mode) for d in L.bases.get(b, {}).get("depends_on", []) if d != "ui_hud_and_screen_mode" or mode == "screen"]
    return out


def closure(L, keys):
    seen, todo = set(), list(keys)
    while todo:
        k = todo.pop()
        if k not in seen:
            seen.add(k)
            todo += deps(L, k)
    return seen


def order(L, games, owner_first=False):
    """Greedy order of shared items; owner_first: the owner's games' items first (his choice, 30 Nov 2026), then the rest."""
    req = {g["stem"]: closure(L, g["items"]) for g in games}
    allitems = set().union(*req.values())
    users = {k: [s for s in req if k in req[s]] for k in allitems}
    hours = {k: item_info(L, k, users)[2] for k in allitems}
    done, steps, finished = set(), [], {}
    L.skip = {g["stem"] for g in games if (g["thin"] and not g["tags"].get("needs")) or g["insufficient"]}  # cannot be planned
    prio = {s: i for i, s in enumerate(OWNER)}
    cl = {k: closure(L, [k]) for k in allitems}
    mine = set().union(*(req[s] for s in OWNER if s in req)) if owner_first else set()
    while len(done) < len(allitems):
        best = None
        for k in (mine - done) or (allitems - done):
            need = cl[k] - done
            cost = sum(hours[x] for x in need)
            cand = set().union(*(users[x] for x in need))
            new = [s for s in cand if s not in finished and s not in L.skip and req[s] <= done | need]
            prog = sum(1.0 / max(1, len(req[s] - done)) for s in users[k] if s not in finished)
            owner = min([prio[s] for s in users[k] if s in prio and s not in finished] or [99])
            score = (len(new) / cost, -owner, prog / cost, len(users[k]))
            if best is None or score > best[0]:
                best = (score, k, need, new)
        _, k, need, new = best
        for x in sorted(need, key=lambda x: len(closure(L, [x]))):  # dependencies first
            if x in done:
                continue
            done.add(x)
            now = [s for s in req if s not in finished and s not in L.skip and req[s] <= done]
            for s in now:
                finished[s] = len(steps) + 1
            steps.append((x, users[x], now, hours[x]))
    return steps, req, finished


def fmt_games(stems, L, n=8):
    return ", ".join(stems[:n]) + (" and %d more" % (len(stems) - n) if len(stems) > n else "")


# ---------- writing ----------
def plan_md(L, g, step_of, finished, req):
    hand = g["hand"]
    out = ["# Build plan: %s" % g["heading"], "",
           "Planning document for the owner. Made by `tools/build_plan.py make %s` from `%s`; regenerate after the breakdown or the library changes. "
           "Every hour figure is a guess. Hand-checked: %s." % (g["stem"], g["file"], hand.get("checked", "no")), ""]
    if hand.get("note"):
        out += ["**Hand note:** " + hand["note"], ""]
    if g["insufficient"]:
        out += ["**Breakdown marked INSUFFICIENT INFORMATION: insufficient: cannot be planned** (the facts are not public; a deepen pass cannot fix it). The plan below is what the file allows.", ""]
    if g["thin"]:
        out += ["**Breakdown thin: needs a deepen pass** (%s). Parts below that depend on it say so." % "; ".join(g["thin"]), ""]
    share, rescored = g["share"]
    out += ["## 1. Kind of world and the unit", "",
            "- [Play-time targets through all achievements](../../titles/PLAYTIME_TARGETS.md#%s)." % g["stem"],
            "- [Achievement locations and mechanics](../../titles/ACHIEVEMENT_PLANS.md#%s)." % g["stem"],
            "- [Actor and object roster](../../titles/ACTOR_ROSTERS.md#%s)." % g["stem"],
            "- Kind of world: **%s** (layout archetype `%s`). Runs as: **%s**." % (g["kind"], g["arch"] or "none", g["mode"]),
            "- The breakdown's own base line: %s" % (g["base_line"] or "none given."),
            "- Share of section 8 rows at 80 or more (the file's own count%s): %s." % (", rescored 30 Nov 2026" if rescored else "", share or "not stated"),
            "- Unit: **%s**%s." % (g["unit"], " (the breakdown counts %s)" % g["count"] if g["count"] else "; the breakdown states no count")]
    if g["u1line"]:
        out.append("- Unit 1 for our build (section 4): " + g["u1line"][:400])
    if g["rows"]:
        out.append("- Units in play order (section 4's table; first-time minutes are the breakdown's, mostly from memory; human-pace time not measured):")
        out += ["  - %s. %s (size: %s; first time: %s)" % (r["n"], r["unit"][:160], r["size"][:80], r["minutes"][:80]) for r in g["rows"]]
        out.append("- Play time of unit 1 (first-time minutes column): " + g["rows"][0]["minutes"])
    else:
        order_lines = lines_like(g["text"], 4, r"\bcount\b|pacing|order|progress|scaled for our|run length|shape|gates?\b|\bfirst\b", k=4)
        if order_lines:
            out.append("- Units in play order, in the breakdown's words:")
            out += ["  - " + x for x in order_lines]
        else:
            out.append("- Units in play order: breakdown thin: needs a deepen pass.")
        times = [" ".join(l.split()).lstrip("- ")[:200] for l in section(g["text"], 4).splitlines() if TIME_RX.search(l) and len(l.strip()) > 12][:2]
        out.append("- Play time per unit (guess, from the breakdown's numbers; human-pace time not measured): " + (" / ".join(times) if times else "not stated: needs a deepen pass."))
    out += ["", "## 2. needs (every mechanic this game needs, in its mode)", "",
            "States: **checked here** = a `--sim checks` file turns this on together with this mode's record key (not yet played by the auto-player, so not proven); "
            "**exists in another mode** = built and checked, but not in this mode; **exists twice** = one of the audit's doubles; **exists, no check found**; **missing** = no base or catalogue id covers it.", "",
            "| Need | Kind | State in %s | Shared item |" % g["mode"], "|---|---|---|---|"]
    for b, st, bs in g["bases"]:
        k = "base:%s@%s" % (b, g["mode"])
        out.append("| `%s` | base (%s) | %s | %s |" % (b, bs, st, "ORDER #%d" % step_of[k] if k in step_of else "-"))
    for i, st in g["mechs"]:
        out.append("| `%s` | mechanic | %s | %s |" % (i, st, "ORDER #%d" % step_of["merge:doubles"] if st == "exists twice" else "-"))
    for o in g["tags"].get("own", []):
        out.append("| %s | own (no base covers it) | missing | this game's engine lane |" % o)
    if g["new_mechs"]:
        out += ["", "New mechanics this game needs (section 2 names tagged \"new mechanic\": no catalogue id covers them): " + "; ".join(g["new_mechs"]) + "."]
    if g["unmapped"]:
        out += ["", "Section 2 items that match no catalogue id by name (read by hand: a base above may cover them): " + "; ".join(g["unmapped"][:30]) + ("" if len(g["unmapped"]) <= 30 else "; and %d more" % (len(g["unmapped"]) - 30)) + "."]
    out += ["", "## 3. must_complete for unit 1", ""]
    if g["goals"]:
        out += ["- Goal (section 6): " + x for x in g["goals"]]
    else:
        out.append("- Goal: not stated in the `**Goal**:` form: needs a deepen pass.")
    if g["u1"]:
        out += ["- %s: %s (kind `%s`)" % ("Must-complete" if g["mc"] else "Achievement", a, ach_kind(a) or "none: needs a new kind") for a in g["u1"][:10]]
    else:
        out.append("- No achievement in section 6 reads as a first-unit one: pick by hand (breakdown thin or all achievements are whole-game).")
    out.append("- From section 6's own \"Unit 1 must-complete\" list." if g["mc"] else
               "- Picked by script (the file has no unit 1 must-complete list): achievements that say first, one map, a boss, open, buy or craft, and not every, all of the levels or without. Whole-game achievements wait for later units.")
    out += ["", "## 4. What exists to build unit 1 from", "",
            "- Game record in `library/prompts.json`: %s." % ("`%s`" % g["record"] if g["record"] else "none"),
            "- Level record: %s; traced layout: %s." % (", ".join("`%s`" % os.path.relpath(p, ROOT).replace("\\", "/") for p in g["level"]) or "none",
                                                     "yes" if os.path.exists(os.path.join(LIB, "layouts", "traced", g["stem"] + ".json")) else "none"),
            "- Sheets (picture queue): study %s, build sheet %s, top-down plan %s, characters %s; feel notes %s." % (
                g["sheets"]["study"], g["sheets"]["level"], g["sheets"]["top"], g["sheets"]["chars"], "written" if g["feel"] else "not written")]
    if g["kind"] == "card or screen":
        out.append("- Kind of place: a screen or board; no level kit needed (HUD and card art instead).")
    else:
        out.append("- Kinds of place in unit 1 (%s): " % ("words in unit 1's row of the unit table and the unit 1 line" if g["rows"] or g["u1line"] else "words in section 4's opening and first-area lines") + (", ".join("%s (%s)" % (p, PLACES[p][2]) for p in g["u1_places"]) or ("none (set by hand)" if "places" in hand else "none named: needs a deepen pass")) + ".")
    if g["creatures"]:
        out += ["", "Creatures by slot (section 5, in the breakdown's order: seconds in view are not known, so this order stands in for it):", "",
                "| Row | Our replacement | Closest existing model | Has a model |", "|---|---|---|---|"]
        for c in g["creatures"][:14]:
            have = [m for m in c["models"] if m in L.models]
            out.append("| %s | %s | %s | %s |" % (c["row"], c["name"][:60], ", ".join("`%s`" % m for m in c["models"][:3]) or "-",
                                                 "yes" if have else ("new model" if c["new"] else "no")))
        if len(g["creatures"]) > 14:
            out.append("| ... | %d more rows in section 5 | | |" % (len(g["creatures"]) - 14))
    else:
        out.append("- Creatures: section 5 has no numbered rows: breakdown thin.")
    # build order for this game
    shared = sorted((step_of[k], k) for k in req[g["stem"]] if k in step_of)
    wait = lambda ks: ", ".join("#%d" % n for n in sorted(step_of[k] for k in ks if k in step_of)) or "-"
    mech_items = [k for k in req[g["stem"]] if k.startswith("base:") or k == "merge:doubles"]
    kit_items = [k for k in req[g["stem"]] if k.startswith("kit:")]
    sheets_todo = [s for s, v in g["sheets"].items() if v != "DONE"]
    newm = sum(1 for c in g["creatures"] if not [m for m in c["models"] if m in L.models])
    own = g["tags"].get("own", [])
    steps = [("Sheets: " + ("all four DONE" if not sheets_todo else "make " + ", ".join(sheets_todo)), "data (pictures)", "-", 0 if not sheets_todo else 1),
             ("Feel notes from the study sheet; look-alike check of the build sheet", "data", "-", 1),
             ("Trace the top-down plan into `library/layouts/traced/%s.json`" % g["stem"], "data", "#%d (straight-down picture)" % step_of["engine:trial"], 1.5),
             ("Level record from the trace; game record with the closest model in every slot", "data", "-", 1.5),
             ("Crossable: loads, start to goal, existing parts only", "data", wait(["engine:trial"] + kit_items), 1),
             ("Mechanics in the order that unblocks most of must_complete: " + (", ".join("`%s`" % k.split(":")[1].split("@")[0] for _, k in shared if k in mech_items) or "none shared"),
              "engine", wait(mech_items), 0)]
    if own:
        steps.append(("This game's own mechanics: " + "; ".join(own), "engine", "-", 6 * len(own)))
    steps += [("Playable: needs all checked here, must_complete earned by the auto-player, clean run, 90 fps, menu", "data", "all above", 1),
              ("Models by seconds in view: %d creature slots without a model, kit gaps %s" % (newm, ", ".join(k[4:] for k in kit_items) or "none"), "data (models)", wait(kit_items), 1.5 * newm),
              ("Score to 80 (layout 30, look 30, feel 20, mechanics 20; no part under 70); release", "judge", "all above", 1)]
    out += ["", "## 5. Build order for this game (maximum quality at least cost)", "",
            "Before drawing the first sheet, set the section's play time and achievements, then resolve their actor and object roster slots in the layout brief.", "",
            "Shared items are done once in ORDER.md order; this game's own steps run in the data lane meanwhile.", "",
            "| Step | What | Lane | Waits on (ORDER.md) | Hours (guess) |", "|---|---|---|---|---|"]
    for n, (w, lane, wt, h) in enumerate(steps, 1):
        out.append("| %d | %s | %s | %s | %s |" % (n, w, lane, wt, ("%g" % h) if h else "shared"))
    out.append("")
    out.append("Shared items this game waits on: %d (%s); all done by ORDER step %s." % (len(shared), wait([k for _, k in shared]), finished.get(g["stem"], "?")))
    out += ["", "## 6. Units 2 and 3 (for the rolling buffer)", ""]
    later_cr = [c for c in g["creatures"][len(g["creatures"]) // 3:] if c["row"]][:6]
    out.append("- Kinds of place the breakdown names beyond unit 1: " + (", ".join("%s (%s)" % (p, PLACES[p][2]) for p in g["later_places"]) or "none found") + ".")
    out.append("- Creatures further down section 5 (likely later or bosses): " + (", ".join(c["name"][:40] for c in later_cr) or "none") + ".")
    later_a = [a for a in g["ach"] if a not in g["u1"]][:5]
    out.append("- Goals that need later units: " + ("; ".join(later_a) if later_a else "none listed") + ".")
    out.append("- New mechanics per unit: the breakdown does not split mechanics by unit; read section 4's pacing lines above and assign by hand.")
    out += ["", "## 7. Risks and the not-allowed list", ""]
    risks = lines_like(g["text"], 10, r"owner|decide|trademark|unsure|conflict|doubt|not verified|memory", k=4, cut=240)
    if g["mode"] == "block sandbox":
        risks.insert(0, "Runs in the block sandbox: most walking-sim mechanics must be ported there first (the step returns early).")
    if g["kind"] == "large map":
        risks.insert(0, "Large-map start: the set-piece seam in generated ground is not verified (levels.md).")
    out += ["- " + r for r in risks] or ["- none stated."]
    na = re.search(r"\*\*Not-allowed list[^*]*\*\*:?\s*(.+)", section(g["text"], 7))
    if na:
        out += ["", "Not allowed (section 7): " + na.group(1).strip()[:1200]]
    else:
        lefts = [re.sub(r"[*`]", "", l.split("|")[1]).strip() for l in section(g["text"], 7).splitlines() if l.startswith("|") and l.count("|") >= 3]
        lefts = [x for x in lefts if x and not x.startswith("---") and "original" not in x.lower()]
        out += ["", "Must stay ours (section 7 table, left column): " + ("; ".join(lefts[:15]) if lefts else "no section 7 table: needs a deepen pass") + "."]
    # the plan-file form
    lvl0 = {"id": "unit_1", "needs": [i for i, _ in g["mechs"]],
            "must_complete": ([] if g["mc"] else [{"text": x, "kind": "wins"} for x in g["goals"][:1]]) + [{"text": a, "kind": ach_kind(a)} for a in g["u1"][:10]]}
    if g["rows"]:
        lvl0["minutes"] = g["rows"][0]["minutes"]
    plan = {"bases": [{"id": b, "mode": g["mode"], "state": st} for b, st, _ in g["bases"]], "levels": [lvl0],
            "needs_state": {i: st for i, st in g["mechs"]}, "own_missing": own, "new_mechanics": g["new_mechs"]}
    out += ["", "## 8. For `tools/game_plan.py` plan files (proposed keys)", "",
            "`levels[0].needs` holds mechanic ids only, so the existing `check` accepts it; `bases`, `needs_state`, `own_missing` and "
            "`levels[0].must_complete` are new keys that `check` ignores today.", "", "```json", json.dumps(plan, indent=1, ensure_ascii=False), "```", ""]
    return "\n".join(out)


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path + ".tmp", "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    os.replace(path + ".tmp", path)


def order_md(L, games, steps, req, finished, greedy):
    G = {g["stem"]: g for g in games}
    step_of = {k: i for i, (k, *_r) in enumerate(steps, 1)}
    out = ["# The global build order: shared work first", "",
           "Planning document for the owner. Made by `python tools/build_plan.py all` from %d breakdowns. Rerun after breakdowns, tags, mechanics or kits change. "
           "Every hour figure is a guess (marked (guess) once here for all)." % len(games), "",
           "## How it was decided", "",
           "- **Before layout** use the [play-time catalogue](../titles/PLAYTIME_TARGETS.md) to set the section's pacing and match or run timing. List its achievements, then resolve their actor and object slots using the [roster workflow](../titles/ACTOR_ROSTER_WORKFLOW.md).",
           "- **A game's needs**: the engine bases its section 9 asks for (`library/titles/tags/part_*.json`, the tags BUILD_ORDER.md uses), the catalogue ids "
           "`library/titles/mechanics_needed.json` gives it, and the catalogue ids whose words match a section 2 item's name (the `make_titles.py` word rule, applied to item names only).",
           "- **Kind of world**: from the layout archetype in `library/titles.json`; a large map whose sections 1 or 4 say infinite, endless or procedural is counted infinite; infinite plus block placing or mining runs in the block sandbox; "
           "a fixed chain whose levels are generated (\"levels are generated\", \"procedural floors\") is counted as generated levels; a build plot walked or driven round (an avatar or vehicle base, or top-down with no cursor) is a large map; hand corrections in `hand.json`.",
           "- **Unit, places and play time**: from section 4's \"Units in play order\" table and \"Unit 1 for our build\" line where the file has them (unit 1's own row for its kind of place and first-time minutes), else from section 3-4 words; unit 1's goals from section 6's own \"Unit 1 must-complete\" list.",
           "- **Mode** (code path): block sandbox, screen, side view, top-down, forced scroll, tactical, fixed level or walking sim world, from the kind and the tagged bases.",
           "- **Proven**: nothing is proven by play today (all 456 entries say done; none was played by the auto-player). The strongest state used is **checked here**: one `engine/game/*_checks.cpp` file names the base's record key and this mode's record key (`level_file`/`traverse`/`sections`, `side`, `top_down`, `scroll`, `tactical`/`match`, `deckrun`/`cards`/`battle`/`grid_board`; block sandbox: `sandbox_checks.cpp` or `sim_box.cpp`; the walking sim world: any check, since every check runs on the walking-sim template record). This is a text search, not a reading of each check.",
           "- **Playable first unit** (shared part only): the trial engine job, the doubles merge if it needs a double, every tagged base proven in its mode (with the bases it depends on), the seam or spawn capability for large or infinite worlds, and a kit for each kind of place its first unit names that has no passed kit. A game's own mechanics (the tags' `own`), its sheets, record and models are its own lane, not counted here.",
           "- **Greedy**: each step takes the item (with what it depends on) that completes the most games per hour; when none completes a game, the most progress per hour; ties go to the owner's prompts (Slay the spire, Valorant, Minecraft, Ratchet and Clank, Doom). Hours (guess): trial job 8, doubles 12, seam 8, spawn rule 6; a base already checked in the mode 2, ported to another walking-sim mode 6, ported to the block sandbox 12, plus 3 when the base is marked untested; a partial kit 8, a kit from nothing 16.",
           ""]
    mine = set().union(*(req[s] for s in OWNER if s in req))
    n_mine = sum(1 for k, *_r in steps if k in mine)
    h_mine = sum(h for k, _u, _n, h in steps if k in mine)

    def table(st):
        rows, tot, total_h = [], 0, 0
        for n, (k, users, now, h) in enumerate(st, 1):
            title, lane, _ = item_info(L, k, None)
            tot += len(now)
            total_h += h
            ow = [s for s in users if s in OWNER]
            rows.append("| %d | %s | %s | %g | %d%s | %s | %d (%g h) |" % (n, title, lane, h, len(users), (" (owner: %s)" % ", ".join(ow)) if ow else "",
                                                                    ("%d: %s" % (len(now), fmt_games(now, L))) if now else "-", tot, total_h))
        return ["| # | Work item | Lane | Hours (guess) | Games that need it | Games fully playable (shared part) after this step | Total so far |", "|---|---|---|---|---|---|---|"] + rows
    out += ["## 0. The main order: the owner's five first", "",
            "The owner's choice (30 Nov 2026, OWNER-FIRST): items 1-%d are everything the owner's five need (%g hours, guess), picked greedily among themselves; "
            "the rest follows by the same greedy rule. Every `ORDER #` in the game plans is a number in this list." % (n_mine, h_mine), ""] + table(steps) + [""]
    out += ["## 1. The pure greedy order (for comparison)", "",
            "The fastest way to many games, ignoring whose they are. Numbers here are greedy numbers, not ORDER numbers.", ""] + table(greedy) + [""]
    out += ["", "## 2. Every mechanic: games, modes, state", "",
            "Counts are games whose needs list holds the id. States per mode are as in the needs tables (checked here, other mode, twice, no check).", "",
            "| Mechanic id | Games | Modes (games) | Checked in those modes | Runs in (catalogue `record`) |", "|---|---|---|---|---|"]
    per = {}
    for g in games:
        for i, st in g["mechs"]:
            per.setdefault(i, []).append((g["mode"], st))
    for i, lst in sorted(per.items(), key=lambda x: (-len(x[1]), x[0])):
        modes = {}
        for md, st in lst:
            modes.setdefault(md, []).append(st)
        cm = ", ".join("%s %d" % (md, len(v)) for md, v in sorted(modes.items(), key=lambda x: -len(x[1])))
        ck = ", ".join(md for md, v in modes.items() if "checked here" in v) or "none"
        if i in DOUBLES:
            ck = "exists twice"
        out.append("| `%s` | %d | %s | %s | %s |" % (i, len(lst), cm, ck, ", ".join(sorted((L.cat[i].get("record") or {"(none)": 1}).keys()))))
    out += ["", "## 3. Every kind of place: first units that need it, and the kit", "",
            "From the words of each breakdown's section 4 opening and first-area lines (a word search; screen and card games need no kit). Kit state from the judged sheets in docs/KNOWN_ISSUES.md (29 Nov 2026) and the pieces in `assets/level`, `assets/props`.", "",
            "| Kind of place | First units that name it | Named anywhere in sections 3-4 | Kit | Pieces found |", "|---|---|---|---|---|"]
    names = {n for d in ("level", "props") if os.path.isdir(os.path.join(ROOT, "assets", d)) for n in os.listdir(os.path.join(ROOT, "assets", d))}
    for p, (_, pat, st) in sorted(PLACES.items(), key=lambda x: -sum(1 for g in games if x[0] in g["u1_places"])):
        n1 = sum(1 for g in games if p in g["u1_places"])
        na = sum(1 for g in games if p in g["u1_places"] or p in g["later_places"])
        pcs = sorted(n for n in names if re.search(pat, n))
        out.append("| %s | %d | %d | %s | %d (%s) |" % (p, n1, na, st, len(pcs), ", ".join(pcs[:6])))
    reuse = {}
    for g in games:
        for c in g["creatures"]:
            for m in c["models"]:
                if m in L.models:
                    reuse.setdefault(m, set()).add(g["stem"])
    out += ["", "## 4. Creature and prop models most named as replacements", "",
            "Existing models that section 5 tables name most: their quality and motion sets serve many games at once (counted per game).", "",
            "| Model | Games |", "|---|---|"]
    out += ["| `%s` | %d |" % (m, len(s)) for m, s in sorted(reuse.items(), key=lambda x: -len(x[1]))[:25]]
    out += ["", "## 5. Build these once, never twice", "",
            "The audit (docs/PLAN_FAST_GAMES.md, gap 2) found these written twice inside the walking sim. Merge before any port, so a port is done once. The winner is a proposal from reading the file heads; the merge job confirms it.", "",
            "| Mechanic | The copies | Keep | Why |", "|---|---|---|---|"]
    for i, (copies, win, why) in DOUBLES.items():
        n = sum(1 for g in games if i in [x for x, _ in g["mechs"]])
        out.append("| `%s` (%d games) | %s | `%s` | %s |" % (i, n, copies, win, why))
    out += ["", "Also never twice: one level-piece list for doors, ropes, lifts and breakables that every mode reads; one auto-player link kind per piece (PLAN_FAST_GAMES gap 5); one HUD widget per kind (`titles.json` `ui_of`).", ""]
    return "\n".join(out)


def summary_md(L, games, steps, req, finished):
    from collections import Counter
    kinds = Counter(g["kind"] for g in games)
    modes = Counter(g["mode"] for g in games)
    step_of = {k: i for i, (k, *_r) in enumerate(steps, 1)}
    remaining = {s: len(r) for s, r in req.items() if s not in L.skip}
    top = sorted(steps, key=lambda x: -len(x[1]))[:10]
    first = [s for s, _ in sorted(finished.items(), key=lambda x: (x[1], x[0])) if s not in OWNER]
    nxt = first[:10]
    out = ["# Build plans: one-page summary", "",
           "Planning document for the owner, made by `python tools/build_plan.py all` with ORDER.md and the %d game plans in `games/`. Numbers marked (guess) are guesses; the rest are counts from the breakdowns by script." % len(games), "",
           "## Games by kind of world", "", "| Kind | Games | Unit |", "|---|---|---|"]
    out += ["| %s | %d | %s |" % (k, n, UNIT_OF_KIND[k]) for k, n in kinds.most_common()]
    out += ["", "Runs as: " + ", ".join("%s %d" % (m, n) for m, n in modes.most_common()) + ".", "",
            "## The ten work items that the most games need", "", "| ORDER # | Work item | Games |", "|---|---|---|"]
    out += ["| %d | %s | %d |" % (step_of[k], short(L, k), len(u)) for k, u, _, _ in top]
    within = lambda n: sum(1 for v in remaining.values() if v <= n)
    thin_out = sorted(L.skip)
    out += ["", "## How far each game is from a playable first unit (shared work items left, today)", "",
            "| Within | Games |", "|---|---|",
            "| 1 item | %d |" % within(1), "| 3 items | %d |" % within(3), "| 10 items | %d |" % within(10), "| more than 10 | %d |" % (len(remaining) - within(10)), "",
            "Left out of these counts: %d games whose breakdown is marked insufficient, or is thin and has no base tags, so their needs are unknown (%s)." % (len(thin_out), ", ".join(thin_out) or "none"), "",
            "The trial engine job is one of the items for every game, so \"within 1\" means nothing else is shared. Each game also has its own lane (sheets, record, models, its own mechanics).", "",
            "## The first ten games after the owner's five", "",
            "In the order the main list (ORDER.md section 0, owner's five first) completes their shared part; why: it needs few shared items, and those items serve many other games.", "",
            "| Game | Kind | Shared items | Done at ORDER step | Own mechanics left |", "|---|---|---|---|---|"]
    G = {g["stem"]: g for g in games}
    for s in nxt:
        g = G[s]
        out.append("| %s | %s | %d | %d | %s |" % (g["heading"][:60], g["kind"], remaining[s], finished[s], "; ".join(g["tags"].get("own", [])) or "none"))
    by_kind = []
    for k in UNIT_OF_KIND:
        firsts = [s for s in first if G[s]["kind"] == k][:3]
        by_kind.append("%s: %s" % (k, ", ".join("%s (step %d)" % (s, finished[s]) for s in firsts) or "none"))
    lead = "All ten are screen games: they need the fewest shared items. " if all(G[s]["kind"] == "card or screen" for s in nxt) else ""
    out += ["", lead + "The first games of each kind, for a mix: " + "; ".join(by_kind) + "."]
    out += ["", "The owner's five finish their shared part at ORDER steps: " + ", ".join("%s %s" % (s, finished.get(s, "?")) for s in OWNER) + ".", "",
            "## What could not be worked out from the breakdowns", "",
            "- Whether any mechanic works in play: no auto-player run proves anything yet; \"checked here\" is a text search over sim checks.",
            "- Units in play order and the time per unit: %d breakdowns now have a unit table (most minutes in it are from memory, marked so); the rest give counts and pacing for the original, quoted in their plans." % sum(1 for g in games if g["rows"]),
            "- Which mechanics each unit adds: only as the unit table's \"What it adds\" words, not as catalogue ids.",
            "- Seconds in view per creature: not in the breakdowns; plans use section 5's order instead.",
            "- Which kinds of place a first unit needs: a word search over unit 1's row and line (or section 4 without a table); abstract arenas need no kit.",
            "- Hours: every figure is a guess until three trials of a kind are logged (TRIALS_PLAN.md).",
            "- %d breakdowns are flagged thin in at least one part (needs a deepen pass)." % sum(1 for g in games if g["thin"]), ""]
    return "\n".join(out)


def run_all(L, only=None):
    games = [analyse(L, s) for s in sorted(L.files)]
    steps, req, finished = order(L, games, owner_first=True)
    step_of = {k: i for i, (k, *_r) in enumerate(steps, 1)}
    for g in games:
        if only is None or g["stem"] == only:
            write(os.path.join(OUT, "games", g["stem"] + ".md"), plan_md(L, g, step_of, finished, req))
    if only is None:
        write(os.path.join(OUT, "ORDER.md"), order_md(L, games, steps, req, finished, order(L, games)[0]))
        write(os.path.join(OUT, "SUMMARY.md"), summary_md(L, games, steps, req, finished))
    return games, steps


def check(L):
    bad = []
    for s in sorted(L.files):
        p = os.path.join(OUT, "games", s + ".md")
        if not os.path.exists(p):
            bad.append("missing plan %s" % s)
            continue
        t = rd(p)
        for h in ("## 1.", "## 2.", "## 3.", "## 4.", "## 5.", "## 6.", "## 7.", "## 8."):
            if h not in t:
                bad.append("%s: no heading %s" % (s, h))
        js = re.search(r"```json\n(.*?)\n```", t, re.S)
        try:
            plan = json.loads(js.group(1)) if js else None
        except ValueError:
            plan = None
        if not plan:
            bad.append("%s: plan-file block missing or not json" % s)
            continue
        bad += ["%s: unknown mechanic %r" % (s, i) for i in plan["levels"][0]["needs"] if i not in L.cat]
        bad += ["%s: unknown base %r" % (s, b["id"]) for b in plan["bases"] if b["id"] not in L.bases]
    for f in ("ORDER.md", "SUMMARY.md"):
        if not os.path.exists(os.path.join(OUT, f)):
            bad.append("missing " + f)
    return bad


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else ""
    L = Lib()
    if cmd == "make" and len(sys.argv) == 3:
        if sys.argv[2] not in L.files:
            raise SystemExit("no breakdown for %r" % sys.argv[2])
        run_all(L, sys.argv[2])  # the order is global, so one plan still needs every game read
        print(os.path.join(OUT, "games", sys.argv[2] + ".md"))
    elif cmd == "all":
        games, steps = run_all(L)
        print("plans %d, order steps %d" % (len(games), len(steps)))
    elif cmd == "check":
        problems = check(L)
        print("\n".join(problems) or "ok")
        sys.exit(1 if problems else 0)
    else:
        raise SystemExit("usage: build_plan.py make <stem> | all | check")
