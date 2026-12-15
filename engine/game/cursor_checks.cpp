// --sim checks for base cursor_world_picking (cursor.h), on demo records made here (never the real library), and the
// --sim cursor_pic shot. Time is injected: every step is 1/60 s, nothing waits on the clock.
#include "cursor.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "gl.h"
#include "ps1.h"
#include <SDL3/SDL_scancode.h>
#include <chrono>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
glm::mat4 camera(const Game& g);                                        // main.cpp

static const float DT = 1.0f / 60;

// A fixed level: a 40 m floor (top at y 0), a wall east of the start, a crate and a barrel, three grazing creatures.
static json demo(const json& mover, const json& cursor, const json& more = json::object()) {
  json r = {{"title", "CURSOR CHECK"}, {"prompt", "cursor check"}, {"genre", "Walking sim"}, {"mover", mover}, {"start", {0, 0.1, 0}},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}, {{"p", {6, 1, 0}}, {"s", {1, 2, 8}}, {"c", "#888888"}},
                       {{"glb", "res://assets/level/crate/crate.glb"}, {"p", {-4, 0, -3}}}, {{"glb", "res://assets/level/barrel/barrel.glb"}, {"p", {-6, 0, 2}}}}},
            {"combat", {{"health", 20}, {"place", {{{"kind", "boar"}, {"at", {3, 0.1, -4}}}, {{"kind", "boar"}, {"at", {1, 0.1, -6}}}, {{"kind", "goat"}, {"at", {-1, 0.1, -4}}}}}}},
            {"cursor", cursor}};
  for (auto& [k, v] : more.items()) r[k] = v;
  return r;
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 600 && g.state != "play"; f++) step(g, DT);
}

static void click(Game& g, glm::vec2 at, uint32_t bit = 1) { // a press and a release, a step each
  Cursor::input(g, at, bit, 0, 276, 191), step(g, DT);
  Cursor::input(g, at, 0, 0, 276, 191), step(g, DT);
}

