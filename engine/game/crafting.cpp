// game/crafting.gd: the recipes, the grid, the cursor stack, the furnace and the recipe helper (its widgets are the
// screens': build, show, follow, _press, _scroll).
#include "sandbox.h"
#include "game.h"
#include <algorithm>
#include <cmath>

static Json nothing() { return Json::object(); }

// A fresh grid; the recipes.json data, normalised (every recipe gains from, at, and w/h/rows or shapeless).
void Crafting::init(Sandbox* b, const Json& data) {
  box = b;
  fuel = json_get(data, "fuel", Json::object());
  for (Json r : json_get(data, "recipes", Json::array())) {
    Json from = Json::object();
    if (r.contains("shape")) {
      std::vector<std::string> rows;
      for (auto& s : r["shape"])
        if (!strip_edges(s.get<std::string>()).empty()) rows.push_back(s);
      size_t lo = 99, hi = 0;
      for (auto& s : rows) {
        size_t first = s.find_first_not_of(' '), last = s.find_last_not_of(' ');
        lo = std::min(lo, first == std::string::npos ? s.size() : first);
        hi = std::max(hi, last == std::string::npos ? 0 : last + 1);
      }
      Json out = Json::array();
      for (auto& s : rows) out.push_back((s + "   ").substr(lo, hi - lo));
      r["rows"] = out, r["w"] = (int)(hi - lo), r["h"] = (int)rows.size();
      for (auto& s : out)
        for (char ch : s.get<std::string>())
          if (ch != ' ') {
            std::string it = r["keys"][std::string(1, ch)];
            from[it] = from.value(it, 0) + 1;
          }
      r["at"] = r["w"].get<int>() > 2 || r["h"].get<int>() > 2 ? "workbench" : "";
    } else {
      for (auto& it : r["shapeless"]) from[it.get<std::string>()] = from.value(it.get<std::string>(), 0) + 1;
      r["at"] = r["shapeless"].size() > 4 ? "workbench" : "";
    }
    r["from"] = from;
    r["n"] = (int)(r.contains("n") ? r["n"].get<double>() : 1);
    recipes.push_back(r);
  }
  for (Json r : json_get(data, "smelt", Json::array())) {
    r["from"] = {{r["in"].get<std::string>(), 1}};
    r["at"] = "furnace";
    r["n"] = (int)(r.contains("n") ? r["n"].get<double>() : 1);
    smelts.push_back(r);
  }
}

Json Crafting::all() const {
  Json a = recipes;
  for (auto& r : smelts) a.push_back(r);
  return a;
}

// ---------- matching ----------
// What the grid makes now: {} or {"make", "n"} (+ "wear" and "levels" for a repair).
Json Crafting::result() const {
  glm::ivec2 lo(9, 9), hi(-1, -1);
  std::vector<Slot> have;
  for (int y = 0; y < size; y++)
    for (int x = 0; x < size; x++) {
      const Slot& s = grid[y * 3 + x];
      if (!s.empty()) lo = glm::min(lo, glm::ivec2(x, y)), hi = glm::max(hi, glm::ivec2(x, y)), have.push_back(s);
    }
  if (have.empty()) return nothing();
  if (Json fix = _repair(have); !fix.empty()) return fix;
  int bw = hi.x - lo.x + 1, bh = hi.y - lo.y + 1;
  std::vector<std::string> names;
  for (auto& s : have) names.push_back(s.item);
  std::sort(names.begin(), names.end());
  for (auto& r : recipes) {
    if (r.contains("rows")) {
      if (r["w"].get<int>() != bw || r["h"].get<int>() != bh) continue;
      for (bool mirror : {false, true}) {
        bool ok = true;
        for (int y = 0; y < bh; y++)
          for (int x = 0; x < bw; x++) {
            char ch = r["rows"][y].get<std::string>()[mirror ? bw - 1 - x : x];
            std::string want = ch != ' ' ? r["keys"][std::string(1, ch)].get<std::string>() : "";
            if (want != grid[(lo.y + y) * 3 + lo.x + x].item) ok = false;
          }
        if (ok) return {{"make", r["make"]}, {"n", r["n"]}};
      }
    } else {
      std::vector<std::string> want = r["shapeless"].get<std::vector<std::string>>();
      std::sort(want.begin(), want.end());
      if (want == names) return {{"make", r["make"]}, {"n", r["n"]}};
    }
  }
  return nothing();
}

