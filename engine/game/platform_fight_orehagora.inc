void ore_fade(State& s,OrehagoraState& o,glm::vec2 at,int kind){
  o.gone=kind==1?24:12;o.gone_kind=kind;o.gone_at=at;
  if(kind==1)cue(s,"c_orehagora_break");
}
void ore_drop(State& s,int i,int kind){
  auto& o=s.fighters[i].ore;
  if(o.shadow<0)return;
  ore_fade(s,o,o.at,kind);
  o.shadow=-1;o.stored=-1;o.cooldown=90;o.path_len=0;
}
void ore_unrise(State& s,int i,int kind){
  auto& o=s.fighters[i].ore;
  if(o.night<0)return;
  ore_fade(s,o,o.night_at,kind);
  o.night=-1;
}
bool ore_ride(glm::vec2& at,const std::vector<Surface>& floors,const std::vector<Surface>& previous){
  for(size_t k=0;k<previous.size()&&k<floors.size();++k){
    const auto& old=previous[k];
    if(!over(old,at.x)||std::abs(at.y-floor_at(old,at.x))>.07f)continue;
    at.x+=floors[k].left-old.left;at.y+=floors[k].y-old.y;
    return over(floors[k],at.x);
  }
  return false;
}
bool ore_solid(const Arena& a,glm::vec2 q){
  for(const auto& g:a.ground)if(q.x>g.left&&q.x<g.right&&q.y<floor_at(g,q.x)-.05f)return true;
  return false;
}
bool ore_wall(const Arena& a,glm::vec2 from,glm::vec2& to){
  if(ore_solid(a,from))return false;
  const int n=1+int(glm::length(to-from)*20.f);
  glm::vec2 last=from;
  for(int k=1;k<=n;++k){
    const glm::vec2 q=from+(to-from)*(float(k)/float(n));
    if(ore_solid(a,q)){to=last;return true;}
    last=q;
  }
  return false;
}
void ore_struck(State& s,int i,const Impact& data){
  const auto& e=s.fighters[i];
  if(data.damage<=0||e.action==Action::Grab)return;
  const int dir=e.action==Action::Air&&e.variant==2?-e.facing:e.facing;
  const bool circular=(e.action==Action::Air&&e.variant!=1&&e.variant!=2&&e.variant!=5)||(e.action==Action::Special&&e.variant==2)||(e.variant==1&&(e.action==Action::Tilt||e.action==Action::Heavy));
  const float reach=e.move.reach*(1.f+(e.action==Action::Heavy?.3f*e.charge/48.f:0.f));
  for(int k=0;k<int(s.fighters.size());++k){
    const auto& f=s.fighters[k];
    if((f.ore.shadow<0&&f.ore.night<0)||s.profiles[f.profile].id!="c_orehagora"||!enemy(e,f))continue;
    const auto& p=s.profiles[f.profile];
    auto reached=[&](glm::vec2 at){
      const glm::vec2 gap=at-e.p;
      return !((!circular&&gap.x*dir<-.18f)||std::abs(gap.x)>reach+p.width*.35f||gap.y>s.profiles[e.profile].height*(circular?1.f:.72f)||gap.y<-p.height*.7f);
    };
    if(f.ore.shadow>=0&&reached(f.ore.at))ore_drop(s,k,1);
    if(f.ore.night>=0&&reached(f.ore.night_at))ore_unrise(s,k,1);
  }
}
bool ore_exposed(const State& s,int i,glm::vec2 at){
  const auto& f=s.fighters[i];const auto& p=s.profiles[f.profile];
  for(const auto& ob:s.objects){
    if(ob.life<=0||ob.impact.damage<=0||ob.owner<0||ob.owner>=int(s.fighters.size())||s.fighters[ob.owner].team==f.team)continue;
    if(glm::length(ob.p-at-glm::vec2(0,p.height*.5f))<ob.radius+p.width*.5f+.3f)return true;
  }
  return false;
}
bool ore_landing(const State& s,const Fighter& f,int aim,glm::vec2& to){
  const auto& a=s.arenas[s.arena];
  auto floors=a.ground;
  if(s.on("soft_floors"))floors.insert(floors.end(),a.shelves.begin(),a.shelves.end());
  if(s.rules.hazards&&s.on("hazards"))moving(a,s.ticks,floors);
  const glm::vec2 want=f.p+glm::vec2(aim*2.f,2.4f);
  float best=1e9f;
  for(const auto& g:floors){
    if(g.right-g.left<.6f||(f.grounded&&over(g,f.p.x)&&std::abs(floor_at(g,f.p.x)-f.p.y)<.07f))continue;
    const float x=std::clamp(want.x,g.left+.3f,g.right-.3f);
    const glm::vec2 q{x,floor_at(g,x)},d=q-f.p;
    if(d.y<-.3f||d.y>3.6f||std::abs(d.x)>(aim?3.f:1.6f)||d.x*aim<-.3f||ore_solid(a,q+glm::vec2(0,.1f)))continue;
    const float score=glm::length(q-want);
    if(score<best){best=score;to=q;}
  }
  return best<1e9f;
}
void ore_strike(State& s,int i){
  auto& f=s.fighters[i];auto& o=f.ore;const auto& p=s.profiles[f.profile];
  static constexpr float reach[]={1.35f,1.1f,1.15f};
  static constexpr Impact data[]={{4.2f,3.6f,4.8f,35},{3.6f,3.f,4.8f,85},{3.f,2.4f,3.6f,75}};
  const int v=std::clamp(o.stored,0,2),dir=o.stored_facing;
  for(int j=0;j<int(s.fighters.size());++j){
    auto& b=s.fighters[j];if(!enemy(f,b))continue;
    const auto& q=s.profiles[b.profile];
    const glm::vec2 gap=b.p-o.at;const bool circular=v==1;
    if((!circular&&gap.x*dir<-.18f)||std::abs(gap.x)>reach[v]+q.width*.35f||gap.y>p.height*(circular?1.f:.72f)||gap.y<-q.height*.7f)continue;
    if(v==0&&(gap.y<-.5f||gap.y>.6f))continue;
    const int prior=b.stun,was=b.ore.stun_was;const glm::vec2 flung=b.launch;
    if(hit(s,i,j,data[v],dir,Action::Tilt)&&was>0&&b.attacker==i&&b.damage_at==s.ticks){
      b.stun=std::min(b.stun,prior);
      if(glm::length(flung)>glm::length(b.launch))b.launch=flung;
    }
  }
  o.strike=10;o.strike_at=o.at;o.strike_pose=v;o.strike_facing=dir;
  o.shadow=-1;o.stored=-1;o.cooldown=90;o.path_len=0;
}
void ore_travel(State& s,int i){
  auto& f=s.fighters[i];auto& o=f.ore;const auto& a=s.arenas[s.arena];
  glm::vec2 at=f.p;float budget=.4f;bool done=false;
  while(budget>0&&!done){
    const glm::vec2 next=o.step>=0?o.path[o.step]:o.dest;
    const float d=glm::length(next-at);
    const bool reach=d<=budget;
    glm::vec2 to=reach?next:at+(next-at)*(budget/d);
    if(ore_wall(a,at,to)){at=to;done=true;break;}
    at=to;
    if(reach){budget-=d;if(o.step>=0)--o.step;else done=true;}
    else budget=0;
  }
  f.p=at;f.v=f.launch={};f.grounded=false;
  if(!done)return;
  for(const auto& floor:a.ground)if(over(floor,at.x)&&std::abs(floor_at(floor,at.x)-at.y)<.07f)f.grounded=true;
  if(s.on("soft_floors"))for(const auto& floor:a.shelves)if(over(floor,at.x)&&std::abs(floor_at(floor,at.x)-at.y)<.07f)f.grounded=true;
  o.returning=false;o.cast=0;o.path_len=0;o.step=-1;o.arrive=14;f.move.total=f.frame+14;
}
bool ore_attack(State& s,Fighter& f,Action action,Move& m,int variant,int aim){
  auto& o=f.ore;
  if(action==Action::Jab){const Move a[]={{3,2,16,1.f,{2,2,2,70}},{3,2,18,1.f,{2,2,2,60}},{4,3,26,1.15f,{3,5,7,40}}};m=a[std::clamp(variant,0,2)];}
  if(action==Action::Dash)m={7,8,34,1.2f,{7,6,8,50}};
  if(action==Action::Tilt){const Move a[]={{6,3,26,1.35f,{7,6,8,35}},{5,4,26,1.1f,{6,5,8,85}},{5,3,20,1.15f,{5,4,6,75}}};m=a[std::clamp(variant,0,2)];}
  if(action==Action::Heavy){const Move a[]={{18,3,56,1.4f,{15,8,13,38}},{14,5,46,1.15f,{13,8,12,85}},{16,6,48,1.3f,{11,7,11,30}}};m=a[std::clamp(variant,0,2)];}
  if(action==Action::Air){const Move a[]={{5,8,32,.95f,{6,5,8,45}},{7,9,36,1.15f,{5,5,8,40}},{9,6,38,1.2f,{10,7,10,35}},{6,3,30,1.f,{7,6,8,85}},{15,8,44,.9f,{11,6,9,-80}}};m=a[std::clamp(variant,0,4)];}
  if(action==Action::Signature){m={19,54,100,1.2f,{4,0,0,0}};o.locked=0;ore_drop(s,int(&f-s.fighters.data()),2);}
  if(action!=Action::Special)return true;
  if(variant==0){
    if(o.shadow>=0){if(o.stored<0)return false;m={12,0,30,0,{}};o.cast=2;o.flash=12;return true;}
    if(o.cooldown||!f.grounded)return false;
    m={10,0,28,0,{}};o.cast=1;return true;
  }
  if(variant==1){
    if(!f.grounded&&o.slip)return false;
    if(!f.grounded)o.slip=true;
    m={9,16,40,1.f,{8,7,10,40}};o.palm=0;o.slip_run=0;return true;
  }
  if(variant==2){
    if(o.night>=0){m={6,0,20,0,{}};o.cast=6;o.flash=6;return true;}
    glm::vec2 to{};
    if(ore_landing(s,f,aim,to)){
      if(!f.grounded)f.recovered=true;
      m={12,0,24,0,{}};o.cast=5;o.flash=12;o.night=0;o.night_at=to;o.night_facing=aim?aim:f.facing;
      cue(s,"c_orehagora_plant");
      return true;
    }
    m={8,12,48,1.f,{5,6,8,82}};o.cast=0;return true;
  }
  if(o.shadow>=0){
    if(!f.grounded&&f.recovered)return false;
    if(!f.grounded)f.recovered=true;
    o.stored=-1;m={8,0,240,0,{}};o.cast=3;o.flash=8;return true;
  }
  if(!f.grounded)return false;
  m={8,0,28,0,{}};o.cast=4;return true;
}
void ore_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& o=f.ore;const int t=f.frame;
  if(f.action==Action::Signature){
    if(o.locked){f.v.x=0;if(!f.grounded)f.v.y=0;}
    else if(t>=19&&t<27)f.v.x=f.facing*13.f;
    return;
  }
  if(f.action!=Action::Special)return;
  if(f.variant==2&&o.cast==5&&t<12&&!f.grounded){f.v.x=0;f.v.y=std::max(f.v.y,-2.f);}
  if(f.variant==2&&o.cast>=6&&t<6)f.v={};
  if(f.variant==2&&o.cast==5&&t>1&&in.y>0&&fresh(in.special,f.prev.special))o.again=true;
  if(f.variant==2&&!o.cast){
    if(t==8){f.v=glm::normalize(glm::vec2(in.x*.45f,1.f))*12.6f;f.grounded=false;f.recovered=true;f.coyote=0;}
    if(t>=30)f.helpless=true;
  }
  if(f.variant==1&&t>=9&&!o.palm){
    bool blocked=false;
    for(const auto& b:s.fighters){
      if(!enemy(f,b))continue;
      const glm::vec2 g=b.p-f.p;
      if(g.x*f.facing>0&&g.x*f.facing<.7f&&std::abs(g.y)<1.f)blocked=true;
    }
    const float step=std::min(14.f*dt,2.8f-o.slip_run);
    if(blocked||step<=.001f){o.palm=t;f.v={};f.move.total=t+19;}
    else{f.v={f.facing*step/dt,0};o.slip_run+=step;}
  }
  if(f.variant==3&&o.cast==3){
    if(o.returning)f.v={0,.2f};
    else if(t<8){f.v.x=0;if(!f.grounded)f.v.y=std::max(f.v.y,-2.f);}
  }
  if(f.variant==3&&o.cast==4)f.v.x=t>=8&&t<16?-f.facing*9.f:0.f;
}
bool ore_frame(Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant;const auto& o=f.ore;
  if(f.action==Action::Special){
    if(v==0||v==3||(v==2&&o.cast))return false;
    if(v==1)return o.palm&&t>=o.palm&&t<o.palm+3;
  }
  if(f.action==Action::Dash&&t>=11)data={4,4,6,60};
  if(f.action==Action::Air){
    if(v==0&&t>=8)data={3,2,4,45};
    if(v==1){
      if(t<9)data={3,2,3,50};
      else if(t<12)return false;
      else{if(t==12)f.touched=0;data={5,5,8,40};}
    }
    if(v==2&&t>=12)data={6,5,7,40};
    if(v==4&&t>=17)data={7,5,7,60};
  }
  if(f.action==Action::Signature){
    if(t<27){data={4,0,0,0};return true;}
    if(!o.locked)return false;
    for(int h:{36,44,52,60})if(t==h){f.touched=0;data={3,0,0,0};return true;}
    if(t==72){f.touched=0;data={14,9,13,42};return true;}
    return false;
  }
  return true;
}
bool ore_target(const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int t=f.frame,v=f.variant;const float x=std::abs(gap.x);
  if(f.action==Action::Tilt&&v==0&&(gap.y<-.5f||gap.y>.6f))return false;
  if(f.action==Action::Air&&v==2&&t<12&&x>=.75f){data.base+=1;data.growth+=1;}
  if(f.action==Action::Air&&v==3&&(gap.y<.45f||x>.6f))return false;
  if(f.action==Action::Heavy&&v==1&&gap.y<.3f&&x>.55f)return false;
  if(f.action==Action::Heavy&&v==2&&gap.x*f.facing<0)data.damage=12.f*(1+.3f*f.charge/48.f);
  if(f.action==Action::Signature){
    if(t<27)return std::abs(gap.y)<.75f;
    return (f.ore.locked&(1<<j))!=0;
  }
  return true;
}
void ore_landed(State& s,int i,int j){
  auto& f=s.fighters[i];auto& b=s.fighters[j];
  if(f.action!=Action::Signature||b.shield||b.parry_pose||b.attacker!=i||b.damage_at!=s.ticks)return;
  if(f.frame<27)f.ore.locked|=1<<j;
  if(!(f.ore.locked&(1<<j))||f.frame>=72)return;
  b.stun=std::max(b.stun,f.frame<27?30:12);b.launch=b.v={};b.grounded=f.grounded;b.p=f.p+glm::vec2(.85f*f.facing,0);
}
void ore_after(State& s,int i,const std::vector<Surface>& floors,const std::vector<Surface>& previous){
  auto& f=s.fighters[i];auto& o=f.ore;
  if(o.gone)--o.gone;
  if(o.strike)--o.strike;
  if(o.arrive)--o.arrive;
  if(o.cooldown)--o.cooldown;
  if(o.turn)--o.turn;
  if(f.action!=Action::Grab||f.caught<0)o.pulse=0;
  if(!active(f)){o.shadow=-1;o.stored=-1;o.path_len=0;o.cast=0;o.flash=0;o.returning=false;o.locked=0;o.night=-1;o.turn=0;o.flipped=false;return;}
  if(f.grounded||f.hang)o.slip=false;
  if(f.hang)f.recovered=false;
  if(f.grounded||f.hang||f.stun)f.helpless=false;
  if(o.night>=0&&(f.held_by>=0||f.damage_at==s.ticks))ore_unrise(s,i,1);
  if(o.cast&&(f.held_by>=0||!(f.action==Action::Special&&f.variant==(o.cast<3?0:o.cast<5?3:2)))){o.cast=0;o.flash=0;o.returning=false;o.step=-1;}
  if(o.again&&o.cast!=5){
    o.again=false;Move m{};
    if(o.night>=0&&f.action==Action::Neutral&&!f.stun&&!f.helpless&&f.held_by<0&&ore_attack(s,f,Action::Special,m,2,0)){f.started_air=!f.grounded;begin(f,Action::Special,m,2);}
  }
  if(f.action!=Action::Signature)o.locked=0;
  else{
    if(f.frame>=27&&!o.locked)f.move.total=std::min(f.move.total,57);
    if(f.frame<72)for(int j=0;j<int(s.fighters.size());++j)if(o.locked&(1<<j)){
      auto& b=s.fighters[j];
      if(!active(b)){o.locked&=~(1<<j);continue;}
      b.p=f.p+glm::vec2(.85f*f.facing,0);b.v=b.launch={};b.stun=std::max(b.stun,2);
    }
  }
  if(o.shadow>=0&&!ore_ride(o.at,floors,previous))ore_drop(s,i,2);
  if(o.shadow>=0&&ore_exposed(s,i,o.at))ore_drop(s,i,1);
  if(o.night>0&&!ore_ride(o.night_at,floors,previous))ore_unrise(s,i,2);
  if(o.night>=0&&ore_exposed(s,i,o.night_at))ore_unrise(s,i,1);
  if(o.night>=0&&o.cast!=6&&++o.night>=72)ore_unrise(s,i,2);
  if(o.cast==5)o.flash=std::max(0,12-f.frame);
  if(o.cast==6){
    o.flash=std::max(0,6-f.frame);
    if(f.frame>=6){
      o.cast=7;o.flash=0;
      if(o.night>=0){
        f.p=o.night_at;f.v=f.launch={};f.grounded=true;f.coyote=0;f.helpless=false;
        o.night=-1;o.arrive=14;f.move.total=f.frame+14;
        cue(s,"c_orehagora_return");
      }else f.move.total=std::min(f.move.total,f.frame+14);
    }
  }
  if(o.shadow<0)o.flipped=false;
  else if(o.stored>=0&&!o.flipped&&f.action==Action::Special&&f.variant==1&&!o.palm&&std::abs(f.p.y-o.at.y)<.5f){
    const float was=o.last.x-o.at.x,now=f.p.x-o.at.x;
    if(was*now<0||(was!=0&&now==0)){o.stored_facing=-o.stored_facing;o.flipped=true;o.turn=12;cue(s,"parry");}
  }
  if(o.shadow>=0&&++o.shadow>=180)ore_drop(s,i,2);
  if(o.shadow>=0&&o.stored<0&&f.action==Action::Tilt&&f.frame==f.move.start){o.stored=f.variant;o.stored_facing=f.facing;}
  if(o.shadow>=0&&!o.returning){
    o.travel+=glm::length(f.p-o.last);
    if(o.path_len>0&&o.path_len<int(o.path.size())&&glm::length(f.p-o.path[o.path_len-1])>=.1f)o.path[o.path_len++]=f.p;
    if(o.travel>8.f)ore_drop(s,i,2);
  }
  if(o.cast==2){
    o.flash=std::max(0,12-f.frame);
    if(f.frame>=12){if(o.shadow>=0&&o.stored>=0)ore_strike(s,i);o.cast=0;o.flash=0;}
  }
  if(o.cast==3&&!o.returning){
    o.flash=std::max(0,8-f.frame);
    if(f.frame>=8){
      o.flash=0;
      if(o.shadow>=0){
        o.dest=o.at;o.step=o.path_len-1;o.returning=true;o.shadow=-1;o.stored=-1;o.cooldown=90;
        cue(s,"c_orehagora_return");
      }else{f.move.total=std::min(f.move.total,f.frame+14);o.cast=0;}
    }
  }
  if(o.returning)ore_travel(s,i);
  if(o.cast==1&&f.frame>=10){
    if(f.grounded&&o.shadow<0&&!o.cooldown){
      o.shadow=0;o.at=f.p;o.path[0]=f.p;o.path_len=1;o.travel=0;o.stored=-1;o.stored_facing=f.facing;
      cue(s,"c_orehagora_plant");
    }
    o.cast=0;
  }
  o.last=f.p;
}
bool ore_recover(State& s,int seat,Input& out){
  const auto& f=s.fighters[seat];const auto& o=f.ore;const auto& a=s.arenas[s.arena];
  const float edge=a.ground.back().right;
  if(o.night>=0&&f.action==Action::Neutral&&!f.stun&&!f.prev.special){
    const bool off=std::abs(f.p.x)>edge||f.p.y<-.65f;
    bool guarded=false,close=false;
    for(const auto& b:s.fighters)if(enemy(f,b)){guarded|=glm::length(b.p-o.night_at)<1.4f;close|=glm::length(b.p-f.p)<1.8f;}
    if(off?(!guarded||o.night>=60):(!guarded&&(close||o.night>=48))){out={};out.y=1;out.special=true;return true;}
    if(off){out={};out.x=f.p.x>0?-1:1;return true;}
  }
  if(o.shadow<0||f.grounded||f.hang||f.recovered||f.stun||f.helpless||f.action!=Action::Neutral||f.prev.special)return false;
  if(std::abs(o.at.x)>edge-.2f||(std::abs(f.p.x)<edge&&f.p.y>-.65f))return false;
  out={};out.y=-1;out.special=true;
  return true;
}
bool ore_bot(State& s,int seat,int target,int roll,Input& d){
  const auto& f=s.fighters[seat];const auto& o=f.ore;const auto& b=s.fighters[target];const auto& p=s.profiles[f.profile];
  const glm::vec2 gap=b.p-f.p;const float dist=glm::length(gap);const int side=gap.x<0?-1:1;
  auto press=[&](int x,int y){d={};d.x=x;d.y=y;d.special=!f.prev.special;return true;};
  if(f.meter>=100&&dist<1.3f&&std::abs(gap.y)<.6f&&f.facing==side){d={};d.signature=!f.prev.signature;return true;}
  if(o.shadow>=0&&o.stored>=0){
    const glm::vec2 seen=b.p+b.v*.2f-o.at;
    const float reach=o.stored==0?1.35f:o.stored==1?1.1f:1.15f;
    if(std::abs(seen.x)<reach+.3f&&seen.y>-.6f&&seen.y<(o.stored==1?1.5f:.9f)&&(o.stored==1||seen.x*o.stored_facing>-.18f))return press(0,0);
  }
  if(o.shadow>=0&&o.stored>=0&&!o.flipped&&f.grounded&&std::abs(f.p.y-o.at.y)<.3f){
    const float ahead=o.at.x-f.p.x,behind=(b.p.x-o.at.x)*o.stored_facing;
    if(std::abs(ahead)>.25f&&std::abs(ahead)<2.4f&&behind<-.18f&&behind>-1.6f&&std::abs(b.p.y-o.at.y)<.9f)return press(ahead<0?-1:1,0);
  }
  const bool threat=b.action!=Action::Neutral&&b.frame>0&&b.frame<b.move.start;
  if(o.night<0&&o.shadow<0&&f.grounded&&threat&&dist<1.8f&&roll<15)return press(-side,1);
  if(o.shadow>=0&&f.percent>60&&dist<1.6f&&threat&&glm::length(o.at-b.p)>2.5f&&(f.grounded||!f.recovered))return press(0,-1);
  if(o.shadow>=0&&o.stored<0&&f.grounded&&dist<2.8f&&roll<55){
    d={};d.attack=!f.prev.attack;
    if(gap.y>.8f||std::abs(f.v.x)>p.run*.8f)d.y=1;
    else if(dist<1.f&&roll<20)d.y=-1;
    else d.x=side;
    return true;
  }
  if(o.shadow<0&&!o.cooldown&&f.grounded&&dist>1.6f&&dist<5.f&&roll<35)return press(0,0);
  if(dist>1.6f&&dist<2.8f&&std::abs(gap.y)<.5f&&(f.grounded||!o.slip)&&roll<25)return press(side,0);
  return false;
}
