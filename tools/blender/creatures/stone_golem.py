# BOSS stone golem (about 3 m): a hulking figure of rough-cut stone, a massive barrel chest and broad shoulders each
# topped with a jagged boulder, a small blocky head sunk low between them under a heavy brow with two glowing eye
# slits, glowing rune cracks across the chest, very long thick arms ending in huge block fists that hang near the
# knees, short pillar legs on wide flat feet. humanoid() parts unposed, origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('stone_golem', 'enemy', tex=(256, 256), budget=(600, 1500))
STONE, ROCK, GLOW = '#8a8478', '#6e6a62', '#ff9a2a'
d = P.humanoid(dict(skin=STONE, hips=ROCK, hand=ROCK, foot=ROCK), dict(skin='facets', torso='facets'),
               crotch=.62, waist=.86, chest=1.12, sh=1.32, neck_top=1.38, chestr=(.34, .23), shr=(.4, .2), waistr=(.24, .17), pelvis=(.25, .17), shx=.42,
               neckr=.09, arm=(.11, .1, .095), elbow=(.5, .95), wrist=(.55, .5), hand=(.2, .13, .09), hipx=.15, leg=(.14, .13, .12), calf=.13,
               knee=(.16, .34), ankle=(.17, .1), foot=(.34, .14, .1), hunch=.1, limb_n=6, sq=.7, limb_sq=.6, torso_n=8)
NT = d['neck_top']; Y = -.16
h = P.part('head', Sheet(grad=.3, noise=.12).rect(0, .62, 1, .72, -.25), STONE, pivot=(0, Y, NT), parent='neck', island=(40, 36))
lathe(h, [(NT - .06, .12, .12), (NT + .05, .15, .14), (NT + .16, .14, .13), (NT + .21, .09, .09)], n=8, c=(0, Y - .04), sq=.45, cap0=FULL, cap1=FULL, mul=[1, 1.05, .95, 1, 1.05, .95, 1, 1.04])
beam(h, (-.16, Y - .17, NT + .12), (.16, Y - .17, NT + .12), .07, .06)   # heavy brow
eyes(P, 'head', [(sg * .065, Y - .19, NT + .07) for sg in (-1, 1)], .05, normal=(.2, -1, 0), tint=GLOW, n=4, ry=.02)
# boulders on the shoulders
pd = P.part('boulder_L', 'facets', ROCK, pivot=(d['shx'], d['y'] - d['hunch'], d['sh'] - .03), parent='uparm_L', island=(36, 30))
blob(pd, (d['shx'] + .03, -d['hunch'], d['sh'] + .04), .2, .19, .14, n=7, rows=2, seed=5, jit=.22, flat_bottom=.5)
P.mirror('boulder_L', 'boulder_R', 'uparm_R')
# glowing rune cracks across the chest, a few cm proud of the stone
ru = P.part('glow_runes', Sheet(grad=.1, noise=.05).line(0, .5, 1, .5, .3, 2), GLOW, parent='torso', pivot=(0, 0, d['chest']), island=(16, 8), edge=0)
yf = -d['hunch'] * .5 - .01 - d['chestr'][1] - .035; zc = d['chest']
for (x0, z0), (x1, z1) in (((-.02, zc + .16), (.04, zc + .02)), ((.04, zc + .02), (-.03, zc - .14)), ((.04, zc + .02), (.17, zc - .04)), ((-.02, zc + .06), (-.16, zc + .12))):
    a = Vector((x0, yf, z0)); b_ = Vector((x1, yf, z1)); n_ = (b_ - a).cross(Vector((0, 1, 0))).normalized() * .014
    quad(ru, [a - n_, b_ - n_, b_ + n_, a + n_])
P.scale(1.85); shift(P, (0, .18, 0))
P.finish(describe='stone golem boss, hulking giant of rough-cut stone with a massive barrel chest, a jagged boulder on each shoulder, small blocky head sunk low under a heavy brow with glowing eye slits, glowing rune cracks on the chest, long thick arms with huge block fists, short pillar legs on wide flat feet',
         tags=['golem', 'stone golem', 'boss', 'giant', 'rock', 'stone', 'elemental', 'construct', 'humanoid', 'cave', 'ruins', 'mountain', 'dungeon', 'fantasy', 'monster', 'enemy'],
         solid=[1.4, 2.9, .9], made_for='cave, ruin and mountain levels: a slow heavy boss', rig='humanoid')
