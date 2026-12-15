"""Redraws chosen streamer reference cells (library/pregen/refs/cells/<slug>.png) as plainly ORIGINAL designs, in one
Local Picture Maker image of up to 8 cells (4 x 2). The old cell is kept as <slug>_old.png. Descriptions come from the current
answers (rewrite), like tools/pregen_refs.py, plus an explicit "original, not resembling" rule.
python tools/_p_hair_refcells.py "prompt 1" "prompt 2" ..."""
import json, os, shutil, subprocess, sys
from PIL import Image
from ore_picture import generate
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pregen_refs import slug, desc, REFS  # noqa: E402
CELLS = os.path.join(REFS, "cells")

prompts = sys.argv[1:9]
ans = json.load(open(os.path.join(REFS, "..", "answers", "streamer.json"), encoding="utf-8"))
cells = " ".join("Cell %d: %s." % (i + 1, desc(p, ans[p])) for i, p in enumerate(prompts))
name = "streamer_ref_redo_%s.png" % slug(prompts[0])[:20]
req = ("Landscape 2:1 contact sheet: a grid of 4 columns by 2 rows of 8 "
       "equal cells separated by thin black lines, numbered 1 to 8 with a small white number in the top-left corner of "
       "each cell and no other text. Each cell is a different ORIGINAL character: an original character, not resembling any "
       "existing game, anime or film character (no famous hairstyle-plus-weapon-plus-outfit combination, no signature "
       "colours of a known hero), no logos, no writing. Made as a late-1990s PlayStation 1 era low-poly 3D model, Final "
       "Fantasy 8 class: about 800 triangles, chunky polygons, small low-resolution pixelated textures, flat lighting. Every "
       "cell: a bust from the chest up, facing the camera, centred, plain grey-blue background, nothing held. Match each "
       "description: hair shape and colour, facial hair, headwear, build, clothing and its colours. %s" % cells)
with open(os.path.join(REFS, name.replace(".png", "_log.txt")), "w", encoding="utf-8") as log:
    generate(req, os.path.join(REFS, name), width=1024, height=512, log=log)
path = os.path.join(REFS, name)
if not os.path.exists(path):
    sys.exit("MISSING " + name)
im = Image.open(path).convert("RGB"); w, h = im.size; cw, ch = w / 4, h / 2; pad = .02
for i, p in enumerate(prompts):
    x, y = (i % 4) * cw, (i // 4) * ch
    f = os.path.join(CELLS, slug(p) + ".png")
    if os.path.exists(f) and not os.path.exists(f.replace(".png", "_old.png")):
        shutil.copy(f, f.replace(".png", "_old.png"))
    im.crop((round(x + cw * pad), round(y + ch * pad), round(x + cw * (1 - pad)), round(y + ch * (1 - pad)))).save(f)
    print("cell", p)
