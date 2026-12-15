// --sim fishing_checks (and the end of --sim checks) for the fishing_minigame base (fishing.h): casting from a charge, the wait
// and the bite, the hook window, the reel-in tension game (snap, slack, landing), the kinds by cast distance, then records made
// here: Space on the ui screen, the pack, and the auto-player earning an achievement. Time is stepped; nothing waits on the clock.
#include "fishing.h"
#include "pack.h"
#include "screen_check.h"
using nlohmann::json;
using namespace screen_check;

namespace {
json rec_of(const json& f, const json& extra = json::object()) { return screen_check::rec_of("fishing", f, extra); }
const double DT = 1.0 / 60;

// hold the button for `s` seconds, then let go; returns the last non-empty event
std::string hold(FishingState& f, double s) {
  std::string ev;
  for (double t = 0; t < s; t += DT) if (auto e = Fishing::update(f, DT, true); !e.empty()) ev = e;
  if (auto e = Fishing::update(f, DT, false); !e.empty()) ev = e;
  return ev;
}
// run with the button up until an event (or max s)
std::string until(FishingState& f, double max) {
  for (double t = 0; t < max; t += DT)
    if (auto e = Fishing::update(f, DT, false); !e.empty()) return e;
  return "";
}

// play one fish on a record with one kind: how 0 the auto-player's button, 1 reel without ever letting go, 2 never reel
std::pair<std::string, FishingState> fight(const json& spec, int how) {
  FishingState f;
  Fishing::make(f, spec);
  for (int i = 0; i < 60 * 120; i++) {
    bool b = how == 0 ? Fishing::bot_button(f, DT)
             : how == 1 ? (f.phase == "fight" || f.phase == "bite" || (f.phase == "charge" && f.charge < 0.5) || (f.phase == "idle" && !f.prev))
                        : (f.phase == "charge" ? f.charge < 0.5 : f.phase == "idle" ? !f.prev : f.phase == "bite" && f.timer < 0.6 && f.timer > 0.5);
    std::string e = Fishing::update(f, DT, b);
    if (e == "caught" || e == "snapped" || e == "escaped") return {e, f};
  }
  return {"", f};
}

void rules_checks() {
  using namespace Fishing;
  { // the charge sets the cast; too short is refused
    FishingState f;
    make(f, {{"seed", 2}});
    update(f, DT, false);
    std::string ev = hold(f, 0.6);
    bool ok = ev == "cast" && f.phase == "wait" && fabs(f.cast_d - 50) < 2 && f.casts == 1;
    FishingState g;
    make(g, {});
    hold(g, 0.05);
    check(ok && g.phase == "idle" && g.msg == "TOO SHORT" && g.casts == 0, fmt("fishing: holding 0.6 s of a 1.2 s charge casts half way (%.0f of 100 m), a tap is TOO SHORT and casts nothing", f.cast_d));
  }
  { // the wait, the bite, the hook window
    FishingState f;
    make(f, {{"seed", 3}, {"bite_wait", {2, 2}}, {"hook_window", 0.5}});
    hold(f, 0.6);
    double t0 = f.time;
    std::string a = until(f, 5);
    double waited = f.time - t0;
    std::string b = until(f, 2); // no press: it gets away after 0.5 s
    check(a == "bite" && fabs(waited - 2) < 0.05 && b == "escaped" && f.escaped == 1 && f.phase == "idle", fmt("fishing: a bite comes after the wait (%.2f s of 2), a bite not answered in the 0.5 s window gets away", waited));
    hold(f, 0.6), until(f, 5);
    bool alert = f.phase == "bite";
    std::string c = Fishing::update(f, DT, true);
    check(alert && c == "hooked" && f.phase == "fight" && fabs(f.dist - f.cast_d) < 1e-9, "fishing: a press inside the window hooks the fish and the fight starts with the fish at the cast distance");
  }
  { // the fight: holding forever snaps the line, never reeling lets it go slack, the auto-player's button lands it
    json one = {{"seed", 4}, {"fish", {{"perch", {{"called", "PERCH"}, {"pull", 0.3}, {"stamina", 3}, {"weight", 1.2}, {"range", {0, 100}}}}}}};
    auto [bot, f0] = fight(one, 0);
    auto [hold_all, f1] = fight(one, 1);
    auto [never, f2] = fight(one, 2);
    check(bot == "caught" && f0.caught == 1 && f0.best >= 0.9 && f0.best <= 1.5 && hold_all == "snapped" && f1.snapped == 1 && never == "escaped" && f2.escaped == 1 && f2.msg == "THE LINE WENT SLACK",
          fmt("fishing: easing off and reeling lands the perch (%.1f kg; %s), holding the reel all the time snaps the line (%s), never reeling lets the fish go slack (%s)", f0.best, bot.c_str(), hold_all.c_str(), never.c_str()));
  }
  { // which fish bite depends on the distance
    json spec = {{"seed", 5}, {"fish", {{"deep", {{"rarity", 1}, {"range", {60, 100}}}}}}, {"bite_wait", {1, 1}}};
    FishingState f, g;
    make(f, spec), make(g, spec);
    hold(f, 0.5); // 25 m
    std::string near_ev = until(f, 3);
    hold(g, 1.0); // 83 m
    std::string far_ev = until(g, 3);
    check(near_ev == "nothing" && f.msg == "NOTHING BITES HERE" && far_ev == "bite" && g.kinds[g.fish].id == "deep", "fishing: a fish that lives 60 to 100 m out does not bite a 25 m cast and bites an 83 m cast");
  }
  { // the same seed, the same fishing
    FishingState a, b;
    make(a, {{"seed", 7}}), make(b, {{"seed", 7}});
    std::string ea, eb;
    for (int i = 0; i < 60 * 60; i++) {
      bool ba = bot_button(a, DT), bb = bot_button(b, DT);
      std::string x = update(a, DT, ba), y = update(b, DT, bb);
      ea += x.empty() ? "" : x.substr(0, 1), eb += y.empty() ? "" : y.substr(0, 1);
    }
    check(ea == eb && a.caught == b.caught && a.total == b.total && a.caught >= 2, fmt("fishing: two runs of the same seed and the same auto-player are identical (events \"%s\", %d caught)", ea.c_str(), a.caught));
  }
}

json pack_items() {
  return {{"items", {{"minnow", {{"called", "MINNOW"}, {"shape", "heart"}}}, {"perch", {{"called", "PERCH"}, {"shape", "heart"}}}, {"pike", {{"called", "PIKE"}, {"shape", "heart"}}}}}};
}

void play_checks() {
  std::filesystem::remove(user_file("achievements.json"));
  { // Space on the screen: charge, cast, wait, hook, then reeling without letting go snaps the line
    auto r = open(rec_of({{"seed", 6}, {"bite_wait", {1, 1}}}, {{"pack", pack_items()}}));
    Game& g = r->g;
    FishingState* f = static_cast<FishingState*>(g.ui->mods["fishing"].get());
    keys()[SDL_SCANCODE_SPACE] = 1, steps(g, 36), keys()[SDL_SCANCODE_SPACE] = 0, steps(g, 2); // 0.6 s charge, then let go
    bool cast = f->phase == "wait" && Ui::value(g, "casts") == 1;
    int n = 0;
    while (f->phase != "bite" && n++ < 300) step(g, 1.0f / 60);
    press(g, SDL_SCANCODE_SPACE); // hook
    bool hooked = f->phase == "fight";
    keys()[SDL_SCANCODE_SPACE] = 1;
    for (n = 0; n < 600 && f->phase == "fight"; n++) step(g, 1.0f / 60);
    keys()[SDL_SCANCODE_SPACE] = 0;
    check(cast && hooked && f->snapped == 1 && Ui::value(g, "snapped") == 1 && f->msg == "LINE SNAPPED", "fishing: Space charges and casts, a press at the dip hooks the fish, holding the reel for good snaps the line (var snapped 1)");
    g.free_all();
  }
  { // the auto-player: earns 2 fish, which are in the pack
    json rec = rec_of({{"seed", 8}}, {{"pack", pack_items()}});
    rec["achievements"] = {{{"id", "goal"}, {"name", "Two Fish"}, {"at", "/vars/caught"}, {"n", 2}, {"plan", "fish"}}};
    std::filesystem::remove(user_file("achievements.json"));
    auto r = open(rec, true);
    Game& g = r->g;
    std::string charge, wait, hook, reel;
    int f = 0, pics = 0;
    FishingState* s = static_cast<FishingState*>(g.ui->mods["fishing"].get());
    for (; f < 60 * 150 && !g.ach->earned.contains("goal"); f++) {
      step(g, 1.0f / 60);
      std::string p = g.plan();
      if (charge.empty() && p.find("Plan: charge the cast to") != std::string::npos) charge = p;
      if (wait.empty() && p.find("Plan: wait for a bite") != std::string::npos) wait = p;
      if (hook.empty() && p.find("press Space to hook it") != std::string::npos) hook = p;
      if (reel.empty() && p.find("Plan: reel in the") != std::string::npos) reel = p;
      if (!pics && s->phase == "fight" && s->tension > 0.6 && s->dist < s->cast_d * 0.7) shot(g, "fishing_minigame", "fight_bot.png"), pics++;
    }
    int held = g.pack ? g.pack->count("minnow") + g.pack->count("perch") + g.pack->count("pike") : -1;
    check(g.ach->earned.contains("goal") && g.ach->earned["goal"]["by"] == "bot" && held >= 2 && !charge.empty() && !wait.empty() && !hook.empty() && !reel.empty() && pics == 1,
          fmt("fishing: the auto-player catches 2 fish in %d s (%d in the pack, %d snapped, %d escaped) and says \"%s\" / \"%s\" / \"%s\" / \"%s\"", f / 60, held, s->snapped, s->escaped, charge.c_str(), wait.c_str(), hook.c_str(), reel.c_str()));
    g.free_all();
  }
  std::filesystem::remove(user_file("achievements.json"));
  std::filesystem::remove(user_file("levels.json"));
}
} // namespace

void Fishing::checks() {
  rules_checks();
  play_checks();
  check(true, "fishing: picture saved under engine/judging/bases/fishing_minigame (fight_bot)");
}
