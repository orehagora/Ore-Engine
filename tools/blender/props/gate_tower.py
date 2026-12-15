# Wooden gate tower: two square log towers with plank fighting platforms and pointed roofs, joined by a covered walkway
# over a big double plank gate, palisade stakes on both sides.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('gate_tower', 'level_piece', tex=(128, 64), budget=(150, 320))
GX, TW, ZT, ZW = 1.8, 1.0, 4.5, 5.5    # gate half width, tower half width, tower top, wall top of the walkway
l = P.part('log', 'bark', '#6a4a30', island=(50, 60), round_=.3)
for sx in (-1, 1):
    cx = sx * (GX + TW)
    for dx in (-TW, TW):
        for dy in (-TW, TW): tube(l, [((cx + dx * .9, dy * .9, 0), .12), ((cx + dx * .9, dy * .9, ZW + .9), .1)], n=5)
pl = P.part('planks', 'planks', '#9a7a58', island=(60, 50), n=10, nails=True)
for sx in (-1, 1):
    cx = sx * (GX + TW)
    pbox(pl, (cx - TW, -TW, ZT), (cx + TW, TW, ZW), skip='')
    pbox(pl, (cx - TW, -TW, 1.0), (cx + TW, TW, 2.0), skip='t')
pbox(pl, (-GX, -.6, ZT), (GX, .6, ZW - .2))
r = P.part('roof', 'shingles', '#5a4a48', island=(60, 40), rows=4, cols=6)
for sx in (-1, 1):
    cx = sx * (GX + TW); R = TW + .3
    for a, b in (((-R, -R), (R, -R)), ((R, -R), (R, R)), ((R, R), (-R, R)), ((-R, R), (-R, -R))): tri(r, [(cx + a[0], a[1], ZW + .9), (cx + b[0], b[1], ZW + .9), (cx, 0, ZW + 2.2)])
gable(r, -GX, GX, -.8, .8, ZW - .2, ZW + .6, rect=FULL) if False else None
for sg in (-1, 1):
    pts = [(-GX, sg * .8, ZW - .2), (GX, sg * .8, ZW - .2), (GX, 0, ZW + .5), (-GX, 0, ZW + .5)]
    quad(r, pts if sg < 0 else [pts[1], pts[0], pts[3], pts[2]])
g = P.part('gate', 'door', '#7a5638', island=(50, 40), n=6)
for sx in (-1, 1):
    pts = [(0, -.05, 0), (sx * GX, -.05, 0), (sx * GX, -.05, ZT - .1), (0, -.05, ZT - .1)]
    quad(g, pts if sx > 0 else [pts[1], pts[0], pts[3], pts[2]])
st = P.part('stakes', 'bark', '#7a5a3a', island=(30, 30), round_=.3)
for sx in (-1, 1):
    for k in range(3):
        x = sx * (GX + 2 * TW + .2 + k * .3); tube(st, [((x, 0, 0), .13), ((x, 0, 2.6), .12), ((x, 0, 3.0), 0)], n=4)
P.finish(describe='wooden gate tower, two square log towers with plank platforms and pointed roofs joined by a covered walkway over a big double plank gate, palisade stakes on both sides',
         tags=['gate', 'gatehouse', 'tower', 'fort', 'palisade', 'town', 'village', 'rpg', 'entrance', 'wooden'], solid=None,
         made_for='RPG village and fort entrances')
