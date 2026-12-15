"""Paint Granny's atlas from the build's UV layout, in texture-pixel coordinates."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

MODEL_DIR = Path(__file__).resolve().parent
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p['shares']}
S = 4
SKIN, PLUM, HAIR = '#c9946e', '#7a3a4a', '#a8a49c'
CREAM, SKIRT = '#d5cbb7', '#4a4a5a'


def raster(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def field(w, h):
    y, x = np.mgrid[:h*S, :w*S]
    return x / (w*S-1), y / (h*S-1)


def material(fn, w, h, colour, **kwargs):
    tile = Image.new('RGB', (w*S, h*S))
    return on_canvas(fn, 0, 0, w, h, colour, tile, big=S, **kwargs)


def line(im, pts, colour, width=1):
    scaled = [(round(x*S), round(y*S)) for x, y in pts]
    ImageDraw.Draw(im).line(scaled, fill=colour, width=max(1, round(width*S)), joint='curve')


def knit(w, h, seed, sleeve=False):
    wool = material(weave, w, h, PLUM, cell=3, seed=seed, round_=0)
    drape = material(folds, w, h, PLUM, seed=seed, n=3 if sleeve else 5,
                     strength=1.45, direction=58 if sleeve else 77, spread=23, drop=.28)
    u, v = field(w, h)
    # Paired twisted stitches flank the opening and run down each sleeve.
    stitch = np.zeros_like(u)
    for centre in (.25, .75):
        for sign in (-1, 1):
            dist = (u-centre)*w + sign*.7*np.sin(v*h*.72)
            stitch += .065*np.exp(-(dist/.55)**2) - .045*np.exp(-((dist-.8)/.65)**2)
    grain = np.asarray(wool)[:,:,0]/122
    return raster(np.asarray(drape)*(.32 + .76*grain + 1.5*stitch)[:,:,None])


def cardigan(w, h, hem=False):
    half = w//2
    tile = Image.new('RGB', (w*S, h*S))
    for i, width in enumerate((half, w-half)):
        panel = knit(width, h, 7+i+11*hem)
        u, v = field(width, h)
        if hem:
            # Continue the torso lighting over the overlapping hip ring.
            body = knit(34+i,50,7+i)
            edge = body.crop((0,42*S,body.width,43*S)).resize(panel.size, Image.BICUBIC)
            weight = (.88*np.exp(-(v/.28)**2))[:,:,None]
            panel = raster(np.asarray(panel)*(1-weight)+np.asarray(edge)*weight)
        if i:
            panel = raster(np.asarray(panel)*(1-.16*np.exp(-((u-.5)/.13)**2)*np.sin(v*2.8))[:,:,None])
        tile.paste(panel, (i*half*S, 0))
    mid = half/2
    start = 0 if hem else 18
    line(tile, [(mid+1,start),(mid+1,h)], '#442633', 2)
    line(tile, [(mid-1,start),(mid-1,h)], '#99586a', .8)
    if not hem:
        mask = Image.new('L', tile.size)
        vshape = [(mid-10,0),(mid,18),(mid+10,0)]
        ImageDraw.Draw(mask).polygon([(x*S,y*S) for x,y in vshape], fill=255)
        blouse = material(folds, half,h,CREAM, seed=14, strength=1.7, n=4)
        u,v = field(half,h)
        chin = np.exp(-((u-.5)/.22)**2-(v/.13)**2)
        blouse = raster(np.asarray(blouse)*(1-.39*chin[:,:,None]*[1.05,.97,.77]))
        for sign in (-1,1):
            petal = [(mid+sign*x,y) for x,y in ((1,0),(1,3),(2,5),(4,5.8),(6,4.5),(8,1))]
            line(blouse,petal,'#847d77',1.4)
            line(blouse,[(x,y-.65) for x,y in petal],'#e6dac4',.95)
        tile.paste(blouse,(0,0),mask.crop((0,0,*blouse.size)))
        line(tile,vshape,'#4e2937',2.3)
        line(tile,[(mid-10.8,0),(mid,19),(mid+10.8,0)],'#a26070',.85)
    # The pocket mouths sit on the body, their pouches continue onto the hip piece.
    for x in (mid-10,mid+10):
        top, bottom = (0,11) if hem else (40,51)
        line(tile, [(x-4,top),(x-3.6,bottom-2),(x-2,bottom),(x+3,bottom),(x+4,bottom-2),(x+4,top)], '#56303f',1.2)
        if not hem:
            line(tile, [(x-4,top),(x+4,top-.7)], '#a56a77',1.8)
    if hem:
        u,v = field(w,h)
        rib = .78+.13*np.cos(u*w*np.pi)
        tile = raster(np.asarray(tile)*np.where(v>.78,rib,1)[:,:,None])
    return tile


def skirt(w,h):
    base = material(folds,w,h,SKIRT,direction=90,spread=5,n=6,seed=19,strength=1.6,drop=.32)
    # Repeat a narrow section of vertically folded fabric for the pressed pleats.
    strip = folds(24,38,SKIRT,direction=90,spread=2,n=5,seed=2,round_=0,drop=.12)
    strip = strip.crop((5,17,18,22)).resize((11*S,h*S),Image.BICUBIC)
    u,v = field(w,h)
    repeated = np.asarray(strip)[:,(u[0]*10*11*S).astype(int) % (11*S),0]/74
    hem = np.where(v>.95,.67,np.where(v>.935,1.07,1))
    return raster((.64*np.asarray(base)+.36*np.array(ImageColor.getrgb(SKIRT)))*(np.clip(1+1.45*(repeated-.90),.48,1.4)*hem)[:,:,None])


def small_material(name,w,h):
    u,v = field(w,h)
    if name == 'bun':
        phase = 2*np.pi*(u*7+v*1.8+.19*np.sin(u*2*np.pi))
        light = .69+.27*np.sin(np.pi*v)+.13*np.cos(2*np.pi*(u-.38))
        light += .115*np.sin(phase)+.055*np.sin(phase*2.95+.4)
        tile = raster(light[:,:,None]*np.array(ImageColor.getrgb(HAIR)))
        line(tile,[(7,5),(10,4),(18,8)],'#4a3936',1.7)
        line(tile,[(7,4.8),(10,3.8),(16,6.9)],'#c3ac80',.75)
    elif name.startswith(('uparm','forearm')):
        tile = knit(w,h,23 if name.startswith('uparm') else 25,True)
        ribs = .70+.14*np.cos(u*w*np.pi)
        tile = raster(np.asarray(tile)*np.where(v>1-1/h,ribs,1)[:,:,None])
    elif name.startswith(('shin','thigh')):
        tile = material(folds,w,h,'#8a7a6a',seed=13 if name.startswith('shin') else 14,n=2,strength=.43)
        if name.startswith('shin'):
            calf = 1-.22*np.exp(-((v-.63)/.21)**2)*(1-np.sin(np.pi*u)**4)
            tile = raster(np.asarray(tile)*calf[:,:,None])
    elif name.startswith('hand'):
        light = (.73+.27*np.sin(np.pi*u))*(1-.22*v-.23*np.exp(-(v/.13)**2))
        for x in (3.8,6.1,8.3,10.3):
            light += .10*np.exp(-((u*w-x)/1.05)**2-((v-.53)/.1)**2)
        tile = raster(np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.25,1.45])
        for x in (4.8,7.2,9.4):
            line(tile,[(x,12),(x-.15,16),(x-.55,21)],'#946449',.7)
            line(tile,[(x-.6,17.8),(x-.9,19.5)],'#ce9c80',.65)
        line(tile,[(7.4,14),(9.1,14.3)],'#6e5133',1.65)
        line(tile,[(7.4,13.7),(9.1,14)],'#d7b777',.9)
    elif name.startswith('foot'):
        tile = material(leather,w,h,'#50382c',seed=18)
        line(tile,[(0,8),(10,8.7),(20,8.5),(30,8)],'#241d1c',2.5)
        line(tile,[(0,7.4),(12,8),(21,7.6),(31,7.3)],'#86644e',.7)
        line(tile,[(22,8.8),(31,8.7)],'#322622',2.5)
        line(tile,[(6,5),(9,6),(14,6.7)],'#73503c',.8)
        for x in (11,14,17):
            y = 3.6-(x-11)*.19
            line(tile,[(x,y-.8),(x+2,y+1.6)],'#261f1c',1.8)
            line(tile,[(x,y-.8),(x+2,y+1.3)],'#b09273',.85)
    elif name=='collar':
        tile = material(folds,w,h,CREAM,n=3,seed=10,strength=1.75,drop=.36)
        line(tile,[(x,9+.8*np.cos(2*np.pi*x/3)) for x in np.arange(0,w,.25)],'#e2d5bf',1.05)
    else:
        tile = material(folds,w,h,SKIRT,seed=9)
    return tile


def aged_face(img):
    marks = parts['head']['face_marks']
    nx,ny = marks['nose']
    mx,my = marks['mouth']
    mask = Image.new('L',img.size)
    pen = ImageDraw.Draw(mask)
    for y,span in ((17,7),(21,10),(24,7)):
        pen.line([(nx-span,y),(nx-3,y+1),(nx+3,y+1),(nx+span,y-1)],fill=45,width=1)
    for s in (-1,1):
        for dy in (-2,1):
            pen.line([(nx+s*15,34),(nx+s*19,34+dy)],fill=49)
        pen.line([(nx+s*3,ny+1),(nx+s*6,ny+4),(mx+s*8,my+1)],fill=49)
        pen.line([(nx+s*13,54),(nx+s*9,60),(nx+s*3,63)],fill=50,width=2)
    tone = 1-np.asarray(mask.filter(ImageFilter.GaussianBlur(.55)))/255
    img = raster(np.asarray(img)*tone[:,:,None])
    pen = ImageDraw.Draw(img)
    gold,shade = '#c2a06c','#806040'
    for key,s in (('eye_on_image_left',-1),('eye_on_image_right',1)):
        x,y,w,h = marks[key]
        centre = x+w//2
        top = y+h+1
        pen.line([(centre+s*6,top),(centre+s*10,top-2)],fill=shade)
        pen.arc((centre-6,top-4,centre+6,top+4),0,180,fill=gold)
        pen.line([(centre-6,top),(centre+6,top)],fill=shade)
        pen.point((centre-4,top+2),fill='#eee2be')
    pen.line([(nx-3,37),(nx-1,36),(nx+1,36),(nx+3,37)],fill=gold)
    return img


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for name,p in parts.items():
        if name in ('head','hair','neck','ears','mouth'):
            continue
        x,y,w,h = p['rect']
        if name in ('torso','cardi_hem'):
            tile = cardigan(w,h,name=='cardi_hem')
        elif name=='skirt':
            tile = skirt(w,h)
        else:
            tile = small_material(name,w,h)
        canvas.paste(tile,(x*S,y*S))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for p in parts.values():
        if p['uv']=='tube':
            x,y,w,h=p['rect']
            img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    pen = ImageDraw.Draw(img)
    for name,rows in [('torso',(22,30,38,46)),('cardi_hem',(4,12))]:
        x,y,w,h=parts[name]['rect']
        cx=x+w//4
        for row in rows:
            cy=y+row
            pen.ellipse((cx-1,cy-1,cx+1,cy+1),fill='#a69a89',outline='#614c4a')
            pen.point((cx,cy-1),fill='#e7dfcb')
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#5a6a7a',hair=HAIR,brow='#9a968e',
                     contrast=1.45,brow_tilt=-.3,smile=.8,grin=.2,blush=.4,lash=.8,
                     lips='#b17b72',hairline=.1,fringe=0)
    img = aged_face(img)
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()
