# Market stall: plank counter on four posts (the back pair taller), a sloping striped awning with a zigzag valance
# hanging from its front edge, two tilted crates of round fruit and a row of loaves on the counter.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('market_stall', 'level_piece', tex=(64, 64), budget=(120, 250))
PL, BE = (0, .3, 1, 1), (0, 0, 1, .3)
w = P.part('wood', boards(Sheet(grad=.3, noise=.16, streak=.3), 0, 0, 1, 1, 6, 4), '#8a6238', island=(50, 50)); P.paint['wood'][0][0] = list(PL)
P.area('wood', BE, Sheet(grad=.5, noise=.14, streak=.3))
pbox(w, (-1.0, -.33, .1), (1.0, .33, .8), PL); pbox(w, (-1.06, -.4, .8), (1.06, .38, .86), BE)
for x in (-1.0, 1.0):
    beam(w, (x, -.33, 0), (x, -.33, 2.0), .09, .09, BE); beam(w, (x, .33, 0), (x, .33, 2.4), .09, .09, BE)
aw = P.part('awning', Sheet(grad=.25, noise=.12).grid(0, 0, 1, 1, 7, 1, -.34, .5, 1), '#d8483a', island=(60, 40)); TOPA, VAL = (0, .25, 1, 1), (0, 0, 1, .25)
A = [(-1.2, -.8, 1.92), (1.2, -.8, 1.92), (1.2, .45, 2.46), (-1.2, .45, 2.46)]
quad(aw, A, TOPA); quad(aw, [(x, y, z - .03) for x, y, z in A], TOPA)
for i in range(7):
    x0, x1 = -1.2 + 2.4 * i / 7, -1.2 + 2.4 * (i + 1) / 7
    aw.face([(x0, -.8, 1.92), (x1, -.8, 1.92), (x1, -.82, 1.78), ((x0 + x1) / 2, -.83, 1.66), (x0, -.82, 1.78)], [uvmap(VAL, i / 7, 1), uvmap(VAL, (i + 1) / 7, 1), uvmap(VAL, (i + 1) / 7, .5), uvmap(VAL, (i + .5) / 7, 0), uvmap(VAL, i / 7, .5)])
bx = P.part('box', 'crate', '#a07a48', island=(24, 24))
go = P.part('goods', Sheet(grad=.5, noise=.1).ell(.2, .5, .5, .85, .25), '#e8902a', island=(16, 16), edge=0)
for cx in (-.6, .0):
    lo = Vector((cx - .26, -.3, .86)); pts = lambda z0, z1: [(lo.x, lo.y, z0), (lo.x + .52, lo.y, z0), (lo.x + .52, lo.y + .5, z1), (lo.x, lo.y + .5, z1)]
    skin(bx, [pts(0.86, .98), pts(1.0, 1.22)]); quad(bx, pts(.95, 1.17), (.3, .3, .7, .7))
    for i in range(3):
        ball(go, (cx - .16 + .16 * i, -.14 + .1 * (i % 2), 1.03 + .05 * (i % 2)), .09, n=4, rows=2, a0=-10, phase=.2 * i)
for i in range(2): tube(go, [((.42 + .2 * i, -.2, .9), 0), ((.42 + .2 * i, -.12, .96), .07, .06), ((.42 + .2 * i, .08, .96), .07, .06), ((.42 + .2 * i, .16, .9), 0)], n=4)
P.finish(describe='market stall, plank counter on four posts, sloping striped awning with a zigzag valance along its front edge, two tilted crates of round fruit and a row of loaves on the counter',
         tags=['market stall', 'stall', 'shop', 'vendor', 'market', 'town', 'village', 'awning', 'trade'], solid=[2.1, .85, .7], made_for='town and village market squares: shops, trading', offcentre=True)
