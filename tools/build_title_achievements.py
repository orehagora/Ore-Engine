"""Build Ore achievement plans from the title breakdowns and play-time catalogue."""

import argparse
import json
import re
from functools import lru_cache
from pathlib import Path

from make_titles import section
from title_playtime import LIBRARY, load as load_playtimes


OUTPUT = LIBRARY / "title_achievements.json"
# Each match supplies the mechanics and the place or interface where the action happens.
FEATURES = [
    (r"\b(?:place|put|shelve|stack|hang|unpack)\b.*\b(?:items?|box|boxes|shelf|books?|pictures?|plates?)\b", "decorating", "Room, unpacking box and valid placement surface"),
    (r"\b(?:spell a word|guess\w*|letter|grey tile)\b", "word-puzzle", "Puzzle board and guess results"),
    (r"\b(?:daily puzzle|streak of \d+ days|play on .*days)\b", "calendar-events", "Daily mode and profile result history"),
    (r"\b(?:turret|expand|third base|barracks|hire workers?|construct a base)\b", "base-building", "Base construction plot and adjacent expansion"),
    (r"\b(?:top age|second age|technology|research\w*)\b", "tech-tree", "Research building and technology panel"),
    (r"\b(?:unit\w*|army|formation|squad|reinforce)\b", "unit-commands", "Controllable deployment or battle area"),
    (r"\b(?:cargo|deliver\w*|haul\w*)\b", "delivery", "Pickup point, delivery route and delivery destination"),
    (r"\b(?:patients?|serve|orders?)\b", "order-serving", "Service counter and customer station"),
    (r"\b(?:rent|loan|mortgage|bankrupt)\b", "loans", "Finance and settlement interface"),
    (r"\b(?:conveyors?|factory|automation)\b", "production-chains", "Production line and output station"),
    (r"\b(?:matching tiles|match three|swap tiles|gems? in one move)\b", "match-3", "Matching board and result"),
    (r"\b(?:wall run|wall-run)\b", "wall-run", "Runnable wall and safe landing"),
    (r"\b(?:hack\w*|console|terminal)\b", "hacking", "Reachable hacking panel"),
    (r"\b(?:pick a lock|lockpick\w*)\b", "lockpicking", "Locked door or container"),
    (r"\b(?:parkour|roof\w*|vault a)\b", "parkour", "Climbable approach and rooftop"),
    (r"\b(?:escort\w*|rescue\w*)\b", "escort-rescue", "Escort start, route and safe destination"),
    (r"\b(?:mystery|investigat\w*|case solved|solve a case)\b", "detective-evidence", "Investigation sites and deduction board"),
    (r"\b(?:golf|putt\w*|hole in one|par on)\b", "golf-swing", "Course, tee and qualifying hole"),
    (r"\b(?:perfect land\w*|kickflip|spin trick|land a flip)\b", "tricks", "Trick approach and valid landing"),
    (r"\b(?:rain|storm|weather)\b", "weather", "Eligible outdoor route and weather state"),
    (r"\b(?:dance|chart|hold note)\b", "rhythm-notes", "Song and input timing lane"),
    (r"\b(?:round|match)\b", "team-match", "Eligible match, round and its results"),
    (r"\b(?:defus\w+|plant (?:the |a )?(?:urn|bomb|charge|spike))\b", "objective-modes", "Plant-and-defuse objective site"),
    (r"\b(?:assists?|team.?mates?|team (?:win|match)|pass the ball)\b", "team-play", "Team match or cooperative encounter"),
    (r"\b(?:pistol round|round wins?|overtime|sidearms?|comeback win|last one alive)\b", "team-match", "Eligible match round and result screen"),
    (r"\b(?:rifles?|sidearms?|shots?|shoot\w*|pistols?|hit with a gun|headshots?|sniper|ammo|guns?)\b", "shooting", "Combat or target lane"),
    (r"\b(?:grenades?|barrels?|bombs?|blast|destruction|detonat\w+)\b", "explosives", "Encounter or destructible objective"),
    (r"\b(?:boss(?:es)?|guardian|tyrant|elite fight|final dragon)\b", "bosses", "Boss encounter"),
    (r"\b(?:parry|riposte)\b", "parry", "Encounter with a parryable attack"),
    (r"\b(?:melee|fists?|knife|punch|kick|backstab)\b", "melee-attack", "Close-range encounter"),
    (r"\b(?:death|deaths|damage|health|unhurt|without (?:being )?hit|without dying|without losing a life)\b", "hit-points", "Encounter or route where damage is tracked"),
    (r"\b(?:kill\w*|defeat\w*|enemies|hostiles|monster|knock out|down all)\b", "enemy-ai", "Enemy encounter"),
    (r"\b(?:spells?|mana|cast a|magic)\b", "magic-spells", "Spell-enabled encounter"),
    (r"\b(?:ultimate|abilit(?:y|ies)|cooldown|blind|flash)\b", "special-abilities", "Ability-enabled encounter"),
    (r"\b(?:stealth|undetected|hide|hidden from|evade|alarms?|without being seen)\b", "stealth", "Guarded route or hiding spot"),
    (r"\b(?:jump\w*|gap|take ?off)\b", "jumping", "Jump approach and landing"),
    (r"\b(?:climb\w*|ladder|ledge)\b", "climbing", "Climbable route or upper ledge"),
    (r"\b(?:glid\w+|feathers?)\b", "gliding", "Glide launch and landing area"),
    (r"\b(?:swim\w*|diving|underwater|dive)\b", "swimming", "Reachable water or submerged route"),
    (r"\b(?:keys?|locked door|unlock a gate)\b", "keys-and-doors", "Key pickup and its locked route"),
    (r"\b(?:switch|lever|push button)\b", "switches", "Switch and linked objective"),
    (r"\b(?:portal|gateway|second realm|final realm|teleport\w*)\b", "portals", "Gateway approach and destination"),
    (r"\b(?:secret|collect\w*|tokens?|medals?|gems?|stars?|coins?|pages?)\b", "collectibles", "Collectible route or secret branch"),
    (r"\b(?:treasure|chests?|rare (?:drop|item)|relics?)\b", "loot-containers", "Reward cache or loot encounter"),
    (r"\b(?:crafting (?:station|table)|workbench)\b", "crafting-stations", "Build site and crafting station"),
    (r"\b(?:craft\w*|recipes?)\b", "crafting", "Crafting interface or station"),
    (r"\b(?:tools? of each tier|tools? tier)\b", "tool-tiers", "Tool progression and crafting stations"),
    (r"\b(?:furnace|smelt\w*|ore into metal)\b", "smelting", "Furnace and ore supply"),
    (r"\b(?:mine|mining|underground|ore|logs?|trees?|dig\w*)\b", "mining", "Resource patch or mine"),
    (r"\b(?:torch\w*|lamp|light a dark)\b", "torches-light", "Dark route with a place to use light"),
    (r"\b(?:place blocks?|shelter|building|build a base|construct\w*)\b", "building", "Buildable plot or shelter site"),
    (r"\b(?:farm|crop|harvest|plant a seed)\b", "farming", "Farm plot and harvest station"),
    (r"\b(?:breed\w*|breed two)\b", "breeding-family", "Animal pen or breeding habitat"),
    (r"\b(?:tame|taming|creature your companion)\b", "taming", "Habitat with a tameable creature"),
    (r"\b(?:fish|fishing|a catch)\b", "fishing", "Fishing spot or shoreline"),
    (r"\b(?:cook\w*|meals?)\b", "cooking", "Cooking station and food supply"),
    (r"\b(?:eat\w*|hunger)\b", "hunger", "Food use during active play"),
    (r"\b(?:sleep|slept|bed)\b", "sleep", "Shelter with a usable bed"),
    (r"\b(?:first night|at dawn|survive .*night|night drive)\b", "day-night", "Play area with a day-to-night cycle"),
    (r"\b(?:shop\w*|buy\w*|purchase|merchant|vendors?)\b", "shops", "Shop, buy phase or merchant interface"),
    (r"\b(?:sell|trade|trading|barter)\b", "trading", "Trading post or vendor menu"),
    (r"\b(?:bank|gold|currency|credits?|money|profit|earnings|income)\b", "economy", "Earning activity and currency display"),
    (r"\b(?:talk\w*|convers\w+|meet .*resident|speak to|dialogue)\b", "dialogue", "NPC interaction or dialogue scene"),
    (r"\b(?:quest\w*|fetch task)\b", "quests", "Quest giver and required objective sites"),
    (r"\b(?:checkpoints?|save point|rest point|campfire)\b", "checkpoints", "Checkpoint or rest site"),
    (r"\b(?:document\w*|notes?|clue\w*|evidence|testimony)\b", "detective-evidence", "Clue location and investigation interface"),
    (r"\b(?:photo\w*|take a picture)\b", "photography", "Photo subject with a usable viewpoint"),
    (r"\b(?:level \d+|experience level|rank threshold|\bxp\b)\b", "xp-levels", "Progression screen and relevant experience activity"),
    (r"\b(?:upgrade\w*|top grade|improve a weapon)\b", "upgrades", "Upgrade station or loadout screen"),
    (r"\b(?:unlock\w*|each class|every character|use each fighter)\b", "unlockables", "Unlock objective and selection screen"),
    (r"\b(?:deck|curses?|draft a card)\b", "deck-building", "Deck management and encounter"),
    (r"\b(?:cards?|turn one|first turn)\b", "card-hand", "Card battle and hand"),
    (r"\b(?:strength|status|poison|freeze|stun|burn|status build-up)\b", "status-effects", "Encounter with the qualifying effect"),
    (r"\b(?:run|every elite type|daily seed|ascen\w+)\b", "procedural-runs", "Run path and result screen"),
    (r"\b(?:time limit|under (?:\d+|a set|ten|five|one)|speedrun|speed run|par time|against the clock)\b", "time-limit", "Timed segment and finish trigger"),
    (r"\b(?:laps?|races?|racing|finish line)\b", "racing-laps", "Race route, checkpoints and finish line"),
    (r"\b(?:drive|driving|steer|speed|park\w*)\b", "driving", "Driveable course or street"),
    (r"\b(?:boost|nitro|pads)\b", "boost", "Boost route or charging pad"),
    (r"\b(?:drift\w*)\b", "drifting", "Corner or open drift zone"),
    (r"\b(?:goal|score).*\b(?:ball|kickoff|team)\b|\b(?:kickoff|aerial|clean sheet)\b", "goals-scoring", "Scoring arena and goal mouth"),
    (r"\b(?:combo\w*|chain of|streak)\b", "combos", "Activity and combo tracking"),
    (r"\b(?:perfect|accuracy|full combo|missed (?:note|input)|chart|grade)\b", "rhythm-notes", "Eligible timing chart and result"),
    (r"\b(?:score|points|high score|record|best score)\b", "score", "Scored activity and results"),
    (r"\b(?:rubble|tetromino|rows? clear\w*|clear .*rows?|stacked|soft drop|four-row)\b", "falling-blocks", "Falling-block board"),
    (r"\b(?:word|guess\w*|grey tile|yellow tile|letter)\b", "word-puzzle", "Word puzzle board and results"),
    (r"\b(?:notes?|song|track|beat)\b", "rhythm-notes", "Song and timing lane"),
    (r"\b(?:difficulty|hard mode|top level|expert)\b", "difficulty", "Mode selection and eligible replay"),
    (r"\b(?:clear|complete|finish|beat)\b.*\b(?:stage|level|map|floor|chapter|episode|act|room|mission)\b", "level-clear", "Required objective and level result"),
    (r"\b(?:win|ending|finale|final room|exit|finish the game|first clear)\b", "reach-goal", "Objective, exit or result trigger"),
]
FEATURES = [(re.compile(pattern, re.I), mechanic, site) for pattern, mechanic, site in FEATURES]

