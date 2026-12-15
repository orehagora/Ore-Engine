# Lighthouse: a tall tapering round tower with spiral-free broad bands, a small door and windows, a railed gallery
# deck, a glazed lantern room with a glowing lamp, and a domed cap with a finial.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('lighthouse', 'level_piece', tex=(128, 64), budget=(150, 320))
t = P.part('tower', Sheet(grad=.2, noise=.05).rect(0, .25, 1, .5, -.5).rect(0, .75, 1, 1, -.5).rect(.47, 0, .53, .08, -.6).rect(.48, .38, .52, .44, -.6).rect(.23, .62, .27, .68, -.6), '#e8e8e8', island=(90, 60))
lathe(t, [(0, 1.8), (9.0, 1.1)], n=10)
b = P.part('base', 'blocks', '#8a8680', island=(50, 12), rows=2, cols=10)
lathe(b, [(0, 2.1), (.6, 2.0), (.65, 1.78)], n=10)
d = P.part('deck', 'metal', '#3a3c40', island=(40, 30), streak=.2)
lathe(d, [(8.9, 1.1), (9.0, 1.6), (9.1, 1.6), (9.1, .9)], n=10)
for k in range(10):
    a = 2 * math.pi * k / 10; tube(d, [((math.cos(a) * 1.55, math.sin(a) * 1.55, 9.1), .02), ((math.cos(a) * 1.55, math.sin(a) * 1.55, 9.9), .02)], n=3)
lathe(d, [(9.85, 1.56), (9.92, 1.56)], n=10)
g = P.part('glow_lamp', Sheet(grad=.2, noise=.05).grid(0, 0, 1, 1, 8, 1, .2, .8, .9), '#fff0a0', island=(40, 20), edge=0)
lathe(g, [(9.1, .85), (10.4, .85)], n=8)
c = P.part('cap', 'sheet', '#c02a22', island=(30, 20), grad=.2)
lathe(c, [(10.4, 1.05), (10.6, .95), (11.1, .35), (11.3, .05), (11.6, 0)], n=8)
P.finish(describe='lighthouse, tall tapering round tower with broad bands, small door and windows, railed gallery deck, glazed lantern room with a glowing lamp, domed cap with a finial',
         tags=['lighthouse', 'tower', 'beach', 'coast', 'sea', 'harbour', 'landmark', 'light'], solid=[4.2, 11.6, 4.2], made_for='beach and coast levels: a landmark')
