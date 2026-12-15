# Zombie: a gaunt shambling humanoid, grey-green skin, sunken glowing eyes under a heavy brow, a slack lower jaw
# hanging open, ragged ears, a torn shirt with a jagged hem, torn-off sleeves, ripped trousers, bare feet, arms
# reaching forward, head lolling to one side. humanoid() parts with origins at the joints.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('zombie', 'enemy', tex=(256, 128), budget=(700, 1000))
SKIN, SHIRT, PANTS = '#8aa080', '#7a6a8a', '#4a4a3e'
shirt = Sheet(grad=.2, noise=.14).ell(.08, .5, .2, .62, -.25).ell(.3, .3, .4, .4, -.25).line(.25, .2, .25, .95, -.2, 1).ell(.62, .4, .74, .55, -.25)   # holes and stains
pants = Sheet(grad=.2, noise=.14).ell(.3, .2, .6, .35, -.2).rect(0, 0, 1, .08, -.2)
skin_m = Sheet(grad=.25, noise=.16, round_=.3).ell(.3, .4, .5, .55, -.15).ell(.6, .2, .75, .3, -.12)
d = P.humanoid(dict(skin=SKIN, torso=SHIRT, uparm=SHIRT, hips=PANTS, thigh=PANTS, shin=PANTS),
               dict(skin=skin_m, torso=shirt, uparm=shirt, hips=pants, thigh=pants, shin=pants),
               hunch=.05, chestr=(.17, .1), waistr=(.12, .085), arm=(.045, .036, .03), leg=(.075, .055, .04), calf=.05, limb_n=6)
NT = d['neck_top']; Y = -d['hunch'] * 1.4
h = P.part('head', Sheet(grad=.3, noise=.14, round_=.3).ell(.12, .45, .4, .62, -.18), SKIN, pivot=(0, Y, NT), parent='neck', island=(50, 40))
ball(h, (0, Y + .01, NT + .14), .1, .115, .12, n=9, rows=6)                                                     # skull
tube(h, [((0, Y - .03, NT + .06), .07, .05), ((0, Y - .1, NT + .08), .062, .04)], n=6, up=(0, 0, 1), cap1=FULL)  # cheekbones and upper teeth
beam(h, (-.075, Y - .092, NT + .178), (.075, Y - .092, NT + .178), .022, .022)                                         # heavy brow
tube(h, [((0, Y - .11, NT + .155), .016, .02), ((0, Y - .135, NT + .115), .014, .012), ((0, Y - .13, NT + .1), 0)], n=4, up=(0, 0, 1))   # nose
ea = P.part('ears', Sheet(grad=.2, noise=.12), SKIN, pivot=(0, Y, NT), parent='head', island=(10, 8))
for sg in (-1, 1): ball(ea, (sg * .105, Y + .01, NT + .13), .012, .03, .04, n=5, rows=2)
sk = P.part('sockets', Sheet(grad=.3, noise=.04), '#1e2018', pivot=(0, Y, NT), parent='head', island=(8, 8), edge=0)
for sg in (-1, 1): disc(sk, (sg * .042, -.104 + Y, NT + .145), .036, (sg * .35, -1, .05), n=6, ry=.03)
eyes(P, 'head', [(sg * .042, -.108 + Y, NT + .143) for sg in (-1, 1)], .017, normal=(.35, -1, .05), tint='#d8ff60', n=5)
j = P.part('jaw', Sheet(grad=.2, noise=.1).grid(.2, .6, .8, .95, 5, 1, -.3, .3, 1), SKIN, pivot=(0, Y - .02, NT + .05), parent='head', island=(20, 12))
tube(j, [((0, Y - .01, NT + .045), .065, .025), ((0, Y - .08, NT + .03), .058, .025), ((0, Y - .1, NT + .04), .045, .02)], n=8, up=(0, 0, 1), cap1=FULL)
P.K.pose_part('jaw', 22)
# rags: a torn shirt hem hanging below the waist and torn sleeve ends, all jagged points
rg = P.part('rags', Sheet(grad=.3, noise=.14), SHIRT, pivot=(0, 0, d['waist']), parent='torso', island=(40, 12))
W0 = d['waist'] - .06
hem = hring((0, -.005, W0 + .07), .15, .105, 14)
low = [Vector((q.x * 1.07, q.y * 1.1, W0 - (.1 if k % 2 else .02) - (.04 if k % 4 == 1 else 0))) for k, q in enumerate(hring((0, -.005, W0), .15, .105, 14))]
skin(rg, [low, hem], FULL)
K = P.K   # reaching forward, head lolling, a dragging step
K.pose_part('torso', 8); K.pose_part('head', 10, 12, 8)
for s_, k in (('_L', 1), ('_R', -1)):
    K.pose_part('uparm' + s_, -80 + 4 * k); K.pose_part('forearm' + s_, -8 - 4 * k)
K.pose_part('thigh_L', -12); K.pose_part('shin_L', 14); K.pose_part('thigh_R', 10); K.pose_part('shin_R', 6)
P.finish(describe='zombie, gaunt shambling humanoid, sunken glowing eyes under a heavy brow, slack jaw hanging open, torn shirt with a jagged hem, torn-off sleeves, ripped trousers, bare feet, arms reaching forward, lolling head',
         tags=['zombie', 'undead', 'ghoul', 'walker', 'humanoid', 'horror', 'graveyard', 'night', 'monster', 'enemy'], solid=[.6, 1.7, .5],
         made_for='any level: a slow shambling horror enemy', rig='humanoid', offcentre=True)
