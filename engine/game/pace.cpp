// Human pace (pace.h).
#include "pace.h"
#include "combat.h"
#include "game.h"
#include "library.h"
#include "pack.h"
#include "physics.h"
#include "traverse.h"
using nlohmann::json;

// The numbers when neither tune.json "human_pace" nor the record's "bot" sets them.
static const json DEFAULTS = {{"walk", 0.6}, {"zone_m", 16}, {"look_s", 2.5}, {"look_chance", 0.7}, {"detour_chance", 0.25}, {"detour_s", 4},
                              {"break_m", 6}, {"break_give_up_s", 5}, {"shop_s", 4}, {"choice_s", 3}, {"reaction_s", 0.8}, {"miss_chance", 0.3},
                              {"miss_s", 0.5}, {"rethink_s", 8}, {"seed", 1}};

std::shared_ptr<Pace> Pace::make(const json& rec) {
  json bot = rec.value("bot", json::object());
  bool human = bot.is_object() && bot.value("pace", "") == "human";
  if (!human && !rec.contains("built_until")) return nullptr;
  auto p = std::make_shared<Pace>();
  p->human = human, p->cfg = DEFAULTS;
  json t = json::parse(Lib::read("res://library/tune.json", Json::object()).dump()).value("human_pace", json::object());
  for (const json* over : {&t, &bot})
    if (over->is_object())
      for (auto& [k, v] : over->items())
        if (v.is_number()) p->cfg[k] = v;
  p->rng = GodotRng((uint64_t)p->cfg.value("seed", 1.0));
  return p;
}

static glm::vec3 flat(glm::vec3 v) { return glm::vec3(v.x, 0, v.z); }

glm::vec3 Pace::steer(Game& g, glm::vec3 want, float dt) {
  if (g.state != "play") return want;
  glm::vec3 me = g.player.position;
  if (human) { // no headway for a while (walking, wedged or a move that never ends): tries another way, as a person would
    if (glm::length(flat(me - anchor)) > 1.5f) anchor = me, still_t = 0;
    else if (pause_t <= 0 && (still_t += dt) > num("rethink_s")) {
      float a = rng.randf() * 6.2831853f;
      detour = glm::vec3(sinf(a), 0, cosf(a)), detour_t = num("detour_s"), still_t = 0, breaking = -1;
    }
  }
  bool busy = detour_t <= 0 && ((!g.player.on_floor && fabsf(g.player.velocity.y) > 0.5f) || want.y > 0 || (g.trav && (g.trav->hop >= 0 || g.trav->rail >= 0))); // a jump, glide or rail under way: full speed, no stops (wedged off the floor and still is not busy)
  if (human && busy && lingered) g._linger = 0, lingered = false;
  if (human && !busy) {
    std::pair<int, int> zone{(int)floorf(me.x / num("zone_m")), (int)floorf(me.z / num("zone_m"))};
    if (!zones.count(zone)) { // a new zone: look round, or now and then a side path
      bool first = zones.empty();
      zones.insert(zone);
      float r = rng.randf();
      if (!first && r < num("look_chance")) pause_t = num("look_s");
      else if (!first && r < num("look_chance") + num("detour_chance")) {
        float a = rng.randf() * 6.2831853f;
        detour = glm::vec3(sinf(a), 0, cosf(a)), detour_t = num("detour_s");
      }
    }
    if (g.pack && g.pack->spec.contains("shops") && g.pack->spec["shops"].is_object())
      for (auto& [name, s] : g.pack->spec["shops"].items()) // a shop it comes to: reads the list a while
        if (json at = s.value("at", json::array()); at.size() >= 2 && !shops.count(name) &&
                                                     glm::length(glm::vec2(me.x - at[0].get<float>(), me.z - at[1].get<float>())) < s.value("reach", 2.5f) + 1.0f)
          shops.insert(name), pause_t = std::max(pause_t, num("shop_s"));
    bool drove = true; // this step's walk is the pace's own, not the route's
    if (pause_t > 0 && !fighting) {
      pause_t -= dt;
      if (g.fp) g.yaw += 1.2f * dt;
      else g.body_yaw += 1.2f * dt;
      want.x = want.z = 0;
    } else if (detour_t > 0 && !fighting) detour_t -= dt, want = glm::vec3(detour.x, want.y, detour.z);
    else if (!g.phys || !g.arena || fighting) drove = false;
    else { // a container on the way: breaks it (its drops are gathered as before)
      drove = false;
      int i = breaking >= 0 && breaking < (int)g.phys->bodies.size() && !g.phys->bodies[breaking].broken ? breaking : g.phys->target(g, num("break_m"), false);
      if (i >= 0 && (i == breaking || !tried.count(i))) {
        if (i != breaking) breaking = i, break_t = 0, tried.insert(i);
        glm::vec3 to = flat(g.phys->bodies[i].p - me);
        if ((break_t += dt) > num("break_give_up_s")) breaking = -1;
        else if (glm::length(to) < 1.5f) g.arena->strike(to), want = glm::vec3(0, want.y, 0), drove = true;
        else want = glm::vec3(glm::normalize(to).x, want.y, glm::normalize(to).z), drove = true;
      } else breaking = -1;
    }
    if (drove) g._linger = std::max(g._linger, 0.05f), lingered = true; // standing or walking off on purpose is not being stuck (Game::_bot)
    else if (lingered) g._linger = 0, lingered = false;                  // a fixed level never runs it down itself
    want.x *= num("walk"), want.z *= num("walk");
  }
  if (g.rec.contains("built_until") && g.rec["built_until"].is_array() && g.rec["built_until"].size() == 4) { // never past built content
    const json& b = g.rec["built_until"];
    float x0 = b[0].get<float>(), z0 = b[1].get<float>(), x1 = b[2].get<float>(), z1 = b[3].get<float>();
    if ((me.x <= x0 && want.x < 0) || (me.x >= x1 && want.x > 0)) want.x = 0;
    if ((me.z <= z0 && want.z < 0) || (me.z >= z1 && want.z > 0)) want.z = 0;
  }
  return want;
}

bool Pace::late(Game& g, float dt) {
  if (!human || !g.arena) return holding = false;
  // the record's "bot" "sense": how far a foe starts a fight (a gun match: the 30 m Guns::_bot shoots at), else the arena's
  bool threat = (bool)g.arena->mobs.threat(g.player.position, num("sense") > 0 ? num("sense") : g.arena->spec.value("sense", 12.0f));
  if (threat && !fighting) react_t = num("reaction_s"), fight_t = 0; // it sees the creature a moment late
  fighting = threat;
  if (fighting && (fight_t += dt) >= 1.0f) { // once a second in a fight: maybe a miss
    fight_t = 0;
    if (rng.randf() < num("miss_chance")) miss_t = num("miss_s");
  }
  react_t -= dt, miss_t -= dt;
  return holding = fighting && (react_t > 0 || miss_t > 0);
}
