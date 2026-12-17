enum FeedbackMesh { FxSparkMesh, FxEmberMesh, FxRingMesh, FxSlateMesh, FxPuffMesh, FxDustMesh, FxStreakMesh, FxSparkFitMesh, FxRingFitMesh, FxFlashFitMesh, FxMeshCount };
const Model* feedback_mesh(int k) {
  static const char* names[FxMeshCount]={"fx_spark","fx_flash_ember","fx_ring","fx_ring_slate","fx_puff_fit4","fx_puff_rounded","fx_spark_streaks","fx_spark_fit3","fx_ring_fit3","fx_flash_fit3"};
  static std::array<const Model*,FxMeshCount> found{};
  if (!found[k]) found[k]=load_glb(std::string("res://assets/effects/")+names[k]+"/"+names[k]+".glb",Json::object());
  return found[k] && !found[k]->nodes.empty()?found[k]:nullptr;
}
Model feedback_shell(const Model& from) {
  Model out;
  out.placed_bounds=from.placed_bounds;
  out.nodes.reserve(from.nodes.size());
  for (const auto& n:from.nodes) {
    Node c;
    c.name=n.name; c.parent=n.parent; c.pos=n.pos; c.scale=n.scale; c.rot=n.rot; c.mesh=n.mesh; c.mat=n.mat;
    c.visible=n.visible; c.has_basis=n.has_basis; c.basis=n.basis; c.surface0=n.surface0;
    if (!n.skin.empty()) { c.verts=n.verts; c.skin=n.skin; c.inverse_bind=n.inverse_bind; c.joints=n.joints; c.weights=n.weights; }
    out.nodes.push_back(std::move(c));
  }
  return out;
}
Model feedback_flat(const Model& from,glm::vec3 tint,float gain) {
  Model out=feedback_shell(from);
  for (auto& n:out.nodes) {
    n.mat.tex=world_material().tex;
    n.mat.tint=tint; n.mat.gain=gain; n.mat.glow=1;
    n.mat.plain=false; n.mat.blend_strength=0;
    n.mat.mask_tint=glm::vec3(-1);
    n.mat.outline_colour=tint;
  }
  return out;
}
const glm::vec3 feedback_palette[12]={{1,.36f,.3f},{1,.62f,.2f},{1,.88f,.3f},{.62f,.95f,.3f},{.3f,.9f,.55f},{.3f,.9f,.9f},
                                      {.35f,.65f,1},{.5f,.45f,1},{.78f,.4f,1},{1,.4f,.85f},{.95f,.95f,.95f},{.85f,.62f,.4f}};
