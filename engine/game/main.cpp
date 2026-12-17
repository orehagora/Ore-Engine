// Game worker: the game on the television (game/game.gd, ported in game.cpp) and the stream's part in it (stream.gd:
// numpad + and -, Escape, mouse capture, the block sandbox's buttons, what the streamer hears of the game).
// The stage 1 spinning cube shows only under the F1 debug overlay (the live-rebuild check's marker).
// ore_game.exe --sim ...: the same game and step function with no shell, picture or sound (see sim()).
#include "game.h"
#include "relay.h"
#include "progress.h"
#include "units/sound_feedback.h"
#include "vehicle.h"
#include "achievements.h"
#include "clock.h"
#include "hud.h"
#include "level_edit.h"
#include "grid_level.h"
#include "sandbox.h"
#include "combat.h"
#include "talk.h"
#include "speech_voice.h"
#include "boxes.h"
#include "tactical.h"
#include "platform_fight.h"
#include "pm_session.h"
#include "floodworks.h"
#include "ui_kit.h"
#include "pieces.h"
#include "orbit.h"
#include "sport.h"
#include "stance.h"
#include "extras_f.h"
#include "extras_h.h"
#include "extras_c.h"
#include "extras_i.h"
#include "extras_g.h"
#include "triggers.h"
#include "cursor.h"
#include "side.h"
#include "scroll.h"
#include "top_down.h"
#include "swim.h"
#include "map.h"
#include "seats.h"
#include "cams.h"
#include "versus.h"
#include "library.h"
#include "log.h"
#include "sfx.h"
#include "worker.h"
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_timer.h>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <glm/gtc/matrix_transform.hpp>
#include <set>
using nlohmann::json;
#include "doomer_audio.inc"

constexpr float kCubeColour[3] = {0.90f, 0.45f, 0.15f};
static constexpr int kWidth = game_resolution.w, kHeight = game_resolution.h;

static float g_angle, g_acc;
static Game g_game;
static Mesh g_cube;
static bool g_paused; // the frame-rate watchdog stopped the game for good (game.process_mode = DISABLED)
static float g_sync;
static Sfx g_sfx;
static Doomer::Audio g_doomer_audio;
static TipVoice npc_voice;
static GodotRng g_rng{0};
static bool g_mouse_look, g_start_capture, g_game_only, g_focused = true, g_typing;
static float g_walked; // metres walked in play (the self-test's "still walking")
static glm::vec2 g_pointer{-1}; // the mouse over the television, in the picture's pixels
// what show() built off the render thread, waiting for commit()
static Game::Level g_next;
static bool g_staged;
static const Json* g_keep; // a live rebuild's sandbox state, for the next show()

// Lib.calm: a walking sim never has enemies, even from an old record.
void calm(json& rec) {
  std::set<std::string> enemy;
  for (auto& e : read_json(res_path("res://assets/index.json")))
    if (e.value("kind", "") == "enemy") enemy.insert(e.value("path", ""));
  auto keep = [&](json& list) {
    json out = json::array();
    for (auto& p : list)
      if (!enemy.count(p.value("glb", ""))) out.push_back(p);
    list = out;
  };
  if (rec.contains("world"))
    for (auto& b : rec["world"]["biomes"]) keep(b["props"]);
  if (rec.contains("items")) keep(rec["items"]);
}

// stream.gd _show for the game, step 1 (off the render thread). A game type not ported yet leaves the previous game on
// screen.
static std::string show(const std::string&, const Json& r) {
  json rec = json::parse(r.dump());
  std::string genre = rec.value("genre", "Walking sim");
  if (genre != "Walking sim" && genre != "Block sandbox") return " (this game type is not ported to Ore Engine yet)";
  calm(rec);
  g_next = Game::prepare(rec, g_keep);
  hud_preload_menu(g_next.rec);
  for (const char* id : {"music", "ambience"}) g_sfx.preload(rec.value(id, ""));
  // One number to compare with engine/tools/godot_ref.gd's: every placed thing's x + 2 z.
  double check = 0;
  size_t things = 0;
  for (auto& [c, w] : g_next.gen.chunks)
    for (auto& p : w.items) check += p.at[3].x + 2.0 * p.at[3].z, things++;
  log_line("level '%s': %zu chunks, %zu things, check %.3f", rec.value("title", "").c_str(), g_next.gen.chunks.size(), things, check);
  g_staged = true;
  return "";
}

// Step 2, on the render thread: the staged game goes on screen with its music (stream.gd _show, game.load_record).
static void ed_after_commit();
static void mouse(bool on);
static void set_ai(bool on);
static void watch_reset();
static std::string g_music; // the music loop playing now (the record's "music_by" changes it with the moment)
static void commit() {
  if (!g_staged) return;
  g_staged = false;
  npc_voice.stop();
  g_doomer_audio.close();
  g_game.load_record(std::move(g_next));
  if (g_game.doomer_hud()) {
    set_ai(false);
    g_game.accept = false;
    watch_reset();
    const auto cues = read_json(res_path("res://assets/games/doomer_shooter/audio/sounds.json"));
    g_doomer_audio.open(cues);
    mouse(g_game.state == "play");
  }
  if (worker_boxes().live && (g_game.platform_fight || g_game.moba)) {
    const char* sc = getenv("ORE_START_CONTROL");
    if (!(sc && !strcmp(sc, "auto"))) set_ai(false), g_game.accept = false, watch_reset();
  }
  g_paused = false;
  g_next = Game::Level{};
  ed_after_commit();
  worker_title = g_game.rec.value("title", "");
  const bool doomer = g_game.doomer_hud() != nullptr;
  g_sfx.loop("music", g_music = doomer ? "" : g_game.rec.value("music", ""), -24.0f); // quiet under the voice
  g_sfx.loop("ambience", doomer ? "" : g_game.rec.value("ambience", ""), -20.0f);
  if (doomer) g_doomer_audio.sync(g_game);
}

static void applied(const std::string& area, const std::string& status) { // stream.gd apply, not quiet
  g_sfx.play(status == "exact" || status == "composed" ? "prompt_accepted" : "prompt_queued");
  worker_post("prompt", area + " " + status); // what the streamer says about it is the room worker's
}

// stream.gd _mouse: mouse look captures the mouse (the shell does, from mouse_look); the label under the TV is the room's.
static void mouse(bool on) {
  if (on && (g_game.state == "title" || g_game.state == "loading")) g_start_capture = true, on = false;
  if (on != g_mouse_look) g_mouse_look = on, worker_shm().mouse_look = on;
  // the label's words are worked out here, as stream.gd does: a sandbox has its own, and its bag open its own
  worker_post("mouse", std::string(on ? "1" : "0") + (g_game.box ? " box" : "") + (g_game.box && g_game.box->open ? " open" : ""));
}

static void set_ai(bool on) { // game.set_ai: the stream hears of it (its sound, the label, the streamer's hands)
  if (on == g_game.ai) return;
  g_game.set_ai(on);
  worker_post("ai", on ? "1" : "0");
}

// stream.gd _input: the block sandbox's buttons (mine, place, hotbar, bag) go to it while the human plays; the bag
// frees the mouse to click, closing it takes it back.
static void box_input(const Sandbox::In& e) {
  Sandbox& b = *g_game.box;
  bool was = b.open;
  b.input(e, g_mouse_look);
  if (b.open != was) mouse(!b.open);
}

// ---------- the level editor (stage 5c): a level's things or the block world, edited in this process ----------
// The shell owns a level's edited record (its list, undo and save); the block world's changes are made here and kept
// out of every save (Sandbox::hold_save) until the editor's own confirmed Save writes them as the game saves a world.
static EdView g_ed;
static std::string g_ed_mode; // "level" / "world"
constexpr int kEdW = 640, kEdH = 360;
static int g_ed_unsaved; // block-world changes since it was last saved
static std::string g_ed_tool = "place", g_ed_block = "stone", g_ed_last = "-";
static glm::ivec3 g_ed_a{INT_MIN}, g_ed_b{INT_MIN};
static bool g_ed_b_next, g_ed_regen; // regen: the next world on screen is a new seed's, unsaved until saved
struct EdCell { glm::ivec3 c; int was, now; };
static std::vector<std::vector<EdCell>> g_ed_undo, g_ed_redo; // each change: its cells as they were and as it made them
// The unsaved block changes kept through a crash (follow-up A): every cell the editor set since the world was last
// saved, as it is now, plus the spawn point, written to this scratch file (never the world's save) at most once a
// second and read back when a restarted worker is sent into edit mode again.
static std::map<glm::ivec3, int, CellLess> g_ed_cells;
static std::set<glm::ivec3, CellLess> g_ed_pending; // set where the chunk was not made yet: set again once it is
static bool g_ed_dirty;
static uint64_t g_ed_wrote;
std::string g_ed_scratch = ore_path("run/game_block_edits.json"); // the sim's check points it at its scratch library
constexpr long long kEdFillMax = 65536; // cells in one fill (40 x 40 x 40)

