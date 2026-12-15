// Base grid_tactics (tactics.h): cells, move ranges, action points, sight and cover, the grid cursor and the planner,
// on the battle loop's turns and the effect interpreter's units.
#include "tactics.h"
#include "abilities.h"
#include "battle.h"
#include "cards.h"
#include "game.h"
#include "gl.h"
#include "gd.h"
#include "ui_kit.h"
#include <algorithm>
#include <deque>
using nlohmann::json;

static const TacState& T(const Game& g) { return *g.tactics; }
static int dist(glm::ivec2 a, glm::ivec2 b) { return std::abs(a.x - b.x) + std::abs(a.y - b.y); }
static bool inside(const TacState& t, glm::ivec2 c) { return c.x >= 0 && c.y >= 0 && c.x < t.w && c.y < t.h; }
static char cell(const TacState& t, glm::ivec2 c) { return inside(t, c) ? t.map[c.y * t.w + c.x] : '#'; }
static glm::ivec2 record_tile(const TacState& board, const json& tile) {
  if (!tile.is_array() || tile.size() != 2 || !tile[0].is_number() || !tile[1].is_number()) return {-1, -1};
  const double x = tile[0].get<double>(), y = tile[1].get<double>();
  if (x < 0 || x >= board.w || y < 0 || y >= board.h || std::floor(x) != x || std::floor(y) != y) return {-1, -1};
  return {(int)x, (int)y};
}

static bool building(char tile) { return tile == 'B'; }
static bool mountain(char tile) { return tile == 'M' || tile == 'm'; }
static bool reactive_tile(char tile) { return tile == 'F' || tile == 'S'; }
static bool ice(char tile) { return tile == 'I' || tile == 'i'; }
static bool blocks_sight(char tile) { return tile == '#' || mountain(tile) || building(tile); }
static bool hazard(char tile) { return tile == '~' || tile == 'O'; }

static bool safe_tile(char tile, const AbUnit& unit) {
  return tile == '.' || ice(tile) || reactive_tile(tile) || tile == 'f' || tile == 's' || tile == 'A' || (hazard(tile) && unit.v("flying") > 0) ||
         (tile == '~' && (unit.v("heavy") > 0 || unit.v("swimming") > 0));
}

static const json& spec(const Game& g) { return g.rec["tactics"]; }

bool Tactics::move_then_act(const Game& g) {
  return g.tactics && g.rec.value("tactics_move_then_act", json(false)) == true;
}

static bool rule(const Game& g, const char* key) {
  return g.tactics && g.rec.value(key, json(false)) == true;
}

bool Tactics::ordered_enemy_phase(const Game& g) {
  return rule(g, "tactics_enemy_phase");
}

bool Tactics::has_attack_order_view(const Game& g) {
  return ordered_enemy_phase(g) && rule(g, "tactics_attack_order_view") && spec(g).value("overview", false);
}

static const json* power_grid(const Game& g) {
  const auto grid = g.rec.find("tactics_power_grid");
  return g.tactics && grid != g.rec.end() && grid->is_object() ? &*grid : nullptr;
}

bool Tactics::power_grid_lost(const Game& g) {
  return power_grid(g) && Ui::value(g, "grid_charge") <= 0;
}

bool Tactics::has_next_grid_mission(const Game& g) {
  const auto* grid = power_grid(g);
  if (!grid) return false;
  const auto missions = grid->find("missions");
  return missions != grid->end() && missions->is_array() && Ui::value(g, "grid_mission") < missions->size();
}

static const json* reputation_rules(const Game& g) {
  const auto rule = g.rec.find("tactics_reputation");
  return g.tactics && rule != g.rec.end() && rule->is_object() ? &*rule : nullptr;
}

bool Tactics::island_secured(const Game& g) {
  const auto* rewards = reputation_rules(g);
  if (!rewards || !g.battle || !g.tactics->mission_succeeded || g.battle->phase != "over") return false;
  const auto endings = rewards->value("island_ends", json::array());
  const int mission = (int)Ui::value(g, "grid_mission");
  return endings.is_array() && std::find(endings.begin(), endings.end(), mission) != endings.end();
}

static const json* island_stock(const Game& g) {
  const auto shop = g.rec.find("tactics_island_shop");
  if (shop == g.rec.end() || !shop->is_object()) return nullptr;
  const auto stock = shop->find("stock");
  return stock != shop->end() && stock->is_object() ? &*stock : nullptr;
}

bool Tactics::island_shop_available(const Game& g) {
  return island_secured(g) && island_stock(g);
}

static int offer_price(const json& offer) { return std::clamp(offer.value("price", 1), 1, 100); }

static bool weapon(const AbWorld& world, const std::string& id) {
  const auto def = world.defs.find(id);
  return def != world.defs.end() && def->value("grid_weapon", def->value("aim", "foe") == "foe");
}

static int weapon_capacity(const Game& g, const AbUnit& unit) {
  const auto rules = g.rec.find("tactics_weapon_slots");
  if (rules == g.rec.end() || !rules->is_object()) return 0;
  const auto sizes = rules->value("units", json::object());
  const int normal = rules->value("slots", 2);
  return std::clamp(sizes.is_object() ? sizes.value(unit.id, normal) : normal, 1, 2);
}

static int weapons_equipped(const Game& g, int unit) {
  const auto& world = g.abil->w;
  const auto& piles = world.units[unit].piles;
  const auto skills = piles.find(g.battle->spec.value("commands", "skills"));
  if (skills == piles.end()) return 0;
  return (int)std::count_if(skills->second.begin(), skills->second.end(),
                            [&](const auto& id) { return weapon(world, id); });
}

static bool can_equip(const Game& g, int unit, const json& offer) {
  const auto& world = g.abil->w;
  const auto ability = offer.value("ability", "");
  if (unit < 0 || world.units[unit].side != g.battle->side || !world.defs.contains(ability)) return false;
  const auto& piles = world.units[unit].piles;
  const auto skills = piles.find(g.battle->spec.value("commands", "skills"));
  const std::string replaced = offer.value("replace", "");
  const int capacity = weapon_capacity(g, world.units[unit]);
  if (skills == piles.end()) return replaced.empty();
  const auto& list = skills->second;
  if (std::find(list.begin(), list.end(), ability) != list.end()) return false;
  if (!replaced.empty() && (std::find(list.begin(), list.end(), replaced) == list.end() ||
                            (capacity > 0 && weapon(world, replaced) != weapon(world, ability)))) return false;
  return !replaced.empty() || capacity == 0 || !weapon(world, ability) || weapons_equipped(g, unit) < capacity;
}

static bool can_buy(const Game& g, const std::string& id, const json& offer) {
  if (!offer.is_object() || Ui::value(g, "reputation") < offer_price(offer)) return false;
  const auto kind = offer.value("kind", "");
  if (kind == "grid") {
    const auto* grid = power_grid(g);
    return grid && Ui::value(g, "grid_charge") < std::clamp(grid->value("max", 7), 1, 20);
  }
  if (kind == "core") return true;
  if (kind == "weapon") {
    const auto& world = g.abil->w;
    const int unit = world.find(offer.value("unit", ""));
    return Ui::value(g, "grid_weapon_" + id) == 0 && can_equip(g, unit, offer);
  }
  return false;
}

bool Tactics::island_shop_can_buy(const Game& g) {
  if (!island_shop_available(g)) return false;
  const auto& stock = *island_stock(g);
  for (const auto& [id, offer] : stock.items())
    if (can_buy(g, id, offer)) return true;
  return false;
}

static void give_weapon(Game& g, const json& offer) {
  auto& world = g.abil->w;
  const int unit = world.find(offer.value("unit", ""));
  const auto ability = offer.value("ability", "");
  if (!can_equip(g, unit, offer)) return;
  auto& skills = world.units[unit].piles[g.battle->spec.value("commands", "skills")];
  const auto replaced = offer.value("replace", "");
  if (replaced.empty()) skills.push_back(ability);
  else *std::find(skills.begin(), skills.end(), replaced) = ability;
}

static void buy_offer(Game& g, const std::string& id, const json& offer) {
  if (!Tactics::island_shop_available(g) || !can_buy(g, id, offer)) return;
  const auto kind = offer.value("kind", "");
  const int amount = std::clamp(offer.value("amount", 1), 1, 20);
  if (kind == "grid") {
    const int maximum = std::clamp(power_grid(g)->value("max", 7), 1, 20);
    Ui::set(g, "grid_charge", std::min((double)maximum, Ui::value(g, "grid_charge") + amount));
  } else if (kind == "core") {
    Ui::set(g, "grid_cores", Ui::value(g, "grid_cores") + amount);
  } else {
    Ui::set(g, "grid_weapon_" + id, 1);
    give_weapon(g, offer);
  }
  Ui::set(g, "reputation", Ui::value(g, "reputation") - offer_price(offer));
  g.happened("grid_shop_purchase", id);
}

void Tactics::open_island_shop(Game& g) {
  if (!island_shop_available(g)) return;
  std::vector<Ui::MenuItem> items;
  std::vector<std::string> ids;
  int bot_pick = -1;
  for (const auto& [id, offer] : island_stock(g)->items()) {
    if (!offer.is_object()) continue;
    const bool available = can_buy(g, id, offer);
    if (available && bot_pick < 0) bot_pick = (int)items.size();
    items.push_back({offer.value("name", id), std::to_string(offer_price(offer)) + " REP", "", nullptr, available});
    ids.push_back(id);
  }
  items.push_back({"BACK"});
  if (bot_pick < 0) bot_pick = (int)ids.size();
  Ui::open(g, {"ISLAND SHOP", "REPUTATION " + Ui::num(Ui::value(g, "reputation")) +
               "\nCORES " + Ui::num(Ui::value(g, "grid_cores")) +
               "\nGRID " + Ui::num(Ui::value(g, "grid_charge")), items, 1, 0,
               [ids](Game& g, int pick) {
                 if (pick < 0 || pick >= (int)ids.size()) return Ui::close(g);
                 const auto* stock = island_stock(g);
                 if (stock && stock->contains(ids[pick])) buy_offer(g, ids[pick], stock->at(ids[pick]));
                 Ui::close(g);
                 Tactics::open_island_shop(g);
               },
               [bot_pick](Game&, std::string& why) { why = "check the available island supplies"; return bot_pick; }});
}

