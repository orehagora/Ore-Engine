// guns_hitscan_projectile (guns.h): the weapon kinds, firing, reloads, shots in flight, blasts, pickups, the
// auto-player's use of them, the HUD and the placeholder boxes. The world queries are the creatures' own (Mobs::_g,
// _life, _blocked, pick, hurt), so the same code runs in the block sandbox and the walking sim's arena.
#include "guns.h"
#include "units/sound_feedback.h"
#include "traverse.h"
#include "pace.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "ps1.h"
void hand_arm(const Game& g, const glm::mat4& arm, float light, GLuint white, bool fist); // hand.cpp
#include "ui_kit.h"
#include "hud.h"
#include "match.h"
#include "melee.h"
#include "physics.h"
#include "orbit.h"
#include "stance.h"
#include "flight.h"
#include "bots.h"
#include "cover.h"
#include "stealth.h"
#include "extras_c.h"
#include "tactical.h"
#include "extras_i.h"
#include "extras_h.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
glm::mat4 camera(const Game& g); // main.cpp: the camera's pose
static float kh(const Mob& c) { return c.k()["h"].get<float>(); }
static float kr(const Mob& c) { return c.k()["r"].get<float>(); }
static std::string name_of(const Mob& c) { return json_get(c.k(), "called", c.name).get<std::string>(); }
static float jf(const Json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static void bump(Mobs* m, const char* k, int n = 1) {
  if (!m || n == 0) return;
  Json& s = m->_stats();
  s[k] = (s.contains(k) && s[k].is_number() ? s[k].get<int>() : 0) + n;
}

const GunKind::Zone& GunKind::zone(float share) const {
  for (auto& z : zones)
    if (share >= z.from) return z;
  return zones.back();
}

// A kind's numbers from j, what j leaves out kept (a level's entry goes over the kind this way).
static void read_kind(GunKind& k, const Json& j) {
  k.name = json_get(j, "name", k.name).get<std::string>(), k.mode = json_get(j, "mode", k.mode).get<std::string>();
  k.ammo = json_get(j, "ammo", k.ammo).get<std::string>(), k.colour = json_get(j, "colour", k.colour).get<std::string>(), k.effect = json_get(j, "effect", k.effect);
  k.held_glb = json_get(j, "held_glb", k.held_glb).get<std::string>();
  k.pickup_glb = json_get(j, "pickup_glb", k.pickup_glb).get<std::string>();
  k.sfx = json_get(j, "sfx", k.sfx).get<std::string>();
  if (j.contains("sheet")) { // a later file drop of the gun's own sheet is taken with no change here
    k.sheet = "";
    for (auto& f : j["sheet"].is_array() ? j["sheet"] : Json::array({j["sheet"]}))
      if (f.is_string() && std::filesystem::exists(res_path(f.get<std::string>()))) { k.sheet = f.get<std::string>(); break; }
  }
  float* f[] = {&k.dmg, &k.rpm, &k.spread, &k.bloom, &k.bloom_max, &k.recover, &k.move_add, &k.air_add, &k.first_mul, &k.range, &k.near, &k.far_mul,
                &k.reload, &k.draw, &k.kick, &k.kick_yaw, &k.kick_back, &k.speed, &k.gravity, &k.bounce, &k.fuse, &k.blast, &k.blast_dmg, &k.size};
  const char* n[] = {"dmg", "rpm", "spread", "bloom", "bloom_max", "recover", "move_add", "air_add", "first_mul", "range", "near", "far_mul",
                     "reload", "draw", "kick", "kick_yaw", "kick_back", "speed", "gravity", "bounce", "fuse", "blast", "blast_dmg", "size"};
  for (int i = 0; i < 24; i++) *f[i] = jf(j, n[i], *f[i]);
  k.move_deadzone = std::clamp(jf(j, "move_deadzone", k.move_deadzone), 0.0f, 3.99f);
  k.step_falloff = json_get(j, "step_falloff", k.step_falloff).get<bool>();
  k.pellets = (int)jf(j, "pellets", (float)k.pellets), k.pierce = std::max(1, (int)jf(j, "pierce", (float)k.pierce)), k.mag = (int)jf(j, "mag", (float)k.mag), k.burst = (int)jf(j, "burst", (float)k.burst);
  k.thrown = json_get(j, "thrown", k.thrown).get<bool>(), k.self = json_get(j, "self", k.self).get<bool>();
  k.crouch_mul = jf(j, "crouch_mul", k.crouch_mul), k.zoom = jf(j, "zoom", k.zoom), k.pattern_reset = jf(j, "pattern_reset", k.pattern_reset);
  if (j.contains("pattern") && j["pattern"].is_array()) {
    k.pattern.clear();
    for (auto& p : j["pattern"]) if (p.is_array() && p.size() >= 2) k.pattern.push_back({p[0].get<float>(), p[1].get<float>()});
  }
  k.rpm = std::max(k.rpm, 1.0f);
  if (j.contains("zones")) {
    k.zones.clear();
    for (auto& z : j["zones"]) k.zones.push_back({z[0].get<std::string>(), z[1].get<float>(), z[2].get<float>()});
  }
  k.hold_kick = json_get(j, "hold_kick", k.hold_kick).get<bool>();
  k.burst_alt = json_get(j, "burst_alt", k.burst_alt).get<bool>();
  k.reserve = (int)jf(j, "reserve", (float)k.reserve), k.slot = (int)jf(j, "slot", (float)k.slot), k.pattern_fixed = (int)jf(j, "pattern_fixed", (float)k.pattern_fixed);
  k.armor_pen = jf(j, "armor_pen", k.armor_pen), k.pen_power = jf(j, "pen_power", k.pen_power), k.kill = jf(j, "kill", k.kill);
  k.speed_mps = jf(j, "speed_mps", k.speed_mps), k.pattern_jitter = jf(j, "pattern_jitter", k.pattern_jitter), k.shell_s = jf(j, "shell_s", k.shell_s);
  k.zoom_spread = jf(j, "zoom_spread", k.zoom_spread);
  if (j.contains("zooms") && j["zooms"].is_array()) {
    k.zooms.clear();
    for (auto& z : j["zooms"]) k.zooms.push_back(z.get<float>());
  }
  if (j.contains("melee")) k.melee = j["melee"];
  if (k.recover > 0 && j.contains("recover_s") && k.bloom_max > 0) k.recover = k.bloom_max / std::max(0.01f, jf(j, "recover_s", 0.3f));
}

float GunKind::melee_dmg(bool repeat, bool stab, bool back) const {
  if (!melee.is_object()) return dmg;
  if (stab) return jf(melee, back ? "back_stab" : "stab", dmg);
  return back ? jf(melee, "back", dmg) : repeat ? jf(melee, "repeat", dmg) : jf(melee, "first", dmg);
}

// game/guns.json (read once, at a loading moment) with the record's "guns" "kinds" over it.
static std::map<std::string, GunKind> read_kinds(const json& spec, Json& called) {
  static const Json file = Lib::read("res://game/guns.json", Json::object());
  Json all = json_get(file, "kinds", Json::object());
  Json mine = Json::parse(spec.value("kinds", json::object()).dump()); // kept: a range-for over a temporary's items() dangles
  for (auto& [id, k] : mine.items()) all[id] = k;
  called = json_get(file, "ammo_called", Json::object());
  std::vector<GunKind::Zone> zones;
  for (auto& z : json_get(file, "zones", Json::array())) zones.push_back({z[0].get<std::string>(), z[1].get<float>(), z[2].get<float>()});
  std::map<std::string, GunKind> out;
  for (auto& [id, j] : all.items()) {
    if (!j.is_object()) continue;
    GunKind k;
    k.id = id, k.name = to_upper(id), k.zones = zones;
    read_kind(k, j);
    if (k.zones.empty()) k.zones.push_back({"body", 0, 1});
    std::sort(k.zones.begin(), k.zones.end(), [](auto& a, auto& b) { return a.from > b.from; });
    out[id] = k;
  }
  return out;
}

static json list_or(const json& spec, const char* key) {
  static const Json file = Lib::read("res://game/guns.json", Json::object());
  return spec.contains(key) ? spec[key] : json::parse(json_get(file, key, Json()).dump());
}

void Guns::add_items(Sandbox& b, const json& rec) {
  if (!rec.contains("guns") || !rec["guns"].is_object()) return;
  static const Json file = Lib::read("res://game/guns.json", Json::object());
  Json called, shapes = json_get(file, "shapes", Json::object());
  for (auto& [id, k] : read_kinds(rec["guns"], called)) {
    for (const std::string& name : {id, k.ammo}) {
      if (name.empty() || b.items.count(name)) continue;
      Item& it = b.items[name];
      bool gun = name == id;
      it.stack = gun ? 1 : 64;
      it.face = Sandbox::_shape_icon(shapes[gun ? "gun" : k.blast > 0 ? "charge" : "rounds"], Json{{"a", gun ? k.colour : "#c8a040"}, {"h", "#d8d8d0"}});
    }
  }
}

void Guns::load(Game& g) {
  g.guns = nullptr;
  if (!g.rec.contains("guns") || !g.rec["guns"].is_object()) return;
  const json& spec = g.rec["guns"];
  auto gs = std::make_shared<Guns>();
  gs->game = &g;
  gs->kinds = read_kinds(spec, gs->called);
  const auto reload = g.rec.find("ammo_clip_reload");
  if (reload != g.rec.end()) {
    if (reload->is_boolean()) gs->magazines = reload->get<bool>();
    if (reload->is_object()) {
      gs->manual_reload = reload->value("manual", true);
      gs->empty_reload = reload->value("on_empty", true);
      const auto kinds = reload->find("kinds");
      if (kinds != reload->end() && kinds->is_object())
        for (const auto& [id, rule] : kinds->items()) {
          if (!rule.is_object() || !gs->kinds.count(id)) continue;
          if (rule.contains("capacity") && rule["capacity"].is_number())
            gs->clip_sizes[id] = (int)std::clamp(rule["capacity"].get<double>(), 0.0, 1000000.0);
          if (rule.contains("seconds") && rule["seconds"].is_number())
            gs->reload_times[id] = std::clamp(rule["seconds"].get<float>(), 0.001f, 3600.0f);
        }
    }
  }
  const auto timing = g.rec.find("reload_timing");
  if (gs->magazines && timing != g.rec.end() && timing->is_object()) {
    auto number = [](const json& value, float fallback, float low, float high) {
      return value.is_number() ? std::clamp(value.get<float>(), low, high) : fallback;
    };
    auto window = [&](const char* name) -> ReloadWindow {
      const auto it = timing->find(name);
      if (it == timing->end() || !it->is_array() || it->size() != 2) return {};
      return {number((*it)[0], 0, 0, 1), number((*it)[1], 0, 0, 1)};
    };
    gs->reload_good = window("good");
    gs->reload_perfect = window("perfect");
    gs->reload_quick_seconds = number(timing->value("quick_seconds", json()), 0, 0, 3600);
    gs->reload_jam_seconds = number(timing->value("jam_seconds", json()), 0, 0, 3600);
    gs->reload_bonus_damage = number(timing->value("bonus_damage", json()), 1, 1, 100);
  }
  json carry = list_or(spec, "carry"), ammo = list_or(spec, "ammo");
  if (g.box) { // bag items: put in only on a new world (a saved one has its own bag)
    if (g.box->saved.empty()) {
      for (auto& c : carry) g.box->add(c, 1);
      for (auto& [a, n] : ammo.items()) g.box->add(a, n.get<int>());
    }
  } else {
    for (auto& c : carry)
      if (gs->kinds.count(c)) gs->carry.push_back(c);
    for (auto& [a, n] : ammo.items()) gs->ammo[a] = n.get<int>();
    for (auto& p : spec.value("pickups", json::array()))
      if (p.contains("at")) gs->pickups.push_back({p.value("ammo", ""), p.value("gun", ""), p.value("n", 1), v3(p["at"])});
  }
  gs->levels = spec.value("levels", json::object()), gs->base = gs->kinds;
  gs->crouch_h = spec.value("crouch_h", 0.7f);
  if (spec.contains("auto_aim") && spec["auto_aim"].is_object())
    gs->assist = spec["auto_aim"].value("cone", 10.0f), gs->assist_range = spec["auto_aim"].value("range", 40.0f);
  json armed = spec.value("armed", json::object());
  if (Mobs* m = gs->mobs()) // creatures that fire a kind: a ranged one instead of its bolts, any other as one more data attack
    for (auto& [name, a] : armed.items())
      if (m->kinds.count(name) && a.is_object()) {
        Json& k = m->kinds[name]->k;
        Json atk = Json::parse(a.dump());
        if (!atk.contains("range")) atk["range"] = {0, 16};
        if (json_get(k, "behaviour", "").get<std::string>() == "ranged") k["gun"] = atk;
        else {
          Json list = json_get(k, "attacks", Json::array());
          list.push_back(atk);
          k["attacks"] = list;
        }
      }
  for (auto& [id, k] : gs->kinds) // D7: the sheeted models made now, at loading
    if (!k.sheet.empty()) gun_model(k.held_glb, k.sheet), gun_model(k.pickup_glb, k.sheet);
  g.guns = gs;
}

Mobs* Guns::mobs() const { return game->box ? &game->box->mobs : game->arena ? &game->arena->mobs : nullptr; }

const GunKind* Guns::cur() const {
  std::string k = game->box ? game->box->held() : sel < (int)carry.size() ? carry[sel] : "";
  auto it = kinds.find(k);
  return it == kinds.end() ? nullptr : &it->second;
}

bool Guns::unlimited_reserve(const GunKind& k) const {
  if (k.ammo.empty()) return true;
  const auto rule = game->rec.find("ammo_unlimited");
  if (rule == game->rec.end()) return false;
  if (*rule == true) return true;
  if (!rule->is_object()) return false;
  const auto kinds = rule->find("kinds");
  return kinds != rule->end() && kinds->is_array() && std::find(kinds->begin(), kinds->end(), k.id) != kinds->end();
}

int Guns::reserve(const GunKind& k) const {
  if (unlimited_reserve(k)) return 1 << 20;
  if (game->box) return game->box->count(k.ammo);
  auto it = ammo.find(k.ammo);
  return it == ammo.end() ? 0 : it->second;
}

bool Guns::spend(const GunKind& k, int n) {
  if (n <= 0 || unlimited_reserve(k)) return true;
  if (game->box) return game->box->take(k.ammo, n);
  if (reserve(k) < n) return false;
  ammo[k.ammo] -= n;
  return true;
}

int Guns::clip_size(const GunKind& k) const {
  if (!magazines) return 0;
  const auto size = clip_sizes.find(k.id);
  return size == clip_sizes.end() ? std::max(0, k.mag) : size->second;
}

float Guns::reload_seconds(const GunKind& k) const {
  if (k.shell_s > 0) {
    const auto m = mag.find(k.id);
    return k.shell_s * std::max(1, clip_size(k) - (m == mag.end() ? clip_size(k) : m->second));
  }
  const auto seconds = reload_times.find(k.id);
  return seconds == reload_times.end() ? std::max(0.001f, k.reload) : seconds->second;
}

int Guns::in_mag(const GunKind& k) { // a gun first held comes loaded
  const int capacity = clip_size(k);
  if (!capacity) return 0;
  return mag.try_emplace(k.id, capacity).first->second;
}

void Guns::begin_reload(const GunKind& k) {
  game->happened("reload", k.id); // the reload cue
  reload_t = reload_seconds(k);
  reload_attempted = false;
  reload_jammed = false;
  reload_feedback.clear();
  game->sfx("pickup_heart");
}

void Guns::finish_reload(const GunKind& k, bool perfect) {
  reload_t = 0;
  reload_jammed = false;
  boosted_rounds.erase(k.id);
  const int n = std::min(std::max(0, clip_size(k) - in_mag(k)), reserve(k));
  if (n <= 0 || !spend(k, n)) return;
  mag[k.id] += n;
  if (perfect && reload_bonus_damage > 1) boosted_rounds[k.id] = n;
}

float Guns::reload_progress(const GunKind& k) const {
  return std::clamp(1.0f - (float)(reload_t / reload_seconds(k)), 0.0f, 1.0f);
}

void Guns::attempt_reload(const GunKind& k) {
  if (reload_attempted || (reload_good.start >= reload_good.end && reload_perfect.start >= reload_perfect.end)) return;
  reload_attempted = true;
  const float progress = reload_progress(k);
  if (reload_perfect.contains(progress)) {
    finish_reload(k, true);
    reload_feedback = "PERFECT";
  } else if (reload_good.contains(progress)) {
    if (reload_quick_seconds == 0) finish_reload(k);
    else reload_t = std::min(reload_t, (double)reload_quick_seconds);
    reload_feedback = "QUICK";
  } else if (reload_jam_seconds > 0) {
    reload_t += reload_jam_seconds;
    reload_jammed = true;
    _left = 0;
    reload_feedback = "JAMMED";
  }
  reload_feedback_until = clock + 1;
}

void Guns::pick(int slot) {
  if (slot < 0 || slot >= (int)carry.size() || slot == sel) return;
  last_sel = sel, sel = slot; // the change is seen by tick (draw time, the reload stops)
}

float GunKind::movement_spread(glm::vec3 velocity, bool airborne) const {
  if (airborne && move_deadzone > 0) return air_add;
  const float speed = glm::length(glm::vec2(velocity.x, velocity.z));
  const float movement = std::clamp((speed - move_deadzone) / (4.0f - move_deadzone), 0.0f, 1.0f) * move_add;
  return movement + (airborne ? air_add : 0.0f);
}

static float stance_spread(const Game& g) {
  if (!g.stance || g.stance->now != "prone") return 1.0f;
  const auto rule = g.rec.find("prone");
  if (rule == g.rec.end() || !rule->is_object()) return 1.0f;
  const auto scale = rule->find("aim_scale");
  return scale != rule->end() && scale->is_number() ? std::max(0.0f, scale->get<float>()) : 1.0f;
}

// The shot's start and direction: the one place the aim comes from. With an orbit camera (orbit.h): from the eyes to
// what its reticle is on (aim_at), so third person shoots where the picture's middle points.
void gun_aim(const Game& g, glm::vec3& from, glm::vec3& dir, float range) {
  from = g.box ? g.box->eye() : g.player.position + UP * Game::EYE;
  if (!g.box && g.stance) {
    if (g.stance->now == "prone" && g.rec.contains("prone") && g.rec["prone"] != false)
      from.y = g.player.position.y + g.stance->eye(Game::EYE);
    if (g.fp && (!g.orbit || g.orbit->first_person()) && std::abs(g.stance->lean) > 0.001f &&
        g.rec.contains("lean_peek") && g.rec["lean_peek"] != false)
      from = glm::vec3(stance_camera(g, glm::mat4(1))[3]);
  }
  if (fly_gun(g, from, dir)) return; // mounted on a flying craft: from its nose (flight.h)
  if (g.orbit && g.orbit->aims_through_camera())
    if (glm::vec3 to = aim_at(g, range).point - from; glm::length(to) > 1e-3f) return void(dir = glm::normalize(to));
  if (g.box) return void(dir = g.box->aim());
  float y = g.fp ? g.yaw : g.body_yaw, p = g.pitch;
  dir = g.fp ? glm::vec3(-sinf(y) * cosf(p), sinf(p), -cosf(y) * cosf(p)) : glm::vec3(sinf(y) * cosf(p), sinf(p), cosf(y) * cosf(p)); // third person: where the body faces
}

glm::vec3 Guns::step(glm::vec3 want, float delta) {
  if (game->ai) {
    if (game->stealth && game->stealth->quiet_for(*game)) {
      trigger = reload_key = false;
      _left = 0;
      doing.clear();
    } else {
      want = _bot(want);
      const GunKind* k = cur();
      if (k && k->id == _held && reload_t > 0) {
        const ReloadWindow& window = reload_perfect.start < reload_perfect.end ? reload_perfect : reload_good;
        if (window.start < window.end) {
          const float progress = reload_progress(*k) + delta / reload_seconds(*k);
          reload_key = !reload_attempted && !_r_was && window.contains(progress) &&
                       progress >= (window.start + window.end) * 0.5f;
        }
      }
    }
  }
  if (game->ai && game->pace && game->pace->holding) trigger = false; // human pace: not yet reacted, or a miss (pace.h)
  tick(delta);
  return want;
}

void Guns::tick(float delta) {
  Game& g = *game;
  double dt = delta;
  clock += dt, hit_t -= dt;
  for (int i = (int)lines.size() - 1; i >= 0; i--)
    if ((lines[i].t -= dt) <= 0) lines.erase(lines.begin() + i);
  Survival* life = g.box ? &g.box->life : g.arena ? &g.arena->life : nullptr;
  const GunKind* k = cur();
  if ((k ? k->id : "") != _held) {
    if (k) g.happened("weapon_draw", k->id); // the weapon_draw cue
    draw_t = k ? k->draw : 0;
    reload_t = 0;
    reload_jammed = false;
    _left = 0;
    reload_feedback.clear();
  }
  _held = k ? k->id : "";
  if (g.box && g.ai && g.box->bot.task != "fight" && g.box->bot.task != "hunt") k = nullptr; // the auto-player digs and chops with a gun in hand as with a bare one
  if (g.box) trigger = g.box->mining && k && !(g.ai && k->mode != "auto" && _was), g.box->mining = g.box->mining && !k; // a held gun takes the mine button (the auto-player's held button is a press each other step)
  else if (!g.ai) trigger = k && g.arena && g.arena->swing && !g.typing;
  if (k && g.arena) g.arena->swing = false; // the left button fires, not the bare hit (F still hits)
  if (!g.ai && g.keys && !g.typing) {
    reload_key = g.held("reload");
    if (!g.box)
      for (int i = 0; i < 5; i++) // the key table's gun slots (1-5; not while an offer or the panel has them)
        if (g.press("gun_slot", i)) {
          int to = i < (int)carry.size() ? i : -1;
          for (int c = 0; c < (int)carry.size(); c++)
            if (kinds.count(carry[c]) && kinds[carry[c]].slot > 0) { to = -1; break; }
          for (int c = 0; c < (int)carry.size() && to < 0; c++)
            if (kinds.count(carry[c]) && kinds[carry[c]].slot == i + 1) to = c;
          pick(to);
        }
    if (g.tac && !g.tac->ability_keys && g.press("last_weapon", 0) && last_sel >= 0 && last_sel < (int)carry.size()) pick(last_sel);
  }
  // the recoil eases back, the spread recovers
  float back = (k && k->hold_kick && clock - _shot_t < k->pattern_reset ? 0.0f : (k ? k->kick_back : 8.0f)) * delta, d = (float)std::min(kick, (double)back);
  kick -= d, g.pitch = std::clamp(g.pitch - glm::radians(d), glm::radians(-80.0f), glm::radians(80.0f));
  float dy = (float)std::clamp(kick_yaw, -(double)back, (double)back);
  kick_yaw -= dy, g.yaw -= glm::radians(dy);
  if (clock - _shot_t > (k ? 60.0 / k->rpm : 0.0) + 0.15) bloom = std::max(0.0, bloom - (k ? k->recover : 8.0f) * dt); // recovers once the shooting stops
  bool can = k && g.state == "play" && (!life || (!life->dead && life->fx.can_act()));
  if (can) {
    const GunKind& K = *k;
    const int capacity = clip_size(K);
    if (draw_t > 0) draw_t -= dt;
    if (!capacity) {
      reload_t = 0;
      reload_jammed = false;
      boosted_rounds.erase(K.id);
    }
    const bool was_reloading = reload_t > 0;
    if (was_reloading && (reload_t -= dt) <= 0) finish_reload(K);
    const bool rpress = reload_key && !_r_was;
    if (rpress && reload_t > 0) attempt_reload(K);
    if (manual_reload && rpress && !was_reloading && capacity > 0 && in_mag(K) < capacity && reserve(K) > 0)
      begin_reload(K);
    const bool alt = !g.ai && g.xh && g.xh->mouse_ads;
    if (K.burst_alt && alt && !alt_was) burst_on = !burst_on, g.happened("burst_mode", burst_on ? "burst" : "auto");
    alt_was = alt;
    const bool burst = K.mode == "burst" || (K.burst_alt && burst_on);
    if (trigger && !_was && !reload_jammed) _left = burst ? K.burst : 1;
    if (K.mode == "auto" && !burst) _left = trigger ? 1 : 0;
    if (!trigger && _left == 0) _first = 1;
    double period = 60.0 / K.rpm * Xc::gun_period(g); // extras_c: dual wield halves it
    int shots = 0; // at most 2 a step: a stall never empties a magazine at once
    while (_left > 0 && draw_t <= 0 && reload_t <= 0 && next_t <= clock + 1e-9 && shots < 2 && Xc::gun_can(g) && Tac::may_fire(g, nullptr, K.id)) { // tactical.h: detained, phased, jammed // extras_c: an overheated gun waits
      if (capacity > 0 && in_mag(K) == 0) {
        if (trigger && !_was) g.happened("dry_fire", K.id); // the dry_fire cue: the trigger on an empty magazine
        if (empty_reload && reserve(K) > 0) begin_reload(K);
        _left = 0;
        break;
      }
      if (capacity == 0 && !spend(K, 1)) { _left = 0; break; } // no magazine: each shot or throw from the ammo
      if (capacity > 0 && --mag[K.id] == 0 && empty_reload && reserve(K) > 0) {
        const auto rule = g.rec.find("ammo_clip_reload");
        if (rule != g.rec.end() && rule->is_object() && rule->value("auto_after_last_shot", false))
          begin_reload(K);
      }
      if (next_t < clock - dt) next_t = clock; // idle: the timer starts again; firing: the remainder is kept (900 rpm exact at 60 Hz)
      next_t += period;
      glm::vec3 from, dir;
      gun_aim(g, from, dir, K.range);
      if (Mobs* ms = mobs(); ms && assist > 0) { // auto-aim: the hostile creature in sight nearest the aim line, within the cone
        float best = cosf(glm::radians(assist));
        glm::vec3 to = dir;
        for (auto& c : ms->live) {
          if (c->hp <= 0 || !ms->hostile(*c)) continue;
          glm::vec3 at = c->p + UP * (kh(*c) * 0.5f), d = at - from;
          float l = glm::length(d), cs = l > 0.5f ? glm::dot(d / l, dir) : -1;
          if (cs > best && l <= std::min(K.range, assist_range) && clear(from, at)) best = cs, to = d / l;
        }
        dir = to;
      }
      glm::vec3 vel = g.box ? g.box->vel : g.player.velocity;
      bool air = g.box ? !g.box->on_floor : !g.player.on_floor;
      float cone = (K.spread + (float)bloom + K.movement_spread(vel, air)) * (_first ? K.first_mul : 1.0f);
      cone *= stance_spread(g) * (g.stance && g.stance->now == "crouch" ? K.crouch_mul : 1.0f);
      if (!K.zooms.empty() && K.zoom_spread >= 0 && g.xh && g.xh->ads > 0.5f) cone = K.zoom_spread + K.movement_spread(vel, air);
      if (Cover* cv = Cover::of(g)) cone += cv->blind_shot(g); // cover_shooting: blind fire from cover
      float mul = life ? (float)life->fx.mul("damage") : 1.0f;
      if (K.melee.is_object()) {
        const bool repeat = clock - swing_t < jf(K.melee, "repeat_s", 0.4f) + 60.0 / K.rpm;
        bool back = false;
        if (Mobs* ms = mobs())
          for (auto& c : ms->live)
            if (c->mode != "dead" && c->brain && glm::distance(c->p, g.player.position) < jf(K.melee, "reach", 1.5f) + 0.5f) {
              const glm::vec3 to = normalized(glm::vec3(c->p.x - g.player.position.x, 0, c->p.z - g.player.position.z));
              back = glm::dot(glm::vec3(sinf(c->brain->yaw), 0, cosf(c->brain->yaw)), to) > cosf(glm::radians(jf(K.melee, "back_deg", 120) * 0.5f));
            }
        mul *= K.melee_dmg(repeat, false, back) / std::max(1.0f, K.dmg);
        swing_t = clock;
      }
      float bonus = 1.0f;
      const auto boosted = boosted_rounds.find(K.id);
      if (boosted != boosted_rounds.end()) {
        bonus = reload_bonus_damage;
        if (--boosted->second <= 0) boosted_rounds.erase(boosted);
      }
      fire(K, from, dir, nullptr, cone, mul * bonus, bonus);
      Xc::gun_fired(g, _first); // extras_c: heat, the second hand
      bloom =std::min((double)K.bloom_max, bloom + K.bloom);
      if (!K.pattern.empty()) { // the same climb every spray: up first, then side to side (the second half repeats)
        if (_first || clock - _shot_t > K.pattern_reset) spray = 0;
        glm::vec2 p = K.pattern_at(spray);
        if (K.pattern_jitter > 0 && spray >= K.pattern_fixed) p.y += (rng.randf() - 0.5f) * (2 * K.pattern_jitter);
        spray++, kick += p.x, kick_yaw += p.y;
        g.pitch = std::clamp(g.pitch + glm::radians(p.x), glm::radians(-80.0f), glm::radians(80.0f)), g.yaw += glm::radians(p.y);
      } else {
        kick += K.kick, kick_yaw += K.kick_yaw * (rng.randf() < 0.5f ? -1 : 1);
        g.pitch = std::clamp(g.pitch + glm::radians(K.kick), glm::radians(-80.0f), glm::radians(80.0f)), g.yaw += glm::radians(K.kick_yaw);
      }
      _first = 0, shots++, _shot_t = clock;
      if (K.mode != "auto" || burst) _left--;
      bump(mobs(), "shots");
    }
  }
  _was = trigger, _r_was = reload_key;
  _fly(dt);
  glm::vec3 me = g.player.position;
  for (int i = (int)pickups.size() - 1; i >= 0; i--) { // walked over (the walking sim; the sandbox's are bag items)
    Pickup& p = pickups[i];
    if (life && life->dead) break;
    if (glm::length(glm::vec2(p.at.x - me.x, p.at.z - me.z)) > 1.4f || fabsf(p.at.y - me.y) > 2.0f) continue;
    if (!p.gun.empty() && pick_by_key) continue; // tactical.h: a floor gun is taken with the use key
    if (!p.ammo.empty()) ammo[p.ammo] += p.n;
    if (!p.gun.empty() && kinds.count(p.gun) && std::find(carry.begin(), carry.end(), p.gun) == carry.end()) carry.push_back(p.gun);
    g.sfx("pickup_coin");
    g.happened("pickup", p.gun.empty() ? p.ammo : p.gun);
    pickups.erase(pickups.begin() + i);
  }
}

Guns::Projectiles::Projectiles() {
  for (size_t i = 0; i < order.size(); ++i) order[i] = (uint8_t)i;
}

Guns::Shot* Guns::Projectiles::acquire() {
  return count == capacity ? nullptr : &slots[order[count++]];
}

void Guns::Projectiles::release(size_t i) {
  const uint8_t slot = order[i];
  --count;
  std::move(order.begin() + i + 1, order.begin() + count + 1, order.begin() + i);
  order[count] = slot;
}

void Guns::fire(const GunKind& k, glm::vec3 from, glm::vec3 dir, const Mob* by, float cone, float mul, float projectile_mul) {
  glm::vec3 right = normalized(glm::cross(dir, fabsf(dir.y) < 0.99f ? UP : glm::vec3(1, 0, 0))), up = glm::cross(right, dir);
  for (int p = 0; p < k.pellets; p++) {
    float ox = (rng.randf() - 0.5f) * rng.randf() * cone * 2, oy = (rng.randf() - 0.5f) * rng.randf() * cone * 2; // peaked, never over the cone
    glm::vec3 d = normalized(dir + right * tanf(glm::radians(ox)) + up * tanf(glm::radians(oy)));
    if (k.speed <= 0) trace(k, from, d, by, mul, p == 0);
    else if (Shot* shot = flying.acquire()) {
      shot->p = from + d * 0.5f;
      shot->v = d * k.speed;
      shot->at = from;
      shot->kind = k.id;
      shot->t = 0;
      shot->bounces = 0;
      shot->by = by;
      shot->rest = false;
      shot->mul = projectile_mul;
    }
  }
  const std::string bang = k.thrown ? "swing" : k.sfx.empty() ? "shoot" : k.sfx; // a gun's own class of shot ("sfx")
  if (by) game->sfx_at(bang, from); // another's shot: placed (positional_audio)
  else game->sfx(bang);
}

float Guns::wall(glm::vec3 from, glm::vec3 dir, float len) const {
  if (game->box) {
    Voxel::Hit h = game->box->vox.ray(from, dir, len);
    return h.id >= 0 ? std::min(h.t, len) : len;
  }
  Mobs* m = mobs();
  if (!m) return len;
  for (float t = 0.1f; t < len; t += 0.15f) // shortcut: 15 cm steps through the arena's boxes; a ray test per box if thin walls slip through
    if (m->_blocked(from + dir * t)) return t;
  return len;
}

bool Guns::clear(glm::vec3 a, glm::vec3 b) const {
  float len = glm::distance(a, b);
  return len < 0.01f || wall(a, (b - a) / len, len) >= len - 0.01f;
}

void Guns::hurt_at(const GunKind& k, const MobP& c, glm::vec3 at, glm::vec3 from, float dmg, bool knock, bool mine) {
  Mobs* m = mobs();
  const GunKind::Zone& z = k.zone((at.y - c->p.y) / std::max(0.1f, kh(*c)));
  bool was = c->mode != "dead";
  std::string id = k.id; // k may change below (a level gained)
  const bool shielded = c->brain && c->hp > c->brain->max_hp;
  head_last[c.get()] = z.name == "head";
  float body = dmg * z.mul;
  if (game->tac && game->match && c->seat >= 0) body = game->tac->soak(c->seat, z.name, body, k.armor_pen);
  m->hurt(c, body, from, knock);
  if (!k.effect.is_null() && c->mode != "dead") Fx::own(*m, *c), c->fx.apply(k.effect, "gun");
  if (!mine) return;
  game->happened("gun_hit", shielded ? z.name + " shield" : z.name); // hit_confirm, headshot_hit, shield_hit cues
  const bool killed = was && c->mode == "dead";
  const json hm = game->rec.value("hit_marks", json::object());
  hit_kind = killed ? 2 : z.name == "head" ? 1 : 0;
  hit_t = hm.value(killed ? "kill_secs" : "secs", 0.15);
  bump(m, "hits");
  if (z.name == "head") bump(m, "head");
  if (was && c->mode == "dead" && levels.contains(id)) { // a kill with it: the next level once its "kills" are reached
    int lv = level.count(id) ? level[id] : 1;
    kills[id]++;
    const json& next = levels[id].is_array() && lv - 1 < (int)levels[id].size() ? levels[id][lv - 1] : json();
    if (next.is_object() && next.contains("kills") && kills[id] >= next["kills"].get<int>()) level_up(id);
  }
}

// One instant shot: every body on the ray in order, through `pierce` of them, the first wall stops it. A creature's
// shot (by) can hit the player and never itself.
void Guns::trace(const GunKind& k, glm::vec3 from, glm::vec3 dir, const Mob* by, float mul, bool knock) {
  Mobs* m = mobs();
  if (m) m->hitter = by ? by->seat : -1; // match.h: a seat's shot counts as that seat's (its team, the kill)
  struct Hit { float t; MobP c; };
  std::vector<Hit> hits;
  if (m)
    for (auto& c : m->live) {
      if (c.get() == by || c->mode == "dead" || !Bots::may_hit(*m, by, c.get()) || Cover::hidden(*m, c.get(), from)) continue; // teams (bots.h): a shot passes its own side
      float r = kr(*c) + 0.1f;
      glm::vec3 at;
      if (ray_box(c->p - glm::vec3(r, 0, r), glm::vec3(r * 2, kh(*c) * (c->brain && c->brain->crouch ? crouch_h : 1.0f), r * 2), from, dir, at) && glm::distance(from, at) < k.range) hits.push_back({glm::distance(from, at), c});
    }
  Game& g = *game;
  Survival* life = m ? &m->_life() : nullptr;
  glm::vec3 me = g.player.position, at;
  if (by && life && !life->dead && Bots::may_hit(*m, by, nullptr) && !Cover::hidden(*m, nullptr, from) && ray_box(me - glm::vec3(0.4f, 0, 0.4f), glm::vec3(0.8f, 1.8f, 0.8f), from, dir, at) && glm::distance(from, at) < k.range)
    hits.push_back({glm::distance(from, at), nullptr});
  std::sort(hits.begin(), hits.end(), [](auto& a, auto& b) { return a.t < b.t; });
  float stop = wall(from, dir, hits.empty() || !knock ? k.range : std::min(k.range, hits.back().t + 0.05f)); // the first pellet's line is drawn to the wall
  if (!by && g.phys) stop = g.phys->shot(g, from, dir, stop, k.dmg * mul); // a breakable on the line takes the shot (physics.h)
  float through = 1, first_wall = 1e9f, prop_mul = 1, first_prop = 1e9f;
  for (int n = 0; n < 4 && g.tac && stop < k.range - 0.05f; n++) {
    float out = 0;
    const float f = g.tac->shoot_prop(g, from, dir, stop, k.dmg * mul * k.falloff(stop), out);
    if (f <= 0) break;
    first_prop = std::min(first_prop, stop), prop_mul *= f;
    stop = std::min(k.range, out + wall(from + dir * out, dir, k.range - out));
  }
  if (g.tac && k.pen_power > 0 && stop < k.range - 0.05f) {
    float out = 0;
    if (float f = g.tac->pierce(g, from, dir, stop, k.pen_power, out); f > 0) {
      first_wall = stop, through = f;
      stop = std::min(k.range, out + wall(from + dir * out, dir, k.range - out));
    }
  }
  const int shooter = g.match ? (by ? by->seat : g.match->my_seat()) : -1;
  int left = k.pierce;
  const unsigned team = g.tac && g.match ? (unsigned)(by ? by->team : g.match->my) : 2u; // tactical.h: per-team shots and hits (checks)
  if (team < 2) g.tac->team_shots[team]++;
  for (auto& h : hits) {
    if (h.t >= stop || left == 0) break;
    if (team < 2) g.tac->team_hits[team]++;
    float dmg = k.dmg * k.falloff(h.t) * mul * (h.t > first_wall ? through : 1.0f) * (h.t > first_prop ? prop_mul : 1.0f);
    if (g.tac && g.match) {
      const int victim = h.c ? h.c->seat : g.match->my_seat();
      dmg *= g.tac->team_mul(g, by ? by->team : g.match->my, victim, k.melee.is_object() ? "knife" : "bullets");
      if (shooter >= 0 && shooter < (int)g.match->seats.size()) g.match->seats[shooter].dealt += dmg;
      if (h.t > first_wall) wallbangs++;
    }
    if (h.c) wall_last[h.c.get()] = h.t > first_wall;
    else player_wall = h.t > first_wall;
    if (h.c) hurt_at(k, h.c, from + dir * h.t, from, dmg, knock && !(by && by->brain), !(by && by->brain)); // a bot's hits: no knock back (a burst would shove it off the level), not the player's stats
    else {
      const auto settings = g.rec.find("guns");
      const GunKind::Zone* z = k.zones.empty() ? nullptr : &k.zone((from.y + dir.y * h.t - me.y) / 1.8f);
      if (z && settings != g.rec.end() && settings->is_object() && settings->value("player_hit_zones", false)) dmg *= z->mul;
      player_head = z && z->name == "head";
      if (g.match && by) g.match->player_by = by->seat; // the kill's credit (match.h)
      if (life->hp > life->max_hp) g.happened("shield_hit", "you");
      if (g.tac && g.match) dmg = g.tac->soak(g.match->my_seat(), z ? z->name : "chest", dmg, k.armor_pen);
      life->hurt(std::max(1, (int)lroundf(dmg)), from);
      if (g.tac && g.tac->spec.contains("hurt_wedge")) {
        g.tac->hurt_from = from, g.tac->hurt_t = g.tac->clock;
        const glm::vec3 d = from - me;
        g.happened("damage_dir", std::to_string((int)lroundf(glm::degrees(std::remainder(atan2f(-d.x, -d.z) - g.yaw, 6.2831853f)))));
        if (g.tac->nudge_n == 0 && !g.rec.value("camera_shake", json::object()).value("reduce", false)) g.pitch += glm::radians(1.5f), g.tac->nudge_n = 4;
      }
      if (!k.effect.is_null()) life->fx.apply(k.effect, "gun"); // the same slow a hit puts on a bot ("tagged")
    }
    if (--left == 0) stop = h.t;
  }
  if (m) m->hitter = -1;
  if (left != 0 && stop < k.range - 0.05f && SoundFeedback::cue(g.rec, "bullet_impact") != "bullet_impact" && clock - impact_t[by] >= 0.08) // a wall took it (only a record that names the cue)
    impact_t[by] = clock, impacts++, g.sfx_at("bullet_impact", from + dir * stop); // at most one a shooter every 80 ms (a shotgun's pellets, a spray)
  glm::vec3 side = normalized(glm::cross(dir, UP)) * (by ? 0.0f : 0.14f); // the player's tracer leaves the gun in hand, bottom right
  if (lines.size() < 24) lines.push_back({from + dir * 0.7f + side - UP * 0.16f, from + dir * stop, 0.06});
}

void Guns::_fly(double dt) {
  Mobs* m = mobs();
  Game& g = *game;
  for (int i = (int)flying.size() - 1; i >= 0; i--) {
    Shot& s = flying[i];
    auto it = kinds.find(s.kind);
    if (it == kinds.end() || !m) { flying.release(i); continue; }
    const GunKind& k = it->second;
    s.t += dt;
    if (k.fuse > 0 && s.t >= k.fuse) {
      const glm::vec3 at = s.p;
      const Mob* by = s.by;
      const float mul = s.mul;
      flying.release(i);
      _explode(k, at, by, mul);
      continue;
    }
    if (s.rest) continue;
    s.v.y -= (float)(k.gravity * dt);
    glm::vec3 step = s.v * (float)dt, next = s.p + step;
    float len = glm::length(step);
    Mobs::Foe f = len > 0 ? m->pick(s.p, step / len, len) : Mobs::Foe{};
    if (f.c && (f.c.get() == s.by || !Bots::may_hit(*m, s.by, f.c.get()))) f = {}; // shortcut: a team-mate in the way hides a foe behind it this step
    bool me = s.by && Bots::may_hit(*m, s.by, nullptr) && fabsf(next.x - g.player.position.x) < 0.4f && fabsf(next.z - g.player.position.z) < 0.4f && next.y > g.player.position.y && next.y < g.player.position.y + 1.8f;
    if (f.c || me) { // a body: hit for the kind's damage; a blast goes off there
      const glm::vec3 at = f.c ? s.p + step / len * f.t : next, origin = s.at;
      const Mob* by = s.by;
      const float mul = s.mul;
      flying.release(i);
      if (f.c && !by) hurt_at(k, f.c, at, origin, k.dmg * mul, true);
      else if (f.c) m->hitter = by->seat, m->hurt(f.c, k.dmg * mul, at), m->hitter = -1; // match.h: the seat's own shot
      else m->_life().hurt(std::max(1, (int)lroundf(k.dmg * mul)), origin);
      if (k.blast > 0) _explode(k, at, by, mul);
      continue;
    }
    if (m->_blocked(next)) {
      if (k.fuse <= 0) { // goes off (or stops) where it meets the wall
        const glm::vec3 at = s.p;
        const Mob* by = s.by;
        const float mul = s.mul;
        flying.release(i);
        if (k.blast > 0) _explode(k, at, by, mul);
        continue;
      }
      const bool slow = bounce([m](glm::vec3 q) { return m->_blocked(q); }, s.p, s.v, step, k.bounce);
      if (++s.bounces >= 6 || slow) s.rest = true, s.v = glm::vec3(0);
      continue;
    }
    s.p = next;
    if (glm::distance(s.p, s.at) > k.range || s.t > 12) flying.release(i);
  }
}

void Guns::_explode(const GunKind& k, glm::vec3 at, const Mob* by, float mul) {
  Mobs* m = mobs();
  if (!m || k.blast <= 0) return;
  const bool ff = game->match && game->match->spec.value("friendly_fire", false); // match.h: a seat's blast spares its own team, as its shots do
  m->hitter = by ? by->seat : -1; // match.h: the blast counts as its shooter's (team, kill)
  int n = gun_blast(*m, at, k.blast, k.blast_dmg * mul, false, by ? (!game->match || by->team != game->match->my || ff) : k.self, true, k.effect);
  m->hitter = -1;
  if (!by) bump(m, "blasted", n);
  if (!by && game->phys) game->phys->hit_in(*game, at, k.blast, k.blast_dmg * mul); // breakables in it (physics.h)
}

int gun_blast(Mobs& m, glm::vec3 at, float radius, float dmg, bool flat, bool player, bool walls, const Json& effect) {
  Game& g = m._g();
  auto seen = [&](glm::vec3 to) { // nothing solid between the blast and the body
    float len = glm::distance(at, to);
    for (float t = 0.3f; t < len - 0.2f; t += 0.25f)
      if (m._blocked(at + (to - at) * (t / len))) return false;
    return true;
  };
  int n = 0;
  for (auto o : std::vector<MobP>(m.live)) {
    if (o->mode == "dead") continue;
    glm::vec3 mid = o->p + UP * kh(*o) * 0.5f;
    float d = glm::distance(mid, at) - kr(*o);
    if (d >= radius || (walls && !seen(mid))) continue;
    float f = flat ? 1.0f : powf(1.0f - std::max(0.0f, d) / radius, 2.0f);
    m.hurt(o, dmg * f, at);
    if (!effect.is_null() && o->mode != "dead") Fx::own(m, *o), o->fx.apply(effect, "blast");
    n++;
  }
  Survival& life = m._life();
  glm::vec3 chest = g.player.position + UP * 0.9f;
  float d = glm::distance(chest, at) - 0.3f;
  if (g.xi) g.xi->jolt("blast", d); // a blast near the player shakes the picture (extras_i camera_shake "blasts")
  if (player && !life.dead && d < radius && (!walls || seen(chest)))
    if (int hp = (int)lroundf(dmg * (flat ? 1.0f : powf(1.0f - std::max(0.0f, d) / radius, 2.0f))); hp > 0) life.hurt(hp, at);
  m._puff(at);
  g.sfx("hit_heavy");
  return n;
}

bool gun_creature_fire(Mobs& m, Mob& c, const Json& a) {
  Game& g = m._g();
  if (!g.guns || !a.is_object()) return false;
  auto it = g.guns->kinds.find(json_get(a, "gun", "").get<std::string>());
  if (it == g.guns->kinds.end()) return false;
  glm::vec3 from = c.p + UP * kh(c) * 0.75f, to = g.player.position + UP * 1.1f;
  g.guns->fire(it->second, from, normalized(to - from), &c, it->second.spread + jf(a, "error", 2.0f), (float)c.fx.mul("damage"));
  return true;
}

// ---------- the auto-player ----------
static float lob(float v, float g, float x, float y) { // the low angle that lands a throw x along and y up (45 degrees out of reach)
  float d = v * v * v * v - g * (g * x * x + 2 * y * v * v);
  return d < 0 || x < 0.01f ? 0.785f : atanf((v * v - sqrtf(d)) / (g * x));
}

bool Guns::in_range(const Mob& c) const {
  const GunKind* k = cur();
  if (!k || c.mode == "dead") return false;
  auto self = const_cast<Guns*>(this);
  glm::vec3 eye = game->player.position + UP * Game::EYE, mid = c.p + UP * kh(c) * 0.5f;
  return (k->mag == 0 ? reserve(*k) > 0 : self->in_mag(*k) + reserve(*k) > 0) && glm::distance(eye, mid) < k->range * 0.6f && clear(eye, mid);
}

std::string Guns::bot_gun() const {
  if (!game->box) return "";
  std::string best;
  float score = 0;
  for (auto& s : game->box->inv)
    if (auto it = kinds.find(s.item); !s.empty() && it != kinds.end() && it->second.blast <= 0 && !it->second.thrown) {
      const GunKind& k = it->second;
      auto m = mag.find(k.id);
      const int capacity = clip_size(k);
      const int loaded = capacity > 0 ? (m == mag.end() ? capacity : m->second) : 0;
      if (loaded + reserve(k) <= 0) continue;
      if (float v = k.dmg * k.pellets * k.rpm; v > score) score = v, best = k.id;
    }
  return best;
}

// The walking sim: a hostile creature near is shot (or a blast thrown at a group, or when the aim is /blasted) with the
// best carried weapon that has rounds and reaches it; it stands to fire, backs off from its own blast, reloads when
// empty, and walks to an ammo pickup when nothing has rounds left. `want` (the arena's fight or run) is kept otherwise.
glm::vec3 Guns::_bot(glm::vec3 want) {
  Game& g = *game;
  Arena* a = g.arena.get();
  trigger = reload_key = false, doing = "";
  if (!a || a->life.dead || carry.empty()) return want;
  glm::vec3 me = g.player.position, eye = me + UP * Game::EYE;
  std::string aim = Ach::aim(g);
  bool hunt = aim == "/killed" || aim == "/hits" || aim == "/head" || aim == "/blasted" || aim == "/shots";
  MobP t = a->mobs.threat(me, hunt ? 40.0f : 30.0f);
  auto rounds = [&](const GunKind& k) { return in_mag(k) + reserve(k); };
  if (!t) {
    const GunKind* k = cur();
    if (manual_reload && k && in_mag(*k) < clip_size(*k) && reserve(*k) > 0) reload_key = !_r_was; // a quiet moment: top it up
    bool dry = std::none_of(carry.begin(), carry.end(), [&](auto& c) { return !kinds[c].thrown && rounds(kinds[c]) > 0; });
    const Pickup* p = nullptr;
    for (auto& q : pickups)
      if (!q.ammo.empty() && (!p || glm::distance(q.at, me) < glm::distance(p->at, me))) p = &q;
    if (dry && p && glm::distance(p->at, me) < 60) {
      doing = "out of rounds: walk to the " + to_lower(called.value(p->ammo, p->ammo)) + " " + std::to_string((int)glm::distance(p->at, me)) + " m away";
      return normalized(glm::vec3(p->at.x - me.x, 0, p->at.z - me.z));
    }
    return want;
  }
  glm::vec3 mid = t->p + UP * kh(*t) * (aim == "/head" ? 0.9f : 0.6f);
  float dist = glm::distance(mid, eye);
  int near = 0;
  for (auto& o : a->mobs.live) near += o != t && o->mode != "dead" && glm::distance(o->p, t->p) < 3.0f;
  int best = -1;
  float score = 0;
  for (int i = 0; i < (int)carry.size(); i++) {
    const GunKind& k = kinds[carry[i]];
    if (rounds(k) <= 0 || dist > k.range * 0.9f || (k.blast > 0 && dist < k.blast + 1.5f)) continue;
    float s = k.dmg * k.pellets * k.rpm * k.falloff(dist) * (k.blast > 0 ? (near > 0 || aim == "/blasted" ? 1000.0f : 0.1f) : 1.0f) * (k.thrown ? 0.5f : 1.0f);
    if (s > score) score = s, best = i;
  }
  if (best < 0) return want; // nothing reaches it: the arena's fight (the bare hit) or run
  if (best != sel) pick(best);
  const GunKind& k = kinds[carry[best]];
  glm::vec3 to = mid - eye;
  float flat = glm::length(glm::vec2(to.x, to.z)), yaw = atan2f(-to.x, -to.z), pitch = k.speed > 0 && k.gravity > 0 ? lob(k.speed, k.gravity, flat, to.y) : atan2f(to.y, flat);
  if (const float err = g.pace ? glm::radians(g.pace->num("aim_deg")) : 0.0f; err > 0) // human pace's "aim_deg": a hand that wanders round the mark, as the bots' aim error does
    yaw += err * sinf((float)g.bot_s * 1.7f), pitch += err * 0.5f * sinf((float)g.bot_s * 2.3f + 1.0f);
  float turn = 8.0f / 60;
  bool reacted = true;
  if (g.tac && g.tac->phase == "match" && a->mobs.bots && g.tac->spec.value("auto_skill", true)) { // a tactical match: the auto-player's hand is a bot's at the match's skill (bots.json row: react, aim, steady, settle, turn)
    const Tac& T = *g.tac;
    const std::string name = T.match_skill.empty() ? T.rank_row().value("skill", T.spec.value("skill", std::string("normal"))) : T.match_skill;
    const auto& S = a->mobs.bots->skills;
    auto it = S.find(name);
    if (it == S.end()) it = S.find(a->mobs.bots->skill);
    const Bots::Skill sk = it != S.end() ? it->second : Bots::Skill{};
    if (t.get() != _ai_t) _ai_t = t.get(), _ai_on = 0; // a new target: react again
    _ai_on += 1.0f / 60;
    if ((_ai_off_t -= 1.0f / 60) <= 0) {
      const float err = sk.steady + (sk.aim - sk.steady) * std::max(0.0f, 1.0f - _ai_on / std::max(0.01f, sk.settle));
      auto rnd = [&] { _ai_rng = _ai_rng * 1664525u + 1013904223u; return (_ai_rng >> 8) / 8388608.0f - 1.0f; }; // -1..1, its own draws
      _ai_off_t = 0.25f, _ai_want = glm::vec2(rnd(), 0.5f * rnd()) * err;
    }
    _ai_off += (_ai_want - _ai_off) * 0.15f;
    yaw += glm::radians(_ai_off.x), pitch += glm::radians(_ai_off.y);
    turn = glm::radians(sk.turn) / 60, reacted = _ai_on >= sk.react;
  }
  if (g.fp) g.yaw = wrapf(g.yaw + std::clamp(angle_difference(g.yaw, yaw), -turn, turn), -PI, PI);
  else g.body_yaw = atan2f(to.x, to.z);
  g.pitch += std::clamp(pitch - g.pitch, -turn, turn);
  bool on = reacted && (!g.fp || fabsf(angle_difference(g.yaw, yaw)) < 0.03f) && fabsf(g.pitch - pitch) < 0.03f;
  bool seen = k.gravity > 0 || clear(eye, mid);
  if (manual_reload && clip_size(k) > 0 && in_mag(k) == 0) reload_key = !_r_was;
  trigger = on && seen && reload_t <= 0 && (k.mode == "auto" || !_was);
  std::string what = k.thrown ? "throw a " + to_lower(k.name) + " at the " : "shoot the ";
  doing = what + name_of(*t) + " " + std::to_string((int)dist) + " m away with the " + to_lower(k.name) + plan().substr(plan().find(" ("));
  if (a->doing.rfind("run from", 0) == 0) return want; // low on health: it fires as it backs away
  if (k.blast > 0 && dist < k.blast + 2.0f) return -normalized(glm::vec3(to.x, 0, to.z));
  if (dist > k.range * 0.7f || !seen) { // traverse.h or the record's nav: round what hides it, not into the wall between
    if (g.trav) return g.trav->toward(g, t->p);
    if (g.nav_bot()) return a->mobs.nav.follow(a->_route, me, t->p, {0.3f, 1.7f, NAV_WALK}, 1.0 / 60);
    return normalized(glm::vec3(to.x, 0, to.z));
  }
  return glm::vec3(0);
}

std::string Guns::plan() const {
  const GunKind* k = cur();
  if (!k) return "";
  auto self = const_cast<Guns*>(this);
  const int capacity = clip_size(*k);
  const std::string spare = unlimited_reserve(*k) ? "unlimited reserve" : std::to_string(reserve(*k)) + " more";
  const std::string left = capacity > 0 ? std::to_string(self->in_mag(*k)) + "/" + std::to_string(capacity) + ", " + spare
                                        : unlimited_reserve(*k) ? spare : std::to_string(reserve(*k)) + " left";
  return to_lower(k->name) + " (" + (reload_t > 0 ? "reloading, " : "") + left + (assist > 0 ? ", auto-aim" : "") + ")";
}

// ---------- drawn ----------
const Model* gun_model(const std::string& glb, const std::string& sheet) {
  if (sheet.empty() || glb.empty()) return load_glb(glb, json::object());
  static std::map<std::string, Model> made;
  const std::string key = glb + "|" + sheet;
  if (auto it = made.find(key); it != made.end()) return &it->second;
  Model mdl = *load_glb(glb, json::object());
  const GLuint tex = texture_file(res_path(sheet));
  for (auto& n : mdl.nodes) {
    if (!n.mesh.count || n.verts.empty() || !tex) continue;
    glm::vec3 lo(1e9f), hi(-1e9f);
    for (auto& v : n.verts) lo = glm::min(lo, v.pos), hi = glm::max(hi, v.pos);
    const glm::vec3 s = glm::max(hi - lo, glm::vec3(1e-4f));
    std::vector<Vertex> v;
    std::vector<uint32_t> idx;
    for (size_t i = 0; i + 2 < n.idx.size(); i += 3) { // each face takes the sheet on the plane it faces (no streaks down its sides)
      const glm::vec3 p0 = n.verts[n.idx[i]].pos, nrm = glm::abs(glm::cross(n.verts[n.idx[i + 1]].pos - p0, n.verts[n.idx[i + 2]].pos - p0));
      const int d = nrm.x >= nrm.y && nrm.x >= nrm.z ? 0 : nrm.y >= nrm.z ? 1 : 2, e = d == 0 ? 1 : 0, f = d == 2 ? 1 : 2;
      const int a = s[e] >= s[f] ? e : f, b = a == e ? f : e;
      for (int j = 0; j < 3; j++) {
        Vertex x = n.verts[n.idx[i + j]];
        x.uv = {(x.pos[a] - lo[a]) / s[a], 0.75f * (1 - (x.pos[b] - lo[b]) / s[b])}; // the sheet's body: its top three quarters
        idx.push_back((uint32_t)v.size()), v.push_back(x);
      }
    }
    n.mesh = mesh_create(v, idx), n.verts = v, n.idx = idx;
    n.mat.tex = tex, n.mat.tint = glm::vec3(1), n.mat.plain = false;
  }
  return &(made[key] = std::move(mdl));
}

bool gun_held_draw(const GunKind& k, const glm::mat4& grip) {
  if (k.held_glb.empty()) return false;
  const Model* m = gun_model(k.held_glb, k.sheet);
  if (m->nodes.empty()) return false;
  model_draw(*m, grip);
  return true;
}

void Guns::render() const {
  const Game& g = *game;
  GLuint white = g.box ? g.box->_white : g.arena ? g.arena->white : 0;
  if (!white) return;
  Material m;
  m.tex = white, m.unsnapped = true;
  auto box = [&](const glm::mat4& at, glm::vec3 size, const std::string& colour) { m.tint = hex_colour(colour), ps1_draw(godot_mesh(false, 0), m, glm::scale(at, size)); };
  auto model = [](const std::string& path, const glm::mat4& at, const std::string& sheet = "") {
    if (path.empty()) return false;
    const Model* prop = gun_model(path, sheet);
    if (prop->nodes.empty()) return false;
    model_draw(*prop, at);
    return true;
  };
  for (auto& l : lines) { // tracers
    glm::vec3 d = l.b - l.a;
    if (glm::length(d) > 0.1f) box(looking_at((l.a + l.b) * 0.5f, d, fabsf(normalized(d).y) < 0.99f ? UP : glm::vec3(1, 0, 0)), {0.025f, 0.025f, glm::length(d)}, "#ffe8a0");
  }
  for (size_t i = 0; i < flying.size(); ++i) {
    const Shot& s = flying[i];
    auto it = kinds.find(s.kind);
    if (it != kinds.end()) box(glm::translate(glm::mat4(1), s.p), glm::vec3(it->second.size), it->second.colour);
  }
  for (auto& p : pickups) {
    glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), p.at + UP * (0.3f + 0.08f * sinf((float)clock * 3))), (float)clock * 2, UP);
    if (auto it = kinds.find(p.gun); it != kinds.end()) {
      if (!model(it->second.pickup_glb, at, it->second.sheet)) box(at, {0.12f, 0.14f, 0.55f}, it->second.colour);
    } else box(at, {0.3f, 0.2f, 0.22f}, "#c8a040");
  }
  const GunKind* k = cur();
  if (!k || g.box || g.state != "play" || (g.arena && g.arena->melee && g.arena->melee->busy())) return; // the sandbox's hand holds its items; a swing: the melee weapon is in hand
  if (g.fp) {
    const glm::mat4 eye = camera(g);
    if (!k->held_glb.empty()) {
      const float movement = std::min(glm::length(g.player.velocity) / 4.0f, 1.0f);
      const float ready = std::min(1.0f, (float)draw_t / std::max(k->draw, 0.01f));
      const float reload = reload_t > 0 ? sinf(reload_progress(*k) * 3.14159f) : 0.0f;
      // the record's "arm" (true, or an object of placement keys): the player's own sleeve and fist on the gun (hand.cpp, one arm source).
      // Keys (in "arm", or in "arm_pose" while "arm" stays true): hand_scale (x the gun's scale), hand [x y z] the fist on the grip in the
      // gun's own units, sleeve [x y z] the forearm's way back from the wrist in eye space.
      const Json arm_rec = json_get(g.rec["guns"], "arm", false);
      const bool arm = arm_rec.is_object() || (arm_rec.is_boolean() && arm_rec.get<bool>());
      const Json pose = arm_rec.is_object() ? arm_rec : json_get(g.rec["guns"], "arm_pose", Json::object());
      auto v3 = [&](const char* key, glm::vec3 d) {
        const Json j = json_get(pose, key, Json());
        return j.is_array() && j.size() == 3 ? glm::vec3(j[0].get<float>(), j[1].get<float>(), j[2].get<float>()) : d;
      };
      const Bounds bb = gun_model(k->held_glb, k->sheet)->placed_bounds; // the gun's box round its grip (origin)
      // F6, with arms: fitted to a 4:3 frame from the gun's own box (fov 70): its near lower right corner at about (600, 360) of
      // 640 x 480 at 0.40 m, clear of the HUD's bottom row (y 375 down), and scaled so the muzzle ends no further left than
      // x 440 (a quarter of the width). Without arms (every other gun record): the old fixed place.
      float s = 1.0f;
      glm::vec3 rest(0.22f, -0.24f, -0.30f);
      if (arm) {
        const float w = std::max(bb.high.x - bb.low.x, 0.0f), reach = std::max(bb.high.z - bb.low.z, 0.01f);
        s = std::min(1.0f, 0.1865f / (w + 0.35f * reach)); // (0.3265 - 0.14) / (w + 0.35 reach): the muzzle's left edge stays right of x 440
        rest = glm::vec3(0.3265f, -0.14f, -0.40f) - s * glm::vec3(bb.high.x, bb.low.y, bb.high.z);
      }
      const glm::vec3 socket(rest.x + 0.009f * movement * sinf((float)clock * 8), rest.y - 0.16f * ready - 0.10f * reload,
                            rest.z + std::min(0.10f, (float)kick * 0.02f));
      glm::mat4 grip = glm::rotate(glm::translate(eye, socket), -0.45f * reload - 0.65f * ready, glm::vec3(1, 0, 0));
      glDepthRange(0.0, 0.02); // the arm and gun stay in front of the world
      if (arm) {
        glDepthRange(0.0, 0.01); // the hands over the gun: fingers wrapped on the grip read instead of sinking into it
        // F7: one trigger hand at the gun's own scale, the grip through its fist, the sleeve off to the right toward the eye
        // (above the ammo box). No support hand: its sleeve would run down over the bottom HUD row.
        const float hs = std::min(s, 0.6f) * json_get(pose, "hand_scale", 1.0f).get<float>(); // F8: capped, the sidearm (s 1) keeps a rifle-sized fist
        const glm::vec3 z = glm::normalize(v3("sleeve", {0.8f, -0.15f, 0.6f})), x = glm::normalize(glm::cross(glm::vec3(0, 1, 0), z)), y = glm::cross(z, x);
        glm::mat4 m(1);
        m[0] = glm::vec4(x * hs, 0), m[1] = glm::vec4(y * hs, 0), m[2] = glm::vec4(z * hs, 0);
        m[3] = glm::vec4(s * v3("hand", {0.0f, -0.05f, 0.02f}) + z * (0.10f * hs), 1); // hand_arm's frame is the wrist, the fist 0.10 ahead
        hand_arm(g, grip * m, 1.0f, white, true, true);
        glDepthRange(0.01, 0.02);
      }
      const bool drawn = model(k->held_glb, glm::scale(grip, glm::vec3(s)), k->sheet);
      glDepthRange(0.0, 1.0);
      if (drawn) return;
    }
    box(glm::translate(eye, {0.16f, -0.17f, -0.55f + std::min(0.06f, (float)kick * 0.02f)}), {0.04f, 0.05f, k->thrown ? 0.07f : 0.22f}, k->colour);
  }
  else {
    glm::vec3 f(sinf(g.body_yaw), 0, cosf(g.body_yaw)), r(f.z, 0, -f.x);
    const glm::mat4 grip = looking_at(g.player.position + UP * 1.15f + f * 0.35f - r * 0.2f, f, UP);
    if (!gun_held_draw(*k, grip)) box(grip, {0.06f, 0.08f, k->thrown ? 0.1f : 0.36f}, k->colour);
  }
}

