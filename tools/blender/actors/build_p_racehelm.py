# p_racehelm: part donor, a smooth full-face racing helmet (part 'hat': a round closed shell over head, cheeks and neck
# with an eye port open from brow to nose so the face shows, a chin bar pushed forward below it) and the tinted visor
# flipped up along the port's top edge (child 'visor', keeps its dark tint when the helmet is recoloured).
# build_p_racehelm_closed.py runs this with CLOSED = True: the visor down over the port (shares the painted sheet)., on the shared plain body. Hides the wearer's hair.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, hatring, plate, shellpt
from ps1kit import Kit
from mathutils import Vector
CLOSED = globals().get('CLOSED', False)
NAME = 'p_racehelm_closed' if CLOSED else 'p_racehelm'
K = Kit(NAME, out(NAME), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHELL, VISOR = '#c8916c', '#3a2a1e', '#c83a2a', '#222a34'
body(K, skin=SKIN, top='#3a3a44')
head(K, skin=SKIN, ears=False)
short_hair(K, color=HAIR)
KS = ((.07, 1.18), (.38, 1.3), (.66, 1.3), (.84, 1.24), (.95, 1.08))
R = [hatring(K, t, .03, k) for t, k in KS]  # a big round shell, not a sack
top = Vector((R[2][0].x, R[2][0].y + .004, Vector(K.hair_point(0, 1.0)).z + .03))
gz = R[0][0].z
hm = K.part('hat', 'head', tuple(R[1][0]), uv='tube', color=SHELL)
m = R[2]  # the widest ring; above it a true dome (radius ~ sqrt(1 - h^2)) up to the top
dome = [(tuple(m[0] + (top - m[0]) * f), m[1] * math.sqrt(1 - f * f), m[2] * math.sqrt(1 - f * f)) for f in (.45, .75, .93)]
rm, r32 = hatring(K, .5, .03, 1.3), hatring(K, .3, .03, 1.27)
T = lambda r: (tuple(r[0]), r[1], r[2])
hm.tube([(tuple(top), 0, 0)] + dome[::-1] + [T(R[2])], n=10, caps=(False, False))  # the dome
hm.tube([T(R[2]), T(rm), T(r32)], n=10, caps=(False, False), gap=([3, 4, 5], 0))  # the eye port: open from the brow to the nose
hm.tube([T(r32), T(R[0]), ((0, .004, gz - .04), .09, .088), ((0, .006, gz - .07), .1, .096)], n=10, caps=(False, False))  # chin bar and neck roll
cy = R[1][0].y
for v in hm.verts:  # the chin bar: the lower front of the shell pushed forward
    if v.y < cy - .05 and v.z < r32[0].z + .005: v.y -= .014 * min(1, (r32[0].z + .005 - v.z) / .05)
# the visor, flipped up: a tinted strip along the top edge of the eye port, standing proud of the shell
vs = K.part('visor', 'hat', K.marks['nose'], uv='front', color=VISOR)
Y = [-62, -40, -20, 0, 20, 40, 62]
if CLOSED:  # the visor down: a dark curved shield over the whole eye port, brow to nose
    Y = [-70, -48, -24, 0, 24, 48, 70]
    plate(vs, [[shellpt(K, KS, y, t, .016) for y in Y] for t in (.72, .6, .48, .36, .3)], two=False)
else:
    plate(vs, [[shellpt(K, KS, y, t, .014) for y in Y] for t in (.8, .73, .67)], two=False)
hh = K.part('hood_hidehair', 'head', tuple(K._hp['c']), uv='front', color=SHELL, island=(2, 2))
cc = K._hp['c']; hh.face([tuple(cc), tuple(cc + Vector((.002, 0, 0))), tuple(cc + Vector((0, 0, .002)))])
finish(K)