static const json* pilot_profile(const Game& g, const std::string& id) {
  const auto rules = g.rec.find("tactics_pilots");
  if (rules == g.rec.end() || !rules->is_object() || Ui::value(g, "grid_pilot_lost_" + id) > 0) return nullptr;
  const auto crew = rules->find("crew");
  if (crew == rules->end() || !crew->is_object()) return nullptr;
  const auto pilot = crew->find(id);
  return pilot != crew->end() && pilot->is_object() ? &*pilot : nullptr;
}

static const json* pilot_xp_rules(const Game& g) {
  const auto rules = g.rec.find("tactics_pilot_xp");
  return rules != g.rec.end() && rules->is_object() ? &*rules : nullptr;
}

bool Tactics::offer_pilot_carry(Game& g) {
  if (!rule(g, "tactics_pilot_carry") || !pilot_xp_rules(g) || !g.battle || g.battle->phase != "over" || g.battle->won) return false;
  struct Candidate { std::string id; double xp; };
  std::vector<Candidate> candidates;
  std::vector<Ui::MenuItem> items;
  int bot = -1;
  double most = -1;
  for (const auto& unit : g.abil->w.units) {
    if (unit.side != g.battle->side) continue;
    const auto* pilot = pilot_profile(g, unit.id);
    if (!pilot) continue;
    const double xp = Ui::value(g, "grid_pilot_xp_" + unit.id);
    if (xp > most) most = xp, bot = (int)items.size();
    candidates.push_back({unit.id, xp});
    items.push_back({"CARRY " + pilot->value("name", unit.id), Ui::num(xp) + " XP"});
  }
  items.push_back({"START FRESH"});
  if (bot < 0) bot = (int)candidates.size();
  Ui::open(g, {"RUN LOST", "CHOOSE ONE PILOT FOR THE NEXT RUN", items, 1, 0,
               [candidates](Game& g, int pick) {
                 if (pick == (int)candidates.size()) return Ui::restart(g);
                 if (pick < 0 || pick > (int)candidates.size()) return;
                 const auto chosen = candidates[pick];
                 Ui::restart(g, {{"grid_pilot_xp_" + chosen.id, chosen.xp}});
                 g.happened("grid_pilot_carried", chosen.id);
               },
               [bot](Game&, std::string& why) { why = "carry the most experienced surviving pilot"; return bot; }});
  return true;
}

static void pilot_skill(Game& g, AbUnit& unit, const json& skill) {
  if (!skill.is_object()) return;
  const int health = std::clamp(skill.value("health", 0), 0, 20);
  const int movement = std::clamp(skill.value("move", 0), 0, 10);
  if (health > 0 && unit.vals.count("hp")) {
    unit.vals["max_hp"] += health;
    if (!unit.dead) unit.vals["hp"] += health;
  }
  if (movement > 0) unit.vals["move"] = (unit.v("move") > 0 ? unit.v("move") : spec(g).value("move", 3)) + movement;
  const double protection = std::clamp(skill.value("armour", 0.0), 0.0, 10.0);
  if (protection > 0) unit.fx.base["armour_flat"] += protection;
}

static void pilot_levels(Game& g, AbUnit& unit, const json& pilot, int before, int after) {
  const auto levels = pilot.value("levels", json::array());
  if (!levels.is_array()) return;
  for (const auto& level : levels) {
    if (!level.is_object()) continue;
    const int threshold = std::max(1, level.value("xp", 1));
    if (before < threshold && after >= threshold) {
      pilot_skill(g, unit, level.value("skill", json::object()));
      if (before >= 0) g.happened("grid_pilot_level", unit.id);
    }
  }
}

static void earn_pilot_xp(Game& g, const std::string& id) {
  const auto* rules = pilot_xp_rules(g);
  const auto* pilot = pilot_profile(g, id);
  if (!rules || !pilot) return;
  auto& world = g.abil->w;
  const int source = world.find(id);
  if (source < 0 || world.units[source].dead || world.units[source].side != g.battle->side) return;
  const auto key = "grid_pilot_xp_" + id;
  const int before = (int)Ui::value(g, key);
  const int after = before + std::clamp(rules->value("per_kill", 1), 1, 100);
  Ui::set(g, key, after);
  pilot_levels(g, world.units[source], *pilot, before, after);
  g.happened("grid_pilot_experience", id);
}

static json reactor_options(const Game& g) {
  const auto reactor = g.rec.find("tactics_reactor");
  if (reactor == g.rec.end() || !reactor->is_object()) return json::object();
  auto options = reactor->value("upgrades", json::object());
  if (!options.is_object()) options = json::object();
  const auto weapons = g.rec.find("tactics_weapon_upgrades");
  if (weapons != g.rec.end() && weapons->is_object()) {
    const auto additions = weapons->value("upgrades", json::object());
    if (additions.is_object()) options.update(additions);
  }
  return options;
}

bool Tactics::reactor_available(const Game& g) {
  return g.tactics && g.battle && g.battle->phase == "over" && g.tactics->mission_succeeded &&
         !reactor_options(g).empty();
}

static int upgrade_cost(const json& option) { return std::clamp(option.value("cost", 1), 1, 20); }

static bool apply_upgrade(Game& g, const json& option, int levels, bool preview) {
  if (!option.is_object() || levels <= 0) return false;
  auto& world = g.abil->w;
  const int index = world.find(option.value("unit", ""));
  if (index < 0 || world.units[index].side != g.battle->side) return false;
  auto& unit = world.units[index];
  const auto kind = option.value("kind", "");
  const int amount = levels * std::clamp(option.value("amount", 1), 1, 20);
  if (kind == "weapon") {
    auto& skills = unit.piles[g.battle->spec.value("commands", "skills")];
    const auto base = std::find(skills.begin(), skills.end(), option.value("ability", ""));
    const auto replacement = option.value("replacement", "");
    if (base == skills.end() || !world.defs.contains(replacement) ||
        (weapon_capacity(g, unit) > 0 && weapon(world, *base) != weapon(world, replacement)) ||
        std::find(skills.begin(), skills.end(), replacement) != skills.end()) return false;
    if (!preview) *base = replacement;
  } else if (kind == "health") {
    if (!unit.vals.count("hp")) return false;
    if (!preview) {
      unit.vals["max_hp"] += amount;
      if (!unit.dead) unit.vals["hp"] += amount;
    }
  } else if (kind == "move") {
    if (!preview) unit.vals["move"] = (unit.v("move") > 0 ? unit.v("move") : spec(g).value("move", 3)) + amount;
  } else {
    return false;
  }
  if (!preview) unit.vals["grid_power"] += upgrade_cost(option) * levels;
  return true;
}

static bool can_install(Game& g, const std::string& id, const json& option) {
  if (!option.is_object() || Ui::value(g, "grid_cores") < upgrade_cost(option)) return false;
  const int levels = option.value("kind", "") == "weapon" ? 1 : std::clamp(option.value("max", 1), 1, 10);
  return Ui::value(g, "grid_upgrade_" + id) < levels && apply_upgrade(g, option, 1, true);
}

bool Tactics::reactor_can_upgrade(Game& g) {
  if (!reactor_available(g)) return false;
  const auto options = reactor_options(g);
  for (const auto& [id, option] : options.items())
    if (can_install(g, id, option)) return true;
  return false;
}

void Tactics::open_reactor(Game& g) {
  if (!reactor_available(g)) return;
  std::vector<Ui::MenuItem> entries;
  std::vector<std::string> ids;
  int bot = -1;
  const auto options = reactor_options(g);
  for (const auto& [id, option] : options.items()) {
    if (!option.is_object()) continue;
    const bool available = can_install(g, id, option);
    if (available && bot < 0) bot = (int)entries.size();
    const int tier = (int)Ui::value(g, "grid_upgrade_" + id);
    std::string cost = std::to_string(upgrade_cost(option)) + " CORE";
    if (tier > 0) cost += " / " + std::to_string(tier) + " INSTALLED";
    entries.push_back({option.value("name", id), cost, "", nullptr, available});
    ids.push_back(id);
  }
  entries.push_back({"BACK"});
  if (bot < 0) bot = (int)ids.size();
  std::string info = "UNASSIGNED CORES " + Ui::num(Ui::value(g, "grid_cores"));
  for (const auto& unit : g.abil->w.units) {
    if (unit.side != g.battle->side) continue;
    const int power = std::clamp((int)unit.v("grid_power"), 0, 12);
    info += "\n" + unit.id + " POWER [" + std::string(power, '|') + std::string(12 - power, '.') + "]";
  }
  Ui::open(g, {"REACTOR UPGRADES", info, entries, 1, 0,
               [ids](Game& g, int pick) {
                 if (pick < 0 || pick >= (int)ids.size()) return Ui::close(g);
                 const auto options = reactor_options(g);
                 const auto option = options.find(ids[pick]);
                 if (Tactics::reactor_available(g) && option != options.end() && can_install(g, ids[pick], *option) &&
                     apply_upgrade(g, *option, 1, false)) {
                   const auto key = "grid_upgrade_" + ids[pick];
                   Ui::set(g, key, Ui::value(g, key) + 1);
                   Ui::set(g, "grid_cores", Ui::value(g, "grid_cores") - upgrade_cost(*option));
                   g.happened("grid_core_assigned", ids[pick]);
                 }
                 Ui::close(g);
                 Tactics::open_reactor(g);
               },
               [bot](Game&, std::string& why) { why = "allocate available reactor cores"; return bot; }});
}

void Tactics::advance_grid_mission(Game& g) {
  if (!has_next_grid_mission(g) || power_grid_lost(g)) return;
  if (island_secured(g) && rule(g, "tactics_reputation_expires")) Ui::set(g, "reputation", 0);
  Ui::set(g, "grid_mission", Ui::value(g, "grid_mission") + 1);
  const auto rng = g.abil->w.rng;
  std::map<std::string, double> injuries;
  if (g.rec.value("tactics_repair_between", json(true)) == false)
    for (const auto& unit : g.abil->w.units)
      if (unit.side == g.battle->side && unit.vals.count("hp")) injuries.emplace(unit.id, unit.v("hp"));
  Abl::setup(g);
  g.abil->w.rng = rng;
  Cards::setup(g);
  setup(g);
  for (auto& unit : g.abil->w.units) {
    const auto previous = injuries.find(unit.id);
    if (previous == injuries.end() || unit.side != g.battle->side ||
        (previous->second <= 0 && g.rec.value("tactics_unit_disabled", json(false)).is_object())) continue;
    unit.vals["hp"] = std::clamp(previous->second, 0.0, unit.v("max_hp"));
    unit.dead = unit.v("hp") == 0;
    if (unit.dead) unit.fx.clear();
  }
  Battle::start(g);
}

