// Base deck_run (deckrun.h says what a record turns on). Behaviour here; numbers and names in game/deckrun.json.
#include "deckrun.h"
#include "game.h"
#include "trace.h"
#include "gd.h"
#include "log.h"
#include "ui_kit.h"
#include "world.h"
#include <functional>
#include <algorithm>
#include <cmath>
#include <random>
using nlohmann::json;

namespace {
uint64_t rnd(uint64_t& s) { // splitmix64: the same numbers on every compiler, so a seed replays
  uint64_t z = (s += 0x9e3779b97f4a7c15ull);
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull, z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
  return z ^ (z >> 31);
}
int pick(DeckRun& r, int n) { return n <= 0 ? 0 : (int)(rnd(r.seed) % (uint64_t)n); }
int range(DeckRun& r, const json& lh) { int a = lh[0], b = lh[1]; return a + pick(r, b - a + 1); }
void shuffle(DeckRun& r, std::vector<std::string>& v) { for (int i = (int)v.size() - 1; i > 0; i--) std::swap(v[i], v[pick(r, i + 1)]); }
const json& file() { static const json j = read_json(res_path("res://game/deckrun.json")); return j; } // read once at the first load
void say(DeckRun& r, const std::string& t) { r.log.push_back(t); if (r.log.size() > 3) r.log.erase(r.log.begin()); }
int st(const DeckUnit& u, const char* k) { auto it = u.st.find(k); return it == u.st.end() ? 0 : it->second; }
void add_st(DeckUnit& u, const json& m) { if (m.is_object()) for (auto& [k, n] : m.items()) u.st[k] += n.get<int>(); }
const json& node(const DeckRun& r, int i) { return r.d["map"]["nodes"][i]; }

const glm::vec4 WHITE(1), GOLD(1, 0.85f, 0.3f, 1), GREY(0.55f, 0.55f, 0.6f, 1), RED(1, 0.4f, 0.35f, 1), BLUE(0.5f, 0.75f, 1, 1), GREEN(0.5f, 0.9f, 0.5f, 1);

std::string describe(const json& c) {
  std::string t;
  auto add = [&](const std::string& s) { t += (t.empty() ? "" : ", ") + s; };
  std::string aim = c.value("aim", "foe");
  if (c.contains("dmg")) add("DEAL " + std::to_string(c["dmg"].get<int>()) + (c.value("hits", 1) > 1 ? " X" + std::to_string(c["hits"].get<int>()) : "") + (aim == "all" ? " TO ALL" : ""));
  if (c.contains("block")) add("BLOCK " + std::to_string(c["block"].get<int>()));
  if (c.contains("draw")) add("DRAW " + std::to_string(c["draw"].get<int>()));
  if (c.contains("energy")) add("+" + std::to_string(c["energy"].get<int>()) + " ENERGY");
  json ap = c.value("apply", json::object()), gn = c.value("gain", json::object());
  for (auto& [k, n] : ap.items()) add(to_upper(k) + " " + std::to_string(n.get<int>()) + (aim == "all" ? " ALL" : ""));
  for (auto& [k, n] : gn.items()) add("GAIN " + to_upper(k) + " " + std::to_string(n.get<int>()));
  if (c.contains("heal")) add("HEAL " + std::to_string(c["heal"].get<int>()));
  if (c.contains("hurt")) add("LOSE " + std::to_string(c["hurt"].get<int>()) + " HP");
  if (c.value("burn", false)) add("BURN OFF");
  if (c.value("type", "") == "power") add("LASTS THE FIGHT");
  return t;
}

// one hit's damage before block, as the rules count it (the bot previews with it too)
int calc(const DeckUnit& from, const DeckUnit& to, int dmg) {
  double d = dmg + st(from, "strength");
  if (st(from, "shaky") > 0) d = std::floor(d * 0.75);
  if (st(to, "cracked") > 0) d = std::floor(d * 1.5);
  return std::max(0, (int)d);
}

void sync(Game& g, DeckRun& r) {
  Ui::set(g, "floor", r.floor + 1), Ui::set(g, "gold", r.gold), Ui::set(g, "deck", (double)r.deck.size()), Ui::set(g, "hp", r.hero.hp);
  g.ui->goal = "Goal: go down all 16 floors of the well and silence the Drowned Bell (floor " + std::to_string(r.floor + 1) + ", health " + std::to_string(r.hero.hp) + "/" + std::to_string(r.hero.max_hp) + ")";
}

void items_on(Game& g, DeckRun& r, const std::string& when, int& extra_energy, int& extra_draw) {
  for (auto& id : r.items) {
    const json& it = r.d["items"].value(id, json::object());
    if (it.value("on", "") != when) continue;
    r.hero.block += it.value("block", 0), extra_energy += it.value("energy", 0), extra_draw += it.value("draw", 0);
    r.hero.hp = std::min(r.hero.max_hp, r.hero.hp + it.value("heal", 0)), r.gold += it.value("gold", 0);
    add_st(r.hero, it.value("gain", json()));
    for (auto& f : r.foes) if (!f.dead()) add_st(f, it.value("apply_all", json()));
  }
  (void)g;
}

void choose_move(DeckRun& r, DeckUnit& f) {
  const json& e = r.d["enemies"][f.id];
  int n = (int)e["moves"].size();
  f.last = f.move;
  if (e.value("pick", "loop") == "random" && n > 1) {
    int m = pick(r, n - 1);
    f.move = m >= f.last ? m + 1 : m; // never the same move twice running
    if (f.move >= n) f.move = 0;
  } else f.move = (f.move + 1) % n;
}

void hero_turn(Game& g, DeckRun& r, bool first) {
  r.turn++, r.hero.block = 0;
  if (int p = st(r.hero, "poison")) r.hero.hp -= p, r.hero.st["poison"] = p - 1, say(r, "POISON: YOU LOSE " + std::to_string(p));
  int ee = 0, ed = 0;
  if (first) items_on(g, r, "fight_start", ee, ed);
  items_on(g, r, "turn_start", ee, ed);
  r.energy = r.d["hero"].value("energy", 3) + ee;
  Deck::draw(r, r.d["hero"].value("hand", 5) + ed);
  r.sel = -1;
}

void over(Game& g, DeckRun& r, bool won) {
  r.mode = "over", r.won = won;
  auto& t = g.ui->mods["deck_tally"];
  if (!t) t = std::make_shared<DeckTally>();
  DeckTally& n = *static_cast<DeckTally*>(t.get());
  (won ? n.won : n.lost)++, n.floor = r.floor + 1;
  Ui::set(g, "runs_won", n.won), Ui::set(g, "runs_lost", n.lost);
  sync(g, r);
  if (g.happened) g.happened(won ? "deck_run_won" : "deck_run_lost", "");
  Ui::game_over(g, won ? "THE BELL FALLS SILENT: YOU WIN" : "YOU FELL IN THE WELL: RUN OVER");
}

void reward_panel(Game& g, DeckRun& r, int gold, const std::string& item) {
  std::vector<std::string> pool = r.d["pool"].get<std::vector<std::string>>(), offer;
  shuffle(r, pool);
  for (int i = 0; i < r.d["rewards"].value("cards", 3) && i < (int)pool.size(); i++) offer.push_back(pool[i]);
  std::string text = "GOLD +" + std::to_string(gold) + (item.empty() ? "" : "   TRINKET: " + r.d["items"][item].value("name", item)) + "\nPICK ONE CARD FOR YOUR DECK:";
  std::vector<Ui::MenuItem> its;
  for (auto& id : offer) {
    json c = Deck::card(r, id);
    its.push_back({c.value("name", id) + " (" + std::to_string(c.value("cost", 1)) + ")", ""});
    text += "\n" + c.value("name", id) + ": " + describe(c);
  }
  its.push_back({"SKIP"});
  Ui::open(g, {"VICTORY", text, its, 1, 0,
               [offer](Game& g, int i) {
                 DeckRun* r = Deck::of(g);
                 if (r && i >= 0 && i < (int)offer.size()) Deck::add_card(g, *r, offer[i]);
                 Ui::close(g);
               },
               [offer](Game& g, std::string& why) {
                 DeckRun* r = Deck::of(g);
                 int best = 0;
                 double bs = -1;
                 for (int i = 0; i < (int)offer.size(); i++) {
                   json c = Deck::card(*r, offer[i]);
                   double s = (c.value("dmg", 0) * c.value("hits", 1) * (c.value("aim", "foe") == "all" ? 1.6 : 1) + c.value("block", 0) * 0.9 + 3 * c.value("draw", 0) + 5 * c.value("energy", 0)) / (c.value("cost", 1) + 0.6);
                   json ap = c.value("apply", json::object()), gn = c.value("gain", json::object());
                   for (auto& [k, n] : ap.items()) s += n.get<int>() * 1.2;
                   for (auto& [k, n] : gn.items()) s += n.get<int>() * 2.5;
                   if (s > bs) bs = s, best = i;
                 }
                 why = "take " + Deck::card(*r, offer[best]).value("name", offer[best]) + ": the best of the three for its energy";
                 return best;
               }});
}

void win_fight(Game& g, DeckRun& r) {
  int ee = 0, ed = 0;
  items_on(g, r, "fight_end", ee, ed);
  r.fights++, Ui::set(g, "fights_won", Ui::value(g, "fights_won") + 1);
  if (r.kind == "elite") Ui::set(g, "elites_won", Ui::value(g, "elites_won") + 1);
  if (g.happened) g.happened("deck_fight_won", r.kind);
  r.hand.clear(), r.draw.clear(), r.discard.clear(), r.burned.clear(), r.foes.clear(), r.hero.st.clear(), r.hero.block = 0;
  if (r.kind == "boss") return over(g, r, true);
  r.mode = "map";
  int gold = range(r, r.d["rewards"][r.kind == "elite" ? "elite_gold" : "gold"]);
  r.gold += gold;
  std::string item;
  if (r.kind == "elite") {
    std::vector<std::string> left;
    for (auto& [id, v] : r.d["items"].items()) if (std::find(r.items.begin(), r.items.end(), id) == r.items.end()) left.push_back(id);
    if (!left.empty()) item = left[pick(r, (int)left.size())], r.items.push_back(item);
  }
  sync(g, r);
  reward_panel(g, r, gold, item);
}

void foes_turn(Game& g, DeckRun& r) {
  for (auto& f : r.foes) {
    if (f.dead()) continue;
    f.block = 0;
    if (int p = st(f, "poison")) f.hp -= p, f.st["poison"] = p - 1;
    if (f.dead()) { say(r, f.name + " DIES OF POISON"); continue; }
    const json& m = r.d["enemies"][f.id]["moves"][f.move];
    int lost = 0;
    for (int h = 0; h < m.value("hits", 1) && m.contains("dmg"); h++) lost += Deck::hit(r, f, r.hero, m["dmg"]);
    f.block += m.value("block", 0);
    add_st(r.hero, m.value("apply", json()));
    add_st(f, m.value("gain", json()));
    say(r, f.name + ": " + m.value("name", "?") + (m.contains("dmg") ? ", YOU LOSE " + std::to_string(lost) : ""));
    for (const char* k : {"cracked", "shaky"}) if (st(f, k) > 0) f.st[k]--;
    f.block += st(f, "plating");
    choose_move(r, f);
    if (r.hero.dead()) break;
  }
}

bool fight_done(Game& g, DeckRun& r) {
  if (r.hero.dead()) return over(g, r, false), true;
  for (auto& f : r.foes) if (!f.dead()) return false;
  win_fight(g, r);
  return true;
}

// ---------- the screen's geometry: drawing and clicks share it ----------
struct Box { float x, y, w, h; bool in(glm::vec2 p) const { return p.x >= x && p.x < x + w && p.y >= y && p.y < y + h; } };
Box card_box(int n, int i, int W) { float sp = std::min(44.0f, (W - 8.0f) / std::max(1, n)); return {4 + i * sp, 132, std::min(42.0f, sp - 2), 56}; }
Box foe_box(int n, int i) { float x = n == 1 ? 160 : 110 + i * 84; return {x + 20, 30, 40, 36}; }
Box end_box(int W) { return {W - 58.0f, 117, 54, 12}; }
Box node_box(const json& n) { return {26 + n[0].get<float>() * 32, 176 - n[1].get<float>() * 10.4f, 11, 9}; }
const char* letter(const std::string& k) { return k == "fight" ? "F" : k == "elite" ? "E" : k == "rest" ? "R" : k == "shop" ? "$" : k == "event" ? "?" : k == "chest" ? "C" : k == "boss" ? "B" : "."; }
glm::vec4 kind_col(const std::string& k) {
  return k == "elite" ? glm::vec4(0.8f, 0.3f, 0.6f, 1) : k == "rest" ? glm::vec4(0.3f, 0.7f, 0.4f, 1) : k == "shop" ? glm::vec4(0.8f, 0.7f, 0.2f, 1) : k == "event" ? glm::vec4(0.4f, 0.5f, 0.9f, 1) : k == "chest" ? glm::vec4(0.7f, 0.5f, 0.2f, 1) : k == "boss" ? glm::vec4(0.9f, 0.2f, 0.2f, 1) : glm::vec4(0.55f, 0.35f, 0.3f, 1);
}
std::string kind_name(const std::string& k) { return k == "fight" ? "A FIGHT" : k == "elite" ? "AN ELITE FIGHT (A TRINKET)" : k == "rest" ? "A REST (HEAL OR UPGRADE)" : k == "shop" ? "A SHOP" : k == "event" ? "SOMETHING ODD" : k == "chest" ? "A CHEST (A TRINKET)" : "THE BOSS"; }

std::string statuses(const DeckRun& r, const DeckUnit& u) {
  std::string t;
  for (auto& [k, n] : u.st) if (n > 0) t += (t.empty() ? "" : " ") + r.d["statuses"].value(k, json::object()).value("short", to_upper(k.substr(0, 3))) + std::to_string(n);
  return t;
}

void draw_unit(UiCanvas& cv, const DeckRun& r, const DeckUnit& u, Box b, glm::vec4 c, bool lit) {
  Ui::fill(cv, b.x, b.y, b.w, b.h, u.dead() ? glm::vec4(0.2f, 0.2f, 0.22f, 1) : c);
  if (lit) Ui::fill(cv, b.x - 1, b.y - 1, b.w + 2, 1, GOLD), Ui::fill(cv, b.x - 1, b.y + b.h, b.w + 2, 1, GOLD), Ui::fill(cv, b.x - 1, b.y, 1, b.h, GOLD), Ui::fill(cv, b.x + b.w, b.y, 1, b.h, GOLD);
  Ui::text(cv, b.x - 20, b.y - 10, u.name, WHITE, 8, 1, b.w + 40);
  if (u.dead()) return void(Ui::text(cv, b.x, b.y + 16, "DOWN", GREY, 8, 1, b.w));
  Ui::bar(cv, b.x - 4, b.y + b.h + 3, b.w + 8, 5, (float)u.hp / std::max(1, u.max_hp), {0.85f, 0.25f, 0.2f, 1});
  Ui::text(cv, b.x - 20, b.y + b.h + 10, std::to_string(u.hp) + "/" + std::to_string(u.max_hp) + (u.block ? " BLK " + std::to_string(u.block) : ""), u.block ? BLUE : WHITE, 8, 1, b.w + 40);
  Ui::text(cv, b.x - 20, b.y + b.h + 19, statuses(r, u), GREEN, 8, 1, b.w + 40);
}

void draw(const Game& g, UiCanvas& cv) {
  const DeckRun* rp = Deck::of(g);
  if (!rp) return;
  const DeckRun& r = *rp;
  std::string items;
  for (auto& id : r.items) items += " " + r.d["items"].value(id, json::object()).value("short", id);
  Ui::text(cv, 3, 2, "HP " + std::to_string(r.hero.hp) + "/" + std::to_string(r.hero.max_hp) + "  GOLD " + std::to_string(r.gold) + "  FLOOR " + std::to_string(r.floor + 1) + "/16  " + items, GOLD);
  if (r.mode == "map") {
    const json& ns = r.d["map"]["nodes"];
    std::vector<int> nx = Deck::next_rooms(r);
    for (auto& l : r.d["map"]["links"]) { // dotted lines between linked rooms
      Box a = node_box(ns[l[0].get<int>()]), b = node_box(ns[l[1].get<int>()]);
      for (int k = 1; k < 8; k++) Ui::fill(cv, a.x + 5 + (b.x - a.x) * k / 8, a.y + 4 + (b.y - a.y) * k / 8, 1, 1, GREY);
    }
    std::string hover = "PICK A LIT ROOM: YOU CLIMB FROM THE BOTTOM";
    for (int i = 0; i < (int)ns.size(); i++) {
      Box b = node_box(ns[i]);
      std::string k = ns[i][2].get<std::string>();
      bool can = std::find(nx.begin(), nx.end(), i) != nx.end(), here = i == r.at;
      Ui::fill(cv, b.x, b.y, b.w, b.h, can || here ? kind_col(k) : kind_col(k) * glm::vec4(0.45f, 0.45f, 0.45f, 1));
      if (can) Ui::fill(cv, b.x - 1, b.y - 1, b.w + 2, 1, GOLD), Ui::fill(cv, b.x - 1, b.y + b.h, b.w + 2, 1, GOLD);
      if (here) Ui::fill(cv, b.x, b.y + b.h - 2, b.w, 2, WHITE);
      Ui::text(cv, b.x, b.y, letter(k), WHITE, 8, 1, b.w);
      if (b.in(cv.pointer)) hover = std::string(letter(k)) + " = " + kind_name(k) + (can ? ": CLICK TO GO" : "");
    }
    Ui::text(cv, 3, 12, hover, WHITE);
    return;
  }
  if (r.mode != "fight") return;
  draw_unit(cv, r, r.hero, {20, 30, 30, 36}, {0.75f, 0.45f, 0.2f, 1}, false);
  for (int i = 0; i < (int)r.foes.size(); i++) {
    const DeckUnit& f = r.foes[i];
    Box b = foe_box((int)r.foes.size(), i);
    draw_unit(cv, r, f, b, r.d["enemies"][f.id].value("boss", false) ? glm::vec4(0.45f, 0.15f, 0.2f, 1) : r.d["enemies"][f.id].value("elite", false) ? glm::vec4(0.5f, 0.25f, 0.55f, 1) : glm::vec4(0.35f, 0.4f, 0.45f, 1), r.sel >= 0 && b.in(cv.pointer));
    if (!f.dead()) Ui::text(cv, b.x - 22, b.y - 20, Deck::intent(r, f), RED, 8, 1, b.w + 44);
  }
  for (int i = std::max(0, (int)r.log.size() - 2), k = 0; i < (int)r.log.size(); i++, k++) Ui::text(cv, 3, 95 + k * 8.0f, r.log[i], i + 1 == (int)r.log.size() ? WHITE : GREY);
  std::string info = r.sel >= 0 ? "PICK A FOE FOR " + Deck::card(r, r.hand[r.sel]).value("name", "") : "CLICK A CARD";
  for (int i = 0; i < (int)r.hand.size(); i++)
    if (card_box((int)r.hand.size(), i, cv.w).in(cv.pointer) || (r.sel == i)) {
      json c = Deck::card(r, r.hand[i]);
      info = (r.sel == i ? "CLICK A FOE FOR " : "") + c.value("name", "") + ": " + describe(c);
    }
  Ui::text(cv, 3, 120, "ENERGY " + std::to_string(r.energy) + "/" + std::to_string(r.d["hero"].value("energy", 3)) + "  DRAW " + std::to_string(r.draw.size()) + "  DISCARD " + std::to_string(r.discard.size()), GOLD);
  Box e = end_box(cv.w);
  Ui::fill(cv, e.x, e.y, e.w, e.h, e.in(cv.pointer) ? glm::vec4(0.6f, 0.5f, 0.2f, 1) : glm::vec4(0.4f, 0.3f, 0.15f, 1));
  Ui::text(cv, e.x, e.y + 3, "END TURN", WHITE, 8, 1, e.w);
  Ui::fill(cv, 0, 130, (float)cv.w, 1, GREY);
  for (int i = 0; i < (int)r.hand.size(); i++) {
    json c = Deck::card(r, r.hand[i]);
    Box b = card_box((int)r.hand.size(), i, cv.w);
    std::string ty = c.value("type", "attack");
    glm::vec4 col = ty == "attack" ? glm::vec4(0.5f, 0.18f, 0.15f, 1) : ty == "power" ? glm::vec4(0.2f, 0.42f, 0.2f, 1) : glm::vec4(0.18f, 0.28f, 0.5f, 1);
    bool can = c.value("cost", 1) <= r.energy;
    if (!can) col *= glm::vec4(0.5f, 0.5f, 0.5f, 1);
    float lift = (r.sel == i || b.in(cv.pointer)) ? -4.0f : 0.0f;
    if (r.sel == i) Ui::fill(cv, b.x - 1, b.y - 1 + lift, b.w + 2, b.h + 2, GOLD);
    Ui::fill(cv, b.x, b.y + lift, b.w, b.h, col);
    Ui::text(cv, b.x + 2, b.y + 2 + lift, std::to_string(c.value("cost", 1)), can ? GOLD : GREY);
    Ui::text_box(cv, b.x + 1, b.y + 12 + lift, b.w - 2, 30, c.value("name", ""));
    Ui::text(cv, b.x, b.y + 46 + lift, ty == "attack" ? "ATK" : ty == "power" ? "PWR" : "SKL", GREY, 8, 1, b.w);
  }
  Ui::text(cv, 3, 111, info, WHITE);
}

bool click(Game& g, glm::vec2 at, int w, int h) {
  DeckRun* rp = Deck::of(g);
  if (!rp || g.ai) return false;
  DeckRun& r = *rp;
  (void)h;
  if (r.mode == "map") {
    for (int i : Deck::next_rooms(r)) if (node_box(node(r, i)).in(at)) return Deck::enter(g, r, i), true;
    return true;
  }
  if (r.mode != "fight") return false;
  if (end_box(w).in(at)) return Deck::end_turn(g, r), true;
  for (int i = 0; i < (int)r.hand.size(); i++)
    if (card_box((int)r.hand.size(), i, w).in(at)) {
      json c = Deck::card(r, r.hand[i]);
      if (c.value("cost", 1) > r.energy) return say(r, "NOT ENOUGH ENERGY FOR " + c.value("name", "")), true;
      if (c.value("aim", "foe") != "foe") return Deck::play(g, r, i, -1), true;
      r.sel = r.sel == i ? -1 : i;
      return true;
    }
  for (int i = 0; i < (int)r.foes.size(); i++)
    if (r.sel >= 0 && !r.foes[i].dead() && foe_box((int)r.foes.size(), i).in(at)) return Deck::play(g, r, r.sel, i), true;
  r.sel = -1;
  return true;
}

// ---------- rooms that are panels ----------
std::vector<std::string> unique_cards(const DeckRun& r, bool upgradable) {
  std::vector<std::string> u;
  for (auto& c : r.deck) if ((!upgradable || c.back() != '+') && std::find(u.begin(), u.end(), c) == u.end()) u.push_back(c);
  return u;
}

void card_list_panel(Game& g, const std::string& title, std::vector<std::string> ids, std::function<void(Game&, DeckRun&, const std::string&)> done, std::function<int(DeckRun&, const std::vector<std::string>&)> bot) {
  DeckRun& r = *Deck::of(g);
  std::vector<Ui::MenuItem> its;
  for (auto& id : ids) its.push_back({Deck::card(r, id).value("name", id), ""});
  Ui::open(g, {title, "", its, 1, 0,
               [ids, done](Game& g, int i) {
                 DeckRun* r = Deck::of(g);
                 Ui::close(g);
                 if (r && i >= 0 && i < (int)ids.size()) done(g, *r, ids[i]);
               },
               [ids, bot](Game& g, std::string& why) {
                 int i = bot(*Deck::of(g), ids);
                 why = "choose " + Deck::card(*Deck::of(g), ids[i]).value("name", ids[i]);
                 return i;
               }});
}

double worth(const json& c) { return c.value("dmg", 0) * c.value("hits", 1) + c.value("block", 0) + 3 * c.value("draw", 0); }
void upgrade(DeckRun& r, const std::string& id) {
  auto it = std::find(r.deck.begin(), r.deck.end(), id);
  if (it != r.deck.end() && id.back() != '+') *it = id + "+", say(r, "UPGRADED " + Deck::card(r, id + "+").value("name", ""));
}
int best_upgrade(DeckRun& r, const std::vector<std::string>& ids) {
  int b = 0;
  for (int i = 0; i < (int)ids.size(); i++) if (worth(Deck::card(r, ids[i])) / (Deck::card(r, ids[i]).value("cost", 1) + 0.5) > worth(Deck::card(r, ids[b])) / (Deck::card(r, ids[b]).value("cost", 1) + 0.5)) b = i;
  return b;
}
int worst_card(DeckRun& r, const std::vector<std::string>& ids) {
  for (int i = 0; i < (int)ids.size(); i++) if (ids[i] == "poke") return i;
  return 0;
}

void rest(Game& g, DeckRun& r) {
  int ee = 0, ed = 0, before = r.hero.hp;
  int heal = (int)(r.hero.max_hp * r.d["rest"].value("heal", 0.3));
  Ui::open(g, {"A DRY LEDGE", "REST HERE, OR SHARPEN ONE CARD.", {Ui::MenuItem{"REST: HEAL " + std::to_string(heal)}, Ui::MenuItem{"UPGRADE A CARD"}}, 1, 0,
               [heal, ee, ed, before](Game& g, int i) mutable {
                 DeckRun& r = *Deck::of(g);
                 Ui::close(g);
                 if (i == 0) {
                   r.hero.hp = std::min(r.hero.max_hp, r.hero.hp + heal);
                   items_on(g, r, "rest", ee, ed);
                   r.hero.hp = std::min(r.hero.max_hp, r.hero.hp);
                   say(r, "RESTED: +" + std::to_string(r.hero.hp - before) + " HP");
                   return sync(g, r);
                 }
                 card_list_panel(g, "UPGRADE WHICH CARD?", unique_cards(r, true), [](Game& g, DeckRun& r, const std::string& id) { upgrade(r, id), sync(g, r); }, best_upgrade);
               },
               [](Game& g, std::string& why) {
                 DeckRun& r = *Deck::of(g);
                 bool low = r.hero.hp < r.hero.max_hp * 0.65;
                 why = low ? "rest: health is low (" + std::to_string(r.hero.hp) + ")" : "upgrade a card: health is fine";
                 return low ? 0 : 1;
               }});
}

void shop(Game& g, DeckRun& r, std::vector<std::string> cards, std::string item, bool removed) {
  const json& s = r.d["shop"];
  int cp = s.value("card_price", 50), ip = s.value("item_price", 140), rp = s.value("remove_price", 75);
  std::vector<Ui::MenuItem> its;
  std::string text = "GOLD " + std::to_string(r.gold);
  for (auto& c : cards) {
    json cj = Deck::card(r, c);
    its.push_back({cj.value("name", c), std::to_string(cp) + " G", "", nullptr, r.gold >= cp});
    text += "\n" + cj.value("name", c) + ": " + describe(cj);
  }
  if (!item.empty()) its.push_back({r.d["items"][item].value("name", item), std::to_string(ip) + " G", "", nullptr, r.gold >= ip}), text += "\n" + r.d["items"][item].value("name", item) + ": " + r.d["items"][item].value("text", "");
  its.push_back({"REMOVE A CARD", std::to_string(rp) + " G", "", nullptr, !removed && r.gold >= rp && r.deck.size() > 5});
  its.push_back({"LEAVE"});
  Ui::open(g, {"THE PEDDLER", text, its, 1, 0,
               [cards, item, removed, cp, ip, rp](Game& g, int i) {
                 DeckRun& r = *Deck::of(g);
                 Ui::close(g);
                 std::vector<std::string> cs = cards;
                 std::string it = item;
                 int n = (int)cs.size();
                 if (i < n) { if (r.gold >= cp) r.gold -= cp, Deck::add_card(g, r, cs[i]), cs.erase(cs.begin() + i); return shop(g, r, cs, it, removed); }
                 if (!it.empty() && i == n) { if (r.gold >= ip) r.gold -= ip, r.items.push_back(it), say(r, "BOUGHT " + r.d["items"][it].value("name", it)), it.clear(); return shop(g, r, cs, it, removed); }
                 if (i == n + (it.empty() ? 0 : 1)) {
                   if (removed || r.gold < rp) return shop(g, r, cs, it, removed);
                   return card_list_panel(g, "REMOVE WHICH CARD?", unique_cards(r, false), [cs, it, rp](Game& g, DeckRun& r, const std::string& id) {
                     auto f = std::find(r.deck.begin(), r.deck.end(), id);
                     if (f != r.deck.end()) r.deck.erase(f), r.gold -= rp, say(r, "REMOVED " + Deck::card(r, id).value("name", id));
                     sync(g, r), shop(g, r, cs, it, true);
                   }, worst_card);
                 }
                 sync(g, r); // LEAVE
               },
               [cards, item, removed, cp, ip, rp](Game& g, std::string& why) {
                 DeckRun& r = *Deck::of(g);
                 int n = (int)cards.size();
                 if (!item.empty() && r.gold >= ip) return why = "buy the trinket " + r.d["items"][item].value("name", item), n;
                 if (!removed && r.gold >= rp && std::count(r.deck.begin(), r.deck.end(), "poke") > 2) return why = "pay to remove a weak POKE", n + (item.empty() ? 0 : 1);
                 if (r.gold >= cp && n > 0 && r.deck.size() < 18) return why = "buy " + Deck::card(r, cards[0]).value("name", cards[0]), 0;
                 return why = "leave the shop: nothing worth the gold", n + (item.empty() ? 0 : 1) + 1;
               }});
  sync(g, r);
}

void event(Game& g, DeckRun& r) {
  const json& evs = r.d["events"];
  json e = evs[pick(r, (int)evs.size())];
  std::vector<Ui::MenuItem> its;
  for (auto& o : e["options"]) its.push_back({o.value("text", "?"), "", "", nullptr, r.gold + o.value("gold", 0) >= 0});
  Ui::open(g, {e.value("title", "?"), e.value("text", ""), its, 1, 0,
               [e](Game& g, int i) {
                 DeckRun& r = *Deck::of(g);
                 Ui::close(g);
                 const json& o = e["options"][i];
                 if (r.gold + o.value("gold", 0) < 0) return;
                 r.hero.hp = std::min(r.hero.max_hp, r.hero.hp + o.value("hp", 0)), r.gold += o.value("gold", 0);
                 if (o.contains("item")) {
                   std::vector<std::string> left;
                   for (auto& [id, v] : r.d["items"].items()) if (std::find(r.items.begin(), r.items.end(), id) == r.items.end()) left.push_back(id);
                   if (!left.empty()) r.items.push_back(left[pick(r, (int)left.size())]), say(r, "FOUND " + r.d["items"][r.items.back()].value("name", ""));
                 }
                 if (o.contains("card")) Deck::add_card(g, r, r.d["pool"][pick(r, (int)r.d["pool"].size())].get<std::string>());
                 if (o.contains("upgrade")) { auto u = unique_cards(r, true); if (!u.empty()) upgrade(r, u[pick(r, (int)u.size())]); }
                 if (o.contains("remove")) { auto f = std::find(r.deck.begin(), r.deck.end(), o["remove"].get<std::string>()); if (f != r.deck.end()) r.deck.erase(f), say(r, "A CARD IS GONE"); }
                 if (r.hero.dead()) return over(g, r, false);
                 sync(g, r);
               },
               [e](Game& g, std::string& why) {
                 DeckRun& r = *Deck::of(g);
                 int best = (int)e["options"].size() - 1;
                 for (int i = 0; i < (int)e["options"].size(); i++) {
                   const json& o = e["options"][i];
                   if (o.value("bot", 0) > 0 && r.gold + o.value("gold", 0) >= 0 && r.hero.hp + o.value("hp", 0) > r.hero.max_hp / 3) { best = i; break; }
                 }
                 why = "choose " + e["options"][best].value("text", "") + " (health " + std::to_string(r.hero.hp) + ")";
                 return best;
               }});
}

void chest(Game& g, DeckRun& r) {
  std::vector<std::string> left;
  for (auto& [id, v] : r.d["items"].items()) if (std::find(r.items.begin(), r.items.end(), id) == r.items.end()) left.push_back(id);
  std::string it = left.empty() ? "" : left[pick(r, (int)left.size())];
  if (!it.empty()) r.items.push_back(it);
  Ui::open(g, {"A CHEST", it.empty() ? "EMPTY." : "INSIDE: " + r.d["items"][it].value("name", it) + ": " + r.d["items"][it].value("text", ""), {Ui::MenuItem{"TAKE IT"}}, 1, 0,
               [](Game& g, int) { Ui::close(g), sync(g, *Deck::of(g)); }, [](Game&, std::string& why) { return why = "take the trinket", 0; }});
}

// ---------- the auto-player outside panels ----------
int bot_room(DeckRun& r, std::string& why) {
  std::vector<int> nx = Deck::next_rooms(r);
  if (nx.empty()) return -1;
  double frac = (double)r.hero.hp / r.hero.max_hp, bs = -1e9;
  int best = nx[0];
  for (int i : nx) {
    std::string k = node(r, i)[2].get<std::string>();
    double s = k == "rest" ? (frac < 0.6 ? 60 : 8) : k == "elite" ? (frac > 0.75 ? 35 : -20) : k == "fight" ? (frac > 0.4 ? 22 : 5) : k == "shop" ? (r.gold >= 100 ? 30 : 3) : k == "event" ? 15 : k == "chest" ? 50 : 100;
    if (s > bs) bs = s, best = i;
  }
  why = "go to " + kind_name(node(r, best)[2].get<std::string>()) + " (health " + std::to_string(r.hero.hp) + "/" + std::to_string(r.hero.max_hp) + ", gold " + std::to_string(r.gold) + ")";
  return best;
}

void step(Game& g, float dt) {
  DeckRun* rp = Deck::of(g);
  if (!rp || rp->mode == "over") return;
  DeckRun& r = *rp;
  sync(g, r);
  if (!g.ai || (r.bot_t += dt) < r.d.value("bot_every", 0.35)) return;
  r.bot_t = 0;
  std::string why;
  if (r.mode == "map") {
    int n = bot_room(r, why);
    if (n >= 0) Deck::enter(g, r, n);
  } else if (r.mode == "fight") Deck::bot_step(g, r, why);
  if (!why.empty()) g.ui->why = why;
}

void load(Game& g) {
  if (!g.ui || !g.rec.is_object() || !g.rec.contains("deckrun")) return;
  auto r = std::make_shared<DeckRun>();
  r->d = file().is_object() ? file() : json::object();
  json own = g.rec["deckrun"].is_object() ? g.rec["deckrun"] : json::object();
  for (auto& [k, v] : own.items()) r->d[k] = v;
  if (!r->d.contains("map") || !r->d.contains("cards")) return log_line("deckrun: game/deckrun.json is missing or has no map / cards");
  r->seed = own.contains("seed") ? own["seed"].get<uint64_t>() : Trace::hooks ? Trace::seed : (uint64_t)std::random_device{}();
  g.ui->mods["deck"] = r;
  if (DeckTally* t = Deck::tally(g)) Ui::set(g, "runs_won", t->won), Ui::set(g, "runs_lost", t->lost); // PLAY AGAIN cleared them
  Deck::start(g, *r);
}

struct Reg { Reg() { Ui::mod({load, step, draw, click}); } } reg;
} // namespace