static std::string cell_text(glm::ivec3 c) { return c.x == INT_MIN ? "-" : std::to_string(c.x) + "," + std::to_string(c.y) + "," + std::to_string(c.z); }
static void ed_world_line() { // the block world's state, for the editor's panel
  Sandbox* b = g_game.box.get();
  if (!b) return;
  int edits = 0;
  for (auto& [c, e] : b->vox.edits) edits += (int)e.size();
  glm::vec3 h = b->life.home;
  char t[240];
  snprintf(t, sizeof t, "edits=%d unsaved=%d seed=%d home=%d,%d,%d a=%s b=%s tool=%s block=%s undo=%zu redo=%zu last=%s", edits, g_ed_unsaved, (int)g_game.rec["sandbox"].value("seed", 1.0),
           (int)floorf(h.x), (int)floorf(h.y), (int)floorf(h.z), cell_text(g_ed_a).c_str(), cell_text(g_ed_b).c_str(), g_ed_tool.c_str(), g_ed_block.c_str(), g_ed_undo.size(), g_ed_redo.size(), g_ed_last.c_str());
  worker_post("ed_world", t);
}
static void ed_outlines() { // the spawn point and the fill box
  g_ed.extra.clear();
  if (Sandbox* b = g_game.box.get()) {
    int hx = (int)floorf(b->life.home.x), hz = (int)floorf(b->life.home.z), top = b->vox.surface(hx, hz);
    glm::vec3 h(hx, top >= 0 ? top + 1 : floorf(b->life.home.y), hz); // where a player wakes: on the ground of that column (Sandbox::spawn)
    g_ed.extra.push_back({glm::mat4(1), h + glm::vec3(0.3f, 0, 0.3f), h + glm::vec3(0.7f, 1.8f, 0.7f), {0.2f, 1, 0.4f}, true});
    if (g_ed_a.x != INT_MIN) {
      glm::ivec3 b2 = g_ed_b.x == INT_MIN ? g_ed_a : g_ed_b;
      g_ed.extra.push_back({glm::mat4(1), glm::vec3(glm::min(g_ed_a, b2)) - 0.02f, glm::vec3(glm::max(g_ed_a, b2)) + 1.02f, {1, 0.85f, 0.1f}, false});
    }
  }
  g_ed.version++;
}
// A cell set even where its chunk is not made (flown away from, or still being made after a restart): the chunk is made
// with it (Voxel::edits), and ed_frame sets it again if a chunk being made had taken its edits before this one.
static void ed_put(Sandbox& b, glm::ivec3 c, int id) {
  if (c.y < 0 || c.y >= Voxel::H) return;
  if (b.vox.get_block(c) < 0) g_ed_pending.insert(c);
  b.vox.edits[{c.x >> 4, c.z >> 4}][(c.x & 15) + (c.z & 15) * Voxel::W + c.y * Voxel::AREA] = id;
  b.vox.set_block(c, id);
  g_ed_cells[c] = id, g_ed_dirty = true;
}
static void ed_set(Sandbox& b, const std::vector<glm::ivec3>& cells, int id, const std::string& what) { // one change, one undo step
  std::vector<EdCell> step;
  for (glm::ivec3 c : cells)
    if (int old = c.y >= 0 && c.y < Voxel::H ? b.vox.get_block(c) : -1; old >= 0 && old != id) step.push_back({c, old, id}), ed_put(b, c, id);
  g_ed_last = what + (step.empty() ? " (nothing changed)" : "");
  if (step.empty()) return;
  g_ed_undo.push_back(std::move(step)), g_ed_redo.clear(), b.hold_save = true, g_ed_unsaved++; // a new change ends the redo list
  if (g_ed_undo.size() > 100) g_ed_undo.erase(g_ed_undo.begin());
}
static bool ed_history(Sandbox& b, bool redo) { // Undo (one change back) or Redo (the last undone change again)
  auto &from = redo ? g_ed_redo : g_ed_undo, &to = redo ? g_ed_undo : g_ed_redo;
  if (from.empty()) return false;
  std::vector<EdCell>& s = from.back();
  if (redo)
    for (EdCell& e : s) ed_put(b, e.c, e.now);
  else
    for (auto it = s.rbegin(); it != s.rend(); ++it) ed_put(b, it->c, it->was);
  to.push_back(std::move(s)), from.pop_back();
  if (to.size() > 100) to.erase(to.begin());
  g_ed_unsaved++, b.hold_save = true;
  return true;
}
static void ed_scratch_write(Sandbox& b) {
  g_ed_dirty = false, g_ed_wrote = SDL_GetTicks();
  json cells = json::array();
  for (auto& [c, id] : g_ed_cells) cells.push_back(c.x), cells.push_back(c.y), cells.push_back(c.z), cells.push_back(id);
  glm::vec3 h = b.life.home;
  json j = {{"v", 1}, {"save", SandboxWorld::path_for(b.game->rec)}, {"seed", (int)b.game->rec["sandbox"].value("seed", 1.0)}, {"unsaved", g_ed_unsaved}, {"home", {h.x, h.y, h.z}}, {"cells", cells}};
  if (!write_atomic(g_ed_scratch, j.dump())) log_line("level editor: could not write %s", g_ed_scratch.c_str());
}
static void ed_scratch_drop() { // saved or thrown away: nothing left to bring back
  g_ed_cells.clear(), g_ed_pending.clear(), g_ed_dirty = false;
  std::error_code ec;
  std::filesystem::remove(g_ed_scratch, ec);
}
// A restarted worker back in edit mode: the scratch file's changes put back over the world as its save made it, still
// unsaved. A file for another world or seed is dropped (a new seed's world is not brought back: on a restart the shell
// goes back to the record's saved seed).
static int ed_scratch_restore(Sandbox& b) {
  json j = read_json(g_ed_scratch);
  if (!j.is_object()) return 0;
  if (j.value("v", 0) != 1 || j.value("save", "") != SandboxWorld::path_for(b.game->rec) || j.value("seed", -1) != (int)b.game->rec["sandbox"].value("seed", 1.0) ||
      !j.value("cells", json()).is_array()) {
    log_line("level editor: %s is for another world: dropped", g_ed_scratch.c_str());
    return ed_scratch_drop(), 0;
  }
  json& cells = j["cells"];
  for (size_t i = 0; i + 3 < cells.size(); i += 4) ed_put(b, {cells[i].get<int>(), cells[i + 1].get<int>(), cells[i + 2].get<int>()}, cells[i + 3].get<int>());
  if (j.contains("home") && j["home"].is_array() && j["home"].size() == 3) b.life.home = {j["home"][0].get<float>(), j["home"][1].get<float>(), j["home"][2].get<float>()};
  b.hold_save = true, g_ed_unsaved = std::max(1, j.value("unsaved", 1)), g_ed_dirty = false;
  log_line("level editor: %zu unsaved block changes brought back from %s", g_ed_cells.size(), g_ed_scratch.c_str());
  return std::max(1, (int)g_ed_cells.size());
}
static void ed_cam() { // the camera, and where a new thing would go: what the view's centre hits, else the ground there
  glm::vec3 f = g_ed.forward(), drop = g_ed.cam + f * 4.0f;
  float t = 0;
  if (g_ed_mode == "level") {
    if (g_ed.pick(g_game.rec, g_ed.cam, f, &t) >= 0 && t < 30) drop = g_ed.cam + f * t;
    else
      for (float d = 0.5f; d < 30; d += 0.5f) {
        glm::vec3 q = g_ed.cam + f * d;
        float ground = g_game.has_gen ? (float)g_game.gen.height(q.x, q.z) : 0.0f;
        drop = {q.x, ground, q.z};
        if (q.y <= ground) break;
      }
  }
  if (g_game.side && g_ed_mode == "level" && fabsf(f.z) > 0.05f) drop = g_ed.cam + f * ((g_game.side->plane - g_ed.cam.z) / f.z); // side_view_mode: on the plane under the view's centre
  if (g_game.side && g_ed_mode == "level") drop.z = g_game.side->plane;
  char t2[200];
  snprintf(t2, sizeof t2, "%.3f %.3f %.3f %.4f %.4f %.3f %.3f %.3f", g_ed.cam.x, g_ed.cam.y, g_ed.cam.z, g_ed.yaw, g_ed.pitch, drop.x, drop.y, drop.z);
  worker_post("ed_cam", t2);
}
static void ed_after_commit() { // a world made again in the editor (its reload or a new seed) is on screen
  if (!g_ed.on || !g_game.box) return;
  if (g_ed_regen) g_game.box->hold_save = true, g_ed_unsaved++; // a new seed is not the saved world until saved
  g_ed_regen = false;
  ed_outlines(), ed_world_line();
}
static void mouse(bool on);

static void ed_pending(Sandbox& b) { // a chunk now made: its brought-back cells as the editor left them
  for (auto it = g_ed_pending.begin(); it != g_ed_pending.end();)
    if (int id = b.vox.get_block(*it); id < 0) ++it;
    else {
      if (id != g_ed_cells[*it]) b.vox.set_block(*it, g_ed_cells[*it]);
      it = g_ed_pending.erase(it);
    }
}

