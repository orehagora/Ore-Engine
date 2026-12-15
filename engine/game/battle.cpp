// Base turn_based_battle_loop (battle.h): speed order, turns and actions, the command and target panels, the AI side,
// the results. All effects go through the effect interpreter (abilities.h).
#include "battle.h"
#include "abilities.h"
#include "cards.h"
#include "tactics.h"
#include "party.h"
#include "game.h"
#include "gd.h"
#include "log.h"
#include "ui_kit.h"
#include <algorithm>
#include <optional>
#include <utility>
using nlohmann::json;

static BattleState& B(Game& g) { return *g.battle; }
static AbWorld& W(Game& g) { return g.abil->w; }
using ActionLog = std::vector<std::pair<std::string, std::string>>;

struct BattlePhaseSnapshot {
  AbWorld world;
  TacState board;
  json vars;
  std::set<std::string> flags;
  std::optional<CardState> cards;
  std::vector<int> actions;
  std::vector<std::string> lines;
  ActionLog events;
};

struct BattleMoveUndo {
  int actions;
  glm::ivec2 before, after;
  char origin_tile;
  Effects effects;
  Json effects_after;
  std::map<std::string, double> values_after, effects_base_after;
  double moved_before, moved_after;
  ActionLog events;
};

static void relay_events(Game& g, const ActionLog& events) {
  for (const auto& [event, detail] : events) {
    for (const auto& [name, listener] : g.happened.list)
      if (name != "grid_enemy_defeat") listener(event, detail);
    if (g.happened.sink) g.happened.sink(event, detail);
  }
}

struct ActionEvents {
  Game& game;
  std::optional<Ears> original;
  ActionEvents(Game& g, ActionLog* log) : game(g) {
    if (!log) return;
    original = std::move(g.happened);
    Ears active;
    for (const auto& [name, listener] : original->list)
      if (name == "grid_enemy_defeat") active.add(name, listener);
    active.sink = [log](const std::string& event, const std::string& detail) {
      log->emplace_back(event, detail);
    };
    g.happened = std::move(active);
  }
  ~ActionEvents() {
    if (original) game.happened = std::move(*original);
  }
};

static void commit_move(Game& g, int unit) {
  auto& battle = B(g);
  if (unit < 0 || unit >= (int)battle.move_undo.size() || !battle.move_undo[unit]) return;
  auto move = std::exchange(battle.move_undo[unit], nullptr);
  if (battle.phase_start)
    battle.phase_start->events.insert(battle.phase_start->events.end(), move->events.begin(), move->events.end());
  else
    relay_events(g, move->events);
}

static void commit_player_changes(Game& g) {
  auto& b = B(g);
  for (int i = 0; i < (int)b.move_undo.size(); ++i) commit_move(g, i);
  if (auto snapshot = std::exchange(b.phase_start, nullptr)) relay_events(g, snapshot->events);
}

bool Battle::has_pending_actions(const Game& g) {
  if (!g.battle) return false;
  const auto& b = *g.battle;
  return (b.phase_start && !b.phase_start->events.empty()) ||
         std::any_of(b.move_undo.begin(), b.move_undo.end(), [](const auto& move) { return (bool)move; });
}

static bool can_undo_move(Game& g, int u) {
  auto& b = B(g);
  if (!g.tactics || u < 0 || u >= (int)b.move_undo.size() || !b.move_undo[u] ||
      Battle::unit(g) != u || !g.tactics->moved || b.acts <= 0) return false;
  const auto& undo = *b.move_undo[u];
  const auto& units = W(g).units;
  if (units[u].dead || Tactics::pos(g, u) != undo.after || units[u].vals != undo.values_after ||
      units[u].fx.save() != undo.effects_after || units[u].fx.base != undo.effects_base_after) return false;
  for (int i = 0; i < (int)units.size(); ++i)
    if (i != u && !units[i].dead && Tactics::pos(g, i) == undo.before) return false;
  const auto index = undo.before.y * g.tactics->w + undo.before.x;
  return g.tactics->map[index] == undo.origin_tile;
}

