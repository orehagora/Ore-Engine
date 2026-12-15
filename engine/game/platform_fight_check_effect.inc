struct effect_tick {
  int tick=0, frame=0, variant=0;
  Action action=Action::Neutral;
  Fighter caster, foe;
  std::vector<Object> born;
};
static std::vector<effect_tick> effect_trace(State& s,int ticks,const std::array<Input,8>& held=std::array<Input,8>{}) {
  std::vector<effect_tick> trace;
  for(int t=1;t<=ticks;t++) {
    const auto count=s.objects.size();
    s.step(held);
    effect_tick k;
    k.tick=t;
    k.frame=s.fighters[0].frame;
    k.action=s.fighters[0].action;
    k.variant=s.fighters[0].variant;
    k.caster=s.fighters[0];
    k.foe=s.fighters[1];
    for(size_t j=count;j<s.objects.size();j++) k.born.push_back(s.objects[j]);
    trace.push_back(std::move(k));
  }
  return trace;
}
static int effect_first(const std::vector<effect_tick>& trace,const std::function<bool(const effect_tick&)>& yes) {
  for(int k=0;k<int(trace.size());k++) if(yes(trace[k])) return k;
  return -1;
}
static bool effect_struck(const Fighter& foe) {
  return foe.percent>0 || foe.stun>0 || glm::length(foe.launch)>0;
}
static int effect_hit(const std::vector<effect_tick>& trace) {
  return effect_first(trace,[](const effect_tick& k){return effect_struck(k.foe);});
}
static int effect_spawn(const std::vector<effect_tick>& trace) {
  return effect_first(trace,[](const effect_tick& k){return !k.born.empty();});
}
static int effect_a_at(const std::vector<effect_tick>& t,int frame){
  return effect_first(t,[frame](const effect_tick& k){return k.action==Action::Special && k.frame==frame;});
}
static bool effect_a_near(float a,float b,float tolerance=.01f){return std::abs(a-b)<tolerance;}

static int effect_f05_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto t=effect_trace(s,120);
  const int pre=effect_a_at(t,3),hop=effect_a_at(t,4),hip=effect_a_at(t,7),dive=effect_a_at(t,17),air=effect_a_at(t,19),land=effect_a_at(t,20);
  const int h=effect_hit(t),sp=effect_spawn(t);
  note="hit i"+std::to_string(h)+" spawn i"+std::to_string(sp);
  if(pre<0||hop<0||hip<0||dive<0||air<0||land<0||h<0||sp<0)return 0;
  note+=" hit f"+std::to_string(t[h].frame)+" pct "+std::to_string(t[h].foe.percent)+" stun "+std::to_string(t[h].foe.stun)+
        " hop vy "+std::to_string(t[hop].caster.v.y)+" dive vy "+std::to_string(t[dive].caster.v.y)+
        " spawn f"+std::to_string(t[sp].frame)+" n "+std::to_string(t[sp].born.size())+" pound pct "+std::to_string(t[sp].foe.percent);
  if(!t[pre].caster.grounded || t[hop].caster.grounded || t[hop].caster.v.y<5.5f)return 0;
  if(h!=hip || !effect_a_near(t[h].foe.percent,4.f) || glm::length(t[h].foe.launch)!=0.f || t[h].foe.stun<24)return 0;
  if(t[dive].caster.v.y>-14.f || !effect_a_near(t[air].foe.percent,4.f))return 0;
  if(sp!=land || t[sp].born.size()!=2 || !effect_a_near(t[sp].foe.percent,19.f))return 0;
  const auto& a=t[sp].born[0];const auto& b=t[sp].born[1];
  if(a.kind!=Object::Kind::PoundStar || b.kind!=Object::Kind::PoundStar || a.owner!=0 || b.owner!=0)return 0;
  if(a.v.x*b.v.x>=0.f || !(a.touched&2) || !(b.touched&2))return 0;
  return 1;
}

