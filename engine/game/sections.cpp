// Level sections (sections.h): one hand-over into another body or mover and back, used by a race on a ride, a ship
// stretch and a small helper body with squad helpers. Everything it drives is an existing base's: Rides (vehicle.h),
// Race (race.h), the flight bot and rings (flight.h), Squad (squad.h), Pieces' flags and doors, Mobs::hurt (boss.h).
#include "sections.h"
#include "achievements.h"
#include "combat.h"
#include "flight.h"
#include "game.h"
#include "gdmath.h"
#include "log.h"
#include "pack.h"
#include "pieces.h"
#include "race.h"
#include "sandbox.h"
#include "squad.h"
#include "vehicle.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

static glm::vec3 flat(glm::vec3 v) { return {v.x, 0, v.z}; }
static float fdist(glm::vec3 a, glm::vec3 b) { return glm::length(flat(a - b)); }
static float fnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static std::string kind_of(const json& s) { return s.value("kind", ""); }
static std::string called(const json& s) { return s.value("called", s.value("id", "section")); }

std::shared_ptr<Sections> Sections::make(const json& rec, std::shared_ptr<Rides>& rides) {
  if (!rec.is_object() || !rec.contains("sections") || !rec["sections"].is_array() || rec["sections"].empty()) return nullptr;
  auto S = std::make_shared<Sections>();
  S->list = rec["sections"];
  for (auto& s : S->list) {
    S->races.push_back(kind_of(s) == "race" && s.contains("race") ? Race::make(json{{"race", s["race"]}}, rides) : nullptr);
    Actor a;
    if (kind_of(s) == "helper") a.setup(s.value("body", "res://assets/enemies/robot_guard/robot_guard.glb"), json::object());
    S->bodies.push_back(std::move(a));
    S->hp.push_back({});
    for (auto& t : s.value("targets", json::array())) S->hp.back().push_back(t.value("hp", 1));
    if (s.contains("targets") && !S->target_model) S->target_model = load_glb(s.value("target_model", "res://assets/enemies/hover_mine/hover_mine.glb"), json::object());
    if (s.contains("plates") && !S->plate_model) S->plate_model = load_glb("res://assets/level/pressure_plate/pressure_plate.glb", json::object());
  }
  return S;
}

void Sections::setup(Game& g) {
  own_rings = g.rides ? g.rides->ring_spec : json();
  active = -1, done.clear();
  for (auto& s : list)
    if (g.flag("section:" + s.value("id", ""))) done.insert(s.value("id", ""));
}

void Sections::reset(Game& g) {
  if (active >= 0) finish(g, 0, false);
  setup(g);
}

int Sections::ride_of(const Game& g, const json& s) const {
  std::string k = kind_of(s) == "race" ? s.value("race", json::object()).value("kind", "kart") : s.value("ride", "");
  if (g.rides)
    for (int i = 0; i < (int)g.rides->list.size(); i++)
      if (g.rides->list[i].kind == k) return i;
  return -1;
}

void Sections::start(Game& g, int i, bool restore) {
  const json& s = list[i];
  std::string k = kind_of(s);
  int v = ride_of(g, s);
  if ((k == "race" && !races[i]) || (k != "helper" && v < 0) || (k == "helper" && !g.squad))
    return log_line("sections: '%s' cannot start (a race needs \"race\", a ship its \"ride\" in \"vehicles\", a helper \"squad\" and \"combat\")", called(s).c_str());
  active = i;
  if (!restore) {
    hero_at = g.player.position, hero_yaw = g.body_yaw, step = loops = 0, fire_t = 0, doing.clear(), last_order.clear();
    hp[i].clear();
    for (auto& t : s.value("targets", json::array())) hp[i].push_back(t.value("hp", 1));
  }
  if (k == "race") g.race = races[i], races[i]->armed = false; // Race::tick puts the player on the grid (Race::load does on a rebuild)
  if (k == "ship") {
    g.rides->ring_spec = s.value("rings", json::array());
    fly_rings_setup(*g.rides, g.rides->env(g));
    if (g.rides->riding != v) g.rides->leave(g), g.rides->enter(g, v);
  }
  if (k == "helper") {
    hero = std::move(g.body), g.body = bodies[i];
    hero.at = glm::rotate(glm::translate(glm::mat4(1), hero_at), hero_yaw, {0, 1, 0});
    g.stand = fnum(s, "height", 0.8f) / 1.7f; // the mover's height (game.cpp move_and_slide): under what stops the hero
    if (!g.squad->spawned) g.squad->_adopt(g);
    std::vector<std::shared_ptr<Mob>> taken;
    for (auto& a : g.squad->allies) taken.push_back(a.c);
    for (auto& e : s.value("helpers", json::array())) g.squad->_one(g, e, glm::vec3(1.2f, 0, 1.2f), taken); // a rebuild: the tamed ones there are taken over
  }
  if (restore) return;
  g.happened("section_start", s.value("id", ""));
  if (!g.ai) g.hud = called(s), g.hud_t = 2.5f;
  if (g.sfx) g.sfx("ui_select");
}

