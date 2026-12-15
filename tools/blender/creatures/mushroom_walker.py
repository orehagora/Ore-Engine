# Mushroom walker (repainted 30 Nov 2026 so it no longer reads as another game's spotted enemy): a wide flat cap with a
# rolled rim and NO spots, a frilled ring of pale gills hanging under it, a stout bark stalk body with ONE big glowing
# lantern eye under the brim beneath a single heavy brow and a dark frowning mouth, two stubby arms and two short legs
# with round flat feet. Same rig and parts as before (arms and legs pivot at their joints; faces -Y); the spots part
# is gone. Default tints: slate-blue cap, pale gills, bark-grey stalk.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('mushroom_walker', 'enemy', tex=(128, 64), budget=(300, 600))
CAP, STEM = '#4a6280', '#8a8378'
bark = Sheet(grad=.2, noise=.12, round_=.35)
for u, v0, v1 in ((.06, 0, .8), (.17, .2, 1), (.31, 0, .65), (.43, .3, 1), (.58, 0, .9), (.71, .15, 1), (.86, 0, .7), (.95, .35, 1)):
    bark.line(u, v0, u + .015, v1, -.3, 1)   # bark grooves running up the stalk at uneven spacing (no crossing lines)
b = P.part('body', bark, STEM, island=(44, 30))
lathe(b, [(.12, .16), (.18, .2), (.32, .22), (.46, .2), (.56, .17)], n=10, cap0=FULL)
# cap: a low dome at even angles over a rolled rim, the underside closed by the gills part
c = P.part('cap', Sheet(grad=0, noise=.1, round_=0).rect(0, 0, 1, .12, -.2), CAP, island=(56, 36))
cz = .55; R = .4
rings = [hring((0, 0, cz - .02), R * .86, None, 12), hring((0, 0, cz + .03), R, None, 12)]
for a in (18, 38, 58, 76):
    t = math.radians(a); rings.append(hring((0, 0, cz + .03 + .19 * math.sin(t)), R * math.cos(t), None, 12))
rings.append([Vector((0, 0, cz + .22))]); skin(c, rings)
gl = P.part('gills', Sheet(grad=0, noise=.06).grid(0, 0, 1, 1, 18, 1, -.22, .45, 1), '#e0d6bc', parent='cap', island=(30, 10))
skin(gl, [rings[0], hring((0, 0, cz - .005), .2, None, 12)])
frill = hring((0, 0, cz - .02), R * .84, None, 12)   # the frill: a short skirt hanging from the gill ring, wavy at its hem
for k, v in enumerate(frill): v.z -= (.075, .045)[k % 2]
skin(gl, [rings[0], frill])
# face on the front of the stem: one lantern eye in a dark socket, one heavy brow, the frowning mouth
fc = P.part('face', Sheet(grad=.2, noise=.04), '#1e1a1a', parent='body', island=(10, 10), edge=0)
disc(fc, (0, -.208, .375), .078, (0, -1, 0), n=8, ry=.066)   # below the hanging frill (its hem is at .455-.485)
quad(fc, [(-.12, -.202, .44), (0, -.214, .425), (0, -.212, .452), (-.11, -.2, .462)])
quad(fc, [(0, -.214, .425), (.12, -.202, .44), (.11, -.2, .462), (0, -.212, .452)])
disc(fc, (0, -.214, .26), .07, (0, -1, -.1), n=6, ry=.03, phase=0)                                                      # wide frowning mouth
eyes(P, 'body', [(0, -.22, .375)], .052, normal=(0, -1, 0), tint='#ffb838', n=8, ry=.045)
a = P.part('arm_L', Sheet(grad=.2, noise=.1, round_=.4), STEM, pivot=(.19, 0, .4), parent='body', island=(14, 16))
tube(a, [((.18, 0, .41), .05, .05), ((.27, -.04, .33), .045, .045), ((.31, -.07, .25), .05, .05), ((.315, -.08, .2), 0)], n=6, cap0=FULL)
P.mirror('arm_L', 'arm_R')
l = P.part('leg_L', Sheet(grad=.2, noise=.1, round_=.4).rect(0, 0, 1, .25, -.15), STEM, pivot=(.09, 0, .13), parent='body', island=(16, 16))
tube(l, [((.09, 0, .15), .06, .06), ((.1, -.01, .06), .055, .055), ((.1, -.03, .02), .09, .1), ((.1, -.035, 0), .085, .095)], n=7, cap1=FULL)
P.mirror('leg_L', 'leg_R')
P.finish(describe='mushroom walker, a wide flat cap with a rolled rim and a smooth unspotted top, a frilled ring of gills hanging under the brim, a stout bark-textured stalk body with one big glowing lantern eye under the brim, a single heavy brow and a frowning mouth, stubby arms, short legs with round flat feet',
         tags=['mushroom', 'fungus', 'walker', 'lantern', 'one eye', 'cyclops', 'forest', 'swamp', 'cave', 'monster', 'enemy'], solid=[.8, .85, .8],
         made_for='any level: a slow forest or cave enemy', rig='rigid_parts')
_f = os.path.join(ROOT, 'assets', 'enemies', 'mushroom_walker', 'mushroom_walker.json')   # keep its animation category (motion-sound-voice.md)
_d = json.load(open(_f)); _d['anim'] = 'blob'; json.dump(_d, open(_f, 'w'), indent=1)
