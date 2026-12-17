#include "game.h"
#include "pad.h"
#include "relay.h"
#include "grid_level.h"
#include "units/failure_policy.h"
#include "units/sound_feedback.h"
#include "trace.h"
#include "life.h"
#include "achievements.h"
#include "combat.h"
#include "melee.h"
#include "physics.h"
#include "board.h"
#include "shot.h"
#include "sport.h"
#include "progress.h"
#include "pieces.h"
#include "snap.h"
#include "factory.h"
#include "clock.h"
#include "triggers.h"
#include "quest.h"
#include "cursor.h"
#include "build.h"
#include "platformer.h"
#include "units/climb_parts.h"
#include "traverse.h"
#include "map.h"
#include "roads.h"
#include "gd.h"
#include <cctype>
#include <cstdio>
#include "library.h"
#include "mechanic_overlays.h"
#include "units/air_jump.h"
#include "units/ground_move.h"
#include "units/air_control.h"
#include "units/ladder_climb.h"
#include "units/fall_damage.h"
#include "sandbox.h"
#include "pack.h"
#include "guns.h"
#include "talk.h"
#include "squad.h"
#include "charbuild.h"
#include "loot.h"
#include "ui_kit.h"
#include "gridboard.h"
#include "vehicle.h"
#include "log.h"
#include "worker.h"
#include "ps1.h"
#include "orbit.h"
#include "waves.h"
#include "towers.h"
#include "rts.h"
#include "extras_c.h"
#include "match.h"
#include "tactical.h"
#include "bots.h"
#include "cover.h"
#include "stealth.h"
#include "adventure.h"
#include "stalker.h"
#include "race.h"
#include "side.h"
#include "scroll.h"
#include "sections.h"
#include "top_down.h"
#include "stance.h"
#include "extras_f.h"
#include "extras_d.h"
#include "extras_h.h"
#include "extras_i.h"
#include "extras_j.h"
#include "extras_k.h"
#include "extras_g.h"
#include "standin.h"
#include "swim.h"
#include "economy.h"
#include "extras_a.h"
#include "extras_b.h"
#include "abilities.h"
#include "battle.h"
#include "tactics.h"
#include "run.h"
#include "cams.h"
#include "versus.h"
#include "platform_fight.h"
#include "pm_session.h"
#include "floodworks.h"
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_keyboard.h>
#include <cmath>
#include <climits>
#include "seats.h"

#ifdef ORE_ROOF_MARKET_VERIFY
#include "roof_market/integration/campaign.h"

roof_market::ActionMask roof_market::keyboard_action(SDL_Scancode key) {
  using roof_market::Action;
  switch (key) {
  case SDL_SCANCODE_A: return bit(Action::Left);
  case SDL_SCANCODE_D: return bit(Action::Right);
  case SDL_SCANCODE_LSHIFT: case SDL_SCANCODE_RSHIFT: return bit(Action::Run);
  case SDL_SCANCODE_SPACE: return bit(Action::Jump);
  case SDL_SCANCODE_W: return bit(Action::Climb);
  case SDL_SCANCODE_S: return bit(Action::Consent);
  case SDL_SCANCODE_LCTRL: case SDL_SCANCODE_RCTRL: return bit(Action::Crouch);
  case SDL_SCANCODE_Q: return bit(Action::Fire);
  case SDL_SCANCODE_ESCAPE: return bit(Action::Back);
  case SDL_SCANCODE_F12: return bit(Action::Keys);
  case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: return bit(Action::Accept);
  default: return 0;
  }
}
#endif
#include "extras_e.h"
#include "pace.h"
#include <ctime>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
#include <utility>
using nlohmann::json;
#include "doomer_sim.inc"

static const char* BOT_LOG = "res://library/bot_log.json";
static const char* FIXES[] = {"jump", "left", "right", "back"};
constexpr float PI = 3.14159265358979f;

// ---------- the bits of Godot's maths game.gd uses ----------
static float angle_difference(float from, float to) {
  double d = fmod((double)to - from, 2 * 3.14159265358979323846);
  return (float)(fmod(2.0 * d, 2 * 3.14159265358979323846) - d);
}
static float wrapf(float v, float lo, float hi) {
  float r = hi - lo;
  return r == 0 ? lo : v - r * floorf((v - lo) / r);
}
static float lerp_angle(float from, float to, float w) { return from + angle_difference(from, to) * w; }
static float move_toward(float from, float to, float d) { return fabsf(to - from) <= d ? to : from + (to > from ? d : -d); }
static glm::vec3 rotated_y(glm::vec3 v, float a) { // Vector3.rotated(Vector3.UP, a)
  float c = cosf(a), s = sinf(a);
  return {v.x * c + v.z * s, v.y, -v.x * s + v.z * c};
}
static glm::vec3 limit_length(glm::vec3 v, float l = 1) {
  float n = glm::length(v);
  return n > l && n > 0 ? v * (l / n) : v;
}
static glm::vec3 normalized(glm::vec3 v) { float n = glm::length(v); return n == 0 ? v : v / n; }
static bool none(glm::vec3 v) { return v.x >= INF; }
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
// Basis.from_euler / get_euler in Godot's YXZ order (degrees), for a part's rotation_degrees
static glm::mat3 euler_yxz(glm::vec3 deg) {
  glm::vec3 r = glm::radians(deg);
  return glm::mat3(glm::rotate(glm::mat4(1), r.y, {0, 1, 0}) * glm::rotate(glm::mat4(1), r.x, {1, 0, 0}) * glm::rotate(glm::mat4(1), r.z, {0, 0, 1}));
}
static glm::vec3 get_euler_yxz(const glm::mat3& m) { // rows[i][j] = m[j][i]
  float m12 = m[2][1];
  glm::vec3 e(0);
  if (m12 < 1 - 1e-6f) {
    if (m12 > -(1 - 1e-6f)) e = {asinf(-m12), atan2f(m[2][0], m[2][2]), atan2f(m[0][1], m[1][1])};
    else e = {PI * 0.5f, atan2f(m[1][0], m[0][0]), 0};
  } else e = {-PI * 0.5f, -atan2f(m[1][0], m[0][0]), 0};
  return glm::degrees(e);
}
static float back_in_out(float t) { // Tween TRANS_BACK, EASE_IN_OUT (the default ease)
  float s = 1.70158f * 1.525f;
  t *= 2;
  if (t < 1) return 0.5f * (t * t * ((s + 1) * t - s));
  t -= 2;
  return 0.5f * (t * t * ((s + 1) * t + s) + 2);
}

// The files Godot keeps under user:// (bot memory, pause options): in an automated run beside its scratch library.
std::string user_file(const std::string& name) {
  if (Trace::user_dir) return *Trace::user_dir + "/" + name;
  if (Lib::ROOT != Lib::HOME) return Lib::path_of(Lib::ROOT) + "/" + name;
  if (const char* d = getenv("ORE_DATA"); d && *d) { // a data root given: its own user/ folder, never the library's
    std::error_code ec;
    std::filesystem::create_directories(data_root() + "/user", ec);
    return data_root() + "/user/" + name;
  }
  const char* app = getenv("APPDATA");
  return std::string(app ? app : ".") + "/Godot/app_userdata/StreamEverythingPs1/" + name;
}

// ---------- loading ----------
float solid_floor(const Solid& s, float x, float z, float y, float h); // vehicle.cpp
// road_network_traffic: the ground a road is laid on, the endless world's (just over a lake) or a fixed level's floor under 1 m
static std::function<float(float, float)> road_ground(Game::Level& l) {
  if (l.has_gen) return [g = &l.gen](float x, float z) { return std::max((float)g->height(x, z), (float)WorldGen::WATER_LEVEL + 0.15f); };
  return [w = &l.level](float x, float z) {
    float h = -1e9f;
    for (const Solid& s : w->solids) h = solid_floor(s, x, z, 1.0f, h);
    return h < -1e8f ? 0.0f : h;
  };
}

// A record's "level_file" (a saved level record, library/layouts/levels/<stem>.json): its "level" keys (start, goal,
// saves, items) fill in what the record does not set itself, so one level is shared by every prompt that names it.
static json with_level_file(json r) {
  if (!r.contains("level_file") || !r["level_file"].is_string()) return r;
  json f = read_json(res_path(r["level_file"].get<std::string>()));
  if (!f.is_object() || !f.contains("level") || !f["level"].is_object()) return log_line("level_file %s: no \"level\" in it", r["level_file"].get<std::string>().c_str()), r;
  for (auto& [k, v] : f["level"].items())
    if (!r.contains(k)) r[k] = v;
  return r;
}

Game::Level Game::prepare(const json& r, const Json* keep) {
  ORE_HOOK("prepare");
  Level l;
  if (r.contains("doomer_shooter")) {
    l.rec = r;
    return l; // This opt-in consumes the authored survey directly.
  }
  json authored = with_level_file(r);
  const bool has_overlays = authored.contains("mechanic_overlays");
  if (has_overlays) {
    const Json catalogue = json_parse(read_text(Lib::path_of(Lib::_at(Mech::MECHANICS, false))));
    auto composed = Mech::compose(Json::parse(authored.dump()), json_get(catalogue, "mechanics", Json::array()));
    for (const auto& issue : composed.issues) log_line("mechanic overlay: %s", issue.c_str());
    authored = json::parse(composed.record.dump());
  }
  l.rec = Life::fill(Talk::fill(Pieces::fill(Side::fill(Run::fill(Xc::fill(Tac::fill(std::move(authored)))))))); // a level_file read in first; tactical.h: the chosen map copied over the record; extras_c: a maze's walls, benches, suit stands; life.h: the starter village, its objects' models; // roguelike_run: a run's floor laid out first; // side_view_mode's tiles laid out; talk.h: people's models; a level's pieces: their models, key colours, a kit, the exit as goal (no change without "kind")
  if (l.rec.value("genre", "") != "Block sandbox" && FallDamage::enabled(l.rec, false) && !l.rec.contains("combat"))
    l.rec["combat"] = json::object(); // ordinary movers need a health owner when fall damage is enabled
  l.level = world_build(l.rec);
  fx_preload(); // effect models made since the last load (assets/effects), read now and not in play
  l.roads = Roads::make(l.rec); // road_network_traffic: null without "roads"
  if (l.rec.contains("world")) {
    l.has_gen = true;
    if (auto rd = l.roads) l.gen.keep_clear = [rd](double x, double z) { return rd->on((float)x, (float)z, rd->walk + 1); }; // no trees on the roads
    l.gen.setup(Swim::world_spec(l.rec), v3(l.rec.value("start", json{0, 0, 0})));
  }
  const json& setup_record = has_overlays ? l.rec : r;
  constexpr const char* placeholder = "res://assets/actors/cadet/cadet.glb";
  const auto actor = setup_record.value("player", placeholder);
  const auto tints = setup_record.value("player_tints", json::object());
  if (!l.body.setup(actor, tints, setup_record.value("player_swap", json::object())) && actor != placeholder) l.body.setup(placeholder, tints); // player_swap: a composed look's parts (tactical: the picked agent)
  if (setup_record.value("genre", "") == "Block sandbox") { // the save is read and the block world made here, off the render thread
    l.box = std::make_shared<Sandbox>();
    l.box->prepare(setup_record, keep);
  } else if (l.rec.contains("combat") && l.rec["combat"].is_object()) // walking_sim_combat_core: its creatures read here too
    l.arena = std::make_shared<Arena>(), l.arena->prepare(l.rec);
  l.rides = Rides::make(l.rec);
  if (l.roads) l.roads->lay(road_ground(l)); // the road ground's mesh (roads.cpp)
  l.race = Race::make(l.rec, l.rides); // race_manager_ai: null without "race" (makes the player's vehicle when there is none)
  l.sect = Sections::make(l.rec, l.rides); // vehicle_sections: null without "sections" (its races and bodies made here)
  l.phys = Physics::make(l.rec); // null without "physics"
  l.swim = Swim::make(l.rec);    // null without "swim" (its files read here, off the render thread)
  if (!l.rec.value("versus", json::object()).contains("platform")) l.versus = Versus::make(l.rec); // versus_fighting_core: null without "versus" (its file and the foe's model read here)
  Build::preload(l.rec);         // grid_build_mode: its kinds' models read here (nothing without "build")
  return l;
}

void Game::ready() {
  memory = read_json(user_file("bot_memory.json"));
  if (!memory.is_object()) memory = json::object();
  tune = {{"reach", 1.6}, {"stuck_timeout", 1.5}, {"stuck_dist", 0.4}, {"fix_time", 0.6}, {"max_tries", 4}, {"menu_wait", 1.5}, {"min_fps", 58}};
  json saved = read_json(user_file("sandbox_options.json"));
  for (auto& [k, v] : options.items())
    if (saved.is_object() && saved.contains(k) && (saved[k].is_number() || saved[k].is_boolean())) v = saved[k];
  json relay_keys = read_json(user_file("relay_keys.json"));
  if (relay_keys.is_object()) relay_key_overrides = std::move(relay_keys);
  apply_options();
}

void Game::apply_options() {
  look_speed = 0.003f * std::clamp(options["look"].get<float>(), 0.25f, 3.0f);
  invert_y = options["invert_y"].is_boolean() ? options["invert_y"].get<bool>() : options["invert_y"].get<double>() != 0;
  if (box) box->vox.radius = std::clamp((int)options["view"].get<double>(), 2, 6); // chunks drawn (the sandbox's pause menu)
}

void Game::save_options() const { write_atomic(user_file("sandbox_options.json"), json_text(Json::parse(options.dump()), "\t")); }

void Game::free_all() {
  ORE_HOOK("free");
  doomer.reset();
  if (relay) relay->release();
  relay.reset();
  air_jump.reset();
  if (box) (ORE_HOOK("free.box"), box->free_all());
  box = nullptr;
  if (arena) (ORE_HOOK("free.arena"), arena->free_all());
  arena = nullptr;
  waves = nullptr;
  towers = nullptr;
  rts = nullptr;
  xc = nullptr;
  match = nullptr;
  tac = nullptr;
  squad = nullptr;
  stealth = nullptr;
  adv = nullptr;
  stalker = nullptr;
  versus = nullptr;
  moba.reset();
  platform_fight.reset();
  floodworks.reset();
  phys = nullptr;
  shot = nullptr;
  board = nullptr;
  sport = nullptr;
  guns = nullptr;
  swim = nullptr;
  scroll = nullptr;
  sect = nullptr;
  (ORE_HOOK("free.snap"), Snap::release(*this), factory = nullptr); // snap.h, factory.h: the mesh goes with the level
  world_free(level);
  (ORE_HOOK("free.worldgen"), gen.free_all());
  if (roads && roads->mesh.count) (ORE_HOOK("free.roads"), mesh_free(roads->mesh));
  roads = nullptr;
}

// ---------- the one key table (game.h): every base asks it for its keys; a record's "keys" moves any of them ----------
// Every default is one of the owner's play keys (normal_key) or kept (Space, Tab, F12). Defaults repeat across bases: when a
// game has two live actions on one key where both act (the `where` contexts), settle_keys moves the later one (join_checks:
// keys, every mechanic's record). The key list (F12) and the pause menu's controls page show where each ended.
static bool board_table(const Game& g) { // gridboard.h: a ui board game whose record says "keys": "table"
  if (!g.ui) return false;
  auto b = g.rec.find("grid_board");
  return b != g.rec.end() && b->is_object() && b->value("keys", "") == "table";
}
static bool board_on(const Game& g, const char* key, bool dflt) { // a table board's row live only with its feature on
  return board_table(g) && g.rec["grid_board"].value(key, dflt);
}

