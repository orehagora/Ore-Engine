#include "worker.h"
#include "crash.h"
#include "gl.h"
#include "log.h"
#include "sfx.h"
#include "world.h"
#include <windows.h>
#include <SDL3/SDL.h>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <cstring>
#include <fstream>
#include <string>
#include <thread>

static Boxes g_boxes;
static ShmBlock* g_shm;
static Target g_target;
static int g_w, g_h;
Boxes& worker_boxes() { return g_boxes; }
ShmHeader& worker_shm() { return g_shm->h; }

static void copy_to(char* out, size_t n, const std::string& s) { // cut at a whole UTF-8 character
  size_t k = std::min(s.size(), n - 1);
  while (k > 0 && k < s.size() && (s[k] & 0xC0) == 0x80) k--;
  memcpy(out, s.data(), k), out[k] = 0;
}

void worker_post(const std::string& name, const std::string& what) {
  ShmEvents& r = g_shm->h.to_shell;
  ShmEvent& e = r.e[r.head % kShmEvents];
  copy_to(e.name, sizeof e.name, name), copy_to(e.what, sizeof e.what, what);
  std::atomic_thread_fence(std::memory_order_release); // the shell must see the event before the new head
  r.head++;
}

void worker_status(const std::string& text) {
  copy_to(g_shm->h.screen_status, sizeof g_shm->h.screen_status, text);
  g_shm->h.screen_status_at = GetTickCount64();
}

// The picture comes back on a thread of its own, its GL context shared with the render thread's: each frame the render
// thread copies its picture into a free texture of a ring (on the GPU, no wait) behind a fence, and the read thread waits
// for the fence and reads it back (into a pixel buffer, see below). The driver's waits block that thread only.
namespace {
struct ReadbackSlot { GLuint tex = 0, pbo = 0; size_t pbo_n = 0; int w = 0, h = 0, state = 0; GLsync fence = nullptr; uint64_t n = 0; std::vector<uint8_t> px; }; // state: 0 free, 1 to read, 2 read, 3 on screen
struct Reader { std::mutex m; std::condition_variable cv; ReadbackSlot slot[3]; uint64_t n = 0; bool stop = false; HANDLE thread = nullptr; };
}
static Reader* g_rd; // never freed: the thread may be inside a read while the process exits

static void reader_start() {
  g_rd = new Reader;
  SDL_Window* win = SDL_GL_GetCurrentWindow();
  SDL_GLContext own = SDL_GL_GetCurrentContext();
  SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 1);
  SDL_GLContext ctx = SDL_GL_CreateContext(win); // current on this thread until given back below
  SDL_GL_MakeCurrent(win, own);
  if (!ctx) return log_line("read-back context failed: %s", SDL_GetError());
  std::thread t([win, ctx] {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL); // as the render thread: its picture is due next frame
    SDL_GL_MakeCurrent(win, ctx);
    GLuint fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    for (;;) {
      ReadbackSlot* s = nullptr;
      {
        std::unique_lock l(g_rd->m);
        g_rd->cv.wait(l, [&] {
          for (ReadbackSlot& x : g_rd->slot)
            if (x.state == 1 && (!s || x.n < s->n)) s = &x;
          return s != nullptr || g_rd->stop;
        });
      }
      if (!s) break;
      while (glClientWaitSync(s->fence, 0, 100'000'000) == GL_TIMEOUT_EXPIRED) {}
      glDeleteSync(s->fence);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s->tex, 0);
      size_t n = (size_t)s->w * s->h * 4;
      s->px.resize(n);
      // Into a pixel buffer, then a wait on a fence: a glReadPixels into memory waits for the GPU inside the driver's
      // lock for the shared contexts, and the render thread's glFenceSync waited there (measured: up to 100 ms).
      if (!s->pbo) glGenBuffers(1, &s->pbo);
      glBindBuffer(GL_PIXEL_PACK_BUFFER, s->pbo);
      if (s->pbo_n != n) glBufferData(GL_PIXEL_PACK_BUFFER, n, nullptr, GL_STREAM_READ), s->pbo_n = n;
      glReadPixels(0, 0, s->w, s->h, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
      GLsync done = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
      glFlush();
      while (glClientWaitSync(done, 0, 100'000'000) == GL_TIMEOUT_EXPIRED) {}
      glDeleteSync(done);
      if (void* p = glMapBufferRange(GL_PIXEL_PACK_BUFFER, 0, n, GL_MAP_READ_BIT)) memcpy(s->px.data(), p, n), glUnmapBuffer(GL_PIXEL_PACK_BUFFER);
      glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
      std::lock_guard l(g_rd->m);
      s->state = 2;
    }
    glDeleteFramebuffers(1, &fbo);
    SDL_GL_MakeCurrent(win, nullptr);
    SDL_GL_DestroyContext(ctx);
  });
  DuplicateHandle(GetCurrentProcess(), t.native_handle(), GetCurrentProcess(), &g_rd->thread, SYNCHRONIZE, FALSE, 0);
  t.detach();
}

