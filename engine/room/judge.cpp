// ore_room.exe --judge: the judging shot (replaces Godot's judge_shot.gd / pregen_shots.gd / creature_parade.gd).
// PNG pictures of models, streamer presets and rooms drawn by the engine's own PS1 renderer, with no play, no sound
// and no shared memory. Started by OreEngine.exe --judge (a scratch library, the silent driver); refused otherwise.
// Commands and names: engine/judging/JUDGING_SHOT.md.
#include "actor.h"
#include "library.h"
#include "log.h"
#include "worker.h"
#include "../game/motion.h"
#include <cmath>
#include <filesystem>
#include <limits>
#include <set>
#include <stdexcept>
#include <glm/gtc/matrix_transform.hpp>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image.h>
#include <stb_image_write.h>
#include <stb_easy_font.h>
using nlohmann::json;
namespace fs = std::filesystem;

// shortcut: a plain unit box for blocky_human (motion.cpp's blocky_model asks for hand.cpp's godot_mesh, whose UVs a
// one-colour part never shows); use the game's own if a textured built-in model is ever added.
Mesh godot_mesh(bool, uint8_t alpha) {
  static Mesh m;
  if (!m.count) {
    std::vector<Vertex> v;
    std::vector<uint32_t> idx;
    uint8_t col[4] = {255, 255, 255, alpha};
    box_add(v, idx, glm::vec3(0), glm::vec3(1), col);
    m = mesh_create(v, idx);
  }
  return m;
}

struct Image {
  int w = 0, h = 0;
  std::vector<uint8_t> px; // RGBA, top row first
  Image(int w_ = 0, int h_ = 0, uint32_t rgb = 0x202228) : w(w_), h(h_), px(w_ * h_ * 4) {
    for (int i = 0; i < w * h; i++) px[i * 4] = rgb >> 16, px[i * 4 + 1] = rgb >> 8 & 255, px[i * 4 + 2] = rgb & 255, px[i * 4 + 3] = 255;
  }
  void fill(int x0, int y0, int x1, int y1, uint32_t rgb) {
    for (int y = std::max(y0, 0); y < std::min(y1, h); y++)
      for (int x = std::max(x0, 0); x < std::min(x1, w); x++) {
        uint8_t* p = &px[(y * w + x) * 4];
        p[0] = rgb >> 16, p[1] = rgb >> 8 & 255, p[2] = rgb & 255, p[3] = 255;
      }
  }
  void blit(const Image& s, int x, int y, int scale = 1) { // nearest-neighbour, as the PS1 look wants
    for (int sy = 0; sy < s.h * scale; sy++)
      for (int sx = 0; sx < s.w * scale; sx++)
        if (x + sx >= 0 && x + sx < w && y + sy >= 0 && y + sy < h) memcpy(&px[((y + sy) * w + x + sx) * 4], &s.px[((sy / scale) * s.w + sx / scale) * 4], 4);
  }
  void text(int x, int y, const std::string& t, int scale = 2, uint32_t rgb = 0xe8e8e8) { // stb_easy_font's quads, filled
    static char buf[60000];
    int quads = stb_easy_font_print(0, 0, (char*)t.c_str(), nullptr, buf, sizeof buf);
    for (int q = 0; q < quads; q++) {
      float* v = (float*)(buf + q * 64); // 4 vertices of x, y, z, colour
      fill(x + (int)(v[0] * scale), y + (int)(v[1] * scale), x + (int)(v[8] * scale), y + (int)(v[9] * scale), rgb);
    }
  }
};
static int text_w(const std::string& t, int scale = 2) { return stb_easy_font_width((char*)t.c_str()) * scale; }