static void undo_move(Game& g, int u) {
  if (!can_undo_move(g, u)) return;
  auto& battle = B(g);
  auto undo = std::exchange(battle.move_undo[u], nullptr);
  g.tactics->at[u] = undo->before;
  g.tactics->moved = false;
  W(g).units[u].fx = undo->effects;
  battle.acts = undo->actions;
  Ui::set(g, "cells_moved", Ui::value(g, "cells_moved") - (undo->moved_after - undo->moved_before));
  Battle::say(g, Battle::name(g, u) + " undoes its move");
}

static int acts_of(const Game& g, int u) { return g.tactics ? Tactics::acts(g, u) : g.battle->spec.value("actions", 1); }

std::string Battle::name(const Game& g, int u) {
  std::string id = g.abil->w.units[u].id;
  return to_upper(id.substr(0, id.find('#')));
}
static std::string called(const AbWorld& w, const std::string& id) {
  return w.defs.contains(id) ? w.defs[id].value("name", to_upper(id)) : to_upper(id);
}
static bool can_pay(const AbWorld& w, int u, const std::string& id) {
  if (!w.defs.contains(id)) return false;
  json cost = w.defs[id].value("cost", json::object());
  for (auto& [k, n] : cost.items())
    if (w.units[u].v(k) < Abl::amount(w, n, u, -1)) return false;
  return true;
}
static std::string cost_text(const AbWorld& w, const std::string& id) {
  std::string t;
  json cost = w.defs.contains(id) ? w.defs[id].value("cost", json::object()) : json::object();
  for (auto& [k, n] : cost.items()) t += (t.empty() ? "" : " ") + (n.is_number() ? Ui::num(n.get<double>()) : std::string("?")) + " " + to_upper(k.substr(0, 2));
  return t;
}

void Battle::say(Game& g, const std::string& line) {
  auto& l = B(g).lines;
  l.push_back(line);
  if (l.size() > 3) l.erase(l.begin());
}

// ---------- panels: ours sit on top of whatever was open; closing them leaves the rest ----------
static void close_mine(Game& g) {
  BattleState& b = B(g);
  if (b.mine && g.ui)
    while (!g.ui->panels.empty() && g.ui->panels.size() >= b.mine) Ui::close(g);
  b.mine = 0;
}
void Battle::close(Game& g) { close_mine(g); }
static void show(Game& g, UiPanel p) {
  close_mine(g);
  Ui::open(g, std::move(p));
  B(g).mine = g.ui->panels.size();
}

static std::string screen(Game& g) { // the battle screen: every unit's state, then the last things done
  AbWorld& w = W(g);
  std::string t = "ROUND " + std::to_string(B(g).round) + Tactics::mission_status(g);
  for (int i = 0; i < (int)w.units.size(); i++) {
    const AbUnit& u = w.units[i];
    if (!u.vals.count("hp")) continue;
    t += "\n" + std::string(u.side == B(g).side ? "" : "  ") + Battle::name(g, i) + (u.dead ? " DOWN" : " " + Ui::num(u.v("hp")) + "/" + Ui::num(u.v("max_hp")));
    if (u.v("shield") > 0) t += " SH " + Ui::num(u.v("shield"));
    if (g.tactics && !u.dead) t += Tactics::where(g, i);
    if (w.book)
      for (auto& [k, kind] : w.book->kinds)
        if (int n = Abl::stacks(u, k)) t += " " + to_upper(k) + " " + std::to_string(n);
  }
  for (auto& l : B(g).lines) t += "\n" + l;
  return t;
}

