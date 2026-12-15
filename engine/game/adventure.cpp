// adventure_interaction (adventure.h): hotspots to look at, take, use items on, combine items at, present evidence to and
// read, on top of the pack (items) and the trigger table (what a use does). The parser and the key share one set of verbs.
#include "adventure.h"
#include "combat.h"
#include "cursor.h"
#include "game.h"
#include "log.h"
#include "pack.h"
#include "triggers.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>
using nlohmann::json;

static glm::vec3 vec(const json& j) { return {j[0].get<float>(), j[1].get<float>(), j[2].get<float>()}; }
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }
static std::string sid(const json& s) { return s.value("id", ""); }
static std::string norm(std::string t) { // lower case, "_" as a space: "Brass_Key" matches "brass key"
  for (auto& c : t) c = c == '_' ? ' ' : (char)std::tolower((unsigned char)c);
  return t;
}

std::shared_ptr<Adv> Adv::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("adventure") || !rec["adventure"].is_object()) return nullptr;
  if (rec.value("genre", "") == "Block sandbox" || !rec.contains("pack") || !rec["pack"].is_object()) {
    log_line("adventure: a walking sim with \"pack\" (items) is needed");
    return nullptr;
  }
  auto a = std::make_shared<Adv>();
  a->spec = rec["adventure"];
  return a;
}

void Adv::setup(Game&) { gone.clear(), looked.clear(), done.clear(), last = doing = "", cool = 0; }

const json* Adv::spot(const std::string& id) const {
  if (spec.contains("spots") && spec["spots"].is_array()) // (a pointer into the record, never into a copy)
    for (auto& s : spec["spots"])
      if (s.is_object() && norm(sid(s)) == norm(id)) return &s;
  return nullptr;
}

bool Adv::here(const Game& g, const json& s) const {
  if (gone.count(sid(s))) return false;
  return !s.contains("needs") || Trig::flag(g, s["needs"].get<std::string>());
}

int Adv::near(const Game& g, float reach) const {
  if (reach < 0) reach = spec.value("reach", 2.2f);
  glm::vec3 me = g.player.position;
  int best = -1;
  float bd = 1e30f;
  const json& sp = spec.value("spots", json::array());
  for (size_t k = 0; k < sp.size(); k++) {
    const json& s = sp[k];
    if (!s.is_object() || !s.contains("at") || !here(g, s)) continue;
    float d = flat(vec(s["at"]) - me);
    if (d <= std::max(reach, s.value("r", 0.0f)) && d < bd) bd = d, best = (int)k;
  }
  return best;
}

void Adv::_say(Game& g, const std::string& t) {
  last = t;
  Trig::run_steps(g, json::array({{{"say", t}, {"for", 3}}}));
}

// a use or present rule: the table maps an item to an action list or {"do", "say", "keep"}
bool Adv::_rule(Game& g, const json& table, const std::string& item, const std::string& id, const char* event) {
  if (!table.is_object() || !g.pack) return false;
  std::string key;
  for (auto& kv : table.items())
    if (norm(kv.key()) == norm(item)) key = kv.key();
  if (key.empty() || g.pack->count(key) < 1) return false;
  const json& r = table[key];
  if (!(r.is_object() && r.value("keep", false))) g.pack->take(key, 1);
  done.insert(key + ">" + id);
  if (r.is_object() && r.contains("say")) _say(g, r["say"].get<std::string>());
  Trig::run_steps(g, r.is_array() ? r : r.value("do", json::array()));
  tell(g, event, id);
  return true;
}

bool Adv::look(Game& g, const std::string& id) {
  const json* s = spot(id);
  if (!s || !here(g, *s)) return _say(g, spec.value("no", "You see nothing like that.")), false;
  looked.insert(sid(*s));
  Trig::set_flag(g, "looked_" + sid(*s));
  _say(g, s->value("look", spec.value("no", "Nothing special.")));
  tell(g, "examine", sid(*s));
  return true;
}

