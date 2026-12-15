# Grave cross: a stone cross with pointed arm ends, leaning a little, set in a two-step base, a flat ledger slab over
# the grave in front of it, moss on the top steps.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('grave_cross', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stone', 'rock', '#9a9890', island=(60, 50))
pbox(s, (-.38, .3, 0), (.38, .7, .14)); pbox(s, (-.27, .37, .14), (.27, .63, .26))
lean = Vector((0, .06, 0)); tilt = lambda q: Vector(q) + lean * (Vector(q).z - .26)
up = [((0, .5, .2), .075, .06), ((0, .5, 1.1), .075, .06), ((0, .5, 1.25), .0)]
tube(s, [(tilt(p), *r) for p, *r in up], n=4, phase=.5, sq=.01, cap0=FULL)
for sg in (-1, 1): tube(s, [(tilt((sg * .06, .5, .86)), .065, .055), (tilt((sg * .28, .5, .86)), .065, .055), (tilt((sg * .38, .5, .86)), .0)], n=4, sq=.01)
sl = P.part('slab', Sheet(grad=.1, noise=.12).outline(.06, .06, .94, .94, -.2, 1.2).line(.2, .5, .8, .5, -.15, 1), '#8a8880', island=(30, 50))
pbox(sl, (-.34, -.95, 0), (.34, .28, .1))
m = P.part('moss', 'leaf', '#4a6a30', island=(20, 14))
for z, r in ((.142, (-.38, .3, .38, .7)), (.262, (-.27, .37, .27, .63))):
    flat(m, [(r[0] + .02, r[1] + .02, z), (r[2] * .1, r[1] + .02, z), (r[2] * .3, r[3] - .02, z), (r[0] + .02, r[3] - .02, z)])
P.finish(describe='grave cross, stone cross with pointed arm ends leaning a little in a two-step base, flat ledger slab over the grave in front, moss on the steps',
         tags=['grave', 'gravestone', 'cross', 'tomb', 'graveyard', 'cemetery', 'horror', 'dark fantasy', 'halloween'], solid=[.76, 1.25, 1.65],
         made_for='graveyards and haunted churchyards')
