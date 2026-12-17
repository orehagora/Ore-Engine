"""Ore’s saved-request and background-work queues in a scratch library, without network calls.

    py -3.9 tests/desk_test.py          (prints ok/FAIL lines and RESULT PASS / FAIL)

A real desk waiting on library/desk is never touched: every run here has its own temporary folder.
Also the background-work queue (library/work: jobs, take, made, judged) and desk.replaces().
"""
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import desk as desk_py  # noqa: E402

DESK_PY = os.path.join(ROOT, "tools", "desk.py")
fails = 0


def check(ok, what):
    global fails
    print(("ok    " if ok else "FAIL  ") + what)
    fails += 0 if ok else 1


lib = tempfile.mkdtemp(prefix="desk_test_")
env = os.environ.copy()
env["STREAM_LIBRARY"] = lib


def run(*args, **extra):
    t = time.time()
    p = subprocess.run([sys.executable] + list(args), capture_output=True, text=True, env=dict(env, **extra), timeout=60)
    return p.returncode, p.stdout.strip(), p.stderr.strip(), time.time() - t


try:
    json.dump({"streamer": {"bob ross": {}}}, open(os.path.join(lib, "prompts.json"), "w"))
    json.dump([{"area": "streamer", "prompt": "Bob  Ross"}, {"area": "room", "prompt": "a cave"}, {"area": "room", "prompt": "A cave"}],
              open(os.path.join(lib, "requests.json"), "w"))
    code, out, err, _ = run(DESK_PY, "sweep")
    check(code == 0 and json.loads(out) == [{"area": "room", "prompt": "a cave"}], "sweep lists queued prompts with no saved record, once each: " + out)
    # background-work queue: in -> taken -> made -> out (+ done), its refusals and its order
    work = os.path.join(lib, "work")
    os.makedirs(os.path.join(work, "in"))
    for i, (rid, prio) in enumerate([("l1", "low"), ("h2", "high"), ("n1", "new"), ("h1", "high"), ("x1", "low")]):
        path = os.path.join(work, "in", rid + ".json")
        json.dump({"id": rid, "area": "room", "prompt": "a cave", "part": "floor", "old": {"value": "rock", "score": 70}, "prio": prio}, open(path, "w"))
        os.utime(path, (1000 + i, 1000 + i))  # older = smaller
    os.utime(os.path.join(work, "in", "h1.json"), (900, 900))
    code, out, err, _ = run(DESK_PY, "jobs")
    check(code == 0 and [j["id"] for j in json.loads(out)] == ["h1", "h2", "n1", "l1", "x1"], "jobs: high, new, low; oldest first in a band: " + " ".join(out.split())[:200])
    check(run(DESK_PY, "take", "nope")[0] != 0, "take of a job not in in/ is refused")
    check(run(DESK_PY, "made", "h1", '{"a": 1}')[0] != 0, "made before take is refused")
    check(run(DESK_PY, "take", "h1")[0] == 0 and os.path.exists(os.path.join(work, "taken", "h1.json")) and not os.path.exists(os.path.join(work, "in", "h1.json")), "take moves in -> taken")
    check(run(DESK_PY, "take", "h1")[0] != 0, "taking the same job twice is refused")
    check(run(DESK_PY, "judged", "h1", "--score", "90", "--by", "main")[0] != 0, "judged before anything was made is refused")
    made_file = os.path.join(lib, "made.json")
    json.dump({"floor": "mossy stone"}, open(made_file, "w"))
    check(run(DESK_PY, "made", "h1", "not json {")[0] != 0, "made with neither a file nor JSON is refused")
    check(run(DESK_PY, "made", "h1", made_file)[0] == 0 and json.load(open(os.path.join(work, "made", "h1.json")))["value"] == {"floor": "mossy stone"}, "made records the file in made/")
    check(run(DESK_PY, "made", "h2", "x")[0] != 0, "made of a job still in in/ is refused")
    check(run(DESK_PY, "judged", "h1", "--by", "main")[0] != 0, "judged without --score is refused")
    check(run(DESK_PY, "judged", "h1", "--score", "90")[0] != 0, "judged without --by is refused")
    check(run(DESK_PY, "judged", "h1", "--score", "101", "--by", "main")[0] != 0 and run(DESK_PY, "judged", "h1", "--score", "-1", "--by", "main")[0] != 0, "a score outside 0-100 is refused")
    check(not os.path.exists(os.path.join(work, "out", "h1.json")), "no refusal wrote out/")
    code, out, err, _ = run(DESK_PY, "judged", "h1", "--score", "88", "--by", "main")
    res = json.load(open(os.path.join(work, "out", "h1.json"))) if code == 0 else err
    check(res == {"id": "h1", "area": "room", "prompt": "a cave", "part": "floor", "value": {"floor": "mossy stone"}, "score": 88, "judged_by": "main"}
          and os.path.exists(os.path.join(work, "done", "h1.json")) and not os.path.exists(os.path.join(work, "taken", "h1.json")), "judged writes out/ and moves taken -> done: %s" % res)
    code, out, err, _ = run(DESK_PY, "jobs")
    check(code == 0 and "h1" not in [j["id"] for j in json.loads(out)], "a taken job is no longer listed")
    job = json.load(open(os.path.join(work, "in", "h2.json")))
    json.dump(dict(job, **{"try": 2}), open(os.path.join(work, "in", "h2.json"), "w"))
    ok = run(DESK_PY, "take", "h2")[0] == 0 and run(DESK_PY, "made", "h2", "{}")[0] == 0 and run(DESK_PY, "judged", "h2", "--score", "60", "--by", "main")[0] == 0
    check(ok and json.load(open(os.path.join(work, "out", "h2.json"))).get("try") == 2, "a re-queued job's try is passed on to out/")
    # interrupted claims: take records the owner; recover returns a dead owner's claim to in/, keeps a made one to judge
    for rid in ("r1", "r2", "r3"):
        json.dump({"id": rid, "area": "room", "prompt": "a cave", "part": rid, "prio": "high"}, open(os.path.join(work, "in", rid + ".json"), "w"))
        run(DESK_PY, "take", rid, ORE_CLAIM_PID=str(os.getpid()) if rid == "r3" else "999999")
    check(json.load(open(os.path.join(work, "taken", "r1.json")))["claim"]["pid"] == 999999, "take records the claim's owner pid")
    run(DESK_PY, "made", "r2", "{}")
    code, out, err, _ = run(DESK_PY, "recover")
    check(code == 0 and json.loads(out) == ["r2"], "recover lists only the made-but-unjudged claim to judge: %s" % (out or err))
    r1 = json.load(open(os.path.join(work, "in", "r1.json"))) if os.path.exists(os.path.join(work, "in", "r1.json")) else {}
    check(r1.get("part") == "r1" and "claim" not in r1 and not os.path.exists(os.path.join(work, "taken", "r1.json")), "a dead owner's claim goes back to in/ without its claim")
    check(os.path.exists(os.path.join(work, "taken", "r2.json")) and not os.path.exists(os.path.join(work, "in", "r2.json")), "a made claim stays taken (judged, not remade)")
    check(os.path.exists(os.path.join(work, "taken", "r3.json")), "a live owner's claim is left alone")
    for rid in ("x1", "x2", "x3"):
        json.dump({"id": rid, "area": "room", "prompt": "a cave", "part": rid, "prio": "low"}, open(os.path.join(work, "in", rid + ".json"), "w"))
    code = run(DESK_PY, "hide", "x1", "--why", "no engine API for it")[0]
    x1 = json.load(open(os.path.join(work, "done", "x1.json"))) if os.path.exists(os.path.join(work, "done", "x1.json")) else {}
    check(code == 0 and x1.get("hidden") is True and x1.get("why") == "no engine API for it" and not os.path.exists(os.path.join(work, "in", "x1.json")), "hide moves a waiting job to done/ with its reason")
    check(run(DESK_PY, "hide", "x2")[0] != 0 and os.path.exists(os.path.join(work, "in", "x2.json")), "hide without --why is refused")
    os.environ["STREAM_LIBRARY"] = lib
    import importlib
    scratch = importlib.reload(desk_py)
    first = scratch.strike(["x2", "x3", "x1"])
    check(first == [] and json.load(open(os.path.join(work, "in", "x2.json"))).get("left_pending") == 1, "a job left waiting once stays queued and is counted")
    run(DESK_PY, "take", "x3")
    second = scratch.strike(["x2", "x3"])
    check(second == ["x2"] and json.load(open(os.path.join(work, "done", "x2.json"))).get("hidden") is True and os.path.exists(os.path.join(work, "taken", "x3.json")), "left waiting twice is hidden; a taken job is not struck: %s" % second)
    check("x2" not in [j["id"] for j in scratch.jobs()], "a hidden job is no longer listed")
    cases = [(70, 72, False), (70, 73, True), (79, 80, True), (85, 81, False), (85, 88, True)]
    check(all(desk_py.replaces(o, n) == want for o, n, want in cases), "replaces: %s" % [(o, n, desk_py.replaces(o, n)) for o, n, _ in cases])
finally:
    shutil.rmtree(lib, ignore_errors=True)
print("RESULT", "PASS" if fails == 0 else "FAIL (%d)" % fails)
sys.exit(1 if fails else 0)