// The sim's check (sandbox_checks.cpp editor_blocks): the block editor's own steps, with no worker or shell round them.
int ed_test(Sandbox& b, const std::string& step, const std::vector<glm::ivec3>& cells, int id) {
  if (step == "set") return ed_set(b, cells, id, "test"), (int)g_ed_undo.size();
  if (step == "undo" || step == "redo") return ed_history(b, step == "redo");
  if (step == "undo_n") return (int)g_ed_undo.size();
  if (step == "redo_n") return (int)g_ed_redo.size();
  if (step == "unsaved") return g_ed_unsaved;
  if (step == "write") return ed_scratch_write(b), 1;
  if (step == "restore") return ed_scratch_restore(b);
  if (step == "pending") return ed_pending(b), (int)g_ed_pending.size();
  if (step == "drop") return ed_scratch_drop(), 1;
  if (step == "restart") return g_ed_undo.clear(), g_ed_redo.clear(), g_ed_cells.clear(), g_ed_pending.clear(), g_ed_unsaved = 0, g_ed_dirty = false, 1; // a new process's editor
  return -1;
}

#include "builder_preview.inc"
static bool ed_event(const std::string& name, const std::string& what) {
  if (name.starts_with("ed_builder")) return builder_preview.event(name, what);
  Sandbox* b = g_game.box.get();
  if (name == "ed_on") {
    g_ed.on = true, g_ed.sel = -1, g_ed.fov = 70;
    g_ed.set_projection(EdProjection::Perspective);
    g_ed.plan_size = edit_grid(g_game.rec).size;
    g_ed.grid_y = 0;
    g_ed_mode = b ? "world" : "level";
    if (g_mouse_look) mouse(false); // the editor's pointer, not mouse look
    g_ed.yaw = g_game.yaw, g_ed.pitch = -0.45f;
    g_ed.cam = g_game.player.position + glm::vec3(0, Game::EYE + 1.5f, 0) - g_ed.forward() * 4.0f; // behind and above the player, looking down
    if (g_game.side) g_ed.yaw = 0, g_ed.pitch = -0.1f, g_ed.cam = g_game.player.position + glm::vec3(0, 2, g_game.side->distance); // side_view_mode: from the side
    worker_resize(kEdW, kEdH);
    json out = {{"mode", g_ed_mode}, {"rec", g_game.rec}};
    if (!b && g_game.rec.contains("edit_grid")) {
      g_ed.grid_y = std::clamp(g_game.player.position.y, 0.0f, edit_grid(g_game.rec).size.y);
      out["grid_layer"] = g_ed.grid_y;
    }
    if (b) {
      json blocks = json::array();
      for (size_t id = 1; id < b->defs.size(); id++) blocks.push_back(b->defs[id]["name"]);
      out["blocks"] = blocks, out["save"] = SandboxWorld::path_for(g_game.rec);
      g_ed_undo.clear(), g_ed_redo.clear(), g_ed_a = g_ed_b = glm::ivec3(INT_MIN), g_ed_last = "-";
      if (int n = ed_scratch_restore(*b)) g_ed_last = std::to_string(n) + " block changes not saved brought back after a restart";
    }
    write_atomic(what, out.dump());
    worker_post("ed_ready", what);
    ed_outlines(), ed_world_line(), ed_cam();
  } else if (name == "ed_off") { // "play": play from here, the player where the camera is
    g_ed.on = false;
    worker_resize(kWidth, kHeight);
    if (what == "play") {
      g_game.player.velocity = glm::vec3(0), g_game.yaw = g_ed.yaw, g_game.pitch = 0;
      if (b) b->spawn(g_ed.cam), b->last_pos = g_game.player.position;
      else if (g_game.rec.contains("edit_grid")) {
        EdSurface hit = g_ed.surface(g_game.rec, g_ed.cam, {0, -1, 0}, -1);
        g_game.player.position = hit.object >= 0
            ? g_ed.cam - glm::vec3(0, hit.distance - 0.02f, 0)
            : v3(g_game.rec.value("start", json{0, 0, 0}));
      }
      else g_game.player.position = {g_ed.cam.x, g_game.has_gen ? (float)g_game.gen.height(g_ed.cam.x, g_ed.cam.z) : g_ed.cam.y, g_ed.cam.z};
    }
    if (b) b->vox.target = glm::vec3(-9999.0f);
    if (b && !b->hold_save) ed_scratch_drop();
  } else if (name == "ed_rec") { // a level's edited record: its fixed things built again at once
    json rec = read_json(what);
    if (!rec.is_object() || b) return true;
    g_game.rec = rec = Pieces::fill(Side::fill(rec)); // a piece the palette added gets its model and colours as at load
    g_ed.plan_size = edit_grid(rec).size;
    if (!rec.contains("edit_grid")) g_ed.set_projection(EdProjection::Perspective);
    g_game.edit_level(world_build(rec));
    g_ed.version++;
  } else if (name == "ed_sel") g_ed.sel = atoi(what.c_str()), g_ed.version++;
  else if (name == "ed_frame") g_ed.frame(g_game.rec, atoi(what.c_str())), ed_cam();
  else if (name == "ed_grid_y" && !b) {
    g_ed.grid_y = strtof(what.c_str(), nullptr);
    g_ed.version++;
  } else if (name == "ed_view" && !b) {
    int projection = std::clamp(atoi(what.c_str()), 0, int(EdProjection::Side));
    g_ed.set_projection(EdProjection(projection));
  } else if (name == "ed_target" && !b) {
    json request = json::parse(what, nullptr, false);
    if (!request.is_object()) return true;
    glm::vec3 ray = g_ed.ray(request["x"], request["y"], kEdW, kEdH);
    glm::vec3 origin = g_ed.ray_origin(request["x"], request["y"], kEdW, kEdH);
    int mode = request.value("mode", 0), index = request.value("item", -1);
    float layer = request.value("layer", 0.0f);
    EdSurface hit = g_ed.surface(g_game.rec, origin, ray, mode == 2 ? index : -1);
    float plane = fabsf(ray.y) > 1.e-6f ? (layer - origin.y) / ray.y : -1.0f;
    if (mode == 1 && plane > 0 && (hit.object < 0 || hit.distance > plane))
      hit = {-1, plane, {0, 1, 0}};
    if (mode != 1 && hit.object < 0 && g_game.has_gen) {
      for (float t = 0.1f; t < 100; t += 0.1f) {
        glm::vec3 point = origin + t * ray;
        if (point.y > g_game.gen.surface(point.x, point.z)) continue;
        float low = t - 0.1f, high = t;
        for (int step = 0; step < 8; step++) {
          float mid = (low + high) * 0.5f;
          point = origin + mid * ray;
          if (point.y > g_game.gen.surface(point.x, point.z)) low = mid;
          else high = mid;
        }
        point = origin + high * ray;
        float dx = g_game.gen.surface(point.x + 0.05f, point.z) - g_game.gen.surface(point.x - 0.05f, point.z);
        float dz = g_game.gen.surface(point.x, point.z + 0.05f) - g_game.gen.surface(point.x, point.z - 0.05f);
        hit = {-1, high, glm::normalize(glm::vec3(-dx, 0.1f, -dz))};
        break;
      }
    }
    json result = {{"id", request["id"]}};
    if (hit.distance < (g_ed.projection == EdProjection::Perspective ? 400 : 525)) {
      glm::vec3 position = origin + hit.distance * ray;
      if (mode == 1) {
        glm::vec3 normal = hit.normal;
        result["normal"] = {normal.x, normal.y, normal.z};
      } else if (mode == 2 && g_game.rec.contains("items") && index >= 0 && index < (int)g_game.rec["items"].size()) {
        position = ed_surface_position(g_game.rec["items"][index], position, hit.normal);
      } else if (mode == 3) {
        std::string asset = request.value("asset", "");
        json prototype;
        int added = asset.rfind("piece:", 0) == 0 ? ed_add_piece(prototype, asset.substr(6), {}) : ed_add(prototype, asset, {});
        if (added >= 0) position = ed_surface_position(prototype["items"][added], position, hit.normal);
      }
      result["p"] = {position.x, position.y, position.z};
    }
    worker_post("ed_target", result.dump());
  }
  else if (name == "ed_camset") {
    sscanf(what.c_str(), "%f %f %f %f %f", &g_ed.cam.x, &g_ed.cam.y, &g_ed.cam.z, &g_ed.yaw, &g_ed.pitch);
    g_ed.version++, ed_cam();
  } else if (name == "ed_click" && !b) {
    float x = 0, y = 0;
    sscanf(what.c_str(), "%f %f", &x, &y);
    if (g_ed.projection != EdProjection::Perspective || !g_ed.grab(g_game.rec, x, y, kEdW, kEdH))
      worker_post("ed_pick", std::to_string(g_ed.pick(g_game.rec, g_ed.ray_origin(x, y, kEdW, kEdH), g_ed.ray(x, y, kEdW, kEdH))));
  } else if (!b) {
    return true; // a block-world command with no block world: dropped
  } else if (name == "ed_click") { // the tool on the block under the pointer
    float x = 0, y = 0;
    sscanf(what.c_str(), "%f %f", &x, &y);
    Voxel::Hit hit = b->vox.ray(g_ed.cam, g_ed.ray(x, y, kEdW, kEdH), 96.0f);
    if (hit.id < 0) g_ed_last = "nothing under the pointer", ed_world_line();
    else if (g_ed_tool == "remove") ed_set(*b, {hit.cell}, 0, "removed " + cell_text(hit.cell)), ed_world_line();
    else if (g_ed_tool == "corner") {
      (g_ed_b_next ? g_ed_b : g_ed_a) = hit.cell, g_ed_b_next = !g_ed_b_next;
      g_ed_last = "corner " + cell_text(hit.cell), ed_outlines(), ed_world_line();
    } else if (b->vox.ids.count(g_ed_block)) ed_set(*b, {hit.cell + hit.normal}, b->vox.ids[g_ed_block], "placed " + g_ed_block + " at " + cell_text(hit.cell + hit.normal)), ed_world_line();
  } else if (name == "ed_tool") { // "place <block>", "remove", "corner"
    g_ed_tool = what.substr(0, what.find(' '));
    if (g_ed_tool == "place" && what.size() > 6) g_ed_block = what.substr(6);
    ed_world_line();
  } else if (name == "ed_box") { // both corners typed in the panel
    glm::ivec3 a, c;
    if (sscanf(what.c_str(), "%d %d %d %d %d %d", &a.x, &a.y, &a.z, &c.x, &c.y, &c.z) == 6) g_ed_a = a, g_ed_b = c;
    ed_outlines(), ed_world_line();
  } else if (name == "ed_fill") { // the box filled with a block, or "air": cleared
    int id = what == "air" ? 0 : b->vox.ids.count(what) ? b->vox.ids[what] : -1;
    if (g_ed_a.x == INT_MIN || g_ed_b.x == INT_MIN || id < 0) return g_ed_last = "fill: set both corners and a block first", ed_world_line(), true;
    glm::ivec3 lo = glm::min(g_ed_a, g_ed_b), hi = glm::max(g_ed_a, g_ed_b), n = hi - lo + 1;
    if ((long long)n.x * n.y * n.z > kEdFillMax) return g_ed_last = "fill: the box is over " + std::to_string(kEdFillMax) + " blocks", ed_world_line(), true;
    std::vector<glm::ivec3> cells;
    for (int y = lo.y; y <= hi.y; y++)
      for (int z = lo.z; z <= hi.z; z++)
        for (int x = lo.x; x <= hi.x; x++) cells.push_back({x, y, z});
    ed_set(*b, cells, id, (id ? "filled with " + what : std::string("cleared")) + " " + cell_text(lo) + " to " + cell_text(hi)), ed_world_line();
  } else if (name == "ed_undo" || name == "ed_redo") {
    bool redo = name == "ed_redo";
    g_ed_last = ed_history(*b, redo) ? redo ? "redone" : "undone" : redo ? "nothing to redo" : "nothing to undo";
    ed_world_line();
  } else if (name == "ed_spawn") { // the spawn point on the block in the middle of the view
    Voxel::Hit hit = b->vox.ray(g_ed.cam, g_ed.forward(), 96.0f);
    if (hit.id < 0) return g_ed_last = "spawn: no block in the middle of the view", ed_world_line(), true;
    b->life.home = glm::vec3(hit.cell + glm::ivec3(0, 1, 0)), b->hold_save = true, g_ed_unsaved++, g_ed_dirty = true;
    g_ed_last = "spawn at " + cell_text(hit.cell + glm::ivec3(0, 1, 0)), ed_outlines(), ed_world_line();
  } else if (name == "ed_wsave") { // the editor's Save, confirmed in its panel: the world saved as the game saves it
    b->hold_save = false;
    bool ok = b->world.save();
    if (ok) g_ed_unsaved = 0, ed_scratch_drop();
    else b->hold_save = true;
    g_ed_last = ok ? "saved" : "save FAILED", ed_world_line();
    log_line("level editor: world save %s: %s", ok ? "written" : "FAILED", SandboxWorld::path_for(g_game.rec).c_str());
  } else if (name == "ed_reload" || name == "ed_regen") { // made again from the save (discard), or from a new seed
    json rec = read_json(what);
    if (!rec.is_object() || !worker_show(Json::parse(rec.dump()))) return g_ed_last = "busy: try again", ed_world_line(), true;
    g_ed_regen = name == "ed_regen";
    log_line("level editor: the block world made again (%s)", name.c_str());
    g_ed_undo.clear(), g_ed_redo.clear(), ed_scratch_drop(), g_ed_last = g_ed_regen ? "new world from seed " + std::to_string((int)rec["sandbox"].value("seed", 1.0)) : "reloaded from the save";
    if (!g_ed_regen) g_ed_unsaved = 0;
  } else return false;
  return true;
}

