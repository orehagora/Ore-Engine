// Room worker: the current room record with the current streamer sitting in it, as the stream's webcam shows them
// (stream.gd: the room viewport, its camera, and _puppet), and everything of the stream that belongs to the streamer:
// live chat, the talk and voice, the reactions to game events, the room's sounds. Its two prompt boxes (streamer,
// room) build here: stream.gd apply() and _show() for those areas. The shell only draws the texts this writes.
#include "level_edit.h"
#include "log.h"
#include "stream.h"
#include "worker.h"
#include <algorithm>
#include <cstdio>
#include <thread>
#include <glm/gtc/matrix_transform.hpp>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_scancode.h>
using nlohmann::json;

constexpr int kWidth0 = 360, kHeight0 = 246; // stream.gd's webcam SubViewport (its 362 x 247 container / stretch_shrink 3)
static const int kScale = [] { const char* s = getenv("ORE_ROOM_SCALE"); return s ? std::clamp(atoi(s), 1, 13) : 0; }();
static const int kWidth = kScale ? 120 * kScale : kWidth0, kHeight = kScale ? 82 * kScale : kHeight0;

static World g_room;
static Actor g_actor;
static json g_rec, g_streamer; // the records on screen
static View g_view;
static float g_clock;
static Sfx g_sfx;
static Stream g_stream;

// The shot stays anchored to the room, even when manual movement leaves the pacing lane.
static glm::vec2 room_move(const ShmInput& in, const ShmHeader& h) {
  if (h.typing || !h.focused) return {};
  glm::vec2 move(in.keys[SDL_SCANCODE_D] - in.keys[SDL_SCANCODE_A],
                 in.keys[SDL_SCANCODE_S] - in.keys[SDL_SCANCODE_W]);
  return glm::length(move) > 1.f ? glm::normalize(move) : move;
}

struct Chilling {
  glm::vec3 centre{0};
  std::vector<Bounds> obstacles;
  std::vector<size_t> foreground_seats;
  float rear = 0, left = 0, right = 0;
  float x = 0, z = 0, direction = 1, yaw = 0, rest = 0, gesture = 0, idle = 5;
  bool paused = false, spontaneous = false, restart = false;
  std::string action;

  bool clear(float px, float pz) const {
    if (px < left || px > right || pz < rear) return false;
    for (const auto& b : obstacles) {
      if (b.high.y <= centre.y + .06f || b.low.y >= centre.y + 1.85f) continue;
      if (px < b.low.x - .30f || px > b.high.x + .30f) continue;
      if (pz >= b.low.z - .29f && pz <= b.high.z + .29f) return false;
    }
    return true;
  }

  void place(const World& room, glm::vec3 seat) {
    *this = Chilling{};
    centre = seat + glm::vec3(0, 0, -1.9f);
    for (size_t index = 0; index < room.items.size(); ++index) {
      const auto& item = room.items[index];
      const auto& box = item.model->placed_bounds;
      if (!box.valid) continue;
      Bounds b;
      for (float i : {box.low.x, box.high.x})
        for (float j : {box.low.y, box.high.y})
          for (float k : {box.low.z, box.high.z})
            b.include(glm::vec3(item.at * glm::vec4(i, j, k, 1)));
      // Omit the desk seat from this camera only. Leave the saved room and
      // its collision intact so the normal webcam and editor still show it.
      if (item.visible && b.low.x <= seat.x && b.high.x >= seat.x &&
          b.low.z < seat.z + .15f && b.high.z > seat.z - .55f &&
          b.high.y > seat.y + .7f && b.high.y < seat.y + 2.2f &&
          (item.glb.find("chair") != std::string::npos || item.glb.find("seat") != std::string::npos))
        foreground_seats.push_back(index);
      obstacles.push_back(b);
    }
    // Reject points beyond walls even if the strip on their far side is empty.
    rear = seat.z - 3.f, left = seat.x - 2.3f, right = seat.x + 2.3f;
    for (const auto& s : room.solids) {
      if (s.size.y > 1.9f && s.size.x > 1.5f && s.centre.z < seat.z)
        rear = std::max(rear, s.centre.z + s.size.z * .5f + .34f);
      if (s.size.y > 1.9f && s.size.z > 1.5f) {
        if (s.centre.x < seat.x) left = std::max(left, s.centre.x + s.size.x * .5f + .34f);
        else right = std::min(right, s.centre.x - s.size.x * .5f - .34f);
      }
      const auto half = glm::abs(glm::mat3(glm::rotate(glm::mat4(1), s.yaw, {0,1,0}))[0]) * s.size.x * .5f
                      + glm::abs(glm::mat3(glm::rotate(glm::mat4(1), s.yaw, {0,1,0}))[2]) * s.size.z * .5f
                      + glm::vec3(0, s.size.y * .5f, 0);
      obstacles.push_back({s.centre - half, s.centre + half, true});
    }
    float best = -100;
    for (int row = 0; row <= 16; ++row) {
      float z = seat.z - 1.3f - row * .1f;
      if (z < rear) break;
      int start = -23;
      for (int col = -23; col <= 24; ++col) {
        float px = seat.x + col * .1f;
        if (col != 24 && clear(px, z)) continue;
        if (col > start) {
          float middle = (start + col - 1) * .05f;
          float radius = std::min(1.18f, (col - start - 1) * .05f);
          float score = radius - .12f * fabsf(middle) - .03f * abs(row - 4);
          if (score > best) {
            best = score;
            centre = {seat.x + middle, seat.y, z};
          }
        }
        start = col + 1;
      }
    }
  }

