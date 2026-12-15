# Judging sheets for set B (sb_kit.py): reference left, our renders right (engine light, same three-quarter camera).
#   python _sb_sheet.py <render folder> <try> <level reference png> [creature before png] [creature after png]
# The render folder holds sb_kit.py `cells` renders and test.png. Until Worker makes the set B references
# (library/pregen/PROMPTS_FOR_PICTURES.md, "models set B"), the buildings and the craft are judged against crops of
# the level reference; the guns and the creature sheets show ours only.
import os, sys
from PIL import Image, ImageDraw
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
SRC, TRY, LREF = sys.argv[1], sys.argv[2], sys.argv[3]
OUT = os.path.join(ROOT, 'library', 'pregen', 'sheets'); os.makedirs(OUT, exist_ok=True)
BG = (24, 20, 32)
CROPS = dict(huts=(150, 150, 480, 330), market=(20, 365, 270, 465), hangar=(715, 10, 955, 115), craft=(55, 445, 250, 585))   # level reference px


def fit(im, w, h):
    k = min(w / im.width, h / im.height); return im.resize((max(1, int(im.width * k)), max(1, int(im.height * k))), Image.NEAREST)


def sheet(rows, title, out, cw=480, ch=320):
    """rows: [(label, reference image or None, [our images])]"""
    W = cw * 2 + 30; H = 30 + len(rows) * (ch + 24); c = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(c); d.text((10, 8), title, fill=(235, 235, 235))
    for i, (label, ref, ours) in enumerate(rows):
        y = 30 + i * (ch + 24); d.text((10, y), 'REFERENCE ' + label if ref else label, fill=(200, 200, 200)); d.text((cw + 20, y), 'OURS try %s' % TRY, fill=(200, 200, 200)) if ref else None
        if ref: r = fit(ref, cw, ch); c.paste(r, (10, y + 16))
        x0, span = (cw + 20, cw) if ref else (10, 2 * cw + 10)   # no reference: ours over the whole row
        n = len(ours); w = span // n if n else span
        for k, o in enumerate(ours):
            o = fit(o, w, ch); c.paste(o, (x0 + k * w, y + 16))
    c.save(out); print(out)


L = Image.open(LREF).convert('RGB'); crop = lambda k: L.crop(CROPS[k])
cell = lambda n: Image.open(os.path.join(SRC, n + '.png')).convert('RGB')
sheet([('level reference: round domed tower and stepped-roof huts', crop('huts'), [cell('b_dome_tower'), cell('b_hut_stepped')]),
       ('level reference: market huts', crop('market'), [cell('b_hut_market')]),
       ('level reference: hangar (walk-in doorway)', crop('hangar'), [cell('b_hangar_walkin')])],
      'SET B outpost buildings, try %s: b_dome_tower, b_hut_stepped, b_hut_market, b_hangar_walkin' % TRY, os.path.join(OUT, 'setb_outpost_try%s.png' % TRY))
sheet([('level reference: craft on a landing pad (our craft is an original design on purpose)', crop('craft'), [cell('b_pad_octagon'), cell('v_shuttle_small')])],
      'SET B pad and craft, try %s: b_pad_octagon, v_shuttle_small' % TRY, os.path.join(OUT, 'setb_craft_try%s.png' % TRY))
G = ['gun_sidearm', 'gun_smg', 'gun_shotgun', 'gun_rifle', 'gun_heavy', 'gun_sniper', 'gun_launcher']


def small(n, h=30):
    """the gun cropped to its silhouette and shrunk to h pixels tall (as small as it shows in a hand), then shown 1x and 3x"""
    im = cell(n); bg = im.getpixel((1, 1)); px = im.load(); xs, ys = [], []
    for y in range(im.height):
        for x in range(im.width):
            if sum(abs(a - b) for a, b in zip(px[x, y], bg)) > 24: xs.append(x); ys.append(y)
    im = im.crop((min(xs), min(ys), max(xs) + 1, max(ys) + 1)); s1 = im.resize((max(1, round(im.width * h / im.height)), h), Image.BOX)
    out = Image.new('RGB', (s1.width * 4 + 12, h * 3 + 4), bg); out.paste(s1, (2, h)); out.paste(s1.resize((s1.width * 3, h * 3), Image.NEAREST), (s1.width + 10, 2)); return out


sheet([('no reference yet (Worker limit): ' + ', '.join(G[:4]), None, [cell(g) for g in G[:4]]), (', '.join(G[4:]), None, [cell(g) for g in G[4:]]),
       ('silhouette check: each gun 30 px tall (left, 1x) and the same pixels at 3x', None, [small(g) for g in G[:4]]), ('', None, [small(g) for g in G[4:]])],
      'SET B guns, try %s: side view, muzzle right, each gun fitted to its cell (real sizes in the sidecars); origin = hand point on the grip' % TRY, os.path.join(OUT, 'setb_guns_try%s.png' % TRY), cw=640, ch=260)
if len(sys.argv) > 5:
    sheet([('BEFORE (red cap, white spots: read as another game\'s enemy)', Image.open(sys.argv[4]).convert('RGB'), [Image.open(sys.argv[5]).convert('RGB')])],
          'SET B creature retint, try %s: mushroom_walker before (left) and after (right): flat slate-blue cap, no spots, pale frilled gills, one lantern eye, bark-grey stalk' % TRY,
          os.path.join(OUT, 'setb_creature_try%s.png' % TRY), cw=400, ch=400)
t = os.path.join(SRC, 'test.png')
if os.path.exists(t):
    tt = os.path.join(SRC, 'test_top.png')
    sheet([('level reference (layout_ratchet_and_clank_view.png)', L, [Image.open(t).convert('RGB')])] + ([('straight down: nothing hangs over an edge', None, [Image.open(tt).convert('RGB')])] if os.path.exists(tt) else []),
          'SET B assembled test, try %s: our buildings, pad and craft on set A\'s test island (oa_kit test_island), level reference camera' % TRY, os.path.join(OUT, 'setb_test_try%s.png' % TRY), cw=720, ch=480)
