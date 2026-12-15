#pragma once
// Base card_deck_engine: one unit's deck as the effect interpreter's piles (abilities.h, no second effect system):
// "draw", "hand", "discard", "exhaust". Shuffles use the effect world's own seeded generator. Each turn the unit's
// "energy" is refilled and a hand is drawn; an empty draw pile takes the discard pile back, shuffled; at turn end
// the hand is discarded. A card is an effect def: its "cost" ({"energy": 1}) is paid, its "do" steps run, then it
// goes to the discard pile (or the exhaust pile with "exhaust": true). In battle (battle.h) the card unit's commands
// are its hand and END TURN, and the AI and the auto-player play cards by simulating each one.
// Record "cards": {"unit": the player's unit, "deck": [def ids] (default: its "skills"), "hand": 5, "energy": 3}.
// Ui var "cards_played"; event "card_played" (the card's id). Achievement kind "/vars/cards_played".
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

struct Game;
struct AbWorld;

struct CardState {
  std::string unit;
  int hand = 5;
  double energy = 3;
  std::vector<std::string> rewards; // deck-building: "rewards" [def ids] given in turn, one a won battle; "remove": n starting cards out a win
  int won = 0, remove = 0, removed = 0;
};

namespace Cards {
void setup(Game& g);                                  // after Abl::setup: the deck shuffled into the draw pile
bool owns(const Game& g, int u);                      // the card unit
void shuffle(AbWorld& w, std::vector<std::string>& pile);
int draw(AbWorld& w, int u, int n);                   // cards drawn (an empty draw pile takes the discard back, shuffled)
void begin(Game& g, int u);                           // turn start: energy refilled, a hand drawn
void end(Game& g, int u);                             // turn end: the hand discarded
bool play(Game& g, int u, const std::string& card, int tgt); // from the hand: paid, its steps, then discard or exhaust
void won(Game& g);                                    // a battle won: the next reward card into the deck (event card_won, ui var deck_size)
void gather(Game& g);                                 // a battle starts: with "rewards", every pile shuffled back into the draw pile
} // namespace Cards
