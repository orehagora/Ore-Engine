# Submarine control console: a steel cabinet with two proud doors, a sloped switch shelf on top of it, an upright gauge
# panel behind with two round dials, a row of lit indicator lamps and a capping lip. Front = +z in Ore (built through O()).
#   blender -b --factory-startup --python tools\blender\props\submarine_control_room_console.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

W = .28   # half width


def build(R):
    st = R.part('metal', '#68705e'); dial = R.part('dial', '#c8c0a8'); lamp = R.part('glow_lamp', '#d0a050')
    # cabinet and the two doors standing 2 cm proud
    st.box(O(-W, .05, .2), O(W, .62, -.25), 'cabinet', faces='lfr')
    st.box(O(-W + .02, 0, .17), O(W - .02, .05, -.25), 'plinth', faces='lfr')   # recessed kick plinth
    for x0, x1 in ((-W + .025, -.012), (.012, W - .025)):
        st.quad([O(x0, .08, .22), O(x1, .08, .22), O(x1, .58, .22), O(x0, .58, .22)], 'door', out=O(0, 0, 1))
    # sloped switch shelf: front edge over the doors, rising to the panel
    st.box(O(-W - .01, .6, .25), O(W + .01, .66, .1), 'lip', faces='lfrt')
    st.poly([O(-W, .66, .2), O(W, .66, .2), O(W, .8, -.05), O(-W, .8, -.05)], 'deck', uvs=[(0, 0), (1, 0), (1, 1), (0, 1)], out=O(0, 1, 1))
    for s in (-1, 1): st.poly([O(s * W, .62, .2), O(s * W, .66, .2), O(s * W, .8, -.05), O(s * W, .62, -.05)], 'deck_side', out=O(s, 0, 0))
    # upright gauge panel and its cap
    st.box(O(-W, .8, -.05), O(W, 1.46, -.25), 'panel', faces='lfr')
    st.box(O(-W - .015, 1.46, -.03), O(W + .015, 1.52, -.25), 'cap', faces='lfrt')
    # two round dials 2 cm proud, a lamp strip below them
    for x, y in ((-.15, 1.3), (0, 1.3), (.15, 1.3), (-.08, 1.14), (.08, 1.14)):   # small round dials
        dial.poly([O(x + .055 * math.cos(math.radians(a)), y + .055 * math.sin(math.radians(a)), -.03) for a in range(0, 360, 60)], 'dial', out=O(0, 0, 1))
    for x in (-.17, -.11, .11, .17):   # a few small indicator lights
        lamp.quad([O(x - .022, .93, -.035), O(x + .022, .93, -.035), O(x + .022, .975, -.035), O(x - .022, .975, -.035)], 'lamp', out=O(0, 0, 1))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'metal':
                if name == 'door':
                    c.frame(.06, .06, .94, .94, m=.6, hi=1.15); c.rect(.75, .42, .86, .58, .55)   # pull
                elif name == 'deck':   # toggle switches in a row, a dark slot each
                    for i in range(6): c.rect(.08 + i * .15, .35, .14 + i * .15, .7, .45); c.rect(.09 + i * .15, .25, .13 + i * .15, .4, 1.35)
                elif name == 'panel':
                    q = c.col('f'); q.frame(.03, .03, .97, .97, m=.62, hi=1.12)
                    for x in (.05, .95):
                        for y in (.05, .5, .95): q.dot(x, y, 1.2, .6, hi=1.4)
                elif name == 'cabinet': c.col('f').frame(m=.7)
                else: c.grad(1.08, .88)
            elif part == 'dial':   # hour ticks, a needle, dark rim
                c.ring(.5, .5, min(c.w, c.h) * .46, .45, 1.6)
                for k in range(8):
                    a = math.radians(k * 45); c.dot(.5 + .36 * math.cos(a), .5 + .36 * math.sin(a), .8, .55)
                c.line(.5, .5, .28, .3, .35)
            elif part == 'glow_lamp': c.frame(m=.5)


prop('submarine_control_room_console', build, paint, tex=(128, 128), budget=(50, 140),
     describe='steel control console: cabinet with two proud doors, a sloped switch shelf, an upright gauge panel with two round dials and a strip of lit indicator lamps, a capping lip',
     tags=['console', 'control', 'panel', 'gauge', 'dial', 'cabinet', 'submarine', 'steel', 'switches'], mount='floor')
