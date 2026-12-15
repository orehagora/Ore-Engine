// ball_sport_team_ai (sport.h): two teams of AI players, roles, passing, switching, offside, fouls, shot clock.
#include "sport.h"
#include "game.h"
#include "gdmath.h"
#include "gl.h"
#include "motion.h"
#include "physics.h"
#include "ps1.h"
#include "sandbox.h"
#include "ui_kit.h"
#include <SDL3/SDL_keyboard.h>
#include <algorithm>
using nlohmann::json;
using namespace gd;

glm::mat4 camera(const Game& g);

static const glm::vec3 UPV(0, 1, 0);
static glm::vec3 hzv(glm::vec3 v) { return {v.x, 0, v.z}; }
static float jnum(const json& j, const char* k, float fb) { return j.is_object() && j.contains(k) && j[k].is_number() ? j[k].get<float>() : fb; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(hzv(a - b)); }
static float rnd(int a, int b) { // 0..1, the same for the same pair
  uint32_t h = (uint32_t)a * 2654435761u ^ (uint32_t)b * 40503u;
  h ^= h >> 13, h *= 0x5bd1e995u, h ^= h >> 15;
  return (h & 0xffff) / 65535.0f;
}

std::shared_ptr<Sport> Sport::make(const json& rec) {
  if (!rec.is_object() || !rec.contains("sport") || !rec["sport"].is_object() || !rec.contains("physics")) return nullptr; // the ball is the physics base's
  auto s = std::make_shared<Sport>();
  s->spec = rec["sport"];
  return s;
}

const json* CourtCamera::profiles(const json& rec) {
  const auto views = rec.find("camera_views");
  if (views == rec.end() || !views->is_object()) return nullptr;
  const auto court = views->find("court");
  if (court == views->end() || !court->is_array() || court->size() < 2) return nullptr;
  const bool valid = std::all_of(court->begin(), court->end(), [](const auto& profile) {
    if (!profile.is_object() || !profile.contains("label") || !profile["label"].is_string()) return false;
    return profile.contains("mode") && (profile["mode"] == "baseline" || profile["mode"] == "sideline");
  });
  return valid ? &*court : nullptr;
}

static const json* broadcast_view(const json& rec) {
  const auto view = rec.find("sport_broadcast");
  return view != rec.end() && view->is_object() && view->contains("label") && (*view)["label"].is_string() &&
         view->contains("mode") && (*view)["mode"] == "sideline" ? &*view : nullptr;
}

static size_t court_camera_index(const Game& g, size_t count) {
  const double value = Ui::value(g, "court_camera_view");
  return std::isfinite(value) ? (size_t)std::clamp(value, 0.0, double(count - 1)) : 0;
}

const json* CourtCamera::selected(const Game& g) {
  if (!g.sport || g.sport->ball < 0) return nullptr;
  const auto* choices = profiles(g.rec);
  const auto* broadcast = broadcast_view(g.rec);
  if (!choices) return broadcast;
  const size_t index = court_camera_index(g, choices->size() + (broadcast != nullptr));
  return broadcast && index == choices->size() ? broadcast : &(*choices)[index];
}

std::string CourtCamera::label(const Game& g) {
  const auto* view = selected(g);
  return view ? view->at("label").get<std::string>() : std::string{};
}

void CourtCamera::cycle(Game& g) {
  const auto* choices = g.sport ? profiles(g.rec) : nullptr;
  if (!choices) return;
  const size_t count = choices->size() + (broadcast_view(g.rec) != nullptr);
  Ui::set(g, "court_camera_view", (court_camera_index(g, count) + 1) % count);
  g.happened("camera_view", label(g));
}

bool CourtCamera::pose(const Game& g, glm::mat4& camera) {
  const auto* view = selected(g);
  if (!view) return false;
  const auto& sport = *g.sport;
  const glm::vec3 center(sport.cx, sport.y0, sport.cz);
  glm::vec3 play = g.player.position;
  if (g.phys && sport.ball >= 0 && sport.ball < (int)g.phys->bodies.size())
    play = glm::mix(play, g.phys->bodies[sport.ball].p,
                    std::clamp(jnum(*view, "ball_weight", 0.6f), 0.0f, 1.0f));
  play.x = std::clamp(play.x, center.x - sport.W * 0.4f, center.x + sport.W * 0.4f);
  play.z = std::clamp(play.z, center.z - sport.L * 0.4f, center.z + sport.L * 0.4f);
  play.y = center.y;
  const float follow = std::clamp(jnum(*view, "follow", 0.25f), 0.0f, 1.0f);
  const float height = std::clamp(jnum(*view, "height", 5), 0.6f, 40.0f);
  const float distance = std::clamp(jnum(*view, "distance", 4), 0.3f, 40.0f);
  const bool baseline = view->at("mode") == "baseline";
  const glm::vec3 focus = glm::mix(center, play, follow) + UPV;
  glm::vec3 eye = center + UPV * height;
  if (baseline) eye.z += 0.5f * sport.L + distance, eye.x = focus.x;
  else eye.x += 0.5f * sport.W + distance, eye.z = focus.z;
  camera = glm::inverse(glm::lookAt(eye, focus, UPV));
  return true;
}

float CourtCamera::fov(const Game& g) {
  const auto* view = selected(g);
  return view ? std::clamp(jnum(*view, "fov", 58), 25.0f, 100.0f) : 0.0f;
}

glm::vec3 Sport::basket_of(int team) const {
  return goal_of(team) + glm::vec3(0, c.gh, -basket_direction(team) * 1.25f);
}

bool Sport::outside_arc(int team, glm::vec3 at) const {
  const auto basket = basket_of(team);
  return flat(at, basket) > arc_radius ||
         (corner_width > 0 && fabsf(at.x - basket.x) > corner_width &&
          att(team, at) >= att(team, basket) - sqrtf(std::max(0.0f, arc_radius * arc_radius - corner_width * corner_width)));
}

int Sport::basket_points(int team, glm::vec3 origin, bool free_throw) const {
  return free_throw ? foul_points : outside_arc(team, origin) ? outside_points : inside_points;
}

bool Sport::target_won(int team) const {
  return c.win > 0 && score[team] >= c.win && score[team] - score[1 - team] >= win_margin;
}

static bool rim_crossing(glm::vec3 from, glm::vec3 to, glm::vec3 rim, float clearance) {
  if (from.y <= rim.y || to.y > rim.y || clearance <= 0) return false;
  const auto at = glm::mix(from, to, (from.y - rim.y) / (from.y - to.y));
  return flat(at, rim) <= clearance;
}

bool Sport::offside(float receiver, float ball, std::vector<float> opp) {
  if (opp.size() < 2) return false;
  std::sort(opp.begin(), opp.end(), std::greater<float>());
  return receiver > 0 && receiver > ball + 0.05f && receiver > opp[1]; // in their half, ahead of the ball, ahead of all but one of them
}

static std::vector<std::string> default_roles(int n) {
  static const std::vector<std::vector<std::string>> by = {{"fwd"}, {"def", "fwd"}, {"def", "mid", "fwd"}, {"keeper", "def", "mid", "fwd"}, {"keeper", "def", "def", "mid", "fwd"}, {"keeper", "def", "def", "mid", "mid", "fwd"}};
  return by[std::clamp(n, 1, 6) - 1];
}

