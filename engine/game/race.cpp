// Base race_manager_ai (race.h). Laps, places and the rival driver in our own words (engine/judging/technique_notes/
// racing_tracks_laps_ai.md section 3): each racer only ever tests the line of its next checkpoint (forwards) and its
// last (backwards), so a cut across the infield or a reverse over the line never counts; how far round it is comes
// from its place on the segment between those two, never a search of the whole track. Places are a sort every step.
// Cost per step: a Ride::step and a few sums for each rival (8 racers: well under 0.1 ms).
#include "race.h"
#include "game.h"
#include "gdmath.h"
#include "ui_kit.h"
#include "library.h"
#include "pack.h"
#include <fstream>
#include <algorithm>
using nlohmann::json;
using namespace gd;

static float yaw_of(glm::vec3 d) { return atan2f(-d.x, -d.z); } // the yaw whose forward_at is d
static glm::vec3 across(glm::vec3 d) { return {-d.z, 0, d.x}; } // to the right of d (forward_at(y) x up)
static std::string clock_text(float t) {
  char b[24];
  snprintf(b, sizeof b, "%d:%04.1f", (int)(t / 60), fmodf(t, 60));
  return b;
}
static std::string nth(int n) { return std::to_string(n) + (n % 100 / 10 == 1 ? "TH" : n % 10 == 1 ? "ST" : n % 10 == 2 ? "ND" : n % 10 == 3 ? "RD" : "TH"); }

std::shared_ptr<Race> Race::make(const json& rec, std::shared_ptr<Rides>& rides) {
  if (!rec.is_object() || !rec.contains("race") || !rec["race"].is_object()) return nullptr;
  auto r = std::make_shared<Race>();
  json d = read_json(res_path("res://game/race.json"));
  r->spec = d.is_object() && d.contains("defaults") ? d["defaults"] : json::object();
  for (auto& [k, v] : rec["race"].items()) r->spec[k] = v;
  json& S = r->spec;
  r->width = S.value("width", 12.0f), r->laps = std::max(1, S.value("laps", 3));
  std::string kind = S.value("kind", "kart");
  if (!rides) { // no "vehicles": the player's own one of the kind
    json one = rec;
    one["vehicles"] = json::array({{{"kind", kind}}});
    rides = Rides::make(one);
  }
  if (!rides) return nullptr;
  for (int i = 0; i < (int)rides->list.size() && r->car < 0; i++)
    if (rides->list[i].kind == kind) r->car = i;
  if (r->car < 0) r->car = 0;
  json kinds = read_json(res_path("res://game/vehicles.json")), names = S.value("names", json::array()), skills = S.value("skills", json::array());
  json rivals = S.value("rivals", json(3));
  if (rivals.is_number()) {
    int n = std::clamp(rivals.get<int>(), 0, 7);
    rivals = json::array();
    for (int i = 0; i < n; i++) rivals.push_back(json::object());
  }
  r->racers.push_back(Racer{"YOU", true});
  for (int i = 0; i < (int)rivals.size(); i++) {
    json e = rivals[i].is_object() ? rivals[i] : json::object();
    if (!e.contains("kind")) e["kind"] = kind;
    Ride v;
    v.setup(e, kinds);
    if (!v.model) continue;
    Racer x;
    x.name = e.value("name", i < (int)names.size() ? names[i].get<std::string>() : "RIVAL " + std::to_string(i + 1));
    x.skill = e.value("skill", i < (int)skills.size() ? skills[i].get<float>() : 0.8f);
    x.lane = S.value("lane", 0.35f) * (i % 3 == 0 ? -1.0f : i % 3 == 1 ? 1.0f : 0.0f); // three lanes, so they do not drive in a line
    r->cars.push_back(std::move(v)), r->racers.push_back(x);
  }
  if (S.value("marker", "") != "") r->marker = load_glb(S["marker"], json::object());
  if (S.value("flag", "") != "") r->flag = load_glb(S["flag"], json::object());
  return r;
}

