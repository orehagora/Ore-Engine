# p_buzz: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# BUZZ CUT / FADE: a tight cap about 1 cm thick, the hairline clean and visible high on the forehead, the sides and
# back cropped flatter still (the fade is painted: darker on top, the skin showing through low on the sides).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish

K = donor('p_buzz')
K.hair(front=.75, side=.48, back=.22, fringe=0, side_len=0, back_len=0, thick=.2, lift=.11, crop=1, jitter=0, seed=1, sub=3,
       color='#2a2422')
finish(K)
