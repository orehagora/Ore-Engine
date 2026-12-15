# Key standing on its tip: a big ring bow with a real hole, a neck collar, a long six-sided shank, and a bit of two
# square teeth of different length near the tip.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('key', 'pickup', tex=(64, 32), budget=(90, 170))
k = P.part('key', Sheet(grad=.3, noise=.1, streak=.25), '#e8b830', island=(64, 32)); BOW, SH = (0, 0, .5, 1), (.5, 0, 1, 1)
P.area('key', BOW, Sheet(grad=.4, noise=.08).ell(.12, .12, .88, .88, .12).ell(.3, .3, .7, .7, -.3).line(.2, .75, .45, .9, .3, 1.5))
P.area('key', SH, Sheet(grad=.2, round_=.5, noise=.08).line(0, .78, 1, .78, -.25, 1).line(0, .1, 1, .1, -.2, 1))
N, T, ZC, RO, RI = 8, .022, .41, .105, .055; B = (-RO, ZC - RO, RO, ZC + RO)
for sg in (-1, 1):
    O, I = yring(sg * T, (0, ZC), RO, n=N), yring(sg * T * .7, (0, ZC), RI, n=N)
    for i in range(N): proj(k, [O[i], O[(i + 1) % N], I[(i + 1) % N], I[i]], BOW, B)
skin(k, [yring(-T, (0, ZC), RO, n=N), yring(T, (0, ZC), RO, n=N)], sub(BOW, 0, 0, 1, .12), vs=[0, 1])
skin(k, [yring(-T * .7, (0, ZC), RI, n=N), yring(T * .7, (0, ZC), RI, n=N)], sub(BOW, .3, .4, .7, .6), vs=[0, 1])
lathe(k, [(0, 0), (.015, .02), (.27, .02), (.275, .034), (.3, .034), (.31, .024)], n=6, rect=SH)
for z0, z1, L in ((.03, .075, .1), (.095, .135, .07)): pbox(k, (.012, -.012, z0), (L, .012, z1), sub(SH, .1, .2, .9, .6))
P.finish(describe='key standing on its tip, big ring bow with a hole, neck collar, long six-sided shank, bit of two square teeth of different length near the tip',
         tags=['key', 'door key', 'unlock', 'gold key', 'collectible', 'quest item', 'dungeon'], solid=None, made_for='any game: opens a door, a gate or a chest', offcentre=True)
