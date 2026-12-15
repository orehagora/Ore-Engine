// versus_fighting_core's --sim checks (versus.h): each part of the base with time injected (fixed steps, no waiting),
// the auto-player winning a bout; --sim versus_pic <dir> puts a round on screen.
#include "versus.h"
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "ps1.h"
#include <SDL3/SDL_scancode.h>
#include <filesystem>
#include <stb_image_write.h>
using nlohmann::json;
using namespace gd;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp
glm::mat4 camera(const Game& g);

constexpr float DT = 1.0f / 60;
using F = Versus::Fighter;
using In = Versus::In;

// The demo record: a flat fixed level (a 40 m floor), "versus" with a dummy opponent that only does what a check queues.
static json demo(const json& tmpl, const json& vs) {
  json v = {{"skill", "dummy"}, {"skills", {{"dummy", {{"block", 0}, {"aggro", 0}, {"jump", 0}, {"walk_back", 0}, {"special", 0}, {"throws", 0}, {"punish", 0}, {"anti_air", 0}, {"tech", 0}, {"mash", 0}}}}}};
  for (auto& [k, x] : vs.items()) v[k] = x;
  return {{"title", "VERSUS CHECK"}, {"prompt", "versus check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}},
          {"sky", "#86b4e0"}, {"ambient", "#e0dcd0"}, {"sun", {-55, 30}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 8}}, {"c", "#6a5a48"}}}}, {"versus", v}};
}

struct Bout {
  Game g;
  GodotRng rng{31};
  uint8_t keys[512] = {};
  std::vector<std::string> said;
  Versus& V() { return *g.versus; }
  F& me() { return V().f[0]; }
  F& foe() { return V().f[1]; }
  void open(const json& rec, bool ai = false) {
    quiet(g, rng);
    g.ready();
    g.ai = ai;
    g.load_record(Game::prepare(rec));
    for (int i = 0; i < 200 && g.state == "loading"; i++) step(g, DT);
    if (!ai) g.menu_choose(0);
    g.keys = keys;
    g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + " " + w); };
    for (int i = 0; i < 600 && g.versus && !(g.state == "play" && V().state == "fight"); i++) step(g, DT); // past the menu and the round's count-in
  }
  void run(int n) { for (int i = 0; i < n; i++) step(g, DT); }
  void press(int code, int hold = 1) { keys[code] = 1, run(hold), keys[code] = 0; }
  void dir(int code, int n) { keys[code] = 1, run(n), keys[code] = 0; }
  void close_in(float gap) { // both fighters set down this far apart, standing, mid stage
    me().x = V().mid - gap * 0.5f, foe().x = V().mid + gap * 0.5f, me().face = 1, foe().face = -1;
    for (F* x : {&me(), &foe()}) x->state = "stand", x->vx = x->vy = 0, x->move = nullptr, x->stun = 0, x->hp = x->kind.health, x->combo = 0, x->y = x->floor;
    V().freeze = 0;
  }
  void foe_hold(int d, int n) { for (int i = 0; i < n; i++) foe().queue.push_back({d, 0}); }
  int heard(const std::string& e) { int n = 0; for (auto& s : said) n += s.rfind(e + " ", 0) == 0; return n; }
};

