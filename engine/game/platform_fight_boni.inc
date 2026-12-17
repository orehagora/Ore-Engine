bool boni_is(const State& s,const Fighter& f){return s.profiles[f.profile].scarf_pin();}
glm::vec2 boni_hand(const Fighter& f){return f.p+glm::vec2(f.facing*.2f,.55f);}
bool boni_solid(const Arena& a,glm::vec2 q){
  for(const auto& g:a.ground)if(over(g,q.x)){const float y=floor_at(g,q.x);if(q.y<=y+.02f&&q.y>y-3.f)return true;}
  for(const auto& g:a.shelves)if(over(g,q.x)&&std::abs(q.y-floor_at(g,q.x))<.06f)return true;
  return false;
}
bool boni_on_top(const Arena& a,glm::vec2 q){
  for(const auto& g:a.ground)if(over(g,q.x)&&std::abs(q.y-floor_at(g,q.x))<.06f)return true;
  for(const auto& g:a.shelves)if(over(g,q.x)&&std::abs(q.y-floor_at(g,q.x))<.06f)return true;
  return false;
}
glm::vec2 boni_goal(const State& s,const Fighter& f){
  const auto& c=f.boni;
  if(c.pin==2&&c.foe>=0){const auto& b=s.fighters[c.foe];const float side=b.p.x<f.p.x?1.f:-1.f;return {b.p.x+side*.6f,b.p.y};}
  glm::vec2 g=c.at;
  for(const auto& q:s.arenas[s.arena].ground)
    if(g.x>=q.left-.3f&&g.x<=q.right+.3f){
      const float top=floor_at(q,std::clamp(g.x,q.left,q.right));
      if(g.y<=top+.05f&&g.y>top-.9f)g={std::clamp(g.x,q.left+.25f,q.right-.25f),top};
    }
  return g;
}
void boni_spend(BoniState& c){c.pin=0;c.foe=-1;c.age=0;c.life=0;}
void boni_release(BoniState& c,int cool){boni_spend(c);c.cool=std::max(c.cool,cool);++c.releases;}
void boni_throw(State& s,int i,float deg,float len,bool up){
  auto& f=s.fighters[i];auto& c=f.boni;
  const bool on=s.on("fighter_scarf_pin");
  const float r=glm::radians(deg);
  const glm::vec2 from=boni_hand(f),dir{f.facing*std::cos(r),std::sin(r)};
  const auto& a=s.arenas[s.arena];
  c.hit_rival=false;
  const int step=up?3:std::clamp(f.frame-f.move.start,0,3);
  for(float d=!up&&step?step*len*.25f+.05f:.1f;d<=len*.25f*(step+1)+1e-3f;d+=.05f){
    const glm::vec2 q=from+dir*d;
    for(int j=0;j<int(s.fighters.size());++j){
      auto& b=s.fighters[j];
      if(&b==&f||!enemy(f,b))continue;
      const auto& qp=s.profiles[b.profile];
      if(std::abs(q.x-b.p.x)>qp.width*.5f+.08f||q.y<b.p.y-.05f||q.y>b.p.y+qp.height)continue;
      c.hit_rival=true;
      if(b.shield){b.shield_hp-=1;f.move.total+=6;c.cool=30+f.move.total-f.frame;++c.bounces;cue(s,"hit_light");return;}
      hit(s,i,j,up?Impact{3,3,3,80}:Impact{2,3,0,45},f.facing,Action::Special);
      b.stun=std::max(b.stun,6);
      if(up)return;
      f.move.total=28;
      if(on){c.pin=2;c.foe=j;c.at=b.p+glm::vec2(0,qp.height*.5f);c.age=0;c.life=90;++c.pins;}
      return;
    }
    if(boni_solid(a,q)){
      if(!on)break;
      c.pin=1;c.foe=-1;c.at=q;c.age=0;c.life=150;++c.pins;cue(s,"hit_light");
      if(up){c.hoist=true;c.target=boni_goal(s,f);++c.hoists;boni_spend(c);}
      else f.move.total=28;
      return;
    }
  }
  if(!up&&step==3){c.cool=30+f.move.total-f.frame;++c.misses;}
}
bool boni_attack(State& s,Fighter& f,Action action,Move& m,int variant){
  auto& c=f.boni;const auto& p=s.profiles[f.profile];
  const bool on=s.on("fighter_scarf_pin");
  const int v=variant;
  if(action==Action::Jab){const Move a[]={{3,2,13,p.reach[0],{1.2f,2,0,40}},{3,2,15,p.reach[0],{1.2f,2,0,40}},{5,3,26,p.reach[0],{2.8f,5,8,45}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Dash){m={9,6,34,p.reach[2],{4,4,6,40}};return true;}
  if(action==Action::Tilt){const Move a[]={{8,3,27,p.reach[1],{4.5f,5,8,40}},{7,4,28,.8f,{4,6,9,84}},{5,3,22,1.2f,{3,3,5,70}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Air){const Move a[]={{6,8,34,p.reach[4],{3.5f,4,6,40}},{9,4,34,p.reach[5],{4.5f,5,9,45}},{8,4,32,p.reach[5],{6,6,10,40}},{7,3,26,.9f,{3.5f,5,6,88}},{12,4,42,.7f,{5,4,6,-90}}};m=a[std::clamp(v,0,4)];return true;}
  if(action==Action::Heavy){const Move a[]={{16,5,48,p.reach[3],{8,7,13,40}},{13,6,46,.6f,{7.5f,7,12,88}},{12,11,50,1.6f,{5.5f,5,9,40}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Grab){m={8,2,34,p.reach[6],{}};return true;}
  if(action==Action::Signature){m={20,6,100,1.6f,{4,3,0,40}};c.sig_mask=0;c.sig_miss=false;return true;}
  if(action!=Action::Special)return true;
  if(v==0){
    if(c.pin){
      if(!on||c.age<6)return false;
      if(!f.grounded&&c.air_used)return false;
      if(!f.grounded)c.air_used=true;
      c.mode=1;c.arrive=-1;++c.reels;
      m={8,0,34,0,{}};
      return true;
    }
    if(c.cool>0)return false;
    c.mode=0;c.aim=0;c.hit_rival=false;++c.tacks;
    m=p.specials[0];
    return true;
  }
  c.mode=0;c.arrive=-1;c.hoist=c.snap=c.hush=c.lash=false;
  if(v==1){
    if(on&&c.pin==1&&glm::length(c.at-f.p)<=2.6f){c.lash=true;c.lash_at=c.at;++c.lashes;boni_spend(c);}
    m=p.specials[1];
    return true;
  }
  if(v==2){
    if(!f.grounded&&c.air_used)return false;
    if(!f.grounded)c.air_used=true;
    m=p.specials[2];
    if(on&&c.pin==1&&glm::length(c.at-f.p)<=3.2f){c.hoist=true;c.target=boni_goal(s,f);++c.hoists;boni_spend(c);}
    return true;
  }
  if(on&&c.pin){c.snap=true;m={9,3,34,3.2f,{4,4,6,40}};return true;}
  c.hush=true;m=p.specials[3];
  return true;
}
void boni_throw_move(Fighter& f,int d){
  static constexpr int start[]={13,18,14,17},total[]={33,38,34,37};
  static constexpr Impact data[]={{4,5,9,35},{5,6,10,40},{3.5f,5,9,90},{3,3,5,80}};
  d=std::clamp(d,0,3);
  f.move.start=start[d];f.move.total=total[d];f.move.active=1;f.move.impact=data[d];
}
void boni_pummel(State& s,Fighter& f){
  auto& c=f.boni;
  if(c.pulse==1&&f.pummel==19){f.pummel=12;c.pulse=2;}
  if(c.pulse!=2||f.pummel>10||f.caught<0)return;
  auto& b=s.fighters[f.caught];
  if(s.on("percent"))b.percent+=1.f;
  f.dealt+=1.f;c.pulse=0;cue(s,"hit_light");
}
void boni_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.boni;const int t=f.frame,v=f.variant;
  if(f.action==Action::Taunt&&t<=1){static constexpr int n[]={42,54,60};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Throw&&v==1&&t==14)f.facing=-f.facing;
  if(f.action==Action::Signature){f.v={};f.launch={};}
  if(f.action!=Action::Special)return;
  if(v==0&&c.mode==0&&t<f.move.start)c.aim=in.y;
  const bool travel=(v==0&&c.mode==1)||(v==2&&c.hoist);
  if(!travel)return;
  const int from=v==0?8:f.move.start;
  if(c.arrive>=0){f.v.x=0;return;}
  if(t<from){f.v={};f.launch={};return;}
  if(v==0&&!c.pin){c.arrive=t;f.move.total=t+10;f.v={};return;}
  const glm::vec2 goal=v==0?boni_goal(s,f):c.target;
  const glm::vec2 d=goal-f.p;
  const float len=glm::length(d),speed=v==0?.2f:.25f;
  if(len<=speed||t-from>=16){
    if(len<=speed)f.p=goal;
    f.v={};f.launch={};c.arrive=t;
    const bool top=boni_on_top(s.arenas[s.arena],f.p);
    f.move.total=t+(v==2?6:c.pin==2||top?10:6);
    if(v==2)f.recovered=true;
    if(v==0)boni_spend(c);
    return;
  }
  if(std::abs(d.y)>.05f)f.grounded=false;
  f.v=d/len*speed/dt;f.launch={};f.coyote=0;
}
bool boni_frame(const State& s,Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant;
  if(f.action==Action::Signature)return t<26;
  if(f.action==Action::Special)return v==1&&!f.boni.lash;
  if(f.action==Action::Dash&&t>=f.move.start+3)data={2.5f,3,4,40};
  if(f.action==Action::Air&&v==0&&t>=f.move.start+3)data={2,2,3,40};
  if(f.action==Action::Air&&v==4&&t>=f.move.start+2)data={3,3,5,80};
  if(f.action==Action::Heavy){
    if(v==2){
      if(t>=15&&t<20)return false;
      if(t>=20)data={6.5f,6,10,40};
    }
    const float size=1+.3f*f.charge/48.f;
    data.damage=data.damage*(1+.35f*std::min(f.charge,60)/60.f)/size;data.base/=size;
  }
  return true;
}
bool boni_rear(const Fighter& f){return f.action==Action::Heavy&&f.variant==2&&f.frame>=20;}
bool boni_behind(const Fighter& f,glm::vec2 gap,int direction){return boni_rear(f)&&gap.x*direction<=.18f;}
bool boni_target(const State& s,const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant;const float x=std::abs(gap.x),ahead=gap.x*f.facing;
  if(f.action==Action::Heavy&&v==2&&(boni_rear(f)?ahead>.18f:ahead<-.18f))return false;
  if(f.action==Action::Tilt&&v==0&&x<.9f)data={3,4,6,40};
  if(f.action==Action::Air&&v==2&&x<.9f)data={3.5f,4,6,40};
  if(f.action==Action::Air&&v==1&&x<.9f)data={3,3,5,45};
  if(f.action==Action::Heavy&&v==0&&x<1.f){data.damage*=5.5f/8.f;data.base*=5.f/7.f;data.growth=9;}
  if(f.action==Action::Special&&v==1&&x<1.f)data={4,3,5,35};
  return true;
}
void boni_landed(State& s,int i,int j){
  auto& f=s.fighters[i];
  if(f.action==Action::Signature&&j<30)f.boni.sig_mask|=1<<j;
}
void boni_reset(State& s,int i){s.fighters[i].boni=BoniState{};}
float boni_segment(glm::vec2 p,glm::vec2 a,glm::vec2 b){
  const glm::vec2 ab=b-a;
  const float k=glm::dot(ab,ab)>1e-6f?std::clamp(glm::dot(p-a,ab)/glm::dot(ab,ab),0.f,1.f):0.f;
  return glm::length(p-(a+ab*k));
}
bool boni_cut(const State& s,int i){
  const auto& f=s.fighters[i];const auto& c=f.boni;
  const glm::vec2 a=boni_hand(f);
  for(int j=0;j<int(s.fighters.size());++j){
    const auto& o=s.fighters[j];
    if(&o==&f||!enemy(f,o))continue;
    const bool striking=(o.action==Action::Jab||o.action==Action::Tilt||o.action==Action::Dash||o.action==Action::Heavy||o.action==Action::Air||
                         o.action==Action::Special||o.action==Action::Signature)&&o.frame>=o.move.start&&o.frame<o.move.start+o.move.active&&o.move.impact.damage>0;
    if(!striking)continue;
    const int dir=o.action==Action::Air&&o.variant==2?-o.facing:o.facing;
    const float r=std::max(.3f,o.move.reach);
    const glm::vec2 strike=o.p+glm::vec2(dir*r*.6f,s.profiles[o.profile].height*.5f);
    if(boni_segment(strike,a,c.at)<r*.5f+.15f)return true;
  }
  return false;
}
void boni_after(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.boni;
  if(f.action!=Action::Grab||f.caught<0)c.pulse=0;
  if(!active(f)){boni_reset(s,i);return;}
  if(f.grounded||f.hang)c.air_used=false;
  if(c.cool>0)--c.cool;
  if(c.tidy>0)--c.tidy;
  if(c.cut_pose>0)--c.cut_pose;
  const bool on=s.on("fighter_scarf_pin");
  const int t=f.frame,v=f.variant;
  const bool special=f.action==Action::Special;
  if(!special){c.mode=0;c.arrive=-1;c.hoist=c.snap=c.hush=c.lash=false;}
  c.low=special&&v==3&&c.hush&&t>=3;
  if(special&&v==0&&c.mode==0&&!c.hit_rival&&!c.pin&&!c.cool&&t>=f.move.start&&t<f.move.start+4)boni_throw(s,i,c.aim>0?45.f:c.aim<0?-45.f:0.f,2.6f,false);
  if(special&&v==2&&!c.hoist&&t==f.move.start){
    boni_throw(s,i,60.f,2.3f,true);
    if(!c.hoist){f.v.y=std::max(f.v.y,5.f);f.grounded=false;f.coyote=0;}
  }
  if(special&&v==2&&!c.hoist&&t>f.move.start&&!f.grounded)f.helpless=true;
  if(special&&v==3&&c.snap&&t==f.move.start&&c.pin){
    if(c.pin==2&&c.foe>=0){
      auto& b=s.fighters[c.foe];
      const bool guarded=b.shield;
      hit(s,i,c.foe,{4,4,6,40},b.p.x<f.p.x?-1:1,Action::Special);
      if(!guarded)b.stun=std::max(b.stun,14);
    } else
      for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];
        if(&b==&f||!enemy(f,b))continue;
        if(glm::length(b.p+glm::vec2(0,.4f)-c.at)<1.2f)hit(s,i,j,{5,4,6,40},b.p.x<c.at.x?-1:1,Action::Special);
      }
    ++c.snaps;boni_spend(c);cue(s,"launch");
  }
  if(special&&v==1&&c.lash&&t>=f.move.start&&t<f.move.start+f.move.active)
    for(int j=0;j<int(s.fighters.size())&&j<8;++j){
      auto& b=s.fighters[j];
      if(&b==&f||!enemy(f,b)||(f.touched&(1<<j)))continue;
      const float dx=(b.p.x-c.lash_at.x)*f.facing,dy=b.p.y+.4f-c.lash_at.y;
      if(dx<-.3f||dx>2.3f||std::abs(dy)>.8f)continue;
      if(hit(s,i,j,dx>=1.f?Impact{6,5,9,35}:Impact{4,3,5,35},f.facing,Action::Special))f.touched|=uint8_t(1<<j);
    }
  if(c.pin){
    ++c.age;
    if(c.pin==2){
      if(c.foe<0||!active(s.fighters[c.foe]))boni_release(c,30);
      else c.at=s.fighters[c.foe].p+glm::vec2(0,s.profiles[s.fighters[c.foe].profile].height*.5f);
    }
  }
  if(c.pin){
    const bool hurt=f.damage_at==s.ticks;
    if(!on)boni_release(c,0);
    else if(f.shield){boni_release(c,60);c.tidy=8;f.shield=false;f.stun=std::max(f.stun,8);}
    else if(hurt||f.held_by>=0)boni_release(c,30);
    else if(glm::length(c.at-boni_hand(f))>3.2f)boni_release(c,30);
    else if(c.age>=c.life)boni_release(c,30);
    else if(boni_cut(s,i)){++c.cuts;boni_release(c,30);c.cut_pose=18;}
  }
  if(f.action==Action::Signature){
    if(t==26&&!c.sig_mask)c.sig_miss=true;
    static constexpr int beat[]={36,46,56};
    for(int j=0;j<int(s.fighters.size())&&j<30&&c.sig_mask&&t>=26&&t<=68;++j){
      if(!(c.sig_mask&(1<<j)))continue;
      auto& b=s.fighters[j];
      if(!active(b))continue;
      if(t<68){b.p={f.p.x+.9f*f.facing,f.p.y};b.v={};b.launch={};}
      for(int n:beat)if(t==n)hit(s,i,j,{3,2,0,40},f.facing,Action::Signature);
      if(t==68)hit(s,i,j,{8,8,14,45},f.facing,Action::Signature);
    }
  }
}
void boni_end(State& s){
  for(int i=0;i<int(s.fighters.size());++i)if(boni_is(s,s.fighters[i]))boni_reset(s,i);
}
int boni_landing(const Fighter& f){
  static constexpr int lag[5]={9,12,11,8,16};
  if(f.action==Action::Air)return lag[std::clamp(f.variant,0,4)];
  if(f.action==Action::Special&&f.variant==2&&f.boni.hoist)return 6;
  return 14;
}
bool boni_recover(State& s,int seat,Input& out){
  auto& f=s.fighters[seat];
  if(f.grounded||f.hang||f.stun||f.helpless||f.action!=Action::Neutral)return false;
  const auto& a=s.arenas[s.arena];
  const float off=std::abs(f.p.x)-a.ground.back().right;
  const int home=f.p.x>0?-1:1;
  if(off<=0||f.p.y>-.4f||f.v.y>=0)return false;
  if(f.air_jumps){out={};out.x=home;out.jump=!f.prev.jump;return out.jump;}
  if(!f.boni.air_used&&!f.prev.special){out={};out.x=home;out.y=1;out.special=true;return true;}
  return false;
}
bool boni_bot(State& s,int seat,int target,int roll,Input& d){
  auto& f=s.fighters[seat];auto& c=f.boni;const auto& b=s.fighters[target];
  if(f.action!=Action::Neutral||f.stun||(!f.grounded&&!c.pin))return false;
  const glm::vec2 gap=b.p-f.p;const float dist=std::abs(gap.x);const int side=gap.x<0?-1:1;
  if(f.meter>=100&&s.on("signature_meter")&&dist<1.8f&&std::abs(gap.y)<.8f&&!f.prev.signature){d={};d.signature=true;d.x=side;return true;}
  if(!s.on("fighter_scarf_pin"))return false;
  auto press=[&](int y){
    if(f.prev.special){d={};return true;}
    d={};d.y=y;d.special=true;return true;
  };
  if(c.pin){
    if(c.age<14){d={};return true;}
    if(c.pin==2)return press(dist>2.f&&(b.action!=Action::Neutral||std::abs(b.p.x)>s.arenas[s.arena].ground.back().right-.8f)?0:-1);
    if(c.pin==1&&roll<20)return press(0);
    return false;
  }
  if(c.cool>0||f.facing!=side||dist<1.5f||dist>2.6f||std::abs(gap.y)>.8f||roll>=72)return false;
  return press(0);
}
