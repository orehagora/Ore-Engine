# The "volcano lair" room shell: a cracked-rock cavern with a lava river across the back-left behind a low riveted
# post-and-rail fence running diagonally behind the seat, faceted rock walls (the left side lit hot), a stone-block doorway with chamfered top corners at the back right
# opening on a short dark tunnel, and a flagstone floor ending at a rock ledge over the lava.
# Drawn in Ore room coordinates through O(x, y, z); the item stands at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\volcano_lair_shell.py
import sys, os, math, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, lump, placement, prop (grey pipeline)

X0, X1, ZB, ZF, YT = -2.45, 3.6, -3.5, 3.0, 3.1
LAVA_Y, LAVA_TOP, LAVA_FAR = -0.3, -0.06, 0.4
LA, LC = (-2.45, -0.4), (1.8, ZB)   # the ledge line (x, z): from the left wall to the back wall; lava lies behind it
LB = 0.81                            # the fence runs from LA to this fraction of the ledge line
HX0, HX1, HY = 2.2, 3.2, 1.8         # the doorway hole in the back wall (the far right, as the reference camera sees it)
TZ = ZB - 0.9                        # tunnel end


def on_line(t): return (LA[0] + (LC[0] - LA[0]) * t, LA[1] + (LC[1] - LA[1]) * t)


def tri(pt, pts, panel, uvs, out):
    """A polygon wound to face `out` (Ore direction), uvs given."""
    from mathutils import Vector
    P = [Vector(p) for p in pts]; o = Vector(O(*out)); n = (P[1] - P[0]).cross(P[2] - P[0])
    if n.dot(o) < 0: pts, uvs = pts[::-1], uvs[::-1]
    pt.poly(pts, panel, uvs=uvs, out=o)


def grid(pt, panel, cols, rows, P, out, wall, skip=lambda i, j: False, fixed=lambda a, b: False, amp=(.14, .12, .26)):
    """A faceted rock sheet: grid corners pushed about (same push for the same corner on every call), each cell cut
    into two triangles on alternating diagonals. P(a, b, (dx, dy, dz)) -> Ore point; uvs by position over the panel."""
    def jit(a, b):
        if fixed(a, b): return (0, 0, 0)
        r = random.Random('%s %.2f %.2f' % (wall, a, b)); edge_a = a in (cols[0], cols[-1]); edge_b = b in (rows[0], rows[-1])
        return (0 if edge_a else r.uniform(-amp[0], amp[0]), 0 if edge_b else r.uniform(-amp[1], amp[1]), 0 if (edge_a or edge_b) else r.uniform(.03, amp[2]))
    uv = lambda a, b: ((a - cols[0]) / (cols[-1] - cols[0]), (b - rows[0]) / (rows[-1] - rows[0]))
    for i in range(len(cols) - 1):
        for j in range(len(rows) - 1):
            if skip(i, j): continue
            q = [(cols[i], rows[j]), (cols[i + 1], rows[j]), (cols[i + 1], rows[j + 1]), (cols[i], rows[j + 1])]
            pts = [P(a, b, jit(a, b)) for a, b in q]; uvs = [uv(a, b) for a, b in q]
            for t in (((0, 1, 2), (0, 2, 3)) if (i + j) % 2 else ((0, 1, 3), (1, 2, 3))):
                tri(pt, [pts[k] for k in t], panel, [uvs[k] for k in t], out)


