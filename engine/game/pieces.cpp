// Base placed_levels_keys_switches (pieces.h says what a record turns on). Behaviour here, numbers and names in
// game/level_parts.json and the record.
#include "pieces.h"
#include "run.h"
#include "combat.h"
#include "stealth.h"
#include "ui_kit.h"
#include "game.h"
#include "units/failure_policy.h"
#include "units/climb_parts.h"
#include "progress.h"
#include "pack.h"
#include "log.h"
#include <algorithm>
#include <climits>
#include <cmath>
#include <filesystem>
#include <optional>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;

static constexpr float R = 0.3f; // the player's capsule (game.cpp)
static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 local(const Pieces::Piece& pc, glm::vec3 w) { // w in the piece's own turned frame, about its place now
  glm::vec3 d = w - pc.at;
  float c = cosf(-pc.yaw), s = sinf(-pc.yaw);
  return {d.x * c + d.z * s, d.y, -d.x * s + d.z * c};
}
static bool over(const Pieces::Piece& pc, glm::vec3 w, glm::vec3 size, float pad = 0) { // w above its footprint
  glm::vec3 l = local(pc, w);
  return fabsf(l.x) < size.x * 0.5f + pad && fabsf(l.z) < size.z * 0.5f + pad;
}

json Pieces::kinds() {
  static const json t = read_json(res_path("res://game/level_parts.json")); // thread-safe once
  return t.is_object() ? t : json::object();
}

static json def_of(const json& all, const json& it, std::string& is) { // the kind's fields (and its base's) under the item's
  const json ks = all.value("kinds", json::object());
  std::string k = it.value("kind", "");
  json d = json::object();
  is = k;
  if (ks.contains(k)) {
    const json& kd = ks[k];
    if (kd.contains("base") && ks.contains(kd["base"].get<std::string>())) is = kd["base"], d = ks[is];
    for (auto& [a, b] : kd.items()) d[a] = b;
  }
  for (auto& [a, b] : it.items()) d[a] = b;
  return d;
}

json Pieces::fill(json rec) {
  json all = kinds();
  if (rec.contains("level_kit") && rec["level_kit"].is_string()) { // a whole starter level (the keyword builder's)
    json kit = all.value("kits", json::object()).value(rec["level_kit"].get<std::string>(), json());
    if (kit.is_object()) {
      rec["items"] = kit.value("items", json::array()), rec["start"] = kit.value("start", json{0, 0.1, 0});
      rec.erase("world"), rec.erase("goal");
    }
  }
  const auto doors = rec.find("door_interactions");
  if (doors != rec.end() && doors->is_object()) {
    const auto authored = *doors;
    if (!rec.contains("items") || !rec["items"].is_array()) rec["items"] = json::array();
    for (const auto& [id, settings] : authored.items()) {
      if (!settings.is_object() || !settings.contains("p")) continue;
      if (std::any_of(rec["items"].begin(), rec["items"].end(), [&](const json& it) {
            return it.is_object() && it.value("id", "") == id;
          })) continue;
      auto door = settings;
      door["kind"] = "door";
      door["id"] = id;
      rec["items"].push_back(std::move(door));
    }
  }
  if (!rec.contains("items") || !rec["items"].is_array()) return rec;
  json exit;
  for (size_t i = 0; i < rec["items"].size(); i++) {
    json& it = rec["items"][i];
    if (!it.is_object() || !it.contains("kind")) continue;
    std::string is;
    json d = def_of(all, it, is);
    if (is == "creature" && d.value("model", "") != "") it["glb"] = d["model"]; // a look of its own (Mobs::dress)
    if (is == "creature" && !it.contains("glb")) { // the creature's own model when there is one
      std::string c = d.value("creature", "zombie"), glb = "res://assets/enemies/" + c + "/" + c + ".glb";
      std::error_code ec;
      if (std::filesystem::exists(res_path(glb), ec)) it["glb"] = glb;
    }
    if (!it.contains("glb") && !it.contains("s") && d.contains("glb")) it["glb"] = d["glb"];
    if (!it.contains("glb") && (is != "exit" || it.contains("s")) && d.value("box", true)) {
      if (!it.contains("s")) it["s"] = d.value("size", json{1, 1, 1});
      if (!it.contains("c")) it["c"] = "#888888";
    }
    it["ghost"] = 1; // the base makes its own solids (they move)
    std::string colour = all.value("colours", json::object()).value(d.value("key", ""), "");
    if (it.contains("glb") && d.contains("tint") && d.contains("key") && !colour.empty()) {
      if (!it["c"].is_object()) it["c"] = json::object();
      if (!it["c"].contains(d["tint"].get<std::string>())) it["c"][d["tint"].get<std::string>()] = colour;
    }
    if (is == "exit" && exit.is_null()) exit = it.value("p", json{0, 0, 0});
    if (is == "creature") {
      if (!rec["combat"].is_object()) rec["combat"] = json::object();
      json& place = rec["combat"]["place"];
      if (!place.is_array()) place = json::array();
      if (std::none_of(place.begin(), place.end(), [&](const json& p) { return p.value("piece", -1) == (int)i; }))
      {
        place.push_back({{"kind", d.value("creature", "zombie")}, {"at", it.value("p", json{0, 0, 0})}, {"piece", (int)i}});
        for (const char* k : {"model", "tint", "scale"})
          if (d.contains(k)) place.back()[k] = d[k];
      }
    }
    if (is == "breakable") { // breakable_containers: a physics body (physics.h) that draws the model and breaks from hits
      json& ph = rec["physics"];
      if (!ph.is_object()) ph = json::object();
      json& bodies = ph["bodies"];
      if (!bodies.is_array()) bodies = json::array();
      if (std::none_of(bodies.begin(), bodies.end(), [&](const json& b) { return b.value("piece", -1) == (int)i; })) {
        json side = it.contains("glb") ? sidecar(it["glb"]) : json();
        glm::vec3 size = v3(d.value("size", side.is_object() ? side.value("size", json{0.9, 0.9, 0.9}) : json{0.9, 0.9, 0.9})) * it.value("scale", 1.0f), p = v3(it.value("p", json{0, 0, 0}));
        bodies.push_back({{"id", it.value("id", d.value("name", "crate") + std::to_string(i))}, {"kind", "breakable"}, {"shape", "box"}, {"size", {size.x, size.y, size.z}},
                          {"at", {p.x, p.y + size.y * 0.5f, p.z}}, {"abs", true}, {"hp", d.value("hp", 1.0)}, {"drops", d.value("drops", json::array())},
                          {"effect", d.value("effect", "fx_puff")}, {"model", it.value("glb", "")}, {"tints", it.value("c", json::object())},
                          {"mass", d.value("mass", 200.0)}, {"carry", false}, {"piece", (int)i}});
      }
    }
  }
  if (!rec.contains("goal") && !exit.is_null()) rec["goal"] = exit;
  return rec;
}