// The frame just drawn goes to the read thread (none free: this one is skipped); returns the newest picture it has read
// back (the render thread's until the next call), or null.
static ReadbackSlot* read_back() {
  ReadbackSlot *got = nullptr, *to = nullptr;
  {
    std::lock_guard l(g_rd->m);
    for (ReadbackSlot& x : g_rd->slot) {
      if (x.state == 3) x.state = 0; // the last picture shown is done with
      if (x.state == 2 && (!got || x.n > got->n)) got = &x;
    }
    for (ReadbackSlot& x : g_rd->slot) {
      if (x.state == 2 && &x != got) x.state = 0; // older than the one shown
      if (x.state == 0 && !to) to = &x;
    }
    if (got) got->state = 3;
  }
  if (!to) return got;
  FrameTime t(FP_READ, "the picture copied for the read thread");
  if (to->w != g_w || to->h != g_h) { // a new texture: the read thread keeps the old one attached until its next read
    glDeleteTextures(1, &to->tex), glGenTextures(1, &to->tex);
    glBindTexture(GL_TEXTURE_2D, to->tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_w, g_h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    to->w = g_w, to->h = g_h;
  } else glBindTexture(GL_TEXTURE_2D, to->tex);
  glBindFramebuffer(GL_READ_FRAMEBUFFER, g_target.fbo);
  glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, g_w, g_h);
  glBindTexture(GL_TEXTURE_2D, 0);
  to->fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
  glFlush(); // the read thread's context waits on the fence: it must reach the GPU
  {
    std::lock_guard l(g_rd->m);
    to->n = ++g_rd->n, to->state = 1;
  }
  g_rd->cv.notify_one();
  return got;
}

void worker_resize(int w, int h) {
  if (w == g_w && h == g_h) return;
  glDeleteFramebuffers(1, &g_target.fbo), glDeleteTextures(1, &g_target.tex), glDeleteRenderbuffers(1, &g_target.depth);
  g_target = target_create(w, h);
  g_w = w, g_h = h;
}

__declspec(noinline) void debug_crash_now() {
  log_line("debug crash requested");
  *(volatile int*)nullptr = 1;
}

__declspec(noinline) void debug_hang_now() {
  log_line("debug hang requested");
  for (volatile int spin = 0;; spin = spin + 1) {}
}

// A prompt builds on a thread of its own (stream.gd's apply/_show, or a Claude answer arriving); the render thread
// keeps presenting the old picture, makes the promised GL objects a few milliseconds a frame, and puts the new
// record on screen (commit) once they all exist.
static std::thread g_job;
static std::atomic<bool> g_job_done{true};
static bool g_job_on;
static std::string g_job_area, g_job_status;
static std::map<std::string, ULONGLONG> g_ring_t0; // area -> when its build started (the loading ring)
constexpr ULONGLONG RING_MIN = 300; // stream.gd: ms a ring runs at least, so it can be seen
bool worker_busy() { return g_job_on; }
static const WorkerScene* g_scene;

static void job_start(const std::string& area, std::function<std::string()> f) {
  g_job_on = true, g_job_done = false, g_job_area = area;
  if (!area.empty()) g_ring_t0[area] = GetTickCount64();
  g_job = std::thread([f] {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL); // a build must never take time from the frame
    g_job_status = f();
    g_job_done = true;
  });
}

bool worker_show(const Json& rec, const char* area) {
  if (g_job_on || !g_scene) return false;
  const WorkerScene* s = g_scene;
  job_start("", [s, rec, area = std::string(area ? area : s->areas[0])] { return s->show(area, rec); }); // no loading ring or prompt sound
  return true;
}

