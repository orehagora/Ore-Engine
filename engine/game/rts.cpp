// strategy_base (rts.h): sides, units and structures, gathering, production, research, orders, the strategy AI.
#include "rts.h"
#include "combat.h"
#include "cursor.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "map.h"
#include "sandbox.h"
#include "ui_kit.h"
#include "units/failure_policy.h"
#include "world.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

std::function<double(Game&, const std::string&, double)> Rts::bank;
std::function<bool(Game&, const std::string&, glm::vec3&)> Rts::placer;

static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static float rad(const Mob& c) { return c.k().value("r", 0.4f); }
static float ground(Game& g, glm::vec3 p) { // the floor under a point: a fixed level's boxes, the endless world's hills
  float probe = g.has_gen ? g.gen.surface(p.x, p.z) : p.y, y = g.arena->floor_at(glm::vec3(p.x, probe + 1, p.z));
  return y > -1e8f ? y : probe;
}
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }
static bool alive(const std::shared_ptr<Mob>& c) { return c && c->mode != "dead"; }
static constexpr int RTS_SEAT = 1000;

// maps_radar_fog: the player's side's units and structures are eyes (nothing without a record's "rts")
[[maybe_unused]] static bool eyes_on = (Map::eyes([](const Game& g, std::vector<glm::vec3>& out) {
                         if (g.rts)
                           for (auto& c : g.rts->owned)
                             if (auto u = g.rts->units.find(c.get()); u != g.rts->units.end() && u->second.side == 0 && alive(c)) out.push_back(c->p);
                       }),
                       true);

std::shared_ptr<Rts> Rts::make(const json& rec) {
  if (!rec.contains("rts") || !rec["rts"].is_object() || !rec.contains("combat")) return nullptr;
  auto r = std::make_shared<Rts>();
  json& s = r->spec = rec["rts"];
  if (!s.contains("sides")) s["sides"] = {{{"name", "BLUE"}, {"base", {-14, 0, 0}}, {"colour", {0.3, 0.55, 1}}}, {{"name", "RED"}, {"base", {14, 0, 0}}, {"colour", {1, 0.3, 0.25}}}};
  if (!s.contains("units"))
    s["units"] = {{"worker", {{"kind", "h_farmer"}, {"cost", {{"gold", 40}}}, {"time", 4}, {"gather", true}, {"carry", 10}, {"gather_s", 2}, {"damage", 0.5}, {"sight", 6}, {"hp", 10}}},
                  {"soldier", {{"kind", "skeleton_warrior"}, {"cost", {{"gold", 60}}}, {"time", 6}, {"damage", 2}, {"range", 1.6}, {"every", 1}, {"sight", 8}, {"hp", 14}}}};
  if (!s.contains("structures"))
    s["structures"] = {{"hall", {{"kind", "woolly"}, {"hp", 60}, {"trains", {"worker"}}, {"drop", true}}},
                       {"barracks", {{"kind", "woolly"}, {"hp", 40}, {"trains", {"soldier"}}, {"cost", {{"gold", 100}}}}}};
  if (!s.contains("start")) s["start"] = {{"structures", {"hall"}}, {"units", json::array({json::array({"worker", 2})})}};
  if (!s.contains("res")) s["res"] = {{"gold", 150}};
  if (!s.contains("research")) s["research"] = {{"blades", {{"cost", {{"gold", 80}}}, {"time", 10}, {"add", {{"soldier.damage", 1}}}}}};
  for (auto& d : s["sides"]) {
    Side x;
    x.name = d.value("name", "SIDE"), x.base = v3(d.value("base", json{0, 0, 0}));
    json c = d.value("colour", json{1, 1, 1});
    x.colour = glm::vec3(c[0].get<float>(), c[1].get<float>(), c[2].get<float>());
    for (auto& [k, v] : s["res"].items()) x.res[k] = v.get<double>();
    r->sides.push_back(x);
  }
  if (r->sides.size() < 2) return nullptr;
  json nodes = s.value("nodes", json::array());
  if (nodes.empty())
    for (auto& x : r->sides) nodes.push_back({{"res", "gold"}, {"at", {x.base.x, x.base.y, x.base.z + 6}}, {"amount", 400}});
  for (auto& n : nodes) r->nodes.push_back({n.value("res", "gold"), v3(n["at"]), n.value("amount", 400.0)});
  return r;
}

