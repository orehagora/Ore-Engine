"""Industrial structures, machinery and traversal for the escape and old facility."""

import math
import json
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

from chamber_views import FOLDER, SetMesh, resource


ROOMS={
    "sp_a2_bts2":(31,"Escape","tube_pumps"),"sp_a2_bts3":(32,"Turret Factory","cutters"),
    "sp_a2_bts5":(34,"Neurotoxin Sabotage","manifold"),"sp_a2_bts6":(35,"Tube Ride","transit"),
    "sp_a2_core":(36,"Core","transfer"),"sp_a3_00":(37,"Long Fall","shaft"),
    "sp_a3_03":(39,"Cave Johnson","lobby"),"sp_a3_jump_intro":(40,"Repulsion Intro","blue"),
    "sp_a3_bomb_flings":(41,"Bomb Flings","bomb"),"sp_a3_crazy_box":(42,"Crazy Box","cage"),
    "sp_a3_transition01":(43,"PotatOS","control"),"sp_a3_speed_flings":(45,"Propulsion Flings","speed"),
    "sp_a3_portal_intro":(46,"Conversion Intro","white"),"sp_a3_end":(47,"Three Gels","pipes")}
IRON="35424a"; EDGE="62717a"; PALE="b7b7a3"; RUST="766047"; LAMP="d6e5e2"


def tube(m,points,r,paint,collars=True):
    for k,(a,b) in enumerate(zip(points,points[1:])):
        m.rod(a,b,r,paint,18)
        if collars:
            mid=[a[j]*.65+b[j]*.35 for j in range(3)]
            m.ring(mid,r*.96,r*1.14,max(.10,r*.24),"74797a",
                   axis=[b[j]-a[j] for j in range(3)])


def floor_grate(m,x,z,y,w,d):
    for k in range(math.ceil(w/.4)):
        m.box([x-w/2+.11+k*.4,y,z],[.07,.055,d],EDGE)
    for k in range(math.ceil(d/.65)):
        m.box([x,y-.02,z-d/2+.2+k*.65],[w,.065,.09],IRON)


def portal_gantry(m,x,z,y,w,d):
    floor_grate(m,x,z,y,w,d)
    for side in (-1,1):
        px=x+side*w/2
        m.box([px,y-.17,z],[.12,.36,d],IRON)
        for end in (-1,1):
            m.rod([px,y,z+end*d*.47],[px,y+1,z+end*d*.47],.035,EDGE)
        m.rod([px,y+1,z-d*.48],[px,y+1,z+d*.48],.041,EDGE)


def word(m,txt,x,y,z,height,paint):
    font=ImageFont.truetype(str(Path(__file__).resolve().parents[2]/"engine/game/default_font.ttf"),18)
    bounds=font.getbbox(txt)
    mask=Image.new("1",(bounds[2]-bounds[0]+2,bounds[3]-bounds[1]+2),0)
    ImageDraw.Draw(mask).text((-bounds[0]+1,-bounds[1]+1),txt,font=font,fill=1)
    s=height/mask.height
    for j in range(mask.height):
        start=None
        for i in range(mask.width+1):
            lit=i<mask.width and mask.getpixel((i,j))
            if lit and start is None:
                start=i
            if not lit and start is not None:
                m.box([x+((start+i)/2-mask.width/2)*s,y+(mask.height/2-j)*s,z],
                      [(i-start)*s,s*.94,.055],paint)
                start=None


def structure(m,old):
    wall="50594f" if old else "34414a"
    for side in (-1,1):
        x=side*6.35
        for j in range(5):
            z=-11+j*4.45
            m.box([x,3.38,z],[.28,7.7,.32],EDGE if not old else RUST)
            m.rod([x-side*.18,6.8,z-1.7],[x-side*.18,3.5,z+.9],.073,wall)
    for j in range(5):
        z=-11+j*4.25
        m.box([0,7.2,z],[12.8,.29,.17],IRON)
        m.rod([-5.9,6.72,z-.1],[5.9,7.68,z+1.5],.055,EDGE)
    for i in range(5):
        m.box([-6.8+i*3.35,4.02,-12.03],[3.31,8.03,.14],wall if i%2==0 else IRON)


