"""Paint the closed bascinet actor atlas from the kit materials and UV manifest."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL = Path(__file__).resolve().parent
SCALE = 4
SKIN = '#c08a64'
STEEL = '#8a9098'
layout = json.loads((MODEL / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands']}


def bell(distance, width):
    return np.exp(-(distance / width) ** 2)


def material(fn, w, h, color, **options):
    canvas = Image.new('RGB', (w * SCALE, h * SCALE))
    on_canvas(fn, 0, 0, w, h, color, canvas, big=SCALE, **options)
    return np.asarray(canvas, dtype=float)


def steel_plate(name, w, h, x, y):
    u, v = x / w, y / h
    base = material(metal, w, h, STEEL, streak=.49, seed=13)
    # Broad reflected light follows the dome and the two planes of the snout.
    distance = u - .5
    light = (.22 + .21 * bell(distance + .12 + .09*v, .20)
             - .13*v + .10 * bell(v - .22 - .25*abs(distance), .16))
    grain = Image.fromarray(np.random.RandomState(37).randint(0, 255, (12, 24)).astype('uint8'))
    grain = np.asarray(grain.resize((w*SCALE,h*SCALE), Image.BICUBIC)) / 255 - .5
    value = .76 * base[:,:,1] / 144 + light + .085 * grain
    if name == 'hat':
        # Shift the reflection across the eight crown facets as the dome narrows.
        facet = np.floor(u*8)/8 + 1/16
        arc = v - (.27 + .30*abs(facet-.42))
        value += .15*bell(arc,.13) - .15*bell(distance+.035,.035)
        value += .22*bell(distance,.015)*(1-.48*v)
        value += .10*np.cos(2*np.pi*(facet-.4))*bell(v-.19,.25)
        value += .12*bell(y-36.9,1.0) - .10*bell(y-35.6,.65)
        # The skull ends at local y=31.68. The last two mesh bands form the gorget.
        value += -.17*bell(y-32.6,.8) + .12*bell(y-33.6,.7)
        value += .15*bell(y-40.1,1.05) - .10*bell(y-41.7,.7)
        for cx in (8, 22, 36, 50, 64):
            radius = np.hypot(x-cx, y-38.7)
            value += -.46*bell(radius,1.4) + .79*bell(np.hypot(x-cx+.4,y-38.2),.79)
    elif name == 'hat_visor':
        value += .24*bell(x-14.8,.6) - .13*bell(x-16.0,1.1)
        value += .17*bell(y-11.4+abs(distance)*7,2.4)
        value += .16*(1-2*u)*bell(y-15,6)
        value += .12*bell(y-4+abs(distance)*8,1.2)
        for cx in (19, 21.8, 24.6):
            value += .30*bell(np.hypot(x-cx,y-17.0),.85)
            value *= 1-.98*bell(np.hypot(x-cx,y-16.15),.90)
        slit = (abs(x-15) < 10.5)
        value += slit * (.18*bell(y-9.35,.65) - .12*bell(y-4.7,.65))
        value = np.where(slit & (abs(y-7)<2), .065+.018*abs(distance), value)
    return value[:,:,None] * np.array(ImageColor.getrgb(STEEL))


def cloth_panel(w, h, color, seed, x, y, torso=False, back=False):
    base = material(folds,w,h,color,seed=seed,n=5 if torso else 3,
                    strength=1.35,direction=72 if back else 106)
    u, v = x/w, y/h
    shade = np.ones_like(x)
    if torso:
        # Paired quilt stitching follows the flare of each padded panel.
        for offset in (-.36,-.18,0,.18,.36):
            d = x - w*(.5 + offset*(.84+.16*np.sin(v*np.pi)))
            shade += -.17*bell(d,.48) + .065*bell(d+.85,.85)
        shade -= (.19 if back else .34)*bell(np.hypot((u-.5)*2.3,v),.18)
        if back:
            shade -= .12*bell(u-.5,.105)
    shade += -.13*bell(y-h+2.8,.65) + .06*bell(y-h+2,.6)
    return base*shade[:,:,None]


def island(name, w, h):
    y,x = (np.indices((h*SCALE,w*SCALE))+.5)/SCALE
    u,v = x/w,y/h
    if name.startswith('hat') or name == 'hood_hidehair':
        rgb = steel_plate(name,w,h,x,y)
    elif name == 'torso':
        half=w//2
        panels = [cloth_panel(half,h,'#5a5e64',seed,x[:,:half*SCALE],y[:,:half*SCALE],
                              torso=True,back=i==1) for i,seed in enumerate((14,31))]
        rgb = np.concatenate(panels,axis=1)
    elif name == 'foot_L':
        rgb = material(leather,w,h,'#3a2a20',seed=22)
        rgb *= (1-.46*(v>.82)+.36*bell(v-.80,.051)+.15*bell(v-.55+.13*u,.09))[:,:,None]
    elif name == 'hand_L':
        shade = (.72+.30*bell(u-.49,.38)-.13*v+.08*bell(v-.53,.12))
        for i in (.27,.45,.63):
            shade -= .19*bell(u-i-.045*v,.035)*np.clip((v-.50)*5,0,1)
        rgb = np.array(ImageColor.getrgb(SKIN))*shade[:,:,None]
    elif name in ('forearm_L','uparm_L'):
        rgb=cloth_panel(w,h,'#5a5e64',19 if name=='uparm_L' else 33,x,y)
    else:
        seed={'hips':4,'thigh_L':13,'shin_L':9}[name]
        rgb=material(folds,w,h,'#35353d',seed=seed,n=3 if name=='hips' else 5,
                     direction=105,spread=28,strength=1.4)
    return Image.fromarray(np.clip(rgb,0,255).astype('uint8'))


def finish_helmet(sheet):
    # Apply the revised steel locally so the shared atlas palette stays stable.
    hx,hy,w,h = parts['hat']['rect']
    y,x = (np.indices((h*SCALE,w*SCALE))+.5)/SCALE
    steel = np.array(ImageColor.getrgb(STEEL))
    reflection = .5+.5*np.cos(2*np.pi*(x/w-.44))
    # The last three UV bands start at y=31.679, 34.567 and 36.303.
    pinch = .34+.14*reflection
    ring = (.88+.36*reflection+.19*bell(y-35.5,.6)
            -.18*bell(y-36.5,.55)+.32*bell(y-40.2,.65))
    for cx in (8,22,36,50,64):
        ring -= .61*bell(np.hypot(x-cx,y-38.7),1.25)
        ring += .89*bell(np.hypot(x-cx+.35,y-38.3),.64)
    band = np.where(y < 34.567,pinch,ring)
    polished = Image.fromarray((band[:,:,None]*steel).clip(0,255).astype('uint8'))
    polished = polished.resize((w,h),Image.LANCZOS)
    polished.paste(polished.crop((0,0,1,h)),(w-1,0))
    sheet.paste(polished.crop((0,32,w,h)),(hx,hy+32))

    vx,vy,w,h = parts['hat_visor']['rect']
    y,x = (np.indices((h*SCALE,w*SCALE))+.5)/SCALE
    center = w//2
    d = (x-center-.5)/(w/2)
    brushed = material(metal,w,h,STEEL,streak=.35,seed=13)[:,:,1]/144
    value = np.where(d < 0,.88,.49)+.21*brushed-.14*abs(d)-.08*y/h
    value += .13*bell(y/h-.40-.23*abs(d),.20)
    plate = Image.fromarray((value[:,:,None]*steel).clip(0,255).astype('uint8'))
    plate = plate.resize((w,h),Image.LANCZOS)
    for row in range(h):
        plate.putpixel((center,row),tuple((steel*(1.48-.24*row/h)).astype(int)))
    slit_top = round(.22*h)
    slit_left = round(.15*w)
    slit_right = slit_left+round(.70*w)
    plate.paste((10,11,13),(slit_left,slit_top,slit_right,slit_top+2))
    for col in range(slit_left,slit_right):
        lip = 1.27+.23*bell(col-center,3)-.18*(col>center)
        plate.putpixel((col,slit_top+2),tuple((steel*lip).astype(int)))
    for row,offsets in ((16,(2,5,8,11)),(20,(3,6,9))):
        for offset in offsets:
            for col in (center-offset-1,center+offset):
                plate.paste((29,31,35),(col,row,col+2,row+2))
                plate.putpixel((col,row),(54,57,62))
                plate.putpixel((col,row+2),(174,179,185))
    sheet.paste(plate,(vx,vy))


def paint():
    img=Image.open(MODEL/'texture_base.png').convert('RGB')
    canvas=img.resize((img.width*SCALE,img.height*SCALE),Image.NEAREST)
    painted=[]
    for name,p in parts.items():
        if name.endswith('_R') or name in ('neck','head','hair','mouth'):
            continue
        x,y,w,h=p['rect']
        tile=island(name,w,h)
        canvas.paste(tile,(x*SCALE,y*SCALE))
        painted.append((p,tile))
    img=canvas.resize(img.size,Image.LANCZOS)
    # Isolate the reconstruction filter at packed boundaries and preserve empty space.
    sheet=Image.open(MODEL/'texture_base.png').convert('RGB')
    for p,tile in painted:
        x,y,w,h=p['rect']
        region=img.crop((x,y,x+w,y+h))
        edge=tile.resize((w,h),Image.LANCZOS)
        # Use the isolated filter only where the atlas filter sees another island.
        if w > 6 and h > 6:
            edge.paste(region.crop((3,3,w-3,h-3)),(3,3))
        region=edge
        if p['uv']=='tube':
            seam=Image.blend(edge.crop((0,0,1,h)),edge.crop((w-1,0,w,h)),.5)
            region.paste(seam,(0,0))
            region.paste(seam,(w-1,0))
        sheet.paste(region,(x,y))
    sheet=sheet.quantize(colors=256,dither=Image.NONE).convert('RGB')
    finish_helmet(sheet)
    sheet=paint_head(MODEL,sheet,skin=SKIN,hair='#3a2a1e',iris='#52442e',
                     brow_tilt=.9,smile=-.3,lash=.7,contrast=1.25,eye_open=.87)
    x,y,w,h=parts['head']['rect']
    face=np.array(sheet.crop((x,y,x+w,y+h)),dtype=float)
    yy,xx=np.indices((h,w))
    marks=parts['head']['face_marks']
    mx,my=marks['mouth']
    lower=np.clip((yy-marks['nose'][1]-1)/7,0,1)
    jaw=np.clip((yy-my+3+abs(xx-mx)*.48)/7,0,1)
    lips=bell(xx-mx,8)*bell(yy-my,2.8)
    rng=np.random.RandomState(7)
    shadow=lower*jaw*(1-lips)*(.12+.11*rng.rand(h,w))
    face *= 1-shadow[:,:,None]
    sheet.paste(Image.fromarray(face.astype('uint8')),(x,y))
    sync_mouth_frames(MODEL,sheet).save(MODEL/'texture.png')


if __name__=='__main__':
    paint()