// ---------- the rules ----------
DeckRun* Deck::of(const Game& g) {
  if (!g.ui) return nullptr;
  auto it = g.ui->mods.find("deck");
  return it == g.ui->mods.end() ? nullptr : static_cast<DeckRun*>(it->second.get());
}

DeckTally* Deck::tally(const Game& g) {
  if (!g.ui) return nullptr;
  auto it = g.ui->mods.find("deck_tally");
  return it == g.ui->mods.end() ? nullptr : static_cast<DeckTally*>(it->second.get());
}

json Deck::card(const DeckRun& r, const std::string& id) {
  bool up = !id.empty() && id.back() == '+';
  std::string base = up ? id.substr(0, id.size() - 1) : id;
  json c = r.d["cards"].value(base, json{{"name", to_upper(base)}, {"cost", 9}});
  if (!up) return c;
  if (c.contains("up")) { for (auto& [k, v] : c["up"].items()) c[k] = v; }
  else { // shortcut: one upgrade rule for every card (more damage, block, statuses); a card's own "up" wins
    if (c.contains("dmg")) c["dmg"] = c["dmg"].get<int>() + (c.value("hits", 1) > 1 ? 1 : 3);
    if (c.contains("block")) c["block"] = c["block"].get<int>() + 3;
    for (auto* k : {"apply", "gain"}) if (c.contains(k)) for (auto& [s, n] : c[k].items()) n = n.get<int>() + 1;
    if (!c.contains("dmg") && !c.contains("block") && !c.contains("apply") && !c.contains("gain") && c.value("cost", 1) > 0) c["cost"] = c["cost"].get<int>() - 1;
  }
  c["name"] = c.value("name", to_upper(base)) + "+";
  return c;
}

