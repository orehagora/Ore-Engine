"""Score a matcher output against an answer key.

python library/matching/score.py <title> [file]   scores out/<file or title>.json against keys/<title>.json
python library/matching/score.py --self-check     every key scored against itself must be 100

Each section is a weighted vector: recall of the key's weights (an id the matcher weighted
off by one counts 0.75, off by two 0.5), minus 3 points per forbidden id and 0.5 per extra
id the key does not name. Mechanic weights must be exact; sound and fun weights may be off by one. Pass = 100 in every section except fun (80 is enough); anything less is a fail.
Screens, asset kinds and sheet kinds come from the key. levels and characters (keys that have them) are
scored on structure only: count, original names, prompt lengths, required fields, roles, ability kit shape.
A real name from the key's names_forbidden takes 50 off the section it appears in.
"""
import json, re, sys
from itertools import permutations
from pathlib import Path

HERE = Path(__file__).parent
# sections a key does not have (tetris: levels, characters) are left out of the overall
SECTION_WEIGHT = {"mechanics": 30, "screens": 15, "assets": 10, "sound": 10, "level": 5, "levels": 10, "characters": 10, "fun": 10}


def vec_score(key, got, forbidden, notes, label, slack=0, allowed=()):
    """key {id: w}, got {id: w or None}. slack = weight difference allowed for free (0 for mechanics)."""
    total = sum(key.values())
    hit = 0.0
    for k, w in key.items():
        if k in got:
            off = abs((got[k] or w) - w)
            off = 0 if off <= slack else off
            if off:
                notes.append(f"{label}: {k} weighted {got[k]}, want {w}")
            hit += w * (1.0, 0.75, 0.5)[min(off, 2)]
        else:
            notes.append(f"{label}: missing {k} (w{w})")
    s = 100 * hit / total
    for g in got:
        if g in forbidden:
            s -= 3 * 100 / total
            notes.append(f"{label}: FORBIDDEN {g}")
        elif str(g).startswith("new:"):
            notes.append(f"{label}: new id for Judge to judge: {g}")
        elif g not in key and g not in allowed:
            s -= 0.5 * 100 / total
            notes.append(f"{label}: extra {g}")
    return max(0.0, min(100.0, s))


def canvas_aspect(art):
    """Width over height of the drawing; a text row is twice as tall as a column is wide."""
    lines = art.strip(chr(10)).splitlines()  # blank rows are part of the canvas
    return max(map(len, lines)) / (2 * len(lines)) if lines else 0


def box_aspect(art, label):
    """Inside width over height of the box that holds label (0 if not found)."""
    lines = art.strip(chr(10)).splitlines()
    for li, line in enumerate(lines):
        ci = line.find(label)
        if ci < 0:
            continue
        if "|" not in line[:ci] and li + 1 < len(lines):  # label sits in the box's top border
            li, line = li + 1, lines[li + 1]
        left, right = line.rfind("|", 0, ci), line.find("|", ci)
        if left < 0 or right < 0:
            return 0
        wall = lambda r: len(lines[r]) > right and lines[r][left] == "|" and lines[r][right] == "|"
        top = bot = li
        while top > 0 and wall(top - 1):
            top -= 1
        while bot < len(lines) - 1 and wall(bot + 1):
            bot += 1
        return (right - left - 1) / 2 / (bot - top + 1)
    return 0


def screen_names(ks):
    """The screens a key asks for: every entry holding element weights."""
    return [n for n, v in ks.items() if isinstance(v, dict) and n != "grid_boxes"]


# fields that hold ids (mechanics, vocab, kinds, slots); never name-checked
ID_FIELDS = {"id", "mechanic", "mechanics", "features", "kind", "slot", "role", "for", "tag", "elements", "empty_boxes",
             "spawns", "style", "layout", "level_structure", "difficulty_curve", "rule"}


