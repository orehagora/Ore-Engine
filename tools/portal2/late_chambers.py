"""Architecture and playable finale approaches from the checked late-campaign views."""

from math import cos, sin, tau

from visual_fields import ChamberMesh


SCENES = {
    "sp_a4_intro": 48, "sp_a4_tb_polarity": 52, "sp_a4_tb_catch": 53,
    "sp_a4_laser_catapult": 55, "sp_a4_speed_tb_catch": 57, "sp_a4_jump_polarity": 58,
    "sp_a4_finale1": 59, "sp_a4_finale2": 60, "sp_a4_finale3": 61,
}
DARK, STEEL, EDGE = "#303940", "#46515a", "#697780"
CHALK, LAMP, BLUE = "#a9b1ae", "#d3e5df", "#4b9df2"


def loop(m, p, radius, colour, thickness, axis="z"):
    def pt(a):
        x,y,z=p
        if axis=="z":
            return (x+radius*cos(a),y+radius*sin(a),z)
        if axis=="x":
            return (x,y+radius*sin(a),z+radius*cos(a))
        return (x+radius*cos(a),y,z+radius*sin(a))
    for i in range(24):
        m.rod(pt(i*tau/24),pt((i+1)*tau/24),thickness,colour)


def monitor(m, x, y, z, size=1.0):
    m.box([x,y,z],[1.83*size,1.65*size,.38*size],"#252c32")
    m.box([x,y,z+.21*size],[1.51*size,1.36*size,.045*size],"#162229")
    for r,t,c in ((.53,.093,"#6f7d82"),(.42,.071,"#c6d0c4"),(.31,.086,"#7295af"),(.18,.086,"#598bbc"),(.095,.067,"#c4e5fc")):
        loop(m,(x,y,z+.255*size),r*size,c,t*size)
    m.box([x-.43*size,y+.35*size,z+.34*size],[.72*size,.21*size,.08*size],"#999f9a",(.03,0,-.42))
    m.box([x+.43*size,y-.35*size,z+.34*size],[.69*size,.19*size,.08*size],"#9a9f9c",(.03,0,-.42))


def seven_segment(m,x,y,z,char,unit,tint):
    segments = {"a":(0,1.08,.86,.10), "g":(0,0,.86,.10), "d":(0,-1.08,.86,.10),
                "f":(-.47,.55,.10,.94), "e":(-.47,-.55,.10,.94),
                "b":(.47,.55,.10,.94), "c":(.47,-.55,.10,.94),
                "i":(0,0,.11,1.91)}
    for k in {"T":"ai","E":"afged","S":"afgcd","1":"bc","5":"afgcd"}[char]:
        dx,dy,w,h=segments[k]
        m.box([x+dx*unit,y+dy*unit,z],[w*unit,h*unit,.055],tint)


def high_field(level,m,p,opposite):
    x,y,z=p
    direction=1 if opposite>x else -1
    level["relay"]["emitter"]={"mode":"flow","helical":True,"p":[x,y,z],"dir":[direction,0,0]}
    level["relay"].setdefault("appearance",{}).setdefault("palette",{})["flow"]="#478bda"
    for cx in (x-.15*direction,opposite):
        m.box([cx,y,z],[.22,2.32,2.16],DARK)
        for radius,tint,width in ((.91,STEEL,.14),(.71,BLUE,.074),(.55,"#638fb7",.045)):
            loop(m,[cx+.16*direction,y,z],radius,tint,width,"x")
        m.rod([cx,y+1.1,z],[cx,8.7,z],.083,STEEL)


