// Base management_economy (economy.h says what a record turns on). Behaviour here; every number and name in the
// record's "economy" over DEFAULTS. Per rules step: one pass over the producers, goods and loans (short lists). The
// auto-player's choice (a few rate sums per thing it could buy) runs at most every 0.35 s; the panel's rows are made
// again each step (a dozen short strings). Nothing here reads a file or touches the picture.
#include "economy.h"
#include "achievements.h"
#include "clock.h"
#include "game.h"
#include "gd.h"
#include "pack.h"
#include "progress.h"
#include "ui_kit.h"
#include <SDL3/SDL_keyboard.h>
#include <algorithm>
#include <cmath>
using nlohmann::json;

static const double NEVER = 1e300;
static const char* DEFAULTS = R"({"per": "second", "main": "", "panel": true, "hud": true, "offline_max_h": 8,
  "offline_rate": 1, "autosave_s": 30, "resources": {}, "producers": [], "upgrades": [], "income": {}, "upkeep": {},
  "market": {}, "loans": {}})";

using Flow = std::map<std::string, double>;
using Ledger = std::map<std::string, Flow>; // a line of the ledger -> resource -> per second (per turn)

static double num(const json& j, const std::string& k, double fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<double>() : fb; }
static const json& obj(const json& j, const std::string& k) {
  static const json none = json::object();
  return j.is_object() && j.contains(k) && j[k].is_object() ? j[k] : none;
}
static double at(const Flow& f, const std::string& k) { auto it = f.find(k); return it == f.end() ? 0 : it->second; }
static double at(const std::map<std::string, double>& f, const std::string& k, double fb) { auto it = f.find(k); return it == f.end() ? fb : it->second; }
static bool per_turn(const Game& g) { return g.econ->spec.value("per", "second") == "turn"; }
static std::string unit(const Game& g) { return per_turn(g) ? "/TURN" : "/S"; }
static const json& res_def(const Game& g, const std::string& r) { return obj(obj(g.econ->spec, "resources"), r); }
static bool known(const Game& g, const std::string& r) { return obj(g.econ->spec, "resources").contains(r) || (r == "money" && g.pack); }
static const json* find(const std::vector<json>& v, const std::string& id) {
  for (auto& x : v)
    if (x.value("id", "") == id) return &x;
  return nullptr;
}
static const json* prod(const EconState& s, const std::string& id) { return find(s.prods, id); }
static const json* upg(const EconState& s, const std::string& id) { return find(s.ups, id); }

static std::string called(const Game& g, const std::string& id) {
  const EconState& s = *g.econ;
  const json* d = &res_def(g, id);
  if (d->empty()) d = prod(s, id) ? prod(s, id) : upg(s, id) ? upg(s, id) : nullptr;
  if (!d) d = &obj(obj(s.spec, "market"), id);
  if (d->empty()) d = &obj(obj(s.spec, "loans"), id);
  if (d->is_object() && d->contains("called")) return (*d)["called"].get<std::string>();
  if (id == "money" && g.pack) return g.pack->called("money");
  return to_upper(replace_all(id, "_", " "));
}

static std::string main_res(const Game& g) {
  std::string m = g.econ->spec.value("main", "");
  if (!m.empty()) return m;
  const json& rs = obj(g.econ->spec, "resources");
  if (rs.contains("money") || (g.pack && rs.empty())) return "money";
  return rs.empty() ? "money" : rs.begin().key();
}

// ---------- stores ----------
double Econ::get(const Game& g, const std::string& r) {
  if (!g.econ) return 0;
  if (r == "money" && g.pack) return g.pack->money; // the one wallet
  return at(g.econ->store, r, 0);
}
static void put(Game& g, const std::string& r, double v) {
  if (r == "money" && g.pack) g.pack->set_money(v);
  else g.econ->store[r] = v;
}
static bool may_owe(const Game& g, const std::string& r) {
  const json& d = res_def(g, r);
  if (d.contains("negative") && d["negative"].is_boolean()) return d["negative"].get<bool>();
  const json& b = g.econ->spec.value("bankrupt", json());
  return r == "money" || (b.is_object() && b.value("res", "money") == r);
}
static double owned(const EconState& s, const std::string& p) { return at(s.own, p, 0); }
static double cap(const Game& g, const EconState& s, const std::string& r) {
  const json& d = res_def(g, r);
  bool has = d.contains("cap") && d["cap"].is_number();
  double c = has ? d["cap"].get<double>() : 0;
  for (auto& p : s.prods)
    if (double n = owned(s, p["id"]); n > 0 && obj(p, "cap").contains(r)) c += n * num(p["cap"], r, 0), has = true; // storage a producer adds (a warehouse)
  const double resource_cap = has ? c : NEVER;
  return r == "money" && g.pack ? std::min(resource_cap, g.pack->money_cap()) : resource_cap;
}

double Econ::add(Game& g, const std::string& r, double n) {
  if (!g.econ || n == 0) return 0;
  EconState& s = *g.econ;
  double have = get(g, r);
  if (n > 0) {
    n = std::min(n, std::max(0.0, cap(g, s, r) - have));
    s.earned[r] += n, s.total[r] += n;
  } else if (!may_owe(g, r)) n = std::max(n, -std::max(0.0, have));
  put(g, r, have + n);
  return n;
}