static bool save(const Image& im, const std::string& path) {
  std::error_code ec;
  if (fs::path(path).has_parent_path()) fs::create_directories(fs::path(path).parent_path(), ec);
  stbi_flip_vertically_on_write(0);
  bool ok = stbi_write_png(path.c_str(), im.w, im.h, 4, im.px.data(), im.w * 4) != 0;
  printf("%s %s (%d x %d)\n", ok ? "wrote" : "CANNOT WRITE", path.c_str(), im.w, im.h);
  return ok;
}

static Image load_picture(const std::string& path, int w, int h) { // any PNG/JPG, fitted into w x h (letterboxed)
  Image out(w, h, 0x101114);
  int sw, sh, c;
  uint8_t* p = stbi_load(path.c_str(), &sw, &sh, &c, 4);
  if (!p) {
    out.text(8, 8, "cannot read " + fs::path(path).filename().string(), 2, 0xff6060);
    return out;
  }
  float k = std::min((float)w / sw, (float)h / sh);
  int dw = std::max(1, (int)(sw * k)), dh = std::max(1, (int)(sh * k)), ox = (w - dw) / 2, oy = (h - dh) / 2;
  for (int y = 0; y < dh; y++)
    for (int x = 0; x < dw; x++) memcpy(&out.px[((oy + y) * w + ox + x) * 4], &p[(std::min(sh - 1, (int)(y / k)) * sw + std::min(sw - 1, (int)(x / k))) * 4], 4);
  stbi_image_free(p);
  for (int i = 0; i < w * h; i++) out.px[i * 4 + 3] = 255;
  return out;
}

// ---------- what a name means ----------
// <creature in game/sandbox/creatures.json> | <model name in assets/index.json> | <streamer preset in prompts.json> |
// streamer:<any streamer prompt> | room:<room prompt> | <record>.json | <picture>.png/.jpg (already made, e.g. a game view)
struct Subject {
  std::string name, label, error;
  const Model* model = nullptr;
  glm::vec3 scale{1};
  std::shared_ptr<Actor> actor;
  json room; // a room record
  std::string picture;
};

static json index_entry(const std::string& name) {
  static json idx = read_json(res_path("res://assets/index.json"));
  for (auto& e : idx)
    if (e.value("name", "") == name && e.contains("path")) return e;
  return nullptr;
}

static std::string g_clip = "idle"; // --clip <name> [--at <s>]: bodies held at that moment of any clip (Mixamo library too)
static float g_clip_at = 0;

