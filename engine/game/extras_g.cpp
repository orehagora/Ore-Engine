// extras_g.h: thirteen mechanics that had no code, each on its own record key, all driven from Xg::steer (one call a play step).
#include "extras_g.h"
#include "units/failure_policy.h"
#include "combat.h"
#include "effects.h"
#include "gdmath.h"
#include "gl.h"
#include "guns.h"
#include "pack.h"
#include "sport.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"difficulty", "settings_menu", "vehicle_only", "score_counter", "magic", "critical_hits", "drop_in",
                             "hit_feedback", "collectibles", "instant_retry", "camera_zoom", "random_events", "chase", "lives", "thirst"};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 at3(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static bool live(const Mob& c) { return c.mode != "dead"; }
static int sum_of(const Json& j) { int n = 0; for (auto& [k, v] : j.items()) n += v.get<int>(); return n; }

std::shared_ptr<Xg> Xg::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (rec.contains("sport") && CourtCamera::profiles(rec) && !c.contains("settings_menu"))
    c["settings_menu"] = json::object();
  if (c.empty()) return nullptr;
  auto x = std::make_shared<Xg>();
  x->cfg = c;
  return x;
}

static json& hud_of(Game& g) { json& s = Ui::of(g).spec; if (!s.contains("hud")) s["hud"] = json::array(); return s["hud"]; }

void Xg::setup(Game& g) {
  if (has("difficulty") && g.arena) { // the player's own multipliers: damage taken and damage dealt (effects.h base)
    auto& c = cfg["difficulty"];
    level = c.value("level", "normal");
    json lv = {{"easy", {{"taken", 0.5}, {"dealt", 1.5}}}, {"normal", {{"taken", 1}, {"dealt", 1}}}, {"hard", {{"taken", 1.5}, {"dealt", 0.75}}}};
    const json levels = c.value("levels", json::object()); // held: a range-for over a temporary's items() reads freed memory
    for (auto& [k, v] : levels.items()) lv[k] = v;
    json d = lv.contains(level) ? lv[level] : lv["normal"];
    g.arena->life.fx.base["taken"] += num(d, "taken", 1) - 1, g.arena->life.fx.base["damage"] += num(d, "dealt", 1) - 1;
  }
  if (has("magic")) mana = num(cfg["magic"].value("mana", json::object()), "max", 30);
  if (has("magic")) hud_of(g).push_back({{"kind", "bar"}, {"value", "mana"}, {"max", mana}, {"label", "MANA"}, {"colour", "#4060ff"}, {"at", {4, -14}}});
  if (has("score_counter") && g.rec.contains("ui") && g.rec["ui"].is_object() && g.rec["ui"].value("screen", false)) cfg.erase("score_counter"); // a screen-mode game (board, rhythm, pond) keeps its own count
  if (has("score_counter")) {
    auto& c = cfg["score_counter"];
    hud_of(g).push_back({{"kind", "counter"}, {"value", c.value("var", "score")}, {"icon", c.value("icon", "coin")}, {"at", c.value("at", json{-4, 4})}});
    Ui::of(g).vars[c.value("var", "score")] = 0;
  }
  if (has("lives") && g.arena) { // a row of hearts; PLAY AGAIN puts them back (ui vars)
    auto& c = cfg["lives"];
    Ui::of(g).vars["lives"] = Ui::of(g).spec["vars"]["lives"] = (int)num(c, "n", 3);
    hud_of(g).push_back({{"kind", "icons"}, {"value", "lives"}, {"icon", c.value("icon", "heart")}, {"at", c.value("at", json{-4, 34})}}); // top right, under the score and a collection count
    deaths_seen = g.arena->life.deaths;
  } else if (has("lives")) cfg.erase("lives"); // deaths are the combat key's
  if (has("collectibles")) {
    auto& c = cfg["collectibles"];
    for (auto& p : c.value("set", json::array())) pts.push_back(at3(p["at"])), got.push_back(false);
    hud_of(g).push_back({{"kind", "counter"}, {"text", c.value("name", "STAR") + " {collected}/" + std::to_string(pts.size())}, {"at", {-4, 16}}});
    Ui::of(g).vars["collected"] = 0;
  }
  if (has("random_events")) ev_s = (uint32_t)num(cfg["random_events"], "seed", 7) * 2654435761u + 1, ev_t = -1; // the first wait is drawn in steer
  if (has("critical_hits")) rng_s = (uint32_t)num(cfg["critical_hits"], "seed", 12345) * 2654435761u + 1;
  if (g.arena && has("chase")) g.arena->fxbook.add("xg_rush", Json::parse(json{{"stat", "speed"}, {"mag", num(cfg["chase"], "boost", 0.6f)}, {"secs", num(cfg["chase"], "secs", 15) + 1}}.dump()));
  if (has("chase")) ch_t = num(cfg["chase"], "first", 10);
  if (has("instant_retry") && !g.arena) cfg.erase("instant_retry"); // a fall is the combat key's
  if (has("thirst") && g.arena) { // a THIRST bar (ui var thirst; PLAY AGAIN fills it)
    auto& c = cfg["thirst"];
    Ui::of(g).vars["thirst"] = Ui::of(g).spec["vars"]["thirst"] = num(c, "max", 20);
    hud_of(g).push_back({{"kind", "bar"}, {"value", "thirst"}, {"max", num(c, "max", 20)}, {"label", "THIRST"}, {"colour", "#3a8ee8"}, {"at", c.value("at", json{4, -24})}});
    th_deaths = g.arena->life.deaths;
    for (auto& w : c.value("wells", json::array()))
      if (w.contains("at")) { glm::vec3 a = at3(w["at"]); if (g.has_gen && !g.test_ground) a.y = g.gen.surface(a.x, a.z); wells.push_back(a), well_r.push_back(num(w, "r", 2.5f)); } // on the ground
  } else if (has("thirst")) cfg.erase("thirst"); // its hurt is the combat key's
  zoom = zoom_to = 1;
}

