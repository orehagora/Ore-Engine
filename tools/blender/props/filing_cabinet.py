# Filing cabinet: a tall steel four-drawer cabinet, each drawer with a handle and a label slot, the third drawer pulled
# half open with folders showing.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('filing_cabinet', 'prop', tex=(64, 64), budget=(60, 170))
b = P.part('body', 'sheet', '#7a8a7a', island=(40, 50), grad=.3)
pbox(b, (-.25, -.3, 0), (.25, .3, 1.35), skip='f')
dr = P.part('drawer', Sheet(grad=.2, noise=.06).outline(.04, .06, .96, .94, -.25, 1).rect(.35, .62, .65, .72, -.45).rect(.4, .78, .6, .86, .25), '#8a9a8a', island=(30, 30))
for k, z in enumerate((.02, .35, .68, 1.01)):
    o = .25 if k == 2 else 0
    pbox(dr, (-.24, -.3 - o, z), (.24, -.27 - o, z + .32), skip='t')
    if o: pbox(dr, (-.23, -.55, z + .02), (-.21, -.3, z + .3), skip='t'); pbox(dr, (.21, -.55, z + .02), (.23, -.3, z + .3), skip='t')
f = P.part('folders', Sheet(grad=.1, noise=.08).grid(0, 0, 1, 1, 6, 1, -.2, .2, 1), '#d8c890', island=(20, 14))
quad(f, [(-.2, -.5, 1.0), (.2, -.5, 1.0), (.2, -.32, 1.0), (-.2, -.32, 1.0)])
P.finish(describe='filing cabinet, tall steel four-drawer cabinet with handles and label slots, one drawer pulled half open showing folders',
         tags=['filing cabinet', 'cabinet', 'office', 'drawers', 'hospital', 'horror', 'archive', 'metal'], solid=[.5, 1.35, .6], made_for='offices, archives and horror interiors')
