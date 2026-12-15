"""The builders' shopping list: open gear requests in library/requests.json, grouped by slot, most-wanted first.

    python tools/gear_requests.py

A request is written once per slot + name (library.gd _queue_gear) by an answer about an unknown word, or by seeding
the dictionary; "words" are the words waiting on it. A request is open while no part in assets/index.json carries its
name as a tag: build the part with that name as its first tag, run make_index.py, and the waiting words start using
it with no further call.
"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIBRARY = os.environ.get("STREAM_LIBRARY") or os.path.join(ROOT, "library")
asked = json.load(open(os.path.join(LIBRARY, "requests.json"), encoding="utf-8"))
index = json.load(open(os.path.join(ROOT, "assets", "index.json"), encoding="utf-8"))
have = {t for e in index for t in e.get("tags", [])} | {e.get("name", "").replace("_", " ") for e in index}
open_ = [r for r in asked if isinstance(r, dict) and r.get("gear") and r["gear"] not in have]
slots = {}
for r in open_:
    slots.setdefault(r.get("slot", "?"), []).append(r)
for slot in sorted(slots, key=lambda s: -sum(len(r.get("words", [])) for r in slots[s])):
    print("%s:" % slot)
    for r in sorted(slots[slot], key=lambda r: (-len(r.get("words", [])), r["gear"])):
        print("  %-22s waiting: %-30s %s" % (r["gear"], ", ".join(r.get("words", []) + r.get("people", [])), r.get("look", "")))
print("%d open gear requests" % len(open_))
