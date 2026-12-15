"""Repeat the early input regression against the same native records as the player."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile

from campaign import CATALOG, ENGINE, ROOT, ROUTES, checksum, key, level_path, read, records, sequences, write
from story import story_actions


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scratch",action="store_true")
    parser.add_argument("--output",type=Path,default=ROOT/"work/portal2-playthrough/flow-review/first-device")
    args=parser.parse_args()
    out=args.output.resolve()
    out.mkdir(parents=True,exist_ok=True)
    seqs=sequences()
    stages=seqs["solo"]
    games,_=records(seqs,partial=False)
    catalog=read(CATALOG)
    if args.scratch:
        catalog["game"].update(games)
    early=stages[:stages.index("sp_a2_laser_intro")]
    if any(catalog["game"].get(key(s))!=games[key(s)] for s in early):
        raise ValueError("The published opening differs from the authored opening.")
    def play(name,doc,only=None):
        folder=out/name
        folder.mkdir(exist_ok=True)
        script=folder/"inputs.json"
        write(script,doc)
        write(folder/"route.json",[])
        with tempfile.TemporaryDirectory(dir=folder) as save:
            write(Path(save)/"prompts.json",catalog)
            env={**os.environ,"STREAM_LIBRARY":save,"ORE_DATA":str(ROOT)}
            cmd=[str(ENGINE),"--sim","relay_route",str(script),str(folder)]
            if only: cmd.append(only)
            result=subprocess.run(cmd,cwd=ROOT,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,
                                  creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
            (folder/"engine.log").write_bytes(result.stdout)
            result.check_returncode()
        return read(folder/"route.json")
    # Run-jump against the real, finite source and destination decks. The test
    # checks geometric proximity as well as win state to distinguish a blocked
    # route from an exit reached but rejected by bookkeeping.
    gaps=("sp_a1_intro1__fixed","sp_a1_intro3","sp_a1_intro3__portal","sp_a1_intro5__catapult",
          "sp_a1_intro6","sp_a1_intro7","sp_a2_intro","sp_a2_intro__dual")
    cases=[{"section":s,"prompt":key(s),"goal":read(level_path("solo",s))["level"]["goal"],"jump":jump}
           for s in gaps for jump in (False,True)]
    distances=play("unassisted-gaps",{"probe_shortcuts":True,"sections":cases})
    assert len(distances)==len(cases)
    for r in distances:
        if r["cleared"] or r["closest_goal_m"]<1.5 or r["jump"] and r["airborne_frames"]<1:
            raise ValueError(f"Gap or jump regression in {r['id']}: {r}")
    shots=[]
    for s in ("sp_a1_intro3","sp_a1_intro3__portal","sp_a1_intro4","sp_a1_intro5","sp_a1_intro6","sp_a1_intro6__ballast",
              "sp_a1_intro7","sp_a2_intro"):
        r=read(ROUTES/(s+".json"));actions=list(r["actions"])
        if s=="sp_a2_intro":
            # The dual device sits at x=1.2,z=5.85. From the left firing position,
            # the same distant panel is in range before and after acquiring it.
            far=next(a for a in actions if a.get("shoot")==1)
            actions[1:1]=[{"walk":[-3.29,0,4.65]},{**far,"expect_placed":False}]
        else:
            i=next(i for i,a in enumerate(actions) if a.get("shoot")==0)
            actions.insert(i,{**actions[i],"shoot":1,"expect_placed":False})
        base=s.split("__")[0]
        final=stages.index(s)+1==len(stages) or not stages[stages.index(s)+1].startswith(base+"__")
        r["actions"]=story_actions(base,actions,first_stage=s==base,last_stage=final,stage_id=s)
        r["prompt"]=key(s)
        proof=play("locked-orange-"+s,{"sections":[r]},s)[0]
        if not proof["passed"]:
            raise ValueError(f"Failed locked-orange input case for {s}")
        if s!="sp_a2_intro" and any(e[0]=="portal_orange" for e in proof["events"]):
            raise ValueError(f"Orange changed before its upgrade in {s}")
        shots.append(s)
    def special_case(name,stage,actions,ordered):
        doc=read(ROUTES/(stage+".json"))
        base=stage.split("__")[0]
        last=stages.index(stage)+1==len(stages) or not stages[stages.index(stage)+1].startswith(base+"__")
        doc.update(prompt=key(stage),actions=story_actions(base,actions,first_stage=stage==base,
                   last_stage=last,stage_id=stage),ordered_events=ordered)
        r=play(name,{"sections":[doc]},stage)[0]
        if not r["passed"]:
            raise ValueError(f"Failed {name}; inspect {out/name/'route.json'}")

    jazz=read(ROUTES/"sp_a1_intro4.json")
    actions=list(jazz["actions"])
    i=next(i for i,a in enumerate(actions) if a.get("flag")=="loaded_shelf_cube")
    socket=next(a for a in reversed(actions[:i]) if a.get("use"))
    actions[i+1:i+1]=[socket,{"wait":.7},socket,{"wait":.7},{"flag":"loaded_shelf_cube"}]
    special_case("lift-and-reseat-second-weight","sp_a1_intro4",actions,
                 jazz["ordered_events"]+[["weight_plate_off","shelf_cube"],["weight_plate_on","shelf_cube"]])

    stage="sp_a1_intro5__catapult"
    stop=read(ROUTES/(stage+".json"))
    actions=list(stop["actions"])
    i=next(i for i,a in enumerate(actions) if a.get("use"))
    actions[i:i]=[actions[i],{"wait":2.4}]
    special_case("miss-and-retry-timed-stop",stage,actions,[["relay","cube_launched"]]+stop["ordered_events"])
    write(out/"summary.json",{"production":not args.scratch,"worker_sha256":checksum(ENGINE.with_name("ore_game.exe")),
           **({} if args.scratch else {"catalog_sha256":checksum(CATALOG)}),
           "early_level_hashes":{s:checksum(level_path("solo",s)) for s in early},
           "ordinary_walk_and_jump_attempts":len(distances),"blocked_orange_then_normal_solve":shots,
           "second_weight_released_and_reseated":True,"cube_launch_recovered_after_miss":True})
    print(f"{len(distances)} walk/run-jump attempts kept outside exit reach; {len(shots)} denied-orange cases solved normally.")


if __name__=="__main__":
    main()
