#pragma once
// Base data_effect_interpreter: one interpreter that runs effects written as data (cards, skills, items, relics,
// jokers, upgrades), per turn or in real time. Pure game rules: no screen, no file reads after load.
//
// A world of units, each with a side, named values (hp, max_hp, shield, strength, mult, anything), named piles of
// strings (hand, draw, discard...) and the status store of base status_effects (Effects; turn games tick(1)).
// Steps are objects whose verb is a key, the same shape as trigger actions:
//   {"damage": 6, "to": "chosen"}  {"heal": "tgt.missing_hp / 2", "to": "self"}  {"shield": 5}
//   {"apply": "poison", "stacks": 2, "secs": 3}  {"remove": "poison" | "harm" | "all"}
//   {"change": "mult", "n": 2, "op": "add" | "mul" | "set"}   {"draw": 2, "from": "draw", "into": "hand"}
//   {"discard": 1, "from": "hand", "into": "discard"}  {"move_card": "card id" | n, "from": "hand", "into": "spent"}
//   {"summon": "template", "side": "mine" | "theirs"}  {"repeat": 3, "do": [steps]}
//   {"if": "tgt.hp < 10", "then": [steps], "else": [steps]}  {"choose": [[steps], [steps]]}  {"ability": "id"}
// "to": self | chosen | enemies | allies | all | random | adjacent | row | others | source (who set a trigger off)
//       | a unit id (default: chosen, else self). Amounts: a number or a small formula over named values:
//       + - * / ( ) < > <= >= == != and, or; names "strength" (the user's), "tgt.hp", "src.#hand" (pile size),
//       "tgt.missing_hp", "src.status.poison" (stacks), "turn".
// Abilities: "defs": {"id": {"name", "do": [steps], "to": default target, "cost": {"energy": 1}}}.
// Triggers: "hooks": [{"on": "turn_start" | "hit" | "died" | "played" | "healed" | "applied" | event, "unit": id,
//   "side": n, "do": [steps]}] and a unit's own "hooks". They are queued, never run inside another step: the queue
//   runs front first, a step's children (repeat, if, triggered hooks) go in at the front in order; a chain of triggers
//   deeper than "depth" 16 stops, and one resolve runs at most "max_steps" 2000.
// Seeded: "seed" (default 1); every random pick (random targets, the bot's ties) uses the world's own generator.
// Record key "abilities": {"units": {"hero": {"side": 0, "vals": {"hp": 30}, "piles": {...}, "hooks": [...],
//   "immune": [...]}} (or a list of units with "id": kept in that order, which adjacent and row read), "templates": {...}, "defs": {...}, "hooks": [...], "kinds": {status kinds}, "player": "hero",
//   "seed": 1, "real_time": false}. Absent: nothing changes.
// Reached from the other two action languages through ONE table (Abl::verb): Ui actions "ability strike foe",
// "damage 6 foe" and trigger actions {"ability": "strike", "to": "foe"} / {"damage": 6, "to": "foe"}.
#include "effects.h"
#include <nlohmann/json.hpp>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Game;

struct AbUnit {
  std::string id;
  int side = 0;
  std::map<std::string, double> vals;
  std::map<std::string, std::vector<std::string>> piles;
  Effects fx;
  nlohmann::json hooks = nlohmann::json::array();
  bool dead = false;
  double v(const std::string& k) const { auto it = vals.find(k); return it == vals.end() ? 0.0 : it->second; }
};

struct AbWorld {
  struct Job { nlohmann::json step; int src = 0, tgt = -1, from = -1, depth = 0; };
  std::shared_ptr<FxBook> book;
  nlohmann::json defs = nlohmann::json::object(), templates = nlohmann::json::object(), hooks = nlohmann::json::array();
  std::vector<AbUnit> units;
  std::deque<Job> q;
  std::vector<Job> kids;                    // made while a step runs: they go in at the queue's front, in order
  bool running = false;
  uint64_t rng = 1;
  int turn = 0, depth_cap = 16, max_steps = 2000, steps_run = 0;
  bool sim = false;                         // a look-ahead copy: no events out, no chooser asked
  std::vector<std::string> log;             // what each step did, in order ("damage hero>slime 6")
  std::function<void(const std::string&, const std::string&)> said; // events out (Game::happened)
  std::function<int(const AbWorld&, int who, const nlohmann::json& options)> chooser; // a person's "choose" (null: the bot)

  int find(const std::string& id) const;
  double rand01();
};

namespace Abl {
using VerbFn = std::function<void(AbWorld&, const AbWorld::Job&, const std::vector<int>& targets)>;
// The one place a new verb goes: the interpreter, Ui actions ("<name> <n> <to> <by>") and trigger actions
// ({"<name>": n, "to", "by"}) all reach it. `about` writes its line of a description ("" from n: the amount's text).
void verb(const std::string& name, VerbFn run, std::function<std::string(const nlohmann::json& step, const std::string& n)> about = nullptr);
bool is_verb(const std::string& name);

void load(AbWorld& w, const nlohmann::json& spec, const nlohmann::json& rec = nlohmann::json::object()); // FxBook reads a file: load time only
int add_unit(AbWorld& w, const std::string& id, const nlohmann::json& u);
// queue an ability (or a list of steps) used by src on tgt (-1: none chosen); fires "played". false: unknown or cannot pay
bool use(AbWorld& w, int src, const nlohmann::json& ability, int tgt = -1);
void push(AbWorld& w, const nlohmann::json& steps, int src, int tgt, int from = -1, int depth = 0, bool front = false);
void fire(AbWorld& w, const std::string& event, int unit, int other = -1, int depth = 0);
bool step(AbWorld& w);                    // run one queued step (paced play); false: the queue is empty
int resolve(AbWorld& w);                  // run the queue empty (or to max_steps); the steps run
void turn_start(AbWorld& w, int unit);    // per turn: statuses tick(1), then "turn_start" hooks, resolved
void tick(AbWorld& w, double dt);         // real time: statuses tick(dt)
double amount(const AbWorld& w, const nlohmann::json& n, int src, int tgt); // a number or a formula, read live
std::vector<int> targets(AbWorld& w, const nlohmann::json& to, int src, int chosen, int from);
std::string describe(const AbWorld& w, const nlohmann::json& ability); // the text a card or skill shows, from its data
int stacks(const AbUnit& u, const std::string& kind);
// The auto-player: how good using this is for `who` (enemy health lost, own health kept, kills), simulated on a copy
double score(const AbWorld& w, int who, const nlohmann::json& ability, int tgt);
int best(const AbWorld& w, int who, const std::vector<nlohmann::json>& options, int tgt, std::string* why = nullptr);
bool over(const AbWorld& w, int side); // every unit of that side is down

// the live game (record "abilities"): Game::abil
void setup(Game& g);                     // load_record
void play(Game& g, float dt);            // a play step: real-time statuses, the queue
AbWorld* of(Game& g);
std::string plan(const Game& g);         // "" or the auto-player's line about the effects
bool trig_act(Game& g, const nlohmann::json& a); // a trigger action naming a verb (triggers.cpp); false: not ours
void checks();                           // --sim checks (abilities_checks.cpp)
} // namespace Abl

struct AbilState { AbWorld w; std::string player; bool real_time = false; nlohmann::json scores = nlohmann::json::object(); };
