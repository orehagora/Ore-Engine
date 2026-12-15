// movement_stances_stamina (stance.h): stances, stamina, mantling, climbing, leaning; both worlds.
#include "stance.h"
#include "achievements.h"
#include "combat.h"
#include "gdmath.h"
#include "physics.h"
#include "platformer.h"
#include "sandbox.h"
#include "stealth.h"
#include <SDL3/SDL_keyboard.h>
#include <cstdio>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;
using namespace gd;

static const glm::vec3 UP{0, 1, 0};
static constexpr float R = 0.3f;
static const json DEFAULTS = json::parse(R"({
  "stand":  {"speed": 1,    "height": 1,    "noise": 6,   "fov": 0},
  "sprint": {"speed": 1.6,  "height": 1,    "noise": 14,  "fov": 8, "cost": 12},
  "crouch": {"speed": 0.5,  "height": 0.6,  "noise": 2,   "fov": 0, "edge": true},
  "prone":  {"speed": 0.22, "height": 0.32, "noise": 0.5, "fov": 0},
  "slide":  {"speed": 1.75, "height": 0.5,  "noise": 8,   "fov": 6, "secs": 0.75, "cost": 10, "end_speed": 0.6},
  "stamina": {"max": 100, "regen": 20, "delay": 1.0, "recover": 30, "rest": {"still": 1.5, "walk": 1, "crouch": 1.25, "prone": 2}},
  "winded": {"speed": 0.8},
  "mantle": {"max": 2.1, "secs": 0.5, "cost": 10},
  "climb":  {"speed": 2, "cost": 8},
  "lean":   {"by": 0.35, "roll": 8},
  "hunger": {"sprint_per_m": 0.03, "min": 6},
  "bot":    {"sprint": true}
})");