// ---------- multipliers, costs, what can be bought ----------
static double prod_mult(const EconState& s, const std::string& p) {
  double m = 1;
  for (auto& u : s.ups)
    if (s.bought.count(u["id"])) m *= num(obj(u, "times"), p, 1) * num(obj(u, "times"), "*", 1);
  return m;
}
static double res_mult(const EconState& s, const std::string& r) {
  double m = 1;
  for (auto& u : s.ups)
    if (s.bought.count(u["id"])) m *= num(obj(u, "all"), r, 1);
  const json& pr = obj(s.spec, "prestige");
  if (!pr.empty() && r != pr.value("res", "")) m *= 1 + num(pr, "bonus", 0.1) * s.points;
  return m;
}
static double click_gain(const EconState& s, const std::string& r) {
  const json& c = obj(s.spec, "click");
  if (!obj(c, "gives").contains(r)) return 0;
  double m = 1;
  for (auto& u : s.ups)
    if (s.bought.count(u["id"])) m *= num(u, "click", 1);
  return num(c["gives"], r, 0) * m * res_mult(s, r);
}

static Flow cost_of(const EconState& s, const std::string& id) {
  Flow c;
  if (const json* p = prod(s, id)) {
    double n = owned(s, id), gr = num(*p, "growth", 1.15), st = num(*p, "step", 0);
    for (auto& [r, v] : obj(*p, "cost").items()) c[r] = v.get<double>() * pow(gr, n) + st * n;
  } else if (const json* u = upg(s, id))
    for (auto& [r, v] : obj(*u, "cost").items()) c[r] = v.get<double>();
  return c;
}
static bool afford(const Game& g, const Flow& c) {
  for (auto& [r, v] : c)
    if (Econ::get(g, r) < v - 1e-9) return false;
  return true;
}
static std::string cost_text(const Game& g, const Flow& c) {
  std::vector<std::string> parts;
  for (auto& [r, v] : c) parts.push_back(Ui::num(ceil(v - 1e-9)) + " " + called(g, r));
  return join(parts, " ");
}
static bool unlocked(const EconState& s, const std::string& p) {
  for (auto& u : s.ups)
    if (s.bought.count(u["id"]))
      for (auto& x : u.value("unlock", json::array()))
        if (x == p) return true;
  return false;
}
static bool shown(const Game& g, const EconState& s, const json& d, bool upgrade) {
  std::string id = d["id"];
  if (upgrade) {
    if (s.bought.count(id)) return false;
    for (auto& a : d.value("after", json::array()))
      if (a.is_string() && !s.bought.count(a.get<std::string>())) return false;
  } else if (d.value("locked", false) && !unlocked(s, id)) return false;
  return Ui::can(g, d.value("need", json::object()));
}
static bool full(const json& p, const EconState& s) { return num(p, "max", 0) > 0 && owned(s, p["id"]) >= num(p, "max", 0); }
static bool can_buy(const Game& g, const std::string& id) {
  const EconState& s = *g.econ;
  const json* p = prod(s, id);
  const json* u = p ? nullptr : upg(s, id);
  if (!p && !u) return false;
  if (!shown(g, s, p ? *p : *u, !p) || (p && full(*p, s))) return false;
  return afford(g, cost_of(s, id));
}

// ---------- rates: what each producer, flat income and sale moves a second (a turn) ----------
static double wanted(const Game& g, const EconState& s, const std::string& good, const json& m) {
  double price = at(s.price, good, num(m, "price", 1)), fair = std::max(1e-9, num(m, "fair", num(m, "price", 1)));
  double by = m.contains("demand_by") && m["demand_by"].is_string() ? Ui::value(g, m["demand_by"]) : 1;
  return num(m, "demand", 1) * pow(fair / std::max(1e-9, price), num(m, "elastic", 1.5)) * at(s.rating, good, 1) * by;
}
// shortcut: an input short in stock is taken as supplied by the last pass's makers (3 passes), ignoring rival users;
// exact for chains of up to three steps with one user each, which is what the tick itself settles to.
static Flow flows(const Game& g, const EconState& s, Ledger* led = nullptr) {
  Flow gross, net;
  for (int pass = 0; pass < 3; pass++) {
    Flow made, now;
    Ledger L;
    for (auto& p : s.prods) {
      std::string id = p["id"];
      double n = owned(s, id), f = 1;
      if (n <= 0) continue;
      for (auto& [r, a] : obj(p, "uses").items())
        if (double need = n * a.get<double>(); need > 0 && Econ::get(g, r) < need) f = std::min(f, std::clamp(pass ? at(gross, r) / need : 1.0, 0.0, 1.0));
      Flow& l = L[called(g, id) + " x" + Ui::num(n)];
      for (auto& [r, a] : obj(p, "uses").items()) now[r] -= f * n * a.get<double>(), l[r] -= f * n * a.get<double>();
      for (auto& [r, a] : obj(p, "makes").items()) {
        double v = f * n * a.get<double>() * prod_mult(s, id) * res_mult(s, r);
        made[r] += v, now[r] += v, l[r] += v;
      }
      for (auto& [r, a] : obj(p, "upkeep").items()) now[r] -= n * a.get<double>(), l[r] -= n * a.get<double>();
    }
    for (auto& [r, a] : obj(s.spec, "income").items()) now[r] += a.get<double>(), L["INCOME"][r] += a.get<double>();
    for (auto& [r, a] : obj(s.spec, "upkeep").items()) now[r] -= a.get<double>(), L["UPKEEP"][r] -= a.get<double>();
    for (auto& [good, m] : obj(s.spec, "market").items()) {
      double w = wanted(g, s, good, m), sold = Econ::get(g, good) >= w ? w : std::min(w, std::max(0.0, at(made, good)));
      std::string into = m.value("into", "money");
      now[good] -= sold, now[into] += sold * at(s.price, good, num(m, "price", 1));
      Flow& l = L[called(g, good) + " SALES"];
      l[good] -= sold, l[into] += sold * at(s.price, good, num(m, "price", 1));
    }
    gross = made, net = now;
    if (led) *led = L;
  }
  return net;
}
double Econ::rate(const Game& g, const std::string& r) { return g.econ ? at(flows(g, *g.econ), r) : 0; }

