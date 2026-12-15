# p_herocurl: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# SHORT HEROIC HAIR WITH A FRONT CURL: short neat hair swept back with a little volume on top, close cropped sides, a
# clean hairline, and ONE curl (a small 5-sided tube) dropping from the front onto the forehead and hooking back.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, cone, finish
from mathutils import Vector

K = donor('p_herocurl')
K.hair(front=.76, side=.5, back=.22, fringe=0, side_len=.02, back_len=.04, thick=.2, lift=.13, crop=.8, jitter=0,
       forward=.02, seed=1, sub=2, color='#2a2422')
K.hair_spike(0, .95, .03, (0, .05, .015))  # the top swept back in one broad ridge
C = Vector(K.hair_point(12, .76, -.006))
tube(K, 'hair_curl', [(tuple(C), .015, .011), (tuple(C + Vector((.012, -.02, -.022))), .013, .01),
                      (tuple(C + Vector((.004, -.024, -.045))), .011, .009), (tuple(C + Vector((-.006, -.02, -.062))), .009, .008),
                      (tuple(C + Vector((.002, -.016, -.075))), .007, .006), (tuple(C + Vector((.01, -.018, -.074))), 0, 0)], n=5)  # an S
finish(K)
