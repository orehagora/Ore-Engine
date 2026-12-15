# Park swing set: an A-frame of steel tubes at each end with a top bar, two swings hanging on chains (each swing seat and
# its chains are one part with the pivot at the top bar: swing it about X).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('swing_set', 'level_piece', tex=(64, 64), budget=(90, 220))
L, H = 1.6, 2.2
m = P.part('frame', 'metal', '#3a8a5a', island=(30, 50), streak=.2)
for x in (-L, L):
    for sg in (-1, 1): tube(m, [((x, sg * .8, 0), .04), ((x, 0, H), .04)], n=5)
tube(m, [((-L - .05, 0, H), .045), ((L + .05, 0, H), .045)], n=5, up=(0, 1, 0))
for k, x in enumerate((-.6, .6)):
    nm = 'swing_%d' % k
    s = P.part(nm, Sheet(grad=.2, noise=.06).rect(0, 0, .04, 1, -.3), '#2a2c30', pivot=(x, 0, H), island=(20, 30)) if k == 0 else P.part(nm, None, '#2a2c30', pivot=(x, 0, H), share='swing_0')
    pbox(s, (x - .25, -.12, .45), (x + .25, .12, .5))
    for dx in (-.22, .22):
        for dy in (-.01, .01): quad(s, [(x + dx - .01, dy, .5), (x + dx + .01, dy, .5), (x + dx + .01, dy, H), (x + dx - .01, dy, H)][::(1 if dy < 0 else -1)])
P.finish(describe='park swing set, steel A-frames at each end with a top bar, two flat seat swings hanging on chains',
         tags=['swing', 'swing set', 'playground', 'park', 'school', 'horror', 'town', 'kids'], solid=None, made_for='parks and school playgrounds; swing the swing parts about X')