def build(R):
    rock = R.part('rock', '#6d5a66'); hot = R.part('rock_hot', '#a8503a'); floor = R.part('floor', '#5e5258')
    stone = R.part('stone', '#77696e'); iron = R.part('iron', '#4e3c36'); lava = R.part('glow_lava', '#ff5a14')
    shade = R.part('shade', '#2a2538')

    # ---------------- back wall (hole for the doorway; the left part is lit by the lava)
    bc = [X0, -1.5, -0.4, 0.6, 1.5, HX0, HX1, X1]; br = [LAVA_Y, 0.9, HY, 2.45, YT]
    on_hole = lambda a, b: HX0 - .01 <= a <= HX1 + .01 and b <= HY + .01
    hot._panel('back_l', 3.05, 3.4); rock._panel('back', 3.0, 3.4)
    P = lambda a, b, d: O(a + d[0], b + d[1], ZB + d[2])
    grid(hot, 'back_l', bc[:4], br, P, (0, 0, 1), 'back', fixed=on_hole)
    grid(rock, 'back', bc[3:], br, P, (0, 0, 1), 'back', skip=lambda i, j: i == 2 and j < 2, fixed=on_hole)
    # ---------------- side walls and ceiling
    hot._panel('left', 6.5, 3.4); rock._panel('right', 6.5, 3.1); rock._panel('ceil', 6.0, 6.5, dens=.4)
    zc = [ZB, -2.0, -0.6, 0.9, ZF]
    grid(hot, 'left', zc, [LAVA_Y, 0.8, 1.7, 2.4, YT], lambda a, b, d: O(X0 + d[2], b + d[1], a + d[0]), (1, 0, 0), 'left')
    grid(rock, 'right', zc, [0, 0.8, 1.7, 2.4, YT], lambda a, b, d: O(X1 - d[2], b + d[1], a + d[0]), (-1, 0, 0), 'right')
    grid(rock, 'ceil', [X0, -0.5, 1.5, X1], [ZB, -1.4, 0.8, ZF], lambda a, b, d: O(a + d[0], YT - d[2], b + d[1]), (0, -1, 0), 'ceil')
    rock._panel('front', 1, 1, dens=.1)
    tri(rock, [O(X0, LAVA_Y, ZF), O(X1, LAVA_Y, ZF), O(X1, YT, ZF), O(X0, YT, ZF)], 'front', [(0, 0), (1, 0), (1, 1), (0, 1)], (0, 0, -1))
    # rock outcrops breaking the corners
    lump(hot, O(-2.2, 1.25, ZB + .3), .5, .45, .8, 'spur_l', n=6, lats=3, seed=3, amp=.25)
    lump(rock, O(X1 - .15, 0.55, -1.75), .4, .5, .6, 'spur_r', n=6, lats=3, seed=5, amp=.25)

    # ---------------- floor (flagstones) up to the diagonal ledge, the ledge face, the lava behind it
    floor._panel('floor', 6.05, 6.5)
    fuv = lambda x, z: ((x - X0) / (X1 - X0), (z - ZB) / (ZF - ZB))
    zm = LA[1] + (LC[1] - LA[1]) * (0.5 - LA[0]) / (LC[0] - LA[0])   # the ledge line at x = 0.5
    for q in ([(X0, 0), (0.5, 0), (0.5, ZF), (X0, ZF)], [(0.5, 0), (X1, 0), (X1, ZF), (0.5, ZF)],
              [LA, (X0, 0), (0.5, 0), (0.5, zm)], [(0.5, zm), (0.5, 0), (X1, 0), (X1, ZB), LC]):
        tri(floor, [O(x, 0, z) for x, z in q], 'floor', [fuv(x, z) for x, z in q], (0, 1, 0))
    dx, dz = LC[0] - LA[0], LC[1] - LA[1]; L = math.hypot(dx, dz); nx, nz = dz / L, -dx / L   # (nx, nz): towards the lava
    stone._panel('ledge', L, .4)
    ts = [0, .2, .42, .63, .82, 1.0]
    for k in range(len(ts) - 1):
        (xa, za), (xb, zb) = on_line(ts[k]), on_line(ts[k + 1])
        bot = lambda x, z, t: O(x + nx * (.16 + random.Random(round(t * 50)).uniform(0, .1)), LAVA_Y, z + nz * (.16 + random.Random(round(t * 50)).uniform(0, .1)))
        tri(stone, [bot(xa, za, ts[k]), bot(xb, zb, ts[k + 1]), O(xb, 0, zb), O(xa, 0, za)], 'ledge',
            [(ts[k], 0), (ts[k + 1], 0), (ts[k + 1], 1), (ts[k], 1)], (nx, 0, nz))
    lava._panel('lava', 4.1, 2.1)
    # the river slopes up away from the ledge to LAVA_FAR at the back-left corner, so that from the facecam it reads
    # as a broad band at mid height instead of a sliver behind the ledge
    q = [(X0, LA[1] + .05), (LC[0] + .05, ZB), (X0, ZB)]
    dist = lambda x, z: (x - LA[0]) * nx + (z - LA[1]) * nz; k = (LAVA_FAR - LAVA_TOP) / dist(X0, ZB)
    tri(lava, [O(x, LAVA_TOP + k * max(0, dist(x, z)), z) for x, z in q], 'lava', [((x - X0) / 4.1, (z - ZB) / 2.1) for x, z in q], (0, 1, 0))

    # ---------------- fence: riveted square posts and one rail along the ledge, set 7 cm in from its edge
    fx = lambda t: (on_line(t)[0] - nx * .07, on_line(t)[1] - nz * .07)
    for k in range(6):
        x, z = fx(.03 + (LB - .03) * k / 5)
        iron.box(O(x - .055, 0, z - .055), O(x + .055, 0.82, z + .055), 'post', faces='lfrbt')
    (xa, za), (xb, zb) = fx(0.0), fx(LB + .02)
    iron.tube([(O(xa, 0.72, za), .022, .022), (O(xb, 0.72, zb), .022, .022)], 'rail', n=4, rect=True, caps=(False, True))

    # ---------------- doorway: a stone frame with chamfered top corners, a dark tunnel behind
    zf = ZB + .1
    l, r = HX0 - .13, HX1 + .13
    stone.tube([(O(l, 0, zf), .13, .12), (O(l, 1.55, zf), .13, .12), (O(l + .22, 1.95, zf), .13, .12),
                (O(r - .22, 1.95, zf), .13, .12), (O(r, 1.55, zf), .13, .12), (O(r, 0, zf), .13, .12)],
               'arch', n=4, rect=True, face=O(0, 0, 1), caps=(False, False))
    shade._panel('tunnel', 2.0, 1.8)
    tri(shade, [O(HX0, 0, ZB), O(HX0, 0, TZ), O(HX0, HY, TZ), O(HX0, HY, ZB)], 'tunnel', [(0, 0), (.45, 0), (.45, 1), (0, 1)], (1, 0, 0))
    tri(shade, [O(HX1, 0, TZ), O(HX1, 0, ZB), O(HX1, HY, ZB), O(HX1, HY, TZ)], 'tunnel', [(.55, 0), (1, 0), (1, 1), (.55, 1)], (-1, 0, 0))
    tri(shade, [O(HX0, 0, TZ), O(HX1, 0, TZ), O(HX1, HY, TZ), O(HX0, HY, TZ)], 'tunnel', [(.45, 0), (.55, 0), (.55, 1), (.45, 1)], (0, 0, 1))
    tri(shade, [O(HX0, HY, ZB), O(HX1, HY, ZB), O(HX1, HY, TZ), O(HX0, HY, TZ)], 'tunnel', [(0, 1), (1, 1), (1, .9), (0, .9)], (0, -1, 0))
    tri(shade, [O(HX0, 0, ZB), O(HX1, 0, ZB), O(HX1, 0, TZ), O(HX0, 0, TZ)], 'tunnel', [(0, 0), (1, 0), (1, .1), (0, .1)], (0, 1, 0))
    placement(R)


