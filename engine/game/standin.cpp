// standin.h: mechanics that waited for a model, drawn with stand-ins until it exists; all rules in StandIn::steer.
#include "standin.h"
#include "traverse.h"
#include "combat.h"
#include "extras_c.h"
#include "extras_f.h"
#include "gdmath.h"
#include "pack.h"
#include "physics.h"
#include "race.h"
#include "squad.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"healing_items", "farm", "grapple", "zip_lines", "ghost_hunt", "goal_frames", "kart_items",
                             "race_track", "light_pickups", "summons", "housing"};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 at3(const json& a) { return {a[0].get<float>(), a.size() > 2 ? a[1].get<float>() : 0.0f, a[a.size() - 1].get<float>()}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 toward(glm::vec3 from, glm::vec3 to) { glm::vec3 d(to.x - from.x, 0, to.z - from.z); float l = glm::length(d); return l > 1e-4f ? d / l : glm::vec3(0); }
static Ride* ride_of(Game& g) { return g.rides && g.rides->riding >= 0 ? &g.rides->list[g.rides->riding] : nullptr; }
static json& hud_of(Game& g) { json& s = Ui::of(g).spec; if (!s.contains("hud")) s["hud"] = json::array(); return s["hud"]; }

std::string model_res(const std::string& name) {
  if (name.empty()) return "";
  if (name.rfind("res://", 0) == 0) return std::filesystem::exists(res_path(name)) ? name : "";
  for (const char* dir : {"props", "pickups", "enemies", "level", "actors"}) {
    std::string r = std::string("res://assets/") + dir + "/" + name + "/" + name + ".glb";
    if (std::filesystem::exists(res_path(r))) return r;
  }
  return "";
}
// the model an entry wants, else its stand-in, else null (a tinted box is drawn)
static const Model* model_of(const json& c, const char* want, const char* stand_in = "") {
  std::string r = model_res(c.value("model", std::string(want)));
  if (r.empty()) r = model_res(c.value("stand_in", std::string(stand_in)));
  return r.empty() ? nullptr : load_glb(r, json::object());
}
// a place from the record: in an endless world its y is the height over the ground there
static glm::vec3 placed(Game& g, const json& a) {
  glm::vec3 p = at3(a);
  if (g.has_gen) p.y += (float)g.gen.surface(p.x, p.z);
  return p;
}
static std::vector<StandIn::Spot> spots(Game& g, const json& list) {
  std::vector<StandIn::Spot> v;
  for (auto& a : list) v.push_back({placed(g, a)});
  return v;
}
static void box(glm::mat4 at, const char* colour) {
  Material m = world_material();
  m.tint = hex_colour(colour), m.unsnapped = true;
  ps1_draw(godot_mesh(false, 0), m, at);
}
static void line_box(glm::vec3 a, glm::vec3 b, float w, const char* colour) { // a thin box from a to b (a rope, a cable)
  glm::vec3 d = b - a;
  float l = glm::length(d);
  if (l < 1e-3f) return;
  glm::vec3 up = fabsf(d.y / l) > 0.99f ? glm::vec3(1, 0, 0) : glm::vec3(0, 1, 0);
  glm::mat4 f = glm::inverse(glm::lookAt(a, b, up)); // -z runs from a to b
  box(glm::scale(glm::translate(f, glm::vec3(0, 0, -l * 0.5f)), glm::vec3(w, w, l)), colour);
}
static void show(const Model* m, glm::vec3 p, float yaw, glm::vec3 s, const char* colour, glm::vec3 box_s) {
  glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), p), yaw, glm::vec3(0, 1, 0));
  if (m) model_draw(*m, glm::scale(at, s));
  else box(glm::scale(glm::translate(at, glm::vec3(0, box_s.y * 0.5f, 0)), box_s), colour);
}

