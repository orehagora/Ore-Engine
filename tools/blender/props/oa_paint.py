# Open-air kit (set A): full-colour textures for rock ground, cliffs, arch, bridge and water (tint #bcbcbc shows them
# as painted). Every texture is the WHOLE picture of its part and is periodic, so the models map it by world metres and
# neighbours join with no seam. Ground and water are also 4-fold symmetric about the tile centre, so a tile turned by
# any multiple of 90 degrees shows the same picture: tiles join seamlessly in every rotation.
#   python oa_paint.py          -> assets/textures/oa_*.png (system python: numpy + PIL)
import os
import numpy as np
from PIL import Image
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', 'textures')
R = np.random.default_rng(7)


def smooth(n, cells, m=None):
    """periodic value noise: a cells x cells random grid, bilinear with wrap, n x m pixels, std 1"""
    m = m or n; g = R.random((cells, cells))
    y = np.arange(m)[:, None] * cells / m; x = np.arange(n)[None] * cells / n
    y0, x0 = y.astype(int), x.astype(int); fy, fx = y - y0, x - x0
    a = lambda yy, xx: g[yy % cells, xx % cells]
    f = (a(y0, x0) * (1 - fx) + a(y0, x0 + 1) * fx) * (1 - fy) + (a(y0 + 1, x0) * (1 - fx) + a(y0 + 1, x0 + 1) * fx) * fy
    return (f - f.mean()) / f.std()


