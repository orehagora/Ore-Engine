# Hanging scroll (front = -Y, bottom at 0, hang by its bottom edge): dark cloth mount between a top and a weighted
# bottom rod, a cream paper panel with a painted branch, pink blossom clusters standing 4-6 mm proud of the paper.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

BL = [(-.07, .30), (-.02, .36), (.04, .40), (.07, .47), (-.04, .52), (.01, .58), (.06, .61)]   # blossom centres (x, z)


def build(R):
    m = R.part('cloth', '#2e3440')
    m.quad([(-.19, 0, .04), (.19, 0, .04), (.19, 0, .86), (-.19, 0, .86)], 'mount')
    w = R.part('wood', '#4a2a16')
    w.tube([((-.23, -.005, .025), .02, .02), ((.23, -.005, .025), .02, .02)], 'rod', n=4)
    w.tube([((-.21, -.005, .875), .012, .012), ((.21, -.005, .875), .012, .012)], 'rod', n=4)
    p = R.part('paper', '#e6dcc0')
    p.quad([(-.145, -.004, .14), (.145, -.004, .14), (.145, -.004, .76), (-.145, -.004, .76)], 'sheet')
    b = R.part('blossom', '#e08aa0')
    for k, (x, z) in enumerate(BL):
        r = .026 if k % 2 else .032
        b.poly([(x + r * math.cos(a), -.009 - .002 * (k % 2), z + r * math.sin(a)) for a in [2 * math.pi * i / 5 + .3 for i in range(5)]], 'petals', out=(0, -1, 0))


def paint(T):
    s = T('paper', 'sheet')                       # branch: from the lower left up through the blossoms (fractions, y down)
    pts = [(.10, .95), (.30, .72), (.42, .62), (.55, .55), (.62, .45), (.50, .35), (.62, .25), (.78, .2)]
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        s.line(x0, y0, x1, y1, .45); s.line(x0 + .02, y0, x1 + .02, y1, .55)
    s.line(.42, .62, .25, .5, .55); s.line(.62, .45, .75, .52, .6)
    m = T('cloth', 'mount'); m.frame(.0, .0, 1, 1, m=.8)
    for k in range(len(BL)): pass
    T('blossom', 'petals').dot(.5, .5, 1.5, .7)


prop('japanese_tea_room_scroll', build, paint, tex=(64, 64), budget=(20, 80),
     describe='hanging wall scroll, tall cloth mount between a top rod and a heavier bottom rod, paper panel with a painted blossom branch and raised blossom clusters',
     tags=['scroll', 'hanging scroll', 'wall art', 'japanese', 'blossom', 'painting', 'wall'], mount='wall')
made_for('japanese_tea_room_scroll', 'japanese tea room streaming room')
