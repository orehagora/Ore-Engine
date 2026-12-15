"""Shared animation clips for every humanoid actor (ps1kit part names), written as assets/anims/base.json.
python tools/make_anims.py
These are hand-written cycles so the games move today. A Mixamo clip of the same name (made by
tools/blender/mixamo_to_clip.py into assets/anims/<name>.json) replaces the one here: the game loads base.json first.
Space: Godot (Y up, the character faces +Z, its left is +X). Rest pose = unposed kit build (limbs hang down).
Angles in degrees. Hanging limb: x<0 swings it forward, z>0 moves it to the character's left. Torso/head: x>0 leans
forward, y>0 turns left. Knee bends with shin x>0, elbow with forearm x<0."""
import json, math, os
FPS = 30
S, C, PI2 = math.sin, math.cos, math.tau


def quat(x=0, y=0, z=0):
    """Rotation about z, then x, then y (degrees) -> [x, y, z, w]."""
    def q(ax, deg):
        h = math.radians(deg) / 2
        v = [0, 0, 0, C(h)]
        v[ax] = S(h)
        return v

    def mul(a, b):
        ax, ay, az, aw = a
        bx, by, bz, bw = b
        return [aw * bx + ax * bw + ay * bz - az * by, aw * by - ax * bz + ay * bw + az * bx,
                aw * bz + ax * by - ay * bx + az * bw, aw * bw - ax * bx - ay * by - az * bz]
    return [round(v, 4) for v in mul(q(1, y), mul(q(0, x), q(2, z)))]


def clip(seconds, loop, pose):
    """pose(p), p in 0..1 -> {part: (x, y, z) degrees, 'pos': (x, y, z) hip offset in hip heights}."""
    n = max(2, round(seconds * FPS))
    rot, pos = {}, []
    for f in range(n):
        d = pose(f / n if loop else f / (n - 1))
        pos.append([round(v, 4) for v in d.pop("pos", (0, 0, 0))])
        for part, e in d.items():
            rot.setdefault(part, []).append(quat(*e))
    return {"loop": loop, "frames": n, "rot": rot, "hips_pos": pos}


def sides(d, name, left, right):
    d[name + "_L"], d[name + "_R"] = left, right


def idle(p):
    a = S(PI2 * p)
    d = {"torso": (1.5 * a, 0, 0), "head": (-1.5 * a, 4 * S(PI2 * p + 1), 0), "pos": (0, .004 * a, 0)}
    sides(d, "uparm", (2 * a, 0, 7 + a), (2 * a, 0, -7 - a))
    sides(d, "forearm", (-12, 0, 0), (-12, 0, 0))
    return d


def gait(stride, knee, arm, elbow, lean, bob):
    def pose(p):
        a, c = S(PI2 * p), C(PI2 * p)
        d = {"hips": (0, -5 * a, 0), "torso": (lean, 9 * a, 0), "head": (-lean * .6, -4 * a, 0),
             "pos": (0, bob * C(2 * PI2 * p) - bob, 0)}
        sides(d, "thigh", (-stride * a, 0, 0), (stride * a, 0, 0))
        sides(d, "shin", (knee * max(0, c) + 6, 0, 0), (knee * max(0, -c) + 6, 0, 0))
        sides(d, "foot", (-12 * max(0, a), 0, 0), (-12 * max(0, -a), 0, 0))
        sides(d, "uparm", (arm * a, 0, 6), (-arm * a, 0, -6))
        sides(d, "forearm", (-elbow - 12 * max(0, -a), 0, 0), (-elbow - 12 * max(0, a), 0, 0))
        return d
    return pose


def jump(p):
    d = {"torso": (8, 0, 0)}
    sides(d, "thigh", (-45, 0, 0), (-20, 0, 0))
    sides(d, "shin", (70, 0, 0), (45, 0, 0))
    sides(d, "uparm", (-40, 0, 35), (-40, 0, -35))
    sides(d, "forearm", (-40, 0, 0), (-40, 0, 0))
    return d


def sit(p):
    a = S(PI2 * p)
    d = {"torso": (4 + a, 0, 0), "head": (-2, 0, 0), "pos": (0, .003 * a, 0)}
    sides(d, "thigh", (-86, 0, 4), (-86, 0, -4))
    sides(d, "shin", (84, 0, 0), (84, 0, 0))
    sides(d, "uparm", (-28, 0, 8), (-28, 0, -8))
    sides(d, "forearm", (-62, 0, 0), (-62, 0, 0))
    return d


def cheer(p):
    a = abs(S(PI2 * p))
    d = {"torso": (-6, 0, 0), "head": (-10, 0, 0), "pos": (0, .06 * a, 0)}
    sides(d, "uparm", (0, 0, 150 + 15 * a), (0, 0, -150 - 15 * a))
    sides(d, "forearm", (-25, 0, 0), (-25, 0, 0))
    sides(d, "thigh", (-10 * (1 - a), 0, 0), (-10 * (1 - a), 0, 0))
    sides(d, "shin", (20 * (1 - a), 0, 0), (20 * (1 - a), 0, 0))
    return d


def attack(p):
    s = S(math.pi * p)
    d = {"torso": (10 * s, -35 + 70 * p, 0)}
    sides(d, "uparm", (10, 0, 10), (-110 + 150 * p, 0, -20))
    sides(d, "forearm", (-30, 0, 0), (-70 * (1 - p), 0, 0))
    return d


def hit(p):
    s = S(math.pi * p)
    d = {"torso": (-18 * s, 0, 0), "head": (-14 * s, 0, 0), "pos": (0, 0, -.03 * s)}
    sides(d, "uparm", (0, 0, 30 * s + 7), (0, 0, -30 * s - 7))
    return d


def die(p):
    e = min(1, p * 1.4) ** 2
    d = {"hips": (-88 * e, 0, 0), "head": (15 * e, 0, 0), "pos": (0, -.82 * e, -.3 * e)}
    sides(d, "uparm", (0, 0, 7 + 60 * e), (0, 0, -7 - 60 * e))
    sides(d, "thigh", (-8 * e, 0, 6 * e), (-8 * e, 0, -6 * e))
    return d


def wave(p):
    a = S(PI2 * p * 2)
    d = {"head": (0, 6, 4)}
    sides(d, "uparm", (0, 0, 7), (0, 0, -140))
    sides(d, "forearm", (-20, 0, 0), (0, 0, -25 * a - 20))
    return d


clips = {"idle": clip(2.4, True, idle), "walk": clip(.95, True, gait(27, 48, 20, 14, 3, .012)),
         "run": clip(.62, True, gait(44, 85, 42, 70, 12, .035)), "jump": clip(.2, False, jump), "sit": clip(2.6, True, sit),
         "cheer": clip(.7, True, cheer), "attack": clip(.38, False, attack), "hit": clip(.3, False, hit),
         "die": clip(.9, False, die), "wave": clip(1.2, True, wave)}
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets", "anims", "base.json")
os.makedirs(os.path.dirname(out), exist_ok=True)
json.dump({"fps": FPS, "clips": clips}, open(out, "w"), separators=(",", ":"))
print("wrote", len(clips), "clips:", ", ".join(clips), os.path.getsize(out) // 1024, "KB")
