#pragma once
// Base local_multiplayer_split_screen: two to four players on one machine, in one shared world. Seat 0 is the game's
// own player (the human or the auto-player, as before); seats 1..3 each have their own body, camera and HUD label and
// are always the auto-player (owner, 29 Nov 2026: no human two-player or co-op; every other seat is AI; no seat keys). Walking sim only (fixed levels
// and the endless world); every other base keeps working for seat 0, and each seat has its own copy of the camera and
// move-set bases (orbit, side, top_down, platformer). On only with the record's "seats" object (absent: nothing changes).
// Numbers default from game/seats.json "defaults"; the record's keys win:
//   "seats": {"count": 2 (2..4), "view": "split" | "shared" | "hotseat",
//             "split": "stack" (two views one over the other) | "side" (side by side); 3 or 4 seats: a 2 x 2 grid,
//             "spread": 1.5 (m between seats at the start, along x),
//             "leash": 10 (shared: m from the middle a seat may go), "fit": 1.2 (shared: camera distance per m of spread),
//             "far": 120 (each view's draw distance; lower it for four views), "turn": 30 (hotseat: s per turn),
//             "colours": ["#e04040", ...]}
// Split: one view per seat in its share of the picture, the world drawn once per view (nothing is built twice).
// Shared: one camera framing every seat (the walk is world-relative), seats kept within `leash` of their middle.
// Hotseat: one view; the seats take turns of `turn` s (or until the one playing reaches the goal), the others wait
// where they stand; the human plays seat 0's turns, the auto-player the others.
// Events: "seat_goal" (a seat other than 0 reached the goal or a gate: "P2"), "turn" (hotseat: whose turn: "P2").
#include "game.h"

struct Seats {
  struct Seat {
    // traded with the Game by swap(): everything the walk, the auto-player, the camera and the drawn body read
    Body player;
    glm::vec3 want{0};
    float yaw = 0, pitch = 0, body_yaw = 0;
    Actor body;
    bool ai = true;
    std::shared_ptr<Plat> plat;
    std::shared_ptr<Side> side;
    std::shared_ptr<TopDown> top;
    std::shared_ptr<Orbit> orbit;
    float path_t = 0, stuck_t = 0, fix_t = 0, step_left = 0, linger = 0, dest_t = 0;
    glm::vec3 grid_at{1e30f}, last_pos{0}, safe{0}, roam{0.6f, 0, -0.8f}, dest{1e30f}, glance{1e30f};
    std::vector<glm::vec2> path;
    std::vector<uint8_t> solid;
    glm::ivec2 region{0};
    std::string fix, fix_key, dest_kind;
    int tries = 0;
    bool air = false;
    // the seat's own (never swapped)
    int goals = 0;
    glm::vec3 prev{0}, colour{1};          // prev: where the last step started (drawn between steps)
  };
  int count = 2;
  std::string view = "split", split = "stack";
  float spread = 1.5f, leash = 10, fit = 1.2f, view_far = 120, turn_s = 30;
  std::vector<Seat> seat; // seat[i] holds seat i, except the one whose state is in the Game (`live`; its slot is spare)
  int live = 0;           // the seat in the Game: 0, or in a hotseat game the one whose turn it is
  float turn_t = 0;
  bool human_ai = false;  // hotseat: seat 0's ai while another seat has the turn
  int wins_was = 0;       // hotseat: the Game's wins last step (a rise: the seat playing reached a goal)
  std::string state;      // the game's state last step (a new run puts every seat back at the start)

  static void setup(Game& g);                    // load_record: on with the record's "seats"
  static void tick(Game& g, float dt);           // Game::physics, after seat 0 moved: the other seats move, turns pass
  static void process(Game& g, float dt);        // Game::process: the other seats' bodies and cameras ease
  // The picture (render thread, game worker and sims): true when it drew (the record's views in play), else the
  // caller draws its one view as before. base: the record's environment (sky, fog, lights); alpha: 0..1 between steps.
  static bool draw(Game& g, View base, int w, int h, float alpha);
  static void hud(Game& g, uint8_t* px, int w, int h, glm::vec2 pointer, bool fitted_scene = false,
                  struct HudTextLayer* text_layer = nullptr); // every seat's HUD in its share (rgba bottom row first)
  static std::string note(const Game& g);        // the goal line's part
  static glm::mat4 camera(const Game& g);        // shared: the one camera that frames every seat
  static bool sees(const Game& g, Chunk c);      // Game::draw while a seat's view is drawn: the chunk is in its view
  glm::mat4 vp{0};                               // that view's projection x view (0 outside Seats::draw: everything is drawn)
  struct Rect { int x, y, w, h; };               // top row 0
  std::vector<Rect> rects(int w, int h) const;   // each seat's share of the picture (split), else the whole picture
  void swap(Game& g, int i);                     // seat i's state and the Game's traded
};

nlohmann::json seat_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the seats' own
void seats_checks(const nlohmann::json& tmpl);                                      // --sim checks
int seats_pic(const nlohmann::json& tmpl, const std::string& dir);                  // --sim seats_pic <dir>
