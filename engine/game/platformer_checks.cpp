// --sim checks for base platformer_movement (platformer.h): scripted keys on small fixed levels (time injected), then
// the auto-player earning every move's achievement on a demo level and climbing to its goal. Nothing written to the
// real library (the demo lives in the scratch library's achievements file only, removed after).
#include "platformer.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "library.h"
#include "pieces.h"
#include <SDL3/SDL_scancode.h>
#include <cstring>
#include <filesystem>
#include <set>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json jv(glm::vec3 v) { return {v.x, v.y, v.z}; }
static json box(glm::vec3 p, glm::vec3 s) { return {{"p", jv(p)}, {"s", jv(s)}, {"c", "#7a7068"}}; }
static float hs(const Game& g) { return glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)); }

void platformer_checks(const json& tmpl) {
  const json mover = tmpl["mover"];
  json all = {{"height", 1.6}, {"jumps", 2}, {"chain", true}, {"wall_jump", true}, {"wall_slide", 2.5}, {"ledge", true}, {"dash", true},
              {"pound", true}, {"stomp", true}, {"crouch", true}, {"slide", true}};
  auto level = [&](json items, json plat, json more = json::object()) {
    json it = json::array({box({0, -0.25f, 0}, {60, 0.5f, 60})});
    for (auto& i : items) it.push_back(i);
    json r = {{"prompt", "platformer check"}, {"title", "PLATFORMER CHECK"}, {"genre", "Walking sim"}, {"items", it}, {"start", {0, 0.1, 0}},
              {"goal", {0, 0, -1000}}, {"mover", mover}, {"cam", tmpl["cam"]}, {"platformer", plat}};
    for (auto& [k, v] : more.items()) r[k] = v;
    return r;
  };
  static uint8_t keys[512];
  GodotRng rng(11);
  std::vector<std::string> said;
  auto open = [&](Game& g, const json& rec, bool ai = false) {
    quiet(g, rng);
    said.clear();
    g.happened = [&](const std::string& e, const std::string&) { said.push_back(e); };
    g.ready(), g.ai = ai;
    if (ai) Ach::on(g);
    g.load_record(Game::prepare(rec));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
    if (!ai) g.menu_choose(0), step(g, DT);
    memset(keys, 0, sizeof keys), g.keys = keys, g.yaw = 0, g.pitch = 0; // yaw 0: W walks to -z, D to +x
  };
  auto n_of = [&](const char* e) { return (int)std::count(said.begin(), said.end(), std::string(e)); };
  auto run = [&](Game& g, int frames, const std::function<void(int)>& each = nullptr) { for (int f = 0; f < frames; f++) { if (each) each(f); step(g, DT); } };
  auto peak_of = [&](Game& g, int hold_frames) { // Space held for hold_frames from standing; the highest the feet go
    float top = g.player.position.y;
    run(g, 150, [&](int f) { keys[SDL_SCANCODE_SPACE] = f < hold_frames; top = std::max(top, g.player.position.y); });
    keys[SDL_SCANCODE_SPACE] = 0;
    return top;
  };

  {
    json rec = level(json::array(), {{"height", 1}, {"jumps", 1}}, {{"air_jump", {{"count", 2}, {"height", 0.5}}}});
    auto pl = Plat::make(rec);
    check(pl && pl->num("jumps") == 3 && fabsf(pl->reach() - 2.0f) < 0.01f,
          "air_jump: the platform mover uses the shared count and absolute launch height");
    rec["air_jump"] = false;
    pl = Plat::make(rec);
    check(pl && pl->num("jumps") == 1, "air_jump: false disables extra jumps");
  }
  { // off: no library game has "platformer", and a record without it keeps the old mover
    Json lib = Lib::read(Lib::PROMPTS, Json::object());
    int with = 0, n = 0;
    for (auto& [k, r] : lib["game"].items()) n++, with += Plat::make(json::parse(r.dump())) != nullptr;
    json old = level(json::array(), json::object());
    old.erase("platformer");
    Game g;
    open(g, old);
    check(with == 0 && n > 0 && !g.plat, fmt("platformer: off without \"platformer\" (none of the %d library games has it; the old mover runs)", n));
    g.free_all();
  }
  {
    Game g;
    auto rec = level(json::array(), all, {{"air_control", false}});
    open(g, rec);
    const auto steer = [&](json control) {
      g.rec["air_control"] = std::move(control);
      g.player.position = {0, 4, 0}, g.player.velocity = {0, 0, 0}, g.player.on_floor = false;
      keys[SDL_SCANCODE_D] = 1;
      run(g, 3);
      keys[SDL_SCANCODE_D] = 0;
      return hs(g);
    };
    const float disabled = steer(false);
    const float enabled = steer({{"accel", 12}});
    check(disabled < 0.001f && enabled > 0.5f, "platformer: the shared air control setting changes airborne steering");
    g.free_all();
  }
  { // ground: speed builds with the fade, never over the top; friction stops it; Shift runs
    Game g;
    open(g, level(json::array(), all));
    float first = 0, most = 0, reach = -1;
    keys[SDL_SCANCODE_W] = 1;
    run(g, 120, [&](int f) { if (f == 1) first = hs(g); most = std::max(most, hs(g)); if (reach < 0 && hs(g) >= 3.99f) reach = f * DT; });
    keys[SDL_SCANCODE_W] = 0;
    int stop = -1;
    run(g, 60, [&](int f) { if (stop < 0 && hs(g) < 0.01f) stop = f; });
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 1;
    float ran = 0;
    run(g, 90, [&](int) { ran = std::max(ran, hs(g)); });
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 0;
    check(first > 0.3f && first < 2 && reach > 0.1f && reach < 1 && most <= 4.001f && stop > 0 && stop < 20 && fabsf(ran - 6.4f) < 0.05f,
          fmt("platformer: speed builds (%.2f m/s after a step, 4 m/s at %.2f s, never over: %.2f), friction stops it in %d steps, Shift runs at %.2f m/s", first, reach, most, stop, ran));
    g.free_all();
  }
  { // variable jump height: held is the record's height, a tap far lower
    Game g;
    open(g, level(json::array(), all));
    run(g, 10);
    float hold = peak_of(g, 60) - 0.0f, tap = peak_of(g, 1);
    check(fabsf(hold - 1.6f) < 0.08f && tap < hold * 0.45f && tap > 0.1f, fmt("platformer: a held jump rises %.2f m (height 1.6), a tapped one %.2f m", hold, tap));
    g.free_all();
  }
  { // coyote time and jump buffering
    json ledge = json::array({box({0, 0.5f, -5}, {4, 1, 10})}); // walk off its +z edge
    auto off = [&](int late) {
      Game g;
      json one = all;
      one["jumps"] = 1; // no jump in the air to mistake for a late one
      open(g, level(ledge, one));
      g.player.position = {0, 1.1f, -1}, run(g, 5);
      keys[SDL_SCANCODE_S] = 1;
      int left = -1;
      float up = -99;
      run(g, 60, [&](int f) {
        if (left < 0 && !g.player.on_floor) left = f;
        keys[SDL_SCANCODE_SPACE] = left >= 0 && f == left + late;
        if (left >= 0 && f == left + late + 1) up = g.player.velocity.y;
      });
      keys[SDL_SCANCODE_S] = keys[SDL_SCANCODE_SPACE] = 0;
      g.free_all();
      return up;
    };
    float in_time = off(3), late = off(10);
    int land_at = -1; // the step a full jump (Space held 25 steps) lands on
    auto land = [&](int early) { // that jump again, Space pressed `early` steps before it lands and held
      Game g;
      open(g, level(json::array(), all));
      run(g, 5);
      bool again = false;
      run(g, 140, [&](int f) {
        keys[SDL_SCANCODE_SPACE] = f < 25 || (early >= 0 && f >= land_at - early);
        if (early < 0 && land_at < 0 && f > 3 && g.player.on_floor) land_at = f;
        if (early >= 0 && f > land_at && f < land_at + 6 && g.player.velocity.y > 2) again = true;
      });
      keys[SDL_SCANCODE_SPACE] = 0;
      g.free_all();
      return again;
    };
    land(-1);
    bool buffered = land(5), too_early = land(15);
    check(in_time > 2 && late < 0 && land_at > 30 && buffered && !too_early,
          fmt("platformer: jump 0.05 s after walking off a ledge still jumps (%.1f m/s up), 0.17 s does not (%.1f); a press 0.08 s before landing jumps on landing (%d), 0.25 s before does not (%d)", in_time, late, buffered, too_early));
  }
  {
    for (bool buffered : {false, true}) {
      Game g;
      const json config = buffered ? json(0.12) : json(false);
      open(g, level(json::array(), {{"jumps", 1}}, {{"jump_buffer", config}}));
      g.player.position.y = 0.18f;
      g.player.velocity = {0, -5, 0};
      g.player.on_floor = false;
      g.plat->coyote = 0;
      keys[SDL_SCANCODE_SPACE] = 1;
      run(g, 4);
      const bool early_jump = g.player.velocity.y > 1;
      keys[SDL_SCANCODE_SPACE] = 0;
      run(g, 1);
      keys[SDL_SCANCODE_SPACE] = 1;
      run(g, 1);
      check(early_jump == buffered && (buffered || g.player.velocity.y > 1),
            buffered ? "jump buffer: a pre-landing press is queued" : "jump buffer: off removes the queue and an immediate jump still works");
      g.free_all();
    }
  }
  { // double jump, and none with "jumps": 1
    auto twice = [&](json plat) {
      Game g;
      open(g, level(json::array(), plat));
      run(g, 5);
      float top = 0;
      int phase = 0;
      run(g, 150, [&](int) {
        float vy = g.player.velocity.y;
        if (phase == 0) keys[SDL_SCANCODE_SPACE] = 1, phase = 1;
        else if (phase == 1 && vy <= 0 && !g.player.on_floor) keys[SDL_SCANCODE_SPACE] = 0, phase = 2;
        else if (phase == 2) keys[SDL_SCANCODE_SPACE] = 1, phase = 3;
        top = std::max(top, g.player.position.y);
      });
      keys[SDL_SCANCODE_SPACE] = 0;
      int n = n_of("double_jump");
      g.free_all();
      return std::make_pair(top, n);
    };
    json one = all;
    one["jumps"] = 1;
    auto [two, n2] = twice(all);
    auto [single, n1] = twice(one);
    check(two > 1.6f + 1.0f && n2 == 1 && fabsf(single - 1.6f) < 0.1f && n1 == 0, fmt("platformer: \"jumps\": 2 jumps again at the top (%.2f m high), \"jumps\": 1 does not (%.2f m)", two, single));
  }
  { // chain: three jumps in a row at a run go higher each time
    Game g;
    open(g, level(json::array(), all));
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 1;
    run(g, 40);
    std::vector<float> peaks;
    float top = 0, base = g.player.position.y;
    bool up = false;
    run(g, 400, [&](int) {
      if (peaks.size() >= 3) return void(keys[SDL_SCANCODE_SPACE] = 0);
      if (g.player.on_floor && !up) keys[SDL_SCANCODE_SPACE] = 1, up = true, top = 0;
      else if (up && g.player.velocity.y <= 0 && !g.player.on_floor) keys[SDL_SCANCODE_SPACE] = 0;
      if (up) top = std::max(top, g.player.position.y - base);
      if (up && g.player.on_floor && g.player.velocity.y <= 0 && top > 0.2f) peaks.push_back(top), up = false;
    });
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = keys[SDL_SCANCODE_SPACE] = 0;
    check(peaks.size() == 3 && peaks[1] > peaks[0] + 0.3f && peaks[2] > peaks[1] + 0.5f && n_of("triple_jump") == 1,
          fmt("platformer: \"chain\": jumps at a run straight after landing go higher (%.2f, %.2f, %.2f m), the third is a triple jump", peaks.size() > 0 ? peaks[0] : 0.f, peaks.size() > 1 ? peaks[1] : 0.f, peaks.size() > 2 ? peaks[2] : 0.f));
    g.free_all();
  }
  json wall = json::array({box({0, 3, -3}, {6, 6, 1})}); // its face at z = -2.5
  auto wall_run = [&](json rec, float& slide, float& out, float& x_moved, float descent = -2.4f) { // jump at the wall holding W (and D), then jump off it
    Game g;
    open(g, rec);
    keys[SDL_SCANCODE_W] = 1, keys[SDL_SCANCODE_D] = rec["mover"].value("lock", "") != ""; // D only where the plane pins x (else it slides off the wall end)
    run(g, 50); // against the wall
    slide = 0, out = 0, x_moved = 0;
    int phase = 0;
    run(g, 120, [&](int) {
      x_moved = std::max(x_moved, fabsf(g.player.position.x));
      if (phase == 0) keys[SDL_SCANCODE_SPACE] = 1, phase = 1;
      else if (phase == 1 && g.player.velocity.y < -1.0f && g.plat->wall_t > 0) { slide = std::min(slide, g.player.velocity.y); keys[SDL_SCANCODE_SPACE] = 0; if (g.player.velocity.y < descent) phase = 2; }
      else if (phase == 2) keys[SDL_SCANCODE_SPACE] = 1, phase = 3;
      else if (phase == 3) out = std::max(out, g.player.velocity.z), phase = g.player.velocity.y > 0 ? 4 : 3;
    });
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_D] = keys[SDL_SCANCODE_SPACE] = 0;
    int n = n_of("wall_jump");
    g.free_all();
    return n;
  };
  { // wall slide and wall jump; the same locked to a side view (x never moves)
    json p = all;
    p["ledge"] = false;
    float slide, out, x;
    int n = wall_run(level(wall, p), slide, out, x);
    check(n == 1 && slide >= -2.6f && slide < -2.3f && out > 4, fmt("platformer: pressed to a wall a fall slows to %.2f m/s (\"wall_slide\" 2.5); a jump then kicks off it (%.1f m/s away)", -slide, out));
    n = wall_run(level(wall, p, {{"wall_slide", false}}), slide, out, x, -3.5f);
    check(n == 1 && slide < -2.6f, "wall slide: off removes the speed cap and the wall jump still works");
    json side = level(wall, p);
    side["mover"]["lock"] = "x";
    n = wall_run(side, slide, out, x);
    check(n == 1 && out > 4 && x < 1e-4f, fmt("platformer: locked to a side view (mover \"lock\": \"x\") the same wall jump works and the body never leaves the plane (x moved %.5f m with D held)", x));
  }
  { // ledge grab: falling against a box side whose top is in reach hangs on its edge; jump climbs on top
    Game g;
    open(g, level(json::array({box({0, 1.2f, -4}, {6, 2.4f, 2})}), all));
    g.player.position = {0, 0.1f, -1.5f};
    keys[SDL_SCANCODE_W] = 1;
    bool hung = false;
    float hang_y = 0;
    run(g, 90, [&](int f) { // let go of W once hanging (held on, it climbs by itself after ledge_wait)
      keys[SDL_SCANCODE_SPACE] = f >= 4 && f < 30;
      if (!hung && g.plat->move == "ledge") hung = true, hang_y = g.player.position.y, keys[SDL_SCANCODE_W] = 0;
    });
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_SPACE] = 0;
    run(g, 30);
    bool held = g.plat->move == "ledge";
    keys[SDL_SCANCODE_SPACE] = 1, run(g, 2), keys[SDL_SCANCODE_SPACE] = 0, run(g, 10);
    check(hung && held && fabsf(hang_y - (2.4f - 1.55f)) < 0.02f && fabsf(g.player.position.y - 2.4f) < 0.02f && g.player.position.z < -3.2f && n_of("ledge") == 1,
          fmt("platformer: a jump at a 2.4 m box catches its edge (hanging at %.2f m), holds there, and Space climbs on top (%.2f m, z %.2f)", hang_y, g.player.position.y, g.player.position.z));
    g.free_all();
  }
  { // dash: its speed for its time, then a wait before the next
    Game g;
    open(g, level(json::array(), all));
    run(g, 5);
    keys[SDL_SCANCODE_W] = 1;
    run(g, 30);
    float fast = 0;
    glm::vec3 from = g.player.position;
    keys[(SDL_Scancode)Game::dkey("dash")] = 1, run(g, 1), keys[(SDL_Scancode)Game::dkey("dash")] = 0;
    run(g, 9, [&](int) { fast = std::max(fast, hs(g)); });
    float went = from.z - g.player.position.z;
    keys[(SDL_Scancode)Game::dkey("dash")] = 1, run(g, 1), keys[(SDL_Scancode)Game::dkey("dash")] = 0, run(g, 3);
    int soon = n_of("dash");
    run(g, 40);
    keys[(SDL_Scancode)Game::dkey("dash")] = 1, run(g, 1), keys[(SDL_Scancode)Game::dkey("dash")] = 0, run(g, 3);
    keys[SDL_SCANCODE_W] = 0;
    check(fabsf(fast - 14) < 0.01f && went > 2.2f && soon == 1 && n_of("dash") == 2, fmt("platformer: X dashes at %.1f m/s (%.1f m in 10 steps); a second X straight after does nothing, after the wait it dashes again", fast, went));
    g.free_all();
  }
  { // crouch: lower and slower, under a 1.2 m gap a standing body cannot pass; stays down under it; slide from a run
    json low = json::array({box({0, 1.7f, -4}, {6, 1, 2})}); // its bottom at 1.2 m, from z -3 to -5
    Game g;
    open(g, level(low, all));
    keys[SDL_SCANCODE_W] = 1;
    run(g, 90);
    float stood = g.player.position.z;
    keys[SDL_SCANCODE_LCTRL] = 1;
    float slow = 0;
    bool under_down = false;
    run(g, 90, [&](int) { slow = std::max(slow, hs(g)); if (g.player.position.z < -3.5f && g.player.position.z > -4.5f && keys[SDL_SCANCODE_LCTRL]) keys[SDL_SCANCODE_LCTRL] = 0, keys[SDL_SCANCODE_W] = 0; });
    under_down = g.plat->move == "crouch" && g.plat->height < 1;
    keys[SDL_SCANCODE_W] = 1, run(g, 120), keys[SDL_SCANCODE_W] = 0;
    float past = g.player.position.z;
    check(stood > -2.75f && fabsf(slow - 1.8f) < 0.05f && under_down && past < -5.3f && g.plat->move == "",
          fmt("platformer: a standing body stops at the 1.2 m gap (z %.2f); Ctrl crouches (%.2f m/s) under it, stays down there when let go, and stands up past it (z %.2f)", stood, slow, past));
    g.free_all();
    Game s;
    open(s, level(json::array(), all));
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = 1;
    run(s, 40);
    keys[SDL_SCANCODE_LCTRL] = 1;
    run(s, 1);
    float sl = hs(s);
    bool low_now = s.plat->height < 1;
    run(s, 50);
    keys[SDL_SCANCODE_W] = keys[SDL_SCANCODE_LSHIFT] = keys[SDL_SCANCODE_LCTRL] = 0;
    check(sl >= 7.4f && low_now && n_of("slide") == 1, fmt("platformer: Ctrl at a run slides at %.1f m/s, body low", sl));
    s.free_all();
  }
  { // stomp and ground pound hurt a creature through the combat base; a spring pad throws you up
    json rec = level(json::array({{{"kind", "spring"}, {"p", {4, 0, -3}}, {"id", "pad"}}}), all,
                     {{"combat", {{"health", 100}, {"place", {{{"kind", "zombie"}, {"at", {0, 0, -8}}}}}, {"hit", {{"damage", 0}}}}}});
    Game g;
    open(g, rec);
    bool has = g.arena && !g.arena->mobs.live.empty();
    double hp0 = has ? g.arena->mobs.live[0]->hp : 0, hp1 = hp0, hp2 = hp0;
    float bounce = 0;
    if (has) {
      MobP z = g.arena->mobs.live[0];
      g.player.position = z->p + glm::vec3(0, z->k()["h"].get<float>() + 1.0f, 0), g.player.velocity = glm::vec3(0), g.player.on_floor = false;
      run(g, 40, [&](int) { if (n_of("stomp") == 1 && bounce == 0) bounce = g.player.velocity.y, hp1 = z->hp; });
      g.player.position = z->p + glm::vec3(1.0f, 4, 0), g.player.velocity = glm::vec3(0), g.player.on_floor = false;
      keys[SDL_SCANCODE_LCTRL] = 1, run(g, 2), keys[SDL_SCANCODE_LCTRL] = 0;
      run(g, 60);
      hp2 = z->hp;
    }
    check(has && hp1 == hp0 - 10 && bounce > 4 && n_of("stomp") == 1, fmt("platformer: landing on a zombie's head hurts it through combat (%.0f -> %.0f) and bounces you up (%.1f m/s)", hp0, hp1, bounce));
    check(n_of("pound") == 1 && hp2 == hp1 - 4, fmt("platformer: Ctrl in the air pounds the ground; landing by a creature hurts it (%.0f -> %.0f)", hp1, hp2));
    g.player.position = {4, 0.7f, -3}, g.player.velocity = glm::vec3(0);
    float top = 0;
    run(g, 120, [&](int) { top = std::max(top, g.player.position.y); });
    check(n_of("spring") >= 1 && top > 0.6f + 4.5f * 0.9f, fmt("platformer: a \"spring\" level piece throws you %.1f m up (bounce 4.5)", top - 0.6f));
    g.free_all();
  }
  { // a moving platform carries you exactly, and a jump off it keeps its speed
    json rec = level(json::array({{{"kind", "platform"}, {"p", {0, -1.45, -4}}, {"to", {6, 0, 0}}, {"speed", 1.5}, {"wait", 0.5}, {"id", "mover"}}}), all);
    Game g;
    open(g, rec);
    Pieces::Piece* pc = g.pieces ? &g.pieces->list[0] : nullptr;
    float worst = 0, vx = 0;
    if (pc) {
      g.player.position = {0, pc->at.y + pc->solid_size.y + 0.05f, -4}, run(g, 10);
      float off = g.player.position.x - pc->at.x;
      run(g, 120, [&](int) { worst = std::max(worst, fabsf(g.player.position.x - pc->at.x - off)); });
      keys[SDL_SCANCODE_SPACE] = 1, run(g, 1), keys[SDL_SCANCODE_SPACE] = 0;
      vx = g.player.velocity.x;
    }
    check(pc && worst < 0.03f && vx > 1.3f, fmt("platformer: a moving platform carries the body (%.3f m off at most in 2 s); a jump off it keeps %.2f m/s of its 1.5", worst, vx));
    g.free_all();
  }
  { // third person: the same moves
    json r = level(json::array(), all);
    r["fp"] = false;
    Game g;
    open(g, r);
    run(g, 5);
    float top = peak_of(g, 60);
    check(!g.fp && fabsf(top - 1.6f) < 0.08f, fmt("platformer: in third person (\"fp\": false) the same jump rises %.2f m", top));
    g.free_all();
  }
  { // a game's achievements gain the moves it has
    json walk = {{"genre", "Walking sim"}}, plat = {{"genre", "Walking sim"}, {"platformer", {{"jumps", 2}, {"dash", true}}}};
    size_t base = Ach::list(walk).size(), more = Ach::list(plat).size();
    check(base > 0 && more == base + 2 && Ach::list(plat).back()["at"] == "/ev/dash", fmt("platformer: a walking sim with double jump and dash has %zu achievements (base %zu + 2)", more, base));
  }
  { // the auto-player: each move's achievement by itself, saying so; then up the ledge box to the goal
    json items = json::array({box({-8, 3, -8}, {6, 6, 1}), box({8, 1.25f, -8}, {4, 2.5f, 3}), {{"kind", "spring"}, {"p", {0, 0, -14}}, {"id", "pad"}}});
    json ach = json::array();
    std::vector<std::pair<std::string, std::string>> moves = {{"stomp", "Stomp"}, {"dash", "Dash"}, {"slide", "Slide"}, {"double_jump", "Double"}, {"triple_jump", "Triple"},
                                                              {"pound", "Pound"}, {"wall_jump", "Wall"}, {"ledge", "Ledge"}, {"spring", "Spring"}};
    for (auto& [ev, name] : moves) ach.push_back({{"id", "p_" + ev}, {"name", name}, {"at", "/ev/" + ev}, {"plan", "do a " + ev}});
    json rec = level(items, all, {{"combat", {{"health", 400}, {"place", {{{"kind", "zombie"}, {"at", {0, 0, 10}}}, {{"kind", "zombie"}, {"at", {3, 0, 12}}}}}, {"hit", {{"damage", 0}}}}},
                                  {"achievements", ach}, {"goal", {8, 2.5, -8}}});
    rec["prompt"] = "platformer bot check";
    std::error_code ec;
    std::filesystem::remove(user_file("achievements.json"), ec);
    Game g;
    open(g, rec, true);
    std::set<std::string> lines, aimed; // aimed: the moves that were its goal (one earned on the way to another is never aimed at)
    const char* words[] = {"stomp it", "dash ahead", "crouch to slide", "jump again in the air", "as each jump lands", "pound the ground", "kick off", "catch its edge", "spring pad"};
    int f = 0;
    for (; f < 60 * 400 && g.ach->earned.size() < ach.size(); f++) {
      step(g, DT);
      if (g.state == "play") {
        for (size_t i = 0; i < moves.size(); i++)
          if (Ach::aim(g) == "/ev/" + moves[i].first) aimed.insert(words[i]);
        for (const char* w : words)
          if (g.plan().find(w) != std::string::npos) lines.insert(w);
      }
    }
    std::string got;
    for (auto& [id, e] : g.ach->earned.items()) got += id + " ";
    check(g.ach->earned.size() == ach.size(), fmt("platformer: the auto-player earns all %zu move achievements by itself in %.0f s (%s)", ach.size(), f * DT, got.c_str()));
    std::string missing;
    for (auto& w : aimed) if (!lines.count(w)) missing += " missing '" + w + "'";
    check(aimed.size() >= 6 && missing.empty(), fmt("platformer: its goal and plan line names each move it aims at as it makes it (%zu aimed at, %zu said; the rest came on the way)%s", aimed.size(), lines.size(), missing.c_str()));
    int wins = g.wins;
    for (int k = 0; k < 60 * 40 && g.wins == wins; k++) step(g, DT);
    check(g.wins > wins, fmt("platformer: with nothing left to earn it climbs the 2.5 m box to the goal on top (%d wins)", g.wins));
    g.free_all();
    std::filesystem::remove(user_file("achievements.json"), ec);
  }
}
