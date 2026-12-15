"""Compile actor and object rosters after the title achievement plans."""

import argparse
import json
import re
from functools import lru_cache
from pathlib import Path

from build_title_achievements import read as read_achievements
from make_titles import section
from title_playtime import LIBRARY, load as load_playtimes


OUTPUT = LIBRARY / "title_actor_rosters.json"
REPORT = LIBRARY / "titles" / "ACTOR_ROSTERS.md"
ROOT = LIBRARY.parent

# Each behavior adds concrete mechanic IDs and the poses, transitions or feedback it needs.
ACTIONS = [
    (r"\b(?:walk|wanders?|patrols?|follow|roams?)\w*\b", "walking", "walk, turn, stop"),
    (r"\b(?:chase|run|sprint|charges?|pursu)\w*\b", "sprint", "run, brake, turn"),
    (r"\b(?:pathfind|waypoints?|path finding|navigation)\w*\b", "creature-pathfinding", ""),
    (r"\b(?:vision|sees?|sight|hears?|line of sight|detect)\w*\b", "vision-cones", "notice, look or track"),
    (r"\b(?:shoot|rifle|arrow|archer|pistol|sniper|gun|hitscan|lasers?)\w*\b", "shooting", "aim, fire, recoil"),
    (r"\b(?:reload|magazine)\w*\b", "ammo-clip-reload", "reload"),
    (r"\b(?:melee|bites?|stings?|strikes?|slashes?|punch|claws?|kicks?)\w*\b", "melee-attack", "melee wind-up, strike, recovery"),
    (r"\b(?:projectile|bolts?|fireballs?|spit|lobs?|throws?)\w*\b", "projectiles", "wind-up, release"),
    (r"\b(?:blast|explode|explosion|burst|detonat|fuse)\w*\b", "explosives", "warning, burst, aftermath"),
    (r"\b(?:phase|enrage|transform|second form)\w*\b", "boss-phases", "phase change"),
    (r"\b(?:teleport|blink|warp)\w*\b", "teleport", "vanish, reappear"),
    (r"\b(?:swim|dive|shoal)\w*\b", "swimming", "swim, turn"),
    (r"\b(?:flap|hover|fly|flies|swoop|aerial)\w*\b", "flying", "hover or flap, bank"),
    (r"\b(?:hops?|jump|leap)\w*\b", "jumping", "takeoff, air pose, land"),
    (r"\b(?:climb|ladder|wall crawl)\w*\b", "climbing", "climb, mount, dismount"),
    (r"\b(?:blocks? damage|block and|shields?|guard stance)\b", "blocking", "guard up, block impact, lower guard"),
    (r"\b(?:heals?|healing|repairs?)\b", "healing-items", "heal or repair cue"),
    (r"\b(?:spawn minions?|summons?|reinforcements?|buds into)\b", "summons", "summon tell, arrival"),
    (r"\b(?:poison|stun|slow|freeze|debuff|buff|frail|dazed)\w*\b", "status-effects", "effect tell, affected state"),
    (r"\b(?:hit points|\d+ health|damage|dies|defeat|destroyed|knocked out)\b", "hit-points", "hit reaction, defeat"),
    (r"\b(?:drops?|loot)\b", "loot-drops", "drop or reward spawn"),
    (r"\b(?:talk|speaks?|dialogue|conversation)\w*\b", "dialogue", "talk, listen"),
    (r"\b(?:sells?|shops?|merchants?|traders?|vendor|barter)\w*\b", "shops", "offer, accept exchange"),
    (r"\b(?:quests?|errands?|fetch)\b", "quests", "request, reward response"),
    (r"\b(?:daylight|dawn|night time|day cycle|schedules?)\b", "day-night", "time-state transition"),
    (r"\b(?:sleep|sleeping|asleep|wakes?)\b", "sleep", "settle, sleep, wake"),
    (r"\b(?:fishing|bites the hook|bites after)\b", "fishing", "bite, hooked struggle"),
    (r"\b(?:breed|offspring|baby|mates?)\w*\b", "breeding-family", "breeding cue, offspring arrival"),
    (r"\b(?:tamed?|befriend|domesticate)\w*\b", "taming", "accept or reject, companion response"),
    (r"\b(?:driver|drives?|cars?|traffic|vehicles?)\b", "driving", "steer, roll, brake"),
    (r"\b(?:race|racing|racers?|rival driver)\b", "race-ai", "start, overtake, finish"),
    (r"\b(?:boost pads?|boost meter|boosting|nitro)\b", "boost", "boost on and off"),
    (r"\b(?:drift|powerslide|skid)\w*\b", "drifting", "drift, recover"),
    (r"\b(?:kickoff|goal line|goal mouth|scor(?:e|ing) a goal)\b", "goals-scoring", "score and reset cues"),
    (r"\b(?:ball physics|ball bounce|ball trajectory|ball's path)\b", "ball-physics", "roll, bounce, rebound"),
    (r"\b(?:buy phase|credits?|purchase|economy)\b", "economy", "transaction feedback"),
    (r"\b(?:defus\w+|plant (?:the |a )?(?:spike|urn|bomb|charge))\b", "objective-modes", "plant, defuse, interrupt"),
    (r"\b(?:cover|angles?|peeks?)\b", "cover", "take cover, peek, return"),
    (r"\b(?:smoke|flash|ultimate|abilit(?:y|ies))\b", "special-abilities", "ability prepare, use, recover"),
    (r"\b(?:intents?|move table|end of (?:its |the )?turn|every turn|turn-based)\b", "turn-based", "intent display, turn action, turn change"),
    (r"\b(?:draw|discard|deck|cards?)\b", "card-hand", "draw, play, discard or status slot"),
    (r"\b(?:tile|tiles|guess|grid|board|piece)\b", "board-movement", "select, move, resolve"),
    (r"\b(?:timer|countdown|clock|par time)\b", "time-limit", "countdown and end cue"),
    (r"\b(?:moving platform|piston|lift|elevator)\b", "moving-platforms", "start, travel, stop, reset"),
    (r"\b(?:hazards?|traps?|spikes?|saws?|laser grid)\b", "hazards", "warning, active cycle, reset"),
    (r"\b(?:breakable|shatter|collapse|destructible)\w*\b", "destructible-props", "intact, break, debris or used state"),
    (r"\b(?:lever|switch|pressure plate)\w*\b", "switches", "ready, activate, reset or latch"),
    (r"\b(?:pickups?|collectible|collects?)\b", "collectibles", "available, collect, removed"),
]
ACTIONS = [(re.compile(pattern, re.I), mechanic, poses) for pattern, mechanic, poses in ACTIONS]
ROLE = {
    "player": ("interact-use", "Player AI"),
    "enemy": ("enemy-ai", "Detect, engage, recover, and return or despawn as specified by the encounter."),
    "boss": ("bosses", "Select a telegraphed move, resolve it, recover, and check health or phase transitions."),
    "rival": ("bot-opponents", "Observe the shared game state, choose a legal action, and recover for the next play."),
    "ally": ("companions", "Respond to player or team state and execute the role's support or follow actions."),
    "neutral": ("interact-use", "Use the listed routine or react when approached or provoked."),
    "object": ("scripted-triggers", "NA"),
    "system": ("scripted-triggers", "NA"),
}
NO_NPC_AI = {
    "tetris", "wordle", "unpacking", "bejeweled", "cookie_clicker", "shapez",
    "3d_pinball_for_windows_space_cadet", "pinball_fantasies", "kirby_s_pinball_land", "subway_surfers",
}
FIXED = re.compile(r"\b(?:no ai|no bot|scripted only|pure script|fixed script|fixed sequence|static prop|recordings?|"
                   r"stationary talker|no autonomous behavior|unseen owner)\b", re.I)
