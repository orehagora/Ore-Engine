#include "extras_c.h"
#include <algorithm>
#include <cmath>
namespace Xc {
static double num(const json& c, const char* k, double d) { return c.is_object() && c.contains(k) && c[k].is_number() ? c[k].get<double>() : d; }

int Spectate::next(const std::vector<bool>& alive, int cur, int dir) {
  int n = (int)alive.size();
  for (int i = 1; i <= n; i++) { int j = ((cur + dir * i) % n + n) % n; if (alive[j]) return j; }
  return -1;
}
void Spectate::free_move(float p[3], const float d[3], double dt, const json& cfg) { double s = num(cfg, "free_speed", 8); for (int i = 0; i < 3; i++) p[i] += (float)(d[i] * s * dt); }

std::string brew(const json& cfg, std::vector<std::string> items) {
  std::sort(items.begin(), items.end());
  for (auto& r : cfg.value("recipes", json::array())) {
    auto in = r.value("in", std::vector<std::string>{}); std::sort(in.begin(), in.end());
    if (in == items) return r.value("out", "");
  }
  return "";
}

int tally(const std::vector<int>& b, int n) {
  std::vector<int> c(std::max(n, 0), 0); int best = -1, top = 0; bool tie = false;
  for (int v : b) if (v >= 0 && v < n) c[v]++;
  for (int i = 0; i < n; i++) { if (c[i] > top) top = c[i], best = i, tie = false; else if (c[i] == top && top > 0) tie = true; }
  return tie ? -1 : best;
}
std::vector<int> ai_ballots(const std::vector<double>& s, const std::vector<int>& voters) {
  std::vector<int> out;
  for (int v : voters) { int best = -1; for (int i = 0; i < (int)s.size(); i++) if (i != v && (best < 0 || s[i] > s[best])) best = i; out.push_back(best); }
  return out;
}

bool Summons::cast(const std::string& n) {
  if (!cfg.contains(n) || cd[n] > 0) return false;
  left[n] = num(cfg[n], "time", 10), cd[n] = num(cfg[n], "cooldown", 20); return true;
}
void Summons::step(double dt) { for (auto& [k, v] : left) v = std::max(0.0, v - dt); for (auto& [k, v] : cd) v = std::max(0.0, v - dt); }
int Summons::count(const std::string& n) const { auto i = left.find(n); return i != left.end() && i->second > 0 ? (int)num(cfg.value(n, json::object()), "count", 1) : 0; }

Pet::Pet(const json& c) : cfg(c) { for (auto n : {"hunger", "clean", "fun"}) need[n] = 1; }
void Pet::step(double dt) {
  json d = cfg.value("decay", json{{"hunger", 0.02}, {"clean", 0.01}, {"fun", 0.015}});
  bool zero = false;
  for (auto& [k, v] : need) { v = std::max(0.0, v - num(d, k.c_str(), 0.01) * dt); zero |= v <= 0; }
  if (zero) { since += dt; double hs = num(cfg, "hurt_s", 1); while (since >= hs) since -= hs, health = std::max(0.0, health - 0.05); } else since = 0;
}
void Pet::care(const std::string& n, double a) { if (need.count(n)) need[n] = std::min(1.0, need[n] + a); }
std::string Pet::mood() const { if (health <= 0) return "sick"; double m = 1; for (auto& [k, v] : need) m = std::min(m, v); return m < 0.2 ? "unhappy" : m < 0.6 ? "ok" : "happy"; }

Heat::Heat(const json& c) { rate = num(c, "rate", rate), cool = num(c, "cool", cool), resume = num(c, "resume", resume); }
bool Heat::fire() { if (locked) return false; heat = std::min(1.0, heat + rate); if (heat >= 1) locked = true; return true; }
void Heat::step(double dt) { heat = std::max(0.0, heat - cool * dt); if (locked && heat <= resume) locked = false; }

Quiz::Quiz(const json& c) : qs(c.value("questions", json::array())) {}
bool Quiz::done() const { return at >= (int)qs.size(); }
bool Quiz::answer(int ch) { if (done()) return false; bool ok = qs[at].value("answer", -1) == ch; (ok ? right : wrong)++, at++; return ok; }
bool Quiz::answer(const std::string& t) {
  if (done()) return false;
  auto low = [](std::string s) { for (auto& c : s) c = (char)tolower((unsigned char)c); return s; };
  bool ok = low(qs[at].value("text", "\x01")) == low(t); (ok ? right : wrong)++, at++; return ok;
}

Beam::Beam(const json& c) : g(c.value("grid", std::vector<std::string>{})) { auto t = c.value("target", std::vector<int>{-1, -1}); tx = t[0], ty = t[1]; }
void Beam::turn(int x, int y) { if (y >= 0 && y < (int)g.size() && x >= 0 && x < (int)g[y].size()) { char& c = g[y][x]; if (c == '/') c = '\\'; else if (c == '\\') c = '/'; } }
std::vector<std::pair<int, int>> Beam::trace() const {
  std::vector<std::pair<int, int>> out; int x = -1, y = -1, dx = 0, dy = 0;
  for (int j = 0; j < (int)g.size(); j++) for (int i = 0; i < (int)g[j].size(); i++) { char c = g[j][i]; if (c == '>') x = i, y = j, dx = 1, dy = 0; if (c == '<') x = i, y = j, dx = -1, dy = 0; if (c == '^') x = i, y = j, dx = 0, dy = -1; if (c == 'v') x = i, y = j, dx = 0, dy = 1; }
  for (int s = 0; x >= 0 && s < 1000; s++) {
    x += dx, y += dy;
    if (y < 0 || y >= (int)g.size() || x < 0 || x >= (int)g[y].size() || g[y][x] == '#') break;
    out.push_back({x, y});
    if (g[y][x] == '/') { int t = dx; dx = -dy, dy = -t; } else if (g[y][x] == '\\') { int t = dx; dx = dy, dy = t; }
  }
  return out;
}
bool Beam::hits() const { for (auto& p : trace()) if (p.first == tx && p.second == ty) return true; return false; }

void Suit::wear(const std::string& n) { name = n; hits = (int)num(cfg.value(n, json::object()), "hits", 1); time = num(cfg.value(n, json::object()), "time", 0); }
bool Suit::hit() { if (name.empty()) return false; if (--hits <= 0) name.clear(); return true; } // true: the suit took it
void Suit::step(double dt) { if (!name.empty() && time > 0 && (time -= dt) <= 0) name.clear(); }

Sit::Sit(const json& c) { radius = num(c, "radius", radius); }
bool Sit::sit(const std::vector<std::array<float, 3>>& seats, const float p[3]) {
  double best = radius * radius; seat = -1;
  for (int i = 0; i < (int)seats.size(); i++) { double d = 0; for (int k = 0; k < 3; k++) d += (seats[i][k] - p[k]) * (seats[i][k] - p[k]); if (d <= best) best = d, seat = i; }
  return seat >= 0;
}
void Sit::stand() { seat = -1; }

Bribe::Bribe(const json& c) { base = num(c, "base", base), per_heat = num(c, "per_heat", per_heat), chance = num(c, "chance", chance); }
double Bribe::cost(double heat) const { return base + per_heat * heat; }
bool Bribe::pay(double& wallet, double& heat, Lcg& rng) const {
  double c = cost(heat); if (wallet < c) return false;
  wallet -= c; if (rng.r() < chance) { heat = 0; return true; } return false;
}

Instrument::Instrument(const json& c) : songs(c.value("songs", json::array())) {}
std::string Instrument::play(char n) {
  buf += n; if (buf.size() > 16) buf.erase(0, buf.size() - 16);
  for (auto& s : songs) { std::string w = s.value("notes", ""); if (!w.empty() && buf.size() >= w.size() && buf.compare(buf.size() - w.size(), w.size(), w) == 0) { buf.clear(); return s.value("name", ""); } }
  return "";
}

Dual::Dual(const json& c) { if (c.contains("cooldown")) cd[0] = c["cooldown"][0], cd[1] = c["cooldown"][1]; }
bool Dual::fire(int h) { if (t[h] > 0) return false; t[h] = cd[h]; return true; }
void Dual::step(double dt) { for (double& x : t) x = std::max(0.0, x - dt); }
int Dual::fire_both() { return (int)fire(0) + (int)fire(1); }

Maze::Maze(int W, int H, unsigned seed) : w(W), h(H), open(W * H * 2, 0) {
  Lcg r(seed); std::vector<char> seen(W * H, 0); std::vector<int> st{0}; seen[0] = 1;
  while (!st.empty()) {
    int c = st.back(), x = c % w, y = c / w; int cand[4], n = 0;
    if (x + 1 < w && !seen[c + 1]) cand[n++] = 0;
    if (y + 1 < h && !seen[c + w]) cand[n++] = 1;
    if (x > 0 && !seen[c - 1]) cand[n++] = 2;
    if (y > 0 && !seen[c - w]) cand[n++] = 3;
    if (!n) { st.pop_back(); continue; }
    int d = cand[(int)(r.r() * n) % n], nc = c;
    if (d == 0) open[c * 2] = 1, nc = c + 1; else if (d == 1) open[c * 2 + 1] = 1, nc = c + w;
    else if (d == 2) open[(c - 1) * 2] = 1, nc = c - 1; else open[(c - w) * 2 + 1] = 1, nc = c - w;
    seen[nc] = 1, st.push_back(nc);
  }
}
bool Maze::linked(int x, int y, int d) const {
  if (d == 0) return x + 1 < w && open[(y * w + x) * 2];
  if (d == 1) return y + 1 < h && open[(y * w + x) * 2 + 1];
  if (d == 2) return x > 0 && open[(y * w + x - 1) * 2];
  return y > 0 && open[((y - 1) * w + x) * 2 + 1];
}
bool Maze::solvable() const {
  std::vector<char> seen(w * h, 0); std::vector<int> q{0}; seen[0] = 1; const int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
  for (size_t i = 0; i < q.size(); i++) for (int d = 0; d < 4; d++) { int x = q[i] % w, y = q[i] / w; if (linked(x, y, d)) { int n = (y + dy[d]) * w + x + dx[d]; if (!seen[n]) seen[n] = 1, q.push_back(n); } }
  return seen[w * h - 1] && (int)q.size() == w * h;
}

CodeLock::CodeLock(const json& c) { code = c.value("code", "1234"), tries = (int)num(c, "tries", 3), lock_s = num(c, "lock_s", 10); }
void CodeLock::digit(char d) {
  if (open || locked > 0) return;
  typed += d; if (typed.size() < code.size()) return;
  if (typed == code) open = true; else if (++wrong >= tries) locked = lock_s, wrong = 0;
  typed.clear();
}
void CodeLock::step(double dt) { locked = std::max(0.0, locked - dt); }
}
