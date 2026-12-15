#include "level_edit.h"
#include "grid_level.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <map>
using nlohmann::json;

static double snap(double v, double step) { double k = std::round(1 / step); return std::round(v * k) / k; } // the nearest double to the decimal: "1.68", never "1.6800000000000002"
static json vec_json(glm::vec3 p) { return {snap(p.x, 0.001), snap(p.y, 0.001), snap(p.z, 0.001)}; }
static bool is_point(const json& v) { return v.is_array() && v.size() == 3 && v[0].is_number() && v[1].is_number() && v[2].is_number(); }
static json& items_of(json& rec) {
  if (!rec.contains("items") || !rec["items"].is_array()) rec["items"] = json::array();
  return rec["items"];
}
static size_t item_count(const json& rec) { return rec.contains("items") && rec["items"].is_array() ? rec["items"].size() : 0; }

static std::string point_label(const std::string& k) {
  static const std::map<std::string, std::string> names = {
      {"seat", "seat (where the streamer sits)"}, {"start", "start (spawn point)"}, {"goal", "goal"},
      {"keyboard", "keyboard (the hands)"},       {"mouse", "mouse (the right hand)"}, {"look_chat", "the streamer looks at the chat"},
      {"look_screen", "the streamer looks at the screen"}, {"cam.p", "camera"}, {"cam.look", "the camera looks at"}};
  auto it = names.find(k);
  return it == names.end() ? k : it->second;
}

std::vector<EdObj> ed_objects(const json& rec) {
  std::vector<EdObj> out;
  if (!rec.is_object()) return out;
  if (rec.contains("items") && rec["items"].is_array())
    for (size_t i = 0; i < rec["items"].size(); i++) {
      const json& it = rec["items"][i];
      EdObj o{(int)i};
      o.p = is_point(it.value("p", json())) ? v3(it["p"]) : glm::vec3(0);
      if (it.contains("glb") && it["glb"].is_string()) {
        std::string g = it["glb"];
        size_t a = g.find_last_of('/') + 1, b = g.rfind(".glb");
        o.label = g.substr(a, b == std::string::npos ? std::string::npos : b - a);
      } else {
        char t[96];
        glm::vec3 s = is_point(it.value("s", json())) ? v3(it["s"]) : glm::vec3(0);
        std::string material = is_grid_block(it) ? it.value("texture", "concrete") : it.value("c", std::string(""));
        snprintf(t, sizeof t, "%s %s %.2f x %.2f x %.2f", is_grid_block(it) ? "block" : it.value("glow", 0) ? "glow box" : "box", material.c_str(), s.x, s.y, s.z);
        o.label = t;
      }
      if (it.contains("label") && it["label"].is_string()) o.label = it["label"].get<std::string>() + " (" + o.label + ")";
      if (it.contains("kind") && it["kind"].is_string()) // a level piece (game/pieces.h): what it is, its name
        o.label = it["kind"].get<std::string>() + (it.contains("id") && it["id"].is_string() ? " '" + it["id"].get<std::string>() + "'" : "") + " (" + o.label + ")";
      out.push_back(o);
    }
  for (auto& [k, v] : rec.items())
    if (is_point(v)) out.push_back({-1, k, point_label(k), v3(v)});
  if (rec.contains("cam") && rec["cam"].is_object())
    for (const char* k : {"p", "look"})
      if (is_point(rec["cam"].value(k, json()))) out.push_back({-1, std::string("cam.") + k, point_label(std::string("cam.") + k), v3(rec["cam"][k])});
  return out;
}

static json* slot_of(json& rec, const EdObj& o) { // where an object's position is stored
  if (o.item >= 0) return &items_of(rec)[o.item]["p"];
  if (o.key.rfind("cam.", 0) == 0) return &rec["cam"][o.key.substr(4)];
  return &rec[o.key];
}

bool ed_set_pos(json& rec, int i, glm::vec3 p) {
  auto objs = ed_objects(rec);
  if (i < 0 || i >= (int)objs.size()) return false;
  json v = vec_json(p), *slot = slot_of(rec, objs[i]);
  if (*slot == v) return false;
  if (objs[i].item >= 0 && is_grid_block(rec["items"][objs[i].item])) {
    json next = rec["items"][objs[i].item];
    next["p"] = v;
    if (!grid_block_fits(next, edit_grid(rec))) return false;
  }
  *slot = v;
  return true;
}

bool ed_move(json& rec, int i, glm::vec3 d) {
  auto objs = ed_objects(rec);
  return i >= 0 && i < (int)objs.size() && ed_set_pos(rec, i, objs[i].p + d);
}

