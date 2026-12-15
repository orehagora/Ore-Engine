// --sim checks for base data_effect_interpreter (abilities.cpp), on worlds and records made here. Time is stepped,
// never waited for.
#include "abilities.h"
#include "game.h"
#include "triggers.h"
#include "ui_kit.h"
using nlohmann::json;

void check(bool ok, const std::string& what); // sim.cpp
std::string fmt(const char* f, ...);
void quiet(Game& g, GodotRng& rng);
void step(Game& g, float dt);
json record(const std::string& prompt);

static bool has(const std::vector<std::string>& log, const std::string& line) { return std::find(log.begin(), log.end(), line) != log.end(); }
static std::string tail(const std::vector<std::string>& log, size_t n) {
  std::string s;
  for (size_t i = log.size() > n ? log.size() - n : 0; i < log.size(); i++) s += (s.empty() ? "" : " | ") + log[i];
  return s;
}
static double hp(const AbWorld& w, const char* id) { return w.units[w.find(id)].v("hp"); }

// a small duel: the hero and a thorny slime (thorns: a hit back for 1), with turn-mode venom
static json duel() {
  return json::parse(R"({
    "seed": 7,
    "kinds": {"venom": {"hp": -1, "every": 1, "secs": 3, "stack": "add", "max_stacks": 5, "harm": true}},
    "units": {
      "hero": {"side": 0, "vals": {"hp": 30, "strength": 2, "energy": 3}, "piles": {"draw": ["c1", "c2", "c3"], "hand": []}},
      "slime": {"side": 1, "vals": {"hp": 20}, "hooks": [{"on": "hit", "do": [{"damage": 1, "to": "source"}]}]}
    },
    "defs": {
      "strike": {"name": "Strike", "cost": {"energy": 1}, "do": [{"damage": "6 + strength"}]},
      "tap": {"name": "Tap", "do": [{"damage": 1}]},
      "dart": {"name": "Dart", "do": [{"apply": "venom", "stacks": 2}]},
      "guard": {"name": "Guard", "do": [{"shield": 5}]},
      "spit": {"name": "Spit", "do": [{"damage": 4}]},
      "mend": {"name": "Mend", "do": [{"heal": "tgt.missing_hp / 2", "to": "self"}]},
      "flurry": {"name": "Flurry", "do": [{"repeat": 4, "do": [{"damage": 2}]}]},
      "gamble": {"name": "Gamble", "do": [{"choose": [[{"damage": 1}], [{"damage": 9}]]}]},
      "finisher": {"name": "Finisher", "do": [{"if": "tgt.hp <= 10", "then": [{"damage": 10}], "else": [{"damage": 2}]}]}
    }
  })");
}

