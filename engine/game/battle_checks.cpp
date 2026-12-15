// --sim checks for the turn-based bases on the effect interpreter: turn_based_battle_loop (battle.cpp). Records are
// made here; time is stepped, never waited.
#include "battle.h"
#include "abilities.h"
#include "cards.h"
#include "tactics.h"
#include "party.h"
#include "achievements.h"
#include "game.h"
#include "library.h"
#include "ps1.h"
#include "ui_kit.h"
#include <filesystem>
#include <array>
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

namespace {
constexpr float DT = 1.0f / 60;

json defs() {
  return json::parse(R"({"strike": {"name": "STRIKE", "do": [{"damage": 7}]}, "guard": {"name": "GUARD", "aim": "none", "do": [{"shield": 6}]},
    "spark": {"name": "SPARK", "cost": {"mp": 3}, "do": [{"damage": 10}]}, "mend": {"name": "MEND", "aim": "ally", "do": [{"heal": 8}]},
    "lash": {"name": "LASH", "do": [{"damage": 5}]}, "nip": {"name": "NIP", "do": [{"damage": 3}]}})");
}
json party_units() {
  return json::parse(R"([{"id": "hero", "side": 0, "vals": {"hp": 30, "speed": 5}, "piles": {"skills": ["strike", "guard"]}},
    {"id": "mage", "side": 0, "vals": {"hp": 18, "speed": 7, "mp": 9}, "piles": {"skills": ["spark", "mend"]}},
    {"id": "bramble", "side": 1, "vals": {"hp": 26, "speed": 4}, "piles": {"skills": ["lash"]}},
    {"id": "mite", "side": 1, "vals": {"hp": 12, "speed": 8}, "piles": {"skills": ["nip"]}}])");
}
json demo(const json& tmpl, const json& extra = json::object()) {
  json r = {{"title", "BATTLE CHECK"}, {"prompt", "battle check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]},
            {"abilities", {{"units", party_units()}, {"defs", defs()}}}, {"battle", json::object()}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
void open(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready(), g.ai = ai;
  if (ai) Ach::on(g);
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0), step(g, DT);
}
void steps(Game& g, int n) {
  for (int i = 0; i < n; i++) step(g, DT);
}
double hp(Game& g, const std::string& id) { return g.abil->w.units[g.abil->w.find(id)].v("hp"); }
std::string top(Game& g) { return g.ui && !g.ui->panels.empty() ? g.ui->panels.back().title : ""; }
std::string order(Game& g) {
  std::string s;
  for (int u : g.battle->order) s += (s.empty() ? "" : " ") + g.abil->w.units[u].id;
  return s;
}
// the auto-player plays until the battle is decided; the plan lines it showed on the way
std::string auto_battle(Game& g, int frames) {
  std::string plans;
  for (int f = 0; f < frames && g.battle->phase == "turn"; f++) {
    step(g, DT);
    if (f % 20 == 0) plans += g.plan() + "|";
  }
  return plans;
}
} // namespace

void battle_checks(const json& tmpl) {
  GodotRng rng(7);
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"overview", true}, {"move", 3},
                      {"at", {{"hero", {1, 2}}, {"mage", {1, 3}}, {"mite", {5, 2}}, {"bramble", {6, 5}}}},
                      {"walls", {{2, 1}, {2, 2}, {2, 3}, {2, 4}}}};
    rec["tactics_move_then_act"] = rec["tactics_path_blockers"] = true;
    rec["tactics_round_limit"] = {{"rounds", 1}};
    rec["enemy_death_effects"] = {{"duration", 0.4}, {"cue", "enemy_die"}};
    rec["abilities"]["units"][0]["vals"]["speed"] = 30;
    rec["abilities"]["units"][1]["vals"]["flying"] = 1;
    Game g;
    open(g, rng, rec, false);
    auto& w = g.abil->w;
    const int hero = w.find("hero"), mage = w.find("mage"), enemy = w.find("mite");
    const auto walk = Tactics::reach(g, hero), fly = Tactics::reach(g, mage);
    const int over_wall = 3 + 3 * 8, wall = 2 + 3 * 8;
    const bool paths = std::find(walk.begin(), walk.end(), over_wall) == walk.end() &&
                       std::find(fly.begin(), fly.end(), over_wall) != fly.end() &&
                       std::find(fly.begin(), fly.end(), wall) == fly.end();

    Battle::act(g, hero, {"MOVE", "", "move", "8"}, -1);
    const bool moved = Tactics::move_then_act(g) && g.tactics->moved && Tactics::reach(g, hero).empty() && g.battle->acts == 1;
    w.units[enemy].vals["hp"] = 3;
    Battle::act(g, hero, {"STRIKE", "", "ability", "strike"}, enemy);
    const bool defeated = w.units[enemy].dead && g.tactics->defeats.size() == 1 && g.battle->acts == 0;
    std::vector<uint8_t> effect(320 * 180 * 4, 0), expired(effect.size());
    UiCanvas on{g, effect.data(), 320, 180, glm::vec2(-1)}, off{g, expired.data(), 320, 180, glm::vec2(-1)};
    Tactics::draw(g, on);
    Tactics::tick(g, 0.5f);
    Tactics::draw(g, off);
    const bool faded = g.tactics->defeats.empty() && effect != expired;
    for (int i = 0; i < 10 && g.battle->phase == "turn"; ++i) {
      g.battle->acts = 0;
      Battle::tick(g, DT);
    }
    check(paths && moved && defeated && faded && g.battle->won && !w.units[w.find("bramble")].dead,
          "grid tactics: flights clear walls but cannot land on them, move spends one action, defeat appears on its tile, and survival wins with enemies alive");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"overview", true},
                      {"at", {{"hero", {2, 2}}, {"mage", {3, 1}}, {"mite", {3, 2}}, {"bramble", {5, 2}}}}};
    rec["tactics_enemy_intents"] = rec["tactics_relative_intents"] =
        rec["tactics_enemy_phase"] = rec["tactics_enemy_friendly_fire"] = true;
    rec["tactics_attack_order_view"] = rec["tactics_push"] = true;
    rec["keys"] = {{"attack_order", "Q"}};
    rec["abilities"]["defs"]["strike"]["grid_push"] = 1;
    rec["abilities"]["units"][0]["vals"]["speed"] = 9;
    rec["abilities"]["units"][3]["vals"]["speed"] = 30;
    Game g;
    open(g, rng, rec, false);
    auto& w = g.abil->w;
    const int hero = w.find("hero"), enemy = w.find("mite"), ally = w.find("bramble");
    const auto& intents = g.tactics->intents;
    const bool warned = !intents.empty() && intents.front().enemy == enemy &&
                        Tactics::intended_tile(g, intents.front()) == glm::ivec2(2, 2) &&
                        Tactics::where(g, enemy).find("#1 >2,2") != std::string::npos &&
                        order(g) == "hero mage mite bramble" && hp(g, "hero") == 30;
    std::array<uint8_t, 512> keys{};
    g.keys = keys.data();
    std::vector<uint8_t> hidden(320 * 180 * 4), shown(hidden.size()), released(hidden.size());
    UiCanvas before{g, hidden.data(), 320, 180, glm::vec2(-1)}, during{g, shown.data(), 320, 180, glm::vec2(-1)},
             after{g, released.data(), 320, 180, glm::vec2(-1)};
    Tactics::draw(g, before);
    keys[SDL_SCANCODE_Q] = 1;
    Tactics::draw(g, during);
    keys[SDL_SCANCODE_Q] = 0;
    Tactics::draw(g, after);
    const bool hold_order = g.key("attack_order") == SDL_SCANCODE_Q && shown != hidden && released == hidden;
    g.keys = nullptr;
    g.tactics->at[ally] = {5, 2}; // keep the push landing cell clear
    Battle::act(g, hero, {"STRIKE", "", "ability", "strike"}, enemy);
    const bool shifted = warned && g.tactics->pushes.size() == 1 && !g.tactics->pushes.front().bump &&
                         Tactics::pos(g, enemy) == glm::ivec2(4, 2) &&
                         Tactics::intended_tile(g, intents.front()) == glm::ivec2(3, 2);
    g.rec["tactics_relative_intents"] = false;
    const bool fixed = warned && Tactics::intended_tile(g, intents.front()) == glm::ivec2(2, 2);
    g.rec["tactics_relative_intents"] = true;
    g.tactics->at[ally] = {3, 2};
    g.battle->acts = 0;
    Battle::tick(g, DT); // mage
    g.battle->acts = 0;
    Battle::tick(g, DT); // mite
    steps(g, 34);
    check(warned && hold_order && shifted && fixed && hp(g, "bramble") == 23 && hp(g, "hero") == 30 && hp(g, "mage") == 18,
          "grid intentions: warnings precede the player phase, a remappable held key shows order, pushes shift attacks, and strikes can hit allies");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"overview", true}, {"at", {{"hero", {2, 2}}, {"mage", {3, 1}}}}};
    rec["tactics_enemy_phase"] = rec["tactics_enemy_intents"] = true;
    rec["abilities"]["templates"]["burrower"] = {{"side", 1}, {"vals", {{"hp", 3}, {"speed", 2}}},
                                                  {"piles", {{"skills", {"nip"}}}}};
    rec["tactics_reinforcements"] = {{"block_damage", 1}, {"block_priority", 9}, {"retry_blocked", true}, {"schedule", json::array({
        {{"id", "first"}, {"kind", "burrower"}, {"at", {2, 2}}, {"after_round", 0}},
        {{"id", "second"}, {"kind", "burrower"}, {"at", {4, 3}}, {"after_round", 0}},
    })}};
    rec["abilities"]["units"].erase(3);
    rec["abilities"]["units"].erase(2);
    Game g;
    open(g, rng, rec, false);
    auto& w = g.abil->w;
    const int mage = w.find("mage"), hero = w.find("hero");
    const bool warned = g.battle->round == 1 && g.battle->phase == "turn" && Tactics::has_reinforcements(g) &&
                        w.find("first") < 0 && w.find("second") < 0 && hp(g, "hero") == 30;
    std::vector<uint8_t> marked_board(320 * 180 * 4, 0), unmarked_board(marked_board.size());
    UiCanvas marks{g, marked_board.data(), 320, 180, glm::vec2(-1)}, plain{g, unmarked_board.data(), 320, 180, glm::vec2(-1)};
    Tactics::draw(g, marks);
    int target;
    std::string reason;
    const bool bot_blocks = Battle::plan(g, mage, target, reason) >= 0 && g.tactics->plan_cell == 4 + 3 * 8;
    g.battle->round = 0;
    Tactics::draw(g, plain);
    g.battle->round = 1;
    auto end_round = [&] {
      const int round = g.battle->round;
      for (size_t i = 0; i < w.units.size() && g.battle->round == round && g.battle->phase == "turn"; ++i) {
        g.battle->acts = 0;
        Battle::tick(g, DT);
      }
    };
    end_round();
    const int free_spawn = w.find("second");
    const bool blocked = g.battle->round == 2 && w.find("first") < 0 && hp(g, "hero") == 29;
    const bool emerged = free_spawn >= 0 && Tactics::pos(g, free_spawn) == glm::ivec2(4, 3) &&
                         order(g) == "mage hero second";
    g.tactics->at[hero] = {1, 2};
    end_round();
    const int retried = w.find("first");
    check(warned && marked_board != unmarked_board && bot_blocks && blocked && emerged && retried >= 0 &&
              Tactics::pos(g, retried) == glm::ivec2(2, 2) && !Tactics::has_reinforcements(g) &&
              Battle::unit(g) == mage && hp(g, "hero") == 29,
          "grid reinforcements: a marker appears a round early, a blocker takes one damage, and the spawn retries on the cleared tile");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"at", {{"hero", {2, 2}}, {"mite", {3, 2}}, {"bramble", {4, 2}}}}};
    rec["tactics_push"] = true;
    rec["tactics_push_collision"] = {{"damage", 1}, {"obstacles", json::array({{{"at", {3.0, 4.0}}, {"hp", 1}}})}};
    Game g;
    open(g, rng, rec, false);
    const int hero = g.abil->w.find("hero"), enemy = g.abil->w.find("mite"), ally = g.abil->w.find("bramble");
    Tactics::push_from(g, hero, enemy, 1);
    const bool hit_unit = hp(g, "mite") == 11 && hp(g, "bramble") == 25 && Tactics::pos(g, enemy) == glm::ivec2(3, 2);
    g.tactics->at[hero] = {3, 2};
    g.tactics->at[enemy] = {3, 3};
    Tactics::push_from(g, hero, enemy, 1);
    const bool hit_wall = hp(g, "mite") == 10 && g.tactics->map[3 + 4 * 8] == '.' &&
                          Tactics::pos(g, enemy) == glm::ivec2(3, 3) && g.tactics->pushes.size() == 2 &&
                          g.tactics->pushes.back().bump;
    Tactics::push_from(g, hero, enemy, 1);
    const bool clear = Tactics::pos(g, enemy) == glm::ivec2(3, 4);
    g.rec["tactics_push"] = false;
    Tactics::push_from(g, hero, enemy, 1);
    check(hit_unit && hit_wall && clear && Tactics::pos(g, enemy) == glm::ivec2(3, 4),
          "grid push: both units take collision damage, breakable obstacles take damage, and disabling push leaves the board unchanged");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"move", 2},
                      {"at", {{"hero", {1, 1}}, {"mage", {1, 3}}, {"bramble", {2, 1}}, {"mite", {2, 3}}}}};
    rec["tactics_push"] = rec["tactics_path_blockers"] = true;
    rec["tactics_deep_water"] = {{"tiles", {{3.0, 1.0}, {3.0, 2.0}}}, {"cue", "swim_splash"}};
    rec["tactics_chasms"] = {{"tiles", {{3.0, 3.0}, {3.0, 4.0}}}};
    rec["abilities"]["defs"]["strike"]["grid_push"] = 1;
    rec["abilities"]["defs"]["strike"]["do"] = json::array();
    rec["abilities"]["units"][0]["vals"]["flying"] = 1;
    rec["abilities"]["units"][2]["vals"]["shield"] = 60;
    rec["abilities"]["units"][3]["vals"]["heavy"] = 1;

    Game g;
    open(g, rng, rec, false);
    auto& w = g.abil->w;
    const int hero = w.find("hero"), mage = w.find("mage"), water = w.find("bramble"), chasm = w.find("mite");
    int plan_target = -1;
    std::string why;
    const int plan = Battle::plan(g, hero, plan_target, why);
    const auto commands = Battle::commands(g, hero);
    const bool bot_uses_hazard = plan >= 0 && commands[plan].id == "strike" && plan_target == water;
    g.rec["tactics_push"] = false;
    const int without_push = Battle::plan(g, hero, plan_target, why);
    const bool changes_plan = without_push >= 0 && commands[without_push].id != "strike";
    g.rec["tactics_push"] = true;

    const auto ground = Tactics::reach(g, water), heavy = Tactics::reach(g, chasm);
    const bool avoid_hazards = std::find(ground.begin(), ground.end(), 3 + 8) == ground.end() &&
                               std::find(heavy.begin(), heavy.end(), 3 + 3 * 8) == heavy.end();
    Battle::act(g, hero, {"STRIKE", "", "ability", "strike"}, water);
    const bool drowned = w.units[water].dead && Tactics::pos(g, water) == glm::ivec2(3, 1);
    Tactics::push_from(g, mage, chasm, 1);
    const bool fell = w.units[chasm].dead && Tactics::pos(g, chasm) == glm::ivec2(3, 3);

    g.tactics->at[hero] = {2, 2};
    g.tactics->at[mage] = {1, 2};
    Tactics::push_from(g, mage, hero, 1);
    const bool flew_over_water = !w.units[hero].dead && Tactics::pos(g, hero) == glm::ivec2(3, 2);
    g.tactics->at[hero] = {2, 4};
    g.tactics->at[mage] = {1, 4};
    Tactics::push_from(g, mage, hero, 1);
    const bool flew_over_chasm = !w.units[hero].dead && Tactics::pos(g, hero) == glm::ivec2(3, 4);

    w.units[mage].vals["heavy"] = 1;
    g.tactics->at[hero] = {1, 2};
    g.tactics->at[mage] = {2, 2};
    Tactics::push_from(g, hero, mage, 1);
    const bool heavy_survives = !w.units[mage].dead && Tactics::pos(g, mage) == glm::ivec2(3, 2);
    check(bot_uses_hazard && changes_plan && avoid_hazards && drowned && fell && flew_over_water && flew_over_chasm && heavy_survives,
          "tactical hazards: shields cannot prevent drowning, heavy units survive water but fall in chasms, and flying units survive both");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"move", 2},
                      {"at", {{"hero", {1, 1}}, {"mage", {1, 3}}, {"bramble", {3, 1}}, {"mite", {2, 3}}}}};
    rec["tactics_mountains"] = {{"tiles", {{2.0, 1.0}}}};
    rec["tactics_ice"] = {{"tiles", {{2.0, 3.0}}}};
    auto& shot = rec["abilities"]["defs"]["strike"];
    shot["grid_impact"] = true;
    shot["range"] = 4;
    shot["do"] = json::array({{{"damage", 1}}});
    shot["cost"] = {{"mp", 1}};
    auto& hero_stats = rec["abilities"]["units"][0]["vals"];
    hero_stats["mp"] = 4;
    hero_stats["speed"] = 30;
    hero_stats["ap"] = 4;
    Game g;
    open(g, rng, rec, false);
    auto& world = g.abil->w;
    const int hero = world.find("hero"), foe = world.find("bramble"), ice_unit = world.find("mite");
    const BattleCmd strike{"STRIKE", "", "ability", "strike"};
    const auto blocked_moves = Tactics::reach(g, hero);
    const bool blocked = !Tactics::can_hit(g, hero, foe, strike.id) &&
        std::find(blocked_moves.begin(), blocked_moves.end(), 2 + 8) == blocked_moves.end();
    const auto terrain = Tactics::terrain_targets(g, hero, strike);
    const bool can_aim = terrain.size() == 1 && Tactics::terrain_name(g, terrain.front()) == "MOUNTAIN @2,1";
    if (can_aim) Battle::act(g, hero, strike, terrain.front());
    const bool cracked = g.tactics->map[2 + 8] == 'm' && !Tactics::can_hit(g, hero, foe, strike.id);
    if (can_aim) Battle::act(g, hero, strike, terrain.front());
    const auto cleared_moves = Tactics::reach(g, hero);
    const bool cleared = g.tactics->map[2 + 8] == '.' && Tactics::can_hit(g, hero, foe, strike.id) &&
        std::find(cleared_moves.begin(), cleared_moves.end(), 2 + 8) != cleared_moves.end() &&
        hp(g, "bramble") == 26 && world.units[hero].v("mp") == 2;
    Battle::act(g, hero, strike, ice_unit);
    const bool ice_cracked = g.tactics->map[2 + 3 * 8] == 'i' && hp(g, "mite") == 11;
    Battle::act(g, hero, strike, ice_unit);
    check(blocked && can_aim && cracked && cleared && ice_cracked &&
              g.tactics->map[2 + 3 * 8] == '~' && world.units[ice_unit].dead,
          "tactical terrain: mountains block shots and movement until the second hit, and cracking occupied ice twice becomes water");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"move", 2},
                      {"at", {{"hero", {1, 1}}, {"mage", {1, 3}}, {"bramble", {2, 1}}, {"mite", {3, 3}}}}};
    rec["tactics_forest"] = {{"tiles", {{2, 1}}}};
    rec["tactics_sand"] = {{"tiles", {{2, 3}}}};
    rec["tactics_acid_pools"] = {{"tiles", {{2, 4}}}};
    rec["tactics_deep_water"] = {{"tiles", {{2, 5}}}};
    rec["tactics_fire_status"] = {{"damage", 1}, {"turns", 3}};
    rec["tactics_acid_status"] = {{"factor", 2}};
    rec["tactics_smoke_status"] = rec["tactics_repair"] = true;
    rec["abilities"]["units"][0]["vals"]["speed"] = 30;
    rec["abilities"]["units"][1]["vals"]["heavy"] = 1;
    rec["abilities"]["units"][1]["piles"]["skills"].push_back("repair");
    rec["abilities"]["defs"]["repair"] = {{"name", "REPAIR"}, {"aim", "none"}, {"grid_repair", true},
                                           {"do", json::array({{{"heal", 1}}})}};
    auto& strike_def = rec["abilities"]["defs"]["strike"];
    strike_def["grid_impact"] = true;
    strike_def["grid_flame"] = true;
    strike_def["range"] = 4;
    strike_def["do"] = json::array({{{"damage", 1}}});
    Game g;
    open(g, rng, rec, false);
    auto& world = g.abil->w;
    const int hero = world.find("hero"), mage = world.find("mage"), foe = world.find("bramble"), mite = world.find("mite");
    const BattleCmd strike{"STRIKE", "", "ability", "strike"}, repair{"REPAIR", "", "ability", "repair"};
    Battle::act(g, hero, strike, foe);
    Abl::turn_start(world, foe);
    const bool fire = g.tactics->map[2 + 8] == 'f' && Abl::stacks(world.units[foe], "grid_burn") == 1 && hp(g, "bramble") == 24;
    const auto available = Tactics::terrain_targets(g, hero, strike);
    const int open_floor = -2 - (1 + 2 * 8), sand = -2 - (2 + 3 * 8);
    const bool flame_floor = std::find(available.begin(), available.end(), open_floor) != available.end();
    if (flame_floor) Battle::act(g, hero, strike, open_floor);
    Battle::act(g, hero, strike, sand);
    Tactics::move(g, mage, 2 + 3 * 8);
    world.units[mage].vals["hp"] = 17;
    Battle::act(g, mage, repair, -1);
    const bool smoke = g.tactics->map[2 + 3 * 8] == 's' && g.tactics->map[1 + 2 * 8] == 'f' &&
                        !Tactics::can_use_ability(g, mage, "spark") && hp(g, "mage") == 17;
    Tactics::move(g, mage, 2 + 4 * 8);
    Abl::use(world, mite, "nip", mage);
    Abl::resolve(world);
    const bool acid = Abl::stacks(world.units[mage], "grid_acid") == 1 && hp(g, "mage") == 11;
    Battle::act(g, mage, repair, -1);
    const bool repaired = hp(g, "mage") == 12 && !Abl::stacks(world.units[mage], "grid_acid");
    Tactics::move(g, mage, 1 + 4 * 8);
    Tactics::move(g, mage, 2 + 4 * 8);
    const bool reapplied = Abl::stacks(world.units[mage], "grid_acid") == 1;
    Tactics::move(g, mage, 2 + 5 * 8);
    check(fire && flame_floor && smoke && acid && repaired && reapplied && !Abl::stacks(world.units[mage], "grid_acid"),
          "tactical statuses: flames ignite terrain and burn each turn, smoke blocks attacks and repairs, and acid doubles weapon damage until repaired or washed");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"overview", true},
                      {"at", {{"hero", {1, 2}}, {"bramble", {2, 2}}, {"mage", {1, 4}}, {"mite", {4, 4}}}}};
    rec["tactics_hit_shields"] = rec["tactics_freeze_status"] = rec["tactics_web_status"] =
        rec["tactics_push"] = rec["tactics_health_pips"] = true;
    rec["tactics_weapon_damage"] = {{"min", 1}, {"max", 5}};
    auto& hero_stats = rec["abilities"]["units"][0]["vals"];
    hero_stats["speed"] = 30;
    hero_stats["ap"] = 3;
    auto& defs = rec["abilities"]["defs"];
    defs["strike"]["do"] = json::array({{{"damage", 12}}});
    defs["ward"] = {{"aim", "none"}, {"do", json::array({{{"apply", "grid_hit_shield"}, {"to", "self"}}})}};
    defs["freeze"] = {{"do", json::array({{{"apply", "grid_frozen"}}})}};
    defs["web"] = {{"do", json::array({{{"apply", "grid_web"}}})}};

    Game g;
    open(g, rng, rec, false);
    auto& w = g.abil->w;
    const int hero = w.find("hero"), enemy = w.find("bramble"), mage = w.find("mage");
    const auto use = [&](int from, const char* ability, int target) {
      Abl::use(w, from, ability, target);
      Abl::resolve(w);
    };
    const BattleCmd strike{"STRIKE", "", "ability", "strike"};
    use(enemy, "ward", -1);
    Battle::act(g, hero, strike, enemy);
    const bool shield = hp(g, "bramble") == 26 && !Abl::stacks(w.units[enemy], "grid_hit_shield");
    Battle::act(g, hero, strike, enemy);
    const bool damage = hp(g, "bramble") == 21;
    use(mage, "freeze", enemy);
    const bool frozen = Tactics::reach(g, enemy).empty() && !Tactics::can_use_ability(g, enemy, "lash") &&
                        !w.units[enemy].fx.can_act();
    w.defs["strike"]["grid_push"] = 1;
    Battle::act(g, hero, strike, enemy);
    const bool thawed = hp(g, "bramble") == 21 && w.units[enemy].fx.can_act() &&
                       Tactics::pos(g, enemy) == glm::ivec2(2, 2);

    use(enemy, "web", hero);
    const bool webbed = Tactics::reach(g, hero).empty() && Tactics::can_use_ability(g, hero, "strike");
    Tactics::push_from(g, enemy, hero, 1);
    const bool pushed_free = Tactics::pos(g, hero) == glm::ivec2(0, 2) && !Tactics::reach(g, hero).empty();
    use(enemy, "web", hero);
    const bool held_again = Tactics::reach(g, hero).empty();
    Abl::push(w, json::array({{{"change", "hp"}, {"op", "set"}, {"n", 0}, {"to", "chosen"}}}), -1, enemy);
    Abl::resolve(w);
    const bool defeated_source = w.units[enemy].dead && !Tactics::reach(g, hero).empty() &&
                                 !Abl::stacks(w.units[hero], "grid_web");

    std::vector<uint8_t> with_pips(320 * 180 * 4), without_pips(with_pips.size());
    UiCanvas on{g, with_pips.data(), 320, 180, glm::vec2(-1)}, off{g, without_pips.data(), 320, 180, glm::vec2(-1)};
    Tactics::draw(g, on);
    g.rec["tactics_health_pips"] = false;
    Tactics::draw(g, off);
    check(shield && damage && frozen && thawed && webbed && pushed_free && held_again && defeated_source && with_pips != without_pips,
          "tactical defenses: shields absorb one hit, ice prevents actions and breaks without damage or push, and webs release on push or source defeat");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"overview", true},
                      {"at", {{"hero", {1, 1}}, {"mage", {0, 7}}, {"mite", {5, 4}}, {"bramble", {6, 6}}}}};
    rec["tactics_enemy_phase"] = rec["tactics_enemy_intents"] = true;
    rec["tactics_round_limit"] = {{"rounds", 1}};
    rec["tactics_building_defense"] = {{"chance", 1}};
    rec["tactics_buildings"] = {{"tiles", json::array({{{"at", {4, 4}}, {"hp", 2}, {"population", 650}}})}};
    rec["tactics_civilians"] = {{"mission_cap", 500}};
    rec["tactics_mission_objectives"] = {{"stages", json::array({
        {{"main", {{"kind", "survive"}, {"text", "HOLD THE GRID"}}},
         {"bonus", json::array({{{"kind", "protect"}, {"at", {4, 4}}, {"text", "PROTECT STATION"}},
                                {{"kind", "limit_hits"}, {"limit", 0}, {"text", "AVOID BUILDING HITS"}},
                                {{"kind", "survive"}, {"text", "UNUSED THIRD BONUS"}}})}},
        {{"main", {{"kind", "survive"}, {"text", "DEFEND SECOND STATION"}}}},
    })}};
    rec["tactics_power_grid"] = {{"start", 2}, {"max", 7}, {"missions", json::array({
        {{"at", {{"hero", {2, 1}}}}, {"buildings", json::array({{{"at", {3, 1}}, {"hp", 1}}})}},
    })}};
    rec["abilities"]["defs"]["strike"]["grid_impact"] = rec["abilities"]["defs"]["nip"]["grid_impact"] = true;
    Game g;
    open(g, rng, rec, false);
    const int mite = g.abil->w.find("mite");
    const auto tile = glm::ivec2(4, 4);
    const auto& intents = g.tactics->intents;
    const bool warned = std::any_of(intents.begin(), intents.end(), [&](const auto& intent) {
      return intent.enemy == mite && Tactics::intended_tile(g, intent) == tile;
    });
    const int building = -2 - (4 + 4 * 8);
    Battle::act(g, mite, {"NIP", "", "ability", "nip"}, building);
    const bool resisted = Ui::value(g, "grid_charge") == 2 && g.tactics->building_hp[4 + 4 * 8] == 2;
    g.rec["tactics_building_defense"]["chance"] = 0;
    g.battle->acts = 1;
    Tactics::execute_enemy_intent(g, mite);
    const bool drained = Ui::value(g, "grid_charge") == 1 && g.tactics->building_hp[4 + 4 * 8] == 1;
    for (int i = 0; i < 8 && g.battle->phase == "turn"; ++i) {
      g.battle->acts = 0;
      Battle::tick(g, DT);
    }
    const bool offered = g.battle->won && top(g) == "MISSION COMPLETE";
    const std::string result = offered ? g.ui->panels.back().text : "";
    const bool bonuses = result.find("[+] BONUS PROTECT STATION") != std::string::npos &&
                         result.find("[-] BONUS AVOID BUILDING HITS") != std::string::npos &&
                         result.find("UNUSED THIRD BONUS") == std::string::npos &&
                         Ui::value(g, "mission_bonus_completed") == 1;
    const bool credited = Ui::value(g, "civilians_saved") == 500 && Ui::value(g, "mission_civilians") == 500 &&
                          Tactics::settle_mission(g, true) && Ui::value(g, "civilians_saved") == 500;
    if (offered) {
      const auto pick = g.ui->panels.back().pick;
      pick(g, 0);
    }
    const int hero = g.abil->w.find("hero");
    const bool carried = Ui::value(g, "grid_mission") == 1 && Ui::value(g, "grid_charge") == 1 &&
                         g.tactics->building_hp[3 + 8] == 1 && Tactics::pos(g, hero) == glm::ivec2(2, 1);
    Battle::act(g, hero, {"STRIKE", "", "ability", "strike"}, -2 - (3 + 8));
    Battle::tick(g, DT);
    check(warned && resisted && drained && offered && carried && Tactics::power_grid_lost(g) &&
              g.battle->phase == "over" && !g.battle->won && hp(g, "hero") == 30,
          "tactical power grid: a warned enemy targets a building, resistance preserves charge, and charge carries into the next mission and can end the run");
    check(bonuses && credited && Ui::value(g, "civilians_saved") == 500 && Ui::value(g, "mission_civilians") == 0 &&
              Ui::value(g, "mission_bonus_completed") == 0,
          "tactical mission results: cap rescued civilians, credit once, show only two bonus results, and retain the total after a failed mission");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}};
    rec["tactics_round_limit"] = {{"rounds", 1}};
    rec["tactics_mission_objectives"] = {{"main", {{"kind", "defeat"}, {"count", 1}, {"text", "DEFEAT ONE FOE"}}}};
    Game g;
    open(g, rng, rec, false);
    for (int i = 0; i < 8 && g.battle->phase == "turn"; ++i) {
      g.battle->acts = 0;
      Battle::tick(g, DT);
    }
    check(g.battle->phase == "over" && !g.battle->won && Tactics::mission_status(g).find("[-] DEFEAT ONE FOE 0/1") != std::string::npos,
          "tactical mission objectives: an unmet mandatory objective prevents victory when the round limit expires");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}};
    rec["tactics_round_limit"] = {{"rounds", 1}};
    rec["tactics_power_grid"] = {{"start", 2}, {"max", 7}, {"missions", json::array({json::object(), json::object()})}};
    rec["tactics_mission_objectives"] = {{"main", {{"kind", "survive"}}},
        {"bonus", json::array({{{"kind", "survive"}}})}};
    rec["tactics_reputation"] = {{"main", 1}, {"bonus", 1}, {"island_ends", {1}}};
    rec["tactics_reputation_expires"] = true;
    rec["abilities"]["defs"]["lance"] = {{"do", json::array({{{"damage", 2}}})}};
    rec["tactics_weapon_slots"] = {{"slots", 2}, {"units", {{"hero", 1}}}};
    rec["tactics_island_shop"] = {{"stock", {
        {"core", {{"kind", "core"}, {"price", 1}}},
        {"grid", {{"kind", "grid"}, {"price", 1}}},
        {"overflow", {{"kind", "weapon"}, {"price", 1}, {"unit", "hero"}, {"ability", "lance"}}},
        {"weapon", {{"kind", "weapon"}, {"price", 1}, {"unit", "hero"}, {"ability", "lance"}, {"replace", "strike"}}},
    }}};
    Game g;
    open(g, rng, rec, false);
    const auto end_mission = [&] {
      for (int i = 0; i < 8 && g.battle->phase == "turn"; ++i) {
        g.battle->acts = 0;
        Battle::tick(g, DT);
      }
    };
    const auto pick = [&](int option) {
      if (g.ui->panels.empty() || !g.ui->panels.back().pick) return;
      const auto action = g.ui->panels.back().pick;
      action(g, option);
    };
    end_mission();
    const bool earned_inside_island = Ui::value(g, "reputation") == 2 && top(g) == "MISSION COMPLETE" &&
                                      !Tactics::island_shop_available(g);
    pick(0);
    const bool kept_inside_island = Ui::value(g, "reputation") == 2 && Ui::value(g, "grid_mission") == 1;
    end_mission();
    const bool secured = Ui::value(g, "reputation") == 4 && top(g) == "ISLAND SECURED";
    pick(0);
    const bool opened = top(g) == "ISLAND SHOP";
    const bool capacity = opened && g.ui->panels.back().items.size() == 5 &&
                          !g.ui->panels.back().items[2].on && g.ui->panels.back().items[3].on;
    if (opened) {
      pick(0);
      pick(1);
      pick(2); // a full slot cannot accept another weapon
      pick(3); // an explicit replacement fits
      pick(3); // the replacement is unavailable after purchase
      pick(4);
    }
    const bool purchased = Ui::value(g, "reputation") == 1 && Ui::value(g, "grid_charge") == 3 &&
                           Ui::value(g, "grid_cores") == 1 && Ui::value(g, "grid_weapon_weapon") == 1;
    if (top(g) == "ISLAND SECURED") pick(1);
    const int hero = g.abil->w.find("hero");
    const auto& skills = g.abil->w.units[hero].piles["skills"];
    const bool carried = Ui::value(g, "reputation") == 0 && Ui::value(g, "grid_mission") == 2 &&
                         Ui::value(g, "grid_charge") == 3 && Ui::value(g, "grid_cores") == 1 &&
                         std::count(skills.begin(), skills.end(), "lance") == 1 &&
                         std::count(skills.begin(), skills.end(), "guard") == 1 &&
                         std::find(skills.begin(), skills.end(), "strike") == skills.end();
    check(earned_inside_island && kept_inside_island && secured && opened && capacity && purchased && carried,
          "tactical island shop: goals earn reputation, purchases unlock at the island boundary, and only unspent reputation expires");
    g.free_all();
  }
  for (const bool restore_health : {true, false}) {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"move", 3}};
    rec["tactics_round_limit"] = {{"rounds", 1}};
    rec["tactics_power_grid"] = {{"start", 2}, {"max", 7}, {"missions", json::array({json::object()})}};
    rec["tactics_repair_between"] = restore_health;
    rec["tactics_reactor"] = {{"start_cores", 3}, {"upgrades", {
        {"hull", {{"kind", "health"}, {"unit", "hero"}, {"amount", 1}, {"cost", 1}}},
        {"move", {{"kind", "move"}, {"unit", "hero"}, {"amount", 1}, {"cost", 1}}},
    }}};
    rec["tactics_weapon_upgrades"] = {{"upgrades", {
        {"strike", {{"kind", "weapon"}, {"unit", "hero"}, {"ability", "strike"}, {"replacement", "striker"}, {"cost", 1}}},
    }}};
    rec["abilities"]["defs"]["striker"] = {{"do", json::array({{{"damage", 4}}})}};
    Game g;
    open(g, rng, rec, false);
    const auto pick = [&](int option) {
      if (g.ui->panels.empty() || !g.ui->panels.back().pick) return;
      const auto action = g.ui->panels.back().pick;
      action(g, option);
    };
    int hero = g.abil->w.find("hero");
    g.abil->w.units[hero].vals["hp"] = 12;
    const bool restricted = !Tactics::reactor_available(g);
    for (int i = 0; i < 8 && g.battle->phase == "turn"; ++i) {
      g.battle->acts = 0;
      Battle::tick(g, DT);
    }
    pick(0);
    const bool opened = top(g) == "REACTOR UPGRADES";
    if (opened) {
      pick(0);
      pick(1);
      pick(2);
      pick(2); // cannot buy the same replacement twice
      pick(3);
    }
    const bool spent = Ui::value(g, "grid_cores") == 0 && g.abil->w.units[hero].v("grid_power") == 3;
    if (top(g) == "MISSION COMPLETE") pick(1);
    hero = g.abil->w.find("hero");
    const auto& unit = g.abil->w.units[hero];
    const auto& skills = unit.piles.at("skills");
    check(restricted && opened && spent && g.battle->phase == "turn" && Ui::value(g, "grid_mission") == 1 &&
              unit.v("max_hp") == 31 && unit.v("hp") == (restore_health ? 31 : 13) &&
              unit.v("grid_power") == 3 && unit.v("move") == 4 &&
              std::count(skills.begin(), skills.end(), "striker") == 1 &&
              std::find(skills.begin(), skills.end(), "strike") == skills.end(),
          restore_health ? "tactical reactor: cores upgrade health, movement and weapons across full mission repairs"
                         : "tactical reactor: disabling between-mission repairs preserves existing injuries after upgrades");
    g.free_all();
  }
  for (const bool deterministic : {true, false}) {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"overview", true}};
    rec["tactics_armour"] = {{"reduction", 1}};
    rec["tactics_certain_attacks"] = deterministic;
    rec["abilities"]["units"][2]["vals"]["armoured"] = 1;
    rec["abilities"]["defs"]["strike"]["do"] = json::array({
        {{"damage", 3}, {"to", "random"}}, {{"damage", 1}, {"to", "random"}},
    });
    Game g;
    open(g, rng, rec, false);
    auto& world = g.abil->w;
    const int hero = world.find("hero"), bramble = world.find("bramble"), mite = world.find("mite");
    const auto saved_rng = world.rng;
    Abl::use(world, hero, "strike", bramble);
    Abl::resolve(world);
    const bool armour_and_aim = world.rng == saved_rng && hp(g, "bramble") == 24 && hp(g, "mite") == 12;
    if (deterministic) {
      Abl::use(world, hero, "strike", mite);
      Abl::resolve(world);
    }
    check(deterministic ? armour_and_aim && hp(g, "mite") == 8 : world.rng != saved_rng,
          deterministic ? "tactical hits: fixed targeting follows the chosen unit and armour reduces each separate hit by one"
                        : "tactical hits: disabling fixed targeting preserves the seeded random selector");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"move", 3},
                      {"at", {{"hero", {2, 4}}, {"mage", {1, 3}}, {"bramble", {2, 3}}, {"mite", {3, 4}}}}};
    rec["tactics_chasms"] = {{"tiles", {{4, 4}}}};
    rec["tactics_repair_between"] = false;
    rec["tactics_power_grid"] = {{"start", 2}, {"max", 7}, {"missions", json::array({json::object()})}};
    rec["tactics_pilots"] = {{"crew", {
        {"hero", {{"name", "ASH"}, {"passive", {{"health", 1}}}, {"levels", json::array({
            {{"xp", 1}, {"skill", {{"move", 1}}}}, {{"xp", 2}, {"skill", {{"armour", 1}}}},
        })}}},
        {"mage", {{"name", "RILL"}, {"passive", {{"health", 2}}}}},
    }}};
    rec["tactics_pilot_xp"] = {{"per_kill", 1}};
    rec["tactics_unit_disabled"] = {{"pilot_loss", 1}};
    rec["abilities"]["units"][0]["vals"]["speed"] = 30;
    Game g;
    open(g, rng, rec, false);
    auto& w = g.abil->w;
    const int hero = w.find("hero"), mage = w.find("mage"), bramble = w.find("bramble"), mite = w.find("mite");
    const bool passive = w.units[hero].v("max_hp") == 31 && w.units[mage].v("max_hp") == 20 &&
                         Tactics::where(g, hero).find("ASH XP 0") != std::string::npos;
    Abl::push(w, json::array({{{"change", "hp"}, {"op", "set"}, {"n", 0}, {"to", "chosen"}}}), -1, mage);
    Abl::resolve(w);
    const bool disabled = w.units[mage].dead && Ui::value(g, "grid_pilot_lost_mage") == 1;
    w.units[bramble].vals["hp"] = 1;
    Battle::act(g, hero, {"STRIKE", "", "ability", "strike"}, bramble);
    const bool first = Ui::value(g, "grid_pilot_xp_hero") == 1 && w.units[hero].v("move") == 4;
    Tactics::push_from(g, hero, mite, 1);
    const bool second = w.units[mite].dead && Ui::value(g, "grid_pilot_xp_hero") == 2 &&
                        w.units[hero].fx.get("armour_flat") == 1;
    Battle::tick(g, DT);
    if (top(g) == "MISSION COMPLETE") {
      const auto pick = g.ui->panels.back().pick;
      pick(g, 0);
    }
    const auto& next = g.abil->w;
    const auto& survivor = next.units[next.find("hero")];
    const auto& recovered = next.units[next.find("mage")];
    check(passive && disabled && first && second && Ui::value(g, "grid_mission") == 1 &&
              Ui::value(g, "grid_pilot_xp_hero") == 2 && survivor.v("move") == 4 &&
              survivor.fx.get("armour_flat") == 1 && !recovered.dead && recovered.v("hp") == 18 &&
              Tactics::where(g, next.find("mage")).find("RILL") == std::string::npos,
          "tactical pilots: direct and push kills award XP, skills carry between missions, and a disabled chassis returns without its lost pilot");
    g.free_all();
  }
  for (const bool carry : {true, false}) {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"move", 3}};
    rec["tactics_power_grid"] = {{"start", 5}, {"max", 7}};
    rec["tactics_pilot_carry"] = true;
    rec["tactics_pilot_xp"] = {{"per_kill", 1}};
    rec["tactics_pilots"] = {{"crew", {
        {"hero", {{"name", "ASH"}, {"levels", json::array({{{"xp", 2}, {"skill", {{"move", 1}}}}})}}},
        {"mage", {{"name", "RILL"}}},
        {"guide", {{"name", "TAL"}}},
    }}};
    rec["abilities"]["units"].push_back({{"id", "guide"}, {"side", 0}, {"vals", {{"hp", 3}}}});
    Game g;
    open(g, rng, rec, false);
    Ui::set(g, "grid_pilot_xp_hero", 2);
    Ui::set(g, "grid_pilot_xp_mage", 4);
    Ui::set(g, "grid_pilot_xp_guide", 9);
    Ui::set(g, "grid_pilot_lost_guide", 1);
    Ui::set(g, "reputation", 8);
    Ui::set(g, "grid_cores", 3);
    Ui::set(g, "civilians_saved", 112);
    Ui::set(g, "grid_mission", 2);
    Ui::set(g, "grid_charge", 0);
    Battle::tick(g, DT);
    const bool loss_screen = g.battle->phase == "over" && top(g) == "RUN LOST";
    bool candidates = false;
    if (loss_screen) {
      const auto panel = g.ui->panels.back();
      std::string why;
      candidates = panel.items.size() == 3 && panel.items[0].text == "CARRY ASH" &&
                   panel.items[1].text == "CARRY RILL" && panel.items[2].text == "START FRESH" && panel.bot(g, why) == 1;
      if (candidates) panel.pick(g, carry ? 0 : 2);
    }
    const auto& hero = g.abil->w.units[g.abil->w.find("hero")];
    check(loss_screen && candidates && g.battle->phase == "turn" && g.battle->round == 1 &&
              Ui::value(g, "grid_charge") == 5 && Ui::value(g, "grid_mission") == 0 &&
              Ui::value(g, "reputation") == 0 && Ui::value(g, "grid_cores") == 0 && Ui::value(g, "civilians_saved") == 0 &&
              Ui::value(g, "grid_pilot_xp_mage") == 0 && Ui::value(g, "grid_pilot_xp_guide") == 0 &&
              Ui::value(g, "grid_pilot_lost_guide") == 0 && Ui::value(g, "grid_pilot_xp_hero") == (carry ? 2 : 0) &&
              hero.v("move") == (carry ? 4 : 0),
          carry ? "tactical pilot carry: one selected pilot retains XP and starts the next run with its unlocked skill"
                : "tactical pilot carry: starting fresh resets every pilot and excludes lost pilots from the carry choices");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"at", {{"hero", {1, 1}}, {"mage", {1, 3}},
                    {"mite", {4, 1}}, {"bramble", {5, 5}}}}};
    rec["tactics_player_phase"] = rec["tactics_end_phase_confirm"] = rec["tactics_move_then_act"] = true;
    Game g;
    open(g, rng, rec, false);
    const int hero = g.abil->w.find("hero"), mage = g.abil->w.find("mage"), mite = g.abil->w.find("mite");
    const auto choose = [&](const std::string& text) {
      if (g.ui->panels.empty()) return false;
      const auto panel = g.ui->panels.back();
      for (int i = 0; i < (int)panel.items.size(); ++i) {
        if (panel.items[i].text == text && panel.items[i].on) {
          panel.pick(g, i);
          Battle::tick(g, DT);
          Battle::tick(g, DT);
          return true;
        }
      }
      return false;
    };
    const bool phase = top(g) == "PLAYER PHASE" && Battle::unit(g) == -1 && order(g) == "mage hero mite bramble";
    const bool slow_first = choose("HERO") && Battle::unit(g) == hero && choose("MOVE");
    if (slow_first && !g.ui->panels.empty()) {
      const auto pick = g.ui->panels.back().pick;
      pick(g, 2 + 8);
      Battle::tick(g, DT);
    }
    const bool moved = Tactics::pos(g, hero) == glm::ivec2(2, 1) && g.battle->acts == 1;
    const bool switched = choose("CHOOSE UNIT") && choose("MAGE") && Battle::unit(g) == mage &&
                          !Tactics::reach(g, mage).empty() && choose("PASS UNIT");
    const bool returned = choose("HERO") && Battle::unit(g) == hero && g.battle->acts == 1 &&
                          Tactics::reach(g, hero).empty() && choose("CHOOSE UNIT");
    const bool pending = choose("END PLAYER PHASE") && top(g) == "END PLAYER PHASE?" && Battle::unit(g) == -1;
    const bool canceled = choose("CONTINUE PLAYING") && top(g) == "PLAYER PHASE" && Battle::unit(g) == -1;
    const bool confirmed = choose("END PLAYER PHASE") && choose("END PHASE") && Battle::unit(g) == mite &&
                           !g.battle->player_phase && g.battle->round == 1;
    check(phase && slow_first && moved && switched && returned && pending && canceled && confirmed,
          "tactical player phase: switch allies out of speed order, retain movement and actions, and defer enemy turns until confirmation");
    g.free_all();
  }
  {
    auto rec = demo(tmpl);
    rec["tactics"] = {{"size", {8, 8}}, {"at", {{"hero", {1, 2}}, {"mage", {1, 3}},
                    {"bramble", {2, 1}}, {"mite", {5, 5}}}}};
    rec["tactics_player_phase"] = rec["tactics_move_then_act"] = rec["tactics_undo_move"] = true;
    rec["tactics_reset_player_phase"] = {{"uses", 1}};
    rec["tactics_acid_pools"] = {{"tiles", {{2, 2}}}};
    rec["tactics_acid_status"] = {{"factor", 2}};
    rec["tactics_pilot_xp"] = {{"per_kill", 1}};
    rec["tactics_pilots"] = {{"crew", {{"hero", {{"name", "ASH"}}}}}};
    rec["abilities"]["units"][2]["vals"]["hp"] = 1;
    Game g;
    open(g, rng, rec, false);
    int defeated = 0, acid_events = 0;
    g.happened = [&](const std::string& event, const std::string&) {
      defeated += event == "defeated";
      acid_events += event == "grid_acid_applied";
    };
    const int hero = g.abil->w.find("hero"), foe = g.abil->w.find("bramble");
    const auto choose = [&](const std::string& text) {
      if (g.ui->panels.empty()) return false;
      const auto panel = g.ui->panels.back();
      for (int i = 0; i < (int)panel.items.size(); ++i) {
        if (panel.items[i].text != text || !panel.items[i].on || !panel.pick) continue;
        panel.pick(g, i);
        Battle::tick(g, DT);
        Battle::tick(g, DT);
        return true;
      }
      return false;
    };
    const auto move_hero = [&] {
      Battle::act(g, hero, {"MOVE", "", "move", "18"}, -1);
      Battle::close(g);
      Battle::tick(g, DT);
    };
    const auto attack = [&] {
      Battle::act(g, hero, {"STRIKE", "", "ability", "strike"}, foe);
      Battle::close(g);
      Battle::tick(g, DT);
      Battle::tick(g, DT);
    };
    const auto random = g.abil->w.rng;
    const bool picked = choose("HERO");
    move_hero();
    const bool moved = Tactics::pos(g, hero) == glm::ivec2(2, 2) && Ui::value(g, "cells_moved") == 1 &&
                       Abl::stacks(g.abil->w.units[hero], "grid_acid") == 1 && acid_events == 0;
    const bool undone = choose("UNDO MOVE") && Tactics::pos(g, hero) == glm::ivec2(1, 2) &&
                        Ui::value(g, "cells_moved") == 0 && g.battle->acts == 2 &&
                        !Abl::stacks(g.abil->w.units[hero], "grid_acid");
    move_hero();
    attack();
    const bool provisional = g.abil->w.units[foe].dead && Ui::value(g, "grid_pilot_xp_hero") == 1 &&
                             defeated == 0 && acid_events == 0 && top(g) == "PLAYER PHASE";
    g.abil->w.rng = 991;
    g.set_flag("reverted");
    const bool reset = choose("RESET PLAYER PHASE") && g.battle->resets_left == 0 &&
                       Tactics::pos(g, hero) == glm::ivec2(1, 2) && !g.abil->w.units[foe].dead &&
                       g.abil->w.rng == random && !g.flag("reverted") && Ui::value(g, "grid_pilot_xp_hero") == 0 &&
                       !choose("RESET PLAYER PHASE");
    const bool repicked = choose("HERO");
    move_hero();
    attack();
    const bool committed = g.abil->w.units[foe].dead && Ui::value(g, "grid_pilot_xp_hero") == 1 &&
                           defeated == 1 && acid_events == 1;
    check(picked && moved && undone && provisional && reset && repicked && committed,
          "tactical undo and reset: restore move effects and actions, rewind defeats and XP once, and publish only committed action events");
    g.free_all();
  }
  { // speed order, the AI side after its pace, the player's command and target panels
    Game g;
    open(g, rng, demo(tmpl), false);
    bool on = g.battle && g.battle->phase == "turn" && g.battle->round == 1 && order(g) == "mite mage hero bramble" && Battle::unit(g) == g.abil->w.find("mite");
    double h0 = hp(g, "hero") + hp(g, "mage");
    steps(g, 40); // the mite's pace (0.5 s)
    bool ai_acted = hp(g, "hero") + hp(g, "mage") == h0 - 3 && Battle::unit(g) == g.abil->w.find("mage");
    steps(g, 2);
    bool menu = top(g) == "MAGE'S TURN" && g.ui->panels.back().items.size() == 2 && g.ui->panels.back().items[0].text == "SPARK" && g.ui->panels.back().items[0].right == "3 MP" &&
                g.ui->panels.back().text.find("ROUND 1") == 0 && g.ui->panels.back().text.find("MITE: NIP") != std::string::npos;
    g.ui->panels.back().pick(g, 0); // SPARK
    bool target = top(g) == "TARGET" && g.ui->panels.back().items.size() == 3 && g.ui->panels.back().items[1].text == "MITE";
    g.ui->panels.back().pick(g, 1); // on the mite
    steps(g, 2);
    bool hit = hp(g, "mite") == 2 && g.abil->w.units[g.abil->w.find("mage")].v("mp") == 6 && Battle::unit(g) == g.abil->w.find("hero") && top(g) == "HERO'S TURN";
    check(on && ai_acted && menu && target && hit,
          fmt("battle: turns go fastest first (%s), the AI side acts after its pace, the player picks SPARK (3 MP) then the mite: 10 damage, mp paid, the hero is next (%d %d %d %d %d)",
              order(g).c_str(), on, ai_acted, menu, target, hit));
    g.ui->panels.back().pick(g, 1); // GUARD: aimed at nobody, no target list
    steps(g, 2);
    check(g.abil->w.units[g.abil->w.find("hero")].v("shield") == 6 && Battle::unit(g) == g.abil->w.find("bramble"), "battle: a command aimed at nobody (GUARD) runs at once and the turn passes");
    g.free_all();
  }
  { // the auto-player wins a battle for a "/vars/battles_won" goal and says what it simulated; the results panel
    std::filesystem::remove(user_file("achievements.json"));
    Game a;
    json r = demo(tmpl);
    r["achievements"] = {{{"id", "victor"}, {"name", "Victor"}, {"at", "/vars/battles_won"}, {"n", 1}, {"plan", "win a battle"}}};
    open(a, rng, r, true);
    std::string plans = auto_battle(a, 60 * 120);
    bool results = a.battle->phase == "over" && a.battle->won && top(a) == "VICTORY";
    steps(a, 90); // the goal is earned on the next second; the auto-player presses OK
    bool won = results && Ui::value(a, "battles_won") == 1 && a.ach && a.ach->earned.contains("victor");
    bool said = plans.find("Goal: Victor") != std::string::npos && plans.find("Plan: use ") != std::string::npos && plans.find("simulated") != std::string::npos;
    check(won && said, fmt("battle: the auto-player wins (rounds %d) and earns the battles_won goal; its plan names the command it simulated (%d %d): %s", a.battle->round, won, said,
                           plans.substr(0, 200).c_str()));
    check(a.battle->phase == "idle" && a.ui->panels.empty(), "battle: OK on the results closes the battle screen");
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // a lost battle: DEFEAT, the lose actions; screen mode ends on the game-over screen and PLAY AGAIN fights again
    Game l;
    json u = party_units();
    u[0]["vals"]["hp"] = 1, u[1]["vals"]["hp"] = 1;
    json r = demo(tmpl, {{"ui", {{"screen", true}, {"end", {"battles_lost"}}}}});
    r["abilities"]["units"] = u, r["battle"]["lose"] = "add sorrow 1";
    open(l, rng, r, true);
    auto_battle(l, 60 * 60);
    bool lost = !l.battle->won && top(l) == "DEFEAT" && Ui::value(l, "battles_lost") == 1 && Ui::value(l, "sorrow") == 1 && l.ui->panels.back().items[0].text == "PLAY AGAIN";
    l.ui->panels.back().pick(l, 0);
    bool again = l.battle->phase == "turn" && l.battle->round == 1 && hp(l, "bramble") == 26 && hp(l, "mite") == 12;
    check(lost && again, fmt("battle: a lost battle shows DEFEAT with the lose actions; in screen mode PLAY AGAIN fights again from the record's units (%d %d)", lost, again));
    l.free_all();
  }
  { // without "battle" nothing changes
    Game n;
    json r = demo(tmpl);
    r.erase("battle");
    open(n, rng, r, false);
    check(!n.battle && n.abil && (!n.ui || n.ui->panels.empty()), "battle: a record without \"battle\" has no battle");
    n.free_all();
  }
}