def real_names(key, part):
    """Real names from the original found in one output section (case-insensitive, whole words).
    'anywhere' words are looked for in all free text; a "name" field fails only when it equals an 'as_names' word; id fields are skipped."""
    nf = key.get("names_forbidden")
    if not nf or part is None:
        return set()
    hit = lambda words, text: {w for w in words if re.search(r"(?<!\w)" + re.escape(w.lower()) + r"(?!\w)", text)}
    free, names = [], []
    def walk(x, field=None):
        if isinstance(x, dict):
            for f, v in x.items():
                if f not in ID_FIELDS:
                    walk(v, f)
        elif isinstance(x, list):
            for v in x:
                walk(v, field)
        elif isinstance(x, str):
            free.append(x)
            if field == "name":
                names.append(x)
    walk(part)
    whole = {n.strip().lower() for n in names}  # as_names words are ordinary English: only a name that IS one fails
    return hit(nf.get("anywhere", []), " | ".join(free).lower()) | {w for w in nf.get("as_names", []) + nf.get("anywhere", []) if w.lower() in whole}


def real_set(key):
    nf = key.get("names_forbidden", {})
    return {w.lower() for w in nf.get("anywhere", []) + nf.get("as_names", [])}


def words(x):
    return len(str(x or "").split())


MECH_IDS = {m["id"] for m in json.loads((HERE.parent / "mechanics.json").read_text(encoding="utf-8"))["mechanics"]}


def alts(x):
    """A key id or a list of acceptable ids."""
    return x if isinstance(x, list) else [x]


def kit_of(e):
    """A character's kit as {slot: [mechanic ids]}, from its abilities."""
    kit = {}
    for x in e.get("abilities", []):
        kit.setdefault(x.get("slot"), []).append(x.get("mechanic"))
    return kit


def row_match(kk, row, e):
    """(points, out of, what is missing) for one key row against one output entry."""
    miss = []
    if "features" in row:  # a map: site count, every feature (a list = any one of), nothing extra
        opt = {x for f in row.get("optional", []) for x in alts(f)}
        got = {x for x in e.get("features") or [] if isinstance(x, str) and x not in opt and not x.startswith("new:")}
        pts, used = int("sites" not in row or e.get("sites") == row["sites"]), set()
        if not pts:
            miss.append(f"sites {e.get('sites')} want {row['sites']}")
        for f in row["features"]:
            hit = [x for x in alts(f) if x in got - used]  # any-of: naming two of the alternatives is still one feature
            used |= set(hit); pts += bool(hit)
            if not hit:
                miss.append(f"feature {f}")
        extra = sorted(got - used)
        miss += [f"extra feature {f}" for f in extra]
        return pts + (not extra) - ("sites" not in row), 1 + ("sites" in row) + len(row["features"]), miss
    if not kk.get("kit", True):
        ok = e.get("role") in alts(row["role"])
        return int(ok), 1, [] if ok else [f"role {e.get('role')} want {row['role']}"]
    if kk.get("moves_free"):
        ok = e.get("role") in alts(row["role"])
        return int(ok), 1, [] if ok else [f"role {e.get('role')} want {row['role']}"]
    kit = kit_of(e)  # a character: role, both bought (either order), signature, ultimate, passive or none
    pts = int(e.get("role") == row["role"])
    if not pts:
        miss.append(f"role {e.get('role')} want {row['role']}")
    of = 2
    for slot in [k for k in kk["kit"] if k in row]:
        want = row[slot] if isinstance(row[slot], list) else [row[slot]]
        have = list(kit.get(slot, [])) + [None] * len(want)
        best = max((p for p in permutations(have, len(want))),
                   key=lambda p: sum(m in alts(x["mechanic"]) for m, x in zip(p, want)))
        for m, x in zip(best, want):
            if m in alts(x["mechanic"]):
                pts += 1
            else:
                miss.append(f"{slot} {x['mechanic']}")
        of += len(want)
    want_p = alts(row["passive"]["mechanic"]) if "passive" in row else []
    have_p = kit.get("passive", [])
    may_p = row.get("passive_optional", [])
    ok = (len(have_p) == 1 and have_p[0] in want_p) if want_p else (not have_p or (len(have_p) == 1 and have_p[0] in may_p))
    pts += ok
    if not ok:
        miss.append(f"passive {want_p or 'none'}, have {kit.get('passive', [])}")
    return pts, of, miss


