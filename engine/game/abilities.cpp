// Base data_effect_interpreter (abilities.h): effects as data, a queue that resolves them front first, triggers,
// formulas, seeded random picks, descriptions made from the data, and the auto-player's look-ahead.
#include "abilities.h"
#include "game.h"
#include "log.h"
#include "ui_kit.h"
#include <algorithm>
#include <cmath>
#include <set>
using nlohmann::json;

namespace {
struct VerbE { Abl::VerbFn run; std::function<std::string(const json&, const std::string&)> about; };
std::map<std::string, VerbE>& table() { static std::map<std::string, VerbE> t; return t; }

std::string num(double v) {
  char b[32];
  snprintf(b, sizeof b, fabs(v - std::round(v)) < 1e-9 ? "%.0f" : "%.2g", v);
  return b;
}
const char* verb_of(const json& s) { // the step's verb: its first key that names one
  if (s.is_object())
    for (auto& [k, v] : s.items())
      if (table().count(k)) return table().find(k)->first.c_str();
  return nullptr;
}
json list(const json& j) { return j.is_array() ? j : j.is_null() ? json::array() : json::array({j}); }
} // namespace

int AbWorld::find(const std::string& id) const {
  for (size_t i = 0; i < units.size(); i++)
    if (units[i].id == id) return (int)i;
  return -1;
}

double AbWorld::rand01() { // splitmix64: the world's own seeded stream, copied with it into a look-ahead
  uint64_t z = (rng += 0x9E3779B97F4A7C15ull);
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull, z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
  return (double)((z ^ (z >> 31)) >> 11) / 9007199254740992.0;
}

// ---------- formulas ----------
namespace {
struct Expr {
  const AbWorld& w;
  int src, tgt;
  std::string s;
  size_t i = 0;
  void sp() { while (i < s.size() && s[i] == ' ') i++; }
  bool eat(const char* t) {
    sp();
    size_t n = strlen(t);
    if (s.compare(i, n, t) == 0) return i += n, true;
    return false;
  }
  double name(const std::string& n) {
    if (n == "turn") return w.turn;
    int who = src;
    std::string k = n;
    if (k.rfind("src.", 0) == 0) k = k.substr(4);
    else if (k.rfind("tgt.", 0) == 0) who = tgt, k = k.substr(4);
    if (who < 0 || who >= (int)w.units.size()) return 0;
    const AbUnit& u = w.units[who];
    if (k[0] == '#') { auto it = u.piles.find(k.substr(1)); return it == u.piles.end() ? 0 : (double)it->second.size(); }
    if (k == "missing_hp") return std::max(0.0, u.v("max_hp") - u.v("hp"));
    if (k.rfind("status.", 0) == 0) return Abl::stacks(u, k.substr(7));
    return u.v(k);
  }
  double atom() {
    sp();
    if (eat("(")) { double v = orr(); eat(")"); return v; }
    if (eat("-")) return -atom();
    if (eat("!")) return atom() == 0;
    size_t b = i;
    if (i < s.size() && (isdigit((unsigned char)s[i]) || s[i] == '.')) {
      while (i < s.size() && (isdigit((unsigned char)s[i]) || s[i] == '.')) i++;
      return atof(s.substr(b, i - b).c_str());
    }
    while (i < s.size() && (isalnum((unsigned char)s[i]) || s[i] == '_' || s[i] == '.' || s[i] == '#')) i++;
    if (i == b) return i++, 0; // not understood: skip one character, never loop
    return name(s.substr(b, i - b));
  }
  double mul() {
    double v = atom();
    for (;;)
      if (eat("*")) v *= atom();
      else if (eat("/")) { double d = atom(); v = d == 0 ? 0 : v / d; }
      else return v;
  }
  double add() {
    double v = mul();
    for (;;)
      if (eat("+")) v += mul();
      else if (eat("-")) v -= mul();
      else return v;
  }
  double cmp() {
    double v = add();
    if (eat("<=")) return v <= add();
    if (eat(">=")) return v >= add();
    if (eat("==")) return v == add();
    if (eat("!=")) return v != add();
    if (eat("<")) return v < add();
    if (eat(">")) return v > add();
    return v;
  }
  double andd() { double v = cmp(); while (eat("and")) { double r = cmp(); v = v != 0 && r != 0; } return v; }
  double orr() { double v = andd(); while (eat("or")) { double r = andd(); v = v != 0 || r != 0; } return v; }
};
} // namespace

