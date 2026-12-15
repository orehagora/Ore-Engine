"""Checks the outputs of tools/make_templates.py (run it first). python tests/make_templates_test.py"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T = os.path.join(ROOT, "library", "titles")
ids = {m["id"] for m in json.load(open(os.path.join(ROOT, "library", "mechanics.json"), encoding="utf-8"))["mechanics"]}

need = json.load(open(os.path.join(T, "mechanics_needed.json"), encoding="utf-8"))
assert need and all(x["id"] in ids for x in need), "a needed id is not in the catalogue"
assert [x["games"] for x in need] == sorted((x["games"] for x in need), reverse=True), "not sorted by games"
assert all(x["games"] == len(x["slugs"]) and x["status"] in ("done", "partial", "not done") for x in need)

groups = [json.loads(l) for l in open(os.path.join(T, "mechanics_unmatched.jsonl"), encoding="utf-8")]
assert groups and all({"group", "count", "games", "phrases", "sections", "nearest", "similarity"} <= set(g) for g in groups)
assert all(g["nearest"] in ids and 0 <= g["similarity"] <= 1 for g in groups if g["nearest"])
assert [g["count"] for g in groups] == sorted((g["count"] for g in groups), reverse=True)


def keys(v):
    if isinstance(v, dict):
        for k, x in v.items():
            yield k
            yield from keys(x)
    elif isinstance(v, list):
        for x in v:
            yield from keys(x)


assert not any("level" in k for k in keys(need) or ()), "owner's wording rule: no field named level"
assert not any("level" in k for g in groups for k in keys(g))
assert "| Distinct mechanics needed" in open(os.path.join(T, "MECHANICS_NEEDED.md"), encoding="utf-8").read()
print("ok: %d ids, %d unmatched groups" % (len(need), len(groups)))
