#include "extras_a.h"
#include <algorithm>
#include <cmath>
namespace Extras {
static const J NIL = J::object();
static std::string S(const J& j, const char* k, const std::string& d = "") { return j.is_object() && j.contains(k) && j[k].is_string() ? j[k].get<std::string>() : d; }
static double N(const J& j, const char* k, double d) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<double>() : d; }
static const J& sub(const J& r, const char* k) { return r.is_object() && r.contains(k) ? r[k] : NIL; }

Select select_load(const J& r) {
  Select s; const J& c = sub(r, "select");
  if (c.contains("heroes")) for (auto& h : c["heroes"]) s.heroes.push_back(h.get<std::string>());
  s.at = std::clamp((int)N(c, "pick", 0), 0, std::max(0, (int)s.heroes.size() - 1)); return s;
}
void select_move(Select& s, int d) { int n = (int)s.heroes.size(); if (n) s.at = ((s.at + d) % n + n) % n; }
std::string select_pick(const Select& s) { return s.heroes.empty() ? "" : s.heroes[s.at]; }

double carry_weight(const J& r, const std::map<std::string, int>& bag) {
  const J& c = sub(r, "carry"); double t = 0;
  for (auto& [k, n] : bag) t += n * N(sub(c, "weights"), k.c_str(), N(c, "default", 1));
  return t;
}
bool carry_can_take(const J& r, const std::map<std::string, int>& bag, const std::string& item, int n) {
  const J& c = sub(r, "carry"); if (!c.contains("limit")) return true;
  return carry_weight(r, bag) + n * N(sub(c, "weights"), item.c_str(), N(c, "default", 1)) <= N(c, "limit", 1e9);
}
double carry_speed(const J& r, const std::map<std::string, int>& bag) {
  const J& c = sub(r, "carry"); return c.contains("limit") && carry_weight(r, bag) > N(c, "limit", 1e9) ? N(c, "slow", 0.5) : 1;
}

void replay_rec(Replay& p, float t, float x, float z) { p.t.push_back(t), p.x.push_back(x), p.z.push_back(z); }
bool replay_at(const Replay& p, float t, float& x, float& z) {
  if (p.t.empty() || t < p.t.front() || t > p.t.back()) return false;
  if (p.t.size() == 1) return x = p.x[0], z = p.z[0], true;
  size_t i = std::clamp<size_t>(std::upper_bound(p.t.begin(), p.t.end(), t) - p.t.begin(), 1, p.t.size() - 1);
  float u = (t - p.t[i - 1]) / std::max(1e-6f, p.t[i] - p.t[i - 1]);
  x = p.x[i - 1] + (p.x[i] - p.x[i - 1]) * u, z = p.z[i - 1] + (p.z[i] - p.z[i - 1]) * u; return true;
}

std::string custom_cycle(const J& r, Custom& c, const std::string& slot, int d) {
  const J& s = sub(sub(r, "customise"), "slots"); if (!s.contains(slot) || s[slot].empty()) return "";
  int n = (int)s[slot].size(); int& i = c.at[slot]; i = ((i + d) % n + n) % n; return s[slot][i].get<std::string>();
}

int board_roll(Xr& x, int sides) { return 1 + std::min(sides - 1, (int)(x.next() * sides)); }
std::string board_move(const J& r, Board& b, int steps) {
  const J& sp = sub(sub(r, "dice_board"), "spaces"); int n = sp.is_array() ? (int)sp.size() : 0; if (!n) return "";
  if (b.skip > 0) return b.skip--, "skipped";
  int p = b.pos + steps; b.laps += p / n; b.pos = p % n;
  std::string e = S(sp[b.pos], "effect"); int k = (int)N(sp[b.pos], "n", 1);
  if (e == "forward") b.pos = (b.pos + k) % n; else if (e == "back") b.pos = ((b.pos - k) % n + n) % n; else if (e == "skip") b.skip = k;
  return e;
}

double damage_mult(const J& r, const std::string& cr, const std::string& kind) {
  return N(sub(sub(sub(r, "damage_types"), "table"), cr.c_str()), kind.c_str(), 1.0);
}

bool breed(const J& r, Xr& x, const std::string& a, const std::string& b, Baby& o) {
  if (!r.contains("breeding") || a.empty() || b.empty()) return false;
  o = Baby(); o.kind = x.next() < N(r["breeding"], "baby", 0.5) ? a : b; return true;
}
void baby_grow(const J& r, Baby& b, double dt) { b.age += dt; if (b.age >= N(sub(r, "breeding"), "grow_s", 60)) b.adult = true; }

void ping_add(const J& r, std::vector<Ping>& v, float x, float z, float now, const std::string& who) {
  if (!r.contains("pings")) return;
  v.push_back({x, z, now, who});
  while (v.size() > (size_t)N(r["pings"], "max", 4)) v.erase(v.begin());
}
void ping_tick(const J& r, std::vector<Ping>& v, float now) {
  float ttl = (float)N(sub(r, "pings"), "ttl", 8);
  v.erase(std::remove_if(v.begin(), v.end(), [&](const Ping& p) { return now - p.t > ttl; }), v.end());
}

