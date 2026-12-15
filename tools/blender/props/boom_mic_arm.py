# Boom mic arm on a desk: a heavy round desk base, a swivel post, a lower arm of twin bars
# rising forward to an elbow knuckle, an upper arm reaching further forward with springs along both arms, and a
# studio microphone hanging from a ring shock mount at the end, grille dome on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('boom_mic_arm', 'prop', tex=(64, 64), budget=(150, 250))
m = P.part('arm', Sheet(grad=.3, noise=.06, round_=.3, streak=.2), '#1e1e22', island=(30, 40))
Y0 = .22
lathe(m, [(0, .1), (.03, .09), (.04, .03), (.11, .03), (.13, .036)], n=6, cap1=FULL)   # weighted desk base and swivel post
A = Vector((0, 0, .13)); E = Vector((0, -.1, .44)); T = Vector((0, -.44, .48))
for sx in (-.018, .018):
    beam(m, A + Vector((sx, 0, 0)), E + Vector((sx, 0, 0)), .012, .02, caps=(False, False))
    beam(m, E + Vector((sx, 0, 0)), T + Vector((sx, 0, 0)), .012, .018, caps=(False, False))
tube(m, [(E + Vector((-.035, 0, 0)), .03, .03), (E + Vector((.035, 0, 0)), .03, .03)], n=5, up=(0, 1, 0), cap0=FULL, cap1=FULL)   # elbow knuckle
sp = P.part('spring', Sheet(grad=0, noise=.04).grid(0, 0, 1, 1, 1, 12, -.35, 1, .5), '#c8ccd2', island=(6, 30))
for a, b in ((A, E), (E, T)):
    d = (b - a); tube(sp, [(a + d * .2 + Vector((0, 0, .03)), .012), (a + d * .8 + Vector((0, 0, .03)), .012)], n=4)
mk = P.part('mic', Sheet(grad=.3, noise=.06, round_=.35).rect(0, .3, 1, .36, .2), '#2c2c32', parent='arm', pivot=T, island=(20, 24))
MC = T + Vector((0, -.02, -.06))
tube(mk, [(T, .012, .012), (T + Vector((0, 0, -.04)), .012, .012)], n=4)
lathe(mk, [(MC.z - .16, .028), (MC.z - .02, .036), (MC.z + .02, .037)], n=8, c=(MC.x, MC.y), cap0=FULL)
for k in range(8):   # shock mount ring round the body
    a0, a1 = 2 * math.pi * k / 8, 2 * math.pi * (k + 1) / 8; R = .058
    p0 = MC + Vector((R * math.sin(a0), R * math.cos(a0), -.04)); p1 = MC + Vector((R * math.sin(a1), R * math.cos(a1), -.04))
    quad(mk, [p0, p1, p1 + Vector((0, 0, .012)), p0 + Vector((0, 0, .012))], (0, .8, 1, .9))
gr = P.part('mesh', Sheet(grad=.2, noise=.04).grid(0, 0, 1, 1, 8, 4, .18, .5, .5), '#a8acb2', parent='arm', pivot=T, island=(16, 12))
ball(gr, MC + Vector((0, 0, .02)), .038, n=8, rows=3, a0=0)
P.finish(describe='boom microphone arm on a heavy round desk base, swivel post, lower arm of twin bars rising to an elbow knuckle, upper arm reaching forward with springs, studio microphone hanging in a ring shock mount, grille dome',
         tags=['microphone', 'mic', 'boom arm', 'mic arm', 'studio', 'podcast', 'streamer', 'desk', 'surface'], solid=None, made_for='streamer room template', offcentre=True)
