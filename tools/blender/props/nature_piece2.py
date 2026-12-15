# Terrain and nature set, TRY 3 (new technique; nature_piece.py is try 1-2 and is not changed): the shared grey
# painter still runs, then this script's own painter (system python + PIL) overwrites texture.png with FULL-COLOUR
# pixels before the glb is written, and every part gets the NEUTRAL tint #bcbcbc. The engine draws
# tex x tint x gain 2 (world.cpp load_glb: "greys are painted around 188/255 = 0.5 in linear light"), so #bcbcbc
# leaves the texture exactly as painted; #ffffff would brighten it 2x in linear light (about 1.36x in sRGB).
# Rocks: every facet is mapped SQUARE (no stretch) into one of six tone cells (3 x 2 grid of the island), dark to
# light by the way it faces, so each facet carries its own value inside its granite speckle.
#   blender -b --factory-startup --python nature_piece2.py -- <na_tree_round|na_tree_dead|na_rock_small|
#       na_rock_large|na_rock_flat|na_bush|na_flowers|na_cliff|na_island|na_planet>
#   python nature_piece2.py paint <build folder> <name>        (run by the hook below)
import sys, os, math, random
NEUTRAL = '#bcbcbc'
STEPS = 6   # rock tone cells, 0 = darkest


def cell(k):
    """tone cell k as (u0, v0, u1, v1) in the island (3 across, 2 up; v up)"""
    return (k % 3) / 3, (k // 3) / 2, (k % 3 + 1) / 3, (k // 3 + 1) / 2


# ---------------------------------------------------------------- painter (system python, numpy + PIL)
def paint(out, name):
    import json
    import numpy as np
    from PIL import Image
    png = os.path.join(out, 'texture.png'); img = np.asarray(Image.open(png).convert('RGB')).astype(float).copy()
    isl = json.load(open(os.path.join(out, 'islands.json')))['islands']
    R = np.random.default_rng(sum(map(ord, name)))

    def pick(h, w, n, block=2):
        """random index field in n values: block x block clumps with a quarter single pixels on top"""
        a = np.kron(R.random(((h + block - 1) // block, (w + block - 1) // block)), np.ones((block, block)))[:h, :w]
        s = R.random((h, w)); return np.where(R.random((h, w)) < .25, s, a)

    def leaves(h, w, pal=((20, 34, 9), (34, 58, 14), (59, 88, 20), (96, 124, 27))):
        """square 2-3 px clumps in dark/mid/light/highlight greens, lighter on top rows, darker underneath"""
        t = np.linspace(1, 0, h)[:, None] * np.ones((1, w))                       # 1 = top of the part
        u = .45 * pick(h, w, 4, 2) + .55 * pick(h, w, 4, 1)
        u = np.clip(u + (t - .45) * .7, 0, .999)
        idx = (u * 4).astype(int); P = np.array(pal, float)
        return P[idx] * (.82 + .3 * t)[..., None]

    def granite(h, w, v, warm=(1.0, .94, .89)):
        """per-pixel granite: four greys around v plus a few warm flecks"""
        off = np.array([-.24, -.08, .07, .2])[(pick(h, w, 4, 1) * 4).astype(int)]
        g = v * (1 + off)[..., None] * np.array(warm)
        f = R.random((h, w)) < .035; g[f] = g[f] * np.array([1.08, 1.0, .9])
        return g

    def rock_cells(h, w, vals, warm=(1.0, .94, .89), cracks=0):
        a = np.zeros((h, w, 3))
        for k in range(STEPS):
            u0, v0, u1, v1 = cell(k); x0, x1 = int(round(u0 * w)), int(round(u1 * w)); y0, y1 = int(round((1 - v1) * h)), int(round((1 - v0) * h))
            c = granite(y1 - y0, x1 - x0, vals[k], warm)
            for _ in range(cracks):   # dark wiggly vertical cracks (cliff faces)
                x = R.integers(1, max(2, x1 - x0 - 1))
                for y in range(y1 - y0):
                    x = int(np.clip(x + R.integers(-1, 2) * (R.random() < .3), 0, x1 - x0 - 1)); c[y, x] = c[y, x] * .38
            a[y0:y1, x0:x1] = c
        return a

    def bark(h, w, base, dark, light):
        """vertical bark stripes: per column a base or dark streak, speckled, with light flecks"""
        col = R.random(w); cols = np.where(col < .35, 0, np.where(col > .85, 2, 1))
        P = np.array([dark, base, light], float); a = P[cols][None].repeat(h, 0)
        brk = R.random((h, w)) < .12; a[brk] = np.array(dark, float) * .9     # broken streaks
        return a * (1 + .14 * (pick(h, w, 3, 1) - .5))[..., None]

    def grass(h, w):
        return leaves(h, w, ((38, 58, 14), (58, 90, 20), (84, 120, 27), (118, 148, 36)))

    def earth(h, w):
        P = np.array([(46, 36, 26), (64, 50, 36), (84, 66, 48), (104, 82, 62)], float)
        return P[(pick(h, w, 4, 2) * 4).astype(int)]

    def ragged(h, w, top_h, under):
        """a grass side band: grass on top, hanging in ragged drips over `under` in its lower part"""
        a = under(h, w); g = grass(h, w); d = top_h + R.integers(0, max(2, int(.85 * h) - top_h), w)
        d = np.convolve(d, [.3, .4, .3], 'same').astype(int); d[0], d[-1] = d[1], d[-2]
        m = np.arange(h)[:, None] < d[None]; a[m] = g[m]
        e = (np.arange(h)[:, None] == d[None] - 1); a[e] = a[e] * .55    # dark lip under the turf
        return a

    def planet(h, w):
        """equirect map: u = angle round from +Y by +X, v = up; irregular continents, tan coasts, deep blue sea,
        lit from the viewer's top-left (sheet camera yaw 30, pitch 18)"""
        u = (np.arange(w) + .5) / w; v = 1 - (np.arange(h) + .5) / h
        U, V = np.meshgrid(u, v); a = 2 * np.pi * U + np.pi / 16; lat = np.pi * (V - .5)
        N = np.stack([np.sin(a) * np.cos(lat), np.cos(a) * np.cos(lat), np.sin(lat)], -1)
        yw, pt = math.radians(30), math.radians(18); d = np.array([math.sin(yw) * math.cos(pt), -math.cos(yw) * math.cos(pt), math.sin(pt)])
        f = np.zeros((h, w))
        for i in range(22):   # continents: many small random bumps on the sphere, a few pulled to the side the camera sees
            c = R.normal(size=3); c /= np.linalg.norm(c); f += R.uniform(.5, 1) * np.exp((N @ c - 1) * R.uniform(9, 18))
        f += .12 * np.sin(13 * N[..., 0] + 5 * N[..., 2]) * np.sin(11 * N[..., 1] - 4 * N[..., 0]) + .06 * (R.random((h, w)) - .5)
        vis = (N @ d) > .2; th = np.percentile(f[vis], 63)   # 45% land on the seen side
        land = f > th; coast = (f > th - .05) & ~land
        sea = np.array([(18, 40, 96), (26, 56, 122), (36, 72, 140)], float)[(pick(h, w, 3, 2) * 3).astype(int)]
        gr = np.array([(36, 78, 22), (56, 104, 28), (82, 128, 36)], float)[(pick(h, w, 3, 2) * 3).astype(int)]
        col = np.where(land[..., None], gr, sea); col[coast] = np.array((168, 148, 92), float) * (1 + .1 * (R.random((coast.sum(), 1)) - .5))
        rt =np.array([math.cos(yw), math.sin(yw), 0]); L = d + np.array([0, 0, .7]) - .7 * rt; L /= np.linalg.norm(L)
        sh = np.clip(N @ L, -.2, 1); return col * (.55 + .75 * sh)[..., None]

    def petal(h, w, c):
        a = np.ones((h, w, 3)) * np.array(c, float); yy, xx = np.mgrid[0:h, 0:w]; r = np.hypot((xx + .5) / w - .5, (yy + .5) / h - .5) * 2
        a = a * (1.06 - .3 * np.clip(r - .5, 0, 1))[..., None]; return a * (1 + .1 * (pick(h, w, 2, 1) - .5))[..., None]

    def leaf_blade(h, w):
        a = leaves(h, w, ((34, 62, 16), (52, 90, 22), (72, 112, 28), (96, 136, 36))); a[:, w // 2] = (110, 150, 50); return a

    ROCKV = dict(na_rock_small=(32, 45, 58, 72, 94, 128), na_rock_large=(20, 26, 32, 42, 66, 124), na_rock_flat=(30, 40, 50, 62, 92, 140),
                 na_cliff=(44, 58, 74, 92, 114, 146), na_island=(34, 42, 50, 58, 70, 90))
    for e in isl:
        if e['shares']: continue
        x, y, w, h = e['rect']; p = e['part']
        if p in ('stone', 'rock'): warm = (1, .9, .8) if name == 'na_cliff' else (1, .97, .95) if name == 'na_island' else (1, .94, .9); a = rock_cells(h, w, ROCKV[name], warm, cracks=2 if name == 'na_cliff' else 0)
        elif p in ('leaf', 'crown'): a = leaves(h, w)
        elif p == 'trunk' and name == 'na_tree_dead': a = bark(h, w, (92, 79, 63), (48, 40, 32), (140, 122, 98))
        elif p == 'trunk': a = bark(h, w, (86, 58, 30), (44, 30, 18), (130, 92, 46))
        elif p == 'grass_top': a = grass(h, w)
        elif p == 'grass_side': a = ragged(h, w, max(2, int(h * .4)), (lambda hh, ww: rock_cells(hh, ww, ROCKV['na_cliff'], (1, .9, .8)) if name == 'na_cliff' else earth(hh, ww)))
        elif p == 'earth': a = earth(h, w)
        elif p == 'globe': a = planet(h, w)
        elif p == 'leaves': a = leaf_blade(h, w)
        elif p == 'stems': a = np.ones((h, w, 3)) * np.array((50, 90, 30), float)
        elif p.startswith('petal_'): a = petal(h, w, dict(petal_white=(226, 212, 194), petal_pink=(212, 108, 150), petal_purple=(136, 98, 196))[p])
        elif p == 'centre': a = petal(h, w, (236, 196, 40))
        else: raise SystemExit('no paint for part ' + p)
        img[y:y + h, x:x + w] = np.clip(a, 0, 255)
    Image.fromarray(img.astype(np.uint8)).save(png); print('PAINTED', name, png)


if __name__ == '__main__' and len(sys.argv) > 1 and sys.argv[1] == 'paint':
    paint(sys.argv[2], sys.argv[3]); raise SystemExit

# ---------------------------------------------------------------- builder (Blender)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
import subprocess
NAME = sys.argv[sys.argv.index('--') + 1]
_run = subprocess.run


def _hooked(cmd, *a, **k):   # our painter right after the shared grey painter, before the glb is written
    res = _run(cmd, *a, **k)
    if isinstance(cmd, list) and any(str(c).endswith('_rebuild_paint.py') for c in cmd):
        _run(['python', os.path.abspath(__file__), 'paint', cmd[-1], NAME], check=True)
    return res


subprocess.run = _hooked
P = RProp(NAME, 'level_piece', tex=(64, 64), budget=(20, 400))
rnd = random.Random(11)


def part(n, island, **kw): return P.part(n, 'plain', NEUTRAL, island=island, edge=0, **kw)


def jrings(c, r, n, rows, jit, a0=-90, a1=90, zjit=0.0):
    out = []
    for j in range(rows + 1):
        a = math.radians(a0 + (a1 - a0) * j / rows); k = math.cos(a); z = c[2] + r[2] * math.sin(a)
        if k < 1e-4: out.append([Vector((c[0], c[1], z))]); continue
        out.append([q + Vector((0, 0, rnd.uniform(-zjit, zjit))) for q in hring((c[0], c[1], z), r[0] * k, r[1] * k, n, rnd.uniform(0, 1), 1.0, [1 + rnd.uniform(-jit, jit) for _ in range(n)])])
    return out


def lump(p, c, r, n, rows, jit, a0=-90, a1=90, **kw):
    R = jrings(c, r, n, rows, jit, a0, a1, **kw); return skin(p, R, FULL, cap0=FULL if a0 > -89 else None)


def facet(p, pts, centre, bias=0):
    """one rock facet: tone cell by facing (light top, mid side, dark underside), mapped square into that cell"""
    P_ = [Vector(q) for q in pts]; nrm = Vector()
    for a, b in zip(P_, P_[1:] + P_[:1]): nrm += Vector(((a.y - b.y) * (a.z + b.z), (a.z - b.z) * (a.x + b.x), (a.x - b.x) * (a.y + b.y)))
    if nrm.length < 1e-10: return
    nrm.normalize()
    if nrm.dot(sum(P_, Vector()) / len(P_) - Vector(centre)) < 0: nrm = -nrm
    s = .55 * nrm.z + .45 * nrm.dot(LIGHT)                                   # up-facing counts most
    k = min(STEPS - 1, max(0, int((s * .5 + .5) * STEPS + bias)))
    ax = Vector((0, 0, 1)).cross(nrm); ax = Vector((1, 0, 0)) if ax.length < 1e-4 else ax.normalized(); ay = nrm.cross(ax)
    us = [q.dot(ax) for q in P_]; vs = [q.dot(ay) for q in P_]; D = max(max(us) - min(us), max(vs) - min(vs)) or 1
    ou, ov = (1 - (max(us) - min(us)) / D) / 2, (1 - (max(vs) - min(vs)) / D) / 2
    u0, v0, u1, v1 = cell(k); m = .04
    p.face(P_, [uvmap(FULL, u0 + (u1 - u0) * (m + (1 - 2 * m) * (ou + (u - min(us)) / D)), v0 + (v1 - v0) * (m + (1 - 2 * m) * (ov + (v - min(vs)) / D))) for u, v in zip(us, vs)])


def fskin(p, rings, centre, cap0=False, cap1=False, bias=0):
    R = [[Vector(q) for q in r] for r in rings]; n = max(len(r) for r in R)
    pt = lambda r, i: r[0] if len(r) == 1 else r[i % n]
    for A, B in zip(R, R[1:]):
        for i in range(n):
            f = []
            for q in (pt(A, i), pt(A, i + 1), pt(B, i + 1), pt(B, i)):
                if all((q - e).length > 1e-5 for e in f): f.append(q)
            if len(f) >= 3: facet(p, f, centre, bias)
    if cap0 and len(R[0]) > 2: facet(p, R[0], centre, bias)
    if cap1 and len(R[-1]) > 2: facet(p, R[-1], centre, bias)
    return R


def crown(p, c, s, bumps):
    """a lumpy leaf mass: a big jittered dome plus bumps round its outline and on top"""
    lump(p, c, s, 10, 6, .08)
    for a, z, k in bumps:
        lump(p, (c[0] + math.cos(a) * s[0] * .78, c[1] + math.sin(a) * s[1] * .78, c[2] + z * s[2]), (s[0] * k * .75, s[0] * k * .75, s[0] * k * .65), 6, 3, .12)


if NAME == 'na_tree_round':   # THICK trunk with flared roots and bark stripes, a wide lumpy crown sitting low
    t = part('trunk', (26, 30))
    foot = [1.4, .85, 1.3, .85, 1.38, .82]
    lathe(t, [(0, .6), (.3, .44), (.8, .38), (1.35, .34)], n=6, mul=lambda j: foot if j == 0 else None)
    for a in (.6, 2.6, 4.4): tube(t, [((math.cos(a) * .12, math.sin(a) * .12, 1.0), .12), ((math.cos(a) * .6, math.sin(a) * .55, 1.45), .06)], n=3)
    crown(part('leaf', (44, 34)), (0, 0, 2.1), (1.75, 1.6, 1.3), ((.3, -.25, .45), (2.2, -.15, .45), (4.1, -.3, .42), (5.2, .2, .38)))
    what, tags, solid = 'round leafy tree: thick trunk with flared roots and bark stripes, a wide lumpy crown in three greens', ['tree', 'round tree', 'oak', 'leafy', 'forest', 'park', 'nature'], [.7, 1.6, .7]
elif NAME == 'na_tree_dead':   # thick trunk twisting in an S and tapering, 5 forked branches that bend
    t = part('trunk', (40, 40))
    foot = [1.55, .9, 1.4, .85, 1.5]
    tube(t, [((0, 0, 0), .42), ((.14, .02, .35), .34), ((-.3, .03, 1.0), .27), ((.26, -.02, 1.65), .2), ((.04, 0, 2.2), .13), ((-.14, .02, 2.65), .06), ((-.2, 0, 2.9), 0)], n=5)
    lathe(t, [(0, .4), (.2, .3)], n=5, mul=lambda j: foot if j == 0 else None)
    for (x0, z0), (dx, dz), r0, bend in (((.22, 1.55), (1.0, .6), .14, .3), ((-.24, 1.1), (-1.0, .45), .13, .35), ((.08, 2.1), (.75, .7), .1, -.25), ((-.06, 2.25), (-.7, .62), .1, .3), ((.18, 1.9), (.3, .95), .08, -.3)):
        a = Vector((x0, 0, z0)); b = a + Vector((dx * .5, .04, dz * .45)); e = b + Vector((dx * .5 + bend * dz * .4, -.06, dz * .55 - bend * dx * .3))
        tube(t, [(a, r0), (b, r0 * .62), (e, 0)], n=3)
        tube(t, [(b, r0 * .5), (b + Vector((dx * .15 - bend * .2, .04, dz * .65 + .1)), 0)], n=3)   # a fork
    what, tags, solid = 'bare dead tree: thick trunk twisting in an S, bent forked branches, grey-brown streaked bark', ['tree', 'dead tree', 'bare tree', 'spooky', 'swamp', 'wasteland', 'nature'], [.5, 2.0, .5]
elif NAME == 'na_rock_small':   # one angular wedge
    s = part('stone', (60, 40))
    Rw = [jring((0, 0, z), rx, ry, 6, rnd, .12) for z, rx, ry in ((0, .36, .26), (.12, .38, .27), (.24, .26, .19))]
    Rw[2] = [Vector((q.x, q.y, q.z + .13 * q.x / .26)) for q in Rw[2]]
    fskin(s, Rw, (0, 0, .1), cap1=True)
    what, tags, solid = 'small rock: one angular grey stone wedge with mottled granite facets', ['rock', 'stone', 'small rock', 'pebble', 'path', 'nature', 'throwable'], [.6, .3, .5]
elif NAME == 'na_rock_large':   # chunky boulder, big flat facets
    s = part('stone', (60, 40))
    R = [jring((0, 0, z), rx, ry, 6, rnd, .16, .06) for z, rx, ry in ((0, .78, .66), (.45, 1.0, .86), (.95, .86, .74))]
    R.append([Vector((q.x * .55, q.y * .55, 1.3 + rnd.uniform(-.06, .06))) for q in R[-1]])
    fskin(s, R, (0, 0, .6), cap1=True)
    what, tags, solid = 'large boulder: a chunky grey granite rock with big flat facets', ['rock', 'boulder', 'stone', 'large rock', 'mountain', 'cover', 'nature'], [1.7, 1.2, 1.4]
elif NAME == 'na_rock_flat':   # low wide slab
    s = part('stone', (60, 40))
    R = [jring((0, 0, z), rx, ry, 8, rnd, .1, .02) for z, rx, ry in ((0, .8, .58), (.18, .86, .62), (.3, .7, .5))]
    fskin(s, R, (0, 0, .1), cap1=True)
    what, tags, solid = 'flat slab rock: a wide low granite slab with a chipped rim and a light flat top', ['rock', 'slab', 'flat rock', 'stone', 'step', 'path', 'nature'], [1.6, .3, 1.2]
elif NAME == 'na_bush':   # round leafy dome, lumpy outline
    crown(part('leaf', (44, 34)), (0, 0, .48), (.7, .66, .6), ((.4, -.2, .5), (1.5, -.25, .48), (2.5, -.15, .5), (3.4, -.3, .48), (4.3, -.2, .5), (5.3, -.25, .48), (.9, .55, .42), (3.9, .5, .42)))
    what, tags, solid = 'round bush: a leafy dome with a lumpy outline in three greens', ['bush', 'shrub', 'hedge', 'garden', 'forest', 'cover', 'nature'], [1.2, .9, 1.1]
elif NAME == 'na_flowers':   # broad leaf rosette, stems, five big flowers (white, pink x2, purple x2)
    lf = part('leaves', (24, 20))
    for k in range(8):
        a = 2 * math.pi * k / 8 + .2; blade(lf, (0, 0, .02), (math.cos(a) * .42, math.sin(a) * .44, .1 + .06 * (k % 2)), .42, at=.45)
    st = part('stems', (6, 8))
    pp = {k: part(k, (12, 12)) for k in ('petal_white', 'petal_pink', 'petal_purple')}
    ce = part('centre', (6, 6))
    for (x, y, z), col in (((-.16, .02, .36), 'petal_white'), ((.04, .1, .52), 'petal_pink'), ((.2, -.02, .4), 'petal_purple'), ((.0, -.14, .28), 'petal_pink'), ((-.08, .16, .44), 'petal_purple')):
        c = Vector((x, y, z)); tube(st, [((x * .3, y * .3, 0), .02), (c, .016)], n=3)
        tilt = Vector((.0, -.45, 1)).normalized(); ax = tilt.cross(Vector((1, 0, 0))).normalized(); ay = tilt.cross(ax)
        flat(pp[col], [c + (ax * math.cos(2 * math.pi * k / 10) + ay * math.sin(2 * math.pi * k / 10)) * (.15 if k % 2 == 0 else .08) for k in range(10)], FULL)
        flat(ce, [c + tilt * .006 + (ax * math.cos(2 * math.pi * k / 5) + ay * math.sin(2 * math.pi * k / 5)) * .045 for k in range(5)], FULL)
    P.scale(1.5)
    what, tags, solid = 'flower clump: broad leaves under five big flowers, pink, white and purple petals with yellow centres', ['flowers', 'flower', 'garden', 'meadow', 'plant', 'nature'], None
elif NAME == 'na_cliff':   # wide rock block, cracked vertical faces, thick overhanging grass cap with a ragged edge
    s = part('rock', (60, 40))
    R = [[q + Vector((0, 0, rnd.uniform(-.05, .05))) for q in hring((0, 0, z), rx, ry, 8, .5, .4, [1 + rnd.uniform(-.07, .07) for _ in range(8)])] for z, rx, ry in ((0, 1.2, .66), (.9, 1.26, .7), (1.8, 1.32, .72), (2.35, 1.38, .75))]   # a squarish block, chamfered corners
    fskin(s, R, (0, 0, 1.2))
    top = [Vector((q.x * 1.08, q.y * 1.1, 2.75 + rnd.uniform(-.06, .08))) for q in R[-1]]
    lip = [Vector((q.x * 1.04, q.y * 1.04, q.z - .5 + rnd.uniform(-.06, .06))) for q in top]
    skin(part('grass_side', (48, 14)), [lip, top], FULL)
    flat(part('grass_top', (30, 22)), top, FULL)
    what, tags, solid = 'cliff piece: a wide rock block with cracked vertical faces under a thick overhanging grass cap', ['cliff', 'rock', 'ledge', 'mountain', 'wall', 'terrain', 'nature'], [1.6, 2.6, 1.1]
elif NAME == 'na_island':   # floating island: wide grass disc, earth band, long rock taper to a point, a small round tree
    top = jring((0, 0, 0), 1.05, .95, 9, rnd, .08)
    lip = [Vector((q.x * 1.03, q.y * 1.03, -.22)) for q in top]
    flat(part('grass_top', (30, 26)), top, FULL); skin(part('grass_side', (40, 10)), [lip, top], FULL)
    core = [lip, jring((0, 0, -.55), .82, .74, 9, rnd, .14)]
    skin(part('earth', (34, 12)), core, FULL)
    fskin(part('rock', (42, 28)), [core[-1], jring((0, 0, -1.05), .46, .4, 9, rnd, .2), jring((0, 0, -1.45), .16, .14, 9, rnd, .2), [Vector((.06, -.04, -1.85))]], (0, 0, -.9))
    t = part('trunk', (12, 14))
    tube(t, [((.05, .05, 0), .17), ((.04, .05, .45), .11), ((.0, .06, .7), .08)], n=5)
    crown(part('crown', (30, 24)), (.0, .06, 1.08), (.52, .5, .42), ((.4, -.2, .4), (2.4, -.2, .4), (4.3, -.15, .4), (1.4, .5, .36)))
    what, tags, solid = 'small floating island: a wide grass disc on an earth band and a long rock taper to a point, one small round tree on top', ['island', 'floating island', 'sky island', 'platform', 'fantasy', 'nature'], [2.0, .1, 1.8]
elif NAME == 'na_planet':   # round sphere with a painted map
    ball(part('globe', (64, 44)), (0, 0, .5), .5, n=16, rows=10)
    what, tags, solid = 'small round planet: a ball of deep blue sea with irregular green continents and thin tan coasts', ['planet', 'globe', 'world', 'space', 'moon', 'nature'], None
else:
    raise SystemExit('unknown model ' + NAME)

P.finish(describe=what, tags=tags, solid=solid, made_for='any outdoor or space level', offcentre=NAME in ('na_tree_dead', 'na_flowers'))
