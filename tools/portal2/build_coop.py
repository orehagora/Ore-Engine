"""Build the paired courses and the three motion routes in their surveyed order."""

import copy
import csv
from pathlib import Path

from build_solo import HERE, ROOT, ROUTES, STUDY, box, compile_stage, model, prop, save
from coop_facility import install as install_facility


ROOMS = ROOT / "library/layouts/games/portal2/coop"
PROFILES = {"ball": "ballast", "disc": "ballast", "catch": "catapult",
            "rinse": "ballast", "extended": "ballast"}


def read_rows():
    with (STUDY / "mechanics/map-mechanics.csv").open(encoding="utf-8-sig", newline="") as src:
        for row in csv.DictReader(src):
            if row["route"] != "Solo":
                yield "coop", row
    with (STUDY / "mechanics/motion-chambers.csv").open(encoding="utf-8-sig", newline="") as src:
        for i, raw in enumerate(csv.DictReader(src), 1):
            branch = raw["branch"]
            yield "motion-coop" if branch == "coop" else branch, {
                "order": str(112 + i), "route": branch, "map_id": raw["map_id"],
                "map": "Motion " + branch.title() + " " + raw["chamber"],
                "chapter_or_course": "Motion " + branch.title(), "source_still": raw["first_frame"],
                "visible_in_still": raw["first_observed_state"], "player_action": raw["player_action_in_text"],
                "source_section": raw["direct_walkthrough"]}


def switch_rule(level, name, at, *, after=None, look=False):
    condition = {"look": at, "within": 16, "range": 10, "hold": .24} if look else {"enter": at, "r": .65}
    conditions = [{"flag": after}, condition] if after else [condition]
    level.setdefault("triggers", []).append({"id": name, "when": conditions, "do": [{"set": name}]})


def partner_stations(level, points, spread=1.15):
    level["seats"] = {"count": 2, "view": "split", "split": "side", "spread": spread,
                      "colours": ["#5bb7e4", "#ee963f"], "partner_stations": points}
    for point in points:
        prop(level["items"], "deck_switch_amber", point["at"], .88)


def gate(level, required):
    relay = level["relay"]
    relay.setdefault("required_flags", []).extend(required)
    if not relay.get("door"):
        gx, gy, gz = level["goal"]
        relay["door"] = {"p": [gx, gy + 1.22, gz - .70], "s": [1.92, 2.44, .20]}
    relay["door_flags"] = required


def calibrate(level, route, kind):
    # Two colors identify the robot lanes from the first greeting to the exit.
    items = level["items"]
    left, right = ([-2.7, 1.55, 2.2], [2.7, 1.6, .2])
    for p, colour in ((left, "#56bcf6"), (right, "#e3a146")):
        box(items, [p[0], p[1], p[2]-.10], [1.55,1.05,.12], "#303d49", ghost=1)
        box(items, p, [.62,.55,.10], colour, glow=1, ghost=1)
    switch_rule(level, "first_signal", left, look=True)
    switch_rule(level, "second_signal", right, after="first_signal", look=True)
    partner_stations(level, [{"at": [3.15, 0, 4.0], "arrived": "partner_ack", "after":"first_signal"},
                              {"at": [3.15, 0, -.1], "arrived": "partner_reply", "after":"second_signal"}])
    if kind == "greeting":
        prop(items, "box_camera", [0,2.5,-4.4], 1.6)
    else:
        prop(items, "box_display", [-2.7,.15,2.0], 1.2, solid=True)
        prop(items, "box_display", [2.7,.15,0], 1.2, solid=True)
    gate(level, ["second_signal", "partner_reply"])
    route["actions"] = [{"wait":.4},{"aim":left,"wait":.48},{"flag":"first_signal"},
                         {"aim":right,"wait":.48},{"flag":"second_signal"},
                         {"wait":3.1},{"flag":"partner_reply"},{"walk":level["goal"]}]
    route["required_events"] = [["partner","partner_reply"]]


