// tactical_ability_shooter (tactical.h): the match flow (queue, agent select, the map), agents and their kits on the
// match shell, the shooter bot brain as every bot seat's mind, the buy phase behind barrier walls, credits, shields,
// ability charges, ultimate points, the half-time swap, the rank ladder that sets the bots' skill.
#include "tactical.h"
#include "bots.h"
#include "combat.h"
#include "game.h"
#include "gd.h"
#include "trace.h"
#include "gl.h"
#include "gdmath.h"
#include "gl.h"
#include "guns.h"
#include "library.h"
#include "hud.h"
#include "log.h"
#include "match.h"
#include "map.h"
#include "pieces.h"
#include "motion.h"
#include "extras_a.h"
#include "extras_h.h"
#include <SDL3/SDL_scancode.h>
#include "ps1.h"
#include "shuffle_bag.h"
#include "traverse.h"
#include "ui_kit.h"
#include "world.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <random>
#include <set>
using nlohmann::json;
using namespace gd;

glm::mat4 camera(const Game& g);

static constexpr float FAR_ = 1e30f;
static Game* g_cur = nullptr; // the game whose ability is resolving (the verbs act on its world)
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static float jn(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static const json& arr(const json& j, const char* k) { static const json e = json::array(); return j.is_object() && j.contains(k) && j[k].is_array() ? j[k] : e; } // a list in place (pointers into it stay good)
static std::string mmss(double s) { int n = std::max(0, (int)ceil(s)); char b[16]; snprintf(b, sizeof b, "%d:%02d", n / 60, n % 60); return b; }

// ---------- the map ----------
static const json& active_map(const Tac& t) {
  if (auto loaded = t.spec.find("loaded_map"); loaded != t.spec.end()) return *loaded;
  const auto& maps = arr(t.spec, "maps");
  static const json empty = json::object();
  return t.map >= 0 && t.map < (int)maps.size() ? maps[t.map] : empty;
}

json Tac::fill(json rec) {
  if (!rec.contains("tactical") || !rec["tactical"].is_object()) return rec;
  json& t = rec["tactical"];
  const auto& maps = arr(t, "maps");
  if (maps.empty()) return rec;
  if (!t.contains("map_was")) t["map_was"] = t.value("map", -1), t["title_was"] = rec.value("title", ""); // a reload for the next match draws again
  int i = t.value("go", json::object()).value("map", t["map_was"].get<int>());
  if (i < 0) i = 0; // the lobby preview leaves the pool untouched; the queue draws the match map
  i = std::clamp(i, 0, (int)maps.size() - 1);
  const json* chosen = nullptr;
  json placed;
  for (size_t attempt = 0; attempt < maps.size(); ++attempt, i = (i + 1) % (int)maps.size()) {
    const auto& entry = maps[i];
    if (!entry.is_object()) continue;
    if (!entry.contains("level_file")) { chosen = &entry; break; }
    const std::string path = entry.value("level_file", "");
    const json wrapped = read_json(res_path(path));
    placed = wrapped.is_object() ? wrapped.value("level", json::object()) : json::object();
    const json tactical = placed.is_object() ? placed.value("tactical", json::object()) : json::object();
    const auto& definitions = arr(tactical, "maps");
    if (definitions.size() == 1 && definitions.front().is_object() &&
        definitions.front().value("name", "") == entry.value("name", "") &&
        definitions.front().contains("sites") && definitions.front().contains("spawns") &&
        placed.contains("items") && placed["items"].is_array() && !placed["items"].empty()) {
      // Keep the rotation as references. Only the active map's match data and placements are loaded.
      t["loaded_map"] = definitions.front();
      for (const char* key : {"sky", "ambient", "fog_range", "sun", "box_tex", "footstep"})
        if (entry.contains(key)) t["loaded_map"][key] = entry[key]; // composed prompt looks live on the rotation entry
      chosen = &t["loaded_map"];
      rec["items"] = std::move(placed["items"]);
      if (placed.contains("edit_grid")) rec["edit_grid"] = placed["edit_grid"];
      else rec.erase("edit_grid");
      break;
    }
    log_line("tactical map %s: couldn't load %s", entry.value("name", "").c_str(), path.c_str());
  }
  if (!chosen) return rec;
  if (!maps[i].contains("level_file") && t.erase("loaded_map")) rec.erase("edit_grid");
  const json& m = *chosen;
  t["map"] = i;
  for (const char* k : {"items", "sky", "ambient", "fog_range", "sun", "box_tex", "footstep"}) // box_tex: the map's wall/floor sheets; footstep: its surface
    if (m.contains(k)) rec[k] = m[k];
  json& M = rec["match"];
  if (const json go = t.value("go", json::object()); go.contains("side") && M.is_object()) {
    const int pt = M.value("player_team", 0);
    M["objective"]["attack"] = go["side"].get<int>() == 'A' ? pt : 1 - pt;
  }
  if (m.contains("spawns") && M.contains("teams"))
    for (int s = 0; s < 2 && s < (int)M["teams"].size(); s++) {
      int att = M.value("objective", json::object()).value("attack", 0);
      M["teams"][s]["spawns"] = m["spawns"][s == att ? 0 : 1];
    }
  if (m.contains("sites")) M["objective"]["points"] = m["sites"];
  if (M.is_object()) M["split_spawn"] = m.value("split_spawn", false); // match.cpp spot(): the attackers in two groups
  if (rec.contains("map") && rec["map"].is_object()) { // the minimap: the area names, the sites as objectives
    if (m.contains("regions")) rec["map"]["regions"] = m["regions"];
    json marks = json::array();
    for (auto& s : m.value("sites", json::array())) marks.push_back({{"at", {s["at"][0], s["at"][2]}}, {"name", s.value("name", "")}, {"kind", "objective"}});
    if (!marks.empty()) rec["map"]["markers"] = marks;
  }
  if (m.contains("spawns")) rec["start"] = m["spawns"][0][0];
  rec["title"] = t.value("title_was", std::string()) + " - " + maps[i].value("cs_name", m.value("name", ""));
  return rec;
}

// ---------- the verbs (abilities.h): they act on the 3D world through the caster's seat ----------
static Match::Seat* seat_of(int i) { return g_cur && g_cur->match && i >= 0 && i < (int)g_cur->match->seats.size() ? &g_cur->match->seats[i] : nullptr; }
static glm::vec3 where(int i) {
  Match::Seat* s = seat_of(i);
  if (!s) return glm::vec3(FAR_);
  if (s->player) return g_cur->player.position;
  auto c = s->mob.lock();
  return c && c->mode != "dead" ? c->p : glm::vec3(FAR_);
}
static glm::vec3 facing(int i) {
  Match::Seat* s = seat_of(i);
  if (!s) return {0, 0, 1};
  if (s->player) return {-sinf(g_cur->yaw), 0, -cosf(g_cur->yaw)};
  auto c = s->mob.lock();
  if (!c) return {0, 0, 1};
  if (c->brain) return {sinf(c->brain->yaw), 0, cosf(c->brain->yaw)};
  return glm::length(c->face) > 0.1f ? normalized(glm::vec3(c->face.x, 0, c->face.z)) : glm::vec3(0, 0, 1);
}
static void heal_seat(int i, float hp, float cap_extra) { // cap_extra: health allowed above the full amount (a plate)
  Match::Seat* s = seat_of(i);
  if (!s || !s->alive) return;
  Arena& a = *g_cur->arena;
  if (s->player) return void(a.life.hp = std::max(a.life.hp, std::min(a.life.max_hp + (int)cap_extra, a.life.hp + (int)lroundf(hp))));
  if (auto c = s->mob.lock(); c && c->mode != "dead") {
    double full = c->brain ? c->brain->max_hp : 20;
    c->hp = std::max((double)c->hp, std::min(full + cap_extra, c->hp + hp));
  }
}
static double hp_share(int i) {
  Match::Seat* s = seat_of(i);
  if (!s || !s->alive) return 1;
  if (s->player) return g_cur->arena->life.dead ? 1 : (double)g_cur->arena->life.hp / std::max(1, g_cur->arena->life.max_hp);
  auto c = s->mob.lock();
  return c && c->mode != "dead" && c->brain ? c->hp / std::max(1.0f, c->brain->max_hp) : 1;
}
static void say(const std::string& e, const std::string& w) { if (g_cur && g_cur->happened) g_cur->happened(e, w); }

static void reveal_to(Match& M, int team, glm::vec3 at, const std::shared_ptr<Mob>& who) { // the whole team knows where it is
  for (auto& s : M.seats)
    if (s.team == team)
      if (auto c = s.mob.lock(); c && c->brain) {
        Brain& b = *c->brain;
        Brain::Seen* k = nullptr;
        for (auto& x : b.seen)
          if (x.player == !who && (!who || x.who.lock() == who)) k = &x;
        if (!k) b.seen.push_back({who, !who}), k = &b.seen.back();
        if (!k->now) k->at = at, k->t = g_cur->arena->mobs.bots ? g_cur->arena->mobs.bots->clock : 0;
      }
}

static glm::vec3 cast_point(Game& g, glm::vec3 origin, glm::vec3 forward, float distance) {
  const glm::vec3 eye = origin + glm::vec3(0, 0.8f, 0);
  float reached = 0;
  while (reached + 0.25f <= distance && g.arena->clear(eye, eye + forward * (reached + 0.25f))) reached += 0.25f;
  glm::vec3 at = origin + forward * reached;
  const float floor = g.arena->floor_at(at + glm::vec3(0, 0.9f, 0));
  if (floor > -1e8f) at.y = floor;
  return at;
}

// ---------- C2: the ability mechanics (job C2, Run A's 28 kits) ----------
// Every mechanic is ONE verb here; an ability is data (which verbs, which numbers) in the record's "abilities".
// launch() reads the keys every verb shares: "ahead" m (where it lands; 0: on the caster), "reach" (a bot's chosen point
// at most this far), "far" (called onto a point: the map's waypoint, else the view ahead; a bot: the point its rule
// chose), "self", "through" (walls do not stop it or shield from it), "spots" + "spread" (+ "row": in a line ahead),
// "delay" s, "n" pulses "every" s, "stagger" s between spots, "follow" (the pulses move with the caster), "trigger" m (a
// trap that waits for a foe that close, "life" s at most; "hidden" by default), "hp" (it can be shot down).
// What a step catches: "shape": circle (the verb's number is the radius) | line ("len", "wide") | cone ("len", "deg") |
// all; "facing": only those facing it (turning away spares them); "also": {status: secs} added to what it caught.
// Statuses (afflict): blind, near, daze, held, chill, weak, mute, jam, reveal, deaf, burn, decay.
using Act = Tac::Act;
static glm::vec3 g_aim(FAR_);   // the point a bot's rule chose for the ability it casts now (think_casts), else none
static bool g_refund = false;   // the verb kept the charge (a return to an anchor; a duel with nobody in front)
static std::string g_cast_id;   // the ability being cast
static bool g_soft = false;
struct Flight { std::vector<glm::vec3> pts; std::vector<float> hops; float rest = -1, ground = -1; };
static Flight fly_nade(Game& g, glm::vec3 p, glm::vec3 v, const json& th, float secs) {
  Flight f;
  if (!g.arena) return f;
  const Arena& A = *g.arena;
  const float grav = th.value("gravity", 15.0f), k = th.value("bounce", 0.45f), dt = 1.0f / 60;
  auto solid = [&](glm::vec3 q) { return A.hits(q, 0, 0) || q.y < g.tac->fall_y; };
  int b = 0;
  for (float t = 0; t <= secs; t += dt) {
    f.pts.push_back(p);
    if (f.rest >= 0) continue;
    v.y -= grav * dt;
    const glm::vec3 step = v * dt;
    if (!solid(p + step)) { p += step; continue; }
    if (f.ground < 0 && step.y < 0 && solid(glm::vec3(p.x, p.y + step.y, p.z))) f.ground = t;
    f.hops.push_back(t);
    if (Guns::bounce(solid, p, v, step, k) || ++b >= 6) f.rest = t, v = glm::vec3(0);
  }
  return f;
}
static glm::vec3 throw_v(Game& g, int src, const json& th, glm::vec3 at, glm::vec3 dir, glm::vec3 from) {
  const float v0 = th.value("speed", 17.0f) * (g_soft ? th.value("soft", 0.4f) : 1.0f), grav = th.value("gravity", 15.0f);
  if (g.match && src >= 0 && src < (int)g.match->seats.size() && g.match->seats[src].player && !g.ai) {
    const glm::vec3 f(-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch));
    return glm::normalize(f + glm::vec3(0, th.value("lift", 0.18f), 0)) * v0;
  }
  const float R = glm::length(glm::vec2(at.x - from.x, at.z - from.z)), a = 0.5f * asinf(std::clamp(R * grav / (v0 * v0), 0.0f, 1.0f));
  return (glm::normalize(glm::vec3(dir.x, 0, dir.z)) * cosf(a) + glm::vec3(0, sinf(a), 0)) * v0;
}
static const glm::vec3 EYE_(0, 1.4f, 0);
static Tac& tac() { return *g_cur->tac; }
static MobP mob_of(int i) { Match::Seat* s = seat_of(i); return s && !s->player ? s->mob.lock() : nullptr; }
static bool live(int i) { Match::Seat* s = seat_of(i); return s && s->alive && where(i).x < FAR_ * 0.5f; }
static bool foes(int a, int b) { return seat_of(a) && seat_of(b) && seat_of(a)->team != seat_of(b)->team; }
static std::string who(int i) { Match::Seat* s = seat_of(i); return !s ? "" : s->player ? "YOU" : s->name; }
static bool has_st(const Tac& t, int i, const char* s) {
  if (i < 0 || i >= (int)t.st.size()) return false;
  auto it = t.st[i].find(s);
  return it != t.st[i].end() && it->second > t.clock;
}
bool Tac::has(int seat, const std::string& status) const { return has_st(*this, seat, status.c_str()); }
static float hp_of(int i) {
  Match::Seat* s = seat_of(i);
  if (!s || !s->alive) return 0;
  if (s->player) return (float)g_cur->arena->life.hp;
  auto c = mob_of(i);
  return c ? (float)c->hp : 0;
}
static void put(int i, glm::vec3 p) { // a seat moved at once (a teleport, a duel)
  Match::Seat* s = seat_of(i);
  if (!s) return;
  if (s->player) g_cur->player.position = p + glm::vec3(0, 0.05f, 0), g_cur->player.velocity = glm::vec3(0);
  else if (auto c = mob_of(i)) c->p = c->at = p + glm::vec3(0, 0.05f, 0), c->v = glm::vec3(0);
}
static void shove(int i, glm::vec3 d) { // a seat pushed or pulled, stopped by walls
  glm::vec3 p = where(i), q = p + d, knee(0, 0.9f, 0);
  if (p.x >= FAR_ * 0.5f || !g_cur->arena->clear(p + knee, q + knee)) return;
  if (seat_of(i)->player) g_cur->player.position = q;
  else if (auto c = mob_of(i)) c->p = c->at = q;
}
static const char* g_dmg_kind = nullptr;
static float g_pen = 0;
static void hurt_seat(int i, int by, float dmg, glm::vec3 from) { // the hit's credit goes to the caster's seat (kills, assists)
  Match& M = *g_cur->match;
  if (!live(i) || dmg <= 0 || has_st(tac(), i, "phased")) return;
  if (g_dmg_kind && by >= 0 && by < (int)M.seats.size()) dmg *= i == by ? jn(tac().spec.value("team_damage", json::object()), "own", 1) : tac().team_mul(*g_cur, M.seats[by].team, i, g_dmg_kind);
  if (g_pen > 0) dmg = tac().soak(i, "chest", dmg, g_pen);
  if (M.seats[i].player) M.player_by = by, g_cur->arena->life.hurt((int)ceilf(dmg), from);
  else if (auto c = mob_of(i)) M.hit(g_cur->arena->mobs, by, c, dmg);
}
static void give_fx(int i, const std::string& kind, float secs) { // a status effect kind (the record's "effects" "kinds")
  Json spec = Json::object();
  spec["kind"] = kind, spec["secs"] = secs;
  if (seat_of(i)->player) g_cur->arena->life.fx.apply(spec, "ability");
  else if (auto c = mob_of(i)) Fx::own(g_cur->arena->mobs, *c), c->fx.apply(spec, "ability");
}
static bool status_on(int i, const std::string& name, double secs) { // true: it started now (its event)
  Tac& t = tac();
  if (i < 0 || i >= (int)t.st.size()) return false;
  double& until = t.st[i][name];
  const bool fresh = until <= t.clock;
  until = std::max(until, t.clock + secs);
  if (fresh) say(name, who(i));
  return fresh;
}
static const std::map<std::string, std::string> STATUS = {{"blind", "blinded"}, {"near", "nearsighted"}, {"daze", "stunned"}, {"held", "detained"},
  {"chill", "slowed"}, {"weak", "vulnerable"}, {"mute", "suppressed"}, {"jam", "jammed"}, {"reveal", "revealed"}, {"deaf", "deafened"},
  {"burn", "burning"}, {"decay", "decaying"}};
static void afflict(int i, int by, const std::string& what, float secs) {
  Tac& t = tac();
  Match& M = *g_cur->match;
  auto st = STATUS.find(what);
  if (st == STATUS.end() || !live(i) || secs <= 0 || i >= (int)t.st.size()) return;
  if (has_st(t, i, "evolved") && (what == "daze" || what == "held" || what == "chill")) return; // resists slows and stuns
  status_on(i, st->second, secs);
  t.fired[what]++;
  if (what == "blind" || what == "near") {
    if (M.seats[i].player) t.player_blind = std::max(t.player_blind, t.clock + secs), t.player_near = what == "near";
    else if (auto c = mob_of(i)) {
      t.blind_until[c.get()] = std::max(t.blind_until[c.get()], t.clock + secs);
      if (c->brain) c->brain->seen.clear(), c->brain->target = -1;
    }
  } else if (what == "daze") give_fx(i, "daze", secs), give_fx(i, "daze_aim", secs);
  else if (what == "held") give_fx(i, "held", secs);
  else if (what == "chill") give_fx(i, "chill", secs);
  else if (what == "weak") give_fx(i, "vulnerable", secs);
  else if (what == "reveal" && by >= 0) reveal_to(M, M.seats[by].team, where(i), mob_of(i));
}
static void also(int i, int src, const json& s) {
  if (auto a = s.find("also"); a != s.end() && a->is_object())
    for (auto& [k, v] : a->items()) if (v.is_number()) afflict(i, src, k, v.get<float>());
}
// the foes a step catches at `at` (going `dir`)
static std::vector<int> caught(int src, const json& s, glm::vec3 at, glm::vec3 dir, float r, bool through, bool face) {
  std::vector<int> out;
  Match& M = *g_cur->match;
  const std::string shape = s.value("shape", "circle");
  const glm::vec3 f = normalized(glm::vec3(dir.x, 0, dir.z));
  const bool team = s.value("team", false);
  for (int i = 0; i < (int)M.seats.size(); i++) {
    if ((!foes(src, i) && !team) || !live(i) || has_st(tac(), i, "phased")) continue;
    const glm::vec3 p = where(i);
    glm::vec3 d = p - at;
    d.y = 0;
    const float l = glm::length(d), along = glm::dot(d, f);
    if (shape == "line") { if (along < -0.5f || along > jn(s, "len", r) || glm::length(d - f * along) > jn(s, "wide", 3) * 0.5f) continue; }
    else if (shape == "cone") { if (l > jn(s, "len", r) || (l > 0.5f && along / l < cosf(glm::radians(jn(s, "deg", 60) * 0.5f)))) continue; }
    else if (shape != "all" && (l > r || fabsf(p.y - at.y) > 4)) continue;
    if (!through && shape != "all" && !g_cur->arena->clear(at + EYE_, p + EYE_)) continue;
    if (face && l > 0.3f && glm::dot(facing(i), -d / l) < 0.3f) continue; // turned away: spared
    out.push_back(i);
  }
  return out;
}
static glm::vec3 player_pick(glm::vec3 o, glm::vec3 dir, float reach) { // a called ability: the map's waypoint, else the view ahead
  glm::vec3 w = Map::waypoint(*g_cur);
  if (w.x < FAR_ * 0.5f && flat(w, o) <= reach) {
    if (float y = g_cur->arena->floor_at(glm::vec3(w.x, std::max(w.y, o.y) + 2, w.z)); y > -1e8f) w.y = y; // the floor there, not a roof over it
    return w;
  }
  return cast_point(*g_cur, o, dir, reach);
}
static glm::vec3 land(int src, const json& s, glm::vec3& dir) {
  const glm::vec3 o = where(src), aim = g_aim;
  dir = facing(src);
  const float ahead = jn(s, "ahead", 0), reach = jn(s, "reach", std::max(ahead, 30.0f));
  const bool called = s.value("far", false), through = s.value("through", false);
  const bool aimed = aim.x < FAR_ * 0.5f;
  if (aimed && flat(aim, o) > 0.3f) dir = normalized(glm::vec3(aim.x - o.x, 0, aim.z - o.z));
  if (s.value("self", false) || (ahead <= 0 && !called)) return o;
  if (called) {
    if (!aimed) return seat_of(src)->player ? player_pick(o, dir, reach) : cast_point(*g_cur, o, dir, std::max(ahead, 10.0f));
    return flat(aim, o) <= reach ? aim : cast_point(*g_cur, o, dir, reach);
  }
  const float d = aimed ? std::min(flat(aim, o), reach) : ahead;
  if (!through) return cast_point(*g_cur, o, dir, d);
  glm::vec3 p = o + dir * d;
  if (float y = g_cur->arena->floor_at(p + glm::vec3(0, 2, 0)); y > -1e8f) p.y = y;
  return p;
}
static void launch(int src, const json& s, Act act, const char* kind) {
  if (!live(src)) return;
  Tac& t = tac();
  glm::vec3 dir;
  const glm::vec3 at = land(src, s, dir);
  if (!s.value("self", false) && (jn(s, "ahead", 0) > 0 || s.value("far", false))) // thrown or called: a foe's interceptor near where it lands takes it
    for (auto& z : t.zones)
      if (z.kind == "intercept" && !z.spent && foes(z.seat, src) && flat(z.at, at) <= z.r) {
        z.n++, t.fired["intercept"]++, say("intercepted", kind);
        return;
      }
  const int spots = std::max(1, (int)jn(s, "spots", 1)), team = seat_of(src)->team;
  const glm::vec3 side(-dir.z, 0, dir.x);
  for (int k = 0; k < spots; k++) {
    glm::vec3 p = at;
    if (spots > 1) {
      p += s.value("row", false) ? dir * (k * jn(s, "spread", 4)) : side * ((k - (spots - 1) * 0.5f) * jn(s, "spread", 4));
      if (float y = g_cur->arena->floor_at(p + glm::vec3(0, 2, 0)); y > -1e8f) p.y = y;
    }
    int n = std::max(1, (int)jn(s, "n", 1));
    double wait = jn(s, "delay", 0) + k * jn(s, "stagger", 0);
    Flight fl;
    if (const json th = s.value("throw", json()); th.is_object() && spots == 1 && g_cur->arena) {
      const glm::vec3 from = where(src) + glm::vec3(0, 1.5f, 0) + dir * 0.3f;
      const std::string when = th.value("burst", "fuse");
      fl = fly_nade(*g_cur, from, throw_v(*g_cur, src, th, at, dir, from), th, (float)(when == "fuse" ? wait : 6.0));
      const float rest = fl.rest >= 0 ? fl.rest : (float)fl.pts.size() / 60;
      const float lands = when == "ground" ? (fl.ground >= 0 ? fl.ground : rest) : when == "rest" ? rest : (float)wait;
      if (when != "fuse") wait = lands + (when == "rest" ? wait : 0);
      const size_t i = std::min(fl.pts.size() - 1, (size_t)lroundf(lands * 60));
      if (!fl.pts.empty()) p = fl.pts[i], fl.pts.resize(i + 1);
      std::erase_if(fl.hops, [&](float h) { return h > lands; });
      say("grenade_throw", who(src));
    }
    const float trigger = jn(s, "trigger", 0);
    if (wait <= 0 && trigger <= 0) act(src, s, p, dir), n--, wait = jn(s, "every", 1);
    if (n <= 0) continue;
    Tac::Zone z;
    z.kind = "later", z.id = kind, z.at = p, z.dir = dir, z.seat = src, z.team = team, z.n = n, z.step = s, z.act = act;
    z.trigger = trigger, z.armed = trigger > 0, z.hidden = s.value("hidden", trigger > 0), z.hp = jn(s, "hp", 0), z.follow = s.value("follow", false);
    z.r = std::max(trigger, jn(s, kind, 3));
    z.path = std::move(fl.pts), z.hops = std::move(fl.hops), z.fly0 = t.clock;
    z.t0 = z.next = t.clock + wait;
    z.until = z.armed ? t.clock + jn(s, "life", 600) : z.t0 + n * jn(s, "every", 1) + 0.5;
    t.zones.push_back(std::move(z));
  }
}
static Tac::Zone& place(const char* kind, int src, const json& s, glm::vec3 at, glm::vec3 dir, float r, float secs) { // a zone left by src
  Tac& t = tac();
  Tac::Zone z;
  z.kind = kind, z.at = at, z.dir = normalized(glm::vec3(dir.x, 0, dir.z)), z.r = r, z.until = t.clock + secs, z.seat = src, z.team = seat_of(src)->team;
  z.hp = jn(s, "hp", 0), z.hidden = s.value("hidden", false), z.step = s, z.next = t.clock, z.id = g_cast_id;
  t.zones.push_back(std::move(z));
  return t.zones.back();
}

