#pragma once
// extras_c: fifteen small mechanics, each switched on by its own record key (absent: nothing changes). Each is a
// plain struct built from the key's json over defaults, stepped by dt (time injected), no Game needed, so any world
// or game can hold one. Every other participant (voters, pets, summons) is AI. Keys and their json:
//  "spectate": {"free_speed": 8}          after death follow the next living seat (Spectate::next) or fly free
//  "brew": {"recipes": [{"in": [a, b], "out": c}]}   items in any order make an item (potion or enchanted item)
//  "vote": {"abstain": true}              tally ballots; a tie removes nobody; AI ballots go to the most suspected
//  "summons": {name: {"count","time","cooldown"}}   cast helpers for a time, one cast per cooldown
//  "pet_care": {"decay": {need: per_s}, "hurt_s": 1} needs fall; at 0 health drops; feed/clean/play refill
//  "overheat": {"rate","cool","resume"}   firing heats, full locks, cooled below resume unlocks
//  "quiz": {"questions": [{"q","choices":[..],"answer": index | "text": "typed"}]}
//  "beams": {"grid": ["..>../.."], "target": [x,y]}  '/' '\' mirrors, '#' wall, emitter '>' '<' '^' 'v'; trace the beam
//  "suits": {name: {"hits": 1, "time": 0}}   a body change for a time or until hit
//  "sit": {"radius": 1.5}                 sit at the nearest seat; stand up again
//  "bribe": {"base": 50, "per_heat": 25, "chance": 0.8}  pay an NPC to look away; failure keeps the money
//  "instrument": {"songs": [{"name","notes":"CDE","effect"}]}  notes typed in order play a song
//  "dual_wield": {"cooldown": [0.4, 0.4]} a weapon per hand, each its own cooldown
//  "maze": {"w": 9, "h": 9}               a perfect maze from a seed (solvable by construction)
//  "code_lock": {"code": "1234", "tries": 3, "lock_s": 10}  enter digits; wrong tries lock it for a time
#include <nlohmann/json.hpp>
#include <string>
#include <vector>
#include <map>
#include <array>
#include <memory>
#include <glm/glm.hpp>

