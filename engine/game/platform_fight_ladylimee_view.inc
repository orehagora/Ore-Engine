std::string lim_dir(const Profile& p) { return p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir; }
std::string lim_clip(const State& s,const Fighter& f,const std::string& name) {
  const auto& L=f.lim;
  if (name.rfind("win",0)==0) {
    static const char* wins[]={"win","win_3"};
    return wins[std::abs(f.ko)%2];
  }
  if (f.action==Action::Special && name=="special_neutral") {
    const std::string aim=std::to_string(std::clamp(L.aim,0,7));
    if (L.charge>0) return "special_neutral_aim_"+aim;
    if (L.tier>0) return "special_neutral_fire_"+aim;
  }
  if (f.action==Action::Special && name=="special_down") {
    if (L.fizzle>0 || f.move.total==22) return "special_down_fizzle";
    if (L.recall>0 || f.move.total==42) return "special_down_recall";
  }
  if (f.helpless && f.action==Action::Neutral && !f.grounded && (name=="fall" || name=="apex" || name=="jump")) return "helpless";
  if (name=="idle" && f.grounded && f.action==Action::Neutral && f.prev.y<0 && !f.prev.x) return "crouch";
  return name;
}
bool lim_time(const Fighter& f,const std::string& name,float& time) {
  if (name.rfind("win",0)==0 || name=="lose" || name=="hold" || name=="held" || name=="pummel") return false;
  if (name.rfind("special_neutral_aim_",0)==0) { time=float(f.lim.charge); return true; }
  if (name.rfind("special_neutral_fire_",0)==0) { time=float(std::clamp(f.frame-(f.move.total-31),0,30)); return true; }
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
const Model* lim_prop(const Profile& p,const char* part) {
  const Model* m=load_glb(lim_dir(p)+"c_ladylimee_"+part+".glb",nlohmann::json::object());
  return m && !m->nodes.empty()?m:nullptr;
}
const Model* lim_tinted(const Profile& p,const char* part,int port) {
  static const glm::vec3 hue[4]={{1,.78f,.78f},{.78f,.86f,1},{1,.96f,.7f},{.78f,1,.78f}};
  static std::map<std::string,Model> cache;
  const Model* m=lim_prop(p,part);
  if (!m) return nullptr;
  const std::string key=lim_dir(p)+part+"|"+std::to_string(port&3);
  auto it=cache.find(key);
  if (it==cache.end()) {
    Model copy=*m;
    for (auto& n:copy.nodes) n.mat.tint*=hue[port&3];
    it=cache.emplace(key,std::move(copy)).first;
  }
  return &it->second;
}
void lim_put(const Model* m,glm::vec3 at,float size,float turn=0) {
  if (m) model_draw(*m,glm::scale(glm::rotate(glm::translate(glm::mat4(1),at),turn,{0,0,1}),glm::vec3(size)));
}
void lim_decal(const Profile& p,const char* art,glm::vec2 at,float size,float turn=0) {
  const GLuint tex=texture_file(res_path(lim_dir(p)+"c_ladylimee_"+art+".png"));
  if (!tex) return;
  static const Mesh quad=mesh_create({Vertex{{-.5f,-.5f,0},{0,0,1},{0,1}},Vertex{{.5f,-.5f,0},{0,0,1},{1,1}},
    Vertex{{.5f,.5f,0},{0,0,1},{1,0}},Vertex{{-.5f,.5f,0},{0,0,1},{0,0}}},{0,1,2,0,2,3});
  Material m;
  m.tex=tex;
  m.scissor=true;
  m.glow=1;
  ps1_draw(quad,m,glm::scale(glm::rotate(glm::translate(glm::mat4(1),{at.x,at.y,.35f}),turn,{0,0,1}),{size,size,1}));
}
constexpr float lim_orb_size=1.6f;
constexpr float lim_crest_size=1.3f;
void lim_body(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,std::map<int,glm::mat4>& local,bool winner) {
  const auto& p=s.profiles[f.profile];
  const auto& L=f.lim;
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
  glm::mat4 palm(1),crown(1),hand(1);
  const bool gather=f.action==Action::Signature;
  const bool crowned=socket("halo","head",{0,.38f,0},crown);
  const bool juggle=f.action==Action::Taunt && f.variant==2 && socket("far_palm","far_hand",{0,-.08f,0},hand);
  if (socket("near_palm","near_hand",{0,-.08f,0},palm)) {
    if (const Model* m=lim_prop(p,"sceptre")) model_draw(*m,palm);
    if (!winner && s.on("fighter_orb_supply")) {
      const glm::vec3 gem(palm*glm::vec4(0,.6f,0,1)),top(crown[3]),cup(hand[3]);
      const Model* orb=lim_prop(p,"orb");
      const Model* ring=lim_prop(p,"orb_ring");
      const Model* seg=lim_prop(p,"ring_seg");
      const float glint=L.chime>0?1+.35f*std::abs(std::sin(L.chime*.5f)):1.f;
      const float pull=std::clamp(f.frame/22.f,0.f,1.f);
      static constexpr int toss[]={10,22,34,46,52};
      int tossed=0;
      for (int k=0;k<4;++k) {
        const auto& o=L.orbs[k];
        const float a=s.ticks*.02f+k*glm::half_pi<float>();
        glm::vec3 at=gem+glm::vec3(std::cos(a)*.26f,std::sin(a)*.26f,.04f);
        float size=lim_orb_size;
        if (gather && crowned) {
          if (pull>=1) continue;
          at=glm::mix(at,top,pull);
          size*=1-.6f*pull;
        }
        if (juggle && o.state==0 && tossed<2) {
          const int j=tossed++,t=f.frame;
          float lift=0;
          for (int n=j;n<4;n+=2)
            if (t>=toss[n] && t<toss[n+1]) { const float q=float(t-toss[n])/(toss[n+1]-toss[n]); lift=3.2f*q*(1-q)*(toss[n+1]-toss[n])/12.f; }
          const float w=std::clamp(std::min(t/6.f,(59-t)/7.f),0.f,1.f);
          at=glm::mix(at,cup+glm::vec3(j?.12f:-.12f,.15f+lift,.3f),w);
        }
        if (o.state==0) { lim_put(orb,at,size*glint); continue; }
        lim_put(ring,at,size);
        if (o.state!=2 || !seg) continue;
        const int fill=std::clamp(int(std::floor(8*(1-float(o.wait)/std::max(1,o.total)))),0,8);
        for (int j=0;j<fill;++j) lim_put(seg,at,size,-j*glm::quarter_pi<float>());
      }
    }
  }
  if ((winner || gather) && crowned)
    if (const Model* m=lim_prop(p,"crown")) model_draw(*m,glm::scale(crown,glm::vec3(winner?1.f:std::clamp(f.frame/22.f,.1f,1.f))));
}
void lim_draw(const State& s) {
  struct Seen { glm::vec2 at{}; bool live=false; };
  struct Spark { glm::vec2 at; int tick, owner; };
  static std::map<int,std::array<Seen,12>> seen;
  static std::vector<Spark> sparks;
  const bool court=s.on("fighter_orb_supply");
  for (int i=0;i<int(s.fighters.size());++i) {
    const auto& f=s.fighters[i];
    const auto& p=s.profiles[f.profile];
    if (p.id!="c_ladylimee") continue;
    const auto& L=f.lim;
    const Model* puff=lim_prop(p,"puff");
    auto burst=[&](glm::vec2 at,float size) { lim_put(puff,{at.x,at.y,.1f},size); };
    if (f.action==Action::Jab && f.variant==2 && f.frame>=f.move.start && f.frame<f.move.start+f.move.active+4)
      burst(f.p+glm::vec2(f.facing*.95f,1.f),1.2f+.25f*(f.frame-f.move.start));
    if (f.action==Action::Special && f.variant==2 && f.frame>=f.move.start && f.frame<f.move.start+6)
      burst(f.p+glm::vec2(0,-.15f),1.4f+.3f*(f.frame-f.move.start));
    if (L.fizzle>0) burst(f.p+glm::vec2(f.facing*.45f,1.15f),.9f);
    if (f.action==Action::Heavy && f.variant==1 && f.frame>=f.move.start && f.frame<f.move.start+f.move.active)
      if (const Model* m=lim_prop(p,"pillar")) {
        model_draw(*m,glm::scale(glm::translate(glm::mat4(1),{f.p.x,f.p.y+1.45f,0}),{1,std::min(1.f,(f.frame-f.move.start+1)/2.f),1}));
        ground_zone_draw(s,f.p,1.1f,2,{.55f,.95f,.2f},{1,.95f,.55f},true);
      }
    if (!court) continue;
    const auto& c=L.crest;
    if (c.live) {
      const float turn=std::atan2(c.point.y,c.point.x);
      const float size=lim_crest_size*(c.crack>0 && (c.crack/2)%2?1.08f:1.f);
      lim_put(lim_tinted(p,c.locked?"crest":"crest_outline",c.port),{c.at.x,c.at.y,0},size,turn);
      if (c.slot>=0) lim_put(lim_prop(p,"orb"),{c.at.x,c.at.y,.06f},lim_orb_size);
      const glm::vec2 tip=c.at+c.point*lim_crest_size;
      lim_put(lim_tinted(p,"crest_aim",c.port),{tip.x,tip.y,.04f},2.f,turn);
      const int since=c.age-12;
      const bool steer=!c.locked,fresh=c.locked && since>=0 && since<20;
      const int dots=steer || fresh?8:3;
      if (const Model* dot=lim_tinted(p,"crest_dot",c.port))
        for (int k=0;k<dots;++k) {
          const glm::vec2 at=c.at+c.point*(lim_crest_size+.85f+.5f*k);
          lim_put(dot,{at.x,at.y,0},fresh?3.f:2.6f,turn);
        }
      if (c.crack>0) lim_decal(p,"crest_crack",c.at,1.8f);
      if (c.age<20) lim_decal(p,"bell_ring",c.at,.8f+.12f*c.age);
    }
    for (const auto& q:L.shots) {
      if (!q.live) continue;
      static const char* parts[8]={"","bolt","bolt_charged","bolt_charged","orb","orb","shard","lance"};
      static const float sizes[8]={0,1,.8f,1,1.5f*lim_orb_size,lim_orb_size,1,1.6f};
      if (q.kind<1 || q.kind>7) continue;
      lim_put(lim_prop(p,parts[q.kind]),{q.at.x,q.at.y,.45f},sizes[q.kind],std::atan2(q.v.y,q.v.x));
    }
    for (const auto& o:s.objects)
      if (o.kind==Object::Kind::Pulse && o.life>0 && o.source_profile==f.profile && o.maker==i && o.pose==0)
        lim_put(lim_prop(p,"bolt"),{o.p.x,o.p.y,0},1.f,std::atan2(o.v.y,o.v.x));
    if (L.bend>0) {
      burst(L.bend_at,.7f);
      lim_decal(p,"bend_tick",L.bend_at,1.f);
    }
    if (L.burst>0) burst(L.burst_at,2.2f);
    auto& mine=seen[i];
    for (int k=0;k<12;++k) {
      const auto& q=L.shots[k];
      if (mine[k].live && !q.live)
        for (int j=0;j<int(s.fighters.size());++j) {
          const auto& g=s.fighters[j];
          if (j!=i && glm::length(g.p+glm::vec2(0,s.profiles[g.profile].height*.5f)-mine[k].at)<1.2f) { sparks.push_back({mine[k].at,s.ticks,i}); break; }
        }
      mine[k]={q.at,q.live};
    }
    for (const auto& sp:sparks)
      if (sp.owner==i && s.ticks-sp.tick>=0 && s.ticks-sp.tick<10) lim_decal(p,"bolt_hit",sp.at,.9f+.05f*(s.ticks-sp.tick));
  }
  sparks.erase(std::remove_if(sparks.begin(),sparks.end(),[&](const Spark& sp){ return s.ticks-sp.tick<0 || s.ticks-sp.tick>=10; }),sparks.end());
}
