# Shared plain body for the p_* part donors (one new hat or head each, everything else plain), FF8 class.
# The donor is never picked as a body (sidecar "tags" stay empty); only its hat / head / glasses are taken by compose.
# Proportions as s_knight: ~1.80 to the crown, chin (0, -.045, 1.535), head .24.
import os, sys, math
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose  # noqa: F401
from mathutils import Vector  # noqa: F401
CHIN = (0, -.045, 1.535)


def body(K, skin='#c8916c', top='#5a5e66', trous='#3a3a42', boot='#3a2a20'):
    hips = K.part('hips', None, (0, 0, .97), uv='tube', color=trous, island=(12, 8))
    hips.tube([((0, 0, .86), .112, .09), ((0, 0, 1.02), .15, .104)], n=8, sq=.85, caps=(False, False))
    torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=top)
    torso.tube([((0, -.006, .98), .16, .112), ((0, -.012, 1.2), .18, .13), ((0, .006, 1.4), .195, .12),
                ((0, .012, 1.48), .1, .08)], n=8, sq=.85, caps=(False, False))
    neck = K.part('neck', 'torso', (0, .005, 1.47), uv='tube', color=skin)
    neck.tube([((0, .01, 1.45), .05, .052), ((0, 0, 1.56), .046, .05)], n=6, caps=(False, False))
    leg(K, .09, .94, .53, .1, (.08, .086), (.062, .066), (.064, .07), (.05, .054), trous, trous, boot, foot=(.048, .052, .24))
    arm(K, (.2, .012, 1.42), (.262, .02, 1.15), (.275, .008, .92), (.04, .05), (.054, .06), (.05, .054), (.04, .044),
        top, top, skin, cuff=(.046, .05), hand=1.1)
    mirror_limbs(K)


def head(K, skin='#c8916c', **kw):
    kw.setdefault('style', 'real')
    return K.head('neck', CHIN, .24, color=skin, **kw)


def short_hair(K, color='#3a2a1e', **kw):
    a = dict(front=.74, side=.5, back=.2, fringe=.12, side_len=.04, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.5, crop=1, seed=3)
    a.update(kw)
    return K.hair(color=color, **a)


def hatring(K, t, o=.006, k=1.1):
    """A hat's band ring on the hair's outline at height t (as K.hat): centre, half width, half depth. Also presses
    the hair flat under it (the kit's own K.hat does the same)."""
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    if K._hair: K._hair['hat'] = min(K._hair.get('hat', 9), t + .04)
    return Vector(((L.x + R.x) / 2, (F.y + B.y) / 2, max(L.z, F.z, B.z))), (L.x - R.x) / 2 * k, (B.y - F.y) / 2 * k


def shellpt(K, ks, yaw, t, out, o=.03):
    """A point `out` metres off a helmet shell built from hatring(K, t, o, k) rings (ks = [(t, k), ...] as given to
    the shell), at `yaw` degrees (0 front) and height t: for visors that must stand proud of the shell itself."""
    for (t0, k0), (t1, k1) in zip(ks, ks[1:]):
        if t0 <= t <= t1: k = k0 + (k1 - k0) * (t - t0) / (t1 - t0); break
    else: k = ks[0][1] if t < ks[0][0] else ks[-1][1]
    c, rx, ry = hatring(K, t, o, k)
    a = math.radians(yaw); d = Vector((math.sin(a) * ry, -math.cos(a) * rx, 0)).normalized()
    return tuple(c + Vector((rx * math.sin(a), -ry * math.cos(a), 0)) + d * out)


def plate(part, rows, t=.004, two=True):
    """A thin two-sided plate from rows of points (list of rows, each the same length): a visor, an ear, a brim."""
    for side in ((1, -1) if two else (0,)):  # the game draws both faces anyway (cull_disabled): one side is enough there
        for r0, r1 in zip(rows, rows[1:]):
            for i in range(len(r0) - 1):
                q = [Vector(r0[i]), Vector(r0[i + 1]), Vector(r1[i + 1]), Vector(r1[i])]
                n = (q[1] - q[0]).cross(q[3] - q[0]).normalized() * t * side
                q = [tuple(p + n) for p in q]
                part.face(q if side >= 0 else q[::-1])


def finish(K, face_yaw=-12):
    relaxed_pose(K, head=(3, -3, -8), arm_out=6, elbow=(12, 22))
    K.face_yaw = face_yaw
    K.finish(render=not os.environ.get('S_NORENDER'))
