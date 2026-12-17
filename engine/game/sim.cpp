// ore_game.exe --sim: the game's own step function (Game::physics at 1/60 s, Game::process) with no shell, no sound
// and no waiting for the clock, on a scratch library only. Started by OreEngine.exe --sim (which makes the scratch
// copy and the silent audio driver); refused otherwise.
//   --sim walk <prompt> <seconds> <seed> <out.json> [frames]  the auto-player plays: what it covered, found, and every
//                                                    decision (frames: each tick drawn and timed as the worker does)
//   --sim catalog_menus <dir> <shard> <count>       render and test one shard of the full title catalog
//   --sim menu_pack <prompt> <dir>                  capture and click through a saved game menu using scratch saves
//   --sim approved_menu <prompt> <dir>              capture approved Play states and check their native input route
//   --sim smash_alias_titles <dir>                   submit Smash aliases and capture their title screens
//   --sim smash_versus_setup <dir>                   check Smash rules navigation and capture focus states
//   --sim observatory_preview <dir>                  check and capture the staged observatory in the native renderer
//   --sim observatory_play                           play the staged observatory in an isolated preview window
//   --sim checks                                     tests/test_stream.gd's game checks, then sandbox_checks (RESULT PASS / FAIL)
//   --sim sandbox_checks                             tests/sandbox_test.gd and tests/mouse_test.gd ported (sandbox_checks.cpp)
//   --sim feel <out.json>                             the mover's numbers from scripted input
//   --sim box_play <script.json> <out.json>          the block sandbox: a scripted play's state after each step, its feel numbers
//   --sim box_save write|read <dir> <out.json>       the block sandbox: a known game saved into <dir>, or opened from it
//   --sim pic <prompt> <seed> <seconds> <what> <out.png> [w h]  a picture of the game as the television shows it (a
//                                                    block sandbox: what = hud, bag, crafting, furnace, chest, pause,
//                                                    pause_controls, pause_options, hand_block, hand_tool, hand_item,
//                                                    night, death, world_<seed>, blocks, water_glass, seam; Godot's:
//                                                    engine/tools/godot_sandbox.gd; ORE_PIC_NEXT=1: also <out>_next.png a step later)
//   --sim vox <seed> <out.json> [x z] [out.png]       the block world (voxel.cpp) round x, z: cells, biomes, heights, mesh numbers
//   --sim box_bot <seed> <seconds> <out.json>        the sandbox auto-player; --sim box_mobs <seed> <scene> <seconds> <out.json>
//                                                    creatures each second; --sim box_fight <script> <out>: fights (sim_box.cpp)
#include "charbuild.h"
#include "pad.h"
#include "loot.h"
#include "achievements.h"
#include "clock.h"
#include "extras_c.h"
#include "combat.h"
#include "melee.h"
#include "physics.h"
#include "boss.h"
#include "guns.h"
#include "progress.h"
#include "talk.h"
#include "pieces.h"
#include "triggers.h"
#include "cursor.h"
#include "abilities.h"
#include "tactics.h"
#include "battle.h"
#include "map.h"
#include "roads.h"
#include "extras_b.h"
#include "game.h"
#include "relay.h"
#include "sfx.h"
#include "units/sound_feedback.h"
#include "trace.h"
#include "hud.h"
#include "library.h"
#include "boxes.h"
#include "log.h"
#include "sandbox.h"
#include "vehicle.h"
#include "flight.h"
#include <filesystem>
#include "worker.h"
#include "crash.h"
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <chrono>
#include <cstdarg>
#include <fstream>
#include <thread>
#include <atomic>
#include <regex>
#include "motion.h"
#include "orbit.h"
#include "side.h"
#include "top_down.h"
#include "stance.h"
#include "seats.h"
#include "extras_d.h"
#include "match.h"
#include "cams.h"
#include "life.h"
#include "race.h"
#include "versus.h"
#include "build.h"
#include "towers.h"
#include "rts.h"
#include "board.h"
#include "shot.h"
#include "sport.h"
#include "snap.h"
#include "factory.h"
#include "sfx.h"
#include "economy.h"
#include "gridboard.h"
#include "platform_fight.h"
#include "pm_session.h"
#include "platform_fight_presentation.h"
#include "floodworks.h"
#include "deckrun.h"
#include "traverse.h"
#include "mechanic_overlays.h"
#include "rhythm.h"
#include "fishing.h"
#include "extras_a.h"
#include "tactical.h"
#include "deckrun.h"
#include "ui_kit.h"
#include <glm/gtc/matrix_transform.hpp>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>
using nlohmann::json;

void calm(json& rec);
glm::mat4 camera(const Game& g);

static json vec(glm::vec3 v) { return {std::round(v.x * 1000) / 1000, std::round(v.y * 1000) / 1000, std::round(v.z * 1000) / 1000}; }

int expect_main(const std::string& prompt, float seconds); // expect.cpp
static bool g_until_goal; // `--sim walk ... until goal`: the run ends at the first win
static bool g_human_pace; // `--sim ... pace human`: every record a sim plays gets "bot": {"pace": "human"} (pace.h)
json record(const std::string& prompt) {
  json rec = json::parse(Lib::resolve("game", prompt)["rec"].dump());
  calm(rec);
  if (g_human_pace) {
    if (!rec["bot"].is_object()) rec["bot"] = json::object();
    rec["bot"]["pace"] = "human";
  }
  return rec;
}

void quiet(Game& g, GodotRng& rng) {
  g.rng = &rng;
  g.sfx = [](const std::string&) {};
  g.status = [](const std::string& t) { log_line("status: %s", t.c_str()); };
  g.happened = [](const std::string&, const std::string&) {};
  g.mouse = [](bool) {};
}

void step(Game& g, float dt = 1.0f / 60) {
  g.physics(dt);
  g.process(dt, glm::vec3(camera(g)[3]));
}

void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px, int w, int h);

static int smash_alias_titles(const std::string& dir) {
  constexpr int w = 640, h = 480;
  const std::string canonical = "smash bros ultimate";
  std::filesystem::create_directories(dir);
  auto target = target_create(w, h);
  std::vector<uint8_t> pixels(w * h * 4);
  std::vector<uint8_t> blank;
  GodotRng rng(22);
  Game game;
  ShmInput input{};
  quiet(game, rng);
  game.ready();
  game.ai = false;
  game.keys = input.keys;
  Boxes box;
  box.show = [&](const std::string&, const Json& resolved) {
    auto rec = json::parse(resolved.dump());
    calm(rec);
    auto level = Game::prepare(rec);
    hud_preload_menu(level.rec);
    game.load_record(std::move(level));
    return std::string{};
  };
  auto require = [](bool ok, const std::string& message) {
    if (!ok) throw std::runtime_error(message);
  };
  auto render_title = [&](std::vector<uint8_t>& frame) {
    frame.resize(w * h * 4);
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, w, h);
    View view;
    view.w = w;
    view.h = h;
    PlatformFight::scene(game, view);
    ps1_begin(view);
    PlatformFight::render(game);
    ps1_end();
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, frame.data());
    for (size_t i = 3; i < frame.size(); i += 4) frame[i] = 255;
    hud_draw(game, frame.data(), w, h);
  };

  int status = 0;
  try {
    const auto saved_games = [] { return json::parse(Lib::read(Lib::PROMPTS, Json::object())["game"].dump()); };
    const auto requests = [] { return json::parse(Lib::read(Lib::REQUESTS, Json::object()).dump()); };
    const auto saved_before = saved_games();
    const auto requests_before = requests();
    json config, roster;
    const std::pair<std::string, const char*> titles[] = {
      {canonical, "canonical.png"},
      {"super smash ultimate", "super-smash-ultimate.png"},
      {"Super Smash Bros. Melee", "melee.png"},
      {"Super Smash Bros. Ultimate", "ultimate.png"},
      {"Brawlhalla", "brawlhalla.png"},
      {"MultiVersus", "multiversus.png"},
      {"Rivals of Aether", "rivals.png"},
      {u8(U"\u5927\u4e71\u95d8\u30b9\u30de\u30c3\u30b7\u30e5\u30d6\u30e9\u30b6\u30fc\u30ba SPECIAL"), "japanese.png"},
    };
    for (const auto& [prompt, filename] : titles) {
      require(box.apply("game", prompt, true) == "exact", prompt + " did not open a saved game");
      require(game.rec.value("prompt", "") == canonical &&
              game.rec.value("display_title", game.rec.value("title", "")) == prompt,
              prompt + " lost its typed title or shared game identity");
      require(Lib::read(Lib::PROMPTS, Json::object())["current"]["game"] == prompt,
              prompt + " lost its spelling as the saved current prompt");
      require(game.platform_fight && game.platform_fight->screen == PlatformFight::Screen::Title,
              prompt + " did not reach the stock fighter title");
      View platform_view;
      require(PlatformFight::scene(game, platform_view) && camera(game) == glm::inverse(platform_view.view),
              prompt + " did not use the platform fighter camera in the native frame");
      const auto& state = *game.platform_fight;
      json named = json::array();
      for (const auto& slot : state.roster)
        named.push_back({slot.id, slot.name, slot.short_name, slot.profile});
      const auto& platform = game.rec.at("versus").at("platform");
      const auto shown = game.rec.value("display_title", game.rec.value("title", ""));
      const bool isolated = shown == "Brawlhalla" || shown == "MultiVersus" || shown == "Rivals of Aether";
      require(platform.value("data", "") == "res://assets/games/smash_bros_ultimate/runtime.json" &&
              (isolated ? state.base_pending && !roster.is_null() && named != roster
                        : !state.base_pending && !state.profiles.empty() && !state.arenas.empty() &&
                          ((named.size() == 89 && named.front()[1] == "Mario" && named.back()[1] == "Sora") ||
                           (named.size() == 1 && named.front()[1] == "Mario" && named.front()[3] == 0 &&
                            state.profiles.size() == 1 && state.profiles.front().name == "Mario"))),
              prompt + (isolated ? " did not isolate its pending base roster" : " did not load the shared stock-fighter data and named roster"));
      if (config.is_null()) {
        config = platform;
        roster = named;
      }
      require(config == platform && (isolated || roster == named), prompt + " changed the shared fighter configuration");

      if (blank.empty()) {
        // Override only the loaded display title so this never submits a generation request.
        std::string pending = "Native sim uncached title";
        while (!Lib::platform_fighter_wordmark(Lib::platform_fighter_title_dir(pending)).empty())
          pending += "_";
        game.rec["display_title"] = pending;
        render_title(blank);
        game.rec["display_title"] = prompt;
        stbi_flip_vertically_on_write(1);
        require(stbi_write_png((dir + "/pending.png").c_str(), w, h, 4, blank.data(), w * 4) != 0,
                "could not save pending.png");
      }
      render_title(pixels);
      if (prompt != canonical) {
        const bool cached = !Lib::platform_fighter_wordmark(Lib::platform_fighter_title_dir(prompt)).empty();
        size_t changed = 0;
        for (int y = 0; y < h; ++y) {
          for (int x = 0; x < w; ++x) {
            const size_t i = (size_t(h - 1 - y) * w + x) * 4;
            if (std::equal(pixels.data() + i, pixels.data() + i + 4, blank.data() + i)) continue;
            require(x >= 56 && x < 422 && y >= 22 && y < 177,
                    prompt + " changed the screen outside the wordmark area");
            ++changed;
          }
        }
        require(cached == (changed > 0),
                prompt + (cached ? " did not show its cached wordmark" : " did not leave the title area blank"));
      } else {
        require(pixels != blank, "the original title artwork is missing");
      }
      stbi_flip_vertically_on_write(1);
      require(stbi_write_png((dir + "/" + filename).c_str(), w, h, 4, pixels.data(), w * 4) != 0,
              std::string("could not save ") + filename);
      printf("PASS %s: shared runtime and %zu named roster entries\n", prompt.c_str(), named.size());
    }
    require(saved_games() == saved_before && requests() == requests_before,
            "Smash prompt aliases changed saved games or generation requests");
    require(box.apply("game", "Tetris", true) == "exact" &&
            game.rec.value("prompt", "") == "tetris" && !game.platform_fight &&
            Lib::saved_game_key("Smash TV") != canonical,
            "an unrelated title was routed to the stock fighter");
    printf("PASS Tetris and Smash TV retain their own routing\n");
  } catch (const std::exception& e) {
    fprintf(stderr, "FAIL Smash prompt aliases: %s\n", e.what());
    status = 1;
  }
  game.free_all();
  glDeleteFramebuffers(1, &target.fbo);
  glDeleteTextures(1, &target.tex);
  glDeleteRenderbuffers(1, &target.depth);
  return status;
}

static json kong_record(json record) {
  const std::string root="res://work/fighter-sheets/local-modeller-89/f02/test/";
  auto& branch=record["versus"]["platform"];
  branch["data"]=root+"runtime.json";
  branch["roster"]=root+"roster.json";
  return record;
}
static int kong_controls(const json& record) {
  using PlatformFight::Action;
  using PlatformFight::Input;
  auto s=PlatformFight::make(record);
  if (!s || s->profiles.size()!=2 || !s->profiles[1].kong) return 2;
  s->rules.cpus=1;
  s->choices[0]=1;
  s->choices[1]=0;
  s->rules.hazards=s->rules.items=false;
  int failures=0;
  auto check=[&](bool ok,const char* what,int id=0) {
    failures+=!ok;
    std::printf("%s DK %s %d\n",ok?"PASS":"FAIL",what,id);
  };
  auto reset=[&](float x=.85f) {
    s->start();
    s->screen=PlatformFight::Screen::Match;
    s->countdown=0;
    auto& f=s->fighters[0];
    auto& b=s->fighters[1];
    f.p={0,0};
    b.p={x,0};
    f.facing=1;
    b.facing=-1;
  };
  auto step=[&](Input a={},Input b={}) {
    std::array<Input,8> input{};
    input[0]=a; input[1]=b;
    s->step(input);
  };
  for (int i=0;i<5;++i) {
    reset(i==2?-.85f:.85f);
    auto& f=s->fighters[0];
    f.grounded=false; f.p.y=1.1f;
    Input a{};
    a.attack=true; a.x=i==1?1:i==2?-1:0; a.y=i==3?1:i==4?-1:0;
    step(a);
    bool correct=f.action==Action::Air && f.variant==i && f.facing==1;
    for (int j=0;j<24;++j) step();
    check(correct && f.hits==1,"aerial",i);
  }
  for (int i=0;i<3;++i) for (bool heavy:{false,true}) {
    reset();
    Input a{};
    a.attack=!heavy; a.heavy=heavy; a.x=i==0; a.y=i==1?1:i==2?-1:0;
    step(a);
    auto& f=s->fighters[0];
    bool correct=f.action==(heavy?Action::Heavy:Action::Tilt) && f.variant==i;
    for (int j=0;j<31;++j) step();
    check(correct && f.hits==1,heavy?"heavy":"tilt",i);
  }
  for (int i=0;i<4;++i) {
    reset();
    auto& f=s->fighters[0];
    Input a{};
    a.grab=true;
    step(a);
    for (int j=0;j<12;++j) step();
    bool held=f.caught==1;
    a={}; a.x=i==0?1:i==1?-1:0; a.y=i==2?1:i==3?-1:0;
    step(a);
    if(i==0){
      held&=f.option && f.caught==1;
      a.attack=true;step(a);
    }
    bool correct=f.action==Action::Throw && f.variant==i;
    for (int j=0;j<35;++j) step();
    check(held && correct && f.caught<0 && s->fighters[1].held_by<0 && s->fighters[1].percent>0,"throw",i);
  }
  for (int side:{-1,1}) {
    reset(1.6f*side);
    Input a{}; a.special=true; a.y=-1;
    step(a);
    for (int j=0;j<24;++j) step();
    check(s->fighters[1].percent==14 && s->fighters[1].launch.x*side>0,"outward slap",side);
  }
  reset(1.8f);
  Input down{}; down.special=true; down.y=-1;
  Input leap{}; leap.jump=true;
  step(down,leap);
  for (int i=0;i<26;++i) step();
  check(s->fighters[1].percent==0,"jump clears grounded shock");
  reset(1.8f);
  Input special{}; special.special=true;
  step(special);
  for (int i=0;i<25;++i) step();
  check(s->fighters[1].percent==0 && s->objects.empty(),"outside punch range");
  reset();
  Input shield{}; shield.shield=true;
  for (int i=0;i<28;++i) step(i?Input{}:special,shield);
  check(s->fighters[1].percent==0 && s->fighters[1].shield_hp<49,"shield stops punch");
  reset();
  for (int i=0;i<39;++i) step(special);
  step();
  check(s->fighters[0].charge==24 && std::abs(s->fighters[1].percent-11.8f)<.01f,"partial release");
  reset();
  for (int i=0;i<25;++i) step(special);
  Input jab{}; jab.attack=true;
  step(special,jab);
  for (int i=0;i<20;++i) step(special);
  check(s->fighters[0].charge==0 && s->fighters[0].percent>0 && s->fighters[1].percent==0,"windup interruption");
  reset();
  Input finish{}; finish.signature=true;
  step(finish);
  check(s->fighters[0].action==Action::Neutral,"empty meter");
  reset();
  Input up{}; up.special=true; up.y=1;
  step(up);
  for (int i=0;i<80;++i) step();
  check(!s->fighters[0].recovered && s->fighters[0].hits==7 && std::abs(s->fighters[1].percent-16.f)<.01f,"ground spin");
  reset();
  s->fighters[0].grounded=false;
  s->fighters[0].p.y=1.2f;
  s->fighters[0].recovered=true;
  step(up);
  check(s->fighters[0].action==Action::Neutral,"no repeated airborne recovery");
  reset(4.f);
  for (int i=0;i<3;++i) {
    step(jab);
    check(s->fighters[0].action==Action::Jab && s->fighters[0].variant==i%2,"jab chain",i);
    for (int j=0;j<25;++j) step();
  }
  reset(4.f);
  s->fighters[0].v.x=s->profiles[1].run;
  Input dash= jab; dash.x=1;
  step(dash);
  check(s->fighters[0].action==Action::Dash,"running attack");
  for (int i=0;i<4;++i) {
    reset();
    auto& f=s->fighters[0];
    f.grounded=false;
    f.hang=-1;
    Input edge{};
    edge.x=i==0; edge.shield=i==1; edge.attack=i==2; edge.jump=i==3;
    step(edge);
    const Action expected=i==3?Action::LedgeJump:i==2?Action::LedgeAttack:Action::Climb;
    check(!f.hang && f.action==expected && (i>1 || f.variant==i),"ledge exit",i);
  }
  reset();
  s->fighters[0].grounded=false;
  s->fighters[0].p.y=1.1f;
  Input fast{}; fast.y=-1;
  step(fast);
  check(s->fighters[0].v.y<=-14.9f,"unmodified fast fall");
  return failures?1:0;
}
static int mario_soak(const json& record, unsigned first, int rounds, bool mixed=false) {
  using namespace PlatformFight;
  auto s=PlatformFight::make(record);
  if (!s || s->profiles.empty() || !s->profiles.front().mario || s->arenas.empty() || rounds<1 || rounds>1000) return 2;
  if (mixed && (s->profiles.size()!=2 || !s->profiles.back().kong)) return 2;
  int frames=0, losses=0, peaks=0, overtime=0;
  int wins[2]{}, moves[5]{};
  for (int i=0;i<rounds;i++) {
    const unsigned id=first+i;
    const unsigned cycle=id/unsigned(s->arenas.size());
    s->seed=0xafa31479u+id*2654435761u;
    s->arena=id%s->arenas.size();
    s->rules.cpus=1+cycle%7;
    s->rules.stocks=1+cycle%3;
    s->rules.minutes=3;
    s->rules.teams=(cycle/7)%2;
    s->rules.hazards=cycle%2;
    s->rules.items=(cycle/2)%2;
    for (int seat=0;seat<8;++seat) s->levels[seat]=1+(id+seat*5)%9;
    if (mixed) for (int seat=0;seat<8;++seat) s->choices[seat]=(seat+id)%2;
    s->start();
    const int n=int(s->fighters.size());
    auto fail=[&](const char* reason) {
      std::printf("FAIL case=%u stage=%s seats=%d tick=%d %s\n",id,s->arenas[s->arena].id.c_str(),n,s->ticks,reason);
      return 1;
    };
    for (int t=0;t<18000 && s->screen!=Screen::Results;t++) {
      std::array<PlatformFight::Input,8> in{};
      for (int j=0;j<n;++j) in[j]=s->bot(j);
      if ((t+id)%91==0) in[0].x=-in[0].x;
      if ((t+id)%157==0) in[0]={};
      s->step(in);
      ++frames;
      if (!std::isfinite(s->camera.x+s->camera.y+s->view_width) || s->view_width<=0) return fail("camera");
      for (int j=0;j<n;++j) {
        const auto& f=s->fighters[j];
        if (!std::isfinite(f.p.x+f.p.y+f.v.x+f.v.y+f.percent+f.meter+f.shield_hp)) return fail("nonfinite fighter");
        if (f.stock<0 || f.stock>s->rules.stocks || f.percent<0 || f.profile!=s->choices[j]) return fail("fighter state");
        if (mixed && f.profile==1 && f.frame==f.move.start && !s->freeze) {
          if (f.action==PlatformFight::Action::Special) ++moves[f.variant];
          if (f.action==PlatformFight::Action::Signature) ++moves[4];
        }
        if (f.caught>=n || f.held_by>=n || (f.caught>=0 && s->fighters[f.caught].held_by!=j) ||
            (f.held_by>=0 && s->fighters[f.held_by].caught!=j)) return fail("grab pairing");
      }
      peaks=std::max(peaks,int(s->objects.size()));
      for (const auto& o:s->objects)
        if (!std::isfinite(o.p.x+o.p.y+o.v.x+o.v.y) || o.owner>=n || o.life<=0) return fail("projectile state");
    }
    if (s->screen!=Screen::Results) return fail("timeout");
    if (mixed) for (auto& f:s->fighters) if (f.team==s->winner) { ++wins[f.profile]; break; }
    losses+=int(s->losses.size());
    overtime+=s->sudden>=0;
  }
  if (mixed) std::printf("Mixed Mario=%d Kong=%d DK actions=%d/%d/%d/%d/%d\n",wins[0],wins[1],moves[0],moves[1],moves[2],moves[3],moves[4]);
  std::printf("PASS first=%u rounds=%d frames=%d losses=%d peak_objects=%d tiebreaks=%d\n",first,rounds,frames,losses,peaks,overtime);
  return 0;
}

