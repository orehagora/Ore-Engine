struct state_tick {
  int frame=0, variant=0;
  Action action=Action::Neutral;
  Fighter caster, foe;
  std::vector<Object> born;
};
static std::vector<state_tick> state_trace(State& s,int ticks,const std::array<Input,8>& held=std::array<Input,8>{}) {
  std::vector<state_tick> trace;
  for(int t=0;t<ticks;t++) {
    const auto count=s.objects.size();
    s.step(held);
    state_tick k;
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
static int state_first(const std::vector<state_tick>& trace,const std::function<bool(const state_tick&)>& yes) {
  for(int k=0;k<int(trace.size());k++) if(yes(trace[k])) return k;
  return -1;
}
static bool state_struck(const Fighter& foe) {
  return foe.percent>0 || foe.stun>0 || glm::length(foe.launch)>0;
}
static bool state_quiet(const std::vector<state_tick>& trace) {
  for(const auto& k:trace) if(!k.born.empty() || state_struck(k.foe)) return false;
  return true;
}
static bool state_near_frame(int frame,int expected){return std::abs(frame-expected)<=1;}

static int state_f13_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3 || f.option || f.stored_light)return 0;
  const int start=f.move.start,total=f.move.total,kit=f.profile;
  auto t=state_trace(s,total+20);
  const int roll=state_first(t,[](const state_tick& k){return k.caster.stored_light!=0;});
  note="roll i"+std::to_string(roll);
  if(roll<0)return 0;
  const int light=t[roll].caster.stored_light;
  note+=" f"+std::to_string(t[roll].frame)+" light "+std::to_string(light);
  if(!state_near_frame(t[roll].frame,start) || light<1 || light>4 || !state_quiet(t))return 0;
  if(t.back().action==Action::Special || t.back().caster.stored_light!=light)return 0;
  std::array<Input,8> press{};
  press[0].attack=true;
  auto u=state_trace(s,1,press);
  auto rest=state_trace(s,40);
  u.insert(u.end(),rest.begin(),rest.end());
  const int shot=state_first(u,[kit](const state_tick& k){
    for(const auto& o:k.born) if(o.kind==Object::Kind::Wave && o.owner==0 && o.source_profile==kit) return true;
    return false;
  });
  note+=" throw i"+std::to_string(shot);
  if(shot<0 || u[0].action!=Action::Special || u[0].variant!=3 || u[0].caster.option!=1)return 0;
  const Object& o=u[shot].born.front();
  constexpr float strength[]{0,5,10,16,24};
  note+=" pressure "+std::to_string(o.pressure)+" dmg "+std::to_string(o.impact.damage);
  if(o.pressure!=float(light) || o.impact.damage!=strength[light] || o.v.x*u[shot].caster.facing<=0.f)return 0;
  if(u[shot].caster.stored_light!=0 || u[shot].born.size()!=1)return 0;
  return 1;
}

static int state_f33_0(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=0 || f.trainer)return 0;
  const int face=f.facing,total=f.move.total;
  const float caster_x=f.p.x,foe_x=s.fighters[1].p.x;
  if((foe_x-caster_x)*face<=0.f)return 0;
  auto t=state_trace(s,total+5);
  const int push=state_first(t,[&](const state_tick& k){return (k.foe.p.x-foe_x)*face>.01f;});
  const int last=state_first(t,[](const state_tick& k){return k.action==Action::Special && k.frame==21;});
  note="push i"+std::to_string(push)+" last i"+std::to_string(last);
  if(push<0 || last<0)return 0;
  const float shove=(t[last].foe.p.x-foe_x)*face;
  float speed=0;
  for(int k=push;k<=last;k++) speed=std::max(speed,t[k].foe.v.x*face);
  note+=" f"+std::to_string(t[push].frame)+" shove "+std::to_string(shove)+" speed "+std::to_string(speed);
  if(!state_near_frame(t[push].frame,10) || shove<11*.038f || speed<1.5f)return 0;
  if(!state_quiet(t) || std::abs(t[last].caster.p.x-caster_x)>.05f)return 0;
  return 1;
}

