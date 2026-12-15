// Base creature_collection_party (party.h): species, catching, the party and box, encounters and trainer fights on
// the battle loop (battle.h) and the effect interpreter's units.
#include "party.h"
#include "abilities.h"
#include "battle.h"
#include "game.h"
#include "gd.h"
#include "log.h"
#include "pack.h"
#include "ui_kit.h"
#include <algorithm>
using nlohmann::json;

static PartyState& P(Game& g) { return *g.party; }
static int wild_one(Game& g);
static json species(Game& g, const std::string& id) { return P(g).spec.value("species", json::object()).value(id, json::object()); }

PartyMon Party::make(Game& g, const std::string& sp) {
  PartyMon c{sp + "#" + std::to_string(++P(g).made), sp, species(g, sp).value("vals", json::object())};
  if (!c.vals.contains("hp")) c.vals["hp"] = 20;
  if (!c.vals.contains("max_hp")) c.vals["max_hp"] = c.vals["hp"];
  return c;
}

static json unit_of(Game& g, const std::string& sp, const json& vals, int side) {
  return {{"side", side}, {"vals", vals}, {"piles", {{"skills", species(g, sp).value("skills", json::array())}}}};
}

void Party::fight(Game& g, const std::vector<std::string>& foes, bool wild, const std::string& trainer) {
  if (!g.party || !g.battle || !g.abil || g.battle->phase == "turn") return; // one fight at a time
  PartyState& p = P(g);
  AbWorld& w = g.abil->w;
  w.units.clear(), w.q.clear(); // the world keeps its defs, templates and hooks; the fighters are made again
  int n = 0, active = p.spec.value("active", 1);
  for (auto& c : p.party)
    if (c.vals.value("hp", 0.0) > 0 && n < active) Abl::add_unit(w, c.id, unit_of(g, c.species, c.vals, g.battle->side)), n++;
  for (size_t i = 0; i < foes.size(); i++) Abl::add_unit(w, foes[i] + "#w" + std::to_string(i + 1), unit_of(g, foes[i], make(g, foes[i]).vals, 1 - g.battle->side));
  p.wild = wild, p.trainer = trainer;
  Battle::start(g);
  if (!trainer.empty()) Battle::say(g, to_upper(p.spec["trainers"][trainer].value("name", trainer)) + " WANTS TO FIGHT");
  else Battle::say(g, "A WILD " + Battle::name(g, (int)w.units.size() - 1) + " APPEARS");
}

void Party::encounter(Game& g, const std::string& sp) {
  if (!g.party || !g.abil) return;
  std::string pick = sp;
  json table = P(g).spec.value("encounters", json::object()).value("table", json::array());
  double sum = 0;
  for (auto& e : table) sum += e.value("weight", 1.0);
  double r = g.abil->w.rand01() * sum;
  for (auto& e : table)
    if (pick.empty() && (r -= e.value("weight", 1.0)) < 0) pick = e.value("species", "");
  if (pick.empty() && P(g).spec.value("species", json::object()).size()) pick = P(g).spec["species"].begin().key();
  if (!pick.empty()) fight(g, {pick}, true);
}

void Party::trainer(Game& g, const std::string& id) {
  json t = P(g).spec.value("trainers", json::object()).value(id, json::object());
  if (t.empty()) return log_line("party: no trainer %s", id.c_str());
  fight(g, t.value("party", json::array()).get<std::vector<std::string>>(), false, id);
}

double Party::chance(Game& g, int tgt) {
  const AbUnit& u = g.abil->w.units[tgt];
  std::string sp = u.id.substr(0, u.id.find('#'));
  return std::clamp(species(g, sp).value("catch", 0.5) * (1.5 - u.v("hp") / std::max(1.0, u.v("max_hp"))), 0.0, 1.0);
}

static bool room(Game& g) { return (int)P(g).party.size() < P(g).spec.value("size", 6) || (int)P(g).box.size() < P(g).spec.value("box", 30); }

double Party::catch_score(Game& g, int tgt) {
  if (tgt < 0) tgt = wild_one(g);
  return tgt >= 0 && room(g) ? 20 * chance(g, tgt) - 5 : -1;
}

void Party::commands(Game& g, int u, std::vector<BattleCmd>& cmds) {
  if (!P(g).wild) return;
  std::string item = P(g).spec.value("catch_item", "");
  bool have = item.empty() || (g.pack && g.pack->count(item) > 0);
  cmds.push_back({"CATCH", item.empty() || !g.pack ? "" : std::to_string(g.pack->count(item)), "catch", "", have && room(g)});
}

static int wild_one(Game& g) { // the standing creature on the other side
  const AbWorld& w = g.abil->w;
  for (int i = 0; i < (int)w.units.size(); i++)
    if (!w.units[i].dead && w.units[i].side != g.battle->side) return i;
  return -1;
}

