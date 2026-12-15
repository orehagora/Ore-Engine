"""Puts new rewrites and proposed scores into library/pregen/answers/streamer.json, one line per answer, touching
only the named answers' own lines (other agents edit the same file: read, change, write at once).
python tools/_p_answers.py <new rewrites.json {prompt: rewrite}> <scores.json {prompt: [score, why]}>
Sets "rewrite", "_proposed" and "_proposed_why"; never "_score" (the judge's)."""
import json, os, sys
P = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "library", "pregen", "answers", "streamer.json")
new, sc = json.load(open(sys.argv[1], encoding="utf-8")), json.load(open(sys.argv[2], encoding="utf-8"))
lines = open(P, encoding="utf-8").read().split("\n")
done = []
for i, l in enumerate(lines):
    body = l.rstrip()
    if not body.startswith('"') or not (body.endswith("},") or body.endswith("}")):
        continue
    one = json.loads("{" + body.rstrip(",") + "}")
    k = next(iter(one))
    if k not in new:
        continue
    e = one[k]
    e["rewrite"] = new[k]
    if k in sc:
        e["_proposed"], e["_proposed_why"] = sc[k]
    lines[i] = json.dumps(k, ensure_ascii=False) + ": " + json.dumps(e, ensure_ascii=False) + ("," if body.endswith(",") else "")
    done.append(k)
text = "\n".join(lines)
json.loads(text)  # never write a broken file
open(P, "w", encoding="utf-8").write(text)
print("updated", len(done), "missing", sorted(set(new) - set(done)))