// true once the job is over and its record is on screen; wait = finish it now (a save or a crash test)
static bool job_finish(const WorkerScene& s, bool wait) {
  if (!g_job_on) return true;
  if (!wait && !g_job_done) return gl_upload(4.0), false;
  if (g_job.joinable()) g_job.join(); // a build whose GL objects take more than one frame's slice comes back here, joined
  if (!gl_upload(wait ? 1e9 : 4.0)) return false;
  s.commit();
  g_job_on = false;
  if (!g_job_area.empty() && s.applied) s.applied(g_job_area, g_job_status);
  return true;
}

// stream.gd's frame-rate watchdog, on this worker's own frames: two seconds in a row under tune.json min_fps (after
// the first six) pause the game and add an entry to library/perf_log.json.
double tune_min_fps() { // library/tune.json min_fps, read again when the file changes (looked at once a second)
  static double v = 58;
  static std::filesystem::file_time_type stamp;
  static ULONGLONG t;
  if (t && GetTickCount64() - t < 1000) return v;
  t = GetTickCount64();
  std::string p = Lib::path_of(Lib::_at("res://library/tune.json", false));
  std::error_code ec;
  auto now = std::filesystem::last_write_time(p, ec);
  if (!ec && now != stamp) {
    stamp = now;
    nlohmann::json j = read_json(p);
    if (j.is_object() && j.contains("min_fps") && j["min_fps"].is_number()) v = j["min_fps"].get<double>();
  }
  return v;
}

bool Watchdog::tick(float dt, double min_fps, uint64_t ms) {
  frames++, t += dt;
  if (t < 1.0f) return false;
  fps = (int)(frames / t);
  frames = 0, t = 0;
  low = fps < min_fps && ms > 6000 ? low + 1 : 0;
  return low == 2;
}

void perf_log(int fps, const std::string& title, const char* worker, const char* during) {
  int draws, tris;
  ps1_counts(draws, tris);
  Json entries = Lib::read("res://library/perf_log.json", Json::array());
  entries.push_back({{"time", datetime_now()}, {"fps", fps}, {"game", title}, {"draw_calls", draws}, {"triangles", tris}, {"worker", worker}});
  if (during) entries.back()["while"] = during;
  Lib::write("res://library/perf_log.json", entries);
}

static void watchdog(const WorkerScene& s, float dt, const std::string& title) {
  static Watchdog dog;
  static bool due;
  static bool was_menu;
  static ULONGLONG built; // when the shell's build flag was last seen set
  const bool menu = s.in_menu && s.in_menu();
  if (menu != was_menu) {
    dog = {};
    due = false;
    was_menu = menu;
  }
  if (g_shm->h.building) built = GetTickCount64();
  due |= dog.tick(dt, menu ? 30.0 : tune_min_fps(), SDL_GetTicks());
  if (!due || g_job_on) return; // the library is the build thread's while a prompt builds
  due = false;
  // A background compile takes the CPU the live rebuild needs: a dip while it runs (and 2 s after) is logged, not a pause.
  if (built && GetTickCount64() - built < 2000) {
    perf_log(dog.fps, title, s.section, "building");
    log_line("frame rate drop while building: %d fps (logged, game not paused)", dog.fps);
    return;
  }
  if (menu) {
    perf_log(dog.fps, title, s.section, "menu/loading");
    log_line("frame rate drop in menu/loading: %d fps (logged, game not paused)", dog.fps);
    return;
  }
  s.pause();
  char text[160];
  snprintf(text, sizeof text, "FRAME RATE DROP (%d fps): game paused, see library/perf_log.json", dog.fps);
  worker_status(text);
  perf_log(dog.fps, title, s.section);
  log_line("frame rate drop: %d fps", dog.fps);
}

std::string worker_title;