// ---------- the rules ----------
static void reset(Game& g, bool all) {
  EconState& s = *g.econ;
  const json& pr = obj(s.spec, "prestige");
  std::string keep_res = pr.value("res", "");
  for (auto& [r, d] : obj(s.spec, "resources").items())
    if (r != keep_res || all) put(g, r, num(d, "start", 0));
  s.own.clear();
  for (auto& p : s.prods)
    if (num(p, "start", 0) > 0) s.own[p["id"].get<std::string>()] = num(p, "start", 0);
  std::set<std::string> kept;
  for (auto& u : s.ups)
    if (!all && s.bought.count(u["id"]) && u.value("keep", false)) kept.insert(u["id"].get<std::string>());
  s.bought = kept, s.earned.clear(), s.debt.clear(), s.loan_t.clear(), s.price.clear(), s.rating.clear(), s.broke_t = 0;
  for (auto& [good, m] : obj(s.spec, "market").items()) s.price[good] = num(m, "price", 1), s.rating[good] = 1;
  if (all) s.total.clear(), s.points = 0, s.turns = 0, s.over = false, s.t = 0;
}

void Econ::step(Game& g, double dt) {
  EconState& s = *g.econ;
  for (auto& p : s.prods) {
    std::string id = p["id"];
    double n = owned(s, id), f = 1;
    if (n <= 0) continue;
    for (auto& [r, a] : obj(p, "uses").items())
      if (double need = n * a.get<double>() * dt; need > 0) f = std::min(f, std::max(0.0, get(g, r)) / need);
    for (auto& [r, a] : obj(p, "uses").items()) add(g, r, -f * n * a.get<double>() * dt);
    for (auto& [r, a] : obj(p, "makes").items()) add(g, r, f * n * a.get<double>() * dt * prod_mult(s, id) * res_mult(s, r));
    for (auto& [r, a] : obj(p, "upkeep").items()) add(g, r, -n * a.get<double>() * dt);
  }
  for (auto& [r, a] : obj(s.spec, "income").items()) add(g, r, a.get<double>() * dt);
  for (auto& [r, a] : obj(s.spec, "upkeep").items()) add(g, r, -a.get<double>() * dt);
  for (auto& [good, m] : obj(s.spec, "market").items()) { // demand by price and rating; the rating eases toward what the price and the shelves earn
    double want = wanted(g, s, good, m) * dt, sold = std::min(want, std::max(0.0, get(g, good)));
    double price = at(s.price, good, num(m, "price", 1)), fair = std::max(1e-9, num(m, "fair", num(m, "price", 1)));
    add(g, good, -sold), add(g, m.value("into", "money"), sold * price);
    double served = want > 1e-12 ? sold / want : 1;
    double target = std::clamp(1 - num(m, "sensitivity", 1) * (price / fair - 1), 0.0, 1.0) * (0.5 + 0.5 * served);
    double& r = s.rating[good];
    r += (target - r) * std::min(1.0, num(m, "ease", 0.2) * dt);
  }
  for (auto& [id, l] : obj(s.spec, "loans").items()) { // interest on what is owed, every "every" seconds (turns)
    if (at(s.debt, id, 0) <= 0) continue;
    double& t = s.loan_t[id];
    for (t += dt; t >= num(l, "every", 60); t -= num(l, "every", 60)) s.debt[id] *= 1 + num(l, "interest", 0.1);
  }
}

static void bankrupt(Game& g, double dt) {
  EconState& s = *g.econ;
  const json& b = s.spec.value("bankrupt", json());
  if (!b.is_object()) return;
  if (Econ::get(g, b.value("res", "money")) >= num(b, "below", 0)) return void(s.broke_t = 0);
  if ((s.broke_t += dt) < num(b, "grace", 10)) return;
  s.over = true;
  g.happened("bankrupt", b.value("res", "money"));
  Ui::act(g, "lose");
}

static void buy(Game& g, const std::string& id) {
  EconState& s = *g.econ;
  if (!can_buy(g, id)) return void(g.sfx("ui_denied"));
  for (auto& [r, v] : cost_of(s, id)) put(g, r, Econ::get(g, r) - v);
  if (prod(s, id)) s.own[id] += 1;
  else s.bought.insert(id);
  g.sfx("pickup_coin");
  g.happened("bought", id);
}

void Econ::own(Game& g, const std::string& p, int n) {
  if (!g.econ || !prod(*g.econ, p)) return;
  g.econ->own[p] = std::max(0.0, owned(*g.econ, p) + n);
}

