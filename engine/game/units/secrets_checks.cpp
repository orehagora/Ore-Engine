#include "secrets.h"
#include "../game.h"
#include "../economy.h"
#include "../ui_kit.h"

using nlohmann::json;

void check(bool ok, const std::string& what);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);

void secrets_checks(json walk, json block) {
  GodotRng rng(7);
  walk.erase("world");
  walk["items"] = {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}};
  walk["start"] = {0, 0.1, 0};
  walk["goal"] = {0, 0, -14};
  walk["secrets"] = {"alcove", "loft", "alcove", "", 42};
  walk.erase("economy");
  walk["mechanic_overlays"] = {{{"id", "economy"}, {"patch", {{"economy", {{"resources", {{"money", {{"start", 17}}}}}}}}}}};
  walk["ui"] = {{"hud", {{{"kind", "label"}, {"text", "SECRETS {secrets_found}/{secrets_total}"}}}}};
  walk["triggers"] = {{{"id", "find_loft"}, {"when", {{"enter", {0, 0, -4}}}}, {"do", {{{"set", "loft"}}}}}};
  walk["level_tally"] = {{"per_sec", 0}, {"per_kill", 0}, {"per_secret", 20}};
  Game g;
  quiet(g, rng);
  g.ready();
  g.ai = false;
  g.load_record(Game::prepare(walk));
  for (int i = 0; i < 240 && g.state == "loading"; ++i) step(g, 1.0f / 60);
  g.menu_choose(0);
  check(g.econ && Econ::get(g, "money") == 17 && !g.rec.contains("mechanic_overlays"),
        "mechanic overlays: the neutral economy preset enters play with its tuned starting money");
  check(Ui::value(g, "secrets_found") == 0 && Ui::value(g, "secrets_total") == 2,
        "secrets: the HUD has two distinct configured discoveries");
  g.player.position = {0, 0.1f, -4};
  for (int i = 0; i < 3; ++i) step(g, 1.0f / 60);
  check(g.state == "play" && Ui::value(g, "secrets_found") == 1,
        "secrets: the fixed level's regular trigger updates the HUD count");
  g.happened("win", "");
  check(Ui::value(g, "score") == 20, "secrets: the level tally uses the same discovery count");
  const auto saved = g.save();
  g.load_record(Game::prepare(walk));
  check(Secrets::count(g).found == 0, "secrets: a new level starts with a clear count");
  g.load(saved);
  check(Secrets::count(g).found == 1, "secrets: restoring gameplay state restores the counter");
  walk.erase("secrets");
  walk["mechanic_overlays"][0]["enabled"] = false;
  g.load_record(Game::prepare(walk));
  check(!g.econ, "mechanic overlays: disabling the economy removes its runtime state on reload");
  check(Ui::value(g, "secrets_found") == 0 && Ui::value(g, "secrets_total") == 0,
        "secrets: removing the record key switches the counter off");

  walk.erase("triggers");
  walk.erase("level_tally");
  walk["secrets"] = {"alcove"};
  walk["ui"]["screen"] = true;
  walk["ui"]["end"] = {"secrets_found", "secrets_total"};
  g.load_record(Game::prepare(walk));
  int events = 0;
  g.happened = [&](const std::string& e, const std::string& id) { if (e == "secret" && id == "alcove") ++events; };
  Ui::act(g, "discover_secret unknown");
  Ui::act(g, "discover_secret alcove");
  Ui::act(g, "discover_secret alcove");
  Ui::game_over(g, "RESULTS");
  check(events == 1 && !g.flag("unknown") && g.ui->panels.back().text == "SECRETS_FOUND: 1\nSECRETS_TOTAL: 1",
        "secrets: a screen action marks a configured discovery once and results read the count");
  g.set_flag("unrelated");
  Ui::restart(g);
  check(!g.flag("alcove") && g.flag("unrelated"), "secrets: playing again clears the configured flags");

  block["secrets"] = {"buried"};
  g.load_record(Game::prepare(block));
  g.set_flag("buried");
  check(g.box && Ui::value(g, "secrets_found") == 1, "secrets: the block world reads the same shared flags");
  g.free_all();
}