// ---------- commands ----------
std::vector<BattleCmd> Battle::commands(Game& g, int u) {
  AbWorld& w = W(g);
  std::vector<BattleCmd> out;
  bool cards = Cards::owns(g, u); // card_deck_engine: the hand is the card unit's commands
  for (auto& id : w.units[u].piles[cards ? std::string("hand") : B(g).spec.value("commands", "skills")]) out.push_back({called(w, id), cost_text(w, id), "ability", id, can_pay(w, u, id)});
  if (acts_of(g, u) > 1 || cards) out.push_back({"END TURN", "", "end", ""});
  if (g.tactics) Tactics::commands(g, u, out); // grid_tactics: MOVE, skills with nobody in range greyed
  if (g.party) Party::commands(g, u, out);     // creature_collection_party: CATCH in a wild fight
  return out;
}

bool Battle::needs_target(const Game& g, const BattleCmd& c) {
  return c.kind == "ability" && g.abil->w.defs.contains(c.id) && g.abil->w.defs[c.id].value("aim", "foe") != "none";
}

std::vector<int> Battle::targets(Game& g, int u, const BattleCmd& c) {
  AbWorld& w = W(g);
  bool ally = w.defs.contains(c.id) && w.defs[c.id].value("aim", "foe") == "ally";
  std::vector<int> t;
  for (int i = 0; i < (int)w.units.size(); i++)
    if (!w.units[i].dead && w.units[i].vals.count("hp") && (w.units[i].side == w.units[u].side) == ally) t.push_back(i);
  if (g.tactics) Tactics::filter(g, u, c, t); // in range and sight
  return t;
}

void Battle::act(Game& g, int u, const BattleCmd& c, int tgt) {
  BattleState& b = B(g);
  AbWorld& w = W(g);
  const bool ally = w.units[u].side == b.side;
  if (c.kind == "undo") return undo_move(g, u);
  if (c.kind != "move" && ally) commit_move(g, u);
  ActionLog* log = ally && b.phase_start ? &b.phase_start->events : nullptr;
  std::shared_ptr<BattleMoveUndo> undo;
  if (c.kind == "move" && g.tactics && ally && Tactics::move_then_act(g) &&
      g.rec.value("tactics_undo_move", json(false)) == true) {
    const auto before = Tactics::pos(g, u);
    if (before.x >= 0 && before.y >= 0 && before.x < g.tactics->w && before.y < g.tactics->h) {
      const char origin = g.tactics->map[before.y * g.tactics->w + before.x];
      undo = std::make_shared<BattleMoveUndo>();
      undo->actions = b.acts;
      undo->before = before;
      undo->origin_tile = origin;
      undo->effects = w.units[u].fx;
      undo->moved_before = Ui::value(g, "cells_moved");
      log = &undo->events;
    }
  }
  ActionEvents deferred(g, log);
  if (c.kind == "end") return void(b.acts = 0);
  if (c.kind == "move" && g.tactics) {
    const bool moved = Tactics::move(g, u, c.id.empty() ? g.tactics->plan_cell : std::stoi(c.id));
    if (Tactics::move_then_act(g) && !moved) return;
    if (moved && undo) {
      undo->after = Tactics::pos(g, u);
      undo->values_after = w.units[u].vals;
      undo->effects_after = w.units[u].fx.save();
      undo->effects_base_after = w.units[u].fx.base;
      undo->moved_after = Ui::value(g, "cells_moved");
      if ((int)b.move_undo.size() <= u) b.move_undo.resize(u + 1);
      b.move_undo[u] = undo;
    }
  }
  if (c.kind == "ability" && !Tactics::can_use_ability(g, u, c.id)) return;
  if (tgt < -1 && g.tactics) {
    if (c.kind != "ability" || !can_pay(w, u, c.id)) return;
    const auto targets = Tactics::terrain_targets(g, u, c);
    if (std::find(targets.begin(), targets.end(), tgt) == targets.end()) return;
    const auto costs = w.defs[c.id].value("cost", json::object());
    for (const auto& [key, cost] : costs.items()) w.units[u].vals[key] -= Abl::amount(w, cost, u, -1);
    if (!Tactics::hit_terrain(g, tgt, w.defs[c.id].value("grid_flame", false))) return;
    g.happened("ability", c.id);
    if (Tactics::move_then_act(g)) b.acts = 1;
    --b.acts;
    return;
  }
  if (c.kind == "catch" && g.party) Party::throw_at(g, u, tgt);
  const bool frozen = g.tactics && tgt >= 0 && Abl::stacks(w.units[tgt], "grid_frozen") > 0;
  if (g.tactics) Tactics::cover(g, u, tgt, true);
  const bool used = c.kind == "ability" && (Cards::owns(g, u) ? Cards::play(g, u, c.id, tgt) : Abl::use(w, u, c.id, tgt));
  if (used) {
    Abl::resolve(w);
    if (Tactics::move_then_act(g)) b.acts = 1;
    say(g, name(g, u) + ": " + called(w, c.id) + (tgt >= 0 ? " > " + name(g, tgt) : ""));
  }
  if (g.tactics) {
    Tactics::cover(g, u, tgt, false);
    if (used && w.defs.contains(c.id)) {
      const auto& def = w.defs[c.id];
      const bool flame = def.value("grid_flame", false);
      if (tgt >= 0 && (def.value("grid_impact", false) || flame)) Tactics::hit_terrain(g, tgt, flame);
      if (def.value("grid_repair", false)) w.units[tgt >= 0 ? tgt : u].fx.cure("grid_acid");
      if (!frozen) Tactics::push_from(g, u, tgt, def.value("grid_push", 0));
    }
  }
  b.acts--;
}

