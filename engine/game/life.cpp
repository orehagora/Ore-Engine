// Base npc_life_sim (life.h says what a record turns on). Behaviour here; every number, name and the starter village
// in game/life.json and the record. Residents walk with the path finder (paths.h) over the smooth world the combat
// base's Arena describes (floor_at, hits: only its ground, no creatures or health). Our own technique: needs that fall
// per game hour, objects that advertise what they give, a score per object (what it fills, weighted by how empty each
// need is, over the walk), a schedule that beats idling and loses to an urgent need.
// shortcut: walking sim only (the block sandbox's E opens its bag and its villagers have their own day); upgrade with a
// voxel ground for the path finder (Nav's VoxNav) and a hook in Sandbox::tick.
#include "life.h"
#include "achievements.h"
#include "clock.h"
#include "combat.h"
#include "game.h"
#include "gd.h"
#include "hud.h"
#include "log.h"
#include "pack.h"
#include "progress.h"
#include "talk.h"
#include "ui_kit.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
using nlohmann::json;
using Person = LifeState::Person;

static const json& file() {
  static const json t = read_json(res_path("res://game/life.json")); // thread-safe once, behind the first loading screen
  return t;
}
static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static bool here(const Person& p) { return p.state == "home" || p.state == "arriving" || p.state == "leaving"; }
static int today(const Game& g) { return Life::day(g); }

// ---------- prepare: the kit, absolute positions, the objects' models ----------
json Life::fill(json rec) {
  if (!rec.is_object() || !rec.contains("life") || !rec["life"].is_object() || rec.value("genre", "") == "Block sandbox") return rec;
  json own = rec["life"], L = file().value("defaults", json::object());
  L.merge_patch(own);
  if (!own.contains("people")) { // the starter village: its people, objects, gifts and the pack items they name
    const json& kit = file().value("kit", json::object());
    L["people"] = kit.value("people", json::object());
    if (!own.contains("objects")) L["objects"] = kit.value("objects", json::object());
    if (!own.contains("starts_with")) L["starts_with"] = kit.value("starts_with", json::object());
    json items = kit.value("pack", json::object()).value("items", json::object());
    if (!rec.contains("pack") || !rec["pack"].is_object()) rec["pack"] = json::object();
    if (!rec["pack"].contains("items")) rec["pack"]["items"] = json::object();
    for (auto& [id, it] : items.items())
      if (!rec["pack"]["items"].contains(id)) rec["pack"]["items"][id] = it;
  }
  glm::vec3 start = v3(rec.value("start", json{0, 0, 0}));
  bool rel = L.value("relative", true);
  auto pt = [&](const json& a) {
    glm::vec3 p = a.size() == 2 ? glm::vec3(a[0].get<float>(), 0, a[1].get<float>()) : v3(a);
    if (rel) p += glm::vec3(start.x, a.size() == 2 ? start.y - 0.1f : 0.0f, start.z);
    else if (a.size() == 2) p.y = start.y - 0.1f;
    return jv(p);
  };
  for (auto& [id, o] : L["objects"].items()) {
    if (!o.is_object() || !o.contains("at")) continue;
    o["at"] = pt(o["at"]);
    if (o.contains("glb")) {
      if (!rec.contains("items") || !rec["items"].is_array()) rec["items"] = json::array();
      rec["items"].push_back({{"glb", o["glb"]}, {"p", o["at"]}, {"yaw", o.value("yaw", 0.0)}});
    }
  }
  for (auto& [id, p] : L["people"].items()) {
    if (!p.is_object()) continue;
    p["home"] = pt(p.value("home", json{0, 0}));
    if (p.contains("schedule") && p["schedule"].is_array())
      for (auto& e : p["schedule"])
        if (e.contains("at") && e["at"].is_array()) e["at"] = pt(e["at"]);
  }
  L["relative"] = false;
  rec["life"] = L;
  return rec;
}

