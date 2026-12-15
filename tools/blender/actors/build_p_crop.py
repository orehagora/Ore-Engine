# p_crop: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# SHORT MESSY MAN'S CROP (try 3, after the judge: "too small and sparse, reads as thinning"): a full 4-6 cm cap sitting
# low on the forehead and temples (clear of the brows, no fringe over the eyes), sides covering down to the ears, and
# 13 big tousled tufts pulled out of the shell, each leaning its own way.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish

K = donor('p_crop')
K.hair(front=.74, side=.42, back=.2, fringe=.07, side_len=.04, back_len=.05, thick=.26, lift=.16, clump=2, jitter=.5,
       crop=.45, show_brows=True, seed=2, color='#5a4636')
for yaw, h, ln, sw in ((0, .86, .045, (0, -.035, .012)), (28, .88, .042, (.025, -.015, .01)), (-28, .88, .042, (-.025, -.01, .01)),
                       (-58, .86, .038, (-.03, .01, .004)), (58, .86, .038, (.03, .012, .004)), (8, .98, .05, (.015, .025, .015)),
                       (-25, .96, .045, (-.02, .015, .012)), (40, .95, .045, (.022, .02, .01)), (95, .78, .035, (.02, .018, 0)),
                       (-95, .78, .035, (-.02, .018, 0)), (140, .88, .042, (.015, .035, .005)), (-140, .88, .042, (-.015, .035, .005)),
                       (180, .78, .038, (0, .03, -.006))):
    K.hair_spike(yaw, h, ln * .7, sw)  # lower tufts lying over: tall ones read as a punk crest
finish(K)