void Sport::setup(Game& g) {
  agents.clear();
  passes = 0;
  if (g.ui) {
    for (auto it = g.ui->vars.begin(); it != g.ui->vars.end();)
      if (it.key().starts_with("sport_results_")) it = g.ui->vars.erase(it);
      else ++it;
  }
  score[0] = score[1] = 0, steps = 0, clock = pause = poss = sw_cool = 0, over = false, last_team = last_agent = pend_to = pend_from = -1, said = goal_line = doing = "";
  Physics& P = *g.phys;
  ball = spec.contains("ball") && spec["ball"].is_string() && !spec["ball"].get<std::string>().empty() ? P.find(spec["ball"]) : -1;
  for (int i = 0; ball < 0 && i < (int)P.bodies.size(); i++) if (P.bodies[i].sphere) ball = i;
  const json pit = spec.value("pitch", json::object()), gl = spec.value("goal", json::object()), kk = spec.value("kick", json::object()), rl = spec.value("rules", json::object());
  W = pit.contains("size") && pit["size"].size() > 1 ? pit["size"][0].get<float>() : 24, L = pit.contains("size") && pit["size"].size() > 1 ? pit["size"][1].get<float>() : 36;
  glm::vec3 at = g.player.position;
  cx = at.x + (pit.contains("centre") && pit["centre"].size() > 1 ? pit["centre"][0].get<float>() : 0), cz = at.z + (pit.contains("centre") && pit["centre"].size() > 1 ? pit["centre"][1].get<float>() : -L * 0.5f), y0 = at.y;
  c = Cfg();
  hoops = gl.contains("mode") && gl["mode"] == "hoop";
  c.speed = jnum(spec, "speed", c.speed), c.range = jnum(spec, "shoot_range", c.range), c.skill = jnum(spec, "skill", c.skill);
  c.pass = jnum(kk, "pass", c.pass), c.shoot = jnum(kk, "shoot", c.shoot), c.lift = jnum(kk, "lift", c.lift), c.reach = jnum(kk, "reach", c.reach);
  c.gw = jnum(gl, "width", c.gw), c.gh = jnum(gl, "height", c.gh);
  c.offside = rl.value("offside", true), c.foul = rl.value("foul", true), c.shot_clock = jnum(rl, "shot_clock", 0), c.win = jnum(rl, "win", 3), c.time = jnum(rl, "time", 0);
  const auto shot = g.rec.find("sport_shot_clock");
  if (shot != g.rec.end())
    c.shot_clock = *shot == false ? 0 : std::clamp(jnum(*shot, "seconds", c.shot_clock), 0.0f, 300.0f);
  switching = !g.rec.contains("sport_player_switch") || g.rec["sport_player_switch"] != false;
  points_at_buzzer = g.rec.contains("sport_points_result") && g.rec["sport_points_result"] == true;
  const auto periods = g.rec.value("sport_periods", json(false));
  regulation_periods = (int)std::clamp(jnum(periods, "count", 1), 1.0f, 32.0f);
  c.time = std::clamp(jnum(periods, "seconds", c.time), 0.0f, 3600.0f);
  period_break = std::clamp(jnum(periods, "break_seconds", 1.5f), 0.0f, 120.0f);
  overtime_seconds = std::clamp(jnum(g.rec.value("sport_overtime", json(false)), "seconds", 0), 0.0f, 3600.0f);
  period = 1;
  period_clock = 0;
  if (points_at_buzzer) c.win = 0;
  const auto scoring = g.rec.value("sport_hoop_scoring", json(nullptr));
  hoop_scoring = hoops && (scoring.is_object() || scoring == false);
  arc_radius = std::clamp(jnum(scoring, "arc", jnum(gl, "long_range", 6.75f)), 1.0f, 40.0f);
  corner_width = std::clamp(jnum(scoring, "corner", 0), 0.0f, arc_radius);
  inside_points = (int)std::clamp(jnum(scoring, "inside", 2), 1.0f, 10.0f);
  outside_points = (int)std::clamp(jnum(scoring, "outside", scoring == false ? inside_points : 3), 1.0f, 10.0f);
  foul_points = (int)std::clamp(jnum(scoring, "free_throw", 1), 1.0f, 10.0f);
  const auto throws = g.rec.value("sport_free_throws", json(false));
  throw_release_target = hoops && throws.is_object() ? std::clamp(jnum(throws, "release", 0.64f), 0.2f, 2.0f) : 0;
  throw_window = std::clamp(jnum(throws, "window", 0.15f), 0.05f, 0.5f);
  throw_count = 0;
  throw_shooter = shot_team = -1;
  const auto fouls = g.rec.value("sport_fouls", json(false));
  foul_out = (int)std::clamp(jnum(fouls, "personal_limit", 0), 0.0f, 30.0f);
  bonus_from = (int)std::clamp(jnum(fouls, "bonus_from", 0), 0.0f, 30.0f);
  bonus_shots = (int)std::clamp(jnum(fouls, "bonus_shots", 2), 1.0f, 3.0f);
  team_fouls[0] = team_fouls[1] = 0;
  scoreboard = g.rec.value("sport_scoreboard", json(false)) == true;
  half_court = hoops && g.rec.value("sport_half_court", json(false)) == true;
  live_edges = g.rec.value("sport_live_edges", json(false)) == true;
  clear_arc = hoops && g.rec.value("sport_clear_arc", json(false)) == true;
  needs_clear = clear_arc;
  const auto target = g.rec.value("sport_target_score", json(false));
  c.win = jnum(target, "target", c.win);
  win_margin = (int)std::clamp(jnum(target, "margin", 1), 1.0f, 24.0f);
  if (live_edges) {
    c.time = c.shot_clock = 0;
    c.foul = false;
    regulation_periods = 1;
    overtime_seconds = 0;
  }
  if (half_court) c.offside = false;
  directed_pass = g.rec.contains("sport_passing") && g.rec["sport_passing"] == true;
  pass_styles = g.rec.contains("sport_pass_styles") && g.rec["sport_pass_styles"] == true;
  pass_icons = g.rec.contains("sport_pass_icons") && g.rec["sport_pass_icons"] == true;
  pass_style = PassStyle::chest;
  style_was = s_was = p_was = false;
  icon_was = 0;
  c.role = {{"keeper", {0.04f, 0}}, {"def", {0.24f, 0.35f}}, {"mid", {0.5f, 0.55f}}, {"fwd", {0.72f, 0.45f}}};
  if (spec.contains("roles") && spec["roles"].is_object())
    for (auto& [k, v] : spec["roles"].items()) c.role[k] = {jnum(v, "depth", c.role.count(k) ? c.role[k].x : 0.5f), jnum(v, "follow", c.role.count(k) ? c.role[k].y : 0.4f)};
  for (int t = 0; t < 2; t++) {
    json tj = spec.contains("teams") && spec["teams"].is_array() && (int)spec["teams"].size() > t ? spec["teams"][t] : json::object();
    names[t] = tj.value("name", t ? "BLUE" : "RED"), colours[t] = tj.value("colour", t ? "#3060e0" : "#d84030");
    const auto* roster = g.rec.contains("sport_roster") ? &g.rec["sport_roster"] : nullptr;
    const int n = (int)std::clamp(roster ? jnum(*roster, "players_per_team", (float)tj.value("size", 3)) :
                                            (float)tj.value("size", 3), 1.0f, 6.0f);
    std::vector<std::string> roles = tj.contains("roles") && tj["roles"].is_array() && !tj["roles"].empty() ? tj["roles"].get<std::vector<std::string>>() : default_roles(n);
    for (int i = 0; i < n; i++) {
      Agent a;
      a.team = t, a.role = roles[std::min(i, (int)roles.size() - 1)];
      a.lane = a.role == "keeper" || n == 1 ? 0 : 0.6f * (2.0f * i / std::max(1, n - 1) - 1);
      agents.push_back(a);
    }
  }
  for (int i = (int)agents.size() - 1; i >= 0; i--) if (agents[i].team == 0) { agents[i].avatar = true, ctl = i; break; } // the body is team 0's last
  const int bench = foul_out > 0 ? (int)std::clamp(jnum(fouls, "reserves_per_team", 0), 0.0f, 12.0f) : 0;
  for (int team = 0; team < 2; ++team)
    for (int i = 0; i < bench; ++i) {
      Agent reserve;
      reserve.team = team;
      reserve.role = "mid";
      reserve.available = false;
      reserve.reserve = true;
      agents.push_back(reserve);
    }
  if (ball >= 0) _kickoff(g, 0);
}