void cursor_checks(const json& tmpl) {
  GodotRng rng(13);
  const json& mover = tmpl["mover"];
  { // no "cursor": nothing changes
    Game g;
    play(g, rng, {{"title", "PLAIN"}, {"genre", "Walking sim"}, {"items", json::array()}, {"start", {0, 0, 0}}, {"mover", mover}, {"cam", tmpl["cam"]}}, false);
    check(!g.cursor && g.fp && glm::distance(glm::vec3(camera(g)[3]), g.player.position + glm::vec3(0, Game::EYE, 0)) < 0.01f, "cursor: a walking sim without \"cursor\" keeps its first-person camera (old records unchanged)");
    g.free_all();
  }
  { // the camera from the record: straight down, and angled
    Game g, h;
    play(g, rng, demo(mover, {{"camera", {{"pitch", 90}, {"dist", 20}}}}), false);
    play(h, rng, demo(mover, {{"camera", {{"pitch", 45}, {"yaw", 0}, {"dist", 10}}}}), false);
    glm::vec3 a(camera(g)[3]), b(camera(h)[3]), fa = g.cursor->focus, fb = h.cursor->focus;
    glm::vec3 look = -glm::vec3(camera(g)[2]);
    check(!g.fp && look.y < -0.999f && fabsf(a.y - fa.y - 20) < 0.01f && glm::distance(b, fb + glm::vec3(0, 7.071f, 7.071f)) < 0.01f,
          fmt("cursor: the camera from the record: pitch 90 looks straight down from 20 m (look y %.4f), pitch 45 sits 10 m back and up (%.2f, %.2f, %.2f); no mouse look", look.y, b.x, b.y, b.z));
    g.free_all(), h.free_all();
  }
  Game g; // the main demo: angled camera, 2 m grid cells, the human's mouse
  play(g, rng, demo(mover, {{"camera", {{"pitch", 55}, {"dist", 18}, {"pan", 12}, {"bounds", {{-15, -15}, {15, 15}}}}}, {"grid", 2}}), false);
  CursorState& s = *g.cursor;
  uint8_t keys[512] = {};
  g.keys = keys;
  {
    glm::vec3 f0 = s.focus, p0 = g.player.position;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 30; f++) Cursor::input(g, {138, 95}, 0, DT, 276, 191), step(g, DT); // half a second
    keys[SDL_SCANCODE_W] = 0;
    float went = f0.z - s.focus.z;
    glm::vec3 f1 = s.focus;
    for (int f = 0; f < 30; f++) Cursor::input(g, {1, 95}, 0, DT, 276, 191); // the pointer at the left edge
    bool edge = s.focus.x < f1.x - 5.5f && fabsf(s.focus.z - f1.z) < 0.01f;
    float d0 = s.dist;
    Cursor::wheel(g, 1);
    bool in = fabsf(s.dist - d0 / 1.15f) < 0.01f;
    for (int i = 0; i < 40; i++) Cursor::wheel(g, -1);
    bool out = s.dist == s.zmax;
    for (int i = 0; i < 40; i++) Cursor::wheel(g, 1);
    out = out && s.dist == s.zmin;
    float y0 = s.yaw;
    keys[(SDL_Scancode)Game::dkey("turn_left")] = 1; // the key table's turn_left
    for (int f = 0; f < 60; f++) Cursor::input(g, {138, 95}, 0, DT, 276, 191);
    keys[(SDL_Scancode)Game::dkey("turn_left")] = 0;
    float turned = glm::degrees(s.yaw - y0);
    s.yaw = 0, s.dist = 18;
    keys[SDL_SCANCODE_A] = 1;
    for (int f = 0; f < 600; f++) Cursor::input(g, {138, 95}, 0, DT, 276, 191);
    keys[SDL_SCANCODE_A] = 0;
    bool bound = fabsf(s.focus.x + 15) < 0.01f;
    check(fabsf(went - 6) < 0.05f && edge && in && out && fabsf(turned - 90) < 0.5f && bound && glm::distance(g.player.position, p0) < 0.05f,
          fmt("cursor: W pans the view 6 m forward in 0.5 s (%.2f), the pointer at the picture's edge pans, the wheel zooms (x 1.15, held at %.0f..%.0f m), Q turns 90 degrees a second (%.1f), the record's bounds hold the view (x %.2f); the body never moves [edge %d in %d out %d moved %.3f]",
              went, s.zmin, s.zmax, turned, s.focus.x, (int)edge, (int)in, (int)out, glm::distance(g.player.position, p0)));
    s.focus = glm::vec3(0.5f, 0, -3), s.dist = 18, s.yaw = 0;
  }
  {
    Pick p = Cursor::pick(g, {138, 95.5f});
    glm::vec3 want = s.focus; // the middle of the picture looks at the focus
    check(p.kind == "ground" && glm::distance(p.point, want) < 0.05f && p.cell == glm::ivec2(0, -2),
          fmt("cursor: the middle pixel picks the ground point under it (%.2f, %.2f, %.2f) and its 2 m grid cell (%d, %d)", p.point.x, p.point.y, p.point.z, p.cell.x, p.cell.y));
    Pick c = Cursor::pick(g, Cursor::screen(g, glm::vec3(-4, 0.35f, -3)));
    check(c.kind == "thing" && c.name == "crate" && c.chunk.first == INT_MIN && glm::distance(Cursor::at(g, c), glm::vec3(-4, 0, -3)) < 0.01f, fmt("cursor: a placed model is picked as a thing (%s \"%s\")", c.kind.c_str(), c.name.c_str()));
    MobP boar = g.arena->mobs.live[0];
    Pick m = Cursor::pick(g, Cursor::screen(g, boar->p + glm::vec3(0, 0.4f, 0)));
    check(m.kind == "creature" && m.mob == boar, fmt("cursor: a creature is picked by its box (%s %s)", m.kind.c_str(), m.name.c_str()));
    Cursor::input(g, Cursor::screen(g, boar->p + glm::vec3(0, 0.4f, 0)), 0, 0, 276, 191), step(g, DT);
    bool hover = Cursor::under(g).mob == boar;
    click(g, Cursor::screen(g, boar->p + glm::vec3(0, 0.4f, 0)));
    bool one = Cursor::selected(g).size() == 1 && Cursor::selected(g)[0].mob == boar;
    click(g, Cursor::screen(g, glm::vec3(-2, 0, 3)));
    check(hover && one && Cursor::selected(g).empty(), "cursor: the pointer over a creature hovers it; a click selects it; a click on bare ground clears the selection");
  }
  {
    Cursor::input(g, {3, 3}, 1, 0, 276, 191), step(g, DT);
    Cursor::input(g, {140, 90}, 1, 0, 276, 191), step(g, DT);
    bool drag = s.dragging;
    Cursor::input(g, {272, 187}, 0, 0, 276, 191), step(g, DT);
    int creatures = 0, things = 0;
    for (auto& p : Cursor::selected(g)) creatures += p.kind == "creature", things += p.kind == "thing";
    glm::vec3 a, b;
    bool boxed = Cursor::boxed(g, a, b) && b.x > a.x && b.z > a.z;
    check(drag && creatures == 3 && things == 0 && boxed, fmt("cursor: a box-drag over the view selects every creature in it (%d) and no things (the record's \"select\" says creatures); its ground corners are kept", creatures));
    std::vector<std::string> said;
    auto was = g.happened;
    g.happened = [&](const std::string& e, const std::string& w) { said.push_back(e + ":" + w); };
    glm::vec3 spot(2, 0, -1);
    click(g, Cursor::screen(g, spot), 4);
    std::vector<Order> o = Cursor::orders(g);
    bool drained = Cursor::orders(g).empty();
    g.happened = was;
    check(o.size() == 1 && glm::distance(o[0].point, spot) < 0.1f && o[0].group.size() == 3 && o[0].target.kind.empty() && drained && std::count(said.begin(), said.end(), "order:ground") == 1,
          fmt("cursor: a right-click gives an order at the ground point (%.2f, %.2f) with the 3 selected; Cursor::orders hands it over once; the stream hears \"order\"", o.empty() ? 0.0f : o[0].point.x, o.empty() ? 0.0f : o[0].point.z));
    glm::vec3 p0 = g.player.position;
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_D] = 1;
    for (int f = 0; f < 60; f++) Cursor::input(g, {138, 95}, 0, DT, 276, 191), step(g, DT);
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_D] = 0;
    check(glm::distance(g.player.position, p0) < 0.05f && !s.avatar, "cursor: no avatar under the keys (W and D held a second move only the view); no body is drawn");
    g.arena->mobs.hurt(g.arena->mobs.live[0], 999, g.player.position);
    for (int f = 0; f < 90; f++) step(g, DT);
    check(Cursor::selected(g).size() == 2, fmt("cursor: a creature that dies drops out of the selection (%zu left)", Cursor::selected(g).size()));
  }
  { // what one pick costs, the worst case of a frame (every step picks once under the pointer)
    double worst = 0;
    for (int i = 0; i < 200; i++) {
      auto t0 = std::chrono::steady_clock::now();
      Cursor::pick(g, {(float)(i * 37 % 276), (float)(i * 53 % 191)});
      worst = std::max(worst, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    check(worst < 2.0, fmt("cursor: one pick in the demo level takes at most %.3f ms", worst));
  }
  g.free_all();
  { // click-to-move: the left button walks the avatar round the wall to the spot; the keys do nothing
    Game m;
    play(m, rng, demo(mover, {{"move", "left"}, {"camera", {{"pitch", 60}, {"dist", 22}}}}), false);
    m.keys = keys;
    glm::vec3 p0 = m.player.position;
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 30; f++) Cursor::input(m, {138, 95}, 0, DT, 276, 191), step(m, DT);
    keys[SDL_SCANCODE_W] = 0;
    bool still = glm::distance(m.player.position, p0) < 0.05f;
    glm::vec3 to(9, 0, 1);
    bool front;
    glm::vec2 px = Cursor::screen(m, to, &front);
    click(m, px);
    bool inside = false;
    int f = 0;
    for (; f < 60 * 15 && glm::length(glm::vec2(m.player.position.x - to.x, m.player.position.z - to.z)) > 0.4f; f++)
      step(m, DT), inside |= fabsf(m.player.position.x - 6) < 0.5f && fabsf(m.player.position.z) < 4.0f;
    check(still && front && m.cursor->avatar && f < 60 * 15 && !inside,
          fmt("cursor: click-to-move: the keys do not walk the avatar; a left click on the far side of the wall walks it round the wall there in %.1f s (at %.2f, %.2f)", f / 60.0f, m.player.position.x, m.player.position.z));
    m.free_all();
  }
  { // the auto-player through the cursor: drags boxes round the creatures, orders them, earns the record's achievement
    Game a;
    json ach = json::array({{{"id", "orders"}, {"name", "Field Marshal"}, {"at", "/ev/order"}, {"n", 3}, {"plan", "select creatures and order them about"}}});
    play(a, rng, demo(mover, json::object(), {{"achievements", ach}}), true);
    json earned = json::array();
    double t = 0;
    sim_achievements(a, earned, t);
    std::set<std::string> plans;
    int f = 0, picked = 0;
    auto was = a.happened.sink; // the listeners (achievements) run before the sink already
    a.happened = [&](const std::string& e, const std::string& w) { if (was) was(e, w); picked += e == "select"; };
    for (; f < 60 * 60 && earned.empty(); f++, t = f / 60.0) {
      step(a, DT);
      if (f % 5 == 0) plans.insert(a.plan());
    }
    bool told = std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("Goal: Field Marshal") == 0; }) &&
                std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("drag a box round the") != std::string::npos; }) &&
                std::any_of(plans.begin(), plans.end(), [](const std::string& p) { return p.find("right-click the ground to order the") != std::string::npos; });
    check(!earned.empty() && a.cursor->given >= 3 && picked >= 3 && told,
          fmt("cursor: the auto-player plays by the cursor: drags a box round each creature, right-clicks an order; earns \"Field Marshal\" (/ev/order 3) in %.1f s (%d selected, %d orders) and says so (%zu lines, e.g. %s)", f / 60.0f, picked, a.cursor->given, plans.size(), plans.empty() ? "" : plans.begin()->c_str()));
    a.free_all();
  }
  { // the auto-player with click-to-move: clicks toward the goal behind the wall until it is there
    Game b;
    play(b, rng, demo(mover, {{"move", "left"}}, {{"goal", {10, 0, 0}}}), true);
    std::string plan;
    int f = 0;
    for (; f < 60 * 40 && b.wins < 1; f++) {
      step(b, DT);
      if (f == 120) plan = b.plan();
    }
    check(b.wins >= 1 && b.stuck_waits == 0 && plan.find("click the ground toward the goal") != std::string::npos,
          fmt("cursor: the auto-player clicks the ground toward the goal and the avatar walks round the wall to it in %.1f s (%s)", f / 60.0f, plan.c_str()));
    b.free_all();
  }
  { // the endless world: the ground sheet is picked where the ray meets it
    Game e;
    json rec = tmpl;
    rec["cursor"] = {{"camera", {{"pitch", 40}, {"dist", 30}}}};
    play(e, rng, rec, false);
    int ok = 0, n = 0;
    double worst = 0;
    for (int i = 0; i < 60; i++) {
      // Sample the same camera rays at any pixel resolution.
      glm::vec2 px((10 + i * 41 % 256) * e.cursor->w / 276.f,
                   (60 + i * 29 % 120) * e.cursor->h / 191.f);
      auto t0 = std::chrono::steady_clock::now();
      Pick p = Cursor::pick(e, px);
      worst = std::max(worst, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
      if (p.kind == "ground") n++, ok += fabsf(p.point.y - (float)e.gen.height(p.point.x, p.point.z)) < 0.1f;
    }
    check(e.cursor && n >= 30 && ok == n && worst < 4.0, fmt("cursor: in the endless world the ground sheet is picked where the ray meets it (%d of %d ground picks within 10 cm; worst pick %.3f ms)", ok, n, worst));
    e.free_all();
  }
}

