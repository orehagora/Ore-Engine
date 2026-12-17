std::string kei_clip(const State& s,const Fighter& f,const std::string& name) {
  const auto& c=f.kei;
  if (name.rfind("win",0)==0) {
    static const char* wins[]={"win","win_2","win_3"};
    return wins[std::abs(f.ko)%3];
  }
  if (f.action==Action::Special && f.variant==0) {
    static const char* cards[]={"special_neutral_star","special_neutral_crescent","special_neutral_eye","special_neutral_key","special_neutral_tower","special_neutral_wheel"};
    if (c.dry) return "special_neutral_dry";
    if (c.card>=0 && c.card<6) return cards[c.card];
  }
  if (f.action==Action::Special && f.variant==3 && c.down==2) return "special_down_read";
  if (f.action==Action::Signature && f.move.total<130 && f.frame>=24) return "signature_miss";
  if (f.helpless && f.action==Action::Neutral && !f.grounded && (name=="fall" || name=="apex" || name=="jump")) return "helpless";
  if (name=="idle" && f.grounded && f.action==Action::Neutral && f.prev.y<0 && !f.prev.x) return "crouch";
  return name;
}
bool kei_time(const Fighter& f,const std::string& name,float& time) {
  if (name.rfind("win",0)==0 || name=="lose" || name=="hold" || name=="held" || name=="pummel") return false;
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
void kei_prop(const std::string& file,glm::vec2 at,float scale,float spin,float tilt,float depth=.1f) {
  if (const Model* m=load_glb(file,Json::object()); m && !m->nodes.empty()) {
    auto transform=glm::translate(glm::mat4(1),{at.x,at.y,depth});
    transform=glm::rotate(transform,spin,{0,1,0});
    transform=glm::rotate(transform,tilt,{0,0,1});
    model_draw(*m,glm::scale(transform,glm::vec3(scale)));
  }
}
std::string fortune_face(const Profile& p,int kind){
  static const char* faces[]={"star","crescent","eye","key","tower","wheel"};
  return (p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir)+"c_keitoesque_card_"+faces[std::clamp(kind,0,5)]+".glb";
}
void fortune_hand(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,const std::map<int,glm::mat4>& local){
  const auto a=f.action;
  if(!(a==Action::Taunt||a==Action::Jab||a==Action::Tilt||a==Action::Dash||a==Action::Air||a==Action::Heavy))return;
  const auto& p=s.profiles[f.profile];
  std::vector<glm::mat4> joint(model.nodes.size());
  for(int i=0;i<int(joint.size());++i){
    const auto& n=model.nodes[i];
    joint[i]=(n.parent<0?transform:joint[n.parent])*(local.count(i)?local.at(i):node_local(n));
    if(n.name!="near_palm")continue;
    const glm::vec2 palm(joint[i][3]);
    const int count=a==Action::Heavy||a==Action::Taunt&&f.variant==0||a==Action::Air&&f.variant==1?3:1;
    const float ang=a==Action::Air&&f.variant==2||a==Action::Heavy&&f.variant==2&&f.frame>=18?3.14159f:
      (a==Action::Tilt||a==Action::Heavy)&&f.variant==1||a==Action::Air&&f.variant==3||a==Action::Taunt?1.57f:a==Action::Air&&f.variant==4?-1.57f:0;
    for(int k=0;k<count;++k){
      float r=ang+(k-(count-1)*.5f)*.76f+(a==Action::Taunt?.4f*std::sin(.36f*f.frame+k):0);
      auto q=palm+glm::vec2(std::cos(r)*f.facing,std::sin(r))*.18f;
      kei_prop(fortune_face(p,f.kei.q[k]),q,1.94f,0,(r-1.57f)*f.facing,.68f+.04f*k);
    }
    if(a==Action::Jab&&f.variant==2&&f.frame>=6&&f.frame<10)
      fight_effect_mesh("halo_diamond",{palm.x+.22f*f.facing,palm.y,.87f},glm::vec3(1.5f),.5f,{.36f,1,.56f});
  }
}
void kei_draw(const State& s) {
  if (!s.on("fortune_queue")) return;
  static const char* faces[]={"star","crescent","eye","key","tower","wheel"};
  const glm::vec3 gold{1.f,.8f,.25f},violet{.7f,.35f,1.f},mint{.45f,1.f,.75f},ink{.1f,.08f,.2f},stone{.55f,.5f,.6f};
  for (const auto& f:s.fighters) {
    const auto& p=s.profiles[f.profile];
    if (!p.fortune || f.stock<=0 || f.revival) continue;
    const auto& c=f.kei;
    const auto dir=p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir;
    auto card=[&](int kind){return dir+"c_keitoesque_card_"+faces[std::clamp(kind,0,5)]+".glb";};
    if(f.action==Action::Air&&!f.variant)for(int k=0;k<3;++k){
      float a=.42f*f.frame+k*2.0944f;
      kei_prop(card(c.q[k]),f.p+glm::vec2(.89f*std::cos(a),.92f+.61f*std::sin(a)),2.f,0,a,.73f);
    }
    if(f.action==Action::Special&&f.variant==2&&f.frame>=6&&f.frame<=30){
      for(int k=-2;k<=2;++k){
        auto q=f.p+glm::vec2(k*.18f,0);
        fight_effect_span(q-glm::vec2(0,1.48f),q+glm::vec2(0,1.38f),.084f,-.4f,k%2?violet:glm::vec3(.42f,.17f,.93f));
        fight_effect_mesh("halo_ring",{f.p.x,f.p.y+std::fmod(.14f*f.frame+.56f*(k+2),2.8f)-1.4f,.48f},{1.5f,.29f,1},0,violet);
      }
    }
    if(f.action==Action::Signature&&f.frame>=12&&f.frame<97&&(f.frame<=23||c.sig_mask)){
      auto deck=c;
      if(deck.qn<6){auto extra=c;extra.qn=0;kei_fill(extra);for(int k=0;deck.qn<6;++k)deck.q[deck.qn++]=extra.q[k];}
      auto center=f.p+glm::vec2(1.2f*f.facing,.82f);
      fight_effect_mesh("halo_ring",{center,.52f},{2.48f,2.48f,1},0,violet);
      for(int j=0;j<6;++j){
        float angle=j*1.0472f+.02f*f.frame;
        float strike=std::max(0.f,1-std::abs(float(f.frame-32-10*j))/5.f);
        auto q=center+glm::vec2(std::cos(angle),std::sin(angle))*(1.02f-.94f*strike);
        kei_prop(card(deck.q[j]),q,1.95f+strike,0,.22f*std::sin(angle),.89f);
      }
    }
    if (c.dealt) {
      const float half=s.view_width*(s.camera_wide?1.12f:.90f)*.5f;
      const glm::vec2 top{std::clamp(f.p.x,s.camera.x-half+.58f,s.camera.x+half-.58f),std::min(f.p.y+p.height+.55f,s.camera.y+half*.75f-.45f)};
      for (int k=0;k<3 && k<c.qn;++k) {
        const glm::vec2 q=top+glm::vec2((k-1)*.36f,k==0?.08f:0.f);
        const bool ready=k<c.ready;
        if (ready) boni_quad(q-glm::vec2(0,.25f),q+glm::vec2(0,.25f),.36f,gold,1.48f);
        else {
          const float fill=c.ready==k?float(c.recharge)/KeiState::refill_frames:0.f;
          boni_quad(q-glm::vec2(0,.25f),q+glm::vec2(0,.25f-.5f*(1-fill)),.04f,gold,1.48f);
          boni_quad(q+glm::vec2(-.16f,-.25f),q+glm::vec2(.16f,-.25f),.04f,gold,1.48f);
          boni_quad(q+glm::vec2(-.16f,.25f),q+glm::vec2(.16f,.25f),.04f,gold,1.48f);
        }
        if(ready)kei_prop(card(c.q[k]),q,2.2f,0,0,1.54f);
        else for(int side:{-1,1})boni_quad(q+glm::vec2(.16f*side,-.25f),q+glm::vec2(.16f*side,.25f),.028f,stone,1.52f);
      }
      if (c.lock>0) boni_quad(top+glm::vec2(-.18f,-.3f),top+glm::vec2(-.18f,.3f),.05f,ink,1.57f);
    }
    if (c.has_orb) {
      const float hum=1+.06f*std::sin(s.ticks*.2f);
      kei_prop(dir+"c_keitoesque_orb.glb",c.orb,2.4f*hum,s.ticks*.03f,0);
      if (c.orb_flare>0) boni_quad(c.orb-glm::vec2(.3f,0),c.orb+glm::vec2(.3f,0),.6f*c.orb_flare/12.f,violet,.02f);
    }
    if (c.ring>0) for (int r=0;r<2;++r) {
      const float w=.25f+.25f*r+.02f*(24-c.ring);
      boni_quad(c.orb-glm::vec2(w,0),c.orb+glm::vec2(w,0),.05f,r?mint:violet,.03f);
    }
    for (const auto& k:c.cards) {
      if (k.kind<0) continue;
      if (k.kind==4 && k.age>22) {
        const float h=(k.lit?2.2f:1.7f)*std::min(1.f,(k.age-22)/3.f),w=k.lit?.9f:.6f;
        boni_quad(k.home,k.home+glm::vec2(0,h),w,stone,.05f);
        continue;
      }
      if (k.kind==2 && k.stage==2) {
        const float r=k.lit?1.3f:.8f;
        boni_quad(k.p-glm::vec2(r,0),k.p+glm::vec2(r,0),r*2,mint,.06f);
        continue;
      }
      if (k.kind==5) boni_quad(k.p-glm::vec2(.3f,0),k.p+glm::vec2(.3f,0),.08f,k.lit?mint:violet,.05f);
      if (k.lit) boni_quad(k.p-glm::vec2(.12f,0),k.p+glm::vec2(.12f,0),.3f,mint,.04f);
      kei_prop(card(k.kind),k.p,2.4f,k.kind==5||k.kind==1?s.ticks*.4f:0.f,k.age*.3f*k.dir);
    }
  }
}