struct Game;
struct View;
namespace Xc {
using json = nlohmann::json;
struct Lcg { unsigned s; explicit Lcg(unsigned seed = 1) : s(seed * 2654435761u + 1) {} double r() { s = s * 1664525u + 1013904223u; return (s >> 8) / 16777216.0; } };

// spectator-camera
namespace Spectate { int next(const std::vector<bool>& alive, int cur, int dir = 1); // -1: nobody alive (free camera)
  void free_move(float p[3], const float dir[3], double dt, const json& cfg); }
// enchanting-brewing
std::string brew(const json& cfg, std::vector<std::string> items); // "" when no recipe matches
// voting-round
int tally(const std::vector<int>& ballots, int n); // seat voted out, -1 on a tie or no ballots
std::vector<int> ai_ballots(const std::vector<double>& suspicion, const std::vector<int>& voters); // each voter picks the most suspected other
// summons
struct Summons { json cfg; std::map<std::string, double> left, cd; // seconds left / cooldown left
  bool cast(const std::string& name); void step(double dt); int count(const std::string& name) const; };
// virtual-pet-care
struct Pet { json cfg; std::map<std::string, double> need; double health = 1, since = 0; explicit Pet(const json& c);
  void step(double dt); void care(const std::string& need, double amount = 0.5); std::string mood() const; };
// overheat-lockout
struct Heat { double heat = 0, rate = 0.12, cool = 0.4, resume = 0.4; bool locked = false; explicit Heat(const json& c = json::object());
  bool fire(); void step(double dt); };
// quiz-questions
struct Quiz { json qs; int at = 0, right = 0, wrong = 0; explicit Quiz(const json& c);
  bool answer(int choice); bool answer(const std::string& typed); bool done() const; };
// light-beams-mirrors
struct Beam { std::vector<std::string> g; int tx = -1, ty = -1; explicit Beam(const json& c);
  std::vector<std::pair<int, int>> trace() const; bool hits() const; void turn(int x, int y); }; // turn: flip a mirror
// power-up-suits
struct Suit { json cfg; std::string name; int hits = 0; double time = 0; void wear(const std::string& n); bool hit(); void step(double dt); };
// sit-on-seat
struct Sit { double radius = 1.5; int seat = -1; explicit Sit(const json& c = json::object());
  bool sit(const std::vector<std::array<float, 3>>& seats, const float p[3]); void stand(); };
// bribery
struct Bribe { double base = 50, per_heat = 25, chance = 0.8; explicit Bribe(const json& c = json::object());
  double cost(double heat) const; bool pay(double& wallet, double& heat, Lcg& rng) const; };
// playable-instrument
struct Instrument { json songs; std::string buf; explicit Instrument(const json& c);
  std::string play(char note); }; // the song's name when the last notes spell one
// dual-wield
struct Dual { double cd[2] = {0.4, 0.4}, t[2] = {0, 0}; explicit Dual(const json& c = json::object());
  bool fire(int hand); void step(double dt); int fire_both(); };
// maze-generator
struct Maze { int w, h; std::vector<char> open; // open[(y*w+x)*2]: right wall open, +1: down wall open
  Maze(int w, int h, unsigned seed); bool linked(int x, int y, int dir) const; bool solvable() const; };
// code-locks
struct CodeLock { std::string code, typed; int tries = 3, wrong = 0; double lock_s = 10, locked = 0; bool open = false; explicit CodeLock(const json& c);
  void digit(char d); void step(double dt); };
}
// The running game's part (extras_c_game.cpp): one XcWorld per Game, built by load_record from the keys present (null:
// none), stepped by the play step. Verbs (keys, the auto-player or a trigger call Xc::act) change state and tell the
// game's ears an event named after the mechanic ("brewed", "vote_out", "summoned", "pet_mood", "overheat", "quiz",
// "beam_hit", "suit", "sat", "bribed", "song", "dual", "maze", "unlocked", "spectating"); the flag store gets
// "code_open" and "song_<name>".
struct XcWorld {
  Xc::json cfg; Xc::Lcg rng{7};
  std::unique_ptr<Xc::Heat> heat; std::unique_ptr<Xc::Summons> sm; std::unique_ptr<Xc::Pet> pet; std::unique_ptr<Xc::Quiz> quiz;
  std::unique_ptr<Xc::Beam> beam; std::unique_ptr<Xc::Suit> suit; std::unique_ptr<Xc::Sit> sit; std::unique_ptr<Xc::Bribe> bribe;
  std::unique_ptr<Xc::Instrument> instr; std::unique_ptr<Xc::Dual> dual; std::unique_ptr<Xc::CodeLock> lock;
  double wallet = 200, wanted = 0; std::string mood; int watching = -1; bool solvable = false;
  // live play (Xc::steer, walking sim): the ACTIONS key, seats and suit stands from the record, the walked maze, votes, the auto-player
  bool key_was = false, hit_was = false, maze_out = false;
  int last_hp = -1, maze_at = 0, votes = 0;
  double bot_t = 0, vote_t = 0, sat_t = 0, sit_cd = 0;
  std::vector<std::array<float, 3>> seats, stands; // stands: where each suit (cfg order) is put on
  std::vector<std::array<float, 3>> maze_path;    // cell centres from the start cell to the exit
  std::string notes_left;                          // the auto-player's song, note by note
  std::vector<double> stand_t;                     // a stand is empty this many s after its suit is taken (suit "again", default 20)
};
namespace Xc {
std::shared_ptr<XcWorld> make(const json& rec);
void tick(Game& g, double dt);
// verbs (arg): brew "a,b" | vote "s0,s1,.." (AI voters' suspicion) | cast name | care need | fire | answer idx-or-text |
// turn "x,y" | wear name | hit | sit | stand | bribe | note "C" | fire_dual "0|1|both" | maze seed | digit "5" | spectate "1|-1"
std::string act(Game& g, const std::string& verb, const std::string& arg = "");
void checks(); // --sim extras_c_checks (extras_c_checks.cpp)
// Live play. fill (Game::prepare, off the render thread): the maze's floor and walls, a bench per seat, a stand per suit as
// level boxes. steer (walking sim play step): the ACTIONS panel (key "actions", F18; F1 is the shell's debug overlay), sitting, suits taking hits, walking
// the maze to its exit, vote rounds over the bots, spectating; the auto-player uses each. view: while dead, the camera
// behind the watched bot. gun_*: guns.cpp asks before a shot (overheat locks) and for the period (dual wield halves it).
json fill(json rec);
glm::vec3 steer(Game& g, glm::vec3 want, float dt);
void view(const Game& g, View& v);
bool gun_can(const Game& g);
void gun_fired(Game& g, bool first);
double gun_period(const Game& g);
std::string note(const Game& g); // the plan line's part
bool menu(const Game& g);        // the ACTIONS key is live
}