bool ed_turn(json& rec, int i, float deg) {
  if (i < 0 || i >= (int)item_count(rec)) return false;
  json& it = rec["items"][i];
  if (is_grid_block(it)) {
    float yaw = std::remainder(it.value("yaw", 0.0f) + deg, 360.0f);
    if (fabsf(deg) < 0.05f) return false;
    json next = it;
    next["yaw"] = snap(yaw, 0.1);
    if (!grid_block_fits(next, edit_grid(rec))) return false;
    it = std::move(next);
    return true;
  }
  if (it.contains("glb")) {
    double y = std::fmod(it.value("yaw", 0.0) + deg, 360.0);
    if (y > 180) y -= 360;
    if (y <= -180) y += 360;
    it["yaw"] = snap(y, 0.1);
    return true;
  }
  if (std::fmod(std::fabs(deg), 180.0f) != 90.0f || !is_point(it.value("s", json()))) return false; // a box has no yaw
  std::swap(it["s"][0], it["s"][2]);
  return true;
}

bool ed_scale(json& rec, int i, float f) {
  if (i < 0 || i >= (int)item_count(rec) || f <= 0) return false;
  json& it = rec["items"][i];
  if (it.contains("glb")) {
    double s = snap(std::max(0.01, it.value("scale", 1.0) * f), 0.001);
    if (s == it.value("scale", 1.0)) return false;
    it["scale"] = s;
    return true;
  }
  if (!is_point(it.value("s", json()))) return false;
  json size = vec_json(glm::max(v3(it["s"]) * f, glm::vec3(0.01f)));
  if (is_grid_block(it)) {
    json next = it;
    next["s"] = size;
    if (!grid_block_fits(next, edit_grid(rec))) return false;
  }
  it["s"] = std::move(size);
  return true;
}

int ed_delete(json& rec, int i) {
  if (i < 0 || i >= (int)item_count(rec)) return i;
  rec["items"].erase(rec["items"].begin() + i);
  return std::min(i, (int)item_count(rec) - 1);
}

int ed_duplicate(json& rec, int i) {
  if (i < 0 || i >= (int)item_count(rec)) return -1;
  json copy = rec["items"][i];
  if (is_point(copy.value("p", json()))) {
    glm::vec3 original = v3(copy["p"]);
    copy["p"] = vec_json(original + glm::vec3(0.3f, 0, 0.3f));
    if (is_grid_block(copy) && !grid_block_fits(copy, edit_grid(rec))) copy["p"] = vec_json(original);
  }
  rec["items"].push_back(copy);
  return (int)item_count(rec) - 1;
}

int ed_add(json& rec, const std::string& glb, glm::vec3 p) {
  items_of(rec).push_back({{"glb", glb}, {"p", vec_json(p)}, {"scale", 1.0}, {"yaw", 0.0}}); // as the rooms' own items are written
  return (int)item_count(rec) - 1;
}

json ed_pieces() {
  static const json t = read_json(res_path("res://game/level_parts.json"));
  return t.is_object() && t.contains("kinds") && t["kinds"].is_object() ? t["kinds"] : json::object();
}

int ed_add_piece(json& rec, const std::string& kind, glm::vec3 p) {
  json ks = ed_pieces();
  if (!ks.contains(kind)) return -1;
  json k = ks[kind], base = k.contains("base") && ks.contains(k.value("base", "")) ? ks[k.value("base", "")] : json::object();
  std::string glb = k.value("glb", base.value("glb", ""));
  json it = {{"kind", kind}, {"p", vec_json(p)}, {"scale", 1.0}, {"yaw", 0.0}, {"id", kind + "_" + std::to_string(item_count(rec))}};
  if (!glb.empty()) it["glb"] = glb;
  json place = k.value("place", json::object()); // kept: a range-for over a temporary's part dangles
  for (auto& [f, v] : place.items()) it[f] = v;  // the links a new piece starts with (a key's colour, a lever's flag)
  items_of(rec).push_back(it);
  return (int)item_count(rec) - 1;
}

json ed_merge(json fresh, const json& orig, const json& edited) {
  if (!fresh.is_object() || !orig.is_object() || !edited.is_object()) return edited;
  std::vector<std::string> keys;
  for (auto& [k, v] : orig.items()) keys.push_back(k);
  for (auto& [k, v] : edited.items())
    if (!orig.contains(k)) keys.push_back(k);
  for (auto& k : keys) {
    bool in_o = orig.contains(k), in_e = edited.contains(k);
    if (in_o && in_e && orig[k] == edited[k]) continue; // not touched: the file's own value stays
    if (!in_e) fresh.erase(k);
    else if (in_o && orig[k].is_object() && edited[k].is_object() && fresh.contains(k) && fresh[k].is_object()) fresh[k] = ed_merge(fresh[k], orig[k], edited[k]);
    else fresh[k] = edited[k];
  }
  return fresh;
}

