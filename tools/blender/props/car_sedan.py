# Sedan: three-box family car, four doors, bonnet and boot, wheels as separate spinning parts. Nose at +Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('car_sedan', tex=(128, 128), budget=(250, 450))
st = [(-2.2, .34, .70, .84, .76, .64), (-2.02, .24, .76, .92, .86, .72), (-1.0, .22, .80, .94, .87, .72), (0, .22, .80, .94, .87, .72),
      (.9, .22, .80, .93, .87, .72), (1.9, .24, .70, .80, .85, .70), (2.2, .34, .60, .70, .76, .62)]
car(P, st, ((-1.45, 1.0, .92, .71), (-.8, .3, 1.42, .6)), wx=.78, wy=(-1.32, 1.36), wr=.31, tint='#3c6ea8', doors=(-.95, -.02, .92))
P.finish(describe='four-door sedan family car, three-box shape with bonnet, cabin and boot, four separate wheels, bumpers and side mirrors',
         tags=['car', 'sedan', 'vehicle', 'city', 'traffic', 'drive', 'open world', 'road', 'parked'], solid=[1.8, 1.4, 4.4],
         made_for='open world city: traffic and drivable cars', nose=True)