static Subject subject(const std::string& name) {
  Subject s;
  s.name = s.label = name;
  auto ends = [&](const char* x) { return name.size() > strlen(x) && name.compare(name.size() - strlen(x), strlen(x), x) == 0; };
  auto streamer = [&](const json& rec) {
    s.actor = std::make_shared<Actor>();
    if (!s.actor->setup(rec.value("actor", ""), rec.value("tints", json::object()), rec.value("swap", json::object()))) {
      s.error = "body " + rec.value("actor", "?") + " did not load";
      return; // an actor that did not set up has no skeleton to pose
    }
    s.actor->play(g_clip, 0), s.actor->update(g_clip_at);
    if (s.actor->clip != g_clip) s.error = "no clip " + g_clip;
  };
  if (ends(".png") || ends(".jpg") || ends(".jpeg")) return s.picture = name, s.label = fs::path(name).filename().string(), s;
  if (ends(".json")) {
    json rec = read_json(name);
    s.label = fs::path(name).filename().string();
    if (rec.is_object() && rec.contains("actor")) streamer(rec);
    else if (rec.is_object() && rec.contains("cam")) s.room = rec;
    else s.error = "not a streamer or room record";
    return s;
  }
  if (name.rfind("room:", 0) == 0 || name.rfind("streamer:", 0) == 0) {
    std::string area = name.substr(0, name.find(':')), prompt = name.substr(name.find(':') + 1);
    Lib::dry = true; // a judging shot lists nothing in requests.json
    json rec = json::parse(Lib::resolve(area, prompt)["rec"].dump());
    Lib::dry = false;
    if (!rec.is_object() || rec.empty()) return s.error = "no " + area + " record for '" + prompt + "'", s;
    if (area == "room") s.room = rec;
    else streamer(rec), s.label = prompt + " (" + fs::path(rec.value("actor", "")).stem().string() + ")";
    return s;
  }
  static json creatures = read_json(res_path("res://game/sandbox/creatures.json")).value("creatures", json::object());
  if (creatures.contains(name) && name[0] != '_') { // as the block sandbox shows it: its model, tint and scale (creatures.cpp)
    const json& k = creatures[name];
    std::string model = k.value("model", name);
    json tints = json::object(), parts = json::object();
    if (model == "blocky_human") {
      for (const char* p : BLOCKY_PARTS) parts[p] = 1;
    } else if (json e = index_entry(model); e.is_object()) {
      parts = sidecar(e["path"]).is_object() ? sidecar(e["path"]).value("parts", json::object()) : json::object();
    } else return s.error = "model '" + model + "' not in assets/index.json", s;
    if (k.contains("tint"))
      for (auto& [p, v] : parts.items()) tints[p] = k["tint"];
    json own = k.value("c", json::object());
    for (auto& [p, v] : own.items()) tints[p] = v;
    s.model = model == "blocky_human" ? blocky_model(tints) : load_glb(index_entry(model)["path"], tints);
    json sc = k.value("scale", json(1.0));
    s.scale = sc.is_array() && sc.size() == 3 ? v3(sc) : glm::vec3(sc.is_number() ? sc.get<float>() : 1.0f);
    s.label = name + (model != name ? " (" + model + ")" : "");
    return s;
  }
  if (json e = index_entry(name); e.is_object()) {
    if (e.value("kind", "") == "actor") streamer(json{{"actor", e["path"]}});
    else s.model = load_glb(e["path"], json::object());
    return s;
  }
  json presets = read_json(Lib::PROMPTS).value("streamer", json::object());
  if (presets.contains(name)) return streamer(presets[name]), s.label = name + " (" + fs::path(presets[name].value("actor", "")).stem().string() + ")", s;
  s.error = "unknown name";
  return s;
}

static std::vector<std::string> expand(const std::string& name) { // @creatures, @streamers, @<index kind> (@actor, @enemy...)
  std::vector<std::string> out;
  if (name == "@creatures") {
    json all = read_json(res_path("res://game/sandbox/creatures.json")).value("creatures", json::object());
    for (auto& [k, v] : all.items())
      if (k[0] != '_') out.push_back(k);
  } else if (name == "@streamers") {
    json all = read_json(Lib::PROMPTS).value("streamer", json::object());
    for (auto& [k, v] : all.items()) out.push_back(k);
  } else if (name[0] == '@') {
    for (auto& e : read_json(res_path("res://assets/index.json")))
      if (e.contains("path") && e.value("kind", "") == name.substr(1)) out.push_back(e["name"]);
  } else out.push_back(name);
  return out;
}

// ---------- drawing ----------
static glm::mat4 subject_at(const Subject& s, float yaw) { return glm::scale(glm::rotate(glm::mat4(1), glm::radians(yaw), {0, 1, 0}), s.scale); }

static void bounds(const Model& m, const glm::mat4& at, glm::vec3& lo, glm::vec3& hi) { // the shown meshes' box
  std::vector<glm::mat4> g(m.nodes.size());
  std::vector<char> shown(m.nodes.size());
  for (size_t i = 0; i < m.nodes.size(); i++) {
    const Node& n = m.nodes[i];
    g[i] = (n.parent < 0 ? at : g[n.parent]) * node_local(n);
    shown[i] = n.visible && (n.parent < 0 || shown[n.parent]);
    if (!shown[i] || !n.mesh.count) continue;
    for (int k = 0; k < 8 && n.verts.empty(); k++) { // a code-built unit box (blocky_human) keeps no vertices
      glm::vec3 p = glm::vec3(g[i] * glm::vec4(k & 1 ? 0.5f : -0.5f, k & 2 ? 0.5f : -0.5f, k & 4 ? 0.5f : -0.5f, 1));
      lo = glm::min(lo, p), hi = glm::max(hi, p);
    }
    for (auto& v : n.verts) {
      glm::vec3 p = glm::vec3(g[i] * glm::vec4(v.pos, 1));
      lo = glm::min(lo, p), hi = glm::max(hi, p);
    }
  }
}

