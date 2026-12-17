#pragma once
#include "shared.h"
#include "stream_mode.h"
#include <windows.h>
#include <array>
#include <functional>
#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <vector>

struct Worker {
  const char* name;   // "game" / "room": section name, crash report prefix
  const char* target; // cmake target / exe name
  ShmBlock* shm = nullptr;
  std::string shm_name;
  HANDLE proc = nullptr;
  std::string exe;     // numbered run copy in use
  std::string pending; // freshly built copy waiting for the old worker to save and exit
  std::string held;    // an agent's finished build waiting for the worker's free moment (5 minutes at most)
  int build = 0, spawns = 0;
  bool terminating = false;
  bool down = false, loading = false, swapping = false, building = false, build_failed = false, owner_build = false; // owner_build: the running build is the owner's edit
  ULONGLONG spawn_tick = 0, swap_tick = 0, last_crash = 0, held_tick = 0;
  uint64_t fps_frame = 0, shown_frame = 0;
  ULONGLONG fps_tick = 0;
  float fps = 0;
  unsigned tex = 0;
  int tex_w = 0, tex_h = 0;
};

// The main loop holds g_lock while it supervises and draws; the self-test thread takes it to read or command.
extern Worker g_workers[2];
extern std::mutex g_lock;
extern uint64_t g_shell_frames;
extern std::atomic<int> g_selftest_result; // -1 while running, then 0 pass / 1 fail (also ends --shot)
extern std::atomic<bool> g_court_moment;   // ORE_COURT_FAKE=carry/deny reached its picture moment (--shot waits for it)

void send_command(Worker& w, uint32_t cmd, const char* text = "");
void submit_prompt(const std::string& area, const std::string& text); // the latest prompt per area waits for its worker
void box_enter(const std::string& area, const char* text);            // a prompt box's Enter (also the self-test's)
extern std::map<std::string, std::string> g_pending;                  // area -> the prompt waiting for its worker
extern std::map<std::string, std::array<char, 640>> g_box_text;       // what each prompt box holds
// the self-test's window: its focus (-1 the real one, 0 lost, 1 focused) and a prompt box holding the cursor
extern int g_test_focus;
extern bool g_test_typing;
extern std::atomic<float> g_longest_frame_ms; // the shell's longest frame (its own work, not the vsync wait) since the self-test reset it
const char* worker_state_text(const Worker& w);
extern std::atomic<const char*> g_shot; // a thread asks the main loop to save the window as this .png path
void selftest_start(bool editor_only, bool reload_only);
void inject_key(int godot_code, bool typing = false, int scancode = 0); // as if pressed in the window
// the self-test's hands (under g_lock): keys and mouse buttons held over the game (SDL scancodes, SDL button bits), the
// captured mouse moved, an event to the game worker
extern uint8_t g_test_keys[512];
extern uint32_t g_test_buttons;
void inject_look(float dx, float dy);
void inject_event(const std::string& name, const std::string& what);
bool webcam_refresh_finished();
bool webcam_refresh_succeeded();
std::string webcam_refresh_status(const std::string& area); // the job's last status line
std::string webcam_requests();                             // requests.json of the library in use (judged marks)
void shot_start(const std::string& dir, bool studio, bool usage, bool portal_ui, bool customise, bool webcam_refresh,
                bool menus, bool tips, bool stream_modes);
extern StreamMode g_stream_mode;        // Studio's top bar: Game engine / Game playing / Hud engine (library/tune.json "stream_mode")
void set_stream_mode(StreamMode mode);  // saved at once; the game worker stops or comes back on the next frame
// The shell's look: a folder in assets/menus/themes/ (README.md there). set_theme saves "theme" in library/tune.json and
// swaps the palette, style, art and font at the next frame start, in both windows.
extern std::string g_theme;
void set_theme(const std::string& id);
std::vector<std::pair<std::string, std::string>> theme_list(); // {folder, "name"}, folders starting with _ left out

// ---------- stage 5a, the editor (shell/editor.cpp; new in Ore Engine) ----------
#include <nlohmann/json.hpp>
#include <vector>
extern std::atomic<unsigned> g_play_window_id, g_editor_window_id;
void editor_stream_tick();
void streamer_customiser(bool open);
bool streamer_customiser_active();
void streamer_customiser_preview_ready(const std::string& reply);
void streamer_customiser_source_ready(const std::string& reply);
constexpr int kEditorW = 1000, kEditorH = 700;                  // the window in the editor: the screen at the top left
extern bool g_editor;                                              // F2 / the Play button: the editor's panels beside the stream screen
extern float g_play_at[2];                                        // the Play button's centre (the self-test clicks it)
extern int g_window_px[2];                                        // the window's size in pixels, last frame
void editor_draw();                                                // the panels and the quick note (in the ImGui frame, under g_lock)
void editor_set_fonts(struct ImFont* code, ImFont* heading);
void editor_area_rect(int i, float x, float y, float w, float h);  // where each worker's picture is drawn (the quick note's area)
extern float g_rect[2][4];                                        // each worker's picture on screen: x, y, w, h
void quick_note(float mx, float my);                               // F3: a note of the area under the pointer
bool over_streamer(float mx, float my);                            // inside the webcam's streamer box (F3 there: a streamer note)
extern std::function<void()> g_in_frame;                           // the self-test's: run once inside the next editor frame (ImGui state)
extern bool g_layout_reset;                                        // Reset layout: the default panel layout made again next frame
// Bug notes: <notes>/open/<area>_<time>.json + .png, written again on every change; fixed ones move to <notes>/fixed/.
// Areas: game (the television's frame), room and streamer (both the webcam's frame; each note has the other's prompt too).
extern std::string g_meme_dir;
int meme_count();
void meme_play(int at);
void draw_meme_page();
const char* meme_pose(int at);
extern std::string g_notes_dir;                                   // engine/notes (a test run: its scratch library's notes/)
struct Note { std::string path, text; nlohmann::ordered_json j; }; // the note being written (path "" = none)
extern Note g_note;
std::string note_start(const std::string& area);                   // a new note: the area's picture, prompt and time, saved now
bool note_set_text(const std::string& text);                       // the open note's text, written to disk at once
std::vector<std::string> notes_list(const char* folder);           // "open" / "fixed"
bool note_fixed(const std::string& path);
extern bool g_auto_generation;
extern std::string g_studio_mechanic;
inline constexpr int agent_stopped_code = 0x53544f50;
HANDLE start_agent(const char* const* args);
bool agent_finished(HANDLE process, int& code);
void tick_note_repair(bool auto_start);
bool note_repair_active();
std::string active_repair_note();
// The code editor: .cpp / .h files under engine/core, engine/game and engine/room only.
bool code_allowed(const std::string& path);
struct Code { std::string path, text, saved, msg; int jump = 0, mark = 0, cursor = -1; }; // jump: scroll to that line once; mark: the line shown red; cursor: the text cursor goes to that byte once
extern Code g_code;
bool code_open(const std::string& path);
bool code_save(); // the watcher sees the new file and the live rebuild starts
struct BuildError { std::string file; int line; std::string text; };
struct BuildResult { bool done = false, ok = false; std::string at; std::vector<BuildError> errors; };
extern BuildResult g_build_result[2]; // the last build of each worker, read from its build log
void editor_build_done(int worker, bool ok);
bool code_jump(const BuildError& e);