def edits(a, b):
    """Levenshtein distance, case ignored."""
    a, b = a.lower(), b.lower()
    prev = list(range(len(b) + 1))
    for i, ca in enumerate(a, 1):
        cur = [i]
        for j, cb in enumerate(b, 1):
            cur.append(min(prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + (ca != cb)))
        prev = cur
    return prev[-1]


def near(name, label):
    """The owner's naming rule: the original's name with one character changed (two after a clash), never unchanged."""
    return 1 <= edits(str(name).strip(), label) <= 2


def roster(kk, entries, notes, label, real=frozenset()):
    """levels / characters: one entry per key row, paired by name (one-character rule) and else by structure;
    unique names; each entry's own structure and assets. real = every real name (lower case)."""
    rows, parts, flawed = kk["rows"], [], False
    most = len(rows) + kk.get("extra_entries_allowed", 0)  # originals the key leaves unkeyed may be there too
    parts.append(float(len(rows) <= len(entries) <= most))
    if not parts[-1]:
        notes.append(f"{label}: {len(entries)} entries, want {len(rows)} to {most} (one per original)")
    names = [str(e.get("name", "")).strip().lower() for e in entries]
    parts.append(float(all(names) and len(set(names)) == len(names)))
    if not parts[-1]:
        notes.append(f"{label}: every entry needs its own name")
    real = set(real) | {r["label"].lower() for r in rows} | {a.lower() for r in rows for a in r.get("also", [])} | {u["label"].lower() for u in kk.get("unkeyed", [])}
    # pair rows with entries by name first (nearest label), then the rest by structure (best pairs first)
    used_r, used_e = {}, set()
    by_name = sorted((edits(str(e.get("name", "")), lab), ri, ei) for ri, r in enumerate(rows) for ei, e in enumerate(entries)
                     for lab in [r["label"]] + r.get("also", []) if near(e.get("name", ""), lab))
    for d, ri, ei in by_name:
        if ri not in used_r and ei not in used_e:
            pts, of, miss = row_match(kk, rows[ri], entries[ei])
            used_r[ri] = (pts, of, ei, miss, True); used_e.add(ei)
    pairs = sorted(((row_match(kk, r, e), ri, ei) for ri, r in enumerate(rows) for ei, e in enumerate(entries)
                    if ri not in used_r and ei not in used_e), key=lambda t: -t[0][0] / t[0][1])
    for (pts, of, miss), ri, ei in pairs:
        if ri not in used_r and ei not in used_e:
            used_r[ri] = (pts, of, ei, miss, False); used_e.add(ei)
    for ri, r in enumerate(rows):
        pts, of, ei, miss, named = used_r.get(ri, (0, 1, None, ["no entry"], False))
        name = str(entries[ei].get("name", "")) if ei is not None else None
        if ei is not None and not named:
            miss = miss + ["name not derived from the original"]
        elif named and name.strip().lower() in real:
            named = False
            miss = miss + ["name is itself a real name"]
        parts.append((pts + named) / (of + 1))
        if not named:
            flawed = True
        if parts[-1] < 1:
            notes.append(f"{label}: original {r['label']} matched by {name!r}, missing {miss}")
    unkeyed = [u["label"] for u in kk.get("unkeyed", []) if not u["label"].startswith("any ")]
    for ei, e in enumerate(entries):  # extras stand for originals the key left unkeyed
        if ei not in used_e and not kk.get("extras_free") and not (any(near(e.get("name", ""), u) for u in unkeyed) and str(e.get("name", "")).strip().lower() not in real):
            flawed = True
            notes.append(f"{label}: extra entry {e.get('name')!r} is not named from an unkeyed original by the one-character rule")
    for e in entries:
        checks = {"prompt": words(e.get("prompt")) >= kk["prompt_min_words"],
                  "theme": words(e.get("theme")) >= kk.get("theme_min_words", 1)}
        if "layout" in kk:
            checks["layout"] = e.get("layout") in alts(kk["layout"])
        for f, (a, b) in kk.get("numbers", {}).items():
            checks[f] = isinstance(e.get(f), int) and a <= e[f] <= b
        for f, n in kk.get("lists_min", {}).items():
            checks[f] = isinstance(e.get(f), list) and len(e[f]) >= n
        for f, need in kk.get("must_have", {}).items():
            checks[f] = all(x in e.get(f, []) for x in need)
        if "features" in rows[0]:
            checks["features"] = isinstance(e.get("features"), list) and all(x in MECH_IDS or str(x).startswith("new:") for x in e["features"])
            fresh = [x for x in e.get("features") or [] if str(x).startswith("new:")]
            if fresh:
                notes.append(f"{label}: new id for Judge to judge: {e.get('name')} {fresh}")
        if "kit" in kk:
            ab = e.get("abilities", [])
            slots = [x.get("slot") for x in ab]
            checks["role"] = e.get("role") in {x for r in rows for x in alts(r["role"])} | {u.get("role") for u in kk.get("unkeyed", [])}
            checks["kit"] = all(slots.count(k) == n for k, n in kk["kit"].items()) and all(x in kk["kit"] or x in kk.get("extra_slots", []) for x in slots)
            checks["abilities"] = all(x.get("name") and words(x.get("does")) >= kk.get("ability_min_words", 1) and (x.get("mechanic") in MECH_IDS or str(x.get("mechanic")).startswith("new:")) for x in ab)
            checks["mechanics"] = isinstance(e.get("mechanics"), list) and len(e["mechanics"]) == len(ab) > 0 \
                and sorted(e["mechanics"]) == sorted(str(x.get("mechanic")) for x in ab)
        if "assets_min" in kk:
            ea = e.get("assets") or []
            kinds = [x.get("kind") for x in ea]
            short = [f"{k} {kinds.count(k)}/{n}" for k, n in kk["assets_min"].items() if kinds.count(k) < n]
            short += [f"thin prompt {x.get('name')}" for x in ea if words(x.get("prompt")) < kk.get("asset_prompt_min_words", 1)]
            checks["assets" + (f" ({', '.join(short)})" if short else "")] = not short
        bad = [f for f, ok in checks.items() if not ok]
        if bad:
            flawed = True
            notes.append(f"{label}: {e.get('name', '?')} wrong or short: {bad}")
        parts.append(1 - len(bad) / len(checks))
    # one flawed entry must fail the section however many entries average it away
    return min(99.0, 100 * sum(parts) / len(parts)) if flawed else 100 * sum(parts) / len(parts)


