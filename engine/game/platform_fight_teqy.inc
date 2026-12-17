bool teq_is(const State& s,const Fighter& f){return s.profiles[f.profile].id=="c_teqy";}
struct TeqRow { int s, a, t; Impact i; };
constexpr TeqRow teq_tilt[3][3]={
  {{7,3,24,{6,6,8,40}},{9,3,22,{4,4,7,50}},{8,4,34,{9,8,10,38}}},
  {{6,3,26,{6,6,9,88}},{8,3,24,{5,5,8,90}},{7,4,32,{8,7,10,80}}},
  {{5,3,21,{4,3,6,80}},{6,3,19,{3,2,5,80}},{6,4,28,{6,5,8,75}}}};
constexpr TeqRow teq_air[5][3]={
  {{6,6,30,{6,4,7,60}},{8,5,26,{5,3,6,60}},{6,7,36,{7,5,8,55}}},
  {{8,4,32,{7,5,8,45}},{10,3,30,{5,4,7,45}},{8,5,38,{9,6,9,42}}},
  {{9,3,33,{9,6,9,45}},{7,3,29,{8,5,8,45}},{11,3,38,{11,7,10,45}}},
  {{7,3,28,{6,5,9,90}},{9,3,25,{5,4,8,90}},{7,4,34,{7,5,10,80}}},
  {{14,4,42,{8,6,8,-90}},{12,3,36,{6,4,6,80}},{16,4,48,{11,8,9,-90}}}};
constexpr TeqRow teq_heavy[3][3]={
  {{16,3,46,{14,8,10,40}},{19,3,48,{12,7,9,45}},{18,4,54,{17,9,11,38}}},
  {{12,5,46,{12,7,10,88}},{14,4,44,{10,6,9,90}},{12,6,52,{14,8,11,85}}},
  {{13,9,48,{10,6,9,45}},{13,9,48,{8,5,8,45}},{14,11,56,{12,7,10,45}}}};
constexpr TeqRow teq_special[3][3]={
  {{12,5,38,{6,5,7,50}},{10,6,36,{5,5,7,80}},{14,6,46,{8,7,9,42}}},
  {{9,3,40,{8,6,9,45}},{11,3,44,{6,5,8,60}},{20,4,58,{11,8,10,40}}},
  {{8,12,50,{5,6,9,84}},{10,12,50,{5,6,9,84}},{8,12,54,{5,6,9,84}}}};