static void interpreter_checks() {
  AbWorld w;
  Abl::load(w, duel());
  int hero = w.find("hero"), slime = w.find("slime");
  // a two-sided exchange of abilities, all from data
  Abl::use(w, hero, "strike", slime), Abl::resolve(w);       // 8 to the slime, thorns 1 back
  Abl::use(w, slime, "guard", -1), Abl::resolve(w);           // shield 5
  Abl::use(w, hero, "strike", slime), Abl::resolve(w);       // 5 soaked, 3 through, thorns 1 back
  Abl::use(w, slime, "spit", hero), Abl::resolve(w);          // 4 to the hero
  Abl::use(w, hero, "dart", slime), Abl::resolve(w);         // venom x2
  Abl::turn_start(w, slime);                                  // venom ticks 2
  bool ex = hp(w, "slime") == 7 && hp(w, "hero") == 24 && w.units[slime].v("shield") == 0 && w.units[hero].v("energy") == 1 &&
            has(w.log, "damage hero>slime 8 (shield 5)") && has(w.log, "damage slime>hero 1") && Abl::stacks(w.units[slime], "venom") == 2;
  check(ex, fmt("effects: a two-sided exchange by data (strike, guard, strike into shield, spit, dart, a turn of venom): slime %g hero %g energy %g; %s", hp(w, "slime"), hp(w, "hero"),
                w.units[hero].v("energy"), tail(w.log, 6).c_str()));
  // the cost: energy 1 left, two more strikes, the second refused
  bool one = Abl::use(w, hero, "strike", slime), two = Abl::use(w, hero, "strike", slime);
  Abl::resolve(w);
  check(one && !two && w.units[slime].dead && has(w.log, "defeated slime"), "effects: an ability's cost is paid from a named value (no energy: refused); 8 damage defeats the slime");

  // order: hit 2 x4 into 5 health: three hits, the death, the fourth fizzles
  {
    AbWorld o;
    json d = duel();
    d["units"]["slime"]["vals"]["hp"] = 5, d["units"]["slime"]["hooks"] = json::array();
    Abl::load(o, d);
    Abl::use(o, 0, "flurry", 1), Abl::resolve(o);
    int hits = 0;
    for (auto& l : o.log) hits += l.rfind("damage hero>slime", 0) == 0;
    check(hits == 3 && o.log.back() == "defeated slime", "effects: \"repeat 4: damage 2\" into 5 health runs 3 hits, the death after the third, nothing aimed at it after: " + tail(o.log, 4));
  }
  // triggers fire queued, right after what set them off; a ping-pong of thorns stops at the depth cap
  {
    AbWorld t;
    json d = duel();
    d["units"]["hero"]["hooks"] = json::parse(R"([{"on": "played", "do": [{"shield": 1}]}, {"on": "hit", "do": [{"damage": 1, "to": "source"}]}])");
    d["units"]["hero"]["vals"]["hp"] = 1000, d["units"]["slime"]["vals"]["hp"] = 1000, d["units"]["hero"]["vals"]["energy"] = 0;
    Abl::load(t, d);
    for (int i = 0; i < 3; i++) Abl::use(t, 0, "tap", 1);
    t.units[0].hooks.erase(1); // the ping-pong part comes below
    std::vector<std::string> keep = t.log;
    Abl::resolve(t);
    std::vector<std::string> order;
    for (auto& l : t.log)
      if (l.rfind("damage hero>slime", 0) == 0) order.push_back("hit");
      else if (l.rfind("shield hero", 0) == 0) order.push_back("shield");
    bool after = order == std::vector<std::string>{"hit", "shield", "hit", "shield", "hit", "shield"};
    t.units[0].hooks = d["units"]["hero"]["hooks"], t.log.clear();
    Abl::use(t, 0, "tap", 1);
    int ran = Abl::resolve(t);
    check(after && has(t.log, "depth cap hit") && ran < 40, fmt("effects: \"when played: shield 1\" x3 runs each right after its card; two thorny units hitting back stop at depth 16 (%d steps)", ran));
  }
  // targets: enemies, random (seeded), adjacent, row
  {
    AbWorld g;
    json d = json::parse(R"({"seed": 3, "units": [{"id": "me", "side": 0, "vals": {"hp": 9}}, {"id": "a", "side": 1, "vals": {"hp": 9, "row": 0}},
       {"id": "b", "side": 1, "vals": {"hp": 9, "row": 0}}, {"id": "c", "side": 1, "vals": {"hp": 9, "row": 1}}, {"id": "d", "side": 1, "vals": {"hp": 9, "row": 1}}]})"); // a list keeps the line's order
    Abl::load(g, d);
    auto ids = [&](std::vector<int> v) { std::string s; for (int i : v) s += g.units[i].id; return s; };
    std::string all = ids(Abl::targets(g, "enemies", 0, 2, -1)), adj = ids(Abl::targets(g, "adjacent", 0, 2, -1)), row = ids(Abl::targets(g, "row", 0, 3, -1)), self = ids(Abl::targets(g, "self", 0, 2, -1));
    std::string r1, r2;
    for (int i = 0; i < 6; i++) r1 += ids(Abl::targets(g, "random", 0, -1, -1));
    Abl::load(g, d);
    for (int i = 0; i < 6; i++) r2 += ids(Abl::targets(g, "random", 0, -1, -1));
    d["seed"] = 4, Abl::load(g, d);
    std::string r3;
    for (int i = 0; i < 6; i++) r3 += ids(Abl::targets(g, "random", 0, -1, -1));
    check(all == "abcd" && adj == "abc" && row == "cd" && self == "me" && r1 == r2 && r1 != r3,
          "effects: targets all enemies " + all + ", adjacent to b " + adj + ", c's row " + row + ", self; random is seeded (" + r1 + " again " + r2 + ", seed 4 " + r3 + ")");
  }
  // formulas, verbs and the generated text
  {
    AbWorld v;
    json d = duel();
    d["units"]["hero"]["vals"]["mult"] = 2;
    d["templates"] = {{"imp", {{"vals", {{"hp", 3}}}}}};
    Abl::load(v, d);
    v.units[0].vals["hp"] = 10; // 20 missing
    Abl::use(v, 0, "mend", -1), Abl::resolve(v);
    double healed = hp(v, "hero");
    Abl::use(v, 0, json::parse(R"([{"heal": 99}, {"change": "mult", "n": 3, "op": "mul"}, {"change": "mult", "n": "src.#hand + 1"}, {"draw": 2}, {"discard": 1},
        {"move_card": "c1", "from": "draw", "into": "spent"}, {"summon": "imp"}, {"apply": "venom", "stacks": "1 + 1", "to": "slime"}, {"remove": "venom", "to": "slime"},
        {"if": "src.#hand == 1 and src.mult > 6", "then": [{"change": "flag", "op": "set", "n": 1}], "else": [{"change": "flag", "op": "set", "n": -1}]}])"), -1);
    Abl::resolve(v);
    AbUnit& h = v.units[0];
    bool piles = h.piles["hand"].size() == 1 && h.piles["discard"].size() == 1 && h.piles["draw"].empty() && h.piles["spent"] == std::vector<std::string>{"c1"}; // the back is the top: c3, c2 drawn, c2 discarded
    bool ok = healed == 20 && h.v("hp") == 30 && h.v("mult") == 7 && piles && v.find("imp#2") == 2 && v.units[2].side == 0 && Abl::stacks(v.units[1], "venom") == 0 &&
              has(v.log, "apply venom slime 2") && h.v("flag") == 1;
    check(ok, fmt("effects: heal (missing/2 = %g, then capped at max 30), mult x3 then + cards in hand + 1 = %g, draw 2 / discard 1 / a named card moved, summon, apply 2 + remove, if/else read live (flag %g)",
                  healed, h.v("mult"), h.v("flag")));
    std::string s = Abl::describe(v, "strike"), f = Abl::describe(v, "flurry"), m = Abl::describe(v, "finisher"), c = Abl::describe(v, "gamble"), md = Abl::describe(v, "mend");
    check(s == "Deal (6 + strength) damage." && f == "4 times: deal 2 damage." && m == "If target's hp <= 10: deal 10 damage; otherwise deal 2 damage." &&
              c == "Choose one: deal 1 damage or deal 9 damage." && md == "Heal (target's missing hp / 2).",
          "effects: text made from the data: \"" + s + "\" \"" + f + "\" \"" + m + "\" \"" + c + "\" \"" + md + "\"");
    // statuses read through the status store: strength (damage +50%) and guard (taken -30%) from game/effects.json
    AbWorld z;
    Abl::load(z, duel());
    z.units[0].fx.apply("strength"), z.units[1].fx.apply("guard"), z.units[1].hooks = json::array();
    Abl::use(z, 0, "tap", 1), Abl::use(z, 0, json::array({json{{"damage", 10}}}), 1), Abl::resolve(z);
    check(hp(z, "slime") == 20 - 1 - 10, fmt("effects: damage goes through the status store's multipliers (strength x guard, floored): slime %g; %s", hp(z, "slime"), tail(z.log, 2).c_str()));
  }
  // real time: the same statuses tick by seconds
  {
    AbWorld r;
    Abl::load(r, duel());
    r.units[1].fx.apply("poison"); // game/effects.json: 1 every 1.25 s
    for (int i = 0; i < 310; i++) Abl::tick(r, 1.0 / 60);
    check(hp(r, "slime") == 16, fmt("effects: real time, poison ticks 4 in 5 s of 60 Hz steps (slime %g)", hp(r, "slime")));
  }
  // the auto-player picks the better of two effects by simulating both, never changing the real world
  {
    AbWorld b;
    Abl::load(b, duel());
    std::string why1, why2;
    int pick1 = Abl::best(b, 0, {"strike", "mend"}, 1, &why1);
    b.units[0].vals["hp"] = 5, b.units[1].vals["shield"] = 40; // the hero low, the strike soaked: mending is worth more now
    int pick2 = Abl::best(b, 0, {"strike", "mend"}, 1, &why2);
    bool untouched = hp(b, "slime") == 20 && hp(b, "hero") == 5 && b.units[0].v("energy") == 3 && b.log.empty();
    Abl::use(b, 0, "gamble", 1), Abl::resolve(b);
    check(pick1 == 0 && pick2 == 1 && untouched && hp(b, "slime") == 20 && b.units[1].v("shield") == 31,
          "effects: the auto-player simulates both and keeps the better (" + why1 + "; low and the foe shielded: " + why2 + "), the real world untouched; \"choose one\" takes the 9");
  }
}