static Image read_back(int w, int h, bool opaque = true) {
  Image im(w, h);
  std::vector<uint8_t> raw(w * h * 4);
  glReadPixels(0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, raw.data());
  for (int y = 0; y < h; y++) memcpy(&im.px[y * w * 4], &raw[(h - 1 - y) * w * 4], w * 4); // GL's rows are bottom first
  if (opaque)
    for (int i = 0; i < w * h; i++) im.px[i * 4 + 3] = 255;
  return im;
}

static void bind_target(int w, int h) {
  static std::map<std::pair<int, int>, Target> targets;
  auto key = std::make_pair(w, h);
  if (!targets.count(key)) targets[key] = target_create(w, h);
  glBindFramebuffer(GL_FRAMEBUFFER, targets[key].fbo);
  glViewport(0, 0, w, h);
}

// The neutral stand: a grey disc-ish slab under the model, a fixed grey sky, one sun from the camera's upper left. The
// camera never moves; the model turns (yaw 0 = its front to the camera), framed to fit; `height` gets its size in metres.
// cover: the share of pixels the model changed (a stand-only picture drawn first), so a model that draws nothing shows.
static Image render_model(const Subject& s, float yaw, int w, int h, float* height, float* cover) {
  glm::vec3 lo(1e9f), hi(-1e9f);
  glm::mat4 at = subject_at(s, yaw);
  if (s.actor) s.actor->at = at, bounds(s.actor->model, at, lo, hi);
  else if (s.model) bounds(*s.model, at, lo, hi);
  if (lo.x > hi.x) lo = glm::vec3(-0.5f, 0, -0.5f), hi = glm::vec3(0.5f, 1, 0.5f);
  if (height) *height = hi.y - std::min(lo.y, 0.0f);
  float foot = std::max({hi.x - lo.x, hi.z - lo.z, 0.4f}) * 0.75f;
  World stand = world_build(json{{"sky", "#4a4e57"}, {"ambient", "#c4c4c4"}, {"sun", {-40, -35}},
                                 {"items", {{{"c", "#7c7f86"}, {"p", {0, -0.03f * foot, 0}}, {"s", {foot * 2, 0.06f * foot, foot * 2}}}}}});
  glm::vec3 c = (lo + hi) * 0.5f;
  float r = glm::length(hi - lo) * 0.5f, fov = 30, half = std::min(glm::radians(fov * 0.5f), atanf(tanf(glm::radians(fov * 0.5f)) * w / h));
  float dist = r / sinf(half) * 0.95f; // the bounding sphere fits the narrower way (a box's corners rarely all show)
  glm::vec3 eye = c + glm::vec3(0, sinf(glm::radians(12.0f)), cosf(glm::radians(12.0f))) * dist;
  View v = stand.env;
  v.view = glm::lookAt(eye, c, {0, 1, 0});
  v.proj = glm::perspective(glm::radians(fov), (float)w / h, dist * 0.02f, dist * 6);
  v.w = w, v.h = h;
  bind_target(w, h);
  Image bare, im;
  for (int pass = 0; pass < 2; pass++) {
    ps1_begin(v);
    world_draw(stand);
    if (pass && s.actor) s.actor->draw();
    else if (pass && s.model) model_draw(*s.model, at);
    ps1_end();
    (pass ? im : bare) = read_back(w, h);
  }
  int changed = 0;
  for (int i = 0; i < w * h; i++) changed += memcmp(&im.px[i * 4], &bare.px[i * 4], 3) != 0;
  *cover = (float)changed / (w * h);
  world_free(stand);
  return im;
}

