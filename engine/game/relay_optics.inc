// Compound optical tests. A receiver is live only while an actual traced ray intersects it.
void Relay::reset_optics(Game& g) {
  carried_optic = -1;
  mobile_optics.clear();
  optical_paths.clear();
  sentry_sights.clear();
  optical_sensors.clear();
  if (!spec.contains("optics")) return;
  const auto& o=spec["optics"];
  for (const auto& obj : o.value("objects",json::array())) {
    mobile_optics.push_back({point(obj,"p")});
    g.set_flag("disabled_"+obj.value("id",""),false);
    if (obj.contains("weight_plate")) g.set_flag("loaded_"+obj.value("id",""),false);
  }
  for (const auto& receiver : o.value("sensors",json::array())) {
    optical_sensors.push_back(false);
    g.set_flag("lit_"+receiver.value("id",""),false);
  }
  g.set_flag("optics_aligned",false);
}

bool Relay::use_optic(Game& g) {
  if (mobile_optics.empty()) return false;
  const auto& objects=spec["optics"]["objects"];
  const vec3 eye=g.player.position+up*Game::EYE, dir=facing(g);
  if (carried_optic>=0) {
    const auto& obj=objects[carried_optic];
    auto& state=mobile_optics[carried_optic];
    for (const auto& socket : obj.value("sockets",json::array())) {
      const vec3 p=v3(socket),offset=p-eye;
      if (glm::length(offset)<2.55f && glm::dot(dir,glm::normalize(offset))>.92f) {
        state.p=p; state.velocity=vec3(0); break;
      }
    }
    g.happened("prop_dropped",obj.value("id",""));
    carried_optic=-1;
    return true;
  }
  float nearest=2.45f;
  vec3 normal;
  for (const auto& solid:g.level.solids)
    hit_box(eye,dir,solid.centre,solid.size,nearest,normal,solid.yaw);
  if (cube.present) hit_box(eye,dir,cube.centre,vec3(.66f),nearest,normal);
  int target=-1;
  for (int i=0;i<int(mobile_optics.size());++i)
    if (objects[i].value("portable",true) &&
        hit_box(eye,dir,mobile_optics[i].p,vec3(.68f),nearest,normal)) target=i;
  if (target<0) return false;
  carried_optic=target;
  auto& state=mobile_optics[target];
  const auto& cfg=objects[target];
  state.velocity=vec3(0);
  g.happened("prop_picked",cfg.value("id",""));
  if (cfg.value("role","")=="sentry" && !state.disabled) {
    state.disabled=true;
    g.set_flag("disabled_"+cfg.value("id",""));
    g.happened("sentry_tipped",cfg.value("id",""));
  }
  g.sfx("ui_select");
  return true;
}

