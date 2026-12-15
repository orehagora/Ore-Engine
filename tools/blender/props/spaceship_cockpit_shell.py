# The "spaceship cockpit" room shell, drawn in Ore room coordinates through O(x, y, z) (x right, y up, z toward the
# camera; the seat is at the origin facing +z). A diagonal cockpit wall runs from the back corner A (behind the seat,
# right) to the left wall B: a console counter with lit panels, a slanted window of four leaning struts, and outside it
# a dark space plane with stars and the curve of a planet. The back wall (right of A) carries an octagonal bulkhead
# door in a chamfered frame with amber wall lights; ceiling beams continue the window struts; floor grilles and hazard
# strips. Floor, back wall, right and left walls are box items in the record; the item stands at the printed PLACE.
#   blender -b --factory-startup --python tools\blender\props\spaceship_cockpit_shell.py
import sys, os, math, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import O
import _forest_room as FR
import _room_common as RC
from _room_common import *

AX, AZ = 0.85, -3.0            # corner A (back, right end of the cockpit wall)
BX, BZ = -2.05, -1.5           # corner B (left wall); fairly frontal, as the reference's window wall
L = math.hypot(BX - AX, BZ - AZ)
U = ((BX - AX) / L, (BZ - AZ) / L)        # along the wall, A -> B
N = (-U[1], U[0]) if (-U[1] * -AX + U[0] * -AZ) > 0 else (U[1], -U[0])   # inward (towards the seat)
SILL, TOP, LEAN = 0.78, 1.95, 0.4          # window bottom, top, top leans this far inward (top beam inside the webcam frame)
CEIL = 2.05
DOOR = (2.1, 0.78)                        # door centre x, octagon centre y
STRUTS = (0.08, 1.4, 2.6, 3.2)            # placed by projection: corner at x 0.63, struts at 0.43 and 0.19 of the frame
PC, PR = (4.28, -3.283), 5.182            # planet circle in (s, y) on its plane (fitted to the reference's limb)
PS0, PS1, PY0, PY1 = 0.9, 4.3, 0.3, 1.95


def W(s, y, d):
    """A point s metres along the cockpit wall from A, at height y, d metres inward."""
    return O(AX + U[0] * s + N[0] * d, y, AZ + U[1] * s + N[1] * d)


def wd(y): return LEAN * (y - SILL) / (TOP - SILL)   # inward offset of the window plane at height y


def oct_ring(cx, cy, hw, hh, z):
    k = 1 / math.cos(math.pi / 8)
    return [O(cx + hw * k * math.cos(math.pi / 8 + i * math.pi / 4), cy + hh * k * math.sin(math.pi / 8 + i * math.pi / 4), z) for i in range(8)]