struct RegisteredCamera {
  glm::mat4 view, proj;
  int w, h;
};

static glm::dvec3 registered_vector(const json& cam, const char* key) {
  const json& vec = cam.at(key);
  if (vec.is_array() && vec.size() == 3 && vec[0].is_number() && vec[1].is_number() && vec[2].is_number()) {
    glm::dvec3 value(vec[0].get<double>(), vec[1].get<double>(), vec[2].get<double>());
    if (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z)) return value;
  }
  throw std::runtime_error(std::string("registered camera requires a finite XYZ vector for ") + key);
}

static RegisteredCamera registered_camera(const json& cam) {
  if (!cam.is_object() || cam.value("mode", "") != "registered_raw" || cam.value("projection", "") != "orthographic")
    throw std::runtime_error("room-registered requires cam.mode=registered_raw and cam.projection=orthographic");

  const json& frame = cam.at("frame_px");
  GLint max_texture = 0, max_renderbuffer = 0, max_viewport[2] = {};
  glGetIntegerv(GL_MAX_TEXTURE_SIZE, &max_texture);
  glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &max_renderbuffer);
  glGetIntegerv(GL_MAX_VIEWPORT_DIMS, max_viewport);
  const int max_target = std::min(max_texture, max_renderbuffer);
  if (!frame.is_array() || frame.size() != 2 || !frame[0].is_number_integer() || !frame[1].is_number_integer() ||
      frame[0] < 1 || frame[1] < 1 || frame[0] > std::min(max_target, max_viewport[0]) ||
      frame[1] > std::min(max_target, max_viewport[1]))
    throw std::runtime_error("registered frame_px must be two positive integer dimensions supported by the framebuffer");
  const int w = frame[0].get<int>(), h = frame[1].get<int>();
  if (w > std::numeric_limits<int>::max() / 4 / h)
    throw std::runtime_error("registered frame exceeds readback size");

  const json& scale = cam.at("px_per_m");
  const double ppm = scale.is_number() ? scale.get<double>() : 0;
  if (!std::isfinite(ppm) || ppm <= 0 || !std::isnormal(float(2 * ppm / w)) || !std::isnormal(float(2 * ppm / h)))
    throw std::runtime_error("registered px_per_m must be positive, finite and representable by the projection");

  const glm::dvec3 eye = registered_vector(cam, "eye"), target = registered_vector(cam, "target");
  const glm::dvec3 up = registered_vector(cam, "up");
  const double distance = glm::length(target - eye), up_length = glm::length(up);
  if (!std::isfinite(distance) || distance <= 0 || !std::isfinite(up_length) || up_length <= 0 ||
      glm::length(glm::cross((target - eye) / distance, up / up_length)) <= 1e-8)
    throw std::runtime_error("registered camera requires distinct eye/target and independent up");

  glm::mat4 view(glm::lookAt(eye, target, up / up_length));
  for (int col = 0; col < 4; col++)
    for (int row = 0; row < 4; row++)
      if (!std::isfinite(view[col][row])) throw std::runtime_error("registered view matrix is not representable");

  // Registration uses continuous pixel coordinates. GL samples at (i + 0.5, j + 0.5).
  // Keep the signed origin at the frame centre, with no half-texel camera shift.
  const double half_w = 0.5 * w / ppm, half_h = 0.5 * h / ppm;
  return {view, glm::mat4(glm::ortho(-half_w, half_w, -half_h, half_h, 0.05, 4000.0)), w, h};
}

