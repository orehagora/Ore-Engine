"""Side-by-side sheets for re-shot presets (head-part agent's helper), via pregen_judge.sheet:
Worker reference cell | new in-game shot | old score -> proposed score.
python tools/_p_remade.py <scores.json> <shots dir> <out prefix>
scores.json: {prompt: [proposed or null, reason]}; shots are <slug>_0.png (tools/_p_jobs.py). 12 pairs per sheet."""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pregen_judge import sheet, PRE  # noqa: E402
from pregen_refs import slug  # noqa: E402

scores, shots, prefix = json.load(open(sys.argv[1], encoding="utf-8")), sys.argv[2], sys.argv[3]
answers = json.load(open(os.path.join(PRE, "answers", "streamer.json"), encoding="utf-8"))
rows = [{"prompt": p, "maker": "old %s" % answers.get(p, {}).get("_score", "?"), "ref": os.path.join(PRE, "refs", "cells", slug(p) + ".png"),
         "shot": os.path.join(shots, slug(p) + "_0.png"), "mine": s[0], "reason": s[1]} for p, s in scores.items()]
for n in range(0, len(rows), 12):
    out = "%s_%02d.png" % (prefix, n // 12 + 1)
    sheet(rows[n:n + 12], 4, out, "%s   left: Worker reference   right: re-shot in game (old score | proposed: what is still off)" % os.path.basename(out), 232, 290)
    print(out)