std::shared_ptr<StandIn> StandIn::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.contains("summons") && !(rec.contains("squad") && rec["squad"].is_object())) c.erase("summons"); // extras_c's state alone (no helpers to call)
  if (c.empty()) return nullptr;
  auto x = std::make_shared<StandIn>();
  x->cfg = c;
  return x;
}

void StandIn::setup(Game& g) {
  if (has("healing_items") && !g.arena) cfg.erase("healing_items"); // healing is the combat key's health
  if (has("healing_items")) {
    auto& c = cfg["healing_items"];
    potions = spots(g, c.value("at", json::array())), potion_m = model_of(c, "potion_bottle");
    std::string item = c.value("item", "potion");
    if (g.pack) g.pack->add(item, (int)num(c, "start", 1)); else carried = (int)num(c, "start", 1);
    hud_of(g).push_back({{"kind", "counter"}, {"text", "POTIONS {potions} (5)"}, {"at", {4, -24}}});
    Ui::of(g).vars["potions"] = g.pack ? g.pack->count(item) : carried;
  }
  if (has("farm"))
    for (auto& e : cfg["farm"].value("animals", json::array())) {
      Animal a;
      a.kind = e.value("kind", "cow"), a.gives = e.value("gives", "milk");
      a.home = a.p = placed(g, e.value("at", json::array({0, 0})));
      a.every = num(e, "every", 20), a.scale = num(e, "scale", 1), a.roam = num(e, "roam", 2.5f);
      a.m = model_of(e, a.kind.c_str(), "goat");
      animals.push_back(a);
    }
  if (has("grapple")) {
    float l = num(cfg["grapple"], "ledge", 1.6f); // a ledge under each point to land on (0: none, the point is on something)
    for (auto& a : cfg["grapple"].value("points", json::array())) {
      hooks.push_back(placed(g, a));
      if (l > 0) g.level.solids.push_back({hooks.back() - glm::vec3(0, 0.15f, 0), glm::vec3(l, 0.3f, l), 0});
    }
    hook_m = model_of(cfg["grapple"], "grappling_hook");
  }
  if (has("zip_lines"))
    for (auto& e : cfg["zip_lines"].value("lines", json::array())) zips.push_back({placed(g, e["from"]), placed(g, e["to"])});
  if (has("ghost_hunt")) {
    for (auto& a : cfg["ghost_hunt"].value("ghosts", json::array())) ghosts.push_back(placed(g, a)), found.push_back(false);
    ghost_m = model_of(cfg["ghost_hunt"], "ghost");
    hud_of(g).push_back({{"kind", "counter"}, {"text", "EMF {emf}  GHOSTS {ghosts}/" + std::to_string(ghosts.size())}, {"at", {4, -34}}});
    Ui::of(g).vars["emf"] = 0, Ui::of(g).vars["ghosts"] = 0;
  }
  if (has("goal_frames") && !g.phys) cfg.erase("goal_frames");
  if (has("goal_frames")) {
    std::string r = model_res(cfg["goal_frames"].value("model", std::string("goal_frame")));
    json side = r.empty() ? json() : sidecar(r);
    if (side.is_object() && side.contains("size")) goal_size = at3(side["size"]);
    goal_m = r.empty() ? nullptr : load_glb(r, json::object());
    hud_of(g).push_back({{"kind", "counter"}, {"text", "GOALS {goals}"}, {"at", {4, -44}}});
    Ui::of(g).vars["goals"] = 0;
  }
  if (has("kart_items") && !g.race) cfg.erase("kart_items");
  if (has("race_track") && !g.race) cfg.erase("race_track");
  if (has("kart_items")) box_m = model_of(cfg["kart_items"], "item_crate");
  if (has("race_track")) kerb_m = model_of(cfg["race_track"], "track_kerb");
  if (has("light_pickups") && !(g.xf && g.xf->has("torch") && g.pack)) cfg.erase("light_pickups"); // batteries are the torch's, in the bag
  if (has("light_pickups")) cells = spots(g, cfg["light_pickups"].value("at", json::array())), cell_m = model_of(cfg["light_pickups"], "battery_cell");
  if (has("summons") && !(g.squad && g.xc && g.xc->sm)) cfg.erase("summons");
}

