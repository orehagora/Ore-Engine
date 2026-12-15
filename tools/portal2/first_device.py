"""Opening campaign layouts. Coordinates belong to gameplay, including every ledge and fall."""
from copy import deepcopy


def crate(name):
    return f"res://assets/props/portal2/{name}/{name}.glb"


def block(p,s,c,**other):
    return {"p":p,"s":s,"c":c,**other}


def deck(x0,x1,z0,z1,y):
    return block([(x0+x1)/2,y-.24,(z0+z1)/2],[x1-x0,.48,z1-z0],"#777b71")


def walk(p):
    return {"walk":p}


def use(p):
    return {"use":True,"aim":p}


def panel(name,x,y,z):
    return block([x,y+1.19,z],[2.78,2.70,.22],"#b9bcb2",relay_surface=name,relay_normal=[0,0,1])


def prop(name,p,scale=1,solid=False):
    return {"glb":crate(name),"p":p,"scale":scale,"ghost":1,**({"solid":1} if solid else {})}


def cross(p):
    x,y,z=p
    return [walk([x,y,z+1.56]),{"walk_through":[x,y+1.19,z+.11],"axis":[0,0,-1]},{"wait":.43}]


def shoot(channel,p):
    x,y,z=p
    return {"shoot":channel,"aim":[x,y+1.19,z+.11]}


def plate(relay,cube,switch,goal):
    relay.update(cube={"p":[cube[0],cube[1]+.34,cube[2]],"model":crate("blue_core_cube"),"model_scale":.74},
                 plate={"p":[switch[0],switch[1]+.035,switch[2]],"model":crate("deck_switch_blue"),"ballast_only":True},
                 door={"p":[goal[0],goal[1]+1.24,goal[2]+.92],"s":[2.47,2.48,.22]},latch_door=True)


def collect(pos):
    x,y,z=pos
    return [walk([x,y,z+1.43]),use([x,y+.34,z])]


def load_plate(pos):
    x,y,z=pos
    return [walk([x,y,z+1.42]),use([x,y+.36,z]),{"wait":.56}]


def gate_wall(items,x,y,z):
    for x0,x1 in ((-7.35,x-1.24),(x+1.24,7.35)):
        items.append(block([(x0+x1)/2,y+2.3,z],[x1-x0,4.60,.26],"#505c5b"))
    items.append(block([x,y+3.49,z],[2.52,2.02,.26],"#576260"))


def prep(level,route,start,goal,geometry,orange,blue,channels=1,tier=0):
    old=level["relay"]
    r={"projector":channels>0,"projector_channels":channels,"name":old["name"],"hint":old["hint"],
       "kill_y":-6,"required_crossings":1}
    if channels<2:
        r["anchors"]=["blue" if channels==0 else None,"orange"]
    if tier:
        r["projector_pickup"]={"p":tier[1],"tier":tier[0],"reach":.92,
                               "model":crate("field_instrument_blue" if tier[0]==1 else "field_instrument_amber"),
                               "model_scale":1.1}
    if old.get("require_exit_field"):
        r["require_exit_field"]=True
        r["zones"]=[{"mode":"scrub","exit_field":True,"p":[goal[0],goal[1]+.75,goal[2]+.46],"s":[2.64,2.7,1.1]}]
    # Retain the source-specific architectural mesh. Collidable decks and panels are replaced together.
    items=[i for i in level["items"] if i.get("ghost") and "chamber_architecture" in i.get("glb","")]
    items.extend(geometry)
    for side in (-1,1):
        items.append(block([side*7.50,3,-2],[.3,17,22],"#41494a"))
    items.extend([block([0,3,-12.83],[15,17,.24],"#464e4d"),block([0,3,8.85],[15,17,.24],"#454c48"),
                  panel("orange",*orange),panel("blue",*blue)])
    level.update(items=items,start=start,goal=goal,relay=r)
    level.pop("triggers",None)
    route.update(goal=goal,required_events=[])
    return r


def finish(level,route,actions,ordered):
    level["relay"]["guide"]=deepcopy(actions)
    route["actions"]=actions
    route["ordered_events"]=ordered
    route["required_events"]=[["relay","exit_field_crossed"]] if level["relay"].get("require_exit_field") else []