def banks(m):
    for x,z,r in [(-4.05,-3.3,2.12),(4.08,1.55,2.31)]:
        m.rod([x,-.05,z],[x,3.18,z],r,PALE,28)
        for y in (.28,1.02,2.25,3.08):
            m.ring([x,y,z],r-.05,r+.09,.14,IRON,sides=28)
        for i in range(15):
            a=i*math.tau/15
            m.box([x+(r+.025)*math.cos(a),1.61,z+(r+.025)*math.sin(a)],[.31,.84,.11],"2b3437",yaw=math.pi/2-a)
        tube(m,[(x,3.2,z),(x,5.2,z),(x*.73,5.85,z-1.4),(x*.73,5.85,z-4)],.64,"7f8580")


def factory(m):
    # Three hot work holders sit along a twin-rail cutting line. Each has a
    # travelling carriage under a ceiling-arm and a separate inspection lamp.
    for x in (-1.72,1.72):
        m.box([x,.63,-3],[.19,.33,12.5],IRON)
    for i in range(24):
        z=2.9-i*.54
        m.rod([-1.57,.73,z],[1.57,.73,z],.09,"73746a")
    for j,z in enumerate((-.68,-3.85,-7.3)):
        m.box([0,.95,z],[1.8,.20,1.25],"423b35")
        m.ring([0,1.08,z],.40,.59,.10,"ecb65e")
        m.rod([0,1.04,z],[.10,1.97,z],.30,"b9aaa0",10)
        m.rod([-3.9,4.7,z],[-1.5,4.65,z],.21,"774532")
        m.rod([-1.5,4.65,z],[-.42,2.75,z],.22,"9e6c46")
        m.rod([-.42,2.75,z],[0,2.27,z],.11,PALE)
        for i in range(8):
            a=i*math.tau/8+j
            m.rod([0,2.12,z],[math.cos(a)*.5,1.58+.14*(i%3),z+math.sin(a)*.59],.016,"eeae39",5)
    m.box([.1,3.75,-9.55],[4.6,.4,.45],RUST)
    for x in (-1.71,.12,1.93):
        m.box([x,3.48,-9.32],[.79,.25,.19],"ecb65e")


def manifold(m):
    tube(m,[(1.5,-2,-2),(1.5,2.9,-2),(1.5,5.1,-2),(1.5,8.3,-2)],.66,"c2c3ae")
    m.ring((1.5,2.5,-2),.62,.97,.49,PALE)
    for side in (-1,1):
        for i in range(3):
            x=1.5+side*(1.1+i*1.24)
            tube(m,[(1.5,2.30-i*.3,-2),(x,1.48-i*.15,-2.65),(x+side*.72,.94,-4.4),
                    (x+side*.90,1.58,-6.7),(x+side*.9,6.9,-8.3)],.24+i*.05,"787d76")
    m.box([-2.6,2.62,-6.18],[5.04,.040,.041],"bb3936")
    m.ring((-4.85,2.62,-6.21),.39,.47,.10,"eeae39",axis=(0,0,1))
    m.ring((-3.5,1.02,-6.29),.36,.45,.10,"eeae39",axis=(0,0,1))
    portal_gantry(m,-4.0,-6.85,2.01,4.4,2.7)


def tube_ride(m):
    for line,(x,y) in enumerate([(-3.15,3.3),(-.2,5.1),(3.05,3.85)]):
        path=[(x-2.4,y-.7,5.4),(x-1.4,y+.18,2.75),(x,y+.6,.3),
              (x+.9,y+1.1,-2.15),(x+1.9,y+.75,-4.65),(x+2.7,y-.35,-5.95)]
        for a,b in zip(path,path[1:]):
            direction=[b[j]-a[j] for j in range(3)]
            for t in (0,.5):
                p=[a[j]+direction[j]*t for j in range(3)]
                m.ring(p,.75,.82,.105,IRON,direction,20)
            for i in range(6):
                phase=i*math.tau/6
                offset=(math.cos(phase)*.78,math.sin(phase)*.78,0)
                m.rod([a[j]+offset[j] for j in range(3)],[b[j]+offset[j] for j in range(3)],.035,EDGE,6)
    tube(m,[(-4.8,-.3,-4.8),(-4.8,4,-4.8),(-4.2,7,-5.1)],.85,"536773")
    for j in range(5):
        for i in range(4):
            m.ring([3.15+i*.63,1.8+j*.57,-9.4],.16,.23,.16,"8d9e9e",axis=(0,0,1))
    for z in (2.25,.75,-.75,-2.25,-3.75,-5.25):
        m.ring((0,1.12,z),1.12,1.18,.12,EDGE,axis=(0,0,1))
    for x in (-1.01,1.01):
        m.rod((x,.74,2.4),(x,.74,-5.6),.064,EDGE)