def build(R):
    metal = R.part('metal', '#46404f'); panel = R.part('panel', '#2e2a36'); haz = R.part('hazard', '#c8a028'); gr = R.part('grille', '#16141a')
    ceil = R.part('ceiling', '#34303c', mat='metal'); ring = R.part('ring', '#1e1c24', mat='metal'); leaf = R.part('door', '#5c5666', mat='metal')
    lamp = R.part('glow_light', '#d8a040'); red = R.part('glow_red', '#d04020'); scr = R.part('glow_display', '#2c6a5a')
    space = R.part('glow_space', '#bcbcbc'); star = R.part('glow_star', '#bcbcbc'); planet = R.part('glow_planet', '#bcbcbc')   # painted in colour
    NB = O(N[0], 0, N[1]); UP = (0, 0, 1); DOWN = (0, 0, -1); TOWARD = (0, -1, 0)

    # ---------------- console counter along the cockpit wall (open profile: top, slope, front)
    prof = [(0.0, SILL), (0.28, SILL - .03), (0.5, SILL - .16), (0.5, 0.0)]
    rings = [[W(s, y, d) for d, y in prof] for s in (-0.05, 1.1, 2.2, L)]
    metal.loft(rings, 'console', caps=(False, 'console_end'), skip=[3])
    for i, s in enumerate((0.6, 1.5, 2.3, 3.05)):        # display panels with lights on the front face
        panel.poly([W(s - .24, .3, .515), W(s + .24, .3, .515), W(s + .24, .48, .515), W(s - .24, .48, .515)], 'cpanel', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=NB)
        if i % 2 == 0:
            for o in (-.11, .11):
                lamp.poly([W(s + o - .075, .35, .53), W(s + o + .075, .35, .53), W(s + o + .075, .43, .53), W(s + o - .075, .43, .53)], 'clight', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=NB)
        else:
            scr.poly([W(s - .17, .33, .53), W(s + .17, .33, .53), W(s + .17, .45, .53), W(s - .17, .45, .53)], 'cdisplay', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=NB)

    yel = R.part('glow_yellow', '#e0c040')
    for i in range(12):                                   # a row of small amber and yellow lights on the sloped top
        s = .3 + i * .27; part = lamp if i % 3 else yel
        q = [(t, (.5 - .22 * t) + .0102, (SILL - .16 + .13 * t) + .0172) for t in (.3, .65)]
        part.poly([W(s - .05, q[0][2], q[0][1]), W(s + .05, q[0][2], q[0][1]), W(s + .05, q[1][2], q[1][1]), W(s - .05, q[1][2], q[1][1])], 'slight', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=NB)

    # ---------------- window: sill, top beam, leaning struts
    metal.tube([(W(-0.1, SILL + .04, .04), .06, .06), (W(L + .05, SILL + .04, .04), .06, .06)], 'sill', n=4, rect=True, face=UP, caps=(False, False))
    metal.tube([(W(-0.1, TOP + .02, LEAN), .16, .1), (W(L + .05, TOP + .02, LEAN), .16, .1)], 'topbeam', n=4, rect=True, face=DOWN, caps=(False, False))
    for s in STRUTS:                                      # thick struts leaning inward
        metal.tube([(W(s, SILL, 0.04), .14, .1), (W(s, TOP, LEAN), .14, .1)], 'strut', n=4, rect=True, face=NB, caps=(False, False))

    # ---------------- outside: dark space, stars, the curve of a planet (planes parallel to the cockpit wall)
    for s0, s1 in ((-2.6, .9), (.9, 4.4)):
        for y0, y1 in ((.3, 2.35), (2.35, 4.4)):
            space.poly([W(s0, y0, -1.6), W(s1, y0, -1.6), W(s1, y1, -1.6), W(s0, y1, -1.6)], 'space', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=NB, dens=.12)
    arc = lambda s: PC[1] + math.sqrt(max(PR * PR - (s - PC[0]) ** 2, 0))
    S0, S1, Y0, Y1 = PS0, PS1, PY0, PY1
    ss = [S0 + (S1 - S0) * k / 12 for k in range(13)]
    planet._panel('planet', S1 - S0, Y1 - Y0, dens=3)        # one panel the size of the whole planet (the strips alone are narrow)
    uv = lambda s, y: ((S1 - s) / (S1 - S0), (y - Y0) / (Y1 - Y0))   # u runs with the viewer's left-right
    for a, b in zip(ss, ss[1:]):
        if min(arc(a), arc(b)) < Y0 + .05: continue
        pts = [(a, Y0), (b, Y0), (b, arc(b)), (a, arc(a))]
        planet.poly([W(s, y, -1.4) for s, y in pts], 'planet', uvs=[uv(s, y) for s, y in pts], out=NB, dens=4)
    rnd = random.Random(7); n = 0
    while n < 22:
        s, y = rnd.uniform(-1.5, 4.2), rnd.uniform(.9, 3.2)
        if y < arc(s) + .15: continue
        r = rnd.choice((.028, .032, .04))
        star.poly([W(s - r, y - r, -1.5), W(s + r, y - r, -1.5), W(s + r, y + r, -1.5), W(s - r, y + r, -1.5)], 'star', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=NB); n += 1

    # ---------------- pillars at the corner and the right end of the back wall
    metal.box((AX - .15, 2.81, 0), (AX + .15, 3.09, CEIL), 'pillar', faces='lfr')
    metal.box((2.8, 2.8, 0), (2.95, 3.0, CEIL), 'pillar_r', faces='lf')

    # ---------------- bulkhead door on the back wall (wall face z -3)
    cx, cy = DOOR
    fr = [(cx - .56, 0), (cx + .56, 0), (cx + .56, 1.5), (cx + .36, 1.7), (cx - .36, 1.7), (cx - .56, 1.5)]
    panel.poly([O(x, y, -2.975) for x, y in fr], 'doorframe', out=TOWARD)
    oo, oi = (.5, .72), (.42, .63)
    ring.loft([oct_ring(cx, cy, *oo, -2.97), oct_ring(cx, cy, *oo, -2.9), oct_ring(cx, cy, *oi, -2.9), oct_ring(cx, cy, *oi, -2.95)], 'doorring', caps=(False, False))
    leaf.poly(oct_ring(cx, cy, *oi, -2.95), 'leaf', out=TOWARD)
    metal.loft([oct_ring(cx, cy, .17, .17, -2.95), oct_ring(cx, cy, .17, .17, -2.92)], 'hub', caps=(False, True))
    for ang in (45, 135, 225, 315):
        c, s_ = math.cos(math.radians(ang)), math.sin(math.radians(ang))
        metal.tube([(O(cx + c * .14, cy + s_ * .14, -2.935), .035, .012), (O(cx + c * .41, cy + s_ * .6, -2.935), .035, .012)], 'bar', n=4, rect=True, face=TOWARD, caps=(False, False))
    red.poly([O(cx + .25, .86, -2.93), O(cx + .33, .86, -2.93), O(cx + .33, .93, -2.93), O(cx + .25, .93, -2.93)], 'redlight', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=TOWARD)
    haz.poly([O(cx - .5, .02, -2.8), O(cx + .5, .02, -2.8), O(cx + .5, .02, -2.98), O(cx - .5, .02, -2.98)], 'threshold', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=UP)
    for x in (cx - .66, cx + .66):                     # amber wall lights either side of the frame
        metal.box((x - .05, 2.975, 1.26), (x + .05, 3.0, 1.64), 'lamphouse', faces='lfrtu')
        lamp.poly([O(x - .034, 1.3, -2.955), O(x + .034, 1.3, -2.955), O(x + .034, 1.6, -2.955), O(x - .034, 1.6, -2.955)], 'walllight', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=TOWARD)

    # ---------------- ceiling (pieces of a few metres) with beams continuing the struts, and two lights
    A2 = (AX + N[0] * LEAN, AZ + N[1] * LEAN); B2 = (BX + N[0] * LEAN, BZ + N[1] * LEAN); xm = A2[0]
    for q in ([(2.95, -3.05), (2.95, 1.95), (xm, 1.95), (xm, -3.05)], [(xm, 1.95), A2, B2, (B2[0], 1.95)], [(B2[0], 1.95), (B2[0], B2[1]), (-2.1, B2[1]), (-2.1, 1.95)]):
        ceil.poly([O(x, CEIL, z) for x, z in q], 'ceil', out=DOWN, dens=.4)
    ceil.poly([O(xm, CEIL, -3.05), O(A2[0], CEIL, A2[1]), O(AX - .15, CEIL, -3.05)], 'ceil', out=DOWN, dens=.4)
    for s in STRUTS:
        x0, z0 = AX + U[0] * s + N[0] * LEAN, AZ + U[1] * s + N[1] * LEAN
        Lb = min((2.95 - x0) / N[0], (1.95 - z0) / N[1])
        metal.tube([(O(x0, CEIL - .06, z0), .1, .06), (O(x0 + N[0] * Lb, CEIL - .06, z0 + N[1] * Lb), .1, .06)], 'cbeam', n=4, rect=True, face=DOWN, caps=(False, False))
    metal.tube([(O(AX, CEIL - .06, -2.93), .1, .06), (O(2.95, CEIL - .06, -2.93), .1, .06)], 'cbeam', n=4, rect=True, face=DOWN, caps=(False, False))
    for (x, z, w, d) in ((0.75, -2.15, .42, .09), (2.05, -2.5, .42, .09)):   # two light strips, placed by projection
        panel.poly([O(x - w - .04, CEIL - .02, z + d + .04), O(x + w + .04, CEIL - .02, z + d + .04), O(x + w + .04, CEIL - .02, z - d - .04), O(x - w - .04, CEIL - .02, z - d - .04)], 'lampframe', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=DOWN)
        lamp.poly([O(x - w, CEIL - .04, z + d), O(x + w, CEIL - .04, z + d), O(x + w, CEIL - .04, z - d), O(x - w, CEIL - .04, z - d)], 'ceillight', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=DOWN)

    # ---------------- floor: grilles and hazard strips (2 cm above the floor box)
    gr.box((1.35, 2.2, 0), (1.85, 2.5, .025), 'grille', faces='lfrbt')
    gr.box((1.05, 1.05, 0), (2.0, 1.45, .025), 'grille_big', faces='lfrbt')   # the dark grille strip right of the seat
    for s0, s1 in ((0.35, 1.9), (1.9, 3.4)):
        haz.poly([W(s0, .02, .72), W(s1, .02, .72), W(s1, .02, .6), W(s0, .02, .6)], 'strip', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=UP)
    FR.placement(R)


