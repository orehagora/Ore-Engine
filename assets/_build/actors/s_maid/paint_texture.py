"""Repaint the maid from her UV layout and the shared PS1 material painters."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head, strands

MODEL_DIR = Path(__file__).resolve().parent
S = 4
NAVY, WHITE, SKIN, CHESTNUT = '#2a2a3a', '#d8d4cc', '#d7a07c', '#5a2e1e'


def bitmap(a):
    return Image.fromarray(np.clip(a, 0, 255).astype('uint8'))


def coords(w, h):
    return np.meshgrid(np.arange(w*S)/S, np.arange(h*S)/S)


def cloth(w, h, color, seed, **kwargs):
    return folds(w, h, color, seed=seed, **kwargs).resize((w*S, h*S), Image.BICUBIC)


def linen(w, h, seed, color=WHITE, **kwargs):
    light = np.asarray(cloth(w,h,color,seed,**kwargs))[:,:,0:1] / ImageColor.getrgb(color)[0]
    # Cool reflected light in the recesses of the off-white cotton.
    shadow = np.array([72, 88, 112])
    top = np.array(ImageColor.getrgb(color))
    return bitmap(shadow + (top-shadow)*np.clip((light-.37)/.68,0,1.08))


def overlay(im, layer, mask):
    im.paste(layer, (0,0), bitmap(255*mask))


def shape(im, points, color):
    ImageDraw.Draw(im).polygon([(round(x*S),round(y*S)) for x,y in points], fill=color)


def bow(im, cx, cy, width, height, white=False):
    dark, mid, lit, knot = (('#697486','#a6a9ad','#d4d1c9','#bfc1c0') if white
                            else ('#441e2b','#82384a','#b56568','#a85157'))
    for sign in [-1,1]:
        def piece(points, color):
            shape(im, [(cx+sign*u*width, cy+v*height) for u,v in points],color)
        piece([(0,0),(.19,.1),(.36,1.6),(.21,1.43),(.15,1.68)],mid)
        piece([(0,0),(.43,-.61),(.52,-.35),(.5,.48),(.34,.59),(0,.21)],dark)
        piece([(.04,.02),(.42,-.50),(.49,-.31),(.41,.37)],mid)
        piece([(.11,-.02),(.39,-.43),(.45,-.34),(.33,-.22)],lit)
    shape(im,[(cx-width*.07,cy-height*.22),(cx+width*.08,cy-height*.17),
              (cx+width*.06,cy+height*.32),(cx-width*.07,cy+height*.32)],knot)


def bodice(w,h):
    im = Image.new('RGB',(w*S,h*S))
    for half in range(2):
        panel = cloth(w//2,h,NAVY,21+half,n=5,strength=1.5,direction=70)
        x,y = coords(w//2,h)
        if half:
            panel = bitmap(np.asarray(panel)*(1-.26*np.exp(-((x-15)/2.3)**2))[:,:,None])
        im.paste(panel,(half*w*S//2,0))
    x,y = coords(w,h)
    fabric = linen(w,h,17,n=6,strength=1.65,round_=.14)
    # Shoulder straps meet the bib's upper corners and cross at the spine.
    front = abs(abs(x-15)-(6.7+.13*y))<1.65
    back = abs(abs(x-45)-abs(7-.36*y))<1.6
    overlay(im,fabric,((x<30)&front&(y<15))|((x>=30)&back&(y<51)))
    radius = np.interp(y,[12,21,32,45,54],[9.6,10,8.5,5.9,7])
    dist = abs(x-15)-radius
    top = 12.5+2.2*np.maximum(0,1-((x-15)/10)**2)
    scallop = .85+.70*np.cos(y*1.82)
    overlay(im,'#57586b',(dist<scallop+1)&(y>top-1))
    overlay(im,'#bbbcc0',(dist<scallop)&(y>top-.65))
    overlay(im,fabric,(dist<0)&(y>top+.55))
    overlay(im,fabric,y>47)
    bow(im,15,14,10,4.5)
    return im


def skirt(w,h):
    x,y = coords(w,h)
    im = cloth(w,h,NAVY,12,n=6,spread=13,strength=1.75,drop=.32)
    apron = linen(w,h,51,n=5,strength=1.4,spread=14,round_=.42,drop=.34)
    panel_w = 59
    apron.paste(linen(panel_w,h,19,n=6,strength=1.36,spread=8,round_=.32,drop=.32),
                ((w-panel_w)*S//2,0))
    u = abs((x-w/2)/(w*.245))
    skirt_edge = 60.6+.57*np.cos(x*2*np.pi*38/w)
    overlay(im,'#717783',y>skirt_edge-.7)
    overlay(im,apron,y>skirt_edge)
    bottom = 54.7-9*u**4
    side = u < 1-.07*(y/h)
    frill = np.cos(x*2*np.pi/3.9)*.8
    overlay(im,'#171720',side&(y<bottom+frill+2.8))
    overlay(im,'#aeb0b2',side&(y<bottom+frill+1.4))
    overlay(im,apron,side&(y<bottom-.8))
    overlay(im,'#959aa4',side&(abs(y-(bottom-2.1))<.44))
    overlay(im,apron,y<3.2)
    for cx in (0,w):
        bow(im,cx,4.1,21,6.1,True)
    return im


def bare(w,h):
    x,y = coords(w,h)
    z = y/h
    light = .73+.27*np.cos((x/(w-.25)-.5)*np.pi)**2-.095*z
    return bitmap(np.array(ImageColor.getrgb(SKIN))*light[:,:,None]**[1,1.28,1.48])


def paint_part(name,w,h):
    x,y = coords(w,h)
    if name=='torso':
        return bodice(w,h)
    if name=='skirt':
        return skirt(w,h)
    if name=='hips':
        return cloth(w,h,NAVY,3,n=2,drop=.32)
    if name=='collar':
        im = linen(w,h,11,n=3,strength=1.8)
        overlay(im,'#9ba2af',abs(y-3-np.cos(2*np.pi*x*6/w)*1.8)<.75)
        return im
    if name=='tail_L':
        im = strands(w,h,CHESTNUT,seed=7).resize((w*S,h*S),Image.BICUBIC)
        shade = .78+.23*np.sin(np.pi*x/w)**2-.10*(y/h)**2
        # Long curved highlights split the locks beneath each ribbon.
        course = x/w + .036*np.sin(4*y/h)
        for center, width, gain in ((.19,.044,.32),(.34,.026,.25),(.59,.059,.47),(.77,.028,.32)):
            shade += gain*np.exp(-((course-center)/width)**2)*np.exp(-((y/h-.39)/.38)**2)
        im = bitmap(np.asarray(im)*shade[:,:,None])
        ribbon = cloth(w,h,'#813647',32,n=2,round_=.4)
        overlay(im,ribbon,y<2.6)
        return im
    if name in ('thigh_L','shin_L'):
        shin = name=='shin_L'
        im = linen(w,h,36 if shin else 33,color='#d0ccc4',n=2,
                   strength=.36,round_=.44,drop=.17)
        under = (.19*np.exp(-((y/h-.44)/.27)**2)*(1-np.sin(np.pi*x/w)**2)
                 if shin else .28*np.exp(-((y/h-.45)/.37)**2))
        pixels = np.asarray(im)*(1-under[:,:,None]*np.array([1,.84,.62]))
        # Both rings sample the same knee tone, with a gradual transition on either side.
        knee = np.array([139,149,162]) + np.sin(np.pi*x/w)[:,:,None]**2 * [49,38,23]
        blend = np.exp(-((y/h if shin else 1-y/h)/.19)**2)[:,:,None]
        return bitmap(pixels*(1-blend)+knee*blend)
    if name in ('forearm_L','uparm_L','hand_L'):
        im = bare(w,h)
        if name=='uparm_L':
            overlay(im,cloth(w,h,NAVY,9,n=3,direction=62,strength=1.55),y<14.9)
            overlay(im,linen(w,h,13,n=2), (y>=11.3)&(y<13.65))
        elif name=='forearm_L':
            overlay(im,linen(w,h,14,n=2),y>=24.4)
        else:
            knuckle = np.exp(-((y-11.7-.6*np.cos(x*1.9))/1.1)**2)
            im = bitmap(np.asarray(im)*(1-.13*knuckle[:,:,None]))
            for i in (3.6,6.3,8.9):
                shape(im,[(i,12.5),(i+.55,14),(i+.43,21),(i-.38,21)],'#805644')
        return im
    if name=='foot_L':
        im = leather(w,h,'#292630',seed=26).resize((w*S,h*S),Image.BICUBIC)
        opening = y<4.6-((x-17)/6)**2
        stocking = linen(w,h,75,color='#d0ccc4',n=2)
        overlay(im,stocking,opening)
        strap = abs(x-(16.6+.48*y))
        overlay(im,'#2c2731',opening&(strap<1.6))
        overlay(im,'#5b5158',opening&(strap<.43))
        overlay(im,'#504b52',abs(y-6.9)<.38)
        overlay(im,'#17171d',y>7.4)
        return im


def main():
    data = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    tubes = []
    for part in data['islands']:
        if part['shares']:
            continue
        x,y,w,h = part['rect']
        island = paint_part(part['part'],w,h)
        if island is not None:
            canvas.paste(island,(x*S,y*S))
            if part['uv']=='tube':
                tubes.append((x,y,w,h))
    img = canvas.resize(base.size,Image.LANCZOS).quantize(colors=256,dither=Image.NONE).convert('RGB')
    for x,y,w,h in tubes:
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img = paint_head(MODEL_DIR,img,skin=SKIN,iris='#5a3a2a',hair=CHESTNUT,
                     contrast=1.0,brow_weight=1.6,brow_tilt=-.2,smile=1,grin=.3,
                     lash=1.3,hairline=.35,fringe=0)
    img.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()