int Battle::plan(Game& g, int u, int& tgt, std::string& why) {
  if (g.tactics) return Tactics::plan(g, u, tgt, why); // grid_tactics' planner: attack now, else move, else end
  AbWorld& w = W(g);
  std::vector<BattleCmd> cmds = commands(g, u);
  int best = -1, end = -1;
  double bs = -1e18;
  tgt = -1;
  for (int i = 0; i < (int)cmds.size(); i++) {
    const BattleCmd& c = cmds[i];
    if (!c.on) continue;
    if (c.kind == "end") { end = i; continue; }
    if (c.kind == "catch" && g.party) {
      double s = Party::catch_score(g, -1);
      if (s > bs) bs = s, best = i, tgt = -1;
      continue;
    }
    if (c.kind != "ability") continue;
    std::vector<int> ts = needs_target(g, c) ? targets(g, u, c) : std::vector<int>{-1};
    for (int t : ts) {
      double s = Abl::score(w, u, c.id, t);
      if (s > bs) bs = s, best = i, tgt = t;
    }
  }
  if (end >= 0 && (best < 0 || bs <= 0)) { // nothing helps: end the turn
    tgt = -1, why = "end the turn: nothing left that helps";
    return end;
  }
  if (best >= 0 && cmds[best].kind == "catch") why = "use CATCH (worth " + Ui::num(bs) + ", more than any attack, from its catch chance)";
  else if (best >= 0) why = "use " + cmds[best].text + (tgt >= 0 ? " on " + name(g, tgt) : "") + " (it scores " + Ui::num(bs) + " simulated)";
  else why = "wait: no command can be used";
  return best;
}

