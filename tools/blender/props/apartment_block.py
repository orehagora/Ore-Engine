# Apartment block storey: 4 m wide, 3 m tall, 6 m deep. Plastered walls, two windows front and back in light
# surrounds with sills, a small balcony with a railing under one front window, a floor band along the bottom edge.
# Tiles along X and stacks; the flat top closes the highest storey. Front faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('apartment_block', tex=(128, 128), budget=(40, 200))
w = P.part('wall', 'plaster', '#c8b08a', island=(80, 60), tile=True)
box(w, (-2, -3, 0), (2, 3, 3), each=True, top=FULL)
t = P.part('trim', Sheet(grad=.3).line(0, .5, 1, .5, -.15, 1), '#e4dccc', island=(60, 12))
g = P.part('glass', Sheet(grad=.4, noise=.05).poly([(.1, 0), (.3, 0), (.75, 1), (.55, 1)], .2).line(.5, 0, .5, 1, -.32, 1.5).line(0, .55, 1, .55, -.32, 1).outline(0, 0, 1, 1, -.32, 1), '#32485c', island=(30, 36))
box(t, (-2, -3.08, 0), (2, -3, .22), skip='rl', top=FULL, bottom=FULL)                                      # floor band, open ends
for sg, c in ((-1, (0, 0, 1.5)), (1, (0, 0, 1.5))):
    y = sg * 3; F = [(-2 * -sg, y, 0), (2 * -sg, y, 0), (2 * -sg, y, 3), (-2 * -sg, y, 3)]
    for u0, u1 in ((.12, .4), (.6, .88)):
        pane(t, F, u0=u0 - .025, u1=u1 + .025, v0=.3, v1=.86, off=.02, centre=c); pane(g, F, u0=u0, u1=u1, v0=.33, v1=.83, off=.035, centre=c)
        if sg < 0: x0, x1 = -2 + 4 * u0 - .12, -2 + 4 * u1 + .12; box(t, (x0, -3.14, .86), (x1, -3, .93), top=FULL, bottom=FULL)   # sills
m = P.part('metal', Sheet(grad=.2).grid(0, 0, 1, .92, 12, 1, -.4, .6, 1), '#2a2c30', island=(50, 14))
box(t, (-1.7, -3.75, .2), (-.2, -3, .3), top=FULL, bottom=FULL)                                             # balcony slab
c = [(-1.7, -3), (-1.7, -3.75), (-.2, -3.75), (-.2, -3)]
for a, b in zip(c, c[1:]): quad(m, [(a[0], a[1], .3), (b[0], b[1], .3), (b[0], b[1], 1.2), (a[0], a[1], 1.2)])
P.finish(describe='apartment block storey, plastered box with two windows front and back in light surrounds with sills, a small railed balcony, floor band',
         tags=['apartment', 'building', 'block', 'flats', 'storey', 'city', 'street', 'facade', 'tiling', 'stackable'], solid=[4, 3, 6],
         made_for='open world city streets: tile along the block and stack for height', kind='level_piece', tile=4)
