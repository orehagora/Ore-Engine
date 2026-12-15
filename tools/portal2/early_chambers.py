"""Architectural landmarks and normal player entrance views for the early test track.

Each asset's sidecar identifies the original numbered source capture. No
reference bitmap is used as a backdrop or texture in the room.
"""

import math
import random

import numpy as np
import trimesh

from chamber_views import SetMesh, panel_court, resource


VIEWS = {
    "sp_a1_intro4": ("0004", "Paired pressure plates below the storage shelf", [1.2,0,7.7], 7, -7),
    "sp_a1_intro6": ("0006", "Broken test tower above the deep momentum pit", [1.55,5.13,5.94], 22, -44),
    "sp_a1_intro7": ("0007", "Ruined stair, exposed wall apparatus and angled panel", [1.4,0,7.6], 8, -4),
    "sp_a1_wakeup": ("0008", "Collapsed dormant chassis in the overgrown service court", [0,0,6], 0, 3),
    "sp_a2_intro": ("0009", "Converging incinerator teeth in the scorched machinery chute", [-.26,0,8.12], 0, 7),
    "sp_a2_trust_fling": ("0015", "Launch mechanism overlooking the suspended target window", [-1.86,3.25,7.8], -8, -3),
    "sp_a2_pit_flings": ("0016", "Launch overlook above a stepped pit and tilted portal panel", [-4.48,3.75,5.0], -29, -20),
    "sp_a2_fizzler_intro": ("0017", "L-shaped transparent test booth at the crossing beam", [-2.0,0,7.30], 0, -3),
    "sp_a2_sphere_peek": ("0018", "Ground-level reflector beneath the dark panel tower", [2.75,0,7.15], 10, 5),
    "sp_a2_turret_blocker": ("0024", "Two sentries guarding the weighted cube and illuminated opening",
                             [-3.75,0,6.40], -5, -2),
    "sp_a2_laser_chaining": ("0028", "Deep test court with upper laser crossing and control overlook",
                             [4.03,3.15,5.30], 28, -20),
}

WARM=("4e4b44","67665b","858679","a4a49a","625f53","777a70")
COLD=("262d34","313b42","424b50","5b6264","7d8583","bec3ba")


def add_prop(level, name, p, scale=1, yaw=0, solid=False):
    level["items"].append({"glb":f"res://assets/props/portal2/{name}/{name}.glb","p":p,
                           "scale":scale,"yaw":yaw,"ghost":1,**({"solid":1} if solid else {})})


def rubble(m, x,z, width,depth,count,seed):
    rng=random.Random(seed)
    for _ in range(count):
        y=rng.uniform(.03,.13)
        m.box([x+rng.uniform(-width/2,width/2),y,z+rng.uniform(-depth/2,depth/2)],
              [rng.uniform(.17,1.05),y*1.85,rng.uniform(.14,.73)],rng.choice(WARM[:5]),
              rng.uniform(-.75,.75))


def wire(m,a,b,sag,tint):
    points=[]
    for j in range(9):
        p=np.array(a)+(np.array(b)-a)*j/8
        p[1]-=math.sin(math.pi*j/8)*sag
        points.append(p)
    for p,q in zip(points,points[1:]):
        m.rod(p,q,.034,tint,5)


def screen(m,p,w,h):
    x,y,z=p
    m.box([x,y,z],[w,h,.17],"1f2b32")
    m.box([x,y,z+.10],[w*.89,h*.77,.052],"adbdbe")
    for j in range(4):
        m.box([x-w*.40+j*w*.25,y+.1*h,z+.137],[w*.14,.072,.035],"d6e5e2")


def hatch(m,x,y,z):
    m.ring((x,y,z),1.03,1.25,.22,"444d4d",(0,0,1),24)
    m.ring((x,y,z+.10),.91,1.024,.11,"77928e",(0,0,1),24)
    m.box([x,y,z-.14],[1.72,1.85,.09],"303b3d")
    # Simple exit pictogram stands out on the panel at the source viewing distance.
    for a,b in [((-.2,.53),(.16,.37)),((.16,.37),(.35,.17)),((.13,.37),(-.14,.02)),
                ((-.14,.02),(.10,-.16)),((.1,-.16),(.12,-.47)),((-.14,.02),(-.39,-.34))]:
        m.rod((x+a[0],y+a[1],z+.12),(x+b[0],y+b[1],z+.12),.053,"83d9e4")
    m.rod((x+.14,y+.59,z+.13),(x+.14,y+.59,z+.20),.105,"83d9e4",12)