// ---------- needs, mood, friendship ----------
double Life::mood(const Person& p) {
  double m = 0;
  for (auto& [n, v] : p.need) m += v;
  return p.need.empty() ? 100 : m / p.need.size();
}
std::string Life::mood_word(const Game& g, const Person& p) {
  double m = mood(p);
  for (auto& e : g.life->spec.value("moods", json::array()))
    if (e.is_array() && e.size() == 2 && m >= e[0].get<double>()) return e[1].get<std::string>();
  return "";
}
static const json& fr(const Game& g) { return g.life->spec["friend"]; }
int Life::hearts(const Game& g, const Person& p) { return (int)floor(p.friend_pts / std::max(1.0, fr(g).value("per_heart", 10.0))); }

double Life::hour(const Game& g) {
  if (g.clk) return Clock::hour(g);
  return fmod(g.life->spec.value("start_h", 8.0) + g.life->hours, 24.0);
}
int Life::day(const Game& g) {
  if (g.clk) return Clock::date(g).day;
  return 1 + (int)floor((g.life->spec.value("start_h", 8.0) + g.life->hours) / 24.0);
}

static Person* find(Game& g, const std::string& who) {
  for (auto& p : g.life->people)
    if (p.id == who) return &p;
  return nullptr;
}

static void befriend(Game& g, Person& p, double n) {
  int before = Life::hearts(g, p);
  p.friend_pts = std::clamp(p.friend_pts + n, 0.0, fr(g).value("max", 100.0));
  if (Life::hearts(g, p) > before) g.happened("friend_up", p.id);
}
static void say(Game& g, const std::string& t) { g.hud = t, g.hud_t = 2.0f; }

bool Life::chat(Game& g, const std::string& who) {
  Person* p = g.life ? find(g, who) : nullptr;
  if (!p || !here(*p) || p->chat_day == today(g)) return false;
  p->chat_day = today(g);
  p->need["social"] = std::min(100.0, (p->need.count("social") ? p->need["social"] : 0) + fr(g).value("social", 30.0));
  if (g.sfx) g.sfx("ui_select");
  g.happened("chat", who);
  befriend(g, *p, fr(g).value("chat", 2.0));
  say(g, p->name + " ENJOYED THE CHAT");
  return true;
}

static int liking(const Person& p, const std::string& item) {
  auto in = [&](const char* k) { const json l = p.spec.value(k, json::array()); return std::find(l.begin(), l.end(), json(item)) != l.end(); };
  return in("loves") ? 3 : in("likes") ? 2 : in("hates") ? -1 : 1;
}

std::string Life::best_gift(const Game& g, const Person& p, int* score) {
  std::string best;
  int bs = 0;
  if (g.pack)
    for (auto& [id, it] : g.pack->items.items())
      if (!g.pack->key(id) && g.pack->count(id) > 0)
        if (int s = liking(p, id); s > bs) best = id, bs = s;
  if (score) *score = bs;
  return best;
}

bool Life::gift(Game& g, const std::string& who, std::string item) {
  Person* p = g.life ? find(g, who) : nullptr;
  if (!p || !here(*p) || !g.pack || p->gift_day == today(g)) return false;
  if (item.empty()) item = best_gift(g, *p);
  if (item.empty() || g.pack->key(item) || !g.pack->take(item, 1)) return false;
  int s = liking(*p, item);
  p->gift_day = today(g);
  if (g.sfx) g.sfx("ui_select");
  g.happened("gift", who);
  befriend(g, *p, fr(g).value(s == 3 ? "love" : s == 2 ? "like" : s < 0 ? "hate" : "gift", 3.0));
  say(g, p->name + (s == 3 ? " LOVES THE " : s == 2 ? " LIKES THE " : s < 0 ? " DOES NOT LIKE THE " : " TAKES THE ") + g.pack->called(item));
  return true;
}

// ---------- choosing what to do ----------
struct Choice { std::string act, verb, obj; glm::vec3 to; json gives; double hours; };

static bool in_hours(double h, double from, double to) { return from <= to ? h >= from && h < to : h >= from || h < to; }
static double until(double h, double to) { double d = to - h; return d <= 0 ? d + 24 : d; }

