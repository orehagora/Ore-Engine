"""Local Modeller-authored profiles and pixel-mapped Ore webcam GLBs. Run in local-ai's venv."""
import json
import math
from pathlib import Path
import re
import subprocess
import sys

from filelock import FileLock
import numpy as np
from PIL import Image, ImageOps
import requests
import trimesh as tm

from contour_mesh import reference_map
from model_prop import API, FLAGS, OUTPUT, ROOT, run_worker, worker_environment


def author(brief, reference):
    parts = brief["parts"]
    if not 1 <= len(parts) <= 32 or any(not re.fullmatch(r"[\w -]{1,60}", key) for key in parts):
        raise ValueError("Invalid part list")
    with Image.open(reference) as image:
        for part in parts.values():
            l,t,r,b = map(round, part["box"])
            l,t,r,b = max(0,l), max(0,t), min(image.width,r), min(image.height,b)
            if r <= l or b <= t:
                raise ValueError("Empty material patch")
            part["box"] = [l,t,r,b]
            part["rgb"] = image.convert("RGB").crop(part["box"]).resize((1,1)).getpixel((0,0))
    prompt = """Model all these named Ore parts from the measured image bounds, RGB samples and map.
For each give 15 integers in three consecutive groups of five, sampled from top to bottom
(chair edge to camera edge for horizontal surfaces). First five are silhouette half-widths
as percentages of the bounding half-width, next five are front relief depths and last five
are rear depths as percentages of available depth. Use 5 to 100. Trace distinctive tapers,
brims, shoulders and curved contours. Keep flat surfaces broad and even. Infer hidden backs.
L and R are anatomical. Use the correction notes where applicable.
""" + json.dumps(brief, ensure_ascii=False) + "\n" + reference_map(reference)
    profile = dict(type="array", minItems=15, maxItems=15, items=dict(type="integer", minimum=5, maximum=100))
    schema = dict(type="object", properties=dict.fromkeys(parts,profile), required=list(parts), additionalProperties=False)
    OUTPUT.mkdir(exist_ok=True,parents=True)
    with FileLock(str(OUTPUT/"local-model.lock"), timeout=1800), requests.Session() as session:
        session.trust_env = False
        try:
            session.get(API+"/api/v1/models", timeout=5).raise_for_status()
        except requests.ConnectionError:
            subprocess.run([str(Path.home()/".lmstudio/bin/lms.exe"), "server","start","--port","1234"],
                           timeout=90, check=True, env=worker_environment(), creationflags=FLAGS)
        profiles = run_worker(session,"local_modeller",[dict(role="user",content=prompt)],
                              dict(type="json_schema",json_schema=dict(name="webcam",strict=True,schema=schema)))
    for name,part in parts.items():
        values = profiles[name]
        if len(values)!=15 or any(type(n) != int or not 1 <= n <= 150 for n in values):
            raise ValueError("Invalid Local Modeller profile: "+name)
        part["profile"] = values
    return brief

