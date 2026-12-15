# Lily pad: a big round floating leaf with a wedge notch cut to its centre, a slightly upturned rim, veins radiating
# from the middle, and a water lily flower with two rings of pointed petals and a yellow heart sitting on it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('lily_pad', 'level_piece', tex=(64, 64), budget=(60, 170))
R, N = .62, 16
S = Sheet((-R, -R, R, R), grad=0, noise=.1)
for k in range(N - 1): a = 2 * math.pi * (k + .5) / N + .2; S.line(0, 0, R * .95 * math.sin(a), R * .95 * math.cos(a), -.18, 1)
S.ell(-R, -R, R, R, 0).ell(-R * .2, -R * .2, R * .2, R * .2, .1)
l = P.part('leaf', S, '#3a8a36', island=(60, 50))
TOP, EDGE = (0, 0, 1, .82), (0, .82, 1, 1)
P.paint['leaf'][0][0] = list(TOP); P.area('leaf', EDGE, Sheet(grad=-.3, noise=.1))
A0, A1 = .35, 2 * math.pi - .05      # the notch: the wedge between A1 and A0 + 2 pi is missing
ang = [A0 + (A1 - A0) * k / (N - 1) for k in range(N)]
C = Vector((0, 0, .05))
rim = [Vector((R * math.sin(a), R * math.cos(a), .07)) for a in ang]
mid = [Vector((R * .8 * math.sin(a), R * .8 * math.cos(a), .05)) for a in ang]
low = [Vector((R * .97 * math.sin(a), R * .97 * math.cos(a), 0)) for a in ang]
for i in range(N - 1):
    proj(l, [C, mid[i], mid[i + 1]], TOP, (-R, -R, R, R), (0, 1))
    proj(l, [mid[i], rim[i], rim[i + 1], mid[i + 1]], TOP, (-R, -R, R, R), (0, 1))
skin(l, [low, rim], EDGE, closed=False)
for r in ((C, mid[0], rim[0], low[0]), (C, mid[-1], rim[-1], low[-1])): flat(l, [r[0] + Vector((0, 0, -.05)), r[3], r[2], r[1], r[0]], EDGE)   # the cut faces of the notch
fl = P.part('petal', Sheet(grad=.3, noise=.05).line(.5, 0, .5, .8, -.15, 1), '#f4e0ec', island=(20, 20))
FC = Vector((-.2, .12, .06))
for k in range(7):
    a = 2 * math.pi * k / 7; d = Vector((math.sin(a), math.cos(a), 0))
    blade(fl, FC + d * .02, FC + d * .19 + Vector((0, 0, .08)), .1, FULL, facing=(0, 0, 1))
for k in range(5):
    a = 2 * math.pi * (k + .5) / 5; d = Vector((math.sin(a), math.cos(a), 0))
    blade(fl, FC + d * .01 + Vector((0, 0, .02)), FC + d * .11 + Vector((0, 0, .16)), .08, FULL, facing=(0, 0, 1))
ce = P.part('centre', Sheet(grad=.3, noise=.1).ell(.3, .5, .6, .8, .2), '#f0c030', island=(8, 8))
ball(ce, FC + Vector((0, 0, .04)), .035, n=6, rows=2, a0=-30)
P.finish(describe='lily pad, big round floating leaf with a wedge notch, upturned rim, veins radiating from the middle, water lily flower with two rings of pointed petals and a round heart',
         tags=['lily pad', 'lilypad', 'water lily', 'leaf', 'pond', 'swamp', 'stepping stone', 'platform', 'platformer'], solid=[1.24, .1, 1.24], made_for='pond and swamp levels: a stepping stone on water')