// smoke-vision-block: a cloud no one sees through (Tac::unseen, the drawn dome)
static void act_smoke(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  if (s.value("douse", false))
    for (auto& z : tac().zones)
      if (z.kind == "fire" && !z.spent && flat(z.at, at) < jn(s, "smoke", 3) + z.r) z.spent = true, say("fire_out", who(src));
  place("smoke", src, s, at, dir, jn(s, "smoke", 3), jn(s, "secs", 8));
  tac().fired["smoke"]++, say("smoke_up", who(src));
}
// slow-field: a lingering field (foes in it slowed), or with a "shape" one sweep that slows what it catches
static void act_field(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  if (s.contains("shape")) {
    for (int i : caught(src, s, at, dir, jn(s, "field", 5), s.value("through", false), false)) afflict(i, src, "chill", jn(s, "secs", 3)), also(i, src, s);
    return;
  }
  place("field", src, s, at, dir, jn(s, "field", 3), jn(s, "secs", 8));
  tac().fired["field"]++, say("field_up", who(src));
}
// tripwire-trap: the first foe in it springs it ("fx": the statuses it gets for "fx_s"; without: slowed and revealed)
static void act_snare(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  place("snare", src, s, at, dir, jn(s, "snare", 3), jn(s, "secs", 8)).dmg = jn(s, "hurt", 0);
  say("trap_set", who(src));
}
// explosives: a blast, falling off from the middle
static void act_impact(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  const float r = jn(s, "impact", 3), dmg = jn(s, "hurt", 24);
  for (int i : caught(src, s, at, dir, r, s.value("through", false), false)) hurt_seat(i, src, dmg * (1.0f - 0.65f * flat(where(i), at) / r), at), also(i, src, s);
  tac().fired["impact"]++, say("blast", who(src));
}
static void act_dash(int src, const json& s, glm::vec3, glm::vec3 f) { // dash: a burst along the way it goes
  glm::vec3 p = where(src), knee(0, 0.9f, 0);
  float go = 0, len = jn(s, "dash", 5);
  while (go + 0.25f <= len && g_cur->arena->clear(p + knee + f * go, p + knee + f * (go + 0.25f + 0.35f))) go += 0.25f;
  shove(src, f * go);
  g_cur->sfx_at("dash", p);
  tac().fired["dash"]++, say("dashed", who(src));
}
// ability-heal: the most hurt team mate in range (or "all", or "self"; "others": not the caster), at once or over "secs"
static void act_mend(int src, const json& s, glm::vec3, glm::vec3) {
  Match& M = *g_cur->match;
  Tac& t = tac();
  const glm::vec3 me = where(src);
  const float range = jn(s, "range", 10), hp = jn(s, "mend", 6), secs = jn(s, "secs", 0);
  std::vector<int> to;
  int best = -1;
  for (int i = 0; i < (int)M.seats.size(); i++) {
    if (M.seats[i].team != M.seats[src].team || !live(i) || flat(where(i), me) > range) continue;
    if ((s.value("self", false) && i != src) || (s.value("others", false) && i == src)) continue;
    if (s.value("all", false)) to.push_back(i);
    else if (hp_share(i) < 1 && (best < 0 || hp_share(i) < hp_share(best))) best = i;
  }
  if (best >= 0) to.push_back(best);
  for (int i : to) {
    say("healed", who(i)), t.fired["mend"]++;
    if (secs <= 0) { heal_seat(i, hp, 0); continue; }
    place("mend", src, s, where(i), glm::vec3(0, 0, 1), 0, secs).target = i;
    t.zones.back().dmg = hp / secs;
  }
}
// recon-reveal: foes in range (through walls unless "sight") shown to the whole team and on its minimap for "secs"
static void act_reveal(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  for (int i : caught(src, s, at, dir, jn(s, "reveal", 25), s.value("through", !s.value("sight", false)), false)) afflict(i, src, "reveal", jn(s, "secs", 3)), also(i, src, s);
  tac().fired["reveal"]++;
}
static bool M_blind_min(const json& s, float secs) { return secs < jn(s, "min_s", 0); }
// flash-blind: with "ahead" (or a shape) it bursts there and blinds the foes facing it ("near": shortens their sight
// instead); without, the foes in front of the caster
static void act_blind(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  const std::string what = s.value("near", false) ? "near" : "blind";
  const float secs = jn(s, "blind", 2.5f), range = jn(s, "range", 12);
  std::vector<int> hit;
  if (jn(s, "ahead", 0) <= 0 && !s.contains("shape") && !s.value("far", false)) { // the first form: the foes in front
    Match& M = *g_cur->match;
    const glm::vec3 me = where(src), f = facing(src);
    for (int i = 0; i < (int)M.seats.size(); i++) {
      if (!foes(src, i) || !live(i) || has_st(tac(), i, "phased")) continue;
      glm::vec3 p = where(i), to = p - me;
      if (glm::length(to) > range || glm::dot(normalized(glm::vec3(to.x, 0, to.z)), f) < 0.3f) continue;
      if (g_cur->arena->clear(me + EYE_, p + EYE_)) hit.push_back(i);
    }
  } else hit = caught(src, s, s.contains("throw") ? at - EYE_ : at, dir, range, s.value("through", false), s.value("facing", !s.contains("shape") && !s.contains("angles")));
  for (int i : hit) {
    float k = 1;
    if (s.contains("angles")) {
      const glm::vec3 to = at - where(i);
      const float d = flat(at, where(i)), full = jn(s, "full", range);
      const float deg = glm::degrees(acosf(std::clamp(glm::dot(facing(i), normalized(glm::vec3(to.x, 0, to.z))), -1.0f, 1.0f)));
      const json& an = s["angles"], &mul = s.value("angle_mul", json::array({1.0, 0.5, 0.1}));
      k = deg <= an[0].get<float>() ? mul[0].get<float>() : deg <= an[1].get<float>() ? mul[1].get<float>() : mul[2].get<float>();
      if (d > full) k *= std::max(0.0f, 1 - (d - full) / std::max(0.1f, range - full));
      if (M_blind_min(s, secs * k)) continue;
    }
    afflict(i, src, what, secs * k), also(i, src, s);
  }
  tac().fired["blind"]++, say("flash", who(src));
}
// area-denial-fire: a burning (acid, swarm, vine) floor: "dps" to foes in it, "fx" statuses, "heal" the caster in it
static void act_fire(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  for (auto& z : tac().zones)
    if (z.kind == "smoke" && !z.spent && z.step.value("douse", false) && flat(z.at, at) < z.r) return void(say("fire_out", who(src)));
  place("fire", src, s, at, dir, jn(s, "fire", 3), jn(s, "secs", 6)).dmg = jn(s, "dps", 20);
  tac().fired["fire"]++, say("fire_up", who(src));
}
// deployable-wall: one or more segments ("along" the way it goes, else across; "pair" two at a gap; "cross" a second
// across the first); "solid" stops bodies and bullets (a level solid), else sight only; "burn" / "slow" those crossing;
// "speed" m/s it moves on for "travel" s
static void wall_solid(Game& g, const Tac::Zone& z, bool on) {
  if (z.solid < 0 || z.solid >= (int)g.level.solids.size()) return;
  const glm::vec3 d = z.b - z.at, c = (z.at + z.b) * 0.5f;
  g.level.solids[z.solid] = {glm::vec3(c.x, on ? z.at.y + z.r * 0.5f : -1e4f, c.z), glm::vec3(std::max(0.5f, glm::length(glm::vec2(d.x, d.z))), z.r, 0.5f), atan2f(-d.z, d.x)};
  if (g.arena && g.arena->mobs.nav.on)
    g.arena->mobs.nav.changed(glm::min(z.at, z.b) - glm::vec3(0.6f, 0, 0.6f), glm::max(z.at, z.b) + glm::vec3(0.6f, z.r, 0.6f));
}
static int solid_slot(Game& g) {
  Tac& t = *g.tac;
  if (!t.free_solids.empty()) { int k = t.free_solids.back(); t.free_solids.pop_back(); return k; }
  g.level.solids.push_back({glm::vec3(0, -1e4f, 0), glm::vec3(1), 0});
  return (int)g.level.solids.size() - 1;
}
static void act_wall(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  Tac& t = tac();
  const float len = jn(s, "wall", 8), gap = jn(s, "pair", 0);
  const bool along = s.value("along", false);
  const glm::vec3 f = normalized(glm::vec3(dir.x, 0, dir.z)), side(-f.z, 0, f.x), a = along ? f : side, o = along ? side : f;
  const glm::vec3 c = along ? at + f * (len * 0.5f) : at;
  std::vector<glm::vec3> mids;
  if (gap > 0) mids = {c + o * (gap * 0.5f), c - o * (gap * 0.5f)};
  else mids = {c};
  std::vector<std::pair<glm::vec3, glm::vec3>> segs;
  for (auto m : mids) segs.push_back({m - a * (len * 0.5f), m + a * (len * 0.5f)});
  if (s.value("cross", false)) segs.push_back({at - o * (len * 0.5f), at + o * (len * 0.5f)});
  for (auto& [p, q] : segs) {
    Tac::Zone& z = place("wall", src, s, p, f, jn(s, "tall", 3), jn(s, "secs", 10));
    z.b = q, z.speed = jn(s, "speed", 0), z.next = t.clock + jn(s, "travel", 2);
    if (s.value("solid", false)) z.solid = solid_slot(*g_cur), wall_solid(*g_cur, z, true);
  }
  t.fired["wall"]++, say("wall_up", who(src));
}
// deployable-turret: shoots the nearest foe it sees in the half circle it faces
static void act_turret(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  Tac::Zone& z = place("turret", src, s, at, dir, jn(s, "turret", 15), jn(s, "secs", 600));
  z.dmg = jn(s, "hurt", 6), z.hp = jn(s, "hp", 80);
  say("turret_up", who(src));
}
// recon-drone: flies on ("speed"; 0: a fixed camera) and pulses: foes it sees in range revealed; "darts" marks the
// first for "dart" s; "mute" suppresses what it finds
static void act_drone(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  const bool fixed = jn(s, "speed", 6) <= 0;
  Tac::Zone& z = place("drone", src, s, fixed ? at : where(src) + dir * 0.8f + glm::vec3(0, 1.2f, 0), dir, jn(s, "drone", 10), jn(s, "secs", 7));
  z.speed = jn(s, "speed", 6), z.hp = jn(s, "hp", 30), z.n = (int)jn(s, "darts", 1), z.next = tac().clock + 0.4;
  say("drone_out", who(src));
}
// seeker-bot: "count" of them; each goes for a foe within "lock" m it sees ("track": through walls), else straight on,
// and gives the first it reaches "hit" ({"blind": s, "daze": s, "near": s, "held": s, "reveal": s, "hurt": hp, "blast": m})
static void act_seeker(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  for (int k = 0; k < std::max(1, (int)jn(s, "count", 1)); k++) {
    Tac::Zone& z = place("seeker", src, s, where(src) + dir * 1.0f, dir, jn(s, "lock", 12), jn(s, "secs", 6));
    z.speed = jn(s, "seeker", 7), z.hp = jn(s, "hp", 20), z.n = k;
  }
  say("seeker_out", who(src));
}
// decoy-clone: walks on making steps; foes who look at it turn to it, and when it is shot (or watched long) it bursts and
// blinds the foes facing it
static void act_decoy(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  if (s.value("shots", false)) {
    Tac::Zone& z = place("decoy_shots", src, s, at, dir, jn(s, "pop_r", 2), jn(s, "secs", 15));
    z.dmg = jn(s, "pop", 5);
    return say("decoy_out", who(src));
  }
  Tac::Zone& z = place("decoy", src, s, where(src) + dir * 0.6f, dir, jn(s, "range", 10), jn(s, "secs", 4));
  z.speed = jn(s, "decoy", 4), z.dmg = jn(s, "flash", 2);
  say("decoy_out", who(src));
}
// area-strike: called onto a point (the warning is the step's "delay"): one burst ("hurt"), or "dps" for "secs"
static void act_strike(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  const float r = jn(s, "strike", 4), secs = jn(s, "secs", 0);
  tac().fired["strike"]++, say("strike", who(src));
  if (secs <= 0) {
    if (s.value("lin", false)) g_dmg_kind = "grenades", g_pen = jn(s, "pen", 0);
    for (int i : caught(src, s, at, dir, r, !s.value("walls", false), false))
      hurt_seat(i, src, s.value("lin", false) ? jn(s, "hurt", 60) * std::max(0.0f, 1 - flat(where(i), at) / r) : jn(s, "hurt", 60), at);
    g_dmg_kind = nullptr, g_pen = 0;
    if (const json boom = s.value("boom", json()); boom.is_object()) {
      for (auto& f : boom.value("fx", json::array()))
        if (f.is_string() && !fx_spawn(g_cur->level, f.get<std::string>(), at + glm::vec3(0, 0.6f, 0)) && g_cur->arena) g_cur->arena->mobs._puff(at);
      g_cur->sfx_at(boom.value("sound", "explosion"), at);
      say("blast_burst", who(src));
    }
    if (float hole = jn(s, "hole", 0); hole > 0)
      for (auto& z : tac().zones)
        if (z.kind == "smoke" && !z.spent && flat(z.at, at) < z.r + hole) z.acc = (float)(tac().clock + jn(s, "hole_s", 2.5f)), z.b = at, z.trigger = hole;
    return;
  }
  place("strike", src, s, at, dir, r, secs).dmg = jn(s, "dps", 60);
}
static void act_daze(int src, const json& s, glm::vec3 at, glm::vec3 dir) { // concuss-stun: dazed (slow, poor aim) for "secs"
  for (int i : caught(src, s, at, dir, jn(s, "daze", 5), s.value("through", false), false)) afflict(i, src, "daze", jn(s, "secs", 3)), also(i, src, s);
  tac().fired["daze"]++, say("quake", who(src));
}
static void act_hold(int src, const json& s, glm::vec3 at, glm::vec3 dir) { // detain: held in place (no move, shot, ability, plant or defuse)
  for (int i : caught(src, s, at, dir, jn(s, "hold", 5), s.value("through", false), false)) afflict(i, src, "held", jn(s, "secs", 3)), also(i, src, s);
  tac().fired["hold"]++, say("hold", who(src));
}
// pull-gravity: a well that pulls foes to its middle for "secs", then makes those still in it vulnerable ("weak" s);
// "first": the first foe along the line is held and dragged ("speed" m/s) and hurt ("dps")
static void act_pull(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  Tac& t = tac();
  const float secs = jn(s, "secs", 3);
  if (s.value("first", false)) {
    int best = -1;
    for (int i : caught(src, s, at, dir, jn(s, "len", 20), false, false))
      if (best < 0 || flat(where(i), at) < flat(where(best), at)) best = i;
    if (best < 0) return;
    afflict(best, src, "held", secs);
    Tac::Zone& z = place("drag", src, s, where(best), dir, 1, secs);
    z.target = best, z.speed = jn(s, "speed", 2), z.dmg = jn(s, "dps", 15);
    t.fired["pull"]++, say("pulled", who(best));
    return;
  }
  Tac::Zone& z = place("well", src, s, at, dir, jn(s, "pull", 5), secs);
  z.speed = jn(s, "speed", 4), z.dmg = jn(s, "weak", 4);
  t.fired["pull"]++, say("well", who(src));
}
// vulnerable-debuff: those caught take more damage for "secs"; "decay": health drained toward 1
static void act_weak(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  for (int i : caught(src, s, at, dir, jn(s, "weak", 5), s.value("through", false), false)) {
    afflict(i, src, "weak", jn(s, "secs", 4)), also(i, src, s);
    if (float d = std::min(jn(s, "decay", 0), hp_of(i) - 1); d > 0) afflict(i, src, "decay", 1), hurt_seat(i, src, d, at);
  }
  tac().fired["weak"]++;
}
static void act_mute(int src, const json& s, glm::vec3 at, glm::vec3 dir) { // suppress-abilities: no ability for "secs"
  for (int i : caught(src, s, at, dir, jn(s, "mute", 6), s.value("through", false), false)) afflict(i, src, "mute", jn(s, "secs", 4)), also(i, src, s);
  tac().fired["mute"]++, say("suppress_pulse", who(src));
}
static void act_jam(int src, const json& s, glm::vec3 at, glm::vec3 dir) { // jam-weapons: a field where no main gun fires
  place("jam", src, s, at, dir, jn(s, "jam", 10), jn(s, "secs", 8));
  tac().fired["jam"]++, say("jam_up", who(src));
}
// self-revive-return: a mark where the caster stands; "back": death (dies before "secs": back here at full health),
// time (back here after "secs"), earn (dies before "secs": up again where it fell, but must take a foe within "earn" s)
static void act_back(int src, const json& s, glm::vec3, glm::vec3) {
  Tac& t = tac();
  t.marks[src] = {s.value("back", "death"), where(src), t.clock + jn(s, "secs", 10), jn(s, "earn", 12)};
  t.fired["back"]++, say("mark_set", who(src));
}
// self-buff: "fx" kinds (default frenzy) on the caster and team mates within "range" for "buff" s; "zone": a beacon
// of that radius that gives it to team mates in it; "plate" extra health; "heal"; "resist" (no slows or stuns, those
// on now cured); "on_kill": a kill in that time gives that much extra health
static void boost(int i, const json& s, float secs) {
  Tac& t = tac();
  json fx = s.value("fx", json("frenzy"));
  for (auto& k : fx.is_array() ? fx : json::array({fx})) give_fx(i, k.get<std::string>(), secs);
  status_on(i, "boosted", secs);
  if (float p = jn(s, "plate", 0); p > 0) heal_seat(i, p, p);
  if (float h = jn(s, "heal", 0); h > 0) heal_seat(i, h, 0);
  if (s.value("resist", false)) {
    status_on(i, "evolved", secs);
    if (seat_of(i)->player) g_cur->arena->life.fx.cure("harm");
    else if (auto c = mob_of(i)) c->fx.cure("harm");
  }
  if (float k = jn(s, "on_kill", 0); k > 0) t.st[i]["@kill_plate"] = k, t.st[i]["@kill_until"] = t.clock + secs;
}
static void act_buff(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  Tac& t = tac();
  Match& M = *g_cur->match;
  const float secs = jn(s, "buff", 8), range = jn(s, "range", 0);
  t.fired["buff"]++;
  if (float r = jn(s, "zone", 0); r > 0) {
    place("beacon", src, s, at, dir, r, secs);
    return say("beacon_up", who(src));
  }
  for (int i = 0; i < (int)M.seats.size(); i++)
    if (M.seats[i].team == M.seats[src].team && live(i) && (i == src || (range > 0 && flat(where(i), where(src)) <= range))) boost(i, s, secs);
}
// phase-intangible: for "phase" s nothing sees or hurts the caster and it cannot shoot; "fx" (default haste); "scout"
// m: foes that near revealed each second
static void act_phase(int src, const json& s, glm::vec3, glm::vec3) {
  Tac& t = tac();
  const float secs = jn(s, "phase", 3);
  status_on(src, "phased", secs);
  json fx = s.value("fx", json("haste"));
  for (auto& k : fx.is_array() ? fx : json::array({fx})) give_fx(src, k.get<std::string>(), secs);
  give_fx(src, "phased", secs);
  if (seat_of(src)->player) t.player_hp0 = g_cur->arena->life.hp;
  if (float r = jn(s, "scout", 0); r > 0) {
    Tac::Zone z;
    z.kind = "later", z.id = "reveal", z.at = where(src), z.seat = src, z.team = seat_of(src)->team, z.n = (int)secs, z.follow = true, z.act = act_reveal;
    z.step = {{"reveal", r}, {"sight", true}, {"secs", 1.5}, {"every", 1}}, z.t0 = z.next = t.clock + 0.5, z.until = t.clock + secs + 1;
    t.zones.push_back(std::move(z));
  }
  t.fired["phase"]++;
}
// ability-weapon: "weapon": a gun kind of the record's "guns" in hand for "secs" or until its "shots" are gone
// ("per_charge": a shot more for each charge left, all spent; "refill": the magazine back on a kill; "kill_slow": a
// slowing field where its kill fell); "beam": a line of that damage through walls ("len", "wide")
static void unequip(Game& g, int i) {
  Tac& t = *g.tac;
  if (i < 0 || i >= (int)t.weapon.size() || t.weapon[i].gun.empty()) return;
  Tac::Held h = t.weapon[i];
  t.weapon[i] = {};
  Match::Seat& s = g.match->seats[i];
  if (s.player && g.guns) {
    auto& carry = g.guns->carry;
    carry.erase(std::remove(carry.begin(), carry.end(), h.gun), carry.end());
    g.guns->sel = -1, g.guns->pick(0);
  } else if (auto c = s.mob.lock(); c && c->brain && c->brain->gun == h.gun) c->brain->gun = h.was, c->brain->mag = h.mag_was, c->brain->reserve = h.res_was;
  g_cur = &g, say("weapon_down", h.gun);
}
static void act_weapon(int src, const json& s, glm::vec3, glm::vec3 dir) {
  Tac& t = tac();
  Game& g = *g_cur;
  if (float beam = jn(s, "beam", 0); beam > 0) {
    for (int i : caught(src, s, where(src), dir, jn(s, "len", 60), true, false)) hurt_seat(i, src, beam, where(src));
    t.fired["weapon"]++, say("beam", who(src));
    return;
  }
  const std::string gun = s.value("weapon", "");
  if (!g.guns || !g.guns->kinds.count(gun)) return;
  const GunKind& k = g.guns->kinds[gun];
  int shots = (int)jn(s, "shots", (float)std::max(1, g.guns->clip_size(k)));
  if (s.value("per_charge", false)) shots *= 1 + std::max(0, t.left[src][g_cast_id] - 1), t.left[src][g_cast_id] = 1; // the cast takes the last
  unequip(g, src);
  Tac::Held h{gun, "", g_cast_id, t.clock + jn(s, "secs", 30), s.contains("refill") ? shots : 0};
  h.kill_slow = jn(s, "kill_slow", 0);
  if (seat_of(src)->player) {
    g.guns->carry.insert(g.guns->carry.begin(), gun), g.guns->mag[gun] = shots, g.guns->ammo[k.ammo] = 0;
    g.guns->sel = -1, g.guns->pick(0);
  } else if (auto c = mob_of(src); c && c->brain) {
    h.was = c->brain->gun, h.mag_was = c->brain->mag, h.res_was = c->brain->reserve;
    c->brain->gun = gun, c->brain->mag = shots, c->brain->reserve = 0;
  } else return;
  t.weapon[src] = h;
  if (s.contains("fx")) for (auto& f : s["fx"].is_array() ? s["fx"] : json::array({s["fx"]})) give_fx(src, f.get<std::string>(), jn(s, "secs", 30));
  t.fired["weapon"]++, say("weapon_up", gun);
}
// duel-isolate: the first foe in front ("len" m) and the caster are put in a closed room ("duel" m half size, "lift" m
// above) for "secs"; when one falls or time is up the one standing goes back
static void end_duel(Game& g, bool back) { // back: the two put where they stood (not at a round's start)
  Tac& t = *g.tac;
  if (t.duel.a < 0) return;
  for (int k : t.duel.slots) if (k < (int)g.level.solids.size()) g.level.solids[k].centre.y = -1e4f, t.free_solids.push_back(k);
  g_cur = &g;
  int a = t.duel.a, b = t.duel.b;
  if (back && live(a)) put(a, t.duel.back_a);
  if (back && live(b)) put(b, t.duel.back_b);
  say("duel_end", live(a) && !live(b) ? who(a) : live(b) && !live(a) ? who(b) : "");
  t.duel = {};
}
static void act_duel(int src, const json& s, glm::vec3, glm::vec3 dir) {
  Tac& t = tac();
  Game& g = *g_cur;
  if (t.duel.a >= 0) return void(g_refund = true);
  json line = {{"shape", "line"}, {"len", jn(s, "len", 25)}, {"wide", jn(s, "wide", 2.5f)}};
  int best = -1;
  for (int i : caught(src, line, where(src), dir, 25, false, false))
    if (best < 0 || flat(where(i), where(src)) < flat(where(best), where(src))) best = i;
  if (best < 0) return void(g_refund = true); // nobody in front: the ultimate is kept
  const float R = jn(s, "duel", 6);
  const glm::vec3 c = where(src) + glm::vec3(0, jn(s, "lift", 60), 0);
  t.duel = {src, best, where(src), where(best), t.clock + jn(s, "secs", 12), {}};
  const Solid room[] = {{c - glm::vec3(0, 0.5f, 0), glm::vec3(2 * R, 1, 2 * R), 0}, {c + glm::vec3(R, 2, 0), glm::vec3(0.5f, 4, 2 * R), 0},
                        {c - glm::vec3(R, -2, 0), glm::vec3(0.5f, 4, 2 * R), 0}, {c + glm::vec3(0, 2, R), glm::vec3(2 * R, 4, 0.5f), 0},
                        {c - glm::vec3(0, -2, R), glm::vec3(2 * R, 4, 0.5f), 0}};
  for (const Solid& b : room) {
    const int k = solid_slot(g);
    g.level.solids[k] = b, t.duel.slots.push_back(k);
  }
  put(src, c - glm::vec3(R * 0.6f, 0, 0)), put(best, c + glm::vec3(R * 0.6f, 0, 0));
  t.fired["duel"]++, say("duel_start", who(best));
}
static void act_intercept(int src, const json& s, glm::vec3 at, glm::vec3 dir) { // destroy-thrown-abilities: foes' throws landing near it are gone
  place("intercept", src, s, at, dir, jn(s, "intercept", 8), jn(s, "secs", 30)).hp = jn(s, "hp", 60);
  say("interceptor_up", who(src));
}
// teleport: to where it lands (after the step's "delay": the channel); "anchor": the first cast leaves one (the charge
// kept), the next goes to it (within "near" m when set); "keep": the anchor stays and the charge is kept
static void act_warp(int src, const json& s, glm::vec3 at, glm::vec3 dir) {
  Tac& t = tac();
  if (s.value("anchor", false)) {
    for (auto& z : t.zones)
      if (z.kind == "anchor" && !z.spent && z.seat == src && z.id == g_cast_id) {
        if (jn(s, "near", 0) > 0 && flat(z.at, where(src)) > jn(s, "near", 0)) return void(g_refund = true); // too far from it: nothing happens
        put(src, z.at);
        if (s.value("keep", false)) g_refund = true;
        else z.spent = true;
        t.fired["warp"]++, say("teleported", who(src));
        return;
      }
    place("anchor", src, s, at, dir, 1, jn(s, "secs", 120));
    g_refund = true, say("anchor_set", who(src));
    return;
  }
  put(src, at);
  t.fired["warp"]++, say("teleported", who(src));
}

static void verbs() {
  using J = AbWorld::Job;
  using T = std::vector<int>;
  auto via = [](const char* name, Act act, const char* words) { // the verb: launch() then the act; its line of a description
    std::string w = words;
    Abl::verb(name, [name, act](AbWorld&, const J& j, const T&) { launch(j.src, j.step, act, name); },
              [w](const json&, const std::string& n) { return w + " " + n; });
  };
  via("smoke", act_smoke, "a smoke cloud of");
  via("field", act_field, "a slowing field of");
  via("snare", act_snare, "a snare of");
  via("impact", act_impact, "blast radius");
  via("dash", act_dash, "dash");
  via("mend", act_mend, "heal");
  via("reveal", act_reveal, "reveal foes within");
  via("blind", act_blind, "blinds foes for");
  via("fire", act_fire, "a burning floor of");
  via("wall", act_wall, "a wall of");
  via("turret", act_turret, "a turret watching");
  via("drone", act_drone, "a drone seeing");
  via("seeker", act_seeker, "a seeker at");
  via("decoy", act_decoy, "a decoy walking at");
  via("strike", act_strike, "a strike of");
  via("daze", act_daze, "dazes foes within");
  via("hold", act_hold, "holds foes within");
  via("pull", act_pull, "pulls foes within");
  via("weak", act_weak, "makes foes vulnerable within");
  via("mute", act_mute, "suppresses foes within");
  via("jam", act_jam, "jams guns within");
  via("back", act_back, "marks a return:");
  via("buff", act_buff, "a boost for");
  via("phase", act_phase, "unseen and untouchable for");
  via("weapon", act_weapon, "an ability weapon:");
  via("duel", act_duel, "a duel room of");
  via("intercept", act_intercept, "an interceptor of");
  via("warp", act_warp, "teleport:");
  Abl::verb("lift", [](AbWorld&, const J& j, const T&) {
    if (!live(j.src)) return;
    if (seat_of(j.src)->player) {
      g_cur->player.velocity.y = jn(j.step, "lift", 7);
      g_cur->player.on_floor = false;
    } else if (auto mob = seat_of(j.src)->mob.lock()) {
      const glm::vec3 head(0, 1.3f, 0), hop(0, 0.7f, 0);
      if (g_cur->arena->clear(mob->p + head, mob->p + head + hop)) mob->p += hop;
    }
    tac().fired["lift"]++, say("launched", who(j.src));
  }, [](const json&, const std::string&) { return "lift off the ground"; });
  Abl::verb("revive", [](AbWorld&, const J& j, const T&) {
    if (g_cur->match->revive(*g_cur, j.src, jn(j.step, "revive", 6))) tac().fired["revive"]++, say("revived", "ally");
  }, [](const json&, const std::string& n) { return "revive an ally within " + n + " m"; });
  Abl::verb("plate", [](AbWorld&, const J& j, const T&) {
    Match& M = *g_cur->match;
    glm::vec3 me = where(j.src);
    for (int i = 0; i < (int)M.seats.size(); i++)
      if (M.seats[i].team == M.seats[j.src].team && M.seats[i].alive && flat(where(i), me) <= jn(j.step, "range", 6)) heal_seat(i, jn(j.step, "plate", 6), jn(j.step, "plate", 6));
  }, [](const json&, const std::string& n) { return "plate " + n; });
}

// ---------- C2: the zones each step, the bots' answers to them ----------
static bool cross2(glm::vec2 p, glm::vec2 p2, glm::vec2 q, glm::vec2 q2) { // two flat segments cross
  auto c = [](glm::vec2 a, glm::vec2 b) { return a.x * b.y - a.y * b.x; };
  const glm::vec2 r = p2 - p, s = q2 - q;
  const float d = c(r, s);
  if (fabsf(d) < 1e-6f) return false;
  const float u = c(q - p, s) / d, v = c(q - p, r) / d;
  return u >= 0 && u <= 1 && v >= 0 && v <= 1;
}
static float seg_gap(glm::vec3 p, glm::vec3 a, glm::vec3 b) { // flat distance from p to the segment a-b
  glm::vec2 P(p.x, p.z), A(a.x, a.z), B(b.x, b.z), d = B - A;
  float l2 = glm::dot(d, d), s = l2 > 0 ? std::clamp(glm::dot(P - A, d) / l2, 0.0f, 1.0f) : 0;
  return glm::length(P - (A + d * s));
}
static bool smoked(const Tac& t, glm::vec3 eye, glm::vec3 at) { // a smoke cloud or a sight wall between
  const glm::vec2 a(eye.x, eye.z), e(at.x, at.z);
  for (auto& z : t.zones) {
    if (z.kind == "smoke") {
      glm::vec2 d = e - a, c(z.at.x, z.at.z);
      float l2 = glm::dot(d, d), s = l2 > 0 ? std::clamp(glm::dot(c - a, d) / l2, 0.0f, 1.0f) : 0;
      const glm::vec2 q = a + d * s;
      if (z.acc > t.clock && (z.trigger <= 0 || glm::length(q - glm::vec2(z.b.x, z.b.z)) < z.trigger)) continue;
      if (glm::length(q - c) < z.r) return true;
    } else if (z.kind == "wall" && z.solid < 0 && cross2(a, e, glm::vec2(z.at.x, z.at.z), glm::vec2(z.b.x, z.b.z))) return true;
  }
  return false;
}
static const std::set<std::string> HARM = {"fire", "strike", "hold", "impact", "daze", "pull", "jam", "mute", "weak", "well", "field"};
static glm::vec3 way_out(const Tac& t, int team, glm::vec3 p) { // inside a foe's harm (or its wind-up): the nearest point out
  for (auto& z : t.zones) {
    if (z.team == team || z.spent || z.armed) continue;
    const bool bad = (z.kind == "later" && HARM.count(z.id) && !z.follow) || z.kind == "fire" || z.kind == "strike" || z.kind == "well" || z.kind == "jam";
    if (!bad || flat(p, z.at) > z.r + 0.8f) continue;
    glm::vec3 d = glm::vec3(p.x - z.at.x, 0, p.z - z.at.z);
    d = glm::length(d) > 0.2f ? glm::normalize(d) : glm::vec3(1, 0, 0);
    return z.at + d * (z.r + 2.5f);
  }
  return glm::vec3(FAR_);
}
glm::vec3 Tac::escape(const Game& g) const {
  if (!g.match || phase != "match") return glm::vec3(FAR_);
  for (auto& s : g.match->seats)
    if (s.player) {
      if (!s.alive) return glm::vec3(FAR_);
      glm::vec3 out = way_out(*this, s.team, g.player.position);
      return out.x < FAR_ * 0.5f ? out : g.ai && rope_on < 0 ? ai_link : glm::vec3(FAR_); // else a pad's or a line's near end
    }
  return glm::vec3(FAR_);
}
static bool device(const Tac::Zone& z) { return z.hp > 0 && !z.spent && z.kind != "decoy"; }
static glm::vec3 device_at(const Tac::Zone& z) { return z.kind == "wall" ? (z.at + z.b) * 0.5f : z.at; }
static void destroy(Game& g, Tac::Zone& z) {
  Tac& t = *g.tac;
  z.hp = 0, z.spent = true, t.shot_down++;
  if (z.kind == "wall" && z.solid >= 0) wall_solid(g, z, false), t.free_solids.push_back(z.solid), z.solid = -1;
  g_cur = &g, say("device_destroyed", z.kind == "later" ? z.id : z.kind);
}
// a seat with no foe in sight shoots the nearest foe device it sees (traps, turrets, drones, seekers, walls with health)
static bool shoot_devices(Game& g, Tac& t, int seat, glm::vec3 p, float& yaw, double dt, float dps) {
  int best = -1;
  for (int k = 0; k < (int)t.zones.size(); k++) {
    const Tac::Zone& z = t.zones[k];
    if (!device(z) || z.team == g.match->seats[seat].team) continue;
    const glm::vec3 at = device_at(z);
    const float d = flat(at, p);
    if (d > 14 || (z.hidden && d > 5) || !g.arena->clear(p + EYE_, at + glm::vec3(0, 0.5f, 0))) continue;
    if (best < 0 || d < flat(device_at(t.zones[best]), p)) best = k;
  }
  if (best < 0) return false;
  Tac::Zone& z = t.zones[best];
  const glm::vec3 to = device_at(z) - p;
  yaw = atan2f(to.x, to.z);
  if ((z.hp -= dps * (float)dt) <= 0) destroy(g, z);
  return true;
}
// a bot's answer to the foes' abilities: out of a harm zone (before its step), turned from a flash about to burst and
// shooting a device it sees (after)
static void answer_before(Game& g, Tac& t, int seat, Mob& c) {
  if (glm::vec3 out = way_out(t, g.match->seats[seat].team, c.p); out.x < FAR_ * 0.5f && c.brain) c.brain->goal = out, c.brain->doing = "out of a foe's zone";
}
static bool turn_from_flashes(Game& g, Tac& t, int seat, glm::vec3 p, float& yaw, bool player) {
  const float dodge = jn(t.rank_row(), "dodge", jn(t.spec, "dodge", 0.5f));
  for (auto& z : t.zones) {
    if (z.kind != "later" || z.id != "blind" || z.team == g.match->seats[seat].team || z.t0 - t.clock > 0.7 || z.t0 < t.clock || seat >= 32) continue;
    if (flat(z.at, p) > jn(z.step, "range", 12) || !g.arena->clear(p + EYE_, z.at + EYE_)) continue;
    if (((int)(z.t0 * 997) + seat * 37) % 100 >= (int)(dodge * 100)) continue; // the rank's (or the record's) "dodge" share turns away
    if (!(z.mask & (1u << seat))) z.mask |= 1u << seat, t.dodges++;
    const glm::vec3 away = p - z.at;
    yaw = player ? atan2f(away.x, away.z) + (float)PI : atan2f(away.x, away.z); // the player's yaw looks along -z
    return true;
  }
  return false;
}
static void answer_after(Game& g, Tac& t, int seat, Mob& c, double dt) {
  if (!c.brain) return;
  if (turn_from_flashes(g, t, seat, c.p, c.brain->yaw, false)) { c.brain->doing = "turn from a flash"; return; }
  for (auto& x : c.brain->seen) if (x.now) return; // a foe in sight first
  float dps = 20;
  if (g.guns && g.guns->kinds.count(c.brain->gun)) { const GunKind& k = g.guns->kinds[c.brain->gun]; dps = k.dmg * k.rpm / 60.0f * 0.4f; }
  if (shoot_devices(g, t, seat, c.p, c.brain->yaw, dt, dps)) c.brain->doing = "shoot a foe device", c.dir = glm::vec3(0);
}

// a body the seat may use now: "soul" an orb its own kill left (the passive's "orb_s" s, "near" m), "body" a foe's body
// this round within 15 m (index in bodies; -1 none)
static int body_for(const Tac& t, int seat, const std::string& need, float near, float secs) {
  int best = -1;
  for (int k = 0; k < (int)t.bodies.size(); k++) {
    const Tac::Body& b = t.bodies[k];
    if (b.taken || flat(b.at, where(seat)) > near) continue;
    if (need == "soul" ? (b.by != seat || t.clock - b.t > secs) : !foes(seat, b.victim)) continue;
    best = k;
  }
  return best;
}

// ---------- the teams: roles, picks ----------
static const json& agents(const Tac& t) { static const json none = json::array(); return t.spec.contains("agents") ? t.spec["agents"] : none; }
static const json& agent_at(const Tac& t, int seat) {
  const json& list = agents(t);
  if (seat >= 0 && seat < (int)t.agent_of.size() && t.agent_of[seat] >= 0 && t.agent_of[seat] < (int)list.size()) return list[t.agent_of[seat]];
  return t.no_agent;
}
static const json& passive_of(const Tac& t, int seat) {
  static const json none = json::object();
  if (seat < 0 || seat >= (int)t.agent_of.size() || t.agent_of[seat] < 0 || t.agent_of[seat] >= (int)agents(t).size()) return none;
  const json& a = agent_at(t, seat);
  return a.contains("passive") && a["passive"].is_object() ? a["passive"] : none;
}
static std::string role_words(const Tac& t, const std::string& role) { return to_upper(t.spec.value("roles", json::object()).value(role, role)); }
static int me_of(const Match& M) {
  for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].player) return i;
  return -1;
}

static int draw_agent(const json& list, const std::vector<int>& options, const std::string& group,
                      json& bags, GodotRng& rng) {
  if (options.empty()) return -1;
  std::vector<std::string> ids;
  for (int idx : options) ids.push_back(list[idx].value("id", std::to_string(idx)));
  // Fixed players or already-filled seats temporarily change which agents are legal.
  // Keep a bag for each eligible set so that a forced slot never spends another slot's tickets.
  auto pool = ids;
  std::sort(pool.begin(), pool.end());
  const std::string picked = draw_three_copy_bag(bags, group + json(pool).dump(), ids, rng);
  const auto it = std::find(ids.begin(), ids.end(), picked);
  return it == ids.end() ? options.front() : options[it - ids.begin()];
}

static std::string bag_file() { return user_file("tactical_bags.json"); }

static void keep_bags(const Tac& t, const Game& g) {
  if (Trace::hooks) return; // a deterministic trace uses only the bags carried by the trace
  auto saved = read_json(bag_file());
  if (!saved.is_object()) saved = json::object();
  saved[g.rec.value("prompt", "tactical")] = t.bags;
  write_atomic(bag_file(), saved.dump(1));
}

std::vector<int> Tac::compose(const json& spec, int size, int fixed, GodotRng& rng, json* bags, int team) {
  const auto& list = arr(spec, "agents");
  if (list.empty()) return std::vector<int>(std::max(0, size), -1);
  json local_bags;
  auto& state = bags ? *bags : local_bags;
  json comp = spec.value("comp", json::array({"duelist", "duelist", "sentinel", "smoke", "initiator"}));
  std::vector<std::string> need;
  for (auto& r : comp) need.push_back(r.get<std::string>());
  std::vector<int> out;
  if (fixed >= 0 && fixed < (int)list.size()) {
    out.push_back(fixed);
    auto it = std::find(need.begin(), need.end(), list[fixed].value("role", ""));
    if (it != need.end()) need.erase(it);
    else if (!need.empty()) need.pop_back();
  }
  while ((int)need.size() < size - (int)out.size()) need.push_back(need.empty() ? "" : need[need.size() % comp.size()]); // a team bigger than the comp: the roles again
  need.resize(std::max(0, size - (int)out.size()));
  for (auto& role : need) {
    std::vector<int> can, any;
    for (int a = 0; a < (int)list.size(); a++)
      if (std::find(out.begin(), out.end(), a) == out.end()) (list[a].value("role", "") == role ? can : any).push_back(a);
    std::vector<int>& from = can.empty() ? any : can;
    const int choice = draw_agent(list, from, "team/" + std::to_string(team) + "/" + role, state, rng);
    out.push_back(std::max(0, choice));
  }
  return out;
}

double Tac::queue_roll(const json& spec, GodotRng& rng) {
  json q = spec.value("queue", json::array({2, 60}));
  if (auto tail = spec.find("queue_tail"); tail != spec.end() && tail->is_object()) {
    const int first = (int)std::ceil(q[0].get<double>());
    const int last = (int)std::floor(q[1].get<double>());
    const int after = tail->value("after", last);
    if (first <= after && after < last) {
      const double chance = std::clamp(tail->value("chance", 0.1), 0.0, 1.0);
      if (rng.randd() >= chance) return rng.range(first, after);
      const double decay = std::clamp(tail->value("decay", 0.95), 0.01, 0.99);
      // Draw from a finite geometric series so the final second keeps its own weight.
      double draw = rng.randd() * (1.0 - std::pow(decay, last - after)) / (1.0 - decay);
      double weight = 1.0;
      for (int seconds = after + 1; seconds < last; ++seconds) {
        if (draw < weight) return seconds;
        draw -= weight;
        weight *= decay;
      }
      return last;
    }
  }
  return rng.range_d(q[0].get<double>(), q[1].get<double>());
}

// R1 (roster.md): an agent's body is its "preset" (a saved streamer, else a pregen answer's words) plus its "compose"
// words through Lib::compose, worn by a kind of its own over its "kind"'s behaviour; built once a load (Tac::assign).
static std::string body_of(const json& a) { return "agent_" + a.value("id", std::string()); }
static Json agent_look(const json& a) { // the preset + compose words ({"actor", "tints", "swap"}; empty: none)
  const std::string preset = a.value("preset", "");
  const Json& saved = Lib::read_ref(Lib::PROMPTS, Json::object());
  Json base;
  if (auto s = saved.find("streamer"); s != saved.end() && s->contains(preset)) base = (*s)[preset];
  else if (const Json& pre = Lib::read_ref("res://library/pregen/answers/streamer.json", Json::object()); pre.contains(preset))
    base = Lib::compose(pre[preset].value("rewrite", preset));
  if (!base.is_object() || !base.contains("actor")) return log_line("tactical: agent %s: no preset '%s'", body_of(a).c_str(), preset.c_str()), Json();
  return Lib::compose(a.value("compose", ""), base);
}
static void dress_agent(Game& g, const json& a) {
  if (!g.arena || !a.contains("preset") || g.arena->mobs.kinds.count(body_of(a))) return;
  if (!g.arena->mobs.body_kind(body_of(a), a.value("kind", ""), agent_look(a)))
    log_line("tactical: agent %s: its look did not build (kept %s)", body_of(a).c_str(), a.value("kind", "").c_str());
}

// Wingm4n ("plant": true on a seeker step): the site it heads for (the carrier's own creature, no Spike down: the nearest
// site; the defence: the planted site), -1 none; helper_on: one stands in a point for that team (Match's plant/defuse)
int Tac::helper_site(const Game& g, const Zone& z) const {
  if (!g.match || g.match->points.empty() || g.match->state != "round") return -1;
  const Match& M = *g.match;
  const int att = M.spec.value("objective", json::object()).value("attack", 0);
  if (z.team != att) return M.planted;
  if (M.planted >= 0 || M.charge_carrier != z.seat) return -1;
  int best = 0;
  for (int i = 1; i < (int)M.points.size(); i++) if (flat(M.points[i].at, z.at) < flat(M.points[best].at, z.at)) best = i;
  return best;
}
bool Tac::helper_on(const Game& g, int point, int team) const {
  for (const auto& z : zones)
    if (!z.spent && z.kind == "seeker" && z.team == team && z.step.value("plant", false) && helper_site(g, z) == point &&
        flat(z.at, g.match->points[point].at) < g.match->points[point].radius * 0.6f + 0.1f) return true;
  return false;
}

void Tac::dress(Game& g, int a) {
  if (a >= 0 && a < (int)agents(*this).size()) dress_agent(g, agents(*this)[a]);
}

// ---------- C7: an agent's body alone (the select's preview, portraits, close captures) ----------
static const glm::vec3 LOOK_AT(0, -300, 0); // far under every map: nothing else is in its picture

