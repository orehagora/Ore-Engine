# p_braids: hair donor, TWIN braids, one over each shoulder (see _p_hair_braid.py).
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_braid import make
make("p_braids", [(1, "L"), (-1, "R")])
