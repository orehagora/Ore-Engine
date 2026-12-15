"""Stage the lunar rescue, lift gallery, and daylight shots beyond the final arena."""

from math import cos, sin, tau
from random import Random
from pathlib import Path
import wave

import numpy as np
from wheat import build_wheat


def render_gallery(directory: Path):
    """An original seven-bar mechanical choir, played underneath the gallery shot."""
    rate = 24000
    beat = .35
    notes = ((62,69),(65,72),(67,74),(64,71),(62,69),(60,67),(62,74))
    sound = np.zeros(round(rate * (len(notes)*2*beat+.8)))
    for bar,chord in enumerate(notes):
        for voice,note in enumerate(chord):
            seconds = 2*beat+.35
            t = np.arange(round(rate*seconds)) / rate
            frequency = 440 * 2**((note-69)/12)
            phase = tau * frequency * t + .2*np.sin(tau * 4.7*t)
            envelope = np.minimum(1,t/.10)*np.minimum(1,(seconds-t)/.43)
            part = envelope*(np.sin(phase)+.26*np.sin(phase*2)+.12*np.sin(phase*3))
            start = round(rate*(bar*2*beat+.12*voice))
            sound[start:start+len(part)] += part
    directory.mkdir(parents=True, exist_ok=True)
    with wave.open(str(directory/"gallery.wav"),"wb") as wav:
        wav.setparams((1,2,rate,0,"NONE","not compressed"))
        wav.writeframes((sound / max(abs(sound)) * 7400).astype("<i2").tobytes())


def stage(level):
    items = list(level["items"])
    def box(x,y,z,w,h,d,colour,**style):
        items.append({"p":[x,y,z],"s":[w,h,d],"c":colour,"ghost":1,**style})
    def prop(name,at,scale=1,**extra):
        items.append({"glb":f"res://assets/props/portal2/{name}/{name}.glb","p":at,
                      "scale":scale,"ghost":1,**extra})
    for key in ("blue_orb","chalk_tripod","rose_core_cube","banded_orb"):
        from build_solo import model
        model(key)
    rng = Random(243)
    # The playable stage supplies the cratered lunar mesh and its receptive face.
    # Cinematic islands lie beyond the playable enclosure; cameras actually film them.
    box(64,-.35,0,38,.7,35,"#98989a")
    box(64,8,-14,38,20,.2,"#090b1a")
    for _ in range(80):
        box(64+rng.uniform(-17,17),rng.uniform(.1,15),-13.7,.036,.038,.03,"#c3d6eb",glow=1)
    for _ in range(35):
        x,z = 64+rng.uniform(-14,14),rng.uniform(-10,9)
        size=rng.uniform(.06,.65)
        box(x,size*.11,z,size,size*.22,size*.7,"#62636c")
    prop("banded_orb",[69,6.2,-11],2.9)
    prop("blue_orb",[64.4,1.9,-1.8],.9,id="drifting-core")
    for side in (-1,1):
        box(100+side*5,2.5,0,.32,5.5,17,"#3f494e")
        for i in range(6):
            z=3-i*1.85
            box(100+side*3, .17+i*.1,z,2.8,.34+i*.2,1.8,"#727475")
            prop("chalk_tripod",[100+side*(2.6 if i%2 else 3.25),.35+i*.2,z],1.22,yaw=-side*32)
    box(100,-.22,0,10,.44,17,"#bbb5a5")
    box(100,2.8,-8,10,6,.3,"#44484c")
    for i in range(5):
        box(96.3+i*1.85,3.5,-7.77,.15,2.4,.08,"#ebd799",glow=1)
    box(140,-.25,-2,90,.5,74,"#b69451")
    box(140,20,-27,145,48,.3,"#b1d5de")
    for i in range(68):
        x=118+i*.69
        y=1.8+.72*sin(i*.16)+.50*cos(i*.42)
        box(x,y/2,-23,.75,y,1,"#859779")
    directory = Path(__file__).resolve().parents[2] / "assets/props/portal2/surface_wheat"
    field = build_wheat(directory)
    items.append({"glb":"res://assets/props/portal2/surface_wheat/"+field.name,
                  "p":[140,0,0],"ghost":1})
    box(136,1.5,.8,2.4,3,.2,"#7d7060")
    prop("rose_core_cube",[140.2,2.4,-.6],.93,id="returned-cube")
    return items


def shot(cue):
    views = {
        "SP-50": ([64,1.1,3.1],[64.6,1.44,2.3],[64.5,2.7,-3]),
        "SP-51": ([.5,1.14,-2.8],[.2,1.9,-3.1],[0,11.5,-5.5]),
        "SP-52": ([100,1.5,5.5],[100,2.85,1],[100,1.15,-4]),
        "SP-53": ([139.7,1.55,3.4],[140.2,1.7,2.75],[140,.78,-3.1]),
        "SP-54": ([140,1.75,2.7],[140,2.5,1.8],[140,1.75,-14]),
        "SP-55": ([62.8,1.9,1.5],[63,2.5,1.8],[64.8,3,-6]),
    }
    if cue not in views:
        return []
    a,b,look = views[cue]
    actions = [{"camera":{"from":a,"to":b,"look":look,"over":3.0}}]
    if cue == "SP-50":
        actions.append({"move":"drifting-core","by":[.5,.85,-3.2],"over":4.5})
    if cue == "SP-53":
        actions.append({"move":"returned-cube","to":[140.2,.03,-.6],"over":.55})
    return actions
