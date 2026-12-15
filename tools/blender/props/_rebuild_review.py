# python _rebuild_review.py <out.png> name name ... : one strip per model, in COLOUR (default tints): front, side,
# hero from above, back three-quarter, top, the hero at PS1 size (64 px blown up), the grey texture.
import sys, os
from PIL import Image
B = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', '_build'))
C = 190; G = 200; rows = []; BG = (90, 97, 115)
for n in sys.argv[2:]:
    cells = []
    for v in ('c_front', 'c_side', 'hero', 'c_back', 'top', 'tiny'):
        im = Image.open(os.path.join(B, n, 'renders', ('hero' if v == 'tiny' else v) + '.png')).convert('RGBA'); bb = im.getbbox() or (0, 0, 1, 1)
        c = Image.alpha_composite(Image.new('RGBA', im.size, BG + (255,)), im).convert('RGB').crop(bb)
        if v == 'tiny': k = min(64 / c.width, 64 / c.height); c = c.resize((max(1, int(c.width * k)), max(1, int(c.height * k))), Image.BILINEAR)
        k = min(C / c.width, C / c.height); cells.append(c.resize((max(1, int(c.width * k)), max(1, int(c.height * k))), Image.NEAREST))
    t = Image.open(os.path.join(B, n, 'texture.png')).convert('RGB'); k = min(C / t.width, C / t.height)
    cells.append(t.resize((int(t.width * k), int(t.height * k)), Image.NEAREST))
    row = Image.new('RGB', (G * 7, G), BG)
    for i, c in enumerate(cells): row.paste(c, (i * G + (G - c.width) // 2, (G - c.height) // 2))
    rows.append(row)
out = Image.new('RGB', (G * 7, G * len(rows)))
for i, r in enumerate(rows): out.paste(r, (0, i * G))
out.save(sys.argv[1])