static float f(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float tall(const Game& g) { return g.box ? Sandbox::TALL : 1.7f; }
static bool& on_floor(Game& g) { return g.box ? g.box->on_floor : g.player.on_floor; }
static glm::vec3& vel(Game& g) { return g.box ? g.box->vel : g.player.velocity; }
static const Effects* fx(const Game& g) { return g.box ? &g.box->life.fx : g.arena ? &g.arena->life.fx : nullptr; }
static float top(const Solid& s) { return s.centre.y + s.size.y * 0.5f; }
static float bottom(const Solid& s) { return s.centre.y - s.size.y * 0.5f; }
static bool over(const Solid& s, glm::vec3 p, float r) { // p within r of the box's footprint (it turns about y only)
  glm::vec3 l = rotated_y(p - s.centre, -s.yaw);
  glm::vec2 half(s.size.x * 0.5f, s.size.z * 0.5f), q(std::clamp(l.x, -half.x, half.x), std::clamp(l.z, -half.y, half.y));
  return glm::length(glm::vec2(l.x, l.z) - q) < r;
}
template <class F> static void solids(const Game& g, glm::vec3 p, F&& each) { // what the walking sim's mover meets near p
  for (const Solid& s : g.level.solids) each(s);
  if (g.phys) for (const Solid& s : g.phys->solids) each(s);
  Chunk here = g.gen.chunk_of(p);
  for (int dz = -1; dz <= 1; dz++)
    for (int dx = -1; dx <= 1; dx++)
      if (auto it = g.gen.chunks.find({here.first + dx, here.second + dz}); it != g.gen.chunks.end())
        for (const Solid& s : it->second.solids) each(s);
}
// Anything solid round the column p (radius r) between heights y0 and y1?
static bool blocked(const Game& g, glm::vec3 p, float r, float y0, float y1) {
  if (g.box) return g.box->hits_box({p.x, y0, p.z}, r, y1 - y0);
  bool hit = false;
  solids(g, p, [&](const Solid& s) { hit = hit || (bottom(s) < y1 && top(s) > y0 && over(s, p, r)); });
  return hit;
}
// The top of what stands just ahead of the feet, up to `reach` over them (-INF: nothing)
static float ledge(const Game& g, glm::vec3 p, glm::vec3 dir, float reach) {
  glm::vec3 q = p + dir * (R + 0.25f);
  if (g.box) return g.box->top_hit({q.x, p.y + 0.05f, q.z}, 0.05f, reach);
  float best = -INF;
  solids(g, q, [&](const Solid& s) {
    if (top(s) > p.y + 0.05f && top(s) <= p.y + reach && bottom(s) < p.y + reach && over(s, q, 0.05f)) best = std::max(best, top(s));
  });
  return best;
}

Stance::Stance(const json& spec, const json& rec) {
  cfg = DEFAULTS;
  if (spec.is_object()) cfg.merge_patch(spec);
  max = stamina = f(cfg["stamina"], "max", 100);
  for (const json& it : rec.value("items", json::array())) // a fixed level's boxes marked "climb"
    if (it.value("climb", false) && it.contains("s") && !it.contains("glb")) climbable.push_back({v3(it.value("p", json{0, 0, 0})), v3(it["s"]), 0});
}

const json& Stance::of(const std::string& st) const { return cfg.contains(st) ? cfg[st] : cfg["stand"]; }
float Stance::fov() const { return f(of(now), "fov", 0); }
bool Stance::edge() const { return now == "crouch" && of("crouch").value("edge", false); }
float Stance::climb_speed() const { return f(cfg["climb"], "speed", 2); }

float Stance::speed() const {
  float s = f(of(now), "speed", 1);
  if (now == "slide") { // from the slide's speed down to its end speed
    float secs = std::max(0.01f, f(of("slide"), "secs", 0.75f));
    s = f(of("slide"), "end_speed", 0.6f) + (s - f(of("slide"), "end_speed", 0.6f)) * std::clamp(slide_t / secs, 0.0f, 1.0f);
  }
  return s * (winded ? f(cfg["winded"], "speed", 0.8f) : 1.0f);
}

bool Stance::spend(double n) {
  if (n <= 0) return true;
  if (stamina < n) return false;
  stamina -= n, rest = 0;
  if (stamina <= 1e-9) stamina = 0, winded = true;
  return true;
}

struct StanceIn { bool sprint = false, crouch = false, prone = false, jump = false; float lean = 0; };

bool Stance::step(Game& g, float dt) {
  glm::vec3 p = g.player.position, dir(g.want.x, 0, g.want.z);
  bool moving = glm::length(dir) > 0.1f;
  dir = normalized(dir);
  float T = tall(g);
  auto event = [&](const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); };
  auto fits = [&](float frac) { return !blocked(g, p, R * 0.95f, p.y + 0.05f, p.y + T * frac); };
  if (mantle_t > 0) { // up first, then over the edge
    mantle_t = std::max(0.0f, mantle_t - dt);
    float k = 1 - mantle_t / mantle_secs, up = std::min(1.0f, k / 0.6f), over = std::clamp((k - 0.6f) / 0.4f, 0.0f, 1.0f);
    g.player.position = glm::vec3(mantle_from.x + (mantle_to.x - mantle_from.x) * over, mantle_from.y + (mantle_to.y - mantle_from.y) * up,
                                  mantle_from.z + (mantle_to.z - mantle_from.z) * over);
    vel(g) = glm::vec3(0), g.want = glm::vec3(0);
    if (mantle_t <= 0) on_floor(g) = true;
    if (g.box) g.box->_fall = 0;
    noise = f(of("stand"), "noise", 6);
    return true;
  }
  StanceIn in;
  const bool allow_prone = g.rec.value("prone", json(true)) != false;
  const bool allow_lean = g.rec.value("lean_peek", json(true)) != false;
  if (!allow_prone) _prone_on = false;
  if (g.ai) { // the auto-player: sprints on its way; an achievement that asks for a stance, a slide or a mantle gets it
    std::string aim = Ach::aim(g);
    _bot_t += dt;
    bool on = fmodf(_bot_t, 2.0f) < 1.0f; // held a second, let go a second (so a count of them rises)
    bool food = !g.box || g.box->life.hunger > f(cfg["hunger"], "min", 6) + 1;
    const bool quiet = g.stealth && g.stealth->quiet_for(g);
    in.sprint = !quiet && cfg["bot"].value("sprint", true) && moving && food && (now == "sprint" || stamina >= f(cfg["stamina"], "recover", 30));
    if (aim == "/ev/stance/crouch") in.crouch = on, in.sprint = false;
    if (allow_prone && aim == "/ev/stance/prone") in.prone = on, in.sprint = false;
    if (aim == "/ev/slide") in.sprint = moving, in.crouch = now == "sprint" && stamina >= f(of("slide"), "cost", 10);
    _ledge = glm::vec3(INF);
    if (aim == "/ev/mantle" && !g.box) { // to the nearest ledge a jump cannot reach (walking sim, fixed levels)
      float jump = f(g.rec.value("mover", json::object()), "jump", 1), reach = f(cfg["mantle"], "max", 2.1f), best = 40;
      solids(g, p, [&](const Solid& s) {
        float up = top(s) - p.y;
        if (up <= jump + 0.05f || up > reach || s.size.x < 0.7f || s.size.z < 0.7f) return;
        glm::vec3 l = rotated_y(p - s.centre, -s.yaw);
        glm::vec3 near = s.centre + rotated_y(glm::vec3(std::clamp(l.x, -s.size.x * 0.5f, s.size.x * 0.5f), 0, std::clamp(l.z, -s.size.z * 0.5f, s.size.z * 0.5f)), s.yaw);
        if (float d = glm::length(glm::vec2(near.x - p.x, near.z - p.z)); d < best) best = d, _ledge = near;
      });
      if (_ledge.x < 1e29f) dir = normalized(glm::vec3(_ledge.x - p.x, 0, _ledge.z - p.z)), g.want.x = dir.x, g.want.z = dir.z, moving = true;
    }
    in.jump = moving; // it mantles whatever ledge it walks into that a jump cannot reach
    _prone_on = in.prone;
  } else if (!g.typing && !(g.box && g.box->open)) {
    in.sprint = g.held(g.box ? "sprint" : "run"), in.crouch = g.held(g.box ? "sneak" : "crouch"), in.jump = g.want.y > 0; // the key table (game.h)
    bool pk = allow_prone && g.held("prone");
    if (pk && !_prone_key) _prone_on = !_prone_on; // the prone key toggles
    _prone_key = pk;
    if (in.sprint || in.jump || in.crouch) _prone_on = false;
    in.prone = _prone_on;
    in.lean = g.box || !allow_lean ? 0.0f : (float)g.held("lean_right") - (float)g.held("lean_left");
  }
  if (!cfg.value("sprint", json()).is_object()) in.sprint = false; // "sprint": false: no sprint (the run key is another game's word)
  bool floor = on_floor(g);
  // climbing: a fixed level's "climb" box walked into (the sandbox's ladders climb by themselves and only cost stamina)
  bool was_climbing = climbing;
  climbing = false;
  if (moving && g.box) climbing = g.box->_on_ladder(p);
  else if (moving)
    for (const Solid& s : climbable)
      if (over(s, p + dir * 0.05f, R + 0.06f) && p.y < top(s) - 0.05f && p.y + T > bottom(s)) climbing = true;
  if (climbing) {
    double c = f(cfg["climb"], "cost", 8) * dt;
    if (stamina >= c) stamina -= c, rest = 0;
    else climbing = false, winded = true, stamina = 0; // out of breath: lets go (the sandbox's ladder still holds you)
    if (climbing && !was_climbing) event("climb", "");
  }
  // mantling: jumping at a ledge a jump cannot reach (or climbing up to its top)
  float jump = f(g.rec.value("mover", json::object()), "jump", g.box ? 1.25f : 1.0f), reach = f(cfg["mantle"], "max", 2.1f);
  if (floor) _floor_y = p.y;
  if ((in.jump || climbing) && moving && now != "prone") {
    float t = ledge(g, p, dir, climbing ? reach : std::max(0.1f, _floor_y + reach - p.y)); // climbing: from where the hands are
    glm::vec3 to = p + dir * (R + 0.25f);
    to.y = t + 0.01f;
    float ch = f(of("crouch"), "height", 0.6f);
    if (t > -1e8f && (climbing || t > _floor_y + jump + 0.05f) && !blocked(g, to, R * 0.9f, to.y, to.y + T * ch) && !blocked(g, p, R * 0.9f, p.y + T * h, to.y + T * ch) &&
        spend(f(cfg["mantle"], "cost", 10))) {
      mantle_secs = mantle_t = std::max(0.05f, f(cfg["mantle"], "secs", 0.5f));
      mantle_from = p, mantle_to = to, climbing = false;
      event("mantle", "");
      return step(g, 0);
    }
  }
  // the stance
  if (g.plat) { // one crouch: with the platformer on, its crouch, slide and run are the moves; the stance follows them
    std::string want = g.plat->move == "crouch" || g.plat->move == "slide" ? g.plat->move : in.prone ? "prone" : in.sprint && moving && !winded ? "sprint" : "stand";
    if (want != now && (want == "crouch" || want == "prone" || want == "sprint")) event("stance", want);
    now = want;
  } else if (now == "slide") {
    slide_t -= dt;
    g.want.x = slide_dir.x, g.want.z = slide_dir.z, moving = true;
    if (slide_t <= 0 || !floor) now = fits(1) && !in.crouch ? "stand" : "crouch";
  } else {
    bool food = !g.box || g.box->life.hunger > f(cfg["hunger"], "min", 6);
    std::string want = in.prone ? "prone" : in.crouch ? "crouch" : in.sprint && moving && !winded && food && floor ? "sprint" : "stand";
    if (now == "sprint" && in.crouch && floor && moving && spend(f(of("slide"), "cost", 10))) {
      want = "slide", slide_t = f(of("slide"), "secs", 0.75f), slide_dir = dir;
      event("slide", "");
    }
    if (now == "sprint" && want == "stand" && !floor) want = "sprint"; // a jump keeps the run going
    float wh = f(of(want), "height", 1);
    if (wh > h + 1e-4f && !fits(wh)) want = fits(f(of("crouch"), "height", 0.6f)) && h <= f(of("crouch"), "height", 0.6f) + 1e-4f ? "crouch" : now; // no room to stand up
    if (want != now && want != "stand" && want != "slide") event("stance", want);
    now = want;
  }
  if (now == "crouch" || now == "prone" || now == "slide") g.want.y = 0; // no jump from low down
  if (now == "sprint" && moving) {
    double c = f(of("sprint"), "cost", 12) * dt;
    if (stamina > c) stamina -= c, rest = 0;
    else stamina = 0, winded = true, now = "stand", event("winded", "");
    if (g.box) g.box->life.tire(glm::length(glm::vec2(vel(g).x, vel(g).z)) * dt * f(cfg["hunger"], "sprint_per_m", 0.03f));
  }
  // stamina grows back after `delay` s without spending, faster resting low or still; the effects' "stamina" stat scales it
  rest += dt;
  const json& st = cfg["stamina"];
  if (rest >= f(st, "delay", 1) && now != "sprint" && !climbing) {
    const json& r = st.value("rest", json::object());
    float m = !moving ? f(r, "still", 1.5f) : now == "crouch" ? f(r, "crouch", 1.25f) : now == "prone" ? f(r, "prone", 2) : f(r, "walk", 1);
    if (now == "prone") m = std::max(m, f(r, "prone", 2));
    stamina = std::min(max, stamina + f(st, "regen", 20) * m * (fx(g) ? fx(g)->mul("stamina") : 1.0) * dt);
  }
  if (winded && stamina >= f(st, "recover", 30)) winded = false;
  h = move_toward(h, f(of(now), "height", 1), dt * 4);
  g.stand = h;
  // leaning (first person only, not running): as far as the wall beside the head lets it
  float want_lean = g.fp && !g.orbit && now != "sprint" && now != "slide" ? in.lean : 0.0f;
  lean = move_toward(lean, want_lean, dt * 5);
  if (lean != 0) {
    float by = f(cfg["lean"], "by", 0.35f);
    glm::vec3 side(cosf(g.yaw), 0, -sinf(g.yaw)), eye = p + UP * (Game::EYE * h);
    while (fabsf(lean) > 0.01f && blocked(g, eye + side * (lean * by), 0.12f, eye.y - 0.1f, eye.y + 0.1f)) lean *= 0.5f;
  }
  noise = moving ? f(of(now), "noise", 6) : 0.0f;
  return false;
}

