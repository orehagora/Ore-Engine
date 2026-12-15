"""Lists the mechanics games are waiting for: library/requests.json entries {"area": "mechanic"} (queued once each by
stream/mechanics.gd queue()), most-waited first, with the genre words and prompts waiting on each and their status
in library/mechanics.json now. A mechanic that has since been built is marked so its request can be removed.

python tools/mechanic_requests.py          (stdlib only; reads only; STREAM_LIBRARY moves the library like the game does)
"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIB = os.environ.get("STREAM_LIBRARY") or os.path.join(ROOT, "library")


def load(path, fallback):
    try:
        with open(path, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return fallback


if __name__ == "__main__":
    mech = {m["id"]: m for m in load(os.path.join(ROOT, "library", "mechanics.json"), {}).get("mechanics", [])}
    asked = [q for q in load(os.path.join(LIB, "requests.json"), []) if isinstance(q, dict) and q.get("area") == "mechanic"]
    asked.sort(key=lambda q: (-len(q.get("prompts", [])), q.get("mechanic", "")))
    print("mechanics (%d waiting)" % len(asked))
    for q in asked:
        m = mech.get(q.get("mechanic", ""), {})
        now = m.get("status", "unknown id")
        note = "  BUILT: remove this request" if now == "done" else ""
        print("- %s [%s] (%s): words %s; %d prompts: %s%s" % (q.get("name", ""), q.get("mechanic", ""), now, ", ".join(q.get("words", [])),
              len(q.get("prompts", [])), " | ".join(q.get("prompts", [])[:3]), note))
