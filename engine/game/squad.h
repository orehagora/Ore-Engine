#pragma once
// Base squad_companions_and_revive: allies that follow, fight, heal and take simple orders, and a downed state where an
// ally or the player revives a teammate, in both worlds (the block sandbox, and a walking sim with "combat"). Allies are
// tamed Mobs (creatures.json kinds, one AI) driven here; they walk by Nav (paths.h) round walls. Numbers and the
// achievements live in game/squad.json "defaults"; a record's "squad" merges over them (absent: nothing changes):
//   "squad": {"allies": [{"kind": "wolf", "name": "REX", "at": [x, y, z] | "offset": [dx, dy, dz], "health": 20,
//                         "damage": 3, "every": 1, "reach": 1.8, "heals": false}],
//             "follow": 3.5, "guard": 10, "leash": 16, "speed": 1.3, "attack_range": 25,
//             "fight": {"damage", "every", "reach"},             an ally's hit when its entry gives none
//             "heal": {"amount": 4, "every": 6, "below": 0.6, "reach": 4},  allies with "heals": true
//             "downed": {"bleed": 25, "revive": 3, "reach": 1.8, "health": 0.3, "player": true, "allies": true}}
// Orders (key "order", H): follow -> hold (stay where you are, guard there) -> attack (the creature in front of the
// player, else the nearest) -> follow. Revive (key "revive", J, held near a downed ally). At 0 health the player is
// downed (when an ally is up): it stands, an ally walks over and revives it in `revive` s, else after `bleed` s it is
// knocked out as before. Events: squad_order <order>, downed, revived <who>, ally_down <name>, ally_lost <name>,
// healed <who> (achievement kinds /ev/revived, /ev/squad_order, /ev/healed).
#include "paths.h"
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <memory>
#include <string>
#include <vector>

struct Game;
struct Mob;
struct Mobs;

struct Squad {
  struct Ally {
    std::shared_ptr<Mob> c;
    std::string name, kind, job; // job: "" or who it goes to revive ("you" or an ally's name)
    float max = 10, damage = 2, every = 1, reach = 1.8f;
    bool heals = false, lost = false;
    double hit_t = 0, heal_t = 0, revive_t = 0; // revive_t: how far its own revive has got (while downed)
    glm::vec3 hold{0};
  };
  nlohmann::json spec;
  std::vector<Ally> allies;
  std::string order = "follow", said, doing;
  std::weak_ptr<Mob> target;                 // the attack order's creature
  bool spawned = false, me_down = false, bot_hold = false, _key_was = false;
  double me_revive = 0, said_t = 0, order_t = 0;
  Route route;                               // the walking sim's auto-player's path to a downed ally

  static void setup(Game& g);                // load_record: null without the record's "squad" (or a walking sim without "combat")
  void tick(Game& g, float dt);              // one play step, both worlds: spawning, orders, revives, bleeding out
  bool think(Mobs& m, std::shared_ptr<Mob>& c, double dt); // Mobs::_think: an ally is driven here; a melee hostile may go for an ally
  bool fall(Game& g, const std::shared_ptr<Mob>& c);       // Mobs::hurt: an ally at 0 health is downed (true), not killed
  static bool down(Game& g);                 // Survival::hurt: the player at 0 health is downed (true), not knocked out
  static bool bled(Game& g);                 // Survival::tick: the downed time ran out (true: knocked out now)
  void give(Game& g, const std::string& o, std::shared_ptr<Mob> foe = nullptr); // an order (the key, or the auto-player)
  glm::vec3 bot(Game& g, glm::vec3 want);    // the walking sim's auto-player: orders, revives a downed ally
  void bot_orders(Game& g, std::shared_ptr<Mob> foe); // both auto-players: attack what it fights, hold while it revives, else follow
  Ally* downed_near(glm::vec3 p, float radius);
  float revive_s() const;
  void draw(const Game& g, uint8_t* px, int w, int h) const; // the squad list, the order, the downed screen, the revive prompt
  nlohmann::json save() const;
  void load(Game& g, const nlohmann::json& j);

  Ally* ally_of(const Mob* c);
  void _adopt(Game& g);                      // the live tamed creatures of the allies' kinds become them (a live rebuild), the rest spawned
  bool _one(Game& g, const nlohmann::json& e, glm::vec3 off, std::vector<std::shared_ptr<Mob>>& taken); // one "allies" entry joins
  bool add(Game& g, const nlohmann::json& e);           // summons (standin.h): an "allies" entry joins during play, a new creature
  void drop(Game& g, const std::string& name);          // and goes again: its creature taken out of the world
  void _walk(Mobs& m, Mob& c, glm::vec3 to, double dt);
};

nlohmann::json squad_achievements(const nlohmann::json& rec, nlohmann::json list); // Ach::list: the squad's own (game/squad.json)
void squad_checks(const nlohmann::json& tmpl);                        // --sim checks (squad_checks.cpp, at the end)
int squad_pic(const nlohmann::json& tmpl, const std::string& out);    // --sim squad_pic <out.png>: the list and the downed screen
