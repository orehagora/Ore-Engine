// extras_h.h: twelve small mechanics, each on its own record key, all driven from Xh::steer (one call a play step).
#include "extras_h.h"
#include "combat.h"
#include "gdmath.h"
#include "gl.h"
#include "guns.h"
#include "pack.h"
#include "traverse.h"
#include "vehicle.h"
using nlohmann::json;
using namespace gd;

static const char* KEYS[] = {"lockpick", "swing", "open_world", "time_rewind", "single_screen", "ball_rolling", "one_hit", "oxygen", "auto_fire", "conveyors", "interiors", "ads"};
static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static glm::vec3 at3(const json& a) { return a.size() >= 3 ? glm::vec3(a[0].get<float>(), a[1].get<float>(), a[2].get<float>()) : glm::vec3(a[0].get<float>(), 0, a[1].get<float>()); }
static glm::vec2 at2(const json& a) { return a.size() >= 3 ? glm::vec2(a[0].get<float>(), a[2].get<float>()) : glm::vec2(a[0].get<float>(), a[1].get<float>()); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static glm::vec3 toward(glm::vec3 from, glm::vec3 to) { return normalized(glm::vec3(to.x - from.x, 0, to.z - from.z)); }
static bool live(const Mob& c) { return c.mode != "dead"; }
static bool in_box(glm::vec3 p, const json& b) { // a footprint {"at": [x,z], "size": [w,d]}
  glm::vec2 c = at2(b["at"]), s = at2(b["size"]);
  return fabsf(p.x - c.x) <= s.x * 0.5f && fabsf(p.z - c.y) <= s.y * 0.5f;
}
static glm::vec3 belt_dir(const json& b) { glm::vec2 d(b["dir"][0].get<float>(), b["dir"][1].get<float>()); return glm::length(d) > 0 ? glm::vec3(glm::normalize(d).x, 0, glm::normalize(d).y) : glm::vec3(0, 0, -1); }
static void give(Game& g, const json& items) {
  if (g.pack && items.is_object())
    for (auto& [item, n] : items.items()) g.pack->add(item, n.get<int>());
}

std::shared_ptr<Xh> Xh::make(const json& rec) {
  json c = json::object();
  for (const char* k : KEYS)
    if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.empty()) return nullptr;
  auto x = std::make_shared<Xh>();
  x->cfg = c;
  return x;
}

void Xh::setup(Game& g) {
  if (has("oxygen")) air = num(cfg["oxygen"], "secs", 30);
  if (has("ball_rolling")) {
    ball_r = num(cfg["ball_rolling"], "radius", 0.5f);
    for (auto& t : cfg["ball_rolling"].value("things", json::array())) things.push_back({at2(t["at"]), num(t, "size", 1), false});
  }
  if (has("single_screen")) {
    auto& c = cfg["single_screen"];
    centre = c.contains("center") ? at2(c["center"]) : g.rec.contains("start") ? at2(g.rec["start"]) : glm::vec2(0);
  }
}

