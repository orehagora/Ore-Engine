#include "rhythm.h"
#include "game.h"
#include "gd.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
using nlohmann::json;

// ---------- rules ----------
static uint32_t roll(uint32_t& s, uint32_t n) {
  s ^= s << 13, s ^= s >> 17, s ^= s << 5; // xorshift32: the same seed, the same chart
  return n ? s % n : 0;
}

std::vector<RNote> Rhythm::generate(uint32_t seed, double bpm, int beats, int lanes, double density, double chords) {
  std::vector<RNote> out;
  uint32_t s = seed * 2654435761u + 1;
  double slot = 30.0 / std::max(1.0, bpm); // an eighth beat
  for (int i = 0; i < beats * 2; i++) {
    if (roll(s, 1000) >= density * 1000) continue;
    int lane = (int)roll(s, lanes);
    out.push_back({(i + 1) * slot, lane, 0}); // from beat 0.5: the first slot after the count-in
    if (lanes > 1 && roll(s, 1000) < chords * 1000) out.push_back({(i + 1) * slot, (lane + 1 + (int)roll(s, lanes - 1)) % lanes, 0});
  }
  return out;
}

void Rhythm::make(RhythmState& r, const json& spec_in, const json& song) {
  json spec = spec_in.is_object() ? spec_in : json::object();
  json s = spec;
  for (auto& [k, v] : song.items()) s[k] = v;
  r = RhythmState();
  r.spec = spec;
  r.lanes = std::clamp(s.value("lanes", 4), 2, 6);
  double bpm = s.value("tempo", 120.0);
  r.lead = s.value("lead", 1.5), r.fail = s.value("fail", true);
  r.rng = (uint32_t)s.value("seed", 1) * 2654435761u + 7;
  for (int i = 0; i < 3; i++) r.win[i] = s.value("windows", json::object()).value(std::vector<const char*>{"perfect", "great", "good"}[i], r.win[i]);
  for (int i = 0; i < 3; i++) r.pts[2 - i] = s.value("points", json::object()).value(std::vector<const char*>{"perfect", "great", "good"}[i], r.pts[2 - i]);
  json l = s.value("life", json::object());
  r.life = l.value("start", 0.5), r.dlife[2] = l.value("perfect", 0.02), r.dlife[1] = l.value("great", 0.01), r.dlife[0] = l.value("good", 0.0), r.dlife[3] = l.value("miss", -0.06);
  if (s.contains("chart") && s["chart"].is_array())
    for (auto& n : s["chart"]) r.notes.push_back({n[0].get<double>() * 60.0 / bpm, std::clamp(n[1].get<int>(), 0, r.lanes - 1), 0});
  else r.notes = generate((uint32_t)s.value("seed", 1), bpm, s.value("beats", 32), r.lanes, s.value("density", 0.6), s.value("chords", 0.1));
  std::stable_sort(r.notes.begin(), r.notes.end(), [](const RNote& a, const RNote& b) { return a.time < b.time; });
  r.end = (r.notes.empty() ? 0 : r.notes.back().time) + 1.0;
  r.t = -r.lead;
  r.song_name = s.value("called", s.value("id", ""));
}

int Rhythm::press(RhythmState& r, int lane) {
  if (r.over) return -1;
  for (int i = r.from; i < (int)r.notes.size() && r.notes[i].time <= r.t + r.win[2]; i++) {
    RNote& n = r.notes[i];
    if (n.state || n.lane != lane || fabs(n.time - r.t) > r.win[2]) continue;
    double d = fabs(n.time - r.t);
    int j = d <= r.win[0] ? 2 : d <= r.win[1] ? 1 : 0;
    n.state = 1, r.combo++, r.maxcombo = std::max(r.maxcombo, r.combo), r.counts[j]++, r.last = j;
    r.score += r.pts[j] * std::min(4, 1 + r.combo / 10);
    r.life = std::clamp(r.life + r.dlife[j], 0.0, 1.0);
    r.lamp[lane] = 0.12;
    return j;
  }
  return -1;
}

void Rhythm::advance(RhythmState& r, double dt) {
  if (r.over) return;
  r.t += dt;
  for (int i = r.from; i < (int)r.notes.size() && r.notes[i].time + r.win[2] < r.t; i++)
    if (!r.notes[i].state) r.notes[i].state = 2, r.combo = 0, r.counts[3]++, r.last = 3, r.life = std::clamp(r.life + r.dlife[3], 0.0, 1.0);
  while (r.from < (int)r.notes.size() && r.notes[r.from].state) r.from++;
  for (double& x : r.lamp) x = std::max(0.0, x - dt);
  if ((r.fail && r.life <= 0) || r.t > r.end) r.over = true;
}