def paint(T):
    np = T.np
    for name in T.parts['metal']:
        c = T('metal', name)
        if name in ('console',): c.hline(.33, .7); c.hline(.66, .7)
        if name.startswith('pillar'): c.hline(.4, .7, hi=1.1); c.hline(.75, .7, hi=1.1)
        if name == 'strut': c.vline(.5, .8)
        if name == 'topbeam': c.hline(.5, .75)
    c = T('panel', 'cpanel'); c.frame(m=.6, hi=1.15)
    for x in (.2, .35, .65, .8): c.dot(x, .8, 1, .7)
    c = T('door', 'leaf'); c.vline(.5, .55, hi=1.1); c.hline(.5, .6, hi=1.1)
    c = T('panel', 'doorframe'); c.frame(.04, .02, .96, 1, m=.6, hi=1.12)
    c = T('panel', 'lampframe'); c.frame(m=.6, hi=1.1)
    for part, name in (('hazard', 'threshold'), ('hazard', 'strip')):
        c = T(part, name); yy, xx = np.mgrid[0:c.h, 0:c.w]; k = max(3, c.h // 2)
        c.a[...] = c.a * np.where(((xx + yy) // k) % 2 == 0, 1.25, .45)
    for name in T.parts['grille']:
        c = T('grille', name); c.stripes(max(3, min(c.w, c.h) // 3), .55, vertical=True)
    T('ceiling', 'ceil').grid(3, 3, m=.78, hi=1.05)
    c = T('glow_display', 'cdisplay'); c.stripes(max(2, c.h // 2), .8)
    c = T('glow_light', 'clight'); c.a[...] = c.a * 1.1
    # planet and space in colour (tint #bcbcbc keeps the paint; glow parts show about 1.5x brighter, so paint ~0.65x)
    np = T.np; rs = np.random.RandomState(5)
    c = T.cv('glow_planet', 'planet'); h, w = c.h, c.w; yy, xx = np.mgrid[0:h, 0:w]; c.a[...] = 1.0
    s = PS1 - (xx / max(w - 1, 1)) * (PS1 - PS0); y = PY0 + (1 - yy / max(h - 1, 1)) * (PY1 - PY0)
    dist = PR - np.hypot(s - PC[0], y - PC[1])           # metres inside the limb
    col = np.zeros((h, w, 3)) + np.array([20, 38, 92], float)               # dark blue ocean
    col *= (RC._noise(w, h, max(2, w // 8), max(2, h // 8), 11, .12))[..., None]
    land = np.zeros((h, w))
    for _ in range(7):                                    # green-brown land patches
        cs_, cy_ = rs.uniform(PS0 + .5, PS1), rs.uniform(PY0, 1.7); rr = rs.uniform(.15, .4)
        land = np.maximum(land, np.clip(1 - (((s - cs_) / (rr * 2.2)) ** 2 + ((y - cy_) / rr) ** 2), 0, 1))
    land = (land * RC._noise(w, h, max(2, w // 6), max(2, h // 6), 3, .5) > .3)
    col[land] = np.array([58, 66, 34]) * (1 + (rs.rand(int(land.sum())) - .5) * .25)[:, None]
    band = np.zeros((h, w))
    for _ in range(14):                                   # white cloud streaks running along the limb
        band += np.exp(-((dist - rs.uniform(.08, 1.3)) / rs.uniform(.025, .06)) ** 2) * (np.sin(s * rs.uniform(3, 8) + rs.uniform(0, 6)) > .1)
    band = np.clip(band * 1.3, 0, 1)
    col = col * (1 - band[..., None]) + np.array([168, 172, 182]) * band[..., None]
    haze = np.clip(1 - dist / .22, 0, 1)[..., None]       # pale atmosphere just inside the limb
    col = col * (1 - .5 * haze) + np.array([110, 140, 190]) * .5 * haze
    col[dist < .045] = (176, 196, 232)                    # thin bright rim
    c.c[...] = col
    c = T.cv('glow_star', 'star'); c.a[...] = 1.0; c.rgb((176, 180, 200))
    c = T.cv('glow_space', 'space'); c.a[...] = 1.0; c.rgb((5, 6, 12)); c.c[...] = c.c * (1 + rs.rand(c.h, c.w, 1) * .3)


FR.run('spaceship_cockpit_shell', build, paint, tex=(256, 256), budget=(300, 900),
     describe='spaceship cockpit room shell: diagonal console counter with lit panels under a slanted window of leaning struts, space with stars and a planet curve outside, octagonal bulkhead door in a chamfered frame with amber wall lights, ceiling beams, floor grilles and hazard strips',
     tags=['spaceship', 'space ship', 'cockpit', 'bridge', 'sci-fi', 'room', 'shell', 'window', 'bulkhead', 'door', 'console', 'stars', 'planet'], mount='floor')
