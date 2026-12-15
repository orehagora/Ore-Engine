"""Repaint the sealed helmet donor atlas from its UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
SKIN = '#c08a64'


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x+.5)/S, (y+.5)/S


def rgb(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


def line(im, points, color, width=1):
    ImageDraw.Draw(im).line([(round(x*S), round(y*S)) for x, y in points],
                            fill=color, width=round(width*S), joint='curve')


def material(fn, w, h, color, **kwargs):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, color, tile, **kwargs)


def helmet(w, h, color):
    x, y = grid(w, h)
    # Eight UV columns wrap from the back seam around the crown.
    facet = np.clip(((x-.5)*8/(w-1)).astype(int), 0, 7)
    exposure = np.array([.61, .75, 1., 1.20, 1.05, .83, .66, .56])[facet]
    crown = np.where(y < 1, 1.30, np.where(y < 6.94, 1.16, 1.))
    shade = exposure*crown
    # The last two mesh rings form the overlapping lips of the flared seal.
    shade = np.where(y >= 34.09, .21+.24*exposure, shade)
    shade += np.where((y >= 37.79) & (y < 39), .12, 0)
    coat = np.array(ImageColor.getrgb(color))*shade[..., None]
    im = rgb(.97*coat + .03*np.asarray(material(metal, w, h, color)))
    for i in range(1, 8):
        edge = .5+i*(w-1)/8
        bevel = tuple(int(v) for v in np.array([116, 133, 99])*exposure[0, int(edge*S)])
        line(im, [(edge,1),(edge,33.5)], bevel, .85)
    for mirror in (False, True):
        def side(points):
            return [(w-a if mirror else a, b) for a, b in points]

        # Clipped corners distinguish the inset cheek guard from the outer shell.
        cheek = side([(7,22),(11,19),(20,21),(24,30),(23,33),(10,33)])
        draw = ImageDraw.Draw(im)
        draw.polygon([(round(a*S), round(b*S)) for a,b in cheek],
                     fill='#515e42' if mirror else '#687852')
        line(im, cheek[:4], '#83916d' if mirror else '#98a784', 1)
        line(im, cheek[3:]+cheek[:1], '#2c3528', 1)
        for row in (24.5, 27.5, 30.5):
            line(im, side([(12,row+.8),(18,row+.8)]), '#7a876b', .6)
            line(im, side([(12,row),(18,row)]), '#20291f', 1.25)
        line(im, side([(0,14.5),(8,14.5),(12,11),(20,11)]), '#323c2d', .85)
    for path in [[(10,19.8),(11,19),(13,19.5)], [(33.5,3),(33.5,5)],
                 [(22,25.6),(22.8,27.3)], [(69,21),(70.8,20.5)],
                 [(55.5,8),(55.5,9.5)], [(77.7,32.8),(79,32.5)]]:
        line(im, path, '#a5a8a0', 1)
    return im


def glass(w, h):
    x, y = grid(w, h)
    smoke = .69+.32*np.exp(-((x-13)/12)**2)-.13*y/h
    im = rgb(smoke[...,None]*np.array(ImageColor.getrgb('#1a2028')))
    # Follow the five-pixel brow and tapered stem of the front-projected T.
    for points in [[(.5,.5),(.5,4.8),(10.5,4.8),(11.7,12.4)],
                   [(32.5,1),(32.4,4.8),(22.5,4.8),(21.3,12.4),(11.7,12.4)]]:
        line(im, points, '#375253', .85)
    line(im, [(2,2.8),(8,1.6),(22,1.6),(29,2.1)], '#879d9f', .9)
    line(im, [(6,1.9),(9,1.5),(18,1.5)], '#c7d2ce', .85)
    return im


def garment(part, w, h, color, seed):
    x,y = grid(w,h)
    if part == 'torso':
        panels = []
        for back in (False, True):
            pw = w//2
            panel = material(folds,pw,h,color,seed=seed+back,n=6,direction=67,spread=32)
            u,v = grid(pw,h)
            shade = 1-.38*np.exp(-((u-24)/10)**2-(v/9)**2)
            if back:
                shade -= .22*np.exp(-((u-24)/3.4)**2-((v-29)/27)**2)
            panel = rgb(np.asarray(panel)*shade[...,None])
            seam = [(0,11),(8,13),(14,17),(34,17),(40,13),(48,11)] if back else [(0,8),(8,11),(13,18),(18,20),(30,20),(35,18),(40,11),(48,8)]
            line(panel, [(a,b+1) for a,b in seam], '#666b6e', .75)
            line(panel, seam, '#292c30')
            if not back:
                line(panel, [(24,4),(24,56)], '#303338', 1.4)
                line(panel, [(24,9),(24,12)], '#818487', 1.3)
            panels.append(panel)
        tile = Image.new('RGB',(w*S,h*S))
        for i,panel in enumerate(panels):
            tile.paste(panel,(i*panel.width,0))
        return tile
    if part == 'hand_L':
        tone = .69+.28*np.exp(-((x-9)/6)**2)-.17*np.exp(-(y/4)**2)
        tone += .08*np.cos((x-.3)*1.65)*np.exp(-((y-16)/3)**2)
        tile = rgb(tone[...,None]*np.array(ImageColor.getrgb(SKIN)))
        for a in [4.5,7.8,11]:
            line(tile, [(a,16),(a-.7,21),(a-1,25)], '#79523d', .75)
        return tile
    if part == 'foot_L':
        tile = material(leather,w,h,color,seed=seed)
        line(tile, [(0,10),(20,9.5),(40,10)], '#201914', 2)
        line(tile, [(21,1),(24,5),(24.5,9)], '#79614d', .75)
        return tile
    if part == 'hips':
        tile = material(weave,w,h,color,cell=3.5)
        line(tile, [(7,3),(11,3),(11,6),(7,6),(7,3)], '#72717a')
        return tile
    tile = material(folds,w,h,color,seed=seed,n=5 if 'thigh' in part or 'shin' in part else 3,
                    direction=68,spread=27,strength=1.5)
    if part == 'thigh_L':
        path = [(8,5),(19,5),(18,18),(15,20),(7,19),(8,5)]
        line(tile,path,'#27272d',1.3)
        line(tile,[(8,8),(18,9)],'#61616a',1)
    elif part == 'shin_L':
        line(tile,[(9,0),(10,17),(8,37),(9,53)],'#26262d',1)
    else:
        line(tile,[(w*.25,0),(w*.30,h*.35),(w*.22,h-2)],'#32353a')
        line(tile,[(0,h-1.2),(w,h-1.2)],'#292c30',1)
    return tile


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    atlas = base.resize((base.width*S,base.height*S), Image.NEAREST)
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    regions = []
    for seed, island in enumerate(layout['islands'],1):
        name = island['part']
        if island['shares'] or name in ('head','mouth','hair','neck'):
            continue
        a,b,w,h = island['rect']
        color = island['color']
        if name == 'hat':
            tile = helmet(w,h,color)
        elif name == 'visor':
            tile = glass(w,h)
        elif name == 'hood_hidehair':
            tile = material(metal,w,h,color)
        else:
            tile = garment(name,w,h,color,seed)
        atlas.paste(tile,(a*S,b*S))
        regions.append((a,b,w,h,island['uv'],name))
    # Isolated Lanczos footprints prevent bleed at abutting island edges.
    sheet = base.copy()
    accents = []
    for a,b,w,h,uv,name in regions:
        tile = atlas.crop((a*S,b*S,(a+w)*S,(b+h)*S)).resize((w,h),Image.LANCZOS)
        if uv == 'tube':
            tile.paste(tile.crop((0,0,1,h)), (w-1,0))
        if name in ('hat','visor'):
            count = 48 if name == 'hat' else 24
            accents.append((tile.quantize(count,dither=Image.NONE).convert('RGB'),(a,b)))
        else:
            sheet.paste(tile,(a,b))
    sheet = sheet.quantize(colors=184,dither=Image.NONE).convert('RGB')
    for tile, position in accents:
        sheet.paste(tile,position)
    sheet = paint_head(str(MODEL_DIR),sheet,skin=SKIN,iris='#554833',hair='#3a2a1e',
                       brow_tilt=1.,smile=-.45,contrast=1.27,lash=.75)
    sync_mouth_frames(str(MODEL_DIR),sheet).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()


