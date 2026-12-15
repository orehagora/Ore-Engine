# Stone gateway you walk through: two thick piers on plinths, impost blocks, a round arch of wedge stones with a
# proud keystone, a battlemented top, and two iron-bound door leaves standing open behind it (own parts, hinged).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('stone_arch_gate', 'level_piece', tex=(128, 64), budget=(60, 200))
W, H, D, R, ZS, N = 1.6, 3.4, .4, .95, 1.9, 8
FR, SD, BL = (0, 0, .6, 1), (.6, 0, .85, 1), (.85, 0, 1, 1); B = (-W, 0, W, H)
fs = masonry(Sheet(B, grad=.25, noise=.15), -W, 0, W, H, 6, 10, 3)
ap = lambda r, i: (-r * math.cos(math.pi * i / N), ZS + r * math.sin(math.pi * i / N))
for i in range(N): fs.poly([ap(R, i), ap(R + .4, i), ap(R + .4, i + 1), ap(R, i + 1)], .1 + .12 * (i % 2))
for i in range(N + 1): fs.line(*ap(R, i), *ap(R + .4, i), -.3, 1)
s = P.part('stone', 'rock', '#9a968c', island=(128, 64)); P.area('stone', FR, fs)
P.area('stone', SD, masonry(Sheet(grad=.3, noise=.15), 0, 0, 1, 1, 2, 10, 5)); P.area('stone', BL, Sheet(grad=.4, noise=.16).outline(0, 0, 1, 1, -.25, 1))
A = [ap(R, i) for i in range(N + 1)]
for y in (-D, D):
    for x0, x1 in ((-W, -R), (R, W)): proj(s, [(x0, y, 0), (x1, y, 0), (x1, y, H), (x0, y, H)], FR, B)
    for (x0, z0), (x1, z1) in zip(A, A[1:]): proj(s, [(x0, y, z0), (x1, y, z1), (x1, y, H), (x0, y, H)], FR, B)
for i, ((x0, z0), (x1, z1)) in enumerate(zip(A, A[1:])): quad(s, [(x0, -D, z0), (x1, -D, z1), (x1, D, z1), (x0, D, z0)], sub(SD, 0, i / N, 1, (i + 1) / N))
for sg in (-1, 1):
    quad(s, [(sg * R, -D, 0), (sg * R, D, 0), (sg * R, D, ZS), (sg * R, -D, ZS)], SD); quad(s, [(sg * W, -D, 0), (sg * W, D, 0), (sg * W, D, H), (sg * W, -D, H)], SD)
    pbox(s, (min(sg * (W + .08), sg * (R - .08)), -D - .08, 0), (max(sg * (W + .08), sg * (R - .08)), D + .08, .3), BL)          # plinth
    pbox(s, (min(sg * (W + .05), sg * (R - .07)), -D - .05, ZS - .2), (max(sg * (W + .05), sg * (R - .07)), D + .05, ZS), BL)    # impost
quad(s, [(-W, -D, H), (W, -D, H), (W, D, H), (-W, D, H)], BL)
pbox(s, (-.17, -D - .07, ZS + R - .06), (.17, D + .07, ZS + R + .48), BL)                                                         # keystone
for x in (-1.6, -.9, -.2, .5, 1.2): pbox(s, (x, -D, H), (x + .4, D, H + .36), BL)                                                  # merlons
for nm, sg in (('door_L', 1), ('door_R', -1)):
    d = P.part(nm, 'door', '#6a4a2c', pivot=(sg * R, D, 0), island=(30, 60), share=None if sg == 1 else 'door_L', n=4, ring=False)
    x0, x1 = sorted((sg * (R - .01), sg * (R - .08))); pbox(d, (x0, D, 0), (x1, D + .9, ZS))
P.finish(describe='stone archway gate you walk through, two thick piers on plinths, impost blocks, round arch of wedge stones with a proud keystone, battlemented top, two iron-bound door leaves standing open behind it',
         tags=['arch', 'gate', 'gateway', 'stone', 'entrance', 'portal', 'castle', 'ruin', 'goal'], solid=None, made_for='walking worlds and castle levels: the goal gate (open passage)', offcentre=True)