// ---------- the turn loop ----------
static void finish(Game& g, bool won) {
  commit_player_changes(g);
  won = Tactics::settle_mission(g, won);
  BattleState& b = B(g);
  b.phase = "over", b.won = won;
  close_mine(g);
  if (g.party) Party::ended(g, won); // health kept, a trainer's reward, a loss heals
  if (won) Cards::won(g);            // deck-building: a reward card into the deck (card_deck_engine, "rewards")
  std::string k = won ? "battles_won" : "battles_lost";
  Ui::set(g, k, Ui::value(g, k) + 1);
  if (g.happened) g.happened(won ? "battle_won" : "battle_lost", "");
  const bool next_mission = won && Tactics::has_next_grid_mission(g);
  const bool shop = won && Tactics::island_shop_available(g);
  const bool reactor = won && Tactics::reactor_available(g);
  if (next_mission || shop || reactor) {
    std::vector<Ui::MenuItem> buttons;
    if (shop) buttons.push_back({"ISLAND SHOP"});
    if (reactor) buttons.push_back({"REACTOR UPGRADES"});
    buttons.push_back({next_mission ? (Tactics::island_secured(g) ? "NEXT ISLAND" : "NEXT MISSION") : "FINISH RUN"});
    show(g, {Tactics::island_secured(g) ? "ISLAND SECURED" : "MISSION COMPLETE", screen(g), buttons, 1, 0,
             [shop, reactor, next_mission](Game& g, int pick) {
               if (shop && pick == 0) return Tactics::open_island_shop(g);
               if (reactor && pick == (int)shop) return Tactics::open_reactor(g);
               if (next_mission) return Tactics::advance_grid_mission(g);
               close_mine(g);
               B(g).phase = "idle";
               Ui::act(g, B(g).spec.value("win", json()));
             },
             [shop, reactor](Game& g, std::string& why) {
               if (shop && Tactics::island_shop_can_buy(g)) return why = "buy supplies", 0;
               if (reactor && Tactics::reactor_can_upgrade(g)) return why = "allocate reactor cores", (int)shop;
               return why = "continue after the mission", (int)shop + (int)reactor;
             }});
    return;
  }
  Ui::act(g, b.spec.value(won ? "win" : "lose", json()));
  if (!won && g.ui && g.ui->panels.empty() && Tactics::offer_pilot_carry(g)) {
    b.mine = g.ui->panels.size();
    return;
  }
  if (g.ui && !g.ui->panels.empty()) return; // the record's action opened its own screen (win, lose, say)
  std::string title = won ? "VICTORY" : "DEFEAT";
  if (b.spec.value("end", g.ui && g.ui->screen ? "game_over" : "results") == "game_over") return Ui::game_over(g, title);
  show(g, {title, "ROUNDS " + std::to_string(b.round) + "\n" + screen(g), {Ui::MenuItem{"OK"}}, 1, 0,
           [](Game& g, int) { close_mine(g), B(g).phase = "idle"; },
           [](Game&, std::string& why) { return why = "the battle is over: go on", 0; }});
}

static bool decided(Game& g) {
  if (Tactics::power_grid_lost(g)) {
    finish(g, false);
    return true;
  }
  AbWorld& w = W(g);
  bool mine = false, theirs = false;
  for (auto& u : w.units)
    if (!u.dead && u.vals.count("hp")) (u.side == B(g).side ? mine : theirs) = true;
  if (mine && (theirs || Tactics::has_reinforcements(g))) return false;
  finish(g, mine);
  return true;
}

static bool free_player_phase(const Game& g) {
  return g.tactics && g.rec.value("tactics_player_phase", json(false)) == true;
}

static int begin_turn(Game& g, int u) {
  auto& world = W(g);
  Abl::turn_start(world, u);
  if (!world.units[u].dead && world.units[u].fx.can_act()) {
    if (!Cards::owns(g, u)) return acts_of(g, u);
    Cards::begin(g, u);
    return 99;
  }
  if (!world.units[u].dead) Battle::say(g, Battle::name(g, u) + " cannot act");
  return 0;
}