def shell(level,m):
    # Keep puzzle surfaces and colliders. Each new chamber owns its wall finish.
    items=level["items"]
    items[:]=[i for i in items if not i.get("ghost") or i.get("id") or
              any(w in i.get("glb","") for w in ("emitter","switch","turret","tripod"))]
    walls=[i for i in items if "s" in i and i["s"][1]>3 and
           (i["s"][0]<.36 or i["s"][2]<.36) and not i.get("relay_surface")]
    side=[i for i in walls if i["s"][0]<.36]
    if len(side)<2:
        raise ValueError("The reference chamber needs two structural walls")
    x0,x1=min(i["p"][0] for i in side),max(i["p"][0] for i in side)
    z0,z1=min(i["p"][2] for i in walls),max(i["p"][2] for i in walls)
    for i in walls: i["c"]="#394149"
    for i in items:
        if i.get("s") and i["s"][1]==.36: i["c"]="#454c50"
    for x in (x0+.19,x1-.19):
        for j in range(8):
            z=z0+(z1-z0)*(j+.5)/8
            for y in (1.11,3.33,5.55,7.77):
                m.box([x,y,z],[.075,2.18,(z1-z0)/8-.04],
                      ("#434d53","#4a5359","#3a444c")[(int(y)+j)%3])
        for y in (2.18,6.60):
            m.box([x,y,(z0+z1)/2],[.12,.034,z1-z0],"#67757a")
    return x0,x1,z0,z1


def glazing(m,x,y,z,columns):
    for j in range(columns):
        m.box([x+j*.96,y,z],[.89,1.35,.095],"#8babad")
        m.box([x+j*.96,y+.56,z+.06],[.82,.12,.045],"#c6d2cd")
    for dy in (-.78,.78):
        m.box([x+(columns-1)*.48,y+dy,z],[columns*.98,.10,.18],STEEL)


def overhead_drum(m,x,y,z):
    m.rod([x,y-.63,z],[x,y+.94,z],.83,STEEL,16)
    for dy in (-.55,-.31,.45,.87):
        loop(m,[x,y+dy,z],.83,CHALK,.085,"y")
    for dx in (-.85,.85):
        m.rod([x+dx,y+.48,z],[x+dx*1.4,y+2.4,z],.11,DARK)


def illuminated_track(m,a,b):
    m.rod(a,b,.036,"#4c9c9a",5)
    for i in range(15):
        p=[a[k]+(b[k]-a[k])*(i+.5)/15 for k in range(3)]
        m.box(p,[.085,.085,.085],"#89d8cd")