glm::vec3 Xh::steer(Game& g, glm::vec3 want, float dt) {
  t += dt, mult = 1;
  Mobs* ms = g.arena ? &g.arena->mobs : nullptr;
  const glm::vec3 me = g.player.position, face(-sinf(g.yaw), 0, -cosf(g.yaw));
  const bool bot = g.ai, has_goal = g.rec.contains("goal");
  const glm::vec3 goal = has_goal ? at3(g.rec["goal"]) : me;
  const double dmg_mul = g.arena ? g.arena->life.fx.mul("damage") : 1.0;
  const bool dead = g.arena && g.arena->life.dead;
  auto nearest = [&](float within) { // the closest live hostile creature
    MobP best;
    if (ms)
      for (auto& c : ms->live)
        if (live(*c) && ms->hostile(*c) && flat(c->p, me) < within && (!best || flat(c->p, me) < flat(best->p, me))) best = c;
    return best;
  };
  auto hud = [&](const std::string& s, float secs) { if (g.hud_t < 0.5f || secs > 1) g.hud = s, g.hud_t = secs; };

  if (has("lockpick")) { // hold the key beside a lock: the pick turns, the lock opens
    auto& c = cfg["lockpick"];
    int best = -1;
    float bd = 1e9f;
    auto locks = c.value("locks", json::array());
    for (int i = 0; i < (int)locks.size(); i++) {
      float d = flat(at3(locks[i]["at"]), me);
      if (!picked.count(locks[i].value("id", "")) && d < bd) best = i, bd = d;
    }
    if (best < 0) pick_t = 0;
    else {
      auto& l = locks[best];
      std::string id = l.value("id", "");
      if (id != pick_id) pick_id = id, pick_t = 0;
      float secs = num(l, "secs", 2.5f);
      bool near = bd < num(l, "reach", 2);
      if (bot && !dead) {
        if (near) want = glm::vec3(0);
        else if (bd < num(c, "bot_range", 40)) want = toward(me, at3(l["at"]));
      }
      if (near && (bot || g.held("pick")) && !dead) {
        pick_t += dt;
        hud("PICKING " + l.value("name", id) + " " + std::to_string((int)(100 * pick_t / secs)) + "%", 0.25f);
        if (pick_t >= secs) {
          picked.insert(id), picks++, pick_t = 0;
          g.set_flag("unlocked_" + id), give(g, l.value("gives", json::object()));
          hud(l.value("name", id) + " OPEN", 2), g.happened("lockpick", id);
        }
      } else pick_t = std::max(0.0f, pick_t - 2 * dt);
    }
  }

  glide_t += dt;
  if (has("swing")) { // hold the use key under an anchor: a rope pendulum; let go and the speed carries on
    auto& c = cfg["swing"];
    sw_cd -= dt;
    glm::vec3 a(0);
    bool any = false;
    for (auto& an : c.value("anchors", json::array())) {
      glm::vec3 p = at3(an["at"]);
      if (p.y > me.y + 2 && glm::length(p - me) < num(c, "reach", 14) && (!any || glm::length(p - me) < glm::length(a - me))) a = p, any = true;
    }
    bool mine = !bot && g.use_mine("swing", sw_on ? 0.0f : any ? glm::length(a - me) : 1e30f); // the use key under an anchor (the nearest use-thing wins)
    bool wants = !bot ? mine && g.held("use") : g.trav ? g.trav->swing_cmd == 1 : sw_on ? sw_t < num(c, "hold", 1.4f) : any && sw_cd <= 0 && flat(me, goal) > 12 && glm::dot(toward(me, a), toward(me, goal)) > 0.3f;
    if (!sw_on && wants && any && !dead) {
      sw_on = true, sw_a = a, sw_p = me, sw_floor = me.y, sw_len = glm::length(me - a), sw_t = 0, swings++;
      glm::vec3 to = g.trav && g.trav->hop == Trav::SWING ? glm::vec3(g.trav->hop_to.at.x, me.y, g.trav->hop_to.at.y) : goal; // traverse: the far side of its swing link
      sw_v = g.player.velocity + (bot ? toward(me, to) : face) * num(c, "boost", 3);
      g.happened("swing", "grab");
    }
    if (sw_on) {
      if (!wants || dead) {
        sw_on = false, glide = true, glide_t = 0, sw_cd = 2, glide_v = glm::vec3(sw_v.x, 0, sw_v.z);
        g.happened("swing", "release");
      } else { // gravity, then the rope holds the body on its sphere
        sw_v.y -= 22 * dt, sw_p += sw_v * dt;
        glm::vec3 d = sw_p - sw_a;
        float l = glm::length(d);
        if (l > sw_len) {
          glm::vec3 n = d / l;
          sw_p = sw_a + n * sw_len, sw_v -= n * std::max(0.0f, glm::dot(sw_v, n));
        }
        if (sw_p.y < sw_floor) sw_p.y = sw_floor, sw_v.y = std::max(0.0f, sw_v.y); // shortcut: the ground is flat at the grab height
        sw_t += dt, g.player.position = sw_p, g.player.velocity = sw_v, want = glm::vec3(0);
      }
    }
    if (glide) { // in the air after the rope: keep the speed until the feet land
      if (glide_t > 0.2f && g.player.on_floor) glide = false;
      else if (!sw_on) {
        float base = num(g.rec.value("mover", json::object()), "speed", 4), hs = glm::length(glide_v);
        want = normalized(glide_v), mult *= std::max(1.0f, hs / std::max(0.1f, base));
      }
    }
  }

  if (has("open_world")) { // landmarks found by walking near
    auto& c = cfg["open_world"];
    const json* near = nullptr;
    float nd = 1e9f;
    auto lm = c.value("landmarks", json::array());
    for (auto& l : lm) {
      std::string id = l.value("id", "");
      float d = flat(at3(l["at"]), me);
      if (found.count(id)) continue;
      if (d < num(l, "r", 18)) {
        found.insert(id), g.set_flag("found_" + id), give(g, l.value("gives", json::object()));
        hud("DISCOVERED: " + l.value("name", id), 2.5f), g.happened("discover", id);
      } else if (d < nd) nd = d, near = &l;
    }
    if (bot && near && nd < num(c, "bot_range", 50) && !nearest(10)) want = toward(me, at3((*near)["at"]));
  }

  if (has("time_rewind")) { // a ring of the last secs: hold the key to go back along it
    auto& c = cfg["time_rewind"];
    const float every = 0.1f;
    rew_cd -= dt;
    int hp = g.arena ? g.arena->life.hp : 0, mx = g.arena ? g.arena->life.max_hp : 0;
    bool can = !hist.empty() && !dead;
    bool wants = !bot ? g.held("rewind") : rewinding ? hp < 0.6 * mx : g.arena && hp < 0.35 * mx && rew_cd <= 0 && hist.front().hp > hp + 2;
    if (wants && can) {
      if (!rewinding) rewinds++, g.happened("rewind", "start");
      rewinding = true, rew_acc += num(c, "speed", 2) * dt / every;
      while (rew_acc >= 1 && !hist.empty()) {
        Snap s = hist.back();
        hist.pop_back(), rew_acc -= 1;
        g.player.position = s.p, g.player.velocity = glm::vec3(0);
        if (g.arena) g.arena->life.hp = std::max(g.arena->life.hp, s.hp);
      }
      want = glm::vec3(0), hud("REWIND", 0.25f);
    } else {
      if (rewinding) rewinding = false, rew_acc = 0, rew_cd = 8;
      if (!dead && (hist_t += dt) >= every) {
        hist_t = 0, hist.push_back({me, hp});
        if ((int)hist.size() > (int)(num(c, "secs", 5) / every)) hist.erase(hist.begin());
      }
    }
  }

  if (has("single_screen")) { // the screen's edge is a wall
    auto& c = cfg["single_screen"];
    glm::vec2 h = c.contains("half") ? at2(c["half"]) : glm::vec2(20);
    g.player.position.x = std::clamp(g.player.position.x, centre.x - h.x, centre.x + h.x);
    g.player.position.z = std::clamp(g.player.position.z, centre.y - h.y, centre.y + h.y);
  }

  if (has("ball_rolling")) { // a ball that gathers speed and picks up what is smaller than it
    auto& c = cfg["ball_rolling"];
    bool moving = glm::length(glm::vec2(want.x, want.z)) > 0.1f;
    roll = std::clamp(roll + (moving ? num(c, "accel", 1.2f) : -3.0f) * dt, 1.0f, num(c, "max", 2.4f));
    mult *= roll, spin += roll * 4 * dt / ball_r;
    Thing* near = nullptr;
    for (auto& th : things) {
      if (th.gone || th.size > ball_r * 2) continue;
      float d = glm::length(th.at - glm::vec2(me.x, me.z));
      if (d < ball_r + 0.4f) {
        th.gone = true, ball_r += num(c, "grow", 0.06f) * th.size, rolled++;
        g.happened("roll", std::to_string(rolled));
      } else if (!near || d < glm::length(near->at - glm::vec2(me.x, me.z))) near = &th;
    }
    if (bot && near && glm::length(near->at - glm::vec2(me.x, me.z)) < num(c, "bot_range", 25) && !nearest(8)) want = toward(me, glm::vec3(near->at.x, 0, near->at.y));
  }

  if (has("one_hit") && g.arena) { // any damage taken is a death
    auto& L = g.arena->life;
    if (L.dead) last_hp = -1;
    else {
      if (last_hp >= 0 && L.hp < last_hp && L.hp > 0) one_hits++, g.happened("one_hit", ""), L.hurt(L.hp);
      last_hp = L.dead ? -1 : L.hp;
    }
  }

  if (has("oxygen")) { // air in zones (or out of them); out of air the body takes damage
    auto& c = cfg["oxygen"];
    float mx = num(c, "secs", 30);
    auto zones = c.value("zones", json::array());
    bool in = false;
    const json* zn = nullptr;
    for (auto& z : zones)
      if (glm::length(at2(z["at"]) - glm::vec2(me.x, me.z)) < num(z, "r", 10)) in = true, zn = &z;
    bool airless = c.value("inside", true) ? in : !in;
    if (airless) air -= dt;
    else air = std::min((double)mx, air + num(c, "refill", 8) * dt);
    std::string tank = c.value("tank", "tank");
    if (airless && air < 0.25 * mx && g.pack && g.pack->count(tank) > 0 && g.pack->take(tank, 1)) air = std::min((double)mx, air + 0.5 * mx), g.happened("oxygen", "tank");
    if (air <= 0) {
      air = 0;
      if (!suffering) suffering = true, g.happened("oxygen", "out");
      if (g.arena && !dead && (dmg_acc += num(c, "damage", 1) * dt) >= 1) dmg_acc -= 1, gasps++, g.arena->life.hurt(1);
    } else suffering = false;
    if (air < mx) hud("AIR " + std::to_string((int)ceil(air)), 0.25f);
    if (bot && airless && air < 0.5 * mx && !zones.empty()) { // out of the bad air, or into the good
      glm::vec3 best = me;
      float bd = 1e9f;
      for (auto& z : zones) {
        glm::vec3 p = at3(z["at"]);
        if (flat(p, me) < bd) bd = flat(p, me), best = p;
      }
      want = c.value("inside", true) ? toward(best, me) : toward(me, best);
    }
  }

  fire_cd -= dt;
  if (has("auto_fire") && ms && !dead && fire_cd <= 0) { // the nearest hostile in sight gets hit
    auto& c = cfg["auto_fire"];
    if (MobP m = nearest(num(c, "range", 12)); m && g.arena->clear(me + glm::vec3(0, 1.2f, 0), m->p + glm::vec3(0, 1.0f, 0))) {
      ms->hurt(m, num(c, "damage", 2) * (float)dmg_mul, me, true);
      fire_cd = num(c, "every", 0.6f), shots++, g.happened("auto_fire", m->name);
    }
  }

  if (has("conveyors") && !(g.rides && g.rides->riding >= 0)) { // belts carry the body and the creatures on them
    for (auto& b : cfg["conveyors"].value("belts", json::array())) {
      glm::vec3 d = belt_dir(b) * num(b, "speed", 3) * dt;
      if (in_box(g.player.position, b) && g.player.position.y < 1.5f) g.player.position += d, carried++;
      if (ms)
        for (auto& m : ms->live)
          if (live(*m) && in_box(m->p, b)) m->p += d;
    }
  }

  if (has("interiors")) { // which building the body is in: its flag, its name, its roof
    std::string now;
    json nowb;
    for (auto& b : cfg["interiors"].value("buildings", json::array()))
      if (in_box(g.player.position, b)) now = b.value("id", ""), nowb = b;
    if (now != inside) {
      if (!inside.empty()) g.set_flag("in_" + inside, false), g.happened("exit", inside);
      if (!now.empty()) g.set_flag("in_" + now), entered++, hud(nowb.value("name", now), 2), g.happened("enter", now);
      inside = now;
    }
  }

  if (has("ads")) { // hold to look down the sights: narrower view, slower walk
    auto& c = cfg["ads"];
    const bool press = bot ? (bool)nearest(25) : g.held("ads") || mouse_ads;
    bool hold = press;
    const GunKind* kz = g.guns ? g.guns->cur() : nullptr;
    if (kz && !kz->zooms.empty()) {
      if (press && !ads_press) stop = (stop + 1) % ((int)kz->zooms.size() + 1);
      hold = stop > 0;
    } else {
      stop = 0;
      if (c.value("scoped_only", false)) hold = false;
    }
    ads_press = press;
    if (hold && !ads_hold) g.happened("ads", "on");
    ads_hold = hold;
    ads = std::clamp(ads + (hold ? 1 : -1) * dt / std::max(0.01f, num(c, "secs", 0.15f)), 0.0f, 1.0f);
    mult *= 1 - (1 - num(c, "slow", 0.5f)) * ads;
  }
  return want;
}