def transfer(m):
    for i in range(24):
        a=i*math.tau/24
        m.rod([5.8*math.cos(a),.1,-3.9+5.8*math.sin(a)],[6.4*math.cos(a),5.7,-3.9+6.4*math.sin(a)],.11,"6b7778")
    for y,r in ((.22,5.85),(3.56,6.18),(5.68,6.4)):
        m.ring((0,y,-3.9),r-.07,r+.09,.13,IRON,sides=44)
    m.ring((0,.03,-3.9),1.9,2.25,.06,"c6c4af",sides=40)
    m.ring((0,6.15,-3.9),1.02,1.6,.37,EDGE,sides=30)
    tube(m,[(0,6.15,-3.9),(-.24,5.43,-3.9),(-.46,4.07,-3.61),(.05,3.25,-3.41)],.45,"6a7778")
    m.ring((.1,3.11,-3.2),.29,.48,.41,"acafab",axis=(0,0,1))


def shaft(m):
    # The concrete liner is an open tube. Its actual bottom is thirty-two
    # metres below the grated entry perch.
    for k in range(7):
        y=-14.1+k*5.0
        m.ring((0,y,0),5.55,5.78,4.97,("737773","85867c","686d6a")[k%3],sides=36)
        m.ring((0,y+2.44,0),5.5,5.62,.12,"484f51",sides=36)
    for p in ((-2.9,1.25),(-1.78,1.25),(-2.35,.39)):
        m.rod([p[0],-15,p[1]],[p[0],19,p[1]],.096,EDGE)
    for k in range(22):
        y=-14.6+k*1.52
        m.rod([-2.88,y,1.25],[-1.8,y+1.47,1.25],.051,EDGE)
        m.rod([-1.80,y,1.25],[-2.88,y+1.47,1.25],.051,EDGE)
    for k in range(9):
        a=k*math.tau/9
        m.rod([5.39*math.cos(a),-14,5.39*math.sin(a)],[5.39*math.cos(a),19,5.39*math.sin(a)],.053,IRON)
    for y in (-8,0,8,16):
        m.box([3.79,y,3.67],[.44,.18,.21],"ecb65e")
    floor_grate(m,0,3.85,18.01,3.17,2.7)
    m.box([0,-14.22,0],[11.5,.44,11.5],"333a3d")
    for radius in (1.45,2.65,3.55):
        m.ring((0,-13.985,0),radius-.07,radius+.06,.02,"292e30",sides=32)


def control_house(m,x,y,z,w,d):
    m.box([x,y-.2,z],[w,.40,d],IRON)
    m.box([x,y+2.22,z],[w+.29,.24,d+.32],EDGE)
    for j in range(5):
        xx=x-w/2+(j+.5)*w/5
        m.box([xx,y+.74,z+d/2],[w/5-.038,1.48,.09],RUST)
        m.box([xx,y+1.73,z+d/2],[w/5-.065,.52,.12],"577079" if j%3 else "79867d")
        m.box([xx-w/10,y+1.45,z+d/2+.08],[.06,1.42,.1],IRON)
    for xx in (x-w*.42,x+w*.42):
        m.rod([xx,-1.7,z],[xx,y-.18,z],.14,IRON)