double Rts::stock(Game& g, int side, const std::string& res, double add) {
  if (side == 0 && bank) return bank(g, res, add);
  return sides[side].res[res] += add;
}

bool Rts::pay(Game& g, int side, const json& cost) {
  if (!cost.is_object()) return true;
  for (auto& [k, v] : cost.items()) if (stock(g, side, k) < v.get<double>()) return false;
  for (auto& [k, v] : cost.items()) stock(g, side, k, -v.get<double>());
  return true;
}

double Rts::stat(int side, const std::string& type, const char* k, double fb) const {
  const json& d = spec["units"].contains(type) ? spec["units"][type] : spec["structures"].value(type, json::object());
  double v = num(d, k, (float)fb);
  for (auto& id : sides[side].known) {
    json adds = spec["research"][id].value("add", json::object()); // held: items() of a temporary dangles
    for (auto& [key, add] : adds.items())
      if (key == type + "." + k) v += add.get<double>();
  }
  return v;
}

std::shared_ptr<Mob> Rts::add(Game& g, int side, const std::string& type, glm::vec3 at, bool structure) {
  const json& d = spec[structure ? "structures" : "units"].value(type, json::object());
  Mobs& m = g.arena->mobs;
  MobP c = m.spawn(d.value("kind", structure ? "woolly" : "h_farmer"), glm::vec3(at.x, ground(g, at), at.z));
  if (!c) return nullptr;
  c->team = side, c->seat = RTS_SEAT + side; // a seat: kept however far from the camera's body (Mobs::update), not a match's
  c->hp = num(d, "hp", (float)c->hp);
  Unit u;
  u.side = side, u.type = type, u.structure = structure, u.max = c->hp;
  units[c.get()] = u;
  owned.push_back(c);
  return c;
}

void Rts::setup(Game& g) {
  if (!g.arena) return;
  const json& st = spec["start"];
  for (int s = 0; s < (int)sides.size(); s++) {
    int k = 0;
    for (auto& t : st.value("structures", json::array())) add(g, s, t, sides[s].base + forward_at(k++ * 1.3) * (k ? 5.0f : 0.0f), true);
    for (auto& u : st.value("units", json::array()))
      for (int i = 0; i < u[1].get<int>(); i++) add(g, s, u[0], sides[s].base + forward_at(i * 0.9 + 0.5) * 2.5f, false);
  }
}

int Rts::count(int side, const std::string& type, bool queued) const {
  int n = 0;
  for (auto& [p, u] : units) {
    if (u.side != side) continue;
    if (u.type == type) n++;
    if (queued) n += (int)std::count(u.queue.begin(), u.queue.end(), type);
  }
  return n;
}

std::shared_ptr<Mob> Rts::nearest_foe(int side, glm::vec3 p, float within, bool structures_first) const {
  MobP best;
  float bd = within;
  bool best_s = false;
  for (auto& c : owned) {
    auto u = units.find(c.get());
    if (u == units.end() || u->second.side == side || !alive(c)) continue;
    float d = flat(c->p, p);
    bool s = u->second.structure;
    if (structures_first && best_s && !s) continue;
    if (d < bd || (structures_first && s && !best_s)) bd = d, best = c, best_s = s;
  }
  return best;
}

