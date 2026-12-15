# Fire sprite: a small floating spirit of living flame, a round glowing body drawn up into a crown of curling flame
# tongues, a brighter inner core, two dark hollow eyes and a jagged dark mouth, two wispy flame arms, a flame tail
# trailing below in place of legs and three ember sparks orbiting it. Every flame part glows. Floats off the ground.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('fire_sprite', 'enemy', tex=(128, 128), budget=(300, 900))
FIRE, CORE, DARK = '#ff6a1a', '#ffd23a', '#2a0c06'
Z = .6
b = P.part('glow_body', Sheet(grad=-.3, noise=.1).line(.2, 0, .3, 1, .15, 2).line(.6, 0, .7, 1, .15, 2), FIRE, pivot=(0, 0, Z), island=(56, 44))
ball(b, (0, 0, Z), .24, .22, .22, n=10, rows=3, a0=-90, a1=0)
rnd = random.Random(3)
lathe(b, [(Z, .24, .22), (Z + .14, .21, .2), (Z + .3, .15, .14), (Z + .46, .08, .08), (Z + .58, .025, .025)], n=10, mul=lambda j: [1 + rnd.uniform(-.18, .18) for _ in range(10)] if j else None)
cr = P.part('glow_crown', Sheet(grad=.3, noise=.1).line(.5, 0, .5, 1, .2, 2), CORE, parent='glow_body', pivot=(0, 0, Z + .2), island=(30, 30))
for k in range(7):   # curling flame tongues round the top
    a = 2 * math.pi * k / 7; c, s_ = math.cos(a), math.sin(a); r = .13 if k % 2 else .08; hgt = .3 if k % 2 else .42
    p0 = Vector((c * r * 1.3, s_ * r * 1.3, Z + .12 + (.1 if k % 2 else .18))); tw = Vector((-s_, c, 0)) * .05
    tube(cr, [(p0, .055, .045), (p0 + Vector((c * .05, s_ * .05, hgt * .5)) + tw, .04, .032), (p0 + Vector((c * .02, s_ * .02, hgt * .85)) - tw, .02, .016), (p0 + Vector((-c * .04, -s_ * .04, hgt)), 0)], n=4)
tube(cr, [((0, 0, Z + .4), .06), ((0, .03, Z + .62), .035), ((.04, 0, Z + .82), 0)], n=5)
ey = P.part('eyes', Sheet(grad=.1, noise=.04), DARK, parent='glow_body', pivot=(0, -.2, Z + .06), island=(10, 8), edge=0)
for sg in (-1, 1):
    ey.face([Vector((sg * .035, -.215, Z + .03)), Vector((sg * .1, -.19, Z + .055)), Vector((sg * .085, -.2, Z + .11)), Vector((sg * .04, -.215, Z + .095))][::sg])
ey.face([Vector((-.07, -.225, Z - .04)), Vector((-.03, -.23, Z - .06)), Vector((0, -.232, Z - .04)), Vector((.03, -.23, Z - .06)), Vector((.07, -.225, Z - .04)), Vector((0, -.228, Z - .1))])
for nm, sg in (('glow_arm_L', 1), ('glow_arm_R', -1)):
    a = P.part(nm, Sheet(grad=.3, noise=.1).line(.5, 0, .5, 1, .15, 2), FIRE, parent='glow_body', pivot=(sg * .2, 0, Z), island=(14, 24), share=('glow_arm_L' if sg < 0 else None))
    if sg < 0: P.tints[nm] = FIRE
    tube(a, [((sg * .19, 0, Z + .02), .06, .05), ((sg * .3, -.04, Z - .02), .045, .04), ((sg * .4, -.07, Z + .06), .03), ((sg * .44, -.06, Z + .16), 0)], n=5)
tl = P.part('glow_tail', Sheet(grad=.4, noise=.1).line(.5, 0, .5, 1, .15, 2), FIRE, parent='glow_body', pivot=(0, 0, Z - .18), island=(16, 30))
tube(tl, [((0, 0, Z - .17), .14, .12), ((.03, .04, Z - .3), .09, .08), ((-.02, .08, Z - .44), .05), ((.03, .1, Z - .56), 0)], n=6, up=(0, -1, 0))
em = P.part('glow_embers', Sheet(grad=.2, noise=.04).ell(.2, .2, .8, .8, .3), CORE, parent='glow_body', pivot=(0, 0, Z), island=(10, 10), edge=0)
for k, (x, y, z) in enumerate(((.36, .12, Z + .3), (-.34, .18, Z + .1), (.12, -.3, Z - .25))):
    ball(em, (x, y, z), .035, n=5, rows=2)
shift(P, (0, .06, 0))
P.finish(describe='fire sprite, small floating spirit of living flame, round glowing body drawn up into a crown of curling flame tongues, dark hollow eyes and a jagged mouth, two wispy flame arms, flame tail trailing below, ember sparks orbiting',
         tags=['fire sprite', 'fire', 'flame', 'spirit', 'elemental', 'wisp', 'imp', 'floating', 'glowing', 'magic', 'volcano', 'lava', 'dungeon', 'fantasy', 'monster', 'enemy'], solid=[.6, 1.0, .5],
         made_for='volcano, lava and dungeon levels: a darting fire caster', rig='rigid_parts')
