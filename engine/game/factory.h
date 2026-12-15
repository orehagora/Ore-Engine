#pragma once
// Base factory_logistics: machines with recipes, belts that carry named items between them, and a power network.
// Walking sim only; on only with the record's "factory" (absent: nothing changes). Numbers in game/factory.json "defaults":
//   "factory": {"cell": 2, "speed": 1.5 (m/s on a belt), "spacing": 0.5 (m between items), "buffer": 4 (items a machine holds),
//     "kinds": {"furnace": {"called": "FURNACE", "in": {"ore": 1}, "out": {"plate": 1}, "time": 3 (s a cycle), "power": 1,
//                           "gives": 4 (a generator), "sink": true (items arriving go into the economy), "cost": {"plate": 5},
//                           "colour": "#c05030"}},      (kinds in the record add to or change the defaults')
//     "machines": [{"id": "m1", "kind": "miner", "at": [cx, cz] (grid cells), "built": true (false: the auto-player places it)}],
//     "belts": [{"from": "m1", "to": "m2", "built": true}]}     a belt runs between two machines' middles, along x then z
// A machine is one of the economy's producers when the record's "economy" has a producer with its kind's name (Econ::own, so
// the panel and the "/own/<kind>" achievements see it); what a sink (a chest) takes in goes into the economy's resource
// of the item's name (Econ::add): there is no second store of goods, only what is on a machine or a belt. Power: every
// machine with "power" together draw it, the generators give theirs; short of power every machine works at supply / draw.
// A machine costs its kind's "cost" from the economy's resources. Events: factory_placed (kind), factory_belt,
// factory_made (item), factory_delivered (item). Achievement view: "/factory/machines", "/factory/belts",
// "/factory/delivered", "/factory/made/<item>", "/factory/power" (the share running, 0..1).
// A later base (grid_build_mode) places live machines with Factory::put and Factory::lay.
#include "ps1.h"
#include <glm/glm.hpp>
#include <map>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;

struct Factory {
  struct Machine { std::string id, kind; int cx = 0, cz = 0, solid = -1; bool built = false; std::map<std::string, int> in, out; float prog = 0; };
  struct Belt { std::string from, to; bool built = false; float len = 0; std::vector<std::pair<float, std::string>> items; }; // items: metres along, the head first
  nlohmann::json spec, kinds;
  std::vector<Machine> machines;
  std::vector<Belt> belts;
  std::map<std::string, int> made, delivered;
  Mesh mesh;
  float power = 1, bot_t = 0, tick_t = 0;
  bool dirty = true;
  std::string doing;

  ~Factory() { if (mesh.count) mesh_free(mesh); }
  static void setup(Game& g);                          // load_record
  static void tick(Game& g, float dt);                 // a play step: machines, belts, the auto-player's building
  static void draw(const Game& g);
  static glm::vec3 aim(Game& g);                       // the auto-player: where it goes to place the next machine (INF: none)
  static std::string plan(const Game& g);
  static void ach_view(const Game& g, nlohmann::json& view);
  static std::string put(Game& g, const std::string& id);                          // places the machine (built: false so far) of that id; "" or why not
  static std::string lay(Game& g, const std::string& from, const std::string& to); // a belt between two built machines; "" or why not
  static nlohmann::json dump(const Game& g);
  static void undump(Game& g, const nlohmann::json& j);
};

void factory_checks(const nlohmann::json& tmpl); // --sim checks (factory_checks.cpp)
