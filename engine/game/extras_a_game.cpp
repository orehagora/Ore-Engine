// extras_a.h on a running game: Game::ex from the record's keys, its Ui actions, and the hooks' bodies (all a few lines).
#include "extras_a.h"
#include "game.h"
#include "triggers.h"
#include "pack.h"
#include "ui_kit.h"
#include "vehicle.h"
#include "guns.h"
#include "map.h"
#include <algorithm>
#include <cmath>
using namespace Extras;

static const char* KEYS[] = {"select", "carry", "replay", "customise", "dice_board", "damage_types", "breeding", "pings", "language", "evolve",
                             "gacha", "vehicle_damage", "wardrobe", "bracket", "filters"};

static void say(Game& g, const std::string& ev, const std::string& what, const std::string& line) {
  g.happened(ev, what);
  g.hud = line, g.hud_t = 2.0f;
  if (g.ex) g.ex->last = line;
}

// a Ui action whose function gets the words after its own name (Ui::act passes the whole line)
static void reg(const char* name, std::function<void(Game&, const std::vector<std::string>&)> f) {
  Ui::verb(name, [f](Game& g, const std::vector<std::string>& w) { f(g, std::vector<std::string>(w.begin() + std::min<size_t>(1, w.size()), w.end())); });
}

static void verbs() {
  static bool once = false;
  if (once) return;
  once = true;
  reg("hero", [](Game& g, const std::vector<std::string>& w) {
    if (!g.ex || w.empty()) return;
    if (w[0] == "pick") say(g, "hero", select_pick(g.ex->sel), "HERO " + select_pick(g.ex->sel));
    else select_move(g.ex->sel, w[0] == "prev" ? -1 : 1);
  });
  reg("custom", [](Game& g, const std::vector<std::string>& w) {
    if (g.ex && !w.empty()) say(g, "custom", w[0], w[0] + " " + custom_cycle(g.rec, g.ex->cust, w[0], w.size() > 1 ? atoi(w[1].c_str()) : 1));
  });
  reg("wear", [](Game& g, const std::vector<std::string>& w) {
    if (g.ex && w.size() > 1 && wear_equip(g.rec, g.ex->wear, w[0], w[1])) say(g, "wear", w[1], "WEARING " + w[1]);
  });
  Ui::verb("roll", [](Game& g, const std::vector<std::string>&) {
    if (!g.ex) return;
    int d = board_roll(g.ex->rng);
    std::string e = board_move(g.rec, g.ex->board, d);
    say(g, "roll", std::to_string(d), "ROLL " + std::to_string(d) + " SPACE " + std::to_string(g.ex->board.pos) + (e.empty() ? "" : " " + e));
    if (g.ex->board.laps > g.ex->lap_said) g.ex->lap_said = g.ex->board.laps, g.happened("lap", std::to_string(g.ex->board.laps)); // board-world: round the board
  });
  Ui::verb("pull", [](Game& g, const std::vector<std::string>&) {
    if (!g.ex) return;
    std::string p = gacha_pull(g.rec, g.ex->gacha, g.ex->rng);
    if (p.empty()) return;
    if (g.pack) g.pack->add(p, 1);
    say(g, "pull", p, "PRIZE " + p);
  });
  reg("tourney", [](Game& g, const std::vector<std::string>& w) {
    if (!g.ex || g.ex->br.cur.size() < 2) return;
    Bracket& b = g.ex->br;
    std::string a = w.size() > 1 ? w[0] : b.cur[0], c = w.size() > 1 ? w[1] : b.cur[1];
    if (w.empty() && g.ex->rng.next() < 0.5) std::swap(a, c);
    if (!bracket_result(b, a, c)) return;
    say(g, "tourney", a, a + " BEAT " + c);
    if (!bracket_champion(b).empty()) g.happened("champion", bracket_champion(b));
  });
  Map::blips([](const Game& g, std::vector<Blip>& out) { // pings on the minimap and the map screen
    if (g.ex) for (auto& p : g.ex->pings) out.push_back({"marker", {p.x, g.player.position.y, p.z}, p.who});
  });
  Ui::verb("ping", [](Game& g, const std::vector<std::string>&) {
    if (!g.ex) return;
    ping_add(g.rec, g.ex->pings, g.player.position.x, g.player.position.z, g.ex->t, "you");
    say(g, "ping", "you", "PING");
  });
  reg("language", [](Game& g, const std::vector<std::string>& w) { if (g.ex && !w.empty()) g.ex->lang = w[0]; });
  reg("breed", [](Game& g, const std::vector<std::string>& w) {
    if (g.ex && w.size() > 1 && breed(g.rec, g.ex->rng, w[0], w[1], g.ex->last_baby)) g.ex->babies.push_back(g.ex->last_baby), say(g, "born", g.ex->last_baby.kind, "BABY " + g.ex->last_baby.kind);
  });
}

