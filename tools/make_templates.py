"""Game templates: one small machine-made file per game breakdown, so a prompt can become something playable fast.

    python tools/make_templates.py      writes library/titles/templates/<slug>.json, INDEX.json and README.md,
                                        plus library/titles/mechanics_needed.json, mechanics_unmatched.jsonl and
                                        MECHANICS_NEEDED.md (every mechanic line of every breakdown, matched or not)
Reads the breakdowns (library/titles/games), the tags, mechanics.json and WHAT_WE_HAVE.md at run time, so a
rerun after more bases merge updates every template. No model reads the games: all matching is word rules.
STREAM_LIBRARY overrides the library folder (as tools/game_plan.py). Stdlib only, deterministic.
"""
import collections
import difflib
import functools
import glob
import json
import os
import re
import statistics
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARY = os.environ.get("STREAM_LIBRARY") or os.path.join(ROOT, "library")
TITLES = os.path.join(LIBRARY, "titles")
OUT = os.path.join(TITLES, "templates")
MATCH = 0.75  # a phrase at or above this similarity to a catalogue name is that mechanic

STOP = set("a an the of and or to in on at by for with from its it is as into up off one two all any each per "
           "their his her your our that this be are no not only than then".split())
GENERIC = set("level mode system option setting rule type kind count screen basic play player".split())
# Human multiplayer words: the owner's rule is that every other seat is the auto-player, so these lines are dropped.
HUMAN = re.compile(r"multiplayer|co-?op|online|matchmak|pvp|two.player|2.player|four.player|split.screen|hot.?seat|"
                   r"second player|other players|versus mode|lobby|netcode|leaderboard", re.I)
SPACES = {  # keyword weights per kind of playable area (section 4 + core idea text)
    "endless world": r"endless|infinite|procedural(ly)? generat|generated world|seeded world|never ends",
    "open map": r"open world|open map|seamless|one big (world|map|island)|explore freely|free roam|overworld|continent",
    "fixed map": r"one map|single map|\bmaps?\b|one town|one city|one island|one valley|hand-?made world|board",
    "staged course": r"\bstages?\b|\btracks?\b|\bcourses?\b|\blevels?\b|\bworlds? \d|linear|\bacts?\b|missions? in order",
    "arena": r"\barenas?\b|\bcourts?\b|\bpitch\b|\bring\b|\bfield\b|single screen|one screen|\bstadium",
    "run of rooms": r"\brooms?\b|\bfloors?\b|dungeon|\bruns?\b|roguelike|permadeath",
    "screen only": r"\bmenus?\b|\bcards?\b|\bpanels?\b|no world|no avatar|text only|\bgrid\b|puzzle board|spreadsheet",
}
SPACE_BASES = {"endless world": [], "open map": ["vehicle_mover", "flight_mover"],
               "fixed map": ["strategy_base", "grid_build_mode", "management_economy", "npc_life_sim", "tower_defence"],
               "staged course": ["forced_scroll_stage", "platformer_movement", "race_manager_ai", "side_view_mode"],
               "arena": ["versus_fighting_core", "ball_sport_team_ai", "match_shell_teams_rounds", "rigid_body_and_ball_physics"],
               "run of rooms": ["roguelike_run"],
               "screen only": ["ui_hud_and_screen_mode", "card_deck_engine", "grid_board_puzzle", "rhythm_chart_engine",
                               "turn_based_battle_loop"]}
SPACE_MECH = {"endless world": "endless-world", "open map": "open-world", "arena": "arena", "run of rooms": "room-graph"}
CURSOR_BASES = {"cursor_world_picking", "strategy_base", "grid_build_mode", "grid_board_puzzle", "card_deck_engine",
                "grid_tactics", "tower_defence", "management_economy", "ui_hud_and_screen_mode"}


def load(name):
    return json.load(open(os.path.join(LIBRARY, name), encoding="utf-8"))


def words(s):
    """Normalised tokens: lower case, no stop words, crude singular (plurals and case count as one phrase)."""
    out = []
    for w in re.findall(r"[a-z0-9]+", s.lower()):
        if w in STOP:
            continue
        if len(w) > 3 and w.endswith("ies"):
            w = w[:-3] + "y"
        elif len(w) > 3 and w.endswith("s") and not w.endswith("ss"):
            w = w[:-1]
        out.append(w)
    return out


