"""library/titles.json: the known titles stage one plans from (owner decision 8), made by script from what is already filed.

    python tools/make_titles.py            writes library/titles.json, prints one line of counts

One entry per breakdown (library/titles/games/*.md, review/*.md for the rest), keyed by its file stem.
Files named *_source.md are source-study notes and are excluded from the planning catalogue.
  keys          prompt words that name it: the stem, the breakdown's heading name, and a genres.json alias that starts
                only this title's name ("red dead" -> red dead redemption); never shown on screen
  mechanics     mechanic ids, catalogue order: library/titles/mechanics_needed.json (which game needs which mechanic)
                plus every catalogue mechanic whose words its sections 1-2 use
  archetype     its layout archetype (library/layouts/archetypes.json); layout / level: res:// paths of its layout
                and its converted walking-sim level ("" when there is none)
  count         {"n", "of"} when the breakdown's section 4 states a level or area count
  achievements  achievement kinds (the table "kinds" below, derived from the mechanics through "kind_of")
  models        new models the breakdown's own replacement column asks for (our names only)
The tables "kinds" (kind -> the stats pointer engine/game/achievements.cpp reads), "kind_of" (mechanic -> kinds) and
"ui_of" (mechanic -> the HUD widget it needs) are written beside them so the engine plans with the same rules.
Nothing from a breakdown's original-game columns is copied. Stdlib only.
The separate aliases table maps whole prompts to catalogue entries, with shared aliases
assigned to the most popular matching title in library/titles/aliases.json.
"""
import glob
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIB = os.path.join(ROOT, "library")
OUT = os.path.join(LIB, "titles.json")

KINDS = {"killed": "/killed", "boss_down": "/ev/boss_down", "collected": "/ev/use", "got": "/ev/got", "seen": "/ev/see", "wins": "/wins",
         "level_clear": "/ev/level", "level_up": "/level", "discoveries": "/discoveries", "biome": "/ev/biome", "crafted": "/crafted",
         "mined": "/mined", "placed": "/placed", "tamed": "/tamed", "eaten": "/eaten", "slept": "/slept", "shot": "/shot",
         "bought": "/ev/bought", "money": "/money", "laps": "/ev/lap", "talked": "/ev/talk", "caught": "/ev/caught", "cards": "/ev/card_played"}
_K = {
    "killed": "melee-attack shooting walking-sim-combat enemy-ai enemy-waves stomp-enemies projectiles explosives magic-spells throwing "
              "vehicle-combat twin-stick-aim auto-fire bullet-patterns special-abilities combos stealth-takedown",
    "boss_down": "bosses boss-phases",
    "collected": "pickups collectibles loot-containers treasure-maps",
    "got": "loot-drops inventory loot-rarity",
    "seen": "things-worth-a-look photography",
    "wins": "reach-goal goal-gates race-ai racing-laps pvp-arena team-match fighting-rounds objective-modes bot-opponents time-trial goals-scoring",
    "level_clear": "level-based level-clear level-select room-graph",
    "level_up": "xp-levels skill-tree",
    "discoveries": "open-world interconnected-map hub-world overworld-map fast-travel map-screen",
    "biome": "biomes",
    "crafted": "crafting crafting-stations smelting cooking",
    "mined": "mining tool-tiers",
    "placed": "block-placing building base-building grid-build decorating",
    "tamed": "taming pets monster-collecting",
    "eaten": "hunger",
    "slept": "sleep",
    "shot": "shooting",
    "bought": "shops trading",
    "money": "economy clicker idle-income prestige",
    "laps": "racing-laps",
    "talked": "dialogue dialogue-choices relationships",
    "caught": "fishing",
    "cards": "card-hand deck-building",
}
KIND_OF = {}
for kind, ids in _K.items():
    for i in ids.split():
        KIND_OF.setdefault(i, []).append(kind)
_U = [("hit-points health-bar", "bar", "HEALTH"), ("stamina", "bar", "STAMINA"), ("armour energy-shield", "bar", "SHIELD"),
      ("ammo ammo-counter", "counter", "AMMO"), ("score score-counter", "counter", "SCORE"), ("lives", "icons", "LIVES"),
      ("time-limit match-clock time-trial", "timer", "TIME"), ("xp-levels", "bar", "XP"), ("hunger", "bar", "FOOD"), ("thirst", "bar", "WATER"),
      ("oxygen", "bar", "AIR"), ("temperature body-temperature", "bar", "WARMTH"), ("sanity", "bar", "NERVE"),
      ("economy shops clicker idle-income trading", "counter", "MONEY"), ("racing-laps", "counter", "LAP"), ("boost", "bar", "BOOST"),
      ("torch-battery", "bar", "BATTERY"), ("overheat-lockout", "bar", "HEAT"), ("collectibles", "counter", "FOUND"),
      ("crosshair minimap compass radar objective-marker waypoint damage-numbers area-names hotbar", "own", "")]
UI_OF = {i: {"kind": k, "label": label or i.replace("-", " ").upper()} for ids, k, label in _U for i in ids.split()}
UNITS = "levels|stages|missions|maps|areas|chapters|worlds|zones|acts|floors|courses|tracks|cases|days|rooms|regions|islands|dungeons|episodes|arenas|cities|puzzles|nights|rounds"


def kinds_of(ids, level):
    """The achievement kinds a mechanic list earns; a planned level's goal is a win (Mech::skeleton, the same rule)."""
    out = list(dict.fromkeys(k for i in ids for k in KIND_OF.get(i, [])))
    return out + ["wins"] if (level or not out) and "wins" not in out else out


