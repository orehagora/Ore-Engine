bool lim_is(const State& s,const Fighter& f){return s.profiles[f.profile].id=="c_ladylimee";}
int lim_ready(const LimState& c){for(int n=0;n<4;++n)if(c.orbs[n].state==0)return n;return -1;}
int lim_count(const LimState& c,int state){int n=0;for(const auto& o:c.orbs)n+=o.state==state;return n;}
int lim_alive(const LimState& c,int a,int b){int n=0;for(const auto& h:c.shots)n+=h.live&&h.kind>=a&&h.kind<=b;return n;}
int lim_take(LimState& c){const int n=lim_ready(c);if(n>=0){c.orbs[n].state=1;c.orbs[n].wait=0;}return n;}
void lim_queue(const State& s,LimState& c,int slot,int total){
  if(slot<0||slot>3||total<=0)return;
  auto& o=c.orbs[slot];o.state=2;o.total=total;o.wait=total;o.since=s.ticks;
}
glm::vec2 lim_way(int aim,int facing){const float a=aim*.7853982f;return {std::cos(a)*facing,std::sin(a)};}
int lim_aim(int x,int y,int facing){
  if(!x&&!y)return 0;
  const int k=int(std::lround(std::atan2(float(y),float(x*facing))/.7853982f));
  return (k+8)%8;
}
glm::vec2 lim_point(int x,int y,int facing){
  if(!x&&!y)return {float(facing),0.f};
  return glm::normalize(glm::vec2(float(x),float(y)));
}
int lim_object(const State& s,int i,int k){
  const int profile=s.fighters[i].profile;
  for(int n=0;n<int(s.objects.size());++n){const auto& o=s.objects[n];if(o.life>0&&o.maker==i&&o.pose==k+1&&o.source_profile==profile)return n;}
  return -1;
}
void lim_kill(State& s,int i,int k){const int n=lim_object(s,i,k);if(n>=0)s.objects[n].life=0;}
void lim_reset(State& s,int i){
  auto& f=s.fighters[i];
  for(auto& o:s.objects)if(o.maker==i&&o.pose>0&&o.source_profile==f.profile&&o.owner==i&&!o.reflections)o.life=0;
  f.lim=LimState{};
}
const char* lim_contact(const State& s,int i,glm::vec2 at){
  for(const auto& b:s.fighters)if(b.damage_at==s.ticks&&b.attacker==i)return "c_ladylimee_hit";
  for(int j=0;j<int(s.fighters.size());++j){
    const auto& b=s.fighters[j];
    if(j==i||!(b.shield||b.parry_pose))continue;
    const auto& q=s.profiles[b.profile];
    if(glm::length(b.p+glm::vec2(0,q.height*.45f)-at)<1.5f+q.width)return "c_ladylimee_guard";
  }
  return "c_ladylimee_miss";
}
int lim_shot(State& s,int i,int kind,glm::vec2 at,glm::vec2 v,int life,float radius,Impact data,bool pierce){
  auto& f=s.fighters[i];auto& c=f.lim;
  int k=-1;for(int n=0;n<12;++n)if(!c.shots[n].live){k=n;break;}
  if(k<0)return -1;
  auto& h=c.shots[k];h=LimShot{};h.at=at;h.v=v;h.kind=kind;h.life=life;h.live=true;
  Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;o.maker=i;o.pose=k+1;
  o.p=at;o.v=v;o.life=life+2;o.radius=radius;o.impact=data;o.overdrive=pierce;
  s.objects.push_back(o);h.object=int(s.objects.size())-1;
  return k;
}
void lim_finish(State& s,int i,int k,int total){
  auto& c=s.fighters[i].lim;auto& h=c.shots[k];
  lim_kill(s,i,k);
  lim_queue(s,c,h.slot,total);lim_queue(s,c,h.slot2,total);
  h.live=false;h.object=-1;
}
void lim_crest_end(State& s,int i,int total,bool crack,const char* sound){
  auto& c=s.fighters[i].lim;auto& r=c.crest;
  if(!r.live)return;
  lim_queue(s,c,r.slot,total);
  r.live=false;r.locked=false;r.slot=-1;r.surface=-1;r.crack=crack?12:0;
  c.crest_wait=45;
  cue(s,sound);
}
void lim_burst(State& s,int i){
  auto& c=s.fighters[i].lim;const LimCrest r=c.crest;
  const float base=std::atan2(r.point.y,r.point.x);
  for(int n=-1;n<=1;++n){
    const float a=base+n*.3490659f;const glm::vec2 d{std::cos(a),std::sin(a)};
    lim_shot(s,i,6,r.at+d*.7f,d*12.f,24,.18f,{5,4,5,40},false);
  }
  c.burst=12;c.burst_at=r.at;
  lim_crest_end(s,i,60,true,"c_ladylimee_shards");
}
void lim_box(const State& s,const Fighter& e,float& x0,float& x1,float& y0,float& y1){
  const bool own=lim_is(s,e);
  int dir=e.action==Action::Air&&e.variant==2?-e.facing:e.facing;
  if(own&&e.action==Action::Heavy&&e.variant==2&&e.frame>=18)dir=-dir;
  const bool round=(e.action==Action::Air&&e.variant!=1&&e.variant!=2)||(e.action==Action::Special&&e.variant==2)||(e.variant==1&&(e.action==Action::Tilt||e.action==Action::Heavy));
  const float reach=e.move.reach*(e.action==Action::Heavy&&!own?1.f+.3f*e.charge/48.f:1.f);
  const float h=s.profiles[e.profile].height;
  x0=round||dir<0?e.p.x-reach:e.p.x-.18f;
  x1=round||dir>0?e.p.x+reach:e.p.x+.18f;
  y0=e.p.y-.5f;y1=e.p.y+h*(round?1.f:.72f);
}
bool lim_overlap(glm::vec2 c,float r,float x0,float x1,float y0,float y1){
  const float dx=c.x-std::clamp(c.x,x0,x1),dy=c.y-std::clamp(c.y,y0,y1);
  return dx*dx+dy*dy<=r*r;
}
bool lim_attack(State& s,Fighter& f,Action action,Move& m,int variant,int aim){
  auto& c=f.lim;const int v=variant;const float r=m.reach;
  if(action==Action::Jab){const Move a[]={{3,2,14,r,{2,2,0,40}},{4,2,16,r,{2,2,0,40}},{6,3,26,r,{3,5,4,35}}};m=a[std::clamp(v,0,2)];}
  if(action==Action::Dash){m={8,4,36,r,{6,5,5,45}};c.carry=0;}
  if(action==Action::Tilt){const Move a[]={{7,3,26,r,{6,4,5,42}},{6,4,24,r,{5,4,4,80}},{5,3,20,r,{4,3,2,75}}};m=a[std::clamp(v,0,2)];}
  if(action==Action::Heavy){const Move a[]={{17,3,48,r,{13,9,9,38}},{12,4,46,r,{12,9,9,88}},{11,10,44,r,{9,7,7,30}}};m=a[std::clamp(v,0,2)];}
  if(action==Action::Air){const Move a[]={{6,6,28,r,{5,3,3,50}},{9,4,32,r,{6,5,7,38}},{8,3,30,r,{5,5,7,40}},{7,3,26,r,{5,4,5,84}},{12,3,40,r,{8,6,6,-90}}};m=a[std::clamp(v,0,4)];}
  if(action==Action::Grab)m={7,2,32,r,{}};
  if(action==Action::Signature){m={22,51,112,0,{}};c.plan=0;cue(s,"c_ladylimee_crown");}
  if(action!=Action::Special)return true;
  c.mode=0;c.hold=false;c.held_all=true;c.fire_at=0;c.charge=0;c.tier=0;c.aim=0;c.placed=false;
  const bool supply=s.on("fighter_orb_supply");
  if(v==0){
    if(!supply)return false;
    const bool tap=lim_ready(c)>=0&&lim_alive(c,1,1)<3;
    const bool big=s.on("fighter_aimed_charge")&&lim_count(c,0)>=2&&lim_alive(c,2,3)<1;
    if(!tap&&!big){cue(s,"c_ladylimee_empty");return false;}
    m={15,1,38,r,{4,3,4,40}};c.fire_at=15;return true;
  }
  if(v==1){
    if(!supply)return false;
    if(lim_ready(c)<0||lim_alive(c,4,4)>0){cue(s,"c_ladylimee_empty");return false;}
    m={17,1,44,r,{6,4,6,50}};return true;
  }
  if(v==2){
    if(!f.grounded&&c.lifted)return false;
    m={8,20,48,r,{3,5,7,80}};return true;
  }
  if(!supply||(!s.on("fighter_redirect_marker")&&!s.on("fighter_recall")))return false;
  m={14,1,36,r,{}};c.mode=1;
  return true;
}
void lim_throw(Fighter& f,int d){
  static constexpr int start[]={12,18,15,16},total[]={30,40,34,36};
  static constexpr Impact data[]={{6,5,5,38},{8,6,7,40},{5,5,6,85},{4,3,2,85}};
  d=std::clamp(d,0,3);
  f.move.start=start[d];f.move.total=total[d];f.move.active=1;f.move.impact=data[d];
}
void lim_pummel(State& s,Fighter& f){
  auto& c=f.lim;
  if(c.pulse==1&&f.pummel==19){f.pummel=14;c.pulse=2;}
  if(c.pulse!=2||f.pummel>12||f.caught<0)return;
  auto& b=s.fighters[f.caught];
  const float amount=1.f*(1+std::min(.5f,b.ink_coat/120.f));
  if(s.on("percent"))b.percent+=amount;
  f.dealt+=amount;c.pulse=0;cue(s,"hit_light");
}
void lim_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.lim;const int t=f.frame,v=f.variant;
  if(f.action==Action::Taunt&&t<=1){static constexpr int n[]={44,52,60};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Dash&&f.grounded){const float step=t<=11?std::max(0.f,std::min(2.2f/11.f,2.2f-c.carry)):0.f;f.v.x=f.facing*step/dt;c.carry+=step;}
  if(f.action==Action::Throw&&v==1&&t==16)f.facing=-f.facing;
  if(f.action==Action::Signature){f.v={};f.launch={};}
  if(f.action!=Action::Special)return;
  if(v==0){
    if(!c.hold){
      if(t==10&&c.held_all&&s.on("fighter_aimed_charge")&&lim_count(c,0)>=2&&lim_alive(c,2,3)<1){c.hold=true;c.fire_at=0;f.move.total=999;}
      if(!in.special)c.held_all=false;
    }
    if(c.hold&&!c.tier){
      if(in.special&&t<58){c.aim=lim_aim(in.x,in.y,f.facing);c.charge=std::max(1,t-10);if(t-10==40)cue(s,"c_ladylimee_charge_full");}
      else{c.tier=t-10>=40?2:1;c.charge=0;c.fire_at=t+5;f.move.total=t+31;}
    }
    return;
  }
  if(v==2){
    if(t>=8&&t<28){f.grounded=false;f.coyote=0;f.recovered=true;c.lifted=true;f.launch={};f.v.y=3.2f/20.f/dt;f.v.x=in.x*.35f*s.profiles[f.profile].run;}
    if(t==28&&!f.grounded)f.v.y=std::min(f.v.y,0.f);
    if(t>=28&&!f.grounded)f.helpless=true;
    return;
  }
  if(v!=3)return;
  if(t<=12&&!in.special)c.held_all=false;
  c.sx=in.x;c.sy=in.y;
  if(t==12&&c.mode==1){
    if(c.held_all&&s.on("fighter_recall")){
      bool out=c.crest.live;
      for(const auto& h:c.shots)out=out||(h.live&&h.kind>=1&&h.kind<=4&&h.slot>=0);
      c.mode=out?2:3;f.move.total=out?42:22;f.move.start=out?12:-1;f.move.active=out?4:0;
    }else if(!s.on("fighter_redirect_marker")){c.mode=0;f.move.total=t;}
  }
}
bool lim_frame(const State& s,Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant;
  if(f.action==Action::Signature)return false;
  if(f.action==Action::Special)return v==2;
  if(f.action==Action::Dash&&t>=10)data={3,2,0,60};
  if(f.action==Action::Air&&v==0&&t>=9)data.damage=3;
  if(f.action==Action::Air&&v==4&&t>=14)data={8,4,3,75};
  if(f.action==Action::Heavy){
    if(v==2&&t>=14&&t<18)return false;
    if(v==2&&t>=18)data={10,7,8,30};
    if(v<2){
      const float size=1+.3f*f.charge/48.f,full=v==0?18.f:16.f;
      data.damage=(data.damage+(full-data.damage)*std::min(f.charge,60)/60.f)/size;data.base/=size;
    }
  }
  return true;
}
void lim_struck(State& s,int i,const Impact& data){
  const auto& e=s.fighters[i];
  if(data.damage<=0||e.action==Action::Grab)return;
  float x0,x1,y0,y1;lim_box(s,e,x0,x1,y0,y1);
  for(int k=0;k<int(s.fighters.size());++k){
    auto& o=s.fighters[k];
    if(!lim_is(s,o)||!o.lim.crest.live||!lim_overlap(o.lim.crest.at,.7f,x0,x1,y0,y1))continue;
    if(k==i){if(e.action==Action::Heavy&&e.variant==0)lim_burst(s,k);continue;}
    if(e.team==o.team)continue;
    lim_crest_end(s,k,90,true,"c_ladylimee_crest_break");
  }
}
bool lim_behind(const Fighter& f,glm::vec2 gap,int direction){
  return f.action==Action::Heavy&&f.variant==2&&f.frame>=18&&gap.x*direction<=.18f;
}
bool lim_target(const State& s,const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant;const float x=std::abs(gap.x),ahead=gap.x*f.facing;
  const auto& q=s.profiles[s.fighters[j].profile];
  if(f.action==Action::Heavy&&v<2&&x>f.move.reach+q.width*.35f)return false;
  if(f.action==Action::Heavy&&v==2&&f.frame>=18&&ahead>.18f)return false;
  if(f.action==Action::Heavy&&v==1&&x>.6f&&gap.y<.5f)return false;
  if(f.action==Action::Tilt&&v==0&&x>=.85f)data={8,6,7,40};
  if(f.action==Action::Tilt&&v==1&&gap.y<.45f&&x>.5f)return false;
  if(f.action==Action::Tilt&&v==2&&gap.y>.4f)return false;
  if(f.action==Action::Air&&v==1&&x>=.9f)data={9,6,9,38};
  if(f.action==Action::Air&&v==2&&x>=.9f)data.damage=7;
  if(f.action==Action::Air&&v==4&&(gap.y>.4f||x>.3f+q.width*.5f))return false;
  if(f.action==Action::Special&&v==2&&(gap.y>.3f||x>.7f))return false;
  return true;
}
void lim_landed(State& s,int i,int j){
  const auto& b=s.fighters[j];
  cue(s,b.shield||b.parry_pose?"c_ladylimee_guard":"c_ladylimee_hit");
}
void lim_tick(State& s){
  for(int i=0;i<int(s.fighters.size());++i){
    auto& f=s.fighters[i];
    if(!lim_is(s,f))continue;
    auto& c=f.lim;
    for(auto& o:s.objects){
      if(o.life<=0||o.maker!=i||o.pose<=0||o.source_profile!=f.profile||o.owner!=i||o.reflections)continue;
      if(!active(f)||o.pose>12||!c.shots[o.pose-1].live||c.shots[o.pose-1].kind==5)o.life=0;
    }
    if(!active(f))continue;
    for(int k=0;k<12;++k){
      auto& h=c.shots[k];
      if(!h.live||h.kind==5)continue;
      const int n=lim_object(s,i,k);
      if(n<0){
        cue(s,lim_contact(s,i,h.at));
        lim_queue(s,c,h.slot,84);lim_queue(s,c,h.slot2,84);h.live=false;h.object=-1;
        continue;
      }
      auto& o=s.objects[n];
      if(o.owner!=i||o.reflections){
        o.pose=0;
        lim_queue(s,c,h.slot,84);lim_queue(s,c,h.slot2,84);h.live=false;h.object=-1;
        continue;
      }
      h.object=n;
      const int bits=o.touched&~h.mask;
      for(int j=0;j<int(s.fighters.size())&&j<8;++j)
        if(bits&(1<<j))cue(s,s.fighters[j].shield||s.fighters[j].parry_pose?"c_ladylimee_guard":"c_ladylimee_hit");
      h.mask|=o.touched;
    }
  }
  for(int k=0;k<int(s.fighters.size());++k){
    auto& f=s.fighters[k];
    if(!lim_is(s,f)||!active(f)||!f.lim.crest.live)continue;
    const glm::vec2 at=f.lim.crest.at;
    bool broken=false;
    for(const auto& o:s.objects){
      if(o.life<=0||o.impact.damage<=0||o.owner<0||o.owner>=int(s.fighters.size())||s.fighters[o.owner].team==f.team)continue;
      if(glm::length(o.p-at)<.7f+o.radius){broken=true;break;}
    }
    for(int j=0;j<int(s.fighters.size())&&!broken;++j){
      const auto& g=s.fighters[j];
      if(j==k||!lim_is(s,g)||g.team==f.team)continue;
      for(const auto& h:g.lim.shots)if(h.live&&h.kind==5&&glm::length(h.at-at)<.85f)broken=true;
    }
    if(broken)lim_crest_end(s,k,90,true,"c_ladylimee_crest_break");
  }
}
void lim_after(State& s,int i,const std::vector<Surface>& floors,const std::vector<Surface>& previous){
  auto& f=s.fighters[i];auto& c=f.lim;
  for(int* n:{&c.crest_wait,&c.recall,&c.fizzle,&c.bend,&c.burst,&c.chime,&c.crest.crack})if(*n)--*n;
  if(f.action!=Action::Grab||f.caught<0)c.pulse=0;
  if(!active(f)){lim_reset(s,i);return;}
  if(f.damage_at==s.ticks)c.hurt=f.stun;else if(c.hurt)--c.hurt;
  if(f.grounded||f.hang)c.lifted=false;
  if(f.hang||f.damage_at==s.ticks){c.lifted=false;f.recovered=false;}
  const int t=f.frame,v=f.variant;const bool sp=f.action==Action::Special;
  if(!(sp&&v==0)){c.charge=0;c.hold=false;c.fire_at=0;c.tier=0;c.aim=0;}
  if(!(sp&&v==3)){c.mode=0;c.placed=false;}
  if(c.held_slot>=0&&!(sp&&v==3&&c.mode==2)){lim_queue(s,c,c.held_slot,30);c.held_slot=-1;}
  auto& r=c.crest;
  if(r.live&&r.surface>=0){
    const int k=r.surface;
    if(k>=int(floors.size())||floors.size()!=previous.size())lim_crest_end(s,i,90,true,"c_ladylimee_crest_break");
    else r.at+=glm::vec2(floors[k].left-previous[k].left,floors[k].y-previous[k].y);
  }
  if(r.live){
    ++r.age;
    if(!r.locked&&r.age>=12){r.locked=true;cue(s,"c_ladylimee_crest_lock");}
    if(r.age>=300)lim_crest_end(s,i,30,false,"c_ladylimee_crest_fade");
  }
  if(sp&&v==0&&c.fire_at&&t==c.fire_at){
    const bool big=c.tier>0;
    const bool blocked=!s.on("fighter_orb_supply")||(big?lim_count(c,0)<2||lim_alive(c,2,3)>0:lim_ready(c)<0||lim_alive(c,1,1)>=3);
    int k=-1;
    if(!blocked){
      static constexpr Impact data[]={{4,3,4,40},{6,6,6,40},{9,6,9,40}};
      const int kind=big?c.tier+1:1;
      const glm::vec2 d=lim_way(c.aim,f.facing);
      k=lim_shot(s,i,kind,f.p+glm::vec2(0,1.04f)+d*.55f,d*(big?8.f:11.f),big?66:48,kind==1?.22f:kind==2?.3f:.36f,data[kind-1],false);
    }
    if(k<0)cue(s,"c_ladylimee_empty");
    else{auto& h=c.shots[k];h.slot=lim_take(c);if(big)h.slot2=lim_take(c);cue(s,big?"c_ladylimee_bolt_charged":"c_ladylimee_bolt");}
  }
  if(sp&&v==1&&t==17){
    int k=-1;
    if(s.on("fighter_orb_supply")&&lim_ready(c)>=0&&lim_alive(c,4,4)==0)k=lim_shot(s,i,4,f.p+glm::vec2(.4f*f.facing,1.1f),{7.f*f.facing,5.f},90,.3f,{6,4,6,50},false);
    if(k<0)cue(s,"c_ladylimee_empty");
    else{c.shots[k].slot=lim_take(c);cue(s,"c_ladylimee_lob");}
  }
  if(sp&&v==2&&t==8)cue(s,"c_ladylimee_lift");
  if(sp&&v==3){
    if(c.mode==1&&f.started_air&&f.grounded&&t<14){c.mode=0;f.move.total=t;}
    if(c.mode==2&&t==12){
      for(int k=0;k<12;++k){
        auto& h=c.shots[k];
        if(!h.live||h.kind<1||h.kind>4||h.slot<0)continue;
        lim_kill(s,i,k);h.kind=5;h.age=0;h.life=60;h.object=-1;h.bent=false;h.mask=0;h.bounces=0;
      }
      if(r.live){c.held_slot=r.slot;r.slot=-1;lim_crest_end(s,i,0,false,"c_ladylimee_recall");}
      else cue(s,"c_ladylimee_recall");
      c.recall=30;
    }
    if(c.mode==3&&t==12)c.fizzle=10;
    if(c.mode==1&&t==14){
      const int slot=s.on("fighter_redirect_marker")?lim_ready(c):-1;
      if(r.live)lim_crest_end(s,i,30,false,"c_ladylimee_crest_fade");
      else if(slot<0||c.crest_wait)cue(s,"c_ladylimee_empty");
      else{
        r=LimCrest{};
        r.at=f.p+glm::vec2(3.2f*f.facing,1.04f);r.point=lim_point(c.sx,c.sy,f.facing);
        r.port=i%4+1;r.slot=lim_take(c);r.live=true;c.placed=true;
        if(f.grounded)for(int k=0;k<int(floors.size())&&k<int(previous.size());++k){
          if(!over(floors[k],f.p.x)||std::abs(floor_at(floors[k],f.p.x)-f.p.y)>.07f)continue;
          if(floors[k].left!=previous[k].left||floors[k].y!=previous[k].y)r.surface=k;
          break;
        }
        cue(s,"c_ladylimee_crest_place");
      }
    }
    if(c.mode==1&&c.placed&&t>14&&t<=25&&r.live&&!r.locked)r.point=lim_point(c.sx,c.sy,f.facing);
  }
  if(f.action==Action::Signature){
    static constexpr int beat[]={22,32,42,52,62,72};
    static constexpr float lane[]={.3f,1.6f,.9f,.3f,1.6f,.9f};
    for(int n=0;n<6;++n){
      if(t!=beat[n])continue;
      int oldest=-1,live=0;
      for(int k=0;k<12;++k)if(c.shots[k].live&&c.shots[k].kind==7){
        ++live;
        if(oldest<0||c.shots[k].age>c.shots[oldest].age)oldest=k;
      }
      if(live>=2)lim_finish(s,i,oldest,0);
      lim_shot(s,i,7,f.p+glm::vec2(.6f*f.facing,lane[n]),{24.f*f.facing,0.f},36,.45f,n<5?Impact{3,2,0,40}:Impact{8,8,8,40},true);
      cue(s,"c_ladylimee_lance");
    }
  }
  const bool swing=f.action==Action::Jab||f.action==Action::Tilt||f.action==Action::Dash||f.action==Action::Heavy||f.action==Action::Air||(sp&&v==2);
  if(swing&&f.move.active>0&&t==f.move.start+f.move.active&&!f.touched)cue(s,"c_ladylimee_miss");
  const auto& a=s.arenas[s.arena];
  const bool bank=s.on("fighter_bank_shot");
  for(int k=0;k<12;++k){
    auto& h=c.shots[k];
    if(!h.live)continue;
    if(h.kind==5){
      const glm::vec2 home=f.p+glm::vec2(0,1.04f),d=home-h.at;
      if(glm::length(d)<.3f||++h.age>=h.life){
        for(int n:{h.slot,h.slot2})if(n>=0&&n<4)c.orbs[n]=LimOrb{};
        h.live=false;c.chime=20;cue(s,"c_ladylimee_orb_ready");
        continue;
      }
      h.v=glm::normalize(d)*18.f;h.at+=h.v*dt;
      for(int j=0;j<int(s.fighters.size())&&j<30;++j){
        auto& b=s.fighters[j];
        if(!enemy(f,b)||(h.mask&(1<<j)))continue;
        const auto& q=s.profiles[b.profile];
        const glm::vec2 g=b.p+glm::vec2(0,q.height*.45f)-h.at;
        if(std::abs(g.x)>.15f+q.width*.35f||std::abs(g.y)>1.f)continue;
        if(hit(s,i,j,{2,0,0,40},h.v.x<0?-1:1,Action::Special)){h.mask|=1<<j;cue(s,b.shield||b.parry_pose?"c_ladylimee_guard":"c_ladylimee_hit");}
      }
      continue;
    }
    if(++h.age>=h.life){
      const bool quiet=h.mask!=0;
      lim_finish(s,i,k,84);
      if(!quiet)cue(s,"c_ladylimee_miss");
      continue;
    }
    const glm::vec2 was=h.at;
    h.at+=h.v*dt;
    bool gone=h.at.y<a.bottom||std::abs(h.at.x)>a.horizontal;
    if(!gone&&h.kind<=4){
      for(const auto& g:floors){
        if(!over(g,h.at.x))continue;
        const float y=floor_at(g,h.at.x);
        if(was.y<y||h.at.y>=y)continue;
        if(h.kind==4&&!h.bent&&h.bounces<2){h.at.y=y;h.v.y=std::max(3.f,-h.v.y*.45f);++h.bounces;cue(s,"c_ladylimee_bounce");}
        else if(h.kind<4&&bank&&!h.bounces){h.at.y=2*y-h.at.y;h.v.y=-h.v.y;h.v*=.85f;++h.bounces;cue(s,"c_ladylimee_bounce");}
        else gone=true;
        break;
      }
      for(const auto& g:a.ground){
        if(gone)break;
        const bool inside=h.at.x>=g.left&&h.at.x<=g.right,before=was.x>=g.left&&was.x<=g.right;
        if(!inside||before||h.at.y>=floor_at(g,h.at.x)-.05f)continue;
        if(h.kind<4&&bank&&!h.bounces){h.at.x=was.x;h.v.x=-h.v.x;h.v*=.85f;++h.bounces;cue(s,"c_ladylimee_bounce");}
        else gone=true;
      }
    }
    if(gone){lim_finish(s,i,k,84);cue(s,"c_ladylimee_miss");continue;}
    static constexpr float size[]={0,.22f,.3f,.36f,.3f};
    if(h.kind<=4&&!h.bent&&r.live&&r.locked&&glm::length(h.at-r.at)<=.7f+size[h.kind]){
      h.v=r.point*glm::length(h.v);h.at=r.at;h.bent=true;
      c.bend=12;c.bend_at=r.at;cue(s,"c_ladylimee_crest_bend");
    }
    if(h.kind==4&&!h.bent)h.v.y-=14.f*dt;
    const int n=lim_object(s,i,k);
    h.object=n;
    if(n>=0){auto& o=s.objects[n];o.p=h.at;o.v=h.v;o.life=h.life-h.age+2;}
  }
  int run=-1;
  for(int n=0;n<4;++n)if(c.orbs[n].state==2&&c.orbs[n].wait<c.orbs[n].total)run=n;
  if(run<0)for(int n=0;n<4;++n)if(c.orbs[n].state==2&&(run<0||c.orbs[n].since<c.orbs[run].since))run=n;
  if(run>=0&&!(c.hurt&&f.stun)){
    auto& o=c.orbs[run];
    if(--o.wait<=0){o=LimOrb{};c.chime=20;cue(s,"c_ladylimee_orb_ready");}
  }
}
void lim_end(State& s){
  for(int i=0;i<int(s.fighters.size());++i)if(lim_is(s,s.fighters[i]))lim_reset(s,i);
}
int lim_landing(const Fighter& f){
  static constexpr int lag[]={8,12,10,6,18};
  if(f.action==Action::Air)return lag[std::clamp(f.variant,0,4)];
  return f.helpless||(f.action==Action::Special&&f.variant==2)?14:0;
}
bool lim_recover(State& s,int seat,Input& out){
  auto& f=s.fighters[seat];auto& c=f.lim;
  if(c.plan){
    const int next=f.frame+1;
    const bool on=f.action==Action::Special&&f.variant==(c.plan==2?0:3);
    if(on&&c.plan==1&&next<=12){out={};out.y=-1;out.special=true;return true;}
    if(on&&c.plan==2&&next<c.plan_t){out={};out.x=c.plan_x;out.y=c.plan_y;out.special=true;return true;}
    if(on&&c.plan==3&&next<=25){out={};out.x=c.plan_x;out.y=c.plan_y;return true;}
    if(!on||next>25)c.plan=0;
    if(on)return false;
  }
  if(f.grounded||f.hang||f.stun||f.helpless||f.action!=Action::Neutral)return false;
  const auto& a=s.arenas[s.arena];
  const float off=std::abs(f.p.x)-a.ground.back().right;
  const int home=f.p.x>0?-1:1;
  if(off<=0||f.p.y>-.4f||f.v.y>=0)return false;
  if(f.air_jumps){out={};out.x=home;out.jump=!f.prev.jump;return out.jump;}
  if(!c.lifted&&!f.recovered&&!f.prev.special){out={};out.x=home;out.y=1;out.special=true;return true;}
  return false;
}
bool lim_bot(State& s,int seat,int target,int roll,Input& d){
  auto& f=s.fighters[seat];auto& c=f.lim;const auto& b=s.fighters[target];
  if(f.action!=Action::Neutral||f.stun||!f.grounded||c.plan)return false;
  const glm::vec2 gap=b.p-f.p;const float dist=glm::length(gap);const int side=gap.x<0?-1:1;
  const bool facing=gap.x*f.facing>0;
  auto press=[&](int x,int y,int plan,int px,int py,int pt){
    if(f.prev.special){d={};c.plan=0;return true;}
    d={};d.x=x;d.y=y;d.special=true;c.plan=plan;c.plan_x=px;c.plan_y=py;c.plan_t=pt;return true;
  };
  auto stick=[](glm::vec2 to,int& x,int& y){
    x=std::abs(to.x)>std::abs(to.y)*.4142f?(to.x<0?-1:1):0;
    y=std::abs(to.y)>std::abs(to.x)*.4142f?(to.y<0?-1:1):0;
  };
  if(f.meter>=100&&s.on("signature_meter")&&facing&&std::abs(gap.y)<1.2f&&dist<10.f&&!f.prev.signature){d={};d.signature=true;return true;}
  const bool supply=s.on("fighter_orb_supply");
  if(supply&&s.on("fighter_recall")&&lim_count(c,1)>=2&&dist<4.f&&press(0,-1,1,0,-1,13))return true;
  if(dist<1.3f){
    d={};
    if(roll<30)d.grab=!f.prev.grab;
    else{d.attack=!f.prev.attack;if(roll<60)d.x=side;}
    return d.grab||d.attack;
  }
  if(!supply)return false;
  const int spare=lim_count(c,0)-(b.percent>100?0:1);
  const auto& r=c.crest;
  const float edge=s.arenas[s.arena].ground.back().right;
  if(s.on("fighter_redirect_marker")&&!r.live&&!c.crest_wait&&spare>=1&&facing&&roll<60){
    const glm::vec2 at=f.p+glm::vec2(3.2f*f.facing,1.04f);
    const bool ledge=std::abs(std::abs(at.x)-edge)<1.5f&&std::abs(b.p.x)>edge&&b.p.x*at.x>0;
    const bool shelf=std::abs(gap.y)>1.2f&&std::abs(gap.x)<6.f;
    const bool lane=std::abs(gap.y)<1.2f&&std::abs(gap.x)>=4.f&&std::abs(gap.x)<=10.f;
    if(ledge||shelf||lane){
      int x,y;stick(b.p+glm::vec2(0,.9f)-at,x,y);
      if(press(0,-1,3,x,y,25))return true;
    }
  }
  if(r.live&&r.locked&&dist>=3.f&&dist<=10.f&&spare>=1){
    const glm::vec2 aim=b.p+glm::vec2(0,.9f)-r.at;
    if(glm::length(aim)>.01f&&glm::dot(r.point,glm::normalize(aim))>.5f){
      const glm::vec2 to=r.at-(f.p+glm::vec2(0,1.04f));
      int x,y;stick(to,x,y);
      if(x||y){
        const glm::vec2 dir=glm::normalize(glm::vec2(float(x),float(y)));
        const float along=glm::dot(to,dir),off=std::abs(to.x*dir.y-to.y*dir.x);
        if(along>0&&off<.6f){
          if(!y&&x==f.facing&&lim_alive(c,1,1)<3&&press(0,0,0,0,0,0))return true;
          if(s.on("fighter_aimed_charge")&&spare>=2&&lim_alive(c,2,3)==0&&press(0,0,2,x,y,11))return true;
        }
      }
    }
  }
  if(dist>=5.f&&dist<=9.f&&std::abs(gap.y)<.6f&&spare>=1&&facing&&lim_alive(c,1,1)<3&&roll<45&&press(0,0,0,0,0,0))return true;
  if(dist>=3.f&&dist<7.f&&spare>=1&&facing&&lim_alive(c,4,4)==0&&roll<15&&press(f.facing,0,0,0,0,0))return true;
  return false;
}