const std::vector<Game::KeyAction>& Game::key_actions() {
  static const std::vector<KeyAction> list = {
      {"keys", "F12", 3, "KEY LIST", [](const Game&) { return true; }}, // first: it never moves
      {"jump", "Space", 3, "JUMP", [](const Game&) { return true; }, 1, true}, // on the fixed controls lines already
      {"box_bag", "E", 2, "BAG + CRAFTING", [](const Game& g) { return g.box != nullptr; }, 1, true}, // the sandbox reads it from its key events
      {"hotbar", "1", 2, "HOTBAR", [](const Game& g) { return g.box != nullptr; }, 5, true},
      {"gun_slot", "1", 1, "GUN SLOTS", [](const Game& g) { return g.guns && !g.box; }, 5}, // guns.h (the sandbox: its hotbar)
      {"ability_1", "Q", 1, "ABILITY", [](const Game& g) { return g.tac && g.tac->ability_keys; }}, // tactical.h: the agent's kit, before the walking sim's own Q E C
      {"ability_2", "E", 1, "SECOND ABILITY", [](const Game& g) { return g.tac && g.tac->ability_keys; }},
      {"signature", "C", 1, "THIRD ABILITY", [](const Game& g) { return g.tac && g.tac->ability_keys; }},
      {"ult", "X", 1, "ULTIMATE", [](const Game& g) { return g.tac && g.tac->ability_keys; }},
      {"order_go", "Z", 1, "ORDER: GO", [](const Game& g) { return g.tac && !g.tac->ability_keys; }},
      {"order_hold", "X", 1, "ORDER: HOLD", [](const Game& g) { return g.tac && !g.tac->ability_keys; }},
      {"order_save", "C", 1, "ORDER: SAVE", [](const Game& g) { return g.tac && !g.tac->ability_keys; }},
      {"last_weapon", "Q", 1, "LAST WEAPON", [](const Game& g) { return g.tac && !g.tac->ability_keys; }},
      {"charge", "V", 1, "HOLD TO PLANT / DEFUSE", [](const Game& g) { return g.match && g.match->spec.value("manual_charge", false); }},
      {"drop_charge", "G", 1, "DROP THE SPIKE", [](const Game& g) { return g.match && g.match->uses_charge_item(); }},
      {"tactical_walk", "Left Shift", 2, "WALK", [](const Game& g) { return g.tac && g.tac->spec.contains("walk_scale"); }},
      {"team_chat", "V", 1, "TEAM CHAT ORDERS", [](const Game& g) { return g.tac && g.tac->ability_keys && g.tac->spec.contains("chat"); }}, // tactical.h: team-command-chat
      {"drop_gun", "G", 1, "DROP THE GUN", [](const Game& g) { return g.tac && g.tac->spec.contains("drops"); }},   // tactical.h: weapon-drop-pickup
      {"ping", "Z", 1, "PING", [](const Game& g) { return g.ex && g.rec.contains("pings") && g.rec["pings"].is_object() && g.rec["pings"].value("key", false); }}, // extras_a.h ping-markers
      {"buy", "G", 1, "BUY MENU (BUY PHASE)", [](const Game& g) { return g.tac != nullptr; }}, // the valorant record's "keys" puts it on B (the owner's; B is the starter kit's burst by default)
      {"card_pick", "1", 32, "PICK A CARD", [](const Game& g) { return g.xf && g.xf->has("card_draft"); }, 3}, // extras_f.h: while the cards are shown
      {"reply", "1", 64, "PICK A REPLY", [](const Game& g) { return g.talk && g.talk->on; }, 5}, // talk.h: while the choices are shown
      {"panel", "B", 7, "MORE ACTIONS", [](const Game& g) { return !g.overflow.empty(); }}, // what fits on no key or chord: picked there (settle_keys)
      {"relay_forward", "W", 1, "MOVE FORWARD", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_backward", "S", 1, "MOVE BACKWARD", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_left", "A", 1, "MOVE LEFT", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_right", "D", 1, "MOVE RIGHT", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_use", "E", 1, "INTERACT / CARRY", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_clear", "Q", 1, "CLEAR APERTURES", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_reset", "R", 1, "RESET CHAMBER", [](const Game& g) { return g.relay && g.rec.value("quiet_controls", false); }},
      {"relay_pause", "1", 1, "PAUSE", [](const Game& g) { return g.relay && g.rec.contains("keys") && g.rec["keys"].is_object() && g.rec["keys"].contains("relay_pause"); }},
      {"door_use", "E", 1, "OPERATE DOOR / LIFT", Pieces::manual_controls},
      {"use", "E", 1, "TALK / GET IN", [](const Game& g) { return (g.talk && g.talk->on) || g.rides || g.life; }},
      {"hit", "F", 1, "HIT", [](const Game& g) { return g.arena != nullptr && !(g.tac && g.tac->spec.contains("drops")); }}, // weapon drops: F takes guns, the knife slot cuts
      {"heavy", "R", 1, "HEAVY SWING", [](const Game& g) { return g.arena && g.arena->melee; }},
      {"block", "C", 1, "GUARD / PARRY", [](const Game& g) { return g.arena && g.arena->melee; }},
      {"dodge", "Left Alt", 1, "DODGE", [](const Game& g) { return g.arena && g.arena->melee; }},
      {"reload", "R", 3, "RELOAD", [](const Game& g) { return g.guns != nullptr; }},
      {"kick", "Q", 3, "KICK / THROW", [](const Game& g) { return g.phys != nullptr; }},
      {"carry", "G", 3, "PICK UP / PUT DOWN", [](const Game& g) { return g.phys != nullptr; }},
      {"shot", "F", 3, "SHOT (HOLD, LET GO)", [](const Game& g) { return g.shot != nullptr; }},     // shot.h
      {"loft", "R", 3, "SHOT ANGLE", [](const Game& g) { return g.shot != nullptr; }},
      {"trick", "Space", 4, "TRICK IN THE AIR (A, D SPIN)", [](const Game& g) { return g.board != nullptr; }}, // board.h: Space flips in the air
      {"switch", "Q", 3, "SWITCH PLAYER", [](const Game& g) { return g.sport && g.sport->switching; }},   // sport.h
      {"pass", "E", 3, "PASS", [](const Game& g) { return g.sport != nullptr; }},
      {"pass_style", "G", 3, "PASS STYLE", [](const Game& g) { return g.sport && g.sport->pass_styles; }},
      {"pass_target", "1", 3, "PASS TO TEAMMATE", [](const Game& g) {
        return g.sport && g.sport->pass_icons && g.sport->pass_icon_count() > 0;
      }, 4},
      {"sport_shoot", "F", 3, "SHOOT BALL", [](const Game& g) { return g.sport && g.sport->hoops; }},
      {"run", "Left Shift", 1, "RUN", [](const Game& g) { return g.plat || (g.stance && !g.box && g.stance->cfg.value("sprint", json()).is_object()) || GroundMove::run_on_hold(g.rec); }},
      {"crouch", "Left Ctrl", 1, "CROUCH / SLIDE / POUND", [](const Game& g) { return g.plat || (g.stance && !g.box); }}, // one crouch: the platformer's and the stances'
      {"prone", "Z", 3, "LIE DOWN", [](const Game& g) { return g.stance && g.rec.value("prone", json(true)) != false; }},
      {"lean_left", "Q", 1, "LEAN LEFT", [](const Game& g) { return g.stance && !g.box && g.rec.value("lean_peek", json(true)) != false; }},
      {"lean_right", "E", 1, "LEAN RIGHT", [](const Game& g) { return g.stance && !g.box && g.rec.value("lean_peek", json(true)) != false; }},
      {"sprint", "Left Ctrl", 2, "SPRINT", [](const Game& g) { return g.stance && g.box; }}, // the block sandbox's own way round
      {"sneak", "Left Shift", 2, "SNEAK", [](const Game& g) { return g.stance && g.box; }},
      {"dash", "Left Alt", 1, "DASH", [](const Game& g) { return g.plat != nullptr; }},
      {"grab", "Z", 1, "GRAB A WALL", [](const Game& g) { return g.plat && g.plat->on("grip"); }},
      {"character", "C", 3, "CHARACTER", [](const Game& g) { return g.cb != nullptr; }},
      {"time", "T", 3, "TIME SPEED", [](const Game& g) { return g.clk != nullptr; }},
      {"cockpit", "C", 4, "CHANGE VIEW", [](const Game& g) { return g.rides && g.rides->riding >= 0; }},
      {"camera_view", "C", 3, "CHANGE VIEW", [](const Game& g) {
        return g.orbit && !g.orbit->views.empty() && !(g.rides && g.rides->riding >= 0);
      }},
      {"attack_order", "T", 3, "HOLD FOR ATTACK ORDER", Tactics::has_attack_order_view},
      {"economy", "V", 3, "ECONOMY", [](const Game& g) { return g.econ != nullptr; }},
      {"lock", "Tab", 3, "LOCK ON", [](const Game& g) { return g.orbit && g.orbit->aims_through_camera(); }},
      {"bag", "X", 1, "BAG", [](const Game& g) { return g.pack != nullptr; }},
      {"log", "Z", 1, "TALK LOG", [](const Game& g) { return g.talk && g.talk->on; }},
      {"achievement_list", "J", 3, "ACHIEVEMENTS", Ach::has_list},
      {"quest_log", "Z", 3, "QUEST LOG", [](const Game& g) { return g.quest && g.rec.value("quest_log", json(true)) != false; }},
      {"map", "V", 3, "MAP", [](const Game& g) { return g.map != nullptr; }},
      {"map_zoom_in", "E", 8, "MAP ZOOM IN", [](const Game& g) { return g.map && g.map->open; }},   // only on the open map screen
      {"map_zoom_out", "Q", 8, "MAP ZOOM OUT", [](const Game& g) { return g.map && g.map->open; }},
      {"monitor", "C", 1, "MONITOR UP / DOWN", [](const Game& g) { return g.cams && !g.cams->bank.empty(); }}, // fixed_and_bank_cameras
      {"cam_prev", "Q", 1, "LAST CAMERA", [](const Game& g) { return g.cams && !g.cams->bank.empty(); }},
      {"cam_next", "E", 1, "NEXT CAMERA", [](const Game& g) { return g.cams && !g.cams->bank.empty(); }},
      {"turn_left", "Q", 1, "TURN LEFT", [](const Game& g) { return g.cursor != nullptr; }},
      {"turn_right", "E", 1, "TURN RIGHT", [](const Game& g) { return g.cursor != nullptr; }},
      {"order", "Z", 3, "SQUAD ORDER", [](const Game& g) { return g.squad != nullptr; }}, // squad_companions_and_revive
      {"revive", "G", 3, "REVIVE (HOLD)", [](const Game& g) { return g.squad != nullptr; }},
      {"examine", "R", 3, "EXAMINE", [](const Game& g) { return g.adv != nullptr; }},
      {"takedown", "Q", 3, "TAKEDOWN", [](const Game& g) { return g.stealth != nullptr; }},
      {"gift", "G", 1, "GIVE A GIFT", [](const Game& g) { return g.life != nullptr; }}, // life.h: the resident in reach
      {"travel", "T", 1, "FAST TRAVEL", [](const Game& g) { return g.xf && g.xf->has("fast_travel"); }}, // extras_f.h
      {"charge", "G", 1, "CHARGE TACKLE", [](const Game& g) { return g.xf && g.xf->has("charge_tackle"); }},
      {"torch", "Z", 1, "TORCH", [](const Game& g) { return g.xf && g.xf->has("torch"); }},
      {"hold_charge", "C", 1, "HOLD TO CHARGE", [](const Game& g) { return g.xf && g.xf->has("hold_charge"); }},
      {"hyperjump", "X", 1, "HYPERSPACE", [](const Game& g) { return g.xf && g.xf->has("hyperspace"); }},
      {"heal", "5", 1, "DRINK A POTION", [](const Game& g) { return g.sti && !g.tac && g.sti->has("healing_items"); }}, // standin.h
      {"grapple", "Q", 1, "GRAPPLE", [](const Game& g) { return g.sti && !g.tac && g.sti->has("grapple"); }},
      {"summon", "3", 1, "SUMMON HELPERS", [](const Game& g) { return g.sti && g.sti->has("summons"); }},
      {"reveal", "4", 1, "REVEAL THE GHOST", [](const Game& g) { return g.sti && !g.tac && g.sti->has("ghost_hunt"); }},
      {"kart_item", "F", 4, "USE THE ITEM", [](const Game& g) { return g.sti && g.sti->has("kart_items"); }},
      {"bail", "R", 1, "PAY BAIL", [](const Game& g) { return g.xd && g.rec.contains("jail"); }}, // extras_d.h
      {"emote", "G", 1, "EMOTE", [](const Game& g) { return g.xd && g.rec.contains("emotes"); }},
      {"boomerang", "Q", 1, "THROW BOOMERANG", [](const Game& g) { return g.xd && g.rec.contains("boomerang"); }},
      {"gel", "Z", 1, "THROW GEL", [](const Game& g) { return g.xd && g.rec.contains("gel"); }},
      {"rewind", "T", 1, "REWIND TIME (HOLD)", [](const Game& g) { return g.xh && g.xh->has("time_rewind"); }},
      {"ads", "Left Alt", 1, "AIM DOWN SIGHTS (HOLD)", [](const Game& g) { return g.xh && g.xh->has("ads"); }},
      {"decorate", "G", 1, "DECORATE", [](const Game& g) { return g.xi && g.xi->has("decorating"); }}, // extras_i.h
      {"parley", "T", 1, "PAY A FOE OFF", [](const Game& g) { return g.xi && g.xi->has("diplomacy"); }},
      {"level_next", "Q", 1, "NEXT LEVEL", [](const Game& g) { return g.xi && g.xi->has("level_select"); }},
      {"world_next", "T", 1, "NEXT MAP NODE", [](const Game& g) { return g.xi && g.xi->has("overworld_map"); }},
      {"vfire", "F", 4, "VEHICLE GUN", [](const Game& g) { return g.xi && g.xi->has("vehicle_combat"); }},
      {"atb", "R", 1, "STRIKE (GAUGE FULL)", [](const Game& g) { return g.xi && g.xi->has("active_time"); }},
      {"vbuild", "G", 4, "FIT A PART", [](const Game& g) { return g.xi && g.xi->has("vehicle_building"); }},
      {"tpause", "X", 1, "REAL-TIME PAUSE", [](const Game& g) { return g.xj && g.xj->has("real_time_pause"); }}, // extras_j.h
      {"slowmo", "V", 1, "BULLET TIME (HOLD)", [](const Game& g) { return g.xj && g.xj->has("bullet_time"); }},
      {"dig", "G", 1, "DIG AT THE MAP'S MARK", [](const Game& g) { return g.xj && g.xj->has("treasure_maps"); }},
      {"zone", "Z", 1, "ZONE A PLOT", [](const Game& g) { return g.xj && g.xj->has("city_zoning"); }},
      {"approve", "1", 1, "ALLOW THE VISITOR", [](const Game& g) { return g.xj && g.xj->has("document_checking"); }},
      {"deny", "2", 1, "DENY THE VISITOR", [](const Game& g) { return g.xj && g.xj->has("document_checking"); }},
      {"flip_gravity", "X", 1, "FLIP GRAVITY", [](const Game& g) { return g.xk && g.xk->has("gravity_flip"); }}, // extras_k.h
      {"photo", "C", 1, "TAKE A PHOTO", [](const Game& g) { return g.xk && g.xk->has("photography"); }},
      {"photo_mode", "V", 1, "PHOTO MODE", [](const Game& g) { return g.xk && g.xk->has("photo_mode"); }},
      {"serve", "E", 1, "SERVE ORDER", [](const Game& g) { return g.xk && g.xk->has("order_serving"); }},
      {"accuse", "R", 1, "ACCUSE", [](const Game& g) { return g.xk && g.xk->has("social_deduction"); }},
      {"settings", "C", 1, "SETTINGS", [](const Game& g) { return g.xg && g.xg->has("settings_menu"); }}, // extras_g.h
      {"taunt", "T", 3, "TAUNT", [](const Game& g) { return g.xb && g.xb->spec.contains("taunt"); }}, // extras_b.h taunt-aggro
      {"spell", "R", 1, "CAST SPELL", [](const Game& g) { return g.xg && g.xg->has("magic"); }},
      {"spell_next", "Q", 1, "NEXT SPELL", [](const Game& g) { return g.xg && g.xg->has("magic"); }},
      {"zoom_in", "Z", 1, "ZOOM IN", [](const Game& g) { return g.xg && g.xg->has("camera_zoom"); }},
      {"zoom_out", "X", 1, "ZOOM OUT", [](const Game& g) { return g.xg && g.xg->has("camera_zoom"); }},
      {"scores", "X", 1, "SCOREBOARD", [](const Game& g) { return g.match && g.rec.value("scoreboard", json(true)) != false; }}, // match.h (Tab is the orbit's lock-on)
      {"cover", "C", 1, "TAKE / LEAVE COVER", [](const Game& g) { return g.arena && g.arena->mobs.cover; }}, // cover.h
      {"fight_lp", "R", 16, "LIGHT PUNCH", [](const Game& g) { return g.versus != nullptr; }}, // versus.h: where 16, the bout takes these keys
      {"fight_hp", "T", 16, "HEAVY PUNCH", [](const Game& g) { return g.versus != nullptr; }},
      {"fight_lk", "F", 16, "LIGHT KICK", [](const Game& g) { return g.versus != nullptr; }},
      {"fight_hk", "G", 16, "HEAVY KICK", [](const Game& g) { return g.versus != nullptr; }},
      {"fight_throw", "E", 16, "THROW / BREAK", [](const Game& g) { return g.versus != nullptr; }},
      {"build_next", "E", 1, "NEXT BUILDING", [](const Game& g) { return g.build != nullptr; }}, // build.h: the tool (then none)
      {"build_prev", "Q", 1, "LAST BUILDING", [](const Game& g) { return g.build != nullptr; }},
      {"build_rotate", "R", 1, "TURN BUILDING", [](const Game& g) { return g.build != nullptr; }},
      {"tower_kind", "T", 1, "NEXT TOWER KIND", [](const Game& g) { return g.towers != nullptr; }}, // towers.h
      {"train", "Z", 1, "TRAIN AT THE SELECTED", [](const Game& g) { return g.rts != nullptr; }}, // rts.h
      {"research", "X", 1, "RESEARCH", [](const Game& g) { return g.rts != nullptr; }},
      {"build", "F", 1, "PLACE / UPGRADE PIECE", [](const Game& g) { return g.snap != nullptr; }}, // snap.h
      {"break", "G", 1, "BREAK PIECE", [](const Game& g) { return g.snap != nullptr; }},
      {"piece", "R", 1, "NEXT PIECE KIND", [](const Game& g) { return g.snap != nullptr; }},
      {"actions", "V", 1, "ACTIONS (BREW, PET, SONG, SIT, BRIBE)", [](const Game& g) { return Xc::menu(g); }}, // extras_c.h
      {"board_left", "A", 1, "MOVE LEFT", board_table}, // gridboard.h fall: the arrows stay alternates (Up: hard drop)
      {"board_right", "D", 1, "MOVE RIGHT", board_table},
      {"board_soft", "S", 1, "SOFT DROP", board_table},
      {"board_hard", "W", 1, "HARD DROP", [](const Game& g) { return board_on(g, "hard_drop", true); }}, // "hard_drop": false: no row
      {"board_turn_cw", "E", 1, "TURN RIGHT", board_table},
      {"board_turn_ccw", "Q", 1, "TURN LEFT", board_table},
      {"board_hold", "Z", 1, "HOLD", [](const Game& g) { return board_on(g, "hold", false); }},
      {"board_flash", "R", 1, "FLASH FIRE", [](const Game& g) { return board_on(g, "flash", false); }},
      {"board_next", "F", 1, "HIDE / SHOW NEXT", [](const Game& g) { return board_on(g, "next_toggle", false); }},
      {"board_pause", "R", 1, "PAUSE", [](const Game& g) { return board_on(g, "pause_key", false); }},
  };
  return list;
}

// W A S D are available for movement. The allocator uses these other play keys before trying chords or the action panel.
static const int PLAY[] = {SDL_SCANCODE_Q, SDL_SCANCODE_E, SDL_SCANCODE_R, SDL_SCANCODE_T, SDL_SCANCODE_F, SDL_SCANCODE_G, SDL_SCANCODE_Z,
                           SDL_SCANCODE_X, SDL_SCANCODE_C, SDL_SCANCODE_V, SDL_SCANCODE_B, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3,
                           SDL_SCANCODE_4, SDL_SCANCODE_5};
static const int RIGHT_PLAY[] = {SDL_SCANCODE_U, SDL_SCANCODE_I, SDL_SCANCODE_O, SDL_SCANCODE_P, SDL_SCANCODE_H, SDL_SCANCODE_J,
                                SDL_SCANCODE_K, SDL_SCANCODE_L, SDL_SCANCODE_N, SDL_SCANCODE_M, SDL_SCANCODE_SEMICOLON,
                                SDL_SCANCODE_COMMA, SDL_SCANCODE_PERIOD}; // B is already in PLAY
static const int MODS[] = {SDL_SCANCODE_LSHIFT, SDL_SCANCODE_LALT, SDL_SCANCODE_LCTRL};
static constexpr int CHORD = 512; // keymap: scancode + CHORD * (1 + its modifier's place in MODS)
static bool relay_rebindable(const std::string& action) {
  return action == "jump" || action == "relay_forward" || action == "relay_backward" ||
      action == "relay_left" || action == "relay_right" || action == "relay_use" ||
      action == "relay_clear" || action == "relay_reset";
}
static bool relay_binding_allowed(int scancode, const json& rec) {
  return std::find(std::begin(PLAY), std::end(PLAY), scancode) != std::end(PLAY) ||
      std::find(std::begin(MODS), std::end(MODS), scancode) != std::end(MODS) ||
      scancode == SDL_SCANCODE_W || scancode == SDL_SCANCODE_A || scancode == SDL_SCANCODE_S ||
      scancode == SDL_SCANCODE_D || (scancode == SDL_SCANCODE_SPACE && Relay::look(rec) != "portal");
}

bool Game::normal_key(int sc) {
  for (int k : PLAY) if (sc == k) return true;
  for (int k : MODS) if (sc == k) return true;
  return sc == SDL_SCANCODE_W || sc == SDL_SCANCODE_A || sc == SDL_SCANCODE_S || sc == SDL_SCANCODE_D;
}
bool Game::right_play_key(int sc) {
  return std::find(std::begin(RIGHT_PLAY), std::end(RIGHT_PLAY), sc) != std::end(RIGHT_PLAY);
}
bool Game::keyboard_only_play() const {
  if (fp || box || orbit || cursor || arena || guns || relay || (top && (top->aim_by == "mouse" || !top->click.empty()))) return false;
  const auto setting = rec.find("keyboard_only_play");
  return setting == rec.end() ? versus != nullptr : setting->is_boolean() && setting->get<bool>();
}
bool Game::kept_key(int sc) { return sc == SDL_SCANCODE_SPACE || sc == SDL_SCANCODE_TAB || sc == SDL_SCANCODE_F12; }

const Game::KeyAction* Game::key_row(const std::string& action) {
  static const std::map<std::string, const KeyAction*> rows = [] {
    std::map<std::string, const KeyAction*> m;
    for (auto& a : key_actions()) m[a.action] = &a;
    return m;
  }();
  auto i = rows.find(action);
  return i == rows.end() ? nullptr : i->second;
}

int Game::dkey(const std::string& action) { const KeyAction* r = key_row(action); return r ? (int)SDL_GetScancodeFromName(r->key) : 0; }

int Game::bind(const std::string& action) const {
  if (auto i = keymap.find(action); i != keymap.end()) return i->second;
  const KeyAction* r = key_row(action);
  return r ? (int)SDL_GetScancodeFromName(r->key) : 0;
}
int Game::key(const std::string& action) const { return bind(action) % CHORD; }
int Game::key_mod(const std::string& action) const { int b = bind(action); return b >= CHORD ? MODS[b / CHORD - 1] : 0; }

static std::string name_of(int sc) { return to_upper(SDL_GetScancodeName((SDL_Scancode)sc)); }
std::string Game::key_name(const std::string& action) const {
  for (size_t i = 0; i < overflow.size(); i++)
    if (overflow[i] == action) { // the panel key once per page, then its number
      std::string s;
      for (size_t p = 0; p <= i / 5; p++) s += key_name("panel") + " ";
      return s + std::to_string(i % 5 + 1);
    }
  int m = key_mod(action);
  return (m ? name_of(m) + "+" : "") + name_of(key(action));
}

int Game::modal() const {
  return (map && map->open ? 8 : 0) | (versus ? 16 : 0) | (xf && !xf->offer.empty() ? 32 : 0) | (talk && !talk->choices.empty() ? 64 : 0) | (panel_open ? 128 : 0);
}

bool Game::press(const std::string& action, int i) const {
  if (i == 0 && fire_t > 0 && fire == action) return true; // picked on the panel
  if (!keys || typing) return false;
  int b = bind(action), c = b % CHORD + i;
  if (c <= 0 || c >= 512 || !keys[c]) return false;
  if (b >= CHORD) return keys[MODS[b / CHORD - 1]] != 0;
  for (int m = 0; m < 3; m++)
    if (keys[MODS[m]] && chords.count(c + CHORD * (m + 1))) return false; // the chord's press, not this key's
  if (int open = modal(); open) { // a context that is open takes its keys: the others on them wait (game.h `where`)
    if (panel_open && c >= SDL_SCANCODE_1 && c <= SDL_SCANCODE_5) return false; // the panel's 1-5
    const KeyAction* r = key_row(action);
    for (auto& o : key_actions())
      if (int ob = bind(o.action); (o.where & open & ~128) && !(r && (r->where & o.where & open)) && ob <= b + i && b + i < ob + o.span && o.live(*this)) return false;
  }
  return true;
}

std::vector<std::string> Game::key_lines() const {
  std::vector<std::string> out;
  for (auto& a : key_actions())
    if (!a.fixed && a.live(*this) && std::find(overflow.begin(), overflow.end(), a.action) == overflow.end())
      out.push_back(key_name(a.action) + (a.span > 1 ? "-" + name_of(key(a.action) + a.span - 1) : "") +
                    (pad && a.span == 1 && !key_mod(a.action) && pad_name(key(a.action)) ? std::string(" (") + pad_name(key(a.action)) + ")" : "") + ": " + a.says);
  for (auto& o : overflow) out.push_back(key_name(o) + ": " + key_row(o)->says);
  return out;
}

std::string Game::input_notice(const json& rec, bool pad) {
  if (rec.value("input", "keyboard") != "controller") return "Best played with keyboard and mouse";
  return pad ? "Best played with a controller (keyboard also works)" : "Best played with a controller: connect an Xbox controller, or use the keyboard keys below";
}

void Game::panel_pick(int i) {
  if (i < 0 || i >= (int)overflow.size()) return;
  fire = overflow[i], fire_t = 2, panel_open = false;
}

void Game::settle_keys() {
  ORE_HOOK("keys");
  json own = rec.is_object() && rec.contains("keys") && rec["keys"].is_object() ? rec["keys"] : json::object();
  if (relay && rec.value("quiet_controls", false))
    for (const auto& [action, value] : relay_key_overrides.items())
      if (relay_rebindable(action) && value.is_number_integer()) {
        const int scancode = value.get<int>();
        if (!relay_binding_allowed(scancode, rec)) continue;
        keymap[action] = scancode;
        own[action] = true;
      }
  const bool both_hands = keyboard_only_play();
  std::vector<int> candidates(std::begin(PLAY), std::end(PLAY));
  if (both_hands) candidates.insert(candidates.end(), std::begin(RIGHT_PLAY), std::end(RIGHT_PLAY));
  else
    for (auto& [action, binding] : keymap)
      if (right_play_key(binding % CHORD)) {
        binding = dkey(action); // this also preserves J for the achievements menu
        own.erase(action);
      }
  const auto base = keymap;
  for (int reserve = 0; reserve < 2; reserve++) { // a second go keeps the panel's key when something did not fit
    overflow.clear(), chords.clear();
    std::vector<std::pair<int, int>> taken; // bind (scancode + chord), where it acts
    auto free_at = [&](int b, int span, int where) {
      for (auto& [k, w] : taken)
        if (k >= b && k < b + span && (w & where)) return false;
      return true;
    };
    auto take = [&](int b, int span, int where) { for (int i = 0; i < span; i++) taken.push_back({b + i, where}); };
    if (cb) // an ability's own key (the record's "character") is the record's word: it holds its key first
      for (auto& id : cb->abilities())
        if (int c = (int)SDL_GetScancodeFromName(cb->spec.value("abilities", json::object()).value(id, json::object()).value("key", "").c_str());
            c && (both_hands || !right_play_key(c))) take(c, 1, 3);
    for (int pass = 0; pass < 2; pass++) { // the record's own "keys" first, then the table's order
      if (reserve && pass == 1) { // the panel's key, after the record's own: a record that gave its key away (the tactical game's B is BUY) moves it to a free play key
        int w = key_row("panel")->where, b = bind("panel");
        for (int c : candidates)
          if (!free_at(b, 1, w)) b = c;
        keymap["panel"] = b, take(b, 1, w);
      }
      for (auto& a : key_actions()) {
        if (!strcmp(a.action, "panel") || own.contains(a.action) != (pass == 0) || !a.live(*this)) continue;
        int b = bind(a.action);
        if (!free_at(b, a.span, a.where) && pass == 1 && a.span == 1) {
          b = 0;
          for (int c : candidates)
            if (free_at(c, 1, a.where)) { b = c; break; }
          int order[3] = {0, 1, 2}; // a chord: modifiers no live action here holds first, the action's own key first
          std::stable_sort(order, order + 3, [&](int x, int y) { return free_at(MODS[x], 1, a.where) > free_at(MODS[y], 1, a.where); });
          for (int mi = 0; mi < 3 && !b; mi++)
            for (int j = -1; j < (int)candidates.size() && !b; j++)
              if (int k = j < 0 ? key(a.action) : candidates[j], c = k + CHORD * (order[mi] + 1);
                  std::find(candidates.begin(), candidates.end(), k) != candidates.end() && free_at(c, 1, a.where)) b = c;
          if (!b) { overflow.push_back(a.action), keymap[a.action] = 0; continue; }
          keymap[a.action] = b;
        } else if (!free_at(b, a.span, a.where) && pass == 1) {
          int order[3] = {0, 1, 2};
          std::stable_sort(order, order + 3, [&](int x, int y) { return free_at(MODS[x], 1, a.where) > free_at(MODS[y], 1, a.where); });
          for (int mi = 0; mi < 3; mi++)
            if (int c = key(a.action) + CHORD * (order[mi] + 1); free_at(c, a.span, a.where)) { keymap[a.action] = b = c; break; }
        }
        take(b, a.span, a.where);
        if (b >= CHORD)
          for (int i = 0; i < a.span; i++) chords.insert(b + i);
      }
    }
    if (overflow.empty() || reserve) break;
    keymap = base;
  }
}

