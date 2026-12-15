// Base rpg_character_build (charbuild.h): levels from data, points spent on attributes and skills, classes, gear,
// abilities on cooldowns paid from meters; all stats go into the status effects' table (Effects::base).
#include "charbuild.h"
#include "achievements.h"
#include "combat.h"
#include "game.h"
#include "library.h"
#include "pack.h"
#include "progress.h"
#include "ui_kit.h"
#include <SDL3/SDL_keyboard.h>
using nlohmann::json;

static const json NONE = json::object();
static const json& at(const json& j, const std::string& k) { return j.is_object() && j.contains(k) ? j[k] : NONE; }
static std::string called(const json& j, const std::string& id) { return j.is_object() && j.contains("called") ? j["called"].get<std::string>() : to_upper(replace_all(id, "_", " ")); }

Survival& CharBuild::life(Game& g) { return g.box ? g.box->life : g.arena ? g.arena->life : own; }
static Mobs* mobs_of(Game& g) { return g.box ? &g.box->mobs : g.arena ? &g.arena->mobs : nullptr; }

void CharBuild::load(Game& g) {
  g.cb = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("character") || !g.rec["character"].is_object()) return;
  static const json file = Lib::read("res://game/character.json", json::object()); // read once, behind the first loading screen
  const json& mine = g.rec["character"];
  json s = mine.contains("kit") && mine["kit"].is_string() ? at(at(file, "kits"), mine["kit"].get<std::string>()) : json::object();
  for (auto& [k, v] : mine.items()) s[k] = v;
  g.cb = std::make_shared<CharBuild>();
  CharBuild& c = *g.cb;
  c.spec = s, c.cls = s.value("class", "");
  c.own.game = &g;
  for (auto& [id, m] : at(s, "meters").items()) {
    double top = m.value("max", 10.0);
    c.meters.push_back({id, called(m, id), m.value("start", top), top, m.value("regen", 0.0), m.value("colour", "#4080ff")});
  }
}

int CharBuild::points() const {
  const json& p = at(spec, "points");
  return p.value("start", 0) + p.value("per_level", 1) * best - spent;
}

std::set<std::string> CharBuild::abilities() const {
  std::set<std::string> out;
  for (auto& [id, a] : at(spec, "abilities").items())
    if (a.value("free", false)) out.insert(id);
  for (auto& [id, n] : skills)
    if (n > 0 && at(at(spec, "skills"), id).contains("gives")) out.insert(at(at(spec, "skills"), id)["gives"].get<std::string>());
  for (auto& a : at(at(at(spec, "classes"), cls), "abilities"))
    if (a.is_string()) out.insert(a.get<std::string>());
  return out;
}

std::string CharBuild::can_learn(Game& g, const std::string& id) {
  const json& k = at(at(spec, "skills"), id);
  if (k.empty()) return "no such skill";
  int rank = skills.count(id) ? skills[id] : 0;
  if (rank >= k.value("ranks", 1)) return "learnt";
  for (auto& n : at(k, "needs"))
    if (n.is_string() && !(skills.count(n) && skills[n] > 0)) return "needs " + called(at(at(spec, "skills"), n), n);
  if (life(g).level() < k.value("level", 0)) return "level " + std::to_string(k.value("level", 0));
  if (points() < k.value("cost", 1)) return std::to_string(k.value("cost", 1)) + " PT";
  return "";
}

bool CharBuild::learn(Game& g, const std::string& id) {
  if (!can_learn(g, id).empty()) return false;
  skills[id]++, spent += at(at(spec, "skills"), id).value("cost", 1);
  said = "learnt " + called(at(at(spec, "skills"), id), id);
  if (g.sfx) g.sfx("powerup");
  g.happened("skill", id);
  refresh(g);
  return true;
}

bool CharBuild::raise(Game& g, const std::string& id) {
  if (!at(spec, "attributes").contains(id) || points() < 1) return false;
  attrs[id]++, spent++;
  said = "put a point in " + called(at(at(spec, "attributes"), id), id);
  if (g.sfx) g.sfx("ui_select");
  refresh(g);
  return true;
}

