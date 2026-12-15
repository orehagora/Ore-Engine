# Skeleton warrior: thin bone limbs with knobbly joints, a ribcage torso over a bare spine, a big skull with deep dark
# eye sockets and glowing pupils, a nose hole and a hinged lower jaw with a row of teeth, a notched short sword held
# forward in the right fist and a round wooden shield with an iron rim and boss strapped to the left forearm.
# humanoid() parts with origins at the joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('skeleton_warrior', 'enemy', tex=(256, 128), budget=(700, 1000))
BONE = '#e4dac2'
ribs = Sheet(grad=.2, noise=.1).rect(0, 0, 1, 1, -.32)
for i in range(5):   # front half (u 0..0.5): ribs curving down from the breastbone; back half: the spine
    v = .78 - i * .13; ribs.poly([(.03, v - .04), (.22, v + .02), (.22, v + .07), (.03, v + .01)], .3).poly([(.47, v - .04), (.28, v + .02), (.28, v + .07), (.47, v + .01)], .3)
ribs.rect(.22, .25, .28, .92, .32).rect(.72, 0, .78, 1, .25)
for i in range(7): ribs.rect(.70, .06 + i * .13, .80, .1 + i * .13, .35)
pel = Sheet(grad=.2, noise=.1).rect(0, 0, 1, 1, -.3).ell(.04, .25, .23, .95, .32).ell(.27, .25, .46, .95, .32).ell(.54, .3, .96, .9, .3)
bone = 'bone'
d = P.humanoid(dict(skin=BONE), dict(torso=ribs, hips=pel, skin=bone),
               pelvis=(.15, .09), waistr=(.06, .05), chestr=(.18, .11), shr=(.19, .1), neckr=.035, arm=(.032, .026, .022), hand=(.1, .04, .016),
               leg=(.045, .034, .026), calf=.033, foot=(.23, .045, .04), limb_n=6, sh=1.44)
NT = d['neck_top']
h = P.part('head', Sheet(grad=.3, noise=.1, round_=.3).ell(.12, .05, .38, .35, -.2), BONE, pivot=(0, 0, NT), parent='neck', island=(40, 30))
ball(h, (0, .01, NT + .155), .115, .128, .118, n=9, rows=5)                                                  # cranium
tube(h, [((0, -.02, NT + .07), .085, .06), ((0, -.09, NT + .08), .075, .05), ((0, -.115, NT + .085), .06, .04)], n=6, up=(0, 0, 1), cap1=FULL)   # cheeks and upper teeth
dk = P.part('sockets', Sheet(grad=.3, noise=.04), '#1a1416', parent='head', pivot=(0, 0, NT), island=(10, 10), edge=0)
for sg in (-1, 1): disc(dk, (sg * .045, -.108, NT + .155), .036, (sg * .3, -1, .1), n=6, ry=.032)
tri(dk, [(-.014, -.12, NT + .1), (.014, -.12, NT + .1), (0, -.123, NT + .128)])
eyes(P, 'head', [(sg * .045, -.112, NT + .152) for sg in (-1, 1)], .014, normal=(.3, -1, .1), tint='#ff4020', n=5)
j = P.part('jaw', Sheet(grad=.2, noise=.08).grid(.1, .55, .9, .95, 6, 1, -.3, .25, 1), BONE, pivot=(0, .0, NT + .05), parent='head', island=(20, 14))
tube(j, [((0, .0, NT + .045), .075, .025), ((0, -.07, NT + .03), .065, .025), ((0, -.112, NT + .04), .05, .022)], n=6, up=(0, 0, 1), cap1=FULL)
P.K.pose_part('jaw', 8)
# sword: grip in the right fist, crossguard, a straight blade pointing forward with a notch near the tip
wx, wz = d['wrist']; HZ = wz - d['hand'][0] * .55; x = -wx - .005
sw = P.part('sword', 'metal', '#b8bec6', pivot=(-wx, -.01, wz), parent='hand_R', island=(50, 12), streak=.3)
beam(sw, (x, .07, HZ), (x, -.04, HZ), .028, .028, (0, 0, .15, 1))
beam(sw, (x - .1, -.05, HZ), (x + .1, -.05, HZ), .03, .03, (.15, 0, .3, 1))
bl = [(x, -.06, HZ - .03), (x, -.6, HZ - .026), (x, -.66, HZ - .01), (x, -.72, HZ + .005), (x, -.66, HZ + .028), (x, -.6, HZ + .018), (x, -.55, HZ + .03), (x, -.06, HZ + .03)]
slab(sw, [(q[0] - .006, q[1], q[2]) for q in bl], (.012, 0, 0), (.3, 0, 1, 1))
# shield: a round plate facing out from the left forearm, iron rim and boss
ex, ez = d['elbow']; cx, cz = ex + (wx - ex) * .5 + .07, ez + (wz - ez) * .5 + .02
shd = P.part('shield', boards(Sheet(grad=.3, noise=.14, streak=.25), 0, 0, 1, 1, 4), '#7a5634', pivot=(ex, 0, ez), parent='forearm_L', island=(40, 40))
rim = [Vector((cx, -.22 * math.sin(2 * math.pi * k / 10), cz + .22 * math.cos(2 * math.pi * k / 10))) for k in range(10)]
slab(shd, rim, (.03, 0, 0), FULL)
rm = P.part('shield_rim', 'metal', '#5a5e66', pivot=(ex, 0, ez), parent='forearm_L', island=(30, 10), rivets=6)
skin(rm, [[q + Vector((.033, 0, 0)) for q in rim], [Vector((cx + .035, (q.y) * .82, cz + (q.z - cz) * .82)) for q in rim]])
tube(rm, [((cx + .033, 0, cz), .055, .055), ((cx + .06, 0, cz), .035, .035), ((cx + .075, 0, cz), 0)], n=6)
P.finish(describe='skeleton warrior, thin bone limbs with knobbly joints, ribcage torso over a bare spine, big skull with deep dark eye sockets and glowing pupils, hinged jaw with teeth, short sword held forward, round wooden shield with iron rim and boss',
         tags=['skeleton', 'undead', 'bones', 'warrior', 'soldier', 'sword', 'shield', 'graveyard', 'dungeon', 'monster', 'enemy'], solid=[.6, 1.75, .5],
         made_for='any level: a dungeon or graveyard soldier', rig='humanoid', offcentre=True)   # the sword reaches forward
