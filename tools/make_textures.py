# Tiling GREY ground / wall textures for the PS1 levels: python tools/make_textures.py
# 64x64, seamless on all four edges (everything is built on a torus: periodic noise, shapes drawn wrapped, np.roll
# for light), colour-neutral grey averaging 188 so the game tints them. Each texture = albedo variation + a height map
# lit from the top-left (painted light and shadow), posterised a little for the hand-pixelled look.
# Writes assets/textures/<name>.png + <name>.json and the 4x4 contact sheet assets/_build/_textures_contact.png.
import os, json
import numpy as np
from PIL import Image, ImageDraw
STD = 22.0
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
OUT = os.path.join(ROOT, 'assets', 'textures'); N = 64
YY, XX = np.mgrid[0:N, 0:N].astype(float)


def nz(k, seed):
    """periodic smooth noise 0..1 with k blobs across the tile"""
    r = np.random.RandomState(seed).rand(k, k); t = np.tile(r, (3, 3))
    big = np.asarray(Image.fromarray((t * 255).astype(np.uint8)).resize((N * 3, N * 3), Image.BICUBIC)) / 255.0
    return big[N:2 * N, N:2 * N]


def fbm(seed, ks=(4, 8, 16), w=(.55, .3, .15)): return sum(wi * nz(k, seed + i) for i, (k, wi) in enumerate(zip(ks, w)))


def blur(a, r=1):
    o = a.copy()
    for _ in range(r): o = (o + np.roll(o, 1, 0) + np.roll(o, -1, 0) + np.roll(o, 1, 1) + np.roll(o, -1, 1)) / 5
    return o


def light(h, k=1.0):
    """light from the top-left: + where the height rises towards the light"""
    return k * ((h - np.roll(np.roll(h, 1, 0), 1, 1)))


def cells(n, seed, jit=1.0):
    """periodic Voronoi: (id of nearest point, distance to it, distance to the edge between cells)"""
    rnd = np.random.RandomState(seed); g = int(np.ceil(np.sqrt(n))); pts = []
    for i in range(g):
        for j in range(g):
            pts.append(((i + .5 + rnd.uniform(-.5, .5) * jit) * N / g, (j + .5 + rnd.uniform(-.5, .5) * jit) * N / g))
    P = np.array(pts) % N
    dx = np.abs(XX[..., None] - P[:, 0]); dx = np.minimum(dx, N - dx); dy = np.abs(YY[..., None] - P[:, 1]); dy = np.minimum(dy, N - dy)
    d = np.sqrt(dx ** 2 + dy ** 2); o = np.sort(d, -1); return np.argmin(d, -1), o[..., 0], o[..., 1] - o[..., 0]


def spots(n, seed, rmin, rmax, rough=.35):
    """n soft wrapped patches of random sizes, edges roughened by noise: puddles, stains, patches with no single big blob"""
    i, d, e = cells(n, seed, 1.0); R = np.random.RandomState(seed + 1).uniform(rmin, rmax, i.max() + 1)[i]
    return blur(np.clip((R * (1 + rough * (fbm(seed + 2, (8, 16), (.5, .5)) - .5) * 2) - d) / 1.5, 0, 1), 1)


def wrapdraw(fn):
    """draw on a 3x3 canvas and fold it back, so every shape wraps across the edges"""
    im = Image.new('F', (N * 3, N * 3), 0.0); d = ImageDraw.Draw(im)
    for ox in (0, N, 2 * N):
        for oy in (0, N, 2 * N): fn(d, ox, oy)
    a = np.asarray(im); return np.maximum.reduce([a[y:y + N, x:x + N] for y in (0, N, 2 * N) for x in (0, N, 2 * N)])


def tone(rnd, n): return rnd.uniform(-1, 1, n)


def courses(rows, cols, seed, gap=1, jit=.08, stagger=.5):
    """running-bond blocks: (tone map, mortar mask, height map)"""
    rnd = np.random.RandomState(seed); rh = N / rows; cw = N / cols; T = np.zeros((N, N)); M = np.ones((N, N)); H = np.zeros((N, N))
    for r in range(rows):
        off = (r % 2) * stagger * cw + rnd.uniform(-jit, jit) * cw
        y0, y1 = int(r * rh), int((r + 1) * rh)
        for c in range(cols + 1):
            x0 = int(round(c * cw + off)); x1 = int(round((c + 1) * cw + off)); t = rnd.uniform(-1, 1)
            xs = np.arange(x0 + gap, x1) % N; ys = np.arange(y0 + gap, y1)
            T[np.ix_(ys, xs)] = t; M[np.ix_(ys, xs)] = 0
            H[np.ix_(ys, xs)] = 1
    return T, M, H


# ---------------------------------------------------------------- the textures: each returns a float image around 0
def grass():
    rnd = np.random.RandomState(1); b = 14 * (fbm(1) - .5)
    B = [(x, y, rnd.uniform(-1.5, 1.5), rnd.uniform(2, 4)) for x, y in rnd.uniform(0, N, (380, 2))]   # the same blades at every offset
    L = wrapdraw(lambda d, ox, oy: [d.line([ox + x, oy + y, ox + x + dx, oy + y - dy], fill=1.0, width=1) for x, y, dx, dy in B[::2]])
    D = wrapdraw(lambda d, ox, oy: [d.line([ox + x, oy + y, ox + x + .8, oy + y - 3], fill=1.0, width=1) for x, y in np.random.RandomState(4).uniform(0, N, (220, 2))])
    return b + 16 * L - 16 * D