// one registration: a verb added once is reached by steps, Ui actions and trigger actions
static void one_table_checks() {
  Abl::verb("double_shield", [](AbWorld& w, const AbWorld::Job& j, const std::vector<int>& t) {
    for (int i : t) w.units[i].vals["shield"] = std::max(1.0, w.units[i].v("shield") * 2);
  });
  GodotRng rng(5);
  Game g;
  quiet(g, rng);
  g.ready();
  json rec = {{"title", "FX CHECK"}, {"prompt", "fx check"}, {"genre", "Walking sim"}, {"start", {0, 0.1, 0}}, {"mover", record("endless walking simulator through meadows, forests and ruins")["mover"]},
              {"abilities", duel()}};
  g.load_record(Game::prepare(rec));
  AbWorld* w = Abl::of(g);
  std::vector<std::string> heard;
  g.happened.add("fx_check", [&](const std::string& e, const std::string& x) { heard.push_back(e + "/" + x); });
  Ui::act(g, "double_shield 1 hero");
  Ui::act(g, "damage 5 slime");
  Ui::act(g, "ability strike slime");
  TrigState ts;
  ts.runs = json::array({json::object()});
  Trig::act(g, ts, 0, {{"double_shield", 1}, {"to", "hero"}});
  Trig::act(g, ts, 0, {{"heal", 3}, {"to", "slime"}});
  Trig::act(g, ts, 0, {{"ability", "spit"}, {"by", "slime"}, {"to", "hero"}});
  double sh = w ? w->units[0].v("shield") : -1;
  // hero shield 0 -> 1; damage 5: slime 15, thorns 1 into the shield; strike 8: slime 7, thorns 1: hero 29; shield 1 again;
  // heal 3: slime 10; spit 4: 1 into the shield, 3 through: hero 26
  check(w && sh == 0 && hp(*w, "slime") == 10 && hp(*w, "hero") == 26 && std::count(heard.begin(), heard.end(), "ability/strike") == 1 && std::count(heard.begin(), heard.end(), "ability/spit") == 1,
        fmt("effects: one registration: a new verb and the built-ins run from Ui actions and trigger actions alike (slime %g, hero %g, shield %g, %zu events)", w ? hp(*w, "slime") : -1, w ? hp(*w, "hero") : -1, sh, heard.size()));
  Game old;
  quiet(old, rng);
  old.ready();
  json r2 = rec;
  r2.erase("abilities");
  old.load_record(Game::prepare(r2));
  check(!old.abil && Abl::plan(old).empty() && !Abl::trig_act(old, {{"damage", 1}}), "effects: off without \"abilities\" in the record (no state, trigger actions not taken)");
  g.free_all(), old.free_all();
}

