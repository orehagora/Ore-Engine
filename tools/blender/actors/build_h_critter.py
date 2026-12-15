# h_critter: platformer lead, an ORIGINAL upright animal mascot of its own species (a "scale-backed digger": a long
# tapering snout with a round nose tip, small round ears, big eyes, a plated back running into a thick tail, a pale
# belly), FF8-class budget (700-1000 triangles, one 256x128 sheet), no reference.
# Wears flight goggles pushed up on the brow (part 'goggles' = swappable headwear), a short crest tuft (part 'hair'),
# a neckerchief, fingerless gloves and stubby boots. Beast rule: a hinged lower jaw ('jaw') is the moving mouth.
# Proportions: ~1.05 to the ear tips, head ~.28 tall, very short legs, round belly, tail touching the ground.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _h_body import out, leg, arm, mirror_limbs, relaxed_pose, strand
from ps1kit import Kit
from mathutils import Vector
K = Kit('h_critter', out('h_critter'), tex=(256, 128), tri_budget=(700, 1000))
HIDE, BELLY, SCARF, GLOVE, BOOT, LENS, STRAP, CREST = '#8a6a48', '#d8c49a', '#b03a2a', '#4a4038', '#5a3a26', '#7aa8b0', '#6a4a2a', '#6a4a30'

hips = K.part('hips', None, (0, 0, .36), uv='tube', color=HIDE)
hips.tube([((0, 0, .28), .1, .09), ((0, 0, .35), .14, .12), ((0, 0, .42), .15, .125)], n=8, sq=.9, caps=(True, False))
# a round pear-shaped body: biggest at the belly, sloping shoulders
torso = K.part('torso', 'hips', (0, 0, .41), uv='frontback', color=HIDE)
torso.tube([((0, 0, .4), .15, .125), ((0, -.012, .48), .158, .138), ((0, -.008, .57), .14, .122),
            ((0, .004, .64), .105, .095), ((0, .01, .69), .07, .068)], n=8, sq=.92, caps=(False, False))
neck = K.part('neck', 'torso', (0, .01, .68), uv='tube', color=HIDE)
neck.tube([((0, .012, .66), .066, .064), ((0, .01, .73), .06, .058)], n=6, caps=(False, False))
# neckerchief: a band round the neck and a pointed flap over the chest
sc = K.part('scarf', 'torso', (0, .01, .67), uv='tube', color=SCARF)
sc.tube([((0, .012, .645), .092, .088), ((0, .012, .69), .078, .074)], n=8, caps=(False, False))
fl = K.part('scarf_flap', 'scarf', (0, -.08, .66), uv='front', color=SCARF)
fl.tube([((0, -.075, .665), .06, .014), ((0, -.105, .615), .04, .012), ((0, -.12, .565), 0, 0)], n=5, caps=(False, False))
# the tail: thick at the root, tapering back and down until the tip rests on the ground
tl = K.part('tail', 'hips', (0, .1, .32), uv='tube', color=HIDE)
tl.tube([((0, .08, .33), .095, .09), ((0, .17, .25), .09, .09), ((0, .27, .145), .08, .072), ((0, .36, .07), .06, .052),
         ((0, .44, .035), .036, .03), ((0, .5, .025), 0, 0)], n=6, caps=(False, False))

# --- head: a forward-pointing tube (back of skull, skull, eyes, muzzle, nose), side view island; a hinged jaw
hd = K.part('head', 'neck', (0, .02, .72), uv='side', color=HIDE, density=2.2)
hd.tube([((0, .1, .8), .085, .085), ((0, .04, .84), .135, .135), ((0, -.05, .845), .13, .125), ((0, -.14, .805), .075, .07),
         ((0, -.2, .785), .045, .042), ((0, -.225, .785), .032, .03), ((0, -.235, .785), 0, 0)], n=8, up=(0, 0, 1), caps=(True, False))
jw = K.part('jaw', 'head', (0, -.02, .76), uv='side', color=BELLY, density=1.6)
jw.tube([((0, -.01, .745), .07, .028), ((0, -.1, .745), .056, .024), ((0, -.17, .755), .03, .016), ((0, -.19, .758), 0, 0)],
        n=6, up=(0, 0, 1), caps=(True, False))
# small round ears: short flattened tubes rising from the top sides of the skull
ea = K.part('ears', 'head', (.09, .05, .92), uv='tube', color=HIDE)
ea.tube([((.085, .06, .925), .036, .016), ((.105, .064, .96), .05, .018), ((.122, .068, .99), .038, .014), ((.128, .07, 1.0), 0, 0)], n=5, caps=(False, False))
ea.mirror_x()
# a short crest of three swept-back tufts on top of the skull (swappable as 'hair')
cr = K.part('hair', 'head', (0, .03, .97), uv='tube', color=CREST)
for i, (dx, dy) in enumerate(((0, -.03), (.03, .03), (-.03, .03))):
    r = Vector((dx, dy, .965))
    cr.tube([(tuple(r), .026, .02), (tuple(r + Vector((0, .04, .045))), .02, .015), (tuple(r + Vector((0, .1, .06))), .01, .008), (tuple(r + Vector((0, .14, .05))), 0, 0)], n=5, caps=(False, False),
            rect=(i / 3, 0, (i + 1) / 3, 1))
# flight goggles pushed up on the brow: two short lens cups and a strap round the skull
gg = K.part('goggles', 'head', (0, -.06, .92), uv='tube', color=STRAP)
gg.tube([((0, .02, .9), .14, .14), ((0, .02, .925), .138, .138)], n=10, caps=(False, False), rect=(0, 0, 1, .4))
for sx in (1, -1):
    c = Vector((.052 * sx, -.1, .925))
    gg.tube([(tuple(c + Vector((0, .03, 0))), .036, .034), (tuple(c), .038, .036), (tuple(c - Vector((0, .02, 0))), .03, .028)], n=6, up=(0, 0, 1), caps=(False, True),
            rect=((0, .5) if sx > 0 else (.5, .5)) + ((.5, 1) if sx > 0 else (1, 1)))

leg(K, .075, .33, .19, .07, (.07, .075), (.058, .062), (.056, .06), (.046, .05), HIDE, HIDE, BOOT,
    foot=(.064, .07, .21), splay=.012)
arm(K, (.12, .01, .62), (.175, .016, .5), (.19, .006, .38), (.034, .04), (.05, .052), (.044, .046), (.038, .04),
    HIDE, HIDE, GLOVE, cuff=(.046, .048), hand=.95)
mirror_limbs(K)

relaxed_pose(K, head=(3, -3, -8), arm_out=12, elbow=(16, 28))
K.face_yaw = 60
K.finish(render=not os.environ.get('S_NORENDER'))
