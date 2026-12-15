# python _level_review.py <out.png> name name ... : one compact strip per prop (front, three-quarter, side, back, wireframe,
# texture) cut from the kit's renders, stacked, so several sheets can be judged in one look.
import sys, os
from PIL import Image
B = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', '_build'))
rows = []
for n in sys.argv[2:]:
    ims = [Image.open(os.path.join(B, n, 'renders', v + '.png')).convert('RGBA') for v in ('front', 'q', 'side', 'back', 'wfront')]
    bb = None
    for im in ims:
        b = im.getbbox() or (0, 0, 1, 1); bb = b if bb is None else (min(bb[0], b[0]), min(bb[1], b[1]), max(bb[2], b[2]), max(bb[3], b[3]))
    cells = []
    for im in ims:
        c = Image.alpha_composite(Image.new('RGBA', im.size, (90, 97, 115, 255)), im).convert('RGB').crop(bb)
        k = min(230 / c.width, 230 / c.height); cells.append(c.resize((max(1, int(c.width * k)), max(1, int(c.height * k))), Image.NEAREST))
    t = Image.open(os.path.join(B, n, 'texture.png')).convert('RGB'); k = min(230 // t.width, 230 // t.height) or 1
    cells.append(t.resize((t.width * k, t.height * k), Image.NEAREST))
    row = Image.new('RGB', (240 * 6, 240), (90, 97, 115))
    for i, c in enumerate(cells): row.paste(c, (i * 240 + (240 - c.width) // 2, (240 - c.height) // 2))
    rows.append(row)
out = Image.new('RGB', (1440, 240 * len(rows)))
for i, r in enumerate(rows): out.paste(r, (0, i * 240))
out.save(sys.argv[1])
