# Tavern: a two-storey inn with a stone ground floor and an overhanging timber-framed upper floor, a steep gable roof
# with a chimney, a wide arched door between two leaded windows, and a hanging sign on an iron bracket.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('tavern_front', 'level_piece', tex=(128, 128), budget=(150, 320))
HX, HY, Z1, Z2, ZR, O = 3.0, 2.5, 2.6, 5.0, 7.0, .3
s = P.part('stone', 'blocks', '#8a8478', island=(90, 50), rows=4, cols=6,
           ops=Sheet().ell(.42, -.3, .58, .62, -.65).rect(.42, 0, .58, .3, -.65).rect(.12, .35, .3, .75, -.5).rect(.7, .35, .88, .75, -.5).ops)
pbox(s, (-HX, -HY, 0), (HX, HY, Z1), skip='t')
w = P.part('upper', 'plaster', '#e8dcc0', island=(100, 80),
           beams=[(0, .05, 1, .05), (0, .95, 1, .95), (.02, 0, .02, 1), (.98, 0, .98, 1), (.33, 0, .33, 1), (.66, 0, .66, 1), (.02, .1, .33, .9), (.66, .9, .98, .1)],
           windows=[(.18, .5, .14, .4), (.5, .5, .14, .4), (.82, .5, .14, .4)])
pbox(w, (-HX - O, -HY - O, Z1), (HX + O, HY + O, Z2), skip='t')
GAB = P.area('upper', (0, .7, 1, 1), 'plaster', beams=[(.5, 0, .5, 1), (.2, 0, .5, .9), (.8, 0, .5, .9)], windows=[(.5, .35, .12, .25)])
for y in (-HY - O, HY + O): tri(w, [(-HX - O, y, Z2), (HX + O, y, Z2), (0, y, ZR)] if y < 0 else [(HX + O, y, Z2), (-HX - O, y, Z2), (0, y, ZR)], GAB)
r = P.part('roof', 'shingles', '#5a4440', island=(100, 70), rows=8, cols=10)
gable(r, -HX - O, HX + O, -HY - O - .3, HY + O + .3, Z2, ZR, over=.35)
ch = P.part('chimney', 'blocks', '#7a6a60', island=(20, 30), rows=4, cols=2)
pbox(ch, (1.6, .6, 5.5), (2.2, 1.2, 7.6))
sg = P.part('sign', Sheet(grad=.2, noise=.08).outline(.06, .06, .94, .94, .3, 2).ell(.3, .3, .7, .75, .25).rect(.38, .2, .62, .35, .25), '#6a3a20', island=(20, 20))
slab(sg, [(HX + .5, -HY - .05, 1.6), (HX + 1.2, -HY - .05, 1.6), (HX + 1.2, -HY - .05, 2.3), (HX + .5, -HY - .05, 2.3)], (0, .06, 0))
br = P.part('bracket', 'metal', '#2a2a2e', island=(14, 10), streak=.2)
beam(br, (HX, -HY - .02, 2.45), (HX + 1.3, -HY - .02, 2.45), .05, .05)
P.finish(describe='tavern inn, two storeys: stone ground floor with an arched door between two windows, overhanging timber-framed upper floor with three windows, steep gable roof with a chimney, hanging sign on an iron bracket',
         tags=['tavern', 'inn', 'pub', 'building', 'town', 'village', 'rpg', 'medieval', 'house'], solid=[6.6, 7.6, 5.6],
         made_for='RPG towns: the inn where quests start')