void Guns::hud(uint8_t* px, int w, int h) const {
  const Game& g = *game;
  const GunKind* k = cur();
  if (!k || g.state != "play" || g.pause_on || (g.box && g.box->open)) return;
  const bool tactical_hud = hud_ember_court(g);
  if (tactical_hud && g.ui && !g.ui->panels.empty()) return;
  const bool show_aim = !tactical_hud || !g.match || (g.match->state == "round" && (!g.held("scores") || g.ai));
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  glm::vec3 vel = g.box ? g.box->vel : g.player.velocity;
  float cone = k->spread + (float)bloom + k->movement_spread(vel, g.box ? !g.box->on_floor : !g.player.on_floor);
  if (g.stance && g.stance->now == "crouch") cone *= k->crouch_mul;
  cone *= stance_spread(g);
  float gap = floorf(tanf(glm::radians(cone)) / tanf(glm::radians((g.fp ? 70.0f : 50.0f) / 2)) * h / 2) + 3, mx = floorf(w / 2.0f), my = floorf(h / 2.0f);
  glm::vec4 c(1, 1, 1, 0.9f), dark(0, 0, 0, 0.6f);
  if (g.fp && show_aim && g.xh && g.xh->stop > 0 && !k->zooms.empty() && g.rec.value("guns", json::object()).value("scope_overlay", false)) {
    const float r = h * 0.46f, r2 = r * r;
    for (int y = 0; y < h; y++) {
      const float dy = y + 0.5f - my, span = dy * dy < r2 ? sqrtf(r2 - dy * dy) : 0;
      Ui::fill(cv, 0, (float)y, std::max(0.0f, mx - span), 1, glm::vec4(0, 0, 0, 1));
      Ui::fill(cv, mx + span, (float)y, std::max(0.0f, w - mx - span), 1, glm::vec4(0, 0, 0, 1));
    }
    Ui::fill(cv, mx - r, my, 2 * r, 1, glm::vec4(0, 0, 0, 1)), Ui::fill(cv, mx, my - r, 1, 2 * r, glm::vec4(0, 0, 0, 1));
  }
  if (g.fp && show_aim) // the spread: four ticks round the middle that open with it
    for (auto [x, y, ww, hh] : {std::array<float, 4>{mx - gap - 4, my, 4, 1}, {mx + gap + 1, my, 4, 1}, {mx, my - gap - 4, 1, 4}, {mx, my + gap + 1, 1, 4}})
      Ui::fill(cv, x - 1, y - 1, ww + 2, hh + 2, dark), Ui::fill(cv, x, y, ww, hh, c);
  if (hit_t > 0 && show_aim) // a hit: a small cross of corners
    for (int sx : {-1, 1})
      for (int sy : {-1, 1}) Ui::fill(cv, mx + sx * 4 - (sx < 0), my + sy * 4 - (sy < 0), 2, 2, glm::vec4(1, 0.3f, 0.2f, 1));
  auto self = const_cast<Guns*>(this);
  const int capacity = clip_size(*k);
  const std::string spare = unlimited_reserve(*k) ? "INF" : std::to_string(reserve(*k));
  const std::string count = capacity > 0 ? std::to_string(self->in_mag(*k)) + "/" + std::to_string(capacity) + "  " + spare
                                         : unlimited_reserve(*k) ? spare : "x" + spare;
  if (tactical_hud) { // F2: inside the HUD picture's AMMO box at the HUD's readable size (8): the gun's name over its rounds (the credits line is the box's first, tactical.cpp)
    const glm::vec4 box = Ui::art_rect(g, "hud", "AMMO", w, h);
    const int px8 = (int)g.rec.value("tactical", json::object()).value("read_px", 8.0);
    const float width = box.z > 0 ? box.z - (px8 > 8 ? 4 : 0) : 56.0f, x = box.z > 0 ? box.x + (px8 > 8 ? 2 : 0) : w - width - 9.0f, th = (float)hud_text_h(px8);
    const std::string big = px8 > 8 && capacity > 0 ? std::to_string(self->in_mag(*k)) + " / " + spare : count;
    int bs = px8 > 8 && box.z > 0 ? std::min(24, (int)(box.w - th - 6)) : px8;
    while (bs > px8 && hud_text_w(bs, big) > width) --bs;
    const float bh = (float)hud_text_h(bs), bottom = box.z > 0 ? box.y + box.w - (px8 > 8 ? 2 : 0) : h - 13.0f;
    const std::string name = Ui::fit_words(g, k->name, width, px8);
    Ui::text(cv, x, bottom - bh - th - 1, name, glm::vec4(1), px8, 2, width);
    const bool empty = capacity > 0 && self->in_mag(*k) == 0;
    Ui::text(cv, x, bottom - bh, reload_t > 0 ? "RELOADING" : big,
             empty ? glm::vec4(1, 0.48f, 0.40f, 1) : glm::vec4(1, 0.87f, 0.61f, 1), reload_t > 0 ? px8 : bs, 2, width);
    if (reload_t > 0) Ui::bar(cv, x, bottom - 1, width, 1, reload_progress(*k), glm::vec4(1, 0.87f, 0.61f, 1));
    return;
  }
  float y = g.box ? h - 66.0f : h - 13.0f;
  Ui::text(cv, 0, y - 10, k->name, glm::vec4(1), 8, 2, w - 4.0f);
  Ui::text(cv, 0, y, count, capacity > 0 && self->in_mag(*k) == 0 ? glm::vec4(1, 0.4f, 0.3f, 1) : glm::vec4(1, 0.9f, 0.5f, 1), 8, 2, w - 4.0f);
  if (reload_t > 0) {
    const float left = w - 64.0f, width = 60.0f;
    const float progress = reload_progress(*k);
    Ui::bar(cv, left, y + 10, width, 3, progress, glm::vec4(1, 0.9f, 0.5f, 1));
    if (!reload_attempted) {
      if (reload_good.start < reload_good.end)
        Ui::fill(cv, left + width * reload_good.start, y + 8, width * (reload_good.end - reload_good.start), 2, glm::vec4(0.4f, 0.8f, 1, 1));
      if (reload_perfect.start < reload_perfect.end)
        Ui::fill(cv, left + width * reload_perfect.start, y + 8, width * (reload_perfect.end - reload_perfect.start), 2, glm::vec4(0.6f, 1, 0.5f, 1));
    }
  }
  if (!reload_feedback.empty() && clock < reload_feedback_until)
    Ui::text(cv, 0, y - 20, reload_feedback, glm::vec4(1), 8, 2, w - 4.0f);
}

