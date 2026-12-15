# Small timber-framed cottage: stone footing and doorstep, plaster walls with dark timber posts, beams and braces,
# steep shingled gable roof with overhanging eaves, stone chimney, plank door (own part, hinged) and lit windows.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('house_small', 'level_piece', tex=(128, 128), budget=(60, 200))
X, Y, Z0, Z1, ZR = 2.0, 1.3, .3, 2.2, 3.5
st = P.part('stone', masonry(Sheet(grad=.3, noise=.16), 0, 0, 1, 1, 5, 3, 2), '#8a8680', island=(50, 26))
box(st, (-X - .06, -Y - .06, 0), (X + .06, Y + .06, Z0), top=FULL); pbox(st, (-1.2, -Y - .45, 0), (0, -Y, .16))
pbox(st, (1.0, .15, 2.5), (1.5, .65, 3.95), skip='t'); pbox(st, (.94, .09, 3.95), (1.56, .71, 4.07))
w = P.part('wall', 'plaster', '#e2d6b8', island=(110, 50)); FRW, GAB = (0, 0, .6, 1), (.6, 0, 1, 1)
for y in (-Y, Y): quad(w, [(-X, y, Z0), (X, y, Z0), (X, y, Z1), (-X, y, Z1)], FRW)
for x in (-X, X): proj(w, [(x, -Y, Z0), (x, Y, Z0), (x, Y, Z1), (x, 0, ZR), (x, -Y, Z1)], GAB, (-Y, Z0, Y, ZR), (1, 2))
r = P.part('roof', 'shingles', '#8a4030', island=(110, 60), rows=6, cols=9); TOPR, EDG = (0, .12, 1, 1), (0, 0, 1, .12)
P.area('roof', EDG, Sheet(grad=.4, noise=.1))
for sg in (-1, 1): slab(r, [(-2.25, sg * 1.62, 1.96), (2.25, sg * 1.62, 1.96), (2.25, 0, 3.58), (-2.25, 0, 3.58)], (0, 0, -.14), TOPR, EDG)
d = P.part('door', 'door', '#6a4426', pivot=(-1.05, -Y - .04, Z0), island=(30, 56), n=4)
pbox(d, (-1.05, -Y - .07, Z0), (-.15, -Y - .01, 1.95))
gl = P.part('glow_window', Sheet(grad=.3, noise=.06).line(.5, 0, .5, 1, -.4, 1.5).line(0, .5, 1, .5, -.4, 1.5).outline(0, 0, 1, 1, -.4, 1.5), '#ffd870', island=(24, 20))
tm = P.part('timber', Sheet(grad=.2, noise=.14, streak=.3), '#4a3020', island=(30, 30))
def pn(p, plane, a0, b0, a1, b1, off, skew=0):
    """a pane on a wall: plane ('y', value) or ('x', value); (a, b) = (along the wall, z); skew slants it (a brace)"""
    k, v = plane; o = v + math.copysign(off, v)
    pts = [(a0, b0), (a0 + .14 if skew else a1, b0), (a1 + (.14 if skew else 0), b1), (a1 if skew else a0, b1)]
    quad(p, [(a, o, b) if k == 'y' else (o, a, b) for a, b in pts])
for y in (-Y, Y):
    for a0, a1 in ((-X, -X + .16), (X - .16, X)): pn(tm, ('y', y), a0, Z0, a1, Z1, .015)
    pn(tm, ('y', y), -X, Z1 - .16, X, Z1, .017); pn(tm, ('y', y), -X, Z0, X, Z0 + .1, .017)
    pn(tm, ('y', y), -1.84, Z0 + .1, -1.2, Z1 - .16, .013, 1); pn(tm, ('y', y), 1.7, Z0 + .1, 1.06, Z1 - .16, .013, 1)
pn(tm, ('y', -Y), -.02, Z0, .14, Z1, .015); pn(tm, ('y', -Y), -1.14, Z0, 0, 2.06, .012)
pn(tm, ('y', -Y), .42, .95, 1.42, 1.85, .02); pn(gl, ('y', -Y), .5, 1.03, 1.34, 1.77, .035)
pn(tm, ('y', Y), -.6, .95, .4, 1.85, .02); pn(gl, ('y', Y), -.52, 1.03, .32, 1.77, .035)
for x in (-X, X):
    pn(tm, ('x', x), -Y, Z1 - .08, Y, Z1 + .08, .015); pn(tm, ('x', x), -.08, Z1, .08, ZR - .1, .013)
    for a0, a1 in ((-Y, -Y + .16), (Y - .16, Y)): pn(tm, ('x', x), a0, Z0, a1, Z1, .017)
    pn(tm, ('x', x), -.5, .95, .5, 1.8, .02); pn(gl, ('x', x), -.42, 1.03, .42, 1.72, .035)
P.finish(describe='small timber-framed cottage, stone footing and doorstep, plaster walls with dark posts, beams and braces, steep shingled gable roof with overhanging eaves, stone chimney, plank door, four lit windows',
         tags=['house', 'cottage', 'hut', 'home', 'building', 'village', 'town', 'timber frame'], solid=[4.4, 3.8, 3.2], made_for='village and town levels')