bool CharBuild::take_class(Game& g, const std::string& id) {
  const json& c = at(at(spec, "classes"), id);
  if (c.empty() || !cls.empty()) return false;
  cls = id;
  for (auto& s : at(c, "skills"))
    if (s.is_string()) skills[s] = std::max(1, skills[s]);
  said = "took the " + called(c, id) + " class";
  g.happened("class", id);
  refresh(g);
  return true;
}

static const json& gear_of(const Game& g, const std::string& item) { return g.pack ? at(at(g.pack->items, item), "gear") : NONE; }

bool CharBuild::equip(Game& g, const std::string& item) {
  const json& d = gear_of(g, item);
  if (d.empty() || g.pack->count(item) < 1) return false;
  gear[d.value("slot", "hand")] = item;
  said = "wore the " + to_lower(g.pack->called(item));
  if (g.sfx) g.sfx("ui_select");
  refresh(g);
  return true;
}

void CharBuild::refresh(Game& g) {
  Survival& L = life(g);
  std::map<std::string, double> f;
  auto feed = [&](const json& feeds, double n) {
    for (auto& [k, v] : at(feeds, "feeds").items())
      if (v.is_number()) f[k] += v.get<double>() * n;
  };
  const json& cl = at(at(spec, "classes"), cls);
  for (auto& [id, a] : at(spec, "attributes").items()) feed(a, a.value("start", 0) + at(cl, "attributes").value(id, 0) + (attrs.count(id) ? attrs[id] : 0));
  feed(json{{"feeds", at(spec, "per_level")}}, best);
  for (auto& [id, n] : skills) feed(at(at(spec, "skills"), id), n);
  for (auto it = gear.begin(); it != gear.end();) // gear no longer carried (sold, used) comes off
    if (!g.pack || g.pack->count(it->second) < 1) it = gear.erase(it);
    else feed(gear_of(g, it->second), 1), ++it;
  L.fx.base.clear();
  for (auto& m : meters) m.max = at(at(spec, "meters"), m.id).value("max", 10.0), m.v = std::min(m.v, m.max);
  for (auto& [k, v] : f) {
    if (k == "health") continue;
    bool top = false;
    for (auto& m : meters)
      if (k == m.id + "_max") m.max += v, top = true;
    if (!top) L.fx.base[k] = v; // damage, taken, speed, and any stat another base reads with fx.mul()
  }
  int was = L.max_hp;
  L.max_hp = std::max(1, base_hp + (int)std::lround(f["health"]));
  if (!L.dead) L.hp = std::clamp(L.hp + std::max(0, L.max_hp - was), 1, L.max_hp); // more health tops up by what was added
}

std::string CharBuild::can_use(Game& g, const std::string& id) {
  const json& a = at(at(spec, "abilities"), id);
  if (a.empty() || !abilities().count(id)) return "not known";
  Survival& L = life(g);
  if (L.dead || !L.fx.can_act()) return "cannot act";
  if (ready.count(id) && ready[id] > 0) return "cooling down";
  for (auto& [m, n] : at(a, "cost").items())
    for (auto& x : meters)
      if (x.id == m && x.v < n.get<double>()) return "needs " + std::to_string(n.get<int>()) + " " + x.called;
  return "";
}

bool CharBuild::use(Game& g, const std::string& id) {
  if (!can_use(g, id).empty()) return false;
  const json& a = at(at(spec, "abilities"), id);
  Survival& L = life(g);
  for (auto& [m, n] : at(a, "cost").items())
    for (auto& x : meters)
      if (x.id == m) x.v -= n.get<double>();
  ready[id] = a.value("cooldown", 1.0);
  std::string name = called(a, id), what;
  if (a.contains("heal")) L.hp = std::min(L.max_hp, L.hp + a["heal"].get<int>()), what = "healed";
  if (a.contains("effect") && L.fx.apply(a["effect"], id)) what = "buffed";
  if (const json& s = at(a, "strike"); !s.empty()) {
    int hit = 0;
    if (Mobs* ms = mobs_of(g)) {
      std::vector<MobP> near; // hurting may remove one from the list
      for (auto& c : ms->live)
        if (c->mode != "dead" && !c->tame && glm::distance(c->p, g.player.position) <= s.value("radius", 3.0f)) near.push_back(c);
      for (auto& c : near) {
        ms->hurt(c, s.value("damage", 4.0f) * (float)L.fx.mul("damage"), g.player.position);
        if (s.contains("effect") && c->mode != "dead") Fx::own(*ms, *c), c->fx.apply(s["effect"], "player");
        hit++;
      }
    }
    what = "hit " + std::to_string(hit);
  }
  if (a.contains("do")) Ui::act(g, a["do"]);
  said = "used " + name + (what.empty() ? "" : " (" + what + ")");
  if (g.sfx) g.sfx("magic_cast");
  g.happened("ability", id);
  Ui::pop(g, g.player.position + glm::vec3(0, 1.9f, 0), name, glm::vec4(0.5f, 0.75f, 1, 1));
  return true;
}