void Extras::load(Game& g) {
  g.ex = nullptr;
  if (!std::any_of(std::begin(KEYS), std::end(KEYS), [&](const char* k) { return g.rec.contains(k); })) return;
  verbs();
  auto e = std::make_shared<ExState>();
  e->sel = select_load(g.rec), e->br = bracket_make(g.rec), e->lang = g.rec.contains("language") ? g.rec["language"].value("default", "en") : "en";
  e->wreck.hp = g.rec.contains("vehicle_damage") ? g.rec["vehicle_damage"].value("hp", 100.0) : 100.0;
  e->ghost = g.rec.contains("replay");
  g.ex = e;
}

void Extras::ping_at(Game& g, glm::vec3 at, const std::string& who) {
  if (!g.ex || !g.rec.contains("pings")) return;
  ping_add(g.rec, g.ex->pings, at.x, at.z, g.ex->t, who);
  Ui::pop(g, at + glm::vec3(0, 1.2f, 0), who == "you" ? "PING" : who, glm::vec4(1, 0.85f, 0.2f, 1), true);
  g.happened("ping", who); // the ping_marker cue
}

glm::vec3 Extras::aim_point(const Game& g, float range) {
  glm::vec3 from, dir;
  gun_aim(g, from, dir, range);
  return from + dir * (g.guns ? g.guns->wall(from, dir, range) : range);
}

void Extras::tick(Game& g, float dt) {
  ExState& e = *g.ex;
  e.t += dt;
  ping_tick(g.rec, e.pings, e.t);
  if (!g.ai && g.rec.contains("pings") && g.rec["pings"].is_object() && g.rec["pings"].value("key", false)) { // the ping key: a mark where you look
    const bool k = g.held("ping");
    if (k && !e.ping_was) ping_at(g, aim_point(g, 60), "you");
    e.ping_was = k;
  }
  if (g.ai && g.rec.contains("dice_board") && !(g.ui && g.ui->screen)) { // the auto-player rolls every bot_every s (screen mode: its menu press does)
    float every = std::max(0.5f, (float)g.rec["dice_board"].value("bot_every", 2.0));
    if ((int)(e.t / every) != (int)((e.t - dt) / every)) Ui::act(g, "roll");
  }
  for (auto& b : e.babies) {
    bool was = b.adult;
    baby_grow(g.rec, b, dt);
    if (b.adult && !was) g.happened("grown", b.kind);
  }
  if (g.rec.contains("evolve")) { // the level the HUD shows ("level": the sandbox's, a record's var, or the character build's)
    int f = evolve_form(g.rec, (int)Ui::value(g, "level"));
    if (f != e.form) {
      e.form = f;
      if (f >= 0) say(g, "evolve", std::to_string(f), "EVOLVED " + std::to_string(f + 1));
    }
  }
  if (e.ghost) { // the first lap_s seconds are recorded, then the ghost runs them again and again
    float lap = (float)g.rec["replay"].value("lap_s", 20.0);
    if (e.t < lap) {
      if (e.rep.t.empty() || e.t - e.rep.t.back() >= 0.1f) replay_rec(e.rep, e.t, g.player.position.x, g.player.position.z);
    } else if (e.rep.t.size() > 1) replay_at(e.rep, e.rep.t.front() + fmodf(e.t - lap, e.rep.t.back() - e.rep.t.front()), e.gx, e.gz);
  }
}

float Extras::speed(const Game& g) {
  const ExState& e = *g.ex;
  std::map<std::string, int> bag;
  if (g.pack) for (auto& s : g.pack->slots) if (!s.empty()) bag[s.item] += s.n;
  return (float)(carry_speed(g.rec, bag) * (e.form >= 0 ? g.rec["evolve"]["forms"][e.form].value("mult", 1.0) : 1.0));
}