bool Xg::edge(Game& g, const char* action) {
  bool now = !g.ai && g.held(action), was = held_.count(action) > 0;
  now ? (void)held_.insert(action) : (void)held_.erase(action);
  return now && !was;
}

float Xg::scale(float dt) {
  if (stop <= 0) return dt;
  stop -= dt;
  return dt * num(cfg["hit_feedback"], "slow", 0.1f);
}

float Xg::hit(Game& g, Mob& c, float dmg, glm::vec3 from) {
  if (dmg <= 0 || flat(from, g.player.position) > 4.5f) return dmg; // the player's own blows only
  if (has("critical_hits") && rnd(rng_s) < num(cfg["critical_hits"], "chance", 0.2f)) {
    dmg *= num(cfg["critical_hits"], "mult", 2), crits++;
    Ui::pop(g, c.p + glm::vec3(0, 1.8f, 0), "CRIT!", glm::vec4(1, 0.4f, 0.2f, 1));
    g.happened("crit", c.name);
  }
  if (has("hit_feedback")) {
    stop = num(cfg["hit_feedback"], "stop", 0.07f), shake = num(cfg["hit_feedback"], "shake", 0.05f), stops++;
    g.happened("hit_stop", c.name);
  }
  return dmg;
}

void Xg::settings(Game& g) { // a panel over the game: look speed, invert Y, volume
  UiPanel p;
  p.title = "SETTINGS";
  p.refresh = [](Game& gg, UiPanel& pp) {
    char a[16], b[16];
    snprintf(a, sizeof a, "%.2f", gg.options["look"].get<double>()), snprintf(b, sizeof b, "%.2f", gg.options["volume"].get<double>());
    pp.items = {{"LOOK SPEED", a}, {"INVERT Y", gg.invert_y ? "ON" : "OFF"}, {"VOLUME", b}};
    if (CourtCamera::profiles(gg.rec))
      if (const auto label = CourtCamera::label(gg); !label.empty()) pp.items.emplace_back("COURT CAMERA", label);
    pp.items.emplace_back("DONE", "");
  };
  p.pick = [](Game& gg, int i) {
    auto& o = gg.options;
    if (i == 0) o["look"] = o["look"].get<double>() >= 2.0 ? 0.5 : o["look"].get<double>() + 0.5;
    if (i == 1) o["invert_y"] = !gg.invert_y;
    if (i == 2) o["volume"] = o["volume"].get<double>() <= 0.01 ? 1.0 : std::max(0.0, o["volume"].get<double>() - 0.25);
    gg.apply_options();
    const bool court = CourtCamera::profiles(gg.rec) && CourtCamera::selected(gg);
    if (court && i == 3) CourtCamera::cycle(gg);
    else if (i == (court ? 4 : 3)) { if (!gg.ai) gg.save_options(); Ui::close(gg); }
    else gg.happened("settings", std::to_string(i));
  };
  p.bot = [](Game& gg, std::string& why) { why = "closing the settings"; return CourtCamera::profiles(gg.rec) && CourtCamera::selected(gg) ? 4 : 3; };
  Ui::open(g, std::move(p));
}

