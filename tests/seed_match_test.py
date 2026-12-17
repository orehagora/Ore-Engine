"""tools/seed_match.py on a scratch copy of the library (STREAM_LIBRARY): dry run writes nothing, --write seeds
estimates once. Run: python tests/seed_match_test.py -> RESULT PASS."""
import json
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOL = os.path.join(ROOT, "tools", "seed_match.py")
fails = 0


def check(ok, what):
    global fails
    fails += not ok
    print("ok  " if ok else "FAIL", what)


def run(*args):
    p = subprocess.run([sys.executable, TOOL] + list(args), capture_output=True, text=True, env=dict(os.environ, STREAM_LIBRARY=lib), timeout=120)
    return p.returncode, p.stdout


lib = tempfile.mkdtemp(prefix="seed_match_")
try:
    os.makedirs(os.path.join(lib, "pregen", "answers"))
    shutil.copy(os.path.join(ROOT, "library", "prompts.json"), lib)
    for a in ("streamer", "room"):
        shutil.copy(os.path.join(ROOT, "library", "pregen", "answers", a + ".json"), os.path.join(lib, "pregen", "answers"))
    prompts = os.path.join(lib, "prompts.json")
    data = json.load(open(prompts, encoding="utf-8"))
    answers = json.load(open(os.path.join(lib, "pregen", "answers", "streamer.json"), encoding="utf-8"))
    key = next(k for k in data["streamer"] if k in answers and "match" not in data["streamer"][k])
    kept = next(k for k in data["streamer"] if k != key)
    data["streamer"][kept]["match"] = {"body": 42.0}  # already has a match: left alone
    open(prompts, "w", encoding="utf-8").write(json.dumps(data, indent="\t", sort_keys=True))
    before = open(prompts, encoding="utf-8").read()
    code, out = run()
    check(code == 0 and "streamer" in out and "80-90" in out and "no judged score" in out and open(prompts, encoding="utf-8").read() == before,
          "dry run prints the bands and writes nothing: " + " | ".join(out.splitlines()[:2]))
    code, out = run("--write")
    after = json.load(open(prompts, encoding="utf-8"))
    rec = after["streamer"][key]
    want = float(answers[key]["_score"] * 10)
    check(code == 0 and rec.get("match_est") is True and rec["match"] and set(rec["match"].values()) == {want} and "body" in rec["match"],
          "--write: a scored streamer gets every part (incl. body) at its _score x 10 (%s) and match_est" % want)
    check(after["streamer"][kept]["match"] == {"body": 42.0} and "match_est" not in after["streamer"][kept], "a record that already has a match is untouched")
    room = next((r for r in after["room"].values() if r.get("match_est")), {})
    check("shell" in room.get("match", {}), "a room record gets its shell and items scored")
    unscored = [k for k in after["streamer"] if k not in answers and not any(k in v.get("_aliases", []) for v in answers.values())]
    # The live library includes previously matched presets without current answer keys.
    # Preserve those matches and check that the seeder adds none to unscored records.
    check(all(after["streamer"][k] == data["streamer"][k] for k in unscored),
          "records with no judged score stay unchanged (%d)" % len(unscored))
    text = open(prompts, encoding="utf-8").read()
    code, out = run("--write")
    check(code == 0 and open(prompts, encoding="utf-8").read() == text and "80-90: 0" in out, "a second --write changes nothing")
finally:
    shutil.rmtree(lib, ignore_errors=True)
print("RESULT", "PASS" if fails == 0 else "FAIL (%d)" % fails)
sys.exit(1 if fails else 0)
