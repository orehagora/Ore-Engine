"""Faith plate, dispenser island, return launch and midair cube catch in test 05."""

from copy import deepcopy
from first_device import block, crate, deck, prop, use, walk
from visual_fields import ChamberMesh


def launcher(mesh, x, z, sign):
    def at(dx, dy, dz):
        return [x + dx, dy, z + sign * dz]
    mesh.box(at(0,.052,.11), [1.23,.105,2.38], "#29363b")
    mesh.box(at(0,.13,.06), [.96,.11,1.98], "#48565c")
    mesh.box(at(0,.21,.62), [.63,.20,.43], "#253237")
    mesh.rod(at(0,.187,-.15),at(0,.208,-.15),.185,"#44dbe3",16)
    mesh.box(at(1.13,.022,-.15), [.81,.035,1.0], "#ebeadd")
    ink = "#263034"
    mesh.rod(at(1.13,.042,-.39),at(1.13,.042,-.05),.047,ink)
    mesh.rod(at(1.13,.045,-.05),at(.99,.045,.12),.046,ink)
    mesh.rod(at(1.13,.045,-.05),at(1.29,.045,.12),.046,ink)
    mesh.rod(at(1.13,.043,-.30),at(1.28,.043,-.18),.042,ink)
    mesh.rod(at(1.13,.044,-.47),at(1.13,.050,-.47),.065,ink,10)


def repair(stage, level, route):
    r = level["relay"]
    if stage == "sp_a2_ricochet":
        mesh = ChamberMesh(luminous={"#44dbe3","#ebeadd","#69b5bc"})
        launcher(mesh,-2.65,2.72,-1)
        for k in range(5):
            x=-7.25+.83*k
            mesh.box([x,4.63,-1.22],[.037,1.08,.042],"#69b5bc")
        for y in (4.11,5.14):
            mesh.box([-5.58,y,-1.22],[3.37,.035,.045],"#69b5bc")
        mesh.box([-5.59,3.85,-1.43],[3.76,.35,.61],"#38474a")
        # A live overhead beam terminates in the high gallery wall.
        r["optics"]["emitters"].append({"p":[-7.25,4.47,.30],"dir":[.933,0,-.36]})
        level["items"].append(block([-3.48,4.47,-1.14],[.35,.77,.85],"#383f42"))
        mesh.rod([-3.67,4.47,-1.14],[-3.73,4.47,-1.11],.18,"#aab5b5",16)
        level["items"].append(mesh.export("ricochet_launcher_gallery"))
        r["launch"]["colour"]="#414c50"
    if stage == "sp_a4_laser_platform":
        platform_gallery(level,route)
    if stage in ("sp_a4_laser_catapult__catapult", "sp_a2_trust_fling__catapult", "sp_a2_turret_blocker__catapult"):
        r["plate"]["ballast_only"] = True
        r["required_flags"] = ["launch_with_cube"]
        route["ordered_events"] = [["relay",n] for n in ("ballast","launch_with_cube","plate_loaded")]
    if stage == "sp_a4_finale1":
        # The launcher throws the player into the spike trap. The source has no cube switch here.
        for k in ("plate","cube","door","latch_door"):
            r.pop(k, None)
        r["launch"]["id"] = "trap"
        r["required_flags"] = ["launch_trap"]
        actions = [a for a in route["actions"] if "use" not in a and a.get("walk") != [1.65,0,5.75]]
        r["guide"] = deepcopy(actions)
        route.update(actions=actions,required_events=[],ordered_events=[["launch","trap"]])
    if stage != "sp_a2_catapult_intro":
        return
    goal = [0,0,-10.48]
    level.update(start=[-.12,0,6.18],goal=goal,ambient="#8c9ba0",sky="#34414c")
    items = [deck(-7,7,1.9,9,0), deck(-2.8,4.5,-11.68,-3.18,0),
             block([0,-3.6,-1],[16,.22,25],"#425049",ghost=1)]
    for x in (-7.65,7.65):
        items.append(block([x,2,-1],[.36,12.8,26],"#303c42"))
    items.extend([block([0,3,-12],[15.6,13,.44],"#424c51"),
                  block([0,5.4,-11.75],[12.1,4.1,.1],"#c1c7c2"),
                  block([0,4.7,-11.62],[1.15,1.17,.16],"#52646b"),
                  prop("switch_post_blue",[.1,0,-7.08],solid=True),prop("blue_field_emitter",[0,4.15,-11.49],.55)])
    mesh=ChamberMesh(luminous={"#44dbe3","#ebeadd"})
    launcher(mesh,0,2.52,-1)
    launcher(mesh,2.30,-3.80,1)
    for idx in range(10):
        mesh.box([0,-.025,-3.25-idx*.86],[7.1,.05,.031],"#3e4a4d")
    for x in (-1.4,1.4,3.1,-3.1):
        mesh.box([x,.006,5.46],[.035,.012,7.01],"#465053")
    items.append(mesh.export("catapult_intro_apparatus"))
    level["items"]=items
    r.clear()
    r.update(name="Catapult Intro",hint="Cross to the dispenser. Catch its bouncing cube on the return flight.",
             pitch=-13,projector=True,projector_channels=2,kill_y=-4,
             launch={"id":"outbound","p":[0,0,2.52],"velocity":[0,8.5,-8.6],"colour":"#45555c",
                     "landmark":"dispenser-island","target":[0,0,-5.35],"flight_time":1.0},
             return_launch={"id":"return","p":[2.30,0,-3.80],"velocity":[0,8.5,8.6],
                            "landmark":"return-deck","target":[2.30,0,4.58],"flight_time":1.0},
             control={"p":[.1,1.15,-7.08],"launch_cube":{"p":[3.18,2.9,-.46],"velocity":[0,3.1,0]}},
             cube={"p":[3.18,2.9,-.46],"model":crate("blue_core_cube"),"model_scale":.72,"dispensed":True,"air_catch":True},
             cube_spring={"p":[3.18,2.65,-.46],"s":[1,.35,1],"velocity":[0,4.45,0]},
             plate={"p":[0,.035,-8.64],"ballast_only":True,"model":crate("deck_switch_blue")},
             door={"p":[0,1.24,-9.43],"s":[2.3,2.48,.24]},latch_door=True,
             require_exit_field=True,zones=[{"mode":"scrub","exit_field":True,"p":[0,.82,-10.09],"s":[2.7,2.7,.83]}],
             required_flags=["airborne_catch","launch_with_cube"])
    actions=[{"wait":.25},walk([0,0,4.01]),{"drive":[0,0,-1],"seconds":.37},{"wait":1.07},
             walk([.1,0,-5.65]),use([.1,1.15,-7.08]),walk([2.30,0,-5.44]),
             {"drive":[0,0,1],"seconds":.51},{"wait":.19},use([3.18,3.22,-.46]),{"wait":.92},
             walk([0,0,4.40]),{"drive":[0,0,-1],"seconds":.46},{"wait":1.08},
             walk([.85,0,-7.2]),use([0,.36,-8.64]),  # beside the solid control post{"wait":.58},walk([1.38,0,-7.2]),
             walk([1.38,0,-9.34]),walk(goal)]
    r["guide"]=deepcopy(actions)
    route.update(goal=goal, actions=actions,required_events=[["relay","exit_field_crossed"]],
                 ordered_events=[["launch","outbound"],["launch_landed","dispenser-island"],["relay","cube_launched"],
                                 ["launch","return"],["relay","airborne_catch"],["launch_landed","return-deck"],
                                 ["relay","launch_with_cube"],["launch_landed","dispenser-island"],["relay","plate_loaded"]])


