"""Author the Ore solo route using the checked map order and native interactive apparatus."""

import copy
import csv
import json
import math
import shutil
from pathlib import Path

from lift import attach_cabin
from chamber_views import dress_entry
from midgame_views import dress_midgame
from early_chambers import dress_early
from first_device import repair as repair_first_device
from late_chambers import dress_late
from late_solutions import revise_late_solution
from catapult_intro import repair as repair_launch


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
STUDY = ROOT / "library/refs/portal_2_clean"
ROOMS = ROOT / "library/layouts/games/portal2/solo"
ROUTES = HERE / "routes"
PROP_SOURCE = ROOT / "work/sol-ps1-packs/assets/exact-prompt/ore-data/assets/props"
PROP_LIBRARY = ROOT / "assets/props/portal2"
APPARATUS = json.loads((HERE / "apparatus.json").read_text())


def save(path, obj):
    # A "solid" prop stays ghost while the dress passes strip ghost dressing; it collides once saved.
    for item in obj.get("level", {}).get("items", []) if isinstance(obj, dict) else []:
        if item.pop("solid", 0):
            item.pop("ghost", None)
    path.parent.mkdir(parents=True, exist_ok=True)
    data = json.dumps(obj, ensure_ascii=False, separators=(",", ":"), allow_nan=False) + "\n"
    if not path.exists() or path.read_text(encoding="utf-8") != data:
        path.write_text(data, encoding="utf-8")


def model(name):
    target = PROP_LIBRARY / name
    target.mkdir(parents=True, exist_ok=True)
    for ext in (".glb", ".json"):
        dest = target / (name + ext)
        src = PROP_SOURCE / name / (name + ext)
        if not dest.exists():
            shutil.copy2(src, dest)
    return "res://" + (target / (name + ".glb")).relative_to(ROOT).as_posix()


def prop(items, name, pos, scale=1.0, yaw=0, solid=False):
    """Decorative by default (ghost). solid=True: the player collides with the model's
    base-centred bounds, written once into its sidecar as "solid" (as vault_door does).
    The placement carries a "solid" mark until save() drops its ghost flag."""
    glb = model(name)
    if solid:
        side_path = PROP_LIBRARY / name / (name + ".json")
        side = json.loads(side_path.read_text(encoding="utf-8"))
        if "solid" not in side:
            side_path.write_text(json.dumps({**side, "solid": side["size"]}, indent=2, ensure_ascii=False), encoding="utf-8")
    items.append({"glb": glb, "p": pos, "scale": scale, "yaw": yaw, "ghost": 1, **({"solid": 1} if solid else {})})


def box(items, pos, size, colour, **extra):
    items.append({"p": pos, "s": size, "c": colour, **extra})