static Choice best_object(Game& g, const Person& p, double floor_score) {
  LifeState& s = *g.life;
  Choice c{"", "", "", p.home, json(), 0};
  double best = floor_score;
  for (auto& o : s.objects) {
    int users = 0;
    for (auto& q : s.people) users += &q != &p && q.obj == o.id;
    if (users >= o.users) continue;
    double v = 0;
    for (auto& [n, amt] : o.gives.items()) {
      auto it = p.need.find(n);
      if (it == p.need.end() || !amt.is_number()) continue;
      double d = 100 - it->second;
      v += std::min(amt.get<double>(), d) * (d / 100) * (d / 100); // an emptier need weighs more
    }
    v /= 1 + flat(p.p, o.at) / 30;
    if (v > best) best = v, c = {"object", o.verb, o.id, o.at, o.gives, o.hours};
  }
  return c;
}

static Choice decide(Game& g, const Person& p) {
  const json& sp = g.life->spec;
  glm::vec3 edge = p.home + glm::vec3(sp["arrive_from"][0].get<float>(), 0, sp["arrive_from"][1].get<float>());
  if (p.state == "arriving") return {"walk", "MOVE IN", "", p.home, json(), 0};
  if (p.state == "leaving") return {"walk", "MOVE OUT", "", edge, json(), 0};
  double lowest = 100;
  for (auto& [n, v] : p.need) lowest = std::min(lowest, v);
  if (lowest < sp.value("urgent", 20.0)) // an urgent need beats the schedule
    if (Choice c = best_object(g, p, 0); !c.act.empty()) return c;
  double h = Life::hour(g);
  for (auto& e : p.spec.value("schedule", json::array()))
    if (in_hours(h, e.value("from", 0.0), e.value("to", 24.0))) {
      glm::vec3 to = p.home;
      if (e.contains("at") && e["at"].is_array()) to = v3(e["at"]);
      else if (std::string o = e.value("at", "home"); o != "home")
        for (auto& ob : g.life->objects) if (ob.id == o) to = ob.at;
      return {"schedule", e.value("verb", "WORK"), "", to, e.value("gives", json::object()), until(h, e.value("to", 24.0))};
    }
  if (lowest < sp.value("content", 70.0))
    if (Choice c = best_object(g, p, 0); !c.act.empty()) return c;
  return {"idle", "RELAX AT HOME", "", p.home, json::object(), 0.25};
}

static void begin(Person& p, const Choice& c) {
  p.act = c.act, p.verb = c.verb, p.obj = c.obj, p.to = c.to, p.gives = c.gives, p.left_h = c.hours, p.route = Route{};
  p.walk_t = 0, p.acted = false;
  if (c.act != "object" || c.hours <= 0) return;
  p.gives = json::object(); // an object's gives are for its whole use: per hour while there
  for (auto& [n, v] : c.gives.items())
    if (v.is_number()) p.gives[n] = v.get<double>() / c.hours;
}

static bool holds(Game& g, const json& c) { // a move-in or move-out condition: every key holds
  if (!c.is_object() || c.empty()) return false;
  if (c.contains("day") && Life::day(g) < c["day"].get<int>()) return false;
  if (c.contains("flag") && !g.flag(c["flag"].get<std::string>())) return false;
  if (c.contains("hearts")) {
    int n = 0;
    for (auto& q : g.life->people) if (here(q)) n += Life::hearts(g, q);
    if (n < c["hearts"].get<int>()) return false;
  }
  return c.contains("day") || c.contains("flag") || c.contains("hearts");
}

static glm::vec3 ground(Game& g, glm::vec3 p) { p.y = g.life->ground->floor_at(p + glm::vec3(0, 0.5f, 0)); return p; }