bool worker_gl(const char* name) {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_Window* win = SDL_CreateWindow(name, 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
  SDL_GLContext ctx = win ? SDL_GL_CreateContext(win) : nullptr;
  if (!ctx || !gl_load()) {
    log_line("GL init failed: %s", SDL_GetError());
    return false;
  }
  SDL_GL_SetSwapInterval(0);
  return true;
}

static std::map<std::string, std::string> g_shown;
static ReadbackSlot g_local_picture;
static std::vector<uint8_t> g_expanded;
constexpr uint64_t kPeriod = 1'000'000'000 / 90;

int worker_start(WorkerRun& r, const WorkerScene& s) {
  const bool resumed = r.window;
  std::string shm_name, restore = r.restore;
  int build = 0;
  for (int i = 1; i + 1 < r.argc; i++) {
    if (!strcmp(r.argv[i], "--shm")) shm_name = r.argv[++i];
    else if (!strcmp(r.argv[i], "--build")) build = atoi(r.argv[++i]);
    else if (!strcmp(r.argv[i], "--restore") && !resumed) restore = r.argv[++i];
  }
  for (int i = 1; i < r.argc; i++) g_boxes.live |= !strcmp(r.argv[i], "--live"); // a real play: only then may Claude be asked
  g_boxes.headless = false; // stream.gd in a window: "; Ask Claude is OFF" goes on the status line
  g_boxes.show = s.show;
  if (const char* lib = getenv("STREAM_LIBRARY"); lib && *lib) Lib::set_root(lib); // a test's or shot's scratch copy
  log_init(s.section);
  crash_install(s.section, build);
  log_line("%s worker start, build %d, shm %s", s.section, build, shm_name.c_str());
  // Measured (engine/judging/port_status.md has the pass): after the fixes, the frames still over 20 ms had the thread's
  // CPU time far under the wall time, mostly a frame's wait woken late with no compile running: other programs'
  // threads held the core (on this PC Chrome and Discord run above normal). So this render thread, not the process and
  // never realtime, runs above normal.
  SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
  // Still woken 10-40 ms late while other programs' compiles filled the cores, and the GL driver's own threads
  // (nvoglv64.dll) run at normal: the whole worker one class up (never realtime; the shell stays normal). port_status.md
  SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS);
  log_line("library %s: %zu areas in prompts.json", Lib::ROOT.c_str(), Lib::read_ref(Lib::PROMPTS, Json::object()).size());

  if (resumed) g_shm = (ShmBlock*)r.shm;
  else {
    HANDLE map = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, shm_name.c_str());
    g_shm = map ? (ShmBlock*)MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(ShmBlock)) : nullptr;
    r.shm = g_shm;
  }
  if (!g_shm || g_shm->h.magic != kShmMagic || g_shm->h.version != kShmVersion || s.width * s.height > kShmMaxPixels) {
    log_line("bad shared memory block");
    return 2;
  }
  ShmHeader& h = g_shm->h;
  g_scene = &s;

  if (resumed) {
    SDL_GL_MakeCurrent((SDL_Window*)r.window, (SDL_GLContext)r.gl);
    if (!gl_load()) return 2;
  } else {
    if (!worker_gl(s.section)) return 2;
    r.window = SDL_GL_GetCurrentWindow(), r.gl = SDL_GL_GetCurrentContext();
  }
  g_target = target_create(g_w = s.width, g_h = s.height);
  reader_start();
  if (!resumed) r.tail = h.from_shell.head; // a restarted worker does not replay old input
  s.init(); // stream.gd _ready: the current prompts, built here on the render thread before the first picture
  world_material();
  s.commit();
  if (!restore.empty()) {
    std::ifstream f(restore);
    nlohmann::json j = nlohmann::json::parse(f, nullptr, false);
    if (j.is_discarded()) log_line("restore: cannot parse %s", restore.c_str());
    else {
      nlohmann::json boxes = j.value("boxes", nlohmann::json::object());
      for (auto& [area, v] : boxes.items())
        g_boxes.status[area] = v.value("status", ""), g_boxes.wanted[area] = v.value("wanted", "");
      if (j.contains("screen_status")) copy_to(h.screen_status, sizeof h.screen_status, j["screen_status"].get<std::string>());
      h.screen_status_at = j.value("screen_status_at", 0ull);
      s.load(j), log_line("restored state from %s", restore.c_str());
    }
  } else { // stream.gd _ready applies game, room, streamer in that order: the last one's line is the one showing
    copy_to(h.screen_status, sizeof h.screen_status, g_boxes.status[s.areas[0]]); // the room worker applies its streamer last
    h.screen_status_at = s.areas[1] ? 3 : 1;
  }
  g_shown.clear(); // area -> status line last copied out
  for (const char* area : s.areas)
    if (area) g_shown[area] = g_boxes.status[area];
  h.width = g_w, h.height = g_h;
  h.state = WS_RUNNING;

  if (!resumed) r.seen_cmd = h.cmd_seq, r.cmd_open = false; // a set-prompt command is acknowledged once its build is on screen
  r.last = SDL_GetTicksNS(), r.next = r.last + kPeriod; // the pictures; the game's rules keep their own 60 fixed steps a second (game/main.cpp)
  return 0;
}

