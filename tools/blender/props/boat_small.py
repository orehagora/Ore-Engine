# Small rowing boat: a planked hull with a pointed bow (-Y) rising at the front and a flat transom at the stern,
# a gunwale rail round the top, the darker inside showing, two seat thwarts across and a pair of oars resting inside.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('boat_small', 'level_piece', tex=(64, 64), budget=(90, 200))
# stations bow -> stern: (y, half width, keel z, gunwale z)
ST = [(-1.2, 0, .14, .62), (-.95, .3, .06, .56), (-.5, .52, 0, .5), (0, .58, 0, .48), (.5, .55, .02, .48), (.95, .46, .08, .5)]
def sec(y, w, zk, zg, k=1.0, dz=0.0):
    if w == 0: return [Vector((0, y, zg))] * 5
    pts = [(-w, zg), (-w * .85, zk + (zg - zk) * .45), (0, zk), (w * .85, zk + (zg - zk) * .45), (w, zg)]
    return [Vector((x * k, y, z if i in (0, 4) else z + dz)) for i, (x, z) in enumerate(pts)]
OUT = [sec(*s) for s in ST]; INN = [sec(*s, k=.88, dz=.06) for s in ST]
HS = Sheet(grad=.2, noise=.14, streak=.25)
for u in (.12, .25, .38, .62, .75, .88): HS.line(u, 0, u, 1, -.3, 1)                 # strakes along the hull
h = P.part('hull', HS, '#8a5a32', island=(60, 50))
skin(h, [OUT[0][:1]] + OUT[1:], FULL, closed=False)
proj(h, OUT[-1], FULL, (-.5, 0, .5, .5), (0, 2))                                       # transom
ins = P.part('inside', boards(Sheet(grad=-.3, noise=.12, streak=.2), 0, 0, 1, 1, 5), '#5e3e22', island=(40, 40))
skin(ins, [INN[0][:1]] + INN[1:], FULL, closed=False)
proj(ins, INN[-1], FULL, (-.5, 0, .5, .5), (0, 2))
t = P.part('trim', Sheet(grad=.3, noise=.1), '#5a3a20', island=(30, 10))
for side in (0, 4):   # gunwale: a flat strip from the outer to the inner top edge, raised a little
    for A, B, C, D in zip(OUT, OUT[1:], INN, INN[1:]):
        quad(t, [A[side], B[side], D[side] + Vector((0, 0, .03)), C[side] + Vector((0, 0, .03))])
st = P.part('seat', boards(Sheet(grad=.2, noise=.12), 0, 0, 1, 1, 2, vertical=False), '#a87a4a', island=(24, 16))
for y, w in ((-.4, .44), (.45, .47)): pbox(st, (-w, y - .09, .3), (w, y + .09, .35))
o = P.part('oar', Sheet(grad=.2, noise=.1, streak=.2), '#b08a5a', island=(16, 30))
for sg in (-1, 1):
    a, b = Vector((sg * .3, .85, .5)), Vector((sg * .18, -.65, .37)); beam(o, a, b, .035, .035, caps=(False, True))
    d = (b - a).normalized(); s_ = Vector((1, 0, 0)) * .08
    flat(o, [b - s_ * .3, b + d * .05 - s_, b + d * .42 - s_ * .8, b + d * .46, b + d * .42 + s_ * .8, b + d * .05 + s_])
P.finish(describe='small rowing boat, planked hull with a pointed bow rising at the front and a flat transom stern, gunwale rail, two seat thwarts, a pair of oars resting inside',
         tags=['boat', 'rowing boat', 'rowboat', 'dinghy', 'water', 'lake', 'river', 'dock', 'fishing', 'vehicle'], solid=[1.2, .6, 2.2], made_for='lake, river and harbour levels')