static double prestige_gain(const Game& g, const EconState& s) {
  const json& pr = obj(s.spec, "prestige");
  if (pr.empty()) return 0;
  std::string from = pr.value("from", main_res(g));
  return floor(pow(std::max(0.0, at(s.earned, from, 0)) / std::max(1e-9, num(pr, "scale", 1000)), num(pr, "power", 0.5)));
}
static void prestige(Game& g) {
  EconState& s = *g.econ;
  double gain = prestige_gain(g, s);
  if (gain < 1) return void(g.sfx("ui_denied"));
  std::string res = obj(s.spec, "prestige").value("res", "");
  s.points += gain;
  reset(g, false);
  if (!res.empty()) put(g, res, s.points);
  g.sfx("level_clear");
  g.happened("prestige", Ui::num(gain));
}

static void end_turn(Game& g) {
  EconState& s = *g.econ;
  if (!per_turn(g) || s.over) return;
  Econ::step(g, 1), s.turns++;
  g.happened("turn", std::to_string(s.turns));
  bankrupt(g, 1);
}

static void borrow(Game& g, const std::string& id) {
  EconState& s = *g.econ;
  const json& l = obj(obj(s.spec, "loans"), id);
  if (l.empty() || at(s.debt, id, 0) > 0) return void(g.sfx("ui_denied"));
  s.debt[id] = num(l, "amount", 100), s.loan_t[id] = 0;
  Econ::add(g, l.value("res", "money"), num(l, "amount", 100));
  g.happened("borrowed", id);
}
static void repay(Game& g, const std::string& id) {
  EconState& s = *g.econ;
  const json& l = obj(obj(s.spec, "loans"), id);
  std::string r = l.value("res", "money");
  double pay = std::min(at(s.debt, id, 0), std::max(0.0, Econ::get(g, r)));
  if (pay <= 0) return void(g.sfx("ui_denied"));
  put(g, r, Econ::get(g, r) - pay), s.debt[id] -= pay;
  if (s.debt[id] <= 1e-9) s.debt.erase(id), g.happened("repaid", id);
}

// ---------- the auto-player: what pays back soonest ----------
static std::string secs(const Game& g, double t) {
  if (t >= NEVER / 2) return "never";
  if (per_turn(g)) return Ui::num(ceil(t)) + (ceil(t) == 1 ? " turn" : " turns");
  return t < 120 ? Ui::num(ceil(t)) + " s" : t < 7200 ? Ui::num(ceil(t / 60)) + " min" : Ui::num(ceil(t / 3600)) + " h";
}
static double bot_cps(const Game& g) { return per_turn(g) ? 1 : 1.0 / std::max(0.05, g.ui ? g.ui->spec.value("bot_every", 0.35) : 0.35); }