static void live(Game& g, Person& p, double dh, float dt) {
  LifeState& s = *g.life;
  const json& sp = s.spec;
  if (p.state == "away") {
    if (!holds(g, p.spec.value("arrives", json()))) return;
    p.state = "arriving", p.p = ground(g, p.home + glm::vec3(sp["arrive_from"][0].get<float>(), 0, sp["arrive_from"][1].get<float>())), p.act = "";
  }
  if (p.state == "gone") return;
  for (auto& [n, v] : p.need) {
    double d = sp["needs"].value(n, json::object()).value("decay", 5.0);
    if (p.spec.contains("needs") && p.spec["needs"].contains(n)) d = p.spec["needs"][n].value("decay", d);
    v = std::clamp(v - d * dh, 0.0, 100.0);
  }
  if (p.state == "home") { // unhappy too long, or a flag: it moves out
    json lv = p.spec.value("leaves", sp.value("leave", json::object()));
    double below = lv.value("below", 0.0), hrs = lv.value("hours", 0.0);
    p.low_h = Life::mood(p) < below ? p.low_h + dh : 0;
    if ((hrs > 0 && p.low_h >= hrs) || (lv.contains("flag") && g.flag(lv["flag"].get<std::string>()))) p.state = "leaving", p.act = "";
  }
  if (p.act.empty() || ((p.act == "schedule" || p.act == "idle") && s.hours >= p.next_h) || (p.act != "walk" && p.left_h <= 0 && !p.moving && p.acted)) {
    Choice c = decide(g, p);
    if (c.act != p.act || c.verb != p.verb || flat(c.to, p.to) > 0.5f) begin(p, c);
    else p.left_h = std::max(p.left_h, c.hours);
    p.next_h = s.hours + 0.25;
  }
  float d = flat(p.p, p.to), reach = sp.value("reach", 2.2f) * (p.act == "walk" ? 0.4f : 1.0f);
  if (d > reach) {
    glm::vec3 dir = s.nav.follow(p.route, p.p, p.to, {0.3f, 1.7f, NAV_WALK}, dt);
    p.walk_t += dt;
    if (p.walk_t > sp.value("give_up_s", 40.0f)) dir = glm::vec3(0), p.p = ground(g, p.to), log_line("life: %s could not walk to %s; put there", p.id.c_str(), p.verb.c_str()); // shortcut: a stuck walker is put where it was going; upgrade with doors and creature avoidance in the path finder
    else if (glm::length(dir) > 0) p.p = ground(g, p.p + dir * sp.value("speed", 1.6f) * dt), p.yaw = atan2f(dir.x, dir.z);
    p.moving = glm::length(dir) > 0;
    return;
  }
  p.moving = false;
  if (p.act == "walk") {
    if (p.state == "arriving") p.state = "home", g.set_flag("lives_" + p.id), g.happened("moved_in", p.id), say(g, p.name + " MOVED IN");
    else if (p.state == "leaving") p.state = "gone", g.set_flag("lives_" + p.id, false), g.set_flag("moved_out_" + p.id), g.happened("moved_out", p.id), say(g, p.name + " MOVED AWAY");
    p.act = "";
    return;
  }
  if (!p.acted) p.acted = true, g.happened("npc_act", p.verb);
  for (auto& [n, v] : p.gives.items())
    if (p.need.count(n) && v.is_number()) p.need[n] = std::min(100.0, p.need[n] + v.get<double>() * dh);
  p.left_h -= dh;
  if (p.act == "object" && p.left_h <= 0) p.act = "", p.obj = "";
}

// ---------- the hooks ----------
static const bool registered = [] {
  Ui::verb("gift", [](Game& g, const std::vector<std::string>& w) { if (g.life && w.size() > 1) Life::gift(g, w[1], w.size() > 2 ? w[2] : ""); },
           [](const Game& g, const std::vector<std::string>&, const std::string& aim) { return g.life && aim.rfind("/ev/gift", 0) == 0 ? 3 : 0; });
  Ui::verb("befriend", [](Game& g, const std::vector<std::string>& w) {
    if (Person* p = g.life && w.size() > 2 ? find(g, w[1]) : nullptr) befriend(g, *p, atof(w[2].c_str()));
  }, [](const Game& g, const std::vector<std::string>&, const std::string& aim) { return g.life && aim.rfind("/ev/friend_up", 0) == 0 ? 2 : 0; });
  Ui::source([](const Game& g, const std::string& name, double& v) {
    if (!g.life) return false;
    if (name == "residents") {
      v = 0;
      for (auto& p : g.life->people) v += p.state == "home";
      return true;
    }
    size_t c = name.find(':');
    if (c == std::string::npos) return false;
    std::string k = name.substr(0, c), rest = name.substr(c + 1), who = rest.substr(0, rest.find(':'));
    const Person* p = find(const_cast<Game&>(g), who);
    if (!p) return false;
    if (k == "friend") return v = p->friend_pts, true;
    if (k == "hearts") return v = Life::hearts(g, *p), true;
    if (k == "mood") return v = Life::mood(*p), true;
    if (k == "need" && rest.size() > who.size() + 1) { auto it = p->need.find(rest.substr(who.size() + 1)); return it != p->need.end() && (v = it->second, true); }
    return false;
  });
  return true;
}();