static std::map<std::string, int> key_table(const json& rec) { // the defaults and the record's "keys" ("E", "Shift+E")
  std::map<std::string, int> m;
  for (auto& a : Game::key_actions()) m[a.action] = (int)SDL_GetScancodeFromName(a.key);
  if (rec.is_object() && rec.contains("keys") && rec["keys"].is_object())
    for (auto& [action, name] : rec["keys"].items()) {
      std::string n = name.is_string() ? name.get<std::string>() : "";
      int mod = 0;
      for (int i = 0; i < 3; i++)
        if (std::string p = std::string(i == 0 ? "Shift" : i == 1 ? "Alt" : "Ctrl") + "+"; n.rfind(p, 0) == 0) n = n.substr(p.size()), mod = i + 1;
      int c = (int)SDL_GetScancodeFromName(n.c_str());
      if (c > 0) m[action] = c + CHORD * mod;
      else log_line("keys: no key called %s for '%s'", name.dump().c_str(), action.c_str());
    }
  return m;
}

bool Game::capture_relay_key(int scancode) {
  if (!pause_on || page != 1 || !relay || !rec.value("quiet_controls", false) || !relay_rebindable(relay_rebind)) return false;
  if (scancode == SDL_SCANCODE_ESCAPE) {
    relay_rebind.clear();
    relay_key_message.clear();
    return true;
  }
  if (!relay_binding_allowed(scancode, rec)) {
    relay_key_message = "Choose an action key";
    return true;
  }
  for (const auto& action : key_actions())
    if (action.live(*this) && action.where & 1 && action.action != relay_rebind &&
        scancode >= bind(action.action) && scancode < bind(action.action) + action.span) {
      relay_key_message = "That key is already assigned";
      return true;
    }
  relay_key_overrides[relay_rebind] = scancode;
  keymap = key_table(rec);
  settle_keys();
  write_atomic(user_file("relay_keys.json"), relay_key_overrides.dump(2));
  relay_rebind.clear();
  relay_key_message = "Key changed";
  return true;
}

void Game::reset_relay_keys() {
  relay_key_overrides = json::object();
  keymap = key_table(rec);
  settle_keys();
  write_atomic(user_file("relay_keys.json"), relay_key_overrides.dump(2));
  relay_rebind.clear();
  relay_key_message = "Default keys restored";
}

void Game::load_record(Level&& l) {
  ORE_HOOK("setup");
  const bool continuing_load = _go == 1 || _go == 3;
  const double carried_time = _go == 1 && _carry_speedrun_timer ? _speedrun_seconds : 0;
  _carry_speedrun_timer = false;
  const float prior_load_time = continuing_load && state == "loading" ? load_t : 0.f;
  if (!continuing_load) transfer_screen = Relay::look(l.rec) == "portal2" ? "entry" : "";
  set_pause(false);
  Progress::save_before_leaving(*this); // use the old record before replacing it
  free_all();
  rec = l.rec;
  if (rec.contains("doomer_shooter")) {
    doomer = std::make_shared<Doomer::Runtime>();
    fp = true;
    has_gen = false;
    stance.reset();
    orbit.reset();
    cams.reset();
    cursor.reset();
    top.reset();
    side.reset();
    ui.reset();
    seats.reset();
    map.reset();
    rides.reset();
    clk.reset();
    trig.reset();
    talk.reset();
    prog.reset();
    xi.reset();
    xg.reset();
    xf.reset();
    xh.reset();
    approved_play_armed = approved_pointer_mode = false;
    happened.list.clear();
    _go = 0;
    _want = nullptr;
    _speedrun_seconds = 0;
    hud.clear();
    hud_visible = true;
    if (doomer->configure(rec,true)) {
      level.env = doomer->world.env;
      _speedrun_timer = doomer->hud.timer_enabled;
      doomer->spawn(*this);
      if (doomer->stage.number == 1) {
        doomer->hud.screen = Doomer::Screen::Title;
        doomer->hud.activity = Doomer::Activity::Ready;
        state = "title";
      }
    } else {
      _speedrun_timer = false;
      doomer->hud.activity = Doomer::Activity::LoadFailed;
      state = "title";
      if (status) status("doomer shooter: invalid authored stage");
    }
    pause_on = false;
    if (sfx) sfx("new_game_loaded");
    if (mouse) mouse(state == "play");
    return;
  }
  _speedrun_timer = rec.value("genre", "Walking sim") == "Walking sim" && rec.value("speedrun_timer", json()) == true;
  _speedrun_seconds = _speedrun_timer ? carried_time : 0;
  input_noted = false, input_note_t = 0;
  relay = Relay::make(rec);
  keymap = key_table(rec), use_near.clear();
  if (_go == 1) _go = 2; // the level the menu or a win asked for: same game, straight into play
  else _go = 0, chain = rec.value("prompt", rec.value("title", "")), _want = nullptr;
  level = std::move(l.level);
  map = nullptr; // maps_radar_fog: its picture job (which reads gen) ends before gen is replaced
  gen = std::move(l.gen);
  has_gen = l.has_gen;
  body = std::move(l.body);
  box = l.box;
  arena = l.arena;
  rides = l.rides;
  race = l.race;
  phys = l.phys;
  roads = l.roads;
  creatures.clear(), turns.clear();
  _creatures(level, {INT_MIN, 0});
  for (auto& [c, w] : gen.chunks) _creatures(w, c);
  fp = rec.value("fp", rec.value("genre", "") == "Walking sim" || rec.value("genre", "") == "Block sandbox");
  Ui::load(*this), Pack::load(*this); // the record's "ui" and "pack" bases (nothing without those keys)
  CharBuild::load(*this);              // the record's "character" (rpg_character_build)
  Xb::load(*this); // the record's "extras_b" (extras_b.h)
  Econ::load(*this); // the record's "economy" (economy.h; nothing without it)
  Extras::load(*this); // the record's extras_a keys (extras_a_game.cpp; nothing without them)
  Loot::load(*this);                   // the record's "loot" (loot_rarity_generator; after the pack it puts items in)
  orbit = rec.contains("orbit") && rec["orbit"].is_object() ? std::make_shared<Orbit>(rec["orbit"]) : nullptr; // third_person_camera_and_aim
  if (const auto views = rec.find("camera_views"); views != rec.end() && views->is_object()) {
    if (orbit) orbit->configure_views(*views);
    else {
      auto foot = std::make_shared<Orbit>(json::object());
      if (foot->configure_views(*views)) orbit = std::move(foot);
    }
  }
  plat = Plat::make(rec); // platformer_movement: null without "platformer"
  pace = Pace::make(rec); // pace.h: the auto-player's human pace and the built_until edge (null: neither)
  stance = rec.contains("stances") && rec["stances"].is_object() ? std::make_shared<Stance>(rec["stances"], rec) : nullptr, stand = 1; // movement_stances_stamina
  jump_stamina_cost = !box && !plat && rec.value("genre", "Walking sim") == "Walking sim"
    ? std::max(0.0f, num(rec, "jump_stamina", 0)) : 0;
  if (orbit) fp = true; // its controls are first person's (W walks where the camera looks); the camera and the body are its own
  side = rec.contains("side") && rec["side"].is_object() && !box ? std::make_shared<Side>(rec) : nullptr; // side_view_mode
  if (side) fp = false;
  TopDown::setup(*this); // top_down_mode: on only with the record's "top_down"
  swim = l.swim; // swimming_deep_water (null without "swim")
  Cams::setup(*this);    // fixed_and_bank_cameras: on only with the record's "cams" (before Trig::setup: its zones are trigger rules)
  if (sfx) sfx("new_game_loaded");
  flags.clear();          // a new record starts with no flags (Progress::setup may bring a slot's back)
  Progress::setup(*this); // on only with the record's "saves"
  Pieces::setup(*this);   // on only with items that have a "kind"
  Snap::setup(*this), Factory::setup(*this); // snap_piece_building, factory_logistics: on only with "snap" / "factory"
  happened.list.clear(); // the last record's listeners go; each base that hears the game adds its own again
  Progress::hear(*this);  // autosave after selected progress events
  SoundFeedback::hear(*this);
  Pack::hear(*this);      // optional currency rewards from existing game events
  Ach::hear(*this);       // achievements (when on)
  Xb::hear(*this);        // extras_b (extras_b.h)
  Trig::setup(*this);     // on only with the record's "triggers"
  Talk::setup(*this);     // the record's "talk" (nothing without it)
  waves = Waves::make(rec); // wave_spawner_director: on only with "waves"
  xc = Xc::make(rec);     // extras_c: on only with its own keys
  Abl::setup(*this);      // on only with the record's "abilities" (abilities.h)
  Quest::setup(*this);    // on only with the record's "quests" (built on the trigger table)
  stealth = Stealth::make(rec); // stealth_detection: on only with "stealth"
  stalker = Stalker::make(rec); // stalker_threat_ai: on only with "stalker"
  adv = Adv::make(rec);         // adventure_interaction: on only with "adventure" (and "pack")
  _reset();
  Cursor::setup(*this); // on only with the record's "cursor"
  if (box) box->setup(*this);
  if (arena) arena->setup(*this);
  towers = arena ? Towers::make(rec) : nullptr; // tower_defence: on only with "towers" (and "combat")
  if ((rts = arena ? Rts::make(rec) : nullptr)) rts->setup(*this); // strategy_base: on only with "rts" (and "combat")
  if ((match = arena ? Match::make(rec) : nullptr)) match->setup(*this); // match_shell_teams_rounds: on only with "match" (and "combat")
  if ((tac = match ? Tac::make(rec) : nullptr)) tac->setup(*this); // tactical_ability_shooter (tactical.h)
  Squad::setup(*this); // squad_companions_and_revive: on only with the record's "squad" (needs the world's creatures)
  if (stealth) stealth->setup(*this);
  if (adv) adv->setup(*this);
  if (stalker) stalker->setup(*this);
  if (rides) rides->setup(*this);
  if (roads) Roads::setup(*this); // road_network_traffic: traffic and people on the roads (makes rides if none)
  if ((board = rides ? Board::make(rec) : nullptr)) board->setup(*this); // board_trick_sports: on only with "board" (and "vehicles")
  if ((xh = Xh::make(rec))) xh->setup(*this); // extras_h: its own record keys (nothing without them)
  if ((trav = Trav::make(rec))) trav->setup(*this); // traverse.h: "traverse" (nothing without it)
  air_jump = AirJump::State::make(*this);
  if ((xi = Xi::make(rec))) xi->setup(*this); // extras_i: its own record keys
  if ((xj = Xj::make(rec))) xj->setup(*this); // extras_j: its own record keys
  if ((xk = Xk::make(rec))) xk->setup(*this); // extras_k: its own record keys
  if ((xg = Xg::make(rec))) xg->setup(*this); // extras_g: its own record keys (nothing without them)
  if ((xf = Xf::make(rec))) xf->setup(*this); // extras_f: its own record keys (nothing without them)
  if (phys) phys->setup(this);
  if ((sti = StandIn::make(rec))) sti->setup(*this); // standin.h: mechanics on stand-in models (nothing without their keys)
  shot =phys ? Shot::make(rec) : nullptr; // aim_power_shot: on only with "shot" (and "physics")
  if ((sport = phys ? Sport::make(rec) : nullptr)) sport->setup(*this); // ball_sport_team_ai: on only with "sport" (and "physics")
  Guns::load(*this); // guns_hitscan_projectile (nothing without the record's "guns")
  Clock::setup(*this); // on only with the record's "clock"
  Map::setup(*this);   // on only with the record's "map"
  Run::setup(*this);   // roguelike_run: on only with the record's "run" (what the floor before handed on)
  Seats::setup(*this); // local_multiplayer_split_screen: on only with the record's "seats"
  scroll = Scroll::make(*this); // forced_scroll_stage: on only with "scroll" (its boxes after the level's pieces')
  Life::setup(*this);  // npc_life_sim: on only with the record's "life" (after the talk, pack and clock it reads)
  if ((versus = l.versus)) versus->setup(*this); // versus_fighting_core: on only with the record's "versus"
  Build::setup(*this); // grid_build_mode: on only with the record's "build" (and "cursor")
  Battle::setup(*this); // turn_based_battle_loop: on only with the record's "battle" (and "abilities")
  ExtrasD::setup(*this); // extras_d: fifteen small mechanics, each on by its own record key
  if ((xe = box ? nullptr : ExtrasE::make(rec))) xe->setup(*this); // extras_e.h: each key its own mechanic (walking sim only)
  if ((sect = box ? nullptr : l.sect)) sect->setup(*this); // sections.h: stretches that hand the player over (walking sim only)
  settle_keys(); // after every base: which actions this game has
  _loading_screen();
  load_t = prior_load_time;
  platform_fight = PlatformFight::make(rec);
  PlatformFight::attach(*this);
  PM::attach(*this);
  floodworks = Floodworks::make(rec);
  Floodworks::attach(*this);
}

// The words of a name, lower case, every run of other characters one space, with a space at each end (" no man s sky ").
static std::string spaced(const std::string& t) {
  std::string o = " ";
  for (unsigned char c : t) o += std::isalnum(c) ? (char)std::tolower(c) : ' ';
  std::string r;
  for (char c : o + " ") if (!(c == ' ' && !r.empty() && r.back() == ' ')) r += c;
  return r;
}
// The known game the prompt names (a genres.json alias, as whole words), "" for none.
std::string Game::named_title(const std::string& prompt) {
  std::string k = spaced(prompt);
  for (auto& a : json_get(Lib::read_ref("res://library/genres.json", Json::object()), "aliases", Json::array()))
    if (std::string w = spaced(json_get(a, "word", "").get<std::string>()); w.size() > 2 && k.find(w) != std::string::npos) return w.substr(1, w.size() - 2);
  return "";
}

// The name a game is shown under: the prompt the owner typed (stored censored) in title case, else its title. A prompt
// that names a known game shows the record's own title instead (rule 6: another game's name is never on screen).
std::string Game::game_name(const json& r) {
  std::string p = strip_edges(Lib::censor(r.value("prompt", "")));
  if (p.empty() || r.value("by", "") == "title-scenario" ||
      (!r.value("title", "").empty() && !named_title(p).empty())) return r.value("title", "GAME");
  std::vector<std::string> words;
  for (auto& w : split(p, " ")) words.push_back(to_upper(left(w, 1)) + u8(u32(w).substr(1)));
  return join(words, " ");
}

void Game::_loading_screen() {
  load_visible = transfer_screen != "passage";
  load_alpha = load_visible ? 1.f : 0.f;
  load_t = 0;
  state = "loading";
  hud_visible = false;
}

void Game::_reset() {
  ORE_HOOK("start");
  state = "title";
  approved_play_armed = approved_pointer_mode = false;
  _t = _stuck_t = _fix_t = 0;
  _tries = 0;
  if (air_jump) air_jump->load(json::object());
  jump_stamina = {};
  _linger = 0;
  _dest = _glance = _grid_at = glm::vec3(INF);
  player.position = v3(rec.value("start", json{0, 0, 0}));
  if (has_gen) player.position.y += (float)gen.height(player.position.x, player.position.z); // an endless world has hills
  player.velocity = glm::vec3(0);
  _last_pos = _safe = player.position;
  yaw = atan2f(-_roam.x, -_roam.z); // start looking the way the explorer will walk
  pitch = 0;
  if (relay) relay->reset(*this);
  _cont = _has_progress(), _confirm = false;
  menu_sel = _cont ? 1 : 0;
  if (_cont && rec.contains("campaign_routes")) menu_sel = (int)menu_items().size() - 1;
  _menu_hud();
  Trig::start(*this);
  Quest::start(*this);
  if (cams) cams->start(*this);
  Progress::start(*this);
  if (waves) waves->start();
  if (scroll) scroll->restart(*this); // forced_scroll_stage: the stage from its start
  if (towers) towers->start();
  if (sect) sect->reset(*this); // sections.h: from the start, none done
}

// ---------- the main menu and the levels after this one ----------
static std::string key_of(const json& r) { return r.value("prompt", r.value("title", "")); }
static json levels() { json p = read_json(user_file("levels.json")); return p.is_object() ? p : json::object(); }
static json record_of(const std::string& key) { // a game record of the library by its key (null if there is none)
  const Json& lib = Lib::read_ref(Lib::PROMPTS, Json::object());
  return lib.contains("game") && lib["game"].contains(key) && lib["game"][key].is_object() ? json::parse(lib["game"][key].dump()) : json();
}

#include "doomer_session.inc"

static std::string saved_stage_for(const json& stages, const std::string& chain, const json& record) {
  const auto checkpoint = stages.find(chain);
  if (checkpoint == stages.end() || !checkpoint->is_string()) return {};
  const auto key = checkpoint->get<std::string>();
  const auto campaign = record.value("relay_campaign", "");
  if (campaign.empty()) return key;
  const auto stage = record_of(key);
  if (stage.is_object()) return stage.value("relay_campaign", "") == campaign ? key : std::string{};
  // A revised chamber may combine previously separate puzzle stages into one room.
  const auto suffix = key.find("__");
  if (suffix != std::string::npos && key.rfind(chain + " ", 0) == 0) {
    const auto primary = key.substr(0, suffix);
    if (key_of(record) == chain && primary == chain + " " + record.value("campaign_stage", "")) return chain;
    const auto room = record_of(primary);
    if (room.is_object() && room.value("relay_campaign", "") == campaign) return primary;
  }
  return {};
}

bool Game::_has_progress() const { // the block world's save; else a level reached further on in this game
  if (box) return !box->saved.empty();
  if (prog) return Progress::menu(*this).size() > 1; // a saved slot
  return !saved_stage_for(levels(), chain, rec).empty();
}

static const json& front_pages(const json& rec) { static const json none = json::array(); return rec.contains("front") && rec["front"].is_array() ? rec["front"] : none; }

std::vector<std::string> Game::menu_items() const {
  if (front >= 0) { // a record's own page after NEW GAME (an episode, a skill)
    std::vector<std::string> v;
    for (auto& it : front_pages(rec)[front].value("items", json::array())) v.push_back(it.value("text", "") + (it.value("locked", false) ? " (LOCKED)" : ""));
    return v;
  }
  if (tactical_hub() && state == "title") return tactical_menu_items();
  if (rec.contains("chamber_select")) return {"PLAY", "CHAMBER SELECT"};
  if (rec.contains("campaign_routes") && rec["campaign_routes"].is_array() && !rec["campaign_routes"].empty()) {
    std::vector<std::string> choices;
    for (const auto& route : rec["campaign_routes"]) choices.push_back(route.at("text").get<std::string>());
    if (_cont) choices.emplace_back("CONTINUE");
    return choices;
  }
  if (tac) return {"QUEUE FOR A MATCH"}; return prog ? Progress::menu(*this) : _cont ? std::vector<std::string>{"NEW GAME", "CONTINUE"} : std::vector<std::string>{"NEW GAME"}; }

void Game::show_tactical_hub() {
  state = "title";
  hud_visible = true;
  hud_t = _t = 0;
  menu_sel = tac->hub_browse = 0;
  approved_play_armed = approved_pointer_mode = false;
  tac->hub_tab = "PLAY";
  if (mouse) mouse(false);
  _menu_hud();
}

void Game::_menu_hud() { // the game's name, a blank line, one item a line (the picked one marked)
  std::string t = (front >= 0 ? front_pages(rec)[front].value("title", "") : game_name(rec)) + "\n";
  std::vector<std::string> items = menu_items();
  for (int i = 0; i < (int)items.size(); i++) t += "\n" + (i == menu_sel ? "> " + (_confirm ? std::string("DELETE WORLD?") : items[i]) + " <" : items[i]);
  if (tac) t += "\n\nRANK " + tac->rank_name() + " (" + std::to_string(tac->rank_pts) + ")"; // tactical.h: the saved rank
  hud = t;
}

void Game::_start() {
  if (_go != 2) _speedrun_seconds = 0; // Menu start. A queued load already chose whether to carry the clock.
  state = "play", human_s = bot_s = 0;
  set_flag("results_open", false);
  set_flag("results_acknowledged", false);
  hud = "";
  if (box) box->_ui_dirty = true; // the hotbar and crosshair appear
  if (Relay::look(rec).empty()) sfx("game_start");
  happened("start", "");
}

std::string Game::speedrun_time_text() const {
  if (!_speedrun_timer) return {};
  const auto centis = static_cast<long long>(std::min(_speedrun_seconds * 100, 1e15));
  char time[32];
  std::snprintf(time, sizeof time, "%02lld:%02lld.%02lld", centis / 6000, centis / 100 % 60, centis % 100);
  return time;
}