void Deck::start(Game& g, DeckRun& r) {
  const json& h = r.d["hero"];
  r.hero = {};
  r.hero.id = "hero", r.hero.name = h.value("name", "YOU"), r.hero.hp = r.hero.max_hp = h.value("hp", 70);
  r.gold = h.value("gold", 99), r.deck = r.d["deck"].get<std::vector<std::string>>(), r.items.clear();
  if (h.contains("item")) r.items.push_back(h["item"].get<std::string>());
  r.mode = "map", r.at = -1, r.floor = -1, r.fights = 0, r.foes.clear(), r.hand.clear(), r.draw.clear(), r.discard.clear(), r.burned.clear(), r.log.clear(), r.won = false;
  sync(g, r);
}

std::vector<int> Deck::next_rooms(const DeckRun& r) {
  std::vector<int> out;
  const json& ns = r.d["map"]["nodes"];
  if (r.at < 0) {
    for (int i = 0; i < (int)ns.size(); i++) if (ns[i][1] == 0) out.push_back(i);
    return out;
  }
  for (auto& l : r.d["map"]["links"]) if (l[0] == r.at) out.push_back(l[1].get<int>());
  return out;
}

void Deck::enter(Game& g, DeckRun& r, int n) {
  std::vector<int> nx = next_rooms(r);
  if (std::find(nx.begin(), nx.end(), n) == nx.end()) return;
  r.at = n, r.floor = node(r, n)[1].get<int>(), r.kind = node(r, n)[2].get<std::string>();
  say(r, "FLOOR " + std::to_string(r.floor + 1) + ": " + kind_name(r.kind));
  if (g.happened) g.happened("deck_room", r.kind);
  const json& f = r.d["fights"];
  if (r.kind == "fight") {
    const json& pool = f[r.floor < f.value("easy_floors", 4) ? "easy" : "hard"];
    return begin_fight(g, r, pool[pick(r, (int)pool.size())].get<std::vector<std::string>>());
  }
  if (r.kind == "elite" || r.kind == "boss") return begin_fight(g, r, f[r.kind][pick(r, (int)f[r.kind].size())].get<std::vector<std::string>>());
  if (r.kind == "rest") return rest(g, r);
  if (r.kind == "event") return event(g, r);
  if (r.kind == "chest") return chest(g, r);
  if (r.kind == "shop") {
    std::vector<std::string> pool = r.d["pool"].get<std::vector<std::string>>(), cards, left;
    shuffle(r, pool);
    for (int i = 0; i < r.d["shop"].value("cards", 3) && i < (int)pool.size(); i++) cards.push_back(pool[i]);
    for (auto& [id, v] : r.d["items"].items()) if (std::find(r.items.begin(), r.items.end(), id) == r.items.end()) left.push_back(id);
    return shop(g, r, cards, left.empty() ? "" : left[pick(r, (int)left.size())], false);
  }
}