static bool life_part = Progress::part(
    "life", [](Game& g) { return g.life ? Life::save(g) : json(); },
    [](Game& g, const json& j, bool died) { if (!died && g.life) Life::load(g, j); }); // a death never turns friendships back

void Life::setup(Game& g) {
  (void)registered, (void)life_part;
  g.life = nullptr;
  if (g.box || !g.rec.is_object() || !g.rec.contains("life") || !g.rec["life"].is_object()) return;
  auto sp = std::make_shared<LifeState>();
  LifeState& s = *sp;
  s.spec = g.rec["life"];
  if (!s.spec.contains("people")) s.spec = Life::fill(g.rec)["life"]; // a record put straight into load_record (no prepare)
  s.ground = std::make_shared<Arena>();
  s.ground->game = &g;
  s.nav.setup(json{{"nav", s.spec.value("nav", json::object())}}, nullptr, s.ground.get());
  g.life = sp;
  for (auto& [id, o] : s.spec["objects"].items())
    if (o.is_object() && o.contains("at")) s.objects.push_back({id, o.value("verb", "USE"), v3(o["at"]), o.value("gives", json::object()), std::max(0.05, o.value("hours", 1.0)), o.value("users", 1)});
  if (g.has_gen) // an endless world: objects (and their models) stand on its ground
    for (auto& o : s.objects) {
      float dy = (float)g.gen.height(o.at.x, o.at.z) - o.at.y;
      for (auto& it : g.level.items) if (flat(glm::vec3(it.at[3]), o.at) < 0.01f) it.at[3].y += dy;
      for (auto& b : g.level.solids) if (flat(b.centre, o.at) < 0.01f) b.centre.y += dy;
      o.at.y += dy;
    }
  for (auto& [id, ps] : s.spec["people"].items()) {
    if (!ps.is_object()) continue;
    Person p;
    p.id = id, p.name = ps.value("name", to_upper(id)), p.spec = ps, p.home = ground(g, v3(ps["home"])), p.p = p.home;
    p.friend_pts = ps.value("friend", 0.0);
    for (auto& [n, d] : s.spec["needs"].items()) p.need[n] = ps.value("needs", json::object()).value(n, d).value("start", d.value("start", 60.0));
    p.state = ps.contains("arrives") ? "away" : "home";
    if (std::string glb = ps.value("glb", ""); !glb.empty()) {
      p.body = std::make_shared<Actor>();
      if (!p.body->setup(glb, ps.value("tints", json::object()))) p.body = nullptr, log_line("life: no body '%s'", glb.c_str());
    }
    if (p.state == "home") g.set_flag("lives_" + id);
    s.people.push_back(std::move(p));
  }
  if (g.pack)
    for (auto& [item, n] : s.spec["starts_with"].items()) g.pack->add(item, n.get<int>());
  g.happened.add("life", [w = std::weak_ptr<LifeState>(sp)](const std::string& e, const std::string& who) { // a talk with a resident is its chat
    if (auto l = w.lock(); l && e == "talked" && l->heard.size() < 16) l->heard.push_back(who);
  });
}

