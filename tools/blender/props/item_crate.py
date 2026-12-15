# Item crate (mystery pickup): an open cage cube of twelve bars standing on one corner-free face, with corner studs,
# and a glowing eight-sided gem floating in the middle. The game floats and spins it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('item_crate', tex=(64, 32), budget=(90, 170))
f = P.part('frame', Sheet(grad=.3, noise=.1).line(0, .5, 1, .5, .2, 1).grid(0, 0, 1, 1, 6, 1, -.16, .15, 1), '#e8a020', island=(40, 12))
h = .42; C = [(x, y, z) for x in (-h, h) for y in (-h, h) for z in (.0, 2 * h)]
for i, a in enumerate(C):
    for b in C[i + 1:]:
        if sum(abs(p - q) > 1e-6 for p, q in zip(a, b)) == 1: beam(f, a, b, .09, .09, caps=(False, False))
g = P.part('glow_core', Sheet(grad=.6, noise=.1).poly([(.3, .2), (.5, .9), (.7, .2)], .25), '#60f0ff', island=(24, 16))
lathe(g, [(h - .3, 0), (h, .24), (h + .3, 0)], n=4, phase=0)
s = P.part('stud', Sheet(grad=.4), '#f4f4f4', island=(10, 10))
for c in C: lathe(s, [(c[2] - .08, 0), (c[2], .08), (c[2] + .08, 0)], n=4, c=(c[0], c[1]))
P.finish(describe='item crate pickup, open cage cube of twelve bars with pointed corner studs and an eight-sided gem floating in the middle',
         tags=['item box', 'item crate', 'mystery box', 'pickup', 'power-up', 'racing', 'kart', 'kart racer', 'weapon box'], solid=None,
         made_for='kart racer: item pickups on the track (float it 0.5 m up and spin it)')