void Sport::_event(Game& g, const std::string& e, const std::string& w) { if (g.happened) g.happened(e, w); }

// everybody to their own half on their role's line, the ball in the middle
void Sport::_kickoff(Game& g, int team) {
  for (Agent& a : agents) {
    if (!a.available) continue;
    glm::vec2 r = c.role.count(a.role) ? c.role[a.role] : glm::vec2(0.5f, 0.4f);
    a.home = {cx + a.lane * W * 0.5f, y0, cz + dirz(a.team) * (std::min(r.x, 0.46f) - 0.5f) * L};
    if (half_court) {
      a.home.z = cz + L * (a.team == team ? 0.31f - 0.26f * r.x : 0.03f - 0.27f * r.x);
      if (a.avatar && a.team == team) a.home = {cx, y0, cz + L * 0.33f};
    }
    a.pos = a.home, a.vel = glm::vec3(0), a.stun = a.cool = 0, a.yaw = half_court ? 0 : a.team ? (float)PI : 0;
    if (a.avatar) g.player.position = {a.pos.x, g.player.position.y, a.pos.z}, g.player.velocity = glm::vec3(0);
  }
  restart(g, team, {cx, y0, cz + (half_court ? L * 0.32f : 0.0f)}, "KICKOFF", 1.5);
  _event(g, "kickoff", names[team]);
}

void Sport::restart(Game& g, int team, glm::vec3 at, const std::string& why, double secs) {
  PBody& b = g.phys->bodies[ball];
  at.x = std::clamp(at.x, cx - W * 0.5f + 1, cx + W * 0.5f - 1), at.z = std::clamp(at.z, cz - L * 0.5f + 1.5f, cz + L * 0.5f - 1.5f);
  b.p = {at.x, y0 + b.r, at.z}, b.v = b.w = glm::vec3(0), g.phys->wake(b);
  previous_ball = shot_origin = b.p;
  shot_team = -1;
  needs_clear = clear_arc;
  last_team = team, last_agent = pend_to = pend_from = -1, poss = 0, pause = secs;
  say(why);
}

int Sport::pick_pass(const Game& g, int from) const {
  const Agent& a = agents[from];
  int best = -1, k = 0;
  float bs = -1e9f;
  std::vector<float> opp;
  for (const Agent& o : agents) if (o.available && o.team != a.team) opp.push_back(att(a.team, o.pos));
  glm::vec3 B = g.phys->bodies[ball].p;
  for (int j = 0; j < (int)agents.size(); j++) {
    const Agent& r = agents[j];
    if (!r.available || j == from || r.team != a.team || r.stun > 0) continue;
    float gain = att(a.team, r.pos) - att(a.team, a.pos), d = flat(r.pos, a.pos);
    bool open = true, off = c.offside && offside(att(a.team, r.pos), att(a.team, B), opp);
    for (const Agent& o : agents) if (o.available && o.team != a.team && flat(o.pos, r.pos) < 3) open = false;
    if (gain < -1.0f || d > 22 || !open || (off && rnd(steps, from) < c.skill)) continue; // a careless pass now and then goes to one who is offside
    float s = gain - 0.2f * d;
    if (s > bs) bs = s, best = j;
    k++;
  }
  return best;
}

void Sport::_kick(Game& g, int i, glm::vec3 to, float speed, float lift) {
  PBody& b = g.phys->bodies[ball];
  b.v = glm::vec3(0);
  g.phys->wake(b);
  g.phys->kick(ball, hzv(to - b.p), speed, lift);
  agents[i].cool = 0.45f, last_team = agents[i].team, last_agent = i;
}

static std::string pass_name(Sport::PassStyle style) {
  switch (style) {
  case Sport::PassStyle::chest: return "CHEST";
  case Sport::PassStyle::bounce: return "BOUNCE";
  case Sport::PassStyle::lob: return "LOB";
  default: return "PASS";
  }
}

int Sport::pass_slot(int slot) const {
  if (ctl < 0) return -1;
  for (int i = 0; i < (int)agents.size(); ++i)
    if (agents[i].available && i != ctl && agents[i].team == agents[ctl].team && slot-- == 0) return i;
  return -1;
}

int Sport::pass_icon_count() const {
  return ctl < 0 ? 0 : (int)std::count_if(agents.begin(), agents.end(), [&](const Agent& a) {
    return a.available && a.team == agents[ctl].team;
  }) - 1;
}

bool Sport::can_pass(const Game& g) const {
  if (ctl < 0 || ball < 0 || over || pause > 0 || pend_to >= 0 ||
      agents[ctl].stun > 0 || agents[ctl].cool > 0) return false;
  const auto& b = g.phys->bodies[ball];
  return flat(g.player.position, b.p) < c.reach + 0.45f && b.p.y < y0 + 1.3f;
}

int Sport::aimed_pass(const Game& g, int from) const {
  const auto at = g.player.position;
  const auto aim = hzv(g.want);
  if (glm::length(aim) > 0.15f) {
    const auto direction = normalized(aim);
    int best = -1;
    float score = 0.35f;
    for (int i = 0; i < (int)agents.size(); ++i) {
      if (!agents[i].available || i == from || agents[i].team != agents[from].team || agents[i].stun > 0) continue;
      const auto offset = hzv(agents[i].pos - at);
      const float aligned = glm::dot(normalized(offset), direction) - 0.01f * glm::length(offset);
      if (aligned > score) score = aligned, best = i;
    }
    if (best >= 0) return best;
  }
  if (const int good = pick_pass(g, from); good >= 0) return good;
  int best = -1;
  float distance = 1e9f;
  for (int i = 0; i < (int)agents.size(); ++i)
    if (agents[i].available && i != from && agents[i].team == agents[from].team && agents[i].stun <= 0)
      if (const float d = flat(at, agents[i].pos); d < distance) distance = d, best = i;
  return best;
}

Sport::PassStyle Sport::choose_pass_style(int from, int to) const {
  const auto a = hzv(agents[from].pos), b = hzv(agents[to].pos);
  const auto axis = b - a;
  const float len = glm::dot(axis, axis);
  if (len < 1e-3f) return PassStyle::chest;
  for (const auto& foe : agents) {
    if (!foe.available || foe.team == agents[from].team || foe.stun > 0) continue;
    const auto offset = hzv(foe.pos) - a;
    const float t = glm::dot(offset, axis) / len;
    if (t > 0.25f && t < 0.78f && glm::length(offset - axis * t) < 0.85f)
      return len < 8 * 8 ? PassStyle::bounce : PassStyle::lob;
  }
  return len < 10 * 10 ? PassStyle::chest : PassStyle::lob;
}

