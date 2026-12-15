# Treasure mimic: a wooden treasure chest that is a monster, a plank box bound with iron bands and corner caps, a
# round-topped lid (its own part, pivot on the back hinge) gaping open, jagged teeth along the box rim and the lid
# rim, a dark mouth inside with a long lolling tongue hanging over the front, two glowing eyes under the lid.
# Faces -Y. Not the treasure chest prop: this one has teeth, a tongue and eyes.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('treasure_mimic', 'enemy', tex=(128, 128), budget=(300, 900))
WOOD, IRON, MOUTH, TONGUE, TOOTH = '#8a5a32', '#4a4c50', '#2a0e12', '#c84a5a', '#ece6d4'
X, Yd, Hb = .4, .27, .38
planks = Sheet(grad=.25, noise=.1).line(0, .33, 1, .33, -.35, 1).line(0, .66, 1, .66, -.35, 1)
b = P.part('box', 'planks', WOOD, pivot=(0, 0, Hb / 2), island=(50, 30))
pbox(b, (-X, -Yd, 0), (X, Yd, Hb), skip='t')
quad(b, [(-X, -Yd, .001), (X, -Yd, .001), (X, Yd, .001), (-X, Yd, .001)][::-1])
ir = P.part('bands', Sheet(grad=.3, noise=.08).grid(0, .2, 1, .8, 6, 1, .25, .2, .4), IRON, parent='box', pivot=(0, 0, Hb / 2), island=(30, 12))
for x in (-X * .6, X * .6):
    pbox(ir, (x - .035, -Yd - .012, -.0), (x + .035, Yd + .012, Hb + .005), skip='')
mo = P.part('mouth', Sheet(grad=.4, noise=.1).ell(.2, .2, .8, .8, -.2), MOUTH, parent='box', pivot=(0, 0, Hb), island=(24, 18))
quad(mo, [(-X + .02, -Yd + .02, Hb - .03), (X - .02, -Yd + .02, Hb - .03), (X - .02, Yd - .02, Hb - .03), (-X + .02, Yd - .02, Hb - .03)])
H = Vector((0, Yd, Hb))
ld = P.part('lid', 'planks', WOOD, parent='box', pivot=H, island=(50, 30))
R = Yd
arc = lambda x: [Vector((x, -math.cos(a) * R, Hb + math.sin(a) * R * .8)) for a in [math.radians(t) for t in range(0, 181, 15)]]
skin(ld, [arc(-X), arc(X)], FULL, closed=False)
flat(ld, arc(X)[::-1], FULL); flat(ld, arc(-X), FULL)
li = P.part('lid_inside', Sheet(grad=.4, noise=.1), MOUTH, parent='lid', pivot=H, island=(24, 18))
skin(li, [[q + Vector((0, 0, -.005)) for q in arc(X - .01)], [q + Vector((0, 0, -.005)) for q in arc(-X + .01)]], FULL, closed=False)
quad(li, [(-X + .01, -R, Hb), (-X + .01, R, Hb), (X - .01, R, Hb), (X - .01, -R, Hb)])
lb = P.part('lid_bands', Sheet(grad=.3, noise=.08).grid(0, .2, 1, .8, 6, 1, .25, .2, .4), IRON, parent='lid', pivot=H, island=(30, 12))
for x in (-X * .6, X * .6):
    ring = [q * 1.0 for q in arc(x)]; skin(lb, [[q + Vector((-.035, 0, 0)) + (q - Vector((x, 0, Hb))) * .05 for q in ring], [q + Vector((.035, 0, 0)) + (q - Vector((x, 0, Hb))) * .05 for q in ring]], FULL, closed=False)
for nm, par, z, dz in (('teeth', 'box', Hb, 1), ('teeth_lid', 'lid', Hb, -1)):
    t = P.part(nm, 'bone', TOOTH, parent=par, pivot=H, island=(10, 8), cracks=0, share=('teeth' if nm == 'teeth_lid' else None)); P.tints[nm] = TOOTH
    for k in range(11):
        x = -X + .05 + k * (2 * X - .1) / 10; L = .09 if k % 2 else .06
        tube(t, [((x, -Yd + .02, z), .025, .02), ((x, -Yd + .02, z + dz * L), 0)], n=3)
    for sg in (-1, 1):
        for y in (-.14, -.04, .06, .15):
            tube(t, [((sg * (X - .02), y, z), .02), ((sg * (X - .02), y, z + dz * .06), 0)], n=3)
eyes(P, 'lid', [(sg * .12, -Yd + .04, Hb + .1) for sg in (-1, 1)], .035, normal=(0, -1, -.3), tint='#ffd030', n=6, ry=.025)
P.K.pose_part('lid', -35)
tg = P.part('tongue', Sheet(grad=.3, noise=.1).line(.5, 0, .5, 1, -.25, 1), TONGUE, parent='box', pivot=(0, 0, Hb - .02), island=(16, 30))
tube(tg, [((0, .05, Hb - .02), .1, .025), ((0, -.2, Hb + .01), .11, .03), ((0, -.34, Hb - .05), .1, .025), ((0, -.37, Hb - .2), .08, .02), ((0, -.34, Hb - .28), 0)], n=8, up=(0, 0, 1))
P.finish(describe='treasure mimic, wooden treasure chest monster, plank box with iron bands, round-topped hinged lid gaping open, jagged teeth along both rims, dark mouth with a long tongue hanging over the front, two glowing eyes under the lid',
         tags=['mimic', 'treasure mimic', 'chest', 'treasure chest', 'trap', 'box', 'dungeon', 'castle', 'cave', 'fantasy', 'monster', 'enemy'], solid=[.8, .6, .6],
         made_for='dungeon and castle levels: a chest that bites', rig='rigid_parts', offcentre=True)
