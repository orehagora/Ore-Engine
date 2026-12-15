# p_knighthelm: part donor, a closed knight's bascinet (part 'hat') with a pointed snout visor (child 'hat_visor',
# eye slit and breaths painted) on the shared plain body: rounded skull rising to a slight point at the back-top,
# covering cheeks, jaw and neck, flaring into a gorget ring below the chin. No plume, no crest.
# build_p_knighthelm_open.py runs this file with OPEN = True: the same shell with the face open, the visor pivoted up.
# A tiny hidden part 'hood_hidehair' makes ps1_actor.gd hide the wearer's hair (long hair would hang out below).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, hatring
from ps1kit import Kit
from mathutils import Vector
OPEN = globals().get('OPEN', False)
NAME = 'p_knighthelm_open' if OPEN else 'p_knighthelm'
K = Kit(NAME, out(NAME), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, STEEL = '#c08a64', '#3a2a1e', '#8a9098'
body(K, skin=SKIN, top='#5a5e64')
head(K, skin=SKIN, jaw=1.12, ears=False)
short_hair(K, color=HAIR)
R = [hatring(K, t, .016, k) for t, k in ((.1, 1.1), (.42, 1.13), (.74, 1.1), (.93, .86))]
c, rx, ry = R[2]
tip = Vector((0, c.y + ry * .25, Vector(K.hair_point(0, 1.0)).z + .03))  # a slight point, set back a little
hm = K.part('hat', 'head', tuple(R[1][0]), uv='tube', color=STEEL)
gz = R[0][0].z
# the shell down to the jaw, a pinch at the neck, then the gorget: its own flared ring standing out below the chin
rings = [(tuple(tip), 0, 0)] + [(tuple(p), a, b) for p, a, b in R[::-1]] + [((0, .002, gz - .025), .072, .07),
         ((0, .003, gz - .04), .1, .094), ((0, .004, gz - .085), .118, .108)]  # top first: a gap runs from its row to the end
# open-faced: the shell is open over the face (columns round the front, rows from the brow ring to the end)
hm.tube(rings, n=8, caps=(False, False), gap=([2, 3, 4], 2) if OPEN else None)
# the visor: a pointed prow over the face, a sharp ridge down the middle, eye slit and breaths painted.
# OPEN: the same visor pivoted up on its side hinges (at the temples) so it stands above the brow.
vs = K.part('hat_visor', 'hat', K.marks['nose'], uv='front', color=STEEL)
T = [.84, .64, .46, .28, .08]
Y = [-84, -56, -26, 0, 26, 56, 84]
def bump(t): return max(0.0, 1 - abs(t - .38) / .46)
rows = [[Vector(K.hair_point(y, t, .03 + .14 * max(0, 1 - abs(y) / 50) * bump(t))) for y in Y] for t in T]
if OPEN:
    hn = Vector(K.hair_point(90, .74)); a = math.radians(-72)
    rot = lambda p: Vector((p.x, hn.y + (p.y - hn.y) * math.cos(a) - (p.z - hn.z) * math.sin(a), hn.z + (p.y - hn.y) * math.sin(a) + (p.z - hn.z) * math.cos(a)))
    rows = [[rot(p) for p in r] for r in rows]
from _p_body import plate
plate(vs, [[tuple(p) for p in r] for r in rows], two=False)
# hides the wearer's hair (ps1_actor.gd: a 'hood*' child of the head); a speck inside the skull
hh = K.part('hood_hidehair', 'head', tuple(K._hp['c']), uv='front', color=STEEL, island=(2, 2))
cc = K._hp['c']; hh.face([tuple(cc), tuple(cc + Vector((.002, 0, 0))), tuple(cc + Vector((0, 0, .002)))])
finish(K)
