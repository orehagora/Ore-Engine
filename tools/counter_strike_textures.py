import os, sys
import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RAW = os.path.join(ROOT, "work", "counter_strike", "tex_raw")
TEX = os.path.join(ROOT, "assets", "games", "counter_strike", "match", "tex")
PREVIEW = os.path.join(ROOT, "work", "counter_strike", "tex", "preview.png")
MAPS = ["dusk_ii", "mirrage", "infermo", "nuka", "0verpass", "anc1ent", "anubls", "vertiga"]
WEAPONS = {"weapons_1": ["rifles", "pistols", "smgs", "snipers"], "weapons_2": ["shotgun", "knife", "grenades", "bomb"]}
SMALL = {"knife", "grenades", "bomb"}
INSET = 8


def spans(white):
    out, start = [], None
    for i, w in enumerate(list(white) + [True]):
        if not w and start is None: start = i
        if w and start is not None:
            if i - start > 40: out.append((start, i))
            start = None
    return out


def split(sp, n):
    holes = [(sp[i][1], sp[i + 1][0]) for i in range(len(sp) - 1)]
    mid = min(holes, key=lambda h: abs((h[0] + h[1]) / 2 - n / 2))
    return [(sp[0][0], mid[0]), (mid[1], sp[-1][1])]


def gaps(a, axis):
    lum = a.mean(axis=2)
    return ((lum > 238).mean(axis=axis) > 0.97) & (lum.std(axis=axis) < 10)


def panels(a, cols, rows):
    xs = spans(gaps(a, 0))
    assert len(xs) == cols, "found %d columns, want %d" % (len(xs), cols)
    out = []
    for r in range(rows):
        for x0, x1 in xs:
            ys = split(spans(gaps(a[:, x0:x1], 1)), a.shape[0]) if rows > 1 else [(0, a.shape[0])]
            assert len(ys) == rows, "found %d rows, want %d" % (len(ys), rows)
            y0, y1 = ys[r]
            out.append(a[y0 + INSET:y1 - INSET, x0 + INSET:x1 - INSET])
    return out


def square(p):
    h, w = p.shape[:2]
    s = min(h, w)
    y, x = (h - s) // 2, (w - s) // 2
    return p[y:y + s, x:x + s]


def seamless(p):
    s = p.shape[0]
    f = p.astype(np.float32)
    rolled = np.roll(np.roll(f, s // 2, axis=0), s // 2, axis=1)
    t = np.minimum(np.arange(s), np.arange(s)[::-1]) / (s * 0.25)
    t = np.clip(t, 0, 1)
    t = t * t * (3 - 2 * t)
    w = np.minimum.outer(t, t)[..., None]
    return np.clip(f * w + rolled * (1 - w), 0, 255).astype(np.uint8)


def soften(a, band=3):
    f = np.pad(a.astype(np.float32), ((band, band), (band, band), (0, 0)), mode="wrap")
    k = 2 * band + 1
    c = np.cumsum(np.cumsum(np.pad(f, ((1, 0), (1, 0), (0, 0))), axis=0), axis=1)
    blur = (c[k:, k:] - c[:-k, k:] - c[k:, :-k] + c[:-k, :-k]) / (k * k)
    s = a.shape[0]
    d = np.minimum(np.minimum.outer(np.arange(s), np.arange(s)), np.minimum.outer(np.arange(s)[::-1], np.arange(s)[::-1]))
    w = np.clip(d / band, 0, 1)[..., None]
    return np.clip(a * w + blur * (1 - w), 0, 255).astype(np.uint8)


def seam(a):
    f = a.astype(np.float32)
    inner = (np.abs(f[:, 1:] - f[:, :-1]).mean() + np.abs(f[1:] - f[:-1]).mean()) / 2
    edge = (np.abs(f[:, 0] - f[:, -1]).mean() + np.abs(f[0] - f[-1]).mean()) / 2
    return edge / 255 * 100, inner / 255 * 100


def save(p, path, size):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    im = Image.fromarray(seamless(square(p))).resize((size, size), Image.LANCZOS)
    im = Image.fromarray(soften(seamless(np.asarray(im))))
    im.save(path)
    return np.asarray(im)


def main():
    made, missing, worst = [], [], 0.0
    jobs = [(m, 3, 1, ["floor", "walls", "trim"], lambda m, k: os.path.join(TEX, m, k + ".png")) for m in MAPS]
    jobs += [(n, 2, 2, ks, lambda m, k: os.path.join(TEX, "weapons", "sheet_%s.png" % k)) for n, ks in WEAPONS.items()]
    for name, cols, rows, keys, dest in jobs:
        src = os.path.join(RAW, name + ".png")
        if not os.path.exists(src):
            missing.append(name)
            continue
        a = np.asarray(Image.open(src).convert("RGB"))
        for k, p in zip(keys, panels(a, cols, rows)):
            size = 128 if k in SMALL else 256
            out = save(p, dest(name, k), size)
            e, i = seam(out)
            worst = max(worst, e)
            ok = e < 4.0
            made.append((os.path.relpath(dest(name, k), ROOT).replace("\\", "/"), size, e, i, ok, out))
            print("%s %s %dpx edge %.2f%% (inner neighbour %.2f%%)" % ("PASS" if ok else "FAIL", made[-1][0], size, e, i))
    if made:
        cell = 192
        cols = 6
        rows = (len(made) + cols - 1) // cols
        sheet = Image.new("RGB", (cols * (cell + 8) + 8, rows * (cell + 8) + 8), (30, 30, 30))
        for n, (_, _, _, _, _, out) in enumerate(made):
            t = np.tile(out, (3, 3, 1))
            im = Image.fromarray(t).resize((cell, cell), Image.LANCZOS)
            sheet.paste(im, (8 + (n % cols) * (cell + 8), 8 + (n // cols) * (cell + 8)))
        os.makedirs(os.path.dirname(PREVIEW), exist_ok=True)
        sheet.save(PREVIEW)
    print("made %d, missing %s, worst edge %.2f%%" % (len(made), missing or "none", worst))
    sys.exit(0 if made and all(m[4] for m in made) else 1)


if __name__ == "__main__":
    main()