bool Adv::read(Game& g, const std::string& id) {
  const json* s = spot(id);
  if (!s || !here(g, *s) || !s->contains("read")) return _say(g, spec.value("no", "There is nothing to read.")), false;
  Trig::set_flag(g, "read_" + sid(*s));
  looked.insert(sid(*s) + "#read");
  _say(g, (*s)["read"].get<std::string>());
  tell(g, "read", sid(*s));
  return true;
}

bool Adv::take(Game& g, const std::string& id) {
  const json* s = spot(id);
  if (!s || !here(g, *s) || !s->contains("take") || !g.pack) return _say(g, spec.value("no", "You cannot take that.")), false;
  std::string item = (*s)["take"].is_object() ? (*s)["take"].value("item", "") : (*s)["take"].get<std::string>();
  int n = (*s)["take"].is_object() ? (*s)["take"].value("n", 1) : 1;
  if (!g.pack->room(item, n)) return _say(g, "Your bag is full."), false;
  g.pack->add(item, n);
  gone.insert(sid(*s));
  Trig::set_flag(g, "taken_" + sid(*s));
  Trig::run_steps(g, json::array({{{"hide", sid(*s)}}})); // the placed model with the spot's id, when there is one
  _say(g, "Taken: " + g.pack->called(item) + ".");
  tell(g, "got", item);
  return true;
}

bool Adv::use(Game& g, const std::string& item, const std::string& id) {
  const json* s = spot(id);
  if (s && here(g, *s) && _rule(g, s->value("use", json::object()), item, sid(*s), "use")) return true;
  _say(g, spec.value("no", "Nothing happens."));
  return false;
}

bool Adv::present(Game& g, const std::string& item, const std::string& id) {
  const json* s = spot(id);
  if (s && here(g, *s) && _rule(g, s->value("present", json::object()), item, sid(*s), "present")) return true;
  _say(g, spec.value("no", "Nothing happens."));
  return false;
}

bool Adv::combine(Game& g, const std::string& a, const std::string& b) {
  if (g.pack)
    for (auto& r : spec.value("recipes", json::array())) {
      std::string x = r.value("a", ""), y = r.value("b", "");
      bool fwd = norm(x) == norm(a) && norm(y) == norm(b), back = norm(x) == norm(b) && norm(y) == norm(a);
      if (!(fwd || back) || g.pack->count(x) < (x == y ? 2 : 1) || g.pack->count(y) < 1) continue;
      if (!r.value("keep", false)) g.pack->take(x, 1), g.pack->take(y, 1);
      g.pack->add(r["gives"].get<std::string>(), 1);
      done.insert(x + "+" + y);
      _say(g, r.value("say", "You make " + g.pack->called(r["gives"].get<std::string>()) + "."));
      tell(g, "combine", r["gives"].get<std::string>());
      tell(g, "got", r["gives"].get<std::string>());
      return true;
    }
  _say(g, spec.value("no", "Nothing happens."));
  return false;
}

// the key: the spot's own choice among take, use, present, read, look
bool Adv::act(Game& g, const std::string& id) {
  const json* s = spot(id);
  if (!s || !here(g, *s)) return false;
  if (s->contains("take")) return take(g, id);
  for (const char* t : {"use", "present"})
    for (const json tbl = s->value(t, json::object()); auto& kv : tbl.items())
      if (g.pack && g.pack->count(kv.key()) > 0 && !done.count(kv.key() + ">" + sid(*s))) return t[0] == 'u' ? use(g, kv.key(), id) : present(g, kv.key(), id);
  if (s->contains("read") && !looked.count(sid(*s) + "#read")) return read(g, id);
  return look(g, id);
}

