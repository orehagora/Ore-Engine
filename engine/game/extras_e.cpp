// Mechanics 61 to 75 of MECHANICS_TO_CODE.md (extras_e.h): small rules wired into the walking sim through the systems that
// exist (Ui panels, the pack, physics bodies, rides, the arena, the flag store, events). Fixed 60 steps, no allocation but
// at setup and when a panel opens.
#include "extras_e.h"
#include "combat.h"
#include "gd.h"
#include "gdmath.h"
#include "match.h"
#include "pack.h"
#include "physics.h"
#include "ui_kit.h"
#include "units/secrets.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static float fnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 xz(const ExtrasE& x, const json& a) { return a.is_array() && a.size() >= 2 ? x.start + glm::vec3(a[0].get<float>(), 0, a[1].get<float>()) : x.start; }
static void say(Game& g, const std::string& t) { Ui::pop(g, g.player.position + glm::vec3(0, 1.6f, 0), t); }
static void reward(Game& g, const json& d) { // a pack item when the record has a pack, else a counter the ui can show
  if (!d.is_object() || d.empty()) return;
  int n = (int)fnum(d, "n", 1);
  if (g.pack && d.contains("item")) g.pack->add(d["item"].get<std::string>(), n);
  else Ui::set(g, d.value("item", "coins"), Ui::value(g, d.value("item", "coins")) + n);
}

std::shared_ptr<ExtrasE> ExtrasE::make(const json& rec) {
  static const char* keys[] = {"practice", "bonus_stage", "level_tally", "code_locks", "hacking", "lockpicking", "nested_games", "beams", "plates", "dir_influence", "tilt", "hover_craft", "pinball", "slingshot"};
  if (!rec.is_object()) return nullptr;
  auto x = std::make_shared<ExtrasE>();
  x->s = json::object();
  for (const char* k : keys)
    if (rec.contains(k) && !rec[k].is_null()) x->s[k] = rec[k];
  return x->s.empty() ? nullptr : x;
}

// ---------- the light beam: cells of `cell` m, mirrors turn it a quarter ----------
bool ExtrasE::lit(const Beam& b, const std::vector<bool>& slash) const {
  auto cell = [&](glm::vec3 p) { return glm::ivec2((int)lroundf((p.x - start.x) / b.cell), (int)lroundf((p.z - start.z) / b.cell)); };
  static const int DX[4] = {1, 0, -1, 0}, DZ[4] = {0, 1, 0, -1};
  glm::ivec2 at = cell(b.from), d(DX[b.dir & 3], DZ[b.dir & 3]), goal = cell(b.target);
  for (int n = 0; n < 60; n++) {
    at += d;
    if (at == goal) return true;
    for (size_t i = 0; i < b.mirrors.size(); i++)
      if (cell(b.mirrors[i].first) == at) d = slash[i] ? glm::ivec2(-d.y, -d.x) : glm::ivec2(d.y, d.x);
  }
  return false;
}

