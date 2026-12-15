# Wall torch: an iron backplate with a pointed top fixed flat to the wall (+Y is the wall side), an iron arm with a
# ring cup leaning out, a wooden torch stick through the cup angled up and away from the wall, its head wrapped in
# pitch-soaked cloth, a tall flickering flame on top (part `glow_flame`).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('torch_wall', 'level_piece', tex=(64, 64), budget=(90, 170))
WY = .16   # the wall plane
m = P.part('metal', Sheet(grad=.3, noise=.08, streak=.2).rect(.3, .1, .7, .14, .2).rect(.3, .78, .7, .82, .2), '#3a3a40', island=(30, 30), rivets=0)
slab(m, [(-.07, WY, .0), (.07, WY, .0), (.07, WY, .3), (0, WY, .38), (-.07, WY, .3)], (0, -.02, 0))
beam(m, (0, WY - .02, .16), (0, -.02, .24), .03, .03, caps=(False, True))
D = Vector((0, -.35, 1)).normalized(); CUP = Vector((0, -.04, .26))
skin(m, [hring(CUP + Vector((0, 0, -.02)), .045, None, 6), hring(CUP + Vector((0, 0, .03)), .05, None, 6)], FULL)
w = P.part('wood', 'bark', '#6a4428', island=(12, 30), round_=.35)
tube(w, [(CUP - D * .12, .022), (CUP + D * .18, .026)], n=5, cap0=FULL)
cl = P.part('cloth', Sheet(grad=.2, noise=.14).grid(0, 0, 1, 1, 1, 5, -.25, 1, .4), '#3a2a20', island=(16, 12))
HEAD = CUP + D * .26
tube(cl, [(CUP + D * .17, .03), (CUP + D * .22, .042), (HEAD + D * .03, .045), (HEAD + D * .07, .036)], n=6, cap1=FULL)
f = P.part('glow_flame', 'flame', '#ffa020', island=(24, 40))
FB = HEAD + D * .06; rnd = random.Random(1)
prof = [(0, .05), (.06, .075), (.14, .07), (.24, .05), (.32, .028), (.4, 0)]
rings = []
for i, (z, r) in enumerate(prof):
    c = FB + Vector((0, -.02 * z / .4, z)) + Vector((.015 * math.sin(i * 1.7), 0, 0))
    rings.append([c] if r == 0 else hring(c, r, r * .9, 7, .5, 1.0, [1 + rnd.uniform(-.18, .18) for _ in range(7)]))
skin(f, rings, FULL)
P.finish(describe='wall torch, iron backplate with a pointed top on the wall, iron arm with a ring cup, wooden torch stick angled out with a cloth-wrapped head, tall flickering flame',
         tags=['torch', 'wall torch', 'sconce', 'fire', 'flame', 'light', 'dungeon', 'castle', 'wall'], solid=None, made_for='dungeon, castle and cave walls: a light source (+Y side against the wall)', offcentre=True)