@functools.lru_cache(maxsize=None)
def alike(w, v):
    s, l = sorted((w, v), key=len)
    if len(s) >= 3 and l in (s + "ing", s + s[-1] + "ing", s + "ed", s + "er", s[:-1] + "ing"):
        return True  # run / running, swim / swimming, dodge / dodging
    return len(s) >= 6 and len(l) - len(s) <= 1 and w[:2] == v[:2] and difflib.SequenceMatcher(None, w, v).ratio() >= 0.9


def similarity(a, b):
    """a, b token lists. Equal sets 1.0; a holds every word of a two-word-or-longer b 0.85; else Jaccard or spelling."""
    sa, sb = set(a), set(b)
    if not sa or not sb:
        return 0.0
    if sa == sb:
        return 1.0
    if len(sb) >= 2 and sb <= sa:
        return 0.85
    if len(sb) == 1 and len(a) == 2 and (a[-1] in sb or alike(a[-1], b[0])):
        return 0.75  # head noun: "Limited ammo" is ammo, "Low oxygen" is oxygen
    # Soft Jaccard: two words are one when equal, one starts the other (run/running) or spelt alike (0.85+);
    # whole-phrase spelling would join walk/wall.
    same = sum(1 for w in sa if w in sb or any(alike(w, v) for v in sb))
    return round(min(same, len(sb)) / (len(sa) + len(sb) - min(same, len(sb))), 3)


def merge(a, b):
    """The keyword builder's rule: objects merge, lists join, other values replace."""
    for k, v in b.items():
        if isinstance(v, dict) and isinstance(a.get(k), dict):
            merge(a[k], v)
        elif isinstance(v, list) and isinstance(a.get(k), list):
            a[k] = a[k] + v
        else:
            a[k] = json.loads(json.dumps(v))
    return a


def sections(text):
    out, cur = {}, None
    for line in text.splitlines():
        m = re.match(r"##\s+(\d+)\.", line)
        if m:
            cur = int(m.group(1))
            out[cur] = []
        elif cur is not None:
            out[cur].append(line)
    return out


def table_rows(lines):
    rows = []
    for l in lines:
        if l.strip().startswith("|") and not re.match(r"\s*\|[\s:|-]+\|\s*$", l):
            rows.append([c.strip() for c in l.strip().strip("|").split("|")])
    return rows[1:] if rows else rows  # first row is the header


class Catalogue:
    def __init__(self):
        self.mech = load("mechanics.json")["mechanics"]
        self.by_id = {m["id"]: m for m in self.mech}
        self.cache = {}
        self.phrases = []  # (tokens, id)
        for m in self.mech:
            for p in [m["id"].replace("-", " "), m["name"]] + m.get("words", []):
                t = words(re.sub(r"\(.*?\)", "", p))
                if set(t) - GENERIC:  # "levels" or "two player" alone would match every such phrase
                    self.phrases.append((t, m["id"]))
        wwh = open(os.path.join(TITLES, "WHAT_WE_HAVE.md"), encoding="utf-8").read()
        self.models = {}  # model name -> look tokens
        part = wwh.split("## Finished creature and prop models by kind", 1)[-1]
        for name, look in re.findall(r"`([a-z0-9_]+)` ([a-z0-9 ,'-]+?)(?: \[[a-z]+\])? \d+(?:;|$)", part, re.M):
            self.models[name] = set(words(look)) | set(words(name.replace("_", " ")))
        self.bases = {}
        self.mech_base = {}
        rows = [l for l in wwh.splitlines() if l.startswith("|")]
        for b in (b for b in json.load(open(os.path.join(LIBRARY, "genres.json"), encoding="utf-8"))["bases"] if "genre" not in b):  # the mechanic-system bases
            bid = b["id"]
            rx = re.compile(r"base `?%s\b" % re.escape(bid))
            row = next((r for r in rows if rx.search(r.split("|")[1])), None)
            ids = [i for i in re.findall(r"`([a-z0-9-]+)`", row.split("|")[1])] if row else []
            ids = [i for i in ids if i in self.by_id]
            ids += [m["id"] for m in self.mech if rx.search(m.get("notes", "") + " " + m["where"]) and m["id"] not in ids]
            keys = []
            for i in ids:
                keys += re.findall(r'record "([a-z_]+)"', self.by_id[i]["where"])
            if row and not keys:
                keys = re.findall(r'record\'s `"([a-z_]+)"`', row)
            if not keys:
                for i in ids:
                    for rec in self.by_id[i].get("record", {}).values():
                        keys += list(rec)
            for i in ids:
                self.mech_base.setdefault(i, bid)
            if not row and not ids:
                state = "not built"
            elif row and ids and all(self.by_id[i]["status"] == "done" for i in ids):
                state = "done"
            else:
                state = "built untested"
            self.bases[bid] = {"record_key": keys[0] if keys else None, "state": state, "mechanics": ids}

    def match(self, tokens):
        key = tuple(tokens)
        if key not in self.cache:
            self.cache[key] = self._match(tokens)
        return self.cache[key]

    def _match(self, tokens):
        tokens = [t for t in tokens if t not in GENERIC] or tokens  # "Difficulty levels" is difficulty
        best, bid = 0.0, None
        for t, i in self.phrases:
            s = similarity(tokens, t)
            if s > best:
                best, bid = s, i
        return bid, best