static int state_f40_0(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=0)return 0;
  f.sprouts=1;f.buds={{0,1,2}};f.next_bud=3;
  const int start=f.move.start,total=f.move.total;
  auto t=state_trace(s,total+5);
  const int grow=state_first(t,[](const state_tick& k){return k.caster.sprouts!=1;});
  note="grow i"+std::to_string(grow);
  if(grow<0)return 0;
  const auto& c=t[grow].caster;
  note+=" f"+std::to_string(t[grow].frame)+" sprouts "+std::to_string(c.sprouts)+" bud "+std::to_string(c.buds[1])+" next "+std::to_string(c.next_bud);
  if(!state_near_frame(t[grow].frame,start) || c.sprouts!=2 || c.buds[0]!=0 || c.buds[1]!=3 || c.next_bud!=4)return 0;
  if(!state_quiet(t) || t.back().caster.sprouts!=2 || t.back().caster.next_bud!=4)return 0;
  return 1;
}

static int state_f40_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3)return 0;
  s.objects.erase(std::remove_if(s.objects.begin(),s.objects.end(),[](const Object& o){return o.owner==0;}),s.objects.end());
  f.sprouts=3;f.buds={{2,4,1}};
  const int start=f.move.start,total=f.move.total;
  auto t=state_trace(s,total+5);
  const int turn=state_first(t,[](const state_tick& k){return k.caster.buds[0]!=2;});
  note="turn i"+std::to_string(turn);
  if(turn<0)return 0;
  const auto& c=t[turn].caster;
  note+=" f"+std::to_string(t[turn].frame)+" buds "+std::to_string(c.buds[0])+std::to_string(c.buds[1])+std::to_string(c.buds[2]);
  if(!state_near_frame(t[turn].frame,start) || c.sprouts!=3 || c.buds[0]!=4 || c.buds[1]!=1 || c.buds[2]!=2)return 0;
  if(!state_quiet(t) || t.back().caster.buds!=c.buds)return 0;
  return 1;
}

static int state_ore_0(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=0 || f.ore.cast!=1 || f.ore.shadow>=0)return 0;
  const int total=f.move.total;
  auto t=state_trace(s,total+10);
  const int plant=state_first(t,[](const state_tick& k){return k.caster.ore.shadow>=0;});
  note="plant i"+std::to_string(plant);
  if(plant<0)return 0;
  const auto& c=t[plant].caster;
  note+=" f"+std::to_string(t[plant].frame)+" at "+std::to_string(c.ore.at.x)+","+std::to_string(c.ore.at.y);
  if(!state_near_frame(t[plant].frame,10) || glm::length(c.ore.at-c.p)>.05f || c.ore.path_len!=1 || c.ore.stored!=-1)return 0;
  if(c.ore.stored_facing!=c.facing || c.ore.cast!=0 || !state_quiet(t))return 0;
  const auto& end=t.back().caster;
  if(end.ore.shadow<0 || glm::length(end.ore.at-c.ore.at)>.001f)return 0;
  std::array<Input,8> tilt{};
  tilt[0].attack=true;
  tilt[0].x=end.facing;
  auto u=state_trace(s,1,tilt);
  auto rest=state_trace(s,30);
  u.insert(u.end(),rest.begin(),rest.end());
  const int store=state_first(u,[](const state_tick& k){return k.caster.ore.stored>=0;});
  note+=" store i"+std::to_string(store);
  if(store<0)return 0;
  const auto& d=u[store].caster;
  note+=" tilt "+std::to_string(d.ore.stored);
  if(d.action!=Action::Tilt || d.ore.stored!=d.variant || d.ore.stored_facing!=d.facing || d.ore.shadow<0)return 0;
  return 1;
}

static int state_ctho_live(const Fighter& f){
  int n=0;
  for(const auto& p:f.cth.patches)n+=p.live;
  return n;
}

