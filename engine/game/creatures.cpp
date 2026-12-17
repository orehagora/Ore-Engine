// game/creature_ai.gd (box.mobs): the block sandbox's creatures, ONE shared AI whose behaviour is chosen by data
// (game/sandbox/creatures.json, keyed by the model's name in assets/index.json, then the record's override), never by
// name. Function names and the order of every random draw are creature_ai.gd's; timers are doubles as GDScript's
// floats, positions floats as Godot's Vector3. Motion is game/motion.cpp (ps1_creature.gd); light_level is in hand.cpp.
#include "game.h"
#include "extras_a.h"
#include "extras_g.h"
#include "extras_b.h"
#include "gdmath.h"
#include "library.h"
#include "log.h"
#include "sandbox.h"
#include "combat.h"
#include "boss.h"
#include "loot.h"
#include "guns.h"
#include "match.h"
#include "bots.h"
#include "cover.h"
#include "towers.h"
#include "rts.h"
#include "ui_kit.h"
#include "swim.h"
#include "melee.h"
#include "map.h"
#include "squad.h"
#include "stealth.h"
#include "stalker.h"
#include "platformer.h"
#include "waves.h"
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP3{0, 1, 0};
static const glm::ivec3 UPI{0, 1, 0}, DOWNI{0, -1, 0};
static const char* FLAGS[] = {"tameable", "burns_in_daylight", "leaves_at_dawn", "follows_owner", "rideable"};

static double jf(const Json& j, const char* k, double fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<double>() : fb; }
static bool jb(const Json& j, const char* k) { return j.is_object() && j.contains(k) && (j[k].is_boolean() ? j[k].get<bool>() : j[k].is_number() && j[k].get<double>() != 0); }
static std::string js(const Json& j, const char* k, const std::string& fb = "") { return j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : fb; }
static bool has(const Json& j, const char* k) { return j.is_object() && j.contains(k); }
static bool in(const std::string& s, std::initializer_list<const char*> list) {
  for (auto* x : list) if (s == x) return true;
  return false;
}
static bool in_list(const Json& arr, const std::string& s) {
  if (!arr.is_array()) return false;
  for (auto& v : arr) if (v.is_string() && v.get<std::string>() == s) return true;
  return false;
}
static std::string beh(const Mob& c) { return js(c.k(), "behaviour"); }
static std::string called(const Mob& c) { return js(c.k(), "called", c.name); }
static float kh(const Mob& c) { return (float)jf(c.k(), "h", 1); }
static float kr(const Mob& c) { return (float)jf(c.k(), "r", 0.3); }

static const json* contact_rule(const Game& g) {
  const auto rule = g.rec.find("contact_damage");
  return rule != g.rec.end() && rule->is_object() ? &*rule : nullptr;
}

static const json& contact_kind(const json& rule, const Mob& c) {
  static const json empty = json::object();
  const auto kinds = rule.find("kinds");
  if (kinds == rule.end() || !kinds->is_object()) return empty;
  const auto kind = kinds->find(c.name);
  return kind != kinds->end() && kind->is_object() ? *kind : empty;
}

static float contact_radius(const json& rule, const Mob& c) {
  return kr(c) + std::clamp(rule.value("player_radius", Sandbox::R), 0.0f, 10.0f);
}

void Mobs::contact_player() {
  Game& g = _g();
  const auto rule = contact_rule(g);
  const bool dashing = g.plat && g.plat->move == "dash";
  if ((!rule && !dashing) || g.state != "play" || g.pause_on) return;
  Survival& life = _life();
  static const std::string cooldown_key = "@contact_damage";
  if (life.dead || life.sleep_t > 0) return;
  const bool takes_contact_damage = rule && !life.fx.guard.count(cooldown_key);
  if (!takes_contact_damage && !dashing) return;

  const glm::vec3 me = g.player.position;
  const float body_height = g.plat ? g.plat->height : Sandbox::TALL;
  const float height = rule ? std::clamp(rule->value("player_height", body_height), 0.1f, 10.0f) : body_height;
  const int wave = g.waves ? std::max(0, g.waves->wave - 1) : 0;
  MobP source;
  int damage = 0;
  for (const auto& c : live) {
    if (c->hp <= 0 || c->mode == "dead" || !hostile(*c)) continue;
    if (me.y + 0.02f >= c->p.y + kh(*c) || me.y + height <= c->p.y + 0.02f) continue;
    const float radius = rule ? contact_radius(*rule, *c) : kr(*c) + Sandbox::R;
    const glm::vec2 offset(me.x - c->p.x, me.z - c->p.z);
    if (glm::dot(offset, offset) > radius * radius) continue;
    if (dashing && jb(c->k(), "dash_vulnerable") && _reach(*c)) {
      hurt(c, std::max(1.0f, (float)jf(c->k(), "dash_damage", 1)), me, false);
      if (c->hp <= 0 || c->mode == "dead") continue;
    }
    if (!takes_contact_damage) continue;
    const auto& kind = contact_kind(*rule, *c);
    const bool boss = in(beh(*c), {"boss", "dragon"});
    const int base = boss ? rule->value("boss_amount", rule->value("amount", 1)) : rule->value("amount", 1);
    const int growth = kind.value("per_wave", boss ? 0 : rule->value("per_wave", 0));
    const double amount = kind.value("amount", base) + (double)wave * growth;
    if (amount <= damage || !_reach(*c)) continue;
    damage = (int)std::min(1000000.0, amount);
    source = c;
  }
  if (!source) return;
  const int hp = life.hp;
  const auto& kind = contact_kind(*rule, *source);
  const double cooldown = std::clamp(kind.value("cooldown", rule->value("cooldown", 0.7)), 0.01, 60.0);
  life.fx.guard[cooldown_key] = cooldown;
  life.hurt(damage, source->p, Fx::type_of(*this, *source, nullptr));
  if (life.hp < hp) g.happened("contact_damage", called(*source));
}
static glm::vec3 scale3(const Json& k) { return {k["scale3"][0].get<float>(), k["scale3"][1].get<float>(), k["scale3"][2].get<float>()}; }
static float flat_len(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }

// ---------- the world they live in: the block sandbox's, or the walking sim's arena (combat.cpp) ----------
Game& Mobs::_g() const { return arena ? *arena->game : *box->game; }
Survival& Mobs::_life() const { return arena ? arena->life : box->life; }
glm::vec3& Mobs::_vel() const { return arena ? arena->game->player.velocity : box->vel; }
bool Mobs::_blocked(glm::vec3 p) const { return arena ? arena->hits(p, 0, 0) : box->vox.solid(floor3(p)); }
glm::vec3 Mobs::_eye() const { return arena ? arena->game->player.position + UP3 * (Game::EYE * arena->game->stand) : box->eye(); }
void Mobs::_drop(const std::string& item, int n, glm::vec3 at) { arena ? (void)arena->drops.push_back({item, n, at}) : box->drop(item, n, at); }
Json& Mobs::_stats() const { return arena ? arena->stats : box->stats; }
float Mobs::_sunlight() const { return arena ? arena->daylight : box->daylight(); }
MobP Mobs::_looked_at() const { return arena ? nullptr : box->looked_at(); } // shortcut: nothing is "looked at" in the arena; add a camera pick when a walking-sim game needs it

// ---------- setup ----------
void Mobs::setup(Sandbox* b, const json& rec, Arena* a) {
  box = b, arena = a;
  const json& spec = b ? rec["sandbox"] : rec["combat"];
  rng = GodotRng((uint64_t)((int64_t)(spec.contains("seed") ? spec["seed"].get<double>() : 1) + 17));
  _leaves = b && b->vox.ids.count("leaves") ? b->vox.ids.at("leaves") : -9;
  Json data = json_get(Lib::read("res://game/sandbox/creatures.json", Json::object()), "creatures", Json::object());
  Swim::kinds(rec, data); // a record with "swim": its water creatures (game/swim.json) too
  if (!b && spec.contains("kinds") && spec["kinds"].is_object()) { // a walking sim record's own kinds ("combat" "kinds": tactical.h's agents)
    Json own = Json::parse(spec["kinds"].dump());
    for (auto& [n, v] : own.items()) data[n] = v;
  }
  for (const auto& [key, behavior] : {std::pair{"ranged_enemies", "ranged"}, std::pair{"enemy_turrets", "turret"},
                                      std::pair{"enemy_patrols", "walker"}, std::pair{"enemy_fliers", "flier"}}) {
    const auto actors = rec.find(key);
    if (actors == rec.end() || !actors->is_object()) continue;
    for (const auto& [name, settings] : actors->items()) {
      if (!settings.is_object()) continue;
      auto kind = Json::parse(settings.dump());
      kind["behaviour"] = behavior;
      if (kind["behaviour"] == "flier") {
        kind["moves"] = "fly";
        kind["speed"] = std::max(0.1, jf(kind, "speed", 3));
      }
      if (b && !kind.contains("spawn")) kind["spawn"] = "night";
      if (behavior != std::string_view("ranged") && kind.contains("at")) kind["off"] = true;
      data[name] = std::move(kind);
    }
  }
  const auto split = rec.find("enemy_splits");
  if (split != rec.end() && split->is_object() && split->contains("kinds") && (*split)["kinds"].is_object()) {
    for (const auto& [name, settings] : (*split)["kinds"].items()) {
      if (!settings.is_object()) continue;
      const Json traits = Json::parse(settings.dump());
      if (!data.contains(name)) data[name] = Json::object();
      data[name].update(traits);
      if (traits.contains("at") || jb(traits, "split_child")) data[name]["off"] = true;
    }
  }
  struct M { std::string name, path; Json size; };
  std::vector<M> models; // [model name, path, size] in index order, then the built-in ones
  for (auto& e : Lib::read(Lib::INDEX, Json::array()))
    if (e.contains("path")) models.push_back({e["name"], e["path"], json_get(e, "size", Json{0.6, 1.0, 1.0})});
  const M placeholder{"blocky_human", "builtin:blocky_human", Json{BLOCKY_SIZE[0], BLOCKY_SIZE[1], BLOCKY_SIZE[2]}};
  models.push_back(placeholder);
  const auto register_kind = [&](const std::string& name, const Json& d, const M& model) {
    Json k = d;
    k["path"] = model.path;
    k["tints"] = _tints(k, model.path);
    Json drops = Json::array();
    for (auto& x : _drops(name, json_get(k, "drops", Json::array())))
      if (!b || b->items.count(x[0].get<std::string>())) drops.push_back(x);
    k["drops"] = drops;
    _size(k, model.size);
    if (!kinds.count(name)) order.push_back(name);
    kinds[name] = std::make_unique<Kind>(Kind{name, k});
  };
  for (const auto& model : models)
    for (const auto& [name, d] : data.items())
      if (!name.empty() && name[0] != '_' && d.is_object() && js(d, "model", name) == model.name)
        register_kind(name, d, model);
  for (auto& [name, d] : data.items()) {
    if (name.empty() || name[0] == '_' || !d.is_object()) continue;
    if (!kinds.count(name)) {
      log_line("creature %s: using a placeholder for missing model %s", name.c_str(), js(d, "model", name).c_str());
      register_kind(name, d, placeholder);
    }
    std::vector<std::string> used{js(d, "tame_food")};
    for (auto& x : _drops(name, json_get(d, "drops", Json::array()))) used.push_back(x[0]);
    for (auto& it : used)
      if (!it.empty() && b && !b->items.count(it)) log_line("creatures.json \"%s\": \"%s\" is not an item (it is never held or dropped)", name.c_str(), it.c_str());
  }
  apply_override(Json::parse(json_get(Json::parse(spec.dump()), "creatures", Json::object()).dump()));
  Boss::kinds(*this, rec); // boss_phases: the record's "bosses" as kinds of their own (boss.h)
  nav.setup(rec, b ? &b->vox : nullptr, a), nav.apply(rec, *this); // creature_navigation (paths.h): the record's "nav"
  cover = Cover::make(rec); // cover_shooting (cover.h)
  bots = Bots::make(rec), my_team = -1; // shooter_bot_brain (bots.h): the record's "bots" (null without)
  if (b) b->vox.edited = [this](glm::ivec3 c) { nav.changed(glm::vec3(c), glm::vec3(c) + 1.0f); };
  for (auto& name : order) { // every model read now, off the render thread: a first spawn never stalls a frame
    Json& spec = kinds[name]->k;
    const std::string path = spec["path"];
    if (begins_with(path, "builtin:")) continue;
    const Model* model = load_glb(path, json::parse(spec["tints"].dump()));
    if (model && !model->nodes.empty()) model_cached(res_path(path));
    else {
      log_line("creature %s: using a placeholder for unavailable model %s", name.c_str(), path.c_str());
      spec["path"] = placeholder.path;
      spec["tints"] = _tints(spec, placeholder.path);
    }
  }
}