Json Crafting::_repair(const std::vector<Slot>& have) const {
  if (have.size() != 2 || have[0].item != have[1].item || !have[0].wear || !have[1].wear) return nothing();
  int uses = box->items.at(have[0].item).uses;
  if (*have[0].wear >= uses && *have[1].wear >= uses) return nothing();
  int wear = std::min(uses, *have[0].wear + *have[1].wear + (int)std::lround(uses * (double)json_get(box->repair, "bonus", 0.0).get<double>()));
  return {{"make", have[0].item}, {"n", 1}, {"wear", wear}, {"levels", (int)json_get(box->repair, "levels", 0).get<double>()}};
}

// Takes the result onto the cursor (all: as many as can be made, into the bag). False when nothing was made.
bool Crafting::take(bool all) {
  int made = 0;
  std::string what;
  for (;;) {
    Json out = result();
    if (out.empty() || (out.contains("levels") && box->life.level() < out["levels"].get<int>())) break;
    Slot s{out["make"].get<std::string>(), out["n"].get<int>()};
    if (out.contains("wear")) s.wear = out["wear"].get<int>();
    else if (box->items.at(s.item).uses > 0) s.wear = box->items.at(s.item).uses;
    if (all) {
      bool free = std::any_of(box->inv.begin(), box->inv.end(), [](const Slot& x) { return x.empty(); });
      if (!box->_room(s.item, s.n) || (s.wear && !free)) break;
      box->put(s);
    } else if (hand.empty() || (hand.item == s.item && !s.wear && hand.n + s.n <= box->items.at(s.item).stack)) {
      if (hand.empty()) hand = s;
      else hand.n += s.n;
    } else {
      break;
    }
    for (int i = 0; i < 9; i++)
      if (!grid[i].empty()) grid[i] = grid[i].n <= 1 || out.contains("levels") ? Slot{} : Slot{grid[i].item, grid[i].n - 1};
    std::string make = out["make"];
    if (out.contains("levels")) {
      box->life.spend_levels(out["levels"].get<int>());
      box->stats["repaired"] = box->stats.value("repaired", 0) + 1;
      char t[160];
      snprintf(t, sizeof t, "REPAIRED %s: %d OF %d USES", to_upper(Sandbox::nice(make)).c_str(), out["wear"].get<int>(), box->items.at(make).uses);
      box->tell(t);
    } else {
      box->stats["crafted"][make] = box->stats["crafted"].value(make, 0) + out["n"].get<int>();
      box->game->happened("made", Sandbox::nice(make));
    }
    made++;
    what = make;
    if (!all) break;
  }
  if (made > 0) {
    box->game->sfx(!box->items.at(what).tool.empty() ? "powerup" : "ui_select");
    std::fill(ghost.begin(), ghost.end(), "");
  }
  box->_ui_dirty = true;
  return made > 0;
}

// ---------- the cursor stack ----------
// A click on a slot of an array of slots (the bag, a chest, the grid, a furnace's three): left picks up / puts down /
// swaps a stack, right picks up half / puts down one, shift+left moves a stack; where: "bag", "chest", "grid", "furnace".
void Crafting::click(const std::string& where, std::vector<Slot>& slots, int i, int button, bool shift) {
  if (where == "furnace" && i == 2 && !slots[i].empty() &&
      (hand.empty() || (hand.item == slots[i].item && hand.n + slots[i].n <= box->items.at(hand.item).stack))) {
    if (shift) {
      box->put(slots[i]);
      if (slots[i].n <= 0) slots[i] = {};
    } else {
      hand = hand.empty() ? slots[i] : Slot{hand.item, hand.n + slots[i].n};
      slots[i] = {};
    }
    _moved();
    return;
  }
  if ((where == "furnace" && i == 2) || (where == "furnace" && i == 1 && !hand.empty() && !fuel.contains(hand.item))) {
    box->game->sfx("ui_denied");
    return;
  }
  if (shift && button == 1) {
    _shift(where, slots, i);
    return;
  }
  Slot& s = slots[i];
  int most = !s.empty() ? box->items.at(s.item).stack : 64;
  if (button == 2) {
    if (hand.empty() && !s.empty()) {
      int half = (int)ceil(s.n / 2.0);
      hand = s;
      hand.n = half;
      slots[i] = s.n == half ? Slot{} : Slot{s.item, s.n - half};
    } else if (!hand.empty() && (s.empty() || (s.item == hand.item && !s.wear && s.n < most))) {
      Slot one = hand;
      one.n = 1;
      slots[i] = s.empty() ? one : Slot{s.item, s.n + 1};
      if (--hand.n <= 0) hand = {};
    }
  } else if (!hand.empty() && !s.empty() && s.item == hand.item && !s.wear) {
    int put = std::min(hand.n, most - s.n);
    s.n += put, hand.n -= put;
    if (hand.n <= 0) hand = {};
  } else {
    std::swap(slots[i], hand);
  }
  _moved();
}