static int state_ctho_0(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=0 || state_ctho_live(f) || f.cth.leaving.live || f.cth.leaving2.live)return 0;
  const int total=f.move.total,colour=f.cth.polarity;
  auto t=state_trace(s,total+30);
  const int lay=state_first(t,[](const state_tick& k){return state_ctho_live(k.caster)>0;});
  note="lay i"+std::to_string(lay);
  if(lay<0)return 0;
  const auto& c=t[lay].caster;
  int slot=0;
  while(!c.cth.patches[slot].live)slot++;
  const auto& p=c.cth.patches[slot];
  const float want=c.p.x+1.2f*c.facing;
  note+=" f"+std::to_string(t[lay].frame)+" at "+std::to_string(p.at.x)+","+std::to_string(p.at.y)+" want "+std::to_string(want)+" colour "+std::to_string(p.colour);
  if(t[lay].frame<14 || t[lay].frame>15 || std::abs(p.at.x-want)>.05f || p.surface<0 || !c.grounded || std::abs(p.at.y-c.p.y)>.05f)return 0;
  if(p.colour!=colour || c.cth.polarity!=colour || p.armed!=0 || p.fading)return 0;
  const int armed=state_first(t,[slot](const state_tick& k){return k.caster.cth.patches[slot].armed>=24;});
  note+=" armed i"+std::to_string(armed)+" after "+std::to_string(armed-lay);
  if(armed-lay!=24)return 0;
  for(int k=lay;k<int(t.size());k++){
    const auto& q=t[k].caster.cth.patches[slot];
    if(state_ctho_live(t[k].caster)!=1 || !q.live || q.fading || q.colour!=colour)return 0;
  }
  if(!state_quiet(t))return 0;
  return 1;
}

static int state_ctho_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3 || f.cth.flip || state_ctho_live(f))return 0;
  const int total=f.move.total,from=f.cth.polarity;
  auto t=state_trace(s,total+10);
  const int swap=state_first(t,[from](const state_tick& k){return k.caster.cth.polarity!=from;});
  const int stop=state_first(t,[](const state_tick& k){return k.action!=Action::Special || k.variant!=3;});
  note="swap i"+std::to_string(swap)+" stop i"+std::to_string(stop);
  if(swap<0 || stop<=swap)return 0;
  int lock=0;
  for(const auto& k:t)lock=std::max(lock,k.caster.cth.flip);
  const int done=t[stop-1].frame+1;
  note+=" f"+std::to_string(t[swap].frame)+" polarity "+std::to_string(from)+">"+std::to_string(t[swap].caster.cth.polarity)+" lockout "+std::to_string(t[swap].caster.cth.flip)+" max "+std::to_string(lock)+" free "+std::to_string(done);
  if(t[swap].frame<18 || t[swap].frame>19 || done<32 || done>33)return 0;
  if(lock<89 || lock>90 || t[swap].caster.cth.flip!=lock)return 0;
  for(int k=0;k<swap;k++)if(t[k].caster.cth.flip)return 0;
  for(int k=swap;k<int(t.size());k++)if(t[k].caster.cth.polarity!=1-from)return 0;
  for(const auto& k:t)if(state_ctho_live(k.caster))return 0;
  if(!state_quiet(t))return 0;
  std::array<Input,8> again{};
  again[0].special=true;
  again[0].y=-1;
  auto u=state_trace(s,1,again);
  auto rest=state_trace(s,30);
  u.insert(u.end(),rest.begin(),rest.end());
  for(const auto& k:u)if(k.caster.cth.polarity!=1-from || (k.action==Action::Special && k.variant==3) || state_ctho_live(k.caster))return 0;
  note+=" refused lockout "+std::to_string(u.back().caster.cth.flip);
  if(u.back().caster.cth.flip<=0 || !state_quiet(u))return 0;
  return 1;
}

static int state_lim_ready(const Fighter& f){
  int n=0;
  for(const auto& o:f.lim.orbs)n+=o.state==0;
  return n;
}