static Image render_room(const json& rec, int w, int h, const RegisteredCamera* registered = nullptr) {
  const json& cam = rec.at("cam");
  View v;
  if (!registered && (cam.value("mode", "") == "registered_raw" || cam.value("projection", "") == "orthographic"))
    throw std::runtime_error("registered orthographic camera requires --judge room-registered");
  World room = world_build(rec);
  v = room.env;
  if (registered) {
    v.view = registered->view;
    v.proj = registered->proj;
    v.snap_off = true;
  } else { // the record's perspective camera, as the webcam shows it
    v.view = glm::lookAt(v3(cam.at("p")), v3(cam.at("look")), {0, 1, 0});
    v.proj = glm::perspective(glm::radians(cam.value("fov", 50.0f)), (float)w / h, 0.05f, 4000.0f);
  }
  v.w = w, v.h = h;
  bind_target(w, h);
  if (registered && glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    world_free(room);
    throw std::runtime_error("registered framebuffer is incomplete");
  }
  ps1_begin(v);
  world_draw(room);
  ps1_end();
  Image im = read_back(w, h, !registered);
  world_free(room);
  if (registered && glGetError() != GL_NO_ERROR)
    throw std::runtime_error("registered framebuffer rendering or readback failed");
  return im;
}

// PS1 sizes: a model at 320 x 240, a room at the webcam's 360 x 246; both shown nearest-neighbour enlarged.
constexpr int kMW = 320, kMH = 240, kRW = 360, kRH = 246;

static Image render(const Subject& s, float yaw, int w, int h, std::string* note) { // one panel at w x h (enlarged to fit)
  if (!s.error.empty()) {
    Image im(w, h, 0x401818);
    im.text(8, 8, s.error, 2, 0xff8080);
    return *note = "ERROR " + s.error, im;
  }
  if (!s.picture.empty()) return load_picture(s.picture, w, h);
  bool room = s.room.is_object();
  int rw = room ? kRW : kMW, rh = room ? kRH : kMH, k = std::max(1, std::min(w / rw, h / rh));
  if (w < rw || h < rh) rw = w, rh = h, k = 1; // a contact sheet's small cell: rendered at its own size
  float height = 0, cover = 0;
  Image native = room ? render_room(s.room, rw, rh) : render_model(s, yaw, rw, rh, &height, &cover);
  if (!room) {
    char t[48];
    snprintf(t, sizeof t, cover < 0.005f ? "ERROR nothing drawn" : "%.2f m", height);
    *note = t;
  }
  Image out(w, h, 0x101114);
  out.blit(native, (w - rw * k) / 2, (h - rh * k) / 2, k);
  return out;
}

static Image caption(Image body, const std::string& text) { // a short strip under the picture
  Image out(body.w, body.h + 28, 0x15161a);
  out.blit(body, 0, 0);
  out.text(8, body.h + 7, text, 2);
  return out;
}

static std::string out_path(const std::string& given, const std::string& stem) {
  if (!given.empty()) return given;
  std::string safe;
  for (char ch : stem) safe += isalnum((unsigned char)ch) || ch == '-' || ch == '_' ? ch : '_';
  return res_path("res://library/pregen/sheets/" + safe + ".png");
}

static float view_yaw(const std::string& v) { return v == "side" ? 90.0f : v == "back" ? 180.0f : v == "3q" ? 35.0f : 0.0f; }

