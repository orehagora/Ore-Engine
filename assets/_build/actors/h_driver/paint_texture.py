"""Paint the current racing driver's packed PS1 atlas at four times native size."""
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
SUIT, PANEL, TRIM = '#c8c4b8', '#305988', '#c35837'
SHELL, VISOR = '#2a5a9a', '#1a1c22'
TAU = 2 * np.pi


def rgb(colour):
    return np.array(ImageColor.getrgb(colour))


def tile(part, w, h, seed, back=False):
    canvas = Image.new('RGB', (S*w, S*h))
    gear = part in ('helmet', 'chinbar', 'visor', 'spoiler')
    hide = part in ('hand_L', 'foot_L')
    if gear:
        on_canvas(metal, 0, 0, w, h, VISOR if part == 'visor' else SHELL,
                  canvas, seed=seed, streak=.33)
    elif hide:
        on_canvas(leather, 0, 0, w, h, '#2a2a2e', canvas, seed=seed, worn=.37)
    else:
        on_canvas(folds, 0, 0, w, h, SUIT, canvas, seed=seed, strength=1.3,
                  direction=15 if part in ('collar', 'hips') else 62,
                  n=5 if part == 'torso' else 3, round_=.32, drop=.2)
    a = np.asarray(canvas).astype(float)
    yy, xx = np.indices(a.shape[:2])
    u, v = (xx+.5)/(S*w), (yy+.5)/(S*h)

    def coat(mask, colour, light=1):
        alpha = np.clip(mask, 0, 1)[..., None]
        a[:] = a*(1-alpha) + rgb(colour)*np.asarray(light)[..., None]*alpha

    def stroke(distance, radius, pixels=w):
        return np.clip(.5 + (radius-abs(distance))*pixels*3, 0, 1)

    if not gear and not hide:
        shadow = np.clip((207-a[..., 0])/100, 0, 1)
        a += shadow[..., None]*np.array([-10, 1, 22])
    lit = np.clip(a.mean(2)/(42 if hide else 181), .50, 1.17)

    def side_stripe(distance):
        coat(stroke(distance, .051), PANEL, lit)
        coat(stroke(distance+.065, .017), TRIM, lit)
        coat(stroke(distance-.044, .008), '#8c9fae', lit)

    def stitching(distance, pixels, amount=1):
        coat(stroke(distance, .43/pixels, pixels)*amount, '#777f84', lit)
        coat(stroke(distance+.85/pixels, .32/pixels, pixels)*amount, '#e1e0d4', lit)

    if part == 'helmet':
        angle = TAU*(u+.05)  # half-segment phase of the ten-sided shell
        radius = np.interp(v, [.03,.13,.36,.60,.83,1], [0,.40,.90,1,.97,.68])
        a[:] = .42*a + .58*rgb(SHELL)*(.98-.48*v+.13*np.cos(angle-np.pi))[..., None]
        arc = .19+.11*(1-np.cos(TAU*(u-.36)))
        glow = np.exp(-((u-.36)/.21)**2)
        coat(glow*np.exp(-((v-arc)/.077)**2)*.82, '#abc5d7')
        coat(glow**2*np.exp(-((v-arc)/.021)**2), '#d4e2e5')
        lateral = abs(radius*np.sin(angle))
        coat(stroke(lateral-.19, .058, 25)*(v<.88), '#e3e1d5', 1.06-.27*v)
        # Opening starts at ring 3; a rubber seal follows the brow and both returns.
        lip = np.maximum(abs(u-.50)-.20, .364-v)
        coat(stroke(lip, .022, h), '#142132')
        coat(stroke(v-.917, .042, h), TRIM, .90+.10*np.cos(angle))
        coat(v>.966, '#1a293b', .84+.12*np.cos(angle))
    elif part == 'chinbar':
        # Rows follow the jaw. Across each row the top is at 1/6, bottom at 4/6.
        height = np.cos(TAU*(u-1/6))
        a[:] = .30*a + .70*rgb(SHELL)*(.88+.38*height-.16*abs(2*v-1))[..., None]
        coat(np.exp(-((u-.21)/.043)**2)*(.7-.5*abs(2*v-1)), '#aec4d3')
        coat(stroke(u-.57, .031), TRIM, 1-.28*abs(2*v-1))
        coat(stroke(u-.602, .010), '#462c30')
        for centre, length in ((.358,.145), (.418,.127), (.478,.105)):
            tip = np.maximum(abs(v-.5)-length, 0)*h/w
            distance = np.hypot(u-centre, tip)
            coat(stroke(np.hypot(u-centre-.014, tip), .016), '#748ea4')
            coat(stroke(distance, .016), '#101924')
    elif part == 'visor':
        a[:] = .49*a + .51*rgb(VISOR)
        diagonal = u-(.52-.32*v)
        coat(np.exp(-(diagonal/.14)**2)*.63, '#526778')
        coat(np.exp(-(diagonal/.034)**2)*np.sin(np.pi*v)**.55, '#d3e8ef')
        for row in (.054,.946):
            coat(stroke(v-row,.035,h), '#becad0', .78+.22*np.sin(np.pi*u))
    elif part == 'spoiler':
        coat(v<.19, '#bccbd2', .84+.16*np.sin(np.pi*u))
    elif part == 'torso':
        half = abs(u-.5)
        if back:
            a *= (1-.17*np.exp(-((u-.5)/.085)**2))[..., None]
        yoke = (.29 if back else .24)-.09*(2*half)**1.5
        coat(v<yoke, PANEL, lit)
        stitching(v-yoke,h)
        for offset in (.13,.285):
            seam = half-offset-.038*np.cos((v-.27)*np.pi*1.5)
            stitching(seam,w,(v>yoke+.025)*.82)
        for row in (.47,.67,.87):
            stitching(v-row+.12*half,h,(half>.14)*.7)
        flank = np.interp(v,[0,.18,.49,.82,1],[.19,.448,.408,.305,.331])
        side_stripe(half-flank)
        if not back:
            coat(stroke(u-.5,.033),'#39434a',lit)
            coat(stroke(u-.489,.011),'#d1d1c7',.84+.15*np.cos(v*h*3))
            pull = (abs(u-.526)<.040)*(v>.14)*(v<.25)
            coat(pull,'#303942')
            coat(pull*(abs(u-.522)<.018)*(v<.215),'#cacfcf')
    elif part == 'hips':
        for flank in (.188,.688):
            side_stripe(u-flank)
        coat(v<.365,PANEL,lit)
        stitching(v-.354,h)
        buckle = (abs(u-.438)<.079)*(v>.065)*(v<.29)
        coat(buckle,'#303942')
        coat(buckle*(abs(u-.438)<.058)*(v<.24),'#c1c8c7',1.1-.67*v)
        coat((abs(u-.438)<.032)*(v>.14)*(v<.21),'#475762')
    elif part == 'collar':
        coat(v<.20,PANEL,lit)
        stitching(v-.72,h)
        coat(stroke(u-.437,.023),'#69737b',lit)
    elif part in ('thigh_L','shin_L','uparm_L','forearm_L'):
        if part == 'uparm_L':
            edge = .24-.055*np.cos(TAU*(u-.66))
            coat(v<edge,PANEL,lit)
            stitching(v-edge,h)
        row = {'thigh_L':.86,'shin_L':.15,'uparm_L':.82,'forearm_L':.16}[part]
        stitching(v-row-.048*np.cos(TAU*(u-.42)),h,.83)
        side_stripe(u-2/3)
        if part == 'forearm_L':
            coat(v>.909,'#454d58',.87+.17*np.cos(TAU*u*16))
    elif part == 'hand_L':
        knuckles = .48+.20*(u-.53)**2
        shield = ((u-.54)/.38)**4+((v-knuckles)/.101)**4
        coat(shield<1.25,'#141b21')
        coat(shield<.90,'#b5b8b1',lit)
        for finger in (.31,.50,.69):
            line = u-finger+.07*(v-.53)
            coat(stroke(line,.023)*(v>.49)*(v<.95),'#12161b')
            coat(stroke(line-.039,.016)*(v>.59)*(v<.87),'#4d5155',lit)
        stitching(v-.23,h,.75)
    elif part == 'foot_L':
        coat(stroke(v-.83,.056,h),'#c3c4b9',lit)
        coat(v>.92,'#1b1e24')
    return Image.fromarray(np.uint8(np.clip(a,0,255)))