// the auto-player in live play: a screen of two buttons; it presses the one whose simulated outcome is better
static void bot_checks() {
  GodotRng rng(9);
  Game g;
  quiet(g, rng);
  g.ready();
  g.ai = true;
  json ab = duel();
  ab["units"]["slime"]["hooks"] = json::array(), ab["units"]["hero"]["vals"]["energy"] = 99;
  json rec = {{"title", "FX DUEL"}, {"prompt", "fx duel"}, {"genre", "Walking sim"}, {"start", {0, 0.1, 0}}, {"mover", record("endless walking simulator through meadows, forests and ruins")["mover"]},
              {"abilities", ab},
              {"ui", {{"screen", true}, {"bg", "#1c2430"}, {"hud", {{{"kind", "bar"}, {"value", "slime.hp"}, {"max", 20}, {"label", "SLIME"}, {"at", {4, 4}}}}},
                      {"menu", {{"items", {{{"text", "TAP"}, {"do", "ability tap slime"}}, {{"text", "STRIKE"}, {"do", "ability strike slime"}}}}}}}}};
  g.load_record(Game::prepare(rec));
  std::vector<std::string> heard;
  g.happened.add("fx_bot", [&](const std::string& e, const std::string& x) { heard.push_back(e + "/" + x); });
  for (int f = 0; f < 600 && g.state != "play"; f++) step(g, 1.0f / 60);
  std::string plan;
  for (int f = 0; f < 60 * 4 && g.abil && !g.abil->w.units[1].dead; f++) {
    step(g, 1.0f / 60);
    if (plan.empty() && !g.abil->scores.empty()) plan = g.plan();
  }
  int strikes = (int)std::count(heard.begin(), heard.end(), "ability/strike"), taps = (int)std::count(heard.begin(), heard.end(), "ability/tap");
  bool won = g.abil && g.abil->w.units[1].dead && std::count(heard.begin(), heard.end(), "defeated/slime") == 1;
  check(won && strikes == 3 && taps == 0 && plan.find("Effects simulated: ability strike slime 8") != std::string::npos && Ui::value(g, "slime.hp") == 0,
        fmt("effects: the auto-player presses STRIKE over TAP by simulating both, 3 strikes defeat the slime (events ability/strike, defeated/slime: achievement kinds /ev/ability/<id>, /ev/defeated); plan: %s", plan.c_str()));
  g.free_all();
}

void Abl::checks() {
  interpreter_checks();
  one_table_checks();
  bot_checks();
}