static bool econ_aim(const Game& g, const std::string& a);
std::string Econ::best(const Game& g, std::string& why) {
  why = "";
  if (!g.econ || g.econ->over) return "";
  const EconState& s = *g.econ;
  std::string aim = Ach::aim(g), R = main_res(g), want, rest;
  bool amount = false;
  auto starts = [&](const char* p) { return aim.rfind(p, 0) == 0 ? (rest = aim.substr(strlen(p)), true) : false; };
  if (starts("/econ/")) R = rest, amount = true;
  else if (starts("/earned/") || starts("/total/") || starts("/rate/")) R = rest;
  else if (starts("/own/") || starts("/ev/bought/")) want = rest;
  if (!known(g, R)) R = main_res(g), amount = false;
  double goal_n = amount && g.ach && g.ach->goal.is_object() ? g.ach->goal.value("n", 1.0) : 0;
  const json& click = obj(s.spec, "click");
  std::string tap = click.empty() ? "" : to_upper(click.value("called", "CLICK"));
  double cps = bot_cps(g);
  Flow now = flows(g, s);
  auto eff = [&](const EconState& t, const Flow& f, const std::string& r) { return at(f, r) + (per_turn(g) ? 0 : click_gain(t, r) * cps); };
  const json& loans = obj(s.spec, "loans");
  // out of money and the bankruptcy clock running: borrow
  if (const json& b = s.spec.value("bankrupt", json()); b.is_object() && get(g, b.value("res", "money")) < num(b, "below", 0))
    for (auto& [id, l] : loans.items())
      if (at(s.debt, id, 0) <= 0 && l.value("res", "money") == b.value("res", "money"))
        return why = "borrow from the " + to_lower(called(g, id)) + ": in the red, bankrupt in " + secs(g, num(b, "grace", 10) - s.broke_t), "borrow " + id;
  for (auto& [good, m] : obj(s.spec, "market").items()) { // the fair price keeps the customers and the rating
    double p = at(s.price, good, num(m, "price", 1)), fair = num(m, "fair", num(m, "price", 1)), st = num(m, "step", 0.25);
    if (fabs(p - fair) >= st / 2)
      return why = "set the " + to_lower(called(g, good)) + " price to the fair " + Ui::num(fair) + " (higher loses customers and rating)", "price " + good + " " + (p > fair ? "-" : "") + Ui::num(st);
  }
  if (double pg = prestige_gain(g, s); pg >= 1 && (aim == "/prestige" || aim == "/ev/prestige" || (!econ_aim(g, aim) && pg >= std::max(1.0, s.points * 2)))) // never in the middle of another economy goal
    return why = "prestige for " + Ui::num(pg) + " " + to_lower(called(g, obj(s.spec, "prestige").value("res", "points"))) + " (each adds " +
                 Ui::num(num(obj(s.spec, "prestige"), "bonus", 0.1) * 100) + "% to everything made)", "prestige";
  for (auto& [id, l] : loans.items())
    if (double d = at(s.debt, id, 0); d > 0 && get(g, l.value("res", "money")) >= 2 * d)
      return why = "repay the " + to_lower(called(g, id)) + " loan (" + Ui::num(d) + ") before more interest", "repay " + id;
  // every thing it could buy: time to afford it plus the time its added rate takes to pay its price back
  struct Cand { std::string id; Flow cost; double gain = 0, score = NEVER; };
  std::vector<Cand> cs;
  auto consider = [&](const std::string& id, EconState t, Flow cost) {
    Cand c{id, cost};
    c.gain = eff(t, flows(g, t), R) - eff(s, now, R);
    double wait = 0;
    for (auto& [r, v] : cost)
      if (double have = get(g, r); have < v) {
        double inc = eff(s, now, r);
        wait = std::max(wait, inc > 1e-12 ? (v - have) / inc : NEVER);
      }
    if (id == want) c.score = -1; // the goal names it
    else if (c.gain > 1e-12 && wait < NEVER) c.score = wait + at(cost, R) / c.gain;
    if (c.score < NEVER) cs.push_back(c);
  };
  for (auto& p : s.prods)
    if (shown(g, s, p, false) && !full(p, s)) {
      EconState t = s;
      t.own[p["id"].get<std::string>()] += 1;
      consider(p["id"], t, cost_of(s, p["id"]));
    }
  for (auto& u : s.ups)
    if (shown(g, s, u, true)) {
      EconState t = s;
      t.bought.insert(u["id"].get<std::string>());
      Flow cost = cost_of(s, u["id"]);
      for (auto& x : u.value("unlock", json::array())) // an unlock is worth one of what it opens
        if (x.is_string() && prod(s, x)) t.own[x.get<std::string>()] += 1; // its own price is paid later, on its own row
      consider(u["id"], t, cost);
    }
  auto idle = [&](const std::string& saving) -> std::string {
    if (!tap.empty() && !per_turn(g)) return why = "press " + tap + " for " + to_lower(called(g, R)) + saving, "click";
    if (per_turn(g)) return why = "end the turn" + saving, "turn";
    return why = "wait for " + to_lower(called(g, R)) + saving, "";
  };
  if (cs.empty()) return idle(" (nothing to buy pays back yet)");
  std::sort(cs.begin(), cs.end(), [](const Cand& a, const Cand& b) { return a.score < b.score; });
  const Cand& b = cs[0];
  std::string what = called(g, b.id), pays = b.score < 0 ? "the goal names it" : "pays back soonest: " + secs(g, b.score) + " of " + std::to_string(cs.size());
  if (afford(g, b.cost)) {
    double e0 = eff(s, now, R), have = get(g, R);
    if (goal_n > have && b.score >= 0 && (goal_n - have + at(b.cost, R)) / std::max(e0 + b.gain, 1e-12) >= (goal_n - have) / std::max(e0, 1e-12))
      return idle(" (keep them: " + Ui::num(ceil(goal_n - have)) + " to the goal comes sooner without buying " + what + ")");
    return why = "buy " + what + " (" + pays + ")", "invest " + b.id;
  }
  for (auto& [id, l] : loans.items()) { // a loan when the buy earns its price back before the interest has doubled it
    std::string r = l.value("res", "money");
    if (at(s.debt, id, 0) <= 0 && b.cost.count(r) && get(g, r) + num(l, "amount", 100) >= b.cost.at(r) && b.gain > 0 &&
        at(b.cost, R) / b.gain < num(l, "every", 60) / std::max(1e-9, num(l, "interest", 0.1)))
      return why = "borrow " + Ui::num(num(l, "amount", 100)) + " from the " + to_lower(called(g, id)) + " to buy " + what + " now (it pays back in " +
                   secs(g, at(b.cost, R) / b.gain) + ", before the interest doubles)", "borrow " + id;
  }
  return idle(" while saving for " + what + " (" + pays + ")");
}

static bool econ_aim(const Game& g, const std::string& a) {
  for (const char* p : {"/econ/", "/earned/", "/total/", "/rate/", "/own/", "/upgrades", "/rating", "/prestige", "/turn", "/ev/prestige", "/ev/borrowed", "/ev/repaid"})
    if (a.rfind(p, 0) == 0) return true;
  return a.rfind("/ev/bought/", 0) == 0 && (prod(*g.econ, a.substr(11)) || upg(*g.econ, a.substr(11)));
}
bool Econ::aims(const Game& g) { return g.econ && econ_aim(g, Ach::aim(g)); }

std::string Econ::plan(const Game& g) {
  if (!g.ai || !aims(g)) return "";
  std::string why;
  best(g, why);
  return "open the economy panel: " + why;
}

