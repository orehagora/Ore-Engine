import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    R.part('metal', '#2a2a30').box((-.10, -.22, .015), (.10, .22, .455), 'case')
    p = R.part('plastic', '#18181c'); p.box((-.10, -.236, .015), (.10, -.22, .455), 'bezel', faces='lfrtu')
    for sx in (-1, 1):
        for sy in (-1, 1): p.box((sx * .07 - .02, sy * .17 - .03, 0), (sx * .07 + .02, sy * .17 + .03, .015), 'foot', faces='lfrb')
    R.part('glow_panel', '#7a40ff').quad([(-.07, -.2365, .05), (.07, -.2365, .05), (.07, -.2365, .20), (-.07, -.2365, .20)], 'panel', out=(0, -1, 0))
    R.part('glow_led', '#40ff80').quad([(.05, -.2365, .425), (.07, -.2365, .425), (.07, -.2365, .44), (.05, -.2365, .44)], 'led', out=(0, -1, 0))


def paint(T):
    f = T('plastic', 'bezel').col('f')
    for i in range(3): f.frame(.12, .06 + i * .085, .88, .06 + i * .085 + .07, m=.7, hi=1.15)     # drive bays
    f.hline(.36, .75, .1, .9); f.frame(.1, .55, .9, .93, m=.6, hi=None)
    c = T('metal', 'case')
    c.col('l').sub(.15, .45, .7, .85).grid(6, 6, m=.8, hi=None); c.col('r').frame(.06, .05, .94, .95, m=.85)   # side vent, side panel
    c.col('b').sub(.1, .05, .9, .3).grid(4, 3, m=.72, hi=None)
    T('glow_panel', 'panel').grid(5, 5, m=.86, hi=None)


prop('pc_tower', build, paint, tex=(128, 128), budget=(40, 170),
     describe='desktop PC tower case, tall upright box, front bezel with drive bays, lit front window panel, power light, side vent, four feet',
     tags=['computer', 'tower', 'case', 'gaming', 'streamer'])
