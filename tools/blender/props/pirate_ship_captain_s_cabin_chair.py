# Captain's chair for the "pirate ship captain's cabin" room (the sitter faces -Y = Ore +z, toward the webcam):
# two tall square back posts with brass pyramid finials, an arched carved crest board between them (crossed blades
# painted on it), a tall padded back panel and a thick seat cushion (red, studded edges painted), chunky flat arms on
# square front legs ending in blocky knuckles, an apron under the seat. Seat top about 0.52 m, top of finials 1.45 m.
#   blender -b --factory-startup --python tools\blender\props\pirate_ship_captain_s_cabin_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

NAME = 'pirate_ship_captain_s_cabin_chair'
X = .34          # post centre lines
YB, YF = .26, -.27  # back and front post lines


def sq(c, hw, hd=None):
    """Square section ring at height c[2] (bl, fl, fr, br as rect())."""
    hd = hw if hd is None else hd
    return rect(c[0] - hw, c[1] - hd, c[0] + hw, c[1] + hd, c[2])


def build(R):
    w = R.part('wood', '#5a3418'); m = R.part('metal', '#c09040'); c = R.part('cushion', '#7a1c1c')
    for s in (-1, 1):
        x = s * X
        w.loft([sq((x, YB, 0), .045), sq((x, YB, 1.30), .05)], 'post', caps=(False, False), colnames='lfrb')       # back post
        m.loft([sq((x, YB, 1.30), .062), sq((x, YB, 1.335), .062), [Vector((x, YB, 1.46))]], 'finial', caps=(True, False))
        w.loft([sq((x, YF, 0), .042), sq((x, YF, .62), .045)], 'leg', caps=(False, False), colnames='lfrb')       # front leg
        w.box((x - .055, YF - .1, .62), (x + .055, YB, .69), 'arm', faces='lfrtu')                              # flat arm
        w.box((x - .065, YF - .12, .58), (x + .065, YF - .02, .715), 'knuckle', faces='lfrbt')                   # blocky arm end
    # apron round the seat (front and sides in one strip)
    w.box((-X, YF, .30), (X, YB, .42), 'apron', faces='lfrt')
    # crest: an arched board between the posts, 6 cm thick, arch rising to the middle
    top = [(-X + .03, 1.13), (-X + .03, 1.25), (-.2, 1.30), (0, 1.36), (.2, 1.30), (X - .03, 1.25), (X - .03, 1.13)]
    fr = [Vector((x, YB - .03, z)) for x, z in top]; bk = [Vector((x, YB + .03, z)) for x, z in top]
    w.poly(fr, 'crest', out=(0, -1, 0)); w.poly(bk[::-1], 'crest_b', out=(0, 1, 0))
    for i in range(1, len(top) - 2):   # the arched top edge
        w.quad([fr[i], fr[i + 1], bk[i + 1], bk[i]], 'crest_e')
    # back panel: padded, between the posts from the seat to the crest
    sec = pillow(.58, .10, r=.3)
    c.loft([contour((0, YB - .01, z), [(a, b * k) for a, b in sec], 'z') for z, k in ((.52, .8), (.56, 1), (1.10, 1), (1.13, .8))], 'back', caps=(False, False))
    # seat cushion: puffed, over the apron, a little past the front
    c.loft([contour((x, -.02, .475), [(a * k, b * k) for a, b in pillow(.60, .12, r=.3)], 'x') for x, k in ((-.31, .85), (-.29, 1), (.29, 1), (.31, .85))], 'seat', caps=(True, True))


def paint(T):
    for n in ('post', 'leg', 'arm', 'knuckle', 'apron'):
        q = T('wood', n)
        for x in (.2, .45, .7, .9): q.vline(x, .86)
    T('wood', 'knuckle').mul(1.05)
    cr = T('wood', 'crest')                                     # crossed blades carved/painted on the crest front
    cr.frame(.04, .25, .96, .96, m=.7, hi=1.12)
    cr.line(.3, .9, .7, .32, .55); cr.line(.31, .9, .71, .32, .55)
    cr.line(.7, .9, .3, .32, .55); cr.line(.69, .9, .29, .32, .55)
    cr.line(.36, .8, .44, .86, 1.35); cr.line(.64, .8, .56, .86, 1.35)     # bright guards
    b = T('cushion', 'back')                                    # studded edge: a dotted brass line round the panel
    for k in range(9):
        b.dot((k + .5) / 9, .06, 1.0, 1.4); b.dot((k + .5) / 9, .94, 1.0, 1.4)
    b.frame(.02, .03, .98, .97, m=.8, hi=1.06)
    s = T('cushion', 'seat')
    for k in range(10): s.dot((k + .5) / 10, .9, 1.0, 1.35)
    T('cushion', 'seat').grad(1.06, .9)
    f = T('metal', 'finial'); f.grad(1.15, .85)


prop(NAME, build, paint, tex=(128, 128), budget=(120, 300),
     describe="tall carved captain's chair, square back posts with pointed pyramid finials, arched crest board with crossed blades, tall padded back panel and thick seat cushion with studded edges, chunky flat arms ending in blocky knuckles on square legs",
     tags=['chair', 'captain chair', 'throne', 'armchair', 'pirate', 'captain', 'ship', 'cabin', 'wooden chair', 'cushion', 'seat', 'streamer', 'desk'])
made_for(NAME, "pirate ship captain's cabin streaming room")
