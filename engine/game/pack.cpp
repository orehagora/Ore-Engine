#include "pack.h"
#include "achievements.h"
#include "game.h"
#include "gd.h"
#include "progress.h"
#include "loot.h"
#include "ui_kit.h"
#include "combat.h"
#include "guns.h"
#include <SDL3/SDL_scancode.h>
#include <limits>
using nlohmann::json;

// ---------- the slot rules (the block sandbox's bag uses these too) ----------
int bag_count(const std::vector<Slot>& s, const std::string& item) {
  int n = 0;
  for (auto& x : s) n += x.item == item ? x.n : 0;
  return n;
}

int bag_add(std::vector<Slot>& s, const std::string& item, int n, int stack, int uses) {
  for (int pass = 0; pass < 2; pass++)
    for (size_t i = 0; i < s.size(); i++) {
      if (n <= 0) break;
      Slot was = s[i];
      if ((pass == 0 && was.item == item && was.n < stack) || (pass == 1 && was.empty())) {
        int put = std::min(n, stack - was.n);
        s[i] = {item, was.n + put};
        if (uses > 0) s[i].wear = uses; // a new tool: all its uses left
        n -= put;
      }
    }
  return n;
}

bool bag_take(std::vector<Slot>& s, const std::string& item, int n) {
  if (bag_count(s, item) < n) return false;
  for (int i = (int)s.size() - 1; i >= 0; i--)
    if (s[i].item == item && n > 0) {
      int got = std::min(n, s[i].n);
      n -= got;
      s[i] = s[i].n == got ? Slot{} : Slot{item, s[i].n - got};
    }
  return true;
}

bool bag_room(const std::vector<Slot>& s, const std::string& item, int n, int stack) {
  for (auto& x : s) n -= x.empty() ? stack : (x.item == item ? stack - x.n : 0);
  return n <= 0;
}

// ---------- the pack ----------
static json def(const Pack& p, const std::string& item) { return p.items.contains(item) && p.items[item].is_object() ? p.items[item] : json::object(); }
std::string Pack::called(const std::string& item) const { return item == "money" ? spec.value("money_name", "G") : to_upper(def(*this, item).value("called", replace_all(item, "_", " "))); }
double Pack::money_cap() const {
  if (!game) return std::numeric_limits<double>::infinity();
  const auto currency = game->rec.find("currency");
  if (currency == game->rec.end() || !currency->is_object()) return std::numeric_limits<double>::infinity();
  const auto cap = currency->find("cap");
  return cap != currency->end() && cap->is_number() ? std::max(0.0, cap->get<double>()) : std::numeric_limits<double>::infinity();
}

void Pack::set_money(double amount) {
  money = std::min(amount, money_cap());
}

double Pack::credit(double amount) {
  const double before = money;
  set_money(money + amount);
  return money - before;
}

int Pack::stack(const std::string& item) const { return def(*this, item).value("stack", spec.value("stack", 9)); }
bool Pack::key(const std::string& item) const { return def(*this, item).value("key", false); }
int Pack::count(const std::string& item) const { return item == "money" ? (int)std::min(money, 2e9) : key(item) ? (int)keys.count(item) : bag_count(slots, item); }
bool Pack::room(const std::string& item, int n) const {
  return item == "money" ? money_cap() - money >= n : key(item) || bag_room(slots, item, n, stack(item));
}

int Pack::add(const std::string& item, int n) {
  if (item == "money") return n - static_cast<int>(credit(n));
  if (key(item)) return keys.insert(item), 0;
  return bag_add(slots, item, n, stack(item));
}

bool Pack::take(const std::string& item, int n) {
  if (item == "money") return money >= n ? (money -= n, true) : false;
  if (key(item)) return keys.erase(item) > 0;
  return bag_take(slots, item, n);
}

