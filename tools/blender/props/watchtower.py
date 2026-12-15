# Wooden watchtower: four splayed log legs with cross braces, a plank platform with waist-high plank walls, four corner
# posts carrying a steep pyramid roof of planks, a ladder up one side through a gap in the wall.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('watchtower', 'level_piece', tex=(64, 64), budget=(150, 320))
ZP, B0, B1, ZW, ZE, ZR = 4.5, 1.5, 1.1, 5.5, 6.6, 7.6
l = P.part('log', 'bark', '#6a4a30', island=(30, 64), round_=.3)
leg = lambda sx, sy, z: Vector((sx * (B0 + (B1 - B0) * z / ZP), sy * (B0 + (B1 - B0) * z / ZP), z))
for sx in (-1, 1):
    for sy in (-1, 1): tube(l, [(leg(sx, sy, 0), .12), (leg(sx, sy, ZP), .1), (leg(sx, sy, ZP) + Vector((0, 0, ZE - ZP)), .08)], n=5)
br = P.part('brace', 'bark', '#7a5a3a', island=(20, 50), round_=.2)
for (ax, ay), (bx, by) in (((-1, -1), (1, -1)), ((1, -1), (1, 1)), ((1, 1), (-1, 1)), ((-1, 1), (-1, -1))):
    beam(br, leg(ax, ay, .5), leg(bx, by, ZP - .3), .08, .08); beam(br, leg(bx, by, .5), leg(ax, ay, ZP - .3), .08, .08)
pl = P.part('planks', 'planks', '#9a7a58', island=(50, 50), n=8, nails=True)
S = B1 + .2
pbox(pl, (-S, -S, ZP), (S, S, ZP + .12), skip='')
for i, (a, b) in enumerate((((-S, -S), (S, -S)), ((S, -S), (S, S)), ((S, S), (-S, S)), ((-S, S), (-S, -S)))):
    if i == 0:
        for (x0, x1) in ((-S, -.35), (.35, S)): quad(pl, [(x0, -S, ZP + .12), (x1, -S, ZP + .12), (x1, -S, ZW), (x0, -S, ZW)])
    else: quad(pl, [(a[0], a[1], ZP + .12), (b[0], b[1], ZP + .12), (b[0], b[1], ZW), (a[0], a[1], ZW)])
r = P.part('roof', 'planks', '#5a4a3a', island=(50, 40), n=6, nails=False)
R = S + .35
for a, b in (((-R, -R), (R, -R)), ((R, -R), (R, R)), ((R, R), (-R, R)), ((-R, R), (-R, -R))): tri(r, [(a[0], a[1], ZE), (b[0], b[1], ZE), (0, 0, ZR)])
ld = P.part('ladder', 'bark', '#8a6a48', island=(20, 40), round_=.2)
for x in (-.25, .25): beam(ld, (x, -S - .9, 0), (x, -S - .05, ZP + .9), .06, .06)
for k in range(8):
    t = (k + .5) / 8; y = -S - .9 + .85 * t; z = (ZP + .9) * t
    beam(ld, (-.25, y, z), (.25, y, z), .035, .035, caps=(False, False))
P.finish(describe='wooden watchtower, four splayed log legs with cross braces, plank platform with waist-high plank walls, four corner posts carrying a steep pyramid plank roof, ladder up one side through a gap',
         tags=['watchtower', 'tower', 'lookout', 'outpost', 'survival', 'camp', 'fort', 'wilderness', 'wooden'], solid=[3.4, 7.6, 3.4],
         made_for='survival camps, forts and wilderness outposts: a lookout to climb')