def parse(path, cat, tags):
    text = open(path, encoding="utf-8").read()
    slug = os.path.splitext(os.path.basename(path))[0]
    first = text.splitlines()[0]
    title = re.sub(r"^#\s*Breakdown:\s*", "", first).split(" (")[0].strip()
    sec = sections(text)
    core = " ".join(l.strip() for l in sec.get(1, []) if l.strip())
    layout = " ".join(sec.get(4, []))
    s8 = sec.get(8, [])
    head8 = " ".join(s8[:4])
    genre = "Block sandbox" if re.search(r"block sandbox", head8, re.I) and (
        not re.search(r"walking sim", head8, re.I) or head8.lower().find("block sandbox") < head8.lower().find("walking sim")) \
        and not re.search(r"block sandbox (does not|doesn't|cannot|is not)", head8, re.I) else "Walking sim"
    t = tags.get(slug, {})
    base_ids = list(t.get("needs", []))

    # Mechanics: every "- **name**: text" bullet of section 2, its group heading kept for playable_minimum.
    found, unmatched, ai_seats, group, order = {}, [], [], "", 0
    for line in sec.get(2, []):
        h = (re.match(r"\s*\*\*([^*]+)\*\*\s*$", line) or re.match(r"\s*([A-Z][A-Za-z ,/&-]{2,40})\s*$", line)
             or re.match(r"\s*#{3,}\s*(.+)$", line))
        if h:
            group = h.group(1).lower()
            continue
        # Three shapes: "- **name**: text", "- name: text" (short name), "| n | name | text |" tables.
        m = (re.match(r"\s*(?:[-*]|\d+\.)\s+\*\*([^*]+)\*\*:?\s*(.*)", line) or re.match(r"\s*[-*]\s+([^:*|]{2,50}):\s+(.*)", line)
             or re.match(r"\s*\|\s*[A-Z]?\d+\s*\|\s*([^|]+?)\s*\|\s*(.*)", line))
        if not m:
            continue
        name, rest = re.sub(r"^[A-Z]{1,2}\d+\s+", "", m.group(1).strip(" :*")), m.group(2)
        if re.match(r"(no|not|without)\b", name, re.I):  # "No jump, dash or roll" names what the game lacks
            continue
        if HUMAN.search(name):
            ai_seats.append(name)
            continue
        order += 1
        ids = [i for i in re.findall(r"`([a-z0-9-]+)`", rest) if i in cat.by_id]
        mid, score = cat.match(words(re.sub(r"\(.*?\)", "", name)))
        if score >= MATCH:
            ids.insert(0, mid)
        elif re.search(r",|\band\b|/", name):  # "Walk, sprint, jump": each part on its own
            for part in re.split(r",|\band\b|/", re.sub(r"\(.*?\)", "", name)):
                pid, ps = cat.match(words(part))
                if ps >= MATCH and pid not in ids:
                    ids.append(pid)
        for i in ids:
            found.setdefault(i, {"id": i, "status": cat.by_id[i]["status"], "from": name, "score": score if i == mid else 1.0,
                                 "group": group, "order": order})
        if not ids:
            unmatched.append({"phrase": name, "game": slug, "section": "2. Mechanics" + (" / " + group if group else ""),
                              "nearest": mid, "similarity": score})
    # Section 8 rows scored 80+ that name a catalogue id: the writer already says it is that mechanic.
    for r in table_rows(s8):
        if len(r) >= 3 and re.match(r"\d+$", r[2] or "") and int(r[2]) >= 80:
            for i in re.findall(r"`([a-z0-9-]+)`", r[1]):
                if i in cat.by_id and i not in found:
                    order += 1
                    found[i] = {"id": i, "status": cat.by_id[i]["status"], "from": r[0], "score": 1.0, "group": "", "order": order}
    mechs = sorted(found.values(), key=lambda x: x["order"])

    # Space: keyword hits in the layout and core text plus a nudge from the bases.
    blob = (layout + " " + core).lower()
    score = {k: len(re.findall(rx, blob)) + 3 * sum(b in base_ids for b in SPACE_BASES[k]) for k, rx in SPACES.items()}
    ranked = sorted(score.items(), key=lambda kv: (-kv[1], list(SPACES).index(kv[0])))
    space = ranked[0][0]
    guess = ranked[0][1] < 3 or ranked[0][1] - ranked[1][1] < 2

    creatures = []
    for r in table_rows(sec.get(5, [])):
        if len(r) < 3:
            continue
        rep = r[-1]
        nm = re.search(r"\*\*([^*]+)\*\*", rep)
        name = (nm.group(1) if nm else re.split(r"[:\[(]", rep)[0]).strip(" .")
        if not name or name.lower() in ("our replacement", "-"):
            continue
        look = re.sub(r"\*\*[^*]+\*\*|\[`?[^\]]*`?\]|`[^`]*`", "", rep).strip(" :;.-")
        stand = next((m for m in re.findall(r"`([a-z0-9_]+)`", rep) if m in cat.models), None)
        if not stand:
            lw = set(words(name + " " + look))
            best = max(sorted(cat.models), key=lambda m: len(cat.models[m] & lw), default=None)
            stand = best if best and len(cat.models[best] & lw) >= 2 else None
        creatures.append({"name": name, "look": look[:160], "stand_in": stand})

    # Playable minimum: the space, what the player steers, the one loop, and the mechanics that loop needs.
    bset = set(base_ids)
    if space == "screen only" or (bset & CURSOR_BASES and not bset & {"walking_sim_combat_core", "platformer_movement",
                                                                       "third_person_melee_combat"}):
        control = "cursor"
    elif "flight_mover" in bset:
        control = "craft"
    elif "vehicle_mover" in bset:
        control = "vehicle"
    else:
        control = "body"
    loop = re.split(r"(?<=[.!?])\s", core, 1)[0] if core else ""
    need, used_groups = [], set()
    sm = SPACE_MECH.get(space)
    if sm in cat.by_id:
        need.append(sm)
    corel = core.lower()
    for x in mechs:
        m = cat.by_id[x["id"]]
        if m["category"] in ("camera", "movement") or any(
                len(p) >= 5 and re.search(r"(?<![a-z])%s(?![a-z])" % re.escape(p.lower()), corel)
                for p in [m["name"]] + m.get("words", [])):
            if m["group"] and m["group"] in used_groups:
                continue
            used_groups.add(m["group"])
            if x["id"] not in need:
                need.append(x["id"])

    def record_of(ids):
        rec, groups = {}, set()
        for i in ids:
            m = cat.by_id[i]
            if m["status"] != "done" or not m.get("record") or (m["group"] and m["group"] in groups):
                continue
            groups.add(m["group"])
            r = m["record"]
            for k in ("any", genre):
                if k in r:
                    merge(rec, r[k])
        return rec

    biggest = t.get("biggest")
    bases = [{"id": b, **{k: v for k, v in cat.bases.get(b, {"record_key": None, "state": "not built"}).items()
                          if k != "mechanics"}} for b in base_ids]
    blocking = [{"kind": "mechanic", "id": i, "status": cat.by_id[i]["status"], "blocks_minimum": True}
                for i in need if cat.by_id[i]["status"] != "done"]
    if biggest and cat.bases.get(biggest, {}).get("state") == "not built":
        blocking.insert(0, {"kind": "base", "id": biggest, "status": "not built", "blocks_minimum": True})
    rest = [{"kind": "mechanic", "id": x["id"], "status": x["status"], "blocks_minimum": False}
            for x in mechs if x["status"] != "done" and x["id"] not in need]
    rest += [{"kind": "base", "id": b["id"], "status": b["state"], "blocks_minimum": False}
             for b in bases if b["state"] == "not built" and b["id"] != biggest]
    rest += [{"kind": "mechanic", "id": None, "phrase": u["phrase"], "status": "not in catalogue", "blocks_minimum": False}
             for u in unmatched]
    rest += [{"kind": "model", "id": None, "phrase": "new model: " + c["name"], "status": "wanted", "blocks_minimum": False}
             for c in creatures if not c["stand_in"]]
    done = sum(x["status"] == "done" for x in mechs)
    total = len(mechs) + len(unmatched)
    tpl = {
        "title": title, "slug": slug, "sources": [os.path.relpath(path, ROOT).replace("\\", "/")],
        "genre": genre, "space": space, "space_guess": guess,
        "bases": bases,
        "mechanics": [{"id": x["id"], "status": x["status"], "from": x["from"], "score": x["score"]} for x in mechs],
        "record": record_of([x["id"] for x in mechs]),
        "creatures": creatures,
        "ai_seats": {"seats": "auto-player", "replaces": ai_seats} if ai_seats else None,
        "playable_minimum": {"space": space, "control": control, "core_loop": loop, "mechanics": need,
                             "record": record_of(need)},
        "missing": blocking + rest,
        "playable_now": not blocking,
        "coverage": round(100.0 * done / total, 1) if total else 0.0,
    }
    return tpl, unmatched


