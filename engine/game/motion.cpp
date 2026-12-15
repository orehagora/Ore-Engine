// ps1/ps1_creature.gd (Motion) and game/blocky.gd (blocky_model).
#include "motion.h"
#include "gd.h"
#include "gdmath.h"
#include <mutex>
using nlohmann::json;
using namespace gd;

Mesh godot_mesh(bool quad, uint8_t alpha); // hand.cpp: Godot's BoxMesh / QuadMesh, size 1

static const std::map<std::string, std::string> CLIPS = {{"idle", "idle"}, {"move", "walk"}, {"alert", "attack"}, {"hit", "hit"}, {"die", "die"},
                                                         {"crouch", "crouch_idle"}}; // a crouched bot (bots.h Brain::crouch); the clip made ready at load (clip_ready)
constexpr float SWING = 0.35f; // quadruped leg swing either way (radians)

static glm::mat4 basis_at(const glm::mat4& r, const glm::mat4& extra, glm::vec3 origin) { // Transform3D(r.basis * extra, origin)
  glm::mat4 m = glm::mat4(glm::mat3(r)) * extra;
  m[3] = glm::vec4(origin, 1);
  return m;
}

bool Motion::setup(const Model* m, const std::string& a, bool w, const std::string& glb, const json& tints, const json& swap) {
  anim = a, wander = w, model = m;
  if (anim == "static" || !m || m->nodes.empty()) return false;
  if (anim == "humanoid") { // Creature.dress: a humanoid is rebuilt as an actor so it plays the player's clips
    auto ac = std::make_shared<Actor>();
    if (ac->setup(glb, tints, swap)) actor = ac, model = &actor->model;
  }
  const Model& md = *model;
  auto global = [&](int n) { // _where: a part's pivot in the placed node's space
    glm::mat4 t = node_local(md.nodes[n]);
    for (int p = md.nodes[n].parent; p >= 0; p = md.nodes[p].parent) t = node_local(md.nodes[p]) * t;
    return glm::vec3(t[3]);
  };
  auto inside = [&](int n, auto& list) { // not _free: inside a part already in the list (that one carries it)
    for (auto& e : list)
      for (int p = md.nodes[n].parent; p >= 0; p = md.nodes[p].parent)
        if (p == e.first) return true;
    return false;
  };
  rest[0] = node_local(md.nodes[0]);
  std::vector<std::pair<int, glm::vec3>> found; // legs and where they sit
  std::vector<std::pair<int, int>> lid_list, tail_list;
  for (int n = 1; n < (int)md.nodes.size(); n++) { // the body's descendants, in tree order
    bool under = false;
    for (int p = md.nodes[n].parent; p >= 0; p = md.nodes[p].parent) under = under || p == 0;
    if (!under) continue;
    const std::string& part = md.nodes[n].name;
    float x = md.nodes[n].pos.x;
    if (begins_with(part, "leg") && anim == "quadruped" && !inside(n, found)) found.push_back({n, global(n)});
    else if (begins_with(part, "wing") && anim == "flyer" && !inside(n, wings)) wings.push_back({n, fabsf(x) > 0.03f ? sign(x) : 0.0f});
    else if (begins_with(part, "jaw") && !inside(n, jaws)) jaws.push_back({n, fabsf(x) > 0.02f ? sign(x) : 0.0f});
    else if (part == "lid") lids.push_back(n);
    else if (begins_with(part, "tail") && !inside(n, tail_list)) tail_list.push_back({n, 0}), tails.push_back(n);
    else if (begins_with(part, "glow") && !inside(n, glows)) {
      glm::vec3 lo(1e9f), hi(-1e9f);
      for (auto& v : md.nodes[n].verts) lo = glm::min(lo, v.pos), hi = glm::max(hi, v.pos);
      glows.push_back({n, md.nodes[n].verts.empty() ? glm::vec3(0) : (lo + hi) * 0.5f});
    } else continue;
    rest[n] = node_local(md.nodes[n]);
  }
  for (float side : {1.0f, -1.0f}) { // front to back on each side, alternating, the two sides opposite
    std::vector<std::pair<int, glm::vec3>> mine;
    for (auto& l : found)
      if (sign(l.second.x) == side) mine.push_back(l);
    godot_sort(mine, [](auto& a, auto& b) { return a.second.z > b.second.z; });
    for (size_t i = 0; i < mine.size(); i++) legs.push_back({mine[i].first, (int)(i + (side > 0 ? 0 : 1)) % 2});
  }
  if (!found.empty()) {
    float sum = 0;
    for (auto& l : found) sum += l.second.y;
    leg_len = sum / found.size();
  }
  if (anim == "quadruped") { // blocky.gd: an arm swings with the opposite leg
    int arm_l = -1, arm_r = -1, leg_l = -1, leg_r = -1;
    for (int n = 0; n < (int)md.nodes.size(); n++) {
      const std::string& p = md.nodes[n].name;
      if (md.nodes[n].parent != 0) continue;
      if (p == "arm_l") arm_l = n; else if (p == "arm_r") arm_r = n; else if (p == "leg_l") leg_l = n; else if (p == "leg_r") leg_r = n;
    }
    if (arm_l >= 0 && leg_r >= 0 && arm_r >= 0 && leg_l >= 0) arms = {{arm_l, leg_r}, {arm_r, leg_l}}, rest[arm_l] = node_local(md.nodes[arm_l]), rest[arm_r] = node_local(md.nodes[arm_r]);
  }
  return true;
}