void Sections::finish(Game& g, int place, bool ok) {
  const json& s = list[active];
  std::string k = kind_of(s), id = s.value("id", "");
  int v = ride_of(g, s);
  if (k == "race") g.race = nullptr;
  if (k == "ship") g.rides->ring_spec = own_rings, fly_rings_setup(*g.rides, g.rides->env(g));
  if (v >= 0) { // out, and the ride back where the level keeps it
    if (g.rides->riding >= 0) g.rides->leave(g);
    Ride& r = g.rides->list[v];
    r.pos = r.prev = r.home, r.vel = glm::vec3(0), r.yaw = r.prev_yaw = r.cam_yaw = r.prev_cam = r.home_yaw, r.crashed = false;
  }
  if (k == "helper") {
    g.body = std::move(hero), g.stand = 1;
    for (auto& e : s.value("helpers", json::array())) g.squad->drop(g, e.value("name", ""));
    g.squad->order = "follow", g.squad->order_t = 0;
  }
  g.player.position = ok ? v3(s.value("exit", json{hero_at.x, hero_at.y, hero_at.z})) : hero_at, g.player.velocity = glm::vec3(0);
  active = -1;
  if (!ok) return;
  done.insert(id), Pieces::set_flag(g, "section:" + id);
  json m = s.value("reward", json::object()).value("money", json(0));
  int got = m.is_array() ? (place >= 1 && place <= (int)m.size() ? m[place - 1].get<int>() : 0) : m.get<int>();
  if (g.pack && got > 0) g.pack->credit(got);
  g.happened("section_done", id);
  if (place > 0) g.happened("section_place", std::to_string(place));
  if (!g.ai) g.hud = called(s) + " CLEAR" + (place > 0 ? "\n\nPLACE " + std::to_string(place) : "") + (got > 0 ? "\n+" + std::to_string(got) : ""), g.hud_t = 3;
  if (g.sfx) g.sfx("checkpoint");
}