// a stat ("/killed": a pointer into the game's stats, an object summed) or a ui value ("discoveries", a var)
static double count_of(Game& g, const std::string& key) {
  if (key.empty() || key[0] != '/') return Ui::value(g, key);
  static const Json none = Json::object();
  const Json& st = g.box ? g.box->stats : g.arena ? g.arena->stats : none;
  Json x;
  try {
    if (st.contains(Json::json_pointer(key))) x = st[Json::json_pointer(key)];
  } catch (const Json::exception&) {}
  if (x.is_number()) return x.get<double>();
  double s = 0;
  if (x.is_object())
    for (auto& [k, v] : x.items()) s += v.is_number() ? v.get<double>() : 0;
  return s;
}

static bool foe_near(Game& g, float r) {
  if (Mobs* ms = mobs_of(g))
    for (auto& c : ms->live)
      if (c->mode != "dead" && ms->hostile(*c) && glm::distance(c->p, g.player.position) <= r) return true;
  return false;
}

static void open_classes(Game& g) {
  UiPanel p;
  p.title = "CHOOSE A CLASS";
  std::vector<std::string> ids;
  for (auto& [id, c] : at(g.cb->spec, "classes").items()) ids.push_back(id), p.items.push_back({called(c, id), to_upper(c.value("text", ""))});
  p.pick = [ids](Game& g, int i) { Ui::close(g), g.cb->take_class(g, ids[i]); };
  p.bot = [ids](Game& g, std::string& why) {
    int i = (int)(std::find(ids.begin(), ids.end(), g.cb->spec.value("bot_class", ids[0])) - ids.begin());
    i = i < (int)ids.size() ? i : 0;
    return why = "take the " + to_lower(called(at(at(g.cb->spec, "classes"), ids[i]), ids[i])) + " class", i;
  };
  Ui::open(g, std::move(p));
}

