# Shared donor for the p_* hair parts: s_balding's body and bare head (no hair), so a p_* build models ONLY its hair.
# A p_* actor is never picked as a body (its sidecar has no body tags); compose() takes its `hair` part by hair_tags.
# Helpers: cone() = a tapering 5-6 sided spike or lock rooted inside the hair, tube() = any tapering tube under `hair`.
import sys, os, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, hidden_leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector

SKIN, TOP, TROUS, BOOT = '#d09a74', '#4a4a50', '#3a3a42', '#3a2a20'


def donor(name, woman=False, first=False):
    """first=True: the first body p_spiky was painted on (full legs, 8-sided torso); keep it so its paint layout holds."""
    K = Kit(name, out(name), tex=(256, 128), tri_budget=(700, 1000))
    n = 8 if first else 6
    hips = K.part('hips', None, (0, 0, .93), uv='tube', color=TROUS)
    hips.tube([((0, 0, .81), .13, .1), ((0, 0, .89), .17, .12), ((0, 0, .98), .165, .12)], n=n, sq=.85, caps=(False, False))
    torso = K.part('torso', 'hips', (0, 0, .98), uv='frontback', color=TOP)
    torso.tube([((0, -.01, .89), .18, .13), ((0, -.012, .925), .18, .13), ((0, -.03, 1.06), .19, .14),
                ((0, -.02, 1.22), .205, .14), ((0, .004, 1.36), .2, .12), ((0, .012, 1.43), .11, .08)], n=n, sq=.9, caps=(False, False))
    neck = K.part('neck', 'torso', (0, .005, 1.42), uv='tube', color=SKIN)
    neck.tube([((0, .01, 1.4), .055, .055), ((0, 0, 1.5), .052, .054)], n=6, caps=(False, False))
    K.head('neck', (0, -.045, 1.49), .235, style='real', jaw=1.0 if woman else 1.1, width=.235 * .74, woman=woman, ears=False, color=SKIN)
    if first:
        leg(K, .095, .92, .5, .1, (.085, .09), (.065, .07), (.068, .074), (.056, .06), TROUS, TROUS, BOOT, foot=(.05, .054, .24))
    else:
        hidden_leg(K, .095, .92, .5, .1, .08, TROUS, BOOT)  # the donor's legs are never seen: cheap, so the hair gets the triangles
    arm(K, (.2, .012, 1.39), (.262, .02, 1.11), (.274, .008, .89), (.044, .056), (.062, .066), (.056, .06), (.044, .048),
        TOP, TOP, SKIN, cuff=(.048, .052), hand=1.1)
    # a cheap mitten hand (same part, so painted layouts hold): the triangles go to the hair and its scalp cap
    hd = K.parts['hand_L']; hd.verts, hd.faces, hd._key = [], [], {}; W = Vector((.274, .008, .89))
    hd.tube([(tuple(W + Vector((0, 0, .01))), .019, .028), (tuple(W + Vector((0, -.006, -.07))), .019, .045),
             (tuple(W + Vector((0, -.01, -.13))), .012, .03)], n=4, caps=(True, True))
    mirror_limbs(K)
    return K


def centre(K):
    return Vector(K._hp['c'])


def cone(K, name, yaw, h, length, r, sweep=(0, 0, 0), n=5, bend=.5, inset=.015, flat=1.0, rings=(1, .62)):
    """A tapering spike/lock under `hair`: rooted `inset` metres inside the hair surface at (yaw, h), pointing
    outwards from the head centre, the tip moved by sweep (x left, y back, z up, metres); bend 0..1 = how much of the
    sweep the middle ring already has (a curve, not a straight cone). r = base radius; rings = radius multipliers."""
    c = centre(K)
    root = Vector(K.hair_point(yaw, h, -inset))
    d = (root - c).normalized()
    tip = root + d * length + Vector(sweep)
    pts = [root]
    for i, k in enumerate(rings[1:], 1):
        t = i / len(rings)
        pts.append(root + d * length * t + Vector(sweep) * (t * bend + t * t * (1 - bend)))
    pts.append(tip)
    radii = [r * k for k in rings] + [0]
    p = K.part(name, 'hair', tuple(root), uv='tube', color=K.parts['hair'].color, share='hair')
    p.tube([(tuple(q), rr, rr * flat) for q, rr in zip(pts, radii)], n=n, caps=(True, False))
    return p


def tube(K, name, path, n=6, share='hair', caps=(True, False), uv='tube'):
    """Any tapering tube under `hair`: path = [((x, y, z), half width, half depth), ...] root first."""
    p = K.part(name, 'hair', tuple(path[0][0]), uv=uv, color=K.parts['hair'].color, share=share)
    p.tube(path, n=n, caps=caps)
    return p


# the standard low hairline the scalp cap reaches: (degrees from the front, height 0 chin .. 1 crown)
HAIRLINE = ((0, .68), (35, .66), (60, .58), (90, .47), (130, .4), (180, .24))


def scalp(K, line=HAIRLINE, off=.014):
    """Under-layer every hair donor gets: a close cap in the hair's colour over the skull down to a standard low
    hairline (forehead .68, temples .58, above the ears .47, nape .24), parented to the hair, so on any other head it
    covers whatever hairline that head had painted or the skull the kit cut away under its old hair. Limits: it is
    fitted to the donor's skull, so a recipient whose skull is much rounder can push through it near the crown; it never
    covers the ears or below the nape; a receding or bald-top style passes its own (higher) line."""
    surf = K._hp['surf']

    def h(yaw):
        d = abs(((yaw + 180) % 360) - 180)
        for (d0, v0), (d1, v1) in zip(line, line[1:]):
            if d <= d1: return v0 + (v1 - v0) * (d - d0) / (d1 - d0)
        return line[-1][1]
    yaws = range(0, 360, 36)
    rings = [[Vector(surf(math.pi - math.radians(y), h(y) + (1 - h(y)) * k / 4, off, 0)) for y in yaws] for k in range(4)]
    p = K.part('hair_scalp', 'hair', tuple(K._hp['c']), uv='tube', color=K.parts['hair'].color, share='hair')
    p.loft(rings + [[Vector(surf(0, 1.0, off, 0))]], caps=(False, False), rect=(.3, .4, .7, .6))  # mid-tone strands only: its own rows caught the highlight and read as a pale band
    return p


def finish(K, yaw=14, line=HAIRLINE):
    if 'hair' in K.parts and line: scalp(K, line)
    relaxed_pose(K, head=(2, 3, 8), arm_out=8, elbow=(12, 22))
    K.face_yaw = yaw
    K.finish(render=not os.environ.get('S_NORENDER'))
