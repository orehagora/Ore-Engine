# p_blindfold: part donor, a cloth blindfold (slot 'acc', sidecar acc_tags): a closed band round the head at eye
# height (acc_blindfold, wider over the eyes, lower at the back, standing off the skin), a knot at the back
# (acc_blindfold_knot) and two short tapering tails hanging from it (acc_blindfold_tail_L/R), on the shared plain
# body. ps1_actor.gd grafts every acc_* child of the head onto the wearer, fitted by the bare head's size.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_blindfold', out('p_blindfold'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, CLOTH = '#c8916c', '#4a3626', '#2a2a2e'
body(K, skin=SKIN, top='#5a6a5e')
head(K, skin=SKIN, jaw=1.02)
short_hair(K, color=HAIR)
surf = K._hp['surf']  # a: 0 back, pi/2 the character's left, pi front; t: 0 chin .. 1 crown; off: metres off the skull
N = 14
def front(a): return (1 - math.cos(a)) / 2  # 1 over the eyes, 0 at the back
def mid(a): return .46 + .05 * front(a)       # eyes at t .5; the back sits a little lower
def half(a): return .066 + .008 * front(a)    # a thin flat band: 3.6 cm tall over the eyes, 3.2 cm at the back (H = .24)
def off(a): return .016 - .009 * front(a) ** 2  # 0.7 cm off the face; 1.6 cm at the sides and back to clear the donor's own short hair
def nose(a, dt): return .02 * front(a) ** 12 * max(0, -dt)  # only the front lower corner rides over the nose bridge
def ring(dt):
    return [tuple(surf(a, mid(a) + dt * half(a), off(a) + nose(a, dt))) for a in (2 * math.pi * i / N for i in range(N))]
# ONE row of quads following the head ring: lies flat against the face, wraps fully round
band = K.part('acc_blindfold', 'head', tuple(K._hp['c']), island=(64, 10), uv='tube', color=CLOTH)  # around the head = across: a long low strip
band.loft([ring(-1), ring(1)], caps=(False, False))
# the knot at the back: a small squashed lump on the band
kc = Vector(surf(0, mid(0), off(0) + .002))
def sq(c, rx, rz): return [tuple(c + Vector(v)) for v in ((rx, 0, 0), (0, 0, rz), (-rx, 0, 0), (0, 0, -rz))]
knot = K.part('acc_blindfold_knot', 'head', tuple(kc), uv='tube', color=CLOTH)
knot.loft([sq(kc + Vector((0, -.003, 0)), .01, .009), sq(kc + Vector((0, .006, 0)), .012, .011),
           sq(kc + Vector((0, .011, 0)), .007, .006)], caps=(False, True))
# two tails as in the reference: flat strips (thin diamond tubes) pinched at the knot, widening as they fall down and
# apart in a V, 11 cm, the end cut slanted (the outer corner lower)
for sx, nm in ((1, 'acc_blindfold_tail_L'), (-1, 'acc_blindfold_tail_R')):
    path = [((sx * .006, .012, -.006), .009, .0015), ((sx * .02, .02, -.05), .016, .0015),
            ((sx * .036, .022, -.1), .021, .0012)]
    tail = K.part(nm, 'head', tuple(kc), uv='tube', color=CLOTH)
    rings = [[tuple(kc + Vector(c) + Vector(v)) for v in ((rx, 0, 0), (0, ry, 0), (-rx, 0, 0), (0, -ry, 0))] for c, rx, ry in path]
    e = kc + Vector((sx * .041, .023, -.118))  # slanted cut end: a flat ring, outer corner lower than the inner one
    rings.append([tuple(e + Vector(v)) for v in ((.02, 0, -.008 * sx), (0, .001, 0), (-.02, 0, .008 * sx), (0, -.001, 0))])
    tail.loft(rings, caps=(False, False))
finish(K)
