#pragma once
// extras_j: seven small mechanics (library/titles/MECHANICS_LEFT.md, "no code found" entries 43-56), each switched on by
// its own record key and none needing another (absent keys: Game::xj is null, nothing changes). One state, three calls:
//   "real_time_pause": {"every": 20, "bot_s": 1.5, "bot_hp": .35}   key "tpause" (Keypad .) stops the world, the keys still answer
//   "bullet_time":     {"scale": .3, "secs": 4, "refill": .25, "bot_range": 9}   hold key "slowmo" (Keypad 8): the world at `scale`
//   "treasure_maps":   {"maps": [{"id","at","item"?,"loot": {item: n},"radius": 1.8}]}   key "dig" (Keypad /); with "item" the bag must hold it
//   "wall_run":        {"min_speed": 3, "secs": 1.2, "lift": .5}   needs "platformer": hold jump against a wall in the air
//   "breakable_blocks": {"blocks": [{"at","gives": {item: n},"hits": 1}], "bump": 2.5}   a jump's head hits one from below
//   "city_zoning":     {"plots": [{"at"}], "kinds": {id: {"cost","income"}}, "grow": 8, "reach": 2.5}   key "zone" (Keypad *)
//   "document_checking": {"rules": {"required": [kinds], "today": n}, "visitors": [{"name","papers": {kind: {"name","expiry"}}}], "pay": 5, "max_cites": 3}
//                      keys "approve" (Keypad +) and "deny" (Keypad -)
// Walking sim and fixed levels. Events: rt_pause, bullet_time, dig, wall_run, block_broken, zone, zone_grown, doc_ok, doc_cite.
// Flags: dug_<id>, docs_done, docs_lost. The auto-player uses each (its plan line is `doing`).
#include "game.h"
#include "ps1.h"

struct Xj {
  nlohmann::json cfg; // the record's own keys only
  std::set<std::string> held_;
  double t = 0;
  std::string doing;
  bool paused = false; float pause_left = 0, pause_cd = 0; int pauses = 0;         // real_time_pause
  bool slowing = false; float slow_e = 1; int slows = 0;                            // bullet_time
  std::set<std::string> dug; int digs = 0;                                          // treasure_maps
  float wr_t = 0; bool running = false; int wallruns = 0;                           // wall_run
  struct Blk { glm::vec3 at; nlohmann::json gives; int hits = 1; float cd = 0; bool gone = false; };
  std::vector<Blk> blocks; int broken = 0;                                          // breakable_blocks
  struct Plot { glm::vec3 at; std::string kind; float age = 0; int level = 0; };
  std::vector<Plot> plots; int zoned = 0, kind_i = 0; double acc = 0, earned = 0;   // city_zoning
  int doc_i = 0, cites = 0, right = 0; float doc_t = 0;                             // document_checking

  static std::shared_ptr<Xj> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);
  float timescale(Game& g, float dt);                         // Game::physics: the world's speed this step (0: stopped)
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);         // every play step: the rest of the rules, the new want
  void draw(const Game& g) const;                             // blocks and zoned plots
  bool has(const char* k) const { return cfg.contains(k); }

private:
  bool edge(Game& g, const char* action);
};

void extras_j_checks(const nlohmann::json& tmpl); // --sim extras_j_checks (and the end of --sim checks)
