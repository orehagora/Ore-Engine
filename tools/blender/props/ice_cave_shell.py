# The "ice cave" room shell: a faceted ice cavern (walls and ceiling as one jagged vault), a back wall with a thick
# arched rim opening into a dark tunnel, icicles hanging from the arch and the ceiling, a flat ice floor.
# Drawn in Ore room coordinates through O(x, y, z); the item stands at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\ice_cave_shell.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _ice_cave_common import *

W = 2.4            # half width of the cave
BACK = -2.45       # back wall line
FRONT = 2.6        # behind the camera
# the vault's cross-section, floor-left round to floor-right (x, y)
SECTION = [(-W, 0), (-W, 1.0), (-W + .15, 1.9), (-1.7, 2.55), (-.9, 2.8), (0, 2.9), (.9, 2.8), (1.7, 2.55), (W - .15, 1.9), (W, 1.0), (W, 0)]
N = len(SECTION)
AW, AH = 1.0, 2.2  # the tunnel opening: half width, height


def build(R):
    from mathutils import Vector
    ice = R.part('ice', '#3d6c94'); rim = R.part('rim', '#6aa4cc'); tun = R.part('tunnel', '#14284a')
    flo = R.part('floor', '#2e5a84'); icl = R.part('icicle', '#9ccbe6')
    rnd = random.Random(5)
    inward = lambda c: (-c.x, 0, 1.3 - c.z)   # towards the cave's middle (painted light only)

    def section(z, amp, zamp, seed):
        r = random.Random(seed); out = []
        for x, y in SECTION:
            jx = r.uniform(-amp, amp) if 0 < y else 0; jy = r.uniform(-amp, amp) if y > 0 else 0
            out.append(Vector(O(x + jx, y + jy, z + r.uniform(-zamp, zamp))))
        return out
    # ---- the vault: cross-sections from behind the camera to the back wall (the floor column is left out)
    zs = [FRONT, 1.3, 0.0, -1.25, BACK]
    rings = [section(z, .0 if k == 0 else .14, .0 if k in (0, len(zs) - 1) else .18, 11 + k) for k, z in enumerate(zs)]
    rings[-1] = section(BACK, .1, .1, 99)
    for a, b in zip(rings, rings[1:]): facets(ice, a, b, 'wall', rnd, skip=(N - 1,), out=inward)

    # ---- back wall: arch opening -> thick lighter rim standing forward -> the vault's last ring
    def arch(z, sx=1.0, sy=1.0, seed=0, amp=0.0):
        r = random.Random(seed); out = []
        for k in range(N):
            t = math.pi * (1 - k / (N - 1)); y = AH * sy * max(math.sin(t), 0) ** .7 if 0 < k < N - 1 else 0.0
            out.append(Vector(O(AW * sx * math.cos(t) + (r.uniform(-amp, amp) if 0 < k < N - 1 else 0), y + (r.uniform(-amp, amp) if 0 < k < N - 1 else 0), z + r.uniform(-amp, amp))))
        return out
    P = rings[-1]; A = arch(BACK - .06)
    lerp = lambda a, b, t, dz, seed: [Vector((a[i].x + (b[i].x - a[i].x) * t, a[i].y + (b[i].y - a[i].y) * t + random.Random(seed + i).uniform(-.06, .06), a[i].z + (b[i].z - a[i].z) * t + (random.Random(seed * 7 + i).uniform(-.05, .05) if 0 < i < N - 1 else 0)))
                                      for i in range(N)]
    R1 = lerp(A, P, .2, 0, 31); R2 = lerp(A, P, .5, 0, 37)
    for q in R1: q.y -= .28      # the rim stands 28 cm proud of the wall (Blender -Y = Ore +z)
    for q in R2: q.y -= .1
    facets(rim, A, R1, 'rim', rnd, skip=(N - 1,), out=lambda c: (0, -1, 0))
    facets(rim, R1, R2, 'rim', rnd, skip=(N - 1,), out=lambda c: (0, -1, 0))
    facets(ice, R2, P, 'wall', rnd, skip=(N - 1,), out=lambda c: (0, -1, 0))

    # ---- tunnel: the arch ring carried back, shrinking and closing in the dark (its bottom column is its floor)
    T1 = arch(-3.3, .88, .9, 41, .06); T2 = arch(-4.2, .62, .72, 43, .05)
    for a, b in ((A, T1), (T1, T2)): facets(tun, a, b, 'tunnel', rnd, out=lambda c: (-c.x, -c.y, 0))
    tun.poly(T2, 'end', out=(0, -1, 0))

    # ---- floor (stops under the back wall; the tunnel brings its own)
    for z0, z1 in ((BACK - .06, 0.0), (0.0, FRONT)):
        flo.poly([Vector(O(-W, 0, z1)), Vector(O(W, 0, z1)), Vector(O(W, 0, z0)), Vector(O(-W, 0, z0))], 'floor', out=(0, 0, 1))

    # ---- icicles: three-sided cones hanging from the rim of the arch and from the ceiling
    def icicle(top, length, r):
        top = Vector(top); icl.tube([(top, r, r), (top - Vector((0, 0, length)), 0, 0)], 'icicle', n=3, caps=(False, False))
    for k in range(2, N - 3):
        for f in (.3, .75):
            a, b = R1[k], R1[k + 1]; p = a + (b - a) * f
            if p.z < .9: continue
            icicle((p.x, p.y + .02, p.z + .04), rnd.uniform(.22, .48), rnd.uniform(.045, .07))
    for x, z, y in ((-1.55, -1.9, 2.68), (-1.0, -1.6, 2.82), (1.05, -1.7, 2.8), (1.6, -1.95, 2.66), (-.3, -1.2, 2.95), (.45, -1.4, 2.92)):
        icicle(O(x, y, z), rnd.uniform(.4, .65), rnd.uniform(.07, .1))
    placement(R)


def paint(T):
    paint_ice(T, 'ice', .95)
    paint_ice(T, 'rim', 1.0, seed=7)
    paint_ice(T, 'tunnel', .55, cracks=False, seed=3)
    for n in T.parts['tunnel']:
        if n == 'end': T('tunnel', n).mul(.5)
    f = T('floor', 'floor'); f.a[...] = RC._noise(f.w, f.h, max(2, f.w // 6), max(2, f.h // 6), 9, .06) * RC._noise(f.w, f.h, max(2, f.w // 2), max(2, f.h // 2), 12, .04)
    r = T.np.random.RandomState(4)
    for _ in range(6): x0, y0 = r.rand(), r.rand(); f.line(x0, y0, x0 + r.uniform(-.3, .3), y0 + r.uniform(-.3, .3), 1.1)
    c = T('icicle', 'icicle'); c.gradx(1.12, .9); c.grad(1.08, .96)


prop('ice_cave_shell', build, paint, tex=(256, 256), budget=(150, 500),
     describe='ice cave room shell: faceted jagged ice vault for walls and ceiling, back wall with a thick arched rim opening into a dark shrinking tunnel, icicles hanging from the arch and ceiling, flat ice floor',
     tags=['ice', 'cave', 'cavern', 'frozen', 'room', 'shell', 'icicle', 'tunnel', 'arch', 'wall', 'ceiling'], mount='floor')
made_for('ice_cave_shell')
