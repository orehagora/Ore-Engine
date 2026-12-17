std::string cth_dir(const Profile& p) { return p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir; }
std::string cth_clip(const State& s,const Fighter& f,const std::string& name) {
  static const char* twins[]={"idle","walk","run","crouch","turn","run_brake","jump_squat","land","jump","apex","fall","charge",
    "jab_1","jab_2","jab_3","dash_attack","tilt_forward","tilt_up","tilt_down","aerial_up","aerial_forward","heavy_forward",
    "special_neutral","special_neutral_air","special_side","special_side_air","special_down"};
  if (name=="signature" && f.action==Action::Signature && f.cth.miss) return "signature_miss";
  std::string clip=name;
  if (f.action==Action::Special) {
    if (clip=="special_up" && f.frame>=22) return "helpless";
    if (f.started_air && (clip=="special_neutral" || clip=="special_side")) clip+="_air";
  }
  if (f.helpless && f.action==Action::Neutral && !f.grounded && (clip=="fall" || clip=="apex" || clip=="jump")) return "helpless";
  if (clip=="idle" && f.grounded && f.action==Action::Neutral && f.prev.y<0 && !f.prev.x) clip="crouch";
  bool black=f.cth.polarity==1;
  if (clip=="special_down" && f.action==Action::Special && f.frame>=18 && !f.cth.cancelled && s.on("fighter_polarity")) black=!black;
  if (!black) return clip;
  for (const char* t:twins)
    if (clip==t) return clip+"_black";
  return clip;
}
bool cth_time(const Fighter& f,const std::string& name,float& time) {
  if (name.rfind("win",0)==0 || name=="lose" || name=="hold" || name=="held" || name=="pummel") return false;
  if (name=="charge" || name=="charge_black") { time=f.charge; return true; }
  if (name=="helpless") { time=f.motion_ticks; return true; }
  switch (f.action) {
    case Action::Jab: case Action::Tilt: case Action::Dash: case Action::Heavy: case Action::Air: case Action::Special:
    case Action::Throw: case Action::Signature: case Action::LedgeAttack: case Action::Taunt:
      time=f.frame; return true;
    case Action::Grab:
      if (name!="grab") return false;
      time=f.frame; return true;
    default: return false;
  }
}
const Model* cth_prop(const Profile& p,const char* part,const char* tinted=nullptr,int colour=0) {
  nlohmann::json tint=nlohmann::json::object();
  if (tinted && colour==1) tint[tinted]="#0b0b0d";
  const Model* m=load_glb(cth_dir(p)+"c_ctho_"+part+".glb",tint);
  return m && !m->nodes.empty()?m:nullptr;
}
void cth_decal(const Profile& p,const std::string& art,glm::vec3 at,float w,float d,float turn=0) {
  const GLuint tex=texture_file(res_path(cth_dir(p)+"c_ctho_"+art+".png"));
  if (!tex) return;
  static const Mesh quad=mesh_create({Vertex{{-.5f,0,-.5f},{0,1,0},{0,0}},Vertex{{-.5f,0,.5f},{0,1,0},{0,1}},
    Vertex{{.5f,0,.5f},{0,1,0},{1,1}},Vertex{{.5f,0,-.5f},{0,1,0},{1,0}}},{0,1,2,0,2,3});
  Material m;
  m.tex=tex;
  m.scissor=true;
  m.glow=1;
  ps1_draw(quad,m,glm::scale(glm::rotate(glm::translate(glm::mat4(1),at),turn,{0,1,0}),{w,1,d}));
}
glm::mat4 cth_upright(glm::vec3 at,int facing,float size) {
  auto m=glm::translate(glm::mat4(1),at);
  if (facing<0) m=glm::rotate(m,glm::pi<float>(),{0,1,0});
  return glm::scale(m,glm::vec3(size));
}
void cth_body(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,std::map<int,glm::mat4>& local,bool winner) {
  const auto& p=s.profiles[f.profile];
  const auto& c=f.cth;
  std::vector<glm::mat4> joint(model.nodes.size());
  for (int i=0;i<int(joint.size());++i) {
    const auto& n=model.nodes[i];
    const auto a=local.find(i);
    joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
  }
  auto socket=[&](const char* name,const char* parent,glm::vec3 offset,glm::mat4& out) {
    for (int i=0;i<int(joint.size());++i)
      if (model.nodes[i].name==name) { out=joint[i]; return true; }
    for (int i=0;i<int(joint.size());++i)
      if (model.nodes[i].name==parent) { out=glm::translate(joint[i],offset); return true; }
    return false;
  };
  glm::mat4 halo(1),palm_n(1),palm_f(1);
  const bool has_near=socket("near_palm","near_hand",{0,-.09f,0},palm_n);
  const bool has_far=socket("far_palm","far_hand",{0,-.09f,0},palm_f);
  if (socket("halo","head",{0,.66f,0},halo))
    if (const Model* m=cth_prop(p,c.polarity?"halo_ring":"halo_diamond")) model_draw(*m,halo);
  const glm::vec3 near_at(palm_n[3]),far_at(palm_f[3]);
  auto wisp=[&](const char* part,glm::vec3 at,float size,float phase) {
    const Model* m=cth_prop(p,part);
    if (!m) return;
    const float a=s.ticks*.06f+phase,sway=.35f*std::sin(s.ticks*.045f+phase);
    const glm::vec3 orbit(std::cos(a)*.11f*size,.05f*size*std::sin(a*1.6f),std::sin(a)*.11f*size);
    model_draw(*m,glm::rotate(glm::rotate(cth_upright(at+orbit,f.facing,size),a,{0,1,0}),sway,{0,0,1}));
  };
  if (has_near) wisp("wisp_yellow",near_at,c.polarity?.6f:1.f,0.f);
  if (has_far) wisp("wisp_black",far_at,c.polarity?1.f:.6f,3.14159f);
  if (winner) return;
  if (f.action==Action::Air && f.variant==4 && f.frame>=12 && f.frame<20 && has_near && has_far)
    if (const Model* m=cth_prop(p,"column","glow_column",c.polarity)) {
      const float grow=std::min(1.f,(f.frame-11)/3.f);
      model_draw(*m,glm::scale(glm::translate(glm::mat4(1),(near_at+far_at)*.5f),{1,grow,1}));
    }
  if (f.action==Action::Taunt && f.variant==1 && f.frame>=12 && f.frame<=38 && has_near)
    if (const Model* m=cth_prop(p,"star")) {
      const float size=std::clamp(std::min(f.frame-11,39-f.frame)/4.f,0.f,1.f);
      model_draw(*m,glm::scale(glm::rotate(glm::translate(glm::mat4(1),near_at+glm::vec3(0,.3f,0)),f.frame*.12f,{0,0,1}),glm::vec3(size)));
    }
}
void cth_draw(const State& s) {
  for (const auto& f:s.fighters) {
    const auto& p=s.profiles[f.profile];
    if (p.id!="c_ctho") continue;
    const auto& c=f.cth;
    const std::array<CthoPatch,5> shown{c.patches[0],c.patches[1],c.patches[2],c.leaving,c.leaving2};
    for (const auto& q:shown) {
      if (!q.live) continue;
      const bool flash=(q.blink>0 && (q.blink/2)%2) || (q.age>=240 && (q.age/4)%2);
      if(flash&&!s.on("ground_zone_rim"))continue;
      const float depth=.2f*q.width/1.6f;
      cth_decal(p,std::string(q.colour?"patch_ripple":"patch_star")+(q.armed>=24 || q.blink>0?"":"_outline"),{q.at.x,q.at.y+.01f,0},q.width,depth);
      ground_zone_draw(s,q.at,q.width,q.colour?0:1,q.colour?glm::vec3(.06f,.05f,.09f):glm::vec3(1,.86f,.08f),q.colour?glm::vec3(.8f,.72f,1):glm::vec3(.38f,.22f,0),
                       !q.fading&&(q.armed>=24 || q.blink>0),true,flash);
      if (const Model* notch=cth_prop(p,"notch"))
        for (int k=0;k<std::clamp(q.port,1,4);++k)
          model_draw(*notch,glm::translate(glm::mat4(1),{q.at.x+q.width*.5f-.05f-.06f*k,q.at.y,depth*.5f}));
    }
    for (const auto& r:c.bursts) {
      const glm::vec3 at(r.at.x,r.at.y,0);
      if (r.kind==1) {
        const float rise=std::min(1.f,(4-r.left)/2.f);
        if (const Model* m=cth_prop(p,"geyser")) model_draw(*m,glm::scale(glm::translate(glm::mat4(1),at),{1,rise,1}));
        cth_decal(p,"geyser_splash",at+glm::vec3(0,.02f,0),1.4f,1.4f);
      } else if (r.kind==2) {
        const float size=r.left>=3?.3f+.7f*(r.left-3)/9.f:1.f+.25f*(3-r.left);
        if (const Model* m=cth_prop(p,"implosion")) model_draw(*m,glm::scale(glm::rotate(glm::translate(glm::mat4(1),at),r.left*.35f,{0,1,0}),glm::vec3(size)));
        cth_decal(p,"implosion_ring",at+glm::vec3(0,.02f,0),2.f*size,2.f*size,-r.left*.2f);
      }
    }
    if (c.drop)
      if (const Model* m=cth_prop(p,"ink_drop","glow_ink_drop",c.drop_colour))
        model_draw(*m,glm::translate(glm::mat4(1),{c.drop_at.x,c.drop_at.y,0}));
    if (f.action==Action::Special && f.variant==2 && f.frame>=8 && f.frame<=22)
      if (const Model* m=cth_prop(p,"column","glow_column",c.polarity))
        model_draw(*m,glm::scale(glm::translate(glm::mat4(1),{f.p.x,f.p.y,0}),{1,std::min(1.f,(f.frame-7)/3.f),1}));
    if (f.action!=Action::Signature || c.miss) continue;
    const Model* wave=cth_prop(p,"wave","glow_wave",c.polarity);
    const std::string band=c.polarity?"wave_black":"wave_yellow";
    const glm::vec3 ground(f.p.x,f.p.y+.02f,0);
    for (int beat:{24,52}) {
      const int age=f.frame-beat;
      if (age<0 || age>=24) continue;
      const float u=age/23.f,r=beat==24?.5f+4.5f*u:5.f-4.5f*u;
      if (wave) model_draw(*wave,glm::scale(glm::translate(glm::mat4(1),ground),{r,1,r}));
      cth_decal(p,band,ground,2*r,.5f);
    }
    const int burst=f.frame-80;
    if (burst>=0 && burst<30) {
      const float u=burst/29.f;
      if (wave) model_draw(*wave,glm::scale(glm::translate(glm::mat4(1),ground),{5,1+8*(1-u),5}));
      cth_decal(p,band,ground,10,.8f*(1-u)+.2f);
    }
  }
}