// ---------- a live rebuild keeps the moment ----------
json Guns::save() const {
  json p = json::array();
  for (auto& x : pickups) p.push_back({x.ammo, x.gun, x.n, x.at.x, x.at.y, x.at.z});
  json out = {{"sel", sel}, {"carry", carry}, {"mag", mag}, {"ammo", ammo}, {"pickups", p}, {"t", {clock, next_t, reload_t, draw_t, bloom}}};
  if (!level.empty() || !kills.empty()) out["levels"] = level, out["kills"] = kills;
  if (reload_t > 0 && (reload_good.start < reload_good.end || reload_perfect.start < reload_perfect.end)) out["reload_kind"] = _held;
  if (reload_t > 0 && reload_attempted) out["reload_attempted"] = true;
  if (reload_jammed) out["reload_jammed"] = true;
  if (!boosted_rounds.empty()) out["boosted_rounds"] = boosted_rounds;
  return out;
}

bool Guns::can_level(const std::string& kind) const {
  auto it = level.find(kind);
  return levels.contains(kind) && levels[kind].is_array() && (it == level.end() ? 1 : it->second) - 1 < (int)levels[kind].size();
}

bool Guns::level_up(const std::string& kind) {
  if (!can_level(kind) || !kinds.count(kind)) return false;
  int lv = level.count(kind) ? level[kind] : 1;
  read_kind(kinds[kind], Json::parse(levels[kind][lv - 1].dump()));
  level[kind] = lv + 1;
  game->happened("gun_level", kind);
  Ui::pop(*game, game->player.position + UP * 1.6f, kinds[kind].name + " LV " + std::to_string(lv + 1));
  return true;
}

