# Grey painter for the level props: python _level_paint.py <out folder>
# Reads islands.json + paint.json ({part: [[rect01, material, kwargs], ...]}) and writes texture.png in GREY only
# (the game tints each part). Base grey 188; painted light from above, material grain, edge darkening.
# Paints at 4x and shrinks. Every material returns a float array of brightness multipliers (1 = base grey).
import sys, os, json, math, random, zlib
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import ps1cloth

S = 4; BASE = 188.0


def nz(W, H, sx, sy, seed):
    """smooth noise 0..1 with blobs about sx by sy working pixels"""
    r = np.random.RandomState(seed % 2 ** 31).rand(max(2, int(H / sy) + 1), max(2, int(W / sx) + 1))
    return np.asarray(Image.fromarray((r * 255).astype(np.uint8)).resize((W, H), Image.BICUBIC)) / 255.0


def uv(W, H):
    yy, xx = np.mgrid[0:H, 0:W].astype(float); return xx / max(W - 1, 1), yy / max(H - 1, 1)  # v: 0 top, 1 bottom


def fb(im, r):
    """blur a float ('F') drawing: PIL cannot blur that mode, so go through 8 bits (values -1..2)"""
    a = np.clip((np.asarray(im) + 1) / 3 * 255, 0, 255).astype(np.uint8)
    return np.asarray(Image.fromarray(a).filter(ImageFilter.GaussianBlur(r))) / 255.0 * 3 - 1


class Lay:
    """a soft mask you draw on (0..1 after blur)"""
    def __init__(s, W, H): s.im = Image.new('L', (W, H), 0); s.d = ImageDraw.Draw(s.im)
    def a(s, blur=0.0): return np.asarray(s.im.filter(ImageFilter.GaussianBlur(blur)) if blur else s.im) / 255.0


