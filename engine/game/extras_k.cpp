// extras_k.h: fourteen small mechanics, each on its own record key, all driven from Xk::steer (one call a play step).
#include "extras_k.h"
#include "combat.h"
#include "gdmath.h"
#include "gl.h"
#include "pack.h"
#include "progress.h"
#include "vehicle.h"
#include <random>
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"falling_platforms", "gravity_flip", "low_gravity", "interconnected_map", "leaderboard", "order_serving", "parkour",
                             "percent_damage", "photo_mode", "photography", "population_needs", "shrinking_zone", "sim_handling", "social_deduction"};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 at3(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 toward(glm::vec3 from, glm::vec3 to, float y) { glm::vec3 d(to.x - from.x, 0, to.z - from.z); return glm::length(d) < 0.01f ? glm::vec3(0, y, 0) : glm::vec3(glm::normalize(d).x, y, glm::normalize(d).z); }
static int kills(const Game& g) { int n = 0; if (g.arena) for (auto& [k, v] : g.arena->stats["killed"].items()) n += v.get<int>(); return n; }

std::shared_ptr<Xk> Xk::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.empty()) return nullptr;
  auto x = std::make_shared<Xk>();
  x->cfg = c;
  return x;
}

void Xk::setup(Game& g) {
  auto slot = [&](glm::vec3 centre, glm::vec3 size) { g.level.solids.push_back({centre, size, 0}); return (int)g.level.solids.size() - 1; };
  if (has("falling_platforms"))
    for (auto& p : cfg["falling_platforms"].value("platforms", json::array())) {
      Plat q; q.id = p.value("id", "p" + std::to_string(plats.size())), q.at = at3(p["at"]);
      q.size = p.contains("size") ? glm::vec2(p["size"][0].get<float>(), p["size"][1].get<float>()) : glm::vec2(3);
      q.delay = num(p, "delay", .6f), q.respawn = num(p, "respawn", 4);
      q.slot = slot(q.at - glm::vec3(0, .2f, 0), {q.size.x, .4f, q.size.y});
      plats.push_back(q);
    }
  if (has("interconnected_map"))
    for (auto& d : cfg["interconnected_map"].value("gates", json::array())) {
      Gate q{at3(d["at"]), at3(d["size"]), d.value("flag", "ability:" + d.value("ability", "key"))};
      q.slot = slot(q.at, q.size);
      gates.push_back(q);
    }
  if (has("leaderboard")) {
    auto& c = cfg["leaderboard"];
    std::mt19937 r((unsigned)num(c, "seed", 7));
    std::vector<std::string> nm = {"ACE", "BOLT", "CINDER", "DUSK", "EMBER", "FLINT", "GLEAM", "HAWK"};
    for (auto& n : c.value("names", json::array())) nm.insert(nm.begin(), n.get<std::string>());
    for (int i = 0; i < (int)num(c, "size", 8) && i < (int)nm.size(); i++) rows.push_back({nm[i], 1 + (int)(r() % (unsigned)num(c, "top", 40))});
  }
  if (has("population_needs")) pop = (int)num(cfg["population_needs"], "pop", 10);
  if (has("shrinking_zone")) zone_r = num(cfg["shrinking_zone"], "radius", 60);
  if (has("social_deduction")) {
    auto& c = cfg["social_deduction"];
    std::mt19937 r((unsigned)num(c, "seed", 3));
    std::vector<std::string> nm;
    for (auto& n : c.value("crew", json::array({"RED", "BLUE", "GREEN", "PINK", "GOLD", "GREY"}))) nm.push_back(n.get<std::string>());
    for (auto& n : nm) crew.push_back({n});
    for (int b = 0; b < (int)num(c, "impostors", 1) && b < (int)crew.size() - 1;) { auto& m = crew[r() % crew.size()]; if (!m.bad) m.bad = true, b++; }
  }
}

float Xk::gmul() const {
  float m = flipped ? -1.0f : 1.0f;
  if (has("low_gravity")) {
    m *= low_on_ ? num(cfg["low_gravity"], "mult", .35f) : 1.0f;
  }
  return m;
}

bool Xk::edge(Game& g, const char* action) {
  bool now = !g.ai && g.held(action), was = held_.count(action) > 0;
  now ? (void)held_.insert(action) : (void)held_.erase(action);
  return now && !was;
}

