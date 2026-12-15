#pragma once
// Small cross-cutting mechanics (extras_a.cpp), each pure logic over a record fragment, on only with its own record key
// (absent: nothing changes). Time and random numbers are passed in, never read from the clock. Rolls use Xr (seeded xorshift).
//  "select" {"heroes":[names],"pick":0}      "carry" {"limit":20,"weights":{item:w},"default":1,"slow":0.5}
//  "customise" {"slots":{slot:[choices]}}    "damage_types" {"table":{creature:{kind:mult}}}   "wardrobe" {"slots":{slot:{item:part}}}
//  "breeding" {"grow_s":60,"baby":0.5}       "pings" {"ttl":8,"max":4}      "language" {"default":"en","text":{lang:{key:text}}}
//  "evolve" {"forms":[{"at":5,"mult":1.5}]}  "gacha" {"prizes":[{"id":"..","weight":1}],"pity":10,"pity_prize":".."}
//  "vehicle_damage" {"hp":100,"per_speed":2,"min_speed":5,"slow":0.5}   "bracket" {"entrants":[names]}
//  "dice_board" {"spaces":[{"effect":"forward|back|skip","n":2}]}   "filters" {state:{"tint":[r,g,b],"noise":0..1,"blur":0..1}}
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace Extras {
using J = nlohmann::json;
struct Xr { uint32_t s; explicit Xr(uint32_t seed = 1) : s(seed ? seed : 1) {} double next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s / 4294967296.0; } };

struct Select { std::vector<std::string> heroes; int at = 0; };           // character-select
Select select_load(const J& rec); void select_move(Select&, int dir); std::string select_pick(const Select&);

double carry_weight(const J& rec, const std::map<std::string, int>& bag); // carry-weight
bool carry_can_take(const J& rec, const std::map<std::string, int>& bag, const std::string& item, int n);
double carry_speed(const J& rec, const std::map<std::string, int>& bag);  // 1 under the limit, "slow" over it

struct Replay { std::vector<float> t, x, z; };                             // replay-ghost
void replay_rec(Replay&, float t, float x, float z); bool replay_at(const Replay&, float t, float& x, float& z);

struct Custom { std::map<std::string, int> at; };                          // character-customiser
std::string custom_cycle(const J& rec, Custom&, const std::string& slot, int dir);

struct Board { int pos = 0, laps = 0, skip = 0; };                         // board-movement-dice
std::string board_move(const J& rec, Board&, int steps);                   // the landing space's effect
int board_roll(Xr&, int sides = 6);

double damage_mult(const J& rec, const std::string& creature, const std::string& kind); // damage-types-resist

struct Baby { double age = 0; bool adult = false; std::string kind; };     // breeding-family
bool breed(const J& rec, Xr&, const std::string& a, const std::string& b, Baby& out);
void baby_grow(const J& rec, Baby&, double dt);

struct Ping { float x, z, t; std::string who; };                           // ping-markers (t = time placed)
void ping_add(const J& rec, std::vector<Ping>&, float x, float z, float now, const std::string& who);
void ping_tick(const J& rec, std::vector<Ping>&, float now);

std::string tr(const J& rec, const std::string& lang, const std::string& key);  // subtitles-language
struct Subs { std::vector<std::pair<std::string, float>> q; };
void sub_say(Subs&, const std::string& text, float now, float for_s); std::string sub_now(Subs&, float now);

int evolve_form(const J& rec, int level); double evolve_mult(const J& rec, int level);   // transform-evolve

struct Gacha { int misses = 0; };                                          // slot-machine-gacha
std::string gacha_pull(const J& rec, Gacha&, Xr&);

struct Wreck { double hp = 100; };                                         // vehicle-damage
double vehicle_crash(const J& rec, Wreck&, double speed); double vehicle_speed_cap(const J& rec, const Wreck&, double top);

struct Wear { std::map<std::string, std::string> on; };                    // wearable-cosmetics
bool wear_equip(const J& rec, Wear&, const std::string& slot, const std::string& item); std::string wear_part(const J& rec, const Wear&, const std::string& slot);

struct Bracket { std::vector<std::string> cur, nxt; int played = 0; std::map<std::string, int> points; }; // tournament-bracket
Bracket bracket_make(const J& rec);
bool bracket_result(Bracket&, const std::string& winner, const std::string& loser); // false unless they are a pair of this round
std::string bracket_champion(const Bracket&);

struct Filter { float tint[3] = {1, 1, 1}, noise = 0, blur = 0; };         // screen-filters
Filter filter_for(const J& rec, const std::string& state); void filter_apply(const Filter&, uint8_t* rgba, int w, int h, uint32_t seed);
void checks(); // --sim checks (extras_a_checks.cpp)
}
struct Game; struct Ride;
// The live state a record's extras keys make on Game (Game::ex, null when the record has none of them).
struct ExState {
  Extras::Select sel; Extras::Custom cust; Extras::Board board; int lap_said = 0; Extras::Wreck wreck; Extras::Wear wear; Extras::Bracket br; Extras::Gacha gacha;
  Extras::Xr rng{7}; Extras::Replay rep; std::vector<Extras::Ping> pings; std::vector<Extras::Baby> babies; Extras::Baby last_baby;
  std::string lang, last, form_name; int form = -1; float t = 0, crash_t = -9, gx = 0, gz = 0; bool ghost = false, ping_was = false;
};
namespace Extras {
// Game wiring (extras_a.cpp). Ui actions (menu "do"): hero next|prev|pick, custom <slot> [dir], wear <slot> <item>, roll, pull,
// tourney [<winner> <loser>] (none: the first pair, by a roll), ping, language <code>, breed <a> <b>.
void load(Game&);                                   // load_record: Game::ex from the record's keys
// ping-markers on a key ("pings": {"ttl", "max", "key": true}: the key table's "ping", Z): a mark where the view points,
// shown in the world and on the minimap (map.h blips, kind "marker"); team bots read Game::ex->pings (tactical.h)
void ping_at(Game& g, glm::vec3 at, const std::string& who);
glm::vec3 aim_point(const Game& g, float range); // where the view meets a wall or the floor (range: nothing nearer)
void tick(Game&, float delta);                      // physics: evolve, the ghost, babies growing, pings expiring
float speed(const Game&);                           // _move: carry weight and form
double hurt_mult(const Game&, const std::string& creature); // Mobs::hurt: damage types
void ride(Game&, Ride&, float speed_before);        // Rides::tick: a crash costs hp, a wreck slows
void draw(const Game&, uint8_t* px, int w, int h);  // hud_draw: the filter of the state, subtitles, the status lines
}