void EdHistory::push(const json& before) {
  past.push_back(before);
  if (past.size() > KEEP) past.erase(past.begin());
  future.clear();
}
bool EdHistory::undo(json& rec) {
  if (past.empty()) return false;
  future.push_back(rec), rec = past.back(), past.pop_back();
  return true;
}
bool EdHistory::redo(json& rec) {
  if (future.empty()) return false;
  past.push_back(rec), rec = future.back(), future.pop_back();
  return true;
}

bool ed_drag_apply(json& rec, int i, int kind, glm::vec3 v) {
  if (kind == 0) return ed_move(rec, i, v);
  if (kind == 1) return ed_turn(rec, i, v.x) || ((int)lroundf(v.x / 90) % 2 != 0 && ed_turn(rec, i, 90));
  return kind == 2 && ed_scale(rec, i, v.x);
}

bool EdHistory::drag(json& rec, const std::string& msg) {
  int id = 0, i = 0, kind = 0;
  glm::vec3 v(0);
  if (sscanf(msg.c_str(), "%d %d %d %f %f %f", &id, &i, &kind, &v.x, &v.y, &v.z) < 4) return false;
  if (id != drag_id) drag_id = id, drag_base = rec, drag_pushed = false;
  json r = drag_base;
  ed_drag_apply(r, i, kind, v);
  if (r == rec) return false;
  if (!drag_pushed) push(drag_base), drag_pushed = true;
  rec = r;
  return true;
}