void Deck::begin_fight(Game& g, DeckRun& r, const std::vector<std::string>& ids) {
  r.mode = "fight", r.turn = 0, r.foes.clear();
  for (auto& id : ids) {
    const json& e = r.d["enemies"][id];
    DeckUnit u;
    u.id = id, u.name = e.value("name", to_upper(id)), u.hp = u.max_hp = range(r, e["hp"]);
    u.move = e.value("pick", "loop") == "random" ? pick(r, (int)e["moves"].size()) : 0;
    r.foes.push_back(u);
  }
  r.draw = r.deck, r.hand.clear(), r.discard.clear(), r.burned.clear(), r.hero.st.clear(), r.hero.block = 0;
  shuffle(r, r.draw);
  hero_turn(g, r, true);
  sync(g, r);
}

int Deck::draw(DeckRun& r, int n) {
  int got = 0;
  for (; got < n && r.hand.size() < 10; got++) {
    if (r.draw.empty()) {
      if (r.discard.empty()) break;
      r.draw.swap(r.discard), shuffle(r, r.draw);
    }
    r.hand.push_back(r.draw.back()), r.draw.pop_back();
  }
  return got;
}

int Deck::hit(DeckRun& r, DeckUnit& from, DeckUnit& to, int dmg) {
  (void)r;
  int d = calc(from, to, dmg), soak = std::min(d, to.block);
  to.block -= soak, to.hp -= d - soak;
  return d - soak;
}

