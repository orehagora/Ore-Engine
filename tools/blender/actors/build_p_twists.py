# p_twists: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# JAW-LENGTH TWISTS / SHORT DREADS with a SPORTS HEADBAND: a close shell, 13 rope-like 5-sided locks falling from the
# crown and sides round the face to the jaw (none over the eyes), and a headband across the forehead as its own
# headwear part ('headband' under the head: a hat, so it keeps its own colour and comes with "sports headband").
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish, centre
from mathutils import Vector

K = donor('p_twists')
K.hair(front=.8, side=.45, back=.22, fringe=0, side_len=0, back_len=0, thick=.17, lift=.1, jitter=0, seed=1, color='#3a2a20')
c = centre(K)
# (yaw, root height, drop in metres): front locks shorter and pushed to the sides of the face
for i, (yaw, h, drop) in enumerate(((-38, .86, .1), (38, .86, .1), (-75, .8, .14), (75, .8, .14), (-115, .74, .16), (115, .74, .16),
                                    (-150, .72, .17), (150, .72, .17))):
    R = Vector(K.hair_point(yaw, h, -.006)); out = Vector((R.x - c.x, R.y - c.y, 0)).normalized()
    tube(K, 'hair_twist_%02d' % i, [(tuple(R), .024, .024), (tuple(R + out * .03 + Vector((0, 0, -drop * .5))), .028, .026),
                                    (tuple(R + out * .045 + Vector((0, 0, -drop))), .02, .019)], n=5, caps=(True, True))  # fat lumpy ropes, blunt ends
# headband: a band ring round the forehead and above the ears (headwear, not hair)
hb = K.part('headband', 'head', K.hair_point(0, .78), uv='front', color='#3c3c78')
band = lambda a, lo: Vector(K.hair_point(a, lo + (0 if abs(((a + 180) % 360) - 180) < 100 else .1), -.004))
hb.loft([[band(a, .67) for a in range(0, 360, 30)], [band(a, .675) + (band(a, .675) - centre(K)).normalized() * .01 for a in range(0, 360, 30)],
         [band(a, .745) + (band(a, .745) - centre(K)).normalized() * .01 for a in range(0, 360, 30)], [band(a, .75) for a in range(0, 360, 30)]],
        caps=(False, False))  # a thick band: inner edge, outer face, inner edge
finish(K)
