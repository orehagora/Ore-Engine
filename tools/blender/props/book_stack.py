import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

BOOKS = (('cover_a', '#4a5a2a', .25, .18, .05, 7), ('cover_b', '#2a3a7a', .23, .165, .045, -9), ('cover_c', '#8a2a2a', .21, .15, .04, 14))   # part, tint, w, d, h, turn


def build(R):
    paper = R.part('paper', '#e0d8c0'); z = 0
    for name, col, w, d, h, turn in BOOKS:                       # each book: two cover boards, a spine, the page block set back between them
        c = R.part(name, col, mat='card'); c.xf = paper.xf = rot('z', turn)
        c.box((-w / 2, -d / 2, z), (w / 2, d / 2, z + .006), 'board', faces='lfrbu'); c.box((-w / 2, -d / 2, z + h - .006), (w / 2, d / 2, z + h), 'board', faces='lfrbt')
        c.box((-w / 2, -d / 2, z + .006), (-w / 2 + .006, d / 2, z + h - .006), 'spine', faces='lfb')
        paper.box((-w / 2 + .006, -d / 2 + .008, z + .006), (w / 2 - .008, d / 2 - .008, z + h - .006), 'pages', faces='frb'); z += h


def paint(T):
    p = T('paper', 'pages'); p.stripes(max(2, p.h // 2), .86)                    # page edges
    for name, *_ in BOOKS:
        T(name, 'board_c').frame(.04, .06, .96, .94, m=.85, hi=1.08); T(name, 'board_c').frame(.2, .25, .8, .5, m=.8, hi=None)
        s = T(name, 'spine').col('l'); s.vline(.15, .8); s.vline(.85, .8)


prop('book_stack', build, paint, tex=(64, 64), budget=(40, 170),
     describe='stack of three closed hardback books lying flat, each turned a little differently, page blocks set back between the cover boards',
     tags=['books', 'book stack', 'pile', 'reading', 'clutter'], mount='surface')