void Xh::view(const Game& g, View& v) const {
  if (has("single_screen")) { // straight down from a height that fits the whole screen
    glm::vec2 h = cfg["single_screen"].contains("half") ? at2(cfg["single_screen"]["half"]) : glm::vec2(20);
    float height = std::max(h.y * v.proj[1][1], h.x * v.proj[0][0]) + 1;
    v.view = glm::lookAt(glm::vec3(centre.x, height, centre.y + 0.01f), glm::vec3(centre.x, 0, centre.y), glm::vec3(0, 0, -1));
  }
  if (ads > 0.001f) {
    const GunKind* k = g.guns ? g.guns->cur() : nullptr; // a gun's own "zoom" (a scope) over the record's
    float z = 1 + ((k && stop > 0 && stop <= (int)k->zooms.size() ? k->zooms[stop - 1] : k && k->zoom > 0 ? k->zoom : num(cfg["ads"], "zoom", 2.2f)) - 1) * ads;
    v.proj[0][0] *= z, v.proj[1][1] *= z;
  }
  (void)g;
}

static GLuint white_tex() {
  static GLuint tx = 0;
  if (!tx) {
    uint8_t px[4] = {255, 255, 255, 255};
    tx = texture_create(px, 1, 1);
  }
  return tx;
}
static void box(glm::vec3 at, glm::vec3 size, const char* colour, float turn = 0, glm::vec3 axis = glm::vec3(0, 1, 0)) {
  Material m;
  m.tex = white_tex(), m.tint = hex_colour(colour), m.unsnapped = true;
  ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::rotate(glm::translate(glm::mat4(1), at), turn, axis), size));
}