def paired_switches(level, route, kind):
    items = level["items"]
    timed = kind == "countdown"
    sx = -2.8
    for i in range(3 if kind == "maze" else 2):
        box(items, [0, 1.4, 2-i*3.5],[.12, 2.8,2.8],"#82969b")
        box(items, [0, 2.85, 2-i*3.5],[.18,.12,3.0],"#354754")
    for i, z in enumerate((2.5,-2.5)):
        prop(items, "deck_switch_blue", [sx,0,z], 1.1)
        switch_rule(level, "first_pad" if i == 0 else "second_pad", [sx,0,z],
                    after=None if i == 0 else "partner_far")
    partner_stations(level, [{"at":[2.8,0,2.5],"arrived":"partner_near","after":"first_pad"},
                             {"at":[2.8,0,-2.5],"arrived":"partner_far","after":"partner_near"}])
    # The secondary runner stays on the pressure plate while seat 0 uses the exit.
    level["relay"]["plate"] = {"p":[2.8,.025,-2.5],"partner": True,"model":model("deck_switch_amber")}
    gate(level, ["partner_far","second_pad"])
    route["actions"] = [{"wait":.35},{"walk":[sx,0,2.5]},{"wait":3.0},
                        {"flag":"partner_far"},{"walk":[sx,0,-2.5]},{"flag":"second_pad"}]
    if timed:
        target = [sx,1.2,-4.1]
        prop(items, "switch_post_cyan", [sx,0,-4.1], solid=True)
        level["triggers"].append({"id":"synchronise",
            "when":[{"flag":"partner_far"},{"flag":"second_pad"},{"look":target,"within":18,"range":3,"hold":.10}],
            "once":False,"do":[{"qte":{"key":"E","window":2.5,"prompt":"E  CONFIRM ON THE COUNT",
                                      "pass":[{"set":"in_sync"}],"fail":[{"say":"Look away and signal again.","for":2}]}}]})
        level["relay"]["required_flags"].append("in_sync")
        route["actions"].extend([{"aim":target,"wait":.22},{"aim":target,"use":True},
                                 {"wait":.12},{"flag":"in_sync"}])
    route["actions"].append({"walk":level["goal"]})
    route["required_events"] = [["partner","partner_far"]]


def handoff(level, route):
    items, relay = level["items"], level["relay"]
    # Glass wall and a waist-high transfer hatch separate the two paths.
    for z,length in ((3.9,2.0),(-3.5,6.3)):
        box(items,[.45,1.42,z],[.15,2.84,length],"#77959e")
    box(items,[.45,2.48,1.35],[.22,.42,3.2],"#354551")
    relay["cube"]={"p":[-2.6,.36,3.0],"model":model("blue_core_cube"),"model_scale":.72}
    relay["plate"]={"p":[2.35,.035,-4.5],"model":model("deck_switch_amber"),"ballast_only":True}
    relay["partner_handoff"]={"socket":relay["plate"]["p"]}
    partner_stations(level, [{"at":[1.13,0,1.40],"arrived":"partner_at_handoff"},
                             {"at":[2.35,0,-4.5],"arrived":"partner_at_socket","after":"partner_carrying_load"}],
                     spread=2.1)
    gate(level, ["partner_load_delivered"])
    route["actions"]=[{"wait":.45},{"walk":[-2.6,0,4.5]},
                       {"aim":[-2.6,.33,3.0],"use":True},{"walk":[-.83,0,1.4]},
                       {"aim":[1.16,1.18,1.4],"wait":.20},
                       {"aim":[1.16,1.18,1.4],"use":True},{"wait":3.4},
                       {"flag":"partner_load_delivered"},{"walk":[-1.5,0,-6.0]},
                       {"walk":level["goal"]}]
    route["required_events"]=[["relay","ballast"],["partner","received_load"],["partner","delivered_load"]]


def ordinary_partner(level, route, kind):
    # Show the robot working on the approach, even when the player's apparatus is on
    # a separated ledge. Its release is tied to an actual game event.
    start = level["start"]
    p = [start[0]+1.3, start[1], start[2]-.5]
    cases = {"mirror":"ballast","ball":"ballast","ballast":"ballast","disc":"ballast","catch":"ballast",
             "catapult":"ballast","reverse":"control","valve":"control","coat":"control",
             "sequence":"ballast","beam":"receiver","crossed_beam":"receiver","bridge":"bridge",
             "fling":"crossing","portal":"crossing","gravity":"crossing","speed":"speed","bounce":"bounce"}
    signal = cases.get(kind)
    if signal:
        level.setdefault("triggers",[]).append({"id":"release_partner","when":{"event":"relay","what":signal},
                                               "do":[{"set":"release_partner"}]})
    else:
        switch_rule(level, "release_partner", start)
    partner_stations(level,[{"at":p,"arrived":"partner_station_ready","after":"release_partner"}],spread=.60)
    level["relay"].setdefault("required_flags", []).append("partner_station_ready")
    route["actions"][-1:-1]=[{"wait":.7},{"flag":"partner_station_ready"}]
    route["required_events"].append(["partner","partner_station_ready"])


