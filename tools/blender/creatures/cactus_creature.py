# Cactus creature: a walking column cactus, a tall ribbed trunk with an angry face (glowing eyes under a ridge, a
# jagged dark mouth), two bent cactus arms rising from the sides, clusters of pale spines along the ribs, a red flower
# on its crown, two stubby root legs. Faces -Y; arms and legs pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('cactus_creature', 'enemy', tex=(128, 128), budget=(300, 900))
GREEN, SPINE, FLOWER, DARK = '#4e8a3a', '#ece4c4', '#d83a4a', '#1e1a12'
ribs = Sheet(grad=.3, noise=.08, round_=.05)
for k in range(10): ribs.line((k + .5) / 10, 0, (k + .5) / 10, 1, -.35, 1.5)
mul = [1.0, .86] * 5
b = P.part('body', ribs, GREEN, pivot=(0, 0, .3), island=(56, 60))
lathe(b, [(.22, .2, .2), (.3, .27, .27), (.7, .28, .28), (1.1, .26, .26), (1.3, .2, .2), (1.4, .1, .1), (1.43, 0)], n=10, mul=mul)
mo = P.part('face', Sheet(grad=.2, noise=.06).rect(0, .2, 1, .3, .3), DARK, parent='body', pivot=(0, -.26, 1.0), island=(16, 10), edge=0)
mo.face([Vector(q) for q in ((-.12, -.27, .98), (-.06, -.29, .94), (0, -.295, .97), (.06, -.29, .94), (.12, -.27, .98), (.08, -.28, .86), (0, -.29, .83), (-.08, -.28, .86))])
for sg in (-1, 1): mo.face([Vector(q) for q in ((sg * .03, -.29, 1.14), (sg * .14, -.265, 1.18), (sg * .12, -.27, 1.13), (sg * .04, -.29, 1.1))][::sg])   # angry brows
eyes(P, 'body', [(sg * .075, -.285, 1.08) for sg in (-1, 1)], .026, normal=(.2, -1, 0), tint='#ffe040', n=5)
for nm, sg in (('arm_L', 1), ('arm_R', -1)):
    a = P.part(nm, ribs, GREEN, parent='body', pivot=(sg * .25, 0, .8), island=(24, 30), share=('arm_L' if sg < 0 else None)); P.tints[nm] = GREEN
    tube(a, [((sg * .2, 0, .78), .1), ((sg * .42, 0, .74), .1), ((sg * .5, 0, .8), .095), ((sg * .52, 0, 1.0), .09), ((sg * .52, 0, 1.12), .06), ((sg * .52, 0, 1.15), 0)], n=10, mul=mul)
sp = P.part('spines', 'bone', SPINE, parent='body', pivot=(0, 0, .8), island=(10, 10), cracks=0)
rnd = random.Random(2)
for k in range(10):
    a = 2 * math.pi * (k + .5) / 10 + .31
    for z in (.45, .75, 1.25):
        if abs(math.sin(a)) < .3 and math.cos(a) < 0 and z > .7: continue   # keep the face clear
        c = Vector((math.sin(a) * .28, -math.cos(a) * .28, z + rnd.uniform(-.05, .05))); d_ = Vector((math.sin(a), -math.cos(a), .2)).normalized()
        tube(sp, [(c, .012), (c + d_ * .08, 0)], n=3)
for sg in (-1, 1):
    for z in (.95, 1.05):
        c = Vector((sg * .55, 0, z)); tube(sp, [(c, .01), (c + Vector((sg * .07, -.02, .02)), 0)], n=3)
fl = P.part('flower', Sheet(grad=.3, noise=.08).ell(.35, .35, .65, .65, .3), FLOWER, parent='body', pivot=(0, 0, 1.4), island=(20, 20))
for k in range(6):
    a = 2 * math.pi * k / 6; d_ = Vector((math.cos(a), math.sin(a), .5)).normalized()
    blade(fl, (0, 0, 1.42), Vector((0, 0, 1.42)) + d_ * .16, .09, facing=Vector((0, 0, 1))); blade(fl, Vector((0, 0, 1.42)) + d_ * .16, (0, 0, 1.42), .09, facing=Vector((0, 0, 1)))
for nm, sg in (('leg_L', 1), ('leg_R', -1)):
    l = P.part(nm, Sheet(grad=.3, noise=.1, round_=.3).rect(0, .8, 1, 1, -.25), '#6a5a3a', parent='body', pivot=(sg * .1, 0, .25), island=(14, 14), share=('leg_L' if sg < 0 else None)); P.tints[nm] = '#6a5a3a'
    tube(l, [((sg * .1, 0, .26), .1), ((sg * .13, -.02, .1), .09), ((sg * .15, -.05, 0), .11, .1)], n=6, cap1=FULL)
P.finish(describe='cactus creature, walking column cactus with a tall ribbed trunk, angry face with glowing eyes and a jagged mouth, two bent cactus arms rising from the sides, pale spine clusters, a flower on its crown, stubby root legs',
         tags=['cactus', 'cactus creature', 'plant', 'desert', 'western', 'spines', 'walker', 'monster', 'enemy'], solid=[.6, 1.5, .5],
         made_for='desert and western levels: a spiky walking plant', rig='rigid_parts')