static int state_lim_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3 || f.lim.crest.live || f.lim.crest_wait || state_lim_ready(f)!=4)return 0;
  const glm::vec2 home=f.p;
  const int face=f.facing;
  auto t=state_trace(s,380);
  const int tell=state_first(t,[](const state_tick& k){return k.caster.lim.crest.live;});
  note="tell i"+std::to_string(tell);
  if(tell<0)return 0;
  const auto c=t[tell].caster.lim.crest;
  const int slot=c.slot;
  note+=" f"+std::to_string(t[tell].frame)+" ahead "+std::to_string(c.at.x-home.x)+" up "+std::to_string(c.at.y-home.y)+" slot "+std::to_string(slot);
  if(t[tell].frame<14 || t[tell].frame>15 || c.age!=0 || c.locked || std::abs(c.at.x-home.x-3.2f*face)>.05f || c.at.y-home.y<1.04f || c.at.y-home.y>1.36f)return 0;
  if(std::abs(c.point.x-float(face))>.01f || std::abs(c.point.y)>.01f || c.surface!=-1 || slot<0 || slot>3)return 0;
  if(t[tell].caster.lim.orbs[slot].state!=1 || state_lim_ready(t[tell].caster)!=3)return 0;
  const int lock=state_first(t,[](const state_tick& k){return k.caster.lim.crest.locked;});
  const int stop=state_first(t,[](const state_tick& k){return k.action!=Action::Special || k.variant!=3;});
  int gone=-1;
  for(int k=tell;k<int(t.size()) && gone<0;k++)if(!t[k].caster.lim.crest.live)gone=k;
  note+=" lock i"+std::to_string(lock)+" stop i"+std::to_string(stop)+" gone i"+std::to_string(gone);
  if(lock<0 || stop<1 || gone<0)return 0;
  note+=" lock f"+std::to_string(t[lock].frame)+" free "+std::to_string(t[stop-1].frame+1)+" life "+std::to_string(gone-tell);
  if(t[lock].frame<26 || t[lock].frame>27 || t[stop-1].frame+1<36 || t[stop-1].frame+1>37 || gone-tell<299 || gone-tell>301)return 0;
  for(int k=tell;k<gone;k++){
    const auto& q=t[k].caster.lim.crest;
    if(!q.live || q.slot!=slot || glm::length(q.at-c.at)>.001f || q.locked!=(k>=lock))return 0;
  }
  const auto& orb=t[gone].caster.lim.orbs[slot];
  note+=" fade orb "+std::to_string(orb.state)+"/"+std::to_string(orb.total);
  if(orb.state!=2 || orb.total!=30)return 0;
  int back=-1;
  for(int k=gone;k<int(t.size()) && back<0;k++)if(t[k].caster.lim.orbs[slot].state==0)back=k;
  note+=" back "+std::to_string(back-gone);
  if(back<0 || back-gone<29 || back-gone>31)return 0;
  for(const auto& k:t){
    if(state_struck(k.foe))return 0;
    for(const auto& o:k.born)if(o.impact.damage>0)return 0;
  }
  return 1;
}

static int state_teq_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  const int want=s.on("fighter_lean_window")?1:0;
  if(f.action!=Action::Special || f.variant!=3 || f.teq.rock!=1 || f.teq.lean!=want)return 0;
  auto t=state_trace(s,90);
  const int stop=state_first(t,[](const state_tick& k){return k.action!=Action::Special || k.variant!=3;});
  const int open=state_first(t,[](const state_tick& k){return teq_window(k.caster.teq)!=0;});
  const int gone=state_first(t,[](const state_tick& k){return k.caster.teq.lean==0;});
  note="lean "+std::to_string(want)+" stop i"+std::to_string(stop)+" open i"+std::to_string(open)+" gone i"+std::to_string(gone);
  if(stop<12 || stop>15)return 0;
  if(want){
    if(open<0 || gone<0)return 0;
    note+=" clock "+std::to_string(t[open].caster.teq.clock)+" lean_life "+std::to_string(gone-open);
    if(t[open].caster.teq.clock<14 || t[open].caster.teq.clock>15 || gone-open<58 || gone-open>61)return 0;
  }else if(open>=0)return 0;
  for(const auto& k:t){
    if(state_struck(k.foe))return 0;
    for(const auto& o:k.born)if(o.impact.damage>0)return 0;
  }
  return 1;
}

