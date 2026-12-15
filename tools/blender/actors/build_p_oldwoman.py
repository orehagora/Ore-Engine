# p_oldwoman: head donor, an old woman of about 75: a soft rounder jaw that sags a little, thin lips, lined cheeks
# and brow, crow's feet (paint), NO glasses (glasses are their own part now), grey hair pulled back, on the shared
# plain body. Taken by compose as a face ("old" with a woman's body).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_oldwoman', out('p_oldwoman'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#d8a888', '#a8a4a0'
body(K, skin=SKIN, top='#7a5a6a')
head(K, skin=SKIN, woman=True, jaw=1.08, nose=1.1, mouth_w=.9)
hp = K.parts['head']; cy = K._hp['c'].y; mz = K.marks['mouth'][2]; ch = K.marks['eye_L'][2]
for v in hp.verts:  # soft sagging jowls below the mouth, cheeks a touch hollow under the eyes
    if v.z < mz + .005 and v.y < cy: v.x *= 1.06; v.z -= .004
    elif mz < v.z < ch - .015 and abs(v.x) > .03 and v.y < cy: v.y += .003
short_hair(K, color=HAIR, front=.84, fringe=0, side=.5, back=.3, side_len=0, back_len=0, thick=.14, crop=0)
B = Vector(K.hair_point(180, .62, -.01))  # a small bun at the back (a hair piece: takes the hair's colour)
bn = K.part('hair_bun', 'hair', tuple(B), uv='tube', color=HAIR, share='hair')
bn.tube([(tuple(B + Vector((0, -.01, .0))), .03, .03), (tuple(B + Vector((0, .025, .005))), .042, .04), (tuple(B + Vector((0, .055, 0))), .03, .03), (tuple(B + Vector((0, .066, 0))), 0, 0)], n=6, caps=(True, False))
finish(K, face_yaw=-10)
