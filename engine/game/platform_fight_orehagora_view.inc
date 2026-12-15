float orehagora_turn=0;
bool orehagora_eye(const std::string& n) { return n.find("eye")!=std::string::npos || n.rfind("glow_hl",0)==0; }
std::string orehagora_dir(const Profile& p) { return p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir; }
const Model* orehagora_model(const Profile& p) {
  return load_glb(orehagora_dir(p)+(p.preview_dir.empty()?p.id:std::string("model"))+".glb",Json::object());
}
Model* orehagora_tone_model(const Model* base,int kind) {
  static std::map<std::pair<const Model*,int>,Model> cache;
  auto [it,fresh]=cache.try_emplace(std::make_pair(base,kind));
  if (!fresh) return &it->second;
  it->second=*base;
  static const glm::vec3 body[]={{1.f,1.f,1.f},{.36f,.2f,.62f},{.5f,.12f,.5f},{.32f,.28f,.66f},{.22f,.1f,.4f},{.26f,.18f,.46f},{.95f,.22f,.78f},{.62f,.36f,1.f}};
  static const glm::vec3 edge[]={{1.f,1.f,1.f},{.58f,.38f,1.f},{1.f,.24f,.86f},{.92f,.9f,1.f},{.74f,.32f,1.f},{.5f,.34f,.8f},{1.f,.2f,.8f},{.62f,.36f,1.f}};
  for (auto& n:it->second.nodes) {
    const bool eye=orehagora_eye(n.name);
    n.mat.outline_colour=edge[kind];
    if (kind==6) {
      n.mat.tint=eye?glm::vec3(1.f,.5f,.95f):glm::mix(n.mat.tint,body[6],.45f);
      n.mat.glow=eye?1.f:n.mat.glow;
      n.mat.self_lit=.3f;
      continue;
    }
    n.mat.tint=eye?(kind==3?glm::vec3(.9f,.88f,1.f):glm::vec3(1.f,.36f,.92f)):body[kind];
    n.mat.glow=eye || kind==7?1.f:0.f;
    n.mat.self_lit=.4f;
    n.mat.mask_tint=glm::vec3(-1);
  }
  return &it->second;
}
bool orehagora_blink(const Fighter& f) {
  const auto& o=f.ore;
  if (f.action==Action::Grab && f.caught>=0 && f.pummel>=15 && f.pummel<=17 && !o.pulse) return true;
  if (f.action==Action::Special && f.variant==1 && o.palm && f.frame>=o.palm && f.frame<o.palm+3) return true;
  return f.action==Action::Signature && o.locked && f.frame>=72 && f.frame<75;
}
const Model* orehagora_tone(const Fighter& f,const Model* model) {
  int kind=orehagora_shade.kind;
  float width=orehagora_shade.outline;
  if (!kind && orehagora_blink(f)) { kind=6; width=.032f; }
  if (!kind) return model;
  Model* tone=orehagora_tone_model(model,kind);
  for (auto& n:tone->nodes) n.mat.outline=orehagora_eye(n.name)?0.f:width;
  return tone;
}
void orehagora_body(const State& s,const Fighter& f,const Model& model,std::map<int,glm::mat4>& local,bool winner) {
  if (winner) return;
  if (orehagora_turn!=0)
    for (int j=0;j<int(model.nodes.size());++j)
      if (model.nodes[j].parent<0) local[j]=glm::rotate(glm::mat4(1),orehagora_turn,{0,1,0})*(local.count(j)?local[j]:node_local(model.nodes[j]));
  const int kind=orehagora_shade.kind;
  const auto& o=f.ore;
  glm::vec3 eye{1};
  float rise=0;
  if (!kind && o.cast==6 && o.flash>0) eye={1.6f,.2f,1.f};
  else if (!kind && o.cast==5 && o.flash>0) eye={.7f,1.4f,1.f};
  else if (kind==2 || (!kind && o.cast==2 && o.flash>0)) eye={1.45f,.28f,1.f};
  else if (kind==3 || (!kind && (o.returning || (o.cast==3 && o.flash>0)))) eye={.5f,1.6f,1.f};
  else if (!kind && o.arrive>0) eye={.62f,.62f,1.f};
  else if (kind==1 && (s.ticks+17*f.team)%70<5) eye={1.f,.15f,1.f};
  if (!kind && f.action==Action::Taunt && f.variant==1) {
    const float u=std::clamp(f.frame/float(f.move.total>0?f.move.total:60),0.f,1.f);
    rise=.42f*std::sin(glm::pi<float>()*u);
  }
  if (eye==glm::vec3(1) && rise==0) return;
  for (int j=0;j<int(model.nodes.size());++j) {
    const auto& n=model.nodes[j];
    if (!orehagora_eye(n.name)) continue;
    const glm::vec3 c=n.mesh.bounds.valid?(n.mesh.bounds.low+n.mesh.bounds.high)*.5f:glm::vec3(0);
    const auto base=local.count(j)?local[j]:node_local(n);
    local[j]=glm::translate(glm::mat4(1),{0,rise,rise*.25f})*base*glm::translate(glm::mat4(1),c)*glm::scale(glm::mat4(1),eye)*glm::translate(glm::mat4(1),-c);
  }
}
void orehagora_copy(const State& s,const Fighter& owner,glm::vec2 p,int facing,const std::string& clip,int frame,int kind,float outline,float turn=0) {
  Fighter c{};
  c.profile=owner.profile;
  c.team=owner.team;
  c.p=p;
  c.facing=facing<0?-1:1;
  c.grounded=true;
  c.stock=1;
  orehagora_shade={kind,outline};
  orehagora_turn=turn;
  actor_draw(s,c,false,clip,std::max(0,frame));
  orehagora_shade={};
  orehagora_turn=0;
}
void orehagora_draw(const State& s) {
  static const char* tilts[]={"tilt_forward","tilt_up","tilt_down"};
  static const int windup[]={4,3,3},start[]={6,5,5};
  for (const auto& f:s.fighters) {
    const auto& profile=s.profiles[f.profile];
    if (profile.id!="c_orehagora" || !f.stock) continue;
    const auto& o=f.ore;
    const Model* base=orehagora_model(profile);
    if (!base || base->nodes.empty()) continue;
    const int clock=s.reduce_motion?0:s.ticks;
    const bool stored=o.stored>=0 && o.stored<3;
    if (o.shadow>=0) {
      const int face=o.stored_facing;
      const float calm=o.shadow>150?((o.shadow/5)%2?.03f:.008f):.014f+.005f*std::sin(o.shadow*.09f);
      if (o.cast==2 && o.flash>0 && stored) orehagora_copy(s,f,o.at,face,tilts[o.stored],windup[o.stored],2,o.flash%3==0?.065f:.03f);
      else if (o.cast==3 && o.flash>0) orehagora_copy(s,f,o.at,face,"idle",clock,3,.014f+.007f*(8-o.flash));
      else if (stored && o.turn>0) orehagora_copy(s,f,o.at,-face,tilts[o.stored],windup[o.stored],2,.045f,glm::pi<float>()*(1-o.turn/12.f));
      else if (stored) orehagora_copy(s,f,o.at,face,tilts[o.stored],windup[o.stored],1,calm);
      else orehagora_copy(s,f,o.at,face,"idle",clock,1,calm);
    }
    const float form=o.night>=0 && o.cast==5?o.flash/12.f:0.f;
    if (o.night>=0) {
      const float pulse=o.night>56?((o.night/4)%2?.03f:.008f):.016f+.006f*std::sin(o.night*.3f);
      orehagora_copy(s,f,o.night_at,o.night_facing,"idle",clock,o.cast==6?3:1,form>0?.01f+.05f*(1-form):pulse);
    }
    if (o.strike>0 && o.strike_pose>=0 && o.strike_pose<3)
      orehagora_copy(s,f,o.strike_at,o.strike_facing,tilts[o.strike_pose],start[o.strike_pose]+10-o.strike,2,o.strike>7?.065f:.028f);
    if (f.action==Action::Taunt && f.variant==2 && f.frame>=4 && f.frame<f.move.total-3) {
      const auto& clips=motion(orehagora_dir(profile)+profile.id+"_actions.json");
      orehagora_copy(s,f,f.p+glm::vec2(.95f*f.facing,0),-f.facing,clips.count("taunt_forward")?"taunt_forward":"taunt_side",(f.frame*7)/9+11,5,0);
    }
    if (f.action==Action::Signature && o.locked)
      for (int j=0;j<int(s.fighters.size()) && j<8;++j) {
        if (!(o.locked&(1<<j))) continue;
        for (int i=0;i<4;++i) {
          const int t=f.frame-30-8*i;
          if (t<0 || t>=12) continue;
          const int dir=(i%2?-1:1)*f.facing;
          orehagora_copy(s,f,s.fighters[j].p+glm::vec2(dir*(-1.7f+3.4f*t/11.f),.04f*i),dir,"dash_attack",5+t,4,.02f);
        }
      }
    Model* glow=orehagora_tone_model(base,7);
    const Node* bead=nullptr;
    for (const auto& n:glow->nodes)
      if (n.mesh.count && n.mesh.bounds.valid && n.visible && (!bead || (n.name.find("head")!=std::string::npos && bead->name.find("head")==std::string::npos))) bead=&n;
    auto mote=[&](glm::vec3 at,float size) {
      if (!bead) return;
      const auto& b=bead->mesh.bounds;
      const glm::vec3 span=b.high-b.low;
      const float k=size/std::max({span.x,span.y,span.z,.001f});
      auto mat=bead->mat;
      mat.outline=0;
      ps1_draw(bead->mesh,mat,glm::translate(glm::scale(glm::translate(glm::mat4(1),at),glm::vec3(k)),-(b.low+b.high)*.5f));
    };
    if (o.night>=0)
      for (int k=0;k<8;++k) {
        const float a=k*.7854f+clock*.08f,r=.55f+form;
        mote({o.night_at.x+std::cos(a)*r,o.night_at.y+.06f+std::sin(a)*r*.3f,.1f},.05f+.03f*(1-form));
      }
    std::array<glm::vec2,98> route;
    int count=0;
    if (o.cast==6 && o.night>=0) {
      route[count++]=f.p;
      route[count++]=o.night_at;
    } else if (o.returning) {
      route[count++]=o.dest;
      for (int k=0;k<=o.step && k<int(o.path.size());++k) route[count++]=o.path[k];
      route[count++]=f.p;
    } else if (o.shadow>=0)
      for (int k=0;k<o.path_len && k<int(o.path.size());++k) route[count++]=o.path[k];
    if (count>1) {
      const float lift=profile.height*.42f;
      float walked=0,next=0;
      int beads=0;
      for (int k=1;k<count && beads<64;++k) {
        const glm::vec2 a=route[k-1],b=route[k];
        const float len=glm::length(b-a);
        while (next<=walked+len && beads<64) {
          const glm::vec2 q=len>1e-4f?a+(b-a)*((next-walked)/len):b;
          mote({q.x,q.y+lift,.08f},.075f+.03f*std::sin(next*9.f+clock*.25f));
          ++beads;
          next+=.2f;
        }
        walked+=len;
      }
    }
    if (o.gone>0) {
      const bool shatter=o.gone_kind==1;
      Model* shard=orehagora_tone_model(base,1);
      const float u=1-std::clamp(o.gone/(shatter?24.f:12.f),0.f,1.f);
      auto origin=glm::translate(glm::mat4(1),{o.gone_at.x,o.gone_at.y,0});
      if (o.stored_facing<0) origin=glm::rotate(origin,glm::pi<float>(),{0,1,0});
      const glm::vec3 centre(o.gone_at.x,o.gone_at.y+profile.height*.5f,0);
      std::vector<glm::mat4> rest(shard->nodes.size());
      for (int i=0;i<int(shard->nodes.size());++i) {
        auto& n=shard->nodes[i];
        rest[i]=(n.parent<0?origin:rest[n.parent])*node_local(n);
        if (!n.mesh.count || !n.mesh.bounds.valid || !n.visible) continue;
        const glm::vec3 c=(n.mesh.bounds.low+n.mesh.bounds.high)*.5f;
        glm::vec3 shift(0,-.6f*u,0);
        if (shatter) {
          glm::vec3 dir=glm::vec3(rest[i]*glm::vec4(c,1))-centre+glm::vec3(.05f*std::cos(i*1.7f),.12f,.05f*std::sin(i*1.7f));
          dir=glm::length(dir)>1e-4f?glm::normalize(dir):glm::vec3(0,1,0);
          shift=dir*(1.7f*u)+glm::vec3(0,-1.4f*u*u,0);
        }
        auto mat=n.mat;
        mat.outline=0;
        ps1_draw(n.mesh,mat,glm::translate(glm::mat4(1),shift)*rest[i]*glm::translate(glm::mat4(1),c)*glm::scale(glm::mat4(1),glm::vec3(std::max(.05f,1-u)))*glm::translate(glm::mat4(1),-c));
      }
      if (shatter)
        for (int k=0;k<12;++k) {
          const float a=k*.5236f+.3f;
          mote({centre.x+std::cos(a)*1.9f*u,centre.y+std::sin(a)*1.9f*u-1.2f*u*u,.12f},.02f+.09f*(1-u));
        }
    }
  }
}