std::string Pack::lacks(const json& r) const {
  if (game && r.value("buy", true) && !r.value("swap", false) && r["make"].is_string()) { // vendor stock that cannot be used now
    json d = def(*this, r["make"]);
    const Guns* gs = game->guns.get();
    if (d.contains("gun") && gs && std::count(gs->carry.begin(), gs->carry.end(), d["gun"].get<std::string>())) return "owned";
    if (d.contains("upgrade") && gs && !gs->can_level(d["upgrade"])) return "top level";
  }
  for (auto& [k, n] : r["from"].items())
    if (count(k) < n.get<int>()) return k == "money" ? "needs " + std::to_string(n.get<int>()) + " " + called("money") : "missing";
  return room(r["make"], r.value("n", 1)) ? "" : "no room";
}

bool Pack::trade(Game& g, const json& r) {
  if (!lacks(r).empty()) return g.sfx("ui_denied"), false;
  std::string make = r["make"];
  for (auto& [k, n] : r["from"].items()) take(k, n.get<int>());
  if (!r.value("buy", true) || !use(g, make)) add(make, r.value("n", 1));
  bool buy = r.value("buy", true);
  g.sfx(buy ? "ui_select" : "pickup_coin");
  if (buy) g.happened("bought", make), g.happened("got", make);
  else g.happened("sold", r["from"].begin().key());
  return true;
}

json Pack::rows(const std::string& shop) const {
  json s = spec.value("shops", json::object()).value(shop, json::object()), out = json::array(), prices = s.value("prices", json::object());
  for (auto& it : s.value("sells", json::array())) {
    std::string i = it;
    out.push_back({{"from", {{"money", prices.value(i, def(*this, i).value("price", 1))}}}, {"make", i}, {"n", 1}, {"buy", true}});
  }
  for (auto& it : s.value("buys", json::array()))
    if (!key(it)) {
      std::string i = it;
      out.push_back({{"from", {{i, 1}}}, {"make", "money"}, {"n", def(*this, i).value("sell", std::max(1, def(*this, i).value("price", 2) / 2))}, {"buy", false}});
    }
  for (auto& t : s.value("trades", json::array())) // barter: goods for goods, the village trade shape
    if (t.contains("from") && t.contains("make")) out.push_back({{"from", t["from"]}, {"make", t["make"]}, {"n", t.value("n", 1)}, {"buy", true}, {"swap", true}});
  return out;
}

static Ui::MenuItem item_row(const Pack& p, const std::string& item) {
  json d = def(p, item);
  Ui::MenuItem m{p.called(item), "", d.value("shape", item == "money" ? "gem" : "heap")};
  m.colours = d.value("colours", json());
  return m;
}

static std::string swap_cost(const Pack& k, const json& row) { // "2 PELT + 1 GEM"
  std::string s;
  for (auto& [i, n] : row["from"].items()) s += (s.empty() ? "" : " + ") + std::to_string(n.get<int>()) + " " + k.called(i);
  return s;
}

static void shop_items(Game& g, const std::string& shop, UiPanel& p) {
  Pack& k = *g.pack;
  json s = k.spec.value("shops", json::object()).value(shop, json::object()), r = k.rows(shop);
  p.title = to_upper(s.value("name", shop)) + "   " + Ui::num(k.money) + " " + k.called("money");
  p.items.clear();
  for (auto& row : r) {
    bool buy = row["buy"];
    std::string it = buy ? row["make"].get<std::string>() : row["from"].begin().key();
    Ui::MenuItem m = item_row(k, it);
    m.text = (buy ? "BUY " : "SELL ") + m.text + (buy ? "" : " (" + std::to_string(k.count(it)) + ")");
    if (row.value("swap", false)) m.text = "TRADE FOR " + m.text.substr(4), m.right = swap_cost(k, row);
    else m.right = (buy ? "" : "+") + std::to_string(buy ? row["from"]["money"].get<int>() : row["n"].get<int>()) + " " + k.called("money");
    m.on = k.lacks(row).empty();
    p.items.push_back(m);
  }
  p.items.push_back({"LEAVE"});
  p.sel = std::clamp(p.sel, 0, (int)p.items.size() - 1);
}