  // Stay within the fixed camera frustum as well as the furniture and walls.
  bool open(float dx, float dz) const {
    return dz >= -.9f && dz <= .93f && fabsf(dx) <= 1.65f - .65f * dz &&
           clear(centre.x + dx, centre.z + dz);
  }

  void play(const std::string& name, bool random = false) {
    gesture = actor_clip_seconds(name);
    if (gesture <= 0) return;
    action = name;
    spontaneous = random;
    restart = true;
    idle = 6.f + 6.f * float(g_stream.rng.global_randf());
  }

  void step(Actor& actor, float dt, glm::vec2 move) {
    dt = std::min(dt, .05f);
    gesture = std::max(0.f, gesture - dt);
    rest = std::max(0.f, rest - dt);
    const bool manual = glm::length(move) > 0;
    if (manual) {
      paused = true;
      rest = gesture = 0;
      idle = 5;
    }
    if (!manual && !gesture && (paused || rest > 0) && (idle -= dt) <= 0) {
      static const char* choices[] = {"looking_around", "neck_stretching", "agreeing", "happy_idle",
                                      "standing_idle_02", "acknowledging", "arm_stretching"};
      size_t pick = g_stream.rng.next() % std::size(choices);
      if (action == choices[pick]) pick = (pick + 1) % std::size(choices);
      play(choices[pick], true);
    }
    if (!paused && !gesture && !rest) move.x = direction;
    const float old_x = x, old_z = z;
    if (open(x + move.x * dt * 1.15f, z)) x += move.x * dt * 1.15f;
    if (open(x, z + move.y * dt * 1.15f)) z += move.y * dt * 1.15f;
    const bool walking = old_x != x || old_z != z;
    if (!paused && !walking && !gesture && !rest) {
      direction *= -1;
      rest = 1.25f;
    }
    const float target = walking ? atan2f(x - old_x, z - old_z) : 0.f;
    yaw += std::clamp(remainderf(target - yaw, 6.2831853f), -9.f * dt, 9.f * dt);
    actor.ik.clear();
    actor.looking = false;
    actor.play(gesture ? action : walking ? "walk" : "idle");
    if (restart && gesture) actor.time = 0;
    restart = false;
    actor.at = glm::rotate(glm::translate(glm::mat4(1), centre + glm::vec3(x,0,z)), yaw, {0,1,0});
  }
};
static Chilling chill;
static std::string g_prompt_label;
static bool g_mouse_look; // the game worker captured the mouse (stream.gd mouse_look: the label under the TV says so)
static bool g_box, g_box_open; // the game is a block sandbox, its bag screen open (what the label says while the human plays)
// what show() built off the render thread, waiting for commit()
static World g_next_room;
static Actor g_next_actor;
static json g_next_rec, g_next_streamer;
static bool g_staged_room, g_staged_streamer;
static Actor g_preview_actor, g_next_preview_actor;
static Json g_preview_request;
static bool g_preview_on, g_staged_preview;
static std::string g_preview_reply, g_staged_preview_reply, g_current_reply;
static EdView g_ed; // stage 5c: the level editor's view of this room (the shell owns the record being edited)
constexpr int kEdW = 640, kEdH = 360;
static std::string g_pose; // ORE_POSE="<typing|glance|cheer|rage> <seconds>": a judging shot holds one motion at that time
static float g_pose_t;

static void seat(Actor& actor, float lean) { // a short actor sits on a cushion (sidecar seat_lift)
  json seat = g_rec.is_object() ? g_rec.value("seat", json{0, 0, 0}) : json{0, 0, 0};
  float lift = actor.info.is_object() ? actor.info.value("seat_lift", 0.0f) : 0.0f;
  actor.at = glm::rotate(glm::translate(glm::mat4(1), v3(seat) + glm::vec3(0, lift, 0)), lean, {1, 0, 0});
}