// ---------- the panel: buy buttons, rates, the ledger ----------
static void refresh(Game& g, UiPanel& p);
static bool mine(const UiPanel& p) {
  auto f = p.refresh.target<void (*)(Game&, UiPanel&)>();
  return f && *f == &refresh;
}
static void refresh(Game& g, UiPanel& p) {
  if (!g.econ) return;
  EconState& s = *g.econ;
  s.acts.clear(), p.items.clear();
  auto row = [&](const std::string& text, const std::string& right, bool on, const std::string& act) {
    Ui::MenuItem m{text, right};
    m.on = on;
    p.items.push_back(m), s.acts.push_back(act);
  };
  std::string m = main_res(g);
  double r = Econ::rate(g, m);
  p.title = called(g, m) + " " + Ui::num(floor(Econ::get(g, m) + 1e-9)) + "  " + (r >= 0 ? "+" : "") + Ui::num(r) + unit(g) + (per_turn(g) ? "  TURN " + std::to_string(s.turns + 1) : "");
  if (const json& c = obj(s.spec, "click"); !c.empty()) row(to_upper(c.value("called", "CLICK")), "+" + Ui::num(click_gain(s, obj(c, "gives").empty() ? m : obj(c, "gives").begin().key())), true, "click");
  for (auto& q : s.prods)
    if (shown(g, s, q, false)) row(called(g, q["id"]) + " x" + Ui::num(owned(s, q["id"])), full(q, s) ? "MAX" : cost_text(g, cost_of(s, q["id"])), can_buy(g, q["id"]), "invest " + q["id"].get<std::string>());
  for (auto& u : s.ups)
    if (shown(g, s, u, true)) row(called(g, u["id"]), cost_text(g, cost_of(s, u["id"])), can_buy(g, u["id"]), "invest " + u["id"].get<std::string>());
  for (auto& [good, mk] : obj(s.spec, "market").items()) {
    double st = num(mk, "step", 0.25), pr = at(s.price, good, num(mk, "price", 1));
    row(called(g, good) + " PRICE +", Ui::num(pr), true, "price " + good + " " + Ui::num(st));
    row(called(g, good) + " PRICE -", "", pr - st >= st - 1e-9, "price " + good + " -" + Ui::num(st));
  }
  for (auto& [id, l] : obj(s.spec, "loans").items())
    if (double d = at(s.debt, id, 0); d > 0) row("REPAY " + called(g, id), Ui::num(ceil(d)), Econ::get(g, l.value("res", "money")) > 0, "repay " + id);
    else row("BORROW " + called(g, id), "+" + Ui::num(num(l, "amount", 100)), true, "borrow " + id);
  if (const json& pr = obj(s.spec, "prestige"); !pr.empty())
    row(to_upper(pr.value("called", "PRESTIGE")), "+" + Ui::num(prestige_gain(g, s)) + " " + called(g, pr.value("res", "points")), prestige_gain(g, s) >= 1, "prestige");
  if (per_turn(g)) row("END TURN", "", !s.over, "turn");
  row("LEDGER", "", true, "ledger");
  if (!Ui::of(g).screen) row("CLOSE", "", true, "close");
  p.sel = std::clamp(p.sel, 0, (int)p.items.size() - 1);
}

static int bot_pick(Game& g, std::string& why) {
  std::string a = Econ::best(g, why);
  if (!Ui::of(g).screen && (a.empty() || !Econ::aims(g))) why = "close the economy panel and go on", a = "close"; // outside screen mode it only stays open for work
  if (a.empty()) return -1;
  for (size_t i = 0; i < g.econ->acts.size(); i++)
    if (g.econ->acts[i] == a) return (int)i;
  return -1;
}

void Econ::open(Game& g) {
  if (!g.econ) return;
  UiPanel p;
  p.refresh = &refresh;
  p.pick = [](Game& g, int i) { if (g.econ && i >= 0 && i < (int)g.econ->acts.size()) Ui::act(g, g.econ->acts[i]); };
  p.bot = bot_pick;
  refresh(g, p);
  if (Ui::of(g).screen) Ui::of(g).panels.push_back(std::move(p)); // the screen itself: no open sound
  else Ui::open(g, std::move(p));
}

static void ledger_text(Game& g, UiPanel& p) {
  if (!g.econ) return;
  EconState& s = *g.econ;
  Ledger L;
  Flow net = flows(g, s, &L);
  std::string t;
  for (auto& [r, v] : net) {
    if (!known(g, r) && v == 0) continue;
    t += (t.empty() ? "" : "\n") + called(g, r) + "  " + (v >= 0 ? "+" : "") + Ui::num(v) + unit(g);
    for (auto& [line, f] : L)
      if (double x = at(f, r); fabs(x) > 1e-9) t += "\n  " + line + "  " + (x >= 0 ? "+" : "") + Ui::num(x);
  }
  for (auto& [id, d] : s.debt) t += "\nDEBT " + called(g, id) + "  " + Ui::num(ceil(d)) + " (+" + Ui::num(num(obj(obj(s.spec, "loans"), id), "interest", 0.1) * 100) + "% EVERY " + secs(g, num(obj(obj(s.spec, "loans"), id), "every", 60)) + ")";
  for (auto& [good, r] : s.rating) t += "\n" + called(g, good) + " RATING  " + Ui::num(round(r * 100)) + "%";
  if (s.points > 0) t += "\nPRESTIGE  " + Ui::num(s.points) + "  (x" + Ui::num(1 + num(obj(s.spec, "prestige"), "bonus", 0.1) * s.points) + ")";
  p.text = t.empty() ? "NOTHING MOVES YET" : to_upper(t);
}
static void open_ledger(Game& g) {
  UiPanel p;
  p.title = "LEDGER";
  p.items = {Ui::MenuItem{"BACK"}};
  p.refresh = &ledger_text;
  p.pick = [](Game& g, int) { Ui::close(g); };
  p.bot = [](Game&, std::string& why) { return why = "read the ledger and go back", 0; };
  ledger_text(g, p);
  Ui::open(g, std::move(p));
}

// ---------- the hooks ----------
static double speed(const Game& g) { // the world clock's time speed moves the economy too
  if (!g.clk) return 1;
  const json& sp = g.clk->cfg["speeds"];
  int i = g.clk->speed;
  return sp.is_array() && i >= 0 && i < (int)sp.size() && sp[i].is_number() ? sp[i].get<double>() : 1;
}

