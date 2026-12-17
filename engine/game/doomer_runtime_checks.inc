#include "doomer_sim.h"
#include "doomer_sentinel_checks.inc"

namespace Doomer { float magazine_stroke(int tick); }

static int doomer_runtime_checks() {
  using namespace Doomer;
  int checks = 0, failures = 0;
  const auto check = [&](bool pass, const char* name) {
    ++checks;
    printf("%s %s\n",pass ? "PASS" : "FAIL",name);
    if (!pass) ++failures;
  };
  constexpr struct { int tick; float mm; } stroke_samples[] = {
    {0,0}, {8,0}, {9,8.037037f}, {11,31}, {12,60}, {15,91.111111f},
    {21,180}, {22,180}, {31,35}, {32,29}, {38,0}, {48,0},
  };
  bool stroke_matches = true;
  for (const auto& sample : stroke_samples)
    stroke_matches &= std::abs(1000.f*magazine_stroke(sample.tick)-sample.mm) < .001f;
  check(stroke_matches,"magazine stroke follows approved keys and smoothstep");

  Game game;
  auto runtime = std::make_shared<Runtime>();
  game.doomer = runtime;
  auto& r = *runtime;
  r.stage.start = {0,0,0};
  r.stage.goal = {0,0,-40};
  r.stage.normal = {0,0,-1};
  r.stage.width = 3.4f;
  r.stage.height = 2.9f;
  r.stage.boxes.push_back(Box{{0,-.15f,0},{50,.15f,50}});
  r.spawn(game);
  const auto input = [&](glm::vec2 move = {}, bool jump = false, bool fire = false, bool reload = false) {
    game.doomer_input(move,jump,fire,reload);
    game.physics(Dt);
  };

  r.stage.boxes.push_back(Box{{0,-.15f,-8.25f},{8,.15f,8}});
  for (int i = 0; i < 15; ++i) input({0,1});
  check(game.player.position.z < -.8f && std::abs(game.player.position.y)<1e-5f,
        "cross flush panel seam without stopping or lifting");
  r.stage.boxes.pop_back();
  r.spawn(game);
  input();
  for (int i = 0; i < 8; ++i) input({0,1});
  check(std::abs(game.player.velocity.z+5.5f) < 1e-5f,"eight ticks to full walk speed");
  for (int i = 0; i < 5; ++i) input();
  check(glm::length(game.player.velocity) < 1e-5f,"five ticks to stop");
  input({0,1},true);
  float apex = game.player.position.y;
  for (int i = 1; i < 35; ++i) {
    input({0,1},true);
    apex = std::max(apex,game.player.position.y);
  }
  check(std::abs(apex-.85f) < 1e-4f && std::abs(game.player.position.y) < 1e-4f,
        "registered jump apex and landing time");
  input({0,1},true);
  check(game.player.velocity.y <= 0,"held jump never repeats");

  r.spawn(game);
  input();
  bool cadence = true;
  for (int i = 0; i <= 30; ++i) {
    input({},false,true);
    cadence &= r.hud.ammo == 5-i/6;
  }
  check(cadence,"six-tick automatic fire cadence");
  for (int i = 0; i < 11; ++i) input({},false,true);
  check(r.hud.reload_tick == 0 && r.hud.ammo == 0,"empty delay has eleven intervening ticks");
  input({},false,true);
  check(r.hud.reload_tick == 1,"empty reload starts twelve ticks after last release");
  const auto frozen = r.hud.elapsed_ticks;
  game.doomer_pause(true);
  for (int i = 0; i < 10; ++i) input();
  check(r.hud.reload_tick == 1 && r.hud.elapsed_ticks == frozen,"pause freezes reload and clock");
  game.doomer_pause(false);
  for (int i = 0; i < 46; ++i) input();
  check(r.hud.reload_tick == 47 && r.hud.ammo == 0,"reload retains committed ammo until tick 48");
  input({},false,true);
  input({},false,true);
  check(r.hud.ammo == 6,"completion-tick press and held primary do not release");
  input();
  input({},false,true);
  check(r.hud.ammo == 5,"fresh primary releases after reload");

  r.spawn(game);
  input();
  r.stage.boxes.push_back(Box{{.024f,1.60f,-.27f},{.001f,.4f,.15f}});
  input({},false,true);
  check(r.hud.ammo == 6 && r.rounds.empty(),"socket blocked by thin face without cost or projectile");
  r.stage.boxes.pop_back();
  const auto gate = [&](float x, float y, bool reversed) {
    const glm::vec3 before(x,y,-39.95f), after(x,y,-40.05f);
    return std::isfinite(r.gate_time(reversed ? after : before,reversed ? before : after));
  };
  check(gate(1.40f,0,false) && gate(-1.40f,.85f,false) &&
        !gate(1.41f,0,false) && !gate(0,1.16f,false) && !gate(0,0,true),
        "swept aperture accepts both edges and a jump, rejects graze, soffit and reverse");

  r.stage.number = 2;
  r.stage.start = {24,0,35};
  r.stage.boxes.clear();
  r.stage.boxes.push_back(Box{{24,-.15f,38},{1.5f,.15f,5}});
  r.stage.boxes.push_back(Box{{24,-.15f,27},{1.5f,.15f,4}});
  r.spawn(game);
  input();
  for (int i = 0; i < 45 && game.player.position.z > 33.22f; ++i) input({0,1});
  input({0,1},true);
  for (int i = 1; i < 36; ++i) input({0,1});
  check(r.grounded && game.player.position.z < 31 && r.hud.activity == Activity::Playing,
        "running jump clears two metre gap");
  r.spawn(game);
  input();
  for (int i = 0; i < 58 && r.hud.activity == Activity::Playing; ++i) input({0,1});
  check(r.hud.activity == Activity::Recovering && r.deaths == 0,"walking the gap falls without counting a combat death");
  const auto failure_tick = r.hud.elapsed_ticks;
  for (int i = 0; i < 48; ++i) input();
  check(r.hud.activity == Activity::Playing && r.hud.elapsed_ticks == failure_tick+48 &&
        r.hud.health == 100 && r.hud.ammo == 6 &&
        glm::distance(game.player.position,r.stage.start) < 1e-5f,"fall restores stage state with elapsed time retained");

  try {
    const auto layout = read_json(res_path("res://assets/games/doomer_shooter/kit/layout.native.json"));
    const auto registration = read_json(res_path("res://work/cinder-split/plates-sentinel/register.json"));
    const auto spec = read_json(res_path(
      "res://work/cinder-split/sentinel-revision/animation-binding-403880cd/transform-spec.json"));
    doomer_sentinel_checks(r,game,layout,registration,spec,check);
  } catch (const std::exception& e) {
    fprintf(stderr,"Sentinel fixture: %s\n",e.what());
    check(false,"Sentinel verification inputs load");
  }
  printf("Doomer runtime totals: %d/%d passed, %d failed\n",checks-failures,checks,failures);
  return failures ? 1 : 0;
}
