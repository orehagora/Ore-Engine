# Set B grey material tiles (30 Nov 2026): 64 px, seamless, mean about 188, painted light and shade in grey only, so
# every part of a set B model (sb_kit.py) takes its colour from its sidecar tint. Faces are mapped in metres, so one
# tile covers TILE metres of any wall. Run in system Python (Blender's has no PIL):
#   python tools/blender/props/sb_paint.py        -> assets/textures/sb_*.png
# No regular crossed patterns (set A lesson: painted grids read as hatching): blocks in staggered rows of mixed size,
# slabs as Voronoi cells, folds and streaks in one direction with uneven spacing.
import os, numpy as np
from PIL import Image
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
OUT = os.path.join(ROOT, 'assets', 'textures'); N = 64


def speckle(a, rs, k=1.0):
    return a * (1 + k * rs.choice([-.11, -.04, 0, .05, .09], size=a.shape))


def finish(a, name, mean=188.0):
    a = a * (mean / a.mean()); a = np.clip(a, 40, 255)
    Image.fromarray(a.astype(np.uint8)).convert('RGB').save(os.path.join(OUT, name + '.png')); return a


def blur(a, r=1):
    """wrapped box blur (keeps the tile seamless)"""
    o = np.zeros_like(a)
    for dx in range(-r, r + 1):
        for dy in range(-r, r + 1): o += np.roll(np.roll(a, dx, 0), dy, 1)
    return o / (2 * r + 1) ** 2


def blocks(seed, rows, wmin, wmax, mortar=.72, tone=.13, bevel=.08):
    """staggered rows of stone blocks; rows = list of row heights in px (sum N); widths random in [wmin, wmax], wrapped"""
    rs = np.random.RandomState(seed); a = np.ones((N, N)); y = 0
    assert sum(rows) == N
    for h in rows:
        x = rs.randint(0, N); edges = [x]
        while True:
            x += rs.randint(wmin, wmax + 1)
            if x - edges[0] > N - wmin: break
            edges.append(x)
        for i, e0 in enumerate(edges):
            e1 = edges[i + 1] if i + 1 < len(edges) else edges[0] + N
            t = 1 + rs.uniform(-tone, tone)
            for xx in range(e0, e1):
                a[y:y + h, xx % N] = t
            a[y:y + h, e0 % N] *= mortar                    # joint on the left of each block
            for xx in range(e0 + 1, e1): a[y + 1, xx % N] *= 1 + bevel   # lit top edge
            for xx in range(e0, e1):
                a[y + h - 1, xx % N] *= 1 - bevel * 1.5      # shaded bottom edge
            if rs.rand() < .35:                              # a chip or crack in some blocks
                cx = rs.randint(e0 + 2, max(e0 + 3, e1 - 2)); cy = y + rs.randint(2, max(3, h - 2))
                a[cy % N, cx % N] *= .8; a[(cy + 1) % N, (cx + 1) % N] *= .85
        a[y, :] *= mortar; y += h
    return speckle(a, rs, .8)


def stone():   # few big uneven blocks (try 2: the small regular courses read as a brick grid): 3 rows of 0.8-1.1 m in a 3 m tile
    finish(blocks(3, [22, 18, 24], 22, 46, mortar=.8, tone=.17, bevel=.1) * 188, 'sb_stone')


def panel():   # hangar roof: big flat panels with bevelled seams, two rows (tile 4 m)
    finish(blocks(31, [30, 34], 26, 40, mortar=.74, tone=.08, bevel=.12) * 188, 'sb_panel')


def ashlar():  # pale tan stone: smaller rougher blocks (tile 2 m)
    finish(blocks(11, [11, 10, 12, 10, 11, 10], 12, 22, mortar=.78, tone=.1) * 188, 'sb_ashlar')


def metal_streak(seed, n_streaks, dark_lines, name, horizontal=True, tone=.08):
    rs = np.random.RandomState(seed); a = np.ones((N, N))
    prof = np.ones(N)
    for _ in range(n_streaks): prof[rs.randint(N)] *= 1 + rs.uniform(-tone, tone) * 2
    prof = blur(prof[None, :].repeat(3, 0), 1)[1]
    a *= prof[None, :] if not horizontal else prof[:, None]
    for _ in range(dark_lines):                       # a few seams at uneven spacing
        k = rs.randint(N)
        if horizontal: a[k, :] *= .75; a[(k + 1) % N, :] *= 1.08
        else: a[:, k] *= .75; a[:, (k + 1) % N] *= 1.08
    for _ in range(14):                               # scuffs
        x, y = rs.randint(N), rs.randint(N); a[y, x] *= .82; a[y, (x + 1) % N] *= .9
    return finish(speckle(a, rs, .7) * 188, name)


