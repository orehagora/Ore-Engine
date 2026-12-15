"""Build the two awakenings, wellness check and container ride before chamber 00."""

import json
import shutil

from build_solo import PROP_LIBRARY, ROOMS, ROOT, ROUTES, box, model, prop, save
from story import duration, story_data, voice_steps, voice_wait
from chassis import daylight_panel, vault_mural


def vault_door():
    """The shared panelled door with a collider: shut, it keeps the player in; the trigger slides both aside."""
    source = ROOT / "assets/props/fu_door/fu_door"
    target = PROP_LIBRARY / "vault_door/vault_door"
    target.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source.with_suffix(".glb"), target.with_suffix(".glb"))
    side = json.loads(source.with_suffix(".json").read_text(encoding="utf-8"))
    resource = "res://" + target.with_suffix(".glb").relative_to(ROOT).as_posix()
    side.update(name="vault_door", path=resource, solid=side["size"])
    save(target.with_suffix(".json"), side)
    return resource


def build(output=None):
    items, triggers, scenes, actions = [], [], {}, []
    lines = {r["id"]:r for r in story_data()["sp_a1_intro1"]}
    voices = {cue: voice_steps(row) for cue, row in lines.items()}
    bedroom = [0, .1, 2.4]
    exit_point = [0, .1, -8]
    lamp, floor, picture = [0, 3.45, 0], [0, .02, 1.7], [-2.5, 1.9, -4.7]
    def slab(p, s, c, **fields):
        box(items, p, s, c, **fields)

    slab([0, -.22, -1.8], [9, .44, 13.5], "#4b5040")
    slab([0, 3.72, 0], [9, .22, 10], "#aaa18e")
    slab([-4.5, 1.8, 0], [.25, 3.6, 10], "#989079")
    slab([0, 1.8, 5], [9, 3.6, .22], "#958b74")
    items.append({"p":[0,.17,4.86],"glb":vault_mural(),"ghost":1})
    for x in (-2.59, 2.59):
        slab([x, 1.8, -5], [3.83, 3.6, .28], "#a59f86")
    slab([0, 3.06, -5], [1.37, 1.08, .28], "#a19780")
    for x in range(-4,5):
        slab([x,3.585,0],[.022,.025,10],"#857e69",ghost=1)
    for z in range(-4,5):
        slab([0,3.582,z],[9,.025,.022],"#857e69",ghost=1)
    for side in (-1,1):
        slab([side*2.6,.92,-4.82],[3.8,.07,.07],"#817355",ghost=1)
        slab([side*2.6,.11,-4.82],[3.8,.17,.09],"#77664d",ghost=1)
        for i in range(6):
            slab([side*(.85+i*.65),1.8,-4.849],[.018,3.42,.012],"#847b68",ghost=1)
    # Window faces the passing storage racks; two sills leave a real opening.
    for y, height in ((.44, .88), (3.18, .8)):
        slab([4.5, y, 0], [.22, height, 10], "#90856e")
    for z in (-4.8, -2.4, 0, 2.4, 4.8):
        slab([4.5, 1.8, z], [.18, 3.6, .11], "#4f5251")
    # Glazing between the sills: solid, so the player cannot leave through the window.
    slab([4.5, 1.83, 0], [.04, 1.9, 10], "#b9c8c6", glass=1)
    for i,z in enumerate((-3.6,-1.2,1.2,3.6)):
        items.append({"id":f"daylight-{i}","glb":daylight_panel(),"p":[4.61,1.83,z],"ghost":1})
    slab(lamp, [1.65, .10, .60], "#f6e7ba", ghost=1, glow=1)
    for x in (-4.4,4.4):
        slab([x,.15,0], [.12,.3,10], "#514c45")
    for z in range(-13, 16, 4):
        slab([12, 2.2, z], [4,4.4,3.8], "#617171")
        slab([9.94, 2.4, z], [.08,1.15,2.65], "#546a70", ghost=1)
        slab([9.88, 4, z], [.09,.12,3.4], "#f5a94e", ghost=1, glow=1)
    # Furniture collides; the wall-hung picture stays a pass-through overlay like the mural.
    for name, p, angle, scale in (
        ("warm_bed", [-3.25,.02,2.75], 90, 1.18), ("drawer_cabinet", [-3.6,0,.5], 90, 1),
        ("table_lamp", [-3.65,.85,.5], 0, 1), ("box_display", [3.7,1.05,-2.9], 235, .95),
        ("tall_utility_cabinet", [3.7,0,-2.9], 235, .9),
        ("mountain_picture", [-2.5,1.5,-4.72], 0, 1.5),
        ("planter", [3.65,0,2.4], 0, 1.4), ("yellow_telephone", [-3.1,.87,.5], 0, .8),
        ("wooden_bench", [-3.8,0,-2.8], 90, .88),
    ):
        prop(items,name,p,scale,angle,solid=name!="mountain_picture")
    door_model = "res://assets/props/portal2/vault_door/vault_door.glb" if output else vault_door()
    items.append({"id":"bedroom-door","glb":door_model,"p":[0,0,-4.96],"scale":1.22})
    items.append({"id":"visitor","glb":model("blue_orb"),"p":[0,1.48,-5.65],"scale":.72,"ghost":1})
    for i,z in enumerate((-2.4,2.2,6.8)):
        items.append({"id":f"moving-crate-{i}","glb":model("shipping_crate"),"p":[7.7,1,z],
                      "scale":2.1,"ghost":1})
    for x in (-1.35,1.35):
        slab([x,1.45,-7], [.20,2.9,3.75], "#53636b")
        slab([x*.9,.34,-7.1], [.05,.11,3], "#e89c53", ghost=1, glow=1)
    slab([0,1.45,-8.6], [2.9,2.9,.2], "#53636b")  # corridor end: the floor stops at z -8.55
    def rule(name, when, steps):
        triggers.append({"id":name,"when":when,"do":steps,"bot":False})
    def scene(key, when, steps, lock=False):
        scenes[key] = {"lock":lock, "skip":False, "steps":steps}
        rule("cue-"+key, when, [{"scene":key}])
    def guide(text):
        return {"say":text,"for":5,"subtitle":True}
    scene("SP-01", {"timer":.16},
          [{"camera":{"from":[-1.6,1.78,-3.3],"to":[-1.85,1.54,-2.9],"look":[.35,.9,2.45],"over":3}},
           *voices["SP-01"],{"camera":"off"},guide("Look up.")])
    rule("look-up", [{"flag":"SP-01-heard"},{"look":lamp,"within":27,"hold":.35}],
         [{"set":"saw-ceiling"},guide("Look down.")])
    rule("look-down", [{"flag":"saw-ceiling"},{"look":floor,"within":36,"hold":.35}],
         [{"set":"saw-floor"},guide("Face the painting.")])
    rule("picture", [{"flag":"saw-floor"},{"look":picture,"within":23,"hold":.45}],
         [{"set":"saw-painting"},guide("Return to bed.")])
    scene("SP-02", [{"flag":"saw-painting"},{"enter":[-2.35,0,2.75],"r":1.1}],
          [{"fade":"out","over":.4},{"wait":.55},*[{"hide":f"daylight-{i}"} for i in range(4)],
           {"ambient":"#868479"},{"fade":"in","over":1},*voices["SP-02"]], True)
    # The visitor calls through the shut door as soon as the player wakes again.
    scene("SP-03", {"flag":"SP-02-heard"}, [*voices["SP-03"],guide("Walk through the door.")])
    rule("door-push", [{"flag":"SP-03-heard"},{"enter":[0,0,-4.57],"size":[1.22,2.5,.42]}],
         [{"set":"door-pushed"},{"move":"bedroom-door","by":[2.1,0,0],"over":.65},
          {"move":"visitor","by":[0,.12,1.05],"over":.8}])
    scene("SP-03b", [{"timer":8,"since":"SP-03-heard"},{"not":"door-pushed"}],
          [{"set":"door-reminder-started"}, *voices["SP-03b"]])
    # The contact starts the panel moving. Reaching the far side of its collider
    # completes the player's action, even if they first walk away and return.
    rule("door-crossed", [{"flag":"door-pushed"},{"enter":[0,0,-6.45],"size":[2.25,2.5,1.0]}],
         [{"set":"door-crossed"}])
    scene("SP-03a", [{"flag":"door-crossed"},{"not":"door-reminder-started"}], voices["SP-03a"])
    rule("door-ack-after-reminder", [{"flag":"door-crossed"},{"flag":"SP-03b-heard"}],
         [{"scene":"SP-03a"}])
    cabin_moves = [{"move":f"moving-crate-{i}","by":[0,0,-11.2],"over":4.8} for i in range(3)]
    scene("SP-04", {"flag":"SP-03a-heard"},
          [{"camera":{"from":[1.1,1.48,-.3],"to":[.4,1.59,.7],"look":[8,2,2],
                      "look_to":[8.5,1.7,-3],"over":4.9}},*cabin_moves,
           *voices["SP-04"],{"camera":"off"},guide("Exit the container.")],True)
    def watch(point):
        return {"aim":point,"wait":.66}
    walk_to_door = {"walk":[0,.1,-4.55],"stop":.12}
    walk_through_door = {"walk":[0,.1,-6.23]}
    intro_time = duration("SP-01")
    ride_time = sum(voice_wait(cue, duration(cue)) for cue in ("SP-03a","SP-04"))
    actions.extend([{"wait":voice_wait("SP-01", intro_time)+.35},watch(lamp),watch(floor),watch(picture),
                    {"walk":[-1.75,.1,2.75]},{"wait":duration("SP-02")+1.0},{"walk":[0,.1,1.7]},
                    walk_to_door, walk_through_door,
                    {"wait":ride_time+.5},
                    {"walk":exit_point}])
    level = {"start":bedroom,"goal":exit_point,"goal_reach":.85,"sky":"#819397","ambient":"#c3b49c",
             "sun":[-40,-20],"items":items,"triggers":triggers,"scenes":scenes,"relay":{
             "name":"RELAXATION VAULT","hint":"Follow the wellness check.",
             "projector":False,
             "required_flags":["SP-04-heard"],"guide":actions}}
    room = {"title":"Container Ride","section":"sp_a1_intro1","level":level}
    proof = list(actions)
    spoken = intro_time
    proof[0:1] = [{"wait":.5},{"capture":"caption-first","native_view":True},
                  {"wait":.7},{"capture":"01-bedroom"},
                  {"wait":max(0,spoken/2-1.2)},{"capture":"caption-middle","native_view":True},
                  {"wait":max(0,spoken/2-.15)},{"capture":"caption-last","native_view":True},
                  {"wait":voice_wait("SP-01", spoken)-spoken+.6}]
    # Sample the request while it is playing and the acknowledgment after the crossing.
    pre_door = proof.index(walk_to_door)
    proof.insert(pre_door, {"capture":"caption-visitor","native_view":True})
    after_crossing = proof.index(walk_through_door) + 1
    proof[after_crossing:after_crossing] = [
        {"aim":[0,1.6,-4.5],"wait":.1},{"capture":"02-door-visitor"}]
    bedside = next(i for i,a in enumerate(proof) if a == watch(picture)) + 1
    proof[bedside:bedside] = [{"capture":"bedside-native","native_view":True},{"capture":"bedside-small","small_view":True},{"capture":"bedside-1080p","full_hd_ui":True}]
    route = {"section":"sp_a1_intro1","goal":exit_point,"actions":proof,
             "ordered_events":[["scene_end","SP-01"],["flag","saw-painting"],["scene_end","SP-02"],
                               ["scene_end","SP-03"],["flag","door-pushed"],["flag","door-crossed"],
                               ["scene","SP-03a"],["scene_end","SP-03a"],["scene_end","SP-04"]]}
    save((output or ROOMS)/"sp_a1_intro1.json",room)
    save((output/"routes" if output else ROUTES)/"sp_a1_intro1.json",route)


if __name__ == "__main__":
    import argparse
    from pathlib import Path

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="Write isolated room and route records")
    build(parser.parse_args().output)
