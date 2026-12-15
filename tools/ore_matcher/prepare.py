import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LIB = ROOT / "library"
OUT = ROOT / "work" / "local-ai" / "ore-matcher"
MIN_COUNT = 3
GOLD_W = {3: 1.0, 2: 0.7, 1: 0.45}


def load(p):
    return json.loads(Path(p).read_text(encoding="utf-8"))


def norm(s):
    s = str(s).lower().replace("&", " and ").replace("_", " ")
    return " ".join(re.findall(r"[^\W_]+", s))


def slug_of(s):
    return norm(s).replace(" ", "_")


def main():
    cat = load(LIB / "mechanics.json")["mechanics"]
    cat_ids = {m["id"] for m in cat}
    reqs = load(LIB / "title_mechanic_requirements.json")["titles"]
    steam = load(LIB / "steam_title_details.json")
    tag_names = steam["tag_names"]
    apps = steam["apps"]
    facts = load(LIB / "steam_reference_facts.json")
    keys = {p.stem: load(p) for p in sorted((LIB / "matching" / "keys").glob("*.json"))}
    passes = {p.stem[:-5]: load(p) for p in sorted((LIB / "matching" / "out").glob("*_pass.json"))}

    count, group_votes = Counter(), defaultdict(Counter)
    for t in reqs.values():
        for m in t["mechanics"]:
            lid = m.get("catalogue_id") or m["id"]
            count[lid] += 1
            group_votes[lid][m.get("group") or "other"] += 1
    for m in cat:
        group_votes[m["id"]][m.get("group") or m.get("category") or "other"] += 3
    gold_ids = {i for k in keys.values() for i in k["mechanics"]} | {m["id"] for o in passes.values() for m in o.get("mechanics", [])}
    labels = sorted(cat_ids | {i for i, n in count.items() if n >= MIN_COUNT} | gold_ids)
    label_set = set(labels)
    label_group = {i: (group_votes[i].most_common(1)[0][0] if group_votes[i] else "other") for i in labels}
    groups = sorted(set(label_group.values()))

    titles = {}

    def rec(slug):
        if slug not in titles:
            titles[slug] = {"slug": slug, "names": [slug.replace("_", " ")], "tags": [], "world": "", "targets": {},
                            "purposes": [], "gold": None, "key": None}
        return titles[slug]

    for slug, t in reqs.items():
        r = rec(slug)
        for m in t["mechanics"]:
            lid = m.get("catalogue_id") or m["id"]
            if lid in label_set:
                r["targets"][lid] = 1.0
            if m.get("purpose"):
                r["purposes"].append([lid if lid in label_set else None, m["id"].replace("-", " ") + ". " + m["purpose"]])

    fact_by_name = {norm(f["title"]): f for f in facts.values()}
    for app_id, a in apps.items():
        slug = a.get("ore_title")
        if not slug:
            continue
        r = rec(slug)
        r["names"].append(a["name"])
        r["tags"] += [tag_names.get(str(x), "") for x in a.get("tag_ids") or []] + (a.get("genres") or []) + (a.get("modes") or [])
        f = facts.get(app_id) or fact_by_name.get(norm(a["name"]))
        if f:
            r["names"] += [x["name"] for x in f.get("aliases") or []]
            r["world"] = (f.get("world_structure") or {}).get("kind", "")

    for slug, k in keys.items():
        r = rec(slug)
        r["key"] = slug
        r["names"] += [k["title"]] + k.get("aliases", [])
        r["gold"] = {i: GOLD_W.get(w, 0.45) for i, w in k["mechanics"].items()}
    for slug, o in passes.items():
        r = rec(slug)
        r["names"].append(o.get("title", slug))
        if r["gold"] is None:
            r["gold"] = {m["id"]: GOLD_W.get(m.get("weight"), 0.45) for m in o.get("mechanics", []) if m.get("id") in label_set}
        r["pass_gold"] = {m["id"]: GOLD_W.get(m.get("weight"), 0.45) for m in o.get("mechanics", []) if m.get("id") in label_set}

    cat_by_id = {m["id"]: m for m in cat}
    for r in titles.values():
        r["names"] = list(dict.fromkeys(n for n in r["names"] if n))
        r["tags"] = list(dict.fromkeys(t for t in r["tags"] if t))
        if r["gold"]:
            for i in r["gold"]:
                m = cat_by_id.get(i)
                if m:
                    r["purposes"].append([i, " ".join([m.get("name", ""), " ".join(m.get("words", []))])])

    atoms = [[" ".join([m.get("name", ""), m["id"].replace("-", " "), " ".join(m.get("words", []))]), m["id"], None] for m in cat]
    for slug, r in titles.items():
        atoms += [[text, lid, slug] for lid, text in r["purposes"] if lid]

    known = {}
    for slug, r in titles.items():
        for n in r["names"]:
            known.setdefault(norm(n), slug)
    for f in facts.values():
        for n in [f["title"]] + [x["name"] for x in f.get("aliases") or []]:
            known.setdefault(norm(n), None)
    for a in apps.values():
        known.setdefault(norm(a["name"]), None)
    known.pop("", None)

    OUT.mkdir(parents=True, exist_ok=True)
    data = {"labels": labels, "label_group": label_group, "label_catalogue": [i in cat_ids for i in labels], "groups": groups,
            "titles": list(titles.values()), "atoms": atoms, "known": known}
    (OUT / "data.json").write_text(json.dumps(data, ensure_ascii=False), encoding="utf-8")
    print(json.dumps({"labels": len(labels), "catalogue_labels": sum(data["label_catalogue"]), "groups": len(groups),
                      "titles": len(titles), "gold_titles": sum(1 for r in titles.values() if r["gold"]),
                      "with_tags": sum(1 for r in titles.values() if r["tags"]), "atoms": len(atoms), "known_names": len(known)}))


if __name__ == "__main__":
    main()