double Abl::amount(const AbWorld& w, const json& n, int src, int tgt) {
  if (n.is_number()) return n.get<double>();
  if (n.is_boolean()) return n.get<bool>();
  if (!n.is_string()) return 0;
  Expr e{w, src, tgt, n.get<std::string>()};
  return e.orr();
}

int Abl::stacks(const AbUnit& u, const std::string& kind) {
  int n = 0;
  for (auto& e : u.fx.live)
    if (e.kind == kind) n += e.stacks;
  for (auto& e : u.fx.queued)
    if (e.kind == kind) n += 1;
  return n;
}

// ---------- targets ----------
std::vector<int> Abl::targets(AbWorld& w, const json& to_j, int src, int chosen, int from) {
  std::string to = to_j.is_string() ? to_j.get<std::string>() : "chosen";
  std::vector<int> out;
  int side = src >= 0 && src < (int)w.units.size() ? w.units[src].side : 0;
  auto alive = [&](int i) { return i >= 0 && i < (int)w.units.size() && !w.units[i].dead; };
  auto foes = [&] {
    std::vector<int> f;
    for (int i = 0; i < (int)w.units.size(); i++)
      if (alive(i) && w.units[i].side != side) f.push_back(i);
    return f;
  };
  if (to == "chosen" && chosen < 0) { // nobody chosen: the first foe standing (one chosen that fell: the step fizzles)
    auto f = foes();
    return f.empty() ? out : std::vector<int>{f[0]};
  }
  if (to == "self") out = {src};
  else if (to == "chosen") out = {chosen};
  else if (to == "source") out = {from};
  else if (to == "enemies") out = foes();
  else if (to == "random") {
    auto f = foes();
    if (!f.empty()) out = {f[std::min(f.size() - 1, (size_t)(w.rand01() * f.size()))]};
  } else if (to == "allies" || to == "all" || to == "others") {
    for (int i = 0; i < (int)w.units.size(); i++)
      if (to == "all" || (to == "allies" && w.units[i].side == side) || (to == "others" && i != src)) out.push_back(i);
  } else if (to == "adjacent" || to == "row") { // the chosen one's neighbours on its side (in order), or its "row" value
    int c = alive(chosen) ? chosen : (foes().empty() ? -1 : foes()[0]);
    if (c < 0) return out;
    std::vector<int> line;
    for (int i = 0; i < (int)w.units.size(); i++)
      if (alive(i) && w.units[i].side == w.units[c].side && (to == "adjacent" || w.units[i].v("row") == w.units[c].v("row"))) line.push_back(i);
    if (to == "row") return line;
    size_t at = std::find(line.begin(), line.end(), c) - line.begin();
    for (size_t k = at == 0 ? 0 : at - 1; k <= std::min(line.size() - 1, at + 1); k++) out.push_back(line[k]);
  } else out = {w.find(to)};
  std::erase_if(out, [&](int i) { return !alive(i); });
  return out;
}

// ---------- the queue ----------
void Abl::push(AbWorld& w, const json& steps, int src, int tgt, int from, int depth, bool front) {
  for (auto& s : list(steps)) {
    AbWorld::Job j{s, src, tgt, from, depth};
    if (front && w.running) w.kids.push_back(j); // made by a running step: next, in order
    else w.q.push_back(j);                       // from outside (a use, a turn start): after what is queued
  }
}

void Abl::fire(AbWorld& w, const std::string& event, int unit, int other, int depth) {
  if (depth > w.depth_cap) return void(w.log.push_back("depth cap " + event)); // a trigger chain that would never end stops here
  auto match = [&](const json& h, int owner) {
    if (!h.is_object() || h.value("on", "") != event) return;
    if (owner < 0) { // a world hook: for one unit by id, or for a side
      if (h.contains("unit") && w.find(h["unit"].get<std::string>()) != unit) return;
      if (h.contains("side") && (unit < 0 || w.units[unit].side != h["side"].get<int>())) return;
      owner = unit;
    } else if (owner != unit) return;
    push(w, h.value("do", json::array()), owner, other, other, depth, true);
  };
  for (auto& h : w.hooks) match(h, -1);
  for (int i = 0; i < (int)w.units.size(); i++)
    if (!w.units[i].dead || event == "died")
      for (auto& h : w.units[i].hooks) match(h, i);
}

