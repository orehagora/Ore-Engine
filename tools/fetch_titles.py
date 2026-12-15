#!/usr/bin/env python3
"""Gather video game titles into library/titles/all_titles.jsonl.

Steam rows come from the index built by fetch_steam_titles.py. Use
--steam-only to refresh Steam rows while preserving the other sources.
Wikidata responses are cached in library/titles/raw/ for subsequent runs.
HTTP goes through the curl binary because Python 3.9 on this Windows box fails the TLS chain check."""
import argparse, json, os, re, subprocess, sys, time, unicodedata, urllib.parse

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "library", "titles")
RAW = os.path.join(ROOT, "raw")
UA = "title-list-fetch/1.0"
WINDOW = 4000000  # QID-number window; split in halves when a window times out
MAXQ = 160000000
PAUSE = 5
os.makedirs(RAW, exist_ok=True)


def get(url, params=None, accept="application/json", timeout=120, tries=3):
    """One polite request, up to 3 tries with backoff. Returns text or None."""
    cmd = ["curl", "-s", "-m", str(timeout), "-A", UA, "-H", "Accept: " + accept,
           "-w", "\n%{http_code}"]
    cmd += (["-G"] + sum([["--data-urlencode", "%s=%s" % kv] for kv in params.items()], [])) if params else []
    cmd.append(url)
    for i in range(tries):
        try:
            out = subprocess.run(cmd, capture_output=True, timeout=timeout + 10).stdout.decode("utf-8", "replace")
            body, _, code = out.rpartition("\n")
            if code == "200":
                return body
            print("  HTTP %s from %s" % (code, url.split("?")[0]), file=sys.stderr)
            if code.startswith("4") and code != "429":
                return None  # retrying a client error will not help
        except Exception as e:  # noqa
            print("  error %s" % e, file=sys.stderr)
        time.sleep(15 * (i + 1))
    return None


def steam():
    p = os.path.join(ROOT, "..", "steam_titles.json")
    if not os.path.exists(p):
        return []
    with open(p, encoding="utf-8") as f:
        data = json.load(f)
    details_path = os.path.join(ROOT, "..", "steam_title_details.json")
    details = {}
    if os.path.isfile(details_path):
        with open(details_path, encoding="utf-8") as f:
            details = json.load(f)["apps"]
    results = []
    for appid, name in data["apps"].items():
        record = details.get(appid, {})
        release = (record.get("original_release_date") or record.get("steam_release_date")
                   or record.get("census_release_date"))
        results.append({"name": name, "year": int(release[:4]) if release else None,
                        "platforms": record.get("platforms", []),
                        "genres": record.get("genres") or record.get("steam_genre_tags", []),
                        "kind": "game", "ids": {"steam": int(appid)},
                        "steam_reviews": data["reviews"][appid], "sources": ["steam"]})
    return results


# Joining labels of platform/genre inside the big query times out, so each stream is a light query:
# names, dates, platform ids, genre ids (paged, ordered by item), then ids are resolved to labels in small batches.
_V = "?i wdt:P31 wd:Q7889 . "
_N = 'xsd:integer(STRAFTER(STR(?i),"/Q"))'
STREAMS = {
    "names": 'SELECT ?i ?l WHERE { ' + _V + '%s ?i rdfs:label ?l FILTER(lang(?l) IN ("en","mul")) }',  # "mul" = language-neutral label, now common
    "dates": "SELECT ?i ?d WHERE { " + _V + "%s ?i wdt:P577 ?d }",
    "plats": "SELECT ?i ?x WHERE { " + _V + "%s ?i wdt:P400 ?x }",
    "genres": "SELECT ?i ?x WHERE { " + _V + "%s ?i wdt:P136 ?x }",
}


def sparql(path, query, tries=3):
    """Cached SPARQL call; returns bindings, or None if it failed."""
    if not os.path.exists(path):
        time.sleep(PAUSE)
        body = get("https://query.wikidata.org/sparql", {"query": query, "format": "json"},
                   "application/sparql-results+json", 170, tries)
        try:
            json.loads(body or "")  # a response cut off mid-stream must not be cached
        except ValueError:
            return None
        open(path, "w", encoding="utf-8").write(body)
    return json.load(open(path, encoding="utf-8"))["results"]["bindings"]


def window(name, lo, hi):
    """Rows of one stream for items with QID number in [lo, hi); halves the window on failure."""
    q = STREAMS[name] % ("FILTER(%s >= %d && %s < %d)" % (_N, lo, _N, hi))
    big = hi - lo > 250000
    b = sparql(os.path.join(RAW, "wd_%s_%09d_%09d.json" % (name, lo, hi)), q, 1 if big else 3)
    if b is not None:
        return b
    if not big:
        return None
    mid = (lo + hi) // 2
    left = window(name, lo, mid)
    right = window(name, mid, hi) if left is not None else None
    return None if right is None else left + right


