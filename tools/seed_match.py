"""Seed estimate match scores (owner decision 2): every streamer and room record in library/prompts.json with no
"match" gets each current part scored at its preset's judged score (library/pregen/answers/<area>.json "_score",
out of 10) times 10, and "match_est": true. A record is found in the answers by its key, else by an answer's
"_aliases". Parts as the engine's Lib::part_names (engine/core/library.cpp).

    python tools/seed_match.py           dry run: counts per band, nothing written
    python tools/seed_match.py --write   writes prompts.json (re-read right before writing)
STREAM_LIBRARY points at another library folder (a scratch copy). Stdlib only.
"""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARY = os.environ.get("STREAM_LIBRARY") or os.path.join(ROOT, "library")
INDEX = os.path.join(ROOT, "assets", "index.json")
BANDS = ("above 90", "80-90", "under 80", "no judged score")


def _norm(text):
    return " ".join(str(text).lower().split())


def _item_name(it):
    if "glb" in it:
        f = str(it["glb"]).rsplit("/", 1)[-1]
        return f.rsplit(".", 1)[0] if "." in f else f
    s = it.get("s")
    return "posters" if isinstance(s, list) and s and min(s) <= 0.02 else ""


def part_names(area, rec, index):
    out = []
    add = lambda p: p and p not in out and out.append(p)
    if area == "streamer" and isinstance(rec.get("actor"), str):
        values = list((rec.get("swap") or {}).values())
        for e in index:
            if e.get("kind") == "actor" and (e.get("path") == rec["actor"] or e.get("path") in values):
                for p in e.get("parts", {}):
                    add(p)
        add("body")
    elif area == "room":
        for it in rec.get("items", []):
            add(_item_name(it))
        add("shell")
    return out


def scores(area):
    path = os.path.join(LIBRARY, "pregen", "answers", area + ".json")
    answers = json.load(open(path, encoding="utf-8")) if os.path.exists(path) else {}
    out = {}
    for k, v in answers.items():
        if isinstance(v.get("_score"), (int, float)):
            for a in v.get("_aliases", []):
                out.setdefault(_norm(a), v["_score"])
    for k, v in answers.items():  # a key beats an alias
        if isinstance(v.get("_score"), (int, float)):
            out[_norm(k)] = v["_score"]
    return out


def band(s):
    return BANDS[3] if s is None else BANDS[0] if s > 90 else BANDS[1] if s >= 80 else BANDS[2]


def seed(lib, index):
    counts = {}
    for area in ("streamer", "room"):
        sc, counts[area] = scores(area), dict.fromkeys(BANDS, 0)
        for key, rec in lib.get(area, {}).items():
            if not isinstance(rec, dict) or "match" in rec:
                continue
            s = sc.get(_norm(key))
            s = None if s is None else max(0, min(100, round(s * 10)))
            counts[area][band(s)] += 1
            if s is not None:
                rec["match"] = {p: float(s) for p in part_names(area, rec, index)}
                rec["match_est"] = True
    return counts


if __name__ == "__main__":
    write = "--write" in sys.argv[1:]
    prompts = os.path.join(LIBRARY, "prompts.json")
    index = json.load(open(INDEX, encoding="utf-8"))
    lib = json.load(open(prompts, encoding="utf-8"))
    counts = seed(lib, index)
    for area, c in counts.items():
        print("%-8s %s" % (area, ", ".join("%s: %d" % (b, n) for b, n in c.items())))
    if write:
        lib = json.load(open(prompts, encoding="utf-8"))  # re-read right before writing
        seed(lib, index)
        with open(prompts + ".tmp", "w", encoding="utf-8") as f:
            f.write(json.dumps(lib, indent="\t", sort_keys=True))
        os.replace(prompts + ".tmp", prompts)
        print("written:", prompts)
    else:
        print("dry run: nothing written (--write writes)")