def gantry(level,route,m,num,front):
    original=list(level["start"])
    x,y,z=original
    width=2.2 if num!=59 else 3.0
    rise={59:1.3,60:3.0,61:2.0}[num]
    length={59:7.0,60:10.0,61:11.0}[num]
    end=front+length
    items=level["items"]
    items[:]=[i for i in items if not ("s" in i and i["s"][2]<.37 and
              i["s"][0]>7 and abs(i["p"][2]-front)<.55 and i["s"][1]>2)]
    # The player traverses the suspended deck and descends a stepped approach to the apparatus.
    step_count=int(rise/.10)
    step_depth=.25
    ramp=z+step_count*step_depth
    for j in range(step_count):
        top=y+rise*(j+1)/step_count
        items.append({"p":[x,top-.21,z+(j+.50)*step_depth],"s":[width,.42,step_depth+.01],"c":"#53585a"})
    items.append({"p":[x,y+rise-.18,(end+1+ramp)/2],"s":[width,.36,end+1-ramp],"c":"#596164"})
    for dx in (-width*.46,width*.46):
        m.box([x+dx,rise+.63,(end+ramp)/2],[.072,.074,end-ramp],"#8a9090")
        for j in range(6):
            pz=ramp+(end-ramp)*j/5
            m.rod([x+dx,rise-.16,pz],[x+dx,rise+.66,pz],.043,STEEL)
    for j in range(int((end-ramp)/.25)):
        m.box([x,rise+.005,ramp+(j+.5)*.25],[width-.15,.019,.035],"#32383b")
    level["start"]=[x,y+rise,end-.35]
    level["relay"]["pitch"]={59:10,60:-9,61:-6}[num]
    steps=[{"walk":[x,y+rise,ramp+.22]},{"walk":original}]
    for sequence in (level["relay"]["guide"],route["actions"]):
        sequence[1:1]=steps
    # The pressure gallery and trap shaft continue below the catwalk.
    for xx in (x-4.75,x+4.75):
        for j in range(6):
            zz=z+(end-z)*(j+.5)/6
            m.box([xx,1.4,zz],[.25,13.8,(end-z)/6-.045],"#30373b")
            m.box([xx*.998,5.85,zz],[.36,.15,(end-z)/6-.08],STEEL)
            for mark in (-3.52,-.46,2.53):
                m.box([xx,mark,zz],[.27,.078,(end-z)/6-.035],"#51585a")
    m.box([x,-5.55,(end+z)/2],[10,.30,end-z],"#283139")
    if num==59:
        trap = ChamberMesh()
        overhead_drum(trap,0,0,0)
        item = trap.export("suspended_trap_head")
        item.update(id="suspended-trap",p=[x,rise+4.05,ramp+.75])
        items.append(item)
        for i in range(6):
            a=i*tau/6
            m.rod([x+.48*cos(a),rise+4.50,ramp+.75+.48*sin(a)],
                  [x+.82*cos(a),9.3,ramp+.75+.82*sin(a)],.067,STEEL)
        level.setdefault("triggers",[]).append({"id":"trap-lowers-over-walkway",
            "when":{"enter":[x,y+rise,ramp+.48],"r":1.13},
            "do":[{"move":"suspended-trap","by":[0,-1.24,0],"over":.53}],"bot":False})
        route["required_events"].append(["trigger","trap-lowers-over-walkway"])
        for dx in (-2.6,2.6):
            m.rod([x+dx,9,end-.35],[x+.25*dx,rise+4.2,ramp+.75],.22,STEEL)
        monitor(m,x+1.45,rise+1.9,z-2,.56)
    elif num==60:
        for zoff in (1.1,4.9):
            m.box([x-2.6,1.55,front+zoff],[1.44,9.6,.79],"#5f6453")
            m.box([x+2.7,3.7,front+zoff],[1.52,6.5,.60],"#657478")
            for j in range(7):
                m.box([x-2.62,.4+j*.65,front+zoff+.47],[1.64,.23,.44],"#847b65")
        for j in range(16):
            m.rod([x+2.03,-4.8,front+1+j*.35],[x+2.03,7.6,front+1+j*.35],.023,EDGE,4)
        for h in range(8):
            m.rod([x+2.05,h*.67-.4,front+.8],[x+2.05,h*.67-.4,front+6.75],.029,EDGE,4)
        for zz in (front+1.25,front+4.65):
            m.rod([x+2.08,-1,zz],[x+2.08,5.8,zz+2.05],.064,STEEL)
            m.box([x-2.58,3.95,zz+.51],[1.52,.11,.047],"#b69c68")
        m.box([x+1.7,3.8,front-1.0],[2.28,5.95,.22],"#6c7a7e")
        m.box([x+1.67,4.8,front-.86],[1.10,1.93,.08],"#a1b5b7")
        m.box([x+2.8,6.3,front+2],[1.8,.18,.73],LAMP)
    else:
        for dx,dy,r,c in ((-2.4,3.7,.30,"#82743d"),(2.47,1.3,.48,"#a56343")):
            m.rod([x+dx,rise+dy,end],[x+dx,rise+dy,z-2],r,c,12)
            for j in range(6):
                loop(m,[x+dx,rise+dy,z+j*(end-z)/6],r+.04,STEEL,.073)
            for j in range(9):
                a,b=j*tau/36,(j+1)*tau/36
                m.rod([x+dx,rise+dy-1.25+1.25*cos(a),z-2-1.25*sin(a)],
                      [x+dx,rise+dy-1.25+1.25*cos(b),z-2-1.25*sin(b)],r,c,12)
            m.rod([x+dx,rise+dy-1.25,z-3.25],[x+dx,-4.7,z-3.25],r,c,12)
        for j in range(6):
            m.box([x-.74,rise+.024,ramp+.4+j*.69],[.41,.012,.40],"#a5b7ac")
        monitor(m,x+2.4,rise+2,front-.15,.48)