static const json* mission_objectives(const Game& g) {
  const auto rules = g.rec.find("tactics_mission_objectives");
  if (!g.tactics || rules == g.rec.end() || !rules->is_object()) return nullptr;
  const auto stages = rules->find("stages");
  const int index = (int)Ui::value(g, "grid_mission");
  if (stages != rules->end() && stages->is_array() && index >= 0 && index < (int)stages->size() &&
      (*stages)[index].is_object())
    return &(*stages)[index];
  return &*rules;
}

static bool goal_met(const Game& g, const json& goal, bool won) {
  if (!goal.is_object()) return false;
  const auto kind = goal.value("kind", "survive");
  if (kind == "survive") return won;
  if (kind == "defeat") return T(g).mission_enemy_defeats >= std::max(1, goal.value("count", 1));
  if (kind == "limit_hits") return T(g).mission_building_hits <= std::max(0, goal.value("limit", 0));
  if (kind == "protect") return building(cell(T(g), record_tile(T(g), goal.value("at", json::array()))));
  return false;
}

bool Tactics::settle_mission(Game& g, bool won) {
  if (!g.tactics) return won;
  auto& board = *g.tactics;
  if (board.mission_settled) return board.mission_succeeded;
  const auto* objectives = mission_objectives(g);
  if (won && objectives && objectives->contains("main")) won = goal_met(g, objectives->at("main"), true);
  board.mission_settled = true;
  board.mission_succeeded = won;
  const auto civilians = g.rec.find("tactics_civilians");
  if (won && civilians != g.rec.end() && civilians->is_object()) {
    int survivors = 0;
    for (size_t i = 0; i < board.building_population.size(); ++i)
      if (board.building_hp[i] > 0) survivors += board.building_population[i];
    const int saved = std::min(survivors, std::clamp(civilians->value("mission_cap", 500), 0, 10000));
    Ui::set(g, "mission_civilians", saved);
    Ui::set(g, "civilians_saved", Ui::value(g, "civilians_saved") + saved);
    g.happened("grid_civilians_saved", std::to_string(saved));
  }
  if (won && objectives) {
    int completed = 0;
    const auto bonus = objectives->value("bonus", json::array());
    for (size_t i = 0; bonus.is_array() && i < std::min<size_t>(bonus.size(), 2); ++i)
      if (goal_met(g, bonus[i], true)) ++completed;
    Ui::set(g, "mission_bonus_completed", completed);
    if (completed > 0) g.happened("grid_bonus_completed", std::to_string(completed));
    if (const auto* rewards = reputation_rules(g)) {
      const int main = std::clamp(rewards->value("main", 1), 0, 20);
      const int each = std::clamp(rewards->value("bonus", 1), 0, 20);
      const int gained = main + completed * each;
      Ui::set(g, "reputation", Ui::value(g, "reputation") + gained);
      if (gained > 0) g.happened("grid_reputation_earned", std::to_string(gained));
    }
  }
  return won;
}

std::string Tactics::mission_status(const Game& g) {
  if (!g.tactics) return {};
  std::string lines;
  const auto& board = T(g);
  const auto* objectives = mission_objectives(g);
  if (objectives) {
    const auto append = [&](const json& goal, bool bonus) {
      if (!goal.is_object()) return;
      const bool complete = board.mission_succeeded && goal_met(g, goal, true);
      lines += board.mission_settled ? (complete ? "\n[+] " : "\n[-] ") : "\n[ ] ";
      lines += (bonus ? "BONUS " : "") + goal.value("text", "SURVIVE");
      if (goal.value("kind", "") == "defeat")
        lines += " " + std::to_string(board.mission_enemy_defeats) + "/" + std::to_string(goal.value("count", 1));
      if (goal.value("kind", "") == "limit_hits")
        lines += " " + std::to_string(board.mission_building_hits) + "/" + std::to_string(goal.value("limit", 0));
    };
    append(objectives->value("main", json{{"kind", "survive"}}), false);
    const auto bonus = objectives->value("bonus", json::array());
    for (size_t i = 0; bonus.is_array() && i < std::min<size_t>(bonus.size(), 2); ++i) append(bonus[i], true);
  }
  const auto civilians = g.rec.find("tactics_civilians");
  if (civilians != g.rec.end() && civilians->is_object()) {
    lines += "\nCIVILIANS SAVED " + Ui::num(Ui::value(g, "civilians_saved"));
    if (board.mission_settled && board.mission_succeeded)
      lines += " (+" + Ui::num(Ui::value(g, "mission_civilians")) + ")";
  }
  if (reputation_rules(g))
    lines += "\nREPUTATION " + Ui::num(Ui::value(g, "reputation")) + " *";
  return lines;
}

int Tactics::round_limit(const Game& g) {
  const auto rule = g.rec.find("tactics_round_limit");
  if (!g.tactics || rule == g.rec.end() || !rule->is_object()) return 0;
  return std::clamp(rule->value("rounds", 0), 0, 99);
}

int Tactics::acts(const Game& g, int u) {
  double ap = g.abil->w.units[u].v("ap");
  return move_then_act(g) ? 2 : ap > 0 ? (int)ap : spec(g).value("ap", 2);
}
glm::ivec2 Tactics::pos(const Game& g, int u) { return u >= 0 && u < (int)T(g).at.size() ? T(g).at[u] : glm::ivec2(-1); }

static int occupant(const Game& g, glm::ivec2 c, int except = -1) {
  for (int i = 0; i < (int)T(g).at.size() && i < (int)g.abil->w.units.size(); i++)
    if (i != except && !g.abil->w.units[i].dead && T(g).at[i] == c) return i;
  return -1;
}

static bool taken(const Game& g, glm::ivec2 c, int except) {
  return occupant(g, c, except) >= 0;
}

bool Tactics::has_reinforcements(const Game& g) {
  return g.tactics && std::any_of(T(g).reinforcements.begin(), T(g).reinforcements.end(),
                                 [](const auto& spawn) { return !spawn.resolved; });
}

static bool marked(const Game& g, const TacState::Reinforcement& spawn) {
  return !spawn.resolved && g.battle->phase == "turn" && spawn.warn_round <= g.battle->round;
}

static void setup_grid_unit(Game& g, AbUnit& unit);

void Tactics::advance_reinforcements(Game& g, int round) {
  if (!g.tactics) return;
  auto& board = *g.tactics;
  board.emerged.clear();
  if (board.reinforcements.empty()) return;
  const auto& rules = g.rec["tactics_reinforcements"];
  const double damage = std::clamp(rules.value("block_damage", 1.0), 0.0, 100.0);
  const bool retry = rules.value("retry_blocked", true);
  auto& world = g.abil->w;
  for (auto& spawn : board.reinforcements) {
    if (spawn.resolved) continue;
    if (spawn.warn_round == round) {
      g.happened("grid_spawn_warning", spawn.id);
      Battle::say(g, "REINFORCEMENT MARKED @" + std::to_string(spawn.cell.x) + "," + std::to_string(spawn.cell.y));
    }
    if (spawn.emerge_round > round) continue;
    const int blocker = occupant(g, spawn.cell);
    if (blocker >= 0) {
      if (damage > 0) {
        Abl::push(world, json::array({{{"damage", damage}}}), -1, blocker);
        Abl::resolve(world);
      }
      Battle::say(g, Battle::name(g, blocker) + " blocks a reinforcement");
      g.happened("grid_spawn_blocked", spawn.id);
      spawn.resolved = !retry;
      continue;
    }
    if (world.find(spawn.id) >= 0) {
      spawn.resolved = true;
      continue;
    }
    const int enemy = Abl::add_unit(world, spawn.id, world.templates[spawn.kind]);
    setup_grid_unit(g, world.units[enemy]);
    board.at.resize(world.units.size(), glm::ivec2(-1));
    board.at[enemy] = spawn.cell;
    board.emerged.push_back(enemy);
    spawn.resolved = true;
    Battle::say(g, Battle::name(g, enemy) + " emerges");
    g.happened("grid_spawn_emerged", spawn.id);
  }
}

static bool webbed(const AbWorld& world, const AbUnit& unit) {
  for (const auto& effect : unit.fx.live) {
    if (effect.kind != "grid_web") continue;
    const int source = world.find(effect.from);
    if (source >= 0 && !world.units[source].dead) return true;
  }
  return false;
}

std::vector<int> Tactics::reach(const Game& g, int u) {
  const TacState& t = T(g);
  if (move_then_act(g) && t.moved && Battle::unit(g) == u) return {};
  const auto& world = g.abil->w;
  const auto& unit = world.units[u];
  if (Abl::stacks(unit, "grid_frozen") || webbed(world, unit)) return {};
  const bool fly = g.rec.value("tactics_path_blockers", json(false)) == true && unit.v("flying") > 0;
  double mv = unit.v("move");
  int most = mv > 0 ? (int)mv : spec(g).value("move", 3);
  std::vector<int> steps(t.w * t.h, -1), out;
  std::deque<glm::ivec2> q{pos(g, u)};
  if (!inside(t, q[0])) return out;
  steps[q[0].y * t.w + q[0].x] = 0;
  while (!q.empty()) { // breadth first: every cell within `most` steps
    glm::ivec2 c = q.front();
    q.pop_front();
    int s = steps[c.y * t.w + c.x];
    if (s > 0 && (!fly || (safe_tile(cell(t, c), unit) && !taken(g, c, u)))) out.push_back(c.y * t.w + c.x);
    if (s == most) continue;
    for (glm::ivec2 d : {glm::ivec2(1, 0), glm::ivec2(-1, 0), glm::ivec2(0, 1), glm::ivec2(0, -1)}) {
      glm::ivec2 n = c + d;
      if (!inside(t, n) || steps[n.y * t.w + n.x] >= 0 || (mountain(cell(t, n)) || building(cell(t, n))) || (!fly && (!safe_tile(cell(t, n), unit) || taken(g, n, u)))) continue;
      steps[n.y * t.w + n.x] = s + 1, q.push_back(n);
    }
  }
  return out;
}