// Up / down (W / S, arrows) and Enter / Space for the human; the auto-player takes the last item (CONTINUE if there,
// else NEW GAME) once tune menu_wait has passed.
void Game::_menu() {
  int n = (int)menu_items().size();
  const bool approved_play = Ui::approved_play_rect(*this, 640, 480).z > 0;
  if (tactical_hub() && tac->results_up) n = 2; // the results picture: PLAY AGAIN, MENU
  else if (approved_play) n = 1, menu_sel = 0;
  else if (tactical_hub() && Ui::art_rect(*this, "menu", "@0", 640, 480).z > 0) n = 1; // screen_art: PLAY only (the old tabs are not shown)
  bool up = keys && (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]), down = keys && (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]);
  if (!ai && !typing && ((up && !_up) || (down && !_down))) {
    if (approved_play) approved_pointer_mode = false;
    menu_sel = std::clamp(menu_sel + (down ? 1 : -1), 0, n - 1), _confirm = false;
    if (SoundFeedback::cue(rec, "menu_move") != "menu_move") sfx("menu_move"); // only a record that names it (none had a sound here)
  }
  _up = up, _down = down;
  if (ai && _t > tune["menu_wait"].get<float>() + (pace ? pace->choice_s() : 0.0f)) {
    int pick = tactical_hub() ? 0 : n - 1;
    if (rec.contains("campaign_routes")) {
      const auto choices = menu_items();
      const auto resume = std::find(choices.begin(), choices.end(), "CONTINUE");
      pick = resume == choices.end() ? 0 : static_cast<int>(resume - choices.begin());
    }
    if (rec.contains("chamber_select")) pick = 0;
    if (front >= 0) pick = front_pages(rec)[front].value("bot", 0);
    menu_choose(pick);
  }
  else if (!ai && !typing && accept) menu_choose(menu_sel);
  if (state == "title" && hud_t <= 0) _menu_hud();
}

void Game::open_chamber_select() {
  const json reached = json_get(read_json(user_file("relay_reached.json")), chain);
  const auto& cells = rec["chamber_select"];
  std::vector<Ui::MenuItem> items;
  for (size_t i = 0; i < cells.size(); ++i) {
    Ui::MenuItem item{cells[i].value("label", "")};
    const json stage = cells[i].value("stage", "");
    item.on = i == 0 || (reached.is_array() && std::find(reached.begin(), reached.end(), stage) != reached.end());
    items.push_back(item);
  }
  items.push_back(Ui::MenuItem{"BACK"});
  const int back = (int)cells.size();
  Ui::open(*this, {"CHAMBER SELECT", "", items, 6, 0,
                   [back](Game& g, int i) {
                     Ui::close(g);
                     if (i < 0 || i >= back) return;
                     json stage = record_of(g.rec["chamber_select"][i].value("stage", ""));
                     if (!stage.is_object()) return g.sfx("bump");
                     g._want = stage;
                   },
                   [back](Game&, std::string& why) { why = "go back to the title"; return back; },
                   [](Game& g, UiPanel& panel) {
                     const auto& list = g.rec["chamber_select"];
                     panel.title = panel.sel >= 0 && panel.sel < (int)list.size() ? list[panel.sel].value("name", "CHAMBER SELECT") : "CHAMBER SELECT";
                   }});
}

bool Game::relay_result(float delta) {
  if (!relay || !rec.contains("relay") || !rec["relay"].contains("result") || flag("results_acknowledged") ||
      (rec.contains("next") && rec["next"].is_string())) return false;
  if (!flag("results_open")) {
    const auto& result = rec["relay"]["result"];
    const json run = json_get(read_json(user_file("relay_run.json")), chain);
    const double seconds = run.is_object() ? run.value("time", 0.0) : human_s + bot_s;
    char clock[32];
    snprintf(clock, sizeof clock, "%d:%02d:%02d", (int)seconds / 3600, (int)seconds / 60 % 60, (int)seconds % 60);
    std::string lines = result.value("lines", "");
    const std::vector<std::pair<std::string, std::string>> fields{{"{time}", clock},
        {"{deaths}", std::to_string(run.is_object() ? run.value("deaths", 0) : relay->retries)}};
    for (const auto& [name, value] : fields)
      for (size_t at; (at = lines.find(name)) != std::string::npos;) lines.replace(at, name.size(), value);
    set_flag("results_open");
    Ui::result_panel(*this, result.value("title", ""), lines,
                     result.value("buttons", std::vector<std::string>{"PLAY AGAIN", "MENU"}), 1, [](Game& g, int i) {
                       Ui::close(g);
                       g.set_flag("results_open", false);
                       g.set_flag("results_acknowledged");
                       json saves = levels();
                       if (saves.erase(g.chain)) write_atomic(user_file("levels.json"), saves.dump(1));
                       json run = read_json(user_file("relay_run.json"));
                       if (run.is_object() && run.erase(g.chain)) write_atomic(user_file("relay_run.json"), run.dump(1));
                       Relay::clear_campaign_projector(g);
                       json first = record_of(g.chain);
                       if (!first.is_object()) return g._reset();
                       if (i != 0) g._go = -1;
                       g._want = first;
                     });
    if (ui) ui->bot_t = 0;
  }
  Ui::play(*this, delta);
  return true;
}

void Game::menu_choose(int i) {
  if (doomer) { if (i == 0) doomer_action(Doomer::HudAction::Activate); return; }
  if (state != "title" || !_want.is_null() || worker_busy()) return; // a prompt is building: it owns the library
  if (tactical_hub() && tac->results_up) { // the results picture: MENU (1) closes it, PLAY AGAIN (0) queues again
    tac->results_up = false;
    if (i == 1) return void(menu_sel = 0), _menu_hud();
    i = 0;
  }
  std::vector<std::string> items = menu_items();
  menu_sel = std::clamp(i, 0, (int)items.size() - 1);
  if (SoundFeedback::cue(rec, "menu_select") != "menu_select") sfx("menu_select"); // only a record that names it
  if (tactical_hub()) {
    if (menu_sel != 0) {
      tactical_menu_choose(items[menu_sel]);
      _menu_hud();
    } else if (tac->phase == "home") {
      state = "play";
      hud.clear();
      tac->queue(*this);
    } else {
      _start();
    }
    return;
  }
  if (front >= 0) { // a front page: its pick's keys kept; the last page loads the level (behind the loading screen)
    const json& it = front_pages(rec)[front]["items"][menu_sel];
    if (it.value("locked", false)) return sfx("bump");
    json set = it.value("set", json::object()); // a named json, not a temporary's items()
    for (auto& [k, v] : set.items()) front_set[k] = v;
    if (it.contains("level")) front_set["/level"] = it["level"];
    _t = 0;
    if (++front < (int)front_pages(rec).size()) return void(menu_sel = 0), _menu_hud();
    json r = record_of(front_set.value("/level", chain));
    if (r.is_null()) r = rec;
    for (auto& [k, v] : front_set.items())
      if (k != "/level") r[k] = v;
    front = -1, _want = r;
    return;
  }
  json p = levels();
  const std::string at = saved_stage_for(p, chain, rec);
  if (rec.contains("chamber_select")) {
    if (menu_sel == 1) return open_chamber_select();
    if (at.empty() || at == key_of(rec)) {
      Relay::clear_campaign_projector(*this);
      json run = read_json(user_file("relay_run.json"));
      if (run.is_object() && run.erase(chain)) write_atomic(user_file("relay_run.json"), run.dump(1));
    } else _want = record_of(at);
    if (_want.is_null()) _start();
    return;
  }
  if (prog && items[menu_sel] != "NEW GAME") { // CONTINUE or SLOT n: a saved slot, in its level
    if (std::string lv = Progress::resume(*this, items[menu_sel]); !lv.empty()) _want = record_of(lv);
  } else if (items[menu_sel] == "CONTINUE") {
    if (!box && !at.empty() && at != key_of(rec)) _want = record_of(at); // the level reached (the block world's save is already loaded)
  } else if (box && _cont) { // NEW GAME over a saved block world: a second press first, then the save goes and the world is made new
    if (!_confirm) return _confirm = true, _menu_hud();
    std::error_code ec;
    std::filesystem::remove(SandboxWorld::path_for(rec), ec);
    box->clock = 0; // nothing of the old world is saved again on its way out
    _want = rec;
  } else {
    if (rec.contains("campaign_routes") && rec["campaign_routes"].is_array() && menu_sel < (int)rec["campaign_routes"].size()) {
      const auto target = rec["campaign_routes"][menu_sel].at("level").get<std::string>();
      const auto stage = record_of(target);
      if (!stage.is_object()) return sfx("bump");
      if (p.erase(chain)) write_atomic(user_file("levels.json"), p.dump(1));
      Relay::clear_campaign_projector(*this);
      _cont = false;
      if (key_of(rec) != target || !Relay::look(rec).empty()) _want = stage;
      else _start();
      return;
    }
    if (p.erase(chain)) write_atomic(user_file("levels.json"), p.dump(1));
    Relay::clear_campaign_projector(*this);
    _cont = false;
    if (prog) Progress::fresh(*this);
    if (!front_pages(rec).empty()) { front = 0, menu_sel = 0, _t = 0, front_set = json::object(); _menu_hud(); return; } // the record's own pages first
    if (key_of(rec) != chain) _want = record_of(chain); // back to the first level
  }
  if (_want.is_null()) _start();
}

bool Game::boss_may_fall(const std::string& boss, int player_level, int boss_level) {
  boss_tries[boss] = boss_tries.value(boss, 0) + 1;
  return !ai || boss_tries[boss].get<int>() > 1 || rec.value("boss_first_try", false) || (boss_level > 0 && player_level >= boss_level + 5);
}

// Where the auto-player is heading: a fixed level's goal; in an endless world it EXPLORES (keeps a heading, picks
// something worth a look ahead, walks there, turns a little and picks the next; with nothing ahead it walks on).
// The achievement it aims at (Ach::aim), as a place: the nearest coin or treasure chest not visited yet, or the
// nearest ground of the woods wanted (a new kind, or the one named); INF when the usual exploring serves it.
static std::pair<glm::vec3, std::string> aimed(Game& g) {
  std::string aim = Ach::aim(g), want;
  const json& biomes = g.gen.spec["biomes"];
  if (biomes.empty()) return {glm::vec3(INF), ""};
  glm::vec3 p = g.player.position;
  auto name = [&](float x, float z) { return biomes[g.gen.ground(x, z).first].value("name", ""); };
  if (aim == "/ev/use/coin" || aim == "/ev/use/treasure chest") {
    want = aim.substr(8);
    const Notable* best = nullptr;
    for (auto& [c, list] : g.gen.notables)
      for (auto& n : list)
        if (n.name == want && !g.gen.seen.count(n.key) && (!best || glm::distance(n.at, p) < glm::distance(best->at, p))) best = &n;
    if (best) return {best->at, want};
    std::string home; // none in sight: to the woods where they stand
    for (auto& b : biomes)
      for (auto& pr : b.value("props", json::array()))
        if (pr.value("notable", "") == want && home.empty()) home = b.value("name", "");
    if (home.empty() || home == name(p.x, p.z)) return {glm::vec3(INF), ""};
    aim = "/ev/biome/" + home;
  }
  if (g.swim) if (glm::vec3 w = g.swim->aim(g); !none(w)) return {w, "water"}; // /ev/swam, /ev/dived: deep water (swim.h)
  if (aim.rfind("/ev/biome", 0) != 0) return {glm::vec3(INF), ""};
  std::set<std::string> been = {name(p.x, p.z)};
  if (g.ach->tally.contains("biome"))
    for (auto& [k, v] : g.ach->tally["biome"].items()) been.insert(k);
  want = aim.size() > 10 ? aim.substr(10) : "";
  for (float r = 30; r <= 900; r += 30) // rings outwards: the first that reaches it, 20 m past its edge on that ring
    for (int k = 0; k < 24; k++) {
      glm::vec3 dir(cosf(k * 6.2831853f / 24), 0, sinf(k * 6.2831853f / 24)), at = p + dir * r;
      std::string here = name(at.x, at.z);
      if (want.empty() ? !been.count(here) : here == want) return {at + dir * 20.0f, here};
    }
  return {glm::vec3(INF), ""};
}

glm::vec3 Game::goal() {
  ORE_HOOK("goal");
  if (glm::vec3 b = Snap::aim(*this); !none(b)) return b; // snap_piece_building: the building spot
  if (glm::vec3 f = Factory::aim(*this); !none(f)) return f; // factory_logistics: the machine to place
  if (glm::vec3 m = match ? match->aim(*this) : glm::vec3(INF); !none(m)) return m; // a team match: its objective, else a foe
  if (rec.contains("goal")) return Pieces::aim(*this, Trig::aim(*this, Cams::aim(*this, Run::aim(*this, prog ? Progress::aim(*this, v3(rec["goal"])) : v3(rec["goal"]))))); // a key, lever or lift first; then a trigger's place; a continue point on the way
  if (glm::vec3 g = gen.next_gate(player.position); !none(g)) return g;
  if (none(_dest) || glm::length(glm::vec2(player.position.x - _dest.x, player.position.z - _dest.z)) < 3.0f || _dest_t > 25.0f) {
    _dest_t = 0;
    if (auto [at, kind] = aimed(*this); !none(at)) { // an achievement wants it: straight there (no random turn)
      _dest = at, _dest_kind = kind;
      _roam = normalized(glm::vec3(at.x - player.position.x, 0, at.z - player.position.z));
      return _dest;
    }
    if (map) if (glm::vec3 u = Map::unexplored(*this, _roam); !none(u)) { // maps_radar_fog: exploring prefers ground never explored
      _dest = u, _dest_kind = "unexplored ground", _roam = normalized(glm::vec3(u.x - player.position.x, 0, u.z - player.position.z));
      return _dest;
    }
    _roam = rotated_y(_roam, (float)rng->range_d(-0.7, 0.7));
    const Notable* n = gen.next_notable_ahead(player.position, _roam);
    _dest = n ? n->at : player.position + _roam * 45.0f;
    _dest_kind = n ? n->name : "heading";
  }
  return _dest;
}

// What a used thing does: a pickup is gone once collected; a part (lid, door, lever) turns open.
void Game::_use(Placed& node, const Notable& n) {
  if (pack) pack->picked(*this, n.name); // the record's "pack" pickups
  if (n.use.value("take", 0.0) != 0) {
    node.visible = false;
    sfx(n.use.value("sfx", "pickup_coin"));
    happened("use", n.name);
  }
  std::string part = n.use.value("part", "-");
  for (size_t i = 0; i < node.model->nodes.size() && n.use.contains("part"); i++)
    if (node.model->nodes[i].name == part) {
      _linger = 0.7f;
      const Node& p = node.model->nodes[i];
      glm::vec3 from = get_euler_yxz(glm::mat3_cast(p.rot));
      turns.push_back({gen.chunk_of(n.at), n.at, (int)i, from, from + v3(n.use.value("rot", json{0, 0, 0}))});
      sfx(n.use.value("sfx", "lever"));
      happened("use", n.name);
      break;
    }
}

// Passing things: the streamer is told what comes into view; anything passed close by counts as visited (no
// stopping); only things that can be used get a short pause, while they open or are picked up.
void Game::_notice(float delta) {
  _linger = std::max(0.0f, _linger - delta);
  _dest_t += delta;
  const Notable* n = gen.next_notable(player.position, 7.0f);
  _glance = n ? n->at : _linger > 0 ? _glance : glm::vec3(INF); // keep facing it while standing there
  if (n) {
    if (!_noticed.count(n->key)) _noticed.insert(n->key), happened("see", n->name);
    Placed* node = gen.node_at(*n);
    json box = node ? sidecar(node->glb).value("solid", json()) : json();
    float reach = 2.4f + (box.is_array() ? std::max(box[0].get<float>(), box[2].get<float>()) * 0.5f * node->scale : 0.0f); // big things are met at their wall
    if (glm::distance(n->at, player.position) < reach) {
      Notable here = *n; // seen[] below may let the list it lives in change
      gen.seen.insert(here.key);
      discoveries++;
      if (glm::distance(here.at, _dest) < 1.0f) _dest = glm::vec3(INF); // arrived: choose the next place
      if (node && !here.use.empty()) _use(*node, here);
    }
  }
  std::string biome = gen.spec["biomes"][gen.ground(player.position.x, player.position.z).first].value("name", "");
  _biome_t = biome != _biome ? _biome_t + delta : 0.0f;
  if (_biome_t > 2.5f || _biome.empty()) { // well inside the new place, not just brushing its edge
    if (!_biome.empty()) happened("biome", biome);
    _biome = biome;
    _biome_t = 0;
  }
}