static void build_streamer(Actor& actor, const json& rec) {
  actor = Actor{};
  if (!actor.setup(rec["actor"], rec.value("tints", json::object()), rec.value("swap", json::object()))) return;
  actor.play("sit", 0.0f);
  actor.talk_mouth = rec.value("talk_mouth", true);
  actor.tween = rec.value("pose_tween", true) ? (float)json_get(Lib::read("res://library/tune.json", Json::object()), "pose_tween", 0.3).get<double>() : 0.0f;
  for (const char* hand : {"hand_L", "hand_R"}) // nothing held while at the keyboard and mouse
    if (actor.parts.count(hand))
      for (auto& n : actor.model.nodes)
        if (&n - &actor.model.nodes[0] > actor.parts[hand] && n.parent == actor.parts[hand]) n.visible = false;
}

// stream.gd _show for the room and the streamer, step 1 (off the render thread): built into the staging copies.
static std::string show(const std::string& area, const Json& r) {
  json rec = json::parse(r.dump());
  if (area == "room") {
    g_next_rec = rec;
    g_next_room = world_build(rec);
    g_staged_room = true;
  } else if (area == "streamer_preview") {
    build_streamer(g_next_preview_actor, rec["record"]);
    g_staged_preview_reply = rec["reply"];
    g_staged_preview = true;
    return "";
  } else {
    g_next_streamer = rec;
    build_streamer(g_next_actor, rec);
    g_staged_streamer = true;
  }
  log_line("%s: '%s'", area.c_str(), rec.value("prompt", "").c_str());
  return "";
}

static Actor g_puff_actor;
static json g_puff_streamer;
static Mesh g_puff_mesh;
static GLuint g_puff_tex;

static void swap_streamer(Actor& next, const json& rec) {
    glm::quat look = g_actor.look;
    g_actor = std::move(next), g_streamer = rec;
    g_actor.look = look;
    Json tags = json_get(Lib::read(replace_all(g_streamer["actor"].get<std::string>(), ".glb", ".json"), Json::object()), "tags", Json::array());
    Json s = Json::parse(g_streamer.dump());
    g_sfx.set_voice(json_get(s, "persona", Lib::persona_for(tags)), json_get(s, "voice", Lib::voice_for(tags)));
    g_stream._gap = json_get(json_get(Lib::read(Lib::PERSONAS, Json::object()), g_sfx.persona, Json::object()), "gap", g_stream._gap);
    g_prompt_label = "Streamer prompt: " + Lib::censor(g_streamer.value("prompt", ""));
    seat(g_actor, g_stream.lean);
}