def cloth(fn, W, H, seed, **kw):
    w, h = max(W // S, 2), max(H // S, 2)
    return np.asarray(fn(w, h, '#bcbcbc', seed=seed, **kw).convert('L').resize((W, H), Image.BICUBIC)) / BASE


def bark(W, H, seed, rnd, round_=.45, **k):
    u, v = uv(W, H); M = (1.1 - round_ * (2 * u - 1) ** 2) * (1.1 - .22 * v)
    M += .34 * (nz(W, H, S * 2, S * 14, seed) - .5) + .14 * (nz(W, H, S, S * 5, seed + 1) - .5)
    L = Lay(W, H)
    for _ in range(max(3, W // (S * 4))):
        x = rnd.uniform(0, W); y = rnd.uniform(-.2, .8) * H; pts = []
        for _ in range(rnd.randint(3, 6)): pts.append((x, y)); x += rnd.uniform(-1.5, 1.5) * S; y += rnd.uniform(.08, .2) * H
        L.d.line(pts, fill=rnd.randint(130, 255), width=max(2, S // 2))
    c = L.a(S * .4); return M - .3 * c + .14 * np.roll(c, S, axis=1)


def leaf(W, H, seed, rnd, clumps=None, **k):
    u, v = uv(W, H); M = 1.22 - .6 * v - .12 * (2 * u - 1) ** 2
    lit, dark = Lay(W, H), Lay(W, H)
    for _ in range(clumps or max(5, W * H // (S * S * 90))):
        cx, cy = rnd.uniform(0, W), rnd.uniform(0, H); r = rnd.uniform(.1, .2) * min(W, H) + S * 2
        dark.d.ellipse([cx - r, cy - r * .3, cx + r, cy + r * 1.2], fill=rnd.randint(140, 255))
        lit.d.ellipse([cx - r * .8, cy - r * .9, cx + r * .8, cy + r * .2], fill=rnd.randint(140, 255))
    M += .3 * lit.a(S * 1.2) - .44 * dark.a(S * 1.4) * (1 - lit.a(S * 1.2))
    dl, dd = Lay(W, H), Lay(W, H)
    for _ in range(W * H // (S * S * 5)):  # leaf dabs
        x, y = rnd.uniform(0, W), rnd.uniform(0, H); a = rnd.uniform(0, 3.14); r = S * rnd.uniform(.7, 1.4)
        (dl if rnd.random() < .5 else dd).d.ellipse([x - r, y - r * .6, x + r, y + r * .6], fill=rnd.randint(90, 255))
    return M + .22 * dl.a(S * .3) - .3 * dd.a(S * .3)


def blocks(W, H, seed, rnd, rows=4, cols=3, mortar=.6, jit=.13, bevel=.14, **k):
    """stone blocks in courses with mortar; repeats cleanly from left edge to right edge"""
    im = Image.new('F', (W, H), mortar); d = ImageDraw.Draw(im); rh = H / rows; bw = W / cols; g = max(1, S * .5)
    tone = {}
    for r in range(rows):
        off = (.5 if r % 2 else 0) + ((r * 37 + seed) % 5 - 2) * .04
        for c in range(-1, cols + 1):
            b = tone.setdefault((r, c % cols), 1 + rnd.uniform(-jit, jit))
            x0, x1, y0, y1 = (c + off) * bw + g, (c + 1 + off) * bw - g, r * rh + g, (r + 1) * rh - g
            d.rectangle([x0, y0, x1, y1], fill=b); d.line([x0, y0, x1, y0], fill=b + bevel, width=S)
            d.line([x0, y0, x0, y1], fill=b + bevel * .5, width=S // 2); d.line([x0, y1, x1, y1], fill=b - bevel, width=S)
    M = fb(im, S * .3).copy(); u, v = uv(W, H)
    n = nz(W, H, S * 2, S * 2, seed); n2 = nz(W, H, S * 6, S * 6, seed + 3)
    k_ = max(2, W // 10); n[:, :k_] = n[:, :k_] * np.linspace(.5, 1, k_) + n[:, -k_:][:, ::-1] * np.linspace(.5, 0, k_)
    return (M + .2 * (n - .5) + .1 * (n2 - n2.mean(0, keepdims=True))) * (1.1 - .2 * v)


def rock(W, H, seed, rnd, **k):
    u, v = uv(W, H); M = 1.2 - .42 * v + .32 * (nz(W, H, S * 6, S * 5, seed) - .5) + .16 * (nz(W, H, S * 2, S * 2, seed + 1) - .5)
    L = Lay(W, H)
    for _ in range(max(3, W // (S * 8))):
        x, y = rnd.uniform(0, W), rnd.uniform(0, H); pts = []
        for _ in range(rnd.randint(3, 5)): pts.append((x, y)); x += rnd.uniform(-.2, .2) * W; y += rnd.uniform(.03, .2) * H
        L.d.line(pts, fill=rnd.randint(140, 255), width=max(2, S // 2))
    c = L.a(S * .4); return M - .34 * c + .16 * np.roll(c, S, axis=0)


def planks(W, H, seed, rnd, n=4, dir='v', nails=True, **k):
    """n planks side by side. dir 'v': the planks stand upright; 'h': they lie across."""
    if dir == 'h': return planks(H, W, seed, rnd, n, 'v', nails).T
    u, v = uv(W, H); M = np.ones((H, W)); pw = W / n; gap, lit, nl = Lay(W, H), Lay(W, H), Lay(W, H)
    for i in range(n):
        x0 = int(i * pw); x1 = int((i + 1) * pw); M[:, x0:x1] = 1 + rnd.uniform(-.1, .1)
        gap.d.line([x0, 0, x0, H], fill=255, width=S); lit.d.line([x0 + S, 0, x0 + S, H], fill=255, width=max(2, S // 2))
        if rnd.random() < .5:
            kx, ky = rnd.uniform(x0 + pw * .3, x1 - pw * .3), rnd.uniform(.15, .85) * H; r = max(S, pw * .14)
            gap.d.ellipse([kx - r, ky - r * 1.5, kx + r, ky + r * 1.5], fill=170)
        if nails:
            for ny in (.08 * H, .92 * H): nl.d.ellipse([x0 + pw / 2 - S * .6, ny - S * .6, x0 + pw / 2 + S * .6, ny + S * .6], fill=255)
    gap.d.line([W - 1, 0, W - 1, H], fill=255, width=S)
    M += .26 * (nz(W, H, S * 1.2, S * 18, seed) - .5) + .1 * (nz(W, H, S * .7, S * 6, seed + 1) - .5)
    return (M - .4 * gap.a(S * .3) + .12 * lit.a(S * .3) - .3 * nl.a(S * .2)) * (1.1 - .2 * v)


def endgrain(W, H, seed, rnd, **k):
    """the cut end of a log: growth rings, a dark bark rim, a few cracks"""
    u, v = uv(W, H); x, y = 2 * u - 1, 2 * v - 1; r = np.hypot(x, y) + .1 * (nz(W, H, S * 4, S * 4, seed) - .5)
    M = 1.12 + .13 * np.sin(r * 24) - .16 * r - .3 * (r > .86)
    L = Lay(W, H)
    for _ in range(3):
        a = rnd.uniform(0, 6.28); L.d.line([W / 2, H / 2, W / 2 + math.cos(a) * W * .4, H / 2 + math.sin(a) * H * .4], fill=200, width=max(2, S // 2))
    return M - .25 * L.a(S * .3)


def metal(W, H, seed, rnd, streak=.42, rivets=0, bands=0, **k):
    M = cloth(ps1cloth.metal, W, H, seed, streak=streak); L, G = Lay(W, H), Lay(W, H)
    for i in range(rivets):
        x, y = W * (i + .5) / rivets, H * .5; L.d.ellipse([x - S, y - S, x + S, y + S], fill=255); G.d.point((x - 1, y - 1), fill=255)
    for i in range(bands): L.d.line([0, H * (i + .5) / bands, W, H * (i + .5) / bands], fill=200, width=S)
    return M - .3 * L.a(S * .25) + .3 * G.a(S * .3)


def water(W, H, seed, rnd, **k):
    u, v = uv(W, H); n = nz(W, H, S * 7, S * 1.4, seed); n2 = nz(W, H, S * 3, S * .9, seed + 2)
    return .95 - .1 * v + .42 * np.clip(n - .62, 0, 1) * 2 - .3 * np.clip(.38 - n2, 0, 1) * 2 + .08 * (nz(W, H, S * 10, S * 10, seed + 5) - .5)


def flame(W, H, seed, rnd, **k):
    u, v = uv(W, H); M = .8 + .5 * v + .14 * (1 - (2 * u - 1) ** 2)
    return M + .28 * (nz(W, H, S * 1.6, S * 7, seed) - .5) + .1 * (nz(W, H, S, S * 2, seed + 1) - .5)


def glass(W, H, seed, rnd, bars=1, **k):
    u, v = uv(W, H); M = 1.3 - .34 * ((2 * u - 1) ** 2 + (2 * v - 1) ** 2) / 2 + .1 * (nz(W, H, S * 3, S * 3, seed) - .5); L = Lay(W, H)
    for i in range(1, bars + 1): L.d.line([W * i / (bars + 1), 0, W * i / (bars + 1), H], fill=255, width=S)
    L.d.rectangle([0, 0, W - 1, H - 1], outline=255, width=S); return M - .45 * L.a(S * .25)


def shingles(W, H, seed, rnd, rows=5, cols=6, **k):
    im = Image.new('F', (W, H), 1.0); d = ImageDraw.Draw(im); rh = H / rows; tw = W / cols
    for r in range(rows):
        off = .5 if r % 2 else 0
        for c in range(-1, cols + 1):
            b = 1 + rnd.uniform(-.14, .14); x0, x1, y0, y1 = (c + off) * tw, (c + 1 + off) * tw, r * rh, (r + 1) * rh
            d.rectangle([x0, y0, x1, y1], fill=b); d.line([x0, y0, x0, y1], fill=b - .25, width=max(2, S // 2))
            d.line([x0, y1 - S * .5, x1, y1 - S * .5], fill=b + .16, width=S); d.line([x0, y0 + S * .6, x1, y0 + S * .6], fill=b - .36, width=int(S * 1.4))
    u, v = uv(W, H); return (fb(im, S * .3) + .14 * (nz(W, H, S * 2, S * 3, seed) - .5)) * (1.14 - .26 * v)


def thatch(W, H, seed, rnd, rows=4, **k):
    u, v = uv(W, H); t = (v * rows) % 1
    return (1.12 - .36 * (1 - t) ** 3 + .1 * t) * (1.1 - .2 * v) + .3 * (nz(W, H, S * .9, S * 9, seed) - .5)


def fabric(W, H, seed, rnd, stripes=0, direction=90, flatness=.35, strength=1.4, **k):
    M = cloth(ps1cloth.folds, W, H, seed, direction=direction, round_=flatness, strength=strength)
    if stripes: u, v = uv(W, H); M = M * (1 + .2 * np.tanh(4 * np.sin(u * math.pi * 2 * stripes)))
    return M


def rope(W, H, seed, rnd, cell=3, **k): return cloth(ps1cloth.weave, W, H, seed, cell=cell)


def hide(W, H, seed, rnd, **k): return cloth(ps1cloth.leather, W, H, seed)


def blade(W, H, seed, rnd, **k):
    """grass, stems, leaves standing up: dark root, light tip, fine lengthwise streaks"""
    u, v = uv(W, H); return .74 + .5 * (1 - v) + .3 * (nz(W, H, S * 1.1, S * 12, seed) - .5) - .16 * (np.abs(2 * ((u * 4) % 1) - 1) > .8)


def petal(W, H, seed, rnd, **k):
    u, v = uv(W, H); r = np.hypot(2 * u - 1, 2 * v - 1); a = np.arctan2(2 * v - 1, 2 * u - 1)
    return 1.26 - .34 * r + .1 * np.cos(a * 10) + .1 * (nz(W, H, S * 2, S * 2, seed) - .5) - .3 * (r < .22)


def cap(W, H, seed, rnd, spots=7, **k):
    """mushroom cap: lit crown, dark rim, pale spots"""
    u, v = uv(W, H); M = 1.08 - .5 * v ** 1.5 + .1 * (nz(W, H, S * 4, S * 4, seed) - .5); L, D = Lay(W, H), Lay(W, H)
    for _ in range(spots):
        x, y = rnd.uniform(0, W), rnd.uniform(.12, .8) * H; r = rnd.uniform(.05, .1) * min(W, H) + S
        D.d.ellipse([x - r, y - r * .5 + S, x + r, y + r * .9 + S], fill=255); L.d.ellipse([x - r, y - r * .7, x + r, y + r * .7], fill=255)
    return M - .2 * D.a(S * .4) + .46 * L.a(S * .35)


def gills(W, H, seed, rnd, **k):
    u, v = uv(W, H); return 1.1 - .26 * v - .2 * (2 * u - 1) ** 2 + .13 * np.sin(u * W / S * 1.7) + .14 * (nz(W, H, S, S * 8, seed) - .5)


def crystal(W, H, seed, rnd, **k):
    im = Image.new('F', (W, H), 1.0); d = ImageDraw.Draw(im)
    for _ in range(14):
        x, y = rnd.uniform(-.2, 1) * W, rnd.uniform(-.2, 1) * H; w, h = rnd.uniform(.2, .5) * W, rnd.uniform(.3, .8) * H
        d.polygon([(x, y + h), (x + w * rnd.uniform(.3, .7), y), (x + w, y + h * rnd.uniform(.5, 1))], fill=rnd.uniform(.72, 1.3))
    for _ in range(3): x = rnd.uniform(0, W); d.line([x, 0, x + rnd.uniform(-.2, .2) * W, H], fill=1.34, width=max(2, S // 2))
    u, v = uv(W, H); return fb(im, S * .35) * (1.12 - .22 * v)


def dirt(W, H, seed, rnd, tone=.86, **k):
    u, v = uv(W, H); return tone + .08 * (1 - v) + .32 * (nz(W, H, S * 3, S * 3, seed) - .5) + .22 * (nz(W, H, S, S, seed + 1) - .5)


def grass_top(W, H, seed, rnd, **k):
    """turf seen from above: mottled with short blade flecks"""
    M = 1.02 + .26 * (nz(W, H, S * 5, S * 5, seed) - .5); L, D = Lay(W, H), Lay(W, H)
    for _ in range(W * H // (S * S * 4)):
        x, y = rnd.uniform(0, W), rnd.uniform(0, H); (L if rnd.random() < .5 else D).d.line([x, y, x + rnd.uniform(-1, 1) * S, y - rnd.uniform(1, 2.5) * S], fill=rnd.randint(100, 255), width=max(2, S // 2))
    return M + .2 * L.a(S * .2) - .24 * D.a(S * .2)


def plaster(W, H, seed, rnd, beams=(), windows=(), **k):
    """a house wall: mottled plaster, dark timber beams [(u0, v0, u1, v1)...] and painted windows [(u, v, w, h)...]
    (island coordinates, v up)"""
    u, v = uv(W, H); M = 1.12 - .16 * v + .16 * (nz(W, H, S * 7, S * 7, seed) - .5) + .1 * (nz(W, H, S * 2, S * 2, seed + 1) - .5) - .16 * np.clip(v - .86, 0, 1) / .14
    im = Image.new('F', (W, H), 0.0); d = ImageDraw.Draw(im)
    for b in beams: d.line([b[0] * W, (1 - b[1]) * H, b[2] * W, (1 - b[3]) * H], fill=-.42, width=int(S * 1.6))
    for cu, cv, ww, hh in windows:
        x0, y0, x1, y1 = (cu - ww / 2) * W, (1 - cv - hh / 2) * H, (cu + ww / 2) * W, (1 - cv + hh / 2) * H
        d.rectangle([x0, y0, x1, y1], fill=-.5, outline=.14, width=S); d.line([(x0 + x1) / 2, y0, (x0 + x1) / 2, y1], fill=.1, width=max(2, S // 2))
        d.line([x0, (y0 + y1) / 2, x1, (y0 + y1) / 2], fill=.1, width=max(2, S // 2)); d.line([x0 - S, y1 + S, x1 + S, y1 + S], fill=-.3, width=S)
    return M + fb(im, S * .25)


def door(W, H, seed, rnd, n=4, ring=True, **k):
    """a plank door with two iron bands, rivets and a ring handle"""
    M = planks(W, H, seed, rnd, n=n, nails=False); im = Image.new('F', (W, H), 0.0); d = ImageDraw.Draw(im)
    for y in (.22, .76):
        d.rectangle([0, y * H - S * 1.6, W, y * H + S * 1.6], fill=-.36); d.line([0, y * H - S * 1.6, W, y * H - S * 1.6], fill=.08, width=max(2, S // 2))
        for i in range(n): d.ellipse([W * (i + .5) / n - S * .7, y * H - S * .7, W * (i + .5) / n + S * .7, y * H + S * .7], fill=.16)
    if ring: d.ellipse([W * .7 - S * 2, H * .5 - S * 2, W * .7 + S * 2, H * .5 + S * 2], outline=-.45, width=S)
    return M + fb(im, S * .2)


def mark(W, H, seed, rnd, base='rock', glyph='cross', **k):
    """a base material with one carved or painted sign: cross, arrow, x, diamond, ring"""
    M = MATS[base](W, H, seed, rnd, **k); L = Lay(W, H); cx, cy, r = W / 2, H * .45, min(W, H) * .24; w = max(S, int(min(W, H) * .07))
    if glyph == 'cross': L.d.line([cx, cy - r, cx, cy + r * 1.4], fill=255, width=w); L.d.line([cx - r * .7, cy - r * .2, cx + r * .7, cy - r * .2], fill=255, width=w)
    elif glyph == 'arrow': L.d.line([cx - r * 1.3, cy, cx + r * 1.3, cy], fill=255, width=w); L.d.polygon([(cx + r * 1.6, cy), (cx + r * .7, cy - r * .7), (cx + r * .7, cy + r * .7)], fill=255)
    elif glyph == 'x': L.d.line([cx - r, cy - r, cx + r, cy + r], fill=255, width=w); L.d.line([cx - r, cy + r, cx + r, cy - r], fill=255, width=w)
    elif glyph == 'diamond': L.d.polygon([(cx, cy - r * 1.3), (cx + r * 1.3, cy), (cx, cy + r * 1.3), (cx - r * 1.3, cy)], outline=255, width=w); L.d.rectangle([S * 2, S * 2, W - S * 2, H - S * 2], outline=255, width=max(2, S // 2))
    elif glyph == 'ring': L.d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=255, width=w)
    c = L.a(S * .3); return M - .4 * c + .14 * np.roll(c, S, axis=0)


def crate(W, H, seed, rnd, f=.16, **k):
    """one face of a crate: a board frame (f = its width as a share of the face), upright planks inside, a diagonal brace"""
    M = planks(W, H, seed, rnd, n=4, nails=False); im = Image.new('F', (W, H), 0.0); d = ImageDraw.Draw(im); a, b = f * W, f * H
    d.line([a, H - b, W - a, b], fill=.1, width=int(a * .9)); d.line([a, H - b - a * .5, W - a, b - a * .5], fill=-.3, width=max(2, S // 2)); d.line([a, H - b + a * .5, W - a, b + a * .5], fill=-.3, width=max(2, S // 2))
    for x0, y0, x1, y1 in ((0, 0, W, b), (0, H - b, W, H), (0, 0, a, H), (W - a, 0, W, H)):
        d.rectangle([x0, y0, x1, y1], fill=.12 + rnd.uniform(-.06, .06), outline=-.34, width=max(2, S // 2))
    for x, y in ((a / 2, b / 2), (W - a / 2, b / 2), (a / 2, H - b / 2), (W - a / 2, H - b / 2)): d.ellipse([x - S * .8, y - S * .8, x + S * .8, y + S * .8], fill=-.4)
    u, v = uv(W, H); return (M + fb(im, S * .25) + .08 * (nz(W, H, S * 1.2, S * 1.2, seed + 4) - .5)) * (1.06 - .12 * v)


def wheel(W, H, seed, rnd, spokes=8, **k):
    """a spoked cart wheel seen flat: hub, spokes with dark gaps between, a darker iron tyre"""
    u, v = uv(W, H); x, y = 2 * u - 1, 2 * v - 1; r = np.hypot(x, y); a = np.arctan2(y, x)
    M = 1.04 + .22 * (nz(W, H, S * 1.5, S * 5, seed) - .5); spoke = np.abs(np.sin(a * spokes / 2)) < .24
    M = np.where((r < .76) & (r > .2) & ~spoke, .6, M); M = np.where((r > .76) & (r < .86), M * 1.08, M)
    M = np.where(r >= .86, .78 + .1 * np.cos(a * 3), M); M = np.where(r < .1, .7, M)
    return M * (1.12 - .22 * v)


MATS = dict(bark=bark, leaf=leaf, blocks=blocks, rock=rock, planks=planks, endgrain=endgrain, metal=metal, water=water, flame=flame,
            glass=glass, shingles=shingles, thatch=thatch, fabric=fabric, rope=rope, hide=hide, blade=blade, petal=petal, cap=cap,
            gills=gills, crystal=crystal, crate=crate, wheel=wheel, dirt=dirt, grass_top=grass_top, plaster=plaster, door=door, mark=mark)


def main(out):
    isl = json.load(open(os.path.join(out, 'islands.json'))); spec = json.load(open(os.path.join(out, 'paint.json')))
    TW, TH = isl['texture']; canvas = np.full((TH * S, TW * S), 1.0)
    for e in isl['islands']:
        if e['shares'] or e['part'] not in spec: continue
        X, Y, Wd, Ht = e['rect']
        for i, (rect, mat, kw) in enumerate(spec[e['part']]):
            u0, v0, u1, v1 = rect; x0 = int(round((X + u0 * Wd) * S)); x1 = int(round((X + u1 * Wd) * S))
            y0 = int(round((Y + (1 - v1) * Ht) * S)); y1 = int(round((Y + (1 - v0) * Ht) * S)); W, H = max(x1 - x0, 2), max(y1 - y0, 2)
            kw = dict(kw); edge = kw.pop('edge', .13); tile = kw.pop('tile', False); gain = kw.pop('gain', 1.0)
            seed = zlib.crc32((os.path.basename(out) + e['part'] + str(i)).encode()) % 100000 + kw.pop('seed', 0)
            M = np.array(MATS[mat](W, H, seed, random.Random(seed), **kw), float)[:H, :W]
            M = 1 + (M - M.mean()) * gain + (M.mean() - 1) * .6  # keep each material near the base grey so tints stay true
            if tile and W > 24: k_ = W // 12; M[:, :k_] = M[:, :k_] * np.linspace(.5, 1, k_) + M[:, -k_:][:, ::-1] * np.linspace(.5, 0, k_)  # left edge meets right edge
            if edge:  # edge darkening: the border of every painted area sinks a little
                u, v = uv(W, H); px = S * 2.0
                dx = np.minimum(u, 1 - u) * W / px if not tile else np.ones_like(u); dy = np.minimum(v, 1 - v) * H / px
                M = M * (1 - edge * np.clip(1 - np.minimum(dx, dy), 0, 1) ** 1.5)
            canvas[y0:y0 + H, x0:x0 + W] = M[:canvas[y0:y0 + H, x0:x0 + W].shape[0], :canvas[y0:y0 + H, x0:x0 + W].shape[1]]
    g = Image.fromarray(np.clip(canvas * BASE, 106, 244).astype(np.uint8)).resize((TW, TH), Image.LANCZOS)
    a = np.asarray(g).astype(float)
    for e in isl['islands']:  # self-check: no flat fills
        if e['shares'] or e['part'] not in spec: continue
        X, Y, Wd, Ht = e['rect']; sd = a[Y:Y + Ht, X:X + Wd].std()
        assert sd > 4, 'island %s is nearly flat (std %.1f)' % (e['part'], sd)
    Image.merge('RGB', (g, g, g)).save(os.path.join(out, 'texture.png'))
    print('LEVELPAINT %s mean %.0f min %d max %d' % (os.path.basename(out), a.mean(), a.min(), a.max()), flush=True)


if __name__ == '__main__': main(sys.argv[1])
