import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):                                                    # hangs on a wall: the back (+Y) is the wall side
    R.part('wood', '#6a4426').box((-.4, -.11, .16), (.4, .11, .19), 'plank')
    m = R.part('metal', '#2a2a30')
    for x in (-.28, .28):                                        # L brackets with a diagonal brace
        m.box((x - .012, .09, 0), (x + .012, .11, .16), 'upright', faces='lfrbu'); m.box((x - .012, -.08, .145), (x + .012, .09, .16), 'arm', faces='lfru')
        m.quad([(x - .012, .09, .02), (x + .012, .09, .02), (x + .012, -.07, .145), (x - .012, -.07, .145)], 'brace', out=(0, -1, -1))


def paint(T):
    T('wood', 'plank_c').frame(0, 0, 1, 1, m=.86, hi=1.06)
    T('metal', 'upright').col('f').dot(.5, .3, .8, .6).dot(.5, .8, .8, .6)


prop('wall_shelf', build, paint, tex=(64, 64), budget=(40, 170),
     describe='wall-mounted shelf, one long flat plank carried by two L-shaped metal brackets with diagonal braces',
     tags=['shelf', 'wall shelf', 'plank', 'bracket', 'storage', 'wall'], mount='wall')