def motion_reach(level, route):
    relay = level["relay"]
    relay["cube"].update(pickup_reach=6.0, carry_distance=3.6, snap_reach=6.0)
    cube = relay["cube"]["p"]
    actions = route["actions"]
    grab = next(i for i,a in enumerate(actions) if a.get("use"))
    actions[grab-1]={"walk":[cube[0]+.2,0,cube[2]+3.75]}
    plate=relay["plate"]["p"]
    put = next(i for i,a in enumerate(actions[grab+1:],grab+1) if a.get("use"))
    actions[put-1]={"walk":[plate[0],0,plate[2]+3.55]}


def configure(row, branch, idx, kind, hint, stage, last):
    room, route = compile_stage(row, idx, PROFILES.get(kind,kind), hint, stage, last)
    level, relay = room["level"], room["level"]["relay"]
    relay.update(projector=True,projector_channels=2)
    if kind in ("calibrate","greeting"):
        calibrate(level,route,kind)
    elif kind in ("partner_door","countdown","maze","hub"):
        paired_switches(level,route,kind)
    elif kind == "handoff":
        handoff(level,route)
    elif branch in ("coop","motion-coop"):
        ordinary_partner(level,route,kind)
    if kind == "extended":
        motion_reach(level,route)
    if kind in ("ball","disc"):
        relay["cube"]["model"] = model("amber_orb" if kind=="ball" else "blue_target")
        relay["plate"]["model"] = model("deck_switch_open_ring" if kind=="ball" else "angled_cradle")
    if kind == "rinse":
        # The curtain is a water wash in the source, so it does not disintegrate the load.
        pos = [2.85,0,1.5]
        switch_rule(level,"cleaned",pos)
        relay["required_flags"].append("cleaned")
        for i in range(7):
            box(level["items"], [pos[0]+(i-3)*.34,1.08,pos[2]-.12],
                [.036,2.15,.04],"#79bfcf",glow=1,ghost=1)
    if branch in ("coop","motion-coop"):
        prop(level["items"],"amber_field_emitter",[level["goal"][0]+1.27,level["goal"][1],level["goal"][2]],.7)
    if last and branch in ("coop","motion-coop"):
        relay.setdefault("zones",[]).append({"mode":"scrub","exit_field":True,
            "p":[level["goal"][0],level["goal"][1]+.7,level["goal"][2]+.5],"s":[2.8,2.8,1.35]})
        relay["require_exit_field"]=True
        route["required_events"].append(["relay","exit_field_crossed"])
    relay["guide"]=copy.deepcopy(route["actions"])
    install_facility(level,route,stage)
    room["study_action"]=row["player_action"]
    room["source_view"]=row["source_still"]
    room["branch"]=branch
    return room,route


def main():
    plans={}
    for line in (HERE/"coop_chambers.txt").read_text(encoding="utf-8").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        map_id,*entries=[part.strip() for part in line.split("|")]
        plans[map_id]=[entry.split(":",1) for entry in entries]
    order={}
    rows=list(read_rows())
    if list(plans)!=[r["map_id"] for _,r in rows]:
        raise ValueError("Map IDs differ from the checked course order")
    for branch,row in rows:
        stages=plans[row["map_id"]]
        for i,(kind,hint) in enumerate(stages,1):
            stage=row["map_id"] if i==1 else f"{row['map_id']}__{i:02d}_{kind}"
            room,route=configure(row,branch,i,kind,hint,stage,i==len(stages))
            save(ROOMS/(stage+".json"),room)
            save(ROUTES/(stage+".json"),route)
            order.setdefault(branch,[]).append(stage)
    for branch,stages in order.items():
        save(ROUTES/(branch+"_index.json"),stages)
    print({branch:len(stages) for branch,stages in order.items()})


if __name__=="__main__":
    main()
