// --sim deck_checks (and the end of --sim checks) for the deck_run base (deckrun.h): the rules on a seeded run (energy,
// block reset, draw and reshuffle, statuses, intents, a reward adding a card), the mouse, and bot-only runs played to
// their end on several seeds (one won, one lost). Time is stepped (1/60 s); nothing waits on the real clock.
#include "deckrun.h"
#include "screen_check.h"
using nlohmann::json;
using namespace screen_check;

namespace {
json rec(uint64_t seed, double every = 0.35) {
  json r = rec_of("deckrun", {{"seed", seed}, {"bot_every", every}});
  r["ui"]["bot_every"] = every;
  return r;
}
DeckRun& R(Game& g) { return *Deck::of(g); }
int find(const DeckRun& r, const std::string& id) { for (int i = 0; i < (int)r.hand.size(); i++) if (r.hand[i] == id) return i; return -1; }

void rules_checks() {
  auto a = open(rec(7));
  Game& g = a->g;
  DeckRun& r = R(g);
  check(r.mode == "map" && Deck::next_rooms(r).size() == 5 && r.deck.size() == 10 && r.d["pool"].size() >= 20 && r.d["items"].size() >= 8 && r.d["enemies"].size() >= 9,
        fmt("deck: a run starts on the map with 5 rooms to pick, a deck of %d, a pool of %d cards, %d trinkets and %d enemy kinds", (int)r.deck.size(), (int)r.d["pool"].size(), (int)r.d["items"].size(), (int)r.d["enemies"].size()));
  r.deck = {"poke", "poke", "poke", "poke", "poke", "brace", "brace", "brace", "brace", "soot_burst"}, r.items.clear();
  Deck::begin_fight(g, r, {"rimshell"});
  DeckUnit& f = r.foes[0];
  std::string in0 = Deck::intent(r, f);
  check(r.energy == 3 && r.hand.size() == 5 && r.draw.size() == 5 && in0 == "ATTACK 7", fmt("deck: a fight starts with 3 energy, a hand of 5, 5 left to draw, and the foe's intent shown: %s", in0.c_str()));
  int hp0 = f.hp, pk = find(r, "poke");
  if (pk < 0) r.hand[0] = "poke", pk = 0;
  bool played = Deck::play(g, r, pk, 0);
  check(played && r.energy == 2 && f.hp == hp0 - 7 && r.discard.size() == 1 && r.hand.size() == 4, fmt("deck: POKE costs 1 energy (now %d), deals 7 (%d to %d) and goes to the discard pile", r.energy, hp0, f.hp));
  f.st["cracked"] = 1, hp0 = f.hp, r.hand.push_back("poke"), r.energy = 3;
  Deck::play(g, r, (int)r.hand.size() - 1, 0);
  int cracked = hp0 - f.hp;
  r.hero.st["strength"] = 2, r.hero.st["shaky"] = 1, f.st.clear(), hp0 = f.hp, r.hand.push_back("poke");
  Deck::play(g, r, (int)r.hand.size() - 1, 0);
  int both = hp0 - f.hp;
  r.hero.st.clear();
  check(cracked == 10 && both == 6, fmt("deck: cracked takes 50%% more (7 -> %d), strength 2 with shaky deals (7 + 2) x 0.75 = %d", cracked, both));
  r.hand.push_back("brace");
  Deck::play(g, r, (int)r.hand.size() - 1, -1);
  int blk = r.hero.block, hhp = r.hero.hp;
  f.st["poison"] = 3;
  int fhp = f.hp;
  Deck::end_turn(g, r);
  std::string in1 = Deck::intent(r, f);
  check(blk == 6 && r.hero.hp == hhp - 1 && r.hero.block == 0 && f.hp == fhp - 3 && f.st["poison"] == 2 && in1 == "ATTACK 4 BLOCK" && r.turn == 2 && r.hand.size() == 5,
        fmt("deck: BRACE blocks 6 of the foe's 7 (health %d to %d), block is gone at the next turn (%d), poison 3 takes 3 and drops to 2, the foe did its shown move and now shows %s", hhp, r.hero.hp, r.hero.block, in1.c_str()));
  r.hand.clear(), r.draw.clear(), r.discard = {"poke", "brace", "poke", "brace", "poke"};
  int got = Deck::draw(r, 3);
  check(got == 3 && r.hand.size() == 3 && r.draw.size() == 2 && r.discard.empty(), "deck: an empty draw pile takes the discard pile back, shuffled, and the draw goes on");
  r.hand = {"iron_swing", "iron_swing", "iron_swing"}, r.energy = 6, f.hp = 5, f.block = 0;
  size_t deck0 = r.deck.size();
  Deck::play(g, r, 0, 0);
  bool panel = g.ui->panels.size() == 1 && g.ui->panels[0].title == "VICTORY" && g.ui->panels[0].items.size() == 4 && r.mode == "map" && Ui::value(g, "fights_won") == 1;
  g.ui->panels[0].pick(g, 0);
  check(panel && r.deck.size() == deck0 + 1 && g.ui->panels.empty(), fmt("deck: a won fight opens VICTORY with 3 cards and SKIP; picking one adds it to the deck (%d to %d cards)", (int)deck0, (int)r.deck.size()));
  g.free_all();
}

void mouse_checks() {
  auto a = open(rec(3));
  Game& g = a->g;
  DeckRun& r = R(g);
  Ui::click(g, {31, 180}, 276, 191, 1); // the bottom-left room (floor 1, a fight)
  bool in = r.mode == "fight" && r.floor == 0;
  r.hand = {"poke", "brace", "poke", "brace", "poke"}, r.energy = 3;
  int hp0 = r.foes.empty() ? 0 : r.foes[0].hp;
  float sp = std::min(44.0f, 268.0f / 5);
  Ui::click(g, {4 + sp / 2, 160}, 276, 191, 1); // card 1: POKE (needs a foe)
  int sel = r.sel;
  shot(g, "deck_run", "fight.png"); // a card picked, waiting for a foe
  glm::vec2 foe = r.foes.size() == 1 ? glm::vec2(200, 48) : glm::vec2(150, 48);
  Ui::click(g, foe, 276, 191, 1);
  bool hit = r.foes[0].hp < hp0 && r.energy == 2;
  Ui::click(g, {4 + sp / 2, 160}, 276, 191, 1); // card 1 now: BRACE (no target: played at once)
  int blk = r.hero.block;
  Ui::click(g, {276 - 31, 123}, 276, 191, 1);          // END TURN
  check(in && sel == 0 && hit && blk == 6 && r.turn == 2, fmt("deck: the mouse picks a lit room, a card then a foe (sel %d, foe hit), a block card at once (block %d) and END TURN (turn %d)", sel, blk, r.turn));
  g.free_all();
}

void bot_checks() {
  int wins = 0, deaths = 0, unfinished = 0;
  std::string floors, said;
  for (uint64_t s = 1; s <= 12 && (wins == 0 || deaths == 0 || s <= 4); s++) {
    std::filesystem::remove(user_file("achievements.json"));
    auto a = open(rec(s, 0.02), true);
    Game& g = a->g;
    int f = 0;
    auto ended = [&] { DeckTally* t = Deck::tally(g); return t && t->won + t->lost > 0; }; // PLAY AGAIN starts the next run at once
    for (; f < 60 * 900 && !ended(); f++) {
      step(g, 1.0f / 60);
      if (said.empty() && g.plan().find("Plan: play ") != std::string::npos) said = g.plan();
    }
    DeckTally* t = Deck::tally(g);
    bool won = t && t->won, done = ended();
    if (!done) unfinished++;
    else (won ? wins : deaths)++;
    floors += fmt(" seed %d: %s on floor %d, %d s;", (int)s, !done ? "unfinished" : won ? "WON" : "died", done ? t->floor : R(g).floor + 1, f / 60);
    if (s == 2) shot(g, "deck_run", "end.png");
    g.free_all();
  }
  check(wins >= 1 && deaths >= 1 && unfinished == 0, "deck: bot-only runs are played to their end, at least one won and one lost:" + floors);
  check(said.find("Goal: go down all 16 floors") != std::string::npos, "deck: the auto-player shows its goal and plan: \"" + said + "\"");
  int fr = 0;
  bool ok = false;
  std::string s2 = bot_earns(rec(5, 0.05), "/vars/fights_won", 1, "Plan: play ", 300, fr, ok, "deck_run", "fight_bot.png", 3);
  check(ok, fmt("deck: the auto-player earns \"/vars/fights_won\" 1 in %d s and says \"%s\"", fr / 60, s2.c_str()));
}
} // namespace

void Deck::checks() {
  std::filesystem::remove(user_file("achievements.json"));
  rules_checks();
  mouse_checks();
  bot_checks();
  std::filesystem::remove(user_file("achievements.json"));
}
