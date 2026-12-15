# p_sealhelm: part donor, an ORIGINAL sealed sci-fi armour helmet (part 'hat': a faceted, flat-topped octagonal shell
# over head, cheeks and neck flaring onto the shoulders, angled cheek-guard plates, vents painted) with a wide dark T visor standing proud of the face (child
# 'visor', keeps its dark colour when the helmet is recoloured), on the shared plain body. Hides the wearer's hair.
# No emblem, no known character's helmet shape (no fin, no ear antennae).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, hatring, plate, shellpt
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_sealhelm', out('p_sealhelm'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, ARMOUR, VISOR = '#c08a64', '#3a2a1e', '#5a6a4a', '#1a2028'
body(K, skin=SKIN, top='#4a4e54')
head(K, skin=SKIN, ears=False)
short_hair(K, color=HAIR)
KS = ((.07, 1.24), (.38, 1.36), (.66, 1.36), (.84, 1.3), (.95, 1.14))
R = [hatring(K, t, .034, k) for t, k in KS]  # big: it is worn over bulky armour
top = Vector((R[2][0].x, R[2][0].y + .006, Vector(K.hair_point(0, 1.0)).z + .028))
gz = R[0][0].z
hm = K.part('hat', 'head', tuple(R[1][0]), uv='tube', color=ARMOUR)
m = R[2]  # a faceted dome: few rings, flat-topped, boxy octagonal rings (sq) instead of a smooth egg
dome = [(tuple(m[0] + (top - m[0]) * f), m[1] * (1 - .55 * f * f), m[2] * (1 - .55 * f * f)) for f in (.6, 1.0)]
hm.tube([(tuple(top + Vector((0, 0, .004))), 0, 0)] + dome[::-1] + [(tuple(p), a, b) for p, a, b in R[2::-1]]
        + [((0, .004, gz - .03), .13, .118), ((0, .008, gz - .06), .18, .15)], n=8, sq=.6, caps=(False, False))
# cheek guards: angled plates standing out over the jaw on each side, below the visor
for sx in (1, -1):
    Yc = [sx * y for y in (34, 52, 70, 88)]
    rows = [[shellpt(K, KS, y, t, .022 + .01 * (t < .3)) for y in Yc] for t in (.44, .3, .14, .02)]
    plate(hm, [r if sx > 0 else r[::-1] for r in rows], two=False)
# the T visor: a wide band across the eyes and a bar down over the nose and mouth, standing proud
vs = K.part('visor', 'hat', K.marks['nose'], uv='front', color=VISOR)
Y = [-56, -36, -16, 0, 16, 36, 56]
plate(vs, [[shellpt(K, KS, y, t, .03) for y in Y] for t in (.64, .56, .48)], two=False)
Yn = [-18, 0, 18]
plate(vs, [[shellpt(K, KS, y, t, .034) for y in Yn] for t in (.48, .34, .18)], two=False)
hh = K.part('hood_hidehair', 'head', tuple(K._hp['c']), uv='front', color=ARMOUR, island=(2, 2))
cc = K._hp['c']; hh.face([tuple(cc), tuple(cc + Vector((.002, 0, 0))), tuple(cc + Vector((0, 0, .002)))])
finish(K)
