# Wooden field gate: two square posts with pointed caps, one wide leaf of upright boards with an arched top, two
# rails and a diagonal brace proud of it on both faces, iron hinge straps and a ring latch. The leaf (part `gate`,
# origin on the hinge line) and its ironwork swing.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('wooden_gate', 'level_piece', tex=(64, 64), budget=(60, 200))
HX = -.84
po = P.part('post', 'bark', '#6a4a2c', island=(20, 50), round_=.15)
for sg in (-1, 1):
    x = sg * .95; pbox(po, (x - .1, -.1, 0), (x + .1, .1, 1.5), skip='t'); skin(po, [hring((x, 0, 1.5), .16, n=4, sq=.01), hring((x, 0, 1.56), .16, n=4, sq=.01), [Vector((x, 0, 1.72))]], (0, .8, 1, 1))
FA, RL = (0, 0, 1, .8), (0, .8, 1, 1); B = (-.82, .12, .82, 1.45)
g = P.part('gate', boards(Sheet(grad=.25, noise=.16, streak=.25), 0, 0, 1, 1, 7, 3), '#9a6a3a', pivot=(HX, 0, 0), island=(60, 60)); P.paint['gate'][0][0] = list(FA)
P.area('gate', RL, Sheet(grad=.5, noise=.14, streak=.3))
slab(g, [(-.82, -.03, .12), (.82, -.03, .12), (.82, -.03, 1.22), (.41, -.03, 1.39), (0, -.03, 1.45), (-.41, -.03, 1.39), (-.82, -.03, 1.22)], (0, .06, 0), FA, RL)
for z in (.36, 1.04): beam(g, (-.8, 0, z), (.8, 0, z), .13, .1, RL)
beam(g, (-.76, 0, .43), (.76, 0, .97), .13, .09, RL)
m = P.part('metal', 'metal', '#3a3d42', parent='gate', pivot=(HX, 0, 0), island=(30, 10), streak=.2)
for z in (.36, 1.04): beam(m, (HX - .06, 0, z), (-.25, 0, z), .16, .05, w1=.16, d1=.03)
for y in (-.085, .085): disc(m, (.66, y, .78), .07, (0, y, 0), n=6)
P.finish(describe='wooden field gate between two square posts with pointed caps, one wide leaf of upright boards with an arched top, two rails and a diagonal brace, iron hinge straps and ring latch',
         tags=['gate', 'wooden gate', 'fence gate', 'door', 'farm', 'village', 'entrance', 'interact'], solid=[2.1, 1.6, .25], made_for='village, farm and garden levels: an opening gate in a fence or wall')
