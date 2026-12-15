# b_dress: a young woman's knee dress (fitted bodice, white round collar with a ribbon, short puffed sleeves, flared
# skirt) for prompts that say "dress". The body, sleeves and skirt are s_maid's build unchanged; only the paint differs
# (no apron: torso and skirt repainted by Worker in the kept layout) and the frilled collar is named `frill_collar`, so a
# dress colour leaves it white. Built from build_s_maid.py so a change there reaches both.
import os
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, 'build_s_maid.py')
code = open(SRC).read().replace("'s_maid'", "'b_dress'").replace("K.part('collar'", "K.part('frill_collar'")
exec(compile(code, SRC, 'exec'), {'__file__': SRC, '__name__': '__main__'})