int Rhythm::judged(const RhythmState& r) { return r.counts[0] + r.counts[1] + r.counts[2] + r.counts[3]; }
double Rhythm::accuracy(const RhythmState& r) { return r.notes.empty() ? 0 : (r.counts[2] + 0.8 * r.counts[1] + 0.5 * r.counts[0]) / r.notes.size(); }
int Rhythm::rank(const RhythmState& r) { double a = accuracy(r); return a >= 0.95 ? 3 : a >= 0.85 ? 2 : a >= 0.7 ? 1 : 0; }

// ---------- on the ui screen ----------
namespace {
RhythmState* st(const Game& g) {
  if (!g.ui) return nullptr;
  auto it = g.ui->mods.find("rhythm");
  return it == g.ui->mods.end() ? nullptr : static_cast<RhythmState*>(it->second.get());
}

void sync(Game& g, const RhythmState& r) {
  auto put = [&](const char* k, double v) { if (Ui::value(g, k) != v) Ui::set(g, k, v); };
  put("score", r.score), put("combo", r.combo), put("maxcombo", r.maxcombo), put("perfect", r.counts[2]), put("great", r.counts[1]), put("good", r.counts[0]);
  put("misses", r.counts[3]), put("hits", r.counts[0] + r.counts[1] + r.counts[2]), put("life", floor(r.life * 100)), put("accuracy", floor(Rhythm::accuracy(r) * 100));
  put("rank", Rhythm::rank(r)), put("notes", (double)r.notes.size());
}

const int KEYS[6][2] = {{SDL_SCANCODE_LEFT, SDL_SCANCODE_A}, {SDL_SCANCODE_DOWN, SDL_SCANCODE_S}, {SDL_SCANCODE_UP, SDL_SCANCODE_W}, {SDL_SCANCODE_RIGHT, SDL_SCANCODE_D}, {SDL_SCANCODE_SPACE, SDL_SCANCODE_SPACE}, {SDL_SCANCODE_Z, SDL_SCANCODE_Z}};

uint32_t hash(uint32_t i, uint32_t s) { i = (i + s) * 2654435761u; i ^= i >> 15; i *= 2246822519u; return i ^ (i >> 13); }

void bot(Game& g, RhythmState& r) {
  json b = r.spec.value("bot", json::object());
  double jit = b.value("jitter", 0.03), skip = b.value("miss", 0.04);
  int next = -1;
  for (int i = r.from; i < (int)r.notes.size() && r.notes[i].time <= r.t + r.lead; i++) {
    RNote& n = r.notes[i];
    if (n.state) continue;
    bool skipped = (hash(i, r.rng) % 1000) / 1000.0 < skip;
    double at = n.time + ((hash(i, r.rng + 1) % 1000) / 500.0 - 1) * jit;
    if (skipped) continue;
    if (next < 0) next = i;
    if (r.t >= at) Rhythm::press(r, n.lane);
  }
  char t[96];
  if (next >= 0) snprintf(t, sizeof t, "hit the note in lane %d in %.1f s", r.notes[next].lane + 1, std::max(0.0, r.notes[next].time - r.t));
  else snprintf(t, sizeof t, "wait for the next note");
  g.ui->why = t;
}

void step(Game& g, float dt) {
  RhythmState* r = st(g);
  if (!r || r->over) return;
  if (g.ai) bot(g, *r);
  else if (g.keys && !g.typing)
    for (int i = 0; i < r->lanes; i++) {
      bool n = g.keys[KEYS[i][0]] || g.keys[KEYS[i][1]];
      if (n && !r->held[i]) Rhythm::press(*r, i);
      r->held[i] = n;
    }
  Rhythm::advance(*r, dt);
  sync(g, *r);
  if (r->over) Ui::act(g, r->life > 0 || !r->fail ? "win" : "lose");
}

const glm::vec4 PAL[6] = {{0.9f, 0.3f, 0.3f, 1}, {0.3f, 0.7f, 0.95f, 1}, {0.4f, 0.85f, 0.4f, 1}, {0.95f, 0.8f, 0.25f, 1}, {0.75f, 0.45f, 0.9f, 1}, {0.95f, 0.55f, 0.2f, 1}};

void draw(const Game& g, UiCanvas& cv) {
  const RhythmState* rp = st(g);
  if (!rp) return;
  const RhythmState& r = *rp;
  float lw = 22, x0 = floorf((cv.w - r.lanes * lw) / 2), top = 6, hit = (float)cv.h - 36;
  Ui::fill(cv, x0 - 1, top, r.lanes * lw + 2, hit - top + 14, {0.04f, 0.04f, 0.07f, 0.95f});
  for (int l = 0; l <= r.lanes; l++) Ui::fill(cv, x0 + l * lw - (l == r.lanes ? 1 : 0), top, 1, hit - top + 14, {0.3f, 0.3f, 0.4f, 1});
  for (int i = r.from; i < (int)r.notes.size() && r.notes[i].time <= r.t + r.lead + 0.05; i++) {
    const RNote& n = r.notes[i];
    if (n.state == 1) continue;
    float y = hit - (float)((n.time - r.t) / r.lead) * (hit - top);
    Ui::fill(cv, x0 + n.lane * lw + 2, y - 3, lw - 4, 6, n.state == 2 ? glm::vec4(0.35f, 0.35f, 0.38f, 1) : PAL[n.lane]);
  }
  for (int l = 0; l < r.lanes; l++) {
    glm::vec4 c = PAL[l];
    c.a = r.lamp[l] > 0 ? 1.0f : 0.45f;
    Ui::fill(cv, x0 + l * lw + 2, hit - 1, lw - 4, 3, glm::vec4(1, 1, 1, 0.9f));
    Ui::fill(cv, x0 + l * lw + 2, hit + 3, lw - 4, 6, c);
  }
  static const char* J[4] = {"GOOD", "GREAT", "PERFECT", "MISS"};
  if (r.last >= 0) Ui::text(cv, x0, hit - 40, J[r.last], r.last == 3 ? glm::vec4(0.9f, 0.3f, 0.3f, 1) : glm::vec4(1, 0.9f, 0.4f, 1), 8, 1, r.lanes * lw);
  if (r.combo > 1) Ui::text(cv, x0, hit - 28, std::to_string(r.combo) + " COMBO", glm::vec4(1), 8, 1, r.lanes * lw);
  Ui::text(cv, 6, 8, "SCORE");
  Ui::text(cv, 6, 20, Ui::num(r.score));
  if (!r.song_name.empty()) Ui::text(cv, 6, 36, r.song_name, glm::vec4(0.8f, 0.8f, 0.6f, 1));
  Ui::bar(cv, 6, (float)cv.h - 12, 70, 6, (float)r.life, r.life < 0.25 ? glm::vec4(0.9f, 0.25f, 0.2f, 1) : glm::vec4(0.35f, 0.8f, 0.4f, 1), "LIFE");
  Ui::text(cv, 6, 56, std::to_string((int)(Rhythm::accuracy(r) * 100)) + "%");
}

void pick_song(Game& g, int i) {
  RhythmState* r = st(g);
  json songs = g.rec["rhythm"].value("songs", json::array());
  if (!r || i < 0 || i >= (int)songs.size()) return;
  Rhythm::make(*r, g.rec["rhythm"], songs[i]);
  r->song = i;
  sync(g, *r);
  Ui::close(g);
}

void load(Game& g) {
  if (!g.rec.contains("rhythm") || !g.rec["rhythm"].is_object() || !g.ui) return;
  auto r = std::make_shared<RhythmState>();
  json songs = g.rec["rhythm"].value("songs", json::array());
  Rhythm::make(*r, g.rec["rhythm"], songs.empty() ? json::object() : songs[0]);
  g.ui->goal = "Goal: hit every note in time";
  g.ui->mods["rhythm"] = r;
  sync(g, *r);
  if (songs.size() > 1) { // song select: the chart waits (no step runs while a panel is open)
    UiPanel p;
    p.title = "SELECT SONG";
    for (auto& s : songs) p.items.push_back({s.value("called", s.value("id", "SONG")), std::to_string((int)s.value("tempo", g.rec["rhythm"].value("tempo", 120.0))) + " BPM"});
    p.pick = pick_song;
    p.bot = [](Game& g, std::string& why) { // the slowest song: the surest win
      json songs = g.rec["rhythm"].value("songs", json::array());
      int best = 0;
      for (int i = 1; i < (int)songs.size(); i++)
        if (songs[i].value("tempo", 999.0) < songs[best].value("tempo", 999.0)) best = i;
      why = "pick " + songs[best].value("called", songs[best].value("id", "a song")) + ", the slowest";
      return best;
    };
    Ui::open(g, p);
  }
}

struct Reg {
  Reg() {
    Ui::mod({load, step, draw});
    Ui::verb("rhythm", [](Game& g, const std::vector<std::string>& w) { // rhythm hit <lane 1..>
      if (RhythmState* r = st(g); r && w.size() > 2 && w[1] == "hit") Rhythm::press(*r, atoi(w[2].c_str()) - 1), sync(g, *r);
    });
  }
} reg;
} // namespace