bool Tactics::sight(const Game& g, glm::ivec2 a, glm::ivec2 b) {
  int n = 2 * std::max(std::abs(b.x - a.x), std::abs(b.y - a.y));
  for (int i = 1; i < n; i++) { // the cells the line between the centres crosses
    glm::vec2 p = glm::vec2(a) + glm::vec2(b - a) * ((float)i / n);
    glm::ivec2 c((int)std::lround(p.x), (int)std::lround(p.y));
    if (c != a && c != b && blocks_sight(cell(T(g), c))) return false;
  }
  return true;
}

bool Tactics::covered(const Game& g, int from, int tgt) {
  glm::ivec2 a = pos(g, from), b = pos(g, tgt);
  for (glm::ivec2 d : {glm::ivec2(1, 0), glm::ivec2(-1, 0), glm::ivec2(0, 1), glm::ivec2(0, -1)})
    if (cell(T(g), b + d) == '+' && dist(a, b + d) < dist(a, b)) return true;
  return false;
}

static int range_of(const Game& g, int u, const std::string& def) {
  const AbWorld& w = g.abil->w;
  if (w.defs.contains(def) && w.defs[def].contains("range")) return w.defs[def]["range"].get<int>();
  double r = w.units[u].v("range");
  return r > 0 ? (int)r : spec(g).value("range", 1);
}

bool Tactics::can_hit(const Game& g, int u, int tgt, const std::string& def) {
  glm::ivec2 a = pos(g, u), b = pos(g, tgt);
  return inside(T(g), a) && inside(T(g), b) && dist(a, b) <= range_of(g, u, def) && sight(g, a, b);
}

static glm::ivec2 terrain_pos(const Game& g, int target) {
  const int index = -2 - target;
  return {index % T(g).w, index / T(g).w};
}

static bool status_enabled(const Game& g, const char* key) {
  const auto status = g.rec.find(key);
  return status != g.rec.end() && status->is_object();
}

bool Tactics::can_use_ability(const Game& g, int u, const std::string& ability) {
  if (!g.tactics) return true;
  const auto& defs = g.abil->w.defs;
  const auto def = defs.find(ability);
  if (def == defs.end() || Abl::stacks(g.abil->w.units[u], "grid_frozen")) return false;
  const auto needs = def->find("grid_requires");
  if (needs != def->end() && needs->is_string() && !rule(g, needs->get_ref<const std::string&>().c_str())) return false;
  if (def->value("grid_repair", false) && g.rec.value("tactics_repair", json(true)) == false) return false;
  return cell(T(g), pos(g, u)) != 's' || !rule(g, "tactics_smoke_status") || def->value("grid_usable_in_smoke", false);
}

static void enter_tile(Game& g, int u, char tile) {
  auto& unit = g.abil->w.units[u];
  if (unit.dead) return;
  if (tile == '~') {
    unit.fx.cure("grid_acid");
    unit.fx.cure("grid_burn");
  }
  if (tile == 'A' && status_enabled(g, "tactics_acid_status") && unit.fx.apply("grid_acid"))
    g.happened("grid_acid_applied", unit.id);
  if (tile == 'f' && status_enabled(g, "tactics_fire_status") && unit.fx.apply("grid_burn"))
    g.happened("grid_burn_applied", unit.id);
}

std::vector<int> Tactics::terrain_targets(const Game& g, int u, const BattleCmd& command) {
  std::vector<int> targets;
  const auto& defs = g.abil->w.defs;
  if (Cards::owns(g, u) || !can_use_ability(g, u, command.id) || !defs.contains(command.id) ||
      defs[command.id].value("aim", "foe") != "foe") return targets;
  const auto& def = defs[command.id];
  const bool impact = def.value("grid_impact", false), flame = def.value("grid_flame", false);
  if (!impact && !flame) return targets;
  const auto source = pos(g, u);
  for (int i = 0; i < (int)T(g).map.size(); ++i) {
    const char kind = T(g).map[i];
    if (!(impact && (mountain(kind) || building(kind) || ice(kind) || reactive_tile(kind))) &&
        !(flame && status_enabled(g, "tactics_fire_status") && (kind == '.' || kind == 'F'))) continue;
    const int target = -2 - i;
    const auto tile = terrain_pos(g, target);
    if (tile != source && dist(source, tile) <= range_of(g, u, command.id) && !taken(g, tile, -1) &&
        sight(g, source, tile))
      targets.push_back(target);
  }
  return targets;
}

std::string Tactics::terrain_name(const Game& g, int target) {
  const auto p = terrain_pos(g, target);
  const char tile = cell(T(g), p);
  const char* name = building(tile) ? "BUILDING" : mountain(tile) ? "MOUNTAIN" : ice(tile) ? "ICE" : tile == 'F' ? "FOREST" : tile == 'S' ? "SAND" : "TILE";
  return std::string(name) + " @" +
         std::to_string(p.x) + "," + std::to_string(p.y);
}

static void resolve_hazard(Game& g, int target, char kind, int source = -1) {
  auto& world = g.abil->w;
  if (target < 0 || !hazard(kind) || safe_tile(kind, world.units[target])) return;
  const bool water = kind == '~';
  const auto rules = g.rec.find("tactics_deep_water");
  const auto cue = water ? (rules != g.rec.end() && rules->is_object() ?
      rules->value("cue", "swim_splash") : "swim_splash") : std::string();
  if (g.sfx && !cue.empty()) g.sfx(cue);
  Battle::say(g, Battle::name(g, target) + (water ? " splashes into deep water" : " falls into a chasm"));
  g.happened(water ? "grid_drowned" : "grid_chasm_fall", world.units[target].id);
  Abl::push(world, json::array({{{"change", "hp"}, {"op", "set"}, {"n", 0}, {"to", "chosen"}}}), -1, target, source);
  Abl::resolve(world);
}

static bool hit_building(Game& g, glm::ivec2 p) {
  auto& board = *g.tactics;
  const int index = p.y * board.w + p.x;
  auto& hp = board.building_hp[index];
  if (hp <= 0) return false;
  const auto defense = g.rec.find("tactics_building_defense");
  const double chance = defense != g.rec.end() && defense->is_object() ?
      std::clamp(defense->value("chance", 0.0), 0.0, 1.0) : 0.0;
  if (chance >= 1 || (chance > 0 && g.abil->w.rand01() < chance)) {
    Battle::say(g, "BUILDING RESISTS");
    g.happened("grid_building_resisted", "");
    return true;
  }
  if (!--hp) board.map[index] = '.';
  ++board.mission_building_hits;
  if (power_grid(g)) Ui::set(g, "grid_charge", std::max(0.0, Ui::value(g, "grid_charge") - 1));
  Battle::say(g, hp ? "BUILDING DAMAGED" : "BUILDING DESTROYED");
  g.happened("grid_building_hit", std::to_string(p.x) + "," + std::to_string(p.y));
  return true;
}

bool Tactics::hit_terrain(Game& g, int target, bool flame) {
  const auto p = target >= 0 ? pos(g, target) : terrain_pos(g, target);
  if (target == -1 || !inside(T(g), p)) return false;
  char& tile = g.tactics->map[p.y * T(g).w + p.x];
  const char before = tile;
  switch (before) {
    case 'B': return hit_building(g, p);
    case 'M': tile = 'm'; break;
    case 'm': tile = '.'; break;
    case 'I': tile = 'i'; break;
    case 'i': tile = '~'; break;
    case 'F': tile = 'f'; break;
    case 'S': tile = 's'; break;
    case '.':
      if (!flame || !status_enabled(g, "tactics_fire_status")) return false;
      tile = 'f';
      break;
    default: return false;
  }
  const char* cue = tile == 'f' ? "TILE IGNITES" : tile == 's' ? "SMOKE RISES" :
                    tile == 'm' ? "MOUNTAIN CRACKS" : tile == 'i' ? "ICE CRACKS" :
                    before == 'm' ? "MOUNTAIN BREAKS" : "ICE BREAKS";
  Battle::say(g, cue);
  g.happened("grid_terrain_hit", std::to_string(p.x) + "," + std::to_string(p.y));
  const int unit = occupant(g, p);
  if (unit >= 0) {
    enter_tile(g, unit, tile);
    if (before == 'i') resolve_hazard(g, unit, tile);
  }
  return true;
}

static glm::ivec2 push_direction(glm::ivec2 delta) {
  if (delta == glm::ivec2(0)) return {0, 0};
  return std::abs(delta.x) >= std::abs(delta.y) ?
      glm::ivec2(delta.x > 0 ? 1 : -1, 0) : glm::ivec2(0, delta.y > 0 ? 1 : -1);
}

static bool push_enabled(const Game& g) { return g.rec.value("tactics_push", json(true)) != false; }

static bool push_into_hazard(const Game& g, int attacker, int target, int cells) {
  const auto dir = push_direction(Tactics::pos(g, target) - Tactics::pos(g, attacker));
  if (!push_enabled(g) || dir == glm::ivec2(0)) return false;
  const auto& board = T(g);
  const auto& unit = g.abil->w.units[target];
  if (Abl::stacks(unit, "grid_frozen")) return false;
  auto tile = Tactics::pos(g, target);
  for (int i = 0; i < cells; ++i) {
    tile += dir;
    const char kind = cell(board, tile);
    if (taken(g, tile, target) || (!safe_tile(kind, unit) && !hazard(kind))) return false;
    if (hazard(kind) && !safe_tile(kind, unit)) return true;
  }
  return false;
}

