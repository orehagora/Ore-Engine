// Base local_multiplayer_split_screen (seats.h). The other seats are moved by the Game's own walk and auto-player:
// each one's state is traded into the Game (swap), stepped, and traded back, so every move set and camera base works
// for them with no second copy of its rules. Cost a step: one walk and one auto-player per extra seat (the path-finder
// keeps its own map per seat). Cost a picture: the world drawn once per view (measured in seats_checks).
#include "seats.h"
#include "presentation.h"
#include "achievements.h"
#include "gdmath.h"
#include "hud.h"
#include "orbit.h"
#include "platformer.h"
#include "relay.h"
#include "side.h"
#include "top_down.h"
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_scancode.h>
#include <glm/gtc/matrix_transform.hpp>
using json = nlohmann::json;
using namespace gd;

glm::mat4 camera(const Game& g); // main.cpp

static const json& file() {
  static const json t = read_json(res_path("res://game/seats.json")); // thread-safe once
  return t;
}
static bool none(glm::vec3 v) { return v.x > 1e29f; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static std::string tag(int i) { return "P" + std::to_string(i + 1); }

void Seats::setup(Game& g) {
  g.seats = nullptr;
  if (!g.rec.is_object() || !g.rec.contains("seats") || !g.rec["seats"].is_object() || g.box || g.cursor) return; // the block sandbox and the cursor have no seats
  json d = file().value("defaults", json::object());
  for (auto& [k, v] : g.rec["seats"].items()) d[k] = v;
  auto s = std::make_shared<Seats>();
  s->count = std::clamp(d.value("count", 2), 2, 4), s->view = d.value("view", "split"), s->split = d.value("split", "stack");
  s->spread = d.value("spread", 1.5f), s->leash = d.value("leash", 30.0f), s->fit = d.value("fit", 1.2f);
  s->view_far = d.value("far", 120.0f), s->turn_s = d.value("turn", 30.0f);
  if (s->view == "shared") g.fp = false; // one camera for all: the walk is world-relative
  // owner, 29 Nov 2026: no human second player; every seat but seat 0 is the auto-player (no seat keys)
  s->seat.resize(s->count);
  for (int i = 0; i < s->count; i++) {
    Seat& t = s->seat[i];
    json c = d["colours"].is_array() && i < (int)d["colours"].size() ? d["colours"][i] : json("#ffffff");
    t.colour = hex_colour(c.is_string() ? c.get<std::string>() : "#ffffff");
    if (i == 0) continue; // seat 0 is the Game's own player
    t.body = g.body, t.yaw = g.yaw, t.roam = g._roam;
    const auto models = d.find("models");
    if (models != d.end() && models->is_array() && i < static_cast<int>(models->size()) && (*models)[i].is_string()) {
      Actor actor;
      if (actor.setup((*models)[i].get<std::string>(), json::object())) t.body = std::move(actor);
    }
    t.plat = g.plat ? std::make_shared<Plat>(*g.plat) : nullptr, t.side = g.side ? std::make_shared<Side>(*g.side) : nullptr;
    t.top = g.top ? std::make_shared<TopDown>(*g.top) : nullptr, t.orbit = g.orbit ? std::make_shared<Orbit>(*g.orbit) : nullptr;
  }
  g.seats = s;
}

void Seats::swap(Game& g, int i) {
  Seat& s = seat[i];
  std::swap(g.player, s.player), std::swap(g.want, s.want), std::swap(g.yaw, s.yaw), std::swap(g.pitch, s.pitch), std::swap(g.body_yaw, s.body_yaw);
  std::swap(g.body, s.body), std::swap(g.ai, s.ai), std::swap(g.plat, s.plat), std::swap(g.side, s.side), std::swap(g.top, s.top), std::swap(g.orbit, s.orbit);
  std::swap(g._path_t, s.path_t), std::swap(g._stuck_t, s.stuck_t), std::swap(g._fix_t, s.fix_t), std::swap(g._step_left, s.step_left);
  std::swap(g._linger, s.linger), std::swap(g._dest_t, s.dest_t), std::swap(g._grid_at, s.grid_at), std::swap(g._last_pos, s.last_pos);
  std::swap(g._safe, s.safe), std::swap(g._roam, s.roam), std::swap(g._dest, s.dest), std::swap(g._glance, s.glance), std::swap(g._path, s.path);
  std::swap(g._solid, s.solid), std::swap(g._region, s.region), std::swap(g._fix, s.fix), std::swap(g._fix_key, s.fix_key);
  std::swap(g._dest_kind, s.dest_kind), std::swap(g._tries, s.tries), std::swap(g._air, s.air);
}

static glm::vec3 home(Game& g, int i, float spread) { // where seat i starts: the record's start, `spread` m apart along x
  glm::vec3 p = v3(g.rec.value("start", json{0, 0, 0})) + glm::vec3(spread * i, 0, 0);
  if (g.has_gen) p.y += (float)g.gen.height(p.x, p.z);
  return p;
}

// A cooperative chamber can assign the partner a sequence of plate or relay stations.
// Flags release each leg, and reaching the station with the actual second body signals the mechanism.
static glm::vec3 partner_input(Game& g, const json& route) {
  for (const auto& station : route) {
    const std::string reached = station.at("arrived").get<std::string>();
    if (g.flag(reached)) continue;
    const std::string release = station.value("after", "");
    if (!release.empty() && !g.flag(release)) return glm::vec3(0);
    const auto delta = v3(station.at("at")) - g.player.position;
    const float horizontal = glm::length(glm::vec2(delta.x, delta.z));
    if (horizontal < .30f && std::abs(delta.y) < .55f) {
      g.set_flag(reached);
      g.happened("partner", reached);
      return glm::vec3(0);
    }
    if (horizontal < .01f) return glm::vec3(0);
    g.yaw = atan2f(-delta.x, -delta.z);
    return glm::vec3(delta.x, 0, delta.z) / std::max(horizontal, .55f);
  }
  return glm::vec3(0);
}

void Seats::tick(Game& g, float dt) {
  Seats& S = *g.seats;
  bool other_won = S.view == "hotseat" && S.live && g.state == "win" && S.state == "play"; // not a level clear: that seat's turn ends
  if (other_won) g.state = "play", g.wins--;
  if (g.state == "play" && S.state != "play") { // a new run: every seat back at the start, seat 0 in the Game
    if (S.live) S.swap(g, S.live), S.swap(g, 0), g.ai = S.human_ai, S.live = 0;
    for (int i = 1; i < S.count; i++) {
      Seat& t = S.seat[i];
      t.player = Body{}, t.player.position = t.prev = t.last_pos = t.safe = home(g, i, S.spread);
      t.path.clear(), t.grid_at = t.dest = t.glance = glm::vec3(1e30f), t.path_t = t.stuck_t = t.fix_t = t.linger = 0, t.tries = 0, t.fix.clear();
    }
    S.turn_t = 0, S.wins_was = g.wins;
  }
  S.state = g.state;
  if (g.state != "play" || g.pause_on) return;
  float reach = g.tune.value("reach", 2.0f);
  if (S.view == "hotseat") {
    if (S.live) g.ai = true; // another seat's turn: the auto-player's
    for (int i = 0; i < S.count; i++)
      if (i != S.live) S.seat[i].prev = S.seat[i].player.position; // waiting where it stands
    bool reached = g.wins > S.wins_was || other_won;
    S.wins_was = g.wins;
    if (reached && S.live) { // another seat at the goal: its turn ends, it starts again from the start; the level goes on
      g.happened("seat_goal", tag(S.live)), S.seat[S.live].goals++;
      if (g.rec.contains("goal")) g.player = Body{}, g.player.position = home(g, S.live, S.spread), g._safe = g._last_pos = g.player.position;
      g.hud = tag(S.live) + " REACHED THE GOAL", g.hud_t = 2.0f;
    }
    if ((S.turn_t += dt) >= S.turn_s || reached) {
      int next = (S.live + 1) % S.count;
      if (S.live == 0) S.human_ai = g.ai;
      g.body.play("idle"), g.player.velocity = glm::vec3(0); // it waits standing
      S.swap(g, S.live), S.swap(g, next), S.live = next, S.turn_t = 0;
      g.ai = next == 0 ? S.human_ai : true, g._path_t = 0, g.want = glm::vec3(0);
      g.hud = tag(next) + "'S TURN", g.hud_t = 2.0f;
      g.happened("turn", tag(next));
    }
    return;
  }
  // split and shared: every other seat moves this step with the Game's own walk and auto-player
  const uint8_t* real = g.keys;
  static const uint8_t none_held[512] = {};
  for (int i = 1; i < S.count; i++) {
    Seat& t = S.seat[i];
    t.prev = t.player.position;
    S.swap(g, i); // from here to the swap back, `t` holds seat 0's state
    g.keys = none_held, g.ai = true; // the auto-player's seat: the keyboard is seat 0's
    if (g.orbit) g.orbit->tick(g, dt);
    const auto duty = g.rec["seats"].find("partner_stations");
    const bool working = i == 1 && duty != g.rec["seats"].end() && duty->is_array() && !duty->empty();
    g.want = working ? partner_input(g, *duty) : g._bot(dt);
    if (g.top) g.want = g.top->steer(g, g.want, dt);
    auto rides = std::move(g.rides); // vehicles are seat 0's
    g._move(dt);
    g.rides = std::move(rides);
    if (g.top) g.top->after(g);
    if (g.player.on_floor) g._safe = g.player.position;
    else if (g.player.position.y < (g.has_gen ? (float)g.gen.height(g.player.position.x, g.player.position.z) : 0.0f) - 8.0f) g.player.position = g._safe + glm::vec3(0, 1, 0), g.player.velocity = glm::vec3(0);
    glm::vec3 goal = g.rec.contains("goal") ? v3(g.rec["goal"]) : g.has_gen ? g.gen.next_gate(g.player.position) : glm::vec3(1e30f);
    if (!working && !none(goal) && glm::distance(g.player.position, goal) < reach) { // this seat at the goal: told, and on again (the race rules are another base's)
      S.seat[i].goals++;
      g.happened("seat_goal", tag(i));
      g.hud = tag(i) + " REACHED THE GOAL", g.hud_t = 2.0f;
      if (g.rec.contains("goal")) g.player = Body{}, g.player.position = g._safe = g._last_pos = home(g, i, S.spread);
      else g.gen.found.insert(g.gen.chunk_of(goal));
      g._path_t = 0;
    }
    if (g.fp && g.ai && !working) g._aim(dt);
    S.swap(g, i);
  }
  g.keys = real;
  // the leash: shared, round the middle of the other seats; an endless world, round seat 0 (its chunks are made round it)
  if (S.view == "shared" || g.has_gen) {
    glm::vec3 sum = g.player.position;
    for (int i = 1; i < S.count; i++) sum += S.seat[i].player.position;
    auto hold = [&](Body& b) {
      glm::vec3 mid = S.view == "shared" ? (sum - b.position) / (float)(S.count - 1) : g.player.position;
      glm::vec2 d(b.position.x - mid.x, b.position.z - mid.z);
      if (float l = glm::length(d); l > S.leash) b.position.x = mid.x + d.x / l * S.leash, b.position.z = mid.z + d.y / l * S.leash;
    };
    if (S.view == "shared") hold(g.player);
    for (int i = 1; i < S.count; i++) hold(S.seat[i].player);
  }
}

void Seats::process(Game& g, float dt) {
  Seats& S = *g.seats;
  for (int i = 0; i < S.count; i++) {
    if (i == S.live) continue;
    if (S.seat[i].side || S.seat[i].orbit) {
      S.swap(g, i);
      if (g.orbit) g.orbit->pose(g, dt);
      if (g.side) g.side->follow(g, dt);
      S.swap(g, i);
    }
    S.seat[i].body.update(dt);
  }
}

glm::mat4 Seats::camera(const Game& g) {
  const Seats& S = *g.seats;
  std::vector<glm::vec3> at = {g.player.position};
  for (int i = 0; i < S.count; i++)
    if (i != S.live) at.push_back(S.seat[i].player.position);
  glm::vec3 mid(0);
  for (glm::vec3 p : at) mid += p;
  mid /= (float)at.size();
  float spread = 0;
  for (glm::vec3 p : at) spread = std::max(spread, flat(p, mid));
  glm::vec3 off = g.rec.contains("cam") && g.rec["cam"].contains("offset") ? v3(g.rec["cam"]["offset"]) : glm::vec3(0, 4, 6.5f);
  glm::vec3 eye = mid + normalized(off) * (glm::length(off) + S.fit * spread);
  return glm::inverse(glm::lookAt(eye, mid + glm::vec3(0, 1, 0), {0, 1, 0}));
}

bool Seats::sees(const Game& g, Chunk c) {
  const glm::mat4& m = g.seats->vp;
  if (m[3][3] == 0 && m[2][3] == 0) return true; // not in a seat's view
  float size = g.gen.spec.value("chunk", 16.0f), x = (c.first + 0.5f) * size, z = (c.second + 0.5f) * size;
  glm::vec4 at(x, g.player.position.y, z, 1);
  float r = size * 0.75f + 12; // the chunk's corners, its tallest trees and the hills round the eye
  glm::mat4 t = glm::transpose(m);
  for (glm::vec4 p : {t[3] + t[0], t[3] - t[0], t[3] + t[2], t[3] - t[2]}) // left, right, near, far (above and below: the hills)
    if (glm::dot(p, at) < -r * glm::length(glm::vec3(p))) return false;
  return true;
}

std::vector<Seats::Rect> Seats::rects(int w, int h) const {
  if (view != "split") return {{0, 0, w, h}};
  if (count == 2 && split == "side") return {{0, 0, w / 2, h}, {w / 2, 0, w - w / 2, h}};
  if (count == 2) return {{0, 0, w, h / 2}, {0, h / 2, w, h - h / 2}};
  std::vector<Rect> r = {{0, 0, w / 2, h / 2}, {w / 2, 0, w - w / 2, h / 2}, {0, h / 2, w / 2, h - h / 2}, {w / 2, h / 2, w - w / 2, h - h / 2}};
  return r.resize(count), r;
}

bool Seats::draw(Game& g, View base, int w, int h, float alpha) {
  Seats& S = *g.seats;
  if (g.state != "play") return false; // the title, loading and win screens: one picture as before
  std::vector<Rect> r = S.rects(w, h);
  if (r.size() > 1) glClearColor(0, 0, 0, 1), glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // a 2 x 2 grid's spare cell
  glEnable(GL_SCISSOR_TEST);
  for (size_t k = 0; k < r.size(); k++) {
    int i = r.size() > 1 ? (int)k : S.live; // split: view k is seat k
    glm::vec3 kept;
    if (i != S.live) S.swap(g, i), kept = g.player.position, g.player.position = glm::mix(S.seat[i].prev, kept, alpha); // drawn between its steps
    g.body.at = glm::rotate(glm::translate(glm::mat4(1), g.player.position), g.body_yaw, {0, 1, 0});
    glm::mat4 cam = ::camera(g);
    View v = base;
    v.view = glm::inverse(cam);
    v.proj = glm::perspective(glm::radians(g.top ? g.top->fov : g.orbit ? g.orbit->fov_now() : g.fp ? 70.0f : 50.0f), (float)r[k].w / r[k].h, 0.2f, S.view_far);
    v.w = r[k].w, v.h = r[k].h;
    glViewport(r[k].x, h - r[k].y - r[k].h, r[k].w, r[k].h), glScissor(r[k].x, h - r[k].y - r[k].h, r[k].w, r[k].h);
    if (g.relay) {
      // The linked view has a private framebuffer with origin (0,0).
      glDisable(GL_SCISSOR_TEST);
      g.relay->render_views(g, v);
      glEnable(GL_SCISSOR_TEST);
    }
    ps1_begin(v);
    S.vp = v.proj * v.view;
    g.draw(v.view);
    S.vp = glm::mat4(0);
    for (int j = 0; j < S.count; j++) // every other seat's body (the spare slot is the Game's)
      if (j != S.live) {
        Seat& t = S.seat[j];
        glm::vec3 p = j == i ? t.player.position : glm::mix(t.prev, t.player.position, alpha);
        t.body.at = glm::rotate(glm::translate(glm::mat4(1), p), t.body_yaw, {0, 1, 0});
        t.body.draw();
      }
    if (g.relay) {
      g.relay->draw_windows(v);
      if (g.fp && g.relay->projector_visible(g)) g.relay->draw_projector(cam);
    }
    ps1_end();
    if (i != S.live) g.player.position = kept, S.swap(g, i);
  }
  glDisable(GL_SCISSOR_TEST);
  glViewport(0, 0, w, h);
  return true;
}

static std::string label(const Seats& S, int i) { // a seat's own HUD line
  const Seats::Seat& t = S.seat[i];
  std::string s = tag(i) + (i == 0 ? "" : " AUTO");
  if (S.view == "hotseat" && i == S.live) s += " TURN " + std::to_string((int)ceilf(std::max(0.0f, S.turn_s - S.turn_t)));
  if (t.goals) s += " x" + std::to_string(t.goals);
  return s;
}

void Seats::hud(Game& g, uint8_t* px, int w, int h, glm::vec2 pointer, bool fitted_scene, HudTextLayer* text_layer) {
  if (!g.seats || g.state != "play" || ((fitted_scene || text_layer) && g.pause_on) || (g.load_visible && !g.transfer_screen.empty()))
    return hud_draw(g, px, w, h, pointer, text_layer);
  Seats& S = *g.seats;
  auto fit = fitted_scene ? fit_picture(game_resolution, {w, h}) : PictureSize{w, h};
  auto r = S.rects(fit.w, fit.h);
  for (auto& pane : r) {
    pane.x += (w - fit.w) / 2;
    pane.y += (h - fit.h + 1) / 2;
  }
  auto put = [&](uint8_t* p, int pw, int ph, int i, float x, float y) {
    if (!Relay::look(g.rec).empty()) {
      // The blue/orange seat marker leaves space for the chamber name and captions.
      hud_put_fill(p, pw, ph, x, ph - 7.f - i * (r.size() == 1 ? 5.f : 0.f), 10, 3, glm::vec4(S.seat[i].colour, 1));
    } else hud_put_text(p, pw, ph, 8, x, y, glm::vec4(S.seat[i].colour, 1), label(S, i), 2);
  };
  if (r.size() == 1) { // shared or hotseat: the game's HUD, then each seat's line down the left
    hud_draw(g, px, w, h, pointer, text_layer);
    for (int i = 0; i < S.count; i++) put(px, w, h, i, 3, 3 + i * (hud_text_h(8) + 1.0f));
    return;
  }
  std::vector<uint8_t> tmp;
  for (size_t k = 0; k < r.size(); k++) { // each view's share drawn as a picture of its own (rows bottom first)
    const Rect& q = r[k];
    tmp.resize((size_t)q.w * q.h * 4);
    for (int row = 0; row < q.h; row++) memcpy(&tmp[(size_t)row * q.w * 4], px + ((size_t)(h - q.y - q.h + row) * w + q.x) * 4, (size_t)q.w * 4);
    if (k == 0) hud_draw(g, tmp.data(), q.w, q.h, pointer - glm::vec2(q.x, q.y), text_layer, {q.x, q.y});
    put(tmp.data(), q.w, q.h, (int)k, 3, 3);
    for (int row = 0; row < q.h; row++) memcpy(px + ((size_t)(h - q.y - q.h + row) * w + q.x) * 4, &tmp[(size_t)row * q.w * 4], (size_t)q.w * 4);
  }
  for (const Rect& q : r) { // the lines between the views
    if (q.x > 0) hud_put_fill(px, w, h, (float)q.x, (float)q.y, 1, (float)q.h, glm::vec4(0, 0, 0, 1));
    if (q.y > 0) hud_put_fill(px, w, h, (float)q.x, (float)q.y, (float)q.w, 1, glm::vec4(0, 0, 0, 1));
  }
}

std::string Seats::note(const Game& g) {
  const Seats& S = *g.seats;
  if (g.state != "play") return "";
  std::string s = S.view == "hotseat" ? " Hot seat: " + tag(S.live) + "'s turn (" + (g.ai ? "auto-player" : "player") + "), " + std::to_string((int)std::max(0.0f, S.turn_s - S.turn_t)) + " s left."
                                      : " Seats:";
  if (S.view == "hotseat") return s;
  glm::vec3 goal = g.rec.contains("goal") ? v3(g.rec["goal"]) : glm::vec3(1e30f);
  for (int i = 1; i < S.count; i++) {
    const Seat& t = S.seat[i];
    s += " " + tag(i) + (i == 0 && !g.ai ? " (player)" : " (auto-player)") + (none(goal) ? " explores" : " runs for the goal, " + std::to_string((int)flat(t.player.position, goal)) + " m to go") + (i + 1 < S.count ? ";" : ".");
  }
  return s;
}

json seat_achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("seats") || !rec["seats"].is_object() || !list.is_array()) return list;
  std::string view = rec["seats"].value("view", file().value("defaults", json::object()).value("view", "split"));
  for (json e : file().value("achievements", json::array()))
    if (!e.contains("views") || std::find(e["views"].begin(), e["views"].end(), view) != e["views"].end()) e.erase("views"), list.push_back(e);
  return list;
}