void Pack::open_shop(Game& g, const std::string& shop) {
  UiPanel p;
  p.pick = [shop](Game& g, int i) {
    json r = g.pack->rows(shop);
    if (i < (int)r.size()) g.pack->trade(g, r[i]);
    else Ui::close(g);
  };
  p.bot = [shop](Game& g, std::string& why) { return g.pack->bot_pick(g, shop, why); };
  p.refresh = [shop](Game& g, UiPanel& p) { shop_items(g, shop, p); };
  shop_items(g, shop, p);
  Ui::open(g, std::move(p));
}

static bool bag_shown(Game& g) { return g.ui && !g.ui->panels.empty() && g.ui->panels.back().title.rfind("BAG", 0) == 0; }

void Pack::open_bag(Game& g) {
  UiPanel p;
  p.cols = 4;
  p.refresh = [](Game& g, UiPanel& p) {
    Pack& k = *g.pack;
    p.title = "BAG   " + Ui::num(k.money) + " " + k.called("money");
    p.items.clear();
    for (auto& s : k.slots) {
      Ui::MenuItem m = s.empty() ? Ui::MenuItem{} : item_row(k, s.item);
      m.n = s.n;
      p.items.push_back(m);
    }
    for (auto& it : k.keys) p.items.push_back(item_row(k, it));
    p.items.push_back({"OK"});
    p.sel = std::clamp(p.sel, 0, (int)p.items.size() - 1);
  };
  p.pick = [](Game& g, int i) { if (i == (int)g.ui->panels.back().items.size() - 1) Ui::close(g); };
  p.bot = [](Game& g, std::string& why) { return why = "look in the bag and close it", (int)g.ui->panels.back().items.size() - 1; };
  p.refresh(g, p);
  Ui::open(g, std::move(p));
}

void Pack::picked(Game& g, const std::string& notable) {
  json got = spec.value("pickups", json::object()).value(notable, json());
  if (!got.is_object()) return;
  if (got.contains("loot") && g.loot) return void(g.loot->give(g, got["loot"])); // a chest rolled from a loot table (loot.h)
  std::string said;
  if (double amount = credit(got.value("money", 0.0)); amount > 0) said = "+" + Ui::num(amount) + " " + called("money");
  if (got.contains("item")) {
    std::string it = got["item"];
    int n = got.value("n", 1), left = add(it, n);
    std::string gap = said.empty() ? "" : "  ";
    if (left < n) g.happened("got", it), said += gap + "+" + std::to_string(n - left) + " " + called(it);
    else said += gap + "BAG FULL";
  }
  if (!said.empty()) Ui::pop(g, g.player.position + glm::vec3(0, 1.4f, 0), said);
}

void Pack::tick(Game& g, float) {
  bool k = !g.ai && g.held("bag");
  if (k && !bag_key) {
    if (bag_shown(g)) Ui::close(g);
    else if (!g.ui || g.ui->panels.empty()) open_bag(g);
  }
  bag_key = k;
  std::string in;
  json shops = spec.value("shops", json::object()); // kept: a temporary's items() would dangle
  for (auto& [id, s] : shops.items()) {
    json at = s.value("at", json());
    if (at.is_array() && at.size() >= 2 && glm::distance(glm::vec2(g.player.position.x, g.player.position.z), glm::vec2(at[0].get<float>(), at.back().get<float>())) < s.value("reach", 2.5f)) in = id;
  }
  // walking in opens it; the auto-player standing there opens it again once its goal has work for the shop
  if (!in.empty() && (!g.ui || g.ui->panels.empty()) && (in != near_shop || (g.ai && useful(g, in)))) open_shop(g, in);
  near_shop = in;
}

bool Pack::use(Game& g, const std::string& item) {
  json d = def(*this, item);
  bool used = false;
  if (g.guns && d.contains("gun") && g.guns->kinds.count(d["gun"].get<std::string>())) {
    std::string k = d["gun"];
    if (!std::count(g.guns->carry.begin(), g.guns->carry.end(), k)) g.guns->carry.push_back(k);
    used = true;
  }
  if (g.guns && d.contains("ammo") && d["ammo"].is_object()) {
    for (auto& [a, n] : d["ammo"].items()) g.guns->ammo[a] += n.get<int>();
    used = true;
  }
  if (g.arena && d.contains("max_health")) {
    int n = d["max_health"];
    g.arena->life.max_hp += n, g.arena->life.hp = std::min(g.arena->life.max_hp, g.arena->life.hp + n), used = true;
  }
  if (g.guns && d.contains("upgrade")) used = g.guns->level_up(d["upgrade"]) || used;
  return used;
}