def long_grass():
    b = 10 * (fbm(11) - .5); r = np.random.RandomState(12)
    B = [(x, y, r.uniform(-3, 3), r.uniform(7, 13), r.uniform(.5, 1)) for x, y in r.uniform(0, N, (140, 2))]
    L = wrapdraw(lambda d, ox, oy: [d.line([ox + x, oy + y, ox + x + lean, oy + y - ln], fill=float(v), width=1) for x, y, lean, ln, v in B])
    shade = ((YY % 16) / 16)   # clumps darker at their roots
    return b + 26 * L - 22 * (1 - L) * (fbm(13, (8, 16, 32), (.4, .35, .25)) > .52)


def dirt():
    h = fbm(21, (4, 8, 16, 32), (.4, .3, .2, .1)); pebbles = cells(30, 22)[1] < 1.6
    return 26 * (h - .5) + light(blur(h), 60) + 18 * pebbles - 8 * np.roll(pebbles, -1, 0)


def mud():
    h = fbm(31, (6, 12, 24), (.5, .3, .2)); puddle = spots(12, 34, 1.5, 6.5); ruts = 10 * np.sin(XX / N * 2 * np.pi * 3 + 3 * fbm(32, (4,), (1,)))
    return 18 * (h - .5) - 22 * puddle + 22 * puddle * (fbm(33, (16,), (1,)) > .7) + light(h, 70) + .4 * ruts


def sand():
    rip = np.sin((YY + 6 * fbm(41, (4,), (1,)) * 4) / N * 2 * np.pi * 6); h = .5 * rip + fbm(42, (8, 32), (.6, .4))
    grain = np.random.RandomState(43).randint(-1, 2, (N, N)) * 6
    return 8 * rip + light(h, 18) + grain


def snow():
    h = fbm(51, (4, 8, 16), (.5, .3, .2)); h = blur(h, 2); sp = (np.random.RandomState(52).rand(N, N) > .988) * 1.0
    drift = blur(spots(6, 53, 5, 12, .4), 2)
    return 14 * (h - .5) + light(blur(h + .2 * drift, 1), 80) + 8 * drift + 40 * sp


def gravel():
    i, d, e = cells(140, 61); t = tone(np.random.RandomState(62), 150)[i]; h = np.clip(1 - d / 3.6, 0, 1)
    return 16 * t * (e > .8) + light(h, 34) - 34 * (e < .8) + 10 * h + 6 * (fbm(63, (8, 16), (.5, .5)) - .5)


def cobblestone():
    i, d, e = cells(16, 71, .7); t = tone(np.random.RandomState(72), 20)[i]; h = np.sqrt(np.clip(e / 4, 0, 1))
    return 12 * t + 18 * h + light(h, 30) - 40 * (e < 1.2) + 6 * (fbm(73) - .5)


def flagstone():
    i, d, e = cells(7, 81, .9); t = tone(np.random.RandomState(82), 10)[i]; h = np.clip(e / 2, 0, 1)
    cr = wrapdraw(lambda dr, ox, oy: [dr.line([ox + a, oy + b, ox + a + 7, oy + b + 4, ox + a + 9, oy + b + 10], fill=1.0, width=1) for a, b in ((10, 20), (40, 44))])
    return 10 * t + light(h, 26) - 44 * (e < 1.3) + 10 * (fbm(83) - .5) - 14 * cr


def brick():
    T, M, H = courses(8, 4, 91, gap=1, jit=0); H = blur(H)
    return 12 * T + light(H, 26) - 48 * M + 8 * (fbm(92, (8, 32), (.5, .5)) - .5)


def stone_wall():
    T, M, H = courses(4, 2, 101, gap=1, jit=.12, stagger=.45); H = blur(H, 2) * (.6 + .4 * fbm(102, (8, 16), (.5, .5)))
    return 14 * T + light(H, 40) - 34 * M + 12 * (fbm(103) - .5)


def plaster():
    h = fbm(111, (4, 8, 16, 32), (.4, .3, .2, .1)); stains = spots(10, 112, 1.0, 5.5, .5)
    return 16 * (h - .5) + light(h, 40) - 24 * stains + 8 * np.roll(np.roll(stains, 1, 0), 1, 1) * (1 - stains)


