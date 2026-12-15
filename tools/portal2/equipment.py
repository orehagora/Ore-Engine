"""Mount the modeled device and bind its two indicator lenses to native portal state."""

import json
from pathlib import Path
import struct


ROOT = Path(__file__).resolve().parents[2]
ASSETS = ROOT / "assets/props/portal2"


def make_held_asset(name):
    folder = ASSETS / name
    source = (folder / (name + ".glb")).read_bytes()
    metadata_size = struct.unpack_from("<I", source, 12)[0]
    doc = json.loads(source[20:20+metadata_size])
    binary = bytearray(source[28+metadata_size:28+metadata_size+doc["buffers"][0]["byteLength"]])
    normals = ((0,1,0),(0,-1,0),(1,0,0),(-1,0,0),(0,0,1),(0,0,-1))
    corners = ((0,1,5,4),(2,6,7,3),(1,3,7,5),(0,4,6,2),(4,5,7,6),(0,2,3,1))

    def accessor(triples):
        binary.extend(bytes(-len(binary)%4))
        start = len(binary)
        for vector in triples:
            binary.extend(struct.pack("<3f",*vector))
        view = len(doc["bufferViews"])
        doc["bufferViews"].append({"buffer":0,"byteOffset":start,"byteLength":len(binary)-start,"target":34962})
        doc["accessors"].append({"bufferView":view,"byteOffset":0,"componentType":5126,
                                 "count":len(triples),"type":"VEC3",
                                 "min":[min(p[i] for p in triples) for i in range(3)],
                                 "max":[max(p[i] for p in triples) for i in range(3)]})
        return len(doc["accessors"])-1

    # The meshes come from the generated prop pack. Add only the two raised
    # lenses on the back of the casing, where the player can read them in hand.
    material = len(doc["materials"])
    doc["materials"].append({"name":"indicator_glass","doubleSided":True,
                             "pbrMetallicRoughness":{"baseColorFactor":[1,1,1,1],"metallicFactor":0,"roughnessFactor":.32}})
    for node_name, x in (("left_channel",.057),("right_channel",-.057)):
        verts = [(x+dx,.42+dy,-.345+dz) for dz in (-.07,.07) for dy in (.02,-.02) for dx in (-.031,.031)]
        positions, directions = [], []
        for normal,face in zip(normals,corners):
            for i in (0,1,2,0,2,3):
                positions.append(verts[face[i]])
                directions.append(normal)
        attribute = {"POSITION":accessor(positions),"NORMAL":accessor(directions)}
        mesh = len(doc["meshes"])
        doc["meshes"].append({"primitives":[{"attributes":attribute,"material":material}]})
        doc["scenes"][doc.get("scene",0)]["nodes"].append(len(doc["nodes"]))
        doc["nodes"].append({"mesh":mesh,"name":node_name})
    # The world prop is a metre long. Compress it to the camera's authored
    # first-person scale; its pickup and collision dimensions stay in world units.
    positions={p["attributes"]["POSITION"] for mesh in doc["meshes"] for p in mesh["primitives"]}
    for index in positions:
        entry=doc["accessors"][index]
        view=doc["bufferViews"][entry["bufferView"]]
        base=view.get("byteOffset",0)+entry.get("byteOffset",0)
        for i in range(entry["count"]):
            at=base+i*view.get("byteStride",12)
            coords=struct.unpack_from("<3f",binary,at)
            struct.pack_into("<3f",binary,at,*(x*.63 for x in coords))
        for bound in ("min","max"):
            entry[bound]=[v*.63 for v in entry[bound]]
    doc["buffers"][0]["byteLength"] = len(binary)
    metadata = json.dumps(doc,separators=(",",":")).encode("utf-8")
    metadata += b" "*(-len(metadata)%4)
    binary.extend(bytes(-len(binary)%4))
    output=(struct.pack("<4sII",b"glTF",2,28+len(metadata)+len(binary))
            +struct.pack("<I4s",len(metadata),b"JSON")+metadata
            +struct.pack("<I4s",len(binary),b"BIN\0")+binary)
    dest=folder/(name+"_held.glb")
    if not dest.exists() or dest.read_bytes()!=output:
        dest.write_bytes(output)
    sidecar=json.loads((folder/(name+".json")).read_text(encoding="utf-8"))
    sidecar.update(name=name+"_held",path="res://"+dest.relative_to(ROOT).as_posix(),
                   size=[v*.63 for v in sidecar["size"]],triangles=sidecar["triangles"]+24)
    sidecar["parts"].update(left_channel="#308cce", right_channel="#e99328")
    # Ore applies a fixed gain to viewmodel materials. Keep the raised shell
    # plates, stripe and dark barrel distinct at full-screen gameplay exposure.
    sidecar["parts"].update({"finish_d8ccb8":"#aca699","finish_b8a893":"#827c70",
                             "finish_363644":"#292b32","finish_e9a43a":"#b67b32"})
    dest.with_suffix(".json").write_text(json.dumps(sidecar,indent=2)+"\n",encoding="utf-8")


def equip_projector(relay):
    if relay.get("projector_channels")==1:
        relay["single_channel_hint"] = "Place blue on a marked panel. Orange is fixed."
    if relay.get("projector") is False or relay.get("projector_channels")==0:
        return
    name = "field_instrument_blue" if relay.get("projector_channels")==1 else "field_instrument_amber"
    appearance=relay.setdefault("appearance",{})
    appearance["projector_model"]=f"res://assets/props/portal2/{name}/{name}_held.glb"
    appearance["projector_mount"]={"view_offset":[.32,-.405,-.72],"view_yaw_deg":208,
                                   "channels":[{"nodes":["left_channel"]},{"nodes":["right_channel"]}]}
    appearance.setdefault("palette",{}).update(channel_a="#38a9ec",channel_b="#f4a153")


if __name__=="__main__":
    for variant in ("field_instrument_blue","field_instrument_amber"):
        make_held_asset(variant)
