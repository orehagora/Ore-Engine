#pragma once
// cover_shooting: cover points that bodies snap to. A body in cover that is not out is hidden from, and shielded
// from shots by, anyone in front of the cover (bots' sight and guns' hits ask Cover::hidden); from the side it is
// open, so flanking works. The player (walking sim): the "cover" key (Caps Lock; Z is an ability key) snaps to the nearest free point within
// "snap" m and lets go (or walk away from the wall); firing while hidden is blind fire (+"blind" deg of spread);
// aiming (the orbit's right button) pops out: visible and accurate. Bots (both worlds, bots.h): with a foe in sight
// they run to a free point within "pick" m that faces it, hide and pop out to fire in turns, leave when the foe gets
// round the side, and one bot a team flanks a foe that stays hidden "flank_after" s. The auto-player takes cover
// from bots too, blind fires and pops out. Switched on by a record's "cover" (absent: nothing changes):
//   "cover": {"points": [{"at": [x, y, z], "face": [x, z], "w": 1.6, "h": 1.0}],  face: towards the danger side
//             "relative": false, "snap": 1.6, "blind": 9, "pick": 25, "use": 12, "arc": 0.2,
//             "hide": [1.2, 2.0], "peek": [1.0, 1.6], "flank_after": 4, "flank": 100}  flank: degrees round the foe from where it stands
// Events for achievements: "cover" with "take", "blind_fire", "pop_out" (the player) and "flank" (a bot).
// shortcut: points are drawn as low walls but are not solid; a level box under one gives real collision.
#include "bots.h"

struct Cover {
  struct Point { glm::vec3 at{0}, face{0, 0, -1}; float w = 1.6f, h = 1.0f; std::weak_ptr<Mob> by; bool mine = false; };
  nlohmann::json spec;
  std::vector<Point> points;
  float snap = 1.6f, blind = 9, pick = 25, use = 12, arc = 0.2f, flank_after = 4, flank = 100;
  float hide[2] = {1.2f, 2.0f}, peek[2] = {1.0f, 1.6f};
  bool placed = false;
  // the player (walking sim)
  int at = -1;                        // the point the player is in (-1 none)
  bool out = false, _key_was = false, _out_was = false;
  double phase_t = 0;
  std::string doing;                  // the auto-player's words ("" not using cover)
  int takes = 0, blind_shots = 0, pops = 0, flanks = 0; // counts for checks
  GodotRng rng{13};

  static std::shared_ptr<Cover> make(const nlohmann::json& rec);      // Mobs::setup: null without "cover"
  static Cover* of(const Game& g);                                     // the world's cover (null none)
  static bool hidden(const Mobs& m, const Mob* who, glm::vec3 from);   // who (null: the player) is hidden from `from`
  void ready(const Game& g);                                           // "relative": points round the player's start, once
  int free_near(glm::vec3 p, glm::vec3 foe, float range) const;        // the nearest free point facing foe (-1 none)
  const char* bot(Mobs& m, const MobP& self, Brain& b, const Brain::Seen* t, bool busy, double dt, glm::vec3& to); // a bot's cover move (null: not using cover); to: where to walk (INF: stay)
  glm::vec3 steer(Game& g, glm::vec3 want, bool ai, float dt);        // walking sim play step, after the guns: snap, hold, pop out
  void take(Game& g, int i);
  void leave();
  float blind_shot(Game& g);                                           // a player shot: extra spread when blind firing (0 otherwise)
  void render(unsigned white) const;
};

void cover_checks(const nlohmann::json& tmpl); // --sim checks (at the end; cover_checks.cpp)