void worker_save(const WorkerScene& s, const char* path) {
  ShmHeader& h = g_shm->h;
  job_finish(s, true);
  g_boxes.withdraw();
  nlohmann::json j = s.save();
  for (const char* area : s.areas)
    if (area) j["boxes"][area] = {{"status", g_boxes.status[area]}, {"wanted", g_boxes.wanted[area]}};
  j["screen_status"] = h.screen_status, j["screen_status_at"] = h.screen_status_at;
  std::ofstream(path) << j.dump(2);
}

bool worker_step(WorkerRun& r, const WorkerScene& s) {
    ShmHeader& h = g_shm->h;
    uint64_t now = SDL_GetTicksNS();
    float dt = (now - r.last) / 1e9f;
    r.last = now;
    h.frame_ms[h.frame % 256] = dt * 1000;
    // the frame that just ended, its wait included: what the self-test's frame times see
    frame_report(dt * 1000.0, g_job_on && h.building ? "a prompt is building; a compile runs" : g_job_on ? "a prompt is building" : h.building ? "a compile runs" : "");
    h.frame_cpu_ms[h.frame % 256] = (float)frame_cpu_ms();
    { // the commands, the shell's events, the build's hand-over
    FrameTime events(FP_EVENTS);
    for (SDL_Event e; SDL_PollEvent(&e);) {}
    // a set prompt is done once its build is on screen, the area's own loading is over and its ring has run RING_MIN
    // (stream.gd _loading: only then may a waiting prompt go in)
    if (job_finish(s, false) && r.cmd_open && !(s.progress && s.progress(g_job_area) >= 0) && GetTickCount64() - g_ring_t0[g_job_area] >= RING_MIN)
      r.cmd_open = false, h.cmd_done = r.seen_cmd;
    if (h.cmd_seq != r.seen_cmd) {
      r.seen_cmd = h.cmd_seq;
      switch (h.cmd) {
      case CMD_SAVE_AND_EXIT: {
        h.state = WS_SAVING;
        worker_save(s, h.cmd_text);
        log_line("state saved to %s, exiting", h.cmd_text);
        r.exit = 0;
        return false;
      }
      case CMD_DEBUG_CRASH: debug_crash_now(); break;
      case CMD_DEBUG_HANG: debug_hang_now(); break;
      case CMD_SET_PROMPT: {
        std::string t = h.cmd_text, area = t.substr(0, t.find('\n')), text = t.find('\n') == std::string::npos ? "" : t.substr(t.find('\n') + 1);
        log_line("prompt %s: %s", area.c_str(), text.c_str());
        if (area == "ask") g_boxes.ask_switch(text == "on");
        else if (area == s.areas[0] || (s.areas[1] && area == s.areas[1])) {
          job_finish(s, true); // a level editor's rebuild still running goes on screen first (one build thread at a time)
          job_start(area, [area, text] { return g_boxes.apply(area, text); });
          r.cmd_open = r.busy = true;
          return true; // acknowledged when the build is on screen
        }
        break;
      }
      }
      h.cmd_done = r.seen_cmd;
    }
    if (!g_job_on && g_boxes.answered()) job_start("", [] { g_boxes.poll(); return std::string(); }); // a Claude answer to show
    for (uint32_t head = h.from_shell.head; r.tail != head; r.tail++) {
      if (head - r.tail > (uint32_t)kShmEvents) r.tail = head - kShmEvents;
      std::atomic_thread_fence(std::memory_order_acquire);
      ShmEvent e = h.from_shell.e[r.tail % kShmEvents];
      if (s.event) s.event(e.name, e.what);
    }
    }
    glBindFramebuffer(GL_FRAMEBUFFER, g_target.fbo);
    glViewport(0, 0, g_w, g_h);
    ShmInput input = h.input;
    if (h.width && h.height && s.presentation) {
      const auto fit = fit_picture({g_w, g_h}, {int(h.width), int(h.height)});
      input.mouse_x = (input.mouse_x - (int(h.width) - fit.w) / 2) * g_w / fit.w;
      input.mouse_y = (input.mouse_y - (int(h.height) - fit.h + 1) / 2) * g_h / fit.h;
    }
    { FrameTime t(FP_SIM); s.frame(dt, input); }
    // the HUD is drawn on the read-back copy, then published at once: the shell reads the pixels whenever, and drawing
    // it in place let the shell show a frame without the HUD (seen in the stage 4b-1 whole-screen picture)
    ReadbackSlot* got = nullptr;
    {
      FrameTime t(FP_READ);
      if (s.hud_frame && s.hud_frame()) {
        g_local_picture.w = g_w, g_local_picture.h = g_h;
        g_local_picture.px.assign((size_t)g_w * g_h * 4, 0);
        got = &g_local_picture;
      } else got = read_back();
    }
    if (got && got->w == g_w && got->h == g_h) {
      PictureSize size{got->w, got->h};
      auto* pixels = &got->px;
      bool composed = false;
      if (s.presentation) {
        auto dst = s.presentation(size.w, size.h);
        if ((dst.w != size.w || dst.h != size.h) && dst.w > 0 && dst.h > 0 &&
            size_t(dst.w) * dst.h <= kShmMaxPixels) {
          if (s.compose) { FrameTime t(FP_HUD); composed = s.compose(pixels->data(), size, dst, g_expanded); }
          if (!composed) expand_scene(pixels->data(), size, dst, g_expanded);
          pixels = &g_expanded;
          size = dst;
        }
      }
      if (s.post && !composed) { FrameTime t(FP_HUD); s.post(pixels->data(), size.w, size.h); }
      FrameTime t(FP_READ, "the copy into shared memory");
      memcpy(g_shm->pixels, pixels->data(), pixels->size());
      h.width = size.w, h.height = size.h;
    }
    s.status(h.status, sizeof h.status);
    copy_to(h.audio, sizeof h.audio, audio_driver());
    for (int i = 0; i < 2; i++) {
      ShmPrompt& p = h.prompts[i];
      const char* area = s.areas[i];
      copy_to(p.area, sizeof p.area, area ? area : "");
      ULONGLONG t0 = area && g_ring_t0.count(area) ? g_ring_t0[area] : 0, ms = GetTickCount64() - t0;
      float ring = t0 && ((g_job_on && g_job_area == area) || ms < RING_MIN) ? std::min(1.0f, ms / (float)RING_MIN) : -1.0f;
      // stream.gd progress("game"): the game's own loading; while its build runs, 0 (busy, and the ring never goes back)
      if (area && s.progress) ring = g_job_on && g_job_area == area ? 0.0f : s.progress(area);
      p.progress = ring; // one write: the shell reads it whenever (two writes showed it the time ring for a moment)
      if (!area || g_job_on) continue; // the build thread owns the boxes meanwhile
      p.generation = !strcmp(area, "game") ? g_boxes.game_generation_phase() : GameGenerationPhase::Idle;
      copy_to(p.current, sizeof p.current, g_boxes.wanted[area]);
      copy_to(p.status, sizeof p.status, g_boxes.status[area]);
      if (g_shown[area] != g_boxes.status[area]) g_shown[area] = g_boxes.status[area], worker_status(g_boxes.status[area]);
    }
    watchdog(s, dt, worker_title);
    h.frame++;
    h.heartbeat = GetTickCount64();

    // 90 pictures a second on a fixed beat; a frame that ran long starts the beat again rather than rushing
    now = SDL_GetTicksNS();
    if (now < r.next) { FrameTime t(FP_SLEEP); SDL_DelayPrecise(r.next - now); }
    r.next = now > r.next + kPeriod ? now + kPeriod : r.next + kPeriod;
    r.busy = g_job_on || g_boxes.asking();
    return true;
}