static int stock_fight_capture(json record, const std::string& dir, bool rules_only=false, std::string fixture={}, bool play=false) {
  const bool eight=fixture=="eight";
  const bool observatory=!fixture.empty(), halo=fixture=="halo", koi=fixture=="koi", redline=fixture=="redline", frost=fixture=="frost", sunbell=fixture=="sunbell", crucible=fixture=="crucible", canopy=fixture=="canopy", ovation=fixture=="ovation";
  using PlatformFight::Screen;
  constexpr int w = 640, h = 480;
  if (!play) std::filesystem::create_directories(dir);
  std::vector<uint8_t> image(w*h*4);
  std::vector<uint8_t> wide;
  Target target=target_create(w,h);
  GodotRng rng(22);
  Game game;
  quiet(game,rng);
  game.ready();
  game.ai=false;
  if (ovation) {
    const std::string root="res://work/competitive-eight/ovation/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="ovation") return 2;
    for (auto file:{"deck.glb","stands.glb","light.glb","beam.glb","tower.glb","fans.glb","foil.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (canopy) {
    const std::string root="res://work/competitive-eight/canopy/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="canopy") return 2;
    for (auto file:{"deck.glb","macaw.glb","palm.glb","bluff.glb","cascade.glb","pool.glb","mist.glb","spray.glb","grove.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (crucible) {
    const std::string root="res://work/competitive-eight/crucible/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="crucible") return 2;
    for (auto file:{"deck.glb","mill.glb","wheel.glb","cave.glb","ladle.glb","pour.glb","lava.glb","spark.glb","smoke.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (sunbell) {
    const std::string root="res://work/competitive-eight/sunbell/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="sunbell") return 2;
    for (auto file:{"roofs.glb","bell.glb","town.glb","pagoda.glb","branch.glb","petal.glb","carp.glb","valley.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (frost) {
    const std::string root="res://work/competitive-eight/frostbreak/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="frostbreak") return 2;
    for (auto file:{"ice.glb","beacon.glb","shore.glb","penguin.glb","whale.glb","sky.glb","ridge.glb","ocean.glb","shimmer.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (redline) {
    const std::string root="res://work/competitive-eight/redline/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="redline") return 2;
    for (auto file:{"plane.glb","prop.glb","land.glb","marker.glb","cloth.glb","trail.glb","sky.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (koi) {
    const std::string root="res://work/competitive-eight/koi-hollow/preview/";
    const auto preview=read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="koi_hollow") return 2;
    for (auto file:{"pads.glb","pond.glb","koi.glb","bridge.glb","reeds.glb","lantern.glb","lotus.glb","mote.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (halo) {
    const std::string root = "res://work/competitive-eight/preview/";
    const auto preview = read_json(res_path(root+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="sunken_halo") return 2;
    for (auto file:{"temple.glb","vault.glb","ridge.glb","clouds.glb","mist.glb"})
      if (!std::filesystem::is_regular_file(res_path(root+file))) return 2;
    record["versus"]["platform"]["arena_preview"]=preview;
  } else if (observatory && !eight) {
    constexpr auto root = "res://assets/games/smash_bros_ultimate/stage_preview/";
    const auto preview = read_json(res_path(std::string(root)+"arena.json"));
    if (!preview.is_object() || preview.value("id","")!="observatory") {
      std::fprintf(stderr,"Observatory stage data is unavailable\n");
      return 2;
    }
    for (const auto* asset : {"observatory.glb","orrery.glb","armillary.glb","backdrop.glb"}) {
      if (!std::filesystem::is_regular_file(res_path(std::string(root)+asset))) {
        std::fprintf(stderr,"Observatory model is unavailable: %s\n",asset);
        return 2;
      }
    }
    record["versus"]["platform"]["arena_preview"] = preview;
  }
  game.load_record(Game::prepare(record));
  if (!game.platform_fight) return 2;
  auto& state=*game.platform_fight;
  ShmInput input{};
  game.keys=input.keys;
  if (fixture=="fighter_poses") {
    using PlatformFight::Action;
    using PlatformFight::Object;
    const auto requests=read_json(dir+"/poses.json");
    if (!requests.is_array() || requests.empty()) return 2;
    const int slot=int(state.profiles.size())-1;
    if (slot<0) return 2;
    const auto& p=state.profiles[slot];
    state.choices[0]=slot; state.choices[1]=0;
    state.rules.cpus=1;
    state.rules.items=state.rules.hazards=false;
    state.sound={};
    for (const auto& spec:requests) {
      const std::string label=spec.at("file"), clip=spec.at("clip");
      if (label.empty() || label.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-")!=std::string::npos) return 2;
      const int frame=spec.at("frame");
      state.start(); state.screen=Screen::Match; state.countdown=0;
      state.ticks=frame; state.results=54-frame;
      auto& a=state.fighters[0]; auto& b=state.fighters[1];
      a.p={0,0}; a.facing=1; a.frame=frame;
      if(p.id=="f64"){
        a.uses[0]=spec.value("supply",100);a.levin=a.uses[0]>0;
        b.ink_coat=spec.value("coverage",0);
      }
      if(p.flutter && clip=="special_down_air"){a.started_air=true;a.grounded=false;}
      if(p.id=="f04" && clip=="special_up_air"){a.started_air=true;a.grounded=false;}
      if(p.kong){a.started_air=clip=="special_up_air" || clip=="special_down_air";if(clip=="signature")a.power=2;if(a.started_air)a.grounded=false;}
      if(p.id=="f78"){a.sky.wing=spec.value("wing",false);a.slope=spec.value("slope",0);}
      if(p.id=="f77"){a.bench.level=a.bench.used=spec.value("tier",0);a.bench.bench_hp=0;}
      if(p.id=="f76"){a.glove=spec.value("glove",0);a.dragon_time=spec.value("boost",false)?1200:0;a.slope=spec.value("slope",0);}
      if(p.id=="f75" || p.id=="f13")a.slope=spec.value("slope",0);
      if(p.id=="f72"){
        a.spell=spec.value("spell",-1);a.power=spec.value("tier",0);a.critical=spec.value("critical",false);
      }
      if(p.id=="f71" && spec.value("powered",false))a.spirit_ticks=1234;
      a.charge=spec.value("charge",0);
      a.variant=spec.value("variant",-1);
      a.option=spec.value("option",0);
      if (clip=="taunt_up") a.frame=frame;
      if (a.variant>=0 && a.variant<4) {
        a.action=Action::Special; a.move=p.specials[a.variant];
        if (spec.value("held",false)) a.frame=a.move.start-1;
      } else if (clip=="signature") {
        a.action=Action::Signature;
        a.move=p.kong?PlatformFight::Move{8,72,105,1.55f,{}}:PlatformFight::Move{24,8,62,p.armored()?8.f:1.6f*p.specials[0].reach,{}};
        if (p.custom()) a.move=p.finisher;
      }
      if(p.kong && clip=="cargo"){a.action=Action::Grab;a.option=1;}
      if((p.mario || p.id=="f78" || p.id=="f77" || p.id=="f76" || p.id=="f75" || p.id=="f74" || p.id=="f73" || p.id=="f69") && clip.find("throw_")==0 && spec.value("gripped",false)){
        a.action=Action::Throw;a.variant=clip=="throw_back"?1:clip=="throw_up"?2:clip=="throw_down"?3:0;
        a.move.start=12+4*a.variant;a.frame=frame;
      }
      if((p.id=="f72" || p.id=="f71" || p.id=="f70" || p.id=="f68" || p.id=="f67" || p.relic() || p.id=="f65" || p.id=="f63" || p.id=="f64") && (clip=="throw_down" || clip=="throw_up") && spec.value("gripped",false)){
        a.action=Action::Throw;a.variant=clip=="throw_down"?3:2;a.frame=spec.value("frame",19);
      }
      if(p.id=="f60e" && clip=="throw_back" && spec.value("gripped",false)){
        a.action=Action::Throw;a.variant=1;a.frame=spec.value("frame",13);
      }
      b.stock=spec.contains("target_x")?1:0;
      b.p={spec.value("target_x",0.f),spec.value("target_y",0.f)};
      b.facing=-1;
      if (spec.value("gripped",false)) b.held_by=0,a.caught=1;
      else if (b.stock) b.stun=13,b.hurt_pose=1;
      if (spec.contains("effect")) {
        const std::string fx=spec.at("effect");
        Object o{};
        o.source_profile=slot; o.owner=0; o.age=spec.value("age",5);
        o.kind=fx=="pulse"?Object::Kind::Pulse:fx=="water"?Object::Kind::Spray:Object::Kind::Ember;
        if (fx=="arrow") o.kind=Object::Kind::FireArrow;
        if (fx=="star") o.kind=Object::Kind::WaterStar;
        if (fx=="shot") o.kind=Object::Kind::ShotPut;
        if (fx=="gale") o.kind=Object::Kind::Gale;
        if (fx=="ring") o.kind=Object::Kind::Chakram;
        if (fx=="orb") o.kind=Object::Kind::Prism;
        if (fx=="pillar") o.kind=Object::Kind::Pillar;
        if (fx=="flash") o.kind=Object::Kind::Flash;
        if (fx=="comet") o.kind=Object::Kind::Comet;
        if (fx=="veil") o.kind=Object::Kind::Veil;
        if (fx=="petal") o.kind=Object::Kind::Petal;
        if(fx=="volt")o.kind=Object::Kind::Volt;
        if(fx=="fire")o.kind=Object::Kind::Kindle;
        if(fx=="bluewave")o.kind=Object::Kind::Wave;else if(fx=="redwave")o.kind=Object::Kind::FlareWave;else if(fx=="grandwave")o.kind=Object::Kind::GrandWave;else if(fx=="can")o.kind=Object::Kind::TrickCan;else if(fx=="clay")o.kind=Object::Kind::Clay;else if(fx=="guest")o.kind=Object::Kind::Guest;else if(fx=="clown_orb")o.kind=Object::Kind::ClownOrb;else if(fx=="walker")o.kind=Object::Kind::Walker;else if(fx=="buggy")o.kind=Object::Kind::Buggy;else if(fx=="fruit")o.kind=Object::Kind::Fruit;
        if(fx=="pad")o.kind=Object::Kind::Pad;
        if(fx=="hydrant")o.kind=Object::Kind::Hydrant;
        if (fx=="corona") o.kind=Object::Kind::Corona;
        if (fx=="light") o.kind=Object::Kind::LightDisc;
        if (fx=="edge") o.kind=Object::Kind::EdgeWave;
        if (fx=="boomerang") o.kind=Object::Kind::ReturningArc;
        if (fx=="bomb") o.kind=Object::Kind::Bomb;
        if(p.id=="f70")o.radius=spec.value("cloud_size",1.08f);
        if(p.id=="f68" && spec.value("popping",false))o.pulse_tick=14;
        if(p.relic() && spec.value("burning",false))o.pulse_tick=9;
        o.pressure=spec.value("pressure",0.f); o.overdrive=clip=="signature";
        o.p={spec.at("fx").get<float>(),spec.at("fy").get<float>()}; o.v={1,0};
        state.objects.push_back(o);
      }
      glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);
      glViewport(0,0,w,h);
      View view; view.w=w; view.h=h;
      view.sky={.105f,.15f,.22f}; view.ambient={.44f,.45f,.50f};
      view.sun=glm::normalize(glm::vec3(-.42f,1,.74f)); view.fog={};
      const glm::vec3 focus{spec.value("x",0.f),spec.value("y",p.height*.5f),0};
      const float angle=glm::radians(spec.value("angle",0.f)),half=spec.value("width",4.6f)*.5f;
      view.view=glm::lookAt(focus+glm::vec3(10*std::sin(angle),.5f,10*std::cos(angle)),focus,{0,1,0});
      view.proj=glm::ortho(-half,half,-.75f*half,.75f*half,.1f,60.f);
      ps1_begin(view); PlatformFight::render_move_pose(state,clip,frame); ps1_end();
      glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,image.data());
      for (size_t i=3;i<image.size();i+=4) image[i]=255;
      stbi_flip_vertically_on_write(1);
      if (!stbi_write_png((dir+"/"+label+".png").c_str(),w,h,4,image.data(),w*4)) return 2;
    }
    std::printf("Captured %zu native Ore pose stills for %s\n",requests.size(),p.name.c_str());
    return 0;
  }
  auto frame=[&](bool inspection=false) {
    glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);
    glViewport(0,0,w,h);
    View view;
    view.w=w;
    view.h=h;
    PlatformFight::scene(game,view,inspection);
    ps1_begin(view);
    PlatformFight::render(game,inspection);
    ps1_end();
    glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,image.data());
    for (size_t i=3;i<image.size();i+=4) image[i]=255;
  };
  auto shot=[&](const std::string& name, bool hd=false, bool inspection=false, bool clean=false) {
    frame(inspection);
    const glm::vec2 pointer{input.mouse_x,input.mouse_y};
    if (hd) {
      auto scene = image;
      hud_present(game,scene.data(),game_resolution,full_hd,wide,pointer);
    }
    if (!inspection && !clean) hud_draw(game,image.data(),w,h,pointer);
    stbi_flip_vertically_on_write(1);
    if (!stbi_write_png((dir+"/"+name+".png").c_str(),w,h,4,image.data(),w*4)) return false;
    if (!hd) return true;
    return stbi_write_png((dir+"/"+name+"_hd.png").c_str(),full_hd.w,full_hd.h,4,wide.data(),full_hd.w*4)!=0;
  };
#include "fighter_proof.inc"
  if (fixture=="kong") {
    using PlatformFight::Input;
    if (state.profiles.size()!=2 || !state.profiles[1].kong) return 2;
    state.profiles[1].preview_dir="res://work/fighter-sheets/local-modeller-89/f02/game/";
    const auto stage=std::find_if(state.arenas.begin(),state.arenas.end(),[](const auto& a){return a.id=="observatory";});
    if (stage==state.arenas.end()) return 2;
    state.arena=int(stage-state.arenas.begin());
    state.rules.cpus=1;
    state.rules.hazards=state.rules.items=false;
    state.choices[0]=1;
    state.choices[1]=0;
    std::ofstream audio(dir+"/events.tsv");
    if (!audio) return 2;
    int capture=0,failures=0;
    state.sound=[&](const std::string& name){audio<<capture<<'\t'<<name<<'\n';};
    for (const std::string mode:{"idle","punch","charge","headbutt","spin","slap","grab","flurry","run","defend","air","victory"}) {
      state.start();
      state.screen=Screen::Match;
      state.countdown=0;
      auto& a=state.fighters[0];
      auto& b=state.fighters[1];
      const bool solo=mode=="idle" || mode=="run" || mode=="defend" || mode=="air" || mode=="spin";
      float dx=solo?0.f:mode=="grab"?.46f:mode=="slap"?.97f:mode=="headbutt"?.66f:mode=="flurry"?.57f:.63f;
      a.p={-dx,0}; b.p={solo?7.f:dx,0};
      if (mode=="spin" || mode=="air") a.p={-1.35f,4.32f};
      if (mode=="flurry") a.meter=100;
      if (mode=="victory") b.stock=1,b.p.y=-50;
      int n=mode=="charge"?306:mode=="flurry"?285:mode=="spin"?104:mode=="victory"?54:80;
      bool rose=false,held=false,guard=false,roll=false,kick=false;
      int power=0;
      for (int j=0;j<n;++j) {
        std::array<Input,8> in{};
        if (mode=="punch") in[0].special=j==6;
        if (mode=="charge") in[0].special=j>=6 && j<263;
        if (mode=="headbutt" && j==6) in[0].special=true,in[0].x=1;
        if (mode=="spin" && j==4)in[0].jump=true;
        if (mode=="spin" && j==6) in[0].special=true,in[0].y=1;
        if (mode=="slap" && j==6) in[0].special=true,in[0].y=-1;
        if (mode=="grab") {
          in[0].grab=j==6;
          in[0].attack=j==18;
          if (j==29) in[0].y=1;
        }
        if (mode=="flurry") in[0].signature=j==6;
        if (mode=="run" && j<62) in[0].x=1,in[0].walk=j<28;
        if (mode=="defend") {
          in[0].shield=(j>=6 && j<29) || j==37;
          if (j==37) in[0].x=1;
        }
        if (mode=="air") {
          in[0].jump=j>=6 && j<24;
          if (j==21) in[0].attack=true,in[0].x=-1;
        }
        state.step(in);
        rose|=a.recovered && a.p.y>5.82f;
        held|=a.caught==1;
        power=std::max(power,a.charge);
        guard|=a.shield;
        roll|=a.action==PlatformFight::Action::Dodge;
        kick|=a.action==PlatformFight::Action::Air && a.variant==2;
        state.view_width=mode=="idle"?3.85f:mode=="spin"?6.3f:solo?5.f:6.4f;
        state.camera={solo?a.p.x:std::clamp((a.p.x+b.p.x)*.5f,-.9f,.9f),1.73f+(solo?a.p.y:0.f)};
        char path[96];
        std::snprintf(path,sizeof(path),"frame_%04d",capture++);
        if (!shot(path,false,false,mode!="victory")) return 2;
        if (j==23 && mode!="victory" && !shot(mode+"_angle",false,true,true)) return 2;
      }
      const bool bad=(mode=="punch" && b.percent!=10) || (mode=="charge" && (power!=240 || b.percent!=28)) ||
        (mode=="headbutt" && b.percent!=10) || (mode=="spin" && !rose) || (mode=="slap" && b.percent!=14) ||
        (mode=="grab" && (!held || std::abs(b.percent-10.6f)>.01f)) || (mode=="flurry" && (a.hits!=33 || std::abs(b.percent-61.9f)>.01f || a.meter!=0)) ||
        (mode=="defend" && (!guard || !roll)) || (mode=="air" && !kick) ||
        (mode=="victory" && (state.screen!=Screen::Results || state.winner!=0));
      failures+=bad;
      std::printf("%s DK %s end=%d hits=%d damage=%.1f charge=%d\n",bad?"FAIL":"PASS",mode.c_str(),capture,a.hits,b.percent,power);
    }
    state.sound={};
    return failures?1:0;
  }
  if (fixture=="mario") {
    using PlatformFight::Input;
    if (state.profiles.empty() || !state.profiles.front().mario) return 2;
    const auto stage=std::find_if(state.arenas.begin(),state.arenas.end(),[](const auto& a){return a.id=="observatory";});
    if (stage==state.arenas.end()) return 2;
    state.arena=int(stage-state.arenas.begin());
    state.rules.cpus=1;
    state.rules.hazards=state.rules.items=false;
    int capture=0;
    std::ofstream audio(dir+"/events.tsv");
    if (!audio) return 2;
    state.sound=[&](const std::string& cue){audio<<capture<<"\t"<<cue<<"\n";};
    for (const std::string mode:{"stance","combo","ember","cape","recovery","spray","throw","signature","footwork","guard","jump"}) {
      state.start();
      state.screen=Screen::Match;
      state.countdown=0;
      auto& a=state.fighters[0];
      auto& b=state.fighters[1];
      const bool solo=mode=="stance" || mode=="recovery" || mode=="footwork" || mode=="guard" || mode=="jump";
      float dx=solo?0.f:mode=="combo"?.44f:mode=="throw"?.39f:1.8f;
      a.p={-dx,0};
      b.p={solo?7.f:dx,0};
      if (mode=="signature") a.meter=100;
      bool reflected=false,charged=false,caught=false,rose=false;
      int n=mode=="recovery"?116:mode=="spray"?104:mode=="stance"?62:84;
      for (int j=0;j<n;++j) {
        std::array<Input,8> in{};
        if (mode=="combo") {
          in[0].attack=j==8 || j==34 || j==60;
          if (j>28 && b.p.x-a.p.x>1.05f) in[0].x=1;
        }
        if (mode=="ember" || mode=="cape") in[0].special=j==7;
        if (mode=="cape" && j==18) in[1].x=-1, in[1].special=true;
        if (mode=="recovery" && j==8) in[0].special=true,in[0].y=1;
        if (mode=="spray" && j>=5 && j<59) in[0].special=true,in[0].y=-1;
        if (mode=="throw") {
          in[0].grab=j==9;
          in[0].attack=j==20;
          if (j==30) in[0].x=1;
        }
        if (mode=="signature") in[0].signature=j==6;
        if (mode=="footwork" && j<65) in[0].x=1,in[0].walk=j<31;
        if (mode=="guard") {
          in[0].shield=(j>=7 && j<30) || j==41;
          if (j==41) in[0].x=1;
        }
        if (mode=="jump") {
          in[0].jump=j>=6 && j<24;
          if (j==21) in[0].attack=true,in[0].x=-1;
        }
        state.step(in);
        caught|=a.caught==1;
        rose|=a.recovered && a.p.y>1.5f;
        for (const auto& o:state.objects) {
          reflected|=o.reflections>0 && o.owner==1;
          charged|=o.kind==PlatformFight::Object::Kind::Spray && o.pressure>.8f;
        }
        state.view_width=mode=="stance"?3.9f:mode=="recovery"?6.3f:(dx<1.f?5.6f:7.2f);
        state.camera={solo?a.p.x:std::clamp((a.p.x+b.p.x)*.5f,-.9f,.9f),
                      1.73f+((mode=="recovery" || mode=="jump")?a.p.y*.82f:0.f)};
        char path[96];
        std::snprintf(path,sizeof(path),"frame_%04d",capture++);
        if (!shot(path,false,false,true)) return 2;
        if (j==30 && !shot(mode+"_angle",false,true,true)) return 2;
      }
      std::printf("f01 %s frames=%d end=%d damage=%.1f/%.1f reflected=%d charged=%d caught=%d rose=%d\n",
                  mode.c_str(),n,capture,a.percent,b.percent,reflected,charged,caught,rose);
      if ((mode=="ember" && b.percent<=0) || (mode=="cape" && (!reflected || a.percent<=0)) ||
          (mode=="recovery" && !rose) || (mode=="spray" && (!charged || b.p.x<=dx || b.percent!=0)) ||
          (mode=="throw" && (!caught || b.percent<=2)) || (mode=="signature" && (a.meter!=0 || b.percent<=0))) return 2;
    }
    state.sound={};
    return 0;
  }
  auto point=[&](float x,float y, bool focused=true) {
    input.mouse_x=x; input.mouse_y=y;
    PlatformFight::pointer(game,input,focused);
  };
  auto click=[&](float x,float y) {
    input.mouse_x=x; input.mouse_y=y; input.mouse_buttons=1;
    PlatformFight::pointer(game,input,true);
    input.mouse_buttons=0;
    PlatformFight::pointer(game,input,true);
  };
  auto press=[&](int key) {
    input.keys[key]=1;
    game.physics(1.f/60);
    input.keys[key]=0;
    game.physics(1.f/60);
  };
#include "orehagora_proof.inc"
#include "ctho_proof.inc"
#include "ladylimee_proof.inc"
#include "teqy_proof.inc"
#include "boni_proof.inc"
#include "pvs_proof.inc"
#include "kei_proof.inc"
#include "bee_proof.inc"
#include "tiger_proof.inc"
#include "fighter_pad_proof.inc"
#include "fighter_feedback_sim.inc"
  if (!observatory && !shot("title",true)) return 2;
  click(155,336);
  if (state.screen!=Screen::Keys || (!observatory && !shot("keys",true))) return 2;
  click(321,442);
  click(158,267);
  if (state.screen!=Screen::Rules || (!observatory && !shot("rules",true))) return 2;
  if (rules_only) {
    auto require=[](bool success,const char* message) {
      if (!success) throw std::runtime_error(message);
    };
    try {
      const auto manifest=read_json(res_path("res://assets/games/smash_bros_ultimate/ui/approved/manifest.json"));
      const auto& rows=manifest.at("screens").at("versus_setup").at("setting_rows");
      const auto& cpu=rows.at(0);
      const auto& difficulty=rows.at(1);
      auto move_to_row=[&](const json& row) {
        const auto& bounds=row.at("row_bounds_xyxy");
        point(bounds.at(0).get<float>()+20,(bounds.at(1).get<float>()+bounds.at(3).get<float>())/2);
      };
      auto arrow=[&](const json& row,const char* direction) {
        const auto& position=row.at(direction);
        click(position.at(0).get<float>(),position.at(1).get<float>());
      };
      auto cpu_pixels=[&](const char* region="row_bounds_xyxy") {
        const auto& bounds=cpu.at(region);
        std::vector<uint8_t> pixels;
        for (int y=bounds.at(1);y<bounds.at(3).get<int>();++y) {
          const auto base=image.begin()+(h-1-y)*w*4;
          pixels.insert(pixels.end(),base+bounds.at(0).get<int>()*4,base+bounds.at(2).get<int>()*4);
        }
        return pixels;
      };
      const int start_cpu=state.rules.cpus, start_level=state.levels[1];
      move_to_row(cpu);
      const int cpu_focus=state.selected;
      require(shot("rules_cpu_hover",true),"could not capture hovered CPU row");
      const auto hovered=cpu_pixels();
      const auto hovered_label=cpu_pixels("label_bounds_xyxy");
      move_to_row(difficulty);
      const int difficulty_focus=state.selected;
      require(difficulty_focus!=cpu_focus,"hover did not move focus to Difficulty");
      require(shot("rules_cpu_unfocused",true) && cpu_pixels()!=hovered,"CPU row showed no focus change");
      require(cpu_pixels("label_bounds_xyxy")==hovered_label,"CPU label changed appearance when focus moved");
      press(SDL_SCANCODE_UP);
      require(state.selected==cpu_focus && shot("rules_cpu_keyboard",true) && cpu_pixels()==hovered,
              "keyboard CPU focus rendered differently from mouse hover");
      press(SDL_SCANCODE_DOWN);
      require(state.selected==difficulty_focus,"keyboard did not restore Difficulty focus");
      point(22,82);
      require(state.selected==difficulty_focus,"moving off the controls reset mouse focus");
      point(-1,-1,false);
      require(state.selected==difficulty_focus,"window focus loss reset the selected row");
      press(SDL_SCANCODE_RIGHT);
      require(state.levels[1]==start_level%9+1 && state.rules.cpus==start_cpu,"keyboard Right did not increment Difficulty");
      press(491); // Controller left on the worker input range.
      require(state.levels[1]==start_level && state.rules.cpus==start_cpu,"controller Left did not decrement Difficulty");

      move_to_row(difficulty);
      move_to_row(cpu);
      point(22,82);
      require(state.selected==cpu_focus && shot("rules_cpu_pointer_out",true) && cpu_pixels()==hovered,
              "moving off the menu changed the hovered CPU row's focus appearance");
      arrow(cpu,"increment_center_xy");
      require(state.rules.cpus==start_cpu%7+1,"mouse right arrow did not increment CPU count");
      arrow(cpu,"decrement_center_xy");
      require(state.rules.cpus==start_cpu,"mouse left arrow did not decrement CPU count");
      press(490); // Controller right.
      require(state.rules.cpus==start_cpu%7+1,"controller Right did not increment CPU count");
      press(SDL_SCANCODE_LEFT);
      require(state.rules.cpus==start_cpu,"keyboard Left did not decrement CPU count");
      std::printf("PASS Versus Setup arrow clicks, keyboard and controller values, off-hover focus and matching native row rendering\n");
      return 0;
    } catch (const std::exception& e) {
      std::fprintf(stderr,"FAIL Versus Setup: %s\n",e.what());
      return 2;
    }
  }
  if (!observatory) {
    click(539,109); // increment CPU seats through the rendered right arrow.
    if (state.rules.cpus!=2) return 2;
  }
  click(515,432);
  if (state.screen!=Screen::Arena || (!observatory && !shot("arenas",true))) return 2;
  if(eight){
    if(state.arenas.size()!=8)return std::puts("Eight arenas not installed"),2;
    if(!play){
      if(!shot("lineup",true))return 2;
      for(int slot=0;slot<8;slot++){
        click(91+slot%4*155,164+slot/4*151);
        if(state.arena!=slot||state.selected!=slot||!shot("card_"+std::to_string(slot+1),true))
          return std::printf("Slot %d not reachable\n",slot),2;
      }
      point(170,165);
      if(state.selected!=7)return std::puts("Gutter took focus"),2;
      press(SDL_SCANCODE_UP);
      if(state.selected!=3)return std::puts("Up failed"),2;
      press(SDL_SCANCODE_LEFT);
      if(state.selected!=2)return std::puts("Left failed"),2;
      press(493);
      if(state.selected!=6)return std::puts("Controller down failed"),2;
      press(490);
      if(state.selected!=7)return std::puts("Controller right failed"),2;
      press(494);
      if(state.arena!=7)return std::puts("Controller selection failed"),2;
      press(SDL_SCANCODE_DOWN);
      if(state.selected!=9||!shot("confirm_focus",true))return 2;
      press(491);
      if(state.selected!=8||!shot("back_focus",true))return 2;
      press(490);
      if(state.selected!=9)return 2;
      std::puts("PASS 4x2 card hits, gutter, keyboard, controller and both footer targets");
    }
  }else click(state.arenas.size()==8?402:317,150);
  if(!eight||!play)click(480,432);
  if (observatory) {
    if(!eight || !play){
    if (state.arenas[state.arena].id!=((ovation||eight)?"ovation":canopy?"canopy":crucible?"crucible":sunbell?"sunbell":frost?"frostbreak":redline?"redline":koi?"koi_hollow":halo?"sunken_halo":"observatory") || state.screen!=Screen::Roster) return 2;
    if (fixture=="fighter_play" && state.profiles.size()>1) {
      click(111,92); click(211,455); click(51,92); click(211,455);
      if (state.choices[0]!=1 || state.choices[1]!=0) return 2;
    } else {
      if (state.roster.size()>1) click(138,455);
      click(state.profiles.size()==1 ? 51 : 171,92);
    }
    click(578,438);
    if (state.screen!=Screen::Loading) return 2;
    }
    if (play) {
      auto* window=SDL_GL_GetCurrentWindow();
      const auto blit=reinterpret_cast<PFNGLBLITFRAMEBUFFERPROC>(SDL_GL_GetProcAddress("glBlitFramebuffer"));
      if (!window || !blit) return 2;
      SDL_SetWindowTitle(window,eight?"Competitive Eight - Ore":ovation?"Ovation - Ore Preview":canopy?"Canopy - Ore Preview":crucible?"Crucible - Ore Preview":sunbell?"Sunbell - Ore Preview":frost?"Frostbreak - Ore Preview":redline?"Redline - Ore Preview":koi?"Koi Hollow - Ore Preview":halo?"Sunken Halo - Ore Preview":"Skyglass Observatory - Ore Preview");
      SDL_SetWindowSize(window,w,h);
      SDL_ShowWindow(window);
      uint64_t tick=SDL_GetTicksNS();
      constexpr uint64_t period=1'000'000'000/60;
      for (;;) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
          if (event.type==SDL_EVENT_QUIT || event.type==SDL_EVENT_WINDOW_CLOSE_REQUESTED) return 0;
          if (event.type==SDL_EVENT_KEY_DOWN && !event.key.repeat) {
            if (!PlatformFight::key_event(game,event.key.scancode) && event.key.scancode==SDL_SCANCODE_ESCAPE)
              PlatformFight::escape(game);
          }
        }
        const bool focused=SDL_GetWindowFlags(window)&SDL_WINDOW_INPUT_FOCUS;
        int key_count=0;
        const bool* keys=SDL_GetKeyboardState(&key_count);
        for (int i=0;i<std::min(key_count,512);++i) input.keys[i]=focused && keys[i];
        const auto mouse=SDL_GetMouseState(&input.mouse_x,&input.mouse_y);
        input.mouse_buttons=(mouse&SDL_BUTTON_LMASK?1:0) | (mouse&SDL_BUTTON_RMASK?4:0);
        PlatformFight::pointer(game,input,focused);
        const auto now=SDL_GetTicksNS();
        if (now-tick>period*5) tick=now-period;
        while (now-tick>=period) {
          game.physics(1.f/60);
          tick+=period;
        }
        frame();
        hud_draw(game,image.data(),w,h,{input.mouse_x,input.mouse_y});
        glBindTexture(GL_TEXTURE_2D,target.tex);
        glTexSubImage2D(GL_TEXTURE_2D,0,0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,image.data());
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER,0);
        glDisable(GL_SCISSOR_TEST);
        int px=0,py=0;
        SDL_GetWindowSizeInPixels(window,&px,&py);
        blit(0,0,w,h,0,0,px,py,GL_COLOR_BUFFER_BIT,GL_NEAREST);
        SDL_GL_SwapWindow(window);
        SDL_Delay(12);
      }
    }
    for (int i=0;i<290;++i) game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.countdown || state.fighters.size()!=2) return 2;
    if(eight){
      for(int i=7;i>=0;--i){
        state.arena=i;
        state.start();
        for(int j=0;j<290;j++)game.physics(1.f/60);
        if(state.screen!=Screen::Match || state.countdown || !shot(state.arenas[i].id,true))return 2;
        std::printf("PASS %s\n",state.arenas[i].id.c_str());
      }
      return 0;
    }
    if (halo || koi || redline || frost || sunbell || crucible || canopy || ovation) {
      const std::string prefix=fixture;
      if (!shot(prefix+"_clean",false,false,true)) return 2;
      if (!shot(prefix+"_gameplay",true) || !shot(prefix+"_inspection",false,true)) return 2;
      const auto ticks=state.ticks;
      const bool reduced=state.reduce_motion;
      state.reduce_motion=false;
      if (!shot(prefix+"_start")) return 2;
      if (redline) {
        state.ticks=ticks+8;
        if (!shot("redline_turn",false,false,true)) return 2;
        state.ticks=ticks;
      }
      state.ticks+=360;
      if (!shot(prefix+"_drift")) return 2;
      state.reduce_motion=true;
      if (!shot(prefix+"_still")) return 2;
      state.ticks=ticks;
      if (!shot(prefix+"_still_again")) return 2;
      state.reduce_motion=reduced;
    } else if (!shot("observatory_gameplay",true) || !shot("observatory_inspection",false,true)) return 2;
    const auto& arena = state.arenas[state.arena];
    if (arena.hazard!=0 || arena.ground.size()!=(crucible?27:sunbell?2:1) || arena.shelves.size()!=(ovation?2:canopy?4:crucible?0:sunbell?1:redline?0:koi?1:halo?2:3)) return 2;
    auto lands_on = [&](const PlatformFight::Surface& floor, float x) {
      auto& fighter=state.fighters[0];
      fighter.p={x,floor.y+.4f};
      fighter.v={0,-5};
      fighter.launch={};
      fighter.grounded=false;
      for (int i=0;i<12;++i) state.step({});
      return fighter.grounded && std::abs(fighter.p.y-floor.y)<.001f;
    };
    state.freeze=0;
    state.fighters[1].p.x=-7.8f;
    for (const auto& floor : arena.shelves) {
      if (!lands_on(floor,floor.left+.12f) || !lands_on(floor,floor.right-.12f)) return 2;
    }
    if(ovation){
      auto& actor=state.fighters[0];
      const auto saved=actor;
      std::array<PlatformFight::Input,8> in{};
      for(int side:{-1,1}){
        state.fighters[1].p={-side*5.f,0};
        for(float pos:{5.92f,6.14f,6.32f}){
          actor=saved;
          if(!lands_on(arena.ground[0],side*pos))return std::puts("Deck failed"),2;
          for(int leg:{1,-1}){
            for(int j=0;j<60;j++){
              in[0].jump=j<16;
              in[0].x=j<22?side*leg:0;
              state.step(in);
            }
            in[0]={};
            if(!actor.grounded||std::abs(actor.p.y-(leg>0?.65f:0.f))>.005f)
              return std::printf("Wing route failed dir=%d leg=%d from %.2f x=%.3f y=%.3f\n",side,leg,pos,actor.p.x,actor.p.y),2;
          }
        }
        actor=saved;
        if(!lands_on(arena.shelves[side>0?1:0],side*8.18f))return 2;
        in[0].jump=true;in[0].y=-1;state.step(in);in[0]={};
        for(int j=0;j<25;j++)state.step({});
        if(actor.grounded||actor.p.y>-.45f)return std::puts("Wing drop blocked"),2;
        actor=saved;actor.p={side*6.93f,1.15f};actor.grounded=false;actor.v={0,-4};
        for(int j=0;j<17;j++)state.step({});
        if(actor.grounded||actor.hang||actor.p.y>=0)return std::puts("Gap blocked"),2;
        actor=saved;actor.p={side*7.f,-.61f*state.profiles[actor.profile].height};actor.grounded=false;actor.v={0,-1};
        in[0].x=-side;state.step(in);
        if(actor.hang!=side)return std::puts("Wing recovery grab failed"),2;
        for(int j=0;j<26;j++)state.step(in);
        in[0]={};
        if(actor.hang||!actor.grounded)return std::puts("Wing recovery climb failed"),2;
      }
      std::puts("PASS Ovation match, four pad ends, 6 out-and-back wing jumps, drops, open gaps, both catches and climbs");
      return 0;
    }
    if(canopy){
      auto& actor=state.fighters[0];
      const auto saved=actor;
      std::array<PlatformFight::Input,8> in{};
      auto jump=[&](float y){
        in[0].jump=true;
        float peak=actor.p.y;
        for(int j=0;j<57;j++){state.step(in);peak=std::max(peak,actor.p.y);}
        state.step({});in[0]={};
        return actor.grounded && std::abs(actor.p.y-y)<.005f && peak>y+.1f;
      };
      auto drop=[&](float y){
        in[0].jump=true;in[0].y=-1;state.step(in);in[0]={};
        for(int j=0;j<32;j++)state.step({});
        return actor.grounded && std::abs(actor.p.y-y)<.005f;
      };
      for(int side:{-1,1}){
        state.fighters[1].p={-side*6.f,0};
        for(float x:{4.47f,4.68f,4.88f}){
          actor=saved;
          if(!lands_on(arena.ground.front(),side*x) || !jump(2) || !jump(4))
            return std::printf("Tier ascent failed x=%.2f y=%.3f\n",actor.p.x,actor.p.y),2;
          if(!drop(2)||!drop(0))return std::puts("Tier descent failed"),2;
        }
        actor=saved;
        if(!lands_on(arena.ground[0],side*7.57f))return 2;
        actor.p={side*8.f,-.61f*state.profiles[actor.profile].height};actor.grounded=false;actor.v={0,-1};
        in[0].x=-side;state.step(in);
        if(actor.hang!=side)return std::puts("Log edge failed"),2;
        for(int j=0;j<26;j++)state.step(in);
        if(actor.hang||!actor.grounded)return std::puts("Log climb failed"),2;
        in[0]={};
        actor=saved;
        if(!lands_on(arena.ground[0],side*.88f)||!jump(0))return std::puts("Center blocked"),2;
        actor=saved;actor.p={side*.88f,4.65f};actor.v={0,-4};actor.grounded=false;
        for(int j=0;j<42;j++)state.step({});
        if(!actor.grounded||std::abs(actor.p.y)>.01f)return std::puts("Center fall blocked"),2;
      }
      std::puts("PASS Canopy match, 8 shelf endpoints, 6 two-tier ordinary jump and drop routes, center jumps and 4.65 falls, both deck ends and ledge recoveries");
      return 0;
    }
    if (crucible) {
      auto& actor=state.fighters[0];
      const auto initial=actor;
      for(const auto& ramp:arena.ground)
        if(std::abs(ramp.end_y-ramp.y)>.59f*(ramp.right-ramp.left))return std::puts("Ramp too steep"),2;
      auto height=[&](float x){
        for (const auto& f: arena.ground) if(x>=f.left && x<=f.right)
          return f.y+(f.end_y-f.y)*(x-f.left)/(f.right-f.left);
        return -100.f;
      };
      for(int side:{-1,1}) {
        state.fighters[1].p.x=0;
        state.fighters[1].p.y=7;
        actor=initial;
        actor.p={side*8.48f,1.55f}; actor.grounded=true; actor.v={}; actor.launch={};
        std::array<PlatformFight::Input,8> keys{};
        keys[0].x=-side;
        for(int i=0;i<230 && side*actor.p.x> -8.24f;++i){
          state.fighters[1].p={0,6};state.fighters[1].v={};
          state.step(keys);
          if(!actor.grounded || std::abs(height(actor.p.x)-actor.p.y)>.002f)
            return std::printf("Lost slope at %.3f %.3f\n",actor.p.x,actor.p.y),2;
        }
        if(side*actor.p.x> -8.24f)return std::puts("Stuck on slope"),2;
        state.fighters[1].p={0,0};
        for(auto& f:arena.ground){
          actor=initial;actor.p={(f.left+f.right)*.5f,(f.y+f.end_y)*.5f+.47f};
          actor.v={0,-5};actor.grounded=false;actor.launch={};
          for(int j=0;j<10;j++)state.step({});
          if(!actor.grounded || std::abs(actor.p.y-height(actor.p.x))>.002f)return std::puts("Segment landing failed"),2;
        }
        actor=initial;actor.p={side*6.f,height(side*6.f)};actor.grounded=true;actor.v={};actor.launch={};
        keys[0]={};keys[0].jump=true;
        for(int j=0;j<60;j++) {
          state.step(keys);
          if(j==15 && actor.p.y<1.5f)return std::puts("Ramp jump failed"),2;
        }
        if(!actor.grounded)return 2;
        actor=initial; actor.p={side*9.3f,1.55f-.61f*state.profiles[actor.profile].height};
        actor.v={0,-1};actor.launch={};actor.grounded=false;
        keys[0]={};keys[0].x=-side;state.step(keys);
        if(actor.hang!=side)return std::puts("Ramp ledge failed"),2;
        for(int j=0;j<22;j++)state.step(keys);
        if(actor.hang || !actor.grounded)return std::puts("Ramp climb failed"),2;
        actor=initial;actor.grounded=false;actor.p={side*10.f,.78f};actor.v={0,-2};
        actor.air_jumps=1;actor.offstage=40;actor.prev={};
        const auto bot=state.bot(0);
        if(bot.x!=-side || !bot.jump)return std::puts("Raised ledge CPU failed"),2;
        actor=initial;actor.p={side*8.19f,1.55f};actor.grounded=false;actor.launch={side*14.f,7};actor.v={};
        for(int j=0;j<11;j++)state.step({});
        if(actor.grounded || actor.p.x*side<=9.f)return std::puts("Launch blocked"),2;
        actor=initial;actor.p={0,0};actor.grounded=true;
        for (int mode:{0,1,2}) {
          // At 7.37 the next tick crosses a ramp join. Keep both fighters away.
          PlatformFight::Object ember{};
          ember.kind=PlatformFight::Object::Kind::Ember;ember.life=40;ember.owner=0;
          ember.p={side*7.37f,height(side*7.37f)+(mode==2?-.4f:.15f)};
          ember.v={side*(mode==1?-7.2f:7.2f),-2.4f};
          state.objects={ember};state.step({});
          if(state.objects.empty())return std::puts("Missing ember"),2;
          const auto& o=state.objects.front();
          if ((o.v.y>0)!=(mode==0) || (mode==0 && std::abs(o.p.y-height(o.p.x)-.14f)>.002f))
            return std::printf("Crucible ember failed %d %d\n",side,mode),2;
          state.objects.clear();
        }
      }
      std::puts("PASS Crucible match, 27 segment landings, uninterrupted runs both ways, jumps, raised ledge catches and climbs, CPU recovery, outward launch, uphill ember bounce, downhill and below-deck exclusions");
      return 0;
    }
    if (sunbell) {
      auto& actor=state.fighters[0];
      const auto checkpoint=actor;
      for (int side:{-1,1}) {
        state.fighters[1].p.x=-side*6.f;
        const auto& roof=arena.ground[side>0?1:0];
        for (int sign:{-1,1}) {
          const float x=sign<0?roof.left:roof.right;
          actor=checkpoint;
          if (!lands_on(roof,x-sign*.12f)) return std::puts("Roof endpoint failed"),2;
          actor.p={x+sign*.3f,-.61f*state.profiles[actor.profile].height};
          actor.v={0,-1}; actor.grounded=false;
          std::array<PlatformFight::Input,8> controls{};
          controls[0].x=-sign; state.step(controls);
          if(actor.hang!=sign || std::abs(actor.p.x-x)>.01f)
            return std::printf("Ledge catch at %f failed\n",x),2;
          state.step({});
          if(std::abs(actor.p.x-x)>.01f) return std::puts("Ledge moved"),2;
          for(int j=0;j<24;j++)state.step(controls);
          if(actor.hang || !actor.grounded || actor.p.x*side<.85f)
            return std::printf("Climb failed %f %f\n",x,actor.p.x),2;
        }
        actor=checkpoint;
        if(!lands_on(roof,side*1.24f))return 2;
        std::array<PlatformFight::Input,8> controls{};
        controls[0].jump=true;
        for(int j=0;j<40;j++)state.step(controls);
        if(!actor.grounded || std::abs(actor.p.y-2.f)>.01f)return std::puts("Center shelf jump failed"),2;
        state.step({});
        controls[0].y=-1;state.step(controls);
        for(int j=0;j<31;j++)state.step({});
        if(!actor.grounded || std::abs(actor.p.y)>.01f)return std::puts("Shelf drop failed"),2;
        for(int runup:{0,14}) {
          actor=checkpoint;
          if(!lands_on(roof,side*(runup?2.62f:2.f)))return 2;
          controls[0]={};
          controls[0].x=-side;
          for(int j=0;j<runup;j++)state.step(controls);
          controls[0].jump=true;
          bool shelf=false, airborne=false;
          int landed=0;
          for(int j=0;j<100;j++){
            controls[0].x=actor.p.x*side>-1.9f?-side:0;
            state.step(controls);
            airborne|=!actor.grounded;
            shelf|=actor.grounded && actor.p.y>1.99f;
            if(j==61)std::printf("Sunbell side=%d runup=%d frame62 x=%.3f y=%.3f grounded=%d\n",side,runup,actor.p.x,actor.p.y,int(actor.grounded));
            if(!landed && airborne && actor.grounded && actor.p.x*side<=-.85f && std::abs(actor.p.y)<.01f)landed=j+1;
          }
          std::printf("Sunbell side=%d runup=%d shelf=%d roof landing frame=%d\n",side,runup,int(shelf),landed);
          if(!landed || actor.hang || !actor.grounded || actor.p.x*side>-.85f || std::abs(actor.p.y)>.01f)
            return std::puts("Jump across gap failed"),2;
        }
      }
      actor=checkpoint;actor.p={0,.22f};actor.grounded=false;actor.v={0,-1};actor.launch={};
      for(int j=0;j<24;j++)state.step({});
      if(actor.grounded || actor.p.y>-.7f || actor.hang)return std::puts("Gap blocked"),2;
      std::puts("PASS Sunbell menu to match, four endpoint landings, grabs and climbs, jumps to center and across, drops and open center gap");
      return 0;
    }
    if (!lands_on(arena.ground.front(),arena.ground.front().right-.12f)) return 2;
    auto& fighter=state.fighters[0];
    const float jump_y=fighter.p.y;
    press(SDL_SCANCODE_LALT);
    for (int i=0;i<8;++i) game.physics(1.f/60);
    if (fighter.p.y<jump_y+.5f) return 2;
    if (halo || koi || redline || frost || sunbell || crucible || canopy || ovation) {
      state.fighters[1].p.x=0;
      if (!lands_on(arena.ground.front(),arena.ground.front().left+.12f)) return 2;
      for (int side : {-1,1}) {
        if (!lands_on(arena.ground.front(),(koi?1.45f:4.2f)*side)) return 2;
        std::array<PlatformFight::Input,8> controls{};
        controls[0].jump=true;
        if (redline) {
          for (int i=0;i<16;i++) state.step(controls);
          if (fighter.p.y<1.5f) return std::puts("Wing jump failed"),2;
          for (int i=0;i<44;i++) state.step({});
          if (!fighter.grounded || std::abs(fighter.p.y)>.01f) return std::puts("Wing landing failed"),2;
        } else {
        for (int i=0;i<40;i++) state.step(controls);
        if (!fighter.grounded || std::abs(fighter.p.y-arena.shelves.front().y)>.01f) return std::puts("Shelf jump failed"),2;
        state.step({});
        controls[0].y=-1;
        state.step(controls);
        for (int i=0;i<30;i++) state.step({});
        if (!fighter.grounded || std::abs(fighter.p.y)>.01f) return std::puts("Shelf drop failed"),2;
        }
        if (frost) {
          state.fighters[1].p.x=-6.f*side;
          if (!lands_on(arena.shelves[side>0?1:0],side*3.38f)) return 2;
          controls[0]={};
          controls[0].jump=true;
          for (int i=0;i<42;++i) {
            controls[0].x=fighter.p.x*side>1.63f?-side:0;
            state.step(controls);
          }
          if (!fighter.grounded || std::abs(fighter.p.y-arena.shelves[2].y)>.01f)
            return std::printf("Top shelf jump failed %f %f\n",fighter.p.x,fighter.p.y),2;
          state.step({});
          controls[0]={}; controls[0].jump=true; controls[0].y=-1; state.step(controls);
          for (int i=0;i<48;++i) state.step({});
          if (!fighter.grounded || std::abs(fighter.p.y)>.01f) return std::puts("Top shelf drop failed"),2;
          state.fighters[1].p.x=0;
        }
        fighter.p={side*(arena.ground.front().right+.3f),-.61f*state.profiles[fighter.profile].height};
        fighter.grounded=false;
        fighter.v={0,-1};
        controls[0]={};
        controls[0].x=-side;
        state.step(controls);
        if (fighter.hang!=side) return std::puts("Ledge catch failed"),2;
        for (int i=0;i<45;i++) state.step(controls);
        if (fighter.hang || !fighter.grounded) return std::puts("Ledge climb failed"),2;
      }
      if (frost) std::puts("PASS both side shelves to top by normal jump and drop to deck");
      if (redline) std::puts("PASS flat wing, no shelves, normal jumps and both ledge catches and climbs");
      else std::puts("PASS normal jump onto shelf from both sides, drop-through, left and right ledge recovery");
      std::printf("PASS %s menu to match, deck edges, jump, motion and inspection captures\n",arena.id.c_str());
    } else std::printf("PASS Observatory normal menu-to-match input, stable ground and three shelf landings, jump and two native viewpoints\n");
    return 0;
  }
  if (state.screen!=Screen::Roster || !shot("roster_page_1",true)) return 2;
  const bool full_roster=state.profiles.size()>=89 && state.roster.size()==89;
  std::vector<size_t> wrong_tiles;
  if (state.roster.size()==1) {
    if (state.profiles.size()!=1 || state.roster.front().profile!=0 ||
        state.roster.front().name!="Mario" || state.profiles.front().id!="f01") return 2;
    click(51,92);
    click(110,92);
    press(SDL_SCANCODE_PAGEDOWN);
    if (state.roster_page!=0 || state.roster_starters ||
        std::any_of(state.choices.begin(),state.choices.end(),[](int i){return i!=0;})) return 2;
    click(578,438);
    std::puts("PASS single Mario roster, blank tile, paging and all seat choices");
  } else if (!state.roster.empty()) {
    std::set<std::string> roster_ids;
    auto expected_choices=state.choices;
    if (state.roster.size()!=89 || state.roster_page!=0) return 2;
    size_t longest=0;
    for (size_t index=0;index<state.roster.size();++index) {
      const auto& entry=state.roster[index];
      if (entry.name.empty() || entry.profile < -1 || entry.profile >= int(state.profiles.size()) || !roster_ids.insert(entry.id).second) return 2;
      if (entry.name.size()>state.roster[longest].name.size()) longest=index;
      if (state.roster[index].profile >= 0) expected_choices[state.edit_seat] = state.roster[index].profile;
      click(51.f+59.f*(index%10),92.f+37.f*(index/10));
      if (state.selected!=int(index) || state.choices!=expected_choices)
        return full_roster?(std::printf("FAIL roster89 tile=%zu id=%s was not selected\n",index,entry.id.c_str()),2):2;
      if (full_roster && (entry.profile<0 || state.choices[state.edit_seat]!=entry.profile || state.profiles[entry.profile].id!=entry.id))
        wrong_tiles.push_back(index);
    }
    click(584,391); // unoccupied 90th grid position
    if (state.selected!=88 || state.choices!=expected_choices || !shot("roster_last",true)) return 2;
    if (state.roster[longest].profile >= 0) expected_choices[state.edit_seat] = state.roster[longest].profile;
    click(51.f+59.f*(longest%10),92.f+37.f*(longest/10));
    if (state.choices!=expected_choices || !shot("roster_longest",true)) return 2;
    click(476,455);
    if (state.roster_page!=1 || state.roster.size()!=89 || !shot("roster_page_2",true)) return 2;
    if (!state.custom_roster.empty() && state.custom_roster.front().profile>=0)
      expected_choices[state.edit_seat]=state.custom_roster.front().profile;
    click(51,92);
    if (state.roster_page!=1 || state.screen!=Screen::Roster || state.choices!=expected_choices) return 2;
    const auto orehagora=std::find_if(state.custom_roster.begin(),state.custom_roster.end(),[&](const auto& e){
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_orehagora";});
    if (orehagora!=state.custom_roster.end()) {
      const int tile=int(orehagora-state.custom_roster.begin());
      const float tile_x=51.f+59.f*(tile%10), tile_y=92.f+37.f*(tile/10);
      const auto card=res_path("res://assets/games/smash_bros_ultimate/roster_portraits/cards/"+orehagora->id+".png");
      const int human_seat=state.edit_seat;
      click(tile_x,tile_y);
      if (human_seat!=0 || state.choices[0]!=orehagora->profile || !std::filesystem::is_regular_file(card))
        return std::printf("FAIL c_orehagora human seat card seat=%d choice=%d\n",human_seat,state.choices[0]),2;
      click(150,460);
      if (state.edit_seat!=1 || state.roster_page!=1) return std::printf("FAIL c_orehagora CPU seat seat=%d\n",state.edit_seat),2;
      click(tile_x,tile_y);
      if (state.screen!=Screen::Roster || state.roster_page!=1 || state.choices[1]!=orehagora->profile ||
          state.profiles[state.choices[1]].id!="c_orehagora" || !shot("roster_page_2_cpu",true))
        return std::printf("FAIL c_orehagora CPU seat card choice=%d\n",state.choices[1]),2;
      state.edit_seat=human_seat;
      state.choices=expected_choices;
      click(51,92);
      if (state.edit_seat!=0 || state.choices!=expected_choices) return std::puts("FAIL c_orehagora CPU seat restore"),2;
    }
    press(SDL_SCANCODE_PAGEUP);
    if (state.roster_page!=0) return 2;
    press(500);
    if (state.roster_page!=1) return 2;
    const auto page_choices=state.choices;
    const std::string creator_name="Orehagora";
    const std::string creator_prompt="he's a shadow character uses his shadow powers to navigate and attack. He's a fast paced high skilled character. He must never lose";
    auto type=[&](const std::string& text) {
      for (size_t at=0,n=1;at<text.size();at+=n) {
        for (n=1;at+n<text.size() && (text[at+n]&0xC0)==0x80;++n) {}
        PlatformFight::creator_text(game,text.substr(at,n));
      }
    };
    if (PlatformFight::creator_text(game,"q")) return std::puts("FAIL creator took text outside the Creator screen"),2;
    click(320,433);
    if (state.screen!=Screen::Creator || creator_prompt.size()!=131) return 2;
    if (!PlatformFight::creator_text(game,"")) return std::puts("FAIL creator text was not consumed on the Creator screen"),2;
    type("aaa"+std::string(42,'l'));
    if (state.creator_name!="aaa"+std::string(37,'l') || state.creator_status.find("Name limit reached: 40")==std::string::npos)
      return std::printf("FAIL creator repeated letters or 40 name limit name=%s\n",state.creator_name.c_str()),2;
    for (int i=0;i<40;++i) PlatformFight::key_event(game,SDL_SCANCODE_BACKSPACE);
    if (!state.creator_name.empty()) return 2;
    type(creator_name);
    if (state.creator_name!=creator_name || !state.creator_prompt.empty()) return 2;
    click(210,186);
    type(creator_prompt);
    if (state.screen!=Screen::Creator || state.creator_name.size()!=creator_name.size() || state.creator_name!=creator_name ||
        state.creator_prompt.size()!=131 || state.creator_prompt!=creator_prompt)
      return std::printf("FAIL creator typed counts name=%zu prompt=%zu\n",state.creator_name.size(),state.creator_prompt.size()),2;
    for (size_t tries=0;state.creator_actor!="o_ore";++tries) {
      if (tries>=state.creator_actors.size()+1) return std::puts("FAIL creator Use Model never reached o_ore"),2;
      click(322,375);
    }
    game.physics(1.f/60);
    if (state.creator_count!=131) return std::printf("FAIL creator count %d\n",state.creator_count),2;
    if (!shot("creator",true)) return 2;
    const std::string sample_id="cf_da5404d0635b01c3dd05c87f";
    const auto sample=read_json(res_path("res://work/custom-fighters/requests/"+sample_id+"/request.json"));
    if (sample.is_object() && sample.value("id",json())==sample_id && sample.value("actor",json())=="o_ore" &&
        sample.value("prompt",json())==creator_prompt && sample.value("name",json())==creator_name) {
      click(416,434);
      const auto deadline=SDL_GetTicks()+120000;
      while (state.creator_busy && SDL_GetTicks()<deadline) {
        PlatformFight::pointer(game,input,true);
        game.physics(1.f/60);
        SDL_Delay(16);
      }
      if (state.screen!=Screen::Creator || state.creator_busy || state.creator_request!=sample_id ||
          state.creator_status.find("Reopened")==std::string::npos || state.creator_status.find("pending")!=std::string::npos)
        return std::printf("FAIL creator replay request=%s status=%s\n",state.creator_request.c_str(),state.creator_status.c_str()),2;
      if (!shot("creator_saved",true)) return 2;
    } else std::puts("SKIP creator replay: saved owner sample request with o_ore and the typed prompt is not installed");
    click(210,186);
    type(std::string(19,'x'));
    if (state.creator_prompt!=creator_prompt+std::string(19,'x')) return 2;
    type("y");
    if (state.creator_prompt!=creator_prompt+std::string(19,'x') || state.creator_status.find("Description limit reached: 150")==std::string::npos)
      return std::printf("FAIL creator 150 description limit size=%zu\n",state.creator_prompt.size()),2;
    game.physics(1.f/60);
    if (state.creator_count!=150) return std::printf("FAIL creator count %d\n",state.creator_count),2;
    const std::string creator_png=res_path("res://assets/games/smash_bros_ultimate/ui/custom/creator.png");
    if (std::filesystem::is_regular_file(creator_png)) state.creator_photo=creator_png;
    const bool limits_shot=shot("creator_limits",true);
    state.creator_photo.clear();
    if (!limits_shot) return 2;
    for (int i=0;i<19;++i) PlatformFight::key_event(game,SDL_SCANCODE_BACKSPACE);
    if (state.screen!=Screen::Creator || state.creator_name!=creator_name || state.creator_prompt!=creator_prompt ||
        state.creator_actor!="o_ore") return 2;
    click(183,438);
    if (state.screen!=Screen::Roster || state.roster_page!=1 || state.roster.size()!=89 ||
        state.choices!=page_choices) return 2;
    click(254,460);
    if (state.screen!=Screen::Roster || state.roster_page!=0 || state.roster_starters || state.choices!=page_choices) return 2;
    click(138,455);
    if (!state.roster_starters || !shot("roster_starters",true)) return 2;
    click(171,92);
    if (state.choices[0]!=2) return 2;
    click(578,438);
    std::printf("PASS 89 roster targets, page two with %zu custom fighters via pointer, keyboard and controller, fighter creator name and description typed and back, and starter selection\n",state.custom_roster.size());
  } else {
    click(171,92);
    click(578,438);
  }
  if (state.screen!=Screen::Loading || !shot("loading")) return 2;
  for (int f=0;f<143;f++) game.physics(1.f/60);
  if (!shot("countdown")) return 2;
  for (int f=143;f<252;f++) game.physics(1.f/60);
  for (int f=0;f<90;f++) {
    input.keys[SDL_SCANCODE_D]=f<51;
    input.keys[SDL_SCANCODE_LALT]=f>=3 && f<15;
    input.mouse_buttons=f%15<2?1:0;
    PlatformFight::pointer(game,input,true);
    game.physics(1.f/60);
  }
  if (!shot("match",true)) return 2;
  PlatformFight::escape(game);
  if (state.screen!=Screen::Paused || !shot("pause",true)) return 2;
  const int resume_focus=state.selected;
  press(SDL_SCANCODE_DOWN);
  if (state.selected==resume_focus || !shot("pause_resume_unfocused",true)) return 2;
  click(320,225);
  if (state.screen!=Screen::Camera || !shot("camera",true)) return 2;
  const bool original_framing=state.camera_wide;
  click(375,251);
  if (state.camera_wide==original_framing) return 2;
  click(375,251);
  click(100,450);
  click(320,278);
  if (state.screen!=Screen::Controller || !shot("controller",true)) return 2;
  click(320,455);
  PlatformFight::escape(game);
  // Run the same input route to results by walking off and allowing each stock to revive.
  input.keys[SDL_SCANCODE_D]=1;
  input.keys[SDL_SCANCODE_LALT]=0;
  input.mouse_buttons=0;
  PlatformFight::pointer(game,input,true);
  for (int f=0;f<30000 && state.screen!=Screen::Results;f++) game.physics(1.f/60);
  input.keys[SDL_SCANCODE_D]=0;
  if (state.screen!=Screen::Results || !shot("result_reveal")) return 2;
  if (state.profiles.size()==1 && state.profiles.front().mario && state.winner>=0) {
    for (int i=1;i<=53;++i) {
      game.physics(1.f/60);
      if (i==23 && !shot("winner_jump",true)) return 2;
      if (i==53 && !shot("winner_pose",true)) return 2;
    }
  }
  click(320,430);
  if (state.results || !shot("results",true)) return 2;
  game.ai=false;
  click(115,434);
  if (state.screen!=Screen::Loading) return 2;
  for (int i=0;i<int(state.arenas.size());i++) {
    state.arena=i;
    state.rules.cpus=7;
    for (int fighter=0;fighter<8;fighter++) state.choices[fighter]=fighter % state.profiles.size();
    state.start();
    for(int f=0;f<266;f++) game.physics(1.f/60);
    if (!shot(state.arenas[i].id+"_eight_seats")) return 2;
    game.ai=true;
    state.rules.cpus=1;
    state.rules.minutes=3;
    state.rules.stocks=1;
    state.start();
    for(int f=0;f<16000 && state.screen!=Screen::Results;f++) game.physics(1.f/60);
    if (state.screen!=Screen::Results) return 2;
    std::printf("Native AI %s winner=%d, elapsed=%d, stock losses=%zu\n",state.arenas[i].id.c_str(),state.winner,state.elapsed,state.losses.size());
    game.ai=false;
  }
  if (full_roster) {
    using PlatformFight::Action;
    auto tile_of=[&](int profile) {
      for (size_t i=0;i<state.roster.size();++i) if (state.roster[i].profile==profile) return int(i);
      return -1;
    };
    auto live=[&] {
      for (int f=0;f<400 && (state.screen!=Screen::Match || state.countdown);++f) game.physics(1.f/60);
      return state.screen==Screen::Match && !state.countdown;
    };
    for (size_t tile:wrong_tiles) std::printf("FAIL roster89 tile=%zu id=%s selected a different playable id\n",tile,state.roster[tile].id.c_str());
    std::printf("%s roster89 every tile selects its matching playable id %zu/89\n",wrong_tiles.empty()?"PASS":"FAIL",89-wrong_tiles.size());
    int ready=0,spawned=0,attacks=0,captures=0;
    for (int id=0;id<89;++id) {
      const auto& p=state.profiles[id];
      if (p.articulated() && p.preview_dir.empty()) ++ready;
      else std::printf("FAIL roster89 profile id=%s tile=%d articulated=%d preview_dir=%s\n",p.id.c_str(),tile_of(id),int(p.articulated()),p.preview_dir.c_str());
    }
    std::printf("%s roster89 articulated with no preview_dir %d/89\n",ready==89?"PASS":"FAIL",ready);
    state.arena=0;
    state.rules.hazards=state.rules.items=false;
    for (int group=0;group*8<89;++group) {
      const int first=group*8,count=std::min(8,89-first);
      state.rules.cpus=std::max(count-1,1);
      state.choices.fill(0);
      for (int k=0;k<count;++k) state.choices[k]=first+k;
      state.start();
      const bool started=live() && int(state.fighters.size())>=count;
      int group_spawned=0;
      for (int k=0;k<count;++k) {
        const bool good=started && state.fighters[k].profile==first+k && state.fighters[k].stock>0 &&
          std::isfinite(state.fighters[k].p.x+state.fighters[k].p.y);
        if (good) ++group_spawned;
        else std::printf("FAIL roster89 spawn id=%s tile=%d group=%d\n",state.profiles[first+k].id.c_str(),tile_of(first+k),group+1);
      }
      if (started) for (int f=0;f<36;++f) state.step({});
      char name[32];
      std::snprintf(name,sizeof(name),"roster89_group_%02d",group+1);
      const bool captured=started && shot(name);
      if (!captured) std::printf("FAIL roster89 capture %s.png group=%d\n",name,group+1);
      spawned+=group_spawned;
      captures+=captured;
      std::printf("%s roster89 group %d/12 ids=%s..%s spawned %d/%d capture=%s.png\n",group_spawned==count && captured?"PASS":"FAIL",
                  group+1,state.profiles[first].id.c_str(),state.profiles[first+count-1].id.c_str(),group_spawned,count,name);
    }
    for (int id=0;id<89;++id) {
      state.rules.cpus=1;
      state.choices.fill(0);
      state.choices[0]=id;
      state.choices[1]=id?0:1;
      state.start();
      Action seen=Action::Neutral;
      bool attacked=false;
      if (live()) for (int f=0;f<12 && !attacked;++f) {
        input.keys[496]=f<2;
        game.physics(1.f/60);
        seen=state.fighters[0].action;
        attacked=seen==Action::Jab || seen==Action::Tilt || seen==Action::Dash || seen==Action::Heavy || seen==Action::Air;
      }
      input.keys[496]=0;
      if (attacked) ++attacks;
      else std::printf("FAIL roster89 attack id=%s tile=%d action=%d\n",state.profiles[id].id.c_str(),tile_of(id),int(seen));
    }
    std::printf("%s roster89 normal attack from player input %d/89\n",attacks==89?"PASS":"FAIL",attacks);
    const bool passed=wrong_tiles.empty() && ready==89 && spawned==89 && attacks==89 && captures==12;
    std::printf("%s roster89 summary tiles=%zu/89 articulated=%d/89 spawned=%d/89 attacks=%d/89 captures=%d/12 dir=%s\n",
                passed?"PASS":"FAIL",89-wrong_tiles.size(),ready,spawned,attacks,captures,dir.c_str());
    const char* special_inputs[]={"neutral","side","up","down"};
    int entered[4]={},variants=0,special_shots=0,special_errors=0;
    for (int id=0;id<89;++id) for (int k=0;k<4;++k) {
      const char* pid=state.profiles[id].id.c_str();
      const std::string special_shot="roster89_side_special_"+state.profiles[id].id;
      state.rules.cpus=1;
      state.choices.fill(0);
      state.choices[0]=id;
      state.choices[1]=id?0:1;
      state.start();
      for (int f=0;f<400 && (state.screen!=Screen::Match || state.countdown);++f) state.step({});
      if (state.screen==Screen::Match && !state.countdown) for (int f=0;f<36;++f) state.step({});
      Action seen=Action::Neutral;
      int variant=-1,started=-1,planned=-1;
      bool captured=false;
      try {
        if (state.screen==Screen::Match && !state.countdown) for (int f=0;f<90;++f) {
          std::array<PlatformFight::Input,8> in{};
          if (f<3) {
            in[0].special=true;
            in[0].x=k==1?state.fighters[0].facing:0;
            in[0].y=k==2?1:k==3?-1:0;
          }
          state.step(in);
          const auto& a=state.fighters[0];
          if (f<12 && started<0 && (a.action==Action::Special || seen==Action::Neutral)) {
            seen=a.action;
            variant=a.variant;
            if (seen==Action::Special) started=f,planned=f+std::clamp(a.move.start,5,32);
          }
          if (k==1 && f==planned) captured=shot(special_shot);
        }
      } catch (const std::exception& e) {
        ++special_errors;
        std::printf("FAIL roster89 special id=%s tile=%d input=%s exception=%s\n",pid,tile_of(id),special_inputs[k],e.what());
        continue;
      }
      if (seen==Action::Special) {
        ++entered[k];
        if (variant!=k) {
          ++variants;
          std::printf("VARIANT roster89 special id=%s tile=%d input=%s expected=%d variant=%d\n",pid,tile_of(id),special_inputs[k],k,variant);
        }
      } else std::printf("FAIL roster89 special id=%s tile=%d input=%s action=%d variant=%d\n",pid,tile_of(id),special_inputs[k],int(seen),variant);
      if (k==1 && captured) ++special_shots;
      else if (k==1) std::printf("FAIL roster89 capture %s.png\n",special_shot.c_str());
    }
    for (int k=0;k<4;++k)
      std::printf("%s roster89 %s special from step input %d/89\n",entered[k]==89?"PASS":"FAIL",special_inputs[k],entered[k]);
    const bool specials_passed=entered[0]+entered[1]+entered[2]+entered[3]==356 && special_shots==89 && !special_errors;
    std::printf("%s roster89 specials summary entered=%d/356 noncanonical=%d exceptions=%d side_captures=%d/89 dir=%s\n",
                specials_passed?"PASS":"FAIL",entered[0]+entered[1]+entered[2]+entered[3],variants,special_errors,special_shots,dir.c_str());
    if (!passed || !specials_passed) return 2;
  }
  std::printf("PASS native title, pointer, rules, arena, roster, match, pause, autoplay results and rematch\n");
  return 0;
}

static int approved_menu_check(const std::string& prompt, const std::string& dir) {
  constexpr int w = game_resolution.w, h = game_resolution.h;
  GodotRng rng(7);
  Game g;
  quiet(g, rng);
  g.ready();
  g.ai = false;
  const json rec = record(prompt);
  std::filesystem::create_directories(dir);
  stbi_flip_vertically_on_write(1);
  auto require = [](bool success, const char* message) {
    if (!success) throw std::runtime_error(message);
  };
  auto open = [&] {
    g.load_record(Game::prepare(rec));
    for (int step_n = 0; step_n < 1200 && (g.state != "title" || g.load_visible); ++step_n) step(g);
    require(g.state == "title" && !g.load_visible, "saved game did not open at its title");
  };
  auto shot = [&](const char* name, int width, int height, glm::vec2 pointer) {
    std::vector<uint8_t> pixels(size_t(width) * height * 4);
    hud_draw(g, pixels.data(), width, height, pointer);
    require(stbi_write_png((dir + "/" + name + ".png").c_str(), width, height, 4, pixels.data(), width * 4) != 0,
            "could not save menu capture");
  };
  auto arrived = [&] {
    for (int step_n = 0; step_n < 120 && (g.state != "play" || g.load_visible); ++step_n) step(g);
    require(g.state == "play" && !g.load_visible, "Play did not reach gameplay");
    require(!g.tac || g.tac->phase == "queue", "Play did not reach the tactical match queue");
  };

  open();
  const auto r = Ui::approved_play_rect(g, w, h);
  require(r.z > 0 && r.w > 0, "approved Play hit region was missing");
  const glm::vec2 inside{r.x + r.z / 2, r.y + r.w / 2}, outside{r.x + r.z, r.y + r.w / 2};
  auto pointer = [&](glm::vec2 at, bool held, bool was_held) {
    require(Ui::approved_title_pointer(g, at, w, h, held, was_held, true, true), "Play did not handle title pointer");
  };
  shot("main-menu", w, h, {-1, -1});
  shot("main-menu-small", 276, 191, {-1, -1});
  shot("main-menu-wide", 1920, 1080, {-1, -1});
  pointer(outside, false, false);
  shot("play-idle", w, h, outside);
  pointer(outside, true, false);
  pointer(inside, false, true);
  require(g.state == "title", "a press begun outside the Play hit region activated Play");
  pointer(inside, false, false);
  shot("play-hover", w, h, inside);
  pointer(inside, true, false);
  require(g.approved_play_armed && g.state == "title", "mouse press skipped the Play pressed state");
  shot("play-pressed", w, h, inside);
  pointer(outside, false, true);
  require(g.state == "title" && !g.approved_play_armed, "release outside activated Play");
  pointer(inside, true, false);
  pointer(inside, false, true);
  arrived();
  Target target = target_create(w, h);
  std::vector<uint8_t> pixels(size_t(w) * h * 4);
  tv_frame(g, target, pixels, w, h);
  for (size_t i = 3; i < pixels.size(); i += 4) pixels[i] = 255;
  require(stbi_write_png((dir + "/after-play.png").c_str(), w, h, 4, pixels.data(), w * 4) != 0,
          "could not save Play destination capture");

  open();
  const auto wide = Ui::approved_play_rect(g, 426, 240);
  const glm::vec2 at{wide.x + wide.z / 2, wide.y + wide.w / 2};
  require(wide.z > 0 && !hud_click(g, {1, at.y}, 426, 240, nullptr) &&
          hud_click(g, at, 426, 240, nullptr), "widescreen hit target did not match Play");
  arrived();

  open();
  g.accept = true; // worker ui_accept, reached by Enter, Space and controller A
  step(g);
  arrived();
  std::printf("RESULT PASS %s approved menu: mouse hover, press, cancelled release, Play, widescreen and ui_accept\n",
              prompt.c_str());
  return 0;
}

static int menu_pack(const std::string& prompt, const std::string& dir) {
  constexpr int w = game_resolution.w, h = game_resolution.h;
  GodotRng rng(7);
  Game g;
  quiet(g, rng);
  g.ready();
  g.ai = false;
  json rec = record(prompt);
  std::filesystem::create_directories(dir);
  Target target = target_create(w, h);
  std::vector<uint8_t> pixels(w * h * 4);
  json screens = json::array();
  auto shot = [&](const std::string& name, const std::vector<std::string>& items = {}) {
    auto path = dir + "/" + name + ".png";
    tv_frame(g, target, pixels, w, h);
    for (size_t i = 3; i < pixels.size(); i += 4) pixels[i] = 255;
    stbi_flip_vertically_on_write(1);
    if (!stbi_write_png(path.c_str(), w, h, 4, pixels.data(), w * 4))
      throw std::runtime_error("cannot save " + path);
    screens.push_back({{"file", name + ".png"}, {"items", items}});
  };
  auto wait = [&](const auto& ready, const char* destination) {
    for (int i = 0; i < 1200 && !ready(); i++) step(g);
    if (!ready()) throw std::runtime_error(std::string("did not reach ") + destination);
  };
  auto open = [&] {
    g.load_record(Game::prepare(rec));
    wait([&] { return g.state == "title" && !g.load_visible; }, "main menu");
  };
  auto title_click = [&](int index, int width = game_resolution.w, int height = game_resolution.h) {
    auto rows = hud_menu_rows(g, width, height);
    auto r = rows.at(index);
    if (r.x < 0 || r.y < 0 || r.x + r.z >= width || r.y + r.w >= height ||
        hud_click(g, {width - 1.0f, r.y + r.w / 2}, width, height, nullptr) ||
        hud_click(g, {r.x + 2, r.y + r.w + 1}, width, height, nullptr) ||
        !hud_click(g, {r.x + r.z / 2, r.y + r.w / 2}, width, height, nullptr))
      throw std::runtime_error("menu hit area disagrees with the rendered button");
  };
  auto control_at = [&](glm::ivec2 size, int index) {
    for (int y = 1; y < size.y; y += 2)
      for (int x = 1; x < size.x; x += 2)
        if (Ui::choice_at(g, {x, y}, size.x, size.y) == index)
          return glm::vec2(x, y);
    throw std::runtime_error("panel control " + std::to_string(index) + " was missing at " +
                             std::to_string(size.x) + "x" + std::to_string(size.y));
  };
  auto panel_click = [&](int index) {
    if (!hud_click(g, control_at({w, h}, index), w, h, nullptr))
      throw std::runtime_error("panel click was ignored");
  };
  auto panel_items = [&] {
    std::vector<std::string> items;
    for (const auto& item : g.ui->panels.back().items) items.push_back(item.text);
    return items;
  };
  auto started = [&] { return g.state == "play" && !g.load_visible; };

  open();
  if (g.tac) {
    title_click(0, 426, 240);
    wait([&] {
      return started() && g.tac->phase == "queue" && g.ui && !g.ui->panels.empty() &&
             g.ui->panels.back().title == "SEARCHING FOR A MATCH";
    }, "match search from the wide main menu");
    open();
  }
  shot("main-menu", g.menu_items());
  const bool relay_campaign = g.relay && rec.contains("campaign_routes");
  if (relay_campaign) {
    if (!Relay::look(rec).empty()) {
      auto save_title = [&](const char* name, PictureSize size, const std::vector<uint8_t>& image) {
        const auto path = dir + "/" + name + ".png";
        if (!stbi_write_png(path.c_str(), size.w, size.h, 4, image.data(), size.w * 4))
          throw std::runtime_error("cannot save " + path);
      };
      const PictureSize small{276, 191};
      std::vector<uint8_t> image(size_t(small.w) * small.h * 4, 255);
      hud_draw(g, image.data(), small.w, small.h);
      save_title("title-small", small, image);
      hud_present(g, pixels.data(), game_resolution, full_hd, image);
      save_title("title-wide", full_hd, image);
    }
    uint8_t keys[512] = {};
    g.keys = keys;
    keys[SDL_SCANCODE_DOWN] = 1;
    step(g);
    keys[SDL_SCANCODE_DOWN] = 0;
    step(g);
    g.keys = nullptr;
    if (g.menu_sel != 1) throw std::runtime_error("Down did not move focus to the second campaign route");
    shot("campaign-focus", g.menu_items());
  }
  if (g.tactical_hub() && Ui::approved_play_rect(g, w, h).z <= 0) {
    auto hub_click = [&](int index) {
      auto r = hud_menu_rows(g, w, h).at(index);
      if (!hud_click(g, {r.x + r.z / 2, r.y + r.w / 2}, w, h, nullptr))
        throw std::runtime_error("lobby button was ignored");
    };
    for (int tab = 2; tab < g.tactical_tab_count(); tab++) {
      auto name = g.menu_items().at(tab);
      hub_click(tab);
      if (g.tac->hub_tab != name) throw std::runtime_error("could not open " + name);
      shot("lobby-" + to_lower(name), g.menu_items());
      if (name == "AGENTS" || name == "COLLECTION") {
        auto first = g.tactical_menu_info().front();
        hub_click(g.tactical_tab_count() + 1);
        if (g.tactical_menu_info().front() == first) throw std::runtime_error("next item did not change " + name);
        hub_click(g.tactical_tab_count());
        if (g.tactical_menu_info().front() != first) throw std::runtime_error("previous item did not restore " + name);
      }
      if (name == "SETTINGS") {
        bool invert = g.invert_y;
        hub_click(g.tactical_tab_count() + 4);
        if (g.invert_y == invert) throw std::runtime_error("invert Y did not change");
        hub_click(g.tactical_tab_count() + 4);
      }
    }
    if (!g.tactical_back() || g.tac->hub_tab != "PLAY") throw std::runtime_error("back did not return to Play");
  }
  title_click(0);
  while (g.front >= 0) {
    auto items = g.menu_items();
    shot("setup-" + std::to_string(g.front + 1), items);
    auto available = std::find_if(items.begin(), items.end(), [](const auto& item) { return !item.ends_with(" (LOCKED)"); });
    if (available == items.end()) throw std::runtime_error("setup has no available choices");
    title_click((int)(available - items.begin()));
  }
  wait(started, "gameplay after title action");

  if (g.tac) {
    auto panel_is = [&](const char* title) {
      return g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == title;
    };
    wait([&] { return panel_is("SEARCHING FOR A MATCH"); }, "match search");
    shot("match-search", panel_items());
    panel_click(0);
    if (g.tactical_hub()) {
      wait([&] { return g.tac->phase == "home" && g.state == "title"; }, "main lobby after Cancel");
      shot("match-lobby", g.menu_items());
      title_click(0);
    } else {
      wait([&] { return g.tac->phase == "home" && g.ui && !g.ui->panels.empty(); }, "match lobby after Cancel");
      shot("match-lobby", panel_items());
      panel_click(0);
    }
    wait([&] { return panel_is("SEARCHING FOR A MATCH"); }, "match search opened again");
    g.tac->queue_wait = 0;
    wait([&] { return panel_is("AGENT SELECT"); }, "agent selection");
    int agent_count = (int)g.ui->panels.back().items.size();
    for (auto size : {glm::ivec2(w, h), glm::ivec2(426, 240)}) {
      // Walk the actual pages. Hidden portraits only become hit targets after Next.
      std::set<int> visited;
      while (true) {
        std::map<int, glm::vec2> visible;
        for (int y = 1; y < size.y; y += 3)
          for (int x = 1; x < size.x; x += 3) {
            int hit = Ui::choice_at(g, {x, y}, size.x, size.y);
            if (hit >= 0) visible.try_emplace(hit, x, y);
          }
        const auto before = visited.size();
        for (auto& [id, point] : visible) if (id < agent_count) visited.insert(id);
        if (visited.size() == before || !visible.contains(agent_count))
          throw std::runtime_error("agent page has no reachable choices or Lock In");
        if (!visible.contains(agent_count + 2)) break;
        if (!hud_click(g, visible.at(agent_count + 2), size.x, size.y, nullptr))
          throw std::runtime_error("next agent page did not accept a click");
      }
      if (int(visited.size()) != agent_count) throw std::runtime_error("a roster page was unreachable");
      while (g.ui->panels.back().sel >= g.ui->panels.back().cols * 2) {
        auto back = control_at(size, agent_count + 1);
        const int was = g.ui->panels.back().sel;
        if (!hud_click(g, back, size.x, size.y, nullptr) || g.ui->panels.back().sel >= was)
          throw std::runtime_error("previous agent page did not accept a click");
      }
      if (Ui::choice_at(g, {8, size.y / 2}, size.x, size.y) >= 0)
        throw std::runtime_error("the background accepted an agent action");
    }
    uint8_t select_keys[512] = {};
    g.keys = select_keys;
    select_keys[SDL_SCANCODE_RIGHT] = 1;
    step(g);
    select_keys[SDL_SCANCODE_RIGHT] = 0;
    step(g);
    if (g.ui->panels.back().sel != 1 || g.tac->select_t >= 0)
      throw std::runtime_error("keyboard focus moved to " + std::to_string(g.ui->panels.back().sel) + " on the agent portraits");
    g.keys = nullptr;
    int selected = std::min(agent_count - 1, 2);
    int selected_map = g.tac->map;
    auto portrait = control_at({w, h}, selected);
    auto lock = control_at({w, h}, agent_count);
    if (!hud_click(g, portrait, w, h, nullptr) || g.ui->panels.back().sel != selected || g.tac->select_t >= 0)
      throw std::runtime_error("clicking a portrait should preview it without locking");
    shot("agent-select", panel_items());
    if (!hud_click(g, lock, w, h, nullptr) || g.tac->pick != selected || g.tac->select_t < 0 ||
        Ui::choice_at(g, portrait, w, h) >= 0 || Ui::choice_at(g, lock, w, h) >= 0 ||
        g.tac->agent_of.size() != g.match->seats.size())
      throw std::runtime_error("Lock In did not confirm the preview and complete the team");
    shot("agent-locked");
    wait([&] { return g.state == "loading"; }, "selected agent loading");
    shot("match-loading");
    wait([&] { return started() && g.tac->phase == "match" && g.tac->buy_phase(g); }, "selected agent in round one");
    if (g.tac->pick != selected || g.tac->map != selected_map)
      throw std::runtime_error("the chosen agent or announced map changed during loading");
    shot("gameplay");
    uint8_t keys[512] = {};
    g.keys = keys;
    keys[g.key("buy")] = 1;
    step(g);
    keys[g.key("buy")] = 0;
    wait([&] { return panel_is("BUY"); }, "buy menu");
    shot("buy-menu", panel_items());
    panel_click(0);
    if (panel_is("BUY")) throw std::runtime_error("the buy menu did not close");
    g.keys = nullptr;
  } else if (auto* deck = Deck::of(g)) {
    shot("route-map");
    for (int y = 170; y < h && deck->at < 0; y += 2)
      for (int x = 24; x < w && deck->at < 0; x += 2) hud_click(g, {x, y}, w, h, nullptr);
    if (deck->at < 0) throw std::runtime_error("could not start the first room from the route map");
    shot("gameplay");
  } else {
    shot("gameplay");
    if (relay_campaign) {
      g.set_pause(true);
      if (const auto why = hud_pause_check(g, w, h); !why.empty()) throw std::runtime_error(why);
      shot("pause");
      g.page = 1;
      shot("pause-keys");
      if (!hud_scroll(g, 1000)) throw std::runtime_error("Keys did not accept scrolling");
      shot("pause-keys-bottom");
      g.page = 2;
      shot("pause-options");
      g.set_pause(false);
    }
  }

  if (g.box) {
    if (!g.box->world.save()) throw std::runtime_error("could not create a sandbox save in the scratch library");
    open();
    if (g.menu_items() != std::vector<std::string>{"NEW GAME", "CONTINUE"})
      throw std::runtime_error("saved sandbox did not offer Continue");
    shot("saved-menu", g.menu_items());
    title_click(0);
    if (g.hud.find("DELETE WORLD?") == std::string::npos)
      throw std::runtime_error("reset did not ask for confirmation");
    shot("delete-world", {"DELETE WORLD?", "CONTINUE"});
    title_click(1);
    wait(started, "saved sandbox after Continue");
    open();
    title_click(0);
    title_click(0);
    wait([&] { return g.state == "loading"; }, "fresh world loading");
    shot("world-loading");
    wait(started, "fresh sandbox after confirmation");
    if (!g.box->saved.empty()) throw std::runtime_error("old sandbox save was restored after confirmation");
  }
  std::ofstream(dir + "/screens.json") << json{{"prompt", prompt}, {"title", rec.value("title", prompt)}, {"screens", screens}}.dump(2);
  g.free_all();
  printf("PASS menu actions for %s\n", prompt.c_str());
  return 0;
}

static int catalog_menus(const std::string& dir, int shard, int shards) {
  if (shards < 1 || shard < 0 || shard >= shards) return 2;
  constexpr int w = game_resolution.w, h = game_resolution.h;
  auto titles = read_json(res_path("res://library/titles.json")).at("titles");
  auto scenarios = Lib::read("res://library/title_scenarios.json", Json::object()).at("scenarios");
  std::filesystem::create_directories(dir);
  std::vector<uint8_t> frame(w * h * 4);
  json results = json::object();
  int index = 0, failed = 0;
  for (auto& [id, entry] : titles.items()) {
    if (index++ % shards != shard) continue;
    try {
      std::string prompt = entry.at("keys").at(0);
      if (auto scenario = scenarios.find(id); scenario != scenarios.end())
        prompt = scenario->value("prompt", prompt);
      auto resolved = Lib::resolve("game", prompt);
      if (resolved["status"] == "retired") continue;
      auto rec = json::parse(resolved["rec"].dump());
      calm(rec);
      std::string name = rec.at("title");
      if (scenarios.contains(id) && name != scenarios[id].at("title").get<std::string>())
        throw std::runtime_error("catalog prompt resolved to another title");
      GodotRng rng(7);
      Game game;
      quiet(game, rng);
      game.ready();
      game.ai = false;
      game.load_record(Game::prepare(rec));
      // The load is synchronous here. Reveal the already prepared scene without waiting through its fade.
      game.state = "title", game.load_visible = false, game.hud_visible = true;
      const auto buttons = game.menu_items();
      for (auto size : {glm::ivec2(276, 191), glm::ivec2(w, h)}) {
        auto rows = hud_menu_rows(game, size.x, size.y);
        if (buttons.empty() || rows.size() != buttons.size())
          throw std::runtime_error("title has no clickable main action");
        for (const auto& row : rows)
          if (row.x < 0 || row.y < 0 || row.z <= 0 || row.w <= 0 || row.x + row.z > size.x || row.y + row.w > size.y)
            throw std::runtime_error("title button falls outside the viewport");
      }
      std::fill(frame.begin(), frame.end(), 0);
      hud_draw(game, frame.data(), w, h);
      for (size_t i = 3; i < frame.size(); i += 4) frame[i] = 255;
      auto file = dir + "/" + id + ".png";
      stbi_flip_vertically_on_write(1);
      if (!stbi_write_png(file.c_str(), w, h, 4, frame.data(), w * 4))
        throw std::runtime_error("could not write the menu image");
      glm::ivec2 click_size = (index % 2) ? glm::ivec2(276, 191) : glm::ivec2(w, h);
      auto button = hud_menu_rows(game, click_size.x, click_size.y).front();
      if (!hud_click(game, {button.x + button.z / 2, button.y + button.w / 2}, click_size.x, click_size.y, nullptr))
        throw std::runtime_error("main action was not clickable");
      if (game.state == "title" && game.front < 0) step(game);
      if (game.state != "play" && game.state != "loading" && game.front < 0)
        throw std::runtime_error("main action did not start the title or its setup screen");
      std::string destination = game.front >= 0 ? "Setup" : game.tac ? "Match search" :
                                Deck::of(game) ? "Route map" : game.state == "loading" ? "Loading" : "Gameplay";
      results[id] = {{"title", name}, {"prompt", prompt}, {"action", buttons.front()}, {"opens", destination}};
      game.free_all();
      printf("PASS %s\n", id.c_str());
    } catch (const std::exception& e) {
      fprintf(stderr, "FAIL %s: %s\n", id.c_str(), e.what());
      ++failed;
    }
  }
  std::ofstream(dir + "/results-" + std::to_string(shard) + ".json") << results.dump(2);
  printf("Catalog menus: %zu passed, %d failed\n", results.size(), failed);
  return failed ? 1 : 0;
}

static void verify_enemy_death_effect(Game& game) {
  const auto profile = game.rec.find("enemy_death_effects");
  if (profile == game.rec.end() || !profile->is_object()) return;
  if (game.tactics && game.abil && game.battle) {
    auto& world = game.abil->w;
    const int victim = world.find("crawler"), attacker = world.find("anchor");
    if (game.tactics->w != 8 || game.tactics->h != 8 || victim < 0 || attacker < 0 ||
        Tactics::round_limit(game) != 5 || !Tactics::move_then_act(game))
      throw std::runtime_error("the named tactical scenario did not load its rules and units");
    world.units[victim].vals["hp"] = 1;
    if (!Abl::use(world, attacker, "ram", victim)) throw std::runtime_error("tactical attack was unavailable");
    Abl::resolve(world);
    if (!world.units[victim].dead || game.tactics->defeats.size() != 1 ||
        game.tactics->defeats.front().cell != Tactics::pos(game, victim))
      throw std::runtime_error("defeated enemy did not start an effect on its grid tile");
    return;
  }
  Mobs* mobs = game.arena ? &game.arena->mobs : game.box ? &game.box->mobs : nullptr;
  if (!mobs) throw std::runtime_error("defeat cue has no creature owner");
  const auto find_hostile = [&] {
    return std::find_if(mobs->live.begin(), mobs->live.end(), [&](const MobP& enemy) {
      return enemy->mode != "dead" && mobs->hostile(*enemy);
    });
  };
  auto enemy = find_hostile();
  for (int i = 0; enemy == mobs->live.end() && i < 720 && game.state == "play"; ++i) {
    step(game);
    enemy = find_hostile();
  }
  if (enemy == mobs->live.end()) throw std::runtime_error("defeat cue's title did not supply a hostile enemy");
  const auto sample = *enemy;
  mobs->hurt(sample, 10000, game.player.position);
  if (!sample->pending.contains("death_fx") || sample->pending["death_fx"]["mode"] != (*profile)["mode"] ||
      std::abs(sample->t - profile->at("duration").get<double>()) > 0.01)
    throw std::runtime_error("defeated enemy did not start the title's configured effect");
  const auto cue = profile->find("cue");
  if (cue != profile->end() && cue->is_string()) {
    static const auto sounds = read_json(res_path("res://assets/sounds/sounds.json"));
    if (!sounds.contains(cue->get<std::string>())) throw std::runtime_error("defeat sound is missing");
  }
}

static void verify_enemy_split(Game& game, bool allow_manual_spawn) {
  const auto spec = game.rec.find("enemy_splits");
  if (spec == game.rec.end() || !spec->is_object()) return;
  Mobs* mobs = game.arena ? &game.arena->mobs : game.box ? &game.box->mobs : nullptr;
  if (!mobs) throw std::runtime_error("enemy splitting has no creature owner");
  const auto& rules = spec->at("on_death");
  if (rules.empty()) throw std::runtime_error("enemy splitting has no configured stages");
  for (const auto& [name, rule] : rules.items()) {
    const std::string child = rule.at("kind");
    if (!mobs->kinds.count(name) || !mobs->kinds.count(child))
      throw std::runtime_error("enemy split stage has an unregistered kind: " + name);
  }
  const auto& actors = spec->at("kinds");
  const auto placed = std::find_if(actors.begin(), actors.end(), [](const auto& config) { return config.contains("at"); });
  const std::string first = placed != actors.end() ? placed.key() : "slime";
  auto live = [&](const std::string& kind) {
    std::vector<MobP> found;
    for (const auto& mob : mobs->live)
      if (mob->name == kind && mob->mode != "dead") found.push_back(mob);
    return found;
  };
  auto current = live(first);
  if (current.empty() && allow_manual_spawn)
    if (auto start = mobs->spawn(first, game.player.position + glm::vec3(0, 0.25f, 0))) current.push_back(start);
  if (current.empty() || !rules.contains(first))
    throw std::runtime_error("splitting encounter's first enemy was not loaded: " + first);
  auto parent = current.front();
  for (size_t stage = 0; stage < rules.size() && rules.contains(parent->name); ++stage) {
    const auto& rule = rules.at(parent->name);
    const std::string child = rule.at("kind");
    const size_t before = live(child).size();
    mobs->hurt(parent, 10000, game.player.position);
    mobs->update(1.0f / 60);
    const auto offspring = live(child);
    const size_t minimum = rule.value("count", 2);
    const size_t maximum = rule.value("max_count", minimum);
    if (offspring.size() < before + minimum || offspring.size() > before + maximum)
      throw std::runtime_error("unexpected offspring count for " + parent->name);
    parent = offspring.back();
  }
}

static void verify_camera_views(Game& game) {
  if (const auto setup = game.rec.find("camera_views");
      setup != game.rec.end() && setup->is_object() && setup->contains("court")) {
    for (int frame = 0; frame < 960; ++frame) {
      if (game.state == "title") game.menu_choose(0);
      step(game);
      if (game.state == "play") break;
    }
  }
  const auto spec = game.rec.find("camera_views");
  if (spec == game.rec.end() || !spec->is_object()) return;
  const bool was_mounted = game.rides && game.rides->riding >= 0;
  int mounted = was_mounted ? game.rides->riding : -1;
  const auto* old_keys = game.keys;
  const auto restore = game.save();
  uint8_t keys[512] = {};
  game.keys = keys;
  game.front = -1;
  game.state = "play";
  game.set_ai(false);
  const auto cycle = [&](const std::string& action, auto tick, auto index, size_t count) {
    const int key = game.key(action), mod = game.key_mod(action);
    if (key <= 0 || key >= 512) throw std::runtime_error("view action has no valid key");
    const auto press = [&](bool down) {
      keys[key] = down;
      if (mod) keys[mod] = down;
    };
    tick();
    for (size_t i = 0; i < count; ++i) {
      const auto before = index();
      const auto initial = glm::vec3(camera(game)[3]);
      press(true);
      tick();
      tick();
      if (index() != (before + 1) % count)
        throw std::runtime_error("view key did not advance exactly once: " + action + " " + game.key_name(action));
      const auto matrix = camera(game);
      const auto after = glm::vec3(matrix[3]);
      if (action == "camera_view" && game.orbit->front_facing()) {
        const auto forward = game.orbit->forward(game);
        const auto toward_player = game.orbit->head(game) - after;
        if (glm::dot(toward_player, forward) >= 0 || glm::dot(-glm::vec3(matrix[2]), forward) > -0.9f ||
            glm::dot(aim_at(game).dir, forward) < 0.9f)
          throw std::runtime_error("front view did not look back at the avatar with forward interaction");
      }
      if (!std::isfinite(glm::distance(initial, after)) || glm::distance(initial, after) < 0.08f)
        throw std::runtime_error("configured view did not change the camera pose: " + action);
      press(false);
      tick();
    }
    press(true);
    const auto before = index();
    game.ai = true;
    tick();
    game.ai = false;
    if (index() != before) throw std::runtime_error("auto-play cycled a player camera: " + action);
    press(false);
    tick();
  };
  if (spec->contains("foot")) {
    if (was_mounted) game.rides->leave(game);
    if (!game.orbit || game.orbit->views.size() != spec->at("foot").size())
      throw std::runtime_error("foot camera profile did not attach to the scene");
    cycle("camera_view", [&] { game.orbit->tick(game, 1.0f / 60); },
                         [&] { return game.orbit->view_index; }, game.orbit->views.size());
    game.orbit->select_view(1);
    const auto save = game.save();
    game.orbit->select_view(0);
    game.load(save);
    if (game.orbit->view_index != 1) throw std::runtime_error("foot view was lost after loading a save");
  }
  if (spec->contains("ride")) {
    if (!game.rides || game.rides->list.empty() || game.rides->views.size() != spec->at("ride").size())
      throw std::runtime_error("mounted camera profile has no configured vehicle");
    if (game.rides->riding < 0 && !game.rides->enter(game, std::max(0, mounted)))
      throw std::runtime_error("mounted camera fixture could not enter the configured vehicle");
    cycle("cockpit", [&] { game.rides->tick(game, 1.0f / 60); },
                     [&] { return game.rides->view_index; }, game.rides->views.size());
    game.rides->select_view(1);
    const auto save = game.rides->save();
    game.rides->select_view(0);
    game.rides->load(save);
    if (game.rides->view_index != 1) throw std::runtime_error("mounted view was lost after loading a save");
  }
  if (const auto court = spec->find("court"); court != spec->end()) {
    if (!game.sport || !game.sport->hoops || !CourtCamera::selected(game))
      throw std::runtime_error("court camera is missing its basketball court");
    const int setting = game.key("settings"), modifier = game.key_mod("settings");
    if (setting <= 0 || setting >= 512) throw std::runtime_error("settings has no usable binding");
    if (Ui::wants_mouse(game))
      throw std::runtime_error("court input is blocked by " +
                               (game.ui && !game.ui->panels.empty() ? game.ui->panels.back().title : std::string("the screen")));
    keys[setting] = 1;
    if (modifier) keys[modifier] = 1;
    for (int frame = 0; frame < 4 && (!game.ui || game.ui->panels.empty()); ++frame) step(game);
    keys[setting] = 0;
    if (modifier) keys[modifier] = 0;
    if (!game.ui || game.ui->panels.empty() || game.ui->panels.back().title != "SETTINGS")
      throw std::runtime_error("settings binding " + game.key_name("settings") + " did not open the camera menu in " + game.state);
    step(game); // let the live settings panel populate its selectable rows
    auto& panel = game.ui->panels.back();
    const auto row = std::find_if(panel.items.begin(), panel.items.end(), [](const auto& item) { return item.text == "COURT CAMERA"; });
    if (row == panel.items.end()) throw std::runtime_error("court camera settings row is missing");
    const auto pick = panel.pick;
    const int index = int(row - panel.items.begin());
    const auto first = glm::vec3(camera(game)[3]);
    const auto label = CourtCamera::label(game);
    pick(game, index);
    if (CourtCamera::label(game) == label || glm::distance(first, glm::vec3(camera(game)[3])) < 2 ||
        CourtCamera::fov(game) != court->at(1).at("fov").get<float>())
      throw std::runtime_error("court camera settings did not change the actual view or lens");
    Ui::close(game);
    const auto save = game.save();
    pick(game, index);
    game.load(save);
    if (CourtCamera::label(game) == label) throw std::runtime_error("court camera choice was lost after loading");
  }
  game.keys = old_keys;
  game.load(restore);
}

static void verify_sport_rules(Game& game) {
  const auto& rec = game.rec;
  const auto* sport = game.sport.get();
  if (const auto shot = rec.find("sport_shot_clock"); shot != rec.end() && shot->is_object())
    if (!sport || sport->c.shot_clock != shot->at("seconds").get<float>())
      throw std::runtime_error("shot clock preset did not reach the court");
  if (const auto periods = rec.find("sport_periods"); periods != rec.end() && periods->is_object())
    if (!sport || sport->regulation_periods != periods->at("count").get<int>() || sport->c.time != periods->at("seconds").get<float>())
      throw std::runtime_error("period rules did not reach the court");
  if (const auto overtime = rec.find("sport_overtime"); overtime != rec.end() && overtime->is_object())
    if (!sport || sport->overtime_seconds != overtime->at("seconds").get<double>())
      throw std::runtime_error("overtime rules did not reach the court");
  if (rec.contains("sport_points_result") && rec["sport_points_result"] == true &&
      (!sport || !sport->points_at_buzzer || sport->c.win > 0))
    throw std::runtime_error("the clock could not decide a winner by points");
  if (rec.contains("sport_player_switch") && rec["sport_player_switch"] == true && (!sport || !sport->switching))
    throw std::runtime_error("team switching did not reach the court");
  if (const auto roster = rec.find("sport_roster"); roster != rec.end() && roster->is_object()) {
    if (!sport) throw std::runtime_error("team roster has no sport owner");
    for (int team : {0, 1}) {
      const auto count = std::count_if(sport->agents.begin(), sport->agents.end(), [=](const auto& a) { return a.available && a.team == team; });
      if (count != roster->at("players_per_team").get<int>()) throw std::runtime_error("team roster size did not reach the sport");
    }
  }
  for (const auto& [root, member] : {std::pair{"sport_passing", &Sport::directed_pass},
                                      std::pair{"sport_pass_styles", &Sport::pass_styles},
                                      std::pair{"sport_pass_icons", &Sport::pass_icons}})
    if (rec.value(root, json(false)) == true && (!sport || !(sport->*member)))
      throw std::runtime_error(std::string(root) + " did not attach to the team sport");
  if (sport && sport->pass_icons && (sport->pass_icon_count() != 4 || game.key("pass_target") <= 0))
    throw std::runtime_error("receiver icon buttons were not bound for the five-player team");
  if (rec.value("sport_half_court", json(false)) == true &&
      (!sport || !sport->half_court || sport->basket_of(0) != sport->basket_of(1) || sport->agents.size() != 6))
    throw std::runtime_error("shared basket and team sizes did not reach the half court");
  if (rec.value("sport_clear_arc", json(false)) == true && (!sport || !sport->clear_arc))
    throw std::runtime_error("arc clearance did not reach the court");
  if (rec.value("sport_live_edges", json(false)) == true &&
      (!sport || !sport->live_edges || sport->c.time > 0 || sport->c.shot_clock > 0 || sport->c.foul))
    throw std::runtime_error("untimed live court rules did not reach the runtime");
  if (const auto target = rec.find("sport_target_score"); target != rec.end() && target->is_object())
    if (!sport || sport->win_margin != target->at("margin").get<int>() || sport->c.win != target->at("target").get<int>())
      throw std::runtime_error("target score and winning margin did not reach the court");
  if (const auto fouls = rec.find("sport_fouls"); fouls != rec.end() && fouls->is_object())
    if (!sport || sport->foul_out != fouls->at("personal_limit").get<int>() || sport->bonus_from != fouls->at("bonus_from").get<int>())
      throw std::runtime_error("foul limits did not reach the runtime");
  if (rec.value("sport_scoreboard", json(false)) == true && (!sport || !sport->scoreboard))
    throw std::runtime_error("court scoreboard did not attach to the sport");
  if (const auto scoring = rec.find("sport_hoop_scoring"); scoring != rec.end() && scoring->is_object()) {
    if (!sport || !sport->hoop_scoring) throw std::runtime_error("hoop scoring preset did not attach to the court");
    const auto rim = sport->basket_of(0);
    if (sport->basket_points(0, rim) != scoring->at("inside").get<int>() ||
        sport->basket_points(0, rim + glm::vec3(0, 0, scoring->at("arc").get<float>() + 1)) != scoring->at("outside").get<int>())
      throw std::runtime_error("hoop scoring values did not reach the runtime");
  }
  if (const auto throws = rec.find("sport_free_throws"); throws != rec.end() && throws->is_object())
    if (!sport || std::abs(sport->throw_release_target - throws->at("release").get<double>()) > 0.001)
      throw std::runtime_error("free throw release preset did not reach the court");
  if (const auto broadcast = rec.find("sport_broadcast"); broadcast != rec.end() && broadcast->is_object()) {
    if (!sport) throw std::runtime_error("broadcast camera has no sport owner");
    if (const auto* cameras = CourtCamera::profiles(rec)) Ui::set(game, "court_camera_view", cameras->size());
    if (CourtCamera::selected(game) != &*broadcast)
      throw std::runtime_error("broadcast camera was missing from the sport's views");
    Ui::set(game, "court_camera_view", 0);
  }
}

static void verify_named_results(Game& game, const std::string& title) {
  static const std::map<std::string, std::string> sources{
      {"midnight_club_street_racing", "race"}, {"need_for_speed_most_wanted", "race"}, {"nba_jam", "sport"},
      {"nba_street", "sport"}, {"osu", "rhythm"}, {"overwatch", "match"}, {"starcraft", "rts"},
  };
  const auto route = sources.find(title);
  if (route == sources.end()) return;
  const auto& source = route->second;
  if (!Ui::results_enabled(game, source.c_str()))
    throw std::runtime_error("the title's results report is not attached");
  const bool owner = source == "race" ? static_cast<bool>(game.race) :
                     source == "sport" ? static_cast<bool>(game.sport) :
                     source == "match" ? static_cast<bool>(game.match) :
                     source == "rts" ? static_cast<bool>(game.rts) :
                     game.ui && game.ui->mods.contains("rhythm");
  if (!owner) throw std::runtime_error("the results report has no live mode owner");
  if (source == "race") {
    if (game.race->racers.empty()) throw std::runtime_error("the results report has no racer");
    auto& racer = game.race->racers.front();
    racer.place = 2;
    racer.time = 62.34f;
    game.state = "win";
    if (!Ui::stage_results(game, 0) || !game.ui || game.ui->panels.empty() ||
        game.ui->panels.back().text.find("PLACE 2") == std::string::npos ||
        game.ui->panels.back().text.find("TIME 1:02.34") == std::string::npos)
      throw std::runtime_error("the race report did not show the finishing place and lap time");
  } else if (source == "rhythm") {
    Ui::set(game, "accuracy", 94);
    Ui::set(game, "rank", 2);
    Ui::set(game, "maxcombo", 18);
    Ui::game_over(game, "CHART COMPLETE");
    const auto& report = game.ui->panels.back().text;
    if (report.find("ACCURACY 94%") == std::string::npos || report.find("MAX COMBO 18") == std::string::npos ||
        report.find("GRADE A") == std::string::npos)
      throw std::runtime_error("the rhythm report did not show its chart statistics");
  }
  game.rec["results_screen"] = false;
  if (Ui::results_enabled(game, source.c_str()))
    throw std::runtime_error("disabled results report remained active");
  printf("RESULT PROFILE %s %s\n", title.c_str(), source.c_str());
}

std::string fmt(const char* f, ...);

static void verify_lift_route(Game& game) {
  auto& pieces = *game.pieces;
  auto lift = std::find_if(pieces.list.begin(), pieces.list.end(),
                           [](const Pieces::Piece& piece) { return piece.id == "route_lift"; });
  if (lift == pieces.list.end() || lift->solid < 0 || lift->item < 0)
    throw std::runtime_error("lift did not load its deck and collision");
  game.set_ai(false);
  uint8_t keys[512] = {};
  game.keys = keys;
  game.fp = false;
  step(game);
  if (game.ui && !game.ui->panels.empty() && game.ui->panels.back().title == "CHOOSE A CLASS") {
    game.accept = true;
    step(game);
  }
  const float lower = lift->p.y + lift->solid_size.y;
  const float upper = lower + lift->to.y;
  const std::string mode = lift->d.value("mode", "");
  const bool shuttle = mode == "shuttle", manual = mode == "call";
  game.player.position = {lift->p.x - 2, lower + 0.05f, lift->p.z};
  game.player.velocity = glm::vec3(0);
  auto run = [&](int frames) {
    for (int frame = 0; frame < frames; ++frame) step(game);
  };
  const int travel = int(60 * lift->to.y / lift->d.value("speed", 1.2f)) + 40;
  const int use = game.key("door_use"), mod = game.key_mod("door_use");
  auto operate = [&](int frames) {
    if (use <= 0 || !Pieces::manual_controls(game))
      throw std::runtime_error("the call lift has no usable binding");
    keys[use] = 1;
    if (mod) keys[mod] = 1;
    run(frames);
    keys[use] = 0;
    if (mod) keys[mod] = 0;
    run(1);
  };
  if (manual) {
    run(10);
    if (lift->s != 1) throw std::runtime_error("the call lift did not stay parked before use");
    operate(travel);
    if (lift->s != 0 || std::abs(game.player.position.y - lower) > 0.12f)
      throw std::runtime_error("the lower call panel did not summon the empty lift");
  }
  keys[SDL_SCANCODE_D] = 1;
  for (int frame = 0; frame < 120 && game.player.position.x < lift->p.x - 0.2f; ++frame) step(game);
  keys[SDL_SCANCODE_D] = 0;
  if (manual) {
    run(12);
    if (lift->s != 0) throw std::runtime_error("the call lift left before the rider pressed use");
    operate(travel);
  } else run(travel);
  if (lift->s != 1 || std::abs(game.player.position.y - upper) > 0.12f)
    throw std::runtime_error(fmt("the lift did not reach the upper floor (travel %.2f, rider at %.2f %.2f %.2f, state %s, pause %d, time %.2f, panel %s)",
                                 lift->s, game.player.position.x, game.player.position.y, game.player.position.z, game.state.c_str(),
                                 game.pause_on, game.human_s, game.ui && !game.ui->panels.empty() ? game.ui->panels.back().title.c_str() : "-"));
  if (shuttle || manual) {
    Pieces::undump(game, Pieces::dump(game));
    run(10);
    if (lift->s != 1) throw std::runtime_error("the restored lift departed while the rider stayed aboard");
  }
  keys[SDL_SCANCODE_D] = 1;
  for (int frame = 0; frame < 120 && game.player.position.x < lift->p.x + 3.3f; ++frame) step(game);
  keys[SDL_SCANCODE_D] = 0;
  if (game.player.position.x < lift->p.x + 3.3f || std::abs(game.player.position.y - upper) > 0.12f)
    throw std::runtime_error("the rider could not walk off onto the upper landing");
  if (!game.prog || game.prog->at != "upper_landing")
    throw std::runtime_error("the upper landing's checkpoint did not activate");
  if (shuttle || manual) {
    // Line up with the deck before boarding from the upper landing.
    const int align = game.player.position.z > lift->p.z ? SDL_SCANCODE_W : SDL_SCANCODE_S;
    keys[align] = 1;
    for (int frame = 0; frame < 120 && std::abs(game.player.position.z - lift->p.z) > 0.2f; ++frame) step(game);
    keys[align] = 0;
    keys[SDL_SCANCODE_A] = 1;
    for (int frame = 0; frame < 120 && game.player.position.x > lift->p.x + 0.2f; ++frame) step(game);
    keys[SDL_SCANCODE_A] = 0;
    if (manual) {
      run(12);
      if (lift->s != 1) throw std::runtime_error("the call lift departed without a new press");
      operate(travel);
    } else run(travel);
    if (std::abs(game.player.position.y - lower) > 0.12f)
      throw std::runtime_error("the shuttle did not carry the rider back down");
  } else {
    run(travel + int(60 * lift->d.value("wait", 1.0f)));
  }
  game.keys = nullptr;
  if (lift->s != 0)
    throw std::runtime_error(fmt("the lift did not return to its lower stop (progress %.3f, target %.0f, rider at %.2f %.2f %.2f)",
                                 lift->s, lift->goal, game.player.position.x, game.player.position.y, game.player.position.z));
  printf("LIFT ROUTE %s %.1fm\n", mode.c_str(), upper - lower);
}

static int title_rollout(std::string_view prefix) {
  const Json data = Lib::read("res://library/title_scenarios.json", Json::object());
  const Json scenarios = json_get(data, "scenarios", Json::object());
  const Json catalogue = Mech::data()["mech"];
  int passed = 0, failed = 0, toggles = 0;
  for (const auto& [id, entry] : scenarios.items()) {
    if (!id.starts_with(prefix)) continue;
    printf("START %s\n", id.c_str());
    fflush(stdout);
    try {
      const std::string prompt = entry.at("prompt");
      json rec = record(prompt);
      const std::string displayed = entry.at("title");
      if (rec.value("title", "") != displayed || Game::game_name(rec) != displayed)
        throw std::runtime_error("prompt resolved to a different scenario or display name");
      Json authored = Json::parse(rec.dump());
      const auto active = Mech::compose(authored, catalogue);
      const auto items = active.record.value("items", Json::array());
      const bool has_lift_route = std::any_of(items.begin(), items.end(), [](const Json& item) {
        return item.value("id", "") == "route_lift";
      });
      auto& choices = authored.at("mechanic_overlays");
      if (!active.issues.empty() || active.enabled.size() != choices.size())
        throw std::runtime_error("overlay setup rejected the default configuration");
      for (auto& choice : choices) {
        const std::string name = choice.at("id");
        choice["enabled"] = false;
        const auto disabled = Mech::compose(authored, catalogue);
        choice.erase("enabled");
        if (!disabled.issues.empty() || disabled.enabled.size() + 1 != active.enabled.size() ||
            std::find(disabled.enabled.begin(), disabled.enabled.end(), name) != disabled.enabled.end())
          throw std::runtime_error("individual toggle failed for " + name);
        if (name == "moving-platforms" && has_lift_route &&
            std::any_of(disabled.record["items"].begin(), disabled.record["items"].end(), [](const Json& item) {
              const auto item_id = item.value("id", "");
              return item_id == "route_lift" || item_id == "lift_landing" || item_id.starts_with("lift_panel_") ||
                     item.value("checkpoint", "") == "upper_landing";
            }))
          throw std::runtime_error("the disabled overlay left the lift route active");
        ++toggles;
      }
      GodotRng rng(7);
      Game game;
      quiet(game, rng);
      game.ready();
      game.ai = false;
      game.load_record(Game::prepare(rec));
      for (const auto& [key, behavior] : {std::pair{"enemy_turrets", "turret"}, std::pair{"enemy_patrols", "walker"},
                                          std::pair{"enemy_fliers", "flier"}}) {
        const auto actors = game.rec.find(key);
        if (actors == game.rec.end() || !actors->is_object()) continue;
        Mobs* mobs = game.arena ? &game.arena->mobs : game.box ? &game.box->mobs : nullptr;
        if (!mobs) throw std::runtime_error("enemy actors have no creature owner");
        for (const auto& [id, cfg] : actors->items()) {
          if (!cfg.contains("at")) continue;
          const bool placed = std::any_of(mobs->live.begin(), mobs->live.end(), [&](const MobP& c) {
            return c->name == id && c->k().value("behaviour", "") == behavior;
          });
          if (!placed) throw std::runtime_error("enemy actor failed to spawn: " + id);
        }
      }
      for (int frame = 0; frame < 960 && game.state == "loading"; ++frame) step(game);
      if (game.state == "loading") throw std::runtime_error("scenario did not finish loading");
      if (game.state == "title") game.menu_choose(0);
      verify_camera_views(game);
      verify_sport_rules(game);
      verify_enemy_split(game, false);
      verify_enemy_death_effect(game);
      if (id == "into_the_breach") {
        const auto& schedule = game.rec.at("tactics_reinforcements").at("schedule");
        if (!game.tactics || !Tactics::has_reinforcements(game) || schedule.size() != 2)
          throw std::runtime_error("tactical reinforcements did not load the starter schedule");
        const auto& board = *game.tactics;
        if (std::count(board.map.begin(), board.map.end(), '~') != 2 ||
            std::count(board.map.begin(), board.map.end(), 'O') != 2 ||
            std::count(board.map.begin(), board.map.end(), 'M') != 2 ||
            std::count(board.map.begin(), board.map.end(), 'I') != 2)
          throw std::runtime_error("tactical terrain did not load the starter's hazard and breakable tiles");
      }
      for (int frame = 0; frame < 90; ++frame) {
        if (frame == 30) game.set_ai(true);
        step(game);
      }
      const auto speedometer = game.rec.value("speedometer", json(false));
      if (speedometer.is_object()) {
        const auto active_readout = game.rides ? game.rides->speedometer(game) : std::nullopt;
        if (!active_readout || active_readout->unit != to_upper(speedometer.value("unit", "km/h")) ||
            (speedometer.value("limit", -1) >= 0 && active_readout->limit < 0) ||
            (speedometer.value("revs", false) && active_readout->revs < 0))
          throw std::runtime_error("speedometer has no active vehicle or configured readout");
        game.rec["speedometer"] = false;
        if (game.rides->speedometer(game)) throw std::runtime_error("disabled speedometer reported a reading");
        game.rec["speedometer"] = speedometer;
        printf("SPEEDOMETER %s %s\n", id.c_str(), active_readout->unit.c_str());
      }
      const auto sound_feedback = game.rec.value("sound_feedback", json(false));
      if (sound_feedback.is_object()) {
        static const auto clips = read_json(res_path("res://assets/sounds/sounds.json"));
        auto validate_cues = [&](const auto& self, const json& tree) -> void {
          if (tree.is_string() && !clips.contains(tree.get<std::string>()))
            throw std::runtime_error("unknown sound feedback cue: " + tree.get<std::string>());
          if (tree.is_object())
            for (const auto& child : tree) self(self, child);
        };
        validate_cues(validate_cues, sound_feedback);
      }
      const auto doors = game.rec.value("door_interactions", json(false));
      if (doors.is_object()) {
        if (!game.pieces) throw std::runtime_error("interactable doors have no level pieces");
        for (const auto& [id, cfg] : doors.items()) {
          if (!std::any_of(game.pieces->list.begin(), game.pieces->list.end(), [&](const Pieces::Piece& door) {
                return door.id == id && door.is == "door" && door.solid >= 0;
              })) throw std::runtime_error("door did not spawn with collision: " + id);
        }
      }
      const auto failure = game.rec.value("failure_policy", json(false));
      if (failure.is_object() && !failure.value("terminal", true)) {
        const auto panels = game.ui ? game.ui->panels.size() : 0;
        Ui::act(game, "lose");
        if ((game.ui ? game.ui->panels.size() : 0) != panels) throw std::runtime_error("protected scenario opened a loss panel");
      }
      if (game.rec.value("contact_damage", json(false)).is_object()) {
        Mobs* mobs = game.arena ? &game.arena->mobs : game.box ? &game.box->mobs : nullptr;
        if (!mobs) throw std::runtime_error("contact damage has no enemy owner");
        auto enemy = std::find_if(mobs->live.begin(), mobs->live.end(), [&](const MobP& c) {
          return c->hp > 0 && c->mode != "dead" && mobs->hostile(*c);
        });
        if (enemy == mobs->live.end()) throw std::runtime_error("contact damage has no live hostile");
        game.state = "play";
        game.pause_on = false;
        auto& life = mobs->_life();
        life.dead = false;
        life.fx.clear();
        life.hp = life.max_hp;
        game.player.position = (*enemy)->p;
        const auto rule = game.rec["contact_damage"];
        game.rec["contact_damage"] = false;
        mobs->contact_player();
        if (life.hp != life.max_hp) throw std::runtime_error("disabled contact damage changed health");
        game.rec["contact_damage"] = rule;
        mobs->contact_player();
        if (life.hp >= life.max_hp) throw std::runtime_error("active contact damage did not hurt at overlap");
      }
      verify_named_results(game, id);
      if (has_lift_route) {
        game.set_ai(false);
        game.load_record(Game::prepare(rec));
        if (!game.pieces) throw std::runtime_error("lift route did not load");
        for (int frame = 0; frame < 960 && game.state == "loading"; ++frame) step(game);
        if (game.state == "title") game.menu_choose(0);
        if (game.state != "play") throw std::runtime_error("lift route did not enter play");
        verify_lift_route(game);
      }
      game.free_all();
      ++passed;
      printf("PASS %s\n", id.c_str());
    } catch (const std::exception& error) {
      ++failed;
      printf("FAIL %s %s\n", id.c_str(), error.what());
    }
    fflush(stdout);
  }
  printf("RESULT %s (%d passed, %d failed, %d overlay toggles)\n", passed && !failed ? "PASS" : "FAIL", passed, failed, toggles);
  return passed && !failed ? 0 : 1;
}

static int title_overlays(const std::string& prompt) {
  const json authored = record(prompt);
  const json choices = authored.value("mechanic_overlays", json::array());
  if (choices.empty()) {
    fprintf(stderr, "%s: no saved mechanic overlays\n", prompt.c_str());
    return 1;
  }
  const auto live = [](const Game& g, const std::string& id) -> bool {
    if (id == "swimming") return g.swim != nullptr;
    if (id == "ladder-climb") return g.box && g.rec.value("ladder_climb", json(false)).is_object();
    if (id == "periodic-autosave") return g.box && g.rec.value("autosave", json(false)).is_object();
    if (id == "camera-view-toggle") return g.orbit && !g.orbit->views.empty();
    if (id == "enemy-split-on-death") return g.box && g.box->mobs.kinds.count("slime_medium") &&
                                           g.rec.value("enemy_splits", json(false)).is_object();
    if (id == "creature-pathfinding") return g.box ? g.box->mobs.nav.on : g.arena && g.arena->mobs.nav.on;
    if (id == "bot-opponents") return g.arena && g.arena->mobs.bots;
    if (id == "door-open") return g.pieces && std::any_of(g.pieces->list.begin(), g.pieces->list.end(), [](const Pieces::Piece& pc) {
      return pc.is == "door" && pc.d.contains("activation");
    });
    if (id == "enemy-walker-patrol") return g.arena && std::any_of(g.arena->mobs.live.begin(), g.arena->mobs.live.end(), [](const MobP& m) {
      return m->k().value("behaviour", "") == "walker";
    });
    if (id == "enemy-turret") return g.arena && std::any_of(g.arena->mobs.live.begin(), g.arena->mobs.live.end(), [](const MobP& m) {
      return m->k().value("behaviour", "") == "turret";
    });
    if (id == "shooting") return g.guns != nullptr;
    if (id == "ammo-clip-reload") return g.guns && g.guns->magazines;
    if (id == "jumping") return g.rec.value("ground_jump", json(true)) != false;
    if (id == "currency") return g.pack && g.rec.value("currency", json(false)).is_object();
    if (id == "scoreboard") return g.match && g.rec.value("scoreboard", json(false)) != false;
    if (id == "double-jump") return g.trav && g.trav->jumps > 1;
    if (id == "gliding") return g.trav && g.trav->cfg.contains("glide");
    if (id == "melee-attack") return g.arena && g.arena->melee;
    if (id == "boss-health-bar") return g.arena && g.rec.value("boss_health_bar", json(false)) != false;
    if (id == "boss-phases") {
      if (!g.box && !g.arena) return false;
      const auto& kinds = g.box ? g.box->mobs.kinds : g.arena->mobs.kinds;
      return std::any_of(kinds.begin(), kinds.end(), [](const auto& kind) { return kind.second->k.contains("boss"); });
    }
    if (id == "deck-building") return Deck::of(g) != nullptr;
    throw std::runtime_error("missing runtime check for " + id);
  };
  GodotRng rng(7);
  Game game;
  quiet(game, rng);
  game.ready();
  game.load_record(Game::prepare(authored));
  std::vector<bool> configured;
  for (const auto& entry : choices) configured.push_back(live(game, entry.at("id")));
  bool all = true;
  if (std::any_of(choices.begin(), choices.end(), [](const auto& c) { return c.at("id") == "camera-view-toggle"; })) {
    try {
      for (int frame = 0; frame < 960 && game.state == "loading"; ++frame) step(game);
      if (game.state == "title") game.menu_choose(0);
      verify_camera_views(game);
      printf("PASS camera views runtime: %s\n", prompt.c_str());
    } catch (const std::exception& e) {
      fprintf(stderr, "FAIL camera views runtime: %s: %s\n", prompt.c_str(), e.what());
      all = false;
    }
  }
  if (std::any_of(choices.begin(), choices.end(), [](const auto& c) { return c.at("id") == "enemy-split-on-death"; })) {
    try {
      for (int frame = 0; frame < 960 && game.state == "loading"; ++frame) step(game);
      if (game.state == "title") game.menu_choose(0);
      for (int frame = 0; frame < 60 && game.state == "play"; ++frame) step(game);
      verify_enemy_split(game, true);
      printf("PASS enemy split runtime: %s\n", prompt.c_str());
    } catch (const std::exception& e) {
      fprintf(stderr, "FAIL enemy split runtime: %s: %s\n", prompt.c_str(), e.what());
      all = false;
    }
  }
  for (size_t i = 0; i < choices.size(); ++i) {
    const std::string id = choices[i].at("id");
    json disabled = authored;
    disabled["mechanic_overlays"][i]["enabled"] = false;
    game.load_record(Game::prepare(disabled));
    bool ok = configured[i] && !live(game, id);
    for (size_t j = 0; j < choices.size(); ++j) {
      if (j == i) continue;
      const std::string other = choices[j].at("id");
      const bool expects_live = configured[j] && !(id == "shooting" && other == "ammo-clip-reload" && !game.guns);
      if (expects_live != live(game, other)) ok = false;
    }
    printf("%s %s: %s\n", ok ? "PASS" : "FAIL", id.c_str(), prompt.c_str());
    all &= ok;
  }
  game.free_all();
  printf("RESULT %s\n", all ? "PASS" : "FAIL");
  return all ? 0 : 1;
}

// --sim box_bot and walk only: achievements on, from a fresh progress file beside the scratch library; each one earned
// goes into `earned` as {id, t} (t: the run's seconds, read when it falls).
void sim_achievements(Game& g, json& earned, const double& t) {
  std::filesystem::remove(user_file("achievements.json"));
  Ach::on(g);
  json list = Ach::list(g.rec);
  auto inner = g.happened.sink; // the listeners run before the sink already
  g.happened = [&earned, &t, list, inner](const std::string& e, const std::string& w) {
    if (inner) inner(e, w);
    if (e == "achievement")
      for (auto& a : list)
        if (a.value("name", "") == w) earned.push_back({{"id", a["id"]}, {"t", std::round(t * 10) / 10}});
  };
}

// frames: every tick also drawn as the game worker draws it, timed (the 60 fps rule: none over 33 ms)
static int walk(const std::string& prompt, float seconds, uint64_t seed, const std::string& out, bool frames_too) {
  Game g;
  GodotRng rng(seed);
  quiet(g, rng);
  std::map<std::string, int> events;
  std::set<std::string> takes; // what can be picked up (its "use" event is a pickup)
  json rec = record(prompt);
  if (g_human_pace) rec["bot"]["seed"] = seed; // the run's seed is the pace's too: the same seed, the same time
  double goal_s = -1; // the first win
  const auto world = rec.find("world"); // reading optional data must keep fixed levels fixed
  if (world != rec.end() && world->is_object())
    for (const auto& b : world->value("biomes", json::array()))
      for (const auto& p : b.value("props", json::array()))
        if (p.contains("notable") && p.value("use", json::object()).value("take", 0.0) != 0) takes.insert(p["notable"]);
  int pickups = 0;
  json stuck = json::array(); // where the safety net fired (it should never)
  g.happened = [&](const std::string& e, const std::string& w) {
    events[e]++, pickups += e == "use" && takes.count(w);
    if (e == "stuck") stuck.push_back({{"pos", vec(g.player.position)}, {"dest", vec(g.dest())}, {"wall", g.player.on_wall}});
  };
  g.ready();
  g.ai = true;
  g.load_record(Game::prepare(rec));
  json earned = json::array();
  double now = 0;
  sim_achievements(g, earned, now);
  size_t log0 = Lib::read("res://library/bot_log.json", Json::array()).size();
  json trace = json::array(), decisions = json::array();
  float walked = 0, still = 0, longest_still = 0, last_yaw = g.yaw;
  int fast_turns = 0, max_chunks = 0;
  glm::vec3 anchor = g.player.position, last = g.player.position, dest(INF);
  Target target = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  double worst = 0;
  int over = 0;
  json long_ticks = json::array();
  int frames = (int)(seconds * 60);
  for (int f = 0; f < frames; f++) {
    auto t0 = std::chrono::steady_clock::now();
    { FrameTime ft(FP_SIM); step(g); }
    if (frames_too) {
      tv_frame(g, target, px);
      double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
      worst = std::max(worst, ms), over += ms > 33;
      if (std::string l = frame_report(ms); !l.empty()) long_ticks.push_back(l);
    }
    float t = (f + 1) / 60.0f;
    if (goal_s < 0 && g.wins > 0) goal_s = t;
    if (g_until_goal && goal_s >= 0) break;
    now = t;
    max_chunks = std::max(max_chunks, (int)g.gen.chunks.size());
    if (g.state == "play") {
      float d = glm::length(glm::vec2(g.player.position.x - last.x, g.player.position.z - last.z));
      walked += d < 5 ? d : 0;
      if (fabsf(fmodf(g.yaw - last_yaw + 9.42477796f, 6.28318531f) - 3.14159265f) > Game::TURN / 60.0f + 0.001f) fast_turns++;
      if (glm::distance(g.player.position, anchor) > 1.0f) anchor = g.player.position, still = 0;
      else longest_still = std::max(longest_still, still += 1.0f / 60);
    }
    last = g.player.position, last_yaw = g.yaw;
    if (g.dest() != dest && t <= 60) dest = g.dest(), decisions.push_back({{"t", t}, {"dest", vec(dest)}, {"kind", g.dest_kind()}});
    if ((f + 1) % 60 == 0 && t <= 60)
      trace.push_back({{"t", t}, {"state", g.state}, {"dest", vec(g.dest())}, {"kind", g.dest_kind()}, {"want", vec(g.want)}, {"pos", vec(g.player.position)}, {"yaw", g.yaw}});
  }
  Json log = Lib::read("res://library/bot_log.json", Json::array());
  json new_log = json::array();
  for (size_t i = log0; i < log.size(); i++) new_log.push_back(json::parse(log[i].dump()));
  json res = {{"prompt", prompt}, {"title", g.rec.value("title", "")}, {"seconds", seconds}, {"seed", seed}, {"pace", g_human_pace ? "human" : "fast"}, {"goal_s", goal_s}, {"walked_m", walked}, {"discoveries", g.discoveries},
              {"pickups", pickups}, {"falls", g.falls}, {"deaths", 0}, {"stuck_waits", g.stuck_waits}, {"bot_log_new", new_log}, {"longest_still_s", longest_still},
              {"fast_turns", fast_turns}, {"stuck_at", stuck}, {"max_chunks", max_chunks}, {"events", events}, {"end", vec(g.player.position)}, {"decisions", decisions}, {"trace", trace}, {"earned", earned}};
  if (frames_too) res["tick_ms_max"] = worst, res["ticks_over_33ms"] = over, res["long_ticks"] = long_ticks;
  std::ofstream(out) << res.dump(1);
  printf("%s: %.0f m in %.0f s, %d discoveries, %d pickups, %d falls, %d stuck waits, %zu bot_log entries, longest still %.1f s, %d fast turns, %d chunks at most\n",
         prompt.c_str(), walked, seconds, g.discoveries, pickups, g.falls, g.stuck_waits, new_log.size(), longest_still, fast_turns, max_chunks);
  printf("earned %zu achievements: %s\n", earned.size(), earned.dump().c_str());
  if (goal_s >= 0) printf("goal at %.1f s (%s pace)\n", goal_s, g_human_pace ? "human" : "fast");
  else printf("goal not reached in %.0f s (%s pace): %s at %.1f %.1f %.1f (floor %d); %s\n", seconds, g_human_pace ? "human" : "fast", g.state.c_str(), g.player.position.x,
              g.player.position.y, g.player.position.z, (int)g.player.on_floor, g.plan().c_str());
  if (frames_too) printf("frames: longest tick %.2f ms, %d over 33 ms, %zu over 20 ms\n", worst, over, long_ticks.size());
  g.free_all();
  return 0;
}

// The mover's numbers, from scripted keys on test ground (a flat slab; a step box; a ramp).
static int feel(const std::string& out) {
  GodotRng rng(1);
  uint8_t keys[512] = {};
  json mover = record("endless walking simulator through meadows, forests and ruins")["mover"];
  auto start = [&](Game& g, json items, std::function<float(float, float)> ground = nullptr) {
    quiet(g, rng);
    g.ready();
    g.ai = false;
    g.keys = keys;
    g.test_ground = ground;
    g.load_record(Game::prepare({{"title", "FEEL"}, {"genre", "Walking sim"}, {"items", items}, {"start", {0, 0, 0}}, {"goal", {0, 0, -1000}}, {"mover", mover}})); // game.gd needs a goal or a world
    while (g.state != "play") g.accept = true, step(g); // the loading screen, then Enter on the title
    g.yaw = 0, g.pitch = 0;
  };
  json slab = json::array({{{"p", {0, -0.25, 0}}, {"s", {80, 0.5, 80}}, {"c", "#556655"}}});
  json res;
  { // walk speed: W held for 3 s on flat ground
    Game g;
    start(g, slab);
    keys[SDL_SCANCODE_W] = 1;
    float reach = -1;
    for (int f = 0; f < 180; f++) {
      step(g);
      if (reach < 0 && glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)) >= 3.99f) reach = (f + 1) / 60.0f;
    }
    keys[SDL_SCANCODE_W] = 0;
    res["walk_speed"] = glm::length(glm::vec2(g.player.velocity.x, g.player.velocity.z)), res["walk_reach_s"] = reach;
    glm::vec3 eye = g.player.position + glm::vec3(0, Game::EYE, 0);
    res["camera_lag_m"] = glm::distance(glm::vec3(camera(g)[3]), eye);
    g.free_all();
  }
  { // a jump from standing
    Game g;
    start(g, slab);
    for (int f = 0; f < 10; f++) step(g);
    keys[SDL_SCANCODE_SPACE] = 1;
    step(g);
    keys[SDL_SCANCODE_SPACE] = 0;
    float top = 0, air = 1.0f / 60;
    for (int f = 0; f < 120 && !g.player.on_floor; f++) step(g), top = std::max(top, g.player.position.y), air += 1.0f / 60;
    res["jump_height"] = top, res["jump_s"] = air;
    g.free_all();
  }
  float step_ok = 0; // the highest step walked up onto without jumping
  for (int cm = 2; cm <= 40; cm++) {
    Game g;
    float hgt = cm / 100.0f;
    json items = slab;
    items.push_back({{"p", {0, hgt / 2, -4}}, {"s", {6, hgt, 4}}, {"c", "#888888"}});
    start(g, items);
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 90; f++) step(g);
    keys[SDL_SCANCODE_W] = 0;
    if (g.player.position.y >= hgt - 0.005f && g.player.position.z < -2.5f) step_ok = hgt;
    g.free_all();
  }
  res["highest_step_m"] = step_ok;
  int slope_ok = 0; // the steepest ramp walked up
  for (int deg = 5; deg <= 60; deg++) {
    Game g;
    float k = tanf(glm::radians((float)deg));
    start(g, json::array(), [k](float, float z) { return std::max(0.0f, -(z + 2)) * k; });
    keys[SDL_SCANCODE_W] = 1;
    for (int f = 0; f < 120; f++) step(g);
    keys[SDL_SCANCODE_W] = 0;
    if (g.player.position.z < -5.0f) slope_ok = deg;
    g.free_all();
  }
  res["steepest_slope_deg"] = slope_ok;
  res["mouse_rad_per_px"] = Game().look_speed;
  res["bot_turn_max_rad_s"] = Game::TURN;
  std::ofstream(out) << res.dump(1);
  printf("%s\n", res.dump().c_str());
  return 0;
}

// Stage 4b-2's judged views (godot_sandbox.gd scene_4b2: keep them alike): creatures close up (one pinned in place each
// tick), the village by day and night, a villager and its trades, the realms, the gateways, the boss with its bar, the
// bow drawn, an arrow stuck in a block, a torch-lit cave at night, a tamed animal.
static MobP g_pin;
static glm::vec3 g_pin_at;
static void box_scene_4b2(Game& g, const std::string& what, glm::ivec3 f) {
  Sandbox& b = *g.box;
  Mobs& mobs = b.mobs;
  g_pin = nullptr;
  bool ours = what.rfind("mob_", 0) == 0 || what.rfind("village", 0) == 0 || what.rfind("realm_", 0) == 0 || what.rfind("gateway_", 0) == 0 ||
              what == "villager" || what == "trade" || what == "boss" || what == "bow" || what == "arrow" || what == "torch_cave" || what == "tamed";
  if (!ours) return;
  mobs._spawn_t = 1e9, mobs.live.clear();
  g.yaw = 0, g.pitch = -0.1f;
  auto put = [&](glm::ivec3 c, const char* name) { b.vox.set_block(c, b.vox.ids[name]); };
  auto pin = [&](const std::string& name, glm::vec3 at) {
    g_pin = mobs.spawn(name, at), g_pin_at = at;
    if (g_pin) g_pin->t = 99.0, g_pin->dir = glm::vec3(0);
    return g_pin;
  };
  glm::vec3 front = glm::vec3(f) + glm::vec3(0.5f, 0, -2.5f);
  if (what.rfind("mob_", 0) == 0) {
    std::string name = what.substr(4);
    bool big = name == "dragon_red";
    pin(name, big ? glm::vec3(f) + glm::vec3(0.5f, 2, -9.5f) : front);
    g.pitch = big ? 0.05f : -0.2f;
  }
  if (what == "villager" || what == "trade") {
    pin("h_farmer", front);
    g.pitch = -0.05f;
    if (what == "trade") { // the use button on it: its trades in the bag screen
      b.add("raw_meat", 3);
      glm::vec3 d = front + glm::vec3(0, 1, 0) - b.eye();
      g.yaw = atan2f(-d.x, -d.z), g.pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
      b.use_press();
    }
  }
  if (what == "tamed") {
    if (MobP w = pin("wolf", glm::vec3(f) + glm::vec3(1.5f, 0, -2.5f))) w->tame = true;
    g.pitch = -0.2f;
  }
  if (what.rfind("village", 0) == 0 && !b.village.empty()) { // 12 m south of its middle, looking north over the field
    b.day = what == "village_night" ? 0.75 : 0.25;
    glm::vec3 at = b.village.center + glm::vec3(0, 0, 12);
    b.spawn(at);
    mobs._villagers();
  }
  if (what.rfind("realm_", 0) == 0 || what == "boss") { // through the veil: the realm's middle, its way home ahead
    b.vox.sync = true;
    b.realm.travel(what == "boss" ? "steppe" : what.substr(6));
    if (what == "boss") g.pitch = 0.35f;
  }
  if (what.rfind("gateway_", 0) == 0) { // a gateway built by hand 4 m ahead and woken with its key
    glm::ivec3 gb = f + glm::ivec3(0, 0, -4);
    for (int x = -2; x < 3; x++)
      for (int y = 0; y < 5; y++) b.vox.set_block(gb + glm::ivec3(x, y, 0), 0);
    if (what == "gateway_kiln") {
      for (int y = 0; y < 3; y++) put(gb + glm::ivec3(-1, y, 0), "copper_block"), put(gb + glm::ivec3(1, y, 0), "copper_block");
      for (int x : {-1, 0, 1}) put(gb + glm::ivec3(x, 3, 0), "copper_block");
      b.realm.activate(gb + glm::ivec3(1, 0, 0), "kiln");
      g.pitch = 0.05f;
    } else {
      for (int z : {-1, 0, 1})
        for (int x : {-1, 0, 1}) put(gb + glm::ivec3(x, -1, z), "ember_block");
      b.realm.activate(gb + glm::ivec3(0, -1, 0), "steppe");
      g.pitch = -0.2f;
    }
  }
  if (what == "bow" || what == "arrow") {
    b.inv[8] = Slot{"bow", 1, 120}, b.inv[12] = Slot{"arrow", 16};
    b.select(8);
    if (what == "bow") b._rmb = true; // drawn: held for the picture's half second
    else {
      glm::ivec3 c = f + glm::ivec3(0, 1, -4);
      for (int y = 0; y < 3; y++) put(f + glm::ivec3(0, y, -4), "stone");
      glm::vec3 d = glm::vec3(c) + glm::vec3(0.3f, 0.6f, 1.0f) - b.eye();
      g.yaw = atan2f(-d.x, -d.z), g.pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
      b.bow.shoot(1.0f);
      g.yaw += 0.3f, g.pitch -= 0.05f; // a little aside: the stuck arrow seen from the side
    }
  }
  if (what == "torch_cave") { // a stone room round the player at midnight, one torch in it
    b.day = 0.75;
    for (int x = -3; x < 4; x++)
      for (int y = -1; y < 4; y++)
        for (int z = -5; z < 3; z++) {
          bool inside = x > -3 && x < 3 && y >= 0 && y < 3 && z > -5 && z < 2;
          b.vox.set_block(f + glm::ivec3(x, y, z), inside ? 0 : b.vox.ids["stone"]);
        }
    put(f + glm::ivec3(1, 0, -3), "torch");
    g.pitch = -0.2f;
  }
}

// The block sandbox's fixed scene for its pictures, as engine/tools/godot_sandbox.gd scene() sets Godot's (keep them
// alike): the human at the record's start looking a little down, noon, a known bag, some health lost; then the screen
// `what` names. Returns where the mouse rests (on an open screen).
static glm::vec2 box_scene(Game& g, const std::string& what) {
  Sandbox& b = *g.box;
  b.spawn(v3(g.rec.value("start", json{0, 0, 0})));
  g.yaw = 0.5f, g.pitch = -0.25f;
  b.day = what == "night" ? 0.75f : 0.25f;
  for (auto& s : b.inv) s = Slot{};
  struct { int i; const char* item; int n; } bag[] = {{0, "stone_pick", 1}, {1, "planks", 37}, {2, "torch", 12}, {3, "raw_meat", 3}, {4, "glass", 5}, {5, "cobble_stair", 8},
      {6, "log", 1}, {7, "iron_sword", 1}, {9, "dirt", 64}, {10, "stone", 20}, {11, "copper_ingot", 4}, {13, "bread", 2},
      {20, "workbench", 1}, {27, "sand", 6}, {30, "stick", 7}, {31, "iron_ore", 5}, {35, "seeds", 9}};
  auto slot = [](const char* item, int n, int wear = -1) { Slot s{item, n}; if (wear >= 0) s.wear = wear; return s; };
  for (auto& x : bag) {
    int uses = b.items[x.item].uses;
    b.inv[x.i] = slot(x.item, x.n, std::string(x.item) == "stone_pick" ? uses / 2 : uses > 0 ? uses : -1);
    b.bench.seen.insert(x.item);
  }
  b.select(what == "hand_tool" ? 0 : what == "hand_item" ? 3 : 1);
  b.life.hp = 13, b.life.hunger = 15, b.life.xp = 37;
  b.armour = slot("iron_armour", 1, b.items["iron_armour"].uses);
  glm::ivec3 cell = b.feet() + glm::ivec3(0, 0, -2);
  if (what == "bag") {
    b.set_open(true);
    b.bench.grid[0] = slot("log", 1), b.bench.hand = slot("planks", 5);
  } else if (what == "crafting") {
    b.set_open(true, "bench");
    b.bench.helper = true;
    b.bench.show_ghost(b.bench.known()[4]);
    b.bench.grid[0] = slot("planks", 1), b.bench.grid[4] = slot("stick", 1), b.bench.hand = slot("stick", 6);
  } else if (what == "furnace") {
    b.vox.set_block(cell, b.vox.ids["furnace"]);
    b.set_open(true, "furnace", cell);
    auto& fur = b.bench.furnace(cell);
    fur[0] = slot("iron_ore", 3), fur[1] = slot("log", 2), fur[2] = slot("iron_ingot", 1);
  } else if (what == "chest") {
    b.vox.set_block(cell, b.vox.ids["chest"]);
    b.set_open(true);
    b.chest_at = cell;
    auto& c = b.world.chest(cell);
    c[0] = slot("cobble", 30), c[4] = slot("bread", 1), c[26] = slot("copper_ingot", 12);
  } else if (what == "death") {
    b.life.hurt(999);
  }
  // the judged world views (stage 4b-1 pictures): blocks set straight into the world, as godot_sandbox.gd sets them
  glm::ivec3 f = b.feet();
  auto fill = [&](glm::ivec3 lo, glm::ivec3 hi, const char* name) {
    for (int x = lo.x; x <= hi.x; x++)
      for (int y = lo.y; y <= hi.y; y++)
        for (int z = lo.z; z <= hi.z; z++) b.vox.set_block(f + glm::ivec3(x, y, z), b.vox.ids[name]);
  };
  if (what.rfind("world_", 0) == 0) g.pitch = -0.1f;
  if (what == "blocks") { // two rows of block types 4 m ahead, close enough to see the texels
    g.yaw = 0, g.pitch = -0.12f;
    fill({-3, 0, -3}, {2, 3, -1}, "air");
    const char* rows[2][6] = {{"grass", "dirt", "stone", "iron_ore", "copper_ore", "sand"}, {"log", "leaves", "planks", "cobble", "stone_bricks", "crystal_ore"}};
    for (int y = 0; y < 2; y++)
      for (int x = 0; x < 6; x++) fill({x - 3, y, -4}, {x - 3, y, -4}, rows[y][x]);
  }
  if (what == "water_glass") { // a pool sunk into the ground, a glass wall behind it, one glass block beside it
    g.yaw = 0, g.pitch = -0.45f;
    fill({-2, 0, -4}, {1, 3, -1}, "air");
    fill({-2, -1, -3}, {1, -1, -2}, "water");
    fill({-2, 0, -4}, {1, 1, -4}, "glass");
    fill({-2, 0, -1}, {-2, 0, -1}, "glass");
  }
  if (what == "seam") { // the eye on the chunk border x = 16 k, looking along it
    g.player.position.x = floorf(g.player.position.x / Voxel::W) * Voxel::W;
    g.yaw = 0, g.pitch = -0.35f;
  }
  box_scene_4b2(g, what, f);
  b._ui_dirty = true;
  return what == "bag" || what == "crafting" || what == "furnace" || what == "chest" || what == "trade" ? glm::vec2(178, 128) : glm::vec2(-1);
}

// A picture of the game as the television shows it, after `seconds` of auto-play, in one of the judged situations.
// A block sandbox waits for play and then sets box_scene (seconds is not used).
static int pic(const std::string& prompt, uint64_t seed, float seconds, const std::string& what, const std::string& out, int w, int h) {
  Game g;
  GodotRng rng(seed);
  quiet(g, rng);
  g.ready();
  g.ai = true;
  json rec = record(prompt);
  if (what.rfind("world_", 0) == 0) rec["sandbox"]["seed"] = atof(what.c_str() + 6); // world_<seed>: the template with another seed
  // "view <map> <x> <z> <yaw> <pitch> <y>": a tactical map, the human standing there (y: the eye's height over the
  // ground, for an overview; <map> -1: any other game); "mapscreen <map>": its map screen open
  int tmap = -1;
  float vx = 0, vz = 0, vyaw = 0, vpitch = 0, vy = 0;
  bool view = sscanf(what.c_str(), "view %d %f %f %f %f %f", &tmap, &vx, &vz, &vyaw, &vpitch, &vy) == 6, mapscreen = sscanf(what.c_str(), "mapscreen %d", &tmap) == 1;
  if ((view || mapscreen) && tmap >= 0 && rec.contains("tactical")) rec["tactical"]["map"] = tmap, rec["tactical"]["pick"] = 0, rec["match"].erase("lobby");
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < (int)(seconds * 60); f++) step(g), std::this_thread::sleep_for(std::chrono::microseconds(g.box ? 300 : 0)); // a block world streams on its threads meanwhile
  printf("pic '%s': title '%s', state %s, %s; auto-player: %s\n", prompt.c_str(), g.rec.value("title", "").c_str(), g.state.c_str(), g.box ? "block world" : "walking sim", g.plan().c_str()); // the smoke-run's goal and plan line
  auto place = [&](glm::vec3 at, float back) { // the human stands `back` metres south of it, looking north at it
    g.ai = false, g.state = "play";
    g.player.position = glm::vec3(at.x, (float)g.gen.height(at.x, at.z + back), at.z + back), g.player.velocity = glm::vec3(0);
    g.yaw = 0, g.pitch = -0.15f;
    for (int f = 0; f < 5; f++) step(g);
  };
  if (what == "creature") {
    glm::vec3 best(INF);
    for (auto& k : g.creatures)
      if (glm::vec3 p = glm::vec3(g.gen.chunks[k.chunk].items[k.item].at[3]); glm::length(p) < glm::length(best)) best = p;
    place(best, 2.6f);
  }
  if (what == "pickup") {
    glm::vec3 best(INF);
    for (auto& [c, list] : g.gen.notables)
      for (auto& n : list)
        if (n.use.value("take", 0.0) != 0 && !g.gen.seen.count(n.key) && glm::distance(n.at, g.player.position) < glm::distance(best, g.player.position)) best = n.at; // the nearest not yet taken
    place(best, 3.0f);
  }
  if (what == "gatefound") { // the HUD during play: GATE 1 FOUND, a few frames after the first gate
    for (int f = 0; f < 7200 && g.wins < 1; f++) step(g);
    for (int f = 0; f < 5; f++) step(g);
  }
  if (what == "gate") place(g.gen.next_gate(g.player.position), 5.0f);
  if (what.rfind("pause", 0) == 0 && !g.box) g.ai = false, g.set_pause(true), g.page = what == "pause_controls" ? 1 : what == "pause_options" ? 2 : 0;
  if (view) g.guns = nullptr, g.ai = false, g.fp = true, g.player.position = glm::vec3(vx, vy, vz), g.player.velocity = glm::vec3(0), g.yaw = vyaw, g.pitch = vpitch; // fp: the eye itself, no body or held gun in the shot
  if (mapscreen && g.map) g.map->open = true;
  // "top" or "top <x> <z> <half_width>": the whole fixed level straight down, flat projection, -z up the page, +x right;
  // bounds from the level's solids and items unless given; no fog, no vertex snap, no body or HUD; a json beside it
  float tx = 0, tz = 0, thw = 0, ylo = 1e9f, yhi = -1e9f;
  bool top = what == "top" || sscanf(what.c_str(), "top %f %f %f", &tx, &tz, &thw) == 3;
  if (top) {
    w = std::clamp(w, 16, 2048), h = std::clamp(h, 16, 2048);
    glm::vec3 lo(1e9f), hi(-1e9f);
    auto grow = [&](glm::vec3 c, glm::vec3 half) { lo = glm::min(lo, c - half), hi = glm::max(hi, c + half); };
    for (auto& s : g.level.solids) grow(s.centre, glm::vec3(glm::length(glm::vec2(s.size.x, s.size.z)) / 2, s.size.y / 2, glm::length(glm::vec2(s.size.x, s.size.z)) / 2)); // any yaw fits
    for (auto& p : g.level.items) grow(glm::vec3(p.at[3]), glm::vec3(0.5f));
    if (lo.x > hi.x) lo = glm::vec3(-10), hi = glm::vec3(10); // nothing placed: 20 m round the origin
    ylo = lo.y, yhi = hi.y;
    if (what == "top") tx = (lo.x + hi.x) / 2, tz = (lo.z + hi.z) / 2, thw = std::max((hi.x - lo.x) / 2, (hi.z - lo.z) / 2 * w / h) * 1.02f;
    g.guns = nullptr, g.orbit = nullptr, g.ai = false, g.fp = true; // nothing of the player in the shot
  }
  if (what == "game_only") g.ai = false, g.hud = "Game only: numpad - to return", g.hud_t = 2.0f;
  glm::vec2 pointer(-1);
  if (g.box) {
    for (int f = 0; f < 6000 && !(g.state == "play" && g.box->ready_to_show()); f++) step(g), std::this_thread::sleep_for(std::chrono::microseconds(300));
    g.set_ai(false); // two steps for the sandbox to see the hand-over (it shuts any screen) before the scene is set
    for (int f = 0; f < 2; f++) step(g);
    pointer = box_scene(g, what);
    for (int f = 0; f < 30; f++) {
      if (g_pin) g_pin->p = g_pin_at, g_pin->v = glm::vec3(0);
      if (f == 10 && what.rfind("pause", 0) == 0) // once the bars show the scene (they stand still while paused)
        g.set_pause(true), g.page = what == "pause_controls" ? 1 : what == "pause_options" ? 2 : 0;
      step(g), std::this_thread::sleep_for(std::chrono::microseconds(300));
    }
  }
  Target t = target_create(w, h);
  auto shoot = [&](const std::string& path) {
    glBindFramebuffer(GL_FRAMEBUFFER, t.fbo);
    glViewport(0, 0, w, h);
    glm::mat4 cam = camera(g);
    View v = g.level.env;
    if (g.box) g.box->env(v);
    Clock::env(g, v);
    v.view = glm::inverse(cam);
    v.proj = glm::perspective(glm::radians(g.fp ? 70.0f : 50.0f), (float)w / h, 0.2f, 120.0f);
    float thh = thw * h / w;
    if (top) { // the camera 5 m over the highest thing, the far plane 5 m under the lowest
      v.view = glm::lookAt(glm::vec3(tx, yhi + 5, tz), glm::vec3(tx, yhi + 4, tz), glm::vec3(0, 0, -1));
      v.proj = glm::ortho(-thw, thw, -thh, thh, 0.1f, yhi - ylo + 10), v.fog = glm::vec3(0), v.snap_off = true;
    }
    v.w = w, v.h = h;
    if (g.relay) g.relay->render_views(g, v);
    ps1_begin(v);
    g.draw(v.view);
    if (g.relay) {
      g.relay->draw_windows(v);
      if (!top && g.state == "play" && g.relay->projector_visible(g)) g.relay->draw_projector(cam);
    }
    ps1_end();
    if (!top) hand_draw(g, cam);
    std::vector<uint8_t> px(w * h * 4);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    if (!top) hud_draw(g, px.data(), w, h, pointer);
    else { // what the judging tool needs to lay a plan over the picture
      json c = {{"metres_per_pixel", 2 * thw / w}, {"centre", {tx, tz}}, {"half_width", thw}, {"half_height", thh}, {"size", {w, h}}, {"y_range", {ylo, yhi}},
                {"up_the_page", "-z"}, {"corners", {{"top_left", {tx - thw, tz - thh}}, {"top_right", {tx + thw, tz - thh}}, {"bottom_left", {tx - thw, tz + thh}}, {"bottom_right", {tx + thw, tz + thh}}}}};
      std::ofstream(path.substr(0, path.size() - 4) + ".json") << c.dump(1);
    }
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(path.c_str(), w, h, 4, px.data(), w * 4);
  };
  shoot(out);
  if (getenv("ORE_PIC_NEXT")) step(g), shoot(out.substr(0, out.size() - 4) + "_next.png"); // one step later, standing still: flicker
  printf("%s: state %s at %.2f,%.2f,%.2f yaw %.3f\n", out.c_str(), g.state.c_str(), g.player.position.x, g.player.position.y, g.player.position.z, g.yaw);
  g.free_all();
  return 0;
}

#include "doomer_take.inc"

// Play a recorded first-person route with the same input path used by a player.
static int relay_route(const std::string& filename, const std::string& output, const std::string& only, bool autoplay) {
  const json script = read_json(filename);
  if (!script.is_object() || !script.contains("sections")) return 2;
  if (script.contains("saved_campaign_stage")) {
    const auto title = script.at("menu_prompt").get<std::string>();
    write_atomic(user_file("levels.json"), json({{title,script.at("saved_campaign_stage")}}).dump());
  }
  std::filesystem::create_directories(output);
  GodotRng rng(42);
  Game g;
  uint8_t keys[SDL_SCANCODE_COUNT] = {};
  quiet(g, rng);
  std::vector<std::pair<std::string, std::string>> events;
  g.happened = [&](const std::string& kind, const std::string& name) { events.emplace_back(kind, name); };
  g.ready();
  g.ai = autoplay;
  g.keys = keys;
  Ach::on(g);

  // Recorded input belongs to this section. A wait can span the frame that earns its exit.
  auto run = [&](int frames) { for (int frame = 0; frame < frames && g.state == "play"; ++frame) step(g); };
  auto aim_at = [&](glm::vec3 target) {
    auto d = target - (g.player.position + glm::vec3(0, Game::EYE, 0));
    if (glm::length(d) < 0.0001f) return;
    g.yaw = atan2f(-d.x, -d.z);
    g.pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
  };
  auto forward = [&](glm::vec3 world) {
    g.yaw = atan2f(-world.x, -world.z);
    keys[SDL_SCANCODE_W] = 1;
    step(g);
    keys[SDL_SCANCODE_W] = 0;
  };
  auto capture = [&](const std::string& basename, int w = game_resolution.w, int h = game_resolution.h, bool hd_ui = false) {
    auto target = target_create(w, h);
    auto cam = camera(g);
    View v = g.level.env;
    v.view = glm::inverse(cam);
    v.proj = glm::perspective(glm::radians(70.f), (float)w / h, .2f, 120.f);
    v.w = w, v.h = h;
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, w, h);
    if (!(g.seats && Seats::draw(g, v, w, h, 1))) {
      g.relay->render_views(g, v);
      glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
      glViewport(0, 0, w, h);
      ps1_begin(v);
      g.draw(v.view);
      g.relay->draw_windows(v);
      if (g.state == "play" && g.relay->projector_visible(g)) g.relay->draw_projector(cam);
      ps1_end();
    }
    std::vector<uint8_t> px(w * h * 4);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    if (hd_ui && !Relay::look(g.rec).empty()) {
      std::vector<uint8_t> presented;
      hud_present(g, px.data(), {w, h}, full_hd, presented);
      px.swap(presented);
      w = full_hd.w, h = full_hd.h;
    } else {
      if (hd_ui) {
        std::vector<uint8_t> expanded;
        expand_scene(px.data(), {w, h}, full_hd, expanded);
        px.swap(expanded);
        w = full_hd.w, h = full_hd.h;
      }
      if (g.seats) Seats::hud(g, px.data(), w, h, glm::vec2(-1), hd_ui);
      else hud_draw(g, px.data(), w, h);
    }
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((output + "/" + basename + ".png").c_str(), w, h, 4, px.data(), w * 4);
    glDeleteFramebuffers(1, &target.fbo);
    glDeleteTextures(1, &target.tex);
    glDeleteRenderbuffers(1, &target.depth);
  };

  json report = json::array();
  auto finish = [&](int code) {
    std::ofstream(output + "/route.json") << report.dump(1) << '\n';
    g.free_all();
    return code;
  };
  for (const auto& spec : script["sections"]) {
    const auto id = spec.at("section").get<std::string>();
    const auto prompt = spec.at("prompt").get<std::string>();
    if (!only.empty() && id != only) continue;
    const bool shortcut_probe = script.value("probe_shortcuts", false);
    if (report.empty() || shortcut_probe) {
      const std::string entry = only.empty() ? script.value("menu_prompt", prompt) : prompt;
      json initial = record(entry);
      if (!only.empty() || shortcut_probe) {
        initial.erase("campaign_routes");
        initial.erase("front");
      }
      g.load_record(Game::prepare(initial));
      for (int i = 0; i < 900 && (g.state != "title" || g.load_visible); ++i) step(g);
      if (g.state != "title") return finish(2);
      if (id == "a01" && g.relay) capture("00-new-game");
      if (only.empty() && script.value("capture_menu", false) && g.relay) capture("menu");
      if (only.empty() && script.value("auto_title", false)) {
        printf("AUTOMENU fresh choices %s\n", json(g.menu_items()).dump().c_str());
        g.ai = true;
        for (int i = 0; i < 900 && g.state == "title"; ++i) step(g);
        g.ai = autoplay;
        if (g.state == "title") return finish(1);
      } else if (only.empty() && script.contains("title_choice")) {
        const auto choices = g.menu_items();
        auto picked = std::find(choices.begin(), choices.end(), script.at("title_choice").get<std::string>());
        if (picked == choices.end()) return finish(1);
        g.menu_choose(static_cast<int>(picked - choices.begin()));
      } else {
        g.accept = true;
      }
      step(g);
      if (only.empty()) for (const auto& choice : script.value("menu_choices", json::array())) {
        const auto items = g.menu_items();
        const std::string label = choice.get<std::string>();
        const auto pick = std::find(items.begin(), items.end(), label);
        if (g.state != "title" || g.front < 0 || pick == items.end()) {
          fprintf(stderr, "Campaign menu failed to offer %s\n", label.c_str());
          return finish(1);
        }
        g.menu_choose(static_cast<int>(pick - items.begin()));
        step(g);
      }
    }
    bool saw_transfer = false;
    for (int i = 0; i < 900 && (g.state != "play" || g.rec.value("prompt", "") != prompt); ++i) {
      if (spec.contains("expect_transfer") && g.state == "loading" && g.rec.value("prompt", "") == prompt) {
        if (g.transfer_screen != spec.at("expect_transfer").get<std::string>() ||
            g.load_visible == (g.transfer_screen == "passage")) return finish(1);
        if (!saw_transfer && (g.transfer_screen == "passage" || g.load_t >= .8f)) {
          capture("transfer-" + id);
          saw_transfer = true;
        }
      }
      step(g);
    }
    if (spec.contains("expect_transfer") && !saw_transfer) return finish(1);
    if (g.state != "play" || g.rec.value("prompt", "") != prompt || !g.relay) {
      fprintf(stderr, "%s: sequence did not load from the previous level (%s, %s)\n",
              id.c_str(), g.state.c_str(), g.rec.value("prompt", "").c_str());
      return finish(1);
    }
    events.clear();
    for (int i = 0; i < 90 && g.load_visible; ++i) step(g);
    if (shortcut_probe) {
      const auto goal = v3(spec.at("goal"));
      const bool jump = spec.value("jump", false);
      const auto spawn = g.player.position;
      float distance = glm::distance(spawn, goal);
      int airborne_frames = 0, moving_frames = 0;
      for (int frame = 0; frame < 3600 && moving_frames < 720 && g.state == "play"; ++frame) {
        if (Trig::locked(g)) { step(g); continue; }
        ++moving_frames;
        const auto toward = goal - g.player.position;
        const bool near = glm::length(glm::vec2(toward.x, toward.z)) < .13f;
        keys[g.key("jump")] = jump && !near && moving_frames % 38 == 12;
        if (near) step(g); else forward(toward);
        keys[g.key("jump")] = 0;
        if (!g.player.on_floor) ++airborne_frames;
        distance = std::min(distance, glm::distance(g.player.position, goal));
      }
      report.push_back({{"id",id},{"jump",jump},{"cleared",g.state == "win"},
                        {"status",g.relay->status()},{"closest_goal_m",distance},
                        {"moving_frames",moving_frames},{"airborne_frames",airborne_frames},
                        {"spawn",vec(spawn)},{"end",vec(g.player.position)},{"events",events}});
      continue;
    }
    if (id == "a01") {
      aim_at({-1.73f, 1.35f, -1.3f});
      capture("01-motel");
      aim_at({2.58f, 1.40f, -.56f});
      capture("01-motel-desk");
    }
    if (id == "a02") {
      aim_at({0.8f, 1.05f, -2.0f});
      capture("02-first-test");
    }
    int index = 0;
    bool ok = true;
    if (autoplay) for (int i = 0; i < 10800 && g.state == "play"; ++i) step(g);
    else for (const auto& action : spec["actions"]) {
      ++index;
      if (action.contains("aim")) aim_at(v3(action["aim"]));
      if (action.contains("wait")) {
        const int frames = (int)std::round(action["wait"].get<float>() * 60);
        if (id == "a01" && frames > 500) {
          run(230);
          capture("01-motel-after-storm");
          run(225);
          capture("01-shutter-reveal");
          run(frames - 455);
        } else run(frames);
      }
      if (action.contains("shoot")) {
        const size_t before = events.size();
        g.relay->buttons = action["shoot"] == 0 ? 1 : 4;
        step(g);
        const int colour = action["shoot"].get<int>();
        const auto fired = std::find_if(events.begin() + before, events.end(), [&](const auto& event) {
          return event.first == (colour == 0 ? "portal_blue" : "portal_orange");
        });
        ok = (fired != events.end()) == action.value("expect_placed", true);
        if (ok && action.contains("surface")) ok = fired != events.end() && fired->second == action.at("surface").get<std::string>();
        g.relay->buttons = 0;
        run(2);
      }
      if (action.contains("use")) {
        keys[SDL_SCANCODE_E] = 1;
        step(g);
        keys[SDL_SCANCODE_E] = 0;
        run(2);
      }
      if (action.contains("jump")) {
        keys[g.key("jump")] = 1;
        step(g);
        keys[g.key("jump")] = 0;
      }
      if (action.contains("drive"))
        for (int frame = 0; frame < (int)(action["seconds"].get<float>() * 60); ++frame)
          forward(v3(action["drive"]));
      if (action.contains("walk_through")) {
        const int crossed = g.relay->traversals;
        for (int i = 0; i < 250 && g.relay->traversals == crossed; ++i)
          forward(v3(action["axis"]));
        ok = g.relay->traversals > crossed;
      }
      if (action.contains("walk")) {
        auto destination = v3(action["walk"]);
        float stop = action.value("stop", .21f);
        for (int frame = 0; frame < 560 && g.state == "play"; ++frame) {
          auto d = destination - g.player.position;
          if (glm::length(glm::vec2(d.x, d.z)) < stop) break;
          forward(d);
        }
        if (g.state == "play" && !action.value("moving", false)) run(12);
        ok = g.state == "win" || glm::distance(destination, g.player.position) < action.value("tolerance", .65f);
      }
      if (action.contains("flag")) ok = g.flag(action["flag"].get<std::string>());
      if (action.contains("crossings")) ok = g.relay->traversals >= action["crossings"].get<int>();
      if (action.contains("flings")) ok = g.relay->flings >= action["flings"].get<int>();
      if (action.contains("await_win")) {
        const float timeout = std::clamp(action["await_win"].get<float>(), 0.f, 120.f);
        for (int i = 0; i < static_cast<int>(timeout * 60) && g.state == "play"; ++i) step(g);
        ok = ok && g.state == "win";
      }
      if (action.contains("capture")) {
        const auto name = action["capture"].get<std::string>();
        if (action.value("small_view", false)) capture(name, 276, 191);
        else if (action.value("full_hd_ui", false)) capture(name, game_resolution.w, game_resolution.h, true);
        else capture(name);
      }
      if (!ok) {
        fprintf(stderr,"%s: input %d %s failed at %s (%s)\n", id.c_str(), index,
                action.dump().c_str(), vec(g.player.position).dump().c_str(), g.relay->status().c_str());
        capture(id + "-failure");
        break;
      }
    }
    auto seen = [&](const auto& event) { return std::find(events.begin(), events.end(), event) != events.end(); };
    json missing = json::array();
    for (const auto& event : spec.value("required_events", json::array())) {
      const auto expected = event.get<std::pair<std::string,std::string>>();
      if (!seen(expected)) missing.push_back(event);
    }
    auto next_event = events.begin();
    for (const auto& event : spec.value("ordered_events", json::array())) {
      const auto expected = event.get<std::pair<std::string,std::string>>();
      next_event = std::find(next_event, events.end(), expected);
      if (next_event == events.end()) { missing.push_back(event); break; }
      ++next_event;
    }
    for (const auto& goal : spec.value("achievements", json::array())) {
      const auto expected = std::make_pair(std::string("achievement"), goal.get<std::string>());
      if (!seen(expected)) missing.push_back(expected);
    }
    const bool reached_end = ok && g.state == "win" && missing.empty() &&
        g.hud.find(spec.value("end_caption", "")) != std::string::npos &&
        glm::distance(g.player.position, v3(spec["goal"])) < 1.05f;
    report.push_back({{"id",id},{"passed",reached_end},{"step",index},{"state",g.state},
                      {"human_seconds",g.human_s},{"bot_seconds",g.bot_s},
                      {"position",vec(g.player.position)},{"status",g.relay->status()},
                      {"ending",g.hud},{"relay",g.relay->save()},{"events",events},{"missing",missing}});
    printf("%s %s at %s (%.1f seconds)\n", id.c_str(), reached_end ? "PASS" : "FAIL",
           vec(g.player.position).dump().c_str(), autoplay ? g.bot_s : g.human_s);
    if (!g.relay->landing_checks.empty()) report.back()["launch_landings"] = g.relay->landing_checks;
    if (!reached_end) {
      if (!missing.empty()) fprintf(stderr, "%s: missing events %s\n", id.c_str(), missing.dump().c_str());
      return finish(1);
    }
    if (id == "a20") capture("20-ending");
    if (spec.value("capture_ending", false)) capture("ending");
    if (spec.contains("check_continue")) {
      const std::string target = spec.at("check_continue").get<std::string>();
      const std::string home = script.at("menu_prompt").get<std::string>();
      for (int i = 0; i < 1800 && !(g.state == "play" && g.rec.value("prompt", "") == target); ++i) step(g);
      if (g.state != "play" || g.rec.value("prompt", "") != target) return finish(1);
      g.load_record(Game::prepare(record(home)));
      for (int i = 0; i < 900 && (g.state != "title" || g.load_visible); ++i) step(g);
      const auto choices = g.menu_items();
      if (std::find(choices.begin(), choices.end(), "CONTINUE") == choices.end()) return finish(1);
      capture("continue-menu");
      g.ai = true;
      for (int i = 0; i < 1800 && !(g.state == "play" && g.rec.value("prompt", "") == target); ++i) step(g);
      g.ai = autoplay;
      const bool resumed = g.state == "play" && g.rec.value("prompt", "") == target;
      report.back()["resumed_checkpoint"] = resumed;
      if (!resumed) return finish(1);
    }
    if (spec.contains("return_to_title")) {
      const std::string home = spec.at("return_to_title").get<std::string>();
      for (int i = 0; i < 1800 && !(g.state == "title" && !g.load_visible && g.rec.value("prompt", "") == home); ++i) step(g);
      const bool returned = g.state == "title" && !g.load_visible && g.rec.value("prompt", "") == home;
      report.back()["returned_to_title"] = returned;
      if (!returned) return finish(1);
      capture("return-menu");
    }
  }
  if (report.empty()) return finish(2);
  printf("RESULT PASS (%zu sections)\n", report.size());
  return finish(0);
}

static const char* TEMPLATE = "endless walking simulator through meadows, forests and ruins";

// --sim checks: the game checks of tests/test_stream.gd (the endless world, the auto-player's wandering, a hand-back
// somewhere else, the walking sim's pause, a fixed level with a goal, bosses, the camera) on the real step function.
static int g_fails;
static std::atomic<long long> g_check_at{0}; // steady-clock ms of the last finished check, for the watchdog
static std::string g_last_check;             // written only by the main thread; read by the watchdog once it fires
static long long now_ms() { return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static void watchdog_start(); // the end of this file
void check(bool ok, const std::string& what) {
  printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str());
  g_fails += !ok;
  g_last_check = what, g_check_at = now_ms();
}
std::string fmt(const char* f, ...) {
  char b[512];
  va_list a;
  va_start(a, f);
  vsnprintf(b, sizeof b, f, a);
  va_end(a);
  return b;
}

// The sandbox template's world with another seed, as godot_voxel.gd dumps it: the 5 x 5 chunks setup makes round
// (x, z), every cell's id (hex, x + z * 16 + y * 256), each column's biome and top; then the world streamed out to its
// radius on the worker threads, each chunk's mesh time and triangles; and optionally a picture from there.
static int vox(uint64_t seed, const std::string& out, float x, float z, const std::string& png) {
  json rec = record("endless block world to mine, craft and build in");
  json spec = rec["sandbox"];
  spec["seed"] = (double)seed;
  Sandbox sb; // what sandbox.cpp prepare plans into the world: the village, then the realms' patches and gateways
  Voxel& v = sb.vox;
  sb.realm.box = &sb;
  glm::vec3 around(x, 0, z), start = v3(rec.value("start", json{0, 0, 0}));
  v.plan = [&] {
    if (!spec.contains("village") || spec["village"].get<bool>())
      sb.village = Village::plan(v, start, Lib::read("res://game/sandbox/village.json", Json::object()), (int)spec.value("seed", 1.0));
    sb.realm.plan(false);
  };
  v.setup(spec, around);
  Chunk mid = Voxel::chunk_of(around);
  json chunks = json::array();
  for (int dz = -2; dz <= 2; dz++)
    for (int dx = -2; dx <= 2; dx++) {
      Chunk c{mid.first + dx, mid.second + dz};
      std::string hex;
      for (uint8_t b : v.data[c]) hex += "0123456789abcdef"[b >> 4], hex += "0123456789abcdef"[b & 15];
      json biome = json::array(), top = json::array();
      for (int k = 0; k < Voxel::AREA; k++) {
        int wx = c.first * Voxel::W + k % Voxel::W, wz = c.second * Voxel::W + k / Voxel::W;
        biome.push_back(Voxel::_biome(v.weights(wx, wz))), top.push_back(v.top(wx, wz));
      }
      chunks.push_back({{"c", {c.first, c.second}}, {"cells", hex}, {"biome", biome}, {"top", top}, {"trees", v.trees[c].size()}});
    }
  double longest = 0; // the render thread's part of update() (taking jobs in, GL uploads)
  int frames = 0, want = (2 * v.radius + 1) * (2 * v.radius + 1);
  for (; frames < 2000; frames++) {
    auto t0 = std::chrono::steady_clock::now();
    v.update(around);
    longest = std::max(longest, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    if (v._jobs.empty() && v._ready.empty() && (int)v.meshes.size() >= want) break;
    std::this_thread::sleep_for(std::chrono::milliseconds(16));
  }
  json mesh = json::array();
  double total_ms = 0, worst_ms = 0;
  int tris = 0, most = 0;
  for (auto& [c, st] : v.mesh_stats) {
    mesh.push_back({{"c", {c.first, c.second}}, {"ms", st.first}, {"tris", st.second}});
    total_ms += st.first, worst_ms = std::max(worst_ms, st.first), tris += st.second, most = std::max(most, st.second);
  }
  double n = (double)std::max<size_t>(1, v.mesh_stats.size());
  json res = {{"seed", seed}, {"around", {x, z}}, {"chunks", chunks}, {"mesh", mesh}, {"stream_frames", frames}, {"update_longest_ms", longest},
              {"mesh_ms_mean", total_ms / n}, {"mesh_ms_max", worst_ms}, {"tris_mean", tris / n}, {"tris_max", most}, {"meshes", v.meshes.size()}};
  std::ofstream(out) << res.dump();
  printf("vox seed %llu: %zu meshes in %d frames, mesh %.2f ms mean / %.2f max (off-thread), %.0f triangles mean / %d max, update() at most %.2f ms\n",
         (unsigned long long)seed, v.meshes.size(), frames, total_ms / n, worst_ms, tris / n, most, longest);
  if (!png.empty()) { // a test picture from the column at (x, z), eye high, looking along +x a little down
    int w = 426, h = 240;
    Target t = target_create(w, h);
    glBindFramebuffer(GL_FRAMEBUFFER, t.fbo);
    glViewport(0, 0, w, h);
    int sx = (int)floorf(x), sz = (int)floorf(z);
    glm::vec3 eye(sx + 0.5f, v.surface(sx, sz) + 1.0f + 1.6f, sz + 0.5f);
    View view = world_build({{"sky", rec["sky"]}, {"ambient", rec["ambient"]}, {"sun", rec["sun"]}, {"fog_range", rec["fog_range"]}}).env;
    view.view = glm::lookAt(eye, eye + glm::vec3(1, -0.25f, 0.35f), {0, 1, 0});
    view.proj = glm::perspective(glm::radians(70.0f), (float)w / h, 0.2f, 120.0f);
    view.w = w, view.h = h;
    ps1_begin(view);
    v.draw();
    ps1_end();
    std::vector<uint8_t> px(w * h * 4);
    glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(png.c_str(), w, h, 4, px.data(), w * 4);
    int draws, drawn;
    ps1_counts(draws, drawn);
    printf("%s: %d draws, %d triangles\n", png.c_str(), draws, drawn);
  }
  v.free_all();
  return 0;
}

void sandbox_checks(); // sandbox_checks.cpp: tests/sandbox_test.gd and tests/mouse_test.gd ported
void achievement_checks(); // achievements.cpp
void ui_pack_checks();     // ui_pack_checks.cpp

// test_stream.gd _creature_checks, the motion's half: each category moved as ps1_creature.gd moves it (the index's half
// is in ore_tests). Returns the static creature's world, kept to check at the end that nothing moved it.
static double rot_x(const glm::mat4& m) { return atan2((double)m[1][2], (double)m[1][1]); } // rotation.x of a turn about x
static World creature_motion() {
  auto made = [](const std::string& name, Motion& m) {
    std::string glb = "res://assets/enemies/" + name + "/" + name + ".glb";
    World w = world_build({{"items", {{{"glb", glb}, {"p", {0, 0, 0}}}}}});
    json side = sidecar(glb);
    bool moves = !w.items.empty() && m.setup(w.items[0].model, side.is_object() ? side.value("anim", "static") : "static", false, glb, w.items[0].c);
    return std::make_pair(std::move(w), moves);
  };
  auto node = [](const Motion& m, const char* name) {
    for (size_t i = 0; m.model && i < m.model->nodes.size(); i++)
      if (m.model->nodes[i].name == name) return (int)i;
    return -1;
  };
  Motion wolf;
  auto [ww, wmoves] = made("wolf", wolf);
  wolf.set_state("move"), wolf.velocity = glm::vec3(0, 0, 1.5f);
  bool pairs = wmoves;
  double swung = 0;
  int FL = node(wolf, "leg_FL"), FR = node(wolf, "leg_FR"), RL = node(wolf, "leg_RL"), RR = node(wolf, "leg_RR");
  for (int i = 0; i < 90 && pairs && FL >= 0 && FR >= 0 && RL >= 0 && RR >= 0; i++) {
    wolf.process(1.0f / 60, glm::mat4(1), glm::vec3(0, 50, 50));
    auto a = [&](int n) { return wolf.local.count(n) ? rot_x(wolf.local[n]) : 0.0; };
    swung = std::max(swung, fabs(a(FL)));
    pairs = pairs && fabs(a(FL) - a(RR)) < 1e-5 && fabs(a(FR) - a(RL)) < 1e-5 && fabs(a(FL) + a(FR)) < 0.001;
  }
  check(pairs && swung > 0.2 && FL >= 0, fmt("a quadruped's legs move in two diagonal pairs (largest swing %.2f rad)", swung));
  world_free(ww);
  Motion hop;
  auto [sw, smoves] = made("slime", hop);
  hop.set_state("move");
  double lo = 1, hi = 1, top = 0, under = 0;
  for (int i = 0; i < 84 && smoves; i++) { // two hops
    hop.process(1.0f / 60, glm::mat4(1), glm::vec3(0, 50, 50));
    glm::mat4 b = hop.local[0] * glm::inverse(hop.rest[0]); // the body's own scale and lift this frame
    double v = glm::length(glm::vec3(b[0])) * glm::length(glm::vec3(b[1])) * glm::length(glm::vec3(b[2]));
    lo = std::min(lo, v), hi = std::max(hi, v), top = std::max(top, (double)b[3].y), under = std::min(under, (double)b[3].y);
  }
  check(smoves && lo > 0.98 && hi < 1.02 && top > 0.05 && under >= -0.001, fmt("a blob hops (up %.2f m) keeping its volume (%.3f to %.3f) and never sinks into the ground", top, lo, hi));
  world_free(sw);
  Motion goblin;
  auto [gw, gmoves] = made("goblin", goblin);
  goblin.set_state("move");
  goblin.process(0.1f, glm::mat4(1), glm::vec3(0, 50, 50));
  check(gmoves && goblin.actor && goblin.actor->clip == "walk", "a humanoid creature is an actor playing the player's own walk clip from the one shared clip set");
  world_free(gw);
  Motion rat;
  auto [rw, rmoves] = made("rat", rat);
  check(!rmoves, "a static creature gets no motion node");
  std::string src = read_text(std::string(ORE_ROOT) + "/game/motion.cpp"), named;
  for (auto& e : read_json(res_path("res://assets/index.json")))
    if ((e.value("kind", "") == "enemy" || e.value("kind", "") == "critter") && std::regex_search(src, std::regex("\\b" + e.value("name", "") + "\\b"))) named += e.value("name", "") + " ";
  check(named.empty(), "the creature motion script names no creature: [" + named + "] (Ore: game/motion.cpp)");
  return std::move(rw);
}
static std::string pose_of(const World& w) { // every part's transform as the drawn world holds it
  std::string out;
  for (auto& p : w.items) {
    for (int i = 0; i < 16; i++) out += std::to_string(p.at[i / 4][i % 4]) + ",";
    out += std::to_string(p.local.size()) + ";";
    for (auto& n : p.model->nodes)
      for (float x : {n.pos.x, n.pos.y, n.pos.z, n.rot.w, n.rot.x, n.rot.y, n.rot.z, n.scale.x, n.scale.y, n.scale.z}) out += std::to_string(x) + ",";
  }
  return out;
}

// _forest_checks' old saved game: a ruins-only world made from any saved game's ruins biome (by name, not a named
// preset), put into this run's copy of prompts.json; then an AI answer naming the ruins borrows them from it.
static void old_ruins() {
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  Json ruins, from = Json::array();
  for (auto& [k, r] : lib["game"].items()) from.push_back(r);
  Json demoted = json_get(Lib::read("res://library/pregen/prompts_before_demote.json", Json::object()), "game", Json::object());
  for (auto& [k, r] : demoted.items()) from.push_back(r);
  for (auto& r : from)
    for (auto& b : json_get(json_get(r, "world", Json::object()), "biomes", Json::array()))
      if (ruins.is_null() && b.value("name", "") == "ruins") ruins = r, ruins["prompt"] = "test old ruins game", ruins["world"]["biomes"] = Json::array({b});
  lib["game"]["test old ruins game"] = ruins;
  Lib::write(Lib::PROMPTS, lib);
  WorldGen old;
  int things = 0;
  bool built = ruins.is_object();
  if (built) {
    old.setup(json::parse(ruins["world"].dump()), glm::vec3(0));
    for (auto& [c, w] : old.chunks) things += (int)w.items.size();
  }
  check(built && old.chunks.size() == 49 && things > 20 && old.spec["biomes"][old.ground(10, 10).first].value("name", "") == "ruins",
        fmt("an old saved game naming \"ruins\" still builds, on rolling ground (%d things)", things));
  old.free_all();
  Json borrowed = Lib::from_ai("game", "test walk through old ruins", {{"title", ""}, {"sky", ""}, {"biomes", {{{"name", "ruins"}, {"ground", ""}}}}, {"add", Json::array()}});
  Json bs = json_get(json_get(borrowed, "world", Json::object()), "biomes", Json::array());
  check(bs.size() == 1 && bs[0].value("name", "") == "ruins" && !json_get(bs[0], "props", Json::array()).empty(), "an AI answer naming an old biome the forest lacks takes it from a saved game");
}

// mechanics_test.gd: leaving a block world for a walking sim saves under the block world's own record (a scratch
// SAVE_DIR); and every kind of game the genre words build loads and the auto-player walks in it.
static void mechanics_games() {
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  std::string was = SandboxWorld::SAVE_DIR;
  SandboxWorld::SAVE_DIR = "user://mech_saves";
  json block = json::parse(lib["game"]["minecraft"].dump()), walk = json::parse(lib["game"]["endless walking simulator through meadows, forests and ruins"].dump());
  std::error_code ec;
  std::filesystem::remove(SandboxWorld::path_for(block), ec), std::filesystem::remove(SandboxWorld::path_for(walk), ec);
  {
    Game g;
    GodotRng rng(4);
    quiet(g, rng);
    g.ready();
    g.load_record(Game::prepare(block));
    g.box->vox.sync = true;
    for (int t = 0; t < 1500 && (g.state != "play" || g.box->clock < 1.2f); t++) step(g); // played for over a second (a shorter visit is not saved)
    float played = g.box->clock;
    g.load_record(Game::prepare(walk));
    step(g);
    json saved = read_json(SandboxWorld::path_for(block));
    check(saved.is_object() && saved.value("seed", -1.0) == block["sandbox"].value("seed", 1.0) && !std::filesystem::exists(SandboxWorld::path_for(walk)) &&
              g.rec.value("genre", "") == "Walking sim",
          fmt("leaving a block world (played %.1f s) for a walking sim: the save is the block world's own with its seed", played));
    g.free_all();
  }
  std::filesystem::remove(SandboxWorld::path_for(block), ec);
  SandboxWorld::SAVE_DIR = was;
  std::map<std::string, std::pair<json, std::vector<std::string>>> kinds;
  Json genres = Lib::read(Mech::GENRES, Json::object())["genres"];
  for (auto& gw : genres) {
    Json m = Mech::game(gw["word"], lib);
    if (m["rec"].empty()) continue;
    std::string k = m["rec"].value("genre", "") + (m["rec"].value("fp", true) ? " true" : " false");
    if (!kinds.count(k)) kinds[k].first = json::parse(m["rec"].dump());
    kinds[k].second.push_back(gw["word"]);
  }
  for (auto& [k, v] : kinds) {
    Game g;
    GodotRng rng(6);
    quiet(g, rng);
    g.ready();
    g.ai = true;
    g.load_record(Game::prepare(v.first));
    if (g.box) g.box->vox.sync = true;
    for (int t = 0; t < 1200 && g.state != "play"; t++) step(g);
    glm::vec3 from = g.player.position;
    for (int i = 0; i < 240; i++) step(g);
    float moved = glm::length(glm::vec2(g.player.position.x - from.x, g.player.position.z - from.z));
    check(g.state == "play" && moved > 1.0f && g.stuck_waits == 0 && g.fp == v.first.value("fp", true),
          fmt("%s (%zu words, e.g. %s): loads, the auto-player walks %.1f m in 4 s, %d stuck waits", k.c_str(), v.second.size(), v.second[0].c_str(), moved, g.stuck_waits));
    g.free_all();
  }
}

int box_play(const std::string& script, const std::string& out); // sandbox_checks.cpp: scripted play and feel numbers
int box_save(const std::string& mode, const std::string& dir, const std::string& out); // sandbox_checks.cpp: save compatibility
int box_bot(uint64_t seed, float seconds, const std::string& out, bool frames_too);                 // sim_box.cpp: the auto-player's run
int box_mobs(uint64_t seed, const std::string& scene, float seconds, const std::string& out); // sim_box.cpp: creatures each second
int box_fight(const std::string& script, const std::string& out);                  // sim_box.cpp: scripted fights

static void speedrun_timer_checks() {
  constexpr float dt = 1.f / 64;
  constexpr int play_steps = 48;
  constexpr const char* first_key = "speedrun timer check first";
  constexpr const char* final_key = "speedrun timer check final";
  const auto tmpl = record(TEMPLATE);
  const json stage = {{"genre", "Walking sim"}, {"prompt", first_key}, {"title", "TIMER CHECK"},
                      {"items", json::array()}, {"mover", tmpl.at("mover")}, {"cam", tmpl.at("cam")},
                      {"start", {0, 0, 0}}, {"goal", {0, 0, -20}}, {"win_hold", 0.f}};
  const json binding = {{"speedrun_timer", true}}; // The Studio binding in binding.json.
  json off = stage, on = stage;
  off["speedrun_timer"] = false;
  on.update(binding);

  const auto tick_to = [](Game& g, const char* state) {
    for (int i = 0; i < 256 && g.state != state; ++i) g.physics(dt);
    return g.state == state;
  };
  const auto enter = [&](Game& g, GodotRng& rng, const json& rec) {
    quiet(g, rng);
    g.ready();
    g.ai = false;
    g.test_ground = [](float x, float) { return x < 10 ? 0.f : -1e9f; };
    g.load_record(Game::prepare(rec));
    const bool titled = tick_to(g, "title");
    for (int i = 0; i < 16; ++i) g.physics(dt);
    const bool idle_clock = g.speedrun_seconds() == 0;
    g.menu_choose(0);
    check(titled && idle_clock && g.state == "play" && g.speedrun_seconds() == 0,
          "speedrun timer: loading and waiting at the title consume no time");
  };
  const std::vector<uint8_t> background(640 * 480 * 4, 32);
  const auto frame = [&](const Game& g) {
    auto pixels = background;
    hud_draw(g, pixels.data(), 640, 480);
    return pixels;
  };
  std::vector<uint8_t> omitted_start, omitted_later;
  const json* variants[] = {&stage, &off, &on};
  for (const json* rec : variants) {
    GodotRng rng(7);
    Game g;
    enter(g, rng, *rec);
    const bool enabled = rec == &on;
    check(g.speedrun_timer_enabled() == enabled, "speedrun timer: only true enables the clock");
    g.load_visible = false; // Compare the HUD itself, clear of the outgoing loading fade.
    auto start = frame(g);
    for (int i = 0; i < play_steps; ++i) g.physics(dt);
    auto later = frame(g);
    check(g.speedrun_seconds() == (enabled ? .75 : 0) &&
              g.speedrun_time_text() == (enabled ? "00:00.75" : ""),
          "speedrun timer: clock advances only with the enabled binding");
    if (rec == &stage) {
      check(hud_speedrun_glyphs_match(background, start, "") && hud_speedrun_glyphs_match(background, later, ""),
            "speedrun timer: omitted binding leaves the timer region clear on both frames");
      omitted_start = std::move(start);
      omitted_later = std::move(later);
    } else if (enabled) {
      check(hud_speedrun_glyphs_match(omitted_start, start, "00:00.00") &&
                hud_speedrun_glyphs_match(omitted_later, later, "00:00.75"),
            "speedrun timer: exact starting and updated glyphs appear at top center");
    } else {
      check(hud_speedrun_glyphs_match(omitted_start, start, "") &&
                hud_speedrun_glyphs_match(omitted_later, later, ""),
            "speedrun timer: false matches the omitted binding on both frames");
    }
    g.free_all();
  }

  // Exercise ordinary campaign progression using the sim's scratch library.
  const Json original = Lib::read(Lib::PROMPTS, Json::object());
  Json library = original;
  json first = on, final = on;
  first["next"] = final_key;
  final["prompt"] = final_key;
  final["results_screen"] = {{"fields", {{{"key", "speedrun_time"}, {"label", "TIME"}}}}};
  library["game"][first_key] = Json::parse(first.dump());
  library["game"][final_key] = Json::parse(final.dump());
  Lib::write(Lib::PROMPTS, library);
  const auto levels_path = user_file("levels.json");
  const bool had_levels = std::filesystem::exists(levels_path);
  const auto original_levels = read_text(levels_path);

  GodotRng rng(7);
  Game g;
  enter(g, rng, first);
  for (int i = 0; i < play_steps; ++i) g.physics(dt);
  g.set_pause(true);
  for (int i = 0; i < 32; ++i) g.physics(dt);
  check(g.speedrun_seconds() == .75, "speedrun timer: paused frames consume no time");
  g.set_pause(false);

  const int falls = g.falls;
  g.player.position = {20, -20, 0};
  g.player.on_floor = false;
  g.physics(dt);
  check(g.falls == falls + 1 && g.speedrun_seconds() == .75 + dt,
        "speedrun timer: falling and retrying the same stage preserve elapsed time");

  g.player.position = {0, 0, -20};
  g.physics(dt);
  constexpr double split = .75 + 2 * dt;
  const bool stage_cleared = g.state == "win" && g.speedrun_seconds() == split;
  const bool loading_next = tick_to(g, "loading") && g.rec.value("prompt", "") == final_key;
  check(stage_cleared && loading_next && g.speedrun_seconds() == split &&
            tick_to(g, "play") && g.speedrun_seconds() == split,
        "speedrun timer: linked stage carries elapsed time across the clear and load");
  g.physics(dt);
  check(g.speedrun_seconds() == split + dt, "speedrun timer: linked stage resumes on control");
  g.player.position = {0, 0, -20};
  g.physics(dt);
  for (int i = 0; i < 32; ++i) g.physics(dt);
  constexpr double finished = split + 2 * dt;
  check(g.speedrun_seconds() == finished && Ui::showing_stage_results(g) &&
            g.ui->panels.back().text == "TIME 00:00.81",
        "speedrun timer: final goal freezes the cumulative value exposed to results");
  if (Ui::showing_stage_results(g)) Ui::close(g);
  g.set_flag("results_acknowledged");
  const bool returned = tick_to(g, "title") && g.speedrun_seconds() == finished;
  g.menu_choose(0);
  check(returned && tick_to(g, "play") && g.rec.value("prompt", "") == first_key &&
            g.speedrun_seconds() == 0 && g.speedrun_time_text() == "00:00.00",
        "speedrun timer: New Game resets elapsed time when a fresh run starts");
  g.free_all();
  Lib::write(Lib::PROMPTS, original);
  if (had_levels) write_atomic(levels_path, original_levels);
  else {
    std::error_code ec;
    std::filesystem::remove(levels_path, ec);
  }
}

// The main menu and a game of two levels (round 2, R3), on two records put in the scratch library for the run: a win on
// level 1 goes on to level 2; after a restart CONTINUE comes back there; NEW GAME goes back to level 1; a record with no
// next is played again as before; the auto-player gets past the menu by itself; the idle takeover waits on the menu.
static void menu_checks(const json& mover, const json& cam) {
  Json lib = Lib::read(Lib::PROMPTS, Json::object()), was = lib;
  for (auto [key, next] : {std::pair{"menu check one", "menu check two"}, std::pair{"menu check two", ""}}) {
    json r = {{"prompt", key}, {"title", to_upper(key)}, {"genre", "Walking sim"}, {"items", {{{"p", {0, -0.25, 0}}, {"s", {30, 0.5, 30}}, {"c", "#556655"}}}},
              {"start", {0, 0.1, 0}}, {"goal", {0, 0, -4}}, {"mover", mover}, {"cam", cam}};
    if (*next) r["next"] = next;
    lib["game"][key] = Json::parse(r.dump());
  }
  Lib::write(Lib::PROMPTS, lib);
  std::string file = user_file("levels.json");
  std::error_code ec;
  std::filesystem::remove(file, ec);
  GodotRng rng(3);
  auto key = [](const Game& g) { return g.rec.value("prompt", ""); };
  auto open = [&](Game& g, bool ai) {
    quiet(g, rng);
    g.ready();
    g.ai = ai;
    g.load_record(Game::prepare(json::parse(lib["game"]["menu check one"].dump())));
    for (int f = 0; f < 200 && g.state == "loading"; f++) step(g);
  };
  Game g;
  open(g, true);
  bool only_new = g.state == "title" && g.menu_items().size() == 1;
  int f = 0;
  for (; f < 600 && g.state != "play"; f++) step(g);
  check(only_new && g.state == "play" && f >= 85, fmt("main menu: NEW GAME only with nothing saved; the auto-player picks it by itself after %.2f s", f / 60.0f));
  bool clear = false, loading = false;
  for (f = 0; f < 60 * 30 && !(key(g) == "menu check two" && g.state == "play"); f++)
    step(g), clear |= g.hud.rfind("LEVEL CLEAR", 0) == 0, loading |= clear && g.state == "loading";
  json p = read_json(file);
  check(clear && loading && key(g) == "menu check two" && g.state == "play" && g.chain == "menu check one" && p.value("menu check one", "") == "menu check two",
        fmt("two levels: the win on level 1 shows LEVEL CLEAR, then level 2 loads behind the loading screen and plays with no menu (levels.json %s)", p.dump().c_str()));
  int w0 = g.wins;
  for (f = 0; f < 60 * 30 && g.wins == w0; f++) step(g);
  for (f = 0; f < 300 && g.state != "title"; f++) step(g);
  check(g.wins == w0 + 1 && g.state == "title" && key(g) == "menu check two" && read_json(file) == p, "a record with no next: after its LEVEL CLEAR it is played again from the menu, as before");
  g.free_all();
  Game h; // a restart: the game opened at its first level again
  open(h, true);
  bool offered = h.menu_items().size() == 2 && h.menu_sel == 1 && h.hud.find("> CONTINUE <") != std::string::npos;
  for (f = 0; f < 600 && !(key(h) == "menu check two" && h.state == "play"); f++) step(h);
  check(offered && key(h) == "menu check two" && h.state == "play", "a restart: the menu offers CONTINUE (picked first); the auto-player takes it and plays level 2 again");
  h.free_all();
  Game k;
  uint8_t keys[512] = {};
  open(k, false);
  k.keys = keys;
  keys[SDL_SCANCODE_UP] = 1, step(k), keys[SDL_SCANCODE_UP] = 0, step(k);
  bool up = k.menu_sel == 0 && k.state == "title";
  k.accept = true, step(k);
  check(up && k.state == "play" && key(k) == "menu check one" && !read_json(file).contains("menu check one"), "NEW GAME (up, Enter): level 1 from the start, the level reached cleared");
  k.free_all();
  Game m;
  open(m, false);
  Watch w;
  bool held = w.frame(m, 400.0, false, false).empty() && w.idle == 0 && !m.ai && m.state == "title";
  bool clicked = false;
  for (int y = 0; y < 191 && !clicked; y++) clicked = hud_click(m, glm::vec2(138, y), 276, 191, nullptr);
  check(held && clicked && m.state == "play", "on the menu the idle takeover does not count (400 s, no input); a mouse click on NEW GAME starts the game");
  m.free_all();
  Lib::write(Lib::PROMPTS, was);
  std::filesystem::remove(file, ec);
}

void join_checks(); // join_checks.cpp
void join_checks_c(); // join_checks.cpp: the third merge's joins
void join_checks_d(); // join_checks.cpp: one flag store, one key table, the wave C joins
void waves_checks(const json& tmpl); // waves_checks.cpp
void scroll_checks(const json& tmpl); // scroll_checks.cpp (forced_scroll_stage)
int scroll_pic(const json& tmpl, const std::string& dir);
void stealth_checks(const json& tmpl); // stealth_checks.cpp
void adventure_checks(const json& tmpl); // adventure_checks.cpp
void stalker_checks(const json& tmpl); // stalker_checks.cpp
int stealth_pic(const json& tmpl, const std::string& out);
int waves_pic(const json& tmpl, const std::string& out);
void platformer_checks(const json& tmpl); // platformer_checks.cpp
void swim_checks(); // swim_checks.cpp
void extras_e_checks(); // extras_e_checks.cpp
int swim_pic(const std::string& dir);
void air_jump_checks(json walk, json block);
void secrets_checks(json walk, json block);
void climb_parts_checks(const json& tmpl);
int climb_route(const json& tmpl, const std::string& chapter);
void relay_early_checks(json walk);
void quest_checks(const json& walking_sim_rec); // quest_checks.cpp
void run_checks(const json& tmpl); // run_checks.cpp (roguelike_run)
int run_pic(const json& tmpl, const std::string& out);
void squad_checks(const json& tmpl); // squad_checks.cpp
void sections_checks(const json& tmpl); // sections_checks.cpp (level sections)
int squad_pic(const json& tmpl, const std::string& out);
void bots_checks(const json& tmpl); // bots_checks.cpp (shooter_bot_brain)
int bots_pic(const json& tmpl, const std::string& dir);
void cover_checks(const json& tmpl); // cover_checks.cpp (cover_shooting)
void battle_checks(const json& tmpl); // battle_checks.cpp (turn_based_battle_loop)
void cards_checks(const json& tmpl);  // battle_checks.cpp (card_deck_engine)
void tactics_checks(const json& tmpl); // battle_checks.cpp (grid_tactics)
void party_checks(const json& tmpl);   // battle_checks.cpp (creature_collection_party)
void extras_f_checks(const json& tmpl); // extras_f_checks.cpp
void extras_h_checks(const json& tmpl); // extras_h_checks.cpp
void extras_i_checks(const json& tmpl); // extras_i_checks.cpp
void extras_j_checks(const json& tmpl); // extras_j_checks.cpp
void extras_k_checks(const json& tmpl); // extras_k_checks.cpp
void kit_checks(const json& tmpl); // kit_checks.cpp (the level kit's sidecar colliders)
void traverse_checks(const json& tmpl); // traverse_checks.cpp
void spoils_checks(const json& tmpl); // spoils_checks.cpp (drops, breakables, creature looks, vendor stock, weapon levels)
void extras_g_checks(const json& tmpl); // extras_g_checks.cpp
void standin_checks(const json& tmpl); // standin_checks.cpp
// The pause menu fits every frame: laid out (no screen) for each game type at several worker frame sizes, every page,
// its controls list at the top and the bottom (hud_pause_check: the panel inside the frame less its margin, every row
// inside the panel).
// Rule 6: a prompt that names a known game (each genres.json alias) shows the record's own title, never the name, on
// the game worker's screens (the main menu and loading screen name, the loading screen's title line).
static void alias_name_checks() {
  std::string bad;
  int n = 0;
  for (auto& a : json_get(Lib::read_ref("res://library/genres.json", Json::object()), "aliases", Json::array())) {
    std::string word = json_get(a, "word", "").get<std::string>();
    json rec = json::parse(Lib::resolve("game", word)["rec"].dump());
    if (!rec.is_object() || rec.empty()) continue;
    n++;
    std::string w = Game::named_title(word), own = Lib::norm(rec.value("prompt", std::string()));
    for (std::string shown : {Game::game_name(rec), rec.value("title", std::string())})
      if (!w.empty() && !Game::named_title(shown).empty() && Game::named_title(shown) == w && (own.empty() || Lib::norm(shown) != own)) // owner, 7 Dec 2026: a title that is the record's own prompt passes
        bad += " '" + word + "' -> '" + shown + "';";
  }
  check(bad.empty() && n > 0, fmt("rule 6: %d prompts naming a known game (genres.json aliases): the screens show the record's title, never the name:%s", n, bad.empty() ? " all" : bad.c_str()));
}

static void pause_fit_checks() {
  std::string was = SandboxWorld::SAVE_DIR, bad;
  SandboxWorld::SAVE_DIR = "";
  int n = 0;
  for (const char* prompt : {TEMPLATE, "minecraft", "valorant"}) {
    Game g;
    GodotRng rng(1);
    quiet(g, rng);
    g.ready();
    g.load_record(Game::prepare(record(prompt)));
    for (glm::ivec2 f : {glm::ivec2(240, 135), glm::ivec2(276, 191), glm::ivec2(426, 240), glm::ivec2(552, 382),
                        glm::ivec2(game_resolution.w, game_resolution.h), glm::ivec2(1280, 720)}) {
      std::string why = hud_pause_check(g, f.x, f.y);
      n++;
      if (!why.empty()) bad += fmt(" [%s %dx%d: %s]", prompt, f.x, f.y, why.c_str());
    }
    g.free_all();
  }
  SandboxWorld::SAVE_DIR = was;
  check(bad.empty(), fmt("pause menu: every page fits its layout test frame, including 640x480 gameplay, for the walking sim, the block world and the tactical shooter (%d layouts)", n) + bad);
}

static int relay_ui_checks(const std::string& output) {
  std::filesystem::create_directories(output);
  json rec = {{"prompt", "relay UI fixture"}, {"title", "Relay UI Fixture"},
              {"genre", "Walking sim"}, {"fp", true}, {"relay", json::object()}};
  rec["quiet_controls"] = rec["readable_route_menu"] = rec["achievement_toast"] = true;
  rec["front"] = {{{"title", "SELECT ROUTE"}, {"items", {{{"text", "SOLO CAMPAIGN"}}, {{"text", "PAIRED TRIALS (SERVICE PARTNER)"}}}}}};
  rec["achievements"] = {{{"id", "ui-toast-check"}, {"name", "Test badge"}, {"at", "/ev/ui_test/badge"}, {"n", 1}}};
  auto key_file = user_file("relay_keys.json");
  std::filesystem::remove(key_file);
  GodotRng rng(3);
  auto open = [&](Game& g) {
    quiet(g, rng);
    g.ready();
    g.ai = false;
    g.load_record(Game::prepare(rec));
    g.load_visible = false;
    g.hud_visible = true;
  };
  Game g;
  open(g);
  const auto draw = [&](int w, int h) {
    std::vector<uint8_t> pixels((size_t)w * h * 4, 255);
    hud_draw(g, pixels.data(), w, h);
    return pixels;
  };
  const auto image = [&](const std::string& name, int w, int h, const std::vector<uint8_t>& pixels) {
    stbi_flip_vertically_on_write(1);
    stbi_write_png((output + "/" + name + ".png").c_str(), w, h, 4, pixels.data(), w * 4);
  };
  g.state = "title", g.front = 0, g.hud_t = 0, g.front_set = json::object();
  g.hud = "SELECT ROUTE\n\n> SOLO CAMPAIGN <\nPAIRED TRIALS (SERVICE PARTNER)";
  bool layouts = true;
  for (const glm::ivec2 f : {glm::ivec2(240, 135), glm::ivec2(276, 191), glm::ivec2(426, 240), glm::ivec2(game_resolution.w, game_resolution.h), glm::ivec2(828, 573), glm::ivec2(1280, 720), glm::ivec2(1920, 1080)}) {
    const auto rects = hud_menu_rows(g, f.x, f.y);
    layouts = layouts && rects.size() == 2 && rects[0].y + rects[0].w < rects[1].y &&
        rects[0].x > 0 && rects[1].x + rects[1].z < f.x && rects[1].y + rects[1].w < f.y;
    const auto why = hud_pause_check(g, f.x, f.y);
    if (!why.empty()) printf("%dx%d %s\n", f.x, f.y, why.c_str());
    layouts = layouts && why.empty();
  }
  image("route-menu-small", 276, 191, draw(276, 191));
  image("route-menu-wide", 426, 240, draw(426, 240));
  const auto rows = hud_menu_rows(g, 276, 191);
  const bool picked = rows.size() == 2 && hud_click(g, {rows[1].x + 3, rows[1].y + 3}, 276, 191, nullptr) && g.front == -1;
  check(layouts && picked, "Relay UI: route rows and pause controls fit from 240x135 to 1920x1080 and rendered route bounds accept clicks");
  g.state = "play", g.hud.clear(), g.front = -1;
  g.set_pause(true);
  g.page = 1;
  g.relay_rebind = "relay_forward";
  const bool conflict = g.capture_relay_key(SDL_SCANCODE_E) && g.key("relay_forward") == SDL_SCANCODE_W && !g.relay_rebind.empty();
  const bool changed = g.capture_relay_key(SDL_SCANCODE_F) && g.key("relay_forward") == SDL_SCANCODE_F;
  g.relay_rebind = "jump";
  const bool jump = g.capture_relay_key(SDL_SCANCODE_X) && g.key("jump") == SDL_SCANCODE_X;
  Game again;
  open(again);
  const bool persisted = again.key("relay_forward") == SDL_SCANCODE_F && again.key("jump") == SDL_SCANCODE_X;
  again.reset_relay_keys();
  const bool defaults = again.key("relay_forward") == SDL_SCANCODE_W && again.key("jump") == SDL_SCANCODE_SPACE;
  again.free_all();
  check(conflict && changed && jump && persisted && defaults, "Relay UI: conflicts are blocked, movement and jump remaps survive reload, and defaults restore");
  image("pause-keys", 426, 240, draw(426, 240));
  g.set_pause(false);
  g.keys_shown = true;
  const auto no_keys = draw(426, 240);
  g.keys_shown = false;
  check(no_keys == draw(426, 240), "Relay UI: the gameplay keys overlay stays hidden");
  Ach::on(g);
  g.happened("ui_test", "badge");
  Ach::tick(g, 1.f);
  auto toast = draw(426, 240);
  bool changed_corner = false, changed_elsewhere = false;
  for (int y = 0; y < 240; ++y)
    for (int x = 0; x < 426; ++x) {
      const size_t pixel = ((size_t)y * 426 + x) * 4;
      if (std::equal(toast.begin() + pixel, toast.begin() + pixel + 4, no_keys.begin() + pixel)) continue;
      if (x >= 213 && y < 60) changed_corner = true;
      else changed_elsewhere = true;
    }
  check(changed_corner && !changed_elsewhere && g.hud.empty(), "Relay UI: an unlock draws a bottom-right icon toast without replacing the center HUD");
  image("achievement-toast", 426, 240, toast);
  g.free_all();
  std::filesystem::remove(key_file);
  printf("RESULT %s\n", g_fails ? "FAIL" : "PASS");
  return g_fails ? 1 : 0;
}

static int checks() {
  Game g;
  GodotRng rng(7);
  quiet(g, rng);
  std::map<std::string, std::string> events;
  g.happened = [&](const std::string& e, const std::string& w) { events[e] = w; };
  g.ready();
  g.ai = true;
  json rec = record(TEMPLATE);
  g.load_record(Game::prepare(rec));
  check(g.has_gen && g.gen.chunks.size() == 49, fmt("endless world: 7 x 7 chunks around the player (%zu)", g.gen.chunks.size()));
  check(g.gen.ground(40.5, -70.0) == g.gen.ground(40.5, -70.0) && g.gen.next_gate(glm::vec3(0)).x >= INF, "same seed, same world; a walking sim has no goal gates");
  { // _forest_checks
    WorldGen twin;
    twin.setup(g.gen.spec, g.player.position);
    int same = 0, differ = 0;
    for (auto& [c, w] : g.gen.chunks)
      if (twin.chunks.count(c)) {
        auto pos = [](const World& x) { std::vector<glm::vec3> v; for (auto& s : x.solids) v.push_back(s.centre); return v; };
        bool eq = pos(w) == pos(twin.chunks[c]);
        same += eq && !w.solids.empty(), differ += !eq;
      }
    twin.free_all();
    check(same > 20 && differ == 0, fmt("same seed twice: the same forest, thing for thing (%d chunks alike, %d differ)", same, differ));
    double step = 0;
    std::vector<float> prev = g.gen.weights(-200.0, 37.0);
    for (int i = 1; i <= 200; i++) {
      std::vector<float> w = g.gen.weights(-200.0 + i * 2.0, 37.0);
      for (size_t k = 0; k < w.size(); k++) step = std::max(step, (double)fabsf(w[k] - prev[k]));
      prev = w;
    }
    check(g.gen.spec["biomes"].size() >= 5 && step < 0.25, fmt("forest types blend along a 400 m line: largest change per 2 m %.3f", step));
    double worst = 0;
    int overlaps = 0;
    std::vector<std::pair<glm::vec2, float>> solids;
    for (auto& [c, w] : g.gen.chunks)
      for (auto& p : w.items) {
        json box = sidecar(p.glb).value("solid", json());
        if (!box.is_array()) continue;
        glm::vec3 at(p.at[3]);
        float foot = std::max(glm::length(glm::vec2(box[0].get<float>(), box[2].get<float>())) * 0.5f * p.scale, 0.2f);
        double h = g.gen.height(at.x, at.z);
        worst = std::max(worst, std::max(at.y - (h - 0.03), (h - at.y) - (0.05 + 0.33 * foot)));
        for (auto& s : solids) overlaps += glm::distance(glm::vec2(at.x, at.z), s.first) < foot + s.second + 1.19f && foot > 0.2f && s.second > 0.2f;
        solids.push_back({glm::vec2(at.x, at.z), foot});
      }
    check(worst <= 0 && solids.size() > 150, fmt("every thing's base sits on the ground under it, never floating (%zu things, worst %.3f m out)", solids.size(), worst));
    check(overlaps == 0, fmt("no two solid things overlap; each pair leaves a 1.2 m gap to walk through (%d pairs do not)", overlaps));
    double steep = 0;
    for (int z = -200; z < 200; z += 2)
      for (int x = -200; x < 200; x += 2) {
        double h0 = g.gen.height(x, z);
        steep = std::max(steep, glm::length(glm::dvec2(g.gen.height(x + 2, z) - h0, g.gen.height(x, z + 2) - h0)) / 2.0);
      }
    check(steep < tan(glm::radians(18.0)), fmt("the steepest ground in 400 x 400 m is %.1f degrees, under the 18 degree cap", glm::degrees(atan(steep))));
  }
  check(g.state == "loading" && g.load_visible, "a game opens on its loading screen");
  for (int f = 0; f < 100; f++) step(g);
  check(g.state == "title" && g.hud == "Endless Walking Simulator Through Meadows, Forests And Ruins\n\n> NEW GAME <" && g.load_visible,
        "after 1.6 s the main menu (the prompt in title case, NEW GAME; no CONTINUE with nothing saved) shows while the loading screen fades");
  for (int f = 0; f < 20; f++) step(g);
  check(!g.load_visible, "the loading screen has faded out by 0.3 s");
  // stage 0..1 of test_stream.gd's _process: wander, a human takes over, pauses, hands back somewhere else
  float walked = 0, last_yaw = g.yaw;
  int fast = 0, max_chunks = 0, stage = 0;
  glm::vec3 last = g.player.position;
  uint8_t keys[512] = {};
  g.keys = keys;
  std::set<std::string> plans; // the screen's goal and plan (game.cpp Game::plan), sampled every 5 s of auto-play
  bool plans_ok = true;
  for (int f = 0; f < 60 * 300 && stage < 2; f++) {
    step(g);
    if (g.ai && g.state == "play" && f % 300 == 0) {
      std::string p = g.plan();
      plans_ok &= p.rfind("Goal: explore", 0) == 0 && p.find(". Plan: ") != std::string::npos, plans.insert(p);
    }
    max_chunks = std::max(max_chunks, (int)g.gen.chunks.size());
    if (g.fp && g.ai && g.state == "play" && fabsf(fmodf(g.yaw - last_yaw + 9.42477796f, 6.28318531f) - 3.14159265f) > Game::TURN / 60.0f + 0.001f) fast++;
    last_yaw = g.yaw;
    if (g.state == "play") {
      float d = glm::length(glm::vec2(g.player.position.x - last.x, g.player.position.z - last.z));
      walked += d < 5 ? d : 0;
    }
    last = g.player.position;
    if (stage == 0 && g.discoveries >= 2) {
      stage = 1;
      glm::vec3 cam(camera(g)[3]);
      check(g.fp && glm::distance(cam, g.player.position + glm::vec3(0, Game::EYE, 0)) < 0.01f, "walking sim is first person: the camera is at eye height on the player, level; the body is not drawn");
      g.set_ai(false); // numpad +
      g.set_pause(true); // Escape
      glm::vec3 at = g.player.position;
      for (int k = 0; k < 30; k++) step(g);
      bool still = g.pause_on && g.player.position == at;
      g.set_pause(false);
      check(still && !g.pause_on && !g.ai, "a walking sim: Escape pauses (the world still for 30 steps) and Escape again resumes");
      g.set_ai(true);
      g.player.position += glm::vec3(23, 0, -31);
      g.player.position.y = (float)g.gen.height(g.player.position.x, g.player.position.z) + 0.5f;
      last = g.player.position;
    }
    if (stage == 1 && g.discoveries >= 6 && walked >= 200) stage = 2;
  }
  check(stage == 2, fmt("auto-player wandered %.0f m over rolling ground to %d things worth a look, some after a hand-back somewhere else", walked, g.discoveries));
  check(g.stuck_waits == 0, fmt("it never stood stuck (%d waits)", g.stuck_waits));
  check(plans_ok && plans.size() >= 3, fmt("the walking sim's goal and plan are always shown and follow where it heads (%zu different lines, e.g. %s)", plans.size(), plans.empty() ? "none" : plans.rbegin()->c_str()));
  check(fast == 0, fmt("its first-person view never turned faster than %.1f rad/s (%d frames did)", Game::TURN, fast));
  check(events.count("see") && events.count("biome"), "the game told the streamer what came into view and where it is");
  check(max_chunks <= 81, fmt("old chunks are dropped behind the player (most held: %d)", max_chunks));
  g.load_record(Game::prepare({{"title", "FIXED"}, {"items", {{{"p", {0, -0.25, 0}}, {"s", {30, 0.5, 30}}, {"c", "#556655"}}, {{"p", {3, 1, -3}}, {"s", {4, 2, 1}}, {"c", "#888888"}}}},
                               {"start", {0, 0.1, 0}}, {"goal", {6, 0, -8}}, {"mover", rec["mover"]}, {"cam", rec["cam"]}}));
  int stuck0 = g.stuck_waits;
  for (int f = 0; f < 60 * 30 && g.wins < 1; f++) step(g);
  check(g.wins >= 1 && g.stuck_waits == stuck0, "a fixed level with a goal still works: reached round a wall, no stuck waits");
  check(!g.boss_may_fall("ogre") && g.boss_may_fall("ogre") && g.boss_may_fall("slime king", 20, 10), "auto-player cannot beat a boss first try, can on the second, or when over-levelled");
  check(!Sfx::voice && g.wins >= 1, "voice off: a game load still completes and plays (the fixed level, loaded with the voice off, was won)");
  g.free_all();
  menu_checks(rec["mover"], rec["cam"]);
  { // the block world (voxel.cpp): an edit re-meshes off the render thread, the old mesh drawn until the new one is in
    Voxel v;
    v.setup(record("endless block world to mine, craft and build in")["sandbox"], glm::vec3(0));
    auto bound = [t0 = std::chrono::steady_clock::now()] { return std::chrono::steady_clock::now() - t0 < std::chrono::seconds(120); }; // the chunk jobs' own threads: a loaded PC is slow, only a hang fails
    while ((int)v.meshes.size() < 81 && bound()) v.update(glm::vec3(0)), std::this_thread::sleep_for(std::chrono::milliseconds(2));
    glm::ivec3 at(5, v.surface(5, 5) - 2, 5); // an enclosed block: mined, six faces round it show
    int faces = v.faces[{0, 0}], before = v.get_block(at);
    v.set_block(at, 0);
    auto nb = [&](Chunk c) { return std::array<std::vector<uint8_t>, 4>{v.data[{c.first + 1, c.second}], v.data[{c.first - 1, c.second}], v.data[{c.first, c.second + 1}], v.data[{c.first, c.second - 1}]}; };
    int want = (int)v.mesh_arrays(v.data[{0, 0}], nb({0, 0})).idx.size() / 6;
    bool kept = true;
    while (v.faces[{0, 0}] != want && bound()) kept &= v.meshes.count({0, 0}) > 0, v.update(glm::vec3(0)), std::this_thread::sleep_for(std::chrono::milliseconds(2));
    check(v.meshes.size() == 81 && before > 0 && v.get_block(at) == 0 && v.edits[{0, 0}].size() == 1 && kept && want != faces && v.faces[{0, 0}] == want,
          fmt("block world: 9 x 9 meshes streamed; a mined block (id %d) re-meshes its chunk off-thread (%d -> %d faces, %d wanted), never without a mesh", before, faces, v.faces[{0, 0}], want));
    v.free_all();
  }
  World still = creature_motion();
  std::string still_pose = pose_of(still);
  old_ruins();
  mechanics_games();
  sandbox_checks();
  achievement_checks();
  progress_checks(rec["mover"], rec["cam"]);
  progress_gate_check(rec);
  ui_pack_checks(); // the bases ui_hud_and_screen_mode and inventory_money_shop (ui_pack_checks.cpp)
  check(!still.items.empty() && pose_of(still) == still_pose, fmt("a static creature's parts have not moved since the creature checks (%zu parts)", still.items.empty() ? (size_t)0 : still.items[0].model->nodes.size()));
  world_free(still);
  combat_checks(record(TEMPLATE)); // walking_sim_combat_core (combat.cpp)
  Fx::checks(); // status effects (effects_checks.cpp)
  vehicle_checks();
  pieces_checks(rec["mover"], rec["cam"]); // placed_levels_keys_switches (pieces.cpp)
  orbit_checks(record(TEMPLATE)); // third_person_camera_and_aim (orbit.cpp)
  physics_checks(); // rigid_body_and_ball_physics (physics_checks.cpp)
  join_checks(); // where the bases meet (join_checks.cpp)
  for (const PadKey& p : kPadKeys) // the controller (core/pad.h): only the owner's play keys, the kept ones and Esc
    check(Game::normal_key(p.key) || Game::kept_key(p.key) || p.key == SDL_SCANCODE_ESCAPE, fmt("controller %s is on an allowed key (%d)", p.name, (int)p.key));
  check(Game::input_notice({{"input", "controller"}}, true) == "Best played with a controller (keyboard also works)" &&
        Game::input_notice({{"input", "controller"}}, false).find("connect an Xbox controller") != std::string::npos &&
        Game::input_notice({{"input", "keyboard"}}, true) == "Best played with keyboard and mouse" && Game::input_notice(json::object(), false) == Game::input_notice({{"input", "keyboard"}}, false),
        "the input notice: controller with and without a pad, keyboard (the default)");
  stance_checks(record(TEMPLATE)); // movement_stances_stamina (stance_checks.cpp)
  Boss::checks(record(TEMPLATE)); // boss_phases (boss_checks.cpp)
  gun_checks(record(TEMPLATE)); // guns_hitscan_projectile (guns_checks.cpp)
  Clock::checks(); // world_clock_calendar_weather (clock_checks.cpp)
  Xc::checks(); // extras_c (extras_c_checks.cpp)
  trig_checks(rec["mover"], rec["cam"]), trig_world_check(rec); // triggers_cutscenes_qte (trig_checks.cpp)
  cursor_checks(record(TEMPLATE)); // cursor_world_picking (cursor_checks.cpp)
  join_checks_c(); // listeners, guns + orbit, damage numbers, trigger + boss + weather + door (join_checks.cpp)
  nav_checks(record(TEMPLATE)); // creature_navigation (paths_checks.cpp)
  waves_checks(record(TEMPLATE)); // wave_spawner_director (waves.cpp)
  platformer_checks(record(TEMPLATE)); // platformer_movement (platformer_checks.cpp)
  side_checks(record(TEMPLATE)); // side_view_mode (side.cpp)
  top_down_checks(record(TEMPLATE)); // top_down_mode (top_down_checks.cpp)
  talk_checks(); // dialogue_and_choices (talk_checks.cpp)
  charbuild_checks(record(TEMPLATE)); // rpg_character_build (charbuild_checks.cpp)
  join_checks_d(); // one flag store, one key table, nav + pieces, a boss wave, side + platformer, top-down + nav, talk + character (join_checks.cpp)
  swim_checks(); // swimming_deep_water (swim_checks.cpp)
  melee_checks(record(TEMPLATE)); // third_person_melee_combat (melee.cpp)
  Econ::checks(); // management_economy (economy_checks.cpp)
  GridBoard::checks(); // grid_board_puzzle (gridboard_checks.cpp)
  Deck::checks(); // deck_run (deckrun_checks.cpp)
  Rhythm::checks(); // rhythm_chart_engine (rhythm_checks.cpp)
  Fishing::checks(); // fishing_minigame (fishing_checks.cpp)
  Extras::checks(); // extras_a mechanics (extras_a_checks.cpp)
  flight_checks(); // flight_mover (flight_checks.cpp)
  Abl::checks(); // data_effect_interpreter (abilities_checks.cpp)
  air_jump_checks(record(TEMPLATE), record("minecraft"));
  secrets_checks(record(TEMPLATE), record("minecraft"));
  climb_parts_checks(record(TEMPLATE));
  quest_checks(record(TEMPLATE)); // quest_mission_engine (quest_checks.cpp)
  map_checks(record(TEMPLATE)); // maps_radar_fog (map_checks.cpp)
  loot_checks(record(TEMPLATE)); // loot_rarity_generator (loot_checks.cpp)
  run_checks(record(TEMPLATE)); // roguelike_run (run_checks.cpp)
  seats_checks(record(TEMPLATE)); // local_multiplayer_split_screen (seats_checks.cpp)
  extras_e_checks(); // MECHANICS_TO_CODE 61-75 (extras_e_checks.cpp)
  match_checks(record(TEMPLATE)); // match_shell_teams_rounds (match_checks.cpp)
  squad_checks(record(TEMPLATE)); // squad_companions_and_revive (squad_checks.cpp)
  sections_checks(record(TEMPLATE)); // level sections: race, ship, helper (sections_checks.cpp)
  scroll_checks(record(TEMPLATE)); // forced_scroll_stage (scroll_checks.cpp)
  cams_checks(record(TEMPLATE)); // fixed_and_bank_cameras (cams_checks.cpp)
  bots_checks(record(TEMPLATE)); // shooter_bot_brain (bots_checks.cpp)
  cover_checks(record(TEMPLATE)); // cover_shooting (cover_checks.cpp)
  stealth_checks(record(TEMPLATE)); // stealth_detection (stealth_checks.cpp)
  adventure_checks(record(TEMPLATE)); // adventure_interaction (adventure_checks.cpp)
  stalker_checks(record(TEMPLATE)); // stalker_threat_ai (stalker_checks.cpp)
  life_checks(record(TEMPLATE)); // npc_life_sim (life_checks.cpp)
  road_checks(record(TEMPLATE)); // road_network_traffic (road_checks.cpp)
  race_checks(record(TEMPLATE)); // race_manager_ai (race_checks.cpp)
  versus_checks(record(TEMPLATE)); // versus_fighting_core (versus_checks.cpp)
  build_checks(record(TEMPLATE)); // grid_build_mode (build_checks.cpp)
  battle_checks(record(TEMPLATE)); // turn_based_battle_loop (battle_checks.cpp)
  cards_checks(record(TEMPLATE));  // card_deck_engine (battle_checks.cpp)
  tactics_checks(record(TEMPLATE)); // grid_tactics (battle_checks.cpp)
  party_checks(record(TEMPLATE));   // creature_collection_party (battle_checks.cpp)
  towers_checks(record(TEMPLATE)); // tower_defence (towers_checks.cpp)
  rts_checks(record(TEMPLATE)); // strategy_base (rts_checks.cpp)
  shot_checks(); // aim_power_shot (shot_checks.cpp)
  sport_checks(); // ball_sport_team_ai (sport_checks.cpp)
  board_checks(); // board_trick_sports (board_checks.cpp)
  snap_checks(record(TEMPLATE)); // snap_piece_building (snap_checks.cpp)
  factory_checks(record(TEMPLATE)); // factory_logistics (factory_checks.cpp)
  Xb::checks(record(TEMPLATE)); // extras_b (extras_b_checks.cpp)
  extras_i_checks(record(TEMPLATE)); // extras_i: fourteen more small mechanics (extras_i_checks.cpp)
  extras_j_checks(record(TEMPLATE)); // extras_j: seven small mechanics (extras_j_checks.cpp)
  extras_f_checks(record(TEMPLATE)); // extras_f: fourteen small mechanics (extras_f_checks.cpp)
  extras_d_checks(record(TEMPLATE)); // extras_d.h (extras_d_checks.cpp)
  extras_h_checks(record(TEMPLATE)); // extras_h: twelve small mechanics (extras_h_checks.cpp)
  extras_k_checks(record(TEMPLATE)); // extras_k: fourteen more small mechanics (extras_k_checks.cpp)
  extras_g_checks(record(TEMPLATE)); // extras_g: mechanics that had no code (extras_g_checks.cpp)
  standin_checks(record(TEMPLATE)); // standin.h: mechanics on stand-in models (standin_checks.cpp)
  tactical_checks(); // tactical_ability_shooter (tactical_checks.cpp)
  pause_fit_checks(); // the pause menu fits the frame
  alias_name_checks(); // rule 6: a known game's name is never shown for its record
  kit_checks(record(TEMPLATE)); // the level kit's solid_boxes and slopes (kit_checks.cpp)
  traverse_checks(record(TEMPLATE)); // double jump, glide, falls, rails, swings, platforms and the auto-player's map (traverse_checks.cpp)
  spoils_checks(record(TEMPLATE)); // fixed-level combat spoils (spoils_checks.cpp)
  printf("RESULT %s\n", g_fails ? "FAIL" : "PASS");
  return g_fails ? 1 : 0;
}

static int sound_feedback_checks() {
  Sfx output;
  output.setup();
  GodotRng rng(19);
  output.rng = &rng;
  Game g;
  quiet(g, rng);
  g.ready();
  g.ai = false;
  auto play = [&](const std::string& id) {
    const auto cue = SoundFeedback::cue(g.rec, id);
    if (!cue.empty()) output.play(cue, -6.0f);
  };
  g.sfx = play;
  json rec = {{"genre", "Walking sim"}, {"title", "CUE CHECK"},
              {"sound_feedback", {{"remap", {{"footstep_grass", "footstep_stone"}, {"hit_light", false}}},
                                  {"events", {{"bumper", "bump"},
                                              {"broke", {{"metal", "hit_heavy"}, {"*", "hit_light"}}}}}}}};
  g.load_record(Game::prepare(rec));
  const auto before = output.queued.size();
  g.happened("bumper", "ball");
  check(output.queued.size() == before, "sound feedback: gameplay cues stay silent at the title screen");
  g.state = "play";
  g.sfx("footstep_grass");
  g.sfx("hit_light");
  g.happened("bumper", "ball");
  g.happened("broke", "metal");
  g.happened("broke", "other");
  check(output.queued.size() == before + 3 &&
            output.queued[before].find("footstep_stone") != std::string::npos &&
            output.queued[before + 1].find("bump") != std::string::npos &&
            output.queued[before + 2].find("hit_heavy") != std::string::npos,
        "sound feedback: remaps, event details and muted wildcard cues reach the audio backend");
  rec["sound_feedback"] = false;
  g.load_record(Game::prepare(rec));
  g.state = "play";
  const auto off = output.queued.size();
  g.happened("bumper", "ball");
  g.sfx("footstep_grass");
  check(output.queued.size() == off + 1 && output.queued.back().find("footstep_grass") != std::string::npos,
        "sound feedback: turning the profile off restores the default cue and clears event routing");
  g.free_all();
  printf("RESULT %s\n", g_fails ? "FAIL" : "PASS");
  return g_fails ? 1 : 0;
}

static int switchyard_walk_check() {
  Game game;
  GodotRng rng(1);
  quiet(game, rng);
  game.ready();
  game.load_record(Game::prepare(record("switchyard")));
  game.state = "play";
  game.set_ai(false);
  game.fp = false;
  uint8_t keys[512]{};
  game.keys = keys;
  const glm::vec2 route[] = {{27, 5}, {27, 24.8f}, {37, 24.8f}, {37, 36.8f}, {35, 36.8f},
                             {35, 24.8f}, {49, 24.8f}, {49, 23}, {55, 23}, {55, 19}};
  for (glm::vec2 waypoint : route) {
    for (int frame = 0; frame < 720 && game.state == "play"; frame++) {
      glm::vec2 diff = waypoint - glm::vec2(game.player.position.x, game.player.position.z);
      if (glm::length(diff) < 0.23f) break;
      keys[SDL_SCANCODE_A] = diff.x < -0.10f;
      keys[SDL_SCANCODE_D] = diff.x > 0.10f;
      keys[SDL_SCANCODE_W] = diff.y < -0.10f;
      keys[SDL_SCANCODE_S] = diff.y > 0.10f;
      game.physics(1.0f / 60);
    }
    glm::vec3 p = game.player.position;
    printf("Waypoint %.1f, %.1f: player at %.2f, %.2f, %.2f\n", waypoint.x, waypoint.y, p.x, p.y, p.z);
    if (game.state == "win") break;
    if (glm::length(waypoint - glm::vec2(p.x, p.z)) >= 0.23f) break;
  }
  check(game.state == "win" && fabsf(game.player.position.y - 3.75f) < 0.12f,
        "Switchyard is walkable from the north entry up the ramp to the gallery destination");
  printf("RESULT %s\n", g_fails ? "FAIL" : "PASS");
  return g_fails ? 1 : 0;
}

#include "sim_fighter_training.inc"

// Off-screen inspection of the Procedural Moba reference build. The models
// share a metre coordinate system with Match, +X east and -Z north.
void ps1_inspect_source_rgb(bool);
static int pm_grid_capture(const std::string& dir) {
  PM::Match match;
  if (!match.setup(100,742,0,read_json(res_path(PM::root+"items.json"))) || match.lanes.size()!=29) return 2;
  nlohmann::json survey;
  survey["side"]=match.side;
  for (auto& lane : match.lanes) {
    nlohmann::json path=nlohmann::json::array();
    for (auto p : lane.path) path.push_back({p.x,p.y});
    survey["paths"].push_back(std::move(path));
  }
  auto out=std::fopen((dir+"/native-routes.json").c_str(),"wb");
  if(!out) return 2;
  auto data=survey.dump();
  bool written=std::fwrite(data.data(),1,data.size(),out)==data.size();
  std::fclose(out);
  if(!written) return 2;
  constexpr int size=2560;
  auto target=target_create(size,size);
  std::vector<uint8_t> pixels(size*size*4);
  for (std::string name : {"blockout","mapped"}) {
    auto model=model_read(dir+"/"+name+".glb");
    if(model.nodes.empty())return 2;
    for(auto& n:model.nodes){
      n.mat.unsnapped=true;
      n.mat.self_lit=name=="mapped"?1.f:.14f;
      if(n.name.rfind("Lane",0)==0)n.mat.self_lit=1.f;
    }
    for(int pass=0; pass<(name=="mapped"?4:2); ++pass){
      bool tilted=pass==1;
      View v; v.w=size; v.h=size; v.snap_off=true;
      v.ambient=glm::vec3(.46f); v.sun=glm::normalize(glm::vec3(-.7f,1,.35f));
      v.sky={.035f,.075f,.09f};
      float s=std::round(match.side*100.f)*.005f;
      glm::vec3 c(s,0,-s);
      v.view=glm::lookAt(c+(tilted?glm::vec3(0,3500,5600):glm::vec3(0,6000,0)),c,glm::vec3(0,0,-1));
      v.proj=glm::ortho(-s,s,-s,s,1.f,12000.f);
      glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);glViewport(0,0,size,size);
      ps1_begin(v);
      if(pass>=2)ps1_inspect_source_rgb(true);
      if(pass==3){
        // The 64 terrain sections only. No cartographic labels, cities or lane strips.
        for(auto& n:model.nodes)n.visible=n.name.size()==2&&n.name[0]>='A'&&n.name[0]<='H'&&n.name[1]>='1'&&n.name[1]<='8';
      }
      model_draw(model,glm::mat4(1));
      if(pass>=2)ps1_inspect_source_rgb(false);
      ps1_end();
      glReadPixels(0,0,size,size,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      stbi_flip_vertically_on_write(1);
      const char* suffix[]={"-top.png","-angle.png","-unlit.png","-terrain.png"};
      if(!stbi_write_png((dir+"/"+name+suffix[pass]).c_str(),size,size,4,pixels.data(),size*4))return 2;
    }
    std::printf("%s nodes=%zu side=%.3f\n",name.c_str(),model.nodes.size(),match.side);
  }
  return 0;
}

#include "doomer_runtime_checks.inc"
#include "doomer_survey.inc"

int sim(int argc, char** argv) {
  const char* lib = getenv("STREAM_LIBRARY");
  const char* audio = getenv("SDL_AUDIO_DRIVER");
  if (!lib || !*lib || !audio || strcmp(audio, "dummy")) {
    fprintf(stderr, "ore_game --sim runs only from OreEngine.exe --sim (a scratch library, the silent audio driver)\n");
    return 2;
  }
  Lib::set_root(lib);
  log_init("sim", false);
  setvbuf(stdout, nullptr, _IONBF, 0); // every line out at once: a run that dies still shows how far it got
  std::set_terminate([] { // an uncaught exception says what it was
    try {
      if (auto e = std::current_exception()) std::rethrow_exception(e);
    } catch (const std::exception& x) {
      fprintf(stderr, "uncaught exception: %s\n", x.what());
    } catch (...) {
    }
    abort();
  });
  const std::string headless = argc > 2 ? argv[2] : "";
  if (headless == "fighter-smoke" || headless == "fighter-train" || headless == "fighter-eval" || headless == "fighter-markers")
    return FighterTraining::run(headless, argc, argv);
  if (!worker_gl("sim")) return 2;
  ps1_init();
  if (headless == "fighter-record" || headless == "fighter-victory") return FighterTraining::run(headless, argc, argv);
  std::vector<char*> args(argv, argv + argc); // "pace human" anywhere after the mode: the human pace for every record played (pace.h)
  for (size_t i = 3; i + 1 < args.size(); i++)
    if (!strcmp(args[i], "pace") && !strcmp(args[i + 1], "human")) g_human_pace = true, args.erase(args.begin() + i, args.begin() + i + 2), i--;
    else if (!strcmp(args[i], "until") && !strcmp(args[i + 1], "goal")) g_until_goal = true, args.erase(args.begin() + i, args.begin() + i + 2), i--; // walk: stop at the first win
  argc = (int)args.size(), argv = args.data();
  std::string mode = argc > 2 ? argv[2] : "";
  crash_install("sim", 0); // a segfault in a check leaves crashes/open/sim_*.txt with its call stack
  if (mode == "doomer_survey") {
    if (argc == 4) return DoomerSurvey::run(argv[3]);
    fprintf(stderr, "usage: --sim doomer_survey <outdir>\n");
    return 2;
  }
  if (mode == "doomer_take") {
    if (argc == 5 || (argc == 6 && std::string_view(argv[5]) == "--fast"))
      return DoomerTake::run(argv[3], argv[4], argc == 6);
    fprintf(stderr, "usage: --sim doomer_take <script.json> <outdir> [--fast]\n");
    return 2;
  }
  if ((mode == "relay_route" || mode == "relay_autoplay") && (argc == 5 || argc == 6))
    return relay_route(argv[3], argv[4], argc == 6 ? argv[5] : "", mode == "relay_autoplay");
  if (mode == "switchyard_walk_check") return switchyard_walk_check();
  if (mode == "catalog_menus" && argc == 6) return catalog_menus(argv[3], atoi(argv[4]), atoi(argv[5]));
  if ((mode == "menu_pack" || mode == "approved_menu") && argc == 5) {
    try { return mode == "approved_menu" ? approved_menu_check(argv[3], argv[4]) : menu_pack(argv[3], argv[4]); }
    catch (const std::exception& e) {
      fprintf(stderr, "menu pack for %s failed: %s\n", argv[3], e.what());
      return 1;
    }
  }
  if (mode == "trace" && (argc == 4 || argc == 5)) return trace_main(argv[3], argc == 5 ? argv[4] : "");
  if (mode == "doomer_runtime_checks") return doomer_runtime_checks();
  if (mode == "sound_feedback_checks") return sound_feedback_checks();
  if (mode == "title_rollout" && (argc == 3 || argc == 4)) return title_rollout(argc == 4 ? argv[3] : "");
  if (mode == "title_overlays" && argc == 4) return title_overlays(argv[3]);
  if (mode == "expect" && argc >= 4) return expect_main(argv[3], argc >= 5 ? (float)atof(argv[4]) : 0.0f);
  if (mode == "where" && argc >= 4) { // the data root proof (tools/data_root_check.py): where res:// goes, and what the record reads there
    json rec = record(argv[3]);
    Game::Level l = Game::prepare(rec);
    printf("ore_root %s\ndata_root %s\nres prompts %s\nlibrary %s\ntitle %s\nlevel_file %s\nitems %zu\nstart %s\n", ORE_ROOT, data_root().c_str(),
           res_path("res://library/prompts.json").c_str(), Lib::path_of(Lib::ROOT).c_str(), rec.value("title", "").c_str(),
           rec.contains("level_file") ? res_path(rec["level_file"].get<std::string>()).c_str() : "", l.rec.value("items", json::array()).size(), l.rec.value("start", json()).dump().c_str());
    for (int i = 4; i + 1 < argc; i += 2) { // <res file> <json pointer>: that value as the engine reads the file
      json f = read_json(res_path(argv[i]));
      json::json_pointer p(argv[i + 1]);
      printf("value %s %s %s\n", argv[i], argv[i + 1], f.contains(p) ? f[p].dump().c_str() : "missing");
    }
    return 0;
  }
  if (mode == "checks" || (mode.size() > 7 && mode.ends_with("_checks"))) watchdog_start();
  if (mode == "walk" && (argc == 7 || (argc == 8 && !strcmp(argv[7], "frames")))) return walk(argv[3], (float)atof(argv[4]), strtoull(argv[5], nullptr, 10), argv[6], argc == 8);
  if (mode == "checks") return checks();
  if (mode == "spin_checks") { // proves the time limit: one check, then a step that never ends (run with ORE_CHECK_LIMIT_S=3)
    check(true, "spin_checks: the check before the spin");
    for (volatile int i = 0;; i = i + 1) {}
  }
  if (mode == "combat_pic" && argc == 4) return combat_pic(record(TEMPLATE), argv[3]);
  if (mode == "boss_pic" && argc == 4) return boss_pic(record(TEMPLATE), argv[3]); // boss_phases (boss_checks.cpp)
  if (mode == "boss_checks") return Boss::checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the boss part of checks
  if (mode == "join_checks") return join_checks(), join_checks_c(), join_checks_d(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "cursor_checks") return cursor_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the cursor base's part of checks
  if (mode == "cursor_pic" && argc == 4) return cursor_pic(record(TEMPLATE), argv[3]);
  if (mode == "stealth_pic" && argc == 4) return stealth_pic(record(TEMPLATE), argv[3]);
  if (mode == "stalker_checks") return stalker_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "adventure_checks") return adventure_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "stealth_checks") return stealth_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "waves_pic" && argc == 4) return waves_pic(record(TEMPLATE), argv[3]);
  if (mode == "run_pic" && argc == 4) return run_pic(record(TEMPLATE), argv[3]); // roguelike_run
  if (mode == "party_checks") return party_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "tactics_checks") return tactics_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "cards_checks") return cards_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "battle_checks") return battle_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "run_checks") return run_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "squad_pic" && argc == 4) return squad_pic(record(TEMPLATE), argv[3]); // squad_companions_and_revive
  if (mode == "squad_checks") return squad_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "sections_checks") return sections_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "bots_pic" && argc == 4) return bots_pic(record(TEMPLATE), argv[3]);
  if (mode == "bots_checks") return bots_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "cover_checks") return cover_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "waves_checks") return waves_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "charbuild_pic" && argc == 4) return charbuild_pic(record(TEMPLATE), argv[3]);
  if (mode == "loot_pic" && argc == 4) return loot_pic(record(TEMPLATE), argv[3]);
  if (mode == "loot_checks") return loot_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "charbuild_checks") return charbuild_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "map_checks") return map_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the map base's part of checks
  if (mode == "match_pic" && argc == 4) return match_pic(record(TEMPLATE), argv[3]);
  if (mode == "tactical_pic" && (argc == 4 || (argc == 5 && std::string_view(argv[4]) == "wide")))
    return tactical_pic(argv[3], argc == 5);
  if (mode == "road_checks") return road_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // road_network_traffic
  if (mode == "road_pic" && argc == 4) return road_pic(record(TEMPLATE), argv[3]);
  if (mode == "race_checks") return race_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "race_pic" && argc == 4) return race_pic(record(TEMPLATE), argv[3]);
  if (mode == "rts_checks") return rts_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "towers_checks") return towers_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "board_checks") return board_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "sport_checks") return sport_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "shot_checks") return shot_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "snap_checks") return snap_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "factory_checks") return factory_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_b_checks") return Xb::checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_h_checks") return extras_h_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_i_checks") return extras_i_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_j_checks") return extras_j_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "trav_checks") return traverse_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "spoils_checks") return spoils_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "kit_checks") return kit_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_k_checks") return extras_k_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "standin_checks") return standin_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_g_checks") return extras_g_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_f_checks") return extras_f_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "match_checks") return match_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "pause_fit_checks") return pause_fit_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "relay_ui_checks" && argc == 4) return relay_ui_checks(argv[3]);
  if (mode == "relay_early_checks") return relay_early_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "tactical_checks") return tactical_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "valorant_match") { // an auto-player match of the "valorant" record, dummy audio: rounds, score, refusals (tactical_checks.cpp)
    int valorant_match_run(uint64_t seed, int rounds, int map);
    return valorant_match_run(argc > 3 ? strtoull(argv[3], nullptr, 10) : 7, argc > 4 ? atoi(argv[4]) : 40, argc > 5 ? atoi(argv[5]) : 0); // [map index]
  }
  if (mode == "valorant_jitter") { int valorant_jitter_run(int, bool); return valorant_jitter_run(argc > 3 ? atoi(argv[3]) : 6, true); } // F1: every trigger from spots up to 0.5 m off (tactical_checks.cpp)
  if (mode == "valorant_looks" && argc == 4) { int valorant_looks(const std::string&); return valorant_looks(argv[3]); } // C7: agents close up + portraits (tactical_checks.cpp)
  if (mode == "valorant_maps" && argc == 4) { int valorant_maps(const std::string&); return valorant_maps(argv[3]); } // C7: each map at a feature and from above
  if (mode == "tactical_map_checks") {
    void tactical_map_checks();
    return tactical_map_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  }
  if (mode == "life_pic" && argc == 4) return life_pic(record(TEMPLATE), argv[3]);
  if (mode == "life_checks") return life_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "build_checks") return build_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // grid_build_mode
  if (mode == "build_pic" && argc == 4) return build_pic(record(TEMPLATE), argv[3]);
  if (mode == "sandbox_checks") return sandbox_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "gun_checks") return gun_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the guns' part of checks
  if (mode == "gun_pic" && argc == 4) return gun_pic(record(TEMPLATE), argv[3]);
  if (mode == "deck_checks") return Deck::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the deck run base
  if (mode == "grid_board_bot" && argc == 7) return GridBoard::bot_run(record(argv[3]), (uint32_t)strtoul(argv[4], nullptr, 10), atoi(argv[5]), argv[6]); // gridboard_checks.cpp
  if (mode == "grid_board_shots" && argc >= 5) return GridBoard::shots(record(argv[3]), argv[4], argc >= 6 ? atoi(argv[5]) : 6000); // gridboard_checks.cpp
  if (mode == "platform_fight_capture" && argc == 5) return stock_fight_capture(read_json(argv[3]), argv[4]);
  if (mode == "platform_fight_saved_capture" && argc == 5) return stock_fight_capture(record(argv[3]), argv[4]);
  if (mode == "mario_motion_capture" && argc == 4) return stock_fight_capture(record("smash bros ultimate"), argv[3], false, "mario");
  if (mode == "mario_soak" && argc == 5) return mario_soak(record("smash bros ultimate"),std::strtoul(argv[3],nullptr,10),std::atoi(argv[4]));
  if (mode == "kong_soak" && argc == 5) return mario_soak(kong_record(record("smash bros ultimate")),std::strtoul(argv[3],nullptr,10),std::atoi(argv[4]),true);
  if (mode == "kong_controls" && argc == 3) return kong_controls(kong_record(record("smash bros ultimate")));
  if (mode == "kong_motion_capture" && argc == 4) return stock_fight_capture(kong_record(record("smash bros ultimate")),argv[3],false,"kong");
  if (mode=="orehagora_proof" && argc==4) {
    const std::string out=std::filesystem::absolute(argv[3]).generic_string();
    const auto staged=read_json(res_path("res://work/custom-fighters/orehagora/staged/profile.json"));
    auto runtime=read_json(res_path("res://assets/games/smash_bros_ultimate/runtime.json"));
    if (!staged.is_object() || staged.value("id",std::string())!="c_orehagora" || !runtime.is_object() || !runtime.contains("fighters"))
      return std::puts("FAIL c_orehagora fixture: staged profile or base runtime missing"),2;
    json base;
    for (const auto& f:runtime["fighters"]) if (f.is_object() && f.value("id",std::string())=="f01") base=f;
    if (base.is_null()) return std::puts("FAIL c_orehagora fixture: base fighter f01 missing"),2;
    auto duel=runtime;
    duel["fighters"]=json::array({base,staged});
    for (const char* id:{"f16","f14","f04"})
      for (const auto& f:runtime["fighters"]) if (f.is_object() && f.value("id",std::string())==id) duel["fighters"].push_back(f);
    if (duel["fighters"].size()!=5) return std::puts("FAIL c_orehagora fixture: counterplay fighter f16, f14 or f04 missing"),2;
    runtime["fighters"]=json::array({base,staged});
    json roster;
    roster["fighters"]=json::array({json{{"id","f01"},{"name",base.value("name",std::string("Mario"))},{"profile","f01"}}});
    for (const char* sub:{"/fixture","/captures","/frames"}) std::filesystem::create_directories(out+sub);
    std::ofstream(out+"/fixture/runtime.json")<<runtime.dump(1);
    std::ofstream(out+"/fixture/roster.json")<<roster.dump(1);
    std::ofstream(out+"/fixture/duel_runtime.json")<<duel.dump(1);
    auto gallery=record("smash bros ultimate");
    auto& branch=gallery["versus"]["platform"];
    branch["data"]=out+"/fixture/runtime.json";
    branch["roster"]=out+"/fixture/roster.json";
    return stock_fight_capture(gallery,out,false,"orehagora_proof");
  }