// ---------- the flags: the Game's one store (game.h; Progress saves it when the record has "saves") ----------
bool Pieces::flag(const Game& g, const std::string& f) {
  if (f.rfind("key:", 0) == 0 && g.pack && g.pack->keys.count(f.substr(4))) return true; // a key item of that name in the pack base's bag opens it too
  return g.flag(f);
}
void Pieces::set_flag(Game& g, const std::string& f, bool on) { g.set_flag(f, on); }

static void place(Game& g, Pieces::Piece& pc, glm::vec3 at);

void Pieces::setup(Game& g, bool keep) {
  std::shared_ptr<Pieces> old = g.pieces;
  g.pieces = nullptr;
  if (g.box || !g.rec.contains("items") || !g.rec["items"].is_array()) return;
  auto s = std::make_shared<Pieces>();
  json all = kinds();
  size_t from = 0;
  for (size_t i = 0; i < g.rec["items"].size(); i++) {
    const json& it = g.rec["items"][i];
    if (!it.is_object() || !it.contains("kind")) continue;
    Piece pc;
    pc.d = def_of(all, it, pc.is);
    pc.kind = it["kind"], pc.id = it.value("id", pc.kind + std::to_string(i)), pc.name = pc.d.value("name", pc.kind);
    pc.p = pc.at = v3(it.value("p", json{0, 0, 0})), pc.yaw = glm::radians(it.value("yaw", 0.0f)), pc.to = v3(pc.d.value("to", json{0, 0, 0}));
    if (pc.d.contains("path") && pc.d["path"].is_array() && !pc.d["path"].empty()) pc.to = v3(pc.d["path"].back()); // a platform through points
    float scale = it.value("scale", 1.0f);
    for (size_t j = from; j < g.level.items.size(); j++) // its drawn model: world_build keeps the items' order
      if (g.level.items[j].glb == it.value("glb", "") && glm::distance(glm::vec3(g.level.items[j].at[3]), pc.p) < 0.01f) { pc.item = (int)j, from = j + 1; break; }
    if (!g.plat && ClimbParts::needs_plat(pc.kind)) {
      if (pc.item >= 0) g.level.items[pc.item].visible = false;
      continue;
    }
    if (pc.item >= 0 && pc.d.contains("part"))
      for (size_t n = 0; n < g.level.items[pc.item].model->nodes.size(); n++)
        if (g.level.items[pc.item].model->nodes[n].name == pc.d["part"].get<std::string>()) pc.node = (int)n;
    if (pc.d.contains("solid") && pc.is != "key" && pc.is != "exit" && pc.is != "hazard" && pc.is != "plate") {
      pc.solid_size = v3(pc.d["solid"]) * scale;
      pc.solid = (int)g.level.solids.size();
      g.level.solids.push_back({pc.p + glm::vec3(0, pc.solid_size.y * 0.5f, 0), pc.solid_size, pc.is == "pushable" ? 0.0f : pc.yaw});
      if (pc.is == "pushable") pc.yaw = 0; // shortcut: crates push along the world's axes only, turned ones too
      if (pc.is == "one_way") g.level.solids[pc.solid].centre.y = -1000.0f; // open until you are through (the first step decides)
    }
    pc.size = pc.d.contains("size") ? v3(pc.d["size"]) * scale : pc.solid_size;
    if (pc.is == "platform" && pc.d.value("mode", "loop") == "call" && pc.d.value("initial_stop", 0) == 1) {
      pc.s = pc.goal = 1;
      place(g, pc, pc.p + pc.to);
    }
    if (pc.is == "breakable" && pc.item >= 0) g.level.items[pc.item].visible = false; // its physics body draws it
    if (pc.is == "creature" && pc.item >= 0) { // the combat base's live creature stands for it
      g.level.items[pc.item].visible = false;
      std::erase_if(g.creatures, [&](const Creature& k) { return k.chunk.first == INT_MIN && k.item == pc.item; });
    }
    s->list.push_back(pc);
  }
  if (!s->list.empty()) g.pieces = s;
}