glm::vec4 Tac::look_rect(const Game& g, int w, int h) {
  glm::vec4 r = Ui::art_rect(g, "character_select", "CHARACTER PREVIEW", w, h);
  if (r.z <= 0) return glm::vec4(0);
  return {r.x + 2, r.y + 2, r.z - 4, r.w - 4}; // the whole box: the name and role sit bottom left, beside the body
}

bool Tac::look_view(const Game& g, View& v, int w, int h, int mode) const {
  if (look < 0 || look >= (int)agents(*this).size()) return false;
  glm::vec4 r(0, 0, (float)w, (float)h);
  if (mode == 0) {
    if (phase != "select" || (r = look_rect(g, w, h)).z <= 0) return false;
  }
  const bool head = mode == 2;
  const glm::vec3 aim = LOOK_AT + glm::vec3(0, head ? 1.5f : 0.92f, 0);
  const float dist = head ? 1.15f : mode == 0 ? 3.45f : 3.6f; // the preview: the body about 85% of the box's height
  v.view = glm::lookAt(aim + glm::vec3(0, head ? 0.05f : 0.1f, dist), aim, glm::vec3(0, 1, 0));
  const glm::vec2 c((r.x + r.z * (mode == 0 ? 0.64f : 0.5f)) / w * 2 - 1, 1 - (r.y + r.w * 0.5f) / h * 2); // the box's middle in NDC (the preview: right of the name)
  v.proj = glm::translate(glm::mat4(1), glm::vec3(c, 0)) * glm::scale(glm::mat4(1), glm::vec3(r.z / w, r.w / h, 1)) *
           glm::perspective(glm::radians(head ? 32.0f : 34.0f), r.z / std::max(1.0f, r.w), 0.2f, 120.0f);
  v.sky = mode == 0 ? glm::vec3(0.07f, 0.12f, 0.15f) : glm::vec3(0.42f, 0.44f, 0.47f); // the panel's teal; a neutral grey
  v.fog = glm::vec3(0), v.lights.clear();
  return true;
}

static void draw_look(const Game& g, const Tac& t) {
  const auto& ag = agents(t);
  if (t.look < 0 || t.look >= (int)ag.size() || !g.arena) return;
  const std::string kind = body_of(ag[t.look]);
  auto ki = g.arena->mobs.kinds.find(kind);
  if (ki == g.arena->mobs.kinds.end()) return;
  struct Shown { Motion m; glm::vec3 s{1}; };
  static std::map<std::string, Shown> made; // render thread: each body set up once, then idling
  static double last = 0;
  Shown& sh = made[kind];
  Motion& m = sh.m;
  if (!m.model) {
    const json k = json::parse(ki->second->k.dump());
    const std::string path = k.value("path", "");
    const json tints = k.value("tints", json::object());
    const Model* model = load_glb(path, tints);
    if (!model || model->nodes.empty()) return;
    m.setup(model, "humanoid", false, path, tints, k.value("swap", json::object()));
    if (k.contains("scale3") && k["scale3"].is_array() && k["scale3"].size() == 3) sh.s = {k["scale3"][0].get<float>(), k["scale3"][1].get<float>(), k["scale3"][2].get<float>()};
  }
  const float yaw = t.look_yaw > -1e8f ? t.look_yaw : (float)t.clock * 0.5f;
  glm::mat4 at = glm::scale(glm::rotate(glm::translate(glm::mat4(1), LOOK_AT), yaw, glm::vec3(0, 1, 0)), sh.s);
  m.process((float)std::clamp(t.clock - last, 0.0, 0.1), at, LOOK_AT + glm::vec3(0, 1, 3)), last = t.clock;
  m.draw(at);
}

std::string Tac::kind_for(const Game& g, int seat, const std::string& fb) const {
  if (spec.contains("side_kinds") && g.match && seat >= 0 && seat < (int)g.match->seats.size()) {
    const int k = side_of(g, seat) == 'A' ? 0 : 1;
    if (const json& sl = spec.value("side_looks", json::array()); sl.is_array() && k < (int)sl.size() && g.arena && g.arena->mobs.kinds.count(body_of(sl[k]))) return body_of(sl[k]);
    return spec["side_kinds"][k].get<std::string>();
  }
  if (seat < 0 || seat >= (int)agent_of.size() || agent_of[seat] < 0 || agent_of[seat] >= (int)agents(*this).size()) return fb;
  const json& a = agent_at(*this, seat);
  if (g.arena && g.arena->mobs.kinds.count(body_of(a))) return body_of(a);
  return a.value("kind", fb);
}

void Tac::assign(Game& g) {
  Match& M = *g.match;
  size_t n = M.seats.size();
  if (agent_of.size() != n) { // no picks yet (the map loaded without the agent select: a check, an old save): compose now
    agent_of.assign(n, -1);
    for (int team = 0; team < (int)M.teams.size(); team++) {
      std::vector<int> seats;
      for (int i = 0; i < (int)n; i++) if (M.seats[i].team == team) seats.push_back(i);
      std::vector<int> c = compose(spec, (int)seats.size(), team == M.my ? std::max(0, pick) : -1, rng, &bags, team);
      for (size_t k = 0; k < seats.size(); k++) agent_of[seats[k]] = c[k];
    }
  }
  cool.resize(n), left.resize(n), ult.resize(n, 0), shield.resize(n, 0), kills_seen.resize(n, 0), deaths_seen.resize(n, 0), gun_of.resize(n);
  money.resize(n, jn(spec.value("money", json::object()), "start", 800));
  said_t.resize(n, -1e9), paid.resize(n, 0), low_said.resize(n, 0);
  st.resize(n), regen.resize(n), marks.resize(n), weapon.resize(n);
  armour.resize(n, 0), helmet.resize(n, 0), kit.resize(n, 0), stars.resize(n, 0), round_kills.resize(n, 0), round_dealt.resize(n, 0), tk_seen.resize(n, 0);
  w = AbWorld{};
  w.defs = spec.value("abilities", json::object());
  for (int i = 0; i < (int)n; i++) Abl::add_unit(w, "seat" + std::to_string(i), {{"side", M.seats[i].team}});
  for (int i = 0; i < (int)n; i++)
    if (agent_of[i] >= 0 && agent_of[i] < (int)agents(*this).size()) dress_agent(g, agent_at(*this, i));
  for (auto& l : spec.value("side_looks", json::array())) dress_agent(g, l);
}

static int attack_team(const Match& M) { return M.spec.value("objective", json::object()).value("attack", 0); }
static int site_for(const Match& M, int seat) { // a bot's errand: its site
  if (M.points.empty()) return -1;
  if (M.planted >= 0) return M.planted;
  int k = 0;
  for (int j = 0; j < seat; j++) k += M.seats[j].team == M.seats[seat].team;
  int n = (int)M.points.size();
  if (M.seats[seat].team == attack_team(M)) return (M.round + (k % 4 == 3)) % n; // the push, one lurker the other way
  return k % n;
}
static glm::vec3 goal_for(const Match& M, int seat) { int s = site_for(M, seat); return s < 0 ? glm::vec3(FAR_) : M.points[s].at; }

int Tac::side_of(const Game& g, int seat) const {
  if (!g.match || seat < 0 || seat >= (int)g.match->seats.size()) return 'A';
  return g.match->seats[seat].team == attack_team(*g.match) ? 'A' : 'D';
}

static glm::vec3 seat_pos(const Game& g, int seat) {
  const Match::Seat& s = g.match->seats[seat];
  if (s.player) return g.player.position;
  auto c = s.mob.lock();
  return c ? c->p : glm::vec3(FAR_);
}

bool Tac::can_buy(const Game& g, int seat) const {
  if (buy_phase(g)) return true;
  if (phase != "match" || !g.match || !spec.contains("buy_grace_s") || seat < 0 || seat >= (int)g.match->seats.size()) return false;
  const Match& M = *g.match;
  if (M.state != "round" || M.t > M.num("rounds", "freeze", 15) + jn(spec, "buy_grace_s", 0)) return false;
  const auto& sp = M.teams[M.seats[seat].team].spawns;
  if (sp.empty()) return true;
  glm::vec3 c(0);
  for (auto& p : sp) c += p;
  c /= (float)sp.size();
  return flat(seat_pos(g, seat), c) <= jn(spec, "buy_zone_m", 10);
}

float Tac::soak(int seat, const std::string& zone, float dmg, float pen) {
  if (!spec.contains("armour") || seat < 0 || seat >= (int)armour.size() || armour[seat] <= 0) return dmg;
  const json& ar = spec["armour"];
  const auto covers = ar.value("covers", json::array());
  const bool covered = zone == ar.value("helmet_zone", std::string("head")) ? helmet[seat] != 0 : std::find(covers.begin(), covers.end(), zone) != covers.end();
  if (!covered) return dmg;
  float health = dmg * pen, cost = (dmg - health) * 0.5f;
  if (cost > armour[seat]) cost = (float)armour[seat], health = dmg - cost * 2;
  armour[seat] -= cost;
  return health;
}

float Tac::team_mul(const Game& g, int by_team, int seat, const char* what) const {
  if (!spec.contains("team_damage") || !g.match || seat < 0 || seat >= (int)g.match->seats.size() || g.match->seats[seat].team != by_team) return 1;
  return jn(spec["team_damage"], what, 1);
}

float Tac::pierce(const Game& g, glm::vec3 from, glm::vec3 dir, float at, float power, float& out) const {
  if (!spec.contains("pen") || !g.guns) return 0;
  Mobs* m = g.guns->mobs();
  if (!m) return 0;
  const json& p = spec["pen"];
  const float max_t = jn(p, "max_t", 0.4f);
  float e = at;
  while (e < at + max_t + 0.15f && m->_blocked(from + dir * e)) e += 0.03f;
  if (m->_blocked(from + dir * e)) return 0;
  const glm::vec3 hit = from + dir * (at + 0.02f);
  float mat = jn(p.value("mat", json::object()), "brick", 0.2f);
  for (auto& w : thin)
    if (glm::all(glm::greaterThanEqual(hit, w.lo - 0.2f)) && glm::all(glm::lessThanEqual(hit, w.hi + 0.2f))) { mat = w.mat; break; }
  out = e + 0.02f;
  return std::min(1.0f, mat * power / 200.0f);
}

void Tac::round_summary(Game& g) {
  Match& M = *g.match;
  const int n = (int)M.seats.size(), att = attack_team(M);
  const auto lines = split(M.said, "\n");
  round_reason = lines.size() > 1 ? lines[1] : "";
  round_won = M.won_by;
  std::vector<int> rk(n, 0);
  for (int i = 0; i < n; i++) rk[i] = M.seats[i].kills - (i < (int)round_kills.size() ? round_kills[i] : 0);
  auto top = [&](int team) {
    int best = -1;
    for (int i = 0; i < n; i++)
      if (M.seats[i].team == team && rk[i] > 0 && (best < 0 || rk[i] > rk[best] || (rk[i] == rk[best] && M.seats[i].dealt - round_dealt[i] > M.seats[best].dealt - round_dealt[best]))) best = i;
    return best;
  };
  int alive = 0, last = -1, foes = 0;
  for (int i = 0; i < n; i++) {
    if (M.seats[i].team == M.won_by && M.seats[i].alive) alive++, last = i;
    if (M.seats[i].team != M.won_by) foes++;
  }
  bool wall = false;
  for (auto& f : M.feed) wall = wall || (f.wall && f.t >= round_t0);
  int ace = -1;
  for (int i = 0; i < n; i++) {
    int f = 0;
    for (auto& o : M.seats) f += o.team != M.seats[i].team;
    if (f > 0 && rk[i] >= f) ace = i;
  }
  const int most = top(M.won_by);
  if (ace >= 0) round_callout = "ACE " + to_upper(M.seats[ace].name);
  else if (alive == 1 && rk[last] >= 2) round_callout = "CLUTCH 1V" + std::to_string(rk[last]);
  else if (M.why == "defuse" && M.fuse < 1) round_callout = "CLOSE DEFUSE", say("close_defuse", who(M.defuser));
  else if (wall) round_callout = "WALLBANG";
  else if (most >= 0) round_callout = to_upper(M.seats[most].name) + " " + std::to_string(rk[most]) + " KILLS";
  else round_callout = "TEAM WORK";
  if (spec.contains("slow_mul") && (ace >= 0 || (alive == 1 && rk[last] >= 1))) slow_n = 24, say("slow_motion", ace >= 0 ? "ace" : "clutch");
  if (const float eco = jn(spec, "upset_below", 0); eco > 0 && M.won_by >= 0 && M.won_by < 2 && cash0[M.won_by] < eco && cash0[1 - M.won_by] >= jn(spec, "full_buy", 4300))
    round_callout = "UPSET  " + round_callout, say("upset", M.teams[M.won_by].name);
  round_mvp = M.why == "explode" ? M.planter : M.why == "defuse" ? (M.defuser >= 0 && rk[M.defuser] > 0 ? M.defuser : top(1 - att)) : most;
  if (round_mvp >= 0 && round_mvp < n) stars[round_mvp]++, say("mvp", who(round_mvp));
  (void)foes;
  if (M.round == 1 || (M.round == spec.value("half", 12) + 1)) pistol_round = M.won_by;
  if (pistol_round == M.won_by && (M.round == 1 || M.round == spec.value("half", 12) + 1)) say("pistol_round_won", M.won_by == M.my ? "YOU" : M.teams[M.won_by].name);
}

void Tac::stage_pick(Game& g, int i) {
  map = std::clamp(i, 0, std::max(0, (int)arr(spec, "maps").size() - 1));
  choose(g, 0);
}

// ---------- ranks ----------
static std::string rank_file() { return user_file("tactical_rank.json"); }
static const json& row_at(const json& spec, int pts) {
  static const json none = json::object();
  const json& lad = spec.value("ranks", json::object()).contains("ladder") ? spec["ranks"]["ladder"] : none;
  if (!lad.is_array() || lad.empty()) return none;
  size_t best = 0;
  for (size_t i = 0; i < lad.size(); i++) if (pts >= lad[i].value("at", 0)) best = i;
  return lad[best];
}
const json& Tac::rank_row() const { return row_at(spec, rank_pts); }
std::string Tac::rank_name(int pts) const { return row_at(spec, pts < 0 ? rank_pts : pts).value("name", "UNRANKED"); }

void Tac::finish(Game& g) {
  g_cur = &g;
  Match& M = *g.match;
  int mine = M.teams[M.my].rounds, theirs = 0;
  for (int t = 0; t < (int)M.teams.size(); t++) if (t != M.my) theirs = std::max(theirs, M.teams[t].rounds);
  bool won = mine > theirs;
  const json& r = spec.value("ranks", json::object());
  std::string was = rank_name();
  last_delta = won ? r.value("win", 25) : -r.value("loss", 20);
  rank_pts = std::max(0, rank_pts + last_delta);
  json f = read_json(rank_file());
  if (!f.is_object()) f = json::object();
  f[g.rec.value("prompt", "tactical")] = rank_pts;
  write_atomic(rank_file(), f.dump(1));
  last = std::string(won ? "VICTORY " : "DEFEAT ") + std::to_string(mine) + "-" + std::to_string(theirs);
  if (rank_name() != was) {
    say("rank", rank_name());
    if (last_delta > 0) say("rank_up", rank_name());
  }
  phase = "home";
  Ui::close(g);
  results_up = Ui::art_rect(g, "game_over", "", 640, 480).z > 0; // screen_art: the results stay up on the hub until PLAY AGAIN or MENU
  if (g.tactical_hub()) g.show_tactical_hub();
}

// ---------- buying ----------
bool Tac::buy_phase(const Game& g) const { return phase == "match" && g.match && g.match->state == "round" && g.match->frozen(); }

static void reset_loadout(Game& g) { // the record's own guns: what a fallen player keeps
  if (!g.guns) return;
  g.guns->carry.clear();
  json carry = g.rec.value("guns", json::object()).value("carry", json::array());
  if (g.tac && g.match && g.tac->spec.contains("side_carry")) carry = g.tac->spec["side_carry"][g.tac->side_of(g, g.match->my_seat()) == 'A' ? 0 : 1];
  for (auto& c : carry)
    if (g.guns->kinds.count(c)) {
      g.guns->carry.push_back(c);
      const GunKind& k = g.guns->kinds[c];
      if (k.reserve > 0) g.guns->ammo[k.ammo] = k.reserve, g.guns->mag[c] = g.guns->clip_size(k);
    }
  g.guns->sel = -1, g.guns->pick(0);
}

static const json* stock(const Tac& t, const std::string& what, std::string& kind) { // the item: a gun, a shield, an ability charge
  for (auto& b : arr(t.spec, "buy")) if (b.value("gun", "") == what) return kind = "gun", &b;
  for (auto& b : arr(t.spec, "shields")) if (b.value("id", "") == what) return kind = "shield", &b;
  for (auto& b : arr(t.spec, "gear")) if (b.value("id", "") == what) return kind = "gear", &b;
  if (what.rfind("ability:", 0) == 0 && t.w.defs.contains(what.substr(8))) return kind = "ability", &t.w.defs[what.substr(8)];
  return nullptr;
}

static std::string weapon_slot(const Tac& tactical, const std::string& weapon) {
  std::string kind;
  const auto* row = stock(tactical, weapon, kind);
  return row && kind == "gun" ? row->value("slot", "") : "";
}

// ---------- team-command-chat, bot-callouts, weapon-drop-pickup ----------
static const json DEFAULT_CHAT = json::parse(R"({
  "secs": 8, "lines": 6,
  "orders": {
    "go": {"say": "GO {site}", "reply": ["Heading to {site}.", "On my way to {site}."]},
    "hold": {"say": "HOLD HERE", "reply": ["Holding here.", "Got it, holding."]},
    "rotate": {"say": "ROTATE {site}", "reply": ["Rotating to {site}.", "Moving over to {site}."]},
    "save": {"say": "SAVE THIS ROUND", "reply": ["Saving.", "Keeping my credits."]},
    "plant": {"say": "PLANT AT {site}", "reply": ["Going for the plant.", "Covering the plant."]},
    "defuse": {"say": "DEFUSE IT", "reply": ["Going to defuse.", "Covering the defuse."]},
    "push": {"say": "PUSH {site}", "reply": ["Pushing {site}!", "Right behind you."]},
    "fall_back": {"say": "FALL BACK", "reply": ["Falling back.", "Pulling out."]},
    "help": {"say": "NEED HELP", "reply": ["Coming to you.", "On my way."]},
    "ping": {"say": "", "reply": ["Checking it.", "I'll look there."]}},
  "calls": {"enemy": "Enemy {where}", "enemies": "{n} enemies {where}", "device": "Device dropped {where}",
            "planted": "Device planted at {site}", "low": "I'm low", "last": "Last one alive",
            "drop": "Can someone drop me a gun?", "thanks": "Thanks for the gun!", "dropped": "Dropped you one."}
})");
static const char* ORDER_LIST[] = {"go", "hold", "rotate", "save", "plant", "defuse", "push", "fall_back", "help"};

static std::string fill_in(std::string t, const std::string& k, const std::string& v) {
  for (size_t at; (at = t.find("{" + k + "}")) != std::string::npos;) t.replace(at, k.size() + 2, v);
  return t;
}
static int nearest_site(const Match& M, glm::vec3 p) {
  int best = -1;
  for (int i = 0; i < (int)M.points.size(); i++) if (best < 0 || flat(p, M.points[i].at) < flat(p, M.points[best].at)) best = i;
  return best;
}
static std::string place_words(const Game& g, glm::vec3 p) { // where a call-out says: the map's region, else the nearest site
  if (std::string r = Map::region(g, p); !r.empty()) return "at " + r;
  int s = g.match ? nearest_site(*g.match, p) : -1;
  return s < 0 ? "close" : "near " + g.match->points[s].name;
}
static double gun_cost(const Tac& t, const std::string& gun) {
  for (auto& b : arr(t.spec, "buy")) if (b.value("gun", "") == gun) return b.value("cost", 0.0);
  return 0;
}
static int mate_index(const Match& M, int seat) { // its place among its team's bots (spreads them round a point)
  int k = 0;
  for (int j = 0; j < seat; j++) k += M.seats[j].team == M.seats[seat].team && !M.seats[j].player;
  return k;
}
static glm::vec3 spread_at(int k) { return glm::vec3(cosf(k * 1.7f) * 1.5f, 0, sinf(k * 1.7f) * 1.5f); }

void Tac::say_team(Game& g, const std::string& who, const std::string& text, int team, const std::string& id) {
  if (!g.match || team != g.match->my || text.empty()) return;
  chat.push_back({who, text, team, clock, id});
  if (chat.size() > 20) chat.erase(chat.begin());
  say("chat_line", who); // the chat_message cue
  if (who == "YOU") return;
  say("voice_line", who);
  if (std::string v = talk.value("voice", ""); !v.empty() && !id.empty() && g.sfx) { // "voice": "prefix_{id}_{v}": the line in one of two team voices (a/b by name)
    unsigned h = 0;
    for (char c : who) h = h * 31 + (uint8_t)c;
    v = fill_in(fill_in(v, "id", id), "v", h % 2 ? "b" : "a");
    g.sfx(v);
  }
}

void Tac::give_order(Game& g, const std::string& cmd, int site, glm::vec3 at, int by) {
  if (!g.match || phase != "match") return;
  Match& M = *g.match;
  if (by >= (int)M.seats.size()) return;
  const int team = by < 0 ? M.my : M.seats[by].team, caller = by < 0 ? me_of(M) : by;
  Order& od = team == M.my ? order : foe_order; // one order a team: the player's (or auto-player's) team, the other team's bot caller
  const json& o = talk["orders"].value(cmd, json::object());
  if (site < 0 && !M.points.empty() && cmd != "hold" && cmd != "help" && cmd != "ping") {
    int near = nearest_site(M, cmd == "rotate" ? where(caller) : at.x == 0 && at.z == 0 ? where(caller) : at);
    site = cmd == "rotate" ? (near + 1) % (int)M.points.size() : cmd == "defuse" && M.planted >= 0 ? M.planted : near;
  }
  od = {cmd, site, M.round, cmd == "help" && by >= 0 ? where(by) : at, clock, {}};
  std::string where_s = site >= 0 && site < (int)M.points.size() ? M.points[site].name : "";
  if (cmd == "save") {
    save_round = M.state == "round" && !M.frozen() ? M.round + 1 : M.round;
    if (buy_phase(g)) // the guns the team mates bought this round go back
      for (int i = 0; i < (int)M.seats.size(); i++) {
        if (M.seats[i].team != M.my || M.seats[i].player || i >= (int)paid.size() || paid[i] <= 0) continue;
        money[i] += paid[i], paid[i] = 0, gun_of[i].clear();
        if (auto c = M.seats[i].mob.lock(); c && c->brain && g.guns && g.guns->kinds.count(spec.value("gun", ""))) {
          const GunKind& k = g.guns->kinds[spec.value("gun", "")];
          c->brain->gun = k.id, c->brain->mag = g.guns->clip_size(k), c->brain->reserve = c->brain->mag * 3;
        }
      }
  }
  if (cmd == "ping") { // the two nearest team mates go and look
    std::vector<std::pair<float, int>> near;
    for (int i = 0; i < (int)M.seats.size(); i++)
      if (M.seats[i].team == team && !M.seats[i].player && i != by && M.seats[i].alive) near.push_back({flat(where(i), at), i});
    std::sort(near.begin(), near.end());
    for (size_t k = 0; k < near.size() && k < 2; k++) od.who.push_back(near[k].second);
  }
  say_team(g, by < 0 ? "YOU" : M.seats[by].name, fill_in(o.value("say", ""), "site", where_s), team);
  const json& lines = o.value("reply", json::array());
  int k = 0;
  for (int i = 0; i < (int)M.seats.size() && !lines.empty(); i++) {
    if (M.seats[i].team != team || M.seats[i].player || i == by || !M.seats[i].alive) continue;
    if (cmd == "ping" && std::find(od.who.begin(), od.who.end(), i) == od.who.end()) continue;
    replies.push_back({clock + 0.6 + 0.7 * k, {M.seats[i].name, fill_in(lines[k % lines.size()].get<std::string>(), "site", where_s), team, 0,
                                               "reply_" + cmd + "_" + std::to_string(k % lines.size() + 1)}});
    k++;
  }
  if (team == M.my) say("order", cmd); // the other team's calls are not heard
}

// the order on a bot team mate's goal (the round's errand stays under it)
static void obey(Game& g, Tac& t, Match& M, int seat, Mob& c) {
  const bool mine = M.seats[seat].team == M.my;
  const Tac::Order& o = mine ? t.order : t.foe_order;
  if (o.cmd.empty() || M.seats[seat].player || !c.brain) return;
  if (o.cmd == "save" ? t.save_round != M.round : o.round != M.round) return;
  if ((o.cmd == "help" || o.cmd == "ping") && t.clock - o.t > 20) return;
  if (o.cmd == "ping" && std::find(o.who.begin(), o.who.end(), seat) == o.who.end()) return;
  const bool att = M.seats[seat].team == attack_team(M);
  const glm::vec3 off = spread_at(mate_index(M, seat));
  const bool site = o.site >= 0 && o.site < (int)M.points.size();
  glm::vec3& goal = c.brain->goal;
  if ((o.cmd == "go" || o.cmd == "rotate" || o.cmd == "push" || (o.cmd == "plant" && att && M.planted < 0)) && site) goal = M.points[o.site].at + off;
  else if (o.cmd == "hold") goal = o.at + off;
  else if (o.cmd == "save" || o.cmd == "fall_back") {
    const auto& sp = M.teams[M.seats[seat].team].spawns;
    if (!sp.empty()) goal = sp[mate_index(M, seat) % sp.size()];
  } else if (o.cmd == "defuse" && M.planted >= 0) goal = M.points[M.planted].at + off;
  else if (o.cmd == "help") goal = (mine ? g.player.position : o.at) + off; // the other team's caller: where it called from
  else if (o.cmd == "ping") goal = o.at;
  if (o.cmd == "push" || o.cmd == "help") std::erase_if(c.brain->seen, [](const Brain::Seen& x) { return !x.now; }); // no hunting a memory on the way
}

void Tac::drop_gun(Game& g, int seat, const std::string& gun, glm::vec3 at) {
  if (!g.guns || gun.empty() || !g.guns->kinds.count(gun) || gun == spec.value("knife", "")) return;
  if (float y = g.arena ? g.arena->floor_at(at + glm::vec3(0, 0.5f, 0)) : -1e9f; y > -1e8f) at.y = y;
  g.guns->pickups.push_back({"", gun, 0, at});
  if (seat >= 0 && seat < (int)gun_of.size() && gun_of[seat] == gun) gun_of[seat].clear();
  say("gun_dropped", gun);
}

bool Tac::take_gun(Game& g, int seat, size_t i) {
  if (!g.guns || !g.match || i >= g.guns->pickups.size() || seat < 0 || seat >= (int)gun_of.size()) return false;
  const std::string gun = g.guns->pickups[i].gun;
  const glm::vec3 at = g.guns->pickups[i].at;
  if (gun.empty() || !g.guns->kinds.count(gun)) return false;
  g.guns->pickups.erase(g.guns->pickups.begin() + i);
  Match& M = *g.match;
  const std::string slot = weapon_slot(*this, gun);
  if (M.seats[seat].player) {
    auto& carry = g.guns->carry;
    for (size_t k = 0; k < carry.size(); k++) // the gun in that slot goes down where the new one lay
      if (!slot.empty() && weapon_slot(*this, carry[k]) == slot) { drop_gun(g, seat, carry[k], at); carry.erase(carry.begin() + k); break; }
    carry.insert(carry.begin() + (slot == "primary" || carry.empty() ? 0 : 1), gun);
    const GunKind& k = g.guns->kinds[gun];
    g.guns->mag[gun] = g.guns->clip_size(k);
    g.guns->ammo[k.ammo] = std::max(g.guns->ammo[k.ammo], g.guns->clip_size(k) * 3);
    g.guns->sel = -1, g.guns->pick((int)(std::find(carry.begin(), carry.end(), gun) - carry.begin()));
    g.sfx("pickup_coin");
  } else {
    auto c = M.seats[seat].mob.lock();
    if (!c || !c->brain) return false;
    if (!gun_of[seat].empty()) drop_gun(g, seat, gun_of[seat], at);
    const GunKind& k = g.guns->kinds[gun];
    c->brain->gun = gun, c->brain->mag = g.guns->clip_size(k), c->brain->reserve = c->brain->mag * 3;
    if (seat == asker) say_team(g, M.seats[seat].name, talk["calls"].value("thanks", ""), M.seats[seat].team, "call_thanks"), asker = -1;
  }
  if (slot == "primary" || gun_of[seat].empty()) gun_of[seat] = gun;
  say("pickup", gun);
  return true;
}

void Tac::side_swap(Game& g, bool half) {
  Match& M = *g.match;
  const int att = attack_team(M);
  const json& cash = spec.value("money", json::object());
  M.spec["objective"]["attack"] = 1 - att;
  std::swap(M.teams[0].spawns, M.teams[1].spawns);
  if (half) { // a fresh economy for the second half
    for (auto& m : money) m = jn(cash, "start", 800);
    if (cash.contains("half_reset")) for (auto& m : money) m = jn(cash, "half_reset", 800);
    for (auto& s : shield) s = 0;
    for (auto& gn : gun_of) gn.clear();
    for (auto& l : left) l.clear();
    std::fill(armour.begin(), armour.end(), 0), std::fill(helmet.begin(), helmet.end(), 0), std::fill(kit.begin(), kit.end(), 0);
    if (int me = me_of(M); me >= 0) reset_loadout(g);
  } else if (spec.contains("overtime")) {
    for (auto& m : money) m = jn(spec["overtime"], "money", 10000);
    for (auto& gn : gun_of) gn.clear();
    for (auto& l : left) l.clear();
    std::fill(armour.begin(), armour.end(), 0), std::fill(helmet.begin(), helmet.end(), 0), std::fill(kit.begin(), kit.end(), 0);
    if (int me = me_of(M); me >= 0) reset_loadout(g);
  } else for (auto& m : money) m = jn(cash, "overtime", 5000); // overtime: the same credits for everyone each round
  loss[0] = loss[1] = 0;
  M.spec["rounds"]["freeze"] = spec.value("buy_s", json::array({30, 20}))[half ? 0 : spec.value("buy_s", json::array({30, 20})).size() - 1];
  M.said = half ? "SIDES SWAP" : "OVERTIME: SIDES SWAP", M.banner = 3;
  say("sides_swapped", M.teams[1 - att].name);
}

static bool foe_near(Game& g, int seat, float r) { // a living foe in sight within r (the auto-player's quiet walk and its call)
  const Match& M = *g.match;
  const glm::vec3 me = where(seat);
  for (int i = 0; i < (int)M.seats.size(); i++)
    if (M.seats[i].team != M.seats[seat].team && M.seats[i].alive && flat(where(i), me) < r && g.arena->clear(me + glm::vec3(0, 1.4f, 0), where(i) + glm::vec3(0, 1.4f, 0))) return true;
  return false;
}

// the team chat's step: answers due, the bot team mates' call-outs, the player's pings as orders
static void team_talk(Game& g, Tac& t, Match& M) {
  for (size_t i = 0; i < t.replies.size();)
    if (t.replies[i].first <= t.clock) t.say_team(g, t.replies[i].second.who, t.replies[i].second.text, t.replies[i].second.team, t.replies[i].second.id), t.replies.erase(t.replies.begin() + i);
    else i++;
  if (M.state != "round") return;
  const json& calls = t.talk["calls"];
  if (g.ex) // the player's newest ping: an order to the two nearest team mates
    for (auto& p : g.ex->pings)
      if (p.who == "you" && p.t > t.ping_t) t.ping_t = p.t, t.give_order(g, "ping", -1, glm::vec3(p.x, g.player.position.y, p.z));
  const bool defend = M.my != attack_team(M);
  int alive = 0, last = -1;
  for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team == M.my && M.seats[i].alive) alive++, last = i;
  for (int i = 0; i < (int)M.seats.size(); i++) {
    const Match::Seat& s = M.seats[i];
    if (s.team != M.my || s.player || !s.alive || i >= (int)t.said_t.size()) continue;
    auto c = s.mob.lock();
    if (!c || !c->brain) continue;
    if (M.frozen()) { // the buy phase: a team mate with no gun and too few credits asks for a drop
      double cheapest = 1e9;
      for (auto& b : arr(t.spec, "buy")) if (b.value("slot", "") == "primary") cheapest = std::min(cheapest, b.value("cost", 1e9));
      if (t.asker < 0 && t.gun_of[i].empty() && t.money[i] < cheapest && t.said_t[i] < 0) t.asker = i, t.said_t[i] = t.clock, t.say_team(g, s.name, calls.value("drop", ""), s.team, "call_drop");
      continue;
    }
    if (t.clock - t.said_t[i] < 3) continue;
    int n = 0;
    glm::vec3 at(0);
    for (auto& x : c->brain->seen) {
      auto w = x.who.lock();
      if (!x.now || !w) continue;
      auto it = t.called.find(w.get());
      if (it != t.called.end() && t.clock - it->second < 8) continue;
      t.called[w.get()] = t.clock, n++, at = x.at;
    }
    if (n > 0) {
      t.said_t[i] = t.clock;
      t.say_team(g, s.name, fill_in(fill_in(calls.value(n == 1 ? "enemy" : "enemies", ""), "n", std::to_string(n)), "where", place_words(g, at)), s.team, n == 1 ? "call_enemy" : "call_enemies");
      if (g.ex) Extras::ping_add(g.rec, g.ex->pings, at.x, at.z, g.ex->t, s.name); // on the minimap too
      continue;
    }
    if (hp_share(i) < 0.35 && i < (int)t.low_said.size() && !t.low_said[i]) { t.low_said[i] = 1, t.said_t[i] = t.clock, t.say_team(g, s.name, calls.value("low", ""), s.team, "call_low"); continue; }
    if (defend && M.uses_charge_item() && M.charge_carrier < 0 && M.planted < 0 && M.charge_ready && t.device_said != M.round &&
        flat(c->p, M.charge_at) < 20 && g.arena->clear(c->p + glm::vec3(0, 1.4f, 0), M.charge_at + glm::vec3(0, 0.3f, 0))) {
      t.device_said = M.round, t.said_t[i] = t.clock, t.say_team(g, s.name, fill_in(calls.value("device", ""), "where", place_words(g, M.charge_at)), s.team, "call_device");
      continue;
    }
    if (M.planted >= 0 && t.planted_said != M.round) { t.planted_said = M.round, t.said_t[i] = t.clock, t.say_team(g, s.name, fill_in(calls.value("planted", ""), "site", M.points[M.planted].name), s.team, "call_planted"); continue; }
    if (alive == 1 && last == i && t.last_said != M.round) t.last_said = M.round, t.said_t[i] = t.clock, t.say_team(g, s.name, calls.value("last", ""), s.team, "call_last");
  }
}

