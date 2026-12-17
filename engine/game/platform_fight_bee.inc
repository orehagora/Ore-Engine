bool bee_attack(State& s,Fighter& f,Action a,Move& m,int v){
  const auto& p=s.profiles[f.profile];auto& c=f.bee;
  if(a==Action::Jab){
    const Move table[]={{2,2,12,p.reach[0],{1.5f,2,0,70}},{3,2,14,p.reach[0],{1.5f,2,0,70}},{8,2,30,p.reach[0],{5,5,6,50}}};
    m=table[std::clamp(v,0,2)];
  }
  if(a==Action::Dash)m={7,4,34,p.reach[2],{8,5,7,45}};
  if(a==Action::Tilt){
    const Move table[]={{8,2,26,p.reach[1],{7,5,9,40}},{6,3,24,p.reach[1],{6,5,8,88}},{5,2,18,p.reach[1],{4,3,3,75}}};
    m=table[std::clamp(v,0,2)];
  }
  if(a==Action::Air){
    const Move table[]={{4,8,28,p.reach[4],{6,4,6,55}},{10,2,32,p.reach[5],{10,6,9,45}},{9,2,30,p.reach[5],{12,7,9,140}},{6,2,22,p.reach[5],{6,4,7,90}},{12,3,44,p.reach[5],{9,5,7,270}}};
    m=table[std::clamp(v,0,4)];
  }
  if(a==Action::Heavy){
    const Move table[]={{18,3,54,p.reach[3],{18,8,10,38}},{14,3,46,p.reach[3],{15,7,10,90}},{12,10,48,p.reach[3],{9,6,8,65}}};
    m=table[std::clamp(v,0,2)];
  }
  if(a==Action::Grab)m={9,2,38,p.reach[6],{}};
  if(a==Action::Signature){m={30,30,110,5,{4,3,0,70}};c.origin=f.p;}
  if(a!=Action::Special)return true;
  m=p.specials[v];
  if(v==0){if(f.kei.orb_cool)return false;c.aim=0;}
  if(v==1){if(!f.grounded&&c.used)return false;c.body=false;c.mask=0;}
  if(v==2&&f.recovered)return false;
  if(v==3){if(!c.pips||!s.on("pin_thread"))return false;c.lift=f.grounded;--c.pips;}
  return true;
}
void bee_throw(Fighter& f,int d){
  static constexpr Move table[]={{13,1,30,0,{6,5,7,40}},{18,1,38,0,{7,5,8,140}},{14,1,32,0,{5,4,8,88}},{16,1,36,0,{3,2,2,80}}};
  f.move=table[std::clamp(d,0,3)];
}
void bee_place(Fighter& f,glm::vec2 at){
  auto& k=f.kei;k.has_orb=true;k.orb=at;k.orb_life=150;++k.sets;
}
void bee_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.bee;auto& k=f.kei;const int t=f.frame,v=f.variant;
  if(f.action==Action::Taunt){static constexpr int n[]={40,50,44};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Dash&&t<=11)f.v.x=t<11?f.facing*1.6f/10/dt:0.f;
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Throw&&v==1&&t==15)f.facing=-f.facing;
  if(f.action==Action::Signature&&t<=60){f.v={};f.launch={};f.p.y=c.origin.y+1.5f*std::min(1.f,t/30.f);}
  if(f.action!=Action::Special)return;
  if(v<2&&in.shield&&t<(v?16:12)){if(!v)k.orb_cool=16;else f.stun=20;clear_move(f);return;}
  if(!v&&t==12&&in.special&&c.aim<24){++c.aim;--f.frame;}
  if(v==1&&t>=16&&t<=24){
    if(t==16){
      c.used=!f.grounded;
      auto delta=k.has_orb?k.orb-f.p:glm::vec2(f.facing*2.4f,0);
      c.goal=f.p+delta*std::min(1.f,4.f/std::max(.01f,glm::length(delta)));
    }
    f.v=t<24?(c.goal-f.p)/float(24-t)/dt:glm::vec2(0);f.launch={};
  }
  if(v==2&&t>=10&&t<26){f.grounded=false;f.coyote=0;f.recovered=true;f.launch={};f.v={in.x/16.f/dt,2.4f/16.f/dt};}
  if(v==2&&t==26){f.v.y=0;f.helpless=true;}
  if(v==3){
    if(t>=8&&t<48&&in.special)f.move.total=t+13;
    if(t<=6){f.v*=float(6-t)/float(7-t);if(c.lift)f.v.y=.1f/dt;}
    else if(t<=48)f.v={};
    if(t>4&&(in.attack||in.jump||in.shield||(!in.special&&f.prev.special))){clear_move(f);f.prev.attack=f.prev.shield=f.prev.jump=false;}
  }
}
bool bee_target(State& s,Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant,t=f.frame;const auto a=f.action;
  const float x=std::abs(gap.x);
  const bool high=(a==Action::Tilt&&v==1)||(a==Action::Heavy&&v==1)||(a==Action::Air&&v>=3);
  bool tip=(high?x<.55f:x>=f.move.reach-.15f)&&t-f.move.start<2;
  if(a==Action::Jab&&v==2&&!tip)data={2,3,3,60};
  if(a==Action::Dash&&!tip)data={3,3,3,55};
  if(a==Action::Tilt){
    if(v==1&&std::abs(gap.x*f.facing-.2f)>.56f)return false;
    static constexpr Impact body[]={{3,3,5,40},{2.5f,3,4,88},{2,2,2,75}};
    if(!tip)data=body[v];
  }
  if(a==Action::Air){
    if(v==0)tip=t<7;
    if(v==3&&j<8){if(f.bee.repeat[j])tip=false;else if(tip)f.bee.repeat[j]=60;}
    if(v==4&&s.fighters[j].grounded)tip=false;
    static constexpr Impact body[]={{2.5f,2,3,60},{4,3,5,45},{5,4,5,140},{2.5f,2,3,90},{3,3,4,80}};
    if(!tip)data=body[v];
  }
  if(a==Action::Heavy){
    if(v==1&&x>.56f)return false;
    if(v==2){
      if((t<20&&gap.x*f.facing<0)||(t>=20&&gap.x*f.facing>0))return false;
      tip=x>=f.move.reach-.15f;
      data=t>=20?Impact{tip?7.f:3.f,5,7,115}:Impact{tip?9.f:4.f,6,8,65};
    }else if(!tip)data=v?Impact{6,4,5,90}:Impact{7,4,5,38};
    data.damage*=1.f+.4f*f.charge/60.f;
    if(v==0)data.damage=std::min(data.damage,25.f);
  }
  return true;
}
void bee_after(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.bee;auto& k=f.kei;
  if(!active(f))return;
  const int t=f.frame,v=f.variant;
  for(auto& n:c.repeat)if(n)--n;
  if(f.grounded&&!(f.action==Action::Special&&v==3)){c.pips=2;c.used=false;}
  if(f.hang||f.stun)f.recovered=false;
  if(k.orb_cool)--k.orb_cool;
  if(k.has_orb){
    const auto& a=s.arenas[s.arena];
    if(--k.orb_life<=0||std::abs(k.orb.x)>a.horizontal||k.orb.y>a.ceiling||k.orb.y<a.bottom)kei_pop_orb(k,0);
    for(const auto& o:s.objects)if(o.life>0&&o.impact.damage>0&&o.owner>=0&&o.owner<int(s.fighters.size())&&enemy(f,s.fighters[o.owner])&&glm::length(o.p-k.orb)<.3f+o.radius*.5f)kei_pop_orb(k,0);
  }
  if(f.caught>=0)k.thrown=f.caught;
  if(f.action==Action::Throw&&v==3&&t==16&&!k.has_orb&&k.thrown>=0&&s.on("pin_thread"))bee_place(f,{s.fighters[k.thrown].p.x,f.p.y});
  if(f.action==Action::Special&&v==0&&t==12&&s.on("pin_thread")){
    bee_place(f,f.p+glm::vec2(f.facing*(.8f+.1f*c.aim),0));cue(s,"cell_pick");
  }
  if(f.action==Action::Special&&v==1&&t>=16&&t<24){
    const bool tip=t>=21;
    for(int j=0;j<int(s.fighters.size());++j){
      auto& b=s.fighters[j];
      if(j==i||!enemy(f,b)||(c.mask&(1<<j))||!pvs_box(s,b,tip?c.goal:f.p,.22f,0,1.1f))continue;
      if(!tip&&pvs_box(s,b,c.goal,.22f,0,1.1f))continue;
      c.mask|=1<<j;
      if(hit(s,i,j,tip?Impact{13,8,10,40}:Impact{4,2,3,60},f.facing,Action::Special))c.body=!tip;
    }
    if(t==23&&!c.body)kei_pop_orb(k,0);
  }
  if(f.action==Action::Signature&&t>=30&&t<60&&(t-30)%6==0){
    int mask=0;int n=(t-30)/6;
    pvs_strike(s,i,mask,c.origin+glm::vec2(f.facing*2.5f+n-2.f,0),.3f,0,1.8f,n==4?Impact{12,7,9,50}:Impact{4,3,0,70},f.facing,Action::Signature);cue(s,"cell_pick");
  }
}
bool bee_bot(State& s,int i,int target,int roll,Input& d){
  auto& f=s.fighters[i];const auto gap=s.fighters[target].p-f.p;
  if(f.action!=Action::Neutral||f.stun||f.prev.special||roll>=24)return false;
  d={};d.special=true;
  if(f.kei.has_orb)d.x=gap.x<0?-1:1;
  else if(!f.grounded&&f.bee.pips)d.y=-1;
  else if(gap.y>1)d.y=1;
  else if(std::abs(gap.x)>3)return false;
  return true;
}
