#pragma once
// Base placed_levels_keys_switches: the interactive pieces of a hand-built level. A level's item with "kind" is one of
// the kinds in game/level_parts.json (its own fields win); with no such item nothing changes. Walking sim only (fixed
// levels, or items placed in an endless world at their own heights); the block sandbox has its own doors.
//   door        "key": "red" opens when you come within "reach" holding that key; "flag": "<name>" open while the
//               named flag is on (a switch, a plate, the triggers base); neither: opens when you walk up to it.
//               Slides its "part" (else the whole model) by "open" over "time" s. Open doors stay open (flag "open:<id>").
//   locked_door a door with "key".       key: "key": "<colour>" picked up within "reach" (flag "key:<colour>"); a "pack" key item named <colour> opens it too.
//   switch      walk into it: sets its flag "sets" ("toggle": true flips it each time); turns its "part" by "turn".
//   plate       on while you or a pushable stand on its "size"; "hold": false stays on once pressed.
//   platform    moves between "p" and "p" + "to" at "speed" m/s, "wait" s at each end; "mode": "loop" (always),
//               "ride" (goes when stood on, back once left), or "shuttle" (boarding at either stop sends it to the other).
//               "call": USE aboard sends it to the other stop. "panel_offsets" holds world-axis offsets from the lower
//               and upper deck surfaces for their call buttons; "initial_stop": 1 starts at the upper stop.
//               With "flag": at "to" while the flag is on. Carries you.
//               "path": [[x,y,z], ...] offsets from "p" it moves through in turn (the last is its "to").
//   lift        a platform, "to" [0, 3, 0], mode ride.
//   one_way     a gate passed only along its facing ("yaw"); once through it is solid from that side.
//   hazard      in its "size": "damage" every "every" s (0: knocked out / back to the continue point or start).
//   exit        reaching it wins the level; its own "next" is the level after (several exits, several ways on).
//   pushable    walked into, it slides along the face you push at "push" m/s; stops at anything solid; presses plates.
//   creature    put into the record's "combat" "place" (walking_sim_combat_core), so the editor can place enemies;
//               its own "model" (and "tint", "scale") draws it in another look with the kind's behaviour (Mobs::dress).
//   breakable   a container: put into the record's "physics" "bodies" (physics.h) with "hp" (hits' damage that breaks
//               it), "drops" [[item, fewest, most, chance]] that fly out, "effect" (fx model); a swing, shot or blast breaks it.
// "id" names a piece (default <kind><item index>). Every state is a named flag: Progress's store (survives a respawn and
// a save slot) when the record has "saves", else the base's own. A record's "level_kit": "<name>" (a kit in the json)
// is a whole starter level, which the keyword game builder writes for the "level-pieces" mechanic.
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <set>
#include <string>
#include <vector>

// The one switch press (a placed lever walked into, pieces.cpp; a door's switch under the use key, tactical.cpp): pressed on
// the rising edge of down; a one-way switch (toggle false) only while it is off. True: the caller flips its state.
inline bool switch_edge(bool down, bool& was, bool toggle = true, bool on = false) {
  const bool pressed = down && !was && (toggle || !on);
  was = down;
  return pressed;
}

struct Game;

struct Pieces {
  struct Piece {
    std::string is, kind, id, name; // is: the behaviour (locked_door is a door, lift a platform)
    nlohmann::json d;               // the kind's fields under the item's own
    int item = -1, solid = -1, node = -1;
    glm::vec3 p{0}, at{0}, solid_size{0}, size{0}, to{0};
    float yaw = 0, s = 0, goal = 0, t = 0;
    bool on = false, was = false, ridden = false, told = false;
  };
  std::vector<Piece> list;
  std::string target, mode;     // the auto-player's errand ("" none), "walk" / "push" / "ride"
  glm::vec3 target_at{0}, push{0};
  int which = -1;
  float hurt_t = 0;
  bool door_use_was = false;
  int dragging = -1;

  static nlohmann::json kinds();                   // game/level_parts.json (read once)
  static nlohmann::json fill(nlohmann::json rec);  // Game::prepare (off the render thread): models, tints, kit, goal, creatures
  static void setup(Game& g, bool keep = false);   // load_record; edit_level (keep: its flags stay): the pieces, their solids
  static void tick(Game& g, float dt);             // physics in play, after the move
  static glm::vec3 aim(Game& g, glm::vec3 goal);   // the auto-player: an errand's place first, else goal
  static glm::vec3 bot(Game& g, glm::vec3 go);     // the auto-player's walk while it pushes or rides
  static bool manual_controls(const Game& g);
  static bool drag_door(Game& g, float movement);
  static void mark(Game& g);                       // Game::_map: hazards are walls to it, doors it can open are not
  static std::string plan(const Game& g);          // "" or the plan line while this base leads it
  static bool flag(const Game& g, const std::string& f);           // the two flag calls (Progress's store when on)
  static void set_flag(Game& g, const std::string& f, bool on = true);
  static nlohmann::json dump(const Game& g);
  static void undump(Game& g, const nlohmann::json& j);
};

void door_checks(const nlohmann::json& mover, const nlohmann::json& cam);
void pieces_checks(const nlohmann::json& mover, const nlohmann::json& cam); // --sim checks