static void deaths(AbWorld& w, int depth, int source = -1) {
  for (int i = 0; i < (int)w.units.size(); i++) {
    AbUnit& u = w.units[i];
    if (u.dead || !u.vals.count("hp") || u.v("hp") > 0) continue;
    u.dead = true, u.fx.clear(), u.vals["hp"] = 0;
    w.log.push_back("defeated " + u.id);
    if (w.said && !w.sim) {
      if (source >= 0 && source < (int)w.units.size() && w.units[source].side != u.side)
        w.said("defeat_credit", w.units[source].id);
      w.said("defeated", u.id);
    }
    Abl::fire(w, "died", i, -1, depth + 1);
  }
}

bool Abl::step(AbWorld& w) {
  if (w.q.empty()) return false;
  AbWorld::Job j = w.q.front();
  w.q.pop_front();
  w.steps_run++;
  if (const char* v = verb_of(j.step)) {
    static const std::set<std::string> self_first = {"heal", "shield", "change", "draw", "discard", "move_card", "summon", "remove"};
    std::vector<int> t = targets(w, j.step.value("to", json(self_first.count(v) ? "self" : "chosen")), j.src, j.tgt, j.from);
    w.running = true, w.kids.clear();
    table()[v].run(w, j, t);
    deaths(w, j.depth, j.src >= 0 ? j.src : j.from); // after every step: later steps aimed at the fallen fizzle, "died" hooks come next
    w.running = false;
    for (size_t k = w.kids.size(); k-- > 0;) w.q.push_front(w.kids[k]);
    w.kids.clear();
  } else w.log.push_back("not a verb " + j.step.dump());
  return true;
}

int Abl::resolve(AbWorld& w) {
  int n = 0;
  while (n < w.max_steps && step(w)) n++;
  if (!w.q.empty()) w.log.push_back("max steps"), w.q.clear(); // shortcut: a runaway queue is dropped whole, logged
  return n;
}

bool Abl::use(AbWorld& w, int src, const json& ability, int tgt) {
  if (src < 0 || src >= (int)w.units.size() || w.units[src].dead) return false;
  json steps = ability, def;
  std::string id = ability.is_string() ? ability.get<std::string>() : "";
  if (!id.empty()) {
    if (!w.defs.contains(id)) return w.log.push_back("no ability " + id), false;
    def = w.defs[id], steps = def.value("do", json::array());
    json cost = def.value("cost", json::object()); // kept: a range-for over a temporary's items() dangles
    for (auto& [k, n] : cost.items())
      if (w.units[src].v(k) < amount(w, n, src, tgt)) return false;
    for (auto& [k, n] : cost.items()) w.units[src].vals[k] -= amount(w, n, src, tgt);
  }
  w.log.push_back("use " + w.units[src].id + " " + (id.empty() ? "steps" : id));
  if (w.said && !w.sim && !id.empty()) w.said("ability", id);
  push(w, steps, src, tgt, -1, 0, false);
  fire(w, "played", src, tgt, 1); // after the ability's own steps: "when played" never runs before what was played
  return true;
}

void Abl::turn_start(AbWorld& w, int unit) {
  if (unit < 0 || unit >= (int)w.units.size() || w.units[unit].dead) return;
  AbUnit& u = w.units[unit];
  u.fx.tick(1.0, u.v("hp"), u.v("max_hp") > 0 ? u.v("max_hp") : 1e9, [&](double d) { u.vals["hp"] += d; });
  deaths(w, 0);
  if (!w.units[unit].dead) fire(w, "turn_start", unit);
  resolve(w);
}

void Abl::tick(AbWorld& w, double dt) {
  for (auto& u : w.units)
    if (!u.dead && !u.fx.empty()) u.fx.tick(dt, u.v("hp"), u.v("max_hp") > 0 ? u.v("max_hp") : 1e9, [&](double d) { u.vals["hp"] += d; });
  deaths(w, 0);
}

bool Abl::over(const AbWorld& w, int side) {
  for (auto& u : w.units)
    if (u.side == side && !u.dead) return false;
  return true;
}

