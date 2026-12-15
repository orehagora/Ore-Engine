import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    R.part('wood', '#2a2420').box((-.10, -.11, 0), (.10, .11, .32), 'cab')
    c = R.part('cone', '#18181c', mat='rubber'); F = (0, -1, 0)
    c.loft([ring((0, -.11, .11), .078, n=8, t=F), ring((0, -.124, .11), .072, n=8, t=F), ring((0, -.108, .11), .03, n=8, t=F)], 'woofer', caps=(False, True))    # rim stands out, cone sinks in
    c.loft([ring((0, -.11, .245), .036, n=6, t=F), ring((0, -.119, .245), .032, n=6, t=F), ring((0, -.113, .245), .012, n=6, t=F)], 'tweeter', caps=(False, True))


def paint(T):
    f = T('wood', 'cab').col('f'); f.frame(.04, .02, .96, .98, m=.8)
    for x, y in ((.1, .05), (.9, .05), (.1, .95), (.9, .95)): f.dot(x, y, .8, .6)
    w = T('cone', 'woofer'); w.row(0).mul(1.25); w.row(1).grad(.95, .7)       # bright surround, dark cone
    t = T('cone', 'tweeter'); t.row(0).mul(1.25); t.row(1).grad(.95, .72)


prop('speaker', build, paint, tex=(64, 64), budget=(40, 170),
     describe='bookshelf loudspeaker, upright box cabinet, large round woofer cone and small tweeter on the front',
     tags=['speaker', 'loudspeaker', 'audio', 'music', 'desk'], mount='surface')