# Terms identify planned sections where a generic rule could put a goal too early.
KEY_SECTIONS = {
    "teamfight_tactics": [
        (r"before the first neutral fight", "1", "Opening shop and deployment board"),
        (r"opening neutral fight", "1", "Opening combat hexes and reward drop"),
        (r"buy experience|5 interest", "2", "Shop or round payout panel"),
        (r"merge three|item components|trait breakpoint", "2", "Recruit bench and deployment board"),
        (r"shared draft", "2", "Shared draft ring and the next combat board"),
        (r"unlock a recruit", "2", "Unlock tracker and next shop"),
        (r"top four|first place", "3", "Final placement screen after elimination or victory"),
    ],
    "minecraft": [
        (r"final realm|final boss", "7", "Final realm arrival and boss arena"),
        (r"last gateway|key items", "5", "Mineshaft and stronghold access route"),
        (r"second realm|wake a gateway", "3", "Overworld portal and lower realm entry"),
        (r"depth underground|ore into metal", "2", "Deep mine and furnace work area"),
        (r"village|trade|crop|breed|companion", "eligible", "Overworld settlement, starter farm or animal habitat"),
        (r"tree|crafting station|night|torches|bed|shelter", "1", "Starting biome, resource patch and shelter"),
    ],
    "slay_the_spire": [
        (r"true ending|three keys|last boss", "4", "Key routes in earlier acts and the final Act 4 boss arena"),
        (r"first act", "1", "Act 1 boss room"),
        (r"win a run|win with|win without|win while|win using|daily run", "3", "Run path and Act 3 result"),
    ],
    "valorant": [
        (r"every map", "3", "Initial map and the other planned competitive map slots"),
        (r"each level|every kind of ability", "4", "Roster or difficulty selection and eligible bot matches"),
        (r"defus|urn", "2", "Active objective sites on either side of the first competitive map"),
        (r"credit", "2", "Buy-phase staging and match economy"),
        (r"pistol|overtime|match|round|shot|blind|knife|ultimate|down all", "2", "First eligible competitive map and round result"),
    ],
    "doom": [
        (r"secret map", "6", "Optional map entrance"),
        (r"first map", "1", "First base map and its exit switch"),
        (r"boss", "5", "Episode finale and boss arena"),
    ],
    "rocket_league": [
        (r"season", "4", "Season match arenas and season results"),
        (r"wall|ceiling", "3", "Arena sidewall or ceiling and the scoring goal"),
        (r"goal|kickoff|match|score|boost|pad|save|demoli", "3", "Standard arena and match results"),
    ],
    "a_short_hike": [
        (r"summit|reach the top", "6", "Summit and any qualifying approach from the lower island"),
        (r"fish|ball game|shell", "2", "Beach trail, shoreline fishing spot and play area"),
        (r"boat", "7", "Boat launch and marked course"),
        (r"hot spring", "5", "High ridge hot springs"),
    ],
}
MULTI_SITE = {
    "doom": [
        (r"secret map", "3", "Refinery's hidden exit"),
    ],
    "slay_the_spire": [
        (r"true ending|three keys", "eligible", "Key-bearing encounters, chest and rest-site routes in the earlier acts"),
    ],
    "valorant": [
        (r"every map", "2", "Initial competitive map and its result screen"),
    ],
    "minecraft": [
        (r"last gateway", "6", "Lower-realm route that supplies the final-gateway ingredients"),
    ],
}

