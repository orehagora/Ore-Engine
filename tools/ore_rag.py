import argparse
import json
import math
import pickle
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LIB = ROOT / "library"
OUT = ROOT / "work" / "local-ai" / "ore-rag"
VENV = ROOT / "work" / "local-ai" / "venv" / "Scripts" / "python.exe"
sys.path.insert(0, str(ROOT / "tools" / "ore_matcher"))
from match import lookup
from prepare import norm, OUT as MATCHER_OUT

PIECE = 1800
K1, B = 1.4, 0.75


NEEDS = LIB / "mechanic_needs"


def mechanic_files():
    return (sorted(NEEDS.glob("new_ids_*.json")) + sorted((NEEDS / "games").glob("*.json"))
            + sorted((NEEDS / "asbuilt").glob("*.json")))


def mechanic_chunks(files, *, studio=False):
    table = defaultdict(lambda: {"what": [], "group": set(), "same_as": set(), "games": set(), "built": [], "status": ""})

    def add(mid, what=None, group=None, same=None, game=None):
        row = table[mid]
        if what and what not in row["what"] and len(row["what"]) < 3:
            row["what"].append(what)
        for key, value in (("group", group), ("same_as", same), ("games", game)):
            if value and value != mid:
                row[key].add(value)
        return row

    for path in files:
        data = json.loads(path.read_text(encoding="utf-8-sig"))
        if path == LIB / "mechanics.json":
            for m in data["mechanics"]:
                row = add(m["id"], m.get("notes") or m.get("name"), m.get("group") or m.get("category"))
                row["status"] = f"catalogue {m.get('status', '')}; code: {m.get('where', '')}; bot: {m.get('bot', '')}"
        elif path == LIB / "title_mechanic_requirements.json":
            for slug, t in data["titles"].items():
                for m in t["mechanics"]:
                    add(m["id"], m.get("purpose"), m.get("group"), m.get("catalogue_id"), slug)
        elif path.name.startswith("new_ids_"):
            for mid, what in data.items():
                add(mid, what)
        elif path.parent.name == "games":
            for a in data.get("atoms", []):
                add(a["id"], a.get("what"), a.get("group"), a.get("existing_id"), data.get("key", path.stem))
        else:
            for a in data.get("atoms", []):
                add(a["id"], a.get("what"))["built"].append(data.get("file", path.stem))
    out = []
    for mid, row in table.items():
        coded = bool(row["built"] or row["status"].startswith("catalogue done;"))
        if studio:
            out.append(dict(id=mid, coded=coded, groups=sorted(row["group"]),
                            aliases=sorted(row["same_as"]), games=sorted(row["games"]),
                            sources=sorted(set(row["built"])), notes=" / ".join(row["what"])))
            continue
        state = row["status"] or ("built in " + ", ".join(row["built"]) if row["built"] else "researched, not built")
        if row["built"] and row["status"]:
            state += "; built in " + ", ".join(row["built"])
        games = sorted(row["games"])
        text = (f"{mid} [{state}] " + " / ".join(row["what"])
                + (f" | group: {', '.join(sorted(row['group']))}" if row["group"] else "")
                + (f" | same as: {', '.join(sorted(row['same_as']))}" if row["same_as"] else "")
                + (f" | used by {len(games)} games: {', '.join(games[:12])}" if games else ""))
        out.append({"source": "mechanics", "heading": mid, "title": None, "kind": "mechanic", "mechanic": mid,
                    "built": coded, "text": text})
    return out


def sources():
    md = sorted((LIB / "titles" / "games").glob("*.md")) + sorted((LIB / "titles").glob("*.md"))
    md += [LIB / "MECHANIC_TREE.md", LIB / "matching" / "LESSONS.md"] + sorted(NEEDS.glob("*.md"))
    js = [LIB / "mechanics.json", LIB / "title_mechanic_requirements.json"] + mechanic_files()
    js += sorted((LIB / "matching" / "keys").glob("*.json")) + sorted((LIB / "matching" / "out").glob("*_pass.json"))
    js += sorted((LIB / "games").glob("*.json"))
    return [p for p in md + js if p.is_file()]


def signature(files):
    return [(p.as_posix(), p.stat().st_mtime_ns, p.stat().st_size) for p in files]


def known_map():
    path = MATCHER_OUT / "data.json"
    return json.loads(path.read_text(encoding="utf-8"))["known"] if path.is_file() else {}


def tokens(text):
    return re.findall(r"[^\W_]+", text.lower())


def pieces(text):
    text = text.strip()
    while len(text) > PIECE:
        cut = text.rfind("\n", 0, PIECE)
        cut = cut if cut > PIECE // 3 else PIECE
        yield text[:cut].strip()
        text = text[cut:].strip()
    if text:
        yield text


