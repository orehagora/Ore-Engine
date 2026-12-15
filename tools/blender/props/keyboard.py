import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

zt = lambda y: .014 + (y + .075) / .15 * .016


def build(R):
    p = R.part('plastic', '#c8c4b8')
    p.loft([rect(-.22, -.075, .22, .075, 0), [(-.22, .075, .03), (-.22, -.075, .014), (.22, -.075, .014), (.22, .075, .03)]], 'base', colnames='lfrb')
    k = R.part('keys', '#e8e4d8')
    for name, x0, y0, x1, y1 in (('main', -.21, -.062, .07, .04), ('fn', -.21, .05, .07, .068), ('nav', .082, -.062, .125, .068), ('num', .137, -.062, .21, .068)):
        P = [(x0, y1), (x0, y0), (x1, y0), (x1, y1)]
        k.loft([[(x, y, zt(y)) for x, y in P], [(x, y, zt(y) + .009) for x, y in P]], name, caps=(False, True), dens=1.6)   # key blocks stand proud of the sloped case


def paint(T):
    for n, nx, ny in (('main', 14, 4), ('fn', 12, 1), ('nav', 3, 5), ('num', 4, 5)): T('keys', n + '_c').grid(nx, ny, m=.66, hi=1.1)
    m = T('keys', 'main_c'); m.rect(.3, .76, .7, .98, 1.06)   # space bar
    T('plastic', 'base_c').frame(0, 0, 1, 1, m=.85)


prop('keyboard', build, paint, tex=(128, 64), budget=(40, 170),
     describe='computer keyboard, low sloped wedge case, raised key blocks: main keys, function row, navigation cluster, number pad',
     tags=['keyboard', 'keys', 'computer', 'typing', 'desk', 'peripheral'], mount='surface')