// ---------- load ----------
int Abl::add_unit(AbWorld& w, const std::string& id, const json& u) {
  AbUnit a;
  a.id = id, a.side = u.value("side", 0), a.hooks = u.value("hooks", json::array());
  json vals = u.value("vals", json::object()), piles = u.value("piles", json::object()); // kept (items() of a temporary dangles)
  for (auto& [k, v] : vals.items())
    if (v.is_number()) a.vals[k] = v.get<double>();
  if (a.vals.count("hp") && !a.vals.count("max_hp")) a.vals["max_hp"] = a.vals["hp"];
  for (auto& [k, p] : piles.items())
    for (auto& c : list(p)) a.piles[k].push_back(c.is_string() ? c.get<std::string>() : c.dump());
  a.fx.book = w.book.get();
  for (auto& n : u.value("immune", json::array())) a.fx.immune.push_back(n.get<std::string>());
  w.units.push_back(std::move(a));
  return (int)w.units.size() - 1;
}

void Abl::load(AbWorld& w, const json& spec, const json& rec) {
  w = AbWorld{};
  w.book = std::make_shared<FxBook>();
  w.book->load(rec); // game/effects.json + the record's "effects" kinds
  json kinds = spec.value("kinds", json::object()), units = spec.value("units", json::object()); // kept (items() of a temporary dangles)
  for (auto& [id, k] : kinds.items()) w.book->add(id, Json::parse(k.dump()));
  w.defs = spec.value("defs", json::object()), w.templates = spec.value("templates", json::object()), w.hooks = spec.value("hooks", json::array());
  w.rng = spec.value("seed", 1ull), w.depth_cap = spec.value("depth", 16), w.max_steps = spec.value("max_steps", 2000);
  if (units.is_array()) // a list keeps its order (adjacent, rows); an object's units come in name order
    for (auto& u : units) add_unit(w, u.value("id", "unit" + std::to_string(w.units.size())), u);
  else
    for (auto& [id, u] : units.items()) add_unit(w, id, u);
}

// ---------- descriptions ----------
static std::string amt_text(const json& n) {
  if (!n.is_string()) return num(n.is_number() ? n.get<double>() : 1);
  std::string s = n.get<std::string>(), out;
  for (auto [a, b] : std::vector<std::pair<std::string, std::string>>{{"src.", ""}, {"tgt.", "target's "}, {"#", "cards in "}, {"status.", ""}, {"_", " "}}) {
    for (size_t p; (p = s.find(a)) != std::string::npos;) s.replace(p, a.size(), b);
  }
  return "(" + s + ")";
}
static std::string to_text(const json& s, const char* fallback) {
  std::string to = s.value("to", std::string(fallback));
  if (to == "enemies") return " to all enemies";
  if (to == "random") return " to a random enemy";
  if (to == "allies") return " to all allies";
  if (to == "all") return " to everyone";
  if (to == "adjacent") return " to the target and its neighbours";
  if (to == "row") return " to the target's row";
  if (to == "source") return " to whoever set it off";
  if (to == "self" || to == "chosen") return "";
  return " to " + to;
}
static std::string steps_text(const AbWorld& w, const json& steps);
static std::string step_text(const AbWorld& w, const json& s) {
  const char* v = verb_of(s);
  if (!v) return "";
  auto& e = table()[v];
  std::string n = amt_text(s[v]);
  if (e.about) return e.about(s, n);
  std::string t = std::string(v);
  if (t == "repeat") return n + " times: " + steps_text(w, s.value("do", json::array()));
  if (t == "if") {
    std::string out = "if " + amt_text(s[v]).substr(1, amt_text(s[v]).size() - 2) + ": " + steps_text(w, s.value("then", json::array()));
    if (s.contains("else")) out += "; otherwise " + steps_text(w, s["else"]);
    return out;
  }
  if (t == "choose") {
    std::vector<std::string> o;
    for (auto& c : list(s[v])) o.push_back(steps_text(w, c));
    std::string j;
    for (size_t i = 0; i < o.size(); i++) j += (i ? " or " : "") + o[i];
    return "choose one: " + j;
  }
  if (t == "ability") return "use " + (s[v].is_string() && w.defs.contains(s[v].get<std::string>()) ? w.defs[s[v].get<std::string>()].value("name", s[v].get<std::string>()) : s[v].dump());
  return t + " " + n + to_text(s, "chosen");
}
static std::string steps_text(const AbWorld& w, const json& steps) {
  std::string out;
  for (auto& s : list(steps))
    if (std::string t = step_text(w, s); !t.empty()) out += (out.empty() ? "" : ", then ") + t;
  return out;
}

