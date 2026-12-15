# A smooth plaster wall face, 2.0 x 2.5 m, facing -Y (stand it 2 cm in front of a wall box): one quad whose texture is
# soft clay-plaster mottling that wraps at every edge, so panels side by side run on without a seam. No lines, no grid.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *


def build(R):
    p = R.part('plaster', '#c9c0a6')
    p.quad([(-1.0, 0, 0), (1.0, 0, 0), (1.0, 0, 2.5), (-1.0, 0, 2.5)], 'face', out=(0, -1, 0))


def paint(T):
    np = T.np; c = T('plaster', 'face'); h, w = c.a.shape
    r = np.random.RandomState(11)
    f = np.fft.fft2(r.rand(h, w) - .5)
    ky = np.fft.fftfreq(h)[:, None]; kx = np.fft.fftfreq(w)[None, :]
    big = np.real(np.fft.ifft2(f * np.exp(-(kx ** 2 + ky ** 2) / (2 * .05 ** 2))))     # wrapped blur: tiles seamlessly
    fine = np.real(np.fft.ifft2(f * np.exp(-(kx ** 2 + ky ** 2) / (2 * .25 ** 2))))
    big /= np.abs(big).max(); fine /= np.abs(fine).max()
    c.a[...] = 1.0 + .12 * big + .03 * fine
    tile = c.a.copy(); assert abs(tile[0] - tile[-1]).mean() < .05 and abs(tile[:, 0] - tile[:, -1]).mean() < .05  # edges meet


prop('japanese_tea_room_plaster', build, paint, tex=(64, 64), budget=(2, 4),
     describe='flat smooth plaster wall face, soft clay mottling that tiles seamlessly',
     tags=['wall', 'plaster', 'panel', 'japanese', 'clay wall', 'surface'], mount='wall')
made_for('japanese_tea_room_plaster', 'japanese tea room streaming room')