// ---------- every play step ----------
static bool standing(const Game& g, const Pieces::Piece& pc) { // the player on top of a platform
  return g.player.on_floor && fabsf(g.player.position.y - (pc.at.y + pc.solid_size.y)) < 0.08f && over(pc, g.player.position, pc.solid_size, -R * 0.3f);
}
// creature_navigation: a door, gate or platform moved, so paths through its box (from p, along to) are made again
static void nav_tell(Game& g, const Pieces::Piece& pc) {
  if (!g.arena || !g.arena->mobs.nav.on || pc.solid < 0) return;
  glm::vec3 h(pc.solid_size.x * 0.5f, 0, pc.solid_size.z * 0.5f), lo = glm::min(pc.p, pc.p + pc.to), hi = glm::max(pc.p, pc.p + pc.to);
  g.arena->mobs.nav.changed(lo - h, hi + h + glm::vec3(0, pc.solid_size.y, 0));
}
static void place(Game& g, Pieces::Piece& pc, glm::vec3 at) { // the model and the solid where the piece is now
  pc.at = at;
  if (pc.solid >= 0) g.level.solids[pc.solid].centre = at + glm::vec3(0, pc.solid_size.y * 0.5f, 0);
  if (pc.item >= 0) {
    Placed& m = g.level.items[pc.item];
    m.at = glm::scale(glm::rotate(glm::translate(glm::mat4(1), at), pc.yaw, {0, 1, 0}), glm::vec3(m.scale));
  }
}
static void pose(Game& g, Pieces::Piece& pc, float t) { // a door, lever or plate part moved t of its way (0..1)
  if (pc.item < 0) return;
  Placed& m = g.level.items[pc.item];
  glm::vec3 off = v3(pc.d.value("open", json{0, 0, 0})) * t, turn = v3(pc.d.value("turn", json{0, 0, 0})) * t;
  glm::mat4 r = glm::rotate(glm::rotate(glm::rotate(glm::mat4(1), glm::radians(turn.y), {0, 1, 0}), glm::radians(turn.x), {1, 0, 0}), glm::radians(turn.z), {0, 0, 1});
  if (pc.node >= 0) m.local[pc.node] = glm::translate(glm::mat4(1), off) * node_local(m.model->nodes[pc.node]) * r;
  else m.at = glm::scale(glm::rotate(glm::translate(glm::mat4(1), pc.p + off), pc.yaw, {0, 1, 0}), glm::vec3(m.scale)) * r;
}
static bool blocked(const Game& g, const Pieces::Piece& pc, glm::vec3 at) { // a crate at `at` would meet another solid
  glm::vec3 h = pc.solid_size * 0.5f, c = at + glm::vec3(0, h.y, 0);
  for (size_t j = 0; j < g.level.solids.size(); j++) {
    const Solid& o = g.level.solids[j];
    if ((int)j == pc.solid) continue;
    float cs = fabsf(cosf(o.yaw)), sn = fabsf(sinf(o.yaw));
    glm::vec3 e(cs * o.size.x * 0.5f + sn * o.size.z * 0.5f, o.size.y * 0.5f, sn * o.size.x * 0.5f + cs * o.size.z * 0.5f);
    if (fabsf(c.x - o.centre.x) < h.x + e.x - 0.01f && fabsf(c.z - o.centre.z) < h.z + e.z - 0.01f && fabsf(c.y - o.centre.y) < h.y + e.y - 0.02f) return true;
  }
  return false;
}

static void say(Game& g, const std::string& t) { g.hud = t, g.hud_t = 1.5f; }