void CharBuild::tick(Game& g, float delta) {
  Survival& L = life(g);
  if (!started) { // the world's own setup is done: the curve, the health feeds add to
    started = true, base_hp = L.max_hp;
    const json& c = at(spec, "curve");
    L.xp_base = c.value("base", 10), L.xp_per = c.value("per", 5), L.xp_table.clear();
    for (auto& n : at(c, "table"))
      if (n.is_number()) L.xp_table.push_back(n.get<int>());
    best = std::max(best, L.level());
    for (auto& k : at(at(at(spec, "classes"), cls), "skills")) // a class named by the record: its skills as if taken
      if (k.is_string()) skills[k] = std::max(1, skills[k]);
    for (auto& [k, per] : at(spec, "xp").items())
      if (!last.count(k)) last[k] = count_of(g, k); // only what happens from now on counts
    refresh(g);
  }
  if (cls.empty() && !at(spec, "classes").empty() && (!g.ui || g.ui->panels.empty())) open_classes(g);
  if ((look_t += delta) >= 0.25) { // the experience sources: every rise of a count gives its points
    look_t = 0;
    for (auto& [k, per] : at(spec, "xp").items()) {
      double n = count_of(g, k);
      if (!last.count(k)) last[k] = n;
      if (n > last[k] && per.is_number()) L.add_xp((int)std::lround((n - last[k]) * per.get<double>()));
      last[k] = n;
    }
  }
  if (L.level() > best) best = L.level(), said = "reached level " + std::to_string(best), refresh(g);
  for (auto& m : meters) m.v = std::min(m.max, m.v + m.regen * delta);
  for (auto& [id, t] : ready) t = std::max(0.0, t - delta);
  if (!g.ai && g.keys && !g.typing) { // the key table's "character" (K): the character screen; an ability's key uses it
    bool c = g.held("character");
    if (c && !key_c && shown(g)) Ui::close(g);
    else if (c && !key_c && (!g.ui || g.ui->panels.empty()) && !(g.box && g.box->open)) open(g);
    key_c = c;
    for (auto& id : abilities()) {
      SDL_Scancode sc = SDL_GetScancodeFromName(at(at(spec, "abilities"), id).value("key", "").c_str());
      bool k = sc != SDL_SCANCODE_UNKNOWN && (!Game::right_play_key(sc) || g.keyboard_only_play()) && g.keys[sc];
      if (k && !held[id] && !shown(g)) use(g, id);
      held[id] = k;
    }
  }
  if (!g.ai) return;
  if (g.pack) // the auto-player wears any carried gear whose slot is empty
    for (auto& [item, d] : g.pack->items.items())
      if (!gear_of(g, item).empty() && !gear.count(gear_of(g, item).value("slot", "hand")) && g.pack->count(item) > 0) equip(g, item);
  if (points() > 0 && (cls.empty() == at(spec, "classes").empty())) { // its rule (after taking a class, if any): the first thing in its order it can buy, else a point in the first attribute
    json order = at(at(at(spec, "classes"), cls), "bot");
    if (order.empty()) order = at(spec, "bot");
    if (order.empty()) {
      order = json::array();
      for (auto& [id, s] : at(spec, "skills").items()) order.push_back(id);
      for (auto& [id, s] : at(spec, "attributes").items()) order.push_back(id);
    }
    bool done = false;
    for (auto& o : order)
      if (std::string id = o.is_string() ? o.get<std::string>() : ""; !id.empty() && !done) done = learn(g, id) || (at(spec, "attributes").contains(id) && raise(g, id));
    if (!done && !at(spec, "attributes").empty()) raise(g, at(spec, "attributes").begin().key());
  }
  std::string aim = Ach::aim(g);
  for (auto& id : abilities()) { // an ability the moment it helps: hurt, a creature near, always, or the goal asks for it
    const json& a = at(at(spec, "abilities"), id);
    if (!can_use(g, id).empty()) continue;
    std::string when = a.value("bot", a.contains("heal") ? "hurt" : a.contains("do") ? "ready" : "foe");
    float r = at(a, "strike").value("radius", 6.0f);
    if (aim == "/ev/ability/" + id || aim == "/ev/ability" || when == "ready" || (when == "hurt" && L.hp < 0.6 * L.max_hp) || (when == "foe" && foe_near(g, r))) {
      use(g, id);
      break;
    }
  }
}

bool CharBuild::shown(const Game& g) const {
  if (!g.ui || g.ui->panels.empty()) return false;
  const std::string& t = g.ui->panels.back().title;
  return t.rfind("LEVEL ", 0) == 0 || t == "CHOOSE A CLASS";
}

// The character screen's rows: what each shows and the ui action it runs.
static std::vector<std::pair<Ui::MenuItem, std::string>> rows(Game& g) {
  CharBuild& c = *g.cb;
  std::vector<std::pair<Ui::MenuItem, std::string>> out;
  const json& cl = at(at(c.spec, "classes"), c.cls);
  for (auto& [id, a] : at(c.spec, "attributes").items()) {
    int n = a.value("start", 0) + at(cl, "attributes").value(id, 0) + (c.attrs.count(id) ? c.attrs[id] : 0);
    Ui::MenuItem m{called(a, id) + " " + std::to_string(n), c.points() > 0 ? "+1" : ""};
    m.on = c.points() > 0;
    out.push_back({m, "raise " + id});
  }
  for (auto& [id, s] : at(c.spec, "skills").items()) {
    std::string why = c.can_learn(g, id);
    int rank = c.skills.count(id) ? c.skills[id] : 0, ranks = s.value("ranks", 1);
    Ui::MenuItem m{called(s, id) + (ranks > 1 ? " " + std::to_string(rank) + "/" + std::to_string(ranks) : ""), why.empty() ? std::to_string(s.value("cost", 1)) + " PT" : to_upper(why)};
    m.on = why.empty();
    out.push_back({m, "learn " + id});
  }
  if (g.pack)
    for (auto& [item, d] : g.pack->items.items())
      if (!gear_of(g, item).empty() && g.pack->count(item) > 0) {
        bool worn = c.gear.count(gear_of(g, item).value("slot", "hand")) && c.gear[gear_of(g, item).value("slot", "hand")] == item;
        Ui::MenuItem m{"WEAR " + g.pack->called(item), worn ? "WORN" : to_upper(gear_of(g, item).value("slot", "hand"))};
        m.on = !worn;
        out.push_back({m, "equip " + item});
      }
  out.push_back({Ui::MenuItem{"OK"}, "close"});
  return out;
}

