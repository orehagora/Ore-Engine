"""Paint the h_soldier diffuse atlas from its exported UV layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image, ImageDraw, ImageColor
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, feather, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
HAIR = '#2a2220'


def rgb_image(a):
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


def noise(size, spacing, rng):
    w, h = size
    grid = rng.integers(0, 256, (max(3, round(h / S / spacing)),
                                 max(3, round(w / S / spacing))), dtype=np.uint8)
    return np.asarray(Image.fromarray(grid).resize(size, Image.Resampling.BICUBIC)) / 255


def woodland(tile, colour, seed):
    rng = np.random.default_rng(seed)
    pigment = np.zeros((tile.height, tile.width, 3)) + ImageColor.getrgb(colour)
    for ink, threshold in [((121, 113, 81), .50), ((78, 86, 61), .57), ((75, 64, 49), .65)]:
        field = .73 * noise(tile.size, 5.8, rng) + .27 * noise(tile.size, 2.2, rng)
        mask = np.clip((field - threshold) / .105, 0, 1)[..., None]
        pigment += mask * (ink - pigment)
    return rgb_image(pigment * np.asarray(tile) / ImageColor.getrgb(colour))


def stroke(im, points, color, width=1):
    ImageDraw.Draw(im, 'RGBA').line([(round(x*S), round(y*S)) for x, y in points],
                                    fill=color, width=max(1, round(width*S)), joint='curve')


def panel(im, points, color):
    ImageDraw.Draw(im, 'RGBA').polygon([(round(x*S), round(y*S)) for x, y in points], fill=color)


shadow = (31, 30, 23, 185)
sun = (186, 174, 133, 144)


def pocket(im, x, y, w, h):
    # Translucent gussets let the camouflage continue across the pocket.
    outline = [(x,y), (x+w,y+.5), (x+w-.5,y+h-1), (x+w-2,y+h),
               (x+1,y+h-.6), (x,y)]
    panel(im, outline, (124, 120, 87, 69))
    stroke(im, outline, shadow, 1.1)
    stroke(im, [(x+1,y+3),(x+1.4,y+h-1.4),(x+w-2,y+h-.9)], sun,.6)
    flap = [(x-.4,y),(x+w+.3,y+.4),(x+w-.3,y+h*.3),(x+w*.4,y+h*.37),(x,y+h*.27)]
    panel(im, flap, (111,106,77,170))
    stroke(im, flap[2:], shadow,1.3)
    stroke(im, flap[:2], sun,.8)
    stroke(im, [(x+w*.54,y+h*.42),(x+w*.49,y+h-.7)], (44,45,30,125),.85)


def carrier(tile):
    for origin in (0,34):
        def line(points, col, width=1):
            stroke(tile, [(origin+x,y) for x,y in points], col, width)
        for edge in (2,32):
            line([(edge,1),(edge,38)],shadow,1.3)
            for y in range(2,38,3):
                line([(edge+.4,y),(edge+.4,y+1)],sun,.6)
        for y in (10,16,22,29,35):
            for x in range(3,30,7):
                line([(x,y+1.9),(x+3,y+2.2),(x+6,y+1.8)],shadow,2.3)
                line([(x,y),(x+3,y+.25),(x+6,y)],(94,80,56,215),2.1)
                line([(x+.8,y-.65),(x+4.8,y-.65)],sun,.7)
        line([(1,38),(17,39),(33,38)],shadow,1.3)
    handle = [(45,6.7),(46.3,3.3),(55.6,3.3),(57.3,6.7)]
    stroke(tile, [(x,y+.8) for x,y in handle],shadow,2.6)
    stroke(tile, handle,(104,88,61,255),2.1)
    stroke(tile,handle[1:3],sun,.85)
    # UV bounds of the three projecting pouch faces from the vest wireframe.
    for x in (6,14.3,22.6):
        panel(tile,[(x,25.3),(x+5.9,25.4),(x+5.7,33),(x+.2,33)],(126,110,78,255))
        stroke(tile,[(x+.4,26),(x+.5,32.3),(x+5.5,32.5)],shadow,1)
        panel(tile,[(x,25.3),(x+5.9,25.3),(x+5.7,28),(x+3,29),(x+.2,28.3)],(88,76,54,255))
        stroke(tile,[(x+.4,25.6),(x+5.4,25.6)],sun,.8)
        stroke(tile,[(x+.4,28.3),(x+3,29),(x+5.6,28)],shadow,.8)
        stroke(tile,[(x+3,29.7),(x+3,31.5)],(162,143,102,220),1)


def paint_tile(name, seed):
    _, _, w, h = parts[name]['rect']
    colour = parts[name]['color']
    tile = Image.new('RGB',(w*S,h*S))
    halves = 2 if name in ('torso','vest') else 1
    for i in range(halves):
        x = i*w//halves
        width = (i+1)*w//halves-x
        if name in ('foot_L','hand_L'):
            on_canvas(leather,x,0,width,h,colour,tile,seed=seed)
        elif name == 'vest':
            base = folds(width,h,colour,seed=seed+i,n=3,strength=.48)
            grain = weave(width,h,colour,cell=2.7,seed=seed+i)
            tile.paste(Image.blend(base,grain,.19).resize((width*S,h*S),Image.Resampling.BICUBIC),(x*S,0))
        elif name != 'ponytail':
            on_canvas(folds,x,0,width,h,colour,tile,seed=seed+i,
                      strength=.38 if name=='helmet' else 1.3,
                      direction=63,n=3 if name in ('uparm_L','forearm_L','helmet') else 5)
    if name == 'ponytail':
        return feather(w,h,HAIR,19).resize(tile.size,Image.Resampling.BICUBIC)
    if name == 'vest':
        carrier(tile)
        return tile
    if name not in ('hand_L','foot_L'):
        tile = woodland(tile,colour,seed)
    if name == 'helmet':
        for y, col, width in [(25.8,sun,.7),(27.1,shadow,2.3),(30.9,sun,.8),(32,shadow,1.8)]:
            stroke(tile,[(0,y),(w,y)],col,width)
        for x in (2,8.5,15.8,23,30):
            stroke(tile,[(x,25.1),(x+.4,28.6)],(58,58,40,255),1.8)
            stroke(tile,[(x-.3,25.2),(x,28)],sun,.6)
    elif name == 'torso':
        stroke(tile,[(11,0),(15,4.5),(21,8),(27,4),(31,0)],shadow,1.7)
        stroke(tile,[(10.5,0),(15,5.5),(21,9),(28,4.6)],sun,.7)
        stroke(tile,[(50,2),(59,6),(67,6.4),(76,2)],shadow,1)
        stroke(tile,[(63,.5),(63.8,44)],(41,39,29,68),2)
        stroke(tile,[(0,48.5),(w,48.5)],shadow,1)
    elif name == 'hips':
        stroke(tile,[(0,3),(w,3)],shadow,2)
        stroke(tile,[(25,5),(25.7,16),(23,18)],shadow,1.1)
    elif name in ('thigh_L','uparm_L'):
        stroke(tile,[(w*.22,0),(w*.25,h)],shadow,1)
        stroke(tile,[(w*.22+.8,0),(w*.25+.8,h)],sun,.55)
        if name=='thigh_L':
            pocket(tile,5,10,17,18)
        else:
            pocket(tile,2.7,8,10,12)
    elif name == 'shin_L':
        y,x = np.mgrid[:h*S,:w*S]/S
        radius = ((abs((x-26)/10.5))**3+(abs((y-8)/8))**3)**(1/3)
        mask = np.clip((1-radius)*11,0,1)[...,None]
        value = .68+.45*np.exp(-((x-23)/9)**2-((y-5)/7)**2)-.2*np.exp(-((radius-.87)/.09)**2)
        tile = rgb_image(np.asarray(tile)*(1-mask)+mask*np.array([80,79,62])*value[...,None])
        stroke(tile,[(0,40),(w,40)],(161,149,110,150),1.2)
        stroke(tile,[(0,42),(w,42)],shadow,1.5)
    elif name == 'forearm_L':
        stroke(tile,[(9,0),(11,23)],shadow,.9)
        stroke(tile,[(0,24.8),(w,24.8)],shadow,1.3)
    elif name == 'hand_L':
        stroke(tile,[(3,3),(14,4)],shadow,2.2)
        for x in (3.5,7,10.5,14):
            stroke(tile,[(x,11),(x+2,11.4)],(104,102,82,210),1.5)
            stroke(tile,[(x+2.2,13),(x+1.8,18),(x+.9,22)],shadow,1)
    elif name == 'foot_L':
        for x in (10,14,18,22):
            y = 5.1-.14*x
            stroke(tile,[(x,y+.4),(x+3,y+2.5)],shadow,2)
            stroke(tile,[(x,y+2.8),(x+3,y+.4)],(144,127,100,225),1.1)
        stroke(tile,[(0,8.5),(13,8.9),(35,8.5)],(146,123,91,175),.85)
        stroke(tile,[(0,10),(35,10)],(32,29,26,255),1.9)
    return tile


def box(rect):
    x,y,w,h = rect
    return x,y,x+w,y+h


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.Resampling.NEAREST)
    for seed,name in enumerate(parts,11):
        if name in ('head','mouth','hair','neck','ears'):
            continue
        x,y,w,h = parts[name]['rect']
        canvas.paste(paint_tile(name,seed),(x*S,y*S))
    atlas = canvas.resize(base.size,Image.Resampling.LANCZOS).quantize(colors=256,dither=Image.Dither.NONE).convert('RGB')
    atlas = paint_head(MODEL_DIR,atlas,skin='#c08a62',hair=HAIR,iris='#2a1a10',
                       brow_tilt=.3,brow_weight=1.3,smile=0,contrast=1.2,lash=.9,
                       fringe=0,hairline=.11,blush=.15)
    for p in parts.values():
        if p['uv']=='tube':
            x,y,w,h = p['rect']
            edge = Image.blend(atlas.crop((x,y,x+1,y+h)),atlas.crop((x+w-1,y,x+w,y+h)),.5)
            atlas.paste(edge,(x,y))
            atlas.paste(edge,(x+w-1,y))
    eye = parts['head']['face_marks']['eye_on_image_left']
    cx,cy = eye[0]+3,eye[1]+eye[3]+6
    y,x = np.mgrid[-3:4,-5:6]
    dirt = (.22*np.exp(-(x/3.9)**2-((y+.3*x)/1.1)**2)
            +.08*np.exp(-((x+1)/2.8)**2-((y+.2*x-1.7)/.75)**2))[...,None]
    pos = (cx-5,cy-3)
    cheek = np.asarray(atlas.crop(box((*pos,11,7))))
    atlas.paste(rgb_image(cheek*(1-dirt)+np.array([67,61,46])*dirt),pos)
    atlas = sync_mouth_frames(MODEL_DIR,atlas)
    mouth = layout['mouth_anim']
    assert atlas.crop(box(mouth['target'])).tobytes()==atlas.crop(box(mouth['frames']['closed'])).tobytes()
    atlas.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()