def fixed_cell(level,route):
    blue=[-3.4,0,4.0];orange=[3.1,.14,-6.75];goal=[3.5,.14,-11.52]
    near=deck(-6.8,6.8,2.9,8.65,0)
    far=deck(-6.8,6.8,-12.55,-4.0,.14)
    prep(level,route,[-3.4,0,7.35],goal,[near,far],orange,blue,0)
    # Keep forward movement pointed into the receiving deck after the crossing.
    for item in level["items"]:
        if item.get("relay_surface") == "orange":
            item["relay_normal"] = [0,0,-1]
    # The next passage is on this deck. Frame its trigger at eye height.
    x,y,z = goal
    for side in (-1,1):
        level["items"].append(block([x+side*.86,y+1.10,z],[.14,2.2,.26],"#526267",ghost=1))
        level["items"].append(block([x+side*.85,y+1.12,z+.15],[.045,1.83,.03],"#93e7cb",ghost=1,glow=1))
    level["items"].append(block([x,y+2.24,z],[1.86,.17,.26],"#758582",ghost=1))
    level["items"].append(block([x,y+.012,z],[1.55,.024,.78],"#8cc9b6",ghost=1))
    for x in (-5.05,-1.72):
        for z in (3.25,5.1,7.15):
            level["items"].append(block([x,1.34,z],[.064,2.70,.065],"#6b8686",ghost=1))
        level["items"].append(block([x,2.65,5.20],[.065,.09,4.2],"#92a6a0",ghost=1))
    finish(level,route,[{"wait":.24},*cross(blue),walk(goal)],
           [["relay","crossing"]])


def pickup(level,route):
    start=[-.7,3.15,7.9];lower=[-.7,-1.3,4.45];blue=[-1.7,-1.3,1.35]
    orange=[-.85,3.65,-6.9];goal=[1.55,3.65,-11.52]
    geo=[deck(-6.9,6.9,6.52,8.72,3.15),deck(-6.9,6.9,.25,6.52,-1.3),
         deck(-6.9,6.9,-12.55,-5.63,3.65)]
    prep(level,route,start,goal,geo,orange,blue,tier=(1,[lower[0],lower[1]+.42,lower[2]]))
    level["items"].extend([{"glb":"res://assets/props/portal2/chamber_architecture/sp_a1_intro3.glb","p":[0,0,0],"ghost":1},
          prop("open_instrument_housing",[.80,-1.3,4.38],1.15,solid=True),
          prop("planter",[-3.55,3.15,6.80],1.58,solid=True),prop("planter",[3.80,3.15,6.82],1.48,solid=True)])
    for j in range(7):
        x=-6.24+j*1.64
        level["items"].append(block([x,5.05+(j%2)*.31,3.0],[1.4,.22,.84],"#626a61",ghost=1))
    level["relay"].update(yaw=0,pitch=-7)
    # Walking away from the broken lip leaves enough air time to land before collecting the gun.
    actions=[{"wait":.23},walk([-.7,-1.3,2.25]),walk(lower),{"wait":.2},shoot(0,blue),*cross(blue),
             walk([1.0,3.65,-5.95]),walk([1.0,3.65,-9.24]),walk(goal)]
    finish(level,route,actions,[["relay","projector_acquired"],["portal_blue","blue"],["relay","crossing"]])


def across(level,route,stage):
    # Enter an already established orange portal and emerge at a newly selected
    # blue shelf, the converse of shooting an entrance after falling to acquire the device.
    core=stage=="sp_a1_intro7"
    upper=3.35 if core else 2.65
    near_x=-3.25 if core else 4.0
    far_x=3.62 if core else -3.84
    orange=[near_x,0,3.15];blue=[far_x,upper,-7.4];goal=[far_x,upper,-11.55]
    r=prep(level,route,[.8,0,7.42],goal,
           [deck(-7.05,7.05,2.35,8.65,0),deck(-7.05,7.05,-12.60,-4.1,upper)],orange,blue)
    r["yaw"]=10 if far_x<0 else -14
    if core:
        level["items"].append(prop("blue_orb",[far_x+.95,upper+.1,-8.1],.86))
    actions=[{"wait":.25},walk([far_x,0,4.70]),shoot(0,blue),*cross(orange),
             walk([far_x+1.7,upper,-5.80]),walk([far_x+1.7,upper,-8.94]),walk(goal)]
    finish(level,route,actions,[["portal_blue","blue"],["relay","crossing"]])


