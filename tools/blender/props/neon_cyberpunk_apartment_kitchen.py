# Neon cyberpunk apartment kitchenette: a 1.2 m run of base cupboards (three doors, three drawers, proud 2 cm) under a
# counter with a sink well and a gooseneck tap, a cooking pot and a can on the counter, wall cupboards (three doors)
# hung above, a glowing strip light under them. Stands against a wall. Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\neon_cyberpunk_apartment_kitchen.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

W = .6  # half width


def build(R):
    cab = R.part('cabinet', '#8a9a9c'); top = R.part('counter', '#6a7476'); met = R.part('metal', '#9aa0a4'); glow = R.part('glow_strip', '#60f0ff')
    # base run: body, toe kick, counter slab
    cab.box((-W, -.27, .08), (W, .3, .88), 'base', faces='lfr')
    cab.box((-W + .02, -.22, 0), (W - .02, .3, .08), 'kick', faces='f')
    top.box((-W - .02, -.31, .88), (W + .02, .3, .94), 'slab', faces='lfrt')
    # doors and drawers 2 cm proud of the base front
    for i in range(3):
        x0 = -W + .02 + i * (2 * W - .04) / 3; x1 = x0 + (2 * W - .04) / 3 - .02
        cab.box((x0, -.29, .12), (x1, -.27, .62), 'door', faces='lfrt')
        cab.box((x0, -.29, .66), (x1, -.27, .84), 'drawer', faces='lfrt')
    # sink well: a dark inset quad 1 cm above the counter, a gooseneck tap behind it
    met.quad([(-.42, -.2, .945), (-.06, -.2, .945), (-.06, .12, .945), (-.42, .12, .945)], 'sink')
    met.tube([((-.24, .2, .94), .018, .018), ((-.24, .2, 1.18), .016, .016), ((-.24, .1, 1.24), .014, .014), ((-.24, .03, 1.16), .012, .012)], 'tap', n=4, caps=(False, True))
    # cooking pot with a lid knob, and a can
    met.tube([((.22, -.02, .94), .12, .12), ((.22, -.02, 1.08), .12, .12), ((.22, -.02, 1.1), .125, .125), ((.22, -.02, 1.13), .02, .02), ((.22, -.02, 1.16), 0, 0)], 'pot', n=6, caps=(False, False))
    met.tube([((.46, .1, .94), .035, .035), ((.46, .1, 1.06), .035, .035)], 'can', n=5, caps=(False, True))
    # wall cupboards, 35 cm deep, hung 1.62 .. 2.32
    cab.box((-W, -.05, 1.62), (W, .3, 2.32), 'wall', faces='lfru')
    for i in range(3):
        x0 = -W + .02 + i * (2 * W - .04) / 3; x1 = x0 + (2 * W - .04) / 3 - .02
        cab.box((x0, -.07, 1.65), (x1, -.05, 2.29), 'wdoor', faces='lfrt')
    glow.box((-W + .05, -.03, 1.6), (W - .05, .06, 1.62), 'strip', faces='lfru')


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'cabinet':
                c.grad(1.06, .9)
                if name in ('door', 'wdoor'):
                    f = c.col('f'); f.frame(.06, .04, .94, .96, m=.8); f.vline(.82 if name == 'door' else .18, .45, .15, .55, px=2)  # inset line and a long handle
                if name == 'drawer': c.col('f').hline(.5, .5, .35, .65, px=2)
                if name == 'base': c.col('f').mul(.7)
                if name == 'kick': c.mul(.55)
            elif part == 'counter':
                c.grad(1.08, .92)
            elif part == 'metal':
                if name == 'sink': c.mul(.62); c.frame(m=1.25, hi=None); c.dot(.5, .7, 1.5, .4)
                else: c.grad(1.12, .82)


prop('neon_cyberpunk_apartment_kitchen', build, paint, tex=(128, 128), budget=(80, 260),
     describe='kitchenette run against a wall: base cupboards with three doors and three drawers under a counter with a sink well and gooseneck tap, a cooking pot and a can on top, wall cupboards with three doors above, a strip light under them',
     tags=['kitchen', 'kitchenette', 'cupboard', 'cabinet', 'counter', 'sink', 'apartment', 'cyberpunk'])