static int run(const std::vector<std::string>& args, const std::string& out, const std::string& view, int cols) {
  std::string cmd = args[0];
  std::string note;
  if (cmd == "room-registered") {
    const json scene = read_json(args[1]);
    const RegisteredCamera camera = registered_camera(scene.at("cam"));
    return save(render_room(scene, camera.w, camera.h, &camera), out) ? 0 : 1;
  }
  if (cmd == "model") { // front, three-quarter, side
    Subject s = subject(args[1]);
    if (!s.error.empty()) printf("ERROR %s: %s\n", args[1].c_str(), s.error.c_str());
    Image strip(kMW * 2 * 3, kMH * 2);
    std::string n;
    const char* names[] = {"front", "3q", "side"};
    for (int i = 0; i < 3; i++) strip.blit(render(s, view_yaw(names[i]), kMW * 2, kMH * 2, &n), i * kMW * 2, 0), strip.text(i * kMW * 2 + 8, 8, names[i], 2, 0xb0b0b0);
    return save(caption(strip, s.label + "   " + n + "   front | three-quarter | side"), out_path(out, "model_" + args[1])) && n.rfind("ERROR", 0) ? 0 : 1;
  }
  if (cmd == "room") {
    std::string name = args[1].size() > 5 && args[1].substr(args[1].size() - 5) == ".json" ? args[1] : "room:" + args[1];
    Subject s = subject(name);
    return save(caption(render(s, 0, kRW * 4 / 3, kRH * 4 / 3, &note), "room: " + args[1]), out_path(out, "room_" + args[1])) && note.rfind("ERROR", 0) ? 0 : 1;
  }
  if (cmd == "side") { // the reference left, the engine right, the same size
    Subject s = subject(args[2]);
    bool room = s.room.is_object();
    int w = room ? kRW * 4 / 3 : kMW * 2, h = room ? kRH * 4 / 3 : kMH * 2;
    Image both(w * 2, h);
    both.blit(load_picture(args[1], w, h), 0, 0);
    both.blit(render(s, view_yaw(view), w, h, &note), w, 0);
    both.text(8, 8, "reference", 2, 0xb0b0b0), both.text(w + 8, 8, "Ore Engine", 2, 0xb0b0b0);
    return save(caption(both, s.label + "   " + note + "   left: " + fs::path(args[1]).filename().string() + "   right: engine, " + view), out_path(out, "side_" + args[2])) &&
                   note.rfind("ERROR", 0) ? 0 : 1;
  }
  if (cmd == "sheet") { // many, each labelled
    std::vector<std::string> names;
    for (size_t i = 1; i < args.size(); i++)
      for (auto& n : expand(args[i])) names.push_back(n);
    if (names.empty()) return fprintf(stderr, "nothing to show\n"), 2;
    const int cw = 160, ch = 200, lh = 30;
    int c = std::min(cols, (int)names.size()), rows = ((int)names.size() + c - 1) / c, bad = 0;
    Image sheet(c * cw, rows * (ch + lh) + 24, 0x15161a);
    sheet.text(6, 5, std::to_string(names.size()) + " shown, view " + view + ", each framed to fit (its height under it)", 2);
    for (size_t i = 0; i < names.size(); i++) {
      Subject s = subject(names[i]);
      std::string n;
      int x = (int)(i % c) * cw, y = 24 + (int)(i / c) * (ch + lh);
      sheet.blit(render(s, view_yaw(view), cw, ch, &n), x, y);
      std::string label = s.label.size() > 24 ? s.label.substr(0, 23) + "~" : s.label;
      sheet.text(x + 4, y + ch + 3, label, 1, 0xe8e8e8);
      sheet.text(x + 4, y + ch + 15, n, 1, n.rfind("ERROR", 0) ? 0x9aa0a8 : 0xff7070);
      if (!n.rfind("ERROR", 0)) bad++, printf("ERROR %s: %s\n", names[i].c_str(), n.c_str());
    }
    return save(sheet, out_path(out, "sheet_" + std::string(args.size() > 1 ? args[1] : "x"))) && !bad ? 0 : 1;
  }
  return 2;
}

