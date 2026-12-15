# Wild west saloon bar: a long wooden bar counter (overhanging top slab, pilasters on the panelled front, a kick base
# and a brass foot rail) in front of a back bar (low cabinet, open shelves of bottles under a cornice, a dark back
# board) with a cask lying on the cabinet at the right end. Drawn in Ore ROOM coordinates (the bar runs along the
# back-left wall of the saloon), so placement() prints where the item goes.
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_bar.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *

ZW = -5.38   # the back board's back (the wall's face is at -5.40)


def build(R):
    wood = R.part('wood', '#7a4a2c'); shade = R.part('shade', '#3a2418'); glass = R.part('glass', '#8a5a24'); gg = R.part('glass_green', '#4a6a30'); gr = R.part('glass_red', '#7a2a22')
    brass = R.part('metal', '#b08a40'); cask = R.part('wood_barrel', '#7a4a2a')
    F = O(0, 0, 1)
    # back bar: dark back board, low cabinet, three uprights, shelf boards, a cornice
    shade.quad([O(-3.9, 1.1, ZW + .02), O(-1.5, 1.1, ZW + .02), O(-1.5, 2.25, ZW + .02), O(-3.9, 2.25, ZW + .02)], 'board', out=F)
    wood.box(O(-3.9, 0, ZW), O(-1.5, 1.1, -4.95), 'cabinet', faces='lfrt')
    for x in (-3.9, -2.7, -1.5):
        wood.box(O(x - .03, 1.1, ZW), O(x + .03, 2.25, -5.06), 'upright', faces='lfrt')
    for y in (1.12, 1.5, 1.88):
        wood.box(O(-3.9, y, ZW), O(-1.5, y + .04, -5.08), 'shelf', faces='ftu')
    wood.box(O(-3.95, 2.24, ZW), O(-1.45, 2.34, -5.0), 'cornice', faces='lfrtu')
    # bottles: flat six-sided silhouettes standing on each shelf, three paint styles
    k = 0
    for y in (1.16, 1.54, 1.92):
        for i in range(9):
            x = -3.76 + i * .26 + (.03 if i % 2 else 0); h = .32 if (i + k) % 3 else .26; w = .055 if (i + k) % 4 else .07; z = -5.2
            (glass, gg, gr)[(i * 2 + k) % 3].poly([O(x - w, y, z), O(x + w, y, z), O(x + w, y + h * .64, z), O(x + .016, y + h, z), O(x - .016, y + h, z), O(x - w, y + h * .64, z)],
                       'b%d' % ((i + k) % 3), uvs=[(0, 0), (1, 0), (1, .64), (.68, 1), (.32, 1), (0, .64)], out=F)
        k += 1
    # cask on its side on the cabinet, its end toward the room
    cask.tube([(O(-.82, 1.12, -4.26), .23, .23), (O(-.82, 1.42, -4.26), .28, .28), (O(-.82, 1.72, -4.26), .23, .23)], 'cask', n=8, caps=(False, True))
    # bar counter: top slab, body, pilasters, kick base, foot rail
    wood.box(O(-3.7, 1.04, -4.62), O(-.45, 1.12, -3.9), 'top', faces='lfrtu')
    wood.box(O(-3.65, 0, -4.58), O(-.5, 1.04, -3.98), 'front', faces='lfr')
    for x in (-3.3, -2.5, -1.7, -.9):
        wood.box(O(x - .045, .1, -3.98), O(x + .045, 1.0, -3.95), 'pilaster', faces='lfrt')
    wood.box(O(-3.65, 0, -3.98), O(-.5, .1, -3.93), 'kick', faces='frt')
    brass.tube([(O(-3.6, .2, -3.84), .018, .018), (O(-.55, .2, -3.84), .018, .018)], 'rail', n=3, caps=(False, False))
    placement(R)


def paint(T):
    np = T.np
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'wood':
                c.grad(1.08, .88)
                if name == 'front':   # vertical boards with raised panels between the pilasters
                    f = c.col('f')
                    for k in range(18): f.vline(min(k / 18, .99), .8)
                    for k in range(4): f.frame(.02 + k * .25, .2, .23 + k * .25, .8, .7, 1.12)
                if name == 'top': c.mul(1.05)
            elif part.startswith('glass'):   # three bottle styles: dark green, amber with a label, clear with a cork
                c.mat('glass', seed=len(name), level=(.75, 1.0, 1.2)[int(name[1])])
                c.vline(.3, 1.25, .1, .6)
                if name == 'b1': c.rect(.05, .3, .95, .55, 1.4)
                if name == 'b2': c.rect(.3, 0, .7, .12, .6)
                if part == 'glass_red': c.rect(.05, .35, .95, .5, 1.3)
            elif part == 'wood_barrel':
                c.grad(1.06, .9)
                if name == 'cask':
                    for y in (.12, .3, .7, .88): c.hline(y, .5, px=2)
                    for k in range(16): c.vline(min(k / 16, .99), .82)
                else:
                    c.ring(.5, .5, min(c.w, c.h) * .44, .55, 2)
                    for k in range(5): c.vline((k + .5) / 5, .82)
            elif part == 'metal': c.grad(1.15, .8)
            elif part == 'shade': c.grad(1.0, .85)


prop('wild_west_saloon_bar', build, paint, tex=(128, 128), budget=(180, 330),
     describe='saloon bar: long wooden bar counter with an overhanging top, pilasters on a panelled front, kick base and foot rail, in front of a back bar of open shelves full of bottles under a cornice, a cask lying on the low cabinet',
     tags=['bar', 'counter', 'saloon', 'western', 'bottles', 'shelves', 'barrel', 'cask', 'pub', 'tavern', 'floor'], mount='floor')
