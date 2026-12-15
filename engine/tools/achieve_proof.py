"""python engine/tools/achieve_proof.py box|walk [--seeds N] [--seconds S] [--write] [--library DIR]
Proof that the auto-player can earn a game type's achievements: runs OreEngine.exe --sim box_bot (the block
sandbox) or --sim walk (the walking sim) on seeds 1..N (default 3), all at once, each on its own scratch library, and for every
achievement earned in at least one run prints its id, the seed and the seconds of the quickest run; then the ones no
run earned; per seed it also prints the deaths, the stuck waits, the longest standstill (no work, never 3 m from one
spot; also the same with the nights waited out, as the no-progress flag counts) and the no-progress flags (box only).
Dry run by default. --write sets "proven": {"seed", "s"} on those entries in DIR/genres.json (default:
the real library/; the owner decides when to write there), editing only those lines so the file keeps its layout."""
import json, os, re, subprocess, sys

ENG = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
ORE = os.path.join(ENG, "build", "bin", "RelWithDebInfo", "OreEngine.exe")
RUN = os.path.join(ENG, "run", "achieve_proof")
TYPES = {"box": ("Block sandbox", 21600),  # 6 h of play: the realm chain comes after the first 15 (5 seeds at once: about 6 min)
         "walk": ("Walking sim", 900)}  # genre, default seconds of play per run
WALK = "endless walking simulator through meadows, forests and ruins"


def arg(name, default):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def runs(kind, seeds, seconds):
    """All seeds at once (each OreEngine --sim makes its own scratch library); {seed: earned list}."""
    outs = {s: os.path.join(RUN, "%s_%d.json" % (kind, s)) for s in seeds}
    procs = {s: subprocess.Popen([ORE, "--sim", "box_bot", str(s), str(seconds), o] if kind == "box" else [ORE, "--sim", "walk", WALK, str(seconds), str(s), o],
                                 stdout=subprocess.DEVNULL) for s, o in outs.items()}
    for s, p in procs.items():
        if p.wait() != 0:
            raise SystemExit("seed %d: OreEngine --sim failed (exit %d)" % (s, p.returncode))
    return {s: json.load(open(o, encoding="utf8")) for s, o in outs.items()}


def write(path, genre, proven):
    """Adds "proven" to each proven entry's own line in the genre's base; checks the result parses to exactly that."""
    text = open(path, encoding="utf8").read()  # read right before writing
    lines, base = text.split("\n"), None
    for i, line in enumerate(lines):
        if re.search(r'\{"genre": "([^"]*)"', line):
            base = re.search(r'\{"genre": "([^"]*)"', line).group(1)
        m = re.match(r'(\s*\{"id": "([^"]+)".*?)(, "proven": \{[^}]*\})?\}(,?)\s*$', line)
        if base == genre and m and m.group(2) in proven:
            p = proven[m.group(2)]
            lines[i] = '%s, "proven": {"seed": %d, "s": %s}}%s' % (m.group(1), p["seed"], json.dumps(p["s"]), m.group(4))
    new = "\n".join(lines)
    want = json.loads(text)
    for b in want["bases"]:
        if b.get("genre") == genre:
            for e in b.get("achievements", []):
                if e["id"] in proven:
                    e["proven"] = proven[e["id"]]
    assert json.loads(new) == want, "genres.json edit went wrong: nothing written"
    open(path, "w", encoding="utf8", newline="").write(new)


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in TYPES:
        print(__doc__)
        return 2
    kind = sys.argv[1]
    genre, seconds = TYPES[kind]
    seeds, seconds = int(arg("--seeds", 3)), float(arg("--seconds", seconds))
    lib = arg("--library", os.path.join(ENG, "..", "library"))
    os.makedirs(RUN, exist_ok=True)
    entries = next(b for b in json.load(open(os.path.join(lib, "genres.json"), encoding="utf8"))["bases"] if b.get("genre") == genre)["achievements"]
    best, seen = {}, {}
    for seed, res in runs(kind, range(1, seeds + 1), seconds).items():
        got = res["earned"]
        line = "seed %d: %d of %d earned in %.0f s" % (seed, len(got), len(entries), seconds)
        if kind == "box":
            line += "; %d deaths, %d stuck waits, longest standstill %.0f s (%.0f s with the nights waited out), %d no-progress flags" % (
                res["deaths"], res["stuck_waits"], res["longest_idle_s"], res["longest_stall_s"], len(res["no_progress_flags"]))
        print(line)
        print("  " + ", ".join("%s %.0f" % (e["id"], e["t"]) for e in got))
        for e in got:
            seen[e["id"]] = seen.get(e["id"], 0) + 1
            if e["id"] not in best or e["t"] < best[e["id"]]["s"]:
                best[e["id"]] = {"seed": seed, "s": e["t"]}
    print("\n%-20s %5s %8s %6s" % ("id", "seed", "seconds", "seeds"))
    for e in entries:
        if e["id"] in best:
            print("%-20s %5d %8.1f %6d" % (e["id"], best[e["id"]]["seed"], best[e["id"]]["s"], seen[e["id"]]))
    missing = [e["id"] for e in entries if e["id"] not in best]
    print("\nproven %d of %d; not earned in any run: %s" % (len(best), len(entries), ", ".join(missing) or "none"))
    if "--write" in sys.argv:
        write(os.path.join(lib, "genres.json"), genre, best)
        print("wrote \"proven\" on %d entries in %s" % (len(best), os.path.join(lib, "genres.json")))
    else:
        print("dry run: nothing written (--write sets \"proven\" in genres.json)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
