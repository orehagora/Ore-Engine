"""Repaint this actor's RGB atlas from its UV layout and flat base."""
import json
from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
layout = json.loads((ROOT / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
SKIN = '#c48e6a'
S = 4


def bell(distance, radius):
    return np.exp(-(distance / radius) ** 2)


def garment(name, w, h, colour, seed):
    tile = Image.new('RGB', (w*S, h*S))
    v, u = np.mgrid[:h*S, :w*S] / np.array([h*S-1, w*S-1])[:, None, None]
    if name == 'foot_L':
        on_canvas(leather, 0, 0, w, h, colour, tile, big=S, seed=seed)
        shade = 1 - .52 * (v > .81) + .23 * bell(v-.80, .042)
        shade -= .23 * bell(u - (.51-.19*v), .022)
        for offset in (.41,.49,.57):
            shade += .39*bell(u-offset+.10*v,.018)*bell(v-.29,.16)
    else:
        torso = name == 'torso'
        panels = 2 if torso else 1
        for i in range(panels):
            pw = w // panels
            on_canvas(folds, i*pw, 0, pw, h, colour, tile, big=S,
                      seed=seed+i, n=5 if torso else 3, strength=1.16,
                      direction=68 if torso else 76, spread=35)
        shade = np.ones_like(u)
        if torso:
            panel_u = (u*2) % 1
            collar = np.sqrt(((panel_u-.5)/.29)**2 + (v/np.where(u<.5,.13,.077))**2)
            shade -= .36*bell(collar-.86,.19) + .25*bell(v-.96,.016)
            shade += .12*bell(collar-1.09,.09)
            shade -= .13*bell(u-.75,.045)*bell(v-.38,.42)
        elif name in ('thigh_L','shin_L'):
            shade -= .25*bell(u-.20,.016)
            shade += .13*bell(u-.22,.012)
            if name == 'thigh_L':
                shade -= .30*bell(v-(.22-.8*(u-.25)),.016)*bell(u-.35,.12)
            else:
                shade -= .23*bell(v-.95,.022)
        elif name == 'forearm_L':
            shade -= .27*bell(v-.94,.04)
        elif name == 'hips':
            shade -= .30*bell(v-.16,.12)
    return Image.fromarray(np.uint8(np.clip(np.asarray(tile)*shade[:,:,None],0,255)))


def hand(w,h):
    y,x = np.mgrid[:h*S,:w*S] / S
    light = .95-.32*((x-9)/10)**2-.16*y/h
    for finger in (4.3,8.0,11.8):
        light -= .25*bell(x-finger-.12*(22-y),.55)*bell(y-22,6)
        light += .12*bell(x-finger-1.6,1.1)*bell(y-17,1.6)
    return Image.fromarray(np.uint8(np.array(ImageColor.getrgb(SKIN)) *
                           light[:,:,None]**np.array([1,1.18,1.35])))


def complexion(img):
    head = parts['head']
    x,y,w,h = head['rect']
    yy,xx = np.mgrid[y:y+h,x:x+w]
    marks = head['face_marks']
    nx,ny = marks['nose']
    mx,my = marks['mouth']
    side = abs(xx-mx)
    pixels = np.array(img.crop((x,y,x+w,y+h)),float)
    # Follicles thin out toward the upper cheeks and just below the lower lip.
    jaw = np.clip((yy-my-2+.67*side)/4,0,1)
    lip = bell(side-4.0,5.5)*bell(yy-my+4.6,2.1)
    protect = 1-np.exp(-((xx-mx)/8)**6-((yy-my)/3.3)**6)
    field = np.maximum(jaw,lip)*protect*np.clip((yy-ny+np.maximum(side-9,0)*.40-1)/2,0,1)
    rnd = np.random.default_rng(429)
    follicles = rnd.random((h,w)) ** 3
    stubble = field*(.09+.33*follicles) + .10*lip*protect
    pixels += (np.array([30,29,31])-pixels)*stubble[:,:,None]
    for key in ('eye_on_image_left','eye_on_image_right'):
        ex,ey,ew,eh = marks[key]
        off = (xx-ex-ew/2)/(ew*.55)
        bag = np.exp(-off**4)*bell(yy-ey-eh-2.2+1.3*off**2,1.6)*(yy>=ey+eh)
        pixels += (np.array([76,58,59])-pixels)*(.35*bag[:,:,None])
    for height,width in ((23,11),(26,15)):
        line = bell(yy-height+.016*(xx-nx)**2-.35*np.sin(xx*.4),.68)*bell(xx-nx,width)
        pixels *= 1-.115*line[:,:,None]
    img.paste(Image.fromarray(np.uint8(pixels)),(x,y))


def paint():
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.Resampling.NEAREST)
    tiles = []
    for seed,(name,p) in enumerate(parts.items(),31):
        x,y,w,h = p['rect']
        if name in ('head','hair','neck','mouth','ears'):
            continue
        tile = hand(w,h) if name=='hand_L' else garment(name,w,h,p['color'],seed)
        canvas.paste(tile,(x*S,y*S))
        tiles.append((x,y,w,h,tile))
    img = canvas.resize(base.size,Image.Resampling.LANCZOS)
    # Restore independently filtered boundaries where islands touch.
    for x,y,w,h,tile in tiles:
        img.paste(tile.resize((w,h),Image.Resampling.LANCZOS),(x,y))
    img = img.quantize(colors=256,dither=Image.Dither.NONE).convert('RGB')
    img = paint_head(ROOT,img,skin=SKIN,hair='#2e2420',iris='#513d2e',
                     brow_tilt=-.55,smile=-.32,contrast=1.26,eye_open=.77,
                     socket_depth=1.35,lash=.75,fringe=4,hairline=.21,
                     sclera='#a99a89',eye_glint='#d9cabc')
    # Lift contrast along the existing crown-to-tip strokes from paint_head.
    x,y,w,h = parts["hair"]["rect"]
    hair_pixels = np.array(img.crop((x,y,x+w,y+h)),float)
    row_mean = hair_pixels.mean(axis=1,keepdims=True)
    strands = row_mean + 1.7*(hair_pixels-row_mean)
    img.paste(Image.fromarray(np.uint8(np.clip(strands,0,255))),(x,y))
    complexion(img)
    for p in parts.values():
        if p['uv']=='tube':
            x,y,w,h = p['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    sync_mouth_frames(ROOT,img).save(ROOT / 'texture.png')


if __name__=='__main__':
    paint()