void Xg::cast(Game& g) {
  auto sp = cfg["magic"].value("spells", json::array());
  if (sp.empty() || !g.arena) return;
  auto& s = sp[sel % sp.size()];
  float cost = num(s, "cost", 8);
  if (mana < cost) { g.hud = "NOT ENOUGH MANA", g.hud_t = 1; return; }
  Mobs& ms = g.arena->mobs;
  const glm::vec3 me = g.player.position, face(-sinf(g.yaw), 0, -cosf(g.yaw));
  if (s.contains("heal")) g.arena->life.hp = std::min(g.arena->life.max_hp, g.arena->life.hp + s["heal"].get<int>());
  else {
    glm::vec3 at = me + face * 3.0f;
    MobP best;
    for (auto& c : ms.live)
      if (live(*c) && ms.hostile(*c) && flat(c->p, me) < num(s, "range", 12) && (!best || flat(c->p, me) < flat(best->p, me))) best = c;
    if (best) at = best->p;
    gun_blast(ms, at, num(s, "radius", 3), num(s, "damage", 6) * (float)g.arena->life.fx.mul("damage"), true, false, false);
  }
  mana -= cost, casts++;
  g.hud = s.value("name", s.value("id", "SPELL")), g.hud_t = 1;
  g.happened("spell", s.value("id", ""));
}

void Xg::random_event(Game& g) {
  auto& c = cfg["random_events"];
  auto list = c.value("events", json::array());
  if (list.empty()) return;
  float total = 0;
  for (auto& e : list) total += num(e, "weight", 1);
  float r = rnd(ev_s) * total;
  json* pick = &list[0];
  for (auto& e : list) { if ((r -= num(e, "weight", 1)) < 0) { pick = &e; break; } }
  json& e = *pick;
  if (g.arena) {
    if (e.contains("hp")) g.arena->life.hp = std::clamp(g.arena->life.hp + e["hp"].get<int>(), 1, g.arena->life.max_hp); // never a death
    if (e.contains("spawn"))
      for (int i = 0; i < (int)num(e, "count", 1); i++) {
        float a = rnd(ev_s) * 6.2832f;
        g.arena->mobs.spawn(e["spawn"].get<std::string>(), g.player.position + glm::vec3(cosf(a), 0, sinf(a)) * 14.0f);
      }
    if (e.contains("fx")) g.arena->life.fx.apply(Json(e["fx"].get<std::string>()), "random_event");
  }
  if (e.contains("give") && g.pack)
    for (auto& [item, n] : e["give"].items()) g.pack->add(item, n.get<int>());
  if (e.contains("flag")) g.set_flag(e["flag"].get<std::string>());
  g.hud = e.value("text", e.value("id", "EVENT")), g.hud_t = 3, events++;
  g.happened("random_event", e.value("id", ""));
}

