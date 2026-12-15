"""The webcam helper's judging step with canned judge answers: no network, no engine, a scratch library.
Run: python tests/webcam_judge_test.py  (prints one line per check and RESULT PASS / FAIL)."""
import json
import os
from pathlib import Path
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/"tests"))
sys.path.insert(0, str(ROOT/"tools"))
import webcam_refresh_fixture as fixture  # noqa: E402
import refresh_webcam  # noqa: E402

failed = []


def check(ok, what):
    print(("PASS  " if ok else "FAIL  ") + what)
    if not ok:
        failed.append(what)


def run(key, answer, shot=True, corrections=None):
    """One helper run for streamer `key` with ORE_JUDGE_FAKE=answer; returns (exit, verdict, published, prompts)."""
    real = json.loads((ROOT/"library/prompts.json").read_text(encoding="utf-8-sig"))
    base = real["streamer"]["ore"]
    with tempfile.TemporaryDirectory() as home, tempfile.TemporaryDirectory() as lib, tempfile.TemporaryDirectory() as work:
        os.environ["CODEX_HOME"] = home
        library = {"streamer": {"ore": base, key: None}, "room": {}, "current": {}}
        original = library["streamer"][key]
        (Path(lib)/"prompts.json").write_text(json.dumps(library), encoding="utf-8")
        (Path(lib)/"tune.json").write_text(json.dumps({"judge_bar": 8}), encoding="utf-8")
        job = Path(work)
        request = {"area": "streamer", "key": key, "prompt": key, "original": original, "base": base, "library": lib,
                   "corrections": corrections or []}
        (job/"request.json").write_text(json.dumps(request), encoding="utf-8")
        prompts = []
        def assign(mode, prompt, reference, **kw):
            prompts.append(prompt)
            return fixture.assign(mode, prompt, reference, **kw)
        os.environ["ORE_JUDGE_FAKE"] = answer
        os.environ["ORE_JUDGE_SHOT"] = "" if shot else "missing"
        sys.argv = ["refresh_webcam.py", str(job)]
        code = refresh_webcam.main(assign, fixture.shoot)
        verdict = json.loads((job/"verdict.json").read_text(encoding="utf-8")) if (job/"verdict.json").exists() else {}
        saved = json.loads((Path(lib)/"prompts.json").read_text(encoding="utf-8"))["streamer"][key]
        return code, verdict, saved != original, prompts  # published: the saved record changed


def answer(score, verdict="approved", wrong=()):
    return json.dumps({"score": score, "verdict": verdict, "wrong": list(wrong)})


code, verdict, published, _ = run("frog knight", answer(8))
check(code == 0 and verdict.get("verdict") == "approved" and verdict.get("score") == 8 and published,
      "approved at 8: exit 0, verdict approved 8/10, the preset is published")
code, verdict, published, _ = run("frog knight", answer(6, "denied", ["head too wide", "no hat brim"]))
check(code == 3 and verdict.get("verdict") == "denied" and verdict.get("score") == 6 and
      verdict.get("wrong") == ["head too wide", "no hat brim"] and not published,
      "denied at 6: exit 3, the wrong list kept, nothing published")
code, verdict, published, prompts = run("frog knight", answer(9), corrections=["head too wide", "no hat brim"])
check(any("head too wide; no hat brim" in p for p in prompts), "a remake's matching pass is given the judge's wrong list")
code, verdict, published, _ = run("frog knight", answer(9, "approved"), shot=False)
check(code == 4 and verdict == {"verdict": "not_assessed", "reason": "no judging picture"} and not published,
      "no judging picture: not assessed, exit 4, nothing published")
code, verdict, published, _ = run("frog knight", "Looks great, 9/10!")
check(code == 4 and verdict.get("reason") == "the judge did not answer with the verdict JSON" and not published,
      "an answer that is not the verdict JSON: not assessed, nothing published")
code, verdict, published, _ = run("frog knight", "timeout")
check(code == 4 and verdict.get("reason") == "the judge timed out" and not published,
      "a judge that times out: not assessed, nothing published")
code, verdict, published, _ = run("ore", answer(8))
check(code == 3 and verdict.get("verdict") == "denied" and not published, "\"ore\" at 8 is denied: Ore needs 9")
code, verdict, published, _ = run("frog knight", answer(7.9, "approved"))
check(code == 3 and verdict.get("score") == 7 and verdict.get("verdict") == "denied",
      "the bar is ours: 7.9 with the judge's own 'approved' is denied and shown as 7")
body = {"kind": "actor", "path": "res://a.glb", "parts": {"collar": "#fff"}}
look = lambda donor: refresh_webcam.appearance("streamer", {"actor": "res://a.glb", "swap": {"collar": donor}, "tints": {}}, [body])
try:
    look("res://b.glb")
    refused = False
except ValueError:
    refused = True
check(look("res://a.glb")["swap"] == {"collar": "res://a.glb"} and refused,
      "a swap from a body that has that part is accepted; from one without it, refused")
print("RESULT " + ("FAIL" if failed else "PASS"))
sys.exit(1 if failed else 0)