void Econ::load(Game& g) {
  g.econ = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("economy") || !g.rec["economy"].is_object()) return;
  g.econ = std::make_shared<EconState>();
  EconState& s = *g.econ;
  s.spec = json::parse(DEFAULTS);
  for (auto& [k, v] : g.rec["economy"].items()) s.spec[k] = v;
  std::pair<const char*, std::vector<json>*> lists[] = {{"producers", &s.prods}, {"upgrades", &s.ups}};
  for (auto [key, list] : lists) {
    const json& l = s.spec[key];
    if (l.is_array())
      for (auto& d : l)
        if (d.is_object() && d.contains("id")) list->push_back(d);
    if (l.is_object())
      for (auto& [id, d] : l.items())
        if (d.is_object()) list->push_back(d), list->back()["id"] = id;
  }
  reset(g, true);
  UiState& u = Ui::of(g); // an economy shows itself even in a record with no "ui"
  if (s.spec.value("hud", true) && !u.spec.contains("hud")) { // one line per resource: amount and rate
    json hud = json::array();
    const auto counter = g.rec.find("currency_hud");
    const std::string shown_resource = counter != g.rec.end() && counter->is_object() ? counter->value("resource", "money") : "money";
    for (auto& [r, d] : obj(s.spec, "resources").items())
      if (d.value("show", true) && (r != shown_resource ||
          (Ui::native_currency(g, "economy") && (r != "money" || !g.pack || Ui::native_currency(g, "wallet"))))) hud.push_back({{"kind", "label"}, {"text", called(g, r) + " {" + r + "}  {rate:" + r + "}" + unit(g)}, {"at", {4, 4 + 10 * (int)hud.size()}}});
    u.spec["hud"] = hud;
  }
  if (u.screen && s.spec.value("panel", true)) open(g);
}

void Econ::tick(Game& g, float delta) {
  if (!g.econ || g.state != "play") return;
  EconState& s = *g.econ;
  UiState& u = Ui::of(g);
  bool here = std::any_of(u.panels.begin(), u.panels.end(), mine);
  if (!u.screen && !g.ai && !g.typing && g.keys) { // the key opens and shuts the panel
    bool now = g.held("economy"); // the key table (game.h)
    if (now && !s.held) {
      if (here && mine(u.panels.back())) Ui::close(g);
      else if (u.panels.empty()) open(g);
    }
    s.held = now;
  }
  if (u.screen && s.spec.value("panel", true) && u.panels.empty() && !s.over) open(g); // back after PLAY AGAIN
  if (g.ai && !u.screen && u.panels.empty() && (s.bot_t += delta) >= 0.6 && aims(g)) { // a walking sim's auto-player opens it for an economy goal (after the plan line's 0.5 s, so "open the economy panel" shows first)
    s.bot_t = 0;
    std::string w;
    if (!best(g, w).empty()) open(g);
  }
  if (g.prog && !g.rec.contains("autosave") && (s.save_t += delta) >= num(s.spec, "autosave_s", 30)) s.save_t = 0, Progress::save_now(g); // idle games save as they run (saves "rule": "anywhere")
  if (s.over || per_turn(g)) return;
  double dt = delta * speed(g);
  s.t += dt;
  step(g, dt);
  bankrupt(g, dt);
}

void Econ::away(Game& g, double sec) {
  if (!g.econ || per_turn(g) || sec < 1) return;
  EconState& s = *g.econ;
  sec = std::min(sec, num(s.spec, "offline_max_h", 8) * 3600);
  double run = sec * num(s.spec, "offline_rate", 1);
  if (run <= 0) return;
  std::string m = main_res(g);
  double before = get(g, m);
  int n = (int)std::clamp(ceil(run / 10), 1.0, 2000.0); // 10 s pieces (at most 2000): caps and inputs bite as in play
  for (int i = 0; i < n; i++) step(g, run / n);
  double got = get(g, m) - before;
  g.happened("away_income", Ui::num(got));
  Ui::act(g, "say WHILE YOU WERE AWAY (" + to_upper(secs(g, sec)) + "): " + (got >= 0 ? "+" : "") + Ui::num(got) + " " + called(g, m));
}

void Econ::ach_view(const Game& g, json& view) {
  if (!g.econ) return;
  const EconState& s = *g.econ;
  Flow f = flows(g, s);
  for (auto& [r, d] : obj(s.spec, "resources").items()) view["econ"][r] = get(g, r), view["rate"][r] = at(f, r);
  if (g.pack) view["econ"]["money"] = g.pack->money, view["rate"]["money"] = at(f, "money");
  view["earned"] = s.earned, view["total"] = s.total, view["own"] = s.own, view["prestige"] = s.points, view["turn"] = s.turns;
  view["upgrades"] = json::object();
  for (auto& u : s.bought) view["upgrades"][u] = 1;
  double sum = 0;
  for (auto& [k, r] : s.rating) sum += r;
  view["rating"] = s.rating.empty() ? 0 : sum / s.rating.size();
}

json Econ::save(const Game& g) {
  const EconState& s = *g.econ;
  return {{"store", s.store}, {"earned", s.earned}, {"total", s.total}, {"own", s.own}, {"bought", s.bought}, {"debt", s.debt}, {"loan_t", s.loan_t},
          {"price", s.price}, {"rating", s.rating}, {"points", s.points}, {"turns", s.turns}, {"broke_t", s.broke_t}, {"over", s.over}, {"t", s.t}};
}