static int effect_f10_0(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto t=effect_trace(s,120);
  const int sp=effect_spawn(t),h=effect_hit(t),before=effect_a_at(t,13);
  note="spawn i"+std::to_string(sp)+" hit i"+std::to_string(h);
  if(sp<0||h<0||before<0)return 0;
  const auto& o=t[sp].born[0];
  note+=" spawn f"+std::to_string(t[sp].frame)+" pressure "+std::to_string(o.pressure)+" v "+std::to_string(o.v.x)+","+std::to_string(o.v.y)+
        " hit f"+std::to_string(t[h].frame)+" pct "+std::to_string(t[h].foe.percent);
  if(t[sp].tick!=1 || t[sp].frame!=1 || t[sp].born.size()!=1)return 0;
  if(o.kind!=Object::Kind::Wave || o.pressure!=1.f || o.owner!=0 || o.v!=glm::vec2(0.f))return 0;
  if(effect_struck(t[before].foe) || t[h].frame!=14 || !effect_a_near(t[h].foe.percent,11.f) || t[h].foe.launch.y<=0.f)return 0;
  return 1;
}

static int effect_f14_1(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto t=effect_trace(s,120);
  const int pre=effect_a_at(t,10),grab=effect_a_at(t,11),fall=effect_a_at(t,26),h=effect_hit(t);
  note="grab i"+std::to_string(grab)+" hit i"+std::to_string(h);
  if(pre<0||grab<0||fall<0||h<0)return 0;
  note+=" grab caught "+std::to_string(t[grab].caster.caught)+" vy "+std::to_string(t[grab].caster.v.y)+" fall vy "+std::to_string(t[fall].caster.v.y)+
        " hit f"+std::to_string(t[h].frame)+" pct "+std::to_string(t[h].foe.percent)+" grounded "+std::to_string(t[h].caster.grounded);
  if(t[pre].caster.caught>=0 || t[grab].caster.caught!=1 || t[grab].foe.held_by!=0)return 0;
  if(t[grab].caster.v.x!=0.f || !effect_a_near(t[grab].caster.v.y,8.65f) || effect_struck(t[grab].foe))return 0;
  if(t[fall].caster.caught!=1 || t[fall].caster.v.y>-10.f)return 0;
  if(t[h].frame!=36 || t[h].foe.percent<18.f || t[h].foe.percent>18.05f)return 0;
  if(t[h].caster.caught>=0 || t[h].caster.option!=2 || !t[h].caster.grounded || t[h].foe.launch.y<=0.f)return 0;
  return 1;
}

static int effect_f19_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto t=effect_trace(s,120);
  const int start=effect_a_at(t,9),last=effect_a_at(t,25),h=effect_hit(t);
  note="hit i"+std::to_string(h);
  if(start<0||last<0||h<0)return 0;
  const auto& c=t[h].caster;
  note+=" bolt f9 "+std::to_string(t[start].caster.f19.bolt.y-t[start].caster.f19.origin.y)+" f25 "+std::to_string(t[last].caster.f19.bolt.y-t[last].caster.f19.origin.y)+
        " hit f"+std::to_string(t[h].frame)+" pct "+std::to_string(t[h].foe.percent)+" self "+std::to_string(c.percent)+
        " move "+std::to_string(c.move.start)+"/"+std::to_string(c.move.active)+"/"+std::to_string(c.move.total);
  if(!effect_a_near(t[start].caster.f19.bolt.y-t[start].caster.f19.origin.y,5.75f))return 0;
  if(!effect_a_near(t[last].caster.f19.bolt.y-t[last].caster.f19.origin.y,5.75f-16*.285f))return 0;
  if(t[last].caster.f19.struck || effect_struck(t[last].foe))return 0;
  if(t[h].frame!=26 || !c.f19.struck || c.move.start!=26 || c.move.active!=6 || c.move.total!=66)return 0;
  if(!effect_a_near(c.percent,3.5f) || !effect_a_near(t[h].foe.percent,14.f) || t[h].foe.launch.x*c.facing<=0.f)return 0;
  return 1;
}

