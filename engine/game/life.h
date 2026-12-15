#pragma once
// Base npc_life_sim: people who live on their own. Each resident has needs (0..100, falling per game hour) and a mood
// from them, picks what to do from the objects round it (each object advertises what it gives), keeps a daily
// schedule on the world clock (clock.h; without one, its own hours), walks there with the path finder (paths.h), and
// has a friendship with the player (chats, gifts it likes, loves or hates, hearts). People move in (on a day, a flag,
// or once the player has enough hearts) and move out (unhappy too long, or a flag). Walking sim only (fixed levels and
// the endless world). On only with a record's "life" object (absent: nothing changes); numbers and the starter village
// default from game/life.json "defaults" / "kit" (no "people": the kit's, placed round the start), the record wins:
//   "life": {"needs": {"hunger": {"decay": 6, "start": 70}, ...},   points lost per game hour
//            "moods": [[75, "HAPPY"], [50, "FINE"], ...], "urgent": 20 (a need under it beats the schedule),
//            "speed": 1.6, "reach": 2.2, "chat_reach": 2.4, "hour_s": 25 (real s a game hour without a clock), "start_h": 8,
//            "relative": true (positions from the record's start),
//            "objects": {"well": {"at": [x, z] | [x, y, z], "glb": "res://..", "gives": {"hunger": 50}, "hours": 1, "verb": "DRINK", "users": 1}},
//            "people": {"mia": {"name": "MIA", "glb": "res://..", "home": [x, z], "needs": {need: {decay, start}},
//                       "likes": [items], "loves": [items], "hates": [items], "friend": 0,
//                       "schedule": [{"from": 9, "to": 17, "at": "<object>" | "home" | [x, z], "verb": "WORK", "gives": {"fun": 2}}],
//                       "arrives": {"day": 2} | {"flag": "f"} | {"hearts": 3} (all its keys must hold; absent: lives here),
//                       "leaves": {"below": 15, "hours": 24} | {"flag": "f"}}},
//            "friend": {"chat": 2, "gift": 3, "like": 6, "love": 12, "hate": -6, "per_heart": 10, "max": 100, "social": 30},
//            "leave": {"below": 15, "hours": 24}, "arrive_from": [18, 0] (offset from home where a newcomer appears),
//            "bot_visits": true (the auto-player chats with each resident once a day)}
// Keys: E chats with the resident in reach (a resident who is also a "talk" person talks there instead, and that talk
// counts as the chat); the key table's "gift" (Backspace) gives the item it likes best from the pack. Ui actions "gift <who>
// [item]", "befriend <who> <n>"; ui values "friend:<who>", "hearts:<who>", "mood:<who>", "need:<who>:<need>",
// "residents". Flags "lives_<who>" while living here. Events: npc_act <verb>, chat <who>, gift <who>, friend_up <who>,
// moved_in <who>, moved_out <who>; achievement kinds "/ev/friend_up", "/ev/gift", "/ev/chat", "/ev/moved_in".
#include "actor.h"
#include "paths.h"
#include <nlohmann/json.hpp>
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Arena;

struct LifeState {
  struct Person {
    std::string id, name, state = "home"; // away (not here yet), arriving, home, leaving, gone
    nlohmann::json spec;
    std::shared_ptr<Actor> body;
    glm::vec3 p{0}, home{0};
    float yaw = 0;
    bool moving = false, acted = false; // acted: its npc_act said for this action
    float walk_t = 0;                    // real seconds walking to this action (a stuck walker is put there)
    double next_h = 0;                   // game hours when a schedule or idle action is looked at again
    std::map<std::string, double> need;
    double friend_pts = 0, low_h = 0, left_h = 0; // low_h: game hours with mood under "leave.below"; left_h: hours of the action left
    int chat_day = 0, gift_day = 0;
    std::string act, verb, obj; // act: "object" | "schedule" | "idle" | "walk"; obj: the object used ("" none)
    glm::vec3 to{0};
    nlohmann::json gives;       // per game hour while doing it
    Route route;
  };
  struct Object { std::string id, verb; glm::vec3 at; nlohmann::json gives; double hours; int users; };
  nlohmann::json spec;
  std::vector<Person> people;
  std::vector<Object> objects;
  std::shared_ptr<Arena> ground; // the smooth world for the path finder (floor_at, hits); no creatures, no health
  Nav nav;
  double hours = 0, last_h = -1; // game hours since the record started
  std::string target, doing;     // the auto-player's errand: who, and its words
  float aim_t = 0;
  std::map<std::string, int> skip; // who the auto-player gave up on (the day)
  bool held_use = false, held_gift = false;
  std::vector<std::string> heard; // residents the talk base talked to this step (each a chat)
};

struct Life {
  static nlohmann::json fill(nlohmann::json rec); // prepare (off the render thread): the kit, absolute positions, objects' models
  static void setup(Game& g);                     // load_record, after Talk::setup and Clock::setup
  static void tick(Game& g, float dt);            // a walking sim play step (before the talk base's)
  static void frame(Game& g, float dt);           // every drawn frame: the bodies' clips
  static void draw(const Game& g);
  static void hud(const Game& g, uint8_t* px, int w, int h);
  static glm::vec3 aim(Game& g, glm::vec3 goal);  // the auto-player: a resident to visit first, else goal
  static std::string how(const Game& g);          // "" or the plan line's errand
  static double hour(const Game& g);
  static int day(const Game& g);
  static double mood(const LifeState::Person& p);
  static std::string mood_word(const Game& g, const LifeState::Person& p);
  static int hearts(const Game& g, const LifeState::Person& p);
  static bool chat(Game& g, const std::string& who);
  static bool gift(Game& g, const std::string& who, std::string item = ""); // "" item: the one it likes best that the pack holds
  static std::string best_gift(const Game& g, const LifeState::Person& p, int* score = nullptr);
  static nlohmann::json save(const Game& g);
  static void load(Game& g, const nlohmann::json& j);
  static nlohmann::json achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: game/life.json's added
};

void life_checks(const nlohmann::json& tmpl);                    // --sim checks (life_checks.cpp)
int life_pic(const nlohmann::json& tmpl, const std::string& out); // --sim life_pic <out.png>
