# Cut gem, point down: ten-sided brilliant cut with a flat table, a crown of kite facets, a thin girdle and a deep
# pavilion of triangle facets down to the point; every facet has its own tone.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('gem', 'pickup', tex=(64, 32), budget=(90, 170))
g = P.part('gem', 'ramp', '#28a4e0', island=(64, 32), edge=0, base='plain', lo=-.42, hi=.3, steps=6)
N = 10; C = (0, 0, .2); rg = lambda z, r, half: hring((0, 0, z), r, n=N, phase=.5 + (.5 if half else 0))
def anti(A, B):
    """triangle facets between two rings where B[i] lies between A[i] and A[i + 1]"""
    for i in range(N): lit(g, [A[i], A[(i + 1) % N], B[i]], C, 6, jit=1); lit(g, [B[i], B[(i + 1) % N], A[(i + 1) % N]], C, 6, jit=1)
A, G0, G1, Cn, Tb = rg(.11, .105, 1), rg(.22, .17, 0), rg(.245, .17, 0), rg(.3, .125, 1), rg(.335, .08, 0)
lskin(g, [[Vector((0, 0, 0))], A], C, 6, jit=1); anti(G0, A); lskin(g, [G0, G1], C, 6); anti(G1, Cn); anti(Tb, Cn); lit(g, Tb, C, 6)
P.finish(describe='cut gem with the point down, ten-sided brilliant cut: flat table, crown of kite facets, thin girdle, deep pavilion of triangle facets',
         tags=['gem', 'jewel', 'diamond', 'crystal', 'ruby', 'emerald', 'collectible', 'treasure'], solid=None, made_for='any game: a rarer collectible')
