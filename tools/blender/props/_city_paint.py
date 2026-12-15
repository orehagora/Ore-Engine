# Grey painter for the city / racing pack: python _city_paint.py <out folder>
# Same job as _level_paint.py (it reuses its materials and main), plus two materials:
#   sheet: a smooth painted panel with drawn detail. ops (all in the area's own 0..1 coordinates, v UP, values are
#          brightness offsets from the base grey, e.g. -.3 dark, +.2 light):
#            ['r', u0, v0, u1, v1, val, hi]      filled rectangle (hi: the upper 45% is lighter by hi, a window reflection)
#            ['o', u0, v0, u1, v1, val, w]       rectangle outline, w texture pixels wide
#            ['l', u0, v0, u1, v1, val, w]       line
#            ['e', u0, v0, u1, v1, val]          ellipse
#            ['p', [[u, v], ...], val]           polygon
#            ['g', u0, v0, u1, v1, cols, rows, val, fx, fy, hi]   grid of rectangles (windows, grille holes)
#            ['c', u0, v0, u1, v1, cols, rows, val]               checker of +val / -val
#   tyre:  a wheel seen flat: dark rubber, light rim with spoke gaps, hub cap.
import sys, os, math
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from PIL import Image, ImageDraw
import _level_paint as LP
S = LP.S


def sheet(W, H, seed, rnd, grad=.25, noise=.08, round_=0.0, streak=0.0, ops=(), **k):
    u, v = LP.uv(W, H)
    im = Image.fromarray((1 + grad * (.5 - v) - round_ * (2 * u - 1) ** 2).astype(np.float32)); d = ImageDraw.Draw(im)
    X = lambda a: a * (W - 1); Y = lambda b: (1 - b) * (H - 1)
    bx = lambda u0, v0, u1, v1: [min(X(u0), X(u1)), min(Y(v0), Y(v1)), max(X(u0), X(u1)), max(Y(v0), Y(v1))]
    px = lambda w: max(1, int(round(w * S)))
    def rect(b, val, hi=0):
        d.rectangle(b, fill=1 + val)
        if hi: d.rectangle([b[0], b[1], b[2], b[1] + (b[3] - b[1]) * .45], fill=1 + val + hi)
    for op in ops:
        t = op[0]
        if t == 'r': rect(bx(*op[1:5]), op[5], op[6] if len(op) > 6 else 0)
        elif t == 'o': d.rectangle(bx(*op[1:5]), outline=1 + op[5], width=px(op[6]))
        elif t == 'l': d.line([X(op[1]), Y(op[2]), X(op[3]), Y(op[4])], fill=1 + op[5], width=px(op[6]))
        elif t == 'e': d.ellipse(bx(*op[1:5]), fill=1 + op[5])
        elif t == 'p': d.polygon([(X(a), Y(b)) for a, b in op[1]], fill=1 + op[2])
        elif t == 'g':
            _, u0, v0, u1, v1, cols, rows, val, fx, fy, hi = op; cw, ch = (u1 - u0) / cols, (v1 - v0) / rows
            for i in range(cols):
                for j in range(rows):
                    cu, cv = u0 + (i + .5) * cw, v0 + (j + .5) * ch
                    rect(bx(cu - cw * fx / 2, cv - ch * fy / 2, cu + cw * fx / 2, cv + ch * fy / 2), val, hi)
        elif t == 'c':
            _, u0, v0, u1, v1, cols, rows, val = op; cw, ch = (u1 - u0) / cols, (v1 - v0) / rows
            for i in range(cols):
                for j in range(rows): rect(bx(u0 + i * cw, v0 + j * ch, u0 + (i + 1) * cw, v0 + (j + 1) * ch), val if (i + j) % 2 else -val)
    M = LP.fb(im, S * .2)
    return M + noise * (LP.nz(W, H, S * 3, S * 3, seed) - .5) + streak * (LP.nz(W, H, S * 1.2, S * 14, seed + 1) - .5)


def tyre(W, H, seed, rnd, spokes=5, hub=.6, **k):
    u, v = LP.uv(W, H); x, y = 2 * u - 1, 2 * v - 1; r = np.hypot(x, y); a = np.arctan2(y, x)
    M = np.full((H, W), .6) + .1 * (r < .86) * (r > hub + .08) - .08 * (r > .93)
    rim = r <= hub; M = np.where(rim, 1.3 - .12 * r / hub, M)
    M = np.where(rim & (r > .3 * hub) & (r < .86 * hub) & (np.cos(a * spokes) < -.15), .72, M)
    M = np.where(r < .18 * hub, 1.1, M)
    return M + .06 * (LP.nz(W, H, S * 2, S * 2, seed) - .5) + .05 * (.5 - v)


LP.MATS.update(sheet=sheet, tyre=tyre)
if __name__ == '__main__': LP.main(sys.argv[1])