void Game::physics(float delta) {
  ORE_HOOK("physics");
  if (doomer) { doomer_tick(); return; }
  if (moba) return PM::tick(*this);
  if (platform_fight) return PlatformFight::tick(*this);
  if (floodworks) return Floodworks::tick(*this);
  if (rec.is_null()) return;
  struct EndOfStep {
    Game& game;
    ~EndOfStep() { Progress::flush_autosave_event(game); }
  } end_of_step{*this};
  const double elapsed_step = delta;
  if (xg) delta = xg->scale(delta); // extras_g hit_feedback: the step slowed for a moment after a hit
  if (tac) delta = tac->scale(delta);
  Ach::tick(*this, delta); // live play only (ach is null in sims and checks)
  if (!box && pause_on && (ai || state != "play")) set_pause(false); // the auto-player never plays paused
  if (rec.value("quiet_controls", false)) keys_shown = keys_was = false;
  else if (bool k = held("keys"); k != keys_was) keys_was = k, keys_shown ^= k; // the key list on screen (F12)
  if (fire_t > 0) fire_t--;                     // a panel pick is held for the step it was made and the next
  if (!overflow.empty() && !ai) {               // the MORE ACTIONS panel: its key opens it and turns the page, 1-5 pick
    bool p = held("panel");
    if (p && !panel_was) {
      if (!panel_open) panel_open = true, panel_page = 0;
      else if ((panel_page + 1) * 5 < (int)overflow.size()) panel_page++;
      else panel_open = false;
    }
    panel_was = p;
    for (int i = 0; i < 5; i++) {
      bool d = keys && !typing && keys[SDL_SCANCODE_1 + i];
      if (d && !panel_digit[i] && panel_open) panel_pick(panel_page * 5 + i);
      panel_digit[i] = d;
    }
  }
  if (const json* ck = rec.contains("ui") && rec["ui"].is_object() && rec["ui"].contains("confirm_keys") ? &rec["ui"]["confirm_keys"] : nullptr; ck && ck->is_array() && keys && !typing && !ai) {
    bool menu = state == "title" || pause_on || (ui && !ui->panels.empty());
    for (size_t i = 0; i < ck->size() && i < 16; i++) {
      int sc = (*ck)[i].is_string() ? (int)SDL_GetScancodeFromName((*ck)[i].get<std::string>().c_str()) : 0;
      bool d = sc > 0 && sc < 512 && keys[sc];
      if (d && !(confirm_was >> i & 1u) && menu) accept = true;
      confirm_was = d ? confirm_was | 1u << i : confirm_was & ~(1u << i);
    }
  }
  if (!box && relay && key_row("relay_pause")->live(*this)) {
    const bool k = held("relay_pause");
    if (k && !pause_key_was && !ai && state == "play") set_pause(!pause_on);
    pause_key_was = k;
  }
  if (!box && board_on(*this, "pause_key", false)) {
    bool k = held("board_pause");
    if (pause_on && k && !pause_key_was && !ai) set_pause(false);
    pause_key_was = k;
  }
  if (!box && pause_on && accept && rec.value("pause_items", json()) == json::array({"RESUME"})) set_pause(false), accept = false;
  if (!box && pause_on) return; // paused: the world stands still (the stream around the TV goes on); the sandbox's own pause is box.tick's
  if (xj) delta = xj->timescale(*this, delta); // extras_j: real-time pause, bullet time
  _t += delta;
  _tune_t += delta;
  fx_step(level, delta); // effects spawned in play grow and are gone (world.h)
  if (_tune_t > 1.0f && !worker_busy()) { // library/tune.json edits apply within a second (the build thread owns the library meanwhile)
    _tune_t = 0;
    Json t = Lib::read("res://library/tune.json", Json::object());
    for (auto& [k, v] : t.items()) tune[k] = json::parse(v.dump());
  }
  if (has_gen) { FrameTime t(FP_CHUNKS); gen.update(player.position); }
  if (gen.changed) // the chunks just made get their creatures (the path-finder sees `changed` too)
    for (auto& [c, w] : gen.chunks)
      if (std::none_of(creatures.begin(), creatures.end(), [&](const Creature& k) { return k.chunk == c; })) _creatures(w, c);
  std::erase_if(creatures, [&](const Creature& k) { return k.chunk.first != INT_MIN && !gen.chunks.count(k.chunk); });
  if (hud_t > 0) {
    hud_t -= delta;
    if (hud_t <= 0) hud = "";
  }
  if (!_want.is_null() && !worker_busy()) { // a level asked for (Continue, New game, the next one): behind the loading screen
    json r = std::move(_want);
    _want = nullptr;
    if (state == "play" && _speedrun_timer && key_of(rec) == key_of(r)) _carry_speedrun_timer = true;
    transfer_screen.clear();
    if (Relay::look(r) == "portal2") {
      const auto source_map = [](const json& record) {
        const std::string stage = record.value("campaign_stage", "");
        return stage.substr(0, stage.find("__"));
      };
      const auto from = source_map(rec), to = source_map(r);
      if (_go == -1) transfer_screen = "entry";
      else if (state == "win" && !from.empty() && from == to) transfer_screen = "passage";
      else if (to.starts_with("mp_coop")) {
        const bool hub = state == "title" || from.starts_with("mp_coop_lobby") || to.starts_with("mp_coop_lobby");
        transfer_screen = hub ? "coop-hub" : "coop-course";
      } else if (state == "title" && !_cont) transfer_screen = "entry";
      else transfer_screen = to.starts_with("sp_a3") ? "solo-historical" : "solo-modern";
    }
    _go = _go == -1 ? 3 : 1; // A finished campaign loads its title record with the menu visible.
    if (worker_show(Json::parse(r.dump()))) _loading_screen(); // made off the render thread as a prompt is
    else {                                                     // no worker round it (the sim): made here
      Level l = prepare(r);
      gl_upload(1e9);
      return load_record(std::move(l));
    }
  }
  want = glm::vec3(0);
  if (box && state != "play") box->tick(delta);
  if (load_visible && state != "loading") { // the loading screen fades into the game
    load_alpha -= delta / 0.3f;
    load_visible = load_alpha > 0;
  }
  if (state == "loading") {
    load_t += delta;
    if (((transfer_screen == "passage" || load_t >= LOAD_MIN) && (!box || box->ready_to_show()) && _go != 1 && _go != 3) || load_t > 15.0f) {
      state = "title", _t = 0, hud_visible = true;
      if (_go == 2) _start(); // the level asked for: no menu
      _go = 0;
    }
  } else if (state == "title") {
    if (ui && !ui->panels.empty() && rec.contains("chamber_select")) Ui::play(*this, delta);
    else if (!box) _menu(); // the sandbox's own tick runs it (before this, as sandbox.gd did)
  } else if (state == "win") {
    if (Ui::stage_results(*this, delta) || relay_result(delta)) { accept = false; return; }
    const float win_hold = rec.value("win_hold", !Relay::look(rec).empty() && rec.contains("next") ? 0.f : 3.f);
    if (flag("results_acknowledged")) _t = std::max(_t, win_hold + .01f);
    std::string next = rec.contains("next") && rec["next"].is_string() ? rec["next"].get<std::string>() : "";
    if (_t > win_hold && _want.is_null() && (next.empty() || !worker_busy())) { // a building prompt owns the library
      json r = run ? Run::next(*this) : next.empty() ? json() : record_of(next); // roguelike_run: the next floor, or a new run
      if (run) _want = r;
      else if (r.is_null() && next.empty() && rec.contains("win_return_title")) {
        const auto home = record_of(rec.at("win_return_title").get<std::string>());
        if (home.is_object()) {
          json saves = levels();
          if (saves.erase(chain)) write_atomic(user_file("levels.json"), saves.dump(1));
          _go = -1;
          _want = home;
        } else _reset();
      }
      else if (r.is_null()) _reset(); // one level (or its next is not in the library): played again, as before
      else {
        json p = levels();
        p[chain] = next; // Continue comes back here
        write_atomic(user_file("levels.json"), p.dump(1));
        _carry_speedrun_timer = _speedrun_timer;
        _want = r;
      }
    }
  } else if (state == "play") {
    const bool viewing_achievements = Ach::showing_list(*this);
    Ach::list_key(*this);
    if (viewing_achievements || Ach::showing_list(*this)) {
      if (Ach::showing_list(*this)) Ui::play(*this, delta);
      accept = false;
      return;
    }
    if (_speedrun_timer && !pause_on && !(xj && xj->paused)) _speedrun_seconds += elapsed_step;
    if (map) (ORE_HOOK("physics.map"), Map::tick(*this, delta)); // maps_radar_fog: explored cells, area names, the map screen (its keys: the body stands), pictures
    if (orbit) (ORE_HOOK("physics.orbit"), orbit->tick(*this, delta)); // third_person_camera_and_aim: aim mode, lock-on, the camera's distance
    if (shot && box && !pause_on) shot->tick(*this, delta); // aim_power_shot (shot.h)
    if (sport && box && !pause_on) sport->tick(*this, delta); // ball_sport_team_ai (sport.h)
    if (phys && box && !pause_on) phys->tick(*this, delta); // balls and boxes in the block world (physics.h)
    (ORE_HOOK("physics.trig"), Trig::tick(*this, delta)); // triggers.h: rules, scenes, timed prompts
    if (waves && !pause_on) (ORE_HOOK("physics.waves"), waves->tick(*this, delta)); // the waves and their director (waves.h)
    if (rts && !pause_on) (ORE_HOOK("physics.rts"), rts->tick(*this, delta)); // strategy_base: production, research, orders, the strategy AI (rts.h)
    if (towers && !pause_on) (ORE_HOOK("physics.towers"), towers->tick(*this, delta)); // tower_defence: towers fire, the player's and the auto-player's builds (towers.h)
    if (match && !pause_on) (ORE_HOOK("physics.match"), match->tick(*this, delta)); // the team match: rounds, respawns, objectives (match.h)
    if (tac && !pause_on) (ORE_HOOK("physics.tac"), tac->tick(*this, delta)); // agents' abilities, the buy phase, the swap (tactical.h)
    if (squad && !pause_on) (ORE_HOOK("physics.squad"), squad->tick(*this, delta)); // allies, orders, revives (squad.h)
    if (scroll && !pause_on && !box) (ORE_HOOK("physics.scroll"), scroll->tick(*this, delta)); // forced_scroll_stage: the stage runs, segments, bullet patterns
    if (cb && !pause_on) (ORE_HOOK("physics.cb"), cb->tick(*this, delta)); // rpg_character_build: experience, meters, cooldowns, the auto-player's points and abilities
    if (xb && !pause_on) (ORE_HOOK("physics.xb"), Xb::tick(*this, delta)); // extras_b.h
    if (xc && !pause_on) (ORE_HOOK("physics.xc"), Xc::tick(*this, delta)); // extras_c: heat, pet needs, summons, locks
    if (econ) (ORE_HOOK("physics.econ"), Econ::tick(*this, delta)); // management_economy, either game type (economy.h)
    if (ex) (ORE_HOOK("physics.extras"), Extras::tick(*this, delta)); // extras_a: evolve, the ghost, babies, pings
    (ORE_HOOK("physics.abl"), Abl::play(*this, delta)); // abilities.h: real-time statuses and the effect queue (nothing without "abilities")
    (ORE_HOOK("physics.battle"), Battle::tick(*this, delta)); // battle.h: whose turn, the AI side, the results (nothing without "battle")
    (ORE_HOOK("physics.quest"), Quest::tick(*this, delta)); // quest.h: objectives, stages, rewards, the quest log key
    if (loot && !pause_on) (ORE_HOOK("physics.loot"), loot->tick(*this, delta)); // loot_rarity_generator: the auto-player wears the best it carries
    if (stalker && !pause_on) (ORE_HOOK("physics.stalker"), stalker->tick(*this, delta)); // stalker_threat_ai: the hunter appears, static, sanity, the catch
    if (adv && !pause_on) (ORE_HOOK("physics.adv"), adv->tick(*this, delta)); // adventure_interaction: the examine key, the auto-player's acts
    if (stealth && !pause_on) (ORE_HOOK("physics.stealth"), stealth->tick(*this, delta)); // stealth_detection: light, noise, hide spots, the takedown key, bodies
    if (box) { // the block sandbox moves its own body, hands, eyes and auto-player
      box->tick(delta);
      if (sport) sport->constrain_avatar(*this);
      if (ui) Ui::play(*this, delta); // its widgets' clock and timers
      accept = false;
      return;
    }
    if (xe && !pause_on) xe->tick(*this, delta); // extras_e.h: panels, plates, beams, bonus stage, bots, physics toys
    if (pack) (ORE_HOOK("physics.pack"), pack->tick(*this, delta)); // the shops' reach, the bag key
    if (life) (ORE_HOOK("physics.life"), Life::tick(*this, delta)); // npc_life_sim: residents live; chats and gifts (life.h)
    if (Talk::tick(*this, delta)) return void(accept = false); // a conversation holds the body (talk.h)
    if (Ui::play(*this, delta)) {
      if (ui && ui->screen) Progress::autosave(*this, delta);
      return void(accept = false);
    } // screen mode or a panel open: the ui takes this step, the body stands
    if (versus && Versus::play(*this, delta)) return void(accept = false); // versus_fighting_core: the bout moves both fighters

    if (build) (ORE_HOOK("physics.build"), Build::tick(*this, delta)); // grid_build_mode: the tool's clicks go to it before the cursor sees them
    if (cursor) want = Cursor::tick(*this, delta); // the cursor: picking, orders, click-to-move (the auto-player clicks too)
    else if (ai) { FrameTime t(FP_BOT); want = ((phys && !phys->goals.empty()) || (relay && relay->guided())) ? glm::vec3(0) : Pieces::bot(*this, _bot(delta)); } else want = _human(); // physics and a relay guide set their own direction
    if (relay) relay->tick(*this, want, delta);
    if (arena) { // creatures, health, the hit; the auto-player fights or runs; knocked out stands still
      if (ai && !cursor && !(pace && pace->late(*this, delta))) want = stealth ? stealth->bot(*this, want) : arena->bot(want); // stealth_detection: hide, sneak behind, take down (else the fight); human pace: not yet reacted, or a miss
      if (ai && !cursor && stalker) want = stalker->bot(*this, want); // stalker_threat_ai: glance at it, hide or run
      if (ai && !cursor && loot) want = loot->bot(*this, want); // loot on the floor, a creature to hunt for it
      if (ai && squad) want = squad->bot(*this, want); // orders; a downed ally revived (squad.h)
      if (ai && xb) want = Xb::steer(*this, want); // extras_b tag: chase when it, else run (extras_b.h)
      if (guns) want = guns->step(want, delta); // guns_hitscan_projectile: fire, reload, switch (the auto-player aims first)
      if (arena->mobs.cover) want = arena->mobs.cover->steer(*this, want, ai && !cursor, delta); // cover_shooting: snap, hold, pop out (cover.h)
      arena->tick(delta);
      if (arena->melee) want = arena->melee->steer(*arena, want); // third_person_melee_combat: a dodge, a swing, the guard
      if (arena->life.dead || !arena->life.fx.can_act() || (match && match->holds() && !(tac && match->frozen()))) want = glm::vec3(0); // stunned (effects.h), a match's count-in or round end: stands still
    } else if (guns) want = guns->step(want, delta);
    if (xh) want = xh->steer(*this, want, delta); // extras_h: locks, swings, rewinds, oxygen, belts, sights...
    if (xi) want = xi->steer(*this, want, delta); // extras_i: shield, parley, factions, hops, territory, clock...
    if (xj) want = xj->steer(*this, want, delta); // extras_j: maps, wall run, blocks, zoning, papers
    if (xk) want = xk->steer(*this, want, delta); // extras_k
    if (xg) want = xg->steer(*this, want, delta); // extras_g: drop-in, spells, chases, events, collectibles...
    if (xf) want = xf->steer(*this, want, delta); // extras_f: fast travel, charges, loops, wraps, cards, pickups...
    if (xc) want = Xc::steer(*this, want, delta); // extras_c: the ACTIONS panel, seats, suits, the maze, votes, spectating
    if (sti) want = sti->steer(*this, want, delta); // standin.h: potions, farm, grapple, zip lines, ghosts, kart items, summons
    if (xd) want = ExtrasD::step_(*this, want, delta); // extras_d.h: zone, jail, cages, routes, cold, gels, boomerang, emotes...
    if (swim && ai) want = swim->bot(*this, want); // dive for an achievement, come up for air
    if (roads && ai) want = Roads::steer(*this, want); // road_network_traffic: on the run, along the road
    if (top && !(arena && (arena->life.dead || !arena->life.fx.can_act()))) want = top->steer(*this, want, delta); // top_down_mode: grid, eight ways, aim, click, rooms
    if (scroll && !(arena && (arena->life.dead || !arena->life.fx.can_act()))) want = scroll->steer(*this, want, delta); // forced_scroll_stage: lanes, no walking along; its auto-player
    if (cams && !(arena && (arena->life.dead || !arena->life.fx.can_act()))) want = cams->steer(*this, want, delta); // fixed_and_bank_cameras: the walk under a fixed camera, the monitor
    if (clk) Clock::step(*this, delta); // the sandbox's clock moves in its own _day
    if (Trig::locked(*this)) want = glm::vec3(0); // a cutscene holds the player
    if (has_gen && !gen.spec["biomes"].empty()) _notice(delta);
    if (_linger > 0 && ai) want = glm::vec3(0);
    if (race && ai && !Trig::locked(*this)) want = race->bot(*this, want); // race_manager_ai: along the line (race.h)
    if (xe) want = xe->steer(*this, want, delta); // extras_e.h: the auto-player's errands, directional influence
    if (sect && ai) want = sect->steer(*this, want); // sections.h: the helper body's way
    if (phys) { // balls and boxes: the auto-player plays them to a goal, then they move (pushed by this step's want)
      if (ai) want = shot ? shot->bot(*this, want) : sport ? sport->bot(*this, want) : phys->bot(*this, want); // a shot base aims and strikes (shot.h), a ball sport plays its team (sport.h)
      if (shot) shot->tick(*this, delta);
      if (sport) sport->tick(*this, delta);
      phys->tick(*this, delta);
    }
    if (pace && ai) want = pace->steer(*this, want, delta); // pace.h: walk, look round, side paths, crates, shops; the built_until edge
    (ai ? bot_s : human_s) += delta;
    if ((!relay || relay->ready_to_exit(*this)) &&
        (rec.contains("goal") || (has_gen && !none(gen.next_gate(player.position)))) &&
        glm::distance(player.position, rec.contains("goal") ? v3(rec["goal"]) : goal()) <
            (relay ? rec.value("goal_reach", 0.9f) : tune["reach"].get<float>())) {
      wins++;
      const bool continuing_portal_room = !Relay::look(rec).empty() && rec.contains("next");
      if (!continuing_portal_room) sfx("level_clear");
      happened("win", "");
      if (rec.contains("campaign_stage")) happened("campaign_clear", rec.at("campaign_stage").get<std::string>());
      if (relay && rec.contains("chamber_select")) {
        json reached = read_json(user_file("relay_reached.json"));
        if (!reached.is_object()) reached = json::object();
        auto& list = reached[chain];
        if (!list.is_array()) list = json::array();
        for (const auto& stage : {key_of(rec), rec.value("next", std::string{})})
          if (!stage.empty() && std::find(list.begin(), list.end(), stage) == list.end()) list.push_back(stage);
        write_atomic(user_file("relay_reached.json"), reached.dump(1));
        json run = read_json(user_file("relay_run.json"));
        if (!run.is_object()) run = json::object();
        if (!run[chain].is_object()) run[chain] = json::object();
        run[chain]["time"] = run[chain].value("time", 0.0) + human_s + bot_s;
        run[chain]["deaths"] = run[chain].value("deaths", 0) + relay->retries;
        write_atomic(user_file("relay_run.json"), run.dump(1));
      }
      if (!rec.contains("goal")) { // an endless world carries on: the next gate becomes the goal
        gen.found.insert(gen.chunk_of(goal()));
        hud = "GATE " + std::to_string(wins) + " FOUND";
        hud_t = 2.0f;
        _path_t = 0;
      } else {
        if (relay) Ach::tick(*this, 1.0f); // Record a relay's finish before its results replace play.
        state = "win", _t = 0;
        hud = continuing_portal_room ? "" : rec.value("win_text", "LEVEL CLEAR\n\nRUNS: " + std::to_string(wins));
        if (human_s >= 1) { // a person played it: one line per completed unit in the user folder (TRIALS_PLAN "human pace" tuning)
          std::time_t now = std::time(nullptr);
          char at[32];
          std::strftime(at, sizeof at, "%Y-%m-%d %H:%M:%S", std::localtime(&now));
          json line = {{"prompt", rec.value("prompt", "")}, {"title", rec.value("title", "")}, {"level_file", rec.value("level_file", "")}, {"ended", at},
                       {"play_s", std::round((human_s + bot_s) * 10) / 10}, {"human_s", std::round(human_s * 10) / 10}, {"bot_s", std::round(bot_s * 10) / 10},
                       {"deaths", falls + (trav ? trav->falls : 0) + (arena ? arena->stats.value("deaths", 0) : 0)}};
          if (FILE* f = fopen(user_file("human_times.jsonl").c_str(), "a")) fputs((line.dump() + "\n").c_str(), f), fclose(f);
        }
      }
    }
  }
  accept = false;
  if (box) return; // the sandbox moved and placed everything itself (loading, title)
  if (ui && ui->screen) return; // screen mode has no walking body (a tactics grid, a board): it never moves, falls or dies
  if (roads && state == "play") (ORE_HOOK("physics.roads"), Roads::tick(*this, delta)); // road_network_traffic: traffic, people, taking a car, the police
  if (trav && state == "play") want = trav->guard(*this, want); // traverse.h: the auto-player steps off no edge it did not plan
  if (!rides || !rides->tick(*this, delta)) _move(delta);
  if (sport) sport->constrain_avatar(*this); // riding: the vehicle moved the player
  if (arena) arena->mobs.contact_player(); // resolve body contact after the player move and any stomp
  if (race) (ORE_HOOK("physics.race"), race->tick(*this, delta)); // race_manager_ai: the grid, the rivals, laps, places, the end (race.h)
  if (board) (ORE_HOOK("physics.board"), board->tick(*this, delta)); // tricks, grinds and the combo of a board (board.h)
  if (sect) (ORE_HOOK("physics.sect"), sect->tick(*this, delta)); // sections.h: in, the race's place, the ship's cannon, the helper's plates, out
  if (top) top->after(*this); // top_down_mode: faces the aim
  if (scroll) scroll->after(*this, delta); // forced_scroll_stage: the window, fails, segments passed
  if (cams) cams->after(*this); // fixed_and_bank_cameras: tank keeps its facing
  if (trav) trav->after(*this); // traverse.h: checkpoints, the kill height
  if (player.on_floor) _safe = player.position;
  else if (player.position.y < (has_gen ? (float)gen.height(player.position.x, player.position.z) : 0.0f) - 8.0f) { // fell out of the world
    if (Run::died(*this)) {} // roguelike_run: any death ends the run (permadeath)
    else if (prog && (Failure::damage(rec) || Failure::checkpoint(rec))) Progress::died(*this, "a fall");
    else player.position = _safe + glm::vec3(0, 1, 0), player.velocity = glm::vec3(0);
    falls++;
  }
  (ORE_HOOK("physics.progress"), Progress::tick(*this, delta));
  (ORE_HOOK("physics.pieces"), Pieces::tick(*this, delta));
  if (snap) (ORE_HOOK("physics.snap"), Snap::tick(*this, delta));
  if (factory) (ORE_HOOK("physics.factory"), Factory::tick(*this, delta));
  if (run) (ORE_HOOK("physics.run"), Run::tick(*this, delta));
  if (fp && ai && (!relay || !relay->guided())) _aim(delta);
  if (seats) (ORE_HOOK("physics.seats"), Seats::tick(*this, delta)); // the other seats move, hot-seat turns pass (seats.h)
}

// The auto-player's eyes: they turn smoothly, never faster than TURN, towards where it walks, or to a thing worth a
// look close by that is not behind it; the view tips gently with the slope ahead, or to the middle of that thing.
void Game::_aim(float delta) {
  glm::vec2 v(player.velocity.x, player.velocity.z);
  float head = glm::length(v) > 0.5f ? atan2f(-v.x, -v.y) : yaw, target = head, tilt = 0;
  glm::vec3 d = _glance - player.position;
  if (!none(_glance) && (_linger > 0 || fabsf(angle_difference(head, atan2f(-d.x, -d.z))) < 1.3f)) {
    target = atan2f(-d.x, -d.z);
    tilt = atan2f(d.y + 0.8f - EYE, glm::length(glm::vec2(d.x, d.z)));
  } else if (has_gen) {
    glm::vec3 f = glm::vec3(-sinf(yaw), 0, -cosf(yaw)) * 4.0f;
    tilt = atanf((float)(gen.height(player.position.x + f.x, player.position.z + f.z) - gen.height(player.position.x, player.position.z)) / 4.0f);
  }
  yaw = wrapf(yaw + std::clamp(angle_difference(yaw, target) * 3.0f * delta, -TURN * delta, TURN * delta), -PI, PI);
  pitch = pitch + (std::clamp(tilt, -0.5f, 0.4f) - pitch) * (2.0f * delta);
}

// Mouse look (the human, first person): applied at once, no smoothing; pitch stops short of straight up or down.
void Game::look(glm::vec2 rel) {
  if (doomer) {
    if (doomer->hud.activity == Doomer::Activity::Playing) doomer->input.look += rel;
    return;
  }
  if (Pieces::drag_door(*this, rel.x)) return;
  if (state == "loading" || state == "title") return; // the main menu: the view stays put
  yaw = wrapf(yaw - rel.x * look_speed, -PI, PI);
  pitch = std::clamp(pitch - rel.y * look_speed * (invert_y ? -1.0f : 1.0f), glm::radians(-80.0f), glm::radians(80.0f));
}

// Hands control over. Back to the auto-player, it carries on from where the player stands, heading where the human looked.
void Game::set_ai(bool on) {
  ai = on;
  if (on) _roam = glm::vec3(-sinf(yaw), 0, -cosf(yaw)), _dest = glm::vec3(INF);
}

void Game::set_pause(bool v) { // pause.gd set_on (the non-sandbox panel)
  if (doomer) { doomer_pause(v); return; }
  if (v == pause_on) return;
  pause_on = v;
  page = 0, said = "";
  relay_rebind.clear();
  relay_key_message.clear();
  if (box) box->mining = box->_lmb = box->_rmb = false, box->_ui_dirty = true; // sandbox.gd _mouse_sync hands the mouse over
  else if (!ai && fp && mouse) mouse(!v);
  if (sfx) sfx(SoundFeedback::cue(rec, v ? "pause" : "resume") != (v ? "pause" : "resume") ? (v ? "pause" : "resume") : v ? "ui_select" : "ui_back"); // "sound_feedback" may name its own
}

std::string Game::music_now() const {
  std::string m = rec.value("music", "");
  auto by = rec.find("music_by");
  if (by == rec.end() || !by->is_object()) return m;
  if (state == "title" || state == "loading") return by->value("title", m);
  if (pause_on && by->contains("paused")) return by->value("paused", m);
  for (auto& [k, v] : by->items())
    if (k != "title" && k != "paused" && v.is_string() && Ui::value(*this, k) != 0) return v.get<std::string>();
  return m;
}

// ---------- the one character mover ----------
// Godot's CharacterBody3D.move_and_slide as game.gd uses it (defaults: up +y, 45 degree floors, 10 cm floor snap),
// done as plain code: a capsule against the level's boxes (rotated about y only) and the ground's triangles. The
// capsule's round bottom rides over an edge up to 9 cm (where its contact normal is 45 degrees); higher is a wall.
constexpr float R = 0.3f, H = 1.7f, STEP = 0.0903f, SNAP = 0.1f, FLOOR_COS = 0.70710678f; // STEP: R (1 - cos(45 deg + Godot's 0.01 rad floor tolerance))

float Game::floor_y(float x, float z) {
  if (test_ground) return test_ground(x, z);
  return has_gen ? gen.surface(x, z) : -1e9f;
}