void Race::track(glm::vec3 start) {
  pts.clear();
  if (spec.contains("track") && spec["track"].is_array() && spec["track"].size() >= 3)
    for (auto& p : spec["track"]) pts.push_back({p[0].get<float>(), 0, p[p.size() - 1].get<float>()});
  else { // an oval whose first checkpoint is the start, run anticlockwise seen from above
    json o = spec.value("oval", json::object());
    float rx = o.value("rx", 45.0f), rz = o.value("rz", 28.0f);
    int n = std::max(4, o.value("points", 12));
    glm::vec3 c = start - glm::vec3(rx, 0, 0);
    for (int k = 0; k < n; k++) pts.push_back(c + glm::vec3(rx * cosf(k * 2 * (float)PI / n), 0, -rz * sinf(k * 2 * (float)PI / n)));
  }
  int n = (int)pts.size();
  s.assign(n, 0), dir.assign(n, glm::vec3(0));
  for (int i = 1; i < n; i++) s[i] = s[i - 1] + glm::distance(pts[i - 1], pts[i]);
  len = s[n - 1] + glm::distance(pts[n - 1], pts[0]);
  for (int i = 0; i < n; i++) dir[i] = normalized(normalized(pts[(i + 1) % n] - pts[i]) + normalized(pts[i] - pts[(i + n - 1) % n]));
}

float Race::meters(const Racer& r, glm::vec3 p) const {
  int n = (int)pts.size(), prev = ((r.passed - 1) % n + n) % n, next = r.passed % n;
  glm::vec3 a = pts[prev], b = pts[next], ab = b - a;
  float t = std::clamp(glm::dot(glm::vec3(p.x, 0, p.z) - a, ab) / std::max(1e-6f, glm::dot(ab, ab)), 0.0f, 1.0f);
  int loops = r.passed > 0 ? (r.passed - 1) / n : -1;
  return loops * len + s[prev] + t * glm::length(ab);
}

static int seg_at(const std::vector<float>& s, float len, float& m) { // the segment m (wrapped into the loop) is on
  m = fmodf(m, len);
  if (m < 0) m += len;
  int i = (int)s.size() - 1;
  while (i > 0 && s[i] > m) i--;
  return i;
}
glm::vec3 Race::point_at(float m, float lane) const {
  int i = seg_at(s, len, m), j = (i + 1) % (int)pts.size();
  glm::vec3 a = pts[i], b = pts[j];
  float sl = glm::distance(a, b);
  return a + (b - a) * ((m - s[i]) / std::max(sl, 1e-6f)) + across(normalized(b - a)) * lane * width * 0.5f;
}
glm::vec3 Race::way_at(float m) const {
  int i = seg_at(s, len, m);
  return normalized(pts[(i + 1) % (int)pts.size()] - pts[i]);
}

int Race::cross(const Racer& r, glm::vec3 a, glm::vec3 b, float* frac) const {
  int n = (int)pts.size();
  auto over = [&](int i, bool fwd) {
    glm::vec3 c = pts[i], d = dir[i];
    float sa = glm::dot(glm::vec3(a.x, 0, a.z) - c, d), sb = glm::dot(glm::vec3(b.x, 0, b.z) - c, d);
    bool side = fabsf(glm::dot(glm::vec3(b.x, 0, b.z) - c, across(d))) <= width * 0.5f;
    if (side && fwd && sa < 0 && sb >= 0 && frac) *frac = -sa / std::max(1e-6f, sb - sa);
    return side && (fwd ? sa < 0 && sb >= 0 : sa >= 0 && sb < 0);
  };
  if (over(r.passed % n, true)) return 1;
  if (r.passed > 0 && !r.done && over((r.passed - 1) % n, false)) return -1;
  return 0;
}

glm::vec3 Race::aim(const Racer& r, glm::vec3 p, float look) const {
  float m = meters(r, p);
  glm::vec3 on = point_at(m, 0);
  if (glm::distance(glm::vec3(p.x, 0, p.z), on) <= width * 0.5f) return point_at(m + look, r.lane);
  int next = r.passed % (int)pts.size(); // off the track: back to the line before the checkpoint it has yet to pass
  return pts[next] - dir[next] * std::min(look, 8.0f);
}

RideIn Race::drive(const Racer& r, const Ride& v, float top) const {
  RideIn in;
  float sp = v.forward_speed(), m = meters(r, v.pos);
  json lk = spec.value("look", json{0.6, 6, 22});
  float look = std::clamp(sp * lk[0].get<float>(), lk[1].get<float>(), lk[2].get<float>());
  glm::vec3 d = aim(r, v.pos, look) - v.pos;
  float err = angle_difference(v.yaw, yaw_of(d)); // > 0: the line is to the left
  in.steer = std::clamp(-err * 2.5f, -1.0f, 1.0f);
  float bend = acosf(std::clamp(glm::dot(way_at(m), way_at(m + spec.value("brake_look", 22.0f))), -1.0f, 1.0f));
  float want = top * glm::mix(1.0f, spec.value("corner", 0.6f), std::min(1.0f, bend / (float)(PI / 2)));
  in.throttle = sp < want ? 1.0f : sp > want + 1.5f ? -0.4f : 0.1f;
  return in;
}