def score(key, out):
    notes, sec = [], {}
    same = key.get("mechanics_same", {})
    got = {same.get(m["id"], m["id"]): m.get("weight") for m in out.get("mechanics", [])}
    sec["mechanics"] = vec_score(key["mechanics"], got, set(key["mechanics_forbidden"]), notes, "mechanics", allowed=key.get("mechanics_allowed", []))

    lv = out.get("level", {})
    right = [f for f, v in key["level"].items() if lv.get(f) in alts(v)]
    for f, v in key["level"].items():
        if lv.get(f) not in alts(v):
            notes.append(f"level: {f} is {lv.get(f)!r}, want {v!r}")
    sec["level"] = 100 * len(right) / len(key["level"])

    ks, os_ = key["screens"], out.get("screens", {})
    parts = []
    for name in screen_names(ks):
        o = os_.get(name, {})
        s = vec_score(ks[name], {e: None for e in o.get("elements", [])}, set(ks.get(name + "_forbidden", [])), notes, name,
                      allowed=ks.get(name + "_allowed", []))
        if len(o.get("code_art", "").strip().splitlines()) < 3 or not o.get("worker_prompt", "").strip():
            s /= 2
            notes.append(f"{name}: code_art or worker_prompt missing")
        ca = canvas_aspect(o.get("code_art", ""))
        if not 1.6 <= ca <= 1.95:
            s -= 25
            notes.append(f"{name}: drawing is {ca:.2f}:1, want 16:9 (1.78; 96 columns x 27 rows)")
        parts.append(max(0.0, s))
    if key["title"].upper().replace(" ", "") not in os_.get("menu", {}).get("code_art", "").replace(" ", ""):
        parts[0] = max(0.0, parts[0] - 25)
        notes.append(f"menu: the title box must read {key['title'].upper()}")
    for label, want in ks.get("grid_boxes", {}).items():
        ba = box_aspect(os_.get("hud", {}).get("code_art", ""), label)
        if abs(ba - want) > 0.08:
            parts[1] = max(0.0, parts[1] - 25)
            notes.append(f"hud: {label} box is {ba:.2f} wide per 1 tall, want {want} (a W x H cell grid is 2W columns x H rows)")
    want_empty = set(ks["empty_boxes"])
    have_empty = set(os_.get("hud", {}).get("empty_boxes", []))
    if have_empty != want_empty:
        notes.append(f"hud: empty_boxes {sorted(have_empty)}, want {sorted(want_empty)}")
    parts.append(100 * len(want_empty & have_empty) / max(1, len(want_empty)) + 100 * (not want_empty) - 10 * len(have_empty - want_empty))
    sec["screens"] = max(0.0, sum(parts) / len(parts))

    ka, oa = key["assets"], out.get("assets", {})
    models = oa.get("models", [])
    alias = ka.get("model_kind_aliases", {})
    kinds = [alias.get(m.get("kind"), m.get("kind")) for m in models]
    sheets = oa.get("texture_sheets", [])
    fors = [t.get("for", "") for t in sheets]
    have = {}  # sheet kind -> distinct ids ("ghost" alone counts as one)
    for f in fors:
        k, _, i = f.partition(":")
        have.setdefault(k, set()).add(i)
    a, full = {}, {}
    for k, w in ka["models"].items():
        a["model " + k], full["model " + k] = w * min(1, kinds.count(k) / ka.get("models_min", {}).get(k, 1)), w
    for sh in ka["sheets"]:
        a[sh["for"]], full[sh["for"]] = sh["weight"] * (min(1, len(have.get(sh["for"], ())) / sh["need"]) if sh["need"] else 1), sh["weight"]
    s = 100 * sum(a.values()) / sum(full.values())
    for k in set(kinds):
        if k in ka["models_forbidden_kinds"]:
            s -= 25
            notes.append(f"assets: FORBIDDEN model kind {k}")
        elif k not in ka["models"] and k not in ka.get("models_allowed", []):
            s -= 5
            notes.append(f"assets: extra model kind {k}")
    thin = [t.get("id", "?") for t in sheets if len(t.get("description", "").split()) < 12]
    thin += [m.get("name", "?") for m in models if len(m.get("prompt", "").split()) < 12]
    if thin:
        s -= 3 * len(thin)
        notes.append(f"assets: description under 12 words (not a usable prompt): {thin}")
    kinds_ok = {sh["for"] for sh in ka["sheets"]}
    odd = [f for f in fors if f.partition(":")[0] not in kinds_ok]
    if odd:
        s -= 5 * len(odd)
        notes.append(f"assets: sheet kinds outside the key's set {sorted(kinds_ok)}: {odd}")
    if len(oa.get("sheet_rule", "").split()) < 8:
        s -= 10
        notes.append("assets: sheet_rule missing (how the sheets combine at run time)")
    for k, v in a.items():
        if v < full[k]:
            notes.append(f"assets: short on {k} (have {kinds.count(k[6:]) if k.startswith('model ') else len(have.get(k, ()))})")
    sec["assets"] = max(0.0, s)

    ksd, osd = key["sound"], out.get("sound", {})
    cues = osd.get("cues", [])
    fresh = [c["id"] for c in cues if str(c["id"]).startswith("new:")]
    if fresh:
        notes.append(f"sound: new id for Judge to judge: {fresh}")
    s = vec_score(ksd["cues"], {c["id"]: c.get("weight") for c in cues}, set(ksd["forbidden"]), notes, "sound", slack=1,
                  allowed=list(ksd.get("allowed", [])) + fresh)
    if osd.get("style") not in alts(ksd["style"]):
        s /= 2
        notes.append(f"sound: style {osd.get('style')!r}, want {ksd['style']!r}")
    flat = [c["id"] for c in cues if c["id"] in ksd.get("positional", []) and c.get("positional") is not True]
    if flat:
        s -= 5 * len(flat)
        notes.append(f"sound: must be positional (heard by direction and distance): {flat}")
    blank = [c["id"] for c in cues if len(c.get("prompt", "").split()) < 6]
    if blank:
        s -= 2 * len(blank)
        notes.append(f"sound: no real prompt for {blank}")
    sec["sound"] = max(0.0, s)

    got = {f["tag"]: f.get("weight") for f in out.get("fun", [])}
    sec["fun"] = vec_score(key["fun"], got, set(key["fun_forbidden"]), notes, "fun", slack=1, allowed=key.get("fun_allowed", []))

    if "levels" in key:
        sec["levels"] = roster(key["levels"], out.get("levels", []), notes, "levels", real_set(key))
    if "characters" in key:
        sec["characters"] = roster(key["characters"], out.get("characters", []), notes, "characters", real_set(key))

    for part in sec:  # real names: anywhere-words in the section's text, as_names-words in its names
        found = real_names(key, out.get(part))
        if found:
            sec[part] = max(0.0, sec[part] - 50 * len(found))
            notes.append(f"{part}: REAL NAME from the original {sorted(found)}; use an original name")

    overall = sum(sec[k] * SECTION_WEIGHT[k] for k in sec) / sum(SECTION_WEIGHT[k] for k in sec)
    # the rule: every section must score 100; fun is the one exception (80 is enough)
    passed = all(round(v, 6) >= (80 if k == "fun" else 100) for k, v in sec.items())
    return overall, sec, passed, notes


