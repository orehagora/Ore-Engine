import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

SHELF = (.08, .465, .825)            # z of each shelf floor
BLOCKS = [(-.40, .16, .30), (-.23, .22, .25), (0, .14, .31), (.15, .20, .27),      # (x start, width, height) of each run of books
          (-.40, .24, .26), (-.14, .12, .30), (0, .25, .22),
          (-.40, .13, .29), (-.26, .26, .24), (.02, .16, .30), (.2, .19, .12)]
ROW = (0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 2)


def build(R):
    w = R.part('wood', '#6a4426')
    for sx in (-1, 1): w.box((sx * .45, -.15, 0), (sx * .42, .15, 1.2), 'side', faces='lfrbt')
    w.box((-.42, -.15, 1.17), (.42, .15, 1.2), 'top', faces='fbtu'); w.box((-.42, -.14, 0), (.42, .15, .08), 'plinth', faces='fbt')
    for z in SHELF[1:]: w.box((-.42, -.14, z - .025), (.42, .15, z), 'shelf', faces='ftu')
    w.quad([(-.42, .14, .08), (.42, .14, .08), (.42, .14, 1.17), (-.42, .14, 1.17)], 'backboard', out=(0, -1, 0))
    a = R.part('books', '#7a3030', mat='card'); b = R.part('books_b', '#2a4a7a', mat='card')
    for i, (x, bw, bh) in enumerate(BLOCKS):                    # runs of books of different heights, some lying flat
        z = SHELF[ROW[i]]; (a if i % 2 == 0 else b).box((x, -.11 + .02 * (i % 3), z), (x + bw, .13, z + bh), 'bk%d' % i, faces='lfrt')


def paint(T):
    rnd = random.Random(4)
    for i, (x, bw, bh) in enumerate(BLOCKS):
        f = T('books' if i % 2 == 0 else 'books_b', 'bk%d' % i).col('f'); n = max(2, int(bw / .035)); flat = bh < .15
        for k in range(n):                                       # one spine each: its own shade, a dark gap, a title band
            m = rnd.uniform(.74, 1.18)
            if flat: f.rect(0, k / n, 1, (k + 1) / n, m); f.hline(min(k / n, .99), .6)
            else: f.rect(k / n, 0, (k + 1) / n, 1, m); f.vline(min(k / n, .99), .6); f.rect(k / n + .25 / n, .15, (k + .8) / n, .25, 1.25)
    T('wood', 'backboard').mul(.7)
    T('wood', 'plinth').col('f').frame(0, 0, 1, 1, m=.8)


prop('bookshelf', build, paint, tex=(128, 128), budget=(40, 350),
     describe='tall open bookcase with three shelves full of upright books of uneven heights, side panels, top board, plinth, back board',
     tags=['bookshelf', 'bookcase', 'books', 'shelves', 'furniture', 'storage'])