void Sections::tick(Game& g, float dt) {
  if (g.state != "play" || g.pause_on) return;
  if (active < 0) {
    for (int i = 0; i < (int)list.size(); i++)
      if (!done.count(list[i].value("id", "")) && fdist(g.player.position, v3(list[i]["at"])) < fnum(list[i], "r", 2.5f) &&
          fabsf(g.player.position.y - v3(list[i]["at"]).y) < 2.5f)
        return start(g, i);
    return;
  }
  const json& s = list[active];
  std::string k = kind_of(s);
  if (g.arena && g.arena->life.dead) return finish(g, 0, false); // knocked out: the stretch is off, tried again later
  if (k == "race") {
    if (races[active]->phase == "done") finish(g, races[active]->racers[0].place);
    return;
  }
  if (k == "ship") {
    int v = ride_of(g, s);
    if (g.rides->riding != v) g.rides->list[v].left_t = 0, g.player.position = g.rides->list[v].pos, g.rides->enter(g, v); // no getting out mid-stretch
    const Ride& r = g.rides->list[v];
    json gun = s.value("gun", json::object());
    float cone = cosf(glm::radians(fnum(gun, "cone", 14))), range = fnum(gun, "range", 45);
    const json& T = s.value("targets", json::array());
    int left = 0;
    for (int h : hp[active]) left += h > 0;
    MobP boss;
    if (s.contains("boss") && g.arena)
      for (auto& c : g.arena->mobs.live)
        if (c->name == s.value("boss", "") && c->hp > 0 && c->mode != "dead") boss = c;
    if ((fire_t -= dt) <= 0) { // the nose cannon: the nearest thing in its cone
      glm::vec3 f = forward_at(r.yaw);
      int best = -1;
      float bd = range;
      auto in_cone = [&](glm::vec3 at) { glm::vec3 d = at - r.pos; return glm::length(d) < bd && glm::dot(normalized(flat(d)), f) > cone && fabsf(d.y) < glm::length(flat(d)) * 0.5f + 4; };
      for (int t = 0; t < (int)T.size(); t++)
        if (hp[active][t] > 0 && in_cone(v3(T[t]["at"]))) best = t, bd = glm::distance(v3(T[t]["at"]), r.pos);
      bool at_boss = best < 0 && boss && in_cone(boss->p);
      if (best >= 0 || at_boss) {
        fire_t = fnum(gun, "every", 0.3f);
        if (g.sfx) g.sfx("shoot");
        if (at_boss) g.arena->mobs.hurt(boss, fnum(gun, "damage", 1), r.pos, false); // its weak point and phases decide (boss.h)
        else if (--hp[active][best] <= 0) {
          g.happened("section_target", T[best].value("id", std::to_string(best)));
          if (!g.ai) g.hud = "TARGET " + std::to_string((int)T.size() - left + 1) + " / " + std::to_string(T.size()), g.hud_t = 1.2f;
        }
      }
    }
    doing = "fly through ring " + std::to_string(std::min(g.rides->ring + 1, (int)g.rides->rings.size())) + " of " + std::to_string(g.rides->rings.size()) +
            (loops ? " (round " + std::to_string(loops + 1) + ")" : "") + "; the nose cannon fires at what is ahead: " + std::to_string(left) + " target" + (left == 1 ? "" : "s") +
            (boss ? " and the " + boss->name + " (" + std::to_string((int)boss->hp) + " hp)" : "") + " left";
    if (g.rides->ring >= (int)g.rides->rings.size()) {
      if (left == 0 && !boss) return finish(g, 0);
      fly_rings_setup(*g.rides, g.rides->env(g)), loops++; // targets still stand: round again
    }
    return;
  }
  // helper: plates held by a helper, the hold order on a plate, the way out
  std::vector<std::string> mine;
  for (auto& e : s.value("helpers", json::array())) mine.push_back(e.value("name", ""));
  const json& P = s.value("plates", json::array());
  for (auto& p : P)
    for (auto& a : g.squad->allies)
      if (a.c && std::count(mine.begin(), mine.end(), a.name) && fdist(a.c->p, v3(p["at"])) < fnum(p, "r", 1.5f) && !Pieces::flag(g, p.value("sets", ""))) {
        Pieces::set_flag(g, p.value("sets", ""));
        g.happened("plate_on", p.value("sets", ""));
        if (g.sfx) g.sfx("ui_select");
      }
  if (g.squad->order == "hold" && last_order != "hold") // hold given on a plate: the helpers go and stand on it
    for (auto& p : P)
      if (fdist(g.player.position, v3(p["at"])) < fnum(p, "r", 1.5f) + 1.5f) {
        int n = 0;
        for (auto& a : g.squad->allies)
          if (std::count(mine.begin(), mine.end(), a.name)) a.hold = v3(p["at"]) + glm::vec3(0.5f * (n % 2 ? 1 : -1), 0, 0.5f * (n / 2)), n++;
        break;
      }
  last_order = g.squad->order;
  if (fdist(g.player.position, v3(s["exit"])) < fnum(s, "exit_r", 1.2f)) finish(g, 0);
}

glm::vec3 Sections::aim(Game& g) const {
  if (!g.ai || active >= 0) return glm::vec3(INF);
  std::string a = Ach::aim(g), want = a.rfind("/ev/section_done/", 0) == 0 ? a.substr(17) : "";
  for (auto& s : list)
    if (!done.count(s.value("id", "")) && s.value("auto", true) && (want.empty() || want == s.value("id", ""))) return v3(s["at"]);
  return glm::vec3(INF);
}

