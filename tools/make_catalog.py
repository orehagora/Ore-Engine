"""Writes the owner's directory: library/catalog/{mechanics,textures,assets,characters,monsters}.md.

python tools/make_catalog.py   (stdlib only; rerun after make_index.py, after judging, or after editing
library/mechanics.json, library/genres.json or library/catalog/wanted.json)

Every list line ends with its status in brackets: "(done)", "(not done)" or, for mechanics only, "(partial)".
Status always comes from data: mechanics.json "status"; assets/index.json and texture sidecar "score"; the judged
part scores in library/pregen/judge/p_parts_*.json (a later file overrides an earlier one); the judged preset
"_score" in library/pregen/answers/streamer.json. The pass bar is BAR (out of 100). Wanted lists: library/catalog/wanted.json, mechanics' asset needs,
REMAKE.md headings, NOT_MADE.md "missing" parts and requests.json "missing"; a wanted thing leaves the list by itself
once an index entry (or texture sidecar) has that name or tag.
"""
import glob
import json
import os
import re
import struct
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "library", "catalog")


def p(*parts):
    return os.path.join(ROOT, *parts)


def load(path, fallback):
    try:
        with open(path, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return fallback


def norm(s):
    return re.sub(r"\s+", " ", re.sub(r"[_\-]+", " ", str(s).lower())).strip()


BAR = 80  # out of 100: a preset needs 8/10 (owner, 25 Nov 2026)


def status(score):
    """score out of 100 (None = never judged) -> the line ending."""
    if score is None:
        return "unjudged (not done)"
    return "score %d (%s)" % (score, "done" if score >= BAR else "not done")


def short(text, most=90):
    text = " ".join(str(text).split())
    return text if len(text) <= most else text[: most - 3].rstrip(" ,;") + "..."


def write(name, title, intro, sections, partial=False):
    """sections: [(heading, [line, ...])]; lines are '- ... (status)'. Sorted by name inside a heading."""
    every = [l for _, lines in sections for l in lines]
    c = Counter(re.search(r"\((done|not done|partial)\)$", l).group(1) for l in every)
    count = "%d done, %d not done" % (c["done"], c["not done"]) + (", %d partial" % c["partial"] if partial else "")
    out = ["# " + title, "", "%d entries: %s." % (len(every), count), "", intro, ""]
    for heading, lines in sections:
        if lines:
            out += ["## %s (%d)" % (heading, len(lines)), ""] + sorted(lines, key=str.lower) + [""]
    with open(os.path.join(OUT, name), "w", encoding="utf-8", newline="\n") as f:  # LF as committed: no whole-file churn on Windows
        f.write("\n".join(out))
    return len(every), c


def png_size(path):
    try:
        with open(path, "rb") as f:
            head = f.read(24)
        return struct.unpack(">II", head[16:24]) if head[:8] == b"\x89PNG\r\n\x1a\n" else None
    except OSError:
        return None


# ---------- sources ----------

INDEX = load(p("assets", "index.json"), [])
MECH = load(p("library", "mechanics.json"), {}).get("mechanics", [])
GENRES = load(p("library", "genres.json"), {})
WANTED = load(os.path.join(OUT, "wanted.json"), {})
REQUESTS = load(p("library", "requests.json"), [])
TEXTURES = [load(f, {}) for f in sorted(glob.glob(p("assets", "textures", "*.json")))]
HINTS = set(WANTED.get("texture_hints", []))


def names_of(entries):
    s = set()
    for e in entries:
        s.add(norm(e.get("name", "")))
        s.update(norm(t) for t in e.get("tags", []))
    return s


def by_kind(*kinds):
    return [e for e in INDEX if e.get("kind") in kinds]


def missing_parts():
    """[(area, thing)] from NOT_MADE.md per-prompt 'missing' and requests.json 'missing'."""
    found = []
    area = ""
    try:
        text = open(p("library", "pregen", "NOT_MADE.md"), encoding="utf-8").read()
    except OSError:
        text = ""
    for line in text.splitlines():
        h = re.match(r"## (Streamers|Rooms|Games)\b", line)
        if line.startswith("## "):
            area = h.group(1).lower().rstrip("s") if h else ""
            area = {"streamer": "streamer", "room": "room", "game": "game"}.get(area, "")
            continue
        m = re.match(r"- \*\*.+?\*\* \(\d+/10\): missing (.+)$", line)
        if area and m:
            for thing in m.group(1).split(", "):
                if thing != "a closer body or part":
                    found.append((area, thing.strip()))
    for q in REQUESTS:
        if isinstance(q, dict):
            for thing in q.get("missing", []) or []:
                found.append((q.get("area", ""), str(thing)))
    return found


def needs_by_kind(kind):
    """{name: [mechanic names that need it]} for needs written '<kind>:<name>'."""
    got = defaultdict(list)
    for m in MECH:
        for d in m.get("needs", []):
            if d.startswith(kind + ":"):
                got[norm(d.split(":", 1)[1])].append(m["name"])
    return got


def wanted_lines(items, have, extra_for=None):
    """items: {name: (what, [needed by])}; lines for the ones not in `have`."""
    lines = []
    for name, (what, needed) in items.items():
        if norm(name) in have:
            continue
        bits = [what] if what else []
        if needed:
            bits.append("needed by: " + ", ".join(sorted(set(needed))))
        lines.append("- %s%s (not done)" % (name, (": " + "; ".join(bits)) if bits else ""))
    return lines


def merge(into, name, what="", needed=()):
    k = norm(name)
    if k not in into:
        into[k] = [what, []]
    elif what and not into[k][0]:
        into[k][0] = what
    into[k][1] += list(needed)


# ---------- mechanics.md ----------

def mechanics():
    cats = defaultdict(list)
    for m in MECH:
        grp = ", clash group: " + m["group"] if m.get("group") else ""
        info = "; ".join(x for x in ["in " + m["where"] if m.get("where") else "", m.get("notes", "")] if x)
        cats[m.get("category", "other")].append("- %s [%s%s]%s (%s)" % (m["name"], m["id"], grp, ": " + short(info, 140) if info else "", m["status"]))
    # next to build: how many genre words list each unbuilt mechanic (ties: how many game names point at those genres)
    names_to = Counter(a["means"] for a in GENRES.get("aliases", []))
    uses, alias_uses = Counter(), Counter()
    for g in GENRES.get("genres", []):
        for mid in g["mechanics"]:
            uses[mid] += 1
            alias_uses[mid] += names_to[g["word"]]
    by_id = {m["id"]: m for m in MECH}
    todo = sorted((mid for mid in uses if by_id.get(mid, {}).get("status") != "done"), key=lambda mid: (-uses[mid], -alias_uses[mid], mid))[:20]
    top = ["%d. %s [%s]: in %d genre words, %d game names (%s)" % (i + 1, by_id[mid]["name"], mid, uses[mid], alias_uses[mid], by_id[mid]["status"])
           for i, mid in enumerate(todo)]
    groups = Counter(m["group"] for m in MECH if m.get("group"))
    intro = ("Every mechanic in library/mechanics.json, by category. [id, clash group]: only one mechanic of a clash group "
             "can be in a game; the earlier genre word in the prompt wins (engine/core/mechanics.cpp). Clash groups: %s. "
             "Genre words and game names: library/genres.json (%d genres, %d names)."
             % (", ".join("%s (%d)" % kv for kv in sorted(groups.items())), len(GENRES.get("genres", [])), len(GENRES.get("aliases", []))))
    n, c = write("mechanics.md", "Mechanics", intro, [(k.capitalize(), v) for k, v in sorted(cats.items())], partial=True)
    with open(os.path.join(OUT, "mechanics.md"), "a", encoding="utf-8", newline="\n") as f:
        f.write("## Next to build: the 20 unbuilt mechanics most genre words need\n\n" + "\n".join(top) + "\n")
    return n, c, top


# ---------- textures.md ----------

def textures():
    done = []
    for t in TEXTURES:
        size = png_size(p(*t.get("path", "res://x").replace("res://", "").split("/")))
        px = "%dx%d px, " % size if size else ""
        done.append("- %s: %s; %stile %s m %s" % (t["name"], short(t.get("describe", "")), px, t.get("tile_m", "?"), status(t.get("score"))))
    have = names_of(TEXTURES)
    want = {}
    for w in WANTED.get("textures", []):
        merge(want, w["name"], w.get("what", ""))
    for name, needed in needs_by_kind("texture").items():
        merge(want, name, "", needed)
    for area, thing in missing_parts():
        if area in ("room", "game") and HINTS & set(norm(thing).split()):
            merge(want, thing, "named missing by a %s prompt" % area)
    lines = wanted_lines({k: tuple(v) for k, v in want.items()}, have)
    intro = ("Ground, wall and sky textures. Done = a grey tiling texture in assets/textures (sidecar .json) at score %d or "
             "more. Wanted = library/catalog/wanted.json plus textures that mechanics or rejected prompts need." % BAR)
    return write("textures.md", "Textures", intro, [("Made", done), ("Wanted", lines)])


# ---------- assets.md ----------

def assets():
    secs = []
    for kind, title in (("prop", "Props"), ("level_piece", "Level pieces"), ("pickup", "Pickups")):
        secs.append((title, ["- %s: %s %s" % (e["name"], short(e.get("describe", "")), status(e.get("score"))) for e in by_kind(kind)]))
    have = names_of(by_kind("prop", "level_piece", "pickup"))
    want = {}
    for w in WANTED.get("assets", []):
        merge(want, w["name"], w.get("what", ""))
    for name, needed in needs_by_kind("asset").items():
        merge(want, name, "", needed)
    for area, thing in missing_parts():
        if area in ("room", "game") and not HINTS & set(norm(thing).split()):
            merge(want, thing, "named missing by a %s prompt" % area)
    secs.append(("Wanted", wanted_lines({k: tuple(v) for k, v in want.items()}, have)))
    intro = ("Props, level pieces and pickups. Done = an assets/index.json entry of that kind at score %d or more; under it "
             "or unscored = not done with its score. Wanted = library/catalog/wanted.json, the asset needs of mechanics, "
             "and things rejected room and game prompts named as missing." % BAR)
    return write("assets.md", "Assets", intro, secs)


# ---------- characters.md ----------

def judged_parts():
    """donor name -> score out of 100, from judge/p_parts_*.json in file order (later wins)."""
    got = {}
    for f in sorted(glob.glob(p("library", "pregen", "judge", "p_parts_*.json"))):
        for e in load(f, []):
            if isinstance(e, dict) and "part" in e and isinstance(e.get("score"), (int, float)):
                got[e["part"]] = int(e["score"] * 10)
    return got


def characters():
    judged = judged_parts()
    actors = {e["name"]: e for e in by_kind("actor")}

    def actor_score(name):
        if name in judged:
            return judged[name]
        return actors.get(name, {}).get("score")

    bodies = ["- %s: %s %s" % (e["name"], short(e.get("describe", "") or e.get("made_for", "") or ""), status(actor_score(e["name"])))
              for e in actors.values()]
    parts = defaultdict(list)
    titles = {"hair": "Hair", "head": "Heads and faces", "hat": "Hats and headwear", "glasses": "Glasses", "acc": "Accessories"}
    for e in by_kind("streamer_part"):
        owner = os.path.splitext(os.path.basename(e.get("from", "")))[0]
        parts[e.get("part", "acc")].append("- %s: %s %s" % (e["name"], short(", ".join(e.get("tags", [])) or "no tags", 70), status(actor_score(owner))))
    presets = []
    for prompt, a in load(p("library", "pregen", "answers", "streamer.json"), {}).items():
        if isinstance(a, dict) and not prompt.startswith("_"):
            sc = None if a.get("_unjudged") or not isinstance(a.get("_score"), (int, float)) else int(a["_score"] * 10)
            presets.append("- %s: %s %s" % (prompt, short(a.get("rewrite", ""), 80), status(sc)))
    held_have = {}
    for e in by_kind("prop", "pickup"):
        for k in [e["name"]] + list(e.get("tags", [])):
            held_have.setdefault(norm(k), e)
    held = []
    for h in WANTED.get("held", []):
        e = held_have.get(norm(h))
        held.append("- %s: %s" % (h, ("%s %s" % (e["name"], status(e.get("score")))) if e else "wanted (not done)"))
    # wanted parts: REMAKE.md headings no donor answers yet, then NOT_MADE / requests / wanted.json
    have = names_of(INDEX)
    donors = [e for e in actors.values() if e["name"].startswith("p_")]
    want = defaultdict(list)
    try:
        remake = open(p("library", "pregen", "REMAKE.md"), encoding="utf-8").read()
    except OSError:
        remake = ""
    for n, kind, desc, unlocks in re.findall(r"^## (\d+)\. (\w+): (.*?)\s+\(unlocks (\d+)\)", remake, re.M):
        if kind not in ("hair", "head", "hat", "glasses", "clothing", "prop"):
            continue  # answer / colour / wording fixes are not models
        made = any(re.search(r"REMAKE %s\b" % n, e.get("made_for") or "") or norm(desc) in norm(e.get("describe", "")) for e in donors)
        if not made and norm(desc) not in have:
            want[kind].append("- %s: REMAKE %s, lifts %s presets (not done)" % (desc, n, unlocks))
    extra = {}
    for w in WANTED.get("characters", []):
        merge(extra, w["name"], w.get("what", ""))
    for name, needed in needs_by_kind("character").items():
        merge(extra, name, "", needed)
    for area, thing in missing_parts():
        if area == "streamer":
            merge(extra, thing, "named missing by a streamer prompt")
    want["other"] += wanted_lines({k: tuple(v) for k, v in extra.items()}, have)
    secs = [("Bodies (actors)", bodies)] + [(titles.get(k, k), v) for k, v in sorted(parts.items())]
    secs += [("Held props", held), ("Presets (streamer prompts)", presets)]
    secs += [("Wanted: " + k, v) for k, v in sorted(want.items())]
    intro = ("Streamer and player characters: bodies, parts, held props and presets. A part counts as its donor body: the "
             "judged score in library/pregen/judge/p_parts_*.json first (x10), else the body's index score; done at %d or "
             "more. Presets: answers/streamer.json _score (judged against a Worker picture, x10). Unjudged = not done. "
             "Wanted = REMAKE.md parts no donor covers yet, parts rejected prompts named, library/catalog/wanted.json.\n\n"
             "Character modelling covers the body, hair, clothing, and physically worn or held gear. Use clear source "
             "views of the character model. Send surrounding visual effects and their reference sheets to a separate "
             "effects modeller. [Character modelling and reference workflow]"
             "(../titles/PRODUCTION_PLANNING_WORKFLOW.md#character-models-and-visual-effects)" % BAR)
    return write("characters.md", "Characters", intro, secs)


# ---------- monsters.md ----------

def monsters():
    secs = []
    for kind, title in (("enemy", "Enemies"), ("critter", "Critters (harmless wildlife)")):
        secs.append((title, ["- %s: %s [%s] %s" % (e["name"], short(e.get("describe", ""), 80), e.get("anim", "no anim"), status(e.get("score")))
                             for e in by_kind(kind)]))
    want = {}
    for w in WANTED.get("creatures", []):
        merge(want, w["name"], w.get("what", ""))
    for name, needed in needs_by_kind("creature").items():
        merge(want, name, "", needed)
    secs.append(("Wanted", wanted_lines({k: tuple(v) for k, v in want.items()}, names_of(by_kind("enemy", "critter")))))
    intro = ("Creatures (assets/enemies). [anim] = its animation category (motion-sound-voice.md). Done = index score %d or "
             "more. Wanted = library/catalog/wanted.json plus the creature needs of mechanics." % BAR)
    return write("monsters.md", "Monsters and creatures", intro, secs)


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    n, c, top = mechanics()
    print("pass bar %d/100" % BAR)
    print("mechanics.md: %d (%d done, %d partial, %d not done)" % (n, c["done"], c["partial"], c["not done"]))
    for fn in (textures, assets, characters, monsters):
        n, c = fn()
        print("%s.md: %d (%d done, %d not done)" % (fn.__name__, n, c["done"], c["not done"]))
    print("next to build:\n  " + "\n  ".join(top[:10]))
