# Braided hair for the p_braid (one braid, the character's left) and p_braids (two) donors.
# A centre parting, the hair smooth and close, and from behind each ear a thick lumpy braid (6-sided, beads of
# alternating radius) that comes FORWARD over the shoulder and falls down the chest, so it reads from the front.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish
from mathutils import Vector

HAIR = '#5a4636'


def make(name, sides):
    K = donor(name, woman=True)
    K.hair(front=.8, side=.4, back=.24, fringe=.07, side_len=.04, back_len=.04, thick=.15, lift=.08, clump=2, jitter=.3,
           show_brows=True, seed=4, color=HAIR)
    for sx, side in sides:
        R = Vector(K.hair_point(110 * sx, .34, -.015))
        # along the braid: behind the jaw, forward over the collarbone (inside the shoulder), then down the chest
        path = [R, R + Vector((sx * .015, -.02, -.05)), R + Vector((sx * .03, -.07, -.1)), R + Vector((sx * .04, -.12, -.15)),
                R + Vector((sx * .045, -.15, -.215)), R + Vector((sx * .045, -.165, -.285)), R + Vector((sx * .042, -.17, -.355)),
                R + Vector((sx * .04, -.17, -.42))]
        rad = [.044, .028, .046, .028, .044, .026, .04, .024]  # beads: a plaited braid's lumps
        tube(K, 'hair_braid_' + side, [(tuple(p), r, r * .85) for p, r in zip(path, rad)] +
             [(tuple(path[-1] + Vector((0, 0, -.025))), .024, .02), (tuple(path[-1] + Vector((0, 0, -.07))), 0, 0)], n=6)
    finish(K)
    return K