GENRE_MECHANICS = {
    "pinball": ("pinball-flippers-bumpers", "Pinball table lanes, targets and score display"),
    "falling block": ("falling-blocks", "Falling-block board and result"),
    "word game": ("word-puzzle", "Word board and result"),
    "cozy game": ("interact-use", "Reachable activity station or object interaction"),
    "rts": ("unit-commands", "Eligible base, map objective and battle results"),
    "deckbuilder": ("card-hand", "Card hand, run encounter and result"),
    "card game": ("card-hand", "Card table and match result"),
    "rhythm": ("rhythm-notes", "Playable chart and result"),
    "dance game": ("rhythm-notes", "Dance chart and result"),
    "tactical shooter": ("team-match", "Eligible match map and round result"),
    "hero shooter": ("team-match", "Eligible match map and result"),
    "fighting": ("fighting-rounds", "Eligible bout and result"),
    "platform fighter": ("fighting-rounds", "Eligible bout and result"),
}
TITLE_FEATURES = {
    "unpacking": ("decorating", "Unpacking room, box or valid placement surface"),
    "wordle": ("word-puzzle", "Daily word puzzle board and results"),
    "minecraft": ("voxel-world", "Relevant overworld or realm objective"),
}
TITLE_EXTRA = {
    "teamfight_tactics": [
        (r"buy a unit|unlock a recruit", ("shops",)),
        (r"opening neutral fight", ("enemy-ai", "loot-drops")),
        (r"buy experience", ("xp-levels",)),
        (r"5 interest", ("economy",)),
        (r"merge three|trait breakpoint", ("upgrades",)),
        (r"shared draft", ("cursor-picking",)),
        (r"top four|first place", ("results-screen",)),
    ],
    "valorant": [
        (r"win .*round|win .*match|overtime|every map", ("team-match",)),
        (r"sidearms|pistol|wall shot|down all|kill", ("shooting",)),
        (r"blind|ultimate|abilit", ("special-abilities",)),
        (r"defuse|urn", ("objective-modes", "match-clock")),
        (r"credit", ("economy",)),
    ],
    "slay_the_spire": [
        (r"true ending", ("procedural-runs", "goal-gates", "card-hand", "bosses")),
        (r"boss.*(?:losing|health)", ("card-hand", "bosses", "hit-points")),
        (r"without ever resting", ("procedural-runs", "card-hand", "checkpoints")),
        (r"one card|one turn|first turn", ("card-hand", "turn-based")),
        (r"win a run|win with|win using|win while|win without|daily run", ("procedural-runs", "card-hand")),
    ],
    "minecraft": [
        (r"tool of each tier", ("crafting", "tool-tiers", "mining")),
        (r"final boss", ("bosses", "portals")),
        (r"first night", ("day-night", "night-monsters")),
        (r"last gateway", ("portals", "collectibles")),
    ],
    "doom": [
        (r"never|without|only", ("level-clear",)),
        (r"telefrag", ("teleport",)),
        (r"enemies fight", ("faction-infighting",)),
        (r"all three key", ("keys-and-doors",)),
    ],
    "wordle": [
        (r"streak|play \d+ puzzles", ("word-puzzle", "calendar-events")),
        (r"hard mode", ("word-puzzle", "difficulty")),
    ],
}