bool Rts::train(Game& g, const Mob* structure, const std::string& type) {
  auto it = units.find(structure);
  if (it == units.end() || !it->second.structure) return false;
  json trains = spec["structures"][it->second.type].value("trains", json::array());
  if (std::find(trains.begin(), trains.end(), type) == trains.end() || !pay(g, it->second.side, spec["units"][type].value("cost", json::object()))) return false;
  it->second.queue.push_back(type);
  return true;
}

bool Rts::build(Game& g, int side, const std::string& type) {
  if (!spec["structures"].contains(type)) return false;
  int mine = 0;
  for (auto& [p, u] : units) mine += u.side == side && u.structure;
  glm::vec3 at = sides[side].base + forward_at(mine * 1.3) * 5.5f; // a ring round the base
  if (side == 0 && placer && !placer(g, type, at)) return false;
  if (!pay(g, side, spec["structures"][type].value("cost", json::object()))) return false;
  if (!add(g, side, type, at, true)) return false;
  tell(g, "rts_built", type);
  return true;
}

bool Rts::study(Game& g, int side, const std::string& id) {
  Side& s = sides[side];
  if (!spec["research"].contains(id) || s.known.count(id) || !s.studying.empty()) return false;
  for (auto& n : spec["research"][id].value("needs", json::array())) if (!s.known.count(n)) return false;
  if (!pay(g, side, spec["research"][id].value("cost", json::object()))) return false;
  s.studying = id, s.study_t = 0;
  return true;
}

void Rts::order(Game& g, const std::vector<MobP>& group, glm::vec3 at, const MobP& target) {
  (void)g;
  int node = -1;
  float nd = 2.5f;
  for (int i = 0; i < (int)nodes.size(); i++) if (float d = flat(nodes[i].at, at); d < nd && nodes[i].left > 0) nd = d, node = i;
  for (auto& c : group) {
    auto it = units.find(c.get());
    if (it == units.end() || it->second.structure) continue;
    Unit& u = it->second;
    auto t = target ? units.find(target.get()) : units.end();
    if (t != units.end() && t->second.side != u.side) u.order = "attack", u.foe = target;
    else if (node >= 0 && spec["units"][u.type].value("gather", false)) u.order = "gather", u.node = node;
    else u.order = "move", u.to = at;
  }
}

// A unit's step: its order walked, worked or fought; a structure stands.
bool Rts::think(Mobs& m, std::shared_ptr<Mob>& c, double dt) {
  Game& g = m._g();
  if (!g.rts) return false;
  Rts& R = *g.rts;
  auto it = R.units.find(c.get());
  if (it == R.units.end()) return false;
  Unit& u = it->second;
  c->dir = c->face = glm::vec3(0), c->goal = glm::vec3(INFF), c->mode = "wander";
  if (u.structure || R.over) return true;
  auto go = [&](glm::vec3 to, float near) {
    if (flat(c->p, to) <= near) return true;
    c->goal = to, c->dir = c->face = normalized(glm::vec3(to.x - c->p.x, 0, to.z - c->p.z));
    return false;
  };
  const json& d = R.spec["units"][u.type];
  bool gatherer = d.value("gather", false);
  u.cool -= dt;
  if ((u.order == "idle" || (u.order == "gather" && u.carry == 0)) && !gatherer && R.stat(u.side, u.type, "damage", 0) > 0) // fighters take on what comes near
    if (MobP f = R.nearest_foe(u.side, c->p, num(d, "sight", 8), false)) u.order = "attack", u.foe = f;
  if (u.order == "move" && go(u.to, 0.6f)) u.order = "idle";
  if (u.order == "attack") {
    MobP f = u.foe.lock();
    if (!alive(f)) return u.order = "idle", true;
    if (go(f->p, num(d, "range", 1.4f) + rad(*f) + rad(*c))) {
      c->face = normalized(glm::vec3(f->p.x - c->p.x, 0, f->p.z - c->p.z)), c->mode = "strike";
      if (u.cool <= 0) u.cool = num(d, "every", 1), m.hurt(f, (float)R.stat(u.side, u.type, "damage", 1), c->p, false);
    }
  }
  if (u.order == "gather") {
    if (u.node < 0 || u.node >= (int)R.nodes.size()) return u.order = "idle", true;
    Node& n = R.nodes[u.node];
    double cap = num(d, "carry", 10);
    if (u.carry >= cap || (n.left <= 0 && u.carry > 0)) { // full: to the nearest drop structure of its side
      MobP drop;
      for (auto& s : R.owned)
        if (auto su = R.units.find(s.get()); su != R.units.end() && su->second.side == u.side && su->second.structure && alive(s) &&
                                              R.spec["structures"][su->second.type].value("drop", false) && (!drop || flat(s->p, c->p) < flat(drop->p, c->p)))
          drop = s;
      if (!drop) return u.order = "idle", true;
      if (go(drop->p, rad(*drop) + 1.2f)) R.stock(g, u.side, n.res, u.carry), tell(g, "rts_gathered", n.res), u.carry = 0;
    } else if (n.left <= 0) { // dry: the nearest other node of the same
      int best = -1;
      for (int i = 0; i < (int)R.nodes.size(); i++)
        if (R.nodes[i].left > 0 && R.nodes[i].res == n.res && (best < 0 || flat(R.nodes[i].at, c->p) < flat(R.nodes[best].at, c->p))) best = i;
      if (best < 0) u.order = "idle";
      else u.node = best;
    } else if (go(n.at, 1.2f) && (u.work += dt) >= num(d, "gather_s", 2)) {
      double take = std::min(cap - u.carry, n.left);
      u.work = 0, u.carry += take, n.left -= take;
    }
  }
  return true;
}