std::string tr(const J& r, const std::string& lang, const std::string& key) {
  const J& t = sub(sub(r, "language"), "text");
  for (const std::string& l : {lang, S(sub(r, "language"), "default", "en")}) if (t.contains(l) && t[l].contains(key)) return t[l][key].get<std::string>();
  return key;
}
void sub_say(Subs& s, const std::string& text, float now, float for_s) { s.q.push_back({text, now + for_s}); }
std::string sub_now(Subs& s, float now) {
  s.q.erase(std::remove_if(s.q.begin(), s.q.end(), [&](auto& e) { return e.second <= now; }), s.q.end());
  return s.q.empty() ? "" : s.q.front().first;
}

int evolve_form(const J& r, int lv) {
  const J& f = sub(sub(r, "evolve"), "forms"); int best = -1;
  for (int i = 0; f.is_array() && i < (int)f.size(); i++) if (lv >= N(f[i], "at", 1e9)) best = i;
  return best;
}
double evolve_mult(const J& r, int lv) { int i = evolve_form(r, lv); return i < 0 ? 1 : N(r["evolve"]["forms"][i], "mult", 1); }

std::string gacha_pull(const J& r, Gacha& g, Xr& x) {
  const J& c = sub(r, "gacha"); const J& p = sub(c, "prizes"); if (!p.is_array() || p.empty()) return "";
  std::string top = S(c, "pity_prize", S(p.back(), "id")); int pity = (int)N(c, "pity", 0);
  if (pity && g.misses + 1 >= pity) return g.misses = 0, top;
  double tot = 0; for (auto& q : p) tot += N(q, "weight", 1);
  double v = x.next() * tot; std::string id = S(p.back(), "id");
  for (auto& q : p) { v -= N(q, "weight", 1); if (v < 0) { id = S(q, "id"); break; } }
  g.misses = id == top ? 0 : g.misses + 1; return id;
}

double vehicle_crash(const J& r, Wreck& w, double speed) {
  const J& c = sub(r, "vehicle_damage"); if (!r.contains("vehicle_damage") || speed < N(c, "min_speed", 5)) return 0;
  double d = std::min(w.hp, speed * N(c, "per_speed", 2)); w.hp -= d; return d;
}
double vehicle_speed_cap(const J& r, const Wreck& w, double top) {
  if (!r.contains("vehicle_damage")) return top;
  const J& c = sub(r, "vehicle_damage"); if (w.hp <= 0) return 0;
  return top * (1 - (1 - N(c, "slow", 0.5)) * (1 - w.hp / N(c, "hp", 100)));
}

bool wear_equip(const J& r, Wear& w, const std::string& slot, const std::string& item) {
  if (!sub(sub(sub(r, "wardrobe"), "slots"), slot.c_str()).contains(item)) return false; w.on[slot] = item; return true;
}
std::string wear_part(const J& r, const Wear& w, const std::string& slot) {
  auto it = w.on.find(slot); return it == w.on.end() ? "" : S(sub(sub(sub(r, "wardrobe"), "slots"), slot.c_str()), it->second.c_str());
}

Bracket bracket_make(const J& r) {
  Bracket b; const J& c = sub(r, "bracket");
  if (c.contains("entrants")) for (auto& n : c["entrants"]) b.cur.push_back(n.get<std::string>());
  for (auto& n : b.cur) b.points[n] = 0;
  return b;
}
bool bracket_result(Bracket& b, const std::string& w, const std::string& l) {
  auto iw = std::find(b.cur.begin(), b.cur.end(), w), il = std::find(b.cur.begin(), b.cur.end(), l);
  if (iw == b.cur.end() || il == b.cur.end() || iw == il) return false;
  int a = (int)(iw - b.cur.begin()), c = (int)(il - b.cur.begin()); if (a / 2 != c / 2) return false;
  b.points[w] += 3, b.played++, b.nxt.push_back(w);
  b.cur.erase(b.cur.begin() + std::max(a, c)), b.cur.erase(b.cur.begin() + std::min(a, c));
  if (b.cur.size() == 1 && !b.nxt.empty()) b.nxt.push_back(b.cur[0]), b.cur.clear(); // odd one out gets a bye
  if (b.cur.empty()) b.cur.swap(b.nxt);
  return true;
}
std::string bracket_champion(const Bracket& b) { return b.played && b.cur.size() == 1 && b.nxt.empty() ? b.cur[0] : ""; }

Filter filter_for(const J& r, const std::string& st) {
  Filter f; const J& c = sub(sub(r, "filters"), st.c_str());
  if (c.contains("tint")) for (int i = 0; i < 3; i++) f.tint[i] = c["tint"][i].get<float>();
  f.noise = (float)N(c, "noise", 0), f.blur = (float)N(c, "blur", 0); return f;
}
// per pixel, on a copy of the frame the caller already read for the screen (not a GL read-back here)
void filter_apply(const Filter& f, uint8_t* p, int w, int h, uint32_t seed) {
  Xr x(seed);
  if (f.blur > 0) for (int y = 0; y < h; y++) for (int i = 1; i < w; i++) for (int c = 0; c < 3; c++)
    p[(y * w + i) * 4 + c] = (uint8_t)(p[(y * w + i) * 4 + c] * (1 - f.blur) + p[(y * w + i - 1) * 4 + c] * f.blur);
  for (int i = 0; i < w * h; i++) {
    float n = f.noise ? (float)(x.next() - 0.5) * 255 * f.noise : 0;
    for (int c = 0; c < 3; c++) p[i * 4 + c] = (uint8_t)std::clamp(p[i * 4 + c] * f.tint[c] + n, 0.f, 255.f);
  }
}
}