bool StandIn::edge(Game& g, const char* action) {
  bool live = true; // a key the table has switched off in this game (heal, grapple and reveal are off in a tactical match) does nothing
  for (auto& a : Game::key_actions())
    if (!strcmp(a.action, action)) live = a.live(g);
  bool now = live && !g.ai && g.held(action), was = held_.count(action) > 0;
  now ? (void)held_.insert(action) : (void)held_.erase(action);
  return now && !was;
}

void StandIn::lay(Game& g) { // once the race has its checkpoints: the item boxes, the road and its kerbs
  Race& R = *g.race;
  int n = (int)R.pts.size();
  if (laid || n < 3 || !g.rides) return;
  laid = true;
  RideEnv e = g.rides->env(g);
  auto ground = [&](glm::vec3 p) { float h = e.ground(p.x, p.z, 1e9f); return h < -1e8f ? p.y : h; };
  if (has("kart_items")) {
    auto& c = cfg["kart_items"];
    if (c.contains("boxes")) for (auto& a : c["boxes"]) { glm::vec3 p = at3(a); p.y = ground(p); boxes.push_back({p}); }
    else
      for (int i = 1, every = std::max(1, (int)num(c, "every", 3)); i < n; i += every) { // a row of three across the track
        glm::vec3 a = R.pts[i], b = R.pts[(i + 1) % n], mid = (a + b) * 0.5f, side = glm::normalize(glm::cross(b - a, glm::vec3(0, 1, 0)));
        for (float k : {-0.3f, 0.0f, 0.3f}) { glm::vec3 p = mid + side * (k * R.width); p.y = ground(p); boxes.push_back({p}); }
      }
  }
  if (has("race_track")) {
    float off = num(cfg["race_track"], "offroad", 0.6f);
    for (Ride& v : R.cars) v.spec["offroad"] = off;
    if (Ride* me = R.ride_of(g, 0)) me->spec["offroad"] = off;
    for (int i = 0; i < n; i++) {
      glm::vec3 a = R.pts[i], b = R.pts[(i + 1) % n], mid = (a + b) * 0.5f, d = b - a;
      mid.y = ground(mid) + 0.03f;
      float yaw = atan2f(d.x, d.z);
      road_at.push_back(glm::scale(glm::rotate(glm::translate(glm::mat4(1), mid), yaw, glm::vec3(0, 1, 0)), glm::vec3(R.width, 0.04f, glm::length(d) + R.width * 0.5f)));
      glm::vec3 side = glm::normalize(glm::cross(d, glm::vec3(0, 1, 0))) * (R.width * 0.5f);
      for (glm::vec3 p : {a + side, a - side}) { p.y = ground(p); kerb_at.push_back(glm::rotate(glm::translate(glm::mat4(1), p), yaw, glm::vec3(0, 1, 0))); }
    }
  }
}

void StandIn::road(Game& g, RideEnv& e) const {
  if (!cfg.contains("race_track") || !g.race || g.race->pts.size() < 3) return;
  const Race* R = g.race.get();
  auto was = e.road;
  e.road = [R, was](float x, float z) {
    int n = (int)R->pts.size();
    glm::vec2 p(x, z);
    for (int i = 0; i < n; i++) {
      glm::vec2 a(R->pts[i].x, R->pts[i].z), b(R->pts[(i + 1) % n].x, R->pts[(i + 1) % n].z), ab = b - a;
      float t = std::clamp(glm::dot(p - a, ab) / std::max(1e-6f, glm::dot(ab, ab)), 0.0f, 1.0f);
      if (glm::length(p - (a + ab * t)) <= R->width * 0.5f + 0.5f) return true;
    }
    return was && was(x, z);
  };
}

