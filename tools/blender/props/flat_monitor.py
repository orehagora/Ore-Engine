import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    p = R.part('plastic', '#18181c')
    p.box((-.29, -.015, .14), (.29, .02, .50), 'panel'); p.box((-.16, .02, .2), (.16, .045, .42), 'bulge', faces='lrbtu')
    p.box((-.035, .0, .02), (.035, .03, .2), 'neck', faces='lfrb'); p.box((-.14, -.09, 0), (.14, .10, .02), 'base', faces='lfrbt', top=(-.10, -.06, .10, .07))
    R.part('glow_screen', '#6a50c8', mat='glass').quad([(-.275, -.017, .158), (.275, -.017, .158), (.275, -.017, .485), (-.275, -.017, .485)], 'screen', out=(0, -1, 0), dens=1.3)


def paint(T):
    f = T('plastic', 'panel').col('f'); f.frame(.02, .03, .98, .95, m=.75, hi=None); f.dot(.93, .975, .8, 1.5)
    T('plastic', 'bulge').col(3).sub(.15, .2, .85, .8).stripes(4, .8)


prop('flat_monitor', build, paint, tex=(128, 64), budget=(40, 170),
     describe='flat widescreen LCD monitor, thin rectangular panel with narrow bezel, slim neck, flat rectangular foot',
     tags=['monitor', 'screen', 'flat', 'lcd', 'display', 'computer', 'desk'], mount='surface')
