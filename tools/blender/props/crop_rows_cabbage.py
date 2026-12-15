# Cabbage crop rows, a tiling 2 m piece: two raised soil ridges running the full length (open ends) with round
# cabbage heads sitting on them, each in a cup of broad outer leaves. Tiles along X.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('crop_rows_cabbage', 'level_piece', tex=(64, 64), budget=(90, 200))
L = 1.0; rnd = random.Random(9)
s = P.part('soil', 'dirt', '#6a4a30', island=(40, 30))
for y in (-.45, .45): skin(s, [[Vector((-L, y + dy, z)) for dy, z in ((-.35, 0), (-.12, .12), (.12, .12), (.35, 0))], [Vector((L, y + dy, z)) for dy, z in ((-.35, 0), (-.12, .12), (.12, .12), (.35, 0))]], closed=False)
h = P.part('head', 'leaf', '#8ac060', island=(40, 30))
lf = P.part('outer_leaf', 'petal', '#5a9a40', island=(30, 30), edge=0)
for y in (-.45, .45):
    for k in range(3):
        x = -L + .33 + k * .67 + rnd.uniform(-.04, .04); yy = y + rnd.uniform(-.03, .03); r = rnd.uniform(.15, .19)
        ball(h, (x, yy, .12 + r * .7), r, rz=r * .85, n=5, rows=3, a0=-60, phase=rnd.random())
        for j in range(4):
            a = 2 * math.pi * (j + rnd.uniform(-.15, .15)) / 4; d = Vector((math.cos(a), math.sin(a), 0)); sd = Vector((-d.y, d.x, 0)) * r * .9
            c = Vector((x, yy, .13)); tip = c + d * r * 1.9 + Vector((0, 0, r * .9))
            lf.face([c + d * r * .3, c + d * r * 1.2 + sd, tip, c + d * r * 1.2 - sd], [(.5, 0), (1, .5), (.5, 1), (0, .5)])
for p in P.K.parts.values():   # leaves overhanging the tile ends are pulled back inside it
    p.verts = [Vector((max(-L, min(L, v.x)), v.y, v.z)) for v in p.verts]; p._key = {}
P.finish(describe='cabbage crop rows, tiling piece of two raised soil ridges with round cabbage heads, each in a cup of broad outer leaves',
         tags=['crops', 'cabbage', 'lettuce', 'vegetables', 'field', 'farm', 'garden', 'harvest', 'cosy', 'rows', 'tiling'], solid=None, tile=2.0,
         made_for='farm fields and vegetable gardens: repeat along X to make long rows')