double Extras::hurt_mult(const Game& g, const std::string& creature) {
  return damage_mult(g.rec, creature, g.rec.contains("damage_types") ? g.rec["damage_types"].value("kind", "blunt") : "blunt");
}

void Extras::ride(Game& g, Ride& v, float before) {
  ExState& e = *g.ex;
  if (!g.rec.contains("vehicle_damage")) return;
  if (v.bumped && e.t - e.crash_t > 0.5f) {
    double d = vehicle_crash(g.rec, e.wreck, before);
    if (d > 0) e.crash_t = e.t, say(g, "crash", std::to_string((int)d), "CRASH -" + std::to_string((int)d));
  }
  float cap = (float)vehicle_speed_cap(g.rec, e.wreck, v.top()), sp = glm::length(v.vel);
  if (sp > cap) v.vel *= cap / sp;
}

void Extras::draw(const Game& g, uint8_t* px, int w, int h) {
  if (!g.ex || g.state == "title") return;
  const ExState& e = *g.ex;
  if (g.rec.contains("filters")) filter_apply(filter_for(g.rec, g.pause_on ? "pause" : g.state), px, w, h, (uint32_t)(e.t * 60) + 1);
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  if (g.state != "play") return;
  std::vector<std::string> L;
  if (g.rec.contains("select")) L.push_back("HERO " + select_pick(e.sel));
  if (g.rec.contains("dice_board")) L.push_back("SPACE " + std::to_string(e.board.pos) + " LAP " + std::to_string(e.board.laps));
  if (g.rec.contains("bracket")) L.push_back(bracket_champion(e.br).empty() ? "ROUND " + std::to_string(e.br.cur.size()) + " LEFT" : "CHAMPION " + bracket_champion(e.br));
  if (!e.pings.empty()) L.push_back("PINGS " + std::to_string(e.pings.size()));
  if (g.rec.contains("vehicle_damage")) L.push_back("CAR " + std::to_string((int)e.wreck.hp));
  if (e.ghost && e.t > g.rec["replay"].value("lap_s", 20.0)) L.push_back("GHOST " + std::to_string((int)glm::distance(glm::vec2(e.gx, e.gz), glm::vec2(g.player.position.x, g.player.position.z))) + " M");
  for (size_t i = 0; i < L.size(); i++) Ui::text(cv, 4, 40.0f + 9 * i, L[i]);
  if (g.rec.contains("dice_board") && g.rec["dice_board"].contains("board") && g.rec["dice_board"]["spaces"].is_array()) { // board-world: the spaces in a ring, the piece on its own
    const auto &sp = g.rec["dice_board"]["spaces"], &b = g.rec["dice_board"]["board"];
    int n = (int)sp.size();
    float m = (float)std::min(w, h), cx = b.value("x", 0.5f) * w, cy = b.value("y", 0.5f) * h, r = b.value("r", 0.32f) * m, s = b.value("cell", 0.1f) * m;
    for (int i = 0; i < n; i++) {
      float a = -1.5707964f + 6.2831853f * i / n, x = cx + r * cosf(a), y = cy + r * sinf(a);
      std::string ef = sp[i].is_object() ? sp[i].value("effect", "") : "";
      glm::vec4 c = ef == "forward" ? glm::vec4(0.3f, 0.8f, 0.35f, 1) : ef == "back" ? glm::vec4(0.85f, 0.3f, 0.25f, 1) : ef == "skip" ? glm::vec4(0.9f, 0.8f, 0.2f, 1) : glm::vec4(0.85f, 0.8f, 0.68f, 1);
      Ui::fill(cv, x - s / 2, y - s / 2, s, s, c);
      if (i == e.board.pos) Ui::fill(cv, x - s / 4, y - s / 4, s / 2, s / 2, glm::vec4(0.1f, 0.2f, 0.9f, 1));
    }
  }
  if (g.rec.contains("language") && !g.hud.empty() && g.hud_visible &&
      !(g.state == "play" && g.trig && g.trig->caption_duration > 0 && g.trig->caption_line == g.hud)) {
    std::string t = tr(g.rec, e.lang, g.hud);
    Ui::fill(cv, 0, (float)h - 14, (float)w, 12, glm::vec4(0, 0, 0, 0.7f));
    Ui::text(cv, 0, (float)h - 12, t, glm::vec4(1), 8, 1, (float)w);
  }
}