void Relay::tick_optics(Game& g,float dt) {
  const auto& optics=spec["optics"];
  const auto& objects=json_get(optics,"objects");
  const auto& sensors=json_get(optics,"sensors");
  for (int i=0;i<int(mobile_optics.size());++i) {
    auto& obj=mobile_optics[i];
    const auto& cfg=objects[i];
    if (i==carried_optic) {
      const vec3 eye=g.player.position+up*Game::EYE,dir=facing(g);
      float reach=1.5f; vec3 normal;
      for (const auto& s:g.level.solids) hit_box(eye,dir,s.centre,s.size,reach,normal,s.yaw);
      obj.p=eye+dir*std::max(.1f,reach-.34f)-up*.13f;
    } else if (cfg.value("portable",true)) {
      obj.velocity.y-=g.rec["mover"].value("gravity",17.f)*dt;
      const bool crossed=transfer(obj.p,obj.velocity,.32f,.32f,dt);
      if (crossed) g.happened("prop_crossed",cfg.value("id",""));
      for (int axis=0;axis<3;++axis) {
        vec3 d(0),n; d[axis]=obj.velocity[axis]; float reach=dt;
        if (d[axis]==0) continue;
        for (const auto& s:g.level.solids)
          hit_box(obj.p,d,s.centre,s.size+vec3(.638f),reach,n,s.yaw);
        for (const auto& s:bridges) hit_box(obj.p,d,s.centre,s.size+vec3(.638f),reach,n);
        obj.p+=d*std::max(0.f,reach-(reach<dt?.0002f:0.f));
        if (reach<dt) obj.velocity[axis]=0;
      }
      if (!obj.disabled && cfg.value("role","")=="sentry" && crossed) {
        obj.disabled=true; g.set_flag("disabled_"+cfg.value("id","")); g.happened("sentry_portaled",cfg.value("id",""));
      }
      if (obj.p.y<spec.value("kill_y",-6.f)) {obj.p=point(cfg,"p");obj.velocity=vec3(0);}
    }
    if (cfg.contains("weight_plate")) {
      const auto name=cfg.at("id").get<std::string>();
      const auto flag="loaded_"+name;
      const bool loaded=i!=carried_optic && glm::distance(obj.p-up*.32f,point(cfg["weight_plate"],"p"))<.53f;
      if (g.flag(flag)!=loaded) {
        g.set_flag(flag,loaded);
        g.happened(loaded?"weight_plate_on":"weight_plate_off",name);
      }
    }
  }
  optical_paths.clear();
  std::vector<bool> lit(optical_sensors.size(),false);
  for (const auto& em:json_get(optics,"emitters")) {
    if (em.value("need_plate",false) && !plate_down) continue;
    vec3 p=point(em,"p"),dir=glm::normalize(point(em,"dir"));
    int last=-1;
    for (int segment=0;segment<10;++segment) {
      float distance=45;vec3 normal;
      for (const auto& s:g.level.solids) hit_box(p,dir,s.centre,s.size,distance,normal,s.yaw);
      int hit=-1;
      if (cube.present && hit_box(p,dir,cube.centre,vec3(.65f),distance,normal)) hit=-2;
      for (int i=0;i<int(mobile_optics.size());++i)
        if (i!=last && !mobile_optics[i].disabled &&
            hit_box(p,dir,mobile_optics[i].p,vec3(.65f),distance,normal)) hit=i;
      int portal=-1;
      if (linked()) for (int i=0;i<2;++i) {
        const auto& gt=gates[i];float dot=glm::dot(dir,gt.normal);
        if (dot>=-.001f) continue;
        float t=-glm::dot(p-gt.centre,gt.normal)/dot;
        if(t>.015f && t<=distance+.015f && inside(local(gt,p+dir*t),width,height)) {portal=i;distance=t;}
      }
      const vec3 end=p+dir*distance;
      optical_paths.push_back({p,end});
      for(size_t j=0;j<lit.size();++j)
        if(segment_distance(point(sensors[j],"p"),optical_paths.back())<sensors[j].value("radius",.26f)) lit[j]=true;
      if(portal>=0) {
        const auto& in=gates[portal]; const auto& out=gates[1-portal];const auto rot=turn(in,out);
        p=out.centre+rot*(end-in.centre)+out.normal*.025f;dir=rot*dir;last=-1;continue;
      }
      if(hit==-2 && !cube.held && em.contains("record_blockage")) {
        const auto id=em.at("record_blockage").get<std::string>();
        if(!g.flag(id)){g.set_flag(id);g.happened("beam_blocked",id);}
      }
      if (hit<0) break;
      auto& obj=mobile_optics[hit];const auto& cfg=objects[hit];
      if (cfg.value("role","")=="sentry") {
        obj.disabled=true;g.set_flag("disabled_"+cfg.value("id",""));g.happened("sentry_burned",cfg.value("id",""));
      }
      if (!cfg.contains("out")) break;
      dir=glm::normalize(point(cfg,"out"));p=obj.p+dir*.36f;last=hit;
    }
  }
  for(size_t i=0;i<lit.size();++i) {
    if(lit[i]!=optical_sensors[i]) {
      const auto id=sensors[i].value("id","");
      g.set_flag("lit_"+id,lit[i]);g.happened(lit[i]?"sensor_on":"sensor_off",id);
    }
  }
  optical_sensors=lit;
  sentry_sights.clear();
  if(!lit.empty()) {
    receiver_on=std::all_of(lit.begin(),lit.end(),[](bool v){return v;});
    if(receiver_on && !g.flag("optics_aligned")) g.happened("optics","aligned");
    g.set_flag("optics_aligned",receiver_on);
  }
  for(size_t i=0;i<mobile_optics.size();++i) {
    auto& sentry=mobile_optics[i];const auto& cfg=objects[i];
    if(sentry.disabled || cfg.value("role","")!="sentry") continue;
    if(cube.present && !cube.held && (cube.centre.y>sentry.p.y+.14f || glm::length(cube.velocity)>=cfg.value("impact",1.e9f)) &&
       glm::distance(cube.centre,sentry.p)<.81f) {
      sentry.disabled=true; g.set_flag("disabled_"+cfg.value("id",""));g.happened("sentry_crushed",cfg.value("id",""));
      continue;
    }
    if(!cfg.contains("facing")) continue;
    const auto direction=glm::normalize(point(cfg,"facing"));
    float sight_length=cfg.value("range",7.f);
    vec3 sight_normal;
    const vec3 sight_origin=sentry.p+up*.23f;
    for(const auto& s:g.level.solids) hit_box(sight_origin,direction,s.centre,s.size,sight_length,sight_normal,s.yaw);
    sentry_sights.push_back({sight_origin,sight_origin+direction*sight_length});
    const vec3 chest=g.player.position+up*.65f;
    const float cone=cfg.contains("cone_deg") ? cosf(glm::radians(cfg["cone_deg"].get<float>())) : .955f;
    const float reach=glm::length(chest-sentry.p);
    if(reach<.1f || glm::dot((chest-sentry.p)/reach,direction)<cone || !sees(g,sentry.p,chest,cfg.value("range",7.f))) {
      sentry.seen=sentry.clock=0;sentry.shots=0;continue;
    }
    if(!spec.contains("health")){respawn(g);return;}
    const auto id=cfg.value("id","");
    const float before=sentry.seen,spot=cfg.value("spot_delay",0.f);
    sentry.seen+=dt;
    if(sentry.seen<spot) continue;
    if(before==0 || before<spot) {
      sentry.clock=0;sentry.shots=0;g.happened("sentry_spot",id);
      if(const auto cue=cfg.value("spot_cue","");!cue.empty()) g.sfx(cue);
    }
    const int burst=std::max(1,cfg.value("burst",3));
    const float gap=std::max(.01f,cfg.value("burst_gap",.12f));
    if(sentry.shots<burst && sentry.clock>=sentry.shots*gap) {
      ++sentry.shots;
      g.happened("sentry_shot",id);
      if(const auto cue=cfg.value("shot_cue","");!cue.empty()) g.sfx(cue);
      hit_roll+=cfg.value("hit_chance",.6f);
      if(hit_roll>=1.f) {
        hit_roll-=1.f;
        g.happened("sentry_hit",id);
        if(hurt(g,cfg.value("damage",8.f))) return;
      }
    }
    sentry.clock+=dt;
    if(sentry.clock>=std::max(gap*burst,cfg.value("period",1.f))) sentry.clock=0,sentry.shots=0;
  }
}

