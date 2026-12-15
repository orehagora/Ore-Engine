# Oil drum: straight steel drum with two rolled hoops, a raised rim at each end, a sunken lid with a bung cap.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('oil_drum', tex=(64, 64), budget=(90, 170))
b = P.part('body', Sheet(grad=.4, noise=.14, streak=.15).rect(0, .44, 1, .58, .16).line(0, .44, 1, .44, -.2, 1).line(0, .58, 1, .58, -.2, 1), '#2a5aa8', island=(70, 44))
R = lathe(b, [(0, .29), (.3, .29), (.32, .325), (.34, .29), (.56, .29), (.58, .325), (.6, .29), (.9, .29)], n=8)
l = P.part('lid', 'metal', '#8a9098', island=(30, 30), streak=.15)
skin(l, [R[-1], hring((0, 0, .9), .27, n=8), hring((0, 0, .87), .27, n=8)], (0, 0, 1, .2), cap1=(0, .2, 1, 1))
c = P.part('cap', Sheet(grad=.4), '#d8d8d0', island=(10, 8))
lathe(c, [(.87, .05), (.9, .05)], n=6, c=(.14, .08), cap1=FULL)
P.finish(describe='steel oil drum, straight sides with two rolled hoops, raised rims, sunken lid with a bung cap',
         tags=['oil drum', 'drum', 'barrel', 'fuel', 'steel', 'racing', 'pit', 'city', 'industrial', 'explosive', 'dock'], solid=[.6, .9, .6],
         made_for='racing pits and city industrial areas: obstacle, explosive drum')