static void ed_frame(float dt, const ShmInput& in) { // the free camera flies, the chunks follow it, the game stands still
  static float cam_t;
  if (g_ed.fly(dt, in, kEdW, kEdH) && (cam_t += dt) > 0.1f) cam_t = 0, ed_cam();
  if (!g_game.box && g_ed.projection == EdProjection::Perspective)
    if (std::string m = g_ed.drag(g_game.rec, in, kEdW, kEdH); !m.empty()) worker_post("ed_drag", m);
  Sandbox* b = g_game.box.get();
  if (b) {
    { FrameTime t(FP_CHUNKS); b->vox.update(g_ed.cam); }
    ed_pending(*b);
    if (g_ed_dirty && SDL_GetTicks() - g_ed_wrote >= 1000) ed_scratch_write(*b);
    bool over = in.mouse_x >= 0 && in.mouse_y >= 0 && in.mouse_x < kEdW && in.mouse_y < kEdH;
    Voxel::Hit hit = over ? b->vox.ray(g_ed.cam, g_ed.ray(in.mouse_x, in.mouse_y, kEdW, kEdH), 96.0f) : Voxel::Hit{};
    b->vox.target = hit.id >= 0 ? glm::vec3(hit.cell) : glm::vec3(-9999.0f); // the block under the pointer, marked as mining marks it
  } else g_game.edit_chunks(g_ed.cam);
  FrameTime draw(FP_DRAW);
  View v = g_game.level.env;
  if (b) b->env(v);
  if (g_ed.projection != EdProjection::Perspective) {
    v.fog = glm::vec3(0);
    v.snap_off = true;
  }
  v.view = g_ed.view(), v.proj = g_ed.proj(kEdW, kEdH), v.w = kEdW, v.h = kEdH;
  ps1_begin(v);
  g_game.draw(v.view);
  if (g_game.fp) g_game.body.draw(); // where the player stands
  ps1_end();
  g_ed.draw(b ? json::object() : g_game.rec);
}

constexpr int64_t S = 1 << 22, KEY_KP_ADD = S + 0x85, KEY_PLUS = 43, KEY_EQUAL = 61, KEY_ESCAPE = S + 1, KEY_ENTER = S + 5, KEY_KP_ENTER = S + 6, KEY_SPACE = 32;