void CharBuild::open(Game& g) {
  UiPanel p;
  p.refresh = [](Game& g, UiPanel& p) {
    CharBuild& c = *g.cb;
    Survival& L = c.life(g);
    int lv = L.level(), into = L.xp;
    for (int l = 0; l < lv; l++) into -= L.need(l);
    char t[160];
    snprintf(t, sizeof t, "HP %d/%d  DMG x%.2f  SPD x%.2f", L.hp, L.max_hp, L.fx.mul("damage"), L.fx.mul("speed"));
    p.title = "LEVEL " + std::to_string(lv) + "  XP " + std::to_string(into) + "/" + std::to_string(L.need(lv)) + "  POINTS " + std::to_string(c.points()) +
              (c.cls.empty() ? "" : "  " + called(at(at(c.spec, "classes"), c.cls), c.cls));
    p.text = t;
    p.items.clear();
    for (auto& r : rows(g)) p.items.push_back(r.first);
    p.sel = std::clamp(p.sel, 0, (int)p.items.size() - 1);
  };
  p.pick = [](Game& g, int i) { auto r = rows(g); if (i < (int)r.size()) Ui::act(g, r[i].second); };
  p.bot = [](Game& g, std::string& why) { return why = "the points are spent: close the character screen", (int)rows(g).size() - 1; };
  p.refresh(g, p);
  Ui::open(g, std::move(p));
}

std::string CharBuild::note(Game& g, const std::string& plan) {
  if (!g.cb) return plan;
  CharBuild& c = *g.cb;
  std::string ready_now;
  for (auto& id : c.abilities())
    if (c.can_use(g, id).empty()) ready_now += (ready_now.empty() ? "" : ", ") + called(at(at(c.spec, "abilities"), id), id);
  return plan + " Build: level " + std::to_string(c.life(g).level()) + ", " + std::to_string(c.points()) + " points" + (c.said.empty() ? "" : "; " + c.said) +
         (ready_now.empty() ? "" : "; ready: " + ready_now) + ".";
}

void CharBuild::draw(const Game& g, uint8_t* px, int w, int h) {
  if (!g.cb || g.state != "play") return;
  CharBuild& c = *g.cb;
  Game& gm = const_cast<Game&>(g);
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  std::set<std::string> ab = c.abilities();
  float x = (float)w - 4 - 16.0f * ab.size(), y = (float)h - 18;
  for (auto& id : ab) { // a box each: its key, darkened from the top while it cools down, grey when it cannot be paid
    const json& a = at(at(c.spec, "abilities"), id);
    double cd = a.value("cooldown", 1.0), left = c.ready.count(id) ? c.ready[id] : 0;
    bool ok = c.can_use(gm, id).empty();
    Ui::fill(cv, x, y, 14, 14, ok ? glm::vec4(0.25f, 0.4f, 0.8f, 0.9f) : glm::vec4(0.25f, 0.25f, 0.3f, 0.9f));
    if (left > 0) Ui::fill(cv, x, y, 14, floorf(14 * (float)(left / cd)), glm::vec4(0, 0, 0, 0.6f));
    Ui::text(cv, x, y + 3, a.value("key", "?"), glm::vec4(1), 8, 1, 14);
    x += 16;
  }
  y -= 7;
  for (auto& m : c.meters) Ui::bar(cv, (float)w - 4 - 56, y, 56, 4, (float)(m.v / std::max(0.001, m.max)), glm::vec4(hex_colour(m.colour), 1)), y -= 6;
  if (!g.box) { // the block sandbox shows its own level over the hotbar
    Survival& L = c.life(gm);
    Ui::text(cv, (float)w - 4 - 56, y - 9, "LV " + std::to_string(L.level()) + (c.points() > 0 ? "  +" + std::to_string(c.points()) : ""), glm::vec4(0.66f, 1, 0.5f, 1));
    Ui::bar(cv, (float)w - 4 - 56, y, 56, 2, L.level_part(), glm::vec4(0.66f, 1, 0.5f, 1));
  }
}