// ---------- the auto-player ----------
std::string Pack::wanted(const Game& g, bool& sell) const {
  std::string aim = Ach::aim(g);
  sell = false;
  if (g.ach && aim.rfind("/ev/", 0) == 0) try { // reached since the last achievement tick (once a second): buy no more
    const json& x = g.ach->tally.at(json::json_pointer(aim.substr(3)));
    double h = 0;
    if (x.is_number()) h = x.get<double>();
    else for (auto& [k, v] : x.items()) h += v.is_number() ? v.get<double>() : 0;
    if (h >= g.ach->goal.value("n", 1.0)) return "";
  } catch (const json::exception&) { // not counted yet
  }
  if (aim.rfind("/ev/gun_level", 0) == 0) { // a weapon level: the stock that upgrades it (any gun, or the one named)
    std::string gun = aim.size() > 14 ? aim.substr(14) : "";
    for (auto& [id, d] : items.items())
      if (d.is_object() && d.contains("upgrade") && (gun.empty() || d["upgrade"] == gun) && (!g.guns || g.guns->can_level(d["upgrade"]))) return id;
    return "";
  }
  for (auto [pre, s] : {std::pair{"/ev/bought", false}, std::pair{"/ev/got", false}, std::pair{"/ev/sold", true}})
    if (aim.rfind(pre, 0) == 0) return sell = s, aim.size() > strlen(pre) + 1 ? aim.substr(strlen(pre) + 1) : "*";
  return aim == "/money" ? (sell = true, "*") : "";
}

bool Pack::useful(const Game& g, const std::string& shop) const {
  bool sell = false;
  std::string want = wanted(g, sell);
  if (want.empty()) return false;
  bool sells_it = false;
  for (auto& r : rows(shop)) {
    std::string it = r["buy"] ? r["make"].get<std::string>() : r["from"].begin().key();
    bool ok = lacks(r).empty(), mine = want == "*" || it == want;
    if (r["buy"] && !sell && mine) {
      if (ok) return true;
      sells_it = true;
    }
    if (!r["buy"] && ok && (sell ? mine : true)) return sell || sells_it || want == "*"; // something to sell: raises the money for it
  }
  return false;
}

bool Pack::short_of_money(const Game& g) const {
  bool sell = false;
  std::string want = wanted(g, sell);
  if (want.empty() || sell) return false;
  json shops = spec.value("shops", json::object());
  for (auto& [id, s] : shops.items())
    if (useful(g, id)) return false;
  for (auto& [id, s] : shops.items()) // a shop has it, too dear now
    for (auto& r : rows(id))
      if (r["buy"] && (want == "*" || r["make"] == want) && lacks(r).rfind("needs", 0) == 0) return true;
  return false;
}

glm::vec3 Pack::target(Game& g, glm::vec3 fallback) {
  json shops = spec.value("shops", json::object());
  for (auto& [id, s] : shops.items())
    if (json at = s.value("at", json()); at.is_array() && at.size() >= 2 && useful(g, id)) return {at[0].get<float>(), g.player.position.y, at.back().get<float>()};
  return fallback;
}

