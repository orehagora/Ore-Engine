std::string pvs_clip(const State& s,const Fighter& f,const std::string& name) {
  const auto& c=f.pvs;
  if (name.rfind("win",0)==0) {
    static const char* wins[]={"win","win_2","win_3"};
    return wins[std::abs(f.ko)%3];
  }
  if (f.action==Action::Special && f.variant==0) {
    if (c.nsp==3) return "special_neutral_fizzle";
    if (c.nsp==2) return "special_neutral_air";
    if (c.hold>=30) return "special_neutral_charged";
    if (c.hold>0 && f.frame>=6 && f.frame<6+c.hold) return "special_neutral_hold";
  }
  if (f.action==Action::Special && f.variant==3) {
    if (c.down==2) return "special_down_snack";
    if (c.down==3) return "special_down_hum";
    if (c.down==4) return "special_down_fizzle";
  }
  if (f.action==Action::Tilt && c.point) return f.variant==0?"tilt_forward_point":"tilt_up_point";
  if (f.action==Action::Heavy && f.variant==2 && c.solo) return "heavy_down_solo";
  if (f.helpless && f.action==Action::Neutral && !f.grounded && (name=="fall" || name=="apex" || name=="jump")) return "helpless";
  if (name=="idle" && f.grounded && f.action==Action::Neutral && f.prev.y<0 && !f.prev.x) return "crouch";
  return name;
}
bool pvs_time(const Fighter& f,const std::string& name,float& time) {
  const auto& c=f.pvs;
  if (name.rfind("win",0)==0 || name=="lose" || name=="hold" || name=="held" || name=="pummel") return false;
  if(f.action==Action::Signature){time=float(std::max(0,f.frame-c.wake_delay));return true;}
  if (name=="special_neutral_hold") { time=float((f.frame-6)%10); return true; }
  if (name=="special_neutral" && c.hold>0) { time=float(f.frame<6?f.frame:f.frame-c.hold); return true; }
  if (name=="charge") { time=float(f.charge); return true; }
  if (name=="helpless") { time=float(f.motion_ticks); return true; }
  switch (f.action) {
    case Action::Jab: case Action::Tilt: case Action::Dash: case Action::Heavy: case Action::Air: case Action::Special:
    case Action::Throw: case Action::Signature: case Action::LedgeAttack: case Action::Taunt:
      time=float(f.frame); return true;
    case Action::Grab:
      if (name!="grab") return false;
      time=float(f.frame); return true;
    default: return false;
  }
}
std::string pvs_mochi_clip(const State& s,const Fighter& f,float& time,float& scale) {
  const auto& c=f.pvs;const int t=f.frame,v=f.variant;
  scale=1;
  auto at=[&](const char* n,float k){time=k;return std::string(n);};
  if (f.action==Action::Signature) {
    if(t<c.wake_delay)return at("wake",float(t));
    const int t=f.frame-c.wake_delay;
    scale=1+3.2f*std::clamp((t-14)/13.f,0.f,1.f)*std::clamp((96-t)/10.f,0.f,1.f);
    return at("signature",float(t));
  }
  if(c.uncurl)return at("uncurl",float(8-c.uncurl));
  if (c.mode==5) return at("bonk",float(c.timer));
  if (c.mode==6) return at("nap",float(s.ticks));
  if (c.mode==7) return at("wake",float(24-c.timer));
  if (c.mode==1 || c.mode==4) return at("roll",float(s.ticks));
  if (c.mode==3 || c.mode==8) return at("trot",float(s.ticks));
  if (c.flinch>0) return at("flinch",float(6-c.flinch));
  if (c.ball==2) return at("ball_bump",float(c.ball_t));
  if (f.action==Action::Taunt) {
    static const char* n[]={"taunt_side","taunt_up","taunt_down"};
    return at(n[std::clamp(v,0,2)],float(t));
  }
  if (c.mode==2) {
    if (c.relay==1) return at("swat",float(c.relay_t));
    if (c.relay==2) return at("hop_swat",float(c.relay_t));
    if (f.action==Action::Throw && v==1) return at("back_bump",float(t));
    return pvs_ready(c)?at("post_ready",float(s.ticks)):at("post_wait",float(s.ticks));
  }
  if (f.action==Action::Special && v==0 && c.nsp && c.nsp<3 && t<f.move.start) return at("curl",float(std::min(t,7)));
  if (f.action==Action::Jab && v==2) return at("belly_bump",float(t));
  if (f.action==Action::Heavy && v==0) return at("belly_push",float(t));
  if (f.action==Action::Heavy && v==2 && !c.solo) return at("rear_roll",float(t));
  if (f.action==Action::Throw && v==3) return at("sit_on",float(t));
  if (f.action==Action::Special && v==3 && c.down==2) return at("snack",float(t));
  if (f.grounded && std::abs(f.v.x)>.5f) return at("trot",float(s.ticks));
  return at("idle",float(s.ticks));
}
void draw_mochi(const std::string& dir,const std::string& name,glm::vec2 at,int face,float time,float scale){
    if (const Model* m=load_glb(dir+"c_pvstel_blu_mochi.glb",Json::object()); m && !m->nodes.empty()) {
      auto transform=glm::translate(glm::mat4(1),{at.x,at.y,-.05f});
      if (face<0) transform=glm::rotate(transform,glm::pi<float>(),{0,1,0});
      transform=glm::scale(transform,glm::vec3(scale));
      std::map<int,glm::mat4> local;
      const auto& clips=motion(dir+"c_pvstel_blu_mochi_actions.json");
      if (auto it=clips.find(name); it!=clips.end() && !it->second.keys.empty()) {
        const auto& clip=it->second;
        time=clip.loop?std::fmod(time,float(std::max(1,clip.frames))):std::clamp(time,0.f,float(clip.frames-1));
        auto next=std::upper_bound(clip.keys.begin(),clip.keys.end(),time,[](float t,const PoseKey& k){return t<k.frame;});
        auto first=next==clip.keys.begin()?next:std::prev(next);
        if (next==clip.keys.end()) next=first;
        const float u=next==first?0:std::clamp((time-first->frame)/float(next->frame-first->frame),0.f,1.f);
        for (int i=0;i<int(m->nodes.size());++i) {
          const auto& n=m->nodes[i];
          if (!first->nodes.contains(n.name) && !next->nodes.contains(n.name)) continue;
          const auto a=pose(*first,n.name),b=pose(*next,n.name);
          local[i]=node_local(n)*glm::translate(glm::mat4(1),glm::mix(a.t,b.t,u))*glm::mat4_cast(glm::slerp(a.r,b.r,u));
        }
      }
      model_draw(*m,transform,&local);
    }
}
void pvs_draw(const State& s) {
  if (!s.on("fighter_companion")) return;
  const glm::vec3 ink{.08f,.1f,.16f},sky{.55f,.8f,1.f},bamboo{.45f,.75f,.3f},snow{.95f,.95f,1.f};
  for (const auto& f:s.fighters) {
    const auto& p=s.profiles[f.profile];
    if (p.id!="c_pvstel_blu" || f.stock<=0 || f.revival || !f.pvs.placed) continue;
    const auto& c=f.pvs;
    const auto dir=p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir;
    if(c.ball){
      for(int j=0;j<4;++j)fight_effect_mesh("halo_ring",{c.bp,.53f+.01f*j},glm::vec3(.37f-.085f*j),s.ticks*.2f,j==0?ink:j==2?sky:bamboo);
      fight_effect_mesh("halo_diamond",{c.bp.x-.04f,c.bp.y+.05f,.63f},glm::vec3(.32f),0,snow);
    }
    if (c.mode==2) boni_quad(c.at+glm::vec2(-.22f,.01f),c.at+glm::vec2(.22f,.01f),.04f,sky,.3f);
    glm::vec2 at=c.at;
    int face=f.facing;
    if (c.mode==1 || c.mode==2) face=c.dir;
    if (c.mode==3 || c.mode==4 || c.mode==8) face=f.p.x<c.at.x?-1:1;
    if (f.action==Action::Signature) {at=f.p+glm::vec2(f.facing*.7f,0);face=f.facing;}
    float time=0,scale=1;
    const auto name=pvs_mochi_clip(s,f,time,scale);
    if(f.action==Action::Throw&&f.variant==3&&c.mode==0&&f.frame>=12&&f.frame<=32){
      float u=glm::smoothstep(12.f,23.f,float(f.frame))*(1-glm::smoothstep(27.f,32.f,float(f.frame)));
      at=glm::mix(at,f.p+glm::vec2(.73f*f.facing,.5f),u);
      draw_mochi(dir,"idle",at,face,0,1.f);
    }else draw_mochi(dir,name,at,face,time,scale);
    if (c.stamina<16 && c.mode!=5 && c.mode!=6 && c.mode!=7 && f.action!=Action::Signature) {
      const int held=int(std::ceil(c.stamina/4.f-.001f));
      for (int k=0;k<4;++k) {
        const glm::vec2 q=c.at+glm::vec2(-.27f+.18f*k,.85f);
        fight_effect_mesh("halo_ring",{q,.72f},glm::vec3(.158f),0,ink);
        fight_effect_mesh("halo_ring",{q,.74f},glm::vec3(.125f),0,snow);
        if(k<held)fight_effect_mesh("halo_diamond",{q,.76f},glm::vec3(.52f),0,sky);
        for(int j=-1;j<=1;++j)fight_effect_mesh("halo_diamond",{q.x+j*.052f,q.y+.099f-.021f*std::abs(j),.78f},glm::vec3(.29f),0,k<held?sky:snow);
      }
    }
    if (c.mode==6) for (int k=0;k<3;++k) {
      const float rise=std::fmod(s.ticks*.01f+k*.33f,1.f);
      const glm::vec2 q=c.at+glm::vec2(.25f+.15f*rise,.5f+.6f*rise);
      const float w=.06f+.05f*k;
      for(int j:{-1,1})boni_quad(q+glm::vec2(-w,j*w*.7f),q+glm::vec2(w,j*w*.7f),.034f,snow,.68f);
      boni_quad(q-glm::vec2(w,.7f*w),q+glm::vec2(w,.7f*w),.034f,snow,.68f);
    }
  }
}
