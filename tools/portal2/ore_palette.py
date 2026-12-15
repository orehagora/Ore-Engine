"""Store the painted GLB node colours used by Ore's prop renderer."""

import json
import struct


def register_palette(path):
    sidecar = path.with_suffix(".json")
    metadata = json.loads(sidecar.read_text(encoding="utf-8"))
    if metadata.get("parts"):
        return
    with path.open("rb") as stream:
        header = stream.read(20)
        document = json.loads(stream.read(struct.unpack_from("<I",header,12)[0]))
    parts = {}
    for node in document["nodes"]:
        if "mesh" not in node:
            continue
        primitive = document["meshes"][node["mesh"]]["primitives"][0]
        mat = document["materials"][primitive["material"]]
        rgb = mat["pbrMetallicRoughness"]["baseColorFactor"][:3]
        parts[node["name"]] = "#" + "".join(f"{round(c*255):02x}" for c in rgb)
    metadata["parts"] = parts
    sidecar.write_text(json.dumps(metadata,indent=2)+"\n", encoding="utf-8")