void Game::move_and_slide(float delta) {
  const float H = plat ? std::min(plat->height, ::H * stand) : ::H * stand; // crouched lower (platformer_movement); crouched or prone (stance.h)
  Body& b = player;
  b.on_wall = false;
  glm::vec3 p = b.position, v = b.velocity;
  const int crossings = relay ? relay->traversals : 0;
  if (relay) {
    relay->launch_velocity(p, v, delta);
    relay->traverse(*this, p, v, delta);
  }
  bool was_floor = b.on_floor;
  std::vector<const Solid*> nearby;
  std::vector<const Slope*> ramps;
  std::vector<const BlockCollider*> shaped_blocks;
  auto gather = [&](const World& w) {
    for (const Solid& s : w.solids)
      if (fabsf(s.centre.x - p.x) < s.size.x + s.size.z + 3 && fabsf(s.centre.z - p.z) < s.size.x + s.size.z + 3) nearby.push_back(&s);
    for (const Slope& s : w.slopes) ramps.push_back(&s);
    float reach = glm::length(glm::vec2(v.x, v.z)) * delta + R + 0.1f;
    for (const auto& block : w.grid_colliders)
      if (p.x >= block.low.x - reach && p.x <= block.high.x + reach &&
          p.z >= block.low.z - reach && p.z <= block.high.z + reach)
        shaped_blocks.push_back(&block);
  };
  gather(level);
  if (relay) relay->append_solids(nearby);
  if (phys) for (const Solid& s : phys->solids) nearby.push_back(&s); // physics boxes: stood on and walked into
  Chunk here = gen.chunk_of(p);
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      if (auto it = gen.chunks.find({here.first + dx, here.second + dz}); it != gen.chunks.end()) gather(it->second);
  // the ground's own slope: steeper than 45 degrees uphill is a wall
  auto ground = [&](float x, float z) {
    float h = floor_y(x, z);
    if (h < -1e8f) return std::make_pair(h, 1.0f);
    float gx = (floor_y(x + 0.05f, z) - floor_y(x - 0.05f, z)) / 0.1f, gz = (floor_y(x, z + 0.05f) - floor_y(x, z - 0.05f)) / 0.1f;
    float ny = 1.0f / sqrtf(1 + gx * gx + gz * gz);
    return std::make_pair(h + R * (1.0f / ny - 1.0f), ny); // the round bottom touches a slope a little above its centre's ground
  };
  glm::vec3 next = p + glm::vec3(v.x, 0, v.z) * delta;
  if (auto [h, ny] = ground(next.x, next.z); ny < FLOOR_COS && h > ground(p.x, p.z).first + 0.001f && !(swim && swim->afloat())) { // a swimmer floats over a steep lake bed
    next.x = p.x, next.z = p.z, v.x = v.z = 0, b.on_wall = true;
  }
  auto climb = [&] { return p.y + STEP + glm::length(glm::vec2(next.x - p.x, next.z - p.z)); }; // a ramp no steeper than 45 degrees is walked up
  for (const Slope* r : ramps) // a ramp's sides and high end are walls
    if (slope_floor(*r, next.x, next.z) > climb()) next.x = p.x, next.z = p.z, v.x = v.z = 0, b.on_wall = true;
  // Sweep the capsule's rim against the authored sides and steep faces.
  glm::vec3 from = p, motion = next - p;
  for (int pass = 0; pass < 2 && glm::dot(motion, motion) > 1.e-10f && !shaped_blocks.empty(); pass++) {
    float earliest = 1.0f;
    glm::vec3 normal(0);
    for (const auto* block : shaped_blocks)
      for (const auto& face : block->triangles) {
        if (face.normal.y >= FLOOR_COS || glm::dot(face.normal, motion) >= -1.e-6f) continue;
        glm::vec3 side = glm::normalize(glm::vec3(face.normal.x, 0, face.normal.z));
        glm::vec3 tangent(-side.z, 0, side.x);
        for (float height : {STEP + 0.002f, H * 0.5f, H - 0.002f})
          for (float offset : {-0.6f, 0.0f, 0.6f}) {
            glm::vec3 rim = R * (offset * tangent - sqrtf(1 - offset * offset) * side);
            if (block_ray(face, from + rim + glm::vec3(0, height, 0), motion, earliest))
              normal = side;
          }
      }
    if (earliest == 1) { from += motion; motion = glm::vec3(0); break; }
    from += motion * std::max(0.0f, earliest - 0.0005f / glm::length(motion));
    motion *= 1 - earliest;
    motion -= normal * std::min(0.0f, glm::dot(motion, normal));
    v -= normal * std::min(0.0f, glm::dot(v, normal));
    b.on_wall = true;
  }
  if (!shaped_blocks.empty()) next = from;
  auto local = [](const Solid& s, glm::vec3 w) { return rotated_y(w - s.centre, -s.yaw); };
  for (int pass = 0; pass < 2; pass++)
    for (const Solid* s : nearby) {
      float bottom = s->centre.y - s->size.y * 0.5f, top = s->centre.y + s->size.y * 0.5f;
      if (top <= p.y + STEP || bottom >= p.y + H) continue; // ridden over, or overhead
      glm::vec3 l = local(*s, next);
      glm::vec2 half(s->size.x * 0.5f, s->size.z * 0.5f), q(std::clamp(l.x, -half.x, half.x), std::clamp(l.z, -half.y, half.y));
      glm::vec2 d = glm::vec2(l.x, l.z) - q;
      float dist = glm::length(d);
      if (dist >= R) continue;
      glm::vec2 push;
      if (dist > 1e-6f) push = d / dist * (R - dist);
      else { // the centre is inside: out the nearest side
        glm::vec2 out(half.x - fabsf(l.x), half.y - fabsf(l.z));
        push = out.x < out.y ? glm::vec2((l.x < 0 ? -1 : 1) * (out.x + R), 0) : glm::vec2(0, (l.z < 0 ? -1 : 1) * (out.y + R));
      }
      glm::vec3 n = rotated_y(glm::vec3(push.x, 0, push.y), s->yaw);
      next += n;
      n = normalized(n);
      float into = glm::dot(v, n);
      if (into < 0) v -= n * into; // slides along the wall
      b.on_wall = true;
    }
  next.y = p.y + v.y * delta;
  float floor = ground(next.x, next.z).first;
  for (const Solid* s : nearby) { // a box low enough to ride onto is floor where the round bottom rests on it
    float top = s->centre.y + s->size.y * 0.5f;
    if (top > p.y + STEP + 0.001f || top < floor) continue;
    glm::vec3 l = local(*s, next);
    glm::vec2 half(s->size.x * 0.5f, s->size.z * 0.5f), q(std::clamp(l.x, -half.x, half.x), std::clamp(l.z, -half.y, half.y));
    if (glm::length(glm::vec2(l.x, l.z) - q) < R * 0.70710678f) floor = top; // within 45 degrees of straight under the round bottom
  }
  for (const Slope* r : ramps)
    if (float h = slope_floor(*r, next.x, next.z); h > floor && h <= climb() + 0.001f) floor = h;
  float walk_top = climb() + 0.001f;
  for (const auto* block : shaped_blocks) {
    if (block->low.y > walk_top || block->high.y < floor) continue;
    float distance = walk_top - floor;
    const float before = distance;
    for (const auto& face : block->triangles)
      if (face.normal.y >= FLOOR_COS) block_ray(face, {next.x, walk_top, next.z}, {0, -1, 0}, distance);
    if (distance < before) floor = walk_top - distance;
  }
  if (was_floor && v.y <= 0 && next.y - floor <= SNAP) next.y = floor; // floor snap: down slopes and steps without leaving the ground
  b.on_floor = next.y <= floor;
  if (b.on_floor) {
    next.y = floor;
    if (v.y < 0) v.y = 0;
  }
  for (const Solid* s : nearby) { // a ceiling stops a jump
    float bottom = s->centre.y - s->size.y * 0.5f;
    if (bottom < p.y + H - 0.001f || next.y + H <= bottom) continue;
    glm::vec3 l = local(*s, next);
    glm::vec2 half(s->size.x * 0.5f, s->size.z * 0.5f), q(std::clamp(l.x, -half.x, half.x), std::clamp(l.z, -half.y, half.y));
    if (glm::length(glm::vec2(l.x, l.z) - q) < R) next.y = bottom - H, v.y = std::min(v.y, 0.0f);
  }
  if (next.y > p.y) {
    float rise = next.y - p.y;
    for (const auto* block : shaped_blocks)
      for (const auto& face : block->triangles)
        if (face.normal.y < -0.01f)
          block_ray(face, {next.x, p.y + H, next.z}, {0, 1, 0}, rise);
    if (rise < next.y - p.y) next.y = p.y + rise, v.y = std::min(v.y, 0.0f);
  }
  const float landing_speed = -b.velocity.y;
  b.position = next, b.velocity = v;
  if (relay) relay->check_launch_contact(*this, relay->traversals != crossings);
  if (arena && state == "play" && !was_floor && b.on_floor && landing_speed > 0 &&
      !(swim && swim->depth > 0) && !(stance && stance->climbing) && FallDamage::enabled(rec, false)) {
    float gravity = num(rec["mover"], "gravity", 22);
    if (plat) gravity *= num(rec["platformer"], "fall", 1);
    else gravity *= (xi ? xi->gravity_mul() : 1.0f) * (xk ? xk->gmul() : 1.0f);
    if (gravity > 0)
      if (int damage = FallDamage::points(rec, landing_speed * landing_speed / (2 * gravity), false))
        arena->life.hurt(damage);
  }
}

// Walking ladders use a small volume beside the climbable surface. The upper exit is a separate piece of level geometry.
static bool ladder_velocity(const Game& g, float delta, glm::vec3& velocity) {
  const auto rule = g.rec.find("ladder_climb");
  if (g.state != "play" || g.side || rule == g.rec.end() || !rule->is_object() ||
      (g.arena && (g.arena->life.dead || !g.arena->life.fx.can_act())) || (g.swim && g.swim->depth > 0)) return false;
  const auto zones = rule->find("zones");
  if (zones == rule->end() || !zones->is_array()) return false;
  const float speed = LadderClimb::speed(*rule, 2.6f);
  if (speed <= 0) return false;
  const auto p = g.player.position;
  const glm::vec3 forward = g.fp ? rotated_y(glm::vec3(0, 0, -1), g.yaw) : glm::vec3(0, 0, -1);
  const glm::vec3 horizontal(g.want.x, 0, g.want.z);
  float climb = std::clamp(glm::dot(horizontal, forward), -1.0f, 1.0f);
  if (g.ai) climb = glm::length(horizontal) > 0.05f || g.want.y > 0 ? 1.0f : 0.0f;
  else if (rule->value("input", "") == "look" && g.pitch < -0.07f) climb = -climb;
  for (const auto& zone : *zones) {
    if (!zone.is_object() || !zone.contains("base")) continue;
    const glm::vec3 base = v3(zone["base"]);
    const float top = base.y + num(zone, "height", 3);
    const float reach = num(zone, "reach", 0.55f);
    if (top <= base.y || p.y < base.y - 0.05f || p.y > top + 0.05f ||
        glm::length(glm::vec2(p.x - base.x, p.z - base.z)) > reach) continue;
    if (p.y <= base.y + 0.05f && climb <= 0) continue;
    if (p.y >= top - 0.01f && climb >= 0) {
      if (!zone.value("walk_off", false) || climb <= 0) continue;
      velocity = horizontal * speed;
      return true;
    }
    const auto sidestep = horizontal - glm::dot(horizontal, forward) * forward;
    velocity = g.ai || rule->value("lock_horizontal", false) ? glm::vec3(0) : sidestep * speed;
    velocity.y = (std::clamp(p.y + climb * speed * delta, base.y, top) - p.y) / delta;
    return true;
  }
  return false;
}

void Game::_move(float delta) {
  ORE_HOOK("move");
  const bool charge_jump = jump_stamina_cost > 0 && state == "play";
  if (charge_jump && !stance) {
    jump_stamina.rest += delta;
    if (jump_stamina.rest >= 1.0)
      jump_stamina.stamina = std::min(jump_stamina.max, jump_stamina.stamina + 20.0 * delta);
  }
  glm::vec3 ladder;
  if (ladder_velocity(*this, delta, ladder)) {
    if (player.on_floor && ladder.y > 0) happened("climb", "");
    player.velocity = ladder;
    move_and_slide(delta);
    body.play("idle");
    return;
  }
  if (stance && stance->step(*this, delta)) return; // a mantle moved the body (stance.h)
  const json& m = rec["mover"];
  if (side) side->input(*this); // side_view_mode: W / S are its ladders and drops, not a walk across the plane
  glm::vec3 dir = limit_length(glm::vec3(want.x, 0, want.z));
  glm::vec3 v = player.velocity, was = player.position;
  bool afloat = false; // swimming_deep_water (the default mover only)
  if (plat) dir = plat->step(*this, delta), v = player.velocity; // platformer_movement: its move set moved the body
  else if (trav && trav->grind(*this, delta)) v = player.velocity, dir = limit_length(glm::vec3(v.x, 0, v.z)); // on a rail: it moved the body (traverse.h)
  else {
  v = player.velocity; // (a rail just let go of the body: its throw)
  std::string lock = m.value("lock", "");
  const auto run = GroundMove::run(rec, tac && guns && guns->cur() && guns->cur()->speed_mps > 0 ? guns->cur()->speed_mps : num(m, "speed", 4), ai || held("run"));
  float speed_ = run.speed * (arena ? (float)arena->life.fx.mul("speed") : 1.0f) * (stance ? stance->speed() : 1.0f) * (swim ? swim->speed_mul() : 1.0f) * (ex ? Extras::speed(*this) : 1.0f) * (float)Xb::speed_mul(*this) * (xf ? xf->speed() : 1.0f) * (xd ? xd->speed(*this) : 1.0f) * (xh ? xh->speed() : 1.0f), accel = num(m, "accel", 30), gravity = num(m, "gravity", 22);
  if (tac && (ai ? tac->ai_quiet : held("tactical_walk"))) speed_ *= tac->spec.value("walk_scale", 1.0f); // quiet-walk (the auto-player when its plan says)
  const bool airborne = !player.on_floor && !(swim && swim->depth > 0) && !(stance && stance->climbing);
  const float steering = airborne ? AirControl::rate(rec, glm::length(dir) > 0.05f, accel) : accel;
  const bool instant = run.instant && !airborne;
  const auto air = rec.find("air_control");
  const float top = airborne && air != rec.end() && air->is_object() && air->contains("cap") ? std::max(speed_, air->value("cap", speed_)) : speed_;
  v.x = lock == "x" ? 0 : instant ? dir.x * speed_ : move_toward(v.x, dir.x * top, steering * delta);
  v.z = lock == "z" ? 0 : instant ? dir.z * speed_ : move_toward(v.z, dir.z * top, steering * delta);
  if (xi) gravity *= xi->gravity_mul(); // extras_i zero_gravity
  afloat = swim && swim->walk(*this, delta, v); // swimming_deep_water: it floats, dives and breathes (no gravity, no jump)
  if (!afloat) v.y -= gravity * (xk ? xk->gmul() : 1.0f) * delta;
  if (stance && stance->climbing) v.y = stance->climb_speed(); // a box marked "climb"
  if (!afloat && want.y > 0 && player.on_floor && gravity > 0) { // (no lift from zero gravity: extras_i pushes off itself)
    const float jump = GroundMove::jump_height(rec, num(m, "jump", 1));
    if (jump > 0 && (!charge_jump || (stance ? stance->spend(jump_stamina_cost) : jump_stamina.spend(jump_stamina_cost)))) {
      v.y = sqrtf(2.0f * gravity * jump);
      sfx("jump");
    }
  }
  if (air_jump) air_jump->step(*this, player.on_floor, !afloat && !(stance && stance->climbing) &&
                              (!arena || arena->life.fx.can_act()), gravity, v.y);
  if (trav && !afloat) trav->air(*this, v, gravity, delta); // traverse.h: the air jump, the glide
  glm::vec3 drift = swim ? swim->drift : glm::vec3(0); // a current carries the body, not its own speed
  if (scroll) scroll->drive(*this, v); // forced_scroll_stage: the stage's speed, a flap
  player.velocity = v + drift;
  move_and_slide(delta);
  player.velocity -= drift;
  }
  if (side) side->after(*this, was, delta), v = player.velocity; // the plane, ladders, thin floors, the level's bounds (after either mover)
  if (glm::length(dir) > 0.1f) body_yaw = lerp_angle(body_yaw, atan2f(dir.x, dir.z), 10.0f * delta);
  // One body and one set of clips for every game: the action picks the clip, the actor cross-fades to it.
  float speed = glm::length(glm::vec2(v.x, v.z));
  bool grounded = player.on_floor;
  if (_air && grounded) sfx("land");
  _air = !grounded;
  body.play(state == "win" ? "cheer" : xd && !xd->emote_clip.empty() ? xd->emote_clip : !grounded && !afloat ? "jump" : speed > 5.5f ? "run" : speed > 0.4f ? "walk" : "idle");
  _step_left -= delta * speed;
  if (grounded && speed > 0.4f && _step_left <= 0) {
    _step_left = 1.5f; // metres between footsteps
    // quiet-walk: walking (tactical_walk) or crouching makes no step; a running step is heard by foe bots (bots.h "steps")
    const bool quiet = tac && ((ai ? tac->ai_quiet : held("tactical_walk")) || (stance && stance->now == "crouch"));
    if (!quiet) {
      std::string step = rec.value("footstep", "footstep_grass");
      static int take = 0; // "..._a": the takes alternate a / b
      if (step.ends_with("_a") && (take++ & 1)) step.back() = 'b';
      sfx(step);
      if (arena && arena->mobs.bots) arena->mobs.bots->noise(arena->mobs, player.position + glm::vec3(0, 1.1f, 0), nullptr, arena->mobs.bots->steps);
    }
  }
}

void Game::sfx_at(const std::string& id, glm::vec3 at) {
  if (xi) xi->jolt(id, glm::distance(player.position, at)); // a blast near: the camera shakes (extras_i camera_shake "blasts")
  if (!sfx) return;
  json doomer_audio{{"range",26},{"per_doubling",4},{"wall_db",8}};
  const auto settings = rec.find("positional_audio");
  const auto* pa = settings != rec.end() && settings->is_object() ? &*settings :
                   doomer ? &doomer_audio : nullptr;
  if (!pa) return sfx(id);
  const glm::vec3 ear = player.position + glm::vec3(0, EYE, 0), to = at - ear;
  const float range = pa->value("range", 40.0f), d = glm::length(to);
  if (d > range) return; // too far to hear
  float db = pa->contains("per_doubling") ? -pa->value("per_doubling", 6.0f) * log2f(std::max(1.0f, d)) : -pa->value("fall_db", 24.0f) * d / std::max(1.0f, range), pan = 0;
  if ((guns && !guns->clear(ear, at)) || (doomer && doomer->world_cast(ear,at-ear,0,false).t < .999f))
    db -= pa->value("wall_db", 8.0f); // through a wall: duller
  if (tac && match) // deafened (an ability's "deaf"): the world's placed sounds all but gone for the player
    for (int i = 0; i < (int)match->seats.size(); i++)
      if (match->seats[i].player && tac->has(i, "deafened")) db -= pa->value("deaf_db", 24.0f);
  if (glm::vec2 f(to.x, to.z); glm::length(f) > 0.3f) {
    f = glm::normalize(f);
    const float y = fp ? yaw : body_yaw;
    const glm::vec2 fwd = fp ? glm::vec2(-sinf(y), -cosf(y)) : glm::vec2(sinf(y), cosf(y)), right(-fwd.y, fwd.x);
    pan = glm::dot(f, right);
    if (glm::dot(f, fwd) < 0) db -= pa->value("behind_db", 2.0f); // behind: a little softer
  }
  char b[48];
  snprintf(b, sizeof b, "#%.1f,%.2f", db, pan);
  sfx(id + b);
}

