// Keep the draft separate from gameplay, saves, scripts and the normal Level session.
struct BuilderPreview {
  EdView view;
  World scene;
  WorldGen terrain;
  json rec, spec;
  bool active = false;
  int revision = 0;
  void clear() {
    world_free(scene);
    terrain.free_all();
    terrain = WorldGen{};
    spec = rec = nullptr;
    active = false;
  }
  bool event(const std::string& name, const std::string& what) {
    if (name == "ed_builder_end") {
      if (active) clear(), worker_resize(kWidth,kHeight);
      return true;
    }
    if (name == "ed_builder") {
      auto input = read_json(what);
      if (!input.is_object() || !input.contains("items")) return true;
      try {
        revision = input.at("revision").get<int>();
        auto next = Pieces::fill(std::move(input));
        auto world = next.value("world",json());
        if (world != spec || (world.is_object() && (!rec.contains("start") || rec["start"]!=next.at("start")))) {
          terrain.free_all();
          terrain = WorldGen{};
          spec = nullptr;
          if (world.is_object() && world.contains("biomes") && !world["biomes"].empty()) {
            terrain.setup(world,v3(next.at("start")));
            spec = world;
          }
        }
        auto built = world_build(next);
        world_free(scene);
        scene = std::move(built);
        rec = std::move(next);
        if (!active) worker_resize(kWidth,kHeight);
        active = view.on = true;
        view.fov = 60;
        view.sel = -1;
        ++view.version;
        worker_post("ed_built",std::to_string(revision));
      } catch (const std::exception& e) {
        log_line("Game Builder preview: %s",e.what());
        worker_post("ed_built","-1");
      }
      return true;
    }
    if (!active) return true;
    if (name == "ed_builder_cam") {
      sscanf(what.c_str(),"%f %f %f %f %f %d",&view.cam.x,&view.cam.y,&view.cam.z,&view.yaw,&view.pitch,&view.sel);
      ++view.version;
    } else if (name == "ed_builder_pick") {
      float x=0,y=0;
      int tool=0, rev=0;
      if (sscanf(what.c_str(),"%f %f %d %d",&x,&y,&tool,&rev)!=4 || rev!=revision) return true;
      auto ray = view.ray(x*kWidth,y*kHeight,kWidth,kHeight);
      auto hit = view.surface(rec,view.cam,ray,-1);
      float dist = hit.object>=0 ? hit.distance : !spec.is_object() && ray.y < -0.001f ? -view.cam.y/ray.y : -1;
      if (spec.is_object()) {
        for (float t=0; t<300 && (dist<0 || t<dist); t+=0.1f) {
          auto p=view.cam+ray*t;
          if (p.y<=terrain.surface(p.x,p.z)) {dist=t; break;}
        }
      }
      auto p = view.cam + ray*dist;
      int picked = view.pick(rec, view.cam, ray);
      char reply[192];
      snprintf(reply,sizeof reply,"%d %d %d %.4f %.4f %.4f %.4f",revision,tool,picked,p.x,p.y,p.z,dist);
      worker_post("ed_builder_hit",reply);
    }
    return true;
  }
  void draw() {
    if (spec.is_object()) terrain.update(view.cam + view.forward() * (view.cam.y / std::max(0.2f,-view.forward().y)));
    View v=scene.env;
    v.view=view.view();
    v.proj=view.proj(kWidth,kHeight);
    v.w=kWidth; v.h=kHeight;
    v.fog=glm::vec3(0);
    ps1_begin(v);
    world_draw(scene);
    for (auto& [cell,chunk]:terrain.chunks) world_draw(chunk);
    ps1_end();
    view.draw(rec);
  }
};
static BuilderPreview builder_preview;
