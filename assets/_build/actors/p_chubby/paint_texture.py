"""Repaint the p_chubby atlas from its base and island layout."""
import json
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))

import numpy as np
from PIL import Image, ImageColor, ImageDraw
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
S = 4
SKIN = '#d09a78'
HAIR = '#3a2618'


def raster(values):
    return Image.fromarray(np.uint8(np.clip(values, 0, 255)))


def grid(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return (x+.5)/S, (y+.5)/S


def beard(w, h):
    rng = np.random.default_rng(214)
    x, y = grid(w, h)
    light = .66 + .33*np.cos((x/w-.5)*np.pi) - .24*(y/h)**2
    base = np.array(ImageColor.getrgb(HAIR))
    tile = raster(light[..., None]*base)
    brush = ImageDraw.Draw(tile)
    # Overlapping hooked locks, with the outer ridge lit and the inner turn in shadow.
    for row, cy in enumerate(np.arange(-2, h+5, 4.5)):
        for cx in np.arange(-3+(row%2)*3.2, w+5, 6.5):
            px, py = np.array([cx, cy]) + rng.uniform(-1.4, 1.4, 2)
            radius = rng.uniform(2.9, 4.4)
            turn = rng.choice([-1, 1])
            gain = rng.uniform(.88, 1.25)*(1-.35*(max(py, 0)/h)**2)
            angles = np.linspace(-1.7, 3.6, 26)
            r = radius*np.linspace(1, .24, len(angles))
            xx = px + turn*r*np.cos(angles) + (.5-px/w)*r*np.sin(angles)
            yy = py + 1.17*r*np.sin(angles)
            points = list(zip(xx*S, yy*S))
            for start, stop, width, value in [(0,26,3.3,.56),(1,24,2.35,1.23),(6,18,1.15,1.65)]:
                brush.line(points[start:stop], fill=tuple((base*gain*value).astype(int)), width=round(S*width))
    # The shell's upper band carries the two outward-swept moustache lobes.
    dist = abs(x-w/2)
    axis = 5.75 + 1.2*np.sin(dist/13*np.pi)
    band = np.exp(-((y-axis)/2.4)**4)*np.exp(-(dist/16)**8)
    fibres = 1.25 + .40*np.cos((y-axis)*4 + dist*.18) + .14*np.sin(dist*.7)
    return raster(np.asarray(tile)*(1-band[...,None]) + base*(fibres*band)[...,None])


def hand(w, h):
    x, y = grid(w, h)
    light = .68 + .32*np.exp(-((x-8)/7)**2-((y-11)/15)**2)
    for i, cx in enumerate([3.9, 7.1, 10.3, 13.4]):
        center = cx + .1*(20-y)
        light += .055*np.exp(-((x-center)/1.1)**2-((y-16-i*.3)/1.8)**2)
        if i < 3:
            light -= .25*np.exp(-((x-center-1.5)/.55)**2)*np.clip((y-15)/5, 0, 1)
    return raster(np.array(ImageColor.getrgb(SKIN))*light[...,None]**[1,1.24,1.42])


def cloth(name, colour, w, h, seed):
    tile = Image.new('RGB', (w*S,h*S))
    x, y = grid(w, h)
    if name == 'torso':
        cut = w//2+1
        for i, (left, width) in enumerate([(0,cut),(cut,w-cut)]):
            on_canvas(folds,left,0,width,h,colour,tile,big=S,n=6,seed=32+i,strength=1.42,
                      direction=62+55*i,spread=32,round_=.42)
        panel = np.where(x<cut,x/cut,(x-cut)/(w-cut))
        back = x>=cut
        collar = np.where(back,2.1,6.4)*np.exp(-((panel-.5)/.25)**2)
        light = 1-.38*np.exp(-((y-collar)/1.4)**2)
        light -= .12*back*np.exp(-((panel-.5)/.09)**2-((y-25)/23)**2)
        light += .14*(~back)*np.exp(-((panel-.5)/.38)**2-((y-37)/14)**2)
        light *= 1-.24*np.exp(-((y-h+2)/.9)**2)
    elif name == 'foot_L':
        on_canvas(leather,0,0,w,h,colour,tile,big=S,seed=seed)
        light = 1-.5*np.clip((y-h+2.6)/1.1,0,1)
        light += .25*np.exp(-((y-h+2.9)/.55)**2)
        light -= .26*np.exp(-((x-24-y*.35)/.85)**2)
    else:
        sleeve = 'arm' in name
        on_canvas(folds,0,0,w,h,colour,tile,big=S,n=3 if sleeve else 4,
                  seed=seed,direction=63 if sleeve else 72,spread=36,strength=1.45)
        light = np.ones_like(x)
        if name == 'forearm_L':
            light -= .34*np.exp(-((y-h+2.1)/.9)**2)
        if name in ('thigh_L','shin_L'):
            light -= .18*np.exp(-((x-w*.25)/.6)**2)
    return raster(np.asarray(tile)*light[...,None])


def widen_grin(img, anim):
    # Stretch the painter's crescent and all its poses around the same centre.
    tx, ty, w, h = anim['target']
    margin = 3
    for name, (fx, fy, _, _) in anim['frames'].items():
        tile = img.crop((fx, fy, fx+w, fy+h))
        wide = tile.resize((w+2*margin, h), Image.Resampling.BICUBIC)
        img.paste(wide.crop((margin, 0, margin+w, h)), (fx, fy))
        if name == 'closed':
            # Feather the stretched skin back into the cheek beside each corner.
            yy, xx = np.mgrid[:h, :wide.width]
            edge = np.minimum(xx, wide.width-1-xx)
            blend = np.minimum(np.clip(edge/2, 0, 1), np.clip(np.minimum(yy,h-1-yy)/2, 0, 1))
            img.paste(wide, (tx-margin, ty), raster(255*blend))


def laughing_cheeks(img, head):
    hx, hy, w, h = head['rect']
    marks = head['face_marks']
    nx, ny = marks['nose']
    mx, my = marks['mouth']
    y, x = np.mgrid[hy:hy+h, hx:hx+w]
    side = abs(x - mx)
    region = (hx, hy, hx+w, hy+h)
    skin = np.asarray(img.crop(region)).astype(float)

    # Each cheek catches light high on the apple and turns under into the jowl.
    apple = np.exp(-((side-12)/5.2)**2 - ((y-ny+3)/4.4)**2)
    glint = np.exp(-((side-11.5)/3.3)**2 - ((y-ny+4)/2.6)**2)
    skin += apple[..., None]*[27, 4, 5] + glint[..., None]*[11, 10, 7]
    jowl = np.exp(-((side-13)/5.7)**2 - ((y-ny-4+.05*(side-12)**2)/2.8)**2)

    # The nasolabial fold bows out from the nose wing, then curls in at the lip.
    t = np.clip((y-ny+1)/(my-ny+2), 0, 1)
    fold_x = 3.5 + 5.6*t + 2.9*np.sin(np.pi*t)
    envelope = np.sin(np.pi*t)**.7
    across = abs(x-nx) - fold_x
    fold = envelope*np.exp(-(across/1.05)**2)
    ridge = envelope*np.exp(-((across-1.5)/1.2)**2)
    skin += ridge[..., None]*[12, 8, 5]
    shadow = .23*fold + .13*jowl

    for key, direction in [('eye_on_image_left', -1), ('eye_on_image_right', 1)]:
        ex, ey, ew, eh = marks[key]
        outer = ex if direction < 0 else ex+ew-1
        run = direction*(x-outer)
        taper = np.clip(run, 0, 1)*np.exp(-((run-1.5)/3.1)**2)
        for slope in (-.31, .44):
            crease_y = ey+eh*.48 + slope*(run+.05*run**2)
            shadow += .20*taper*np.exp(-((y-crease_y)/.70)**2)

    chin_y = my+10-.014*side**2
    shadow += .21*np.exp(-((y-chin_y)/1.45)**2-(side/16)**4)
    skin *= 1-shadow[..., None]*[.8, 1, 1.12]
    img.paste(raster(np.rint(skin)), region)


def main():
    layout = json.loads((ROOT/'islands.json').read_text())
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    big = base.resize((base.width*S,base.height*S),Image.NEAREST)
    parts = [p for p in layout['islands'] if not p['shares']]
    for seed,p in enumerate(parts, 10):
        name = p['part']
        x,y,w,h = p['rect']
        if name == 'beard':
            tile = beard(w,h)
        elif name == 'hand_L':
            tile = hand(w,h)
        elif name in ('head','mouth','neck','ears','hair'):
            continue
        else:
            tile = cloth(name,p['color'],w,h,seed)
        big.paste(tile,(x*S,y*S))
    img = big.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    # Re-sample the beard in isolation and snap its luminance to a single hue ramp.
    bx,by,bw,bh = next(p['rect'] for p in parts if p['part']=='beard')
    bounds = (bx,by,bx+bw,by+bh)
    curls = big.crop(tuple(v*S for v in bounds)).resize((bw,bh),Image.LANCZOS)
    tint = np.array(ImageColor.getrgb(HAIR))
    ramp = np.round(np.asarray(curls)[:,:,0].astype(float)/2)*2/tint[0]
    img.paste(raster(np.rint(ramp[...,None]*tint)),bounds)
    img = paint_head(ROOT,img,skin=SKIN,hair=HAIR,iris='#59422c',smile=1,
                     grin=.5,eye_open=.55,brow_tilt=-.12,socket_depth=.86,
                     lash=.75,blush=.63,contrast=1,hairline=.18,fringe=7)
    widen_grin(img, layout['mouth_anim'])
    laughing_cheeks(img, next(p for p in parts if p['part']=='head'))
    for p in parts:
        x,y,w,h = p['rect']
        if p['uv']=='tube':
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    # Reserve one texel of identical skin around every animated patch.
    anim = layout['mouth_anim']
    tx,ty,tw,th = anim['target']
    for fx,fy,fw,fh in anim['frames'].values():
        for dx,dy,sw,sh in [(0,0,tw,1),(0,th-1,tw,1),(0,0,1,th),(tw-1,0,1,th)]:
            skin_edge = img.crop((tx+dx,ty+dy,tx+dx+sw,ty+dy+sh))
            img.paste(skin_edge,(fx+dx,fy+dy))
    img = sync_mouth_frames(ROOT,img)
    img.save(ROOT/'texture.png')


if __name__ == '__main__':
    main()



