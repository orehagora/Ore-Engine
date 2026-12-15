"""Try walking and running jumps directly to each interactive solo exit in native Ore."""

import argparse
import os
from pathlib import Path
import subprocess
import tempfile

from campaign import CATALOG, ENGINE, ROOT, ROUTES, checksum, key, level_path, read, records, sequences, write


def probe(output, scratch):
    seqs = sequences()
    stages = seqs["solo"]
    games, _ = records(seqs, partial=False)
    catalog = read(CATALOG)
    cases = []
    for stage in stages:
        route = read(ROUTES/(stage+".json"))
        if not any("shoot" in a or a.get("use") for a in route["actions"]):
            continue
        record = games[key(stage)]
        if scratch:
            catalog["game"][key(stage)] = record
        elif catalog["game"].get(key(stage)) != record:
            raise ValueError(f"{stage} differs from the production campaign")
        for jumping in (False, True):
            cases.append({"section":stage, "prompt":key(stage), "goal":route["goal"], "jump":jumping})
    output.mkdir(parents=True, exist_ok=True)
    script = output/"inputs.json"
    write(script, {"probe_shortcuts":True,"sections":cases})
    with tempfile.TemporaryDirectory(dir=output) as tmp:
        write(Path(tmp)/"prompts.json", catalog)
        env = {**os.environ,"STREAM_LIBRARY":tmp,"ORE_DATA":str(ROOT)}
        result = subprocess.run([str(ENGINE),"--sim","relay_route",str(script),str(output)],
            cwd=ROOT,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,
            creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
        (output/"engine.log").write_bytes(result.stdout)
        result.check_returncode()
    report = read(output/"route.json")
    if [(r.get("id"),r.get("jump")) for r in report] != [(c["section"],c["jump"]) for c in cases]:
        raise ValueError("Missing native shortcut probe results")
    bypasses = [r for r in report if r["cleared"]]
    summary = {"production":not scratch,"worker_sha256":checksum(ENGINE.with_name("ore_game.exe")),
               "catalog_sha256":checksum(CATALOG), "attempts":len(report),
               "stages_checked":len(cases)//2, "bypasses":len(bypasses),
               "stage_hashes":{c["section"]:checksum(level_path("solo",c["section"])) for c in cases}}
    write(output/"summary.json",summary)
    print(f"{len(report)} direct approaches across {len(cases)//2} interactive stages. {len(bypasses)} reached the win state.")
    for r in bypasses:
        print(r["id"], "running jump" if r["jump"] else "walk")
    return 1 if bypasses else 0


if __name__=="__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT/"work/portal2-playthrough/flow-review/shortcut-checks")
    parser.add_argument("--scratch",action="store_true")
    args=parser.parse_args()
    raise SystemExit(probe(args.output.resolve(),args.scratch))
