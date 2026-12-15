# p_bob: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# CHIN-LENGTH BOB: straight hair ending level with the jaw all round, full at the sides, a blunt straight fringe at the
# brows (a low rim with no points: the kit's way to a blunt edge), the ends turned in a little.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish

K = donor('p_bob', woman=True)
K.hair(front=.62, side=.1, back=.1, fringe=0, side_len=.03, back_len=.03, thick=.22, lift=.1, jitter=0, clump=1,
       curl=.3, flare=.06, seed=1, color='#5a4636')
finish(K)
