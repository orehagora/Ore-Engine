"""Build editable GLBs from authored polygon contours returned by a local text model."""
import base64
import hashlib
import json
import re
import time
from pathlib import Path
import numpy as np
import requests
import trimesh

import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from roles import role

SYSTEM = """Design a standalone low-poly PS1 mesh using custom contours and cross-sections.
Reply with one JSON object {"parts":[...]} and no explanation. Each part has:
name (string), color (six-digit hex), axis ("y","z" or "x"), outline (ordered list of [u,v] points forming a convex polygon), rings (ordered list of [depth, scaleU, scaleV, offsetU, offsetV]), copies (list of [x,y,z] translations, usually [[0,0,0]]). For each ring u and v are scaled then offset. For axis y, u=x,v=z; axis z, u=x,v=y; axis x, u=y,v=z. Corresponding points on consecutive rings are connected. Ends capped by default; set cap_start or cap_end false for open ends. Y is UP, +Z faces viewer, X horizontal. Use actual numeric literals for all numbers. Use sensible scale, distinct part names, clean silhouettes, no ground or staging. Design all outlines yourself. Color and name each part. Return compact JSON."""
URL = (role("local_modeller_url") or "http://127.0.0.1:1234") + "/v1"

def vector(size):
    return {"type":"array", "items":{"type":"number"}, "minItems":size, "maxItems":size}

def items(schema, minimum, maximum):
    return {"type":"array", "items":schema, "minItems":minimum, "maxItems":maximum}

FIELDS = {
    "name":{"type":"string"}, "color":{"type":"string","pattern":"^[0-9a-fA-F]{6}$"},
    "axis":{"type":"string","enum":["x","y","z"]}, "outline":items(vector(2),3,32),
    "rings":items(vector(5),2,20), "copies":items(vector(3),1,32),
    "cap_start":{"type":"boolean"}, "cap_end":{"type":"boolean"}
}
PART = {"type":"object","properties":FIELDS,"required":list(FIELDS),"additionalProperties":False}
FORMAT = {"type":"json_schema","json_schema":{"name":"mesh","strict":True,"schema":{
    "type":"object","properties":{"parts":items(PART,1,40)},"required":["parts"],"additionalProperties":False}}}

def parse_reply(reply):
    body = reply.removeprefix("```json").removeprefix("```").removesuffix("```").strip()
    # Preserve quoted strings when stripping trailing model annotations.
    body = re.sub(r'"(?:\\.|[^"\\])*"|//[^\n]*', lambda m: "" if m[0].startswith("//") else m[0], body)
    return json.loads(body)

def reference_map(path):
    """Encode the actual reference pixels for text-only models as a compact indexed color map."""
    from PIL import Image
    with Image.open(path) as source:
        small = source.convert("RGBA")
        small.thumbnail((24, 24), Image.Resampling.LANCZOS)
    indexed = small.convert("RGB").quantize(colors=8)
    palette = indexed.getpalette()
    colors = ", ".join(f"{i}={bytes(palette[i*3:i*3+3]).hex()}" for i in range(8))
    rows = ["".join("." if small.getpixel((x,y))[3] < 96 else str(indexed.getpixel((x,y)))
                    for x in range(small.width)) for y in range(small.height)]
    return "Original reference crop, sampled top to bottom. Dot is transparent. RGB palette: " + colors + "\n" + "\n".join(rows)