def blocky(n, px, m=None):
    """periodic blocks of px pixels (PS1 mosaic), std 1"""
    m = m or n; f = np.kron(R.random(((m + px - 1) // px, (n + px - 1) // px)), np.ones((px, px)))[:m, :n]
    return (f - f.mean()) / f.std()


def c4(f):
    """4-fold symmetric about the centre (and still periodic), contrast restored"""
    g = (f + np.rot90(f, 1) + np.rot90(f, 2) + np.rot90(f, 3)) / 4
    return (g - g.mean()) / (g.std() + 1e-9)


def stamp4(img, pts, col, n):
    """paint pixels and their three quarter-turn copies about the centre (wrapping)"""
    for x, y in pts:
        for _ in range(4):
            img[y % n, x % n] = col; x, y = n - 1 - y, x


def ramp(v, stops):
    """map values (about -2..2) through colour stops [(value, (r, g, b)), ...]"""
    xs = [s[0] for s in stops]; out = np.zeros(v.shape + (3,))
    for c in range(3): out[..., c] = np.interp(v, xs, [s[1][c] for s in stops])
    return out


def quant(v, k=6):
    """quantise to k levels so the texture reads as a few speckled tones, not a smooth fill"""
    return np.round(v * k / 2) / (k / 2)


GROUND = [(-2.2, (128, 58, 32)), (-1.1, (172, 84, 46)), (0, (204, 112, 64)), (1.0, (222, 132, 80)), (2.2, (236, 156, 102))]   # the level reference's warm orange-tan top   # measured: render x reference / ours (more rust, less tan)


def window(n):
    """1 in the middle of the tile, 0 at its edges: what is multiplied by it may differ from tile to tile and turn
    freely, the edges stay the 4-fold symmetric part, so tiles still join in every rotation"""
    t = np.sin(np.pi * (np.arange(n) + .5) / n) ** .6; return t[:, None] * t[None]


def ground_field(n=64):
    """the shared ground value field: fine 4-fold symmetric speckle everywhere (that is what meets at the edges) plus
    asymmetric mottled patches faded out towards the edges (no pinwheel motif repeating every 2 m)"""
    W = window(n); return .6 * c4(blocky(n, 2)) + .3 * c4(blocky(n, 4)) + .25 * c4(R.standard_normal((n, n))) + .2 * c4(smooth(n, 16)) + W * .3 * smooth(n, 6)   # big per-tile blobs read as a lattice: keep them faint


def ground_rgb(f, n=64, cracks=True):
    img = ramp(quant(f), GROUND)
    if cracks:   # hairline dark cracks: short random walks
        for _ in range(4):   # inside the tile only (8 px from its edges), so they need no symmetric copies
            x, y = R.integers(10, n - 22, 2); pts = []
            for _ in range(R.integers(7, 13)):
                pts.append((x, y)); x += R.integers(-1, 2); y += 1 if R.random() < .6 else 0
            for x_, y_ in pts: img[y_, x_] = (78, 30, 20)
    for _ in range(6):   # pebbles: a light pixel pair with a dark pixel below-right, inside the tile
        x, y = R.integers(4, n - 6, 2)
        img[y, x] = img[y, x + 1] = img[y + 1, x] = (214, 168, 124); img[y + 1, x + 1] = img[y + 2, x + 1] = (84, 38, 24)
    return img


def path_rgb(f, base, mask_d, n=64, widen=1.0):
    """a trodden path over the ground: d = pixel distance from the path's centre line; the ragged edge comes from the
    shared ground field, so it carries on across tile edges"""
    rng = np.random.default_rng(3)
    pf = .5 * c4(smooth(n, 8)) + .5 * c4(blocky(n, 2)) + .4 * c4(rng.standard_normal((n, n)))
    path = ramp(quant(pf * .8), [(-2, (180, 120, 78)), (0, (214, 158, 108)), (2, (236, 190, 140))])
    w = (16 + 3.2 * f + 1.6 * c4(rng.standard_normal((n, n)))) * widen   # half width ~ 0.5 m, ragged
    img = base.copy(); m = mask_d < w; img[m] = path[m]
    out = mask_d - w; spk = (out > 0) & (out < 5) & (rng.random((n, n)) < .32 * (1 - out / 5))   # dust specks past the edge
    img[spk] = img[spk] * .45 + np.array((214, 158, 108)) * .55
    hole = m & (mask_d > w - 4) & (rng.random((n, n)) < .18); img[hole] = base[hole]   # ground showing through near the edge
    return img


def smooth2(w, h, cx, cy):
    """periodic value noise over a w x h picture with cx x cy cells (bilinear, wraps), std 1"""
    g = R.random((cy, cx)); y = np.arange(h)[:, None] * cy / h; x = np.arange(w)[None] * cx / w
    y0, x0 = y.astype(int), x.astype(int); fy, fx = y - y0, x - x0; a = lambda yy, xx: g[yy % cy, xx % cx]
    f = (a(y0, x0) * (1 - fx) + a(y0, x0 + 1) * fx) * (1 - fy) + (a(y0 + 1, x0) * (1 - fx) + a(y0 + 1, x0 + 1) * fx) * fy
    return (f - f.mean()) / f.std()


TONES = [(206, 84, 44), (172, 62, 34), (222, 106, 58), (186, 78, 43), (158, 54, 31)]   # close orange-reds
DARK = (112, 38, 25)


MIDS = [(198, 82, 44), (184, 72, 40), (208, 94, 50)]
BRIGHT = [(240, 142, 72), (232, 128, 64)]
DARKS = [(96, 32, 21), (112, 38, 24)]


def band_profile(h, ppm):
    """row colours of BOLD strata over h rows (ppm pixels a metre): cycles of a broad mid orange-red, a bright orange
    band, more mid and a strong dark band, every 2.5-4.5 m, thicknesses uneven, a thin extra dark seam now and then;
    no row pattern repeats inside the picture"""
    rows = np.zeros((h, 3)); y = 0; k = 0
    while y < h:
        for kind in ('mid', 'bright', 'mid', 'dark') + (('seam',) if R.random() < .35 else ()):
            t = int(ppm * dict(mid=R.uniform(.6, 1.8), bright=R.uniform(.35, .9), dark=R.uniform(.35, .7), seam=R.uniform(.15, .25))[kind])
            c = dict(mid=MIDS, bright=BRIGHT, dark=DARKS, seam=DARKS)[kind][int(R.integers(0, 3 if kind == 'mid' else 2))]
            rows[y:y + t] = c; y += t
            if y >= h: break
    k3 = np.array([.25, .5, .25])   # one soft pass: edges 1-2 px, the bands stay bold
    rows = k3[0] * np.roll(rows, 1, 0) + k3[1] * rows + k3[2] * np.roll(rows, -1, 0)
    return rows[:h]


def cliff_rgb(w=128, h=256, ppm=16, seam_px=32):
    """cliff rock spanning 8 m along the face and 16 m up (16 px a metre). Bands are horizontal and soft, slightly wavy
    (a wave that is zero at every 2 m seam, so pieces of any variant meet band to band); NO vertical lines: the columns
    come from the geometry. Low tonal patches and per-texel speckle on top."""
    prof = band_profile(h, ppm)
    g = .2 + .8 * (smooth2(w, 1, 6, 1)[0] * .5 + .5).clip(0, 1)
    wave = 1.4 * np.sin(2 * np.pi * np.arange(w) / (2 * seam_px)) * g   # zero at x = 0, 32, 64, 96
    yy = (np.arange(h)[:, None] + wave[None]) % h; y0 = np.floor(yy).astype(int); f = (yy - y0)[..., None]
    img = prof[y0 % h] * (1 - f) + prof[(y0 + 1) % h] * f
    v = .05 * smooth2(w, h, 4, 8) + .045 * blocky(w, 2, h) + .035 * R.standard_normal((h, w))
    return img * (1 + v)[..., None]


def rim_rgb(n=64, ppm=32):
    """pool rim bank, 2 m x 2 m picture: the same soft bands, wet darker rock under the waterline (0.4 m up) and a pale
    waterline strip just above it"""
    prof = band_profile(n, ppm); img = prof[:, None, :].repeat(n, 1)
    img = img * (1 + .05 * blocky(n, 2) + .04 * R.standard_normal((n, n)))[..., None]
    wl = int(round(n * (1 - .4 / 2)))   # image row of z = 0.4 m (v = z / 2)
    img[wl:] *= np.array((.6, .66, .74))
    img[wl - 3:wl] = np.array((206, 226, 214)) * (1 + .06 * R.standard_normal((3, n, 1)))
    return img


def masonry_rgb(w=64, h=64, course=16, block=32, base=(150, 138, 134), mortar=(84, 76, 80), slabs=False):
    """grey stone blocks in courses (2 m x 2 m picture): every block its own tone, chipped dark edges, speckle"""
    img = np.zeros((h, w, 3)) + np.array(mortar, float); rng = np.random.default_rng(11 if slabs else 5)
    for j in range(h // course):
        off = 0 if slabs or j % 2 == 0 else block // 2
        for i in range(w // block + 1):
            x0 = i * block + off; t = rng.uniform(-.12, .12); c = np.array(base) * (1 + t)
            for yy in range(j * course + 1, (j + 1) * course):
                for xx in range(x0 + 1, x0 + block):
                    img[yy % h, xx % w] = c
            for yy in range(j * course + 1, (j + 1) * course):   # light top-left edge, darker lower edge
                img[yy % h, (x0 + 1) % w] = c * 1.12
            for xx in range(x0 + 1, x0 + block): img[(j * course + 1) % h, xx % w] = c * 1.1; img[((j + 1) * course - 1) % h, xx % w] = c * .8
    img *= (1 + .08 * blocky(w, 2, h) + .07 * rng.standard_normal((h, w)) + .05 * smooth(w, 4, h))[..., None]
    for _ in range(10):   # chips and stains
        x, y = rng.integers(0, w), rng.integers(0, h); img[y, x] *= .7; img[(y + 1) % h, x] *= .8
    return img


def water_rgb(n=64):
    f = .45 * c4(smooth(n, 16)) + .4 * c4(blocky(n, 2)) + window(n) * .35 * smooth(n, 6)
    img = ramp(quant(f, 5), [(-2, (12, 44, 90)), (-.6, (20, 66, 114)), (.6, (28, 88, 132)), (2, (44, 114, 148))])   # deeper blue in the middle
    for _ in range(9):   # ripple glints: short pale dashes with a darker trough under them, inside the tile
        x, y = R.integers(3, n - 7), R.integers(3, n - 4); L = int(R.integers(2, 5))
        img[y, x:x + L] = (150, 214, 220); img[y + 1, x + 1:x + L] = (24, 74, 104)
    return img


def save(name, img):
    Image.fromarray(np.clip(img, 0, 255).astype(np.uint8)).save(os.path.join(OUT, name + '.png')); print('PAINTED', name)


def selfcheck(img, name):
    """the 2-pixel border must be the same picture after a quarter turn (what neighbours see at a shared edge)"""
    a = img.astype(float); b = np.rot90(a); e = np.ones(a.shape[:2], bool); e[2:-2, 2:-2] = False
    d = np.abs(a - b)[e].mean(); assert d < 6, '%s border changes when turned (%.1f)' % (name, d); print(name, 'border diff after a quarter turn %.2f' % d)


def ground8_rgb(g, seed):
    """an 8 m ground tile: the 2 m picture 4 x 4 times under large soft tonal patches (6-10 m), faded out at the
    8 m border so it still meets 2 m tiles and other 8 m tiles in any turn"""
    global R
    R = np.random.default_rng(seed); n = g.shape[0] * 4
    base = np.tile(g, (4, 4, 1)); P = .75 * smooth2(n, n, 2, 2) + .45 * smooth2(n, n, 4, 4)
    t = np.sin(np.pi * (np.arange(n) + .5) / n) ** .35; W = t[:, None] * t[None]
    return base * (1 + .16 * np.clip(P, -2, 2) * W)[..., None]


EDGE = dict(straight=[(-1, 0), (1, 0)], outer=[(-1, 0), (0, 0), (0, 1)], inner=[(-1, 0), (0, 0), (0, -1)], diag_outer=[(-1, 0), (0, 1)], diag_inner=[(-1, 0), (0, -1)])


def water_edge_rgb(water, kind, n=64):
    """the water tile at a rim piece: lighter turquoise near the rim line (the basin showing through), fading to the
    plain water 1 m out, which is where the next tile starts"""
    yy, xx = np.mgrid[0:n, 0:n] + .5; X = xx / (n / 2) - 1; Y = 1 - yy / (n / 2); d = np.full((n, n), 9.0)
    for (ax, ay), (bx, by) in zip(EDGE[kind], EDGE[kind][1:]):
        vx, vy = bx - ax, by - ay; t = np.clip(((X - ax) * vx + (Y - ay) * vy) / (vx * vx + vy * vy), 0, 1)
        d = np.minimum(d, np.hypot(X - ax - t * vx, Y - ay - t * vy))
    a = (.78 * np.clip((1.05 - d) / .55, 0, 1) ** .8)[..., None]   # a broad light band over the whole tile, fading only in its last half metre
    return water * (1 - a) + np.array((88, 182, 176)) * a


if __name__ == '__main__':
    n = 64; f = ground_field(n); g = ground_rgb(f)
    selfcheck(g, 'ground'); save('oa_ground', g)
    yy, xx = np.mgrid[0:n, 0:n] + .5
    save('oa_path_straight', path_rgb(f, g, np.abs(xx - n / 2)))
    save('oa_path_bend', path_rgb(f, g, np.abs(np.hypot(xx - n, yy - n) - n / 2)))   # quarter circle: enters mid-bottom, leaves mid-right
    save('oa_path_widen', path_rgb(f, g, np.abs(xx - n / 2), widen=1 + .95 * np.sin(np.pi * yy / n) ** 2))   # 1 m at both edges, nearly 2 m in the middle
    save('oa_cliff', cliff_rgb())
    save('oa_rim', rim_rgb())
    save('oa_stone', masonry_rgb())
    save('oa_slabs', masonry_rgb(course=32, block=32, base=(160, 150, 144), slabs=True))
    save('oa_cap', masonry_rgb(16, 16, 8, 8, base=(196, 158, 84), mortar=(120, 92, 46)))
    w = water_rgb(); selfcheck(w, 'water'); save('oa_water', w)
    for k in EDGE: save('oa_water_edge_' + k, water_edge_rgb(w, k))
    save('oa_ground_8', ground8_rgb(g, 21)); save('oa_ground_8_b', ground8_rgb(g, 22))