void Tactics::push_from(Game& g, int attacker, int target, int cells) {
  if (!push_enabled(g) || target < 0 || target == attacker || cells <= 0 || g.abil->w.units[target].dead ||
      Abl::stacks(g.abil->w.units[target], "grid_frozen")) return;
  auto& board = *g.tactics;
  if (!inside(board, pos(g, attacker)) || !inside(board, pos(g, target))) return;
  auto& p = board.at[target];
  const auto origin = p;
  const auto dir = push_direction(p - pos(g, attacker));
  if (dir == glm::ivec2(0)) return;
  const auto collision = g.rec.find("tactics_push_collision");
  const double damage = collision != g.rec.end() && collision->is_object() ?
      std::clamp(collision->value("damage", 0.0), 0.0, 100.0) : 0.0;
  auto& world = g.abil->w;
  bool bump = false;
  for (int i = 0; i < cells; ++i) {
    const auto next = p + dir;
    if (!inside(board, next)) break;
    const int hit = occupant(g, next, target);
    const char kind = cell(board, next);
    if (hit < 0 && (safe_tile(kind, world.units[target]) || hazard(kind))) {
      p = next;
      if (!world.units[target].fx.cure("grid_web").empty())
        g.happened("grid_web_freed", world.units[target].id);
      enter_tile(g, target, kind);
      if (hazard(kind) && !safe_tile(kind, world.units[target])) {
        resolve_hazard(g, target, kind, attacker);
        break;
      }
      continue;
    }
    if (damage > 0) {
      bump = true;
      const auto impact = json::array({{{"damage", damage}}});
      Abl::push(world, impact, -1, target, attacker);
      if (hit >= 0) {
        Abl::push(world, impact, -1, hit, attacker);
      } else {
        const int index = next.y * board.w + next.x;
        if (mountain(kind) || building(kind)) {
          hit_terrain(g, -2 - index);
        } else if (!board.obstacle_hp.empty() && board.obstacle_hp[index] > 0) {
          board.obstacle_hp[index] = std::max(0.0, board.obstacle_hp[index] - damage);
          if (board.obstacle_hp[index] == 0) board.map[index] = '.';
        }
      }
      Abl::resolve(world);
      Battle::say(g, Battle::name(g, target) + " collides");
      g.happened("grid_push_collision", world.units[target].id);
    }
    break;
  }
  if (rule(g, "tactics_push") && (p != origin || bump)) board.pushes.push_back({origin, dir, 0.38f, bump});
  if (p != origin) g.happened("grid_pushed", world.units[target].id);
}

glm::ivec2 Tactics::intended_tile(const Game& g, const TacState::Intent& intent) {
  const auto origin = pos(g, intent.enemy);
  const auto target = rule(g, "tactics_relative_intents") ? origin + intent.offset : intent.target;
  const char tile = cell(T(g), target);
  const auto& defs = g.abil->w.defs;
  const auto def = defs.find(intent.ability);
  const bool terrain_impact = def != defs.end() && def->value("grid_impact", false);
  const bool targetable = !blocks_sight(tile) || (terrain_impact && (mountain(tile) || building(tile)));
  return targetable && sight(g, origin, target) ? target : glm::ivec2(-1);
}

void Tactics::prepare_enemy_intents(Game& g) {
  if (!g.tactics) return;
  auto& board = *g.tactics;
  board.intents.clear();
  if (!rule(g, "tactics_enemy_intents")) return;
  board.moved = false;
  auto& world = g.abil->w;
  for (int enemy : g.battle->order) {
    const auto& unit = world.units[enemy];
    if (unit.side == g.battle->side || !inside(board, pos(g, enemy))) continue;
    int target = -1;
    std::string why;
    auto commands = Battle::commands(g, enemy);
    int choice = plan(g, enemy, target, why);
    if (choice >= 0 && commands[choice].kind == "move" &&
        std::find(board.emerged.begin(), board.emerged.end(), enemy) == board.emerged.end()) {
      const int next = board.plan_cell;
      board.at[enemy] = {next % board.w, next / board.w};
      enter_tile(g, enemy, cell(board, board.at[enemy]));
      commands = Battle::commands(g, enemy);
      choice = plan(g, enemy, target, why);
    }
    if (choice < 0 || target == -1 || commands[choice].kind != "ability" ||
        (target >= 0 && world.units[target].side == unit.side)) continue;
    const auto tile = target >= 0 ? pos(g, target) : terrain_pos(g, target);
    board.intents.push_back({enemy, commands[choice].id, tile, tile - pos(g, enemy)});
    g.happened("tile_warning", unit.id);
  }
}

bool Tactics::execute_enemy_intent(Game& g, int enemy) {
  if (!rule(g, "tactics_enemy_intents")) return false;
  auto& intents = g.tactics->intents;
  const auto entry = std::find_if(intents.begin(), intents.end(), [enemy](const auto& i) { return i.enemy == enemy; });
  if (entry == intents.end()) return true;
  const auto intent = *entry;
  intents.erase(entry);
  if (!can_use_ability(g, enemy, intent.ability)) {
    const bool smoke = cell(T(g), pos(g, enemy)) == 's' && rule(g, "tactics_smoke_status");
    Battle::say(g, Battle::name(g, enemy) + (smoke ? " cannot attack from smoke" : " cannot carry out its attack"));
    if (smoke) g.happened("grid_smoke_blocked", g.abil->w.units[enemy].id);
    return true;
  }
  auto& world = g.abil->w;
  const auto tile = intended_tile(g, intent);
  if (inside(T(g), tile)) {
    for (int target = 0; target < (int)world.units.size(); ++target) {
      if (world.units[target].dead || pos(g, target) != tile ||
          (world.units[enemy].side == world.units[target].side && !rule(g, "tactics_enemy_friendly_fire"))) continue;
      const bool frozen = Abl::stacks(world.units[target], "grid_frozen") > 0;
      cover(g, enemy, target, true);
      const bool used = Abl::use(world, enemy, intent.ability, target);
      if (used) Abl::resolve(world);
      cover(g, enemy, target, false);
      if (used) {
        const auto& def = world.defs[intent.ability];
        const bool flame = def.value("grid_flame", false);
        if (def.value("grid_impact", false) || flame) hit_terrain(g, target, flame);
        const int push = def.value("grid_push", 0);
        if (!frozen) push_from(g, enemy, target, push);
        Battle::say(g, Battle::name(g, enemy) + " strikes " + Battle::name(g, target));
        g.happened("tile_struck", world.units[enemy].id);
        return true;
      }
      break;
    }
    if (occupant(g, tile) < 0) {
      const int target = -2 - (tile.y * T(g).w + tile.x);
      const int previous_acts = g.battle->acts;
      Battle::act(g, enemy, {"", "", "ability", intent.ability}, target);
      if (g.battle->acts < previous_acts) {
        g.happened("tile_struck", world.units[enemy].id);
        return true;
      }
    }
  }
  Battle::say(g, Battle::name(g, enemy) + " misses its marked tile");
  g.happened("tile_missed", world.units[enemy].id);
  return true;
}

static int intent_order(const Game& g, int enemy) {
  int number = 0;
  for (int unit : g.battle->order) {
    if (g.abil->w.units[unit].side == g.battle->side) continue;
    ++number;
    if (unit == enemy) return number;
  }
  return 0;
}

void Tactics::filter(Game& g, int u, const BattleCmd& c, std::vector<int>& ts) {
  if (g.abil->w.defs.contains(c.id) && g.abil->w.defs[c.id].value("aim", "foe") == "none") return;
  std::erase_if(ts, [&](int t) { return !can_hit(g, u, t, c.id); });
}

void Tactics::commands(Game& g, int u, std::vector<BattleCmd>& cmds) {
  for (auto& c : cmds) {
    if (c.kind != "ability" || !c.on) continue;
    if (!can_use_ability(g, u, c.id)) c.on = false;
    else if (Battle::needs_target(g, c))
      c.on = !Battle::targets(g, u, c).empty() || !terrain_targets(g, u, c).empty();
  }
  if (cell(T(g), pos(g, u)) == 's' && rule(g, "tactics_smoke_status") &&
      std::none_of(cmds.begin(), cmds.end(), [](const auto& c) { return c.kind == "end"; }))
    cmds.push_back({"END TURN", "", "end", ""});
  cmds.insert(cmds.begin(), BattleCmd{"MOVE", "", "move", "", !reach(g, u).empty()});
}

void Tactics::cover(Game& g, int u, int tgt, bool on) {
  if (tgt < 0 || !covered(g, u, tgt)) return;
  auto& base = g.abil->w.units[tgt].fx.base;
  base["taken"] += on ? -g.tactics->cut : g.tactics->cut;
  if (!on && std::abs(base["taken"]) < 1e-9) base.erase("taken");
}

bool Tactics::move(Game& g, int u, int c) {
  std::vector<int> r = reach(g, u);
  if (std::find(r.begin(), r.end(), c) == r.end()) return false;
  TacState& t = *g.tactics;
  int n = dist(t.at[u], glm::ivec2(c % t.w, c / t.w));
  t.at[u] = glm::ivec2(c % t.w, c / t.w);
  enter_tile(g, u, cell(t, t.at[u]));
  if (move_then_act(g)) t.moved = true;
  if (g.abil->w.units[u].side == g.battle->side) Ui::set(g, "cells_moved", Ui::value(g, "cells_moved") + n); // the player's side only
  Battle::say(g, Battle::name(g, u) + " moves" + where(g, u));
  return true;
}

std::string Tactics::where(const Game& g, int u) {
  glm::ivec2 p = pos(g, u);
  if (!inside(T(g), p)) return "";
  std::string label = " @" + std::to_string(p.x) + "," + std::to_string(p.y);
  const auto& unit = g.abil->w.units[u];
  const int capacity = weapon_capacity(g, unit);
  if (capacity) label += " W " + std::to_string(weapons_equipped(g, u)) + "/" + std::to_string(capacity);
  if (const auto* pilot = pilot_profile(g, unit.id)) {
    label += " " + pilot->value("name", unit.id);
    if (pilot_xp_rules(g)) label += " XP " + Ui::num(Ui::value(g, "grid_pilot_xp_" + unit.id));
  }
  const int order = ordered_enemy_phase(g) ? intent_order(g, u) : 0;
  if (order) label += " #" + std::to_string(order);
  for (const auto& intent : T(g).intents) {
    if (intent.enemy != u) continue;
    const auto tile = intended_tile(g, intent);
    if (inside(T(g), tile)) label += " >" + std::to_string(tile.x) + "," + std::to_string(tile.y);
  }
  return label;
}

