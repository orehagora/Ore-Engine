// Physical puzzle fixtures shared by the later test chambers.
bool Relay::use_chamber_switch(Game& g) {
  const auto controls = spec.find("chamber_switches");
  if (controls == spec.end()) return false;
  const vec3 eye = g.player.position + up * Game::EYE;
  for (size_t index = 0; index < controls->size(); ++index) {
    const auto& control = (*controls)[index];
    const vec3 offset = point(control, "p") - eye;
    if (glm::length(offset) > 2.35f || glm::dot(facing(g),glm::normalize(offset)) < .925f) continue;
    const std::string id = control.at("id").get<std::string>();
    if (!required_flags_met(control,g) || g.flag(id)) return true;
    float range = glm::length(offset) - .11f;
    vec3 normal;
    for (const auto& solid : g.level.solids)
      if (hit_box(eye,glm::normalize(offset),solid.centre,solid.size,range,normal,solid.yaw)) return true;
    g.set_flag(id);
    g.happened("interact",id);
    g.sfx("ui_select");
    if (control.contains("seconds") && index < switch_timers.size()) switch_timers[index] = control["seconds"].get<float>();
    return true;
  }
  return false;
}

void Relay::tick_chamber_devices(Game& g, float dt) {
  for (size_t i = 0; i < switch_timers.size(); ++i) {
    if (switch_timers[i] <= 0 || (switch_timers[i] -= dt) > 0) continue;
    const auto id = spec["chamber_switches"][i].value("id", "");
    g.set_flag(id, false);
    g.happened("switch_off", id);
  }
  if (const auto curtain=spec.find("laser_curtain"); curtain!=spec.end()) {
    if (in_zone(g.player.position+up*.87f,*curtain)) {
      respawn(g);
      return;
    }
    if (cube.present && cube.held) {
      float t=1.f;
      vec3 normal;
      if (saw_curtain_cargo && !g.flag("reflector_through_curtain") &&
          hit_box(last_curtain_cargo,cube.centre-last_curtain_cargo,point(*curtain,"p"),point(*curtain,"s"),t,normal)) {
        g.set_flag("reflector_through_curtain");
        g.happened("relay","reflector_through_curtain");
      }
      last_curtain_cargo=cube.centre;
    }
    saw_curtain_cargo=cube.present && cube.held;
  }
  if (const auto stop=spec.find("player_bridge_stop"); stop!=spec.end() &&
      required_flags_met(*stop,g) && !g.flag("player_bridge_intercepted") && bridges.size()>1) {
    for (size_t i=1; i<bridges.size(); ++i) {
      const vec3 shoulder = g.player.position+up*.79f;
      const vec3 edge = glm::max(glm::abs(shoulder-bridges[i].centre)-bridges[i].size*.5f,vec3(0));
      if (glm::length(edge) < .38f && !g.player.on_floor) {
        g.set_flag("player_bridge_intercepted");
        g.happened("relay","player_bridge_intercepted");
        break;
      }
    }
  }
  const auto stream = spec.find("gel_dropper");
  if (stream != spec.end()) {
    drip_timer -= dt;
    if (drip_timer <= 0 && required_flags_met(*stream,g)) {
      gel_drops.push_back({point(*stream,"p"),point(*stream,"velocity")});
      drip_timer = std::clamp(stream->value("interval",.18f),.08f,1.f);
    }
    for (auto& drop : gel_drops) {
      drop.age += dt;
      drop.velocity.y -= g.rec["mover"].value("gravity",17.f) * dt;
      if (transfer(drop.centre,drop.velocity,.085f,.085f,dt)) drop.crossed = true;
      float t = dt;
      vec3 normal;
      bool struck = false;
      for (const auto& solid : g.level.solids)
        struck |= hit_box(drop.centre,drop.velocity,solid.centre,solid.size+vec3(.09f),t,normal,solid.yaw);
      drop.centre += t * drop.velocity;
      if (!struck) continue;
      if (drop.crossed) for (const auto& target : stream->at("targets")) {
        const auto name = target.at("id").get<std::string>();
        if (g.flag(name) || !in_zone(drop.centre,target) || !required_flags_met(target,g)) continue;
        g.set_flag(name);
        painted_targets.push_back(name);
        g.happened("gel",name);
        g.sfx("ui_select");
      }
      drop.age = 5.f;
    }
    std::erase_if(gel_drops,[](const GelDrop& drop){ return drop.age >= 5.f; });
  }
  const auto targets = spec.find("field_targets");
  if (targets != spec.end()) for (const auto& target : *targets) {
    const auto name = target.at("id").get<std::string>();
    if (g.flag(name) || !required_flags_met(target,g)) continue;
    const size_t first = target.value("redirected",true) ? 1 : 0;
    for (size_t i = first; i < rays.size(); ++i) {
      if (segment_distance(point(target,"p"),rays[i]) > target.value("radius",.74f)) continue;
      g.set_flag(name);
      g.happened("field_target",name);
      g.sfx("ui_select");
      break;
    }
  }
}

void Relay::draw_chamber_devices() const {
  if (const auto curtain=spec.find("laser_curtain"); curtain!=spec.end()) {
    const vec3 centre=point(*curtain,"p"), size=point(*curtain,"s");
    const vec3 line(size.x,.029f,size.z);
    for (float h=-size.y*.47f; h<size.y*.49f; h+=.23f)
      ps1_draw(box,painted({1.f,.10f,.08f},.9f),pose(centre+up*h,line));
  }
  for (const auto& drop : gel_drops)
    ps1_draw(box,painted({.18f,.49f,.97f},.34f),pose(drop.centre,{.15f,.21f,.15f}));
  if (const auto stream = spec.find("gel_dropper"); stream != spec.end())
    for (const auto& target : stream->at("targets")) {
      const auto id = target.at("id").get<std::string>();
      if (std::find(painted_targets.begin(),painted_targets.end(),id) == painted_targets.end()) continue;
      ps1_draw(box,painted({.16f,.47f,.95f},.26f),
               pose(point(target,"mark"),point(target,"mark_size")));
    }
}
