#pragma once
// extras_g: mechanics the catalogue names that had no code, each on its own record key (absent keys: Game::xg is null).
// One state, one step (Xg::steer, every play step). Walking sim and fixed levels (the block sandbox has no hook).
//   "difficulty":  {"level": "normal", "levels": {name: {"taken": 1, "dealt": 1}}}   defaults easy .5/1.5, normal 1/1, hard 1.5/.75 (player's fx.base)
//   "settings_menu": {}                    key "settings" (Keypad /) opens a panel: look speed, invert Y, volume (Game::options)
//   "vehicle_only": {"ride": 0}            the player is put in that ride and back in it when out (needs "vehicles")
//   "score_counter": {"var": "score", "kill": 10, "got": 1, "icon": "coin", "at": [-4, 4]}   a HUD counter, raised by kills and pickups
//   "magic": {"mana": {"max": 30, "regen": 2}, "spells": [{"id","name","cost","damage","radius","range","heal"}]}   keys "spell" (Keypad 8), "spell_next" (Keypad .)
//   "critical_hits": {"chance": .2, "mult": 2}   the player's own hits on creatures (a hook in Mobs::hurt)
//   "drop_in":     {"height": 60, "glide": 4}   start high; the fall is capped to glide m/s until the ground
//   "hit_feedback": {"stop": .07, "slow": .1, "shake": .05}   hit-stop (Game::physics scales the step), a shake of the view
//   "collectibles": {"name": "STAR", "set": [{"at": [x,y,z]}], "reach": 1.3}   counted on screen, a flag and event when all are in
//   "instant_retry": {"delay": .3}         a fall is back up after `delay` s, not the wake-up wait
//   "camera_zoom": {"min": .6, "max": 2.2, "step": .2}   keys "zoom_in" (Keypad +), "zoom_out" (Keypad -)
//   "random_events": {"every": [20, 40], "seed": 7, "events": [{"id","text","weight","hp","give","flag","spawn","count","fx"}]}
//   "chase": {"kind": "zombie", "count": 2, "every": 45, "secs": 15, "boost": .6, "first": 10}   hunters run at you; survive the secs
//   "lives": {"n": 3, "icon": "heart", "at": [-4, 34]}   needs "combat": a row of hearts, each death costs one, at 0 GAME OVER (PLAY AGAIN: full again)
//   "thirst": {"max": 20, "rate": .1, "drink": 10, "hurt_every": 3, "wells": [{"at": [x,y,z], "r": 2.5}], "at": [4, -24]}   needs "combat":
//              a THIRST bar drains rate a second; at a well (or open water underfoot) it fills drink a second; at 0 a hurt every
//              hurt_every s; the auto-player goes to the nearest well below half
// Events (achievements/triggers hear them): crit, hit_stop, collected, collection_complete, retry, zoom, spell, random_event,
// chase, chase_survived, landed, settings, life_lost (lives left), thirsty, drank (drinks so far).  (tutorial_prompts already exists: extras_d.cpp "tutorial".)
#include "game.h"
#include "ps1.h"

struct Mob;
struct Xg {
  nlohmann::json cfg;       // the record's own keys only
  std::set<std::string> held_;
  double t = 0;
  // difficulty / score
  std::string level; int kills_seen = 0, got_seen = 0, deaths_seen = 0; double score = 0;
  // magic
  double mana = 0; int sel = 0, casts = 0; float cast_cd = 0; bool opened = false;
  // crits / hit feedback
  uint32_t rng_s = 12345; int crits = 0, stops = 0; float stop = 0, shake = 0;
  // thirst
  int th_deaths = 0, drinks = 0; double th_t = 0; bool dry = false, going_drink = false; std::vector<glm::vec3> wells; std::vector<float> well_r;
  // drop in
  bool dropped = false, landed = false;
  // collectibles
  std::vector<glm::vec3> pts; std::vector<bool> got; int collected = 0;
  // instant retry
  int retries = 0;
  // zoom
  float zoom = 1, zoom_to = 1;
  // random events / chase
  float ev_t = 0; int events = 0; uint32_t ev_s = 7;
  float ch_t = 0, ch_left = 0; int chases = 0, survived = 0; std::vector<std::weak_ptr<Mob>> hunters;

  static std::shared_ptr<Xg> make(const nlohmann::json& rec); // null when the record has none of the keys
  void setup(Game& g);                                        // load_record, after the arena
  glm::vec3 steer(Game& g, glm::vec3 want, float dt);         // every play step: all the rules, the new want
  float scale(float dt);                                      // Game::physics: the step, slowed during a hit-stop
  float hit(Game& g, Mob& c, float dmg, glm::vec3 from);      // Mobs::hurt hook: a crit, the hit-stop and shake
  void view(const Game& g, View& v) const;                    // zoom and shake (main.cpp)
  void draw(const Game& g) const;                             // the collectibles
  std::string note(const Game& g) const;                      // the plan line's part
  bool has(const char* k) const { return cfg.contains(k); }

private:
  bool edge(Game& g, const char* action);
  float rnd(uint32_t& s) const { s ^= s << 13, s ^= s >> 17, s ^= s << 5; return (s & 0xffffff) / 16777216.0f; }
  void settings(Game& g);
  void cast(Game& g);
  void random_event(Game& g);
};

void extras_g_checks(const nlohmann::json& tmpl); // --sim extras_g_checks (and the end of --sim checks)