OBJECT = re.compile(r"\b(?:ball|tiles?|pieces?|hazards?|mines?|saws?|platforms?|switch|signs?|doors?|"
                    r"target dumm(?:y|ies)|pickups?|obstacles?|projectiles?|flower|traffic light|sensor)\b", re.I)
SYSTEM = re.compile(r"(?:bot (?:brain|difficulty|skill|names?|quick chat)|\bAI (?:kickoff|boost|demolition)|"
                    r"\b(?:referee|controller|checker|detector|generator|picker|scorer|ticker|rule check|"
                    r"results?|timer bar|piece supply|story ordering|move generation|tile-tracking|difficulty)\b)", re.I)
PLAYER = re.compile(r"^(?:the )?(?:player(?:'s| character| avatar| stand-in|$)|playable (?:hero|character)|"
                    r"demo player|human player|test subject)\b", re.I)
NOTHING = re.compile(r"^(?:\(none\)|none|nothing|no (?:actors|enemies|ai|creatures))\b|no actors to build", re.I)
CLEAN = re.compile(r"[\x00-\x1f]+")
ROLE_OVERRIDES = {
    "teamfight_tactics": {
        **{f"A{i:02}": "ally" for i in range(1, 17)},
        "A17": "enemy", "A18": "enemy", "A20": "object",
        **{f"O{i:02}": "object" for i in range(1, 7)},
    },
    "among_us": {"A1": "ally", "A2": "rival", "A3": "neutral", "A4": "rival"},
    "a_short_hike": {"N7": "neutral", "N10": "neutral", "N14": "object"},
    "minecraft": {"Pillager raid band": "enemy", "Magma cube": "enemy", "Cat / ocelot": "neutral"},
    "pong": {"A1": "rival"},
    "doom": {"E9": "boss"},
    "cookie_clicker": {"E1": "object", "E2": "neutral", "E3": "neutral", "E4": "object",
                       "E5": "neutral", "E6": "system", "E7": "system"},
    "subway_surfers": {"A1": "enemy", "A2": "enemy", "A3": "object", "A4": "object", "A5": "neutral"},
    "valorant": {f"P{i}": "rival" for i in range(1, 13)},
    "slay_the_spire": {"A5": "enemy", "A18": "enemy", "N2": "neutral", "N3": "neutral"},
    "roadster_city": {"A1": "neutral", "A2": "neutral", "A3": "object", "A4": "object", "A5": "neutral"},
    "space_invaders": {f"A{i}": "enemy" if i < 5 else "object" for i in range(1, 7)},
    "asteroids": {"A1": "object", "A2": "object", "A3": "object", "A4": "enemy", "A5": "enemy", "A6": "object"},
    "the_little_prince_among_the_stars": {"E1": "object", "E2": "neutral"},
}
GOAL_TARGETS = {
    "teamfight_tactics": [
        (r"before the first neutral fight", ("O01", "O02", "A01")),
        (r"opening neutral fight", ("A17", "O03")),
        (r"buy experience", ("O01", "O02")),
        (r"5 interest", ("O01",)),
        (r"merge three", ("O01", "O02", "A01")),
        (r"item components", ("O06", "A01")),
        (r"trait breakpoint", ("O02", "A01", "A04")),
        (r"shared draft", ("O04", "A21", "O02")),
        (r"unlock a recruit", ("O01", "O02")),
        (r"top four|first place", ("O05",)),
    ],
    "doom": [(r"beat a boss|kill a boss", ("E9", "E10", "E11"))],
    "slay_the_spire": [(r"true ending", ("A33",)), (r"first act's boss", ("A13", "A14", "A15")),
                       (r"every elite type", ("A10", "A11", "A12", "A20", "A21", "A27", "A28", "A32"))],
    "minecraft": [(r"night kind", ("Zombie", "Skeleton", "Creeper", "Spider")),
                  (r"final boss", ("Ender dragon",)), (r"breed two", ("Pig", "Cow", "Sheep", "Chicken")),
                  (r"make a creature your companion", ("Wolf", "Cat / ocelot"))],
    "x_com_ufo_defense": [(r"shoot down .*ufo", ("Alien interception craft",))],
    "valorant": [(r"plant the urn|defus", ("Plantable match charge",))],
    "rocket_league": [(r"\bball\b", ("Physics ball",)), (r"\bpads?\b", ("Recharge pads",))],
}
SUPPORT = {
    "keys-and-doors": ("Key and matching gate", "Key pickup and lock state with an open, close or unlock transition."),
    "goal-gates": ("Objective gate", "Gate changes state when the prerequisite is satisfied."),
    "collectibles": ("Collectible set", "Pickup availability, collection feedback and persistence."),
    "loot-containers": ("Reward container", "Closed, open and emptied states with a reward spawn."),
    "crafting-stations": ("Crafting station", "Usable station, recipe interface and craft result cue."),
    "checkpoints": ("Checkpoint marker", "Unlit, activation and persistent active states."),
    "switches": ("Objective switch", "Reachable control with ready and activated states."),
    "portals": ("Portal pair", "Inactive and active states with a transition cue."),
    "moving-platforms": ("Moving platform", "Starts, travels, pauses, and resets on the authored route."),
    "hazards": ("Section hazard", "Signals warning, active and safe states."),
    "destructible-props": ("Breakable prop", "Intact, damaged, break and removed states."),
    "racing-laps": ("Lap checkpoints and finish", "Checkpoint and finish feedback for legal laps."),
    "pinball-flippers-bumpers": ("Pinball flippers and bumpers", "Actuate on input or contact, rebound, then return to rest."),
    "falling-blocks": ("Piece supply and board pieces", "Spawn, shift, rotate, lock and clear according to board rules."),
    "match-3": ("Matchable pieces", "Select, swap, clear and refill under board rules."),
    "card-hand": ("Playable cards and piles", "Draw, select, play, resolve and discard."),
    "ball-physics": ("Physics ball", "Roll or fly, bounce or deflect, then reset at the next serve."),
    "decorating": ("Placeable objects and surfaces", "Preview, rotate, place and show valid or invalid placement."),
    "delivery": ("Package and delivery point", "Available, carry, hand over and report delivery."),
    "objective-modes": ("Mode objective", "Objective pickup or interaction, progress feedback and result state."),
}