void Crafting::_moved() {
  box->_ui_dirty = true;
  box->game->sfx("ui_move");
}

// shift + left: the bag and the hotbar trade stacks; a bag slot goes into an open chest or furnace; anything else goes
// back into the bag.
void Crafting::_shift(const std::string& where, std::vector<Slot>& slots, int i) {
  Slot& s = slots[i];
  if (s.empty()) return;
  if (where == "bag" && box->chest_at != NOWHERE) {
    box->store(i);
    return;
  }
  if (where == "bag" && furnace_at != NOWHERE) {
    std::vector<Slot>& f = box->world.chests[furnace_at];
    bool smelts_it = std::any_of(smelts.begin(), smelts.end(), [&](const Json& r) { return r["in"].get<std::string>() == s.item; });
    int to = fuel.contains(s.item) && !smelts_it ? 1 : 0;
    if (f[to].empty() || (f[to].item == s.item && !s.wear)) {
      int put = f[to].empty() ? s.n : std::min(s.n, box->items.at(s.item).stack - f[to].n);
      f[to] = f[to].empty() ? Slot{s.item, put} : Slot{s.item, f[to].n + put};
      slots[i] = put == s.n ? Slot{} : Slot{s.item, s.n - put};
    }
    _moved();
    return;
  }
  if (where == "bag") { // the bag and the hotbar
    int lo = i < 9 ? 9 : 0, most = box->items.at(s.item).stack;
    for (int pass = 0; pass < 2; pass++)
      for (int j = lo; j < lo + (lo == 9 ? 27 : 9); j++) {
        Slot& o = box->inv[j];
        if (pass == 0 && !o.empty() && o.item == s.item && !s.wear && o.n < most) {
          int put = std::min(s.n, most - o.n);
          o.n += put, s.n -= put;
        } else if (pass == 1 && o.empty() && s.n > 0) {
          o = s;
          s.n = 0;
        }
      }
    if (s.n <= 0) box->inv[i] = {};
    _moved();
    return;
  }
  if (box->put(s)) slots[i] = {};
  _moved();
}

// Closing the screen: the grid and the cursor stack back into the bag, what does not fit dropped at the feet.
void Crafting::close() {
  std::vector<Slot*> all;
  for (auto& s : grid) all.push_back(&s);
  all.push_back(&hand);
  for (Slot* s : all)
    if (!s->empty() && !box->put(*s)) box->drop(s->item, s->n, box->game->player.position + glm::vec3(0, 0.5f, 0));
  for (int i = 0; i < 9; i++) grid[i] = {}, ghost[i] = "";
  hand = {};
  helper = false;
  furnace_at = NOWHERE;
  size = 2;
}

// ---------- the furnace ----------
std::vector<Slot>& Crafting::furnace(glm::ivec3 cell) {
  auto& chests = box->world.chests;
  if (!chests.count(cell)) chests[cell] = std::vector<Slot>(3); // input, fuel, result (saved with the chests)
  return chests[cell];
}

Json Crafting::smelt_of(const std::string& item) const {
  for (auto& r : smelts)
    if (r["in"].get<std::string>() == item) return r;
  return nothing();
}