std::string Abl::describe(const AbWorld& w, const json& ability) {
  json steps = ability;
  if (ability.is_string() && w.defs.contains(ability.get<std::string>())) {
    const json& d = w.defs[ability.get<std::string>()];
    if (d.contains("text")) return d["text"]; // a hand-written line wins
    steps = d.value("do", json::array());
  } else if (ability.is_object() && ability.contains("do")) steps = ability["do"];
  std::string t = steps_text(w, steps);
  if (!t.empty()) t[0] = (char)toupper((unsigned char)t[0]), t += ".";
  return t;
}

// ---------- the auto-player's look-ahead ----------
double Abl::score(const AbWorld& w, int who, const json& ability, int tgt) {
  AbWorld s = w;
  s.sim = true, s.said = nullptr, s.chooser = nullptr, s.log.clear();
  if (!use(s, who, ability, tgt)) return -1e9;
  resolve(s);
  int side = w.units[who].side;
  double v = 0;
  for (size_t i = 0; i < w.units.size(); i++) {
    const AbUnit &a = w.units[i], &b = s.units[i];
    double sign = a.side == side ? 1 : -1;
    v += sign * ((b.v("hp") - a.v("hp")) + 0.5 * (b.v("shield") - a.v("shield")));
    if (!a.dead && b.dead) v -= sign * 10;
    if (w.book)
      for (auto& [id, k] : w.book->kinds)
        if (int d = stacks(b, id) - stacks(a, id)) v += (k.harm ? -sign : sign) * 0.5 * d; // a status counts half a point a stack
  }
  for (size_t i = w.units.size(); i < s.units.size(); i++) v += s.units[i].side == side ? 3 : -3; // summoned
  return v;
}

int Abl::best(const AbWorld& w, int who, const std::vector<json>& options, int tgt, std::string* why) {
  int b = -1;
  double bs = -1e18;
  std::string line;
  for (int i = 0; i < (int)options.size(); i++) {
    double sc = score(w, who, options[i], tgt);
    line += (i ? ", " : "") + (options[i].is_string() ? options[i].get<std::string>() : "option " + std::to_string(i + 1)) + " " + num(sc);
    if (sc > bs) bs = sc, b = i;
  }
  if (why) *why = "tried " + line;
  return b;
}

// ---------- the verbs every such game shares ----------
static void run_steps(AbWorld& w, const AbWorld::Job& j, const json& steps) { Abl::push(w, steps, j.src, j.tgt, j.from, j.depth, true); }

