# Corn crop rows, a tiling 2 m piece: two raised soil ridges running the full length (open ends) with tall maize
# stalks along them, each with two long arching leaves, a cob and a tassel at the top. Tiles along X.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('crop_rows_corn', 'level_piece', tex=(64, 64), budget=(90, 200))
L = 1.0; rnd = random.Random(8)
s = P.part('soil', 'dirt', '#6a4a30', island=(40, 30))
for y in (-.45, .45): skin(s, [[Vector((-L, y + dy, z)) for dy, z in ((-.35, 0), (-.12, .14), (.12, .14), (.35, 0))], [Vector((L, y + dy, z)) for dy, z in ((-.35, 0), (-.12, .14), (.12, .14), (.35, 0))]], closed=False)
st = P.part('stalk', 'blade', '#7a9a3a', island=(30, 40), edge=0)
lf = P.part('leaf', 'blade', '#5a8a30', island=(40, 40), edge=0)
cb = P.part('cob', 'thatch', '#d8c060', island=(14, 14), rows=3)
for y in (-.45, .45):
    for k in range(4):
        x = -L + .25 + k * .5 + rnd.uniform(-.05, .05); h = rnd.uniform(1.6, 1.9); yy = y + rnd.uniform(-.04, .04)
        tube(st, [((x, yy, .1), .03), ((x + .02, yy, h), .015)], n=3)
        for j, a in enumerate((rnd.uniform(0, 3), rnd.uniform(3, 6))):
            d = Vector((math.cos(a), math.sin(a), 0)); z = h * (.45 + .25 * j)
            blade(lf, (x, yy, z), Vector((x, yy, z)) + d * .55 + Vector((0, 0, .1 - .2 * j)), .1, facing=(0, 0, 1))
        blade(st, (x + .02, yy, h), (x + .05, yy + .02, h + .25), .06, facing=(0, -1, 0))
        if k % 2 == 0: tube(cb, [((x + .03, yy, h * .55), .035), ((x + .12, yy, h * .55 + .18), .03), ((x + .14, yy, h * .55 + .24), 0)], n=3)
for p in P.K.parts.values():   # leaves overhanging the tile ends are pulled back inside it
    p.verts = [Vector((max(-L, min(L, v.x)), v.y, v.z)) for v in p.verts]; p._key = {}
P.finish(describe='corn crop rows, tiling piece of two raised soil ridges with tall maize stalks, each with long arching leaves, cobs and a tassel at the top',
         tags=['crops', 'corn', 'maize', 'field', 'farm', 'harvest', 'cosy', 'rows', 'tiling'], solid=None, tile=2.0,
         made_for='farm fields: repeat along X to make long rows')
