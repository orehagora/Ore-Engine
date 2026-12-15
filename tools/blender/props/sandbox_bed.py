# Sandbox bed (one block, 1 x 1 m): a low wooden bed on four stubby square legs, a thick plank frame, a puffy
# mattress with rounded edges, a plump pillow across the head end, a woollen blanket over the front half that rolls
# over at its top edge and hangs over the foot and the sides, and an arched headboard at the back. No footboard.
# Head end at +Y in Blender (= -Z in Godot), foot to the front (-Y). Everything stays inside +-0.48 of the cell.
# Build: blender -b --factory-startup --python tools/blender/props/sandbox_bed.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('sandbox_bed', 'prop', tex=(128, 128), budget=(120, 180))
WOOD = '#9a6232'
X0, YF, YB = .45, -.47, .40          # frame half width, foot end, where the headboard starts
FZ0, FZ1 = .14, .28                  # frame rail bottom and top

# legs: thick square posts at the corners, only their outside walls (the inner ones face under the bed)
lg = P.part('legs', 'planks', WOOD, island=(14, 20), n=1, nails=False)
for sx in (-1, 1):
    for y0, y1 in ((YF, YF + .12), (YB - .1, YB + .085)):
        x0, x1 = sorted((sx * X0, sx * (X0 - .12)))
        box(lg, (x0, y0, 0), (x1, y1, FZ0 + .02), side=FULL, each=True, skip=('l' if sx > 0 else 'r') + ('b' if y0 < 0 else 'f'))
# frame: a deep plank box under the mattress (its top hidden by the mattress)
fr = P.part('frame', 'planks', WOOD, island=(70, 22), n=2, dir='h', nails=True)
box(fr, (-X0, YF, FZ0), (X0, YB, FZ1), side=FULL, top=(0, 0, .1, .1))
# mattress: three rounded-rectangle rings, bulging at the middle, a flat lit top
mt = P.part('mattress', Sheet(grad=.3, noise=.06, round_=.08).line(0, .52, 1, .52, -.18, 1).rect(0, 0, 1, .22, -.12), '#d2c6ae', island=(60, 34))
MY = (YF + .02 + YB) / 2; MR = (YB - YF - .02) / 2
rings = [hring((0, MY, FZ1 - .005), X0 - .03, MR - .02, 8, sq=.3), hring((0, MY, .36), X0 + .005, MR + .005, 8, sq=.3),
         hring((0, MY, .435), X0 - .035, MR - .035, 8, sq=.3)]
skin(mt, rings, (0, 0, 1, .7), cap1=(.05, .72, .95, 1))
# pillow: a plump bolster lying across the head end
pl = P.part('pillow', Sheet(grad=.35, noise=.06, round_=.25).line(.5, 0, .5, 1, -.1, 1), '#d8cfb8', island=(30, 16))
tube(pl, [((-.37, .25, .47), .09, .03), ((-.31, .25, .48), .125, .06), ((.31, .25, .48), .125, .06), ((.37, .25, .47), .09, .03)],
     n=5, sq=.6, up=(0, 0, 1), cap0=(0, 0, .15, 1), cap1=(.85, 0, 1, 1))
# blanket: an open sheet over the front half: across x a flat top that rounds down over both sides; along y a rolled
# top edge at the back, the flat top, then it bends down over the foot to a hem
bl = P.part('blanket', 'fabric', '#5e6e4a', island=(64, 56), direction=0, strength=1.1, flatness=.25)
W = X0 + .02
def brow(y, zt, zs):
    return [(-W, y, zs), (-W - .005, y, zt - .06), (-W + .05, y, zt), (W - .05, y, zt), (W + .005, y, zt - .06), (W, y, zs)]
st = [brow(-.01, .438, .32), brow(-.05, .48, .31), brow(-.40, .455, .215), brow(YF + .005, .415, .205), brow(YF - .014, .215, .215)]
skin(bl, st, FULL, closed=False)
# headboard: a thick plank with an arched top, standing behind the mattress over the back legs
hb = P.part('headboard', 'planks', WOOD, island=(40, 28), n=3, dir='h', nails=False)
arch = [(-X0, FZ0), (X0, FZ0), (X0, .55), (.33, .645), (.17, .69), (0, .705), (-.17, .69), (-.33, .645), (-X0, .55)]
A = [Vector((x, YB, z)) for x, z in arch]; B = [Vector((x, YB + .085, z)) for x, z in arch]
flat(hb, A, (0, 0, 1, .85)); flat(hb, B, (0, 0, 1, .85))
skin(hb, [A[1:] + A[:1], B[1:] + B[:1]], (0, .85, 1, 1), closed=False)   # the edge, all round but the hidden bottom
P.finish(describe='low wooden bed on one block footprint, four stubby square legs, thick plank frame, puffy rounded mattress, plump pillow across the head end, woollen blanket over the front half with a rolled top edge hanging over the foot and sides, arched headboard, no footboard',
         tags=['bed', 'cot', 'sleep', 'mattress', 'blanket', 'pillow', 'headboard', 'furniture', 'sandbox', 'block', 'floor'],
         solid=[.94, 1.0, .95], made_for='block sandbox: the placed bed block (game/sandbox/blocks.json bed "model")')