def lobby(m):
    # Elevated vintage sign above the cold, fractured lobby promenade.
    m.box([.7,5.7,-8.28],[10.8,2.7,.19],"252f37")
    word(m,"APERTURE",.7,6.1,-8.13,1.42,"aab9b9")
    word(m,"SCIENCE INNOVATORS",.7,5.10,-8.12,.57,"94a4a2")
    for x in (-3.65,5.07):
        m.rod([x,.05,-8.3],[x,5.55,-8.3],.20,"6a7372")
    control_house(m,-3.45,1.28,-7.28,3.9,2.65)
    for i in range(31):
        x=(i*1.95)%11-5.5
        z=-7.9+(i*1.63)%6.1
        m.box([x,.12+(i%3)*.08,z],[.56+i%4*.34,.11+i%3*.08,.88],"636359" if i%2 else "444e4c",yaw=i*.72)


def drop_pipe(m,x,z,colour):
    tube(m,[(x-4,5.9,z),(x-1.7,5.9,z),(x-.60,5.62,z),(x,5.1,z),(x,4.78,z)],.43,"7a837b")
    m.ring((x,4.67,z),.37,.73,.28,"72786f",sides=28)
    m.ring((x,4.49,z),.35,.57,.09,colour,sides=26)
    for k in range(7):
        shift=.085*math.sin(k*2.2)
        m.rod([x+shift,4.31-k*.53,z],[x-shift,4.16-k*.53,z+.025],.11+(k%3)*.047,colour,10)
    for k in range(10):
        a=k*math.tau/10
        m.rod([x+math.cos(a)*1.2,.026,z+math.sin(a)*.85],[x+math.cos(a)*1.2,.042,z+math.sin(a)*.85],
              .40+.10*(k%3),colour,12)
    m.rod((x,.021,z),(x,.039,z),1.06,colour,20)


def chamber_frame(m,base):
    # Aged sheet-metal test wall with visible channels, braces and an inset lamp.
    for i in range(7):
        m.box([-5.7+i*1.88,3.02,-10.5],[1.84,5.91,.15],base if i%3 else "70766c")
    for x in (-5.7,-2.4,1.35,4.91):
        m.rod((x,0,-10.23),(x,5.91,-10.23),.082,EDGE)
    m.box([2.42,4.48,-10.23],[1.52,.12,.12],LAMP)


def repulsion(m):
    chamber_frame(m,"6a7368")
    drop_pipe(m,-2.19,-1.6,"458bc1")
    m.box([3.9,1.16,-7.64],[3.8,2.3,.24],"47575b")
    m.box([3.7,2.14,-7.43],[4.1,.26,.25],IRON)
    for x in (2.1,5.38):
        m.box([x,1.08,-7.39],[.19,2.17,.24],EDGE)
    m.box([-2.9,.052,3.29],[2.4,.032,1.8],"b87556")