WORDS = re.compile(r"[a-z]+")
STOP = set("first second third clear finish win reach every all one two three after using before their your "
           "with from into through just room level section area mode match run game play route stage goal".split())
SESSION = re.compile(r"\b(?:in (?:a|one|the same) (?:round|match|run|game|fight)|without|in a row|under \d+|one turn)\b", re.I)
PROFILE = re.compile(r"\b(?:every|each|in total|streak|across runs|all (?:\d+ )?(?:maps|levels|areas|stages|chapters|missions|endings))\b", re.I)
OPENING = re.compile(r"^(?:the )?first\b|\b(?:first |level 1\b|stage 1\b|act 1\b)", re.I)
FINAL = re.compile(r"\b(?:final boss|final room|final level|finish the game|true ending|credits|last boss)\b", re.I)
HEADER = re.compile(r"^[ \t#>*-]*(?:(?:own|\d+(?:[-–]\d+)?)\s+)?\**achievements?\b[^:\n]*:", re.I | re.M)
NUMBERED = (
    re.compile(r"(?<![\w.,])([1-9]\d?)[.)][ \t]+(?=\S)"),
    re.compile(r"(?:^|;)\s*([1-9]\d?)\s+(?=\D)"),
    re.compile(r"(?<![\w.,])([1-9]\d?)[ \t]+(?=[A-Z])"),
)