static int state_boni_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3 || !f.boni.hush || f.move.total!=24)return 0;
  auto t=state_trace(s,40);
  const int stop=state_first(t,[](const state_tick& k){return k.action!=Action::Special || k.variant!=3;});
  const int low=state_first(t,[](const state_tick& k){return k.caster.boni.low;});
  note="hush stop i"+std::to_string(stop)+" low i"+std::to_string(low);
  if(stop<22 || stop>25 || low<0 || low>4)return 0;
  for(const auto& k:t){
    if(state_struck(k.foe))return 0;
    for(const auto& o:k.born)if(o.impact.damage>0)return 0;
  }
  return 1;
}

static int state_pvs_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3 || f.pvs.down!=2 || f.move.total!=44)return 0;
  f.pvs.stamina=8;
  auto t=state_trace(s,50);
  const int stop=state_first(t,[](const state_tick& k){return k.action!=Action::Special || k.variant!=3;});
  const int fed=state_first(t,[](const state_tick& k){return k.caster.pvs.stamina>=13.9f;});
  note="snack stop i"+std::to_string(stop)+" fed i"+std::to_string(fed);
  if(stop<42 || stop>45 || fed<16 || fed>21)return 0;
  for(const auto& k:t){
    if(state_struck(k.foe))return 0;
    for(const auto& o:k.born)if(o.impact.damage>0)return 0;
  }
  return 1;
}

static int state_kei_3(State& s,const std::function<void()>& setup,std::string& note){
  setup();
  auto& f=s.fighters[0];
  if(f.action!=Action::Special || f.variant!=3 || f.kei.down!=1 || f.move.total!=30)return 0;
  auto t=state_trace(s,45);
  const int stop=state_first(t,[](const state_tick& k){return k.action!=Action::Special || k.variant!=3;});
  const int orb=state_first(t,[](const state_tick& k){return k.caster.kei.has_orb;});
  note="orb set i"+std::to_string(orb)+" stop i"+std::to_string(stop);
  if(stop<28 || stop>31 || orb<10 || orb>13)return 0;
  for(const auto& k:t){
    if(state_struck(k.foe))return 0;
    for(const auto& o:k.born)if(o.impact.damage>0)return 0;
  }
  return 1;
}

int special_state_check(State& s, int fighter, int direction, const std::function<void()>& setup, std::string& note) {
  const std::string id=s.profiles[fighter].id;
  if(id=="f13"&&direction==3)return state_f13_3(s,setup,note);
  if(id=="f33"&&direction==0)return state_f33_0(s,setup,note);
  if(id=="f40"&&direction==0)return state_f40_0(s,setup,note);
  if(id=="f40"&&direction==3)return state_f40_3(s,setup,note);
  if(id=="c_orehagora"&&direction==0)return state_ore_0(s,setup,note);
  if(id=="c_ctho"&&direction==0)return state_ctho_0(s,setup,note);
  if(id=="c_ctho"&&direction==3)return state_ctho_3(s,setup,note);
  if(id=="c_ladylimee"&&direction==3)return state_lim_3(s,setup,note);
  if(id=="c_teqy"&&direction==3)return state_teq_3(s,setup,note);
  if(id=="c_bonimonmon"&&direction==3)return state_boni_3(s,setup,note);
  if(id=="c_pvstel_blu"&&direction==3)return state_pvs_3(s,setup,note);
  if(id=="c_tiger_heart"&&direction==3){
    setup();
    for(const auto& k:state_trace(s,50))if(k.caster.tiger.mend>0){note="Mend cooldown started";return 1;}
    return 0;
  }
  if(id=="c_cosmic_bee"&&(direction==0||direction==3)){
    setup();
    auto trace=state_trace(s,30);
    for(const auto& k:trace){
      if(direction==0&&k.caster.kei.has_orb&&k.caster.kei.orb_life>0){note="Star Pin placed";return 1;}
      if(direction==3&&k.caster.bee.pips==1&&!k.caster.grounded&&k.caster.p.y>.5f){note="hover lift and pip spent";return 1;}
    }
    return 0;
  }
  if(id=="c_keitoesque"&&direction==3)return state_kei_3(s,setup,note);
  return -1;
}