// --judge check: each kind of picture into the scratch library, read back from the file, and not blank (RESULT line).
static int check() {
  std::string dir = Lib::ROOT + "/judge_check/", room = read_json(Lib::PROMPTS)["current"].value("room", "");
  struct Case { std::vector<std::string> args; const char* file; } cases[] = {
      {{"model", "wolf"}, "model.png"},              // a creature on a .glb
      {{"model", "tallerman"}, "blocky.png"},        // a creature on the built-in blocky_human
      {{"model", "ore"}, "streamer.png"},            // a streamer preset
      {{"room", room}, "room.png"},
      {{"side", dir + "model.png", "wolf"}, "side.png"},
      {{"sheet", "@creatures"}, "sheet.png"}};
  int fails = 0;
  for (auto& c : cases) {
    std::string path = dir + c.file;
    std::error_code ec;
    fs::remove(path, ec);
    int code = run(c.args, path, "front", 8), w = 0, h = 0, n = 0;
    uint8_t* px = stbi_load(path.c_str(), &w, &h, &n, 4);
    std::set<uint32_t> colours;
    for (int i = 0; px && i < w * h && colours.size() < 64; i++) colours.insert(((uint32_t*)px)[i]);
    stbi_image_free(px);
    bool ok = code == 0 && w > 100 && h > 100 && colours.size() >= 16; // drawn: errors, an empty stand and a flat picture fail
    fails += !ok;
    printf("%s judge %s %s: exit %d, %d x %d, %zu+ colours\n", ok ? "ok  " : "FAIL", c.args[0].c_str(), c.args.back().c_str(), code, w, h, colours.size());
  }
  printf("RESULT %s\n", fails ? "FAIL" : "PASS");
  return fails ? 1 : 0;
}

int judge(int argc, char** argv) {
  const char* lib = getenv("STREAM_LIBRARY");
  const char* audio = getenv("SDL_AUDIO_DRIVER");
  if (!lib || !*lib || !audio || strcmp(audio, "dummy")) {
    fprintf(stderr, "ore_room --judge runs only from OreEngine.exe --judge (a scratch library, the silent audio driver)\n");
    return 2;
  }
  Lib::set_root(lib);
  log_init("judge", false);
  setvbuf(stdout, nullptr, _IONBF, 0);
  std::vector<std::string> args;
  std::string out, view = "front";
  bool preview_flags = false;
  int cols = 8;
  for (int i = 2; i < argc; i++) {
    if (!strcmp(argv[i], "--out") && i + 1 < argc) out = argv[++i];
    else if (!strcmp(argv[i], "--view") && i + 1 < argc) preview_flags = true, view = argv[++i];
    else if (!strcmp(argv[i], "--cols") && i + 1 < argc) preview_flags = true, cols = std::max(1, atoi(argv[++i]));
    else if (!strcmp(argv[i], "--clip") && i + 1 < argc) preview_flags = true, g_clip = argv[++i];
    else if (!strcmp(argv[i], "--at") && i + 1 < argc) preview_flags = true, g_clip_at = (float)atof(argv[++i]);
    else args.push_back(argv[i]);
  }
  auto usage = [] {
    fprintf(stderr, "usage: OreEngine --judge model <name> | side <reference.png> <name> | sheet <name|@group>... | room <prompt|record.json>\n"
                    "       | game <prompt> | check   [--out file.png] [--view front|3q|side|back] [--cols n] [--clip name] [--at s]\n"
                    "       OreEngine --judge room-registered <record.json> --out file.png   (engine/judging/JUDGING_SHOT.md)\n");
    return 2;
  };
  std::string cmd = args.empty() ? "" : args[0];
  bool known = cmd == "check" || (cmd == "model" || cmd == "room" || cmd == "sheet") && args.size() >= 2 || cmd == "side" && args.size() >= 3;
  if (cmd == "room-registered") known = args.size() == 2 && !out.empty() && !preview_flags;
  if (!known) return usage();
  if (!worker_gl("judge")) return 2;
  ps1_init();
  try {
    return cmd == "check" ? check() : run(args, out, view, cols);
  } catch (const std::exception& e) { // a bad record says what went wrong instead of aborting (0xC0000409)
    printf("ERROR %s: %s\n", args.size() > 1 ? args[1].c_str() : cmd.c_str(), e.what());
    return 1;
  }
}