Ride* Race::ride_of(Game& g, int i) {
  if (i == 0) return g.rides && car < (int)g.rides->list.size() ? &g.rides->list[car] : nullptr;
  return &cars[i - 1];
}

void Race::setup(Game& g) {
  armed = true, phase = "grid", clock = end_t = 0, count = spec.value("countdown", 3.0f);
  track(v3(g.rec.value("start", json{0, 0, 0})));
  RideEnv e = g.rides->env(g);
  glm::vec3 d = dir[0], side = across(d);
  json gr = spec.value("grid", json{4, 6});
  int n = (int)racers.size(), slot = spec.value("slot", -1);
  slot = slot < 0 || slot >= n ? n - 1 : slot;
  for (int i = 0, k = 0; i < n; i++) {
    int place = i == 0 ? slot : (k == slot ? ++k : k), row = place / 2; // rivals fill the places the player is not in
    if (i > 0) k++;
    glm::vec3 p = pts[0] - d * (gr[1].get<float>() * (row + 0.5f)) + side * (gr[0].get<float>() * (place % 2 ? 0.5f : -0.5f));
    p.y = e.ground(p.x, p.z, 1e9f);
    if (p.y < -1e8f) p.y = 0;
    Racer& r = racers[i];
    r.place = place + 1, r.passed = 0, r.done = r.wrong = false, r.time = r.best = r.lap_start = r.wrong_t = r.lost_t = 0, r.resets = 0, r.band = 1, r.last = p;
    Ride* v = ride_of(g, i);
    if (!v) continue;
    if (i == 0 && g.rides->riding >= 0) g.rides->leave(g);
    v->pos = v->prev = v->home = p, v->vel = glm::vec3(0), v->yaw = v->prev_yaw = v->cam_yaw = v->prev_cam = yaw_of(d), v->ground = true, v->drifting = false, v->left_t = 0;
    if (i > 0) v->spec["top"] = v->num("base_top", v->num("top", 20)), v->spec["base_top"] = v->num("top", 20);
    if (i == 0) g.player.position = p, g.rides->enter(g, car), g.yaw = v->yaw;
  }
  marks.clear(), flags.clear();
  for (int i = 0; i < (int)pts.size(); i++)
    for (float sd : {-0.5f, 0.5f}) {
      glm::vec3 p = pts[i] + across(dir[i]) * sd * width;
      p.y = e.ground(p.x, p.z, 1e9f);
      if (p.y < -1e8f) p.y = 0;
      (i == 0 ? flags : marks).push_back(glm::rotate(glm::translate(glm::mat4(1), p), yaw_of(dir[i]), {0, 1, 0}));
    }
}

static void finish_awards(Game& g, const json& rules, int place, float time) {
  const auto prizes = rules.find("finish_prizes");
  if (prizes != rules.end() && prizes->is_array() && place > 0 && place <= (int)prizes->size()) {
    const auto& p = (*prizes)[place - 1];
    if (p.is_object()) {
      const double score = p.value("score", 0.0), bonus = p.value("money", 0.0);
      Ui::set(g, "race_score", score);
      Ui::set(g, "race_reward", g.pack ? g.pack->credit(bonus) : 0);
    }
  }
  const auto medals = rules.find("medals");
  if (medals == rules.end() || !medals->is_array()) return;
  int earned = -1;
  for (size_t i = 0; i < medals->size(); ++i)
    if ((*medals)[i].is_object() && time <= (*medals)[i].value("time", 0.0)) {
      earned = (int)i;
      break;
    }
  Ui::set(g, "race_medal", earned);

  const std::string file = user_file("race_best_times.json");
  json record = json::object();
  try { std::ifstream in(file); if (in) in >> record; } catch (const json::exception&) { record = json::object(); }
  if (!record.is_object()) record = json::object();
  const std::string course = rules.value("course_id", g.rec.value("prompt", g.rec.value("title", "")));
  double best = record.contains(course) && record[course].is_number() ? record[course].get<double>() : 0;
  if (best <= 0 || time < best) {
    best = time;
    record[course] = best;
    write_atomic(file, record.dump(1));
  }
  Ui::set(g, "race_best", best);
}

