# Office chair (the sitter faces -Y): five-star base with casters, a gas lift in a ribbed shroud, a thick cushioned
# seat with a rounded front edge, a mesh backrest in a plastic frame curving round the back and held by one curved
# spine, two loop armrests.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('office_chair', 'prop', tex=(64, 64), budget=(150, 250))
m = P.part('metal', Sheet(grad=.3, noise=.06, round_=.3, streak=.2), '#8a8e96', island=(20, 30))
wh = P.part('wheel', Sheet(grad=.4, noise=.08), '#18181c', island=(10, 10))
for k in range(5):
    a = 2 * math.pi * (k + .5) / 5; d = Vector((math.sin(a), math.cos(a), 0))
    beam(m, (0, 0, .12), d * .3 + Vector((0, 0, .075)), .06, .04, caps=(False, False), w1=.04, d1=.03)
    c = d * .3 + Vector((0, 0, .034)); sd = Vector((d.y, -d.x, 0)); tube(wh, [(c - sd * .025, .034), (c + sd * .025, .034)], n=3, up=d)
pl = P.part('plastic', Sheet(grad=.3, noise=.08).grid(0, 0, 1, .5, 1, 4, -.18, 1, .4), '#2a2a30', island=(30, 24))
lathe(pl, [(.09, .05), (.14, .05), (.3, .024)], n=6)
lathe(m, [(.3, .02), (.4, .02)], n=5)
s = P.part('fabric', Sheet(grad=.2, noise=.12).line(.5, .15, .5, .85, -.2, 1), '#3a4660', island=(50, 40))
SEAT, BACK = (0, 0, 1, .45), (0, .45, 1, 1)
P.paint['fabric'][0][0] = list(SEAT)
P.area('fabric', BACK, Sheet(grad=.15, noise=.06).grid(.08, .06, .92, .94, 12, 10, -.18, .55, .55))
# seat: rounded-rectangle rings, thick, with a waterfall front edge
sr = lambda z, k=1.0, dy=0.0: hring((0, -.02 + dy, z), .25 * k, .24 * k, 8, .5, .35)
skin(s, [sr(.42, .9), sr(.48, 1.0), sr(.535, .92)], SEAT, cap1=sub(SEAT, .3, .3, .7, .7))
# backrest: a curved panel round the back; rows bottom to top, columns across, bowed towards +Y at the sides
def bk(u, v):
    x = .23 * (2 * u - 1) * (1 + .1 * v); z = .62 + .55 * v; y = .26 + .08 * v - .1 * (2 * u - 1) ** 2
    return Vector((x, y, z))
G = [[bk(i / 4, j / 2) for i in range(5)] for j in range(3)]
for j in range(2):
    for i in range(4):
        q = [G[j][i], G[j][i + 1], G[j + 1][i + 1], G[j + 1][i]]
        quad(s, q, sub(BACK, i / 4, j / 2, (i + 1) / 4, (j + 1) / 2))
fr = [G[0][0], G[1][0], G[2][0], G[2][2], G[2][4], G[1][4], G[0][4]]   # frame up the sides and over the top
tube(pl, [(q + Vector((0, .012, 0)), .018) for q in fr], n=3)
tube(pl, [((0, .04, .44), .03, .02), ((0, .24, .47), .03, .02), ((0, .31, .62), .03, .02)], n=4, up=(0, -1, 0))   # spine
for sg in (-1, 1):   # loop armrests
    tube(pl, [((sg * .25, .12, .47), .016), ((sg * .27, .12, .66), .018), ((sg * .27, -.12, .66), .018), ((sg * .25, -.14, .5), .016)], n=3)
P.finish(describe='office chair, five-star base with casters, gas lift in a ribbed shroud, thick cushioned seat, curved mesh backrest in a plastic frame on a single curved spine, two loop armrests',
         tags=['office chair', 'chair', 'desk chair', 'swivel chair', 'seat', 'office', 'desk', 'streamer', 'floor'], solid=None, made_for='streamer room template', offcentre=True)
