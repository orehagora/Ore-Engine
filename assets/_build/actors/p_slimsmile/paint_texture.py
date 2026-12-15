"""p_slimsmile paint (tools/_paint_actor.py), for the owner's picture library/refs/owner_pvstelblu.png and its PS1 sheet:
warm light skin with a faint blush under the eyes, big wide almond eyes (white, a large blue iris dark at the top, a
glint) under a thick dark upper lash line that runs past the outer corner, thin light grey-blue brows, a soft nose
line, and a thin closed smile drawn as one dark curve with raised corners (no pink lips: the picture has none)."""
import os, sys, json
sys.path.insert(0, r'tools')
import numpy as np
from PIL import Image
from _paint_actor import paint

D = os.path.dirname(os.path.abspath(__file__))


def smile(img, parts):
    """The closed mouth at the judging distance: a 1 px dark curve across the target, its two ends one row up, and a
    faint lit row under it (the lower lip). The half and open frames are rebuilt from this by sync_mouth_frames."""
    lay = json.load(open(os.path.join(D, 'islands.json')))
    tx, ty, tw, th = lay['mouth_anim']['target']
    a = np.asarray(img, float).copy()
    # the face painter's dark sideburn bands at the island's edges: borrowed hair covers the temples, so on a 3/4 view
    # they showed as dark patches on the cheek; repaint them as skin, carried in from the first clean column, shaded
    hx, hy, hw, hh = parts['head']['rect']
    # (the front projection squeezes the whole side of the head into these columns, so any mark here smears across
    # the cheek: they become plain shaded skin, taken from the first clean skin pixel inwards on the same row)
    edge = max(2, round(hw * .11))
    for y in range(hy, hy + hh):
        for side in (1, -1):
            xs = [hx + x if side > 0 else hx + hw - 1 - x for x in range(hw // 3)]
            skin = next((a[y, x].copy() for x in xs[edge:] if a[y, x, 0] > a[y, x, 2] + 20 and a[y, x, 0] > 120), None)
            for i, x in enumerate(xs[:edge]):
                if skin is not None:
                    a[y, x] = skin * (.84 + .16 * i / edge)
    y = ty + th // 2
    # 2 px thick: the face is drawn at about a third of its sheet size and sampled nearest, so a 1 px line dropped out
    x0, x1 = tx + round(tw * .08), tx + round(tw * .92)
    ink = np.array([96, 52, 44.])
    for x in range(x0, x1):
        e = min(x - x0, x1 - 1 - x)
        yy = y - (1 if e <= 1 else 0)
        a[yy, x] = a[yy, x] * .2 + ink * .8
        a[yy + 1, x] = a[yy + 1, x] * .45 + ink * .55
        if e > 1: a[y + 2, x] = np.minimum(a[y + 2, x] * 1.06, 255)
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


def eyes(img, parts):
    """pvstelblu try 3: the painter's eyes (18 x 11 px, round iris under a grey bar) read as round doll eyes with no
    lid line. Repainted here pixel by pixel as calm, half-lidded almonds about 3:1 like the reference: a 2-3 px near-black
    upper lid line, heavier outside and running 3 px past the outer corner with a slight drop, the iris's top hidden
    under the lid (lid shadow), a flat lower lid, and a thin light blue-grey brow well above. The painter's dark side
    streaks at the island edges (eye height, they showed on the cheeks under the hair) are cleared too."""
    a = np.asarray(img, float).copy()
    hx, hy, hw, hh = parts['head']['rect']
    Y0, Y1 = hy + 40, hy + 58                         # rows cleared: brow to under-eye, filled from the skin above and below
    def clear(x0, x1):
        for x in range(max(hx, x0), min(hx + hw, x1)):
            top, bot = a[Y0 - 1, x].copy(), a[Y1, x].copy()
            for y in range(Y0, Y1):
                f = (y - Y0 + 1) / (Y1 - Y0 + 1); a[y, x] = top * (1 - f) + bot * f
    clear(hx, hx + 26); clear(hx + 31, hx + hw)       # columns 26-30 are the nose ridge's light line: kept
    skin = a[hy + 50, hx + 29].copy()
    ink, iris, white = np.array([30., 20, 24]), np.array([36., 100, 208]), np.array([240., 236, 230])
    def put(x, y, c, k=1.0):
        if hx <= x < hx + hw and hy <= y < hy + hh: a[y, x] = a[y, x] * (1 - k) + np.asarray(c, float) * k
    for cx, sgn in ((hx + 15.5, -1), (hx + 42.0, 1)):  # sgn: the outer corner's side
        half = 9.0
        xs = range(int(round(cx - half)), int(round(cx + half)))
        for x in xs:
            t = (x + .5 - cx) / half * sgn               # -1 inner corner .. +1 outer corner
            up = hy + 48 + round(2.6 * abs(t) ** 2.2 - .4 * t)    # flat top, lid lowest over the middle (half-lidded)
            lo = hy + 52 - round(1.4 * abs(t) ** 2.4 + .6 * max(t, 0))  # flat lower lid rising into the outer corner
            for y in range(up, lo + 1):                  # the opening: white, the iris, the lid's shadow on the top row
                d = ((x + .5 - (cx + .5 * sgn * -1)) ** 2 + ((y + .5 - (hy + 51.2)) * 1.05) ** 2) ** .5
                c = iris * (.55 + .45 * min(1, (y - up) / 3)) if d < 4.6 else white
                if d < 1.6: c = iris * .25           # pupil
                if y == up: c = np.asarray(c) * .62      # the lid's shadow along the top of the opening
                put(x, y, c)
            th = 2 if t < .2 else 3                      # the lash line, heavier outside
            for k in range(1, th + 1): put(x, up - k, ink, 1 if k < 3 else .75)
            if lo > up: put(x, lo + 1, skin * .72, .55) # soft lower lid line
        outer = xs[0] if sgn < 0 else xs[-1]
        for k in range(3):                               # the line runs on past the outer corner, dropping a little
            put(outer + sgn * (k + 1), hy + 48 + (k + 1) // 2, ink, .95 - .12 * k)
            if k == 0: put(outer + sgn, hy + 47, ink, .8)
        put(int(cx - sgn * 1.5 - 1.5), hy + 49, (255, 255, 255)); put(int(cx - sgn * 1.5 - .5), hy + 49, (255, 255, 255), .8)  # glint
        for k in range(15):                              # brow: thin, light grey-blue, clear above the lid line
            x = (xs[-1] + 1 - k) if sgn < 0 else (xs[0] - 1 + k)   # k = 0 at the inner end
            put(x, hy + 42 + (1 if k > 11 else 0), (111, 138, 154), .8)
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


paint(D, skin='#e8c0a0', hair='#cfe8ec', iris='#2466d0',
      face=dict(smile=.6, brow_tilt=-.1, brow_weight=.55, lash=2.3, eye_open=1.0, socket_depth=.3, contrast=.9,
                brow='#6f8a9a', iris_sheen=.3, sclera='#f6f4f0', blush=.45, lips='#c99a86'),
      extra=lambda img, parts: eyes(smile(img, parts), parts))
