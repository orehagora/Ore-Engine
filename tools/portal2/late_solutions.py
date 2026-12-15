"""Physical solutions for the gel, hybrid transport and facility escape tests."""
import copy
from math import cos,sin,tau

from visual_fields import ChamberMesh

MAPS={"sp_a3_bomb_flings","sp_a3_transition01","sp_a4_tb_trust_drop",
      "sp_a4_tb_wall_button","sp_a4_stop_the_box","sp_a4_laser_platform","sp_a4_finale2"}

def walk(p): return {"walk":list(p)}
def shot(n,p): return {"shoot":n,"aim":list(p)}
def use(p): return {"use":True,"aim":list(p)}
def pause(t): return {"wait":t}
def flag(s): return {"flag":s}

def actions(level,route,seq):
    level["relay"]["guide"]=copy.deepcopy(seq)
    route["actions"]=list(seq)

def gate(level,*flags):
    r=level["relay"]
    r["required_flags"]=list(dict.fromkeys(r.get("required_flags",[])+list(flags)))

def event_flag(level,kind,name,mark):
    level.setdefault("triggers",[]).append({"id":"observe-"+mark,"when":{"event":kind,"what":name},
                                            "do":[{"set":mark}],"bot":False})

def required(route,*events):
    route["ordered_events"]=[list(e) for e in events]
    for e in route["ordered_events"]:
        if e not in route.setdefault("required_events",[]): route["required_events"].append(e)

def panel(level,name,p,s,n):
    level["items"].append({"p":p,"s":s,"c":"#b2b7b1","relay_surface":name,"relay_normal":n})

def part(level,name,p,scale=1,yaw=0,**other):
    from build_solo import model
    level["items"].append({"glb":model(name),"p":p,"scale":scale,"yaw":yaw,"ghost":1,**other})

def box(level,p,s,c,solid=False,**extra):
    level["items"].append({"p":p,"s":s,"c":c,"ghost":int(not solid),**extra})

def visible_after(level,when,id,actions):
    level.setdefault("triggers",[]).append({"id":id,"when":{"flag":when},"do":actions,"bot":False})

def paint_approach(level,route,sentries=False):
    r=level["relay"]
    r.update(projector=True,projector_channels=2)
    source=[3.9,.094,5.65]
    panel(level,"under-dispenser",[3.9,-.025,5.65],[2.45,.24,2.6],[0,1,0])
    part(level,"open_instrument_housing",[3.9,4.65,5.65],.85)
    # A free-falling droplet exits the side wall at its acquired downward speed.
    zones=[("lower-landing",3.05),("sentry-bank" if sentries else "launch-landing",.17)]
    targets=[]
    seq=[pause(.25),walk([2.12,0,6.38]),shot(0,source),walk([1.1,0,3.5])]
    if not sentries:
        level["start"]=[4.69,1.92,7.33]
        r.update(yaw=11,pitch=-18)
        box(level,[4.78,1.74,7.36],[1.15,.36,1.09],"#6c7472",solid=True)
        for j in range(16):
            box(level,[.40+j*.242,(j+1)*.12-.20,7.35],[.245,.4,1.12],
                "#7a807d" if j%2 else "#696e6d",solid=True)
        seq[1:1]=[walk([.35,0,7.35])]
        # The upper bay overlooks a tiled floor and an isolated landing plinth.
        for i in range(4):
            for j in range(5):
                box(level,[-3.1+i*1.45,.009,1.55+j*1.05],[1.42,.016,1.02],
                    ("#b5b3a3","#9c9f97","#a6a69e")[(i+j)%3])
    checks=[("portal_blue","under-dispenser")]
    for i,(name,z) in enumerate(zones):
        panel(level,name+"-out",[-3.54,1.43,z],[.22,2.85,2.35],[1,0,0])
        targets.append({"id":name,"p":[1.7,.06,z],"s":[3.0,.65,1.54],
                        "mark":[1.65,.032,z],"mark_size":[1.86,.026,1.12],
                        "required_flags":[zones[0][0]] if i else []})
        seq.extend([shot(1,[-3.42,1.43,z]),pause(1.70),flag(name)])
        checks.extend([("portal_orange",name+"-out"),("gel",name)])
    r["gel_dropper"]={"p":[3.9,4.65,5.65],"velocity":[0,-.35,0],"targets":targets}
    box(level,[1.65,-.17,.23],[2.9,.34,1.16],"#a8aa9b",solid=True)
    for zone in r.get("zones",[]):
        if zone.get("mode")=="bounce": zone["require_flag"]=zones[-1][0]
    if sentries:
        for j in range(3):
            ident="target-sentry-"+str(j)
            part(level,"chalk_tripod",[.88+.72*j,.06,.23-j*.16],.78,155,id=ident)
            visible_after(level,zones[-1][0],"knock-"+ident,[{"move":ident,"by":[1.1,-1.55,-1.4],"over":.54}])
    seq.extend(r["guide"][1:])
    actions(level,route,seq)
    gate(level,*[name for name,_ in zones],"relay_bounce")
    required(route,*checks,("relay","bounce"))


