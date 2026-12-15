# Shoji sliding screen panel (front = -Y): a timber frame 0.9 x 1.9 m round a glowing paper sheet, with a grid of thin
# wooden bars (2 upright, 4 across) standing proud of the paper; uprights and cross bars at different depths so they
# never share a plane.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

W, H, F = .45, 1.9, .07  # pass 2: thicker frame and 4-5 cm bars so the grid reads at webcam size


def build(R):
    w = R.part('wood', '#5e3219')
    w.box((-W, -.02, 0), (-W + F, .02, H), 'stile', faces='lfrt')
    w.box((W - F, -.02, 0), (W, .02, H), 'stile', faces='lfrt')
    w.box((-W + F, -.02, 0), (W - F, .02, .09), 'rail', faces='ft')
    w.box((-W + F, -.02, H - .08), (W - F, .02, H), 'rail', faces='ftu')
    p = R.part('glow_paper', '#f2e6c8', mat='glow')
    p.quad([(-W + F + .004, 0, .094), (W - F - .004, 0, .094), (W - F - .004, 0, H - .084), (-W + F + .004, 0, H - .084)], 'paper')
    for k in (1, 2):
        x = -W + F + (2 * (W - F)) * k / 3
        w.quad([(x - .025, -.010, .07), (x + .025, -.010, .07), (x + .025, -.010, H - .06), (x - .025, -.010, H - .06)], 'kumiko')
    for k in range(1, 5):
        z = .09 + (H - .17) * k / 5
        w.quad([(-W + F, -.014, z - .021), (W - F, -.014, z - .021), (W - F, -.014, z + .021), (-W + F, -.014, z + .021)], 'kumiko')


def paint(T):
    for n in ('stile', 'rail'): T('wood', n).vline(.5, .9)
    T('glow_paper', 'paper').grad(1.04, .94)


prop('japanese_tea_room_shoji', build, paint, tex=(64, 64), budget=(20, 80),
     describe='shoji sliding screen panel, tall timber frame round a glowing paper sheet with a proud grid of thin wooden bars',
     tags=['shoji', 'screen', 'window', 'sliding door', 'paper', 'japanese', 'wall', 'panel'], mount='wall')
made_for('japanese_tea_room_shoji', 'japanese tea room streaming room')