static void next(Game& g) {
  BattleState& b = B(g);
  AbWorld& w = W(g);
  for (b.at++; b.at < (int)b.order.size() && w.units[b.order[b.at]].dead; b.at++) {}
  if (b.at >= (int)b.order.size()) { // a new round: everyone standing, fastest first
    const int limit = Tactics::round_limit(g);
    if (limit > 0 && b.round >= limit) return finish(g, true);
    b.order.clear(), b.at = 0, b.round++;
    Tactics::advance_reinforcements(g, b.round);
    if (b.round > 1 && decided(g)) return;
    for (int i = 0; i < (int)w.units.size(); i++)
      if (!w.units[i].dead && w.units[i].vals.count("hp")) b.order.push_back(i);
    std::stable_sort(b.order.begin(), b.order.end(), [&](int a, int c) { return w.units[a].v("speed") > w.units[c].v("speed"); });
    auto opponents = b.order.begin();
    if (free_player_phase(g) || Tactics::ordered_enemy_phase(g))
      opponents = std::stable_partition(b.order.begin(), b.order.end(), [&](int i) { return w.units[i].side == b.side; });
    b.ally_count = (int)(opponents - b.order.begin());
    Tactics::prepare_enemy_intents(g);
    Ui::set(g, "rounds", b.round);
    if (b.order.empty()) return;
    if (free_player_phase(g) && b.ally_count > 0) {
      b.player_phase = true;
      b.ally_actions.assign(b.ally_count, 0);
      b.ally_moved.assign(b.ally_count, false);
      for (int i = 0; i < b.ally_count; ++i) b.ally_actions[i] = begin_turn(g, b.order[i]);
      b.at = -1;
      b.acts = 0;
      if (b.resets_left > 0) {
        b.phase_start = std::make_shared<BattlePhaseSnapshot>();
        auto& snapshot = *b.phase_start;
        snapshot.world = w;
        snapshot.board = *g.tactics;
        snapshot.vars = Ui::of(g).vars;
        snapshot.flags = g.flags;
        if (g.cards) snapshot.cards = *g.cards;
        snapshot.actions = b.ally_actions;
        snapshot.lines = b.lines;
      }
      return;
    }
  }
  if (g.tactics) g.tactics->moved = false;
  b.wait = 0;
  b.acts = begin_turn(g, b.order[b.at]);
}

int Battle::unit(const Game& g) {
  const BattleState* b = g.battle.get();
  return b && b->phase == "turn" && b->at >= 0 && b->at < (int)b->order.size() ? b->order[b->at] : -1;
}

void Battle::start(Game& g) {
  if (!g.battle || !g.abil) return;
  BattleState& b = B(g);
  close_mine(g);
  b.phase = "turn", b.order.clear(), b.at = -1, b.round = 0, b.lines.clear(), b.won = false;
  b.player_phase = false;
  b.ally_count = 0;
  b.ally_actions.clear();
  b.ally_moved.clear();
  b.phase_start = nullptr;
  b.move_undo.clear();
  const auto reset = g.rec.find("tactics_reset_player_phase");
  b.resets_left = reset != g.rec.end() && reset->is_object() ? std::clamp(reset->value("uses", 1), 0, 9) : 0;
  if (g.tactics) {
    g.tactics->mission_enemy_defeats = g.tactics->mission_building_hits = 0;
    g.tactics->mission_settled = g.tactics->mission_succeeded = false;
    if (g.rec.value("tactics_civilians", json(false)).is_object()) Ui::set(g, "mission_civilians", 0);
    if (g.rec.value("tactics_mission_objectives", json(false)).is_object()) Ui::set(g, "mission_bonus_completed", 0);
  }
  Cards::gather(g); // a built-up deck: every card shuffled back in (nothing without "rewards")
  next(g);
}

static bool ally_ready(Game& g, int index) {
  const auto& b = B(g);
  return index >= 0 && index < b.ally_count && b.ally_actions[index] > 0 && !W(g).units[b.order[index]].dead;
}

static void choose_another_ally(Game& g) {
  auto& b = B(g);
  b.ally_actions[b.at] = std::max(0, b.acts);
  b.ally_moved[b.at] = g.tactics->moved;
  b.at = -1;
  close_mine(g);
}

static void end_player_phase(Game& g) {
  commit_player_changes(g);
  auto& b = B(g);
  for (int i = 0; i < b.ally_count; ++i)
    if (Cards::owns(g, b.order[i])) Cards::end(g, b.order[i]);
  b.player_phase = false;
  b.at = b.ally_count - 1;
  g.happened("grid_player_phase_ended", std::to_string(b.round));
  close_mine(g);
  next(g);
}