// the auto-player's team play: its orders and pings, its quiet walk, a drop for a team mate who asked. The other team's
// caller (a bot seat, Tac::tick) gives the same orders to its own team through this: by = its seat, no player parts.
static void ai_team(Game& g, Tac& t, Match& M, int me) {
  const bool att = M.seats[me].team == attack_team(M), pl = M.seats[me].player;
  const int s = site_for(M, me), by = pl ? -1 : me;
  int* called = t.call_round[pl ? 0 : 1]; // go, defuse, rotate, help
  const glm::vec3 p = where(me);
  if (pl && t.buy_phase(g) && t.asker >= 0 && !t.gun_of[me].empty() && t.money[me] >= 2 * gun_cost(t, t.gun_of[me]) && t.spec.contains("drops")) {
    const std::string gun = t.gun_of[me];
    auto& carry = g.guns->carry;
    carry.erase(std::remove(carry.begin(), carry.end(), gun), carry.end());
    t.drop_gun(g, me, gun, p + glm::vec3(0, 0, 0.6f));
    t.say_team(g, "YOU", t.talk["calls"].value("dropped", ""), M.my);
    t.bot_buy(g, me); // and buys itself another
    t.doing = "drop a gun for " + M.seats[t.asker].name;
  }
  if (pl) t.ai_quiet = false;
  if (M.state != "round" || M.frozen() || !M.seats[me].alive) return;
  if (called[0] != M.round) { // the round's call: attack names the site and pings it
    called[0] = M.round;
    if (att && s >= 0) {
      t.give_order(g, "go", s, glm::vec3(0), by);
      if (pl && g.ex) Extras::ping_at(g, M.points[s].at, "you"), t.ping_t = g.ex->t;
    }
  }
  if (!att && M.planted >= 0 && called[1] != M.round) called[1] = M.round, t.give_order(g, "defuse", M.planted, glm::vec3(0), by);
  if (!att && M.planted < 0 && called[2] != M.round) { // two or more foes seen at another site: rotate the team there
    std::vector<int> seen(M.points.size(), 0);
    for (auto& o : M.seats)
      if (auto oc = o.mob.lock(); oc && o.team == M.seats[me].team && oc->brain && oc->mode != "dead")
        for (auto& x : oc->brain->seen)
          if (int k = x.now ? nearest_site(M, x.at) : -1; k >= 0 && flat(x.at, M.points[k].at) < 15) seen[k]++;
    for (int k = 0; k < (int)seen.size(); k++)
      if (seen[k] >= 2 && k != s) { called[2] = M.round, t.give_order(g, "rotate", k, glm::vec3(0), by); break; }
  }
  if (hp_share(me) < 0.35 && called[3] != M.round) called[3] = M.round, t.give_order(g, "help", -1, glm::vec3(0), by);
  if (pl) t.ai_quiet = att && M.planted < 0 && s >= 0 && flat(p, M.points[s].at) < 22 && flat(p, M.points[s].at) > M.points[s].radius + 1 && !foe_near(g, me, 16);
}

bool Tac::buy(Game& g, int seat, const std::string& what) {
  if (seat < 0 || seat >= (int)money.size() || !can_buy(g, seat)) return false;
  Match& M = *g.match;
  std::string kind;
  const json* b = stock(*this, what, kind);
  if (!b) return false;
  if (const std::string sd = b->value("side", ""); !sd.empty() && sd[0] != side_of(g, seat)) return false;
  if (kind == "gear") {
    if (b->value("kit", false) && kit[seat]) return false;
    if (b->value("cost", 0.0) > money[seat]) return false;
    kit[seat] = 1, money[seat] -= b->value("cost", 0.0);
    if (M.seats[seat].player) say("bought", what), buy_t = clock, buy_ok = true;
    return true;
  }
  if (kind == "ability" && spec.contains("nade_cap") && b->value("slot", "") == "bought") {
    int have = 0;
    for (auto& [id, n] : left[seat]) if (w.defs.value(id, json::object()).value("slot", "") == "bought") have += n;
    if (have >= spec.value("nade_cap", 4)) return false;
  }
  double cost = kind == "ability" ? b->value("price", 0.0) : b->value("cost", 0.0);
  if (cost > money[seat]) return false;
  if (kind == "gun") {
    if (M.seats[seat].player) {
      if (!g.guns || !g.guns->kinds.count(what)) return false;
      if (const std::string slot = b->value("slot", ""); !slot.empty()) {
        auto& carry = g.guns->carry;
        std::erase_if(carry, [&](const std::string& item) { return weapon_slot(*this, item) == slot; });
        if (slot == "primary") carry.insert(carry.begin(), what);
        else carry.insert(carry.begin() + (carry.size() > 1 ? 1 : 0), what);
        g.guns->sel = -1;
      }
      if (std::find(g.guns->carry.begin(), g.guns->carry.end(), what) == g.guns->carry.end()) g.guns->carry.push_back(what);
      const GunKind& k = g.guns->kinds[what];
      const int capacity = g.guns->clip_size(k);
      g.guns->mag[what] = capacity;
      g.guns->ammo[k.ammo] = k.reserve > 0 ? k.reserve : std::max(g.guns->ammo[k.ammo], (capacity > 0 ? capacity : k.mag) * 3);
      g.guns->pick((int)(std::find(g.guns->carry.begin(), g.guns->carry.end(), what) - g.guns->carry.begin()));
    }
    gun_of[seat] = what;
    if (seat < (int)paid.size()) paid[seat] = cost; // a save order in the buy phase gives it back
  } else if (kind == "shield" && spec.contains("armour")) {
    const double want = b->value("armour", 0.0);
    const bool hat = b->value("helmet", false);
    if (want <= 0 && armour[seat] < b->value("needs_armour", 0.0)) return false;
    if (armour[seat] >= std::max(want, 1.0) - 0.5 && (!hat || helmet[seat])) return false;
    if (want <= 0 && !hat) return false;
    armour[seat] = std::max(armour[seat], want), helmet[seat] = helmet[seat] || hat;
  } else if (kind == "shield") {
    double hp = b->value("hp", 0.0);
    if (hp <= shield[seat]) return false;
    shield[seat] = hp;
    if (M.seats[seat].player) g.arena->life.hp = g.arena->life.max_hp + (int)hp;
    else if (auto c = M.seats[seat].mob.lock(); c && c->brain) c->hp = c->brain->max_hp + (float)hp;
  } else {
    std::string id = what.substr(8);
    if (spec.value("hub", false)) {
      const auto& kit = arr(agent_at(*this, seat), "kit");
      if (std::find(kit.begin(), kit.end(), id) == kit.end()) return false;
    }
    if (b->contains("ult") || left[seat][id] >= b->value("max", 1)) return false;
    if (const std::string sd = b->value("side", ""); !sd.empty() && sd[0] != side_of(g, seat)) return false;
    left[seat][id]++;
  }
  money[seat] -= cost;
  if (unsigned tm = M.seats[seat].team; tm < 2) team_spent[tm] += cost;
  if (M.seats[seat].player) say("bought", what), buy_t = clock, buy_ok = true;
  return true;
}

// The budget rule: "eco" (0-1) is the economy sense. A good one buys a gun only when a full buy (the dearest gun it
// can pay for plus a shield) leaves the next round's floor, and saves otherwise; a poor one spends what it has.
void Tac::bot_buy(Game& g, int seat) {
  if (seat < 0 || seat >= (int)money.size() || (agent_of[seat] < 0 && !agents(*this).empty())) return;
  bool me = g.match->seats[seat].player;
  float eco = me ? jn(spec, "player_eco", 0.8f) : jn(rank_row(), "eco", 0.5f);
  double floor_ = eco * jn(spec, "save_floor", 1500), light = 0, heavy = 0;
  std::string light_id, heavy_id;
  for (auto& s : arr(spec, "shields")) { // the first is the light one, the last the heavy
    if (spec.contains("armour")) {
      if (s.value("armour", 0.0) <= 0) continue;
      if (s.value("helmet", false)) heavy = s.value("cost", 0.0), heavy_id = s.value("id", "");
      else light = s.value("cost", 0.0), light_id = s.value("id", "");
      continue;
    }
    if (light_id.empty()) light = s.value("cost", 0.0), light_id = s.value("id", "");
    else heavy = s.value("cost", 0.0), heavy_id = s.value("id", "");
  }
  std::vector<std::string> got;
  if (gun_of[seat].empty()) {
    const json* best = nullptr;
    json tiers = spec.value("bot_tiers", json::array());
    for (auto& b : arr(spec, "buy")) {
      if (const std::string sd = b.value("side", ""); !sd.empty() && sd[0] != side_of(g, seat)) continue;
      if (b.contains("bot_min") && money[seat] < b.value("bot_min", 0.0)) continue;
      if (b.value("bot_one", false) && std::any_of(gun_of.begin(), gun_of.end(), [&](const std::string& x) { return x == b.value("gun", ""); })) continue;
      if ((tiers.empty() || std::find(tiers.begin(), tiers.end(), b.value("tier", "")) != tiers.end()) && b.value("cost", 0.0) + (eco > 0.5f ? light : 0) <= money[seat] && (!best || b.value("cost", 0.0) > (*best).value("cost", 0.0))) best = &b;
    }
    bool full = best && (*best).value("tier", "") != "sidearm" && money[seat] - (*best).value("cost", 0.0) >= floor_ * 0.3;
    if (best && (eco < 0.3f || full || money[seat] >= jn(spec, "full_buy", 3900)) && buy(g, seat, (*best)["gun"])) got.push_back((*best).value("name", ""));
  }
  const bool worn = spec.contains("armour");
  if (!heavy_id.empty() && money[seat] - heavy >= floor_ * 0.5 && buy(g, seat, heavy_id)) got.push_back(worn ? "vest and helmet" : "heavy shield");
  else if (!light_id.empty() && money[seat] - light >= floor_ * 0.2 && buy(g, seat, light_id)) got.push_back(worn ? "vest" : "light shield");
  for (auto& r : arr(spec, "gear"))
    if (r.value("kit", false) && side_of(g, seat) == 'D' && buy(g, seat, r.value("id", ""))) got.push_back(r.value("name", ""));
  for (auto& id : agent_at(*this, seat).value("kit", json::array()))
    while (buy(g, seat, "ability:" + id.get<std::string>())) got.push_back(w.defs[id.get<std::string>()].value("name", ""));
  if (me) {
    std::set<std::string> once(got.begin(), got.end());
    buy_plan = once.empty() ? (worn ? "save money this round" : "save coins this round") : "buy " + join(std::vector<std::string>(once.begin(), once.end()), " and ");
  }
}

// ---------- casting ----------
bool Tac::cast(Game& g, int seat, const std::string& id) {
  if (!g.match || seat < 0 || seat >= (int)cool.size() || !w.defs.contains(id) || phase != "match") return false;
  const json& d = w.defs[id];
  if (cool[seat][id] > clock || !g.match->seats[seat].alive || g.match->frozen() || g.match->state != "round") return false;
  bool is_ult = d.contains("ult");
  if (is_ult && !tac_feature(spec, "ultimate")) return false;
  if (is_ult && ult[seat] < d["ult"].get<double>()) return false;
  if (!is_ult && d.contains("max") && left[seat][id] <= 0) return false;
  if (has(seat, "suppressed") || has(seat, "detained") || has(seat, "phased")) return false; // suppress-abilities, detain
  int body = -1; // "needs": a soul orb of its own kill (the passive's) or a foe's body near
  if (const std::string need = d.value("needs", ""); !need.empty()) {
    const json& pa = passive_of(*this, seat);
    if ((body = body_for(*this, seat, need, need == "soul" ? jn(pa, "near", 15) : 15, need == "soul" ? jn(pa, "orb_s", 3) : 1e9f)) < 0) return false;
  }
  g_cur = &g;
  const glm::vec3 launch = where(seat), forward = facing(seat);
  g_cast_id = id, g_refund = false;
  bool ok = Abl::use(w, seat, id);
  Abl::resolve(w);
  if (!ok) return false;
  const bool refund = g_refund; // a return to an anchor, a duel with nobody in front: the charge kept
  g_refund = false;
  if (body >= 0) bodies[body].taken = true, say(d["needs"] == "soul" ? "soul_taken" : "body_read", who(seat));
  auto art = used[id] % 2 != 0 ? d.find("alternate_art") : d.end();
  if (art == d.end()) art = d.find("art");
  if (art != d.end() && launch.x < FAR_ * 0.5f) {
    const glm::vec3 at = cast_point(g, launch, forward, jn(*art, "ahead", 0));
    visuals.push_back({&*art, at, forward, clock, clock + jn(*art, "duration", 0.7f)});
  }
  if (refund) {}
  else if (is_ult) ult[seat] = 0;
  else if (d.contains("max")) {
    left[seat][id] = std::max(0, left[seat][id] - 1);
    if (d.contains("recharge") && !regen[seat].count(id)) regen[seat][id] = clock + jn(d, "recharge", 40);
  }
  cool[seat][id] = clock + (refund ? 1.0 : jn(d, "cool", 10));
  used[id]++, casts++;
  if (unsigned tm = g.match->seats[seat].team; tm < 2) team_casts[tm]++;
  if (g.match->seats[seat].player) say(is_ult ? "ult" : "ability", id); // the player's (achievements count them)
  else g.sfx_at("magic_cast", launch); // another's cast: heard by direction (positional_audio)
  say("cast", id); // the ability_cast / ultimate_cast cues
  return true;
}

// when a bot (or the auto-player) uses an ability: its "bot" rule, read against the round; aim: the point it is for
// (a choke on the way, the site, the foe in sight, a body; FAR_ none). Rules: choke (the moving side smokes the chokes on
// its way, the holding side the foe it sees), entry (going into the site), push (recon before the push; the holding side
// early in the round), hold (traps and walls where it holds), planted (a foe on the site), ally_down, ally_hurt, seen
// (a foe in sight), soul (an orb of its kill, hurt or fighting), body (a foe's body near), decisive (the fight for the
// site: in sight of a foe near it, or going in)
static bool wants(Game& g, Tac& t, int seat, const json& d, glm::vec3& aim) {
  Match& M = *g.match;
  aim = glm::vec3(FAR_);
  std::string rule = d.value("bot", "");
  glm::vec3 me = where(seat), goal = goal_for(M, seat);
  if (me.x >= FAR_ * 0.5f) return false;
  bool att = M.seats[seat].team == attack_team(M);
  const bool moving = att ? M.planted < 0 : M.planted >= 0; // the side that must go in
  float dg = flat(me, goal), r = M.points.empty() ? 3 : M.points[0].radius;
  const double t0 = M.num("rounds", "freeze", 2);
  int foe = -1; // the nearest foe it sees (a bot: its eyes now; the player: in the open within 20 m)
  auto c = mob_of(seat);
  for (int i = 0; i < (int)M.seats.size(); i++) {
    if (!foes(seat, i) || !live(i) || has_st(t, i, "phased")) continue;
    const glm::vec3 p = where(i);
    if (M.seats[seat].player) { if (flat(p, me) > 20 || !g.arena->clear(me + EYE_, p + EYE_) || smoked(t, me + EYE_, p)) continue; }
    else {
      bool s = false;
      if (c && c->brain) for (auto& x : c->brain->seen) s = s || (x.now && (x.player ? M.seats[i].player : x.who.lock() == mob_of(i)));
      if (!s) continue;
    }
    if (foe < 0 || flat(p, me) < flat(where(foe), me)) foe = i;
  }
  auto choke_near = [&](glm::vec3 to) { // the map's choke nearest a point (FAR_ none)
    glm::vec3 best(FAR_);
    for (const auto& k : arr(active_map(t), "chokes")) if (glm::vec3 p = v3(k); best.x >= FAR_ * 0.5f || flat(p, to) < flat(best, to)) best = p;
    return best;
  };
  if (rule == "choke") {
    if (moving) {
      for (const auto& k : arr(active_map(t), "chokes")) {
        glm::vec3 p = v3(k);
        if (flat(me, p) < 12 && flat(p, goal) < dg - 1) return aim = p, true;
      }
      if (arr(active_map(t), "chokes").empty() && dg < 25 && dg > r + 4) return aim = goal, true; // a map with no chokes drawn: the site itself
    }
    if (!moving && foe >= 0) return aim = where(foe), true;
    return false;
  }
  if (rule == "entry") return aim = goal, dg < 15 && dg > r && moving;
  if (rule == "push") {
    if (moving && dg < 30 && dg > r + 4) return aim = goal, true;
    if (!moving && M.t > t0 + 3 && M.t < t0 + 25 && dg < r + 10) { aim = choke_near(goal); if (aim.x >= FAR_ * 0.5f) aim = goal; return true; }
    return false;
  }
  if (rule == "hold") {
    if (moving || dg > r + 6 || M.t < t0 + 2) return false;
    aim = choke_near(goal);
    if (aim.x >= FAR_ * 0.5f || flat(aim, me) > 20) aim = goal;
    return true;
  }
  if (rule == "planted") return foe >= 0 && flat(where(foe), goal) < r + 3 && (aim = where(foe), true);
  if (rule == "ally_down") {
    for (const auto& ally : M.seats)
      if (!ally.alive && ally.team == M.seats[seat].team && glm::distance(me, ally.down_at) < 8 &&
          g.arena->clear(me + glm::vec3(0, 0.8f, 0), ally.down_at + glm::vec3(0, 0.8f, 0))) return true;
    return false;
  }
  if (rule == "ally_hurt") {
    for (int i = 0; i < (int)M.seats.size(); i++)
      if (M.seats[i].team == M.seats[seat].team && M.seats[i].alive && hp_share(i) < 0.6 && flat(where(i), me) < jn(d.value("do", json::array()).empty() ? json() : d["do"][0], "range", 10)) return true;
    return false;
  }
  if (rule == "seen") return foe >= 0 && (aim = where(foe), true);
  if (rule == "soul") return body_for(t, seat, "soul", jn(passive_of(t, seat), "near", 15), jn(passive_of(t, seat), "orb_s", 3)) >= 0 && (hp_share(seat) < 0.8 || foe >= 0);
  if (rule == "body") {
    int b = body_for(t, seat, "body", 15, 1e9f);
    return b >= 0 && (aim = t.bodies[b].at, true);
  }
  if (rule == "decisive") {
    if (foe >= 0 && (flat(where(foe), goal) < 25 || dg < 25)) return aim = where(foe), true;
    return moving && dg < 20 && dg > r && (aim = goal, true);
  }
  return false;
}

static void think_casts(Game& g, Tac& t, int seat) {
  if (seat >= (int)t.agent_of.size() || (t.agent_of[seat] < 0 && !agents(t).empty())) return;
  if (g.match->frozen() || g.match->state != "round") return; // the buy phase and a round's end: no casting (cast() refuses; C2's 202 refusals)
  if (t.cool[seat]["_"] > t.clock) return; // one try a second and a half at most
  t.cool[seat]["_"] = t.clock + 1.5;
  bool me = g.match->seats[seat].player;
  if (!me && t.rng.randf() > jn(t.rank_row(), "cast", 1)) return; // the rank's ability use
  const json& a = agent_at(t, seat);
  std::vector<std::string> kit;
  if (a.contains("ult")) kit.push_back(a["ult"]); // the ultimate first when it is charged
  for (auto& id : a.value("kit", json::array())) kit.push_back(id);
  for (auto& id : kit) {
    glm::vec3 aim;
    if (!t.w.defs.contains(id)) continue;
    const json& d = t.w.defs[id];
    if (d.contains("ult") ? t.ult[seat] < d["ult"].get<double>() : (d.contains("max") && t.left[seat][id] <= 0)) continue; // not ready: no try
    if (t.cool[seat][id] > t.clock || !wants(g, t, seat, d, aim)) continue;
    // no try while the seat cannot cast at all (suppressed, detained, phased) or the ability's body or soul orb is not near
    if (t.has(seat, "suppressed") || t.has(seat, "detained") || t.has(seat, "phased")) return;
    if (const std::string need = d.value("needs", ""); !need.empty() &&
        body_for(t, seat, need, need == "soul" ? jn(passive_of(t, seat), "near", 15) : 15, need == "soul" ? jn(passive_of(t, seat), "orb_s", 3) : 1e9f) < 0) continue;
    g_aim = aim;
    const bool ok = t.cast(g, seat, id);
    g_aim = glm::vec3(FAR_);
    if (!ok) { // what still refuses it (the auto-player's report: casts per mechanic "refused <why>")
      if (me) t.refused++, t.fired[!g.match->seats[seat].alive ? "refused dead" : g.match->frozen() || g.match->state != "round" ? "refused not in round" : "refused by the ability rules"]++;
      continue;
    }
    const std::string why = t.w.defs[id].value("bot", "");
    if (me) t.doing = "use " + t.w.defs[id].value("name", id) + (t.w.defs[id].contains("ult") ? " (ultimate)" : "") + " (" + why + ")";
    else if (auto c = mob_of(seat); c && c->brain) c->brain->doing = "use " + t.w.defs[id].value("name", id) + " (" + why + ")";
    return;
  }
}

// ---------- map features: doors to break, ropes to climb ----------
static bool near_door(const Tac::Door& d, glm::vec3 p, float pad) {
  glm::vec3 h = d.size * 0.5f + glm::vec3(pad);
  return std::abs(p.x - d.at.x) <= h.x && std::abs(p.y - d.at.y) <= h.y && std::abs(p.z - d.at.z) <= h.z;
}
static Solid* door_solid(Game& g, Tac::Door& d) { // its solid, put back if the level was made again (the editor)
  auto& S = g.level.solids;
  if (d.slot < 0 || d.slot >= (int)S.size() || S[d.slot].size != d.size) d.slot = (int)S.size(), S.push_back({d.at, d.size, 0});
  return &S[d.slot];
}
static void door_changed(Game& g, const Tac::Door& d) {
  if (g.arena && g.arena->mobs.nav.on) g.arena->mobs.nav.changed(d.at - d.size * 0.5f - glm::vec3(0.3f), d.at + d.size * 0.5f + glm::vec3(0.3f));
}
void Tac::hit_door(Game& g, int i, float dmg) {
  Door& d = doors[i];
  if (d.left <= 0 || d.open) return;
  if ((d.left -= dmg) > 0) return;
  door_solid(g, d)->centre.y = -1e4f; // gone for the round's rest
  door_changed(g, d);
  breaks++;
  if (d.kind) props_broken++;
  say(d.kind == 1 ? "glass_break" : d.kind == 2 ? "crate_break" : "door_broken", std::to_string(i));
}
float Tac::shoot_prop(Game& g, glm::vec3 from, glm::vec3 dir, float at, float dmg, float& out) {
  const glm::vec3 hit = from + dir * (at + 0.02f);
  for (int i = 0; i < (int)doors.size(); i++) {
    Door& d = doors[i];
    if (!d.kind || d.left <= 0 || !near_door(d, hit, 0.06f)) continue;
    float e = at + 0.02f;
    while (e < at + 3 && near_door(d, from + dir * e, 0.03f)) e += 0.03f;
    g_cur = &g;
    hit_door(g, i, dmg);
    out = e + 0.02f;
    return jn(spec.value("pen", json::object()), "prop_mul", 0.5f);
  }
  return 0;
}
void Tac::doors_shut(Game& g) {
  for (auto& d : doors) {
    Solid* s = door_solid(g, d);
    const glm::vec3 want = d.open0 ? glm::vec3(d.at.x, -1e4f, d.at.z) : d.at;
    d.turn_at = 0, d.open = d.open0;
    if (d.left < d.hp || s->centre != want) d.left = d.hp, s->centre = want, door_changed(g, d);
  }
}
static void door_flip(Game& g, Tac& t, int i) { // a switched door opens or shuts; a rotating door's other leaf does the opposite
  auto set = [&](int k, bool open) {
    Tac::Door& d = t.doors[k];
    if (d.left <= 0) return;
    d.open = open, door_solid(g, d)->centre = open ? glm::vec3(d.at.x, -1e4f, d.at.z) : d.at;
    door_changed(g, d);
    say(open ? "door_open" : "door_shut", std::to_string(k));
  };
  const bool open = !t.doors[i].open;
  set(i, open);
  if (int p = t.doors[i].pair; p >= 0 && p < (int)t.doors.size() && p != i) set(p, !open);
  t.toggles++;
}
static void make_noise(Game& g, glm::vec3 at, int seat, float range) { // a map sound the foes of seat hear (bots learn where)
  if (g.arena && g.arena->mobs.bots) {
    MobP who;
    if (g.match && seat >= 0 && seat < (int)g.match->seats.size() && !g.match->seats[seat].player) who = g.match->seats[seat].mob.lock();
    g.arena->mobs.bots->noise(g.arena->mobs, at, who, range);
  }
}
void Tac::use_switch(Game& g, int i) {
  if (i < 0 || i >= (int)doors.size() || doors[i].left <= 0 || doors[i].turn_at > 0) return; // once turning it cannot be stopped
  g_cur = &g;
  say("switch", std::to_string(i));
  if (doors[i].turn_s > 0) { // a rotating door: loud while it turns, then the leaves flip
    doors[i].turn_at = clock + doors[i].turn_s;
    say("door_turning", std::to_string(i));
    make_noise(g, doors[i].at, -1, 60), make_noise(g, doors[i].at, 0, 60);
    return;
  }
  door_flip(g, *this, i);
}
void Tac::draw(const Game& g) const {
  static GLuint white = 0;
  if (!white) { uint8_t px[4] = {255, 255, 255, 255}; white = texture_create(px, 1, 1); }
  Material m;
  m.tex = white, m.unsnapped = true;
  const Mesh& cube = godot_mesh(false, 0);
  auto put = [&](glm::vec3 at, glm::vec3 size, float turn = 0, glm::vec3 axis = glm::vec3(0, 0, 1)) {
    ps1_draw(cube, m, glm::scale(glm::rotate(glm::translate(glm::mat4(1), at), turn, axis), size));
  };
  for (auto& d : doors) {
    // C4: the map's trim on the leaf and its frame (two jambs and a lintel, kept when the leaf is gone); a breakable one is
    // boarded (two crossed planks) and reddens as it takes hits
    const bool along_x = d.size.x >= d.size.z, breakable = d.sw.x >= 1e8f && d.turn_s <= 0;
    const float wide = along_x ? d.size.x : d.size.z, thin = along_x ? d.size.z : d.size.x, hurt = 1 - d.left / std::max(1.0f, d.hp);
    const glm::vec3 side = along_x ? glm::vec3(1, 0, 0) : glm::vec3(0, 0, 1), deep = along_x ? glm::vec3(0, 0, 1) : glm::vec3(1, 0, 0);
    m.tex = trim ? trim : white;
    m.tint = glm::mix(d.c, glm::vec3(1), trim ? 0.6f : 0.0f) * 0.45f;
    for (float s : {-1.0f, 1.0f}) put(d.at + side * (s * (wide * 0.5f + 0.09f)) + glm::vec3(0, 0.09f, 0), side * 0.18f + deep * (thin + 0.12f) + glm::vec3(0, d.size.y + 0.18f, 0));
    put(d.at + glm::vec3(0, d.size.y * 0.5f + 0.09f, 0), side * (wide + 0.36f) + deep * (thin + 0.12f) + glm::vec3(0, 0.18f, 0));
    if (d.left > 0 && !d.open) {
      m.tint = glm::mix(d.c, glm::vec3(1), trim ? 0.6f : 0.0f) * (0.55f + 0.45f * (1 - hurt)) * glm::mix(glm::vec3(1), glm::vec3(1.25f, 0.6f, 0.5f), breakable ? hurt : 0.0f);
      ps1_draw(cube, m, glm::scale(glm::translate(glm::mat4(1), d.at), d.size));
      if (breakable) { // the planks across both faces: it reads as boarded up, so it can be shot or hit through
        m.tex = white, m.tint = glm::vec3(0.36f, 0.24f, 0.14f);
        const float diag = sqrtf(wide * wide + d.size.y * d.size.y) * 0.92f, lean = atan2f(d.size.y, wide);
        for (float f : {-1.0f, 1.0f})
          for (float s : {-1.0f, 1.0f})
            put(d.at + deep * (f * (thin * 0.5f + 0.03f)), along_x ? glm::vec3(diag, 0.22f, 0.05f) : glm::vec3(0.05f, 0.22f, diag), s * lean, deep);
      }
    }
    m.tex = white;
    if (d.sw.x < 1e8f) m.tint = glm::vec3(0.9f, 0.75f, 0.2f), ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), d.sw + glm::vec3(0, 1.2f, 0)), glm::vec3(0.35f, 0.5f, 0.35f)));
  }
  for (auto& p : pads) m.tint = glm::vec3(0.3f, 0.9f, 0.95f), ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), p.from + glm::vec3(0, 0.03f, 0)), glm::vec3(1.6f, 0.06f, 1.6f)));
  for (auto& r : ropes)
    if (r.zip) { // the line itself: a thin box from end to end
      glm::vec3 a = r.a + glm::vec3(0, 2.2f, 0), d = r.b - r.a;
      m.tint = glm::vec3(0.75f, 0.65f, 0.45f);
      ps1_draw(godot_mesh(false, 0), m, glm::translate(glm::mat4(1), a + d * 0.5f) * glm::rotate(glm::mat4(1), atan2f(d.x, d.z), glm::vec3(0, 1, 0)) *
                                          glm::rotate(glm::mat4(1), -atan2f(d.y, glm::length(glm::vec2(d.x, d.z))), glm::vec3(1, 0, 0)) * glm::scale(glm::mat4(1), glm::vec3(0.06f, 0.06f, glm::length(d))));
    }
}
// one step on a rope at height y going dir: the new height; done when it reaches either end
static float climb(const Tac::Rope& r, float y, int dir, double dt, bool& done) { return line_step(y, r.low, r.high, dir, r.speed, (float)dt, done); } // traverse.h
static glm::vec3 rope_pos(const Tac::Rope& r, float y) { return line_at(r.a, r.b, y, r.low, r.high); }
// a shortcut toward goal: the near end of a pad, rope or line whose far end is much nearer than walking (FAR_: none)
static glm::vec3 shortcut(const Tac& t, glm::vec3 p, glm::vec3 goal, int* rope = nullptr, int* dir = nullptr, bool pads = true) {
  const float direct = glm::length(goal - p);
  glm::vec3 best(FAR_);
  float cost = direct * 0.7f;
  if (direct < 12 || goal.x >= FAR_ * 0.5f) return best;
  auto take = [&](glm::vec3 in, glm::vec3 out, int r, int d) {
    if (float c = glm::length(in - p) + glm::length(goal - out) + 2; c < cost) {
      cost = c, best = in;
      if (rope) *rope = r;
      if (dir) *dir = d;
    }
  };
  if (pads) for (auto& pd : t.pads) take(pd.from, pd.to, -1, 0);
  for (int i = 0; i < (int)t.ropes.size(); i++)
    if (t.ropes[i].zip) take(t.ropes[i].foot, t.ropes[i].top, i, 1), take(t.ropes[i].top, t.ropes[i].foot, i, -1);
  return best;
}
// a defender bot that holds the map's overlook: the team's last bot seat, while the charge is not down
static bool rope_holder(const Match& M, int seat) {
  for (int j = (int)M.seats.size() - 1; j >= 0; j--)
    if (M.seats[j].team == M.seats[seat].team && !M.seats[j].player) return j == seat;
  return false;
}
static int breacher_door(const Game& g, const Tac& t, const Match& M, int seat) { // an attacker bot (the team's second) opens the nearest shut door
  int k = 0;
  for (int j = 0; j < seat; j++) k += M.seats[j].team == M.seats[seat].team && !M.seats[j].player;
  if (k != 1) return -1;
  int best = -1;
  glm::vec3 me = where(seat);
  for (int i = 0; i < (int)t.doors.size(); i++)
    if (t.doors[i].left > 0 && !t.doors[i].open && t.doors[i].turn_at <= 0 && (best < 0 || flat(t.doors[i].front, me) < flat(t.doors[best].front, me))) best = i;
  return best;
}

// the seat brain: the shooter bot's mind with the round's errand, and its abilities first
static bool brain(Game& g, Match& M, Match::Seat& s, Mob& c, double dt) {
  Mobs& m = g.arena->mobs;
  Tac& t = *g.tac;
  MobP self = s.mob.lock();
  if (!self || !m.bots) return Match::creature_brain(g, M, s, c, dt);
  int seat = (int)(&s - M.seats.data());
  if (!c.brain) { // a new round's body: the buy, then the bot (the rank's skill), its shield
    if (seat < (int)t.money.size() && !(s.team == M.my && t.save_round == M.round)) t.bot_buy(g, seat); // a save order: no buy
    const std::string free_gun = t.spec.contains("side_gun") ? t.spec["side_gun"][t.side_of(g, seat) == 'A' ? 0 : 1].get<std::string>() : t.spec.value("gun", "sidearm");
    std::string gun = seat < (int)t.gun_of.size() && !t.gun_of[seat].empty() ? t.gun_of[seat] : free_gun;
    if (!g.guns || !g.guns->kinds.count(gun)) gun = free_gun;
    const json& rk = t.rank_row();
    m.bots->attach(m, c, s.team, t.match_skill.empty() ? rk.value("skill", t.spec.value("skill", std::string("normal"))) : t.match_skill, gun);
    if (rk.contains("squad")) m.bots->squad = rk["squad"].get<float>();
    if (seat < (int)t.shield.size()) c.hp += (float)t.shield[seat];
  }
  if (M.state != "round" || M.frozen()) {
    c.dir = c.face = glm::vec3(0), c.goal = glm::vec3(FAR_), c.mode = "wander";
    return true;
  }
  c.brain->goal = goal_for(M, seat);
  bool att = s.team == attack_team(M);
  if (!att && M.planted < 0) { // a defender holds just behind its site's main choke (the map's site "hold"), not the pad's middle
    const json& sites = arr(active_map(t), "sites");
    for (int i = 0; i < (int)M.points.size() && i < (int)sites.size(); i++)
      if (glm::length(M.points[i].at - c.brain->goal) < 0.5f && sites[i].contains("hold")) c.brain->goal = v3(sites[i]["hold"]);
    int hot = -1; // a team-mate sees attackers near a site: the defence rotates there
    float best = 40; // seen within 40 m of a site (three sites on a wide map lie 45 m apart): the defence goes
    for (auto& o : M.seats)
      if (auto oc = o.mob.lock(); oc && o.team == s.team && oc->brain && oc->mode != "dead")
        for (auto& x : oc->brain->seen)
          if (x.now)
            for (int i = 0; i < (int)M.points.size(); i++)
              if (flat(x.at, M.points[i].at) < best) best = flat(x.at, M.points[i].at), hot = i;
    if (hot >= 0) c.brain->goal = M.points[hot].at;
  }
  obey(g, t, M, seat, c); // team-command-chat: the player's order over the errand
  if (g.guns && t.spec.contains("drops") && seat < (int)t.gun_of.size()) { // a better gun on the floor near: go and take it
    bool sees = false;
    for (auto& x : c.brain->seen) sees = sees || x.now;
    for (auto& p : g.guns->pickups)
      if (!sees && !p.gun.empty() && flat(p.at, c.p) < 10 && gun_cost(t, p.gun) > gun_cost(t, t.gun_of[seat])) { c.brain->goal = p.at; break; }
  }
  if (att && M.planted < 0 && M.spec.value("split_spawn", false) && M.teams[s.team].spawns.size() > 1 &&
      std::any_of(t.ropes.begin(), t.ropes.end(), [](const Tac::Rope& r) { return r.zip; }) && t.grouped[&c] != M.round) {
    // split spawn joined by a line: the push gathers at one end (alternating by round); the other group rides over first (over an order: it gathers, then goes)
    const auto& sp = M.teams[s.team].spawns;
    glm::vec3 stack = sp[0];
    if (M.round % 2) for (glm::vec3 p : sp) if (flat(p, sp[0]) > flat(stack, sp[0])) stack = p;
    if (flat(c.p, stack) < 28) t.grouped[&c] = M.round;
    else c.brain->goal = stack;
  }
  if ((att && M.planted < 0) || (!att && M.planted >= 0)) { // the side that must move: to the site, fighting only what it sees (no hunting a memory)
    size_t n = c.brain->seen.size();
    std::erase_if(c.brain->seen, [](const Brain::Seen& x) { return !x.now; });
    if (c.brain->seen.size() != n) c.brain->target = -1;
  }
  g_cur = &g;
  if (auto on = t.climbing.find(&c); on != t.climbing.end() && on->second.rope < (int)t.ropes.size()) { // riding a rope or line to its end
    const Tac::Rope& r = t.ropes[on->second.rope];
    bool done = false;
    on->second.y = climb(r, on->second.y, on->second.dir, dt, done);
    c.dir = c.face = glm::vec3(0), c.v = glm::vec3(0), c.p = rope_pos(r, on->second.y);
    if (r.ladder && (int)(t.clock * 60) % 24 == 0) say("ladder_climb", who(seat)), make_noise(g, c.p, seat, 30);
    if (done) c.p = (on->second.dir > 0 ? r.top : r.foot) + glm::vec3(0, 0.05f, 0), say(r.zip ? "zip_line" : "rope", on->second.dir > 0 ? "up" : "down"), t.climbs++, t.climbing.erase(on);
    return true;
  }
  if (!t.ropes.empty() && !t.ropes[0].zip && !att && M.planted < 0 && rope_holder(M, seat)) { // up the rope to the overlook, then hold it
    const Tac::Rope& r = t.ropes[0];
    if (flat(c.p, r.foot) < 1.6f && c.p.y < r.low + 0.5f) return t.climbing[&c] = {0, 1, std::max(r.low, c.p.y)}, true;
    c.brain->goal = c.p.y > r.high - 0.5f ? r.top : r.foot; // on the overlook: stay; below: to the rope's foot
  } else { // a pad, rope or line much nearer the errand: go to its near end (a pad then works by itself; a line is ridden)
    int ri = -1, rd = 0;
    if (glm::vec3 in = shortcut(t, c.p, c.brain->goal, &ri, &rd); in.x < FAR_ * 0.5f) {
      if (ri >= 0 && glm::length(c.p - in) < 1.3f) return t.climbing[&c] = {ri, rd, rd > 0 ? t.ropes[ri].low : t.ropes[ri].high}, true;
      c.brain->goal = in;
    }
  }
  if (seat == M.charge_retriever(g))
    c.brain->goal = M.charge_at;
  else if (att && M.planted < 0)
    if (int d = breacher_door(g, t, M, seat); d >= 0) { // bash the door open from its front
      Tac::Door& door = t.doors[d];
      if (door.sw.x < 1e8f) { // a switched door: press its switch (the use key's way), else walk to it
        if (flat(c.p, door.sw) < 1.3f) t.use_switch(g, d);
        else c.brain->goal = door.sw;
      } else if (flat(c.p, door.front) < 1.4f) {
        c.dir = c.face = glm::vec3(0);
        c.brain->yaw = atan2f(door.at.x - c.p.x, door.at.z - c.p.z);
        t.hit_door(g, d, 12 * (float)dt);
        return true;
      } else c.brain->goal = door.front;
    }
  answer_before(g, t, seat, c); // out of a foe's fire or strike first
  think_casts(g, t, seat);
  const bool done = Bots::think(m, self, dt);
  answer_after(g, t, seat, c, dt); // turned from a flash; a foe device shot when no foe is in sight
  return done;
}