void ExtrasE::setup(Game& g) {
  start = g.player.position;
  Game* gp = &g;
  g.happened.add("extras_e", [gp](const std::string& e, const std::string&) {
    ExtrasE* x = gp->xe.get();
    if (!x) return;
    if (e == "win" && x->s.contains("level_tally")) { // the end-of-level count
      const json& c = x->s["level_tally"];
      double kills = 0;
      if (gp->arena)
        for (auto& [k, v] : gp->arena->stats["killed"].items()) kills += v.is_number() ? v.get<double>() : 0;
      const auto secrets = Secrets::count(*gp);
      int time_b = (int)(std::max(0.0f, fnum(c, "time_par", 60) - x->clk) * fnum(c, "per_sec", 10));
      int kill_b = (int)(kills * fnum(c, "per_kill", 50));
      int sec_b = (int)((secrets.total ? secrets.found : gp->discoveries) * fnum(c, "per_secret", 100));
      x->tally = {{"time", time_b}, {"kills", kill_b}, {"secrets", sec_b}, {"total", time_b + kill_b + sec_b}};
      Ui::set(*gp, "score", Ui::value(*gp, "score") + time_b + kill_b + sec_b);
      say(*gp, "TIME " + std::to_string(time_b) + "  KILLS " + std::to_string(kill_b) + "  SECRETS " + std::to_string(sec_b));
      (*gp).happened("tally", std::to_string(time_b + kill_b + sec_b));
    }
    if (x->s.contains("karma")) {
      const json& k = x->s["karma"];
      if (k.contains("on") && k["on"].contains(e)) {
        double was = x->karma;
        x->karma = std::clamp(x->karma + k["on"][e].get<double>(), (double)fnum(k, "min", -100), (double)fnum(k, "max", 100));
        Ui::set(*gp, "karma", x->karma);
        for (const char* side : {"good", "evil"}) {
          float gate = fnum(k.value("gates", json::object()), side, side[0] == 'g' ? 25 : -25);
          bool on = side[0] == 'g' ? x->karma >= gate : x->karma <= gate, was_on = side[0] == 'g' ? was >= gate : was <= gate;
          gp->set_flag(std::string("karma:") + side, on);
          if (on && !was_on) (*gp).happened(std::string("karma_") + side, "");
        }
      }
    }
  });
  if (s.contains("karma")) {
    karma = fnum(s["karma"], "start", 0);
    Ui::set(g, "karma", karma);
  }
  auto add_terms = [&](const char* key, const char* kind) {
    if (!s.contains(key) || !s[key].is_array()) return;
    for (auto& e : s[key]) {
      Term t;
      t.kind = kind, t.id = e.value("id", std::string(kind) + std::to_string(terms.size())), t.opens = e.value("opens", t.id + "_open"), t.d = e, t.at = xz(*this, e.value("at", json::array({0, 0})));
      if (e.contains("note_at")) t.note = xz(*this, e["note_at"]);
      else t.known = true;
      if (t.kind == "hack") { // the arrows, from the id (the same every time)
        unsigned h = 7;
        for (char c : t.id) h = h * 31 + (unsigned char)c;
        for (int i = 0, n = (int)fnum(e, "len", 4); i < n; i++) h = h * 1103515245u + 12345u, t.seq.push_back((int)((h >> 16) & 3));
      }
      terms.push_back(std::move(t));
    }
  };
  add_terms("code_locks", "code"), add_terms("hacking", "hack"), add_terms("lockpicking", "pick"), add_terms("nested_games", "nested");
  if (s.contains("beams"))
    for (auto& e : s["beams"]) {
      Beam b;
      b.id = e.value("id", "beam"), b.opens = e.value("opens", b.id + "_open"), b.from = xz(*this, e["from"]), b.target = xz(*this, e["target"]), b.dir = e.value("dir", 0), b.cell = fnum(e, "cell", 2);
      for (auto& m : e.value("mirrors", json::array())) b.mirrors.push_back({xz(*this, m["at"]), m.value("slash", true)});
      beams.push_back(std::move(b));
    }
  if (s.contains("plates"))
    for (auto& e : s["plates"]) {
      Plate p;
      p.id = e.value("id", "plate" + std::to_string(plates.size())), p.opens = e.value("opens", p.id + "_open"), p.at = xz(*this, e["at"]), p.r = fnum(e, "r", 1.2f), p.hold = e.value("hold", true);
      plates.push_back(std::move(p));
    }
  if (s.contains("bonus_stage")) {
    const json& b = s["bonus_stage"];
    bonus_back = xz(*this, b.value("at", json::array({0, -6}))) + glm::vec3(0, 0, 3);
    stage_at = b.contains("stage") ? xz(*this, b["stage"]) : xz(*this, b.value("at", json::array({0, -6}))) + glm::vec3(30, 0, 0);
    for (int i = 0, n = (int)fnum(b, "pickups", 4); i < n; i++) {
      float a = i * 6.2831853f / std::max(1, n);
      bonus_items.push_back(stage_at + glm::vec3(cosf(a), 0, sinf(a)) * 3.0f);
    }
    bonus_taken.assign(bonus_items.size(), false);
  }
  if (s.contains("practice") && g.arena) { // dummies on a ring round the start
    const json& p = s["practice"];
    for (int i = 0, n = (int)fnum(p, "bots", 3); i < n; i++) {
      float a = i * 6.2831853f / std::max(1, n);
      bots.push_back(g.arena->mobs.spawn(p.value("kind", "boar"), start + glm::vec3(cosf(a), 0, sinf(a)) * fnum(p, "ring", 8)));
    }
  }
  if ((s.contains("tilt") || s.contains("pinball") || s.contains("slingshot")) && !g.phys) { // the substrate: one ball
    const json& a = s.contains("tilt") ? s["tilt"] : s.contains("pinball") ? s["pinball"] : s["slingshot"];
    json at = a.value("ball_at", json::array({0, -3}));
    g.phys = Physics::make({{"physics", {{"relative", true}, {"bodies", json::array({{{"id", "ball"}, {"kind", "ball"}, {"at", {at[0], 0.4, at[1]}}}})}}}});
    if (g.phys) g.phys->setup(&g);
  }
  if (s.contains("hover_craft")) {
    json kinds = read_json(res_path("res://game/vehicles.json")), e = {{"kind", "hover"}, {"hover_height", fnum(s["hover_craft"], "height", 1.1f)}, {"at", s["hover_craft"].value("at", json::array({4, 0}))}};
    e["at"] = {start.x + e["at"][0].get<float>(), start.z + e["at"][1].get<float>()};
    Ride v;
    v.setup(e, kinds);
    if (v.model) {
      if (!g.rides) {
        g.rides = std::make_shared<Rides>();
        g.rides->configure_views(g.rec.value("camera_views", json(false)));
      }
      g.rides->list.push_back(std::move(v));
      hover_ride = (int)g.rides->list.size() - 1;
      g.rides->setup(g);
    }
  }
}