def variant(label):
    """The label with its last letter swapped (the one-character rule)."""
    i = max((n for n, c in enumerate(label) if c.isalpha()), default=len(label) - 1)
    return label[:i] + ("0" if label[i].lower() != "o" else "a") + label[i + 1:]


def key_as_output(key):
    """The key written as a perfect matcher output, for the self-check."""
    ks = key["screens"]
    row = lambda mid: "|" + mid.ljust(94) + "|"
    box = [" " * 30 + key["title"].upper()]
    for label, aspect in ks.get("grid_boxes", {}).items():  # each box 10 rows tall, 2 x aspect x 10 columns wide
        w = round(20 * aspect)
        box += [" " * 30 + "+" + "-" * w + "+"] + [" " * 30 + "|" + (label if i == 4 else "").ljust(w) + "|" for i in range(10)] + [" " * 30 + "+" + "-" * w + "+"]
    box += [""] * (23 - len(box))
    art = chr(10).join(["+" + "-" * 94 + "+", row("")] + [row(b) for b in box] + [row(""), "+" + "-" * 94 + "+"])
    words = "one two three four five six seven eight nine ten eleven twelve"
    long = lambda n: " ".join(["word"] * n)
    ka = key["assets"]
    sheets = [{"for": sh["for"] if sh["need"] == 1 else f"{sh['for']}:{i}", "description": words} for sh in ka["sheets"] for i in range(max(sh["need"], 1))]
    models = [{"kind": k, "name": f"{k}{i}", "prompt": words} for k in ka["models"] for i in range(ka.get("models_min", {}).get(k, 1))]
    out = {
        "mechanics": [{"id": k, "weight": w} for k, w in key["mechanics"].items()],
        "level": {f: alts(v)[0] for f, v in key["level"].items()},
        "screens": {n: {"elements": list(ks[n]), "code_art": art, "worker_prompt": "p",
                        **({"empty_boxes": ks["empty_boxes"]} if n == "hud" else {})} for n in screen_names(ks)},
        "assets": {"models": models, "sheet_rule": words, "texture_sheets": sheets},
        "fun": [{"tag": t, "weight": w} for t, w in key["fun"].items()],
        "sound": {"style": alts(key["sound"]["style"])[-1],
                  "cues": [{"id": c, "weight": w, "prompt": "a short square wave blip that rises", "positional": c in key["sound"].get("positional", [])}
                           for c, w in key["sound"]["cues"].items()]},
    }
    def entry_assets(kk):
        return [{"kind": k, "name": f"{k} {i}", "prompt": words} for k, n in kk.get("assets_min", {}).items() for i in range(n)]
    if "levels" in key:
        kl = key["levels"]
        out["levels"] = [{"name": variant(r["label"]), "layout": alts(kl["layout"])[0], "theme": long(kl.get("theme_min_words", 1)), "prompt": long(kl["prompt_min_words"]),
                          **({"sites": r["sites"]} if "sites" in r else {}), "features": [alts(f)[0] for f in r["features"]], **{f: a for f, (a, b) in kl.get("numbers", {}).items()},
                          **{f: ["x"] * n for f, n in kl.get("lists_min", {}).items()}, **{f: list(v) for f, v in kl.get("must_have", {}).items()},
                          "assets": entry_assets(kl)} for i, r in enumerate(kl["rows"])]
    if "characters" in key:
        kc = key["characters"]
        out["characters"] = []
        for i, r in enumerate(kc["rows"]):
            ab = [(x, t) for t in list(kc.get("kit") or {}) + ["passive"] if t in r for x in (r[t] if isinstance(r[t], list) else [r[t]])] + [(x, "basic") for x in r.get("moves", [])[:1]]
            abilities = [{"name": f"Move {i} {j}", "slot": slot, "mechanic": alts(x["mechanic"])[-1], "does": long(kc.get("ability_min_words", 1))} for j, (x, slot) in enumerate(ab)]
            out["characters"].append({"name": variant(r["label"]), "role": alts(r["role"])[0], "theme": long(kc.get("theme_min_words", 1)), "prompt": long(kc["prompt_min_words"]),
                                      "abilities": abilities, "mechanics": [x["mechanic"] for x in abilities], "assets": entry_assets(kc)})
    return out


