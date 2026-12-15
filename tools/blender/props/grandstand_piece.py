# Grandstand piece: 4 m wide slice of a spectator stand. Four stepped tiers with a row of seats on each, stepped
# side cheeks, a front rail, a back wall, and a flat canopy roof on two posts standing inside the slice. Tiles along
# X. The track side is -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('grandstand_piece', tex=(128, 64), budget=(40, 200))
c = P.part('concrete', 'blocks', '#9a9a94', island=(60, 40), rows=4, cols=4, bevel=.05, jit=.06, tile=True)
st = [(-2.5, 0), (-2.5, .7)]
for i in range(4): y = -2.5 + (i + 1) * 1.0; st += [(y, .7 + i * .55), (y, .7 + (i + 1) * .55)]
st += [(2.5, 2.9), (2.5, 0)]                                                                                # (y, z): the stepped outline from the side
for (y0, z0), (y1, z1) in zip(st, st[1:]): quad(c, [(-2, y0, z0), (2, y0, z0), (2, y1, z1), (-2, y1, z1)])
for sg in (-1, 1): proj(c, [(sg * 2, y, z) for y, z in st], FULL, (-2.5, 0, 2.5, 2.9), (1, 2))             # cheeks
s = P.part('seat', Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 8, 1, -.3, .16, 1).line(0, .55, 1, .55, -.2, 1), '#2858b8', island=(60, 12))
for i in range(4):
    y = -2.5 + i * 1.0 + .45; z = .7 + i * .55
    box(s, (-1.9, y, z), (1.9, y + .4, z + .1), each=True, top=FULL); quad(s, [(-1.9, y + .4, z + .1), (1.9, y + .4, z + .1), (1.9, y + .48, z + .5), (-1.9, y + .48, z + .5)])
m = P.part('metal', 'metal', '#5a6068', island=(40, 20), streak=.3)
for x in (-1.2, 1.2): beam(m, (x, 2.3, 2.9), (x, 2.3, 5.2), .14, .14, caps=(False, False)); beam(m, (x, 2.3, 4.2), (x, .2, 5.3), .08, .08, caps=(False, False))
for z in (1.15, 1.6): beam(m, (-2, -2.5, z), (2, -2.5, z), .05, .05, caps=(False, False))                   # front rail, open ends
for x in (-1.5, 0, 1.5): beam(m, (x, -2.5, .7), (x, -2.5, 1.6), .05, .05, caps=(False, False))
r = P.part('roof', Sheet(grad=.1).grid(0, 0, 1, 1, 8, 1, -.16, .85, 1), '#c8ccd2', island=(50, 40))
A = [(-2, -2.3, 5.55), (2, -2.3, 5.55), (2, 2.6, 5.2), (-2, 2.6, 5.2)]
quad(r, A); quad(r, [Vector(q) - Vector((0, 0, .12)) for q in A]); quad(r, [A[0], A[1], Vector(A[1]) - Vector((0, 0, .12)), Vector(A[0]) - Vector((0, 0, .12))], (0, 0, 1, .1))
P.finish(describe='grandstand slice, four stepped concrete tiers each with a row of seats, stepped side cheeks, front rail, flat canopy roof on two posts',
         tags=['grandstand', 'stand', 'bleachers', 'seats', 'spectators', 'stadium', 'racing', 'track', 'circuit', 'tiling'], solid=[4, 2.9, 5],
         made_for='racing circuits and stadiums: tile along the main straight', kind='level_piece', tile=4)
