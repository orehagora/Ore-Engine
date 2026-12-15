"""Paint the s_knight atlas from its original UV layout at four times resolution."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
S = 4
STEEL = '#8a9098'
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}


def gaussian(distance, radius):
    return np.exp(-(distance / radius) ** 2)


def bevel(distance, width=1):
    """A narrow lit lip above an overlapping plate's cast shadow."""
    return 48 * gaussian(distance + .65, width) - 53 * gaussian(distance - .75, width)


def tile(name, w, h, seed, polished=False):
    surface = Image.new('RGB', (w*S, h*S))
    y, x = np.mgrid[:h*S, :w*S] / S
    u, v = x / w, y / h
    front = np.sin(np.pi*u)**2
    if name in ('hips', 'thigh_L', 'uparm_L', 'neck'):
        on_canvas(weave, 0, 0, w, h, '#5a5e64', surface, cell=3, seed=seed)
        light = .68 + .40*front - .24*gaussian(v-.10, .16)
        return Image.fromarray((np.asarray(surface)*light[..., None]).astype('uint8'))
    if name == 'plume':
        if polished:
            # The rows run from the socket to the swept tip. Offset individual
            # fibres slightly so they turn with the tuft without crossing it.
            rng = np.random.RandomState(seed)
            light = .48 + .29*front + .27*gaussian(v-.42,.27) - .22*v**2
            for start in np.arange(0,w,2.5):
                centre = start + rng.uniform(-.5,.5) + rng.uniform(-1,1)*np.sin(np.pi*v)
                dist = (x-centre+w/2) % w - w/2
                light += .35*gaussian(dist,.62) - .23*gaussian(dist-.95,.59)
            return Image.fromarray((light[...,None]*[168,42,56]).clip(0,255).astype('uint8'))
        phase = 2*np.pi*(10*u + .33*np.sin(2*np.pi*u+2*v) + .45*v)
        strands = .16*np.sin(phase) + .09*np.cos(phase*2)
        light = .46 + .41*front + .23*gaussian(v-.28,.21) + strands - .19*v
        return Image.fromarray((light[..., None]*[154,42,42]).clip(0,255).astype('uint8'))

    on_canvas(metal, 0, 0, w, h, STEEL, surface, seed=seed, streak=.40)
    # Bend the kit's brushed reflection around the widest part of the plate.
    pixels = np.asarray(surface)
    offset = .075*w*np.sin(np.pi*v)
    sample = np.clip(((x+offset)*S).astype(int), 0, w*S-1)
    base = pixels[np.arange(h*S)[:, None], sample].astype(float)
    light = 8 + 19*front - 19*v
    rivets = []

    if name.startswith('torso'):
        side = abs(2*u-1)
        chest = (.62 if name == 'torso_front' else .54) - .23*side**1.6
        light += 45*gaussian(v-.28,.22)*gaussian(side-.40,.35)
        light -= 41*gaussian(v-chest,.075)
        light += 29*gaussian(x-w*.48,1.05) - 25*gaussian(x-w*.53,1.4)
        light += bevel(y-(3.7-4*side**2)) + bevel(y-h*(.96-.08*side))
        for sign in (-1,1):
            rivets.extend([(w*(.5+sign*.30),5), (w*(.5+sign*.31),h*.90)])
    elif name == 'helmet':
        if polished:
            base = .10*np.asarray(surface.filter(ImageFilter.GaussianBlur(3*S))) + [76,80,85]
            light = 49*(1-v) + 29*front*(1-.45*v) - 14*np.sin(2*np.pi*u)**2
            # Signed distance across the sagittal plane joins the front and
            # rear halves of the same reflection at the crown.
            across = w*np.sin(2*np.pi*u)/(2*np.pi)
            crown = np.clip((10-y)/2,0,1)
            light += crown*(38*gaussian(across-1,1.25) - 31*gaussian(across+1.1,1.2))
        else:
            ridge = np.minimum(abs(x-w*.50), np.minimum(x,w-x))
            light += 32*gaussian(ridge,1) - 19*gaussian(ridge-1.7,.8)
            light += 25*gaussian(v-.18,.19)
        if polished:
            light += .32*bevel(y-9,.60) + .55*bevel(y-10.8,.60)
        else:
            light += bevel(y-7) + bevel(y-10.4)
        light += bevel(y-h+2)
        for edge in (.30,.60):
            light -= 53*gaussian(x-w*edge,1.1)*(y>10.6)
        rivets = [(i,9.8 if polished else 8.6) for i in range(4,w,8)]
        rivets += [(i,h-3) for i in range(3,w,7) if i/w<.28 or i/w>.62]
    elif name in ('tassets','pauldron_L','gorget'):
        depth = {'tassets':2.0,'pauldron_L':1.3,'gorget':.8}[name]
        phase = (y-depth*front) / (h/3)
        band = phase % 1
        light += 23*(1-2*band)
        for i in range(4):
            light += bevel(y-(i*h/3+depth*front-.5),.85)
        if name == 'pauldron_L':
            light += 46*gaussian(v-.13,.13)*gaussian(u-.45,.24)
        if name != 'gorget':
            for i in range(3):
                for col in (.09,.34,.66,.91):
                    rivets.append((w*col,(i+.40)*h/3+depth*np.sin(np.pi*col)**2))
    elif name == 'shin_L':
        point = 5+10*np.maximum(0,1-abs(2*u-1)*1.6)
        light += bevel(y-point,1.05) + 35*gaussian(y-point+5,4)*front
        light += 25*gaussian(x-w*.50,1.3)*front - 16*gaussian(x-w*.55,1.6)
        light += bevel(y-h+2)
        rivets = [(w*.24,5),(w*.76,5)]
    elif name == 'forearm_L':
        light += bevel(x-w*.24,.75)*(v<.87) + bevel(y-22.9,.72)
        rivets = [(w*.24,3),(w*.24,19)]
    elif name == 'hand_L':
        light += bevel(y-11-.7*np.cos(2*np.pi*u))
        for col in (4.8,7.6,10.5):
            light -= 57*gaussian(x-col-.10*(16-y),.70)*(y>11)
        light += bevel(y-16.5,.65) + 23*gaussian(y-10,1.5)
    elif name == 'foot_L':
        for mid in (5,10,15,21):
            light += bevel(x-mid+.32*(y-5),.75)
        light -= 58*np.clip(y-8.3,0,1)
    surface = Image.fromarray((base+light[...,None]).clip(23,198).astype('uint8'))
    draw = ImageDraw.Draw(surface)
    for cx,cy in rivets:
        for radius,dy,colour in ((1.55,0,'#363a40'),(.95,-.18,'#858991'),(.48,-.48,'#c0c2bd')):
            if polished and cy < 11:
                radius *= .58
            draw.ellipse(((cx-radius)*S,(cy+dy-radius)*S,(cx+radius)*S,(cy+dy+radius)*S), fill=colour)
    return surface