def compact(text):
    return " ".join(CLEAN.sub(" ", text.replace("**", "").replace("`", "")).split())


def source_entities(text):
    """Read source tables by their header rather than guessing an actor from every pipe row."""
    heading = ""
    header = None
    for line in section(text, 5).splitlines():
        if not line.lstrip().startswith("|"):
            if line.startswith("#") or (line.startswith("**") and line.rstrip(" :").endswith("**")):
                heading = compact(line.lstrip("# "))
            header = None
            continue
        cells = [c.strip() for c in re.split(r"(?<!\\)\|", line.strip().strip("|"))]
        if len(cells) < 3 or not cells[0]:
            continue
        if set(cells[0]) <= set("-: "):
            continue
        if header is None:
            labels = [compact(c).lower() for c in cells]
            label = 1 if labels[0] in {"#", "id", "row", "slot"} else 0
            replacement = next((i for i, c in enumerate(labels) if "replacement" in c or c.startswith("our ")), len(cells) - 1)
            header = label, replacement
            continue
        label, replacement = header
        if max(label, replacement) >= len(cells):
            continue
        name = compact(cells[label])
        if NOTHING.search(name) or cells[0].lower() == "(none)":
            continue
        spec = " ".join(compact(c) for i, c in enumerate(cells) if i > label and i != replacement)
        yield name, spec, cells[replacement], heading, cells[0] if label else ""


