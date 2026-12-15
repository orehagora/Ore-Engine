# Pressure plate: a square stone frame set in the floor with bevelled edges and four iron corner studs, a raised
# square plate in it (part `plate`, origin at its bottom centre: the game presses it down) carved with a ring and
# a cross, the carving glowing (part `glow_rune`).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('pressure_plate', 'level_piece', tex=(64, 64), budget=(60, 170))
HO, HI, HF, HP = .5, .36, .06, .1
fr = P.part('frame', masonry(Sheet(grad=.2, noise=.14), 0, 0, 1, 1, 4, 4, seed=5), '#8a8680', island=(50, 40))
sq = lambda h, z: hring((0, 0, z), h, h, 4, .5, .01)
skin(fr, [sq(HO, 0), sq(HO, HF - .02), sq(HO - .03, HF), sq(HI + .02, HF), sq(HI, HF - .025)], FULL)
st = P.part('stud', 'metal', '#5a5c62', island=(12, 8), rivets=0)
for sx in (-1, 1):
    for sy in (-1, 1): tube(st, [((sx * .43, sy * .43, HF - .005), .032, .032), ((sx * .43, sy * .43, HF + .03), 0)], n=4, phase=0)
PS = Sheet((-HI, -HI, HI, HI), grad=0, noise=.12).outline(-HI + .02, -HI + .02, HI - .02, HI - .02, -.2, 1.5)
p = P.part('plate', PS, '#a8a296', pivot=(0, 0, HF - .025), island=(44, 40))
TP, SP = (0, 0, 1, .8), (0, .8, 1, 1)
P.paint['plate'][0][0] = list(TP); P.area('plate', SP, Sheet(grad=.3, noise=.1))
pi_ = HI - .015
skin(p, [sq(pi_, HF - .025), sq(pi_, HP - .015), sq(pi_ - .02, HP)], SP)
proj(p, sq(pi_ - .02, HP), TP, (-HI, -HI, HI, HI), (0, 1))
g = P.part('glow_rune', Sheet(grad=.3, noise=.06).rect(0, .4, 1, .6, .2), '#60e0ff', parent='plate', pivot=(0, 0, HF - .025), island=(16, 8), edge=0)
Z = HP + .002; RR, RW = .2, .025
for k in range(12):   # a ring of 12 short strips
    a0, a1 = 2 * math.pi * k / 12, 2 * math.pi * (k + 1) / 12
    quad(g, [Vector(((RR - RW) * math.sin(a0), (RR - RW) * math.cos(a0), Z)), Vector(((RR - RW) * math.sin(a1), (RR - RW) * math.cos(a1), Z)),
             Vector(((RR + RW) * math.sin(a1), (RR + RW) * math.cos(a1), Z)), Vector(((RR + RW) * math.sin(a0), (RR + RW) * math.cos(a0), Z))])
for a, b in (((-.12, 0), (.12, 0)), ((0, -.12), (0, .12))): beam(g, (a[0], a[1], Z), (b[0], b[1], Z), .03, .002, caps=(False, False))
P.finish(describe='pressure plate, square stone frame set in the floor with bevelled edges and four iron corner studs, raised square plate carved with a glowing ring and cross',
         tags=['pressure plate', 'floor switch', 'button', 'trigger', 'trap', 'puzzle', 'dungeon', 'temple', 'interact'], solid=None, made_for='dungeon and puzzle levels: step on it to trigger doors and traps (the plate sinks)')
