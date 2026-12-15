# Notice board: two posts carrying a framed plank board under a small pitched shingle roof, pinned with overlapping
# paper notices of different sizes.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('notice_board', 'prop', tex=(64, 64), budget=(90, 170))
p = P.part('post', 'bark', '#6a4a30', island=(20, 40), round_=.3)
for x in (-.75, .75): beam(p, (x, 0, 0), (x, 0, 2.2), .1, .1)
b = P.part('board', 'planks', '#9a7048', island=(40, 30), n=5, dir='h', nails=False)
pbox(b, (-.7, -.04, .9), (.7, .04, 1.9))
fr = P.part('frame', 'bark', '#5a3a28', island=(30, 10), round_=.1)
for z in (.88, 1.92): beam(fr, (-.72, -.06, z), (.72, -.06, z), .05, .06)
r = P.part('roof', 'shingles', '#5a4a48', island=(30, 20), rows=3, cols=5)
gable(r, -.0, 0, 0, 0, 0, 0) if False else None
for sg in (-1, 1): quad(r, [(-.95, sg * .35, 2.0), (.95, sg * .35, 2.0), (.95, 0, 2.3), (-.95, 0, 2.3)] if sg < 0 else [(.95, sg * .35, 2.0), (-.95, sg * .35, 2.0), (-.95, 0, 2.3), (.95, 0, 2.3)])
n = P.part('notices', Sheet(grad=.1, noise=.06).grid(.1, .1, .9, .9, 1, 5, -.2, .8, .15), '#e8e0c8', island=(30, 30))
rnd = random.Random(3)
for x, z, w, h in ((-.45, 1.45, .32, .38), (-.05, 1.55, .26, .3), (.35, 1.35, .3, .4), (-.2, 1.05, .34, .26), (.3, 1.0, .22, .24)):
    t = rnd.uniform(-.08, .08); c, s_ = math.cos(t), math.sin(t)
    pts = [(x + c * dx - s_ * dz, -.05, z + s_ * dx + c * dz) for dx, dz in ((-w / 2, -h / 2), (w / 2, -h / 2), (w / 2, h / 2), (-w / 2, h / 2))]
    quad(n, pts)
P.finish(describe='notice board, two posts carrying a framed plank board under a small pitched shingle roof, pinned with overlapping paper notices',
         tags=['notice board', 'quest board', 'bulletin board', 'sign', 'town', 'village', 'rpg', 'quests', 'medieval'], solid=[1.9, 2.3, .7],
         made_for='town squares in RPGs: the quest board')
