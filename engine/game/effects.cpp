// Status effects (effects.h): the instance list, the summed stat table, stacking, pulses, cures; then the block
// sandbox's hooks. Technique: engine/judging/technique_notes/status_effects.md (our own words and code).
#include "effects.h"
#include "game.h"
#include "library.h"
#include "sandbox.h"
#include "combat.h"
#include <cmath>

static const Json NONE = Json::object();
static const Json& at(const Json& j, const char* k) { return j.is_object() && j.contains(k) ? j[k] : NONE; }
static bool listed(const Json& a, const std::string& s) {
  if (a.is_string()) return a.get<std::string>() == s;
  if (a.is_array())
    for (auto& v : a)
      if (v.is_string() && v.get<std::string>() == s) return true;
  return false;
}
static bool cures(const FxKind& k, const std::string& tag) {
  return tag == "all" || tag == k.id || (tag == "harm" && k.harm) || std::find(k.cured_by.begin(), k.cured_by.end(), tag) != k.cured_by.end();
}

// ---------- the kinds ----------
void FxBook::add(const std::string& id, const Json& j) {
  if (!j.is_object()) return;
  FxKind k;
  k.id = id;
  k.stat = j.value("stat", ""), k.stack = j.value("stack", "refresh"), k.group = j.value("group", ""), k.tag = j.value("tag", ""), k.tint = j.value("tint", "#ffffff");
  k.hp = j.value("hp", 0.0), k.mag = j.value("mag", 0.0), k.every = std::max(1e-3, j.value("every", 1.0)), k.secs = j.value("secs", 5.0);
  k.floor = j.value("floor", 0.0), k.grow = j.value("grow", 0.0), k.then_immune = j.value("then_immune", 0.0);
  k.max_stacks = std::max(1, j.value("max_stacks", 1));
  k.pct = j.value("pct", false), k.harm = j.value("harm", false), k.flames = j.value("flames", false);
  for (auto& c : at(j, "cured_by"))
    if (c.is_string()) k.cured_by.push_back(c);
  kinds[id] = k;
}

void FxBook::load(const nlohmann::json& rec) {
  kinds.clear();
  Json file = Lib::read("res://game/effects.json", Json::object()); // kept: a range-for over a temporary's part dangles
  for (auto& [id, k] : at(file, "kinds").items()) add(id, k);
  cfg = rec.is_object() && rec.contains("effects") && rec["effects"].is_object() ? Json::parse(rec["effects"].dump()) : Json::object();
  for (auto& [id, k] : at(cfg, "kinds").items()) add(id, k);
}

// ---------- one owner's effects ----------
bool Effects::apply(const Json& spec, const std::string& from) {
  if (!book) return false;
  std::string id = spec.is_string() ? spec.get<std::string>() : spec.is_object() ? spec.value("kind", "") : "";
  const FxKind* k = book->kind(id);
  if (!k) return false;
  for (auto& n : immune)
    if (n == id || (!k->tag.empty() && n == k->tag)) return false;
  if (auto g = guard.find(id); g != guard.end() && g->second > 0) return false;
  Inst in{id, from, k->hp, k->mag, k->secs, k->every};
  if (spec.is_object()) in.left = spec.value("secs", in.left), in.hp = spec.value("hp", in.hp), in.mag = spec.value("mag", in.mag);
  if (ticking) queued.push_back(in); // never changes the list being walked
  else _merge(in);
  return true;
}

void Effects::_merge(Inst in) {
  const FxKind& k = *book->kind(in.kind);
  if (!k.group.empty()) // one of a group at a time: the newest wins
    for (size_t i = live.size(); i-- > 0;)
      if (live[i].kind != in.kind && book->kind(live[i].kind) && book->kind(live[i].kind)->group == k.group) _drop(i);
  int same = 0;
  size_t shortest = 0;
  for (size_t i = 0; i < live.size(); i++) {
    Inst& e = live[i];
    if (e.kind != in.kind) continue;
    if (k.stack == "independent") {
      if (same++ == 0 || e.left < live[shortest].left) shortest = i;
      continue;
    }
    if (k.stack == "extend") e.left += in.left;
    else e.left = std::max(e.left, in.left); // refresh, never longer by re-applying (chains would never end)
    if (k.stack == "add") e.stacks = std::min(e.stacks + 1, k.max_stacks);
    else if (k.stack == "refresh") {
      if (fabs(in.hp) > fabs(e.hp)) e.hp = in.hp;
      if (fabs(in.mag) > fabs(e.mag)) e.mag = in.mag;
    }
    _set_level(e);
    return;
  }
  if (same >= k.max_stacks) _drop(shortest); // independent and full: the one nearest its end makes room
  live.push_back(in);
  _set_level(live.back());
}