def wood_planks():
    rnd = np.random.RandomState(121); w = 16; T = np.zeros((N, N)); seam = np.zeros((N, N))
    for k in range(N // w):
        T[k * w:(k + 1) * w] = rnd.uniform(-1, 1); off = rnd.randint(0, N); seam[k * w:(k + 1) * w, off] = 1
    seam[::w] = 1; grain = np.sin(XX / N * 2 * np.pi * 2 + 7 * fbm(122, (4, 8), (.6, .4)) + YY * .9)
    H = 1 - seam; H = blur(H)
    return 12 * T + 7 * grain + light(H, 30) - 30 * seam + 8 * ((np.random.RandomState(123).rand(N, N) > .985) * -1)


def wood_shingles():
    T, M, H = courses(4, 4, 131, gap=1, jit=.15, stagger=.5); v = (YY % 16) / 16
    return 12 * T + 26 * v - 16 - 28 * M + 6 * np.sin(XX * 1.3 + 4 * fbm(132)) * (1 - M)


def clay_tiles():
    u = (XX % 16) / 16; v = (YY % 16) / 16; row = (YY // 16) % 2
    barrel = np.cos((u - .5) * np.pi) ** 1.5; lip = (v > .82)
    return 30 * barrel - 18 + 18 * (v - .5) - 26 * lip + 10 * (fbm(141) - .5) + 4 * row


def thatch():
    rnd = np.random.RandomState(151)
    B = [(x, y, rnd.uniform(-1, 1), rnd.uniform(6, 12), rnd.uniform(.4, 1)) for x, y in np.random.RandomState(152).uniform(0, N, (260, 2))]
    L = wrapdraw(lambda d, ox, oy: [d.line([ox + x, oy + y, ox + x + dx, oy + y + dy], fill=float(v), width=1) for x, y, dx, dy, v in B])
    band = ((YY % 21.333) / 21.333) ** 2
    return 26 * L - 12 + 28 * band - 18 * (band < .08)


def bark():
    rid = np.abs(np.sin((XX + 5 * fbm(161, (4, 8), (.6, .4)) * 4) / N * 2 * np.pi * 6)); h = rid + .3 * fbm(162, (8, 32), (.5, .5))
    cracks = (rid < .18)
    return 22 * (h - .7) + light(blur(h), 30) - 26 * cracks


def rock_face():
    i, d, e = cells(20, 171, 1.0); t = tone(np.random.RandomState(172), 30)[i] * .7; h = fbm(173, (8, 16, 32), (.4, .35, .25)) + .4 * t
    strata = np.sin(YY / N * 2 * np.pi * 4 + 2 * fbm(174, (4,), (1,)))
    return 16 * t + light(blur(h, 2), 90) - 30 * (e < 1.0) + 6 * strata


def metal_plate():
    u = XX % 32; v = YY % 32; seam = (u < 1) | (v < 1); riv = np.zeros((N, N))
    for cx in (4, 28):
        for cy in (4, 28): riv += ((u - cx) ** 2 + (v - cy) ** 2 < 2.3)
    scr = 6 * (fbm(181, (4, 16), (.5, .5)) - .5) + 3 * np.sin(XX * 2.1 + YY * .4)
    return scr - 34 * seam + 14 * np.roll(seam, 1, 1) + 20 * riv - 14 * np.roll(np.roll(riv, -1, 0), -1, 1)


def metal_grate():
    u = XX % 8; v = YY % 16; hole = (u > 1) & (u < 7) & (v > 2) & (v < 14) & ~((v > 7) & (v < 9))
    frame = (XX % 32 < 2) | (YY % 32 < 2)
    return -50 * (hole & ~frame) + 12 * (np.roll(hole, 1, 0) & ~hole) - 10 * (np.roll(hole, -1, 0) & ~hole) + 10 * frame + 6 * (fbm(191) - .5)


def scifi_panel():
    def f(d, ox, oy):
        d.rectangle([ox + 1, oy + 1, ox + 30, oy + 30], outline=1.0); d.rectangle([ox + 33, oy + 1, ox + 62, oy + 14], outline=1.0)
        d.rectangle([ox + 33, oy + 17, ox + 62, oy + 30], outline=1.0); d.rectangle([ox + 1, oy + 33, ox + 62, oy + 62], outline=1.0)
        d.rectangle([ox + 8, oy + 40, ox + 56, oy + 44], fill=.6); d.rectangle([ox + 8, oy + 50, ox + 30, oy + 54], fill=.6)
        for k in range(4): d.line([ox + 37 + k * 6, oy + 5, ox + 37 + k * 6, oy + 10], fill=.8)
        d.rectangle([ox + 10, oy + 10, ox + 21, oy + 21], fill=.4)
    L = wrapdraw(f); g = (L == 1.0) * 1.0; inset = (L > .3) & (L < .9)
    return -34 * g + 14 * np.roll(np.roll(g, 1, 0), 1, 1) - 18 * inset + 10 * np.roll(inset, -1, 0) * ~inset + 5 * (fbm(201, (8, 32), (.5, .5)) - .5)


def concrete():
    h = fbm(211, (4, 8, 16, 32), (.4, .3, .2, .1)); pores = (np.random.RandomState(212).rand(N, N) > .96)
    joint = (XX % 64 < 1) | (YY % 64 < 1)
    return 14 * (h - .5) - 18 * pores + 6 * np.roll(pores, 1, 0) - 24 * joint + light(h, 14)


def asphalt():
    g = np.random.RandomState(221).randint(-3, 4, (N, N)) * 5.0; pale = (np.random.RandomState(222).rand(N, N) > .94) * 22
    patch = spots(9, 223, 1.5, 6.0, .3)
    return blur(g, 1) * 1.6 + pale - 14 * patch + 6 * (fbm(224) - .5)


def water():
    a = fbm(231, (4, 8), (.6, .4)); w = fbm(232, (4, 8), (.6, .4))
    r = np.sin((YY + 22 * a + 4 * np.sin(XX / N * 2 * np.pi)) / N * 2 * np.pi * 4)        # long wavy crests across the tile
    crest = (r > .93) & (w > .42); trough = (r < -.9) & (w < .6)
    return 10 * (w - .5) + 8 * r + 30 * crest - 14 * trough


# ---------------------------------------------------------------- block sandbox textures (one block face = one tile)
# Cut-outs (ladder, wheat): texel 0 is a hole (ps1_voxel.gdshader discards it on small boxes), the rest stays >= 70.
def _wdist(px, py):
    """periodic distance from every pixel to (px, py), with the signed offsets"""
    dx = (XX - px + N / 2) % N - N / 2; dy = (YY - py + N / 2) % N - N / 2; return np.sqrt(dx * dx + dy * dy), dx, dy


def melt():
    """still lava under a crust (try 3). One picture over 2 x 2 blocks (voxel.gd spans melt's top face by world
    position). Ten plates of clearly different sizes (a weighted periodic Voronoi on a jittered 4 x 3 grid, two left
    out), each a strongly shaded dome (lit upper-left, dark lower-right) with a stepped, chipped dark rim; cracks thin
    everywhere (hairline to 2 px, never wider at junctions); three small round hot pools sitting in cracks at uneven
    places. About 85% of the picture is dark crust. Kept dark: the block glows (tint x 2, no shading)"""
    r = np.random.RandomState(241); P = []
    for k in r.permutation(12)[:10]:
        P.append(((k % 4 + .5 + r.uniform(-.32, .32)) * N / 4, (k // 4 + .5 + r.uniform(-.32, .32)) * N / 3))
    w = r.uniform(0, 5, len(P))   # weights: plates of clearly different sizes
    D = np.stack([_wdist(x, y)[0] - wk for (x, y), wk in zip(P, w)], -1); o = np.sort(D, -1); i = np.argmin(D, -1)
    e = (o[..., 1] - o[..., 0]) / 2   # distance to the nearest crack
    R = np.array([max(e[i == k].max(), 1) for k in range(len(P))])[i]
    lumps = fbm(243, (8, 16, 32), (.45, .35, .2))
    h = np.sqrt(np.clip(e / R, 0, 1)) + .25 * lumps   # a dome per plate, lumpy
    crust = 60 + 8 * tone(np.random.RandomState(242), len(P))[i] + np.clip(light(blur(h, 1), 700), -36, 48) + 14 * (lumps - .5)
    cw = .22 + .58 * np.clip((fbm(246, (2, 4), (.7, .3)) - .35) * 3, 0, 1)   # crack half-width: hairline .. under 1 px (2 px across at most)
    rough = nz(16, 247)
    a = np.where(e < cw + 2.2 + .8 * (rough > .6), 44, crust)   # outer step of the broken rim
    a = np.where(e < cw + 1.0 + .6 * (rough > .5), 30, a)   # inner step, darkest, right at the crack
    a = np.where(e < cw, 200 - 40 * (e / np.maximum(cw, .01)) - 20 * (cw < .5), a)
    on = np.argwhere(e < .5); pick = []
    for j in np.random.RandomState(248).permutation(len(on)):   # three pools in cracks, far apart, away from junctions
        y, x = on[j]
        if (o[y, x, 2] - o[y, x, 0]) / 2 > 6 and all(min(abs(x - qx), N - abs(x - qx)) + min(abs(y - qy), N - abs(y - qy)) > 22 for qx, qy in pick):
            pick.append((x, y))
        if len(pick) == 3: break
    for (x, y), rad in zip(pick, (2.6, 2.2, 1.9)):
        q = _wdist(x, y)[0]; a = np.where((q >= rad) & (q < rad + 1), np.maximum(a, 140), a); a = np.where(q < rad, 222 - 10 * (q / rad), a)
    return np.clip(np.round(a / 6) * 6, 30, 232)


def slag():
    """porous furnace clinker (try 2): the full grey range. Large light and dark masses (ridges and hollows) lit from
    the top-left, eight craters of mixed sizes (shaded bowl: the inner wall facing the light is dark, the far wall lit;
    a bright lip on the near side, a shadow on the far side), fine pores and two pale glassy streaks"""
    m = fbm(251, (2, 4, 8), (.5, .3, .2)); lump = np.sqrt(np.clip(cells(14, 252, 1.0)[2] / 5, 0, 1))
    hgt = 1.4 * m + .5 * lump
    a = 200 + 190 * (m - .5) + light(blur(hgt, 1), 320) + 10 * (fbm(253, (16, 32), (.5, .5)) - .5)
    r = np.random.RandomState(254)
    spots = [((k % 3 + .5 + r.uniform(-.3, .3)) * N / 3, (k // 3 + .5 + r.uniform(-.3, .3)) * N / 3) for k in r.permutation(9)[:8]]   # spread out
    for rad, (x, y) in zip((8.5, 7, 5.5, 4.5, 4, 3.2, 2.6, 2.2), spots):
        q, dx, dy = _wdist(x, y); side = np.clip((dx + dy) / (rad * 1.41), -1, 1)   # -1 near the light, +1 away
        lip = (q >= rad) & (q < rad + max(1.4, rad * .3))
        a = np.where(lip, np.where(side < 0, 244, 128), a)
        a = np.where(q < rad, 96 + 70 * side * np.clip(q / rad, 0, 1) - 20 * (q < rad * .45), a)
    for x, y, rad in r.uniform((0, 0, .7), (N, N, 1.4), (26, 3)):   # fine pores
        q, dx, dy = _wdist(x, y); a = np.where(q < rad, 70, a); a = np.where((q >= rad) & (q < rad + 1) & (dx + dy > 0), 214, a)
    glaze = wrapdraw(lambda dr, ox, oy: [dr.line([ox + a0, oy + b0, ox + a0 + 8, oy + b0 - 3, ox + a0 + 15, oy + b0 - 2, ox + a0 + 22, oy + b0 - 6], fill=1.0, width=2) for a0, b0 in ((8, 22), (36, 52))])
    a = np.where(np.roll(glaze, -2, 0) > .5, 112, a); a = np.where(glaze > .5, 250 - 14 * (np.roll(glaze, 1, 1) < .5), a)
    return np.clip(np.round(a / 6) * 6, 40, 250)


def _cut(canvas_h, draw):
    """draw on a black 64 x canvas_h canvas (true aspect of the panel), then squash it to 64 x 64 (the game stretches it back)"""
    im = Image.new('L', (N, canvas_h), 0); draw(ImageDraw.Draw(im), np.random.RandomState(canvas_h))
    return np.asarray(im.resize((N, N), Image.NEAREST), float)


def _curve(d, pts, g, w):
    """a blade or stalk: lit line with a shaded line one pixel right of its lower half"""
    d.line([tuple(p) for p in pts[:len(pts) // 2 + 1]], fill=int(g - 28), width=w + 1)
    d.line([tuple(p) for p in pts], fill=int(g), width=w)


def _leaf(d, x, y, L, s, lift, g):
    """a leaf from (x, y): rises, then arches out to side s (droops when lift is large)"""
    t = np.linspace(0, 1, 9); _curve(d, np.c_[x + s * L * (.12 * t + .6 * t * t), y - L * (t - lift * t * t)], g, 2)


def _ear(d, x, y, n, droop, ripe):
    """an ear of grain from the stalk tip (x, y): pairs of kernels along a path that bends over by droop, whiskers out of it"""
    ang = 0.0; px, py = x, y
    for m in range(n):
        ang = droop * m / max(1, n - 1); dx, dy = np.sin(ang), -np.cos(ang); qx, qy = -dy, dx
        for side, g in ((-1, 236), (1, 176)):   # two kernels side by side, the left one lit
            cx, cy = px + side * 1.6 * qx, py + side * 1.6 * qy; d.ellipse([cx - 1.7, cy - 1.7, cx + 1.7, cy + 1.7], fill=g)
        d.point([px - 2 * qx, py - 2 * qy - 1], fill=252)
        if ripe or m > n - 3:
            d.line([px - 2 * qx, py, px - 2 * qx + 5 * dx - 3 * qx, py + 5 * dy - 3 * qy], fill=212); d.line([px + 2 * qx, py, px + 2 * qx + 5 * dx + 3 * qx, py + 5 * dy + 3 * qy], fill=190)
        px += 2.6 * dx; py += 2.6 * dy


def _plants(d, r, h, n, leaves, ear, droop, ripe):
    for k in range(n):
        x = (k + .5 + r.uniform(-.2, .2)) * N / n; top = h * r.uniform(.05, .2) + ear * (2.6 if droop < 1 else 1.3)   # room for the ear above the tip
        lean = r.uniform(-4, 4); t = np.linspace(0, 1, 9); stalk = np.c_[x + lean * t * t, h - (h - top) * t]
        for j in range(leaves):
            s = (-1) ** (j + k); y0 = h - 1 - j * (h - top) * .22
            _leaf(d, x + lean * ((h - y0) / h) ** 2, y0, r.uniform(.45, .7) * h, s, r.uniform(.3, .6) if not ripe else r.uniform(.9, 1.3), 168 + 20 * (j % 2))
        if ear:
            _curve(d, stalk, 200, 2)
            _ear(d, stalk[-1, 0], stalk[-1, 1], ear, droop * (1 if lean >= 0 else -1), ripe)


def _fan(d, r, x, y, L, n, spread):
    """young cereal (try 2): n thin upright blades fanning from one point, curling a little, darker at the root and
    lighter towards the tips"""
    for j in range(n):
        ang = -spread + 2 * spread * j / (n - 1) + r.uniform(-.08, .08); curl = r.uniform(-.25, .25) * L; ln = L * r.uniform(.75, 1.0)
        pts = [(x + np.sin(ang) * ln * t + curl * t * t, y - np.cos(ang) * ln * t) for t in np.linspace(0, 1, 7)]
        for k in range(6):
            d.line([pts[k], pts[k + 1]], fill=int(176 + 13 * k), width=2)


def wheat_0():   # short sprouts: three fans of five thin upright blades
    return _cut(24, lambda d, r: [_fan(d, r, x, 23, r.uniform(19, 23), 4, .24) for x in (11, 32, 53) + r.uniform(-2, 2, 3)])
def wheat_1():   # twice as tall: three fans of six blades
    return _cut(38, lambda d, r: [_fan(d, r, x, 37, r.uniform(32, 37), 5, .26) for x in (11, 32, 53) + r.uniform(-2, 2, 3)])
def wheat_2(): return _cut(53, lambda d, r: _plants(d, r, 53, 4, 3, 5, .3, False))
def wheat_3(): return _cut(68, lambda d, r: _plants(d, r, 68, 4, 2, 7, 1.6, True))


def ladder():
    """two round poles set in from the sides, three rungs a block that poke past them, rope lashings at each crossing"""
    a = np.zeros((N, N)); r = np.random.RandomState(261)
    for x0 in (11, 44):   # a pole 9 px round: lit on the left, dark on the right
        for c in range(9): a[:, x0 + c] = 200 + 30 * np.cos((c - 2) / 9 * np.pi) - 40 * (c > 6)
        a[:, x0 + 2] += 6 * np.sin(YY[:, 0] / N * 2 * np.pi * 3)
        for ky in r.randint(0, N, 2): a[ky:ky + 3, x0 + 3:x0 + 6] = 120   # knots
    for y0 in (6, 27, 48):   # a rung 6 px: lit top, shadow under, 5 px stubs past the poles
        for c in range(6): a[y0 + c, 6:58] = 214 - 14 * c + 4 * np.sin(np.arange(6, 58) * .7)
        a[y0 + 6, 6:58] = np.where(a[y0 + 6, 6:58] > 0, 130, 0)
        for x0 in (11, 44):   # lashing: rope wound diagonally round the crossing
            for k in range(-1, 9): a[y0 - 1 + k % 8, x0 + max(0, k):x0 + min(9, k + 3)] = 236 if k % 2 else 158
    return a


def door():
    """a plank door two blocks high (64 x 128 drawn, squashed to 64 x 64; the game spans it over both halves):
    a frame of stiles and three rails round vertical boards, iron strap hinges left, a ring pull, a round peephole"""
    W, Hh = N, 2 * N; r = np.random.RandomState(271); yy, xx = np.mgrid[0:Hh, 0:W].astype(float)
    boards = (xx - 6) // 13; tone_b = r.uniform(-1, 1, 6)[np.clip(boards, 0, 5).astype(int)]
    grain = np.sin(yy * .35 + 5 * np.asarray(Image.fromarray((r.rand(8, 4) * 255).astype(np.uint8)).resize((W, Hh), Image.BICUBIC)) / 255.0 + xx * 1.7)
    a = 186 + 12 * tone_b + 7 * grain
    a -= 34 * (((xx - 6) % 13 < 1) & (xx > 6) & (xx < 58))   # grooves between boards
    frame = (xx < 7) | (xx >= 57) | (yy < 7) | (yy >= 117) | ((yy >= 58) & (yy < 68))
    a = np.where(frame, 204 + 6 * np.sin(xx * .9 + yy * .2), a)
    edge_in = (((xx == 7) | (xx == 56)) & ~frame) | (((yy == 7) | (yy == 68)) & ~frame)
    a -= 44 * edge_in   # shadow where the boards sit below the frame
    a += 20 * (((yy == 57) | (yy == 116)) & ~((xx < 7) | (xx >= 57)))   # lit lower edge of the panels' rails
    a = np.where((xx == 0) | (yy == 0), 228, a); a = np.where((xx == W - 1) | (yy == Hh - 1), 120, a)   # outer bevel
    for hy in (18, 98):   # iron strap hinges: tapering straps from the left with rivets
        strap = (xx < 42) & (np.abs(yy - hy) < 4 - xx / 16)
        a = np.where(strap, 92 + 14 * (yy < hy), a); a = np.where(strap & (np.abs(yy - hy) < 1) & (xx % 9 == 4), 170, a)
        a = np.where((xx < 4) & (np.abs(yy - hy) < 6), 84, a)
    py, px = 30, 32   # round peephole with an iron ring
    q = (yy - py) ** 2 + (xx - px) ** 2
    a = np.where(q < 42, 96, a); a = np.where(q < 20, 70 + 40 * ((yy - py) < -1), a); a = np.where((q >= 30) & (q < 42) & (yy < py), 150, a)
    hy, hx = 63, 50   # ring pull on a back plate, on the middle rail
    a = np.where((np.abs(yy - hy) < 6) & (np.abs(xx - hx) < 3), 104, a)
    q = (yy - hy - 5) ** 2 + (xx - hx) ** 2
    a = np.where((q > 9) & (q < 22), 88, a); a = np.where((q > 9) & (q < 22) & (xx < hx) & (yy < hy + 5), 178, a)
    a = np.where((xx >= 7) & (xx < 57) & (yy > 108) & (yy < 117) & (r.rand(Hh, W) > .7), a - 18, a)   # scuffs at the foot
    a = np.round(a / 6) * 6
    return np.asarray(Image.fromarray(np.clip(a, 70, 250).astype(np.uint8)).resize((N, N), Image.BOX), float)


def glass():
    """what the voxel shader keeps of glass: the outer 7% (a bevelled metal frame, riveted corners) and two streaks
    sampled from the bright middle (the rest is cut away in the game; the item picture shows it)"""
    e = np.minimum(np.minimum(XX, N - 1 - XX), np.minimum(YY, N - 1 - YY))
    a = 208 + 18 * (1 - (XX + YY) / (2 * N)) + 26 * np.clip(1 - np.abs((XX - YY) / N - .1) * 6, 0, 1) + 6 * (fbm(281, (4, 8), (.6, .4)) - .5)
    a = np.where(e < 1, 110, a)
    a = np.where((e >= 1) & (e < 3), np.where(np.minimum(XX, YY) < np.minimum(N - 1 - XX, N - 1 - YY), 232, 140), a)   # bevel: top and left lit, bottom and right in shade
    a = np.where((e >= 3) & (e < 4), 176, a); a = np.where((e >= 4) & (e < 5), 100, a)
    cor = ((np.minimum(XX, N - 1 - XX) - 2) ** 2 + (np.minimum(YY, N - 1 - YY) - 2) ** 2) < 2.5
    a = np.where(cor, 248, a)
    return np.clip(np.round(a / 6) * 6, 70, 252)


BLOCK_SET = [  # name, function, how it repeats (all = every edge, v = up and down only, none = one picture), describe, tags, score
    ('melt', melt, 'all', 'still lava over 2 x 2 blocks: domed crust plates of mixed sizes with chipped rims, thin cracks, three small round hot pools (glows)', ['lava', 'magma', 'molten', 'fire', 'underworld', 'liquid']),
    ('slag', slag, 'all', 'furnace slag: lumpy clinker with ridges and hollows, craters of mixed sizes with lit lips, fine pores, glassy streaks', ['slag', 'clinker', 'volcanic', 'pumice', 'rock', 'underworld']),
    ('wheat_0', wheat_0, 'none', 'cut-out crop stage 1: three short fans of thin upright blades', ['crop', 'wheat', 'sprout', 'farm', 'plant']),
    ('wheat_1', wheat_1, 'none', 'cut-out crop stage 2: three taller fans of thin upright blades', ['crop', 'wheat', 'stalk', 'farm', 'plant']),
    ('wheat_2', wheat_2, 'none', 'cut-out crop stage 3: stalks with young ears of grain', ['crop', 'wheat', 'grain', 'farm', 'plant']),
    ('wheat_3', wheat_3, 'none', 'cut-out crop stage 4: ripe stalks with heavy drooping whiskered ears', ['crop', 'wheat', 'grain', 'ripe', 'farm', 'plant']),
    ('door', door, 'none', 'plank door two blocks high: framed vertical boards, strap hinges, ring pull, round peephole', ['door', 'wood', 'planks', 'hinges', 'cottage']),
    ('ladder', ladder, 'v', 'cut-out ladder: two round poles, three rungs a block poking past them, rope lashings', ['ladder', 'climb', 'wood', 'poles', 'rungs']),
    ('glass', glass, 'all', 'glass block: bevelled metal frame with riveted corners round a bright pane (the game cuts the middle away)', ['glass', 'window', 'pane', 'frame']),
]
BLOCK_SCORES = dict(melt=82, slag=82, wheat_0=80, wheat_1=80, wheat_2=81, wheat_3=82, door=83, ladder=83, glass=80)


SET = [  # name, function, tile metres, describe, tags, score
    ('grass', grass, 2.0, 'short lawn grass, mottled turf with fine blade flecks', ['grass', 'lawn', 'turf', 'field', 'meadow', 'ground']),
    ('long_grass', long_grass, 2.0, 'long wild grass, tall leaning blades in clumps, dark between', ['grass', 'long grass', 'meadow', 'wild', 'savanna', 'ground']),
    ('dirt', dirt, 2.0, 'bare earth path, lumpy soil with small pebbles', ['dirt', 'earth', 'soil', 'path', 'farm', 'ground']),
    ('mud', mud, 2.0, 'wet mud with puddle hollows and wheel ruts', ['mud', 'swamp', 'bog', 'wet', 'farm', 'ground']),
    ('sand', sand, 2.0, 'sand with wind ripples and fine grain', ['sand', 'beach', 'desert', 'dune', 'ground']),
    ('snow', snow, 2.0, 'soft drifted snow, gentle mounds and sparkle', ['snow', 'winter', 'ice', 'tundra', 'ground']),
    ('gravel', gravel, 1.0, 'loose gravel, many small rounded stones', ['gravel', 'stones', 'path', 'drive', 'ground']),
    ('cobblestone', cobblestone, 1.5, 'cobblestone paving, rounded setts with deep joints', ['cobblestone', 'cobbles', 'street', 'medieval', 'town', 'floor']),
    ('flagstone', flagstone, 2.0, 'flagstone paving, big irregular flat slabs with cracks', ['flagstone', 'paving', 'slabs', 'courtyard', 'dungeon', 'floor']),
    ('brick', brick, 1.0, 'brick wall, running bond courses with mortar joints', ['brick', 'wall', 'building', 'city', 'house']),
    ('stone_block_wall', stone_wall, 2.0, 'stone block wall, large dressed blocks in courses', ['stone', 'blocks', 'wall', 'castle', 'masonry', 'dungeon']),
    ('plaster', plaster, 2.0, 'rough plaster render wall with stains', ['plaster', 'render', 'stucco', 'wall', 'house']),
    ('wood_planks', wood_planks, 2.0, 'wooden floorboards, long planks with grain and staggered butt joints', ['wood', 'planks', 'boards', 'floor', 'deck', 'cabin']),
    ('wood_shingle_roof', wood_shingles, 2.0, 'wooden shingle roof, overlapping rows of split shakes', ['roof', 'shingles', 'shakes', 'wood', 'cottage']),
    ('clay_roof_tile', clay_tiles, 1.5, 'clay barrel roof tiles in rows with overlapping lips', ['roof', 'tiles', 'clay', 'terracotta', 'villa']),
    ('thatch', thatch, 2.0, 'thatched roof straw in combed layers', ['thatch', 'straw', 'roof', 'cottage', 'village', 'farm']),
    ('bark', bark, 1.0, 'tree bark, deep vertical ridges and cracks', ['bark', 'tree', 'trunk', 'wood', 'forest']),
    ('rock_face', rock_face, 3.0, 'rock face, cracked angular planes with faint strata', ['rock', 'cliff', 'stone', 'mountain', 'cave', 'wall']),
    ('metal_plate', metal_plate, 2.0, 'riveted steel plates with seams', ['metal', 'steel', 'plate', 'rivets', 'industrial', 'ship']),
    ('metal_grate', metal_grate, 1.0, 'grated metal floor, slotted grille in a frame', ['metal', 'grate', 'grille', 'floor', 'catwalk', 'industrial', 'sci-fi']),
    ('scifi_panel', scifi_panel, 2.0, 'sci-fi wall panels, inset rectangles, vents and recessed strips', ['sci-fi', 'panel', 'spaceship', 'station', 'wall', 'futuristic']),
    ('concrete', concrete, 3.0, 'poured concrete with pores and expansion joints', ['concrete', 'cement', 'floor', 'wall', 'city', 'bunker']),
    ('asphalt', asphalt, 3.0, 'asphalt road surface, fine aggregate with patches', ['asphalt', 'tarmac', 'road', 'street', 'city', 'racing']),
    ('water_ripple', water, 3.0, 'water surface with ripples and glints', ['water', 'ripples', 'lake', 'river', 'sea', 'pond']),
]
# judged on the 4x4 contact sheet (second pass): no seams; standard deviation about 22 on every texture; puddles,
# stains and patches are scattered spots of many sizes, so no single blob repeats per tile
SCORES = dict(grass=92, long_grass=91, dirt=92, mud=91, sand=92, snow=91, gravel=92, cobblestone=93, flagstone=92, brick=93,
              stone_block_wall=93, plaster=91, wood_planks=92, wood_shingle_roof=92, clay_roof_tile=92, thatch=91, bark=92, rock_face=91,
              metal_plate=92, metal_grate=92, scifi_panel=92, concrete=91, asphalt=91, water_ripple=91)


def finish(a):
    """centre on 188 grey, gentle posterise (steps of 6) for the hand-pixelled look"""
    a = a - a.mean(); a = a * float(np.clip(STD / (a.std() + 1e-6), .8, 4.0))   # game multiplies by a colour: keep the range wide
    a = a + 188; a = np.round(a / 6) * 6; a = a - a.mean() + 188
    return np.clip(a, 70, 250).astype(np.uint8)


def main():
    os.makedirs(OUT, exist_ok=True); tiles = []
    for name, fn, tile_m, desc, tags in SET:
        a = finish(np.asarray(fn(), float)); assert a.shape == (N, N)
        # self-check: seamless (edge rows differ no more than inner neighbour rows) and grey near 188
        f = a.astype(float); inner = np.abs(np.diff(f, axis=0)).mean(1).max(); edge = np.abs(f[0] - f[-1]).mean()   # wrap step no worse than the worst inner step
        inner_x = np.abs(np.diff(f, axis=1)).mean(0).max(); edge_x = np.abs(f[:, 0] - f[:, -1]).mean()
        assert edge < inner * 1.1 + 2 and edge_x < inner_x * 1.1 + 2, '%s seam %.1f/%.1f %.1f/%.1f' % (name, edge, inner, edge_x, inner_x)
        assert abs(a.mean() - 188) < 3 and a.std() > 4, name
        im = Image.fromarray(a).convert('RGB'); im.save(os.path.join(OUT, name + '.png'))
        json.dump(dict(name=name, kind='texture', path='res://assets/textures/%s.png' % name, describe=desc, tags=tags, tile_m=tile_m, score=SCORES[name]),
                  open(os.path.join(OUT, name + '.json'), 'w'), indent=1)
        tiles.append((name, Image.fromarray(np.tile(a, (4, 4))).resize((N * 4 * 2, N * 4 * 2), Image.NEAREST)))
        print(name, 'mean %.1f std %.1f seam %.1f/%.1f' % (a.mean(), a.std(), edge, inner))
    for name, fn, wrap, desc, tags in BLOCK_SET:   # block faces: own value range (glow, slag's full relief, cut-out holes at 0), no recentring
        a = np.asarray(fn(), float); a = np.where(a <= 0, 0, np.clip(np.round(a), 30 if name == 'melt' else 40 if name == 'slag' else 110 if name.startswith('wheat') else 70, 252)).astype(np.uint8)
        f = a.astype(float); assert a.shape == (N, N) and f.std() > 4, name
        if wrap in ('all', 'v'):
            assert np.abs(f[0] - f[-1]).mean() < np.abs(np.diff(f, axis=0)).mean(1).max() * 1.1 + 2, name + ' seam up/down'
        if wrap == 'all' and name != 'glass':   # glass is one framed pane a block, its frame meets the next one's
            assert np.abs(f[:, 0] - f[:, -1]).mean() < np.abs(np.diff(f, axis=1)).mean(0).max() * 1.1 + 2, name + ' seam sideways'
        Image.fromarray(a).convert('RGB').save(os.path.join(OUT, name + '.png'))
        json.dump(dict(name=name, kind='texture', path='res://assets/textures/%s.png' % name, describe=desc, tags=tags, tile_m=1.0, score=BLOCK_SCORES[name]),
                  open(os.path.join(OUT, name + '.json'), 'w'), indent=1)
        tiles.append((name, Image.fromarray(np.tile(a, (4, 4) if wrap == 'all' else (4, 1) if wrap == 'v' else (1, 1))).resize((N * 8, N * 8) if wrap == 'all' else (N * 2, N * 8) if wrap == 'v' else (N * 8, N * 8), Image.NEAREST)))
        print(name, 'mean %.1f std %.1f holes %.0f%%' % (f[f > 0].mean(), f.std(), 100 * (f == 0).mean()))
    cols = 6; C = N * 8 + 8; sheet = Image.new('RGB', (C * cols, (C + 14) * ((len(tiles) + cols - 1) // cols)), (60, 64, 72)); d = ImageDraw.Draw(sheet)
    for k, (name, t) in enumerate(tiles):
        x, y = (k % cols) * C + 4, (k // cols) * (C + 14) + 4; sheet.paste(t.convert('RGB'), (x, y)); d.text((x, y + N * 8 + 1), name, fill=(240, 240, 240))
    sheet.save(os.path.join(ROOT, 'assets', '_build', '_textures_contact.png'))


if __name__ == '__main__': main()