void Xh::draw(const Game& g) const {
  if (has("lockpick"))
    for (auto& l : cfg["lockpick"].value("locks", json::array())) box(at3(l["at"]) + glm::vec3(0, 0.5f, 0), glm::vec3(0.4f), picked.count(l.value("id", "")) ? "#40c050" : "#d04030", (float)t);
  if (has("swing"))
    for (auto& a : cfg["swing"].value("anchors", json::array())) box(at3(a["at"]), glm::vec3(0.3f), "#c0a050");
  if (sw_on) { // the rope
    glm::vec3 mid = (sw_a + g.player.position) * 0.5f + glm::vec3(0, 1, 0), d = sw_a - g.player.position - glm::vec3(0, 1, 0);
    float len = glm::length(d);
    if (len > 0.1f) {
      glm::vec3 ax = glm::cross(glm::vec3(0, 1, 0), d / len);
      box(mid, glm::vec3(0.04f, len, 0.04f), "#c8b070", acosf(std::clamp(d.y / len, -1.0f, 1.0f)), glm::length(ax) > 1e-4f ? normalized(ax) : glm::vec3(1, 0, 0));
    }
  }
  if (has("conveyors"))
    for (auto& b : cfg["conveyors"].value("belts", json::array())) {
      glm::vec2 c = at2(b["at"]), s = at2(b["size"]), d(belt_dir(b).x, belt_dir(b).z);
      box({c.x, 0.04f, c.y}, {s.x, 0.08f, s.y}, "#404048");
      float along = fabsf(d.x) * s.x + fabsf(d.y) * s.y, sp = num(b, "speed", 3);
      for (int i = 0; i < 4; i++) { // light bars sliding with the belt
        float u = fmodf((float)t * sp + i * along / 4, along) - along * 0.5f;
        box({c.x + d.x * u, 0.1f, c.y + d.y * u}, {std::max(0.3f, s.x * fabsf(d.y)), 0.04f, std::max(0.3f, s.y * fabsf(d.x))}, "#e0c040");
      }
    }
  if (has("interiors"))
    for (auto& b : cfg["interiors"].value("buildings", json::array()))
      if (b.value("id", "") != inside) box({at2(b["at"]).x, num(b, "h", 3), at2(b["at"]).y}, {at2(b["size"]).x + 0.4f, 0.25f, at2(b["size"]).y + 0.4f}, "#8a4a38");
  if (has("ball_rolling")) {
    for (auto& th : things)
      if (!th.gone) box({th.at.x, 0.2f * th.size + 0.1f, th.at.y}, glm::vec3(0.4f * th.size), "#d0a030", (float)t);
    box(g.player.position + glm::vec3(0, ball_r, 0), glm::vec3(ball_r * 2), "#4080d0", spin, glm::vec3(1, 0, 0));
  }
}

std::string Xh::note(const Game& g) const {
  (void)g;
  std::string s;
  if (!picked.empty() || pick_t > 0) s += " Picked " + std::to_string(picked.size()) + " locks.";
  if (sw_on) s += " Swinging on a rope.";
  if (!found.empty()) s += " Found " + std::to_string(found.size()) + " landmarks.";
  if (rewinding) s += " Rewinding time.";
  if (suffering) s += " Out of air.";
  if (ads > 0.5f) s += " Aiming down the sights.";
  if (!inside.empty()) s += " Inside " + inside + ".";
  return s;
}
