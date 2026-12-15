# Scoreboard: a wide boxed panel on two tall legs with braces, a dark face showing two big glowing scores and a clock
# in segment digits with HOME / AWAY name plates above, a hooded top edge.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('scoreboard', 'level_piece', tex=(128, 64), budget=(90, 170))
HX, Z0, Z1, D = 2.0, 3.0, 5.0, .25
SEG = {0: 'abcdef', 1: 'bc', 2: 'abged', 3: 'abgcd', 4: 'fgbc', 5: 'afgcd', 7: 'abc', 8: 'abcdefg'}
def digit(S, u, v, w, h, n):
    L = dict(a=(0, 1, 1, 1), b=(1, 1, 1, .5), c=(1, .5, 1, 0), d=(0, 0, 1, 0), e=(0, 0, 0, .5), f=(0, .5, 0, 1), g=(0, .5, 1, .5))
    for k in SEG[n]: a, b, c, d = L[k]; S.line(u + a * w, v + b * h, u + c * w, v + d * h, .45, 2.4)
f = P.part('frame', 'sheet', '#2a3a5a', island=(60, 40), grad=.3)
pbox(f, (-HX, -D, Z0), (HX, D, Z1))
lg = P.part('leg', 'metal', '#6a6e72', island=(20, 50), streak=.2)
for x in (-1.4, 1.4):
    beam(lg, (x, 0, 0), (x, 0, Z0 + .1), .16, .16)
    beam(lg, (x, 0, 1.2), (x * .35, 0, Z0), .07, .07)
S = Sheet(grad=.15, noise=.04).rect(0, 0, 1, 1, -.55)
digit(S, .08, .14, .08, .42, 3); digit(S, .2, .14, .08, .42, 1); digit(S, .72, .14, .08, .42, 2); digit(S, .84, .14, .08, .42, 4)
digit(S, .41, .3, .045, .24, 4); digit(S, .47, .3, .045, .24, 5); digit(S, .53, .3, .045, .24, 0); S.rect(.395, .26, .605, .6, -.05)
S.rect(.06, .7, .34, .88, .2).rect(.66, .7, .94, .88, .2)
g = P.part('glow_face', S, '#ffcc40', island=(100, 50), edge=0)
quad(g, [(-HX + .12, -D - .015, Z0 + .12), (HX - .12, -D - .015, Z0 + .12), (HX - .12, -D - .015, Z1 - .12), (-HX + .12, -D - .015, Z1 - .12)])
quad(f, [(-HX - .05, -D - .25, Z1 + .02), (HX + .05, -D - .25, Z1 + .02), (HX + .05, D, Z1 + .12), (-HX - .05, D, Z1 + .12)])
P.finish(describe='stadium scoreboard, wide boxed panel on two tall legs with braces, dark face with two big glowing segment scores and a clock, name plates above, hooded top edge',
         tags=['scoreboard', 'score', 'sports', 'stadium', 'arena', 'display', 'clock', 'pitch', 'race'], solid=[4.1, 5.15, .8],
         made_for='sports arenas and stadium edges')