def clean(text):
    return " ".join(text.replace("**", "").replace("`", "").split()).strip(" .;*")


def split_inline(text, key):
    # A comma in 10,000 or (5, 10, 20) belongs to the condition.
    separators = ";" if ";" in re.sub(r"\([^)]*\)", "", text) else ","
    if separators == "," and key in {"flappy_bird", "super_mario_galaxy"}:
        return re.split(r",(?![^()]*\))(?!\d)", text)
    rx = r";(?![^()]*\))" if separators == ";" else r",(?![^()]*\))(?!\s*\d)"
    return re.split(rx, text)


def source_rows(source, key=""):
    body = section(source, 6).strip()
    heading = HEADER.search(body)
    if heading:
        body = body[heading.end():].strip(" \n*")
    else:
        # Three older descriptions start the section's list directly at 1.
        first = re.search(r"^\s*1\.\s+", body, re.M)
        if first:
            body = body[first.start():].strip()
    body = re.split(r"\n\s*\n", body, maxsplit=1)[0]
    for pattern in NUMBERED:
        numbered = list(pattern.finditer(body))
        if not numbered or numbered[0][1] != "1":
            continue
        starts = []
        for marker in numbered:
            if int(marker[1]) == len(starts) + 1:
                starts.append(marker)
        if len(starts) > 1:
            return [clean(body[match.end():starts[i+1].start() if i+1 < len(starts) else len(body)])
                    for i, match in enumerate(starts)]
    bullets = re.findall(r"^[ \t]*[-*]\s+(.*(?:\n[ \t]+(?![-*])[^\n]+)*)", body, re.M)
    rows = [clean(item) for item in (bullets or split_inline(body, key)) if clean(item)]
    if key == "flappy_bird":
        rows = [f"Score {row} points" if row.isdigit() else "Score 40 points (platinum)" if row == "40 (platinum)" else row
                for row in rows]
    return rows