def cube_stop(level,route):
    start=[-2.45,0,5.15];goal=[-2.35,0,-10.05]
    switch=[-1.10,0,-5.35]
    items=[deck(-7.1,7.1,.70,8.0,0),deck(-7.1,-4.45,-8.6,.7,0),
           deck(-7.1,3.48,-11.85,-2.72,0),deck(-7.1,7.1,-8.5,.70,-5.5),
           deck(3.48,7.1,-11.85,-2.72,-5.5)]
    items.extend([block([0,-4.71,-.9],[13.9,.18,3.6],"#6a7662",ghost=1),
                  block([5.12,-4.71,-6.38],[3.25,.18,7.1],"#64715d",ghost=1)])
    for x in (-7.25,7.25):
        items.append(block([x,2.1,-1.9],[.3,14,22],"#676b62"))
    items.extend([block([0,2.35,-12.01],[14.5,9.7,.25],"#535c59"),
                  prop("switch_post_blue",[-2.95,0,2.32],solid=True),prop("switch_post_hazard",[-1.45,0,2.32],solid=True),
                  prop("open_instrument_housing",[-5.20,1.26,-4.49],.9)])
    relay={"name":level["relay"]["name"],"hint":"Release the cube. Raise the stop while it flies, then load the plate.",
           "projector":True,"projector_channels":1,"kill_y":-5.0,"required_flags":["stop_caught_cube"],
           "control":{"p":[-2.95,1.13,2.32],"launch_cube":{"p":[-5.2,1.8,-4.49],"velocity":[7.7,8.3,0]}},
           "timed_stop":{"control":[-1.45,1.13,2.32],"seconds":.88,
                         "panel":{"p":[3.05,1.40,-4.49],"s":[.19,2.8,2.05]}},
           "require_exit_field":True,"zones":[{"mode":"scrub","exit_field":True,
                    "p":[goal[0],.84,goal[2]+.48],"s":[2.65,2.5,1.0]}]}
    plate(relay,[-5.2,1.46,-4.49],switch,goal)
    gate_wall(items,goal[0],0,goal[2]+.92)
    actions=[{"wait":.24},walk([-2.16,0,3.52]),use([-2.95,1.13,2.32]),{"wait":.36},
             use([-1.45,1.13,2.32]),{"wait":1.10},{"flag":"stop_caught_cube"},
             walk([-5.52,0,2.15]),walk([-5.52,0,-3.3]),walk([2.58,0,-3.08]),
             use([2.62,.33,-4.49]),walk([-.95,0,-4.01]),use([-1.10,.36,-5.35]),{"wait":.57},
             walk([-2.35,0,-7.8]),walk(goal)]
    level.update(start=start,goal=goal,items=items,relay=relay)
    route["goal"]=goal
    finish(level,route,actions,[["relay","cube_launched"],["relay","stop_raised"],
           ["relay","stop_caught_cube"],["relay","ballast"]])


