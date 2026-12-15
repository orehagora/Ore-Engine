import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    p = R.part('plastic', '#1c1c20')
    arc = [(math.cos(math.radians(a)) * .095, 0, .10 + math.sin(math.radians(a)) * .095) for a in range(-15, 196, 30)]
    p.tube([(c, .007, .018) for c in arc], 'band', n=4, rect=True)                     # head band, an arch
    c = R.part('cushion', '#a02028')
    for sx in (-1, 1):
        p.tube([((sx * .075, 0, .055), .045, .05), ((sx * .108, 0, .055), .038, .042)], 'cup', n=8, caps=(False, True))
        c.tube([((sx * .058, 0, .055), .04, .045), ((sx * .075, 0, .055), .048, .053)], 'pad', n=8, caps=(True, False))


def paint(T):
    T('plastic', 'cup_c').ring(.5, .5, 2.5, .7)
    T('cushion', 'pad_c').ring(.5, .5, 2, .72)
    T('plastic', 'band').hline(.5, .85)


prop('headphones', build, paint, tex=(64, 64), budget=(40, 170),
     describe='over-ear headphones standing on their ear cups, arched head band, two round ear cups with thick cushion pads',
     tags=['headphones', 'headset', 'audio', 'gaming', 'streamer', 'desk'], mount='surface')
