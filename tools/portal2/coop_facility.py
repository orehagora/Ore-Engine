"""The divided calibration hall and elevated co-operative course hub."""

from math import pi, sin

from chamber_views import SetMesh, resource
from lift import GATE


def screen_digit(m,digit,x,y,z,scale):
    segments = {"0":"abcefd","1":"bc","2":"abdeg","3":"abcdg","4":"bcfg","5":"acdfg",
                "6":"acdefg","7":"abc","8":"abcdefg","9":"abcdfg"}[digit]
    for label,dx,dy,horizontal in (("a",0,1,True),("b",.42,.52,False),("c",.42,-.5,False),
                                   ("d",0,-1,True),("e",-.42,-.5,False),("f",-.42,.52,False),("g",0,0,True)):
        if label in segments:
            m.box([x+dx*scale,y+dy*scale,z],[(.80 if horizontal else .105)*scale,
                  (.105 if horizontal else .84)*scale,.018],"d6e5e2")


def calibration(m):
    metal,cream,light="364149","abb7b5","d6e5e2"
    for side in (-1,1):
        for i in range(11):
            z=-9.4+i*1.7
            for j in range(3):
                m.box([side*4.55,2.25+j*1.23,z],[.17,1.21,1.68],
                      ("313a41","39434a","354048")[(i+j)%3])
            m.box([side*4.20,.52,z],[.052,1.04,.055],cream)
            m.box([side*4.30,.46,z],[.31,.21,1.22],metal)
            m.rod([side*4.27,.64,z-.51],[side*4.27,.64,z+.51],.09,"536369")
            for k in range(5):
                m.box([side*4.18,.51,z-.70+k*.28],[.025,.99,.018],metal)
        for y in (.12,.32,.54,.76,1.02):
            m.box([side*4.18,y,-.88],[.035,.030,18.8],cream if y>1 else metal)
    for i in range(9):
        z=6.9-i*2.04
        for j in range(4):
            m.box([-3.38+j*2.25,5.44,z],[2.23,.12,2.0],"333e44" if (i+j)%3 else "445259")
        if i%3==0:
            for x in (-.30,.30):
                m.box([x,5.345,z],[.20,.035,1.65],light)
        for side in (-1,1):
            m.box([side*2.14,.004,z],[3.75,.014,1.99],"404549" if side<0 else "47443e")
    m.box([.51,2.6,-5.63],[.33,5.2,.38],"30373a")
    for i in range(14):
        for side in (-1,1):
            m.box([side*1.75+(i%7)*.16,1.0+(i//7)*.55,-9.50],[.11,.12,.045],
                  "83d9e4" if side<0 else "ecb65e")


def hub(m):
    steel,yellow,dark="4b5253","a58b4c","333d44"
    for side in (-1,1):
        for i in range(4):
            z=5.8-i*4.65
            x=side*8.3
            m.box([x,1.1,z],[.24,16.0,.30],yellow)
            m.box([x,-2.6,z-1.9],[.27,.27,4.55],steel)
            for y in (-6.5,-2.6,1.3,5.2):
                m.rod([x,y,z],[x,y+3.9,z-4.65],.086,yellow)
                m.rod([x,y+3.9,z],[x,y,z-4.65],.064,steel)
            m.box([x+side*.20,.8,z-2.3],[.14,15.5,4.55],dark)
            if i%2==0:
                for k in range(3):
                    m.box([x-side*.20,4.5+k*.24,z],[.06,.10,.80],"d6e5e2")
    for j in range(7):
        for k in range(5):
            m.box([-6.9+j*2.3,-4.9+k*2.6,-11.7],[2.24,2.51,.13],
                  ("465057","353d46","3f484a")[(j+3*k)%3])
    # Upper wall board is visible from both parallel access decks.
    m.box([0,4.3,-10.5],[8.4,3.8,.32],"313a42")
    for side,col in ((-1,"ecb65e"),(1,"83d9e4")):
        for i in range(14):
            yy=2.6+i*.25
            m.box([side*(2.76+.34*sin(i*pi/13)),yy,-10.30],[.23,.255,.035],col)
    for i in range(4):
        screen_digit(m,"0",-.99+.66*i,4.32,-10.28,.63)
    for i in range(5):
        x=-6.8+i*3.4
        m.box([x,-1.8,-10.23],[2.56,3.96,.21],dark)
        m.ring([x,-1.68,-10.02],.69,.90,.13,steel,(0,0,1))
        m.box([x,-.20,-10.03],[1.55,.48,.09],"404d57")
        screen_digit(m,str(i+1),x,-.20,-9.965,.185)
    for i in range(8):
        x=-8.2+i*2.34
        m.rod([x,8.1,-11],[x+2.34,9.2,-11],.095,yellow)
        m.rod([x+2.34,9.2,-11],[x+2.34,8.1,-11],.085,steel)
    for x in (-3.4,3.4):
        m.box([x,-.39,-1.5],[.38,.58,16.8],yellow)
        for i in range(7):
            z=5.2-i*2.0
            m.box([x,-3.7,z],[.21,6.6,.22],steel)
            m.rod([x,-4.3,z],[x,-.5,z-1.85],.073,yellow)
    m.box([0,-3.4,-4.5],[14.7,.15,1.22],"416e88")
    for dz in (-.62,.62):
        m.box([0,-3.32,-4.5+dz],[14.7,.05,.055],"83d9e4")


def prepare_meshes():
    for name,ordinal,title,draw in (("mp_coop_start","0063","Divided robot calibration hall",calibration),
                                    ("mp_coop_lobby_3","0064","Co-operative transfer hub",hub)):
        mesh=SetMesh()
        draw(mesh)
        mesh.save(name,(ordinal,title))


def install(level,route,stage):
    if stage == "mp_coop_start__02_handoff":
        delivered = next(i for i,a in enumerate(route["actions"]) if a.get("flag")=="partner_load_delivered")
        route["actions"][delivered+1:delivered+1] = [{"aim":[2.35,1.30,-4.5],"wait":.18},
                                                      {"capture":"calibration-handoff"}]
    if stage not in {"mp_coop_start","mp_coop_lobby_3"}:
        return
    relay=level["relay"]
    calibration_room=stage=="mp_coop_start"
    # Keep the mechanism stations. Rebuild the load-bearing fabric around their actual routes.
    level["items"]=[i for i in level["items"] if (i.get("glb") and any(n in i["glb"] for n in
                    ("deck_switch","box_display","amber_field_emitter"))) or
                    (calibration_room and i.get("c") in ("#303d49","#56bcf6","#e3a146"))]
    def slab(p,s,col):
        level["items"].append({"p":p,"s":s,"c":col})
    if calibration_room:
        acknowledged = next(i for i,a in enumerate(route["actions"]) if a.get("flag")=="partner_reply")
        route["actions"][acknowledged+1:acknowledged+1] = [{"aim":[3.15,1.16,-.1],"wait":.20},
                                                            {"capture":"calibration-partner"}]
        slab([0,-.16,-1.0],[9.5,.32,20],"#393e42")
        for x in (-4.76,4.76):
            slab([x,2.65,-1.0],[.2,5.30,20],"#343d43")
        slab([0,2.65,-10.73],[9.5,5.30,.22],"#3c454b")
    else:
        level.update(sky="#293641",ambient="#a9b2b8")
        relay["kill_y"]=-6.0
        for x in (-2.24,2.24):
            slab([x,-.19,-.40],[3.42,.38,15.2],"#555c5f")
        slab([0,-.19,6.14],[7.9,.38,3.1],"#596164")
        slab([0,-.19,-6.72],[7.9,.38,5.06],"#5a6061")
        # The player crosses diagonally from the second pad to the course door.
        slab([0,-.19,-3.9],[2.2,.38,1.1],"#525960")
        for x in (-6.8,0,6.8):
            slab([x,-3.9,-9.8],[2.7,.35,2.7],"#4f555b")
        relay["latch_door"]=True
        level["seats"]["partner_stations"].append({"at":[2.3,0,-6.65],
            "after":"exit_field_crossed","arrived":"partner_in_course_lift"})
        relay["required_flags"].append("partner_in_course_lift")
        route["required_events"].append(["partner","partner_in_course_lift"])
        route["actions"].append({"wait":2.4})
        relay["guide"].append({"wait":2.4})
    level["items"].append({"glb":resource(stage),"p":[0,0,0],"ghost":1})
    if relay.get("door"):
        relay["door"].update(model=GATE,leaf_travel=1.18)
    relay.setdefault("appearance",{}).setdefault("palette",{})["scrub_field"]="#69c9ed"


if __name__=="__main__":
    prepare_meshes()
