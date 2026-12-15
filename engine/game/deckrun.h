#pragma once
// Base deck_run: a deck-building card descent on the ui screen (screen mode). One act: a branching map of rooms
// (fight, elite, rest, shop, event, chest, boss); each fight is turn-based: energy each turn, a hand drawn from the
// draw pile (the discard shuffled back in when it runs out), block that goes at the start of your turn, statuses
// (strength, plating, poison, cracked, shaky), enemies whose next move (intent) is shown before they act. After a
// fight: gold and pick one of three cards (or skip); rests heal or upgrade a card; shops sell cards, trinkets and a
// removal; trinkets (passive items) fire at fight start, turn start, fight end or rest. Death ends the run; the boss
// won is the win. Played with the mouse (click a card, then a foe; END TURN) and by the auto-player (its goal and plan
// on the plan line).
// Numbers and names in game/deckrun.json; the record's "deckrun" keys win over it ("seed": a fixed run).
// Ui vars: fights_won, floor, gold, deck, runs_won, runs_lost, cards_played. Events: deck_fight_won, deck_card_added,
// deck_run_won, deck_run_lost. Achievement kinds "/vars/<name>". Without "deckrun" nothing changes.
#include <cstdint>
#include <map>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;

struct DeckUnit {
  std::string id, name;
  int hp = 0, max_hp = 0, block = 0, move = 0, last = -1;
  std::map<std::string, int> st; // statuses by name
  bool dead() const { return hp <= 0; }
};

struct DeckRun {
  nlohmann::json d;                  // the json with the record's keys over it
  uint64_t seed = 1;
  std::string mode = "map";          // map | fight | over (rewards, rests, shops and events are ui panels)
  DeckUnit hero;
  int gold = 0, energy = 0, at = -1, floor = -1, sel = -1, turn = 0, fights = 0;
  std::vector<std::string> deck, items, draw, hand, discard, burned;
  std::vector<DeckUnit> foes;
  std::string kind;                  // the room being played
  std::vector<std::string> log;      // the last things done
  bool won = false;
  double bot_t = 0;
};

struct DeckTally { int won = 0, lost = 0, floor = 0; }; // runs ended in this game (kept over PLAY AGAIN, which clears ui vars)

namespace Deck {
DeckRun* of(const Game& g);
DeckTally* tally(const Game& g);
void start(Game& g, DeckRun& r);                                // a new run (the same seed: the same run)
std::vector<int> next_rooms(const DeckRun& r);                  // the map nodes that can be entered now
void enter(Game& g, DeckRun& r, int node);
void begin_fight(Game& g, DeckRun& r, const std::vector<std::string>& foes);
bool play(Game& g, DeckRun& r, int card, int foe);              // a hand card on a foe (-1: none needed)
void end_turn(Game& g, DeckRun& r);                             // the hand discarded, the foes act, the next turn
int draw(DeckRun& r, int n);                                    // cards drawn (the discard shuffled back when needed)
void add_card(Game& g, DeckRun& r, const std::string& id);
nlohmann::json card(const DeckRun& r, const std::string& id);   // a deck id ("poke", "poke+": upgraded)
std::string intent(const DeckRun& r, const DeckUnit& u);        // what a foe will do next, as shown
int hit(DeckRun& r, DeckUnit& from, DeckUnit& to, int dmg);      // one hit: strength, shaky, cracked, block; health lost
bool bot_step(Game& g, DeckRun& r, std::string& why);           // one auto-player action in a fight
void checks();                                                  // --sim deck_checks
} // namespace Deck