# ------------------------------------------------------------------------------------------------- paint (grey)
def facets(c, cell, seed, lo=.74, hi=1.2, crack=None, slope=.3):
    """Faceted rock / flagstones: Voronoi cells of about `cell` px, each its own tone with a slant of light across it;
    crack: darken the cell borders by this factor (flagstone joints, lava crust)."""
    np = c.T.np; rs = np.random.RandomState(seed); h, w = c.h, c.w
    n = max(4, int(w * h / cell ** 2)); px, py = rs.rand(n) * w, rs.rand(n) * h
    yy, xx = np.mgrid[0:h, 0:w]; d = np.sqrt((xx[..., None] - px) ** 2 + (yy[..., None] - py) ** 2)
    o = np.argsort(d, -1); i0 = o[..., 0]; d0 = np.take_along_axis(d, o[..., :1], -1)[..., 0]; d1 = np.take_along_axis(d, o[..., 1:2], -1)[..., 0]
    gx, gy = rs.uniform(-slope, slope, n), rs.uniform(-slope, slope, n)
    m = rs.uniform(lo, hi, n)[i0] + (gx[i0] * (xx - px[i0]) + gy[i0] * (yy - py[i0])) / cell
    if crack: m = np.where(d1 - d0 < 1.3, m * crack, m)
    c.a[...] = c.a * np.clip(m, .5, 1.5); return c


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name); s = sum(map(ord, part + name))
            if part in ('rock', 'rock_hot'): facets(c, 9 if name != 'ceil' else 6, s, .55, 1.45, slope=.45)   # strong light and dark faces
            elif part == 'shade':
                facets(c, 8, s, .8, 1.1); c.gradx(1.0, 1.0); c.sub(.42, 0, .58, 1).mul(.7)   # the far end darkest
            elif part == 'floor': facets(c, 7, s, .66, 1.3, crack=.45, slope=.3)   # cracked rock: small cells, dark joints, facet shading (the shell is scaled ~3x)
            elif part == 'glow_lava':
                facets(c, 7, s, .95, 1.15, crack=.7, slope=.05)
            elif part == 'stone':
                facets(c, 7, s, .8, 1.15)
                if name == 'arch':
                    for k in range(1, 9): c.hline(k / 9, .62, hi=1.12)   # block joints along the frame
            elif part == 'iron':
                if name == 'post':
                    for col in 'lfrb':
                        q = c.col(col)
                        for y in (.12, .45, .8): q.dot(.5, y, 1.2, .55, hi=1.5)
                    c.hline(.02, 1.15)
                else: c.grad(1.1, .9)


prop('volcano_lair_shell', build, paint, tex=(256, 256), budget=(250, 700),
     describe='volcano lair room shell: cracked flagstone floor ending at a rock ledge over a glowing lava river, a low riveted post-and-rail fence along the ledge, faceted rock walls and ceiling, a stone-block doorway with chamfered top corners opening on a short dark tunnel',
     tags=['volcano', 'lava', 'lair', 'cave', 'cavern', 'room', 'shell', 'rock', 'fence', 'doorway', 'tunnel', 'floor'], mount='floor')
