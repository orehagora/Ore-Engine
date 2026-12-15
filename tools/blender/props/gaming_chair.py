# Gaming chair (the sitter faces -Y): five-star foot with casters, gas lift, bucket seat with raised side bolsters,
# tall racing back that leans back, widens into shoulder wings and narrows to the head, two colour stripes, a head
# cushion, two armrests on posts.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('gaming_chair', 'prop', tex=(64, 64), budget=(150, 250))
m = P.part('metal', Sheet(grad=.3, round_=.3, noise=.08, streak=.2), '#4a4c52', island=(20, 30))
wh = P.part('wheel', Sheet(grad=.4, noise=.08), '#18181c', island=(10, 10))
for k in range(5):
    a = 2 * math.pi * (k + .5) / 5; d = Vector((math.sin(a), math.cos(a), 0))
    beam(m, (0, 0, .13), d * .33 + Vector((0, 0, .08)), .07, .05, caps=(False, False), w1=.045, d1=.035)
    c = d * .33 + Vector((0, 0, .035)); sd = Vector((d.y, -d.x, 0)); tube(wh, [(c - sd * .03, .035), (c + sd * .03, .035)], n=3, up=d)
lathe(m, [(.1, .05), (.16, .05), (.17, .03), (.4, .028)], n=4); pbox(m, (-.1, -.12, .4), (.1, .12, .44))
le = P.part('leather', Sheet(grad=.3, noise=.1), '#1c1c22', island=(60, 50)); SEAT, BACK = (0, 0, 1, .35), (0, .35, 1, 1)
P.area('leather', SEAT, Sheet(grad=.35, noise=.1).line(.2, 0, .2, 1, -.25, 1).line(.8, 0, .8, 1, -.25, 1).line(.2, .5, .8, .5, -.2, 1))
bs = Sheet(grad=.3, round_=.3, noise=.1)
for v in (.25, .4, .55): bs.line(.38, v, .62, v, -.22, 1)
P.area('leather', BACK, bs)
prof = lambda y, k=1.0: [Vector((x * k, y, z)) for x, z in ((-.2, .44), (.2, .44), (.27, .47), (.27, .57), (.17, .53), (0, .5), (-.17, .53), (-.27, .57), (-.27, .47))]
skin(le, [prof(-.26, .92), prof(.22)], SEAT, cap0=sub(SEAT, .3, .1, .7, .4))
lathe(le, [(.48, .2, .05, (0, .22)), (.8, .25, .055, (0, .28)), (1.02, .29, .055, (0, .32)), (1.14, .2, .05, (0, .345)), (1.34, .15, .045, (0, .38)), (1.37, .1, .03, (0, .385))], n=6, sq=.6, rect=BACK, cap1=sub(BACK, .4, .9, .6, 1))
ac = P.part('accent', Sheet(grad=.3, noise=.1), '#d82030', island=(20, 30))
for sg in (-1, 1): ac.face([(sg * .13, .163, .5), (sg * .19, .163, .5), (sg * .245, .255, 1.0), (sg * .185, .255, 1.0)], [(0, 0), (1, 0), (1, 1), (0, 1)])
tube(ac, [((-.1, .3, 1.22), 0), ((-.085, .29, 1.22), .05, .055), ((.085, .29, 1.22), .05, .055), ((.1, .3, 1.22), 0)], n=4, up=(0, -1, 0))
pl = P.part('plastic', Sheet(grad=.4, noise=.08), '#2c2c32', island=(16, 16))
for sg in (-1, 1): beam(pl, (sg * .29, .05, .46), (sg * .31, .05, .68), .04, .06, caps=(False, False)); pbox(pl, (sg * .31 - .04, -.12, .68), (sg * .31 + .04, .16, .715))
P.finish(describe='gaming chair, five-star foot with casters, gas lift, bucket seat with raised side bolsters, tall racing back with shoulder wings and two stripes, head cushion, two armrests',
         tags=['gaming chair', 'chair', 'racing chair', 'office chair', 'seat', 'streamer', 'desk', 'floor'], solid=None, made_for='streamer room template', offcentre=True)
