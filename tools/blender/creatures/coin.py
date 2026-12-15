# Coin standing on edge: a raised rim, a sunk field and a raised five-point star on both faces, a milled edge.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('coin', 'pickup', tex=(64, 32), budget=(90, 170))
R, T, N = .16, .022, 12; FACE, EDGE = (0, 0, .5, 1), (.5, 0, 1, 1); B = (-R, 0, R, 2 * R)
star = [(math.sin(math.pi * k / 5) * (.085 if k % 2 == 0 else .036), R + math.cos(math.pi * k / 5) * (.085 if k % 2 == 0 else .036)) for k in range(10)]
fs = Sheet(B, grad=.3, noise=.08).ell(-R, 0, R, 2 * R, .12).ell(-R * .8, R * .2, R * .8, R * 1.8, -.22).poly(star, .3).line(-R * .5, R * 1.72, R * .1, R * 1.9, .3, 1.5)
for k in range(0, 10, 2): fs.line(0, R, *star[k], -.15, 1)
c = P.part('coin', Sheet(grad=.3, noise=.08), '#f0c030', island=(64, 32)); P.area('coin', FACE, fs)
P.area('coin', EDGE, Sheet(grad=.3, noise=.06).grid(0, 0, 1, 1, 16, 1, -.2, .45, 1))
for sg in (-1, 1):
    O, I, D = (yring(sg * T, (0, R), r, n=N) for r in (R, R * .8, R * .74)); D = [q - Vector((0, sg * .008, 0)) for q in D]
    for A_, B_ in ((O, I), (I, D)):
        for i in range(N): proj(c, [A_[i], A_[(i + 1) % N], B_[(i + 1) % N], B_[i]], FACE, B)
    proj(c, D, FACE, B)
    for k in range(10): proj(c, [(0, sg * (T + .004), R), (star[k][0], sg * (T + .002), star[k][1]), (star[(k + 1) % 10][0], sg * (T + .002), star[(k + 1) % 10][1])], FACE, B)
skin(c, [yring(-T, (0, R), R, n=N), yring(T, (0, R), R, n=N)], EDGE, vs=[0, 1])
P.finish(describe='coin standing on edge, raised rim, sunk field and a raised five-point star on both faces, milled edge',
         tags=['coin', 'gold', 'money', 'currency', 'collectible', 'score', 'treasure'], solid=None, made_for='any game: the basic collectible')
