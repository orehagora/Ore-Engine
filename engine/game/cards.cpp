// Base card_deck_engine (cards.h): piles, seeded shuffles, energy, drawing and playing cards on the effect units.
#include "cards.h"
#include "abilities.h"
#include "game.h"
#include "log.h"
#include "ui_kit.h"
#include <algorithm>
using nlohmann::json;

bool Cards::owns(const Game& g, int u) { return g.cards && g.abil && u >= 0 && g.abil->w.find(g.cards->unit) == u; }

void Cards::shuffle(AbWorld& w, std::vector<std::string>& pile) { // Fisher-Yates on the world's generator: one seed, one order
  for (int i = (int)pile.size() - 1; i > 0; i--) std::swap(pile[i], pile[std::min(i, (int)(w.rand01() * (i + 1)))]);
}

// shortcut: card text {"draw": n} runs the interpreter's own draw, which does not reshuffle; turn draws here do
int Cards::draw(AbWorld& w, int u, int n) {
  auto& p = w.units[u].piles;
  int got = 0;
  for (; got < n; got++) {
    if (p["draw"].empty()) {
      if (p["discard"].empty()) break;
      p["draw"].swap(p["discard"]), shuffle(w, p["draw"]), w.log.push_back("reshuffle " + w.units[u].id);
    }
    p["hand"].push_back(p["draw"].back()), p["draw"].pop_back();
  }
  return got;
}

void Cards::begin(Game& g, int u) {
  AbWorld& w = g.abil->w;
  w.units[u].vals["energy"] = g.cards->energy;
  draw(w, u, g.cards->hand - (int)w.units[u].piles["hand"].size());
}

void Cards::end(Game& g, int u) {
  auto& p = g.abil->w.units[u].piles;
  for (auto& c : p["hand"]) p["discard"].push_back(c);
  p["hand"].clear();
}

bool Cards::play(Game& g, int u, const std::string& card, int tgt) {
  AbWorld& w = g.abil->w;
  auto& hand = w.units[u].piles["hand"];
  auto it = std::find(hand.begin(), hand.end(), card);
  if (it == hand.end()) return false;
  hand.erase(it); // in play while its steps run
  if (!Abl::use(w, u, card, tgt)) return hand.push_back(card), false;
  Abl::resolve(w);
  bool gone = w.defs.contains(card) && w.defs[card].value("exhaust", false);
  w.units[u].piles[gone ? "exhaust" : "discard"].push_back(card);
  Ui::set(g, "cards_played", Ui::value(g, "cards_played") + 1);
  if (g.happened) g.happened("card_played", card);
  return true;
}

void Cards::setup(Game& g) {
  g.cards = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("cards") || !g.abil) return;
  json spec = g.rec["cards"].is_object() ? g.rec["cards"] : json::object();
  AbWorld& w = g.abil->w;
  auto c = std::make_shared<CardState>();
  c->unit = spec.value("unit", g.abil->player), c->hand = spec.value("hand", 5), c->energy = spec.value("energy", 3.0);
  int u = w.find(c->unit);
  if (u < 0) return log_line("cards: no unit %s", c->unit.c_str());
  auto& p = w.units[u].piles;
  std::vector<std::string> deck = p["skills"];
  if (spec.contains("deck")) deck = spec["deck"].get<std::vector<std::string>>();
  p["draw"] = deck, p["hand"].clear(), p["discard"].clear(), p["exhaust"].clear();
  shuffle(w, p["draw"]);
  w.units[u].vals["energy"] = c->energy;
  if (spec.contains("rewards") && spec["rewards"].is_array()) c->rewards = spec["rewards"].get<std::vector<std::string>>();
  c->remove = spec.value("remove", 0);
  g.cards = c;
  if (!c->rewards.empty()) Ui::of(g).vars["deck_size"] = (double)deck.size();
}

// deck-building: a won battle adds the next reward card to the deck (and takes out the record's "remove" weakest:
// the first card of the starting deck still in it); the next battle starts with every card shuffled back in
void Cards::won(Game& g) {
  if (!g.cards || g.cards->rewards.empty() || !g.abil) return;
  CardState& c = *g.cards;
  AbWorld& w = g.abil->w;
  int u = w.find(c.unit);
  if (u < 0) return;
  auto& p = w.units[u].piles;
  std::string card = c.rewards[c.won % c.rewards.size()];
  c.won++;
  p["discard"].push_back(card);
  if (c.remove > 0 && !g.rec["cards"].value("deck", json::array()).empty()) // the starting deck's first card still held goes
    for (auto& start : g.rec["cards"]["deck"])
      for (const char* pile : {"draw", "discard", "hand", "exhaust"})
        if (auto it = std::find(p[pile].begin(), p[pile].end(), start.get<std::string>()); c.removed < c.remove * c.won && it != p[pile].end()) p[pile].erase(it), c.removed++;
  double n = 0;
  for (const char* pile : {"draw", "discard", "hand", "exhaust"}) n += p[pile].size();
  Ui::set(g, "deck_size", n);
  if (g.happened) g.happened("card_won", card);
}

void Cards::gather(Game& g) {
  if (!g.cards || g.cards->rewards.empty() || !g.abil) return; // only a deck that is built up (old records keep their piles)
  AbWorld& w = g.abil->w;
  int u = w.find(g.cards->unit);
  if (u < 0) return;
  auto& p = w.units[u].piles;
  for (const char* pile : {"discard", "hand", "exhaust"}) p["draw"].insert(p["draw"].end(), p[pile].begin(), p[pile].end()), p[pile].clear();
  shuffle(w, p["draw"]);
}