void Motion::set_state(const std::string& s) {
  if (s == state || !CLIPS.count(s)) return;
  if (s == "hit") before = state;
  state = s, st = 0;
}

void Motion::process(float delta, const glm::mat4& placed, glm::vec3 cam, const std::function<float(float, float)>& height) {
  if (!model) return;
  t += delta, st += delta;
  if (wander && state != "die") { // a critter's slow round, 1.5 m across at 0.4 m a second; still while the camera is within 4 m
    glm::vec3 body = glm::vec3(placed * (glm::translate(glm::mat4(1), off) * rest[0])[3]);
    if (glm::distance(cam, body) < 4.0f) velocity = glm::vec3(0), set_state("idle");
    else {
      if (home.x >= 1e29f) home = glm::vec3(placed[3]);
      round += 0.4f / 1.5f * delta;
      glm::vec3 at = home + glm::vec3(sinf(round), 0, cosf(round) - 1) * 1.5f;
      at.y = height ? height(at.x, at.z) - 0.04f : home.y;
      glm::vec3 was = glm::vec3(placed * glm::vec4(off, 1));
      off = glm::vec3(glm::inverse(placed) * glm::vec4(at, 1));
      velocity = (at - was) / std::max(delta, 0.0001f);
      set_state("move");
    }
  }
  if (state == "hit" && st > 0.4f) set_state(before);
  glm::vec3 v = glm::inverse(glm::mat3(placed)) * velocity;
  if (glm::length(glm::vec2(v.x, v.z)) > 0.1f && state != "die") yaw = lerp_angle(yaw, atan2f(v.x, v.z), std::min(1.0f, 4.0f * delta));
  open = move_toward(open, state == "alert" ? 1.0f : 0.0f, 3.0f * delta);
  // _extras: jaws and lids open on alert, tails sway, glowing parts pulse about their own middle
  auto set = [&](int n, const glm::mat4& m) {
    if (!actor) { local[n] = m; return; }
    Node& nd = actor->model.nodes[n]; // an actor's own nodes (Actor::draw takes no overrides)
    nd.pos = glm::vec3(m[3]);
    glm::vec3 sc(glm::length(glm::vec3(m[0])), glm::length(glm::vec3(m[1])), glm::length(glm::vec3(m[2])));
    nd.scale = sc, nd.rot = glm::quat_cast(glm::mat3(glm::vec3(m[0]) / sc.x, glm::vec3(m[1]) / sc.y, glm::vec3(m[2]) / sc.z));
  };
  for (auto& [n, side] : jaws) set(n, basis_at(rest[n], side == 0 ? rot({1, 0, 0}, 0.35f * open) : rot({0, 1, 0}, 0.35f * open * side), rest[n][3]));
  for (int n : lids) set(n, basis_at(rest[n], rot({1, 0, 0}, -0.6f * open), rest[n][3]));
  for (int n : tails) set(n, basis_at(rest[n], rot({0, 1, 0}, 0.25f * sinf((float)TAU * (state == "move" ? 1.6f : 0.8f) * t)), rest[n][3]));
  for (auto& [n, mid] : glows) {
    float k = 1 + 0.06f * sinf((float)TAU * 1.2f * t);
    set(n, basis_at(rest[n], glm::scale(glm::mat4(1), glm::vec3(k)), glm::vec3(rest[n][3]) + glm::mat3(rest[n]) * (mid * (1 - k))));
  }
  if (actor) {
    float speed = glm::length(glm::vec2(velocity.x, velocity.z));
    actor->play(state == "move" && speed > 5.5f ? "run" : CLIPS.at(state));
    actor->at = placed * glm::translate(glm::mat4(1), off) * rot({0, 1, 0}, yaw);
    actor->update(delta);
    return;
  }
  float sv = 1, lv = 0, ln = 0, sw = 0, bt = 3; // vertical stretch (the width keeps the volume), lift, lean, leg swing, wing beat
  if (anim == "blob") {
    if (state == "move") {
      float h = sinf((float)TAU * t / 0.7f);
      lv = std::max(h, 0.0f) * 0.15f, sv = 1 + 0.18f * h;
    } else if (state == "alert") sv = 1.12f;
    else sv = 1 + 0.04f * sinf((float)TAU * 0.6f * t);
  } else if (anim == "quadruped") {
    if (state == "move") { // stride = 4 x leg x sin(swing) per cycle, so the feet keep pace with the ground
      phase += (float)TAU * std::max(glm::length(glm::vec2(velocity.x, velocity.z)), 1.0f) / (4.0f * leg_len * sinf(SWING)) * delta;
      sw = SWING;
    } else if (state == "alert") ln = 0.08f;
    else lv = 0.006f * sinf((float)TAU * 0.5f * t);
  } else if (anim == "flyer") {
    lv = 0.15f + 0.06f * sinf((float)TAU * 0.5f * t);
    if (state == "move") ln = 0.15f, bt = 5;
    else if (state == "alert") lv += 0.25f, bt = 6;
  }
  if (state == "hit") sv *= 1 - 0.25f * sinf((float)PI * std::min(st / 0.4f, 1.0f));
  float tip = 0;
  if (state == "die") {
    float k = ease(std::min(st / 0.6f, 1.0f), 0.4f);
    tip = k * (float)PI * 0.5f, lv *= 1 - k, sw = 0;
  }
  float w = std::min(1.0f, 12.0f * delta);
  s += (sv - s) * w, lift += (lv - lift) * w, lean += (ln - lean) * w;
  swing = move_toward(swing, sw, 1.5f * delta);
  std::map<int, float> leg_x;
  for (auto& [n, set_i] : legs) {
    float a = swing * sinf(phase + (float)PI * set_i);
    leg_x[n] = a;
    local[n] = basis_at(rest[n], rot({1, 0, 0}, a), rest[n][3]);
  }
  for (auto& [arm, leg] : arms) local[arm] = basis_at(rest[arm], rot({1, 0, 0}, leg_x[leg]), rest[arm][3]); // blocky.gd: rotation.x as the opposite leg's
  float dip = leg_len * (1 - cosf(swing * sinf(phase))); // the body drops by what a tilted leg loses
  beat += (float)TAU * bt * delta;
  for (auto& [n, side] : wings)
    local[n] = basis_at(rest[n], side == 0 ? glm::scale(glm::mat4(1), {0.55f + 0.45f * fabsf(sinf(beat * 3)), 1, 1}) : rot({0, 0, 1}, 0.5f * sinf(beat) * side), rest[n][3]);
  float sq = 1.0f / sqrtf(s);
  local[0] = glm::translate(glm::mat4(1), glm::vec3(0, lift - dip, 0) + off) * rot({0, 1, 0}, yaw) * rot({0, 0, 1}, tip) * rot({1, 0, 0}, lean) *
             glm::scale(glm::mat4(1), {sq, s, sq}) * rest[0];
}

