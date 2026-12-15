"""Rig the two test robots against the assembly, front and side gameplay views."""

import json
from math import cos, sin, tau
from pathlib import Path
import struct

import numpy as np
from PIL import Image
import trimesh


ROOT = Path(__file__).resolve().parents[2]


def build(name):
    tall = name == "pbody"
    target = ROOT/"assets/actors/portal2"/name
    target.mkdir(parents=True,exist_ok=True)
    scene = trimesh.Scene()
    pos = {"world": np.zeros(3)}
    palette = {}
    bone, ceramic, metal, iron = "e3dfcc","bab9ae","5b5d5b","2a3036"
    optic = "ef982c" if tall else "40b5ed"

    def pivot(node,parent,world):
        pos[node] = np.array(world)
        scene.graph.update(frame_to=node,frame_from=parent,
                           matrix=trimesh.transformations.translation_matrix(pos[node]-pos[parent]))
    def part(node,parent,mesh,colour):
        mesh.apply_translation(-pos[parent])
        rgb = [int(colour[j:j+2],16) for j in (0,2,4)]
        mesh.visual = trimesh.visual.TextureVisuals(material=trimesh.visual.material.PBRMaterial(
            name=colour,baseColorFactor=rgb+[255],metallicFactor=.18,roughnessFactor=.54))
        scene.add_geometry(mesh,node_name=node,geom_name=node,parent_node_name=parent)
        palette[node] = "#"+colour
    def oval(node,parent,center,radii,colour):
        mesh = trimesh.creation.icosphere(subdivisions=2)
        mesh.apply_scale(radii)
        mesh.apply_translation(center)
        part(node,parent,mesh,colour)
    def rod(node,parent,a,b,r,colour,n=10):
        mesh = trimesh.creation.cylinder(radius=r,sections=n,segment=[a,b])
        part(node,parent,mesh,colour)
    def bar(node,parent,a,b,r,colour):
        rod(node,parent,a,b,r,colour,7)

    hip = 1.03 if tall else .82
    center = 1.48 if tall else 1.14
    rx,ry,rz = (.255,.52,.235) if tall else (.405,.395,.36)
    pivot("hips","world",[0,hip,0])
    pivot("torso","hips",[0,center,0])
    oval("inner_frame","torso",[0,center,0],[rx,ry,rz],iron)
    for side,sign in (("L",1),("R",-1)):
        plate=trimesh.creation.icosphere(subdivisions=2)
        plate.apply_scale([rx*.43,ry*1.05,rz*.98])
        plate.apply_transform(trimesh.transformations.rotation_matrix(sign*.13,[0,0,1]))
        plate.apply_translation([sign*rx*.65,center+.014,0])
        part("side_plate_"+side,"torso",plate,bone)
        for i in range(3):
            yy = center+ry*(-.48+.43*i)
            rod("shell_bolt_"+side+str(i),"torso",[sign*(rx-.004),yy,0],
                [sign*(rx+.019),yy,0],.021,metal)
    oval("back_shell","torso",[0,center+.015,-rz*.65],[rx*.82,ry*.87,rz*.48],ceramic)
    pivot("head","torso",[0,center+.06,rz*.35])
    oval("visor","head",[0,center+.05,rz*.8],[rx*.68,ry*(.37 if tall else .66),.085],metal)
    rad = .115 if tall else .163
    for label,z,d,r,colour in (("optic_mount",rz*.82,.08,rad*1.15,iron),("lens_rim",rz*.82+.08,.019,rad,ceramic),
                               ("lens_gasket",rz*.82+.100,.012,rad*.84,iron),("glow_iris",rz*.82+.114,.014,rad*.68,optic),
                               ("glow_pupil",rz*.82+.131,.009,rad*.29,"bfe6eb" if not tall else "ffdf9a")):
        rod(label,"head",[0,center+.06,z],[0,center+.06,z+d],r,colour,24)
    for i in range(6):
        a = i*tau/6
        x,y=cos(a)*rad*.94,center+.06+sin(a)*rad*.94
        rod("lens_screw_"+str(i),"head",[x,y,rz*.82+.096],[x,y,rz*.82+.104],.012,iron)
    rod("antenna","torso",[rx*.42,center+ry*.82,-.07],[rx*.54,center+ry+.19,-.10],.012,iron)
    oval("antenna_tip","torso",[rx*.54,center+ry+.19,-.10],[.019,.026,.019],optic)
    for side,s in (("L",1),("R",-1)):
        hip_pos=[s*(rx*.69),hip,0]
        knee=np.array([s*(.255 if tall else .36),hip*.50,.12])
        heel=np.array([knee[0]+s*.015,.15,-.07])
        leg,shin,foot="thigh_"+side,"shin_"+side,"foot_"+side
        pivot(leg,"hips",hip_pos)
        pivot(shin,leg,knee)
        pivot(foot,shin,heel)
        oval("hip_bearing_"+side,leg,hip_pos,[.105,.092,.105],metal)
        rod("femur_"+side,leg,hip_pos,knee,.055,iron)
        for j,offset in enumerate((-.045,.045)):
            rod("thigh_rod_"+side+str(j),leg,np.array(hip_pos)+[offset,0,-.056],knee+[offset,0,-.05],.023,metal)
        oval("knee_cap_"+side,shin,knee,[.08,.097,.09],ceramic)
        rod("shin_piston_"+side,shin,knee,heel,.052,iron)
        mid=(knee*.70+heel*.30)
        oval("shin_plate_"+side,shin,mid+[0,0,.028],[.076,hip*.15,.072],bone)
        rod("ankle_hose_"+side,shin,knee+[s*.045,0,-.035],heel+[s*.045,0,-.08],.025,metal)
        oval("heel_bearing_"+side,foot,heel,[.063,.059,.067],iron)
        for j,offset in enumerate((-.046,.046)):
            oval("claw_"+side+str(j),foot,heel+[offset,-.095,.10],[.040,.043,.170],iron)
        shoulder=np.array([s*(rx+.09),center+ry*.36,0])
        elbow=shoulder+[s*.105,-(.32 if tall else .215),-.045]
        wrist=elbow+[s*.045,-.15,.185]
        arm,fore,hand="uparm_"+side,"forearm_"+side,"hand_"+side
        pivot(arm,"torso",shoulder)
        pivot(fore,arm,elbow)
        pivot(hand,fore,wrist)
        oval("shoulder_cap_"+side,arm,shoulder,[.092,.105,.092],ceramic)
        rod("upper_arm_rod_"+side,arm,shoulder,elbow,.045,iron)
        rod("upper_arm_hose_"+side,arm,shoulder+[0,0,-.05],elbow+[0,0,-.05],.021,metal)
        oval("elbow_bearing_"+side,fore,elbow,[.058,.06,.062],metal)
        rod("forearm_rod_"+side,fore,elbow,wrist,.044,iron)
        oval("forearm_plate_"+side,fore,(elbow+wrist)/2+[s*.04,0,0],[.043,.090,.060],bone)
        oval("grip_"+side,hand,wrist,[.048,.043,.061],iron)
        if side=="R":
            oval("projector_shell",hand,wrist+[0,.035,.16],[.090,.082,.183],bone)
            rod("projector_tube",hand,wrist+[0,.032,.20],wrist+[0,.032,.42],.057,iron)
            for j,(dx,dy) in enumerate(((-.05,.02),(.05,.02),(0,-.05))):
                bar("projector_prong_"+str(j),hand,wrist+[dx,.032+dy,.32],wrist+[dx*1.45,.032+dy*1.45,.47],.013,metal)

    # Ore's actor rig reads translation/rotation/scale properties for animated pivots.
    blob = trimesh.exchange.gltf.export_glb(scene)
    oldlen = struct.unpack_from("<I",blob,12)[0]
    document = json.loads(blob[20:20+oldlen])
    for node in document["nodes"]:
        if "matrix" in node:
            matrix = np.array(node.pop("matrix")).reshape(4,4).T
            if not np.allclose(matrix[:3,:3],np.eye(3)):
                raise ValueError(f"Non-translational bind pose at {node['name']}")
            node["translation"] = matrix[:3,3].tolist()
    chunk = json.dumps(document,separators=(",",":")).encode()
    chunk += b" "*(-len(chunk)%4)
    binary = blob[20+oldlen:]
    (target/(name+".glb")).write_bytes(struct.pack("<4sII",b"glTF",2,20+len(chunk)+len(binary))+
                                       struct.pack("<I4s",len(chunk),b"JSON")+chunk+binary)
    grey = target/"paint.png"
    Image.new("RGB",(2,2),(137,137,137)).save(grey)
    base = "res://"+target.relative_to(ROOT).as_posix()+"/"
    (target/(name+".json")).write_text(json.dumps({"kind":"actor","name":"P-body" if tall else "Atlas",
        "rig":"humanoid","path":base+name+".glb","texture":base+"paint.png","parts":palette},
        indent=2)+"\n",encoding="utf-8")


if __name__=="__main__":
    for robot in ("atlas","pbody"):
        build(robot)
