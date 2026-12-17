int kei_slot(const State& s,const Fighter& f){return int(&f-s.fighters.data());}
void kei_swap(KeiState& c){std::swap(c.q[0],c.q[1]);}
const Move& kei_card_move(int kind){
  static const Move m[]={{14,20,36,1.8f,{3,3,3,50}},{14,28,38,3.f,{5,5,6,45}},{14,110,40,1.5f,{6,5,7,75}},{12,12,34,3.f,{4,0,0,0}},{16,30,44,2.6f,{8,6,9,80}},{10,50,30,.9f,{3,4,5,45}}};
  return m[std::clamp(kind,0,5)];
}
bool kei_attack(State& s,Fighter& f,Action action,Move& m,int variant){
  auto& c=f.kei;const auto& p=s.profiles[f.profile];
  const bool on=s.on("fortune_queue");
  const int v=variant;
  kei_deal(c,kei_slot(s,f));
  if(action==Action::Jab){const Move a[]={{3,2,14,p.reach[0],{2,3,3,70}},{4,2,16,p.reach[0],{2,3,3,70}},{6,3,26,p.reach[0],{3,5,8,40}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Dash){m={8,5,36,p.reach[2],{6,5,6,45}};return true;}
  if(action==Action::Tilt){const Move a[]={{7,3,26,p.reach[1],{6,6,8,40}},{6,4,24,1.f,{6,6,9,84}},{5,3,20,1.f,{4,4,5,80}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Air){
    if(v==3)++c.ups;
    const Move a[]={{5,8,34,p.reach[4],{5,4,6,55}},{7,9,36,p.reach[5],{4,3,3,50}},{8,3,34,p.reach[5],{10,7,10,35}},{6,4,28,1.f,{6,6,9,88}},{13,4,42,.8f,{11,8,6,-90}}};
    m=a[std::clamp(v,0,4)];return true;
  }
  if(action==Action::Heavy){const Move a[]={{16,4,48,p.reach[3],{14,8,10,40}},{12,5,46,1.f,{13,7,9,88}},{11,10,44,p.reach[3],{9,5,8,30}}};m=a[std::clamp(v,0,2)];return true;}
  if(action==Action::Grab){m={7,2,32,p.reach[6],{}};return true;}
  if(action==Action::Signature){m={19,5,64,3.f,{4,0,0,0}};c.sig_mask=0;return true;}
  if(action!=Action::Special)return true;
  c.down=0;c.dry=false;c.card=-1;
  if(v==0){
    if(!on){m=p.specials[0];return true;}
    if(c.ready<=0){m={0,0,22,0,{}};c.dry=true;++c.dries;return true;}
    c.card=c.q[0];m=kei_card_move(c.card);return true;
  }
  if(v==1){m=p.specials[1];return true;}
  if(v==2){if(!f.grounded&&c.air_used)return false;m=p.specials[2];return true;}
  if(!on){m={0,0,22,0,{}};return true;}
  if(c.has_orb){m={14,0,34,0,{}};c.down=2;return true;}
  m=p.specials[3];c.down=(c.orb_cool==0&&(f.grounded||!c.air_orb))?1:3;return true;
}
void kei_throw_move(Fighter& f,int d){
  static constexpr int start[]={11,18,14,17},total[]={30,40,34,38};
  static constexpr Impact data[]={{6,7,6,40},{8,7,8,38},{6,6,10,88},{4,4,0,80}};
  d=std::clamp(d,0,3);
  f.move.start=start[d];f.move.total=total[d];f.move.active=1;f.move.impact=data[d];
}
void kei_pummel(State& s,Fighter& f){
  auto& c=f.kei;
  if(c.pulse==1&&f.pummel==19){f.pummel=14;c.pulse=2;}
  const bool tiger=s.profiles[f.profile].tiger,bee=s.profiles[f.profile].bee||tiger;
  if(c.pulse!=2||f.pummel>(bee?10:11)||f.caught<0)return;
  auto& b=s.fighters[f.caught];
  const float damage=tiger?1.5f:bee?1.f:1.2f;
  if(s.on("percent"))b.percent+=damage;
  f.dealt+=damage;c.pulse=0;cue(s,"hit_light");
}
void kei_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.kei;const int t=f.frame,v=f.variant;
  if(f.action==Action::Taunt&&t<=1){static constexpr int n[]={54,66,60};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Throw&&v==1&&t==15)f.facing=-f.facing;
  if(f.action==Action::Air&&v==1&&t==13)f.touched=0;
  if(f.action==Action::Signature){f.launch={};f.v={};}
  if(f.action!=Action::Special)return;
  if(v==3&&t==8)c.aim=in.y>0?2:in.x*f.facing>0?1:0;
  if(in.shield&&t<f.move.start&&(v==0||v==3)){
    if(v==3&&c.down==1)c.orb_cool=60;
    else f.stun=12;
    clear_move(f);
    return;
  }
  if(v==0&&!f.grounded&&t==1)f.v.x*=.6f;
  if(v==2&&t>=8&&t<26){f.grounded=false;f.coyote=0;f.recovered=true;f.launch={};f.v.y=2.2f/18.f/dt;f.v.x=in.x*1.f/18.f/dt;}
  if(v==2&&t==26&&!f.grounded){f.v.y=std::min(f.v.y,0.f);f.v.x*=.3f;}
}
bool kei_frame(const State& s,Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant;
  if(f.action==Action::Signature)return false;
  if(f.action==Action::Special)return v==1||v==2;
  if(f.action==Action::Dash&&t>=11)data.damage=3;
  if(f.action==Action::Air&&v==0&&t>=8)data.damage=3;
  if(f.action==Action::Air&&v==1){if(t>=9&&t<13)return false;if(t>=13)data={5,5,7,45};}
  if(f.action==Action::Air&&v==2&&t>=10)data.damage=6;
  if(f.action==Action::Air&&v==4&&t>=15)data={7,4,5,70};
  if(f.action==Action::Heavy){
    if(v==2){if(t>=14&&t<18)return false;if(t>=18)data={11,6,9,30};}
    const float size=1+.3f*f.charge/48.f;
    data.damage=data.damage*(1+.2857f*std::min(f.charge,60)/60.f)/size;data.base/=size;
  }
  return true;
}
bool kei_behind(const Fighter& f,glm::vec2 gap,int direction){return f.action==Action::Heavy&&f.variant==2&&f.frame>=18&&gap.x*direction<=.18f;}
bool kei_target(const State& s,const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant;const float x=std::abs(gap.x),ahead=gap.x*f.facing;
  if(f.action==Action::Heavy&&v==2&&(f.frame>=18?ahead>.18f:ahead<-.18f))return false;
  if(f.action==Action::Tilt&&v==0&&x>=.8f)data.damage=8;
  return true;
}
void kei_reset(State& s,int i){
  auto& c=s.fighters[i].kei;
  const auto rng=c.rng;
  c=KeiState{};
  c.rng=rng;
}
void kei_pop_orb(KeiState& c,int cool){c.has_orb=false;c.orb_cool=cool;c.orb_glide=0;}
void kei_struck(State& s,int i,const Impact& data){
  const auto& e=s.fighters[i];
  if(data.damage<=0||e.action==Action::Grab||(!s.on("fortune_queue")&&!s.on("pin_thread")))return;
  const auto& q=s.profiles[e.profile];
  for(int k=0;k<int(s.fighters.size());++k){
    auto& f=s.fighters[k];
    if(k==i||!f.kei.has_orb||!enemy(e,f))continue;
    const glm::vec2 gap=f.kei.orb-(e.p+glm::vec2(0,q.height*.5f));
    const bool pin=s.profiles[f.profile].bee;const float radius=pin?.3f:.4f;
    if(std::abs(gap.x)>e.move.reach+radius||gap.x*e.facing<-.3f||std::abs(gap.y)>q.height*.6f+radius)continue;
    kei_pop_orb(f.kei,pin?0:150);++f.kei.pops;cue(s,"hit_light");
  }
}
KeiCard* kei_slot_card(KeiState& c){for(auto& k:c.cards)if(k.kind<0)return &k;return nullptr;}
void kei_release(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.kei;
  const auto& a=s.arenas[s.arena];
  const int kind=kei_pop(c);
  --c.ready;++c.draws;
  const glm::vec2 hand=f.p+glm::vec2(f.facing*.45f,1.f);
  const float range=kind==4?2.6f:kei_card_move(kind).reach;
  const float ahead=(c.orb.x-f.p.x)*f.facing;
  c.lit=c.has_orb&&ahead>=-.2f&&ahead<=range+.6f&&std::abs(c.orb.y-hand.y)<1.f;
  const glm::vec2 orb=c.orb;
  if(c.lit){kei_pop_orb(c,60);c.ring=24;++c.lits;cue(s,"cell_pick");}
  const bool lit=c.lit;
  auto spawn=[&](glm::vec2 v,int life){KeiCard* k=kei_slot_card(c);if(!k)return k;*k=KeiCard{};k->kind=kind;k->p=hand;k->v=v;k->life=life;k->dir=f.facing;k->lit=lit;return k;};
  if(kind==0){
    const int n=lit?5:3;const float r=(lit?2.4f:1.8f)/20.f;
    for(int k=0;k<n;++k){const float ang=glm::radians((k-(n-1)*.5f)*10.f);if(auto* d=spawn({f.facing*r*std::cos(ang),r*std::sin(ang)},20))d->last=k==n-1;}
  }
  if(kind==1)spawn({f.facing*3.f/28.f,0},56);
  if(kind==2)spawn({f.facing*1.5f/20.f,0},20+(lit?150:90));
  if(kind==3)spawn({f.facing*.25f,0},12);
  if(kind==4){
    float x=f.p.x+f.facing*2.6f;
    if(lit&&std::abs(orb.x-x)<=1.f)x=orb.x;
    if(auto* d=spawn({},30)){d->home=pvs_ground(a,x,f.p.y+.3f);d->v=(d->home-hand)/22.f;}
  }
  if(kind==5)spawn({},lit?90:50);
  cue(s,"launch");
}
void kei_card_tick(State& s,int i,KeiCard& k){
  auto& f=s.fighters[i];auto& c=f.kei;
  ++k.age;
  int n=0;
  const int dir=k.v.x<0?-1:k.v.x>0?1:k.dir;
  if(k.kind==0){
    k.p+=k.v;
    if(k.lit){
      for(int j=0;j<int(s.fighters.size())&&j<30;++j){
        int count=0;
        for(const auto& other:c.cards)if(other.kind==0&&other.lit&&(other.mask&(1<<j)))++count;
        if(count>=4)k.mask|=1<<j;
      }
    }
    n=pvs_strike(s,i,k.mask,k.p-glm::vec2(0,.2f),.15f,0.f,.4f,k.last?Impact{3,5,6,45}:Impact{3,3,3,50},dir,Action::Special);
  } else if(k.kind==1){
    if(k.stage==0){k.p+=k.v;if(k.age>=28){k.stage=1;k.mask=0;}}
    else{
      const glm::vec2 home=f.p+glm::vec2(0,1.f),d=home-k.p;
      if(glm::length(d)<.3f){k.kind=-1;return;}
      k.p+=d*std::min(1.f,(3.f/28.f)/glm::length(d));
    }
    const int before=k.mask;
    n=pvs_strike(s,i,k.mask,k.p-glm::vec2(0,.2f),.18f,0.f,.4f,k.stage==0?Impact{k.lit?6.f:5.f,5,6,45}:Impact{k.lit?8.f:4.f,k.lit?6.f:3.f,k.lit?7.f:4.f,45},k.stage==0?k.dir:-k.dir,Action::Special);
    if(k.stage==1&&k.lit)for(int j=0;j<int(s.fighters.size())&&j<30;++j)if((k.mask&~before)&(1<<j)){auto& b=s.fighters[j];b.p.x+=(f.p.x<b.p.x?-1.f:1.f)*std::min(1.f,std::abs(b.p.x-f.p.x)-.5f);++c.pulls;}
  } else if(k.kind==2){
    if(k.age<=20)k.p+=k.v;
    const float trip=k.lit?1.1f:.8f,blast=k.lit?1.3f:.8f;
    bool near=false;
    for(const auto& b:s.fighters)if(&b!=&f&&enemy(f,b)&&active(b)&&glm::length(b.p+glm::vec2(0,.8f)-k.p)<trip+.4f)near=true;
    if(near||k.age>=k.life){n=pvs_strike(s,i,k.mask,k.p-glm::vec2(0,blast),blast,0.f,blast*2,{k.lit?9.f:6.f,5,7,75},0,Action::Special);k.stage=2;k.life=k.age;}
  } else if(k.kind==3){
    k.p+=k.v;
    const int before=k.mask;
    n=pvs_strike(s,i,k.mask,k.p-glm::vec2(0,.25f),.18f,0.f,.5f,{k.lit?5.f:4.f,0,0,0},k.dir,Action::Special);
    for(int j=0;j<int(s.fighters.size())&&j<30;++j)if((k.mask&~before)&(1<<j)){
      auto& b=s.fighters[j];
      const float pull=k.lit?2.f:1.3f,gap=std::abs(b.p.x-f.p.x);
      b.launch={};b.v={};
      b.p.x+=(f.p.x<b.p.x?-1.f:1.f)*std::min(pull,std::max(0.f,gap-.6f));
      b.stun=std::max(b.stun,k.lit?18:14);++c.pulls;
    }
    if(n)k.age=k.life;
  } else if(k.kind==4){
    if(k.age<=22){k.p+=k.v;k.p.y+=.06f*float(11-k.age);}
    else{
      k.p=k.home;
      const float w=k.lit?.45f:.3f,h=k.lit?2.2f:1.7f;
      n=pvs_strike(s,i,k.mask,k.home,w,0.f,h,k.lit?Impact{11,7,10,80}:Impact{8,6,9,80},0,Action::Special);
    }
  } else if(k.kind==5){
    k.p=f.p+glm::vec2(f.facing*.9f,.8f);
    if(k.age%12==1)k.mask=0;
    n=pvs_strike(s,i,k.mask,k.p-glm::vec2(0,.3f),.3f,0.f,.6f,{k.lit?4.f:3.f,4,5,45},f.facing,Action::Special);
    for(auto& o:s.objects){
      if(k.shots>=(k.lit?2:1))break;
      if(o.life<=0||o.owner<0||o.owner>=int(s.fighters.size())||!enemy(f,s.fighters[o.owner])||glm::length(o.p-k.p)>.5f+o.radius*.5f)continue;
      o.life=0;++k.shots;
    }
  }
  if(n){c.card_hits+=n;c.kind_hits[k.kind]+=n;k.hits+=n;}
  if(k.age>=k.life)k.kind=-1;
}
void kei_after(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.kei;
  if(f.action!=Action::Grab||f.caught<0)c.pulse=0;
  if(!active(f))return;
  kei_deal(c,i);
  const bool on=s.on("fortune_queue");
  const auto& a=s.arenas[s.arena];
  const int t=f.frame,v=f.variant;
  const bool special=f.action==Action::Special;
  if(f.grounded||f.hang){c.air_used=false;c.air_orb=false;if(f.action!=Action::Air)c.ups=0;}
  if(special&&v==2&&!f.grounded)c.air_used=true;
  if(special&&v==2&&!f.grounded&&t>=26)f.helpless=true;
  if(c.lock>0)--c.lock;
  if(c.orb_cool>0)--c.orb_cool;
  if(c.ring>0)--c.ring;
  if(c.orb_flare>0)--c.orb_flare;
  if(f.caught>=0)c.thrown=f.caught;
  if(!special){c.down=0;c.dry=false;}
  if(c.ready<3&&f.stun==0){if(++c.recharge>=KeiState::refill_frames){++c.ready;c.recharge=0;}}
  if(c.ready>=3)c.recharge=0;
  c.full=c.ready>=3&&f.action==Action::Neutral?c.full+1:0;
  if(on&&special&&v==0&&!c.dry&&c.card>=0&&t==f.move.start)kei_release(s,i);
  if(!on&&special&&v==0&&t==f.move.start){int m=0;pvs_strike(s,i,m,f.p+glm::vec2(f.facing*.8f,.8f),.5f,-.3f,.6f,s.profiles[f.profile].specials[0].impact,f.facing,Action::Special);}
  if(on&&special&&v==3&&c.down==1&&t==12){
    static const glm::vec2 spot[]={{1.8f,1.f},{3.2f,1.f},{1.f,1.9f}};
    const glm::vec2 o=spot[std::clamp(c.aim,0,2)];
    c.has_orb=true;c.orb=f.p+glm::vec2(f.facing*o.x,o.y);c.orb_life=360;c.orb_flare=12;c.shoved=false;c.orb_glide=0;
    if(!f.grounded)c.air_orb=true;
    ++c.sets;cue(s,"cell_pick");
  }
  if(on&&special&&v==3&&c.down==2&&t==14&&c.has_orb){kei_pop(c);kei_pop_orb(c,60);++c.burns;++c.eaten;cue(s,"hit_light");}
  if(on&&special&&v==1&&t==9&&c.lock==0){kei_swap(c);c.lock=180;++c.swaps;++c.cuts;}
  if(on&&f.action==Action::Throw&&v==3&&t==17){kei_swap(c);++c.swaps;}
  if(on&&f.action==Action::Tilt&&t==f.move.start&&c.has_orb&&!c.shoved&&std::abs(c.orb.x-f.p.x)<3.5f){
    const float floor=pvs_ground(a,c.orb.x,c.orb.y).y+.3f;
    c.orb_v=v==0?glm::vec2(f.facing*1.5f/12.f,0):v==1?glm::vec2(0,1.5f/12.f):glm::vec2(0,(floor-c.orb.y)/12.f);
    c.orb_glide=12;c.shoved=true;++c.shoves;
  }
  if(f.action==Action::Signature){
    for(int j=0;j<int(s.fighters.size())&&j<30&&t>=19&&t<24;++j){
      auto& o=s.fighters[j];
      if(&o==&f||!enemy(f,o)||!active(o)||(c.sig_mask&(1<<j))||!pvs_box(s,o,f.p+glm::vec2(f.facing*1.5f,0),1.5f,-.2f,1.8f))continue;
      c.sig_mask|=1<<j;hit(s,i,j,{4,0,0,0},f.facing,Action::Signature);
    }
    if(t==23&&c.sig_mask)f.move.total=130;
    for(int j=0;j<int(s.fighters.size())&&j<30&&t>19&&t<=96;++j){
      if(!(c.sig_mask&(1<<j)))continue;
      auto& o=s.fighters[j];
      if(!active(o))continue;
      if(t<96){o.p={f.p.x+f.facing*1.2f,f.p.y};o.v={};o.launch={};}
      if(t>=32&&t<=82&&(t-32)%10==0)hit(s,i,j,{3,0,0,0},f.facing,Action::Signature);
      if(t==96)hit(s,i,j,{10,7,9,45},f.facing,Action::Signature);
    }
  }
  if(c.has_orb){
    if(c.orb_glide>0){c.orb+=c.orb_v;--c.orb_glide;}
    if(--c.orb_life<=0||!on){kei_pop_orb(c,on?60:0);++c.expired;}
    else for(const auto& o:s.objects){
      if(o.life<=0||o.impact.damage<=0||o.owner<0||o.owner>=int(s.fighters.size())||!enemy(f,s.fighters[o.owner]))continue;
      if(glm::length(o.p-c.orb)<.4f+o.radius*.5f){kei_pop_orb(c,150);++c.pops;break;}
    }
  }
  for(auto& k:c.cards)if(k.kind>=0)kei_card_tick(s,i,k);
}
void kei_end(State& s){
  for(int i=0;i<int(s.fighters.size());++i)if(s.profiles[s.fighters[i].profile].fortune)kei_reset(s,i);
}
int kei_landing(const Fighter& f){
  static constexpr int lag[5]={9,11,12,7,17};
  if(f.action==Action::Air&&f.variant==3&&f.kei.ups>=2)return 12;
  if(f.action==Action::Air)return lag[std::clamp(f.variant,0,4)];
  return 14;
}
bool kei_recover(State& s,int seat,Input& out){
  auto& f=s.fighters[seat];
  if(f.grounded||f.hang||f.stun||f.helpless||f.action!=Action::Neutral)return false;
  const auto& a=s.arenas[s.arena];
  const float off=std::abs(f.p.x)-a.ground.back().right;
  const int home=f.p.x>0?-1:1;
  if(off<=0||f.p.y>-.4f||f.v.y>=0)return false;
  if(f.air_jumps){out={};out.x=home;out.jump=!f.prev.jump;return out.jump;}
  if(!f.kei.air_used&&!f.prev.special){out={};out.x=home;out.y=1;out.special=true;return true;}
  return false;
}
bool kei_bot(State& s,int seat,int target,int roll,Input& d){
  auto& f=s.fighters[seat];auto& c=f.kei;const auto& b=s.fighters[target];
  if(f.action!=Action::Neutral||f.stun||!f.grounded)return false;
  kei_deal(c,seat);
  const glm::vec2 gap=b.p-f.p;const float dist=std::abs(gap.x);const int side=gap.x<0?-1:1;
  if(f.meter>=100&&s.on("signature_meter")&&dist<2.6f&&std::abs(gap.y)<.8f&&!f.prev.signature){d={};d.signature=true;d.x=side;return true;}
  if(!s.on("fortune_queue"))return false;
  auto press=[&](int x,int y){
    if(f.prev.special){d={};return true;}
    d={};d.x=x;d.y=y;d.special=true;return true;
  };
  const int top=c.q[0];
  const bool ground=std::abs(gap.y)<.8f;
  const bool fits=(dist<1.8f&&(top==0||top==5))||(dist>=2.f&&dist<=3.2f&&ground&&top==3)||(dist>=2.5f&&dist<=4.f&&top==1)||(dist>4.f&&(top==2||top==4));
  bool incoming=false;
  for(const auto& o:s.objects)if(o.life>0&&o.owner==target&&o.impact.damage>0&&std::abs(o.p.x-f.p.x)<2.5f&&(o.v.x*(f.p.x-o.p.x))>0)incoming=true;
  if(incoming&&top==5&&c.ready>0&&f.facing==side)return press(0,0);
  if(c.ready>0&&f.facing==side&&fits&&roll<45)return press(0,0);
  if(c.ready>0&&f.facing==side&&c.full>=45&&dist<5.f)return press(0,0);
  if(c.has_orb&&!fits&&c.lock>0&&roll<15)return press(0,-1);
  if(!c.has_orb&&c.orb_cool==0&&dist>3.f&&(top==1||top==4||top==3)&&f.facing==side&&roll<20)return press(0,-1);
  if(!fits&&dist>3.f&&c.lock==0&&roll<15)return press(side,0);
  return false;
}