void Tactics::open_grid(Game& g, int u) {
  const TacState& t = T(g);
  std::vector<int> r = reach(g, u);
  std::vector<Ui::MenuItem> items;
  for (int i = 0; i < t.w * t.h; i++) {
    glm::ivec2 c(i % t.w, i / t.w);
    std::string mark(1, t.map[i]);
    for (int k = 0; k < (int)t.at.size(); k++)
      if (!g.abil->w.units[k].dead && t.at[k] == c) {
        std::string n = Battle::name(g, k);
        mark = g.abil->w.units[k].side == g.battle->side ? n.substr(0, 1) : to_lower(n.substr(0, 1));
      }
    for (const auto& intent : t.intents)
      if (!g.abil->w.units[intent.enemy].dead && intended_tile(g, intent) == c) { mark += "!"; break; }
    for (const auto& spawn : t.reinforcements)
      if (marked(g, spawn) && spawn.cell == c) { mark += "~"; break; }
    bool to = std::find(r.begin(), r.end(), i) != r.end() || c == t.at[u];
    items.push_back({mark, "", "", nullptr, to});
  }
  int here = t.at[u].y * t.w + t.at[u].x;
  Ui::open(g, {"MOVE " + Battle::name(g, u), "", items, t.w, here,
               [u, here](Game& g, int i) {
                 if (i == here) return Ui::close(g); // its own cell: back to the commands
                 Battle::act(g, u, {"MOVE", "", "move", std::to_string(i)}, -1), Battle::close(g);
               },
               [u, here](Game& g, std::string& why) {
                 int tgt;
                 Battle::plan(g, u, tgt, why);
                 return g.tactics->plan_cell >= 0 ? g.tactics->plan_cell : here; // the plan is no move now: back
               }});
}

// ---------- the planner: the AI side's turn and the auto-player's ----------
int Tactics::plan(Game& g, int u, int& tgt, std::string& why) {
  TacState& t = *g.tactics;
  AbWorld& w = g.abil->w;
  std::vector<BattleCmd> cmds = Battle::commands(g, u);
  int best = -1, mv = -1, end = -1, own = -1; // own: the best aimed at nobody (a guard), used only when no move helps
  double bs = -1e18, os = 0;
  tgt = -1, t.plan_cell = -1;
  for (int i = 0; i < (int)cmds.size(); i++) {
    const BattleCmd& c = cmds[i];
    if (c.kind == "move" && c.on) mv = i;
    if (c.kind == "end") end = i;
    if (c.kind != "ability" || !c.on) continue;
    std::vector<int> ts = Battle::needs_target(g, c) ? Battle::targets(g, u, c) : std::vector<int>{-1};
    for (int k : ts) {
      cover(g, u, k, true);
      double s = Abl::score(w, u, c.id, k);
      cover(g, u, k, false);
      const int push = w.defs[c.id].value("grid_push", 0);
      if (k >= 0 && push > 0 && push_into_hazard(g, u, k, push))
        s += (w.units[u].side == w.units[k].side ? -1 : 1) * w.units[k].v("hp");
      if (k < 0 && s > os) os = s, own = i;
      else if (k >= 0 && s > bs) bs = s, best = i, tgt = k;
    }
  }
  if (best >= 0 && bs > 0) return why = "use " + cmds[best].text + (tgt >= 0 ? " on " + Battle::name(g, tgt) + (covered(g, u, tgt) ? " (in cover)" : "") : "") + " (it scores " + Ui::num(bs) + " simulated)", best;
  if (w.units[u].side != g.battle->side) {
    for (int i = 0; i < (int)cmds.size(); ++i) {
      if (cmds[i].kind != "ability" || !cmds[i].on) continue;
      for (int tile : terrain_targets(g, u, cmds[i])) {
        if (!building(cell(t, terrain_pos(g, tile)))) continue;
        tgt = tile;
        why = "target " + terrain_name(g, tile);
        return i;
      }
    }
  }
  if (mv >= 0) { // a cell to attack from next, in cover, nearest a foe
    glm::ivec2 home = t.at[u];
    const auto& reinforcement_rules = g.rec.value("tactics_reinforcements", json(false));
    const double block_bonus = reinforcement_rules.is_object() && w.units[u].side == g.battle->side &&
        w.units[u].v("hp") > reinforcement_rules.value("block_damage", 1.0) ?
        std::clamp(reinforcement_rules.value("block_priority", 0.0), 0.0, 50.0) : 0.0;
    double cs = -1e18;
    std::vector<int> cells = reach(g, u);
    cells.insert(cells.begin(), home.y * t.w + home.x); // staying counts: a better cell must beat it
    for (int c : cells) {
      t.at[u] = glm::ivec2(c % t.w, c / t.w);
      double s = 0, nearest = 1e9;
      for (int k = 0; k < (int)w.units.size(); k++) {
        if (w.units[k].dead || w.units[k].side == w.units[u].side || !w.units[k].vals.count("hp")) continue;
        nearest = std::min(nearest, (double)dist(t.at[u], t.at[k]));
        for (auto& id : w.units[u].piles[g.battle->spec.value("commands", "skills")])
          if (w.defs.contains(id) && w.defs[id].value("aim", "foe") == "foe" && can_hit(g, u, k, id)) s = std::max(s, 100.0);
        if (covered(g, k, u)) s += 5;
      }
      if (block_bonus > 0 && std::any_of(t.reinforcements.begin(), t.reinforcements.end(), [&](const auto& spawn) {
            return marked(g, spawn) && spawn.cell == t.at[u];
          }))
        s += block_bonus;
      s -= nearest;
      if (s > cs) cs = s, t.plan_cell = c;
    }
    t.at[u] = home;
    if (t.plan_cell == cells[0]) t.plan_cell = -1;
    if (t.plan_cell >= 0) return why = "move to " + std::to_string(t.plan_cell % t.w) + "," + std::to_string(t.plan_cell / t.w) + (cs >= 100 ? " to attack from there" : " toward the nearest foe"), mv;
  }
  for (int i = 0; i < (int)cmds.size(); ++i) {
    if (cmds[i].kind != "ability" || !cmds[i].on) continue;
    for (int tile : terrain_targets(g, u, cmds[i])) {
      if (!mountain(cell(t, terrain_pos(g, tile)))) continue;
      tgt = tile;
      why = "clear " + terrain_name(g, tile);
      return i;
    }
  }
  if (own >= 0) return tgt = -1, why = "use " + cmds[own].text + " (it scores " + Ui::num(os) + " simulated)", own;
  if (end >= 0) return why = "end the turn: no move or attack helps", end;
  return why = "wait", -1;
}

void Tactics::tick(Game& g, float delta) {
  if (!g.tactics) return;
  for (auto& effect : g.tactics->defeats) effect.age += delta;
  std::erase_if(g.tactics->defeats, [](const auto& effect) { return effect.age >= effect.duration; });
  for (auto& cue : g.tactics->pushes) cue.remaining -= delta;
  std::erase_if(g.tactics->pushes, [](const auto& cue) { return cue.remaining <= 0; });
}