glm::vec3 Xk::steer(Game& g, glm::vec3 want, float dt) {
  t += dt;
  const glm::vec3 me = g.player.position, face(-sinf(g.yaw), 0, -cosf(g.yaw));
  const bool bot = g.ai, has_goal = g.rec.contains("goal");
  const glm::vec3 goal = has_goal ? at3(g.rec["goal"]) : me;
  const float gravity = num(g.rec.value("mover", json::object()), "gravity", 22);
  auto say = [&](const std::string& s) { g.hud = s, g.hud_t = 2; };

  if (has("low_gravity")) { std::string w = cfg["low_gravity"].value("when", "always"); low_on_ = w == "always" || (w.rfind("flag:", 0) == 0 && g.flag(w.substr(5))); }

  for (auto& p : plats) { // falling platforms: stood on, they go after `delay`, back after `respawn`
    auto& s = g.level.solids[p.slot];
    if (p.down > 0) { if ((p.down -= dt) <= 0) s.centre.y = p.at.y - .2f, p.stand = 0, p.go = false; continue; }
    bool on = g.player.on_floor && fabsf(me.x - p.at.x) < p.size.x * .5f && fabsf(me.z - p.at.z) < p.size.y * .5f && fabsf(me.y - p.at.y) < .4f;
    if (on) p.go = true;
    if (p.go && (p.stand += dt) >= p.delay) s.centre.y = -1e4f, p.down = p.respawn, drops++, g.happened("platform_fall", p.id);
  }

  if (has("gravity_flip")) { // up to the ceiling and back; the auto-player flips towards a goal above or below it
    auto& c = cfg["gravity_flip"];
    flip_cd -= dt;
    bool go = edge(g, "flip_gravity");
    if (bot && flip_cd <= 0 && has_goal && c.value("bot", true) && (goal.y > me.y + 2) != flipped && (flipped || goal.y > me.y + 2)) go = true;
    if (go) flipped = !flipped, flip_y = me.y + num(c, "ceiling", 6), flip_cd = 1, flips++, g.happened("gravity_flip", flipped ? "up" : "down");
    if (flipped && me.y >= flip_y) g.player.position.y = flip_y, g.player.velocity.y = 0;
  }

  if (has("interconnected_map")) { // gates open on their flag; an ability pickup gives its flag
    for (auto& d : cfg["interconnected_map"].value("abilities", json::array())) {
      std::string id = d.value("id", "key");
      if (!got.count(id) && flat(at3(d["at"]), me) < num(d, "radius", 1.5f)) got.insert(id), g.set_flag("ability:" + id), g.happened("ability", id), say("GOT " + id);
    }
    for (auto& q : gates) g.level.solids[q.slot].centre.y = g.flag(q.flag) ? -1e4f : q.at.y;
    if (bot)
      for (auto& d : cfg["interconnected_map"].value("abilities", json::array()))
        if (!got.count(d.value("id", "key"))) { want = toward(me, at3(d["at"]), want.y); break; }
  }

  if (has("leaderboard")) { // the player's score among the rows; the rank told when it changes
    auto& c = cfg["leaderboard"];
    int mine = c.value("stat", "kills") == "money" ? (g.pack ? (int)g.pack->money : 0) : kills(g);
    best = std::max(best, mine);
    int r = 1;
    for (auto& w : rows) r += w.score > best;
    if (r != rank_) { if (rank_ && r < rank_) g.happened("rank", std::to_string(r)), say("RANK " + std::to_string(r)); rank_ = r; }
  }

  if (has("order_serving") && g.pack) { // orders come on a timer, wait, and are served at the counter from the bag
    auto& c = cfg["order_serving"];
    glm::vec3 counter = at3(c["counter"]);
    auto list = c.value("orders", json::array());
    if ((order_t -= dt) <= 0 && !list.empty() && (int)orders.size() < (int)num(c, "max", 3)) {
      auto& o = list[(size_t)(served + lost + orders.size()) % list.size()];
      orders.push_back({o.value("item", "burger"), (int)num(o, "pay", 10), num(c, "patience", 40)}), order_t = num(c, "every", 15), say("ORDER: " + orders.back().item);
    }
    for (size_t i = 0; i < orders.size();)
      if ((orders[i].left -= dt) <= 0) g.happened("order_lost", orders[i].item), lost++, orders.erase(orders.begin() + i);
      else i++;
    bool near = flat(counter, me) < num(c, "radius", 2.5f);
    bool has_any = false;
    for (auto& o : orders) has_any |= g.pack->count(o.item) > 0;
    if (near && (edge(g, "serve") || (bot && has_any)))
      for (size_t i = 0; i < orders.size(); i++)
        if (g.pack->take(orders[i].item, 1)) { g.pack->credit(orders[i].pay), served++, g.happened("served", orders[i].item), say("SERVED +" + std::to_string(orders[i].pay)), orders.erase(orders.begin() + i); break; }
    if (bot && has_any && !near) want = toward(me, counter, want.y);
  }

  vault_cd -= dt;
  if (has("parkour") && g.player.on_floor && vault_cd <= 0 && glm::length(glm::vec2(want.x, want.z)) > .1f) { // a low box ahead is vaulted
    auto& c = cfg["parkour"];
    glm::vec3 f = me + glm::normalize(glm::vec3(want.x, 0, want.z)) * num(c, "reach", .8f);
    for (const Solid& s : g.level.solids) {
      if (fabsf(s.yaw) > .01f || fabsf(f.x - s.centre.x) > s.size.x * .5f || fabsf(f.z - s.centre.z) > s.size.z * .5f) continue;
      float h = s.centre.y + s.size.y * .5f - me.y;
      if (h > .3f && h <= num(c, "vault", 1.3f)) {
        g.player.velocity.y = sqrtf(2 * gravity * (h + .3f)), vault_cd = .5f, vaults++, g.happened("vault", "box");
        break;
      }
    }
  }

  if (has("percent_damage") && g.arena) { // a hit raises the % and throws the creature further; out of the ring is out
    auto& c = cfg["percent_damage"];
    for (auto& m : std::vector<MobP>(g.arena->mobs.live)) {
      if (m->mode == "dead") continue;
      auto& p = pct[m.get()];
      if (p.hp == 0) p.hp = m->hp;
      double d = p.hp - m->hp;
      if (d > 0) {
        p.pct += d * num(c, "per_hp", 10);
        glm::vec3 away = glm::normalize(glm::vec3(m->p.x - me.x, 0, m->p.z - me.z) + glm::vec3(1e-4f, 0, 0));
        m->v += away * (num(c, "base", 2) + (float)p.pct * num(c, "knock", .08f)) + glm::vec3(0, 3, 0);
        if (c.value("keep_hp", true)) m->hp = p.hp; else p.hp = m->hp;
        knocks++, g.happened("percent", m->name + ":" + std::to_string((int)p.pct));
      }
      if (c.contains("ring") && flat(m->p, glm::vec3(c["ring"]["at"][0].get<float>(), 0, c["ring"]["at"][1].get<float>())) > num(c["ring"], "radius", 20)) {
        g.arena->mobs.hurt(m, 1e6f, me, false), g.happened("knock_off", m->name);
      }
    }
  }

  if (has("photo_mode")) { // the player held still, the HUD hidden; the auto-player poses now and then
    auto& c = cfg["photo_mode"];
    bool tog = edge(g, "photo_mode");
    if (bot && num(c, "bot_every", 40) > 0 && !photo_on && t - snap_t > num(c, "bot_every", 40)) tog = true, photo_t = 1;
    if (photo_on && bot && (photo_t -= dt) <= 0) tog = true;
    if (tog) {
      photo_on = !photo_on, snap_t = (float)t;
      if (photo_on) hud_was = g.hud_visible, g.hud_visible = !c.value("hide_hud", true), snaps++; else g.hud_visible = hud_was;
      g.happened("photo_mode", photo_on ? "on" : "off");
    }
    if (photo_on) want = glm::vec3(0);
  }

  if (has("photography")) { // a picture of what is in front of you, near enough; each subject once
    auto& c = cfg["photography"];
    float range = num(c, "range", 25), cone = num(c, "cone", .85f);
    std::vector<std::pair<std::string, glm::vec3>> subs;
    for (auto& s : c.value("subjects", json::array())) subs.push_back({s.value("id", "s"), at3(s["at"])});
    if (c.value("creatures", false) && g.arena)
      for (auto& m : g.arena->mobs.live) if (m->mode != "dead") subs.push_back({m->name, m->p});
    auto seen = [&](glm::vec3 a) { glm::vec3 d(a.x - me.x, 0, a.z - me.z); float l = glm::length(d); return l < range && (l < .5f || glm::dot(glm::normalize(d), face) >= cone); };
    bool snap = edge(g, "photo");
    std::pair<std::string, glm::vec3> goal_s; bool aim = false;
    for (auto& s : subs) if (!shot.count(s.first) && flat(s.second, me) < range * 3 && (!aim || flat(s.second, me) < flat(goal_s.second, me))) goal_s = s, aim = true;
    if (bot && aim) {
      glm::vec3 d = goal_s.second - me;
      g.yaw = atan2f(-d.x, -d.z);
      want = flat(goal_s.second, me) > range * .6f ? toward(me, goal_s.second, want.y) : glm::vec3(0, want.y, 0);
      if ((shot_t -= dt) <= 0 && seen(goal_s.second)) snap = true, shot_t = .5f;
    }
    if (snap) {
      bool any = false;
      for (auto& s : subs)
        if (!shot.count(s.first) && seen(s.second)) shot.insert(s.first), g.set_flag("photo:" + s.first), photos++, any = true, g.happened("photo", s.first), say("PHOTO: " + s.first);
      if (!any) g.happened("photo", "none");
    }
  }

  if (has("population_needs") && (pop_t += dt) >= num(cfg["population_needs"], "every", 5)) { // needs eaten from the bag, happiness pays tax
    auto& c = cfg["population_needs"];
    pop_t = 0;
    float met = 0; int n = 0;
    for (auto& nd : c.value("needs", json::array())) {
      int want_n = (int)ceilf(pop * num(nd, "per", .1f));
      std::string id = nd.value("id", "food"), item = nd.value("item", id);
      float got_f = g.pack ? (want_n <= 0 ? 1.0f : std::min(1.0f, (float)g.pack->count(item) / want_n)) : (g.flag("supply:" + id) ? 1.0f : 0.0f);
      if (g.pack && want_n > 0) g.pack->take(item, std::min(want_n, g.pack->count(item)));
      met += got_f, n++;
    }
    happy = n ? met / n : 1;
    double tax = pop * num(c, "tax", .2f) * happy;
    if (g.pack) g.pack->credit(tax);
    earned += tax;
    int was = pop;
    if (happy > .7f) pop = std::min((int)num(c, "cap", 60), pop + std::max(1, (int)(pop * num(c, "grow", .1f))));
    else if (happy < .3f) pop = std::max(1, pop - std::max(1, pop / 10));
    if (pop != was) g.happened("pop", std::to_string(pop));
  }

  if (has("shrinking_zone")) { // the ring closes after `start`; outside it costs health
    auto& c = cfg["shrinking_zone"];
    glm::vec3 centre(c["at"][0].get<float>(), 0, c["at"][1].get<float>());
    zone_r = std::max(num(c, "min", 6), num(c, "radius", 60) - std::max(0.0f, (float)t - num(c, "start", 15)) * num(c, "rate", 1));
    bool out = flat(centre, me) > zone_r;
    if (out && (zone_hit += dt) >= num(c, "every", 1)) {
      zone_hit = 0, zone_hits++, g.happened("zone_out", "hit");
      if (g.arena) g.arena->life.hurt((int)num(c, "damage", 1));
    }
    if (bot && flat(centre, me) > zone_r - 3) want = toward(me, centre, want.y);
  }

  if (has("sim_handling")) // slower to turn the faster the ride goes (the ride's yaw change this step is damped)
    if (g.rides && g.rides->riding >= 0) {
      Ride& r = g.rides->list[g.rides->riding];
      float k = num(cfg["sim_handling"], "damp", 1.5f), sp = std::min(1.0f, r.forward_speed() / std::max(1.0f, r.top()));
      if (yaw_set) { float d = remainderf(r.yaw - yaw_was, 6.2831853f); r.yaw = yaw_was + d / (1 + k * fabsf(sp)); }
      yaw_was = r.yaw, yaw_set = true;
    } else yaw_set = false;

  if (has("social_deduction") && !crew.empty()) { // someone goes down on a timer, the clues point at the impostor; the accusation
    auto& c = cfg["social_deduction"];
    int alive = 0, bad = 0, top = -1;
    for (int i = 0; i < (int)crew.size(); i++) if (crew[i].alive) { crew[i].bad ? bad++ : alive++; if (top < 0 || crew[i].clues > crew[top].clues) top = i; }
    if (bad > 0 && alive > bad && (kill_t += dt) >= num(c, "kill_every", 25)) {
      kill_t = 0;
      std::mt19937 r((unsigned)(num(c, "seed", 3) * 1000 + t));
      std::vector<int> pool, others;
      for (int i = 0; i < (int)crew.size(); i++) if (crew[i].alive && !crew[i].bad) pool.push_back(i);
      int v = pool[r() % pool.size()];
      crew[v].alive = false, g.happened("crew_down", crew[v].name);
      for (int i = 0; i < (int)crew.size(); i++) if (crew[i].alive) others.push_back(i);
      for (int i : others) if (crew[i].bad && r() % 4) crew[i].clues++;
      crew[others[r() % others.size()]].clues++;
      say(crew[v].name + " IS DOWN");
    } else if (bad > 0 && alive <= bad && !g.flag("impostor_won")) g.set_flag("impostor_won"), g.happened("accuse", "lost");
    bool acc = edge(g, "accuse") || (bot && top >= 0 && crew[top].clues >= 2 && (acc_t -= dt) <= 0 && (acc_t = 2, true));
    if (acc && top >= 0 && bad > 0) {
      crew[top].alive = false;
      if (crew[top].bad) caught++, g.happened("accuse", "right:" + crew[top].name), g.set_flag("impostor_caught"), say(crew[top].name + " WAS THE IMPOSTOR");
      else wrong++, g.happened("accuse", "wrong:" + crew[top].name), say(crew[top].name + " WAS CREW");
    }
  }
  return want;
}