def pit_cube(level,route):
    high=1.70; pit_y=-1.26
    start=[.79,high,1.45];goal=[-4.90,high,7.92];orange=[2.0,high,3.16]
    under=[-.9,pit_y,-2.12];switch=[-3.18,high,4.10]
    geometry=[deck(-7.08,7.08,1.1,8.68,high),deck(-7.08,7.08,-12.55,1.1,pit_y)]
    r=prep(level,route,start,goal,geometry,orange,[0,0,-5])
    level["items"]=[item for item in level["items"] if item.get("relay_surface")!="blue" and not item.get("ghost")]
    level["items"].append({"glb":"res://assets/props/portal2/chamber_architecture/smooth_jazz_court.glb",
                           "p":[0,0,0],"ghost":1})
    r.update(yaw=147,pitch=-12,exit_direction=1)
    level["items"].append(block([under[0],pit_y+.085,under[2]],[3.22,.17,3.14],
                         "#b6b9aa",relay_surface="blue",relay_normal=[0,1,0]))
    plate(r,[under[0],pit_y+.17,under[2]],switch,goal)
    level["items"].append(block([2.0,high+.21,4.56],[1.53,.42,.15],"#5f6e6c"))
    shelf=[4.30,2.37,-6.5];extra=[5.46,2.37,-4.43];upper_switch=[-.34,high+.035,3.81]
    level["items"].extend([deck(2.33,6.63,-7.4,-3.20,2.37),panel("shelf",*shelf)])
    r.update(required_crossings=2,latch_door=False,door_flags=["loaded_shelf_cube"],
             optics={"objects":[{"id":"shelf_cube","role":"cargo","p":[extra[0],extra[1]+.32,extra[2]],
                    "model":crate("blue_core_cube"),"model_scale":.77,
                    "sockets":[[upper_switch[0],high+.355,upper_switch[2]]],
                    "weight_plate":{"p":upper_switch,"model":crate("deck_switch_blue"),"model_scale":1.0}}]})
    r["door"]["p"][2]=6.96
    gate_wall(level["items"],goal[0],high,6.96)
    # The centered socket drops the loose cube, even when the shot strikes the
    # exposed ceramic alongside it. It emerges over the receiving deck.
    actions=[{"wait":.28},walk([-.6,high,1.48]),
             {"shoot":0,"aim":[under[0]+.92,pit_y+.17,under[2]]},{"wait":.88},
             walk([-.15,high,5.55]),walk([2.0,high,5.55]),use([2.0,high+.34,4.16]),*load_plate(switch),
             walk([-.45,high,1.63]),shoot(0,shelf),walk([3.75,high,2.0]),walk([3.75,high,3.93]),
             walk([2.0,high,3.93]),{"walk_through":[2.0,high+1.19,3.27],"axis":[0,0,-1]},{"wait":.43},
             walk([4.12,2.37,-4.64]),use([extra[0],extra[1]+.32,extra[2]]),
             *cross(shelf),walk([3.4,high,3.83]),walk([3.40,high,5.65]),
             walk([upper_switch[0],high,5.13]),use([upper_switch[0],high+.355,upper_switch[2]]),
             {"wait":.65},{"flag":"loaded_shelf_cube"},walk([goal[0],high,6.08]),walk(goal)]
    if r.get("zones"):
        r["zones"][0]["p"][2]=7.47
    finish(level,route,actions,[["portal_blue","blue"],["relay","ballast_crossing"],["relay","ballast"],
       ["relay","plate_loaded"],["portal_blue","shelf"],["relay","crossing"],["prop_picked","shelf_cube"],
       ["relay","crossing"],["weight_plate_on","shelf_cube"]])


def rim_cube(level,route):
    high=2.70; shelf=.90
    start=[1.82,high,3.32];goal=[-4.65,high+.56,8.04]
    orange=[-4.90,high,2.82];blue=[3.88,shelf,-5.85]
    switch=[.24,high,1.98];cube=[3.62,shelf,-3.67]
    geometry=[deck(-7.05,7.05,1.28,7.0,high),deck(-7.05,7.05,-12.55,1.28,-1.0),
              deck(1.66,5.90,-7.12,-2.58,shelf),deck(-6.05,-3.25,7.70,8.66,high+.56)]
    for j in range(8):
        geometry.append(deck(-6.05,-3.25,6.06+j*.22,6.28+j*.22,high+.07*(j+1)))
    r=prep(level,route,start,goal,geometry,orange,blue)
    r.update(yaw=8,pitch=-31,required_crossings=2,exit_direction=1)
    plate(r,cube,switch,goal)
    r["door"]["p"]=[goal[0],high+1.24,6.04]
    level["items"].append({"glb":"res://assets/props/portal2/chamber_architecture/sp_a1_intro5.glb",
                           "p":[0,0,0],"ghost":1})
    gate_wall(level["items"],goal[0],high,6.04)
    # The opening ledge sees the cube but cannot reach it. Shoot the remote
    # shelf, enter orange, pick up the cube and come back through your blue portal.
    actions=[{"wait":.25},walk([3.64,high,1.66]),shoot(0,blue),*cross(orange),
             walk([3.70,shelf,-4.82]),use([cube[0],shelf+.34,cube[2]]),
             *cross(blue),*load_plate(switch),walk([-4.65,high,5.54]),walk(goal)]
    finish(level,route,actions,[["portal_blue","blue"],["relay","crossing"],["relay","ballast"],["relay","crossing"]])