void Tactics::draw(const Game& g, UiCanvas& cv) {
  if (!g.tactics || !g.battle || !g.abil || g.state != "play" ||
      !spec(g).value("overview", false)) return;
  const auto& board = T(g);
  const float tile = std::min((cv.w * 0.29f - 8) / board.w, (cv.h - 30.0f) / board.h);
  if (tile < 3) return;
  const glm::vec2 at(5, (cv.h - tile * board.h) * 0.5f);
  for (int y = 0; y < board.h; ++y)
    for (int x = 0; x < board.w; ++x) {
      const int index = y * board.w + x;
      const bool destructible = !board.obstacle_hp.empty() && board.obstacle_hp[index] > 0;
      const auto color = destructible ? glm::vec3(0.49f, 0.38f, 0.24f) :
                         board.map[index] == 'B' ? glm::vec3(0.20f, 0.41f, 0.49f) :
                         board.map[index] == 'F' ? glm::vec3(0.16f, 0.39f, 0.22f) :
                         board.map[index] == 'f' ? glm::vec3(0.8f, 0.31f, 0.14f) :
                         board.map[index] == 'S' ? glm::vec3(0.58f, 0.43f, 0.27f) :
                         board.map[index] == 's' ? glm::vec3(0.40f, 0.39f, 0.47f) :
                         board.map[index] == 'A' ? glm::vec3(0.45f, 0.62f, 0.19f) :
                         board.map[index] == 'M' ? glm::vec3(0.48f, 0.43f, 0.36f) :
                         board.map[index] == 'm' ? glm::vec3(0.67f, 0.48f, 0.34f) :
                         board.map[index] == 'I' ? glm::vec3(0.50f, 0.77f, 0.82f) :
                         board.map[index] == 'i' ? glm::vec3(0.39f, 0.66f, 0.78f) :
                         board.map[index] == '~' ? glm::vec3(0.13f, 0.44f, 0.66f) :
                         board.map[index] == 'O' ? glm::vec3(0.07f, 0.08f, 0.12f) :
                         cell(board, {x, y}) == '#' ? glm::vec3(0.36f, 0.34f, 0.32f) :
                         cell(board, {x, y}) == '+' ? glm::vec3(0.29f, 0.36f, 0.27f) : glm::vec3(0.13f, 0.23f, 0.25f);
      const auto p = at + glm::vec2(x, y) * tile;
      Ui::fill(cv, p.x, p.y, tile - 1, tile - 1, glm::vec4(color, 1));
      if (building(board.map[index]))
        for (int light = 0; light < board.building_hp[index]; ++light)
          Ui::fill(cv, p.x + tile * (0.23f + light * 0.28f), p.y + tile * 0.36f,
                   tile * 0.16f, tile * 0.23f, {1, 0.88f, 0.45f, 1});
    }
  if (const auto* grid = power_grid(g)) {
    const int maximum = std::clamp(grid->value("max", 7), 1, 20);
    const int charge = std::clamp((int)Ui::value(g, "grid_charge"), 0, maximum);
    const float pip = tile * board.w / maximum;
    const float y = std::max(5.0f, at.y - 13);
    for (int i = 0; i < maximum; ++i)
      Ui::fill(cv, at.x + i * pip, y, std::max(1.0f, pip - 2), 3,
               i < charge ? glm::vec4(0.99f, 0.69f, 0.29f, 1) : glm::vec4(0.31f, 0.33f, 0.41f, 1));
    if (const auto defense = g.rec.find("tactics_building_defense"); defense != g.rec.end() && defense->is_object()) {
      const int chance = (int)std::lround(std::clamp(defense->value("chance", 0.0), 0.0, 1.0) * 100);
      Ui::text(cv, at.x, y - 8, "DEFENSE " + std::to_string(chance) + "%", {0.89f, 0.85f, 0.65f, 1}, 6);
    }
  }
  for (const auto& intent : board.intents) {
    if (g.abil->w.units[intent.enemy].dead) continue;
    const auto target = intended_tile(g, intent);
    if (!inside(board, target)) continue;
    const auto p = at + glm::vec2(target) * tile;
    Ui::fill(cv, p.x, p.y, tile - 1, tile - 1, {0.72f, 0.16f, 0.18f, 1});
  }
  for (int i = 0; i < (int)g.abil->w.units.size(); ++i) {
    const auto& unit = g.abil->w.units[i];
    const auto cell = pos(g, i);
    if (!inside(board, cell)) continue;
    const auto p = at + glm::vec2(cell) * tile + tile * 0.21f;
    if (unit.dead) {
      if (unit.side == g.battle->side && g.rec.value("tactics_unit_disabled", json(false)).is_object())
        Ui::fill(cv, p.x, p.y + tile * 0.32f, tile * 0.52f, tile * 0.16f, {0.42f, 0.47f, 0.51f, 1});
      continue;
    }
    const glm::vec4 colour = unit.side == g.battle->side ? glm::vec4(0.4f, 0.82f, 0.88f, 1) : glm::vec4(0.95f, 0.56f, 0.33f, 1);
    Ui::fill(cv, p.x, p.y, tile * 0.52f, tile * 0.52f, colour);
    if (const auto* pilot = pilot_profile(g, unit.id)) {
      Ui::fill(cv, p.x + tile * 0.34f, p.y, tile * 0.17f, tile * 0.17f,
               glm::vec4(hex_colour(pilot->value("colour", "#ffe2a0")), 1));
      if (pilot_xp_rules(g)) {
        const int xp = (int)Ui::value(g, "grid_pilot_xp_" + unit.id);
        int next = 0, previous = 0;
        for (const auto& level : pilot->value("levels", json::array())) {
          if (!level.is_object()) continue;
          const int threshold = level.value("xp", 1);
          if (threshold > xp && (next == 0 || threshold < next)) next = threshold;
          if (threshold <= xp) previous = std::max(previous, threshold);
        }
        const float fill = next > previous ? (float)(xp - previous) / (next - previous) : 1.0f;
        Ui::fill(cv, p.x, p.y + tile * 0.40f, tile * 0.52f * fill, 1, {0.98f, 0.74f, 0.27f, 1});
      }
    }
    if (unit.fx.get("armour_flat") > 0)
      Ui::fill(cv, p.x, p.y, tile * 0.22f, tile * 0.17f, {0.94f, 0.94f, 0.95f, 1});
    if (rule(g, "tactics_health_pips")) {
      const int total = std::clamp((int)unit.v("max_hp"), 0, 12);
      const int current = std::clamp((int)unit.v("hp"), 0, total);
      if (total > 0) {
        const float spacing = tile * 0.8f / total;
        for (int hp = 0; hp < total; ++hp)
          Ui::fill(cv, p.x - tile * 0.11f + hp * spacing, p.y + tile * 0.61f,
                   std::max(1.0f, spacing - 1), std::max(1.0f, tile * 0.08f),
                   hp < current ? glm::vec4(0.90f, 0.98f, 0.72f, 1) : glm::vec4(0.21f, 0.24f, 0.24f, 1));
      }
    }
    if (Abl::stacks(unit, "grid_hit_shield"))
      Ui::bar(cv, p.x - tile * 0.08f, p.y - tile * 0.10f, tile * 0.68f, tile * 0.12f, 1, {0.66f, 0.9f, 1, 1});
    if (Abl::stacks(unit, "grid_frozen"))
      Ui::fill(cv, p.x, p.y, tile * 0.52f, tile * 0.52f, {0.73f, 0.95f, 1, 1});
    if (webbed(g.abil->w, unit)) {
      Ui::fill(cv, p.x, p.y + tile * 0.21f, tile * 0.52f, 1, {0.93f, 0.84f, 0.97f, 1});
      Ui::fill(cv, p.x + tile * 0.23f, p.y, 1, tile * 0.52f, {0.93f, 0.84f, 0.97f, 1});
    }
    if (Abl::stacks(unit, "grid_burn"))
      Ui::fill(cv, p.x, p.y, tile * 0.15f, tile * 0.35f, {1, 0.37f, 0.14f, 1});
    if (Abl::stacks(unit, "grid_acid"))
      Ui::fill(cv, p.x + tile * 0.34f, p.y, tile * 0.15f, tile * 0.35f, {0.48f, 1, 0.23f, 1});
  }
  for (const auto& spawn : board.reinforcements) {
    if (!marked(g, spawn)) continue;
    const auto p = at + glm::vec2(spawn.cell) * tile;
    Ui::fill(cv, p.x, p.y + tile - 3, tile - 1, 2, {0.9f, 0.47f, 0.92f, 1});
    const float bubble = std::max(1.0f, tile * 0.17f);
    for (int i = 0; i < 3; ++i)
      Ui::fill(cv, p.x + tile * (0.13f + i * 0.25f), p.y + tile * (0.14f + (i % 2) * 0.14f),
               bubble, bubble, {0.9f, 0.47f, 0.92f, 1});
  }
  for (const auto& intent : board.intents) {
    if (g.abil->w.units[intent.enemy].dead) continue;
    const auto target = intended_tile(g, intent), origin = pos(g, intent.enemy);
    if (!inside(board, target)) continue;
    const auto p = at + glm::vec2(origin) * tile;
    const auto d = target - origin;
    const char* arrow = std::abs(d.x) >= std::abs(d.y) ? (d.x > 0 ? ">" : "<") : (d.y > 0 ? "V" : "^");
    Ui::text(cv, p.x, p.y, arrow, {0.33f, 0.05f, 0.07f, 1}, std::max(3, (int)(tile * 0.60f)), 1, tile);
  }
  for (const auto& cue : board.pushes) {
    const auto p = at + glm::vec2(cue.cell) * tile;
    const char* arrow = cue.direction.x ? (cue.direction.x > 0 ? ">" : "<") : (cue.direction.y > 0 ? "V" : "^");
    const glm::vec4 colour = cue.bump ? glm::vec4(1, 0.51f, 0.43f, 1) : glm::vec4(1, 0.94f, 0.67f, 1);
    Ui::text(cv, p.x, p.y + tile * 0.12f, arrow, colour, std::max(3, (int)(tile * 0.58f)), 1, tile);
  }
  if (has_attack_order_view(g) && g.battle->phase == "turn" && !g.pause_on) {
    if (!g.ai && g.held("attack_order")) {
      for (const auto& intent : board.intents) {
        if (g.abil->w.units[intent.enemy].dead || !inside(board, intended_tile(g, intent))) continue;
        const auto p = at + glm::vec2(pos(g, intent.enemy)) * tile;
        Ui::text(cv, p.x, p.y, std::to_string(intent_order(g, intent.enemy)), {1, 0.97f, 0.8f, 1},
                 std::max(3, (int)(tile * 0.62f)), 1, tile);
      }
    }
    Ui::text(cv, at.x, at.y + tile * board.h + 2, "HOLD " + g.key_name("attack_order") + " FOR ORDER",
             {0.88f, 0.88f, 0.78f, 1}, 6);
  }
  for (const auto& effect : board.defeats) {
    const auto center = at + (glm::vec2(effect.cell) + glm::vec2(0.5f)) * tile;
    const float progress = (float)(effect.age / effect.duration);
    for (int i = 0; i < effect.pieces; ++i) {
      const float angle = i * 6.2831853f / effect.pieces;
      const auto p = center + glm::vec2(cosf(angle), sinf(angle)) * (tile * (0.15f + progress * 0.55f));
      const float size = std::max(1.0f, tile * 0.23f * (1.0f - progress));
      Ui::fill(cv, p.x, p.y, size, size, glm::vec4(effect.colour, 1));
    }
  }
}

static void deterministic_targets(json& node) {
  if (node.is_object()) {
    const auto target = node.find("to");
    if (target != node.end() && *target == "random") *target = "chosen";
  }
  if (node.is_object() || node.is_array())
    for (auto& child : node) deterministic_targets(child);
}

static void setup_grid_unit(Game& g, AbUnit& unit) {
  const auto armour = g.rec.find("tactics_armour");
  if (armour != g.rec.end() && armour->is_object() && unit.v("armoured") > 0)
    unit.fx.base["armour_flat"] = std::clamp(armour->value("reduction", 1.0), 0.0, 20.0);
  const int capacity = weapon_capacity(g, unit);
  if (capacity > 0) {
    const auto skills = unit.piles.find(g.battle->spec.value("commands", "skills"));
    if (skills != unit.piles.end()) {
      int kept = 0;
      std::erase_if(skills->second, [&](const auto& id) { return weapon(g.abil->w, id) && ++kept > capacity; });
    }
  }
}

