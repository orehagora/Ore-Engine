"""Group the unmatched mechanic phrases into individual mechanics by word rules.
Usage: group_mechanics.py seed | run | top [N] [skip] | add < spec | spot [N] | write
Rules: library/titles/mechanic_groups.json  (first rule whose words match and not-words do not wins).
A word ending in * is a prefix; several words are a contiguous phrase of stems. Standard library only."""
import json, os, re, sys, random, collections
T = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "library", "titles")
R = os.path.join(T, "mechanic_groups.json")
CONTENT = "content-not-mechanic"


def stem(w):
    for s in ("ing", "ed", "es", "s"):
        if s == "es" and not re.search(r"(ch|sh|ss|x|z)es$", w):
            continue
        if len(w) > len(s) + 2 and w.endswith(s):
            return w[:-len(s)]
    return w


def toks(s):
    return [stem(w) for w in re.findall(r"[a-z0-9]+", s.lower())]


def compile_words(ws):
    return [(([w.lower().rstrip("*")] if w.endswith("*") else toks(w)), w.endswith("*")) for w in ws]


def hit(cw, tk):
    for t, pre in cw:
        n = len(t)
        for i in range(len(tk) - n + 1):
            if all((tk[i + j].startswith(t[j]) if pre else tk[i + j] == t[j]) for j in range(n)):
                return True
    return False


def load_rules():
    rules = json.load(open(R, encoding="utf8"))
    for r in rules:
        r["_w"] = compile_words(r["words"])
        r["_n"] = compile_words(r.get("not", []))
    return rules


def units():
    return [json.loads(l) for l in open(os.path.join(T, "mechanics_unmatched.jsonl"), encoding="utf8")]


def assign(rules, u):
    tk = toks(u["group"])
    for r in rules:
        if hit(r["_w"], tk) and not hit(r["_n"], tk):
            return r
    return None


def run(rules, us):
    res = collections.defaultdict(list)
    rest = []
    for u in us:
        r = assign(rules, u)
        (res[r["id"]] if r else rest).append(u)
    return res, rest


def games(l):
    return {g for u in l for g in (u["games"] if isinstance(u["games"], list) else [])}


def catalogue():
    return json.load(open(os.path.join(T, "..", "mechanics.json"), encoding="utf8"))["mechanics"]


def needed():
    return {x["id"]: x for x in json.load(open(os.path.join(T, "mechanics_needed.json"), encoding="utf8"))}


def seed():
    need = needed()
    rules = []
    for m in catalogue():
        ws = {m["id"].replace("-", " ").replace("_", " "), m["name"]} | set(m.get("words", []))
        rules.append({"id": m["id"], "name": m["name"], "words": sorted(w.lower() for w in ws if w),
                      "not": [], "maps_to": m["id"], "base": (need.get(m["id"]) or {}).get("base")})
    rules.sort(key=lambda r: -max(len(toks(w)) for w in r["words"]))
    json.dump(rules, open(R, "w", encoding="utf8"), indent=1)
    print("seeded", len(rules))


def top(n=60, skip=0):
    _, rest = run(load_rules(), units())
    rest.sort(key=lambda u: -len(u["games"]))
    for u in rest[skip:skip + n]:
        print(len(u["games"]), u["group"][:60])


def topwords(n=60, skip=0):
    _, rest = run(load_rules(), units())
    c = collections.Counter()
    for u in rest:
        for w in set(toks(u["group"])):
            c[w] += len(u["games"])
    print(" ".join(f"{w}:{k}" for w, k in c.most_common(n + skip)[skip:]))


def cover():
    us = units()
    rules = load_rules()
    res, rest = run(rules, us)
    print("groups", len(us), "assigned", len(us) - len(rest), "remaining", len(rest),
          "| remaining mentions", sum(u["count"] for u in rest), "of", sum(u["count"] for u in us),
          "| rules used", len(res), "of", len(rules))


