"""Paint the final donor atlas from its UV layout and base colours."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, strands, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = "#d09a74"
HAIR = "#5a4636"
TOP = "#4a4a50"
PANTS = "#3a3a42"


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


def bitmap(array):
    return Image.fromarray(np.clip(array.round(), 0, 255).astype(np.uint8))


def grid(w, h):
    return np.meshgrid(np.linspace(0, 1, w), np.linspace(0, 1, h))


def bell(offset, width):
    return np.exp(-(offset / width) ** 2)


def hair_tile(w, h):
    u, v = grid(w*S, h*S)
    angle = 2*np.pi*u
    front = .5 - .5*np.cos(angle)
    # Sweep away from the forehead at the temples, curving back into the nape.
    flow = (u + .095*np.sin(angle)*(1-v)**2 + .025*np.sin(np.pi*v)) % 1
    sample = np.asarray(strands(w, h, HAIR).resize((w*S, h*S), Image.BICUBIC))
    rows = np.arange(h*S)[:, None]
    brush = sample[rows, (flow*(w*S-1)).astype(int), 0].astype(float)
    brush = (brush - brush.mean(axis=1, keepdims=True))/55
    sheen = bell(v - (.14 + .09*(1-front) + .04*np.sin(angle)), .12)
    outside = bell(u-.52-.025*np.sin(np.pi*v), .115)
    value = .56 + .23*front + .22*(1-v) + .56*sheen + .34*outside
    value += (.43 + .40*sheen)*brush
    # Keep a slender reflection on the outside of the hanging curl below
    # the crown band, where only the curl samples the centre of the island.
    value += .42*bell(flow-.52,.022)*bell(v-.54,.30)
    # Taper individual glints along select locks, with fine valleys beside them.
    for pos, width, length, light in [
        (.09,.009,.21,.33), (.18,.012,.28,.26), (.32,.008,.32,.41),
        (.40,.012,.22,.30), (.49,.010,.47,.52), (.53,.007,.38,.44),
        (.59,.011,.27,.35), (.73,.009,.22,.38), (.88,.010,.26,.31)
    ]:
        distance = (flow-pos+.5) % 1 - .5
        value += (light*bell(distance, width) - .20*bell(distance-width*1.5,width))*bell(v-.27,length)
    value *= 1 - .48*np.clip((v-.80)/.20, 0, 1)
    return bitmap(value[..., None]*rgb(HAIR))


def material(part, w, h):
    tile = Image.new("RGB", (w*S, h*S))
    u, v = grid(*tile.size)
    if part == "torso":
        for index, (start, end) in enumerate([(0,w//2), (w//2,w)]):
            on_canvas(folds, start, 0, end-start, h, TOP, tile, n=5,
                      seed=31+index, strength=1.05, direction=65, spread=34)
        panel = (u*2) % 1
        neckline = np.where(u<.5,.074,.05) - .38*(panel-.5)**2
        gain = 1 - .29*(v<neckline) - .22*bell(v-neckline,.009)
        gain += .085*bell(v-neckline-.017,.012)
        gain -= .12*(u>.5)*bell(panel-.5,.09)*bell(v-.46,.35)
    elif part == "foot_L":
        on_canvas(leather,0,0,w,h,"#3a2a20",tile,seed=5)
        gain = 1 - .4*(v>.81) + .19*bell(v-.78,.04)
    elif part == "hand_L":
        value = .97 - .38*(2*u-1)**2 - .11*v - .13*bell(v,.14)
        value += .09*bell(v-.55,.13)*bell(u-.52,.37)
        for finger in (.35,.53,.71):
            line = finger + .07*(.6-v)
            value -= .35*bell(u-line,.031)*np.clip((v-.52)/.18,0,1)
            value += .05*bell(u-line-.05,.04)*bell(v-.77,.19)
        return bitmap(rgb(SKIN)*value[...,None]**[1,1.32,1.7])
    else:
        sleeve = part in ("uparm_L","forearm_L")
        seeds = {"uparm_L":7,"forearm_L":13,"hips":3,"thigh_L":9,"shin_L":19}
        on_canvas(folds,0,0,w,h,TOP if sleeve else PANTS,tile,
                  seed=seeds[part], n=5 if part=="hips" else 3,
                  strength=1.12, direction=69, spread=29)
        gain = np.ones_like(v)
        if part == "forearm_L":
            gain -= .33*(v>.922)
            gain += .12*bell(v-.958,.018)
        if part == "hips":
            gain -= .16*bell(v,.14) + .18*bell(u-.5,.15)*v**3
    return bitmap(np.asarray(tile)*gain[...,None])


def bare_scalp(img, rect):
    x,y,w,h = rect
    u,v = grid(w,h)
    edge = np.minimum(u,1-u)
    # The helper adds temple wedges even with zero fringe. Blend skin past
    # their antialiased margins, keeping the eyes and brows outside the mask.
    mask = np.maximum(np.clip((.26-v)/.20,0,1),
                      np.clip((.15-edge)/.034,0,1)*np.clip((.78-v)/.085,0,1))
    shade = 1 - .525*(2*u-1)**2 - .12*bell(v,.17)
    skin = bitmap(rgb(SKIN)*shade[...,None]**[1,1.32,1.7])
    img.paste(skin,(x,y),bitmap(255*mask))


def main():
    data = json.loads((MODEL_DIR/"islands.json").read_text())
    islands = {entry["part"]:entry for entry in data["islands"] if not entry["shares"]}
    base = Image.open(MODEL_DIR/"texture_base.png").convert("RGB")
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    tiles = {}
    for name, entry in islands.items():
        if name in ("head","mouth","neck"):
            continue
        x,y,w,h = entry["rect"]
        tile = hair_tile(w,h) if name=="hair" else material(name,w,h)
        canvas.paste(tile,(x*S,y*S))
        # Downsample separately at packed borders to keep the filter in-island.
        small = tile.resize((w,h),Image.LANCZOS)
        if entry["uv"]=="tube":
            small.paste(small.crop((0,0,1,h)),(w-1,0))
        tiles[name] = small
    img = canvas.resize(base.size,Image.LANCZOS)
    occupied = Image.new("L",base.size)
    for entry in islands.values():
        x,y,w,h = entry["rect"]
        occupied.paste(255,(x,y,x+w,y+h))
    img = Image.composite(img,base,occupied)
    for name, small in tiles.items():
        img.paste(small,tuple(islands[name]["rect"][:2]))
    img = img.quantize(colors=256,dither=Image.NONE).convert("RGB")
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris="#4a3a2a",hair=HAIR,
                     contrast=1.05,brow_tilt=0,brow_weight=1.1,smile=.3,
                     grin=0,lash=.8,hairline=0,fringe=0)
    bare_scalp(img,islands["head"]["rect"])
    # Map the shared swatch to one hue for downstream tinting.
    red = np.asarray(tiles["hair"])[...,0].astype(float)
    base_red = rgb(HAIR)[0]
    value = 1 + 4*np.round((red-base_red)/4)/base_red
    img.paste(bitmap(value[...,None]*rgb(HAIR)),tuple(islands["hair"]["rect"][:2]))
    img = sync_mouth_frames(MODEL_DIR,img)
    img.save(MODEL_DIR/"texture.png")


if __name__ == "__main__":
    main()