// ---------- card_deck_engine (cards.cpp) ----------
namespace {
json card_rec(const json& tmpl) {
  json r = demo(tmpl);
  r["abilities"] = json::parse(R"({"seed": 3, "units": [{"id": "hero", "side": 0, "vals": {"hp": 30, "speed": 5}}, {"id": "bramble", "side": 1, "vals": {"hp": 40, "speed": 4}, "piles": {"skills": ["lash"]}}],
    "defs": {"slash": {"name": "SLASH", "cost": {"energy": 1}, "do": [{"damage": 6}]}, "block": {"name": "BLOCK", "aim": "none", "cost": {"energy": 1}, "do": [{"shield": 5}]},
             "surge": {"name": "SURGE", "cost": {"energy": 2}, "exhaust": true, "do": [{"damage": 14}]}, "focus": {"name": "FOCUS", "aim": "none", "cost": {"energy": 0}, "do": [{"draw": 2}]},
             "lash": {"name": "LASH", "do": [{"damage": 5}]}}})");
  r["cards"] = json::parse(R"({"deck": ["slash", "slash", "slash", "slash", "block", "block", "surge", "focus"], "hand": 5, "energy": 3})");
  return r;
}
size_t pile(Game& g, const char* p) { return g.abil->w.units[0].piles[p].size(); }
} // namespace