// The strategy AI's one thought for a side: workers to the nodes, more workers, then the army's structure and the
// army, research when there is gold over, and an attack once the army is big enough.
void Rts::brain(Game& g, int side) {
  const json& ai = spec.value("ai", json::object());
  std::string worker, soldier;
  for (auto& [k, v] : spec["units"].items()) { // the first gatherer and the first fighter
    std::string& slot = v.value("gather", false) ? worker : soldier;
    if (slot.empty()) slot = k;
  }
  auto trainer = [&](const std::string& type) -> const Mob* {
    for (auto& c : owned)
      if (auto u = units.find(c.get()); u != units.end() && u->second.side == side && u->second.structure && alive(c)) {
        json t = spec["structures"][u->second.type].value("trains", json::array());
        if (std::find(t.begin(), t.end(), type) != t.end()) return c.get();
      }
    return nullptr;
  };
  std::string said;
  int idle_workers = 0;
  for (auto& c : owned)
    if (auto u = units.find(c.get()); u != units.end() && u->second.side == side && u->second.type == worker && u->second.order == "idle" && alive(c)) {
      int best = -1;
      for (int i = 0; i < (int)nodes.size(); i++)
        if (nodes[i].left > 0 && (best < 0 || flat(nodes[i].at, c->p) < flat(nodes[best].at, c->p))) best = i;
      if (best >= 0) u->second.order = "gather", u->second.node = best, idle_workers++;
    }
  if (idle_workers) said = "send " + std::to_string(idle_workers) + " idle workers to gather";
  int want = (int)num(ai, "workers", 4), army = (int)num(ai, "army", 4);
  bool studied = false; // with an army begun, research comes before more of it (saved for while it cannot be paid)
  if (!soldier.empty() && count(side, soldier) >= 1 && sides[side].studying.empty())
    for (auto& [k, v] : spec["research"].items()) {
      bool open = !sides[side].known.count(k);
      for (auto& n : v.value("needs", json::array())) open = open && sides[side].known.count(n);
      if (!open) continue;
      studied = true, said = study(g, side, k) ? "research " + k : "save for research " + k;
      break;
    }
  if (studied) {
  } else if (!worker.empty() && count(side, worker, true) < want) {
    if (const Mob* t = trainer(worker); t && train(g, t, worker)) said = "train a " + worker + " (" + std::to_string(count(side, worker, true)) + "/" + std::to_string(want) + ")";
  } else if (!soldier.empty()) {
    const Mob* t = trainer(soldier);
    if (!t) {
      for (auto& [k, v] : spec["structures"].items()) {
        json tr = v.value("trains", json::array());
        if (std::find(tr.begin(), tr.end(), soldier) != tr.end() && build(g, side, k)) { said = "build a " + k + " to train " + soldier + "s"; break; }
        if (std::find(tr.begin(), tr.end(), soldier) != tr.end()) { said = "save for a " + k; break; }
      }
    } else if (units[t].queue.empty() && train(g, t, soldier)) said = "train a " + soldier + " (" + std::to_string(count(side, soldier, true)) + " in the army)";
  }
  std::vector<MobP> ready;
  for (auto& c : owned)
    if (auto u = units.find(c.get()); u != units.end() && u->second.side == side && u->second.type == soldier && u->second.order == "idle" && alive(c)) ready.push_back(c);
  if ((int)ready.size() >= army)
    if (MobP f = nearest_foe(side, sides[side].base, 1e9f, true)) order(g, ready, f->p, f), said = "attack with " + std::to_string(ready.size()) + " " + soldier + "s";
  if (side == 0 && !said.empty()) doing = said;
}