README = """# Game templates (machine-made)

Made by `python tools/make_templates.py` from every breakdown in `library/titles/games`, the tags
(`tags/part_*.json`), `library/mechanics.json` and `WHAT_WE_HAVE.md`. Rerun after bases merge: states and records follow.
No model read the games; every field is word rules, so treat matches as a first draft.

Fields of `<slug>.json`:
- `title`, `slug`, `sources`: the game named as a reference only, its file and the breakdown it came from.
- `genre`: which engine game type the record is composed for (Walking sim unless section 8 names the Block sandbox).
- `space`: endless world, open map, fixed map, staged course, arena, run of rooms or screen only;
  `space_guess` true when the keyword vote was thin or close.
- `bases`: base ids from the tags, each with `record_key` and `state` (done / built untested / not built).
- `mechanics`: catalogue ids matched from section 2 bullets (name similarity, or an id in backticks) and from
  section 8 rows scored 80+; `from` is the phrase, `score` the similarity (1.0 = exact or named by id).
- `record`: the game record from the done mechanics' `"record"` fields (objects merge, lists join), loadable now;
  one mechanic per clash group, first named wins.
- `creatures`: our replacement name and look (section 5), `stand_in` an existing model or null.
- `ai_seats`: set when the original had other human players; every extra seat is the auto-player (owner's rule).
- `playable_minimum`: the least that puts the player in a playable area: `space`, `control` (body, cursor,
  vehicle, craft), `core_loop` (the core idea's first sentence), the `mechanics` it needs (the space's mechanic, camera
  and movement, ids named in the core idea) and the `record` subset for just those.
- `missing`: things not done, those blocking `playable_minimum` first (`blocks_minimum`), then other mechanics,
  unbuilt bases, catalogue gaps (`phrase`) and wanted models.
- `playable_now`: nothing blocks the playable minimum. `coverage`: done mechanics as a % of matched ids plus
  unmatched phrases.

`INDEX.json`: slug, title, space, coverage, playable_now per game. Merging (step two): union `mechanics`, merge
`record` with the same rule, take the first template's `space` and `control`.
Also written: `../mechanics_needed.json`, `../mechanics_unmatched.jsonl`, `../MECHANICS_NEEDED.md`.
"""