#include "ctho_proof_dispatch.inc"
#include "ladylimee_proof_dispatch.inc"
#include "teqy_proof_dispatch.inc"
#include "boni_proof_dispatch.inc"
#include "pvs_proof_dispatch.inc"
#include "kei_proof_dispatch.inc"
#include "bee_proof_dispatch.inc"
#include "tiger_proof_dispatch.inc"
#include "fighter_feedback_dispatch.inc"
#include "fighter_launch_sim.inc"
  if (mode=="fighter_pad" && argc==4) return stock_fight_capture(record("smash bros ultimate"),std::filesystem::absolute(argv[3]).generic_string(),false,"fighter_pad");
  if (((mode=="fighter_poses" || mode=="fighter_proof") && argc==5) || (mode=="fighter_play" && argc==4)) {
    const std::string id=argv[3];
    if (id.empty() || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-")!=std::string::npos) return 2;
    auto gallery=record("smash bros ultimate");
    {
      auto& branch=gallery["versus"]["platform"];
      const auto root="res://work/fighter-sheets/local-modeller-89/"+id+"/test/";
      branch["data"]=root+"runtime.json";
      branch["roster"]=root+"roster.json";
    }
    if (mode=="fighter_play") return stock_fight_capture(gallery,"",false,mode,true);
    return stock_fight_capture(gallery,argv[4],false,mode);
  }
  for (const std::string fixture : {"observatory","koi","halo","redline","frost","sunbell","crucible","canopy","ovation","eight"}) {
    if (mode == fixture+"_preview" && argc == 4) return stock_fight_capture(record("smash bros ultimate"),argv[3],false,fixture);
    if (mode == fixture+"_play" && argc == 3) return stock_fight_capture(record("smash bros ultimate"),"",false,fixture,true);
  }
  if (mode == "smash_alias_titles" && argc == 4) return smash_alias_titles(argv[3]);
  if (mode == "smash_versus_setup" && argc == 4) return stock_fight_capture(record("smash bros ultimate"),argv[3],true);
  if (mode == "pm_grid" && argc == 4) return pm_grid_capture(argv[3]);
  if (mode == "pm_checks" && argc >= 4) return PM::checks(argv[3],argc>4?atoi(argv[4]):0);
  if (mode == "platform_fight_checks" && argc == 4) return PlatformFight::checks(read_json(argv[3]));
  if ((mode == "floodworks_trial" || mode == "floodworks_capture") && argc == 5) {
    json record = read_json(argv[3]);
    record["floodworks"]["memory_profile"] = true;
    GodotRng rng(173);
    Game game;
    quiet(game,rng);
    game.ready();
    game.ai = false;
    game.load_record(Game::prepare(record));
    if (!game.floodworks) return 2;
    auto& s = *game.floodworks;
    if (s.rooms.size() != 271 || s.title != "hollow knight") return 2;
    ShmInput input{};
    game.keys = input.keys;
    std::filesystem::create_directories(argv[4]);
    const bool inspect_all = mode == "floodworks_capture";
    constexpr int width=640, height=480;
    bool capture_presentation=inspect_all;
    const std::string wide_directory=std::string(argv[4])+"/widescreen";
    if (capture_presentation) std::filesystem::create_directories(wide_directory);
    const Target target=target_create(width,height);
    auto capture = [&](const std::string& name, bool alternate = false) {
      std::vector<uint8_t> pixels(width*height*4);
      glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);
      glViewport(0,0,width,height);
      View view;
      view.w = width;
      view.h = height;
      Floodworks::scene(game,view,alternate);
      ps1_begin(view);
      Floodworks::render(game);
      ps1_end();
      glReadPixels(0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
      hud_draw(game,pixels.data(),width,height,{-1,-1});
      stbi_flip_vertically_on_write(1);
      const std::string file = std::string(argv[4]) + "/" + name + ".png";
      if (!stbi_write_png(file.c_str(),width,height,4,pixels.data(),width*4)) return false;
      if (capture_presentation) {
        std::vector<uint8_t> presented;
        expand_scene(pixels.data(),game_resolution,full_hd,presented);
        const auto wide_file=wide_directory+"/"+name+".png";
        return bool(stbi_write_png(wide_file.c_str(),full_hd.w,full_hd.h,4,presented.data(),full_hd.w*4));
      }
      return true;
    };
    auto angles = [&](const std::string& name) {
      return capture(name) && capture(name+"_inspection",true);
    };
    auto click = [&](int x,int y) {
      input.mouse_x = x;
      input.mouse_y = y;
      input.mouse_buttons = 1;
      Floodworks::pointer(game,input,true);
      input.mouse_buttons = 0;
      Floodworks::pointer(game,input,true);
    };
    auto click_wide = [&](int x,int y) {
      const auto fitted=fit_picture(game_resolution,full_hd);
      click((x-(full_hd.w-fitted.w)/2)*width/fitted.w,(y-(full_hd.h-fitted.h)/2)*height/fitted.h);
    };
    using FloodPage=Floodworks::Page;
    auto press = [&](int scancode) {
      input.keys[scancode]=true;
      game.physics(1.f/60);
      input.keys[scancode]=false;
      game.physics(1.f/60);
    };
    auto page_is = [&](FloodPage expected) {
      if (s.page==expected) return true;
      std::fprintf(stderr,"Floodworks native navigation expected page %d but got %d.\n",int(expected),int(s.page));
      return false;
    };
    auto wait_loading = [&]{
      for (int i=0;i<24;++i) game.physics(1.f/60);
    };
    if (!capture("title_clean")) return 2;
    click_wide(100,460);
    if (!page_is(FloodPage::Title)) return 2;
    click_wide(600,462);
    if (!page_is(FloodPage::NewGame) || !capture("new_slots")) return 2;
    click(240,168);
    if (!page_is(FloodPage::NewConfirm) || !capture("new_game_confirmation")) return 2;
    click(310,236);
    if (!page_is(FloodPage::Loading) || !capture("loading")) return 2;
    wait_loading();
    if (!page_is(FloodPage::Opening) || !capture("opening")) return 2;
    press(SDL_SCANCODE_E);
    if (!page_is(FloodPage::Tutorial) || !capture("tutorial")) return 2;
    press(SDL_SCANCODE_RETURN);
    if (!page_is(FloodPage::Play) || !angles("01A01_gameplay")) return 2;
    if (inspect_all) {
      auto escape = [&]{ Floodworks::escape(game); };
      auto open = [&](int y,FloodPage expected,const char* name) {
        click(320,y);
        return page_is(expected) && capture(name);
      };
      escape();
      if (!page_is(FloodPage::Pause) || !capture("pause") ||
          !open(169,FloodPage::Map,"map")) return 2;
      escape();
      if (!open(207,FloodPage::Inventory,"inventory") ) return 2;
      click(442,444);
      if (!page_is(FloodPage::Charms) || !capture("charms_empty")) return 2;
      escape();
      if (!page_is(FloodPage::Inventory)) return 2;
      escape();
      if (!open(245,FloodPage::Journal,"journal")) return 2;
      escape();
      if (!open(283,FloodPage::Keys,"keys")) return 2;
      escape();
      if (!open(321,FloodPage::Settings,"settings") ||
          !open(175,FloodPage::Display,"display")) return 2;
      const bool previous_motion=s.reduced_motion;
      press(SDL_SCANCODE_RETURN);
      if (s.reduced_motion==previous_motion || s.save.value("reduced_motion",previous_motion)==previous_motion ||
          !capture("display_reduced_motion")) return 2;
      press(SDL_SCANCODE_RETURN);
      escape();
      escape();
      if (!open(360,FloodPage::ReturnConfirm,"return_confirmation")) return 2;
      press(SDL_SCANCODE_DOWN);
      press(SDL_SCANCODE_RETURN);
      if (!page_is(FloodPage::Title) || !capture("title")) return 2;
      click(145,207);
      if (!page_is(FloodPage::Continue) || !capture("continue_slots")) return 2;
      click(275,224);
      if (!page_is(FloodPage::Continue)) return 2; // An empty slot cannot Continue.
      press(SDL_SCANCODE_RETURN);
      if (!page_is(FloodPage::Loading)) return 2;
      wait_loading();
      if (!page_is(FloodPage::Play)) return 2;

      // Controlled render fixtures. Menu navigation above is normal input.
      const auto original=s;
      s.rooms[s.room].vendor=s.p;
      press(SDL_SCANCODE_E);
      if (!page_is(FloodPage::Shop) || !capture("shop_empty_vendor_fixture")) return 2;
      escape();
      if (!page_is(FloodPage::Play)) return 2;
      s=original;
      if (!s.speech.empty()) {
        const auto cue=s.speech.begin();
        s.active_cue=cue.key();
        s.caption=cue.value().value("line","");
        if (!capture("dialogue_fixture")) return 2;
        const auto longest=std::max_element(s.speech.begin(),s.speech.end(),[](const auto& a,const auto& b) {
          return a.value("line","").size()<b.value("line","").size();
        });
        s.active_cue=longest.key();
        s.caption=longest.value().value("line","");
        if (!capture("dialogue_longest_fixture")) return 2;
      }
      s.caption.clear();
      s.health=2;
      s.pressure=4;
      s.achievement="First Dispatch";
      s.achievement_frames=125;
      if (!capture("hud_achievement_fixture")) return 2;
      s.flags.insert("line");
      s.discovered_gear="line";
      s.page=FloodPage::Discovery;
      if (!capture("discovery_fixture")) return 2;
      s.page=FloodPage::Defeat;
      if (!capture("defeat_fixture")) return 2;
      s.page=FloodPage::Credits;
      s.act_frames=180;
      for (const auto* route:{"east","west"}) {
        s.route=route;
        if (!capture(std::string("ending_")+route+"_fixture")) return 2;
      }
      s=original;
      std::puts("Floodworks native UI passed keyboard, clicks, slot restrictions, save/Continue, and display toggle.");
    }
    capture_presentation=false;
    game.ai = true;
    bool enemy_seen = false, boss_seen = false, vale_seen = false;
    int last = -1;
    int entered = 0;
    const int limit = 100000;
    for (int i=0;i<limit;i++) {
      if (inspect_all && s.page == Floodworks::Page::Play) {
        const auto& room = s.current();
        if (!vale_seen && room.id == "01A01" && std::abs(s.p.x-room.fixtures.back().at.x) < 2.2f) {
          if (!angles("vale_npc")) return 2;
          vale_seen = true;
        }
        if (!enemy_seen && s.enemy_health && room.threat < Floodworks::Threat::Drum &&
            std::abs(s.p.x-s.enemy.x) < 4.4f) {
          if (!angles("enemy_"+room.id)) return 2;
          enemy_seen = true;
        }
        if (!boss_seen && s.enemy_health && room.threat >= Floodworks::Threat::Drum &&
            s.enemy_cycle >= 32 && std::abs(s.p.x-s.enemy.x) < 5.f) {
          if (!angles("boss_"+room.id)) return 2;
          boss_seen = true;
        }
      }
      if (s.room != last && s.page == Floodworks::Page::Play) {
        if (last >= 0) printf("%s %.2f s\n",s.rooms[last].id.c_str(),(i-entered)/60.f);
        last = s.room;
        entered = i;
        if (s.current().id.ends_with("A01")) capture(s.current().id);
        if (s.current().district > 3) {
          printf("Opening through district 03 %.2f seconds. Automated native input.\n",i/60.f);
          printf("Movement %.2f s, encounter %.2f s, fixture actions %.2f s.\n",
                 s.movement_frames/60.f,s.encounter_frames/60.f,s.repair_frames/60.f);
          write_atomic(std::string(argv[4])+"/controller_trace.json",s.trial.dump(2));
          if (!inspect_all) return 0;
          printf("Native route captures: NPC=%d, enemy=%d, boss=%d.\n", vale_seen, enemy_seen, boss_seen);
          for (int district = 1; district <= 17; ++district) {
            const auto it = std::find_if(s.rooms.begin(),s.rooms.end(),[&](const auto& r){
              return r.district==district && r.id.ends_with("A01");
            });
            if (it == s.rooms.end()) return 2;
            s.enter(int(it-s.rooms.begin()));
            if (!capture("district_"+it->id)) return 2;
          }
          const auto finale = s.index.find("16C05");
          if (finale == s.index.end()) return 2;
          s.enter(finale->second);
          s.phase = 60;
          s.objective = 2;
          if (!angles("release_actuator_16C05")) return 2;
          return vale_seen && enemy_seen && boss_seen ? 0 : 2;
        }
      }
      game.physics(1.f/60);
    }
    printf("Trial stalled at %s, objective %d, pose %.2f %.2f, phase %d, floor %d, flags %s\n",
           s.current().id.c_str(),s.objective,s.p.x,s.p.y,s.phase,int(s.floor),json(s.flags).dump().c_str());
    capture("trial_stall");
    write_atomic(std::string(argv[4])+"/controller_trace.json",s.trial.dump(2));
    return 1;
  }
  if (mode == "grid_board_checks") return GridBoard::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the board base's part of checks
  if (mode == "rhythm_checks") return Rhythm::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "fishing_checks") return Fishing::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "econ_checks") return Econ::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the economy base's part of checks
  if (mode == "extras_a_checks") return Extras::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_c_checks") return Xc::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // extras_c.h
  if (mode == "achievement_checks") return achievement_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "economy_checks") return Econ::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "ui_pack_checks") return ui_pack_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "clock_checks") return Clock::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the clock base's part of checks
  if (mode == "speedrun_timer_checks") return speedrun_timer_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "nav_checks") return nav_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // creature_navigation's part of checks
  if (mode == "effect_checks") return Fx::checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the status effects' part of checks
  if (mode == "exit_checks") {
    void exit_checks(const json& mover, const json& cam);
    json r = record(TEMPLATE);
    exit_checks(r["mover"], r["cam"]);
    printf("RESULT %s\n", g_fails ? "FAIL" : "PASS");
    return g_fails ? 1 : 0;
  }
  if (mode == "door_checks") { json r = record(TEMPLATE); return door_checks(r["mover"], r["cam"]), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; }
  if (mode == "piece_checks") { json r = record(TEMPLATE); return pieces_checks(r["mover"], r["cam"]), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; } // the level pieces' part of checks
  if (mode == "melee_pic" && argc == 4) return melee_pic(record(TEMPLATE), argv[3]);
  if (mode == "combat_checks") return combat_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "melee_checks") return melee_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "orbit_pic" && argc == 4) return orbit_pic(record(TEMPLATE), argv[3]);
  if (mode == "side_pic" && argc == 4) return side_pic(record(TEMPLATE), argv[3]);
  if (mode == "scroll_pic" && argc == 4) return scroll_pic(record(TEMPLATE), argv[3]);
  if (mode == "scroll_checks") return scroll_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "side_checks") return side_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "stance_pic" && argc == 4) return stance_pic(record(TEMPLATE), argv[3]);
  if (mode == "stance_checks") return stance_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "orbit_checks") return orbit_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "trig_checks") return trig_checks(record(TEMPLATE)["mover"], record(TEMPLATE)["cam"]), trig_world_check(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "top_down_pic" && argc == 4) return top_down_pic(record(TEMPLATE), argv[3]);
  if (mode == "cams_pic" && argc == 4) return cams_pic(record(TEMPLATE), argv[3]);
  if (mode == "cams_checks") return cams_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "top_down_checks") return top_down_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "air_jump_checks") return air_jump_checks(record(TEMPLATE), record("minecraft")), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "climb_checks") return climb_parts_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "climb_route" && argc == 4) return climb_route(record(TEMPLATE), argv[3]);
  if (mode == "secrets_checks") return secrets_checks(record(TEMPLATE), record("minecraft")), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "progress_checks") {
    auto rec = record(TEMPLATE);
    progress_checks(rec["mover"], rec["cam"]);
    printf("RESULT %s\n", g_fails ? "FAIL" : "PASS");
    return g_fails ? 1 : 0;
  }
  if (mode == "quest_checks") return quest_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0; // the quest base's part of checks
  if (mode == "seats_pic" && argc == 4) return seats_pic(record(TEMPLATE), argv[3]);
  if (mode == "extras_d_checks") return extras_d_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "extras_e_checks") return extras_e_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "seats_checks") return seats_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "feel" && argc == 4) return feel(argv[3]);
  if (mode == "vehicle_pic" && argc == 4) return vehicle_pic(argv[3]);
  if (mode == "vehicle_checks") return vehicle_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "flight_checks") return flight_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "flight_pic" && argc == 4) return flight_pic(argv[3]);
  if (mode == "physics_pic" && argc == 4) return physics_pic(argv[3]);
  if (mode == "plat_checks") return platformer_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "talk_checks") return talk_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "swim_checks") return swim_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "swim_pic" && argc == 4) return swim_pic(argv[3]);
  if (mode == "versus_pic" && argc == 4) return versus_pic(record(TEMPLATE), argv[3]);
  if (mode == "versus_checks") return versus_checks(record(TEMPLATE)), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "physics_checks") return physics_checks(), printf("RESULT %s\n", g_fails ? "FAIL" : "PASS"), g_fails ? 1 : 0;
  if (mode == "box_play" && argc == 5) return box_play(argv[3], argv[4]);
  if (mode == "box_save" && argc == 6) return box_save(argv[3], argv[4], argv[5]);
  if (mode == "box_bot" && argc >= 6) return box_bot(strtoull(argv[3], nullptr, 10), (float)atof(argv[4]), argv[5], argc > 6 && !strcmp(argv[6], "frames"));
  if (mode == "box_mobs" && argc == 7) return box_mobs(strtoull(argv[3], nullptr, 10), argv[4], (float)atof(argv[5]), argv[6]);
  if (mode == "box_fight" && argc == 5) return box_fight(argv[3], argv[4]);
  if (mode == "vox" && argc >= 5)
    return vox(strtoull(argv[3], nullptr, 10), argv[4], argc >= 7 ? (float)atof(argv[5]) : 0.0f, argc >= 7 ? (float)atof(argv[6]) : 0.0f, argc >= 8 ? argv[7] : "");
  if (mode == "pic" && argc >= 8) return pic(argv[3], strtoull(argv[4], nullptr, 10), (float)atof(argv[5]), argv[6], argv[7], argc >= 10 ? atoi(argv[8]) : game_resolution.w, argc >= 10 ? atoi(argv[9]) : game_resolution.h);
  fprintf(stderr, "usage: ore_game --sim trace <dir> [filter] | walk <prompt> <seconds> <seed> <out.json> | expect <prompt> [seconds] | where <prompt> [<res file> <pointer>]... | feel <out.json> | pic <prompt> <seed> <seconds> <what|top [x z half_width]|view ...> <out.png> [w h] (any: pace human) | vox <seed> <out.json> [x z] [out.png]\n");
  return 2;
}

