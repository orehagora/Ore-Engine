# Judging sheets for the open-air kit (set A): the reference left, our render (same framing) right, a caption on top.
#   python _oa_sheet.py <render folder> <try>   -> library/pregen/sheets/oa_<group>_try<n>.png and oa_test_try<n>.png
import os, sys
from PIL import Image, ImageDraw
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
SRC, TRY = sys.argv[1], sys.argv[2]
ONLY = sys.argv[3].split(',') if len(sys.argv) > 3 else None   # e.g. ground,cliffs,arch,water,test
OUT = os.path.join(ROOT, 'library', 'pregen', 'sheets'); os.makedirs(OUT, exist_ok=True)
GROUPS = dict(ground='oa_ground_8 (left), oa_ground_2 and oa_path_straight/bend/widen in mixed turns',
              cliffs='8 m mesa: oa_cliff_straight_8 (_b,_c,_d in order), outer, diag_outer, diag_inner + lips; bold bands, shallow recesses',
              arch='oa_rock_arch (one mass with a hole) + oa_boulder_s/m/l', bridge='oa_bridge_deck, _balustrade, _pier, _ramp over oa_water_2, banks of oa_cliff_straight_4',
              water='pool: oa_water_rim_* (45-degree corners) + oa_water_edge_* + oa_water_2, ground round it')


def sheet(ref, ours, title, right, out, w):
    a = Image.open(ref).convert('RGB'); b = Image.open(ours).convert('RGB')
    h = int(w * a.height / a.width); a = a.resize((w, h)); b = b.resize((w, int(w * b.height / b.width)))
    c = Image.new('RGB', (2 * w + 30, max(h, b.height) + 40), (24, 20, 32)); d = ImageDraw.Draw(c)
    c.paste(a, (10, 30)); c.paste(b, (w + 20, 30))
    d.text((10, 8), 'REFERENCE ' + title, fill=(230, 230, 230)); d.text((w + 20, 8), right, fill=(230, 230, 230))
    c.save(out); print(out)


for g, what in GROUPS.items():
    if ONLY and g not in ONLY: continue
    sheet(os.path.join(ROOT, 'library', 'refs', 'seta_%s.png' % g), os.path.join(SRC, 'full_%s.png' % g), 'library/refs/seta_%s.png (Worker)' % g,
          'OURS try %s: %s' % (TRY, what), os.path.join(OUT, 'oa_%s_try%s.png' % (g, TRY)), 640)
if not ONLY or 'test' in ONLY: sheet(os.path.join(ROOT, 'library', 'refs', 'layout_ratchet_and_clank_view.png'), os.path.join(SRC, 'full_test.png'), 'layout_ratchet_and_clank_view.png (level reference)',
      'OURS try %s: assembled test (plateau, path, arch, cliffs all round, bridge, water, second plateau)' % TRY, os.path.join(OUT, 'oa_test_try%s.png' % TRY), 900)
