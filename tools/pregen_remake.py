"""The remake list: every judged streamer under 9 grouped by the one part that would lift it.

    python tools/pregen_remake.py

Reads library/pregen/judge/scores_*.json ({prompt: [score, reason, part]}), library/pregen/judge/parts.json
({part: {"shape": modeller description, "closest": existing part}}) and library/pregen/remake_rooms_games.md
(hand-written step-5 notes, appended as is). Writes library/pregen/REMAKE.md and library/pregen/remake.json.
Parts named "wording: ..." need no new model (the answer was fixed); "colour: ..." needs a colour word in code.
"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PRE = os.path.join(ROOT, "library", "pregen")
J = os.path.join(PRE, "judge")


def main():
    scores, maker = {}, {}
    for f in sorted(os.listdir(J)):
        if f.startswith("scores") and f.endswith(".json"):
            scores.update(json.load(open(os.path.join(J, f), encoding="utf-8")))
    ans = json.load(open(os.path.join(PRE, "answers", "streamer.json"), encoding="utf-8"))
    meta = json.load(open(os.path.join(J, "parts.json"), encoding="utf-8")) if os.path.exists(os.path.join(J, "parts.json")) else {}
    groups, keep = {}, []
    for p, (s, reason, part) in scores.items():
        if s >= 9:
            keep.append(p)
            continue
        groups.setdefault(part or "unknown", []).append({"prompt": p, "mine": s, "maker": ans.get(p, {}).get("_score"), "reason": reason})
    order = sorted(groups, key=lambda k: (k.startswith(("wording", "colour", "answer")), -len(groups[k]), k))
    out = {"confirmed": sorted(keep), "parts": [], "judged": len(scores)}
    for k in order:
        m = meta.get(k, {})
        out["parts"].append({"part": k, "shape": m.get("shape", ""), "closest": m.get("closest", ""),
                             "unlocks": len(groups[k]), "presets": sorted(groups[k], key=lambda x: -x["mine"])})
    json.dump(out, open(os.path.join(PRE, "remake.json"), "w", encoding="utf-8"), indent=1)

    dist = {}
    for s, *_ in scores.values():
        dist[s] = dist.get(s, 0) + 1
    md = ["# Remake list (streamers)", "",
          "Judged %d streamer presets side by side with a Worker PS1 reference (library/pregen/judge/streamer_judge_NN.png)." % len(scores),
          "Proposed resemblance scores: " + ", ".join("%d: %d" % (k, dist[k]) for k in sorted(dist, reverse=True)) + ".",
          "%d at 9+ (confirm). Everything under 9 is grouped below by the ONE part that would lift it, most presets first." % len(keep),
          "`wording:` = no new model, the answer in answers/streamer.json was changed (re-shoot); `answer:` = no new model but needs a different body/head picked (untested); `colour:` = needs a colour word in",
          "engine/core/library.cpp COLOURS (not a model).", ""]
    for i, e in enumerate(out["parts"], 1):
        md.append("## %d. %s  (unlocks %d)" % (i, e["part"], e["unlocks"]))
        if e["shape"]:
            md.append("- Shape: " + e["shape"])
        if e["closest"]:
            md.append("- Closest existing: " + e["closest"])
        md.append("- Presets: " + "; ".join("%s (%s/10, maker %s: %s)" % (x["prompt"], x["mine"], x["maker"], x["reason"]) for x in e["presets"]))
        md.append("")
    extra = os.path.join(PRE, "remake_rooms_games.md")
    if os.path.exists(extra):
        md.append(open(extra, encoding="utf-8").read())
    open(os.path.join(PRE, "REMAKE.md"), "w", encoding="utf-8").write("\n".join(md) + "\n")
    print(len(scores), "judged,", len(keep), "at 9+,", len(out["parts"]), "parts")


if __name__ == "__main__":
    main()