void cards_checks(const json& tmpl) {
  GodotRng rng(7);
  { // seeded shuffles: one seed one order, another seed another, nothing lost
    AbWorld a, b, c;
    Abl::load(a, {{"seed", 5}}), Abl::load(b, {{"seed", 5}}), Abl::load(c, {{"seed", 6}});
    std::vector<std::string> p, q, r, s;
    for (int i = 0; i < 10; i++) p.push_back(std::to_string(i));
    q = r = s = p;
    Cards::shuffle(a, q), Cards::shuffle(b, r), Cards::shuffle(c, s);
    std::vector<std::string> sorted = s;
    std::sort(sorted.begin(), sorted.end());
    check(q == r && q != s && q != p && sorted == p, "cards: a shuffle is the seed's: the same seed the same order, another seed another, every card kept");
  }
  Game g;
  open(g, rng, card_rec(tmpl), false);
  steps(g, 2);
  AbUnit& h = g.abil->w.units[0];
  bool dealt = g.cards && pile(g, "hand") == 5 && pile(g, "draw") == 3 && h.v("energy") == 3 && top(g) == "HERO'S TURN" && g.ui->panels.back().items.size() == 6 &&
               g.ui->panels.back().items.back().text == "END TURN";
  h.piles["hand"] = {"slash", "surge", "block", "slash", "focus"};
  g.ui->panels.back().pick(g, 1); // SURGE
  g.ui->panels.back().pick(g, 0); // on the bramble
  steps(g, 2);
  bool played = hp(g, "bramble") == 26 && h.v("energy") == 1 && pile(g, "exhaust") == 1 && pile(g, "hand") == 4 && Ui::value(g, "cards_played") == 1 && top(g) == "HERO'S TURN";
  h.vals["energy"] = 0;
  std::vector<BattleCmd> cmds = Battle::commands(g, 0);
  bool grey = !cmds[0].on && cmds[3].text == "FOCUS" && cmds[3].on && cmds.back().on;
  h.vals["energy"] = 1;
  size_t disc = pile(g, "discard");
  g.ui->panels.back().pick(g, (int)g.ui->panels.back().items.size() - 1); // END TURN
  steps(g, 2);
  bool ended = pile(g, "hand") == 0 && pile(g, "discard") == disc + 4 && Battle::unit(g) == 1;
  steps(g, 45); // the bramble's turn, then the hero draws again: 3 from the draw pile, the discard shuffled back for 2
  bool again = Battle::unit(g) == 0 && pile(g, "hand") == 5 && h.v("energy") == 3 && pile(g, "draw") + pile(g, "hand") + pile(g, "discard") + pile(g, "exhaust") == 8 &&
               std::find(g.abil->w.log.begin(), g.abil->w.log.end(), "reshuffle hero") != g.abil->w.log.end();
  check(dealt && played && grey && ended && again,
        fmt("cards: a hand of 5 and 3 energy each turn; SURGE (2) is paid, hits and is exhausted; a card it cannot pay is grey; END TURN discards the hand; the next hand reshuffles the discard (%d %d %d %d %d)",
            dealt, played, grey, ended, again));
  g.free_all();
  { // the auto-player plays cards for a "/vars/cards_played" goal and wins
    std::filesystem::remove(user_file("achievements.json"));
    Game a;
    json r = card_rec(tmpl);
    r["achievements"] = {{{"id", "dealer"}, {"name", "Dealer"}, {"at", "/vars/cards_played"}, {"n", 4}, {"plan", "play cards"}}};
    open(a, rng, r, true);
    std::string plans = auto_battle(a, 60 * 120);
    bool won = a.battle->won;
    steps(a, 70);
    check(won && a.ach->earned.contains("dealer") && Ui::value(a, "cards_played") >= 4 && plans.find("Plan: use ") != std::string::npos,
          fmt("cards: the auto-player plays its hand by simulating each card, earns the cards_played goal and wins (%d played): %s", (int)Ui::value(a, "cards_played"), plans.substr(0, 160).c_str()));
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
  { // deck-building: the auto-player wins; the reward card joins the deck, a starting card leaves; the next battle has every card back
    Game a;
    json r = card_rec(tmpl);
    r["cards"]["rewards"] = {"surge"}, r["cards"]["remove"] = 1;
    open(a, rng, r, true);
    std::vector<std::string> said;
    a.happened = [&](const std::string& e, const std::string& w) { if (e == "card_won") said.push_back(w); };
    auto_battle(a, 60 * 120);
    bool won = a.battle->won;
    auto all = [&] { std::vector<std::string> v; for (const char* p : {"draw", "discard", "hand", "exhaust"}) for (auto& c : a.abil->w.units[0].piles[p]) v.push_back(c); return v; };
    auto deck = all();
    long surges = std::count(deck.begin(), deck.end(), "surge"), slashes = std::count(deck.begin(), deck.end(), "slash");
    Battle::start(a);
    bool back = pile(a, "draw") + pile(a, "hand") == 8 && pile(a, "discard") == 0 && pile(a, "exhaust") == 0;
    check(won && said.size() == 1 && said[0] == "surge" && surges == 2 && slashes == 3 && deck.size() == 8 && Ui::value(a, "deck_size") == 8 && back,
          fmt("cards deck-building: a won battle adds the reward SURGE (2 now) and takes out a starting SLASH (%ld left), deck %zu; the next battle starts with all of it shuffled back in (%d)", slashes, deck.size(), (int)back));
    a.free_all();
  }
}

// ---------- grid_tactics (tactics.cpp) ----------
namespace {
json tac_rec(const json& tmpl) {
  json r = demo(tmpl);
  r["abilities"]["defs"]["spark"]["range"] = 3, r["abilities"]["defs"]["mend"]["range"] = 3;
  r["tactics"] = json::parse(R"({"size": [8, 6], "walls": [[3, 0], [3, 1], [3, 2]], "cover": [[5, 3]],
    "at": {"hero": [0, 3], "mage": [0, 4], "bramble": [6, 3], "mite": [7, 0]}})");
  return r;
}
int U(Game& g, const char* id) { return g.abil->w.find(id); }
} // namespace