void Race::tick(Game& g, float dt) {
  if (g.state != "play") return void(armed = false);
  if (g.pause_on || !g.rides) return;
  if (!armed) setup(g);
  Ride* me = ride_of(g, 0);
  if (!me) return;
  if (g.ai && g.rides->riding != car && phase != "done") me->left_t = 0, g.player.position = me->pos, g.rides->enter(g, car); // the auto-player never races on foot
  RideEnv e = g.rides->env(g);
  if (phase == "grid") {
    int was = (int)ceilf(count);
    count -= dt;
    if (g.rides->riding == car) me->pos = me->prev = racers[0].last, me->vel = glm::vec3(0), g.player.position = me->pos; // held on the grid
    if ((int)ceilf(count) != was && g.sfx) g.sfx(count <= 0 ? "powerup" : "ui_select");
    if (count > 0) return;
    phase = "race", clock = 0;
    g.happened("race_start", std::to_string(racers.size()));
  }
  clock += dt;
  int n = (int)pts.size(), finish = laps * n + 1;
  float mine = meters(racers[0], me->pos);
  for (int i = 0; i < (int)racers.size(); i++) {
    Racer& r = racers[i];
    Ride& v = *ride_of(g, i);
    if (i > 0) { // a rival: rubber-banded by its gap to the player while the player races, then driven a step
      json rb = spec.value("rubber", json::object());
      float gap = meters(r, v.pos) - mine;
      r.band = racers[0].done ? 1.0f : gap > rb.value("ahead", 30.0f) ? rb.value("ease", 0.9f) : gap < -rb.value("behind", 25.0f) ? rb.value("catch", 1.06f) : 1.0f;
      float top = v.num("base_top", 20) * r.skill * r.band;
      v.spec["top"] = top;
      v.step(dt, r.done ? RideIn{-1, 0} : drive(r, v, top), e);
      float m = meters(r, v.pos);
      bool off = glm::distance(glm::vec3(v.pos.x, 0, v.pos.z), point_at(m, 0)) > width || (fabsf(v.forward_speed()) < 1 && !r.done);
      if (!r.done && (r.lost_t = off ? r.lost_t + dt : 0) > spec.value("lost", 2.5f)) { // lost or wedged: back on its line, facing along it
        glm::vec3 p = point_at(m, r.lane);
        p.y = e.ground(p.x, p.z, 1e9f);
        v.pos = v.prev = r.last = p.y < -1e8f ? glm::vec3(p.x, v.pos.y, p.z) : p, v.vel = glm::vec3(0), v.yaw = v.prev_yaw = yaw_of(way_at(m)), r.lost_t = 0, r.resets++;
      }
    }
    float frac = 1;
    if (!r.done) switch (cross(r, r.last, v.pos, &frac)) {
      case 1: {
        r.passed++;
        bool lap_done = r.passed > 1 && (r.passed - 1) % n == 0;
        float at = clock - dt * (1 - frac), t = at - r.lap_start; // the moment it crossed, within the step
        if (lap_done) {
          r.best = r.best > 0 ? std::min(r.best, t) : t, r.lap_start = at;
          if (r.player) g.happened("lap", std::to_string((r.passed - 1) / n));
        }
        if (r.passed >= finish) {
          r.done = true, r.time = at;
          int place = 1;
          for (auto& o : racers) place += &o != &r && o.done && o.time <= at;
          if (r.player) {
            phase = "done", end_t = 0;
            finish_awards(g, spec, place, at);
            g.happened("finish", std::to_string(place));
            if (place == 1) g.happened("race_won", "");
            if (g.sfx) g.sfx(place == 1 ? "level_clear" : "goal");
          }
        } else if (r.player) {
          g.happened("checkpoint", std::to_string(r.passed % n));
          if (g.sfx) g.sfx("checkpoint");
          if (!g.ai && lap_done) g.hud = "LAP " + std::to_string(lap(r)) + " / " + std::to_string(laps) + "   LAST " + clock_text(t), g.hud_t = 1.5f;
        }
        break;
      }
      case -1: r.passed--; break;
    }
    // facing back along the line while moving: WRONG WAY after a while, cleared as soon as it faces round again
    float off = glm::degrees(acosf(std::clamp(glm::dot(forward_at(v.yaw), way_at(meters(r, v.pos))), -1.0f, 1.0f)));
    json w = spec.value("wrong", json{100, 80, 1});
    if (off > w[0].get<float>() && glm::length(glm::vec2(v.vel.x, v.vel.z)) > 2) r.wrong_t += dt;
    else if (off < w[1].get<float>()) r.wrong_t = 0;
    r.wrong = r.wrong_t > w[2].get<float>();
    r.last = v.pos;
  }
  std::vector<int> order(racers.size());
  for (int i = 0; i < (int)order.size(); i++) order[i] = i;
  std::vector<float> m(racers.size());
  for (int i = 0; i < (int)racers.size(); i++) m[i] = racers[i].m = meters(racers[i], ride_of(g, i)->pos);
  std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
    const Racer &x = racers[a], &y = racers[b];
    if (x.done != y.done) return x.done;
    return x.done ? x.time < y.time : m[a] > m[b];
  });
  for (int k = 0; k < (int)order.size(); k++) racers[order[k]].place = k + 1;
  if (phase == "done" && (end_t += dt) > (Ui::results_enabled(g, "race") ? 0.0f : spec.value("results", 4.0f))) { // the results stood long enough: the race is over
    std::string t = "RACE OVER\n\n";
    for (int k : order) t += nth(racers[k].place) + "  " + racers[k].name + "  " + (racers[k].done ? clock_text(racers[k].time) : "--") + "\n";
    g.wins++, g.happened("win", ""), g.state = "win", g._t = 0, g.hud = t + "\nRUNS: " + std::to_string(g.wins);
  }
}