def source_landmarks(row, items, left, right, rear, front, high, colours):
    """Stage the large visible landmarks from the eye-level spatial ledger around the puzzle."""
    if row["map_id"].startswith("mp_"):
        return
    number=int(row["order"])
    pale, concrete, steel, light=colours
    length=front-rear
    width=right-left
    centre=(left+right)/2

    def deck(x, z, y, w, d):
        box(items,[x,y,z],[w,.24,d],steel,ghost=1)
        for dx in (-w*.45,w*.45):
            box(items,[x+dx,y+.64,z],[.045,.06,d],"#b88d55",ghost=1)
            for dz in (-d*.38,d*.38):
                box(items,[x+dx,y+.36,z+dz],[.055,.68,.055],steel,ghost=1)
    def pipe(x,y,z,scale,yaw=0):
        items.append({"glb":"res://assets/level/pipe_run/pipe_run.glb","p":[x,y,z],
                      "scale":scale,"yaw":yaw,"ghost":1})
    def wire(x,z,y):
        for j in range(11):
            box(items,[x+j*.29,y,z],[.15,.065,.055],light,ghost=1,glow=1)
    def framed_glass(x,z,w,h):
        for dx in (-w*.5,w*.5):
            box(items,[x+dx,h/2,z],[.07,h,.08],steel,ghost=1)
        for y in (.12,h*.5,h):
            box(items,[x,y,z],[w,.045,.065],"#83b8bf",ghost=1)
    def gantry():
        deck(left+1.18,rear+length*.48,high*.43,1.6,length*.76)
        deck(right-1.18,rear+length*.32,high*.53,1.6,length*.35)
    def dropper():
        prop(items,"open_instrument_housing",[right-2.2,high-.98,rear+length*.37],1.55,180)
        for dx in (-.63,.63):
            box(items,[right-2.2+dx,high-.32,rear+length*.37],[.09,.7,.1],steel,ghost=1)
    def machine_ring():
        # Suspended centre head, twin armatures and hanging wire raceways.
        prop(items,"drum_gimbal",[centre, high-.88, rear+2.25],2.6,180)
        prop(items,"blue_orb",[centre-.35,high-1.8,rear+2.12],1.45,165)
        for k in range(12):
            angle=k*math.tau/12
            box(items,[centre+2.3*math.cos(angle),high-.18,rear+2.4+1.85*math.sin(angle)],
                [.76,.25,.29],steel,yaw=90-k*30,ghost=1)
        for off in (-1.7,1.7):
            pipe(centre+off,high-1.35,rear+1.15,.85,90)
    def shower(colour):
        dropper()
        for k in range(6):
            prop(items,colour+"_cluster_study",[right-2.2+(k%2)*.10,high-1.5-k*.37,rear+length*.37],.21+k*.025)
        box(items,[right-2.2,.012,rear+length*.37],[2.05,.018,1.5],
            {"blue":"#438bd0","white":"#e5e5d6","amber":"#d58336"}[colour],ghost=1)

    if number in {1,3,5,6,7,8,9}:
        for i in range(6):
            box(items,[left+1.2+(i%3)*.62,high-.64-(i%2)*.45,rear+1.5+i*1.10],
                [1.9+(i%2)*.45,.2,.57],concrete,yaw=(i*23)%82,ghost=1)
        if number in {1,8}:
            for i in range(4):
                prop(items,"planter",[left+.75,0,rear+1+2*i],1.25+i*.14,solid=True)
        if number in {3,6,7}:
            for i in range(3):
                deck(right-.9,rear+1.75+i*2.5,.82+i*.76,1.05,2.1)
        if number==9:
            for side in (left+1.1,right-1.1):
                for i in range(4):
                    prop(items,"open_instrument_housing",[side,.3+i*.38,rear+2+i*2.7],2.15,90)
    if number in {4,5,10,11,14,16,18,19,20,24,26,29,48,49,54,57}:
        wire(right-3.9,rear+.26,1.65)
        deck(left+.96,rear+length*.4,1.8 if number<30 else 2.6,1.22,4.7)
    if number in {12,13,19,23,25,26,28,29,55,56}:
        for i in range(2 if number==12 else 3 if number==29 else 1):
            z=rear+2.05+i*1.9
            prop(items,"red_beam_emitter",[left+.37,2.62+i*.57,z],.82,90)
            box(items,[centre,2.83+i*.57,z],[width-.9,.027,.027],"#ff3a35",ghost=1,glow=1)
    if number in {17,22,24,25,52,55}:
        framed_glass(left+2.12,front-1.1,2.8,3.55)
        if number in {22,24,25}:
            for i in range(2 if number!=22 else 1):
                prop(items,"chalk_tripod",[left+.85+i*1.65,0,front-2.24],1.2,160+i*35,solid=True)
    if number in {14,15,18,21,24,26,27,28,48,50,53,54}:
        dropper()
    if number in {20,21,26,27,30,49,50,51,52,53,58}:
        deck(right-1.1,rear+length*.38,3.65,1.6,5.5)
    if number in {30,31,32,33,34,35,36,37,38,39,43,46,47,59,60,61,62}:
        gantry()
        for i in range(3):
            pipe(right-.50,high-1.12+(i%2)*.28,rear+length*(i+1)/4,1.6)
    if number in {31,32,33,34,35,36,59,60,61}:
        for i in range(4):
            prop(items,"segmented_roller",[left+1.22,1.1,rear+1.5+i*1.45],1.4,90)
            box(items,[right-.19,1.55+i*.48,rear+1.2],[.065,.27,.45],"#ee6b36",ghost=1,glow=1)
    if number in {36,37,62}:
        machine_ring()
    if number in {38,39,43,47}:
        prop(items,"ivory_hatch",[left+2,1.2,rear+.38],3.3)
        items.append({"glb":"res://assets/level/floodlight_tower/floodlight_tower.glb",
                      "p":[right-1,0,rear+1.4],"scale":.55,"yaw":145,"ghost":1,"solid":1})  # sidecar collider: the mast base
    if number in {40,41,42,44,45,46,47,57,58}:
        shower("white" if number in {46,47} else "amber" if number in {44,45,57} else "blue")
        if number==42:
            for k in range(5):
                box(items,[left+1.3+.33*k,3.75,rear+1.6],[.04,2.1,.04],steel,ghost=1)

def palette(row):
    order = int(row["order"])
    if row["map_id"].startswith("mp_"):
        return ("#aab5b6", "#57636a", "#242d32", "#77dcf0")
    if order <= 9:
        return ("#bac1ab", "#69715d", "#363e39", "#abdbc0")
    if order <= 29:
        return ("#d0d2c9", "#656a70", "#333940", "#6fdff1")
    if order <= 37:
        return ("#929c9d", "#585858", "#2c3235", "#d7ab66")
    if order <= 47:
        return ("#a59980", "#695e50", "#393d39", "#e2ba67")
    return ("#aab3bb", "#555e69", "#292f3b", "#8ccef1")