void Relay::load_optics(Game& g,const json& saved) {
  const auto& saved_objects=json_get(saved,"mobile_optics");
  if(!saved_objects.is_array() || saved_objects.size()!=mobile_optics.size()) return;
  const int held=saved.value("carried_optic",-1);
  carried_optic=held>=0 && held<int(mobile_optics.size()) ? held : -1;
  for(size_t i=0;i<mobile_optics.size();++i) {
    mobile_optics[i]={point(saved_objects[i],"p"),point(saved_objects[i],"velocity"),saved_objects[i].value("disabled",false)};
    if(mobile_optics[i].disabled) g.set_flag("disabled_"+spec["optics"]["objects"][i].value("id",""));
  }
}

void Relay::draw_optics() const {
  if(!spec.contains("optics"))return;
  auto beam=[&](const Ray& ray,float width,vec3 rgb,float glow) {
    const auto delta=ray.to-ray.from;const float len=glm::length(delta);if(len<.001f)return;
    const vec3 axis=std::abs(delta.y/len)>.9f ? vec3(1,0,0) : up;
    const auto at=glm::inverse(glm::lookAt((ray.from+ray.to)*.5f,ray.to,axis));
    ps1_draw(box,painted(rgb,glow),glm::scale(at,vec3(width,width,len)));
  };
  for(const auto& ray:optical_paths)beam(ray,.045f,vec3(1.f,.10f,.17f),.90f);
  for(const auto& ray:sentry_sights)beam(ray,.021f,vec3(.91f,.11f,.09f),.58f);
  const auto& o=spec["optics"];
  for(size_t i=0;i<mobile_optics.size();++i) {
    const auto& cfg=o["objects"][i];const auto& state=mobile_optics[i];
    if (cfg.contains("weight_plate")) {
      const auto& plate=cfg["weight_plate"];
      const auto p=point(plate,"p");
      const bool loaded=static_cast<int>(i)!=carried_optic && glm::distance(state.p-up*.32f,p)<.53f;
      draw_fixture(plate,p,{{"moving_tread",{0,loaded?-.033f:0,0}}});
    }
    const auto* mesh=load_glb(cfg.value("model",""),json::object());
    if(!mesh || mesh->nodes.empty())continue;
    auto at=glm::translate(glm::mat4(1),state.p-up*.32f);
    if(state.disabled && cfg.value("role","")=="sentry") at=glm::rotate(at,1.42f,vec3(0,0,1));
    model_draw(*mesh,glm::scale(at,vec3(cfg.value("model_scale",.75f))));
  }
  for(size_t i=0;i<optical_sensors.size();++i){
    const auto& sensor=o["sensors"][i];
    ps1_draw(box,painted(tint(optical_sensors[i]?"receiver_on":"receiver_ready"),.72f),
             pose(point(sensor,"p"),vec3(.16f,.16f,.16f)));
  }
}