void Effects::_set_level(Inst& e) {
  const FxKind* k = book->kind(e.kind);
  if (!k || k->stat.empty()) return;
  double now = e.mag * e.stacks;
  sum[k->stat] += now - e.applied; // the table moves by exactly what this one changed
  e.applied = now;
}

void Effects::_drop(size_t i) {
  const Inst& e = live[i];
  if (const FxKind* k = book ? book->kind(e.kind) : nullptr) {
    if (!k->stat.empty()) {
      auto s = sum.find(k->stat);
      if (s != sum.end() && fabs(s->second -= e.applied) < 1e-9) sum.erase(s); // gone: the multiplier is exactly 1 again
    }
    if (k->then_immune > 0) guard[e.kind] = k->then_immune;
  }
  live.erase(live.begin() + i);
}

std::vector<std::string> Effects::cure(const std::string& tag) {
  std::vector<std::string> out;
  for (size_t i = live.size(); i-- > 0;)
    if (const FxKind* k = book ? book->kind(live[i].kind) : nullptr; k && cures(*k, tag)) out.push_back(live[i].kind), _drop(i);
  std::erase_if(queued, [&](const Inst& q) { const FxKind* k = book->kind(q.kind); return k && cures(*k, tag); });
  return out;
}

void Effects::clear() {
  live.clear(), queued.clear(), sum.clear(), guard.clear();
  cleared = true;
}

void Effects::tick(double dt, double hp, double max_hp, const std::function<void(double)>& change) {
  if (!book) return;
  for (auto& q : queued) _merge(q);
  queued.clear();
  for (auto it = guard.begin(); it != guard.end();) it = (it->second -= dt) <= 1e-6 ? guard.erase(it) : std::next(it);
  ticking = true, cleared = false;
  for (size_t i = 0; i < live.size(); i++) {
    const FxKind* k = book->kind(live[i].kind);
    if (k && live[i].hp != 0) {
      live[i].pulse -= dt;
      while (live[i].pulse <= 1e-6) { // a pulse: one hit or heal, whole amounts
        Inst& e = live[i];
        double amt = e.hp * e.stacks * (k->pct ? max_hp : 1.0);
        if (k->pct) amt = (amt < 0 ? -1 : 1) * std::max(1.0, std::round(fabs(amt)));
        amt = amt < 0 ? std::max(amt, std::min(0.0, k->floor - hp)) : std::min(amt, std::max(0.0, max_hp - hp));
        e.pulse += k->every;
        e.hp += e.hp < 0 ? -k->grow : k->grow;
        if (amt != 0) {
          change(amt);
          hp += amt;
          if (cleared || hp <= 0) { // it died (or was cleared): no further pulses, no cure events
            ticking = false;
            return;
          }
        }
      }
    }
    live[i].left -= dt;
  }
  ticking = false;
  for (size_t i = live.size(); i-- > 0;)
    if (live[i].left <= 1e-6) _drop(i);
}

double Effects::mul(const std::string& stat) const {
  if (!sum.count(stat) && !base.count(stat)) return 1.0;
  double s = get(stat);
  return stat == "speed" ? std::clamp(1.0 + s, 0.1, 3.0) : std::clamp(1.0 + s, 0.0, 10.0); // stacks of slow never stop or reverse it
}

bool Effects::flames() const {
  for (auto& e : live)
    if (const FxKind* k = book ? book->kind(e.kind) : nullptr; k && k->flames) return true;
  return false;
}

const Effects::Inst* Effects::worst() const {
  const Inst* w = nullptr;
  for (auto& e : live)
    if (const FxKind* k = book ? book->kind(e.kind) : nullptr; k && k->harm && (!w || e.left > w->left)) w = &e;
  return w;
}

