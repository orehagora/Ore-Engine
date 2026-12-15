// --sim checks for loot_rarity_generator (loot.h), time injected, plus --sim loot_pic <out.png>.
#include "loot.h"
#include "achievements.h"
#include "charbuild.h"
#include "combat.h"
#include "game.h"
#include "pack.h"
#include "ui_kit.h"
#include <stb_image_write.h>
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
void sim_achievements(Game& g, json& earned, const double& t);
void tv_frame(Game& g, const Target& target, std::vector<uint8_t>& px); // sim_box.cpp

// a walking sim fixed level (a 40 m floor) with "combat", a starter character and "loot" (`own` over the defaults)
static json demo(const json& tmpl, const json& own, const json& place = json::array()) {
  return {{"title", "LOOT CHECK"}, {"prompt", "loot check"}, {"genre", "Walking sim"}, {"mover", tmpl["mover"]}, {"cam", tmpl["cam"]}, {"start", {0, 0.1, 0}}, {"goal", {0, 0, 18}},
          {"items", {{{"p", {0, -0.25, 0}}, {"s", {40, 0.5, 40}}, {"c", "#556655"}}}}, {"combat", {{"health", 20}, {"hit", {{"damage", 5}, {"reach", 2.2}, {"every", 0.45}}}, {"place", place}}},
          {"character", {{"kit", "starter"}, {"class", "fighter"}}}, {"loot", own}};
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

static const json SURE = {{"tables", {{"any", {{"chance", 1}, {"level", {1, 1}}}}}}}; // every creature drops one item

void loot_checks(const json& tmpl) {
  GodotRng rng(23);
  { // no "loot": nothing changes
    Game g;
    json rec = demo(tmpl, json::object(), json::array({{{"kind", "boar"}, {"at", {0, 0.1, -1.6}}}}));
    rec.erase("loot");
    play(g, rng, rec, false);
    MobP b = g.arena->mobs.live[0];
    g.arena->mobs.hurt(b, 99, g.player.position);
    bool own = !g.arena->drops.empty();
    for (auto& d : g.arena->drops) own = own && d.item.find('#') == std::string::npos;
    check(!g.loot && !g.pack && own, fmt("loot: a record without \"loot\" has none, no pack is made, a boar drops only its own (%zu drops)", g.arena->drops.size()));
    g.free_all();
  }
  { // one seed, the same loot; another seed, other loot; rarity, affixes and level bands from data
    auto rolls = [&](int seed, int level, int n) {
      Game g;
      json own = {{"seed", seed}, {"tables", {{"any", {{"chance", 1}, {"level", {level, level}}}}}}};
      play(g, rng, demo(tmpl, own), false);
      json out = json::array();
      for (int i = 0; i < n; i++)
        for (auto& [id, k] : g.loot->roll(g, "boar")) out.push_back(g.loot->kept[id]);
      g.free_all();
      return out;
    };
    json a = rolls(4, 1, 30), b = rolls(4, 1, 30), c = rolls(5, 1, 30), hi = rolls(4, 6, 300);
    bool low_band = true, aff_ok = true;
    for (auto& e : a) low_band = low_band && !std::set<std::string>{"rare", "legendary"}.count(e["loot"]["rarity"]) && !std::set<std::string>{"hatchet", "plate"}.count(e["loot"]["base"]);
    std::map<std::string, int> seen;
    std::map<std::string, size_t> want = {{"common", 0}, {"magic", 1}, {"rare", 2}, {"legendary", 3}};
    for (auto& e : hi) seen[e["loot"]["rarity"]]++, aff_ok = aff_ok && e["loot"]["affixes"].size() == want[e["loot"]["rarity"]];
    double d1 = 0, d6 = 0;
    for (auto& e : a) if (e["loot"]["base"] == "blade" && e["loot"]["rarity"] == "common") d1 = e["gear"]["feeds"]["damage"];
    for (auto& e : hi) if (e["loot"]["base"] == "blade" && e["loot"]["rarity"] == "common") d6 = e["gear"]["feeds"]["damage"];
    check(a == b && a != c && a.size() == 30, fmt("loot: seed 4 rolls the same 30 items twice (first %s), seed 5 others (first %s)", a[0]["called"].dump().c_str(), c[0]["called"].dump().c_str()));
    check(low_band && aff_ok && seen.size() == 4 && seen["common"] > seen["magic"] && seen["magic"] > seen["rare"] && seen["rare"] > seen["legendary"] && fabs(d1 - 0.2) < 1e-9 && fabs(d6 - 0.3) < 1e-9,
          fmt("loot: level 1 rolls no rare, legendary, hatchet or plate (their bands); 300 at level 6: common %d > magic %d > rare %d > legendary %d, each with its rarity's affix count; a common blade's damage %.2f at level 1, %.2f at 6",
              seen["common"], seen["magic"], seen["rare"], seen["legendary"], d1, d6));
  }
  { // a creature's death leaves its own drops and its table's roll on the floor, tinted; walked over, into the pack and worn
    Game g;
    play(g, rng, demo(tmpl, {{"tables", {{"any", {{"chance", 1}, {"bases", {"blade"}}}}}}}, json::array({{{"kind", "boar"}, {"at", {0, 0.1, -1.6}}}})), false);
    MobP z = g.arena->mobs.live[0];
    double dmg0 = g.arena->life.fx.mul("damage");
    g.arena->mobs.hurt(z, 99, g.player.position);
    std::string id, own;
    for (auto& d : g.arena->drops) (d.item.find('#') != std::string::npos ? id : own) = d.item;
    glm::vec4 tint = id.empty() ? glm::vec4(0) : g.loot->tint(g, id);
    std::string colour = id.empty() ? "" : g.pack->items[id]["colours"]["a"].get<std::string>();
    for (int f = 0; f < 120 && !g.arena->drops.empty(); f++) g.player.position = g.arena->drops[0].at - glm::vec3(0, 0.5f, 0), step(g, 1.0f / 60);
    bool in = !id.empty() && g.pack->count(id) == 1 && g.pack->items[id].contains("gear");
    g.cb->equip(g, id);
    double dmg1 = g.arena->life.fx.mul("damage"), feed = g.pack->items[id]["gear"]["feeds"].value("damage", 0.0);
    check(!own.empty() && in && glm::length(glm::vec3(tint) - hex_colour(colour)) < 1e-4f && fabs(dmg1 - dmg0 - feed) < 1e-9 && feed > 0,
          fmt("loot: a boar leaves its own %s and a rolled %s (\"%s\", tinted %s); walked over it is in the pack; worn its damage %.2f joins the stat table (x%.2f -> x%.2f)",
              own.c_str(), id.c_str(), g.pack->called(id).c_str(), colour.c_str(), feed, dmg0, dmg1));
    json saved = g.save();
    std::string next = g.loot->roll_item(g, 2, json::object());
    Game h;
    play(h, rng, demo(tmpl, SURE), false);
    h.load(saved);
    std::string again = h.loot->roll_item(h, 2, json::object());
    check(h.pack->count(id) == 1 && h.pack->called(id) == g.pack->called(id) && next == again && h.loot->kept[again] == g.loot->kept[next],
          fmt("loot: a live rebuild keeps the rolled item (%s) and the roll after it (%s both times)", h.pack->called(id).c_str(), again.c_str()));
    h.free_all(), g.free_all();
  }
  { // a chest (a pack pickup with "loot") and the ui action "loot <table>" roll straight into the pack, with money
    Game g;
    json rec = demo(tmpl, {{"tables", {{"chest", {{"chance", 1}, {"rolls", 2}, {"level", {3, 3}}, {"money", {5, 5}}}}}}});
    rec["pack"] = {{"pickups", {{"treasure chest", {{"loot", "chest"}}}}}};
    play(g, rng, rec, false);
    g.pack->picked(g, "treasure chest");
    int items = 0;
    for (auto& s : g.pack->slots) items += !s.empty();
    int money = g.pack->money;
    Ui::act(g, "loot chest");
    int after = 0;
    for (auto& s : g.pack->slots) after += !s.empty();
    check(items == 2 && money == 5 && after == 4 && g.pack->money == 10, fmt("loot: a chest gives its table's 2 items and 5 G into the pack; the ui action \"loot chest\" 2 more (%d items, %d G)", after, g.pack->money));
    g.free_all();
  }
  { // the auto-player: hunts creatures for a rare drop, picks up what falls, wears the best, and earns "Rare Find"
    Game g;
    json place = json::array();
    for (auto [x, z] : std::initializer_list<std::pair<int, int>>{{-24, -24}, {0, -34}, {24, -24}, {-24, 24}, {0, 34}, {24, 24}}) place.push_back({{"kind", "zombie"}, {"at", {x, 0.1, z}}}); // apart: hunted one by one
    json rec = demo(tmpl, {{"seed", 3}, {"tables", {{"any", {{"chance", 1}, {"rolls", 2}, {"level", {2, 3}}, {"weights", {{"rare", 40}}}}}}}}, place);
    rec["items"][0]["s"] = {80, 0.5, 80}; // room to be far apart
    json all = Ach::list(rec);
    bool listed = false;
    for (auto& e : all) listed = listed || e.value("at", "") == "/ev/loot/rare";
    rec["achievements"] = {{{"id", "rare_find"}, {"name", "Rare Find"}, {"at", "/ev/loot/rare"}, {"n", 1}, {"plan", "fight creatures and pick up what they drop until a rare item turns up"}}};
    play(g, rng, rec, true);
    json earned = json::array();
    double now = 0;
    sim_achievements(g, earned, now);
    std::set<std::string> lines;
    std::string line;
    for (int f = 0; f < 60 * 150 && earned.empty(); f++) {
      step(g, 1.0f / 60), now = f / 60.0;
      if (!g.loot->doing.empty()) lines.insert(g.loot->doing.substr(0, 8));
      if (line.empty() && g.loot->doing.rfind("hunt", 0) == 0) line = g.plan();
    }
    std::string hand = g.cb->gear.count("hand") ? g.pack->called(g.cb->gear["hand"]) : "";
    bool best = true;
    for (auto& [id, e] : g.loot->kept.items())
      if (g.pack->count(id) && e["gear"]["slot"] == "hand") best = best && g.loot->score(g, id) <= g.loot->score(g, g.cb->gear["hand"]);
    std::string said;
    for (auto& s : lines) said += s + "; ";
    check(listed && earned.size() == 1 && lines.count("hunt the") && lines.count("pick up ") && !hand.empty() && best && line.find("hunt the") != std::string::npos,
          fmt("loot: the game's list gains Rare Find; the auto-player hunts, picks up and earns it at %.0f s, wearing its best (%s); its lines: %s; its plan: %s", now, hand.c_str(), said.c_str(), line.c_str()));
    g.free_all();
  }
}

int loot_pic(const json& tmpl, const std::string& out) {
  GodotRng rng(5);
  Game g;
  play(g, rng, demo(tmpl, {{"seed", 9}, {"tables", {{"any", {{"chance", 1}, {"level", {6, 6}}, {"weights", {{"common", 1}, {"magic", 1}, {"rare", 1}, {"legendary", 1}}}}}}}}), false);
  g.yaw = 0, g.pitch = -0.35f;
  std::set<std::string> shown;
  for (int i = 0; i < 40 && shown.size() < 4; i++) // one of each rarity on the floor in a row, and in the bag
    for (auto& [id, n] : g.loot->roll(g, "boar"))
      if (shown.insert(g.loot->kept[id]["loot"]["rarity"]).second)
        g.arena->drops.push_back({id, 1, {-1.5f + (float)shown.size() - 1, 0.3f, -2.6f}}), g.pack->add(id, 1);
  run(g, 0.5);
  Target t = target_create(276, 191);
  std::vector<uint8_t> px(276 * 191 * 4);
  auto shoot = [&](const std::string& path) {
    tv_frame(g, t, px);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    stbi_flip_vertically_on_write(1);
    stbi_write_png(path.c_str(), 276, 191, 4, px.data(), 276 * 4);
  };
  shoot(out);
  g.pack->open_bag(g);
  step(g, 1.0f / 60);
  shoot(out.substr(0, out.size() - 4) + "_bag.png");
  for (auto& s : g.pack->slots) if (!s.empty()) printf("%s: %s\n", s.item.c_str(), g.pack->called(s.item).c_str());
  g.free_all();
  return 0;
}