def md_chunks(path, known):
    rel = path.relative_to(ROOT).as_posix()
    own = path.stem if path.parent.name == "games" else None
    title, heading, body = own, path.stem, []
    out = []

    def flush():
        for part in pieces("\n".join(body)):
            out.append({"source": rel, "heading": heading, "title": title, "kind": "research", "text": part})

    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = re.match(r"^(#{1,3})\s+(.*)", line)
        if m:
            flush()
            body, heading = [], m.group(2).strip()
            if not own and len(m.group(1)) <= 3:
                hit = known.get(norm(heading))
                if hit or len(m.group(1)) == 2:
                    title = hit
            continue
        body.append(line)
    flush()
    return out


def json_chunks(path):
    rel = path.relative_to(ROOT).as_posix()
    data = json.loads(path.read_text(encoding="utf-8-sig"))
    if path.name == "title_mechanic_requirements.json":
        out = []
        for slug, t in data["titles"].items():
            lines = [f"{m.get('catalogue_id') or m['id']}: {m.get('purpose', '')}" for m in t["mechanics"]]
            for part in pieces("\n".join(lines)):
                out.append({"source": rel, "heading": f"{slug} mechanic list", "title": slug, "kind": "requirements",
                            "text": part})
        return out
    if path.parent.name == "keys" or path.parent.name == "out":
        slug = path.stem.removesuffix("_pass")
        kind = "answer key" if path.parent.name == "keys" else "passed match"
        return [{"source": rel, "heading": f"{slug} {kind}", "title": slug, "kind": kind, "text": part}
                for part in pieces(json.dumps(data, ensure_ascii=False, indent=0))]
    slug = re.sub(r"-[0-9a-f]{8}$", "", path.stem).replace("-", "_")
    return [{"source": rel, "heading": f"built Ore game {path.stem}", "title": slug, "kind": "built game", "text": part}
            for part in pieces(json.dumps(data, ensure_ascii=False, indent=0))]


def build(files):
    known = known_map()
    mech = set(mechanic_files()) | {LIB / "mechanics.json", LIB / "title_mechanic_requirements.json"}
    chunks = mechanic_chunks([p for p in files if p in mech])
    for p in files:
        if p.suffix == ".md":
            chunks += md_chunks(p, known)
        elif p not in mech or p == LIB / "title_mechanic_requirements.json":
            chunks += json_chunks(p)
    tfs, df = [], Counter()
    for c in chunks:
        tf = Counter(tokens(c["heading"] + " " + c["text"]))
        tfs.append(tf)
        df.update(tf.keys())
    post = defaultdict(list)
    for i, tf in enumerate(tfs):
        for w, n in tf.items():
            post[w].append((i, n))
    lens = [sum(tf.values()) for tf in tfs]
    index = {"mechanic_total": sum(c["kind"] == "mechanic" for c in chunks), "sig": signature(files), "chunks": chunks, "post": dict(post), "df": dict(df), "lens": lens,
             "avg": sum(lens) / max(1, len(lens))}
    OUT.mkdir(parents=True, exist_ok=True)
    with open(OUT / "index.pkl", "wb") as f:
        pickle.dump(index, f)
    return index


def load_index(rebuild=False):
    files = sources()
    path = OUT / "index.pkl"
    if path.is_file() and not rebuild:
        with open(path, "rb") as f:
            index = pickle.load(f)
        if index["sig"] == signature(files) and path.stat().st_mtime_ns >= Path(__file__).stat().st_mtime_ns:
            return index
    return build(files)


def bm25(index, query):
    n = len(index["chunks"])
    scores = defaultdict(float)
    for w in set(tokens(query)):
        rows = index["post"].get(w)
        if not rows:
            continue
        idf = math.log(1 + (n - len(rows) + 0.5) / (len(rows) + 0.5))
        for i, tf in rows:
            scores[i] += idf * tf * (K1 + 1) / (tf + K1 * (1 - B + B * index["lens"][i] / index["avg"]))
    return scores


