# Treasure chest: plank box on four iron feet with iron corner straps and a rim band, a barrel-vault lid of long
# planks (part `lid`, origin on the back hinge line) with matching straps, a big lock plate with a hasp on the front.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('treasure_chest', 'level_piece', tex=(64, 64), budget=(90, 170))
HX, HY, H, RZ, N = .5, .3, .4, .27, 5; HINGE = (0, HY, H)
w = P.part('wood', boards(Sheet(grad=.3, noise=.16, streak=.25), 0, 0, 1, 1, 3, 4, vertical=False), '#8a5a30', island=(50, 30))
pbox(w, (-HX, -HY, .05), (HX, HY, H), top=(.4, .4, .6, .6))
m = P.part('metal', 'metal', '#8a8f98', island=(30, 20), streak=.2, rivets=3)
for sx in (-1, 1):
    for sy in (-1, 1): pbox(m, (sx * HX - .07 * (sx > 0) - .0, sy * HY - .07 * (sy > 0), 0), (sx * HX + .07 * (sx < 0), sy * HY + .07 * (sy < 0), .06))
    x0 = sx * .3 - .05
    for y in (-HY - .012, HY + .012): quad(m, [(x0, y, .05), (x0 + .1, y, .05), (x0 + .1, y, H), (x0, y, H)])
for y in (-HY - .014, HY + .014): quad(m, [(-HX - .01, y, H - .07), (HX + .01, y, H - .07), (HX + .01, y, H), (-HX - .01, y, H)], (0, .3, 1, .7))
for x in (-HX - .014, HX + .014): quad(m, [(x, -HY, H - .07), (x, HY, H - .07), (x, HY, H), (x, -HY, H)], (0, .3, 1, .7))
arc = lambda x, r=0.0: [Vector((x, -(HY + r) * math.cos(math.pi * i / N), H + (RZ + r) * math.sin(math.pi * i / N))) for i in range(N + 1)]
LT, LE = (0, 0, 1, .7), (0, .7, 1, 1)
lid = P.part('lid', boards(Sheet(grad=0, round_=.5, noise=.16, streak=.25), 0, 0, 1, 1, 5, 6), '#8a5a30', pivot=HINGE, island=(50, 44)); P.paint['lid'][0][0] = list(LT)
P.area('lid', LE, Sheet(grad=.4, noise=.16).line(0, .08, 1, .08, -.25, 1))
skin(lid, [arc(-HX), arc(HX)], LT, closed=False)
for x in (-HX, HX): proj(lid, arc(x), LE, (-HY, H, HY, H + RZ), (1, 2))
quad(lid, [(-HX, -HY, H), (HX, -HY, H), (HX, HY, H), (-HX, HY, H)], (.4, .75, .6, .95))
lm = P.part('lid_metal', 'metal', '#8a8f98', parent='lid', pivot=HINGE, island=(30, 20), streak=.2, rivets=4)
for sx in (-1, 1): skin(lm, [arc(sx * .3 - .05, .012), arc(sx * .3 + .05, .012)], closed=False); skin(lm, [arc(sx * (HX - .03) - .035, .012), arc(sx * (HX - .03) + .035, .012)], closed=False)
lk = P.part('lock', Sheet(grad=.3, noise=.08).ell(.38, .38, .62, .62, -.5).rect(.45, .15, .55, .45, -.5).outline(0, 0, 1, 1, -.2, 1), '#e0b030', island=(16, 16))
pbox(lk, (-.09, -HY - .05, H - .2), (.09, -HY, H - .02)); pbox(lk, (-.035, -HY - .065, H - .06), (.035, -HY - .01, H + .08), (.3, .7, .7, 1))
P.finish(describe='treasure chest, plank box on four iron feet with iron corner straps and a rim band, barrel-vault lid of long planks with matching straps, big lock plate with a hasp on the front',
         tags=['chest', 'treasure chest', 'treasure', 'loot', 'container', 'reward', 'dungeon', 'interact'], solid=[1.0, .7, .65], made_for='any level: loot (the lid opens)')