static float path_len(const Pieces::Piece& pc) { // a platform's way: p, its "path" points (offsets) in turn, else p + to
  if (!pc.d.contains("path") || !pc.d["path"].is_array()) return glm::length(pc.to);
  float n = 0;
  glm::vec3 last(0);
  for (auto& q : pc.d["path"]) n += glm::distance(last, v3(q)), last = v3(q);
  return n;
}
static glm::vec3 along(const Pieces::Piece& pc, float s) { // the offset s (0..1) of the way along it
  if (!pc.d.contains("path") || !pc.d["path"].is_array()) return pc.to * s;
  float left = s * path_len(pc);
  glm::vec3 last(0);
  for (auto& q : pc.d["path"]) {
    float d = glm::distance(last, v3(q));
    if (left <= d) return last + (v3(q) - last) * (d > 0 ? left / d : 0.0f);
    left -= d, last = v3(q);
  }
  return last;
}

static void knocked(Game& g, Pieces::Piece& pc, int damage) { // a hazard: a hit, else what a death is in this game
  if (g.plat && g.plat->on("room_respawn")) return ClimbParts::die(g, *g.plat, pc.name);
  if (!Failure::damage(g.rec)) {
    if (Failure::checkpoint(g.rec)) {
      g.happened("hazard", pc.name);
      if (g.prog) Progress::died(g, "the " + pc.name);
      else {
        g.player.position = v3(g.rec.value("start", json{0, 0, 0}));
        g.player.velocity = glm::vec3(0);
        Progress::bot_again(g);
        g.happened("respawn", pc.name);
      }
    }
    return;
  }
  g.happened("hazard", pc.name);
  if (g.arena) return g.arena->life.hurt(damage > 0 ? damage : 9999);
  if (Run::died(g)) return void(g.happened("died", pc.name)); // roguelike_run: any death ends the run
  if (g.prog) return Progress::died(g, "the " + pc.name);
  g.player.position = v3(g.rec.value("start", json{0, 0, 0})), g.player.velocity = glm::vec3(0); // no health: back to the start
  g.sfx("hurt"), g.happened("died", pc.name);
  Progress::bot_again(g);
}

static bool manual_door(const Pieces::Piece& pc) {
  if (pc.is != "door") return false;
  const auto activation = pc.d.value("activation", "");
  return activation == "use" || activation == "drag";
}

static bool call_lift(const Pieces::Piece& pc) {
  return pc.is == "platform" && pc.d.value("mode", "loop") == "call" && !pc.d.contains("flag");
}

bool Pieces::manual_controls(const Game& g) {
  return g.pieces && std::any_of(g.pieces->list.begin(), g.pieces->list.end(),
                                [](const Piece& pc) { return manual_door(pc) || call_lift(pc); });
}

struct LiftCommand {
  float stop, distance;
};

static std::optional<LiftCommand> lift_command(const Game& g, const Pieces::Piece& pc) {
  if (pc.s != pc.goal) return std::nullopt;
  if (standing(g, pc)) return LiftCommand{1 - pc.goal, 0};
  const auto panels = pc.d.find("panel_offsets");
  if (panels == pc.d.end() || !panels->is_array()) return std::nullopt;
  std::optional<LiftCommand> command;
  const auto me = g.player.position;
  for (int stop = 0; stop < 2 && stop < static_cast<int>(panels->size()); ++stop) {
    const auto& offset = (*panels)[stop];
    if (!offset.is_array() || offset.size() != 3 ||
        !std::all_of(offset.begin(), offset.end(), [](const json& component) { return component.is_number(); })) continue;
    const auto at = pc.p + pc.to * float(stop) + glm::vec3(0, pc.solid_size.y, 0) + v3(offset);
    const float distance = flat(at, me);
    if (fabsf(at.y - me.y) < 0.8f && distance < pc.d.value("panel_reach", 1.25f) && (!command || distance < command->distance))
      command = LiftCommand{float(stop), distance};
  }
  return command;
}

bool Pieces::drag_door(Game& g, float movement) {
  if (!g.pieces || g.pieces->dragging < 0 || !g.held("door_use") || g.pause_on || g.state != "play") return false;
  auto& pc = g.pieces->list[g.pieces->dragging];
  const float sensitivity = pc.d.value("drag_rate", 0.012f);
  pc.goal = std::clamp(pc.goal + movement * sensitivity, 0.0f, 1.0f);
  return true;
}

static bool door_unlocked(const Game& g, const Pieces::Piece& door) {
  const auto key = door.d.value("key", "");
  if (!key.empty() && !Pieces::flag(g, "key:" + key)) return false;
  if (door.d.contains("flag") && !Pieces::flag(g, door.d["flag"].get<std::string>())) return false;
  const auto required = door.d.find("requires");
  return required == door.d.end() || (required->is_array() &&
         std::all_of(required->begin(), required->end(), [&](const json& name) {
           return name.is_string() && Pieces::flag(g, name.get<std::string>());
         }));
}