glm::vec3 Xg::steer(Game& g, glm::vec3 want, float dt) {
  t += dt;
  Mobs* ms = g.arena ? &g.arena->mobs : nullptr;
  const glm::vec3 me = g.player.position;
  auto nearest = [&](float within) { // the closest live hostile creature
    MobP best;
    if (ms)
      for (auto& c : ms->live)
        if (live(*c) && ms->hostile(*c) && flat(c->p, me) < within && (!best || flat(c->p, me) < flat(best->p, me))) best = c;
    return best;
  };
  const bool bot = g.ai;
  if (shake > 0) shake = std::max(0.0f, shake - dt * 0.4f);

  if (has("vehicle_only") && g.rides && g.rides->riding < 0) g.rides->enter(g, std::clamp((int)num(cfg["vehicle_only"], "ride", 0), 0, std::max(0, (int)g.rides->list.size() - 1)));

  if (has("drop_in")) {
    auto& c = cfg["drop_in"];
    if (!dropped) {
      dropped = true;
      glm::vec3 s = g.rec.contains("start") ? at3(g.rec["start"]) : me;
      g.player.position = s + glm::vec3(0, num(c, "height", 60), 0), g.player.velocity = glm::vec3(0);
      g.hud = "DROP IN", g.hud_t = 2;
    } else if (!landed) {
      if (g.player.on_floor && t > 0.3) landed = true, g.set_flag("landed"), g.happened("landed", "");
      else g.player.velocity.y = std::max(g.player.velocity.y, -num(c, "glide", 4)); // the parachute
    }
  }

  if (has("score_counter") && g.arena) { // kills and pickups count up
    auto& c = cfg["score_counter"];
    int k = sum_of(g.arena->stats["killed"]), p = sum_of(g.arena->stats["got"]);
    score += (k - kills_seen) * num(c, "kill", 10) + (p - got_seen) * num(c, "got", 1), kills_seen = k, got_seen = p;
    Ui::of(g).vars[c.value("var", "score")] = score;
  }

  if (has("lives") && Failure::terminal(g.rec) && g.arena->life.deaths != deaths_seen) { // each death costs one; the last one ends the game
    deaths_seen = g.arena->life.deaths;
    double left = std::max(0.0, Ui::value(g, "lives") - 1);
    Ui::set(g, "lives", left);
    g.happened("life_lost", std::to_string((int)left));
    if (left <= 0) Ui::act(g, "lose");
  }

  if (has("magic")) {
    auto& c = cfg["magic"];
    double mx = num(c.value("mana", json::object()), "max", 30);
    mana = std::min(mx, mana + num(c.value("mana", json::object()), "regen", 2) * dt);
    Ui::of(g).vars["mana"] = mana;
    auto sp = c.value("spells", json::array());
    if (edge(g, "spell_next") && !sp.empty()) sel = (sel + 1) % (int)sp.size();
    if (edge(g, "spell")) cast(g);
    if (bot && ms && !sp.empty() && (cast_cd -= dt) <= 0) { // the auto-player: heal when low, else a spell at a foe in range
      cast_cd = 0.8f;
      bool low = g.arena->life.hp < 0.5 * g.arena->life.max_hp;
      for (int i = 0; i < (int)sp.size(); i++) {
        bool heal = sp[i].contains("heal");
        if (heal == low && mana >= num(sp[i], "cost", 8) && (heal || nearest(num(sp[i], "range", 12) * 0.9f))) { sel = i, cast(g); break; }
      }
    }
  }

  if (has("collectibles")) {
    float reach = num(cfg["collectibles"], "reach", 1.3f);
    int near_i = -1;
    for (int i = 0; i < (int)pts.size(); i++) {
      if (got[i]) continue;
      if (flat(pts[i], me) < reach && fabsf(pts[i].y - me.y) < 2.5f) {
        got[i] = true, collected++, Ui::of(g).vars["collected"] = collected, g.happened("collected", std::to_string(i));
        if (collected == (int)pts.size()) g.set_flag("collected_all"), g.hud = "ALL FOUND", g.hud_t = 2, g.happened("collection_complete", "");
      } else if (near_i < 0 || flat(pts[i], me) < flat(pts[near_i], me)) near_i = i;
    }
    if (bot && near_i >= 0 && !nearest(6) && flat(pts[near_i], me) < 40) want = normalized(glm::vec3(pts[near_i].x - me.x, 0, pts[near_i].z - me.z));
  }

  if (has("instant_retry") && g.arena && g.arena->life.dead) {
    double d = num(cfg["instant_retry"], "delay", 0.3f);
    if (g.arena->life._dead_t > d && d < Survival::WAKE_TIME) {
      g.arena->life._dead_t = d, retries++;
      g.happened("retry", std::to_string(retries));
    }
  }

  if (has("camera_zoom")) {
    auto& c = cfg["camera_zoom"];
    float lo = num(c, "min", 0.6f), hi = num(c, "max", 2.2f), st = num(c, "step", 0.2f);
    if (edge(g, "zoom_in")) zoom_to = std::min(hi, zoom_to + st), g.happened("zoom", "in");
    if (edge(g, "zoom_out")) zoom_to = std::max(lo, zoom_to - st), g.happened("zoom", "out");
    if (bot) zoom_to = nearest(30) && !nearest(10) ? std::min(hi, 1.6f) : 1.0f; // the auto-player closes in on a far foe
    zoom += (zoom_to - zoom) * std::min(1.0f, dt * 6);
  }

  if (has("settings_menu") && (edge(g, "settings") || (bot && !opened && t > 4))) opened = true, settings(g);

  if (has("random_events")) {
    auto& c = cfg["random_events"];
    auto ev = c.value("every", json{20, 40});
    if (ev_t < 0) ev_t = ev[0].get<float>() + rnd(ev_s) * (ev[1].get<float>() - ev[0].get<float>());
    else if ((ev_t -= dt) <= 0) {
      ev_t = ev[0].get<float>() + rnd(ev_s) * (ev[1].get<float>() - ev[0].get<float>());
      random_event(g);
    }
  }

  if (has("chase") && ms) {
    auto& c = cfg["chase"];
    if (ch_left <= 0 && (ch_t -= dt) <= 0) { // hunters come in from a ring, fast, for `secs`
      ch_t = num(c, "every", 45), ch_left = num(c, "secs", 15), chases++;
      hunters.clear();
      for (int i = 0; i < (int)num(c, "count", 2); i++) {
        float a = 6.2832f * (i + 0.5f) / std::max(1.0f, num(c, "count", 2));
        if (MobP h = ms->spawn(c.value("kind", "zombie"), me + glm::vec3(cosf(a), 0, sinf(a)) * num(c, "ring", 12))) {
          Fx::own(*ms, *h), h->fx.apply(Json("xg_rush"), "chase"), h->angry = 99;
          hunters.push_back(h);
        }
      }
      g.hud = "RUN!", g.hud_t = 2, g.happened("chase", std::to_string(chases));
    } else if (ch_left > 0) {
      ch_left -= dt;
      if (g.arena->life.dead) ch_left = 0;
      else if (ch_left <= 0) { // survived: the hunters give up
        survived++, g.set_flag("chase_survived"), g.happened("chase_survived", std::to_string(survived));
        for (auto& w : hunters)
          if (auto h = w.lock(); h && live(*h)) h->mode = "dead", h->t = 0;
        hunters.clear();
      } else if (bot) { // run from the nearest hunter
        MobP n;
        for (auto& w : hunters)
          if (auto h = w.lock(); h && live(*h) && (!n || flat(h->p, me) < flat(n->p, me))) n = h;
        if (n) want = normalized(glm::vec3(me.x - n->p.x, 0, me.z - n->p.z));
      }
    }
  }

  if (has("thirst") && !g.arena->life.dead) { // drains; a well (or open water underfoot) fills it; dry, it hurts
    auto& c = cfg["thirst"];
    double mx = num(c, "max", 20), v = Ui::value(g, "thirst");
    if (g.arena->life.deaths != th_deaths) th_deaths = g.arena->life.deaths, v = mx; // woke up again: not dry
    glm::vec3 well(INF);
    float wd = 1e30f, wr = 2.5f;
    for (size_t i = 0; i < wells.size(); i++)
      if (flat(wells[i], me) < wd) wd = flat(wells[i], me), well = wells[i], wr = well_r[i];
    bool water = wd < wr || (g.has_gen && !g.test_ground && g.gen.ground(me.x, me.z).second == 2);
    if (water && v < mx) {
      v = std::min(mx, v + num(c, "drink", 10) * dt);
      if (v >= mx) drinks++, g.happened("drank", std::to_string(drinks));
    } else if (!water) v = std::max(0.0, v - num(c, "rate", 0.1f) * dt);
    if (v <= 0) {
      if (!dry) dry = true, g.happened("thirsty", ""), g.hud = "THIRSTY", g.hud_t = 2;
      if ((th_t += dt) >= num(c, "hurt_every", 3)) th_t = 0, g.arena->life.hurt(1);
    } else dry = false, th_t = 0;
    Ui::set(g, "thirst", v);
    going_drink = bot && well.x < INF && (v < mx * 0.5 || (water && v < mx));
    if (going_drink) want = wd < wr * 0.5f ? glm::vec3(0) : normalized(glm::vec3(well.x - me.x, 0, well.z - me.z));
  }
  return want;
}