// A record's one-setting changes to every creature's traits (sandbox spec "creatures").
void Mobs::apply_override(const Json& o) {
  if (!o.is_object()) return;
  std::string tame = js(o, "tameable", "default");
  bool peace = js(o, "hostile", "default") == "none", no_boss = js(o, "boss", "default") == "none";
  for (auto& name : order) {
    Json& k = kinds[name]->k;
    if (tame == "all") k["tameable"] = true;
    else if (tame == "none") k["tameable"] = false;
    std::string b = js(k, "behaviour");
    if ((peace && in(b, {"hostile", "ranged"})) || (no_boss && in(b, {"boss", "dragon"}))) k["off"] = true;
    else if (peace && b == "neutral") k["behaviour"] = "passive";
    if (has(o, name.c_str()) && o[name].is_object())
      for (auto& [t, val] : o[name].items()) {
        bool flag = std::any_of(std::begin(FLAGS), std::end(FLAGS), [&](const char* f) { return t == f; }) && val.is_boolean();
        if (t == "behaviour" && !(val.is_string() && in(val.get<std::string>(), {"passive", "hostile", "neutral", "ranged"}))) continue;
        bool same = k.contains(t) && (k[t].is_number() ? val.is_number() : k[t].type() == val.type());
        if (flag || (same && t != "path" && t != "h" && t != "r")) k[t] = val;
      }
  }
  _names.clear();
  for (auto& n : order) {
    const Json& k = kinds[n]->k;
    if (!jb(k, "off") && !in(js(k, "behaviour"), {"villager", "dragon"})) _names.push_back(n);
  }
}

// A drops list read leniently, as [item, fewest, most, chance].
Json Mobs::_drops(const std::string& name, const Json& list) const {
  Json out = Json::array();
  for (auto& d : list) {
    std::vector<std::string> names;
    std::vector<double> nums;
    if (d.is_array())
      for (auto& v : d) {
        if (v.is_string()) names.push_back(v);
        else if (v.is_number()) nums.push_back(v.get<double>());
      }
    if (names.empty() || nums.size() < 2 || nums.size() > 3) {
      log_line("creatures.json \"%s\": drop %s is not [item, fewest, most]: skipped", name.c_str(), d.dump().c_str());
      continue;
    }
    if (names.size() > 1) log_line("creatures.json \"%s\": drop %s names %zu items: each gives %g-%g", name.c_str(), d.dump().c_str(), names.size(), nums[0], nums[1]);
    for (auto& it : names) out.push_back({it, nums[0], nums[1], nums.size() == 3 ? std::clamp(nums[2], 0.0, 1.0) : 1.0});
  }
  return out;
}

// Scale, height and half width from the model's size.
void Mobs::_size(Json& k, const Json& size) const {
  Json sc = json_get(k, "scale", 1.0);
  glm::vec3 s3 = sc.is_array() && sc.size() == 3 ? glm::vec3(sc[0].get<float>(), sc[1].get<float>(), sc[2].get<float>()) : glm::vec3(sc.is_number() ? sc.get<float>() : 1.0f);
  k["scale3"] = {s3.x, s3.y, s3.z};
  k["h"] = jf(k, "h", std::clamp(size[1].get<double>(), 0.4, 1.9)) * s3.y;
  k["r"] = jf(k, "r", std::clamp(std::min(size[0].get<double>(), size[2].get<double>()) * 0.5, 0.2, 0.45)) * std::min(std::max(s3.x, s3.z), 2.0f);
}

// An entry's colours as part -> "#rrggbb": "tint" for every part and / or "c" ({part: colour}, wins).
Json Mobs::_tints(const Json& k, const std::string& path) const {
  std::vector<std::string> parts;
  if (begins_with(path, "builtin:")) parts.assign(std::begin(BLOCKY_PARTS), std::end(BLOCKY_PARTS));
  else {
    std::string base = path.substr(0, path.rfind('.'));
    for (auto& [p, v] : json_get(Lib::read(base + ".json", Json::object()), "parts", Json::object()).items()) parts.push_back(p);
  }
  Json out = Json::object();
  if (has(k, "tint"))
    for (auto& p : parts) out[p] = k["tint"];
  for (auto& [p, v] : json_get(k, "c", Json::object()).items()) out[p] = v;
  return out;
}

MobP Mobs::spawn(const std::string& name, glm::vec3 at) {
  auto ki = kinds.find(name);
  if (ki == kinds.end()) return nullptr;
  Kind* kind = ki->second.get();
  const Json& k = kind->k;
  std::string path = k["path"];
  json tints = json::parse(k["tints"].dump());
  auto c = std::make_shared<Mob>();
  if (begins_with(path, "builtin:")) {
    c->moves = c->anim.setup(blocky_model(tints), "quadruped", false); // already has its motion node
  } else {
    const Model* m = load_glb(path, tints);
    if (!m || m->nodes.empty()) return nullptr;
    json side = sidecar(path);
    std::string anim = js(k, "behaviour") == "villager" || k.contains("swap") ? "humanoid" : side.is_object() ? side.value("anim", "static") : "static";
    c->moves = c->anim.setup(m, anim, false, path, tints, json::parse(json_get(k, "swap", Json::object()).dump())); // this AI moves it, not the critter's own stroll
  }
  c->name = name, c->kind = kind;
  c->scale = scale3(k);
  c->hp = jf(k, "health", 6);
  c->p = c->at = at;
  if (js(k, "behaviour") == "flier") {
    c->land_at = at;
    c->ang = jf(k, "orbit_phase", 0);
    c->cool = std::max(0.0, jf(k, "delay", 0.4));
    c->mode = "air_cruise";
  }
  if (js(k, "behaviour") == "turret") {
    c->ang = glm::radians(jf(k, "yaw", 0));
    c->face = forward_at(c->ang);
    c->land_at = c->p;
    c->q = glm::angleAxis((float)c->ang, UP3) *
           glm::angleAxis((float)glm::radians(jf(k, "mount_roll", 0)), glm::vec3(0, 0, 1));
    c->cool = std::max(0.0, jf(k, "delay", 0.3));
  }
  if (js(k, "behaviour") != "turret") c->t = rng.range(0.5f, 3.0f);
  live.push_back(c);
  return c;
}

void Mobs::place_configured(const json& rec) {
  for (const char* key : {"ranged_enemies", "enemy_turrets", "enemy_patrols", "enemy_fliers", "enemy_splits"}) {
    auto actors = rec.find(key);
    if (actors == rec.end() || !actors->is_object()) continue;
    if (std::string_view(key) == "enemy_splits") {
      const auto kinds = actors->find("kinds");
      if (kinds == actors->end() || !kinds->is_object()) continue;
      actors = kinds;
    }
    for (const auto& [name, settings] : actors->items()) {
      if (!settings.is_object()) continue;
      const auto at = settings.find("at");
      if (at == settings.end() || !at->is_array() || at->size() != 3 ||
          !std::all_of(at->begin(), at->end(), [](const json& value) { return value.is_number(); })) continue;
      glm::vec3 position = v3(*at);
      if (settings.value("terrain_relative", false) && _g().has_gen)
        position.y += (float)_g().gen.height(position.x, position.z);
      spawn(name, position);
    }
  }
}

// A level's creature in a look of its own ({"model": glb, "tint": "#rrggbb" | {part: colour}, "scale": n}): the same
// kind (AI, health, attacks, drops), drawn with that model, scaled to the kind's height unless "scale" is given.
// A kind wearing a composed look (Lib::compose's {"actor", "tints", "swap"}: a preset plus its words) over another
// kind's behaviour, sized to that kind's height; built once and its model read now, so no spawn stalls a frame.
bool Mobs::body_kind(const std::string& name, const std::string& like, const Json& body) {
  if (kinds.count(name)) return true;
  auto ki = kinds.find(like);
  const std::string path = js(body, "actor");
  if (ki == kinds.end() || path.empty()) return false;
  Json k = ki->second->k;
  k["path"] = path, k["tints"] = json_get(body, "tints", Json::object()), k["swap"] = json_get(body, "swap", Json::object());
  json side = sidecar(path);
  float tall = side.is_object() && side.contains("size") ? side["size"][1].get<float>() : 0;
  if (tall > 0.01f) {
    float s = (float)jf(k, "h", 1.8) / tall;
    k["scale3"] = {s, s, s};
  }
  const Model* m = load_glb(path, json::parse(k["tints"].dump()));
  if (!m || m->nodes.empty()) return false;
  kinds[name] = std::make_unique<Kind>(Kind{name, k}); // not in order: never a random spawn
  return true;
}

void Mobs::dress(Mob& c, const Json& look) {
  std::string path = js(look, "model");
  if (path.empty()) return;
  Json t = look.contains("tint") && look["tint"].is_object() ? Json{{"c", look["tint"]}} : look;
  json tints = json::parse(_tints(t, path).dump());
  const Model* m = load_glb(path, tints);
  if (!m || m->nodes.empty()) { log_line("creature look %s: no such model", path.c_str()); return; }
  json side = sidecar(path);
  c.moves = c.anim.setup(m, side.is_object() ? side.value("anim", "static") : "static", false, path, tints);
  float tall = side.is_object() && side.contains("size") ? side["size"][1].get<float>() : 0;
  c.scale = c.base_scale = glm::vec3(has(look, "scale") ? (float)jf(look, "scale", 1) : tall > 0.01f ? kh(c) / tall : 1.0f);
  c.look = look;
}

// Spawn at a tick boundary, outside damage loops that may be iterating over live.
static void spawn_split(Mobs& mobs, const MobP& parent) {
  if (!jb(parent->pending, "split_due")) return;
  parent->pending.erase("split_due");
  Game& g = mobs._g();
  const auto split = g.rec.find("enemy_splits");
  if (split == g.rec.end() || !split->is_object() || !split->contains("on_death")) return;
  const auto& rules = (*split)["on_death"];
  if (!rules.is_object() || !rules.contains(parent->name)) return;
  const auto rule = Json::parse(rules[parent->name].dump());
  const std::string kind = js(rule, "kind");
  const auto found = mobs.kinds.find(kind);
  if (found == mobs.kinds.end()) return;
  const int minimum = (int)std::clamp(jf(rule, "count", 2), 0.0, 12.0);
  const int maximum = (int)std::clamp(jf(rule, "max_count", minimum), (double)minimum, 12.0);
  const int count = minimum == maximum ? minimum : mobs.rng.range(minimum, maximum);
  const double limit = std::clamp(jf(rule, "cap", 40), 1.0, 128.0);
  int active = 0;
  for (const auto& mob : mobs.live) active += mob->mode != "dead";
  if (count == 0 || active >= limit) return;
  const bool in_wave = g.waves && std::any_of(g.waves->live.begin(), g.waves->live.end(),
      [&](const auto& tracked) { return tracked.c.lock() == parent; });
  float spread = (float)std::clamp(jf(rule, "spread", 0.65), 0.0, 4.0);
  const float push = (float)std::clamp(jf(rule, "push", 2.0), 0.0, 20.0);
  const float lift = (float)std::clamp(jf(rule, "lift", 3.0), 0.0, 20.0);
  const float radius = (float)jf(found->second->k, "r", 0.3);
  const float height = (float)jf(found->second->k, "h", 1);
  const std::string lock = g.rec.value("mover", json::object()).value("lock", "");
  const auto blocked = [&](glm::vec3 p) {
    return mobs.arena ? mobs.arena->hits(p, radius, height) : mobs.box->hits_box(p, radius, height);
  };
  const float angle = (float)parent->ang;
  int spawned = 0;
  for (int i = 0; i < count && active < limit; ++i) {
    glm::vec3 away = forward_at(angle + TAU * i / count);
    if (lock == "x") away = glm::vec3(0, 0, i % 2 ? -1 : 1);
    if (lock == "z") away = glm::vec3(i % 2 ? -1 : 1, 0, 0);
    glm::vec3 at = parent->p + UP3 * 0.03f + away * spread;
    if (blocked(at)) at -= away * spread;
    if (blocked(at)) continue;
    const MobP child = mobs.spawn(kind, at);
    if (!child) continue;
    child->v = away * push + UP3 * lift;
    child->team = parent->team;
    if (in_wave) {
      child->hp *= g.waves->hp_mult;
      g.waves->live.push_back({child, kind});
    }
    if (g.towers) {
      const auto lane = g.towers->walkers.find(parent.get());
      if (lane != g.towers->walkers.end()) g.towers->walkers.emplace(child.get(), lane->second);
    }
    ++active;
    ++spawned;
  }
  if (spawned) g.happened("enemy_split", parent->name);
}