glm::vec3 Sections::steer(Game& g, glm::vec3 want) {
  if (active < 0 || kind_of(list[active]) != "helper") return want;
  const json& s = list[active];
  const json& R = s.value("route", json::array());
  glm::vec3 p = g.player.position, to = step < (int)R.size() ? v3(R[step]["at"]) : v3(s["exit"]);
  std::string wait = step < (int)R.size() ? R[step].value("wait", "") : "";
  if (fdist(p, to) < 0.6f && step < (int)R.size()) {
    if (!wait.empty() && !Pieces::flag(g, wait)) return doing = "wait for the way to open (" + wait + ")", glm::vec3(0);
    if (R[step].value("hold", false)) g.squad->give(g, "hold"), g.squad->order_t = 1e9; // the bot's orders (Squad::bot_orders) wait till the end
    step++;
    return glm::vec3(0);
  }
  char b[160];
  snprintf(b, sizeof b, "as the small helper, walk to %s %d m away (%d of %zu)", step < (int)R.size() ? (R[step].value("hold", false) ? "the plate and tell the helpers to hold it" : R[step].value("say", "the next point").c_str()) : "the way out",
           (int)fdist(p, to), std::min(step + 1, (int)R.size() + 1), R.size() + 1);
  doing = b;
  return normalized(flat(to - p));
}

void Sections::pose(Game& g) const {
  if (active >= 0 && kind_of(list[active]) == "helper") g.body.at = g.body.at * glm::scale(glm::mat4(1), glm::vec3(fnum(list[active], "scale", 0.4f)));
}

void Sections::draw(const Game& g) const {
  for (int i = 0; i < (int)list.size(); i++) {
    if (plate_model)
      for (auto& p : list[i].value("plates", json::array())) model_draw(*plate_model, glm::translate(glm::mat4(1), v3(p["at"])));
    if (done.count(list[i].value("id", "")) || !target_model) continue;
    const json& T = list[i].value("targets", json::array());
    for (int t = 0; t < (int)T.size(); t++)
      if (hp[i][t] > 0) model_draw(*target_model, glm::scale(glm::translate(glm::mat4(1), v3(T[t]["at"])), glm::vec3(fnum(list[i], "target_scale", 1.5f))));
  }
  if (active >= 0 && kind_of(list[active]) == "helper") hero.draw(); // the hero waits where the helper went in
}

void Sections::plan(const Game& g, std::string& goal, std::string& how) const {
  if (active < 0) {
    if (!g.ai || (g.arena && !g.arena->doing.empty())) return;
    glm::vec3 at = aim(const_cast<Game&>(g));
    for (auto& s : list)
      if (at.x < 1e29f && v3(s["at"]) == at) goal = "play the " + called(s) + " section", how = "walk to its start, " + std::to_string((int)fdist(g.player.position, at)) + " m away";
    return;
  }
  const json& s = list[active];
  std::string k = kind_of(s);
  if (k == "race") goal = called(s) + ": " + goal;
  else goal = k == "ship" ? "clear the " + called(s) + " stretch in the craft" : "open the way as the helper (" + called(s) + ")", how = doing.empty() ? how : doing;
}

json Sections::save(const Game& g) const {
  return {{"active", active}, {"done", done}, {"step", step}, {"loops", loops}, {"hero", {hero_at.x, hero_at.y, hero_at.z, hero_yaw}}, {"hp", hp},
          {"ring", g.rides ? g.rides->ring : 0}};
}

void Sections::load(Game& g, const json& j) {
  if (!j.is_object()) return;
  done = j.value("done", std::set<std::string>());
  if (j.contains("hp") && j["hp"].size() == hp.size()) hp = j["hp"].get<std::vector<std::vector<int>>>();
  int a = j.value("active", -1);
  if (a < 0 || a >= (int)list.size() || g.state != "play") return;
  json h = j.value("hero", json{0, 0, 0, 0});
  hero_at = {h[0], h[1], h[2]}, hero_yaw = h[3], step = j.value("step", 0), loops = j.value("loops", 0);
  start(g, a, true);
  if (active == a && kind_of(list[a]) == "ship") g.rides->ring = std::min(j.value("ring", 0), (int)g.rides->rings.size());
}

json Sections::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("sections") || !rec["sections"].is_array() || !list.is_array()) return list;
  for (auto& s : rec["sections"]) {
    std::string k = kind_of(s), id = s.value("id", "");
    list.push_back({{"id", "section_" + id}, {"name", called(s)}, {"at", "/ev/section_done/" + id},
                    {"plan", k == "race" ? "ride the race to the finish" : k == "ship" ? "fly the stretch and shoot its targets" : "take the helper through and open the way"}});
  }
  return list;
}