def keywords(text):
    return {word.rstrip("s") for word in WORDS.findall(text.lower()) if len(word) > 2 and word not in STOP}


def location(key, condition, rows, place, whole):
    sites = [{"section": sid, "site": site} for pattern, sid, site in MULTI_SITE.get(key, ())
             if re.search(pattern, condition, re.I)]
    for pattern, sid, site in KEY_SECTIONS.get(key, ()):
        if re.search(pattern, condition, re.I):
            return sites + [{"section": sid, "site": site}]
    if whole and re.search(r"\b(?:each|every|all (?:\d+ )?)\s*(?:map|area|stage|level|chapter|mission)s?\b", condition, re.I):
        return [{"section": row["id"], "site": place} for row in rows]
    if FINAL.search(condition):
        return [{"section": rows[-1]["id"], "site": place}]
    if OPENING.search(condition) and not whole:
        return [{"section": rows[0]["id"], "site": place}]
    matches = [(len(keywords(condition) & keywords(row["section"])), row["id"]) for row in rows]
    best = max(score for score, _ in matches)
    if best:
        return [{"section": sid, "site": place} for score, sid in matches if score == best]
    return [{"section": "eligible" if len(rows) > 1 else rows[0]["id"], "site": place}]


def plan_row(key, genre, index, text, rows, title_ids, catalogue):
    focus = keywords(text)
    specific = [m for m in title_ids if (words := keywords(m)) and words <= focus]
    hits = [(m, site) for rx, m, site in FEATURES if rx.search(text)]
    default = TITLE_FEATURES.get(key, GENRE_MECHANICS.get(genre))
    if default and (genre in {"pinball", "falling block", "word game"} or key in {"wordle", "unpacking"}):
        invalid = {"shooting", "economy", "word-puzzle", "keys-and-doors", "sleep", "mining", "combos"}
        hits = [(m, site) for m, site in hits if m not in invalid or m == default[0] or m in title_ids]
        hits.insert(0, default)
    available_hits = [(m, site) for m, site in hits if m in title_ids]
    # Prefer the title's implemented vocabulary. An unmatched feature stays a dependency to review.
    substantive = [(m, site) for m, site in hits if m not in {"level-clear", "reach-goal"}]
    place = (substantive or hits or [default or (None, "Core play area or mode result")])[0][1]
    extras = [m for pattern, needs in TITLE_EXTRA.get(key, ()) if re.search(pattern, text, re.I) for m in needs]
    mechanic_ids = list(dict.fromkeys(extras + specific + [m for m, _ in available_hits]))
    if default and not mechanic_ids:
        mechanic_ids.append(default[0])
    missing = [m for m in mechanic_ids if m not in title_ids]
    if not mechanic_ids and hits:
        inferred = hits[0][0]
        mechanic_ids.append(inferred)
        missing.append(inferred)
    if not mechanic_ids:
        minimum = next((m for m in title_ids if m in {
            "word-puzzle", "card-hand", "grid-tactics", "rhythm-notes", "interact-use", "ball-physics", "match-3",
            "falling-blocks", "door-open", "driving", "shooting", "jumping", "walking", "turn-based",
            "fighting-rounds", "team-match", "objectives", "race-track", "board-movement", "reach-goal",
        }), "interact-use")
        mechanic_ids.append(minimum)
        if minimum not in title_ids:
            missing.append(minimum)
    if not all(m in catalogue for m in mechanic_ids):
        raise ValueError(f"{key} contains an unknown mechanic")
    whole = bool(PROFILE.search(text) and not SESSION.search(text))
    row = {
        "id": f"goal-{index:02}",
        "condition": text,
        "locations": location(key, text, rows, place, whole),
        "mechanics": mechanic_ids,
        "scope": "profile" if whole else "attempt" if SESSION.search(text) else "objective",
    }
    if missing or not hits and not specific:
        row["review_mechanics"] = missing or mechanic_ids
    if re.search(r"\b(?:[Nn]|a set number|a given|a short time|a set time|a threshold|a large amount)\b", text):
        row["needs_target"] = True
    return row