bool Sport::pass(Game& g, int from, int to, PassStyle style) {
  if (ball < 0 || from < 0 || to < 0 || from >= (int)agents.size() || to >= (int)agents.size() ||
      from == to || over || pause > 0) return false;
  const Agent &a = agents[from], &r = agents[to];
  if (!a.available || !r.available || a.team != r.team || r.stun > 0) return false;
  std::vector<float> opp;
  for (const Agent& o : agents) if (o.available && o.team != a.team) opp.push_back(att(a.team, o.pos));
  glm::vec3 B = g.phys->bodies[ball].p, lead = r.pos + r.vel * 0.35f;
  bool off = c.offside && offside(att(a.team, r.pos), att(a.team, B), opp);
  if (style == PassStyle::legacy && pass_styles) style = choose_pass_style(from, to);
  if (style == PassStyle::legacy && directed_pass) style = PassStyle::chest;
  const float distance = flat(lead, B);
  if (style == PassStyle::legacy) _kick(g, from, lead, std::clamp(distance * 1.2f + 3, 6.0f, c.pass), 0.4f);
  else {
    auto& body = g.phys->bodies[ball];
    const float gravity = std::max(0.1f, g.phys->gravity);
    body.p.y = std::max(body.p.y, y0 + 1.0f);
    const float launch_height = body.p.y - y0;
    const bool chest = style == PassStyle::chest;
    const float speed = std::clamp(distance * (chest ? 2.0f : 1.35f) + 4, 7.0f,
                                   std::max(7.0f, c.pass * (chest ? 2.3f : 1.55f)));
    const float travel = std::max(0.16f, distance / speed);
    float lift = (0.85f - launch_height) / travel + 0.5f * gravity * travel;
    if (style == PassStyle::bounce) {
      const float to_floor = travel * 0.47f;
      lift = (body.r - launch_height) / to_floor + 0.5f * gravity * to_floor;
    } else if (style == PassStyle::lob) {
      const float arc = std::max(2.7f, launch_height + 1.4f);
      lift = sqrtf(2 * gravity * (arc - launch_height));
      const float landing = (lift + sqrtf(2 * gravity * (arc - 0.95f))) / gravity;
      _kick(g, from, lead, distance / landing, lift);
    }
    if (style != PassStyle::lob) _kick(g, from, lead, speed, lift);
    _event(g, "pass_style", pass_name(style));
  }
  pend_from = from, pend_to = to, pend_off = off, pend_t = 0;
  return true;
}

void Sport::launch_hoop(Game& g, int from, glm::vec3 target) {
  const auto& b = g.phys->bodies[ball];
  const float gravity = std::max(0.1f, g.phys->gravity);
  const float apex = std::max(target.y, b.p.y) + std::max(0.5f, c.lift);
  const float lift = sqrtf(2 * gravity * (apex - b.p.y));
  const float travel = (lift + sqrtf(2 * gravity * (apex - target.y))) / gravity;
  _kick(g, from, target, flat(b.p, target) / travel, lift);
}

void Sport::record_foul(Game& g, int offender) {
  auto& player = agents[offender];
  player.stun = 1.5f;
  player.fcool = 3;
  const int team = player.team;
  _event(g, "foul", names[team]);
  if (foul_out <= 0 && bonus_from <= 0) return;
  ++team_fouls[team];
  ++player.fouls;
  _event(g, "personal_foul", std::to_string(offender + 1) + " " + std::to_string(player.fouls));
  if (foul_out <= 0 || player.fouls < foul_out) return;
  player.available = false;
  const auto reserve = std::find_if(agents.begin(), agents.end(), [=](const Agent& a) {
    return a.team == team && a.reserve;
  });
  if (reserve != agents.end()) {
    reserve->available = true;
    reserve->reserve = false;
    reserve->role = player.role;
    reserve->lane = player.lane;
    reserve->pos = player.pos;
    reserve->home = player.home;
    reserve->yaw = player.yaw;
    reserve->cool = 0.4f;
    _event(g, "substitution", std::to_string(reserve - agents.begin() + 1));
  }
  _event(g, "fouled_out", std::to_string(offender + 1));
  const auto active = std::find_if(agents.begin(), agents.end(), [=](const Agent& a) {
    return a.team == team && a.available;
  });
  if (active == agents.end()) finish(g, 1 - team);
  else if (offender == ctl)
    switch_to(g, (int)((reserve == agents.end() ? active : reserve) - agents.begin()));
}

void Sport::award_throws(Game& g, int shooter, int count) {
  throw_count = count;
  throw_shooter = shooter;
  if (agents[shooter].team == 0 && shooter != ctl) switch_to(g, shooter);
  place_free_throw(g);
  _event(g, "free_throws", std::to_string(throw_count));
}

bool Sport::start_shooting_foul(Game& g, int from) {
  if (!c.foul || throw_release_target <= 0) return false;
  auto& shooter = agents[from];
  const glm::vec3 at = from == ctl ? g.player.position : shooter.pos;
  for (auto& defender : agents) {
    if (!defender.available || defender.team == shooter.team || defender.stun > 0 || defender.fcool > 0) continue;
    const auto offset = hzv(at - defender.pos);
    if (glm::length(offset) > 0.75f || glm::dot(normalized(offset), defender.vel) < 1.6f) continue;
    record_foul(g, (int)(&defender - agents.data()));
    if (!over) award_throws(g, from, basket_points(shooter.team, at));
    return true;
  }
  return false;
}

void Sport::place_free_throw(Game& g) {
  auto& shooter = agents[throw_shooter];
  const auto rim = basket_of(shooter.team);
  const auto goal = g.rec.value("sport_free_throws", json::object());
  const float line = std::clamp(jnum(goal, "distance", 4.2f), 1.5f, L * 0.48f);
  shooter.pos = {rim.x, y0, rim.z - dirz(shooter.team) * line};
  for (int i = 0; i < (int)agents.size(); ++i) {
    if (i == throw_shooter || !agents[i].available) continue;
    auto& agent = agents[i];
    agent.pos = {cx + (i % 2 ? -2.3f : 2.3f), y0, rim.z - dirz(shooter.team) * (2.0f + 0.75f * (i / 2))};
    agent.vel = {};
  }
  if (ctl >= 0) {
    g.player.position = agents[ctl].pos;
    g.player.velocity = {};
  }
  auto& ball_body = g.phys->bodies[ball];
  ball_body.p = shooter.pos + UPV * 1.35f;
  ball_body.v = ball_body.w = {};
  previous_ball = ball_body.p;
  pend_to = pend_from = -1;
  throw_time = 0;
  throw_flying = throw_pressed = false;
  say("FREE THROW");
}

void Sport::tick_free_throw(Game& g, float delta) {
  auto& body = g.phys->bodies[ball];
  const auto& shooter = agents[throw_shooter];
  const auto rim = basket_of(shooter.team);
  const bool down = !g.ai && shooter.team == 0 && g.held("sport_shoot");
  if (!throw_flying) {
    body.p = shooter.pos + UPV * 1.35f;
    body.v = body.w = {};
    if (down || throw_pressed || g.ai || shooter.team != 0) throw_time += delta;
    const bool release = (throw_pressed && !down) ||
                         ((g.ai || shooter.team != 0) && throw_time >= throw_release_target) ||
                         throw_time >= throw_release_target * 2;
    throw_pressed = down;
    if (!release) return;
    const bool clean = fabs(throw_time - throw_release_target) <= throw_window;
    launch_hoop(g, throw_shooter, rim + glm::vec3(clean ? 0.0f : c.gw * 0.85f, 0, 0));
    previous_ball = body.p;
    throw_flying = true;
    throw_time = 0;
    _event(g, "free_throw_attempt", clean ? "clean" : "miss_timing");
    return;
  }
  throw_time += delta;
  const bool made = rim_crossing(previous_ball, body.p, rim, c.gw * 0.5f - body.r);
  previous_ball = body.p;
  if (!made && throw_time < 3 && (body.p.y > y0 + 0.2f || body.v.y > 0)) return;
  if (made) score[shooter.team] += foul_points;
  _event(g, made ? "free_throw_made" : "free_throw_missed", names[shooter.team]);
  if (--throw_count > 0) place_free_throw(g);
  else {
    const int team = shooter.team;
    throw_shooter = -1;
    if (target_won(team)) finish(g, team);
    else _kickoff(g, 1 - team), say(made ? "FREE THROW MADE" : "FREE THROW MISSED");
  }
}