// ---------- C2: each step: the zones, statuses, charges coming back, marks, bodies, ability weapons, the duel ----------
static const std::set<std::string> SELF_ACTS = {"dash", "mend", "buff", "phase", "warp", "seeker", "drone", "decoy", "weapon", "duel", "back", "lift"};
static std::vector<int> foes_in(const Tac::Zone& z, float r, bool sight) { // living foes of the zone's team within r (sight: seen from it)
  std::vector<int> out;
  Match& M = *g_cur->match;
  for (int i = 0; i < (int)M.seats.size(); i++) {
    if (M.seats[i].team == z.team || !live(i) || has_st(tac(), i, "phased")) continue;
    const glm::vec3 p = where(i);
    if (flat(p, z.at) > r || fabsf(p.y - z.at.y) > 4) continue;
    if (sight && (!g_cur->arena->clear(z.at + glm::vec3(0, 0.6f, 0), p + EYE_) || smoked(tac(), z.at, p))) continue;
    out.push_back(i);
  }
  std::sort(out.begin(), out.end(), [&](int a, int b) { return flat(where(a), z.at) < flat(where(b), z.at); });
  return out;
}
static void slow_fx(Game& g, int i, const char* from) { // the base "slow" kind (fields and snares of every tactical record)
  if (g.match->seats[i].player) g.arena->life.fx.apply(Json("slow"), from);
  else if (auto c = mob_of(i)) Fx::own(g.arena->mobs, *c), c->fx.apply(Json("slow"), from);
}
static void glide_to(Tac::Zone& z, glm::vec3 d, bool through) { // a device moving on; false: stopped by a wall
  const glm::vec3 up(0, 0.4f, 0);
  if (!through && !g_cur->arena->clear(z.at + up, z.at + up + d * 1.5f)) { z.speed = 0; return; }
  z.at += d;
  if (float y = g_cur->arena->floor_at(z.at + glm::vec3(0, 1.5f, 0)); y > -1e8f) z.at.y = y;
}
static void tick_zones(Game& g, Tac& t, Match& M, double dt) {
  for (auto& z : t.zones) // what runs out: its end said; a wall's solid sunk
    if (!z.spent && z.until <= t.clock) {
      z.spent = true;
      if (z.kind == "smoke") say("smoke_down", who(z.seat));
      else if (z.kind == "wall") say("wall_down", who(z.seat));
      else if (z.kind == "mend") say("healed_end", who(z.target));
    }
  for (auto& z : t.zones)
    if (z.spent && z.kind == "wall" && z.solid >= 0) wall_solid(g, z, false), t.free_solids.push_back(z.solid), z.solid = -1;
  std::erase_if(t.zones, [](const Tac::Zone& z) { return z.spent; });
  const double now = t.clock;
  const float fdt = (float)dt;
  for (size_t k = 0; k < t.zones.size(); k++) {
    Tac::Zone& z = t.zones[k];
    if (z.spent) continue;
    const bool pulse = now >= z.next;
    const json& s = z.step;
    if (z.kind == "later") { // a step waiting: its wind-up, its pulses, a trap for the first foe that close
      for (; z.hop < z.hops.size() && now - z.fly0 >= z.hops[z.hop]; z.hop++) say("grenade_bounce", who(z.seat)), t.nade_bounces++;
      if (z.follow && live(z.seat)) z.at = where(z.seat), z.dir = facing(z.seat);
      if (z.armed) {
        std::vector<int> in = foes_in(z, z.trigger, false);
        if (in.empty()) continue;
        z.armed = false, z.hidden = false, z.next = now + jn(s, "arm", 0.3f);
        z.until = z.next + z.n * jn(s, "every", 1) + 0.5;
        t.fired["trap"]++, say("trap_tripped", who(in[0]));
        continue;
      }
      if (!pulse) continue;
      if (!live(z.seat) && SELF_ACTS.count(z.id)) { z.spent = true; continue; }
      const Act act = z.act;
      const json step = z.step;
      const glm::vec3 at = z.at, dir = z.dir;
      const int src = z.seat;
      z.next = now + jn(s, "every", 1);
      if (--z.n <= 0) z.spent = true;
      if (act) act(src, step, at, dir); // may add zones: z is not touched after
      continue;
    }
    if (z.kind == "field") { // slows the foes in it (the base slow kind, as every tactical record had it)
      for (int i : foes_in(z, z.r, false)) slow_fx(g, i, "field"), status_on(i, "slowed", 0.3);
    } else if (z.kind == "snare") { // the first foe in it springs it
      std::vector<int> in = foes_in(z, z.r, false);
      if (in.empty()) continue;
      const int i = in[0];
      z.spent = true;
      if (z.dmg > 0) hurt_seat(i, z.seat, z.dmg, z.at);
      if (s.contains("fx") && s["fx"].is_array())
        for (auto& f : s["fx"]) afflict(i, z.seat, f.get<std::string>(), jn(s, "fx_s", 3));
      else slow_fx(g, i, "snare"), reveal_to(M, z.team, where(i), mob_of(i));
      t.fired["snare"]++, say("snared", M.seats[i].name), say("trap_tripped", who(i));
    } else if (z.kind == "fire" || z.kind == "strike") { // a quarter-second pulse: damage, burning, the step's "also"; fire heals its caster ("heal")
      if (!pulse) continue;
      z.next = now + 0.25;
      std::vector<int> in = foes_in(z, z.r, false);
      if (s.value("team", false))
        for (int i = 0; i < (int)M.seats.size(); i++)
          if (M.seats[i].team == z.team && live(i) && flat(where(i), z.at) <= z.r && fabsf(where(i).y - z.at.y) <= 4) in.push_back(i);
      if (s.value("team", false)) g_dmg_kind = "fire";
      for (int i : in) {
        hurt_seat(i, z.seat, z.dmg * 0.25f, z.at);
        if (z.kind == "fire") afflict(i, z.seat, "burn", 0.6f), also(i, z.seat, s);
      }
      g_dmg_kind = nullptr;
      if (float h = jn(s, "heal", 0); h > 0 && live(z.seat) && flat(where(z.seat), z.at) <= z.r) heal_seat(z.seat, h * 0.25f, 0);
    } else if (z.kind == "wall") { // moving on for "travel" s; burns ("burn" dps) or slows ("slow") the foes crossing it
      if (z.speed > 0 && now < z.next) {
        const glm::vec3 d = z.dir * (z.speed * fdt);
        z.at += d, z.b += d;
        if (z.solid >= 0) wall_solid(g, z, true);
      }
      const float burn = jn(s, "burn", 0);
      if (burn > 0 || s.value("slow", false))
        for (int i = 0; i < (int)M.seats.size(); i++) {
          if (M.seats[i].team == z.team || !live(i) || seg_gap(where(i), z.at, z.b) > 1.0f) continue;
          if (burn > 0) hurt_seat(i, z.seat, burn * fdt, z.at), afflict(i, z.seat, "burn", 0.5f);
          if (s.value("slow", false)) afflict(i, z.seat, "chill", 1);
        }
    } else if (z.kind == "turret") { // every half second the nearest foe it sees in front
      if (!pulse) continue;
      z.next = now + 0.5;
      for (int i : foes_in(z, z.r, true)) {
        if (glm::dot(z.dir, normalized(glm::vec3(where(i).x - z.at.x, 0, where(i).z - z.at.z))) < 0) continue;
        hurt_seat(i, z.seat, z.dmg, z.at), also(i, z.seat, s);
        t.fired["turret"]++, say("turret_fire", who(i));
        break;
      }
    } else if (z.kind == "drone") { // flies on; each second the foes it sees revealed, darts on the first, "mute" suppresses
      if (z.speed > 0) glide_to(z, z.dir * (z.speed * fdt), false);
      if (!pulse) continue;
      z.next = now + 1;
      std::vector<int> in = foes_in(z, z.r, true);
      for (int i : in) {
        afflict(i, z.seat, "reveal", 1.5f);
        if (float m = jn(s, "mute", 0); m > 0) afflict(i, z.seat, "mute", m);
      }
      if (!in.empty()) t.fired["drone"]++;
      if (!in.empty() && z.n > 0) z.n--, afflict(in[0], z.seat, "reveal", jn(s, "dart", 4)), say("dart_hit", who(in[0]));
    } else if (z.kind == "seeker") { // to the foe it locks on (seen, or "track": through walls), else straight on
      if (z.target < 0 || !live(z.target) || has_st(t, z.target, "phased")) {
        std::vector<int> in = foes_in(z, z.r, !s.value("track", false));
        z.target = in.empty() ? -1 : in[0];
      }
      if (int site = z.target < 0 && s.value("plant", false) ? t.helper_site(g, z) : -1; site >= 0) { // "plant": no foe met, it goes to plant or defuse
        glm::vec3 d = M.points[site].at - z.at;
        d.y = 0;
        if (glm::length(d) < M.points[site].radius * 0.6f) { z.until = std::max(z.until, now + 0.2); continue; } // there: it works the device (Match reads helper_on)
        z.dir = normalized(d);
      }
      glm::vec3 go = z.target >= 0 ? normalized(glm::vec3(where(z.target).x - z.at.x, 0, where(z.target).z - z.at.z)) : z.dir;
      if (glm::length(go) < 0.5f) go = z.dir;
      z.dir = go;
      const float was = z.speed;
      glide_to(z, go * (z.speed * fdt), s.value("track", false));
      if (z.speed <= 0) { if (z.target < 0) z.spent = true, say("seeker_end", who(z.seat)); else z.speed = was, z.target = -1; continue; }
      if (z.target < 0 || flat(where(z.target), z.at) > 1.2f) continue;
      const json h = s.value("hit", json::object());
      for (auto& [what, v] : h.items()) {
        if (!v.is_number()) continue;
        if (what == "hurt") hurt_seat(z.target, z.seat, v.get<float>(), z.at);
        else if (what == "blast") { for (int i : foes_in(z, v.get<float>(), false)) if (i != z.target) hurt_seat(i, z.seat, jn(h, "hurt", 40) * 0.6f, z.at); }
        else afflict(z.target, z.seat, what, v.get<float>());
      }
      z.spent = true, t.fired["seeker"]++, say("seeker_hit", who(z.target));
    } else if (z.kind == "decoy_shots") {
      if (!pulse) continue;
      const json burst = s.value("burst", json::array({2, 4})), gap = s.value("gap", json::array({0.8, 2.0}));
      const int shots = burst[0].get<int>() + (int)(t.rng.randf() * (burst[1].get<int>() - burst[0].get<int>() + 1));
      z.next = now + gap[0].get<double>() + t.rng.randf() * (gap[1].get<double>() - gap[0].get<double>());
      z.n += shots;
      const std::string own = z.seat >= 0 && z.seat < (int)t.weapon.size() ? t.weapon[z.seat].gun : "", gun = z.step.value("own_gun", false) && g.guns && g.guns->kinds.count(own) && own != t.spec.value("knife", "") ? own : t.spec.value("gun", "");
      g.sfx_at(g.guns && g.guns->kinds.count(gun) ? g.guns->kinds[gun].sfx : std::string("valorant_gunshot_pistol"), z.at);
      say("decoy_burst", who(z.seat));
      if (g.arena->mobs.bots) g.arena->mobs.bots->noise(g.arena->mobs, z.at, mob_of(z.seat), 30);
      if (z.team == M.my) reveal_to(M, 1 - z.team, z.at, nullptr);
      if (z.next >= z.until) {
        for (int i : foes_in(z, z.r, false)) hurt_seat(i, z.seat, z.dmg, z.at);
        z.spent = true;
      }
      t.fired["decoy_shots"]++;
    } else if (z.kind == "decoy") { // walks on making steps; foes who watch it turn to it, and watched long it bursts as a flash
      if (z.speed > 0) glide_to(z, z.dir * (z.speed * fdt), false);
      if (!pulse) continue;
      z.next = now + 0.5;
      if (g.arena->mobs.bots) g.arena->mobs.bots->noise(g.arena->mobs, z.at, mob_of(z.seat), 15);
      bool burst = false;
      for (int i : foes_in(z, z.r, true)) {
        const glm::vec3 to = normalized(glm::vec3(z.at.x - where(i).x, 0, z.at.z - where(i).z));
        if (auto c = mob_of(i); c && c->brain) c->brain->yaw = atan2f(to.x, to.z), c->brain->doing = "turn to a sound";
        if (glm::dot(facing(i), to) > 0.5f) z.acc += 0.5f;
        burst = burst || z.acc >= 1.5f;
      }
      if (!burst) continue;
      for (int i : foes_in(z, z.r, true))
        if (glm::dot(facing(i), normalized(glm::vec3(z.at.x - where(i).x, 0, z.at.z - where(i).z))) > 0.3f) afflict(i, z.seat, "blind", z.dmg);
      z.spent = true, t.fired["decoy"]++, say("decoy_burst", who(z.seat));
    } else if (z.kind == "well") { // pulls the foes in it to the middle; at its end those still in it are vulnerable
      for (int i : foes_in(z, z.r, false)) {
        const glm::vec3 to = glm::vec3(z.at.x - where(i).x, 0, z.at.z - where(i).z);
        if (glm::length(to) > 0.6f) shove(i, normalized(to) * std::min(glm::length(to), z.speed * fdt));
      }
      if (!z.n && z.until - now <= dt * 1.01) {
        z.n = 1;
        for (int i : foes_in(z, z.r, false)) afflict(i, z.seat, "weak", z.dmg);
      }
    } else if (z.kind == "drag") { // the held foe dragged toward the caster and hurt
      if (!live(z.target) || !live(z.seat)) { z.spent = true; continue; }
      glm::vec3 to = where(z.seat) - where(z.target);
      to.y = 0;
      if (glm::length(to) > 1.5f) shove(z.target, normalized(to) * (z.speed * fdt));
      hurt_seat(z.target, z.seat, z.dmg * fdt, z.at);
    } else if (z.kind == "jam") {
      for (int i : foes_in(z, z.r, false)) status_on(i, "jammed", 0.3);
    } else if (z.kind == "beacon") { // team mates in it get the step's "fx" kinds
      if (!pulse) continue;
      z.next = now + 0.25;
      json fx = s.value("fx", json("frenzy"));
      for (int i = 0; i < (int)M.seats.size(); i++)
        if (M.seats[i].team == z.team && live(i) && flat(where(i), z.at) <= z.r) {
          for (auto& f : fx.is_array() ? fx : json::array({fx})) give_fx(i, f.get<std::string>(), 0.6f);
          status_on(i, "boosted", 0.6);
        }
    } else if (z.kind == "mend") { // heal over time
      if (!live(z.target)) { z.spent = true; continue; }
      heal_seat(z.target, z.dmg * fdt, 0);
    } else if (z.kind == "intercept") { // a foe's seeker, drone or decoy that comes near is shot down
      if (!pulse) continue;
      z.next = now + 0.25;
      for (auto& o : t.zones)
        if (!o.spent && o.team != z.team && (o.kind == "seeker" || o.kind == "drone" || o.kind == "decoy") && flat(o.at, z.at) <= z.r)
          destroy(g, o), t.fired["intercept"]++, say("intercepted", o.kind);
    }
  }
  for (int i = 0; i < (int)t.st.size(); i++) // statuses that ran out: their end said
    for (auto it = t.st[i].begin(); it != t.st[i].end();)
      if (it->first[0] != '@' && it->second <= now) say(it->first + "_end", who(i)), it = t.st[i].erase(it);
      else ++it;
}

// a seat fell: its charges and ability weapon gone, its body left (a soul orb for a killer with the passive), a return mark used
static void on_death(Game& g, Tac& t, Match& M, int i, int killer) {
  t.left[i].clear(), t.regen[i].clear();
  unequip(g, i);
  t.bodies.push_back({M.seats[i].down_at, t.clock, i, killer, false});
  if (killer >= 0 && passive_of(t, killer).contains("orb_s")) t.fired["soul"]++, say("soul_orb", who(killer));
  Tac::Mark& m = t.marks[i];
  if (M.state == "round" && m.until > t.clock && (m.mode == "death" || m.mode == "earn")) {
    M.bring_back(g, i, m.mode == "death" ? m.at : M.seats[i].down_at);
    if (m.mode == "earn") t.st[i]["@owe"] = t.clock + m.earn;
    t.fired["back"]++, say("returned", who(i));
    m = {};
  }
}
static void on_kill(Game& g, Tac& t, Match& M, int j) {
  Tac::Held& h = t.weapon[j];
  if (!h.gun.empty() && h.refill > 0) { // the knives back on a kill
    if (M.seats[j].player && g.guns) g.guns->mag[h.gun] = h.refill;
    else if (auto c = mob_of(j); c && c->brain && c->brain->gun == h.gun) c->brain->mag = h.refill;
    say("weapon_refill", h.gun);
  }
  if (!h.gun.empty() && h.kill_slow > 0)
    for (auto& b : t.bodies)
      if (b.by == j && b.t >= t.clock - 0.01) {
        static const json none = json::object();
        place("field", j, none, b.at, glm::vec3(0, 0, 1), h.kill_slow, 4);
      }
  auto& s = t.st[j];
  if (s.count("@kill_plate") && s["@kill_until"] > t.clock) heal_seat(j, (float)s["@kill_plate"], (float)s["@kill_plate"]), s.erase("@kill_plate"), say("shielded", who(j));
  if (s.erase("@owe")) say("earned", who(j));
}
static void tick_seats(Game& g, Tac& t, Match& M, double dt) {
  const double now = t.clock;
  for (int i = 0; i < (int)M.seats.size() && i < (int)t.regen.size(); i++) {
    for (auto it = t.regen[i].begin(); it != t.regen[i].end();) { // "recharge": a charge back every so many seconds
      const json& d = t.w.defs.value(it->first, json::object());
      if (it->second > now) { ++it; continue; }
      int& n = t.left[i][it->first];
      n = std::min(d.value("max", 1), n + 1);
      if (M.seats[i].player) say("ability_ready", it->first);
      if (n < d.value("max", 1)) it->second = now + jn(d, "recharge", 40), ++it;
      else it = t.regen[i].erase(it);
    }
    Tac::Mark& m = t.marks[i];
    if (m.mode == "time" && now >= m.until) {
      if (live(i)) put(i, m.at), t.fired["back"]++, say("returned", who(i));
      m = {};
    } else if (!m.mode.empty() && now > m.until) m = {};
    if (auto o = t.st[i].find("@owe"); o != t.st[i].end() && o->second <= now) { // no kill in time: the borrowed life is gone
      t.st[i].erase(o);
      say("decayed", who(i));
      if (live(i)) hurt_seat(i, -1, 1e4f, where(i));
    }
    Tac::Held& h = t.weapon[i];
    if (!h.gun.empty()) {
      bool out = now > h.until;
      if (M.seats[i].player) out = out || !g.guns || g.guns->mag[h.gun] <= 0;
      else if (auto c = mob_of(i); c && c->brain) out = out || c->brain->gun != h.gun || (c->brain->mag <= 0 && c->brain->reserve <= 0);
      if (out) unequip(g, i);
    }
  }
  if (t.duel.a >= 0 && (now > t.duel.until || !live(t.duel.a) || !live(t.duel.b))) end_duel(g, true);
  for (int i = 0; i < (int)M.seats.size(); i++) // bots glide too (the same glide step): a falling body with the passive holds it
    if (auto c = mob_of(i); c && live(i) && !c->floor && c->v.y < -0.5f && passive_of(t, i).contains("glide")) {
      const bool fast = c->v.y < -jn(passive_of(t, i)["glide"], "fall", 1.5f) - 0.5f;
      if (Trav::glide(g, c->v, passive_of(t, i)["glide"], true, (float)dt, &c->dir) && fast) t.fired["bot glide"]++, say("glide", who(i));
    }
  const int me = me_of(M);
  if (me < 0 || !live(me)) return void(t.gliding = false);
  if (t.has(me, "phased")) g.arena->life.hp = std::max(g.arena->life.hp, t.player_hp0); // untouchable
  const json& pa = passive_of(t, me); // a passive glide (traverse's glide step): the jump held while falling
  const bool now_gliding = pa.contains("glide") && !g.player.on_floor && Trav::glide(g, g.player.velocity, pa["glide"], g.held("jump"), (float)dt);
  if (now_gliding && !t.gliding) t.fired["glide"]++, say("glide", "");
  t.gliding = now_gliding;
}

bool Tac::may_fire(const Game& g, const Mob* who, const std::string& gun) {
  if (!g.tac || !g.match || g.tac->phase != "match") return true;
  const Tac& t = *g.tac;
  const Match& M = *g.match;
  const int i = who ? M.seat_of(*who) : me_of(M);
  if (i < 0) return true;
  if (t.has(i, "detained") || t.has(i, "phased")) return false;
  if (!who && t.rope_on >= 0 && t.rope_on < (int)t.ropes.size() && t.ropes[t.rope_on].ladder) return false;
  if (who && t.climbing.count(who) && t.climbing.at(who).rope < (int)t.ropes.size() && t.ropes[t.climbing.at(who).rope].ladder) return false;
  return !t.has(i, "jammed") || (i < (int)t.weapon.size() && t.weapon[i].gun == gun) || gun == t.spec.value("knife", "");
}

bool Tac::blip(const Game& g, const Mob& c, std::string& kind) {
  if (!g.tac || !g.match || g.tac->phase != "match") return true;
  const Tac& t = *g.tac;
  const Match& M = *g.match;
  const int i = M.seat_of(c);
  if (i < 0) return true;
  if (M.seats[i].team == M.my) return kind = "ally", true;
  if (t.has(i, "phased")) return false;
  if (t.has(i, "revealed")) return true;
  for (auto& s : M.seats) // a team mate sees it now
    if (s.team == M.my)
      if (auto m = s.mob.lock(); m && m->brain)
        for (auto& x : m->brain->seen)
          if (x.now && !x.player && x.who.lock().get() == &c) return true;
  const int me = me_of(M); // the player sees it: in front, in the open, not through smoke
  if (me < 0 || !M.seats[me].alive) return false;
  const glm::vec3 eye = g.player.position + EYE_, to = c.p - g.player.position;
  const glm::vec3 look(-sinf(g.yaw), 0, -cosf(g.yaw));
  return glm::length(to) < 45 && glm::dot(normalized(glm::vec3(to.x, 0, to.z)), look) > 0.2f && g.arena->clear(eye, c.p + EYE_) && !smoked(t, eye, c.p);
}

// ---------- the base ----------
std::shared_ptr<Tac> Tac::make(const json& rec) {
  if (!rec.contains("tactical") || !rec["tactical"].is_object() || !rec.contains("match")) return nullptr;
  static bool once = (verbs(), true);
  (void)once;
  auto t = std::make_shared<Tac>();
  t->spec = rec["tactical"];
  t->talk = DEFAULT_CHAT;
  if (t->spec.contains("chat") && t->spec["chat"].is_object()) t->talk.merge_patch(t->spec["chat"]);
  t->pick = t->spec.value("pick", -1), t->map = std::max(0, t->spec.value("map", 0)), t->ability_keys = t->spec.value("ability_keys", tac_feature(t->spec, "abilities"));
  if (const json ab = t->spec.value("abilities", json::object()); ab.is_object())
    for (auto& [id, d] : ab.items()) t->no_agent["kit"].push_back(id);
  if (t->spec.contains("go") && t->spec["go"].contains("side")) t->side_want = t->spec["go"]["side"].get<int>();
  const json& cs = rec.value("combat", json::object());
  t->rng = GodotRng(cs.contains("seed") && cs["seed"].is_number() ? (uint64_t)cs["seed"].get<double>() : Trace::hooks ? Trace::seed : std::random_device{}()); // a check's seed, else a new draw each load
  json f = read_json(rank_file());
  t->rank_pts = f.is_object() ? f.value(rec.value("prompt", "tactical"), 0) : 0;
  if (!Trace::hooks) {
    const json saved = read_json(bag_file());
    if (saved.is_object()) t->bags = saved.value(rec.value("prompt", "tactical"), json::object());
  }
  if (t->spec.contains("go") && t->spec["go"].is_object()) { // the agent select's picks: straight into the match
    const json& go = t->spec["go"];
    t->phase = "match", t->pick = go.value("pick", 0);
    t->match_skill = go.value("skill", "");
    if (Trace::hooks) t->bags = go.value("bags", json::object());
    for (auto& a : go.value("agents", json::array())) t->agent_of.push_back(a.get<int>());
  } else if (t->pick >= 0) t->phase = "match"; // a fixed pick (a check): no menus
  return t;
}

void Tac::setup(Game& g) {
  g_cur = &g;
  clip_ready("crouch_idle"); // a crouched bot's pose (motion.cpp), read now and not in play
  g.match->brain = brain;
  const auto& m = active_map(*this);
  orbs.clear();
  for (auto& o : m.value("orbs", json::array())) orbs.push_back(v3(o));
  orb_up.assign(orbs.size(), 1);
  bar0 = g.level.solids.size(), bar_n = 0; // the barrier walls: boxes kept in the level's solids, sunk when down
  float bh = jn(spec, "barrier_h", 5);
  for (auto& b : m.value("barriers", json::array())) {
    glm::vec2 a(b["a"][0].get<float>(), b["a"][1].get<float>()), c(b["b"][0].get<float>(), b["b"][1].get<float>()), d = c - a;
    g.level.solids.push_back({glm::vec3((a.x + c.x) / 2, -1e4f, (a.y + c.y) / 2), glm::vec3(glm::length(d), bh, 0.4f), atan2f(-d.y, d.x)});
    bar_n++;
  }
  doors.clear(), ropes.clear(), pads.clear(), hush.clear(); // the map's doors, ropes and lines, pads, quiet drops
  { // the map's trim picture for its doors, read here at load (never on the render thread)
    const json bt = m.value("box_tex", g.rec.value("box_tex", json::object()));
    const std::string tp = bt.is_object() ? bt.value("trim", "") : "";
    trim = tp.empty() ? 0 : texture_file(res_path(tp));
  }
  for (auto& d : m.value("doors", json::array())) {
    Door k;
    k.at = v3(d["at"]), k.size = v3(d["size"]), k.front = v3(d.value("front", d["at"]));
    k.hp = k.left = jn(d, "hp", 40), k.c = hex_colour(d.value("c", "#6a4a2a"));
    if (d.contains("switch")) k.sw = v3(d["switch"]);
    k.pair = d.value("pair", -1), k.turn_s = jn(d, "turn_s", d.value("use", false) ? jn(d, "open_s", 0.8f) : 0), k.open = k.open0 = d.value("open", false);
    k.kind = d.value("kind", "") == "glass" ? 1 : d.value("kind", "") == "crate" ? 2 : 0;
    doors.push_back(k);
    door_solid(g, doors.back());
  }
  doors_shut(g);
  for (auto& r : m.value("ropes", json::array())) {
    Rope k;
    k.top = v3(r["top"]), k.zip = r.value("zip", false), k.ladder = r.value("ladder", false), k.speed = jn(r, "speed", k.zip ? 8 : 2.5f);
    if (k.zip) k.foot = v3(r["foot"]), k.at = {k.foot.x, k.foot.z}, k.a = k.foot, k.b = k.top, k.low = 0, k.high = glm::length(k.top - k.foot);
    else {
      k.at = {r["at"][0].get<float>(), r["at"][1].get<float>()}, k.low = jn(r, "low", 0), k.high = jn(r, "high", 2);
      k.foot = r.contains("foot") ? v3(r["foot"]) : glm::vec3(k.at.x, k.low, k.at.y);
      k.a = glm::vec3(k.at.x, k.low, k.at.y), k.b = glm::vec3(k.at.x, k.high, k.at.y);
    }
    ropes.push_back(k);
  }
  for (auto& p : m.value("pads", json::array())) pads.push_back({v3(p["from"]), v3(p["to"])});
  for (auto& q : m.value("quiet_drops", json::array())) hush.push_back(glm::vec4(v3(q["at"]), jn(q, "r", 2)));
  hush_used.assign(hush.size(), 0);
  fall_y = jn(m, "fall_y", -1e9f);
  thin.clear();
  if (spec.contains("pen"))
    for (auto& it : g.rec.value("items", json::array()))
      if (it.is_object() && it.contains("thin") && it.contains("p") && it.contains("s")) {
        const glm::vec3 c = v3(it["p"]), sz = v3(it["s"]) * 0.5f;
        thin.push_back({c - sz, c + sz, jn(spec["pen"].value("mat", json::object()), it["thin"].value("mat", std::string("wood")).c_str(), 0.5f)});
      }
  if (spec.contains("pen"))
    for (auto& d : m.value("doors", json::array()))
      if (d.contains("thin")) thin.push_back({v3(d["at"]) - v3(d["size"]) * 0.5f, v3(d["at"]) + v3(d["size"]) * 0.5f, jn(spec["pen"].value("mat", json::object()), d["thin"].value("mat", std::string("wood")).c_str(), 0.5f)});
  bars = false;
  json buys = spec.value("buy_s", json::array({30, 20}));
  g.match->spec["rounds"]["freeze"] = buys[0];
  if (phase == "queue") queue_wait = queue_roll(spec, rng), queue_t = 0;
  if (phase == "match") assign(g);
}

bool Game::tactical_hub() const {
  return tac && front < 0 && (tac->spec.value("hub", false) || tac->spec.value("title_was", "") == "EMBER COURT");
}

bool Game::tactical_back() {
  if (!tactical_hub()) return false;
  if (state == "title" && tac->hub_tab != "PLAY") {
    show_tactical_hub();
    return true;
  }
  if (state == "play" && tac->phase == "queue" && !pause_on) {
    tac->phase = "home";
    Ui::close(*this);
    show_tactical_hub();
    return true;
  }
  return false;
}

std::vector<std::string> Game::tactical_tabs() const {
  std::vector<std::string> tabs;
  for (const char* tab : {"FIND MATCH", "HOME", "AGENTS", "CAREER", "PROGRESSION", "COLLECTION", "STORE", "SETTINGS"})
    if (!tac || tac_feature(tac->spec, (to_lower(tab) + "_tab").c_str())) tabs.push_back(tab);
  return tabs;
}

std::vector<std::string> Game::tactical_menu_items() const {
  std::vector<std::string> items = tactical_tabs();
  if (tac->hub_tab == "AGENTS" || tac->hub_tab == "COLLECTION")
    items.insert(items.end(), {"PREVIOUS", "NEXT"});
  if (tac->hub_tab == "SETTINGS")
    items.insert(items.end(), {"VOL -", "VOL +", "LOOK -", "LOOK +", "INVERT Y"});
  return items;
}

void Game::tactical_menu_choose(const std::string& item) {
  if (menu_sel < tactical_tab_count()) {
    tac->hub_tab = item == "HOME" ? "PLAY" : item;
    tac->hub_browse = 0;
  } else if (item == "PREVIOUS" || item == "NEXT") {
    int count = (int)(tac->hub_tab == "AGENTS" ? agents(*tac).size() : arr(tac->spec, "buy").size());
    if (count) tac->hub_browse = (tac->hub_browse + count + (item == "NEXT" ? 1 : -1)) % count;
  } else {
    if (item == "INVERT Y") options["invert_y"] = !invert_y;
    else if (item == "VOL -" || item == "VOL +")
      options["volume"] = std::clamp(options.value("volume", 1.0f) + (item == "VOL +" ? 0.1f : -0.1f), 0.0f, 1.0f);
    else
      options["look"] = std::clamp(options.value("look", 1.0f) + (item == "LOOK +" ? 0.1f : -0.1f), 0.25f, 3.0f);
    apply_options();
    save_options();
  }
}

