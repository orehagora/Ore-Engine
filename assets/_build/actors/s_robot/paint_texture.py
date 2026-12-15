"""Repaint the s_robot atlas from its UV layout. All coordinates are native texels."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, weave, leather, metal, on_canvas

ROOT = Path(__file__).resolve().parent
S = 4
STEEL, GUN = "#8a9098", "#3a3e44"


def rgb(color):
    return np.array(ImageColor.getrgb(color), float)


class Plate:
    def __init__(self, w, h, color, seed):
        self.w, self.h = w, h
        self.y, self.x = (np.indices((h*S, w*S)) + .5) / S
        self.im = Image.new("RGB", (w*S, h*S))
        on_canvas(metal, 0, 0, w, h, color, self.im, seed=seed)
        # Break the long specular streak with the roll of the plate and overhead light.
        u, v = self.x/w, self.y/h
        grain = np.random.RandomState(seed).normal(0, 1.4, (h*S, 1))
        light = 1.12 - .47*v + .22*np.exp(-((v-.22)/.18)**2) - .13*(2*u-1)**2
        self.base = np.clip(np.asarray(self.im)*light[:,:,None] + grain[:,:,None], 0, 196)
        self.im = Image.fromarray(self.base.astype("uint8"))

    def coat(self, color, mask):
        layer = np.broadcast_to(color, self.base.shape)
        alpha = Image.fromarray((255*np.clip(mask, 0, 1)).astype("uint8"))
        self.im.paste(Image.fromarray(np.clip(layer, 0, 218).astype("uint8")), mask=alpha)

    def line(self, points, color, width=1):
        ImageDraw.Draw(self.im).line([(round(S*x), round(S*y)) for x,y in points],
                                     fill=color, width=max(1, round(width*S)), joint="curve")

    def seam(self, points):
        self.line([(x,y+.9) for x,y in points], "#858c91", .85)
        self.line(points, "#2a3135", 1.05)

    def bolt(self, x, y):
        r = np.hypot(self.x-x, self.y-y)
        self.coat(rgb("#252a2e"), r < 1.8)
        self.coat(rgb("#747c80"), r < 1.08)
        self.coat(rgb("#c0c4c3"), np.hypot(self.x-x+.4,self.y-y+.55) < .55)

    def joint(self, x, y, rx, ry, dark=False):
        u, v = (self.x-x)/rx, (self.y-y)/ry
        r = np.hypot(u,v)
        level = 76-24*v + 58*np.exp(-((v+.46)/.38)**2-u*u)
        level -= 53*np.exp(-((r-.79)/.09)**2)
        level += 48*np.exp(-((r-.91)/.07)**2)*np.clip(-v+.35,0,1)
        level -= (57 if dark else 22)*np.exp(-(r/.52)**4)
        self.coat((level[:,:,None]+[0,4,8])*.85 + self.base*.15, r < 1)

    def ribs(self, top, pitch):
        depth = (self.y-top) % pitch
        level = 15+46*np.exp(-((depth-.9)/.9)**2)
        self.coat(.30*self.base+level[:,:,None], self.y >= top)

    def grille(self, cx, top, width, rows):
        for i in range(rows):
            inset = .9*abs(i-(rows-1)/2)
            y = top+i*3
            self.seam([(cx-width/2+inset,y), (cx+width/2-inset,y)])
            self.line([(cx-width/2+inset,y-.45),(cx+width/2-inset,y-.45)], "#1c252b", 1.35)


def head(p, back):
    x,y = p.x,p.y
    for edge in (0,p.w):
        # Ear end caps project to a single column. Shade their diameter vertically.
        p.joint(edge,31.6,7.8,10,True)
    if back:
        p.seam([(9,12),(16,8),(60,8),(68,12)])
        p.seam([(8,47),(17,54),(60,54),(68,47)])
        p.grille(38.5,23,28,6)
        for bx in (16,61):
            for by in (16,48):
                p.bolt(bx,by)
        return
    def rounded(cx,cy,half_w,half_h,r):
        dx,dy = abs(x-cx)-half_w+r,abs(y-cy)-half_h+r
        return np.hypot(np.maximum(dx,0),np.maximum(dy,0))+np.minimum(np.maximum(dx,dy),0)-r
    d = rounded(38.5,32.5,25.6,22.2,6.4)
    bevel = 75+48*np.tanh((y-32)/12)+26*np.exp(-((d-1.6)/.8)**2)
    p.coat(bevel[:,:,None]*.70+p.base*.30, d<2.3)
    p.coat(rgb("#141c21"), d<.8)
    glass = rgb("#1e2a30")+ (9*np.exp(-((y-17)/6)**2)-6*((y-28)/31)**2)[:,:,None]
    p.coat(glass,d<-.8)
    smile_x = np.clip(x,32.5,44.5)
    smile_y = 42.8-3.1*((smile_x-38.5)/6)**2
    smile = np.hypot(x-smile_x,y-smile_y)
    for cx in (28.6,48.4):
        eye = rounded(cx,28,4.8,6.1,2.8)
        p.coat(rgb("#529eac"),.34*np.exp(-(np.maximum(eye,0)/3.8)**2))
        light = np.exp(-((x-cx)/3.3)**2-((y-26.7)/4.3)**2)
        lines = .23*(np.exp(-((y-26.5)/.52)**2)+np.exp(-((y-30.5)/.52)**2))
        p.coat((rgb("#5ac8d8")+light[:,:,None]*[60,17,6])*(1-lines[:,:,None]),eye<0)
    p.coat(rgb("#508e97"),.33*np.exp(-(smile/2.8)**2))
    p.coat(rgb("#5ac8d8"),smile<1.25)
    for bx in (13,64):
        for by in (10,55):
            p.bolt(bx,by)
    p.seam([(22,59),(26,60),(51,60),(55,59)])


def torso(p, back):
    # Broad overhead reflection follows the curved chest above the inset waist.
    shoulder = np.exp(-((p.y-9-.009*(p.x-25)**2)/8)**2)
    p.coat(p.base*.74 + rgb("#757f87"), .48*shoulder)
    p.ribs(45,3.7)
    for side in (-1,1):
        def path(points):
            return [(25+side*x,y) for x,y in points]
        p.seam(path([(22,10),(16,13),(13,17),(8,17)]))
        p.seam(path([(23,32),(17,32),(13,38),(6,40),(0,40)]))
        for px,py in [(17,10),(15,34)]:
            p.bolt(25+side*px,py)
    if back:
        spine = (abs(p.x-25)<(4.3-.04*p.y)) & (p.y>8) & (p.y<43)
        p.coat(.40*p.base+rgb("#151b20"),spine)
        p.grille(25,14,16,4)
        for y in (29,34,39):
            p.seam([(22.5,y),(27.5,y)])
    else:
        p.joint(25.2,19.5,8.5,7.5,True)


def detail(p, name):
    w,h,x,y = p.w,p.h,p.x,p.y
    if name == "glow_core":
        r = np.hypot((x-w/2)/(w*.48),(y-h/2)/(h*.49))
        level = np.clip(1-r**1.7,0,1)
        p.coat(rgb("#222e35")+level[:,:,None]*[73,160,167]+np.exp(-(r/.3)**2)[:,:,None]*[67,21,10],r<1)
    elif name == "antenna":
        heat = np.exp(-((y-2.1)/2.4)**2 - ((x-3.1)/2.4)**2)
        p.coat(rgb("#ad4932")+heat[:,:,None]*[82,84,41], y<4.8)
    elif name == "neck":
        p.ribs(0,3.1)
    elif name == "hips":
        for s in (-1,1):
            p.seam([(34+s*28,8),(34+s*17,10),(34+s*10,22),(34,25)])
            p.bolt(34+s*15,8)
    elif name in ("uparm","shin","forearm","thigh"):
        bottom = {"shin":44,"thigh":40,"uparm":31,"forearm":22}[name]
        for s in (-1,1):
            p.seam([(w/2+s*w*.32,4),(w/2+s*w*.32,bottom-5),
                    (w/2+s*w*.21,bottom),(w/2+s*w*.12,bottom)])
        if name in ("uparm","shin"):
            p.joint(w*.5,8,w*.21,7.4)
        if name in ("forearm","thigh"):
            for cx in (2,w-2):
                p.line([(cx,3),(cx,bottom)],"#171e23",2.3)
                p.line([(cx+.8,4),(cx+.8,bottom-1)],"#7b848a",.75)
        p.ribs(24.6 if name=="forearm" else bottom+1,4)
    elif name == "hand":
        for i in range(3):
            cx = 3.5+4.2*i
            p.line([(cx-1.5,15),(cx-.6,13.6),(cx+1.3,13.9)],"#969da0",1.2)
            if i<2:
                p.line([(cx+2.3,14.5),(cx+2.1,20),(cx+1.4,25)],"#171e23",1.35)
    elif name == "foot":
        p.coat(rgb("#21272b")+.13*p.base,y>10)
        p.seam([(0,9.6),(17,9.6),(20,8),(40,8)])
        p.bolt(8,7.5)
        p.bolt(33,5)


def main():
    layout = json.loads((ROOT/"islands.json").read_text())
    size = Image.open(ROOT/"texture_base.png").size
    sheet = Image.new("RGB",(size[0]*S,size[1]*S),"#171a1e")
    tubes = []
    for seed,item in enumerate(layout["islands"],1):
        if item["shares"]:
            continue
        x,y,w,h = item["rect"]
        name = item["part"].removesuffix("_L")
        if item["uv"] == "frontback":
            for offset,width in [(0,w//2),(w//2,w-w//2)]:
                p = Plate(width,h,STEEL,seed+offset)
                (head if name=="head" else torso)(p,bool(offset))
                sheet.paste(p.im,((x+offset)*S,y*S))
        else:
            p = Plate(w,h,GUN if name=="glow_core" else item["color"],seed)
            detail(p,name)
            sheet.paste(p.im,(x*S,y*S))
        if item["uv"]=="tube":
            tubes.append(item["rect"])
    reduced = sheet.resize(size,Image.LANCZOS)
    # Reserve the tiny beacon's warm tones before mapping the full sheet.
    palette = reduced.quantize(colors=240,dither=Image.NONE)
    warm = ["#6b3932","#984331","#b45436","#c7643c","#d47148",
            "#d98454","#da945e","#ab664c"]
    phosphor = ["#467f89","#529ba7","#58b3c1","#5ac8d8",
                "#71cbd6","#83d3dc","#99dada","#a5dade"]
    palette.putpalette(palette.getpalette()[:240*3] +
                       [v for c in warm+phosphor for v in ImageColor.getrgb(c)])
    img = reduced.quantize(palette=palette,dither=Image.NONE).convert("RGB")
    for x,y,w,h in tubes:
        img.paste(img.crop((x,y,x+1,y+h)),(x+w-1,y))
    img.save(ROOT/"texture.png")


if __name__ == "__main__":
    main()
