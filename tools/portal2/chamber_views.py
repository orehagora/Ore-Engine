"""Entry architecture keyed to the four individual map stills in the source ledger.

The apparatus JSON owns the traversable decks, portal surfaces and moving objects.
These meshes supply their architectural setting in the same world coordinates.
"""

import json
import math
from pathlib import Path

import numpy as np
import trimesh


ROOT = Path(__file__).resolve().parents[2]
FOLDER = ROOT / "assets/props/portal2/chamber_architecture"
MAPS = {
    "sp_a2_laser_stairs": ("0011", "Damaged tile court and articulated staircase"),
    "sp_a2_bridge_intro": ("0020", "Observation booth and bridge testing pit"),
    "sp_a3_speed_ramp": ("0044", "Propulsion runway and suspended gel dispenser"),
    "sp_a4_finale4": ("0062", "Circular core chamber and overhead work lights"),
}


class SetMesh:
    def __init__(self):
        self.pieces = {}

    def add(self, mesh, tint):
        self.pieces.setdefault(tint, []).append(mesh)

    def box(self, p, s, tint, yaw=0):
        mesh = trimesh.creation.box(extents=s)
        if yaw:
            mesh.apply_transform(trimesh.transformations.rotation_matrix(yaw, [0, 1, 0]))
        mesh.apply_translation(p)
        self.add(mesh, tint)

    def rod(self, a, b, radius, tint, sides=8):
        a, b = np.array(a), np.array(b)
        axis = b - a
        length = np.linalg.norm(axis)
        mesh = trimesh.creation.cylinder(radius=radius, height=length, sections=sides)
        mesh.apply_transform(trimesh.geometry.align_vectors([0, 0, 1], axis / length))
        mesh.apply_translation((a+b)/2)
        self.add(mesh, tint)

    def ring(self, p, inner, outer, height, tint, axis=(0,1,0), sides=20):
        mesh = trimesh.creation.annulus(r_min=inner,r_max=outer,height=height,sections=sides)
        mesh.apply_transform(trimesh.geometry.align_vectors([0,0,1], axis))
        mesh.apply_translation(p)
        self.add(mesh,tint)

    def save(self, stage, metadata=None, source_stage=None):
        scene = trimesh.Scene()
        parts = {}
        for tint, meshes in self.pieces.items():
            mesh = trimesh.util.concatenate(meshes)
            mesh.unmerge_vertices()
            normals=np.repeat(mesh.face_normals,3,axis=0)
            mesh.vertex_normals=normals
            axes=np.abs(normals).argmax(axis=1)
            uv=np.zeros((len(mesh.vertices),2))
            for axis in range(3):
                uv[axes==axis]=mesh.vertices[axes==axis][:,[(axis+1)%3,(axis+2)%3]]*.63
            rgb = [int(tint[i:i+2],16) for i in (0,2,4)]
            mat = trimesh.visual.material.PBRMaterial(name=tint,baseColorFactor=rgb+[255],
                metallicFactor=.14,roughnessFactor=.84,
                emissiveFactor=[v/420 for v in rgb] if tint in LIGHT else [0,0,0])
            mesh.visual = trimesh.visual.TextureVisuals(material=mat,uv=uv)
            name=("glow_" if tint in LIGHT else "set_")+tint
            scene.add_geometry(mesh,node_name=name,geom_name=name)
            parts[name]="#"+tint
        FOLDER.mkdir(parents=True,exist_ok=True)
        (FOLDER/(stage+".glb")).write_bytes(trimesh.exchange.gltf.export_glb(scene,include_normals=True))
        ordinal, description = metadata or MAPS[stage]
        meta = {"name":description,"kind":"prop","path":resource(stage),"parts":parts,
                "source_view":f"library/refs/portal_2_source/captures/maps/{ordinal}-{source_stage or stage}.jpg"}
        (FOLDER/(stage+".json")).write_text(json.dumps(meta,indent=2)+"\n",encoding="utf-8")


LIGHT = {"83d9e4","d6e5e2","eeae39","c4d7da","ecb65e"}