static void replay(Game& g, int) {
  auto next = Rts::make(g.rec);
  if (!g.arena || !g.rts || !next) return;
  const int end_seat = RTS_SEAT + (int)g.rts->sides.size();
  std::erase_if(g.arena->mobs.live, [&](const MobP& mob) { return mob->seat >= RTS_SEAT && mob->seat < end_seat; });
  g.rts = std::move(next);
  Ui::restart(g);
  Cursor::setup(g);
  Map::setup(g);
  g.rts->setup(g);
}

static void finish(Game& g, const Rts& rts, int enemy_sides_left) {
  const bool lost = rts.sides.front().out;
  std::string lines;
  if (Ui::results_enabled(g, "rts") && (!lost || Failure::terminal(g.rec))) {
    const int sides_left = enemy_sides_left + !lost;
    std::string winner = sides_left == 0 ? "DRAW" : "UNDECIDED";
    if (sides_left == 1)
      winner = std::find_if(rts.sides.begin(), rts.sides.end(), [](const Rts::Side& side) { return !side.out; })->name;

    int units = 0, structures = 0;
    for (const auto& entry : rts.units) {
      const auto& unit = entry.second;
      if (unit.side != 0) continue;
      if (unit.structure) ++structures;
      else ++units;
    }
    const int defeated = (int)rts.sides.size() - 1 - enemy_sides_left;
    lines = Ui::result_lines(g, "rts", {{"winner", winner}, {"time", rts.elapsed}, {"surviving_units", units},
                                        {"structures", structures}, {"enemy_sides_defeated", defeated}});
  }
  Ui::act(g, lost ? "lose" : "win");
  if (!lines.empty() && g.ui && !g.ui->panels.empty()) {
    auto& panel = g.ui->panels.back();
    panel.text = std::move(lines);
    panel.pick = replay;
    g.ui->bot_t = 0;
  }
}