glm::vec3 Game::_human() {
  if (typing || !keys || (sport && sport->free_throws())) return glm::vec3(0);
  auto k = [&](int a, int b) { return (float)(keys[a] || keys[b]); };
  const bool remappable = relay && rec.value("quiet_controls", false);
  const auto move = [&](const char* action, int standard, int alternate) {
    if (remappable) return (float)(keys[alternate] || held(action));
    return k(standard, alternate);
  };
  glm::vec3 w(move("relay_right", SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - move("relay_left", SDL_SCANCODE_A, SDL_SCANCODE_LEFT),
              (float)(remappable ? held("jump") : keys[key("jump")] != 0),
              move("relay_backward", SDL_SCANCODE_S, SDL_SCANCODE_DOWN) - move("relay_forward", SDL_SCANCODE_W, SDL_SCANCODE_UP));
  if (const auto* view = CourtCamera::selected(*this); view && view->at("mode") == "sideline")
    return rotated_y(w, PI * 0.5f);
  return fp ? rotated_y(w, yaw) : w; // first person: W walks where you look
}

// ---------- auto-player ----------
// It never follows a fixed route. Three times a second it finds a path from wherever the player is NOW to the goal,
// round everything solid, so it carries on correctly after the human hands back anywhere in the world.

// The map: every solid box in the level marked on a grid around the player. Rebuilt when the player has moved far
// or the world has changed.
void Game::_map() {
  if (!(none(_grid_at) || glm::distance(_grid_at, player.position) > MAP * 0.25f || (has_gen && gen.changed))) return;
  gen.changed = false;
  _grid_at = player.position;
  _region = {(int)floorf(player.position.x) - MAP / 2, (int)floorf(player.position.z) - MAP / 2};
  _solid.assign(MAP * MAP, 0);
  auto mark = [&](const World& w) {
    for (const Solid& s : w.solids) {
      // the box's axis-aligned bounds once turned (global_transform * AABB)
      float c = fabsf(cosf(s.yaw)), sn = fabsf(sinf(s.yaw));
      glm::vec3 e(c * s.size.x * 0.5f + sn * s.size.z * 0.5f, s.size.y * 0.5f, sn * s.size.x * 0.5f + c * s.size.z * 0.5f);
      glm::vec3 lo = s.centre - e, hi = s.centre + e;
      float floor = has_gen ? (float)gen.height(s.centre.x, s.centre.z) : pieces ? player.position.y : 0.0f; // with level pieces: the height it stands at (up a lift, the ledge is floor)
      if (hi.y < floor + 0.08f || lo.y > floor + 1.9f) continue; // the floor (the body slides over 8 cm, no more), and things overhead
      lo -= glm::vec3(0.4f), hi += glm::vec3(0.4f); // room for the player's body
      for (int z = (int)floorf(lo.z); z <= (int)floorf(hi.z); z++)
        for (int x = (int)floorf(lo.x); x <= (int)floorf(hi.x); x++) {
          int gx = x - _region.x, gz = z - _region.y;
          if (gx >= 0 && gz >= 0 && gx < MAP && gz < MAP) _solid[gz * MAP + gx] = 1;
        }
    }
  };
  mark(level);
  for (auto& [c, w] : gen.chunks) mark(w);
  Pieces::mark(*this);
}

glm::ivec2 Game::_open_cell(glm::vec3 at) {
  glm::ivec2 c(std::clamp((int)floorf(at.x), _region.x, _region.x + MAP - 1), std::clamp((int)floorf(at.z), _region.y, _region.y + MAP - 1));
  for (int ring = 0; ring < 8; ring++)
    for (int dz = -ring; dz <= ring; dz++)
      for (int dx = -ring; dx <= ring; dx++) {
        glm::ivec2 n = c + glm::ivec2(dx, dz), g = n - _region;
        if (std::max(abs(dx), abs(dz)) == ring && g.x >= 0 && g.y >= 0 && g.x < MAP && g.y < MAP && !_solid[g.y * MAP + g.x]) return n;
      }
  return c;
}

// AStarGrid2D.get_point_path as Godot 4.7 runs it (1 m cells, Euclidean costs in float, DIAGONAL_MODE_ONLY_IF_NO_OBSTACLES,
// its binary heap and neighbour order), so ties break the same way and the same map gives the same path.
std::vector<glm::vec2> Game::_point_path(glm::ivec2 from, glm::ivec2 to) {
  auto pos = [&](int i) { return glm::vec2(i % MAP + _region.x + 0.5f, i / MAP + _region.y + 0.5f); };
  int a = (from.y - _region.y) * MAP + from.x - _region.x, b = (to.y - _region.y) * MAP + to.x - _region.x;
  if (a == b) return {pos(a)};
  if (_solid[b]) return {};
  static std::vector<float> g, f;
  static std::vector<int> prev, open_pass, closed_pass;
  static int pass = 0;
  if (g.size() != (size_t)MAP * MAP) g.assign(MAP * MAP, 0), f = g, prev.assign(MAP * MAP, -1), open_pass.assign(MAP * MAP, 0), closed_pass = open_pass;
  pass++;
  auto cost = [&](int p, int q) {
    float dx = (float)abs(p % MAP - q % MAP), dy = (float)abs(p / MAP - q / MAP);
    return sqrtf(dx * dx + dy * dy);
  };
  auto worse = [&](int x, int y) { return f[x] > f[y] || (f[x] == f[y] && g[x] < g[y]); }; // SortPoints
  std::vector<int> open;
  auto push_heap = [&](int64_t hole, int64_t top, int v) {
    int64_t parent = (hole - 1) / 2;
    while (hole > top && worse(open[parent], v)) open[hole] = open[parent], hole = parent, parent = (hole - 1) / 2;
    open[hole] = v;
  };
  auto pop_heap = [&]() { // SortArray::pop_heap(0, size): the top goes last, adjust_heap fills the hole
    int64_t len = (int64_t)open.size() - 1;
    int v = open[len];
    open[len] = open[0];
    int64_t hole = 0, child = 2;
    while (child < len) {
      if (worse(open[child], open[child - 1])) child--;
      open[hole] = open[child], hole = child, child = 2 * (child + 1);
    }
    if (child == len) open[hole] = open[child - 1], hole = child - 1;
    push_heap(hole, 0, v);
  };
  g[a] = 0, f[a] = cost(a, b);
  open.push_back(a);
  bool found = false;
  while (!open.empty()) {
    int p = open[0];
    if (p == b) { found = true; break; }
    pop_heap();
    open.pop_back();
    closed_pass[p] = pass;
    int x = p % MAP, y = p / MAP;
    auto walk = [&](int dx, int dy) { int nx = x + dx, ny = y + dy; return nx >= 0 && ny >= 0 && nx < MAP && ny < MAP && !_solid[ny * MAP + nx] ? ny * MAP + nx : -1; };
    int nb[8], n = 0;
    int top = walk(0, -1), right = walk(1, 0), bottom = walk(0, 1), left = walk(-1, 0);
    for (int e : {top, right, bottom, left}) if (e >= 0) nb[n++] = e;
    if (left >= 0 && top >= 0 && walk(-1, -1) >= 0) nb[n++] = walk(-1, -1);
    if (top >= 0 && right >= 0 && walk(1, -1) >= 0) nb[n++] = walk(1, -1);
    if (right >= 0 && bottom >= 0 && walk(1, 1) >= 0) nb[n++] = walk(1, 1);
    if (bottom >= 0 && left >= 0 && walk(-1, 1) >= 0) nb[n++] = walk(-1, 1);
    for (int i = 0; i < n; i++) {
      int e = nb[i];
      if (closed_pass[e] == pass) continue;
      float tentative = g[p] + cost(p, e);
      bool fresh = false;
      if (open_pass[e] != pass) open_pass[e] = pass, open.push_back(e), fresh = true;
      else if (tentative >= g[e]) continue;
      prev[e] = p, g[e] = tentative, f[e] = tentative + cost(e, b);
      if (fresh) push_heap((int64_t)open.size() - 1, 0, e);
      else push_heap(std::find(open.begin(), open.end(), e) - open.begin(), 0, e);
    }
  }
  if (!found) return {};
  std::vector<glm::vec2> path;
  for (int p = b; p != a; p = prev[p]) path.push_back(pos(p));
  path.push_back(pos(a));
  std::reverse(path.begin(), path.end());
  return path;
}

// the record's "nav": {"bot": true} (written out, not the default): the auto-player walks by creature_navigation
bool Game::nav_bot() const {
  return !trav && arena && arena->mobs.nav.on && rec.contains("nav") && rec["nav"].is_object() && rec["nav"].value("bot", false) == true;
}

glm::vec3 Game::_bot(float delta) {
  if (_linger > 0) { // standing to look at something is not being stuck
    _stuck_t = 0;
    _last_pos = player.position;
    return glm::vec3(0);
  }
  if (scroll) return glm::vec3(0); // forced_scroll_stage: its own auto-player (Scroll::steer), no path to a goal
  if (side) return side->bot(*this, delta); // side_view_mode: run, jump, climb along the plane
  _map();
  glm::vec3 target = rides ? rides->aim(*this) : glm::vec3(INF); // a vehicle to get in first
  if (roads) target = Roads::aim(*this, target); // road_network_traffic: a car to take, the way out of the police's sight
  if (none(target)) target = Life::aim(*this, Talk::aim(*this, adv ? adv->aim(*this, pack ? pack->target(*this, Quest::aim(*this, goal())) : Quest::aim(*this, goal())) : pack ? pack->target(*this, Quest::aim(*this, goal())) : Quest::aim(*this, goal()))); // else a shop its goal needs, else the quest log's objective, else the usual goal; else a resident to visit (life.h)
  if (board) if (glm::vec3 b = board->aim(*this); !none(b)) target = b; // riding a board: the next ramp or rail (board.h)
  if (phys) target = phys->aim(*this, target); // breakable_containers: a container its goal wants broken (physics.h)
  if (sect) if (glm::vec3 b = sect->aim(*this); !none(b)) target = b; // sections.h: the next section's start
  _path_t -= delta;
  const bool by_nav = nav_bot();
  if (by_nav && glm::length(glm::vec2(want.x, want.z)) < 0.05f) _stuck_t = 0, _last_pos = player.position; // the last step stood on purpose (a hold, a count-in, knocked out, aiming): not stuck
  glm::vec3 go;
  const bool nav_walk = by_nav && !none(target);
  if (nav_walk) { // creature_navigation (paths.h): the record's "nav" with "bot" walks the auto-player as it walks the creatures: levels, drops, doors that open and shut
    go = arena->mobs.nav.follow(arena->_walk, player.position, target, {0.3f, 1.7f, NAV_WALK}, delta);
    const Route& r = arena->_walk;
    const float off = glm::length(glm::vec2(target.x - player.position.x, target.z - player.position.z));
    // there: it stands (also at the end of its path within 1.5 m: a goal by a wall is short of the body's own width)
    if ((off < 0.5f || (r.state && r.i >= r.pts.size() && off < 1.5f)) && fabsf(target.y - player.position.y) < 1.2f) {
      go = glm::vec3(0);
      const glm::vec3 eye = player.position + glm::vec3(0, 1.2f, 0);
      if (arena->hits(player.position + glm::vec3(-sinf(yaw), 0, -cosf(yaw)) * 0.45f + glm::vec3(0, 0.3f, 0), 0.2f, 1.4f))
        for (int k = 1; k < 8; k++) // holding with its face to a wall: it turns to the first open way (4 m clear)
          if (const float y = yaw + k * PI / 4; arena->clear(eye, eye + glm::vec3(-sinf(y), 0, -cosf(y)) * 4.0f)) { yaw = y; break; }
    }
  }
  if (trav) go = trav->walk(*this, target, delta); // traverse.h: its own map (drops, ramps, jumps, rails, swings); it sets _path
  else if (nav_walk && arena->_walk.state != 3) {} // no way at all: the grid below is tried
  else {
  if (_path_t <= 0) {
    _path_t = 0.33f;
    glm::ivec2 from = _open_cell(player.position);
    _path = _point_path(from, _open_cell(target));
  }
  glm::vec3 to = target - player.position;
  if (_path.size() > 1) { // aim a couple of cells ahead so corners are cut smoothly
    glm::vec2 next = _path[std::min<size_t>(2, _path.size() - 1)];
    to = glm::vec3(next.x, 0, next.y) - player.position;
  }
  to.y = 0;
  go = normalized(to);
  }
  // Safety net: should never trigger. If the body still makes no progress it tries the FIXES in turn, remembers what
  // worked there, and as a last resort steps to the next open cell on its path and logs the spot.
  char keyb[160];
  snprintf(keyb, sizeof keyb, "%s:%d,%d", rec.value("title", "").c_str(), (int)floorf(player.position.x / 4.0f), (int)floorf(player.position.z / 4.0f));
  std::string key = keyb;
  _stuck_t += delta;
  if (_fix_t > 0) {
    _fix_t -= delta;
    if (_fix == "jump") go.y = 1;
    else if (_fix == "left") go = rotated_y(go, PI / 2);
    else if (_fix == "right") go = rotated_y(go, -PI / 2);
    else if (_fix == "back") go = -go;
  } else if (memory.contains(key) && player.on_wall) {
    _fix = memory[key];
    _fix_t = tune["fix_time"].get<float>();
  } else if (_stuck_t > tune["stuck_timeout"].get<float>()) {
    if (glm::distance(player.position, _last_pos) < tune["stuck_dist"].get<float>()) {
      stuck_waits++;
      _tries++;
      sfx("bump");
      if (_tries == 1) happened("stuck", "");
      if (_tries > tune["max_tries"].get<int>()) {
        glm::vec3 g = goal();
        if (!worker_busy()) {
          Json entries = Lib::read(BOT_LOG, Json::array());
          entries.push_back({{"game", rec.value("title", "")}, {"at", {player.position.x, player.position.y, player.position.z}}, {"goal", {g.x, g.y, g.z}},
                             {"note", "no path and no fix worked; stepped ahead"}});
          Lib::write(BOT_LOG, entries);
        }
        status("Auto-player was stuck: stepped ahead and logged the spot for a fix");
        glm::vec2 cell = _path.size() > 1 ? _path[std::min<size_t>(3, _path.size() - 1)] : glm::vec2(_open_cell(player.position)) + glm::vec2(0.5f);
        float y = has_gen ? (float)gen.height(cell.x, cell.y) + 0.3f : player.position.y + 0.5f;
        if (trav) y = trav->floor_at(*this, glm::vec3(cell.x, player.position.y + 2.5f, cell.y)) + 0.05f; // open air: onto that cell's own floor, never into a plateau's side
        if (y > -1e8f) player.position = glm::vec3(cell.x, y, cell.y);
        _tries = 0;
      } else {
        _fix = FIXES[(_tries - 1) % 4];
        _fix_key = key;
        _fix_t = tune["fix_time"].get<float>();
      }
    } else {
      _tries = 0;
      if (!_fix.empty() && !memory.contains(_fix_key)) {
        memory[_fix_key] = _fix;
        write_atomic(user_file("bot_memory.json"), json_text(Json::parse(memory.dump()), "\t"));
        status("Auto-player learned: " + _fix + " at " + _fix_key);
        happened("learned", "");
      }
    }
    if (_fix_t <= 0) _fix = "";
    _stuck_t = 0;
    _last_pos = player.position;
  }
  return go;
}

// ---------- creatures and used parts (every drawn frame, as Godot's _process) ----------
void Game::_creatures(World& w, Chunk c) {
  for (size_t i = 0; i < w.items.size(); i++) {
    json side = sidecar(w.items[i].glb);
    if (!side.is_object()) side = json::object(); // A static GLB can be authored without a sidecar.
    std::string anim = side.value("anim", "static");
    Creature k{c, (int)i};
    if (!k.m.setup(w.items[i].model, anim, side.value("kind", "") == "critter", w.items[i].glb, w.items[i].c)) continue;
    if (k.m.actor) w.items[i].visible = false; // drawn as its actor (draw)
    creatures.push_back(std::move(k));
  }
}

void Game::process(float delta, glm::vec3 cam) {
  if (doomer) return;
  ORE_HOOK("frame");
  body.at = glm::rotate(glm::translate(glm::mat4(1), player.position), body_yaw, {0, 1, 0});
  if (orbit) (ORE_HOOK("frame.orbit"), orbit->pose(*this, delta)); // the body faces the aim; its clip in the sandbox
  if (side) (ORE_HOOK("frame.side"), side->follow(*this, delta)); // the side camera's dead zone, look-ahead and rooms (drawn frames)
  if (stance) stance_pose(*this);         // lower when crouched (stance.h)
  if (sect) (ORE_HOOK("frame.sect"), sect->pose(*this)); // sections.h: the helper body at its size
  if (versus) (ORE_HOOK("frame.versus"), versus->process(*this, delta)); // versus_fighting_core: both fighters posed
  body.update(delta);
  if (rides) (ORE_HOOK("frame.rides"), rides->process(*this, delta, cam));
  if (pause_on) return; // pause.gd: the world stands still
  if (roads) (ORE_HOOK("frame.roads"), Roads::process(*this, delta, cam)); // the people's clips
  (ORE_HOOK("frame.trig"), Trig::frame(*this, delta));
  FrameTime mobs(FP_MOBS);
  if (box) (ORE_HOOK("frame.box"), box->mobs.process(delta, cam)); // the creatures' motion (ps1_creature.gd _process)
  if (arena) (ORE_HOOK("frame.arena"), arena->mobs.process(delta, cam));
  for (Creature& k : creatures) {
    World* w = k.chunk.first == INT_MIN ? &level : gen.chunks.count(k.chunk) ? &gen.chunks[k.chunk] : nullptr;
    if (!w || k.item >= (int)w->items.size()) continue;
    Placed& pl = w->items[k.item];
    k.m.process(delta, pl.at, cam, has_gen ? std::function<float(float, float)>([&](float x, float z) { return (float)gen.height(x, z); }) : nullptr);
    if (!k.m.actor) pl.local = k.m.local;
  }
  for (Turn& t : turns) {
    t.t = std::min(t.t + delta, 0.6f);
    if (!gen.chunks.count(t.chunk)) continue;
    if (Placed* node = gen.node_at({t.at})) {
      const Node& n = node->model->nodes[t.node];
      glm::vec3 deg = t.from + (t.to - t.from) * back_in_out(t.t / 0.6f);
      node->local[t.node] = glm::translate(glm::mat4(1), n.pos) * glm::mat4(euler_yxz(deg)) * glm::scale(glm::mat4(1), n.scale);
    }
  }
  if (seats) (ORE_HOOK("frame.seats"), Seats::process(*this, delta)); // the other seats' bodies
  if (life) (ORE_HOOK("frame.life"), Life::frame(*this, delta)); // the residents' walk and idle clips
}

void Game::draw(const glm::mat4& view) const {
  ORE_HOOK("draw");
  if (doomer) { doomer->draw(*this,view); return; }
  if (ui && ui->screen && GridBoard::render(*this)) return; // a grid board's 3D blocks ("blocks") are the whole picture
  world_draw(level);
  if (relay) relay->draw();
  (ORE_HOOK("draw.snap"), Snap::draw(*this), Factory::draw(*this));
  if (box) (ORE_HOOK("draw.box"), box->draw());
  if (arena) (ORE_HOOK("draw.arena"), arena->render());
  if (life) (ORE_HOOK("draw.life"), Life::draw(*this)); // the residents (life.h)
  if (xi) (ORE_HOOK("draw.xi"), xi->draw(*this)); // extras_i: decorations, territory flags
  if (xj) (ORE_HOOK("draw.xj"), xj->draw(*this)); // extras_j: breakable blocks, zoned plots
  if (xk) (ORE_HOOK("draw.xk"), xk->draw(*this)); // extras_k: platforms, gates, the zone
  if (plat) ClimbParts::draw(*this);
  if (tac) (ORE_HOOK("draw.tac"), tac->draw(*this)); // tactical.h: the maps shut doors
  if (xg) (ORE_HOOK("draw.xg"), xg->draw(*this)); // collectibles
  if (xb) (ORE_HOOK("draw.xb"), Xb::draw(*this)); // extras_b blood: drops and pools
  if (xf) (ORE_HOOK("draw.xf"), xf->draw(*this)); // double-damage pickups
  if (sti) (ORE_HOOK("draw.sti"), sti->draw(*this)); // standin.h: its pickups, animals, ropes, cables, ghosts, goal frames, the race road
  if (xh) (ORE_HOOK("draw.xh"), xh->draw(*this)); // extras_h: locks, belts, roofs, the ball
  if (trav) (ORE_HOOK("draw.trav"), trav->draw(*this)); // traverse.h: the rails
  if (match) (ORE_HOOK("draw.match"), match->render(*this)); // team marks, the points' rings (match.h)
  if (stealth) (ORE_HOOK("draw.stealth"), stealth->render(*this)); // bodies, the marks over guards
  if (versus) (ORE_HOOK("draw.versus"), versus->render()); // versus_fighting_core: the opponent
  if (fp && orbit && !orbit->first_person() && !(rides && rides->riding >= 0)) body.draw(); // the orbit camera sees the body (a vehicle draws its own rider)
  if (phys) (ORE_HOOK("draw.phys"), phys->draw());
  if (build) (ORE_HOOK("draw.build"), Build::draw(*this)); // grid_build_mode: what was built, the ghost
  if (shot) (ORE_HOOK("draw.shot"), shot->render(*this)); // the arc preview (shot.h)
  if (sport) (ORE_HOOK("draw.sport"), sport->render(*this)); // the pitch and the players (sport.h)
  if (guns) (ORE_HOOK("draw.guns"), guns->render()); // shots, tracers, pickups, the gun in hand
  if (swim) (ORE_HOOK("draw.swim"), swim->draw()); // a fixed level's water tops
  if (scroll) (ORE_HOOK("draw.scroll"), scroll->draw(*this)); // the stage's segment boxes
  if (sect) (ORE_HOOK("draw.sect"), sect->draw(*this)); // sections.h: targets, the waiting hero
  for (auto& [c, w] : gen.chunks)
    if (!seats || Seats::sees(*this, c)) world_draw(w); // seats: each view draws only the chunks in front of it
  for (auto& k : creatures)
    if (k.m.actor) k.m.draw(glm::mat4(1));
  if (roads) (ORE_HOOK("draw.roads"), Roads::draw(*this)); // road_network_traffic: the road ground, traffic, people
  if (race) (ORE_HOOK("draw.race"), race->draw(*this)); // race_manager_ai: rivals, checkpoint markers
  if (rides) (ORE_HOOK("draw.rides"), rides->draw(*this)); // the vehicles, and the body as below or on its seat
  if (board) (ORE_HOOK("draw.board"), board->render(*this)); // ramps and rails (board.h)
  else if (!fp && !(ui && ui->screen) && (!cursor || cursor->avatar)) body.draw(); // the eyes never see their own body; screen mode and a cursor game without one have none
}

// ---------- the level editor (stage 5c) ----------
void Game::edit_level(World&& w) {
  world_free(level);
  level = std::move(w);
  std::erase_if(creatures, [](const Creature& k) { return k.chunk.first == INT_MIN; }); // they point at the old level's items
  _creatures(level, {INT_MIN, 0});
  Pieces::setup(*this, true); // its pieces on the new level, what was done kept
  _grid_at = glm::vec3(INF); // the path-finder's map is made again
}

void Game::edit_chunks(glm::vec3 at) { // physics' chunk step, round the camera
  if (has_gen) { FrameTime t(FP_CHUNKS); gen.update(at); }
  if (gen.changed)
    for (auto& [c, w] : gen.chunks)
      if (std::none_of(creatures.begin(), creatures.end(), [&](const Creature& k) { return k.chunk == c; })) _creatures(w, c);
  std::erase_if(creatures, [&](const Creature& k) { return k.chunk.first != INT_MIN && !gen.chunks.count(k.chunk); });
}

// ---------- a live rebuild keeps the moment ----------
static json vec(glm::vec3 v) { return {v.x, v.y, v.z}; }
static glm::vec3 vec(const json& j) { return {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()}; }

json Game::save() const {
  ORE_HOOK("save");
  json k = json::array(), t = json::array();
  for (auto& c : creatures) k.push_back({c.chunk.first, c.chunk.second, c.item, c.m.save()});
  for (auto& u : turns) t.push_back({u.chunk.first, u.chunk.second, vec(u.at), u.node, vec(u.from), vec(u.to), u.t});
  json seen = json::array(), found = json::array(), noticed = json::array(), path = json::array();
  for (auto& s : gen.seen) seen.push_back(s);
  for (auto& c : gen.found) found.push_back({c.first, c.second});
  for (auto& s : _noticed) noticed.push_back(s);
  json out = {{"ai", ai}, {"state", state}, {"wins", wins}, {"stuck_waits", stuck_waits}, {"discoveries", discoveries}, {"pos", vec(player.position)},
          {"vel", vec(player.velocity)}, {"floor", player.on_floor}, {"yaw", yaw}, {"pitch", pitch}, {"body_yaw", body_yaw}, {"hud", hud},
          {"hud_visible", hud_visible}, {"hud_t", hud_t}, {"load", {load_visible, load_alpha, load_t}}, {"transfer_screen", transfer_screen}, {"pause", pause_on}, {"page", page},
          {"t", {_t, _tune_t, _path_t, _stuck_t, _fix_t, _step_left, _linger, _biome_t, _dest_t}}, {"last", vec(_last_pos)}, {"safe", vec(_safe)},
          {"roam", vec(_roam)}, {"dest", vec(_dest)}, {"dest_kind", _dest_kind}, {"glance", vec(_glance)}, {"fix", _fix}, {"fix_key", _fix_key},
          {"biome", _biome}, {"tries", _tries}, {"air", _air}, {"seen", seen}, {"found", found}, {"noticed", noticed}, {"creatures", k},
          {"turns", t}, {"boss_tries", boss_tries}, {"tune", tune}, {"clip", body.clip}, {"chain", chain}, {"menu", menu_sel}};
  if (_speedrun_timer) out["speedrun_seconds"] = _speedrun_seconds;
  if (arena) (ORE_HOOK("save.arena"), out["arena"] = arena->save());
  if (phys) (ORE_HOOK("save.phys"), out["phys"] = phys->save());
  if (prog) (ORE_HOOK("save.prog"), out["prog"] = Progress::dump(*this));
  if (ui) (ORE_HOOK("save.ui"), out["ui"] = Ui::save(*this));
  if (pack) (ORE_HOOK("save.pack"), out["pack"] = pack->save());
  if (talk && talk->on) (ORE_HOOK("save.talk"), out["talk"] = Talk::dump(*this));
  if (cb) (ORE_HOOK("save.cb"), out["cb"] = cb->save());
  if (econ) (ORE_HOOK("save.econ"), out["econ"] = Econ::save(*this));
  if (loot) (ORE_HOOK("save.loot"), out["loot"] = loot->save());
  if (rides) (ORE_HOOK("save.rides"), out["rides"] = rides->save());
  if (roads) (ORE_HOOK("save.roads"), out["roads"] = roads->save());
  if (!flags.empty()) (ORE_HOOK("save.flags"), out["flags"] = flags); // the one flag store (Progress also keeps it in a slot)
  if (pieces) (ORE_HOOK("save.pieces"), out["pieces"] = Pieces::dump(*this));
  if (guns) (ORE_HOOK("save.guns"), out["guns"] = guns->save());
  if (clk) (ORE_HOOK("save.clock"), out["clock"] = Clock::save(*this));
  if (trig) (ORE_HOOK("save.trig"), out["trig"] = Trig::dump(*this));
  if (quest) (ORE_HOOK("save.quest"), out["quest"] = Quest::dump(*this));
  if (map) (ORE_HOOK("save.map"), out["map"] = Map::save(*this));
  if (cams) (ORE_HOOK("save.cams"), out["cams"] = {cams->view, cams->on, cams->seen, cams->heading, cams->bank_done});
  if (cursor) (ORE_HOOK("save.cursor"), out["cursor"] = {cursor->focus.x, cursor->focus.y, cursor->focus.z, cursor->yaw, cursor->pitch, cursor->dist});
  if (waves) (ORE_HOOK("save.waves"), out["waves"] = waves->save(*this));
  if (swim) (ORE_HOOK("save.swim"), out["swim"] = swim->save());
  if (match) (ORE_HOOK("save.match"), out["match"] = match->save(*this));
  if (tac) (ORE_HOOK("save.tac"), out["tac"] = tac->save()); // tactical.h: the phase, coins, charges, ultimate points
  if (squad) (ORE_HOOK("save.squad"), out["squad"] = squad->save());
  if (scroll) (ORE_HOOK("save.scroll"), out["scroll"] = scroll->save());
  if (stealth) (ORE_HOOK("save.stealth"), out["stealth"] = stealth->save(*this));
  if (adv) (ORE_HOOK("save.adv"), out["adv"] = adv->save());
  if (stalker) (ORE_HOOK("save.stalker"), out["stalker"] = stalker->save(*this));
  if (life) (ORE_HOOK("save.life"), out["life"] = Life::save(*this));
  if (race) (ORE_HOOK("save.race"), out["race"] = race->save());
  if (sect) (ORE_HOOK("save.sections"), out["sections"] = sect->save(*this));
  if (build) (ORE_HOOK("save.build"), out["build"] = Build::save(*this));
  if (towers) (ORE_HOOK("save.towers"), out["towers"] = towers->save(*this));
  if (rts) (ORE_HOOK("save.rts"), out["rts"] = rts->save(*this));
  if (trav) (ORE_HOOK("save.trav"), out["trav"] = trav->save());
  if (air_jump) out["air_jump"] = air_jump->save();
  if (relay) out["relay"] = relay->save();
  if (orbit && !orbit->views.empty()) out["camera_view"] = orbit->view_index;
  return out;
}

void Game::load(const json& j) {
  ORE_HOOK("load");
  if (_speedrun_timer) {
    const auto elapsed = j.find("speedrun_seconds");
    const double seconds = elapsed != j.end() && elapsed->is_number() ? elapsed->get<double>() : 0;
    _speedrun_seconds = std::isfinite(seconds) && seconds >= 0 ? seconds : 0;
  }
  if (!(worker_boxes().live && platform_fight)) ai = j.value("ai", ai);
  state = j.value("state", state), wins = j.value("wins", 0), stuck_waits = j.value("stuck_waits", 0);
  discoveries = j.value("discoveries", 0), yaw = j.value("yaw", 0.0f), pitch = j.value("pitch", 0.0f), body_yaw = j.value("body_yaw", 0.0f);
  player.position = vec(j["pos"]), player.velocity = vec(j["vel"]), player.on_floor = j.value("floor", false);
  if (relay && j.contains("relay")) relay->restore(*this, j["relay"]);
  hud = j.value("hud", ""), hud_visible = j.value("hud_visible", true), hud_t = j.value("hud_t", 0.0f);
  load_visible = j["load"][0], load_alpha = j["load"][1], load_t = j["load"][2];
  transfer_screen = j.value("transfer_screen", transfer_screen);
  pause_on = j.value("pause", false), page = j.value("page", 0);
  float* ts[] = {&_t, &_tune_t, &_path_t, &_stuck_t, &_fix_t, &_step_left, &_linger, &_biome_t, &_dest_t};
  for (int i = 0; i < 9; i++) *ts[i] = j["t"][i];
  _last_pos = vec(j["last"]), _safe = vec(j["safe"]), _roam = vec(j["roam"]), _dest = vec(j["dest"]), _glance = vec(j["glance"]);
  _dest_kind = j.value("dest_kind", ""), _fix = j.value("fix", ""), _fix_key = j.value("fix_key", ""), _biome = j.value("biome", "");
  _tries = j.value("tries", 0), _air = j.value("air", false), boss_tries = j.value("boss_tries", json::object());
  if (j.contains("tune")) tune = j["tune"];
  chain = j.value("chain", chain), _cont = _has_progress(), menu_sel = std::clamp(j.value("menu", menu_sel), 0, (int)menu_items().size() - 1); // a level 2 rebuilt is still this game
  _grid_at = glm::vec3(INF), _path_t = 0; // the map and path are made again at once from where the player stands
  if (has_gen) gen.update(player.position, 9999); // the chunks around where the player is now
  creatures.clear();
  _creatures(level, {INT_MIN, 0});
  for (auto& [c, w] : gen.chunks) _creatures(w, c);
  for (auto& s : j["seen"]) gen.seen.insert(s.get<std::string>());
  for (auto& c : j["found"]) gen.found.insert({c[0], c[1]});
  for (auto& s : j["noticed"]) _noticed.insert(s.get<std::string>());
  for (auto& c : j["creatures"])
    for (Creature& k : creatures)
      if (k.chunk == Chunk{c[0], c[1]} && k.item == c[2])
        k.m.load(c[3]);
  for (auto& u : j["turns"]) turns.push_back({{u[0], u[1]}, vec(u[2]), u[3], vec(u[4]), vec(u[5]), u[6]});
  for (auto& [c, list] : gen.notables) // what was collected stays collected
    for (auto& n : list)
      if (gen.seen.count(n.key) && n.use.value("take", 0.0) != 0)
        if (Placed* p = gen.node_at(n)) p->visible = false;
  body.play(j.value("clip", "idle"), 0);
  if (arena && j.contains("arena")) arena->load(j["arena"]);
  if (phys && j.contains("phys")) phys->load(j["phys"]);
  if (j.contains("prog")) Progress::undump(*this, j["prog"]);
  if (rides && j.contains("rides")) rides->load(j["rides"]);
  if (roads && j.contains("roads")) roads->load(j["roads"]);
  if (swim && j.contains("swim")) swim->load(j["swim"]);
  if (j.contains("ui")) Ui::restore(*this, j["ui"]);
  if (pack && j.contains("pack")) pack->restore(j["pack"]);
  if (j.contains("talk")) Talk::undump(*this, j["talk"]);
  if (cb && j.contains("cb")) cb->restore(*this, j["cb"]);
  if (j.contains("flags")) flags = j["flags"].get<std::set<std::string>>();
  if (econ && j.contains("econ")) Econ::restore(*this, j["econ"]); // a live rebuild: no time-away catch-up
  if (loot && j.contains("loot")) loot->restore(*this, j["loot"]);
  if (j.contains("pieces")) Pieces::undump(*this, j["pieces"]);
  if (guns && j.contains("guns")) guns->restore(j["guns"]);
  if (j.contains("clock")) Clock::load(*this, j["clock"], false);
  if (j.contains("trig")) Trig::undump(*this, j["trig"]);
  if (j.contains("quest")) Quest::undump(*this, j["quest"]);
  if (map && j.contains("map")) Map::load(*this, j["map"]);
  if (cams && j.contains("cams")) cams->view = j["cams"][0].get<std::string>(), cams->on = j["cams"][1].get<int>(), cams->seen = j["cams"][2].get<std::set<std::string>>(), cams->heading = j["cams"][3].get<float>(), cams->bank_done = j["cams"][4].get<bool>();
  if (cursor && j.contains("cursor")) cursor->focus = {j["cursor"][0], j["cursor"][1], j["cursor"][2]}, cursor->yaw = j["cursor"][3], cursor->pitch = j["cursor"][4], cursor->dist = j["cursor"][5];
  if (orbit && !orbit->views.empty() && j.contains("camera_view") && j["camera_view"].is_number_unsigned()) {
    const size_t view = j["camera_view"];
    if (view < orbit->views.size()) orbit->select_view(view);
  }
  if (waves && j.contains("waves")) waves->load(*this, j["waves"]);
  if (match && j.contains("match")) match->load(*this, j["match"]);
  if (tac && j.contains("tac")) tac->load(*this, j["tac"]);
  if (squad && j.contains("squad")) squad->load(*this, j["squad"]);
  if (scroll && j.contains("scroll")) scroll->load(*this, j["scroll"]);
  if (stealth && j.contains("stealth")) stealth->load(*this, j["stealth"]);
  if (adv && j.contains("adv")) adv->load(j["adv"]);
  if (stalker && j.contains("stalker")) stalker->load(*this, j["stalker"]);
  if (life && j.contains("life")) Life::load(*this, j["life"]);
  if (sect && j.contains("sections")) sect->load(*this, j["sections"]); // before the race: an active race section brings its race back
  if (race && j.contains("race")) race->load(*this, j["race"]);
  if (build && j.contains("build")) Build::load(*this, j["build"]);
  if (towers && j.contains("towers")) towers->load(*this, j["towers"]);
  if (rts && j.contains("rts")) rts->load(*this, j["rts"]);
  if (trav && j.contains("trav")) trav->load(j["trav"]);
  if (air_jump && j.contains("air_jump")) air_jump->load(j["air_jump"]);
}

// ---------- the owner's five-minute rules (live play; reads the game, never changes it) ----------
std::string Game::plan() {
  ORE_HOOK("plan");
  if (box) { // note: a character build's line added (unchanged without one); under water and short of breath: air first (swim.h)
    std::string p = box->bot.plan() + (waves ? " Waves: " + waves->plan("") + "." : "");
    return CharBuild::note(*this, swim ? swim->box_plan(*this, p) : p);
  }
  if (xe) if (std::string s = xe->plan(*this); !s.empty()) return s; // extras_e.h: its errand
  if (std::string s = Talk::plan(*this); !s.empty()) return CharBuild::note(*this, s); // a conversation: its goal and the choice it takes
  if (std::string s = Ui::plan(*this); !s.empty()) return CharBuild::note(*this, s + Abl::plan(*this)); // screen mode or a panel: the ui's goal and plan (and the effects it simulated)
  if (moba) return rec.value("prompt", "Procedural Moba");
  if (platform_fight) return PlatformFight::plan(*this);
  if (floodworks) return Floodworks::plan(*this);
  if (versus) return CharBuild::note(*this, versus->plan(*this)); // versus_fighting_core: the bout and the move it makes
  glm::vec3 p = player.position, target = _dest;
  std::string goal;
  bool explore = false;
  glm::vec3 gate = has_gen ? gen.next_gate(p) : glm::vec3(INF);
  if (rec.is_object() && rec.contains("goal")) goal = "reach the level's goal", target = v3(rec["goal"]);
  else if (!none(gate)) goal = "find gate " + std::to_string(wins + 1), target = gate;
  else goal = "explore and see new things (" + std::to_string(discoveries) + " seen)", explore = true;
  int dist = none(target) ? 0 : (int)glm::length(glm::vec2(target.x - p.x, target.z - p.z));
  std::string how = _linger > 0 ? "stop and look at what is here, then walk on"
                    : _fix_t > 0 && !_fix.empty() ? "blocked here: trying '" + _fix + "' to get past"
                    : none(target) ? "pick a new place ahead to walk to"
                    : explore ? "walk to the " + (_dest_kind == "heading" || _dest_kind.empty() ? std::string("open ground") : _dest_kind) + " " + std::to_string(dist) + " m ahead"
                                     : "follow the path round what is in the way, " + std::to_string(dist) + " m to go";
  if (std::string m = explore ? Map::plan(*this) : ""; !m.empty()) how = m; // maps_radar_fog: toward unexplored ground
  if (std::string p = Progress::plan(*this); !p.empty()) how = p;
  if (std::string s = pack ? pack->plan(*this) : ""; !s.empty()) how = s; // a shop or money its goal needs
  if (std::string e = Econ::plan(*this); !e.empty()) how = e; // an economy goal: the panel, what pays back soonest
  if (std::string p = Pieces::plan(*this); !p.empty()) how = p;
  if (std::string b = Snap::plan(*this); !b.empty()) how = b;
  if (std::string f = Factory::plan(*this); !f.empty()) how = f;
  if (run) Run::plan(*this, goal, how); // roguelike_run: the floor, a treasure room on the way
  if (side && ai && !side->doing.empty()) how = side->doing; // side_view_mode's run, jump and climb
  if (std::string t = Talk::how(*this); !t.empty()) how = t; // someone to talk to on the way
  if (std::string l = Life::how(*this); !l.empty()) how = l; // a resident to chat with or give a gift (life.h)
  if (roads) how = Roads::plan(*this, how); // road_network_traffic
  if (race) race->plan(*this, goal, how); // race_manager_ai
  if (rides) how = rides->plan(*this, how);
  if (std::string c = Clock::plan(*this); !c.empty()) how = c; // a clock goal: hurry time
  if (swim) how = swim->how(*this, how); // to the water, swim, dive, come up for air
  if (arena && !arena->doing.empty()) how = arena->doing; // a creature near: what it does about it
  if (loot && !loot->doing.empty()) how = loot->doing;   // loot to pick up or hunt (loot.h)
  if (squad && !squad->doing.empty()) how = squad->doing;   // a teammate to revive, or downed (squad.h)
  if (stalker && !stalker->doing.empty()) how = stalker->doing; // the hunter near (stalker.h)
  if (adv && !adv->doing.empty()) how = adv->doing; // a hotspot: look, take, use, present (adventure.h)
  if (stealth && !stealth->doing.empty()) how = stealth->doing + (stealth->disguised ? " (in disguise: guards see through it only close up)" : ""); // guards: hide, sneak behind, take down (stealth.h)
  if (waves) how = waves->plan(how), goal = waves->goal().empty() ? goal : waves->goal();
  if (match) how = match->plan(how), goal = match->goal();
  if (tac) how = tac->plan(*this, how), goal = tac->goal(*this); // the agent, the ability it uses, its buy, its coins, the rank (tactical.h)
  if (plat && ai && !plat->doing.empty()) how = plat->doing; // the platformer move it is making
  if (trav && ai && !trav->doing.empty() && (!arena || arena->doing.empty() || trav->hop >= 0)) how = trav->doing; // traverse.h: the jump, glide, rail or swing it makes
  if (phys && !phys->goal_line.empty()) goal = phys->goal_line, how = phys->doing; // a ball or box to play to a goal
  if (shot && !shot->goal_line.empty()) goal = shot->goal_line, how = shot->doing; // ... by aimed shots (shot.h)
  if (board && !board->goal_line.empty() && rides && rides->riding >= 0) goal = board->goal_line, how = board->doing.empty() ? how : board->doing; // riding a board: the course (board.h)
  if (sport && !sport->goal_line.empty()) goal = sport->goal_line, how = sport->doing.empty() ? how : sport->doing; // ... or a team game (sport.h)
  if (xj && !xj->doing.empty()) how = xj->doing; // extras_j
  if (guns && !guns->doing.empty() && !(tac && tac->buy_phase(*this))) how = guns->doing; // ... with a gun (guns.h); not over a tactical buy phase's plan
  if (std::string b = match ? Snap::plan(*this) : ""; !b.empty()) how += "; " + b; // snap blocks in a match's count-in (snap.h "while_frozen")
  if (scroll) scroll->plan(*this, goal, how);              // forced_scroll_stage: keep up, lanes, jumps, flaps, dodges
  if (Cover* cv = Cover::of(*this); cv && !cv->doing.empty()) how = cv->doing + "; " + how; // cover_shooting (cover.h)
  if (arena && arena->mobs.bots && !arena->mobs.bots->teams.empty()) how += "; " + arena->mobs.bots->plan(arena->mobs); // shooter_bot_brain: the teams' standing (bots.h)
  if (std::string t = Trig::plan(*this); !t.empty()) how = t; // a timed prompt, a scene, a trigger to set off
  if (cams) how = cams->plan(*this, how); // the monitor, a camera zone not seen yet, the camera showing
  if (cursor) Cursor::plan(*this, goal, how);
  if (build) Build::plan(*this, goal, how); // what it builds or removes next, and how
  if (rts) how = rts->plan(how), goal = rts->goal(); // strategy_base: the strategy brain leads the cursor's clicks
  if (towers) how = towers->plan(how), goal = towers->goal(); // tower_defence: its builds lead the cursor's clicks
  if (sect) sect->plan(*this, goal, how); // sections.h: the section it plays or walks to
  if (std::string q = Quest::plan(*this, how); !q.empty()) return CharBuild::note(*this, q); // an active quest's objective leads (quest.h)
  if (!ach_goal.empty()) return CharBuild::note(*this, ach_goal + ". Plan: " + ach_plan + "; now: " + how + "."); // an achievement to earn leads
  return CharBuild::note(*this, "Goal: " + goal + ". Plan: " + how + ".");
}

double Watch::limit(const Game& g) { return g.rec.is_object() && g.rec.contains("idle_takeover_s") && g.rec["idle_takeover_s"].is_number() ? g.rec["idle_takeover_s"].get<double>() : 300.0; }

std::string Watch::frame(Game& g, double dt, bool input, bool hold) {
  hold = hold || g.pause_on || g.state != "play" || (g.box && g.box->open) || Trig::locked(g); // paused, a menu (title, loading, the bag), a cutscene
  std::string out;
  if (took && input) { // a takeover ends with any input; a hand-over by + stays until + again
    took = false, idle = 0;
    if (g.ai) out = "give";
  }
  if (!g.ai && out.empty()) {
    took = false, stalled = 0, work = -1, line_t = 0;
    idle = input || hold ? 0 : idle + dt;
    double lim = limit(g), left = lim - idle;
    char t[200] = "";
    if (left <= 0) idle = 0, took = true, out = "take";
    else if (left <= COUNT) snprintf(t, sizeof t, "No input: the auto-player takes over in %d s. Move the mouse or press a key to keep playing.", (int)ceil(left));
    else if (left <= WARN) snprintf(t, sizeof t, "No input for %d:%02d. The auto-player takes over in 1 minute. Move the mouse or press a key to keep playing.", (int)idle / 60, (int)idle % 60);
    if (out.empty()) line = t;
  }
  if (!g.ai || out == "give") return out;
  if ((line_t -= dt) <= 0 || out == "take") line_t = 0.5, line = (took ? "(Took over after no input: any key or mouse move gives it back.) " : "") + g.plan() + (g.orbit ? g.orbit->note(g) : "") + (g.top ? g.top->note(g) : "") + (g.stance ? g.stance->note(g) : "") + (g.xf ? g.xf->note(g) : "") + (g.xg ? g.xg->note(g) : "") + (g.xh ? g.xh->note(g) : "") + (g.xi ? g.xi->note(g) : "") + (g.xk ? g.xk->note(g) : "") + (g.seats ? Seats::note(g) : "") + (g.xd ? g.xd->note(g) : "") + (g.xb ? Xb::note(g) : "") + Xc::note(g) + (g.sti ? g.sti->note(g) : ""); // the orbit's lock and aim (orbit.h)
  int now = g.discoveries + g.wins + (int)g.ach_have + (g.ach ? (int)g.ach->earned.size() : 0); // an achievement's count rising is progress
  if (g.box) {
    now += g.box->stats["placed"].get<int>();
    for (const char* k : {"mined", "crafted", "killed"})
      for (auto& [n, v] : g.box->stats[k].items()) now += v.get<int>();
  }
  const std::string& task = g.box ? g.box->bot.task : "";
  bool waiting = task == "night in" || task == "sleep" || task == "shelter"; // waiting for the morning is its plan
  if (now != work || glm::distance(g.player.position, anchor) > 3.0f) work = now, anchor = g.player.position, stalled = 0, flagged = false;
  else if (!hold && !waiting && (stalled += dt) >= STALL && !flagged) flagged = true, out = "stalled";
  return out;
}

std::string Watch::note(Game& g, const std::string& prompt) {
  glm::vec3 p = g.player.position;
  std::string doing = g.box ? g.box->bot.task : g.dest_kind().empty() ? "walking" : "heading for the " + g.dest_kind();
  char t[1024];
  snprintf(t, sizeof t, "Auto-player made no progress for 5 minutes (no work done, not 3 m from where it was). %s At %.1f, %.1f, %.1f in '%s'. Doing: %s.", g.plan().c_str(), p.x, p.y,
           p.z, g.rec.is_object() ? g.rec.value("title", "").c_str() : "", doing.c_str());
  log_line("%s", t);
  std::string dir = (Lib::ROOT != Lib::HOME ? Lib::path_of(Lib::ROOT) + "/notes" : ore_path("notes")) + "/open";
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  time_t now = time(nullptr);
  char when[32], file[32];
  strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S", localtime(&now)), strftime(file, sizeof file, "%Y%m%d_%H%M%S", localtime(&now));
  std::string path = dir + "/game_" + file + "_stalled.json"; // the shell's notes: <area>_<time>.json
  json j = {{"area", "game"}, {"text", t}, {"time", when}, {"prompt", prompt}, {"picture", ""}, {"build", ""}, {"worker_state", "auto-player made no progress"}, {"worker_status", ""}};
  return write_atomic(path, j.dump(2)) ? path : "";
}