const Model* feedback_tinted(int k,int hue) {
  static std::array<std::array<std::unique_ptr<Model>,12>,FxMeshCount> cache;
  const Model* base=feedback_mesh(k);
  if (!base) return nullptr;
  auto& slot=cache[k][hue];
  if (!slot) {
    slot=std::make_unique<Model>(feedback_shell(*base));
    const glm::vec3 mid=base->placed_bounds.valid?(base->placed_bounds.low+base->placed_bounds.high)*.5f:glm::vec3(0);
    slot->placed_bounds.low-=mid; slot->placed_bounds.high-=mid;
    for (auto& n:slot->nodes) {
      if (n.parent<0) n.pos-=mid;
      n.mat.tint*=glm::mix(feedback_palette[hue],glm::vec3(1),.4f);
      n.mat.glow=1;
      n.mat.gain=std::max(n.mat.gain,1.2f);
    }
  }
  return slot.get();
}
const Model* feedback_smoke() {
  static std::unique_ptr<Model> smoke;
  if (!smoke)
    if (const Model* base=feedback_mesh(FxDustMesh)) smoke=std::make_unique<Model>(feedback_flat(*base,{.96f,.96f,.98f},1.3f));
  return smoke.get();
}
const Model* feedback_flash(const State& s,const Fighter& f,const Model* model) {
  if (!model || s.fighters.empty() || !s.on("hit_flash")) return model;
  const Fighter* first=s.fighters.data();
  const int n=std::min(int(s.fighters.size()),Feedback::seats);
  if (std::less<const Fighter*>()(&f,first) || !std::less<const Fighter*>()(&f,first+n)) return model;
  const auto& m=s.fx.seat[&f-first];
  const int age=s.ticks-m.flash_tick;
  const int length=s.reduce_motion?std::max(2,m.flash_length/2):m.flash_length;
  if (age<0 || age>=length) return model;
  const bool white=!s.reduce_motion && !tournament_name(s.profiles[f.profile].id).empty() &&
      age==0 && s.freeze>=(m.flash_length>=9 ? 5 : 2);
  const int level=white?3:s.reduce_motion||(f.attacker>=0&&f.attacker<int(s.fighters.size())&&contact_kit(s.profiles[s.fighters[f.attacker].profile]))?0:age*2<m.flash_length?2:1;
  static const glm::vec3 tone[4]={{.95f,.86f,.62f},{1,.88f,.55f},{1,.95f,.72f},{1,1,1}};
  static const float gain[4]={1.15f,1.3f,1.65f,1.26f};
  static std::map<const Model*,std::array<std::unique_ptr<Model>,4>> cache;
  auto& slot=cache[model][level];
  if (!slot) slot=std::make_unique<Model>(feedback_flat(*model,tone[level],gain[level]));
  return slot.get();
}
struct FeedbackIdentity { int family=0, hue=0; };
FeedbackIdentity feedback_identity(const Profile& p) {
  const std::string& key=p.moveset.empty()?p.id:p.moveset;
  uint32_t h=2166136261u;
  for (unsigned char c:key) h=(h^c)*16777619u;
  float reach=0;
  for (float r:p.reach) reach=std::max(reach,r);
  const int family=reach>=1.6f?FxRingFitMesh:p.weight>=108?FxEmberMesh:p.run>=7.2f || p.weight<=82?FxStreakMesh:FxSparkFitMesh;
  return {family,int(h%12)};
}
glm::mat4 feedback_at(glm::vec2 at,float z,float angle,glm::vec3 size) {
  return glm::scale(glm::rotate(glm::translate(glm::mat4(1),glm::vec3(at,z)),angle,{0,0,1}),size);
}
void feedback_trail(const State& s,const Fighter& f) {
  if (!fx_normal(f.action) || f.move.active<=0) return;
  const int age=f.frame-f.move.start;
  if (age<-1 || age>f.move.active) return;
  const auto& p=s.profiles[f.profile];
  const auto id=feedback_identity(p);
  const Model* mesh=feedback_tinted(id.family,id.hue);
  if (!mesh) return;
  const float u=s.reduce_motion?.5f:std::clamp((age+1)/float(f.move.active+2),0.f,1.f);
  const float h=p.height, reach=std::clamp(f.move.reach,.5f,2.4f), side=float(f.facing);
  const int v=f.variant;
  glm::vec2 at{reach*.75f,h*.55f};
  float angle=glm::mix(.9f,-.9f,u), size=.85f, stretch=1;
  switch (f.action) {
    case Action::Jab: at={reach*.75f,h*.52f}; size=.8f; angle=0; break;
    case Action::Dash: at={reach*.8f,h*.45f}; stretch=1.6f; angle=glm::mix(.3f,-.3f,u); break;
    case Action::Heavy: size=1.25f; [[fallthrough]];
    case Action::Tilt:
      if (v==1) { at={reach*.3f,h*.95f}; angle=glm::mix(-.4f,2.4f,u); }
      else if (v==2) { at={reach*.8f,h*.12f}; angle=glm::mix(.4f,-.4f,u); }
      break;
    case Action::Air:
      size=.95f;
      if (v==0) { at={0,h*.5f}; angle=u*6.2832f; }
      else if (v==1) at={reach*.8f,h*.55f};
      else if (v==2) { at={-reach*.8f,h*.55f}; angle=glm::mix(-.9f,.9f,u); }
      else if (v==3) { at={0,h*1.05f}; angle=glm::mix(-.4f,2.4f,u); }
      else { at={reach*.1f,h*.05f}; angle=glm::mix(-1.2f,-1.9f,u); }
      break;
    default: at={reach*.7f,h*.25f}; size=.9f; break;
  }
  const float scale=std::clamp(.4f*h*size,.25f,1.2f);
  const glm::vec2 world=f.p+glm::vec2(at.x*side,at.y);
  const float lean=side>0?angle:glm::pi<float>()-angle;
  const float z=p.fx_behind?-.5f:.55f;
  glm::mat4 m=feedback_at(world,z,lean,{scale*stretch,scale,scale});
  if (id.family==FxRingFitMesh) m=glm::scale(glm::rotate(m,glm::half_pi<float>(),{1,0,0}),{1.f,1.f,.45f});
  model_draw(*mesh,m);
  if (f.action==Action::Heavy && age>=0 && age<f.move.active)
    if (const Model* accent=feedback_tinted(FxFlashFitMesh,id.hue)) model_draw(*accent,feedback_at(world,z+.05f,lean,glm::vec3(scale*.45f)));
}
void feedback_draw(const State& s) {
  const bool flash=s.on("hit_flash"), smoke=s.on("dash_smoke"), trails=s.on("attack_trails");
  if (trails)
    for (const auto& f:s.fighters)
      if (f.stock && !f.revival) feedback_trail(s,f);
  if (!flash && !smoke) return;
  const bool still=s.reduce_motion;
  for (const auto& e:s.fx.events) {
    if (e.kind==Fx::None || e.seat<0) continue;
    const int age=s.ticks-e.tick;
    const int life=e.kind==Fx::Hit?(still?8:e.strong?16:12):e.kind==Fx::Dash?24:e.kind==Fx::Whiff?10:e.kind==Fx::Parry?14:12;
    if (age<0 || age>=life) continue;
    if (e.kind==Fx::Dash?!smoke:!flash) continue;
    const float k=age/float(life);
    const float fade=std::clamp((1-k)/.3f,0.f,1.f);
    const float grow=still?1.f:.75f+.5f*k;
    const float angle=std::atan2(e.dir.y,e.dir.x);
    switch (e.kind) {
      case Fx::Hit: {
        const bool rear=e.source>=0 && e.source<int(s.fighters.size()) && e.seat<int(s.fighters.size()) && s.profiles[s.fighters[e.source].profile].fx_behind;
        const glm::vec2 at=rear?s.fighters[e.seat].p+glm::vec2(0,s.profiles[s.fighters[e.seat].profile].height*.55f):e.at;
        const float z=rear?-2.15f:0.f;
        const bool compact=e.source>=0&&e.source<int(s.fighters.size())&&contact_kit(s.profiles[s.fighters[e.source].profile]);
        const float r=(compact?.29f:1.f)*(.26f+.2f*e.power)*(still?.6f:1.25f-.6f*k)*fade;
        if (const Model* m=feedback_tinted(FxFlashFitMesh,2))
          model_draw(*m,feedback_at(at,z+1.6f,angle,glm::vec3(r)));
        if (!still)
          if (const Model* m=feedback_tinted(FxSparkMesh,10))
            model_draw(*m,feedback_at(at,z+1.65f,angle,glm::vec3(1.f+.5f*e.power,.8f,1)*(r*1.6f)));
        if (!compact && e.strong && k<.6f && !still)
          if (const Model* m=feedback_tinted(FxEmberMesh,1))
            model_draw(*m,feedback_at(at,z+1.55f,angle,glm::vec3(.42f*e.power*grow)));
        break;
      }
      case Fx::Shield:
      case Fx::Parry: {
        const bool parry=e.kind==Fx::Parry;
        if (const Model* m=feedback_mesh(parry?FxSlateMesh:FxRingMesh)) {
          const float r=(parry?(still?.7f:.3f+.8f*k):(still?.55f:.45f+.3f*k))*fade;
          model_draw(*m,glm::rotate(feedback_at(e.at,.4f,0,glm::vec3(r)),glm::half_pi<float>(),{1,0,0}));
        }
        break;
      }
      case Fx::Whiff:
        if (const Model* m=feedback_mesh(FxPuffMesh))
          model_draw(*m,feedback_at(e.at,.3f,0,glm::vec3((still?.22f:.18f+.1f*k)*fade)));
        break;
      case Fx::Dash:
        if (const Model* m=feedback_smoke())
          for (int j=0;j<(still?1:3);++j) {
            const float q=std::clamp(k*1.2f-j*.1f,0.f,1.f);
            const glm::vec2 at=e.at+glm::vec2(-e.dir.x*(.25f+.22f*j+(still?0.f:.3f*q)),.08f+.06f*j+(still?0.f:.55f*q));
            const float r=e.power*(still?.22f:.16f+.3f*q-.03f*j)*std::clamp((1-q)/.45f,0.f,1.f);
            model_draw(*m,feedback_at(at,.05f+.02f*j,j*1.1f,{r*1.2f,r,r}));
          }
        break;
      default: break;
    }
  }
}
