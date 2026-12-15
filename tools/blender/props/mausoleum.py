# Mausoleum: a small stone tomb house on a stepped plinth, a pedimented front with two square pilasters flanking a
# heavy iron-studded door, a round window in the pediment, a stone slab roof with a cross-less pointed finial, an urn on
# each front corner.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('mausoleum', 'level_piece', tex=(128, 128), budget=(150, 320))
HX, HY, Z, ZR = 1.6, 2.0, 2.8, 3.7
s = P.part('stone', 'blocks', '#9a968e', island=(110, 80), rows=6, cols=4)
pbox(s, (-HX - .4, -HY - .6, 0), (HX + .4, HY + .3, .2)); pbox(s, (-HX - .2, -HY - .35, .2), (HX + .2, HY + .15, .4))
GAB = P.area('stone', (0, .75, .5, 1), 'mark', base='rock', glyph='ring')
pbox(s, (-HX, -HY, .4), (HX, HY, Z), skip='t')
for y in (-HY, HY): tri(s, [(-HX, y, Z), (HX, y, Z), (0, y, ZR)] if y < 0 else [(HX, y, Z), (-HX, y, Z), (0, y, ZR)], GAB if y < 0 else FULL)
r = P.part('roof', 'rock', '#7a7670', island=(60, 40))
gable(r, -HX, HX, -HY - .25, HY + .2, Z + .02, ZR + .05, over=.25)
for y in (-HY - .25, HY + .2): beam(r, (-HX - .3, y + .1, Z - .05), (HX + .3, y + .1, Z - .05), .3, .14, caps=(True, True))
pl = P.part('pilaster', 'rock', '#b0aca4', island=(30, 50))
for x in (-1.15, 1.15): pbox(pl, (x - .2, -HY - .15, .4), (x + .2, -HY, Z - .05))
d = P.part('door', 'door', '#3a2e28', island=(40, 50), n=3)
quad(d, [(-.6, -HY - .03, .4), (.6, -HY - .03, .4), (.6, -HY - .03, 2.3), (-.6, -HY - .03, 2.3)])
fn = P.part('finial', 'rock', '#b0aca4', island=(24, 24))
lathe(fn, [(ZR, .18), (ZR + .15, .12), (ZR + .55, 0)], n=4, phase=.5)
for x in (-HX - .2, HX + .2):
    lathe(fn, [(.4, .12), (.5, .2), (.72, .2), (.8, .1), (.86, .14)], n=6, c=(x, -HY - .25), cap1=FULL)
P.finish(describe='mausoleum, small stone tomb house on a stepped plinth, pedimented front with a round window, two pilasters flanking a heavy studded door, stone slab gable roof with a pointed finial, an urn on each front corner',
         tags=['mausoleum', 'tomb', 'crypt', 'graveyard', 'cemetery', 'horror', 'dark fantasy', 'vampire', 'building', 'halloween'], solid=[4.0, 4.3, 4.9],
         made_for='graveyards: the crypt entrance or a boss lair')
