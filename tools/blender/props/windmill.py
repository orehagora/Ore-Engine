# Windmill: tapered eight-sided smock tower of boards on a brick footing, a boat-shaped cap, four lattice sails on two
# crossed stocks at the front (pivot on the hub: spin about Y), a door and small windows, a fantail at the back.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('windmill', 'level_piece', tex=(128, 128), budget=(100, 320))
Z, HZ = 6.0, 6.35
t = P.part('tower', 'planks', '#e8e0d0', island=(100, 70), n=16, nails=False,
           ops=Sheet().rect(.47, .02, .53, .3, -.5).rect(.46, .55, .51, .62, -.55).rect(.21, .7, .24, .76, -.55).rect(.71, .4, .74, .46, -.55).ops)
lathe(t, [(.8, 1.75), (Z, 1.05)], n=8)
f = P.part('footing', 'blocks', '#8a5a48', island=(60, 14), rows=3, cols=10)
lathe(f, [(0, 1.95), (.8, 1.85), (.85, 1.7)], n=8)
c = P.part('cap', 'shingles', '#5a4a40', island=(50, 40), rows=4, cols=8)
lathe(c, [(Z - .05, 1.25, 1.35), (Z + .5, 1.2, 1.4), (Z + 1.05, .7, 1.1), (Z + 1.3, 0, .55)], n=8, cap0=FULL)
w = P.part('wood', 'bark', '#4a3a30', island=(20, 40), round_=.2)
tube(w, [((0, -1.0, HZ), .14), ((0, -1.7, HZ), .12)], n=6, cap1=FULL)   # windshaft
tube(w, [((0, 1.2, Z + .3), .05), ((0, 1.9, Z + .1), .05)], n=4)              # fantail arm
s = P.part('sails', Sheet(grad=.1, noise=.06).rect(0, 0, 1, 1, -.35).grid(.08, 0, 1, 1, 3, 10, .25, .8, .78), '#d8d0c0', pivot=(0, -1.7, HZ), island=(40, 80), edge=0)
st = P.part('stocks', 'bark', '#4a3a30', pivot=(0, -1.7, HZ), island=(16, 60), round_=.2)
for k in range(4):
    a = math.radians(90 * k + 20); d = Vector((math.cos(a), 0, math.sin(a))); sd = Vector((-math.sin(a), 0, math.cos(a))); o = Vector((0, -1.72, HZ))
    beam(st, o, o + d * 5.2, .12, .12, caps=(False, True))
    quad(s, [o - Vector((0, .04, 0)) + d * 1.0, o - Vector((0, .04, 0)) + d * 5.0, o - Vector((0, .04, 0)) + d * 5.0 + sd * .95, o - Vector((0, .04, 0)) + d * 1.0 + sd * .95])
ft = P.part('fantail', Sheet(grad=.2).grid(0, 0, 1, 1, 4, 1, -.3, .6, .9), '#d8d0c0', island=(16, 16), edge=0)
for k in range(4):
    a = math.radians(45 * k); quad(ft, [(0, 1.9, Z + .1), (math.cos(a) * .6, 1.9, Z + .1 + math.sin(a) * .6), (math.cos(a + .5) * .6, 1.9, Z + .1 + math.sin(a + .5) * .6), (0, 1.9, Z + .1)])
P.finish(describe='windmill, tapered eight-sided boarded tower on a brick footing, boat-shaped cap, four lattice sails on crossed stocks at the front, small door and windows, fantail wheel at the back',
         tags=['windmill', 'mill', 'farm', 'tower', 'sails', 'countryside', 'cosy', 'landmark', 'village'], solid=[3.9, 7.5, 3.9],
         made_for='farm and village levels: a landmark; spin the sails and stocks parts about Y')