glm::vec3 StandIn::steer(Game& g, glm::vec3 want, float dt) {
  t += dt;
  doing.clear();
  const bool bot = g.ai;
  const glm::vec3 me = g.player.position;
  Mobs* ms = g.arena ? &g.arena->mobs : nullptr;
  auto foe_near = [&](float within) {
    if (ms)
      for (auto& c : ms->live)
        if (c->mode != "dead" && ms->hostile(*c) && flat(c->p, me) < within) return true;
    return false;
  };
  auto go = [&](glm::vec3 to, const std::string& why) { want = toward(me, to), doing = why; };

  if (has("healing_items")) { // pick up, carry, drink
    auto& c = cfg["healing_items"];
    std::string item = c.value("item", "potion");
    float reach = num(c, "reach", 1.3f);
    int best = -1;
    for (int i = 0; i < (int)potions.size(); i++) {
      Spot& s = potions[i];
      if (!s.on) continue;
      if (flat(s.p, me) < reach && fabsf(s.p.y - me.y) < 2.5f) {
        s.on = false;
        if (g.pack) g.pack->add(item, 1); else carried++;
        g.hud = "GOT A " + item, g.hud_t = 1.5f, g.happened("got", item);
      } else if (best < 0 || flat(s.p, me) < flat(potions[best].p, me)) best = i;
    }
    int have = g.pack ? g.pack->count(item) : carried;
    Survival& life = g.arena->life;
    bool hurt = life.hp < life.max_hp && !life.dead;
    if (have > 0 && hurt && (edge(g, "heal") || (bot && life.hp < num(c, "below", 0.5f) * life.max_hp))) {
      if (g.pack) g.pack->take(item, 1); else carried--;
      life.hp = std::min(life.max_hp, life.hp + (int)num(c, "heal", 8)), drunk++, have--;
      Ui::pop(g, me + glm::vec3(0, 2, 0), "+" + std::to_string((int)num(c, "heal", 8)), glm::vec4(0.4f, 1, 0.4f, 1));
      g.happened("healed_item", item);
    }
    Ui::of(g).vars["potions"] = have;
    if (bot && best >= 0 && have < 2 && !foe_near(8) && flat(potions[best].p, me) < 30) go(potions[best].p, "fetch the " + item + ", " + std::to_string((int)flat(potions[best].p, me)) + " m");
  }

  if (has("farm")) { // they roam; a ready one gives its produce to whoever walks up
    float reach = num(cfg["farm"], "reach", 1.8f);
    int best = -1;
    for (int i = 0; i < (int)animals.size(); i++) {
      Animal& a = animals[i];
      float k = (float)t * 0.15f + i * 2.1f;
      glm::vec3 to = a.home + glm::vec3(cosf(k), 0, sinf(k * 0.7f)) * a.roam, was = a.p;
      if (g.has_gen) to.y = (float)g.gen.surface(to.x, to.z);
      a.p = to;
      if (flat(to, was) > 1e-4f) a.yaw = atan2f(to.x - was.x, to.z - was.z);
      a.ready = std::max(0.0f, a.ready - dt);
      if (a.ready > 0) continue;
      if (flat(a.p, me) < reach + 0.6f * a.scale && fabsf(a.p.y - me.y) < 2.5f) {
        a.ready = a.every, gathered++;
        if (g.pack) g.pack->add(a.gives, 1);
        Ui::pop(g, a.p + glm::vec3(0, 1.8f, 0), "+1 " + a.gives);
        g.happened("gathered", a.gives);
      } else if (best < 0 || flat(a.p, me) < flat(animals[best].p, me)) best = i;
    }
    if (bot && best >= 0 && flat(animals[best].p, me) < 40) go(animals[best].p, "gather " + animals[best].gives + " from the " + animals[best].kind);
  }

  if (has("grapple")) { // the rope pulls straight to the point; at it, you stand there
    auto& c = cfg["grapple"];
    float range = num(c, "range", 25), speed = num(c, "speed", 18);
    if (hook >= 0) {
      glm::vec3 to = hooks[hook] + glm::vec3(0, 0.1f, 0), d = to - g.player.position;
      float l = glm::length(d), step = speed * dt;
      g.player.velocity = glm::vec3(0);
      if (l <= step || l < 0.6f) g.player.position = to, hook = -1, grapples++, g.happened("grappled", std::to_string(grapples));
      else g.player.position += d / l * step, doing = "pulled up the rope";
      return glm::vec3(0);
    }
    glm::vec3 face = g.fp ? glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) : glm::vec3(sinf(g.body_yaw), 0, cosf(g.body_yaw));
    int pick = -1;
    float best = 0.7f;
    for (int i = 0; i < (int)hooks.size(); i++) {
      float d = glm::distance(hooks[i], me);
      if (d > range || d < 1.5f) continue;
      float a = bot ? (hooked.count(i) ? -1.0f : 2.0f - d / range) : glm::dot(toward(me, hooks[i]), face); // the bot: the nearest it has not used
      if (a > best) best = a, pick = i;
    }
    if (pick >= 0 && !ride_of(g) && (edge(g, "grapple") || bot)) hook = pick, hooked.insert(pick), g.player.velocity = glm::vec3(0);
  }

  if (has("zip_lines")) { // hang under the cable from its high end to the low one
    float speed = num(cfg["zip_lines"], "speed", 12);
    if (zip >= 0) {
      Zip& z = zips[zip];
      float l = glm::distance(z.a, z.b);
      bool done = false;
      zip_s = line_step(zip_s, 0, l, 1, speed, dt, done); // traverse.h: the one ride along a line
      g.player.velocity = glm::vec3(0);
      if (done) g.player.position = z.b - glm::vec3(0, 1.9f, 0) + toward(z.a, z.b) * 1.0f, zip = -1, zipped++, g.happened("zipped", std::to_string(zipped));
      else g.player.position = line_at(z.a, z.b, zip_s, 0, l) - glm::vec3(0, 2.0f, 0), doing = "riding the zip line";
      return glm::vec3(0);
    }
    int best = -1;
    for (int i = 0; i < (int)zips.size(); i++) {
      Zip& z = zips[i];
      glm::vec3 hi = z.a.y >= z.b.y ? z.a : z.b;
      if (flat(hi, me) < 1.5f && me.y < hi.y && me.y > hi.y - 4.5f && !ride_of(g)) {
        if (z.b.y > z.a.y) std::swap(z.a, z.b); // always downhill
        zip = i, zip_s = 0, z.used = true;
        return glm::vec3(0);
      }
      if (!z.used && (best < 0 || flat(hi, me) < flat(zips[best].a.y >= zips[best].b.y ? zips[best].a : zips[best].b, me))) best = i;
    }
    if (bot && best >= 0) {
      glm::vec3 hi = zips[best].a.y >= zips[best].b.y ? zips[best].a : zips[best].b;
      if (flat(hi, me) < 40) go(hi, "walk to the zip line, " + std::to_string((int)flat(hi, me)) + " m");
    }
  }

  if (has("ghost_hunt")) { // the meter rises as a hidden ghost gets nearer; close enough, it can be shown
    auto& c = cfg["ghost_hunt"];
    float range = num(c, "range", 24), reach = num(c, "reach", 4);
    int near_i = -1;
    for (int i = 0; i < (int)ghosts.size(); i++)
      if (!found[i] && (near_i < 0 || glm::distance(ghosts[i], me) < glm::distance(ghosts[near_i], me))) near_i = i;
    float d = near_i >= 0 ? glm::distance(ghosts[near_i], me) : 1e9f;
    emf = d >= range ? 0 : 1 + (int)(4.99f * (1 - d / range));
    Ui::of(g).vars["emf"] = emf;
    if (near_i >= 0 && d < reach && (edge(g, "reveal") || bot)) {
      found[near_i] = true, found_n++, Ui::of(g).vars["ghosts"] = found_n;
      Ui::pop(g, ghosts[near_i] + glm::vec3(0, 2, 0), "GHOST!", glm::vec4(0.7f, 0.9f, 1, 1));
      g.happened("ghost_found", std::to_string(near_i));
      if (found_n == (int)ghosts.size()) g.set_flag("ghosts_found"), g.hud = "ALL GHOSTS FOUND", g.hud_t = 2;
    } else if (bot && near_i >= 0 && d < 80) go(ghosts[near_i], "follow the EMF meter (" + std::to_string(emf) + ") to the ghost");
  }

  if (has("goal_frames")) Ui::of(g).vars["goals"] = g.phys->scored;

  if (has("kart_items") || has("race_track")) lay(g);
  if (has("kart_items")) { // boxes give the next item; boost, or a trap behind for the rivals
    auto& c = cfg["kart_items"];
    Race& R = *g.race;
    Ride* r = ride_of(g);
    auto items = c.value("items", json::array({"boost", "trap"}));
    for (Spot& s : boxes) {
      if (!s.on && (s.back -= dt) <= 0) s.on = true;
      if (s.on && r && flat(s.p, r->pos) < 2.2f && item.empty() && !items.empty()) {
        s.on = false, s.back = num(c, "respawn", 4);
        item = items[item_i++ % items.size()].get<std::string>(), item_t = 0;
        g.hud = "GOT: " + item + " (" + g.key_name("kart_item") + ")", g.hud_t = 1.5f;
      }
    }
    item_t += dt;
    if (r && !item.empty() && (edge(g, "kart_item") || (bot && item_t > 0.5f))) {
      if (item == "boost") r->boost_t = std::max(r->boost_t, num(c, "boost", 1.5f));
      else traps.push_back(r->pos - forward_at(r->yaw) * 3.0f);
      used++, g.happened("kart_item", item), item.clear();
    }
    for (size_t k = 0; k < traps.size(); k++)
      for (Ride& v : R.cars)
        if (flat(v.pos, traps[k]) < 1.8f) {
          v.vel *= num(c, "slow", 0.25f), trapped++, g.happened("trap_hit", "");
          traps.erase(traps.begin() + k--);
          break;
        }
    if (!item.empty()) doing = "use the " + item;
  }

  if (has("light_pickups")) { // batteries lying about go into the bag; the torch swaps them in (extras_f)
    auto& c = cfg["light_pickups"];
    std::string it = c.value("item", "battery");
    float reach = num(c, "reach", 1.3f);
    int best = -1;
    for (int i = 0; i < (int)cells.size(); i++) {
      Spot& s = cells[i];
      if (!s.on) continue;
      if (flat(s.p, me) < reach && fabsf(s.p.y - me.y) < 2.5f) s.on = false, cells_got++, g.pack->add(it, 1), g.hud = "BATTERY", g.hud_t = 1.5f, g.happened("battery_found", it);
      else if (best < 0 || flat(s.p, me) < flat(cells[best].p, me)) best = i;
    }
    double mx = num(g.xf->cfg["torch"], "battery", 60);
    if (bot && best >= 0 && g.xf->battery < 0.6 * mx && g.pack->count(it) == 0 && flat(cells[best].p, me) < 30) go(cells[best].p, "the torch is low: fetch a battery");
  }

  if (has("summons")) { // a cast calls its helpers into the squad; their time up, they go
    Xc::Summons& S = *g.xc->sm;
    for (size_t k = 0; k < called.size(); k++)
      if (S.count(called[k].first) == 0) g.squad->drop(g, called[k].second), g.happened("unsummoned", called[k].second), called.erase(called.begin() + k--);
    std::string ready;
    for (auto& [name, e] : cfg["summons"].items())
      if (e.is_object() && S.cd[name] <= 0) { ready = name; break; }
    bool want_cast = edge(g, "summon") || (bot && foe_near(12));
    if (!ready.empty() && want_cast && Xc::act(g, "cast", ready) == ready) {
      json e = cfg["summons"][ready];
      int n = (int)num(e, "count", 1);
      for (int i = 0; i < n; i++) {
        json a = {{"kind", e.value("kind", "wolf")}, {"name", e.value("name", ready) + " " + std::to_string(casts * n + i + 1)}, {"offset", {1.5 * cos(i * 2.1), 0, 1.5 * sin(i * 2.1)}}};
        for (const char* k : {"health", "damage", "every", "reach"}) if (e.contains(k)) a[k] = e[k];
        if (g.squad->add(g, a)) called.push_back({ready, a["name"].get<std::string>()});
      }
      casts++;
    }
    if (!called.empty()) doing = std::to_string(called.size()) + " summoned helpers fight beside me";
  }
  return want;
}

