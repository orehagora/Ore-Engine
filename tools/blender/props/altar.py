# Ritual altar: a broad stone table block with an overhanging top slab on a two-step plinth, a carved ring of runes on
# the front, a ragged cloth runner draped over the top and down the front, a stone bowl in the middle and two candle
# stubs with flames at the back corners.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('altar', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stone', 'blocks', '#7a7470', island=(64, 40), rows=3, cols=3)
pbox(s, (-1.1, -.7, 0), (1.1, .7, .15)); pbox(s, (-.95, -.58, .15), (.95, .58, .3))
FR = P.area('stone', (0, .5, .5, 1), 'mark', base='rock', glyph='ring')
pbox(s, (-.75, -.42, .3), (.75, .42, .95), sides=FR, skip='t')
pbox(s, (-.88, -.52, .95), (.88, .52, 1.08), sides=(.5, .5, 1, .6))
cl = P.part('cloth', Sheet(grad=.4, noise=.12).rect(0, 0, 1, .08, -.2).line(.3, 0, .3, 1, -.15, 1).line(.7, 0, .7, 1, -.15, 1), '#6a1a1a', island=(24, 50))
xs = [-.3, -.1, .1, .3]; zt = 1.085
pts = [(-.32, .52), (.32, .52), (.32, -.52), (-.32, -.52)]
quad(cl, [(-.32, -.53, zt), (.32, -.53, zt), (.32, .53, zt), (-.32, .53, zt)], (0, .5, 1, 1))
skin(cl, [[Vector((x, -.53 - .02 * (i % 2), zt - .55 + .05 * (i % 2))) for i, x in enumerate((-.3, -.1, .1, .3))],
          [Vector((x, -.545, zt - .02)) for x in (-.32, -.1, .1, .32)]], (0, 0, 1, .5), closed=False)
bw = P.part('bowl', 'rock', '#5a5654', island=(20, 16))
lathe(bw, [(zt, .1), (zt + .1, .2), (zt + .14, .19), (zt + .08, .14)], n=6, c=(0, .05), cap0=FULL)
c = P.part('candle', 'bone', '#e8e0c8', island=(14, 14), cracks=0); f = P.part('glow_flame', 'flame', '#ffb040', island=(10, 10), edge=0)
for x in (-.7, .7):
    lathe(c, [(zt, .05), (zt + .16, .045)], n=5, c=(x, .35), cap1=FULL)
    for a in (0, math.pi / 2):
        d = Vector((math.cos(a), math.sin(a), 0)) * .04; b = Vector((x, .35, zt + .17)); f.face([b - d, b + d, b + Vector((0, 0, .1))], [(0, 0), (1, 0), (.5, 1)])
P.finish(describe='ritual altar, broad stone table block with an overhanging top slab on a two-step plinth, carved rune ring on the front, ragged cloth runner draped over the top and down the front, stone bowl and two candle stubs',
         tags=['altar', 'shrine', 'ritual', 'sacrifice', 'temple', 'horror', 'dark fantasy', 'cult', 'crypt', 'dungeon'], solid=[2.2, 1.3, 1.4],
         made_for='crypts, cult temples and dungeon boss rooms')
