std::string teq_dir(const Profile& p) { return p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir; }
bool teq_gourd_out(const Fighter& f,const std::string& name) {
  return name.rfind("special_neutral",0)==0 || name=="taunt_down" || name=="win_2";
}
std::string teq_clip(const State& s,const Fighter& f,const std::string& name) {
  const auto& c=f.teq;
  const char* side=c.lean==2?"forward":"back";
  if (name.rfind("win",0)==0) {
    static const char* wins[]={"win","win_2","win_3"};
    return wins[std::abs(f.ko)%3];
  }
  if (f.action==Action::Special && f.variant==3) {
    if (c.rock==3) return "lean_settle";
    if (c.rock==2) return std::string("lean_feint_to_")+side;
    if (!s.on("fighter_lean_window")) return "special_down";
    return std::string("lean_set_")+side+(f.grounded?"":"_air");
  }
  if (f.action==Action::Special && f.variant==0 && c.hold>0 && f.frame==f.move.start-1) return "special_neutral_hold";
  if (f.action==Action::Signature && c.sig_miss) return "signature_miss";
  if (c.use==1 || c.use==2) {
    const bool varied=f.action==Action::Tilt || f.action==Action::Air || f.action==Action::Heavy || (f.action==Action::Special && f.variant<3);
    if (varied && name!="charge") return name+(c.use==1?"_leanb":"_leanf");
  }
  if (f.helpless && f.action==Action::Neutral && !f.grounded && (name=="fall" || name=="apex" || name=="jump")) return "helpless";
  if (f.action==Action::Neutral && f.grounded && teq_shown(c) && !c.rock && (name=="idle" || name=="walk")) {
    if (c.clock<c.wend) return std::string("lean_hold_")+side;
    return std::string("lean_ease_")+side;
  }
  if (name=="idle" && f.grounded && f.action==Action::Neutral && f.prev.y<0 && !f.prev.x) return "crouch";
  return name;
}
bool teq_time(const Fighter& f,const std::string& name,float& time) {
  const auto& c=f.teq;
  if (name.rfind("win",0)==0 || name=="lose" || name=="hold" || name=="held" || name=="pummel") return false;
  if (name.rfind("lean_hold_",0)==0) { time=float(std::max(0,c.clock-c.set)); return true; }
  if (name.rfind("lean_ease_",0)==0) { time=float(std::max(0,c.clock-c.wend)); return true; }
  if (name=="special_neutral_hold") { time=float(c.hold%12); return true; }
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
void teq_body(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,std::map<int,glm::mat4>& local,bool winner,const std::string& name) {
  const float shift=teq_shift(f.teq);
  if(!winner&&shift!=0.f){
    for(int j=0;j<int(model.nodes.size());++j){
      if(model.nodes[j].name!=(shift<0.f?"head":"chest"))continue;
      auto m=local.count(j)?local.at(j):node_local(model.nodes[j]);
      m[3].x+=shift;
      local[j]=m;
    }
  }
  if (!teq_gourd_out(f,name)) return;
  const auto& p=s.profiles[f.profile];
  const Model* prop=load_glb(teq_dir(p)+"c_teqy_gourd.glb",nlohmann::json::object());
  int hip=-1;
  for (int i=0;i<int(model.nodes.size());++i) if (model.nodes[i].name=="gourd") hip=i;
  if (hip<0 || !prop || prop->nodes.empty()) return;
  const auto a=local.find(hip);
  local[hip]=glm::scale(a==local.end()?node_local(model.nodes[hip]):a->second,glm::vec3(0.f));
  std::vector<glm::mat4> joint(model.nodes.size());
  for (int i=0;i<int(joint.size());++i) {
    const auto& n=model.nodes[i];
    const auto k=local.find(i);
    joint[i]=(n.parent<0?transform:joint[n.parent])*(k==local.end()?node_local(n):k->second);
  }
  for (int i=0;i<int(joint.size());++i) if (model.nodes[i].name=="near_palm") { model_draw(*prop,joint[i]); return; }
  for (int i=0;i<int(joint.size());++i) if (model.nodes[i].name=="near_hand") { model_draw(*prop,glm::translate(joint[i],{0,-.08f,0})); return; }
}
void teq_draw(const State& s) {
  const bool on=s.on("fighter_lean_window");
  for (const auto& f:s.fighters) {
    if (s.profiles[f.profile].id!="c_teqy" || f.stock<=0 || f.revival) continue;
    const auto& c=f.teq;
    if (on && teq_shown(c)) {
      const int dir=c.lean==2?f.facing:-f.facing;
      const int seat=int(&f-s.fighters.data());
      ground_zone_draw(s,f.p,1.f,dir>0?3:4,c.lean==2?glm::vec3(.95f,.6f,.15f):glm::vec3(.15f,.12f,.09f),{1,.9f,.6f},c.lean==2);
      for(int k=0;k<=seat;++k)ground_zone_draw(s,f.p+glm::vec2(dir*(.66f+.13f*k),0),.115f,0,{1,.8f,.25f},{1,1,.85f},true);
    }
    if (f.action==Action::Signature && c.sig_mask && f.frame>=30) {
      static constexpr int beat[]={34,42,50,58,66};
      for (int n=0;n<5;++n) {
        const bool lit=f.frame>=beat[n];
        ground_zone_draw(s,f.p+glm::vec2(f.facing*(.5f+.4f*n),0),.3f,0,lit?glm::vec3(1,.7f,.2f):glm::vec3(.35f),{1,.95f,.7f},lit);
      }
    }
  }
}
