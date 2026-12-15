"""Turns Mixamo animations into clips every kit humanoid can play (same format as assets/anims/base.json).

Put Mixamo downloads (FBX, "Without Skin", 30 fps, "In Place" ticked for walks and runs) in assets/anims/mixamo_fbx/,
named after the clip they replace or add (walk.fbx, run.fbx, idle.fbx, jump.fbx, sit.fbx, ...). Then:
    blender -b --factory-startup --python tools/blender/mixamo_to_clip.py
Each becomes assets/anims/<name>.json, which the game loads over the hand-written clip of the same name.
Bulk: add "-- all" to convert assets/anims/mixamo_fbx_all/ (tools/mixamo_all.py) into assets/anims/mixamo/<clip>.json,
skipping clips already converted; the game reads those on first play. A pack's files become <pack>_<file>.

NOT YET RUN AGAINST A REAL MIXAMO FILE (there were none on this PC on 24 Nov 2026): check the first clip in the
game and correct FIX below if a limb turns the wrong way.

How: the Mixamo rest pose is a T-pose; ours is limbs hanging down. For each frame, the world rotation of a Mixamo
bone relative to its T-pose is applied to our part, after first turning our hanging arm up into the T-pose (FIX)."""
import bpy, glob, json, math, os, sys
from mathutils import Quaternion

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MAP = {"hips": "Hips", "torso": "Spine2", "neck": "Neck", "head": "Head",
       "uparm_L": "LeftArm", "forearm_L": "LeftForeArm", "hand_L": "LeftHand",
       "uparm_R": "RightArm", "forearm_R": "RightForeArm", "hand_R": "RightHand",
       "thigh_L": "LeftUpLeg", "shin_L": "LeftLeg", "foot_L": "LeftFoot",
       "thigh_R": "RightUpLeg", "shin_R": "RightLeg", "foot_R": "RightFoot"}
PARENT = {"torso": "hips", "neck": "torso", "head": "neck", "uparm_L": "torso", "forearm_L": "uparm_L", "hand_L": "forearm_L",
          "uparm_R": "torso", "forearm_R": "uparm_R", "hand_R": "forearm_R", "thigh_L": "hips", "shin_L": "thigh_L",
          "foot_L": "shin_L", "thigh_R": "hips", "shin_R": "thigh_R", "foot_R": "shin_R"}
# Blender space (Z up, the character faces -Y, its left is +X): turn a hanging arm (pointing -Z) out to the T-pose.
FIX = {p: Quaternion((0, 1, 0), math.radians(-90 if p.endswith("_L") else 90))
       for p in MAP if p.split("_")[0] in ("uparm", "forearm", "hand")}
ONE_SHOT = ("attack", "hit", "die")  # "jump" is a mid-air loop (Mixamo "Falling Idle")


def to_godot(q):  # Blender (x, y, z) -> Godot (x, z, -y)
    return [round(v, 4) for v in (q.x, q.z, -q.y, q.w)]


BULK = "all" in sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else False
SRC = os.path.join(ROOT, "assets", "anims", "mixamo_fbx_all" if BULK else "mixamo_fbx")
OUT = os.path.join(ROOT, "assets", "anims", "mixamo" if BULK else "")
os.makedirs(OUT, exist_ok=True)


def convert(path, name):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.import_scene.fbx(filepath=path)
    arm = next(o for o in bpy.data.objects if o.type == "ARMATURE")
    bone = lambda n: next(b for b in arm.pose.bones if b.name.split(":")[-1] == n)
    rest = {p: (arm.matrix_world @ bone(b).bone.matrix_local).to_quaternion() for p, b in MAP.items()}
    hip_rest = (arm.matrix_world @ bone("Hips").bone.matrix_local).to_translation()
    f0, f1 = (int(v) for v in arm.animation_data.action.frame_range)
    rot, pos = {p: [] for p in MAP}, []
    for f in range(f0, f1 + 1):
        bpy.context.scene.frame_set(f)
        world = {}
        for p, b in MAP.items():
            now = (arm.matrix_world @ bone(b).matrix).to_quaternion()
            world[p] = (now @ rest[p].inverted()) @ FIX.get(p, Quaternion())
        for p in MAP:
            rot[p].append(to_godot(world[PARENT[p]].inverted() @ world[p] if p in PARENT else world[p]))
        rise = ((arm.matrix_world @ bone("Hips").matrix).to_translation() - hip_rest).z / hip_rest.z
        pos.append([0, round(rise, 4), 0])  # height only: clips play in place, the game moves the body
    # Named clips keep the list; a bulk clip loops when its last frame comes back to its first (every part within 20 deg).
    loop = name not in ONE_SHOT if not BULK else all(
        Quaternion((a[3], a[0], a[1], a[2])).rotation_difference(Quaternion((b[3], b[0], b[1], b[2]))).angle < math.radians(20)
        for qs in rot.values() for a, b in [(qs[0], qs[-1])])
    data = {"fps": bpy.context.scene.render.fps,
            "clips": {name: {"loop": loop, "frames": len(pos), "rot": rot, "hips_pos": pos}}}
    json.dump(data, open(os.path.join(OUT, name + ".json"), "w"), separators=(",", ":"))
    print("MIXAMO clip", name, len(pos), "frames", "loop" if loop else "once")


for path in sorted(glob.glob(os.path.join(SRC, "**", "*.fbx"), recursive=True)):
    rel = os.path.relpath(os.path.splitext(path)[0], SRC)
    name = rel.lower().replace(os.sep, "_")
    if BULK and os.path.exists(os.path.join(OUT, name + ".json")) and os.path.getmtime(os.path.join(OUT, name + ".json")) > os.path.getmtime(path):
        continue
    try:
        convert(path, name)
    except Exception as e:  # one odd file must not stop a run of thousands
        print("MIXAMO FAILED", name, e)