int Pack::bot_pick(Game& g, const std::string& shop, std::string& why) {
  bool sell = false;
  std::string want = wanted(g, sell);
  json r = rows(shop);
  int sell_row = -1;
  for (int i = 0; i < (int)r.size(); i++) {
    std::string it = r[i]["buy"] ? r[i]["make"].get<std::string>() : r[i]["from"].begin().key();
    if (!lacks(r[i]).empty() || want.empty()) continue;
    if (r[i].value("swap", false) && !sell && (want == "*" || it == want)) return why = "trade " + swap_cost(*this, r[i]) + " for " + called(it), i;
    if (r[i]["buy"] && !sell && (want == "*" || it == want)) return why = "buy " + called(it) + " for " + std::to_string(r[i]["from"]["money"].get<int>()) + " " + called("money"), i;
    if (!r[i]["buy"] && sell_row < 0 && (!sell || want == "*" || it == want)) sell_row = i;
  }
  if (sell_row >= 0 && (sell || useful(g, shop))) {
    std::string it = r[sell_row]["from"].begin().key();
    return why = "sell " + called(it) + " for " + std::to_string(r[sell_row]["n"].get<int>()) + " " + called("money") + (sell ? "" : " to afford " + (want == "*" ? std::string("a buy") : called(want))), sell_row;
  }
  return why = "nothing more to do here: leave", (int)r.size();
}

std::string Pack::plan(Game& g) {
  bool sell = false;
  std::string want = wanted(g, sell);
  if (want.empty()) return "";
  glm::vec3 p = g.player.position;
  json shops = spec.value("shops", json::object());
  for (auto& [id, s] : shops.items())
    if (json at = s.value("at", json()); at.is_array() && at.size() >= 2 && useful(g, id))
      return "walk to the " + to_lower(s.value("name", id)) + " to " + (sell ? "sell" : "buy") + (want == "*" ? std::string("") : " " + to_lower(called(want))) + ", " +
             std::to_string((int)glm::distance(glm::vec2(p.x, p.z), glm::vec2(at[0].get<float>(), at.back().get<float>()))) + " m to go";
  return sell ? "" : "pick up money for " + (want == "*" ? std::string("something to buy") : to_lower(called(want))) + " (" + Ui::num(money) + " " + called("money") + " now)";
}

// checkpoints_and_saves: the bag, key items and wallet are one of a continue point's parts (a save slot keeps them too)
static bool pack_part = Progress::part(
    "pack", [](Game& g) { return g.pack ? g.pack->save() : json(); }, [](Game& g, const json& j, bool) { if (g.pack) g.pack->restore(j); });

json Pack::save() const {
  json s = json::array(), k = json::array();
  for (auto& x : slots) s.push_back(x.empty() ? json::object() : json{{"item", x.item}, {"n", x.n}});
  for (auto& x : keys) k.push_back(x);
  return {{"slots", s}, {"money", money}, {"keys", k}, {"near", near_shop}};
}

void Pack::restore(const json& j) {
  if (!j.is_object()) return;
  set_money(j.value("money", money));
  near_shop = j.value("near", "");
  json s = j.value("slots", json::array());
  for (size_t i = 0; i < slots.size() && i < s.size(); i++) slots[i] = s[i].contains("item") ? Slot{s[i]["item"].get<std::string>(), s[i]["n"].get<int>()} : Slot{};
  keys.clear();
  for (auto& x : j.value("keys", json::array())) keys.insert(x.get<std::string>());
}

// ---------- the ui's actions and values ----------
static int serves_item(const Game& g, const std::string& item, const std::string& aim, bool sell) {
  if (!g.pack) return 0;
  bool s = false;
  std::string want = g.pack->wanted(g, s);
  return !want.empty() && s == sell && (want == "*" || want == item) ? 3 : sell && aim == "/money" ? 1 : 0;
}

static json row_for(const Pack& p, const std::string& item, bool buy) {
  json shops = p.spec.value("shops", json::object());
  for (auto& [id, s] : shops.items())
    for (auto& r : p.rows(id))
      if (r["buy"] == buy && (buy ? r["make"] == item : r["from"].contains(item))) return r;
  return nullptr;
}

static void reset(Game& g) {
  if (!g.pack) return;
  Pack& k = *g.pack;
  k.slots.assign(k.slots.size(), Slot{}), k.keys.clear(), k.near_shop = "";
  k.set_money(k.spec.value("money", 0.0));
}