def bombs(m):
    chamber_frame(m,"615d51")
    # Large coated upright face and a pronounced drop alongside the white landing block.
    m.box([-4.13,3.36,-.2],[.33,6.73,3.25],IRON)
    for i in range(18):
        m.box([-3.935,.85+(i%6)*.73,-1.22+(i//6)*.85],
              [.06,.71+(i%3)*.07,.68],"648da0" if i%3 else "5182a0")
    m.box([2.71,1.47,-5.59],[3.10,.19,3.1],"a3a397")
    m.box([2.71,1.58,-5.59],[1.28,.055,1.28],"928865")
    m.box([-4.0,.46,-7.03],[3.15,1.05,2.65],"a7a99c")
    for z in (-8,-4,0):
        m.rod((5.15,.05,z),(5.15,6,z+.4),.13,"746953")


def cage(m):
    chamber_frame(m,"797769")
    x,z=-1.19,-3.52
    m.box([x,.98,z],[2.66,.20,2.45],"858272")
    m.box([x,4.87,z],[2.69,.18,2.48],"8a8773")
    for dx in (-1.23,1.23):
        for dz in (-1.12,1.12):
            m.rod([x+dx,.99,z+dz],[x+dx,4.88,z+dz],.089,"afaf94")
            m.rod([x+dx,4.88,z+dz],[x+dx,7.16,z+dz],.040,IRON)
        m.rod([x+dx,1.19,z-1.1],[x+dx,4.58,z+1.1],.048,"67766d")
    for y in (1.54,3.39):
        m.box([x,y,z],[2.52,.075,2.30],"677269")
    m.box([x,1.89,z],[.7,.7,.7],"b7bbaa")
    m.box([-2.52,.09,1.39],[1.42,.16,1.02],"985347")


def control(m):
    # Office frontage, overhanging utility lines, rubble slope and the 1971 arch.
    control_house(m,3.35,1.97,-2.85,5.10,3.2)
    control_house(m,2.65,4.36,-5.54,4.7,2.74)
    m.box([-3.06,5.65,-5.06],[4.02,2.64,.21],"404c50")
    word(m,"1971",-3.06,6.24,-4.91,1.30,"bac0b3")
    for j in range(24):
        x=-5.65+(j%5)*.69; z=-6.29+(j//5)*1.05
        m.box([x,.35+(j%3)*.15,z],[1.36,.23,1.11],"a3a097" if j%2 else "818782",yaw=j*.53)
    for x in (-4.8,-4.42):
        tube(m,[(x,7.56,5.65),(x,5.74,-2.19),(x,6.91,-8.5)],.037,"252c33",False)
    m.box([-3.25,5.76,-4.27],[1.47,.77,.22],IRON)
    for i in range(6):
        m.box([-3.74+i%3*.43,5.59+i//3*.31,-4.10],[.30,.23,.08],LAMP)


def speed(m):
    chamber_frame(m,"63645e")
    drop_pipe(m,-2.46,.23,"bd6e3f")
    portal_gantry(m,1.45,-1.42,.078,6.6,4.05)
    for i in range(10):
        m.box([-1.14,.132,1.68-i*.46],[2.10+(i%3)*.14,.026,.47],"bb7252")
    drop_pipe(m,3.62,-6.75,"488ac3")
    m.box([-4.93,2.06,-4.41],[1.95,.19,3.89],EDGE)


def conversion(m):
    chamber_frame(m,"617067")
    tube(m,[(3.94,7.02,-5.75),(3.15,6.22,-4.96),(2.15,5.16,-3.60),(.95,4.19,-2.33)],.66,"a0a18e")
    m.ring((.94,4.16,-2.29),.61,.81,.26,"bab5a3",axis=(-1,-1,1))
    for k in range(8):
        y=3.94-k*.46
        x=.84-k*.102
        z=-2.13+k*.063
        m.rod([x,y,z],[x-.05,y-.33,z+.10],.25+.06*(k%3),"e3e6da",12)
    for j in range(12):
        a=j*math.tau/12
        x=.14+math.cos(a)*1.55;z=-1.52+math.sin(a)*.94
        m.rod((x,.02,z),(x,.06,z),.59+(j%4)*.11,"e1e1d5",12)
    m.rod((.14,.024,-1.52),(.14,.04,-1.52),1.55,"e1e1d5",28)
    portal_gantry(m,-3.28,-5.65,2.67,3.03,2.12)


def pipes(m):
    for i in range(5):
        s=i-2
        tube(m,[(s*1.04,-2.45,-4.39),(s*1.07,1.66,-4.39),(s*.69,3.26,-5.54),
                (s*.41,4.82,-5.74),(s*.32,6.83,-5.94)],.28+(i%2)*.045,"8d8872")
    m.rod((0,7.26,-5.94),(0,8.02,-5.94),1.78,"676e60",32)
    for r,c in ((2.63,IRON),(2.21,"75776a"),(1.62,"8b816c"),(.76,"a0987c")):
        m.ring((0,7.21,-5.94),r-.25,r,.22,c,sides=40)
    for x in (-2.28,-1.9,-1.52):
        for y in (4.62,4.96,5.30):
            m.box([x,y,-6.12],[.28,.28,.10],LAMP)
    for i in range(12):
        a=i*math.tau/12
        m.rod([2.70*math.cos(a),7.39,-5.94+2.7*math.sin(a)],
              [2.97*math.cos(a),9.31,-5.94+2.97*math.sin(a)],.095,EDGE)


BUILDERS={"tube_pumps":banks,"cutters":factory,"manifold":manifold,"transit":tube_ride,"transfer":transfer,
          "shaft":shaft,"lobby":lobby,"blue":repulsion,"bomb":bombs,"cage":cage,"control":control,
          "speed":speed,"white":conversion,"pipes":pipes}


def make_mesh(stage):
    ordinal,name,kind=ROOMS[stage]
    m=SetMesh()
    if kind not in ("shaft","pipes"):
        structure(m,ordinal>=37)
    BUILDERS[kind](m)
    m.save(stage,(str(ordinal).zfill(4),name+" architecture"))
    if kind=="shaft":
        path=FOLDER/(stage+".json")
        side=json.loads(path.read_text(encoding="utf-8"))
        side["solid_boxes"]=[{"at":[0,17.84,3.88],"size":[3.5,.32,2.93]},
                             {"at":[0,-14.22,0],"size":[11.5,.44,11.5]},
                             {"at":[0,.20,-5.44],"size":[8.9,31,.23]}]
        path.write_text(json.dumps(side,indent=2),encoding="utf-8")


def dress_midgame(stage,level,route):
    if stage not in ROOMS:
        return
    ordinal,name,kind=ROOMS[stage]
    if not (FOLDER/(stage+".glb")).exists():
        make_mesh(stage)
    relay=level["relay"]
    # The functional slots, collision decks, gates and player input originate
    # in the chamber builder. Strip generic decorative trim for this approach.
    level["items"]=[i for i in level["items"] if not i.get("ghost") or i.get("id")]
    for item in level["items"]:
        if not item.get("s") or item.get("relay_surface"):
            continue
        item["c"]=("#3c4b54" if ordinal<37 else "#565a4f") if item["s"][1]>2 else ("#3c4242" if ordinal<37 else "#635e52")
    level["sky"]="#2b3740" if ordinal<37 else "#344044"
    if kind=="shaft":
        level["start"]=[0,34,2.78]
        level["goal"]=[0,2,-2.62]
        level["items"]=[]
        relay.update(kill_y=-2,pitch=-64)
        actions=[{"wait":.26},{"walk":[0,34,2.68]},
                 {"drive":[0,0,-1],"seconds":.48},{"wait":4.6},{"walk":[0,2,-2.62]}]
        relay["guide"]=list(actions)
        route.update(actions=list(actions),goal=level["goal"])
    else:
        poses={"tube_pumps":(-6,0),"cutters":(-17,0),"manifold":(-7,11),"transit":(7,34),
               "transfer":(0,9),"lobby":(-7,5),"blue":(7,1),"bomb":(12,-2),"cage":(6,5),
               "control":(-12,2),"speed":(18,4),"white":(-4,8),"pipes":(-12,32)}
        relay["yaw"],relay["pitch"]=poses[kind]
        if kind=="speed":
            level["start"]=[1.2,0,7.86]
        elif kind=="lobby":
            level["start"]=[-.35,3.25,7.62]
        elif kind=="pipes":
            level["start"]=[-1.42,3.25,7.67]
        elif kind=="cutters":
            level["start"]=[-2.50,0,6.25]
        elif kind=="transit":
            level["goal"]=[2.50,0,-6.37]
            level["items"].append({"p":[0,1.20,-7.15],"s":[2.40,2.40,.2],"c":"#52616b"})
            relay.update(emitter={"mode":"flow","track_ride":True,"p":[0,.94,2.65],"dir":[0,0,-1]},
                         required_flags=["funnel_ridden"])
            actions=[{"wait":.30},{"walk":[0,0,3.72]},{"drive":[0,0,-1],"seconds":.42},
                     {"wait":1.71},{"drive":[1,0,0],"seconds":.47},{"walk":level["goal"]}]
            relay["guide"]=list(actions)
            route.update(actions=list(actions),goal=level["goal"],required_events=[["relay","funnel_ridden"]])
    offset=[0,16,0] if kind=="shaft" else [0,1.6,8.5] if kind=="pipes" else [0,0,0]
    level["items"].append({"glb":resource(stage),"p":offset,"ghost":int(kind!="shaft")})


if __name__=="__main__":
    for stage in ROOMS:
        make_mesh(stage)
