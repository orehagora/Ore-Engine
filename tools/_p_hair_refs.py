"""Local Picture Maker reference for a batch of p_* hair parts: ONE image, 4 x 3 cells = 6 parts x (front, three-quarter).
python tools/_p_refs.py NN "desc 1" ... "desc 6"   -> library/pregen/judge/parts_hair_ref_NN.png, cells in judge/p_cells/
python tools/_p_refs.py --cut NN                     (only cut an existing image into cells)"""
import json, os, subprocess, sys
from PIL import Image
from ore_picture import generate
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
JUDGE = os.path.join(ROOT, "library", "pregen", "judge")
CELLS = os.path.join(JUDGE, "p_cells")


def cut(n):
    im = Image.open(os.path.join(JUDGE, "parts_hair_ref_%02d.png" % n)).convert("RGB")
    w, h = im.size; cw, ch = w / 4, h / 3; pad = .02
    os.makedirs(CELLS, exist_ok=True)
    for i in range(12):
        x, y = (i % 4) * cw, (i // 4) * ch
        im.crop((round(x + cw * pad), round(y + ch * pad), round(x + cw * (1 - pad)), round(y + ch * (1 - pad)))).save(
            os.path.join(CELLS, "ref%02d_%02d.png" % (n, i + 1)))


def make(n, descs):
    cells = " ".join("Cells %d and %d: %s." % (2 * i + 1, 2 * i + 2, d) for i, d in enumerate(descs))
    req = ("Landscape 4:3 contact "
           "sheet: a grid of 4 columns by 3 rows of 12 equal cells separated by thin black lines, numbered 1 to 12 left to "
           "right then top to bottom with a small white number in the top-left corner of each cell and no other text. It "
           "shows HAIRSTYLES for a game: each pair of cells is the SAME original character (not a real person, not a known "
           "character, no logos, no writing), the odd cell facing the camera, the even cell turned three-quarters to its "
           "left, made as a late-1990s PlayStation 1 era low-poly 3D model, Final Fantasy 8 class: about 800 triangles, "
           "chunky polygons, small low-resolution pixelated textures, flat lighting; a bust from the chest up, centred, "
           "plain grey-blue background, a plain dark top. The HAIR is the subject: draw its shape exactly as described, "
           "clearly readable, dark brown hair unless said. %s" % cells)
    with open(os.path.join(JUDGE, "parts_hair_ref_%02d_log.txt" % n), "w", encoding="utf-8") as log:
        generate(req, os.path.join(JUDGE, "parts_hair_ref_%02d.png" % n), width=1024, height=768, log=log)
    if os.path.exists(os.path.join(JUDGE, "parts_hair_ref_%02d.png" % n)):
        cut(n); print("ok", n)
    else:
        print("MISSING", n)


if __name__ == "__main__":
    if sys.argv[1] == "--cut": cut(int(sys.argv[2]))
    else: make(int(sys.argv[1]), sys.argv[2:])
