"""Paint the original fighter atlas, using the baked UV layout in this folder."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
LAYOUT = json.loads((MODEL_DIR / "islands.json").read_text())
PARTS = {i["part"]: i for i in LAYOUT["islands"] if not i["shares"]}
S = 4
GI, SKIN, WRAP = "#2e3a5a", "#c48a5c", "#d0c8b0"


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5) / S, (y + .5) / S


def gauss(distance, width):
    return np.exp(-(distance / width)**2)


def material(w, h, fn, colour, **kwargs):
    layer = Image.new("RGB", (w*S, h*S))
    on_canvas(fn, 0, 0, w, h, colour, layer, big=S, **kwargs)
    return np.array(layer, dtype=float)


def cotton(w, h, seed, direction, n, quilt=False, colour=GI):
    coat = material(w, h, folds, colour, direction=direction, n=n,
                    seed=seed, strength=1.4, drop=.30)
    if quilt:
        threads = material(w, h, weave, colour, cell=3, seed=seed, round_=0)
        coat *= .48 + .52 * threads / np.array(ImageColor.getrgb(colour))
    return coat


def skin(light):
    return np.array(ImageColor.getrgb(SKIN)) * np.clip(light, .36, 1.04)[..., None]**[1, 1.22, 1.43]


def torso(w, h):
    half = w // 2
    x, y = grid(half, h)
    u = x - half / 2
    front = cotton(half, h, 13, 62, 6, True)
    back = cotton(half, h, 32, 105, 6, True)
    back *= (1 - .39*gauss(u, 3.1)*gauss(y-26, 22)
             + .11*gauss(abs(u)-7, 4)*gauss(y-17, 12))[..., None]

    # The wearer's left lapel continues across the sternum to the right hip.
    edge = 10.4 - .35*y
    opening = edge - abs(u)
    front *= (1 - .30*gauss(u-edge+1, 2.1))[..., None]
    chest = (.84 + .16*gauss(abs(u)-4.8, 4)*gauss(y-13, 8)
             - .16*gauss(u, 1.2) - .19*gauss(y-4, 3)*gauss(u, 6)
             - .18*gauss(y-18+.14*abs(u), 1.7) - .17*gauss(opening, 1.3))
    front = np.where((opening > 0)[..., None], skin(chest), front)
    for distance, active in [(u+edge, y < 29), (u-edge, y >= 0)]:
        band = (abs(distance) < 1.6) & active
        front[band] *= (.70 + .22*gauss(distance[band]+.8, .45))[:, None]
    return np.concatenate((front, back), axis=1)


def hem(coat, y, start):
    return coat * np.where(y >= start, .64 + .28*gauss(y-start-1, .5), 1)[..., None]


def wraps(w, h, hand=False):
    x, y = grid(w, h)
    u = x/w
    linen = cotton(w, h, 41 if hand else 23, 18, 2, colour=WRAP)
    # One continuous winding per circuit. The last turn crosses the wrist.
    step = 5.3 if hand else 6.2
    phase = y/step - (x/w if not hand else .65*x/w) + .11*np.sin(2*np.pi*u)
    phase += np.clip((y/h-.58)*2.8, 0, 1)*.42*np.sin(2*np.pi*u)
    rolled = phase % 1
    value = .94 - .36*gauss(rolled-.14, .13) + .13*gauss(rolled-.87, .13)
    if hand:
        value += .13*gauss(y-17, 2)*gauss(x-8, 5)
        for tip in [5.1, 7.9, 10.7]:
            value -= .42*gauss(x-tip-.10*(23-y), .54)*gauss(y-22.6, 3.1)
    return linen * value[..., None]


def shin(w, h):
    x, y = grid(w, h)
    u = x/w
    cut = round(sorted(set(v for p in PARTS["shin_L"]["polys"] for _, v in p))[1])
    top = hem(cotton(w, cut, 14, 72, 3), y[:cut*S], cut-3.5)
    lower_y = y[cut*S:] - cut
    u = u[cut*S:]
    light = (.68 + .24*np.sin(np.pi*u)**2 + .12*gauss(u-.47-.002*lower_y, .085)
             - .14*gauss(u-.64+.003*lower_y, .085)*gauss(lower_y-11, 10)
             + .13*gauss(abs(u-.5)-.34, .10)*gauss(lower_y-10, 9)
             - .25*gauss(lower_y, 3.1) - .14*lower_y/(h-cut))
    ankle = 8
    return np.concatenate((top, skin(light)[:-ankle*S], wraps(w, ankle)))


def binding(w, h, belt):
    x, y = grid(w, h)
    split = 23.3 if belt else 28.1
    upper = y < split
    colour = "#302e2e" if belt else "#29334f"
    fabric = material(w, h, weave, colour, cell=2.4, seed=61)
    # Each upper half wraps independently around one tail or lapel.
    across = np.where(upper, (x/(w/2)) % 1, x/w)
    broad = .72 + .38*np.sin(np.pi*across)**2
    if belt:
        wear = np.where(upper, gauss(y-split+1.1, 1.05),
                        gauss(y-split-1, .85) + gauss(y-h+1.4, 1))
        fibres = np.sin(x*3.8 + np.sin(x*1.2) + y*.17)
        fabric = fabric*broad[..., None] + (wear*(26 + 17*fibres))[..., None]
    else:
        cross = np.where(upper, x, y)
        along = np.where(upper, y, x)
        stitch = (.5+.5*np.cos(cross*2.85))**4 * (.68+.32*np.cos(along*2.0))
        fabric = fabric*broad[..., None] + stitch[..., None]*[13, 14, 17]
    return fabric


def paint_part(name, w, h):
    x, y = grid(w, h)
    if name == "torso":
        return torso(w, h)
    if name in ("lapels", "belt"):
        return binding(w, h, name == "belt")
    if name == "shin_L":
        return shin(w, h)
    if name in ("forearm_L", "hand_L"):
        return wraps(w, h, name == "hand_L")
    if name == "foot_L":
        light = (.92 - .25*(y/h)**2 + .11*gauss(x-22, 6)*gauss(y-3, 2)
                 - .21*gauss(y-7.5, .8) - .13*gauss(x-31, 4)*gauss(y-4, 2))
        for toe in (2.7, 5.4):
            light -= .23*gauss(x-toe+.5*(y-5), .52)*gauss(y-5.4, 1.2)
        return skin(light)
    settings = {"hips": (8, 78, 2), "thigh_L": (33, 75, 6),
                "gi_skirt": (19, 101, 6), "uparm_L": (16, 70, 3)}
    coat = cotton(w, h, *settings[name])
    if name in ("gi_skirt", "uparm_L"):
        coat = hem(coat, y, h-4.4)
    return coat


def main():
    base = Image.open(MODEL_DIR / "texture_base.png").convert("RGB")
    big = base.resize((base.width*S, base.height*S), Image.NEAREST)
    tiles = {}
    for name, part in PARTS.items():
        if name in ("head", "neck", "ears", "mouth", "hair"):
            continue
        x, y, w, h = part["rect"]
        a = paint_part(name, w, h)
        tile = Image.fromarray(np.clip(a, 0, 255).astype("uint8"))
        big.paste(tile, (x*S, y*S))
        tiles[name] = tile
    img = big.resize(base.size, Image.LANCZOS)
    # Isolate the reconstruction filter at abutting UV rectangles.
    for name, tile in tiles.items():
        x, y, w, h = PARTS[name]["rect"]
        small = tile.resize((w, h), Image.LANCZOS)
        if PARTS[name]["uv"] == "tube":
            left = small.crop((0, 0, 1, h))
            right = small.crop((w-1, 0, w, h))
            seam = Image.blend(left, right, .5)
            small.paste(seam, (0, 0))
            small.paste(seam, (w-1, 0))
        img.paste(small, (x, y))
    img = img.quantize(colors=256, dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR, img, skin=SKIN, iris="#2a1a10", hair="#1e1a18",
                     brow_tilt=.9, brow_weight=1.6, smile=.2, contrast=1.3,
                     lash=.7, hairline=.18, fringe=0)
    mx, my = PARTS["head"]["face_marks"]["mouth"]
    for dx, dy, factor in [(4, 6, .83), (3, 7, .80), (2, 8, .86), (3, 8, 1.12)]:
        point = mx+dx, my+dy
        img.putpixel(point, tuple(min(255, round(c*factor)) for c in img.getpixel(point)))
    sync_mouth_frames(MODEL_DIR, img).save(MODEL_DIR / "texture.png")


if __name__ == "__main__":
    main()
