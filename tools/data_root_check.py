"""python tools/data_root_check.py [--exe <OreEngine.exe>] [--prompt "<game prompt with a level_file>"]

The runtime data root's proof (OreEngine --data <path>, env ORE_DATA). Copies a small data tree to engine/run/:
library/*.json, the record's level_file, game/, and assets/ as a directory junction (read-only use); then changes
one record (its title), one level file (drops its last item) and one game/*.json value (a new key) THERE, runs the
exe with --data on it and checks all three are seen; then runs it with nothing set and checks every path resolves
to the compiled-in location exactly as before (and that the changes are not seen). Nothing under the real library
changes. Stdlib only; below-normal priority; silent (--sim)."""
import json
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BELOW_NORMAL = 0x00004000


def where(exe, data, prompt):
    cmd = [exe] + (["--data", data] if data else []) + ["--sim", "where", prompt, "res://game/vehicles.json", "/data_root_check"]
    env = dict(os.environ)
    env.pop("ORE_DATA", None), env.pop("STREAM_LIBRARY", None)
    p = subprocess.run(cmd, capture_output=True, text=True, timeout=600, env=env, creationflags=BELOW_NORMAL)
    if p.returncode != 0:
        raise SystemExit("FAIL: %s exited %d:\n%s%s" % (" ".join(cmd), p.returncode, p.stdout[-2000:], p.stderr[-2000:]))
    return dict(l.split(" ", 1) for l in p.stdout.splitlines() if " " in l)


def main(argv):
    exe = argv[argv.index("--exe") + 1] if "--exe" in argv else os.path.join(ROOT, "engine", "build", "bin", "RelWithDebInfo", "OreEngine.exe")
    prompt = argv[argv.index("--prompt") + 1] if "--prompt" in argv else "ratchet and clank"
    lib = json.load(open(os.path.join(ROOT, "library", "prompts.json"), encoding="utf-8"))
    rec = lib["game"][prompt]
    level_res = rec["level_file"]
    tree = os.path.join(ROOT, "engine", "run", "data_check_%d" % os.getpid())
    assets = os.path.join(tree, "assets")
    fails = []
    try:
        os.makedirs(os.path.join(tree, "library"))
        for f in os.listdir(os.path.join(ROOT, "library")):
            if f.endswith(".json"):
                shutil.copy2(os.path.join(ROOT, "library", f), os.path.join(tree, "library", f))
        level_rel = level_res[len("res://"):]
        os.makedirs(os.path.dirname(os.path.join(tree, level_rel)), exist_ok=True)
        shutil.copytree(os.path.join(ROOT, "game"), os.path.join(tree, "game"))
        subprocess.run(["cmd", "/c", "mklink", "/J", assets, os.path.join(ROOT, "assets")], check=True, capture_output=True)
        # the three changes, in the copy only
        p = json.load(open(os.path.join(tree, "library", "prompts.json"), encoding="utf-8"))
        p["game"][prompt]["title"] = "DATA ROOT TEST"
        json.dump(p, open(os.path.join(tree, "library", "prompts.json"), "w", encoding="utf-8"), indent="\t")
        level = json.load(open(os.path.join(ROOT, level_rel), encoding="utf-8"))
        items = len(level["level"]["items"])
        level["level"]["items"] = level["level"]["items"][:-1]
        json.dump(level, open(os.path.join(tree, level_rel), "w", encoding="utf-8"), indent="\t")
        v = json.load(open(os.path.join(tree, "game", "vehicles.json"), encoding="utf-8"))
        v["data_root_check"] = 7
        json.dump(v, open(os.path.join(tree, "game", "vehicles.json"), "w", encoding="utf-8"), indent="\t")

        plain = where(exe, None, prompt)
        given = where(exe, tree, prompt)
        print("%s with --data: items %s (the level as copied, one item fewer: under %s)" % ("ok" if int(given.get("items", 0)) < int(plain.get("items", 0)) else "FAIL", given.get("items"), plain.get("items")))
        fails += [] if int(given.get("items", 0)) < int(plain.get("items", 0)) else ["items"]
        expect = {"title": "DATA ROOT TEST", "value": "res://game/vehicles.json /data_root_check 7"}
        for k, want in expect.items():
            ok = given.get(k) == want
            print("%s with --data: %s = %r (want %r)" % ("ok" if ok else "FAIL", k, given.get(k), want))
            fails += [] if ok else [k]
        ok = os.path.normcase(os.path.normpath(given.get("data_root", ""))) == os.path.normcase(os.path.normpath(tree)) and \
            os.path.normcase(os.path.normpath(given.get("level_file", ""))) == os.path.normcase(os.path.normpath(os.path.join(tree, level_rel)))
        print("%s with --data: data_root %s, level_file %s" % ("ok" if ok else "FAIL", given.get("data_root"), given.get("level_file")))
        fails += [] if ok else ["paths"]

        ore = plain.get("ore_root", "")
        same = plain.get("data_root") == ore + "/.." and plain.get("res") == "prompts " + ore + "/../library/prompts.json" and \
            plain.get("title") == rec.get("title") and plain.get("value") == "res://game/vehicles.json /data_root_check missing"
        print("%s with nothing set: data_root %s, %s, title %r, %s items (the compiled-in tree, as before)" % (
            "ok" if same else "FAIL", plain.get("data_root"), plain.get("res"), plain.get("title"), plain.get("items")))
        fails += [] if same else ["default"]
    finally:
        if os.path.isdir(assets):
            os.rmdir(assets)  # the junction only (rmdir refuses a real folder with files in it, so the real assets are safe)
        if not os.path.exists(assets):
            shutil.rmtree(tree, ignore_errors=True)
    print("RESULT %s" % ("FAIL " + ", ".join(fails) if fails else "PASS"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
