#pragma once
// Base strategy_base: sides with units and structures, worker gathering, production queues, research, orders from the
// cursor's selection, and a rival strategy AI (the same brain plays the player's side when the auto-player plays).
// Real time on a walking sim's fixed level or endless world, with "combat" (the creatures) and "cursor" (selection
// and orders); fog of war from the map base ("map" with "fog"): the player's units are its eyes. On only with the
// record's "rts" (absent: nothing changes):
//   "rts": {"sides": [{"name": "BLUE", "base": [x, y, z], "colour": [r, g, b]}, {"name": "RED", ...}],  side 0 is
//                                                 the player's; every other side is the AI
//           "res": {"gold": 150},                 what each side starts with
//           "nodes": [{"res": "gold", "at": [x, y, z], "amount": 400}],  default: one beside each base
//           "units": {"worker": {"kind": "h_farmer", "cost": {"gold": 40}, "time": 4, "gather": true, "carry": 10,
//                                "gather_s": 2, "damage": 0.5, "range": 1.4, "every": 1, "sight": 7, "hp": 10}, ...},
//           "structures": {"hall": {"kind": "woolly", "hp": 60, "trains": ["worker"], "drop": true},
//                          "barracks": {"kind": "woolly", "hp": 40, "trains": ["soldier"], "cost": {"gold": 100}}, ...},
//           "start": {"structures": ["hall"], "units": [["worker", 2]]},
//           "research": {"blades": {"cost": {"gold": 80}, "time": 10, "needs": [], "add": {"soldier.damage": 1}}},
//           "ai": {"workers": 4, "army": 4, "think": 1}}  workers to keep, soldiers before an attack, seconds per thought
// The player: click or box-select units, right-click: on a foe attack it, by a node gather it (workers), else move
// there; Insert (key "train") queues the first unit each selected structure trains; Delete (key "research") starts the first
// research it can pay. A side with no structures left is out: the player's out is a loss, the last side in a win.
// Events: rts_trained (unit), rts_built (structure), rts_research (id), rts_gathered (res), rts_out (side name).
// THE JOIN HOOKS (both null until another base sets them):
//   Rts::bank(g, res, add)        the money economy holds the player's side's stock: returns the amount after adding
//   Rts::placer(g, structure, at) the grid builder picks where the player's side's new structure goes (false: none);
//                                 without it a structure goes on a ring round its side's base
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

struct Game;
struct Mob;
struct Mobs;

struct Rts {
  struct Unit {
    int side = 0;
    std::string type, order = "idle"; // order: idle, move, gather, attack
    bool structure = false;
    glm::vec3 to{0};
    std::weak_ptr<Mob> foe;
    int node = -1;
    double carry = 0, work = 0, cool = 0, max = 1;
    std::vector<std::string> queue; // a structure's production queue
    double prog = 0;
  };
  struct Side {
    std::string name;
    glm::vec3 base{0}, colour{1};
    std::map<std::string, double> res;
    std::set<std::string> known;   // research done
    std::string studying;          // research under way
    double study_t = 0, think_t = 0;
    bool out = false;
  };
  struct Node { std::string res; glm::vec3 at{0}; double left = 0; };
  nlohmann::json spec;
  std::vector<Side> sides;
  std::vector<Node> nodes;
  std::map<const Mob*, Unit> units;
  std::vector<std::shared_ptr<Mob>> owned; // keeps the map's keys honest: every unit and structure, alive or just fallen
  bool train_was = false, study_was = false, over = false;
  std::string doing;
  double elapsed = 0;

  static std::function<double(Game&, const std::string& res, double add)> bank;
  static std::function<bool(Game&, const std::string& structure, glm::vec3& at)> placer;
  static std::shared_ptr<Rts> make(const nlohmann::json& rec); // null without "rts" (or "combat")
  void setup(Game& g);                    // the start: each side's structures and units
  void tick(Game& g, float dt);
  static bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt); // creatures.cpp: a unit's step (false: not one)
  double stock(Game& g, int side, const std::string& res, double add = 0);
  bool pay(Game& g, int side, const nlohmann::json& cost);
  double stat(int side, const std::string& type, const char* k, double fb) const; // with research added
  std::shared_ptr<Mob> add(Game& g, int side, const std::string& type, glm::vec3 at, bool structure);
  bool train(Game& g, const Mob* structure, const std::string& type);
  bool build(Game& g, int side, const std::string& structure);
  bool study(Game& g, int side, const std::string& id);
  void order(Game& g, const std::vector<std::shared_ptr<Mob>>& group, glm::vec3 at, const std::shared_ptr<Mob>& target);
  void brain(Game& g, int side);          // the strategy AI's one thought
  int count(int side, const std::string& type, bool queued = false) const;
  std::shared_ptr<Mob> nearest_foe(int side, glm::vec3 p, float within, bool structures_first) const;
  std::string goal() const;
  std::string plan(const std::string& how) const;
  void draw(const Game& g, uint8_t* px, int w, int h) const;
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
};

void rts_checks(const nlohmann::json& tmpl); // --sim checks / --sim rts_checks (rts_checks.cpp)