std::vector<std::string> Game::tactical_menu_info() const {
  if (tac->hub_tab == "PLAY") {
    const auto& maps = arr(tac->spec, "maps");
    const std::string selected = maps.size() == 1 ? maps.front().value("name", "") : "Random map";
    return {to_upper(selected), "FIRST TO " + std::to_string(tac->spec.value("first_to", 13)) + " ROUNDS"};
  }
  if (tac->hub_tab == "AGENTS") {
    const auto& roster = agents(*tac);
    if (roster.empty()) return {"AGENTS", "NO AGENTS AVAILABLE"};
    const auto& a = roster[tac->hub_browse];
    const auto& abilities = tac->spec["abilities"];
    auto name = [&](const std::string& id) {
      auto entry = abilities.find(id);
      return to_upper(entry == abilities.end() ? id : entry->value("name", id));
    };
    std::vector<std::string> lines{to_upper(a.value("name", "")), role_words(*tac, a.value("role", ""))};
    for (const auto& ability : arr(a, "kit")) lines.push_back(name(ability.get<std::string>()));
    lines.push_back("ULT: " + name(a.value("ult", "")));
    return lines;
  }
  if (tac->hub_tab == "CAREER") {
    std::vector<std::string> lines{"CAREER", to_upper(tac->rank_name()) + " / " + std::to_string(tac->rank_pts) + " RP"};
    lines.push_back(tac->last.empty() ? "NO MATCH RESULTS THIS SESSION" : "LAST MATCH: " + tac->last);
    return lines;
  }
  if (tac->hub_tab == "PROGRESSION") {
    std::vector<std::string> lines{"RANK PROGRESSION", to_upper(tac->rank_name()) + " / " + std::to_string(tac->rank_pts) + " RP"};
    const auto ranks = tac->spec.value("ranks", json::object());
    const auto& ladder = arr(ranks, "ladder");
    for (const auto& rank : ladder) {
      int target = rank.value("at", 0);
      if (target <= tac->rank_pts) continue;
      lines.push_back("NEXT: " + to_upper(rank.value("name", "")));
      lines.push_back(std::to_string(target - tac->rank_pts) + " RP TO PROMOTE");
      return lines;
    }
    lines.push_back("TOP RANK REACHED");
    return lines;
  }
  if (tac->hub_tab == "COLLECTION") {
    const auto& weapons = arr(tac->spec, "buy");
    if (weapons.empty()) return {"COLLECTION", "NO WEAPONS AVAILABLE"};
    const auto& weapon = weapons[tac->hub_browse];
    return {to_upper(weapon.value("name", "")), std::to_string(weapon.value("cost", 0)) + " CREDITS", "AVAILABLE IN THE BUY PHASE"};
  }
  if (tac->hub_tab == "STORE") return {"STORE", "NO COSMETIC OFFERS"};
  char look[32];
  std::snprintf(look, sizeof(look), "%.2f", options.value("look", 1.0f));
  return {"SETTINGS", "VOLUME " + std::to_string((int)roundf(options.value("volume", 1.0f) * 100)) + "%",
          std::string("MOUSE SPEED ") + look,
          invert_y ? "INVERT Y ON" : "INVERT Y OFF"};
}

// The menu screens before a match: the search, the agent select, the menu after a match or a cancel.
static void open_screen(Game& g, Tac& t) {
  UiPanel p;
  Match& M = *g.match;
  std::string rank = "RANK " + t.rank_name() + " (" + std::to_string(t.rank_pts) + ")";
  if (t.phase == "queue") {
    p.title = "SEARCHING FOR A MATCH";
    p.refresh = [&t, rank](Game&, UiPanel& p) {
      p.text = rank + "\n" + mmss(t.queue_t) + " ELAPSED\nFIRST TO " +
               std::to_string((int)t.spec.value("first_to", 13)) + " ROUNDS";
      p.items = {Ui::MenuItem{"CANCEL"}};
    };
    p.pick = [&t](Game& g, int) {
      t.phase = "home";
      Ui::close(g);
      if (g.tactical_hub()) g.show_tactical_hub();
    };
    p.bot = [&t](Game&, std::string& why) { return why = "wait for the search (" + mmss(t.queue_t) + ") to play a match, first to 13 rounds", -1; };
  } else if (t.phase == "home") {
    p.title = to_upper(t.spec.value("menu_title", g.rec["tactical"].value("title_was", g.rec.value("title", ""))));
    p.text = rank + (t.last.empty() ? "" : "\nLAST MATCH: " + t.last + " (" + (t.last_delta >= 0 ? "+" : "") + std::to_string(t.last_delta) + ")");
    p.items = {Ui::MenuItem{t.spec.value("stage_select", false) ? "PLAY" : "QUEUE FOR A MATCH"}};
    p.pick = [&t](Game& g, int) { t.queue(g); };
    p.bot = [](Game&, std::string& why) { return why = "queue for the next match", 0; };
  } else if (t.phase == "select" && (t.spec.value("stage_select", false) || !tac_feature(t.spec, "agent_select"))) {
    p.title = "SELECT A STAGE";
    p.cols = 4;
    if (Ui::art_rect(g, "stage_select", "@0", 640, 480).z > 0) p.art = "stage_select";
    p.refresh = [&t](Game&, UiPanel& p) {
      p.text = std::string("YOU PLAY: ") + (t.side_want == 'A' ? "ATTACKERS" : "DEFENDERS") + (t.select_t >= 0 ? "   STARTING" : "");
      p.items.clear();
      for (auto& m : arr(t.spec, "maps")) p.items.push_back(Ui::MenuItem{to_upper(m.value("cs_name", m.value("name", ""))), "", m.value("tile", "")});
      for (auto& it : p.items) it.on = t.select_t < 0;
    };
    p.pick = [&t](Game& g, int i) { if (t.select_t < 0) t.stage_pick(g, i); };
    p.bot = [&t](Game&, std::string& why) {
      if (t.select_t >= 0) return why = "wait for the stage to load", -1;
      const auto& maps = arr(t.spec, "maps");
      const int i = std::clamp(t.map, 0, std::max(0, (int)maps.size() - 1));
      why = "play the stage " + (maps.empty() ? std::string() : maps[i].value("cs_name", maps[i].value("name", "")));
      return i;
    };
  } else if (t.phase == "select") {
    p.title = "AGENT SELECT";
    p.cols = std::clamp((int)agents(t).size(), 1, 7);
    p.refresh = [&t, &M](Game& g, UiPanel& p) {
      std::string mine;
      for (int i = 0; i < (int)M.seats.size(); i++) {
        if (M.seats[i].team != M.my) continue;
        int a = i < (int)t.agent_of.size() ? t.agent_of[i] : -1;
        mine += std::string(mine.empty() ? "" : ", ") + (a < 0 ? std::string(M.seats[i].player ? "YOU: PICKING" : "WAITING") : (M.seats[i].player ? "YOU: " : "") + to_upper(agents(t)[a].value("name", "")));
      }
      p.text = "YOUR TEAM: " + mine + "\nTHEIR TEAM: HIDDEN" + (t.select_t >= 0 ? "   MATCH IN " + std::to_string((int)ceil(jn(t.spec, "select_s", 3) - t.select_t)) : "");
      p.items.clear();
      for (auto& a : agents(t)) p.items.push_back(Ui::MenuItem{to_upper(a.value("name", "")) + " - " + role_words(t, a.value("role", ""))});
      for (auto& it : p.items) it.on = t.select_t < 0;
    };
    p.pick = [&t](Game& g, int i) { if (t.select_t < 0) t.choose(g, i); };
    p.bot = [&t](Game&, std::string& why) {
      if (t.select_t >= 0) return why = "wait for the team's picks and the map", -1;
      std::string role = t.spec.value("bot_pick", "duelist");
      std::vector<int> preferred, eligible;
      for (int i = 0; i < (int)agents(t).size(); i++) {
        eligible.push_back(i);
        if (agents(t)[i].value("role", "") == role) preferred.push_back(i);
      }
      const int i = draw_agent(agents(t), preferred.empty() ? eligible : preferred, "auto/" + role, t.bags, t.rng);
      if (i >= 0) why = "pick " + agents(t)[i].value("name", "");
      return i;
    };
  }
  if (p.refresh) p.refresh(g, p);
  Ui::open(g, p);
}

void Tac::queue(Game& g) {
  Ui::close(g);
  phase = "queue", queue_t = 0, queue_wait = queue_roll(spec, rng);
  say("queued", "");
}

void Tac::found(Game& g) {
  Ui::close(g);
  phase = "select", select_t = -1, agent_of.clear();
  const auto& maps = arr(spec, "maps");
  std::vector<std::string> options;
  for (const auto& entry : maps) options.push_back(entry.value("level_file", entry.value("name", "")));
  const std::string chosen = draw_three_copy_bag(bags, "maps", options, rng);
  const auto found = std::find(options.begin(), options.end(), chosen);
  if (found != options.end()) map = (int)(found - options.begin());
  if (maps.size() > 1) keep_bags(*this, g);
  if (spec.value("side_random", false)) side_want = rng.randf() < 0.5f ? 'A' : 'D';
  say("match_found", "");
  if (!tac_feature(spec, "agent_select") && !spec.value("stage_select", false)) choose(g, 0), go(g);
}

void Tac::choose(Game& g, int a) {
  pick = agents(*this).empty() ? -1 : std::clamp(a, 0, (int)agents(*this).size() - 1);
  agent_of.clear();
  assign(g); // the allies fill the comp round the pick; the other team is drawn too (not shown)
  const auto& rank = rank_row();
  const std::string base = rank.value("skill", spec.value("skill", std::string("normal")));
  const auto choices = spec.value("ai_difficulty", json::object()).value(base, std::vector<std::string>{base});
  match_skill = draw_three_copy_bag(bags, "difficulty/" + base, choices, rng);
  keep_bags(*this, g);
  select_t = 0;
  say("picked", pick >= 0 ? agents(*this)[pick].value("id", "") : "");
}

void Tac::go(Game& g) { // the map loads behind the loading screen; the picks ride in the record
  json r = g.rec;
  if (pick >= 0 && pick < (int)agents(*this).size()) {
    const std::string player_model = agents(*this)[pick].value("model", "");
    if (!player_model.empty()) r["player"] = player_model;
    if (Json look = agents(*this)[pick].contains("preset") ? agent_look(agents(*this)[pick]) : Json(); look.is_object() && look.contains("actor")) { // C7: the player's seat wears its agent's own body
      const json l = json::parse(look.dump());
      r["player"] = l["actor"], r["player_tints"] = l.value("tints", json::object()), r["player_swap"] = l.value("swap", json::object());
    }
  }
  json ag = json::array();
  for (int a : agent_of) ag.push_back(a);
  r["tactical"]["go"] = {{"pick", pick}, {"agents", ag}, {"map", map}};
  if (spec.value("side_random", false)) r["tactical"]["go"]["side"] = side_want;
  r["tactical"]["go"]["skill"] = match_skill;
  if (Trace::hooks) r["tactical"]["go"]["bags"] = bags;
  r["tactical"]["map"] = r["tactical"].value("map_was", -1);
  Ui::close(g);
  phase = "loading";
  g._want = r;
}

// ---------- map features each step: switches, turning doors, teleporters, landings (quiet drops), the chasm, the
// auto-player's shortcut ----------
static void map_features(Game& g, Tac& t, Match& M, int me, float dt) {
  const size_t n = M.seats.size();
  if (t.fall_top.size() != n) t.fall_top.assign(n, 0), t.last_y.assign(n, -1e9f), t.fall_v.assign(n, 0), t.pad_t.assign(n, 0);
  auto blocked = [&](int i) { // a body stands where the turning door's open leaf will shut: the turn stalls (never shuts on anyone)
    for (int k : {i, t.doors[i].pair})
      if (k >= 0 && k < (int)t.doors.size() && t.doors[k].open && t.doors[k].left > 0)
        for (int j = 0; j < (int)n; j++)
          if (live(j) && near_door(t.doors[k], where(j) + glm::vec3(0, 1, 0), 0.2f)) return true;
    return false;
  };
  for (int i = 0; i < (int)t.doors.size(); i++) // a turning door flips when its turn is done
    if (t.doors[i].turn_at > 0 && blocked(i)) t.doors[i].turn_at += dt, t.stalls++;
    else if (t.doors[i].turn_at > 0 && t.clock >= t.doors[i].turn_at) t.doors[i].turn_at = 0, door_flip(g, t, i);
  if (M.state != "round") return;
  if (me >= 0 && M.seats[me].alive) { // the player's use key at a switch; the auto-player presses one it passes whose door is shut
    if (switch_edge(g.held("use"), t.sw_was) || g.ai) // pieces.h: the one switch press
      for (int i = 0; i < (int)t.doors.size(); i++)
        if (const auto& d = t.doors[i]; d.sw.x < 1e8f && flat(g.player.position, d.sw) < 1.5f && (!g.ai || (!d.open && d.left > 0 && d.turn_at <= 0))) { t.use_switch(g, i); break; }
  }
  for (int i = 0; i < (int)n; i++) {
    if (!live(i)) { t.last_y[i] = -1e9f; continue; }
    glm::vec3 p = where(i);
    if (p.y < t.fall_y) { // fell off the map: dead at once, nobody's kill
      t.falls++, say("fell_off", who(i));
      if (i < (int)t.st.size()) t.st[i].erase("phased");
      const bool ff = M.spec.value("friendly_fire", false);
      M.spec["friendly_fire"] = true, hurt_seat(i, i, 1e6f, p), M.spec["friendly_fire"] = ff;
      continue;
    }
    for (auto& pd : t.pads) // a teleporter: on its pad, out at its end, heard at both
      if (t.clock >= t.pad_t[i] && flat(p, pd.from) < 1.0f && std::abs(p.y - pd.from.y) < 1.5f) {
        put(i, pd.to), t.pad_t[i] = t.clock + 1.5, t.teleports++, t.teleports_me += M.seats[i].player, t.last_y[i] = -1e9f;
        say("map_teleport", who(i)), make_noise(g, pd.from, i, 50), make_noise(g, pd.to, i, 50);
        p = where(i);
        break;
      }
    const bool riding = (M.seats[i].player && t.rope_on >= 0) || (mob_of(i) && t.climbing.count(mob_of(i).get()));
    float& top = t.fall_top[i], &last = t.last_y[i], &fv = t.fall_v[i];
    if (riding || last < -1e8f) top = last = p.y, fv = 0;
    else if (p.y < last - 0.001f) fv = std::max(fv, (last - p.y) / std::max(1e-4f, dt)), last = p.y; // falling (or walking down)
    else { // standing or rising: a fall just ended?
      if (top - last > 1.5f && fv > 6) {
        int hushed = -1;
        for (int k = 0; k < (int)t.hush.size() && hushed < 0; k++)
          if (flat(p, glm::vec3(t.hush[k])) < t.hush[k].w && std::abs(p.y - t.hush[k].y) < 1.0f) hushed = k; // the mark is where you land
        if (hushed >= 0) t.quiet++, t.hush_used.resize(t.hush.size()), t.hush_used[hushed]++, say("silent_drop", who(i));
        else t.loud++, say("landed_loud", who(i)), make_noise(g, p, i, 25);
      }
      top = last = p.y, fv = 0;
    }
  }
  for (auto& z : t.zones) // an ability on the move (a drone, a seeker, a decoy) goes through a teleporter too, out past its end
    if (!z.spent && z.speed > 0 && z.kind != "wall")
      for (auto& pd : t.pads)
        if (flat(z.at, pd.from) < 1.0f && std::abs(z.at.y - pd.from.y) < 1.5f) {
          const glm::vec3 d = pd.to + normalized(glm::vec3(z.dir.x, 0, z.dir.z)) * 1.2f - z.at;
          z.at += d, z.b += d, t.fired["ability teleported"]++;
          say("map_teleport", z.kind), make_noise(g, pd.from, z.seat, 50), make_noise(g, pd.to, z.seat, 50);
          break;
        }
  { // the pads are edges of the path finder's graph (paths.h Nav::links), costed by their travel time at walking speed
    std::vector<Nav::Link> links;
    const float cost = jn(t.spec, "pad_s", 0.5f) * jn(g.rec.value("mover", json::object()), "speed", 4.4f);
    for (auto& pd : t.pads) links.push_back({pd.from, pd.to, cost});
    g.arena->mobs.nav.set_links(std::move(links));
  }
  t.ai_link = glm::vec3(FAR_);
  if (g.ai && me >= 0 && M.seats[me].alive && t.rope_on < 0 && (!t.pads.empty() || !t.ropes.empty())) {
    glm::vec3 goal = M.aim(g); // asked with ai_link FAR_: the errand itself
    t.ai_link = shortcut(t, g.player.position, goal, nullptr, nullptr, !g.nav_bot()); // walking by nav: its route takes the pads itself
    if (t.ai_link.x < FAR_ * 0.5f) t.doing = "take the shortcut toward the errand";
  }
}