static void reset_player_phase(Game& g) {
  auto& b = B(g);
  if (!b.phase_start || !b.player_phase || b.resets_left <= 0) return;
  auto& snapshot = *b.phase_start;
  W(g) = snapshot.world;
  *g.tactics = snapshot.board;
  Ui::of(g).vars = snapshot.vars;
  g.flags = snapshot.flags;
  if (snapshot.cards && g.cards) *g.cards = *snapshot.cards;
  b.ally_actions = snapshot.actions;
  b.ally_moved.assign(b.ally_count, false);
  b.lines = snapshot.lines;
  b.move_undo.clear();
  snapshot.events.clear();
  b.at = -1;
  b.acts = 0;
  --b.resets_left;
  if (!b.resets_left) b.phase_start = nullptr;
  close_mine(g);
  g.happened("grid_player_phase_reset", std::to_string(b.round));
}

static void open_ally_choice(Game& g) {
  auto& b = B(g);
  std::vector<Ui::MenuItem> items;
  for (int i = 0; i < b.ally_count; ++i) {
    const int unit = b.order[i];
    const bool ready = ally_ready(g, i);
    items.push_back({Battle::name(g, unit), ready ? (b.ally_moved[i] ? "ACTION READY" : "READY") : "DONE", "", nullptr, ready});
  }
  items.push_back({"END PLAYER PHASE"});
  if (b.phase_start && b.resets_left > 0) items.push_back({"RESET PLAYER PHASE", std::to_string(b.resets_left) + " LEFT"});
  show(g, {"PLAYER PHASE", screen(g), items, 1, 0,
           [](Game& g, int pick) {
             auto& b = B(g);
             if (ally_ready(g, pick)) {
               b.at = pick;
               b.acts = b.ally_actions[pick];
               g.tactics->moved = b.ally_moved[pick];
               close_mine(g);
               return;
             }
             if (pick == b.ally_count + 1) return reset_player_phase(g);
             if (pick != b.ally_count) return;
             if (g.rec.value("tactics_end_phase_confirm", json(false)) != true) return end_player_phase(g);
             Ui::open(g, {"END PLAYER PHASE?", "Unused actions will be forfeited.",
                          {Ui::MenuItem{"CONTINUE PLAYING"}, Ui::MenuItem{"END PHASE"}}, 1, 0,
                          [](Game& g, int choice) {
                            if (choice == 1) end_player_phase(g);
                            else Ui::close(g);
                          },
                          [](Game&, std::string& why) { why = "confirm the end of the player phase"; return 1; }});
           },
           [](Game& g, std::string& why) {
             for (int i = 0; i < B(g).ally_count; ++i)
               if (ally_ready(g, i)) return why = "select an ally with actions left", i;
             return why = "end the player phase", B(g).ally_count;
           }});
}

static void open_turn(Game& g, int u) {
  std::vector<BattleCmd> cmds = Battle::commands(g, u);
  std::vector<Ui::MenuItem> items;
  if (can_undo_move(g, u)) cmds.push_back({"UNDO MOVE", "", "undo", ""});
  for (auto& c : cmds)
    items.push_back({B(g).player_phase && c.kind == "end" ? "PASS UNIT" : c.text, c.right, "", nullptr, c.on});
  if (B(g).player_phase) items.push_back({"CHOOSE UNIT"});
  show(g, {Battle::name(g, u) + "'S TURN", screen(g), items, 1, 0,
           [u](Game& g, int i) {
             std::vector<BattleCmd> cmds = Battle::commands(g, u);
             if (can_undo_move(g, u)) cmds.push_back({"UNDO MOVE", "", "undo", ""});
             if (B(g).player_phase && i == (int)cmds.size()) return choose_another_ally(g);
             if (i < 0 || i >= (int)cmds.size()) return;
             BattleCmd c = cmds[i];
             if (c.kind == "move") return Tactics::open_grid(g, u); // the grid: pick a cell
             if (!Battle::needs_target(g, c)) return Battle::act(g, u, c, -1), close_mine(g);
             std::vector<int> ts = Battle::targets(g, u, c);
             std::vector<Ui::MenuItem> names;
             for (int t : ts) names.push_back({Battle::name(g, t), Ui::num(g.abil->w.units[t].v("hp"))});
             if (g.tactics) {
               const auto tiles = Tactics::terrain_targets(g, u, c);
               for (int tile : tiles) names.push_back({Tactics::terrain_name(g, tile)});
               ts.insert(ts.end(), tiles.begin(), tiles.end());
             }
             names.push_back({"BACK"});
             Ui::open(g, {"TARGET", "", names, 1, 0,
                          [u, c, ts](Game& g, int k) {
                            if (k >= (int)ts.size()) return Ui::close(g);
                            Battle::act(g, u, c, ts[k]), close_mine(g);
                          },
                          [u, ts](Game& g, std::string& why) {
                            int t;
                            Battle::plan(g, u, t, why);
                            auto it = std::find(ts.begin(), ts.end(), t);
                            return it == ts.end() ? (int)ts.size() : (int)(it - ts.begin()); // not the planned command's list: back
                          }});
           },
           [u](Game& g, std::string& why) {
             int t;
             const int plan = Battle::plan(g, u, t, why);
             if (plan >= 0 || !B(g).player_phase) return plan;
             B(g).acts = 0;
             return -1;
           }});
}