def box(part):
    x,y,w,h = parts[part]['rect']
    return x,y,x+w,y+h


def face_details(img):
    x0,y0,x1,y1 = box('head')
    face = np.asarray(img.crop((x0,y0,x1,y1))).astype(float)
    marks = parts['head']['face_marks']
    mx,my = marks['mouth']
    yy,xx = np.mgrid[y0:y1,x0:x1]
    side = abs(xx-mx)
    edge = my-3.5 + 5.2*gaussian(side,7)
    amount = np.clip((yy-edge+1)/2.4,0,1)*(yy>marks['nose'][1]+1)
    lip_x,lip_y,lip_w,lip_h = marks['mouth_box']
    lip_distance = np.sqrt(((xx-lip_x-lip_w/2)/(lip_w/2))**2 +
                           ((yy-lip_y-lip_h/2)/(lip_h/2))**2)
    amount *= np.clip((lip_distance-.92)/.9,0,1)
    hair = .78*face*[.61,.58,.54] + .22*np.array([82,54,39])
    face = face*(1-amount[...,None])+hair*amount[...,None]
    scar = gaussian(xx-(mx+13-.78*(yy-35)),.64)*gaussian(yy-38,3.0)
    face += scar[...,None]*(np.array([229,185,151])-face)*.56
    img.paste(Image.fromarray(face.astype('uint8')), (x0,y0))


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S, base.height*S),Image.NEAREST)
    for seed,(name,part) in enumerate(parts.items(),1):
        x,y,w,h = part['rect']
        if name in ('head','hair','mouth'):
            continue
        if name == 'torso':
            for i,label in enumerate(('torso_front','torso_back')):
                canvas.paste(tile(label,w//2,h,seed+i),((x+i*w//2)*S,y*S))
        else:
            canvas.paste(tile(name,w,h,seed),(x*S,y*S))
    # The original procedural coats also determine the shared armour palette.
    # Fit the two finish coats locally so their colours cannot shift other parts.
    indexed = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE)
    img = indexed.convert('RGB')
    for name in ('helmet','plume'):
        x,y,w,h = parts[name]['rect']
        seed = list(parts).index(name)+1
        coat = tile(name,w,h,seed,polished=True).resize((w,h),Image.LANCZOS)
        if name == 'helmet':
            coat = coat.quantize(palette=indexed,dither=Image.NONE)
        else:
            coat = coat.quantize(colors=10,dither=Image.NONE)
        img.paste(coat.convert('RGB'),(x,y))
    neck = img.crop(box('neck'))
    paint_head(MODEL_DIR,img,skin='#c08a64',iris='#3a4a5a',hair='#3a2a1e',contrast=1.3,
               brow_tilt=.5,brow_weight=1.4,smile=.2,lash=.7)
    img.paste(neck,box('neck'))
    for part in parts.values():
        if part['uv']=='tube':
            x,y,w,h = part['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    face_details(img)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()
