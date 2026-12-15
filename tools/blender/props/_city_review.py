# python _city_review.py <out.png> name name ... : one strip per model (front, three-quarter, side, back, hero from
# above, top, texture) cut from the renders, stacked, so several can be judged in one look.
import sys, os
from PIL import Image
B = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', '_build'))
C = 230; rows = []
for n in sys.argv[2:]:
    cells = []
    for v in ('front', 'q', 'side', 'back', 'hero', 'top'):
        im = Image.open(os.path.join(B, n, 'renders', v + '.png')).convert('RGBA'); bb = im.getbbox() or (0, 0, 1, 1)
        c = Image.alpha_composite(Image.new('RGBA', im.size, (90, 97, 115, 255)), im).convert('RGB').crop(bb)
        k = min(C / c.width, C / c.height); cells.append(c.resize((max(1, int(c.width * k)), max(1, int(c.height * k))), Image.NEAREST))
    t = Image.open(os.path.join(B, n, 'texture.png')).convert('RGB'); k = min(C // t.width, C // t.height) or 1
    cells.append(t.resize((t.width * k, t.height * k), Image.NEAREST))
    row = Image.new('RGB', (240 * 7, 240), (90, 97, 115))
    for i, c in enumerate(cells): row.paste(c, (i * 240 + (240 - c.width) // 2, (240 - c.height) // 2))
    rows.append(row)
out = Image.new('RGB', (1680, 240 * len(rows)))
for i, r in enumerate(rows): out.paste(r, (0, i * 240))
out.save(sys.argv[1])
