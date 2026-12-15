// Base loot_rarity_generator (loot.h): drop tables rolled with the record's seed into ordinary pack items.
#include "loot.h"
#include "run.h"
#include "achievements.h"
#include "charbuild.h"
#include "combat.h"
#include "game.h"
#include "gd.h"
#include "pack.h"
#include "progress.h"
#include "ps1.h"
#include "ui_kit.h"
using nlohmann::json;

static const json& file() {
  static const json t = read_json(res_path("res://game/loot.json")); // thread-safe once, behind the first loading screen
  return t;
}

static bool in_band(const json& d, int level) {
  json b = d.value("level", json::array({1, 999}));
  return b.is_array() && b.size() >= 2 && level >= b[0].get<int>() && level <= b[1].get<int>();
}

// the stat table's worth of a set of feeds: more damage and speed, less taken, a little for health
static double worth(const json& feeds) {
  double s = 0;
  for (auto& [k, v] : feeds.items()) s += v.get<double>() * (k == "taken" ? -1 : k == "health" ? 0.05 : 1);
  return s;
}

static std::string shade(const std::string& hex, float k) { // k > 1 lighter (towards white), else darker
  glm::vec3 c = hex_colour(hex);
  c = k > 1 ? glm::mix(c, glm::vec3(1), k - 1) : c * k;
  char b[8];
  snprintf(b, sizeof b, "#%02x%02x%02x", (int)(c.r * 255), (int)(c.g * 255), (int)(c.b * 255));
  return b;
}

static int pick(GodotRng& rng, const std::vector<double>& w) { // a weighted pick (-1: nothing to pick)
  double total = 0;
  for (double x : w) total += std::max(0.0, x);
  if (total <= 0) return -1;
  double x = rng.randd() * total;
  for (int i = 0; i < (int)w.size(); i++)
    if ((x -= std::max(0.0, w[i])) < 0) return i;
  return (int)w.size() - 1;
}

void Loot::load(Game& g) {
  g.loot = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("loot") || !g.rec["loot"].is_object() || g.box || g.rec.value("genre", "") == "Block sandbox") return;
  g.loot = std::make_shared<Loot>();
  Loot& l = *g.loot;
  l.spec = file().value("defaults", json::object());
  for (auto& [k, v] : g.rec["loot"].items()) l.spec[k] = v;
  json seed = l.spec.value("seed", g.rec.value("seed", json(1)));
  l.rng = GodotRng(seed.is_number() ? (uint64_t)seed.get<int64_t>() : 1);
  if (!g.pack) { // a rolled item lives in a pack: an empty one when the record has none
    g.pack = std::make_shared<Pack>();
    g.pack->spec = g.pack->items = json::object();
    g.pack->slots.assign(12, Slot{});
  }
}

json Loot::table(const std::string& name) const {
  json t = spec.value("tables", json::object());
  return t.contains(name) ? t[name] : t.contains("any") ? t["any"] : json();
}

