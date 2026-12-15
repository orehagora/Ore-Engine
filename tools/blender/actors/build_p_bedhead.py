# p_bedhead: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# LONG MESSY BED-HEAD (try 4, after the judge: "a spiky star on the grafts"): shoulder-length layered hair with volume:
# a full shell cut at the jaw with a parted messy fringe, and 12 chunky 5-sided layers hanging down round the sides
# and back to the neck and shoulders, of uneven lengths, the outer ones flicking out a little at the ends. No points
# radiate from the head.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish, centre
from mathutils import Vector

K = donor('p_bedhead', woman=True)
K.hair(front=.7, side=.16, back=.12, fringe=.22, side_len=.08, back_len=.08, thick=.26, lift=.13, clump=2, jitter=.7,
       sweep=.45, flare=.15, seed=7, color='#5a4636')
c = centre(K)
# (yaw, root height, drop, flick out at the end, half width): layers from the cheeks round the back
for i, (yaw, h, drop, flick, w) in enumerate(((62, .42, .15, .02, .03), (-62, .42, .13, .02, .03), (90, .45, .2, .035, .036),
                                             (-90, .45, .18, .035, .036), (118, .42, .22, .03, .04), (-118, .42, .24, .03, .04),
                                             (145, .4, .25, .02, .044), (-145, .4, .22, .02, .044), (170, .4, .27, .01, .046),
                                             (-170, .4, .24, .01, .046), (78, .6, .12, .045, .028), (-100, .62, .12, .045, .028))):
    h += .12; drop += .05  # rooted well up inside the shell, so the layers grow out of it with no shelf
    R = Vector(K.hair_point(yaw, h, -.025)); out = Vector((R.x - c.x, R.y - c.y, 0)).normalized()
    tube(K, 'hair_layer_%02d' % i, [(tuple(R), w, w * .7), (tuple(R + out * .01 + Vector((0, 0, -drop * .55))), w * .95, w * .65),
                                    (tuple(R + out * (.01 + flick) + Vector((0, 0, -drop))), 0, 0)], n=5)
for yaw, ln, sw in ((30, .03, (.03, .01, -.01)), (-150, .03, (-.03, .04, -.02)), (-35, .025, (-.03, 0, -.01))):
    K.hair_spike(yaw, .93, ln, sw)  # a few crown tufts lying over: slept-on
finish(K)
