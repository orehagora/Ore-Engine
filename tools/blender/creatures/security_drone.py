# Security drone: an egg-shaped hovering hull, longer than wide, with one big glowing lens eye in a dark socket at the
# nose, two ducted-fan pods on short arms at the sides (each fan a separate spinning part), an underslung stub gun
# and a swept sensor fin on the back. Faces -Y; parts pivot at their joints (fans at the duct centre).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('security_drone', 'enemy', tex=(128, 128), budget=(300, 700))
HULL, DARK = '#c6ccd4', '#363a44'
Z = .42   # hull centre height (the bottom of the duct pods sits on 0)
b = P.part('body', Sheet(grad=.3, noise=.05, round_=.3).line(0, .3, 1, .3, -.28, 1).line(0, .62, 1, .62, -.28, 1)
           .line(.5, .3, .5, .62, -.22, 1).rect(0, 0, 1, .12, -.12), HULL, pivot=(0, 0, Z), island=(60, 44))
tube(b, [((0, -.30, Z), .13, .10), ((0, -.25, Z + .005), .21, .15), ((0, -.12, Z + .01), .26, .18), ((0, .06, Z + .01), .25, .17),
         ((0, .22, Z), .18, .12), ((0, .33, Z - .01), .08, .06), ((0, .36, Z - .01), 0)], n=10, up=(0, 0, 1))
# dark socket round the eye: an open collar sunk into the nose
t = P.part('trim', Sheet(grad=.2, noise=.05).grid(0, .2, 1, .8, 8, 1, -.25, .6, .8), DARK, parent='body', pivot=(0, 0, Z), island=(30, 10))
tube(t, [((0, -.24, Z), .145, .115), ((0, -.31, Z), .135, .105), ((0, -.315, Z), .1, .08)], n=10, up=(0, 0, 1))
e = P.part('glow_eye', Sheet(grad=.2, noise=.04).ell(.2, .2, .8, .8, .25).ell(.38, .38, .62, .62, .4), '#ff3828', parent='body', pivot=(0, 0, Z), island=(14, 14), edge=0)
disc(e, (0, -.305, Z), .1, (0, -1, 0), n=10, ry=.08)
# ducted fan pods on short arms
X = .40; ZP = Z - .02
pd = P.part('pod_L', Sheet(grad=.3, noise=.05, round_=.2).line(0, .5, 1, .5, -.25, 1).rect(0, 0, 1, .2, -.15), DARK, parent='body', pivot=(.2, 0, ZP), island=(44, 20))
lathe(pd, [(ZP - .07, .115, .115), (ZP - .04, .155, .155), (ZP + .06, .16, .16), (ZP + .07, .125, .125), (ZP - .05, .115, .115), (ZP - .07, .115, .115)], n=10, c=(X, 0))
beam(pd, (.2, 0, ZP), (X - .15, 0, ZP), .07, .05)
P.mirror('pod_L', 'pod_R')
r = P.part('rotor_L', Sheet(grad=.2, noise=.05).line(0, .5, 1, .5, -.2, 1), '#8a9099', parent='pod_L', pivot=(X, 0, ZP), island=(16, 8))
for k in range(3):
    a = 2 * math.pi * k / 3 + .3; tip = (X + math.cos(a) * .11, math.sin(a) * .11, ZP + .015)
    blade(r, (X, 0, ZP), tip, .06, facing=(0, 0, 1))
    blade(r, tip, (X, 0, ZP), .06, facing=(0, 0, 1))   # the back face, so it shows from below as well
disc(r, (X, 0, ZP + .02), .03, (0, 0, 1), n=6)
P.mirror('rotor_L', 'rotor_R', 'pod_R')
g = P.part('gun', Sheet(grad=.3, noise=.05, round_=.3).rect(0, .85, 1, 1, -.3), DARK, parent='body', pivot=(0, -.05, Z - .17), island=(14, 28))
tube(g, [((0, .02, Z - .16), .05, .04), ((0, -.08, Z - .2), .05, .045), ((0, -.24, Z - .2), .03, .03), ((0, -.33, Z - .2), .03, .03), ((0, -.335, Z - .2), .018, .018)], n=6, up=(0, 0, 1))
f = P.part('fin', Sheet(grad=.4, noise=.05).line(0, .3, 1, .3, -.25, 1), HULL, parent='body', pivot=(0, .12, Z + .17), island=(10, 22))
tube(f, [((0, .06, Z + .15), .016, .09), ((0, .16, Z + .29), .01, .05), ((0, .21, Z + .34), 0)], n=4)
P.finish(describe='security drone, hovering egg-shaped robot hull with one big round lens eye at the nose, two ducted fan pods on short side arms with spinning rotors, underslung stub gun barrel, swept sensor fin on the back',
         tags=['drone', 'security drone', 'robot', 'machine', 'flying', 'hovering', 'surveillance', 'sci-fi', 'cyberpunk', 'space', 'monster', 'enemy'],
         solid=[1.1, .7, .5], made_for='sci-fi, cyberpunk and space-station levels: a flying security patrol', rig='rigid_parts')
