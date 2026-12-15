# p_flattop: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled), 26 Nov 2026.
# SHORT FLAT TOP, try 2 (judge 62: "a wavy side-parted cut"; reshaping the kit's shell kept its waves and parting):
# a squared shell of my own, a low box with bevelled edges hugging the skull: a flat top, vertical sides, square
# corners seen from above, a dead-straight low hairline across the forehead that turns down at square temple corners
# to the ears, the nape at the back. No parting, no locks.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish
from mathutils import Vector

K = donor('p_flattop')
HAIR = '#3b2514'
surf = K._hp['surf']                       # surf(a, t, off, lift): a 0 back, pi/2 the left, pi front; t 0 chin .. 1 crown
c = Vector(K._hp['c'])
YAWS = [i * 22.5 for i in range(16)]


def at(yaw, t, off): return Vector(surf(math.pi - math.radians(yaw), t, off, 0))


def hairline(yaw):  # straight across the forehead, square corners at the temples, down to the ears, the nape
    d = abs(((yaw + 180) % 360) - 180)
    if d <= 40: return .7
    if d <= 52: return .7 - (.7 - .46) * (d - 40) / 12
    if d <= 110: return .46
    return .46 - (.46 - .26) * (d - 110) / 70


# try 3 (judge 72: "a box wider than the head, like a fur cap"): the shell follows the skull, 2-2.5 cm off it, exactly
# the head's width; only the flat top (softly bevelled edge) and the squared hairline make the block read
def off(yaw): return .02 + .004 * max(0.0, math.cos(math.radians(yaw)))


def offu(yaw): return .022 + .006 * max(0.0, math.cos(math.radians(yaw))) ** 2


TOP = at(0, 1.0, .02).z - .028  # the flat top just over the crown
def flat(p, z): return Vector((p.x, p.y, min(p.z, z)))


rings = [[c + (flat(at(y, .93, offu(y)), TOP) - c) * .98 for y in YAWS]]
for i, r in enumerate(rings[0]): r.z = TOP
rings.append([flat(at(y, .86, offu(y) + .008), TOP - .007) for y in YAWS])  # a square top edge with a soft bevel                     # the bevel round the flat top
rings.append([flat(at(y, .8, offu(y)), TOP - .02) for y in YAWS])
rings.append([at(y, (hairline(y) + .8) / 2, offu(y) * .9) for y in YAWS])
rings.append([at(y, hairline(y) + .015, off(y)) for y in YAWS])                   # a squared lower edge
rings.append([at(y, hairline(y), -.008) for y in YAWS])                               # the hairline, tucked into the skull
# the kit's own hair is made first only so the kit cuts the bald skull away under it, as on every recipient head: a full
# skull made the donor's head box taller and deeper than theirs, the graft squashed this shell and their forehead showed
# through it as a pale band. Its geometry is then replaced by the squared shell.
K.hair(front=.7, side=.46, back=.26, fringe=0, side_len=0, back_len=0, thick=.13, lift=.07, jitter=0, seed=3, color=HAIR)
K._commit_hair()
hr = K.parts['hair']; hr.verts, hr.faces, hr._key = [], [], {}
hr.loft(rings, caps=(True, False))
finish(K, line=((0, .7), (40, .7), (52, .46), (110, .46), (180, .26)))