// ---------- every play tick ----------
void Mobs::update(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f; // Godot's physics step is the double 1/60
  _spawn_t -= delta;
  if (_spawn_t <= 0 && !arena) { // the arena puts its own (combat.cpp)
    _spawn_t = 2.0;
    _try_spawn();
    _villagers();
  }
  Boss::tick(*this, delta); // boss_phases: waiting bosses appear, arenas shut (nothing without a boss)
  Game& g = _g();
  glm::vec3 me = g.player.position;
  bool day = _sunlight() > 0.5f;
  nav.step(); // path requests answered on a budget (paths.h)
  if (bots) bots->tick(*this, delta); // shooter_bot_brain: the teams put out, pickups, the winner (bots.h)
  for (int i = (int)live.size() - 1; i >= 0; i--) {
    MobP c = live[i];
    if (c->mode == "dead") {
      spawn_split(*this, c);
      c->t -= delta;
      if (c->t <= 0) _remove(i);
      continue;
    }
    float far_ = glm::length(glm::vec2(c->p.x - me.x, c->p.z - me.z));
    if (c->tame && far_ > 30.0f) c->p = me + glm::vec3(1, 0, 1); // a pet left behind catches up
    else if (c->studio_ai.is_null() && c->seat < 0 && !c->brain && !(has(c->k(), "at") && in(beh(*c), {"walker", "turret", "flier"})) &&
             (far_ > FAR_ || (day && jb(c->k(), "leaves_at_dawn") && far_ > 20.0f))) { // a match seat or a bot stays however far
      _remove(i);
      continue;
    }
    if (box && box->vox.get_block(floor3(c->p)) < 0) continue; // its chunk is not made (yet): it waits
    if (day && _cleared(*c, delta)) {
      _puff(c->p + UP3 * kh(*c) * 0.5f);
      _remove(i);
      continue;
    }
    int fx = Fx::mob_tick(*this, *c, delta); // status effects (effects.h): 1 stunned, 2 it fell
    if (fx == 2) continue;
    if (fx != 1 && !Match::think(*this, c, delta) && !Bots::think(*this, c, delta) && !Towers::think(*this, c, delta) && !Rts::think(*this, c, delta) && !Xb::think(*this, c, delta)) _think(c, delta, me, day); // a match seat thinks through its brain (match.h), a bot through bots.h
    if (c->mode == "dead") continue;
    if (!Boss::part(*c) && beh(*c) != "turret") {
      if (fx != 1) nav.steer(*this, *c, delta); // its want through a path, spread from the others (kinds with "paths")
      if (beh(*c) != "dragon") {
        const glm::vec3 before = c->p;
        _move(*c, delta); // a dragon flies; boss parts and fixed weapons have their own placement
        if (jb(c->k(), "roll_on_route")) {
          const glm::vec3 travel(c->p.x - before.x, 0, c->p.z - before.z);
          const float distance = glm::length(travel);
          if (distance > 1e-5f) {
            const glm::vec3 axis = glm::cross(UP3, travel / distance);
            c->q = glm::normalize(glm::angleAxis(distance / std::max(0.1f, kr(*c)), axis) * c->q);
          }
        }
      }
    }
    c->at = c->p;
    if (jb(c->k(), "climb")) { // feet to the face it climbs, eased; the box stays upright, so the model sits against the face
      glm::vec3 b = glm::normalize(c->up); // Quaternion(UP, up): the shortest arc
      glm::vec3 axis = glm::cross(UP3, b);
      float d = glm::dot(UP3, b), s = sqrtf((1 + d) * 2);
      glm::quat to = d > 0.99999f ? glm::quat(1, 0, 0, 0) : glm::quat(s * 0.5f, axis.x / s, axis.y / s, axis.z / s);
      c->q = glm::slerp(c->q, to, std::min(1.0f, (float)(8.0 * delta)));
      glm::vec3 u = c->q * UP3;
      c->at += UP3 * (kh(*c) * 0.5f * (1.0f - u.y)) - glm::vec3(u.x, 0, u.z) * kr(*c);
    }
    if (c->moves) {
      float flat = flat_len(c->v);
      c->anim.velocity = flat > 0.15f ? c->v : c->face * 0.2f;
      if (c->anim.state != "hit") c->anim.set_state(c->brain && c->brain->crouch ? "crouch" : in(c->mode, {"strike", "air_windup", "air_dive"}) ? "alert" : flat > 0.25f ? "move" : "idle");
    }
  }
  _fly(delta);
  if (box) contact_player();
  for (int i = (int)_puffs.size() - 1; i >= 0; i--) { // teleport puffs grow and fade
    _puffs[i].t += delta;
    if (_puffs[i].t > 0.35) _puffs.erase(_puffs.begin() + i);
  }
}

// By day a night creature (not tamed, outside a realm) counts the seconds it spends in any light, once a second.
bool Mobs::_cleared(Mob& c, double delta) {
  if (c.tame || js(c.k(), "spawn", "day") != "night" || arena || box->realm.here != "") return false;
  c.sun_t -= delta;
  if (c.sun_t > 0) return false;
  c.sun_t = 1.0;
  c.day_t = light_level(floor3(c.p)) > 0 ? c.day_t + 1.0 : 0.0;
  return c.day_t >= DAWN_CLEAR;
}

void Mobs::_remove(size_t i) { live.erase(live.begin() + i); }

bool Mobs::hostile(const Mob& c) const {
  if(c.studio_ai.is_object()) return jb(c.studio_ai,"enemy");
  if (c.team >= 0) return c.team != my_team;
  const std::string behavior = beh(c);
  if (behavior == "turret") {
    const std::string off = js(c.k(), "off_flag");
    return !c.tame && (off.empty() || !_g().flags.count(off));
  }
  if (behavior == "flier") return !c.tame && js(c.k(), "pattern", "dive") != "follow";
  return !c.tame && (in(behavior, {"hostile", "ranged", "boss", "dragon", "walker"}) || c.angry > 0);
}

// A neutral creature's "angered_by": looked_at (the crosshair on it within look_range m with nothing solid between,
// for look_time s), near (within near_range m); "calms_after": seconds unseen before it is neutral again.
void Mobs::_provoked(Mob& c, double delta, float dist) {
  const Json& k = c.k();
  Json by = json_get(k, "angered_by", Json::array({"hit"}));
  if (c.angry <= 0) {
    bool seen = in_list(by, "looked_at") && dist < jf(k, "look_range", 24.0) && _looked_at().get() == &c && _reach(c);
    c.look_t = seen ? c.look_t + delta : 0.0;
    if (c.look_t >= jf(k, "look_time", 0.3) || (in_list(by, "near") && dist < jf(k, "near_range", 3.0))) c.angry = ANGRY, c.look_t = 0;
  } else if (has(k, "calms_after")) {
    bool sees = dist < SENSE && _reach(c);
    c.unseen = sees ? 0.0 : c.unseen + delta;
    c.angry = c.unseen >= jf(k, "calms_after", 0) ? 0.0 : std::max(c.angry, 1.0);
  }
}

// What it wants to do: sets c.dir, c.face, and acts (hits, shoots).
void Mobs::_think(MobP& cp, double delta, glm::vec3 me, bool day) {
  if(cp->studio_ai.is_object()) {
    auto& actor=*cp;
    const auto& ai=actor.studio_ai;
    auto enabled=[&](const std::string& key) {
      return jb(ai,key.c_str()) || _g().flag(js(ai,"id")+"/"+key);
    };
    auto offset=me-actor.p;
    offset.y=0;
    const float distance=glm::length(offset);
    const bool enemy=hostile(actor);
    const bool nearPlayer=distance<16 && fabsf(me.y-actor.p.y)<3;
    actor.cool-=delta;
    actor.mode="wander";
    actor.dir=glm::vec3(0);
    actor.goal=glm::vec3(1e30f);
    if(nearPlayer && ((enemy && enabled("chase")) || (!enemy && enabled("follow")))) {
      if(distance>(enemy?1.25f:2.5f)) {
        actor.goal=me;
        actor.dir=normalized(offset);
      }
    } else if(enabled("roam")) {
      actor.t-=delta;
      if(actor.t<=0) {actor.t=2.5;actor.ang+=2.4;}
      auto wander=glm::vec3(ai["home"][0].get<float>(),ai["home"][1].get<float>(),ai["home"][2].get<float>())-actor.p;
      wander.y=0;
      actor.dir=glm::length(wander)>jf(ai,"radius",4)?normalized(wander):forward_at((float)actor.ang);
    }
    if(actor.dir!=glm::vec3(0)) actor.face=actor.dir;
    if(enemy && nearPlayer && !_life().dead && actor.cool<=0 && _reach(actor)) {
      if(enabled("melee") && distance<1.7f && fabsf(me.y-actor.p.y)<1.6f) {
        actor.cool=1;actor.mode="strike";
        _life().hurt((int)jf(actor.k(),"damage",2),actor.p,Fx::type_of(*this,actor,nullptr));
      } else if(enabled("spells") && distance<12) {
        actor.cool=2.4;actor.mode="strike";_shoot(actor,_eye());
      }
    }
    return;
  }
  Mob& c = *cp;
  const Json& k = c.k();
  c.t -= delta, c.cool -= delta, c.angry -= delta;
  c.face = glm::vec3(0);
  c.goal = glm::vec3(INF);
  if (jb(k, "burns_in_daylight")) {
    _sun(cp, delta, day);
    if (c.mode == "dead") return;
  }
  glm::vec3 to(me.x - c.p.x, 0, me.z - c.p.z);
  float dist = glm::length(to);
  std::string b = beh(c);
  const json* contact = contact_rule(_g());
  const bool contact_only = contact && contact->value("contact_only", false);
  if (b == "turret") return _turret(c, delta);
  if (b == "flier") return _flier(c, delta, me);
  if (Squad* s = _g().squad.get(); s && s->think(*this, cp, delta)) return; // squad.h: an ally, or a hostile going for one
  if (c.tame) return _pet(cp, me, dist, to);
  if (b == "villager") return _villager(c, day);
  if (b == "boss" && !contact_only) return _boss(cp, delta, me, dist, to);
  if (b == "dragon") return _dragon(cp, delta, me);
  if (day && jb(k, "leaves_at_dawn")) { // walks off into the day
    c.mode = "wander";
    c.dir = -normalized(to) * 1.2f;
    return;
  }
  if (Stalker* k = _g().stalker.get(); k && k->is(c) && k->think(*this, cp, delta, me)) return; // stalker_threat_ai: the one hunter (stalker.h)
  if (Stealth* s = _g().stealth.get(); s && s->is_guard(*this, c) && s->think(*this, cp, delta, me)) return; // stealth_detection: a guard that is not alert (stealth.h)
  if (b == "walker" && _patrol(cp, delta, me, dist)) return;
  if (b == "neutral") _provoked(c, delta, dist);
  const float notice = in(b, {"ranged", "walker"}) ? (float)jf(k, "notice_range", SENSE) : SENSE;
  if (hostile(c) && dist < notice) {
    c.face = normalized(to);
    c.goal = me;
    if (!c.seen) { // the stream hears about it once
      c.seen = true;
      _g().happened("see", called(c));
    }
    if (b == "ranged" && !contact_only) {
      static const Json default_band = Json::array({6, 11});
      const auto& r = k.contains("range") ? k["range"] : default_band;
      const bool band = r.is_array() && r.size() == 2 && r[0].is_number() && r[1].is_number();
      const float min_distance = band ? std::max(0.0f, r[0].get<float>()) : 6.0f;
      const float max_distance = band ? std::max(min_distance, r[1].get<float>()) : 11.0f;
      const float fire_range = (float)jf(k, "fire_range", notice);
      c.dir = dist > max_distance ? normalized(to) : dist < min_distance ? -normalized(to) : glm::vec3(0);
      if (dist >= min_distance && dist <= max_distance && c.cool > 0.4 && jb(k, "strafe"))
        c.dir = normalized(glm::vec3(-to.z, 0, to.x));
      c.mode = c.cool < 0.4 && dist <= fire_range ? "strike" : "wander";
      if (c.cool <= 0 && dist <= fire_range && (!jb(k, "ranged_los") || _reach(c))) {
        c.cool = std::max(0.05, jf(k, "reload", 2.4));
        if (!c.k().contains("gun") || !gun_creature_fire(*this, c, c.k()["gun"])) _shoot(c, _eye()); // armed by the record's "guns" (guns.h)
      }
    } else {
      const bool replace = contact && contact->value("replaces_melee", false) && !has(k, "attacks");
      const bool body_attacker = contact_only || replace;
      const float stop = body_attacker ? contact_radius(*contact, c) * 0.65f : 1.1f;
      c.dir = dist > stop ? normalized(to) : glm::vec3(0);
      c.mode = !body_attacker && dist < 2.0f ? "strike" : "wander";
      if (body_attacker) {} // damage is resolved against the actual body overlap after movement
      else if (arena && arena->melee && !has(k, "attacks") && arena->melee->foe(*arena, cp, delta, me, dist)) {} // third_person_melee_combat (melee.h)
      else if (has(k, "attacks")) _attacks(cp, delta, me, dist);
      else if (dist < 1.7f && fabsf(me.y - c.p.y) < 1.6f && c.cool <= 0 && !_life().dead && _reach(c)) {
        c.cool = 1.0;
        _life().hurt((int)(jf(k, "damage", 1) * c.fx.mul("damage")), c.p, Fx::type_of(*this, c, nullptr));
        Fx::hit_player(*this, c, nullptr); // a bite that poisons (effects.h)
      }
    }
    if (has(k, "teleport")) _teleport_when(cp, delta, me, dist);
    return;
  }
  if (has(k, "teleport")) _teleport_when(cp, delta, me, dist);
  if (jb(k, "carry") && jb(k, "takes_blocks") && c.held.empty() && c.mode == "wander") _take_block(c, delta);
  if (c.mode == "strike") c.mode = "wander";
  if (c.mode == "flee") {
    c.dir = dist > 0.01f ? -normalized(to) * 2.2f : c.dir;
    if (c.t <= 0) c.mode = "wander";
  } else if (c.t <= 0) { // wander: stand a while, then walk a while somewhere
    c.t = rng.range(2.0f, 6.0f);
    c.dir = rng.randf() < 0.45f ? glm::vec3(0) : forward_at(rng.randf() * TAU);
  }
}