void Tac::tick(Game& g, float dt) {
  if (!g.match || !g.arena) return;
  g_cur = &g;
  Match& M = *g.match;
  clock += dt;
  if (phase != "match") { // the menus: one screen open at a time
    if (phase == "loading") return;
    if (phase == "queue" && (queue_t += dt) >= queue_wait) found(g);
    if (phase == "select" && !spec.value("stage_select", false) && tac_feature(spec, "agent_select")) { // the preview shows the highlighted agent (its body built now, a menu moment)
      const int a = select_t >= 0 ? pick : g.ui && !g.ui->panels.empty() ? g.ui->panels.back().sel : -1;
      if (a >= 0 && a < (int)agents(*this).size() && a != look) look = a, dress(g, a);
    }
    if (phase == "select" && select_t >= 0 && (select_t += dt) >= jn(spec, "select_s", 3)) return look = -1, go(g);
    if (!g.ui || g.ui->panels.empty()) open_screen(g, *this);
    return;
  }
  if (agent_of.size() != M.seats.size() || money.size() != M.seats.size()) assign(g);
  if (M.state == "over") return finish(g);
  const json& cash = spec.value("money", json::object()), &up = spec.value("ult", json::object());
  int att = attack_team(M), me = me_of(M);
  // kills and deaths: credits and ultimate points; a fallen seat loses its shield, its gun, its charges
  std::vector<int> killed, fell;
  for (int i = 0; i < (int)M.seats.size(); i++) {
    if (M.seats[i].kills > kills_seen[i]) killed.push_back(i);
    if (M.seats[i].deaths > deaths_seen[i]) fell.push_back(i);
  }
  for (int i = 0; i < (int)M.seats.size(); i++) {
    int dk = M.seats[i].kills - kills_seen[i], dd = M.seats[i].deaths - deaths_seen[i];
    kills_seen[i] = M.seats[i].kills, deaths_seen[i] = M.seats[i].deaths;
    double per = jn(cash, "kill", 200);
    if (cash.contains("win_by") && g.guns) {
      std::string gun = M.seats[i].player && g.guns->cur() ? g.guns->cur()->id : "";
      if (auto c = M.seats[i].mob.lock(); c && c->brain) gun = c->brain->gun;
      if (auto k = g.guns->kinds.find(gun); k != g.guns->kinds.end() && k->second.kill >= 0) per = k->second.kill;
    }
    if (dk > 0) money[i] = std::min((double)jn(cash, "cap", 9000), money[i] + dk * per), ult[i] += dk * jn(up, "kill", 1);
    if (i < (int)tk_seen.size() && M.seats[i].team_kills > tk_seen[i]) money[i] = std::max(0.0, money[i] + (M.seats[i].team_kills - tk_seen[i]) * jn(cash, "team_kill", 0)), tk_seen[i] = M.seats[i].team_kills;
    if (dd > 0) {
      if (spec.contains("drops") && g.guns) { // weapon-drop-pickup: its gun falls where it fell
        std::string gun = gun_of[i];
        if (M.seats[i].player)
          for (auto& c : g.guns->carry) if (weapon_slot(*this, c) == "primary") { gun = c; break; }
        drop_gun(g, i, gun, M.seats[i].down_at);
      }
      ult[i] += dd * jn(up, "death", 0), shield[i] = 0, gun_of[i].clear();
      if (i < (int)armour.size()) {
        if (kit[i]) kits_down.push_back(M.seats[i].down_at);
        armour[i] = 0, helmet[i] = 0, kit[i] = 0;
      }
      if (i < (int)low_said.size()) low_said[i] = 0;
      if (M.seats[i].player) reset_loadout(g);
    }
  }
  for (int i : fell) {
    int by = -1;
    for (int j : killed) if (M.seats[j].team != M.seats[i].team) { by = j; break; }
    on_death(g, *this, M, i, by);
  }
  for (int j : killed) on_kill(g, *this, M, j);
  if (M.state != "end") skip_free = false;
  else if (const double sk = M.num("rounds", "skip_s", 0); sk > 0 && !g.ai && g.keys) {
    const bool down = std::any_of(g.keys + 4, g.keys + 232, [](uint8_t k) { return k != 0; });
    if (!down) skip_free = true;
    else if (skip_free && M.t >= sk && M.t < M.num("rounds", "between", 4)) M.t = M.num("rounds", "between", 4), say("round_end_skipped", "");
  }
  if (M.state == "end" && round_seen == M.round && paid_round != M.round) { // a round just ended (once): pay, shields kept, the half-time swap
    paid_round = M.round;
    int def = 1 - att;
    bool defused = M.planted >= 0 && M.won_by == def && M.fuse > 0;
    json ls = cash.value("loss", json::array({1900}));
    if (!ls.is_array()) ls = json::array({ls});
    const bool cs = cash.contains("win_by");
    for (int t = 0; t < 2; t++)
      loss[t] = !cs ? (t == M.won_by ? 0 : loss[t] + 1) : t == M.won_by ? std::max(0, loss[t] - cash.value("streak_down", 1)) : std::min((int)ls.size(), loss[t] + 1);
    for (int i = 0; i < (int)M.seats.size(); i++) {
      int tm = M.seats[i].team;
      double pay = tm == M.won_by ? (cs ? jn(cash["win_by"], M.why.c_str(), jn(cash, "win", 3000)) : jn(cash, "win", 3000)) : ls[std::clamp(loss[tm] - 1, 0, (int)ls.size() - 1)].get<double>();
      if (cs && tm != M.won_by && tm == att && M.why == "time" && M.seats[i].alive) pay = 0;
      double bonus = !cs ? (M.planted >= 0 && tm == att ? jn(cash, "plant", 300) : 0)
                         : (i == M.planter ? jn(cash, "plant", 300) : 0) + (i == M.defuser ? jn(cash, "defuse", 300) : 0) + (M.planted >= 0 && tm == att && tm != M.won_by ? jn(cash, "plant_team", 0) : 0);
      money[i] = std::min((double)jn(cash, "cap", 9000), money[i] + pay + bonus);
      if (defused && tm == def && M.seats[i].alive && flat(where(i), M.points[M.planted].at) <= M.points[M.planted].radius + 1) ult[i] += jn(up, "defuse", 1);
      if (M.seats[i].alive) { // what a survivor carries over: its shield (health above full)
        double extra = M.seats[i].player ? g.arena->life.hp - g.arena->life.max_hp : 0;
        if (auto c = M.seats[i].mob.lock(); c && c->brain) extra = c->hp - c->brain->max_hp;
        shield[i] = std::clamp(extra, 0.0, shield[i]);
      }
    }
    const int half = spec.value("half", 12);
    if (spec.contains("mvp")) round_summary(g);
    const json ot = spec.value("overtime", json::object());
    const int after = ot.value("after", 12), set_n = std::max(1, ot.value("set_rounds", 6)), side_n = ot.value("side_rounds", 3);
    if (M.round == half && !swapped && M.teams.size() >= 2) swapped = 1, side_swap(g, true);
    else if (!ot.empty() && M.teams.size() >= 2 && M.round >= 2 * after && std::min(M.teams[0].rounds, M.teams[1].rounds) >= after) {
      const int k = M.round - 2 * after;
      int sets = std::max(0, k - 1) / set_n;
      if (k > 0 && k % set_n == 0 && std::max(M.teams[0].rounds, M.teams[1].rounds) < after + sets * side_n + ot.value("need", 4)) sets++;
      const int most = std::max(M.teams[0].rounds, M.teams[1].rounds), cap = ot.value("max_sets", 0);
      sudden = cap > 0 && sets >= cap;
      M.spec["rounds"]["win"] = sudden ? most + (M.teams[0].rounds == M.teams[1].rounds ? 1 : 0) : after + sets * side_n + ot.value("need", 4);      M.spec["rounds"]["lead"] = 1;
      if (k % set_n == side_n) side_swap(g, false);
      else if (k % set_n == 0) {
        for (auto& m : money) m = jn(ot, "money", 10000);
        for (auto& gn : gun_of) gn.clear();
        for (auto& l : left) l.clear();
        std::fill(armour.begin(), armour.end(), 0), std::fill(helmet.begin(), helmet.end(), 0), std::fill(kit.begin(), kit.end(), 0);
        if (me >= 0) reset_loadout(g);
        M.said = "OVERTIME", M.banner = 3, say("overtime", std::to_string(k / set_n + 1));
      }
    }
    else if (swapped && M.round >= 2 * half && M.teams.size() >= 2) side_swap(g, false); // overtime: the sides swap every round
    else M.spec["rounds"]["freeze"] = spec.value("buy_s", json::array({30, 20})).back();
  }
  if (M.state == "round" && M.round != round_seen) { // a new round: free charges, orbs back, clouds gone, the walls up
    for (auto& z : zones) if (z.kind == "wall" && z.solid >= 0) wall_solid(g, z, false), free_solids.push_back(z.solid); // the walls down
    end_duel(g, false);
    for (int i = 0; i < (int)weapon.size(); i++) unequip(g, i);
    st.assign(M.seats.size(), {}), regen.assign(M.seats.size(), {}), marks.assign(M.seats.size(), {}), bodies.clear(), player_near = gliding = false;
    round_seen = M.round, zones.clear(), visuals.clear(), blind_until.clear(), player_blind = 0, cool.assign(M.seats.size(), {});
    if (M.round <= 1) sudden = false;
    if (const json tags = spec.value("side_tags", json()); tags.is_array() && tags.size() == 2 && M.teams.size() == 2) {
      const json cols = spec.value("side_colours", json::array());
      for (int t = 0; t < 2; t++) {
        const int k = t == attack_team(M) ? 0 : 1;
        M.teams[t].name = tags[k].get<std::string>();
        if (cols.is_array() && k < (int)cols.size()) M.teams[t].colour = glm::vec4(hex_colour(cols[k].get<std::string>()), 1);
      }
    }
    for (int i = 0; i < (int)M.seats.size(); i++)
      for (auto& id : agent_at(*this, i).value("kit", json::array()))
        if (json d = w.defs.value(id.get<std::string>(), json::object()); d.contains("free"))
          left[i][id.get<std::string>()] = std::min(d.value("max", 1), left[i][id.get<std::string>()] + d["free"].get<int>());
    std::fill(orb_up.begin(), orb_up.end(), 1);
    doors_shut(g), climbing.clear(), rope_on = -1; // every door back, nobody on a rope
    if (g.guns && spec.contains("drops")) std::erase_if(g.guns->pickups, [](const Guns::Pickup& p) { return !p.gun.empty(); }); // the floor guns go
    std::fill(said_t.begin(), said_t.end(), -1e9), std::fill(paid.begin(), paid.end(), 0), std::fill(low_said.begin(), low_said.end(), 0);
    called.clear(), replies.clear(), asker = -1;
    for (auto& tm : M.teams) { // match point: a round from the win
      int other = 0;
      for (auto& o : M.teams) if (&o != &tm) other = std::max(other, o.rounds);
      if (tm.rounds + 1 >= M.num("rounds", "win", 13) && tm.rounds + 1 - other >= M.num("rounds", "lead", 1)) say("match_point", tm.name);
    }
    kills_round0 = kills_seen;
    for (int i = 0; i < (int)M.seats.size() && i < (int)round_kills.size(); i++) round_kills[i] = M.seats[i].kills, round_dealt[i] = (int)M.seats[i].dealt;
    round_t0 = M.clock, round_reason.clear(), round_callout.clear(), round_mvp = -1, nade_sel.clear(), kits_down.clear();
    for (int tm = 0; tm < 2; tm++) {
      float sum = 0, k = 0;
      for (int i = 0; i < (int)M.seats.size() && i < (int)money.size(); i++) if (M.seats[i].team == tm) sum += (float)money[i], k++;
      cash0[tm] = k > 0 ? sum / k : 0;
    }
    if (spec.contains("side_carry") && M.round == 1 && me >= 0) reset_loadout(g);
    if (me >= 0) {
      if (shield[me] > 0) g.arena->life.hp = g.arena->life.max_hp + (int)shield[me];
      buy_plan.clear();
      if (g.ai) bot_buy(g, me);
    }
    planted_seen = -1;
  }
  // the ace: one seat took the whole other team this round
  for (int i = 0; i < (int)M.seats.size() && M.state != "lobby"; i++) {
    int foes = 0;
    for (auto& s : M.seats) foes += s.team != M.seats[i].team;
    if (i < (int)kills_round0.size() && foes > 0 && kills_seen[i] - kills_round0[i] == foes) kills_round0[i] = -1000, say("ace", M.seats[i].name);
  }
  // a plant: the planters in the site get the ultimate point
  if (M.planted >= 0 && planted_seen < 0) {
    planted_seen = M.planted;
    for (int i = 0; i < (int)M.seats.size(); i++)
      if (M.seats[i].team == att && M.seats[i].alive && flat(where(i), M.points[M.planted].at) <= M.points[M.planted].radius + 1) ult[i] += jn(up, "plant", 1);
  }
  if (spec.contains("gear") && M.state == "round") {
    const int def = 1 - att;
    M.defuse_mul = 1;
    if (M.planted >= 0 && M.planted < (int)M.points.size())
      for (int i = 0; i < (int)M.seats.size() && i < (int)kit.size(); i++)
        if (kit[i] && M.seats[i].team == def && M.seats[i].alive && flat(where(i), M.points[M.planted].at) <= M.points[M.planted].radius + 1) M.defuse_mul = (float)M.num("objective", "kit_mul", 1);
    for (size_t k = 0; k < kits_down.size(); k++)
      for (int i = 0; i < (int)M.seats.size() && i < (int)kit.size(); i++)
        if (M.seats[i].team == def && M.seats[i].alive && !kit[i] && flat(where(i), kits_down[k]) < 1.4f) {
          kit[i] = 1, kits_down.erase(kits_down.begin() + k--), say("kit_taken", who(i));
          break;
        }
  }
  if (!ability_keys && me >= 0 && !g.ai && g.keys && M.state == "round" && M.seats[me].alive) {
    static const char* ORD[3][2] = {{"order_go", "go"}, {"order_hold", "hold"}, {"order_save", "save"}};
    for (int k = 0; k < 3; k++) {
      const bool now = g.held(ORD[k][0]);
      if (now && !order_was[k]) give_order(g, ORD[k][1], -1, g.player.position);
      order_was[k] = now;
    }
    if (g.press("gun_slot", 3) && !nade_was) {
      std::vector<std::string> mine;
      for (auto& [id, n] : left[me]) if (n > 0) mine.push_back(id);
      auto at = std::find(mine.begin(), mine.end(), nade_sel);
      nade_sel = mine.empty() ? "" : at == mine.end() || at + 1 == mine.end() ? mine[0] : *(at + 1);
      if (!nade_sel.empty()) say("grenade_ready", nade_sel);
    }
    nade_was = g.press("gun_slot", 3);
    const bool soft = g.xh && g.xh->mouse_ads;
    if (!nade_sel.empty() && g.guns) {
      const json st = w.defs.value(nade_sel, json::object()).value("do", json::array());
      if (st.is_array() && !st.empty() && st[0].contains("throw") && (int)(clock * 60) % 4 == 0) {
        const glm::vec3 f(-sinf(g.yaw), 0, -cosf(g.yaw)), from = g.player.position + glm::vec3(0, 1.5f, 0) + f * 0.3f;
        g_soft = soft;
        arc = fly_nade(g, from, throw_v(g, me, st[0]["throw"], from, f, from), st[0]["throw"], 1.6f).pts;
        g_soft = false;
      }
      if (g.guns->trigger || (soft && !nade_was_soft)) {
        g_soft = soft && !g.guns->trigger;
        cast(g, me, nade_sel);
        g_soft = false;
        nade_sel.clear(), arc.clear();
      }
    } else arc.clear();
    nade_was_soft = soft;
  }
  // the barriers stand through the buy phase
  bool want_bars = buy_phase(g);
  if (want_bars) { // the announcer's count before the walls drop
    int left_s = (int)ceil(M.num("rounds", "freeze", 20) - M.t);
    if (left_s <= 3 && left_s >= 1 && left_s != count_down) count_down = left_s, say("barrier_countdown", std::to_string(left_s));
  } else count_down = 0;
  if (want_bars != bars) {
    if (!want_bars) say("barriers_down", std::to_string(M.round)); // the round-start jingle
    bars = want_bars;
    float bh = jn(spec, "barrier_h", 5);
    for (size_t k = bar0; k < bar0 + bar_n && k < g.level.solids.size(); k++) g.level.solids[k].centre.y = bars ? bh * 0.5f : -1e4f;
  }
  // ultimate orbs: the first living seat to reach one
  for (size_t o = 0; o < orbs.size(); o++) {
    if (!orb_up[o] || M.state != "round" || M.frozen()) continue;
    for (int i = 0; i < (int)M.seats.size(); i++)
      if (M.seats[i].alive && flat(where(i), orbs[o]) < 1.3f) {
        orb_up[o] = 0, ult[i] += jn(up, "orb", 1);
        if (M.seats[i].player) say("orb", ""), g.sfx("pickup_coin");
        break;
      }
  }
  if (!can_buy(g, me) && g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY") Ui::close(g); // the buy phase is over
  over_t -= dt;
  std::erase_if(visuals, [&](const CastVisual& visual) { return visual.end <= clock; });
  // what abilities left in the world (smoke, fields, traps, fire, walls, turrets, drones, seekers...), statuses, charges back
  if (M.state == "round") tick_zones(g, *this, M, dt), tick_seats(g, *this, M, dt);
  else std::erase_if(zones, [&](const Zone& z) { return z.until <= clock || z.spent; });
  // doors: tracers that end on a shut one (any shooter's), and the player's hit key beside one
  if (g.guns) {
    std::vector<glm::vec3> now;
    for (auto& l : g.guns->lines) {
      now.push_back(l.b);
      if (std::find(lines_seen.begin(), lines_seen.end(), l.b) == lines_seen.end())
        for (int i = 0; i < (int)doors.size(); i++) if (doors[i].left > 0 && near_door(doors[i], l.b, 0.35f)) hit_door(g, i, 10);
    }
    lines_seen = now;
  }
  bool hit = g.held("hit");
  if (hit && !hit_was && me >= 0)
    for (int i = 0; i < (int)doors.size(); i++) if (doors[i].left > 0 && near_door(doors[i], g.player.position + glm::vec3(0, 1, 0), 1.2f)) hit_door(g, i, 10);
  hit_was = hit;
  // ropes: hold the use key at the foot (or the top) to go up (or down); let go and you hang; jump drops you off
  if (me >= 0 && M.seats[me].alive && !ropes.empty() && M.state == "round") {
    glm::vec3& p = g.player.position;
    bool use = g.held("use");
    if (g.ai && rope_on < 0 && !ropes[0].zip && !(M.seats[me].team == attack_team(M)) && M.planted < 0) // the auto-player on defence takes the rope it walks by
      use = flat(p, ropes[0].foot) < 1.0f && p.y < ropes[0].low + 0.5f;
    if (g.ai && rope_on < 0 && ai_link.x < FAR_ * 0.5f && glm::length(p - ai_link) < 1.3f) use = true; // its shortcut: a line's end
    if (g.ai && rope_on >= 0) use = true;
    const bool fwd = !g.ai && g.keys && !g.typing && (g.keys[SDL_SCANCODE_W] || g.keys[SDL_SCANCODE_UP]);
    if (fwd && rope_on < 0)
      for (int i = 0; i < (int)ropes.size() && rope_on < 0; i++)
        if (ropes[i].ladder && flat(p, ropes[i].foot) < 0.8f && std::abs(p.y - ropes[i].foot.y) < 0.6f) rope_on = i, rope_dir = 1, rope_y = std::max(ropes[i].low, p.y);
    if (rope_on >= 0 && ropes[rope_on].ladder) use = use || fwd;
    if (rope_on < 0 && use && (!use_was || g.ai))
      for (int i = 0; i < (int)ropes.size() && rope_on < 0; i++) {
        const Rope& r = ropes[i];
        if (flat(p, r.foot) < 1.2f && std::abs(p.y - r.foot.y) < 0.6f) rope_on = i, rope_dir = 1, rope_y = r.zip ? r.low : std::max(r.low, p.y);
        else if (flat(p, r.top) < 1.6f && std::abs(p.y - r.top.y) < 0.5f) rope_on = i, rope_dir = -1, rope_y = r.high - 0.05f;
      }
    if (rope_on >= 0) {
      const Rope& r = ropes[rope_on];
      bool done = false;
      if (use) rope_y = climb(r, rope_y, rope_dir, dt, done);
      p = rope_pos(r, rope_y);
      if (r.ladder && use && clock - ladder_t > 0.4) ladder_t = clock, say("ladder_climb", "YOU"), make_noise(g, p, me, 30);
      // on a line the ride's speed is the shooter's movement (guns' movement spread); a rope hangs still
      g.player.velocity = r.zip && use ? glm::normalize(r.b - r.a) * (r.speed * rope_dir) * glm::vec3(1, 0, 1) : glm::vec3(0);
      if (g.ai) doing = r.zip ? "ride the zip line" : rope_dir > 0 ? "climb the rope to the overlook" : "climb down the rope";
      if (done) p = (rope_dir > 0 ? r.top : r.foot) + glm::vec3(0, 0.05f, 0), g.player.velocity = glm::vec3(0), climbs++, say(r.zip ? "zip_line" : "rope", rope_dir > 0 ? "up" : "down"), rope_on = -1;
      else if (g.held("jump") && !g.ai) rope_on = -1; // let go
    }
    use_was = use;
  }
  if (nudge_n > 0 && --nudge_n == 0) g.pitch -= glm::radians(1.5f);
  map_features(g, *this, M, me, dt);
  team_talk(g, *this, M); // team-command-chat: answers due; bot-callouts
  if (g.guns && spec.contains("drops")) { // weapon-drop-pickup: bots take a better gun they walk over
    g.guns->pick_by_key = true;
    for (int i = 0; i < (int)M.seats.size() && M.state == "round"; i++) {
      if (M.seats[i].player || !M.seats[i].alive) continue;
      const glm::vec3 p = where(i);
      for (size_t k = 0; k < g.guns->pickups.size(); k++)
        if (const auto& f = g.guns->pickups[k]; !f.gun.empty() && flat(f.at, p) < 1.4f && gun_cost(*this, f.gun) > gun_cost(*this, gun_of[i])) { take_gun(g, i, k); break; }
    }
  }
  // the player: Q E C for the kit, X the ultimate, B the buy menu; the auto-player by the same rules as the bots
  if (me < 0 || me >= (int)agent_of.size() || (agent_of[me] < 0 && !agents(*this).empty())) return;
  const json& a = agent_at(*this, me);
  for (auto& id : a.value("kit", json::array())) // a cooled-down ability is ready again
    if (double r = cool[me][id.get<std::string>()]; r > clock - dt && r <= clock) say("ability_ready", id.get<std::string>());
  if (a.contains("ult") && tac_feature(spec, "ultimate")) {
    const bool full = ult[me] >= w.defs.value(a["ult"].get<std::string>(), json::object()).value("ult", 7);
    if (full && !ult_full) say("ult_ready", a["ult"].get<std::string>());
    ult_full = full;
  }
  if (g.guns && spec.contains("drops") && M.state == "round" && M.seats[me].alive) { // G drops the gun in hand; the use key (F) takes one off the floor
    const bool drop = !g.ai && g.held("drop_gun"), take = !g.ai && g.held("charge");
    if (drop && !drop_was && g.guns->cur() && g.guns->cur()->id != spec.value("knife", "")) {
      const std::string gun = g.guns->cur()->id;
      auto& carry = g.guns->carry;
      carry.erase(std::remove(carry.begin(), carry.end(), gun), carry.end());
      drop_gun(g, me, gun, g.player.position + glm::vec3(-sinf(g.yaw), 0, -cosf(g.yaw)) * 0.8f);
      g.guns->sel = -1, g.guns->pick(0);
    }
    int near = -1;
    for (size_t k = 0; k < g.guns->pickups.size(); k++)
      if (!g.guns->pickups[k].gun.empty() && flat(g.guns->pickups[k].at, g.player.position) < 1.6f) near = (int)k;
    std::string mine;
    for (auto& c : g.guns->carry) if (weapon_slot(*this, c) == "primary") mine = c;
    if (near >= 0 && ((take && !take_was) || (g.ai && gun_cost(*this, g.guns->pickups[near].gun) > gun_cost(*this, mine)))) take_gun(g, me, near);
    drop_was = drop, take_was = take;
  }
  if (g.ai && M.state == "round" && M.seats[me].alive) { // the auto-player answers the foes' abilities as the bots do
    float yaw = g.yaw;
    if (turn_from_flashes(g, *this, me, g.player.position, yaw, true)) g.yaw = yaw, doing = "turn from a flash";
    else if (escape(g).x < FAR_ * 0.5f) doing = "out of a foe's zone";
    else if (!foe_near(g, me, 16) && shoot_devices(g, *this, me, g.player.position, yaw, dt, 25)) g.yaw = yaw + (float)PI, doing = "shoot a foe device";
  }
  for (int i = 0; i < (int)M.seats.size(); i++) // the other team's caller: its first living bot gives its orders (ai_team)
    if (M.seats[i].team != M.my && !M.seats[i].player && M.seats[i].alive) { ai_team(g, *this, M, i); break; }
  if (g.ai) return ai_team(g, *this, M, me), think_casts(g, *this, me);
  const bool chat_key = g.held("team_chat");
  if (chat_key && !chat_was && spec.contains("chat") && M.state == "round" && !(g.ui && !g.ui->panels.empty())) { // V: the order list
    UiPanel p;
    p.title = "TEAM CHAT";
    p.cols = 1;
    std::vector<std::pair<std::string, int>> cmds;
    for (const char* c : ORDER_LIST) {
      if (std::string(c) == "go") for (int i = 0; i < (int)M.points.size(); i++) cmds.push_back({c, i});
      else cmds.push_back({c, -1});
    }
    for (auto& [c, site] : cmds)
      p.items.push_back(Ui::MenuItem{to_upper(fill_in(talk["orders"].value(c, json::object()).value("say", c), "site", site >= 0 ? M.points[site].name : (M.points.empty() ? "" : M.points[std::max(0, nearest_site(M, g.player.position))].name)))});
    p.pick = [this, cmds](Game& g, int i) {
      if (i >= 0 && i < (int)cmds.size()) give_order(g, cmds[i].first, cmds[i].second, g.player.position);
      Ui::close(g);
    };
    p.bot = [](Game&, std::string& why) { return why = "order the team", 0; };
    Ui::open(g, p);
  }
  chat_was = chat_key;
  const char* acts[5] = {"ability_1", "ability_2", "signature", "ult", "buy"};
  bool at_rope = rope_on >= 0;
  for (auto& r : ropes) at_rope = at_rope || flat(g.player.position, r.foot) < 1.2f || flat(g.player.position, r.top) < 1.6f;
  for (auto& d : doors) at_rope = at_rope || (d.sw.x < 1e8f && flat(g.player.position, d.sw) < 1.5f); // a switch: the use key presses it
  const bool buy_top = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY";
  if (buy_auto_round == M.round && !buy_phase(g)) {
    buy_auto_round = -1000000;
    if (buy_top) Ui::close(g);
  }
  const bool auto_buy = spec.value("buy_auto", false) && buy_phase(g) && buy_auto_round != M.round && M.seats[me].alive && !(g.ui && !g.ui->panels.empty());
  if (auto_buy) buy_auto_round = M.round;
  for (int k = 0; k < 5; k++) {
    bool now = g.held(acts[k]);
    if (at_rope && g.key(acts[k]) == g.key("use")) { held[k] = now; continue; } // at a rope the use key climbs (the ability on the same key waits)
    if (k < 4 && !ability_keys) { held[k] = now; continue; }
    if ((now && !held[k]) || (k == 4 && auto_buy)) {
      if (k < 3 && k < (int)a["kit"].size() && !cast(g, me, a["kit"][k].get<std::string>())) say("ability_denied", a["kit"][k].get<std::string>());
      if (k == 3 && a.contains("ult") && !cast(g, me, a["ult"].get<std::string>())) say("ability_denied", a["ult"].get<std::string>());
      if (k == 4) {
        bool open = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY";
        if (open) Ui::close(g);
        else if (!can_buy(g, me)) over_t = 2;
        else {
          UiPanel p;
          p.title = "BUY";
          p.cols = 1; // a panel of more columns is an icon grid
          p.refresh = [this, me](Game& g, UiPanel& p) {
            const bool visual_shop = spec.value("hub", false);
            if (visual_shop && p.items.empty()) {
              const auto& stock = arr(spec, "buy");
              const auto rifle = std::find_if(stock.begin(), stock.end(), [](const auto& item) { return item.value("tier", "") == "rifle"; });
              if (rifle != stock.end()) p.sel = 1 + (int)(rifle - stock.begin());
              Ui::of(g).vars["tactical_shop_category"] = 3;
            }
            p.text = "COINS " + std::to_string((int)money[me]) + "   SHIELD " + std::to_string((int)shield[me]) + "   (" + g.key_name("buy") + " CLOSES)";
            p.items = {Ui::MenuItem{"DONE"}};
            auto sold = [&](const json& row) { const std::string sd = row.value("side", ""); return sd.empty() || sd[0] == side_of(g, me); };
            for (const auto& row : arr(spec, "buy")) {
              if (!sold(row)) continue;
              const std::string id = row.value("gun", ""), price = std::to_string(row.value("cost", 0));
              const bool owned = visual_shop && g.guns && std::find(g.guns->carry.begin(), g.guns->carry.end(), id) != g.guns->carry.end();
              Ui::MenuItem item{to_upper(row.value("name", id))};
              item.on = !owned && row.value("cost", 0.0) <= money[me];
              if (visual_shop) {
                item.right = owned ? "OWNED" : price;
                item.icon = "res://assets/menus/ore-tactical/shop/" + id + ".png";
              } else item.text += " " + price;
              p.items.push_back(std::move(item));
            }
            for (const auto& row : arr(spec, "shields")) {
              const auto price = std::to_string(row.value("cost", 0));
              const bool worn = row.contains("armour") || row.value("helmet", false);
              const bool owned = visual_shop && (worn ? armour[me] >= row.value("armour", 0.0) && (!row.value("helmet", false) || helmet[me]) : row.value("hp", 0.0) <= shield[me]);
              Ui::MenuItem item{to_upper(row.value("name", ""))};
              item.on = !owned && row.value("cost", 0.0) <= money[me];
              if (visual_shop) {
                item.right = owned ? "OWNED" : price;
                item.icon = row.value("hud_icon", "");
              } else item.text += " " + price;
              p.items.push_back(std::move(item));
            }
            for (const auto& row : arr(spec, "gear")) {
              if (!sold(row)) continue;
              Ui::MenuItem item{to_upper(row.value("name", "")) + (visual_shop ? "" : " " + std::to_string(row.value("cost", 0)))};
              item.on = row.value("cost", 0.0) <= money[me] && !kit[me];
              if (visual_shop) item.right = kit[me] ? "OWNED" : std::to_string(row.value("cost", 0)), item.icon = row.value("icon", "");
              p.items.push_back(std::move(item));
            }
            for (auto& id : agent_at(*this, me).value("kit", json::array())) {
              const json& d = w.defs[id.get<std::string>()];
              if (!sold(d)) continue;
              int n = left[me][id.get<std::string>()];
              const int maximum = d.value("max", 1);
              const std::string price = std::to_string(d.value("price", 0));
              Ui::MenuItem item{to_upper(d.value("name", ""))};
              item.on = d.value("price", 0.0) <= money[me] && n < maximum;
              if (visual_shop) {
                item.right = n >= maximum ? "FULL" : price;
                item.icon = d.value("icon", "");
                item.n = n;
              } else item.text += " " + std::to_string(n) + "/" + std::to_string(maximum) + " " + price;
              p.items.push_back(std::move(item));
            }
          };
          p.refresh(g, p);
          p.pick = [this, me](Game& g, int i) {
            if (i == 0) return Ui::close(g);
            json all = json::array();
            auto sold = [&](const json& row) { const std::string sd = row.value("side", ""); return sd.empty() || sd[0] == side_of(g, me); };
            for (auto& b : spec.value("buy", json::array())) if (sold(b)) all.push_back(b["gun"]);
            for (auto& b : spec.value("shields", json::array())) all.push_back(b["id"]);
            for (auto& b : spec.value("gear", json::array())) if (sold(b)) all.push_back(b["id"]);
            for (auto& id : agent_at(*this, me).value("kit", json::array())) if (sold(w.defs.value(id.get<std::string>(), json::object()))) all.push_back("ability:" + id.get<std::string>());
            if (i - 1 < (int)all.size() && !buy(g, me, all[i - 1].get<std::string>())) say("buy_refused", all[i - 1].get<std::string>()), buy_t = clock, buy_ok = false; // the ui_error cue
          };
          p.bot = [](Game&, std::string& why) { return why = "done buying", 0; };
          Ui::open(g, p);
        }
      }
    }
    held[k] = now;
  }
}

bool Tac::unseen(const Game& g, const Mob& viewer, glm::vec3 eye, glm::vec3 at) {
  if (!g.tac) return false;
  const Tac& t = *g.tac;
  if (auto b = t.blind_until.find(&viewer); b != t.blind_until.end() && b->second > t.clock) return true;
  if (smoked(t, eye, at)) return true; // a smoke cloud or a sight wall between
  if (!g.match) return false;
  for (int i = 0; i < (int)t.st.size() && i < (int)g.match->seats.size(); i++) // a phased seat is not there to see
    if (t.has(i, "phased")) {
      const auto& s = g.match->seats[i];
      const auto c = s.mob.lock();
      const glm::vec3 p = s.player ? g.player.position : c ? c->p : glm::vec3(FAR_);
      if (flat(p, at) < 0.8f) return true;
    }
  return false;
}

std::string Tac::goal(const Game& g) const {
  std::string r = g.match ? g.match->goal() : "win the match";
  return r + (spec.value("lead", 2) > 1 ? ", by two after 12-12" : "") + "; rank " + rank_name() + " " + std::to_string(rank_pts);
}

std::string Tac::plan(const Game& g, const std::string& how) const {
  if (!g.match || phase != "match" || g.match->state != "round") return how;
  const Match& M = *g.match;
  int me = me_of(M);
  if (me < 0 || me >= (int)agent_of.size()) return how;
  const json& a = agent_at(*this, me);
  std::string ult_s;
  if (a.contains("ult") && w.defs.contains(a["ult"].get<std::string>()))
    ult_s = "; ultimate " + std::to_string((int)ult[me]) + "/" + std::to_string(w.defs[a["ult"].get<std::string>()].value("ult", 7));
  std::string as = a.contains("name") ? "as " + a.value("name", "") + " (" + to_lower(role_words(*this, a.value("role", ""))) + ")" : "";
  if (buy_phase(g)) {
    int s = site_for(M, me);
    std::string site = s < 0 ? "" : M.points[s].name, then = M.seats[me].team == attack_team(M) ? "push to plant at site " + site : "hold site " + site;
    return "round " + std::to_string(M.round) + ", buy phase " + mmss(M.num("rounds", "freeze", 20) - M.t) + "; " + (buy_plan.empty() ? "buy" : buy_plan) + ", then " + then + "; " + as + ult_s + "; coins " + std::to_string((int)money[me]);
  }
  const std::string told = order.cmd.empty() || order.round != M.round ? "" : "; told the team: " + order.cmd + (order.site >= 0 && order.site < (int)M.points.size() ? " " + M.points[order.site].name : "");
  return how + "; " + as + (doing.empty() ? "" : ", " + doing) + (ai_quiet ? ", walking quietly" : "") + (player_blind > clock ? " (blinded)" : "") + ult_s + told + "; coins " + std::to_string((int)money[me]);
}

// ---------- drawn ----------
static void ember_kit(UiCanvas& cv, const Tac& t, const json& agent, int seat) {
  const glm::vec4 cream(0.97f, 0.88f, 0.75f, 1), muted(0.66f, 0.61f, 0.69f, 1);
  const glm::vec4 coral(0.94f, 0.36f, 0.31f, 1), gold(1, 0.77f, 0.37f, 1);
  const glm::vec4 border(0.25f, 0.21f, 0.29f, 1), slate(0.08f, 0.07f, 0.12f, 0.91f);
  const char* actions[] = {"ability_1", "ability_2", "signature", "ult"};
  const auto kit = agent.find("kit");
  const float cell = cv.w >= 400 ? 32.0f : 28.0f;
  float x = floorf((cv.w - (cell * 4 + 9)) / 2.0f);
  const float y = cv.h - 34.0f;

  for (int i = 0; i < 4; ++i, x += cell + 3) {
    const bool ultimate = i == 3;
    std::string id;
    if (ultimate) id = tac_feature(t.spec, "ultimate") ? agent.value("ult", "") : "";
    else if (kit != agent.end() && i < (int)kit->size()) id = (*kit)[i].get<std::string>();
    const auto def = t.w.defs.find(id);
    if (id.empty() || def == t.w.defs.end()) continue;
    const auto remaining = t.left[seat].find(id);
    const auto cooldown = t.cool[seat].find(id);
    const bool cooling = cooldown != t.cool[seat].end() && cooldown->second > t.clock;
    const int points = ultimate ? (int)t.ult[seat] : remaining == t.left[seat].end() ? 0 : remaining->second;
    const int maximum = std::max(1, (int)jn(*def, ultimate ? "ult" : "max", ultimate ? 7.0f : 1.0f));
    const bool charged = ultimate ? points >= maximum : points > 0;
    const bool ready = charged && !cooling;
    const glm::vec4 accent = ultimate ? gold : coral;
    Ui::fill(cv, x, y, cell, 30, slate);
    Ui::fill(cv, x, y, cell, 1, ready ? accent : border);
    Ui::fill(cv, x, y + 29, cell, 1, border);
    const int icon_size = 16;
    if (!hud_ember_icon(cv.px, cv.w, cv.h, id, x + floorf((cell - icon_size) / 2), y + 2, icon_size, !ready)) {
      std::string fallback = to_upper(def->value("name", id));
      while (fallback.size() > 1 && Ui::text_w(cv.g, fallback, 7) > cell - 2) fallback.pop_back();
      Ui::text(cv, x, y + 8, fallback, cream, 7, 1, cell);
    }
    const std::string count = ultimate ? std::to_string(points) + "/" + std::to_string(maximum) : std::to_string(points);
    const std::string key = cv.g.key_name(actions[i]);
    const float count_width = Ui::text_w(cv.g, count, 7);
    int key_size = 7;
    while (key_size > 5 && Ui::text_w(cv.g, key, key_size) + count_width > cell - 6) --key_size;
    Ui::text(cv, x + 2, y + 19, key, cream, key_size, 0, std::max(4.0f, cell - count_width - 6));
    Ui::text(cv, x + 2, y + 19, count, ready ? (ultimate ? gold : cream) : muted, 7, 2, cell - 4);
    Ui::fill(cv, x + 2, y + 27, cell - 4, 1, border);
    Ui::fill(cv, x + 2, y + 27, floorf((cell - 4) * std::clamp((float)points / maximum, 0.0f, 1.0f)), 1,
             cooling ? muted : accent);
  }
}

void Tac::draw(const Game& g, uint8_t* px, int wd, int h) const {
  if (phase != "match" || !g.match || g.match->state == "lobby" || g.pause_on) return;
  const Match& M = *g.match;
  int me = me_of(M);
  if (me < 0 || me >= (int)agent_of.size() || (g.ui && !g.ui->panels.empty())) return; // a menu open: nothing over it
  const auto& roster = agents(*this);
  if (!roster.empty() && (agent_of[me] < 0 || agent_of[me] >= (int)roster.size())) return;
  UiCanvas cv{g, px, wd, h, glm::vec2(-1)};
  if (player_blind > clock) // flash-blind: white; nearsighted: dark
    Ui::fill(cv, 0, 0, (float)wd, (float)h, player_near ? glm::vec4(0.03f, 0.01f, 0.06f, std::min(0.88f, (float)(player_blind - clock) * 2.6f))
                                                        : glm::vec4(0.92f, 0.9f, 1, std::min(0.97f, (float)(player_blind - clock) * 2.6f)));
  glm::vec4 white(1), gold(1, 0.85f, 0.35f, 1), blue(0.55f, 0.8f, 1, 1), grey(0.6f, 0.6f, 0.6f, 1);
  const json& a = agent_at(*this, me);
  const bool ember = hud_ember_court(g);
  if (ember && ability_keys) ember_kit(cv, *this, a, me);
  else if (!ember && ability_keys) {
    std::vector<std::pair<std::string, glm::vec4>> cells;
    const char* acts[] = {"ability_1", "ability_2", "signature"};
    for (int k = 0; k < 3 && k < (int)a["kit"].size(); k++) {
      std::string id = a["kit"][k];
      int n = left[me].count(id) ? left[me].at(id) : 0;
      cells.push_back({g.key_name(acts[k]) + ":" + std::to_string(n), n > 0 ? white : grey});
    }
    if (a.contains("ult") && tac_feature(spec, "ultimate")) {
      const json& d = w.defs.value(a["ult"].get<std::string>(), json::object());
      int need = d.value("ult", 7);
      cells.push_back({g.key_name("ult") + " " + to_upper(d.value("name", "")) + " " + std::to_string((int)ult[me]) + "/" + std::to_string(need), ult[me] >= need ? gold : blue});
    }
    float tw = 0;
    for (auto& c : cells) tw += Ui::text_w(g, c.first) + 10;
    float x = floorf((wd - tw) / 2), y = h - 22.0f;
    Ui::fill(cv, x - 4, y - 2, tw + 2, 11, glm::vec4(0, 0, 0, 0.5f));
    for (auto& c : cells) x += Ui::text(cv, x, y, c.first, c.second) + 10;
  }
  double sh = g.arena->life.dead ? 0 : std::max(0, g.arena->life.hp - g.arena->life.max_hp);
  if (ember) {
    const auto& life = g.arena->life;
    const float scale = 100.0f / std::max(1, life.max_hp);
    const int hp = life.dead ? 0 : std::clamp((int)roundf(life.hp * scale), 0, 100);
    const int armour = (int)roundf(sh * scale);
    hud_ember_icon(px, wd, h, "health", 10, h - 31.0f, 10);
    hud_ember_icon(px, wd, h, "shield", 48, h - 31.0f, 10, armour == 0);
    Ui::text(cv, 7, h - 20.0f, std::to_string(hp), hp > 25 ? white : glm::vec4(1, 0.48f, 0.40f, 1), 12, 1, 32);
    Ui::text(cv, 42, h - 18.0f, std::to_string(armour), armour > 0 ? blue : grey, 9, 1, 23);
    hud_ember_icon(px, wd, h, "coin", wd - 62.0f, h - 13.0f, 7);
    Ui::text(cv, wd - 53.0f, h - 13.0f, std::to_string((int)money[me]), gold, 7, 2, 44);
  } else {
    Ui::text(cv, 4, h - 34.0f, "SHIELD " + std::to_string((int)sh), sh > 0 ? blue : grey);
    Ui::text(cv, wd - 80.0f, 24, "COINS " + std::to_string((int)money[me]), gold, 8, 2, 76);
  }
  if (spec.contains("chat")) { // the team chat box, bottom left over the health: the newest lines, faded out after "secs"
    const double secs = talk.value("secs", 8.0);
    std::vector<const Line*> shown;
    for (auto it = chat.rbegin(); it != chat.rend() && (int)shown.size() < talk.value("lines", 6); ++it)
      if (clock - it->t <= secs) shown.push_back(&*it);
    float y = h - 44.0f - 9.0f * shown.size();
    for (auto it = shown.rbegin(); it != shown.rend(); ++it, y += 9) {
      const Line& l = **it;
      const std::string who = l.who + ": ";
      const float tw = Ui::text_w(g, who + l.text);
      Ui::fill(cv, 3, y - 1, tw + 4, 9, glm::vec4(0, 0, 0, 0.45f));
      const float x = 5 + Ui::text(cv, 5, y, who, l.who == "YOU" ? gold : M.teams[l.team].colour);
      Ui::text(cv, x, y, l.text, white);
    }
  }
  std::string sts; // what the foes' abilities do to the player now (and its own: boosted, phased, gliding)
  if (me < (int)st.size())
    for (auto& [k, u] : st[me]) if (k[0] != '@' && u > clock) sts += (sts.empty() ? "" : "  ") + to_upper(k);
  if (gliding) sts += std::string(sts.empty() ? "" : "  ") + "GLIDING";
  if (!sts.empty()) Ui::text(cv, 0, h - 48.0f, sts, glm::vec4(1, 0.62f, 0.9f, 1), 8, 1, (float)wd);
  const float notice_y = ember ? floorf(h * 0.16f) : h * 0.2f;
  if (buy_phase(g)) Ui::text(cv, 0, notice_y, "BUY PHASE " + mmss(M.num("rounds", "freeze", 20) - M.t) + "  -  " + g.key_name("buy") + ": BUY", gold, 8, 1, (float)wd);
  else if (over_t > 0) Ui::text(cv, 0, notice_y, "BUY PHASE OVER", grey, 8, 1, (float)wd);
}

// The music by the match's moment (record "music_by": "select", "planted", "round"; Game::music_now asks these by name)
static bool music_source = (Ui::source([](const Game& g, const std::string& n, double& v) {
  if (!g.tac || (n != "tac_select" && n != "tac_planted" && n != "tac_round")) return false;
  const Tac& t = *g.tac;
  v = n == "tac_select" ? (t.phase == "select" || t.phase == "queue")
    : n == "tac_planted" ? (t.phase == "match" && g.match && g.match->planted >= 0 && g.match->state == "round")
    : (t.phase == "match" && g.match && g.match->state == "round");
  return true;
}), true);

// screen_art (the P1 pictures): the play HUD with its black see-through and every live number in its box, the round's end and
// the match's results. Text is the HUD font at the box's height; a missing icon draws a plain tile.
bool Tac::screens(const Game& g, uint8_t* px, int wd, int h) const {
  const bool results = phase == "home" && results_up && g.match && g.match->state == "over"; // on the hub after the match
  if ((phase != "match" && !results) || !g.match || g.pause_on || (g.ui && !g.ui->panels.empty())) return false;
  const Match& M = *g.match;
  const char* scr = M.state == "over" ? "game_over" : M.state == "end" ? "round_end" : M.state == "round" ? "hud" : nullptr;
  if (!scr || Ui::art_rect(g, scr, "", wd, h).z <= 0) return false;
  const int me = me_of(M);
  if (me < 0 || me >= (int)agent_of.size()) return false;
  UiCanvas cv{g, px, wd, h, glm::vec2(-1)};
  const glm::vec4 white(1), gold(1, 0.85f, 0.35f, 1), blue(0.55f, 0.8f, 1, 1), grey(0.6f, 0.6f, 0.6f, 1), red(1, 0.4f, 0.35f, 1);
  auto box = [&](const char* b) { return Ui::art_rect(g, scr, b, wd, h); };
  const int READ = (int)jn(spec, "read_px", 8); // F2: the HUD font's own pixel size (Silkscreen 8): no essential label is drawn smaller at 640 x 480
  const json words = spec.value("words", json::object());
  auto W = [&](const char* k) { return words.value(k, std::string(k)); };
  auto cut = [&](std::string t, float wmax) { while (t.size() > 1 && Ui::text_w(g, t, READ) > wmax) t.pop_back(); return t; }; // a line that will not fit is cut, never shrunk
  auto put = [&](glm::vec4 r, const std::string& t, glm::vec4 c, int align = 1, float at = 0.5f) { // one line fitted to the box
    if (r.z <= 0) return;
    int size = std::clamp((int)(r.w * 0.55f), READ, 16);
    while (size > READ && Ui::text_w(g, t, size) > r.z) --size;
    Ui::text(cv, r.x, r.y + floorf(r.w * at - size * 0.5f), size == READ ? Ui::fit_words(g, t, r.z, READ) : t, c, size, align, r.z); // F5: a shorter form, never cut mid-word
  };
  const int my = M.my, foe = 1 - my;
  const json tags = spec.value("side_tags", json());
  const bool sides = tags.is_array() && tags.size() == 2;
  const int att = attack_team(M);
  const std::string score = sides ? M.teams[att].name + " " + std::to_string(M.teams[att].rounds) + " : " + std::to_string(M.teams[1 - att].rounds) + " " + M.teams[1 - att].name
                                  : std::to_string(M.teams[my].rounds) + " - " + std::to_string(M.teams[foe].rounds);
  const glm::vec4 amber(0.94f, 0.72f, 0.25f, 1);
  auto table = [&](glm::vec4 t) {
    std::vector<int> order(M.seats.size());
    for (int i = 0; i < (int)order.size(); i++) order[i] = i;
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return M.seats[a].team != M.seats[b].team ? M.seats[a].team == my : M.seats[a].kills > M.seats[b].kills; });
    const float row = t.w / std::max<size_t>(11, order.size() + 1);
    const float cx[] = {0.0f, 0.47f, 0.56f, 0.65f, 0.74f, 0.85f};
    const char* head[] = {"PLAYER", "K", "D", "A", "MVP", "$"};
    auto row_y = [&](int k) { return glm::vec2(t.y + k * row, row); };
    const float th = (float)hud_text_h(READ);
    for (int c = 0; c < 6; c++) { const glm::vec2 y = row_y(0); Ui::text(cv, t.x + 3 + t.z * cx[c], y.x + floorf((y.y - th) * 0.5f), head[c], grey, READ); }
    for (size_t k = 0; k < order.size(); k++) {
      const Match::Seat& s = M.seats[order[k]];
      const glm::vec2 y = row_y((int)k + 1);
      const float ty = y.x + floorf((y.y - th) * 0.5f);
      if (s.player) Ui::fill(cv, t.x + 1, y.x, t.z - 2, y.y, glm::vec4(0.94f, 0.66f, 0.18f, 0.45f));
      const glm::vec4 ink = s.player ? amber : white;
      Ui::text(cv, t.x + 3, ty, cut(M.teams[s.team].name + " " + to_upper(s.name), t.z * (cx[1] - 0.02f)), s.player ? amber : M.teams[s.team].colour, READ);
      const std::string cells[] = {std::to_string(s.kills), std::to_string(s.deaths), std::to_string(s.assists),
                                   order[k] < (int)stars.size() ? std::to_string(stars[order[k]]) : "0", order[k] < (int)money.size() ? std::to_string((int)money[order[k]]) : "0"};
      for (int c = 0; c < 5; c++) Ui::text(cv, t.x + 3 + t.z * cx[c + 1], ty, cells[c], c == 3 ? gold : ink, READ);
    }
  };
  const float fade = jn(spec, "flash_fade_s", 0);
  if (player_blind > clock) // flash-blind: white; nearsighted: dark (under the HUD so the numbers stay readable)
    Ui::fill(cv, 0, 0, (float)wd, (float)h, player_near ? glm::vec4(0.03f, 0.01f, 0.06f, std::min(0.88f, (float)(player_blind - clock) * 2.6f))
                                                        : glm::vec4(0.92f, 0.9f, 1, fade > 0 ? std::min(1.0f, (float)(player_blind - clock) / fade) : std::min(0.97f, (float)(player_blind - clock) * 2.6f)));
  std::vector<std::string> empty; // the HUD's boxes with nothing in them are not drawn (no frame over the view)
  if (M.state == "round") {
    const float fs = M.spec.contains("kill_feed") ? M.spec["kill_feed"].value("secs", 5.0f) : 0;
    if (std::none_of(M.feed.begin(), M.feed.end(), [&](const auto& f) { return M.clock - f.t <= fs; })) empty.push_back("KILL FEED");
    if (!spec.contains("chat") || std::none_of(chat.begin(), chat.end(), [&](const Line& l) { return clock - l.t <= talk.value("secs", 8.0); })) empty.push_back("CHAT BOX");
  }
  Ui::art(cv, scr, results ? g.menu_sel : -1, empty);
  if (M.state == "end") {
    const bool won = M.won_by == my;
    put(box("ROUND SCORE"), score, white);
    const float pop = std::clamp((float)(3.0 - M.num("rounds", "stinger_s", 0) - M.banner) * 4, 0.0f, 1.0f); // the banner grows in on the stinger (a short punch)
    glm::vec4 b = box("ROUND RESULT BANNER");
    if (b.z > 0) Ui::fill(cv, b.x, b.y + b.w * 0.5f * (1 - pop), b.z, b.w * pop, won ? glm::vec4(0.1f, 0.45f, 0.4f, 0.55f) : glm::vec4(0.55f, 0.1f, 0.12f, 0.55f));
    if (sides) {
      put({b.x, b.y, b.z, b.w * 0.6f}, M.won_by == att ? W("ATTACKERS WIN") : W("DEFENDERS WIN"), won ? gold : red);
      if (round_mvp >= 0 && round_mvp < (int)M.seats.size()) {
        const int rk = round_mvp < (int)round_kills.size() ? M.seats[round_mvp].kills - round_kills[round_mvp] : 0;
        const std::string why = M.why == "explode" && round_mvp == M.planter ? W("MVP PLANT") : M.why == "defuse" && round_mvp == M.defuser ? W("MVP DEFUSE")
                              : rk > 0 ? std::to_string(rk) + " " + W("KILLS") : "";
        put({b.x, b.y + b.w * 0.6f, b.z, b.w * 0.3f}, "* MVP  " + to_upper(M.seats[round_mvp].name) + (why.empty() ? "" : "  " + why), gold);
      }
    } else
    put(b, words.contains("ATTACKERS WIN") ? (M.won_by == attack_team(M) ? W("ATTACKERS WIN") : W("DEFENDERS WIN")) : won ? W("ROUND WON") : W("ROUND LOST"), won ? gold : red);
    if (const int to = spec.value("first_to", 0); to > 0 && words.contains("MATCH POINT") && std::max(M.teams[my].rounds, M.teams[foe].rounds) == to - 1)
      put(sides ? glm::vec4(b.x, b.y + b.w * 0.86f, b.z, b.w * 0.14f) : glm::vec4(b.x, b.y + b.w * 0.72f, b.z, b.w * 0.28f), W("MATCH POINT"), red);
    const auto lines = split(M.said, "\n");
    put(box("ROUND REASON"), !round_reason.empty() ? round_reason : lines.empty() ? "" : to_upper(lines[0]), white);
    std::string call = !round_callout.empty() ? round_callout + (!sides && round_mvp >= 0 && round_mvp < (int)M.seats.size() ? "  * MVP " + to_upper(M.seats[round_mvp].name) : "") : lines.size() > 1 ? to_upper(lines[1]) : "";
    if (call.empty()) { // the round's best: the most kills on the player's team
      int best = -1;
      for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team == my && (best < 0 || M.seats[i].kills > M.seats[best].kills)) best = i;
      if (best >= 0) call = to_upper(M.seats[best].name) + "  " + std::to_string(M.seats[best].kills) + " KILLS";
    }
    put(box("ROUND CALLOUT"), call, gold);
    return true;
  }
  if (M.state == "over") {
    const bool won = M.teams[my].rounds > M.teams[foe].rounds;
    put(box("MATCH RESULT BANNER"), won ? W("VICTORY") : W("DEFEAT"), won ? gold : red);
    put(box("FINAL SCORE"), sides ? std::to_string(M.teams[my].rounds) + " : " + std::to_string(M.teams[foe].rounds) : score, white);
    glm::vec4 t = box("SCOREBOARD TABLE");
    int mvp = 0;
    for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].kills > M.seats[mvp].kills) mvp = i;
    if (spec.contains("mvp"))
      for (int i = 0; i < (int)M.seats.size() && i < (int)stars.size(); i++) if (stars[i] > stars[mvp]) mvp = i;
    if (t.z > 0 && sides) table(t);
    else if (t.z > 0) {
      std::vector<int> order(M.seats.size());
      for (int i = 0; i < (int)order.size(); i++) order[i] = i;
      std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return M.seats[a].team != M.seats[b].team ? M.seats[a].team == my : M.seats[a].kills > M.seats[b].kills; });
      const float row = t.w / std::max<size_t>(11, order.size() + 1);
      const int size = READ > 8 ? READ : std::clamp((int)(row * 0.8f), 6, 9);
      Ui::text(cv, t.x + 2, t.y, "PLAYER", grey, size), Ui::text(cv, t.x + t.z * 0.6f, t.y, "K / D / A", grey, size);
      for (size_t k = 0; k < order.size(); k++) {
        const Match::Seat& st_ = M.seats[order[k]];
        const float y = t.y + (k + 1) * row;
        Ui::text(cv, t.x + 2, y, to_upper(st_.name) + (st_.player ? " (YOU)" : ""), M.teams[st_.team].colour, size, 0, t.z * 0.58f);
        Ui::text(cv, t.x + t.z * 0.6f, y, std::to_string(st_.kills) + " / " + std::to_string(st_.deaths) + " / " + std::to_string(st_.assists) + (spec.contains("mvp") && order[k] < (int)stars.size() ? "  *" + std::to_string(stars[order[k]]) : ""), white, size);
      }
    }
    if (glm::vec4 r = box("MVP HIGHLIGHT"); r.z > 0 && !M.seats.empty()) {
      put({r.x, r.y, r.z, r.w * 0.3f}, "MVP", gold);
      put({r.x, r.y + r.w * 0.3f, r.z, r.w * 0.3f}, to_upper(M.seats[mvp].name), M.teams[M.seats[mvp].team].colour);
      put({r.x, r.y + r.w * 0.6f, r.z, r.w * 0.25f}, std::to_string(M.seats[mvp].kills) + " KILLS", white);
    }
    return true;
  }
  // the play HUD
  if (glm::vec4 sb = box("ROUND SCORE"); sides && sb.z > 0) {
    int up[2] = {0, 0};
    for (auto& x : M.seats) if (x.alive && x.team >= 0 && x.team < 2) up[x.team]++;
    put({sb.x, sb.y, sb.z, sb.w * 0.58f}, score, white);
    put({sb.x, sb.y + sb.w * 0.55f, sb.z, sb.w * 0.45f}, std::to_string(up[att]) + " V " + std::to_string(up[1 - att]), grey);
    const json ot = spec.value("overtime", json::object());
    if (sudden || (ot.value("max_sets", 0) > 0 && M.round > 2 * ot.value("after", 12) + ot.value("max_sets", 0) * std::max(1, ot.value("set_rounds", 6)))) Ui::text(cv, 0, sb.y + sb.w + 2, W("SUDDEN DEATH"), red, READ, 1, (float)wd);
  } else
  put(box("ROUND SCORE"), score, white);
  if (M.planted >= 0) put(box("TIMER"), W("DEVICE") + " " + std::to_string((int)ceil(std::max(0.0, M.fuse))), red);
  else { // the last seconds (the record's rounds "low_time"): the clock pulses red with the countdown beep (match.cpp)
    const bool low = !buy_phase(g) && M.round_remaining() <= M.num("rounds", "low_time", 0) && fmod(clock, 1.0) < 0.5;
    put(box("TIMER"), buy_phase(g) ? "BUY " + mmss(M.num("rounds", "freeze", 20) - M.t) : mmss(M.round_remaining()), buy_phase(g) ? gold : low ? red : white);
  }
  const auto& roster = agents(*this);
  if (glm::vec4 r = box("TEAM STATUS"); sides && r.z > 0 && box("TEAM STATUS:1").z <= 0) {
    const float rh = std::max((float)hud_text_h(READ) + 2, (r.w - 4) / 6);
    float y = r.y + 1;
    for (int i = 0; i < (int)M.seats.size(); i++) {
      const Match::Seat& s = M.seats[i];
      if (s.team != my) continue;
      float frac = 0;
      if (s.alive) {
        if (s.player) frac = (float)std::min(g.arena->life.hp, g.arena->life.max_hp) / std::max(1, g.arena->life.max_hp);
        else if (auto c = s.mob.lock(); c && c->brain) frac = std::clamp((float)c->hp / std::max(1.0f, (float)c->brain->max_hp), 0.0f, 1.0f);
      }
      const float bw = r.z * 0.3f;
      Ui::text(cv, r.x + 2, y + floorf((rh - hud_text_h(READ)) * 0.5f), cut(to_upper(s.name), r.z - bw - 6), s.alive ? (s.player ? amber : white) : grey, READ);
      Ui::bar(cv, r.x + r.z - bw - 2, y + rh * 0.35f, bw, std::max(2.0f, rh * 0.3f), frac, frac > 0.25f ? M.teams[my].colour : red);
      y += rh;
    }
    const float cell = std::min(rh, (r.z - 4 - Ui::text_w(g, M.teams[foe].name + " ", READ)) / 5);
    const float fx = r.x + 2 + Ui::text(cv, r.x + 2, y + floorf((rh - hud_text_h(READ)) * 0.5f), M.teams[foe].name + " ", M.teams[foe].colour, READ);
    int k = 0;
    for (auto& s : M.seats)
      if (s.team == foe) Ui::fill(cv, fx + k++ * cell + 1, y + 2, cell - 2, rh - 4, s.alive ? M.teams[foe].colour : glm::vec4(0.2f, 0.2f, 0.22f, 1));
  }
  for (int side = 0; side < 2 && !(sides && box("TEAM STATUS:1").z <= 0); side++) { // each team's five: a tile per seat, dark when down
    glm::vec4 r = Ui::art_rect(g, "hud", side == 0 ? "TEAM STATUS" : "TEAM STATUS:1", wd, h);
    if (r.z <= 0) continue;
    const int team = side == 0 ? my : foe;
    std::vector<int> mine;
    for (int i = 0; i < (int)M.seats.size(); i++) if (M.seats[i].team == team) mine.push_back(i);
    const float cell = r.z / std::max<size_t>(5, mine.size());
    for (size_t k = 0; k < mine.size(); k++) {
      const Match::Seat& st_ = M.seats[mine[k]];
      glm::vec4 c = M.teams[team].colour;
      if (!st_.alive) c = glm::vec4(0.2f, 0.2f, 0.22f, 1);
      Ui::fill(cv, r.x + k * cell + 1, r.y + 1, cell - 2, r.w - 2, c * glm::vec4(0.6f, 0.6f, 0.6f, 1));
      const int ag = mine[k] < (int)agent_of.size() ? agent_of[mine[k]] : -1;
      const std::string nm = ag >= 0 && ag < (int)roster.size() ? roster[ag].value("name", st_.name) : st_.name;
      std::string tag = to_upper(nm.substr(0, 3));
      while (tag.size() > 1 && Ui::text_w(g, tag, READ) > cell - 2) tag.pop_back(); // F2: as many letters as fit at the readable size
      Ui::text(cv, r.x + k * cell + 1, r.y + floorf((r.w - hud_text_h(READ)) * 0.5f), tag, st_.alive ? white : grey, READ, 1, cell - 2);
    }
  }
  if (glm::vec4 r = box("KILL FEED"); r.z > 0 && M.spec.contains("kill_feed")) { // newest first; the player's own kill pops gold for a moment
    const float secs = M.spec["kill_feed"].value("secs", 5.0f), row = std::max((float)hud_text_h(READ) + 1, r.w / 6);
    float y = r.y;
    for (const auto& f : M.feed) {
      if (M.clock - f.t > secs || y + row > r.y + r.w + 1) continue;
      const bool mine = f.killer == "you" || f.killer == "YOU" || (me < (int)M.seats.size() && f.killer == M.seats[me].name);
      if (mine && M.clock - f.t < 0.5) Ui::fill(cv, r.x, y, r.z, row - 1, glm::vec4(1, 0.8f, 0.3f, 0.45f * (float)(1 - (M.clock - f.t) * 2)));
      int streak = 0;
      for (const auto& o : M.feed) streak += o.killer == f.killer && o.t >= round_t0 && o.t <= f.t;
      const std::string tag = spec.contains("streak_tags") && streak >= 2 ? " " + std::to_string(std::min(streak, 5)) + "K" : "";
      std::string t = to_upper(f.killer) + " [" + to_upper(f.weapon) + (f.head ? " HS" : "") + (f.wall && spec.contains("streak_tags") ? " WB" : "") + "] " + to_upper(f.victim) + tag;
      if (Ui::text_w(g, t, READ) > r.z - 2) t = to_upper(f.killer) + (f.head ? " HS> " : " > ") + to_upper(f.victim) + tag; // F2: the weapon goes before the size does
      Ui::text(cv, r.x + 1, y + 1, cut(t, r.z - 2), mine ? gold : M.teams[f.killer_team].colour, READ, 0, r.z - 2);
      y += row;
    }
  }
  if (glm::vec4 r = box("CHAT BOX"); r.z > 0 && spec.contains("chat")) {
    const double secs = talk.value("secs", 8.0);
    std::vector<const Line*> shown;
    const float row = (float)hud_text_h(READ) + 1;
    const int fit = std::max(1, (int)(r.w / row));
    for (auto it = chat.rbegin(); it != chat.rend() && (int)shown.size() < fit; ++it) if (clock - it->t <= secs) shown.push_back(&*it);
    float y = r.y + r.w - row * shown.size();
    for (auto it = shown.rbegin(); it != shown.rend(); ++it, y += row) {
      const float x = r.x + 1 + Ui::text(cv, r.x + 1, y, (*it)->who + ": ", (*it)->who == "YOU" ? gold : M.teams[(*it)->team].colour, READ);
      Ui::text(cv, x, y, cut((*it)->text, r.x + r.z - x), white, READ, 0, r.x + r.z - x);
    }
  }
  const auto& life = g.arena->life;
  const int hp = life.dead ? 0 : std::min(life.hp, life.max_hp), sh = life.dead ? 0 : std::max(0, life.hp - life.max_hp);
  if (glm::vec4 r = box("HEALTH BAR"); r.z > 0 && sides && spec.contains("armour")) {
    const float half = r.w * 0.5f;
    const int ar = (int)ceil(armour[me]);
    put({r.x, r.y, r.z * 0.3f, half}, std::to_string(hp * 100 / std::max(1, life.max_hp)), hp * 4 > life.max_hp ? white : red);
    Ui::bar(cv, r.x + r.z * 0.32f, r.y + half * 0.3f, r.z * 0.64f, half * 0.4f, (float)hp / std::max(1, life.max_hp), hp * 4 > life.max_hp ? glm::vec4(0.4f, 0.95f, 0.7f, 1) : red);
    put({r.x, r.y + half, r.z * 0.3f, half}, std::to_string(ar), ar > 0 ? blue : grey);
    Ui::bar(cv, r.x + r.z * 0.32f, r.y + half * 1.3f, r.z * (helmet[me] ? 0.5f : 0.64f), half * 0.4f, std::min(1.0f, ar / 100.0f), blue);
    if (helmet[me]) put({r.x + r.z * 0.84f, r.y + half, r.z * 0.16f, half}, "H", blue);
  } else if (const glm::vec4 r2 = box("HEALTH BAR"); r2.z > 0) {
    const glm::vec4 r = r2;
    put({r.x, r.y, r.z * 0.45f, r.w * 0.6f}, std::to_string(hp * 100 / std::max(1, life.max_hp)), hp * 4 > life.max_hp ? white : red);
    if (spec.contains("armour")) put({r.x + r.z * 0.45f, r.y, r.z * 0.55f, r.w * 0.6f}, std::string(helmet[me] ? W("ARMOUR+H") + " " : W("ARMOUR") + " ") + std::to_string((int)ceil(armour[me])), armour[me] > 0 ? blue : grey);
    else put({r.x + r.z * 0.45f, r.y, r.z * 0.55f, r.w * 0.6f}, "SHIELD " + std::to_string(sh * 100 / std::max(1, life.max_hp)), sh > 0 ? blue : grey);
    Ui::bar(cv, r.x + 2, r.y + r.w * 0.72f, r.z - 4, std::max(2.0f, r.w * 0.16f), (float)hp / std::max(1, life.max_hp), hp * 4 > life.max_hp ? glm::vec4(0.4f, 0.95f, 0.7f, 1) : red);
  }
  if (glm::vec4 r = box("CURRENCY"); r.z > 0) put(r, (sides ? "$ " : "$") + std::to_string((int)money[me]) + (kit[me] ? "  KIT" : "") + (nade_sel.empty() ? "" : "  " + to_upper(w.defs.value(nade_sel, json::object()).value("name", nade_sel))), gold);
  if (glm::vec4 r = box("ABILITY ICONS"); r.z > 0 && ability_keys && agent_of[me] >= 0 && agent_of[me] < (int)roster.size()) { // C Q E X: icon, charges, key
    const json& a = roster[agent_of[me]];
    const char* acts[] = {"ability_1", "ability_2", "signature", "ult"};
    const float cell = r.z / 5, th = (float)hud_text_h(READ), side = std::max(6.0f, std::min(cell - 4, r.w - th - 2)); // F2: the icon gives way to a readable line under it
    if (const json pv = a.value("passive", json::object()); pv.is_object() && pv.contains("icon")) { // D9: the passive in the free first cell, always on
      const glm::vec4 ic(r.x + cell * 0.5f - side * 0.5f, r.y + 1, side, side);
      if (!Ui::picture(cv, pv.value("icon", ""), ic, 1.0f)) Ui::fill(cv, ic.x, ic.y, ic.z, ic.w, glm::vec4(0.35f, 0.55f, 0.6f, 1));
      const std::string pl = Ui::text_w(g, "PASSIVE", READ) <= cell - 2 ? "PASSIVE" : "PAS";
      Ui::text(cv, r.x, ic.y + ic.w + 1, cut(pl, cell - 2), grey, READ, 1, cell);
    }
    for (int k = 0; k < 4; k++) {
      const std::string id = k < 3 ? (k < (int)a["kit"].size() ? a["kit"][k].get<std::string>() : "") : tac_feature(spec, "ultimate") ? a.value("ult", "") : "";
      if (id.empty()) continue;
      const json& d = w.defs.value(id, json::object());
      const int n = k < 3 ? (left[me].count(id) ? left[me].at(id) : 0) : (int)ult[me];
      const int need = d.value("ult", 7);
      const bool ready = k < 3 ? n > 0 : n >= need;
      const glm::vec4 ic(r.x + (k + 0.5f) * cell + cell * 0.5f - side * 0.5f, r.y + 1, side, side);
      if (!Ui::picture(cv, d.value("icon", ""), ic, ready ? 1.0f : 0.35f)) Ui::fill(cv, ic.x, ic.y, ic.z, ic.w, ready ? glm::vec4(0.35f, 0.55f, 0.6f, 1) : glm::vec4(0.2f, 0.2f, 0.25f, 1));
      if (k == 3 && ready) Ui::fill(cv, ic.x - 1, ic.y - 1, ic.z + 2, 1, gold), Ui::fill(cv, ic.x - 1, ic.y + ic.w, ic.z + 2, 1, gold);
      std::string line = g.key_name(acts[k]) + (k < 3 ? " " + std::to_string(n) : " " + std::to_string(std::min(n, need)) + "/" + std::to_string(need));
      if (Ui::text_w(g, line, READ) > cell - 2) line = g.key_name(acts[k]) + (k < 3 ? std::to_string(n) : std::to_string(std::min(n, need)) + "/" + std::to_string(need));
      if (Ui::text_w(g, line, READ) > cell - 2 && k == 3) line = std::to_string(std::min(n, need)) + "/" + std::to_string(need); // F5: the ult's count alone, not cut
      Ui::text(cv, r.x + (k + 1) * cell, ic.y + ic.w + 1, line, ready ? (k == 3 ? gold : white) : grey, READ, 1, cell);
    }
  }
  if (glm::vec4 r = box("AMMO"); r.z > 0 && box("CURRENCY").z <= 0) {
    Ui::text(cv, r.x, r.y, std::to_string((int)money[me]) + " CR", gold, READ, 2, r.z); // F2: the box's first line, readable; the gun's name and rounds under it are Guns::hud's
  }
  std::string sts; // statuses on the player now
  if (me < (int)st.size()) for (auto& [k, u] : st[me]) if (k[0] != '@' && u > clock) sts += (sts.empty() ? "" : "  ") + to_upper(k);
  if (gliding) sts += std::string(sts.empty() ? "" : "  ") + "GLIDING";
  if (!sts.empty()) Ui::text(cv, 0, h * 0.70f, sts, glm::vec4(1, 0.62f, 0.9f, 1), READ, 1, (float)wd);
  if (buy_phase(g)) Ui::text(cv, 0, h * 0.30f, W("BUY PHASE") + "  -  " + g.key_name("buy") + ": " + W("BUY"), gold, READ, 1, (float)wd);
  if (spec.value("beep_pulse", false) && M.planted >= 0 && M.fuse <= 10) {
    double every = 1;
    for (auto& b : M.spec.value("objective", json::object()).value("beeps", json::array())) if (b.is_array() && b.size() == 2 && M.fuse <= b[0].get<double>()) every = b[1].get<double>();
    if (const double since = every - M.beep_t; since >= 0 && since < 0.12) {
      const glm::vec4 e(1, 0.15f, 0.1f, 0.55f * (float)(1 - since / 0.12));
      Ui::fill(cv, 0, 0, (float)wd, 6, e), Ui::fill(cv, 0, h - 6.0f, (float)wd, 6, e), Ui::fill(cv, 0, 6, 6, h - 12.0f, e), Ui::fill(cv, wd - 6.0f, 6, 6, h - 12.0f, e);
    }
  }
  if (M.plant_part > 0) {
    const float need = (float)M.num("objective", M.planted < 0 ? "plant_s" : "defuse_s", M.planted < 0 ? 3 : 4) * (M.planted >= 0 ? M.defuse_mul : 1.0f);
    Ui::bar(cv, wd / 2.0f - (READ > 8 ? 50 : 30), h * 0.62f, READ > 8 ? 100 : 60, READ > 8 ? 6 : 4, std::min(1.0f, (float)M.plant_part / need), gold, M.planted < 0 ? W("PLANT") : W("DEFUSE") + (M.planted >= 0 && M.defuse_mul < 1 ? " " + W("KIT") : ""));
  }
  if (spec.contains("hurt_wedge") && clock - hurt_t < 0.5 && me < (int)M.seats.size() && M.seats[me].alive) {
    const glm::vec3 d = hurt_from - g.player.position;
    const float a = atan2f(-d.x, -d.z) - g.yaw, sx = sinf(a), sy = cosf(a), cx = wd * 0.5f, cy = h * 0.5f, k = 1 - (float)(clock - hurt_t) / 0.5f;
    for (int i = 0; i < 10; i++) Ui::fill(cv, cx - sx * (60 + i * 3) - 4, cy - sy * (60 + i * 3) - 4, 8, 8, glm::vec4(1, 0.15f, 0.1f, 0.7f * k));
  }
  if (M.banner > 0 && !M.said.empty()) { // the moment's words (planted, last alive, clutch): centre, bigger when new
    const auto lines = split(M.said, "\n");
    Ui::text(cv, 0, h * 0.36f, lines[0], gold, M.banner > 2.5 ? 12 : 10, 1, (float)wd);
  }
  if (g.guns && g.guns->hit_t > 0) { // the hit mark round the crosshair, opening as it fades: the record's "hit_marks" colour a body hit,
    // a headshot and a kill (an X held longer) apart (guide H: hit confirmation)
    const json hm = g.rec.value("hit_marks", json::object());
    const int kind = g.guns->hit_kind;
    const glm::vec4 col(hex_colour(hm.value(kind == 2 ? "kill" : kind == 1 ? "head" : "body", "#ffffff")), 1);
    const float cx = wd * 0.5f, cy = h * 0.5f, o = 4 + 10 * (float)(0.15 - std::min(0.15, g.guns->hit_t));
    if (kind == 2)
      for (int i = 3; i <= 9; i++) for (int sx : {-1, 1}) for (int sy : {-1, 1}) Ui::fill(cv, cx + sx * i - 1, cy + sy * i - 1, 2, 2, col);
    else for (int sx : {-1, 1}) for (int sy : {-1, 1}) Ui::fill(cv, cx + sx * o - 1, cy + sy * o - 1, kind == 1 ? 4 : 3, kind == 1 ? 4 : 3, col);
  }
  if (me < (int)M.seats.size() && !M.seats[me].alive) Ui::text(cv, 0, h * 0.62f, W("OUT UNTIL THE NEXT ROUND"), white, READ, 1, (float)wd);
  else if (me < (int)M.seats.size() && !M.frozen()) { // the clutch: the player the last of the team standing, pulsing
    int mates = 0, foes_up = 0;
    for (auto& x : M.seats) if (x.alive) (x.team == my ? mates : foes_up)++;
    if (mates == 1 && foes_up > 0) {
      if (spec.contains("clutch_dim")) Ui::fill(cv, 0, 0, (float)wd, (float)h, glm::vec4(0, 0, 0, jn(spec, "clutch_dim", 0.2f)));
      Ui::text(cv, 0, h * 0.24f, "CLUTCH  1 VS " + std::to_string(foes_up), fmod(clock, 0.8) < 0.4 ? gold : red, std::max(10, READ), 1, (float)wd);
    }
  }
  if (sides && g.held("scores") && !g.ai) {
    const glm::vec4 p(wd * 0.08f, h * 0.12f, wd * 0.84f, h * 0.74f);
    Ui::fill(cv, p.x, p.y, p.z, p.w, glm::vec4(0.06f, 0.06f, 0.07f, 1));
    Ui::fill(cv, p.x, p.y, p.z, 1, amber), Ui::fill(cv, p.x, p.y + p.w - 1, p.z, 1, amber), Ui::fill(cv, p.x, p.y, 1, p.w, amber), Ui::fill(cv, p.x + p.z - 1, p.y, 1, p.w, amber);
    const float lh = (float)hud_text_h(READ) + 6;
    Ui::text(cv, p.x, p.y + 4, W("SCOREBOARD") + "   " + score + "   " + W("ROUND") + " " + std::to_string(M.round), amber, READ, 1, p.z);
    table({p.x + 6, p.y + lh + 6, p.z - 12, p.w - lh - 12});
  }
  return true;
}