std::string Stance::note(const Game& g) const {
  char b[160];
  int s = (int)stamina, m = (int)max;
  if (winded) return snprintf(b, sizeof b, " Legs: winded, walking until stamina is back to %d.", (int)f(cfg["stamina"], "recover", 30)), b;
  if (mantle_t > 0) return " Legs: climbing over the ledge.";
  if (_ledge.x < 1e29f) return " Legs: heading for a ledge to climb onto.";
  if (climbing) return snprintf(b, sizeof b, " Legs: climbing (stamina %d of %d).", s, m), b;
  if (now == "sprint") return snprintf(b, sizeof b, " Legs: sprinting while stamina lasts (%d of %d).", s, m), b;
  if (now == "slide") return " Legs: sliding.";
  if (now == "crouch" || now == "prone") return " Legs: " + std::string(now == "crouch" ? "crouching" : "lying prone") + " (quieter).";
  return "";
}

glm::mat4 stance_camera(const Game& g, glm::mat4 c) {
  if (!g.stance) return c;
  float by = f(g.stance->cfg["lean"], "by", 0.35f), roll = glm::radians(f(g.stance->cfg["lean"], "roll", 8));
  glm::vec3 at = g.player.position + UP * g.stance->eye(Game::EYE) + glm::vec3(cosf(g.yaw), 0, -sinf(g.yaw)) * (g.stance->lean * by);
  glm::mat4 m = glm::translate(glm::mat4(1), at);
  return glm::rotate(glm::rotate(glm::rotate(m, g.yaw, UP), g.pitch, {1, 0, 0}), -g.stance->lean * roll, {0, 0, 1});
}

void stance_pose(Game& g) { // the body seen from outside: lower when crouched, flat when prone (placeholder: no crouch clips yet)
  if (g.stance->now == "prone" && g.stance->h < 0.5f) g.body.at = glm::rotate(glm::translate(g.body.at, UP * 0.15f), 1.45f, {1, 0, 0});
  else g.body.at = glm::scale(g.body.at, {1, g.stance->h, 1});
}