std::string Deck::intent(const DeckRun& r, const DeckUnit& u) {
  const json& m = r.d["enemies"][u.id]["moves"][u.move];
  std::string t;
  if (m.contains("dmg")) t += "ATTACK " + std::to_string(calc(u, r.hero, m["dmg"])) + (m.value("hits", 1) > 1 ? "X" + std::to_string(m["hits"].get<int>()) : "");
  if (m.contains("block")) t += std::string(t.empty() ? "" : " ") + "BLOCK";
  if (m.contains("gain")) t += std::string(t.empty() ? "" : " ") + "BUFF";
  if (m.contains("apply")) t += std::string(t.empty() ? "" : " ") + "DEBUFF";
  return t.empty() ? "?" : t;
}

void Deck::add_card(Game& g, DeckRun& r, const std::string& id) {
  r.deck.push_back(id);
  say(r, "ADDED " + card(r, id).value("name", id));
  if (g.happened) g.happened("deck_card_added", id);
  sync(g, r);
}

bool Deck::play(Game& g, DeckRun& r, int i, int foe) {
  if (r.mode != "fight" || i < 0 || i >= (int)r.hand.size()) return false;
  std::string id = r.hand[i];
  json c = card(r, id);
  std::string aim = c.value("aim", "foe");
  int cost = c.value("cost", 1);
  if (cost > r.energy) return false;
  if (aim == "foe" && (foe < 0 || foe >= (int)r.foes.size() || r.foes[foe].dead())) return false;
  r.energy -= cost, r.sel = -1;
  r.hand.erase(r.hand.begin() + i);
  std::vector<int> tg;
  if (aim == "foe") tg = {foe};
  if (aim == "all") for (int k = 0; k < (int)r.foes.size(); k++) if (!r.foes[k].dead()) tg.push_back(k);
  int dealt = 0;
  for (int t : tg) {
    for (int h = 0; h < c.value("hits", 1) && c.contains("dmg"); h++) dealt += hit(r, r.hero, r.foes[t], c["dmg"]);
    add_st(r.foes[t], c.value("apply", json()));
  }
  r.hero.block += c.value("block", 0), r.energy += c.value("energy", 0);
  add_st(r.hero, c.value("gain", json()));
  r.hero.hp = std::min(r.hero.max_hp, r.hero.hp + c.value("heal", 0)) - c.value("hurt", 0);
  draw(r, c.value("draw", 0));
  (c.value("burn", false) || c.value("type", "") == "power" ? r.burned : r.discard).push_back(id);
  say(r, "YOU: " + c.value("name", id) + (tg.size() == 1 ? " > " + r.foes[tg[0]].name : "") + (dealt ? ", " + std::to_string(dealt) + " DAMAGE" : ""));
  Ui::set(g, "cards_played", Ui::value(g, "cards_played") + 1);
  if (g.happened) g.happened("card_played", id);
  fight_done(g, r);
  return true;
}

