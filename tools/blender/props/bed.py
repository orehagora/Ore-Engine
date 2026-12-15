import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):                                                    # head end at the back (+Y), foot end to the front
    w = R.part('wood', '#6a4426')
    w.box((-.52, .98, 0), (.52, 1.03, .85), 'head'); w.box((-.52, -1.03, 0), (.52, -.98, .42), 'foot')
    for sx in (-1, 1): w.box((sx * .48, -.98, .20), (sx * .52, .98, .34), 'rail', faces='lrtu')
    s = R.part('sheet', '#d8d4c8'); s.box((-.48, -.98, .28), (.48, .98, .50), 'mattress', faces='lfrbt')
    s.box((-.495, .45, .50), (.495, .60, .535), 'fold', faces='lfrbt')                                   # sheet turned back over the blanket
    R.part('blanket', '#5a4a9a').loft([rect(-.505, -.995, .505, .45, .31), rect(-.505, -.995, .505, .45, .50), rect(-.47, -.965, .47, .45, .53)], 'cover', caps=(False, True), colnames='lfrb')
    R.part('pillow', '#e8e4dc', mat='fabric').tube([((0, .77, .50), .28, .14), ((0, .77, .56), .34, .18), ((0, .77, .615), .25, .12)], 'pillow', n=8, sq=.5, caps=(False, True))


def paint(T):
    c = T('blanket', 'cover_c'); c.stripes(5, .84, vertical=True, duty=.35); c.stripes(8, .86, duty=.35)     # plaid
    b = T('blanket', 'cover')
    for k in 'lfr': b.col(k).stripes(6, .86, vertical=True, duty=.35)
    b.hline(.62, .8)
    h = T('wood', 'head').col('f'); h.frame(.06, .05, .94, .6, m=.78); T('wood', 'foot').col('f').frame(.06, .1, .94, .9, m=.78)
    T('sheet', 'mattress').hline(.5, .85)
    T('pillow', 'pillow_c').frame(.1, .1, .9, .9, m=.9, hi=1.05)


prop('bed', build, paint, tex=(128, 128), budget=(40, 350),
     describe='single bed, tall headboard at the back, low footboard, side rails, thick mattress, blanket draped over the lower two thirds, one pillow at the head end',
     tags=['bed', 'bedroom', 'furniture', 'sleep', 'mattress', 'blanket'])