def gold(): metal_streak(5, 10, 1, 'sb_gold', horizontal=False, tone=.06)   # smooth metal: a few soft vertical streaks (horizontal rows read as thatch)
def metal(): metal_streak(7, 20, 3, 'sb_metal', horizontal=True, tone=.06)
def hull(): metal_streak(9, 16, 2, 'sb_hull', horizontal=False, tone=.05)


def cloth():   # draped cloth: soft folds running down the slope at uneven spacing (tile 2 m)
    rs = np.random.RandomState(13); x = np.arange(N); prof = np.ones(N)
    for k in range(5):
        c, w, d = rs.uniform(0, N), rs.uniform(4, 9), rs.uniform(.12, .24)
        dd = np.minimum(np.abs(x - c), N - np.abs(x - c)); prof -= d * np.exp(-(dd / w) ** 2)
        prof += d * .6 * np.exp(-((dd - w) / (w * .6)) ** 2)
    a = np.repeat(prof[None, :], N, 0)
    a *= 1 - .06 * np.sin(np.arange(N) / N * 2 * np.pi)[:, None]
    finish(speckle(a, rs, .6) * 188, 'sb_cloth')


def wood():   # posts: grain along v at uneven spacing
    rs = np.random.RandomState(17); a = np.ones((N, N))
    for _ in range(9): a[:, rs.randint(N)] *= rs.uniform(.78, .9)
    a = blur(a, 1) * .5 + a * .5
    finish(speckle(a, rs, .8) * 188, 'sb_wood')


def slabs():   # pad: Voronoi stone slabs of mixed size, thin dark joints (tile 2 m)
    rs = np.random.RandomState(21); pts = rs.uniform(0, N, (14, 2)); tones = 1 + rs.uniform(-.12, .12, 14)
    yy, xx = np.mgrid[0:N, 0:N]; d = np.full((len(pts), N, N), 1e9)
    for i, (px, py) in enumerate(pts):
        dx = np.minimum(np.abs(xx - px), N - np.abs(xx - px)); dy = np.minimum(np.abs(yy - py), N - np.abs(yy - py)); d[i] = np.hypot(dx, dy)
    s = np.sort(d, 0); idx = np.argmin(d, 0); a = tones[idx]
    a[(s[1] - s[0]) < .9] *= .72
    finish(speckle(a, rs, .9) * 188, 'sb_slabs')


def dark():   # hangar inside: wall panels at uneven spacing with soft shade toward the bottom
    rs = np.random.RandomState(23); a = np.ones((N, N))
    for k in (0, 19, 41): a[:, k] *= .7
    a *= np.linspace(1.08, .9, N)[:, None]
    finish(speckle(a, rs, .7) * 188, 'sb_dark')


def glow():   # window and light panels: a bright middle falling off to the frame
    yy, xx = np.mgrid[0:N, 0:N] / (N - 1) * 2 - 1; a = 1 - .35 * np.maximum(np.abs(xx), np.abs(yy)) ** 3
    a[[0, -1], :] *= .7; a[:, [0, -1]] *= .7
    finish(a * 188, 'sb_glow')


def grip():   # gun grips: horizontal ridges at uneven spacing (no crossed knurl)
    rs = np.random.RandomState(29); a = np.ones((N, N)); y = 0
    while y < N: a[y, :] *= .8; y += rs.randint(4, 8)
    finish(speckle(blur(a, 0), rs, .8) * 188, 'sb_grip')


if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True)
    for f in (stone, panel, ashlar, gold, metal, hull, cloth, wood, slabs, dark, glow, grip): f()
    # self-check: seamless (wrapped edge step no bigger than inner steps) and mean near 188
    for n in ('sb_stone', 'sb_ashlar', 'sb_slabs', 'sb_cloth'):
        a = np.asarray(Image.open(os.path.join(OUT, n + '.png')).convert('L')).astype(float)
        edge = np.abs(a[:, 0] - a[:, -1]).mean(); inner = np.abs(np.diff(a, axis=1)).mean()
        assert edge < inner * 2.5, (n, edge, inner); assert abs(a.mean() - 188) < 6, (n, a.mean())
    print('SB_PAINT ok')