// ---------- the panels ----------
void ExtrasE::open_term(Game& g, int i) {
  Term& t = terms[i];
  if (t.done || t.open) return;
  if (t.kind == "pick" && g.pack && t.d.contains("pick") && g.pack->count(t.d["pick"].get<std::string>()) < 1) return say(g, "NEED A " + g.pack->called(t.d["pick"].get<std::string>()));
  t.open = true, t.prog = 0, t.typed.clear(), t.left = fnum(t.d, "time", t.kind == "hack" ? 14.0f : 5.0f);
  UiPanel p;
  p.title = t.kind == "code" ? "CODE LOCK" : t.kind == "hack" ? "TERMINAL" : t.kind == "pick" ? "LOCK" : "GAME";
  static const char* ARROWS[4] = {"UP", "DOWN", "LEFT", "RIGHT"};
  if (t.kind == "code") {
    p.cols = 5;
    for (int d = 0; d < 10; d++) p.items.push_back({std::to_string(d)});
  } else if (t.kind == "hack") {
    p.cols = 4;
    for (auto a : ARROWS) p.items.push_back({a});
  } else p.items.push_back({t.kind == "pick" ? "TURN" : "TAP"});
  auto finish = [i](Game& g, bool won) {
    Term& t = g.xe->terms[i];
    t.open = false;
    Ui::close(g);
    if (!won) return;
    t.done = true;
    g.set_flag(t.opens);
    reward(g, t.d.value("reward", json()));
    g.happened(t.kind == "code" ? "unlocked" : t.kind == "hack" ? "hacked" : t.kind == "pick" ? "picked" : "nested_won", t.id);
    say(g, t.kind == "code" ? "UNLOCKED" : t.kind == "hack" ? "ACCESS GRANTED" : t.kind == "pick" ? "CLICK" : "YOU WIN");
  };
  auto sweet = [](const Term& t, int pin) { unsigned h = 17; for (char c : t.id) h = h * 31 + (unsigned char)c; return 0.2f + 0.6f * fmodf((pin + 1) * 0.618034f + (h % 100) / 100.0f, 1.0f); };
  p.pick = [i, finish, sweet](Game& g, int d) {
    Term& t = g.xe->terms[i];
    if (t.kind == "code") {
      t.typed += char('0' + d);
      std::string code = t.d.value("code", "0000");
      if (t.typed.size() >= code.size()) {
        bool ok = t.typed == code;
        t.typed.clear();
        if (!ok) g.happened("wrong_code", t.id), g.sfx("ui_denied");
        else finish(g, true);
      }
    } else if (t.kind == "hack") {
      t.prog = d == t.seq[t.prog] ? t.prog + 1 : 0;
      if (t.prog >= (int)t.seq.size()) finish(g, true);
    } else if (t.kind == "pick") {
      if (fabsf(t.pos - sweet(t, t.prog)) <= fnum(t.d, "sweet", 0.2f) * 0.5f) {
        if (++t.prog >= (int)fnum(t.d, "pins", 3)) finish(g, true);
      } else { // the pick breaks: one gone from the pack, the lock starts again
        if (g.pack && t.d.contains("pick")) g.pack->take(t.d["pick"].get<std::string>(), 1);
        g.happened("pick_broke", t.id);
        finish(g, false);
      }
    } else if (++t.prog >= (int)fnum(t.d, "taps", 8)) finish(g, true);
  };
  p.bot = [i, sweet](Game& g, std::string& why) {
    Term& t = g.xe->terms[i];
    if (t.kind == "code") return t.known ? (why = "entering the code " + t.d.value("code", ""), t.d.value("code", "0")[t.typed.size() % t.d.value("code", "0").size()] - '0') : -1;
    if (t.kind == "hack") return why = "matching the arrows", t.seq[t.prog % t.seq.size()];
    if (t.kind == "pick") return fabsf(t.pos - sweet(t, t.prog)) <= fnum(t.d, "sweet", 0.2f) * 0.35f ? (why = "turning the pick in the sweet spot", 0) : -1;
    return why = "tapping", 0;
  };
  p.refresh = [i, sweet, finish](Game& g, UiPanel& p) {
    Term& t = g.xe->terms[i];
    static const char* AR[4] = {"^", "v", "<", ">"};
    char b[160];
    if (t.kind == "code") { std::string c = t.d.value("code", "0000"); snprintf(b, sizeof b, "%s%s", t.typed.c_str(), std::string(c.size() > t.typed.size() ? c.size() - t.typed.size() : 0, '_').c_str()); }
    else if (t.kind == "hack") { std::string q; for (size_t k = 0; k < t.seq.size(); k++) q += std::string(k == (size_t)t.prog ? "[" : " ") + AR[t.seq[k]] + (k == (size_t)t.prog ? "]" : " "); snprintf(b, sizeof b, "%s  %.0fs", q.c_str(), t.left); }
    else if (t.kind == "pick") { std::string bar(21, '-'); int a = (int)lroundf((sweet(t, t.prog) - fnum(t.d, "sweet", 0.2f) * 0.5f) * 20), z = (int)lroundf((sweet(t, t.prog) + fnum(t.d, "sweet", 0.2f) * 0.5f) * 20); for (int k = std::max(0, a); k <= std::min(20, z); k++) bar[k] = '='; bar[(int)lroundf(t.pos * 20)] = '*'; snprintf(b, sizeof b, "PIN %d  %s", t.prog + 1, bar.c_str()); }
    else snprintf(b, sizeof b, "TAP %d/%d  %.0fs", t.prog, (int)fnum(t.d, "taps", 8), t.left);
    p.text = b;
    (void)finish;
  };
  Ui::open(g, std::move(p));
}

