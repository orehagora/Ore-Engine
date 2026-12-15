"""Paint the driver's 256 x 128 atlas from its UV islands."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

MODEL_DIR = Path(__file__).resolve().parent
sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas
from ps1face import paint_head

S = 4
SUIT = '#c8c4b8'
BLUE = '#305988'
RED = '#c35837'
WHITE = '#e3e1d5'


def rgb(color):
    return np.array(ImageColor.getrgb(color), float)


def paint(name, w, h, seed, back=False):
    gear = name in ('helmet', 'visor', 'spoiler')
    hide = name in ('hand_L', 'foot_L')
    canvas = Image.new('RGB', (S*w, S*h))
    if gear:
        color = '#1a1c22' if name == 'visor' else '#2a5a9a'
        on_canvas(metal, 0, 0, w, h, color, canvas, seed=seed, streak=.39)
    elif hide:
        on_canvas(leather, 0, 0, w, h, '#2a2a2e', canvas, seed=seed, worn=.4)
    else:
        on_canvas(folds, 0, 0, w, h, SUIT, canvas, seed=seed, strength=1.3,
                  direction=65 if name in ('torso','thigh_L','shin_L') else 23,
                  n=5 if name=='torso' else 3, round_=.33, drop=.17)
    a = np.asarray(canvas).astype(float)
    yy, xx = np.indices(a.shape[:2])
    u, v = (xx+.5)/(S*w), (yy+.5)/(S*h)
    # Shift pale cloth shadows toward slate blue, retaining the kit's fold ridges.
    if not (gear or hide):
        shadow = np.clip((202-a[:,:,0])/105, 0, 1)
        a += shadow[:,:,None]*np.array([-7, 2, 20])
    light = np.clip(a.mean(2)/(44 if hide else 180), .51, 1.13)

    def shade(mask, color, value=1):
        alpha = np.clip(mask, 0, 1)[...,None]
        a[:] = a*(1-alpha) + rgb(color)*np.asarray(value)[...,None]*alpha

    def band(distance, halfwidth, axis=w):
        return np.clip((halfwidth-np.abs(distance))*axis*2+.5, 0, 1)

    def piping(distance, scale=1):
        shade(band(distance,.055*scale), BLUE, light)
        shade(band(distance+.066*scale,.017*scale), RED, light)
        shade(band(distance-.046*scale,.009*scale), '#8295a8', light)

    def pad(edge, mask=1):
        shade(band(v-edge,.022,h)*mask, '#767e83',light)
        shade(band(v-edge+.029,.014,h)*mask, '#dfdfd3',light)

    if name=='torso':
        signed = u-.5
        flank = np.interp(v,[0,.19,.49,.82,1],[.19,.45,.40,.31,.33])
        if back:
            a *= (1-.15*np.exp(-(signed/.09)**2))[:,:,None]
        yoke = (.28 if back else .25) - .10*(abs(signed)*2)**1.6
        shade(v<yoke, BLUE, light*1.12)
        pad(yoke)
        # Paired shaped quilting channels bend from the ribs toward the waist.
        for offset in (.16,.29):
            path = offset + .06*np.cos((v-.32)*np.pi*1.5)
            seam = abs(signed)-path
            keep = (v>yoke+.04)*(v<.93)
            shade(band(seam,.012)*keep, '#8b9090',light)
            shade(band(seam+.018,.008)*keep, '#e4e1d3',light)
        for row in (.48,.70,.91):
            pad(row-.065*abs(signed)*2, (abs(signed)>.16)*.63)
        piping(abs(signed)-flank,.86)
        if not back:
            shade(band(signed,.023), '#414b52', light)
            shade(band(signed+.012,.008), '#ced0c4', .84+.15*np.cos(v*h*3))
            pull = (abs(signed-.026)<.035)*(v>.155)*(v<.28)
            shade(pull,'#333e49')
            shade(pull*(abs(signed-.022)<.016)*(v<.245),'#c4c9ca')
    elif name=='hips':
        for flank in (.15,.66):
            piping(u-flank,.83)
        shade(v<.40, BLUE, light)
        for row in (.06,.36):
            shade(band(v-row,.018,h),'#8398ae',light)
        buckle = (abs(u-.398)<.084)*(v>.09)*(v<.32)
        shade(buckle,'#303942')
        shade(buckle*(abs(u-.398)<.062)*(v<.27),'#bbc4c4',1.1-.65*v)
        shade((abs(u-.40)<.036)*(v>.16)*(v<.24),'#455665')
    elif name in ('thigh_L','shin_L','uparm_L','forearm_L'):
        if name=='uparm_L':
            yoke=.22-.065*np.cos(2*np.pi*(u-.68))
            shade(v<yoke, BLUE,light)
            pad(yoke)
        if name in ('thigh_L','shin_L'):
            row = .88 if name=='thigh_L' else .15
            pad(row+.045*np.cos(2*np.pi*(u-.48)))
        else:
            # Rear elbow reinforcement wraps across the UV seam.
            reach=np.minimum(u,1-u)
            edge=(.70 if name=='uparm_L' else .20)
            pad(edge + (1 if name=='uparm_L' else -1)*.15*(reach/.32)**2,reach<.32)
        piping(u-.677,.81)
        if name=='forearm_L':
            shade(v>25/26,'#434856',.86+.10*np.cos(u*85))
    elif name=='collar':
        pad(.69+.035*np.cos(2*np.pi*u))
        shade(v<.22,BLUE,light)
        shade(band(u-.49,.022),'#717b80',light)
    elif name=='helmet':
        radius=np.interp(v,[0,.106,.19,.41,.63,.85,1],[0,0,.55,1,1.08,1,.72])
        lateral=abs(np.sin(2*np.pi*u))*radius
        dome=.87+.32*np.cos(2*np.pi*(u-.43))*(1-v)-.25*v
        a[:]=.55*a+.45*rgb('#2a5a9a')*dome[:,:,None]
        arc=.20+.12*(1-np.cos(2*np.pi*(u-.40)))
        glow=np.exp(-((v-arc)/.078)**2)*np.exp(-((u-.37)/.19)**2)
        shade(glow*.85,'#a6c3d8')
        shade(np.exp(-((v-arc)/.021)**2)*np.exp(-((u-.37)/.105)**2),'#d4e2e5')
        shade(band(lateral-.16,.040,62)*(v<.78),WHITE,.98-.25*v)
        rim=.912+.012*np.cos(2*np.pi*u)
        shade(v>rim-.033,'#182a40',dome)
        shade(band(v-rim,.034,h),RED,.98-.15*np.cos(2*np.pi*u))
        vent=abs(u-.5)
        for row,length in ((.755,.078),(.818,.057)):
            shade(band(v-row-.017,.019,h)*(vent<length),'#66809a')
            shade(band(v-row,.022,h)*(vent<length),'#121d2b')
    elif name=='visor':
        arc=.25+.95*(u-.43)**2
        shade(np.exp(-((v-arc)/.22)**2)*.72,'#566779')
        shade(np.exp(-((v-arc)/.089)**2)*np.exp(-((u-.32)/.23)**4),'#c9e2ec')
        shade(v>.83,'#13191f')
    elif name=='spoiler':
        shade(v<.23,'#c2ced4',1-.17*u)
    elif name=='hand_L':
        knuckle=.47+.12*(u-.48)**2*4
        shield=(abs(u-.50)<.40)*(v>knuckle-.11)*(v<knuckle+.09)
        shade(shield,'#b6b8af',light)
        for finger in (.28,.48,.69):
            shade(band(u-finger-.09*(v-.55),.027)*(v>.51)*(v<.95),'#13151a')
        shade(band(v-.23,.028,h),'#788189',light)
    elif name=='foot_L':
        shade(band(v-.82-.035*np.cos(2*np.pi*u),.063,h),'#c3c4b9',light)
        shade(v>.92,'#1b1e24')
    return Image.fromarray(np.uint8(np.clip(a,0,255)))


def main():
    layout=json.loads((MODEL_DIR/'islands.json').read_text())
    base=Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    big=base.resize((base.width*S,base.height*S),Image.Resampling.NEAREST)
    tiles=[]
    for seed,e in enumerate(layout['islands'],11):
        name=e['part']
        if e['shares'] or name in ('head','hair','mouth','neck'):
            continue
        x,y,w,h=e['rect']
        if name=='torso':
            tile=Image.new('RGB',(w*S,h*S))
            for side in range(2):
                tile.paste(paint(name,w//2,h,seed+side,bool(side)),(side*w*S//2,0))
        else:
            tile=paint(name,w,h,seed)
        big.paste(tile,(x*S,y*S))
        tiles.append((e,tile))
    atlas=big.resize(base.size,Image.Resampling.LANCZOS)
    # Isolate filter footprints at packed borders and close cylindrical seams.
    for e,tile in tiles:
        x,y,w,h=e['rect']
        small=tile.resize((w,h),Image.Resampling.LANCZOS)
        if e['uv']=='tube':
            seam=Image.blend(small.crop((0,0,1,h)),small.crop((w-1,0,w,h)),.5)
            small.paste(seam,(0,0))
            small.paste(seam,(w-1,0))
        atlas.paste(small,(x,y))
    atlas=atlas.quantize(colors=256,dither=Image.Dither.NONE).convert('RGB')
    atlas=paint_head(MODEL_DIR,atlas,skin='#d7a07c',iris='#3a4a5a',hair='#6a4a2a',
                     brow_tilt=.2,smile=.3,contrast=1.1,lash=.8,hairline=.15,fringe=5)
    atlas.save(MODEL_DIR/'texture.png')


if __name__=='__main__':
    main()
