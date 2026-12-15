# p_glasses_square: square-framed glasses, build_p_glasses.py with SHAPE = 'square' (shares p_glasses' painted sheet).
import os
SHAPE = 'square'
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build_p_glasses.py')).read())