def role_of(name, behavior, heading, code, model_kind):
    if PLAYER.search(name) or re.search(r"\b(?:player stand-in|co-op partner)\b", name, re.I):
        return "player" if "co-op" not in name.lower() else "ally"
    if re.search(r"\b(?:enemy|opponent|hostile) (?:bot|team|driver)|\b(?:race|rival|computer|AI|cpu)[ -](?:opponents?|driver)", name, re.I):
        return "rival"
    if SYSTEM.search(name) and not re.search(r"\b(?:agent|opponent|rival|driver)\b", name, re.I):
        return "system"
    if re.search(r"\b(?:barrels?|squiggly shots?|parked vehicles?|logs? \(|static hazards?)\b", name, re.I):
        return "object"
    if re.search(r"\b(?:boss(?:es)?|mini-boss)\b", name + " " + heading, re.I) and not re.search(
            r"boss (?:minions?|rewards?|selector)|boss room(?:s)? \(", name, re.I):
        return "boss"
    if re.search(r"\b(?:team[- ]?mates?|all(?:y|ies)|helper|companion|friendly guard|rescuable|escort target)\b", name + " " + heading, re.I):
        return "ally"
    if re.search(r"\b(?:rival|opponent|contestant|second player|striker role|keeper role|shooter bot|defender |attacker )", name, re.I):
        return "rival"
    if re.search(r"\b(?:shops?|trader|merchant|villager|vendor|fisher|quest giver|resident|wildlife|ambient|"
                 r"neutrals?|harmless|livestock|cow|pig|sheep|chicken|wild animal|seagull|seller|lender|talker|"
                 r"fish|pedestrian|traffic car|vehicle driver)\b", name, re.I):
        return "neutral"
    if re.search(r"\b(?:turret|monster|pursuer|hunter|enemies|enemy|hostile|stalker|swarmer)\b", name, re.I):
        return "enemy"
    if OBJECT.search(name) or re.search(r"\b(?:unseen|script|physics only)\b", name, re.I):
        return "object"
    if re.match(r"^E\d", code) or re.search(r"\benemies\b|\bhostiles\b", heading, re.I) or model_kind == "enemy":
        return "enemy"
    if re.search(r"^\s*(?:passive|neutral)\b", behavior, re.I):
        return "neutral"
    if re.search(r"\b(?:hostile|attack(?:s|ing)? (?:you|the player|from|with)|chases?|(?:\d+ health|health \d+)|"
                 r"\d+ HP|uses? (?:plasma|rifles?|fireballs?))\b", behavior, re.I):
        return "enemy"
    if model_kind == "critter" or model_kind == "actor":
        return "neutral"
    if model_kind in {"prop", "pickup", "level_piece", "effect"}:
        return "object"
    return "neutral" if name.lower().startswith(("npc", "people", "person")) else "system"


def is_automatic(role, name, behavior):
    if role in {"object", "system", "player"} or FIXED.search(name + " " + behavior):
        return False
    if role == "neutral":
        return bool(re.search(r"\b(?:wanders?|roams?|swims?|flies|schedules?|flee\w*|runs? away|chooses?|"
                              r"reactive|fear|becomes hostile|provoked|follows?|flocks?|brakes?|picks a random)\b", behavior, re.I))
    return True


def pick_model(replacement, assets):
    if re.search(r"flagged.*as a copy|too like the original|new model:", replacement, re.I):
        return None
    for token in re.findall(r"`([a-z0-9_]+)`", replacement):
        row = assets.get(token, {})
        if row.get("path") and row.get("kind") not in {"streamer_part", "room"}:
            return token
    return None


