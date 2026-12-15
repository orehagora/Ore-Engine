// extras_c wired into the running Game: make (load_record), tick (play step), act (verbs). See extras_c.h.
#include "extras_c.h"
#include "game.h"
#include "pack.h"
#include "combat.h"
#include "roads.h"
#include "ui_kit.h"
#include "match.h"
#include "ps1.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
namespace Xc {
static double num(const json& c, const char* k, double d) { return c.is_object() && c.contains(k) && c[k].is_number() ? c[k].get<double>() : d; }
static std::string to_up(std::string s) { for (auto& c : s) c = (char)toupper((unsigned char)c); return s; }
static std::vector<std::string> split(const std::string& a) {
  std::vector<std::string> o; size_t i = 0;
  while (i <= a.size()) { size_t j = a.find(',', i); if (j == std::string::npos) j = a.size(); o.push_back(a.substr(i, j - i)); i = j + 1; }
  return o;
}

// The maze laid out from the record: cell (0, 0) round the start, columns along +x, rows along -z (ahead); the exit is
// the far corner's +x side. Same numbers in fill (the walls) and make (the route the auto-player walks).
struct MazeLay { int w, h; float cell, wall, x0, z0, y; unsigned seed; };
static MazeLay maze_lay(const json& rec) {
  const json& c = rec["maze"]; json st = rec.value("start", json{0, 0, 0});
  MazeLay m{std::clamp((int)num(c, "w", 9), 2, 30), std::clamp((int)num(c, "h", 9), 2, 30), (float)num(c, "cell", 4), (float)num(c, "wall", 3), 0, 0, st[1].get<float>(), (unsigned)num(c, "seed", 1)};
  m.x0 = st[0].get<float>() - m.cell / 2, m.z0 = st[2].get<float>() + m.cell / 2;
  return m;
}
static std::array<float, 3> cell_at(const MazeLay& m, int x, int y) { return {m.x0 + (x + 0.5f) * m.cell, m.y, m.z0 - (y + 0.5f) * m.cell}; }
static std::vector<std::array<float, 3>> maze_route(const json& rec) {
  MazeLay L = maze_lay(rec); Maze mz(L.w, L.h, L.seed);
  std::vector<int> from(L.w * L.h, -1), q{0}; from[0] = 0; const int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};
  for (size_t i = 0; i < q.size(); i++) for (int d = 0; d < 4; d++) { int x = q[i] % L.w, y = q[i] / L.w; if (mz.linked(x, y, d)) { int n = (y + dy[d]) * L.w + x + dx[d]; if (from[n] < 0) from[n] = q[i], q.push_back(n); } }
  std::vector<std::array<float, 3>> out;
  for (int c = L.w * L.h - 1;; c = from[c]) { out.insert(out.begin(), cell_at(L, c % L.w, c / L.w)); if (c == 0) break; }
  auto e = cell_at(L, L.w - 1, L.h - 1); e[0] += L.cell * 1.5f; out.push_back(e); // out through the exit
  return out;
}
json fill(json rec) {
  auto box = [&](float x, float y, float z, float sx, float sy, float sz, const char* c) { rec["items"].push_back({{"p", {x, y, z}}, {"s", {sx, sy, sz}}, {"c", c}}); };
  if (!(rec.contains("maze") || rec.contains("sit") || rec.contains("suits"))) return rec; // every other record goes through untouched
  json st = rec.value("start", json{0, 0, 0});
  if (!st.is_array() || st.size() < 3 || !st[0].is_number() || !st[1].is_number() || !st[2].is_number()) st = json{0, 0, 0};
  rec["start"] = st; // maze_lay reads the same
  float sx = st[0].get<float>(), sy = st[1].get<float>(), sz = st[2].get<float>();
  if (!rec.contains("items") || !rec["items"].is_array()) rec["items"] = json::array();
  if (rec.contains("maze") && rec["maze"].is_object()) {
    MazeLay L = maze_lay(rec); Maze mz(L.w, L.h, L.seed); float t = 0.4f, hy = L.y + L.wall / 2, W = L.w * L.cell, H = L.h * L.cell;
    box(L.x0 + W / 2, L.y - 0.25f, L.z0 - H / 2, W + 1, 0.5f, H + 1, "#6a6258"); // its own floor: the maze is flat whatever the ground does
    for (int y = 0; y < L.h; y++) box(L.x0, hy, L.z0 - (y + 0.5f) * L.cell, t, L.wall, L.cell + t, "#8a8070");
    for (int x = 0; x < L.w; x++) box(L.x0 + (x + 0.5f) * L.cell, hy, L.z0, L.cell + t, L.wall, t, "#8a8070");
    for (int y = 0; y < L.h; y++) for (int x = 0; x < L.w; x++) {
      if (!mz.linked(x, y, 0) && !(x == L.w - 1 && y == L.h - 1)) box(L.x0 + (x + 1) * L.cell, hy, L.z0 - (y + 0.5f) * L.cell, t, L.wall, L.cell + t, "#8a8070");
      if (!mz.linked(x, y, 1)) box(L.x0 + (x + 0.5f) * L.cell, hy, L.z0 - (y + 1) * L.cell, L.cell + t, L.wall, t, "#8a8070");
    }
  }
  if (rec.contains("sit") && rec["sit"].is_object()) { // a bench under each seat (one 3 m ahead and 2 m right of the start when none is given)
    if (!rec["sit"].contains("seats")) rec["sit"]["seats"] = json::array({json{sx + 2, sy, sz - 3}});
    for (auto& s : rec["sit"]["seats"]) box(s[0].get<float>(), s[1].get<float>() + 0.22f, s[2].get<float>(), 1.4f, 0.45f, 0.6f, "#7a5a3a"), rec["items"].back()["ghost"] = 1; // walked through: the body sits in it
  }
  if (rec.contains("suits") && rec["suits"].is_object()) { // a stand per suit, walked into to put it on (default places in a row ahead)
    int i = 0;
    for (auto& [n, s] : rec["suits"].items()) {
      if (!s.is_object()) continue;
      if (!s.contains("at")) s["at"] = json{sx - 2 - 2.0f * i, sy, sz - 4};
      i++;
      box(s["at"][0].get<float>(), s["at"][1].get<float>() + 0.5f, s["at"][2].get<float>(), 0.5f, 1, 0.5f, s.value("colour", "#e05020").c_str());
    }
  }
  return rec;
}

