# Alien plant: a swollen bottle-shaped stalk out of a ring of fat root lobes, three long ribbon leaves arching over and
# drooping, a glowing seed bulb held up on a curled neck, two small glowing pods at the foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('alien_plant', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stalk', Sheet(grad=.35, noise=.12, round_=.3).grid(0, 0, 1, 1, 6, 1, -.15, .25, 1), '#6a3a8a', island=(40, 50))
lathe(s, [(0, .14), (.25, .3), (.6, .26), (.9, .12), (1.1, .07)], n=6)
tube(s, [((0, 0, 1.08), .07), ((.05, 0, 1.35), .055), ((.2, 0, 1.5), .045), ((.32, 0, 1.42), .04)], n=4)
for k in range(3):
    a = 2 * math.pi * k / 3 + .3; d = Vector((math.cos(a), math.sin(a), 0))
    tube(s, [(d * .12 + Vector((0, 0, .1)), .07), (d * .35 + Vector((0, 0, .04)), .06), (d * .5, 0)], n=4)
lf = P.part('leaf', 'blade', '#3a8a6a', island=(50, 40), edge=0)
for k in range(3):
    a = 2 * math.pi * k / 3 + 1.0; d = Vector((math.cos(a), math.sin(a), 0)); sd = Vector((-d.y, d.x, 0)) * .11
    path = [Vector((0, 0, .8)) + d * .1, Vector((0, 0, 1.3)) + d * .45, Vector((0, 0, 1.25)) + d * .85, Vector((0, 0, .8)) + d * 1.05, Vector((0, 0, .45)) + d * 1.1]
    wd = [1, 1.3, 1.1, .7, 0]
    for i in range(4):
        A, B = path[i], path[i + 1]; f = [A - sd * wd[i], A + sd * wd[i], B + sd * wd[i + 1], B - sd * wd[i + 1]]
        uv = [(0, i / 4), (1, i / 4), (1, (i + 1) / 4), (0, (i + 1) / 4)]
        if wd[i + 1] == 0: f, uv = f[:3], uv[:3]
        lf.face(f, uv)
g = P.part('glow_bulb', 'petal', '#a0ff60', island=(30, 30), edge=0)
ball(g, (.36, 0, 1.3), .12, rz=.15, n=6, rows=3)
for (x, y) in ((.35, -.2), (-.25, .3)): ball(g, (x, y, .06), .06, n=4, rows=2)
P.finish(describe='alien plant, swollen bottle-shaped stalk on fat root lobes, three long ribbon leaves arching over and drooping, glowing seed bulb hanging from a curled neck, small glowing pods at the foot',
         tags=['alien', 'plant', 'sci-fi', 'flora', 'glowing', 'jungle', 'planet', 'exotic', 'bioluminescent'], solid=[.6, 1.5, .6],
         made_for='alien planet and sci-fi jungle levels')
