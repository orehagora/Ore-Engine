// --sim checks for rpg_character_build (charbuild.h), time injected, plus --sim charbuild_pic <out.png>.
#include "charbuild.h"
#include "combat.h"
#include "game.h"
#include "pack.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

// a walking sim fixed level (a 40 m floor) with "combat" and a character build of the starter kit; `own` over the kit
static json demo(const json& tmpl, const json& own, const json& place = json::array()) {
  json c = {{"kit", "starter"}, {"curve", {{"table", {4, 6}}, {"per", 6}}}};
  for (auto& [k, v] : own.items()) c[k] = v;
  return {{"title", "BUILD CHECK"}, {"prompt", "character build check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 18}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}}, {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}},
          {"character", c}};
}

static void play(Game& g, GodotRng& rng, const json& rec, bool ai) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, 1.0f / 60);
  if (!ai) g.menu_choose(0);
  step(g, 1.0f / 60);
}

static void run(Game& g, double s) {
  for (int f = 0; f < (int)(s * 60); f++) step(g, 1.0f / 60);
}

void charbuild_checks(const json& tmpl) {
  GodotRng rng(17);
  { // no "character": nothing changes
    Game g;
    json rec = demo(tmpl, json::object());
    rec.erase("character");
    play(g, rng, rec, false);
    check(!g.cb && g.arena->life.fx.base.empty() && g.arena->life.fx.mul("damage") == 1.0 && g.arena->life.max_hp == 20 && g.arena->life.need(1) == 15,
          "character build: a record without \"character\" has none (stat table empty, health 20, the old 10 + 5 L curve)");
    g.free_all();
  }
  { // experience from data, the curve, points; attributes, class, skills and a buff stack in the stat table
    Game g;
    play(g, rng, demo(tmpl, {{"class", "fighter"}}), false);
    CharBuild& c = *g.cb;
    Survival& L = g.arena->life;
    double dmg0 = L.fx.mul("damage");
    int hp0 = L.max_hp;
    g.arena->stats["killed"]["boar"] = 2; // two kills (5 xp each, starter kit): 4 + 6 reaches level 2
    run(g, 0.3);
    bool lv = L.xp == 10 && L.level() == 2 && c.best == 2 && c.points() == 3;
    check(lv && fabs(dmg0 - 1.35) < 1e-9 && hp0 == 22 && L.max_hp == 24,
          fmt("character build: two kills give 10 xp, level %d on the table curve [4, 6], %d points (1 + 1 a level); the fighter's MIGHT 2 + HARD HITS make damage x%.2f, GRIT and levels health %d -> %d",
              L.level(), c.points(), dmg0, hp0, L.max_hp));
    bool fx = L.fx.apply("strength");
    double both = L.fx.mul("damage");
    L.fx.clear(); // a death clears effects, never the build
    check(fx && fabs(both - 1.85) < 1e-9 && fabs(L.fx.mul("damage") - 1.35) < 1e-9,
          fmt("character build: a strength buff stacks with the build in one table (x%.2f), clearing effects leaves the build (x%.2f)", both, L.fx.mul("damage")));
    std::string why_q = c.can_learn(g, "quick_feet"), why_r = c.can_learn(g, "rush");
    Ui::act(g, "learn burst");
    bool learnt = c.skills["burst"] == 1 && c.points() == 2 && c.abilities().count("burst");
    Ui::act(g, "raise grit");
    check(why_q == "needs MEND" && why_r == "needs QUICK FEET" && learnt && c.points() == 1 && L.max_hp == 26,
          fmt("character build: skills need others first ('%s', '%s') and cost points; BURST learnt by a ui action gives its ability; a point in GRIT (%d health, %d points left)",
              why_q.c_str(), why_r.c_str(), L.max_hp, c.points()));
    MobP boar = g.arena->mobs.spawn("boar", g.player.position + glm::vec3(2, 0, 0));
    double mana = c.meters[0].v;
    bool used = c.use(g, "burst");
    double paid = mana - c.meters[0].v;
    std::string again = c.can_use(g, "burst");
    run(g, 5.1);
    std::string later = c.can_use(g, "burst");
    c.meters[0].v = 1;
    std::string poor = c.can_use(g, "burst");
    check(used && boar->hp < 10 && fabs(paid - 3) < 0.01 && again == "cooling down" && later.empty() && poor == "needs 3 MANA",
          fmt("character build: BURST hits the boar 2 m off (%.2f left of 10), costs 3 mana (%.1f before), cools down 5 s ('%s', then '%s'), needs mana ('%s')", boar->hp, mana, again.c_str(), later.c_str(), poor.c_str()));
    run(g, 2.0);
    check(fabs(c.meters[0].v - 2.0) < 0.05, fmt("character build: mana fills at 0.5 a second (1 -> %.2f in 2 s)", c.meters[0].v));
    json saved = g.save();
    Game h;
    play(h, rng, demo(tmpl, {{"class", "fighter"}}), false);
    h.load(saved);
    run(h, 0.1);
    check(h.cb->skills == c.skills && h.cb->attrs == c.attrs && h.cb->points() == c.points() && fabs(h.arena->life.fx.mul("damage") - L.fx.mul("damage")) < 1e-9,
          fmt("character build: a live rebuild keeps class, skills, points and the stat table (x%.2f)", h.arena->life.fx.mul("damage")));
    h.free_all(), g.free_all();
  }
  { // equipment: a pack item with "gear" worn changes stats; sold, it comes off
    Game g;
    json rec = demo(tmpl, {{"class", "fighter"}});
    rec["pack"] = {{"items", {{"blade", {{"price", 5}, {"gear", {{"slot", "hand"}, {"feeds", {{"damage", 0.5}}}}}}}}}};
    play(g, rng, rec, false);
    g.pack->add("blade", 1);
    bool worn = g.cb->equip(g, "blade");
    double with = g.arena->life.fx.mul("damage");
    g.pack->take("blade", 1);
    g.cb->refresh(g);
    check(worn && fabs(with - 1.85) < 1e-9 && fabs(g.arena->life.fx.mul("damage") - 1.35) < 1e-9 && g.cb->gear.empty(),
          fmt("character build: a worn blade (gear in the pack) adds its damage (x%.2f); gone from the bag it comes off (x%.2f)", with, g.arena->life.fx.mul("damage")));
    g.free_all();
  }
  { // the human's keys: C opens the character screen, R uses an ability; the class is chosen on a panel
    Game g;
    play(g, rng, demo(tmpl, json::object()), false);
    bool asked = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "CHOOSE A CLASS";
    uint8_t keys[512] = {};
    g.keys = keys;
    g.accept = true, step(g, 1.0f / 60); // Enter on the first: fighter
    bool chose = g.cb->cls == "fighter" && (g.ui->panels.empty());
    keys[(SDL_Scancode)Game::dkey("character")] = 1, step(g, 1.0f / 60), keys[(SDL_Scancode)Game::dkey("character")] = 0, step(g, 1.0f / 60);
    bool screen = g.cb->shown(g) && g.ui->panels.back().title.rfind("LEVEL 0", 0) == 0;
    keys[(SDL_Scancode)Game::dkey("character")] = 1, step(g, 1.0f / 60), keys[(SDL_Scancode)Game::dkey("character")] = 0, step(g, 1.0f / 60);
    g.cb->skills["mend"] = 1;
    g.arena->life.hp = 10;
    keys[SDL_SCANCODE_V] = 1, step(g, 1.0f / 60), keys[SDL_SCANCODE_V] = 0;
    check(asked && chose && screen && !g.cb->shown(g) && g.arena->life.hp == 16 && g.cb->ready["mend"] > 7,
          fmt("character build: no class in the record asks for one (Enter takes FIGHTER), K opens and shuts the character screen, V uses MEND (health %d)", g.arena->life.hp));
    g.free_all();
  }
  { // the block sandbox: its own life's experience and the stat table its blows read
    Game g;
    GodotRng r2(3);
    quiet(g, r2);
    g.rec = {{"title", "BOX BUILD"}, {"genre", "Block sandbox"}, {"character", {{"kit", "starter"}, {"class", "mender"}, {"curve", {{"base", 3}, {"per", 0}}}}}};
    g.state = "play", g.ai = false;
    g.box = std::make_shared<Sandbox>(); // never prepared: its life, stats and tell are what is read
    g.box->game = &g, g.box->life.box = g.box.get(), g.box->life.game = &g;
    CharBuild::load(g);
    g.cb->tick(g, 1.0f / 60);
    g.box->life.add_xp(6);
    g.cb->tick(g, 1.0f / 60);
    bool used = g.cb->use(g, "mend");
    check(&g.cb->life(g) == &g.box->life && g.box->life.level() == 2 && g.cb->points() == 3 && fabs(g.box->life.fx.mul("speed") - 1.04) < 1e-9 && used && g.cb->meters[0].v < 10,
          fmt("character build: in the block sandbox its xp (6 on a flat 3 curve: level %d) gives points, the mender's PACE feeds the speed its body reads (x%.2f), MEND is used",
              g.box->life.level(), g.box->life.fx.mul("speed")));
  }
  { // the auto-player: takes a class, kills for experience, spends its points by its order, then uses BURST for its goal
    Game g;
    json rec = demo(tmpl, json::object(), json::array({{{"kind", "zombie"}, {"at", {0, 0.1, -7}}}, {{"kind", "zombie"}, {"at", {-3, 0.1, -9}}}, {{"kind", "zombie"}, {"at", {3, 0.1, -12}}}}));
    rec["achievements"] = {{{"id", "burst"}, {"name", "Big Burst"}, {"at", "/ev/ability/burst"}, {"plan", "level up, learn BURST and use it"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> said;
    std::string line;
    for (int f = 0; f < 60 * 120 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (!g.cb->said.empty()) said.insert(g.cb->said);
      if (f % 60 == 0 && g.plan().find("Build: level") != std::string::npos) line = g.plan();
    }
    bool spent = said.count("learnt HARD HITS") && g.cb->skills["hard_hits"] >= 2 && g.cb->skills["burst"] == 1 && g.cb->cls == "fighter" && g.cb->points() == 0;
    std::string all;
    for (auto& s : said) all += s + "; ";
    check(earned.size() == 1 && spent && !line.empty(),
          fmt("character build: the auto-player takes FIGHTER, kills for xp, learns HARD HITS then BURST by its order and uses it for \"Big Burst\" at %.0f s; its plan: %s (did: %s)", now, line.c_str(), all.c_str()));
    g.free_all();
  }
}

int charbuild_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl, {{"class", "fighter"}}, json::array({{{"kind", "zombie"}, {"at", {0.6, 0.1, -4}}}})), false);
  g.yaw = 0, g.pitch = -0.12f;
  g.cb->skills["burst"] = 1, g.cb->skills["mend"] = 1, g.cb->best = 2;
  g.cb->refresh(g);
  g.cb->use(g, "burst");
  run(g, 1.5);
  g.cb->meters[0].v = 6;
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](const std::string& path) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(path.c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  shoot(out);
  g.cb->open(g);
  step(g, 1.0f / 60);
  shoot(out.substr(0, out.size() - 4) + "_screen.png");
  printf("%s: level %d, points %d\n", out.c_str(), g.cb->life(g).level(), g.cb->points());
  g.free_all();
  return 0;
}