// ---------- the per-check time limit: a spin inside one step() fails loudly instead of hanging the gate ----------
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
static int CHECK_LIMIT_S = 240; // no check finished for this long = a spin (a full run's longest gap is far under it); ORE_CHECK_LIMIT_S overrides
[[noreturn]] static void spin_found() {
  RaiseException(0xE0000515, EXCEPTION_NONCONTINUABLE, 0, nullptr); // crash.cpp writes the report with the stack
  for (;;) {}
}
static void watchdog_start() {
  if (const char* e = getenv("ORE_CHECK_LIMIT_S")) CHECK_LIMIT_S = std::max(1, atoi(e));
  g_check_at = now_ms();
  HANDLE main = OpenThread(THREAD_ALL_ACCESS, FALSE, GetCurrentThreadId());
  std::thread([main] {
    while (now_ms() - g_check_at < CHECK_LIMIT_S * 1000LL) std::this_thread::sleep_for(std::chrono::seconds(1));
    bool held = SuspendThread(main) != (DWORD)-1; // first, so the main thread cannot change what is read here
    std::string say = fmt("FAIL  TIMEOUT: no check finished for %d s (a spin inside a step); the stuck check is the one after: ", CHECK_LIMIT_S) + g_last_check + "\n(its call stack: crashes/open/sim_*.txt)\nRESULT FAIL\n";
    DWORD n;
    WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), say.data(), (DWORD)say.size(), &n, nullptr); // not printf: the main thread may hold its lock
    CONTEXT c{};
    c.ContextFlags = CONTEXT_FULL;
    if (held && GetThreadContext(main, &c)) { // the main thread "calls" spin_found where it stands: the report's stack shows the spinning code
      DWORD64 sp = c.Rsp - 8;
      if ((sp & 15) != 8) sp -= 8; // a call's entry alignment
      *(DWORD64*)sp = c.Rip;
      c.Rsp = sp, c.Rip = (DWORD64)&spin_found;
      SetThreadContext(main, &c);
    }
    ResumeThread(main);
    std::this_thread::sleep_for(std::chrono::seconds(30));
    TerminateProcess(GetCurrentProcess(), 3); // the report could not be written
  }).detach();
}