// ---------- the edit view ----------
static const glm::vec3 kAxis[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
constexpr float kRing = 1.25f, kPick = 6; // the ring's radius (of an arrow's length); pixels from a handle that still grab it
std::pair<glm::vec3, glm::vec3> model_box(const Model& m) { // every vertex under its node's transform (cached per model)
  static std::map<const Model*, std::pair<glm::vec3, glm::vec3>> cache;
  if (auto it = cache.find(&m); it != cache.end()) return it->second;
  glm::vec3 lo(1e9f), hi(-1e9f);
  std::vector<glm::mat4> g(m.nodes.size());
  for (size_t i = 0; i < m.nodes.size(); i++) {
    g[i] = (m.nodes[i].parent < 0 ? glm::mat4(1) : g[m.nodes[i].parent]) * node_local(m.nodes[i]);
    for (const Vertex& v : m.nodes[i].verts) {
      glm::vec3 p = glm::vec3(g[i] * glm::vec4(v.pos, 1));
      lo = glm::min(lo, p), hi = glm::max(hi, p);
    }
  }
  if (lo.x > hi.x) lo = glm::vec3(-0.25f), hi = glm::vec3(0.25f); // no mesh: a small box to grab
  return cache[&m] = {lo, hi};
}

static bool object_bounds(const json& rec, const EdObj& o, glm::mat4& at, glm::vec3& lo, glm::vec3& hi) {
  at = glm::translate(glm::mat4(1), o.p);
  if (o.item < 0) { // a point: a small cube
    lo = glm::vec3(-0.05f), hi = glm::vec3(0.05f);
    return true;
  }
  const json& it = rec["items"][o.item];
  if (is_grid_block(it)) {
    BlockShape shape = block_shape(it);
    lo = shape.low - o.p;
    hi = shape.high - o.p;
    return !shape.triangles.empty();
  }
  if (it.contains("glb") && it["glb"].is_string()) {
    const Model* m = load_glb(it["glb"], it.value("c", json::object()));
    std::tie(lo, hi) = model_box(*m);
    at = glm::scale(glm::rotate(at, glm::radians(it.value("yaw", 0.0f)), {0, 1, 0}), glm::vec3(it.value("scale", 1.0f)));
    return !m->nodes.empty() && glm::all(glm::lessThanEqual(lo, hi));
  }
  glm::vec3 s = is_point(it.value("s", json())) ? v3(it["s"]) : glm::vec3(0.1f);
  lo = -s * 0.5f, hi = s * 0.5f;
  return true;
}

bool ed_bounds(const json& rec, int i, glm::mat4& at, glm::vec3& lo, glm::vec3& hi) {
  auto objs = ed_objects(rec);
  return i >= 0 && i < (int)objs.size() && object_bounds(rec, objs[i], at, lo, hi);
}

glm::vec3 ed_surface_position(const json& item, glm::vec3 point, glm::vec3 normal) {
  glm::vec3 origin = v3(item.value("p", json{0, 0, 0}));
  float support = 0;
  if (is_grid_block(item)) {
    BlockShape shape = block_shape(item);
    if (!shape.triangles.empty()) support = 1e30f;
    for (const auto& face : shape.triangles)
      for (glm::vec3 vertex : face.points) support = std::min(support, glm::dot(vertex - origin, normal));
  } else {
    json rec = {{"items", {item}}};
    glm::mat4 at;
    glm::vec3 lo, hi;
    if (ed_bounds(rec, 0, at, lo, hi)) {
      glm::vec3 local = glm::transpose(glm::mat3(at)) * normal;
      support = glm::dot(local, glm::vec3(local.x > 0 ? lo.x : hi.x, local.y > 0 ? lo.y : hi.y, local.z > 0 ? lo.z : hi.z));
    }
  }
  return point + normal * (0.002f - support);
}

glm::vec3 EdView::forward() const { return {-sinf(yaw) * cosf(pitch), sinf(pitch), -cosf(yaw) * cosf(pitch)}; }
void EdView::set_projection(EdProjection next) {
  if (projection == next) return;
  projection = next;
  _held = _hot = -1;
  _mouse = glm::vec2(-1);
  version++;
}
void EdView::look_at(glm::vec3 eye, glm::vec3 at) {
  glm::vec3 d = at - eye;
  cam = eye, yaw = atan2f(-d.x, -d.z), pitch = atan2f(d.y, glm::length(glm::vec2(d.x, d.z)));
  version++;
}
glm::mat4 EdView::view() const {
  const glm::vec3 centre = plan_size * 0.5f;
  switch (projection) {
    case EdProjection::Top: return glm::lookAt(glm::vec3(centre.x, plan_size.y + 4, centre.z), centre, {0, 0, -1});
    case EdProjection::Front: return glm::lookAt(glm::vec3(centre.x, centre.y, plan_size.z + 4), centre, {0, 1, 0});
    case EdProjection::Side: return glm::lookAt(glm::vec3(-4, centre.y, centre.z), centre, {0, 1, 0});
    case EdProjection::Perspective: return glm::inverse(glm::rotate(glm::rotate(glm::translate(glm::mat4(1), cam), yaw, {0, 1, 0}), pitch, {1, 0, 0}));
  }
  return glm::mat4(1);
}
glm::mat4 EdView::proj(int w, int h) const {
  float aspect = float(w) / h;
  if (projection == EdProjection::Perspective) return glm::perspective(glm::radians(fov), aspect, 0.05f, 400.0f);
  const bool top = projection == EdProjection::Top, side = projection == EdProjection::Side;
  float width = side ? plan_size.z : plan_size.x;
  float height = top ? plan_size.z : plan_size.y;
  float depth = top ? plan_size.y : side ? plan_size.x : plan_size.z;
  float half_y = std::max(width / aspect, height) * 0.58f;
  float half_x = half_y * aspect;
  return glm::ortho(-half_x, half_x, -half_y, half_y, 0.01f, depth + 8);
}
glm::vec3 EdView::ray_origin(float px, float py, int w, int h) const {
  if (projection == EdProjection::Perspective) return cam;
  glm::vec4 ndc(2 * px / w - 1, 1 - 2 * py / h, -1, 1);
  return glm::vec3(glm::inverse(proj(w, h) * view()) * ndc);
}
glm::vec3 EdView::ray(float px, float py, int w, int h) const {
  if (projection != EdProjection::Perspective)
    return -glm::vec3(glm::transpose(view())[2]);
  glm::vec4 ndc(2 * px / w - 1, 1 - 2 * py / h, 1, 1);
  glm::vec4 p = glm::inverse(proj(w, h) * view()) * ndc;
  return glm::normalize(glm::vec3(p) / p.w - cam);
}

bool EdView::fly(float dt, const ShmInput& in, int w, int h) {
  if (_held >= 0 || projection != EdProjection::Perspective) return _mouse = glm::vec2(-1), false;
  bool moved = false;
  glm::vec2 m(in.mouse_x, in.mouse_y);
  if ((in.mouse_buttons & 4) && _mouse.x >= 0 && m != _mouse) { // the right button held: look around
    yaw -= (m.x - _mouse.x) * 3.0f / w, pitch = std::clamp(pitch - (m.y - _mouse.y) * 3.0f / w, -1.55f, 1.55f);
    moved = true;
  }
  _mouse = (in.mouse_buttons & 4) ? m : glm::vec2(-1);
  auto key = [&](int sc) { return in.keys[sc] != 0; };
  enum { A = 4, D = 7, E = 8, Q = 20, S = 22, W = 26, LSHIFT = 225, RSHIFT = 229 }; // SDL scancodes
  glm::vec3 f = pitch < -1.45f ? glm::vec3(-sinf(yaw), 0, -cosf(yaw)) : forward();
  glm::vec3 r(cosf(yaw), 0, -sinf(yaw)), go(0);
  go += f * (float)(key(W) - key(S)) + r * (float)(key(D) - key(A)) + glm::vec3(0, 1, 0) * (float)(key(E) - key(Q));
  if (go != glm::vec3(0)) cam += glm::normalize(go) * dt * (key(LSHIFT) || key(RSHIFT) ? 12.0f : 3.0f), moved = true;
  (void)h;
  if (moved) version++;
  return moved;
}

static bool ray_box(glm::vec3 o, glm::vec3 d, glm::vec3 lo, glm::vec3 hi, float& t) {
  float t0 = -1e30f, t1 = 1e30f;
  for (int a = 0; a < 3; a++) {
    if (fabsf(d[a]) < 1e-9f) {
      if (o[a] < lo[a] || o[a] > hi[a]) return false;
      continue;
    }
    float u = (lo[a] - o[a]) / d[a], v = (hi[a] - o[a]) / d[a];
    t0 = std::max(t0, std::min(u, v)), t1 = std::min(t1, std::max(u, v));
  }
  t = t0;
  return t0 <= t1 && t0 > 0; // the camera inside a thing's box does not pick it (a room's own shell)
}

EdSurface EdView::surface(const json& rec, glm::vec3 from, glm::vec3 dir, int ignore, bool points) const {
  EdSurface best{-1, 1e30f, glm::vec3(0)};
  auto objects = ed_objects(rec);
  for (int i = 0; i < (int)objects.size(); i++) {
    const EdObj& object = objects[i];
    if (i == ignore || (!points && object.item < 0)) continue;
    glm::mat4 at;
    glm::vec3 lo, hi;
    float t;
    if (object.item >= 0) {
      const json& item = rec["items"][object.item];
      if (is_grid_block(item)) {
        glm::vec3 half = v3(item["s"]) * 0.5f;
        if (item.value("yaw", 0.0f) != 0) half.x = half.z = glm::length(glm::vec2(half.x, half.z));
        glm::vec3 low = object.p - half, high = object.p + half;
        if (!ray_box(from, dir, low, high, t) &&
            !(glm::all(glm::greaterThanEqual(from, low)) && glm::all(glm::lessThanEqual(from, high)))) continue;
        BlockShape shape = block_shape(item);
        if (!ray_box(from, dir, shape.low, shape.high, t) &&
            !(glm::all(glm::greaterThanEqual(from, shape.low)) && glm::all(glm::lessThanEqual(from, shape.high)))) continue;
        for (const auto& face : shape.triangles) {
          if (glm::dot(dir, face.normal) >= 0) continue;
          if (block_ray(face, from, dir, best.distance)) best.object = i, best.normal = face.normal;
        }
        continue;
      }
      if (!points && (!item.contains("s") && !item.contains("glb"))) continue;
    }
    if (!object_bounds(rec, object, at, lo, hi)) continue;
    glm::mat4 inv = glm::inverse(at);
    glm::vec3 o = glm::vec3(inv * glm::vec4(from, 1)), d = glm::vec3(inv * glm::vec4(dir, 0));
    if (!ray_box(o, d, lo, hi, t) || t >= best.distance) continue;
    glm::vec3 hit = o + t * d, normal(0);
    float margin = 1e30f;
    for (int axis = 0; axis < 3; axis++)
      for (float side : {-1.0f, 1.0f}) {
        float distance = fabsf(hit[axis] - (side < 0 ? lo[axis] : hi[axis]));
        if (distance >= margin) continue;
        margin = distance;
        normal = kAxis[axis] * side;
      }
    best = {i, t, glm::normalize(glm::transpose(glm::mat3(inv)) * normal)};
  }
  return best;
}

int EdView::pick(const json& rec, glm::vec3 from, glm::vec3 dir, float* t_out) const {
  EdSurface hit = surface(rec, from, dir, -1, true);
  if (t_out) *t_out = hit.distance;
  return hit.object;
}

void EdView::frame(const json& rec, int i) {
  glm::mat4 at;
  glm::vec3 lo, hi;
  if (!ed_bounds(rec, i, at, lo, hi)) return;
  glm::vec3 c = glm::vec3(at * glm::vec4((lo + hi) * 0.5f, 1));
  float r = glm::length(glm::vec3(at * glm::vec4(hi - lo, 0))) * 0.5f;
  cam = c - forward() * std::max(0.6f, r / tanf(glm::radians(fov) * 0.5f) * 1.1f);
  version++;
}

// A bar between two points (four sides), for an outline that keeps its thickness under any turn or scale.
static void bar(std::vector<Vertex>& v, std::vector<uint32_t>& idx, glm::vec3 a, glm::vec3 b, float th, const uint8_t col[4]) {
  glm::vec3 d = glm::normalize(b - a), u = glm::normalize(glm::cross(d, fabsf(d.y) < 0.9f ? glm::vec3(0, 1, 0) : glm::vec3(1, 0, 0))) * th, w = glm::cross(d, u);
  glm::vec3 ring[4] = {u + w, -u + w, -u - w, u - w};
  for (int s = 0; s < 4; s++) {
    uint32_t base = (uint32_t)v.size();
    glm::vec3 p[4] = {a + ring[s], b + ring[s], b + ring[(s + 1) % 4], a + ring[(s + 1) % 4]};
    for (auto& q : p) {
      Vertex x{q, glm::normalize(ring[s] + ring[(s + 1) % 4])};
      std::copy(col, col + 4, x.col);
      v.push_back(x);
    }
    for (int k : {0, 1, 2, 0, 2, 3, 0, 2, 1, 0, 3, 2}) idx.push_back(base + k); // both windings: seen from inside too
  }
}

void EdView::draw(const json& rec) {
  if (_built != version) {
    _built = version;
    for (Mesh* m : {&_mesh, &_solid})
      if (m->count) mesh_free(*m);
    std::vector<Vertex> v, sv;
    std::vector<uint32_t> idx, sidx;
    std::vector<EdBox> boxes = extra;
    if (rec.contains("edit_grid")) {
      EditGrid grid = edit_grid(rec);
      float y = std::clamp(grid_y, 0.0f, grid.size.y) + 0.008f;
      float step = std::max(grid.step, std::max(grid.size.x, grid.size.z) / 256);
      uint8_t line[4], outline[4];
      vertex_colour(line, {0.14f, 0.30f, 0.36f}, 0);
      vertex_colour(outline, {0.24f, 0.56f, 0.65f}, 0);
      for (float x = 0; x < grid.size.x; x += step) bar(sv, sidx, {x, y, 0}, {x, y, grid.size.z}, 0.009f, line);
      for (float z = 0; z < grid.size.z; z += step) bar(sv, sidx, {0, y, z}, {grid.size.x, y, z}, 0.009f, line);
      bar(sv, sidx, {grid.size.x, y, 0}, {grid.size.x, y, grid.size.z}, 0.012f, outline);
      bar(sv, sidx, {0, y, grid.size.z}, {grid.size.x, y, grid.size.z}, 0.012f, outline);
      boxes.push_back({glm::mat4(1), glm::vec3(0), grid.size, {0.14f, 0.30f, 0.36f}, false});
    }
    auto objs = ed_objects(rec);
    for (int i = 0; i < (int)objs.size(); i++) {
      if (objs[i].item >= 0 && i != sel) continue;
      if (i == sel && objs[i].item >= 0 && is_grid_block(rec["items"][objs[i].item])) {
        BlockShape shape = block_shape(rec["items"][objs[i].item]);
        struct Edge { glm::vec3 a, b, normal; bool outline = true; };
        using PointKey = std::array<int, 3>;
        auto key = [](glm::vec3 p) -> PointKey {
          return {(int)lroundf(p.x * 10000), (int)lroundf(p.y * 10000), (int)lroundf(p.z * 10000)};
        };
        std::map<std::pair<PointKey, PointKey>, Edge> edges;
        for (const auto& triangle : shape.triangles)
          for (int k = 0; k < 3; k++) {
            glm::vec3 a = triangle.points[k], b = triangle.points[(k + 1) % 3];
            PointKey first = key(a), second = key(b);
            if (second < first) std::swap(first, second);
            auto [edge, added] = edges.try_emplace(std::pair{first, second}, Edge{a, b, triangle.normal});
            if (!added) edge->second.outline = glm::dot(edge->second.normal, triangle.normal) < 0.999f;
          }
        uint8_t outline[4];
        vertex_colour(outline, {1.0f, 0.85f, 0.1f}, 0);
        float width = std::clamp(glm::length(shape.high - shape.low) * 0.002f, 0.003f, 0.02f);
        for (const auto& [id, edge] : edges)
          if (edge.outline && glm::length(edge.a - edge.b) > 0.0001f) bar(v, idx, edge.a, edge.b, width, outline);
        continue;
      }
      EdBox b;
      if (!object_bounds(rec, objs[i], b.at, b.lo, b.hi)) continue;
      b.colour = i == sel ? glm::vec3(1.0f, 0.85f, 0.1f) : objs[i].key == "seat" || objs[i].key == "start" ? glm::vec3(0.2f, 1, 0.4f) : glm::vec3(0.3f, 0.8f, 1);
      if (objs[i].item < 0 && i != sel && glm::length(objs[i].p - cam) < 0.4f) continue; // the point the camera stands on (the camera itself)
      boxes.push_back(b);
    }
    for (auto& b : boxes) {
      uint8_t col[4];
      vertex_colour(col, b.colour, 0); // alpha 0: unshaded, as a glowing box
      glm::vec3 c[8];
      for (int k = 0; k < 8; k++) c[k] = glm::vec3(b.at * glm::vec4(k & 1 ? b.hi.x : b.lo.x, k & 2 ? b.hi.y : b.lo.y, k & 4 ? b.hi.z : b.lo.z, 1));
      glm::vec3 mid = (c[0] + c[7]) * 0.5f, size = glm::abs(c[7] - c[0]);
      if (b.solid) { // a solid marker (the block world's spawn point); one round the camera would fill the picture: left out
        if (glm::length(cam - mid) > glm::length(size) * 0.5f + 0.3f) box_add(sv, sidx, mid, size, col);
        continue;
      }
      float th = std::clamp(glm::length(c[7] - c[0]) * 0.006f, 0.004f, 0.05f);
      for (int k = 0; k < 8; k++)
        for (int a : {1, 2, 4})
          if (!(k & a)) bar(v, idx, c[k], c[k | a], th, col);
    }
    glm::vec3 o;
    float len;
    bool item;
    if (projection == EdProjection::Perspective && gizmo_at(rec, o, len, item)) {
      auto colour = [&](int g, glm::vec3 c) {
        uint8_t col[4];
        vertex_colour(col, g == _held || (_held < 0 && g == _hot) ? glm::vec3(1, 1, 0.35f) : c, 0);
        return std::array<uint8_t, 4>{col[0], col[1], col[2], col[3]};
      };
      const glm::vec3 rgb[3] = {{1, 0.15f, 0.15f}, {0.25f, 1, 0.25f}, {0.25f, 0.45f, 1}};
      for (int a = 0; a < 3; a++) {
        auto col = colour(a, rgb[a]);
        bar(v, idx, o, o + kAxis[a] * len, len * 0.025f, col.data());
        box_add(v, idx, o + kAxis[a] * len, glm::vec3(len * 0.12f), col.data());
      }
      if (item) {
        auto ring = colour(G_RING, {1, 0.4f, 1}), cube = colour(G_SCALE, {1, 1, 1});
        for (int k = 0; k < 48; k++) {
          float a0 = k * 6.2831853f / 48, a1 = (k + 1) * 6.2831853f / 48;
          bar(v, idx, o + glm::vec3(cosf(a0), 0, sinf(a0)) * len * kRing, o + glm::vec3(cosf(a1), 0, sinf(a1)) * len * kRing, len * 0.02f, ring.data());
        }
        box_add(v, idx, o, glm::vec3(len * 0.16f), cube.data());
      }
    }
    if (!idx.empty()) _mesh = mesh_create(v, idx);
    if (!sidx.empty()) _solid = mesh_create(sv, sidx);
  }
  Material m = world_material();
  m.glow = 1;
  if (_solid.count) ps1_draw(_solid, m, glm::mat4(1)); // solid markers: hidden behind walls as anything is
  if (!_mesh.count) return;
  glDisable(GL_DEPTH_TEST); // the outlines seen through walls: the thing being moved is never lost behind another
  ps1_draw(_mesh, m, glm::mat4(1));
  glEnable(GL_DEPTH_TEST);
}

// ---------- the drag handle ----------
glm::vec2 EdView::screen(glm::vec3 p, int w, int h) const {
  glm::vec4 c = proj(w, h) * view() * glm::vec4(p, 1);
  if (c.w <= 1e-4f) return glm::vec2(-1e6f); // behind the camera: never under the pointer
  return {(c.x / c.w + 1) * 0.5f * w, (1 - c.y / c.w) * 0.5f * h};
}

bool EdView::gizmo_at(const json& rec, glm::vec3& o, float& len, bool& item) {
  auto objs = ed_objects(rec);
  if (sel < 0 || sel >= (int)objs.size()) return false;
  o = objs[sel].p, item = objs[sel].item >= 0;
  if (_held < 0 && (o != _o || sel != _gsel)) _moved = glm::vec3(0); // the record has caught up with the drag (or another thing is selected)
  if (_held >= 0 || _moved != glm::vec3(0)) o = _o + _moved;
  len = std::max(0.05f, glm::length(o - cam)) * tanf(glm::radians(fov) * 0.5f) * 0.3f; // 30% of half the view's height
  return true;
}

static float seg_dist(glm::vec2 p, glm::vec2 a, glm::vec2 b) {
  glm::vec2 d = b - a;
  float t = glm::dot(d, d) > 0 ? std::clamp(glm::dot(p - a, d) / glm::dot(d, d), 0.0f, 1.0f) : 0;
  return glm::length(p - a - d * t);
}

int EdView::gizmo_hit(const json& rec, float px, float py, int w, int h) {
  glm::vec3 o;
  float len;
  bool item;
  if (!gizmo_at(rec, o, len, item)) return -1;
  glm::vec2 m(px, py), c = screen(o, w, h);
  if (item && glm::length(m - c) < kPick + 1) return G_SCALE; // the middle cube first: the arrows start there
  int best = -1;
  float best_d = kPick;
  for (int a = 0; a < 3; a++) {
    glm::vec2 tip = screen(o + kAxis[a] * len, w, h);
    if (glm::length(tip - c) < 8) continue; // pointing at the camera: a dot, not a handle
    float d = seg_dist(m, c + (tip - c) * 0.2f, tip);
    if (d < best_d) best_d = d, best = a;
  }
  if (item)
    for (int k = 0; k < 48; k++) {
      float a0 = k * 6.2831853f / 48, a1 = (k + 1) * 6.2831853f / 48;
      float d = seg_dist(m, screen(o + glm::vec3(cosf(a0), 0, sinf(a0)) * len * kRing, w, h), screen(o + glm::vec3(cosf(a1), 0, sinf(a1)) * len * kRing, w, h));
      if (d < best_d) best_d = d, best = G_RING;
    }
  return best;
}

// Where the pointer's ray passes nearest the axis line through o: the distance along the axis.
static float axis_param(glm::vec3 o, glm::vec3 a, glm::vec3 from, glm::vec3 dir) {
  glm::vec3 wv = o - from;
  float b = glm::dot(a, dir), den = 1 - b * b;
  return den < 1e-4f ? 0 : (b * glm::dot(dir, wv) - glm::dot(a, wv)) / den;
}

bool EdView::grab(const json& rec, float px, float py, int w, int h) {
  int g = gizmo_hit(rec, px, py, w, h);
  if (g < 0) return false;
  float len;
  bool item;
  gizmo_at(rec, _o, len, item);
  _held = g, _drags++, _gsel = sel, _moved = glm::vec3(0), _px0 = {px, py}, _acc = 0, _last.clear();
  if (g < 3) _s0 = axis_param(_o, kAxis[g], cam, ray(px, py, w, h));
  glm::vec2 c = screen(_o, w, h);
  _ang = atan2f(c.y - py, px - c.x);
  version++;
  return true;
}

std::string EdView::drag(const json& rec, const ShmInput& in, int w, int h) {
  if (_held < 0) { // the handle under the pointer lights up
    int hot = (in.mouse_buttons & 4) ? -1 : gizmo_hit(rec, in.mouse_x, in.mouse_y, w, h);
    if (hot != _hot) _hot = hot, version++;
    return "";
  }
  if (!(in.mouse_buttons & 1)) return _held = -1, version++, ""; // let go: the last message already went
  bool snap_on = in.keys[224] || in.keys[228]; // SDL scancodes: left / right Ctrl
  glm::vec2 m(in.mouse_x, in.mouse_y);
  glm::vec3 v(0);
  int kind = 0;
  if (_held < 3) {
    float d = axis_param(_o, kAxis[_held], cam, ray(m.x, m.y, w, h)) - _s0;
    if (snap_on) d = std::round((_o[_held] + d) / 0.25f) * 0.25f - _o[_held]; // onto the 0.25 m grid on that axis
    v = kAxis[_held] * d, _moved = v;
  } else if (_held == G_RING) {
    glm::vec2 c = screen(_o, w, h);
    float a = atan2f(c.y - m.y, m.x - c.x), step = a - _ang; // screen angle, counter-clockwise
    step -= 6.2831853f * std::round(step / 6.2831853f);
    _ang = a, _acc += step;
    float deg = glm::degrees(_acc) * (cam.y >= _o.y ? 1.0f : -1.0f); // seen from below the ring turns the other way
    v.x = snap_on ? std::round(deg / 15) * 15 : deg, kind = 1;
  } else {
    float f = exp2f((_px0.y - m.y) / 100);
    v.x = snap_on ? std::max(0.1f, std::round(f * 10) / 10) : f, kind = 2;
  }
  char t[128];
  snprintf(t, sizeof t, "%d %d %d %.4f %.4f %.4f", _drags, sel, kind, v.x, v.y, v.z);
  if (_last == t) return "";
  version++;
  return _last = t;
}
