namespace Doomer {
static mat4 transform(vec3 p, float yaw) {
  return glm::rotate(glm::translate(mat4(1),p),yaw,vec3(0,1,0));
}

static const Model* registered_model(const std::string& glb) {
  if (glb.empty()) return nullptr;
  const auto* model = load_glb(glb,json::object());
  if (!model || model->nodes.empty()) {
    log_line("doomer shooter: model unavailable: %s",glb.c_str());
    return nullptr;
  }
  return model;
}

void Runtime::prepare_render() {
  world_free(world);
  world = {};
  world.env.sky = {.064f,.088f,.11f};
  world.env.ambient = {.052f,.059f,.079f};
  world.env.sun = {-.046f,.09f,.058f};
  world.env.fog = {9,34,.82f};
  // Keep cool exit light distinct from the low spill around hot machinery.
  auto& lights = world.env.lights;
  lights.push_back({stage.goal-stage.normal*1.4f+vec3(0,1.9f,0),{.08f,4.8f,5.6f},9.f});
  for (const auto& actor : stage.sentinels)
    lights.push_back({actor.p+vec3(0,2.8f,0),{4.5f,1.14f,.24f},8.f});
  if (stage.number == 1) {
    lights.push_back({{5.3f,.65f,33.4f},{6.f,1.07f,.14f},8.f});
    lights.push_back({{10.2f,3.1f,30.8f},{.05f,2.8f,4.25f},8.f});
    lights.push_back({{24.f,2.65f,23.f},{.1f,3.6f,4.2f},10.f});
    lights.push_back({{39.f,.65f,15.f},{5.f,.95f,.12f},8.f});
  } else {
    lights.push_back({{24,.8f,32},{7.f,1.4f,.1f},8.f});
    lights.push_back({{33.f,2.9f,39.f},{.08f,3.6f,4.8f},9.f});
    lights.push_back({{10.f,.7f,36.f},{5.f,1.f,.1f},8.f});
    lights.push_back({{39.f,2.7f,12.f},{.1f,3.6f,4.2f},9.f});
  }
  std::vector<Vertex> verts;
  std::vector<uint32_t> indices;
  for (const auto& b : stage.boxes) {
    if (!b.visible) continue;
    if (const auto* model = registered_model(b.glb)) {
      const auto pose = transform(b.p,b.yaw);
      world.items.push_back({model,glm::scale(glm::translate(pose,b.model_offset),b.model_scale),b.glb});
      continue;
    }
    // Survey geometry uses the fitted surfaces directly for blockout review.
    glm::vec3 colour(.23f,.25f,.28f);
    if (b.material == "grate") colour = {.31f,.30f,.28f};
    if (b.material == "molten") colour = {1.f,.29f,.04f};
    if (b.material == "boiler") colour = {.31f,.26f,.21f};
    if (b.material == "gate") colour = {.06f,.77f,.95f};
    uint8_t rgba[4];
    vertex_colour(rgba,colour,1);
    const auto first = verts.size();
    box_add(verts,indices,vec3(0),b.half*2.f,rgba);
    for (auto i = first; i < verts.size(); ++i) {
      verts[i].pos = b.p+rotate_y(verts[i].pos,b.yaw);
      verts[i].nrm = rotate_y(verts[i].nrm,b.yaw);
    }
  }
  if (!verts.empty()) world.boxes = mesh_create(verts,indices);
  if (!effect_mesh.count) {
    verts.clear();
    indices.clear();
    const uint8_t white[]{255,255,255,255};
    box_add(verts,indices,vec3(0),vec3(1),white);
    effect_mesh = mesh_create(verts,indices);
  }
  held_model = registered_model(stage.held_glb);
  sentinel_models.clear();
  for (const auto& e : stage.sentinels) sentinel_models.push_back(registered_model(e.glb));
}

static glm::quat gun_rotation(float yaw,float pitch,float roll) {
  return glm::angleAxis(glm::radians(yaw),vec3(0,1,0)) *
         glm::angleAxis(glm::radians(pitch),vec3(1,0,0)) *
         glm::angleAxis(glm::radians(roll),vec3(0,0,1));
}

static float easing(float x) {
  x = std::clamp(x,0.f,1.f);
  return x*x*(3-2*x);
}

float sentinel_hit_blend(const Sentinel& e) {
  if (!e.hp || !e.hit_response_ticks) return 0.f;
  return e.hit_response_ticks == 5 ? .5f : 1.f;
}

mat4 sentinel_instance(const Sentinel& e) {
  // Registered vertices use Ore XYZ = (-T,Y,N). Apply the 180-degree
  // correction outside the joint transforms and leave the blind frame intact.
  return mat4(vec4(e.normal.z,0,-e.normal.x,0),vec4(0,1,0,0),
              vec4(e.normal,0),vec4(e.p,1));
}

static float recoil_key(int since_release) {
  return .025f*std::clamp(std::min(since_release/2.f,(5-since_release)/3.f),0.f,1.f);
}

static int shutdown_settle_ticks(int held_since_release) {
  // A shutdown on the rising recoil key settles directly from that value.
  constexpr int ticks[] = {0,2,3,2,1,0};
  return ticks[held_since_release];
}

int sentinel_pose_tick(const Sentinel& e, int release_tick) {
  // Attack stores the next simulation age. Add the acquisition lead-in to
  // recover the current registered frame, including on the release step.
  if (e.hp) return e.attack ? e.attack+14 : 0;
  const int held = e.held_attack ? e.held_attack+14 : 0;
  const int elapsed = std::max(0,e.shutdown_elapsed-5);
  if (!elapsed) return held;
  if (held > release_tick+5) return held+elapsed;
  if (held >= release_tick && e.released) {
    const int settle = shutdown_settle_ticks(held-release_tick);
    if (elapsed <= settle) return held+elapsed;
    return std::max(0,release_tick-(elapsed-settle));
  }
  return std::max(0,std::min(held,release_tick)-elapsed);
}

SentinelBarrelPose sentinel_barrel(const Sentinel& e, int side, int tick, int release_tick) {
  const int since_release = tick-release_tick;
  const int returning = since_release-5;
  float lift = easing((tick-20)/11.f);
  float slide = -.110f*easing((tick-15)/5.f)+.190f*easing((tick-31)/7.f);
  float aim = easing((tick-(release_tick-12))/12.f);
  if (returning > 0) {
    lift = 1.f-easing((returning-10)/10.f);
    slide = .080f-.190f*easing((returning-4)/6.f)+.110f*easing((returning-20)/4.f);
    aim = 1.f-easing(returning/4.f);
  }
  const vec3 rest(side < 0 ? .764779874f : -.776729560f,.709014675f,.570f);
  const vec3 tuck(side < 0 ? -.164779874f : .176729560f,.770985325f,0);
  const vec3 carriage = rest+lift*tuck;
  const vec3 nominal = carriage+vec3(0,0,slide);
  const mat4 instance = sentinel_instance(e);
  const vec3 idle(0,-.309016994f,.951056516f);
  vec3 axis = idle;
  if (e.target_locked && aim > 0.f) {
    // Aim is measured from each nominal lip. During recovery the gimbal
    // returns to idle before either carriage or slide begins moving.
    const vec3 world_delta = e.locked-vec3(instance*vec4(nominal,1));
    const vec3 delta = glm::transpose(glm::mat3(instance))*world_delta;
    if (glm::dot(delta,delta) > 1e-10f) {
      const vec3 blended = glm::mix(idle,glm::normalize(delta),aim);
      if (glm::dot(blended,blended) > 1e-10f) axis = glm::normalize(blended);
    }
  }
  float recoil = 0.f;
  if (e.released && e.locked_barrel == side) {
    recoil = recoil_key(since_release);
    const int held_since_release = e.held_attack+14-release_tick;
    if (!e.hp && held_since_release >= 0 && held_since_release <= 5) {
      const int elapsed = std::max(0,e.shutdown_elapsed-5);
      recoil = std::max(0.f,recoil_key(held_since_release)-elapsed*(.025f/3.f));
    }
  }
  // The rest barrel's local +Z points rearward. model_draw applies the
  // imported registered inverse global bind after evaluating these locals.
  const vec3 z = -axis;
  const vec3 lateral = glm::cross(vec3(0,1,0),z);
  const vec3 x = glm::dot(lateral,lateral) > 1e-10f ? glm::normalize(lateral) : vec3(-1,0,0);
  const vec3 lip = nominal-axis*recoil;
  const mat4 barrel(vec4(x,0),vec4(glm::cross(z,x),0),vec4(z,0),vec4(lip-carriage,1));
  return {glm::translate(mat4(1),carriage),barrel,vec3(instance*vec4(lip,1)),
          vec3(instance*vec4(axis,0))};
}

float magazine_stroke(int tick) {
  // Approved reload plate keys in unscaled model metres.
  struct Key { int tick; float travel; };
  constexpr Key keys[] = {
    {0,0}, {8,0}, {11,.031f}, {12,.060f}, {21,.180f},
    {22,.180f}, {31,.035f}, {32,.029f}, {38,0}, {48,0},
  };
  for (size_t i = 1; i < sizeof(keys)/sizeof(keys[0]); ++i) {
    const auto& from = keys[i-1];
    const auto& to = keys[i];
    if (tick <= to.tick) {
      const float phase = float(tick-from.tick)/(to.tick-from.tick);
      return glm::mix(from.travel,to.travel,easing(phase));
    }
  }
  return 0.f;
}

void Runtime::draw(const Game& g, const mat4& view) const {
  if (hud.screen != Screen::Gameplay) return;
  world_draw(world);
  Material light;
  light.plain = true;
  light.unsnapped = true;
  const auto glow = [&](vec3 p,vec3 size,vec3 colour,mat4 basis = mat4(1)) {
    light.tint = colour;
    ps1_draw(effect_mesh,light,glm::scale(glm::translate(mat4(1),p)*basis,size));
  };

  for (size_t i = 0; i < enemies.size(); ++i) {
    const auto& e = enemies[i];
    const auto* model = sentinel_models[i];
    if (model) {
      const int release_tick = 15+e.windup+(hud.assisted ? 18 : 0);
      const int tick = sentinel_pose_tick(e,release_tick);
      const auto left = sentinel_barrel(e,-1,tick,release_tick);
      const auto right = sentinel_barrel(e,1,tick,release_tick);
      std::map<int,mat4> local;
      for (int j = 0; j < static_cast<int>(model->nodes.size()); ++j) {
        const auto& name = model->nodes[j].name;
        if (name == "carriage_left") local[j] = left.carriage;
        if (name == "carriage_right") local[j] = right.carriage;
        if (name == "barrel_left") local[j] = left.barrel;
        if (name == "barrel_right") local[j] = right.barrel;
      }
      model_draw(*model,sentinel_instance(e),&local);
    }
    if (e.flash) glow(e.flash_at,vec3(.055f),{1,.36f,.08f});
    if (e.hp && model) {
      const float hit = sentinel_hit_blend(e);
      const float warning = e.attack ? std::min(1.f,e.attack/36.f) : .15f;
      const vec3 impact_colour(1,.52f,.12f);
      glow(e.at({-.083648f,1.712788f,.470f}),vec3(.052f),
           glm::mix(vec3(warning,.28f*warning,.05f),impact_colour,hit));
      if (hit > 0.f) {
        // Registered vent emission centres, biased forward for the light pass.
        const mat4 basis = mat4(glm::mat3(sentinel_instance(e)));
        glow(e.at({.191f,1.148f,.28f}),{.040f,.037f,.012f},hit*impact_colour,basis);
        glow(e.at({-.131f,1.152f,.28f}),{.040f,.037f,.012f},hit*impact_colour,basis);
      }
    }
    if (e.hit_response_ticks >= 3)
      glow(e.hit_at,vec3(.035f*(e.hit_response_ticks-2)),{1,.52f,.12f});
  }
  for (const auto& shot : rounds) {
    const vec3 side = glm::normalize(glm::cross(shot.dir,std::abs(shot.dir.y) > .99f ?
                                                vec3(1,0,0) : vec3(0,1,0)));
    const mat4 axis(vec4(side,0),vec4(glm::cross(shot.dir,side),0),vec4(shot.dir,0),vec4(0,0,0,1));
    const float length = std::min(shot.travel,shot.damage ? .19f : .24f);
    glow(shot.p-shot.dir*length*.5f,shot.damage ? vec3(.09f,.09f,length) : vec3(.014f,.014f,length),
         shot.damage ? vec3(1,.16f,.025f) : vec3(1,.72f,.24f),axis);
  }
  if (!held_model) return;
  const auto aim = aim_from(g,g.player.position);
  mat4 camera = glm::inverse(view);
  camera[2] = -camera[2]; // authored gun +Z points forward
  const int shot_tick = recoil ? 7-recoil : 0;
  const float kick = shot_tick == 1 ? .008f : shot_tick >= 2 ? .018f*(6-shot_tick)/4.f : 0;
  const float kick_pitch = shot_tick == 1 ? 1.f : shot_tick >= 2 ? 2.5f*(6-shot_tick)/4.f : 0;
  vec3 camera_socket = vec3(view*vec4(aim.socket,1));
  camera_socket.z = -camera_socket.z;
  camera_socket.x += .004f;
  vec3 recoil_dir = vec3(view*vec4(aim.direction,0));
  recoil_dir.z = -recoil_dir.z;
  camera_socket -= kick*recoil_dir;
  const int reload = hud.reload_tick;
  const float blend = reload <= 8 ? easing(reload/8.f) : reload < 38 ? 1.f : easing((48-reload)/10.f);
  const vec3 mount = glm::mix(camera_socket,vec3(.059228f,-.093854f,.38f),blend);
  const auto rotation = glm::slerp(gun_rotation(-8.4f,kick_pitch,30),gun_rotation(-14,43,-12),blend);
  const mat4 pose = glm::scale(glm::translate(camera,mount)*glm::mat4_cast(rotation),vec3(.54f));
  std::map<int,mat4> local;
  const float stroke = magazine_stroke(reload);
  if (stroke > 0.f) {
    for (int i = 0; i < static_cast<int>(held_model->nodes.size()); ++i) {
      const auto& node = held_model->nodes[i];
      if (node.name == "magazine")
        local[i] = glm::translate(mat4(1),-stroke*glm::normalize(vec3(0,.958f,.287f)))*node_local(node);
    }
  }
  glDepthRange(0, .02);
  glFrontFace(GL_CW);
  model_draw(*held_model,pose,&local);
  glFrontFace(GL_CCW);
  if (recoil >= 5) glow(vec3(pose[3]),vec3(.011f,.011f,.017f),{1,.63f,.15f});
  glDepthRange(0,1);
}
}