void Deck::end_turn(Game& g, DeckRun& r) {
  if (r.mode != "fight") return;
  r.hero.block += st(r.hero, "plating");
  for (const char* k : {"cracked", "shaky"}) if (st(r.hero, k) > 0) r.hero.st[k]--;
  for (auto& c : r.hand) r.discard.push_back(c);
  r.hand.clear(), r.sel = -1;
  foes_turn(g, r);
  if (fight_done(g, r)) return;
  hero_turn(g, r, false);
  fight_done(g, r); // poison at the turn's start can end it
}

bool Deck::bot_step(Game& g, DeckRun& r, std::string& why) {
  int incoming = 0;
  for (auto& f : r.foes) {
    if (f.dead()) continue;
    const json& m = r.d["enemies"][f.id]["moves"][f.move];
    if (m.contains("dmg")) incoming += calc(f, r.hero, m["dmg"]) * m.value("hits", 1);
  }
  int need = std::max(0, incoming - r.hero.block);
  double bs = 0.5;
  int bi = -1, bt = -1;
  std::string bwhy;
  for (int i = 0; i < (int)r.hand.size(); i++) {
    json c = card(r, r.hand[i]);
    int cost = c.value("cost", 1);
    if (cost > r.energy) continue;
    std::string aim = c.value("aim", "foe");
    json ap = c.value("apply", json::object()), gn = c.value("gain", json::object());
    std::vector<int> tgs = aim == "foe" ? std::vector<int>{} : std::vector<int>{-1};
    if (aim == "foe") for (int k = 0; k < (int)r.foes.size(); k++) if (!r.foes[k].dead()) tgs.push_back(k);
    for (int t : tgs) {
      double s = 0;
      std::string w;
      std::vector<int> on;
      if (aim == "foe") on = {t};
      if (aim == "all") for (int k = 0; k < (int)r.foes.size(); k++) if (!r.foes[k].dead()) on.push_back(k);
      for (int k : on) {
        DeckUnit& f = r.foes[k];
        int d = c.contains("dmg") ? calc(r.hero, f, c["dmg"]) * c.value("hits", 1) : 0;
        if (d > 0 && d >= f.hp + f.block) s += 40 + f.hp, w = "it finishes " + f.name;
        else s += std::max(0, std::min(d - f.block, f.hp));
        for (auto& [k2, n] : ap.items()) s += k2 == "poison" ? std::min(f.hp, n.get<int>() * 2) : k2 == "cracked" ? 3.0 * n.get<int>() : 2.0 * n.get<int>();
      }
      int blk = c.value("block", 0);
      if (blk) { s += std::min(blk, need) * 1.3; if (w.empty() && need > 0) w = "it blocks " + std::to_string(std::min(blk, need)) + " of the " + std::to_string(incoming) + " coming"; }
      s += 2.5 * c.value("draw", 0) + (c.value("energy", 0) && r.hand.size() > 2 ? 4.0 : 0);
      for (auto& [k2, n] : gn.items()) s += n.get<int>() * (r.turn <= 2 ? 5.0 : 2.0);
      s -= c.value("hurt", 0) * 0.8;
      double v = s / (cost + 0.6);
      if (v > bs) bs = v, bi = i, bt = t, bwhy = w.empty() ? "it scores best for its energy" : w;
    }
  }
  if (bi < 0) {
    why = "end the turn: nothing in hand helps (energy " + std::to_string(r.energy) + ", " + std::to_string(incoming) + " damage coming)";
    end_turn(g, r);
    return true;
  }
  why = "play " + card(r, r.hand[bi]).value("name", "") + (bt >= 0 ? " on " + r.foes[bt].name : "") + ": " + bwhy;
  return play(g, r, bi, bt);
}