static bool g_input; // a key, the wheel or mouse look since the last frame (the idle takeover)
static void event(const std::string& name, const std::string& what) {
  if (name == "key" || name == "look" || name == "wheel") g_input = true;
  if (name.rfind("ed_", 0) == 0 && ed_event(name, what)) return;
  if (g_ed.on && (name == "key" || name == "look" || name == "wheel" || name == "edit" || name == "fight" || name == "boss")) return; // the game waits while edited
  if (name == "npc_text") {
    if (!PlatformFight::creator_text(g_game, what)) Talk::chat_text(g_game, what);
    return;
  }
  if (name == "key") { // stream.gd _input
    int64_t code = 0;
    int typing = 0, scancode = 0;
    sscanf(what.c_str(), "%lld %d %d", &code, &typing, &scancode);
    if (const auto* shooter = g_game.doomer_hud()) {
      if (!typing && g_focused && code == KEY_ESCAPE) {
        if (shooter->activity == Doomer::Activity::Loading) g_game.doomer_pause(true);
        else g_game.doomer_pause(!g_game.pause_on);
      } else if (!typing && g_focused && shooter->screen != Doomer::Screen::Gameplay &&
                 (code == KEY_ENTER || code == KEY_KP_ENTER || code == KEY_SPACE)) {
        g_game.accept = true;
      }
      return;
    }
    if (g_game.moba && !typing && code != KEY_KP_ADD && code != KEY_PLUS && code != KEY_EQUAL) return;
    if (!typing && PlatformFight::key_event(g_game, scancode)) return;
    if (!typing && Talk::chat_key(g_game, scancode)) return;
    if (!typing && g_game.capture_relay_key(code == KEY_ESCAPE ? SDL_SCANCODE_ESCAPE : scancode)) return;
    if (g_game.box && !g_game.ai && !typing) box_input({(int)code});
    if (!typing && (code == 'W' || code == 'S' || scancode == SDL_SCANCODE_UP || scancode == SDL_SCANCODE_DOWN))
      hud_scroll(g_game, code == 'W' || scancode == SDL_SCANCODE_UP ? -1 : 1);
    if (code == KEY_KP_ADD || ((code == KEY_PLUS || code == KEY_EQUAL) && !typing)) {
      set_ai(!g_game.ai);
      g_start_capture = false;
      mouse(!g_game.ai && g_game.fp);
    } else if (code == KEY_ESCAPE && !g_game.ai && !typing && (PlatformFight::escape(g_game) || Floodworks::escape(g_game))) {
      g_start_capture = false;
    } else if (code == KEY_ESCAPE && !g_game.ai && !typing && g_game.tactical_back()) {
      g_start_capture = false;
    } else if (code == KEY_ESCAPE && !g_game.box && !g_game.ai && g_game.state == "play" && !typing) {
      g_game.set_pause(!g_game.pause_on); // game/pause.gd: it frees and takes back the mouse
    } else if (code == KEY_ESCAPE && g_mouse_look) {
      mouse(false); // elsewhere (the title, loading) Escape only frees the mouse
    } else if (!typing && (code == KEY_ENTER || code == KEY_KP_ENTER || (code == KEY_SPACE && Relay::look(g_game.rec) != "portal"))) {
      g_game.accept = true; // ui_accept
    }
  } else if (name == "wheel" && g_game.moba && !g_game.ai && !g_typing) {
    PM::wheel(g_game,what=="-1"?-1:1);
  } else if (name == "game_only") { // stream.gd set_game_only: the game alone at the window's shape
    g_game_only = what == "1";
    if (g_game_only) {
      if (g_game.ai) set_ai(false);
      mouse(g_game.fp);
    } else {
      if (!g_game.ai) set_ai(true);
      mouse(false);
    }
  } else if (name == "look" && g_mouse_look && !g_game.ai) { // the captured mouse's movement (stream.gd: game.look(event.relative))
    float dx = 0, dy = 0;
    sscanf(what.c_str(), "%f %f", &dx, &dy);
    g_game.look({dx, dy});
  } else if (name == "wheel" && !g_game.ai && hud_scroll(g_game, what == "-1" ? -1 : 1)) { // the pause menu's controls list
  } else if (name == "wheel" && !g_game.ai && !g_typing && Map::wheel(g_game, what == "-1" ? 1 : -1)) { // the map screen's zoom (maps_radar_fog)
  } else if (name == "wheel" && g_game.cursor && !g_game.ai && !g_typing) { // the cursor camera's zoom (WHEEL_UP: in)
    Cursor::wheel(g_game, what == "-1" ? 1 : -1);
  } else if (name == "wheel" && g_game.box && !g_game.ai && !g_typing) { // a wheel step: Godot's WHEEL_UP (-1) or WHEEL_DOWN button
    box_input({0, what == "-1" ? 4 : 5, true});
    if (g_game.box && g_game.box->open) hud_click(g_game, g_pointer, kWidth, kHeight, nullptr, what == "-1" ? 4 : 5); // the recipe helper's rows
  } else if (name == "edit" && g_game.box && !g_game.ai) { // the self-test's block edit: what the crosshair is on, broken as mining breaks it ("sure": see below)
    Sandbox& b = *g_game.box;
    auto edited = [&] { size_t n = 0; for (auto& [c, e] : b.vox.edits) n += e.size(); return n; };
    if (what == "sure") { // one new edited cell and a drop every time: dirt put in the air over the head and broken
      for (int dy = 2, n = (int)edited(); dy < 16 && (int)edited() == n; dy++)
        if (glm::ivec3 c = b.feet() + glm::ivec3(0, dy, 0); b.vox.get_block(c) == 0) b.vox.set_block(c, b.vox.ids["dirt"]), b._break(c, b.vox.ids["dirt"]);
    } else if (Voxel::Hit hit = b.look(); hit.id >= 0 && b.mine_time(hit.id, b.held()) < INF) b._break(hit.cell, hit.id);
  } else if (name == "fight" && g_game.box) { // the self-test's fight: night, a dusk walker coming, a tamed wolf beside the player
    Sandbox& b = *g_game.box;
    b.day = 0.75, b.mobs._spawn_t = 1e9, b.mobs.live.clear();
    b.armour = {"iron_armour", 1, 240};
    b.life.hp = 9999; // the player outlasts the fight (as the sandbox tests do)
    glm::ivec3 f = b.feet(); // a flat clearing round the player, so all three meet
    for (int dx = -6; dx <= 6; dx++)
      for (int dz = -6; dz <= 6; dz++) {
        for (int dy = 0; dy < 3; dy++) b.vox.set_block(f + glm::ivec3(dx, dy, dz), 0);
        b.vox.set_block(f + glm::ivec3(dx, -1, dz), b.vox.ids["stone"]);
      }
    if (MobP z = b.mobs.spawn("zombie", glm::vec3(f) + glm::vec3(4.5f, 0, 0.5f))) z->hp = 200; // tough: the fight lasts through a rebuild
    if (MobP w = b.mobs.spawn("wolf", glm::vec3(f) + glm::vec3(-0.5f, 0, 1.5f))) w->tame = true, w->hp = 200; // the wolf lives to the swap too (check 16 saves both)
  } else if (name == "calm" && g_game.box) { // the self-test's quiet moment: morning (night is 4 minutes off) and no hostile near, so a long rebuild finds the player as left
    Sandbox& b = *g_game.box;
    b.day = 0.12f;
    std::erase_if(b.mobs.live, [&](const MobP& m) { return b.mobs.hostile(*m); });
  } else if (name == "boss" && g_game.box) { // the self-test's boss fight: through to the Hollow Steppe, saved there (SAVE NOW)
    g_game.box->realm.travel("steppe");
    g_game.box->last_pos = g_game.player.position; // the save reads where the player was last tick
    g_game.box->world.save();
  } else if (name == "pause") g_paused = true; // the frame-rate watchdog (game.process_mode = DISABLED)
}

static void pause_game() { g_paused = true; }

static bool in_menu() {
  return g_ed.on || g_game.state != "play" || g_game.pause_on ||
         (g_game.tac && g_game.tac->phase != "match") || (g_game.box && g_game.box->open) ||
         (g_game.ui && !g_game.ui->panels.empty()) || Ui::showing_stage_results(g_game);
}

// The owner's five-minute rules (Watch, game.cpp): this frame's human input, the takeover and hand-back, the line
// over the television (the warning, or the auto-player's goal and plan), the no-progress note.
static Watch g_watch;
static void watch_reset() { g_watch = Watch{}; }
static void watch(float dt, const ShmInput& in, const ShmHeader& h) {
  static float at[2] = {-1, -1}, resend;
  bool input = g_input || h.typing || in.mouse_buttons || in.text[0] || at[0] != h.window_mouse[0] || at[1] != h.window_mouse[1];
  for (int k = 0; k < 512 && !input; k++) input = in.keys[k];
  at[0] = h.window_mouse[0], at[1] = h.window_mouse[1], g_input = false;
  std::string was = g_watch.line, act = g_watch.frame(g_game, dt, input, g_ed.on || h.idle_hold || g_paused);
  if (act == "take") set_ai(true), mouse(false), log_line("no input for %.0f s: the auto-player took over", Watch::limit(g_game));
  else if (act == "give") set_ai(false), mouse(g_game.fp), log_line("input after the idle takeover: the player has control again");
  else if (act == "stalled") {
    std::string prompt;
    for (auto& p : h.prompts)
      if (!strcmp(p.area, "game")) prompt = p.current;
    Watch::note(g_game, prompt);
  }
  if (g_watch.line != was || (resend += dt) > 2.0f) resend = 0, worker_post("goal", g_watch.line); // a restarted shell view catches up
}

static void hook_signals(Game& g) {
  Talk::ask = [](const json& context) {
    const auto script = quote_arg(Lib::path_of("res://tools/npc_reply.py"));
    std::string out;
    if (run_process("python " + script + " " + quote_arg(context.dump(-1, ' ', true)), &out) != 0) return std::string{};
    auto value = json::parse(out, nullptr, false);
    return value.is_string() ? value.get<std::string>() : std::string{};
  };
  Talk::voice = [](const std::string& line) {
    npc_voice.stop();
    npc_voice.volume(Sfx::master);
    if (!line.empty()) npc_voice.say(line);
  };
  g.rng = &g_rng;
  g.sfx = [&g](const std::string& id) {
    const size_t at = id.find('#'); // "id#db,pan": a placed sound (Game::sfx_at, positional_audio)
    const auto raw = id.substr(0, at);
    if (g.doomer_hud() && raw.starts_with("doomer_")) {
      const size_t owner = raw.find(':');
      const auto key = raw.substr(0, owner);
      float db = 0, pan = 0;
      if (at != std::string::npos) sscanf(id.c_str() + at + 1, "%f,%f", &db, &pan);
      g_doomer_audio.event(key, db, pan, owner == std::string::npos ? "" : raw.substr(owner + 1));
      return;
    }
    const auto cue = SoundFeedback::cue(g.rec, id.substr(0, at));
    float db = 0, pan = 0;
    if (at != std::string::npos) sscanf(id.c_str() + at + 1, "%f,%f", &db, &pan);
    if (!cue.empty()) g_sfx.play(cue, -6.0f + db, pan); // the stream plays the game's sounds at -6 dB
  };
  g.status = [](const std::string& t) { worker_status(t); };
  g.happened = [](const std::string& e, const std::string& w) { worker_post("happened", e + "\t" + w); };
  g.mouse = mouse;
}