def gallery(m,x,y,z,w,d,rail=True):
    m.box([x,y-.18,z],[w,.34,d],"384249")
    m.box([x,y+.018,z],[w-.08,.04,d-.08],"5d676b")
    for j in range(int(w/.24)):
        m.box([x-w/2+.12+j*.24,y+.05,z],[.035,.045,d-.15],"454f54")
    if rail:
        for end in (-1,1):
            for k in range(3):
                m.rod((x+end*w*.5,y,z+(k-1)*d*.48),
                      (x+end*w*.5,y+.72,z+(k-1)*d*.48),.045,"59686b")
            m.rod((x+end*w*.5,y+.73,z-d*.5),(x+end*w*.5,y+.73,z+d*.5),.051,"68767a")


def ruined_shell(m,number,half=7.0,back=-12.05):
    if number in (8,9):
        # The open ruin and the incinerator expose their internal structure.
        # Extending the modular test-panel skin through them hides this distinction.
        return
    early=number<10
    colors=WARM if early else COLD
    def pattern(j,k,side):
        if early:
            return (j*5+k*3+j//2+abs(side))%len(colors)
        return 5 if k in (2,3) and (j+number)%8 in (2,3) else (j+k//2+number)%4
    panel_court(m,half,back,2.25,5,colors,pattern)
    for j in range(4):
        z=6.5-j*5.05
        m.box([0,7.30,z],[half*2,.26,.32],colors[0])
        if j%2:
            m.box([-3.5,7.14,z],[1.9,.065,.12],"c4d7da")
    if number!=8:
        m.box([0,7.55,(back+9)/2],[half*2,.20,9-back],"373b37" if early else "2a343c")


def pressure_room(m):
    for x,z in ((-1.42,.25),(2.45,1.35)):
        m.box([x,.045,z],[2.12,.09,1.88],"555851")
        m.ring([x,.15,z],.61,.82,.19,"3b4646",sides=16)
        m.rod((x,.16,z),(x,.25,z),.615,"a1342e",20)
        for j in range(7):
            m.box([x,.037,z-.93-j*.27],[.10,.043,.15],"83d9e4")
    m.box([-4.23,1.56,-2.03],[2.84,.21,2.26],"a6a99b")
    for dx in (-1.1,1.1):
        m.rod((-4.23+dx,0,-2),(-4.23+dx,1.55,-2),.09,"434741")
    hatch(m,.42,1.38,-4.0)
    for x in (-1.04,2.0):
        for j in range(8):
            m.box([x,.35+j*.29,-4.06],[.13,.18,.1],"83d9e4")
    wire(m,[-5,6,-3.2],[2,6,-3.2],1.38,"34362d")
    rubble(m,2.1,-1.7,3,5.2,16,4)


def momentum_pit(m):
    for x in (-4.09,-.30):
        m.box([x,-2.45,1.93],[.24,5.05,3.88],"5b625b")
        for k in range(6):
            m.box([x,-4.36+k*.82,1.93],[.27,.05,3.85],"363d3b")
    for z in (.05,3.83):
        m.box([-2.2,-2.45,z],[3.96,5.05,.17],"676c63")
    # The launch target belongs at the bottom of a shaft. A high collar makes
    # the distance from the lip to the functional floor portal legible.
    for side in (-1,1):
        x=-2.2+side*1.97
        for iz in range(4):
            for iy in range(4):
                m.box([x,.36+iy*.72,.56+iz*.92],[.21,.695,.89],WARM[(iz+iy*2)%5])
        m.box([x+side*.38,2.96,1.94],[.97,.16,4.01],"989d90")
    for ix in range(4):
        for iy in range(4):
            m.box([-3.65+ix*.97,.36+iy*.72,-.03],[.94,.695,.17],WARM[(ix*2+iy+1)%5])
    m.box([-2.2,2.96,-.24],[4.87,.16,.64],"94998c")
    for q in range(5):
        m.box([1.13+q*.57,2.84,-1.02],[.54,.23,2.12],WARM[(q+3)%6])
    gallery(m,1.55,5.13,5.94,1.82,1.65,False)
    for i in range(7):
        m.box([1.2+.23*i,-4.86,-.85*i],[1.65,.06,.84],WARM[(i+2)%6])
    m.box([.95,3.36,-1.17],[3.18,3.35,.29],"424b4e")
    for side in (-1,1):
        for k in range(3):
            y=.7+k*1.28
            m.rod((side*6.22,y,-5.5+k),(side*5.85,y+2.20,-3.61+k),.11,"515d58")
    for z in (-5.3,-7.05):
        gallery(m,-4.15,1.54,z,2.0,1.50,False)


def hidden_panel(m):
    for j in range(8):
        m.box([-3.92,.115+j*.16,1.88-j*.49],[2.84,.22,.47],WARM[(j+1)%6])
        m.box([-3.92,.202+j*.16,2.09-j*.49],[2.83,.053,.07],"9c9f92")
    for j in range(4):
        x=-4.3+j*.9
        m.rod((x,2.70,-3.7),(x+.5,4.3,-3.38),.11,"797b72",8)
        m.ring((x,2.8,-3.54),.18,.34,.18,"303b3e",(0,0,1))
    for j in range(8):
        m.box([2.68,.40+j*.31,-4.17],[.10,.19,.12],"83d9e4")
    # Tilted slab on its damaged hinges; the real linked orange wall is visible beyond it.
    mesh=trimesh.creation.box(extents=[2.38,.22,2.32])
    mesh.apply_transform(trimesh.transformations.rotation_matrix(.32,[1,0,0]))
    mesh.apply_translation([3.53,.59,-2.9])
    m.add(mesh,"b5b6a4")
    rubble(m,-.15,-.15,6.3,6.0,52,7)
    wire(m,[-2,5.83,-2.3],[5.3,6.11,-1.5],1.15,"343933")


def collapsed_core(m):
    rng=random.Random(8)
    for x,y,z,rad in [(-1.12,1.08,-3.5,1.04),(.64,1.19,-4.94,1.50),(2.6,1.47,-5.1,1.13)]:
        axis=(.40,.28,1)
        m.ring((x,y,z),.72*rad,rad,.75,"9b9d8b",axis,14)
        m.ring((x,y,z+.35),.72*rad,.85*rad,.17,"343e3c",axis,14)
        m.rod((x,y,z-.45),(x+.7,y+.33,z-1.7),.34,"414844",8)
        m.rod((x,y,z-.21),(x+.04,y+.06,z+.16),.69*rad,"343e3e",12)
    for j in range(5):
        wire(m,[-4.80+j*.65,6.15,-1.2],[-1.16+j*.43,1.5,-4.2],1.45,"383d33")
    for side in (-1,1):
        for j in range(9):
            x,z=side*(3.25+rng.random()*2.44),6.1-j*1.48
            height=rng.uniform(1.15,4.35)
            m.rod((x,.02,z),(x+.35,height,z-.2),.055,"54533b",6)
            for k in range(10):
                y=height*(k+1)/11
                dx=rng.uniform(-.69,.69)
                dz=rng.uniform(-.44,.42)
                leaf=trimesh.creation.icosphere(subdivisions=0)
                leaf.apply_scale([.22+rng.random()*.21,.078,.17+rng.random()*.23])
                leaf.apply_translation([x+dx,y,z+dz])
                m.add(leaf,rng.choice(("576147","677451","435638","73764d")))
            for k in range(4):
                shrub=trimesh.creation.icosphere(subdivisions=1)
                shrub.apply_scale([rng.uniform(.60,1.05),rng.uniform(.33,.61),rng.uniform(.43,.72)])
                shrub.apply_translation([x+side*.39+rng.uniform(-.37,.37),.26+k*.19,z+.16*k])
                m.add(shrub,rng.choice(("404d38","586044","61714f","4b593d")))
    for q in range(12):
        x,z=(-5.75+(q%3)*.7,6.1-(q//3)*3.3)
        m.rod((x,.15,z),(x+.47,5.3,z-.8),.13,"393f3a",6)
        m.rod((x,4.6,z),(x+1.3,6.11,z+.40),.11,"53584a",6)
    for j in range(16):
        x=-5.25+j*.62
        top=5.65+.47*math.cos(j*1.3)
        if j%4!=2:
            wire(m,[x,top,-.23],[x+.21,top-1.06-(j%3)*.48,-.69],.16,"566142")
    for z in (-5,-1):
        m.rod((-5.86,5.55,z),(1.4,6.32,z-1.1),.21,"49524d",6)
    rubble(m,.05,-2.0,7.4,11.3,80,8)


def incinerator(m):
    rng=random.Random(9)
    # Worn triangular castings overlap in opposed banks. Their dark, raised shoulders
    # and gold heat edges distinguish the throat from the bare test-room panel.
    for side in (-1,1):
        for i in range(8):
            z=6.2-i*2.32
            for high in (False,True):
                x=side*(4.15 if high else 5.75)
                y=5.35 if high else .35
                tip=np.array([x-side*(2.35+rng.random()*.85),y+(-1.65 if high else 2.45),z-.65])
                base=np.array([x,y,z])
                points=[base+[0,0,-.90],base+[side*.93,0,-.90],base+[side*.93,.78,.84],
                        base+[0,.78,.84],tip,tip+[side*.20,.02,.18]]
                solid=trimesh.Trimesh(vertices=points,faces=[[0,1,5],[0,5,4],[1,2,5],[2,3,4],
                    [2,4,5],[3,0,4],[0,3,2],[0,2,1]],process=False)
                if solid.volume<0:
                    solid.invert()
                m.add(solid,("333d3e","454740","4f4c40","424951")[(i+int(high))%4])
                m.rod(base+[0,.77,.82],tip,.037,"a08a5b",5)
            m.rod((side*5.81,.5,z),(side*5.71,5.66,z+.40),.36,"4e4841",8)
    for j in range(11):
        m.box([0,.012,7-j*1.4],[4.9,.025,1.33],("5d5344","6d5843","4b4842")[j%3])
    for j in range(8):
        x=-2.07+j*.57
        m.box([x,.06,-3.0+(j%3)*.15],[.19,.05,.55],"ab6c37")
    for side in (-1,1):
        for j in range(10):
            z=6.6-j*1.95
            m.box([side*6.77,2.75,z],[.18,5.5,1.92],("393e42","454847","4b4840")[j%3])
            m.rod((side*5.80,5.87,z),(side*1.30,7.71,z-1.18),.22,"333b3e",6)
    for j in range(9):
        x=-4.1+j*.99
        m.rod((x,1.3,-9.25),(x-.19,6.65,-9.55),.28,
              "494d4c" if j%3 else "746653",8)
        m.box([x,.17,-7.88],[.51,.13,.52],"c58243")


def trust_pad(m):
    x,z=-2.64,5.37
    m.box([x,3.35,z],[2.06,.18,2.12],"344149")
    for dx in (-.92,.92):
        m.rod((x+dx,3.50,z+.72),(x+dx,3.52,z-.79),.12,"778c90",8)
    for j in range(5):
        m.box([x,3.47+.044*j,z+.62-j*.32],[1.50,.085,.27],"59666b")
    m.ring([x,3.71,z-.50],.20,.36,.055,"83d9e4",sides=12)
    m.box([2.40,4.31,-1.75],[1.48,2.7,.34],"37464a")
    m.box([2.40,4.30,-1.54],[1.15,2.08,.09],"a0a99d")
    m.ring([2.40,4.35,-1.46],.32,.45,.11,"83d9e4",(0,0,1),20)
    for dx in (-.62,.62):
        m.rod((2.40+dx,5.55,-1.75),(2.40+dx,7.30,-1.75),.056,"626a64")
    for j in range(12):
        m.box([-5.4+(j%4)*.37,4.05+j//4*.42,-4.40],[.24,.30,.10],"a8aa66")


def pit_fling(m):
    gallery(m,-4.53,3.75,4.86,2.46,2.72,False)
    gallery(m,3.73,2.72,-1.28,2.18,3.6)
    gallery(m,1.94,3.56,-8.7,5.58,1.72)
    for x,z in ((-5.46,4.4),(4.44,-.1),(.48,-8.7)):
        m.rod((x,.03,z),(x,3.6,z),.15,"7c817a",6)
    slab=trimesh.creation.box(extents=[2.26,.20,2.8])
    rot=trimesh.transformations.rotation_matrix(.41,[1,0,0])
    slab.apply_transform(rot);slab.apply_translation([-3.74,1.2,.37])
    m.add(slab,"a5afa2")
    axis=(0,.917,.398)
    m.ring([-3.74,1.34,.37],.61,.72,.045,"83d9e4",axis,20)
    for j in range(12):
        m.box([2.02+j*.28,3.92,-8.12],[.14,.12,.06],"83d9e4")
    rubble(m,.5,-3.8,4.45,7.2,27,16)


def fizzler_glass(m):
    # Glass stays transparent. Slender mullions, sparse reflections and a glazed
    # corner expose the running beam and the next apparatus through the panes.
    for x in (-5.3,-3.7,-2.1,-.5,1.1):
        m.box([x,1.84,-.7],[.080,3.68,.13],"475961")
        m.box([x+.04,.26,-.61],[.16,.23,.10],"828f93")
    for y in (.12,1.42,3.62):
        m.box([-2.10,y,-.70],[6.52,.074,.14],"819294")
        m.box([1.10,y,-2.56],[.14,.074,3.80],"819294")
    for z in (-2.55,-4.36):
        m.box([1.10,1.84,z],[.12,3.68,.085],"42575b")
    for j in range(4):
        m.rod((-5.0+j*1.6,.63,-.67),(-4.65+j*1.6,1.05,-.67),.014,"8ba2a7",4)
    for x in (-3.2,2.1):
        m.box([x,1.48,-5.03],[.70,.8,.3],"3b474c")
        m.ring((x,1.48,-4.80),.15,.31,.12,"a7958a",(0,0,1),12)
    m.rod((-3.2,1.48,-4.67),(2.1,1.48,-4.67),.030,"ed5b60",8)


def tower(m):
    for i in range(3):
        for j in range(5):
            m.box([-2.1+i*1.22,j*1.50+.77,-4.52],[1.19,1.47,1.74],
                  ("343e43","2e363b","424b4e")[(i+j)%3])
    for i in range(3):
        m.box([-2.11+i*1.20,5.38,-3.62],[.08,1.0,.07],"d6e5e2")
    gallery(m,3.72,3.05,-4.10,2.58,3.06)
    for i in range(10):
        m.box([2.67+i*.23,3.58,-3.71],[.13,.11,.07],"eeae39")
    m.ring([-4.13,.50,3.88],.20,.34,.13,"81918c",(1,0,0),12)


def guarded(m):
    x,z=-3.58,-2.9
    m.box([x,2.8,z],[4.72,.56,.82],"454d50")
    for side in (-1,1):
        m.box([x+side*2.18,1.40,z],[.42,2.82,.82],"939c98")
        m.box([x+side*2.02,1.44,z+.48],[.065,2.58,.06],"83d9e4")
    gallery(m,x,3.45,z-1.2,4.65,2.36,False)
    screen(m,[x+2.95,2.36,z-1.45],1.9,.91)
    for side in (-1,1):
        m.rod((x+side*1.05,1.06,2.17),(x+side*3.13,.54,-2.30),.012,"ed5b60",5)


def chain_court(m):
    gallery(m,4.15,3.15,5.46,3.12,2.18,False)
    gallery(m,-4.65,2.65,-4.50,2.01,4.45)
    gallery(m,4.47,4.02,-5.72,2.42,3.95)
    for j in range(3):
        m.box([-4.84,j*1.63+1.43,-7.8],[2.33,1.51,1.12],COLD[1+j])
    screen(m,[-4.8,4.71,-7.20],1.67,.88)
    screen(m,[3.99,4.84,-6.40],1.89,1.08)
    for x,y,z in ((-4.52,3.82,-5.28),(4.89,3.82,-5.28),(3.0,.70,-3.5)):
        m.box([x,y,z],[.71,.74,.65],"536066")
        m.ring([x,y,z+.36],.18,.30,.10,"829090",(0,0,1))
    rubble(m,-2.25,-5.28,3.4,4.4,24,28)


BUILDERS=(pressure_room,momentum_pit,hidden_panel,collapsed_core,incinerator,trust_pad,
          pit_fling,fizzler_glass,tower,guarded,chain_court)


def dress_early(stage,level,route):
    if stage not in VIEWS:
        return
    ordinal,title,start,yaw,pitch=VIEWS[stage]
    number=int(ordinal)
    level["items"]=[i for i in level["items"] if not i.get("ghost") or i.get("id")
                    or "emitter" in i.get("glb","")]
    level["items"].append({"glb":resource(stage),"p":[0,0,0],"ghost":1})
    level["start"]=list(start)
    relay=level["relay"]
    relay.update(yaw=yaw,pitch=pitch)
    level["sky"]="#76919c" if number==8 else "#465258" if number<10 else "#303b44"
    level["ambient"]="#a8afa2" if number<10 else "#9aa7aa"
    for i in level["items"]:
        if i.get("s") and not i.get("ghost"):
            if "relay_surface" in i:
                i["c"]="#929b93"
            else:
                i["c"]=("#55594e" if number<10 else "#465258") if i["s"][1]<2 else "#323b3e"
    if number==4:
        add_prop(level,"blue_core_cube",[-4.23,1.72,-2.03],.87,14)
    elif number==6:
        level["items"].append({"p":[1.55,5.106,5.94],"s":[1.82,.048,1.65],"c":"#5a615b"})
        for sequence in (route["actions"],relay["guide"]):
            sequence.insert(1,{"walk":[-1.85,3.25,7.22]})
    elif number==7:
        add_prop(level,"blue_orb",[-4.18,2.78,-3.28],.88)
    elif number==8:
        for i in level["items"]:
            if i.get("s") and i["s"][1]>3 and not i.get("ghost"):
                i["s"][1]=1.32
                i["p"][1]=.42
                i["c"]="#677267"
        level["facility_core_at"]=[.72,.15,-4.74]
        level["facility_core_scale"]=.68
        for x,z,scale in ((-4.8,3.25,1.42),(4.7,-1.9,1.37),(-5.1,-4.8,1.63)):
            add_prop(level,"planter",[x,0,z],scale,solid=True)
    elif number in (16,28):
        level["items"].append({"p":[start[0],start[1]-.19,start[2]],"s":[2.47,.38,2.18],"c":"#465258"})
        if number==28:
            relay["plate"]["ballast_only"]=True
            for sequence in (route["actions"],relay["guide"]):
                sequence.insert(1,{"walk":[-1.65,0,6.10]})
    elif number==24:
        for x,yaw in ((-4.69,24),(-2.51,-18)):
            add_prop(level,"chalk_tripod",[x,0,2.18],1.48,yaw,solid=True)
        relay["cube"]={"p":[-3.58,.38,2.17],"model":"res://assets/props/portal2/blue_core_cube/blue_core_cube.glb",
                       "model_scale":.83}
    if number in (17,18,28):
        pos,direction={17:([2.55,1.48,5.85],[-.31,0,-.951]),
                       18:([-4.12,.50,3.88],[1,0,0]),
                       28:([-4.50,3.82,-5.28],[1,0,0])}[number]
        relay["emitter"]={"p":pos,"dir":direction,"mode":"beam"}
        add_prop(level,"red_beam_emitter",[pos[0],pos[1]-.21,pos[2]],.49,90)
    if number==18:
        relay["cube"]["model"]="res://assets/props/portal2/jade_refractor/jade_refractor.glb"
        relay["cube"]["model_scale"]=.96


if __name__=="__main__":
    for (stage,data),builder in zip(VIEWS.items(),BUILDERS):
        number=int(data[0])
        mesh=SetMesh()
        half=5.82 if number in (18,28) else 6.18 if number==16 else 5.85 if number==8 else 7.03
        ruined_shell(mesh,number,half)
        builder(mesh)
        mesh.save(stage,data[:2])
