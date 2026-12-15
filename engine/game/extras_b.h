#pragma once
// extras_b: fifteen small mechanics, each on only with its own key under the record's "extras_b" (absent: nothing
// changes). State is plain data stepped with an injected dt; Game holds one XbState and ticks it. Not yet wired to
// keys, the player's body or the vehicle: a game or a later hook reads the queries (speed(), surface(), target() ...).
//  cheats {"codes": {"uuddlr": "god"}, "toggle": true}       feed(key char) -> effect name when a code completes; on(name)
//  grow {"min":0.5,"max":2,"speed_exp":0.5}                   grow(factor, secs); scale gs, speed(); timed, back to 1
//  grip {"road":{"grip":1,"speed":1},"mud":{...}}             surface(name) -> grip, speed (unknown name: 1, 1); the ridden
//                                                             vehicle reads "road", else its biome's name, else "offroad" (vehicle.cpp)
//  cleaning {"spots":{"a":3}, "pay":5}                       wipe(id, n) -> pay when the dirt reaches 0
//  darkness {"dps":2,"fuel":10,"burn":1}                     dark(in_dark, lit, dt) hurts in the dark; a torch burns fuel
//  scanner {"radius":10,"secs":4}                             pulse(x,z, things) marks those in range; marked(id)
//  escort {"speed":2,"hp":3,"zone":[x,z,r]}                   free_captive(); escort() follows the player; escort_hit()
//  reroll {"tokens":2,"pool":[...],"offer":3,"cost_step":1}   offers(); reroll() spends tokens, redraws
//  tuning {"base_power":10,"parts":{"engine":{"cost":10,"stat":"power","per":2,"max":3}}}  buy(part, money); stat(name); a part bought in a
//                                                             pack shop ("bought" event) is fitted; the ridden vehicle's top speed and pull x power / base_power
//  access {"flags":{"hold_toggle":false,"text_scale":1}}      the XbState::flags json, any value
//  elite {"chance":0.1,"hp":3,"speed":1.3,"dmg":1.5,"aura":"fire"}   make_elite(stats, roll) -> stats made elite
//  cargo {"jobs":{"a":{"pay":20,"to":"port","secs":60,"late":0.5}}}  pickup(id); deliver(id, place) -> pay
//  blood {"per_hit":6,"life":1.2,"decals":20,"colour":"#8a0a0a"}  hit(x,z,death); drops fly from a hit creature and fall; a pool where one dies (decal cap)
//  taunt {"radius":8,"secs":5,"cooldown":8}                   taunt(x,z,who); add_threat(foe,who,n); target(foe,x,z); key "taunt"
//                                                             (F17; the auto-player: a foe on an ally) taunts as "player": Squad::think's foes then go for the player
//  tag {"players":["you","a","b"],"cooldown":1.5}             touch(a,b); the chaser passes on; time held. In a walking sim each
//      "kind":"goat","reach":1.3,"flee":10                     player but "you" is an AI runner (a tamed creature): "it" chases the
//                                                             nearest, the rest flee it within `flee` m; a touch passes it (event
//                                                             tag <who is it now>); the auto-player chases or flees the same way
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

struct Game;
struct Mob;
struct Mobs;
struct XbState {
  nlohmann::json spec;
  std::string buf; std::set<std::string> active;                    // cheats
  double gs = 1, gt = 0;                                            // grow
  std::map<std::string, double> dirt; double earned = 0;            // cleaning
  double fuel = 0, hurt = 0;                                        // darkness
  std::map<std::string, double> marks;                              // scanner
  bool freed = false, saved = false, dead = false; double ex = 0, ez = 0, ehp = 0; // escort
  int tokens = 0, spent = 0, seed = 1; std::vector<std::string> shown; // reroll
  std::map<std::string, int> level;                                 // tuning
  nlohmann::json flags;                                             // access
  std::map<std::string, double> carried; double paid = 0;           // cargo (seconds left per job)
  struct P { double x, z, age, y = 0; int k = 0; }; std::vector<P> parts; int decals = 0; std::vector<glm::vec3> pools; // blood (k: its own spray angle)
  std::map<std::string, std::map<std::string, double>> threat; std::string taunter; double taunt_t = 0, tx = 0, tz = 0, taunt_cd = 0; bool taunt_key = false; // taunt
  std::map<std::string, double> held; std::string it; double cool = 0; // tag
  std::map<std::string, std::shared_ptr<Mob>> runners; bool tag_made = false; std::string tag_doing; // tag (wired): the AI runners
  bool prev[26] = {};                                               // wiring: letter keys held last step
  std::set<const void*> seen;                                       // wiring: foes already rolled for elite
  int foes = 0; double acc = 0;                                     // wiring: foes counted, fractional hurt
};

namespace Xb {
void hear(Game& g);                                  // the "use" events (after the listeners are cleared)
void load(Game& g);                                  // after the other bases in load_record
void tick(Game& g, float dt);                        // wired: keys, flags, "use" events, the arena's foes and health
double speed_mul(const Game& g);                     // on-foot speed multiplier (game.cpp process): grow, the "fast" cheat
void init(XbState& s, const nlohmann::json& spec);   // the same without a Game (the checks)
void step(XbState& s, double dt);
std::string feed(XbState& s, char key);
bool on(const XbState& s, const std::string& name);
void grow(XbState& s, double factor, double secs);
double speed(const XbState& s);
std::pair<double, double> surface(const XbState& s, const std::string& name);
double wipe(XbState& s, const std::string& id, double n);
double dark(XbState& s, bool in_dark, bool lit, double dt);
void pulse(XbState& s, double x, double z, const std::map<std::string, std::pair<double, double>>& things);
bool marked(const XbState& s, const std::string& id);
void free_captive(XbState& s, double x, double z);
void escort(XbState& s, double dt, double px, double pz);
void escort_hit(XbState& s, double dmg);
std::vector<std::string> offers(XbState& s);
bool reroll(XbState& s);
bool buy(XbState& s, const std::string& part, double& money);
double stat(const XbState& s, const std::string& name);
nlohmann::json make_elite(const XbState& s, nlohmann::json stats, double roll);
bool pickup(XbState& s, const std::string& id);
double deliver(XbState& s, const std::string& id, const std::string& place);
void hit(XbState& s, double x, double z, bool death, double y = 0); // Mobs::hurt: a creature hit (y: its feet); only with "blood"
void draw(const Game& g);                            // Game::draw: the drops and pools
std::string note(const Game& g);                     // the plan line's part (a taunt in force)
void taunt(XbState& s, double x, double z, const std::string& who);
void add_threat(XbState& s, const std::string& foe, const std::string& who, double n);
std::string target(const XbState& s, const std::string& foe, double fx, double fz);
void touch(XbState& s, const std::string& a, const std::string& b);
bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt); // creatures.cpp: a tag runner's step (false: not one)
glm::vec3 steer(Game& g, glm::vec3 want);            // the walking sim's auto-player in a game of tag: chase when it, else flee
void checks(const nlohmann::json& tmpl);              // --sim checks (extras_b_checks.cpp); tmpl: the template walking sim record
}
