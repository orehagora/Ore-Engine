# Orc brute: a huge hunched humanoid, massive chest and shoulders over a thick waist, long heavy arms ending in big
# fists, short bowed legs; a small head sunk forward with a heavy brow, small glowing eyes, a flat nose and a jutting
# underbite jaw with two big tusks pointing up; short pointed ears, a spiked iron pad on each shoulder, a wide belt
# with a hide loincloth and a crude cleaver held forward. humanoid() parts with origins at the joints.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
import _common as CR
P = RProp('orc_brute', 'enemy', tex=(256, 128), budget=(700, 1000))
SKIN, IRON, HIDE = '#5e7a40', '#5a5c62', '#6a4a2a'
torso = Sheet(grad=.2, noise=.14).ell(.04, .5, .24, .78, .1).ell(.26, .5, .46, .78, .1).line(.25, .2, .25, .85, -.25, 1.5).rect(.72, .05, .78, .95, -.18)
for v in (.3, .4): torso.line(.15, v, .35, v, -.2, 1)
d = P.humanoid(dict(skin=SKIN), dict(skin=Sheet(grad=.25, noise=.14, round_=.35), torso=torso),
               hunch=.12, pelvis=(.21, .14), waistr=(.21, .15), chestr=(.27, .17), shr=(.31, .16), shx=.32, neckr=.085,
               arm=(.085, .075, .062), elbow=(.4, 1.1), wrist=(.44, .84), hand=(.15, .075, .045),
               leg=(.11, .09, .07), calf=.085, hipx=.12, knee=(.14, .47), ankle=(.14, .09), foot=(.3, .085, .07), limb_n=6)
NT = d['neck_top']; Y = -d['hunch'] * 1.4 - .04
h = P.part('head', Sheet(grad=.3, noise=.14, round_=.3).ell(.15, .5, .35, .65, -.12), SKIN, pivot=(0, Y, NT - .04), parent='neck', island=(44, 36))
ball(h, (0, Y + .01, NT + .1), .12, .125, .12, n=8, rows=5)
beam(h, (-.1, Y - .1, NT + .14), (.1, Y - .1, NT + .14), .045, .04)                                            # heavy brow
tube(h, [((0, Y - .105, NT + .12), .03, .02), ((0, Y - .135, NT + .09), .04, .026), ((0, Y - .13, NT + .075), 0)], n=4, up=(0, 0, 1))   # flat nose
ea = P.part('ears', Sheet(grad=.2, noise=.12), SKIN, pivot=(0, Y, NT), parent='head', island=(14, 8))
for sg in (-1, 1): tube(ea, [((sg * .11, Y + .02, NT + .11), .018, .04), ((sg * .19, Y + .06, NT + .16), 0)], n=4, up=(0, -1, 0), phase=0)
eyes(P, 'head', [(sg * .048, Y - .112, NT + .112) for sg in (-1, 1)], .02, normal=(.35, -1, .1), tint='#ff3020', n=5)
j = P.part('jaw', Sheet(grad=.2, noise=.12).rect(.1, .7, .9, .95, -.3), SKIN, pivot=(0, Y - .02, NT + .03), parent='head', island=(24, 16))
tube(j, [((0, Y + .0, NT + .03), .1, .05), ((0, Y - .1, NT + .03), .1, .05), ((0, Y - .15, NT + .045), .085, .04)], n=6, up=(0, 0, 1), cap1=FULL)   # jutting underbite
tk = P.part('tusks', 'bone', '#ece2c4', pivot=(0, Y - .02, NT + .03), parent='jaw', island=(10, 10), cracks=0)
for sg in (-1, 1): tube(tk, [((sg * .06, Y - .15, NT + .06), .02, .02), ((sg * .07, Y - .165, NT + .12), .012, .012), ((sg * .06, Y - .15, NT + .155), 0)], n=4)
CR.shoulder_pad(P.K, d, IRON, k=.95); P.K.mirror('pad_L', 'pad_R')
P.adopt('pad_L', IRON, 'metal'); P.tints['pad_R'] = IRON
sp = P.part('spikes', 'metal', '#c8ccd2', parent='torso', pivot=(0, 0, d['sh']), island=(12, 8), streak=.1)
for sg in (-1, 1):
    for dx, dz in ((0, .1), (.08, .04)):
        b0 = Vector((sg * (d['shx'] + .02 + dx), -d['hunch'], d['sh'] + dz - .03)); tube(sp, [(b0, .026), (b0 + Vector((sg * (.03 + dx), 0, .11)), 0)], n=4)
bl = P.part('belt', Sheet(grad=.2, noise=.1).rect(.42, .1, .58, .9, .3).outline(.42, .1, .58, .9, -.3, 1), '#3a2a20', parent='hips', pivot=(0, 0, d['waist']), island=(40, 8))
lathe(bl, [(d['waist'] - .06, .225, .165), (d['waist'] + .03, .225, .165)], n=8, c=(0, 0))
lc = CR.loincloth(P.K, d, HIDE, drop=.3); P.adopt('loincloth', HIDE, 'hide')
# cleaver: a haft in the right fist and a broad chipped blade, pointing forward
wx, wz = d['wrist']; hl = d['hand'][0]; F = Vector((-wx, -.03 - d['hunch'], wz - hl * .55))
ax = P.part('axe', 'metal', '#9aa0a8', pivot=(-wx, -d['hunch'], wz), parent='hand_R', island=(30, 24), streak=.35)
hf = P.part('haft', 'bark', '#6a4428', pivot=(-wx, -d['hunch'], wz), parent='hand_R', island=(8, 30), round_=.3)
dr = Vector((0, -1, .45)).normalized()
tube(hf, [(F - dr * .12, .03), (F + dr * .6, .03)], n=5, cap0=FULL, cap1=FULL)
up = Vector((0, .42, 1)).normalized(); b0 = F + dr * .36; b1 = F + dr * .62
slab(ax, [b0 + up * .03, b1 + up * .03, b1 + up * .3 + dr * .04, b0 + up * .36 - dr * .02, b0 + up * .2 - dr * .05], (.03, 0, 0))
P.K.pose_part('torso', 10); P.K.pose_part('head', -10)
for s_ in ('_L', '_R'): P.K.pose_part('thigh' + s_, -8, 8 if s_ == '_L' else -8); P.K.pose_part('shin' + s_, 12)
P.scale(1.25)
P.finish(describe='orc brute, huge hunched humanoid with a massive chest and shoulders, long heavy arms with big fists, short legs, small head with a heavy brow, glowing eyes and a jutting underbite with two big tusks, spiked iron shoulder pads, wide belt and hide loincloth, crude cleaver',
         tags=['orc', 'brute', 'ogre', 'troll', 'humanoid', 'tusks', 'axe', 'cleaver', 'fantasy', 'monster', 'enemy', 'boss'], solid=[1.0, 2.0, .7],
         made_for='any level: a big slow heavy-hitting enemy or boss', rig='humanoid', offcentre=True)
