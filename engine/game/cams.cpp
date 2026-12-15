// Base fixed_and_bank_cameras (cams.h says what a record turns on). Behaviour here, numbers and names in the record.
// The zones are rules of the one trigger table (triggers.cpp runs them); this file holds the cameras, the walk under
// them, the monitor and the auto-player's errands. The rules part runs on the fixed step; camera() only reads.
#include "cams.h"
#include "game.h"
#include "gd.h"
#include "gdmath.h"
#include "hud.h"
#include "log.h"
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
using json = nlohmann::json;
using namespace gd;

static float f(const json& j, const char* k, float fb) { return j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static bool none(glm::vec3 v) { return v.x >= 1e29f; }
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static bool inside(const Cams::Zone& z, glm::vec3 p) { // as the trigger's box condition (triggers.cpp holds)
  glm::vec3 h = z.size * 0.5f, d = glm::abs(p - z.at);
  return d.x <= h.x && d.z <= h.z && p.y >= z.at.y - h.y - 0.1f && p.y <= z.at.y + h.y;
}

void Cams::setup(Game& g) {
  g.cams = nullptr;
  if (g.box || g.side || g.top || g.rec.contains("cursor") || !g.rec.contains("cams") || !g.rec["cams"].is_object()) return;
  const json& s = g.rec["cams"];
  auto c = std::make_shared<Cams>();
  c->move = s.value("move", "camera"), c->hold = s.value("hold", true), c->tour = s.value("tour", true);
  c->turn = f(s, "turn", 180), c->back = f(s, "back", 0.6f);
  json vs = s.value("views", json::object()); // kept: items() of a temporary would dangle
  for (auto& [name, v] : vs.items())
    if (v.is_object() && v.contains("at")) c->views[name] = {v3(v["at"]), v3(v.value("look", json{0, 0, 0})), v.value("track", false)};
  for (auto& z : s.value("zones", json::array()))
    if (z.is_object() && z.contains("at") && c->views.count(z.value("view", ""))) c->zones.push_back({z["view"], v3(z["at"]), v3(z.value("size", json{8, 4, 8}))});
    else log_line("cams: a zone needs \"at\" and a \"view\" that is in \"views\": %s", z.dump().c_str());
  std::vector<std::string> made;
  if (c->views.empty()) { // no views: one tracking corner camera per cell over the level (or round the start)
    glm::vec3 st = v3(g.rec.value("start", json{0, 0, 0}));
    float cell = std::max(2.0f, f(s, "grid", 16));
    glm::vec2 lo(st.x - 48, st.z - 48), hi(st.x + 48, st.z + 48);
    bool any = false;
    for (auto& it : g.rec.value("items", json::array()))
      if (it.is_object() && it.contains("p")) {
        glm::vec3 p = v3(it["p"]);
        lo = any ? glm::min(lo, glm::vec2(p.x, p.z)) : glm::vec2(p.x, p.z), hi = any ? glm::max(hi, glm::vec2(p.x, p.z)) : glm::vec2(p.x, p.z), any = true;
      }
    if (any) lo = glm::min(lo, glm::vec2(st.x, st.z)), hi = glm::max(hi, glm::vec2(st.x, st.z));
    int nx, nz;
    for (;; cell *= 1.25f) {
      nx = std::max(1, (int)ceilf((hi.x - lo.x) / cell)), nz = std::max(1, (int)ceilf((hi.y - lo.y) / cell));
      if (nx * nz <= 64) break;
    }
    glm::vec2 o = (lo + hi) * 0.5f - glm::vec2(nx, nz) * cell * 0.5f; // the cells centred on the level
    for (int iz = 0; iz < nz; iz++)
      for (int ix = 0; ix < nx; ix++) {
        glm::vec2 m = o + (glm::vec2(ix, iz) + 0.5f) * cell, e = m + glm::vec2(cell * 0.45f);
        float ground = g.has_gen ? (float)g.gen.height(m.x, m.y) : st.y, eye = std::max(ground, g.has_gen ? (float)g.gen.height(e.x, e.y) : st.y) + 2 + cell * 0.3f;
        std::string name = "cam " + std::to_string(made.size() + 1);
        c->views[name] = {{e.x, eye, e.y}, {m.x, ground, m.y}, true};
        made.push_back(name);
        if (s.value("cut", true)) c->zones.push_back({name, {m.x, ground, m.y}, {cell, 400, cell}}); // any height: the endless world's hills
      }
  }
  if (s.contains("bank") && s["bank"].is_object()) {
    const json& b = s["bank"];
    for (auto& n : b.value("cams", json::array()))
      if (n.is_string() && c->views.count(n)) c->bank.push_back(n);
    if (made.empty())
      for (auto& [k, x] : c->views) made.push_back(k);
    for (size_t i = 0; !b.contains("cams") && i < made.size() && i < 9; i++) c->bank.push_back(made[i]); // default: every view (9 at most)
    if (b.contains("seat")) c->seat = v3(b["seat"]);
    c->reach = f(b, "reach", 1.5f), c->look_s = f(b, "look", 1.0f);
  }
  c->first = s.value("start", "");
  if (!c->views.count(c->first)) {
    glm::vec3 st = v3(g.rec.value("start", json{0, 0, 0}));
    c->first = c->zones.empty() ? "" : c->zones[0].view;
    for (auto& z : c->zones)
      if (inside(z, st + glm::vec3(0, 0.1f, 0))) { c->first = z.view; break; }
  }
  g.cams = c;
  if (!c->zones.empty() || !c->first.empty()) g.fp = false, g.orbit = nullptr; // a fixed camera: no mouse look, the body drawn
}

void Cams::rules(const Game& g, json& rules) {
  if (!g.cams || !rules.is_array()) return;
  for (size_t i = 0; i < g.cams->zones.size(); i++) {
    const Zone& z = g.cams->zones[i];
    rules.push_back({{"id", "cam " + std::to_string(i + 1) + ": " + z.view}, {"when", {{"enter", jv(z.at)}, {"size", jv(z.size)}}}, {"do", json::array({{{"view", z.view}}})},
                     {"once", false}, {"bot", false}});
  }
}

void Cams::cut(Game& g, const std::string& name) {
  if (!g.cams || !g.cams->views.count(name)) return log_line("cams: no view '%s' to cut to", name.c_str());
  Cams& c = *g.cams;
  bool fresh = c.seen.insert(name).second;
  if (name != c.view || fresh) c.view = name, g.happened("view", name);
}

void Cams::start(Game& g) {
  view = first, seen.clear(), flipped.clear(), skip.clear(), on = -1, bank_done = false, watch = target_t = 0, target = "", target_at = glm::vec3(1e30f);
  heading = g.body_yaw;
  for (bool& w : was) w = false;
}

const std::string& Cams::showing() const {
  static const std::string nothing;
  const std::string& n = on >= 0 ? bank[on] : view;
  return views.count(n) ? n : nothing;
}

glm::mat4 Cams::camera(const Game& g) const {
  const View& v = views.at(showing());
  glm::vec3 look = v.track ? g.player.position + glm::vec3(0, 1, 0) : v.look, d = look - v.at;
  if (glm::length(d) < 1e-3f) d = {0, 0, -1}, look = v.at + d;
  glm::vec3 up = fabsf(glm::normalize(d).y) > 0.999f ? glm::vec3(0, 0, -1) : glm::vec3(0, 1, 0); // straight down: north is up the picture
  return glm::inverse(glm::lookAt(v.at, look, up));
}

void Cams::flip(Game& g, int i) {
  if (i >= 0 && on < 0) g.happened("bank", "up"), g.sfx("ui");
  if (i < 0) {
    if (on >= 0) g.happened("bank", "down"), g.sfx("ui");
    on = -1;
    return;
  }
  on = i, flipped.insert(bank[i]), g.happened("bank_cam", bank[i]);
}

// The monitor's feed look over the picture: greyed, scan lines, the camera's name, REC, the keys (placeholder art)
void Cams::hud(const Game& g, uint8_t* px, int w, int h) const {
  if (on < 0) return;
  hud_put_fill(px, w, h, 0, 0, (float)w, (float)h, glm::vec4(0.55f, 0.6f, 0.55f, 0.3f));
  for (int y = 0; y < h; y += 3) hud_put_fill(px, w, h, 0, (float)y, (float)w, 1, glm::vec4(0, 0, 0, 0.18f));
  std::string name = "CAM " + std::to_string(on + 1) + "/" + std::to_string(bank.size()) + "  " + to_upper(bank[on]);
  std::string keys = g.key_name("cam_prev") + " " + g.key_name("cam_next") + " FLIP   " + g.key_name("monitor") + " DOWN";
  hud_put_text(px, w, h, 8, 4, 3, glm::vec4(1), name, 3);
  hud_put_fill(px, w, h, (float)w - 30, 5, 5, 5, glm::vec4(0.9f, 0.1f, 0.1f, 1));
  hud_put_text(px, w, h, 8, (float)w - 22, 3, glm::vec4(1), "REC", 3);
  hud_put_text(px, w, h, 8, 4, (float)h - 12, glm::vec4(1), keys, 3);
}

glm::vec3 Cams::aim(const Game& g, glm::vec3 goal) { return g.cams && g.ai && !none(g.cams->target_at) ? g.cams->target_at : goal; }

glm::vec3 Cams::steer(Game& g, glm::vec3 want, float dt) {
  glm::vec3 me = g.player.position;
  bool by_seat = none(seat) || flat(seat - me) <= reach;
  if (!g.ai) { // the monitor: its key goes down (each edge read every step)
    bool p[3];
    const char* acts[3] = {"monitor", "cam_prev", "cam_next"};
    for (int i = 0; i < 3; i++) {
      int k = g.key(acts[i]);
      bool d = g.keys && !g.typing && k > 0 && k < SDL_SCANCODE_COUNT && g.keys[k];
      p[i] = d && !was[i], was[i] = d;
    }
    int n = (int)bank.size();
    if (p[0] && n && (on >= 0 || by_seat)) flip(g, on >= 0 ? -1 : 0);
    else if (on >= 0 && (p[1] || p[2])) flip(g, (on + (p[2] ? 1 : n - 1)) % n);
  } else {
    if (!bank.empty() && !bank_done && by_seat) { // the auto-player sits and watches each camera, then puts the monitor down
      if (on < 0) flip(g, 0), watch = 0;
      else if ((watch += dt) >= look_s) {
        watch = 0;
        if (on + 1 < (int)bank.size()) flip(g, on + 1);
        else flip(g, -1), bank_done = true, g._linger = 0; // a fixed level never runs the linger down itself (game.cpp _notice)
      }
    }
    // its errand: the seat first, then the nearest zone whose camera it has not seen (one it cannot reach in 30 s is left)
    std::string best;
    glm::vec3 at(1e30f);
    if (!bank.empty() && !bank_done && !none(seat)) best = "the monitor", at = seat;
    else if (tour)
      for (auto& z : zones)
        if (!seen.count(z.view) && !skip.count(z.view) && flat(z.at - me) < flat(at - me)) best = z.view, at = z.at;
    if (best != target) target = best, target_t = 0;
    else if (!best.empty() && (target_t += dt) > 30.0f) skip.insert(best), target = "", at = glm::vec3(1e30f);
    target_at = at;
  }
  if (on >= 0) { // seated at the monitor: the body stays still
    if (g.ai) g._linger = std::max(g._linger, 0.05f); // standing still on purpose is not being stuck (game.cpp _bot)
    return glm::vec3(0);
  }
  if (showing().empty()) return want; // no fixed camera up yet: the game's own walk
  if (move == "tank") {
    float x = 0, z = 0;
    if (!g.ai && g.keys && !g.typing) {
      auto k = [&](int a, int b) { return (float)(g.keys[a] || g.keys[b]); };
      x = k(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - k(SDL_SCANCODE_A, SDL_SCANCODE_LEFT), z = k(SDL_SCANCODE_W, SDL_SCANCODE_UP) - k(SDL_SCANCODE_S, SDL_SCANCODE_DOWN);
      heading -= x * glm::radians(turn) * dt;
    } else if (g.ai && flat(want) > 0.05f) { // the auto-player turns to its way, and walks only once it faces it
      float d = angle_difference(heading, atan2f(want.x, want.z)), most = glm::radians(turn) * dt;
      heading += std::clamp(d, -most, most);
      z = fabsf(d) < glm::radians(30.0f) ? std::min(1.0f, flat(want)) : 0;
    }
    float go = z > 0 ? z : z * back;
    return {sinf(heading) * go, want.y, cosf(heading) * go};
  }
  if (g.ai) return want; // the auto-player walks in the world's ways already
  const View& v = views.at(showing());
  glm::vec3 d = (v.track ? me : v.look) - v.at, fwd = flat(d) > 1e-3f ? glm::normalize(glm::vec3(d.x, 0, d.z)) : glm::vec3(0, 0, -1);
  float x = 0, z = 0;
  if (g.keys && !g.typing) {
    auto k = [&](int a, int b) { return (float)(g.keys[a] || g.keys[b]); };
    x = k(SDL_SCANCODE_D, SDL_SCANCODE_RIGHT) - k(SDL_SCANCODE_A, SDL_SCANCODE_LEFT), z = k(SDL_SCANCODE_W, SDL_SCANCODE_UP) - k(SDL_SCANCODE_S, SDL_SCANCODE_DOWN);
  }
  if ((x == 0 && z == 0) || !hold) basis = fwd; // let go: the next press goes by the camera showing now
  glm::vec3 right(-basis.z, 0, basis.x);
  glm::vec3 w = right * x + basis * z;
  return {w.x, want.y, w.z};
}

void Cams::after(Game& g) {
  if (move == "tank" && !showing().empty()) g.body_yaw = heading; // backing up keeps the body's facing
}

std::string Cams::plan(const Game& g, const std::string& how) const {
  char t[200];
  if (on >= 0) {
    snprintf(t, sizeof t, "watch the security cameras: CAM %d/%d '%s' (%zu of %zu seen), then put the monitor down", on + 1, (int)bank.size(), bank[on].c_str(), flipped.size(), bank.size());
    return t;
  }
  std::string s = how;
  if (g.ai && target == "the monitor") snprintf(t, sizeof t, "walk to the monitor's seat, %d m away, and flip through its %d cameras", (int)flat(seat - g.player.position), (int)bank.size()), s = t;
  else if (g.ai && !target.empty()) {
    std::set<std::string> all;
    for (auto& z : zones) all.insert(z.view);
    snprintf(t, sizeof t, "walk into the camera zone '%s', %d m away (%zu of %zu cameras seen)", target.c_str(), (int)flat(target_at - g.player.position), seen.size(), all.size()), s = t;
  }
  if (!showing().empty())
    s += "; camera: fixed '" + showing() + "'" + (move == "tank" ? ", tank steering (turn, then walk)" : hold && !g.ai ? ", the keys keep the last camera's way until let go" : "");
  return s;
}

json cams_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("cams") || !rec["cams"].is_object() || !list.is_array() || rec.value("genre", "Walking sim") != "Walking sim") return list;
  const json& s = rec["cams"];
  bool cuts = s.contains("zones") ? s["zones"].size() >= 2 : !s.contains("views") && s.value("cut", true); // an auto grid has many
  if (cuts)
    list.push_back({{"id", "cams_views"}, {"name", "Every Angle"}, {"text", "Walk past three fixed cameras."}, {"at", "/ev/view"}, {"distinct", true},
                    {"n", std::min<size_t>(3, s.contains("zones") ? s["zones"].size() : 3)}, {"plan", "walk from room to room"}});
  if (s.contains("bank") && s["bank"].is_object())
    list.push_back({{"id", "cams_bank"}, {"name", "Night Watch"}, {"text", "Look through every security camera."}, {"at", "/ev/bank_cam"}, {"distinct", true},
                    {"n", std::max<size_t>(1, std::min<size_t>(3, s["bank"].contains("cams") ? s["bank"]["cams"].size() : 3))}, {"plan", "sit at the monitor and flip through the cameras"}});
  return list;
}