void Pieces::tick(Game& g, float dt) {
  if (!g.pieces || g.state != "play") return;
  Pieces& s = *g.pieces;
  glm::vec3 me = g.player.position;
  bool changed = false;
  s.hurt_t -= dt;
  auto near = [&](const Piece& pc, float r) { return flat(pc.at, me) < r && fabsf(pc.at.y - me.y) < 2.0f; };
  const bool use = !g.ai && !g.pause_on && !(g.ui && !g.ui->panels.empty()) && g.held("door_use");
  const bool pressed = use && !s.door_use_was;
  s.door_use_was = use;
  int picked_control = -1;
  std::optional<LiftCommand> lift_request;
  if (pressed) {
    float best = 1e9f;
    for (int i = 0; i < (int)s.list.size(); ++i) {
      const Piece& pc = s.list[i];
      const auto command = call_lift(pc) ? lift_command(g, pc) : std::nullopt;
      if (!command && (!manual_door(pc) || !near(pc, pc.d.value("reach", 1.5f)))) continue;
      const float distance = command ? command->distance : flat(pc.at, me);
      if (distance < best) best = distance, picked_control = i, lift_request = command;
    }
  }
  if (!use || (s.dragging >= 0 && !near(s.list[s.dragging], s.list[s.dragging].d.value("reach", 1.5f) + 0.4f)))
    s.dragging = -1;
  auto ease = [&](Piece& pc, bool open) { pc.s = std::clamp(pc.s + (open ? dt : -dt) / std::max(0.05f, pc.d.value("time", 0.5f)), 0.0f, 1.0f), pose(g, pc, pc.s); };
  for (Piece& pc : s.list) {
    const json& d = pc.d;
    float reach = d.value("reach", 1.5f);
    if (pc.is == "key") {
      std::string colour = d.value("key", "red"), took = "took:" + pc.id;
      if (!flag(g, took) && near(pc, reach)) {
        set_flag(g, took), set_flag(g, "key:" + colour);
        g.sfx("pickup_key"), g.happened("key", colour), say(g, "THE " + to_upper(colour) + " KEY");
      }
      if (pc.item >= 0) g.level.items[pc.item].visible = !flag(g, took);
    } else if (pc.is == "switch") {
      std::string f = d.value("sets", pc.id);
      if (switch_edge(near(pc, reach), pc.was, d.value("toggle", false), flag(g, f))) { // pieces.h: the one switch press
        set_flag(g, f, !flag(g, f));
        g.sfx("lever"), g.happened("switch", f);
      }
      ease(pc, flag(g, f));
    } else if (pc.is == "plate") {
      std::string f = d.value("sets", pc.id);
      bool down = g.player.on_floor && over(pc, me, pc.size) && fabsf(me.y - pc.at.y) < pc.size.y;
      for (const Piece& c : s.list) down |= c.is == "pushable" && over(pc, c.at, pc.size) && fabsf(c.at.y - pc.at.y) < pc.size.y;
      if (down != pc.was && (down || d.value("hold", true))) {
        if (down && !flag(g, f)) g.happened("switch", f);
        set_flag(g, f, down || !d.value("hold", true));
        g.sfx("lever");
      }
      pc.was = down;
      ease(pc, down);
    } else if (pc.is == "door" && d.contains("activation")) {
      const std::string mode = d.value("activation", "proximity");
      const bool unlocked = door_unlocked(g, pc);
      const int index = (int)(&pc - s.list.data());
      const bool approached = near(pc, reach);
      const bool assigned = g.ai && approached && glm::dot(g.want, pc.at - me) > 0.02f;
      const float speed = dt / std::max(0.05f, d.value("time", 0.5f));
      if (picked_control == index) {
        if (!unlocked) g.sfx("door_locked"), say(g, "LOCKED");
        else if (mode == "drag") s.dragging = index;
        else pc.goal = pc.goal > 0.5f ? 0.0f : 1.0f;
      }
      if (!unlocked) pc.goal = 0;
      else if (mode == "flags") pc.goal = 1;
      else if (mode == "proximity") {
        if (approached) pc.goal = 1, pc.t = std::max(0.0f, d.value("close_delay", 0.75f));
        else if ((pc.t -= dt) <= 0) pc.goal = 0;
      } else if (assigned) {
        pc.goal = 1;
      }
      const float passable = std::clamp(d.value("passable", 0.7f), 0.1f, 1.0f);
      float desired = pc.goal;
      if (pc.on && desired < passable) {
        auto in_opening = [&](glm::vec3 p) {
          return fabsf(p.y - pc.p.y) < pc.solid_size.y && over(pc, p, pc.solid_size, R);
        };
        const bool occupied = in_opening(me) || (g.arena &&
            std::any_of(g.arena->mobs.live.begin(), g.arena->mobs.live.end(), [&](const MobP& mob) {
              return mob->hp > 0 && in_opening(mob->p);
            }));
        if (occupied) desired = 1;
      }
      pc.s += std::clamp(desired - pc.s, -speed, speed);
      pose(g, pc, pc.s);
      const bool open = pc.s >= passable;
      if (open != pc.on) {
        pc.on = open, changed = true;
        const std::string event = open ? "door_open" : "door_close";
        g.sfx(d.value(open ? "open_sound" : "close_sound", "door_open"));
        g.happened(event, pc.id);
        if (g.stealth && d.value("noise", 0.0f) > 0) g.stealth->make_noise(pc.at, d.value("noise", 0.0f));
        if (pc.solid >= 0) g.level.solids[pc.solid].centre.y = open ? -1000.0f : pc.p.y + pc.solid_size.y * 0.5f;
        nav_tell(g, pc);
      }
    } else if (pc.is == "door") {
      std::string mine = "open:" + pc.id, key = d.value("key", "");
      bool by_flag = d.contains("flag") && key.empty();
      if (!by_flag && !flag(g, mine) && near(pc, reach)) {
        if (key.empty() || flag(g, "key:" + key)) {
          set_flag(g, mine);
          if (!key.empty()) g.happened("unlock", pc.id), say(g, "UNLOCKED");
        } else if (!pc.told) g.sfx("door_locked"), say(g, "LOCKED\nTHE " + to_upper(key) + " KEY OPENS IT"), pc.told = true;
      }
      if (!near(pc, reach + 1)) pc.told = false;
      bool open = by_flag ? flag(g, d["flag"].get<std::string>()) : flag(g, mine);
      if (open != pc.on) {
        pc.on = open, changed = true;
        g.sfx(open ? "door_open" : "door_locked");
        if (pc.solid >= 0) g.level.solids[pc.solid].centre.y = open ? -1000.0f : pc.p.y + pc.solid_size.y * 0.5f; // open: no wall
        nav_tell(g, pc);
      }
      ease(pc, open);
    } else if (pc.is == "platform") {
      float len = path_len(pc), rate = d.value("speed", 1.5f) / std::max(len, 0.01f), wait = d.value("wait", 1.0f);
      bool on_it = standing(g, pc);
      if (d.contains("flag")) pc.goal = flag(g, d["flag"].get<std::string>()) ? 1.0f : 0.0f;
      else if (call_lift(pc)) {
        if (lift_request && picked_control == &pc - s.list.data() && lift_request->stop != pc.goal) {
          pc.goal = lift_request->stop;
          g.sfx("lever");
          g.happened("lift_use", pc.id);
          say(g, on_it ? "LIFT MOVING" : "LIFT CALLED");
        }
      } else if (d.value("mode", "loop") == "shuttle") {
        if (pc.s == pc.goal) {
          if (on_it && !pc.was) {
            pc.goal = 1 - pc.goal;
            pc.was = true;
          } else if (!over(pc, me, pc.solid_size) || fabsf(me.y - (pc.at.y + pc.solid_size.y)) > 0.2f) {
            pc.was = false;
          }
        }
      } else if (d.value("mode", "loop") == "crush") {
        if (ClimbParts::crush_lined(g, pc)) pc.goal = 1, pc.t = 0, g.sfx("hit_heavy"), g.happened("crush", pc.id);
        else if (pc.s >= 1 && (pc.t += dt) > wait) pc.goal = 0;
        if (pc.goal == 1) rate = d.value("slam", 14.0f) / std::max(len, 0.01f);
      } else if (d.value("mode", "loop") == "ride") {
        if (on_it) pc.goal = 1, pc.t = 0;
        else if (pc.s >= 1 && (pc.t += dt) > wait) pc.goal = 0;
      } else if (pc.s == pc.goal && (pc.t += dt) > wait) pc.goal = 1 - pc.goal, pc.t = 0;
      float was_s = pc.s;
      pc.s = pc.s < pc.goal ? std::min(pc.goal, pc.s + rate * dt) : std::max(pc.goal, pc.s - rate * dt);
      if (pc.s != was_s && (pc.s == pc.goal || was_s == 0 || was_s == 1)) nav_tell(g, pc); // set off or arrived: the way over it changed
      glm::vec3 now = pc.p + along(pc, pc.s), moved = now - pc.at;
      if (on_it) g.player.position += moved, me = g.player.position; // it carries you
      place(g, pc, now);
      if (on_it && pc.s >= 1 && !pc.ridden) pc.ridden = true, changed = true, g.happened("ride", pc.id); // the map again, at this height
    } else if (pc.is == "one_way") {
      float along = glm::dot(me - pc.p, glm::vec3(-sinf(pc.yaw), 0, -cosf(pc.yaw))), half = pc.solid_size.z * 0.5f;
      bool shut = pc.on ? along > -half : along > half + R + 0.05f; // through it: shut behind you
      if (shut != pc.on && pc.solid >= 0) pc.on = shut, changed = true, g.level.solids[pc.solid].centre.y = shut ? pc.p.y + pc.solid_size.y * 0.5f : -1000.0f, nav_tell(g, pc);
    } else if (pc.is == "hazard") {
      const auto affected = d.find("affects_enemies");
      if (g.arena && affected != d.end() && affected->is_array()) {
        const std::string cooldown = "#hazard:" + pc.id;
        for (auto& enemy : g.arena->mobs.live) {
          if (enemy->hp <= 0 || enemy->mode == "dead" || std::find(affected->begin(), affected->end(), enemy->name) == affected->end())
            continue;
          if (over(pc, enemy->p, pc.size, enemy->k().value("r", 0.3f) * 0.5f) &&
              enemy->p.y > pc.at.y - 0.2f && enemy->p.y < pc.at.y + pc.size.y) {
            double& next = enemy->cd[cooldown];
            if (g.arena->clock < next) continue;
            next = g.arena->clock + std::max(0.02, d.value("every", 0.6));
            const double hp = enemy->hp;
            g.arena->mobs.hurt(enemy, std::max(0.0f, d.value("enemy_damage", 1000.0f)), pc.at, false);
            if (enemy->hp < hp) g.happened("hazard_enemy", enemy->name);
          }
        }
      }
      if (s.hurt_t <= 0 && over(pc, me, pc.size, R * 0.5f) && me.y > pc.at.y - 0.2f && me.y < pc.at.y + pc.size.y) {
        s.hurt_t = d.value("every", 0.6f);
        knocked(g, pc, d.value("damage", 0));
        me = g.player.position;
      }
    } else if (pc.is == "exit") {
      if (near(pc, reach)) { // this exit is the goal now (the game's own goal check wins the level), with its own next level
        g.rec["goal"] = jv(pc.p);
        if (d.contains("next")) g.rec["next"] = d["next"];
      }
    } else if (pc.is == "pushable") {
      glm::vec3 rel = pc.at - me;
      glm::vec3 h = pc.solid_size * 0.5f;
      bool x = fabsf(rel.x) - h.x > fabsf(rel.z) - h.z;
      glm::vec3 ax = x ? glm::vec3(rel.x > 0 ? 1.0f : -1.0f, 0, 0) : glm::vec3(0, 0, rel.z > 0 ? 1.0f : -1.0f);
      float gap = (x ? fabsf(rel.x) - h.x : fabsf(rel.z) - h.z) - R, side = x ? fabsf(rel.z) - h.z : fabsf(rel.x) - h.x;
      glm::vec3 next = pc.at + ax * d.value("push", 1.6f) * dt;
      if (gap < 0.08f && side < R * 0.5f && glm::dot(glm::vec3(g.want.x, 0, g.want.z), ax) > 0.5f && fabsf(me.y - pc.at.y) < 1.0f && !blocked(g, pc, next)) place(g, pc, next);
    }
  }
  if (changed) Progress::bot_again(g); // the auto-player's map is made again (a door opened or shut)
  // the auto-player's errand: a key for a locked door, a switch or plate for a flag door, a lift towards the goal; nearest first
  glm::vec3 goal = v3(g.rec.value("goal", json{0, 0, 0}));
  s.target = "", s.mode = "", s.which = -1;
  float best = 1e9f;
  auto consider = [&](const std::string& what, const std::string& mode, glm::vec3 at, int which, glm::vec3 push = glm::vec3(0)) {
    if (flat(at, me) < best) best = flat(at, me), s.target = what, s.mode = mode, s.target_at = at, s.which = which, s.push = push;
  };
  for (const Piece& door : s.list) {
    if (door.is != "door" || door.on) continue;
    std::string key = door.d.value("key", ""), f = door.d.value("flag", "");
    if (!key.empty()) {
      if (flag(g, "key:" + key)) consider("open the " + door.name + " with the " + key + " key", "walk", door.p, -1);
      else
        for (int k = 0; k < (int)s.list.size(); k++)
          if (s.list[k].is == "key" && s.list[k].d.value("key", "") == key && !flag(g, "took:" + s.list[k].id))
            consider("fetch the " + key + " key for the " + door.name, "walk", s.list[k].at, k);
    } else if (!f.empty())
      for (int k = 0; k < (int)s.list.size(); k++) {
        const Piece& w = s.list[k];
        if (w.d.value("sets", w.id) != f || flag(g, f)) continue;
        if (w.is == "switch") consider("pull the lever '" + f + "' to open the " + door.name, "walk", w.at, k);
        else if (w.is == "plate") // the nearest crate pushed onto it, one axis at a time, from the far side
          for (const Piece& c : s.list) {
            if (c.is != "pushable") continue;
            glm::vec3 dd = w.at - c.at;
            bool x = fabsf(dd.x) > 0.15f;
            glm::vec3 ax = x ? glm::vec3(dd.x > 0 ? 1.0f : -1.0f, 0, 0) : glm::vec3(0, 0, dd.z > 0 ? 1.0f : -1.0f);
            consider("push the " + c.name + " onto the plate '" + f + "'", "push", c.at - ax * ((x ? c.solid_size.x : c.solid_size.z) * 0.5f + R + 0.3f), k, ax);
          }
      }
  }
  for (int k = 0; k < (int)s.list.size(); k++) {
    const Piece& pl = s.list[k];
    if (pl.is == "platform" && !pl.ridden && !pl.d.contains("flag") && !call_lift(pl) &&
        glm::distance(pl.p + pl.to, goal) < glm::distance(pl.p, goal) - 0.5f)
      consider("ride the " + pl.name + " towards the goal", "ride", pl.p + glm::vec3(0, pl.solid_size.y, 0), k);
  }
}

