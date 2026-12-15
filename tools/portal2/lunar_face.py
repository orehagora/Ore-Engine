"""Build the cratered face visible through the final breach, facing down into the room."""

import math
import json
import struct
from pathlib import Path


def build(directory: Path):
    path = directory / "lunar_face.glb"
    if path.exists():
        return
    directory.mkdir(parents=True, exist_ok=True)
    vertices = []
    faces = []
    colours = []

    def disk(x, y, z, rx, rz, colour, segments):
        centre = len(vertices)
        vertices.append([x,y,z])
        for i in range(segments):
            angle=2*math.pi*i/segments
            vertices.append([x+rx*math.cos(angle),y,z+rz*math.sin(angle)])
            faces.append([centre,centre+i+1,centre+(i+1)%segments+1])
            colours.append([*colour,255])

    disk(0,0,0,3.15,3.15,(213,211,191),34)
    for x,z,r in [(-1.25,.66,.72),(-.8,1.38,.54),(-.3,1.82,.28),(.9,.85,.56),
                  (1.55,.34,.33),(.53,-1.45,.28),(-1.4,-1.1,.34),(1.32,-1.18,.41),
                  (.3,-.15,.18),(-.68,-1.89,.21),(-2.28,.22,.16)]:
        disk(x,-.015,z,r,r*.78,(135,139,132),10)
        disk(x+.03,-.022,z+.035,r*.69,r*.52,(157,156,146),9)
    points = [vertices[i] for face in faces for i in face]
    positions = b"".join(struct.pack("<3f", *point) for point in points)
    normals = struct.pack("<3f",0,-1,0)*len(points)
    rgba = b"".join(bytes(c)*3 for c in colours)
    binary = positions + normals + rgba
    bounds = [[fn(p[axis] for p in points) for axis in range(3)] for fn in (min,max)]
    scene = {
        "asset":{"version":"2.0"}, "scene":0, "scenes":[{"nodes":[0]}],
        "nodes":[{"mesh":0}], "meshes":[{"primitives":[{"attributes":{"POSITION":0,"NORMAL":1,"COLOR_0":2}}]}],
        "buffers":[{"byteLength":len(binary)}],
        "bufferViews":[{"buffer":0,"byteOffset":offset,"byteLength":size,"target":34962}
                       for offset,size in [(0,len(positions)),(len(positions),len(normals)),(len(positions)+len(normals),len(rgba))]],
        "accessors":[{"bufferView":0,"componentType":5126,"count":len(points),"type":"VEC3","min":bounds[0],"max":bounds[1]},
                     {"bufferView":1,"componentType":5126,"count":len(points),"type":"VEC3"},
                     {"bufferView":2,"componentType":5121,"count":len(points),"type":"VEC4","normalized":True}]
    }
    metadata=json.dumps(scene,separators=(",",":")).encode("utf-8")
    metadata+=b" "*(-len(metadata)%4)
    path.write_bytes(struct.pack("<4sII",b"glTF",2,28+len(metadata)+len(binary))+
                     struct.pack("<I4s",len(metadata),b"JSON")+metadata+
                     struct.pack("<I4s",len(binary),b"BIN\0")+binary)
