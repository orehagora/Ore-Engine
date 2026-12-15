// wave_spawner_director (waves.h): waves of the worlds' own creatures, a director pacing them, the wave counter.
#include "waves.h"
#include "combat.h"
#include "game.h"
#include "gdmath.h"
#include "hud.h"
#include "log.h"
#include "pieces.h"
#include "sandbox.h"
#include "scroll.h"
#include <algorithm>
using nlohmann::json;
using namespace gd;

static float num(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static Mobs* mobs_of(Game& g) { return g.arena ? &g.arena->mobs : g.box ? &g.box->mobs : nullptr; }
static Survival* life_of(Game& g) { return g.arena ? &g.arena->life : g.box ? &g.box->life : nullptr; }
static Json* stats_of(Game& g) { return g.arena ? &g.arena->stats : g.box ? &g.box->stats : nullptr; }
static void tell(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }

std::shared_ptr<Waves> Waves::make(const json& rec) {
  if (!rec.contains("waves") || !rec["waves"].is_object()) return nullptr;
  if (rec.value("genre", "") != "Block sandbox" && !(rec.contains("combat") && rec["combat"].is_object())) {
    log_line("waves: a walking sim needs \"combat\" (health and creatures) for its waves");
    return nullptr;
  }
  auto w = std::make_shared<Waves>();
  w->spec = rec["waves"];
  return w;
}

void Waves::start() {
  state = "wait", wave = cleared = killed = 0, last_hp = -1;
  t = clock = gap = banner = mood_t = 0, intensity = 0, hp_mult = 1, mood = "build", said = "", armed = true, point = 0;
  queue.clear(), live.clear();
}

// The n-th wave (1 on): the list's, or past its end the last one grown by "endless" (null: no such wave).
static json entry(const json& spec, int n, float& hp_mult) {
  json list = spec.value("list", json::array());
  hp_mult = 1;
  if (list.empty()) return json();
  if (n <= (int)list.size()) return list[n - 1];
  if (!spec.contains("endless") || !spec["endless"].is_object()) return json();
  const json& e = spec["endless"];
  int k = n - (int)list.size();
  json w = list.back();
  for (auto& s : w["spawn"])
    s[1] = std::min((int)num(e, "max", 30), (int)lround(s[1].get<double>() * pow(num(e, "mult", 1.25f), k) + num(e, "add", 1) * k));
  hp_mult = powf(num(e, "hp", 1.1f), (float)k);
  return w;
}

static bool begin(Waves& w, Game& g, Mobs& m) {
  json e = entry(w.spec, w.wave + 1, w.hp_mult);
  if (e.is_null()) return false;
  if (e.is_object() && e.contains("dist") && Scroll::dist(g) < num(e, "dist", 0)) return true; // a scrolled stage's timeline: not that far yet (scroll.h)
  w.wave++, w.state = "wave", w.t = 0, w.gap = 0, w.queue.clear();
  json spawn = e.value("spawn", json::array());
  for (int i = 0, more = 1; more; i++) { // the kinds in turn, round robin, so a wave mixes them
    more = 0;
    for (auto& s : spawn) {
      std::string kind = s.is_array() && s.size() == 2 && s[0].is_string() ? s[0].get<std::string>() : "";
      if (!m.kinds.count(kind)) { if (i == 0) log_line("waves: wave %d: no creature kind %s", w.wave, s.dump().c_str()); continue; }
      if (i < s[1].get<int>()) w.queue.push_back(kind), more = 1;
    }
  }
  w.said = "WAVE " + std::to_string(w.wave), w.banner = 2.0;
  tell(g, "wave_start", std::to_string(w.wave));
  g.sfx("enemy_alert");
  return true;
}

// Where the next one comes from, on the ground there; INF when that spot will not do (tried again next step).
static glm::vec3 spot(Waves& w, Game& g, Mobs& m) {
  glm::vec3 me = g.player.position, at;
  std::string how = w.spec.value("at", "ring");
  json points = w.spec.value("points", json::array());
  bool fixed = how == "points" && !points.empty();
  if (fixed) at = v3(points[w.point++ % points.size()]);
  else if (how == "scroll" && g.scroll) at = Scroll::ahead(g, m.rng.randf() * 2 - 1); // just ahead of a scrolled stage (scroll.h)
  else if (how == "edges") {
    float e = num(w.spec, "edge", 12), s = m.rng.randf() * 2 - 1;
    int side = m.rng.next() % 4;
    at = me + (side < 2 ? glm::vec3(side ? e : -e, 0, s * e) : glm::vec3(s * e, 0, side == 2 ? e : -e));
  } else {
    json ring = w.spec.value("ring", json{10, 18});
    at = me + forward_at(m.rng.randf() * TAU) * m.rng.range(ring[0].get<float>(), ring[1].get<float>());
  }
  if (g.arena) {
    std::string lock = g.rec.value("mover", json::object()).value("lock", "");
    if (lock == "x") at.x = me.x;
    if (lock == "z") at.z = me.z;
    float probe = g.has_gen ? g.gen.surface(at.x, at.z) : fixed ? at.y : me.y;
    at.y = g.arena->floor_at(glm::vec3(at.x, probe + 0.1f, at.z));
    return at.y < -1e8f || g.arena->hits(at, 0.4f, 1.5f) ? glm::vec3(INF) : at;
  }
  Voxel& vox = g.box->vox;
  int x = (int)floorf(at.x), z = (int)floorf(at.z), y = vox.surface(x, z);
  if (y < 0 || vox.solid({x, y + 1, z}) || vox.solid({x, y + 2, z})) return glm::vec3(INF); // not made yet, or under a roof
  return glm::vec3(x + 0.5f, y + 1.0f, z + 0.5f);
}

void Waves::won(Game& g, const std::string& words) {
  Waves& w = *this;
  w.state = "won", w.said = words, w.banner = 3.0;
  g.wins++;
  g.sfx("level_clear");
  tell(g, "waves_won", std::to_string(w.cleared));
  tell(g, "win", "");
  if (g.box) g.box->tell(words, 4.0f);
  else g.state = "win", g._t = 0, g.hud = words + "\n\nRUNS: " + std::to_string(g.wins);
}

void Waves::tick(Game& g, float dt) {
  Mobs* mp = mobs_of(g);
  Survival* life = life_of(g);
  if (!mp || !life || state == "won") return;
  Mobs& m = *mp;
  t += dt, banner -= dt;
  if (wave > 0) clock += dt;
  int kills = 0;
  for (int i = (int)live.size() - 1; i >= 0; i--) { // a kill counts; one gone without dying (too far off) comes again
    auto c = live[i].c.lock();
    if (c && (c->mode != "dead" || (c->pending.contains("split_due") && c->pending["split_due"] == true))) continue;
    if (c) kills++, killed++;
    else queue.push_back(live[i].kind);
    live.erase(live.begin() + i);
  }
  // the director: how hard it is going for the player, from health lost, kills and how much health is missing
  const json& d = spec.value("director", json());
  int hp = life->hp, most = std::max(1, life->max_hp);
  float lost = last_hp >= 0 && hp < last_hp ? (float)(last_hp - hp) : 0;
  last_hp = hp;
  if (d.is_object()) {
    float floor_ = num(d, "low", 0.5f) * (1 - (float)hp / most);
    intensity += num(d, "hurt", 2) * lost / most + num(d, "kill", 0.06f) * kills;
    intensity = std::clamp(std::max(floor_, intensity - num(d, "relax", 0.08f) * dt), 0.0f, 1.0f);
    mood_t += dt;
    std::string was = mood;
    if (mood == "build" && intensity >= num(d, "peak", 0.8f)) mood = "peak";
    else if (mood == "peak" && mood_t >= num(d, "peak_s", 4)) mood = "rest";
    else if (mood == "rest" && mood_t >= num(d, "rest_s", 6) && (intensity <= num(d, "rest_below", 0.3f) || mood_t >= num(d, "rest_max", 25))) mood = "build";
    if (mood != was) mood_t = 0, tell(g, "director", mood);
  }
  const json& win = spec.value("win", json());
  if (state == "wait") {
    const json& s = spec.value("start", json::object());
    bool cond = !s.value("night", false) || (g.box ? g.box->daylight() : g.arena->daylight) < 0.35f;
    std::string flag = s.value("flag", "");
    cond = cond && (flag.empty() || Pieces::flag(g, flag));
    if (!cond) armed = true;
    if (armed && cond && t >= num(s, "after", 3) && !begin(*this, g, m)) state = "done";
  } else if (state == "wave") {
    json e = entry(spec, wave, hp_mult);
    gap -= dt;
    if (!queue.empty() && gap <= 0 && mood != "rest" && (int)live.size() < num(spec, "cap", 8)) {
      glm::vec3 at = spot(*this, g, m);
      if (at.x >= INF) gap = 0.25; // that spot would not do: another soon
      else {
        if (MobP c = m.spawn(queue[0], at)) c->hp *= hp_mult, live.push_back({c, queue[0]});
        queue.erase(queue.begin());
        float every = num(e, "every", num(spec, "every", 1.2f)), calm = num(d, "calm", 0.5f);
        gap = d.is_object() && mood == "build" ? every * (calm + (1 - calm) * intensity) : every; // calm: the pressure rises
      }
    }
    if (queue.empty() && live.empty()) {
      cleared++, state = "pause", t = 0, said = "WAVE " + std::to_string(wave) + " CLEARED", banner = 2.5;
      if (Json* st = stats_of(g)) (*st)["waves"] = cleared;
      life->hp = std::min(life->max_hp, life->hp + (int)num(spec, "heal", 0));
      tell(g, "wave_cleared", std::to_string(wave));
      g.sfx("goal");
      if (win.is_object() && win.contains("waves") && cleared >= win["waves"].get<int>()) return won(g, "ALL WAVES CLEARED");
      json nx = entry(spec, wave + 1, hp_mult);
      if (nx.is_null()) {
        if (spec.value("repeat", false)) state = "wait", wave = 0, armed = false; // an event raid: the next night, the next flag
        else state = "done";
      }
    }
  } else if (state == "pause" && t >= num(spec, "pause", 6)) begin(*this, g, m);
  if (win.is_object() && win.contains("survive") && wave > 0 && clock >= win["survive"].get<double>()) won(g, "SURVIVED");
}

std::shared_ptr<Mob> Waves::nearest(glm::vec3 p) const {
  MobP best;
  for (auto& w : live)
    if (MobP c = w.c.lock(); c && c->mode != "dead" && (!best || glm::distance(c->p, p) < glm::distance(best->p, p))) best = c;
  return best;
}

std::string Waves::goal() const {
  const json& win = spec.value("win", json());
  if (state == "won") return "the waves are beaten";
  if (win.is_object() && win.contains("waves")) return "clear " + std::to_string(win["waves"].get<int>()) + " waves (" + std::to_string(cleared) + " cleared)";
  if (win.is_object() && win.contains("survive")) return "survive " + std::to_string((int)(win["survive"].get<double>() - clock)) + " s more of the waves";
  return "";
}

std::string Waves::plan(const std::string& how) const {
  auto secs = [](double s) { return std::to_string((int)ceil(std::max(0.0, s))); };
  std::string s;
  if (state == "wave") s = "wave " + std::to_string(wave) + ", " + std::to_string(queue.size() + live.size()) + " left" + (mood == "rest" ? " (the director rests)" : "");
  else if (state == "pause") s = "wave " + std::to_string(wave) + " cleared, the next in " + secs(num(spec, "pause", 6) - t) + " s";
  else if (state == "wait") s = "the waves start soon";
  else return how;
  return how.empty() ? s : s + ": " + how;
}

void Waves::draw(const Game& g, uint8_t* px, int w, int h) const {
  glm::vec4 white(1), gold(1, 0.85f, 0.35f, 1);
  const json& win = spec.value("win", json());
  std::string a = wave == 0 ? "" : "WAVE " + std::to_string(wave) + (win.is_object() && win.contains("waves") ? "/" + std::to_string(win["waves"].get<int>()) : "");
  std::string b = state == "wave" ? std::to_string(queue.size() + live.size()) + " LEFT"
                  : state == "pause" ? "NEXT IN " + std::to_string((int)ceil(std::max(0.0, num(spec, "pause", 6) - t)))
                                     : "";
  if (win.is_object() && win.contains("survive") && wave > 0 && state != "won") {
    int left = std::max(0, (int)ceil(win["survive"].get<double>() - clock));
    b += (b.empty() ? "" : "  ") + std::to_string(left / 60) + ":" + (left % 60 < 10 ? "0" : "") + std::to_string(left % 60);
  }
  if (!a.empty()) hud_put_text(px, w, h, 8, w - 4 - hud_text_w(8, a), 3, white, a, 2);
  if (!b.empty()) hud_put_text(px, w, h, 8, w - 4 - hud_text_w(8, b), 14, white, b, 2);
  if (banner > 0 && !said.empty()) hud_put_text(px, w, h, 16, floorf((w - hud_text_w(16, said)) / 2), floorf(h * 0.3f), gold, said, 3);
}

// ---------- a live rebuild keeps the moment ----------
json Waves::save(const Game& g) const {
  json idx = json::array();
  const std::vector<MobP>& all = mobs_of(const_cast<Game&>(g))->live; // waves exist only with a world's creatures
  for (auto& w : live) {
    auto it = std::find(all.begin(), all.end(), w.c.lock());
    idx.push_back({w.kind, it == all.end() ? -1 : (int)(it - all.begin())});
  }
  return {{"state", state}, {"n", {wave, cleared, killed, last_hp, (int)point}}, {"t", {t, clock, gap, banner, mood_t, intensity, hp_mult}},
          {"mood", mood}, {"said", said}, {"armed", armed}, {"queue", queue}, {"live", idx}};
}

void Waves::load(Game& g, const json& j) {
  state = j["state"], mood = j["mood"], said = j["said"], armed = j["armed"];
  wave = j["n"][0], cleared = j["n"][1], killed = j["n"][2], last_hp = j["n"][3], point = j["n"][4].get<int>();
  t = j["t"][0], clock = j["t"][1], gap = j["t"][2], banner = j["t"][3], mood_t = j["t"][4], intensity = j["t"][5], hp_mult = j["t"][6];
  queue = j["queue"].get<std::vector<std::string>>();
  live.clear();
  Mobs* m = mobs_of(g);
  for (auto& x : j["live"]) { // one not found again comes back in the queue
    int i = x[1];
    if (m && i >= 0 && i < (int)m->live.size()) live.push_back({m->live[i], x[0]});
    else queue.push_back(x[0]);
  }
}