void StandIn::draw(const Game& g) const {
  for (const Spot& s : potions) if (s.on) show(potion_m, s.p + glm::vec3(0, 0.1f * sinf((float)t * 3), 0), (float)t, glm::vec3(1), "#d03040", glm::vec3(0.25f, 0.35f, 0.25f));
  for (const Animal& a : animals) show(a.m, a.p, a.yaw, glm::vec3(a.scale), "#e8e0d0", glm::vec3(0.8f, 1.0f, 1.6f) * a.scale);
  float ledge = cfg.contains("grapple") ? num(cfg["grapple"], "ledge", 1.6f) : 0;
  for (int i = 0; i < (int)hooks.size(); i++) {
    show(nullptr, hooks[i] - glm::vec3(0, 0.3f, 0), 0, glm::vec3(1), "#7a6a58", glm::vec3(ledge, 0.3f, ledge));
    show(nullptr, hooks[i], 0, glm::vec3(1), hooked.count(i) ? "#808890" : "#f0c040", glm::vec3(0.3f)); // the ring the hook takes
  }
  if (hook >= 0) {
    glm::vec3 hand = g.player.position + glm::vec3(0, 1.3f, 0);
    line_box(hand, hooks[hook], 0.04f, "#6a5a40");
    show(hook_m, hooks[hook], 0, glm::vec3(1), "#9098a0", glm::vec3(0.2f));
  }
  for (const Zip& z : zips) { // the cable and a post at each end
    line_box(z.a, z.b, 0.05f, "#303030");
    for (glm::vec3 p : {z.a, z.b}) {
      float h = g.has_gen ? p.y - (float)const_cast<WorldGen&>(g.gen).surface(p.x, p.z) : p.y;
      box(glm::scale(glm::translate(glm::mat4(1), p - glm::vec3(0, h * 0.5f, 0)), glm::vec3(0.25f, std::max(0.1f, h), 0.25f)), "#7a5a3a");
    }
  }
  for (size_t i = 0; i < ghosts.size(); i++)
    if (found[i]) show(ghost_m, ghosts[i] + glm::vec3(0, 0.2f * sinf((float)t * 2 + i), 0), (float)t * 0.5f, glm::vec3(1), "#d8e8ff", glm::vec3(0.8f, 1.6f, 0.8f));
  if (g.phys)
    for (const PGoal& gl : g.phys->goals) { // a frame the zone's size; no model: two posts and a bar
      glm::vec3 base = gl.at_now - glm::vec3(0, gl.size.y * 0.5f, 0);
      if (!cfg.contains("goal_frames")) break;
      float yaw = glm::radians(num(cfg["goal_frames"], "yaw", 0)); // shortcut: one turn for every frame; a goal's own "yaw" when a pitch needs it
      if (goal_m) model_draw(*goal_m, glm::scale(glm::rotate(glm::translate(glm::mat4(1), base), yaw, glm::vec3(0, 1, 0)), gl.size / goal_size));
      else {
        glm::vec3 side(gl.size.x * 0.5f, 0, 0), top = base + glm::vec3(0, gl.size.y, 0);
        line_box(base - side, top - side, 0.12f, "#f0f0f0"), line_box(base + side, top + side, 0.12f, "#f0f0f0"), line_box(top - side, top + side, 0.12f, "#f0f0f0");
      }
    }
  for (const glm::mat4& m : road_at) box(m, cfg.contains("race_track") ? cfg["race_track"].value("colour", "#38383e").c_str() : "#38383e");
  if (kerb_m) for (const glm::mat4& m : kerb_at) model_draw(*kerb_m, m);
  for (const Spot& s : boxes) if (s.on) show(box_m, s.p, (float)t, glm::vec3(1), "#f0a020", glm::vec3(0.9f));
  for (glm::vec3 p : traps) show(nullptr, p, 0, glm::vec3(1), "#ffe040", glm::vec3(0.6f, 0.15f, 0.6f));
  for (const Spot& s : cells) if (s.on) show(cell_m, s.p, (float)t, glm::vec3(1), "#40a0ff", glm::vec3(0.2f, 0.35f, 0.2f));
}