bool Sport::shoot(Game& g, int from) {
  if (from < 0 || from >= (int)agents.size() || !agents[from].available || over || pause > 0 || free_throws()) return false;
  const int team = agents[from].team;
  if (clear_arc && (needs_clear || last_team != team)) {
    if (from == ctl && !g.ai) say("CLEAR THE ARC");
    return false;
  }
  if (start_shooting_foul(g, from)) return true;
  glm::vec3 G = hoops ? basket_of(team) : goal_of(team);
  G.x += (rnd(steps, from + 7) * 2 - 1) * c.gw * 0.35f;
  if (hoops) {
    shot_team = team;
    shot_origin = hoop_scoring ? (from == ctl ? g.player.position : agents[from].pos) : g.phys->bodies[ball].p;
    launch_hoop(g, from, G);
  } else _kick(g, from, G, c.shoot, c.lift);
  poss = 0, pend_to = pend_from = -1;
  if (Ui::results_enabled(g, "sport")) {
    const auto key = "sport_results_shots_" + std::to_string(agents[from].team);
    Ui::set(g, key, Ui::value(g, key) + 1);
  }
  _event(g, "shot_taken", names[agents[from].team]);
  return true;
}

bool Sport::switch_to(Game& g, int to) {
  if (to < 0 || to >= (int)agents.size() || to == ctl || !agents[to].available || agents[to].team != 0 || over) return false;
  Agent &a = agents[ctl], &b = agents[to];
  a.avatar = false, a.pos = {g.player.position.x, y0, g.player.position.z}, a.vel = hzv(g.player.velocity);
  b.avatar = true, ctl = to;
  g.player.position = {b.pos.x, g.player.position.y, b.pos.z}, g.player.velocity = glm::vec3(0);
  _event(g, "switched", b.role);
  return true;
}

// one player's step: where to go (the ball, a place in the formation, the keeper's line), then what to do with the ball
void Sport::_think(Game& g, int i, float dt) {
  Agent& a = agents[i];
  PBody& b = g.phys->bodies[ball];
  glm::vec3 B = b.p;
  bool human = a.avatar && !g.ai;
  if (a.avatar) a.pos = {g.player.position.x, y0, g.player.position.z}, a.vel = hzv(g.player.velocity), a.yaw = g.body_yaw;
  a.cool -= dt, a.stun -= dt, a.fcool -= dt;
  int chaser = -1;
  float bd = 1e9f;
  for (int j = 0; j < (int)agents.size(); j++)
    if (agents[j].available && agents[j].team == a.team && agents[j].role != "keeper" && flat(agents[j].pos, B) < bd) bd = flat(agents[j].pos, B), chaser = j;
  glm::vec2 r = c.role.count(a.role) ? c.role[a.role] : glm::vec2(0.5f, 0.4f);
  glm::vec3 go = a.pos;
  std::string what = "hold the " + a.role + " position";
  if (a.stun > 0) what = "stand out";
  else if (a.role == "keeper") go = {std::clamp(B.x, cx - c.gw * 0.8f, cx + c.gw * 0.8f), y0, cz - dirz(a.team) * (L * 0.5f - 1.2f)}, what = "guard the goal";
  else if (i == chaser) {
    go = B + hzv(b.v) * 0.25f;
    what = "chase the ball";
    if (clear_arc && needs_clear && a.team == last_team && last_agent == i && flat(a.pos, B) < 1.4f) {
      go = {B.x, y0, cz - basket_direction(a.team) * L * 0.39f};
      what = "take the ball beyond the arc";
    }
  }
  else {
    glm::vec3 h = {cx + a.lane * W * 0.5f, y0, cz + dirz(a.team) * ((r.x + (last_team == a.team ? 0.1f : -0.05f)) - 0.5f) * L};
    if (half_court) h.z = cz + L * (a.team == last_team ? 0.29f - 0.48f * r.x : 0.10f - 0.36f * r.x);
    go = h + (glm::vec3(std::clamp(B.x, cx - W * 0.5f, cx + W * 0.5f), y0, B.z) - h) * r.y;
    a.home = h;
    if (c.offside) // a careful player stays level with the second-last opponent or the ball
      if (float lim = std::max(off_line[a.team], att(a.team, B)) - 0.4f; att(a.team, go) > lim) go.z = cz + dirz(a.team) * lim;
  }
  glm::vec3 d = hzv(go - a.pos);
  float l = glm::length(d);
  glm::vec3 v = l > 0.15f ? d / l * std::min(c.speed, l * 4) : glm::vec3(0);
  if (a.stun > 0) v = glm::vec3(0);
  if (a.avatar) wish = human ? glm::vec3(0) : v / std::max(c.speed, 0.001f);
  else {
    a.vel = v, a.pos += v * dt;
    if (l > 0.15f) a.yaw = atan2f(v.x, v.z);
    for (int j = 0; j < (int)agents.size(); j++) // keep apart
      if (agents[j].available && j != i) if (glm::vec3 s = hzv(a.pos - agents[j].pos); glm::length(s) < 1.0f && glm::length(s) > 1e-4f) a.pos += normalized(s) * (1.0f - glm::length(s)) * 0.5f;
    a.pos.x = std::clamp(a.pos.x, cx - W * 0.5f, cx + W * 0.5f), a.pos.z = std::clamp(a.pos.z, cz - L * 0.5f, cz + L * 0.5f), a.pos.y = y0;
    g.phys->strike(a.pos + UPV * 0.35f, 0.4f, a.vel * 1.15f, 70); // dribbling: walking into the ball
  }
  if (human || a.stun > 0 || a.cool > 0 || ((directed_pass || pass_styles || pass_icons) && pend_to >= 0) ||
      flat(a.pos, B) > c.reach || B.y > y0 + 1.3f) {
    if (a.avatar && !human) doing = what;
    return;
  }
  if (clear_arc && needs_clear && last_team == a.team) what = "take the ball beyond the arc";
  else if (flat(a.pos, goal_of(a.team)) < c.range) what = "shoot at the goal", shoot(g, i);
  else if (int j = pick_pass(g, i); j >= 0) what = "pass to the " + agents[j].role, pass(g, i, j);
  else if (a.role == "keeper") what = "clear the ball", _kick(g, i, {B.x, y0, B.z + dirz(a.team) * 10}, c.pass, 0.8f);
  else what = "dribble forward";
  if (a.avatar && !human) doing = what;
}

