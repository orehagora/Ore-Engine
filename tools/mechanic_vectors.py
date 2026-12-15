"""Mechanics as vectors: where does a prompt fall among the mechanics?

python tools/mechanic_vectors.py tetris [--min 90] [--all]

Default space: library/mechanics.json (the coded catalogue). --all adds every distinct mechanic id from
library/title_mechanic_requirements.json (the per-title breakdowns, mostly not coded yet); an id seen in
several titles is one vector from all its purposes.
Each mechanic is a TF-IDF vector of its name, id, category/group, words and notes/purpose; the prompt is
expanded (EXPAND). Score = share of the mechanic's vector inside the prompt's words (100 = all of it).
shortcut: lexical TF-IDF, not a semantic embedding (no model installed); a title needs an EXPAND
entry to land anywhere. Upgrade to an embedding model when one can be installed.
"""
import json, math, re, sys
from collections import Counter, defaultdict
from pathlib import Path

EXPAND = {  # what the title means in mechanic words (from tetris_fun_mechanics.md)
    "tetris": "falling blocks falling pieces tetromino four square pieces seven shapes well grid rows lines line clear "
              "full rows turn rotate piece slide soft drop gravity fall speed level up lines next piece preview "
              "random pieces stack top out game over score line score high score top score best score table endless "
              "puzzle start level select",
}
MIN_SHARED = 3  # a mechanic must touch the prompt in 3+ distinct words; one or two generic words ("level", "drop") are not relatedness
STOP = set("a an the of and or to in on at by for with is it its as be from that this each one when are".split())


def tokens(text):
    return [w for w in re.findall(r"[a-z0-9]+", text.lower()) if w not in STOP and len(w) > 1]


def catalogue():
    ms = json.loads(Path("library/mechanics.json").read_text(encoding="utf-8"))["mechanics"]
    return [{"id": m["id"], "src": "catalogue", "info": f"{m.get('category')}, {m.get('status')}",
             "text": " ".join([m.get("name", ""), m["id"].replace("-", " "), m.get("category", ""),
                               " ".join(m.get("words", [])), m.get("notes", "") or ""])} for m in ms]


def title_atoms():
    titles = json.loads(Path("library/title_mechanic_requirements.json").read_text(encoding="utf-8"))["titles"]
    texts, seen, cat = defaultdict(set), Counter(), {}
    for t in titles.values():
        for m in t.get("mechanics", []):
            texts[m["id"]].add(" ".join([m["id"].replace("-", " "), m.get("group", ""), m.get("purpose", "")]))
            seen[m["id"]] += 1
            cat[m["id"]] = m.get("catalogue_id") or cat.get(m["id"])
    return [{"id": i, "src": "titles", "info": f"{seen[i]} titles" + (f", coded as {cat[i]}" if cat[i] else ", not mapped"),
             "text": " ".join(texts[i])} for i in texts]


def rank(prompt, items):
    docs = [Counter(tokens(x["text"])) for x in items]
    df = Counter(w for d in docs for w in d)
    idf = {w: math.log((1 + len(docs)) / (1 + n)) + 1 for w, n in df.items()}
    def vec(c):  # sparse: {word: weight}, unit length
        v = {w: (1 + math.log(n)) * idf[w] for w, n in c.items() if w in idf}
        norm = math.sqrt(sum(x * x for x in v.values())) or 1
        return {w: x / norm for w, x in v.items()}
    q = vec(Counter(tokens(EXPAND.get(prompt.lower().strip(), prompt))))
    # score: how much of the mechanic's own vector lies in the prompt's word directions (0-100, absolute);
    # cos (mechanic vs whole prompt) only orders ties, since one part of a game can never match all of it
    out = []
    for d, x in zip(docs, items):
        v = vec(d)
        shared = [w for w in v if w in q]
        inside = math.sqrt(sum(v[w] ** 2 for w in shared)) if len(shared) >= MIN_SHARED else 0
        out.append((round(100 * inside), sum(a * q.get(w, 0) for w, a in v.items()), x))
    return sorted(out, key=lambda r: (-r[0], -r[1]))


if __name__ == "__main__":
    args = sys.argv[1:]
    floor = float(args[args.index("--min") + 1]) if "--min" in args else 90
    prompt = " ".join(a for i, a in enumerate(args) if not a.startswith("--") and (i == 0 or args[i - 1] != "--min"))
    items = catalogue() + (title_atoms() if "--all" in args else [])
    assert rank(items[0]["text"], items)[0][2] is items[0]  # self-check: a mechanic's own text ranks itself first
    ranked = rank(prompt, items)
    print(f"{len(items)} mechanics in the space")
    for score, c, x in ranked:
        if score >= floor:
            print(f"{score:3d}  cos {c:.3f}  {x['id']}  [{x['src']}: {x['info']}]")
    print("-- next below the line:")
    for score, c, x in [r for r in ranked if r[0] < floor][:8]:
        print(f"{score:3d}  cos {c:.3f}  {x['id']}  [{x['src']}: {x['info']}]")