glm::vec3 Race::bot(Game& g, glm::vec3 want) const {
  if (phase == "grid" || phase == "done") return glm::vec3(0);
  if (phase != "race" || !g.rides || g.rides->riding != car) return want;
  const Ride& v = g.rides->list[car];
  json lk = spec.value("look", json{0.6, 6, 22});
  float look = std::clamp(v.forward_speed() * lk[0].get<float>(), lk[1].get<float>(), lk[2].get<float>());
  glm::vec3 d = aim(racers[0], v.pos, look) - v.pos;
  return normalized(glm::vec3(d.x, 0, d.z));
}

void Race::plan(const Game& g, std::string& goal, std::string& how) const {
  if (phase == "off" || racers.empty() || !g.rides) return;
  const Racer& me = racers[0];
  goal = racers.size() > 1 ? "win the race (" + std::to_string(laps) + " laps against " + std::to_string(racers.size() - 1) + " rivals)" : "set the best time (" + std::to_string(laps) + " laps against the clock)";
  if (phase == "grid") return void(how = "wait on the grid for the start (" + std::to_string((int)ceilf(count)) + ")");
  if (phase == "done") return void(how = "finished " + nth(me.place) + ": watch the results");
  const Ride& v = g.rides->list[car];
  float mine = meters(me, v.pos);
  int next = me.passed % (int)pts.size();
  char b[200];
  snprintf(b, sizeof b, "race on the line: %s of %zu, lap %d/%d, checkpoint %d in %d m", nth(me.place).c_str(), racers.size(), lap(me), laps, next, (int)glm::distance(glm::vec3(v.pos.x, 0, v.pos.z), pts[next]));
  how = b;
  const Racer* front = nullptr; // the racer one place ahead
  for (auto& r : racers) if (r.place == me.place - 1) front = &r;
  if (front) {
    float gap = front->done ? 0 : front->m - mine;
    snprintf(b, sizeof b, ", %s %d m ahead", front->name.c_str(), (int)gap);
    how += b;
  }
  if (me.wrong) how += ", turning round (wrong way)";
}

void Race::draw(const Game& g) const {
  if (phase == "off") return;
  float sh = 1; // the rivals are drawn the same share of their last step as the player's ride (vehicle.cpp share)
  if (g.rides && g.rides->riding == car) {
    const Ride& v = g.rides->list[car];
    glm::vec3 d = v.pos - v.prev;
    if (glm::dot(d, d) > 1e-8f) sh = std::clamp(glm::dot(g.player.position - v.prev, d) / glm::dot(d, d), 0.0f, 1.0f);
  }
  for (const Ride& v : cars) // shortcut: the wheels do not spin or steer on rivals (Rides::draw's wheel loop), share it if it shows
    model_draw(*v.model, glm::scale(v.at(glm::mix(v.prev, v.pos, sh), lerp_angle(v.prev_yaw, v.yaw, sh)), glm::vec3(v.num("scale", 1))));
  if (marker) for (auto& m : marks) model_draw(*marker, m);
  if (flag) for (auto& m : flags) model_draw(*flag, m);
}