bool Sport::_rules(Game& g, float dt) {
  PBody& b = g.phys->bodies[ball];
  glm::vec3 B = b.p;
  float halfw = c.gw * 0.5f, ends = L * 0.5f + 0.3f;
  const glm::vec3 previous = previous_ball;
  previous_ball = B;
  for (int t = 0; t < 2; t++) {
    if ((half_court && t != (shot_team >= 0 ? shot_team : last_team)) || (clear_arc && needs_clear)) continue;
    bool scored = att(t, B) > ends && fabsf(B.x - cx) < halfw && B.y < y0 + c.gh;
    if (hoops) scored = rim_crossing(previous, B, basket_of(t), halfw - b.r);
    if (scored) {
      const int points = !hoops ? 1 : hoop_scoring && shot_team != t ? inside_points : basket_points(t, shot_origin);
      score[t] += points;
      if (Ui::results_enabled(g, "sport")) {
        const auto key = "sport_results_goal_" + std::to_string(t) + "_" + std::to_string(last_agent);
        Ui::set(g, key, Ui::value(g, key) + 1);
      }
      _event(g, t == 0 ? "goal" : "goal_against", names[t]);
      if (target_won(t)) over = true, said = names[t] + " WINS", said_t = 99, _event(g, "match_over", names[t]), _event(g, t == 0 ? "match_won" : "match_lost", names[t]);
      else _kickoff(g, 1 - t), say((hoops ? "BASKET! " : "GOAL! ") + names[t]);
      return true;
    }
  }
  if (live_edges) {
    const auto keep_in = [](float& p, float& v, float center, float extent) {
      extent = std::max(0.1f, extent);
      if (p < center - extent) p = center - extent, v = fabsf(v) * 0.72f;
      else if (p > center + extent) p = center + extent, v = -fabsf(v) * 0.72f;
    };
    keep_in(b.p.x, b.v.x, cx, W * 0.5f - b.r);
    keep_in(b.p.z, b.v.z, cz, L * 0.5f - b.r);
    B = b.p;
  } else if (fabsf(B.z - cz) > ends || fabsf(B.x - cx) > W * 0.5f + 0.3f) { // over a line, not in a goal: the other team's
    int to = last_team < 0 ? 0 : 1 - last_team;
    restart(g, to, B, "OUT", 1.2);
    _event(g, "out", names[to]);
    return true;
  }
  const bool controlled_pass = directed_pass || pass_styles || pass_icons;
  pend_t += dt;
  if (pend_to >= 0 && pend_t > 4) pend_to = pend_from = -1;
  int tou = -1; // the player on the ball
  float bd = c.reach + 0.1f; // a touch is seen before the player acts on the ball (his reach)
  for (int i = 0; i < (int)agents.size(); i++) {
    if (controlled_pass && pend_to >= 0) {
      // Let a pass clear the thrower's immediate reach before players in the lane can take it.
      if (i != pend_to && (pend_t < 0.09f || (i == pend_from && pend_t < 0.25f))) continue;
    }
    if (!agents[i].available) continue;
    const auto p = controlled_pass && i == ctl ? g.player.position : agents[i].pos;
    const float reach_height = controlled_pass && pend_to >= 0 ? (i == pend_to ? 1.65f : 1.35f) : 1.2f;
    if (flat(p, B) < bd && fabsf(B.y - y0) < reach_height && agents[i].stun <= 0) bd = flat(p, B), tou = i;
  }
  if (tou >= 0 && tou != last_agent) {
    if (pend_to >= 0) {
      if (tou == pend_to && pend_off && c.offside) {
        int to = 1 - agents[tou].team;
        restart(g, to, agents[tou].pos, "OFFSIDE", 1.5);
        _event(g, "offside", names[agents[tou].team]);
        return true;
      }
      if (tou == pend_to) passes++, _event(g, "pass", agents[tou].team == 0 ? "you" : names[1]);
      else if (controlled_pass && agents[tou].team != agents[pend_from].team) _event(g, "pass_intercepted", names[agents[tou].team]);
      if (controlled_pass) {
        b.p.y = y0 + b.r;
        b.v = agents[tou].vel * 0.45f;
        b.w = glm::vec3(0);
        agents[tou].cool = std::max(agents[tou].cool, 0.35f);
      }
      pend_to = pend_from = -1;
    }
    if (agents[tou].team != last_team) {
      poss = 0;
      needs_clear = clear_arc;
    }
    shot_team = -1;
    last_team = agents[tou].team, last_agent = tou;
  }
  if (needs_clear && tou >= 0 && agents[tou].team == last_team) {
    const auto carrier = tou == ctl ? g.player.position : agents[tou].pos;
    if (outside_arc(last_team, B) && outside_arc(last_team, carrier)) {
      needs_clear = false;
      say("BALL CLEARED");
      _event(g, "ball_cleared", names[last_team]);
    }
  }
  if (c.shot_clock > 0 && last_team >= 0 && (poss += dt) >= c.shot_clock) {
    const int expired_team = last_team;
    restart(g, 1 - expired_team, B, "SHOT CLOCK", 1.2);
    _event(g, "shot_clock", names[expired_team]);
    return true;
  }
  if (c.foul && last_agent >= 0) { // a player who runs into the carrier away from the ball
    const Agent& carrier = agents[last_agent];
    if (flat(carrier.pos, B) < 1.4f)
      for (Agent& d : agents)
        if (d.available && d.team != carrier.team && d.fcool <= 0 && d.stun <= 0 && flat(d.pos, carrier.pos) < 0.7f && flat(d.pos, B) > 1.1f) {
          const int victim = last_agent;
          record_foul(g, (int)(&d - agents.data()));
          if (over) return true;
          if (throw_release_target > 0 && bonus_from > 0 && team_fouls[d.team] >= bonus_from)
            award_throws(g, victim, bonus_shots);
          else restart(g, carrier.team, carrier.pos, "FOUL", 1.5);
          return true;
        }
  }
  return false;
}

static void sport_results(Game& g, const Sport& sport) {
  if (!Ui::results_enabled(g, "sport")) return;
  json data = {{"score", sport.names[0] + " " + std::to_string(sport.score[0]) + " - " +
                       std::to_string(sport.score[1]) + " " + sport.names[1]},
               {"passes", sport.passes}, {"time", sport.clock}};
  for (int team = 0; team < 2; ++team) {
    data[team == 0 ? "home_shots" : "away_shots"] = Ui::value(g, "sport_results_shots_" + std::to_string(team));
    std::string scorers;
    for (int agent = -1; agent < (int)sport.agents.size(); ++agent) {
      const int goals = (int)Ui::value(g, "sport_results_goal_" + std::to_string(team) + "_" + std::to_string(agent));
      if (!goals) continue;
      if (!scorers.empty()) scorers += ", ";
      if (agent < 0) scorers += "UNASSIGNED";
      else {
        const auto& a = sport.agents[agent];
        scorers += to_upper(a.role) + " " + std::to_string(agent + 1);
        if (a.team != team) scorers += " OG";
      }
      scorers += " (" + std::to_string(goals) + ")";
    }
    data[team == 0 ? "home_scorers" : "away_scorers"] = scorers.empty() ? "NONE" : scorers;
  }
  const std::string lines = Ui::result_lines(g, "sport", data);
  if (!lines.empty()) Ui::result_panel(g, sport.said, lines, "PLAY AGAIN", [](Game& g) {
    Ui::close(g);
    if (g.sport && g.phys) {
      const auto& sport = *g.sport;
      g.player.position = {sport.cx, sport.y0, sport.cz + sport.L * 0.5f};
      g.sport->setup(g);
    }
  });
}

void Sport::finish(Game& g, int winner) {
  over = true;
  const auto result = winner < 0 ? std::string("draw") : names[winner];
  said = winner < 0 ? "DRAW" : names[winner] + " WINS";
  said_t = 99;
  _event(g, "match_over", result);
  _event(g, winner < 0 ? "match_draw" : winner == 0 ? "match_won" : "match_lost", result);
  sport_results(g, *this);
}

