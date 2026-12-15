"""Turns ps1kit characters into game actors: unposed .glb + a colour-neutral texture + per-part default tints.
python tools/make_actors.py [--grey] [name ...]   (names of ps1kit build scripts without 'build_'; default: the list below)
  --grey: no Blender, only redo the colour-neutral texture and sidecar from the last export in assets/_build/actors.
Texture rule: each part's island is divided by that part's average colour (in linear light) and times SCALE, so the
sheet is near-grey and 'tint x texture x 1/SCALE' (ps1_actor.gd "gain") gives back the original; any other tint
recolours the part and keeps its shading. The mouth frames are divided by the head's colour, since the head draws them."""
import json, os, shutil, struct, subprocess, sys
import numpy as np
from PIL import Image
from local_paths import local_path
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
KIT = local_path("PS1KIT_DIR", "ps1kit")
DEFAULT = ["t33_radio", "cadet", "t35_garage", "t34_library", "t34_signal", "t33_fisher", "t32_nurse", "t32_guard", "t29_sharp",
           "t30_mech", "t30_bard", "t28_student", "t28_foreman", "t27_courier", "t27_merc", "t26_conductor", "t25_florist",
           "t24_doctor", "t23_instructor", "t3_captain", "t3_lizard", "t2_minotaur"]
SCALE = .25  # 0.5 clipped 8% of all pixels (faces 15-25%: the square mouth patch); 0.25 clips ~1% (highlights)
GREY_ONLY = "--grey" in sys.argv
HUMANOID = ["hips", "torso", "head", "uparm_L", "forearm_L", "uparm_R", "forearm_R", "thigh_L", "shin_L", "thigh_R", "shin_R"]

def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): return np.where(c <= .0031308, c * 12.92, 1.055 * np.clip(c, 0, 1) ** (1 / 2.4) - .055)

def glb_nodes(path):
    f = open(path, "rb"); f.read(12); n = struct.unpack("<I", f.read(4))[0]; f.read(4)
    return json.loads(f.read(n))["nodes"]

for name in [a for a in sys.argv[1:] if a != "--grey"] or DEFAULT:
    out = os.path.join(ROOT, "assets", "_build", "actors", name)
    dst = os.path.join(ROOT, "assets", "actors", name)
    os.makedirs(out, exist_ok=True); os.makedirs(dst, exist_ok=True)
    build = os.path.join(ROOT, "tools", "blender", "actors", "build_%s.py" % name)   # this project's own characters first
    if not os.path.exists(build): build = os.path.join(KIT, "builds", "build_%s.py" % name)
    glb = os.path.join(out, name + ".glb")
    if not GREY_ONLY:
        for f in ("texture.png", "islands.json"):                      # the kit keeps the painted layout when both are there
            if os.path.exists(os.path.join(KIT, "out", name, f)): shutil.copy(os.path.join(KIT, "out", name, f), out)
        r = subprocess.run([r"blender", "-b", "--factory-startup", "--python", os.path.join(ROOT, "tools", "blender", "export_actor.py"),
                            "--", build, out], capture_output=True, text=True)
        if not os.path.exists(glb) or "layout kept" not in r.stdout:
            print("FAILED", name, r.stdout[-300:], r.stderr[-300:]); continue
    elif not os.path.exists(glb):
        print("FAILED", name, "no earlier export in", out); continue
    isl = json.load(open(os.path.join(out, "islands.json")))
    img = lin(np.asarray(Image.open(os.path.join(out, "texture.png")).convert("RGB"), dtype=np.float64) / 255)
    grey, parts, means = img.copy(), {}, {}
    old = os.path.join(dst, name + ".json")
    keep = json.load(open(old)) if os.path.exists(old) else {}
    LUM = np.array([.2126, .7152, .0722])
    for i in isl["islands"]:
        x, y, w, h = [int(v) for v in i["rect"]]
        mean = img[y:y + h, x:x + w].reshape(-1, 3).mean(0).clip(.01, 1) if not i.get("shares") else None
        if mean is None: continue
        if i["part"] in keep.get("lift", []):  # paint over 4x its mean (a pink mouth on a near-black head) would clip: lift the tint instead
            px = [img[y:y + h, x:x + w]] + ([img[fy:fy + fh, fx:fx + fw] for fx, fy, fw, fh in isl["mouth_anim"]["frames"].values()] if i["part"] == "head" and isl.get("mouth_anim") else [])
            mean = np.maximum(mean, np.concatenate([p.reshape(-1, 3) for p in px]).max(0) * SCALE)
        if i["part"] in keep.get("neutral", []):  # one garment painted in two colours (maroon cape, white trim): brightness only, so any tint takes it all
            grey[y:y + h, x:x + w] = (img[y:y + h, x:x + w] @ LUM / (mean @ LUM))[..., None] * SCALE
        else:
            grey[y:y + h, x:x + w] = img[y:y + h, x:x + w] / mean * SCALE
        parts[i["part"]], means[i["part"]] = "#%02x%02x%02x" % tuple(int(round(v * 255)) for v in srgb(mean)), mean
    if isl.get("mouth_anim") and "head" in means:  # the frames sit in their own "mouth" island but are drawn on the head
        for fx, fy, fw, fh in isl["mouth_anim"]["frames"].values():
            grey[fy:fy + fh, fx:fx + fw] = img[fy:fy + fh, fx:fx + fw] / means["head"] * SCALE
    for i in isl["islands"]:
        if i.get("shares"): parts[i["part"]] = parts.get(i["shares"], "#808080")
    Image.fromarray((srgb(grey) * 255).round().clip(0, 255).astype(np.uint8)).save(os.path.join(dst, name + "_grey.png"))
    shutil.copy(glb, dst)
    nodes = {n.get("name"): n for n in glb_nodes(glb)}
    stats = json.load(open(os.path.join(out, "stats.json")))
    side = {"name": name, "kind": "actor", "path": "res://assets/actors/%s/%s.glb" % (name, name),
            "texture": "res://assets/actors/%s/%s_grey.png" % (name, name), "size_px": isl["texture"],
            "describe": keep.get("describe", ""), "tags": keep.get("tags", []),
            "rig": "humanoid" if all(p in nodes for p in HUMANOID) else "rigid_parts",
            "height": stats.get("height"), "triangles": stats.get("tris", stats.get("triangles")),
            "mouth": isl.get("mouth_anim"), "parts": parts}
    side.update({k: keep[k] for k in ("hair_tags", "hat_tags", "face_tags", "face_needs", "glasses_tags", "acc_tags", "skin", "neutral", "lift", "outline", "persona", "seat_lift", "score", "made_for") if k in keep})
    json.dump(side, open(old, "w"), indent="\t")
    print("ok", name, side["rig"], len(parts), "parts", flush=True)