def generate():
    titles = json.loads((LIBRARY / "titles.json").read_text(encoding="utf-8"))["titles"]
    catalogue = {m["id"] for m in json.loads((LIBRARY / "mechanics.json").read_text(encoding="utf-8"))["mechanics"]}
    rules = json.loads((LIBRARY / "achievement_rules.json").read_text(encoding="utf-8"))["rules"]
    if len({rule["id"] for rule in rules}) != len(rules) or any(
        not rule["condition"] or not rule["site"] or not rule["mechanics"]
        or not set(rule["mechanics"]) <= catalogue
        or rule["tier"] not in {"intro", "mastery", "completion"} for rule in rules
    ):
        raise ValueError("Invalid new-game achievement rule")
    requirements = json.loads((LIBRARY / "title_mechanic_requirements.json").read_text(encoding="utf-8"))["titles"]
    queue = {t["slug"]: t for t in json.loads((LIBRARY / "titles" / "queue.json").read_text(encoding="utf-8"))}
    data = load_playtimes()
    published = json.loads(OUTPUT.read_text(encoding="utf-8"))["titles"] if OUTPUT.is_file() else {}
    plans = {}
    for key, title in sorted(titles.items()):
        source = LIBRARY / "titles" / "games" / f"{key}.md"
        conditions = source_rows(source.read_text(encoding="utf-8"), key) if source.is_file() else []
        if len(conditions) < 5:
            if key in published:
                plans[key] = published[key]
            else:
                print(f"{key}: skipped, breakdown has {len(conditions)} achievement conditions and no published plan")
            continue
        mechanics = list(dict.fromkeys(title["mechanics"] + [
            row["catalogue_id"] for row in requirements[key]["mechanics"] if row.get("catalogue_id") in catalogue
        ]))
        sections = data["titles"][key]["sections"][:-1]
        entries = [plan_row(key, queue[key]["genre"], i, text, sections, mechanics, catalogue)
                   for i, text in enumerate(conditions, 1)]
        if any(not item["locations"] or not item["condition"] for item in entries):
            raise ValueError(f"{key}: achievement missing a condition or location")
        if not {location["section"] for item in entries for location in item["locations"]} <= {
            "eligible", *(s["id"] for s in sections)
        }:
            raise ValueError(f"{key}: achievement points to an unknown section")
        plans[key] = {"title": queue[key]["title"], "source": source.relative_to(LIBRARY.parent).as_posix(), "achievements": entries}
    return {
        "schema": 1,
        "titles": plans,
        "maps": {key: row["parent"] for key, row in data["maps"].items()},
    }


