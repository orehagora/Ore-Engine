# p_knighthelm_open: the open-faced version of build_p_knighthelm.py (same shell, face open, no visor).
import os
OPEN = True
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build_p_knighthelm.py')).read())
