import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    R.part('metal', '#3a3a40').tube([((0, 0, 0), .075, .075), ((0, 0, .02), .075, .075), ((0, 0, .035), .03, .03), ((0, 0, .11), .042, .042),
                                     ((0, 0, .17), .015, .015), ((0, 0, .30), .012, .012)], 'stem', n=8, caps=(True, False))       # foot, turned stem
    R.part('glow_shade', '#f0d890').tube([((0, 0, .245), .155, .155), ((0, 0, .43), .085, .085)], 'shade', n=8, caps=(False, False))   # open cone shade


def paint(T):
    s = T('glow_shade', 'shade'); s.stripes(16, .93, vertical=True); s.hline(0, .8, px=1); s.hline(.97, .78)      # pleats, bound edges
    T('metal', 'stem').hline(.75, .7, hi=1.2)


prop('table_lamp', build, paint, tex=(64, 64), budget=(40, 170),
     describe='table lamp, round foot, turned vase-shaped stem, wide open cone lampshade',
     tags=['lamp', 'table lamp', 'light', 'lampshade', 'bedroom', 'desk'], mount='surface')