bool Mobs::_patrol(MobP& cp, double dt, glm::vec3 me, float distance) {
  Mob& c = *cp;
  const Json& k = c.k();
  const bool sees = distance < jf(k, "notice_range", SENSE) && (!jb(k, "patrol_sight") || _reach(c));
  if (jb(k, "patrol_chase") && sees) return false; // use the ordinary hostile decision and attack path
  c.mode = "wander";
  c.dir = glm::vec3(0);
  const auto points = k.find("route");
  if (points != k.end() && points->is_array() && !points->empty()) {
    const int total = (int)points->size();
    double& leg = c.cd["#patrol_leg"];
    double& wait = c.cd["#patrol_wait"];
    double& direction = c.cd["#patrol_direction"];
    const int target = std::clamp((int)leg, 0, total - 1);
    auto advance = [&] {
      if (jb(k, "ping_pong") && total > 1) {
        if (target == 0) direction = 1;
        else if (target == total - 1) direction = -1;
        leg = target + (direction < 0 ? -1 : 1);
      } else leg = (target + 1) % total;
      wait = std::max(0.0, jf(k, "patrol_wait", 0));
    };
    if (wait > 0) {
      wait -= dt;
    } else {
      const auto& point = (*points)[target];
      if (!point.is_array() || point.size() < 2 || !point[0].is_number() || !point.back().is_number()) {
        advance();
      } else {
        const glm::vec3 offset(point[0].get<float>() - c.p.x, 0, point.back().get<float>() - c.p.z);
        const float remaining = glm::length(offset);
        if (remaining < 0.2f) {
          advance();
        } else {
          const glm::vec3 dir = offset / remaining;
          const glm::vec3 ahead = c.p + dir * (kr(c) + 0.2f);
          const bool wall = _blocked(ahead + UP3 * 0.22f);
          const bool hop = wall && jb(k, "hop_obstacles") && !_blocked(ahead + UP3 * 0.95f);
          if ((wall && !hop) || (!jb(k, "walk_off_ledge") && _cliff(ahead))) advance();
          else c.dir = dir, c.face = dir;
        }
      }
    }
  }
  if (sees && jb(k, "fire_on_route") && has(k, "attacks")) _attacks(cp, dt, me, distance);
  return true;
}

// Nothing solid between its chest and the player's eyes (no hitting through a wall).
bool Mobs::_reach(const Mob& c) const {
  glm::vec3 from = c.p + UP3 * std::min(kh(c) * 0.8f, 1.5f);
  glm::vec3 to = _eye() - from;
  return arena ? arena->clear(from, _eye()) : box->vox.ray(from, normalized(to), glm::length(to)).id < 0;
}

// Burning by day under open sky: 2 health a second and an orange glow; shade or night puts it out.
void Mobs::_sun(MobP& c, double delta, bool day) {
  bool lit = day && _open_sky(c->p + UP3 * kh(*c));
  if (c->glow_made) c->glow = lit;
  if (!lit) {
    c->burn = 0;
    return;
  }
  if (!c->glow_made) c->glow_made = c->glow = true; // an orange light and a few flickering flame boxes (render)
  c->burn += delta;
  if (c->burn >= 1.0) {
    c->burn = 0;
    hurt(c, 2.0f, c->p, false);
  }
}

bool Mobs::_open_sky(glm::vec3 p) const {
  if (arena) return true; // shortcut: no roofs on smooth ground; a fixed level's roofs do not shade
  const Voxel& vox = box->vox;
  for (int y = (int)floorf(p.y); y < Voxel::H; y++)
    if (vox._opaque[std::max(0, vox.get_block({(int)floorf(p.x), y, (int)floorf(p.z)}))] == 1) return false;
  return true;
}

// A tamed creature: fights what threatens the player (within 10 m of them), else follows (owner trait) or stays.
void Mobs::_pet(MobP& cp, glm::vec3 me, float dist, glm::vec3 to) {
  Mob& c = *cp;
  MobP foe = c.target;
  c.goal = me;
  if (!foe || foe->mode == "dead" || !hostile(*foe) || glm::distance(foe->p, me) > 12.0f) {
    foe = nullptr;
    float best = 10.0f;
    for (auto& o : live)
      if (o.get() != &c && o->mode != "dead" && hostile(*o) && glm::distance(o->p, me) < best) best = glm::distance(o->p, me), foe = o;
    c.target = foe;
  }
  if (foe && jf(c.k(), "damage", 0) > 0) {
    glm::vec3 at(foe->p.x - c.p.x, 0, foe->p.z - c.p.z);
    c.goal = foe->p;
    c.face = normalized(at);
    c.dir = glm::length(at) > 1.2f ? normalized(at) * 1.3f : glm::vec3(0);
    c.mode = glm::length(at) < 2.0f ? "strike" : "wander";
    if (glm::length(at) < 1.8f && c.cool <= 0) {
      c.cool = 1.0;
      hurt(foe, (float)jf(c.k(), "damage", 0), c.p);
    }
    return;
  }
  c.mode = "wander";
  c.dir = jb(c.k(), "follows_owner") && dist > 3.5f ? normalized(to) * 1.3f : glm::vec3(0);
}

// Steering on the blocks: never towards a deep drop, hops a one-block step, gravity, axis-by-axis collision.
void Mobs::_move(Mob& c, double delta) {
  const Json& k = c.k();
  float h = kh(c), r = kr(c);
  bool climb = jb(k, "climb");
  glm::vec3 want = c.dir * (float)(jf(k, "speed", 1.0) * c.fx.mul("speed")); // exactly 1 with no effect
  if (Nav::mover_of(c) != NAV_WALK) return nav.glide(c, want, delta); // fly, swim, burrow (paths.h)
  const float hop = (float)jf(k, "travel_hop", 0);
  if (hop > 0 && c.floor && want != glm::vec3(0)) c.v.y = std::max(c.v.y, hop);
  if (c.floor && want != glm::vec3(0) && jb(k, "hop_obstacles")) {
    const glm::vec3 ahead = c.p + normalized(want) * (r + 0.2f);
    if (_blocked(ahead + UP3 * 0.22f) && !_blocked(ahead + UP3 * 0.95f))
      c.v.y = std::max(c.v.y, 6.0f);
  }
  if (want != glm::vec3(0) && !climb && !jb(k, "aquatic") && !jb(k, "walk_off_ledge") && _cliff(c.p + normalized(want) * (r + 0.4f))) { // a climber climbs down too (a water creature keeps to water: swim.h)
    want = glm::vec3(0);
    if (c.mode == "wander" && !c.tame && !hostile(c)) c.dir = -c.dir;
  }
  c.v.x = move_toward(c.v.x, want.x, (float)(10.0 * delta));
  c.v.z = move_toward(c.v.z, want.z, (float)(10.0 * delta));
  c.v.y = (float)std::max(c.v.y - GRAVITY * delta, -30.0);
  Swim::mob(*this, c, delta); // swimming_deep_water: floats, sinks or swims in water (nothing without "swim")
  if (arena) return arena->slide(c, delta);
  glm::vec3 p = c.p, on(0); // on: the faces a climber presses on this tick: its feet turn to them
  bool was = c.floor;
  c.floor = false;
  for (int a : {1, 0, 2}) {
    double d = c.v[a] * delta;
    if (d == 0) continue;
    p[a] = (float)(p[a] + d);
    if (box->hits_box(p, r, h)) {
      if (a == 1 && d < 0) {
        p.y = box->land_y(p, r); // a block's top, or a slab's middle
        c.floor = true;
      } else if (a == 1) {
        p.y = (float)(floorf(p.y + h) - (double)h - 0.001);
        on.y -= 1; // a ceiling
      } else {
        p[a] = (float)(p[a] - d);
        glm::vec3 up = p + UP3 * 1.05f, over = up;
        over[a] = (float)(over[a] + d * 4.0);
        if (was && !box->hits_box(up, r, h) && !box->hits_box(over, r, h)) c.v.y = JUMP; // a one-block step: hop up it
        else if (climb && !_shut_door(p, a, (float)d)) {
          c.v.y = 3.0f; // a climber goes straight up the face
          on[a] -= sign((float)d);
        } else if (was && c.mode == "wander") c.t = 0; // a wall on the ground: choose again
      }
      c.v[a] = 0;
    }
  }
  if (climb) c.up = on.x != 0 || on.z != 0 ? normalized(on) : UP3; // a ceiling alone (a hop under a roof) is no climb
  if (!c.floor && was && c.v.y <= 0 && box->hits_box(p + glm::vec3(0, -0.02f, 0), r, h)) c.floor = true;
  if (p.y < -4.0f) p.y = box->vox.surface((int)floorf(p.x), (int)floorf(p.z)) + 1.0f;
  c.p = p;
}

// Is there nothing to stand on within DROP blocks below the column at p?
bool Mobs::_cliff(glm::vec3 p) const {
  if (arena) return arena->floor_at(p) < p.y - DROP;
  int x = (int)floorf(p.x), z = (int)floorf(p.z), y = (int)floorf(p.y + 0.01f);
  if (box->vox.solid({x, y, z})) return false; // a step up, not a drop
  for (int k = 0; k <= DROP; k++)
    if (box->vox.solid({x, y - 1 - k, z})) return false;
  return true;
}

