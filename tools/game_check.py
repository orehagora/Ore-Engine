"""python tools/game_check.py "<prompt>" [--data <path>] [--exe <OreEngine.exe>] [--seconds N]

Tries one game from data only, against an exe that is already built (nothing is compiled here):
  1. load      OreEngine --data <data> --sim where "<prompt>"     the record resolves, its level_file loads
  2. expect    --sim expect "<prompt>"                            the record's "expect" block (skipped when it has none)
  3. fast      --sim walk "<prompt>" N 1 fast.json until goal  time to the goal, the auto-player's own pace
  4. human     --sim walk ... human.json until goal pace human    time to the goal at human pace (pace.h numbers)
  5. top       --sim pic "<prompt>" 1 1 top top.png 2048 2048     the whole level straight down, top.json beside it
  6. views     --sim pic "<prompt>" 1 5 "view -1 x z yaw pitch y"  four pictures from the level's edges looking in
Prints "PASS" or the first failure; every output (pictures, json, each step's log, summary.json) goes to
engine/judging/trials/<key>_<n>/ of this checkout. --data defaults to this checkout (the folder holding library/,
assets/, game/); --exe to engine/release/OreEngine.exe here, else the main checkout's. Runs at below-normal priority,
one step at a time, silent (the shell's --sim sets the dummy audio driver). Stdlib only."""
import json
import math
import os
import re
import subprocess
import sys

from local_paths import local_path

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAIN = local_path("ORE_MAIN_CHECKOUT", ROOT)
BELOW_NORMAL = 0x00004000


def flag(args, name, default=None):
    return args[args.index(name) + 1] if name in args and args.index(name) + 1 < len(args) else default


def run(exe, data, args, log, timeout=3600):
    cmd = [exe, "--data", data] + args
    p = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace", timeout=timeout,
                       creationflags=BELOW_NORMAL if os.name == "nt" else 0)
    open(log, "w", encoding="utf-8").write(" ".join('"%s"' % a for a in cmd) + "\n" + p.stdout + p.stderr)
    return p.returncode, p.stdout


def main(argv):
    if not argv or argv[0].startswith("--"):
        raise SystemExit(__doc__)
    prompt = argv[0]
    data = os.path.abspath(flag(argv, "--data", ROOT))
    exe = flag(argv, "--exe") or next((e for e in (os.path.join(ROOT, "engine", "release", "OreEngine.exe"),
                                                   os.path.join(MAIN, "engine", "release", "OreEngine.exe")) if os.path.exists(e)), None)
    if not exe or not os.path.exists(exe):
        raise SystemExit("no built OreEngine.exe (give --exe)")
    exe = os.path.abspath(exe)  # the runs below start in another working directory
    key = re.sub(r"[^a-z0-9]+", "_", prompt.lower()).strip("_")[:40] or "game"
    base = os.path.join(ROOT, "engine", "judging", "trials")
    n = 1
    while os.path.exists(os.path.join(base, "%s_%d" % (key, n))):
        n += 1
    out = os.path.join(base, "%s_%d" % (key, n))
    os.makedirs(out)
    summary = {"prompt": prompt, "data": data, "exe": exe, "steps": []}
    seconds = flag(argv, "--seconds")

    def step(name, ok, detail):
        summary["steps"].append({"step": name, "ok": ok, "detail": detail})
        print("%s %s: %s" % ("ok" if ok else "FAIL", name, detail))
        return ok

    def done():
        failed = [s for s in summary["steps"] if not s["ok"]]
        summary["result"] = "FAIL: %s: %s" % (failed[0]["step"], failed[0]["detail"]) if failed else "PASS"
        json.dump(summary, open(os.path.join(out, "summary.json"), "w", encoding="utf-8"), indent=1)
        print(summary["result"])
        print("outputs: " + out)
        return 1 if failed else 0

    code, text = run(exe, data, ["--sim", "where", prompt], os.path.join(out, "load.log"))
    where = dict(l.split(" ", 1) for l in text.splitlines() if " " in l)
    if not step("load", code == 0 and where.get("title", "") != "", "title '%s', %s items, level_file %s, data root %s" % (
            where.get("title", ""), where.get("items", "?"), where.get("level_file", "") or "none", where.get("data_root", "?"))):
        return done()

    code, text = run(exe, data, ["--sim", "expect", prompt], os.path.join(out, "expect.log"))
    if "no \"expect\" block" in text:
        step("expect", True, "the record has no expect block (skipped)")
    else:
        fails = [l for l in text.splitlines() if l.startswith("FAIL")]
        step("expect", code == 0 and "RESULT PASS" in text, fails[0] if fails else "%d entries ok" % text.count("\nok "))

    times = {}
    secs = seconds or "1200"
    for pace in ("fast", "human"):
        js = os.path.join(out, pace + ".json")
        code, text = run(exe, data, ["--sim", "walk", prompt, secs, "1", js, "until", "goal"] + (["pace", "human"] if pace == "human" else []), os.path.join(out, pace + ".log"))
        m = re.search(r"goal at ([0-9.]+) s", text)
        times[pace] = float(m.group(1)) if m else None
        step(pace + " pace", code == 0 and m is not None, "goal at %s s" % m.group(1) if m else "goal not reached in %s s" % secs)
    summary["goal_s"] = times

    top = os.path.join(out, "top.png")
    code, text = run(exe, data, ["--sim", "pic", prompt, "1", "1", "top", top, "2048", "2048"], os.path.join(out, "top.log"))
    meta = os.path.join(out, "top.json")
    if not step("top", code == 0 and os.path.exists(top) and os.path.exists(meta), top if os.path.exists(top) else "no picture"):
        return done()
    t = json.load(open(meta, encoding="utf-8"))
    (cx, cz), hw, hh, (ylo, yhi) = t["centre"], t["half_width"], t["half_height"], t["y_range"]
    for i, (dx, dz) in enumerate(((0, 1), (1, 0), (0, -1), (-1, 0))):  # south, east, north, west edges, 30% in, looking at the middle
        x, z = cx + dx * hw * 0.7, cz + dz * hh * 0.7
        yaw = math.atan2(-(cx - x), -(cz - z))
        png = os.path.join(out, "view_%d.png" % (i + 1))
        what = "view -1 %.2f %.2f %.3f %.3f %.2f" % (x, z, yaw, -0.35, yhi + 2)
        code, text = run(exe, data, ["--sim", "pic", prompt, "1", "5", what, png, "640", "480"], os.path.join(out, "view_%d.log" % (i + 1)))
        step("view %d" % (i + 1), code == 0 and os.path.exists(png), png)
    return done()


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
