"""Repaint the p_bull atlas from its UV layout. Run with Python, Pillow and NumPy."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1face import paint_head, sync_mouth_frames
from ps1cloth import leather, metal, on_canvas

ROOT = Path(__file__).resolve().parent
LAYOUT = json.loads((ROOT / 'islands.json').read_text())
PARTS = {p['part']: p for p in LAYOUT['islands'] if not p['shares']}
S = 4
HIDE = '#6a4430'
LANCZOS = Image.Resampling.LANCZOS


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x + .5)/(w*S), (y + .5)/(h*S)


def bell(x, y, cx, cy, rx, ry):
    return np.exp(-((x-cx)/rx)**2 - ((y-cy)/ry)**2)


def tone(color, light):
    rgb = np.array(ImageColor.getrgb(color))
    return np.clip(light[..., None] * rgb, 0, 255)


def mix(a, b, mask):
    m = np.clip(mask, 0, 1)[..., None]
    return a*(1-m) + b*m


def raster(a):
    return Image.fromarray(np.uint8(np.clip(a, 0, 255)))


def fur(img, seed, density, forehead=False):
    """Taper the nap and splay it from the bridge on the face."""
    rng = np.random.RandomState(seed)
    marks = Image.new('RGBA', img.size)
    d = ImageDraw.Draw(marks)
    w, h = img.size
    for _ in range(int(w*h*density/S**2)):
        x, y = rng.uniform(0,w), rng.uniform(0,h)
        spread = (x/w-.5)*1.9
        dx = (spread + .22*np.sin(y/h*5) + rng.normal(0,.35))*S
        dy = rng.uniform(1.1,3.6)*S
        if forehead:
            dx *= 1.7
            dy *= .80
        col = (201,151,103,24) if rng.rand() < .42 else (41,26,23,37)
        d.polygon([(x-S*.24,y),(x+S*.26,y),(x+dx,y+dy)],fill=col)
    return Image.alpha_composite(img.convert('RGBA'),marks).convert('RGB')


def body(name, w, h):
    u,v = grid(w,h)
    x = 2*u-1
    side = abs(x)
    light = .68+.29*np.cos(x*np.pi/2)**2-.12*v
    if name == 'torso':
        front = u < .5
        x = (u*4 % 2)-1
        side = abs(x)
        light = .72 + .19*(1-x*x) - .14*v
        def paired(cx, cy, rx, ry):
            return bell(side,v,cx,cy,rx,ry)
        chest = .50*paired(.42,.29,.38,.17)
        chest -= .34*paired(.43,.445-.075*side,.37,.040)
        chest += .18*paired(.46,.15-.075*side,.38,.035)
        chest -= .22*paired(0,.30,.045,.20)
        for level,width in ((.52,.24),(.685,.21),(.835,.18)):
            chest += .32*paired(width*.65,level,.16,.077)
            chest -= .15*paired(.15,level+.08-.045*side,.17,.029)
        chest += .27*paired(.63-.42*v,.66,.105,.26)
        chest -= .21*paired(.92,.35,.15,.23)
        back = .38*paired(.36,.22+.24*side,.27,.18)
        back += .29*paired(.23+.35*(1-v),.57,.20,.29)
        back -= .28*paired(.02,.49,.08,.48)
        back += .28*paired(.16,.79,.09,.28)
        light += 1.38*np.where(front,chest,back)
    elif name == 'hand_L':
        light += .25*bell(x,v,.08,.40,.70,.35)
        for knuckle in (-.63,-.21,.18,.58):
            light += .40*bell(x,v,knuckle,.58,.14,.10)
            light -= .34*bell(x,v,knuckle+.18-.08*v,.86,.045,.24)
    elif name == 'neck':
        light += .23*bell(side,v,.52-.24*v,.64,.14,.48) - .32*(1-v)**2
    else:
        params = {'thigh_L':(.31,.33,.52), 'shin_L':(.21,.25,.35),
                  'uparm_L':(.22,.53,.36),'forearm_L':(.34,.32,.43)}
        offset,level,length = params[name]
        light += .43*bell(x,v,-offset+.30*v,level,.29,length)
        light += .31*bell(x,v,.45-.24*v,level+.18,.22,length*.74)
        light -= .16*bell(x,v,.14-.22*v,level+.12,.065,length)
        light += .23*bell(side,v,.88,.38,.22,.28)
        light -= .23*(np.exp(-(v/.095)**2)+np.exp(-((v-1)/.12)**2))
        if name == 'uparm_L':
            light += .35*bell(x,v,0,.18+.13*(1-side),.66,.13)
        if name == 'shin_L':
            light += .24*bell(x,v,.10-.19*v,.61,.07,.36)
    return fur(raster(tone(HIDE,light)),sum(map(ord,name)),.72)


def skull(w,h):
    u,v = grid(w,h)
    x, y = u*w-w/2, v*h
    side = abs(x)
    lighting = .77 + .26*bell(x,y,0,20,25,34)
    lighting -= .24*bell(x,y,0,18,19,14)
    lighting += .31*bell(side,y,11,26+.29*(12-side),9,5)
    lighting -= .41*bell(side,y,13,35,8,5.5)
    lighting += .30*bell(side,y,17,42-.2*side,6,5)
    lighting += .29*bell(x,y,0,41,7,12)
    lighting -= .23*bell(side,y,24,51,7,16) + .20*v**3
    lighting += .42*bell(side,y,12,29-.39*(side-12),10,3)
    lighting -= .36*bell(side,y,12,32-.39*(side-12),11,2)
    lighting += .38*bell(side,y,17,44-.38*(side-17),6,4)
    lighting -= .28*bell(side,y,21,52,4.3,10)
    lighting += .33*bell(x,y,0,43,7,8) - .22*bell(side,y,8,40,3,7)
    # Paired hair currents sweep inward over the poll, breaking up the dome.
    crest = side - (2 + .033*(y-12)**2)
    lighting += .19*np.exp(-(crest/3.7)**2-((y-15)/12)**2)
    lighting -= .21*np.exp(-((crest-3)/2.6)**2-((y-17)/12)**2)
    lighting += .17*bell(side,y,17,58,6,6) - .21*bell(x,y,0,65,16,2.4)
    hide = fur(raster(tone(HIDE,lighting)),33,2.8,True)
    # A broad, softly squared nose pad; the corners fall back into the jowls.
    radius = (abs(x/20.5)**2.6 + abs((y-54.0)/10.7)**2.6)**(1/2.6)
    pad = np.clip((1.08-radius)/.32,0,1)
    roll = .80 + .27*bell(x,y,-2,48,16,5)-.36*((y-50)/17).clip(0,1)
    nose = tone('#b18e82',roll)
    nostril = ((side-10.9+.43*(y-50))/3.55)**2 + ((y-50.5)/3.40)**2
    nose += 19*np.exp(-((np.sqrt(nostril)-1.13)/.26)**2)[...,None]
    nose = mix(nose, np.array([37,25,24]), (1.22-nostril)/.65)
    nose += 14*bell(side,y,11.5,47.1,5,1.4)[...,None]
    nose -= 31*bell(side,y,12.3,56.5-.12*(side-12),4.1,.75)[...,None]
    nose -= 13*bell(x,y,0,54,1.2,3)[...,None]
    for px,py in ((13,54.4),(14.8,53.5),(11.9,55.6)):
        nose -= 19*bell(side,y,px,py,.6,.55)[...,None]
    return raster(mix(np.array(hide),nose,pad))


def material(name,w,h):
    u,v = grid(w,h)
    if name == 'ears':
        r = ((u-.53)/.42)**2+((v-.53+.18*(u-.5))/.27)**2
        return raster(mix(tone(HIDE,.99-.38*v),tone('#ab7569',.98-.43*v),
                          np.clip((1-r)*2,0,1)))
    if name == 'brows':
        light = 1.04-.43*v**1.6-.23*(np.cos(np.pi*u)**2)
        for level in (.40,.58,.735,.844,.926,.986):
            dist = v-level+.026*np.sin(np.pi*u)**2
            light -= .18*np.exp(-(dist/.016)**2)
            light += .11*np.exp(-((dist+.022)/.016)**2)
        horn = raster(tone('#d8c8a0',light))
        # The last four UV quads are the hoop, packed into the horn root.
        px,py,_,_ = PARTS[name]['rect']
        brass = metal(3,5,'#c8a040',streak=.50).resize((3*S,5*S),Image.Resampling.BICUBIC)
        horn.paste(brass,((74-px)*S,(63-py)*S))
        return horn
    img = Image.new('RGB',(w*S,h*S))
    on_canvas(leather,0,0,w,h,'#4a3a2a' if name=='hips' else '#3a2a20',img,seed=15)
    a = np.asarray(img).astype(float)
    if name == 'hips':
        a *= (1+.38*np.exp(-((v-.17)/.08)**2)-.36*np.exp(-((v-.51)/.10)**2))[...,None]
        img = raster(a)
        d = ImageDraw.Draw(img)
        d.rounded_rectangle((6*S,S,10*S,4*S),radius=2,outline='#a38b64',width=S)
        d.line((8*S,2*S,10*S,2*S),fill='#836d4b',width=2)
        return img
    a += (23*bell(u,v,.32,.65-.38*u,.34,.09)-19*np.exp(-((v-.91)/.09)**2))[...,None]
    return raster(a)


def box(rect):
    x,y,w,h = rect
    return x,y,x+w,y+h


def main():
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.Resampling.NEAREST)
    for name,part in PARTS.items():
        x,y,w,h = part['rect']
        if name=='mouth':
            continue
        if name=='head':
            tile = skull(w,h)
        elif name in ('brows','ears','hips','foot_L'):
            tile = material(name,w,h)
        else:
            tile = body(name,w,h)
        canvas.paste(tile,(x*S,y*S))
    # Resample each rectangle in isolation so neighboring islands cannot bleed.
    atlas = base.copy()
    for part in PARTS.values():
        b = box(part['rect'])
        tile = canvas.crop(tuple(i*S for i in b)).resize(tuple(part['rect'][2:]),LANCZOS)
        if part['uv']=='tube':
            tile.paste(tile.crop((0,0,1,tile.height)),(tile.width-1,0))
        atlas.paste(tile,b[:2])
    atlas = atlas.quantize(colors=256,dither=Image.Dither.NONE).convert('RGB')
    # These four hoop quads all sample column 75 plus its two neighbors.
    # The global hide-heavy palette loses the gold if this finish goes on earlier.
    hoop = metal(3,5,'#c8a040',streak=.5)
    for row in range(5):
        for col in range(3):
            sample = np.asarray(hoop.getpixel((col,row)))
            floor = np.array([205,163,69]) if col==1 else np.array([149,110,45])
            atlas.putpixel((74+col,63+row),tuple(np.maximum(sample,floor-row*3)))
    params = dict(iris='#a17437',hair='#503120',brow='#35231d',brow_tilt=1,
                  eye_open=.68,brow_weight=1.4,socket_depth=1.35,sclera='#877763',
                  eye_glint='#d7ae70',smile=-.25,lips='#5a403b',hairline=0,
                  fringe=0,contrast=1.18,blush=0)
    features = paint_head(ROOT,atlas.copy(),skin=HIDE,**params)
    marks = PARTS['head']['face_marks']
    for key in ('eye_on_image_left','eye_on_image_right'):
        x,y,w,h = marks[key]
        rect = (x-1,y-5,x+w+1,y+h+1)
        mask = Image.new('L',(w+2,h+6))
        ImageDraw.Draw(mask).rounded_rectangle((1,1,w,h+4),radius=3,fill=255)
        atlas.paste(features.crop(rect),rect[:2],mask.filter(ImageFilter.GaussianBlur(.65)))
    # Let the kit animate against muzzle-coloured skin, retaining its closed lip.
    mouth = paint_head(ROOT,atlas.copy(),skin='#ab8a7e',**params)
    anim = LAYOUT['mouth_anim']
    for frame in anim['frames'].values():
        b = box(frame)
        atlas.paste(mouth.crop(b),b[:2])
    x,y,w,h = anim['target']
    mask = Image.new('L',(w,h))
    ImageDraw.Draw(mask).ellipse((0,1,w-1,h-2),fill=255)
    atlas.paste(mouth.crop(box(anim['target'])),(x,y),mask.filter(ImageFilter.GaussianBlur(.65)))
    # Keep the animation perimeter registered to the muzzle even at full gape.
    closed = atlas.crop(box(anim['frames']['closed']))
    interior = Image.new('L',(w,h))
    ImageDraw.Draw(interior).rectangle((1,1,w-2,h-2),fill=255)
    for name in ('half','open'):
        rect = box(anim['frames'][name])
        atlas.paste(Image.composite(atlas.crop(rect),closed,interior),rect[:2])
    atlas = sync_mouth_frames(ROOT,atlas)
    atlas.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()