void Life::tick(Game& g, float dt) {
  if (!g.life) return;
  LifeState& s = *g.life;
  double dh = dt / std::max(0.01, s.spec.value("hour_s", 25.0));
  if (g.clk) {
    double h = Clock::hour(g);
    dh = s.last_h < 0 ? 0 : h - s.last_h;
    if (dh < 0) dh += 24;
    s.last_h = h;
  }
  s.hours += dh;
  s.nav.step();
  for (auto& p : s.people) live(g, p, dh, dt);
  auto heard = std::move(s.heard);
  s.heard.clear();
  for (auto& who : heard) chat(g, who);
  if (g.talk && g.talk->on) // a resident who is also a talk person is talked to where it stands
    for (auto& t : g.talk->people)
      if (Person* p = find(g, t.id)) t.at = here(*p) ? p->p : glm::vec3(INF);
  // the resident in reach: E chats (unless the talk base answers for them), the gift key gives
  Person* close_p = nullptr;
  float nd = s.spec.value("chat_reach", 2.4f);
  for (auto& p : s.people)
    if (here(p) && flat(p.p, g.player.position) < nd) close_p = &p, nd = flat(p.p, g.player.position);
  bool talker = false;
  if (close_p && g.talk && g.talk->on)
    for (auto& t : g.talk->people) talker = talker || (t.id == close_p->id && !t.start.empty());
  bool mine = g.use_mine("life", close_p && !talker ? nd : 1e30f);
  bool use = !g.ai && mine && g.held("use"), give = !g.ai && close_p && g.held("gift");
  if (use && !s.held_use) chat(g, close_p->id);
  if (give && !s.held_gift) gift(g, close_p->id);
  s.held_use = use, s.held_gift = give;
  // the auto-player's errand: a gift or a chat its achievement needs, else each resident once a day
  s.doing.clear();
  if (!g.ai) return void(s.target.clear());
  std::string aim = Ach::aim(g);
  bool wants_gift = aim.rfind("/ev/gift", 0) == 0 || aim.rfind("/ev/friend_up", 0) == 0;
  bool visits = wants_gift || aim.rfind("/ev/chat", 0) == 0 || s.spec.value("bot_visits", true);
  Person* best = nullptr;
  std::string why;
  for (auto& p : s.people) {
    if (p.state != "home" || (s.skip.count(p.id) && s.skip[p.id] == today(g))) continue;
    if (aim.size() > 9 && aim.rfind("/ev/gift/", 0) == 0 && aim.substr(9) != p.id) continue;
    int sc = 0;
    std::string item = wants_gift && p.gift_day != today(g) ? best_gift(g, p, &sc) : "";
    std::string w = !item.empty() ? "give " + p.name + " the " + g.pack->called(item) + (sc == 3 ? " (loved)" : sc == 2 ? " (liked)" : "")
                  : visits && p.chat_day != today(g) ? "chat with " + p.name + " (" + std::to_string(hearts(g, p)) + " hearts)" : "";
    if (!w.empty() && (!best || flat(p.p, g.player.position) < flat(best->p, g.player.position))) best = &p, why = w;
  }
  std::string was = s.target;
  s.target = best ? best->id : "";
  if (s.target != was) s.aim_t = 0;
  if (!best) return;
  if ((s.aim_t += dt) > s.spec.value("bot_give_up_s", 45.0f)) return void(s.skip[best->id] = today(g)); // cannot reach them today
  float d = flat(best->p, g.player.position);
  s.doing = d < s.spec.value("chat_reach", 2.4f) ? why : "walk to " + best->name + " " + std::to_string((int)d) + " m away to " + why;
  if (d < s.spec.value("chat_reach", 2.4f)) {
    if (wants_gift) gift(g, best->id);
    chat(g, best->id);
  }
}

glm::vec3 Life::aim(Game& g, glm::vec3 goal) {
  if (!g.life || g.life->target.empty()) return goal;
  Person* p = find(g, g.life->target);
  return p ? p->p : goal;
}
std::string Life::how(const Game& g) { return g.life ? g.life->doing : ""; }

void Life::frame(Game& g, float dt) {
  if (!g.life) return;
  for (auto& p : g.life->people) {
    if (!p.body || !here(p)) continue;
    p.body->at = glm::rotate(glm::translate(glm::mat4(1), p.p), p.yaw, {0, 1, 0});
    p.body->play(p.moving ? "walk" : "idle");
    p.body->update(dt);
  }
}