std::string StandIn::note(const Game& g) const {
  std::string s;
  if (!doing.empty()) s += " Now: " + doing + ".";
  if (has("healing_items")) s += " Potions " + std::to_string((int)Ui::value(g, "potions")) + ".";
  if (has("ghost_hunt")) s += " EMF " + std::to_string(emf) + ", ghosts " + std::to_string(found_n) + "/" + std::to_string(ghosts.size()) + ".";
  if (has("housing")) {
    auto& c = cfg["housing"];
    std::string key = c.value("key", "house_key");
    bool own = g.pack && g.pack->keys.count(key);
    s += own ? " I own the house." : " A house is for sale (" + std::to_string((int)num(c, "price", 50)) + ").";
  }
  return s;
}

json standin_achievements(const json& rec, json list) {
  if (!rec.is_object()) return list;
  auto add = [&](const char* key, const char* id, const char* name, const std::string& at, const char* plan) {
    if (rec.contains(key) && rec[key].is_object()) list.push_back({{"id", id}, {"name", name}, {"text", name}, {"at", at}, {"plan", plan}});
  };
  add("healing_items", "drink_up", "Drink Up", "/ev/healed_item", "drink a healing potion when hurt");
  add("farm", "farm_hand", "Farm Hand", "/ev/gathered", "walk up to a farm animal and gather what it gives");
  add("grapple", "hooked", "Hooked", "/ev/grappled", "grapple up to a hook point");
  add("zip_lines", "zip_down", "Zip Down", "/ev/zipped", "ride a zip line to its end");
  add("ghost_hunt", "ghost_hunter", "Ghost Hunter", "/ev/ghost_found", "follow the EMF meter and reveal a ghost");
  add("goal_frames", "goal", "Goal!", "/ev/scored", "score a goal");
  add("kart_items", "item_box", "Item Box", "/ev/kart_item", "drive through an item box and use the item");
  add("light_pickups", "fresh_batteries", "Fresh Batteries", "/ev/battery_found", "pick up a battery for the torch");
  if (rec.contains("squad")) add("summons", "summoner", "Summoner", "/ev/summoned", "summon helpers when a foe comes");
  if (rec.contains("housing") && rec["housing"].is_object()) {
    add("housing", "home_owner", "Home Owner", "/ev/bought/" + rec["housing"].value("key", std::string("house_key")), "buy the house key");
    add("housing", "home_sweet_home", "Home Sweet Home", "/ev/checkpoint/" + rec["housing"].value("bed", std::string("home")), "sleep in the bed at home");
  }
  for (auto& v : rec.value("vehicles", json::array()))
    for (const char* k : {"motorbike", "mech"})
      if (v.is_object() && v.value("kind", "") == k) {
        bool there = false;
        for (auto& a : list) there |= a.value("at", "") == std::string("/ev/board/") + k;
        if (!there) list.push_back({{"id", std::string("ride_") + k}, {"name", std::string("Get On The ") + k}, {"text", std::string("Get on the ") + k + "."}, {"at", std::string("/ev/board/") + k}, {"plan", std::string("walk to the ") + k + " and get on"}});
      }
  return list;
}