// ---------- the parser ----------
std::string Adv::command(Game& g, const std::string& text) {
  std::vector<std::string> w;
  std::istringstream in(norm(text));
  for (std::string t; in >> t;)
    if (t != "the" && t != "a" && t != "an" && t != "up") w.push_back(t);
  last = "";
  if (w.empty()) return _say(g, "Say what?"), last;
  auto join = [&](size_t a, size_t b) { std::string s; for (size_t i = a; i < b && i < w.size(); i++) s += (s.empty() ? "" : " ") + w[i]; return s; };
  auto item_of = [&](const std::string& n) -> std::string { // an item of the pack by id or shown name
    if (g.pack)
      for (auto& kv : g.pack->items.items())
        if (norm(kv.key()) == n || norm(g.pack->called(kv.key())) == n) return kv.key();
    return n;
  };
  auto spot_of = [&](const std::string& n) -> std::string {
    for (auto& s : spec.value("spots", json::array()))
      if (norm(sid(s)) == n || norm(s.value("name", "")) == n) return sid(s);
    return n;
  };
  auto split = [&](std::initializer_list<const char*> links, std::string& a, std::string& b) { // "A <link> B"
    for (size_t i = 1; i + 1 < w.size(); i++)
      for (const char* l : links)
        if (w[i] == l) return a = join(1, i), b = join(i + 1, w.size()), true;
    return false;
  };
  const std::string& v = w[0];
  std::string a, b;
  if (v == "look" || v == "examine" || v == "x" || v == "inspect") {
    size_t from = w.size() > 1 && w[1] == "at" ? 2 : 1;
    look(g, spot_of(join(from, w.size())));
  } else if (v == "read") read(g, spot_of(join(1, w.size())));
  else if (v == "take" || v == "get" || v == "grab" || v == "pick") take(g, spot_of(join(1, w.size())));
  else if (v == "use" && split({"on", "with", "in"}, a, b)) use(g, item_of(a), spot_of(b));
  else if ((v == "combine" || v == "mix" || v == "join") && split({"with", "and", "to"}, a, b)) combine(g, item_of(a), item_of(b));
  else if ((v == "present" || v == "show" || v == "give") && split({"to", "at", "on"}, a, b)) present(g, item_of(a), spot_of(b));
  else _say(g, "I do not understand that.");
  return last;
}

// ---------- the player and the auto-player ----------
namespace {
struct Step { int kind = 0; std::string id, item; glm::vec3 at{0}; bool quick = false; }; // kind: 1 take, 2 use, 3 present, 4 read, 5 look
}
static Step next_step(Adv& a, Game& g, bool cheap_only, int only = -1) {
  Step best;
  float bd = 1e30f;
  glm::vec3 me = g.player.position;
  const json& sp = a.spec.value("spots", json::array());
  for (size_t k = 0; k < sp.size(); k++) {
    const json& s = sp[k];
    if (!s.is_object() || !s.contains("at") || !a.here(g, s) || (only >= 0 && (int)k != only)) continue;
    std::string id = sid(s);
    auto offer = [&](int kind, const std::string& item) {
      bool tier_b = kind >= 4;
      if (cheap_only == tier_b && only < 0) return; // first the real steps, then the looking round
      float d = only >= 0 ? (tier_b ? -2.0f : -1.0f) : flat(vec(s["at"]) - me); // at a spot: look and read first
      if (d < bd) bd = d, best = {kind, id, item, vec(s["at"]), tier_b};
    };
    if (s.contains("look") && !a.looked.count(id)) offer(5, "");
    if (s.contains("read") && !a.looked.count(id + "#read")) offer(4, "");
    if (s.contains("take")) offer(1, "");
    for (int t = 0; t < 2; t++)
      for (const json tbl = s.value(t ? "present" : "use", json::object()); auto& kv : tbl.items())
        if (g.pack && g.pack->count(kv.key()) > 0 && !a.done.count(kv.key() + ">" + id)) offer(2 + t, kv.key());
  }
  return best;
}

