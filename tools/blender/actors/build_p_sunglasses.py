# p_sunglasses: dark sunglasses, build_p_glasses.py with SHAPE = 'sun' (shares p_glasses' painted sheet).
import os
SHAPE = 'sun'
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'build_p_glasses.py')).read())
