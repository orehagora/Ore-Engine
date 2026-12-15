"""Paint the p_wizhat UV atlas from its layout and the shared PS1 painters."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#c08a6a"


def bell(distance, width):
    return np.exp(-(distance / width) ** 2)


def paint_panel(name, w, h, colour, back=False):
    panel = Image.new("RGB", (w * S, h * S))
    y, x = (np.indices((h * S, w * S)) + .5) / S
    u, v = x / w, y / h
    shade = np.ones_like(x)
    if name == "hand_L":
        shade *= .74 + .27 * bell(u - .54, .35)
        shade -= .18 * bell(v, .15) + .10 * bell(v - .72, .07)
        for gap in (.36, .53, .70):
            shade -= .24 * bell(u - gap + .06 * (v - .7), .026) * np.clip((v - .67) * 10, 0, 1)
        pixels = np.array(ImageColor.getrgb(SKIN)) * shade[..., None] ** [1, 1.25, 1.45]
        return Image.fromarray(pixels.astype("uint8"))
    if name in ("band", "foot_L"):
        on_canvas(leather, 0, 0, w, h, colour, panel, seed=47, worn=.25)
        if name == "band":
            shade += .13 * bell(y - 1.4, .9) - .21 * v ** 5
        else:
            shade += .20 * bell(u - .25, .21) * bell(v - .53, .21)
            shade -= .40 * np.clip((v - .78) * 12, 0, 1)
    elif name == "hat":
        on_canvas(folds, 0, 0, w, h, colour, panel, n=6, seed=15,
                  direction=83, spread=19, strength=1.12, round_=.32, drop=.12)
        # UV ring centres: cone foot 56.09, band foot 60.73, brim 62.34, edge 65.5.
        shade -= .18 * bell(y - 60.4, 1.2) + .30 * bell(y - 65.7, 1.35)
        # Grazing light changes across the raised and sagging arcs of the brim.
        brim_light = .12 + .19 * np.cos(2 * np.pi * (u - .43)) + .06 * np.sin(6 * np.pi * u)
        shade += brim_light * bell(y - 62.9, 1.45)
        grain = np.random.RandomState(34).randint(0, 256, (h, w), dtype="uint8")
        nap = np.asarray(Image.fromarray(grain).resize(panel.size, Image.BICUBIC)) / 255
        shade += .085 * (nap - .5)
    else:
        # Count, direction, and seed vary with the cut of the garment.
        settings = {"torso": (5, 72, 21 if back else 14), "hips": (2, 12, 7),
                    "thigh_L": (4, 80, 6), "shin_L": (3, 69, 8),
                    "uparm_L": (3, 58, 2), "forearm_L": (3, 73, 23)}
        count, angle, seed = settings[name]
        on_canvas(folds, 0, 0, w, h, colour, panel, n=count, direction=angle,
                  seed=seed, strength=.85 if name == "torso" else 1.1, round_=.34, drop=.22)
        if name == "torso":
            collar = (2 if back else 5) * (1 - ((u - .5) / .26) ** 2)
            shade -= .28 * bell(y - collar, 1.0)
            shade -= .25 * bell(y - h + 2, .85)
            if back:
                shade -= .14 * bell(u - .5, .095) * bell(v - .37, .35)
        elif name == "forearm_L":
            shade -= .27 * bell(y - 26.4, .85)
        elif name == "shin_L":
            shade -= .23 * bell(y - h + 2, 1)
    pixels = np.asarray(panel) * shade[..., None]
    return Image.fromarray(np.clip(pixels, 0, 255).astype("uint8"))


def main():
    layout = json.loads((MODEL_DIR / "islands.json").read_text())
    base = Image.open(MODEL_DIR / "texture_base.png").convert("RGB")
    atlas = base.resize((base.width * S, base.height * S), Image.NEAREST)
    islands = [part for part in layout["islands"] if not part["shares"]]
    for part in islands:
        name = part["part"]
        if name in {"head", "neck", "ears", "hair", "mouth"}:
            continue
        x, y, w, h = part["rect"]
        widths = [w // 2, w - w // 2] if name == "torso" else [w]
        for i, width in enumerate(widths):
            panel = paint_panel(name, width, h, part["color"], back=bool(i))
            atlas.paste(panel, (x * S, y * S))
            x += width
    # Clamp the reconstruction filter at island boundaries in this tightly packed atlas.
    img = base.copy()
    for part in islands:
        x, y, w, h = part["rect"]
        patch = atlas.crop((x*S, y*S, (x+w)*S, (y+h)*S)).resize((w, h), Image.LANCZOS)
        img.paste(patch, (x, y))
    img = img.quantize(colors=256, dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR, img, skin=SKIN, iris="#505456", hair="#9a9690",
                     brow="#746e68", brow_tilt=0, smile=.08, contrast=1.32,
                     lash=.75, fringe=2, socket_depth=1.08)
    marks = next(p["face_marks"] for p in islands if p["part"] == "head")
    for key, side in (("eye_on_image_left", -1), ("eye_on_image_right", 1)):
        ex, ey, ew, eh = marks[key]
        for offset, depth in ((0, .07), (1, .13), (2, .13), (3, .08), (4, .045)):
            px = ex + ew // 2 + side * offset
            py = ey + eh + (2 if offset < 3 else 1)
            tone = np.asarray(img.getpixel((px, py))) * (1 - depth)
            img.putpixel((px, py), tuple(tone.astype(int)))
    for part in islands:
        if part["uv"] == "tube":
            x, y, w, h = part["rect"]
            img.paste(img.crop((x, y, x+1, y+h)), (x+w-1, y))
    img = sync_mouth_frames(MODEL_DIR, img)
    img.save(MODEL_DIR / "texture.png")


if __name__ == "__main__":
    main()
