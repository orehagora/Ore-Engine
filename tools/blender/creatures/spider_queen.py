# BOSS spider queen (about 3 m across): a huge bloated armoured abdomen held high behind her, studded with glowing
# egg sacs and a ridge of spikes down its back, a plated head-and-chest crowned with a ring of tall spikes, a cluster
# of glowing eyes, two big curved fangs, eight long jointed legs with spiked knees, the front pair lifted high in
# threat. Not the giant spider (small round furry body, plain legs). Faces -Y; every part pivots at its joint.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('spider_queen', 'enemy', tex=(256, 256), budget=(600, 1500))
CHITIN, LEG, CROWN, FANG = '#4a2a4e', '#2e1c30', '#c8b890', '#d8ccb0'
plates = Sheet(grad=.3, noise=.08, round_=.3).line(0, .25, 1, .25, -.45, 2.5).line(0, .45, 1, .45, -.45, 2.5).line(0, .65, 1, .65, -.45, 2.5).line(0, .82, 1, .82, -.45, 2.5).rect(.46, .1, .54, .95, .2)
th = P.part('body', Sheet(grad=.3, noise=.08, round_=.3).line(.5, 0, .5, 1, -.25, 1).line(.25, 0, .3, 1, -.2, 1).line(.75, 0, .7, 1, -.2, 1), CHITIN, pivot=(0, -.4, .75), island=(56, 50))
ball(th, (0, -.48, .75), .38, .46, .28, n=10, rows=5)
ab = P.part('abdomen', plates, CHITIN, parent='body', pivot=(0, .0, .85), island=(80, 70))
ball(ab, (0, .62, 1.05), .72, .8, .66, n=12, rows=6)
tube(ab, [((0, -.08, .82), .16), ((0, .05, .88), .2)], n=8)   # waist
sp = P.part('spikes', Sheet(grad=.4, noise=.06, round_=.3), CROWN, parent='abdomen', pivot=(0, .6, 1.7), island=(24, 24))
for k in range(6):   # spike ridge down the back of the abdomen
    a = math.radians(115 - k * 22); c = Vector((0, .62 + math.cos(a) * .8, 1.05 + math.sin(a) * .66))
    d_ = (c - Vector((0, .62, 1.05))).normalized(); tube(sp, [(c - d_ * .04, .05, .04), (c + d_ * (.2 - .015 * k), 0)], n=4)
eg = P.part('glow_eggs', Sheet(grad=.3, noise=.06).ell(.2, .5, .5, .85, .25), '#b0ff60', parent='abdomen', pivot=(0, .6, 1.0), island=(16, 16))
for (sg, y, z) in ((1, .3, 1.2), (1, .7, .75), (1, 1.05, 1.15), (-1, .45, .85), (-1, .85, 1.35), (-1, .95, .7)):
    v = Vector((sg * .55, y, z)); c = Vector((0, .62, 1.05)); d_ = Vector(((v.x) / .72, (v.y - c.y) / .8, (v.z - c.z) / .66)).normalized()
    p_ = c + Vector((d_.x * .72, d_.y * .8, d_.z * .66)); ball(eg, p_, .19, .19, .16, n=7, rows=3)
cr = P.part('crown', Sheet(grad=.4, noise=.06, round_=.3).rect(0, .7, 1, 1, .15), CROWN, parent='body', pivot=(0, -.5, 1.0), island=(24, 24))
for k in range(7):
    a = math.radians(-150 + 20 * k); c = Vector((math.cos(a) * .2, -.5 + math.sin(a) * .26 + .05, .98)); hgt = .45 if k == 3 else (.36 if k in (2, 4) else .27)
    tube(cr, [(c, .055, .05), (c + Vector((math.cos(a) * .05, math.sin(a) * .05, hgt)), 0)], n=4)
eyes(P, 'body', [(sg * x, -.89 + abs(x) * .2, z) for sg in (-1, 1) for x, z in ((.06, .85), (.13, .82), (.08, .92))], .035, normal=(.3, -1, .3), tint='#ff3030', n=6)
for nm, sg in (('fang_L', 1), ('fang_R', -1)):
    f = P.part(nm, Sheet(grad=.3, noise=.06, round_=.3).rect(0, .55, 1, 1, .25), FANG, parent='body', pivot=(sg * .12, -.86, .66), island=(12, 26), share=('fang_L' if sg < 0 else None))
    P.tints[nm] = FANG
    tube(f, [((sg * .12, -.84, .68), .07, .06), ((sg * .14, -.98, .55), .055, .05), ((sg * .12, -1.04, .4), .035), ((sg * .07, -1.0, .3), 0)], n=6)
LEGS = [('leg_1_L', (.25, -.75, .75), (.75, -1.25, 1.55), (.8, -1.6, 1.15)),   # front pair raised in threat
        ('leg_2_L', (.33, -.58, .72), (1.0, -.95, 1.45), (1.45, -1.1, 0)),
        ('leg_3_L', (.36, -.42, .72), (1.1, -.35, 1.45), (1.55, -.25, 0)),
        ('leg_4_L', (.32, -.26, .72), (1.0, .2, 1.4), (1.35, .55, 0))]
for nm, a, k_, f_ in LEGS:
    A, KN, F = Vector(a), Vector(k_), Vector(f_)
    lg = P.part(nm, Sheet(grad=.3, noise=.08, round_=.35).line(0, .45, 1, .45, -.35, 1.5).rect(0, .9, 1, 1, .15), LEG, parent='body', pivot=A, island=(16, 56))
    tube(lg, [(A, .1, .09), (A + (KN - A) * .5, .09, .085), (KN, .075, .07), (KN + (F - KN) * .08, .07, .065), (KN + (F - KN) * .55, .055, .05), (F + (KN - F).normalized() * .12, .03), (F, 0)], n=5)
    tube(lg, [(KN + Vector((0, 0, .04)), .04, .035), (KN + Vector((.06, 0, .2)), 0)], n=4)   # knee spike
    P.mirror(nm, nm[:-1] + 'R')
P.finish(describe='spider queen boss, huge bloated armoured abdomen held high with glowing egg sacs and a spike ridge, plated head-and-chest crowned with tall spikes, cluster of glowing eyes, two big curved fangs, eight long jointed legs with spiked knees, front pair lifted high',
         tags=['spider queen', 'spider', 'arachnid', 'queen', 'boss', 'broodmother', 'giant', 'bug', 'cave', 'nest', 'dungeon', 'forest', 'horror', 'monster', 'enemy'], solid=[2.4, 2.0, 2.6],
         made_for='cave, nest and dungeon levels: a big boss in her lair', rig='rigid_parts')