void Battle::tick(Game& g, float dt) {
  if (!g.battle || !g.abil || g.state != "play" || g.pause_on) return;
  Tactics::tick(g, dt);
  if (g.party) Party::tick(g, dt); // encounters while no fight is on
  BattleState& b = B(g);
  if (b.phase != "turn") return;
  if (decided(g)) return;
  if (b.order.empty()) return;
  AbWorld& w = W(g);
  if (b.player_phase && b.at < 0) {
    if (!b.mine || !g.ui || g.ui->panels.size() < b.mine) open_ally_choice(g);
    return;
  }
  int u = b.order[b.at];
  if (w.units[u].dead || b.acts <= 0) {
    if (b.player_phase) return choose_another_ally(g);
    commit_move(g, u);
    if (Cards::owns(g, u)) Cards::end(g, u);
    close_mine(g);
    return next(g);
  }
  bool open = b.mine && g.ui && g.ui->panels.size() >= b.mine;
  if (w.units[u].side == b.side) { // the player's pick (or the auto-player's) through the panel
    if (!open) open_turn(g, u);
    return;
  }
  if (!open) show(g, {name(g, u) + "'S TURN", screen(g), {}, 1, 0, nullptr, [](Game&, std::string& why) { return why = "wait for the other side", -1; }});
  if ((b.wait += dt) < b.spec.value("pace", 0.5)) return;
  b.wait = 0;
  if (Tactics::execute_enemy_intent(g, u)) {
    b.acts = 0;
    return close_mine(g);
  }
  int t;
  std::string why;
  int i = plan(g, u, t, why);
  if (i < 0) b.acts = 0;
  else act(g, u, commands(g, u)[i], t);
  close_mine(g); // made again next step with the new state
}

static bool registered = (Ui::on_restart([](Game& g) { // PLAY AGAIN: the units as the record has them, the battle again
                            if (g.battle) Abl::setup(g), Battle::setup(g);
                          }),
                          true);

void Battle::setup(Game& g) {
  g.battle = nullptr;
  const json& r = g.rec;
  if (!r.is_object() || (!r.contains("battle") && !r.contains("party"))) return;
  (void)registered;
  if (!g.abil) return log_line("battle: the record has no \"abilities\" (units and defs)");
  g.battle = std::make_shared<BattleState>();
  g.battle->spec = r.contains("battle") && r["battle"].is_object() ? r["battle"] : json::object();
  g.battle->side = g.battle->spec.value("side", 0);
  Ui::of(g);
  Cards::setup(g); // card_deck_engine (null without "cards")
  Tactics::setup(g); // grid_tactics (null without "tactics")
  Party::setup(g);   // creature_collection_party (null without "party"): its fights start from encounters
  if (g.battle->spec.value("start", !g.party)) start(g);
}
