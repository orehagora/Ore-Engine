# Forest treehouse room: the rustic plank bookshelf of room_forest.png. Four rough square posts, three hewn planks
# (the top one mossy), a dark board back, chunky leaning books on the lower two planks, two red spotted toadstools
# on top and ivy hanging over the front.
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_common import *

X0, X1, D = -.62, .62, .16          # plank ends, half depth
PLANKS = (.1, .5, .97)               # top surface of each plank
# books per shelf: (x start, width, height, lean, part)
BOOKS = {1: [(-.1, .07, .27, 0, 'a'), (-.025, .075, .3, 0, 'b'), (.055, .07, .28, 0, 'c'), (.13, .07, .25, 0, 'b'), (.33, .09, .27, .02, 'c')],
         0: [(-.14, .065, .27, -.09, 'b'), (-.02, .085, .27, 0, 'c'), (.07, .07, .3, 0, 'a'), (.145, .075, .29, 0, 'a'), (.225, .06, .27, 0, 'b')]}


def book(p, x, w, h, lean, z, rnd, name):
    y0, y1 = -.12 + rnd.uniform(0, .02), .1
    lo = rect(x, y0, x + w, y1, z + .002); hi = [q + Vector((lean, 0, h - .002)) for q in rect(x, y0, x + w, y1, z)]
    p.loft([lo, hi], name, caps=(False, True), skip=(3,), colnames='lfrb')


def build(R):
    rnd = random.Random(7)
    w = R.part('wood', '#6e4a2a')
    for x in (X0 + .05, X1 - .05):
        for y in (-D + .04, D - .04):
            hewn(w, (x, y, 0), (x + rnd.uniform(-.01, .01), y, PLANKS[2] + .07), .037, .037, 'post', rnd, segs=1, face=(0, -1, 0), caps=(False, True))
    for z in PLANKS:
        hewn(w, (X0, 0, z - .025), (X1, 0, z - .025), D, .025, 'plank', rnd, segs=1, jit=.01, face=(0, 0, 1))
    bk = R.part('backboard', '#4a301c', mat='wood')
    bk.quad([(X0 + .05, D - .03, .05), (X1 - .05, D - .03, .05), (X1 - .05, D - .03, PLANKS[2] - .05), (X0 + .05, D - .03, PLANKS[2] - .05)], 'boards', out=(0, -1, 0))
    m = R.part('moss', '#5a7a2c', mat='leaf')                    # moss cushions along the top plank
    for a, b in ((-.6, -.15), (.15, .6)):
        m.loft([[Vector((a, -D + .01, PLANKS[2] - .002)), Vector((a, -.04, PLANKS[2] + .03)), Vector((a, D - .02, PLANKS[2] - .002))],
                [Vector((b, -D + .01, PLANKS[2] - .002)), Vector((b, -.06, PLANKS[2] + .025)), Vector((b, D - .02, PLANKS[2] - .002))]], 'moss', caps=(True, True), skip=(2,))
    parts = {'a': R.part('books', '#8a3a30', mat='card'), 'b': R.part('books_b', '#4e6a3a', mat='card'), 'c': R.part('books_c', '#4a4a7e', mat='card')}
    for row, books in BOOKS.items():
        for i, (x, bw, bh, lean, k) in enumerate(books):
            book(parts[k], x, bw, bh, lean, PLANKS[row], rnd, 'bk')
    st = R.part('stem', '#ddd4c2', mat='ceramic'); cap = R.part('cap', '#b02c24', mat='ceramic'); sp = R.part('spots', '#efe6d2', mat='ceramic')
    toadstool(st, cap, sp, (-.34, -.01, PLANKS[2] + .02), .3, .2, rnd, lean=(.01, 0), n=7, name='big')
    toadstool(st, cap, sp, (.0, .0, PLANKS[2] + .02), .17, .1, rnd, lean=(.01, 0), n=6, name='small')
    lf = R.part('leaf', '#4a7a2a')
    for x, z, dx, dz in ((-.28, .95, -.5, -1), (-.2, .86, .3, -1), (-.34, .78, -.8, -.6), (-.42, .66, -.2, -1), (-.5, .55, -.9, -.4),
                         (.42, .95, .6, -.8), (.48, .85, -.3, -1), (.44, .74, .7, -.9), (.4, .64, -.2, -1)):
        leaf(lf, (x, -D - .03, z), (dx, -.15, dz), .15, .13, 'ivy', lift=0, face=(0, -1, .25))


def paint(T):
    for k in ('books', 'books_b', 'books_c'):
        c = T(k, 'bk'); c.rect(0, .12, 1, .18, 1.28); c.rect(0, .78, 1, .84, 1.25); c.rect(0, .9, 1, 1, .9)   # gold bands near the spine ends
    T('backboard', 'boards').stripes(5, .78, vertical=True, duty=.06).grad(.95, .75)
    pl = T('wood', 'plank'); pl.hline(.5, .8)
    T('cap', 'big_cap').grad(1.12, .85); T('cap', 'small_cap').grad(1.12, .85)
    T('moss', 'moss').mul(1.0)


prop('forest_plank_bookshelf', build, paint, tex=(128, 128), budget=(100, 420),
     describe='rustic open bookshelf of three rough hewn planks on four square posts, a dark board back, chunky books standing and one leaning, two spotted toadstools on the mossy top, ivy hanging over the front',
     tags=['bookshelf', 'bookcase', 'shelf', 'books', 'rustic', 'mushroom', 'toadstool', 'ivy', 'forest', 'treehouse'])

if IN_BLENDER:  # this prop belongs to the forest room, not the template
    f = os.path.join(PROJ, 'assets', 'props', 'forest_plank_bookshelf', 'forest_plank_bookshelf.json'); d = json.load(open(f)); d['made_for'] = 'forest treehouse room'
    json.dump(d, open(f, 'w'), indent=1)