static const bool registered = [] {
  Ui::verb("shop", [](Game& g, const std::vector<std::string>& w) { if (g.pack && w.size() > 1) g.pack->open_shop(g, w[1]); },
           [](const Game& g, const std::vector<std::string>& w, const std::string&) { return g.pack && w.size() > 1 && g.pack->useful(g, w[1]) ? 3 : 0; }); // over "earn" once the shop can serve
  Ui::verb("bag", [](Game& g, const std::vector<std::string>&) { if (g.pack) g.pack->open_bag(g); });
  Ui::verb("buy", [](Game& g, const std::vector<std::string>& w) { if (g.pack && w.size() > 1) if (json r = row_for(*g.pack, w[1], true); !r.is_null()) g.pack->trade(g, r); },
           [](const Game& g, const std::vector<std::string>& w, const std::string& aim) { json r = w.size() > 1 && g.pack ? row_for(*g.pack, w[1], true) : json();
             return !r.is_null() && g.pack->lacks(r).empty() ? serves_item(g, w[1], aim, false) : 0; });
  Ui::verb("sell", [](Game& g, const std::vector<std::string>& w) { if (g.pack && w.size() > 1) if (json r = row_for(*g.pack, w[1], false); !r.is_null()) g.pack->trade(g, r); },
           [](const Game& g, const std::vector<std::string>& w, const std::string& aim) { return w.size() > 1 && g.pack && g.pack->count(w[1]) > 0 ? serves_item(g, w[1], aim, true) : 0; });
  Ui::verb("earn", [](Game& g, const std::vector<std::string>& w) { if (g.pack) g.pack->credit(w.size() > 1 ? atoi(w[1].c_str()) : 1); },
           [](const Game&, const std::vector<std::string>&, const std::string& aim) { return aim == "/money" || aim.rfind("/ev/bought", 0) == 0 ? 2 : 0; });
  Ui::verb("give", [](Game& g, const std::vector<std::string>& w) { if (g.pack && w.size() > 1 && g.pack->add(w[1], w.size() > 2 ? atoi(w[2].c_str()) : 1) == 0) g.happened("got", w[1]); },
           [](const Game& g, const std::vector<std::string>& w, const std::string& aim) { return w.size() > 1 && aim == "/ev/got/" + w[1] && g.pack ? 3 : 0; });
  Ui::source([](const Game& g, const std::string& name, double& v) {
    if (!g.pack) return false;
    if (name == "money") return v = g.pack->money, true;
    if (name.rfind("item:", 0) == 0) return v = g.pack->count(name.substr(5)), true;
    return false;
  });
  Ui::on_restart(reset);
  return true;
}();

void Pack::load(Game& g) {
  (void)registered;
  g.pack = nullptr;
  const auto pack = g.rec.find("pack"), currency = g.rec.find("currency");
  const bool has_pack = pack != g.rec.end() && pack->is_object();
  const bool has_currency = currency != g.rec.end() && currency->is_object();
  if (!has_pack && !has_currency) return;
  g.pack = std::make_shared<Pack>();
  Pack& k = *g.pack;
  k.game = &g;
  k.spec = has_pack ? *pack : json::object();
  k.items = k.spec.value("items", json::object());
  k.slots.assign(std::clamp(k.spec.value("slots", 12), 1, 64), Slot{});
  if (has_currency) {
    const auto name = currency->find("name");
    if (name != currency->end() && name->is_string()) k.spec["money_name"] = *name;
  }
  k.set_money(k.spec.value("money", 0.0));
}

void Pack::hear(Game& g) {
  if (!g.pack) return;
  const auto rule = g.rec.find("currency");
  if (rule == g.rec.end() || !rule->is_object()) return;
  const auto rewards = rule->find("rewards");
  if (rewards == rule->end() || !rewards->is_object()) return;
  g.happened.add("currency", [&g, rewards = *rewards](const std::string& event, const std::string& subject) {
    if (!g.pack || g.state != "play") return;
    const auto reply = rewards.find(event);
    if (reply == rewards.end()) return;
    const nlohmann::json* amount = &*reply;
    if (reply->is_object()) {
      auto target = reply->find(subject);
      if (target == reply->end()) target = reply->find("*");
      if (target == reply->end()) return;
      amount = &*target;
    }
    if (amount->is_number() && amount->get<double>() > 0) g.pack->credit(amount->get<double>());
  });
}