void Motion::draw(const glm::mat4& placed) const {
  if (actor) actor->draw();
  else if (model) model_draw(*model, placed, &local);
}

json Motion::save() const {
  return {{"state", state}, {"before", before}, {"v", {velocity.x, velocity.y, velocity.z}}, {"f", {t, st, open, phase, beat, swing, s, lift, lean, yaw, round}},
          {"off", {off.x, off.y, off.z}}, {"home", {home.x, home.y, home.z}}, {"clip", actor ? actor->clip : ""}, {"time", actor ? actor->time : 0.0f}};
}

void Motion::load(const json& j) {
  if (!j.is_object()) return;
  state = j["state"], before = j["before"];
  velocity = {j["v"][0], j["v"][1], j["v"][2]};
  float* f[] = {&t, &st, &open, &phase, &beat, &swing, &s, &lift, &lean, &yaw, &round};
  for (int i = 0; i < 11; i++) *f[i] = j["f"][i];
  off = {j["off"][0], j["off"][1], j["off"][2]}, home = {j["home"][0], j["home"][1], j["home"][2]};
  if (actor && !j["clip"].get<std::string>().empty()) actor->play(j["clip"], 0), actor->time = j["time"];
}

// ---------- game/blocky.gd ----------
const float BLOCKY_SIZE[3] = {0.94f, 1.8f, 0.45f};
const char* const BLOCKY_PARTS[6] = {"leg_l", "leg_r", "torso", "head", "arm_l", "arm_r"};