void Tactics::setup(Game& g) {
  g.tactics = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("tactics") || !g.rec["tactics"].is_object() || !g.abil) return;
  const json& s = g.rec["tactics"];
  auto t = std::make_shared<TacState>();
  json mission = json::object();
  const auto grid = g.rec.find("tactics_power_grid");
  if (grid != g.rec.end() && grid->is_object()) {
    auto& ui = Ui::of(g);
    if (!ui.vars.contains("grid_charge")) {
      const int maximum = std::clamp(grid->value("max", 7), 1, 20);
      Ui::set(g, "grid_charge", std::clamp(grid->value("start", 5), 0, maximum));
      Ui::set(g, "grid_mission", 0);
    }
    const auto missions = grid->value("missions", json::array());
    const int index = (int)Ui::value(g, "grid_mission") - 1;
    if (missions.is_array() && index >= 0 && index < (int)missions.size() && missions[index].is_object())
      mission = missions[index];
  }
  json size = s.value("size", json{8, 6});
  t->w = std::clamp(size[0].get<int>(), 2, 16), t->h = std::clamp(size[1].get<int>(), 2, 12), t->cut = s.value("cover_cut", 0.5);
  t->map.assign(t->w * t->h, '.');
  for (auto [key, ch] : {std::pair<const char*, char>{"walls", '#'}, {"cover", '+'}})
    for (auto& c : s.value(key, json::array()))
      if (c.size() == 2 && inside(*t, {c[0].get<int>(), c[1].get<int>()})) t->map[c[1].get<int>() * t->w + c[0].get<int>()] = ch;
  for (const auto& [key, kind] : {std::pair<const char*, char>{"tactics_deep_water", '~'}, {"tactics_chasms", 'O'},
                                  {"tactics_mountains", 'M'}, {"tactics_ice", 'I'}, {"tactics_forest", 'F'},
                                  {"tactics_sand", 'S'}, {"tactics_acid_pools", 'A'}, {"tactics_initial_smoke", 's'}}) {
    const auto rules = g.rec.find(key);
    if (rules == g.rec.end() || !rules->is_object()) continue;
    for (const auto& tile : rules->value("tiles", json::array())) {
      const auto p = record_tile(*t, tile);
      if (cell(*t, p) == '.') t->map[p.y * t->w + p.x] = kind;
    }
  }
  const auto collision = g.rec.find("tactics_push_collision");
  if (collision != g.rec.end() && collision->is_object()) {
    t->obstacle_hp.resize(t->map.size(), 0.0);
    for (const auto& obstacle : collision->value("obstacles", json::array())) {
      if (!obstacle.is_object()) continue;
      const auto p = record_tile(*t, obstacle.value("at", json::array()));
      const auto kind = cell(*t, p);
      if (!inside(*t, p) || (kind != '.' && kind != '#' && kind != '+')) continue;
      const double hp = std::clamp(obstacle.value("hp", 1.0), 1.0, 100.0);
      const int index = p.y * t->w + p.x;
      t->map[index] = '#';
      t->obstacle_hp[index] = hp;
    }
  }
  const auto structures = g.rec.find("tactics_buildings");
  if (structures != g.rec.end() && structures->is_object()) {
    t->building_hp.assign(t->map.size(), 0);
    t->building_population.assign(t->map.size(), 0);
    for (const auto& spec : mission.value("buildings", structures->value("tiles", json::array()))) {
      if (!spec.is_object()) continue;
      const auto tile = record_tile(*t, spec.value("at", json::array()));
      if (cell(*t, tile) != '.') continue;
      const int index = tile.y * t->w + tile.x;
      t->building_hp[index] = std::clamp(spec.value("hp", 1), 1, 9);
      t->building_population[index] = std::clamp(spec.value("population", 0), 0, 10000);
      t->map[index] = 'B';
    }
  }
  auto& w = g.abil->w;
  if (g.rec.value("tactics_certain_attacks", json(false)) == true) {
    deterministic_targets(w.defs);
    deterministic_targets(w.hooks);
    deterministic_targets(w.templates);
    for (auto& unit : w.units) deterministic_targets(unit.hooks);
  }
  const auto limits = g.rec.find("tactics_weapon_damage");
  if (limits != g.rec.end() && limits->is_object()) {
    const double least = std::clamp(limits->value("min", 1.0), 0.0, 100.0);
    const double most = std::clamp(limits->value("max", 5.0), least, 100.0);
    for (auto& def : w.defs) {
      const auto steps = def.find("do");
      if (steps == def.end() || !steps->is_array()) continue;
      for (auto& step : *steps) {
        if (!step.is_object() || !step.value("weapon", true)) continue;
        const auto damage = step.find("damage");
        if (damage != step.end() && damage->is_number() && damage->get<double>() > 0)
          *damage = std::clamp(damage->get<double>(), least, most);
      }
    }
  }
  json at = s.value("at", json::object());
  if (const auto positions = mission.find("at"); positions != mission.end() && positions->is_object())
    at.update(*positions);
  int row[2] = {0, 0};
  int side = g.rec.contains("battle") && g.rec["battle"].is_object() ? g.rec["battle"].value("side", 0) : 0;
  for (int i = 0; i < (int)w.units.size(); i++) {
    const std::string& id = w.units[i].id;
    if (at.contains(id) && at[id].size() == 2) t->at.push_back({at[id][0].get<int>(), at[id][1].get<int>()});
    else { // the player's side down the left column, the rest down the right
      int k = w.units[i].side == side ? 0 : 1;
      t->at.push_back({k ? t->w - 1 : 0, std::min(row[k]++, t->h - 1)});
    }
  }
  const auto schedule = g.rec.find("tactics_reinforcements");
  if (schedule != g.rec.end() && schedule->is_object()) {
    for (const auto& entry : schedule->value("schedule", json::array())) {
      if (!entry.is_object()) continue;
      const auto tile = entry.value("at", json::array());
      const auto kind = entry.value("kind", std::string());
      const auto id = entry.value("id", std::string());
      const auto def = w.templates.find(kind);
      if (id.empty() || w.find(id) >= 0 || def == w.templates.end() || !def->is_object() ||
          def->value("side", 0) == side || (*def).value("vals", json::object()).value("hp", 0.0) <= 0)
        continue;
      if (std::any_of(t->reinforcements.begin(), t->reinforcements.end(),
                      [&](const auto& spawn) { return spawn.id == id; }))
        continue;
      const auto p = record_tile(*t, tile);
      if (cell(*t, p) != '.') continue;
      const int warn_round = std::clamp(entry.value("after_round", 1), 0, 98) + 1;
      t->reinforcements.push_back({p, id, kind, warn_round, warn_round + 1});
    }
  }
  g.tactics = t;
  for (auto& unit : w.units) setup_grid_unit(g, unit);
  if (const auto* stock = island_stock(g)) {
    for (const auto& [id, offer] : stock->items())
      if (offer.is_object() && offer.value("kind", "") == "weapon" && Ui::value(g, "grid_weapon_" + id) > 0)
        give_weapon(g, offer);
  }
  const auto reactor = g.rec.find("tactics_reactor");
  if (reactor != g.rec.end() && reactor->is_object() && !Ui::of(g).vars.contains("grid_cores"))
    Ui::set(g, "grid_cores", std::clamp(reactor->value("start_cores", 0), 0, 99));
  const auto upgrades = reactor_options(g);
  for (const auto& [id, option] : upgrades.items())
    apply_upgrade(g, option, (int)Ui::value(g, "grid_upgrade_" + id), false);
  for (auto& unit : w.units) {
    if (unit.side != g.battle->side) continue;
    if (const auto* pilot = pilot_profile(g, unit.id)) {
      pilot_skill(g, unit, pilot->value("passive", json::object()));
      if (pilot_xp_rules(g))
        pilot_levels(g, unit, *pilot, -1, (int)Ui::value(g, "grid_pilot_xp_" + unit.id));
    }
  }
  const auto fire = g.rec.find("tactics_fire_status"), acid = g.rec.find("tactics_acid_status");
  if (fire != g.rec.end() && fire->is_object())
    w.book->add("grid_burn", {{"hp", -std::clamp(fire->value("damage", 1.0), 0.0, 100.0)}, {"harm", true},
                            {"every", 1}, {"secs", std::clamp(fire->value("turns", 3), 1, 999)}, {"flames", true}});
  if (acid != g.rec.end() && acid->is_object())
    w.book->add("grid_acid", {{"stat", "taken_weapon"}, {"mag", std::clamp(acid->value("factor", 2.0), 1.0, 10.0) - 1},
                            {"harm", true}, {"secs", 1e9}});
  if (rule(g, "tactics_hit_shields"))
    w.book->add("grid_hit_shield", {{"secs", 1e9}});
  if (rule(g, "tactics_freeze_status"))
    w.book->add("grid_frozen", {{"stat", "stun"}, {"mag", 1}, {"harm", true}, {"secs", 1e9}});
  if (rule(g, "tactics_web_status"))
    w.book->add("grid_web", {{"harm", true}, {"secs", 1e9}, {"stack", "independent"}, {"max_stacks", 8}});
  for (int i = 0; i < (int)t->at.size(); ++i) enter_tile(g, i, cell(*t, t->at[i]));
  g.happened.add("grid_enemy_defeat", [&g](const std::string& event, const std::string& detail) {
    if (!g.tactics || !g.abil || !g.battle) return;
    if (event == "grid_ice_break" || event == "grid_shield_break") {
      Battle::say(g, detail + (event == "grid_ice_break" ? "'S ICE BREAKS" : "'S SHIELD BREAKS"));
      return;
    }
    if (event == "defeat_credit" && g.battle->phase == "turn") {
      earn_pilot_xp(g, detail);
      return;
    }
    if (event != "defeated") return;
    for (auto& unit : g.abil->w.units)
      if (Abl::stacks(unit, "grid_web") && !webbed(g.abil->w, unit)) unit.fx.cure("grid_web");
    const int unit = g.abil->w.find(detail);
    if (unit < 0) return;
    if (g.abil->w.units[unit].side == g.battle->side) {
      const auto rules = g.rec.find("tactics_unit_disabled");
      if (rules != g.rec.end() && rules->is_object()) {
        g.happened("grid_unit_disabled", detail);
        const double risk = std::clamp(rules->value("pilot_loss", 0.0), 0.0, 1.0);
        if (pilot_profile(g, detail) && (risk >= 1 || (risk > 0 && g.abil->w.rand01() < risk))) {
          Ui::set(g, "grid_pilot_lost_" + detail, 1);
          g.happened("grid_pilot_lost", detail);
        }
      }
      return;
    }
    if (g.battle->phase == "turn") ++g.tactics->mission_enemy_defeats;
    const auto effect = g.rec.find("enemy_death_effects");
    if (effect == g.rec.end() || !effect->is_object()) return;
    const auto tile = pos(g, unit);
    if (!inside(T(g), tile)) return;
    const double duration = std::clamp(effect->value("duration", 0.5), 0.08, 4.0);
    const int pieces = std::clamp(effect->value("particles", 8), 1, 24);
    g.tactics->defeats.push_back({tile, 0, duration, hex_colour(effect->value("colour", "#ffd080")), pieces});
    if (g.sfx) g.sfx(effect->value("cue", "enemy_die"));
  });
}

static const bool registered_tactics_board = (Ui::mod({{}, {}, Tactics::draw, {}}), true);
