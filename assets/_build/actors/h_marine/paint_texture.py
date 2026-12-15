"""Paint the marine's packed UV atlas. All construction coordinates are local texels."""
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
S = 4
layout = json.loads((MODEL_DIR / 'islands.json').read_text())
parts = {p['part']: p for p in layout['islands'] if not p.get('shares')}


def rgb(colour):
    return np.array(ImageColor.getrgb(colour), dtype=float)


class Surface:
    def __init__(self, name, seed):
        data = parts[name]
        _, _, self.w, self.h = data['rect']
        self.size = self.w*S, self.h*S
        tile = Image.new('RGB', self.size)
        suit = name in ('hips', 'uparm_L')
        colour = data['color']
        options = dict(n=3, direction=18, spread=24) if suit else {}
        on_canvas(folds if suit else metal, 0, 0, self.w, self.h, colour, tile,
                  big=S, seed=seed, **options)
        self.y, self.x = (np.indices((self.h*S, self.w*S)) + .5) / S
        self.u, self.v = self.x/self.w, self.y/self.h
        self.light = (.63 + .44*np.sin(np.pi*self.u)**2 - .23*self.v
                      + .30*self.spot(self.w*.38, self.h*.18, self.w*.27, self.h*.35))
        self.pixels = np.array(tile, dtype=float)
        if not suit:
            self.pixels = (.48*self.pixels + .52*rgb(colour))*self.light[..., None]

    def spot(self, x, y, rx, ry):
        return np.exp(-((self.x-x)/rx)**2 - ((self.y-y)/ry)**2)

    def glaze(self, mask, colour, lighting=1):
        target = rgb(colour)*np.asarray(lighting)[..., None]
        self.pixels += np.clip(mask, 0, 1)[..., None]*(target-self.pixels)

    def relief(self, mask, depth):
        self.pixels += mask[..., None]*depth

    def shape(self, points, colour=None, gain=0, bevel=True):
        stamp = Image.new('L', self.size)
        ImageDraw.Draw(stamp).polygon([(round(x*S), round(y*S)) for x,y in points], fill=255)
        mask = np.asarray(stamp.filter(ImageFilter.GaussianBlur(.22*S)))/255.
        if colour:
            self.glaze(mask, colour, self.light)
        self.relief(mask, gain)
        if bevel:
            # Cast shadow below the lip, broad bevel facing the overhead light.
            padded = np.pad(mask, ((S, 2*S), (0, 0)), mode='edge')
            self.relief(np.maximum(0, padded[:-3*S]-mask), -32)
            self.relief(np.maximum(0, mask-padded[:-3*S]), 33)
            self.relief(np.maximum(0, mask-padded[2*S:-S]), -21)

    def cut(self, points, width=1):
        stamp = Image.new('L', self.size)
        ImageDraw.Draw(stamp).line([(round(x*S), round(y*S)) for x,y in points],
                                   fill=255, width=max(1, round(width*S)), joint='curve')
        mask = np.asarray(stamp.filter(ImageFilter.GaussianBlur(.23*S)))/255.
        self.relief(np.pad(mask, ((S,0),(0,0)), mode='edge')[:-S], 23)
        self.glaze(mask*.84, '#1a232c')

    def bolt(self, x, y):
        self.glaze(self.spot(x,y,1.55,1.55)*1.65, '#212932')
        self.glaze(self.spot(x-.3,y-.45,.86,.75)*1.5, '#b3b7b4')