static void builtins() {
  using J = AbWorld::Job;
  using T = std::vector<int>;
  auto me = [](AbWorld& w, const J& j) -> AbUnit* { return j.src >= 0 && j.src < (int)w.units.size() ? &w.units[j.src] : nullptr; };
  Abl::verb("damage", [me](AbWorld& w, const J& j, const T& t) {
    for (int i : t) {
      double n = Abl::amount(w, j.step["damage"], j.src, i);
      AbUnit& u = w.units[i];
      if (AbUnit* s = me(w, j)) {
        n *= s->fx.mul("damage");
        if (j.step.value("weapon", true)) n *= u.fx.mul("taken_weapon");
      }
      n = std::floor(std::max(0.0, n * u.fx.mul("taken")) + 1e-9);
      if (n > 0) {
        const bool frozen = Abl::stacks(u, "grid_frozen") > 0;
        const char* guard = frozen ? "grid_frozen" : "grid_hit_shield";
        if (!u.fx.cure(guard).empty()) {
          const char* cue = frozen ? "grid_ice_break" : "grid_shield_break";
          w.log.push_back(std::string(cue) + " " + u.id);
          if (w.said && !w.sim) w.said(cue, u.id);
          continue;
        }
      }
      n = std::max(0.0, n - std::max(0.0, u.fx.get("armour_flat")));
      double soak = std::min(u.v("shield"), n);
      u.vals["shield"] = u.v("shield") - soak, u.vals["hp"] = u.v("hp") - (n - soak);
      w.log.push_back("damage " + (me(w, j) ? me(w, j)->id : "?") + ">" + u.id + " " + num(n) + (soak > 0 ? " (shield " + num(soak) + ")" : ""));
      if (n > 0) Abl::fire(w, "hit", i, j.src, j.depth + 1);
    }
  }, [](const json& s, const std::string& n) { return "deal " + n + " damage" + to_text(s, "chosen"); });
  Abl::verb("heal", [](AbWorld& w, const J& j, const T& t) {
    for (int i : t) {
      AbUnit& u = w.units[i];
      double n = std::max(0.0, Abl::amount(w, j.step["heal"], j.src, i)), top = u.v("max_hp") > 0 ? u.v("max_hp") : 1e18;
      n = std::max(0.0, std::min(n, top - u.v("hp")));
      u.vals["hp"] = u.v("hp") + n, w.log.push_back("heal " + u.id + " " + num(n));
      if (n > 0) Abl::fire(w, "healed", i, j.src, j.depth + 1);
    }
  }, [](const json& s, const std::string& n) { return "heal " + n + to_text(s, "self"); });
  Abl::verb("shield", [](AbWorld& w, const J& j, const T& t) {
    for (int i : t) w.units[i].vals["shield"] = w.units[i].v("shield") + std::max(0.0, Abl::amount(w, j.step["shield"], j.src, i)), w.log.push_back("shield " + w.units[i].id + " " + num(w.units[i].v("shield")));
  }, [](const json& s, const std::string& n) { return "gain " + n + " shield" + to_text(s, "self"); });
  Abl::verb("apply", [](AbWorld& w, const J& j, const T& t) {
    std::string kind = j.step["apply"].is_string() ? j.step["apply"].get<std::string>() : "";
    int n = (int)Abl::amount(w, j.step.value("stacks", json(1)), j.src, j.tgt);
    for (int i : t) {
      Json spec = {{"kind", kind}};
      for (const char* k : {"secs", "hp", "mag"})
        if (j.step.contains(k)) spec[k] = Abl::amount(w, j.step[k], j.src, i);
      bool took = false;
      for (int k = 0; k < n; k++) took |= w.units[i].fx.apply(spec, j.src >= 0 ? w.units[j.src].id : "");
      w.log.push_back("apply " + kind + " " + w.units[i].id + (took ? " " + std::to_string(Abl::stacks(w.units[i], kind)) : " refused"));
      if (took) Abl::fire(w, "applied", i, j.src, j.depth + 1);
    }
  }, [](const json& s, const std::string&) { return "apply " + amt_text(s.value("stacks", json(1))) + " " + s["apply"].get<std::string>() + to_text(s, "chosen"); });
  Abl::verb("remove", [](AbWorld& w, const J& j, const T& t) {
    for (int i : t) w.units[i].fx.cure(j.step["remove"].get<std::string>()), w.log.push_back("remove " + j.step["remove"].get<std::string>() + " " + w.units[i].id);
  }, [](const json& s, const std::string&) { return "remove " + s["remove"].get<std::string>() + to_text(s, "self"); });
  Abl::verb("change", [](AbWorld& w, const J& j, const T& t) {
    std::string k = j.step["change"], op = j.step.value("op", "add");
    for (int i : t) {
      double n = Abl::amount(w, j.step.value("n", json(1)), j.src, i), &v = w.units[i].vals[k];
      v = op == "mul" ? v * n : op == "set" ? n : v + n;
      w.log.push_back("change " + w.units[i].id + " " + k + " " + num(v));
    }
  }, [](const json& s, const std::string&) {
    std::string op = s.value("op", "add"), n = amt_text(s.value("n", json(1))), k = s["change"];
    return (op == "mul" ? "multiply " + k + " by " + n : op == "set" ? "set " + k + " to " + n : "add " + n + " " + k) + to_text(s, "self");
  });
  auto piles = [](const char* verb, const char* from, const char* into) {
    return [=](AbWorld& w, const J& j, const T& t) {
      for (int i : t) {
        AbUnit& u = w.units[i];
        auto &a = u.piles[j.step.value("from", std::string(from))], &b = u.piles[j.step.value("into", std::string(into))];
        const json& what = j.step[verb];
        int n = what.is_string() && std::find(a.begin(), a.end(), what.get<std::string>()) != a.end() ? -1 : (int)Abl::amount(w, what, j.src, i);
        if (n < 0) { // one named card
          auto it = std::find(a.begin(), a.end(), what.get<std::string>());
          b.push_back(*it), a.erase(it);
        } else
          for (int k = 0; k < n && !a.empty(); k++) b.push_back(a.back()), a.pop_back(); // the back is the top; an empty pile gives nothing (shuffling is card_deck_engine's)
        w.log.push_back(std::string(verb) + " " + u.id + " " + std::to_string(a.size()) + ">" + std::to_string(b.size()));
        Abl::fire(w, verb, i, j.src, j.depth + 1);
      }
    };
  };
  Abl::verb("draw", piles("draw", "draw", "hand"), [](const json&, const std::string& n) { return "draw " + n; });
  Abl::verb("discard", piles("discard", "hand", "discard"), [](const json&, const std::string& n) { return "discard " + n; });
  Abl::verb("move_card", piles("move_card", "hand", "discard"), [](const json& s, const std::string& n) { return "move " + n + " from " + s.value("from", "hand") + " to " + s.value("into", "discard"); });
  Abl::verb("summon", [me](AbWorld& w, const J& j, const T&) {
    std::string t = j.step["summon"];
    if (!w.templates.contains(t)) return void(w.log.push_back("no template " + t));
    json u = w.templates[t];
    int side = me(w, j) ? me(w, j)->side : 0;
    u["side"] = j.step.value("side", "mine") == "theirs" ? 1 - side : side;
    int n = (int)Abl::amount(w, j.step.value("n", json(1)), j.src, j.tgt);
    for (int k = 0; k < n; k++) {
      std::string id = t + "#" + std::to_string(w.units.size());
      Abl::add_unit(w, id, u), w.log.push_back("summon " + id);
    }
  }, [](const json& s, const std::string&) { return "summon " + amt_text(s.value("n", json(1))) + " " + s["summon"].get<std::string>(); });
  Abl::verb("repeat", [](AbWorld& w, const J& j, const T&) {
    int n = std::clamp((int)Abl::amount(w, j.step["repeat"], j.src, j.tgt), 0, 100);
    for (int k = 0; k < n; k++) run_steps(w, j, j.step.value("do", json::array()));
  });
  Abl::verb("if", [](AbWorld& w, const J& j, const T&) {
    bool yes = Abl::amount(w, j.step["if"], j.src, j.tgt) != 0; // read when it runs (live), never when queued
    run_steps(w, j, j.step.value(yes ? "then" : "else", json::array()));
  });
  Abl::verb("choose", [](AbWorld& w, const J& j, const T&) {
    json opts = list(j.step["choose"]);
    if (opts.empty()) return;
    int k = 0;
    if (w.chooser && !w.sim) k = w.chooser(w, j.src, opts);
    else if (!w.sim) { // the auto-player: each option simulated, the best kept
      std::vector<json> o(opts.begin(), opts.end());
      k = Abl::best(w, j.src, o, j.tgt);
    }
    run_steps(w, j, opts[std::clamp(k, 0, (int)opts.size() - 1)]);
  });
  Abl::verb("ability", [](AbWorld& w, const J& j, const T&) {
    std::string id = j.step["ability"].is_string() ? j.step["ability"].get<std::string>() : "";
    if (w.defs.contains(id)) run_steps(w, j, w.defs[id].value("do", json::array()));
  });
}