int cursor_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl["mover"], {{"camera", {{"pitch", 55}, {"dist", 16}}}, {"grid", 2}}), false);
  CursorState& s = *g.cursor;
  s.focus = glm::vec3(-1, 0, -3);
  for (int f = 0; f < 20; f++) step(g, DT);
  Cursor::input(g, {120, 20}, 1, 0, 276, 191), step(g, DT); // a box round the creatures, an order, then a box being dragged onto the crate
  Cursor::input(g, {250, 120}, 0, 0, 276, 191), step(g, DT);
  click(g, Cursor::screen(g, glm::vec3(3, 0, 1)), 4);
  for (int f = 0; f < 15; f++) step(g, DT);
  Cursor::input(g, {20, 150}, 1, 0, 276, 191), step(g, DT);
  Cursor::input(g, Cursor::screen(g, glm::vec3(-4, 0.4f, -3)), 1, 0, 276, 191), step(g, DT);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  tv_frame(g, t, px);
  for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
  stbi_flip_vertically_on_write(1);
  stbi_write_png(out.c_str(), 276, 191, 4, px.data(), 276 * 4);
  printf("%s: %zu selected, hover %s %s, dragging %d\n", out.c_str(), s.sel.size(), s.hover.kind.c_str(), s.hover.name.c_str(), (int)s.dragging);
  g.free_all();
  return 0;
}