static void init() {
  ps1_init();
  g_sfx.setup();
  g_sfx.rng = &g_rng;
  g_rng = GodotRng(SDL_GetPerformanceCounter());
  hook_signals(g_game);
  g_game.ready();
  Ach::on(g_game); // after hook_signals: every event the game says is counted for its achievements
  // stream.gd start_control: the human in a real play, the auto-player in tests and shots; ORE_START_CONTROL=player
  // or auto chooses (the self-test's start_control check)
  const char* sc = getenv("ORE_START_CONTROL");
  g_game.ai = sc && !strcmp(sc, "player") ? false : sc && !strcmp(sc, "auto") ? true : !worker_boxes().live;
  g_start_capture = !g_game.ai;
  worker_post("ai", g_game.ai ? "1 sync" : "0 sync"); // the room's label and the streamer's hands from the first frame, not the next 2 s sync
  Json lib = Lib::read(Lib::PROMPTS, Json::object());
  const std::string selected = json_get(json_get(lib, "current", Json::object()), "game", "").get<std::string>();
  worker_boxes().apply("game", selected, true); // stream.gd _ready
  if (!g_staged && lib["game"].contains("portal 2") && Lib::saved_game_key(selected) != Lib::SMASH_BROS_GAME)
    worker_boxes().apply("game", "portal 2", true);
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  uint8_t col[4];
  vertex_colour(col, glm::vec3(kCubeColour[0], kCubeColour[1], kCubeColour[2]), 1);
  box_add(v, idx, glm::vec3(0), glm::vec3(1), col);
  g_cube = mesh_create(v, idx);
}

// The camera as game.gd places it: first person at eye height (yaw then pitch, never roll), else the follow camera.
glm::mat4 camera(const Game& g) {
  if (g.doomer_hud()) {
    const auto eye = glm::translate(glm::mat4(1),g.player.position+glm::vec3(0,Game::EYE,0));
    return glm::rotate(glm::rotate(eye,g.yaw,{0,1,0}),g.pitch,{1,0,0});
  }
  // Custom scenes supply their own camera and need no generic camera record.
  if (View view; PM::scene(g,view) || Floodworks::scene(g, view) || PlatformFight::scene(g, view)) return glm::inverse(view.view);
  if (g.state == "win" && g.rec.contains("win_camera")) {
    const auto& shot = g.rec["win_camera"];
    const glm::vec3 eye = v3(shot.at("from")), look = v3(shot.at("look"));
    if (glm::length(look - eye) > .001f) {
      const glm::vec3 dir = glm::normalize(look - eye);
      const glm::vec3 up = fabsf(dir.y) > .999f ? glm::vec3(0,0,1) : glm::vec3(0,1,0);
      return glm::inverse(glm::lookAt(eye, look, up));
    }
  }
  if (glm::mat4 c; Trig::camera(g, c)) return c; // a scripted scene's camera (triggers.h)
  if (g.rides && g.rides->riding >= 0) return g.rides->camera(g); // the chase camera while in a vehicle
  if (g.cams && !g.cams->showing().empty()) return g.cams->camera(g); // fixed_and_bank_cameras: the zone's fixed camera or the monitor's
  if (g.cursor) return Cursor::camera(g); // cursor_world_picking: the record's overhead or angled camera
  if (g.seats && g.seats->view == "shared") return Seats::camera(g); // local_multiplayer_split_screen: one camera on every seat
  if (g.versus) return g.versus->camera(g); // versus_fighting_core: both fighters framed from the side
  if (glm::mat4 c; CourtCamera::pose(g, c)) return c;
  if (g.side) return g.side->camera(g, (float)kWidth / kHeight); // side_view_mode
  if (g.top) return g.top->camera(g); // top_down_mode: the record's overhead or angled camera
  if (!g.fp) {
    glm::vec3 on = Scroll::view(g); // the body, or a scrolled stage's point (scroll.h)
    glm::vec3 at = on + v3(g.rec["cam"]["offset"]);
    return glm::inverse(glm::lookAt(at, on + glm::vec3(0, 1, 0), {0, 1, 0}));
  }
  if (g.orbit && !g.orbit->first_person()) return g.orbit->camera(g); // third_person_camera_and_aim: the orbit camera, pushed in by walls (orbit.h)
  glm::mat4 c = glm::translate(glm::mat4(1), g.player.position + glm::vec3(0, Game::EYE, 0));
  return stance_camera(g, glm::rotate(glm::rotate(c, g.yaw, {0, 1, 0}), g.pitch, {1, 0, 0})); // crouched eyes, the lean (stance.h)
}

static bool hud_frame() {
  if (builder_preview.active) return false;
  if (const auto* shooter = g_game.doomer_hud(); shooter && !g_ed.on)
    return shooter->screen != Doomer::Screen::Gameplay;
  return !g_ed.on && g_game.tac &&
         (g_game.state == "loading" || g_game.state == "title" ||
          (g_game.state == "play" && g_game.tac->phase == "queue")); // the agent select draws: its preview is a 3D pass (Tac::look_view)
}

static void draw_scene(const ShmHeader& h, const glm::mat4& cam) {
  FrameTime draw(FP_DRAW);
  View v = g_game.level.env;
  v.w = kWidth; v.h = kHeight;
  if (const auto* shooter = g_game.doomer_hud(); shooter && shooter->activity == Doomer::Activity::Loading &&
      shooter->screen == Doomer::Screen::Gameplay && !v.lights.empty()) v.lights[0].colour *= 3.f;
  if (Floodworks::scene(g_game, v)) {
    ps1_begin(v);
    Floodworks::render(g_game);
    ps1_end();
    return;
  }
  if (PM::scene(g_game,v)) {
    ps1_begin(v);
    PM::render(g_game);
    ps1_end();
    return;
  }
  if (PlatformFight::scene(g_game, v)) {
    ps1_begin(v);
    PlatformFight::render(g_game);
    ps1_end();
    return;
  }
  if (g_game.box) g_game.box->env(v);
  Clock::env(g_game, v); // a record's clock: day and night, the weather's look (nothing without one)
  if (g_game.swim) g_game.swim->tint(g_game, v, glm::vec3(cam[3])); // the eyes under water: its colour and short fog (swim.h)
  v.view = glm::inverse(cam);
  const CameraView* ride_view = g_game.rides && g_game.rides->riding >= 0 ? g_game.rides->view() : nullptr;
  const float court_fov = CourtCamera::fov(g_game);
  const float fov = g_game.doomer_hud() ? Doomer::VerticalFov : ride_view && ride_view->fov > 0 ? ride_view->fov :
                    court_fov > 0 ? court_fov : g_game.top ? g_game.top->fov : g_game.orbit ? g_game.orbit->fov_now() : g_game.fp ? 70.0f : 50.0f;
  v.proj = glm::perspective(glm::radians(fov + (g_game.stance ? g_game.stance->fov() : 0.0f)),
                            (float)kWidth / kHeight, g_game.doomer_hud() ? .045f : .2f, 120.0f); // game.gd's camera
  v.w = kWidth, v.h = kHeight;
  if (g_game.xh) g_game.xh->view(g_game, v); // extras_h: the sights' zoom, the single screen
  if (g_game.xi) g_game.xi->view(g_game, v); // extras_i: the camera shake
  if (g_game.xg) g_game.xg->view(g_game, v); // extras_g: zoom, hit shake
  if (g_game.xf) g_game.xf->view(g_game, v); // extras_f: the screen warp, the torch's light
  Xc::view(g_game, v); // extras_c: spectating a living bot while down
  if (g_game.tac) g_game.tac->look_view(g_game, v, kWidth, kHeight); // the agent select: the picked body in its preview box
  if (!(g_game.seats && Seats::draw(g_game, v, kWidth, kHeight, g_acc * 60))) { // local_multiplayer_split_screen: every seat's view
    if (g_game.relay) g_game.relay->render_views(g_game, v);
    ps1_begin(v);
    g_game.draw(v.view);
    if (g_game.relay) {
      g_game.relay->draw_windows(v);
      if (g_game.state == "play" && g_game.relay->projector_visible(g_game)) g_game.relay->draw_projector(cam);
    }
  }
  if (h.debug) { // the stage 1 cube: the live-rebuild check's marker, under the debug overlay only
    glm::mat4 cube = glm::translate(cam, {1.0f, -0.55f, -2.6f});
    cube = glm::scale(glm::rotate(glm::rotate(cube, g_angle, {0, 1, 0}), g_angle * 0.6f, {1, 0, 0}), glm::vec3(0.45f));
    ps1_draw(g_cube, world_material(), cube);
  }
  ps1_end();
  hand_draw(g_game, cam); // the sandbox's hand, over everything
}

static PictureSize presentation(int w, int h) {
  if (builder_preview.active) return {w,h};
  if (PlatformFight::owns(g_game)) return game_resolution;
  if (g_game.floodworks) return game_resolution;
  const auto look = g_ed.on ? std::string{} : Relay::look(g_game.rec);
  if (look == "portal") return {640, 480};
  if (!look.empty()) return g_game_only ? full_hd : PictureSize{828, 573};
  return {w, h};
}