def actions_for(text, role, catalogue, rig, default_mechanic=None):
    baseline = default_mechanic or ROLE[role][0]
    moves = {
        "player": ["idle", "locomotion or input feedback", "active interaction"],
        "enemy": ["idle", "attack tell", "attack recovery", "hit reaction", "defeat"],
        "boss": ["idle", "phase tell", "attack recovery", "hit reaction", "defeat"],
        "rival": ["ready", "core action", "success or failure feedback"],
        "ally": ["idle", "support action", "recipient feedback"],
        "neutral": ["idle", "interaction response"],
        "object": ["available", "activate", "resolve or reset"],
        "system": [],
    }[role]
    if rig in {"flyer", "blob", "quadruped"}:
        moves.append({"flyer": "hover or flap", "blob": "squash and hop", "quadruped": "stride and turn"}[rig])
    mechanics = [baseline]
    for pattern, mechanic, animations in ACTIONS:
        if pattern.search(text):
            mechanics.append(mechanic)
            if role != "system" and animations:
                moves.extend(animations.split(", "))
    return list(dict.fromkeys(moves)) or ["NA"], list(dict.fromkeys(m for m in mechanics if m in catalogue))


def roster_row(actor_id, name, behavior, replacement, role, assets, catalogue, allow_ai, sections,
               source_id="", mechanic=None):
    model = pick_model(replacement, assets)
    rig = assets.get(model, {}).get("anim") or assets.get(model, {}).get("rig") or "unassigned"
    motions, mechanics = actions_for(name + " " + behavior, role, catalogue, rig, mechanic)
    autonomous = allow_ai and is_automatic(role, name, behavior)
    ai = ROLE[role][1] if autonomous or role == "player" else "NA"
    if autonomous and "turn-based" in mechanics:
        ai = "Choose a legal move from the turn table, show intent, resolve the move, and advance the turn."
    elif autonomous and "driving" in mechanics:
        ai = "Choose a route and steering target, adjust speed, then recover after a collision or missed play."
    return {
        "id": actor_id, "role": role, "source_label": name, "source_row": source_id,
        "ore_design": compact(replacement),
        "ore_model": model, "animation_set": rig, "animations": motions, "mechanics": mechanics,
        "ai": ai, "autonomous": autonomous, "behavior": behavior or "Resolve the listed role in the planned play area.",
        "sections": sections, "achievement_ids": [],
    }


# An achievement can need several entities. The identifying phrase is kept with each binding.
DEPENDENCIES = [
    (r"\b(?:boss(?:es)?|guardian|final dragon|elite (?:fight|type|enemy)|mini-boss)\b", "boss"),
    (r"\b(?:kill|slay|defeat|takedown|down|spare|parry|stun|blind|capture|hit|shoot|knock out)\w*\b"
     r".*\b(?:enem(?:y|ies)|monsters?|hostiles?|aliens?|UFOs?|bots?|guards?|hunters?|tyrant|night kind|opponents?)\b", "enemy"),
    (r"\b(?:night kind|first kill|enemy kills?|hostiles?|every enemy|all (?:the )?enemies|enemies killed|"
     r"\d+ kills?|killstreak|down all five|defeated enemies)\b", "enemy"),
    (r"\b(?:beat|win (?:a .*? )?against|outpace|race against)\b.*\b(?:opponents?|rivals?|bots?|computer|AI|racer)\b", "rival"),
    (r"\b(?:revive|escort|rescue|help|protect|recruit|heal)\b.*\b(?:ally|allies|companion|partner|team[- ]?mate|civilian|hostage|villager|helper)s?\b", "ally"),
    (r"\b(?:pass|assist|give)\b.*\b(?:team[- ]?mates?|allies|partner)\b", "ally"),
    (r"\b(?:buy|sell|trade|merchant|trader|vendor|shopkeeper|talk to|villager)\w*\b", "neutral"),
    (r"\b(?:tame|breed|fish|fishing|wildlife|animal|pet|creature your companion)\w*\b", "neutral"),
    (r"\b(?:collectibles?|secret pickups?|pickups?|chests?|treasure|keys?|switch|door|portal|gateway|"
     r"defus\w+|plant (?:the |a )?(?:spike|urn|charge|bomb)|torches?|barrels?|race checkpoint|"
     r"boost pads?|ball|trap|hazards?|workbench|crafting station)\b", "object"),
]
DEPENDENCIES = [(re.compile(p, re.I), role) for p, role in DEPENDENCIES]
ACTOR_CUES = re.compile(r"\b(?:kill|defeat|beat|escort|tame|recruit|revive|talk|catch|breed|attack|"
                        r"meet|rescue|buy|trade|win against|every boss|each boss)\b", re.I)
STOP = set("first next defeat kill boss enemy enemies all the any one boss fight two our every type kinds of group"
           " original player collect win finish with using stage act final game and from in on".split())


def words(text):
    return {word.rstrip("s") for word in re.findall(r"[a-z]{3,}", text.lower()) if word not in STOP}


