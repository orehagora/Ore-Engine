// --sim kit_checks (and the end of --sim checks): the level kit's sidecar colliders (world.cpp world_build) walked
// by the player in a running game, and the effect spawn list (world.h fx_*); time is stepped, never waited for.
#include "game.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static void play(Game& g, GodotRng& rng, const json& tmpl, const json& items, uint8_t* keys) { // a 100 m floor (top at 0) plus the items
  json r = {{"title", "KIT"}, {"prompt", "kit check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -90}}, {"fp", true},
            {"items", json::array({{{"p", {0, -0.25, 0}}, {"s", {100, 0.5, 100}}, {"c", "#556655"}}})}};
  for (const json& it : items) r["items"].push_back(it);
  quiet(g, rng);
  g.ready();
  g.ai = false; // the player's keys, not the auto-player
  g.load_record(Game::prepare(r));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  g.menu_choose(0);
  g.keys = keys, g.yaw = 0; // looking down -z (the template turns it the way its explorer walks)
}

void kit_checks(const json& tmpl) {
  GodotRng rng(7);
  uint8_t keys[512] = {};
  { // a corridor (four "solid_boxes"), its floor sunk to the ground's top: walked straight through, its side wall stops a walk sideways
    json corridor = {{"glb", "res://assets/level/kit_corridor_metal/kit_corridor_metal.glb"}, {"p", {0, -0.2, -5}}};
    Game g; play(g, rng, tmpl, json::array({corridor}), keys);
    size_t boxes = g.level.solids.size();
    g.player.position = glm::vec3(0, 0.05f, -2), keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 180 && g.player.position.z > -8; f++) step(g, DT);
    keys[SDL_SCANCODE_W] = 0;
    float through = g.player.position.z;
    g.player.position = glm::vec3(0, 0.05f, -5), g.player.velocity = glm::vec3(0), keys[SDL_SCANCODE_D] = 1;
    for (int f = 0; f < 120; f++) step(g, DT);
    keys[SDL_SCANCODE_D] = 0;
    check(boxes == 5 && through < -7.5f && g.player.position.x < 0.7f && fabsf(g.player.position.z + 5) < 0.1f,
          fmt("kit: a corridor's four solid_boxes: walked through it (z %.2f), its wall stops a walk sideways (x %.2f; %d solids)", through, g.player.position.x, (int)boxes));
    g.free_all();
  }
  { // a ramp (sidecar "slope", rising 1 m towards -z): walked up to its top, and back down; its high end is a wall from behind
    json ramp = {{"glb", "res://assets/level/kit_ramp_stone/kit_ramp_stone.glb"}, {"p", {0, 0, -5}}};
    Game g; play(g, rng, tmpl, json::array({ramp}), keys);
    g.player.position = glm::vec3(0, 0.05f, -2), keys[SDL_SCANCODE_W] = 1;
    float top = 0;
    for (int f = 0; f < 180 && g.player.position.z > -5.9f; f++) step(g, DT), top = std::max(top, g.player.position.y);
    keys[SDL_SCANCODE_W] = 0, keys[SDL_SCANCODE_S] = 1;
    for (int f = 0; f < 180 && g.player.position.z < -1; f++) step(g, DT);
    keys[SDL_SCANCODE_S] = 0;
    float down = g.player.position.y;
    g.player.position = glm::vec3(0, 0.05f, -8), g.player.velocity = glm::vec3(0), keys[SDL_SCANCODE_S] = 1;
    for (int f = 0; f < 120; f++) step(g, DT);
    keys[SDL_SCANCODE_S] = 0;
    check(g.level.slopes.size() == 1 && top > 0.9f && top < 1.05f && fabsf(down) < 0.05f && g.player.position.z < -5.99f && g.player.position.z > -6.3f && g.player.position.y < 0.1f,
          fmt("kit: a ramp's slope walked up to %.2f m (top 1), back down to %.2f; its high end stops a walk from behind (z %.2f, y %.2f)", top, down, g.player.position.z, g.player.position.y));
    g.free_all();
  }
  { // the open-air kit (set A) and set B's buildings and guns: each loads with its own pictures; the bridge's ramp and deck are
    // walked up and along, a cliff stops a walk, the hangar's doorway is walked into (its solid_boxes)
    const char* names[] = {"level/oa_ground_4", "level/oa_cliff_straight_8", "level/oa_rock_arch", "level/oa_bridge_ramp", "level/oa_bridge_deck",
                           "level/oa_water_4", "level/b_hangar_walkin", "level/b_dome_tower", "props/gun_rifle"};
    const float at[][3] = {{-30, 0, 0}, {0, 0, -5}, {-30, 0, -20}, {10, 0, -4}, {10, 0, -6}, {-20, 0, 10}, {30, 0, -10}, {-40, 0, 20}, {-10, 0, 10}};
    json items = json::array();
    for (int i = 0; i < 9; i++) {
      std::string n = names[i], f = n.substr(n.find('/') + 1);
      items.push_back({{"glb", "res://assets/" + n + "/" + f + ".glb"}, {"p", {at[i][0], at[i][1], at[i][2]}}});
    }
    Game g; play(g, rng, tmpl, items, keys);
    std::string bad;
    for (const json& it : items) {
      const Model* m = load_glb(it["glb"], json::object());
      int meshes = 0, painted = 0;
      for (const Node& n : m->nodes) meshes += n.mesh.count > 0, painted += n.mesh.count > 0 && n.mat.tex && n.mat.tex != world_material().tex;
      if (!meshes || painted < meshes) bad += fmt(" %s (%d of %d parts with their picture)", it["glb"].get<std::string>().c_str(), painted, meshes);
    }
    check(bad.empty(), "kit: set A and B pieces load with their own pictures:" + (bad.empty() ? std::string(" all 9") : bad));
    auto walk = [&](glm::vec3 from, int frames, float stop_z) {
      g.player.position = from, g.player.velocity = glm::vec3(0), keys[SDL_SCANCODE_W] = 1;
      for (int f = 0; f < frames && g.player.position.z > stop_z; f++) step(g, DT);
      keys[SDL_SCANCODE_W] = 0;
      return g.player.position;
    };
    glm::vec3 bridge = walk({10, 0.05f, -1}, 240, -6.6f), cliff = walk({0, 0.05f, -2}, 180, -9), hangar = walk({30, 0.05f, -2}, 360, -20);
    check(bridge.z < -6.5f && fabsf(bridge.y - 0.5f) < 0.08f, fmt("kit: oa_bridge_ramp walked up onto oa_bridge_deck (z %.2f, y %.2f, deck top 0.5)", bridge.z, bridge.y));
    check(cliff.z > -5.0f && cliff.z < -4.0f, fmt("kit: oa_cliff_straight_8 stops a walk at its face (z %.2f, face at -5)", cliff.z));
    check(hangar.z < -10.0f && hangar.z > -12.05f && fabsf(hangar.x - 30) < 0.2f,
          fmt("kit: b_hangar_walkin's doorway walked into, to its back wall (z %.2f, doorway at -5, back wall at -12; x %.2f)", hangar.z, hangar.x));
    g.free_all();
  }
  { // the effect spawn list: a spawned effect is there while it plays and gone after its sidecar's life
    Game g; play(g, rng, tmpl, json::array(), keys);
    bool model = std::filesystem::exists(res_path("res://assets/effects/fx_puff/fx_puff.glb"));
    bool spawned = fx_spawn(g.level, "fx_puff", glm::vec3(0, 1, -3)), missing = fx_spawn(g.level, "fx_no_such", glm::vec3(0));
    size_t at_once = g.level.fx.size();
    for (int f = 0; f < 6; f++) step(g, DT);
    size_t playing = g.level.fx.size();
    for (int f = 0; f < 60; f++) step(g, DT);
    check(!missing && spawned == model && at_once == (model ? 1u : 0u) && playing == at_once && g.level.fx.empty(),
          fmt("kit: fx_puff %s spawned (%d), still playing after 0.1 s (%d), gone after 1.1 s (%d); an unknown effect spawns nothing", model ? "model there:" : "model NOT there (assets/effects):", (int)at_once, (int)playing, (int)g.level.fx.size()));
    g.free_all();
  }
}