Json Effects::save() const {
  Json l = Json::array(), g = Json::object();
  for (auto& e : live) l.push_back({e.kind, e.from, e.hp, e.mag, e.left, e.pulse, e.stacks});
  for (auto& e : queued) l.push_back({e.kind, e.from, e.hp, e.mag, e.left, e.pulse, e.stacks});
  for (auto& [k, t] : guard) g[k] = t;
  return {{"live", l}, {"guard", g}};
}

void Effects::load(const Json& j) {
  live.clear(), queued.clear(), sum.clear(), guard.clear();
  for (auto& e : at(j, "live"))
    if (e.is_array() && e.size() == 7 && book && book->kind(e[0].get<std::string>())) {
      live.push_back({e[0], e[1], e[2].get<double>(), e[3].get<double>(), e[4].get<double>(), e[5].get<double>(), 0, e[6].get<int>()});
      _set_level(live.back()); // the sums rebuilt from what is live
    }
  for (auto& [k, t] : at(j, "guard").items())
    if (t.is_number()) guard[k] = t;
}

// ---------- the block sandbox ----------
namespace Fx {
static std::vector<std::string> immune_of(const Json& who) {
  std::vector<std::string> out;
  for (auto& n : at(who, "immune"))
    if (n.is_string()) out.push_back(n);
  return out;
}

static const FxBook& book_of(const Mobs& m) { return m.arena ? m.arena->fxbook : m.box->fxbook; }

void own(Mobs& m, Mob& c) {
  if (c.fx.book) return;
  c.fx.book = &book_of(m);
  c.fx.immune = immune_of(c.k()); // creatures.json may say it; the record's effects.creatures adds to it
  for (auto& n : immune_of(at(at(book_of(m).cfg, "creatures"), c.name.c_str()))) c.fx.immune.push_back(n);
  resist(c.fx, c.k()), resist(c.fx, at(at(book_of(m).cfg, "creatures"), c.name.c_str()));
}

void resist(Effects& fx, const Json& who) {
  for (auto& [t, x] : at(who, "taken").items())
    if (x.is_number()) fx.base["taken_" + t] = x.get<double>() - 1; // set, not added: a setup run again gives the same
}

std::string type_of(const Mobs& m, const Mob& c, const Json* attack) {
  for (const Json* j : {attack, &c.k(), &at(at(book_of(m).cfg, "creatures"), c.name.c_str())})
    if (j && j->is_object() && j->contains("type") && (*j)["type"].is_string()) return (*j)["type"].get<std::string>();
  return "";
}

std::string item_type(const Sandbox& b, const std::string& item) {
  const Json& t = at(at(at(b.fxbook.cfg, "items"), item.c_str()), "type");
  return t.is_string() ? t.get<std::string>() : "";
}

double taken(Mobs& m, Mob& c, const std::string& type) {
  if (type.empty()) return 1.0; // an untyped hit: exactly as before
  own(m, c);
  double x = c.fx.mul("taken_" + type);
  if (x > 1) m._g().happened("weak_hit", type);
  return x;
}

// Standing in a listed block starts its effect (refreshed every step); flowing water cures what water puts out.
static void touch(Sandbox& b, Effects& fx, glm::vec3 p, float tall, bool player) {
  for (auto& k : b._wet(p) && !fx.empty() ? fx.cure("water") : std::vector<std::string>{})
    if (player) b.game->happened("cured", k);
  const Json& blocks = at(b.fxbook.cfg, "blocks");
  if (blocks.empty()) return;
  for (float y : {0.1f, tall * 0.5f}) {
    int id = b.vox.get_block({(int)floorf(p.x), (int)floorf(p.y + y), (int)floorf(p.z)});
    if (id <= 0) continue;
    std::string name = b.defs[id].value("name", "");
    if (!blocks.contains(name)) continue;
    const Json& s = blocks[name];
    std::string kind = s.is_string() ? s.get<std::string>() : s.value("kind", "");
    bool had = std::any_of(fx.live.begin(), fx.live.end(), [&](const Effects::Inst& e) { return e.kind == kind; });
    if (fx.apply(s, name) && player && !had) b.game->happened("effect", kind); // said once, not every step it is refreshed
    break;
  }
}

void player_tick(Sandbox& b, double dt) {
  Survival& life = b.life;
  if (!life.fx.book || (life.fx.empty() && life.fx.guard.empty() && at(b.fxbook.cfg, "blocks").empty())) return; // nothing to do: no cost
  touch(b, life.fx, b.game->player.position, Sandbox::TALL, true);
  life_tick(life, dt);
}

void life_tick(Survival& life, double dt) {
  if (life.fx.empty() && life.fx.guard.empty()) return;
  life.fx.tick(dt, life.hp, life.max_hp, [&](double d) {
    if (d < 0) life.hurt((int)std::lround(-d)); // no direction: no knock back, no armour, the red flash (one per pulse)
    else life.hp = std::min(life.max_hp, life.hp + (int)std::lround(d));
  });
}

int mob_tick(Mobs& ms, Mob& c, double dt) {
  bool blocks = ms.box && !at(ms.box->fxbook.cfg, "blocks").empty(); // the arena has no blocks to stand in
  if (c.fx.empty() && !blocks) return 0;
  own(ms, c);
  if (ms.box) touch(*ms.box, c.fx, c.p, (float)c.k().value("h", 1.0), false);
  if (c.fx.empty()) return 0;
  MobP self;
  for (auto& m : ms.live)
    if (m.get() == &c) self = m;
  double health = c.k().value("health", 6.0);
  c.fx.tick(dt, c.hp, health, [&](double d) {
    if (d < 0 && self) ms.hurt(self, (float)-d, c.p, false); // as the sun burns: no knock back, no flight or anger
    else if (d > 0) c.hp = std::min(health, c.hp + d);
  });
  if (c.mode == "dead") return 2;
  if (!c.fx.can_act()) {
    c.dir = glm::vec3(0);
    return 1;
  }
  return 0;
}

static void give(Game& g, Effects& fx, const Json& specs, const std::string& from, bool player) {
  for (auto& s : specs.is_array() ? specs : Json::array({specs}))
    if (!s.is_null() && fx.apply(s, from) && player) g.happened("effect", s.is_string() ? s.get<std::string>() : s.value("kind", ""));
}

void hit_player(Mobs& m, const Mob& c, const Json* attack) {
  Survival& life = m._life();
  if (!life.fx.book || life.dead) return;
  const Json* spec = attack && attack->contains("effect") ? &(*attack)["effect"] : c.k().contains("effect") ? &c.k()["effect"] : nullptr;
  const Json& rec = at(at(at(book_of(m).cfg, "creatures"), c.name.c_str()), "effect");
  give(m._g(), life.fx, spec ? *spec : rec, c.name, true);
}

void hit_mob(Sandbox& b, Mob& c, const std::string& item) {
  const Json& on = at(at(at(b.fxbook.cfg, "items"), item.c_str()), "on_hit");
  if (on.empty() || c.mode == "dead") return;
  own(b.mobs, c);
  give(*b.game, c.fx, on, "player", false);
}

void ate(Sandbox& b, const std::string& item) {
  const Json& it = at(at(b.fxbook.cfg, "items"), item.c_str());
  if (it.empty() || !b.life.fx.book) return;
  for (auto& tag : it.contains("cures") ? (it["cures"].is_array() ? it["cures"] : Json::array({it["cures"]})) : Json::array())
    if (tag.is_string())
      for (auto& k : b.life.fx.cure(tag)) b.game->happened("cured", k);
  give(*b.game, b.life.fx, at(it, "on_eat"), item, true);
}

bool eats_full(const Sandbox& b, const std::string& item) { return !at(at(b.fxbook.cfg, "items"), item.c_str()).empty(); }

std::string cure_for(const Sandbox& b, std::string* what) {
  const Json& items = at(b.fxbook.cfg, "items");
  if (b.life.fx.live.empty() || items.empty()) return "";
  for (auto& e : b.life.fx.live) {
    const FxKind* k = b.fxbook.kind(e.kind);
    if (!k || !k->harm) continue;
    for (auto& s : b.inv) {
      const Item* it = s.empty() ? nullptr : b.item(s.item);
      if (!it || it->food <= 0 || !items.contains(s.item)) continue;
      for (auto& tag : at(items[s.item], "cures").is_array() ? items[s.item]["cures"] : Json::array({at(items[s.item], "cures")}))
        if (tag.is_string() && cures(*k, tag)) {
          if (what) *what = k->id;
          return s.item;
        }
    }
  }
  return "";
}
} // namespace Fx
