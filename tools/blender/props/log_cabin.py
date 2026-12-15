# Log cabin: walls of stacked round logs with the log ends crossing out at every corner, a steep snow-laden gable roof,
# a plank door and a small window, a stone chimney up one end.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('log_cabin', 'level_piece', tex=(128, 64), budget=(150, 320))
HX, HY, ZW, ZR = 2.2, 1.8, 2.1, 3.7
w = P.part('logs', 'bark', '#7a5030', island=(110, 60), round_=0, ops=Sheet().grid(0, 0, 1, 1, 1, 9, -.3, 1, .12).ops)
for y in (-HY, HY):
    pts = [(-HX, y, 0), (HX, y, 0), (HX, y, ZW), (0, y, ZR), (-HX, y, ZW)]
    proj(w, pts if y < 0 else pts[::-1], FULL, (-HX, 0, HX, ZR), (0, 2))
for x in (-HX, HX):
    pts = [(x, HY, 0), (x, -HY, 0), (x, -HY, ZW), (x, HY, ZW)]; proj(w, pts if x < 0 else pts[::-1], FULL, (-HY, 0, HY, ZW), (1, 2))
for sx in (-1, 1):
    for sy in (-1, 1):
        for k in range(5):
            z = .2 + k * .42; c = Vector((sx * (HX + .12), sy * (HY + .12), z))
            tube(w, [(Vector((sx * (HX - .1), sy * (HY + .12), z)), .14), (Vector((sx * (HX + .3), sy * (HY + .12), z)), .14)], n=5, up=(0, 1, 0), cap1=(0, 0, .2, .2))
r = P.part('roof', 'planks', '#5a4a3a', island=(80, 40), n=10, nails=False)
gable(r, -HX, HX, -HY - .4, HY + .4, ZW, ZR, over=.4)
sn = P.part('snow', 'plain', '#f0f4f8', island=(60, 30))
gable(sn, -HX, HX, -HY - .45, HY + .45, ZW + .12, ZR + .14, over=.3)
d = P.part('door', 'door', '#5a3a20', island=(20, 30), n=3)
quad(d, [(-.45, -HY - .03, 0), (.45, -HY - .03, 0), (.45, -HY - .03, 1.8), (-.45, -HY - .03, 1.8)])
g = P.part('glow_window', 'glass', '#ffd890', island=(14, 14), edge=0, bars=1)
quad(g, [(1.0, -HY - .03, 1.0), (1.6, -HY - .03, 1.0), (1.6, -HY - .03, 1.6), (1.0, -HY - .03, 1.6)])
ch = P.part('chimney', 'blocks', '#8a8680', island=(20, 40), rows=6, cols=2)
pbox(ch, (-HX - .55, -.35, 0), (-HX - .05, .35, ZR + .6))
P.finish(describe='log cabin, walls of stacked round logs crossing out at the corners, steep snow-laden gable roof, plank door, warm lit window, stone chimney up one end',
         tags=['log cabin', 'cabin', 'house', 'snow', 'winter', 'forest', 'lodge', 'cosy', 'mountain'], solid=[5.4, 4.4, 4.4], made_for='snow, mountain and forest levels')