void Sport::tick(Game& g, float dt) {
  if (ball < 0 || g.state != "play" || !g.phys || ball >= (int)g.phys->bodies.size()) return;
  said_t -= dt, sw_cool -= dt, steps++;
  if (said_t <= 0 && !over) said = "";
  if (over) return;
  if (free_throws()) return tick_free_throw(g, dt);
  if (!g.ai && g.keys && !g.typing) { // the human: switch to the team-mate nearest the ball, pass
    bool s = g.held("switch"), p = g.held("pass");
    if (switching && s && !s_was) {
      int best = -1;
      for (int j = 0; j < (int)agents.size(); j++)
        if (agents[j].available && agents[j].team == 0 && j != ctl && agents[j].role != "keeper" && (best < 0 || flat(agents[j].pos, g.phys->bodies[ball].p) < flat(agents[best].pos, g.phys->bodies[ball].p))) best = j;
      switch_to(g, best);
    }
    const bool controlled = directed_pass || pass_styles || pass_icons;
    if (controlled) {
      const bool style = pass_styles && g.held("pass_style");
      if (style && !style_was) {
        pass_style = pass_style == PassStyle::chest ? PassStyle::bounce : pass_style == PassStyle::bounce ? PassStyle::lob : PassStyle::chest;
        say(pass_name(pass_style) + " PASS");
      }
      style_was = style;
      unsigned icons = 0;
      int target = -1;
      if (pass_icons)
        for (int slot = 0; slot < std::min(4, pass_icon_count()); ++slot)
          if (g.press("pass_target", slot)) {
            icons |= 1u << slot;
            if (target < 0 && !(icon_was & (1u << slot))) target = pass_slot(slot);
          }
      icon_was = icons;
      if (can_pass(g) && (target >= 0 || (p && !p_was))) {
        if (target < 0) target = directed_pass ? aimed_pass(g, ctl) : pick_pass(g, ctl);
        if (target >= 0) pass(g, ctl, target, pass_styles ? pass_style : PassStyle::chest);
      }
    } else if (p && !p_was && flat(g.player.position, g.phys->bodies[ball].p) < c.reach + 0.5f) {
      if (int j = pick_pass(g, ctl); j >= 0) pass(g, ctl, j);
      else shoot(g, ctl);
    }
    if (hoops && g.held("sport_shoot") && ctl >= 0 && agents[ctl].cool <= 0 &&
        flat(g.player.position, g.phys->bodies[ball].p) < c.reach + 0.35f &&
        g.phys->bodies[ball].p.y < y0 + 1.3f) shoot(g, ctl);
    s_was = s, p_was = p;
  }
  if (over || free_throws()) return;
  if (pause > 0) { // a restart: everybody holds
    pause -= dt;
    return;
  }
  clock += dt;
  period_clock += dt;
  const double limit = period > regulation_periods ? overtime_seconds : c.time;
  if (limit > 0 && period_clock >= limit) {
    const int winner = score[0] == score[1] ? -1 : score[0] > score[1] ? 0 : 1;
    const bool overtime = period >= regulation_periods && winner < 0 && overtime_seconds > 0;
    if (period < regulation_periods || overtime) {
      ++period;
      period_clock = 0;
      team_fouls[0] = team_fouls[1] = 0;
      _kickoff(g, (period - 1) % 2);
      pause = period_break;
      say(overtime ? "OVERTIME" : "PERIOD " + std::to_string(period));
      _event(g, overtime ? "overtime" : "period_start", std::to_string(period));
    } else finish(g, g.rec.contains("sport_points_result") && g.rec["sport_points_result"] == false ? -1 : winner);
    return;
  }
  for (int t = 0; t < 2; t++) { // the offside line: the second-last opponent
    std::vector<float> o;
    for (const Agent& a : agents) if (a.available && a.team != t) o.push_back(att(t, a.pos));
    std::sort(o.begin(), o.end(), std::greater<float>());
    off_line[t] = o.size() >= 2 ? o[1] : 1e9f;
  }
  if (_rules(g, dt)) {
    if (over) sport_results(g, *this);
    return; // a whistle: nobody thinks this step
  }
  for (int i = 0; i < (int)agents.size() && !free_throws(); i++) if (agents[i].available) _think(g, i, dt);
  if (free_throws()) return;
  if (switching && g.ai && sw_cool <= 0 && agents[ctl].role != "keeper") { // the auto-player takes the team-mate nearest the ball when it is the better one
    glm::vec3 B = g.phys->bodies[ball].p;
    int best = ctl;
    for (int j = 0; j < (int)agents.size(); j++)
      if (agents[j].available && agents[j].team == 0 && agents[j].role != "keeper" && flat(agents[j].pos, B) < flat(agents[best].pos, B) - 4) best = j;
    if (best != ctl && switch_to(g, best)) sw_cool = 3;
  }
  goal_line = "play for " + names[0] + ": " + std::to_string(score[0]) + " - " + std::to_string(score[1]) + " against " + names[1];
}

void Sport::constrain_avatar(Game& g) const {
  if (!live_edges || ball < 0) return;
  g.player.position.x = std::clamp(g.player.position.x, cx - W * 0.5f, cx + W * 0.5f);
  g.player.position.z = std::clamp(g.player.position.z, cz - L * 0.5f, cz + L * 0.5f);
}

glm::vec3 Sport::bot(Game& g, glm::vec3 want) {
  (void)want;
  return over || pause > 0 || free_throws() ? glm::vec3(0) : wish;
}

// ---------- the pitch, the players, the score ----------
static GLuint white_tex() {
  static GLuint t = 0;
  if (!t) {
    uint8_t px[4] = {255, 255, 255, 255};
    t = texture_create(px, 1, 1);
  }
  return t;
}