void Rts::tick(Game& g, float dt) {
  if (over || !g.arena) return;
  elapsed += dt;
  for (int i = (int)owned.size() - 1; i >= 0; i--) // the fallen are forgotten (a structure's queue with it)
    if (!alive(owned[i])) units.erase(owned[i].get()), owned.erase(owned.begin() + i);
  for (int s = 0; s < (int)sides.size(); s++) {
    if (sides[s].out) continue;
    bool any = false;
    for (auto& [p, u] : units) any |= u.side == s && u.structure;
    if (!any) sides[s].out = true, tell(g, "rts_out", sides[s].name);
  }
  int left = 0;
  for (size_t s = 1; s < sides.size(); s++) left += !sides[s].out;
  if (sides[0].out || !left) {
    over = true;
    return finish(g, *this, left);
  }
  // production and research
  for (auto& c : std::vector<MobP>(owned)) {
    auto it = units.find(c.get());
    if (it == units.end() || it->second.queue.empty()) continue;
    Unit& u = it->second;
    std::string type = u.queue[0];
    if ((u.prog += dt) < stat(u.side, type, "time", 5)) continue;
    u.prog = 0, u.queue.erase(u.queue.begin());
    glm::vec3 to = sides[u.side == 0 ? 1 : 0].base - c->p;
    add(g, u.side, type, c->p + normalized(glm::vec3(to.x, 0, to.z) + glm::vec3(0.01f, 0, 0)) * (rad(*c) + 1.0f) + forward_at(owned.size() * 0.7) * 0.5f, false);
    tell(g, "rts_trained", type);
  }
  for (auto& s : sides)
    if (!s.studying.empty() && (s.study_t += dt) >= num(spec["research"][s.studying], "time", 10))
      s.known.insert(s.studying), tell(g, "rts_research", s.studying), s.studying = "";
  // the player: G trains at the selected structures, Z starts research, right-clicks order the selection
  bool tk = g.held("train"), rk = g.held("research");
  if (tk && !train_was && g.cursor)
    for (auto& p : Cursor::selected(g))
      if (auto it = units.find(p.mob.get()); p.mob && it != units.end() && it->second.side == 0 && it->second.structure) {
        json t = spec["structures"][it->second.type].value("trains", json::array());
        if (!t.empty()) train(g, p.mob.get(), t[0]);
      }
  if (rk && !study_was)
    for (auto& [k, v] : spec["research"].items()) if (study(g, 0, k)) break;
  train_was = tk, study_was = rk;
  if (g.cursor)
    for (auto& o : Cursor::orders(g)) {
      if (g.ai) continue; // the auto-player plays its side by the brain below, not by its clicks
      std::vector<MobP> group;
      for (auto& p : o.group) if (p.mob) group.push_back(p.mob);
      order(g, group, o.point, o.target.mob);
    }
  float every = num(spec.value("ai", json::object()), "think", 1);
  for (int s = 0; s < (int)sides.size(); s++)
    if ((s > 0 || g.ai) && !sides[s].out && (sides[s].think_t += dt) >= every) sides[s].think_t = 0, brain(g, s);
}

std::string Rts::goal() const {
  std::string foes;
  for (size_t s = 1; s < sides.size(); s++) if (!sides[s].out) foes += (foes.empty() ? "" : ", ") + sides[s].name;
  return "win the battle as " + sides[0].name + ": destroy every structure of " + (foes.empty() ? "the others" : foes);
}

std::string Rts::plan(const std::string& how) const {
  std::string s;
  for (auto& [k, v] : sides[0].res) s += k + " " + std::to_string((int)v) + ", ";
  for (auto& [k, v] : spec["units"].items()) s += std::to_string(count(0, k)) + " " + k + "s, ";
  s += sides[0].studying.empty() ? std::to_string(sides[0].known.size()) + " researched" : "researching " + sides[0].studying;
  return s + (doing.empty() ? (how.empty() ? "" : ": " + how) : ": " + doing);
}

