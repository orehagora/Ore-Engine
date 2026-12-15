// extras_g.h: --sim extras_g_checks (and the end of --sim checks). Each mechanic loads a record with ONLY its own key
// (plus what it needs: combat, vehicles) and is seen working in a running game; time is stepped, never waited for.
#include "extras_g.h"
#include "combat.h"
#include "ui_kit.h"
#include "vehicle.h"
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

static const float DT = 1.0f / 60;
static json demo(const json& tmpl, const json& extra) {
  json r = {{"title", "EXTRAS G"}, {"prompt", "extras g check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, -390}}, {"fp", true},
            {"items", {{{"p", {0, -0.25, 0}}, {"s", {400, 0.5, 400}}, {"c", "#556655"}}}}};
  for (auto& [k, v] : extra.items()) r[k] = v;
  return r;
}
static json combat(json place = json::array(), int hp = 20) { return {{"health", hp}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}; }
static json zombie(float x, float z) { return {{"kind", "zombie"}, {"at", {x, 0.1, z}}}; }
static void play(Game& g, GodotRng& rng, const json& rec, bool ai, uint8_t* keys = nullptr) {
  quiet(g, rng);
  g.ready();
  g.ai = ai;
  g.load_record(Game::prepare(rec));
  for (int f = 0; f < 200 && g.state == "loading"; f++) step(g, DT);
  if (!ai) g.menu_choose(0);
  for (int f = 0; f < 900 && ai && g.state != "play"; f++) step(g, DT);
  g.keys = keys;
}
static void run(Game& g, float secs) { for (int f = 0; f < (int)(secs * 60); f++) step(g, DT); }
static int alive(Game& g, const char* kind) { int n = 0; for (auto& m : g.arena->mobs.live) n += m->mode != "dead" && m->name == kind; return n; }
static MobP first(Game& g) { return g.arena->mobs.live.at(0); }
struct Ears3 { std::vector<std::string> said; void hear(Game& g) { g.happened = [this](const std::string& e, const std::string& w) { said.push_back(e + "/" + w); }; }
  int n(const std::string& e) const { int c = 0; for (auto& s : said) c += s.rfind(e, 0) == 0; return c; } };

void extras_g_checks(const json& tmpl) {
  GodotRng rng(43);
  uint8_t keys[512] = {};
  using SC = SDL_Scancode;
  { Game g; play(g, rng, tmpl, false); check(!g.xg, "extras_g: a record without its keys has no Xg (old records unchanged)"); g.free_all(); }
  { // difficulty
    int lost[3], i = 0;
    double dealt[3];
    for (const char* lv : {"easy", "normal", "hard"}) {
      Game g; play(g, rng, demo(tmpl, {{"combat", combat()}, {"difficulty", {{"level", lv}}}}), false);
      int hp = g.arena->life.hp;
      g.arena->life.hurt(4);
      lost[i] = hp - g.arena->life.hp, dealt[i++] = g.arena->life.fx.mul("damage");
      g.free_all();
    }
    check(lost[0] < lost[1] && lost[1] < lost[2] && dealt[0] > dealt[1] && dealt[1] > dealt[2], fmt("difficulty: a 4-point hit costs %d / %d / %d hp on easy / normal / hard, damage dealt x%.2f / %.2f / %.2f", lost[0], lost[1], lost[2], dealt[0], dealt[1], dealt[2]));
  }
  { // settings menu
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"settings_menu", json::object()}}), false, keys); e.hear(g);
    double look = g.options["look"].get<double>();
    keys[SC(g.key("settings"))] = 1, step(g, DT), keys[SC(g.key("settings"))] = 0, step(g, DT);
    bool open = g.ui && g.ui->panels.size() == 1 && g.ui->panels[0].title == "SETTINGS";
    if (open) g.ui->panels[0].pick(g, 0);
    check(open && g.options["look"].get<double>() != look && e.n("settings/0") == 1, fmt("settings menu: Keypad / opens the panel, LOOK SPEED changes the option %.2f -> %.2f", look, g.options["look"].get<double>()));
    g.options["look"] = look, g.apply_options();
    Game h; play(h, rng, demo(tmpl, {{"settings_menu", json::object()}}), true);
    run(h, 8);
    check(h.xg->opened && h.ui->panels.empty(), "settings menu: the auto-player opens the panel once and picks DONE");
    g.free_all(), h.free_all();
  }
  { // vehicle only
    Game g; play(g, rng, demo(tmpl, {{"vehicle_only", json::object()}, {"vehicles", {{{"kind", "car"}, {"at", {0, -6}}, {"yaw", 0}}}}}), false);
    step(g, DT);
    bool in = g.rides->riding >= 0;
    g.rides->leave(g), step(g, DT);
    check(in && g.rides->riding >= 0, "vehicle only: the player starts in the car and is put back in it after getting out");
    g.free_all();
  }
  { // score counter
    Game g; play(g, rng, demo(tmpl, {{"combat", combat(json::array({zombie(0, -6)}))}, {"score_counter", json::object()}}), false);
    step(g, DT);
    g.arena->mobs.hurt(first(g), 100, g.player.position), run(g, 0.5f);
    check(Ui::value(g, "score") == 10 && g.ui->spec["hud"].size() == 1, fmt("score counter: a kill raises the score to %.0f and the HUD has its counter widget", Ui::value(g, "score")));
    g.free_all();
  }
  { // magic
    json mg = {{"mana", {{"max", 30}, {"regen", 0}}}, {"spells", {{{"id", "bolt"}, {"name", "BOLT"}, {"cost", 8}, {"damage", 6}, {"radius", 3}}, {{"id", "mend"}, {"cost", 10}, {"heal", 8}}}}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"combat", combat(json::array({zombie(0, -6)}))}, {"magic", mg}}), false, keys); e.hear(g);
    double hp0 = first(g)->hp;
    keys[SC(g.key("spell"))] = 1, step(g, DT), keys[SC(g.key("spell"))] = 0, step(g, DT);
    bool bolt = first(g)->hp < hp0 && g.xg->mana < 30 && e.n("spell/bolt") == 1;
    keys[SC(g.key("spell_next"))] = 1, step(g, DT), keys[SC(g.key("spell_next"))] = 0, step(g, DT);
    g.arena->life.hp = 5, keys[SC(g.key("spell"))] = 1, step(g, DT), keys[SC(g.key("spell"))] = 0, step(g, DT);
    check(bolt && g.arena->life.hp >= 12 && g.xg->mana < 15, fmt("magic: Keypad 8 casts BOLT at the zombie (hp %.0f of %.0f), the next spell mends (hp 5 -> %d), mana %.0f of 30", first(g)->hp, hp0, g.arena->life.hp, g.xg->mana));
    mg["mana"]["regen"] = 3;
    Game h; play(h, rng, demo(tmpl, {{"combat", combat(json::array({zombie(0, -9)}), 200)}, {"magic", mg}}), true);
    run(h, 8);
    check(h.xg->casts > 0, fmt("magic: the auto-player cast %d spells at the zombie", h.xg->casts));
    g.free_all(), h.free_all();
  }
  { // critical hits
    double d[2];
    int i = 0;
    for (float chance : {0.0f, 1.0f}) {
      Game g; play(g, rng, demo(tmpl, {{"combat", combat(json::array({zombie(0, -2)}))}, {"critical_hits", {{"chance", chance}, {"mult", 3}}}}), false);
      step(g, DT);
      double hp = first(g)->hp;
      g.arena->mobs.hurt(first(g), 2, g.player.position);
      d[i++] = hp - first(g)->hp;
      if (chance == 1.0f) check(g.xg->crits == 1, "critical hits: the event counted");
      g.free_all();
    }
    check(d[0] == 2 && d[1] == 6, fmt("critical hits: a 2-point blow does %.0f without and %.0f with a certain crit (x3)", d[0], d[1]));
  }
  { // drop in
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"drop_in", {{"height", 40}, {"glide", 4}}}}), false); e.hear(g);
    run(g, 1);
    float y1 = g.player.position.y;
    run(g, 14);
    check(y1 > 33 && y1 < 41 && g.xg->landed && g.player.position.y < 2 && e.n("landed") == 1, fmt("drop in: 1 s after the jump still at %.1f m (the chute caps the fall), landed by 15 s at y %.1f", y1, g.player.position.y));
    g.free_all();
  }
  { // hit feedback
    float y[2];
    int i = 0;
    for (bool on : {false, true}) {
      json rec = demo(tmpl, {{"combat", combat(json::array({zombie(0, -2)}))}});
      if (on) rec["hit_feedback"] = {{"stop", 0.2}, {"slow", 0.0}};
      Game g; play(g, rng, rec, false);
      step(g, DT);
      g.player.position.y = 20, g.player.velocity = glm::vec3(0);
      g.arena->mobs.hurt(first(g), 1, g.player.position);
      run(g, 0.15f);
      y[i++] = g.player.position.y;
      if (on) check(g.xg->stops == 1 && g.xg->shake > 0, "hit feedback: the hit started a hit-stop and a shake");
      g.free_all();
    }
    check(y[1] > y[0] + 0.2f, fmt("hit feedback: 0.15 s after a hit the falling player is at y %.2f with hit-stop, %.2f without", y[1], y[0]));
  }
  { // collectibles
    json set = {{"set", {{{"at", {0, 0, -8}}}, {{"at", {4, 0, -8}}}}}, {"name", "STAR"}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"combat", combat()}, {"collectibles", set}}), false); e.hear(g);
    g.player.position = glm::vec3(0, 0.1f, -8), step(g, DT);
    bool one = g.xg->collected == 1 && Ui::value(g, "collected") == 1;
    g.player.position = glm::vec3(4, 0.1f, -8), step(g, DT);
    check(one && g.xg->collected == 2 && g.flag("collected_all") && e.n("collection_complete") == 1, "collectibles: walking onto each counts it on screen, the last sets the flag and tells the event");
    Game h; play(h, rng, demo(tmpl, {{"combat", combat()}, {"collectibles", set}}), true);
    run(h, 20);
    check(h.xg->collected == 2, fmt("collectibles: the auto-player walked to %d of 2", h.xg->collected));
    g.free_all(), h.free_all();
  }
  { // instant retry
    int hp[2];
    int i = 0;
    for (bool on : {false, true}) {
      json rec = demo(tmpl, {{"combat", combat()}});
      if (on) rec["instant_retry"] = {{"delay", 0.3}};
      Game g; play(g, rng, rec, false);
      step(g, DT);
      g.arena->life.hurt(999), run(g, 1.0f);
      hp[i++] = g.arena->life.dead ? 0 : g.arena->life.hp;
      g.free_all();
    }
    check(hp[0] == 0 && hp[1] == 20, fmt("instant retry: a second after a fall the player is %s without it and back with %d hp with it", hp[0] ? "up" : "still down", hp[1]));
  }
  { // camera zoom
    Game g; play(g, rng, demo(tmpl, {{"camera_zoom", json::object()}}), false, keys);
    keys[SC(g.key("zoom_in"))] = 1, step(g, DT), keys[SC(g.key("zoom_in"))] = 0, run(g, 1);
    View v; v.proj = glm::perspective(1.0f, 1.5f, 0.1f, 100.0f);
    glm::mat4 p0 = v.proj;
    g.xg->view(g, v);
    check(g.xg->zoom_to > 1 && v.proj[0][0] > p0[0][0] * 1.1f, fmt("camera zoom: Keypad + zooms the lens in (x%.2f)", g.xg->zoom));
    Game h; play(h, rng, demo(tmpl, {{"camera_zoom", json::object()}, {"combat", combat(json::array({zombie(0, -20)}))}}), true);
    run(h, 0.3f);
    check(h.xg->zoom_to > 1, "camera zoom: the auto-player zooms in on a far foe");
    g.free_all(), h.free_all();
  }
  { // random events
    json ev = {{"every", {1, 1}}, {"events", {{{"id", "gift"}, {"text", "A GIFT"}, {"flag", "ev_gift"}}}}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"random_events", ev}}), false); e.hear(g);
    run(g, 3.5f);
    check(e.n("random_event/gift") >= 2 && g.flag("ev_gift"), fmt("random events: %d events in 3.5 s at one a second, the flag set", e.n("random_event")));
    g.free_all();
  }
  { // chase
    json ch = {{"kind", "zombie"}, {"count", 2}, {"first", 0.5}, {"secs", 3}, {"every", 100}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"combat", combat(json::array(), 200)}, {"chase", ch}}), false); e.hear(g);
    run(g, 1.5f);
    int hunters = alive(g, "zombie");
    float speed = (float)first(g)->fx.mul("speed");
    run(g, 3);
    check(hunters == 2 && speed > 1.3f && g.xg->survived == 1 && alive(g, "zombie") == 0 && e.n("chase_survived") == 1, fmt("chase: %d hunters at speed x%.2f come in, the player lives %d chase, they give up after", hunters, speed, g.xg->survived));
    Game h; play(h, rng, demo(tmpl, {{"combat", combat(json::array(), 200)}, {"chase", ch}}), true);
    run(h, 6);
    check(h.xg->survived == 1, "chase: the auto-player ran and survived");
    g.free_all(), h.free_all();
  }
  { // lives: each death costs one, the last ends the game, PLAY AGAIN fills them; without the key deaths end nothing
    auto die = [](Game& g) { g.arena->life.hurt(1000), run(g, 0.2f); };
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"combat", combat()}, {"lives", {{"n", 2}}}}), false); e.hear(g);
    step(g, DT);
    double full = Ui::value(g, "lives");
    die(g);
    double one = Ui::value(g, "lives");
    bool going = g.ui->panels.empty(), said = g.xg->note(g).find("Lives 1.") != std::string::npos;
    run(g, 6); // awake again
    die(g);
    bool over = !g.ui->panels.empty() && g.ui->panels.back().title == "GAME OVER";
    if (over) g.ui->panels.back().pick(g, 0);
    Game h; play(h, rng, demo(tmpl, {{"combat", combat()}}), false);
    step(h, DT), die(h), run(h, 6), die(h);
    check(full == 2 && one == 1 && going && said && over && Ui::value(g, "lives") == 2 && e.n("life_lost") == 2 && (!h.ui || h.ui->panels.empty()) && h.arena->life.deaths == 2,
          fmt("lives: 2 hearts, a death leaves %.0f (the plan says so), the second ends the game (GAME OVER), PLAY AGAIN gives %.0f again; without \"lives\" two deaths end nothing", one, Ui::value(g, "lives")));
    g.free_all(), h.free_all();
  }
  { // thirst: drains to 0, then hurts; the auto-player walks to the well below half and drinks it full
    json th = {{"max", 4}, {"rate", 1}, {"hurt_every", 1}, {"wells", {{{"at", {0, 0.1, -12}}}}}};
    Game g; Ears3 e; play(g, rng, demo(tmpl, {{"combat", combat()}, {"thirst", th}}), false); e.hear(g);
    int hp = g.arena->life.hp;
    run(g, 6.5f);
    bool dry = Ui::value(g, "thirst") == 0 && e.n("thirsty") == 1 && g.arena->life.hp < hp;
    Game h; Ears3 f; play(h, rng, demo(tmpl, {{"combat", combat()}, {"thirst", th}}), true); f.hear(h);
    bool said = false;
    for (int i = 0; i < 60 * 20 && f.n("drank") == 0; i++) step(h, DT), said |= h.xg->note(h).find("going to the well") != std::string::npos;
    check(dry && f.n("drank") >= 1 && said && Ui::value(h, "thirst") == 4,
          fmt("thirst: 4 at 1 a second is dry by 4 s (thirsty %d) and hurts (hp %d of %d); the auto-player goes to the well 12 m off (the plan says so: %d) and drinks it full (drank %d, thirst %.0f)", e.n("thirsty"), g.arena->life.hp, hp, (int)said, f.n("drank"), Ui::value(h, "thirst")));
    g.free_all(), h.free_all();
  }
}