static void frame(float dt, const ShmInput& in) {
  if (builder_preview.active) return builder_preview.draw();
  ShmHeader& h = worker_shm();
  h.free = g_game.state != "play" || g_game.pause_on || g_paused; // loading, title or menu, win screen, paused: the shell's held build or changed record goes in
  if ((g_sync += dt) > 2.0f) g_sync = 0, worker_post("ai", g_game.ai ? "1 sync" : "0 sync"), worker_post("volume", std::to_string(Sfx::master)); // a restarted room worker catches up
  { FrameTime t(FP_AUDIO); g_sfx.process(dt); }
  if (g_game.moba) {
    static bool loaded=false;
    if (!loaded) {
      auto cues=read_json(res_path(PM::root+"audio/sounds.json"));
      if(cues.is_object()){g_sfx._sounds.update(cues);loaded=true;}
    }
    auto& ui=g_game.moba->ui;
    auto& match=g_game.moba->match;
    bool danger=!match.units.empty()&&match.units[0].hp<match.units[0].maxHp*.33f;
    std::string bed=ui.music&&ui.master?(ui.screen<3?"pm_bed":danger?"pm_danger":"pm_lane"):"";
    static int lastVolume=-1;
    if(g_music!=bed||lastVolume!=ui.music*ui.master){
      lastVolume=ui.music*ui.master;
      g_sfx.loop("music",g_music=bed,-21.f+20.f*std::log10(std::max(1,lastVolume)*.0001f));
    }
  }
  if (g_game.platform_fight) {
    static bool loaded_audio = false;
    if (!loaded_audio) {
      auto cues = read_json(res_path("res://assets/games/smash_bros_ultimate/audio/sounds.json"));
      if (cues.is_object()) g_sfx._sounds.update(cues);
      loaded_audio = true;
    }
    const auto& fight = *g_game.platform_fight;
    const std::string bed = fight.on("audio") && fight.screen != PlatformFight::Screen::Title
           ? "platform_fighter_" + fight.arenas[fight.arena].id + "_bed" : "";
    if (g_music != bed) g_sfx.loop("music",g_music=bed,-20);
    static int last_shake = 0;
    if (fight.shake > last_shake && fight.on("rumble") && h.pad && !g_game.ai && !fight.reduce_motion)
      worker_post("rumble",fight.shake > 2 ? "strong" : "light");
    last_shake = fight.shake;
  }
  if (g_game.floodworks) {
    static bool loaded_audio = false;
    if (!loaded_audio) {
      const auto cues = read_json(res_path("res://assets/games/hollow_knight/audio/sounds.json"));
      if (cues.is_object()) { g_sfx._sounds.update(cues); loaded_audio = true; }
    }
    const auto& circuit = *g_game.floodworks;
    const int district = circuit.current().district;
    const bool ending = circuit.page == Floodworks::Page::Credits;
    const bool title = circuit.page == Floodworks::Page::Title || circuit.page == Floodworks::Page::NewGame ||
                       circuit.page == Floodworks::Page::Continue;
    const std::string bed = !circuit.on("audio") || title ? "" : ending ? "floodworks_ending_"+circuit.route :
        "floodworks_district_"+std::string(district<10?"0":"")+std::to_string(district);
    if (g_music != bed) g_sfx.loop("music",g_music=bed,-23);
  }
  if (!g_game.doomer_hud() && g_game.rec.contains("music_by")) // "music_by": the title, a danger, a match's moment (Game::music_now) swap the loop
    if (std::string m = g_game.music_now(); m != g_music) g_sfx.loop("music", g_music = m, -24.0f);
  if (float v = g_game.options.value("volume", 1.0f); v != Sfx::master) g_sfx.set_master(v), worker_post("volume", std::to_string(v)); // the pause menu's VOLUME: this worker's sounds and the room's
  if (!g_game.doomer_hud()) watch(dt, in, h);
  if (g_ed.on) return ed_frame(dt, in); // the level editor: the game stands still
  bool focused = h.focused, typing = h.typing;
  if (g_mouse_look && ((!focused && g_focused) || (typing && !g_typing))) mouse(false); // the window lost focus, a prompt box took the cursor
  if (g_game.box && focused && !g_focused) g_game.box->_mouse_sync(true); // sandbox.gd: alt-tab back into the window
  if (g_game.doomer_hud() && ((!focused && g_focused) || (typing && !g_typing)))
    g_game.doomer_pause(true);
  g_focused = focused, g_typing = typing;
  if (g_game.doomer_hud() && focused && !typing) {
    const auto down = [&](int key) { return in.keys[key] ? 1.f : 0.f; };
    g_game.doomer_input({down(SDL_SCANCODE_D)-down(SDL_SCANCODE_A),
                         down(SDL_SCANCODE_W)-down(SDL_SCANCODE_S)},
                        in.keys[SDL_SCANCODE_SPACE], (in.mouse_buttons & 1) != 0,
                        in.keys[SDL_SCANCODE_R]);
  }
  static uint32_t held; // the sandbox's mine and use buttons, pressed and let go (SDL: left 1, right 4)
  if (g_game.box && !g_game.ai && !typing)
    for (auto [bit, button] : {std::pair{1u, 1}, std::pair{4u, 2}})
      if ((in.mouse_buttons & bit) != (held & bit)) box_input({0, button, (in.mouse_buttons & bit) != 0});
  held = in.mouse_buttons;
  if (g_game.arena && !g_game.cursor) g_game.arena->swing = (in.mouse_buttons & 1) != 0; // the walking sim's hit (combat.cpp reads it only for the human)
  if (g_game.xh) g_game.xh->mouse_ads = (in.mouse_buttons & 4) != 0; // the right button looks down the sights (extras_h "ads")
  if (g_game.orbit) g_game.orbit->buttons = in.mouse_buttons; // aim (right) and lock-on (middle), orbit.h
  if (g_game.top) g_game.top->pointer = {in.mouse_x, in.mouse_y}, g_game.top->buttons = in.mouse_buttons, g_game.top->w = kWidth, g_game.top->h = kHeight; // mouse aim, click-to-move (top_down.h)
  g_game.typing = typing, g_game.keys = in.keys, g_game.pad = h.pad;
  if (g_game.moba) PM::pointer(g_game,in,focused && !typing,dt);
  PlatformFight::pointer(g_game, in, focused && !typing);
  Floodworks::pointer(g_game, in, focused && !typing);
  // the input notice, once a load, for a human player; here, not in physics(), so sims and check pictures never show it
  if (g_game.state == "play" && !g_game.input_noted) g_game.input_noted = true, g_game.input_note_t = g_game.ai || !g_game.rec.value("show_input_notice", false) ? 0.0f : 5.0f;
  g_game.input_note_t = std::max(0.0f, g_game.input_note_t - dt);
  if (g_game.relay) g_game.relay->buttons = g_mouse_look && focused ? in.mouse_buttons : 0;
  if (g_game.cursor) Cursor::input(g_game, {in.mouse_x, in.mouse_y}, in.mouse_buttons, dt, kWidth, kHeight); // the free cursor: pan, turn, clicks
  Map::input(g_game, {in.mouse_x, in.mouse_y}, in.mouse_buttons, kWidth, kHeight); // maps_radar_fog: the map screen's clicks (nothing without a "map")
  // stream.gd _process: the first capture waits for the view, the window's focus and no typing
  if (g_game.state == "title" && g_mouse_look) g_start_capture = true, mouse(false);
  if (g_start_capture && !g_game.ai && g_game.state == "play" && focused && !typing) {
    g_start_capture = false;
    if (!g_game.pause_on && !Ui::wants_mouse(g_game) && !(g_game.box && g_game.box->open)) mouse(g_game.fp);
  }
  static glm::vec3 last_want, stepped_from; // where the player was before the last physics step
  if (!g_paused) {
    g_angle += dt * 1.2f;
    g_acc += dt;
    for (int steps = 0; g_acc >= 1.0f / 60 && steps < 8; steps++) { // Godot's physics: 60 fixed steps a second
      g_acc -= 1.0f / 60;
      glm::vec3 was = stepped_from = g_game.player.position;
      const auto* shooter = g_game.doomer_hud();
      const bool doomer = shooter && shooter->screen == Doomer::Screen::Gameplay &&
                          shooter->activity != Doomer::Activity::Loading;
      if (doomer) g_doomer_audio.begin_step();
      g_game.physics(1.0f / 60);
      if (doomer) g_doomer_audio.end_step();
      float d = glm::length(glm::vec2(g_game.player.position.x - was.x, g_game.player.position.z - was.z));
      if (g_game.state == "play" && d < 5.0f) g_walked += d; // a hand-back jump is not walking
    }
    g_acc = std::min(g_acc, 1.0f / 60);
    glm::vec3 w = glm::sign(g_game.want); // the streamer's hands follow the auto-player's inputs (stream.gd _puppet)
    if (w != last_want) {
      last_want = w;
      char t[32];
      snprintf(t, sizeof t, "%g %g %g", w.x, w.y, w.z);
      worker_post("want", t);
    }
  }
  // 90 pictures a second over 60 steps: the player (and the camera on it) is drawn between its last two steps, then
  // put back where the step left it, so the rules (physics, watch, achievements) never see the drawn place
  glm::vec3 stepped = g_game.player.position;
  if (!g_paused && glm::distance(stepped_from, stepped) < 5.0f) g_game.player.position = glm::mix(stepped_from, stepped, g_acc * 60);
  glm::mat4 cam = camera(g_game);
  if (!g_paused) g_game.process(dt, glm::vec3(cam[3]));
  if (!hud_frame()) draw_scene(h, cam);
  g_game.player.position = stepped;
  // a click on the pause menu or an open sandbox screen (the pointer over the television, in this picture's pixels):
  // left and right as Godot's gui_input gets them, shift held for crafting.gd's shift-click
  static uint32_t buttons;
  const glm::vec2 previous_pointer = g_pointer;
  g_pointer = {in.mouse_x, in.mouse_y}; // worker.cpp has already mapped the pointer back into the native picture
  if (g_game.doomer_hud()) {
    Ui::approved_title_pointer(g_game,g_pointer,kWidth,kHeight,(in.mouse_buttons & 1) != 0,
                               (buttons & 1) != 0,g_pointer != previous_pointer,focused && !typing);
    g_doomer_audio.sync(g_game);
    buttons = in.mouse_buttons;
    return;
  }
  const bool approved_title = Ui::approved_title_pointer(g_game, g_pointer, kWidth, kHeight, (in.mouse_buttons & 1) != 0,
                                                         (buttons & 1) != 0, g_pointer != previous_pointer, focused && !typing && !g_ed.on);
  bool shift = in.keys[SDL_SCANCODE_LSHIFT] || in.keys[SDL_SCANCODE_RSHIFT];
  for (auto [bit, button] : {std::pair{1u, 1}, std::pair{4u, 2}})
    if (!approved_title && !g_game.floodworks && !PlatformFight::owns(g_game) && (in.mouse_buttons & bit) && !(buttons & bit) && !g_game.ai && (g_game.pause_on || (g_game.box && g_game.box->open) || g_game.state == "title" || Ui::wants_mouse(g_game) || Talk::wants_mouse(g_game)))
      hud_click(g_game, g_pointer, kWidth, kHeight, [](const std::string& act) {
        if (act == "AUTO-PLAYER") set_ai(true), mouse(false);
      }, button, shift);
  buttons = in.mouse_buttons;
}

