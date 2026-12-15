#pragma once

#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <array>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

struct Game;
struct View;
struct ShmInput;

namespace Floodworks {
using Json = nlohmann::json;

struct Deck {
  glm::vec2 start, end;
  float depth;
  glm::vec2 motion{};
  int interval = 0;
};
float travel(const Deck& deck, int frame);

enum class Action { Use, Crank, Socket, Clamp, Sail, Boots, Fork, Breaker, Read, Take, Place, Tune, Ride, PressurePlate };
struct Fixture {
  glm::vec2 at;
  Action action;
  std::string label;
  bool timed = false;
  std::string part;
  int target = 0;
  std::vector<glm::vec2> surveys;
  std::vector<glm::vec2> alternative;
};

enum class Threat { None, Crawler, Fan, Warden, Beetle, Jack, Drum, Meter, Latch };
struct Grant {
  std::string flag;
  std::vector<std::string> needs, unless, removes;
};
struct Hazard {
  glm::vec2 low, high;
  glm::vec2 shift;
  int repeat, tell, active;
};
struct Door {
  int target;
  bool forward;
  bool spur;
  std::vector<std::string> needs;
};
struct Room {
  std::string id, brief, name;
  int district;
  float width, height;
  bool optional;
  std::vector<Deck> decks;
  std::vector<Fixture> fixtures;
  std::vector<Door> doors;
  std::vector<Grant> grants;
  std::vector<Hazard> hazards;
  Threat threat = Threat::None;
  float threat_x = 0;
  float socket_x = 0, socket_y = 0;
  float wind_left = 0, wind_right = 0;
  float water_left = 0, water_right = 0;
  float clamp_x = 0;
  bool plate = false;
  std::optional<glm::vec2> vendor;
};
glm::vec2 hazard_shift(const Hazard& hazard,int frame);
enum class Page {
  Title, Continue, NewGame, NewConfirm, Loading, Opening, Tutorial, Play,
  Pause, Map, Inventory, Journal, Keys, Settings, Display, ReturnConfirm,
  Discovery, Defeat, Gate, SelectRoute, Credits, Charms, Shop
};
struct Input {
  int axis = 0, vertical = 0;
  bool jump = false, crank = false, use = false, tool = false;
};
struct State {
  Json features, speech, save, trial = Json::array();
  std::vector<Room> rooms;
  std::unordered_map<std::string, int> index;
  std::unordered_map<int, Room> west;
  std::set<std::string> flags, cleared, seen, earned;
  std::string title, route, checkpoint, note, caption, active_cue, carried;
  Page page = Page::Title, return_to = Page::Title, loading_target = Page::Opening;
  int slot = 0, room = 0, selection = 0, objective = 0, health = 5, pressure = 0, clock = 0;
  int pending_slot = 0, loading_frames = 0, achievement_frames = 0;
  std::string achievement, discovered_gear;
  int phase = 0, attack = 0, freeze = 0, stun = 0, coyote = 0, buffer = 0, pull = 0, facing = 1;
  int enemy_health = 0, enemy_hit = 0, speech_frames = 0, cue_gap = 0, idle_frames = 0, note_frames = 0, route_cursor = 0;
  int enemy_clock = 0, enemy_cycle = 0, enemy_lane = 0;
  float lure_x = 0;
  int release_failures = 0, basin_hits = 0;
  int elapsed_frames = 0, act_frames = 0;
  int movement_frames = 0, encounter_frames = 0, repair_frames = 0;
  int standing_deck = -1, dial = 0, circuit = 0;
  uint32_t observations = 0;
  float distance = 0;
  uint32_t nav = 0, mouse = 0;
  bool floor = false, line_spent = false, clamped = false, sail = false, boots = false, polarity = false, reduced_motion = false;
  bool struck = false, objective_ready = false, memory_profile = false, baited = false, sail_started = false;
  glm::vec2 p{}, v{}, enemy{};
  Input prev;
  std::vector<std::string> cue_queue;
  std::vector<Door> choices;
  bool on(const char* key) const;
  bool has(const std::string& key) const;
  bool needs(const std::vector<std::string>& need) const;
  const Room& current() const { return route == "west" && west.count(room) ? west.at(room) : rooms[room]; }
  void enter(int destination, bool from_right = false, bool revive = false);
  void recover();
  bool change_room(const Door& door);
  void step(Input input);
  Input bot() const;
  int bot_passage() const;
  Json snapshot() const;
  bool restore(const Json& data);
  void witness(const char* event, Json extra = Json::object());
};

std::shared_ptr<State> make(const Json& record);
void attach(Game& game);
void tick(Game& game);
bool escape(Game& game);
void pointer(Game& game, const ShmInput& input, bool focused);
bool draw(const Game& game, uint8_t* px, int w, int h, glm::vec2 pointer);
bool live_scene(Page page);
bool scene(const Game& game, View& view, bool inspection = false);
void render(const Game& game);
std::string plan(const Game& game);
}