static int effect_f23_1(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto t=effect_trace(s,120);
  const int idle=effect_a_at(t,5),dash=effect_a_at(t,11),grab=effect_a_at(t,12),hold=effect_a_at(t,29),h=effect_hit(t);
  note="grab i"+std::to_string(grab)+" hit i"+std::to_string(h);
  if(idle<0||dash<0||grab<0||hold<0||h<0)return 0;
  note+=" f5 vx "+std::to_string(t[idle].caster.v.x)+" f11 vx "+std::to_string(t[dash].caster.v.x)+" grab caught "+std::to_string(t[grab].caster.caught)+
        " hit f"+std::to_string(t[h].frame)+" pct "+std::to_string(t[h].foe.percent);
  const float face=float(t[idle].caster.facing);
  if(std::abs(t[idle].caster.v.x)>1.f || t[dash].caster.v.x*face<8.f || t[dash].caster.caught>=0)return 0;
  if(t[grab].caster.caught!=1 || t[grab].foe.held_by!=0 || t[grab].caster.option!=1 || t[grab].caster.v.x!=0.f)return 0;
  if(t[hold].caster.caught!=1 || effect_struck(t[hold].foe))return 0;
  if(t[h].frame!=30 || !effect_a_near(t[h].foe.percent,12.f) || t[h].caster.caught>=0 || t[h].caster.option!=2 || t[h].foe.launch.x*face<=0.f)return 0;
  return 1;
}

static int effect_f24_1(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto t=effect_trace(s,120);
  const int pre=effect_a_at(t,9),grab=effect_a_at(t,10),quiet=effect_a_at(t,20),first=effect_a_at(t,21),last=effect_a_at(t,33),held=effect_a_at(t,38),out=effect_a_at(t,39),h=effect_hit(t);
  note="grab i"+std::to_string(grab)+" hit i"+std::to_string(h);
  if(pre<0||grab<0||quiet<0||first<0||last<0||held<0||out<0||h<0)return 0;
  note+=" grab total "+std::to_string(t[grab].caster.move.total)+" hit f"+std::to_string(t[h].frame)+" f21 "+std::to_string(t[first].foe.percent)+
        " f33 "+std::to_string(t[last].foe.percent)+" f39 "+std::to_string(t[out].foe.percent);
  const int face=t[grab].caster.facing;
  if(t[pre].caster.caught>=0 || t[grab].caster.caught!=1 || t[grab].foe.held_by!=0 || t[grab].caster.move.total!=40)return 0;
  if(effect_struck(t[quiet].foe) || h!=first || !effect_a_near(t[first].foe.percent,1.15f))return 0;
  if(!effect_a_near(t[last].foe.percent,8.05f) || !effect_a_near(t[held].foe.percent,8.05f) || t[held].caster.caught!=1)return 0;
  if(t[out].caster.caught>=0 || !effect_a_near(t[out].foe.percent,9.05f) || t[out].foe.facing!=face || t[out].foe.launch.y<=0.f)return 0;
  return 1;
}

int special_effect_check(State& s, int fighter, int direction, const std::function<void()>& setup, std::string& note) {
  const std::string id=s.profiles[fighter].id;
  if(id=="f05"&&direction==3)return effect_f05_3(s,setup,note);
  if(id=="f10"&&direction==0)return effect_f10_0(s,setup,note);
  if(id=="f14"&&direction==1)return effect_f14_1(s,setup,note);
  if(id=="f19"&&direction==3)return effect_f19_3(s,setup,note);
  if(id=="f23"&&direction==1)return effect_f23_1(s,setup,note);
  if(id=="f24"&&direction==1)return effect_f24_1(s,setup,note);
  return -1;
}