def tag_sections(name, timing):
    # The act/stage number in a source row identifies that unit only if the timing table names that same unit.
    number = re.search(r"\b(act|episode|stage|floor|map|chapter)\s+(\d+)\b", name, re.I)
    if number:
        prefix = re.compile(rf"\b{number[1]}\s+{number[2]}\b", re.I)
        matched = [r["id"] for r in timing["sections"][:-1] if prefix.search(r["section"])]
        if matched:
            return matched
    return ["eligible"]


def achievement_bindings(rows, goals, allow_ai, assets, catalogue, key):
    bindings = []
    for goal in goals:
        condition = goal["condition"]
        target_words = words(condition)
        sections = list(dict.fromkeys(site["section"] for site in goal["locations"]))
        preferred = next((names for pattern, names in GOAL_TARGETS.get(key, ())
                          if re.search(pattern, condition, re.I)), ())
        exact = [row for row in rows if preferred and (
            row["source_row"] in preferred or any(row["source_label"] == name or row["source_label"].startswith(name + " (")
                                                for name in preferred)
        )]
        by_role = [(role, match) for rx, role in DEPENDENCIES if (match := rx.search(condition))]
        if key == "valorant":
            by_role = [("object" if role == "neutral" else role, match) for role, match in by_role]
        by_role = dict(reversed(by_role))
        if not by_role and not exact and ACTOR_CUES.search(condition):
            # Match a named source actor even when the achievement never says "enemy" or "ally".
            matches = [(len(words(row["source_label"].split("(")[0]) & target_words), row) for row in rows
                       if row["role"] in {"enemy", "boss", "rival", "neutral", "ally"}]
            best = max((count for count, _ in matches), default=0)
            named = [row for count, row in matches if count == best and best]
            if len(named) > 1 and not re.search(r"\b(?:each|all|every)\b", condition, re.I):
                named = named[:1]
            if named:
                bindings.append({"achievement_id": goal["id"], "sections": sections, "slot_ids": [row["id"] for row in named]})
                for row in named:
                    row["achievement_ids"].append(goal["id"])
                    row["achievement_sections"] = list(dict.fromkeys(row.get("achievement_sections", []) + sections))
            continue
        ids = []
        for row in exact:
            row["achievement_ids"].append(goal["id"])
            row["achievement_sections"] = list(dict.fromkeys(row.get("achievement_sections", []) + sections))
            ids.append(row["id"])
        for role, match in by_role.items():
            if exact and (role != "object" or any(row["role"] == role for row in exact)):
                continue
            candidates = [row for row in rows if row["role"] == role]
            if not candidates and role == "enemy":
                candidates = [row for row in rows if row["role"] in {"rival", "boss"}]
            # The matching name and its behavior outrank a shared generic mechanic.
            ranked = [(3 * len(target_words & words(row["source_label"]))
                       + len(set(row["mechanics"]) & set(goal["mechanics"]))
                       + 2 * len((set(row["sections"]) & set(sections)) - {"eligible"}), row) for row in candidates]
            best = max((score for score, _ in ranked), default=0)
            if role == "object" and not (best and any(target_words & words(row["source_label"]) for _, row in ranked)):
                best = 0
                ranked = []
            collective = bool(re.search(r"\b(?:every|each|all)\s+(?:enemy|enemies|boss(?:es)?|rivals?|opponents?)\b",
                                        condition, re.I))
            selected = [row for score, row in ranked if (collective and role in {"boss", "enemy", "rival"}) or score == best]
            if not collective:
                selected = selected[:1]
            if not selected:
                # This is an explicit production slot for a goal, so a layout cannot silently omit it.
                slot = f"required-{goal['id']}-{role}"
                handler = next((m for m in goal["mechanics"] if m != "reach-goal"), None)
                subject = compact(match.group())
                row = roster_row(slot, subject, condition, "", role, assets, catalogue,
                                 allow_ai, sections[:], mechanic=handler)
                row["review"] = "Confirm eligible variants, placement, model and event binding before layout."
                rows.append(row)
                selected = [row]
            for row in selected:
                if goal["id"] not in row["achievement_ids"]:
                    row["achievement_ids"].append(goal["id"])
                    row["achievement_sections"] = list(dict.fromkeys(row.get("achievement_sections", []) + sections))
                if row["id"] not in ids:
                    ids.append(row["id"])
        if ids:
            bindings.append({"achievement_id": goal["id"], "sections": sections, "slot_ids": ids})
    return bindings