void worker_stop(WorkerRun& r) {
  if (g_job.joinable()) g_job.join();
  g_job_on = false;
  if (g_rd) {
    { std::lock_guard l(g_rd->m); g_rd->stop = true; }
    g_rd->cv.notify_all();
    if (g_rd->thread) WaitForSingleObject(g_rd->thread, INFINITE), CloseHandle(g_rd->thread);
    for (ReadbackSlot& x : g_rd->slot) glDeleteTextures(1, &x.tex), glDeleteBuffers(1, &x.pbo);
    delete g_rd;
    g_rd = nullptr;
  }
  glDeleteFramebuffers(1, &g_target.fbo), glDeleteTextures(1, &g_target.tex), glDeleteRenderbuffers(1, &g_target.depth);
  g_target = {}, g_w = g_h = 0;
  audio_close();
  log_line("hot reload: stopped and freed the read-back thread and its GL context, the render target, the read-back textures and buffers, "
           "the audio device, the crash handlers and the log thread; left in the GL context: the shader programs, meshes and textures the old code made");
  crash_uninstall();
  log_stop();
}

int worker_main(int argc, char** argv, const WorkerScene& s) {
  WorkerRun r;
  r.argc = argc, r.argv = argv;
  if (int e = worker_start(r, s)) return e;
  while (worker_step(r, s)) {}
  return r.exit;
}