def cube_fling(level,route,apparatus):
    profile=apparatus["fling"]
    start=[-2.2,3.25,8.0];goal=[1.70,.70,-11.15]
    items=[deck(*d["x"],*d["z"],d["y"]) for d in profile["decks"] if d["y"]!=3.25 or d["z"][0]>4]
    for surface in profile["surfaces"]:
        items.append({"c":"#c7c9ba",**surface})
    for s in (-1,1):
        items.append(block([s*7.16,1.8,-1.4],[.25,14,22.6],"#47504e"))
    r={"name":level["relay"]["name"],"hint":"Carry the recovered cube through the floor portal onto the high ledge.",
       "kill_y":-4.55,"required_flings":1,"required_crossings":1,"projector":True,
       "projector_channels":1,"anchors":[None,"tower"],"require_exit_field":True,
       "zones":[{"mode":"scrub","exit_field":True,"p":[1.7,1.5,-10.66],"s":[2.65,2.55,1.0]}]}
    cube=[-3.85,3.25,6.08];switch=[-.65,.7,-8.71]
    plate(r,cube,switch,goal)
    gate_wall(items,goal[0],.70,goal[2]+.92)
    actions=[{"wait":.25},*collect(cube),walk([-2.2,3.25,5.0]),
             {"shoot":0,"aim":[-2.2,0,1.93]},{"drive":[0,0,-1],"seconds":.29},{"wait":1.42},
             {"crossings":1},{"flings":1},*load_plate(switch),walk([1.70,.7,-9.30]),walk(goal)]
    level.update(start=start,goal=goal,items=items,relay=r)
    route["goal"]=goal
    finish(level,route,actions,[["relay","ballast"],["portal_blue","drop"],["relay","crossing"],["relay","fling"]])


def dual(level,route,stage):
    first=stage=="sp_a2_intro"
    h=3.15 if first else 4.25
    blue=[3.42 if first else -3.96,0,2.60]
    orange=[-3.29 if first else 3.15,h,-7.62]
    goal=[orange[0],h,-11.60]
    geometry=[deck(-7.0,7.0,1.29,8.72,0),deck(-7,7,-12.53,-4.85,h)]
    start=[-.40,0,7.9] if first else [-2.1,0,7.76]
    r=prep(level,route,start,goal,geometry,orange,blue,2,(2,[1.20,.42,5.85]) if first else None)
    acts=[{"wait":.27}]
    if first:
        acts.extend([walk([1.20,0,5.85]),{"wait":.25}])
    else:
        for x in (-4.3,3.3):
            level["items"].append(block([x,3.05,-4.85],[3.9,6.15,.22],"#586164",ghost=1))
        for j in range(5):
            level["items"].append(block([-1.18+.46*j,1.0+(j%3)*.42,-4.85],[.16,.48,.10],"#98b1ae",ghost=1))
    # First upgrade fires orange remotely, then walks into blue. The next room
    # uses blue remotely through the broken window and enters a nearby orange.
    if not first:
        for item in level["items"]:
            if item.get("relay_surface")=="orange": item["relay_surface"]="blue"
            elif item.get("relay_surface")=="blue": item["relay_surface"]="orange"
    remote,local=(1,0) if first else (0,1)
    acts.extend([walk([orange[0],0,4.65]),shoot(remote,orange),walk([blue[0],0,5.28]),
                 shoot(local,blue),*cross(blue),walk([orange[0]+1.72,h,-5.92]),
                 walk([orange[0]+1.72,h,-9.28]),walk(goal)])
    ordered=([["relay","projector_upgraded"]] if first else [])+[
        ["portal_orange","orange"] if first else ["portal_blue","blue"],
        ["portal_blue","blue"] if first else ["portal_orange","orange"],["relay","crossing"]]
    finish(level,route,acts,ordered)


def repair(stage,level,route,apparatus):
    if stage=="sp_a1_intro1__fixed":
        fixed_cell(level,route)
    elif stage=="sp_a1_intro3":
        pickup(level,route)
    elif stage in ("sp_a1_intro3__portal","sp_a1_intro7"):
        across(level,route,stage)
    elif stage=="sp_a1_intro4":
        pit_cube(level,route)
    elif stage=="sp_a1_intro5":
        rim_cube(level,route)
    elif stage in ("sp_a2_intro","sp_a2_intro__dual"):
        dual(level,route,stage)
    elif stage=="sp_a1_intro6":
        # A catwalk extending almost to the far shelf allowed a running jump.
        # The stationary orange anchor needs no visit to the tower.
        level["items"]=[i for i in level["items"] if not (i.get("s") and abs(i["s"][0]-1.57)<.002 and
                       abs(i["s"][2]-8.32)<.002)]
        for seq in (route["actions"],level["relay"]["guide"]):
            seq[:]=[a for a in seq if not ("walk" in a and a["walk"][0]==4.0)]
        route["ordered_events"]=[["portal_blue","drop"],["relay","crossing"],["relay","fling"]]
    elif stage=="sp_a1_intro6__ballast":
        cube_fling(level,route,apparatus)
    elif stage=="sp_a1_intro5__catapult":
        cube_stop(level,route)