// Every furnace with something in it works on, open or not: one smelt every SMELT_TIME s while there is fuel.
void Crafting::tick(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f; // Godot's physics step is the double 1/60
  for (auto& [cell, f] : box->world.chests) {
    if (f.size() != 3) continue;
    Burn& b = burn[cell];
    Json r = smelt_of(f[0].item);
    bool fits = !r.empty() && (f[2].empty() || (f[2].item == r["make"].get<std::string>() && f[2].n + r["n"].get<int>() <= box->items.at(r["make"].get<std::string>()).stack));
    if (!fits) {
      b.t = 0;
      continue;
    }
    if (b.left <= 0) {
      if (f[1].empty()) {
        b.t = 0;
        continue;
      }
      b.left += json_get(fuel, f[1].item, 0).get<double>();
      f[1] = f[1].n <= 1 ? Slot{} : Slot{f[1].item, f[1].n - 1};
    }
    b.t += delta;
    if (b.t >= SMELT_TIME) {
      b.t = 0;
      b.left -= 1;
      std::string make = r["make"];
      int n = r["n"].get<int>();
      f[0] = f[0].n <= 1 ? Slot{} : Slot{f[0].item, f[0].n - 1};
      f[2] = f[2].empty() ? Slot{make, n} : Slot{make, f[2].n + n};
      box->stats["crafted"][make] = box->stats["crafted"].value(make, 0) + n;
      box->life.add_xp(1); // smelting and cooking teach a little
    }
    if (cell == furnace_at) box->_ui_dirty = true;
  }
}

// The fuel box.craft() burns for one smelt: what is left of the last item, else one more (first in fuel order).
bool Crafting::pay_fuel() {
  if (fuel_left < 1) {
    std::string it;
    for (auto& [k, v] : fuel.items())
      if (it.empty() && box->count(k) > 0) it = k;
    if (it.empty()) return false;
    box->take(it, 1);
    fuel_left += (float)fuel[it].get<double>();
  }
  fuel_left -= 1;
  return true;
}

bool Crafting::has_fuel() const {
  if (fuel_left >= 1) return true;
  for (auto& [k, v] : fuel.items())
    if (box->count(k) > 0) return true;
  return false;
}

// ---------- the recipe helper ----------
// The recipes whose ingredients have all been seen (grid ones first, then the furnace's).
Json Crafting::known() const {
  Json out = Json::array();
  for (auto& r : all()) {
    bool ok = true;
    for (auto& [k, n] : r["from"].items()) ok = ok && seen.count(k);
    if (ok) out.push_back(r);
  }
  return out;
}

// Shows a recipe's pattern faintly in the grid (top-left); false when it needs a bigger grid or the furnace.
bool Crafting::show_ghost(const Json& r) {
  std::fill(ghost.begin(), ghost.end(), "");
  box->_ui_dirty = true;
  if (r.value("at", "") == "furnace") {
    box->tell("IN A FURNACE: " + to_upper(Sandbox::nice(r["in"].get<std::string>())) + " + FUEL");
    return false;
  }
  if ((r.contains("rows") && (r["w"].get<int>() > size || r["h"].get<int>() > size)) || (r.contains("shapeless") && (int)r["shapeless"].size() > size * size)) {
    box->tell("NEEDS A WORKBENCH (3 X 3)");
    return false;
  }
  if (r.contains("rows")) {
    for (int y = 0; y < r["h"].get<int>(); y++)
      for (int x = 0; x < r["w"].get<int>(); x++) {
        char ch = r["rows"][y].get<std::string>()[x];
        ghost[y * 3 + x] = ch != ' ' ? r["keys"][std::string(1, ch)].get<std::string>() : "";
      }
  } else {
    for (int i = 0; i < (int)r["shapeless"].size(); i++) ghost[i / size * 3 + i % size] = r["shapeless"][i].get<std::string>();
  }
  return true;
}

// The armour slot: armour on the cursor goes on (the worn suit comes onto the cursor), a click with nothing takes it off.
void Crafting::_wear() {
  if (hand.empty() || (box->items.at(hand.item).armour > 0 && hand.n == 1)) {
    std::swap(box->armour, hand);
    _moved();
  } else {
    box->game->sfx("ui_denied");
  }
}
