# Ice elemental: a floating figure of jagged ice crystal, a broad faceted chest tapering to a point below with loose
# shards hovering under it, a glowing crystal core set in the chest, tall shard spikes on the shoulders, an angular
# pointed crystal head with two glowing eyes, heavy arms of stacked shards ending in spiked crystal fists.
# Every polygon is painted by the way it faces (lit facets). Faces -Y; head and arms pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('ice_elemental', 'enemy', tex=(128, 128), budget=(300, 900))
ICE = '#9ad6f0'
rnd = random.Random(7)
C = (0, 0, 1.0)
b = P.part('body', 'ramp', ICE, pivot=(0, 0, 1.0), island=(50, 30), base='crystal', lo=-.3, hi=.35)
lskin(b, [[Vector((0, .02, .32))], jring((0, 0, .62), .17, .14, 9, rnd, .25, .03), jring((0, 0, .95), .3, .22, 9, rnd, .2, .04),
          jring((0, 0, 1.22), .38, .25, 9, rnd, .18, .03), jring((0, 0, 1.36), .2, .15, 9, rnd, .15, .02), [Vector((0, 0, 1.42))]], C, jit=1)
for sg in (-1, 1):   # shoulder spikes
    base = Vector((sg * .27, .03, 1.27))
    lskin(b, [hring(base, .07, .06, 4, .5), hring(base + Vector((sg * .06, .02, .2)), .04, .035, 4, .5), [base + Vector((sg * .12, .04, .38))]], base + Vector((0, 0, .1)))
    base = Vector((sg * .16, .1, 1.3))
    lskin(b, [hring(base, .05, .05, 4, .5), [base + Vector((sg * .03, .08, .24))]], base + Vector((0, 0, .05)))
for x, z, hgt in ((0, 1.25, .3), (.12, 1.1, .22), (-.12, 1.12, .24)):   # crystals jutting from the back
    base = Vector((x, .17, z)); lskin(b, [hring(base, .05, .05, 4, .5), [base + Vector((x * .5, .2, hgt * .6))]], base - Vector((0, .05, 0)))
g = P.part('glow_core', Sheet(grad=.2, noise=.04).ell(.2, .2, .8, .8, .3), '#40c4ff', parent='body', pivot=(0, -.22, 1.02), island=(14, 14), edge=0)
ball(g, (0, -.24, 1.02), .11, .07, .15, n=6, rows=2)
HN = Vector((0, 0, 1.38))
h = P.part('head', 'ramp', ICE, parent='body', pivot=HN, island=(30, 20), base='crystal', lo=-.3, hi=.35)
lskin(h, [[Vector((0, 0, 1.36))], jring((0, -.02, 1.45), .1, .1, 5, rnd, .15, .01), jring((0, -.03, 1.58), .13, .12, 5, rnd, .2, .02), [Vector((0, .02, 1.82))]], (0, 0, 1.55), jit=1)
for sg in (-1, 1):
    base = Vector((sg * .1, 0, 1.6)); lskin(h, [hring(base, .035, .035, 4, .5), [base + Vector((sg * .1, .04, .14))]], base)
eyes(P, 'head', [(sg * .045, -.145, 1.56) for sg in (-1, 1)], .022, normal=(.3, -1, 0), tint='#2a6aff', n=4, ry=.012)
S0 = Vector((.36, 0, 1.22))
a = P.part('arm_L', 'ramp', ICE, parent='body', pivot=S0, island=(30, 30), base='crystal', lo=-.3, hi=.35)
lskin(a, [jring(S0 + Vector((-.02, 0, .04)), .11, .11, 7, rnd, .2, .02), jring((.5, -.02, .98), .1, .1, 7, rnd, .2, .02), jring((.56, -.04, .76), .17, .16, 7, rnd, .25, .03),
          jring((.58, -.05, .62), .15, .14, 7, rnd, .25, .02), [Vector((.58, -.06, .5))]], (.5, -.03, .85), cap0=True, jit=1)
for v_ in ((.08, -.04, .06), (.02, -.1, .02), (.06, .06, .0)):   # fist spikes
    base = Vector((.58, -.05, .68)); d_ = Vector(v_).normalized()
    lskin(a, [hring(base + d_ * .08, .03, .03, 4, .5), [base + d_ * .2]], base)
P.mirror('arm_L', 'arm_R')
sh = P.part('shards', 'ramp', ICE, parent='body', pivot=(0, 0, .3), island=(20, 16), base='crystal', lo=-.3, hi=.35)
for k, (x, y, z, s) in enumerate(((.16, -.05, .16, .11), (-.15, .06, .1, .1), (.02, .12, .0, .08), (-.02, -.12, .05, .07))):
    c_ = Vector((x, y, z + s)); lskin(sh, [[c_ - Vector((0, 0, s))], hring(c_, s * .5, s * .45, 4, .5 + k * .2), [c_ + Vector((0, 0, s * 1.2))]], c_)
P.finish(describe='ice elemental, floating figure of jagged faceted ice crystal, broad chest tapering to a point with loose shards hovering below, glowing crystal core in the chest, tall shoulder spikes, angular pointed crystal head with glowing eyes, heavy shard arms with spiked crystal fists',
         tags=['ice elemental', 'elemental', 'ice', 'crystal', 'frost', 'snow', 'golem', 'floating', 'magic', 'winter', 'cave', 'mountain', 'fantasy', 'monster', 'enemy'], solid=[.9, 1.8, .6],
         made_for='snow, ice-cave and mountain levels: a floating frost caster', rig='rigid_parts')