void Rts::draw(const Game& g, uint8_t* px, int w, int h) const {
  std::string line;
  for (auto& [k, v] : sides[0].res) line += to_upper(k) + " " + std::to_string((int)(bank && k.size() ? bank(const_cast<Game&>(g), k, 0) : v)) + "  ";
  int q = 0;
  for (auto& [p, u] : units) if (u.side == 0) q += (int)u.queue.size();
  line += "QUEUE " + std::to_string(q) + (sides[0].studying.empty() ? "" : "  RESEARCH " + to_upper(sides[0].studying));
  hud_put_text(px, w, h, 8, 4, h - 12, glm::vec4(1), line, 2);
  if (!g.cursor) return;
  for (auto& c : owned) { // a bar in the side's colour over each, as long as its health
    auto u = units.find(c.get());
    if (u == units.end() || !alive(c) || Map::hidden(g, c->p)) continue;
    bool front;
    glm::vec2 s = Cursor::screen(g, c->p + glm::vec3(0, c->k().value("h", 1.0f) + 0.3f, 0), &front);
    if (!front) continue;
    float bw = u->second.structure ? 16 : 8, part = (float)std::clamp(c->hp / u->second.max, 0.0, 1.0);
    glm::vec3 col = sides[u->second.side].colour;
    hud_put_fill(px, w, h, floorf(s.x - bw / 2), floorf(s.y), bw, 2, glm::vec4(0, 0, 0, 0.7f));
    hud_put_fill(px, w, h, floorf(s.x - bw / 2), floorf(s.y), floorf(bw * part), 2, glm::vec4(col, 1));
  }
  for (auto& n : nodes) {
    bool front;
    glm::vec2 s = Cursor::screen(g, n.at, &front);
    if (front && n.left > 0) hud_put_fill(px, w, h, floorf(s.x - 3), floorf(s.y - 3), 6, 6, glm::vec4(1, 0.85f, 0.2f, 1));
  }
}

json Rts::save(const Game& g) const {
  json sd = json::array(), nd = json::array(), ud = json::array();
  for (auto& s : sides) sd.push_back({{"res", s.res}, {"known", s.known}, {"studying", s.studying}, {"t", {s.study_t, s.think_t}}, {"out", s.out}});
  for (auto& n : nodes) nd.push_back(n.left);
  const auto& live = g.arena->mobs.live;
  auto idx = [&](const Mob* p) { for (int i = 0; i < (int)live.size(); i++) if (live[i].get() == p) return i; return -1; };
  for (auto& [p, u] : units)
    ud.push_back({{"i", idx(p)}, {"side", u.side}, {"type", u.type}, {"s", u.structure}, {"order", u.order}, {"to", {u.to.x, u.to.y, u.to.z}}, {"foe", idx(u.foe.lock().get())},
                  {"node", u.node}, {"n", {u.carry, u.work, u.cool, u.max, u.prog}}, {"queue", u.queue}});
  return {{"sides", sd}, {"nodes", nd}, {"units", ud}, {"over", over}, {"elapsed", elapsed}};
}

void Rts::load(Game& g, const json& j) {
  for (size_t i = 0; i < sides.size() && i < j["sides"].size(); i++) {
    const json& s = j["sides"][i];
    sides[i].res = s["res"].get<std::map<std::string, double>>(), sides[i].known = s["known"].get<std::set<std::string>>();
    sides[i].studying = s["studying"], sides[i].study_t = s["t"][0], sides[i].think_t = s["t"][1], sides[i].out = s["out"];
  }
  for (size_t i = 0; i < nodes.size() && i < j["nodes"].size(); i++) nodes[i].left = j["nodes"][i];
  units.clear(), owned.clear();
  const auto& live = g.arena->mobs.live;
  for (auto& x : j["units"]) {
    int i = x["i"];
    if (i < 0 || i >= (int)live.size()) continue;
    Unit u;
    u.side = x["side"], u.type = x["type"], u.structure = x["s"], u.order = x["order"], u.to = v3(x["to"]), u.node = x["node"];
    u.carry = x["n"][0], u.work = x["n"][1], u.cool = x["n"][2], u.max = x["n"][3], u.prog = x["n"][4], u.queue = x["queue"].get<std::vector<std::string>>();
    if (int f = x["foe"]; f >= 0 && f < (int)live.size()) u.foe = live[f];
    units[live[i].get()] = u, owned.push_back(live[i]);
  }
  over = j["over"];
  elapsed = j.value("elapsed", 0.0);
}