void tactics_checks(const json& tmpl) {
  GodotRng rng(7);
  {
    Game g;
    open(g, rng, tac_rec(tmpl), false);
    TacState& t = *g.tactics;
    int hero = U(g, "hero"), mage = U(g, "mage"), bram = U(g, "bramble");
    std::vector<int> r = Tactics::reach(g, hero);
    auto in = [&](int x, int y) { return std::find(r.begin(), r.end(), y * 8 + x) != r.end(); };
    bool reach = in(3, 3) && !in(4, 3) && !in(0, 4) && !in(3, 2) && in(1, 1) && !in(0, 3);
    bool sight = !Tactics::sight(g, {0, 1}, {6, 1}) && Tactics::sight(g, {0, 3}, {6, 3});
    t.at[hero] = {2, 3};
    bool cov = Tactics::covered(g, hero, bram);
    t.at[hero] = {6, 0};
    cov = cov && !Tactics::covered(g, hero, bram);
    t.at[hero] = {0, 3};
    std::vector<BattleCmd> mc = Battle::commands(g, mage);
    bool range = mc[0].kind == "move" && mc[0].on && mc[1].text == "SPARK" && !mc[1].on && mc.back().kind == "end" && Tactics::acts(g, mage) == 2;
    t.at[mage] = {3, 3};
    double b0 = hp(g, "bramble");
    Battle::act(g, mage, {"SPARK", "", "ability", "spark"}, bram);
    bool halved = hp(g, "bramble") == b0 - 5 && !g.abil->w.units[bram].fx.base.count("taken");
    t.at[mage] = {5, 0};
    Battle::act(g, mage, {"SPARK", "", "ability", "spark"}, U(g, "mite"));
    bool full = hp(g, "mite") == 2;
    check(reach && sight && cov && range && halved && full,
          fmt("tactics: MOVE reaches 3 cells round walls and units; a wall blocks sight; cover nearer the attacker halves SPARK (10 -> 5), none in the open; a skill with nobody in range is grey (%d %d %d %d %d %d)",
              reach, sight, cov, range, halved, full));
    g.free_all();
  }
  { // the grid cursor: the mite (AI) closes in, then the player's MOVE panel is the grid
    Game g;
    open(g, rng, tac_rec(tmpl), false);
    int mage = U(g, "mage");
    glm::ivec2 m0 = Tactics::pos(g, U(g, "mite"));
    for (int f = 0; f < 60 * 5 && Battle::unit(g) != mage; f++) step(g, DT);
    steps(g, 2);
    bool closer = Tactics::pos(g, U(g, "mite")) != m0;
    bool menu = top(g) == "MAGE'S TURN" && g.ui->panels.back().items[0].text == "MOVE";
    g.ui->panels.back().pick(g, 0);
    bool grid = top(g) == "MOVE MAGE" && g.ui->panels.back().cols == 8 && g.ui->panels.back().items.size() == 48 && g.ui->panels.back().items[3].text == "#" &&
                g.ui->panels.back().items[4 * 8].text == "M" && !g.ui->panels.back().items[3].on;
    g.ui->panels.back().pick(g, 4 * 8 + 2);
    steps(g, 2);
    bool moved = Tactics::pos(g, mage) == glm::ivec2(2, 4) && g.battle->acts == 1 && Ui::value(g, "cells_moved") == 2 && top(g) == "MAGE'S TURN";
    check(closer && menu && grid && moved, fmt("tactics: the AI moves toward the party; MOVE opens the grid (walls '#', the mage 'M', unreachable grey); a picked cell moves the mage 2 cells for 1 of 2 AP (%d %d %d %d)",
                                               closer, menu, grid, moved));
    g.free_all();
  }
  { // the auto-player moves and attacks on the grid for a "/vars/cells_moved" goal, and wins
    std::filesystem::remove(user_file("achievements.json"));
    Game a;
    json r = tac_rec(tmpl);
    r["achievements"] = {{{"id", "scout"}, {"name", "Scout"}, {"at", "/vars/cells_moved"}, {"n", 3}, {"plan", "move"}}};
    open(a, rng, r, true);
    std::string plans = auto_battle(a, 60 * 240);
    bool won = a.battle->won;
    steps(a, 70);
    check(won && a.ach->earned.contains("scout") && plans.find("Plan: move to ") != std::string::npos && plans.find("Plan: use ") != std::string::npos,
          fmt("tactics: the auto-player plans moves and attacks on the grid, earns the cells_moved goal and wins (round %d): %s", a.battle->round, (a.ui && !a.ui->panels.empty() ? a.ui->panels.back().text : plans.substr(plans.size() > 400 ? plans.size() - 400 : 0)).c_str()));
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
}

// ---------- creature_collection_party (party.cpp) ----------
namespace {
json party_rec(const json& tmpl) {
  json r = demo(tmpl);
  r.erase("battle");
  r["abilities"] = json::parse(R"({"seed": 2, "defs": {"bump": {"name": "BUMP", "do": [{"damage": 5}]}, "thorn": {"name": "THORN", "do": [{"damage": 6}]}, "sting": {"name": "STING", "do": [{"damage": 4}]}}})");
  r["party"] = json::parse(R"({"species": {"leafling": {"name": "LEAFLING", "vals": {"hp": 22, "speed": 6}, "skills": ["bump", "thorn"], "catch": 0.5},
      "mossbat": {"name": "MOSSBAT", "vals": {"hp": 14, "speed": 8}, "skills": ["sting"], "catch": 0.6},
      "pebblet": {"name": "PEBBLET", "vals": {"hp": 20, "speed": 3}, "skills": ["bump"], "catch": 0.4}},
    "start": ["leafling"], "size": 2, "box": 5, "encounters": {"every": 3, "table": [{"species": "mossbat", "weight": 2}, {"species": "pebblet", "weight": 1}]},
    "trainers": {"rival": {"name": "RIVAL", "party": ["pebblet", "mossbat"], "win": "add coins 5"}}})");
  return r;
}
int foe(Game& g) {
  for (int i = 0; i < (int)g.abil->w.units.size(); i++)
    if (g.abil->w.units[i].side == 1 && !g.abil->w.units[i].dead) return i;
  return -1;
}
bool catch_one(Game& g) { // the wild one weakened to 1, CATCH until it holds
  int f = foe(g);
  if (f < 0) return false;
  g.abil->w.units[f].vals["hp"] = 1;
  for (int k = 0; k < 12 && !g.abil->w.units[f].dead; k++) Battle::act(g, 0, {"CATCH", "", "catch", ""}, -1);
  return g.abil->w.units[f].dead && g.abil->w.units[f].v("hp") == 1;
}
} // namespace