def compile_title(key, title, timing, goals, assets, catalogue):
    source = (ROOT / goals["source"]).read_text(encoding="utf-8")
    rows = []
    allowed = key not in NO_NPC_AI
    for i, (name, behavior, rep, heading, code) in enumerate(source_entities(source), 1):
        if key == "doom" and "1993 sequel" in name:
            continue
        model = pick_model(rep, assets)
        override = next((role for label, role in ROLE_OVERRIDES.get(key, {}).items()
                         if label == code or name.startswith(label)), None)
        role = override or role_of(name, behavior, heading, code, assets.get(model, {}).get("kind"))
        if key == "pokemon_red_and_blue" and code.startswith("W"):
            role = "enemy"
        if key == "fall_guys" and "contestant" in heading.lower() and role == "system":
            role = "rival"
        if key == "golf_with_your_friends" and code.startswith("G"):
            role = "rival"
        if key == "shapez" and code.startswith("E"):
            role = "object"
        row = roster_row(f"source-{i:02}", name, behavior, rep, role, assets, catalogue, allowed,
                         tag_sections(name, timing), code)
        if key == "teamfight_tactics" and row["autonomous"]:
            row["ai"] = behavior
        rows.append(row)
    if key == "valorant":
        rows.append(roster_row("friendly-squad", "Friendly team bots", "Hold sites, cover approaches, rotate with teammates, "
                               "trade fire, and choose when to plant or defuse.", "", "ally", assets, catalogue,
                               True, ["2", "3", "4"], mechanic="team-match"))
        rows.append(roster_row("match-charge", "Plantable match charge", "Plant at an eligible site, arm and count down, "
                               "then resolve a successful defuse or detonation.", "", "object", assets, catalogue,
                               False, ["2", "3", "4"], mechanic="objective-modes"))
    if key == "rocket_league":
        rows.append(roster_row("ball", "Physics ball", "Roll, bounce, register goal contact, reset on kickoff.",
                               "", "object", assets, catalogue, False, ["3", "4", "5"], mechanic="ball-physics"))
        rows.append(roster_row("boost-pads", "Recharge pads", "Trigger on contact, deplete, signal refill, and become available again.",
                               "", "object", assets, catalogue, False, ["3", "4", "5"], mechanic="boost"))
    if key == "x_com_ufo_defense":
        rows.append(roster_row("interception-craft", "Alien interception craft",
                               "Select an air route, fly and evade, then resolve interception damage, descent and the crash site.",
                               "", "enemy", assets, catalogue, True, ["eligible"], mechanic="flight-only"))
    if key == "unpacking":
        rows.append(roster_row("unpacking-box", "Unpacking box and contents",
                               "Show closed and open box states, pick up each item, then report valid or rejected placement.",
                               "", "object", assets, catalogue, False, ["eligible"], mechanic="decorating"))
    ids = title["mechanics"]
    mover = next((m for m in ("word-puzzle", "match-3", "falling-blocks", "card-hand", "vehicle-only", "walking")
                  if m in ids), "interact-use")
    if not any(row["role"] == "player" for row in rows):
        vocabulary = {mech for _, mech, _ in ACTIONS}
        player_motions = [m for m in ids if m in vocabulary]
        text = "Player inputs for " + ", ".join(player_motions[:12])
        row = roster_row("player", "Player-controlled role", text, "", "player", assets, catalogue, allowed,
                         ["eligible"], mechanic=mover)
        row["mechanics"] = list(dict.fromkeys([mover] + player_motions))
        if mover in {"word-puzzle", "match-3", "falling-blocks", "card-hand"}:
            row["animations"] = ["selection or input", "action resolution", "result feedback"]
        rows.insert(0, row)
    bindings = achievement_bindings(rows, goals["achievements"], allowed, assets, catalogue, key)
    present = {mechanic for row in rows if row["role"] in {"object", "system"} for mechanic in row["mechanics"]}
    for mechanic, (name, behavior) in SUPPORT.items():
        if mechanic in ids and mechanic not in present:
            rows.append(roster_row(f"support-{mechanic}", name, behavior, "", "object", assets, catalogue,
                                   False, ["eligible"], mechanic=mechanic))
    if not rows or not all(row["animations"] and row["mechanics"] for row in rows):
        raise ValueError(f"{key} has an incomplete actor or object")
    all_slots = {row["id"] for row in rows}
    if len(all_slots) != len(rows) or any(not set(binding["slot_ids"]) <= all_slots for binding in bindings):
        raise ValueError(f"{key} has a duplicate actor or an unbound achievement target")
    return {"title": goals["title"], "source": goals["source"],
            "non_player_ai": "required" if any(row["autonomous"] for row in rows) else "NA",
            "actors": rows, "achievement_bindings": bindings}


