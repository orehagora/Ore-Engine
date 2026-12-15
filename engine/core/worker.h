#pragma once
#include "boxes.h"
#include "ore_api.h"
#include "shared.h"
#include "worker_run.h"
#include "presentation.h"
#include <cstddef>
#include <nlohmann/json.hpp>

// What a worker program plugs into the shared worker loop (hidden window, GL, shared memory, commands).
struct WorkerScene {
  const char* section;
  int width, height;
  void (*init)();
  void (*frame)(float dt, const ShmInput& in); // update + draw into the bound target
  nlohmann::json (*save)();
  void (*load)(const nlohmann::json& j);
  void (*status)(char* out, size_t n);
  const char* areas[2]; // its prompt boxes ("streamer", "room" / "game", nullptr)
  // A record on screen, step 1, off the render thread: reads and builds everything into a staging copy (its GL
  // objects are only promised); returns a note for the status line.
  std::string (*show)(const std::string& area, const Json& rec);
  void (*commit)(); // step 2, on the render thread once the promised GL objects exist: the staged record goes on screen
  void (*applied)(const std::string& area, const std::string& status); // a box's prompt went in (its sound)
  void (*event)(const std::string& name, const std::string& what);      // from the shell's ring
  void (*pause)(); // the frame-rate watchdog stopped the game
  void (*post)(uint8_t* rgba, int w, int h) = nullptr; // after the picture is read back: 2D drawn over it (the game's HUD)
  float (*progress)(const std::string& area) = nullptr; // an area's own loading (0-1, -1 free) once its build is on screen
  bool (*hud_frame)() = nullptr; // the HUD supplies an opaque frame without reading the 3D target
  bool (*in_menu)() = nullptr; // menus and loading use a lower, diagnostic-only frame-rate threshold
  PictureSize (*presentation)(int scene_w, int scene_h) = nullptr;
  bool (*compose)(uint8_t* scene, PictureSize native, PictureSize output, std::vector<uint8_t>& frame) = nullptr;
};

Boxes& worker_boxes(); // the worker's prompt boxes (stream.gd apply, the Ask Claude switch)
ShmHeader& worker_shm();
void worker_post(const std::string& name, const std::string& what); // an event to the shell (copied to the other worker)
void worker_status(const std::string& text); // the stream's status line (_status.text = ...)
void worker_resize(int w, int h);            // a new picture size (the game alone over the window)
bool worker_busy();                          // a prompt is being built
bool worker_show(const Json& rec, const char* area = nullptr); // build an editor record off the render thread (false while one builds)
extern ORE_API std::string worker_title;             // the game on the television (perf_log.json entries)

// stream.gd's frame-rate watchdog, on a worker's own frames: true on the frame that ends the second second in a row
// under min_fps (never in the first six seconds); the worker then pauses the game and calls perf_log.
struct Watchdog {
  int frames = 0, low = 0, fps = 0;
  float t = 0;
  bool tick(float dt, double min_fps, uint64_t ms_since_start);
};
double tune_min_fps(); // library/tune.json min_fps; edits apply within a second
void perf_log(int fps, const std::string& title, const char* worker, const char* during = nullptr); // an entry in library/perf_log.json
bool worker_gl(const char* name); // a hidden window with a GL 3.3 context on this thread (worker_main's; also the game's --sim)

int worker_main(int argc, char** argv, const WorkerScene& s);
int worker_start(WorkerRun& r, const WorkerScene& s);
bool worker_step(WorkerRun& r, const WorkerScene& s);
void worker_save(const WorkerScene& s, const char* path);
void worker_stop(WorkerRun& r);
