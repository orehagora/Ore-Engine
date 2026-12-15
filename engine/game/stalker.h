#pragma once
// Base stalker_threat_ai: ONE hunter that cannot be killed, that you keep from reaching you. Any creature kind can be the
// stalker (a behaviour given from data, never a kind of its own). It walks to where you were last known, the whole way
// (the creatures' path finding), faster the longer the night lasts, and stands still while you look at it. Near it the
// screen fills with static and your sanity drains; at the catch, or with no sanity left, a jumpscare, then you wake
// where you woke before and it starts again. Sight and hearing come from stealth.h when the record has "stealth" (a
// hide spot hides you from it; your noise tells it where you are) - this base adds no sight or hearing of its own.
// On only with the record's "stalker" object (a walking sim also needs "combat"; absent: nothing changes). Defaults:
//   "stalker": {"kind": "zombie",                          the creature kind that hunts (any kind of "combat")
//     "start": 24,                                          metres from you where it appears (and appears again)
//     "speed": 0.45, "ramp": 0.004, "max": 0.9,             its share of the kind's speed, more each second, the top
//     "freeze": {"range": 30, "cone": 100},                 it stands still when you look its way (full angle) within range, a clear line
//     "static": 22,                                         metres within which static covers the screen (more when seen)
//     "sanity": {"max": 100, "drain": 5, "rest": 1.5, "near": 12},   drain a second within near or while it is in view; rest when far
//     "catch": {"reach": 1.3, "scare": 1.4},                the reach of the catch, seconds the jumpscare shows
//     "respawn": 3,                                         seconds before it appears again if it is gone
//     "survive": 120, "win": false,                         seconds to outlast (event survived); win: that wins the level
//     "bot": {"flee": 16, "watch": 20}}                     the auto-player runs from it (or hides) inside flee, glances at it inside watch
// Events: stalker_near, caught (what: "reached" or "sanity"), survived. Achievement kind /ev/survived.
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <memory>
#include <string>

struct Game;
struct Mob;
struct Mobs;

struct Stalker {
  nlohmann::json spec;
  std::weak_ptr<Mob> mob;
  float t = 0, sanity = 100, stat = 0, scare = 0, respawn = 0, clock = 0; // t: seconds of this night; stat: static 0..1
  bool caught = false, survived = false, told_near = false, seen = false, hidden = false;
  glm::vec3 last{0}; // where it believes you are
  std::string doing; // the auto-player's words
  uint32_t _rng = 11;

  static std::shared_ptr<Stalker> make(const nlohmann::json& rec); // null without "stalker" (or a walking sim without "combat")
  void setup(Game& g);                     // load_record: the night starts over
  bool is(const Mob& c) const;             // the hunter itself
  bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt, glm::vec3 me); // creatures.cpp Mobs::_think: its step (true: done)
  void tick(Game& g, float dt);            // one play step: appear, sanity, static, the catch, the night's end
  glm::vec3 bot(Game& g, glm::vec3 want);  // the auto-player: glance at it, hide, run
  void draw(const Game& g, uint8_t* px, int w, int h) const; // static, the sanity bar, the jumpscare
  nlohmann::json save(const Game& g) const;
  void load(Game& g, const nlohmann::json& j);
  void reset(Game& g);                     // after a catch, once you are up again
  bool viewed(Game& g, Mobs& m, const Mob& c) const; // you are looking at it: in your view cone and range, a clear line
};

nlohmann::json stalker_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: + outlast the night with "stalker"
void stalker_checks(const nlohmann::json& tmpl);                                  // --sim checks (stalker_checks.cpp)