// A villager: by day a stroll within 12 m of the village; at night to its hut's door, through it, and it stays in.
void Mobs::_villager(Mob& c, bool day) {
  const Mob::Home& h = c.home;
  if (!h.set) return;
  glm::vec3 inside = glm::vec3(h.spot) + glm::vec3(0.5f, 0, 0.5f);
  if (!day) {
    glm::vec3 front = glm::vec3(h.door + h.side) + glm::vec3(0.5f, 0, 0.5f);
    bool in_hut = glm::length(glm::vec2(c.p.x - inside.x, c.p.z - inside.z)) < 1.6f;
    bool at_door = glm::length(glm::vec2(c.p.x - h.door.x - 0.5f, c.p.z - h.door.z - 0.5f)) < 0.8f;
    glm::vec3 go = in_hut || at_door || glm::length(glm::vec2(c.p.x - front.x, c.p.z - front.z)) < 0.8f ? inside : front;
    if (in_hut && glm::length(glm::vec2(c.p.x - inside.x, c.p.z - inside.z)) < 0.4f) {
      c.dir = glm::vec3(0);
      return;
    }
    glm::vec3 d(go.x - c.p.x, 0, go.z - c.p.z);
    c.dir = normalized(d) * std::min(1.0f, glm::length(d) * 2.0f);
    return;
  }
  glm::vec3 mid = h.center;
  if (glm::length(glm::vec2(c.p.x - mid.x, c.p.z - mid.z)) > 12.0f) {
    c.dir = normalized(glm::vec3(mid.x - c.p.x, 0, mid.z - c.p.z));
    c.t = 2.0;
  } else if (c.t <= 0) {
    c.t = rng.range(2.0f, 6.0f);
    c.dir = rng.randf() < 0.5f ? glm::vec3(0) : forward_at(rng.randf() * TAU) * 0.7f;
  }
}

// A boss: phases, telegraphed attack patterns, openings and its arena, all from data (boss.cpp; a kind with only
// "attacks" runs them as one phase, the first ready one first, as before).
void Mobs::_boss(MobP& cp, double delta, glm::vec3 me, float dist, glm::vec3 to) { Boss::think(*this, cp, delta, me, dist, to); }

// Data attacks for any hostile creature: the first whose range fits and whose wait is over starts (after its
// windup, with a pulsing tell).
void Mobs::_attacks(MobP& cp, double delta, glm::vec3 me, float dist) {
  Mob& c = *cp;
  static const Json none;
  const Json& attacks = c.k().contains("attacks") ? c.k()["attacks"] : none; // never a const [] on a missing key (undefined)
  for (size_t i = 0; i < attacks.size(); i++) {
    std::string key = "#" + std::to_string(i);
    c.cd[key] = (c.cd.count(key) ? c.cd[key] : 0.0) - delta;
  }
  if (c.wind > 0) {
    c.wind -= delta;
    c.dir = glm::vec3(0);
    c.scale = c.base_scale * (float)(1.0 + 0.15 * fabs(sin(c.wind * 18.0))); // the tell
    if (c.wind <= 0) {
      c.scale = c.base_scale;
      Json a = c.pending;
      _strike(cp, a, me);
    }
    return;
  }
  for (size_t i = 0; i < attacks.size(); i++) {
    const Json& a = attacks[i];
    std::string key = "#" + std::to_string(i);
    Json r = json_get(a, "range", Json{0, 1.7});
    if (c.cd[key] > 0 || dist < r[0].get<float>() || dist > r[1].get<float>() || _life().dead) continue;
    if (!jb(a, "ranged") && js(a, "shape", "target") == "target" && (fabsf(me.y - c.p.y) > 1.6f || !_reach(c))) continue;
    c.cd[key] = jf(a, "every", 1.0);
    if (jf(a, "windup", 0.0) > 0) {
      c.wind = jf(a, "windup", 0);
      c.pending = a;
      c.base_scale = scale3(c.k());
      _g().sfx("enemy_alert");
    } else _strike(cp, a, me);
    return;
  }
}

void Mobs::_strike(MobP& c, const Json& a, glm::vec3 me) {
  if (js(a, "shape", "target") == "area") {
    area(c->p + UP3 * 0.5f, (float)jf(a, "radius", 2.0), a, c.get());
    if (jb(a, "self_destruct")) hurt(c, 1e9f, c->p, false);
    return;
  }
  if (a.contains("gun") && gun_creature_fire(*this, *c, a)) return; // a weapon kind (guns.h)
  if (jb(a, "ranged")) return _shoot(*c, _eye(), 0, (int)jf(a, "damage", 1), jb(a, "lethal"));
  if (glm::length(glm::vec2(me.x - c->p.x, me.z - c->p.z)) < json_get(a, "range", Json{0, 1.7})[1].get<double>() + 0.5) _hit_player(a, c->p, c.get()), Fx::hit_player(*this, *c, &a);
}

// A hit on the player from data: lethal ends it whatever the health or armour, else its damage (of the attack's or src's type).
void Mobs::_hit_player(const Json& a, glm::vec3 from, const Mob* src) {
  if (jb(a, "lethal")) _life().hurt(_life().hp + 1000);
  else _life().hurt((int)jf(a, "damage", 1), from, src ? Fx::type_of(*this, *src, &a) : a.is_object() && a.contains("type") && a["type"].is_string() ? a["type"].get<std::string>() : "");
}

// An area hit at a point: the player and every other creature within the radius; with breaks_blocks the blocks
// within it (at most 4) go too, never deepstone, veils or lava, and a chest's things are dropped, not lost.
void Mobs::area(glm::vec3 at, float radius, const Json& a, const Mob* source) {
  Game& g = _g();
  g.sfx("hit_heavy");
  if (glm::distance(g.player.position, at) < radius + 0.5f && !_life().dead) {
    _hit_player(a, at, source);
    if (source) Fx::hit_player(*this, *source, &a);
  }
  for (auto o : std::vector<MobP>(live))
    if (o.get() != source && o->mode != "dead" && glm::distance(o->p, at) < radius + kr(*o)) hurt(o, (float)jf(a, "damage", 1), at);
  if (!jb(a, "breaks_blocks") || arena) return; // no blocks to break on smooth ground
  Voxel& vox = box->vox;
  float r = std::min(radius, 4.0f);
  int ri = (int)ceilf(r);
  int chest = vox.ids.count("chest") ? vox.ids.at("chest") : -2;
  for (int dy = -ri; dy <= ri; dy++)
    for (int dz = -ri; dz <= ri; dz++)
      for (int dx = -ri; dx <= ri; dx++) {
        glm::ivec3 cell = floor3(at) + glm::ivec3(dx, dy, dz);
        int id = vox.get_block(cell);
        if (id <= 0 || glm::length(glm::vec3(dx, dy, dz)) > r || vox.defs[id].value("hard", 1.0) < 0) continue;
        if (id == chest) {
          if (auto it = box->world.chests.find(cell); it != box->world.chests.end()) {
            for (auto& st : it->second)
              if (!st.empty()) box->drop(st.item, st.n, glm::vec3(cell) + glm::vec3(0.5f));
            box->world.chests.erase(it);
          }
        }
        vox.set_block(cell, 0);
        box->world.changed(cell, id, 0);
      }
  _puff(at);
}

// When a teleporter jumps: when hit (hurt), far from the player it hunts, looked at, or now and then.
void Mobs::_teleport_when(MobP& cp, double delta, glm::vec3 me, float dist) {
  Mob& c = *cp;
  static const Json none;
  const Json& t = c.k().contains("teleport") ? c.k()["teleport"] : none; // never a const [] on a missing key (undefined)
  c.tp_cd -= delta;
  if (c.tp_cd > 0) return;
  Json when = json_get(t, "when", Json::array());
  if (in_list(when, "far") && hostile(c) && dist > jf(t, "range", 8) * 0.8 && dist < SENSE * 2.0f) teleport(c, me);
  else if (in_list(when, "looked_at") && _looked_at().get() == &c) teleport(c, c.p);
  else if (in_list(when, "random") && rng.randf() < delta / std::max(1.0, jf(t, "cooldown", 5))) teleport(c, c.p);
}

// Moves to a standing cell within range of a point, with a puff at both ends. False when none was found.
bool Mobs::teleport(Mob& c, glm::vec3 around) {
  static const Json none;
  const Json& t = c.k().contains("teleport") ? c.k()["teleport"] : none; // never a const [] on a missing key (undefined)
  float reach = (float)jf(t, "range", 8);
  for (int i = 0; i < 16; i++) {
    glm::vec3 dir = forward_at(rng.randf() * TAU);
    glm::vec3 at = around + dir * rng.range(2.0f, reach);
    if (arena) { // the floor there, no wall in it
      at.y = arena->floor_at(at + UP3 * reach);
      if (fabsf(at.y - around.y) > reach || arena->hits(at, kr(c), kh(c))) continue;
      _puff(c.p + UP3 * 0.8f), c.p = c.at = at, c.v = glm::vec3(0), _puff(c.p + UP3 * 0.8f);
      c.tp_cd = jf(t, "cooldown", 5);
      _g().sfx("magic_cast");
      return true;
    }
    int x = (int)floorf(at.x), z = (int)floorf(at.z), n = (int)ceilf(reach);
    for (int dy = n; dy > -n - 1; dy--) {
      glm::ivec3 cell(x, (int)floorf(around.y) + dy, z);
      if (valid_stand(cell, jb(t, "liquids")) && !box->hits_box(glm::vec3(cell) + glm::vec3(0.5f, 0, 0.5f), kr(c), kh(c))) {
        _puff(c.p + UP3 * 0.8f);
        c.p = glm::vec3(cell) + glm::vec3(0.5f, 0, 0.5f);
        c.v = glm::vec3(0);
        c.at = c.p;
        _puff(c.p + UP3 * 0.8f);
        c.tp_cd = jf(t, "cooldown", 5);
        _g().sfx("magic_cast");
        return true;
      }
    }
  }
  return false;
}

bool Mobs::valid_stand(glm::ivec3 cell, bool liquids) const {
  const Voxel& vox = box->vox;
  int below = vox.get_block(cell + DOWNI);
  int melt = vox.ids.count("melt") ? vox.ids.at("melt") : -2;
  bool wet = below == vox.ids.at("water") || below == melt;
  return vox.get_block(cell) == 0 && vox.get_block(cell + UPI) == 0 && below > 0 && vox.solid(cell + DOWNI) && (liquids || !wet);
}

void Mobs::_puff(glm::vec3 at) { _puffs.push_back({at, 0}); }

// A carrier with takes_blocks lifts one allowed block next to it (open above, never a chest or anything the player
// carries), holds it over its head, and drops it when it falls.
void Mobs::_take_block(Mob& c, double delta) {
  if (arena) return; // no blocks to lift on smooth ground
  Voxel& vox = box->vox;
  c.take_t -= delta;
  if (c.take_t > 0) return;
  c.take_t = 1.0;
  glm::ivec3 f = floor3(c.p);
  Json takes = json_get(c.k(), "takes", Json::array());
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      for (int dy : {-1, 0}) {
        glm::ivec3 cell = f + glm::ivec3(dx, dy, dz);
        int id = vox.get_block(cell);
        if (id > 0 && id != vox.ids.at("chest") && in_list(takes, vox.defs[id]["name"].get<std::string>()) && vox.get_block(cell + UPI) == 0 && cell != f + DOWNI) {
          vox.set_block(cell, 0);
          box->world.changed(cell, id, 0);
          hold(c, vox.defs[id]["name"]);
          return;
        }
      }
}

void Mobs::hold(Mob& c, const std::string& item) { c.held = item; } // drawn over its head (render)

// Is the face a climber meets a shut door (it does not climb those)?
bool Mobs::_shut_door(glm::vec3 p, int a, float d) const {
  glm::vec3 ahead = p;
  ahead[a] += sign(d) * 0.6f;
  int id = box->vox.get_block(floor3(ahead));
  return id > 0 && box->vox.defs[id].value("use", "") == "door";
}