def tokens(text):
    """Mech::_tokens (engine/core/mechanics.cpp): lower case, apostrophes dropped, anything else not a-z0-9 a space."""
    return " ".join(re.sub(r"[^a-z0-9]", " ", text.lower().replace("'", "").replace("’", "")).split())


def prompt_aliases(titles):
    with open(os.path.join(LIB, "titles", "aliases.json"), encoding="utf-8") as source:
        curated = json.load(source)
    exact = {key for entry in titles.values() for key in entry["keys"]}
    aliases = {}
    for key, stem in curated.items():
        if not key or key != tokens(key) or stem not in titles:
            raise ValueError("Invalid title alias %r -> %r" % (key, stem))
        if key not in exact:
            aliases[key] = stem
    return aliases


def heading(text):
    first = text.split("\n", 1)[0].lstrip("# ").strip()
    first = re.sub(r"^(title |template )?breakdown:\s*", "", first, flags=re.I)
    return tokens(re.split(r"\s\(|:\s*template breakdown", first)[0])


def section(text, n):
    m = re.search(r"^## %d\..*?$(.*?)(?=^## \d|\Z)" % n, text, re.M | re.S)
    return m.group(1) if m else ""


def count(text):
    for line in section(text, 4).splitlines():
        if re.match(r"^- \**counts?\b", line, re.I):
            m = re.search(r"\b(\d+)\s+(%s)\b" % UNITS, line, re.I)
            if m:
                return {"n": int(m.group(1)), "of": m.group(2).lower()}
    return None


def models(text):
    out = []
    for line in text.splitlines():
        if not line.startswith("|") or line.count("|") < 4:
            continue
        cell = line.rstrip().rstrip("|").split("|")[-1]
        if "new model" not in cell.lower():
            continue
        name = re.search(r"\*\*([^*]+)\*\*", cell)
        what = re.search(r"new models?:\s*([^);\]]+)", cell, re.I)
        m = ": ".join(x.strip() for x in (name.group(1) if name else "", what.group(1) if what else "") if x.strip())
        if m and m not in out:
            out.append(m[:80])
    return out[:12]


def main():
    files = {}
    for directory in ("review", "games"):  # games/ wins when both have a breakdown
        for path in glob.glob(os.path.join(LIB, "titles", directory, "*.md")):
            stem = os.path.splitext(os.path.basename(path))[0]
            if not stem.endswith("_source"):
                files[stem] = path
    needed = json.load(open(os.path.join(LIB, "titles", "mechanics_needed.json"), encoding="utf-8"))
    catalogue = json.load(open(os.path.join(LIB, "mechanics.json"), encoding="utf-8"))["mechanics"]
    known = {m["id"] for m in catalogue}
    words = [(m["id"], {" %s " % w for w in map(tokens, [m["id"].replace("-", " "), m["name"]] + m.get("words", [])) if w}) for m in catalogue]
    arche = json.load(open(os.path.join(LIB, "layouts", "archetypes.json"), encoding="utf-8"))
    arche_of = {s: a for a, stems in arche.items() if isinstance(stems, list) for s in stems}
    aliases = [tokens(a["word"]) for a in json.load(open(os.path.join(LIB, "genres.json"), encoding="utf-8"))["aliases"]]
    mechs = {}
    for m in needed:
        if m["id"] in known:
            for s in m.get("slugs", []):
                mechs.setdefault(s, []).append(m["id"])
    titles = {}
    for stem, f in sorted(files.items()):
        text = open(f, encoding="utf-8").read()
        keys = [k for k in dict.fromkeys([tokens(stem.replace("_", " ")), heading(text)]) if k]
        said = " %s " % tokens(section(text, 1) + " " + section(text, 2))  # the core idea and the mechanics list, in the catalogue's words
        ids = [i for i, ws in words if i in mechs.get(stem, []) or any(w in said for w in ws)]
        rel = lambda sub: "res://library/layouts/%s/%s.json" % (sub, stem) if os.path.exists(os.path.join(LIB, "layouts", sub, stem + ".json")) else ""
        e = {"keys": keys, "mechanics": ids, "archetype": arche_of.get(stem, ""), "layout": rel("games"), "level": rel("levels"), "achievements": kinds_of(ids, rel("levels"))}
        c = count(text)
        if c:
            e["count"] = c
        mo = [m for m in models(text) if not any(re.search(r"(?<![a-z0-9])%s(?![a-z0-9])" % re.escape(a), tokens(m)) for a in aliases if len(a) >= 4)]  # no game's name
        if mo:
            e["models"] = mo
        titles[stem] = e
    for a in aliases:  # an alias that starts exactly one title's name names that title
        if len(a) < 4:
            continue
        hit = [s for s, e in titles.items() if any(k == a or k.startswith(a + " ") for k in e["keys"])]
        if len(hit) == 1 and a not in titles[hit[0]]["keys"]:
            titles[hit[0]]["keys"].append(a)
    data = {"_about": "Known titles for stage one (tools/make_titles.py; owner decision 8): mechanic ids, layout style, achievement kinds; never shown on screen.",
            "aliases": prompt_aliases(titles), "kinds": KINDS, "kind_of": KIND_OF, "ui_of": UI_OF, "titles": titles}
    tmp = OUT + ".tmp"
    with open(tmp, "w", encoding="utf-8") as fh:
        json.dump(data, fh, indent=1, sort_keys=True)
    os.replace(tmp, OUT)
    print("titles %d, with a level %d, with a count %d, with mechanics %d" % (len(titles), sum(1 for e in titles.values() if e["level"]),
                                                                           sum(1 for e in titles.values() if "count" in e), sum(1 for e in titles.values() if e["mechanics"])))


if __name__ == "__main__":
    main()
