#pragma once
// Base creature_collection_party: creatures made from species records, caught in wild battles, kept in a party (and
// a storage box once the party is full), met in encounters and trainer fights. The fights are the battle loop's
// (battle.h) on the effect interpreter's units; a creature's health is kept between fights.
// Record "party": {"species": {"id": {"name", "vals": {"hp": 20, "speed": 5, ...}, "skills": [def ids], "catch": 0.5}},
//   "start": ["species"], "size": 6, "box": 30, "active": 1 (creatures of the party in a fight at once),
//   "catch_item": "" (with the pack: one taken per throw, none: no CATCH),
//   "encounters": {"every": 20 (seconds of play outside a fight; 0: never), "table": [{"species", "weight": 1}]},
//   "trainers": {"id": {"name", "party": ["species"], "win": ui actions}}}
// CATCH (a wild fight only) succeeds with chance catch * (1.5 - hp / max_hp), from the effect world's seeded
// generator. A lost fight heals the party. Ui actions "encounter [species]", "trainer <id>", "heal_party", "party"
// (the party and box panel: a pick moves a creature across). Ui vars "caught", "trainers_beaten"; events "caught"
// (species), "trainer_beaten" (id). Achievement kind "/vars/caught" (and the battle's "/vars/battles_won").
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct BattleCmd;

struct PartyMon {
  std::string id, species;
  nlohmann::json vals; // hp, max_hp, speed ... as now
};

struct PartyState {
  nlohmann::json spec;
  std::vector<PartyMon> party, box;
  bool wild = false;
  std::string trainer;
  double enc_t = 0;
  int made = 0;
};

namespace Party {
void setup(Game& g); // after Abl::setup
void tick(Game& g, float dt);
PartyMon make(Game& g, const std::string& species);
void fight(Game& g, const std::vector<std::string>& foes, bool wild, const std::string& trainer = "");
void encounter(Game& g, const std::string& species = ""); // a wild fight ("": picked from the table by weight)
void trainer(Game& g, const std::string& id);
double chance(Game& g, int tgt);
double catch_score(Game& g, int tgt); // the auto-player's worth of a throw (below 0: never)
void commands(Game& g, int u, std::vector<BattleCmd>& cmds); // CATCH in a wild fight
void throw_at(Game& g, int u, int tgt);
void ended(Game& g, bool won); // the battle's end: health kept, a trainer's reward, a loss heals
} // namespace Party