// A dragon: circles its realm's middle; breathes a fan of embers and dives at the player (data attacks); a rung
// bell brings it down beside the bell to rest for land_time s, when it can be hit in full.
void Mobs::_dragon(MobP& cp, double delta, glm::vec3 me) {
  Mob& c = *cp;
  const Json& k = c.k();
  glm::vec3 mid = glm::vec3(box->realm.middle(js(k, "spawn")));
  float speed = (float)jf(k, "speed", 7.0);
  glm::vec3 target;
  Json attacks = json_get(k, "attacks", Json::array());
  auto attack = [&](const char* kind) -> Json {
    for (auto& a : attacks) if (a["kind"] == kind) return a;
    return Json::object();
  };
  for (auto& a : attacks) c.cd[a["kind"]] = (c.cd.count(a["kind"]) ? c.cd[a["kind"]] : 2.0) - delta;
  c.wind -= delta;
  c.mode = c.wind > 0 ? "strike" : "wander";
  if (c.land_t > 0) { // down by a bell, resting
    c.land_t -= delta;
    target = c.land_at;
  } else if (c.dive_t > 0) { // a dive through where the player stood
    c.dive_t -= delta;
    target = c.dive_to;
    speed = attack("dive")["speed"].get<float>();
    if (!c.hit && glm::distance(c.p, me + UP3) < 2.5f && !_life().dead) {
      c.hit = true;
      _life().hurt((int)attack("dive")["damage"].get<double>(), c.p);
    }
    if (glm::distance(c.p, target) < 1.0f) c.dive_t = 0;
  } else {
    Json circle = k["circle"];
    c.ang += speed / circle[0].get<double>() * delta;
    target = mid + glm::vec3(cosf((float)c.ang), 0, sinf((float)c.ang)) * circle[0].get<float>() + UP3 * circle[1].get<float>();
    for (auto& a : attacks) {
      std::string kind = a["kind"];
      if (c.cd[kind] > 0 || glm::distance(c.p, me) > a["range"][1].get<float>()) continue;
      c.cd[kind] = a["every"].get<double>();
      if (kind == "breath") {
        c.wind = jf(k, "jaw_time", 0.0); // the jaw opens with the breath (the "alert" pose)
        int n = (int)a["bolts"].get<double>();
        for (int i = 0; i < n; i++) _shoot(c, _eye(), (float)((i - (n - 1) * 0.5) * a["spread"].get<double>()), (int)a["damage"].get<double>());
      } else if (kind == "dive") {
        c.dive_to = me + UP3;
        c.dive_t = 2.5;
        c.hit = false;
      }
      break;
    }
  }
  glm::vec3 step = target - c.p;
  c.v = glm::length(step) > 0.05f ? normalized(step) * speed : glm::vec3(0);
  c.p = move_toward(c.p, target, (float)(speed * delta));
  c.face = normalized(me - c.p);
}

void Mobs::_flier(Mob& c, double dt, glm::vec3 player) {
  const Json& k = c.k();
  Game& game = _g();
  const auto pattern = js(k, "pattern", "dive");
  const bool close = glm::distance(c.p, player + UP3) <= jf(k, "notice_range", 14);
  const bool target = close && !_life().dead && (!jb(k, "require_sight") || _reach(c));
  const float cruise = (float)std::max(0.1, jf(k, "speed", 3));
  auto steer = [&](glm::vec3 goal, float speed) {
    const glm::vec3 offset = goal - c.p;
    const float distance = glm::length(offset);
    c.dir = distance > 0.02f ? normalized(offset) * std::min(speed, distance * 5.0f) / cruise : glm::vec3(0);
    if (distance > 0.02f) c.face = normalized(offset);
  };
  auto orbit = [&](glm::vec3 center) {
    c.ang = std::remainder(c.ang + jf(k, "orbit_rate", 1.2) * dt, TAU);
    const float radius = (float)std::max(0.0, jf(k, "orbit_radius", 0.8));
    const float depth = jb(k, "lane") ? 0.0f : sinf((float)c.ang) * radius;
    steer(center + glm::vec3(cosf((float)c.ang) * radius, 0, depth), cruise);
  };

  if (pattern == "follow") {
    if (c.mode != "air_follow" && close && c.cool <= 0) {
      c.mode = "air_follow";
      c.t = std::max(0.05, jf(k, "follow_seconds", 6));
      game.happened("flier_follow", c.name);
    }
    if (c.mode == "air_follow" && (c.t <= 0 || !close)) {
      c.mode = "air_cruise";
      c.cool = std::max(0.05, jf(k, "reload", 5));
    }
    orbit(c.mode == "air_follow" ? player + UP3 * (float)jf(k, "follow_height", 3) : c.land_at);
    return;
  }

  if (pattern == "burst") {
    orbit(c.land_at);
    double& left = c.cd["#flier_burst"];
    if (!target) {
      if (left > 0) left = 0, c.cool = std::max(0.05, jf(k, "reload", 2));
      return;
    }
    if (c.cool > 0) return;
    if (left <= 0) left = std::clamp(jf(k, "burst", 2), 1.0, 16.0);
    if (bolts.size() < 256) {
      _shoot(c, _eye(), 0, (int)std::clamp(jf(k, "damage", 2), 1.0, 1000000.0));
      game.happened("flier_shot", c.name);
    }
    c.cool = --left > 0 ? std::max(0.02, jf(k, "burst_gap", 0.16)) : std::max(0.05, jf(k, "reload", 2));
    return;
  }

  const float dive_speed = (float)std::max(0.1, jf(k, "dive_speed", 9));
  if (c.mode == "air_windup") {
    c.dir = glm::vec3(0);
    c.face = normalized(c.dive_to - c.p);
    if (c.t <= 0) {
      c.mode = "air_dive";
      const double approach = glm::distance(c.p, c.dive_to) / dive_speed + 1.15;
      c.t = std::max(0.1, jf(k, "dive_seconds", approach));
      game.happened("flier_dive", c.name);
    }
    return;
  }
  if (c.mode == "air_dive") {
    const glm::vec3 body = c.p + UP3 * kh(c) * 0.5f;
    const float reach = (float)std::max(0.1, jf(k, "hit_radius", 0.85));
    const bool hit = !_life().dead && glm::distance(body, player + UP3 * 0.9f) <= reach && _reach(c);
    if (hit) {
      const int hp = _life().hp;
      _hit_player(k, c.p, &c);
      if (_life().hp < hp) {
        Fx::hit_player(*this, c, nullptr);
        game.happened("flier_hit", c.name);
      }
    }
    if (hit || c.t <= 0 || glm::distance(c.p, c.dive_to) < 0.22f) {
      c.mode = "air_recover";
      c.cool = std::max(0.05, jf(k, "reload", 1.8));
    } else {
      steer(c.dive_to, dive_speed);
      return;
    }
  }
  if (c.mode == "air_recover" && glm::distance(c.p, c.land_at) > 0.35f) {
    steer(c.land_at, cruise);
    return;
  }
  c.mode = "air_cruise";
  orbit(c.land_at);
  if (target && c.cool <= 0) {
    c.mode = "air_windup";
    c.t = std::max(0.0, jf(k, "windup", 0.35));
    c.dive_to = player + UP3 * std::max(0.05f, 0.9f - kh(c) * 0.5f);
    if (jb(k, "lane")) c.dive_to.z = c.land_at.z;
    game.sfx("enemy_alert");
    game.happened("flier_windup", c.name);
  }
}

void Mobs::_turret(Mob& c, double dt) {
  const Json& k = c.k();
  Game& g = _g();
  const float yaw = (float)glm::radians(jf(k, "yaw", 0));
  const float span = (float)glm::radians(std::clamp(jf(k, "arc", 360), 0.0, 360.0) * 0.5);
  const auto turn = [](float angle) { return std::remainder(angle, (float)TAU); };
  const float reload = (float)std::max(0.05, jf(k, "reload", 2));
  const bool fixed = jb(k, "fixed_aim");
  if (const float bob = (float)jf(k, "hover_bob", 0); bob > 0)
    c.p.y = c.land_at.y + bob * sinf((float)c.t * 2.5f);
  const glm::vec3 mount = c.p + UP3 * (float)jf(k, "muzzle_height", kh(c) * 0.65);
  const glm::vec3 target = _eye() - UP3 * 0.55f;
  const glm::vec3 to = target - mount;
  const float distance = glm::length(to);
  const float desired = atan2f(-to.x, -to.z);
  const bool in_arc = fabsf(turn(desired - yaw)) <= span;
  const bool scanning = distance <= jf(k, "fire_range", 18) && in_arc;
  const bool timed = fixed && jb(k, "timed");
  bool visible = hostile(c) && !_life().dead && (timed || scanning);
  if (visible && !timed && !jb(k, "ignore_sight") && distance > 1e-4f)
    visible = arena ? arena->clear(mount, target) : box->vox.ray(mount, to / distance, distance).id < 0;
  const float target_yaw = fixed || !visible ? yaw : desired;
  const float step = (float)(glm::radians(jf(k, "turn_rate", 360)) * dt);
  c.ang = turn((float)c.ang + std::clamp(turn(target_yaw - (float)c.ang), -std::max(0.0f, step), std::max(0.0f, step)));
  c.dir = c.v = glm::vec3(0);
  c.face = forward_at(c.ang);
  c.q = glm::angleAxis((float)c.ang, UP3) *
        glm::angleAxis((float)glm::radians(jf(k, "mount_roll", 0)), glm::vec3(0, 0, 1));
  c.mode = "wander";
  double& left = c.cd["#turret_burst"];
  const float tolerance = (float)glm::radians(std::clamp(jf(k, "aim_tolerance", 5), 0.0, 180.0));
  if (!visible || (!fixed && fabsf(turn(desired - (float)c.ang)) > tolerance)) {
    if (left > 0) left = 0, c.cool = reload;
    return;
  }
  if (c.cool > 0) return;
  const float speed = (float)std::clamp(jf(k, "bolt_speed", 18), 1.0, 30.0);
  const float gravity = (float)std::clamp(jf(k, "gravity", 0), 0.0, 50.0);
  glm::vec3 aim = fixed ? c.face + UP3 * (float)jf(k, "pitch", 0)
                        : to + UP3 * (0.5f * gravity * (distance / speed) * (distance / speed));
  if (glm::dot(aim, aim) < 1e-6f) return;
  if (left <= 0) left = std::clamp(jf(k, "burst", 1), 1.0, 32.0);
  const glm::vec3 shot = normalized(aim) * speed;
  if (bolts.size() < 256) {
    bolts.push_back({mount, shot, c.p, 0, (int)std::clamp(jf(k, "damage", 2), 1.0, 1000000.0),
                     jb(k, "lethal"), gravity, std::clamp(jf(k, "bolt_life", 4), 0.1, 30.0)});
    g.sfx("shoot");
    g.happened("turret_shot", c.name);
  }
  c.mode = "strike";
  c.cool = --left > 0 ? std::max(0.02, jf(k, "burst_gap", 0.15)) : reload;
}

// A bolt from a ranged creature's chest towards a point (turned `yaw` radians for a fan), a little high for the drop.
void Mobs::_shoot(Mob& c, glm::vec3 at, float yaw, int dmg, bool lethal) {
  glm::vec3 from = c.p + UP3 * kh(c) * 0.75f;
  const float speed = (float)std::max(1.0, jf(c.k(), "bolt_speed", BOLT_SPEED));
  float t = glm::distance(from, at) / speed;
  glm::vec3 v = rotated_y(normalized(at + UP3 * (2.0f * t * t - 0.4f) - from), yaw) * speed;
  bolts.push_back({from, v, c.p, 0, dmg >= 0 ? dmg : (int)jf(c.k(), "damage", 2), lethal});
  _g().sfx("shoot");
}

// Bolts fly, fall a little, stop in a block, hurt the player they touch; gone after 3 s.
void Mobs::_fly(double delta) {
  glm::vec3 me = _g().player.position;
  for (int i = (int)bolts.size() - 1; i >= 0; i--) {
    Bolt& b = bolts[i];
    b.t += delta;
    b.v.y = (float)(b.v.y - b.fall * delta);
    b.p += b.v * (float)delta;
    bool hit_me = fabsf(b.p.x - me.x) < 0.4f && fabsf(b.p.z - me.z) < 0.4f && b.p.y > me.y && b.p.y < me.y + 1.8f;
    if (hit_me && !_life().dead) {
      Bolt hit = b;
      _hit_player({{"lethal", hit.lethal}, {"damage", hit.dmg}}, hit.from);
      _g().sfx("projectile_hit");
    }
    if (hit_me || bolts[i].t > bolts[i].life || _blocked(bolts[i].p)) bolts.erase(bolts.begin() + i);
  }
}

// The nearest live creature a ray from `from` along `dir` meets within `reach`.
Mobs::Foe Mobs::pick(glm::vec3 from, glm::vec3 dir, float reach) const {
  Foe best;
  float best_t = reach;
  for (auto& c : live) {
    if (c->mode == "dead") continue;
    float r = kr(*c) + 0.1f;
    glm::vec3 hit;
    if (ray_box(c->p - glm::vec3(r, 0, r), glm::vec3(r * 2, kh(*c), r * 2), from, dir, hit) && glm::distance(from, hit) < best_t)
      best_t = glm::distance(from, hit), best = {c, best_t};
  }
  return best;
}

