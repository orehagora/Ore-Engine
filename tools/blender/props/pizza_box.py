# Pizza box: a square cardboard box with its lid swung open and back, a printed round logo on the lid, inside a
# round pizza cut into eight slices with a raised crust and pepperoni, one slice missing showing the box floor.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('pizza_box', 'prop', tex=(64, 64), budget=(90, 170))
HX, H = .2, .045
c = P.part('cardboard', Sheet(grad=.2, noise=.1, streak=.1), '#c89a62', island=(50, 50))
FLOOR, LID, WALL = (0, 0, .5, .5), (0, .5, 1, 1), (.5, 0, 1, .5)
P.paint['cardboard'][0][0] = list(WALL)
P.area('cardboard', FLOOR, Sheet(grad=0, noise=.1).rect(0, 0, 1, 1, -.12))
P.area('cardboard', LID, Sheet(grad=0, noise=.1).ell(.25, .25, .75, .75, -.3).ell(.32, .32, .68, .68, .12).rect(.38, .46, .62, .54, -.3).outline(.04, .04, .96, .96, -.15, 1))
pbox(c, (-HX, -HX, 0), (HX, HX, H), sides=WALL, skip='t')
quad(c, [(-HX + .01, -HX + .01, .004), (HX - .01, -HX + .01, .004), (HX - .01, HX - .01, .004), (-HX + .01, HX - .01, .004)], FLOOR)
# the lid hinged on the back top edge, open 105 degrees (leaning back past upright)
t = math.radians(105); d = lambda s: Vector((0, -math.cos(t) * s, math.sin(t) * s))
B0, B1 = Vector((-HX, HX, H)), Vector((HX, HX, H))
lid = [B0, B1, B1 + d(2 * HX), B0 + d(2 * HX)]
slab(c, lid, (0, .005, 0), LID, WALL, WALL)
pz = P.part('pizza', Sheet(grad=0, noise=.12, round_=0).ell(.1, .5, .3, .7, -.15).ell(.6, .2, .8, .35, -.15).ell(.55, .65, .7, .8, -.12).ell(.3, .15, .42, .3, -.12), '#f0c860', island=(40, 30))
CR = (0, .75, 1, 1)
P.area('pizza', CR, Sheet(grad=.3, noise=.12).rect(0, .7, 1, 1, .2))
P.paint['pizza'][0][0] = [0, 0, 1, .75]
R, N, Z = .17, 16, .018
ctr = Vector((0, 0, Z))
for k in range(N - 2):   # two sixteenths left out: one slice gone
    a0, a1 = 2 * math.pi * k / N, 2 * math.pi * (k + 1) / N
    p0 = Vector((R * .86 * math.sin(a0), R * .86 * math.cos(a0), Z)); p1 = Vector((R * .86 * math.sin(a1), R * .86 * math.cos(a1), Z))
    proj(pz, [ctr, p0, p1], (0, 0, 1, .75), (-R, -R, R, R), (0, 1))
    o0 = Vector((R * math.sin(a0), R * math.cos(a0), Z - .006)); o1 = Vector((R * math.sin(a1), R * math.cos(a1), Z - .006))
    skin(pz, [[p0, p1], [p0 + Vector((0, 0, .008)) + (o0 - p0) * .5, p1 + Vector((0, 0, .008)) + (o1 - p1) * .5], [o0, o1]], CR, closed=False)
tp = P.part('topping', Sheet(grad=.2, noise=.1).ell(.25, .25, .75, .75, -.1), '#b02a20', island=(8, 8), edge=0)
for x, y in ((.05, .06), (-.07, .04), (.0, -.08), (.09, -.05), (-.06, -.07), (-.11, -.01), (.07, .12), (0, .02)):
    disc(tp, (x, y, Z + .002), .022, (0, 0, 1), n=6)
P.finish(describe='pizza box with its lid swung open, printed round logo on the lid, round pizza cut into slices with a raised crust and pepperoni, one slice missing',
         tags=['pizza', 'pizza box', 'food', 'takeaway', 'snack', 'junk food', 'streamer', 'desk', 'surface'], solid=None, made_for='streamer room template', offcentre=True)
