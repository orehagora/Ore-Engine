import os, sys; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _common import *

def build(K, M):
    f = K.part('frame', None, (0, 0, .15), uv='front', color='#404048')
    box(f, (-.09, -.09, 0), (.09, .09, .035)); box(f, (-.1, -.1, .24), (.1, .1, .265)); box(f, (-.085, -.085, .265), (.085, .085, .33), taper=.3)
    for sx in (1, -1):
        for sy in (1, -1): f.face([(sx * .085, sy * .07, .035), (sx * .07, sy * .085, .035), (sx * .07, sy * .085, .24), (sx * .085, sy * .07, .24)], [(.52, 0), (.6, 0), (.6, 1), (.52, 1)])  # corner posts
    box(K.part('glow_light', 'frame', (0, 0, .14), uv='front', color='#ffb040'), (-.07, -.07, .035), (.07, .07, .24))
    h = K.part('handle', 'frame', (0, 0, .33), uv='front', color='#404048')
    for q in ([(-.055, 0, .31), (-.04, 0, .31), (-.04, 0, .39), (-.055, 0, .39)], [(.04, 0, .31), (.055, 0, .31), (.055, 0, .39), (.04, 0, .39)], [(-.055, 0, .39), (.055, 0, .39), (.055, 0, .405), (-.055, 0, .405)]): h.face(q)

def paint(P):
    P.boxfill('frame', 'metal', streak=.3, base=.85)
    P.boxfill('glow_light', 'glow', base=1.0, drop=0, rim=.12)
    x, y, w, h = P.rect('glow_light'); P.on('glow_light')
    for u in (.25, .625): c = P.uv('glow_light', u, .4); P.spot(c, w * .05, 250, blur=.8, ry=h * .22, alpha=.8)  # the flame shows through the panes
    P.on(None); P.fill('handle', 'metal', rim=.2)

run(__file__, 'lantern', 'pickup', build, paint, 'square carry lantern: flat base, four corner posts around a glowing box of light, peaked roof and a swinging wire handle on top',
    ['lantern', 'lamp', 'light', 'torch', 'glow', 'collectible'], rig='rigid_parts', tex=(64, 64))