def paint(name, seed):
    s = Surface(name, seed)
    x, y, u, v = s.x, s.y, s.u, s.v
    w, h = s.w, s.h
    if name == 'torso':
        # The two views have independent lighting and different plate profiles.
        for cx in (15,34):
            s.relief(s.spot(cx,11,10,7), 49)
            s.relief(s.spot(cx,25,10,3), -23)
        chest = [(0,6),(13,2),(24,5),(34,2),(47,6),(46,19),(37,24),
                 (28,26),(24,24),(19,26),(10,24),(3,20)]
        s.shape(chest, gain=9)
        s.cut([(3,9),(10,11),(15,7),(20,8)], .8)
        s.cut([(29,8),(34,7),(39,11),(46,9)], .8)
        s.glaze((abs(x-(37.7-.065*y))<1.55)*(y<23), '#c06a2a', s.light+.10)
        for row in (32,40):
            s.shape([(3,row-6),(14,row-3),(35,row-3),(46,row-6),
                     (43,row),(33,row+2),(15,row+2),(6,row)],gain=8)
        for bx in (7,42):
            s.bolt(bx,16)
        s.relief(s.spot(75,22,18,16),-23)
        s.shape([(64,6),(84,6),(90,12),(87,34),(81,39),(66,39),(60,31),(58,13)],'#343e49')
        for offset in (0,7):
            s.cut([(50,21+offset),(60,25+offset),(66,29+offset),(82,29+offset),
                   (88,25+offset),(97,21+offset)])
        for bx in (58,89):
            s.bolt(bx,12)
    elif name == 'helmet':
        s.relief(46*s.spot(28,7,23,6)+18*np.exp(-((y-6)/6)**2)-17*v,1)
        # Crown fan has separate UV apexes. Flare stripes near its pole.
        distance = np.minimum(abs(x-36), np.minimum(x,w-x))
        # At the apex the triangles sample eight different texels for one point.
        # Interpolate the lateral distance at their base vertices towards zero.
        sector = np.clip(np.floor((x-.5)/(71/8)),0,7)
        mid = .5+(sector+.5)*71/8
        radius = np.clip((y-3.74)/(6.84-3.74),0,1)
        angle = sector*np.pi/4
        left, right = np.sin(angle), np.sin(angle+np.pi/4)
        lateral = (left+right)*.5*radius+(right-left)*(x-mid)/(71/8)
        crown = np.where(y<6.84, abs(lateral)*11.4, distance)
        s.glaze((crown<1.4)*(y<np.where(abs(x-36)<18,15,18)),
                '#c06a2a',1.16-.023*y)
        for side in (-1,1):
            s.cut([(36+side*a,b) for a,b in [(13,5),(15,12),(20,16),(20,21),(11,25),(8,32)]])
            s.bolt(36+side*16,24)
        s.shape([(26,22),(30,20.8),(42,20.8),(46,22),(42,32),(30,32)],'#515e68')
        for row, half in [(23,7),(25.5,6),(28,5),(30.5,4)]:
            s.cut([(36-half,row),(36+half,row)],1.2)
    elif name == 'visor':
        gloss = .39+.65*np.sin(np.pi*u)**.55 + .32*v-.55*np.exp(-(y/.99)**2)
        s.glaze(np.ones_like(x)*.92,'#c88a3a',gloss)
        s.glaze(.9*np.exp(-((x+1.55*y-17)/1.65)**2),'#ffe3a0')
        s.relief(np.exp(-((y-5.9)/.6)**2),-48)
    elif name == 'pauldron_L':
        # An arcing reflection describes the dome on both mirrored shoulders.
        arc = 5.8+.009*(x-27)**2
        s.relief(34*s.spot(27,6,22,7)-18*v,1)
        s.relief(np.exp(-((y-arc)/3.2)**2-((x-27)/23)**2),41)
        s.cut([(-1,19),(10,18),(17,20),(45,20),(53,18),(64,19)],.85)
        s.glaze((y>21.6)*(y<24.6),'#c06a2a',s.light+.10)
        for bx in (12,50):
            s.bolt(bx,16)
    elif name == 'backpack':
        # Rear seam bisects the exposed pack. Twin vents flank it.
        for cx in (11,80):
            s.shape([(cx-9,5),(cx+7,5),(cx+9,8),(cx+8,26),(cx-7,26),(cx-9,23)],'#515966')
            for row in (10,13.3,16.6,19.9):
                s.cut([(cx-5,row+.6),(cx+5,row-.6)],1.6)
            s.glaze(s.spot(cx,23.5,2.1,1.2)*1.7,'#ca802f')
            s.glaze(s.spot(cx-.35,23.2,1.15,.8),'#ffe6a4')
        for bx in (25,65):
            s.cut([(bx,1),(bx,19),(bx+3,23),(bx+3,32)])
    elif name == 'gorget':
        for row in (5,12,19):
            s.shape([(-2,row-2),(w+2,row-2),(w+2,row+1),(-2,row+1)],gain=28)
    elif name == 'antenna':
        s.glaze(np.ones_like(x)*.7,'#444a51',s.light)
        s.cut([(-1,6),(6,6)])
    elif name == 'hips':
        for cx in (0,9,18,29,39,48):
            s.shape([(cx-4,2),(cx+3,2),(cx+4,4),(cx+3,10),(cx-4,10)],'#59606a')
        s.shape([(19,3),(28,3),(28,9),(19,9)],'#79818a')
        s.cut([(22,6),(25,6)])
    elif name == 'uparm_L':
        ribs = np.cos((y+1.2*np.cos(u*2*np.pi))*2*np.pi/3.4)
        s.relief(ribs*np.sin(np.pi*u)**2*7,1)
    elif name in ('thigh_L','forearm_L','shin_L'):
        # Domed shell over a darker joint, tapering towards the wrist or ankle.
        s.relief(-16+36*s.spot(w*.42,h*.24,w*.18,h*.46),1)
        shell = [(.17,.04),(.30,-.03),(.68,-.03),(.83,.08),(.78,.52),(.70,.87),
                 (.57,.95),(.33,.92),(.22,.75)]
        s.shape([(a*w,b*h) for a,b in shell],gain=12)
        for side in (-1,1):
            s.cut([(w*(.5+side*a),h*b) for a,b in
                   [(.26,.12),(.24,.48),(.18,.79)]],.85)
        if name == 'shin_L':
            s.shape([(12,2),(17,-1),(35,-1),(41,3),(38,10),(30,15),(22,15),(15,11)],'#738392')
            s.relief(s.spot(24,4,10,3),32)
        elif name == 'forearm_L':
            s.cut([(-1,19),(44,19)])
        else:
            for bx in (16,43):
                s.bolt(bx,6)
    elif name == 'foot_L':
        s.shape([(-1,4),(9,3),(14,5),(12,9),(-1,10)],gain=18)
        s.cut([(16,1),(21,6),(29,6),(32,2)])
        s.glaze(y>8.7,'#252a30',.85+.15*np.cos(x*.9))
        s.relief(np.exp(-((y-8.7)/.6)**2),22)
    elif name == 'hand_L':
        s.shape([(4,1),(12,1),(13,9),(10,12),(3,10)],gain=15)
        for bx in (3.1,6.1,9.1,12.1):
            s.relief(s.spot(bx,12.6,1.3,1.4),40)
            s.cut([(bx-1.25,12.7),(bx-1.5,20.5)],.75)
        s.cut([(2,16),(8,17),(13,16)],.8)
    return Image.fromarray(np.uint8(np.clip(s.pixels,0,255)))