void Sport::render(const Game& g) const {
  if (ball < 0) return;
  Material m;
  m.tex = white_tex(), m.unsnapped = true;
  Mesh box = godot_mesh(false, 0);
  auto put = [&](glm::vec3 at, glm::vec3 size, glm::vec3 tint) { m.tint = tint, ps1_draw(box, m, glm::scale(glm::translate(glm::mat4(1), at), size)); };
  glm::vec3 line(0.92f);
  float y = y0 + 0.02f;
  put({cx, y, cz - L * 0.5f}, {W, 0.03f, 0.12f}, line), put({cx, y, cz + L * 0.5f}, {W, 0.03f, 0.12f}, line);
  put({cx - W * 0.5f, y, cz}, {0.12f, 0.03f, L}, line), put({cx + W * 0.5f, y, cz}, {0.12f, 0.03f, L}, line), put({cx, y, cz}, {W, 0.03f, 0.1f}, line);
  for (int t = 0; t < (half_court ? 1 : 2); t++) {
    const int attack = basket_direction(t);
    const float z = goal_of(t).z;
    glm::vec3 col = hex_colour(colours[1 - t]);
    if (!hoops) {
      put({cx - c.gw * 0.5f, y0 + c.gh * 0.5f, z}, {0.15f, c.gh, 0.15f}, col);
      put({cx + c.gw * 0.5f, y0 + c.gh * 0.5f, z}, {0.15f, c.gh, 0.15f}, col);
      put({cx, y0 + c.gh, z}, {c.gw + 0.15f, 0.15f, 0.15f}, col);
      continue;
    }
    const float rim_z = basket_of(t).z;
    if (hoop_scoring && outside_points > inside_points) {
      const float width = std::min({arc_radius, W * 0.5f, corner_width > 0 ? corner_width : arc_radius});
      const auto arc = [&](float x) {
        return glm::vec3(cx + x, y, rim_z - attack * sqrtf(std::max(0.0f, arc_radius * arc_radius - x * x)));
      };
      const auto segment = [&](glm::vec3 from, glm::vec3 to) {
        const auto direction = to - from;
        auto transform = glm::rotate(glm::translate(glm::mat4(1), (from + to) * 0.5f),
                                     atan2f(direction.x, direction.z), UPV);
        m.tint = line;
        ps1_draw(box, m, glm::scale(transform, glm::vec3(0.06f, 0.03f, glm::length(direction) + 0.035f)));
      };
      for (int i = 0; i < 24; ++i)
        segment(arc(width * (i / 12.0f - 1)), arc(width * ((i + 1) / 12.0f - 1)));
      if (corner_width > 0)
        for (float x : {-width, width}) segment(arc(x), {cx + x, y, z});
    }
    const float rim_radius = c.gw * 0.5f;
    const float board_z = rim_z + attack * (rim_radius + 0.1f);
    put({cx, y0 + c.gh * 0.5f, z}, {0.13f, c.gh, 0.13f}, col);
    put({cx, y0 + c.gh + 0.28f, board_z}, {1.65f, 0.92f, 0.07f}, line);
    for (int i = 0; i < 16; ++i) {
      const float angle = 2 * (float)PI * i / 16;
      m.tint = {0.95f, 0.38f, 0.13f};
      const glm::vec3 ring(cx + rim_radius * cosf(angle), y0 + c.gh, rim_z + rim_radius * sinf(angle));
      auto transform = glm::rotate(glm::translate(glm::mat4(1), ring), -angle, UPV);
      ps1_draw(box, m, glm::scale(transform, glm::vec3(0.045f, 0.045f, rim_radius * 0.43f)));
    }
  }
  for (const Agent& a : agents) {
    if (!a.available) continue;
    json col = {{"torso", colours[a.team]}, {"arm_l", colours[a.team]}, {"arm_r", colours[a.team]}, {"leg_l", "#303038"}, {"leg_r", "#303038"}, {"head", a.avatar ? "#f0e070" : "#d8a878"}};
    if (a.role == "keeper") col["torso"] = col["arm_l"] = col["arm_r"] = "#e0c020";
    glm::vec3 p = a.avatar ? glm::vec3(g.player.position.x, y0, g.player.position.z) : a.pos;
    if (a.avatar && !g.ai) continue; // the game draws the player's own body
    glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), p), a.yaw + (float)PI, UPV);
    if (a.stun > 0) at = glm::rotate(at, 1.2f, glm::vec3(1, 0, 0));
    if (const Model* mod = blocky_model(col)) model_draw(*mod, glm::scale(at, glm::vec3(0.8f)));
  }
}

void Sport::hud(const Game& g, UiCanvas& cv) const {
  if (ball < 0 || g.state != "play") return;
  char b[64];
  const double limit = period > regulation_periods ? overtime_seconds : c.time;
  int left = limit > 0 ? std::max(0, (int)ceil(limit - period_clock)) : (int)clock;
  snprintf(b, sizeof b, "%s %d : %d %s   %d:%02d", names[0].c_str(), score[0], score[1], names[1].c_str(), left / 60, left % 60);
  if (live_edges) snprintf(b, sizeof b, "%s %d : %d %s", names[0].c_str(), score[0], score[1], names[1].c_str());
  Ui::text(cv, 0, 3, b, glm::vec4(1), 8, 1, (float)cv.w);
  if (needs_clear && last_team == 0 && !over)
    Ui::text(cv, 0, 15, "CLEAR THE ARC", glm::vec4(1), 8, 1, (float)cv.w);
  if (scoreboard) {
    const auto fouls = std::to_string(team_fouls[0]) + " TEAM FOULS " + std::to_string(team_fouls[1]);
    Ui::text(cv, 0, 25, fouls, glm::vec4(1), 8, 1, (float)cv.w);
    if (ctl >= 0)
      Ui::text(cv, 4, cv.h - 13, "PLAYER " + std::to_string(ctl + 1) + " FOULS " + std::to_string(agents[ctl].fouls), glm::vec4(1), 8);
  }
  if (!said.empty()) Ui::text(cv, 0, cv.h * 0.3f, said, glm::vec4(1, 0.9f, 0.3f, 1), 8, 1, (float)cv.w);
  if (free_throws() && !throw_flying) {
    Ui::text(cv, 0, cv.h * 0.68f, "FREE THROWS LEFT " + std::to_string(throw_count), glm::vec4(1), 8, 1, (float)cv.w);
    const float amount = (float)std::clamp(throw_time / (2 * throw_release_target), 0.0, 1.0);
    Ui::bar(cv, cv.w * 0.5f - 40, cv.h * 0.75f, 80, 5, amount, glm::vec4(0.9f, 0.6f, 0.2f, 1));
    Ui::fill(cv, cv.w * 0.5f - 1, cv.h * 0.75f - 2, 2, 9, glm::vec4(1));
  }
  if (regulation_periods > 1)
    Ui::text(cv, 4, 14, period > regulation_periods ? "OT " + std::to_string(period - regulation_periods) : "Q" + std::to_string(period),
             glm::vec4(1), 8);
  if (pass_icons && !g.ai && g.phys && can_pass(g)) {
    const float field = CourtCamera::fov(g);
    const auto vp = glm::perspective(glm::radians(field > 0 ? field : g.fp ? 70.0f : 50.0f), (float)cv.w / cv.h, 0.2f, 120.0f)
                    * glm::inverse(camera(g));
    const int first = g.key("pass_target"), mod = g.key_mod("pass_target");
    const std::string prefix = mod ? std::string(SDL_GetScancodeName((SDL_Scancode)mod)) + "+" : "";
    if (first > 0)
      for (int slot = 0; slot < std::min(4, pass_icon_count()); ++slot) {
        const int player = pass_slot(slot);
        if (player < 0 || agents[player].stun > 0) continue;
        const auto clip = vp * glm::vec4(agents[player].pos + UPV * 1.7f, 1);
        if (clip.w <= 0 || fabsf(clip.x) > clip.w || fabsf(clip.y) > clip.w || fabsf(clip.z) > clip.w) continue;
        const std::string label = prefix + SDL_GetScancodeName((SDL_Scancode)(first + slot));
        Ui::text(cv, (0.5f + 0.5f * clip.x / clip.w) * cv.w - 3, (0.5f - 0.5f * clip.y / clip.w) * cv.h,
                 label, glm::vec4(1, 0.9f, 0.3f, 1), 8);
      }
  }
  if (c.shot_clock > 0 && last_team >= 0 && !over) {
    const float remaining = std::max(0.0f, c.shot_clock - (float)poss);
    Ui::bar(cv, cv.w * 0.5f - 29, 15, 40, 4, remaining / c.shot_clock, glm::vec4(0.9f, 0.6f, 0.2f, 1));
    Ui::text(cv, cv.w * 0.5f + 16, 13, std::to_string((int)ceilf(remaining)), glm::vec4(1), 8);
  }
}

json Sport::achievements(const json& rec, json list) {
  if (!rec.is_object() || !rec.contains("sport") || !rec.contains("physics") || !list.is_array()) return list;
  list.push_back({{"id", "first_goal_team"}, {"name", "Team Goal"}, {"at", "/ev/goal"}, {"plan", "play the ball forward and score"}});
  list.push_back({{"id", "three_passes"}, {"name", "Passing Game"}, {"at", "/ev/pass"}, {"n", 3}, {"plan", "pass to a team-mate"}});
  list.push_back({{"id", "full_time"}, {"name", "Full Time"}, {"at", "/ev/match_over"}, {"plan", "play the match out"}});
  return list;
}