def ore_matcher(prompt):
    try:
        import torch
        from match import match
        return match(prompt)
    except ImportError:
        pass
    if VENV.is_file() and (MATCHER_OUT / "model.pt").is_file():
        run = subprocess.run([str(VENV), str(ROOT / "tools/ore_matcher/match.py"), prompt], capture_output=True,
                             text=True, encoding="utf-8", timeout=120, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        if run.returncode == 0:
            return json.loads(run.stdout)
        why = "Ore Matcher failed: " + run.stderr.strip()[-300:]
    else:
        why = "no torch and no Ore Matcher venv or model.pt"
    name, slug = lookup(prompt, known_map())
    return {"known": slug is not None, "known_title": slug, "route": "known" if slug else "unseen",
            "closest_titles": [], "closest_keys": [], "mechanics": [], "not_assessed": why}


def retrieve(prompt, top=16, blind=False, rebuild=False, matcher=None, *, index=None):
    if index is None or rebuild:
        index = load_index(rebuild)
    m = matcher if matcher is not None else ore_matcher(prompt)
    known = m.get("known_title")
    near = {r["title"]: r["score"] for r in m.get("closest_titles", []) + m.get("closest_keys", [])}
    mech = {x["id"].removeprefix("new:"): x["weight"] for x in m.get("mechanics", [])}
    query = " ".join([prompt] + [known or ""] + list(near) + list(mech))
    raw = bm25(index, query)
    top_raw = max(raw.values(), default=1.0) or 1.0
    scored = []
    for i, c in enumerate(index["chunks"]):
        s = raw.get(i, 0.0) / top_raw
        if c["title"] and c["title"] == known:
            s += 2.0
        elif c["title"] in near:
            s += max(0.0, near[c["title"]]) * 1.2
        if c["source"].startswith("library/titles/games/"):
            s += 0.3
        if c.get("built"):
            s += 0.15
        if c.get("mechanic") in mech:
            s += 0.4 + 0.2 * mech[c["mechanic"]]
        if blind and known and c["title"] == known and c["kind"] in ("answer key", "passed match"):
            continue
        if s > 0:
            scored.append((s, i))
    scored.sort(reverse=True)
    picked, per_source, per_title = [], Counter(), Counter()
    for s, i in scored:
        c = index["chunks"][i]
        group = (c["title"] or c["source"], c["kind"])
        if c["kind"] == "mechanic" or per_source[c["source"]] >= 3 or per_title[group] >= 2:
            continue
        per_source[c["source"]] += 1
        per_title[group] += 1
        picked.append(dict(c, score=round(s, 3)))
        if len(picked) >= top:
            break
    mechs = [dict(c, score=round(s, 3)) for s, i in scored if (c := index["chunks"][i])["kind"] == "mechanic"][:20]
    return {"prompt": prompt, "matcher": {k: m.get(k) for k in ("route", "known_title", "closest_keys", "closest_titles", "not_assessed")},
            "research": picked, "mechanics": mechs, "mechanic_total": index["mechanic_total"]}


def pack(result, chars=900):
    m = result["matcher"]
    lines = [f"# Ore research pack for {json.dumps(result['prompt'], ensure_ascii=False)}",
             "Retrieved from our researched games and mechanics catalogue (tools/ore_rag.py). Read this before matching or planning.",
             *([f"MATCHER NOT ASSESSED: {m['not_assessed']}. Only title lookup and word search ran; closest titles and mechanic weights are missing."] if m.get("not_assessed") else []),
             f"Route: {m['route']}; known title: {m['known_title'] or 'none'}",
             "Closest titles: " + ", ".join(f"{r['title']} {r['score']}" for r in (m.get('closest_titles') or [])),
             "Closest keys: " + ", ".join(f"{r['title']} {r['score']}" for r in (m.get('closest_keys') or [])),
             "", "## Research"]
    for c in result["research"]:
        lines += [f"### {c['heading']} ({c['source']}, {c['kind']})", c["text"][:chars], ""]
    lines += [f"## Closest of our {result['mechanic_total']} researched mechanics (built ones: extend, never write a second copy)"]
    for c in result["mechanics"]:
        lines.append("- " + c["text"][:400])
    return "\n".join(lines)


GAME_PROMPT = re.compile(r"game_prompt(?:_rehearsal)?\s*:\s*\"?([^\"\n]+)\"?", re.I)


def hook():
    data = json.loads(sys.stdin.read() or "{}")
    found = GAME_PROMPT.search(data.get("prompt", ""))
    if not found:
        return
    try:
        print(pack(retrieve(found.group(1).strip(), blind=True)))
    except Exception as error:
        print(f"Ore research pack NOT RUN for {found.group(1).strip()!r}: {error!r}. Run python tools/ore_rag.py --rebuild before matching.")


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    ap = argparse.ArgumentParser()
    ap.add_argument("prompt", nargs="*")
    ap.add_argument("--top", type=int, default=16)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--blind", action="store_true")
    ap.add_argument("--vector-out", type=Path, help="Save the same matcher result beside the research pack")
    ap.add_argument("--rebuild", action="store_true")
    ap.add_argument("--hook", action="store_true")
    a = ap.parse_args()
    if a.hook:
        return hook()
    if not a.prompt:
        index = load_index(a.rebuild)
        print(f"ore rag index: {len(index['chunks'])} chunks, {index['mechanic_total']} mechanics, from {len(index['sig'])} files")
        return
    prompt = " ".join(a.prompt)
    vector = ore_matcher(prompt) if a.vector_out else None
    if vector is not None and vector.get("not_assessed"):
        ap.error(vector["not_assessed"])
    r = retrieve(prompt, a.top, a.blind, a.rebuild, matcher=vector)
    if a.vector_out:
        with a.vector_out.open("x", encoding="utf-8") as target:
            json.dump(vector, target, indent=1, ensure_ascii=False)
    print(json.dumps(r, indent=1, ensure_ascii=False) if a.json else pack(r))


if __name__ == "__main__":
    main()
