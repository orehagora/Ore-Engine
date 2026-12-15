"""Build the dry wheat around the surface lift as one double-sided field mesh."""

from math import cos, sin, tau
from pathlib import Path
import random
import json
import struct

import numpy as np


def build_wheat(directory: Path):
    path = directory / "surface_wheat.glb"
    directory.mkdir(parents=True,exist_ok=True)
    metadata = path.with_suffix(".json")
    if path.exists() and metadata.is_file() and json.loads(metadata.read_text(encoding="utf-8")).get("parts"):
        return path
    rng = random.Random(2007)
    points, faces, colours = [], [], []
    def triangle(a,b,c,colour):
        index = len(points)
        points.extend([a,b,c])
        faces.extend([(index,index+1,index+2),(index+2,index+1,index)])
        colours.extend([colour,colour])
    stems = [(134,103,53,255),(163,127,62,255),(184,148,75,255)]
    grains = [(185,141,65,255),(207,166,83,255),(229,195,112,255),(173,128,58,255)]
    for _ in range(2300):
        x,z = rng.uniform(-17,17),rng.uniform(-22,3)
        if abs(x-.18*sin(.48*z)) < 1.2 and z > -6:
            continue
        h,a = rng.uniform(.54,1.00),rng.uniform(0,tau)
        dx,dz = .08*cos(a),.08*sin(a)
        w = .012
        triangle((x-w,0,z),(x+w,0,z),(x+dx,h,z+dz),rng.choice(stems))
        triangle((x,.30*h,z),(x+2.2*dx,.62*h,z+2.2*dz),(x+.03,.54*h,z),rng.choice(stems))
        for j in range(5):
            k = -1 if j % 2 else 1
            y = h+.035*j
            # Grain and slender awn share a base, with ears alternating around the rachis.
            base = (x+dx,y,z+dz)
            tip = (x+dx+.044*k,y+.075,z+dz+.017*k)
            triangle(base,(x+dx+.032*k,y+.022,z+dz-.017*k),tip,rng.choice(grains))
            triangle(tip,(tip[0]+.009,tip[1]-.010,tip[2]),(tip[0]+.026*k,tip[1]+.10,tip[2]),rng.choice(grains))
    positions = np.asarray(points,dtype="<f4")
    binary = bytearray()
    views, accessors = [], []
    def store(values,kind,target,component,extra=None):
        binary.extend(b"\0"*(-len(binary)%4))
        start = len(binary)
        binary.extend(values.tobytes())
        views.append({"buffer":0,"byteOffset":start,"byteLength":len(binary)-start,"target":target})
        accessors.append({"bufferView":len(views)-1,"type":kind,"componentType":component,
                          "count":len(values),**(extra or {})})
        return len(accessors)-1
    meshes, nodes, materials, palette = [], [], [], {}
    for colour in stems+grains:
        indices = np.asarray([i for face,c in zip(faces,colours) if c==colour for i in face],dtype="<u4")
        used,compact = np.unique(indices,return_inverse=True)
        verts = positions[used]
        pts = store(verts,"VEC3",34962,5126,{"min":verts.min(axis=0).tolist(),"max":verts.max(axis=0).tolist()})
        norms = store(np.tile(np.asarray([0,.92,.4],dtype="<f4"),(len(verts),1)),"VEC3",34962,5126)
        ref = store(compact.astype("<u4"),"SCALAR",34963,5125)
        tint = "".join(f"{c:02x}" for c in colour[:3])
        name = "wheat_"+tint
        palette[name] = "#"+tint
        nodes.append({"name":name,"mesh":len(meshes)})
        meshes.append({"primitives":[{"attributes":{"POSITION":pts,"NORMAL":norms},"indices":ref,"material":len(materials)}]})
        materials.append({"name":name,
                          "pbrMetallicRoughness":{"baseColorFactor":[(c/255)**2.2 for c in colour[:3]]+[1],
                                                 "metallicFactor":0,"roughnessFactor":1}})
    doc = {"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":list(range(len(nodes)))}],"nodes":nodes,
           "meshes":meshes,"materials":materials,"buffers":[{"byteLength":len(binary)}],
           "bufferViews":views,"accessors":accessors}
    metadata = json.dumps(doc,separators=(",",":")).encode()
    metadata += b" "*(-len(metadata)%4)
    directory.mkdir(parents=True,exist_ok=True)
    path.write_bytes(struct.pack("<4sII",b"glTF",2,28+len(metadata)+len(binary))+
                     struct.pack("<I4s",len(metadata),b"JSON")+metadata+
                     struct.pack("<I4s",len(binary),b"BIN\0")+binary)
    path.with_suffix(".json").write_text(json.dumps({"name":"Surface wheat field","kind":"prop",
        "path":"res://assets/props/portal2/surface_wheat/surface_wheat.glb",
        "describe":"Dry stands of wheat around the surface lift, with an open path for the cube.",
        "parts":palette},indent=2)+"\n",encoding="utf-8")
    return path