def main():
    base = Image.open(MODEL_DIR/'texture_base.png').convert('RGB')
    canvas = base.resize((base.width*S,base.height*S),Image.NEAREST)
    for seed, name in enumerate(parts,1):
        if name in ('head','neck','mouth','hair'):
            continue
        x,y,w,h = parts[name]['rect']
        canvas.paste(paint(name,seed),(x*S,y*S))
    # Downsample the sheet with the filter footprint clamped to each UV rectangle.
    # Many rectangles share a boundary without even one gutter texel.
    img = base.copy()
    for name, data in parts.items():
        if name in ('head','neck','mouth','hair'):
            continue
        x,y,w,h = data['rect']
        tile = canvas.crop((x*S,y*S,(x+w)*S,(y+h)*S)).resize((w,h),Image.LANCZOS)
        if data['uv']=='tube':
            edge = Image.blend(tile.crop((0,0,1,h)),tile.crop((w-1,0,w,h)),.5)
            tile.paste(edge,(0,0))
            tile.paste(edge,(w-1,0))
        img.paste(tile,(x,y))
    img = img.quantize(256,dither=Image.NONE).convert('RGB')
    img = paint_head(MODEL_DIR,img,skin='#b07a58',iris='#3a4a5a',hair='#3a3028',
                     brow_tilt=.8,brow_weight=1.4,smile=-.1,contrast=1.4,lash=.7,fringe=0)
    marks = parts['head']['face_marks']
    hx,hy,_,_ = parts['head']['rect']
    ex,_,ew,_ = marks['eye_on_image_right']
    bx,by = hx+ex+2*ew//3, hy+marks['brow'][1]
    for dx,dy,colour in [(1,-2,'#c29777'),(1,-1,'#d3ab89'),(0,0,'#ce9d79'),(0,1,'#b78b69')]:
        img.putpixel((bx+dx,by+dy),ImageColor.getrgb(colour))
    sync_mouth_frames(MODEL_DIR,img).save(MODEL_DIR/'texture.png')


if __name__ == '__main__':
    main()