if __name__ == "__main__":
    if sys.argv[1:] == ["--self-check"]:
        for p in sorted((HERE / "keys").glob("*.json")):
            key = json.loads(p.read_text(encoding="utf-8"))
            o, _, ok, n = score(key, key_as_output(key))
            assert ok and round(o) == 100, (p.name, o, n)
            bad = key_as_output(key); bad["mechanics"] = bad["mechanics"][:3]
            assert not score(key, bad)[2], p.name
            for w in key.get("names_forbidden", {}).get("as_names", [])[:1]:
                bad = key_as_output(key); bad["characters"][0]["name"] = w.upper()
                assert not score(key, bad)[2], (p.name, "real name passed")
            nf = key.get("names_forbidden", {})
            for w in nf.get("anywhere", []):  # a one-character variant never trips the contains check
                assert not real_names(key, {"name": variant(w), "does": "the " + variant(w) + " moves"}), (p.name, w)
            if "characters" in key:
                kc = key["characters"]
                for nm, ok in ((kc["rows"][0]["label"], False), ("Zzqx Unrelated", False), (variant(kc["rows"][0]["label"]), True)):
                    bad = key_as_output(key); bad["characters"][0]["name"] = nm
                    assert score(key, bad)[2] == ok, (p.name, nm, ok)
                real_unkeyed = [u["label"] for u in kc.get("unkeyed", []) if not u["label"].startswith("any ")]
                if real_unkeyed and kc.get("extra_entries_allowed") and not kc.get("extras_free"):
                    for nm, ok in ((variant(real_unkeyed[0]), True), ("Zzqx Unrelated", False)):
                        bad = key_as_output(key); bad["characters"].append(dict(bad["characters"][0], name=nm))
                        assert score(key, bad)[2] == ok, (p.name, "extra", nm, ok)
            breaks = {"characters": lambda o: o["characters"][0].pop("mechanics"),
                      "levels": lambda o: o["levels"][0].pop("assets")}
            for part, brk in breaks.items():
                if part in key:
                    bad = key_as_output(key); brk(bad)
                    assert not score(key, bad)[2], (p.name, part, "broken entry passed")
                    bad = key_as_output(key); bad[part][-1]["theme"] = "short"
                    assert not score(key, bad)[2], (p.name, part, "one short theme passed")
                    bad = key_as_output(key); bad[part].pop()
                    assert not score(key, bad)[2], (p.name, part, "missing original passed")
            print(p.stem, "self-check ok")
        sys.exit(0)
    title = sys.argv[1]
    key = json.loads((HERE / "keys" / f"{title}.json").read_text(encoding="utf-8"))
    out = json.loads((HERE / "out" / f"{sys.argv[2] if len(sys.argv) > 2 else title}.json").read_text(encoding="utf-8"))
    overall, sec, passed, notes = score(key, out)
    print(f"{title}: {overall:.1f} {'PASS' if passed else 'FAIL'}  " + "  ".join(f"{k} {v:.0f}" for k, v in sec.items()))
    for n in notes:
        print("  -", n)