void Tac::render(const Game& g) const {
  if (look >= 0) draw_look(g, *this); // the agent select's turning preview (far under the map)
  if (phase != "match" || !g.arena) return;
  Material m;
  m.tex = g.arena->white, m.unsnapped = true;
  Mesh box = godot_mesh(false, 0);
  if (bars) { // the walls: the "barrier_glb" tile repeated along each (2 m a tile, stretched to the wall's height), else tall amber panes
    const std::string bg = spec.value("barrier_glb", "");
    const Model* tile = bg.empty() ? nullptr : load_glb(bg, json::object());
    m.tint = glm::vec3(1, 0.55f, 0.2f);
    for (size_t k = bar0; k < bar0 + bar_n && k < g.level.solids.size(); k++) {
      const Solid& s = g.level.solids[k];
      const glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), s.centre), s.yaw, glm::vec3(0, 1, 0));
      if (!tile || tile->nodes.empty()) { ps1_draw(box, m, glm::scale(at, s.size)); continue; }
      const bool along_x = s.size.x >= s.size.z;
      const float len = along_x ? s.size.x : s.size.z;
      const int n = std::max(1, (int)roundf(len / 2));
      for (int i = 0; i < n; i++) {
        const float off = -len * 0.5f + (i + 0.5f) * len / n;
        glm::mat4 t = glm::translate(at, along_x ? glm::vec3(off, -s.size.y * 0.5f, 0) : glm::vec3(0, -s.size.y * 0.5f, off));
        if (!along_x) t = glm::rotate(t, (float)(PI * 0.5), glm::vec3(0, 1, 0));
        model_draw(*tile, glm::scale(t, glm::vec3(len / n / 2, s.size.y / 3, 1)));
      }
    }
  }
  m.tint = glm::vec3(0.4f, 0.8f, 1);
  float bob = 0.15f * sinf((float)clock * 3);
  const std::string orb_path = spec.value("draft_token", json::object()).value("pickup_glb", "");
  const Model* orb_model = orb_path.empty() ? nullptr : load_glb(orb_path, json::object());
  for (size_t o = 0; o < orbs.size(); ++o) {
    if (!orb_up[o]) continue;
    const auto at = glm::rotate(glm::translate(glm::mat4(1), orbs[o] + glm::vec3(0, 1 + bob, 0)), (float)clock, glm::vec3(0, 1, 0));
    if (orb_model && !orb_model->nodes.empty()) model_draw(*orb_model, at);
    else ps1_draw(box, m, glm::scale(at, glm::vec3(0.3f)));
  }
  if (!spec.value("hub", false)) return;
  const int my = g.match ? g.match->my : 0; // what abilities left (a foe's hidden trap is not drawn): plain PS1 boxes and slabs
  for (const auto& z : zones) {
    glm::vec3 at = z.at, size(0.4f), tint(1);
    float yaw = 0;
    if (z.spent || (z.hidden && z.team != my) || z.kind == "smoke" || z.kind == "mend") continue;
    if (z.kind == "wall") {
      const glm::vec3 d = z.b - z.at;
      at = (z.at + z.b) * 0.5f + glm::vec3(0, z.r * 0.5f, 0), size = glm::vec3(std::max(0.3f, glm::length(glm::vec2(d.x, d.z))), z.r, 0.3f), yaw = atan2f(-d.z, d.x);
      tint = z.solid >= 0 ? glm::vec3(0.55f, 0.8f, 0.95f) : jn(z.step, "burn", 0) > 0 ? glm::vec3(1, 0.45f, 0.1f) : glm::vec3(0.35f, 0.75f, 0.6f);
    } else if (z.kind == "fire" || z.kind == "strike" || z.kind == "well" || z.kind == "jam" || z.kind == "beacon" || z.kind == "field") {
      at.y += 0.04f, size = glm::vec3(2 * z.r, 0.06f, 2 * z.r);
      tint = z.kind == "fire" ? glm::vec3(1, 0.4f, 0.1f) : z.kind == "strike" ? glm::vec3(1, 0.85f, 0.3f) : z.kind == "well" ? glm::vec3(0.5f, 0.3f, 0.9f)
           : z.kind == "jam" ? glm::vec3(0.6f, 0.6f, 0.65f) : z.kind == "beacon" ? glm::vec3(1, 0.3f, 0.3f) : glm::vec3(0.4f, 0.6f, 1);
    } else if (z.kind == "turret") at.y += 0.4f, size = glm::vec3(0.5f, 0.8f, 0.5f), tint = glm::vec3(0.9f, 0.8f, 0.3f);
    else if (z.kind == "drone" || z.kind == "seeker") at.y += 0.35f, size = glm::vec3(0.35f), tint = z.kind == "drone" ? glm::vec3(0.3f, 0.9f, 1) : glm::vec3(1, 0.5f, 0.8f);
    else if (z.kind == "decoy") at.y += 0.9f, size = glm::vec3(0.5f, 1.8f, 0.5f), tint = glm::vec3(0.8f, 0.8f, 1);
    else if (z.kind == "later" && !z.path.empty() && clock < z.t0) {
      const float ft = (float)(clock - z.fly0);
      at = z.path[std::min(z.path.size() - 1, (size_t)std::max(0.0f, ft * 60))], size = glm::vec3(0.12f, 0.16f, 0.12f);
      const json tn = z.step.value("throw", json::object()).value("tint", json());
      tint = tn.is_string() ? hex_colour(tn.get<std::string>()) : glm::vec3(0.45f, 0.5f, 0.4f);
      const glm::mat4 spin = glm::rotate(glm::rotate(glm::translate(glm::mat4(1), at), ft * 9.42f, glm::vec3(0.2f, 1, 0.1f)), glm::radians(2.0f) * sinf(ft * 30), glm::vec3(1, 0, 0));
      m.tint = tint, m.unsnapped = true;
      ps1_draw(box, m, glm::scale(glm::translate(spin, glm::vec3(0.03f, 0, 0)), size));
      continue;
    }
    else if (z.kind == "later" && z.armed) at.y += 0.1f, size = glm::vec3(0.3f, 0.2f, 0.3f), tint = glm::vec3(0.9f, 0.9f, 0.2f);
    else if (z.kind == "intercept" || z.kind == "anchor" || z.kind == "snare") at.y += 0.2f, size = glm::vec3(0.35f), tint = glm::vec3(0.4f, 1, 0.5f);
    else continue;
    m.tint = tint, m.unsnapped = true;
    ps1_draw(box, m, glm::scale(glm::rotate(glm::translate(glm::mat4(1), at), yaw, glm::vec3(0, 1, 0)), size));
  }
  m.tint = glm::vec3(1, 0.95f, 0.8f), m.unsnapped = true;
  for (size_t i = 6; i < arc.size(); i += 4) ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), arc[i]), glm::vec3(0.05f)));
  for (const auto& z : zones) {
    if (z.kind != "smoke") continue;
    static const Mesh screen = [] {
      std::vector<Vertex> vertices;
      std::vector<uint32_t> indices;
      constexpr int sides = 16, bands = 5;
      for (int band = 0; band <= bands; ++band) {
        const float h = (float)band / bands, radius = sqrtf(1 - h * h);
        for (int side = 0; side < sides; ++side) {
          const float a = (float)TAU * side / sides;
          Vertex v{};
          v.pos = {cosf(a) * radius, h, sinf(a) * radius};
          v.nrm = v.pos;
          vertices.push_back(v);
          if (band == bands) continue;
          const uint32_t from = (uint32_t)(band * sides + side), next = (uint32_t)(band * sides + (side + 1) % sides);
          indices.insert(indices.end(), {from, from + sides, next, next, from + sides, next + sides});
        }
      }
      return mesh_create(vertices, indices);
    }();
    m.tint = spec.contains("smoke_tint") ? hex_colour(spec.value("smoke_tint", std::string("#3a2e54"))) : glm::vec3(0.23f, 0.18f, 0.33f), m.unsnapped = false;
    glm::vec3 c = z.at;
    float rr = z.r;
    if (z.acc > clock && z.trigger > 0) {
      glm::vec3 d = z.at - z.b;
      d.y = 0;
      const float l = glm::length(d);
      rr = std::max(0.6f, z.r - z.trigger * 0.5f);
      c = z.at + (l > 0.01f ? d / l : glm::vec3(1, 0, 0)) * (z.r - rr);
    }
    ps1_draw(screen, m, glm::scale(glm::translate(glm::mat4(1), c), glm::vec3(rr, std::max(2.1f, rr), rr)));
  }
  if (visuals.empty()) return;
  const glm::mat4 view = camera(g);
  for (const auto& visual : visuals) {
    const auto& art = *visual.art;
    const float elapsed = (float)(clock - visual.start);
    const glm::mat4 ground = looking_at(visual.at, visual.forward, glm::vec3(0, 1, 0));
    auto mesh = [&](const char* field) {
      const std::string path = art.value(field, "");
      if (!path.empty()) model_draw(*load_glb(path, json::object()), ground);
    };
    mesh("prop");
    if (elapsed < 0.5f) mesh("peak");
    const std::string atlas = art.value("atlas", "");
    if (atlas.empty() || elapsed >= 0.5f) continue;
    const int frame = std::clamp((int)(elapsed * 16), 0, 7);
    static const auto sprites = [] {
      std::array<Mesh, 8> result;
      for (int i = 0; i < 8; ++i) {
        std::vector<Vertex> vertices(4);
        for (int corner = 0; corner < 4; ++corner) {
          const float x = (float)(corner % 2), y = (float)(corner / 2);
          vertices[corner].pos = {x - 0.5f, y - 0.5f, 0};
          vertices[corner].uv = {(i % 4 + 0.0078f + 0.9844f * x) / 4, (i / 4 + 0.0078f + 0.9844f * (1 - y)) / 2};
          vertices[corner].col[3] = 0;
        }
        result[i] = mesh_create(vertices, {0, 1, 2, 1, 3, 2});
      }
      return result;
    }();
    Material sprite;
    sprite.tex = texture_file(res_path(atlas));
    sprite.scissor = true;
    if (sprite.tex) {
      glm::mat4 at = view;
      at[3] = glm::vec4(visual.at + glm::vec3(0, 0.9f, 0), 1);
      ps1_draw(sprites[frame], sprite, glm::scale(at, glm::vec3(2.2f)));
    }
  }
}

// ---------- a live rebuild keeps the moment ----------
json Tac::save() const {
  json l = json::array();
  for (auto& s : left) l.push_back(s);
  return {{"phase", phase == "loading" ? "select" : phase}, {"t", {queue_t, queue_wait, select_t, clock}}, {"pick", pick}, {"agents", agent_of}, {"money", money}, {"ult", ult},
          {"shield", shield}, {"armour", armour}, {"helmet", std::vector<int>(helmet.begin(), helmet.end())}, {"kit", std::vector<int>(kit.begin(), kit.end())}, {"stars", stars}, {"left", l}, {"guns", gun_of}, {"kills", kills_seen}, {"deaths", deaths_seen}, {"n", {swapped, round_seen, loss[0], loss[1], planted_seen}},
          {"orbs", orb_up}, {"last", last}, {"delta", last_delta}, {"skill", match_skill}, {"map", map}};
}

void Tac::load(Game& g, const json& j) {
  if (!j.is_object()) return;
  phase = j.value("phase", phase), pick = j.value("pick", pick);
  match_skill = j.value("skill", match_skill);
  map = j.value("map", map);
  queue_t = j["t"][0], queue_wait = j["t"][1], select_t = j["t"][2], clock = j["t"][3];
  agent_of = j.value("agents", std::vector<int>{}), money = j.value("money", std::vector<double>{}), ult = j.value("ult", std::vector<double>{}), shield = j.value("shield", std::vector<double>{});
  armour = j.value("armour", std::vector<double>{}), stars = j.value("stars", std::vector<int>{});
  helmet.clear(), kit.clear();
  for (int v : j.value("helmet", std::vector<int>{})) helmet.push_back((char)v);
  for (int v : j.value("kit", std::vector<int>{})) kit.push_back((char)v);
  gun_of = j.value("guns", std::vector<std::string>{}), kills_seen = j.value("kills", std::vector<int>{}), deaths_seen = j.value("deaths", std::vector<int>{});
  left.clear();
  for (auto& s : j.value("left", json::array())) left.push_back(s.get<std::map<std::string, int>>());
  swapped = j["n"][0], round_seen = j["n"][1], loss[0] = j["n"][2], loss[1] = j["n"][3], planted_seen = j["n"][4];
  std::vector<char> o = j.value("orbs", std::vector<char>{});
  if (o.size() == orb_up.size()) orb_up = o;
  last = j.value("last", ""), last_delta = j.value("delta", 0);
  if (phase == "select") agent_of.clear(), select_t = -1; // the pick again
  if (phase == "home" || phase == "queue" || phase == "select") Ui::close(g);
  if (g.match && swapped) { // the swap is the tactical base's: put it back on the match the save made
    g.match->spec["objective"]["attack"] = 1 - g.match->spec["objective"].value("attack", 0);
    std::swap(g.match->teams[0].spawns, g.match->teams[1].spawns);
  }
  if (g.match && agent_of.size() == g.match->seats.size()) assign(g);
}