glm::vec3 Pieces::aim(Game& g, glm::vec3 goal) { return g.pieces && !g.pieces->target.empty() ? g.pieces->target_at : goal; }

glm::vec3 Pieces::bot(Game& g, glm::vec3 go) {
  if (!g.pieces || g.pieces->which < 0) return go;
  Pieces& s = *g.pieces;
  const Piece& pc = s.list[s.which];
  glm::vec3 me = g.player.position;
  if (s.mode == "push" && flat(me, s.target_at) < 0.45f) return s.push; // behind the crate: walk on into it
  if (s.mode == "ride" && (standing(g, pc) || (pc.s > 0.05f && flat(me, s.target_at) < 3.0f))) { // on it, or it is away: stand and wait
    g._stuck_t = 0, g._last_pos = me; // waiting is not being stuck
    return glm::vec3(0);
  }
  return go;
}

void Pieces::mark(Game& g) {
  if (!g.pieces) return;
  for (const Piece& pc : g.pieces->list) {
    const bool can_plan = pc.d.contains("activation") ? door_unlocked(g, pc) :
        !pc.d.contains("flag") && (pc.d.value("key", "").empty() || flag(g, "key:" + pc.d.value("key", "")));
    bool wall = pc.is == "hazard", open = pc.is == "door" && (pc.on || can_plan); // open, or opens when it walks up
    if (!wall && !open) continue;
    glm::vec3 sz = wall ? pc.size * 0.5f + glm::vec3(0.4f) : pc.solid_size * 0.5f + glm::vec3(0, 0, 0.4f); // a door: its width, the body's room in front and behind
    float c = fabsf(cosf(pc.yaw)), sn = fabsf(sinf(pc.yaw));
    glm::vec2 e(c * sz.x + sn * sz.z, sn * sz.x + c * sz.z);
    for (int z = (int)floorf(pc.at.z - e.y); z <= (int)floorf(pc.at.z + e.y); z++)
      for (int x = (int)floorf(pc.at.x - e.x); x <= (int)floorf(pc.at.x + e.x); x++) {
        int gx = x - g._region.x, gz = z - g._region.y;
        if (gx >= 0 && gz >= 0 && gx < Game::MAP && gz < Game::MAP) g._solid[gz * Game::MAP + gx] = wall ? 1 : 0;
      }
  }
}