void Life::draw(const Game& g) {
  if (!g.life) return;
  for (auto& p : g.life->people)
    if (p.body && here(p)) p.body->draw();
}

void Life::hud(const Game& g, uint8_t* px, int w, int h) {
  if (!g.life || g.state != "play" || g.pause_on) return;
  const LifeState& s = *g.life;
  const Person* close_p = nullptr;
  float nd = s.spec.value("show_reach", 10.0f);
  for (auto& p : s.people)
    if (here(p) && flat(p.p, g.player.position) < nd) close_p = &p, nd = flat(p.p, g.player.position);
  if (!close_p) return;
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  static const glm::vec4 GOLD(1, 0.914f, 0.627f, 1), PINK(1, 0.45f, 0.6f, 1);
  const Person& p = *close_p;
  float pw = 112, ph = 22 + 7.0f * p.need.size();
  Ui::panel(cv, 4, 4, pw, ph);
  float x = 8 + Ui::text(cv, 8, 6, p.name, GOLD);
  int hs = hearts(g, p);
  Ui::text(cv, x + 4, 6, hs > 0 ? std::string(std::min(hs, 10), '*') : "-", PINK);
  Ui::text(cv, 8, 6, mood_word(g, p), glm::vec4(1), 8, 2, pw - 8);
  std::string doing = p.moving ? "-> " + p.verb : p.verb;
  Ui::text(cv, 8, 15, doing.size() > 24 ? doing.substr(0, 23) + "." : doing, glm::vec4(0.8f, 0.8f, 0.8f, 1));
  float y = 25;
  for (auto& [n, v] : p.need) {
    Ui::text(cv, 8, y - 2, to_upper(n.substr(0, 1)), glm::vec4(0.8f, 0.8f, 0.8f, 1));
    Ui::bar(cv, 16, y, pw - 16, 3, (float)(v / 100), v < s.spec.value("urgent", 20.0) ? glm::vec4(0.9f, 0.3f, 0.25f, 1) : glm::vec4(0.4f, 0.8f, 0.45f, 1));
    y += 7;
  }
  if (!g.ai && nd < s.spec.value("chat_reach", 2.4f)) {
    std::string t = g.key_name("use") + ": CHAT";
    if (g.pack && p.gift_day != today(g))
      if (std::string it = best_gift(g, p); !it.empty()) t += "  " + g.key_name("gift") + ": GIVE " + g.pack->called(it);
    Ui::text(cv, 0, h - 32.0f, t, GOLD, 8, 1, (float)w);
  }
}

json Life::save(const Game& g) {
  const LifeState& s = *g.life;
  json people = json::object();
  for (auto& p : s.people)
    people[p.id] = {{"state", p.state}, {"p", jv(p.p)}, {"yaw", p.yaw}, {"need", p.need}, {"friend", p.friend_pts}, {"low_h", p.low_h}, {"chat_day", p.chat_day}, {"gift_day", p.gift_day}};
  return {{"hours", s.hours}, {"people", people}};
}

void Life::load(Game& g, const json& j) {
  if (!g.life || !j.is_object()) return;
  LifeState& s = *g.life;
  s.hours = j.value("hours", s.hours), s.last_h = -1;
  json people = j.value("people", json::object());
  for (auto& p : s.people) {
    if (!people.contains(p.id)) continue;
    const json& e = people[p.id];
    p.state = e.value("state", p.state), p.p = v3(e.value("p", jv(p.p))), p.yaw = e.value("yaw", 0.0f), p.friend_pts = e.value("friend", 0.0), p.low_h = e.value("low_h", 0.0);
    p.chat_day = e.value("chat_day", 0), p.gift_day = e.value("gift_day", 0), p.act = "", p.obj = "", p.moving = false;
    if (e.contains("need")) for (auto& [n, v] : e["need"].items()) p.need[n] = v.get<double>();
    g.set_flag("lives_" + p.id, p.state == "home");
  }
}

json Life::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("life") || !rec["life"].is_object() || !list.is_array() || rec.value("genre", "") == "Block sandbox") return list;
  for (const json& e : rec["life"].value("achievements", file().value("achievements", json::array()))) list.push_back(e);
  return list;
}