def main():
    cat = Catalogue()
    tags = {}
    for f in sorted(glob.glob(os.path.join(TITLES, "tags", "part_*.json"))):
        tags.update(json.load(open(f, encoding="utf-8")))
    files = {}
    for f in sorted(glob.glob(os.path.join(TITLES, "games", "*.md"))):
        files[os.path.splitext(os.path.basename(f))[0]] = f
    write_tpl = "--templates" in sys.argv  # owner, 29 Nov 2026: per-game templates are on hold; mechanics outputs only
    if write_tpl:
        os.makedirs(OUT, exist_ok=True)
    index, unmatched, need = [], [], {}
    for slug in sorted(files):
        tpl, un = parse(files[slug], cat, tags)
        unmatched += un
        for x in tpl["mechanics"]:
            need.setdefault(x["id"], []).append(slug)
        index.append({k: tpl[k] for k in ("slug", "title", "space", "coverage", "playable_now")})
        if not write_tpl:
            continue
        with open(os.path.join(OUT, slug + ".json"), "w", encoding="utf-8", newline="\n") as fh:
            json.dump(tpl, fh, indent=1, ensure_ascii=False)
            fh.write("\n")
    if write_tpl:
        with open(os.path.join(OUT, "INDEX.json"), "w", encoding="utf-8", newline="\n") as fh:
            json.dump(index, fh, indent=1, ensure_ascii=False)
            fh.write("\n")
        open(os.path.join(OUT, "README.md"), "w", encoding="utf-8", newline="\n").write(README)

    # Mechanics needed across all games.
    needed = sorted(({"id": i, "status": cat.by_id[i]["status"], "base": cat.mech_base.get(i), "games": len(s),
                      "slugs": s} for i, s in need.items()), key=lambda x: (-x["games"], x["id"]))
    with open(os.path.join(TITLES, "mechanics_needed.json"), "w", encoding="utf-8", newline="\n") as fh:
        json.dump(needed, fh, indent=1)
        fh.write("\n")
    # shortcut: groups join only phrases with the same word set (case, plurals, stop words, order); a fuzzy
    # near-duplicate join is left to the later pass that turns groups into ids.
    groups = {}
    for u in unmatched:
        stem = lambda w: re.sub(r"(?<=[a-z]{3})(ing|ed|e)$", "", w)  # save / saving / saved one group
        key = " ".join(sorted({stem(w) for w in words(u["phrase"])})) or u["phrase"].lower()
        groups.setdefault(key, []).append(u)
    glist = sorted(groups.items(), key=lambda kv: (-len(kv[1]), kv[0]))
    # Shown as its commonest phrase (the stemmed key reads badly: "sav", "mele").
    glist = [(sorted(collections.Counter(u["phrase"].lower() for u in us).items(), key=lambda kv: (-kv[1], kv[0]))[0][0], us)
             for _, us in glist]
    with open(os.path.join(TITLES, "mechanics_unmatched.jsonl"), "w", encoding="utf-8", newline="\n") as fh:
        for key, us in glist:
            best = max(us, key=lambda u: u["similarity"])
            fh.write(json.dumps({"group": key, "count": len(us), "games": sorted({u["game"] for u in us}),
                                 "phrases": sorted({u["phrase"] for u in us}),
                                 "sections": sorted({u["section"] for u in us}),
                                 "nearest": best["nearest"], "similarity": best["similarity"]},
                                ensure_ascii=False) + "\n")
    by = {s: sum(x["status"] == s for x in needed) for s in ("done", "partial", "not done")}
    cov = [x["coverage"] for x in index]
    md = ["# Mechanics needed across the breakdowns", "",
          "Made by `python tools/make_templates.py` (word matching, no model). %d games." % len(index), "",
          "| Count | Number |", "|---|---|",
          "| Distinct mechanics needed (matched ids + unmatched groups) | %d |" % (len(needed) + len(glist)),
          "| Catalogue ids: done | %d |" % by["done"], "| Catalogue ids: partial | %d |" % by["partial"],
          "| Catalogue ids: not done | %d |" % by["not done"], "| Not in the catalogue (unmatched groups) | %d |" % len(glist),
          "| Unmatched phrases in all | %d |" % len(unmatched),
          "| Templates playable now | %d |" % sum(x["playable_now"] for x in index),
          "| Median coverage | %.1f%% |" % (statistics.median(cov) if cov else 0), "",
          "## 40 most needed ids not done", "", "| Id | Status | Base | Games |", "|---|---|---|---|"]
    md += ["| `%s` | %s | %s | %d |" % (x["id"], x["status"], x["base"] or "", x["games"])
           for x in needed if x["status"] != "done"][:40]
    md += ["", "## 60 largest unmatched groups", "", "| Group (normalised words) | Phrases | Games | Nearest id (similarity) |",
           "|---|---|---|---|"]
    for key, us in glist[:60]:
        best = max(us, key=lambda u: u["similarity"])
        md.append("| %s | %d | %d | `%s` (%.2f) |" % (key, len(us), len({u["game"] for u in us}), best["nearest"], best["similarity"]))
    open(os.path.join(TITLES, "MECHANICS_NEEDED.md"), "w", encoding="utf-8", newline="\n").write("\n".join(md) + "\n")
    print("%d templates, %d playable now, median coverage %.1f%%, %d ids needed, %d unmatched groups (%d phrases)" % (
        len(index), sum(x["playable_now"] for x in index), statistics.median(cov) if cov else 0, len(needed),
        len(glist), len(unmatched)))


if __name__ == "__main__":
    main()