void Guns::restore(const json& j) {
  sel = j.value("sel", 0), carry = j.value("carry", carry);
  mag = j.value("mag", mag), ammo = j.value("ammo", ammo);
  pickups.clear();
  for (auto& x : j.value("pickups", json::array())) pickups.push_back({x[0], x[1], x[2], {x[3].get<float>(), x[4].get<float>(), x[5].get<float>()}});
  if (j.contains("t")) clock = j["t"][0], next_t = j["t"][1], reload_t = j["t"][2], draw_t = j["t"][3], bloom = j["t"][4];
  _held = j.value("reload_kind", std::string());
  reload_attempted = j.value("reload_attempted", false);
  reload_jammed = reload_jam_seconds > 0 && j.value("reload_jammed", false);
  if (reload_bonus_damage > 1) boosted_rounds = j.value("boosted_rounds", std::map<std::string, int>());
  else boosted_rounds.clear();
  kinds = base.empty() ? kinds : base, kills = j.value("kills", std::map<std::string, int>());
  std::map<std::string, int> to = j.value("levels", std::map<std::string, int>());
  level.clear();
  for (auto& [kind, lv] : to) // the levels gained, put on again in order
    for (int i = 1; i < lv && kinds.count(kind) && levels.contains(kind) && i - 1 < (int)levels[kind].size(); i++) {
      read_kind(kinds[kind], Json::parse(levels[kind][i - 1].dump()));
      level[kind] = i + 1;
    }
  const auto k = cur();
  _held = k ? k->id : "";
  if (!k || !clip_size(*k)) reload_t = 0;
}
