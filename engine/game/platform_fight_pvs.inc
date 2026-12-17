bool pvs_is(const State& s,const Fighter& f){return s.profiles[f.profile].companion();}
glm::vec2 pvs_ground(const Arena& a,float x,float y){
  glm::vec2 best{x,y};float score=1e9f;
  for(int pass=0;pass<2&&score>=1e9f;++pass)
    for(const auto* list:{&a.ground,&a.shelves})for(const auto& g:*list){
      if(g.right-g.left<.5f)continue;
      const float gx=std::clamp(x,g.left+.2f,g.right-.2f),top=floor_at(g,gx);
      if(!pass&&top>y+.35f)continue;
      const float d=std::abs(gx-x)*4+std::abs(y-top);
      if(d<score){score=d;best={gx,top};}
    }
  return best;
}
glm::vec2 pvs_span(const Arena& a,glm::vec2 q){
  for(const auto* list:{&a.ground,&a.shelves})for(const auto& g:*list)
    if(q.x>=g.left-.05f&&q.x<=g.right+.05f&&std::abs(floor_at(g,std::clamp(q.x,g.left,g.right))-q.y)<.12f)return {g.left+.2f,g.right-.2f};
  return {q.x-.01f,q.x+.01f};
}
glm::vec2 pvs_home(const State& s,const Fighter& f){return pvs_ground(s.arenas[s.arena],f.p.x+f.facing*.55f,f.p.y+.3f);}
bool pvs_box(const State& s,const Fighter& b,glm::vec2 c,float rx,float lo,float hi){
  const auto& q=s.profiles[b.profile];
  return std::abs(b.p.x-c.x)<=rx+q.width*.5f&&b.p.y+q.height>=c.y+lo&&b.p.y<=c.y+hi;
}
int pvs_strike(State& s,int i,int& mask,glm::vec2 c,float rx,float lo,float hi,Impact data,int dir,Action act){
  auto& f=s.fighters[i];int n=0;
  for(int j=0;j<int(s.fighters.size())&&j<30;++j){
    auto& b=s.fighters[j];
    if(&b==&f||!enemy(f,b)||(mask&(1<<j))||!pvs_box(s,b,c,rx,lo,hi))continue;
    mask|=1<<j;
    if(hit(s,i,j,data,dir?dir:(b.p.x<c.x?-1:1),act))++n;
  }
  return n;
}
bool pvs_attack(State& s,Fighter& f,Action action,Move& m,int variant){
  auto& c=f.pvs;const auto& p=s.profiles[f.profile];
  const bool on=s.on("fighter_companion");
  const int v=variant;
  const bool nap=on&&(c.mode==5||c.mode==6||c.mode==7);
  const bool together=on&&c.mode==0&&std::abs(c.at.x-f.p.x)<=1.2f;
  c.point=c.solo=c.lost=false;
  if(action==Action::Jab){const Move a[]={{3,2,14,p.reach[0],{2,3,0,80}},{4,2,16,p.reach[0],{2,3,0,80}},{6,3,26,p.reach[0],{3,5,5,40}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Dash){m={7,6,36,p.reach[2],{6,6,6,50}};return true;}
  if(action==Action::Tilt){
    const float ahead=(c.at.x-f.p.x)*f.facing;
    if(v==0&&on&&pvs_ready(c)&&ahead>=1.5f){m={0,0,20,0,{}};c.point=true;c.relay=1;c.relay_t=0;c.relay_mask=0;c.dir=f.facing;++c.relays;return true;}
    if(v==1&&on&&pvs_ready(c)&&std::abs(c.at.x-f.p.x)>=1.5f){m={0,0,22,0,{}};c.point=true;c.relay=2;c.relay_t=0;c.relay_mask=0;++c.relays;return true;}
    const Move a[]={{7,3,25,p.reach[1],{5,4,6,38}},{6,4,24,.9f,{6,5,7,85}},{5,3,21,.95f,{4,4,2,72}}};m=a[std::clamp(v,0,2)];return true;
  }
  if(action==Action::Air){const Move a[]={{5,6,30,p.reach[4],{5,4,5,45}},{8,4,36,p.reach[5],{7,5,8,42}},{8,3,32,p.reach[5],{10,6,9,45}},{6,3,28,.9f,{6,5,7,90}},{14,4,44,.7f,{8,5,6,-90}}};m=a[std::clamp(v,0,4)];return true;}
  if(action==Action::Heavy){
    if(v==2&&!together){m={12,13,52,p.reach[3],{10,6,8,32}};c.solo=true;return true;}
    const Move a[]={{16,3,48,p.reach[3],{13,7,9,38}},{12,5,44,.9f,{12,7,9,88}},{12,3,46,p.reach[3],{10,6,8,32}}};m=a[std::clamp(v,0,2)];return true;
  }
  if(action==Action::Grab){m={7,2,32,p.reach[6],{}};return true;}
  if(action==Action::Signature){c.wake_delay=on&&c.mode==6?30:0;m={27+c.wake_delay,54,96+c.wake_delay,2.6f,{9,7,8,50}};c.sig_mask=0;return true;}
  if(action!=Action::Special)return true;
  c.nsp=c.down=0;c.boost=false;
  const Move fizzle{0,0,14,0,{}};
  if(v==0){
    if(!on||nap){m=fizzle;c.nsp=3;return true;}
    if(c.mode==1||c.mode==4||c.lock>0)return false;
    c.hold=0;c.broke=false;++c.sends;
    if(!f.grounded){m={18,13,36,2.4f,p.specials[0].impact};c.nsp=2;return true;}
    m=p.specials[0];c.nsp=1;return true;
  }
  if(v==1){if(c.ball)return false;m=p.specials[1];++c.passes;return true;}
  if(v==2){
    if(!f.grounded&&c.air_used)return false;
    c.boost=on&&f.grounded&&c.mode==2&&glm::length(c.at-f.p)<=1.2f;
    m=p.specials[2];return true;
  }
  if(c.call_lock>0)return false;
  if(on&&(c.mode==2||c.mode==3)){m=p.specials[3];c.down=1;++c.calls;return true;}
  if(on&&f.grounded&&c.mode==0&&c.snack==0){m={20,0,44,0,{}};c.down=2;return true;}
  if(on&&f.grounded&&c.mode==6&&!c.hum_used){m={12,0,38,0,{}};c.down=3;return true;}
  m=fizzle;c.down=4;return true;
}
void pvs_throw_move(Fighter& f,int d){
  static constexpr int start[]={12,17,15,18},total[]={32,40,34,38};
  static constexpr Impact data[]={{6,5,6,40},{8,6,7,40},{6,5,6,88},{4,4,0,80}};
  d=std::clamp(d,0,3);
  f.move.start=start[d];f.move.total=total[d];f.move.active=1;f.move.impact=data[d];
}
void pvs_pummel(State& s,Fighter& f){
  auto& c=f.pvs;
  if(c.pulse==1&&f.pummel==19){f.pummel=12;c.pulse=2;}
  if(c.pulse!=2||f.pummel>9||f.caught<0)return;
  auto& b=s.fighters[f.caught];
  if(s.on("percent"))b.percent+=1.2f;
  f.dealt+=1.2f;c.pulse=0;cue(s,"hit_light");
}
void pvs_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.pvs;const int t=f.frame,v=f.variant;
  if(f.action==Action::Taunt&&t<=1){static constexpr int n[]={44,52,58};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Throw&&v==1&&t==15)f.facing=-f.facing;
  if(f.action==Action::Signature){f.launch={};f.v.y=0;f.v.x=t>=f.move.start&&t<f.move.start+54?f.facing*(5.8f/54.f)/dt:0.f;}
  if(f.action!=Action::Special)return;
  if(v==0&&c.nsp==1&&t>=6&&t<36&&in.special&&c.hold==t-6&&c.hold<30){++c.hold;++f.move.start;++f.move.total;}
  if(v==0&&c.nsp==2&&t<12&&!f.grounded)f.v.y=std::max(f.v.y+gravity*dt*.5f,-4.f);
  if(v==2&&t>=8&&t<18){const float rise=c.boost?2.5f:2.1f;f.grounded=false;f.coyote=0;f.recovered=true;f.launch={};f.v.y=rise/10.f/dt;f.v.x=in.x*.9f/10.f/dt;}
  if(v==2&&t==18&&!f.grounded){f.v.y=std::min(f.v.y,0.f);f.v.x*=.3f;}
}
bool pvs_frame(const State& s,Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant;
  if(f.action==Action::Signature)return false;
  if(f.action==Action::Special)return v==2;
  if(f.action==Action::Tilt&&f.pvs.point)return false;
  if(f.action==Action::Dash&&t>=10)data={4,3,4,55};
  if(f.action==Action::Air&&v==2&&t>=10)data={6,3,4,45};
  if(f.action==Action::Air&&v==4&&t>=16)data={5,3,3,70};
  if(f.action==Action::Heavy){
    if(v==1&&t>=14)data.damage=9;
    if(v==2&&f.pvs.solo){if(t>=15&&t<22)return false;if(t>=22)data={8,6,8,32};}
    const float size=1+.3f*f.charge/48.f;
    data.damage=data.damage*(1+.35f*std::min(f.charge,60)/60.f)/size;data.base/=size;
  }
  return true;
}
bool pvs_rear(const Fighter& f){return f.action==Action::Heavy&&f.variant==2&&f.pvs.solo&&f.frame>=22;}
bool pvs_behind(const Fighter& f,glm::vec2 gap,int direction){return pvs_rear(f)&&gap.x*direction<=.18f;}
bool pvs_target(const State& s,const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant;const float x=std::abs(gap.x),ahead=gap.x*f.facing;
  if(f.action==Action::Heavy&&v==2&&f.pvs.solo&&(pvs_rear(f)?ahead>.18f:ahead<-.18f))return false;
  if(f.action==Action::Heavy&&v==2&&!f.pvs.solo&&ahead<-.18f)return false;
  if(f.action==Action::Tilt&&v==0&&x>=.8f)data={7,5,8,38};
  if(f.action==Action::Air&&v==0&&x>=.7f)data.damage=6;
  if(f.action==Action::Air&&v==1&&x>=.8f)data.damage=9;
  return true;
}
void pvs_reset(State& s,int i){s.fighters[i].pvs=PvsState{};}
bool companion_depleted(float& health,float damage){
  health=std::max(0.f,health-damage);
  return health<=0;
}
void pvs_damage(State& s,int k,float dmg,int dir){
  auto& f=s.fighters[k];auto& c=f.pvs;
  if(!s.on("fighter_companion")||c.mode==5||c.mode==6||c.mode==7||dmg<=0)return;
  const auto& a=s.arenas[s.arena];
  if(f.action==Action::Signature&&grove_guard(f.frame,c.wake_delay))return;
  const bool depleted=companion_depleted(c.stamina,dmg);c.quiet=0;
  if(c.relay&&c.relay_t<(c.relay==1?16:18))c.relay=0;
  if(c.ball==2)c.ball=4;
  if(f.action==Action::Special&&f.variant==0&&c.nsp&&f.frame>=6&&f.frame<f.move.start)c.broke=true;
  if(f.action==Action::Heavy&&f.variant==0&&f.frame<19)c.lost=true;
  const glm::vec2 span=pvs_span(a,c.at);
  if(dmg>=11||depleted){
    c.stamina=0;c.mode=5;c.timer=0;c.relay=0;c.from=c.at;
    c.to=pvs_ground(a,std::clamp(c.at.x+dir*3.f,span.x,span.y),c.at.y+.3f);
    ++c.bonks;cue(s,"hit_heavy");return;
  }
  c.flinch=6;++c.flinches;
  c.at.x=std::clamp(c.at.x+dir*.25f,span.x,span.y);
  cue(s,"hit_light");
}
void pvs_struck(State& s,int i,const Impact& data){
  const auto& e=s.fighters[i];
  if(data.damage<=0||e.action==Action::Grab||(!s.on("fighter_companion")&&!s.on("brace_break")))return;
  const int dir=e.action==Action::Air&&e.variant==2?-e.facing:e.facing;
  const bool circular=(e.action==Action::Air&&e.variant!=1&&e.variant!=2)||(e.action==Action::Special&&e.variant==2)||(e.variant==1&&(e.action==Action::Tilt||e.action==Action::Heavy));
  const float reach=e.move.reach*(1.f+(e.action==Action::Heavy?.3f*e.charge/48.f:0.f));
  for(int k=0;k<int(s.fighters.size());++k){
    auto& f=s.fighters[k];
    if(k==i||!enemy(e,f))continue;
    if(s.profiles[f.profile].tiger&&!f.shield&&!(e.touched&(1<<k))){
      auto h=tiger_heart(f);
      auto delta=glm::vec2(h)-e.p;
      bool low=(e.action==Action::Tilt&&e.variant==2)||(e.action==Action::Air&&e.variant==4);
      float top=s.profiles[e.profile].height*(low?.32f:circular?1.05f:.78f);
      if((circular||delta.x*dir>=-h.z)&&std::abs(delta.x)<=reach+h.z&&delta.y<=top+h.z&&delta.y>=top-.46f-h.z){
        f.tiger.weak=true;
        if(hit(s,i,k,data,dir,e.action))s.fighters[i].touched|=uint8_t(1<<k);
        f.tiger.weak=false;
      }
      continue;
    }
    if(!s.on("fighter_companion")||!pvs_is(s,f)||!f.pvs.placed)continue;
    auto& c=f.pvs;
    if(c.mode==5||c.mode==6||c.mode==7)continue;
    const glm::vec2 gap=c.at+glm::vec2(0,.31f)-e.p;
    if((!circular&&gap.x*dir<-.18f)||std::abs(gap.x)>reach+.32f||gap.y>s.profiles[e.profile].height*(circular?1.f:.72f)+.31f||gap.y<-.5f)continue;
    const int start=s.ticks-e.frame;
    if(i<8&&c.struck[i]==start)continue;
    if(i<8)c.struck[i]=start;
    pvs_damage(s,k,data.damage,gap.x<0?-1:1);
  }
}
void pvs_after(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.pvs;
  if(f.action!=Action::Grab||f.caught<0)c.pulse=0;
  if(!active(f)){pvs_reset(s,i);return;}
  const bool on=s.on("fighter_companion");
  const auto& a=s.arenas[s.arena];
  const int t=f.frame,v=f.variant;
  const bool special=f.action==Action::Special;
  if(f.grounded||f.hang)c.air_used=false;
  if(special&&v==2&&!f.grounded)c.air_used=true;
  if(special&&v==2&&!f.grounded&&t>=18)f.helpless=true;
  if(c.cool>0)--c.cool;
  if(c.snack>0)--c.snack;
  if(c.lock>0)--c.lock;
  if(c.call_lock>0)--c.call_lock;
  if(c.uncurl>0)--c.uncurl;
  if(f.caught>=0)c.thrown=f.caught;
  if(!special){c.nsp=c.down=c.hold=0;c.boost=false;}
  if(f.action!=Action::Tilt)c.point=false;
  if(f.action!=Action::Heavy)c.solo=c.lost=false;
  if(!c.placed){c.at=pvs_home(s,f);c.placed=true;}
  const bool together=on&&c.mode==0&&std::abs(c.at.x-f.p.x)<=1.2f;
  if(special&&v==0&&(c.nsp==1||c.nsp==2)&&t==f.move.start&&!c.broke&&on&&(c.mode==0||c.mode==2||c.mode==3||c.mode==8)){
    const float dist=c.nsp==2?2.f:1.2f+.8f*float(std::min(3,c.hold/10));
    c.mode=1;c.dir=f.facing;c.len=int(std::lround(dist/.15f));c.timer=-1;c.roll_mask=0;c.relay=0;c.cool=0;
    f.move.active=c.len;cue(s,"launch");
  }
  if(special&&v==1&&t==f.move.start){
    c.ball=1;c.ball_t=0;c.ball_life=0;c.ball_mask=0;c.bp=f.p+glm::vec2(f.facing*.3f,.9f);
    const float ahead=(c.at.x-f.p.x)*f.facing;
    c.ball_home=on&&c.mode==2&&ahead>0&&ahead<=4.2f&&std::abs(c.at.y-f.p.y)<.8f;
    if(c.ball_home)c.bv=(c.at+glm::vec2(0,.45f)-c.bp)/15.f;
    else{const float r=f.grounded?0.f:glm::radians(-20.f);c.bv=glm::vec2(f.facing*std::cos(r),std::sin(r))*(3.4f/15.f);}
    cue(s,"launch");
  }
  if(special&&v==3&&c.down==1&&t==18&&(c.mode==2||c.mode==3)){c.mode=4;c.timer=0;c.roll_mask=0;c.relay=0;cue(s,"launch");}
  if(special&&v==3&&c.down==2&&t==20&&c.mode==0){c.stamina=std::min(16.f,c.stamina+6);c.snack=600;++c.snacks;cue(s,"cell_pick");}
  if(special&&v==3&&c.down==3&&t==12&&c.mode==6&&!c.hum_used){c.timer=std::max(0,c.timer-60);c.hum_used=true;++c.hums;}
  if(f.action==Action::Jab&&v==2&&t==9&&together){int m=0;c.bumps+=pvs_strike(s,i,m,c.at,.35f,0.f,.7f,{2,5,4,35},f.facing,Action::Jab);}
  if(f.action==Action::Heavy&&v==0&&t==19&&together&&!c.lost){int m=0;pvs_strike(s,i,m,f.p+glm::vec2(f.facing*1.f,0),.5f,0.f,.9f,{3,7,6,38},f.facing,Action::Heavy);}
  if(f.action==Action::Heavy&&v==2&&t==19&&!c.solo&&together){int m=f.touched;pvs_strike(s,i,m,f.p-glm::vec2(f.facing*.8f,0),.55f,0.f,.8f,{9,6,8,32},-f.facing,Action::Heavy);f.touched|=uint8_t(m&255);}
  if(f.action==Action::Throw&&v==1&&t==23&&on&&c.mode==2&&std::abs(c.at.x-f.p.x)<=2.f&&(c.at.x-f.p.x)*f.facing>0&&c.thrown>=0&&c.thrown<int(s.fighters.size())){
    auto& b=s.fighters[c.thrown];
    if(active(b)&&std::abs(b.p.x-c.at.x)<1.6f&&hit(s,i,c.thrown,{3,5,5,50},f.facing,Action::Throw))++c.bumps;
  }
  if(f.action==Action::Throw&&v==3&&t==24&&together&&c.thrown>=0&&c.thrown<int(s.fighters.size())){
    auto& b=s.fighters[c.thrown];
    if(active(b)&&std::abs(b.p.x-f.p.x)<1.6f&&hit(s,i,c.thrown,{2,0,0,80},f.facing,Action::Throw))++c.bumps;
  }
  if(f.action==Action::Signature){
    const int t=f.frame-c.wake_delay;
    if(on&&(c.mode==5||c.mode==6||c.mode==7)){c.mode=0;c.timer=0;c.stamina=16;}
    static constexpr int beat[]={27,36,45,54,63,72};
    const glm::vec2 ball=f.p+glm::vec2(f.facing*.7f,0);
    for(int b:beat)if(t==b)
      for(int j=0;j<int(s.fighters.size())&&j<30;++j){
        auto& o=s.fighters[j];
        if(&o==&f||!enemy(f,o)||!(pvs_box(s,o,ball,1.f,-.2f,1.8f)||(c.sig_mask&(1<<j))))continue;
        c.sig_mask|=1<<j;hit(s,i,j,{3,2,0,10},f.facing,Action::Signature);
      }
    for(int j=0;j<int(s.fighters.size())&&j<30&&t>27&&t<=81;++j){
      if(!(c.sig_mask&(1<<j)))continue;
      auto& o=s.fighters[j];
      if(!active(o))continue;
      if(t<81){o.p={f.p.x+f.facing*1.3f,f.p.y};o.v={};o.launch={};}
      else hit(s,i,j,{9,7,8,50},f.facing,Action::Signature);
    }
    if(t==95&&on){c.mode=0;c.stamina=16;c.relay=0;}
  }
  if(c.ball){
    ++c.ball_life;++c.ball_t;
    const bool nap_kit=on&&(c.mode==5||c.mode==6||c.mode==7);
    if(c.ball==2){
      c.bp=c.at+glm::vec2(0,.45f);
      if(c.mode!=2)c.ball=4;
      else if(c.ball_t>=6){c.ball=3;c.ball_t=0;c.ball_mask=0;c.bv=(f.p+glm::vec2(0,.9f)-c.bp)/21.f;}
    } else {
      if(c.ball==4)c.bv.y-=gravity*dt*dt;
      c.bp+=c.bv;
      const Impact data=c.ball==3?Impact{5,4,4,35}:nap_kit?Impact{3,3,0,30}:Impact{4,3,0,30};
      if(c.ball!=4)c.ball_hits+=pvs_strike(s,i,c.ball_mask,c.bp-glm::vec2(0,.25f),.15f,0.f,.5f,data,c.bv.x<0?-1:1,Action::Special);
      if(c.ball==1&&c.ball_home&&c.ball_t>=15){
        if(c.mode==2){c.ball=2;c.ball_t=0;c.ball_mask=0;++c.bumps;cue(s,"hit_light");}
        else{c.ball=4;c.ball_t=0;c.bv={c.bv.x*.3f,0};}
      }
      else if(c.ball==1&&!c.ball_home&&c.ball_t>=15){c.ball=4;c.ball_t=0;c.bv={c.bv.x*.3f,0};}
      else if(c.ball==3&&(c.ball_t>=21||std::abs(c.bp.x-f.p.x)<.3f))c.ball=0;
      else if(c.ball==4&&(c.ball_t>=12||c.bp.y<=pvs_ground(a,c.bp.x,c.bp.y+.1f).y))c.ball=0;
    }
    if(c.ball_life>=42)c.ball=0;
  }
  if(!on){c.mode=0;c.at=pvs_home(s,f);c.relay=0;return;}
  ++c.quiet;
  if(c.flinch>0)--c.flinch;
  const glm::vec2 home=pvs_home(s,f);
  if(c.mode==0){
    c.at=home;
    if(c.stamina<16&&c.quiet>=90&&c.quiet%20==0)c.stamina=std::min(16.f,c.stamina+1);
  } else if(c.mode==1&&c.timer<0){
    ++c.timer;
  } else if(c.mode==1||c.mode==4){
    const glm::vec2 span=pvs_span(a,c.at);
    const int dir=c.mode==1?c.dir:(home.x<c.at.x?-1:1);
    c.at.x+=dir*(c.mode==1?.15f:.18f);++c.timer;
    const bool edge=c.at.x<span.x||c.at.x>span.y;
    c.at=pvs_ground(a,std::clamp(c.at.x,span.x,span.y),c.at.y+.3f);
    const Impact data=c.mode==1?s.profiles[f.profile].specials[0].impact:Impact{5,4,4,30};
    const int n=pvs_strike(s,i,c.roll_mask,c.at,.3f,0.f,.62f,data,dir,Action::Special);
    if(c.mode==1)c.roll_hits+=n;else c.call_hits+=n;
    if(c.mode==1&&(c.timer>=c.len||edge)){c.mode=2;c.age=0;c.timer=0;++c.posts;}
    else if(c.mode==4&&(std::abs(home.x-c.at.x)<=.2f||edge||c.timer>=120)){c.mode=0;++c.homes;}
  } else if(c.mode==2){
    if(!c.relay&&++c.age>=420){c.mode=3;++c.expired;}
  } else if(c.mode==3||c.mode==8){
    const float speed=c.mode==3?.1f:.12f;
    const float dx=home.x-c.at.x;
    if(std::abs(dx)<=speed){c.mode=0;c.at=home;++c.homes;}
    else c.at=pvs_ground(a,c.at.x+(dx<0?-speed:speed),c.at.y+.3f);
  } else if(c.mode==5){
    const float u=float(++c.timer)/36.f;
    c.at=glm::mix(c.from,c.to,std::min(u,1.f))+glm::vec2(0,1.2f*std::sin(3.14159f*std::min(u,1.f)));
    if(c.timer>=36){c.at=c.to;c.mode=6;c.timer=300;c.hum_used=false;++c.naps;}
  } else if(c.mode==6){
    if(--c.timer<=0){c.mode=7;c.timer=24;}
  } else if(c.mode==7){
    if(--c.timer<=0){c.mode=8;c.stamina=8;}
  }
  if(c.relay){
    ++c.relay_t;
    if(c.mode!=2)c.relay=0;
    else if(c.relay==1){
      if(c.relay_t>=16&&c.relay_t<19)c.relay_hits+=pvs_strike(s,i,c.relay_mask,c.at+glm::vec2(c.dir*.45f,0),.42f,0.f,.9f,{6,5,7,38},c.dir,Action::Tilt);
      if(c.relay_t>=34){c.relay=0;c.cool=45;}
    } else {
      if(c.relay_t>=18&&c.relay_t<22)c.relay_hits+=pvs_strike(s,i,c.relay_mask,c.at+glm::vec2(0,.3f),.45f,0.f,1.5f,{5,4,6,88},0,Action::Tilt);
      if(c.relay_t>=40){c.relay=0;c.cool=45;}
    }
    if(c.relay&&f.damage_at==s.ticks&&c.relay_t<(c.relay==1?16:18))c.relay=0;
  }
}
void pvs_end(State& s){
  for(int i=0;i<int(s.fighters.size());++i)if(pvs_is(s,s.fighters[i]))pvs_reset(s,i);
}
int pvs_landing(const Fighter& f){
  static constexpr int lag[5]={9,11,12,7,16};
  if(f.action==Action::Air)return lag[std::clamp(f.variant,0,4)];
  if(f.action==Action::Special&&f.variant==0&&f.pvs.nsp==2)return 10;
  if(f.action==Action::Special&&f.variant==1)return 8;
  return 14;
}
bool pvs_recover(State& s,int seat,Input& out){
  auto& f=s.fighters[seat];
  if(f.grounded||f.hang||f.stun||f.helpless||f.action!=Action::Neutral)return false;
  const auto& a=s.arenas[s.arena];
  const float off=std::abs(f.p.x)-a.ground.back().right;
  const int home=f.p.x>0?-1:1;
  if(off<=0||f.p.y>-.4f||f.v.y>=0)return false;
  if(f.air_jumps){out={};out.x=home;out.jump=!f.prev.jump;return out.jump;}
  if(!f.pvs.air_used&&!f.prev.special){out={};out.x=home;out.y=1;out.special=true;return true;}
  return false;
}
bool pvs_bot(State& s,int seat,int target,int roll,Input& d){
  auto& f=s.fighters[seat];auto& c=f.pvs;const auto& b=s.fighters[target];
  if(f.action!=Action::Neutral||f.stun||!f.grounded)return false;
  const glm::vec2 gap=b.p-f.p;const float dist=std::abs(gap.x);const int side=gap.x<0?-1:1;
  if(f.meter>=100&&s.on("signature_meter")&&dist<2.2f&&std::abs(gap.y)<.8f&&!f.prev.signature){d={};d.signature=true;d.x=side;return true;}
  if(!s.on("fighter_companion"))return false;
  auto press=[&](int x,int y,bool Input::*button){
    if(f.prev.*button){d={};return true;}
    d={};d.x=x;d.y=y;d.*button=true;return true;
  };
  const float mochi=std::abs(b.p.x-c.at.x),ahead=(c.at.x-f.p.x)*f.facing;
  if(c.mode==2){
    if(mochi<1.5f||c.stamina<=6)return press(0,-1,&Input::special);
    if(pvs_ready(c)){
      const float swat=(b.p.x-c.at.x)*f.facing;
      if(ahead>=1.5f&&swat>-.2f&&swat<1.1f&&std::abs(b.p.y-c.at.y)<.8f)return press(f.facing,0,&Input::attack);
      if(std::abs(c.at.x-f.p.x)>=1.5f&&mochi<.6f&&b.p.y-c.at.y>.3f&&b.p.y-c.at.y<1.6f)return press(0,1,&Input::attack);
      if(f.facing==side&&ahead>0&&ahead<=4.2f&&gap.x*f.facing<ahead&&roll<40)return press(f.facing,0,&Input::special);
    }
    return false;
  }
  if(c.mode==0){
    if(c.stamina<=10&&c.snack==0&&dist>3.f&&roll<15)return press(0,-1,&Input::special);
    if(f.facing==side&&dist>1.6f&&dist<4.f&&std::abs(gap.y)<.8f&&roll<30)return press(0,0,&Input::special);
    return false;
  }
  if(c.mode==6&&dist>3.f&&!c.hum_used&&roll<20)return press(0,-1,&Input::special);
  return false;
}
