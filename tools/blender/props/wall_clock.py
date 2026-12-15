import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

F = (0, -1, 0); C = .16


def build(R):                                                    # hangs on a wall: the back (+Y) is the wall side
    R.part('wood', '#6a4426').loft([ring((0, .03, C), .16, n=8, t=F), ring((0, -.02, C), .16, n=8, t=F), ring((0, -.02, C), .13, n=8, t=F), ring((0, -.005, C), .125, n=8, t=F)],
                                   'rim', caps=(True, False))                                                       # octagonal case with a sunk dial
    R.part('dial', '#f0ead8', mat='card').poly(ring((0, -.005, C), .125, n=8, t=F), 'dial', out=F, dens=2)
    h = R.part('hands', '#202020', mat='metal')
    for deg, L, w in ((300, .065, .011), (60, .10, .007)):       # hour and minute hand
        a = math.radians(deg); d = Vector((math.sin(a), 0, math.cos(a))); p = Vector((d.z, 0, -d.x)); o = Vector((0, -.012, C))
        h.poly([o - p * w - d * .012, o + p * w - d * .012, o + p * w * .4 + d * L, o - p * w * .4 + d * L], 'hand', out=F)
    h.poly(ring((0, -.014, C), .013, n=4, t=F), 'hub', out=F)


def paint(T):
    d = T('dial', 'dial')
    for i in range(12):
        a = math.radians(i * 30); d.dot(.5 + .4 * math.sin(a), .5 - .4 * math.cos(a), 1.3 if i % 3 == 0 else .7, .45)     # hour marks
    d.ring(.5, .5, min(d.w, d.h) * .47, .8)
    T('wood', 'rim').row(1).mul(1.1)


prop('wall_clock', build, paint, tex=(64, 64), budget=(40, 170),
     describe='octagonal wall clock, eight-sided wooden case with a sunk round dial, hour marks, hour hand and minute hand',
     tags=['clock', 'wall clock', 'time', 'octagon', 'wall', 'decoration'], mount='wall')