static const json* death_effect(const Game& g, const Mob& c) {
  const auto profile = g.rec.find("enemy_death_effects");
  if (profile == g.rec.end() || !profile->is_object()) return nullptr;
  const auto kinds = profile->find("kinds");
  if (kinds != profile->end() && kinds->is_object()) {
    const auto individual = kinds->find(c.name);
    if (individual != kinds->end()) return individual->is_object() ? &*individual : nullptr;
  }
  return &*profile;
}

// A hit from something at `from`: damage, a knock back (unless `knock` is false: the sun), the hit flinch; passive
// ones run, neutral ones turn on the player; at 0 it falls over, drops its items and is gone a second later.
void Mobs::hurt(const MobP& cp, float dmg_f, glm::vec3 from, bool knock) {
  Mob& c = *cp;
  if (c.mode == "dead" || !Match::may_hurt(*this, c)) return; // a match: no friendly fire; the blow remembered for the kill
  Game& g = _g();
  const Json& k = c.k();
  if (g.ex) dmg_f *= (float)Extras::hurt_mult(g, c.name); // extras_a damage types: weakness and resist
  if (g.xg) dmg_f = g.xg->hit(g, c, dmg_f, from); // extras_g: critical hits, hit-stop (the player's own blows)
  double dmg = dmg_f * c.fx.mul("taken"); // exactly the hit with no effect
  if (beh(c) == "turret" && from.x < INF) {
    const glm::vec3 toward_source(from.x - c.p.x, 0, from.z - c.p.z);
    if (glm::dot(normalized(toward_source), forward_at(c.ang)) > 0.5f)
      dmg *= std::clamp(jf(k, "front_mult", 1), 0.0, 1.0);
  }
  if (has(k, "teleport") && in_list(json_get(k["teleport"], "when", Json::array()), "hit") && c.tp_cd <= 0 && knock && c.hp - dmg > 0) {
    c.hp -= dmg;
    teleport(c, c.p); // hit: gone, a puff, somewhere near
    return;
  }
  if (beh(c) == "boss" && !Boss::hurt(*this, cp, dmg, from, knock)) return; // invulnerable now, or a part (boss.cpp)
  if (beh(c) == "dragon" && c.land_t <= 0) dmg *= jf(k, "air_damage", 1.0); // on the wing it shrugs most of a hit off
  c.hp -= dmg;
  if (Json u = json_get(g.rec, "ui", Json()); u.is_object() && u.value("damage_numbers", false) && dmg > 0) // the record's "ui": {"damage_numbers": true}
    Ui::pop(g, c.p + UP3 * (kh(c) + 0.2f), std::to_string(std::max(1L, lround(dmg))));
  if (knock) {
    glm::vec3 away = normalized(glm::vec3(c.p.x - from.x, 0, c.p.z - from.z));
    c.v += away * 5.0f + UP3 * (c.floor ? 5.0f : 0.0f);
  }
  g.sfx("hit_heavy");
  if (g.xb && dmg > 0) Xb::hit(*g.xb, c.p.x, c.p.z, c.hp <= 0, c.p.y); // extras_b blood: a spray where it was hit
  if (c.moves) c.anim.set_state("hit");
  if (knock && !c.tame) {
    if (in(beh(c), {"passive", "villager"})) c.mode = "flee", c.t = 4.0;
    else if (beh(c) == "neutral") c.angry = ANGRY;
  }
  if (c.hp > 0) return;
  if (c.tame && g.squad && g.squad->fall(g, cp)) return; // a squad ally is downed, not killed (squad.h)
  c.mode = "dead";
  const auto split = g.rec.find("enemy_splits");
  if (!c.tame && c.seat < 0 && split != g.rec.end() && split->is_object()) {
    const auto rules = split->find("on_death");
    if (rules != split->end() && rules->is_object()) {
      const auto rule = rules->find(c.name);
      if (rule != rules->end() && rule->is_object()) {
        c.pending = Json{{"split_due", true}};
      }
    }
  }
  c.t = 1.2;
  c.dir = c.v = glm::vec3(0);
  c.glow = false;
  if (c.moves) c.anim.velocity = glm::vec3(0), c.anim.set_state("die");
  const auto* effect = hostile(c) ? death_effect(g, c) : nullptr;
  if (effect) {
    const auto cue = effect->find("cue");
    c.pending["death_fx"] = Json::parse(effect->dump());
    c.pending["death_fx"].erase("kinds");
    c.t = std::clamp(jf(c.pending["death_fx"], "duration", 0.65), 0.08, 4.0);
    if (cue == effect->end()) g.sfx("enemy_die");
    else if (cue->is_string() && !cue->get_ref<const std::string&>().empty()) g.sfx(cue->get_ref<const std::string&>());
    g.happened("enemy_death_fx", c.name);
  } else g.sfx("enemy_die");
  Json& killed = _stats()["killed"];
  killed[c.name] = (killed.contains(c.name) ? killed[c.name].get<int>() : 0) + 1;
  for (auto& d : json_get(k, "drops", Json::array())) {
    if (rng.randf() >= d[3].get<float>()) continue; // its chance (1 unless the entry gives a fourth value)
    int n = rng.range((int)d[1].get<double>(), (int)d[2].get<double>());
    if (n > 0) _drop(d[0], n, c.p + UP3 * 0.5f);
  }
  if (arena) arena->spill(arena->table(c.name), c.p + UP3 * 0.5f); // the record's drop table (combat "drops"): pickups fly out
  if (arena && g.loot) { // loot_rarity_generator: its table's roll, beside its own drops (loot.h)
    int i = 0;
    for (auto& [it, n] : g.loot->roll(g, c.name)) _drop(it, n, c.p + UP3 * 0.5f + glm::vec3(0.45f * (++i % 3 - 1), 0, 0.45f * (i / 3)));
  }
  if (jf(k, "xp", 0) > 0 && box) box->orb((int)jf(k, "xp", 0), c.p + UP3 * 0.7f);
  if (!c.held.empty()) { // what a carrier held falls with it
    _drop(c.held, 1, c.p + UP3 * 0.5f);
    c.held = "";
  }
  if (beh(c) == "boss") Boss::fallen(*this, c); // its reward; its adds and parts go; the arena opens
  if (in(beh(c), {"boss", "dragon"})) g.happened("boss_down", called(c));
  if (beh(c) == "dragon" && box) box->realm.fallen(js(k, "spawn"));
}

// Feeding with the use button: its tame food counts towards taming (when it can be tamed); true = the food is taken.
bool Mobs::feed(const MobP& cp, const std::string& item) {
  Mob& c = *cp;
  if (c.mode == "dead" || c.tame || !jb(c.k(), "tameable") || item != js(c.k(), "tame_food")) return false;
  Game& g = *box->game;
  c.fed += 1;
  c.angry = 0;
  if (c.fed >= (int)jf(c.k(), "feeds", 1)) {
    c.tame = true;
    c.mode = "wander";
    box->stats["tamed"] = box->stats["tamed"].get<int>() + 1;
    g.sfx("powerup");
    g.happened("tamed", called(c));
    box->tell("THE " + to_upper(called(c)) + " FOLLOWS YOU NOW");
  } else g.sfx("pickup_heart");
  return true;
}

// ---------- spawning ----------
// Creatures appear on their own ground in a ring round the player, a small group at a time: day ones in daylight,
// night ones in the dark away from any light.
void Mobs::_try_spawn() {
  Voxel& vox = box->vox;
  int wild = (int)live.size() - count("villager") - count("dragon");
  if (wild >= CAP || _names.empty()) return;
  std::string here = box->realm.here;
  std::vector<std::string> pool;
  for (auto& n : _names) {
    std::string s = js(kinds[n]->k, "spawn", "day");
    if (here != "" ? s == here : (s == "day" || s == "night")) pool.push_back(n);
  }
  if (pool.empty()) return;
  std::string name = pool[rng.next() % pool.size()];
  const Json& k = kinds[name]->k;
  glm::vec3 me = box->game->player.position;
  if (here != "") { // a realm's creatures: anywhere on its floor in reach, any light
    glm::vec3 spot = _cave_spot(me, false);
    if (spot.x < INF && room_for(k)) spawn(name, spot);
    return;
  }
  bool night = js(k, "spawn", "day") == "night";
  int room = CAP - wild;
  if (js(k, "behaviour") == "passive") room = std::min(room, PASSIVE_CAP - count("passive"));
  else if (night) room = std::min(room, HOSTILE_CAP - count("night"));
  float light = box->daylight();
  if (room <= 0 || (!night && light < 0.5f)) return;
  if (night && light > 0) { // the sun is up (dawn and dusk too): the only dark is under ground or shut in
    glm::vec3 cave = _cave_spot(me);
    if (cave.x < INF) spawn(name, cave);
    return;
  }
  glm::vec3 dir = forward_at(rng.randf() * TAU);
  glm::vec3 at = me + dir * rng.range(night ? 16.0f : 18.0f, 32.0f);
  Json group = json_get(k, "group", Json{1, 1}), on = json_get(k, "on", Json::array({"grass"}));
  for (int i = 0, n = rng.range((int)group[0].get<double>(), (int)group[1].get<double>()); i < n; i++) {
    int x = (int)floorf(at.x) + rng.range(-2, 2);
    int z = (int)floorf(at.z) + rng.range(-2, 2);
    int y = vox.surface(x, z);
    if (y < 0 || room <= 0) continue;
    int top = vox.get_block({x, y, z});
    if (top <= 0 || !in_list(on, vox.defs[top]["name"].get<std::string>()) || vox.solid({x, y + 1, z}) || vox.solid({x, y + 2, z})) continue;
    if (night && light_level({x, y + 1, z}) > 0) continue;
    if (spawn(name, glm::vec3(x + 0.5f, y + 1.0f, z + 0.5f))) room -= 1;
  }
}

bool Mobs::room_for(const Json& k) const {
  return (int)live.size() - count("villager") - count("dragon") < CAP && (js(k, "behaviour") == "passive" || count("hostile") + count("neutral") < HOSTILE_CAP);
}

// A floor under the top block 10-24 m from p (air with two free cells over solid ground), in complete darkness when
// `dark`; INF when the try finds none.
glm::vec3 Mobs::_cave_spot(glm::vec3 p, bool dark) {
  int looks = 0; // light searches this try (about 1-5 ms each in a cave): at most 3
  for (int i = 0; i < 6; i++) {
    glm::vec3 dir = forward_at(rng.randf() * TAU);
    glm::vec3 at = p + dir * rng.range(10.0f, 24.0f);
    int x = (int)floorf(at.x), z = (int)floorf(at.z);
    int top = box->vox.surface(x, z);
    for (int y = 3; y < (dark ? top : top - 3); y++) { // dark: shut rooms under the top block count too
      glm::ivec3 c(x, y, z);
      if (fabsf(y - p.y) < 12.0f && _cave_spot_ok(c, false)) {
        if (!dark) return glm::vec3(x + 0.5f, (float)y, z + 0.5f);
        looks += 1;
        if (light_level(c) == 0) return glm::vec3(x + 0.5f, (float)y, z + 0.5f);
        if (looks >= 3) return glm::vec3(INF);
      }
    }
  }
  return glm::vec3(INF);
}

bool Mobs::_cave_spot_ok(glm::ivec3 c, bool dark) const {
  const Voxel& vox = box->vox;
  return vox.get_block(c) == 0 && vox.get_block(c + UPI) == 0 && vox.solid(c + DOWNI) && !(dark && light_level(c) > 0);
}

// One villager per hut while the village is within FAR metres (they are not saved: they come back each time).
void Mobs::_villagers() {
  const Village& v = box->village;
  if (v.empty() || glm::distance(v.center, box->game->player.position) > FAR_ - 6.0f) return;
  std::vector<std::string> names = _villager_names;
  if (names.empty())
    for (auto& n : json_get(Lib::read("res://game/sandbox/village.json", Json::object()), "villagers", Json::array())) names.push_back(n);
  _villager_names.clear();
  for (auto& n : names)
    if (kinds.count(n)) _villager_names.push_back(n);
  if (_villager_names.empty()) return;
  for (size_t i = 0; i < v.huts.size(); i++) {
    const Village::Hut& h = v.huts[i];
    if (std::any_of(live.begin(), live.end(), [&](const MobP& c) { return c->mode != "dead" && c->home.set && c->home.spot == h.spot; })) continue;
    MobP c = spawn(_villager_names[i % _villager_names.size()], glm::vec3(h.spot) + glm::vec3(0.5f, 0, 0.5f));
    if (c) c->home = {h.spot, h.door, h.side, v.center, true};
  }
}