def main():
    layout = json.loads((MODEL_DIR/'islands.json').read_text())
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    big = base.resize((base.width*S, base.height*S), Image.Resampling.NEAREST)
    tiles = []
    for seed, island in enumerate(layout['islands'], 11):
        part = island['part']
        if island['shares'] or part in ('head','hair','mouth','neck'):
            continue
        x,y,w,h = island['rect']
        if island['uv'] == 'frontback':
            patch = Image.new('RGB',(w*S,h*S))
            for side in (0,1):
                patch.paste(tile(part,w//2,h,seed+side,back=bool(side)),(side*w*S//2,0))
        else:
            patch = tile(part,w,h,seed)
        big.paste(patch,(x*S,y*S))
        tiles.append((island,patch))
    reduced = big.resize(base.size,Image.Resampling.LANCZOS)
    atlas = base.copy()
    for island,patch in tiles:
        x,y,w,h = island['rect']
        small = patch.resize((w,h),Image.Resampling.LANCZOS)
        # Use the full-sheet reduction in the interior and the isolated filter
        # footprint within three texels of neighbouring materials.
        if min(w,h) > 6:
            small.paste(reduced.crop((x+3,y+3,x+w-3,y+h-3)),(3,3))
        if island['uv'] == 'tube':
            seam = Image.blend(small.crop((0,0,1,h)),small.crop((w-1,0,w,h)),.5)
            small.paste(seam,(0,0))
            small.paste(seam,(w-1,0))
        atlas.paste(small,(x,y))
    atlas = atlas.quantize(colors=256,dither=Image.Dither.NONE).convert('RGB')
    atlas = paint_head(MODEL_DIR,atlas,skin='#d7a07c',iris='#3a4a5a',hair='#6a4a2a',
                       brow_tilt=.2,smile=.3,contrast=1.1,lash=.8)
    atlas.save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()
