// --sim checks for base fixed_and_bank_cameras (cams.h): time injected (fixed 1/60 s steps), nothing waits for real.
#include "cams.h"
#include "game.h"
#include "gl.h"
#include "triggers.h"
#include "gdmath.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image_write.h>
using json = nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
glm::mat4 camera(const Game& g);                                       // main.cpp
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static json box(glm::vec3 p, glm::vec3 s, const char* c = "#6e6670") { return {{"p", jv(p)}, {"s", jv(s)}, {"c", c}}; }
// The demo level: a corridor of three rooms going north (porch z 4..-4, hall -4..-14, vault -14..-24), each with its
// own fixed camera: the porch's looks north, the hall's looks back south from its away end, the vault's tracks the body.
static json demo(const json& tmpl, const json& cams, const json& extra = json::object()) {
  json items = {box({0, -0.25f, -10}, {10, 0.5f, 40}, "#5b6a58"), box({-4.5f, 1.5f, -10}, {0.5f, 3, 30}), box({4.5f, 1.5f, -10}, {0.5f, 3, 30}),
                box({0, 1.5f, 4.5f}, {9, 3, 0.5f}), box({0, 1.5f, -24.5f}, {9, 3, 0.5f}), box({-3, 0.5f, -9}, {1, 1, 1}, "#886644"), box({2.5f, 0.5f, -19}, {1, 1, 1}, "#446688")};
  json r = {{"title", "CAMS CHECK"}, {"prompt", "cams check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]},
            {"start", {0, 0.1, 2}}, {"items", items}, {"cams", cams}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static const json VIEWS = {{"porch", {{"at", {3.5, 4, 4}}, {"look", {0, 0.5, -3}}}}, {"hall", {{"at", {-3.5, 4, -13.5}}, {"look", {0, 0.5, -5}}}},
                           {"vault", {{"at", {3.8, 4.5, -23.8}}, {"track", true}}}, {"top", {{"at", {0, 10, -2}}, {"look", {0, 0, -2}}}}};
static const json ZONES = {{{"view", "porch"}, {"at", {0, 1.5, 0}}, {"size", {9, 4, 8}}}, {{"view", "hall"}, {"at", {0, 1.5, -9}}, {"size", {9, 4, 10}}},
                           {{"view", "vault"}, {"at", {0, 1.5, -19}}, {"size", {9, 4, 10}}}};
static json cams(const json& more = json::object()) {
  json c = {{"views", VIEWS}, {"zones", ZONES}};
  for (auto& [k, v] : more.items()) c[k] = v;
  return c;
}
static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
}
static void run(Game& g, int steps) { for (int i = 0; i < steps; i++) step(g, 1.0f / 60); }
static float flat(glm::vec3 v) { return glm::length(glm::vec2(v.x, v.z)); }
static bool at(const Game& g, const char* view) { return glm::distance(glm::vec3(camera(g)[3]), v3(VIEWS[view]["at"])) < 1e-3f; } // the picture is that camera's

void cams_checks(const json& tmpl) {
  GodotRng rng(41);
  uint8_t keys[512] = {};
  {
    Game g;
    play(g, rng, tmpl, false);
    check(!g.cams && g.fp == tmpl.value("fp", true), "cams: a record without \"cams\" has none (old records unchanged)");
    g.free_all();
  }
  { // zones cut the camera as the body walks; the walk keeps the old camera's way until the keys are let go
    Game g;
    play(g, rng, demo(tmpl, cams()), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "view") said.push_back(w); };
    g.keys = keys;
    run(g, 2);
    bool porch = at(g, "porch") && !g.fp, rule = false;
    for (auto& r : g.trig->rules) rule |= r.value("id", "") == "cam 2: hall" && r["do"][0]["view"] == "hall";
    keys[SDL_SCANCODE_W] = 1;
    int f = 0;
    for (; f < 300 && g.cams->view != "hall"; f++) step(g, 1.0f / 60);
    float z0 = g.player.position.z;
    bool hall = at(g, "hall");
    run(g, 30);
    float z1 = g.player.position.z;
    keys[SDL_SCANCODE_W] = 0, run(g, 20);
    float z2 = g.player.position.z;
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0;
    float z3 = g.player.position.z;
    check(porch && rule && hall && said.size() >= 2 && said[0] == "porch" && said[1] == "hall" && z1 < z0 - 1.0f && z3 > z2 + 1.0f,
          fmt("cams zones: the porch's camera first, each zone a trigger rule (%d); W walks north into the hall and the picture cuts to the hall's camera (%d); "
              "W still held keeps walking north (z %.2f -> %.2f); let go and pressed again, W walks away from the hall's camera, south (z %.2f -> %.2f)",
              (int)rule, (int)hall, z0, z1, z2, z3));
    g.free_all();
  }
  { // the hold rule against none: "hold": false turns the walk the moment the camera cuts
    Game g;
    play(g, rng, demo(tmpl, cams()), false);
    g.keys = keys;
    run(g, 2);
    keys[SDL_SCANCODE_W] = 1;
    g.cams->view = "porch";
    glm::vec3 a = g.cams->steer(g, glm::vec3(0), 1.0f / 60);
    g.cams->view = "hall";
    glm::vec3 b = g.cams->steer(g, glm::vec3(0), 1.0f / 60);
    g.cams->hold = false;
    glm::vec3 c = g.cams->steer(g, glm::vec3(0), 1.0f / 60);
    keys[SDL_SCANCODE_W] = 0;
    check(a.z < -0.5f && b.z < -0.5f && c.z > 0.5f, fmt("cams hold: W under the porch walks north (%.2f), the cut to the hall keeps north while held (%.2f); with \"hold\": false it turns south at once (%.2f)", a.z, b.z, c.z));
    g.free_all();
  }
  { // tank controls: A turns on the spot, W walks where the body faces, S backs up slower facing the same way
    Game g;
    play(g, rng, demo(tmpl, cams({{"move", "tank"}})), false);
    g.keys = keys;
    run(g, 2);
    float h0 = g.cams->heading;
    glm::vec3 p0 = g.player.position;
    keys[SDL_SCANCODE_A] = 1, run(g, 30), keys[SDL_SCANCODE_A] = 0;
    float turned = angle_difference(h0, g.cams->heading);
    glm::vec3 p1 = g.player.position;
    keys[SDL_SCANCODE_W] = 1, run(g, 40), keys[SDL_SCANCODE_W] = 0, run(g, 20);
    glm::vec3 p2 = g.player.position;
    keys[SDL_SCANCODE_S] = 1, run(g, 40), keys[SDL_SCANCODE_S] = 0, run(g, 20);
    glm::vec3 p3 = g.player.position, fwd(sinf(g.cams->heading), 0, cosf(g.cams->heading));
    float ahead = glm::dot(p2 - p1, fwd), backed = -glm::dot(p3 - p2, fwd);
    check(fabsf(turned - (float)PI / 2) < 0.05f && flat(p1 - p0) < 0.05f && ahead > 1.0f && backed > 0.4f * ahead && backed < 0.8f * ahead && fabsf(angle_difference(g.body_yaw, g.cams->heading)) < 0.01f,
          fmt("cams tank: A for 0.5 s turns 90 degrees (%.1f) on the spot (%.2f m); W walks %.2f m the way it faces; S backs %.2f m (0.6 x) still facing it", glm::degrees(turned), flat(p1 - p0), ahead, backed));
    g.free_all();
  }
  { // any trigger rule can cut ({"view": name}); a camera straight down and a tracking one are sound
    Game g;
    play(g, rng, demo(tmpl, cams(), {{"triggers", {{{"id", "look down"}, {"when", {{"timer", 0.5}}}, {"do", {{{"view", "top"}}}}}}}}), false);
    run(g, 40);
    glm::mat4 c = camera(g);
    bool down = g.cams->view == "top" && at(g, "top") && glm::vec3(c[2]).y > 0.999f && !std::isnan(c[0][0]);
    g.player.position = glm::vec3(1, 0.1f, -20), run(g, 2);
    glm::vec3 look = -glm::vec3(camera(g)[2]), to = glm::normalize(g.player.position + glm::vec3(0, 1, 0) - glm::vec3(camera(g)[3]));
    check(down && g.cams->view == "vault" && glm::dot(look, to) > 0.999f, fmt("cams: a timer rule's {\"view\": \"top\"} cuts to a camera looking straight down (%d); the vault's camera turns to keep the body in the middle (%.4f)", (int)down, glm::dot(look, to)));
    g.free_all();
  }
  { // the bank: M at the seat puts the monitor up (not away from it), [ and ] flip, the body stays, M puts it down
    Game g;
    play(g, rng, demo(tmpl, cams({{"bank", {{"cams", {"vault", "hall", "porch"}}, {"seat", {2, 0, 2}}}}})), false);
    std::vector<std::string> said;
    g.happened = [&](const std::string& e, const std::string& w) { if (e == "bank" || e == "bank_cam") said.push_back(e + " " + w); };
    g.keys = keys;
    auto tap = [&](int k) { keys[k] = 1, run(g, 2), keys[k] = 0, run(g, 2); };
    run(g, 2);
    tap((SDL_Scancode)Game::dkey("monitor"));
    bool away = g.cams->on < 0;
    g.player.position = glm::vec3(2, 0.1f, 2), run(g, 2);
    tap((SDL_Scancode)Game::dkey("monitor"));
    bool up = g.cams->on == 0 && at(g, "vault");
    tap((SDL_Scancode)Game::dkey("cam_next"));
    bool next = at(g, "hall");
    tap((SDL_Scancode)Game::dkey("cam_prev")), tap((SDL_Scancode)Game::dkey("cam_prev"));
    bool wrap = at(g, "porch");
    glm::vec3 p = g.player.position;
    keys[SDL_SCANCODE_W] = 1, run(g, 30), keys[SDL_SCANCODE_W] = 0;
    bool still = flat(g.player.position - p) < 0.05f;
    tap((SDL_Scancode)Game::dkey("monitor"));
    bool down = g.cams->on < 0 && at(g, "porch") && g.cams->view == "porch";
    std::vector<std::string> lines = g.key_lines();
    bool listed = std::find(lines.begin(), lines.end(), g.key_name("monitor") + ": MONITOR UP / DOWN") != lines.end();
    check(away && up && next && wrap && still && down && listed && said.size() == 6 && said[0] == "bank up" && said[1] == "bank_cam vault" && said[5] == "bank down",
          fmt("cams bank: Home 2 m from the seat does nothing (%d); at the seat the monitor shows the vault (%d), PageDown the hall (%d), PageUp twice wraps to the porch (%d); W does not walk meanwhile (%d); Home puts it down (%d); "
              "the controls page lists Home (%d); %zu events",
              (int)away, (int)up, (int)next, (int)wrap, (int)still, (int)down, (int)listed, said.size()));
    g.free_all();
  }
  { // a live rebuild keeps the camera showing
    Game g;
    play(g, rng, demo(tmpl, cams()), false);
    g.player.position = glm::vec3(0, 0.1f, -9), run(g, 2);
    json kept = g.save();
    g.cams->view = "porch";
    g.load(kept);
    check(g.cams->view == "hall" && at(g, "hall"), "cams: a live rebuild keeps the hall's camera");
    g.free_all();
  }
  { // the auto-player: sits at the monitor and flips every camera, then walks through the three zones to the goal, saying so
    Game g;
    play(g, rng, demo(tmpl, cams({{"bank", {{"cams", {"porch", "hall", "vault"}}, {"seat", {2.5, 0, 0}}}}}), {{"goal", {0, 0, -21}}}), true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    Watch w;
    bool sat = false, watched = false, zone = false, fixed = false;
    std::set<std::string> cut;
    auto inner = g.happened.sink;
    g.happened.sink = [&](const std::string& e, const std::string& v) { if (e == "view") cut.insert(v); if (inner) inner(e, v); };
    int f = 0;
    for (; f < 60 * 90 && g.wins == 0; f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      w.frame(g, 1.0 / 60, false, false);
      sat |= w.line.find("walk to the monitor's seat") != std::string::npos, watched |= w.line.find("watch the security cameras: CAM 3/3") != std::string::npos;
      zone |= w.line.find("walk into the camera zone 'vault'") != std::string::npos, fixed |= w.line.find("camera: fixed 'hall'") != std::string::npos;
    }
    auto has = [&](const char* id) { return std::any_of(earned.begin(), earned.end(), [&](const json& e) { return e["id"] == id; }); };
    check(g.wins >= 1 && g.cams->bank_done && g.cams->flipped.size() == 3 && cut.size() == 3 && has("cams_views") && has("cams_bank") && sat && watched && zone && fixed,
          fmt("cams auto-player: walks to the seat (%d), watches the 3 cameras (%d), walks through %zu camera zones (%d %d) to the goal in %.0f s and earns \"Every Angle\" and \"Night Watch\" (%d %d); the plan line says each",
              (int)sat, (int)watched, cut.size(), (int)zone, (int)fixed, f / 60.0f, (int)has("cams_views"), (int)has("cams_bank")));
    g.free_all();
  }
  { // the auto-player with tank controls turns, then walks, to the goal
    Game g;
    play(g, rng, demo(tmpl, cams({{"move", "tank"}}), {{"goal", {0, 0, -21}}}), true);
    Watch w;
    bool said = false;
    int f = 0;
    for (; f < 60 * 60 && g.wins == 0; f++) step(g, 1.0f / 60), w.frame(g, 1.0 / 60, false, false), said |= w.line.find("tank steering") != std::string::npos;
    check(g.wins >= 1 && said, fmt("cams tank: the auto-player turns and walks to the goal through the zones in %.1f s; the plan line says tank steering", f / 60.0f));
    g.free_all();
  }
  { // no views: a corner camera per cell of the endless world; the auto-player walks 30 s and the picture cuts as it goes
    Game g;
    json rec = tmpl;
    rec["cams"] = json::object();
    play(g, rng, rec, true);
    int cuts = 0, frames = 0, own = 0;
    auto inner = g.happened.sink;
    g.happened.sink = [&](const std::string& e, const std::string& v) { cuts += e == "view"; if (inner) inner(e, v); };
    glm::vec3 from = g.player.position;
    for (int f = 0; f < 60 * 30; f++) {
      step(g, 1.0f / 60);
      if (g.state != "play" || f < 2) continue;
      frames++, own += !g.cams->showing().empty() && glm::distance(glm::vec3(camera(g)[3]), g.cams->views[g.cams->showing()].at) < 1e-3f;
    }
    size_t n = g.cams->views.size();
    check(n > 4 && n <= 64 && g.cams->zones.size() == n && cuts >= 2 && own == frames && frames > 1500 && flat(g.player.position - from) > 10,
          fmt("cams grid: %zu corner cameras made over the endless world; 30 s of the auto-player (%.0f m) cut %d times, a fixed camera on every frame (%d of %d)", n, flat(g.player.position - from), cuts, own, frames));
    g.free_all();
  }
}

// --sim cams_pic <dir>: hall.png (the hall's fixed camera looking back at the body), vault.png (the tracking corner
// camera), bank.png (the monitor up on the porch camera, the feed look over it).
int cams_pic(const json& tmpl, const std::string& dir) {
  GodotRng rng(5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](Game& g, const std::string& name) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
    printf("%s/%s\n", dir.c_str(), name.c_str());
  };
  for (auto [name, p] : {std::pair{"hall.png", glm::vec3(0.5f, 0.1f, -8)}, std::pair{"vault.png", glm::vec3(-1, 0.1f, -18)}, std::pair{"bank.png", glm::vec3(2, 0.1f, 2)}}) {
    Game g;
    play(g, rng, demo(tmpl, cams({{"bank", {{"cams", {"hall", "porch"}}, {"seat", {2, 0, 2}}}}})), false);
    g.player.position = p, run(g, 30);
    if (std::string(name) == "bank.png") g.cams->flip(g, 1);
    shoot(g, name);
    g.free_all();
  }
  return 0;
}