def generate(task, folder, model="blenderllm", reference=None, brief="", budget=0):
    folder = Path(folder)
    folder.mkdir(parents=True, exist_ok=True)
    started = time.monotonic()
    instructions = task
    if budget:
        instructions += f"\nUse at most {budget} triangles across the whole asset. Prioritize silhouette and major parts."
    content = instructions
    if reference:
        pixels = reference.read_bytes()
        mime = "image/png" if reference.suffix.lower() == ".png" else "image/jpeg"
        url = "data:" + mime + ";base64," + base64.b64encode(pixels).decode("ascii")
        content = [{"type":"text","text":instructions},{"type":"image_url","image_url":{"url":url}}]
    messages = [{"role":"system","content":brief+"\n"+SYSTEM},{"role":"user","content":content}]
    for attempt in range(2):
        response = requests.post(URL+"/chat/completions", json={"model":model,"messages":messages,
            "response_format":FORMAT,"temperature":0,"seed":42,"max_tokens":3600}, timeout=900)
        response.raise_for_status()
        reply = response.json()["choices"][0]["message"]["content"].strip()
        (folder/f"reply-{attempt+1}.txt").write_text(reply,"utf-8")
        try:
            spec=parse_reply(reply)
            scene=build(spec)
            count = sum(len(mesh.faces) for mesh in scene.geometry.values())
            if budget and count > budget and attempt == 0:
                scene.export(folder/"first-pass.glb")
                messages.extend([{"role":"assistant","content":reply},{"role":"user","content":
                    f"Your mesh has {count} triangles. Reduce it to at most {budget}, keeping its silhouette. Return the complete corrected model."}])
                continue
            break
        except (KeyError, TypeError, ValueError, IndexError) as error:
            if attempt: raise
            messages.extend([{"role":"assistant","content":reply},{"role":"user","content":f"Correct the JSON to match the schema. Error: {error}"}])
    path=folder/"model.glb"
    scene.export(path)
    loaded=trimesh.load(path,force="scene")
    tri=sum(len(m.faces) for m in loaded.geometry.values())
    (folder/"mesh.json").write_text(json.dumps(spec,indent=2),"utf-8")
    (folder/"run.json").write_text(json.dumps(dict(model=model,task=task,triangles=tri,
        seconds=round(time.monotonic()-started,1),attempts=attempt+1, budget=budget,
        within_budget=not budget or tri<=budget, reference=str(reference) if reference else None,
        image_sha256=hashlib.sha256(pixels).hexdigest() if reference else None,
        brief_sha256=hashlib.sha256(brief.encode()).hexdigest() if brief else None),indent=2),"utf-8")
    return str(path)

def build(spec):
    scene=trimesh.Scene()
    for part in spec["parts"]:
        outline=np.asarray(part["outline"],dtype=float)
        if outline.ndim!=2 or outline.shape[1]!=2 or not 3<=len(outline)<=128:
            raise ValueError("outline must be 3 to 128 two-dimensional points")
        rings=part["rings"]
        if not 1<=len(rings)<=128: raise ValueError("need 1 to 128 rings")
        vertices=[]
        for ring in rings:
            if isinstance(ring, dict):
                ring = [ring[key] for key in ("depth", "scaleU", "scaleV", "offsetU", "offsetV")]
            depth,su,sv,du,dv = ring
            u,v=(outline*[su,sv]+[du,dv]).T
            d=np.full(len(u),depth)
            vertices.extend(np.column_stack({"x":(d,u,v),"y":(u,d,v),"z":(u,v,d)}[part["axis"]]))
        n=len(outline)
        faces=[]
        for k in range(len(rings)-1):
            for i in range(n):
                a=k*n+i; b=k*n+(i+1)%n
                faces.extend([[a,b,b+n],[a,b+n,a+n]])
        for first,cap in [(True,"cap_start"),(False,"cap_end")]:
            if first and len(rings)==1: continue
            if part.get(cap,True):
                j=0 if first else n*(len(rings)-1)
                for i in range(1,n-1):
                    faces.append([j,j+i+1,j+i] if first else [j,j+i,j+i+1])
        color=bytes.fromhex(part["color"].lstrip("#"))
        if len(color)!=3: raise ValueError("color must have 6 hex digits")
        for i,offset in enumerate(part.get("copies",[[0,0,0]])):
            coords=np.asarray(vertices)+np.asarray(offset,dtype=float).reshape(3)
            if not np.isfinite(coords).all(): raise ValueError("non-finite coordinates")
            mesh=trimesh.Trimesh(coords,faces,process=False)
            mesh.fix_normals()
            mesh.visual.face_colors=[*color,255]
            name=f"{part['name']}_{i+1}"
            scene.add_geometry(mesh,geom_name=name,node_name=name)
    if not scene.geometry: raise ValueError("empty assembly")
    return scene
