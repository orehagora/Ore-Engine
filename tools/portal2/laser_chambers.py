"""Compound Portal 2 tests. Each authored map keeps its devices in one physical room."""

from copy import deepcopy
from math import ceil


def walk(x,y,z): return {"walk":[x,y,z]}
def use(p): return {"use":True,"aim":p}
def fire(channel,p): return {"shoot":channel,"aim":p}
def look(p,t=.22): return {"aim":p,"wait":t}
def deck(x0,x1,z0,z1,y=0): return ((x0+x1)/2,y-.19,(z0+z1)/2,x1-x0,.38,z1-z0)


class TestChamber:
    def __init__(self,row,hint,asset,goal=None,platforms=None):
        self.row,self.asset,self.hint=row,asset,hint
        self.start=[0,0,6.4]
        self.goal=goal or [5.3,0,-8.55]
        self.items=[]
        self.relay={"projector":True,"projector_channels":2,"kill_y":-3.75,"name":row["map"],
                    "hint":hint,"required_flags":[]}
        self.actions=[{"wait":.3}]
        self.events=[]
        self.rules=[]
        for p in platforms or [deck(-7.4,7.4,-10,8.2)]:
            self.box(p[:3],p[3:],"#777b77")
        self.box([0,-5.1,-.8],[15.5,.40,19.2],"#313d40")
        for side in (-1,1):
            self.box([side*7.64,2.7,-.9],[.34,10.7,18.9],"#4a5559")
            for i in range(8):
                for j in range(3):
                    self.box([side*7.45,.94+j*1.91,-9+i*2.3],[.045,1.86,2.25],
                             ("#727a7c","#424e53","#b4b9b1","#939a99")[(i//3+j)%4],False)
        self.box([0,2.6,-10.35],[15.5,10.9,.29],"#515c61")
        self.box([0,7,-.85],[15.7,.20,19.3],"#3b474b",False)
        for z in (-8.3,-2.35,4.25):
            self.box([0,6.82,z],[15.3,.22,.20],"#505b5e",False)
            self.box([-2.25,6.62,z],[3.7,.06,.12],"#d5e2dc",False,glow=1)
        self.opt={"emitters":[],"objects":[],"sensors":[]}

    def box(self,p,s,c,solid=True,**extra):
        self.items.append({"p":list(p),"s":list(s),"c":c,**({} if solid else {"ghost":1}),**extra})
    def prop(self,name,p,scale=1,yaw=0,solid=False):
        self.items.append({"glb":self.asset(name),"p":p,"scale":scale,"yaw":yaw,"ghost":1,**({"solid":1} if solid else {})})
    def glass(self,x,z,w,h=3.4):
        for px in (x-w*.5,x,x+w*.5): self.box([px,h/2,z],[.055,h,.06],"#87979a",False)
        for y in (.05,h*.52,h): self.box([x,y,z],[w,.05,.06],"#99afb2",False)
    def surface(self,name,p,normal):
        s=[.19,2.72,2.15] if normal[0] else [2.17,.17,3.05] if normal[1] else [2.17,2.72,.19]
        self.items.append({"relay_surface":name,"p":p,"s":s,"relay_normal":normal,"c":"#c1c6be"})
        return [p[i]+s[i]*.5*normal[i] for i in range(3)]
    def ray(self,p,d,plate=False):
        self.opt["emitters"].append({"p":p,"dir":d,**({"need_plate":True} if plate else {})})
        self.prop("red_beam_emitter",[p[0],p[1]-.20,p[2]],.68)
    def sensor(self,id,p,r=.25):
        self.opt["sensors"].append({"id":id,"p":p,"radius":r})
        self.prop("twin_lens_module",[p[0],p[1]-.18,p[2]-.17],.58)
    def cube(self,p):
        self.relay["cube"]={"p":p,"model":self.asset("blue_core_cube"),"model_scale":.74}
    def plate(self,p,weight=True):
        self.relay["plate"]={"p":p,"model":self.asset("deck_switch_blue"),"ballast_only":weight}
    def optic(self,id,p,d,stand):
        self.opt["objects"].append({"id":id,"p":p,"out":d,"sockets":[stand],
                                   "model":self.asset("jade_refractor"),"model_scale":.80})
        self.box([stand[0],stand[1]-.31,stand[2]],[.87,.02,.87],"#42555b",False)
    def sentry(self,id,p,face,portable=True):
        self.opt["objects"].append({"id":id,"role":"sentry","p":p,"facing":face,"range":4.2,
                                    "portable":portable,"model":self.asset("chalk_tripod"),"model_scale":1.13})
        self.relay["required_flags"].append("disabled_"+id)
    def pick(self,p,ox=0,oz=1.38,y=0):
        self.actions.extend([walk(p[0]+ox,y,p[2]+oz),use(p),{"wait":.14}])
    def place(self,p,ox=0,oz=1.34,y=0):
        self.actions.extend([walk(p[0]+ox,y,p[2]+oz),use(p),{"wait":.48}])
    def finish(self,last=True):
        from optical_architecture import cladding
        cladding(self)
        if any(self.opt.values()):
            self.relay["optics"]={k:v for k,v in self.opt.items() if v}
            if self.opt["sensors"]: self.relay["required_flags"].append("optics_aligned")
        if last:
            x,y,z=self.goal
            self.relay["door"]={"p":[x,y+1.21,z+1.04],"s":[2.42,2.42,.2]}
            self.relay["latch_door"]=True
            self.relay["require_exit_field"]=True
            self.relay["zones"]=[{"mode":"scrub","exit_field":True,"p":[x,y+1.0,z+.46],"s":[2.48,2.40,.65]}]
            # Crossing the field clears placed portals. Let the authorized exit
            # stay open after authorization and let a live optical route be scrubbed.
            if "optics_aligned" in self.relay["required_flags"]:
                self.relay["required_flags"].remove("optics_aligned")
        self.actions.append({"walk":self.goal})
        self.relay["guide"]=deepcopy(self.actions)
        level={"items":self.items,"start":self.start,"goal":self.goal,"goal_reach":.47,
               "sky":"#38464d","ambient":"#acb2ad","sun":[-47,-29],"relay":self.relay}
        if self.rules:level["triggers"]=self.rules
        id=self.row["map_id"]
        return ({"section":id,"source_map":id,"title":self.row["map"],"chapter":self.row["chapter_or_course"],
                 "objective":self.hint,"level":level},
                {"section":id,"actions":self.actions,"ordered_events":self.events,
                 "required_events":[["relay","exit_field_crossed"]] if last else [],"goal":self.goal})


def laser_intro(row,hint,asset):
    c=TestChamber(row,hint,asset,goal=[1.65,2.6,-3.75],
                  platforms=[deck(-7.4,7.4,2.35,8.2),deck(-7.4,-2.9,-8.5,2.36),
                             deck(-2.3,3.10,-6.7,-.28,2.6),deck(-7.4,7.4,-10,2.35,-1.25)])
    c.start=[-2.86,0,5.70]
    inp=c.surface("floor_catch",[-4.80,.03,-.2],[0,1,0])
    out=c.surface("receiver_ceiling",[3.88,5.65,-2.69],[0,-1,0])
    c.ray([-4.80,5.6,-.2],[0,-1,0])
    c.ray([4.44,5.78,.88],[0,-1,0])
    c.sensor("lift", [3.88,-.92,-2.69])
    c.glass(-3.95,-6.95,4.7)
    c.relay.update(scaffold={"p":[.0,-.15,1.1],"s":[3.3,.30,2.65],"to":[0,2.45,1.1],"speed":1.40},
                   required_flags=["scaffold_rode"])
    c.actions.extend([walk(0,0,1.0),fire(0,inp),fire(1,out),{"wait":2.38},walk(0,2.6,-.9),
                      walk(1.65,2.6,-2.29)])
    c.events=[["relay","scaffold_boarded"],["portal_blue","floor_catch"],["portal_orange","receiver_ceiling"],
              ["sensor_on","lift"],["relay","scaffold_rode"]]
    return c.finish()


def dual(row,hint,asset):
    c=TestChamber(row,hint,asset,platforms=[deck(-7.4,7.4,-9.9,8.2),deck(1.78,7.4,-1.28,6.83,2.05)])
    c.start=[4.61,2.05,5.04]
    f=c.surface("upper_wall",[-6.8,3.60,-2.20],[1,0,0])
    o=c.surface("up_to_ceiling",[3.44,2.076,.94],[0,1,0])
    c.ray([6.70,3.60,-2.20],[-1,0,0]);c.sensor("ceiling",[3.44,5.85,.94])
    c.ray([6.7,.33,-1.75],[-1,0,0]);c.sensor("lower",[-1,.33,-6.8])
    p=[-2.72,.33,2.62];s=[-1,.33,-1.75]
    c.optic("prism",p,[0,0,-1],s)
    for j in range(9):
        height=(j+1)*.205
        c.box([-1.62+j*.40,height/2,4.36],[.405,height,3.95],"#a6aba2")
    c.actions.extend([fire(0,f),fire(1,o),walk(2.31,2.05,4.75),walk(-2.28,0,4.75)])
    c.pick(p);c.place(s)
    c.events=[["sensor_on","ceiling"],["prop_picked","prism"],["prop_dropped","prism"],
              ["sensor_on","lower"],["optics","aligned"]]
    return c.finish()


def relays(row,hint,asset):
    c=TestChamber(row,hint,asset)
    c.start=[-6.12,0,1.92]
    a=c.surface("end_of_relays",[-1,1.22,-7.2],[0,0,1])
    b=c.surface("last_relay_lane",[4.2,1.22,-6.7],[0,0,1])
    s=[-1,.33,-1.45];p=[-5.25,.33,-.62]
    c.optic("prism",p,[0,0,-1],s);c.ray([-6.9,.33,-1.45],[1,0,0])
    for id,pos in [("near",[-1,.33,-3.12]),("middle",[-1,.33,-5.24]),("far",[4.2,.33,-2.6])]:
        c.sensor(id,pos)
        c.box([pos[0],.03,pos[2]],[1.08,.06,1.03],"#404e51",False)
    c.pick(p);c.place(s);c.actions.extend([walk(1.1,0,.55),fire(0,a),fire(1,b)])
    c.events=[["prop_dropped","prism"],["sensor_on","near"],["sensor_on","middle"],["portal_blue","end_of_relays"],
              ["portal_orange","last_relay_lane"],["sensor_on","far"],["optics","aligned"]]
    return c.finish()


def triple(row,hint,asset):
    c=TestChamber(row,hint,asset)
    a=c.surface("common_intake",[0,1.07,-5.76],[0,0,1])
    b=c.surface("bank_output",[4.31,1.07,-5.94],[0,0,1])
    c.box([2.07,2.01,-4.3],[.48,4.02,3.09],"#394349")
    c.ray([0,6.1,3.45],[0,-1,0])
    c.opt["objects"].append({"id":"ceiling_turn","p":[0,1.31,3.45],"out":[0,0,-1],
                             "portable":False,"model":asset("twin_lens_module"),"model_scale":.53})
    c.ray([-6.8,.33,-2.12],[1,0,0]);c.ray([6.7,.33,.8],[-1,0,0])
    l=[-3.3,.33,2.33];r=[3.45,.33,3.3]
    sl=[-.52,.33,-2.12];sr=[.52,.33,.8]
    c.optic("left_prism",l,[0,0,-1],sl);c.optic("right_prism",r,[0,0,-1],sr)
    for id,p in [("upper",[4.31,1.31,-2.44]),("left",[3.79,.33,-2.44]),("right",[4.83,.33,-2.44])]:
        c.sensor(id,p,.19)
    c.pick(l);c.place(sl);c.pick(r);c.place(sr)
    c.actions.extend([walk(0,0,3.61),fire(0,a),fire(1,b),walk(6.45,0,-1.5),
                      walk(6.45,0,-7.32),walk(5.3,0,-7.39)])
    c.events=[["prop_dropped","left_prism"],["prop_dropped","right_prism"],["portal_blue","common_intake"],
              ["portal_orange","bank_output"],["optics","aligned"]]
    return c.finish()


def over_goo(row,hint,asset):
    c=TestChamber(row,hint,asset,goal=[4.28,0,-8.40],
                  platforms=[deck(-7.4,7.4,3.72,8.2),deck(-7.4,7.4,-10,-5.54),
                             deck(-7.4,7.4,-5.56,3.73,-4.55)])
    c.start=[-2.72,0,6.54]
    a=c.surface("beam_catch",[-6.32,1.26,4.28],[0,0,-1])
    b=c.surface("scaffold_lane",[1.72,1.26,-8.24],[0,0,1])
    c.ray([-6.32,1.26,-7.88],[0,0,1]);c.sensor("motor",[1.72,1.26,5.42])
    c.relay["appearance"]={"palette":{"launcher":"#70d8dc","plate_base":"#495455","door_body":"#3a4646"}}
    c.relay["scaffold"]={"p":[1.72,-.14,2.66],"s":[3.35,.28,2.83],"to":[1.72,-.14,-4.30],"speed":1.16}
    c.relay["required_flags"]+=["scaffold_stopped","scaffold_restarted","scaffold_rode"]
    cp=[3.55,.34,4.94];pl=[3.91,.035,-6.12]
    c.cube(cp);c.plate(pl);c.glass(-2.93,-7.85,5.8)
    c.pick(cp)
    c.actions.extend([walk(1.72,0,2.62),fire(0,a),fire(1,b),look([5.8,1.49,2.62],.72),
                      look([1.72,1.30,-8.0],.46),look([6.3,1.52,-1.9],6.38)])
    c.place([pl[0],.35,pl[2]],ox=-1.32,oz=.1)
    c.actions.extend([walk(3.82,0,-7.0),walk(4.28,0,-7.08)])
    c.events=[["relay","ballast"],["relay","scaffold_boarded"],["relay","scaffold_stopped"],
              ["relay","scaffold_restarted"],["relay","scaffold_rode"],["relay","plate_loaded"]]
    return c.finish()


def sentry_intro(row,hint,asset):
    c=TestChamber(row,hint,asset)
    manual=[-3.45,.33,2.33];ported=[2.54,.49,-1.84];target=[4.02,.32,-3.82]
    c.sentry("first",manual,[-1,0,0])
    c.sentry("second",ported,[1,0,0])
    c.sentry("guard",target,[1,0,0],False)
    under=c.surface("under_sentry",[2.54,.045,-1.84],[0,1,0])
    ceiling=c.surface("over_guard",[4.02,4.6,-4.74],[0,-1,0])
    load=c.surface("cube_drop",[-2.65,.045,-2.44],[0,1,0])
    cp=[-4.53,.34,-.03];pl=[1.13,.035,-6.36]
    c.cube(cp);c.plate(pl);c.glass(-4.75,.8,3.4);c.glass(.0,-3.96,3)
    c.pick(manual,ox=.95,oz=.98);c.actions.extend([look([-1,.4,2.45]),use([-1,.4,2.45]),fire(1,ceiling),
                                                     fire(0,under),{"wait":.46}])
    c.pick(cp);c.actions.extend([walk(-2.65,0,-.73),fire(0,load),
                               look([-2.65,.20,-2.45]),use([-2.65,.20,-2.45]),{"wait":1.65}])
    c.actions.extend([walk(.65,0,-4.18),walk(2.92,0,-4.20),use([4.02,.33,-3.82]),{"wait":.18}])
    c.place([pl[0],.35,pl[2]],ox=1.11,oz=.75);c.actions.append(walk(5.3,0,-6.82))
    c.events=[["sentry_tipped","first"],["sentry_portaled","second"],["relay","ballast_crossing"],
              ["sentry_crushed","guard"],["relay","plate_loaded"]]
    return c.finish()


def versus(row,hint,asset):
    c=TestChamber(row,hint,asset)
    a=c.surface("switch_beam",[-6.35,.99,1.12],[1,0,0])
    b=c.surface("sentry_corridor",[1.94,.99,-7.72],[0,0,1])
    c.ray([6.62,.39,1.12],[-1,0,0],plate=True)
    c.sentry("hall_front",[1.94,.37,-5.35],[1,0,0],False)
    c.sentry("hall_rear",[1.94,.37,-3.33],[1,0,0],False)
    c.sentry("glass_guard",[3.96,.35,-.55],[1,0,0],False)
    p=[-3.22,.33,3.65];socket=[1.94,.33,-.55]
    c.optic("prism",p,[1,0,0],socket);c.sensor("behind_glass",[5.9,.33,-.55],.23)
    weight=[-2.83,.34,5.32];plate=[-.70,.035,2.44];c.cube(weight);c.plate(plate,False)
    c.glass(3.95,-1.5,4.3);c.glass(-3.9,-4.3,2.55)
    c.actions.extend([fire(0,a),fire(1,b),walk(plate[0],0,plate[2]),{"wait":.26}])
    c.pick(weight);c.place([plate[0],.35,plate[2]]);c.pick(p);c.place(socket)
    c.actions.extend([walk(5.35,0,-2.4),walk(5.35,0,-7.04)])
    c.events=[["sentry_burned","hall_front"],["sentry_burned","hall_rear"],["relay","plate_loaded"],
              ["prop_dropped","prism"],["sentry_burned","glass_guard"],["sensor_on","behind_glass"]]
    return c.finish()


def bridge_gap(row,hint,asset):
    c=TestChamber(row,hint,asset,goal=[3.80,.05,-8.35],
          platforms=[deck(-7.4,7.4,3.82,8.3,2.05),deck(-7.4,7.4,-9.84,-4.24,.05),
                     deck(-7.4,7.4,-4.24,3.82,-4.50)])
    c.start=[-2.8,2.05,6.15]
    feed=c.surface("bridge_source",[6.47,2.05,1.96],[-1,0,0])
    high=c.surface("under_dropper",[-2.86,2.05,-6.92],[0,0,1])
    low=c.surface("lower_walk",[-2.86,.05,-5.44],[0,0,1]);low[1]+=.73
    c.relay["emitter"]={"mode":"bridge","p":[-6.92,2.05,1.96],"dir":[1,0,0]}
    c.relay["projector_through_bridge"]=True
    c.relay["bridge_observations"]=[{"surface":"under_dropper","id":"upper_crossing","body":"player","z_range":[-2,3.4]},
                                      {"surface":"lower_walk","id":"lower_crossing","body":"carried","z_range":[-3,3.4]}]
    c.relay["required_flags"]+=["upper_crossing","lower_crossing"]
    c.cube([3.6,.34,-7.11]);c.plate([1.32,.085,-5.74])
    cp=[-2.86,2.37,.40];switch=[-.7,3.18,4.68]
    c.relay["control"]={"p":switch,"launch_cube":{"p":[cp[0],4.4,cp[2]],"velocity":[0,0,0]}}
    c.prop("switch_post_blue",[-.7,2.05,4.68],solid=True);c.prop("open_instrument_housing",[-2.86,4.60,.4],1.3)
    c.actions.extend([fire(0,feed),fire(1,high),walk(-.7,2.05,5.91),use(switch),{"wait":.75},
                      walk(-2.86,2.05,3.7),walk(-2.86,2.05,1.73),use(cp),fire(1,low),{"wait":1.02},
                      walk(-2.86,.05,-4.48),walk(-1.21,.05,-4.51)])
    c.place([1.32,.405,-5.74],ox=-1.35,oz=.2,y=.05);c.actions.append(walk(3.8,.05,-6.90))
    c.events=[["relay","bridge"],["relay","cube_launched"],["bridge_support","upper_crossing"],
              ["relay","ballast"],["portal_orange","lower_walk"],["bridge_support","lower_crossing"],["relay","plate_loaded"]]
    return c.finish()


def pull_rug(row,hint,asset):
    c=TestChamber(row,hint,asset,goal=[2.35,2.75,-7.45],
          platforms=[deck(-7.4,7.4,-9.9,8.2),deck(.60,4.0,-9.45,-4.10,2.75)])
    c.start=[-3.85,0,7.53]
    feed=c.surface("bridge_feed",[6.62,2.35,-2.53],[-1,0,0])
    catch=c.surface("weight_shelf",[-2.54,2.35,-3.75],[0,0,1])
    away=c.surface("release_wall",[4.96,2.35,-4.32],[0,0,1])
    c.relay["emitter"]={"mode":"bridge","p":[-6.52,2.35,-2.53],"dir":[1,0,0]}
    c.relay["projector_through_bridge"]=True
    c.relay["bridge_observations"]=[{"surface":"weight_shelf","id":"cube_supported","body":"cube"}]
    c.relay["required_flags"]+=["cube_supported","scaffold_rode"]
    c.relay["scaffold"]={"p":[2.35,-.15,-2.65],"s":[3.35,.30,3.12],"to":[2.35,2.60,-2.65],
                         "enabled_by":"receiver_and_plate","speed":1.65}
    c.ray([-6.86,2.66,.65],[1,0,0]);c.sensor("lift_beam",[5.88,2.66,.65])
    c.cube([-5.9,.34,4.2]);c.plate([-2.54,.035,.65]);sw=[-.1,1.13,3.88]
    c.relay["control"]={"p":sw,"launch_cube":{"p":[-2.54,4.30,.65],"velocity":[0,0,0]}}
    c.prop("switch_post_blue",[-.1,0,3.88],solid=True);c.prop("open_instrument_housing",[-2.54,4.68,.65],1.32)
    c.actions.extend([fire(0,feed),fire(1,catch),walk(-.1,0,5.18),use(sw),{"wait":1.08},
                      walk(2.35,0,-2.58),fire(1,away),{"wait":2.72},walk(2.35,2.75,-5.32)])
    c.events=[["sensor_on","lift_beam"],["bridge_support","cube_supported"],["relay","scaffold_boarded"],
              ["portal_orange","release_wall"],["relay","plate_loaded"],["relay","scaffold_rode"]]
    return c.finish()


def ricochet(row,hint,asset):
    c=TestChamber(row,hint,asset,goal=[4.65,1.28,-8.30],
        platforms=[deck(-7.4,7.4,1.52,8.2),deck(-7.4,7.4,-9.9,-3.15,1.28),
                   deck(-7.4,7.4,-3.15,1.52,-4.6)])
    cp=[-3.15,.33,5.63]; hold=[3.55,.035,4.05];stand=[.65,.32,4.05]
    prism=[-.42,1.60,-6.82];pl=[4.08,1.315,-6.32]
    c.cube(cp);c.plate(pl);c.relay["flow_load"]={"p":hold}
    c.ray([-6.75,.36,4.05],[1,0,0]);c.opt["emitters"][0]["record_blockage"]="weight_blocked"
    c.optic("reflector",prism,[0,.34,-1],stand);c.sensor("upper_receiver",[.65,2.02,-.95],.29)
    c.relay["launch"]={"id":"outbound","p":[-2.65,0,2.72],"velocity":[0,9,-6.12],"target":[-2.65,1.28,-5.42],
                       "flight_time":1.33,"landmark":"reflector_ledge","required_flags":["weight_blocked"]}
    c.relay["return_launch"]={"id":"inbound","p":[2.82,1.28,-4.15],"velocity":[0,8,5.47],"target":[2.82,0,3.02],
                             "flight_time":1.31,"landmark":"beam_ledge","required_flags":["landed_reflector_ledge"]}
    c.relay["required_flags"]+=["landed_reflector_ledge","landed_beam_ledge","launch_with_cube"]
    c.glass(2.34,-7.45,3.25)
    c.pick(cp);c.place([hold[0],.35,hold[2]])
    def flight(x,y,z):
        direction=-1 if z>0 else 1
        c.actions.extend([walk(x,y,z-direction*1.53),
                          {"drive":[0,0,direction],"seconds":.43},{"wait":1.55}])
    flight(-2.65,0,2.72)
    c.pick(prism,y=1.28)
    flight(2.82,1.28,-4.15)
    c.place(stand);c.pick([hold[0],.33,hold[2]])
    flight(-2.65,0,2.72)
    c.place([pl[0],1.60,pl[2]],ox=-1.27,oz=.2,y=1.28);c.actions.append(walk(4.65,1.28,-7.08))
    c.events=[["beam_blocked","weight_blocked"],["launch_landed","reflector_ledge"],["prop_picked","reflector"],
              ["launch_landed","beam_ledge"],["prop_dropped","reflector"],["sensor_on","upper_receiver"],
              ["relay","launch_with_cube"],["launch_landed","reflector_ledge"],["relay","plate_loaded"]]
    return c.finish()


def jailbreak(row,hint,asset):
    c=TestChamber(row,hint,asset,goal=[4.55,-1.75,-8.4],
          platforms=[deck(-7.4,7.4,3.85,8.2,2.40),deck(-4.67,.25,-2.68,3.85,.05),
                     deck(-4.56,5.60,-8.20,-6.48,-1.75),deck(3.2,6.25,-9.83,-7.5,-1.75),
                     deck(-7.4,7.4,-9.9,3.85,-4.55)])
    c.start=[-2.55,2.40,6.52]
    source=c.surface("lab_emitter",[1.35,2.40,-8.96],[0,0,1])
    high=c.surface("dropper_bridge",[-2.83,2.40,-9.32],[0,0,1])
    low=c.surface("service_bridge",[-2.83,.05,-9.91],[0,0,1])
    c.box([-2.83,-1.26,-8.05],[3.13,.98,.17],"#766e60")
    sw=[-2.80,3.45,.42];c.cube([-6.45,.34,-7.42])
    c.relay["control"]={"p":sw,"launch_cube":{"p":[-2.83,4.65,-.78],"velocity":[0,0,0]}}
    c.relay["emitter"]={"p":[1.35,2.40,7.62],"dir":[0,0,-1],"mode":"bridge",
                        "power_cuts":[{"off":"first_outage","restore":"service_supply"},{"off":"second_outage"}]}
    c.relay["projector_through_bridge"]=True
    c.relay["bridge_observations"]=[{"surface":"dropper_bridge","id":"first_span","z_range":[-.60,2.90]},
                                    {"surface":"service_bridge","id":"escape_span","z_range":[-6.7,-3.2]}]
    c.relay["required_flags"]+=["first_span","first_outage","service_supply","escape_span","second_outage"]
    c.rules.extend([{"id":"lost-lab-supply","once":False,"when":[{"flag":"first_span"},{"event":"relay","what":"cube_launched"}],
                     "do":[{"set":"first_outage"}]},
                    {"id":"cut-escape-span","once":False,"when":[{"flag":"escape_span"},{"enter":[-2.83,0,-7.11],"size":[1.4,1.5,1.32]}],
                     "do":[{"set":"second_outage"}]}])
    panel=[-1.43,1.1,-1.66]
    c.relay["chamber_switches"]=[{"id":"service_supply","p":panel,"required_flags":["first_outage"]}]
    for x in (-4.7,.30):
        for z in (-2.38,-.13,2.55):c.box([x,.92,z],[.07,1.7,.07],"#806748",False)
        c.box([x,1.75,.45],[.08,.07,6.35],"#9a8050",False)
    c.prop("switch_post_blue",[-2.8,2.40,.42]);c.prop("open_instrument_housing",[-2.83,4.89,-.78])  # post ghost: in the first shot line
    c.prop("switch_post_blue",[-1.43,.05,-1.66],solid=True)
    c.actions.extend([fire(0,source),fire(1,high),walk(-2.83,2.40,2.45),walk(-2.83,2.40,1.40),use(sw),{"wait":1.10},
                      walk(-1.43,.05,-.36),use(panel),fire(1,low),walk(-2.83,.05,-2.05),walk(-2.83,.05,-4.25),
                      {"walk":[-2.83,.05,-6.59],"moving":True,"tolerance":.72},{"wait":.95},
                      walk(-2.83,-1.75,-7.38),walk(4.55,-1.75,-7.56)])
    c.events=[["bridge_support","first_span"],["relay","cube_launched"],["flag","first_outage"],
              ["interact","service_supply"],["bridge_support","escape_span"],["flag","second_outage"]]
    return c.finish(False)


BUILDERS={"sp_a2_laser_intro":laser_intro,"sp_a2_dual_lasers":dual,"sp_a2_laser_relays":relays,
          "sp_a2_triple_laser":triple,"sp_a2_laser_over_goo":over_goo,"sp_a2_turret_intro":sentry_intro,
          "sp_a2_laser_vs_turret":versus,"sp_a2_bridge_the_gap":bridge_gap,"sp_a2_pull_the_rug":pull_rug,
          "sp_a2_ricochet":ricochet,"sp_a2_bts1":jailbreak}
