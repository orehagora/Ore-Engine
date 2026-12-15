"""Replay Test Chamber 05 from two offset takeoffs and inspect first physical contacts."""

import argparse
import copy
import os
from pathlib import Path
import subprocess
import tempfile

from campaign import CATALOG, ENGINE, ROOT, ROUTES, checksum, key, read, records, sequences, write


def check(output, scratch):
    stage = "sp_a2_catapult_intro"
    games, _ = records(sequences(), partial=False, isolated=stage)
    game = games[key(stage)]
    data = read(CATALOG)
    if scratch:
        data["game"].update(games)
    elif data["game"][key(stage)] != game:
        # An isolated record has no successor or campaign route menu.
        live = data["game"][key(stage)]
        if any(live.get(k) != v for k,v in game.items() if k not in ("next","campaign_routes")):
            raise ValueError("Published chamber differs from its authored record")
    base = read(ROUTES / (stage + ".json"))
    rows = []
    for approach, offset in (("left-released", -.36), ("right-steering", .36)):
        trial = output / approach
        trial.mkdir(parents=True, exist_ok=True)
        route = copy.deepcopy(base)
        route["prompt"] = key(stage)
        i = next(i for i,a in enumerate(route["actions"]) if a.get("drive") == [0,0,-1])
        route["actions"][i-1]["walk"][0] = offset
        if approach == "right-steering":
            route["actions"][i+1:i+2] = [{"drive":[1,0,0],"seconds":.50},{"wait":.57}]
        write(trial/"walkthrough.json", {"sections":[route]})
        with tempfile.TemporaryDirectory(dir=trial) as tmp:
            write(Path(tmp)/"prompts.json", data)
            env = {**os.environ,"STREAM_LIBRARY":tmp,"ORE_DATA":str(ROOT)}
            run = subprocess.run([str(ENGINE),"--sim","relay_route",str(trial/"walkthrough.json"),str(trial),stage],
                cwd=ROOT,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,
                creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
            (trial/"engine.log").write_bytes(run.stdout)
            if run.returncode:
                raise RuntimeError(f"{approach}: {run.stdout.decode(errors='replace')[-600:]}")
        result = read(trial/"route.json")[0]
        contacts = result["launch_landings"]
        expected = ["dispenser-island","return-deck","dispenser-island"]
        if not (result["passed"] and [c["landmark"] for c in contacts] == expected and
                all(c["hit"] and c["contact"] == "floor" for c in contacts) and
                [c["carrying_at_takeoff"] for c in contacts] == [False,False,True]):
            raise ValueError(f"{approach}: incorrect first contact or payload")
        rows.append({"approach":approach,"contacts":contacts})
    if abs(rows[0]["contacts"][0]["takeoff"][0] - rows[1]["contacts"][0]["takeoff"][0]) < .45:
        raise ValueError("The attempts did not exercise distinct takeoff positions")
    write(output/"summary.json",{"production":not scratch,"worker_sha256":checksum(ENGINE.with_name("ore_game.exe")),
        "catalog_sha256":checksum(CATALOG),"trials":rows})
    print("Six physical contacts confirmed across left and right takeoffs, released input, lateral steering and carried cube.")


if __name__ == "__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT/"work/portal2-playthrough/flow-review/plate-landings")
    parser.add_argument("--scratch", action="store_true")
    args=parser.parse_args()
    check(args.output.resolve(),args.scratch)