void Party::throw_at(Game& g, int, int tgt) {
  PartyState& p = P(g);
  AbWorld& w = g.abil->w;
  if (tgt < 0) tgt = wild_one(g);
  if (tgt < 0 || w.units[tgt].dead) return;
  std::string item = p.spec.value("catch_item", "");
  if (!item.empty() && !(g.pack && g.pack->take(item, 1))) return;
  if (w.rand01() >= chance(g, tgt)) return Battle::say(g, Battle::name(g, tgt) + " BROKE FREE");
  AbUnit& u = w.units[tgt];
  std::string sp = u.id.substr(0, u.id.find('#'));
  PartyMon c = make(g, sp);
  for (auto& [k, v] : u.vals) c.vals[k] = v;
  ((int)p.party.size() < p.spec.value("size", 6) ? p.party : p.box).push_back(c);
  u.dead = true; // out of the fight (caught, not defeated): the battle is won
  Ui::set(g, "caught", Ui::value(g, "caught") + 1);
  if (g.happened) g.happened("caught", sp);
  Battle::say(g, "CAUGHT " + Battle::name(g, tgt));
}

void Party::ended(Game& g, bool won) {
  PartyState& p = P(g);
  const AbWorld& w = g.abil->w;
  for (auto& c : p.party)
    if (int i = w.find(c.id); i >= 0) c.vals["hp"] = std::max(0.0, w.units[i].v("hp"));
  if (!won)
    for (auto& c : p.party) c.vals["hp"] = c.vals["max_hp"]; // a lost fight: home, healed
  if (won && !p.trainer.empty()) {
    Ui::set(g, "trainers_beaten", Ui::value(g, "trainers_beaten") + 1);
    if (g.happened) g.happened("trainer_beaten", p.trainer);
    Ui::act(g, p.spec["trainers"][p.trainer].value("win", json()));
  }
  p.wild = false, p.trainer.clear(), p.enc_t = 0;
}

void Party::tick(Game& g, float dt) {
  if (!g.party || g.battle->phase != "idle" || (g.ui && !g.ui->panels.empty())) return;
  double every = P(g).spec.value("encounters", json::object()).value("every", 20.0);
  if (every > 0 && (P(g).enc_t += dt) >= every) encounter(g);
}

static void open_box(Game& g) {
  PartyState& p = P(g);
  std::vector<Ui::MenuItem> items;
  for (auto& c : p.party) items.push_back({to_upper(species(g, c.species).value("name", c.species)), "PARTY " + Ui::num(c.vals.value("hp", 0.0))});
  for (auto& c : p.box) items.push_back({to_upper(species(g, c.species).value("name", c.species)), "BOX"});
  items.push_back({"DONE"});
  Ui::open(g, {"PARTY AND BOX", "", items, 1, 0,
               [](Game& g, int i) {
                 PartyState& p = P(g);
                 int n = (int)p.party.size();
                 if (i < n && n > 1) p.box.push_back(p.party[i]), p.party.erase(p.party.begin() + i);
                 else if (i >= n && i < n + (int)p.box.size() && n < p.spec.value("size", 6)) p.party.push_back(p.box[i - n]), p.box.erase(p.box.begin() + (i - n));
                 Ui::close(g);
                 if (i < n + (int)p.box.size()) open_box(g);
               },
               [](Game& g, std::string& why) { return why = "done with the box", (int)(P(g).party.size() + P(g).box.size()); }});
}

static bool registered = (Ui::verb("encounter", [](Game& g, const std::vector<std::string>& w) { Party::encounter(g, w.size() > 1 ? w[1] : ""); },
                                   [](const Game& g, const std::vector<std::string>&, const std::string& aim) { return g.party && (aim == "/vars/caught" || aim == "/vars/battles_won") ? 3 : 1; }),
                          Ui::verb("trainer", [](Game& g, const std::vector<std::string>& w) { if (w.size() > 1) Party::trainer(g, w[1]); },
                                   [](const Game& g, const std::vector<std::string>&, const std::string& aim) { return g.party && aim == "/vars/trainers_beaten" ? 3 : 0; }),
                          Ui::verb("heal_party", [](Game& g, const std::vector<std::string>&) {
                            if (g.party) for (auto& c : P(g).party) c.vals["hp"] = c.vals["max_hp"];
                          }),
                          Ui::verb("party", [](Game& g, const std::vector<std::string>&) { if (g.party) open_box(g); }), true);

void Party::setup(Game& g) {
  g.party = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("party") || !g.rec["party"].is_object() || !g.abil) return;
  (void)registered;
  g.party = std::make_shared<PartyState>();
  g.party->spec = g.rec["party"];
  for (auto& sp : g.party->spec.value("start", json::array()))
    if (sp.is_string()) g.party->party.push_back(make(g, sp.get<std::string>()));
}
