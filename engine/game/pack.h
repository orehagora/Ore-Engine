#pragma once
// Base inventory_money_shop: a slot bag, key items, a wallet and shops in the walking sim and screen mode, from the
// record's "pack" (no "pack" key: nothing changes). The block sandbox keeps its own bag; both stack with the bag_*
// rules below (the sandbox's Sandbox::count/add/take/_room call them), and a shop's rows are trades in the sandbox's
// village trade shape {"from": {item: n}, "make": item, "n": n}, with "money" standing for the wallet.
//   "pack": {"slots": 12, "stack": 9, "money": 0, "money_name": "G",
//            "items": {"tonic": {"called": "TONIC", "shape": "heart", "colours": {"a": "#e8403a"}, "price": 10, "sell": 4,
//                                "stack": 5, "key": false}},
//            "pickups": {"coin": {"money": 5}, "treasure chest": {"item": "gem", "n": 1}},  a walking sim's notable taken
//            "shops": {"stall": {"name": "MARKET STALL", "at": [6, -10], "reach": 2.5, "sells": ["tonic"],
//                                "buys": ["gem"], "prices": {"tonic": 12}}}}
// A shop with "at" opens when the body walks within its reach (walking sim); any shop opens from a ui action
// "shop <id>" (screen mode). "bag" (or the I key in a walking sim) shows the bag. Ui actions: shop <id>, bag, buy <item>,
// sell <item>, earn <n>, give <item> [n]. Ui values: "money", "item:<id>". Events: bought, sold, got (the item's id),
// so achievements "/ev/bought/<id>", "/ev/sold/<id>", "/ev/got/<id>" and "/money" count them.
// Vendor stock (walking sim with "guns" / "combat"): an item with any of these is used when bought, not bagged:
//   "gun": "<kind>" joins the carried guns (refused once carried), "ammo": {"<ammo kind>": n} fills the reserve,
//   "max_health": n raises the most health (and heals n), "upgrade": "<kind>" its next weapon level (guns.h "levels";
//   refused at the top). The auto-player buys for "/ev/bought/<id>" and "/ev/gun_level" aims; short of money it breaks
//   containers and picks up drops (physics.h, combat.h). "hud": true shows the wallet top right.
#include "sandbox.h"

int bag_count(const std::vector<Slot>& s, const std::string& item);
int bag_add(std::vector<Slot>& s, const std::string& item, int n, int stack, int uses = 0); // onto stacks, then empty slots; returns what did not fit
bool bag_take(std::vector<Slot>& s, const std::string& item, int n);                         // from the last slot back; false (nothing taken) if short
bool bag_room(const std::vector<Slot>& s, const std::string& item, int n, int stack);

struct Pack {
  nlohmann::json spec, items;
  std::vector<Slot> slots;
  double money = 0; // the one wallet: the economy base's "money" resource is this value (a double: idle-game sizes)
  std::set<std::string> keys; // key items: held once, take no slot, never sold
  std::string near_shop;      // the shop whose reach the body is in ("" none); it opens again only after leaving
  bool bag_key = false;
  Game* game = nullptr;

  double money_cap() const;
  void set_money(double amount);
  double credit(double amount);
  static void hear(Game& g);
  static void load(Game& g); // load_record: g.pack from the record's "pack" (null without one)
  std::string called(const std::string& item) const;
  int stack(const std::string& item) const;
  bool key(const std::string& item) const;
  int count(const std::string& item) const; // "money": the wallet
  int add(const std::string& item, int n);  // returns what did not fit
  bool take(const std::string& item, int n);
  bool room(const std::string& item, int n) const;
  std::string lacks(const nlohmann::json& r) const; // "" when the trade can be made now
  bool trade(Game& g, const nlohmann::json& r);
  nlohmann::json rows(const std::string& shop) const; // its buy rows, then its sell rows ("buy": true / false)
  void open_shop(Game& g, const std::string& shop);
  void open_bag(Game& g);
  void picked(Game& g, const std::string& notable); // a walking sim's notable taken or opened
  void tick(Game& g, float delta);                  // walking sim play: the shops' reach, the I key
  // the auto-player: the shop it walks to for the achievement aimed at (else `fallback`), its words, its pick in a shop
  glm::vec3 target(Game& g, glm::vec3 fallback);
  std::string plan(Game& g);
  int bot_pick(Game& g, const std::string& shop, std::string& why);
  std::string wanted(const Game& g, bool& sell) const; // the item the aim asks for ("" none; "*" any); sell: it asks to sell
  bool useful(const Game& g, const std::string& shop) const;
  bool short_of_money(const Game& g) const;  // its aim wants a buy no shop can serve yet
  bool use(Game& g, const std::string& item); // a bought vendor-stock item put to use (false: an ordinary item)
  nlohmann::json save() const;
  void restore(const nlohmann::json& j);
};
