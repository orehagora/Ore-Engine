# Shop front: one 4 m wide, 4 m tall, 6 m deep ground-floor unit. Brick walls, a big display window and a glazed
# door (glass), a sloping awning with a scalloped edge, a sign board over it, a step, a cornice. Tiles side by side
# along X; the apartment_block storeys stack on top. Front faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('shop_front', tex=(128, 128), budget=(40, 200))
w = P.part('wall', 'blocks', '#a8684a', island=(80, 80), rows=14, cols=5, bevel=.06, jit=.1, tile=True)
box(w, (-2, -3, 0), (2, 3, 4), each=True, top=FULL)
t = P.part('trim', Sheet(grad=.3).line(0, .5, 1, .5, -.15, 1), '#d8d0c0', island=(60, 12))
box(t, (-2, -3.12, 3.78), (2, -3, 4), skip='rl', top=FULL, bottom=FULL)                                     # cornice, open ends
box(t, (-2, -3.1, 0), (2, -3, .5), skip='rl', top=FULL)                                                     # plinth
box(t, (.75, -3.4, 0), (1.75, -3.1, .14), top=FULL)                                                         # door step
F = [(-2, -3, 0), (2, -3, 0), (2, -3, 4), (-2, -3, 4)]
pane(t, F, u0=.06, u1=.63, v0=.11, v1=.62, off=.11, centre=(0, 0, 2)); pane(t, F, u0=.67, u1=.95, v0=.02, v1=.62, off=.02, centre=(0, 0, 2))   # frames
g = P.part('glass', Sheet(grad=.4, noise=.05).poly([(.1, 0), (.25, 0), (.6, 1), (.45, 1)], .2).poly([(.5, 0), (.56, 0), (.9, 1), (.84, 1)], .14).outline(0, 0, 1, 1, -.3, 1), '#3a5868', island=(50, 40))
pane(g, F, u0=.08, u1=.61, v0=.13, v1=.6, off=.125, centre=(0, 0, 2)); pane(g, F, u0=.7, u1=.92, v0=.06, v1=.6, off=.035, centre=(0, 0, 2))
a = P.part('awning', Sheet(grad=.3).grid(0, 0, 1, 1, 8, 1, -.2, .5, 1), '#b82828', island=(60, 20))
quad(a, [(-1.9, -4.0, 2.55), (1.9, -4.0, 2.55), (1.9, -3.0, 3.05), (-1.9, -3.0, 3.05)], (0, .25, 1, 1))
for i in range(8):                                                                                          # scalloped valance
    x0 = -1.9 + i * .475; a.face([(x0, -4.0, 2.55), (x0 + .475, -4.0, 2.55), (x0 + .2375, -4.0, 2.33)], [(i / 8, .25), ((i + 1) / 8, .25), ((i + .5) / 8, 0)])
for sg in (-1, 1): tri(a, [(sg * 1.9, -3.0, 2.55), (sg * 1.9, -4.0, 2.55), (sg * 1.9, -3.0, 3.05)])
s = P.part('sign', Sheet(grad=.2).outline(0, 0, 1, 1, .25, 1.5).grid(.08, .3, .92, .7, 6, 1, .28, .7, 1), '#28486a', island=(60, 12))
slab(s, [(-1.7, -3.1, 3.15), (1.7, -3.1, 3.15), (1.7, -3.1, 3.7), (-1.7, -3.1, 3.7)], (0, .1, 0))
P.finish(describe='shop front unit, brick ground floor with a big display window and glazed door, sloping awning with scalloped edge, sign board, cornice',
         tags=['shop', 'store', 'shop front', 'building', 'city', 'street', 'facade', 'tiling', 'ground floor', 'market'], solid=[4, 4, 6],
         made_for='open world city streets: tile along the block, stack apartment_block on top', kind='level_piece', tile=4)
