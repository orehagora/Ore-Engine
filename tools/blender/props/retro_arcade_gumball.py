# Retro arcade room: gumball machine. A tapered square pedestal with a coin plate on the front, a square glass box of
# gumballs on top, a lid and a knob. Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_gumball.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    body = R.part('body', '#c02030'); glass = R.part('glass', '#d0c8e0'); metal = R.part('metal', '#b0b0b8')
    body.box((-.21, -.21, 0), (.21, .21, .78), 'base', faces='lfrbt', top=(-.18, -.18, .18, .18))
    metal.box((-.08, -.2, .46), (.08, -.17, .62), 'plate', faces='lfrbt')
    glass.box((-.2, -.2, .78), (.2, .2, 1.18), 'globe', faces='lfrbt')
    body.box((-.22, -.22, 1.18), (.22, .22, 1.25), 'lid', faces='lfrbtu')
    body.box((-.05, -.05, 1.25), (.05, .05, 1.31), 'knob', faces='lfrbt', top=(-.03, -.03, .03, .03))


def paint(T):
    import random
    rnd = random.Random(4)
    g = T('glass', 'globe')
    for c in (g.col('l'), g.col('f'), g.col('r')):
        for k in range(26): c.dot(rnd.uniform(.08, .92), rnd.uniform(.12, .95), 2.2, rnd.choice((.55, .75, 1.25, 1.4)), hi=1.5)
    T('glass', 'globe_c').mul(.85)
    p = T('metal', 'plate'); p.col('f').dot(.5, .4, 2.5, .6).rect(.3, .75, .7, .85, .6)
    T('body', 'base').col('f').frame(.15, .1, .85, .4, m=.72)


prop('retro_arcade_gumball', build, paint, tex=(64, 64), budget=(30, 90),
     describe='gumball vending machine, tapered square pedestal with a coin plate, square glass box of gumballs on top, lid with a knob',
     tags=['gumball', 'candy', 'vending', 'machine', 'arcade', 'glass'], mount='floor')