static Mesh puff_mesh() {
  std::vector<glm::vec3> t;
  glm::vec3 p[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
  for (int x : {0, 1})
    for (int y : {2, 3})
      for (int z : {4, 5}) t.insert(t.end(), {p[x], p[y], p[z]});
  for (int level = 0; level < 2; level++) {
    std::vector<glm::vec3> s;
    for (size_t i = 0; i < t.size(); i += 3) {
      glm::vec3 a = t[i], b = t[i + 1], d = t[i + 2], ab = glm::normalize(a + b), bd = glm::normalize(b + d), da = glm::normalize(d + a);
      s.insert(s.end(), {a, ab, da, ab, b, bd, da, bd, d, ab, bd, da});
    }
    t = s;
  }
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  for (size_t i = 0; i < t.size(); i += 3) {
    glm::vec3 n = glm::normalize(glm::cross(t[i + 1] - t[i], t[i + 2] - t[i]));
    bool flip = glm::dot(n, t[i] + t[i + 1] + t[i + 2]) < 0;
    for (int k : {0, 1, 2}) {
      Vertex w;
      w.pos = t[i + (flip ? 2 - k : k)], w.nrm = flip ? -n : n, w.uv = glm::vec2(0);
      idx.push_back((uint32_t)v.size()), v.push_back(w);
    }
  }
  return mesh_create(v, idx);
}

static float g_puff_body;
static glm::vec3 g_puff_centre, g_puff_fwd;

static void puff_place() {
  glm::vec3 seat_at = glm::vec3(g_actor.at[3]), head = g_actor.joint("head");
  g_puff_body = std::max(0.35f, glm::distance(seat_at, head));
  g_puff_centre = glm::mix(seat_at, head, 0.78f);
  glm::vec3 cam = g_rec.contains("cam") ? v3(g_rec["cam"]["p"]) : g_puff_centre;
  g_puff_fwd = glm::distance(cam, g_puff_centre) > 0.01f ? glm::normalize(cam - g_puff_centre) : glm::vec3(0, 0, 1);
  g_puff_centre += g_puff_fwd * g_puff_body * 0.22f;
}

static void draw_puff() {
  float t = (float)(g_stream.puff / Stream::PUFF_LIFE), peak = (float)(Stream::PUFF_PEAK / Stream::PUFF_LIFE);
  float body = g_puff_body;
  glm::vec3 centre = g_puff_centre, fwd = g_puff_fwd;
  float grow = t < peak ? 1 - (1 - t / peak) * (1 - t / peak) : 1;
  float fade = t < 0.45f ? 1 : std::max(0.0f, 1 - (t - 0.45f) / 0.55f);
  GodotRng rng(7);
  Material m;
  m.tex = g_puff_tex, m.self_lit = 0.7f;
  for (int i = 0; i < 14; i++) {
    float a = rng.randf() * 6.2832f, y = rng.randf() * 1.4f - 0.6f, d = 0.2f + 0.35f * rng.randf(), s = 0.6f + 0.4f * rng.randf(), g = 0.9f + 0.1f * rng.randf();
    glm::vec3 dir = glm::vec3(cosf(a), y, sinf(a));
    dir = glm::normalize(dir - fwd * glm::dot(dir, fwd) * 0.85f);
    float out = body * (0.08f + d * (0.4f + 0.6f * t));
    float r = body * 0.27f * s * grow * fade * fade * (1 + 0.15f * t);
    if (r <= 0.001f) continue;
    m.tint = glm::vec3(g, g, g * 1.02f);
    ps1_draw(g_puff_mesh, m, glm::scale(glm::translate(glm::mat4(1), centre + dir * out), glm::vec3(r)));
  }
}

// Step 2, on the render thread: the staged record goes on screen.
static void commit() {
  if (g_staged_room) {
    world_free(g_room);
    g_room = g_next_room, g_rec = g_next_rec, g_next_room = World{};
    chill.place(g_room, v3(g_rec.value("seat", json{0,0,0})));
    g_view = g_room.env;
    g_view.proj = glm::perspective(glm::radians(g_rec["cam"]["fov"].get<float>()), (float)kWidth / kHeight, 0.05f, 4000.0f);
    g_view.w = kWidth, g_view.h = kHeight;
    g_stream._room_rec = Json::parse(g_rec.dump());
  }
  if (g_staged_streamer) {
    bool changed = !g_actor.model.nodes.empty() && g_next_streamer != g_streamer;
    g_stream.puff_start(changed);
    if (changed) g_puff_actor = std::move(g_next_actor), g_puff_streamer = g_next_streamer, puff_place();
    else swap_streamer(g_next_actor, g_next_streamer);
  }
  if (g_staged_preview) {
    if (g_preview_on && g_staged_preview_reply == g_preview_reply) {
      g_preview_actor = std::move(g_next_preview_actor);
      json reply = {{"ready", !g_preview_actor.model.nodes.empty()}, {"colours", g_preview_actor.visible_part_colours()}};
      if (write_atomic(ore_path("run/" + g_preview_reply), reply.dump())) worker_post("preview_ready", g_preview_reply);
    }
    g_next_preview_actor = Actor{};
    g_staged_preview = false;
  }
  if (g_staged_room || g_staged_streamer) seat(g_actor, g_stream.lean);
  g_staged_room = g_staged_streamer = false;
}

// A prompt went in (stream.gd apply, not quiet): its sound, and while the auto-player plays a word from the streamer.
static void applied(const std::string& area, const std::string& status) {
  g_sfx.play(status == "exact" || status == "composed" ? "prompt_accepted" : "prompt_queued");
  if (g_stream.ai) g_sfx.say(status == "queued" ? "queued" : "new_" + area);
}

static void set_ai(bool on, bool quiet) { // the game worker's game.set_ai, as the stream hears of it
  if (on == g_stream.ai) return;
  g_stream.ai = on;
  if (quiet) return; // a restarted worker catching up
  g_sfx.play(on ? "takeover_off" : "takeover_on");
  if (on && !g_stream.game_only) g_sfx.say("handback");
  else g_sfx.hush();
}

// Godot key codes (the shell sends them): the ones stream.gd _input looks at.
constexpr int64_t KEY_KP_SUBTRACT = 4194435, KEY_KP_ADD = 4194437, KEY_PLUS = 43, KEY_EQUAL = 61;

// The level editor (stage 5c): the shell sends the edited record and the selection, this draws the edit view and
// answers clicks with what was hit.
static void ed_cam() { // where the camera is, and where a new thing would go: what the view's centre hits, else the floor
  glm::vec3 f = g_ed.forward(), drop = g_ed.cam + f * 2.0f;
  float t = 0;
  if (g_ed.pick(g_rec, g_ed.cam, f, &t) >= 0 && t < 8) drop = g_ed.cam + f * t;
  else if (f.y < -0.05f && -g_ed.cam.y / f.y < 8) drop = g_ed.cam + f * (-g_ed.cam.y / f.y);
  else drop.y = 0;
  char t2[200];
  snprintf(t2, sizeof t2, "%.3f %.3f %.3f %.4f %.4f %.3f %.3f %.3f", g_ed.cam.x, g_ed.cam.y, g_ed.cam.z, g_ed.yaw, g_ed.pitch, drop.x, drop.y, drop.z);
  worker_post("ed_cam", t2);
}

static bool ed_event(const std::string& name, const std::string& what) {
  if (name == "ed_on") {
    g_ed.on = true, g_ed.sel = -1;
    if (g_rec.is_object() && g_rec.contains("cam")) g_ed.look_at(v3(g_rec["cam"]["p"]), v3(g_rec["cam"]["look"])), g_ed.fov = g_rec["cam"].value("fov", 50.0f);
    worker_resize(kEdW, kEdH);
    write_atomic(what, json{{"mode", "room"}, {"rec", g_rec}}.dump());
    worker_post("ed_ready", what);
    ed_cam();
  } else if (name == "ed_off") {
    g_ed.on = false;
    worker_resize(kWidth, kHeight);
  } else if (name == "ed_rec") { // the edited record, on screen at once (models are cached; a new one loads here)
    json rec = read_json(what);
    if (!rec.is_object()) return log_line("level editor: cannot read %s", what.c_str()), true;
    g_next_rec = rec, g_next_room = world_build(rec), g_staged_room = true;
    commit();
    g_ed.version++;
  } else if (name == "ed_sel") g_ed.sel = atoi(what.c_str()), g_ed.version++;
  else if (name == "ed_frame") g_ed.frame(g_rec, atoi(what.c_str())), ed_cam();
  else if (name == "ed_camset") {
    sscanf(what.c_str(), "%f %f %f %f %f", &g_ed.cam.x, &g_ed.cam.y, &g_ed.cam.z, &g_ed.yaw, &g_ed.pitch);
    g_ed.version++, ed_cam();
  } else if (name == "ed_click") {
    float x = 0, y = 0;
    sscanf(what.c_str(), "%f %f", &x, &y);
    if (!g_ed.grab(g_rec, x, y, kEdW, kEdH)) worker_post("ed_pick", std::to_string(g_ed.pick(g_rec, g_ed.cam, g_ed.ray(x, y, kEdW, kEdH))));
  } else return false;
  return true;
}

static void event(const std::string& name, const std::string& what) {
  if (name == "chilling") {
    g_stream.chilling = what == "1";
    if (g_stream.chilling) {
      g_stream.set_game_only(false);
      chill.paused = false;
      chill.gesture = 0;
    }
    return;
  }
  if (name == "chill_action" && g_stream.chilling) {
    if (what == "pace" || what == "stop") {
      chill.paused = what == "stop" || !chill.paused;
      chill.gesture = chill.rest = 0;
      chill.idle = 5;
    } else chill.play(what);
    return;
  }
  if (name.rfind("ed_", 0) == 0 && ed_event(name, what)) return;
  if (name == "stream_current") {
    g_current_reply = what;
    return;
  }
  if (name == "stream_preview") {
    Json request = json_parse(read_text(ore_path("run/" + what)));
    if (request.is_object() && json_get(request, "record").is_object() && json_get(request, "reply").is_string()) {
      g_preview_request = std::move(request);
      g_preview_reply = g_preview_request["reply"];
      g_preview_on = true;
    }
    return;
  }
  if (name == "preview_close") {
    g_preview_on = false;
    g_preview_request = Json();
    g_preview_actor = Actor{};
    g_preview_reply.clear();
    return;
  }
  if (name == "key") { // stream.gd _input: numpad - (the game alone), numpad + (the game worker's), else a key press
    int64_t code = 0;
    int typing = 0;
    sscanf(what.c_str(), "%lld %d", &code, &typing);
    if (code == KEY_KP_SUBTRACT) {
      g_stream.set_game_only(!g_stream.game_only);
      worker_post("game_only", g_stream.game_only ? "1" : "0"); // the game worker hands control over or back
    } else if (code == KEY_KP_ADD || ((code == KEY_PLUS || code == KEY_EQUAL) && !typing)) {
    } else if (!g_stream.ai) g_stream._press(code);
  } else if (name == "ai") set_ai(what[0] == '1', what.find("sync") != std::string::npos);
  else if (name == "motion" && !g_stream.ai) {
    float dx = 0, dy = 0;
    sscanf(what.c_str(), "%f %f", &dx, &dy);
    g_stream.motion(dx, dy);
  } else if (name == "click" && !g_stream.ai) g_stream.click();
  else if (name == "want" && g_stream.ai && what != "0 0 0") g_stream._press(g_stream.rng.next() % 21); // the auto-player's inputs become key presses
  else if (name == "mouse") g_mouse_look = what[0] == '1', g_box = what.find(" box") != std::string::npos, g_box_open = what.find(" open") != std::string::npos;
  else if (name == "volume") g_sfx.set_master((float)atof(what.c_str())); // the game's pause menu: the Master bus
  else if (name == "chat_in") {
    g_stream.chat_in("you", what);
    if (!g_stream.ai && !worker_busy()) worker_boxes().ask_chat(what);
  }
  else if (name == "live_chat") g_stream.live_chat = what[0] == '1'; // the shell's Twitch chat connection
  else if (name == "viewer_chat" || name == "viewer_rgb") {
    const size_t prefix = name == "viewer_rgb" ? 6 : 0; // optional RRGGBB before the viewer name
    const auto tab = what.find('\t', prefix);
    if (tab != std::string::npos)
      g_stream.chat_in(what.substr(prefix, tab - prefix), what.substr(tab + 1), true, what.substr(0, prefix));
  }
  else if (name == "voice_load") std::thread([path = what] { g_sfx.preload_file(path); }).detach();
  else if (name == "say") g_sfx.say_file(what);
  else if (name == "happened") g_stream._on_game(what.substr(0, what.find('\t')), what.find('\t') == std::string::npos ? "" : what.substr(what.find('\t') + 1));
  else if (name == "prompt") { // the game's box took a prompt: the streamer may say so
    std::string status = what.substr(what.find(' ') + 1);
    if (g_stream.ai) g_sfx.say(status == "queued" ? "queued" : "new_game");
  }
}

static void pause_game() { worker_post("pause", ""); } // the watchdog stops the game, which is the game worker's

static void init() {
  ps1_init();
  g_sfx.setup();
  g_sfx.rng = &g_stream.rng;
  g_stream.sfx = &g_sfx, g_stream.streamer = &g_actor;
  const uint8_t white[4] = {255, 255, 255, 255};
  g_puff_tex = texture_create(white, 1, 1), g_puff_mesh = puff_mesh();
  g_stream.rng = GodotRng(SDL_GetPerformanceCounter()); // randomize()
  g_stream.ai = !worker_boxes().live; // stream.gd start_control: the human in a real play, the auto-player in tests and shots
  Json cur = json_get(Lib::read(Lib::PROMPTS, Json::object()), "current", Json::object());
  for (const char* area : {"room", "streamer"}) worker_boxes().apply(area, json_get(cur, area, "").get<std::string>(), true); // stream.gd _ready
  if (const char* p = getenv("ORE_POSE"); p && *p) {
    char m[32] = "";
    sscanf(p, "%31s %f", m, &g_pose_t);
    g_pose = m;
  }
  if (const char* frozen = getenv("ORE_CHAT_FREEZE"); frozen && *frozen) { // a judging shot: chat stopped on fixed rows
    g_stream.chat_paused = true;
    for (auto& r : json_parse(read_text(frozen))) g_stream._chat_lines.push_back({-100 - (int)g_stream._chat_lines.size(), r["who"], r["colour"], r["text"]});
  }
}

// engine/tools/stage3b_motions.py: one of the streamer's motions played from its start in fixed 1/60 s steps from a
// fixed random seed (godot_motion.gd plays the Godot stream the same way), then held still for the picture.
static void pose() {
  Stream& s = g_stream;
  s._react = "", s._rage = 0, s._key_at = s._key_to = s._mouse_at = glm::vec3(0), s._key_dip = s._click_dip = s._chat_glance = 0;
  s._story = Json::object(), s.chat_paused = true, s.rng = GodotRng(7);
  g_actor.time = 0, g_actor.blend = 0, g_actor.look = glm::quat(1, 0, 0, 0);
  s.ai = true; // typing too: the hands follow the key presses either way, and the human's head follows a pointer a shot does not have
  if (g_pose == "glance") s._chat_glance = 3.0; // as when a message is read out
  if (g_pose == "cheer") s._on_game("win", "");
  if (g_pose == "rage") s._on_game("died", "");
  if (Stream::POSES.contains(g_pose)) s._on_game("pose:" + g_pose, "");
  const int64_t keys[] = {87, 65, 83, 68, 32, 69};
  for (int f = 0; f < (int)lroundf(g_pose_t * 60); f++) {
    if (g_pose == "typing" && f % 6 == 0) s._press(keys[f / 6 % 6]);
    s._puppet(1.0 / 60);
    seat(g_actor, s.lean);
    g_actor.update(1.0f / 60);
  }
  s._mouse_at = glm::vec3(0); // the auto-player's mouse drift follows the wall clock: left out on both sides
  s._puppet(0);
  seat(g_actor, s.lean);
  g_actor.update(0);
}

static void copy_to(char* out, size_t n, const std::string& s) {
  size_t k = std::min(s.size(), n - 1);
  while (k > 0 && k < s.size() && (s[k] & 0xC0) == 0x80) k--;
  memcpy(out, s.data(), k), out[k] = 0;
}

static void frame(float dt, const ShmInput& in) {
  g_clock += dt;
  if (!g_current_reply.empty() && !worker_busy()) {
    json current = {{"record", g_streamer}, {"key", worker_boxes().wanted["streamer"]}};
    write_atomic(ore_path("run/" + g_current_reply), current.dump());
    worker_post("current_ready", g_current_reply);
    g_current_reply.clear();
  }
  if (g_preview_on && g_preview_request.is_object() && worker_show(g_preview_request, "streamer_preview"))
    g_preview_request = Json();
  ShmHeader& h = worker_shm();
  h.free = h.prompts[0].progress < 0 && h.prompts[1].progress < 0; // no prompt building (the rings as last written)
  g_stream.ticks_ms = g_clock * 1000.0;
  g_stream.mouse = {h.window_mouse[0], h.window_mouse[1]};
  if (g_stream.puff_step(std::min(dt, 1.0f / 30))) swap_streamer(g_puff_actor, g_puff_streamer);
  Actor& visible_actor = g_preview_on && !g_preview_actor.model.nodes.empty() ? g_preview_actor : g_actor;
  g_stream.streamer = &visible_actor;
  if (g_pose == "") {
    g_stream.tick(dt); // _puppet, the sounds, the chat timer
    if (!worker_busy())
      if (std::string reply = worker_boxes().take_chat_reply(); !reply.empty()) g_stream._chat_line(reply, "Codex");
    if (g_stream.chilling && !g_ed.on) chill.step(visible_actor, dt, room_move(in, h));
    else seat(visible_actor, g_stream.lean);
    visible_actor.update(dt);
  } else if (g_pose_t >= 0 && !g_actor.model.nodes.empty()) pose(), g_pose_t = -1;
  ShmScreen& sc = h.screen;
  sc.chat_rows = (uint32_t)g_stream._chat_lines.size();
  for (size_t i = 0; i < g_stream._chat_lines.size(); i++) {
    auto& l = g_stream._chat_lines[i];
    copy_to(sc.chat[i].who, sizeof sc.chat[i].who, l.who), copy_to(sc.chat[i].colour, sizeof sc.chat[i].colour, l.colour);
    copy_to(sc.chat[i].text, sizeof sc.chat[i].text, l.text);
    sc.chat[i].reading = l.id == g_stream._reading;
  }
  copy_to(sc.caption, sizeof sc.caption, g_stream.caption);
  copy_to(sc.mode, sizeof sc.mode, g_stream.ai ? "AUTO-PLAYER  (+ to take over)"
                                   : g_mouse_look ? (g_box ? "Mouse look on: hold left mine, right place, wheel or 1-9 pick, E bag; + gives the mouse back" : "Mouse look on: press + to get the mouse back")
                                   : g_box_open ? "YOU ARE PLAYING  (bag open: click to make or pick, E closes)" : "YOU ARE PLAYING  (WASD, space, Enter; + hands back)");
  if (g_stream.chilling) {
    std::string mode = chill.paused ? "Manual" : "Auto pace";
    if (chill.gesture) mode += (chill.spontaneous ? "  /  Idle  /  " : "  /  ") + chill.action;
    std::replace(mode.begin(), mode.end(), '_', ' ');
    copy_to(sc.mode, sizeof sc.mode, mode);
  }
  copy_to(sc.prompt_label, sizeof sc.prompt_label, g_prompt_label);
  sc.game_only = g_stream.game_only;

  if (g_rec.is_null() || visible_actor.model.nodes.empty()) {
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    return;
  }
  if (!g_stream.chilling || g_ed.on) seat(g_actor, g_stream.lean);
  FrameTime draw(FP_DRAW);
  if (g_ed.on) { // the level editor's view: the free camera, the markers and the selection over everything
    static float cam_t;
    if (g_ed.fly(dt, in, kEdW, kEdH) && (cam_t += dt) > 0.1f) cam_t = 0, ed_cam();
    if (std::string m = g_ed.drag(g_rec, in, kEdW, kEdH); !m.empty()) worker_post("ed_drag", m); // the drag handle: the shell changes the record
    View v = g_view;
    v.view = g_ed.view(), v.proj = g_ed.proj(kEdW, kEdH), v.w = kEdW, v.h = kEdH;
    ps1_begin(v);
    world_draw(g_room);
    g_actor.draw();
    ps1_end();
    g_ed.draw(g_rec);
    return;
  }
  glm::vec3 p = v3(g_rec["cam"]["p"]) + g_stream.cam_shift; // _room_shake moves the camera, not where it looks
  g_view.view = glm::lookAt(p, v3(g_rec["cam"]["look"]) + g_stream.cam_shift, {0, 1, 0});
  View shot = g_view;
  if (g_stream.chilling) {
    shot.view = glm::lookAt(chill.centre + glm::vec3(0,1.94f,2.55f), chill.centre + glm::vec3(0,.94f,.24f), {0,1,0});
    // Clip the foreground desk out of the fixed shot.
    shot.proj = glm::perspective(glm::radians(63.f), (float)kWidth / kHeight, 1.18f, 4000.f);
  }
  ps1_begin(shot);
  if (g_stream.chilling) for (size_t i : chill.foreground_seats) g_room.items[i].visible = false;
  world_draw(g_room);
  if (g_stream.chilling) for (size_t i : chill.foreground_seats) g_room.items[i].visible = true;
  visible_actor.draw();
  if (g_stream.puff >= 0 && &visible_actor == &g_actor) draw_puff();
  ps1_end();
}

static json save() {
  glm::quat q = g_actor.look;
  return {{"clip", g_actor.clip}, {"time", g_actor.time}, {"blend", g_actor.blend}, {"clock", g_clock}, {"look", {q.w, q.x, q.y, q.z}},
          {"room", g_rec}, {"streamer", g_streamer}, {"stream", json::parse(g_stream.save().dump())}};
}

static void load(const json& j) { // the motion carries on where the old build left it, with no cross-fade
  for (const char* area : {"room", "streamer"}) // what was on screen (also a closest match or a Worker answer, not only `current`)
    if (j.contains(area) && j[area].is_object() && j[area] != (area == std::string("room") ? g_rec : g_streamer)) show(area, Json::parse(j[area].dump()));
  commit();
  if (j.contains("stream")) g_stream.load(Json::parse(j["stream"].dump()));
  g_actor.clip = j.value("clip", g_actor.clip);
  g_actor.time = j.value("time", 0.0f), g_actor.blend = 0;
  g_clock = j.value("clock", 0.0f);
  if (j.contains("look")) g_actor.look = glm::quat(j["look"][0], j["look"][1], j["look"][2], j["look"][3]);
}

static void status(char* out, size_t n) {
  if (g_stream.chilling) {
    snprintf(out, n, "clip=%s x=%.3f z=%.3f manual=%d random=%d", g_actor.clip.c_str(), chill.x, chill.z,
             int(chill.paused), int(chill.gesture > 0 && chill.spontaneous));
    return;
  }
  snprintf(out, n, "clip=%s time=%.2f clock=%.2f chat=%d react=%s ai=%d look=%.3f,%.3f,%.3f,%.3f mouse_at=%.5f,%.5f ed=%d,%zu,%d", g_actor.clip.c_str(), g_actor.time, g_clock, g_stream._chat_count,
           g_stream._react.c_str(), (int)g_stream.ai, g_actor.look.x, g_actor.look.y, g_actor.look.z, g_actor.look.w, g_stream._mouse_at.x, g_stream._mouse_at.z,
           (int)g_ed.on, g_rec.is_object() && g_rec.contains("items") ? g_rec["items"].size() : 0, g_ed.sel);
}

int judge(int argc, char** argv); // judge.cpp: --judge, the judging shot

int main(int argc, char** argv) {
  if (argc > 1 && !strcmp(argv[1], "--judge")) return judge(argc, argv);
  return worker_main(argc, argv, {"room", kWidth, kHeight, init, frame, save, load, status, {"streamer", "room"}, show, commit, applied, event, pause_game});
}