def decorate(row, part, profile, items):
    pale, concrete, steel, light = palette(row)
    decks = profile["decks"]
    left = min(d["x"][0] for d in decks) - .32
    right = max(d["x"][1] for d in decks) + .32
    rear = min(d["z"][0] for d in decks) - .3
    front = max(d["z"][1] for d in decks) + .3
    span, depth = right-left, front-rear
    high = max(d["y"] for d in decks) + (5.5 if part % 3 else 7.5)
    low = min(-1.4, min(d["y"] for d in decks)-.8)
    mid_x, mid_z = (left+right)/2, (rear+front)/2
    for d in decks:
        x0, x1 = d["x"]
        z0, z1 = d["z"]
        top = d["y"]
        box(items, [(x0+x1)/2, top-.18, (z0+z1)/2],
            [x1-x0, .36, z1-z0], steel if top < -2 else concrete)
    # Assemble wall faces from separate panels with visible panel seams.
    # The player sees the structural frame through the staggered upper openings.
    for x in (left, right):
        towards = 1 if x == left else -1
        box(items, [x, (high+low)/2, mid_z], [.30, high-low, depth+.3], steel)
        z_count = math.ceil(depth/2.65)
        width = depth/z_count
        for z_index in range(z_count):
            z = rear+(z_index+.5)*width
            for y_index in range(math.ceil(high/2.2)):
                if y_index >= 2 and (z_index+part)%5 == 0:
                    continue
                colour = pale if (z_index//3+y_index+part)%4 else concrete
                box(items, [x+towards*.16, y_index*2.2+1.03,z],
                    [.075,2.12,width-.065], colour, ghost=1)
            if (z_index+part)%3 == 0:
                box(items,[x+towards*.22,high-.38,z],[.09,.12,width*.8],light,ghost=1,glow=1)
    for z in (rear, front):
        box(items,[mid_x,(high+low)/2,z],[span,high-low,.3],steel)
        for i in range(6):
            box(items,[left+span*(i+.5)/6,high*.48,z+(.18 if z==rear else -.18)],
                [span/6-.06,high*.87,.07],pale if i%3 else concrete,ghost=1)
    # Ceiling trusses also keep dark, mechanically dense scenes readable at player height.
    for i in range(4):
        z = rear+(i+.45)*depth/4
        box(items,[mid_x,high,z],[span,.28,.19],steel,ghost=1)
        box(items,[mid_x+(i%2-.5)*span*.33,high-.17,z],[span*.26,.055,.1],light,ghost=1,glow=1)
    gx, gy, gz = profile["goal"]
    for dx in (-.95,.95):
        box(items,[gx+dx,gy+1.15,gz-.87],[.16,2.3,.25],steel,ghost=1)
        box(items,[gx+dx,gy+1.7,gz-.7],[.09,.64,.065],light,glow=1,ghost=1)
    box(items,[gx,gy+2.32,gz-.87],[2.05,.14,.26],steel,ghost=1)
    box(items,[gx,gy+.018,gz],[1.72,.02,1.6],"#42494d",ghost=1)
    words = row.get("visible_in_still","").lower()
    if any(word in words for word in ("vegetation","foliage","overgrown","plant","vine")):
        for i in range(4):
            prop(items,"planter",[left+.55,0,front-1.3-2.1*i],1.2,i*64,solid=True)
    if any(word in words for word in ("pipe","gantry","machinery","tube","shaft","catwalk")):
        for i in range(3):
            prop(items,"segmented_roller",[right-.6,high-1,mid_z+i*1.7],1.5,90)
    if "glass" in words or "partition" in words:
        for j in range(4):
            box(items,[left+.4,j*.5+.1,mid_z],[.1,.06,depth*.45],"#80a6a8",ghost=1)
        for j in (-1,1):
            box(items,[left+.4,1.04,mid_z+j*depth*.22],[.12,2.05,.12],steel,ghost=1)
    prop(items,"box_camera",[right-.45,high-1.2,front-1.35],.7,225)
    source_landmarks(row,items,left,right,rear,front,high,(pale,concrete,steel,light))
    return left, right, rear, front


def walk(x,y,z):
    return {"walk":[x,y,z]}


def plain_profile():
    return {"start":[0,0,6],"goal":[0,0,-8],
            "decks":[{"x":[-6,6],"z":[-10,8],"y":0}],
            "surfaces":[],"relay":{"kill_y":-5},"walkthrough":[{"wait":.3},walk(0,0,-8)]}


def unique_stage_profiles(kind, actions, profile, items, rules):
    relay = profile["relay"]
    if kind in {"transit","fall","backstage","escape","factory"}:
        colours = ["#353e42","#404747","#373c43"]
        for i in range(5):
            x = (-1 if i%2 else 1)*2.5
            box(items,[x,2.8,4-i*2.6],[2.8,.30,.66],colours[i%3],ghost=1)
            prop(items,"arched_grille",[x,0,4-i*2.6],1.25,90,solid=True)
        points = [[-1.8,0,2.5],[1.55,0,-2.2],[0,0,-7.9]]
        actions[:] = [{"wait":.25}]+[{"walk":p} for p in points]
    if kind in {"valves","carousel"}:
        points = [[-3.4,1.15,2.4],[3.4,1.15,-2.2]]
        if kind=="carousel":
            points.append([-.2,1.15,-5])
        keys = []
        actions[:] = [{"wait":.25}]
        for i,p in enumerate(points):
            flag = "station_" + str(i+1)
            condition = [{"look":p,"range":2.8,"within":17,"hold":.08}]
            if keys:
                condition.append({"flag":keys[-1]})
            # Native relay has one interactive lever. Independent pedestal
            # stations use a focused, explicit E-key quick-time control.
            condition.append({"not":flag})
            success = [{"set":flag},{"say":"Control engaged","for":1.0}]
            rules.append({"id":"operate_"+flag,"when":condition,
                          "do":[{"qte":{"key":"E","window":12,"prompt":"E   ACTIVATE",
                                        "pass":success,"fail":[]}}],"once":False})
            prop(items,"switch_post_blue", [p[0],0,p[2]],1,0,solid=True)
            actions.extend([walk(p[0],0,p[2]+1.4),{"aim":p,"wait":.15},
                            {"use":True,"aim":p},{"wait":.12},{"flag":flag}])
            keys.append(flag)
        relay["required_flags"] = keys
        actions.append({"walk":profile["goal"]})
    if kind=="moon":
        from lunar_face import build
        lunar_dir=PROP_LIBRARY/"lunar_face"
        build(lunar_dir)
        surface = {"p":[0,11.62,-5.5],"s":[6.4,.24,6.4],"relay_surface":"moon","relay_normal":[0,-1,0],"c":"#151a23"}
        profile["surfaces"].append(surface)
        items.append({"glb":"res://assets/props/portal2/lunar_face/lunar_face.glb","p":[0,11.48,-5.5],"ghost":1})
        # Recess the frame on either side of the roof opening so the final shot has a clear path.
        items[:]=[item for item in items if not ("s" in item and item["p"][1]>4.8 and abs(item["p"][2]+5.5)<3.5)]
        for x in (-3.75,3.75):
            box(items,[x,5.25,-5.5],[.44,.39,7.4],"#373e4a",ghost=1)
        for z in (-9.2,-1.8):
            box(items,[0,5.25,z],[7.95,.39,.36],"#373e4a",ghost=1)
        profile["goal"]=[0,0,-4]
        relay["require_second_channel"]=True
        actions[:]=[{"wait":.3},{"walk":profile["goal"]},{"shoot":1,"aim":[0,11.5,-5.5]},{"wait":.2}]


def selector_rooms(row, hint, stage_id):
    """Three enclosed compartments share one selectable endpoint and a single physical cube."""
    hub=[0,0,0]
    bays={"cube_cell":(-10,0),"button_cell":(10,0),"exit_cell":(0,-13)}
    start=[0,0,6]
    goal=[-2,0,-7]
    items=[]
    palette_wall, floor, metal, light=palette(row)
    surfaces=[]
    for index,(name,(x,z)) in enumerate([("hub",hub[::2]),*bays.items()]):
        box(items,[x,-.18,z+3.75],[8.4,.36,8.5],floor)
        for side in (-1,1):
            for panel in range(4):
                flank=x+side*4.1
                along=z+.6+panel*2.07
                if index==0:
                    box(items,[flank,.56,along],[.18,1.12,2.025],"#697471")
                    box(items,[flank,3.84,along],[.2,.32,2.05],metal)
                    box(items,[flank,2.42,along-1],[.095,2.67,.08],metal)
                    box(items,[flank,2.64,along],[.045,.06,2.05],"#789191",ghost=1)
                    box(items,[flank+side*.09,2.52,along+.43],[.04,2.55,.04],"#9baea8",ghost=1)
                else:
                    box(items,[flank,1.95,along],[.2,4.0,2.025],palette_wall if panel%3 else "#687b79")
        colours=("#788079","#75817a","#68736b","#818980","#727c77")
        for tx in range(7):
            for tz in range(7):
                box(items,[x-3.55+tx*1.18,.003,z+.15+tz*1.18],
                    [1.14,.012,1.135],colours[(tx*tz+tz+index)%len(colours)],ghost=1)
        if index==0:
            for stalk,(sx,sz) in enumerate(((-2.9,.25),(-3.5,.75),(-2.6,1.0),(2.9,1.35),(-3.1,2.2))):
                for node in range(7+stalk%3):
                    wind=math.sin(node*.58+stalk)*.16
                    box(items,[sx+wind,3.94-node*.22,sz],[.043,.28,.04],"#45523a",ghost=1)
                    box(items,[sx+wind+(-1)**node*.135,3.9-node*.22,sz+.035],
                        [.32,.095,.16],("#5f794b","#687e48","#475f41")[(stalk+node)%3],ghost=1,yaw=node*28)
        for offset in (-.45,8):
            box(items,[x,2,z+offset],[8.4,4,.22],metal)
            box(items,[x,3.8,z+offset+.16],[3.2,.10,.04],light,ghost=1,glow=1)
        box(items,[x,4.02,z+3.8],[8.4,.18,8.7],metal)
        for side in (-1,1):
            prop(items,"guide_strip_blue" if side==1 else "guide_strip_chalk",
                 [x+side*1.55,0,z+.05],.85,solid=True)
        surfaces.append({"relay_surface":name,"p":[x,1.22,z],"s":[2.7,2.74,.25],
                         "relay_normal":[0,0,1],"c":palette_wall})
    items.extend(surfaces)
    controls=[[-2.6,1.16,3],[2.6,1.16,3],[0,1.16,5.4]]
    for p,asset in zip(controls,["switch_post_blue","switch_post_hazard","switch_post_cyan"]):
        prop(items,asset,[p[0],0,p[2]],1,solid=True)
    cube=[-12,0.34,4.1]
    plate=[12,.035,4.1]
    relay={"name":row["map"],"hint":hint,"projector":False,"anchors":["hub",None],
           "kill_y":-4,"required_crossings":5,"require_exit_field":True,
           "pedestals":[{"p":p,"surface":name,"channel":1} for p,name in zip(controls,bays)],
           "cube":{"p":cube,"model":model("blue_core_cube"),"model_scale":.72},
           "plate":{"p":plate,"model":model("deck_switch_blue")},
           "door":{"p":[-2,1.24,-8.6],"s":[2.4,2.48,.24]},"latch_door":True,
           "zones":[{"mode":"scrub","exit_field":True,"p":[-2,.85,-7.5],"s":[2.6,2.4,.75]}]}
    actions=[{"wait":.3}]
    def press(i):
        p=controls[i]
        # The posts are solid: step behind the post from beside it, use it, and leave the same way.
        actions.extend([walk(p[0]+.9,0,p[2]+1.35),walk(p[0],0,p[2]+1.35),{"use":True,"aim":p},
                        walk(p[0]+.9,0,p[2]+1.35)])
    def through(x,z):
        actions.extend([walk(x,0,z+1.55),
                        {"walk_through":[x,1.2,z+.125],"axis":[0,0,-1]},{"wait":.42}])
    press(0)
    through(0,0)
    actions.extend([walk(-12,0,5.55),{"use":True,"aim":cube}])
    through(-10,0)
    press(1)
    through(0,0)
    actions.extend([walk(12,0,5.45),{"use":True,"aim":[12,.355,4.1]},{"wait":.6}])
    through(10,0)
    press(2)
    through(0,0)
    actions.extend([walk(-2,0,-9.2),{"walk":goal}])
    relay["guide"]=copy.deepcopy(actions)
    level={"start":start,"goal":goal,"goal_reach":.55,"items":items,"relay":relay,
           "sky":metal,"sun":[-48,-28],"ambient":"#d6d4bf"}
    from visual_fields import finish
    finish("selector_rooms", level)
    events=[["relay_pedestal",name] for name in bays]+[["relay","ballast"],["relay","exit_field_crossed"]]
    return ({"section":stage_id,"source_map":row["map_id"],"title":row["map"],
             "chapter":row["chapter_or_course"],"objective":hint,"level":level},
            {"section":stage_id,"actions":actions,"required_events":events,"goal":goal})


def overhead_sign(items,x,y,z):
    letters={"T":("111","010","010","010","010"),"E":("111","100","110","100","111"),
             "S":("111","100","111","001","111")}
    cell=.24
    box(items,[x+1.73,y-.48,z],[4.4,1.53,.12],"#22272d",ghost=1)
    for i,letter in enumerate("TEST"):
        for j,line in enumerate(letters[letter]):
            for k,mark in enumerate(line):
                if mark=="1":
                    box(items,[x+(i*4+k)*cell,y-j*cell,z+.073],[cell*.96,cell*.96,.035],"#deded1",ghost=1)


def tall_apparatus(row,kind,hint,stage_id):
    if kind=="rise_funnel":
        start,goal=[-2,0,5.8],[-2.5,3.0,-7.8]
        decks=[{"x":[-5,6],"z":[-10,8],"y":0},{"x":[-4.2,5.5],"z":[-9,-4],"y":3},
               {"x":[.15,5.5],"z":[-4,-.75],"y":3}]
    else:
        start,goal=[-.45,0,6.2],[-3,0,-10.45]
        decks=[{"x":[-7,7.7],"z":[.35,8],"y":0},{"x":[-7,7.7],"z":[-12,-3.45],"y":0},
               {"x":[-7,-4.35],"z":[-3.5,.4],"y":0},{"x":[-7,7.7],"z":[-3.5,.4],"y":-4.7}]
    profile={"start":start,"goal":goal,"decks":decks}
    items=[]
    bounds=decorate(row,2,profile,items)
    base={"kill_y":-4,"projector":True,"projector_channels":2,"name":row["map"],"hint":hint,
          "cube":{"model":model("open_crate" if kind=="rise_funnel" else "jade_refractor"),"model_scale":.72},
          "plate":{"model":model("deck_switch_blue"),"ballast_only":True},
          "door":{"p":[goal[0],goal[1]+1.24,goal[2]+.82],"s":[2.4,2.48,.24]},"latch_door":True}
    if kind=="rise_funnel":
        base["emitter"]={"mode":"flow","helical":True,"track_ride":True,"p":[1,.10,.55],"dir":[0,1,0]}
        base["cube"]["p"]=[2.7,3.34,-3.6]
        base["plate"]["p"]=[-2.4,3.035,-6]
        base["required_flags"]=["funnel_ridden"]
        overhead_sign(items,-3.9,3.8,-3.6)
        prop(items,"deck_switch_open_ring",[1,.015,.55],1.5)
        box(items,[1,7,.55],[2.2,.18,2.2],"#75818b",ghost=1)
        prop(items,"blue_field_emitter",[1,6.55,.55],1.2)
        # A panel bank beside the current frames the tall shaft and upper landing.
        for j in range(4):
            for k in range(3):
                box(items,[4.85,j*1.4+.72,.5+k*1.24],[.16,1.36,1.21],"#c2c7c6",ghost=1)
        actions=[{"wait":.35},walk(1,0,2.45),{"walk":[1,0,.62],"moving":True,"tolerance":3.8},
                 {"wait":.89},{"drive":[0,0,-1],"seconds":.78},{"wait":.32},
                 walk(2.7,3,-2.22),{"use":True,"aim":[2.7,3.34,-3.6]},
                 walk(2.7,3,-4.77),walk(-2.4,3,-4.77),{"use":True,"aim":[-2.4,3.355,-6]},{"wait":.62},
                 walk(-3.6,3,-4.5),walk(-3.6,3,-7.05),{"walk":goal}]
        events=[["relay","funnel_ridden"],["relay","ballast"]]
    else:
        base["emitter"]={"mode":"bridge","upright":True,"height":3.85,"p":[1.7,2,-8.4],"dir":[1,0,0]}
        base["control"]={"p":[-3.15,1.15,2.35],"launch_cube":{"p":[-4.4,1.35,-6.55],"velocity":[8.4,4.3,0]}}
        base["cube"]["p"]=[-4.4,1.35,-6.55]
        base["plate"]["p"]=[-2.8,.035,-8.6]
        base["required_flags"]=["cube_intercepted"]
        base["require_bridge"]=True
        prop(items,"switch_post_blue",[-3.15,0,2.35],1,solid=True)
        prop(items,"blue_field_emitter",[1.7,1.64,-8.4],.65,90)
        prop(items,"open_instrument_housing",[-4.6,1.23,-6.55],.82,90)
        items.extend([{"relay_surface":"bridge_feed","p":[7.35,2,-8.4],"s":[.22,4.2,2.7],"relay_normal":[-1,0,0],"c":"#a7aaa4"},
                      {"relay_surface":"catch_face","p":[0,2,-4.65],"s":[2.6,4.1,.22],"relay_normal":[0,0,-1],"c":"#b7c0bc"}])
        actions=[{"wait":.35},{"shoot":0,"aim":[7.24,4.04,-8.4]},
                 walk(-5.4,0,2),walk(-5.4,0,-5.4),walk(-3,0,-8.1),
                 {"shoot":1,"aim":[0,2,-4.76]},{"wait":.2},
                 walk(-5.6,0,-7.9),walk(-5.6,0,2.65),walk(-3.15,0,3.8),
                 {"use":True,"aim":[-3.15,1.15,2.35]},{"wait":1.5},{"flag":"cube_intercepted"},
                 walk(-5.6,0,1.75),walk(-5.6,0,-5.18),walk(-1.02,0,-5.45),
                 {"use":True,"aim":[-.42,.33,-6.55]},walk(-2.8,0,-7.15),
                 {"use":True,"aim":[-2.8,.355,-8.6]},{"wait":.6},
                 walk(-4.12,0,-7.2),walk(-4.12,0,-9.65),{"walk":goal}]
        events=[["relay","bridge"],["relay","cube_launched"],["relay","cube_intercepted"],["relay","ballast"]]
    base["guide"]=copy.deepcopy(actions)
    level={"start":start,"goal":goal,"items":items,"goal_reach":.55,"sun":[-47,-23],"ambient":"#bfc6cc","sky":"#272c34","relay":base}
    from visual_fields import finish
    finish(kind, level)
    return ({"section":stage_id,"source_map":row["map_id"],"title":row["map"],
             "chapter":row["chapter_or_course"],"objective":hint,"level":level},
            {"section":stage_id,"actions":actions,"required_events":events,"goal":goal})


BASE = {
    "fixed":"portal","single_fling":"fling","dual":"gravity","pickup1":"portal","pickup2":"gravity",
    "selector":"valve","core":"ballast","sample":"ballast","companion":"ballast","hybrid":"ballast",
    "potato":"ballast","space":"ballast","adventure":"ballast","fact":"ballast","turret":"ballast",
    "bomb":"beam","speed":"coat"
}


def compile_stage(row, index, kind, hint, stage_id, last):
    from laser_chambers import BUILDERS as optical_rooms
    if stage_id in optical_rooms:
        return optical_rooms[stage_id](row,hint,model)
    if kind in {"vault_entry","scanner_entry"}:
        from industrial_stage import industrial_approach
        return industrial_approach(row,kind,hint,stage_id,PROP_LIBRARY,box,prop,walk)
    if kind=="selector_rooms":
        return selector_rooms(row,hint,stage_id)
    if kind in {"wall_catch","rise_funnel"}:
        return tall_apparatus(row,kind,hint,stage_id)
    base = BASE.get(kind,kind)
    profile = copy.deepcopy(APPARATUS[base]) if base in APPARATUS else plain_profile()
    actions = profile["walkthrough"]
    relay = profile["relay"]
    if base=="gravity":
        # Remove the separate archive optional collectible from the component.
        del actions[1:5]
    items, rules = [], []
    decorate(row,index,profile,items)
    unique_stage_profiles(kind,actions,profile,items,rules)
    n = int(row["order"])
    # Enable the correct equipment tier throughout successive rooms.
    tier = 0 if n<3 else 1 if n<9 else 2
    relay.update(name=row["map"],hint=hint,projector=tier>0,projector_channels=tier)
    if kind=="fixed":
        relay["anchors"]=["near","far"]
        actions[:]=[a for a in actions if "shoot" not in a]
    elif kind=="single_fling":
        relay["anchors"]=[None,"tower"]
        actions[:]=[a for a in actions if a.get("shoot")!=1]
    elif kind in {"pickup1","pickup2"}:
        p = profile["start"]
        pickup = [p[0],p[1]+.42,p[2]-1.1]
        relay["projector_pickup"]={"p":pickup,"tier":tier,"reach":1.0,
                                  "model":model("field_instrument_blue" if tier==1 else "field_instrument_amber"),"model_scale":1.1}
        actions[1:1]=[walk(p[0],p[1],p[2]-1.18),{"wait":.2}]
    elif kind=="speed":
        relay.pop("coated_surface",None)
        relay.pop("require_control",None)
        relay.pop("control",None)
        actions[:]=[a for a in actions if "use" not in a]
        relay["required_flags"]=["relay_speed"]
    role_models={"core":"blue_orb","sample":"graphite_tripod","turret":"chalk_tripod",
                 "companion":"rose_core_cube","hybrid":"open_crate","potato":"amber_orb",
                 "space":"amber_orb","adventure":"jade_refractor","fact":"banded_orb"}
    if "cube" in relay:
        mesh = role_models.get(kind, "jade_refractor" if relay["cube"].get("mirror") else "blue_core_cube")
        relay["cube"].update(model=model(mesh),model_scale=.72)
    if "plate" in relay:
        relay["plate"].update(model=model("deck_switch_blue"),model_scale=1.0)
    if "emitter" in relay:
        ep=relay["emitter"]["p"]
        prop(items,"red_beam_emitter" if relay["emitter"]["mode"]=="beam" else "blue_field_emitter",
             [ep[0],ep[1]-.24,ep[2]],.48)
    if kind=="bomb":
        prop(items,"amber_orb",[-4,2,-4],1.8)
    if "control" in relay:
        pos=relay["control"]["p"]
        prop(items,"switch_post_blue",[pos[0],pos[1]-1.18,pos[2]],1,solid=True)
    for surface in profile["surfaces"]:
        items.append({"c":"#d0d4cc",**surface})
    goal=profile["goal"]
    # Final tests have a field at the lift threshold; adjacent records within
    # the same test use simple openings so their tool state is retained.
    field_exit = last and n<30 and kind not in {"core","escape"}
    if field_exit:
        relay["require_exit_field"]=True
        relay.setdefault("zones",[]).append({"mode":"scrub","exit_field":True,
                                              "p":[goal[0],goal[1]+.75,goal[2]+.47],
                                              "s":[2.4,2.7,1.15]})
    pale,_,steel,light=palette(row)
    level={"start":profile["start"],"goal":goal,"goal_reach":.55,"items":items,
           "sky":steel,"ambient":"#c2c3bc","sun":[-42,-28],"relay":relay}
    if rules:
        level["triggers"]=rules
    relay["guide"]=copy.deepcopy(actions)
    events=[]
    if field_exit:
        events.append(["relay","exit_field_crossed"])
    if base in {"ballast","catapult","mirror","reverse","crossed_beam","sequence"}:
        events.append(["relay","ballast"])
    if kind=="pickup1":
        events.append(["relay","projector_acquired"])
    if kind=="pickup2":
        events.append(["relay","projector_upgraded"])
    room={"section":stage_id,"source_map":row["map_id"],"title":row["map"],"objective":hint,
          "chapter":row["chapter_or_course"],"level":level}
    route={"section":stage_id,"goal":goal,"actions":actions,"required_events":events}
    return room,route


BANDS = {
    "teal": {"floor": "#a3ada9", "dark": "#47524f", "light": "#e8ece8", "ceiling": "#56615e", "pit": "#0b0e0d",
             "water": "#5f8f2c", "sky": "#1d2423", "ambient": "#c4ccc8"},
    "brick": {"floor": "#857467", "dark": "#5b4339", "light": "#e3dfd6", "ceiling": "#4a3a33", "pit": "#0d0a09",
              "water": "#6c8a24", "sky": "#1f1916", "ambient": "#c9bba8"},
    "boss": {"floor": "#8e7d5a", "dark": "#4b4337", "light": "#e7e1cf", "ceiling": "#3e372d", "pit": "#100c08",
             "water": "#6f8a2a", "sky": "#16120d", "ambient": "#d2c3a0"},
}
STANDINS = {"ball_launcher": "red_beam_emitter", "ball_catcher": "twin_lens_module", "rocket_sentri": "box_camera",
            "overseer": "ceiling_core/amber", "desk": "drawer_cabinet", "plant": "planter"}
STANDINS_USED = set()


def portal_model(name):
    own = ROOT / "assets/props/portal" / name / (name + ".glb")
    if own.is_file():
        return "res://" + own.relative_to(ROOT).as_posix()
    if name in STANDINS:
        STANDINS_USED.add(name)
        name = STANDINS[name]
    if "/" in name:
        return "res://assets/props/portal2/" + name + ".glb"
    return model(name)


def resolve_models(value):
    if isinstance(value, dict):
        for k, v in value.items():
            if k == "model" and isinstance(v, str) and not v.startswith("res://"):
                value[k] = portal_model(v)
            else:
                resolve_models(v)
    elif isinstance(value, list):
        for v in value:
            resolve_models(v)


def band_sheets(band):
    names = {"floor": "floor", "walls": "wall_dark", "trim": "wall_light", "cap": "trim"}
    files = {role: ROOT / f"assets/games/portal/tex/{band}_{name}.png" for role, name in names.items()}
    if not all(f.is_file() for f in files.values()):
        return None
    sheets = {role: "res://" + f.relative_to(ROOT).as_posix() for role, f in files.items()}
    return {**sheets, "top": "cap", "wall_m": 2, "tile_m": 2, "thin_m": .25, "raised_floor": True}


def compile_portal(stage_id, objective, chamber, last):
    stage = copy.deepcopy(chamber["stages"][stage_id])
    colours = BANDS[chamber["band"]]
    shell = stage.get("room", chamber.get("room"))
    (x0, x1), (z0, z1), (low, high) = shell["x"], shell["z"], shell["y"]
    items = []
    box(items, [(x0+x1)/2, low-.2, (z0+z1)/2], [x1-x0, .4, z1-z0], colours["pit"], glow=1)
    box(items, [(x0+x1)/2, high+.15, (z0+z1)/2], [x1-x0+.6, .3, z1-z0+.6], colours["ceiling"])
    for x in (x0-.15, x1+.15):
        box(items, [x, (low+high)/2, (z0+z1)/2], [.3, high-low, z1-z0+.6], colours["dark"])
    for z in (z0-.15, z1+.15):
        box(items, [(x0+x1)/2, (low+high)/2, z], [x1-x0, high-low, .3], colours["dark"])
    for d in chamber.get("decks", []) + stage.get("decks", []):
        (a, b), (c, e), y = d.get("x", [x0, x1]), d["z"], d["y"]
        box(items, [(a+b)/2, y-.18, (c+e)/2], [b-a, .36, e-c], colours["floor"])
        if y - .36 - low > .05 and not d.get("slab"):
            box(items, [(a+b)/2, (y-.36+low)/2, (c+e)/2], [b-a, y-.36-low, e-c], colours["dark"])
    for w in chamber.get("walls", []) + stage.get("walls", []):
        box(items, w["p"], w["s"], colours["dark"], **({"ghost": 1} if w.get("ghost") else {}))
    for w in chamber.get("water", []) + stage.get("water", []):
        (a, b), (c, e) = w.get("x", [x0, x1]), w["z"]
        box(items, [(a+b)/2, w["y"]-.05, (c+e)/2], [b-a, .1, e-c], colours["water"], glow=1, ghost=1)
    for g in chamber.get("glow", []) + stage.get("glow", []):
        box(items, g["p"], g["s"], g["c"], glow=1, ghost=1)
    for panel in chamber.get("panels", []) + stage.get("panels", []):
        floor = abs(panel["n"][1]) > .5
        items.append({"p": panel["p"], "s": panel["s"], "c": colours["light"], "relay_surface": panel["id"],
                      "relay_normal": panel["n"], **({"glow": 1} if floor else {})})
    for spec in chamber.get("props", []) + stage.get("props", []):
        glb = portal_model(spec["name"])
        side = ROOT / (glb[6:-4] + ".json")
        solid = spec.get("solid") and side.is_file() and "solid" in json.loads(side.read_text(encoding="utf-8"))
        items.append({"glb": glb, "p": spec["p"], "scale": spec.get("scale", 1), "yaw": spec.get("yaw", 0),
                      "ghost": 1, **({"solid": 1} if solid else {})})
    relay = stage.get("relay", {})
    channels = stage.get("channels", 2)
    relay.update(name=chamber["name"], kill_y=stage.get("kill_y", chamber.get("kill_y", low + 1.5)),
                 projector=channels > 0, projector_channels=channels,
                 hud={"name": False, "status": False, "hint": False, "plan_line": False})
    if "pickup" in stage:
        tier = stage["pickup"]["tier"]
        relay["projector_pickup"] = {**stage["pickup"], "reach": stage["pickup"].get("reach", 1.5),
                                     "model": "field_instrument_blue" if tier == 1 else "field_instrument_amber",
                                     "model_scale": 1.1}
    resolve_models(relay)
    actions = stage["actions"]
    goal = stage["goal"]
    events = list(stage.get("events", []))
    if last and chamber.get("lift", True):
        relay["require_exit_field"] = True
        relay.setdefault("zones", []).append({"mode": "scrub", "exit_field": True,
                                              "p": [goal[0], goal[1]+.75, goal[2]+.47], "s": [2.4, 2.7, 1.15]})
        events.append(["relay", "exit_field_crossed"])
    relay["guide"] = copy.deepcopy(actions)
    level = {"start": stage["start"], "goal": goal, "goal_reach": .55, "items": items, "sky": colours["sky"],
             "ambient": colours["ambient"], "sun": [-42, -28], "relay": relay}
    sheets = band_sheets(chamber["band"])
    if sheets:
        level["box_tex"] = sheets
    route = {"section": stage_id, "goal": goal, "actions": actions, "required_events": events}
    if last and chamber.get("lift", True):
        attach_cabin(level, route)
    room = {"section": stage_id, "title": chamber["name"], "chapter": chamber["name"], "objective": objective,
            "band": chamber["band"], "cell": chamber["cell"], "level": level}
    if "record" in stage:
        room["record"] = stage["record"]
    return room, route


def main_portal():
    import campaign
    campaign.use("portal")
    data = json.loads(campaign.C["stage_data"].read_text(encoding="utf-8"))
    stages = campaign.stage_list()
    objectives = {}
    for line in campaign.C["stage_file"].read_text(encoding="utf-8").splitlines():
        if line.strip() and not line.startswith("#"):
            parts = [part.strip() for part in line.split("|")]
            ids = [stage for stage in stages if stage == parts[0] or stage.startswith(parts[0] + "__")]
            objectives.update({stage: part.split(":", 1)[1].strip() for stage, part in zip(ids, parts[1:])})
    for i, stage_id in enumerate(stages):
        chamber = stage_id.split("__")[0]
        last = i + 1 == len(stages) or not stages[i+1].startswith(chamber + "__")
        room, route = compile_portal(stage_id, objectives[stage_id], data[chamber], last)
        if "__" not in stage_id:
            route["actions"].insert(1, {"capture": "entry-" + stage_id})
        save(campaign.LEVELS / (stage_id + ".json"), room)
        save(campaign.ROUTES / (stage_id + ".json"), route)
    print(f"Authored {len(stages)} portal stages. Stand-ins: {', '.join(sorted(STANDINS_USED)) or 'none'}.")


def main():
    import sys
    if "--campaign" in sys.argv and sys.argv[sys.argv.index("--campaign") + 1] == "portal":
        return main_portal()
    with (STUDY/"mechanics/map-mechanics.csv").open(encoding="utf-8-sig") as src:
        rows=[r for r in csv.DictReader(src) if r["route"]=="Solo"]
    plans=[line.split("|") for line in (HERE/"solo_chambers.txt").read_text(encoding="utf-8").splitlines()
           if line.strip() and not line.startswith("#")]
    if [p[0].strip() for p in plans] != [r["map_id"] for r in rows]:
        raise ValueError("Solo map order differs from the checked study")
    path=[]
    for row, plan in zip(rows,plans):
        used={}
        for i,step in enumerate(plan[1:]):
            kind,hint=step.strip().split(":",1)
            used[kind]=used.get(kind,0)+1
            suffix=kind if used[kind]==1 else kind+str(used[kind])
            stage_id=row["map_id"] if i==0 else row["map_id"]+"__"+suffix
            path.append(stage_id)
            if kind=="bedroom":
                continue  # Authored by the opening scene implementer.
            room,route=compile_stage(row,i,kind,hint,stage_id,i==len(plan)-2)
            dress_entry(stage_id, room["level"], route)
            dress_midgame(stage_id,room["level"],route)
            dress_early(stage_id, room["level"], route)
            dress_late(stage_id, room["level"], route)
            repair_first_device(stage_id,room["level"],route,APPARATUS)
            revise_late_solution(row,kind,stage_id,room["level"],route)
            repair_launch(stage_id, room["level"], route)
            attach_cabin(room["level"],route)
            if not i:
                route["actions"].insert(1,{"capture":"entry-"+stage_id})
            save(ROOMS/(stage_id+".json"),room)
            save(ROUTES/(stage_id+".json"),route)
    save(ROUTES/"solo_index.json",path)
    print(f"Authored {len(path)-1} native chamber stages in {len(rows)} ordered map loads; opening authored separately.")


if __name__=="__main__":
    main()
