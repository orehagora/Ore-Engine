std::string boni_clip(const State& s,const Fighter& f,const std::string& name) {
  const auto& c=f.boni;
  if(c.tidy)return "pin_release";
  if(c.cut_pose&&f.action==Action::Neutral&&!f.stun)return "pin_cut";
  if (name.rfind("win",0)==0) {
    static const char* wins[]={"win","win_2","win_3"};
    return wins[std::abs(f.ko)%3];
  }
  if (f.action==Action::Special) {
    if (f.variant==0 && c.mode==1) {
      if (c.arrive>=0) return f.grounded?"reel_arrive":"reel_arrive_air";
      return f.frame<8?"pin_taut":"reel";
    }
    if (f.variant==0 && f.move.total==28) return "special_neutral_pinned";
    if (f.variant==2 && c.hoist) return "special_up_hoist";
    if (f.variant==3 && c.hush) return "special_down_hush";
  }
  if (f.helpless && f.action==Action::Neutral && !f.grounded && (name=="fall" || name=="apex" || name=="jump")) return "helpless";
  if (name=="idle" && f.grounded && f.action==Action::Neutral && f.prev.y<0 && !f.prev.x) return "crouch";
  return name;
}
bool boni_time(const Fighter& f,const std::string& name,float& time) {
  const auto& c=f.boni;
  if (name.rfind("win",0)==0 || name=="lose" || name=="hold" || name=="held" || name=="pummel") return false;
  if(name=="pin_release"){time=float(8-c.tidy);return true;}
  if(name=="pin_cut"){time=float(18-c.cut_pose);return true;}
  if (name=="reel") { time=float(std::max(0,f.frame-8)%16); return true; }
  if (name=="reel_arrive" || name=="reel_arrive_air") { time=float(std::max(0,f.frame-c.arrive)); return true; }
  if (name=="special_up_hoist") { time=float(std::min(f.frame,23)); return true; }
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
void boni_quad(glm::vec2 a,glm::vec2 b,float w,glm::vec3 colour,float z) {
  static const GLuint white=[]{const uint8_t px[4]={255,255,255,255};return texture_create(px,1,1);}();
  static const Mesh quad=mesh_create({Vertex{{-.5f,-.5f,0},{0,0,1},{0,0}},Vertex{{.5f,-.5f,0},{0,0,1},{1,0}},Vertex{{.5f,.5f,0},{0,0,1},{1,1}},
    Vertex{{-.5f,.5f,0},{0,0,1},{0,1}}},{0,1,2,0,2,3});
  const glm::vec2 d=b-a;
  const float len=glm::length(d);
  if (len<1e-3f) return;
  Material mat;
  mat.tex=white;
  mat.tint=colour;
  mat.glow=1;
  mat.unsnapped=true;
  const glm::vec2 m=(a+b)*.5f;
  ps1_draw(quad,mat,glm::scale(glm::rotate(glm::translate(glm::mat4(1),{m.x,m.y,z}),std::atan2(d.y,d.x),{0,0,1}),{len,w,1}));
}
void fight_effect_mesh(const char* part,glm::vec3 pos,glm::vec3 scale,float angle,glm::vec3 tint){
  const auto* model=load_glb(asset_root+"fighters/c_ctho_"+part+".glb",nlohmann::json::object());
  if(!model)return;
  static const GLuint white=[]{const uint8_t px[4]={255,255,255,255};return texture_create(px,1,1);}();
  Material mat;
  mat.tex=white;mat.glow=1;mat.unsnapped=true;mat.tint=tint;
  const auto world=glm::scale(glm::rotate(glm::translate(glm::mat4(1),pos),angle,{0,0,1}),scale);
  for(const auto& n:model->nodes)if(n.mesh.count&&n.visible)ps1_draw(n.mesh,mat,world*node_local(n));
}
void fight_effect_span(glm::vec2 a,glm::vec2 b,float width,float z,glm::vec3 tint){
  const auto d=b-a;
  if(glm::length(d)<.001f)return;
  fight_effect_mesh("notch",{(a+b)*.5f,z},{width/.03f,glm::length(d)/.08f,width/.03f},std::atan2(-d.x,d.y),tint);
}
void boni_draw(const State& s) {
  const bool on=s.on("fighter_scarf_pin");
  const glm::vec3 navy{.16f,.22f,.5f},frost{.72f,.9f,1.f};
  for (const auto& f:s.fighters) {
    if (s.profiles[f.profile].id!="c_bonimonmon" || f.stock<=0 || f.revival) continue;
    const auto& c=f.boni;
    const glm::vec2 hand=f.p+glm::vec2(f.facing*.2f,.55f);
    auto scarf=[&](glm::vec2 from,glm::vec2 to,float slack){
      auto prev=from;
      for(int j=1;j<=10;++j){
        float u=j*.1f;
        auto q=glm::mix(from,to,u);
        q.y-=slack*4*u*(1-u);
        fight_effect_span(prev,q,.079f,.44f,navy);
        fight_effect_span(prev,q,.029f,.49f,j%3?frost:glm::vec3(.37f,.65f,1.f));
        prev=q;
      }
      fight_effect_mesh("halo_diamond",{to,.52f},{.45f,.45f,.8f},0,frost);
    };
    if (on && c.pin) {
      const bool taut=c.age>=6;
      scarf(hand,c.at,taut?.025f:.13f);
      fight_effect_span(c.at,c.at-glm::vec2(0,.23f),.044f,.6f,navy);
      fight_effect_mesh("halo_diamond",{c.at.x,c.at.y-.23f,.66f},{.78f,1.12f,1},0,frost);

    }
    if(f.caught>=0||f.action==Action::Throw&&f.frame<=f.move.start+1||f.action==Action::Signature&&f.frame>=26&&f.frame<90){
      const bool lifting=f.action==Action::Throw&&f.variant==2,press=f.action==Action::Throw&&f.variant==3;
      const float u=glm::smoothstep(-11.f,-1.f,float(f.frame-f.move.start));
      auto at=f.p+glm::vec2(.74f*f.facing,.65f);
      if(f.caught>=0)at.x=s.fighters[f.caught].p.x;
      if(lifting||press)at=glm::mix(at,f.p+glm::vec2((lifting?.23f:.73f)*f.facing,lifting?1.12f:.29f),u);
      scarf(hand,at,.09f);
      for(float y:{-.08f,.08f})fight_effect_mesh("halo_ring",{at.x,at.y+y,.74f},{1.16f,.34f,1},y,navy);
    }
    const bool striking=f.frame>=f.move.start && f.frame<f.move.start+std::max(f.move.active,1) && f.move.reach>.85f &&
      (f.action==Action::Tilt || f.action==Action::Air || f.action==Action::Heavy || f.action==Action::Special);
    const bool flying=f.action==Action::Special&&f.variant==0&&!c.mode&&!c.pin&&f.frame>=f.move.start&&f.frame<f.move.start+4;
    if ((striking||flying) && !(f.action==Action::Special&&!f.variant&&c.pin) && !(f.action==Action::Special && (c.mode==1 || c.hoist || c.hush))) {
      glm::vec2 dir{float(f.facing),0};
      if ((f.action==Action::Tilt || f.action==Action::Heavy) && f.variant==1) dir={0,1};
      if (f.action==Action::Air && f.variant==2) dir={-float(f.facing),0};
      if (f.action==Action::Air && f.variant==3) dir={0,1};
      if (f.action==Action::Air && f.variant==4) dir={0,-1};
      if (f.action==Action::Special && f.variant==0 && c.aim) dir=glm::normalize(glm::vec2(f.facing,c.aim>0?1.f:-1.f));
      if (f.action==Action::Special && f.variant==2) dir={f.facing*.5f,.866f};
      const glm::vec2 from=f.action==Action::Special && f.variant==1 && c.lash?c.lash_at:hand;
      auto tip=from+dir*(flying?.65f*(1+f.frame-f.move.start):f.move.reach);
      const int beat=f.frame-f.move.start;
      if((f.action==Action::Tilt||f.action==Action::Heavy)&&f.variant==2){
        const bool rear=f.action==Action::Heavy&&f.frame>=20;
        if(f.action==Action::Heavy&&f.frame>=15&&!rear)continue;
        tip=f.p+glm::vec2((rear?-1.f:1.f)*f.facing*f.move.reach,.11f);
        auto knee=glm::mix(from,tip,.36f);knee.y=f.p.y+.14f;
        scarf(from,knee,0);scarf(knee,tip,.027f);
      }else if(f.action==Action::Air&&!f.variant){
        for(float sign:{-1.f,1.f})scarf(hand,f.p+glm::vec2(sign*.86f*std::cos(beat*.74f),.55f+sign*.45f*std::sin(beat*.74f)),sign*.17f);
      }else{
        if(f.action==Action::Air&&f.variant==1)tip.y+=.28f-.18f*beat;
        scarf(from,tip,f.action==Action::Air&&f.variant==1?-.29f:.035f);
        if(f.action==Action::Heavy)scarf(from+glm::vec2(.07f,.09f),tip,-.09f);
      }

    }
    if (f.action==Action::Signature && f.frame>=20 && f.frame<100) {
      const glm::vec2 at=f.p+glm::vec2(f.facing*.9f,.08f);
      const float w=f.frame<36?.4f+1.4f*float(f.frame-20)/16.f:1.8f-.25f*float((f.frame-36)/10);
      const float size=std::max(.25f,w)/.42f;
      fight_effect_mesh("halo_ring",{at.x,at.y+.18f,.38f},{size,size*.58f,1.f},0,navy);
      fight_effect_mesh("halo_ring",{at.x,at.y+.18f,.46f},{size*.91f,size*.52f,1.f},0,frost);

    }
  }
}