// ---------- one table, three callers ----------
static AbWorld::Job from_words(const Game& g, const std::vector<std::string>& w, int& who);

void Abl::verb(const std::string& name, VerbFn run, std::function<std::string(const json&, const std::string&)> about) {
  table()[name] = {std::move(run), std::move(about)};
  // Ui actions: "<name> <n|id> [to] [by]"; the auto-player scores the button by simulating it
  Ui::verb(name, [name](Game& g, const std::vector<std::string>& w) {
    if (!g.abil) return;
    int who = -1;
    AbWorld::Job j = from_words(g, w, who);
    if (who < 0) return;
    if (name == "ability") use(g.abil->w, who, j.step["ability"], j.tgt);
    else push(g.abil->w, j.step, who, j.tgt);
    resolve(g.abil->w);
  }, [name](const Game& g, const std::vector<std::string>& w, const std::string&) -> int {
    if (!g.abil) return 0;
    int who = -1;
    AbWorld::Job j = from_words(g, w, who);
    if (who < 0) return 0;
    double s = score(g.abil->w, who, name == "ability" ? j.step["ability"] : json::array({j.step}), j.tgt);
    std::string line;
    for (auto& x : w) line += (line.empty() ? "" : " ") + x;
    g.abil->scores[line] = s;
    return s > 0 ? 2 + std::min(60, (int)std::lround(s * 2)) : 0;
  });
}
bool Abl::is_verb(const std::string& name) { return table().count(name) > 0; }