class Model:
    def __init__(self, parts, source):
        self.parts = parts
        self.scene = tm.Scene()
        self.joints = {"world":np.zeros(3)}
        self.mapping = {}
        self.atlas = Image.new("RGB",(1024,1024))
        self.solid = self.atlas.copy()
        self.material = tm.visual.material.PBRMaterial(baseColorTexture=self.atlas,doubleSided=True)
        for i, part in enumerate(parts.values()):
            patch = source.crop(part["box"])
            patch.thumbnail((164,164),Image.Resampling.LANCZOS)
            x,y = (i%6)*170+3,(i//6)*170+3
            padded = np.pad(np.asarray(patch),((3,3),(3,3),(0,0)),mode="edge")
            self.atlas.paste(Image.fromarray(padded),(x-3,y-3))
            self.solid.paste(tuple(part["rgb"]),(x-3,y-3,x+patch.width+3,y+patch.height+3))
            part["atlas"] = [x,y,patch.width,patch.height]

    def part(self, key, center, size, parent="world", joint=None, *, name=None,
             horizontal=False, flat=False, angle=0, patch=(0,0,1,1), yaw=0):
        """Loft front and rear contours. Joint translations remain local for Ore IK."""
        name = name or key
        part = self.parts[key]
        x,y,w,h = part["atlas"]
        a,b,c,d = patch
        widths,front,back = np.clip(np.reshape(part["profile"],(3,5))/100,.05,1)
        widths /= widths.max()
        origin = np.array(center if joint is None else joint)
        vertices,faces,uv = [],[],[]
        # Front fan across the measured image. Hidden return uses the interior material.
        ring = [(-1,1),(-.6,1),(0,1),(.6,1),(1,1),(.65,-1),(0,-1),(-.65,-1)]
        for i,(width,f,r) in enumerate(zip(widths,front,back)):
            t = i/4
            if flat:
                width = .98+.02*width
            for u,side in ring:
                relief = (f if side>0 else -r) * (1-u*u)**.46
                if flat:
                    relief = side*(.98+.02*abs(relief))
                vx,vy,vz = u*width*size[0]/2,(.5-t)*size[1],relief*size[2]/2
                if horizontal:
                    vy,vz = vz,-vy
                vx,vy = vx*math.cos(angle)-vy*math.sin(angle),vx*math.sin(angle)+vy*math.cos(angle)
                vx,vz = vx*math.cos(yaw)+vz*math.sin(yaw),vz*math.cos(yaw)-vx*math.sin(yaw)
                vertices.append(np.array(center)+[vx,vy,vz]-origin)
                s = .5+u*width*.5 if side>0 else .5+u*.12
                uv.append([(x+.5+(a+(c-a)*s)*(w-1))/1024,1-(y+.5+(b+(d-b)*t)*(h-1))/1024])
        n = len(ring)
        for row in range(4):
            for j in range(n):
                k,l = row*n+j,row*n+(j+1)%n
                faces.extend([[k,k+n,l],[l,k+n,l+n]])
        for j in range(1,n-1):
            faces.extend([[0,j+1,j],[4*n,4*n+j,4*n+j+1]])
        mesh = tm.Trimesh(vertices,faces,process=False,visual=tm.visual.TextureVisuals(uv=uv,material=self.material))
        self.scene.add_geometry(mesh,node_name=name,geom_name=name,parent_node_name=parent,
                                transform=tm.transformations.translation_matrix(origin-self.joints[parent]))
        self.joints[name] = origin
        self.mapping[name] = dict(source=key,center=center,size=size,parent=parent,joint=origin.tolist(),patch=patch,
                                  horizontal=horizontal,flat=flat,angle=angle,yaw=yaw)

    def actor(self):
        l,t,r,b = self.parts["head"]["box"]
        scale = .30/(b-t)
        width = min(.42,max(.2,(r-l)*scale))
        a,top,c,bottom = self.parts["torso"]["box"]
        shoulders = min(.64,max(.36,(c-a)*scale))
        self.part("hips",[0,.89,0],[.39,.23,.27],"world",[0,.88,0])
        self.part("torso",[0,1.18,0],[shoulders,.56,.36],"hips",[0,.96,0])
        self.part("neck",[0,1.46,0],[width*.57,.19,.18],"torso",[0,1.42,0])
        self.part("head",[0,1.62,.015],[width,.30,.34],"neck",[0,1.49,.015])
        for side,sign in [("_L",1),("_R",-1)]:
            x = sign*(shoulders*.5+.022)
            for key,parent,px,py,cy,size in [
                ("uparm","torso",x,1.36,1.20,[.175,.4,.21]),
                ("forearm","uparm"+side,x,1.035,.88,[.15,.36,.18]),
                ("hand","forearm"+side,x,.73,.66,[.115,.19,.14]),
                ("thigh","hips",.108*sign,.88,.69,[.204,.46,.26]),
                ("shin","thigh"+side,.108*sign,.49,.31,[.168,.43,.19]),
                ("foot","shin"+side,.108*sign,.112,.078,[.184,.15,.31])]:
                self.part(key+side,[px,cy,.044 if key=="foot" else 0],size,parent,[px,py,0])
        for i,(key,part) in enumerate(self.parts.items()):
            if key in self.joints:
                continue
            parent = "torso" if part.get("parent")=="torso" else "head"
            left,up,right,down = part["box"]
            x0,y0,x1,y1 = self.parts[parent]["box"]
            sx,sy = (.30/(y1-y0),scale) if parent=="head" else (shoulders/(c-a),.56/(bottom-top))
            cx = (left+right-x0-x1)*sx*.5
            cy = (1.62 if parent=="head" else 1.18)+(y0+y1-up-down)*sy*.5
            self.part(key,[cx,cy,.15+i*.001],[(right-left)*sx,(down-up)*sy,.088],parent)
        return dict(tints={},swap={})

    def room(self, image_size):
        # Ore seat and IK target space. +Z points away from the chair.
        eye = np.array([.13,1.5,1.81])
        sn,cs = math.sin(.275),math.cos(.275)
        w,h = image_size
        focal = h/2/math.tan(math.radians(43/2))

        def point(x,y,z):
            v = (h/2-y)/focal
            ray = np.array([(x-w/2)/focal,-sn+v*cs,-cs-v*sn])
            return eye+ray*((z-eye[2])/ray[2])

        def landmark(key,z,depth):
            x,y,u,v = self.parts[key]["box"]
            a,b = point(x,y,z),point(u,v,z)
            self.part(key,((a+b)/2).tolist(),[abs(b[0]-a[0]),abs(b[1]-a[1]),depth])

        self.part("wall",[0,1.65,-3.35],[7,4,.12],flat=True)
        self.part("floor",[0,-.055,-.65],[7,6,.11],flat=True,horizontal=True)
        for sign,key in [(-1,"left_wall"),(1,"right_wall")]:
            self.part(key,[sign*2.1,1.65,-1],[5.2,4,.11],yaw=sign*math.pi/2,flat=True)
        self.part("chair",[0,1.03,-.24],[.57,1.12,.135])
        self.part("seat",[0,.47,0],[.56,.54,.1],horizontal=True)
        for i in range(4):
            self.part("seat",[.21*(-1)**i,.23,.2*(-1)**(i//2)],[.056,.48,.056],name=f"leg_{i}")
        self.part("desk",[0,.71,.91],[2.65,1.12,.06],horizontal=True,flat=True)
        # Camera sees the spacebar along the upper edge and numpad on its left.
        self.part("keyboard",[.16,.753,.60],[.68,.235,.026],horizontal=True,flat=True)
        for row in range(6):
            for col in range(21):
                if row==0 and 11<=col<17:
                    continue
                span = 7 if row==0 and col==10 else 1
                self.part("keyboard",[.16+(col+span/2-10.5)*.031,.771,.60+(row-2.5)*.036],
                          [.031*span-.003,.032,.012],name=f"key_{row}_{col}",horizontal=True,flat=True,
                          patch=(col/21,row/6,(col+span)/21,(row+1)/6))
        self.part("mouse",[-.305,.768,.544],[.103,.164,.063],horizontal=True)
        self.part("mouse",[-.305,.749,.78],[.006,.34,.008],horizontal=True,name="wire",patch=(.48,.9,.52,1))
        landmark("microphone",.68,.08)
        end = np.array(self.mapping["microphone"]["center"])
        start = np.array([math.copysign(.56,end[0]),.74,.68])
        elbow = start+[0,.46,0]
        for i,(a,b) in enumerate([(start,elbow),(elbow,end)]):
            dx,dy,_ = b-a
            self.part("boom",((a+b)/2).tolist(),[.027,float(np.linalg.norm(b-a)),.03],
                      angle=-math.atan2(dx,dy),name="boom_"+str(i))
        for i,key in enumerate(self.parts):
            if key not in self.joints and key!="boom":
                landmark(key,-2.75+.045*i,.22)
        return dict(cam=dict(p=eye.tolist(),look=(eye+[0,-sn,-cs]).tolist(),fov=43),
                    sky="#78b4e8",ambient="#bdbdbd",sun=[-40,-35],look_screen=[.13,1.24,1.81],
                    seat=[0,0,0],keyboard=[.188,.76,.475],mouse=[-.302,.753,.446])

    def export(self,folder,actor):
        def translate(tree):
            for node in tree["nodes"]:
                if "matrix" in node:
                    node["translation"] = node.pop("matrix")[12:15]
        for name,texture in [("solid",self.solid),("model",self.atlas)]:
            self.material.baseColorTexture = texture
            (folder/(name+".glb")).write_bytes(tm.exchange.gltf.export_glb(self.scene,tree_postprocessor=translate))
        self.atlas.save(folder/"atlas.png")
        path = "res://"+(folder/"model.glb").relative_to(ROOT).as_posix()
        meta = dict(name=folder.name,kind="actor" if actor else "prop",path=path,
                    parts={key:"#bcbcbc" for key in self.mapping},triangles=int(self.scene.triangles.shape[0]))
        if actor:
            meta.update(rig="humanoid",height=1.805)
        for name in ["model","solid"]:
            (folder/(name+".json")).write_text(json.dumps(dict(meta,path=path.replace("/model.glb","/"+name+".glb"))),encoding="utf8")
        return path


def export(data, reference, folder):
    with Image.open(reference) as source:
        model = Model(data["parts"],source.convert("RGB"))
        actor = data["area"]=="streamer"
        record = model.actor() if actor else model.room(source.size)
    path = model.export(folder,actor)
    if actor:
        record["actor"] = path
    else:
        record["items"] = [dict(glb=path,p=[0,0,0],scale=1,yaw=0,c={})]
    data.update(mapping=model.mapping,inferred="Rear and occluded surfaces use corresponding interior material pixels.")
    (folder/"source.json").write_text(json.dumps(data,indent=2),encoding="utf8")
    (folder/"preset.json").write_text(json.dumps(record),encoding="utf8")


if __name__ == "__main__":
    reference, folder = map(Path,sys.argv[1:])
    data = json.loads((folder/"brief.json").read_text(encoding="utf8"))
    export(author(data,reference),reference,folder)