def add():
    rules = json.load(open(R, encoding="utf8"))
    for line in sys.stdin:
        line = line.strip()
        if not line or line[0] == "#":
            continue
        p = [x.strip() for x in line.split("|")] + [""] * 6
        ws = [w.strip().lower() for w in p[2].split(",") if w.strip()]
        ns = [w.strip().lower() for w in p[3].split(",") if w.strip()]
        old = next((r for r in rules if r["id"] == p[0]), None)
        if old:  # same id: widen the existing rule
            old["words"] += [w for w in ws if w not in old["words"]]
            old["not"] = old.get("not", []) + [w for w in ns if w not in old.get("not", [])]
        else:
            rules.append({"id": p[0], "name": p[1], "words": ws, "not": ns, "maps_to": p[4] or (p[0] if p[0] in {m["id"] for m in catalogue()} else None), "base": p[5] or (needed().get(p[0]) or {}).get("base")})
    json.dump(rules, open(R, "w", encoding="utf8"), indent=1)
    print("rules", len(rules))


def spot(n=40, seed_=1):
    rules = load_rules()
    us = units()
    random.Random(seed_).shuffle(us)
    k = 0
    for u in us:
        r = assign(rules, u)
        if r and k < n:
            print(f'{u["group"][:45]:45} -> {r["id"]}')
            k += 1


def write():
    rules = load_rules()
    us = units()
    res, rest = run(rules, us)
    cat = {m["id"]: m for m in catalogue()}
    need = needed()
    out = []
    for r in rules:
        l = res.get(r["id"], [])
        g = games(l)
        mt = r["maps_to"]
        if mt in need:
            g |= set(need[mt]["slugs"])
        if not g and mt is None:
            continue
        ex = [u["group"] for u in sorted(l, key=lambda u: -len(u["games"]))][:5]
        out.append({"id": r["id"], "name": r["name"], "maps_to": mt, "status": cat[mt]["status"] if mt in cat else None,
                    "base": r["base"], "games": len(g), "examples": ex})
    out.sort(key=lambda x: -x["games"])
    json.dump(out, open(os.path.join(T, "mechanics_all.json"), "w", encoding="utf8"), indent=1)
    real = [o for o in out if o["id"] != CONTENT]
    st = collections.Counter(o["status"] for o in real if o["maps_to"])
    new = [o for o in real if not o["maps_to"]]
    tail = len(rest)
    tail_m = sum(u["count"] for u in rest)
    tot = sum(u["count"] for u in us)
    L = ["# Mechanics needed", "",
         "Generated by `tools/group_mechanics.py write` from `mechanic_groups.json` (rules) over the 449 breakdowns.", "",
         "| Measure | Number |", "|---|---|",
         f"| Total distinct mechanics | {len(real)} |",
         f"| In the catalogue: done | {st['done']} |", f"| In the catalogue: partial | {st['partial']} |",
         f"| In the catalogue: not done | {st['not done']} |", f"| NEW (no catalogue id) | {len(new)} |",
         f"| Unassigned tail (groups) | {tail} |", f"| Unassigned tail (mentions of {tot}) | {tail_m} |",
         f"| Content, not mechanics (groups) | {len(res.get(CONTENT, []))} |", "",
         "## 80 most-needed NEW mechanics", "", "| # | id | name | games | base |", "|---|---|---|---|---|"]
    for i, o in enumerate(new[:80], 1):
        L.append(f'| {i} | {o["id"]} | {o["name"]} | {o["games"]} | {o["base"] or ""} |')
    L += ["", "## Catalogue mechanics not done, most needed", "", "| id | status | games |", "|---|---|---|"]
    for o in [o for o in real if o["maps_to"] and o["status"] != "done"][:30]:
        L.append(f'| {o["maps_to"]} | {o["status"]} | {o["games"]} |')
    open(os.path.join(T, "MECHANIC_GROUPS.md")  # MECHANICS_NEEDED.md is make_templates.py's, "w", encoding="utf8", newline="\n").write("\n".join(L) + "\n")
    print(dict(st), "new", len(new), "total", len(real), "tail", tail, tail_m, tot)


if __name__ == "__main__":
    c = sys.argv[1] if len(sys.argv) > 1 else "run"
    a = [int(x) for x in sys.argv[2:]]
    {"seed": seed, "run": cover, "words": lambda: topwords(*a), "top": lambda: top(*a), "add": add, "spot": lambda: spot(*a), "write": write}[c]()