void Adv::tick(Game& g, float dt) {
  cool = std::max(0.0f, cool - dt);
  doing = "";
  if (!g.ai) {
    bool press = g.held("examine");
    if (press && !_press)
      if (int n = near(g); n >= 0) act(g, sid(spec["spots"][n]));
    _press = press;
    if (g.cursor)
      for (auto& o : Cursor::orders(g)) // a right-click on a spot
        for (auto& s : spec.value("spots", json::array()))
          if (s.is_object() && s.contains("at") && here(g, s) && flat(vec(s["at"]) - o.point) < std::max(1.5f, s.value("r", 0.0f))) { act(g, sid(s)); break; }
    return;
  }
  if (!g.pack || cool > 0 || (g.arena && g.arena->life.dead)) return;
  for (auto& r : spec.value("recipes", json::array())) // two items to make one: no walking
    if (!done.count(r.value("a", "") + "+" + r.value("b", "")) && g.pack->count(r.value("a", "")) >= (r.value("a", "") == r.value("b", "") ? 2 : 1) && g.pack->count(r.value("b", "")) > 0) {
      combine(g, r["a"].get<std::string>(), r["b"].get<std::string>()), cool = 0.7f;
      return;
    }
  int n = near(g);
  Step s = n >= 0 ? next_step(*this, g, false, n) : Step(); // what waits at the spot it stands at
  if (!s.kind) {
    s = next_step(*this, g, true);
    if (!s.kind || flat(s.at - g.player.position) > spec.value("reach", 2.2f)) return;
  }
  if (s.kind == 1) take(g, s.id);
  else if (s.kind == 2) use(g, s.item, s.id);
  else if (s.kind == 3) present(g, s.item, s.id);
  else if (s.kind == 4) read(g, s.id);
  else look(g, s.id);
  cool = 0.7f;
}

glm::vec3 Adv::aim(Game& g, glm::vec3 goal) {
  if (!g.pack) return goal;
  Step s = next_step(*this, g, true);
  if (!s.kind) s = next_step(*this, g, false);
  if (!s.kind) return goal;
  const json* sp = spot(s.id);
  std::string nm = sp ? sp->value("name", s.id) : s.id;
  static const char* verb[] = {"", "take the item at", "use the item on", "present the evidence to", "read the document at", "look at"};
  doing = std::string(verb[s.kind]) + " " + nm + (s.item.empty() ? "" : " (" + g.pack->called(s.item) + ")");
  return s.at;
}

json Adv::save() const { return {{"gone", gone}, {"looked", looked}, {"done", done}}; }
void Adv::load(const json& j) {
  gone = j.value("gone", std::set<std::string>()), looked = j.value("looked", std::set<std::string>()), done = j.value("done", std::set<std::string>());
}

// Ach::list: a game with "adventure" gains a look, a use, a combine and a present achievement as its spots allow
json adventure_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("adventure") || !rec["adventure"].is_object() || !list.is_array()) return list;
  const json& a = rec["adventure"];
  bool use = false, pres = false;
  for (auto& s : a.value("spots", json::array())) use |= s.contains("use"), pres |= s.contains("present");
  list.push_back({{"id", "adv_look"}, {"name", "Look Closely"}, {"text", "Examine something"}, {"at", "/ev/examine"}, {"n", 1}, {"plan", "look at what is around"}});
  if (use) list.push_back({{"id", "adv_use"}, {"name", "Right Tool"}, {"text", "Use an item on the right thing"}, {"at", "/ev/use"}, {"n", 1}, {"plan", "carry an item to what it works on"}});
  if (!a.value("recipes", json::array()).empty()) list.push_back({{"id", "adv_combine"}, {"name", "Tinkerer"}, {"text", "Combine two items"}, {"at", "/ev/combine"}, {"n", 1}, {"plan", "combine the items it carries"}});
  if (pres) list.push_back({{"id", "adv_present"}, {"name", "Objection"}, {"text", "Present evidence"}, {"at", "/ev/present"}, {"n", 1}, {"plan", "show the evidence to the one it concerns"}});
  return list;
}