// ---------- stage 5b: prompt lists and the prompt simulator (shell/editor.cpp; the rules are core/explain.cpp) ----------
extern std::string g_editor_focus;                                                    // a panel to bring to the front once (the self-test's pictures)
std::vector<std::string> prompt_list(const std::string& area, const std::string& search); // the record keys the Prompts panel lists
void prompt_load(const std::string& area, const std::string& key);                   // into that area, as if typed in its box
struct RecordEdit { std::string area, key, text, msg; nlohmann::ordered_json rec; }; // the record open in the Prompts panel (key "" = none)
extern RecordEdit g_rec;
bool record_open(const std::string& area, const std::string& key);
bool record_save(); // g_rec.text (the JSON the form keeps in step) into prompts.json
struct Sim { std::string area = "streamer", text, msg, word, meaning; nlohmann::ordered_json result; }; // word: the one being remapped
extern Sim g_sim;
void sim_set(const std::string& area, const std::string& text); // simulate now (Lib::explain, nothing written)
void sim_try();                                                  // Try it: the prompt into its box
std::string sim_save_record();                                   // the result saved as a record under its prompt
std::string sim_save_word(const std::string& word, const std::string& meaning_json); // the word's meaning into the library's word list

// ---------- stage 5c: the level editor (shell/editor.cpp; the edit view runs in the worker, core/level_edit.cpp) ----------
// The worker that owns the room, the level or the block world draws its edit view into its own frame (a crash takes only
// that area down); the shell keeps the edited record, its undo and its save, and shows the panels.
#include "level_edit.h"
struct LevelEdit {
  int worker = -1;              // 0 game, 1 room: in edit mode (-1 none)
  bool ready = false;           // the worker has answered with what it shows
  std::string mode, area, key;  // mode: room / level / world; area and key: the record in prompts.json
  std::string msg, world, save_path;
  nlohmann::json rec, orig;     // the record being edited, and as it was last saved (or opened)
  EdHistory hist;
  int sel = -1, spawns = 0;
  float cam[5] = {}, drop[3] = {}; // the edit camera (x y z yaw pitch), and where a new thing goes
  int placement = 0, target_item = -1;
  unsigned target_request = 0;
  float grid_layer = 0, block_size[3] = {1, 1, 1};
  EdProjection projection = EdProjection::Perspective;
  int plan_tool = 0;
  std::string placement_asset;
  std::vector<std::string> blocks; // the block world's blocks
  std::string block = "stone", tool = "place";
  bool send = false;            // the record is due to the worker (a drag sends it at most every 80 ms)
  bool leave_play = false;
  ULONGLONG sent = 0;
};
extern LevelEdit g_lvl;
void post_event(Worker& w, const std::string& name, const std::string& what); // into a worker's inbox (main.cpp)
void editor_event(int worker, const std::string& name, const std::string& what); // a worker's ed_ event, from route_events
bool lvl_enter(int worker);                  // edit mode in that worker (the game: its level, or its block world)
void lvl_leave(bool play = false);           // back to normal play; play: the player where the camera is
bool lvl_dirty();                            // record changes not saved
int lvl_unsaved_blocks();                    // the block world's changes not saved
void lvl_select(int i);
bool lvl_change(const std::function<bool(nlohmann::json&)>& f); // one change, one undo step, at once in the worker
bool lvl_undo();
bool lvl_redo();
std::string lvl_save();                      // the record into prompts.json: read again, only the edited fields put in, written beside and moved over
void lvl_discard();                          // the record back as last saved (the block world: made again from its save)
void lvl_click(float px, float py);          // a click on the edit view, in the worker's pixels
void lvl_view_controls();
void lvl_plan_click(float px, float py, int width, int height);
void lvl_frame();                            // the camera looks at the selected thing
void lvl_world(const std::string& name, const std::string& what = ""); // a block-world command to the game worker
void lvl_regen(int seed);                    // the block world made from a new seed (unsaved)
std::string lvl_world_save(bool confirmed);  // the block world (and a new seed) saved as the game saves it; never without the panel's confirm