std::string Loot::roll_item(Game& g, int level, const json& t) {
  json rar = spec.value("rarities", json::array()), w = t.value("weights", json::object());
  std::vector<double> rw;
  for (auto& r : rar) rw.push_back(level >= r.value("level", 1) ? w.value(r.value("id", ""), r.value("weight", 1.0)) : 0);
  json bases = spec.value("bases", json::object());
  std::vector<std::string> ids;
  for (auto& [id, b] : bases.items())
    if (in_band(b, level) && (!t.contains("bases") || std::find(t["bases"].begin(), t["bases"].end(), id) != t["bases"].end())) ids.push_back(id);
  int ri = pick(rng, rw);
  if (ri < 0 || ids.empty()) return "";
  const json r = rar[ri];
  std::string bid = ids[rng.next() % ids.size()];
  const json b = bases[bid];
  std::string slot = b.value("slot", "hand");
  json aff = spec.value("affixes", json::object()), feeds = b.value("feeds", json::object()), took = json::array();
  int n = r.contains("affixes") && r["affixes"].is_array() ? rng.range(r["affixes"][0].get<int>(), r["affixes"][1].get<int>()) : r.value("affixes", 0);
  std::string before, after;
  for (int i = 0; i < n; i++) { // distinct affixes that fit the base's slot and the item's level
    std::vector<std::string> pool;
    std::vector<double> aw;
    for (auto& [id, a] : aff.items()) {
      json s = a.value("slots", json::array());
      if (in_band(a, level) && (s.empty() || std::find(s.begin(), s.end(), slot) != s.end()) && std::find(took.begin(), took.end(), id) == took.end())
        pool.push_back(id), aw.push_back(a.value("weight", 1.0));
    }
    int k = pick(rng, aw);
    if (k < 0) break;
    const json a = aff[pool[k]];
    took.push_back(pool[k]);
    json af = a.value("feeds", json::object()); // kept: a temporary's items() would dangle
    for (auto& [f, v] : af.items()) feeds[f] = feeds.value(f, 0.0) + v.get<double>();
    (a.value("at", "before") == "after" ? after : before) += " " + a.value("called", to_upper(pool[k]));
  }
  double grow = r.value("power", 1.0) * (1 + spec.value("per_level", 0.1) * (level - 1));
  for (auto& [f, v] : feeds.items()) v = f == "health" ? (double)std::lround(v.get<double>() * grow) : std::round(v.get<double>() * grow * 100) / 100;
  std::string called = r.value("called", "") + before + " " + b.value("called", to_upper(bid)) + after;
  if (called[0] == ' ') called.erase(0, 1); // a rarity with no word (common)
  int price = (int)std::lround(b.value("price", 5.0) * grow * (1 + 0.5 * took.size()));
  std::string col = r.value("colour", "#b8b8b0"), id = bid + "#" + std::to_string(++made);
  json e = {{"called", called}, {"shape", b.value("shape", "heap")}, {"colours", {{"a", col}, {"h", shade(col, 1.5f)}, {"d", shade(col, 0.6f)}, {"b", shade(col, 0.4f)}}},
            {"stack", 1}, {"price", price}, {"sell", std::max(1, price / 3)}, {"gear", {{"slot", slot}, {"feeds", feeds}}},
            {"loot", {{"base", bid}, {"rarity", r.value("id", "")}, {"level", level}, {"affixes", took}, {"score", worth(feeds)}}}};
  g.pack->items[id] = kept[id] = e;
  return id;
}

std::vector<std::pair<std::string, int>> Loot::roll(Game& g, const std::string& name) {
  std::vector<std::pair<std::string, int>> out;
  json t = table(name);
  if (!t.is_object()) return out;
  json band = t.value("level", json::array({1, 1}));
  int lift = spec.value("follow_level", true) && g.cb ? std::max(0, g.cb->life(g).level() - 1) : 0;
  for (int i = 0; i < t.value("rolls", 1); i++)
    if (rng.randf() < t.value("chance", 1.0f))
      if (std::string id = roll_item(g, rng.range(band[0].get<int>(), band[1].get<int>()) + lift, t); !id.empty()) out.push_back({id, 1});
  if (json m = t.value("money", json()); m.is_array() && m.size() >= 2 && rng.randf() < t.value("money_chance", 1.0f))
    if (int n = rng.range(m[0].get<int>(), m[1].get<int>()); n > 0) out.push_back({"money", n});
  return out;
}

bool Loot::picked(Game& g, const std::string& item, int n) {
  if (item != "money" && !kept.contains(item)) return false;
  glm::vec3 at = g.player.position + glm::vec3(0, 1.4f, 0);
  if (item == "money") return g.pack->add("money", n), Ui::pop(g, at, "+" + std::to_string(n) + " " + g.pack->called("money")), true;
  if (g.pack->add(item, n) > 0) return Ui::pop(g, at, "BAG FULL"), true;
  g.happened("got", item), g.happened("loot", kept[item]["loot"].value("rarity", ""));
  Ui::pop(g, at + glm::vec3(0, 0.3f, 0), g.pack->called(item), glm::vec4(hex_colour(kept[item]["colours"]["a"]), 1));
  return true;
}

std::string Loot::give(Game& g, const std::string& name) {
  std::string said;
  for (auto& [id, n] : roll(g, name)) {
    picked(g, id, n);
    said += (said.empty() ? "" : ", ") + (id == "money" ? std::to_string(n) + " " + g.pack->called("money") : g.pack->called(id));
  }
  return said;
}

glm::vec4 Loot::tint(const Game&, const std::string& item) const {
  return glm::vec4(hex_colour(kept.contains(item) ? kept[item]["colours"].value("a", "#ffd040") : "#ffd040"), 1);
}

double Loot::score(const Game& g, const std::string& item) const {
  if (kept.contains(item)) return kept[item]["loot"].value("score", 0.0);
  json d = g.pack && g.pack->items.contains(item) ? g.pack->items[item] : json::object();
  return d.contains("gear") ? worth(d["gear"].value("feeds", json::object())) : 0;
}

