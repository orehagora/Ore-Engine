bool cth_is(const State& s,const Fighter& f){return s.profiles[f.profile].id=="c_ctho";}
int cth_colour(const Fighter& f){
  if(f.action==Action::Heavy&&f.variant==2)return f.frame>=20?1:0;
  if(f.action==Action::Signature&&f.frame<80)return f.frame>=52?1:0;
  return f.cth.polarity;
}
bool cth_floor_move(const Fighter& f){
  const int v=f.variant;
  if(f.action==Action::Dash)return true;
  if(f.action==Action::Tilt)return v!=1;
  if(f.action==Action::Air)return v==1||v==4;
  return f.action==Action::Heavy&&v==2;
}
void cth_fade(CthoPatch& p,int frames){
  if(!p.live||p.fading)return;
  p.fading=true;p.blink=0;p.age=std::max(p.age,300-frames);
}
bool cth_touch(const CthoPatch& p,float x0,float x1,float y0,float y1){
  return p.live&&!p.fading&&x1>=p.at.x-p.width*.5f&&x0<=p.at.x+p.width*.5f&&y1>=p.at.y&&y0<=p.at.y+1.f;
}
bool cth_inside(const CthoPatch& p,glm::vec2 q,float pad=0){
  return std::abs(q.x-p.at.x)<=p.width*.5f+pad&&q.y>=p.at.y-.1f&&q.y<=p.at.y+1.f;
}
void cth_box(const State& s,const Fighter& e,float& x0,float& x1,float& y0,float& y1){
  const bool own=cth_is(s,e);
  const int dir=(e.action==Action::Air&&e.variant==2)||(own&&e.action==Action::Heavy&&e.variant==2&&e.frame>=20)?-e.facing:e.facing;
  const bool circular=(e.action==Action::Air&&e.variant!=1&&e.variant!=2&&e.variant!=5)||(e.action==Action::Special&&e.variant==2)||(e.variant==1&&(e.action==Action::Tilt||e.action==Action::Heavy))||(own&&e.action==Action::Signature);
  const float reach=e.move.reach*(1.f+(e.action==Action::Heavy&&!own?.3f*e.charge/48.f:0.f));
  const float h=s.profiles[e.profile].height;
  x0=circular||dir<0?e.p.x-reach:e.p.x-.18f;
  x1=circular||dir>0?e.p.x+reach:e.p.x+.18f;
  y0=e.p.y-.5f;y1=e.p.y+h*(circular?1.f:.72f);
  if(cth_is(s,e)&&e.action==Action::Air&&e.variant==4){x0=e.p.x-.25f;x1=e.p.x+.25f;y0=e.p.y-2.f;}
}
int cth_surface(const std::vector<Surface>& floors,float x,float top){
  int best=-1;float y=-1e9f;
  for(int k=0;k<int(floors.size());++k){
    if(!over(floors[k],x))continue;
    const float h=floor_at(floors[k],x);
    if(h<=top+.05f&&h>y){y=h;best=k;}
  }
  return best;
}
int cth_slot(const CthoState& c){
  int slot=0;
  for(int n=1;n<3;++n){
    const auto& p=c.patches[n];const auto& q=c.patches[slot];
    const int rank=!p.live?2:p.fading?1:0,best=!q.live?2:q.fading?1:0;
    if(rank>best||(rank==best&&p.age>q.age))slot=n;
  }
  return slot;
}
int cth_free(CthoState& c){
  const int slot=cth_slot(c);
  auto& p=c.patches[slot];
  if(p.live){
    auto& out=!c.leaving.live?c.leaving:!c.leaving2.live?c.leaving2:c.leaving.age>=c.leaving2.age?c.leaving:c.leaving2;
    out=p;cth_fade(out,12);
  }
  p={};
  return slot;
}
bool cth_lay(State& s,int i,float x,float top,float width,int colour,const std::vector<Surface>& floors){
  auto& f=s.fighters[i];auto& c=f.cth;
  const int k=cth_surface(floors,x,top);
  if(k<0||floors[k].right-floors[k].left<.6f){c.lay_wait=std::max(c.lay_wait,18);cue(s,"c_ctho_puff");return false;}
  const auto& g=floors[k];
  width=std::min(width,g.right-g.left);
  x=std::clamp(x,g.left+width*.5f,g.right-width*.5f);
  const int slot=cth_free(c);
  int count=0;
  for(const auto& b:s.fighters)if(cth_is(s,b))for(const auto& p:b.cth.patches)if(p.live&&!p.fading)++count;
  if(count>=8){
    int old=-1;
    for(int n=0;n<3;++n){const auto& p=c.patches[n];if(p.live&&!p.fading&&(old<0||p.age>c.patches[old].age))old=n;}
    if(old>=0)cth_fade(c.patches[old],12);
  }
  auto& p=c.patches[slot];
  p.at={x,floor_at(g,x)};p.width=width;p.colour=colour;p.surface=k;p.port=i%4+1;p.live=true;
  c.lay_wait=36;
  cue(s,colour?"c_ctho_lay_black":"c_ctho_lay_yellow");
  return true;
}
bool cth_attack(State& s,Fighter& f,Action action,Move& m,int variant,int aim){
  auto& c=f.cth;const int v=variant;
  if(action==Action::Jab){const Move a[]={{3,2,14,1.05f,{2,2,0,75}},{4,2,16,1.05f,{2,2,0,75}},{6,3,26,1.05f,{4,5,6,42}}};m=a[std::clamp(v,0,2)];}
  if(action==Action::Dash){m={8,6,36,1.25f,{7,5,6,48}};c.carry=0;}
  if(action==Action::Tilt){const Move a[]={{7,3,26,1.35f,{5,4,8,35}},{6,4,26,1.35f,{6,4,9,88}},{5,3,20,1.35f,{4,3,4,75}}};m=a[std::clamp(v,0,2)];}
  if(action==Action::Heavy){const Move a[]={{16,4,52,1.5f,{14,7,11,38}},{13,5,48,1.5f,{12,6,10,90}},{12,11,50,1.5f,{9,5,8,65}}};m=a[std::clamp(v,0,2)];}
  if(action==Action::Air){const Move a[]={{5,6,30,1.1f,{6,4,7,55}},{9,4,34,1.3f,{7,4,8,50}},{8,4,32,1.3f,{7,5,10,40}},{7,3,26,1.3f,{6,4,8,90}},{14,4,46,1.3f,{11,5,9,-90}}};m=a[std::clamp(v,0,4)];}
  if(action==Action::Grab)m={7,2,32,1.1f,{}};
  if(action==Action::Signature){
    m={24,60,118,5.f,{4,0,0,0}};c.miss=false;c.fs_hit=false;c.fs_mask=0;c.fs_pull=0;
    for(auto& o:s.fighters)if(cth_is(s,o))for(auto& p:o.cth.patches)cth_fade(p,12);
  }
  if(action!=Action::Special)return true;
  c.cancelled=false;
  if(v==0){
    if(!s.on("floor_patch_zones")||(!f.grounded&&!s.on("air_ink_drop")))return false;
    if(c.lay_wait||(!f.grounded&&c.drop)){cue(s,"c_ctho_dry");return false;}
    c.aim=aim==f.facing?1:aim==-f.facing?-1:0;
    m={14,0,38,1.4f,{}};return true;
  }
  if(v==1){
    if(!f.grounded&&c.side_used)return false;
    if(!f.grounded)c.side_used=true;
    c.smear_run=0;
    m={10,12,44,2.f,{6,5,9,45}};return true;
  }
  if(v==2){m={8,14,46,1.2f,{6,4,6,84}};return true;}
  if(!s.on("fighter_polarity")||c.flip)return false;
  m={18,0,32,0,{}};cue(s,"c_ctho_flip");
  return true;
}
void cth_throw(Fighter& f,int d){
  static constexpr int start[]={13,19,14,17},total[]={32,40,34,38};
  static constexpr Impact data[]={{7,5,7,40},{9,6,8,140},{6,5,8,88},{5,3,2,80}};
  d=std::clamp(d,0,3);
  f.move.start=start[d];f.move.total=total[d];f.move.active=1;f.move.impact=data[d];
  if(f.cth.polarity==1){f.move.impact.base*=.7f;f.move.impact.growth*=.85f;}
  f.cth.thrown=f.caught;
}
void cth_pummel(State& s,Fighter& f){
  auto& c=f.cth;
  if(c.pulse==1&&f.pummel==19){f.pummel=12;c.pulse=2;}
  if(c.pulse!=2||f.pummel>10||f.caught<0)return;
  auto& b=s.fighters[f.caught];
  const float amount=1.2f*(1+std::min(.5f,b.ink_coat/120.f));
  if(s.on("percent"))b.percent+=amount;
  f.dealt+=amount;c.pulse=0;cue(s,"hit_light");
}
bool cth_on_floor(const State& s,float x,float y){
  const auto& a=s.arenas[s.arena];
  for(const auto& g:a.ground)if(over(g,x)&&std::abs(floor_at(g,x)-y)<.1f)return true;
  if(s.on("soft_floors"))for(const auto& g:a.shelves)if(over(g,x)&&std::abs(floor_at(g,x)-y)<.1f)return true;
  return false;
}
void cth_pull(State& s,int i){
  auto& f=s.fighters[i];const auto& a=s.arenas[s.arena];const auto& p=s.profiles[f.profile];
  if(!s.on("ledge")||f.regrabs>=(s.on("ledge_regrab")?3:1))return;
  for(int side:{-1,1}){
    const auto& edge=side<0?a.ground.front():a.ground.back();
    const float x=side<0?edge.left:edge.right;
    const glm::vec2 hang{x,floor_at(edge,x)-p.height*.61f};
    if(glm::length(f.p-hang)>1.2f||(f.p.x-x)*side<-.3f)continue;
    if(std::any_of(s.fighters.begin(),s.fighters.end(),[&](const Fighter& k){return k.hang==side;}))continue;
    f.protection=f.regrabs++?0:20;
    f.helpless=false;f.hang=side;f.p=hang;f.v=f.launch={};clear_move(f);cue(s,"ledge");
    return;
  }
}
void cth_motion(State& s,int i,const Input& in){
  auto& f=s.fighters[i];auto& c=f.cth;const int t=f.frame,v=f.variant;
  const bool shield=fresh(in.shield,f.prev.shield);
  if(f.action==Action::Taunt&&t<=1){static constexpr int n[]={44,50,56};f.move.total=n[std::clamp(v,0,2)];}
  if(f.action==Action::Heavy&&t==f.move.start&&in.heavy&&s.on("heavy_charge")&&f.charge>=48&&f.charge<60){--f.frame;++f.charge;}
  if(f.action==Action::Dash&&f.grounded){const float step=t<=13?std::max(0.f,std::min(2.2f/13.f,2.2f-c.carry)):0.f;f.v.x=f.facing*step/dt;c.carry+=step;}
  if(f.action==Action::Air&&v==4&&t>=6&&t<14&&!f.grounded&&c.hover<8){++c.hover;f.v.y=std::max(f.v.y+gravity*dt*.5f,-4.f);}
  if(f.action!=Action::Special)return;
  if(v==0&&t==14&&!c.cancelled)c.lay=true;
  if(v==0&&t<14&&!c.cancelled&&shield){c.cancelled=true;c.lay_wait=std::max(c.lay_wait,18);f.move.total=t;return;}
  if(v==0&&t>=1&&t<14&&in.special)c.aim=in.x==f.facing?1:in.x==-f.facing?-1:0;
  if(v==3){
    if(t<18&&!c.cancelled&&shield){c.cancelled=true;c.flip=30;f.move.total=t+20;}
    if(t==18&&!c.cancelled){c.polarity^=1;c.flip=90;}
    return;
  }
  if(v==1&&t>=10&&t<22&&!c.cancelled){
    if(shield){c.cancelled=true;f.v.x=0;f.move.total=t+22;return;}
    const float len=f.started_air?1.6f:2.4f;
    float step=std::max(0.f,std::min(len/12.f,len-c.smear_run));
    if(!f.started_air&&f.grounded&&!cth_on_floor(s,f.p.x+f.facing*step,f.p.y))step=0;
    f.v.x=f.facing*step/dt;c.smear_run+=step;
    if(f.started_air)f.v.y=0;
  }
  if(v==1&&t==22)f.v.x=0;
  if(v==2){
    const bool black=c.polarity==1;
    if(t>=8&&t<22){f.grounded=false;f.coyote=0;f.recovered=true;f.launch={};f.v.y=(black?2.2f:3.f)/14.f/dt;f.v.x=black?in.x*3.f:0.f;}
    if(t==22&&!f.grounded)f.v.y=std::min(f.v.y,0.f);
    if(t>=22&&!f.grounded)f.helpless=true;
    if(black&&t>=8&&!f.grounded&&s.on("ledge_pull"))cth_pull(s,i);
  }
}
bool cth_frame(const State& s,Fighter& f,Impact& data){
  const int t=f.frame,v=f.variant;const auto& c=f.cth;
  if(f.action==Action::Signature){
    if(t==24||t==52||t==80)f.touched=0;
    if(!((t>=24&&t<32)||(t>=52&&t<60)||(t>=80&&t<84)))return false;
    data=t>=80?Impact{14,6,9,80}:Impact{4,0,0,0};
  }
  if(f.action==Action::Special&&(v==0||v==3))return false;
  if(f.action==Action::Special&&v==1&&c.cancelled)return false;
  if(f.action==Action::Dash&&t>=12)data={4,3,2,60};
  if(f.action==Action::Air&&v==4&&t>=16)data={6,4,5,70};
  if(f.action==Action::Heavy){
    if(v==2&&t>=15&&t<20)return false;
    if(v==2&&t>=20)data={8,3,5,60};
    const float size=1+.3f*f.charge/48.f;
    data.damage*=(1+.4f*f.charge/60.f)/size;data.base/=size;
    if(v==2)return true;
  }
  if(s.on("fighter_polarity")&&cth_colour(f)==1){data.base*=.7f;data.growth*=.85f;}
  return true;
}
void cth_volume(State& s,int i,float x0,float x1,float y0,float y1,int colour,bool floor){
  const auto& e=s.fighters[i];
  const bool smear=cth_is(s,e)&&e.action==Action::Special&&e.variant==1;
  for(int k=0;k<int(s.fighters.size());++k){
    auto& o=s.fighters[k];
    if(!cth_is(s,o))continue;
    auto& c=o.cth;
    if(k==i){
      if(!floor||!s.on("patch_detonation"))continue;
      for(auto& p:c.patches)if(p.armed>=24&&!p.blink&&p.colour!=colour&&cth_touch(p,x0,x1,y0,y1)){p.blink=9;cue(s,"c_ctho_blink");}
      continue;
    }
    if(e.team==o.team||smear)continue;
    for(auto& p:c.patches)if(cth_touch(p,x0,x1,y0,y1)){p.live=false;cue(s,"c_ctho_clear");}
    if(c.drop&&c.drop_at.x>=x0&&c.drop_at.x<=x1&&c.drop_at.y>=y0&&c.drop_at.y<=y1)c.drop=false;
  }
}
void cth_struck(State& s,int i,const Impact& data){
  const auto& e=s.fighters[i];
  if(data.damage<=0||e.action==Action::Grab)return;
  float x0,x1,y0,y1;cth_box(s,e,x0,x1,y0,y1);
  cth_volume(s,i,x0,x1,y0,y1,cth_colour(e),cth_is(s,e)&&cth_floor_move(e));
}
bool cth_target(const State& s,const Fighter& f,int j,glm::vec2 gap,Impact& data){
  const int v=f.variant;const float x=std::abs(gap.x),ahead=gap.x*f.facing;
  const auto& b=s.fighters[j];const auto& q=s.profiles[b.profile];
  if(f.action==Action::Heavy&&x>f.move.reach+q.width*.35f)return false;
  if(f.action==Action::Heavy&&v==2&&f.frame>=20&&ahead>.18f)return false;
  if(f.action==Action::Signature&&f.frame<80&&std::abs(gap.y)>1.f)return false;
  if(f.action==Action::Tilt&&v==0&&x>=1.f)data.damage=7;
  if(f.action==Action::Tilt&&v==1&&(ahead<-.1f||(gap.y<.45f&&ahead<.3f)))return false;
  if(f.action==Action::Tilt&&v==2&&gap.y>.4f)return false;
  if(f.action==Action::Heavy&&v==1&&x>.6f&&gap.y<.5f)return false;
  if(f.action==Action::Air&&v==1&&x>=.9f)data.damage=9;
  if(f.action==Action::Air&&v==2&&x>=.85f)data.damage=10;
  if(f.action==Action::Air&&v==3&&x>.6f)return false;
  if(f.action==Action::Air&&v==3&&f.cth.juggle_target==j&&s.ticks-f.cth.juggle_tick<=90)data.growth+=6;
  if(f.action==Action::Air&&v==4){
    if(gap.y>.4f||x>.3f+q.width*.5f)return false;
    if(b.grounded&&data.angle<0)data.angle=70;
  }
  return true;
}
void cth_effects(State& s,int j,int colour){
  auto& b=s.fighters[j];
  if(b.shield||b.parry_pose){cue(s,"c_ctho_guard");return;}
  cue(s,colour?"c_ctho_hit_black":"c_ctho_hit_yellow");
  if(colour&&s.on("status_drag")){b.cth.drag=45;b.cth.drag_at=s.ticks;}
}
void cth_landed(State& s,int i,int j){
  auto& f=s.fighters[i];auto& b=s.fighters[j];auto& c=f.cth;
  const int colour=cth_colour(f);
  cth_effects(s,j,colour);
  if(f.action==Action::Signature)c.fs_hit=true;
  if(b.shield||b.parry_pose)return;
  if(f.action==Action::Signature&&f.frame<80){
    const int dir=b.p.x<f.p.x?-1:1;
    b.stun=std::max(b.stun,12);b.launch={};b.v={f.frame<52?dir*6.f:0.f,0.f};
    if(f.frame>=52)c.fs_pull|=1<<j;
  }
  if(f.action==Action::Jab&&f.variant<2&&colour==0)b.p.x+=f.facing*.3f;
  if(f.action==Action::Air&&f.variant==3){
    if(c.juggle_target==j&&s.ticks-c.juggle_tick<=90)c.juggle_target=-1;
    else{c.juggle_target=j;c.juggle_tick=s.ticks;}
  }
}
void cth_tick(State& s){
  for(auto& f:s.fighters)if(f.cth.drag&&f.cth.drag_at!=s.ticks)--f.cth.drag;
  for(auto& k:s.fighters){
    if(!cth_is(s,k))continue;
    auto& c=k.cth;
    for(const auto& ob:s.objects){
      if(ob.life<=0||ob.impact.damage<=0||ob.owner<0||ob.owner>=int(s.fighters.size())||s.fighters[ob.owner].team==k.team)continue;
      for(auto& p:c.patches)if(cth_touch(p,ob.p.x-ob.radius,ob.p.x+ob.radius,ob.p.y-ob.radius,ob.p.y+ob.radius)){p.live=false;cue(s,"c_ctho_clear");}
      if(c.drop&&glm::length(ob.p-c.drop_at)<ob.radius+.11f)c.drop=false;
    }
  }
}
void cth_fire(State& s,int i,const CthoPatch& p){
  auto& c=s.fighters[i].cth;
  int slot=0;
  for(int n=1;n<int(c.bursts.size());++n)if(c.bursts[n].left<c.bursts[slot].left)slot=n;
  c.bursts[slot]=CthoBurst{p.colour?4:13,p.colour?1:2,p.colour,0,p.at,p.width,{}};
  c.recent=slot;
  cue(s,p.colour?"c_ctho_geyser":"c_ctho_implosion");
}
void cth_patches(State& s,int i,const std::vector<Surface>& floors,const std::vector<Surface>& previous){
  auto& f=s.fighters[i];
  for(auto* q:{&f.cth.leaving,&f.cth.leaving2})if(q->live&&++q->age>=300)q->live=false;
  for(auto& p:f.cth.patches){
    if(!p.live)continue;
    if(++p.age>=300){p.live=false;continue;}
    if(p.fading)continue;
    const int k=p.surface;
    if(k<0||k>=int(floors.size())){p.live=false;continue;}
    if(k<int(previous.size())&&over(previous[k],p.at.x)&&std::abs(floor_at(previous[k],p.at.x)-p.at.y)<.07f)p.at.x+=floors[k].left-previous[k].left;
    if(!over(floors[k],p.at.x)){p.live=false;continue;}
    p.at.y=floor_at(floors[k],p.at.x);
    if(p.armed<24&&++p.armed==24)cue(s,p.colour?"c_ctho_armed_black":"c_ctho_armed_yellow");
    if(p.blink){if(--p.blink==0){cth_fire(s,i,p);p.live=false;}continue;}
    if(p.armed<24)continue;
    for(auto& b:s.fighters){
      if(!enemy(f,b)||!cth_inside(p,b.p))continue;
      if(p.colour==0)b.p.x+=(b.p.x<p.at.x?-1.f:1.f)*.04f;
      else{b.p.x=approach(b.p.x,p.at.x,.03f);if(s.on("status_drag"))b.cth.drag=45;}
    }
  }
}
void cth_burst(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.cth;
  for(auto& r:c.bursts){
    if(!r.left){r.kind=0;continue;}
    const int left=r.left--;
    for(int j=0;j<int(s.fighters.size())&&j<8;++j){
      auto& b=s.fighters[j];
      if(!enemy(f,b)||(r.mask&(1<<j)))continue;
      const float dx=b.p.x-r.at.x,dy=b.p.y-r.at.y,w=s.profiles[b.profile].width*.35f;
      const int dir=dx<0?-1:1;
      if(r.kind==1){
        if(std::abs(dx)>.7f+w||dy<-.1f||dy>3.f)continue;
        if(hit(s,i,j,{7,6,9,82},dir,Action::Special))r.mask|=1<<j;
      }else if(left>3){
        if(!b.grounded||std::abs(dx)>r.width*.5f||dy<-.1f||dy>1.f||r.pulled[j]>=1.f)continue;
        const float step=std::min({.1f,1.f-r.pulled[j],std::abs(dx)});
        b.p.x-=dir*step;r.pulled[j]+=step;
      }else{
        if(std::abs(dx)>r.width*.5f+w||dy<-.1f||dy>1.f)continue;
        if(hit(s,i,j,{5,4,4,90},dir,Action::Special))r.mask|=1<<j;
      }
    }
  }
  const auto& r=c.bursts[c.recent];
  c.burst=r.left;c.burst_kind=r.kind;c.burst_colour=r.colour;c.burst_at=r.at;
}
bool cth_behind(const Fighter& f,glm::vec2 gap,int direction){
  if(f.action==Action::Heavy&&f.variant==2&&f.frame>=20)return gap.x*direction<=.18f;
  return f.action==Action::Signature&&gap.x*direction<0;
}
void cth_end(State& s){
  for(auto& f:s.fighters){
    auto& c=f.cth;
    for(auto& p:c.patches)p={};
    c.leaving={};c.leaving2={};c.bursts={};c.drop=false;c.burst=c.burst_kind=c.drag=c.fs_pull=0;
  }
}
void cth_take(State& s,int i,CthoPatch p){
  auto& c=s.fighters[i].cth;
  p.colour=c.polarity;p.age=0;p.armed=24;p.blink=0;p.port=i%4+1;
  c.patches[cth_free(c)]=p;
  cue(s,p.colour?"c_ctho_lay_black":"c_ctho_lay_yellow");
}
void cth_smear(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.cth;
  for(int k=0;k<int(s.fighters.size());++k){
    auto& o=s.fighters[k];
    if(!cth_is(s,o)||(k!=i&&o.team==f.team))continue;
    for(auto& p:o.cth.patches){
      if(!p.live||p.fading||p.blink||!cth_inside(p,f.p))continue;
      if(k==i){p.colour=c.polarity;p.age=0;p.armed=24;continue;}
      const CthoPatch stolen=p;p.live=false;
      cth_take(s,i,stolen);
    }
  }
}
void cth_final(State& s,int i){
  auto& f=s.fighters[i];auto& c=f.cth;const int t=f.frame;
  if(t==24||t==52)cue(s,"c_ctho_wave");
  if(t==80)cue(s,"c_ctho_burst");
  if(t>=52&&t<80)for(int j=0;j<int(s.fighters.size());++j){
    if(!(c.fs_pull&(1<<j)))continue;
    auto& b=s.fighters[j];
    if(!active(b)||!b.grounded){c.fs_pull&=~(1<<j);continue;}
    b.p.x=approach(b.p.x,f.p.x+(b.p.x<f.p.x?-.8f:.8f),.12f);
  }
  if(t==60&&!c.fs_hit){c.miss=true;f.move.total=70;cue(s,"c_ctho_miss");}
}
void cth_after(State& s,int i,const std::vector<Surface>& floors,const std::vector<Surface>& previous){
  auto& f=s.fighters[i];auto& c=f.cth;
  if(c.flip)--c.flip;
  if(c.lay_wait)--c.lay_wait;
  if(f.action!=Action::Grab||f.caught<0)c.pulse=0;
  if(!active(f))for(auto& p:c.patches)cth_fade(p,30);
  cth_patches(s,i,floors,previous);
  cth_burst(s,i);
  const bool lay=c.lay;c.lay=false;
  if(!active(f)){
    c.polarity=c.flip=c.lay_wait=c.hover=c.fs_mask=c.fs_pull=0;
    c.drop=c.miss=c.side_used=c.cancelled=false;c.juggle_target=c.thrown=-1;
    return;
  }
  const int t=f.frame,v=f.variant;
  const bool zones=s.on("floor_patch_zones");
  if(f.grounded||f.hang||f.damage_at==s.ticks){c.side_used=false;c.hover=0;}
  if(f.hang||f.damage_at==s.ticks)f.recovered=false;
  if(f.action!=Action::Signature){c.fs_pull=0;if(f.action!=Action::Neutral)c.miss=false;}
  else cth_final(s,i);
  if(lay&&zones){
    if(f.grounded)cth_lay(s,i,f.p.x+(c.aim>0?3.f:c.aim<0?-1.2f:1.2f)*f.facing,f.p.y+.3f,1.6f,c.polarity,floors);
    else if(s.on("air_ink_drop")&&!c.drop){c.drop=true;c.drop_at=f.p+glm::vec2(.45f*f.facing,.8f);c.drop_colour=c.polarity;c.drop_age=0;c.lay_wait=36;}
  }
  if(f.action==Action::Tilt&&v==2&&t==5&&zones&&!c.lay_wait&&f.grounded)cth_lay(s,i,f.p.x+f.facing*1.1f,f.p.y+.3f,.8f,c.polarity,floors);
  if(f.action==Action::Throw&&t<f.move.start&&f.caught>=0)c.thrown=f.caught;
  if(f.action==Action::Throw&&t==f.move.start&&c.thrown>=0&&c.thrown<int(s.fighters.size())){
    auto& b=s.fighters[c.thrown];
    if(c.polarity&&s.on("status_drag"))b.cth.drag=45;
    if(v==3){b.stun=std::max(b.stun,14);if(zones&&!c.lay_wait)cth_lay(s,i,b.p.x,b.p.y+.3f,.9f,c.polarity,floors);}
    c.thrown=-1;
  }
  if(f.action==Action::Special&&v==1&&t>=10&&t<22&&!c.cancelled&&zones)cth_smear(s,i);
  if(f.action==Action::Special&&v==1&&t==22&&!c.cancelled&&zones&&f.grounded&&!c.lay_wait)cth_lay(s,i,f.p.x,f.p.y+.3f,1.6f,c.polarity,floors);
  if(f.action!=Action::Neutral&&f.action!=Action::Signature&&f.move.active>0&&f.move.impact.damage>0&&t==f.move.start+f.move.active&&!f.touched)cue(s,"c_ctho_miss");
  if(c.drop){
    const float was=c.drop_at.y;c.drop_at.y-=.35f;
    const int k=cth_surface(floors,c.drop_at.x,was);
    if(k>=0&&floor_at(floors[k],c.drop_at.x)>=c.drop_at.y){
      c.drop=false;const int w=c.lay_wait;
      if(zones&&cth_lay(s,i,c.drop_at.x,was,1.6f,c.drop_colour,floors))c.lay_wait=w;
    }else if(++c.drop_age>=90||c.drop_at.y<s.arenas[s.arena].bottom)c.drop=false;
  }
}
float cth_speed(const Fighter& f){
  return f.cth.drag>0?.7f:1.f;
}
int cth_landing(const Fighter& f){
  static constexpr int lag[]={8,10,12,7,18};
  if(f.action==Action::Air)return lag[std::clamp(f.variant,0,4)];
  return f.action==Action::Special&&f.variant==2?12:0;
}
bool cth_recover(State& s,int seat,Input& out){
  const auto& f=s.fighters[seat];const auto& c=f.cth;const auto& a=s.arenas[s.arena];
  if(f.grounded||f.hang||f.stun||f.helpless||f.action!=Action::Neutral||f.prev.special||f.air_jumps)return false;
  const float off=std::abs(f.p.x)-a.ground.back().right;
  const int home=f.p.x>0?-1:1;
  if(off>2.2f&&f.p.y>-1.5f&&!c.side_used){out={};out.x=home;out.special=true;return true;}
  if(off>0&&f.p.y<-.4f&&!f.recovered&&f.v.y<0){out={};out.x=home;out.y=1;out.special=true;return true;}
  return false;
}
bool cth_bot(State& s,int seat,int target,int roll,Input& d){
  const auto& f=s.fighters[seat];const auto& c=f.cth;const auto& b=s.fighters[target];
  if(f.action!=Action::Neutral||f.stun||!f.grounded)return false;
  const glm::vec2 gap=b.p-f.p;const float dist=glm::length(gap);const int side=gap.x<0?-1:1;
  const float edge=s.arenas[s.arena].ground.back().right;
  auto press=[&](int x,int y){d={};d.x=x;d.y=y;d.special=!f.prev.special;return true;};
  if(f.meter>=100&&std::abs(gap.x)<4.5f&&std::abs(gap.y)<.8f&&b.grounded){d={};d.signature=!f.prev.signature;return true;}
  for(const auto& p:c.patches){
    if(!p.live||p.fading||p.armed<24||p.blink||!cth_inside(p,b.p,.4f)||std::abs(p.at.y-f.p.y)>.3f)continue;
    const float px=(p.at.x-f.p.x)*f.facing;
    if(p.colour!=c.polarity&&px>0&&px-p.width*.5f<1.3f&&roll<50){d={};d.x=f.facing;d.attack=!f.prev.attack;return true;}
    if(std::abs(px)-p.width*.5f<1.4f&&(px>0?p.colour==1:p.colour==0)&&roll<50){d={};d.y=-1;d.heavy=!f.prev.heavy;return true;}
  }
  if(s.on("fighter_polarity")&&!c.flip&&!(b.shield&&dist<2.f)){
    const bool yellow=b.percent>80||std::abs(b.p.x)>edge-1.5f;
    if(c.polarity==1&&yellow&&roll<40)return press(0,-1);
    if(c.polarity==0&&!yellow&&dist<3.f&&b.grounded&&roll<30)return press(0,-1);
  }
  if(s.on("floor_patch_zones")&&!c.lay_wait&&dist<6.f&&dist>1.2f&&b.v.x*side<-.5f&&std::abs(gap.y)<1.f&&roll<35){
    int live=0;for(const auto& p:c.patches)live+=p.live&&!p.fading;
    if(live<3)return press(0,0);
  }
  return false;
}