// ---------- every step ----------
void ExtrasE::tick(Game& g, float dt) {
  clk += dt;
  glm::vec3 me = g.player.position;
  bool e_now = g.held("use"), e_edge = e_now && !e_was;
  e_was = e_now;
  bool panel = g.ui && !g.ui->panels.empty();
  for (size_t i = 0; i < terms.size(); i++) { // codes found, panels timed, panels opened by the human
    Term& t = terms[i];
    if (!t.known && flat(me, t.note) < 1.2f) t.known = true, g.set_flag("code:" + t.id), say(g, "CODE " + t.d.value("code", "")), g.happened("code_found", t.id);
    if (t.open && !panel) t.open = false; // closed by hand
    if (t.open) {
      t.left -= dt;
      t.pos = fabsf(fmodf(clk * fnum(t.d, "speed", 1.1f), 2.0f) - 1.0f);
      if (t.left <= 0 && (t.kind == "hack" || t.kind == "nested")) {
        t.open = false, Ui::close(g);
        g.happened(t.kind == "hack" ? "hack_failed" : "nested_lost", t.id);
      }
    }
    if (e_edge && !g.ai && !panel && !t.done && flat(me, t.at) < fnum(t.d, "reach", 2.0f)) open_term(g, (int)i);
  }
  for (Beam& b : beams) { // the beam from the flags of the mirrors; E turns the nearest one in reach
    if (e_edge && !g.ai && !panel) {
      int best = -1;
      for (size_t k = 0; k < b.mirrors.size(); k++)
        if (flat(me, b.mirrors[k].first) < 1.6f && (best < 0 || flat(me, b.mirrors[k].first) < flat(me, b.mirrors[best].first))) best = (int)k;
      if (best >= 0) b.mirrors[best].second = !b.mirrors[best].second, g.sfx("ui_move");
    }
    std::vector<bool> sl;
    for (auto& m : b.mirrors) sl.push_back(m.second);
    b.lit = lit(b, sl);
    g.set_flag(b.opens, b.lit);
    if (b.lit && !b.told) b.told = true, g.happened("beam_lit", b.id);
  }
  for (Plate& p : plates) {
    bool on = flat(me, p.at) < p.r && fabsf(me.y - p.at.y) < 2.5f;
    if (g.phys)
      for (const PBody& b : g.phys->bodies)
        if (!b.broken && flat(b.p, p.at) < p.r + b.r && b.p.y < start.y + 1.5f) on = true;
    if (!p.hold && p.ever) on = true;
    if (on != p.on) g.happened(on ? "plate_on" : "plate_off", p.id);
    p.on = on, p.ever |= on;
    g.set_flag(p.opens, on);
  }
  if (s.contains("bonus_stage")) {
    const json& b = s["bonus_stage"];
    if (!bonus_on && !bonus_won && flat(me, xz(*this, b.value("at", json::array({0, -6})))) < 1.2f) { // through the door: to the side room
      bonus_on = true, bonus_t = fnum(b, "time", 15), got = 0;
      g.player.position = stage_at + glm::vec3(0, start.y, 0), g.player.velocity = glm::vec3(0);
      g.happened("bonus_start", ""), say(g, "BONUS STAGE");
    } else if (bonus_on) {
      bonus_t -= dt;
      for (size_t i = 0; i < bonus_items.size(); i++)
        if (!bonus_taken[i] && flat(g.player.position, bonus_items[i]) < 0.9f) bonus_taken[i] = true, got++, reward(g, b.value("reward", json({{"item", "coin"}, {"n", 1}}))), g.happened("bonus_pickup", ""), g.sfx("pickup");
      if (bonus_t <= 0 || got >= (int)bonus_items.size()) { // time or all taken: back out
        bonus_on = false, bonus_won = true;
        g.player.position = bonus_back + glm::vec3(0, start.y, 0), g.player.velocity = glm::vec3(0);
        g.set_flag("bonus_done"), g.happened("bonus_done", std::to_string(got)), say(g, "BONUS " + std::to_string(got) + "/" + std::to_string(bonus_items.size()));
      }
    }
  }
  if (s.contains("practice") && g.arena) {
    for (size_t i = 0; i < bots.size(); i++) {
      MobP c = bots[i].lock();
      if (!c) { // knocked down: another stands up on its ring
        float a = i * 6.2831853f / bots.size();
        bots[i] = g.arena->mobs.spawn(s["practice"].value("kind", "boar"), start + glm::vec3(cosf(a), 0, sinf(a)) * fnum(s["practice"], "ring", 8));
        if (bots[i].lock()) respawns++, g.happened("practice_respawn", "");
      } else c->target = nullptr, c->angry = 0, c->cool = std::max(c->cool, 1.0); // never fights back
    }
    if (g.match)
      for (auto& t : g.match->teams) t.points = 0, t.rounds = 0; // no scoring
  }
  if (g.phys && (s.contains("tilt") || s.contains("pinball") || s.contains("slingshot"))) {
    Physics& P = *g.phys;
    if (s.contains("tilt")) {
      const json& T = s["tilt"];
      float mx = fnum(T, "max", 0.35f), rate = fnum(T, "rate", 1.5f), ix = (float)g.held("lean_right") - (float)g.held("lean_left"), iz = (float)g.held("block") - (float)g.held("heavy");
      if (g.ai && T.contains("goal") && !P.bodies.empty()) { // lean towards the goal, against the ball's own speed
        const PBody& b = P.bodies[0];
        glm::vec3 to = xz(*this, T["goal"]) - b.p;
        ix = std::clamp((to.x * 0.8f - b.v.x * 1.4f) / 4.0f, -1.0f, 1.0f), iz = std::clamp((to.z * 0.8f - b.v.z * 1.4f) / 4.0f, -1.0f, 1.0f);
      }
      tilt_x += std::clamp(ix * mx - tilt_x, -rate * dt, rate * dt), tilt_z += std::clamp(iz * mx - tilt_z, -rate * dt, rate * dt);
      for (size_t i = 0; i < P.bodies.size(); i++)
        if ((int)i != P.held && !P.bodies[i].broken && (fabsf(tilt_x) + fabsf(tilt_z) > 1e-3f)) P.wake(P.bodies[i]), P.bodies[i].v += glm::vec3(tilt_x, 0, tilt_z) * 9.8f * dt;
      if (T.contains("goal") && !P.bodies.empty() && flat(P.bodies[0].p, xz(*this, T["goal"])) < 0.6f && !tilt_told) tilt_told = true, g.set_flag("tilt_goal"), g.happened("tilt_goal", "");
    }
    if (s.contains("pinball")) {
      const json& B = s["pinball"];
      flip_t -= dt;
      auto bumpers = B.value("bumpers", json::array());
      std::set<std::pair<size_t, size_t>> contacts;
      for (size_t i = 0; i < P.bodies.size(); i++) {
        PBody& b = P.bodies[i];
        if (b.broken) continue;
        for (size_t j = 0; j < bumpers.size(); ++j) {
          const auto& m = bumpers[j];
          const glm::vec3 at = xz(*this, m["at"]);
          if (flat(b.p, at) >= fnum(m, "r", 0.8f) + b.r) continue;
          const auto contact = std::pair{i, j};
          contacts.insert(contact);
          if (bumper_contacts.count(contact)) continue;
          glm::vec3 d(b.p.x - at.x, 0, b.p.z - at.z);
          if (glm::dot(d, d) < 0.001f) d = glm::vec3(0, 0, -1);
          P.kick((int)i, d, fnum(m, "kick", 6), 0.5f);
          Ui::set(g, "score", Ui::value(g, "score") + 100);
          g.happened("bumper", b.id);
          b.p += glm::normalize(d) * 0.15f;
        }
        bool press = g.ai ? false : g.held("hit");
        for (auto& f : B.value("flippers", json::array())) {
          glm::vec3 at = xz(*this, f["at"]);
          bool near = flat(b.p, at) < fnum(f, "reach", 1.2f) + b.r;
          if (g.ai && near) press = true; // the auto-player flips when the ball is on it
          if (near && press && flip_t <= 0) {
            json d = f.value("dir", json::array({0, -1}));
            P.kick((int)i, glm::vec3(d[0].get<float>(), 0, d[1].get<float>()), fnum(f, "kick", 9), fnum(f, "lift", 2)), flip_t = 0.3f, g.happened("flipped", b.id);
          }
        }
      }
      bumper_contacts = std::move(contacts);
    }
    if (s.contains("slingshot")) {
      const json& S = s["slingshot"];
      bool h = g.ai ? !sling_told && pull < 1.0f && !P.bodies.empty() && glm::length(glm::vec2(P.bodies[0].v.x, P.bodies[0].v.z)) < 0.5f : g.held("heavy");
      if (h) pull = std::min(1.0f, pull + dt / fnum(S, "pull_time", 1));
      else if (h_was && pull > 0.05f) { // let go: the nearest body is shot where the player faces
        glm::vec3 face(-sinf(g.yaw), 0, -cosf(g.yaw));
        if (g.ai && S.contains("target")) { glm::vec3 d = xz(*this, S["target"]) - me; face = glm::normalize(glm::vec3(d.x, 0, d.z)); }
        int k = P.nearest(me, face, 4.0f, false);
        if (k >= 0) P.kick(k, face, fnum(S, "speed", 18) * pull, fnum(S, "lift", 2) * pull), sling_told = true, g.happened("sling_fired", std::to_string((int)(pull * 100)));
      }
      if (!h) pull = 0;
      h_was = h;
      if (S.contains("target") && !P.bodies.empty() && flat(P.bodies[0].p, xz(*this, S["target"])) < 1.0f && !g.flag("sling_hit")) g.set_flag("sling_hit"), g.happened("sling_hit", "");
    }
  }
  if (s.contains("dir_influence") && g.arena) { // a hit opens the window; steer() bends the knock
    int hp = g.arena->life.hp;
    if (last_hp >= 0 && hp < last_hp) di_t = fnum(s["dir_influence"], "window", 0.5f);
    last_hp = hp;
  }
}