void party_checks(const json& tmpl) {
  GodotRng rng(7);
  Game g;
  open(g, rng, party_rec(tmpl), false);
  PartyState& p = *g.party;
  bool start = g.battle && g.battle->phase == "idle" && p.party.size() == 1 && p.party[0].species == "leafling" && p.party[0].vals["max_hp"] == 22 && (!g.ui || g.ui->panels.empty());
  steps(g, 60 * 3 + 5); // the encounter clock
  bool met = g.battle->phase == "turn" && g.abil->w.units.size() == 2 && g.abil->w.units[0].id == p.party[0].id && foe(g) == 1 &&
             std::find_if(g.battle->lines.begin(), g.battle->lines.end(), [](const std::string& l) { return l.find("A WILD ") == 0; }) != g.battle->lines.end();
  std::vector<BattleCmd> cmds = Battle::commands(g, 0);
  bool offered = !cmds.empty() && cmds.back().kind == "catch" && cmds.back().on;
  std::string sp = g.abil->w.units[1].id.substr(0, g.abil->w.units[1].id.find('#'));
  bool caught = catch_one(g);
  steps(g, 2);
  bool kept = caught && Ui::value(g, "caught") == 1 && p.party.size() == 2 && p.party[1].species == sp && p.party[1].vals["hp"] == 1 && g.battle->won && top(g) == "VICTORY";
  check(start && met && offered && kept, fmt("party: one LEAFLING to start; after 3 s a wild %s from the table; CATCH is offered and, the creature weakened, it joins the party with its health (%d %d %d %d)",
                                             sp.c_str(), start, met, offered, kept));
  g.ui->panels.back().pick(g, 0); // OK
  Party::encounter(g, "pebblet");
  bool boxed = catch_one(g) && (steps(g, 2), p.box.size() == 1 && p.box[0].species == "pebblet" && p.party.size() == 2);
  g.ui->panels.back().pick(g, 0);
  Ui::act(g, "party");
  bool panel = top(g) == "PARTY AND BOX" && g.ui->panels.back().items.size() == 4;
  g.ui->panels.back().pick(g, 2); // the boxed pebblet into the party: it is full, so it stays
  bool full = p.box.size() == 1 && top(g) == "PARTY AND BOX";
  g.ui->panels.back().pick(g, 1); // a party member into the box
  bool moved = p.party.size() == 1 && p.box.size() == 2;
  g.ui->panels.back().pick(g, (int)g.ui->panels.back().items.size() - 1); // DONE
  check(boxed && panel && full && moved && g.ui->panels.empty(), fmt("party: a full party sends the next catch to the box; the party panel moves creatures across (a full party takes none) (%d %d %d %d)", boxed, panel, full, moved));
  { // a trainer fight: no CATCH, the reward on a win; a lost fight heals the party
    p.party[0].vals["hp"] = 200, p.party[0].vals["max_hp"] = 200;
    Party::trainer(g, "rival");
    bool no_catch = g.abil->w.units.size() == 3 && Battle::commands(g, 0).back().kind != "catch";
    g.ai = true;
    auto_battle(g, 60 * 60);
    bool beat = g.battle->won && Ui::value(g, "trainers_beaten") == 1 && Ui::value(g, "coins") == 5;
    steps(g, 40); // the auto-player presses OK
    p.party[0].vals["hp"] = 1, p.party[0].vals["max_hp"] = 30;
    Party::encounter(g, "pebblet");
    auto_battle(g, 60 * 60);
    bool healed = !g.battle->won && p.party[0].vals["hp"] == 30;
    check(no_catch && beat && healed, fmt("party: a trainer's two creatures, no CATCH, beaten for the reward; a lost fight heals the party (%d %d %d)", no_catch, beat, healed));
  }
  g.free_all();
  { // the auto-player catches a creature for a "/vars/caught" goal and says so
    std::filesystem::remove(user_file("achievements.json"));
    Game a;
    json r = party_rec(tmpl);
    r["achievements"] = {{{"id", "keeper"}, {"name", "Keeper"}, {"at", "/vars/caught"}, {"n", 1}, {"plan", "catch one"}}};
    open(a, rng, r, true);
    std::string plans;
    for (int f = 0; f < 60 * 180 && !a.ach->earned.contains("keeper"); f++) {
      step(a, DT);
      if (f % 15 == 0) plans += a.plan() + "|";
    }
    check(a.ach->earned.contains("keeper") && plans.find("Plan: use CATCH") != std::string::npos,
          fmt("party: the auto-player fights wild encounters and throws CATCH when it pays, earning the caught goal (%d caught): %s", (int)Ui::value(a, "caught"),
              plans.substr(plans.size() > 300 ? plans.size() - 300 : 0).c_str()));
    a.free_all();
    std::filesystem::remove(user_file("achievements.json"));
  }
}