def platform_gallery(level,route):
    from late_chambers import loop
    r=level["relay"]
    # Raise the functional laser and its accepting panels as one assembly.
    for device in (r["emitter"],r["receiver"]):
        device["p"][1]+=1.55
    for item in level["items"]:
        asset=item.get("glb","")
        if item.get("relay_surface") or "red_beam_emitter" in asset or "open_instrument_housing" in asset:
            item["p"][1]+=1.55
    guide=deepcopy(r["guide"])
    for action in guide:
        if "shoot" in action: action["aim"][1]+=1.55
    r["guide"]=guide
    route["actions"]=deepcopy(guide)
    r.update(yaw=-20,pitch=7)
    r["laser_curtain"].update(p=[.89,2.40,-1.95],s=[.13,7.45,2.27])
    level.update(ambient="#b4c0c6",sky="#283642")
    m=ChamberMesh(luminous={"#78d2d4","#dae7dc"})
    for iz in range(7):
        for iy in range(5):
            for side in (-1,1):
                tint=("#495660","#53616b","#505f68")[(iz+iy)%3]
                m.box([6.62*side,-3.84+2.21*iy,-10+iz*3.15],[.075,2.18,3.12],tint)
    for ix in range(7):
        for iy in range(5):
            m.box([-5.76+ix*1.92,-3.88+2.20*iy,-11.61],[1.90,2.17,.24],
                  ("#424f59","#536169")[(ix+iy//2)%2])
    m.box([0,7.12,-1.7],[13.55,.24,20.8],"#38444c")
    for x in (.80,.99):
        for z in (-3.15,-.76):
            m.box([x,2.4,z],[.11,7.55,.11],"#697783")
    # Hung dropper and the dotted ceiling circuit are visible from the boarding dock.
    x,z=-1.12,-3.90
    for h,rad,tint in [(6.8,.69,"#43505a"),(6.57,.67,"#98a5a8"),(6.42,.61,"#78d2d4"),
                       (6.17,.59,"#49545b"),(5.94,.56,"#c1cac7"),(5.89,.38,"#2e3840")]:
        m.rod([x,h,z],[x,h+.14,z],rad,tint,20)
    for k in range(24):
        m.box([x+k*.25,6.95,z],[.08,.06,.09],"#78d2d4")
    for k in range(20):
        m.box([x+5.75,6.95,z-k*.27],[.08,.06,.09],"#78d2d4")
    for dx in (-.68,.68):
        for dz in (-.65,.65):
            a=[1.98+dx,3.06,-3.89+dz]
            b=[1.98+dx*.67,2.56,-3.89+dz+.19]
            m.rod(a,b,.11,"#bcc7c6");m.rod(b,[a[0],2.26,b[2]-.27],.10,"#75858c")
    for zz in (-8.4,-6.65):
        for yy in (1.65,3.92): loop(m,[2.22,yy,zz],.24,"#78d2d4",.036)
    for k in range(6):
        m.box([-.52+k*.94,-.23,-7.42],[.71,.075,.11],"#dae7dc")
    level["items"].append(m.export("laser_platform_suspended_gallery"))