def generate():
    titles = json.loads((LIBRARY / "titles.json").read_text(encoding="utf-8"))["titles"]
    catalogue = {m["id"] for m in json.loads((LIBRARY / "mechanics.json").read_text(encoding="utf-8"))["mechanics"]}
    rules = json.loads((LIBRARY / "actor_roster_rules.json").read_text(encoding="utf-8"))["slots"]
    if len({rule["id"] for rule in rules}) != len(rules) or any(
        rule["role"] not in ROLE or not rule["animations"] or not set(rule["mechanics"]) <= catalogue for rule in rules
    ):
        raise ValueError("Invalid new-game roster rule")
    assets = {row["name"]: row for row in json.loads((ROOT / "assets" / "index.json").read_text(encoding="utf-8-sig"))}
    timing = load_playtimes()
    goals = read_achievements()
    if set(titles) != set(goals["titles"]) or set(titles) != set(timing["titles"]):
        raise ValueError("Title, timing and achievement catalogues differ")
    return {"schema": 1, "titles": {
        key: compile_title(key, title, timing["titles"][key], goals["titles"][key], assets, catalogue)
        for key, title in sorted(titles.items())
    }, "maps": goals["maps"]}


@lru_cache(maxsize=4)
def _read(path, modified):
    return json.loads(path.read_text(encoding="utf-8"))


def lookup(key, library=LIBRARY):
    source = Path(library) / OUTPUT.name
    if not source.is_file():
        source = OUTPUT
    data = _read(source, source.stat().st_mtime_ns)
    return data["titles"][data["maps"].get(key, key)]


PLACEMENT = {
    "enemy": "enemy spawn and engagement space",
    "boss": "boss entrance and encounter space",
    "ally": "ally staging and safe approach",
    "rival": "rival starts and contest space",
    "neutral": "a reachable NPC, trader or wildlife interaction",
    "object": "reachable goal items and interactions",
}


def section_roles(roster, section_id):
    """Return generic placement roles, safe to pass to original layout generation."""
    targets = {slot for binding in roster.get("achievement_bindings", [])
               if section_id in binding["sections"] for slot in binding["slot_ids"]}
    roles = {row["role"] for row in roster["actors"] if row["id"] in targets or section_id in row["sections"]}
    return [place for role, place in PLACEMENT.items() if role in roles]


def render(data):
    lines = ["# Actor and object rosters by title", "",
             "These are generation requirements. Review the [roster workflow](ACTOR_ROSTER_WORKFLOW.md) before layout. "
             "**Non-player AI · NA** means the title uses player AI and its ordinary scripted or physics rules.", "",
             "Standalone tactical maps use the [VALORANT roster](#valorant).", ""]
    for key, title in data["titles"].items():
        source = Path(title["source"])
        lines += [f'<a id="{key}"></a>', f"## {title['title']}", "",
                  f"**Non-player AI · {title['non_player_ai']}**",
                  "", f"[Source breakdown]({source.parent.name}/{source.name}) · [Achievements](ACHIEVEMENT_PLANS.md#{key})",
                  "", "| Slot and role | Animation requirements | Mechanics | AI | Sections | Achievement IDs |",
                  "| --- | --- | --- | --- | --- | --- |"]
        for row in title["actors"]:
            name = row["source_label"]
            if row["ore_model"]:
                name += f" · `{row['ore_model']}`"
            if row.get("review"):
                name += " · confirm before layout"
            cells = (f"{row['id']} · {row['role']} · {name}", ", ".join(row["animations"]),
                     ", ".join(f"`{m}`" for m in row["mechanics"]), row["ai"],
                     ", ".join(dict.fromkeys(row["sections"] + row.get("achievement_sections", []))),
                     ", ".join(row["achievement_ids"]) or "—")
            lines.append("| " + " | ".join(cell.replace("|", r"\|") for cell in cells) + " |")
        lines.append("")
    return "\n".join(lines)


def publish(data):
    # Keep each stored actor on one line so individual data changes have readable diffs.
    titles = []
    for key, row in data["titles"].items():
        metadata = {k: v for k, v in row.items() if k not in {"actors", "achievement_bindings"}}
        titles.append(f"    {json.dumps(key)}: " + json.dumps(metadata, ensure_ascii=False)[:-1] + ', "actors": [\n'
                      + ",\n".join("      " + json.dumps(actor, ensure_ascii=False) for actor in row["actors"])
                      + '\n    ], "achievement_bindings": ' + json.dumps(row["achievement_bindings"]) + "}")
    return ('{\n  "schema": 1,\n  "titles": {\n' + ",\n".join(titles) + '\n  },\n  "maps": '
            + json.dumps(data["maps"]) + "\n}\n").encode("utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    data = generate()
    for path, contents in ((OUTPUT, publish(data)), (REPORT, render(data).encode("utf-8"))):
        if args.check:
            if not path.is_file() or path.read_bytes() != contents:
                parser.error(f"{path.name} needs regeneration")
        else:
            path.write_bytes(contents)
    rosters = data["titles"].values()
    print(f"{len(rosters)} titles, {sum(len(t['actors']) for t in rosters):,} slots, "
          f"{sum(len(t['achievement_bindings']) for t in rosters):,} achievement links, "
          f"{sum(t['non_player_ai'] == 'NA' for t in rosters)} titles with non-player AI marked NA.")


if __name__ == "__main__":
    main()
