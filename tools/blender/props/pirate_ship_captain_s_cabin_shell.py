# The "pirate ship captain's cabin" room shell, drawn in Ore room coordinates through O(x, y, z): curved hull ribs
# rising up both side walls and bending into the ceiling, ceiling beams across and along the cabin, and the stern
# window wall (sill, header and posts round three glowing windows on a night sea). Walls, floor and ceiling are box
# items in the record (back wall face z -2.00, side wall faces x +-2.60, ceiling 2.50); the item stands at the
# printed PLACE point so the model lands where it was drawn.
#   blender -b --factory-startup --python tools\blender\props\pirate_ship_captain_s_cabin_shell.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *
from _forest_rough import made_for

NAME = 'pirate_ship_captain_s_cabin_shell'
WIN_X = (-.1, .8, 1.7)       # window centres
WIN_W, WIN_Y0, WIN_Y1 = .8, 1.2, 1.88
ZW = -2.00                   # back wall face


def build(R):
    w = R.part('wood', '#4a2c16'); g = R.part('glow_window', '#3a4a8a')

    def bar(name, pts, hw, hd, face=O(0, 0, 1)):
        w.tube([(O(*p), hw, hd) for p in pts], name, n=4, rect=True, face=face, caps=(False, False))

    # hull ribs: up the side wall, bending into the ceiling (one shared arc, mirrored)
    arc = [(2.53, 0), (2.53, 1.15), (2.38, 1.85), (2.0, 2.3), (1.35, 2.43)]
    for s, z in ((-1, -1.88), (1, -1.88), (-1, -.75), (1, -.75), (-1, .45)):
        bar('rib', [(s * x, y, z) for x, y in arc], .07, .06)
    # ceiling beams: across between the rib tops, and two running fore and aft
    for z in (-1.88, -.75, .45):
        bar('beam_x', [(-1.4, 2.43, z), (1.4, 2.43, z)], .06, .07)
    for x in (-.8, .55):   # the lantern hangs from the left one at x -0.8
        bar('beam_z', [(x, 2.36, -1.95), (x, 2.36, 1.2)], .07, .06, face=O(0, 1, 0))
    # stern window wall: sill and header across, posts between the windows (5 cm proud of the wall)
    x0, x1 = WIN_X[0] - WIN_W / 2 - .1, WIN_X[-1] + WIN_W / 2 + .1
    bar('sill', [(x0, WIN_Y0 - .05, ZW + .05), (x1, WIN_Y0 - .05, ZW + .05)], .06, .05)
    bar('header', [(x0, WIN_Y1 + .05, ZW + .05), (x1, WIN_Y1 + .05, ZW + .05)], .06, .05)
    posts = [WIN_X[0] - WIN_W / 2 - .05] + [(a + b) / 2 for a, b in zip(WIN_X, WIN_X[1:])] + [WIN_X[-1] + WIN_W / 2 + .05]
    for x in posts:
        bar('post', [(x, WIN_Y0 - .1, ZW + .05), (x, WIN_Y1 + .1, ZW + .05)], .05, .045)
    # the glass: one glowing pane per window, 2 cm off the wall, a little smaller than the opening
    for i, x in enumerate(WIN_X):
        a, b = x - WIN_W / 2 + .03, x + WIN_W / 2 - .03
        g.quad([O(a, WIN_Y0, ZW + .02), O(b, WIN_Y0, ZW + .02), O(b, WIN_Y1, ZW + .02), O(a, WIN_Y1, ZW + .02)], 'pane', out=O(0, 0, 1))
    placement(R)


def paint(T):
    np = T.np
    for n in T.parts['wood']:
        q = T('wood', n)
        for k, x in enumerate((.18, .42, .66, .88)): q.vline(x, .84 if k % 2 else .9)
    p = T('glow_window', 'pane'); a = p.a; h, w = a.shape
    yy, xx = np.mgrid[0:h, 0:w]; v = yy / max(h - 1, 1); u = xx / max(w - 1, 1)
    sky = 1.05 + .1 * (np.sin(u * 9 + v * 4) * np.sin(u * 3.5 - v * 7) > .25)   # soft cloud bands
    sea = .62 + .08 * (np.sin(u * 30 + v * 5) > .6)                              # dark sea with a few glints
    a[...] = np.where(v < .58, sky * (1.0 - .15 * v), sea)
    a[(v > .575) & (v < .6)] = 1.15                                              # the horizon line
    for k in (1, 2): p.vline(k / 3, .45, px=max(1, w // 32))                    # muntins: 3 x 2 panes
    p.hline(.5, .45, px=max(1, h // 24))
    p.frame(0, 0, 1, 1, m=.6, hi=None)


prop(NAME, build, paint, tex=(128, 128), budget=(120, 320),
     describe="ship cabin room shell: curved hull ribs rising up both side walls and bending into the ceiling, ceiling beams across and along, stern window wall with sill, header and posts round three glowing windows on a night sea",
     tags=['ship', 'cabin', 'pirate', 'hull', 'ribs', 'beams', 'stern windows', 'room', 'shell'], mount='floor')
made_for(NAME, "pirate ship captain's cabin streaming room")
