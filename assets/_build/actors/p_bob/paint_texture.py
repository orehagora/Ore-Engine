"""Paint the p_bob donor from the final UV layout. Run with Python and Pillow/numpy."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, rgb, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
SKIN = "#d09a74"
HAIR = "#5a4636"
S = 4


def raster(values):
    return Image.fromarray(np.clip(np.rint(values), 0, 255).astype(np.uint8))


def warm_skin(value):
    return np.array(rgb(SKIN)) * value[..., None] ** [1, 1.32, 1.7]


def material(part, colour, w, h, seed):
    size = (w * S, h * S)
    u, v = np.meshgrid(np.linspace(0, 1, size[0]), np.linspace(0, 1, size[1]))
    if part == "hand":
        value = .97 - .31 * abs(2*u - 1)**1.7 - .11*v
        value -= .08*np.exp(-((v - .54)/.07)**2)
        for k in range(1, 4):
            line = k/4 + .035*(1-v)
            value -= .33*np.exp(-((u-line)/.026)**2)*np.clip((v-.54)*8, 0, 1)
        for k in range(4):
            value += .09*np.exp(-((u-(k+.5)/4)/.067)**2 - ((v-.91)/.05)**2)
        return raster(warm_skin(value))

    tile = Image.new("RGB", size)
    shade = np.ones_like(u)
    if part == "torso":
        middle = w // 2
        for index, (x, width) in enumerate(((0, middle), (middle, w-middle))):
            on_canvas(folds, x, 0, width, h, colour, tile, n=5, direction=67,
                      spread=24, seed=seed+index, strength=.92)
        panel = (2*u) % 1 - .5
        collar = np.where(u < .5, 4.3, 3.8) - 19*panel**2
        row = v*(h-1)
        shade -= .31*np.exp(-((row-collar+1)/1.65)**4)
        shade += .09*np.exp(-((row-collar-.7)/.5)**2)
        shade -= .11*(u > .5)*np.exp(-(panel/.095)**2)
    elif part == "foot":
        on_canvas(leather, 0, 0, w, h, colour, tile, seed=seed)
        shade -= .42*np.clip((v-.75)*8, 0, 1)
        shade += .21*np.exp(-((v-.76)/.038)**2)
    else:
        on_canvas(folds, 0, 0, w, h, colour, tile, seed=seed,
                  n=4 if part == "hips" else 2, direction=64, spread=22,
                  strength=1.1 if part in ("uparm", "forearm") else 1.3)
        if part == "forearm":
            shade -= .36*(v > .927)
            shade += .14*np.exp(-((v-.945)/.01)**2)
    return raster(np.asarray(tile)*shade[..., None])


def bare_scalp(im, head):
    x, y, w, h = head["rect"]
    patch = np.asarray(im.crop((x, y, x+w, y+h)))
    u, v = np.meshgrid(np.linspace(-1, 1, w), np.arange(h))
    # Restore the painter's sideburns as well as the top edge. Feather the
    # correction into clean skin outside the brow and eye boxes.
    side = np.clip((abs(u)-.73)/.06, 0, 1)*np.clip((56-v)/4, 0, 1)
    mask = np.maximum(side, np.clip((10-v)/5, 0, 1))[..., None]
    shadow = 1 - .105*np.exp(-(v/14)**2)
    skin = warm_skin((1-.42*u*u)*shadow)
    im.paste(raster(patch*(1-mask) + skin*mask), (x, y))


def tintable_bob(im, rect):
    x, y, w, h = rect
    # Keep the kit's individual locks. Express every light in the same RGB ratio.
    locks = np.asarray(im.crop((x, y, x+w, y+h)))[:, :, 0]/90
    u, row = np.meshgrid(np.linspace(0, 1, w), np.arange(h))
    # UV lower contour rises over the brow and descends over both temples.
    end = np.interp(abs(u-.5), [0, .074, .125, .177, .5], [16, 16, 28, 38.5, 38.5])
    depth = np.minimum(row/end, 1)
    band = np.exp(-((row-9.5)/5.0)**2)
    value = .95 + 1.8*(locks-.84) + .13*band
    value *= 1 - .31*np.clip((depth-.77)/.23, 0, 1)
    for track in (.085, .27, .439, .562, .70, .88):
        value += .34*np.exp(-((u-track)/.007)**2)*(.15+.85*band)
    value[:, -1] = value[:, 0]
    im.paste(raster(np.array(rgb(HAIR))*np.clip(value, .31, 1.95)[..., None]), (x, y))


def main():
    layout = json.loads((MODEL_DIR/"islands.json").read_text())
    islands = {i["part"]: i for i in layout["islands"] if not i["shares"]}
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize(tuple(n*S for n in base.size), Image.NEAREST)
    for seed, (name, island) in enumerate(islands.items(), 1):
        if name in ("hair", "neck", "mouth", "head"):
            continue
        x, y, w, h = island["rect"]
        tile = material(name.split("_")[0], island["color"], w, h, seed)
        canvas.paste(tile, (x*S, y*S))

    # Shrink each rectangle independently to prevent sampling the next material.
    atlas = base.copy()
    for island in islands.values():
        x, y, w, h = island["rect"]
        tile = canvas.crop((x*S, y*S, (x+w)*S, (y+h)*S)).resize((w, h), Image.LANCZOS)
        if island["uv"] == "tube":
            tile.paste(tile.crop((0, 0, 1, h)), (w-1, 0))
        atlas.paste(tile, (x, y))
    atlas = atlas.quantize(colors=256, dither=Image.NONE).convert("RGB")
    atlas = paint_head(MODEL_DIR, atlas, skin=SKIN, iris="#4a3a2a", hair=HAIR,
                       contrast=1.05, brow_tilt=0, brow_weight=1.1, smile=.3,
                       grin=0, lash=.8, blush=.2, hairline=0, fringe=0)
    bare_scalp(atlas, islands["head"])
    tintable_bob(atlas, islands["hair"]["rect"])
    sync_mouth_frames(MODEL_DIR, atlas).save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()