bool Mobs::_hides_sky(int id) const { return id < 0 || (box->vox._opaque[id] == 1 && id != _leaves); }

// Live creatures of a behaviour ("" = all; "night" = the night spawners; "tame" = tamed ones).
int Mobs::count(const std::string& behaviour) const {
  int n = 0;
  for (auto& c : live) {
    if (c->mode == "dead") continue;
    if (behaviour.empty() || (behaviour == "night" && js(c->k(), "spawn", "day") == "night") || (behaviour == "tame" && c->tame) || (beh(*c) == behaviour && !c->tame)) n++;
  }
  return n;
}

// The nearest creature that is out to hurt the player within `radius` metres of p (clear: only one that can get at
// the player: nothing solid between it and the player's eyes).
MobP Mobs::threat(glm::vec3 p, float radius, bool clear) const {
  MobP best;
  for (const auto& c : live) {
    if (c->mode == "dead" || !hostile(*c)) continue;
    const float distance = glm::distance(c->p, p);
    if (distance >= radius) continue;
    if (beh(*c) == "turret" && distance > jf(c->k(), "fire_range", 18)) continue;
    if ((clear || beh(*c) == "turret") && !_reach(*c)) continue;
    best = c;
    radius = distance;
  }
  return best;
}

// ---------- drawn ----------
static glm::mat4 node_of(const Mob& c) { return glm::scale(glm::translate(glm::mat4(1), c.at) * glm::mat4_cast(c.q), c.scale); }

void Mobs::process(float delta, glm::vec3 cam) {
  for (auto& c : live)
    if (c->moves) c->anim.process(delta, node_of(*c), cam);
}

static void glow_box(const glm::mat4& m, glm::vec3 colour, GLuint tex) { // an unshaded StandardMaterial3D box
  Material mat;
  mat.tex = tex, mat.tint = colour, mat.unsnapped = true;
  ps1_draw(godot_mesh(false, 0), mat, m);
}

static void draw_defeat(const Mob& c, const Json& effect, glm::mat4 model, GLuint white) {
  const float duration = (float)std::clamp(jf(effect, "duration", 0.65), 0.08, 4.0);
  const float life = std::clamp(1.0f - (float)c.t / duration, 0.0f, 1.0f);
  const float ease = life * (2.0f - life);
  const auto mode = js(effect, "mode", "burst");
  const glm::vec3 colour = hex_colour(js(effect, "colour", "#ffd080"));
  const float height = kh(c);
  const auto body = effect.find("body");
  if (body == effect.end() || *body != false) {
    const float remain = 1.0f - ease;
    glm::vec3 scale(remain);
    if (mode == "collapse") scale = {0.88f + 0.12f * remain, std::max(0.05f, remain), 0.88f + 0.12f * remain};
    if (remain > 0.025f) c.anim.draw(glm::scale(model, scale));
  }
  const int count = (int)std::clamp(jf(effect, "particles", 8), 0.0, 24.0);
  const float spread = (float)std::clamp(jf(effect, "spread", 0.85), 0.05, 4.0);
  const float size = (float)std::clamp(jf(effect, "size", 0.125), 0.02, 0.55);
  for (int i = 0; i < count; ++i) {
    const float angle = (float)TAU * i / count + (float)c.ang;
    const float ray = (0.3f + 0.14f * (i % 4)) * spread * ease;
    const float rise = mode == "collapse" ? 0.1f + sinf(life * (float)PI) * 0.12f : height * (0.3f + 0.55f * ease);
    const glm::vec3 at = c.p + glm::vec3(cosf(angle) * ray, rise + 0.065f * (i % 3), sinf(angle) * ray);
    const float shape = size * (1.0f - life) * (0.75f + 0.10f * (i % 4));
    const auto piece = glm::rotate(glm::translate(glm::mat4(1), at), angle + ease * 2.4f, UP3);
    glow_box(glm::scale(piece, glm::vec3(shape, shape * (mode == "vanish" ? 2.0f : 1.0f), shape)), colour, white);
  }
}

void Mobs::render() const {
  GLuint white = box ? box->_white : arena->white;
  for (auto& cp : live) {
    const Mob& c = *cp;
    if (Map::hidden(_g(), c.p)) continue; // maps_radar_fog: out of sight under the record's fog.hide_world
    glm::mat4 m = node_of(c);
    if (c.mode == "dead" && c.pending.contains("death_fx")) {
      draw_defeat(c, c.pending["death_fx"], m, white);
      continue;
    }
    c.anim.draw(m);
    if ((c.glow_made && c.glow) || c.fx.flames()) { // a few flickering flame boxes round the upper body
      glm::vec3 gp = UP3 * kh(c) * 0.6f;
      for (int i = 0; i < 4; i++) {
        glm::vec3 fp = glm::vec3(0.18f * cosf(i * 1.6f), kh(c) * 0.3f + 0.15f * i, 0.18f * sinf(i * 1.6f)) - gp;
        float fl = 0.7f + 0.5f * fabsf(sinf((box ? box->clock : arena->clock) * 9.0f + i * 2.1f));
        glow_box(glm::scale(glm::translate(m, gp + fp), glm::vec3(fl * 0.16f)), hex_colour(i % 2 == 0 ? "#ff7a20" : "#ffd040"), white);
      }
    }
    if (!c.held.empty()) { // the one thing a carrier holds, over its head
      const Item* it = box ? box->item(c.held) : nullptr;
      Material mat;
      mat.tex = it ? it->face.tex : white, mat.unsnapped = true;
      ps1_draw(godot_mesh(false, 0), mat, glm::scale(glm::translate(m, UP3 * (kh(c) / c.k()["scale3"][1].get<float>() + 0.3f)), glm::vec3(0.4f)));
    }
  }
  for (auto& b : bolts) {
    glm::vec3 n = normalized(b.v);
    glow_box(glm::scale(looking_at(b.p, b.v, fabsf(n.y) < 0.99f ? UP3 : glm::vec3(1, 0, 0)), {0.1f, 0.1f, 0.8f}), hex_colour("#f4ecd4"), white);
  }
  Boss::render(*this, white); // telegraph rings, a shut arena
  if (cover) cover->render(white); // cover_shooting: the cover walls (cover.h)
  if (bots) bots->render(*this, white); // health pickups, team marks, the bots' guns (bots.h)
  for (auto& p : _puffs) if (!fx_draw("fx_puff", p.at, p.t)) glow_box(glm::scale(glm::translate(glm::mat4(1), p.at), glm::vec3(0.35f * (1.0f + (float)p.t * 4.0f))), {0.85f, 0.85f, 0.9f}, white); // the effect model when there is one (world.h)
}

// ---------- a live rebuild keeps them ----------
static Json v3j(glm::vec3 v) { return {v.x, v.y, v.z}; }
static glm::vec3 jv3(const Json& j) { return {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()}; }
static Json c3j(glm::ivec3 c) { return {c.x, c.y, c.z}; }
static glm::ivec3 jc3(const Json& j) { return {j[0].get<int>(), j[1].get<int>(), j[2].get<int>()}; }

Json Mobs::save() const {
  Json out = Json::array();
  for (auto& cp : live) {
    const Mob& c = *cp;
    int target = -1;
    for (size_t i = 0; i < live.size(); i++)
      if (live[i] == c.target) target = (int)i;
    Json cd = Json::object();
    for (auto& [k, v] : c.cd) cd[k] = v;
    out.push_back({{"name", c.name}, {"d", {c.hp, c.t, c.cool, c.angry, c.burn, c.wind, c.land_t, c.dive_t, c.ang, c.tp_cd, c.take_t, c.day_t, c.sun_t, c.look_t, c.unseen}},
                   {"v", {v3j(c.p), v3j(c.v), v3j(c.dir), v3j(c.face), v3j(c.land_at), v3j(c.dive_to), v3j(c.up), v3j(c.base_scale), v3j(c.scale), v3j(c.at)}},
                   {"q", {c.q.w, c.q.x, c.q.y, c.q.z}}, {"mode", c.mode}, {"held", c.held},
                   {"b", {c.floor, c.tame, c.seen, c.hit, c.glow, c.glow_made}}, {"fed", c.fed}, {"target", target},
                   {"home", {c.home.set, c3j(c.home.spot), c3j(c.home.door), c3j(c.home.side), v3j(c.home.center)}}, {"pending", c.pending}, {"cd", cd},
                   {"anim", Json::parse(c.anim.save().dump())}});
    if(c.studio_ai.is_object()) out.back()["studio_ai"]=c.studio_ai;
    if (!c.fx.empty()) out.back()["fx"] = c.fx.save(); // only while one is on
    if (!c.look.is_null()) out.back()["look"] = c.look;
    if (c.fight) out.back()["boss"] = Boss::save(*this, c);
  }
  Json bs = Json::array(), ps = Json::array();
  for (auto& b : bolts) bs.push_back(b.fall == 4 && b.life == 3 ? Json{v3j(b.p), v3j(b.v), v3j(b.from), b.t, b.dmg, b.lethal} : Json{v3j(b.p), v3j(b.v), v3j(b.from), b.t, b.dmg, b.lethal, b.fall, b.life});
  for (auto& p : _puffs) ps.push_back({v3j(p.at), p.t});
  return {{"live", out}, {"bolts", bs}, {"puffs", ps}, {"rng", {std::to_string(rng.state), std::to_string(rng.inc)}}, {"spawn_t", _spawn_t}};
}

void Mobs::load(const Json& j) {
  if (!j.is_object()) return;
  live.clear(), bolts.clear(), _puffs.clear();
  std::vector<int> targets;
  for (auto& s : j["live"]) {
    MobP c = spawn(s["name"], jv3(s["v"][0]));
    if (!c) continue;
    if (s.contains("look")) dress(*c, s["look"]);
    double* d[] = {&c->hp, &c->t, &c->cool, &c->angry, &c->burn, &c->wind, &c->land_t, &c->dive_t, &c->ang, &c->tp_cd, &c->take_t, &c->day_t, &c->sun_t, &c->look_t, &c->unseen};
    for (int i = 0; i < 15; i++) *d[i] = s["d"][i];
    glm::vec3* v[] = {&c->p, &c->v, &c->dir, &c->face, &c->land_at, &c->dive_to, &c->up, &c->base_scale, &c->scale, &c->at};
    for (int i = 0; i < 10; i++) *v[i] = jv3(s["v"][i]);
    c->q = glm::quat(s["q"][0], s["q"][1], s["q"][2], s["q"][3]);
    c->mode = s["mode"], c->held = s["held"];
    bool* b[] = {&c->floor, &c->tame, &c->seen, &c->hit, &c->glow, &c->glow_made};
    for (int i = 0; i < 6; i++) *b[i] = s["b"][i];
    c->fed = s["fed"];
    const Json& h = s["home"];
    c->home = {jc3(h[1]), jc3(h[2]), jc3(h[3]), jv3(h[4]), h[0].get<bool>()};
    c->pending = s["pending"];
    for (auto& [k, x] : s["cd"].items()) c->cd[k] = x;
    c->anim.load(json::parse(s["anim"].dump()));
    if(s.contains("studio_ai")) c->studio_ai=s["studio_ai"];
    if (s.contains("fx")) Fx::own(*this, *c), c->fx.load(s["fx"]);
    targets.push_back(s["target"]);
  }
  for (size_t i = 0; i < live.size() && i < targets.size(); i++)
    if (targets[i] >= 0 && targets[i] < (int)live.size()) live[i]->target = live[targets[i]];
  Boss::load(*this, j);
  for (auto& b : j["bolts"]) bolts.push_back({jv3(b[0]), jv3(b[1]), jv3(b[2]), b[3].get<double>(), b[4].get<int>(), b[5].get<bool>(), b.size() > 7 ? b[6].get<float>() : 4.0f, b.size() > 7 ? b[7].get<double>() : 3.0});
  for (auto& p : j["puffs"]) _puffs.push_back({jv3(p[0]), p[1].get<double>()});
  rng.state = std::stoull(j["rng"][0].get<std::string>()), rng.inc = std::stoull(j["rng"][1].get<std::string>());
  _spawn_t = j["spawn_t"];
}
