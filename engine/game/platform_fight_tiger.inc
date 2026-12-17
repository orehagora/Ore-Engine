bool tiger_attack(State& s,Fighter& f,Action a,Move& m,int v){
  const auto& p=s.profiles[f.profile];auto& c=f.tiger;
  if(a==Action::Jab){
    const Move moves[]={{4,2,16,p.reach[0],{2,2,0,75}},{5,2,18,p.reach[0],{2,2,0,75}},{8,3,34,p.reach[0],{5,5,7,45}}};
    m=moves[std::clamp(v,0,2)];
  }
  if(a==Action::Dash)m={8,7,40,p.reach[2],{9,6,6,45}};
  if(a==Action::Tilt){
    const Move moves[]={{9,3,30,p.reach[1],{8,5,8,38}},{7,4,28,p.reach[1],{7,5,9,88}},{6,3,22,p.reach[1],{5,3,4,70}}};
    m=moves[std::clamp(v,0,2)];
  }
  if(a==Action::Air){
    const Move moves[]={{6,7,32,p.reach[4],{7,4,7,55}},{11,4,38,p.reach[5],{10,5,9,40}},{9,4,34,p.reach[5],{11,5,10,145}},{8,4,30,p.reach[5],{7,4,8,90}},{16,4,50,p.reach[5],{13,6,9,270}}};
    m=moves[std::clamp(v,0,4)];
  }
  if(a==Action::Heavy){
    const Move moves[]={{20,4,56,p.reach[3],{16,8,12,38}},{15,5,52,p.reach[3],{14,7,10,90}},{13,12,54,p.reach[3],{11,6,9,40}}};
    m=moves[std::clamp(v,0,2)];
  }
  if(a==Action::Grab)m={8,2,36,p.reach[6],{}};
  if(a==Action::Signature){m={24,44,108,1.2f,{4,0,0,0}};c.carried=c.mask=0;}
  if(a!=Action::Special)return true;
  m=p.specials[v];
  if(!v)c.hold=0;
  if(v==1){if(!f.grounded&&c.air)return false;f.pvs.air_used=!f.grounded;}
  if(v==2&&f.recovered)return false;
  if(v==3&&(c.mend||c.crack))return false;
  return true;
}
void tiger_throw(Fighter& f,int d){
  static constexpr Move moves[]={{14,1,36,0,{8,6,7,40}},{21,1,44,0,{10,7,8,145}},{16,1,38,0,{6,5,8,88}},{18,1,40,0,{6,3,2,80}}};
  f.move=moves[std::clamp(d,0,3)];
}
void tiger_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.tiger;int t=f.frame,v=f.variant;
  if(f.action==Action::Taunt){static constexpr int n[]={46,54,58};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Dash&&t<=17)f.v.x=t<17?f.facing*2.4f/16/dt:0;
  if(f.action==Action::Throw&&v==1&&t==17)f.facing=-f.facing;
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Signature){f.v.x=t>=20&&t<68?f.facing*4.5f/48/dt:0;}
  if(f.action!=Action::Special)return;
  if(!v){
    f.v.x=0;
    if(in.shield&&t<=14){clear_move(f);f.stun=t<10?8:18;c.exposed=t<10?0:18;return;}
    if(t==14&&in.special&&c.hold<41){++c.hold;--f.frame;}
    float q=c.hold/41.f;f.move.impact={6+9*q,6+3*q,7+4*q,50};
  }
  if(v==1&&t>=6&&t<=22){
    if(f.pvs.air_used)c.air=true;
    float dx=t==22?0.f:f.facing*(f.pvs.air_used?2.f:3.f)/16;
    if(!f.pvs.air_used){auto span=pvs_span(s.arenas[s.arena],f.p);dx=std::clamp(f.p.x+dx,span.x,span.y)-f.p.x;}
    f.v.x=dx/dt;
  }
  if(v==2&&t>=9&&t<25){f.grounded=false;f.coyote=0;f.recovered=true;f.launch={};f.v={f.facing*.4f/16/dt,2.2f/16/dt};}
  if(v==2&&t==25){f.v={};f.helpless=true;}
  if(v==3){
    if(in.shield&&t<30){clear_move(f);return;}
    if(t==30){c.strain=std::max(0.f,c.strain-12);c.mend=121;cue(s,"cell_pick");}
  }
}
bool tiger_target(const Fighter& f,glm::vec2 gap,Impact& data){
  int v=f.variant,t=f.frame;float x=std::abs(gap.x);
  if(f.action==Action::Dash&&t>=11)data={6,4,4,50};
  if(f.action==Action::Tilt&&!v&&x>=1.10f)data.damage=10;
  if(f.action==Action::Air){
    if(!v&&t>=9)data.damage=5;
    if((v==1||v==2)&&x<1.05f)data.damage=8;
    if(v==4&&t>=18)data={8,4,5,70};
  }
  if(f.action==Action::Heavy){
    if(v==2){
      if((gap.x*f.facing<0)!=(t>=22))return false;
      data=t>=22?Impact{10,6,8,140}:Impact{11,6,9,40};
    }else data.damage=v?14.f:16.f*(1.f+.4f*f.charge/60.f);
  }
  if(f.action==Action::Special&&v==1&&x>1.22f)return false;
  return true;
}
void tiger_after(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.tiger;
  if(!active(f))return;
  f.pvs.at=glm::vec2(tiger_heart(f));f.pvs.placed=true;
  if(f.grounded||f.hang)c.air=false;
  if(f.hang||f.stun)f.recovered=false;
  if(c.mend)--c.mend;
  if(c.exposed)--c.exposed;
  if(c.crack){if(!--c.crack)c.strain=0;}
  else if(!tiger_plate(f)&&++c.decay>=8){c.decay=0;c.strain=std::max(0.f,c.strain-1);}
  if(f.action==Action::Signature&&f.frame>=24&&f.frame<68){
    int t=f.frame-24;
    for(int j=0;j<int(s.fighters.size())&&j<8;++j)if(c.carried&(1<<j)){
      auto& b=s.fighters[j];
      if(!active(b)||b.shield||!b.stun||b.attacker!=i||t>=40&&(c.mask&(1<<j))&&t>40){c.carried&=~(1<<j);continue;}
      b.p.x=f.p.x+.78f*f.facing;
    }
    if(t%8==0)c.mask=0;
    if(t%8<4)pvs_strike(s,i,c.mask,f.p+glm::vec2(.4f*f.facing,0),1.05f,0,2.f,t>=40?Impact{8,8,9,40}:Impact{4,0,0,0},f.facing,Action::Signature);
    if(t<40)c.carried|=c.mask;
    else c.carried=0;
  }
}
bool tiger_bot(State& s,int i,int target,int roll,Input& d){
  auto& f=s.fighters[i];const auto gap=s.fighters[target].p-f.p;
  if(f.action==Action::Special&&!f.variant&&f.frame<=13&&f.tiger.hold<14){d={};d.special=true;return true;}
  if(f.action!=Action::Neutral||f.stun||f.prev.special||roll>=25)return false;
  Input u{};u.special=true;
  if(std::abs(gap.x)>4&&f.tiger.strain>=12&&!f.tiger.crack&&!f.tiger.mend)u.y=-1;
  else if(f.tiger.crack||f.tiger.strain>=24){u.special=false;u.shield=true;}
  else if(gap.y>1.2f)u.y=1;
  else if(std::abs(gap.x)>1.1f)u.x=gap.x<0?-1:1;
  d=u;return true;
}