const Model* blocky_model(const json& colours) {
  static std::mutex lock;
  static std::map<std::string, Model> cache;
  static GLuint white = 0;
  std::lock_guard g(lock);
  std::string key = colours.dump();
  if (cache.count(key)) return &cache[key];
  if (!white) {
    uint8_t px[4] = {255, 255, 255, 255};
    white = texture_create(px, 1, 1);
  }
  static const struct { glm::vec3 pivot, size, centre; } P[6] = { // part -> pivot, box size, box centre from the pivot
      {{0.12f, 0.7f, 0}, {0.22f, 0.7f, 0.22f}, {0, -0.35f, 0}}, {{-0.12f, 0.7f, 0}, {0.22f, 0.7f, 0.22f}, {0, -0.35f, 0}},
      {{0, 1.025f, 0}, {0.5f, 0.65f, 0.28f}, {0, 0, 0}},          {{0, 1.575f, 0}, {0.45f, 0.45f, 0.45f}, {0, 0, 0}},
      {{0.36f, 1.33f, 0}, {0.22f, 0.65f, 0.22f}, {0, -0.3f, 0}},  {{-0.36f, 1.33f, 0}, {0.22f, 0.65f, 0.22f}, {0, -0.3f, 0}}};
  Model m;
  auto add = [&](const std::string& name, int parent, glm::vec3 pos, glm::vec3 scale) {
    Node n;
    n.name = name, n.parent = parent, n.pos = pos, n.scale = scale, n.rot = glm::quat(1, 0, 0, 0);
    m.nodes.push_back(n);
    return (int)m.nodes.size() - 1;
  };
  add("body", -1, glm::vec3(0), glm::vec3(1));
  for (int i = 0; i < 6; i++) {
    int pivot = add(BLOCKY_PARTS[i], 0, P[i].pivot, glm::vec3(1));
    int box = add("box", pivot, P[i].centre, P[i].size); // not "leg...": only the pivot is the leg
    Node& b = m.nodes[box];
    b.mesh = godot_mesh(false, 255);
    b.mat.tex = white, b.mat.plain = true; // ps1_tint, "plain": one flat colour
    b.mat.tint = hex_colour(json_get(Json::parse(colours.dump()), BLOCKY_PARTS[i], "#bcbcbc").get<std::string>());
  }
  return &(cache[key] = std::move(m));
}