static void post(uint8_t* px, int w, int h) {
  if (builder_preview.active) return;
  if (hud_frame()) return hud_draw(g_game, px, w, h, g_pointer);
  if (!g_ed.on) return g_game.seats ? Seats::hud(g_game, px, w, h, g_pointer, w != kWidth || h != kHeight) : hud_draw(g_game, px, w, h, g_pointer); // seats: each one's share
  for (int d = -6; d <= 6; d++) // the editor: a cross in the middle (the spawn button's aim), no HUD
    for (int k : {(h / 2) * w + w / 2 + d, (h / 2 + d) * w + w / 2}) memset(px + (size_t)k * 4, 255, 3);
}

static bool compose(uint8_t* scene, PictureSize native, PictureSize output, std::vector<uint8_t>& frame) {
  if (g_ed.on || Relay::look(g_game.rec).empty()) return false;
  hud_present(g_game, scene, native, output, frame, g_pointer);
  return true;
}

static float progress(const std::string& area) { // stream.gd progress("game"): the loading screen's own progress
  if (area != "game" || g_game.state != "loading") return -1.0f;
  return std::min(g_game.load_t / Game::LOAD_MIN, g_game.box && !g_game.box->ready_to_show() ? 0.95f : 1.0f); // held short until the block world is made
}

// The self-test's fingerprint of the whole sandbox moment (its live-rebuild state, the player, look, the pause menu):
// the old worker puts it in its saved state, the new one shows it once restored (status box=). Keys sorted: the state
// file's json sorts the stats' keys, which only Godot's dictionary order tells apart.
static uint32_t g_kept;
static uint32_t box_digest() {
  if (!g_game.box) return 0;
  json p = g_game.save();
  std::string s = json::parse(g_game.box->save().dump()).dump() + p["pos"].dump() + p["yaw"].dump() + p["pitch"].dump() + p["pause"].dump() + p["page"].dump();
  uint32_t h = 2166136261u;
  for (unsigned char c : s) h = (h ^ c) * 16777619u;
  return h;
}

static json save() {
  Progress::save_before_leaving(g_game);
  if (g_game.box && g_ed_dirty) ed_scratch_write(*g_game.box); // the editor's last second of changes, for the next worker
  return {{"box", g_game.box ? json::parse(g_game.box->save().dump()) : json()}, {"ed_hold", g_game.box && g_game.box->hold_save}, {"ed_unsaved", g_ed_unsaved}, {"angle", g_angle}, {"game", g_game.rec}, {"play", g_game.save()}, {"paused", g_paused}, {"width", kWidth}, {"height", kHeight},
          {"rng", {std::to_string(g_rng.state), std::to_string(g_rng.inc)}}, {"mouse_look", g_mouse_look}, {"game_only", g_game_only},
          {"start_capture", g_start_capture}, {"walked", g_walked}, {"box_digest", box_digest()}};
}

static void load(const json& j) {
  Json keep = j.contains("box") && j["box"].is_object() ? Json::parse(j["box"].dump()) : Json();
  if (j.contains("game") && j["game"].is_object() && (j["game"] != g_game.rec || keep.is_object())) { // a sandbox is made again from its state
    g_keep = keep.is_object() ? &keep : nullptr;
    show("game", Json::parse(j["game"].dump()));
    g_keep = nullptr;
  }
  commit(); // what was on screen
  g_angle = j.value("angle", 0.0f);
  if (j.contains("play")) g_game.load(j["play"]);
  if (g_game.box && keep.is_object()) g_game.box->load(keep), g_kept = box_digest();
  if (g_game.box && j.value("ed_hold", false)) g_game.box->hold_save = true, g_ed_unsaved = j.value("ed_unsaved", 1); // the editor's unsaved blocks stay out of the save
  if (j.contains("rng")) g_rng.state = std::stoull(j["rng"][0].get<std::string>()), g_rng.inc = std::stoull(j["rng"][1].get<std::string>());
  g_paused = j.value("paused", false) && !in_menu();
  g_game_only = j.value("game_only", false), g_start_capture = j.value("start_capture", false);
  g_walked = j.value("walked", 0.0f);
  mouse(j.value("mouse_look", false));
  worker_post("ai", g_game.ai ? "1 sync" : "0 sync");
  worker_resize(g_ed.on ? kEdW : kWidth, g_ed.on ? kEdH : kHeight);
}

static void status(char* out, size_t n) {
  const Body& b = g_game.player;
  char box[128] = ""; // a block sandbox (the self-test): the restored moment's fingerprint, edited cells, things carried, the screen, the meshes
  if (const Sandbox* x = g_game.box.get()) {
    int edits = 0, items = 0, tris = 0, draws, drawn;
    double ms = 0;
    for (auto& [c, e] : x->vox.edits) edits += (int)e.size();
    for (auto& s : x->inv) items += s.n;
    for (auto& [c, st] : x->vox.mesh_stats) ms = std::max(ms, st.first), tris = std::max(tris, st.second);
    ps1_counts(draws, drawn);
    MobP foe = x->mobs.threat(g_game.player.position, 60.0f); // the self-test's fights: creatures, the realm, the nearest hostile's health, a pet
    int pets = x->mobs.count("tame");
    snprintf(box, sizeof box, " box=%08x edits=%d items=%d sel=%d open=%d mesh=%.1f/%d drawn=%d m=%zu,%s,%.0f,%d", g_kept, edits, items, x->sel, (int)x->open, ms, tris, drawn,
             x->mobs.live.size(), x->realm.here.empty() ? "-" : x->realm.here.c_str(), foe ? foe->hp : -1.0, pets);
  }
  snprintf(out, n, "colour=%.2f,%.2f,%.2f angle=%.3f ai=%d paused=%d state=%s pos=%.2f,%.2f,%.2f yaw=%.3f pitch=%.3f found=%d wins=%d stuck=%d walked=%.1f pause=%d mouse=%d%s level=%s",
           kCubeColour[0], kCubeColour[1], kCubeColour[2], g_angle, (int)g_game.ai, (int)g_paused, g_game.state.c_str(), b.position.x, b.position.y,
           b.position.z, g_game.yaw, g_game.pitch, g_game.discoveries, g_game.wins, g_game.stuck_waits, g_walked, (int)g_game.pause_on, (int)g_mouse_look, box, worker_title.c_str());
  size_t used = strlen(out); // the level editor (stage 5c): on, things in the level, block changes not saved
  snprintf(out + used, n - used, " ed=%d,%zu,%d", (int)g_ed.on, g_game.rec.is_object() && g_game.rec.contains("items") && g_game.rec["items"].is_array() ? g_game.rec["items"].size() : 0, g_ed_unsaved);
}

int sim(int argc, char** argv); // sim.cpp

int main(int argc, char** argv) {
  if (argc > 1 && !strcmp(argv[1], "--sim")) return sim(argc, argv);
  WorldGen::threads = true; // the walking sim's chunks off the render thread, as the block world's
  WorkerScene s{"game", kWidth, kHeight, init, frame, save, load, status, {"game", nullptr}, show, commit, applied, event, pause_game};
  s.post = post, s.progress = progress;
  s.hud_frame = hud_frame;
  s.in_menu = in_menu;
  s.presentation = presentation;
  s.compose = compose;
  return worker_main(argc, argv, s);
}