void Xg::view(const Game&, View& v) const {
  if (zoom != 1.0f) v.proj[0][0] *= zoom, v.proj[1][1] *= zoom;
  if (shake > 0.0005f) v.view = glm::translate(glm::mat4(1), glm::vec3(sinf((float)t * 97) * shake, cosf((float)t * 83) * shake, 0)) * v.view;
}

void Xg::draw(const Game& g) const {
  if (!g.arena) return; // limit: drawn only with "combat" (its white texture)
  for (glm::vec3 w : wells) { // a well: a low blue drum (placeholder: no well model yet)
    Material m;
    m.tex = g.arena->white, m.tint = hex_colour("#3a6ea8"), m.unsnapped = true;
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), w + glm::vec3(0, 0.35f, 0)), glm::vec3(1.2f, 0.7f, 1.2f)));
  }
  for (size_t i = 0; i < pts.size(); i++) {
    if (got[i]) continue;
    Material m;
    m.tex = g.arena->white, m.tint = hex_colour("#ffd030"), m.unsnapped = true;
    glm::mat4 at = glm::translate(glm::mat4(1), pts[i] + glm::vec3(0, 0.6f + 0.1f * sinf((float)t * 3), 0));
    ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::rotate(at, (float)t * 2, glm::vec3(0, 1, 0)), glm::vec3(0.3f)));
  }
}

std::string Xg::note(const Game& g) const {
  std::string s;
  if (!pts.empty()) s += " Collecting: " + std::to_string(collected) + "/" + std::to_string(pts.size()) + ".";
  if (has("magic")) s += " Mana " + std::to_string((int)mana) + ".";
  if (ch_left > 0) s += " Chased: " + std::to_string((int)ch_left) + " s to survive.";
  if (has("drop_in") && !landed) s += " Gliding down.";
  if (has("lives")) s += " Lives " + std::to_string((int)Ui::value(g, "lives")) + ".";
  if (has("thirst")) s += " Thirst " + std::to_string((int)Ui::value(g, "thirst")) + (going_drink ? ": going to the well to drink." : ".");
  return s;
}
