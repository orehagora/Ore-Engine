import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    p = R.part('plastic', '#b8b0a0')
    p.tube([((0, .20, .23), .12, .10), ((0, .02, .235), .19, .16), ((0, -.14, .235), .205, .175), ((0, -.19, .235), .205, .175)], 'body', n=4, rect=True, caps=(True, 'bezel'))
    p.box((-.11, -.10, 0), (.11, .12, .025), 'foot'); p.box((-.07, -.05, .025), (.07, .08, .065), 'neck', faces='lfrb')
    s = R.part('glow_screen', '#5a6ac8', mat='glass')
    q = [(-.165, -.192, .115), (.165, -.192, .115), (.165, -.192, .375), (-.165, -.192, .375)]; c = (0, -.203, .245); uv = [(0, 0), (1, 0), (1, 1), (0, 1)]
    for i in range(4): s.poly([q[i], q[(i + 1) % 4], c], 'screen', uvs=[uv[i], uv[(i + 1) % 4], (.5, .5)], out=(0, -1, 0))   # bulging tube face


def paint(T):
    b = T('plastic', 'bezel'); b.frame(.07, .05, .93, .84, m=.7, hi=None, fill=.86)
    b.dot(.82, .93, 1.3, .6); b.dot(.72, .93, 1.0, .7); b.hline(.93, .8, .1, .4)
    top = T('plastic', 'body').col(1); top.sub(.2, .08, .8, .45).stripes(5, .78)        # cooling slots on top
    for c in (0, 2): T('plastic', 'body').col(c).sub(.2, .1, .8, .4).stripes(4, .85)
    s = T('glow_screen', 'screen'); s.stripes(max(2, s.h // 2), .9)                      # scanlines


prop('crt_monitor', build, paint, tex=(128, 64), budget=(40, 170),
     describe='old CRT tube monitor, boxy casing tapering to a smaller back, thick front bezel, bulging glass screen, small swivel foot',
     tags=['monitor', 'crt', 'screen', 'television', 'retro', 'computer', 'desk'], mount='surface')