void Xk::draw(const Game& g) const {
  static GLuint white = 0;
  if (!white) { uint8_t px[4] = {255, 255, 255, 255}; white = texture_create(px, 1, 1); }
  Material m; m.tex = white, m.unsnapped = true;
  auto box = [&](glm::vec3 c, glm::vec3 s, const char* col) { m.tint = hex_colour(col); ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), c), s)); };
  for (auto& p : plats) if (p.down <= 0) box(p.at - glm::vec3(0, .2f + (p.stand > 0 ? .03f * sinf((float)t * 40) : 0), 0), {p.size.x, .4f, p.size.y}, "#c08040");
  for (auto& q : gates) if (g.level.solids.size() > (size_t)q.slot && g.level.solids[q.slot].centre.y > -100) box(q.at, q.size, "#6060d0");
  if (has("interconnected_map"))
    for (auto& d : cfg["interconnected_map"].value("abilities", json::array())) if (!got.count(d.value("id", "key"))) box(at3(d["at"]) + glm::vec3(0, .6f, 0), glm::vec3(.4f), "#40e0ff");
  if (has("shrinking_zone") && zone_r < 1e8f) {
    auto& c = cfg["shrinking_zone"];
    for (int i = 0; i < 32; i++) { float a = i * 6.2831853f / 32; box({c["at"][0].get<float>() + cosf(a) * zone_r, num(c, "y", 0) + 1.5f, c["at"][1].get<float>() + sinf(a) * zone_r}, {.3f, 3, .3f}, "#ff3030"); }
  }
  if (has("order_serving") && g.pack) box(at3(cfg["order_serving"]["counter"]) + glm::vec3(0, .5f, 0), {1.2f, 1, .6f}, "#d0a040");
}

std::string Xk::note(const Game& g) const {
  std::string s;
  if (flipped) s += " Gravity flipped.";
  if (!plats.empty()) s += " " + std::to_string(drops) + " platforms dropped.";
  if (rank_) s += " Leaderboard rank " + std::to_string(rank_) + ".";
  if (!orders.empty()) s += " Orders: " + orders[0].item + " (" + std::to_string(orders.size()) + "), served " + std::to_string(served) + ".";
  if (photo_on) s += " Photo mode.";
  if (photos) s += " " + std::to_string(photos) + " photos.";
  if (has("population_needs")) s += " Population " + std::to_string(pop) + " (" + std::to_string((int)(happy * 100)) + "% happy).";
  if (has("shrinking_zone")) s += " Zone radius " + std::to_string((int)zone_r) + ".";
  if (!crew.empty()) s += " Crew: " + std::to_string(caught) + " caught, " + std::to_string(wrong) + " wrong.";
  (void)g;
  return s;
}

static bool part = Progress::part("leaderboard", [](Game& g) { return g.xk && g.xk->has("leaderboard") ? json{{"best", g.xk->best}} : json(); },
                                  [](Game& g, const json& j, bool) { if (g.xk && j.is_object()) g.xk->best = j.value("best", 0); });