std::shared_ptr<XcWorld> make(const json& rec) {
  static const char* keys[] = {"spectate", "brew", "vote", "summons", "pet_care", "overheat", "quiz", "suits", "sit", "bribe", "instrument", "dual_wield", "maze", "code_lock"};
  json c = json::object();
  for (auto k : keys) if (rec.contains(k) && rec[k].is_object()) c[k] = rec[k];
  if (c.empty()) return nullptr;
  auto w = std::make_shared<XcWorld>(); w->cfg = c;
  if (c.contains("overheat")) w->heat = std::make_unique<Heat>(c["overheat"]);
  if (c.contains("summons")) w->sm = std::make_unique<Summons>(), w->sm->cfg = c["summons"];
  if (c.contains("pet_care")) w->pet = std::make_unique<Pet>(c["pet_care"]), w->mood = w->pet->mood();
  if (c.contains("quiz")) w->quiz = std::make_unique<Quiz>(c["quiz"]);
  if (c.contains("beams")) w->beam = std::make_unique<Beam>(c["beams"]);
  if (c.contains("suits")) w->suit = std::make_unique<Suit>(), w->suit->cfg = c["suits"];
  if (c.contains("sit")) w->sit = std::make_unique<Sit>(c["sit"]);
  if (c.contains("bribe")) w->bribe = std::make_unique<Bribe>(c["bribe"]), w->wallet = num(c["bribe"], "wallet", 200), w->wanted = num(c["bribe"], "heat", 1);
  if (c.contains("instrument")) w->instr = std::make_unique<Instrument>(c["instrument"]);
  if (c.contains("dual_wield")) w->dual = std::make_unique<Dual>(c["dual_wield"]);
  if (c.contains("code_lock")) w->lock = std::make_unique<CodeLock>(c["code_lock"]);
  auto p3 = [](const json& a) { return std::array<float, 3>{a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; };
  if (c.contains("sit")) for (auto& s : c["sit"].value("seats", json::array())) w->seats.push_back(p3(s));
  if (c.contains("suits")) for (auto& [n, s] : c["suits"].items()) w->stands.push_back(s.is_object() && s.contains("at") ? p3(s["at"]) : std::array<float, 3>{1e9f, 0, 0});
  if (c.contains("maze")) w->maze_path = maze_route(rec);
  return w;
}

void tick(Game& g, double dt) {
  XcWorld& w = *g.xc;
  if (w.heat) { bool was = w.heat->locked; w.heat->step(dt); if (was && !w.heat->locked) g.happened("overheat", "cooled"); }
  if (w.sm) w.sm->step(dt);
  if (w.pet) { w.pet->step(dt); std::string m = w.pet->mood(); if (m != w.mood) w.mood = m, g.happened("pet_mood", m); }
  if (w.suit) { std::string n = w.suit->name; w.suit->step(dt); if (!n.empty() && w.suit->name.empty()) g.happened("suit", "lost"); }
  if (w.dual) w.dual->step(dt);
  if (w.lock) { w.lock->step(dt); if (w.lock->open && !g.flag("code_open")) g.set_flag("code_open"), g.happened("unlocked", w.lock->code); }
}

std::string act(Game& g, const std::string& v, const std::string& a) {
  if (!g.xc) return "";
  XcWorld& w = *g.xc; std::string r;
  auto ev = [&](const char* e, const std::string& s) { g.happened(e, s); return s; };
  if (v == "brew" && w.cfg.contains("brew")) { // with a pack the inputs leave the bag and the result goes in
    auto in = split(a); r = brew(w.cfg["brew"], in);
    if (r.empty()) return r;
    if (g.pack) {
      std::map<std::string, int> need; for (auto& i : in) need[i]++;
      for (auto& [i, n] : need) if (g.pack->count(i) < n) return "";
      for (auto& [i, n] : need) g.pack->take(i, n);
      g.pack->add(r, 1);
      Ui::pop(g, g.player.position + glm::vec3(0, 2, 0), "+1 " + to_up(g.pack->called(r)), glm::vec4(0.7f, 1, 0.5f, 1), true);
    }
    return ev("brewed", r); }
  if (v == "vote" && w.cfg.contains("vote")) { // every seat is an AI voter; each picks the most suspected of the others
    std::vector<double> s; std::vector<int> voters;
    for (auto& t : split(a)) voters.push_back((int)s.size()), s.push_back(atof(t.c_str()));
    return ev("vote_out", std::to_string(tally(ai_ballots(s, voters), (int)s.size()))); }
  if (v == "cast" && w.sm) return w.sm->cast(a) ? ev("summoned", a) : "";
  if (v == "care" && w.pet) { w.pet->care(a); return w.pet->mood(); }
  if (v == "fire" && w.heat) { bool ok = w.heat->fire(); if (ok && w.heat->locked) g.happened("overheat", "locked"); return ok ? "ok" : ""; }
  if (v == "answer" && w.quiz) { bool ok = !a.empty() && isdigit((unsigned char)a[0]) ? w.quiz->answer(atoi(a.c_str())) : w.quiz->answer(a); return ev("quiz", ok ? "right" : "wrong"); }
  if (v == "turn" && w.beam) { int x = 0, y = 0; sscanf(a.c_str(), "%d,%d", &x, &y); w.beam->turn(x, y); return w.beam->hits() ? ev("beam_hit", a) : "miss"; }
  if (v == "wear" && w.suit) { w.suit->wear(a); return ev("suit", a); }
  if (v == "hit" && w.suit) return w.suit->hit() ? ev("suit", "absorbed") : "";
  if (v == "sit" && w.sit) {
    std::vector<std::array<float, 3>> seats; float p[3] = {g.player.position.x, 0, g.player.position.z}; // on the ground plan: the body's height on a hill does not matter
    for (auto& s : w.cfg["sit"].value("seats", json::array())) seats.push_back({s[0], 0, s[2]});
    return w.sit->sit(seats, p) ? ev("sat", std::to_string(w.sit->seat)) : ""; }
  if (v == "stand" && w.sit) { w.sit->stand(); return "stood"; }
  if (v == "bribe" && w.bribe) { // the pack's wallet when the record has one; the heat is the roads' wanted stars, else the jail's "wanted" flag
    double& m = g.pack ? g.pack->money : w.wallet;
    if (g.roads && g.roads->wanted) w.wanted = g.roads->stars; else if (g.flag("wanted")) w.wanted = std::max(w.wanted, 1.0);
    if (!w.bribe->pay(m, w.wanted, w.rng)) return "";
    if (g.roads) g.roads->heat = 0, g.roads->stars = 0;
    g.set_flag("wanted", false);
    return ev("bribed", "clear"); }
  if (v == "note" && w.instr && !a.empty()) {
    r = w.instr->play(a[0]);
    if (r.empty()) return r;
    g.set_flag("song_" + r), g.happened("song", r);
    for (auto& s : w.instr->songs) // the song's effect: "heal", or any ui action ("add score 5", "say ...", "win")
      if (s.value("name", "") == r && s.contains("effect")) {
        if (s["effect"] == "heal") { if (g.arena) g.arena->life.hp = g.arena->life.max_hp; }
        else Ui::act(g, s["effect"]);
      }
    Ui::pop(g, g.player.position + glm::vec3(0, 2, 0), "SONG OF " + to_up(r), glm::vec4(0.6f, 0.9f, 1, 1), true);
    return r; }
  if (v == "fire_dual" && w.dual) { int n = a == "both" ? w.dual->fire_both() : (int)w.dual->fire(atoi(a.c_str())); return n ? ev("dual", std::to_string(n)) : ""; }
  if (v == "maze" && w.cfg.contains("maze")) { Maze m(w.cfg["maze"].value("w", 9), w.cfg["maze"].value("h", 9), (unsigned)atoi(a.c_str())); w.solvable = m.solvable(); return ev("maze", w.solvable ? "solvable" : "broken"); }
  if (v == "digit" && w.lock && !a.empty()) { w.lock->digit(a[0]); return w.lock->open ? "open" : ""; }
  if (v == "spectate" && w.cfg.contains("spectate")) {
    std::vector<bool> alive; for (auto& s : w.cfg["spectate"].value("alive", json::array())) alive.push_back(s.get<bool>());
    w.watching = Spectate::next(alive, w.watching, atoi(a.c_str()) < 0 ? -1 : 1); return ev("spectating", std::to_string(w.watching)); }
  return r;
}

// ---------- live play (walking sim) ----------
static float flat(glm::vec3 a, std::array<float, 3> b) { return glm::length(glm::vec2(a.x - b[0], a.z - b[2])); }
static glm::vec3 toward(glm::vec3 a, std::array<float, 3> b) { glm::vec3 d(b[0] - a.x, 0, b[2] - a.z); return glm::length(d) > 0.01f ? glm::normalize(d) : glm::vec3(0); }
static int near_seat(const Game& g) { const XcWorld& w = *g.xc; for (int i = 0; i < (int)w.seats.size(); i++) if (flat(g.player.position, w.seats[i]) <= w.sit->radius) return i; return -1; }
static std::vector<MobP> bots(const Game& g) { std::vector<MobP> o; if (g.arena) for (auto& m : g.arena->mobs.live) if (m->brain && m->hp > 0) o.push_back(m); return o; }
static std::vector<MobP> watchable(const Game& g, const XcWorld& w) { // "spectate": {"team": true}: only the player's own team mates (a match)
  auto o = bots(g);
  if (g.match && w.cfg["spectate"].is_object() && w.cfg["spectate"].value("team", false)) std::erase_if(o, [&](const MobP& m) { return m->team != g.match->my; });
  return o;
}
static double wanted(const Game& g) { return g.roads && g.roads->wanted ? g.roads->stars : g.flag("wanted") ? 1 : 0; }
static std::vector<std::string> can_brew(const Game& g) { // the recipes whose inputs are in the bag
  std::vector<std::string> o;
  if (!g.pack) return o;
  for (auto& r : g.xc->cfg["brew"].value("recipes", json::array())) {
    std::map<std::string, int> need; for (auto& i : r.value("in", json::array())) need[i.get<std::string>()]++;
    bool ok = !need.empty(); for (auto& [i, n] : need) ok &= g.pack->count(i) >= n;
    if (ok) { std::string s; for (auto& i : r["in"]) s += (s.empty() ? "" : ",") + i.get<std::string>(); o.push_back(s); }
  }
  return o;
}
bool menu(const Game& g) { return g.xc && !g.box && (g.xc->cfg.contains("brew") || g.xc->pet || g.xc->instr || g.xc->sit || g.xc->bribe); }

static void notes_panel(Game& g) { // one button a note; the panel stays open while notes are played
  UiPanel p; p.title = "PLAY"; p.text = "NOTES IN ORDER PLAY A SONG";
  for (auto& s : g.xc->instr->songs) p.text += "  " + to_up(s.value("name", "")) + ": " + s.value("notes", "");
  for (const char* n : {"C", "D", "E", "F", "G", "A", "B"}) p.items.push_back({n});
  p.items.push_back({"DONE"});
  p.cols = 4;
  p.pick = [](Game& g, int i) { if (i < 7) act(g, "note", std::string(1, "CDEFGAB"[i])); else Ui::close(g); };
  p.bot = [](Game& g, std::string& why) { auto& w = *g.xc; if (w.notes_left.empty()) return why = "done playing", 7; why = "playing the song"; char c = w.notes_left[0]; w.notes_left.erase(0, 1); return (int)std::string("CDEFGAB").find(c); };
  Ui::open(g, p);
}
static void actions_panel(Game& g) { // key "actions" (F18): everything this record's extras let the player do here
  XcWorld& w = *g.xc;
  std::vector<std::function<void(Game&)>> run;
  UiPanel p; p.title = "ACTIONS";
  for (auto& in : w.cfg.contains("brew") ? can_brew(g) : std::vector<std::string>{}) p.items.push_back({"BREW " + to_up(brew(w.cfg["brew"], split(in)))}), run.push_back([in](Game& g) { act(g, "brew", in); });
  if (w.pet) for (auto [n, say] : std::vector<std::pair<std::string, std::string>>{{"hunger", "FEED THE PET"}, {"clean", "CLEAN THE PET"}, {"fun", "PLAY WITH THE PET"}})
    p.items.push_back({say}), run.push_back([n = n](Game& g) { act(g, "care", n); });
  if (w.instr) p.items.push_back({"PLAY A SONG"}), run.push_back([](Game& g) { Ui::close(g), notes_panel(g); });
  if (w.sit && w.sit->seat >= 0) p.items.push_back({"STAND UP"}), run.push_back([](Game& g) { act(g, "stand"); });
  else if (w.sit && near_seat(g) >= 0) p.items.push_back({"SIT DOWN"}), run.push_back([](Game& g) { act(g, "sit"); });
  if (w.bribe && wanted(g) > 0) p.items.push_back({"BRIBE (" + std::to_string((int)w.bribe->cost(wanted(g))) + ")"}), run.push_back([](Game& g) { act(g, "bribe"); });
  p.items.push_back({"CLOSE"}), run.push_back([](Game&) {});
  p.pick = [run](Game& g, int i) { Ui::close(g); if (i >= 0 && i < (int)run.size()) run[i](g); };
  Ui::open(g, p);
}
static void quiz_panel(Game& g) {
  XcWorld& w = *g.xc; const json& q = w.quiz->qs[w.quiz->at];
  UiPanel p; p.title = "QUESTION " + std::to_string(w.quiz->at + 1) + " OF " + std::to_string(w.quiz->qs.size()); p.text = q.value("q", "");
  for (auto& c : q.value("choices", json::array())) p.items.push_back({to_up(c.get<std::string>())});
  if (p.items.empty()) p.items.push_back({"SKIP"}); // a typed-answer question: the panel has no keyboard (act "answer" takes the text)
  p.pick = [](Game& g, int i) {
    Ui::close(g);
    bool ok = act(g, "answer", std::to_string(i)) == "right";
    Ui::set(g, "quiz_right", g.xc->quiz->right);
    Ui::pop(g, g.player.position + glm::vec3(0, 2, 0), ok ? "RIGHT!" : "WRONG", ok ? glm::vec4(0.5f, 1, 0.5f, 1) : glm::vec4(1, 0.4f, 0.3f, 1), true);
    g.xc->bot_t = 0;
  };
  p.bot = [](Game& g, std::string& why) { why = "answering the quiz"; return (int)g.xc->quiz->qs[g.xc->quiz->at].value("answer", 0); }; // the auto-player knows its answers
  Ui::open(g, p);
}
static void vote_panel(Game& g) { // every bot standing is a voter and a suspect; the player's ballot counts once
  XcWorld& w = *g.xc; auto list = bots(g);
  std::vector<double> sus; for (size_t i = 0; i < list.size(); i++) sus.push_back(w.rng.r());
  UiPanel p; p.title = "VOTE ONE OUT"; p.text = "THE MOST VOTES LEAVES THE GAME; A TIE SENDS NOBODY";
  for (size_t i = 0; i < list.size(); i++) p.items.push_back({"P" + std::to_string(i + 2), std::to_string((int)(sus[i] * 100)) + "% SUSPECT"});
  std::vector<std::weak_ptr<Mob>> who(list.begin(), list.end());
  p.pick = [who, sus](Game& g, int i) {
    Ui::close(g);
    std::vector<int> voters; for (size_t k = 0; k < who.size(); k++) voters.push_back((int)k);
    auto ballots = ai_ballots(sus, voters); ballots.push_back(i);
    int out = tally(ballots, (int)who.size());
    g.xc->votes++, g.happened("vote_out", std::to_string(out));
    if (auto m = out >= 0 ? who[out].lock() : nullptr; m && g.arena) g.arena->mobs.hurt(m, 1e6f, m->p, false), Ui::pop(g, m->p + glm::vec3(0, 2, 0), "VOTED OUT", glm::vec4(1, 0.5f, 0.3f, 1), true);
  };
  p.bot = [sus](Game&, std::string& why) { why = "voting for the most suspected"; return (int)(std::max_element(sus.begin(), sus.end()) - sus.begin()); };
  Ui::open(g, p);
}

glm::vec3 steer(Game& g, glm::vec3 want, float dt) {
  XcWorld& w = *g.xc; glm::vec3 me = g.player.position;
  bool dead = g.arena && g.arena->life.dead, bot = g.ai;
  UiState& u = Ui::of(g);
  if (!u.spec.value("xc_hud", false)) { // the HUD pieces once: pet needs, heat, the quiz score
    json& hud = u.spec["hud"]; if (!hud.is_array()) hud = json::array();
    int y = -40;
    if (w.pet) for (auto n : {"hunger", "clean", "fun"}) hud.push_back({{"kind", "bar"}, {"value", std::string("pet_") + n}, {"max", 1}, {"label", to_up(n)}, {"colour", "#e0a040"}, {"at", {4, y}}}), y -= 10;
    if (w.heat) hud.push_back({{"kind", "bar"}, {"value", "heat"}, {"max", 1}, {"label", "HEAT"}, {"colour", "#ff5020"}, {"at", {4, y}}});
    if (w.quiz) hud.push_back({{"kind", "counter"}, {"value", "quiz_right"}, {"icon", "star"}, {"at", {-4, 20}}}), u.vars["quiz_right"] = 0;
    json give = w.cfg.contains("brew") ? w.cfg["brew"].value("give", json::object()) : json::object(); // the brewing's starting ingredients
    if (g.pack) for (auto& [i, n] : give.items()) if (n.is_number()) g.pack->add(i, n.get<int>());
    u.spec["xc_hud"] = true;
  }
  if (w.pet) for (auto& [n, v] : w.pet->need) Ui::set(g, "pet_" + n, v);
  if (w.heat) Ui::set(g, "heat", w.heat->heat);
  bool key = !bot && g.held("actions");
  if (key && !w.key_was && menu(g)) actions_panel(g);
  w.key_was = key;
  w.bot_t += dt;

  // quiz: the next question as soon as nothing else is on screen
  if (w.quiz && !w.quiz->done() && u.panels.empty() && w.bot_t > 1.5) quiz_panel(g);
  // vote rounds over the bots, every "every" s
  if (w.cfg.contains("vote") && (w.vote_t += dt) >= num(w.cfg["vote"], "every", 45) && u.panels.empty()) { w.vote_t = 0; if (bots(g).size() >= 3) vote_panel(g); }
  // suits: a stand walked into puts its suit on; a worn suit takes the hit instead of the body
  if (w.suit && g.arena) {
    int hp = g.arena->life.hp, i = 0;
    if (w.last_hp >= 0 && hp < w.last_hp && !dead && !w.suit->name.empty()) {
      w.suit->hit(), g.arena->life.hp = w.last_hp, g.happened("suit", "absorbed"); // a lost suit: "suit" "lost"
      Ui::pop(g, me + glm::vec3(0, 2, 0), w.suit->name.empty() ? "SUIT LOST" : "SUIT TOOK IT", glm::vec4(1, 0.7f, 0.3f, 1), true);
      if (w.suit->name.empty()) g.happened("suit", "lost");
    }
    w.last_hp = g.arena->life.hp;
    w.stand_t.resize(w.stands.size(), 0);
    for (auto& [n, s] : w.cfg["suits"].items()) {
      bool full = (w.stand_t[i] -= dt) <= 0;
      if (full && w.suit->name.empty() && flat(me, w.stands[i]) < 1.3f)
        w.suit->wear(n), w.stand_t[i] = num(s, "again", 20), g.happened("suit", n), Ui::pop(g, me + glm::vec3(0, 2, 0), to_up(n) + " SUIT", glm::vec4(1, 0.7f, 0.3f, 1), true);
      if (bot && full && w.suit->name.empty() && flat(me, w.stands[i]) < 30) want = toward(me, w.stands[i]);
      i++;
    }
  }
  // sitting: held in the seat; moving stands up
  if (w.sit) {
    w.sit_cd -= dt;
    if (w.sit->seat >= 0) {
      auto s = w.seats[w.sit->seat];
      g.player.position.x = s[0], g.player.position.z = s[2], g.player.velocity = glm::vec3(0, g.player.velocity.y, 0);
      w.sat_t += dt;
      if ((!bot && glm::length(want) > 0.1f) || (bot && w.sat_t > 4)) act(g, "stand"), g.happened("stood", ""), w.sit_cd = 30;
      else want = glm::vec3(0);
    } else if (bot && w.sit_cd <= 0 && !w.seats.empty()) {
      int best = 0; for (int i = 1; i < (int)w.seats.size(); i++) if (flat(me, w.seats[i]) < flat(me, w.seats[best])) best = i;
      if (near_seat(g) >= 0) act(g, "sit"), w.sat_t = 0;
      else if (flat(me, w.seats[best]) < 25) want = toward(me, w.seats[best]);
    }
  }
  // the maze: the auto-player walks its route; out through the exit once
  if (!w.maze_path.empty()) {
    auto& e = w.maze_path.back();
    if (!w.maze_out && flat(me, e) < 1.5f) w.maze_out = true, g.set_flag("maze_out"), g.happened("maze", "out"), Ui::pop(g, me + glm::vec3(0, 2, 0), "OUT OF THE MAZE", glm::vec4(0.6f, 1, 0.6f, 1), true);
    if (bot && !w.maze_out && !dead) {
      int best = 0; for (int i = 1; i < (int)w.maze_path.size(); i++) if (flat(me, w.maze_path[i]) < flat(me, w.maze_path[best])) best = i;
      w.maze_at = std::max(w.maze_at, best);
      if (w.maze_at < (int)w.maze_path.size() - 1 && flat(me, w.maze_path[w.maze_at]) < 0.8f) w.maze_at++;
      want = toward(me, w.maze_path[w.maze_at]);
    }
  }
  // the auto-player's other uses: brew what it can, care for the pet, buy its way out, play a song now and then
  if (bot && u.panels.empty() && w.bot_t > 2) {
    if (w.cfg.contains("brew") && !can_brew(g).empty()) act(g, "brew", can_brew(g)[0]), w.bot_t = 0;
    else if (w.pet) { std::string low; double m = 0.5; for (auto& [n, v] : w.pet->need) if (v < m) m = v, low = n; if (!low.empty()) act(g, "care", low), w.bot_t = 0; }
    if (w.bribe && wanted(g) > 0 && (g.pack ? g.pack->money : w.wallet) >= w.bribe->cost(wanted(g))) act(g, "bribe"), w.bot_t = 0;
    if (w.instr && w.bot_t > 2 && !w.instr->songs.empty() && !g.flag("song_" + w.instr->songs[0].value("name", ""))) // the first song, once
      w.notes_left = w.instr->songs[0].value("notes", ""), notes_panel(g), w.bot_t = 0;
  }
  // spectating: while down, the camera follows a living bot; the hit key moves to the next
  if (w.cfg.contains("spectate")) {
    bool hit = !bot && g.held("hit");
    auto list = watchable(g, w);
    if (dead && !list.empty()) {
      int was = w.watching;
      if (w.watching < 0 || w.watching >= (int)list.size() || (hit && !w.hit_was)) w.watching = (w.watching + 1) % (int)list.size();
      if (w.watching != was) g.happened("spectating", std::to_string(w.watching));
    } else if (!dead) w.watching = -1;
    w.hit_was = hit;
  }
  return want;
}

void view(const Game& g, View& v) {
  if (!g.xc || g.xc->watching < 0 || !(g.arena && g.arena->life.dead)) return;
  auto list = watchable(g, *g.xc);
  if (g.xc->watching >= (int)list.size()) return;
  const Mob& m = *list[g.xc->watching];
  glm::vec3 f = glm::length(glm::vec2(m.face.x, m.face.z)) > 0.01f ? glm::normalize(glm::vec3(m.face.x, 0, m.face.z)) : glm::vec3(0, 0, -1);
  v.view = glm::lookAt(m.p - f * 4.0f + glm::vec3(0, 2.5f, 0), m.p + glm::vec3(0, 1, 0), glm::vec3(0, 1, 0));
}

bool gun_can(const Game& g) { return !(g.xc && g.xc->heat && g.xc->heat->locked); }
void gun_fired(Game& g, bool first) {
  if (!g.xc) return;
  XcWorld& w = *g.xc;
  if (w.heat && w.heat->fire() && w.heat->locked) g.happened("overheat", "locked"), Ui::pop(g, g.player.position + glm::vec3(0, 2, 0), "OVERHEATED", glm::vec4(1, 0.4f, 0.2f, 1), true);
  if (w.dual && first) g.happened("dual", "both");
}
double gun_period(const Game& g) { return g.xc && g.xc->dual ? 0.5 : 1.0; } // the two hands take turns, each at the gun's own rate

std::string note(const Game& g) {
  if (!g.xc) return "";
  const XcWorld& w = *g.xc; std::string s;
  if (w.heat && w.heat->locked) s += " Gun overheated: cooling.";
  if (w.dual) s += " Two guns, one a hand.";
  if (w.pet) s += " Pet " + w.mood + ".";
  if (w.quiz && !w.quiz->done()) s += " Quiz " + std::to_string(w.quiz->right) + " right.";
  if (w.suit && !w.suit->name.empty()) s += " Wearing the " + w.suit->name + " suit.";
  else if (w.suit) s += " Goal: a suit from its stand.";
  if (w.sit && w.sit->seat >= 0) s += " Sitting.";
  if (!w.maze_path.empty()) s += w.maze_out ? " Out of the maze." : " Goal: the maze's exit, along its route (" + std::to_string(w.maze_at) + "/" + std::to_string(w.maze_path.size() - 1) + ").";
  if (w.bribe && wanted(g) > 0) s += " Wanted: bribe for " + std::to_string((int)w.bribe->cost(wanted(g))) + ".";
  if (w.watching >= 0) s += " Spectating P" + std::to_string(w.watching + 2) + ".";
  return s;
}
}