void Econ::restore(Game& g, const json& j) {
  if (!g.econ || !j.is_object()) return;
  EconState& s = *g.econ;
  auto m = [&](const char* k, std::map<std::string, double>& to) { if (j.contains(k) && j[k].is_object()) to = j[k].get<std::map<std::string, double>>(); };
  m("store", s.store), m("earned", s.earned), m("total", s.total), m("own", s.own), m("debt", s.debt), m("loan_t", s.loan_t), m("price", s.price), m("rating", s.rating);
  if (j.contains("bought") && j["bought"].is_array()) s.bought = j["bought"].get<std::set<std::string>>();
  s.points = num(j, "points", 0), s.turns = (int)num(j, "turns", 0), s.broke_t = num(j, "broke_t", 0), s.over = j.value("over", false), s.t = num(j, "t", 0);
}

// a walking sim's continue points and save slots keep the economy; a saved game opened later catches up the time away
static bool part = Progress::part(
    "economy", [](Game& g) { json j = g.econ ? Econ::save(g) : json(); if (g.econ) j["wall"] = Clock::now(); return j; },
    [](Game& g, const json& j, bool died) {
      if (!g.econ || !j.is_object()) return;
      Econ::restore(g, j);
      if (!died && j.contains("wall") && j["wall"].is_number()) Econ::away(g, Clock::now() - j["wall"].get<double>());
    });

// ui actions, values and the store's writes (registered once, at start)
static bool registered = [] {
  using W = std::vector<std::string>;
  auto serves = [](const Game& g, const W& w, const std::string&) { std::string why; return g.econ && !w.empty() && Econ::best(g, why) == join(w, " ") ? 3 : 0; };
  auto arg = [](const W& w, size_t i) { return w.size() > i ? w[i] : std::string(); };
  Ui::verb("click", [](Game& g, const W&) {
    if (!g.econ) return;
    for (auto& [r, v] : obj(obj(g.econ->spec, "click"), "gives").items()) Econ::add(g, r, click_gain(*g.econ, r));
  }, serves);
  Ui::verb("invest", [arg](Game& g, const W& w) { if (g.econ) buy(g, arg(w, 1)); }, serves);
  Ui::verb("borrow", [arg](Game& g, const W& w) { if (g.econ) borrow(g, arg(w, 1)); }, serves);
  Ui::verb("repay", [arg](Game& g, const W& w) { if (g.econ) repay(g, arg(w, 1)); }, serves);
  Ui::verb("prestige", [](Game& g, const W&) { if (g.econ) prestige(g); }, serves);
  Ui::verb("turn", [](Game& g, const W&) { if (g.econ) end_turn(g); }, serves);
  Ui::verb("price", [arg](Game& g, const W& w) {
    if (!g.econ || !obj(g.econ->spec, "market").contains(arg(w, 1))) return;
    const json& m = g.econ->spec["market"][arg(w, 1)];
    double& p = g.econ->price[arg(w, 1)];
    p = std::max(num(m, "step", 0.25), p + atof(arg(w, 2).c_str()));
  }, serves);
  Ui::verb("gain", [arg](Game& g, const W& w) { if (g.econ) Econ::add(g, arg(w, 1), w.size() > 2 ? atof(w[2].c_str()) : 1); });
  Ui::verb("own", [arg](Game& g, const W& w) { Econ::own(g, arg(w, 1), w.size() > 2 ? atoi(w[2].c_str()) : 1); });
  Ui::verb("econ", [](Game& g, const W&) { Econ::open(g); });
  Ui::verb("ledger", [](Game& g, const W&) { if (g.econ) open_ledger(g); });
  Ui::source([](const Game& g, const std::string& n, double& v) {
    if (!g.econ) return false;
    const EconState& s = *g.econ;
    auto tail = [&](const char* p, std::string& out) { return n.rfind(p, 0) == 0 ? (out = n.substr(strlen(p)), true) : false; };
    std::string x;
    if (known(g, n)) return v = Econ::get(g, n), true;
    if (tail("rate:", x)) return v = Econ::rate(g, x), true;
    if (tail("earned:", x)) return v = at(s.earned, x, 0), true;
    if (tail("total:", x)) return v = at(s.total, x, 0), true;
    if (tail("own:", x)) return v = owned(s, x), true;
    if (tail("cost:", x)) { Flow c = cost_of(s, x); return v = c.empty() ? 0 : c.begin()->second, true; }
    if (tail("price:", x)) return v = at(s.price, x, 0), true;
    if (tail("rating:", x)) return v = at(s.rating, x, 0), true;
    if (n == "debt") { v = 0; for (auto& [k, d] : s.debt) v += d; return true; }
    if (n == "rating") { v = 0; for (auto& [k, r] : s.rating) v += r / s.rating.size(); return true; }
    if (n == "prestige") return v = s.points, true;
    if (n == "turn") return v = s.turns, true;
    return false;
  });
  Ui::sink([](Game& g, const std::string& n, double v) {
    if (!g.econ || !known(g, n)) return false;
    double d = v - Econ::get(g, n);
    if (d > 0) Econ::add(g, n, d); // earned, and up to the cap
    else put(g, n, v);
    return true;
  });
  Ui::on_restart([](Game& g) { if (g.econ) reset(g, true); });
  return true;
}();