@lru_cache(maxsize=4)
def _read(path, modified):
    return json.loads(path.read_text(encoding="utf-8"))


def read(library=LIBRARY):
    path = Path(library) / OUTPUT.name
    if not path.is_file():
        path = OUTPUT
    return _read(path, path.stat().st_mtime_ns)


def lookup(key, library=LIBRARY):
    data = read(library)
    return data["titles"][data["maps"].get(key, key)]


def render(data):
    lines = ["# Ore achievement plans by title", "",
             "For published achievements and unlock conditions, see the "
             "[source achievement catalogue](../source_achievements.json).", "",
             "Locations use the section IDs in the [play-time catalogue](PLAYTIME_TARGETS.md). "
             "Eligible means any section with the listed site and mechanics. "
             "These goals are planned. See the [generation rules](ACHIEVEMENT_WORKFLOW.md) for how to bind and prove them.", "",
             "The [standalone tactical maps](PLAYTIME_TARGETS.md#standalone-tactical-maps) share the [VALORANT checklist](#valorant).", ""]
    for key, title in data["titles"].items():
        source = Path(title["source"])
        lines += [f'<a id="{key}"></a>', f"## {title['title']}", "",
                  f"[Source breakdown]({source.parent.name}/{source.name}) · [Play time](PLAYTIME_TARGETS.md#{key})", "",
                  "| Condition | Locations | Mechanics | Scope |",
                  "| --- | --- | --- | --- |"]
        for goal in title["achievements"]:
            sites = "; ".join(f"{site['section']} · {site['site']}" for site in goal["locations"])
            mechanics = ", ".join(f"`{x}`" for x in goal["mechanics"])
            scope = goal["scope"]
            if goal.get("review_mechanics"):
                scope += " · review mechanics"
            if goal.get("needs_target"):
                scope += " · set threshold"
            cells = (goal["condition"], sites, mechanics, scope)
            lines.append("| " + " | ".join(cell.replace("|", r"\|") for cell in cells) + " |")
        lines.append("")
    return "\n".join(lines)


def publish(data):
    lines = [f"    {json.dumps(key)}: {{\n      \"title\": {json.dumps(plan['title'], ensure_ascii=False)},\n"
             f"      \"source\": {json.dumps(plan['source'])},\n"
             '      "achievements": [\n' + ",\n".join(
                 "        " + json.dumps(row, ensure_ascii=False) for row in plan["achievements"]
             ) + "\n      ]\n    }" for key, plan in data["titles"].items()]
    return ('{\n  "schema": 1,\n  "titles": {\n' + ",\n".join(lines) + "\n  },\n  \"maps\": "
            + json.dumps(data["maps"]) + "\n}\n").encode("utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    data = generate()
    targets = ((OUTPUT, publish(data)), (LIBRARY / "titles" / "ACHIEVEMENT_PLANS.md", render(data).encode("utf-8")))
    for path, contents in targets:
        if args.check:
            if not path.is_file() or path.read_bytes() != contents:
                parser.error(f"{path.name} needs regeneration")
        else:
            path.write_bytes(contents)
    count = sum(len(title["achievements"]) for title in data["titles"].values())
    print(f"{count:,} goals across {len(data['titles'])} titles and {len(data['maps'])} shared map references.")


if __name__ == "__main__":
    main()