// ---------- the auto-player ----------
void Loot::tick(Game& g, float) {
  if (!g.ai || !g.cb || !g.pack) return;
  std::map<std::string, std::string> best;
  for (auto& [id, e] : kept.items()) // the best carried rolled item a slot: worn when it beats what is on
    if (g.pack->count(id) > 0) {
      std::string s = e["gear"].value("slot", "hand");
      if (!best.count(s) || score(g, id) > score(g, best[s])) best[s] = id;
    }
  for (auto& [s, id] : best)
    if (!g.cb->gear.count(s) || (g.cb->gear[s] != id && score(g, id) > score(g, g.cb->gear[s]))) g.cb->equip(g, id);
}

glm::vec3 Loot::bot(Game& g, glm::vec3 go) {
  doing = "";
  if (!g.arena || !g.arena->doing.empty() || g.arena->life.dead) return go; // a fight or a run comes first
  glm::vec3 me = g.player.position;
  const Arena::Drop* near = nullptr;
  float best = 20;
  for (auto& d : g.arena->drops)
    if ((d.item == "money" || kept.contains(d.item)) && fabsf(d.at.y - me.y) < 3 && glm::distance(glm::vec2(d.at.x, d.at.z), glm::vec2(me.x, me.z)) < best)
      best = glm::distance(glm::vec2(d.at.x, d.at.z), glm::vec2(me.x, me.z)), near = &d;
  if (near) {
    doing = "pick up the " + (near->item == "money" ? g.pack->called("money") : g.pack->called(near->item)) + " " + std::to_string((int)best) + " m away";
    return glm::normalize(glm::vec3(near->at.x - me.x, 0, near->at.z - me.z) + glm::vec3(1e-4f, 0, 0));
  }
  std::string aim = Ach::aim(g);
  if (aim.rfind("/ev/loot", 0) != 0) return go;
  MobP prey;
  best = 60;
  for (auto& c : g.arena->mobs.live)
    if (c->mode != "dead" && !c->tame && table(c->name).is_object() && glm::distance(c->p, me) < best) best = glm::distance(c->p, me), prey = c;
  if (!prey) return doing = "no creature here drops loot: carry on", go;
  std::string want = aim.size() > 9 ? aim.substr(9) : "";
  doing = "hunt the " + replace_all(prey->name, "_", " ") + " " + std::to_string((int)best) + " m away for " + (want.empty() ? std::string("loot") : "a " + want + " drop");
  return glm::normalize(glm::vec3(prey->p.x - me.x, 0, prey->p.z - me.z) + glm::vec3(1e-4f, 0, 0));
}

// ---------- kept through a live rebuild and in continue points ----------
json Loot::save() const { return {{"rng", {rng.state, rng.inc}}, {"made", made}, {"kept", kept}}; }

void Loot::restore(Game& g, const json& j) {
  if (!j.is_object()) return;
  rng.state = j["rng"][0].get<uint64_t>(), rng.inc = j["rng"][1].get<uint64_t>(), made = j.value("made", made), kept = j.value("kept", json::object());
  if (g.pack)
    for (auto& [id, e] : kept.items()) g.pack->items[id] = e;
}

static bool loot_part = Progress::part(
    "loot", [](Game& g) { return g.loot ? g.loot->save() : json(); }, [](Game& g, const json& j, bool) { if (g.loot) g.loot->restore(g, j); });

json Loot::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("loot") || !rec["loot"].is_object() || !list.is_array() || rec.value("genre", "") == "Block sandbox") return list;
  for (const json& e : rec["loot"].value("achievements", file().value("achievements", json::array()))) list.push_back(e);
  return list;
}

static const bool registered = [] {
  (void)loot_part;
  Ui::verb("loot", [](Game& g, const std::vector<std::string>& w) { if (g.loot) g.loot->give(g, w.size() > 1 ? w[1] : "any"); },
           [](const Game& g, const std::vector<std::string>&, const std::string& aim) { return g.loot && aim.rfind("/ev/loot", 0) == 0 ? 3 : 0; });
  return true;
}();

// roguelike_run's treasure rooms (run.h): with "run" {"loot_offers": "<table>"}, three rolled items to pick from
static const bool run_offers = (Run::rewarder([](Game& g, const nlohmann::json&, uint64_t&) {
  nlohmann::json out = nlohmann::json::array();
  if (!g.loot || !g.run || !g.pack) return out;
  std::string table = g.run->cfg.value("loot_offers", "");
  nlohmann::json t = table.empty() ? nlohmann::json() : g.loot->table(table);
  if (!t.is_object()) return out;
  for (int k = 0; k < g.run->cfg.value("choose", 3); k++) {
    std::string id = g.loot->roll_item(g, std::max(1, g.run->now.value("floor", 1)), t);
    if (!id.empty()) out.push_back({{"id", "loot_" + id}, {"text", to_upper(g.pack->called(id))}, {"do", "give " + id}});
  }
  return out;
}), true);