void Race::hud(const Game& g, UiCanvas& cv) const {
  if (phase == "off" || racers.empty() || g.state != "play") return;
  const Racer& me = racers[0];
  char b[64];
  Ui::panel(cv, 4, 4, 92, 38);
  snprintf(b, sizeof b, "POS %d/%zu", me.place, racers.size());
  Ui::text(cv, 8, 7, b);
  snprintf(b, sizeof b, "LAP %d/%d", lap(me), laps);
  Ui::text(cv, 8, 17, b);
  if (Ui::native_timer(g, "race")) Ui::text(cv, 8, 27, "TIME " + clock_text(me.done ? me.time : clock));
  if (me.best > 0) Ui::text(cv, 100, 7, "BEST " + clock_text(me.best));
  float w = (float)cv.w;
  if (phase == "grid") Ui::text(cv, 0, cv.h * 0.25f, std::to_string((int)ceilf(count)), glm::vec4(1, 0.85f, 0.2f, 1), 16, 1, w); // above the hint line in the middle
  else if (phase == "race" && clock < 1) Ui::text(cv, 0, cv.h * 0.25f, "GO!", glm::vec4(0.3f, 1, 0.3f, 1), 16, 1, w);
  if (me.wrong && phase == "race") Ui::text(cv, 0, cv.h * 0.45f, "WRONG WAY", glm::vec4(1, 0.3f, 0.2f, 1), 8, 1, w);
  if (phase == "done") { // the results board
    std::vector<const Racer*> by;
    for (auto& r : racers) by.push_back(&r);
    std::sort(by.begin(), by.end(), [](const Racer* a, const Racer* b) { return a->place < b->place; });
    float x = w * 0.5f - 70, y = 50;
    Ui::panel(cv, x, y, 140, 16 + 10.0f * by.size());
    Ui::text(cv, x, y + 3, "RESULTS", glm::vec4(1, 0.85f, 0.2f, 1), 8, 1, 140);
    for (size_t k = 0; k < by.size(); k++) {
      glm::vec4 c = by[k]->player ? glm::vec4(1, 0.85f, 0.2f, 1) : glm::vec4(1);
      Ui::text(cv, x + 6, y + 14 + 10.0f * k, nth(by[k]->place) + " " + by[k]->name, c);
      Ui::text(cv, x + 6, y + 14 + 10.0f * k, by[k]->done ? clock_text(by[k]->time) : "--", c, 8, 2, 128);
    }
  }
}

json Race::save() const {
  json rs = json::array(), cs = json::array();
  for (auto& r : racers) rs.push_back({r.passed, r.done, r.time, r.best, r.lap_start, r.last.x, r.last.y, r.last.z});
  for (auto& v : cars) cs.push_back({v.pos.x, v.pos.y, v.pos.z, v.vel.x, v.vel.y, v.vel.z, v.yaw});
  return {{"phase", phase}, {"clock", clock}, {"count", count}, {"end_t", end_t}, {"racers", rs}, {"cars", cs}};
}

void Race::load(Game& g, const json& j) {
  if (!j.is_object() || g.state != "play") return;
  Ride* me = ride_of(g, 0);
  if (!me) return;
  glm::vec3 pos = me->pos, vel = me->vel;
  float yaw = me->yaw;
  bool rode = g.rides->riding == car;
  setup(g); // the track and the grid, then the moment it was at (the player's ride as Rides::load put it)
  if (!rode) g.rides->leave(g);
  me->pos = me->prev = pos, me->vel = vel, me->yaw = me->prev_yaw = me->cam_yaw = me->prev_cam = yaw;
  if (rode) g.player.position = pos;
  phase = j.value("phase", "race"), clock = j.value("clock", 0.0f), count = j.value("count", 0.0f), end_t = j.value("end_t", 0.0f);
  for (size_t i = 0; i < racers.size() && i < j["racers"].size(); i++) {
    const json& s = j["racers"][i];
    Racer& r = racers[i];
    r.passed = s[0], r.done = s[1], r.time = s[2], r.best = s[3], r.lap_start = s[4], r.last = {s[5], s[6], s[7]};
  }
  for (size_t i = 0; i < cars.size() && i < j["cars"].size(); i++) {
    const json& s = j["cars"][i];
    cars[i].pos = cars[i].prev = {s[0], s[1], s[2]}, cars[i].vel = {s[3], s[4], s[5]}, cars[i].yaw = cars[i].prev_yaw = s[6];
  }
}