def panel_court(m, half, back, width, rows, palette, pick):
    # Individually framed slabs turn the room corners and extend into its recessed upper bays.
    for side in (-1,1):
        for j in range(math.ceil((9-back)/width)):
            z=back+(j+.5)*width
            for k in range(rows):
                y=(k+.5)*1.49
                m.box([side*half,y,z],[.11,1.455,width-.045],palette[pick(j,k,side)%len(palette)])
    across=math.ceil(half*2/width)
    step=half*2/across
    for j in range(across):
        for k in range(rows):
            m.box([-half+(j+.5)*step,(k+.5)*1.49,back],[step-.045,1.455,.11],
                  palette[pick(j,k,0)%len(palette)])


def laser_stairs(m):
    charcoal = ("333b40","3e4547","435055","555a58","a6afa2","b9b9a7")
    panel_court(m,6.40,-13.54,2.15,5,charcoal,
                lambda j,k,s: 4+(j+k)%2 if (s==-1 and j in (3,4)) or (s==0 and j==3 and k<3)
                else (j*3+k*7+abs(s))%4)
    for col in range(7):
        for row in range(10):
            x=-5.46+col*1.82
            z=7.55-row*1.65
            tint=(("92998e","828c82","9c9e90") if col<3 or (col==3 and row<4)
                  else ("414b4c","384347","4b5250"))[(row*3+col*5+row//2)%3]
            m.box([x,.009,z],[1.80,.016,1.63],tint)
    # Three native substeps per cantilever maintain Ore's supported walking slope.
    for i in range(8):
        z=-5.98-i*.593
        y=(i+1)*.24
        m.box([3.38,y-.035,z],[2.79,.102,.56],"343f43")
        m.box([3.38,y-.008,z+.271],[2.68,.045,.048],"83d9e4")
        for x in (1.95,4.82):
            m.rod((x,-.18,z+.2),(x,y-.078,z-.17),.081,"768384")
    for x,z in ((-6.22,-7.0),(6.22,-2.4),(6.22,-8.5)):
        m.rod((x,.15,z-1.35),(x-.23*math.copysign(1,x),6.7,z+.95),.13,"6e7978",5)
        m.rod((x,1.02,z+1.45),(x-.22*math.copysign(1,x),5.7,z-1.15),.09,"3c4449",5)
    for i in range(19):
        m.box([.05+i*.17,1.07,-7.42],[.103,.103,.13],"eeae39")
    for i in range(8):
        m.box([3.25,.13+i*.12,-7.42],[.10,.09,.12],"eeae39")
    m.box([1.56,.84,-7.49],[3.46,.66,.14],"3c4748")
    m.box([.0,.58,-7.40],[.77,1.15,.16],"313a3b")
    m.ring((0,.38,-7.13),.235,.34,.14,"687270",(0,0,1))
    m.ring((3.38,3.14,-10.55),.99,1.14,.13,"899491",(0,0,1))
    m.ring((3.38,3.14,-10.63),1.13,1.28,.18,"323d42",(0,0,1))
    m.box([0,7.42,-1.7],[13.07,.12,23.4],"344148")
    for z in (-9.8,-3.3,3.2):
        m.box((0,6.9,z),(12.75,.26,.32),"374247")
        m.box((-4.3,6.73,z),(2.7,.08,.20),"d6e5e2")


def bridge(m):
    colors=("29323a","334149","3c494d","acb4ae","c0c2b6")
    panel_court(m,7.49,-14.05,2.30,5,colors,
                lambda j,k,s: (3+(j+k)%2 if (s==1 and j<6 and k in (1,2)) or
                (s==0 and j in (4,5) and k in (0,1,2)) else (j+k*2)%3))
    for side in (-1,1):
        for iz in range(4):
            z=-.6-iz*1.65
            m.box([side*7.23,-2.88,z],[.20,5.77,1.57],"343f46")
            m.box([side*7.12,-1.07,z],[.08,.09,1.49],"607982")
    for z in (-.02,-6.68):
        m.box([0,-.12,z],[14.5,.24,.21],"a7b5b1")
        for x in (-6,-4,-2,0,2,4,6):
            m.box([x,-2.87,z],[.18,5.18,.17],"414e54")
    # Observation glass occupies the far left of the pit. Behind the mullions
    # are an angled gallery floor, deep recess, lamps and the technician's station.
    m.box([-5.30,2.12,-3.72],[3.94,4.24,.23],"192930")
    m.box([-5.30,2.15,-3.51],[3.75,3.68,.16],"46606a")
    for j in range(6):
        x=-7.10+j*.72
        m.box([x,2.18,-3.35],[.073,3.77,.16],"28363b")
    for y in (.29,1.38,2.94,4.07):
        m.box([-5.30,y,-3.31],[3.87,.082,.17],"354247")
    m.box([-5.30,3.75,-3.37],[3.33,.10,.11],"c4d7da")
    for i in range(10):
        m.box([-7.13,.25+i*.32,-3.27],[.13,.14,.12],"83d9e4")
    # In the reference the red cap is the readable object in front of the glass.
    m.rod((-5.6,.92,2.05),(-5.6,2.02,2.05),.12,"acb4ae",12)
    m.rod((-5.6,2.02,2.05),(-5.6,2.17,2.05),.17,"a3352b",12)
    m.box([-4.9,.93,2.93],[4.14,.07,2.35],"313b3f")
    m.box([-4.9,.90,1.76],[4.23,.12,.12],"697874")
    for x in (-6.7,-5.5,-4.3,-3.1):
        m.rod((x,.06,2.82),(x,.82,1.78),.06,"526167",6)
    for z in (-12,-8,-4,0,4):
        m.box([0,6.86,z],[14.90,.29,.22],"273338")
        for x in (-5,-2,1,4):
            m.rod((x,6.88,z),(x+2.0,7.37,z-2.8),.09,"45545a")
    # Perimeter of the functional near portal face.
    for x in (-.18,2.58):
        m.box([x,1.10,2.12],[.11,2.98,.28],"424c50")
    m.box([1.2,2.37,2.12],[2.85,.12,.28],"424c50")
    m.box([0,7.60,-2.5],[15.2,.15,23.8],"2a373d")
    for j in range(5):
        m.box([4.1+j*.54,.024,-6.99],[.31,.016,.09],"83d9e4")


def propulsion(m):
    green=("667465","4a6059","63716a","69766b","415856")
    for side in (-1,1):
        for j in range(9):
            z=-12.05+j*2.65
            m.box([side*7.06,3.57,z],[.16,7.14,2.6],green[(j+side)%5])
            for rib in range(6):
                m.box([side*6.96,3.54,z-1.10+rib*.43],[.08,6.96,.070],"536258")
            m.box([side*6.91,3.6,z-1.30],[.19,7.2,.19],"303c37")
            for y in (.30,2.95,5.84):
                m.box([side*6.83,y,z-1.32],[.12,.11,.13],"9b9478")
    for j in range(8):
        x=-6.36+j*1.82
        m.box([x,3.52,-13.03],[1.77,7.04,.18],green[(j*3)%5])
        m.box([x-.87,3.48,-12.89],[.105,7.0,.12],"35463f")
    for x,z in ((-5,-7),(-5,-2),(5,-2),(5,-7)):
        m.rod((x-.93,4.85,z),(x+.93,6.93,z),.077,"6f7470",5)
        m.rod((x-.93,6.93,z),(x+.93,4.85,z),.077,"445149",5)
    for z in (-9,-5,-1,3,7):
        m.box([0,6.63,z],[14.2,.35,.22],"4c584e")
        for j in range(10):
            m.box([-6.5+j*1.45,6.86,z-1.6],[.095,.09,3.82],"717b6c")
    # Reinforced strip beyond the functional orange coating and the raised exit arch.
    for j in range(8):
        m.box([3.4,.368,-1.00-j*1.49],[3.21,.024,1.46],
              ("a39874","b5a784","9d9674")[j%3])
    for x in (1.58,5.05):
        m.box([x,1.92,-9.65],[.38,3.17,.72],"353e36")
        m.box([x,1.75,-9.18],[.19,2.85,.16],"788474")
    m.box([3.315,3.40,-9.65],[3.81,.49,.70],"37463e")
    m.box([3.315,3.19,-9.21],[2.85,.10,.12],"ecb65e")
    # Horizontal service rail, feed elbow, ribbed collar, recessed orange outlet.
    x,z=-3.0,2.69
    m.rod((-6.94,4.87,z),(x,4.87,z),.28,"433f35",12)
    for sx in (-6.35,-5.5,-4.63,-3.8):
        m.rod((sx-.07,4.87,z),(sx+.07,4.87,z),.36,"73776a",12)
    m.rod((x,4.94,z),(x,3.96,z),.43,"657064",12)
    for y,r,t in ((4.52,.52,"303b35"),(4.14,.59,"8b8d77"),(3.86,.75,"403b30"),
                  (3.68,.82,"a3783e"),(3.53,.76,"bd8f4a")):
        m.ring([x,y,z],r*.65,r,.16,t)
    m.ring([x,3.43,z],.21,.53,.07,"eb8a29")
    for j in range(8):
        a=math.tau*j/8
        bx,bz=x+.64*math.cos(a),z+.64*math.sin(a)
        m.rod((bx,3.53,bz),(bx,3.70,bz),.070,"3b3f37",6)
    # Globs with irregular spacing join the outlet to the working runway.
    for j,(y,r) in enumerate(((3.29,.115),(2.82,.085),(2.59,.06))):
        m.rod((x+.035*j,y+r,z),(x+.035*j,y-r,z),r,"df8834",8)
    for k in range(9):
        z=2.49+k*.44
        m.box([-3+.12*math.sin(k*2),.027,z],[1.36+.2*math.cos(k*1.7),.018,.49],
              ("ce722b","da8239","ba682d")[k%3])
        m.box([-3.94+.12*math.cos(k),.026,z-.09],[.12,.016,.16],"b17340")
    m.box([0,7.08,-1.6],[14.4,.14,23.2],"454d43")
    for sx,sz in ((-3,2.1),(3.3,-6.15)):
        for dx in (-1.39,1.39):
            m.box([sx+dx,1.36,sz],[.17,3.15,.29],"4a5850")
        m.box([sx,2.89,sz],[2.95,.16,.29],"536256")


def finale(m):
    # The open circular floor is edged by tiers of machinery and individual cage bays.
    cx,cz=.2,-2.25
    for j in range(18):
        a=math.tau*j/18
        x,z=cx+6.36*math.sin(a),cz+8.43*math.cos(a)
        if abs(x-2.95)<1.85 and z<-8.05:
            continue
        yaw=math.atan2(math.sin(a)/6.36,math.cos(a)/8.43)
        nx,nz=math.sin(yaw),math.cos(yaw)
        tx,tz=math.cos(yaw),-math.sin(yaw)
        m.box([x,3.02,z],[2.26,5.98,.21],("242c30","303738","293136")[j%3],yaw)
        for h in (.29,1.28,3.20,4.94):
            m.box([x-nx*.17,h,z-nz*.17],[2.23,.13,.18],"596264",yaw)
        for k in range(6):
            d=-.96+k*.38
            m.box([x+tx*d-nx*.20,2.22,z+tz*d-nz*.20],[.055,1.87,.085],"10191e",yaw)
        p=(x-nx*.24,5.0,z-nz*.24)
        q=(cx+3.25*math.sin(a),7.67,cz+3.25*math.cos(a))
        m.rod(p,q,.14,"505451",8)
        m.rod((x+.27*tx,4.78,z+.27*tz),q,.065,"2e3a3d",6)
        if j%3==0:
            m.box([x-.29*nx,3.72,z-.29*nz],[.52,.08,.09],"83d9e4",yaw)
    for rad,y in ((4.45,6.84),(3.06,7.49),(2.07,7.60)):
        m.ring((cx,y,cz),rad-.12,rad+.09,.17,"454c4d",sides=24)
    lx,lz=-1.2,-3.65
    for y,inner,outer,tint in ((5.89,1.1,1.52,"292e31"),(5.70,.80,1.38,"d6e5e2"),
                                (5.66,.01,.69,"c4d7da")):
        m.ring((lx,y,lz),inner,outer,.12,tint,sides=20)
    for j in range(12):
        a=j*math.tau/12
        m.rod((lx+.15*math.sin(a),5.61,lz+.15*math.cos(a)),
              (lx+1.43*math.sin(a),5.61,lz+1.43*math.cos(a)),.043,"657175",6)
    for x in (-5.45,-5.05,5.65):
        m.rod((x,.30,-7.7),(x,5.2,-7.7),.21,"535953",10)
        for y in (.69,2.44,4.25):
            m.ring([x,y,-7.7],.205,.285,.13,"767972",sides=10)
    # Inlaid segmented steel floor pads surround the central chassis.
    for r in (2.15,4.33):
        m.ring((cx,.022,cz),r-.035,r+.035,.014,"747d7c",sides=24)


def resource(stage):
    return f"res://assets/props/portal2/chamber_architecture/{stage}.glb"


def dress_entry(stage,level,route):
    if stage not in MAPS:
        return
    # Keep the original colliders, functional mesh placements, portal panels,
    # gate and the intact puzzle configuration. The new architecture supplies the envelope.
    level["items"]=[i for i in level["items"] if not i.get("ghost") or
                    "emitter" in i.get("glb","") or i.get("id")]
    colours={
        "sp_a2_laser_stairs":("454e50","30393e","657177"),
        "sp_a2_bridge_intro":("444f52","19272d","516269"),
        "sp_a3_speed_ramp":("5c6358","38493f","68756d"),
        "sp_a4_finale4":("50595a","1b2328","333d43"),
    }
    floor,wall,sky=colours[stage]
    for i in level["items"]:
        if i.get("s") and not i.get("ghost") and "relay_surface" not in i:
            i["c"]="#"+(wall if i["s"][1]>2 else floor)
    level["sky"]="#"+sky
    level["items"].append({"glb":resource(stage),"p":[0,0,0],"ghost":1})
    level["ambient"]={"sp_a2_laser_stairs":"#989e9e","sp_a2_bridge_intro":"#a0aaab",
                      "sp_a3_speed_ramp":"#b0ac9c","sp_a4_finale4":"#828e94"}[stage]
    if stage=="sp_a2_laser_stairs":
        # The reflector still closes the same beam circuit. The exit bank climbs
        # right of the receiver, with smaller collision increments for walking.
        level["items"]=[i for i in level["items"] if i.get("s") != [2.8,.36,.25]]
        for i in level["items"]:
            if i.get("s") and i["s"][0]==12.6 and i["p"][2]<-10:
                i["p"][1]=1.92-.18
        for j in range(24):
            level["items"].append({"p":[3.38,(j+1)*.08-.18,-5.75-j*.199],
                                   "s":[2.81,.36,.20],"c":"#3b4446"})
        level["goal"][:2]=[3.38,1.92]
        route["goal"][:2]=[3.38,1.92]
        level["relay"]["door"]["p"][:2]=[3.38,3.16]
        level["start"]=[.25,0,5.90]
        level["relay"]["cube"]["p"]=[-2.25,.34,1.47]
        level["relay"].setdefault("appearance",{})["palette"]={"door_body":"#3d4a49","door_closed":"#63a7a3"}
        for sequence in (route["actions"],level["relay"]["guide"]):
            sequence[1:3]=[{"walk":[-2.25,0,2.91]},{"use":True,"aim":[-2.25,.34,1.47]}]
            sequence[-3:]=[{"walk":[3.38,0,-5.36]},{"walk":[3.38,1.92,-10.5]},
                           {"walk":list(level["goal"])}]
    elif stage=="sp_a2_bridge_intro":
        level["start"]=[-4.28,.96,3.70]
        level["items"].append({"p":[-4.9,.45,3.06],"s":[4.16,.90,2.63],"c":"#333e42"})
        level["relay"]["yaw"]=-22
        level["relay"]["emitter"]["p"][2]=.75
        for i in level["items"]:
            if (i.get("relay_surface") and i["p"][0]>6) or "field_emitter" in i.get("glb",""):
                i["p"][2]=.75
        for sequence in (route["actions"],level["relay"]["guide"]):
            for action in sequence:
                if action.get("shoot")==0:
                    action["aim"][2]=.75
    elif stage=="sp_a3_speed_ramp":
        level["start"]=[2.05,0,8.35]
        level["relay"]["yaw"]=13
        for item in level["items"]:
            if "relay_surface" in item:
                item["c"]="#a4aaa0"
    elif stage=="sp_a4_finale4":
        level["start"]=[0,0,4.92]
        level["facility_core_at"]=[.35,1.92,-3.9]
        level["facility_core_scale"]=1.12
        level["relay"]["yaw"]=3
        level["relay"].setdefault("appearance",{})["palette"]={"door_body":"#343e40","door_closed":"#657d82"}


if __name__ == "__main__":
    for stage,build in zip(MAPS,(laser_stairs,bridge,propulsion,finale)):
        mesh=SetMesh()
        build(mesh)
        mesh.save(stage)