constexpr int teq_second[3]={19,19,22}, teq_first_len[3]={3,3,4};
constexpr Impact teq_second_hit[3]={{11,6,9,45},{9,6,9,45},{9,5,8,45}};
int teq_rival(const State& s,const Fighter& f){
  int best=-1;float d=1e9f;
  for(int j=0;j<int(s.fighters.size());++j){
    const auto& b=s.fighters[j];
    if(&b==&f||!enemy(f,b))continue;
    const float g=std::abs(b.p.x-f.p.x);
    if(g<d){d=g;best=j;}
  }
  return best;
}
void teq_drop(TeqState& c){c.lean=0;c.clock=0;c.set=c.wend=c.eend=0;}
void teq_spend(const State& s,TeqState& c,int lean){
  c.use=lean;
  if(lean){++c.spends;c.keep_clock=c.clock;c.keep_tick=s.ticks;c.keep_set=c.set;c.keep_wend=c.wend;c.keep_eend=c.eend;}
  teq_drop(c);
}
bool teq_attack(State& s,Fighter& f,Action action,Move& m,int variant,int aim){
  auto& c=f.teq;const auto& p=s.profiles[f.profile];
  const bool on=s.on("fighter_lean_window");
  const int lean=on?teq_window(c):0;
  const int v=variant;
  c.use=0;c.hold=0;c.held=true;c.keep_clock=-1;
  const float shift=lean==2?.12f:lean==1?-.08f:0.f;
  auto pick=[&](const TeqRow& r,float reach){m={r.s,r.a,r.t,reach,r.i};};
  if(action==Action::Jab){const Move a[]={{4,2,16,p.reach[0],{2,0,0,40}},{5,2,18,p.reach[0],{2,0,0,40}},{7,3,28,p.reach[0],{3,6,8,45}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Dash){m={9,6,38,p.reach[2],{7,5,8,60}};c.carry=0;return true;}
  if(action==Action::Tilt){pick(teq_tilt[std::clamp(v,0,2)][lean],p.reach[1]+shift);teq_spend(s,c,lean);return true;}
  if(action==Action::Air){pick(teq_air[std::clamp(v,0,4)][lean],p.reach[v?5:4]+shift);teq_spend(s,c,lean);return true;}
  if(action==Action::Heavy){pick(teq_heavy[std::clamp(v,0,2)][lean],p.reach[3]+shift);teq_spend(s,c,lean);return true;}
  if(action==Action::Grab){m={7,2,32,p.reach[6],{}};teq_spend(s,c,0);return true;}
  if(action==Action::Signature){m={20,4,100,1.4f,{3,0,0,40}};c.sig_mask=0;c.sig_miss=false;teq_spend(s,c,0);return true;}
  if(action!=Action::Special)return true;
  if(v<3){
    if(v==1&&!f.grounded&&c.side_used)return false;
    if(v==1&&!f.grounded)c.side_used=true;
    pick(teq_special[v][lean],p.specials[v].reach);
    c.carry=0;
    teq_spend(s,c,lean);
    return true;
  }
  if(!f.grounded&&c.air_used)return false;
  if(!f.grounded)c.air_used=true;
  if(!on){teq_drop(c);c.rock=1;m={14,0,14,0,{}};return true;}
  const int r=teq_rival(s,f);
  const int side=r>=0?(s.fighters[r].p.x<f.p.x?-1:1):f.facing;
  const int dir=aim==side?2:aim==-side?1:0;
  const int now=teq_window(c);
  f.facing=side;
  if(now){
    if(c.feints>=2){teq_drop(c);c.rock=3;m={8,0,8,0,{}};return true;}
    ++c.feints;++c.feinted;
    c.lean=3-now;c.clock=0;c.set=10;c.wend=10+36-6*c.feints;c.eend=c.wend+24;c.rock=2;
    m={10,0,10,0,{}};
    return true;
  }
  c.lean=dir?dir:(teq_shown(c)?3-c.lean:1);
  c.clock=0;c.set=14;c.wend=50;c.eend=74;c.rock=1;
  m={14,0,14,0,{}};
  return true;
}
void teq_throw(Fighter& f,int d){
  static constexpr int start[]={12,17,14,15},total[]={32,40,36,36};
  static constexpr Impact data[]={{7,6,7,38},{9,7,8,40},{6,7,6,88},{5,3,4,80}};
  d=std::clamp(d,0,3);
  f.move.start=start[d];f.move.total=total[d];f.move.active=1;f.move.impact=data[d];
}
void teq_pummel(State& s,Fighter& f){
  auto& c=f.teq;
  if(c.pulse==1&&f.pummel==19){f.pummel=13;c.pulse=2;}
  if(c.pulse!=2||f.pummel>10||f.caught<0)return;
  auto& b=s.fighters[f.caught];
  const float amount=1.2f*(1+std::min(.5f,b.ink_coat/120.f));
  if(s.on("percent"))b.percent+=amount;
  f.dealt+=amount;c.pulse=0;cue(s,"hit_light");
}
void teq_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.teq;const int t=f.frame,v=f.variant,u=std::clamp(c.use,0,2);
  if(f.action==Action::Taunt&&t<=1){static constexpr int n[]={48,54,60};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Dash&&f.grounded){const float step=t<=14?std::max(0.f,std::min(2.6f/14.f,2.6f-c.carry)):0.f;f.v.x=f.facing*step/dt;c.carry+=step;}
  if(f.action==Action::Throw&&v==0&&t>=1&&t<=f.move.start){
    f.p.x+=f.facing*1.6f/float(f.move.start);
    f.v.x=0;
  }
  if(f.action==Action::Throw&&v==1&&t==14)f.facing=-f.facing;
  if(f.action==Action::Signature){f.v={};f.launch={};}
  if(f.action!=Action::Special)return;
  if(v==0){
    if(!in.special)c.held=false;
    if(t==f.move.start-1&&c.held&&c.hold<24){--f.frame;++c.hold;}
    return;
  }
  if(v==1){
    const float d=u==2?(f.started_air?2.f:2.8f):u==1?-1.1f:1.4f;
    const int a=u==2?4:1,b=f.move.start+(u==2?0:1);
    bool blocked=false;
    for(const auto& o:s.fighters){const float ahead=(o.p.x-f.p.x)*f.facing;if(&o!=&f&&enemy(f,o)&&active(o)&&ahead>0&&(ahead<.55f||u==2&&o.shield&&ahead<.9f))blocked=true;}
    if(t>=a&&t<b)f.v.x=blocked?0.f:f.facing*d/float(b-a)/dt;
    else if(t==b)f.v.x=0;
    return;
  }
  if(v==2){
    static constexpr float up[]={3.f,3.4f,2.4f},across[]={1.6f,.9f,2.4f};
    const int a=f.move.start,b=a+12;
    if(t>=a&&t<b){f.grounded=false;f.coyote=0;f.recovered=true;f.launch={};f.v.y=up[u]/12.f/dt;f.v.x=f.facing*across[u]/12.f/dt;}
    if(t==b&&!f.grounded){f.v.y=std::min(f.v.y,0.f);f.v.x*=.3f;}
    if(t>=b&&!f.grounded)f.helpless=true;
    return;
  }
  if(!f.grounded)f.v.x*=.92f;
}
bool teq_frame(const State& s,Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant,u=std::clamp(f.teq.use,0,2);
  if(f.action==Action::Signature)return t<24;
  if(f.action==Action::Special){
    if(v==2)return t<f.move.start+4;
    if(v==0)data.damage+=float(std::min(4,f.teq.hold/6));
    return v!=3;
  }
  if(f.action==Action::Dash&&t>=12)data={4,3,6,70};
  if(f.action==Action::Air&&v==4&&u!=1&&t>=f.move.start+2)data=u==2?Impact{8,5,7,80}:Impact{6,4,6,80};
  if(f.action==Action::Heavy){
    if(v==2){
      if(t>=f.move.start+teq_first_len[u]&&t<teq_second[u])return false;
      if(t>=teq_second[u])data=teq_second_hit[u];
    }
    const float size=1+.3f*f.charge/48.f;
    data.damage=data.damage*(1+.4f*std::min(f.charge,60)/60.f)/size;data.base/=size;
  }
  return true;
}
bool teq_rear(const Fighter& f){
  if(f.action!=Action::Heavy||f.variant!=2)return false;
  const int u=std::clamp(f.teq.use,0,2);
  return (f.frame>=teq_second[u])!=(u==1);
}
bool teq_behind(const Fighter& f,glm::vec2 gap,int direction){return teq_rear(f)&&gap.x*direction<=.18f;}
bool teq_target(const State& s,const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant,u=f.teq.use;const float x=std::abs(gap.x),ahead=gap.x*f.facing;
  if(f.action==Action::Heavy&&v==2&&(teq_rear(f)?ahead>.18f:ahead<-.18f))return false;
  if(f.action==Action::Tilt&&v==0&&u!=1&&x>=f.move.reach*.75f)data.damage+=1;
  if(f.action==Action::Air&&v==1&&u!=1&&x>=f.move.reach*.75f)data.damage+=2;
  return true;
}
void teq_landed(State& s,int i,int j){
  auto& f=s.fighters[i];auto& c=f.teq;
  if(f.action==Action::Signature&&j<30)c.sig_mask|=1<<j;
  if(f.action==Action::Tilt&&f.variant==2&&c.use==1&&c.keep_clock>=0&&!s.fighters[j].shield){
    const int clock=c.keep_clock+(s.ticks-c.keep_tick);
    if(c.keep_wend-clock>=8){c.lean=1;c.clock=clock;c.set=c.keep_set;c.wend=c.keep_wend;c.eend=c.keep_eend;c.rock=0;++c.kept;}
  }
  c.keep_clock=-1;
}
void teq_reset(State& s,int i){s.fighters[i].teq=TeqState{};}
void teq_after(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.teq;
  if(f.action!=Action::Grab||f.caught<0)c.pulse=0;
  if(!active(f)){teq_reset(s,i);return;}
  if(f.grounded||f.hang){c.air_used=false;c.side_used=false;}
  const bool hurt=f.damage_at==s.ticks;
  if(c.rock&&!(f.action==Action::Special&&f.variant==3))c.rock=0;
  if(hurt||f.shield||f.action==Action::Dodge||f.held_by>=0||f.hang||f.action==Action::Grab||f.action==Action::Throw){teq_drop(c);c.rock=0;if(hurt)c.feints=0;}
  if(c.lean||c.rock)++c.clock;
  if(c.lean&&c.clock==c.set)++c.sets;
  if(c.lean&&c.clock>=c.eend)teq_drop(c);
  if(!c.lean&&!c.rock){if(++c.centre>=30)c.feints=0;}else c.centre=0;
  if(f.action==Action::Signature){
    const int t=f.frame;
    if(t==24&&!c.sig_mask){f.move.total=64;c.sig_miss=true;}
    static constexpr int beat[]={34,42,50,58,66};
    for(int j=0;j<int(s.fighters.size())&&j<30&&c.sig_mask&&t>=24&&t<=76;++j){
      if(!(c.sig_mask&(1<<j)))continue;
      auto& b=s.fighters[j];
      if(!active(b))continue;
      if(t<76){b.p={f.p.x+.9f*f.facing,f.p.y};b.v={};b.launch={};}
      for(int n:beat)if(t==n)hit(s,i,j,{3,2,0,40},f.facing,Action::Signature);
      if(t==76)hit(s,i,j,{11,8,7,40},f.facing,Action::Signature);
    }
  }
}
void teq_end(State& s){
  for(int i=0;i<int(s.fighters.size());++i)if(teq_is(s,s.fighters[i]))teq_reset(s,i);
}
int teq_landing(const Fighter& f){
  static constexpr int lag[5][3]={{9,6,13},{9,6,13},{10,7,12},{7,5,10},{14,9,18}};
  if(f.action==Action::Air)return lag[std::clamp(f.variant,0,4)][std::clamp(f.teq.use,0,2)];
  return f.helpless||(f.action==Action::Special&&f.variant==2)?14:0;
}
bool teq_recover(State& s,int seat,Input& out){
  auto& f=s.fighters[seat];
  if(f.grounded||f.hang||f.stun||f.helpless||f.action!=Action::Neutral)return false;
  const auto& a=s.arenas[s.arena];
  const float off=std::abs(f.p.x)-a.ground.back().right;
  const int home=f.p.x>0?-1:1;
  if(off<=0||f.p.y>-.4f||f.v.y>=0)return false;
  if(f.air_jumps){out={};out.x=home;out.jump=!f.prev.jump;return out.jump;}
  if(!f.recovered&&!f.prev.special){out={};out.x=home;out.y=1;out.special=true;return true;}
  return false;
}
bool teq_bot(State& s,int seat,int target,int roll,Input& d){
  auto& f=s.fighters[seat];auto& c=f.teq;const auto& b=s.fighters[target];
  if(f.action!=Action::Neutral||f.stun||!f.grounded)return false;
  const glm::vec2 gap=b.p-f.p;const float dist=std::abs(gap.x);const int side=gap.x<0?-1:1;
  if(f.meter>=100&&s.on("signature_meter")&&dist<2.f&&std::abs(gap.y)<1.f&&!f.prev.signature){d={};d.signature=true;d.x=side;return true;}
  if(!s.on("fighter_lean_window"))return false;
  auto press=[&](int x,int y,bool Input::*button){
    if(f.prev.*button){d={};return true;}
    d={};d.x=x;d.y=y;d.*button=true;return true;
  };
  const int lean=teq_window(c);
  if(lean){
    if(c.feints==0&&roll<5&&dist>2.4f)return press(-side,-1,&Input::special);
    if(std::abs(gap.y)>1.f)return false;
    if(dist<1.4f)return roll<45?press(0,-1,&Input::attack):press(side,0,&Input::attack);
    if(lean==2&&dist<1.9f)return press(side,0,&Input::heavy);
    if(lean==2&&dist<3.f)return press(side,0,&Input::special);
    return false;
  }
  if(c.rock||teq_shown(c)||dist<1.8f||dist>5.f||std::abs(gap.y)>1.f||roll>=35)return false;
  const float edge=s.arenas[s.arena].ground.back().right;
  const bool ledge=std::abs(b.p.x)>edge-1.2f;
  const bool coming=b.v.x*-side>1.f||b.action==Action::Special;
  const int dir=b.shield||ledge?side:coming?-side:roll<18?side:-side;
  return press(dir,-1,&Input::special);
}