void versus_checks(const json& tmpl) {
  { // off without the key; the block sandbox gets none
    Bout b;
    json plain = demo(tmpl, json::object()), box = record("minecraft");
    plain.erase("versus"), box["versus"] = json::object();
    b.open(plain);
    check(!b.g.versus && !Versus::make(box), "versus: a record without \"versus\" has none (old records unchanged); a block sandbox gets none");
    b.g.free_all();
  }
  { // frame data on the fixed steps: a jab's startup, hit-stop and hitstun; the hurt box
    Bout b;
    b.open(demo(tmpl, json::object()));
    b.close_in(1.0f);
    b.foe_hold(5, 200);
    b.keys[(SDL_Scancode)Game::dkey("fight_lp")] = 1;
    int to_hit = 0, to_free = 0;
    for (int i = 1; i < 40 && !to_hit; i++) {
      b.run(1), b.keys[(SDL_Scancode)Game::dkey("fight_lp")] = 0;
      if (b.foe().state == "hitstun") to_hit = i;
    }
    for (int i = 1; i < 60 && !to_free; i++) b.run(1), to_free = b.foe().state == "stand" ? i : 0;
    const VsMove* jab = nullptr;
    for (auto& m : b.me().kind.moves) if (m.id == "jab") jab = &m;
    float hp = b.foe().hp;
    bool wait = b.V().state == "fight";
    check(jab && to_hit == jab->startup + 1 && to_free >= jab->hitstop + jab->hitstun - 1 && to_free <= jab->hitstop + jab->hitstun + 1 && hp == b.foe().kind.health - jab->damage && wait,
          fmt("versus frame data: U (light punch) lands on step %d (startup %d + 1), the foe is free %d steps later (hit-stop %d + hitstun %d), damage %.0f of %.0f",
              to_hit, jab ? jab->startup : -1, to_free, jab ? jab->hitstop : -1, jab ? jab->hitstun : -1, b.foe().kind.health - hp, b.foe().kind.health));
    b.close_in(1.0f), b.foe().queue.clear();
    b.foe_hold(2, 60), b.run(2);
    b.press((SDL_Scancode)Game::dkey("fight_lp")), b.run(20);
    bool whiff = b.foe().hp == b.foe().kind.health && b.foe().state == "crouch";
    b.close_in(1.0f), b.foe().queue.clear(), b.foe_hold(5, 60);
    b.close_in(3.5f), b.press((SDL_Scancode)Game::dkey("fight_lp")), b.run(20);
    bool short_of = b.foe().hp == b.foe().kind.health;
    check(whiff && short_of, fmt("versus hurt boxes: a jab's box (1.2-1.5 m up) passes over a crouching foe (1.0 m) and is short of one 3.5 m off (%d %d)", (int)whiff, (int)short_of));
    b.g.free_all();
  }
  { // blocking: back blocks mid and high, down-back blocks low and mid, chip damage, a low beats a standing guard
    Bout b;
    b.open(demo(tmpl, json::object()));
    auto try_hit = [&](int guard, int key, bool crouch) { // the foe holds a guard; I press key (crouched for a low)
      b.close_in(1.0f), b.foe().queue.clear(), b.foe_hold(guard, 80), b.run(2);
      if (crouch) b.keys[SDL_SCANCODE_S] = 1;
      b.run(1), b.press(key), b.run(40), b.keys[SDL_SCANCODE_S] = 0;
      return b.foe().kind.health - b.foe().hp;
    };
    int blocks0 = b.heard("blocked");
    float mid_stand = try_hit(4, (SDL_Scancode)Game::dkey("fight_lp"), false), low_stand = try_hit(4, (SDL_Scancode)Game::dkey("fight_hk"), true), low_crouch = try_hit(1, (SDL_Scancode)Game::dkey("fight_hk"), true);
    float high_crouch = try_hit(1, (SDL_Scancode)Game::dkey("fight_hk"), false), high_stand = try_hit(4, (SDL_Scancode)Game::dkey("fight_hk"), false);
    int blocks = b.heard("blocked") - blocks0;
    check(mid_stand > 0 && mid_stand < 1 && low_stand >= 8 && low_crouch > 0 && low_crouch < 2 && high_crouch >= 10 && high_stand > 0 && high_stand < 2 && blocks == 3,
          fmt("versus blocking: back blocks the jab (chip %.2f), the low sweep beats a standing guard (%.1f) and is blocked crouching (%.2f), the overhead heel beats a crouching guard (%.1f) and is blocked standing (%.2f); %d blocks heard",
              mid_stand, low_stand, low_crouch, high_crouch, high_stand, blocks));
    b.g.free_all();
  }
  { // motion and charge inputs
    Bout b;
    b.open(demo(tmpl, json::object()));
    auto move_after = [&](std::vector<std::pair<int, int>> seq, int button, int with = 0) { // directions held for n steps, then the button (with a direction held)
      b.close_in(3.0f), b.foe().queue.clear(), b.foe_hold(5, 400);
      for (auto [code, n] : seq) b.keys[code] = 1, b.run(n), b.keys[code] = 0;
      if (with) b.keys[with] = 1;
      b.keys[button] = 1, b.run(1), b.keys[button] = 0;
      std::string id = b.me().move ? b.me().move->id : "-";
      for (auto& k : b.keys) k = 0;
      b.run(70);
      return id;
    };
    std::string qcf; // 236: down, down-forward (S + D together), forward, then I
    b.close_in(3.0f), b.foe().queue.clear(), b.foe_hold(5, 400);
    b.keys[SDL_SCANCODE_S] = 1, b.run(2), b.keys[SDL_SCANCODE_D] = 1, b.run(2), b.keys[SDL_SCANCODE_S] = 0, b.run(2), b.keys[(SDL_Scancode)Game::dkey("fight_hp")] = 1, b.run(1);
    qcf = b.me().move ? b.me().move->id : "-";
    for (auto& k : b.keys) k = 0;
    b.run(70);
    std::string plain = move_after({}, (SDL_Scancode)Game::dkey("fight_hp"));
    b.close_in(3.0f), b.foe().queue.clear(), b.foe_hold(5, 400); // the same 236, then forward held 20 steps before I: too old, the plain move
    b.keys[SDL_SCANCODE_S] = 1, b.run(2), b.keys[SDL_SCANCODE_D] = 1, b.run(2), b.keys[SDL_SCANCODE_S] = 0, b.run(20), b.keys[(SDL_Scancode)Game::dkey("fight_hp")] = 1, b.run(1);
    std::string late = b.me().move ? b.me().move->id : "-";
    for (auto& k : b.keys) k = 0;
    b.run(70);
    std::string charge = move_after({{SDL_SCANCODE_A, 45}}, (SDL_Scancode)Game::dkey("fight_hk"), SDL_SCANCODE_D), uncharged = move_after({{SDL_SCANCODE_A, 10}}, (SDL_Scancode)Game::dkey("fight_hk"), SDL_SCANCODE_D);
    int specials = b.heard("special");
    check(qcf == "ember_palm" && plain == "cross" && late == "cross" && charge == "ram_charge" && uncharged == "axe_heel",
          "versus inputs: 236 + I is EMBER PALM, I alone HOOK CROSS, 236 then forward held 20 steps is the plain move, back held 45 steps then forward + K is RAM CHARGE, held 10 is AXE HEEL: " + qcf + " " + plain + " " + late + " " + charge + " " + uncharged +
              fmt(" (%d specials landed)", specials));
    b.g.free_all();
  }
  { // throws, a throw break, a grapple that is mashed out of
    Bout b;
    b.open(demo(tmpl, json::object()));
    b.close_in(0.8f), b.foe_hold(5, 300);
    float x0 = b.me().x;
    b.press((SDL_Scancode)Game::dkey("fight_throw")), b.run(80);
    bool thrown = b.foe().kind.health - b.foe().hp == 13 && b.heard("throw") == 1 && b.me().x > b.foe().x && x0 < b.me().x;
    b.close_in(0.8f), b.foe().queue.clear();
    b.foe_hold(5, 7), b.foe().queue.push_back({5, Versus::THROW}), b.foe_hold(5, 100); // the throw button 3 steps into the grab
    b.press((SDL_Scancode)Game::dkey("fight_throw")), b.run(60);
    bool broke = b.foe().hp == b.foe().kind.health && b.heard("tech") == 1;
    b.close_in(0.8f), b.foe().queue.clear(), b.foe_hold(5, 300);
    for (int code : {SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D}) { // 41236: back, down-back, down, down-forward, forward
      b.keys[code] = 1, b.run(2);
      if (code == SDL_SCANCODE_S) b.keys[SDL_SCANCODE_A] = 0, b.run(2);
      if (code == SDL_SCANCODE_D) b.keys[SDL_SCANCODE_S] = 0, b.run(2);
    }
    b.keys[(SDL_Scancode)Game::dkey("fight_throw")] = 1, b.run(1);
    for (auto& k : b.keys) k = 0;
    std::string grip = b.me().move ? b.me().move->id : "-";
    b.run(150);
    float held_dmg = b.foe().kind.health - b.foe().hp; // ticks of 3 then the 6 at the end
    b.close_in(0.8f), b.foe().queue.clear();
    b.foe_hold(5, 17); // it starts mashing once held (a jab pressed before would hit first)
    for (int i = 0; i < 30; i++) b.foe().queue.push_back({5, Versus::LP}), b.foe().queue.push_back({5, 0});
    for (int code : {SDL_SCANCODE_A, SDL_SCANCODE_S, SDL_SCANCODE_D}) {
      b.keys[code] = 1, b.run(2);
      if (code == SDL_SCANCODE_S) b.keys[SDL_SCANCODE_A] = 0, b.run(2);
      if (code == SDL_SCANCODE_D) b.keys[SDL_SCANCODE_S] = 0, b.run(2);
    }
    b.keys[(SDL_Scancode)Game::dkey("fight_throw")] = 1, b.run(1);
    for (auto& k : b.keys) k = 0;
    b.run(80);
    bool escaped = b.heard("escape") == 1 && b.foe().kind.health - b.foe().hp < held_dmg;
    check(thrown && broke && grip == "iron_clinch" && held_dmg >= 20 && escaped,
          fmt("versus grabs: L throws a foe in reach (13 damage, sides swapped: %d), the throw button 3 steps in breaks it (%d), 41236 + L is IRON CLINCH (%s) doing %.0f while held, mashing escapes it (%d)",
              (int)thrown, (int)broke, grip.c_str(), held_dmg, (int)escaped));
    b.g.free_all();
  }
  { // rounds: a KO, round pips, a full-health next round, time out by health share, the match won
    Bout b;
    b.open(demo(tmpl, {{"rounds", {{"win", 2}, {"time", 30}, {"intro", 0.5}, {"between", 1}}}}));
    b.close_in(1.0f), b.foe_hold(5, 2000), b.foe().hp = 2;
    b.press((SDL_Scancode)Game::dkey("fight_lp")), b.run(10);
    bool ko = b.heard("ko") == 1 && b.heard("round_won") == 1 && b.me().rounds == 1 && b.V().state == "end";
    b.run(120);
    bool next = b.V().round == 2 && b.V().state == "fight" && b.foe().hp == b.foe().kind.health;
    b.foe().hp = 50, b.V().clock = 0.05f, b.run(5);
    bool time = b.heard("time_up") == 1 && b.me().rounds == 2 && b.heard("versus_won") == 0;
    b.run(70);
    bool won = b.heard("versus_won") == 1 && b.heard("win") == 1 && b.g.state == "win" && b.g.wins == 1;
    check(ko && next && time && won, fmt("versus rounds: a KO wins round 1 (%d), round 2 starts at full health after the pause (%d), the clock out goes to the bigger health share (%d), two rounds win the bout and the game's win (%d)",
                                         (int)ko, (int)next, (int)time, (int)won));
    b.g.free_all();
  }
  { // skill levels from data: the same attacks blocked far more by "master" than by "rookie"
    float share[2];
    const char* lv[2] = {"rookie", "master"};
    for (int s = 0; s < 2; s++) {
      Bout b;
      b.open(demo(tmpl, {{"skill", lv[s]}, {"rounds", {{"time", 0}}}}));
      int tries = 30, blocked0 = b.heard("blocked"), hit0 = b.heard("hit");
      for (int i = 0; i < tries; i++) {
        b.close_in(1.1f), b.foe().think_t = 999, b.foe().queue.clear(); // it only defends
        b.press((SDL_Scancode)Game::dkey("fight_hp")), b.run(45);
      }
      int bl = b.heard("blocked") - blocked0, h = b.heard("hit") - hit0;
      share[s] = bl + h ? (float)bl / (bl + h) : 0;
      b.g.free_all();
    }
    check(share[0] < 0.35f && share[1] > 0.75f, fmt("versus skill levels: the rookie blocks %.0f%% of 30 crosses, the master %.0f%% (react, block chance from game/versus.json skills)", share[0] * 100, share[1] * 100));
  }
  { // the camera frames both fighters from the side
    Bout b;
    b.open(demo(tmpl, json::object()));
    b.close_in(4.0f);
    glm::mat4 c = camera(b.g);
    glm::vec3 eye(c[3]);
    check(fabsf(eye.x - b.V().mid) < 0.01f && eye.z > b.V().plane + 6, fmt("versus camera: over the fighters' middle (%.2f vs %.2f), %.1f m off the plane", eye.x, b.V().mid, eye.z - b.V().plane));
    b.g.free_all();
  }
  { // the auto-player fights a rookie: lands a special, a throw, wins the bout, earns all three, its plan line says so
    Bout b;
    json rec = demo(tmpl, {{"skill", "rookie"}, {"rounds", {{"win", 2}, {"time", 60}, {"intro", 1}, {"between", 1.5}}}});
    json list = json::array();
    for (auto& a : Versus::achievements(rec, json::array())) list.push_back(a);
    std::swap(list[0], list[1]), std::swap(list[0], list[2]); // special, throw, then won
    rec["achievements"] = list;
    json earned = json::array();
    double now = 0;
    b.open(rec, true);
    sim_achievements(b.g, earned, now);
    std::string line;
    bool planned = false;
    for (int i = 0; i < 60 * 240 && earned.size() < 3; i++) {
      step(b.g, DT), now += DT;
      if (i % 30 == 0 && b.g.state == "play") line = b.g.plan(), planned |= line.find("win the bout against DREGMAR") != std::string::npos && line.find("Plan: ") != std::string::npos && b.V().state == "fight";
    }
    std::string ids;
    for (auto& e : earned) ids += e["id"].get<std::string>() + " ";
    check(earned.size() == 3 && planned && b.heard("versus_won") >= 1, "versus auto-player: against a rookie it lands a special, throws, wins the bout and earns " + ids + fmt("in %.0f s; its plan line names the bout (%d): ", now, (int)planned) + line);
    b.g.free_all();
  }
  { // ring out: no walls; walking stops at the edge; heavy kicks push a foe at the edge over it and end the round
    float edge_x[2];
    int outs[2];
    for (int on = 0; on < 2; on++) {
      Bout b;
      b.open(demo(tmpl, on ? json{{"stage", {{"width", 11}, {"ring_out", true}}}} : json{{"stage", {{"width", 11}}}}));
      b.close_in(3.0f), b.foe().queue.clear(), b.foe_hold(5, 600);
      b.dir(SDL_SCANCODE_A, 240); // walk away from the foe, to the left edge
      edge_x[on] = b.me().x - (b.V().mid - b.V().half);
      b.me().x = b.V().mid + b.V().half - 1.2f, b.foe().x = b.V().mid + b.V().half - 0.4f, b.me().face = 1, b.foe().face = -1;
      bool said = b.g.plan().find("edge") != std::string::npos;
      for (int k = 0; k < 6 && b.V().state == "fight"; k++) b.press((SDL_Scancode)Game::dkey("fight_hk")), b.run(45);
      outs[on] = b.heard("ring_out");
      if (on) check(outs[1] == 1 && b.V().state != "fight" && b.me().rounds == 1 && b.V().banner == "RING OUT" && edge_x[1] >= 0 && said,
                    fmt("versus ring-out: walking left stops at the edge (%.2f m inside); heavy kicks push the foe at the right edge over it: RING OUT, the round is mine (rounds %d); the plan says so", edge_x[1], b.me().rounds));
      b.g.free_all();
    }
    check(outs[0] == 0, "versus ring-out: without \"ring_out\" the wall holds the foe (no ring out)");
  }
}

int versus_pic(const json& tmpl, const std::string& dir) {
  std::filesystem::create_directories(dir);
  Bout b;
  b.open(demo(tmpl, {{"skill", "fair"}}), true);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shot = [&](const std::string& name) {
    tv_frame(b.g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png((dir + "/" + name).c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  b.run(60 * 6);
  shot("versus_fight.png");
  for (int i = 0; i < 600 && b.foe().state != "hitstun"; i++) b.run(1);
  shot("versus_hit.png");
  printf("%s: round %d, %s %.0f / %s %.0f, %s | %s\n", dir.c_str(), b.V().round, b.me().kind.name.c_str(), b.me().hp, b.foe().kind.name.c_str(), b.foe().hp, b.me().state.c_str(), b.g.plan().c_str());
  b.g.free_all();
  return 0;
}
