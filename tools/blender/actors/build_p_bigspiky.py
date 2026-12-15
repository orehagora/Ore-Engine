# p_bigspiky: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled), 26 Nov 2026.
# BIG SPIKY HAIR (reference library/refs/owner_pvstelblu_worker.png): a full shell and a big starburst of LONG FLAT
# four-sided spikes (15-20 cm) fanning up and out in every direction, about three faces wide: a front layer and a back
# layer, each fanned from straight up round to below the ears; two spikes at the cheeks pointing down and out; and four
# long fringe spikes falling from the hairline between and over the eyes to the nose.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, cone, tube, finish
from mathutils import Vector

K = donor('p_bigspiky')
K.hair(front=.74, side=.4, back=.2, fringe=.12, side_len=.1, back_len=.1, thick=.18, lift=.1, clump=2, jitter=.6,
       seed=3, color='#9ab8c0')
i = 0


def fan(yaw_abs, theta, length, r=.04, up=0.0):
    """A spike rooted at the head's outline seen from the front: theta degrees from straight up (+ = the character's
    left), yaw_abs how far round the head the root sits (55 = front layer, 125 = back layer). It points along theta IN
    THE FRONT VIEW (a spike pointing at the camera is foreshortened to a stub), the back layer a little backwards."""
    global i
    sx = 1 if theta >= 0 else -1
    t = math.radians(abs(theta))
    h = min(.98, .5 + .5 * math.cos(t) + up)
    root = Vector(K.hair_point(sx * yaw_abs if theta else 0, h, -.03))
    d = Vector((sx * math.sin(t), .25 if yaw_abs > 90 else -.05, math.cos(t))).normalized()
    tube(K, 'hair_spike_%02d' % i, [(tuple(root), r, r * .55), (tuple(root + d * length * .45), r * .8, r * .35),
                                     (tuple(root + d * length), 0, 0)], n=4)
    i += 1

# try 2 (judge 70, the owner's real picture: a crown about 1.8 faces wide of 10-12 FAT flat blades 5-6 cm wide at the
# base, up and out, slightly swept; three or four long fringe blades over the forehead)
for th, ln in ((20, .12), (55, .14), (90, .12)):          # the front layer
    fan(55, th, ln); fan(55, -th, ln * .95)
for th, ln in ((38, .12), (72, .13)):                       # the back layer, between them
    fan(125, th, ln); fan(125, -th, ln * 1.05)
fan(0, 0, .12, r=.032)                                    # straight up from the crown
# the fringe: one blade between the eyes to the nose bridge, one over the outer half of each eye, one short between
for yaw, tip_h, r in ((2, .44, .03), (31, .5, .03), (-31, .5, .03), (-14, .62, .026)):
    root = Vector(K.hair_point(yaw * .6, .88, -.02)); tip = Vector(K._hp['surf'](math.pi - math.radians(yaw), tip_h, .036, 0))
    mid = root * .45 + tip * .55 + Vector((0, -.04, 0))  # well in front of the forehead, or it sinks into it
    tube(K, 'hair_fringe_%d' % (yaw + 40), [(tuple(root), r, r * .5), (tuple(mid), r * .8, r * .4), (tuple(tip), 0, 0)], n=4)
finish(K)