// ---------- the body ----------
glm::vec3 ExtrasE::steer(Game& g, glm::vec3 want, float dt) {
  if (di_t > 0) { // directional influence: the knock is bent towards the stick (a nudge of the body, the mover's own drag would eat a turned velocity)
    di_t -= dt;
    glm::vec3 in = g._human(); // the stick itself: a stunned body's own want is 0
    in.y = 0;
    const json& D = s["dir_influence"];
    if (glm::length(in) > 0.1f) {
      g.player.position += glm::normalize(in) * (fnum(D, "push", 6) * fnum(D, "share", 0.5f) * std::max(0.0f, di_t / fnum(D, "window", 0.5f)) * dt);
      if (!di_told) di_told = true, g.happened("di_used", "");
    }
    if (di_t <= 0) di_told = false;
  }
  note_.clear();
  if (!g.ai) return want;
  struct Task { glm::vec3 at; float reach; std::string line; std::function<void()> act; };
  std::vector<Task> tasks;
  glm::vec3 me = g.player.position;
  Game* gp = &g;
  if (bonus_on) {
    for (size_t i = 0; i < bonus_items.size(); i++)
      if (!bonus_taken[i]) tasks.push_back({bonus_items[i], 0.5f, "Goal: grab the bonus pickups before the timer ends. Plan: walk to the next one.", nullptr});
  } else if (s.contains("bonus_stage") && !bonus_won) tasks.push_back({xz(*this, s["bonus_stage"].value("at", json::array({0, -6}))), 0.3f, "Goal: enter the bonus stage. Plan: walk into the side door.", nullptr});
  for (size_t i = 0; i < terms.size(); i++) {
    Term& t = terms[i];
    if (t.done) continue;
    std::string nm = t.kind == "code" ? "the code lock" : t.kind == "hack" ? "the terminal" : t.kind == "pick" ? "the lock" : "the mini game";
    if (!t.known) tasks.push_back({t.note, 0.5f, "Goal: open " + nm + " " + t.id + ". Plan: find the note with its code first.", nullptr});
    else tasks.push_back({t.at, fnum(t.d, "reach", 2.0f) * 0.7f, "Goal: open " + nm + " " + t.id + ". Plan: walk up and work its panel.", [gp, i] { gp->xe->open_term(*gp, (int)i); }});
  }
  for (Beam& b : beams) {
    if (b.lit || b.mirrors.empty() || b.mirrors.size() > 12) continue;
    int want_mask = -1; // the first turning of the mirrors that lights the target, fewest turned
    int best_turns = 99;
    for (int m = 0; m < (1 << b.mirrors.size()); m++) {
      std::vector<bool> sl;
      int turns = 0;
      for (size_t k = 0; k < b.mirrors.size(); k++) sl.push_back(m >> k & 1), turns += sl[k] != b.mirrors[k].second;
      if (turns < best_turns && lit(b, sl)) best_turns = turns, want_mask = m;
    }
    if (want_mask < 0) continue;
    for (size_t k = 0; k < b.mirrors.size(); k++)
      if (b.mirrors[k].second != (bool)(want_mask >> k & 1)) {
        Beam* bp = &b;
        tasks.push_back({b.mirrors[k].first, 1.2f, "Goal: light the beam target " + b.id + ". Plan: turn the mirrors to bounce it there.", [gp, bp, k] { bp->mirrors[k].second = !bp->mirrors[k].second; gp->sfx("ui_move"); }});
      }
  }
  for (Plate& p : plates)
    if (!p.ever) tasks.push_back({p.at, p.r * 0.5f, "Goal: hold down the plate " + p.id + ". Plan: stand on it.", nullptr});
  if (hover_ride >= 0 && g.rides && g.rides->riding < 0 && !g.rides->list[hover_ride].crashed && !(g.rides->list[hover_ride].driven > 1))
    tasks.push_back({g.rides->list[hover_ride].pos, 1.6f, "Goal: ride the hover craft. Plan: walk to it and get in.", [gp, this] { gp->rides->enter(*gp, hover_ride); }});
  if (s.contains("tilt") && s["tilt"].contains("goal") && !tilt_told) note_ = "Goal: roll the ball into the hole. Plan: tilt the board towards it and slow it near the end.", want = glm::vec3(0);
  if (s.contains("slingshot") && !g.flag("sling_hit") && s["slingshot"].contains("target")) note_ = "Goal: hit the target with the slingshot. Plan: face it, pull back, let go.", want = glm::vec3(0);
  if (s.contains("pinball")) note_ = "Goal: keep the ball in play. Plan: flip when it reaches a flipper.";
  if (tasks.empty()) return want;
  const Task* best = &tasks[0];
  for (auto& t : tasks)
    if (flat(me, t.at) < flat(me, best->at)) best = &t;
  note_ = best->line;
  if (flat(me, best->at) <= best->reach) {
    if (best->act && (clk - act_t > 0.6f)) best->act(), act_t = clk; // one errand's action at a time
    return glm::vec3(0);
  }
  glm::vec3 d = best->at - me;
  d.y = 0;
  return glm::normalize(d);
}

std::string ExtrasE::plan(const Game& g) const { return g.ai ? note_ : std::string(); }