def qid(r, k):
    return r[k]["value"].rsplit("/", 1)[-1]


def wikidata():
    data = {}
    for name, q in STREAMS.items():
        rows = []
        for lo in range(0, MAXQ, WINDOW):
            b = window(name, lo, lo + WINDOW)
            if b is None:
                print("wikidata: stream %s failed in QID window %d; stopping (cache kept, rerun resumes)" % (name, lo))
                return [], False
            rows += b
        print("wikidata %s: %d rows" % (name, len(rows)))
        data[name] = rows
    ids = sorted({qid(r, "x") for k in ("plats", "genres") for r in data[k]})
    labels = {}
    for n in range(0, len(ids), 400):
        chunk = ids[n:n + 400]
        q = 'SELECT ?x ?l WHERE { VALUES ?x { %s } ?x rdfs:label ?l FILTER(lang(?l) IN ("en","mul")) }' %             " ".join("wd:" + i for i in chunk)
        b = sparql(os.path.join(RAW, "wd_labels_%05d.json" % n), q)
        if b is None:
            print("wikidata: label batch failed; stopping")
            return [], False
        for r in b:  # an English label wins over a "mul" one
            if r["l"].get("xml:lang") == "en" or qid(r, "x") not in labels:
                labels[qid(r, "x")] = r["l"]["value"]
    items = {}
    for r in sorted(data["names"], key=lambda r: r["l"].get("xml:lang") == "en"):  # en rows last, so they win
        items[qid(r, "i")] = {"name": r["l"]["value"], "year": None, "platforms": set(), "genres": set(),
                              "ids": {"wikidata": qid(r, "i")}, "sources": ["wikidata"]}
    for r in data["dates"]:
        e = items.get(qid(r, "i"))
        m = re.match(r"(-?\d{1,4})-", r["d"]["value"])
        if e and m:
            y = int(m.group(1))
            e["year"] = y if e["year"] is None else min(e["year"], y)
    for k, f in (("plats", "platforms"), ("genres", "genres")):
        for r in data[k]:
            e, l = items.get(qid(r, "i")), labels.get(qid(r, "x"))
            if e and l:
                e[f].add(l)
    out = list(items.values())
    for e in out:
        e["platforms"], e["genres"] = sorted(e["platforms"]), sorted(e["genres"])
    return out, True


def norm(s):
    s = unicodedata.normalize("NFKD", s).lower()
    return re.sub(r"[^a-z0-9]+", "", "".join(c for c in s if not unicodedata.combining(c)))


def merge(entries):
    out, idx = [], {}
    for e in entries:
        k = (norm(e["name"]), e["year"]) if e["year"] is not None and norm(e["name"]) else None
        t = idx.get(k) if k else None
        if t is None:
            out.append(e)
            if k:
                idx[k] = e
            continue
        # same name+year but a different id from the same source: two distinct items, keep apart
        if any(s in t["ids"] and t["ids"][s] != e["ids"][s] for s in e["ids"]):
            out.append(e)
            continue
        t["ids"].update(e["ids"])
        t["platforms"] = sorted(set(t["platforms"]) | set(e["platforms"]))
        t["genres"] = sorted(set(t["genres"]) | set(e["genres"]))
        t["sources"] = sorted(set(t["sources"]) | set(e["sources"]))
        if t.get("kind") == "unknown" and "kind" not in e:
            t.pop("kind")
    return out


def write_titles(path, entries):
    temp = path + ".tmp"
    with open(temp, "w", encoding="utf-8", newline="\n") as f:
        for e in entries:
            f.write(json.dumps(e, ensure_ascii=False) + "\n")
    os.replace(temp, path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--steam-only", action="store_true", help="Refresh Steam rows and keep other sources")
    args = parser.parse_args()
    path = os.path.join(ROOT, "all_titles.jsonl")
    steam_rows = steam()
    print("steam: %d" % len(steam_rows))
    if args.steam_only:
        if not steam_rows:
            parser.error("Steam index is missing. Run tools/fetch_steam_titles.py first.")
        existing = []
        if os.path.isfile(path):
            with open(path, encoding="utf-8") as f:
                for line in f:
                    row = json.loads(line)
                    if "steam" in row.get("ids", {}):
                        row["ids"].pop("steam")
                        row.pop("steam_reviews", None)
                        row["sources"] = [source for source in row["sources"] if source != "steam"]
                        if not row["sources"]:
                            continue
                    existing.append(row)
        entries = existing + steam_rows
    else:
        wd, complete = wikidata()
        print("wikidata items with English label: %d (complete=%s)" % (len(wd), complete))
        entries = merge(steam_rows + wd)
    write_titles(path, entries)
    print("total: %d" % len(entries))


if __name__ == "__main__":
    main()
