# Wooden club: a knobbly branch club thickening from a narrow handle to a heavy rounded head with lumps and knots,
# a leather wrap round the handle with a tied end, and iron studs driven into the head.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('wooden_club', 'pickup', tex=(32, 64), budget=(90, 170))
rnd = random.Random(4); N = 7
c = P.part('club', 'bark', '#8a5a32', island=(20, 50), round_=.3)
prof = [(0, .026), (.2, .03), (.32, .045), (.44, .068), (.55, .09), (.63, .088), (.68, .065), (.7, 0)]
lathe(c, prof, n=N, mul=lambda j: [1 + (rnd.uniform(-.18, .22) if 2 < j < 6 else rnd.uniform(-.06, .06)) for _ in range(N)], cap0=FULL)
w = P.part('wrap', Sheet(grad=.2, noise=.08).grid(0, 0, 1, 1, 1, 5, -.25, 1, .4).rect(0, .9, 1, 1, .2), '#5a3a24', island=(14, 16))
lathe(w, [(.04, .031), (.12, .034), (.2, .034)], n=N)
quad(w, [(-.012, -.032, .2), (.012, -.032, .2), (.02, -.04, .13), (.0, -.04, .12)])
st = P.part('studs', 'metal', '#9aa0a8', island=(10, 8), streak=.1)
for z, a in ((.47, 0), (.5, 2.3), (.55, 4.4), (.58, 1.2), (.6, 3.3), (.52, 5.6)):
    k = min(range(1, len(prof)), key=lambda i: abs(prof[i][0] - z)); r = prof[k][1] * .95; d = Vector((math.sin(a), -math.cos(a), 0))
    tube(st, [(Vector((0, 0, z)) + d * r * .9, .022, .022), (Vector((0, 0, z)) + d * (r + .055), 0)], n=3)
P.finish(describe='knobbly wooden club, branch thickening from a narrow handle to a heavy rounded lumpy head, leather wrap round the handle, iron studs in the head',
         tags=['club', 'cudgel', 'mace', 'weapon', 'melee', 'caveman', 'ogre', 'fantasy', 'collectible'], solid=None, made_for='any game: a melee weapon pickup', rig='rigid_parts')