def revise_late_solution(row,kind,stage,level,route):
    map_id=row["map_id"]
    if map_id not in MAPS: return
    if map_id=="sp_a3_bomb_flings" and kind=="bounce":
        paint_approach(level,route)
        from late_solution_views import dress_bomb_pit
        dress_bomb_pit(level)
    elif map_id=="sp_a3_transition01":
        potato(level,route,kind)
    elif map_id=="sp_a4_tb_trust_drop":
        ceiling(level,route,row,stage,kind)
    elif map_id=="sp_a4_tb_wall_button":
        wall_button(level,route,row,stage,kind)
    elif map_id=="sp_a4_stop_the_box":
        stopping_wall(level,route,row,stage,kind)
    elif map_id=="sp_a4_laser_platform":
        laser_platform(level,route,kind)
    elif map_id=="sp_a4_finale2":
        escape_factory(level,route,kind)

def potato(level,route,kind):
    r=level["relay"]
    if kind=="fling":
        r.update(yaw=14,pitch=10)
        brown=ChamberMesh(luminous={"#e9d4a3"})
        for i in range(21):
            x=-4.25+.76*(i%6);z=2.4-.90*(i//6)
            brown.box([x,.02+.11*(i%3),z],[.71+.09*(i%4),.16,.48],
                      ("#686a64","#8b8879","#72746c")[i%3],(.12*(i%3),i*.39,-.12))
        brown.box([-4.48,4.82,-1.91],[2.55,.90,.16],"#525754")
        brown.box([-4.48,4.82,-1.80],[1.66,.54,.07],"#e9d4a3")
        for j in range(4):
            brown.box([-5.16+.48*j,4.82,-1.75],[.045,.57,.025],"#5b5a50")
        level["items"].append(brown.export("potato_rubble_window"))
        required(route,("relay","crossing"),("relay","fling"))
    elif kind=="valves":
        r.pop("control",None)
        r.pop("require_control",None)
        level["triggers"]=[]
        r.pop("exit_flag",None)
        points=[[-3.4,1.15,2.4],[3.4,1.15,-2.2]]
        ids=["pump-intake","pump-transfer"]
        r["chamber_switches"]=[{"p":p,"id":name,"required_flags":ids[:i]} for i,(p,name) in enumerate(zip(points,ids))]
        seq=[pause(.25)]
        for (x,y,z),name in zip(points,ids):
            seq.extend([walk([x,0,z+1.42]),use([x,y,z]),flag(name)])
            box(level,[x,1.56,z-.32],[1.03,.65,.13],"#4c544d")
            box(level,[x,1.52,z-.19],[.54,.10,.15],"#ac583d",id=name+"-handle")
            visible_after(level,name,"throw-"+name,[{"move":name+"-handle","by":[0,-.25,.13],"over":.18}])
        gate(level,*ids)
        r["door_flags"]=ids
        r["required_flags"]=ids[:]
        seq.extend([pause(.6),walk([-1.7,0,-3]),walk([-1.7,0,-6.82]),walk(level["goal"])])
        actions(level,route,seq)
        route["required_events"]=[]
        required(route,*[("interact",s) for s in ids])
    elif kind=="potato":
        p=[-2.38,.95,2.80]
        mesh=ChamberMesh(luminous={"#e8bd68"})
        for i in range(18):
            a=i*tau/18
            mesh.rod([.35*cos(a),.00,.33*sin(a)],[.37*cos(a+.94),.09,.38*sin(a+.94)],.031,"#755b40",5)
        import trimesh
        body=trimesh.creation.icosphere(subdivisions=2)
        body.apply_scale([.23,.18,.19])
        body.apply_translation([0,.19,0])
        mesh.pieces["#9d8259"].append(body)
        mesh.rod([-.18,.28,0],[-.28,.41,.11],.022,"#697368",5)
        mesh.rod([.1,.28,0],[.2,.40,-.08],.019,"#ac724a",5)
        mesh.rod([0,.19,.15],[0,.19,.24],.089,"#454843",12)
        mesh.rod([0,.19,.24],[0,.19,.25],.045,"#e8bd68",10)
        obj=mesh.export("nest_potato_battery");obj.update(p=p,id="nest-battery")
        level["items"].append(obj)
        box(level,[p[0],.42,p[2]],[1.65,.84,.80],"#646258",solid=True)
        box(level,[p[0],1.66,p[2]-.64],[2.3,2.3,.18],"#464943")
        for x in (-3.7,-1.02): box(level,[x,1.48,2.65],[.10,2.98,1.7],"#606766")
        r["chamber_switches"]=[{"p":[p[0],p[1]+.19,p[2]+.12],"id":"potato-recovered"}]
        for k in ("cube","plate","door","latch_door"): r.pop(k,None)
        gate(level,"potato-recovered")
        visible_after(level,"potato-recovered","leave-nest",[{"hide":"nest-battery"}])
        seq=[pause(.25),walk([p[0],0,p[2]+1.5]),use([p[0],p[1]+.19,p[2]+.12]),flag("potato-recovered"),
             walk([.6,0,3.75]),walk([3.75,0,-6.45]),walk([3.75,.65,-9.25]),walk(level["goal"])]
        actions(level,route,seq);route["required_events"]=[]
        required(route,("interact","potato-recovered"))

def ceiling(level,route,row,stage,kind):
    from build_solo import tall_apparatus
    doc,new_route=tall_apparatus(row,"rise_funnel",row["player_action"],stage)
    level.clear();level.update(doc["level"]);route.clear();route.update(new_route)
    r=level["relay"]
    r["emitter"]={"p":[-4.62,1.30,-5.4],"dir":[1,0,0],"mode":"flow","track_ride":True,"helical":True}
    panel(level,"funnel-inlet",[4.64,1.30,-5.4],[.20,2.65,2.55],[-1,0,0])
    panel(level,"lift-well",[1,-.09,.55],[2.65,.23,2.65],[0,1,0])
    panel(level,"transfer-face",[-4.76,4.0,-1.75],[.19,2.87,2.65],[1,0,0])
    r["initial_gates"]=["funnel-inlet","lift-well"]
    r["field_targets"]=[{"id":"upper-transfer-fed","p":[-.90,4,-1.75]}]
    gate(level,"upper-transfer-fed")
    r["appearance"]["palette"]["flow"]="#538ee3"
    part(level,"blue_field_emitter",[-4.78,1.13,-5.4],.72,90)
    level["items"][:]=[i for i in level["items"] if "funnel_emitter_well" not in i.get("glb","")
                       and not (i.get("ghost") and i["p"][2] in (-3.6,-3.527))]
    for i in level["items"]:
        if i.get("s") and "relay_surface" not in i and i["s"][1]>.45: i["c"]="#41474d"
    level["start"]=[-2.75,0,5.8]
    r.update(pitch=7,yaw=-13)
    for dx in (-.29,.29):
        box(level,[1+dx,5.70,.55],[.16,.16,.70],"#d98f68",glow=1)
    for j in range(13):
        box(level,[1.62,5.62-j*.36,.55],[.10,.12,.10],"#e4c87c",glow=1)
    box(level,[1,6.15,.55],[1.55,.27,1.55],"#676d71",solid=True)
    box(level,[1,5.97,.55],[1.04,.09,1.04],"#b14537")
    initial=[pause(.30),shot(0,[4.53,1.29,-5.4]),shot(1,[-4.655,4.0,-1.75]),pause(.18),
             flag("upper-transfer-fed"),shot(1,[1,.028,.55]),pause(.2)]
    if kind=="funnel":
        seq=initial+r["guide"][1:]
        gate(level,"funnel_ridden")
        required(route,("portal_blue","funnel-inlet"),("portal_orange","transfer-face"),("field_target","upper-transfer-fed"),
                 ("portal_orange","lift-well"),("relay","funnel_ridden"),("relay","ballast"))
    else:
        r.pop("plate",None);r.pop("door",None);r.pop("required_flags",None)
        # The loaded feeder sits beside the active column until the near control ejects it.
        r["cube"]["p"]=[2.88,3.41,-2.35]
        r["control"]={"p":[-2.15,1.13,4.44],"launch_cube":{"p":[1,.53,.55],"velocity":[0,0,0]}}
        r["emitter"]["reversed"]=True
        r["ballast_delivery"]={"p":[1,5.60,.55],"s":[1.34,.78,1.34]}
        event_flag(level,"relay","ballast_delivered","ceiling-held")
        gate(level,"ceiling-held","funnel_ridden","upper-transfer-fed")
        part(level,"switch_post_hazard",[-2.15,0,4.44],.91,solid=1)
        seq=initial+[walk([-2.15,0,5.53]),use([-2.15,1.13,4.44]),pause(1.6),flag("ceiling-held")]
        seq+=r["guide"][1:6]+[walk([2.69,3,-2.21]),walk([2.69,3,-5.65]),walk([-2.52,3,-6.60]),walk(level["goal"])]
        route["required_events"]=[]
        required(route,("portal_blue","funnel-inlet"),("portal_orange","transfer-face"),("field_target","upper-transfer-fed"),
                 ("portal_orange","lift-well"),("relay","cube_launched"),("relay","ballast_delivered"),("relay","funnel_ridden"))
    actions(level,route,seq)

def wall_button(level,route,row,stage,kind):
    r=level["relay"]
    if kind=="reverse":
        from build_solo import compile_stage,model
        doc,base=compile_stage(row,0,"funnel",row["player_action"],stage,False)
        level.clear();level.update(doc["level"]);route.clear();route.update(base)
        r=level["relay"]
        r["cube"]={"p":[-4.7,2.5,5.65],"model":model("open_crate"),"model_scale":.72}
        r["control"]={"p":[1.4,1.15,5.85],"launch_cube":{"p":[-4.7,.88,5.65],"velocity":[0,0,0]}}
        r["emitter"].update(helical=True,reversed=True,track_ride=True)
        r["ballast_delivery"]={"p":[-1.65,.98,-6.6],"s":[1.4,1.65,1.2]}
        part(level,"switch_post_blue",[1.4,0,5.85])  # ghost: solid, it breaks the timed funnel ride (route resets)
        part(level,"open_instrument_housing",[-4.7,2.78,5.65],1.26)
        level["start"]=[3.75,0,8.29]
        r.update(yaw=6,pitch=3)
        box(level,[-1.65,1.05,-7.39],[2.16,2.40,.19],"#5b6668")
        box(level,[-1.65,1.05,-7.23],[1.14,1.14,.13],"#b85a48",id="far-wall-button")
        visible_after(level,"hybrid-crossed-room","compress-wall-button",
                      [{"move":"far-wall-button","by":[0,0,-.10],"over":.18}])
        for j in range(5):
            box(level,[2.45+j*.82,2.4,-7.9],[.77,2.03,.075],"#739399")
        seq=[pause(.25),walk([1.2,0,8.25]),shot(0,[6.29,1.22,5.65]),walk([1.5,0,.80]),
             shot(1,[-1.65,1.22,2.01]),walk([1.4,0,7.22]),use([1.4,1.15,5.85]),pause(4.2),
             walk([-.48,0,.66]),{"drive":[-1,0,0],"seconds":.34},pause(2.35),*r["guide"][7:]]
        # The input surfaces and a turned conveyor path carry the dispensed load across the void.
        actions(level,route,seq)
        event_flag(level,"relay","ballast_delivered","hybrid-crossed-room")
        gate(level,"hybrid-crossed-room","funnel_ridden")
        panels=[i["relay_surface"] for i in level["items"] if i.get("relay_surface")]
        required(route,("portal_blue",panels[0]),("portal_orange",panels[1]),
                 ("relay","cube_launched"),("relay","ballast_delivered"))
    else:
        r["launch"]["id"]="together"
        r["launch"].update(target=[-1,1,-6.55],flight_time=.85,landmark="upper-wall-button-deck")
        r["emitter"]={"p":[-4.75,1.43,-5.92],"dir":[1,0,0],"mode":"flow","helical":True}
        r["flow_load"]={"p":[-1,1.035,-5.92]}
        r["ballast_delivery"]={"p":[3.45,1.35,-5.92],"s":[1.1,1.44,1.1]}
        r.pop("plate",None)
        r["cube"]["model"]=__import__("build_solo").model("open_crate")
        part(level,"blue_field_emitter",[-4.87,1.20,-5.92],.79,90)
        box(level,[4.1,1.5,-5.92],[.3,2.42,2.38],"#6b7576",solid=True)
        box(level,[3.92,1.45,-5.92],[.08,1.07,1.07],"#a94839")
        box(level,[1.86,.82,-7.68],[4.48,.36,6.13],"#5f676b",solid=True)
        event_flag(level,"relay","ballast_delivered","wall-button-pressed")
        gate(level,"launch_with_cube","wall-button-pressed","landed_upper-wall-button-deck")
        seq=r["guide"][:9]+[pause(1.3),flag("wall-button-pressed"),
            {"drive":[0,0,-1],"seconds":.48},walk([.5,1,-8.85]),walk(level["goal"])]
        actions(level,route,seq)
        required(route,("relay","ballast"),("relay","launch_with_cube"),("relay","ballast_delivered"))

def stopping_wall(level,route,row,stage,kind):
    r=level["relay"]
    if kind=="bridge":
        from build_solo import tall_apparatus,model
        doc,base=tall_apparatus(row,"wall_catch",row["player_action"],stage)
        level.clear();level.update(doc["level"]);route.clear();route.update(base)
        r=level["relay"]
        r["cube"]["model"]=model("open_crate")
        level["start"]=[-5.12,0,5.65];r["yaw"]=-12;r["pitch"]=4
        r["cube"]["p"]=[-4.4,3.66,-6.55]
        part(level,"open_instrument_housing",[-4.4,4.50,-6.55],1.52)
        box(level,[-4.4,3.19,-6.55],[2.38,.18,1.94],"#697171",solid=True)
        for z in (-7.51,-5.59):
            box(level,[-4.4,3.50,z],[2.38,.08,.08],"#58a4d5",glow=1)
        for k in range(9):
            box(level,[-3.12,1.24+k*.36,-6.37],[.07,.13,.10],"#7bbeb9",glow=1)
        for sx in (-.8,.8):
            box(level,[-4.4+sx,3.45,-6.55],[.11,1.92,.12],"#4b5253")
        # Preserve the intake, live cube impact and receiver, then release the first room.
        required(route,("relay","bridge"),("relay","cube_launched"),("relay","cube_intercepted"),
                 ("relay","ballast"),("relay","plate_loaded"))
    elif kind=="catapult":
        r["projector"]=True;r["projector_channels"]=2
        r["launch"]["id"]="into-light-wall"
        r["launch"].update(target=[-1,2,-4.61],flight_time=.61,landmark="redirected-light-wall",contact="wall")
        r["projector_through_bridge"]=True
        r["emitter"]={"p":[-4.75,2,4.6],"dir":[1,0,0],"mode":"bridge","upright":True,"height":3.85}
        panel(level,"beam-catcher",[4.85,2,4.6],[.22,3.9,2.95],[-1,0,0])
        panel(level,"halt-launch",[-4.85,2,-4.95],[.22,3.9,2.95],[1,0,0])
        # The redirected wall halts the airborne player above the catwalk.
        r["player_bridge_stop"]={"required_flags":["launch_into-light-wall"]}
        gate(level,"player_bridge_intercepted","landed_redirected-light-wall")
        r.pop("plate",None);r.pop("cube",None);r.pop("door",None)
        seq=[pause(.25),shot(0,[4.73,2,5.08]),walk([-5.39,0,6.21]),walk([-5.39,0,3.20]),
             walk([-2.90,0,3.10]),shot(1,[-4.73,2,-4.95]),
             walk([-1,0,2.25]),{"drive":[0,0,-1],"seconds":.55},pause(.92),
             flag("player_bridge_intercepted"),shot(1,[-4.73,2,-5.72]),walk([-1,1,-9.15])]
        # Releasing the screen opens the route along the landing.
        panel(level,"park-screen",[-4.85,2,-8.4],[.22,3.9,2.95],[1,0,0])
        seq[-2]=shot(1,[-4.73,2,-8.4])
        seq[-1:]=[walk([-1,1,-6.35]),shot(1,[-4.73,2,-4.95]),walk(level["goal"])]
        actions(level,route,seq);route["required_events"]=[]
        required(route,("portal_blue","beam-catcher"),("portal_orange","halt-launch"),("launch","into-light-wall"),
                 ("relay","player_bridge_intercepted"),("portal_orange","park-screen"))
    else:
        r["projector"]=True;r["projector_channels"]=2
        r["projector_through_bridge"]=True
        r["emitter"]={"p":[-4.45,1.25,5.45],"dir":[1,0,0],"mode":"bridge","upright":True,"height":2.7}
        panel(level,"shield-feed",[4.85,1.34,5.45],[.22,2.76,2.48],[-1,0,0])
        panel(level,"shield-button",[3.55,1.34,2.1],[2.76,2.81,.22],[0,0,-1])
        r["field_targets"]=[{"id":"button-shielded","p":[3.55,1.25,-1.45]}]
        gate(level,"button-shielded")
        r["plate"]["ballast_only"]=True
        for dx in (2.9,4.25):
            part(level,"chalk_tripod",[dx,0,-3.15],.86)  # ghost: the ballast route stands here
        seq=[pause(.25),shot(0,[4.73,1.34,5.96]),walk([-5.37,0,6.25]),walk([-5.37,0,3.18]),
             walk([-1.72,0,.96]),shot(1,[3.55,1.34,1.98]),pause(.18),flag("button-shielded")]
        seq.extend(r["guide"][1:-4])
        seq.extend([walk([1.67,0,-3.45]),walk([1.67,0,-5.85]),walk([2.95,.65,-8.9]),walk(level["goal"])])
        actions(level,route,seq)
        required(route,("relay","bridge"),("field_target","button-shielded"),("relay","ballast"),("relay","plate_loaded"))

def laser_platform(level,route,kind):
    r=level["relay"]
    if kind=="beam":
        # The raft and two facing docks are the only solid crossing above the trench.
        level["items"]=[]
        level["start"]=[-3,0,5.8];level["goal"]=[-3,0,-9.05];route["goal"]=list(level["goal"])
        for p,s,c in (([-.2,-.24,7.10],[12.5,.48,4.4],"#53595e"),
                      ([-.2,-.24,-9.4],[12.5,.48,3.4],"#53595e"),
                      ([0,-5.25,-2],[13.2,.4,16],"#333a40"),
                      ([-6.85,1.3,-1.7],[.35,8.4,22.2],"#393f44"),
                      ([6.85,1.3,-1.7],[.35,8.4,22.2],"#393f44")):
            box(level,p,s,c,solid=True)
        for j in range(11):
            box(level,[2.7,-.52,4.05-j*1.12],[.17,.19,.55],"#b8af89")
        r.clear();r.update(name="Laser Platform",projector=True,projector_channels=2,
                           kill_y=-4.3,emitter={"p":[-5.97,1.43,2.72],"dir":[1,0,0],"mode":"beam"},
                           receiver={"p":[2.22,1.43,-2.12]},
                           scaffold={"p":[-3,-.18,4.15],"to":[-3,-.18,-7.1],
                                     "s":[2.55,.36,2.6],"speed":2.25,"enabled_by":"receiver"})
        panel(level,"feed",[6.54,1.43,2.72],[.20,2.88,2.6],[-1,0,0])
        panel(level,"power",[2.22,1.44,-8.5],[2.68,2.9,.19],[0,0,1])
        panel(level,"beam-break",[-6.56,1.44,1.0],[.20,2.9,2.68],[1,0,0])
        part(level,"red_beam_emitter",[-6.13,1.28,2.72],.68,90)
        part(level,"open_instrument_housing",[2.22,.88,-2.12],.64)
        r["laser_curtain"]={"p":[.89,2.3,-1.95],"s":[.13,4.58,2.27]}
        r.update(pitch=7,yaw=-9)
        box(level,[1.98,3.24,-3.89],[2.09,.28,2.96],"#697475",solid=True)
        for dx in (-1,1):
            box(level,[2.0+dx,3.85,-3.91],[.08,.09,2.89],"#99a49f")
        for j in range(5):
            box(level,[2.72,4.13+j*.36,-5.46],[.064,.15,.07],"#8ed1c8",glow=1)
        for side in (-1,1):
            box(level,[side*6.45,3.8,-2.0],[.08,.07,8.8],"#c2ceb7",glow=1)
        seq=[pause(.28),walk([-3,0,4.22]),shot(0,[6.43,1.43,2.72]),shot(1,[2.22,1.44,-8.395]),
             pause(1.54),shot(1,[-6.45,1.44,1.0]),pause(.62),flag("scaffold_stopped"),
             shot(1,[2.22,1.44,-8.395]),pause(4.9),flag("scaffold_rode"),walk(level["goal"])]
        gate(level,"scaffold_boarded","scaffold_stopped","scaffold_restarted","scaffold_rode")
        actions(level,route,seq);route["required_events"]=[]
        required(route,("relay","scaffold_boarded"),("portal_blue","feed"),("portal_orange","power"),
                 ("portal_orange","beam-break"),("relay","scaffold_stopped"),("portal_orange","power"),
                 ("relay","scaffold_restarted"),("relay","scaffold_rode"))
    elif kind=="mirror":
        r["laser_curtain"]={"p":[2.60,1.36,3.55],"s":[.25,2.76,3.7]}
        for z in (1.63,5.47):
            box(level,[2.60,1.37,z],[.31,2.78,.22],"#8a4c45",solid=True)
            for y in (.45,.90,1.35,1.80,2.25):
                box(level,[2.60,y,z+.11],[.23,.07,.13],"#e97865",glow=1)
        seq=[pause(.25),walk([3.85,0,5.18]),use([4.2,.34,3.63]),walk([3.52,0,3.67]),
             {"aim":[1.08,1.56,3.66],"wait":.28},use([1.08,1.56,3.66]),pause(.65),
             walk([3.57,0,6]),walk([1.67,0,6]),walk([1.67,0,4.84]),use([2.13,.32,3.66]),
             walk([0,0,-.46]),use([0,.35,-1.9]),pause(.61),walk([-3.4,0,-7.8]),walk([-3.4,.56,-10.4]),walk(level["goal"])]
        gate(level,"reflector_through_curtain","relay_receiver")
        actions(level,route,seq)
        required(route,("relay","ballast"),("relay","reflector_through_curtain"),
                 ("relay","ballast"),("relay","receiver"))

def escape_factory(level,route,kind):
    r=level["relay"]
    if kind=="funnel":
        x,y,z=level["start"]
        box(level,[x-1.34,y-.16,z],[3.92,.32,1.75],"#657172",solid=True)
        level["start"]=[x-2.78,y,z]
        r.update(yaw=-30,pitch=-17)
        for dx in (-2.66,-1.66,-.66):
            box(level,[x+dx,y+.56,z+.74],[.055,1.12,.055],"#738080")
        box(level,[x-1.70,y+1.12,z+.74],[3.34,.067,.07],"#828c87")
        level["relay"]["guide"][1:1]=[walk([x,y,z])]
        route["actions"][1:1]=[walk([x,y,z])]
        for h in (.35,.63,.91):
            box(level,[x+2.72,y+h,z-5.01],[3.34,.029,.034],"#bd6958",glow=1)
        r["emitter"].update(helical=True,track_ride=True)
        r["field_targets"]=[{"id":"walkway-sentries-swept","p":[-1.65,1.0,-4.1]}]
        for i,z in enumerate((-2.88,-4,-5.18)):
            name="walkway-sentry-"+str(i)
            box(level,[-1.65,-.42,z],[.89,.16,.97],"#595f61")
            part(level,"chalk_tripod",[-1.65,-.33,z],.95,175,id=name)
            visible_after(level,"walkway-sentries-swept","sweep-"+name,
                          [{"move":name,"by":[.9,-4.2,-2.7],"over":.48+i*.1}])
        gate(level,"walkway-sentries-swept","funnel_ridden")
        required(route,("field_target","walkway-sentries-swept"))
        route["required_events"].append(["relay","funnel_ridden"])
    elif kind=="escape":
        level["items"]=[]
        level["start"]=[-4.1,0,3.18];level["goal"]=[4.05,0,-4.68];route["goal"]=list(level["goal"])
        for p,s in (([-3.90,-.20,1.92],[3.0,.4,4.35]),([3.16,-.20,-2.9],[4.66,.4,5.65]),
                    ([0,-4.64,0],[14,.36,12])):
            box(level,p,s,"#555d5d",solid=True)
        r.clear();r.update(name="Blade transfer",projector=True,projector_channels=2,kill_y=-4,
                           emitter={"p":[-5.12,.95,0],"dir":[1,0,0],"mode":"flow","helical":True,"track_ride":True})
        part(level,"blue_field_emitter",[-5.30,.72,0],.82,90)
        for z in (-.52,.52):
            part(level,"segmented_roller",[5.05,.70,z],1.30,90)
        # The beam itself carries the player into the blade bank. A sideways input at the siding exits it.
        r["zones"]=[{"p":[5.10,.85,0],"s":[.87,2.3,2.20],"mode":"pulse","period":1,"active":1}]
        level.setdefault("triggers",[]).append({"id":"left-before-blades",
             "when":[{"flag":"funnel_ridden"},{"enter":[2.6,.1,-1.85],"r":1.3}],
             "do":[{"set":"clear-of-blades"}],"bot":False})
        seq=[pause(.25),walk([-4.05,0,1.21]),{"drive":[0,0,-1],"seconds":.26},pause(1.00),{"drive":[0,0,-1],"seconds":.62},
             walk([2.6,0,-1.85]),walk(level["goal"])]
        gate(level,"funnel_ridden","clear-of-blades")
        actions(level,route,seq);route["required_events"]=[]
        required(route,("relay","funnel_ridden"),("trigger","left-before-blades"))
    else:
        paint_approach(level,route,True)