static int unit_of(const AbilState& a, const std::string& id) { return a.w.find(id); }

static AbWorld::Job from_words(const Game& g, const std::vector<std::string>& w, int& who) {
  AbWorld::Job j;
  json v = w.size() > 1 ? json(w[1]) : json(1);
  if (w.size() > 1 && (isdigit((unsigned char)w[1][0]) || w[1][0] == '-')) v = atof(w[1].c_str());
  j.step = {{w[0], v}};
  who = unit_of(*g.abil, w.size() > 3 ? w[3] : g.abil->player);
  if (w.size() > 2) {
    j.tgt = unit_of(*g.abil, w[2]);
    if (j.tgt < 0) j.step["to"] = w[2]; // a target word (enemies, random...) rather than a unit
  }
  j.src = who;
  return j;
}

bool Abl::trig_act(Game& g, const json& a) {
  const char* v = verb_of(a);
  if (!v || !g.abil) return false;
  AbWorld& w = g.abil->w;
  int who = w.find(a.value("by", g.abil->player)), tgt = a.contains("to") && a["to"].is_string() ? w.find(a["to"].get<std::string>()) : -1;
  if (who < 0) return log_line("abilities: no unit %s", a.value("by", g.abil->player).c_str()), true;
  if (std::string(v) == "ability") use(w, who, a["ability"], tgt);
  else push(w, a, who, tgt);
  resolve(w);
  return true;
}

// ---------- the live game ----------
static bool registered = (builtins(), Ui::source([](const Game& g, const std::string& name, double& out) { // "hero.hp" for the record's widgets
                            if (!g.abil) return false;
                            size_t dot = name.find('.');
                            int u = dot == std::string::npos ? -1 : g.abil->w.find(name.substr(0, dot));
                            if (u < 0) return false;
                            std::string k = name.substr(dot + 1);
                            out = k == "alive" ? !g.abil->w.units[u].dead : g.abil->w.units[u].v(k);
                            return true;
                          }),
                          true);

void Abl::setup(Game& g) {
  g.abil = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("abilities") || !g.rec["abilities"].is_object()) return;
  (void)registered;
  g.abil = std::make_shared<AbilState>();
  json spec = g.rec["abilities"];
  if (!spec.contains("units") || spec["units"].empty()) spec["units"] = {{"player", {{"side", 0}, {"vals", {{"hp", 20}}}}}};
  load(g.abil->w, spec, g.rec);
  g.abil->player = spec.value("player", g.abil->w.units[0].id), g.abil->real_time = spec.value("real_time", false);
  Game* gp = &g;
  g.abil->w.said = [gp](const std::string& e, const std::string& w) { if (gp->happened) gp->happened(e, w); };
}

void Abl::play(Game& g, float dt) {
  if (!g.abil) return;
  if (g.abil->real_time) tick(g.abil->w, dt);
  if (!g.abil->w.q.empty()) resolve(g.abil->w);
}

AbWorld* Abl::of(Game& g) { return g.abil ? &g.abil->w : nullptr; }

std::string Abl::plan(const Game& g) {
  if (!g.abil || g.abil->scores.empty()) return "";
  std::vector<std::pair<double, std::string>> s;
  for (auto& [k, v] : g.abil->scores.items()) s.push_back({v.get<double>(), k});
  std::sort(s.begin(), s.end(), [](auto& a, auto& b) { return a.first > b.first; });
  std::string out = " Effects simulated:";
  for (size_t i = 0; i < s.size() && i < 3; i++) out += (i ? "," : "") + std::string(" ") + s[i].second + " " + num(s[i].first);
  return out;
}