def dress_late(stage, level,route):
    n=SCENES.get(stage)
    if n is None: return
    m=ChamberMesh(luminous={LAMP,BLUE,"#e7d7b3","#c4e5fc","#89d8cd","#c6d2cd"})
    x0,x1,back,front=shell(level,m)
    level.update(ambient="#aab8c4",sky="#313e49",fog=.30,fog_range=[7,34])
    if n==48:
        m.box([-.6,3.9,-5.15],[8.65,3.50,.25],"#29343a")
        for k,ch in enumerate("TEST"):
            seven_segment(m,-3.55+k*1.94,3.86,-4.98,ch,1.02,"#e7d7b3")
        monitor(m,2.63,5.62,-3.58,1.23)
        m.rod([2.63,6.6,-3.62],[3.32,8.75,-3.62],.18,STEEL)
        illuminated_track(m,[4.2,.25,-6],[4.2,5,-6])
    elif n in (52,53,58):
        yy={52:4.75,53:5.65,58:4.55}[n]
        zz={52:-4.0,53:-3.7,58:-2.3}[n]
        high_field(level,m,[x1-.53,yy,zz],x0+.3)
        glazing(m,x0+1.05,3.02,back+.37,3)
        if n==52:
            overhead_drum(m,2.8,5.46,-1.18)
            monitor(m,x1-.98,4.41,.85,.68)
        elif n==53:
            # View through an overhung utility loop toward the far funnel and exposed pit.
            for i in range(18):
                a=i*tau/30
                b=(i+1)*tau/30
                m.rod([.8+4.95*cos(a),6.45+1.45*sin(a),2.45],
                      [.8+4.95*cos(b),6.45+1.45*sin(b),2.45],.24,STEEL,10)
            for j in range(3):
                m.box([x0+1.25,-1.65,-.4-j*1.5],[1.3,3.5,.98],"#444f54")
            level["relay"]["pitch"]=5
        else:
            glazing(m,1.7,5.6,back+.41,4)
            for j in range(13):
                m.box([-2.38,.012,7-j*.39],[3.55,.025,.05],"#586265")
            illuminated_track(m,[3.0,.33,-3.83],[3.0,4.65,-3.83])
    elif n==55:
        for j in range(6):
            m.box([1.5,1.04+j*1.44,-4.2],[2.45,1.38,.81],
                  ("#414b50","#596367","#4b5559")[j%3])
        loop(m,[1.53,5.65,-3.73],.49,"#b0c2c3",.075)
        for xx in (-2.98,4.4):
            m.rod([xx-.9,6.05,-1],[xx-.9,7.95,-1],.36,STEEL,12)
            glazing(m,xx,4.0,-7.4,2)
        illuminated_track(m,[1.5,.33,-3.73],[1.5,5.2,-3.73])
        level["relay"]["pitch"]=7
    elif n==57:
        m.box([3.55,3.45,-4.1],[3.05,7.15,.54],"#343c42")
        monitor(m,3.55,4.91,-3.65,.91)
        m.box([3.55,2.17,-3.72],[1.55,2.35,.085],"#d6d6cb")
        for x,ch in ((3.20,"1"),(3.86,"5")):
            seven_segment(m,x,2.17,-3.65,ch,.47,"#252a2d")
        glazing(m,-3.38,3.43,-7.15,3)
        illuminated_track(m,[-1.1,.08,-3.1],[-1.1,5.8,-3.1])
        level["relay"]["yaw"]=-8
        level["relay"]["pitch"]=5
    else:
        gantry(level,route,m,n,front)
        level.update(ambient="#788b95",sky="#202d35")
    level["items"].append(m.export(stage+"_structure"))
