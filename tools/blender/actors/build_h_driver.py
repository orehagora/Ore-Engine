# h_driver: racing-game lead, an ORIGINAL race driver, a lean man of about 35 (700-1000 triangles, one 256x128 sheet),
# no reference, no sponsor logos or text.
# Shape: a closed full-face racing helmet, round and sleek (part 'helmet' = swappable headwear) with a dark visor
# slot across the eyes (child 'visor'), a rear aero spoiler on top and a chin vent; under it short hair and a face for
# swapping. A one-piece fireproof racing suit with a padded stand-up collar, stripes down the sides (painted), a
# belt band, gauntlet racing gloves and thin-soled racing boots.
# Proportions: ~1.78 to the crown (helmet ~1.86), head .235, shoulders ~.42, waist ~.30, crotch ~.88.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, hring
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_driver', out('h_driver'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SUIT, HELM, VISOR, GLOVE, BOOT = '#d7a07c', '#6a4a2a', '#c8c4b8', '#2a5a9a', '#1a1c22', '#2a2a2e', '#2a2a2e'

hips = K.part('hips', None, (0, 0, .96), uv='tube', color=SUIT)
hips.tube([((0, 0, .85), .112, .09), ((0, 0, .93), .146, .102), ((0, 0, 1.01), .138, .098)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.0), uv='frontback', color=SUIT)
torso.tube([((0, -.002, .975), .14, .1), ((0, 0, 1.06), .132, .096), ((0, -.016, 1.22), .17, .118),
            ((0, .002, 1.36), .186, .11), ((0, .012, 1.44), .09, .07)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .008, 1.43), uv='tube', color=SUIT)
neck.tube([((0, .012, 1.41), .044, .045), ((0, 0, 1.52), .04, .043)], n=6, caps=(False, False))
col = K.part('collar', 'torso', (0, .01, 1.43), uv='tube', color=SUIT)
col.tube([((0, .012, 1.41), .074, .066), ((0, .012, 1.49), .062, .058)], n=8, caps=(False, False))

# --- head: a calm lean face, short hair (hidden), a closed round racing helmet
K.head('neck', (0, -.044, 1.52), .235, width=.235 * .7, style='real', ears=False, color=SKIN)
K.hair(front=.8, side=.5, back=.22, fringe=.06, side_len=.04, back_len=.04, thick=.13, lift=.06, crop=1, seed=2, color=HAIR)
rr = [hring(K, 1.0, .04, .9), hring(K, .88, .05, 1.05), hring(K, .6, .056, 1.08), hring(K, .3, .06, 1.1, -.01),
      hring(K, .02, .056, 1.04, -.016)]
top = Vector(rr[0][0]) + Vector((0, 0, .006))
low = (rr[-1][0][0], rr[-1][0][1] + .015, rr[-1][0][2] - .055)
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=HELM)
# the shell is open at the front from the brow down: the visor and the chin bar are their own parts over the opening
hm.tube([(tuple(top), 0, 0)] + rr + [(low, .085, .09)], n=10, caps=(False, False), gap=([3, 4, 5, 6], 3))
def vpt(a, t, k=1.13, push=.05):   # a point proud of the helmet shell, pushed forward clear of the nose
    ctr = Vector(hring(K, t, .056)[0]); p = Vector(K.hair_point(a, t, .056)); q = ctr + (p - ctr) * k; q.z = p.z
    q.y -= push * max(0, -q.y - .02) / .08; return q
# the visor: a wide curved shield over the eye opening, its own darker part
vs = K.part('visor', 'helmet', K.hair_point(0, .6, .06), uv='front', color=VISOR)
yaws = (-80, -52, -26, 0, 26, 52, 80)
rows = [[vpt(a, t) for a in yaws] for t in (.38, .58, .78)]
for j in range(2):
    for i in range(6): vs.face([rows[j][i], rows[j][i + 1], rows[j + 1][i + 1], rows[j + 1][i]])
# the chin bar: a thick U jutting forward of the mouth and jaw, from one cheek round to the other
cb = K.part('chinbar', 'helmet', K.marks['mouth'], uv='tube', color=HELM)
cyaws = (85, 55, 25, 0, -25, -55, -85)
cb.tube([(tuple(vpt(a, .2, 1.08, .055)), .07, .028) for a in cyaws], n=6, caps=(True, True))
# the rear aero spoiler on top of the helmet, a low fin swept back
s0 = Vector(K.hair_point(180, .92, .05))
hm.tube([(tuple(s0 + Vector((-.06, -.03, .0))), .006, .012), (tuple(s0 + Vector((-.06, .02, .02))), .006, .016)], n=4, caps=(True, True))
hm.tube([(tuple(s0 + Vector((.06, -.03, .0))), .006, .012), (tuple(s0 + Vector((.06, .02, .02))), .006, .016)], n=4, caps=(True, True))
sp = K.part('spoiler', 'helmet', tuple(s0), uv='top', color=HELM, island=(10, 6))
sp.face([s0 + Vector((-.075, -.01, .012)), s0 + Vector((.075, -.01, .012)), s0 + Vector((.08, .045, .03)), s0 + Vector((-.08, .045, .03))])

leg(K, .08, .92, .51, .1, (.076, .08), (.058, .062), (.056, .06), (.046, .05), SUIT, SUIT, BOOT, foot=(.042, .046, .25), splay=.01)
arm(K, (.19, .012, 1.4), (.244, .02, 1.13), (.256, .008, .9), (.038, .05), (.056, .06), (.048, .05), (.038, .04),
    SUIT, SUIT, GLOVE, cuff=(.056, .058), hand=1.1)
mirror_limbs(K)

relaxed_pose(K, head=(2, -4, -8), arm_out=8, elbow=(14, 24))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