std::string Pieces::plan(const Game& g) {
  if (!g.pieces || g.pieces->target.empty()) return "";
  const Pieces& s = *g.pieces;
  const Piece& pc = s.list[s.which < 0 ? 0 : s.which];
  if (s.mode == "ride" && s.which >= 0 && standing(g, pc)) return "ride the " + pc.name + " to its end, then on to the goal";
  if (s.mode == "ride" && s.which >= 0 && pc.s > 0.05f && flat(g.player.position, s.target_at) < 3.0f) return "wait for the " + pc.name + " to come back, then ride it";
  return s.target + ", " + std::to_string((int)flat(s.target_at, g.player.position)) + " m away, then on to the goal";
}

json Pieces::dump(const Game& g) {
  json list = json::array();
  for (const Piece& pc : g.pieces->list) {
    list.push_back({pc.s, pc.goal, pc.t, pc.on, pc.ridden, jv(pc.at)});
    if (pc.is == "platform" && pc.d.value("mode", "loop") == "shuttle") list.back().push_back(pc.was);
  }
  return {{"list", list}}; // the flags: Game::save
}

void Pieces::undump(Game& g, const json& j) {
  if (!g.pieces || !j.is_object() || j["list"].size() != g.pieces->list.size()) return;
  for (size_t i = 0; i < j["list"].size(); i++) {
    Piece& pc = g.pieces->list[i];
    const json& e = j["list"][i];
    pc.s = e[0], pc.goal = e[1], pc.t = e[2], pc.on = e[3], pc.ridden = e[4];
    if (pc.is == "platform" && pc.d.value("mode", "loop") == "shuttle") pc.was = e.size() > 6 && e[6].get<bool>();
    if (pc.is == "platform" || pc.is == "pushable") place(g, pc, v3(e[5]));
    if (pc.is == "door") pose(g, pc, pc.s);
    bool wall = pc.is == "door" ? !pc.on : pc.on; // a shut door, a one-way gate you are through
    if ((pc.is == "door" || pc.is == "one_way") && pc.solid >= 0) g.level.solids[pc.solid].centre.y = wall ? pc.p.y + pc.solid_size.y * 0.5f : -1000.0f;
  }
}