json CharBuild::save() const {
  json m = json::object();
  for (auto& x : meters) m[x.id] = x.v;
  return {{"cls", cls}, {"attrs", attrs}, {"skills", skills}, {"ready", ready}, {"gear", gear}, {"meters", m}, {"best", best}, {"spent", spent}, {"last", last}, {"xp", own.xp}, {"said", said}};
}

void CharBuild::restore(Game& g, const json& j) {
  if (!j.is_object()) return;
  cls = j.value("cls", cls), said = j.value("said", "");
  attrs = j.value("attrs", attrs), skills = j.value("skills", skills), ready = j.value("ready", ready), gear = j.value("gear", gear), last = j.value("last", last);
  best = j.value("best", best), spent = j.value("spent", spent), own.xp = j.value("xp", own.xp);
  for (auto& x : meters) x.v = at(j, "meters").value(x.id, x.v);
  if (started) refresh(g); // else the first step does it, once the world's own health is known
}

// ---------- the ui's actions and values, a continue point's part ----------
static const bool registered = [] {
  auto run = [](void (*f)(Game&, CharBuild&, const std::string&)) {
    return [f](Game& g, const std::vector<std::string>& w) { if (g.cb && w.size() > 1) f(g, *g.cb, w[1]); };
  };
  Ui::verb("character", [](Game& g, const std::vector<std::string>&) { if (g.cb) g.cb->open(g); });
  Ui::verb("learn", run([](Game& g, CharBuild& c, const std::string& s) { c.learn(g, s); }),
           [](const Game& g, const std::vector<std::string>& w, const std::string& aim) { return g.cb && w.size() > 1 && aim == "/ev/skill/" + w[1] ? 3 : 0; });
  Ui::verb("raise", run([](Game& g, CharBuild& c, const std::string& s) { c.raise(g, s); }));
  Ui::verb("use", run([](Game& g, CharBuild& c, const std::string& s) { c.use(g, s); }),
           [](const Game& g, const std::vector<std::string>& w, const std::string& aim) { return g.cb && w.size() > 1 && (aim == "/ev/ability/" + w[1] || aim == "/ev/ability") && g.cb->abilities().count(w[1]) ? 3 : 0; });
  Ui::verb("equip", run([](Game& g, CharBuild& c, const std::string& s) { c.equip(g, s); }));
  Ui::verb("class", run([](Game& g, CharBuild& c, const std::string& s) { c.take_class(g, s); }));
  Ui::verb("xp", run([](Game& g, CharBuild& c, const std::string& s) { c.life(g).add_xp(atoi(s.c_str())); })); // a line of dialogue or a panel gives experience
  Ui::source([](const Game& g, const std::string& name, double& v) {
    if (!g.cb) return false;
    CharBuild& c = *g.cb;
    Survival& L = c.life(const_cast<Game&>(g));
    if (name == "level") return v = L.level(), true;
    if (name == "xp") return v = L.xp, true;
    if (name == "points") return v = c.points(), true;
    for (auto& m : c.meters)
      if (m.id == name) return v = m.v, true;
    if (name.rfind("attr:", 0) == 0) {
      std::string id = name.substr(5);
      return v = at(at(c.spec, "attributes"), id).value("start", 0) + at(at(at(c.spec, "classes"), c.cls), "attributes").value(id, 0) + (c.attrs.count(id) ? c.attrs.at(id) : 0), true;
    }
    return false;
  });
  return true;
}();

static bool part = Progress::part(
    "character", [](Game& g) { return g.cb ? g.cb->save() : json(); }, [](Game& g, const json& j, bool died) { if (g.cb && !died) g.cb->restore(g, j); }); // a death keeps what was learnt
