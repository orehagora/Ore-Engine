# p_frizz: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# WILD FRIZZY MAD-SCIENTIST HAIR (try 4, after the judge: "a white starburst of hard spikes"): a receding top with a thin
# shell, and a soft fluffy CLOUD at the sides and back made of 14 short fat lumpy clumps (5-sided tubes with blunt
# rounded ends, irregular sizes) standing out from the head, plus a few short wisps on top. No long straight spikes.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish, centre
from mathutils import Vector

K = donor('p_frizz')
K.hair(front=.92, side=.36, back=.16, fringe=0, side_len=.06, back_len=.08, thick=.26, lift=.07, recede=.9, clump=2,
       jitter=.6, flare=.3, seed=3, color='#8a8a8a')
c = centre(K)
# (yaw, height, how far out, lump radius, lift of the outer end): the cloud, fattest above the ears and at the back
for i, (yaw, h, out, r, up) in enumerate(((70, .62, .07, .042, .01), (-70, .6, .075, .045, .015), (95, .5, .085, .05, -.01),
                                          (-95, .52, .08, .048, -.005), (85, .76, .06, .04, .03), (-88, .74, .065, .042, .025),
                                          (120, .62, .08, .05, .02), (-122, .6, .085, .052, .015), (115, .4, .07, .044, -.03),
                                          (-118, .42, .065, .042, -.025), (150, .7, .075, .05, .03), (-150, .68, .08, .05, .025),
                                          (180, .55, .08, .052, 0), (-165, .42, .065, .046, -.03))):
    R = Vector(K.hair_point(yaw, h, -.02)); d = Vector((R.x - c.x, R.y - c.y, 0)).normalized()
    tube(K, 'hair_puff_%02d' % i, [(tuple(R), r * .9, r * .85), (tuple(R + d * out + Vector((0, 0, up))), r, r * .9)], n=5,
         caps=(True, True))  # a fat lump with a blunt end
for yaw, ln, sw in ((20, .03, (.02, .01, .01)), (-25, .03, (-.02, .01, .012)), (170, .03, (0, .02, .015))):
    K.hair_spike(yaw, .95, ln, sw)  # a few short wisps on the thin top
finish(K, line=((0, .88), (40, .84), (70, .62), (90, .47), (130, .4), (180, .24)))  # receding: the scalp cap stays off the bald front
