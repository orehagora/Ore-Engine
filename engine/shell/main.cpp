// OreEngine.exe: the only visible window. Composites the two workers, supervises them, rebuilds them live.
#include "shell.h"
#include "actor.h"
#include "chrome.h"
#include "theme_file.h"
#include "crash.h"
#include "log.h"
#include "ore_resource.h"
#include "tip_feed.h"
#include "tip_login.h"
#include "truth_voice.h"
#include "commentary.h"
#include "usage_display.h"
#include "agent_court.h"
#include "gl.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>
#include <imgui.h>
#include <imgui_freetype.h>
#include <hb.h>
#include "gd.h"
#include "library.h"
#include "boxes.h"
#include "pad.h"
#include <imgui_internal.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl3.h>
#include <stb_image.h>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>
#include <array>
#include <deque>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <future>
#include <nlohmann/json.hpp>
#include <vector>
#include <map>
#include <set>
#include <thread>
#include <tlhelp32.h>
#include <winternl.h>
#include <shellapi.h>
#include <unordered_set>
namespace fs = std::filesystem;

Worker g_workers[2] = {{"game", "ore_game"}, {"room", "ore_room"}};
std::mutex g_lock;
uint64_t g_shell_frames;
std::atomic<int> g_selftest_result{-1};
std::atomic<bool> g_court_moment{false};
std::atomic<const char*> g_shot{nullptr};
std::atomic<float> g_longest_frame_ms{0};
int g_window_px[2];
std::atomic<unsigned> g_play_window_id{}, g_editor_window_id{};

namespace {
constexpr int kPlayWidth = 1280;
constexpr int kPlayHeight = 720;
constexpr int kCanvasWidth = 1920, kCanvasHeight = 1080;

// Coordinates in the window's drawable are physical pixels. SDL mouse events
// are in window coordinates, so account for both the fit and the pixel density.
struct PlayFit {
  int pixel_w = 0, pixel_h = 0;
  SDL_Rect view{};
  float pixels_per_x = 1, pixels_per_y = 1;

  explicit PlayFit(SDL_Window* window) {
    int w = 0, h = 0;
    SDL_GetWindowSize(window, &w, &h);
    SDL_GetWindowSizeInPixels(window, &pixel_w, &pixel_h);
    if (w <= 0 || h <= 0 || pixel_w <= 0 || pixel_h <= 0) return;
    pixels_per_x = static_cast<float>(pixel_w) / w;
    pixels_per_y = static_cast<float>(pixel_h) / h;
    const double scale = std::min(static_cast<double>(pixel_w) / kPlayWidth,
                                  static_cast<double>(pixel_h) / kPlayHeight);
    view.w = std::clamp(static_cast<int>(std::lround(kPlayWidth * scale)), 1, pixel_w);
    view.h = std::clamp(static_cast<int>(std::lround(kPlayHeight * scale)), 1, pixel_h);
    view.x = (pixel_w - view.w) / 2;
    view.y = (pixel_h - view.h) / 2;
  }

  ImVec2 to_canvas(float x, float y) const {
    if (!view.w || !view.h) return {-FLT_MAX, -FLT_MAX};
    return {(x * pixels_per_x - view.x) * kPlayWidth / view.w,
            (y * pixels_per_y - view.y) * kPlayHeight / view.h};
  }
};

bool on_play_canvas(ImVec2 p) {
  return p.x >= 0 && p.y >= 0 && p.x < kPlayWidth && p.y < kPlayHeight;
}

struct PlayCanvas {
  SDL_Window* window;
  Target target{};
  PFNGLBLITFRAMEBUFFERPROC blit = nullptr;
  int presented_w = 0, presented_h = 0;

  bool init() {
    blit = reinterpret_cast<PFNGLBLITFRAMEBUFFERPROC>(SDL_GL_GetProcAddress("glBlitFramebuffer"));
    if (!blit || !gl_load()) return false;
    target = target_create(kCanvasWidth, kCanvasHeight);
    const bool complete = glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return complete;
  }

  void present(const PlayFit& fit) {
    if (!fit.view.w || !fit.view.h || (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)) return;
    presented_w = fit.pixel_w;
    presented_h = fit.pixel_h;
    const SDL_Rect& r = fit.view;
    const int bottom = fit.pixel_h - r.y - r.h;
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, target.fbo);
    blit(0, 0, kCanvasWidth, kCanvasHeight, r.x, bottom, r.x + r.w, bottom + r.h,
         GL_COLOR_BUFFER_BIT, GL_LINEAR);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
  }

  void destroy() {
    glDeleteFramebuffers(1, &target.fbo);
    glDeleteRenderbuffers(1, &target.depth);
    glDeleteTextures(1, &target.tex);
  }
};

// Windows can hold the event pump inside a live resize. Present the last
// completed frame at the new size until the main loop can draw the next one.
bool SDLCALL refresh_play_canvas(void* data, SDL_Event* event) {
  auto& canvas = *static_cast<PlayCanvas*>(data);
  if (event->type != SDL_EVENT_WINDOW_EXPOSED || event->window.windowID != g_play_window_id ||
      !SDL_IsMainThread() || SDL_GL_GetCurrentWindow() != canvas.window || !canvas.presented_w) return true;
  const PlayFit fit(canvas.window);
  if (fit.view.w && (fit.pixel_w != canvas.presented_w || fit.pixel_h != canvas.presented_h)) {
    canvas.present(fit);
    SDL_GL_SwapWindow(canvas.window);
  }
  return true;
}
}

static void set_window_icon(SDL_Window* window, bool taskbar = false) {
  auto hwnd = static_cast<HWND>(SDL_GetPointerProperty(SDL_GetWindowProperties(window),
                                                       SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
  if (!hwnd) return;
  if (taskbar) {
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, GetWindowLongPtrW(hwnd, GWL_EXSTYLE) | WS_EX_APPWINDOW);
  }
  HINSTANCE instance = GetModuleHandleW(nullptr);
  auto load_icon = [instance](int width, int height) {
    return reinterpret_cast<LPARAM>(LoadImageW(instance, MAKEINTRESOURCEW(IDI_ORE_ENGINE), IMAGE_ICON,
                                               GetSystemMetrics(width), GetSystemMetrics(height), LR_SHARED));
  };
  SendMessageW(hwnd, WM_SETICON, ICON_BIG, load_icon(SM_CXICON, SM_CYICON));
  SendMessageW(hwnd, WM_SETICON, ICON_SMALL, load_icon(SM_CXSMICON, SM_CYSMICON));
}

static HANDLE g_job;
static HANDLE g_build_proc;
static int g_build_worker = -1;
static bool g_need_build[2], g_need_owner[2]; // owner: the build to come holds an owner's edit (swaps in at once)
static int g_focus = -1;
static std::string g_text;
static bool g_automated;      // --selftest / --shot: hidden window, a scratch library, never a real play
static bool g_shot_menus;
static std::string g_library; // the library folder the workers write (STREAM_LIBRARY), read here only to list prompts
bool g_auto_generation;
std::string g_studio_mechanic;
// Opt-in tutorial takes drive the real editor via ImGui input. Keep input
// local to the recording window so the desktop cursor stays with the owner.
static void tutorial_input() {
  if(g_studio_mechanic!="@tutorial") return;
  static auto path=fs::path(ore_path("run"))/("take-"+std::to_string(GetCurrentProcessId())+".txt");
  static float x=32,y=32;
  static bool down=false;
  static ULONGLONG poll=0;
  auto& io=ImGui::GetIO();
  io.MouseDrawCursor=true;
  auto now=GetTickCount64();
  if(now>=poll) {
    poll=now+25;
    std::ifstream f(path);
    if(f) {
      std::string line;
      std::getline(f,line);
      f.close();
      std::error_code ec;
      fs::remove(path,ec);
      if(!ec) {
        float wheel=0;
        int button=0;
        if(line.starts_with("type ")) io.AddInputCharactersUTF8(line.c_str()+5);
        else if(line=="select") {
          io.AddKeyEvent(ImGuiMod_Ctrl,true);
          io.AddKeyEvent(ImGuiKey_A,true);
          io.AddKeyEvent(ImGuiKey_A,false);
          io.AddKeyEvent(ImGuiMod_Ctrl,false);
        } else if(line=="clear") {
          io.AddKeyEvent(ImGuiKey_Backspace,true);
          io.AddKeyEvent(ImGuiKey_Backspace,false);
        } else if(sscanf(line.c_str(),"%f %f %d %f",&x,&y,&button,&wheel)>=3) {
          down=button!=0;
          if(wheel) io.AddMouseWheelEvent(0,wheel);
        }
      }
    }
  }
  io.AddMousePosEvent(x,y);
  io.AddMouseButtonEvent(0,down);
}
static bool g_made_up_chat;
static HANDLE g_agent_job;
static HANDLE g_generation_session;
static HANDLE g_parts_session;
static std::string g_generation_phase_file;
static GameGenerationPhase g_judge_phase = GameGenerationPhase::Idle;
static std::string g_generation_title, g_generation_status, g_asset_request;
static std::vector<court::JobRow> g_session_jobs, g_shared_jobs; // Astra journals: this engine's session; any live Astra
static std::string g_shared_task;
static std::deque<std::string> g_generation_queue;
static ULONGLONG g_generation_retry_at;
static std::string g_goal;
enum class RefreshPhase { Idle, Generating, Published, Loading, Cancelled, Failed };
struct GameRefresh {
  RefreshPhase phase = RefreshPhase::Idle;
  std::string title, key, status, loading_key, save_path, display_prompt;
  ULONGLONG stop_tick = 0, phase_tick = 0;
  bool build_failed = false;
};
static GameRefresh g_refresh;
static bool game_refreshing() { return g_refresh.phase != RefreshPhase::Idle; }
static bool g_clean_room = false, g_open_clips = false;
StreamMode g_stream_mode = StreamMode::GameEngine;
static void refresh_failed(const char* reason) {
  g_refresh.phase = RefreshPhase::Failed;
  g_refresh.status = reason;
  log_line("Refresh game '%s': %s", g_refresh.key.c_str(), reason);
}
static uint32_t g_tail[2]; // each worker's events read so far
std::map<std::string, std::string> g_pending;
static TipFeed g_tip_feed;
static TipVoice g_tip_voice;
static TruthVoice g_truth_voice;
struct TipLine { std::string title, detail, speech, wav; uint64_t deadline = 0; };
static std::unordered_map<std::string, TipLine> g_tip_lines;

static TipLine tip_line(const StreamTip& tip) {
  TipLine line;
  const std::string who = tip.viewer.empty() ? "A viewer" : Lib::censor(tip.viewer);
  line.title = !tip.area.empty() ? "New " + tip.area + " prompt" : tip.reward.empty() ? "New tip" : "New redeem";
  line.detail = tip.reward.empty() ? who + " tipped " + tip.currency + " " + tip.amount : who + " redeemed " + Lib::censor(tip.reward);
  std::string amount = tip.amount;
  if (amount.size() > 3 && amount.ends_with(".00")) amount.resize(amount.size() - 3);
  line.speech = tip.reward.empty() ? who + " tipped " + amount + (tip.currency == "USD" ? " dollars" : " " + tip.currency) : line.detail;
  line.speech += ".";
  if (!tip.area.empty()) {
    const std::string prompt = Lib::censor(tip.prompt);
    line.detail += "\n" + prompt;
    line.speech += " " + line.title + ". " + prompt;
  }
  return line;
}
static TipVoice g_subscription_voice(true);
static Commentary g_commentary;
UsageDisplay g_usage_display; // editor.cpp draws its Usage tab
static bool g_autoplay_speech;
static std::deque<StreamAudience> g_subscriptions;
static std::deque<StreamTip> g_tip_alerts;
struct PaidPrompts {
  std::deque<StreamTip> queue;
  uint32_t sent_command = 0;
  int sent_spawn = 0;
};
static PaidPrompts g_paid_prompts[2];
static std::unordered_set<std::string> g_seen_tips;
static std::string g_tip_title, g_tip_detail;
static ULONGLONG g_tip_until;
std::map<std::string, std::array<char, 640>> g_box_text;
int g_test_focus = -1;
bool g_test_typing;

static std::string state_path(const Worker& w) { return ore_path(std::string("run/") + w.name + "_state.json"); }

void send_command(Worker& w, uint32_t cmd, const char* text) {
  strncpy_s(w.shm->h.cmd_text, text, _TRUNCATE);
  w.shm->h.cmd = cmd;
  std::atomic_thread_fence(std::memory_order_release); // the worker must see cmd/text before the new seq
  w.shm->h.cmd_seq++;
}

const char* worker_state_text(const Worker& w) {
  if (w.building) return "building";
  if (w.swapping || w.loading) return "loading";
  if (w.down) return "crashed: being fixed";
  if (w.build_failed) return "build failed";
  if (!w.proc) return g_stream_mode == StreamMode::JustChilling ? "stopped (Just Chilling)" : "stopped (Hud engine)";
  return "running";
}

// background: below-normal CPU and very low I/O priority, both inherited by the process's children (MSBuild, cl,
// link), so a live rebuild's compile never takes a core or the disk from a worker's frame
static HANDLE start_process(std::string cmd, bool inherit, STARTUPINFOA* si, bool background = false) {
  STARTUPINFOA plain{sizeof plain};
  PROCESS_INFORMATION pi;
  if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, inherit, CREATE_SUSPENDED | CREATE_NO_WINDOW | (background ? BELOW_NORMAL_PRIORITY_CLASS : 0),
                      nullptr, nullptr, si ? si : &plain, &pi)) {
    log_line("cannot start %s (error %lu)", cmd.c_str(), GetLastError());
    return nullptr;
  }
  if (background) {
    using SetInfo = LONG(WINAPI*)(HANDLE, int, void*, ULONG);
    static auto set = (SetInfo)GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtSetInformationProcess");
    ULONG very_low = 0;
    if (!set || set(pi.hProcess, 33 /* ProcessIoPriority */, &very_low, sizeof very_low) < 0) log_line("cannot lower the build's I/O priority");
  }
  AssignProcessToJobObject(g_job, pi.hProcess); // suspended first so no grandchild escapes the job
  ResumeThread(pi.hThread);
  CloseHandle(pi.hThread);
  return pi.hProcess;
}

static bool ensure_agent_job() {
  if (g_agent_job) return true;
  HANDLE job = CreateJobObjectW(nullptr, nullptr);
  if (!job) return false;
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits{};
  limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
  if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof limits)) {
    CloseHandle(job);
    return false;
  }
  g_agent_job = job;
  return true;
}

// Only generation helpers join this job. Assign before resume so their descendants
// are covered even when the launcher exits before a delegated worker.
HANDLE start_agent(const char* const* args) {
  if (!g_auto_generation) return nullptr;
  if (!ensure_agent_job()) return nullptr;
  std::string cmd;
  for (; *args; ++args) {
    if (!cmd.empty()) cmd += ' ';
    cmd += quote_arg(*args);
  }
  const int length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, cmd.c_str(), -1, nullptr, 0);
  std::wstring wide(length, L'\0');
  if (!g_agent_job || !length || !MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, cmd.c_str(), -1, wide.data(), length))
    return nullptr;
  STARTUPINFOW si{sizeof si};
  PROCESS_INFORMATION pi{};
  if (!CreateProcessW(nullptr, wide.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | CREATE_SUSPENDED,
                      nullptr, nullptr, &si, &pi)) return nullptr;
  if (!AssignProcessToJobObject(g_agent_job, pi.hProcess) || ResumeThread(pi.hThread) == DWORD(-1)) {
    TerminateProcess(pi.hProcess, 1);
    CloseHandle(pi.hProcess);
    pi.hProcess = nullptr;
  }
  CloseHandle(pi.hThread);
  return pi.hProcess;
}

bool agent_finished(HANDLE process, int& code) {
  if (WaitForSingleObject(process, 0) != WAIT_OBJECT_0) return false;
  DWORD result = 1;
  GetExitCodeProcess(process, &result);
  code = static_cast<int>(result);
  return true;
}

static void spawn(Worker& w, const std::string& restore) {
  ShmHeader& h = w.shm->h;
  memset(&h, 0, sizeof h);
  h.magic = kShmMagic, h.version = kShmVersion;
  std::string cmd = "\"" + w.exe + "\" --shm " + w.shm_name + " --build " + std::to_string(w.build) + (g_automated ? "" : " --live");
  if (!restore.empty()) cmd += " --restore \"" + restore + "\"";
  w.proc = start_process(cmd, false, nullptr);
  w.down = !w.proc;
  w.loading = !!w.proc;
  w.spawn_tick = w.fps_tick = GetTickCount64();
  w.fps_frame = 0, w.fps = 0; // the frame counter restarts with the worker
  w.shown_frame = 0;
  g_tail[&w - g_workers] = 0;  // and so does its event ring
  w.spawns++;
  log_line("%s: started build %d%s", w.name, w.build, restore.empty() ? "" : " with restored state");
}

// Workers always run from a numbered copy: the linker cannot overwrite a running exe.
// A folder per copy keeps the pdb's file name, so dbghelp finds it next to the exe.
static std::string build_path(const Worker& w) { return ore_path("build/bin/RelWithDebInfo/") + w.target; }
static fs::path worker_copy_root() {
  if (g_studio_mechanic=="@tutorial")
    return fs::path(ore_path("run")) / ("take-workers-"+std::to_string(GetCurrentProcessId()));
  return g_automated ? fs::path(g_library) : fs::path(ore_path("run"));
}

static std::string live_worker_path() { return ore_path("build_live/bin/RelWithDebInfo/ore_game_live.exe"); }
static bool live_worker(const Worker& w) { return &w == &g_workers[0] && w.exe == live_worker_path(); }

static std::string copy_build(Worker& w) {
  if (const char* hot = getenv("ORE_HOT_RELOAD"); &w == &g_workers[0] && hot && *hot && strcmp(hot, "0")) {
    if (fs::exists(live_worker_path())) return w.build++, live_worker_path();
    log_line("game: ORE_HOT_RELOAD is set but %s is missing: the normal ore_game build runs instead (no hot reload)", live_worker_path().c_str());
  }
  std::string bin = build_path(w);
  if(&w==&g_workers[0]) {
    std::error_code ec1,ec2;
    auto staged=fs::last_write_time(bin+".next.exe",ec1);
    auto standard=fs::last_write_time(bin+".exe",ec2);
    if(!ec1 && (ec2 || staged>standard)) bin+=".next";
  }
  fs::path dir = worker_copy_root() / (std::string(w.target) + "_" + std::to_string(w.build + 1));
  std::error_code ec;
  fs::remove_all(dir, ec);
  fs::create_directories(dir, ec);
  fs::copy_file(bin + ".exe", dir / (std::string(w.target) + ".exe"), fs::copy_options::overwrite_existing, ec);
  if (ec) { log_line("%s: cannot copy %s.exe: %s", w.name, bin.c_str(), ec.message().c_str()); return ""; }
  fs::copy_file(bin + ".pdb", dir / (std::string(w.target) + ".pdb"), fs::copy_options::overwrite_existing, ec);
  w.build++;
  return (dir / (std::string(w.target) + ".exe")).string();
}

static void remove_old_copies() {
  std::error_code ec;
  for (auto& e : fs::directory_iterator(worker_copy_root(), ec)) {
    if (!e.is_directory() || e.path().filename().string().rfind("ore_", 0) != 0) continue; // only the numbered worker copies
    bool used = false;
    for (auto& w : g_workers)
      for (const std::string* x : {&w.exe, &w.pending, &w.held}) used |= !x->empty() && fs::path(*x).parent_path() == e.path();
    if (!used) fs::remove_all(e.path(), ec); // fails harmlessly while a dying worker still holds it
  }
}

static void crashed(Worker& w, const char* why) {
  ULONGLONG now = GetTickCount64();
  log_line("%s crashed: %s", w.name, why);
  if (w.last_crash && now - w.last_crash < 10000) {
    w.down = true, w.loading = false, w.fps = 0;
    log_line("%s crashed twice within 10 s: stays down until a new build", w.name);
  } else {
    if (!w.held.empty()) w.exe = w.held, w.held.clear(); // a restart is a loading moment: a held build goes in with it
    spawn(w, ""); // first crash: try to continue
  }
  w.last_crash = now;
}

static void supervise(Worker& w) {
  if (!w.proc) return;
  ULONGLONG now = GetTickCount64();
  if (WaitForSingleObject(w.proc, 0) == WAIT_OBJECT_0) {
    DWORD code = 0;
    GetExitCodeProcess(w.proc, &code);
    CloseHandle(w.proc);
    w.proc = nullptr;
    if (&w == &g_workers[0] && game_refreshing()) {
      w.down = true;
      w.loading = w.swapping = w.terminating = false;
      if (g_refresh.phase == RefreshPhase::Loading) refresh_failed("Updated game worker exited");
    } else if (&w == &g_workers[0] && !stream_game_worker_runs(g_stream_mode)) {
      if (!w.pending.empty()) w.exe = w.pending, w.pending.clear(); // Hud engine: saved and stopped, comes back from its save
      w.loading = w.swapping = w.terminating = false, w.fps = 0;
      log_line("game: stopped for %s (exit code 0x%08lX)", stream_mode_label(g_stream_mode), code);
    } else if (w.swapping) {
      w.swapping = false;
      w.exe = w.pending, w.pending.clear();
      spawn(w, fs::exists(state_path(w)) ? state_path(w) : "");
      remove_old_copies();
    } else {
      char why[64];
      snprintf(why, sizeof why, "exit code 0x%08lX", code);
      crashed(w, w.terminating ? "hang" : why);
      w.terminating = false;
    }
    return;
  }
  if (w.terminating) return;
  ULONGLONG hb = w.shm->h.heartbeat, base = hb ? hb : w.spawn_tick;
  if (&w == &g_workers[0] && g_refresh.stop_tick && game_refreshing()) {
    if (now - g_refresh.stop_tick > 3000) w.terminating = TerminateProcess(w.proc, 1) != 0;
    return;
  }
  if (w.swapping) {
    if (now - w.swap_tick > 3000) TerminateProcess(w.proc, 1); // gave up waiting for the save; next pass starts the new build
  } else if (now > base + (hb ? 2000ULL : 60000ULL)) {
    char head[600];
    snprintf(head, sizeof head, "section: %s\nbuild: %d\nkind: hang\nheartbeat stale for %llu ms, killed by the shell\nlast status: %s\n",
             w.name, w.build, now - base, w.shm->h.status);
    crash_write_report(w.name, head);
    w.terminating = TerminateProcess(w.proc, 1) != 0; // reap on the next signalled poll
    return;
  }
  if (w.loading && w.shm->h.frame > 0 && !w.swapping) {
    w.loading = false;
    if (w.swap_tick) {
      log_line("%s: reloaded in %llu ms (save to first frame)", w.name, now - w.swap_tick);
      w.swap_tick = 0;
    }
  }
  if (now - w.fps_tick >= 1000) {
    w.fps = (w.shm->h.frame - w.fps_frame) * 1000.0f / (now - w.fps_tick);
    w.fps_frame = w.shm->h.frame, w.fps_tick = now;
  }
}

static void start_build(int i) {
  Worker& w = g_workers[i];
  SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE};
  HANDLE f = CreateFileA(ore_path(std::string("build_log/") + w.target + ".txt").c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                         &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  STARTUPINFOA si{sizeof si};
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdOutput = si.hStdError = f;
  const bool live = live_worker(w);
  g_build_proc = start_process("cmake --build \"" + ore_path(live ? "build_live" : "build") + "\" --target " + (live ? "ore_game_guest" : w.target) +
                                   " --config RelWithDebInfo -- " + (g_automated ? "/m:1" : "/m:6") + " /nodeReuse:false",
                               true, &si, true);
  CloseHandle(f);
  g_build_worker = g_build_proc ? i : -1;
  w.building = !!g_build_proc;
  if (i == 0 && game_refreshing() && !g_build_proc) g_refresh.build_failed = true;
  w.owner_build = g_need_owner[i], g_need_owner[i] = false;
  log_line("%s: build started (%s)", w.name, w.owner_build ? "the owner's edit: swaps in at once" : "an outside change: waits for a free moment");
}

static void swap_in(Worker& w, const std::string& exe) {
  w.held.clear(); // a newer build holds every change the held one had
  if (w.swapping) {
    w.pending = exe; // a newer build arrived while the old worker is still saving
  } else if (w.proc) {
    w.pending = exe;
    DeleteFileA(state_path(w).c_str());
    send_command(w, CMD_SAVE_AND_EXIT, state_path(w).c_str());
    w.swapping = w.loading = true;
    w.swap_tick = GetTickCount64();
  } else {
    w.exe = exe, w.last_crash = 0; // a new build brings a downed worker back
    if (&w == &g_workers[0] && !stream_game_worker_runs(g_stream_mode)) return; // Hud engine: the new build waits
    spawn(w, "");
    remove_old_copies();
  }
}

void studio_worker_ready() {
  if(g_studio_mechanic.empty()) return; // Ordinary sessions use the source watcher.
  auto& w=g_workers[0];
  auto next=copy_build(w);
  if(!next.empty()) {
    w.held=next;w.held_tick=GetTickCount64();
    if(g_editor && !w.swapping) swap_in(w,next);
  }
}
static void poll_build() {
  if (g_build_proc && WaitForSingleObject(g_build_proc, 0) == WAIT_OBJECT_0) {
    DWORD code = 1;
    GetExitCodeProcess(g_build_proc, &code);
    CloseHandle(g_build_proc);
    g_build_proc = nullptr;
    Worker& w = g_workers[g_build_worker];
    w.building = false;
    editor_build_done(g_build_worker, code == 0); // the editor's Build panel: ok, or the compiler's errors
    const bool live = live_worker(w);
    std::string exe = code == 0 && !live ? copy_build(w) : "";
    w.build_failed = live ? code != 0 : exe.empty();
    log_line("%s: build %s", w.name, w.build_failed ? "FAILED (old code keeps running)" : live ? "ok (the live worker reloads it by itself)" : "ok");
    if (g_build_worker == 0 && game_refreshing()) {
      g_refresh.build_failed = w.build_failed;
      if (!exe.empty()) w.held = exe;
    } else if (exe.empty()) {
    } else if (!w.owner_build && w.proc) { // owner decision 9: only agent builds wait
      if (w.held.empty()) w.held_tick = GetTickCount64(); // the 5 minutes count from the first build held
      w.held = exe;
      log_line("%s: build held until a free moment", w.name);
    } else {
      swap_in(w, exe);
    }
  }
  for (auto& w : g_workers) // "whenever free" must not mean never: 5 minutes at the latest
    if (!(&w == &g_workers[0] && (game_refreshing() || !stream_game_worker_runs(g_stream_mode))) && !w.held.empty() && !w.swapping &&
        (!w.proc || w.shm->h.free || GetTickCount64() - w.held_tick >= 300000)) {
      log_line("%s: held build goes in (%s)", w.name, !w.proc ? "worker down" : w.shm->h.free ? "free moment" : "held 5 minutes");
      swap_in(w, std::string(w.held));
    }
  for (int i = 0; i < 2 && !g_build_proc; i++) // one build at a time: both targets share the build tree
    if (g_need_build[i]) g_need_build[i] = false, start_build(i);
}

// The owner's own edit (owner decision 9): made with the F2 editor open, or saved from the shell's code editor.
static bool owner_edit(const fs::path& p) {
  if (g_editor || g_lvl.worker >= 0) return true;
  std::error_code ec;
  if (g_code.path.empty() || fs::weakly_canonical(p, ec).string() != g_code.path) return false;
  std::ifstream f(p, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(f), {}) == g_code.saved;
}

static void watch_sources() {
  static std::map<std::string, fs::file_time_type> stamps;
  static int dirty, owner;
  static ULONGLONG scan_tick, dirty_tick;
  static bool scanned;
  ULONGLONG now = GetTickCount64();
  if (now - scan_tick < 250) return;
  scan_tick = now;
  const std::pair<const char*, int> dirs[] = {{"game", 1}, {"room", 2}, {"core", 3}};
  for (auto [dir, mask] : dirs) {
    std::error_code ec;
    for (auto& e : fs::recursive_directory_iterator(ore_path(dir), ec)) {
      auto ext = e.path().extension();
      if (ext != ".cpp" && ext != ".h" && !(mask==1 && (ext==".inc" || ext==".inl"))) continue;
      auto t = fs::last_write_time(e.path(), ec);
      auto& old = stamps[e.path().string()];
      if (old != t) {
        if (scanned) dirty |= mask, owner |= owner_edit(e.path()) ? mask : 0, dirty_tick = now;
        old = t;
      }
    }
  }
  scanned = true;
  if (dirty && now - dirty_tick >= 300) { // debounce: editors write files in several steps
    for (int i = 0; i < 2; i++) g_need_build[i] |= (dirty >> i) & 1, g_need_owner[i] |= (owner >> i) & 1;
    dirty = owner = 0;
  }
}

static void draw_wrench(ImDrawList* dl, ImVec2 c, float s, ImU32 col, ImU32 bg) {
  ImVec2 a(c.x - s * 0.45f, c.y + s * 0.45f), b(c.x + s * 0.25f, c.y - s * 0.25f);
  dl->AddLine(a, b, col, s * 0.2f);
  dl->AddCircleFilled(a, s * 0.12f, col);
  dl->AddCircleFilled(b, s * 0.3f, col);
  dl->AddCircleFilled(ImVec2(b.x + s * 0.2f, b.y - s * 0.2f), s * 0.2f, bg); // the jaw opening
}

// ---------- the stream screen: stream.gd _ui, drawn where and as Godot draws it (engine/tools/godot_screen.gd rects) ----------
struct Rect {
  float x, y, w, h;
  ImVec2 min() const { return {x, y}; }
  ImVec2 max() const { return {x + w, y + h}; }
};
static ImFont *g_pixel, *g_russo, *g_plain; // Lib.font("pixelify"), Lib.font("russo"), ImGui's own (the F1 overlay)
static ImFont* g_chrome_font;
static bool g_debug;                        // F1: the stage 1 test buttons, the worker states, the test cube
static float g_motion[2];                   // mouse movement this frame (the streamer's mouse hand)
static float g_look[2];                     // the captured mouse's movement this frame (mouse look)
static SDL_Gamepad* g_pad;                  // the first connected controller (core/pad.h)
static uint8_t g_raw_pad[22];
static uint8_t g_pad_keys[512];             // its buttons as held keys this frame
static uint32_t g_pad_buttons;              // its right trigger as the left mouse button
uint8_t g_test_keys[512];                   // the self-test's held keys and mouse buttons, added to the game area's input
uint32_t g_test_buttons;

static bool uses_platform_fight_pad(const ShmHeader& header) {
  static std::string last_prompt;
  static bool fighter = false;
  const auto game = std::find_if(std::begin(header.prompts), std::end(header.prompts), [](const ShmPrompt& prompt) {
    return std::string_view(prompt.area) == "game";
  });
  const std::string_view current = game == std::end(header.prompts) ? std::string_view{} : std::string_view(game->current);
  if (current != last_prompt) {
    last_prompt = current;
    fighter = current == Lib::SMASH_BROS_GAME || Lib::saved_game_key(last_prompt) == Lib::SMASH_BROS_GAME;
  }
  return fighter;
}

static ImU32 hex(const char* h, float alpha = 1) { // "rrggbb" or "rrggbbaa"
  unsigned v = (unsigned)strtoul(h, nullptr, 16);
  if (strlen(h) == 8) return IM_COL32(v >> 24, (v >> 16) & 255, (v >> 8) & 255, v & 255);
  return IM_COL32(v >> 16, (v >> 8) & 255, v & 255, (int)(alpha * 255));
}
// A line shaped as Godot's text server shapes it (HarfBuzz, the font's kerning, each advance rounded to a whole
// pixel): each character's pen position, and the width.
struct Shaped { std::vector<std::pair<ImWchar, float>> glyphs; float width = 0; };
static std::map<ImFont*, std::string> g_font_file;
static const Shaped& shape(ImFont* f, float size, const std::string& t) {
  static std::map<std::tuple<ImFont*, int, std::string>, Shaped> cache;
  static std::map<std::pair<ImFont*, int>, hb_font_t*> fonts;
  auto key = std::make_tuple(f, (int)size, t);
  if (auto it = cache.find(key); it != cache.end()) return it->second;
  if (cache.size() > 5000) cache.clear(); // chat brings new lines all the time
  hb_font_t*& font = fonts[{f, (int)size}];
  if (!font) {
    hb_blob_t* blob = hb_blob_create_from_file(g_font_file[f].c_str());
    hb_face_t* face = hb_face_create(blob, 0);
    font = hb_font_create(face);
    hb_font_set_scale(font, (int)size * 64, (int)size * 64);
  }
  hb_buffer_t* b = hb_buffer_create();
  hb_buffer_add_utf8(b, t.c_str(), (int)t.size(), 0, (int)t.size());
  hb_buffer_guess_segment_properties(b);
  hb_shape(font, b, nullptr, 0);
  unsigned n = 0;
  hb_glyph_info_t* info = hb_buffer_get_glyph_infos(b, &n);
  hb_glyph_position_t* pos = hb_buffer_get_glyph_positions(b, &n);
  Shaped& out = cache[key];
  for (unsigned i = 0; i < n; i++) {
    // a ligature (the font's "ff", "fi") is one glyph for several characters: the atlas holds characters, so they
    // are drawn side by side inside it
    size_t end = i + 1 < n ? info[i + 1].cluster : t.size();
    std::u32string c = end > info[i].cluster ? u32(t.substr(info[i].cluster, end - info[i].cluster)) : u32(t.substr(info[i].cluster, 4)).substr(0, 1);
    float x = out.width + roundf(pos[i].x_offset / 64.0f);
    for (char32_t ch : c) out.glyphs.push_back({(ImWchar)ch, x}), x += f->GetFontBaked(size)->GetCharAdvance((ImWchar)ch);
    out.width += roundf(pos[i].x_advance / 64.0f);
  }
  hb_buffer_destroy(b);
  return out;
}
static float text_w(ImFont* f, float size, const std::string& t) { return shape(f, size, t).width; }
// Text with its line top at y (the baseline is the font's ascent below it, in Godot as here).
static void text_at(ImDrawList* dl, ImFont* f, float size, float x, float y, ImU32 col, const std::string& t) {
  for (auto& [c, at] : shape(f, size, t).glyphs) f->RenderChar(dl, size, ImVec2(floorf(x + at), floorf(y)), col, c);
}
// Godot's autowrap (WORD_SMART): breaks at spaces, the space at a break is dropped.
static std::vector<std::string> wrap(ImFont* f, float size, const std::string& t, float width) {
  std::vector<std::string> lines{""};
  for (size_t i = 0; i < t.size();) {
    size_t j = t.find(' ', i);
    std::string word = t.substr(i, j == std::string::npos ? std::string::npos : j - i);
    std::string& line = lines.back();
    if (line != "" && text_w(f, size, line + " " + word) > width) lines.push_back(word);
    else line += (line == "" ? "" : " ") + word;
    if (j == std::string::npos) break;
    i = j + 1;
  }
  return lines;
}

static void shell_text(ImDrawList* dl, float size, float x, float y, ImU32 color, const char* text) {
  dl->AddText(g_chrome_font, size, {x, y}, color, text);
}

static void panel(ImDrawList* dl, Rect r) {
  dl->AddRectFilled(r.min(), r.max(), chrome::panel, 3);
  dl->AddRect(r.min(), r.max(), chrome::edge, 3);
}

// A frame round `view` (the bands between them carry the art); with art only the opening is filled, so nothing shows
// past the art's cut corners. Used for the television, the webcam and the chat.
static void viewport_frame(ImDrawList* dl, Rect frame, Rect view, bool focused) {
  if (chrome::art.bezel == ImTextureID_Invalid) panel(dl, frame);
  else dl->AddRectFilled(view.min(), view.max(), chrome::panel);
  chrome::bezel(dl, frame.min(), frame.max(), view.min(), view.max());
  // Keep the wider corners within the margins around the worker image.
  if (view.x - frame.x >= 16) {
    dl->PushClipRect(frame.min(), {frame.x + frame.w, view.y}, true);
    chrome::corner_facets(dl, frame.min(), frame.max(), 38);
    dl->PopClipRect();
    dl->PushClipRect({frame.x, view.y + view.h}, frame.max(), true);
    chrome::corner_facets(dl, frame.min(), frame.max(), 38);
    dl->PopClipRect();
  }
  if (focused)
    dl->AddLine({view.x, view.y - 1}, {view.x + view.w, view.y - 1}, chrome::rail);
}

int limit_150(ImGuiInputTextCallbackData* d) { // LineEdit.max_length = 150: characters, not bytes
  int n = 0, i = 0;
  for (; i < d->BufTextLen; i++)
    if ((d->Buf[i] & 0xC0) != 0x80 && ++n > 150) break;
  if (i < d->BufTextLen) d->DeleteChars(i, d->BufTextLen - i);
  return 0;
}

static bool line_edit(const char* id, Rect r, char* buf, size_t n, const char* hint) {
  ImGui::SetCursorScreenPos(r.min());
  ImGui::PushFont(g_chrome_font, 17);
  ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(std::round(r.h * .6f), (r.h - ImGui::GetFontSize()) / 2)); // clear of the art's slanted cap
  ImGui::SetNextItemWidth(r.w);
  bool enter = chrome::field([&] {
    return ImGui::InputTextWithHint(id, hint, buf, n, ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackEdit, limit_150);
  });
  if (ImGui::IsItemActive()) ImGui::GetWindowDrawList()->AddRect(r.min(), r.max(), chrome::accent, 5);
  ImGui::PopStyleVar();
  ImGui::PopFont();
  return enter;
}

// The loading ring beside a prompt box: a quiet full ring when free, filling clockwise while the area loads.
static void ring(ImDrawList* dl, ImVec2 at, float p) {
  ImVec2 c(at.x + 9, at.y + 9);
  dl->AddCircle(c, 6, chrome::edge, 24, 1.5f);
  if (p >= 0) {
    dl->PathArcTo(c, 6, -1.5707963f, -1.5707963f + 6.2831853f * std::clamp(p, 0.03f, 1.0f), 24);
    dl->PathStroke(chrome::accent, ImDrawFlags_None, 2.0f);
  } else {
    dl->AddCircleFilled(c, 2, chrome::ready);
  }
}

static std::map<std::string, unsigned> prompt_revision;
static bool queue_platform_fighter_title(const std::string& prompt, bool refresh = false);
void submit_prompt(const std::string& area, const std::string& text) {
  ++prompt_revision[area];
  g_pending[area] = text;
  if (area == "game") queue_platform_fighter_title(text);
}
static void request_game_refresh(bool active_only = false);

static bool queue_generation(const std::string& title);
static void start_webcam_refresh(const std::string& area, const std::string& title, const std::string& current,
                                  const nlohmann::json& corrections = nlohmann::json::array(), bool queued = false, bool retry = false);
// The screen line (court::Lineup): a streamer or room stays tune.json "min_show_s" seconds before the next goes on.
static court::Lineup g_lineup;
static void want_webcam_refresh(const std::string& area, const std::string& title);
static std::atomic<int> g_min_show{60}; // read once a second off the render thread; absent: 60
static std::mutex g_requests_m;
static std::vector<court::Pending> g_requests; // requests.json streamer and room prompts with no record yet
static double now_s() { return GetTickCount64() / 1000.0; }
static std::string room_current(const std::string& area) {
  for (const auto& slot : g_workers[1].shm->h.prompts)
    if (area == slot.area) return slot.current;
  return "";
}
static void show_prompt(const std::string& area, const std::string& text, bool hold = false) { // hold: the court's carry first
  if (area == "game" || g_lineup.offer(area, text, room_current(area), now_s(), g_min_show, hold)) submit_prompt(area, text);
}
static nlohmann::json read_library(const char* name);
unsigned int streamer_thumbnail(const Json& record, const char* slot);
struct NickAsk {
  std::string nick, key, text;
  std::optional<StreamTip> tip;
};
static std::deque<NickAsk> g_nick_asks;
static std::string nick_squeeze(const std::string& text) {
  std::string s = Lib::norm(text);
  return s.erase(std::remove(s.begin(), s.end(), ' '), s.end()), s;
}
static std::string nickname_candidate(const std::string& text) {
  const std::string nick = nick_squeeze(text);
  const Json file = read_library("nicknames.json");
  const Json refused = json_get(json_get(file, "no", Json::object()), nick, Json::array());
  const Json people = json_get(read_library("prompts.json"), "streamer", Json::object());
  const auto allowed = [&](const std::string& key) {
    return people.contains(key) && std::find(refused.begin(), refused.end(), key) == refused.end();
  };
  const Json idea = json_get(json_get(file, "ask", Json::object()), nick);
  if (idea.is_string() && allowed(idea.get<std::string>())) return idea.get<std::string>();
  std::string best;
  if (nick.size() >= 3)
    for (auto it = people.begin(); it != people.end(); ++it) {
      const std::string name = nick_squeeze(it.key());
      if (json_get(it.value(), "by") != "owner" || name.size() < 3 || !allowed(it.key())) continue;
      if ((name.find(nick) != std::string::npos || nick.find(name) != std::string::npos) && name.size() > nick_squeeze(best).size()) best = it.key();
    }
  return best;
}
static bool ask_nickname(const std::string& text, const StreamTip* tip) {
  if (g_automated || Lib::resolve("streamer", text, true)["status"] != "new") return false;
  const std::string key = nickname_candidate(text);
  if (key.empty()) return false;
  g_nick_asks.push_back({nick_squeeze(text), key, text, tip ? std::optional<StreamTip>(*tip) : std::nullopt});
  return true;
}
static void paid_prompt_in(const StreamTip& tip) {
  if (tip.area != "game") g_lineup.shown[tip.area] = now_s();
  g_paid_prompts[tip.area == "game" ? 0 : 1].queue.push_back(tip);
  if (tip.area != "game" && !g_automated && g_auto_generation && Lib::resolve(tip.area, tip.prompt, true)["status"] == "new")
    want_webcam_refresh(tip.area, strip_edges(tip.prompt));
}
void box_enter(const std::string& area, const char* text);
static void answer_nickname(bool yes) {
  const NickAsk ask = g_nick_asks.front();
  g_nick_asks.pop_front();
  Json file = read_library("nicknames.json");
  if (!file.is_object()) file = Json::object();
  if (yes) file["yes"][ask.nick] = ask.key;
  else file["no"][ask.nick].push_back(ask.key);
  if (!write_atomic(g_library + "/nicknames.json", file.dump(2))) g_generation_status = "Could not save nickname";
  if (ask.tip) paid_prompt_in(*ask.tip);
  else box_enter("streamer", ask.text.c_str());
}
struct KingVerdict {
  std::filesystem::path folder;
  nlohmann::json entry;
  unsigned int picture = 0;
  int w = 1, h = 1;
};
static std::vector<KingVerdict> g_king_verdicts;
static bool g_king_open;
static void load_king_verdicts() {
  std::vector<std::filesystem::path> folders;
  std::error_code ec;
  for (const auto& d : std::filesystem::directory_iterator(std::filesystem::path(g_library) / "verdicts", ec))
    if (d.is_directory(ec)) folders.push_back(d.path());
  std::sort(folders.rbegin(), folders.rend());
  if (folders.size() > 8) folders.resize(8);
  std::vector<KingVerdict> next;
  for (const auto& folder : folders) {
    const auto old = std::find_if(g_king_verdicts.begin(), g_king_verdicts.end(), [&](const KingVerdict& v) { return v.folder == folder; });
    KingVerdict v = old != g_king_verdicts.end() ? *old : KingVerdict{folder};
    std::ifstream file(folder / "entry.json");
    v.entry = nlohmann::json::parse(file, nullptr, false);
    if (!v.entry.is_object()) continue;
    if (!v.picture) {
      int channels;
      if (auto* pixels = stbi_load((folder / "judging.png").string().c_str(), &v.w, &v.h, &channels, 4)) {
        glGenTextures(1, &v.picture);
        glBindTexture(GL_TEXTURE_2D, v.picture);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, v.w, v.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
        stbi_image_free(pixels);
      }
    }
    next.push_back(v);
  }
  for (const auto& v : g_king_verdicts)
    if (v.picture && std::none_of(next.begin(), next.end(), [&](const KingVerdict& n) { return n.picture == v.picture; })) glDeleteTextures(1, &v.picture);
  g_king_verdicts = std::move(next);
}
static void draw_king_verdicts(float x, float y, float h) {
  ImGui::SetCursorScreenPos({x, y});
  if (ImGui::InvisibleButton("##king", {64, h})) g_king_open = !g_king_open;
  ImGui::SetItemTooltip("The king's verdicts: click to review them");
  if (!g_king_open) return;
  static uint64_t looked = 0;
  if (GetTickCount64() - looked > 2000) looked = GetTickCount64(), load_king_verdicts();
  std::filesystem::path chosen;
  std::string say;
  ImGui::SetNextWindowSize({530, 600}, ImGuiCond_Appearing);
  if (ImGui::Begin("The king's verdicts", &g_king_open, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoCollapse)) {
    if (g_king_verdicts.empty()) ImGui::TextUnformatted("Nothing judged yet.");
    for (const auto& v : g_king_verdicts) {
      ImGui::PushID(v.folder.string().c_str());
      const bool approved = json_get(v.entry, "verdict") == "approved";
      ImGui::Text("%s \"%s\": %s at %s/10   %s", v.entry.value("area", "").c_str(), v.entry.value("prompt", "").c_str(),
                  approved ? "APPROVED" : "DENIED", json_get(v.entry, "score").dump().c_str(), v.entry.value("time", "").c_str());
      if (v.picture) ImGui::Image((ImTextureID)(intptr_t)v.picture, {500, 500.f * v.h / v.w});
      else ImGui::TextUnformatted("(no picture was kept for this one)");
      const auto owner = json_get(v.entry, "owner");
      if (owner.is_string()) ImGui::TextUnformatted(owner == "agreed" ? "You agreed with the king." : "You overruled the king.");
      else {
        if (ImGui::Button("Agree")) chosen = v.folder, say = "agree";
        ImGui::SameLine();
        if (ImGui::Button(approved ? "Undo: deny it and remove it" : "Undo: approve it and save it")) chosen = v.folder, say = "undo";
      }
      ImGui::Separator();
      ImGui::PopID();
    }
  }
  ImGui::End();
  if (say.empty()) return;
  const auto script = res_path("res://tools/refresh_webcam.py");
  const std::string folder = chosen.string();
  const char* args[] = {"pythonw.exe", script.c_str(), folder.c_str(), "--owner", say.c_str(), nullptr};
  int code = 1;
  if (SDL_Process* helper = SDL_CreateProcess(args, false)) {
    SDL_WaitProcess(helper, true, &code);
    SDL_DestroyProcess(helper);
  }
  looked = 0;
  if (code) {
    g_generation_status = "Could not save your verdict";
    return;
  }
  std::ifstream file(chosen / "entry.json");
  const auto entry = nlohmann::json::parse(file, nullptr, false);
  if (say != "undo" || !entry.is_object()) return;
  const std::string area = entry.value("area", ""), before = entry.value("before", "");
  if (json_get(entry, "verdict") == "approved") show_prompt(area, entry.value("prompt", ""));
  else if (!before.empty() && Lib::norm(room_current(area)) == entry.value("key", "")) show_prompt(area, before);
}
static void draw_nickname_ask(float x, float y) {
  if (g_nick_asks.empty()) return;
  const NickAsk& ask = g_nick_asks.front();
  ImGui::SetNextWindowPos({x, y}, ImGuiCond_Always, {0, 1});
  ImGui::Begin("##nickname_ask", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                                            ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoMove);
  const unsigned int picture = streamer_thumbnail(json_get(json_get(read_library("prompts.json"), "streamer", Json::object()), ask.key, Json::object()), nullptr);
  if (picture) ImGui::Image((ImTextureID)(intptr_t)picture, {128, 128}, {0, 1}, {1, 0});
  ImGui::Text("Is \"%s\" the same streamer as \"%s\"?", ask.text.c_str(), ask.key.c_str());
  const bool yes = ImGui::Button("Yes, link them"), no = (ImGui::SameLine(), ImGui::Button("No, make a new one"));
  ImGui::End();
  if (yes || no) answer_nickname(yes);
}
void box_enter(const std::string& area, const char* text) { // a prompt box's Enter: a blank box sends nothing
  if (strspn(text, " \t") == strlen(text)) return;
  if (area == "game" && Lib::norm(text) == "/refresh") {
    g_box_text["game"][0] = 0;
    request_game_refresh(true);
    return;
  }
  if (area != "game" && Lib::resolve(area, text, true)["status"] != "new") return show_prompt(area, text); // saved: its turn on screen
  if (area == "streamer" && ask_nickname(text, nullptr)) return;
  submit_prompt(area, text); // a game, or an unseen streamer or room (listed by the worker, nothing changes on screen)
  if (g_automated) return; // a test never starts a generator
  if (area == "game") queue_generation(strip_edges(text));
  else if (g_auto_generation) want_webcam_refresh(area, strip_edges(text)); // the Refresh button's route
}

// An unbuilt title goes on the generation queue once (typed, or waiting in library/work at start-up).
static bool queue_generation(const std::string& title) {
  if (!g_auto_generation || !Lib::saved_game_key(title).empty()) return false;
  auto same = [&](const std::string& other) { return Lib::norm(other) == Lib::norm(title); };
  if (same(g_generation_title) || std::any_of(g_generation_queue.begin(), g_generation_queue.end(), same)) return false;
  g_generation_queue.push_back(title);
  return true;
}

// library/work/in game jobs with prio "new" are whole unbuilt titles, owned by the generation session (never --parts):
// queued here (queue), or retired to done/ once the title is built so they never start again.
static void title_jobs(bool queue) {
  std::error_code ec;
  std::vector<std::pair<fs::path, std::string>> found;
  for (auto& e : fs::directory_iterator(Lib::work_dir("in"), ec)) {
    Json job = json_parse(read_text(e.path().string()));
    if (e.path().extension() == ".json" && json_get(job, "area") == "game" && json_get(job, "prio") == "new" && json_get(job, "prompt").is_string())
      found.emplace_back(e.path(), job["prompt"].get<std::string>());
  }
  for (auto& [path, title] : found) {
    if (Lib::saved_game_key(title).empty()) {
      if (queue) log_line("Unfinished title build: '%s' (%s)%s", title.c_str(), path.stem().string().c_str(),
                          queue_generation(title) ? ", queued for generation" : "");
      continue;
    }
    fs::create_directories(Lib::work_dir("done"), ec);
    fs::rename(path, Lib::work_dir("done/" + path.filename().string()), ec);
    log_line("work: '%s' is built; its title job %s is retired", title.c_str(), path.stem().string().c_str());
  }
}

// Start-up: one log line per kind of unfinished desk work (title builds: title_jobs; note repairs: tick_note_repair).
static void log_unfinished_work() {
  std::error_code ec;
  std::string waiting, claimed, interrupted, judge;
  auto ids = [&](const char* sub) { std::set<std::string> s; for (auto& e : fs::directory_iterator(Lib::work_dir(sub), ec)) s.insert(e.path().stem().string()); return s; };
  for (auto& id : ids("in")) waiting += " " + id;
  const auto out = ids("out"), done = ids("done"), made = ids("made");
  for (auto& id : ids("taken")) {
    Json pid = json_get(json_get(json_parse(read_text(Lib::work_dir("taken/" + id + ".json"))), "claim", Json::object()), "pid");
    HANDLE h = pid.is_number() ? OpenProcess(SYNCHRONIZE, FALSE, pid.get<DWORD>()) : nullptr;
    const bool alive = h && WaitForSingleObject(h, 0) == WAIT_TIMEOUT;
    if (h) CloseHandle(h);
    if (made.count(id) && !out.count(id)) judge += " " + id;
    else (alive ? claimed : interrupted) += " " + id;
  }
  for (auto& id : made)
    if (!out.count(id) && !done.count(id) && judge.find(id) == std::string::npos) judge += " " + id;
  log_line("Unfinished desk jobs: waiting [%s ], claimed [%s ], claimed-and-interrupted [%s ], made-awaiting-judging [%s ]",
           waiting.c_str(), claimed.c_str(), interrupted.c_str(), judge.c_str());
}

static bool launch_generation(const std::string& title, const std::string& refresh_key, ULONGLONG now) {
  const std::string launcher = res_path("res://tools/ore_judge.py");
  const std::string request = "--game=" + title;
  const std::string run_id = std::to_string(GetCurrentProcessId()) + "-" + std::to_string(now);
  g_generation_phase_file = res_path("res://work/auto-generation/" + run_id + ".phase");
  const std::string key_arg = "--refresh-key=" + refresh_key;
  const std::string library_arg = "--library=" + g_library;
  std::vector<const char*> args{"pythonw.exe", launcher.c_str(), request.c_str(), "--run-id", run_id.c_str()};
  if (!refresh_key.empty()) {
    args.push_back(key_arg.c_str());
    args.push_back(library_arg.c_str());
  }
  args.push_back(nullptr);
  g_generation_session = start_agent(args.data());
  if (!g_generation_session) {
    g_generation_status = "Launcher failed";
    log_line("Auto Generation launcher error %lu", GetLastError());
    return false;
  }
  g_generation_title = title;
  g_session_jobs.clear();
  g_judge_phase = GameGenerationPhase::Idle; // The launcher writes its phase after acquiring the shared lock.
  g_generation_status = "Waiting for planner";
  return true;
}

static void stop_game_for_refresh() {
  Worker& w = g_workers[0];
  if (!w.proc || g_refresh.stop_tick) return;
  g_refresh.stop_tick = GetTickCount64();
  g_refresh.save_path = ore_path("run/refresh_" + std::to_string(GetCurrentProcessId()) + ".json");
  if (w.swapping) {
    w.held = std::exchange(w.pending, "");
  } else {
    send_command(w, CMD_SAVE_AND_EXIT, g_refresh.save_path.c_str());
  }
  w.swapping = false;
  w.down = true;
}

static std::string refresh_target() {
  if (auto it = g_box_text.find("game"); it != g_box_text.end()) {
    std::string text = strip_edges(it->second.data());
    if (!text.empty()) return text;
  }
  if (auto it = g_pending.find("game"); it != g_pending.end()) return it->second;
  const ShmHeader& h = g_workers[0].shm->h;
  if (h.cmd == CMD_SET_PROMPT && h.cmd_seq != h.cmd_done && !strncmp(h.cmd_text, "game\n", 5))
    return h.cmd_text + 5;
  if (g_refresh.phase == RefreshPhase::Failed) return g_refresh.title;
  return h.prompts[0].current;
}

static nlohmann::json read_library(const char* name);

struct PlatformFighterTitleJob {
  std::string title, directory;
};
static std::deque<PlatformFighterTitleJob> platform_fighter_titles;
static HANDLE platform_fighter_title_process;

static bool queue_platform_fighter_title(const std::string& prompt, bool refresh) {
  if (g_automated || !g_auto_generation || Lib::saved_game_key(prompt) != Lib::SMASH_BROS_GAME) return false;
  const auto title = strip_edges(left(Lib::censor(prompt), 150));
  if (title.empty() || title == Lib::SMASH_BROS_GAME) return false;
  const auto directory = Lib::platform_fighter_title_dir(title);
  if (directory.empty()) return false;
  if (std::any_of(platform_fighter_titles.begin(), platform_fighter_titles.end(),
                  [&](const auto& job) { return job.directory == directory; })) return true;
  std::error_code ec;
  if (!refresh && (!Lib::platform_fighter_wordmark(directory).empty() ||
                   fs::is_regular_file(res_path(directory + "request.json"), ec))) return true;
  platform_fighter_titles.push_back({title, directory});
  return true;
}

static void tick_platform_fighter_titles() {
  if (platform_fighter_title_process) {
    int exit_code = 0;
    if (!agent_finished(platform_fighter_title_process, exit_code)) return;
    CloseHandle(platform_fighter_title_process);
    platform_fighter_title_process = nullptr;
    log_line("Title art for '%s': %s", platform_fighter_titles.front().title.c_str(),
             exit_code == 0 ? "saved" : "pending; use Game Refresh to retry");
    platform_fighter_titles.pop_front();
  }
  if (platform_fighter_titles.empty() || !g_auto_generation) return;
  const auto& job = platform_fighter_titles.front();
  const auto directory = res_path(job.directory);
  const auto request = directory + "request.json";
  std::error_code ec;
  fs::create_directories(directory, ec);
  if (!ec && write_atomic(request, nlohmann::json{{"prompt", job.title}}.dump())) {
    const auto script = res_path("res://tools/platform_fighter_title.py");
    const char* args[] = {"pythonw.exe", script.c_str(), request.c_str(), nullptr};
    platform_fighter_title_process = start_agent(args);
    if (platform_fighter_title_process) return;
  }
  log_line("Could not start title art for '%s'; use Game Refresh to retry", job.title.c_str());
  platform_fighter_titles.pop_front();
}

static void request_game_refresh(bool active_only) {
  if (g_automated || !g_auto_generation || g_generation_session || g_lvl.worker == 0 || !stream_game_may_change(g_stream_mode) ||
      (game_refreshing() && g_refresh.phase != RefreshPhase::Failed)) return;
  std::string title = active_only && g_refresh.phase != RefreshPhase::Failed ?
                      g_workers[0].shm->h.prompts[0].current : refresh_target();
  std::string key = Lib::norm(title);
  if (key.empty()) return;
  const auto saved_key = Lib::saved_game_key(title);
  const auto library = read_library("prompts.json");
  std::string display_prompt;
  if (saved_key == Lib::SMASH_BROS_GAME) {
    const auto current = json_get(json_get(library, "current"), "game");
    display_prompt = current.is_string() && Lib::norm(current.get<std::string>()) == key &&
                     (active_only || title == key) ? current.get<std::string>() : title;
    if (queue_platform_fighter_title(display_prompt, true)) {
      if (!active_only) g_box_text["game"][0] = 0;
      return;
    }
  }
  if (!saved_key.empty() && saved_key != key) title = key = saved_key;
  const auto games = json_get(library, "game");
  const auto record = json_get(games, key);
  const auto displayed = json_get(record, "title");
  if (displayed.is_string()) {
    const std::string home = Lib::norm(displayed.get<std::string>());
    const auto home_record = json_get(games, home);
    // Campaign sections can share the title of their published main menu.
    if (home != key && home_record.is_object() && json_get(home_record, "title") == displayed) {
      title = displayed.get<std::string>();
      key = home;
    }
  }
  if (title == key) {
    const auto saved = json_get(json_get(games, key), "prompt");
    if (saved.is_string() && Lib::norm(saved.get<std::string>()) == key) title = saved.get<std::string>();
  }
  if (!launch_generation(title, key, GetTickCount64())) return;
  if (g_refresh.phase != RefreshPhase::Failed) g_refresh = {};
  g_refresh.phase = RefreshPhase::Generating;
  g_refresh.title = title;
  g_refresh.key = key;
  g_refresh.display_prompt = std::move(display_prompt);
  g_refresh.status.clear();
  g_refresh.build_failed = false;
  g_goal.clear();
  g_pending.erase("game");
  g_box_text["game"][0] = 0;
  g_generation_queue.erase(std::remove_if(g_generation_queue.begin(), g_generation_queue.end(),
      [&](const std::string& queued) { return Lib::norm(queued) == key; }), g_generation_queue.end());
  stop_game_for_refresh();
  log_line("Refresh game '%s': waiting for Astra", key.c_str());
}

static void tick_generation() {
  static ULONGLONG next_check = 0;
  const auto now = GetTickCount64();
  if (now >= next_check) {
    next_check = now + 1000;
    g_shared_jobs.clear(), g_shared_task.clear();
    if (!g_automated && g_auto_generation) {
      fs::path root = res_path("res://work/auto-generation");
      std::ifstream marker(root / "active-judge.json");
      auto entry = nlohmann::json::parse(marker, nullptr, false);
      if (entry.is_object()) {
        HANDLE proc = OpenProcess(SYNCHRONIZE, FALSE, entry.value("pid", 0u));
        if (proc) {
          if (WaitForSingleObject(proc, 0) == WAIT_TIMEOUT) {
            std::ifstream events(root / fs::path(entry.value("journal", "")).filename());
            g_shared_jobs = court::parse_journal(events);
            g_shared_task = entry.value("task", "Coordinating") + " (" + entry.value("route", "connecting") + ")";
          }
          CloseHandle(proc);
        }
      }
    }
    if (g_generation_session && g_judge_phase != GameGenerationPhase::Building) {
      std::ifstream phase(g_generation_phase_file);
      std::string value;
      phase >> value;
      if (value == "planning") {
        g_judge_phase = GameGenerationPhase::Planning;
        g_generation_status = "King Alden is planning";
      } else if (value == "production") {
        g_judge_phase = GameGenerationPhase::Building;
        g_generation_status = "King Alden is overseeing the build";
      }
    }
    if (g_generation_session && g_judge_phase != GameGenerationPhase::Idle) {
      std::ifstream journal(fs::path(g_generation_phase_file).replace_extension(".events.jsonl"));
      g_session_jobs = court::parse_journal(journal);
    }
    std::ifstream request(res_path("res://work/auto-generation/asset-requests.md"), std::ios::binary);
    char preview[720];
    request.read(preview, sizeof preview);
    g_asset_request = strip_edges(std::string(preview, static_cast<size_t>(request.gcount())));
  }
  if (g_generation_session) {
    int code = 0;
    if (!agent_finished(g_generation_session, code)) return;
    CloseHandle(g_generation_session);
    g_generation_session = nullptr;
    g_judge_phase = GameGenerationPhase::Idle;
    if (code == agent_stopped_code && g_refresh.phase == RefreshPhase::Idle) {
      g_generation_title.clear();
      g_session_jobs.clear();
      g_generation_status = "Generation cancelled";
      return;
    }
    if (code == 75 && g_auto_generation && g_refresh.phase == RefreshPhase::Idle) {
      g_generation_queue.push_front(g_generation_title);
      g_generation_retry_at = now + 5000;
      g_generation_status = "Waiting for planner";
      log_line("Auto Generation: coordinator busy; '%s' stays queued", g_generation_title.c_str());
      g_generation_title.clear();
      return;
    }
    const bool refreshing = g_refresh.phase == RefreshPhase::Generating;
    if (refreshing) {
      if (code == 0) {
        g_refresh.phase = RefreshPhase::Published;
        g_refresh.phase_tick = now;
      } else {
        if (code == agent_stopped_code) g_refresh.phase = RefreshPhase::Cancelled;
        else refresh_failed(code == 75 ? "King Alden is busy in another engine" :
                       code == 76 ? "No verified publication" : "Refresh failed");
      }
    }
    if (code == 0) g_generation_status = "Session finished";
    else if (code == agent_stopped_code) g_generation_status = "Generation cancelled";
    else if (code == 75) g_generation_status = "King Alden is busy in another engine";
    else g_generation_status = "Session failed (see log)";
    log_line("Auto Generation: Astra exited %d for '%s'", code, g_generation_title.c_str());
    if (code == 0 && !refreshing) { // a new title: show it on the television the way a typed saved title loads
      Lib::background_prompts = false;
      const bool generated = !Lib::saved_game_key(g_generation_title).empty();
      Lib::background_prompts = true;
      if (generated) { // Lib re-reads prompts.json when its stamp changes
        title_jobs(false);
        submit_prompt("game", g_generation_title);
        log_line("Auto Generation: loading '%s' on the television", g_generation_title.c_str());
      } else {
        g_generation_status = "Finished without a playable game (see log)";
        log_line("Auto Generation: '%s' finished without a saved game record", g_generation_title.c_str());
      }
    }
    g_generation_title.clear();
  }
  if (!g_auto_generation || g_generation_queue.empty() || now < g_generation_retry_at || game_refreshing() || note_repair_active()) return;
  const std::string title = g_generation_queue.front();
  g_generation_queue.pop_front();
  if (Lib::saved_game_key(title).empty()) launch_generation(title, "", now);
}

static void tick_game_refresh() {
  if (!game_refreshing()) return;
  Worker& w = g_workers[0];
  const auto now = GetTickCount64();
  if (g_refresh.phase == RefreshPhase::Cancelled) {
    if (w.proc && g_refresh.stop_tick) return;
    if (!w.proc && stream_game_worker_runs(g_stream_mode))
      spawn(w, fs::exists(g_refresh.save_path) ? g_refresh.save_path : "");
    g_refresh = {};
    return;
  }
  if (g_refresh.stop_tick && !w.proc) {
    g_refresh.stop_tick = 0;
  }
  if (!stream_game_may_change(g_stream_mode)) { // a refresh under way waits for Game engine (its timeout too)
    g_refresh.phase_tick = now;
    return;
  }
  auto next = g_pending.find("game");
  const bool another_game = next != g_pending.end() && Lib::norm(next->second) != g_refresh.key;
  if (g_refresh.phase == RefreshPhase::Failed && another_game && w.proc) {
    stop_game_for_refresh();
    return;
  }
  if (g_refresh.phase == RefreshPhase::Published ||
      (g_refresh.phase == RefreshPhase::Failed && another_game)) {
    if (w.proc || w.building || g_need_build[0] ||
        (g_refresh.phase == RefreshPhase::Published && now - g_refresh.phase_tick < 1000)) return;
    const bool published = g_refresh.phase == RefreshPhase::Published;
    if (published && g_refresh.build_failed) {
      refresh_failed("Updated game build failed");
      return;
    }
    if (!w.held.empty()) {
      w.exe = std::exchange(w.held, "");
    } else if (published) {
      // Asset-only releases need a fresh process and cache, but can reuse the
      // current binary copy. Avoid copying its PDB while the shell is live.
      std::error_code original_error, built_error;
      const auto original = fs::last_write_time(w.exe, original_error);
      const auto built = fs::last_write_time(build_path(w) + ".exe", built_error);
      const std::string binary = !original_error && !built_error && original == built ? w.exe : copy_build(w);
      if (binary.empty()) {
        refresh_failed("Could not stage the updated game worker");
        return;
      }
      w.exe = binary;
    }
    g_refresh.phase = RefreshPhase::Loading;
    g_refresh.phase_tick = now;
    g_refresh.loading_key.clear();
    const auto library = read_library("prompts.json");
    const auto games = json_get(library, "game");
    const std::string selected = next == g_pending.end() ? g_refresh.key : Lib::norm(next->second);
    const auto selected_record = json_get(games, selected);
    const bool queued_smash = next != g_pending.end() && Lib::saved_game_key(next->second) == Lib::SMASH_BROS_GAME;
    const std::string boot = queued_smash ? next->second :
                             (next == g_pending.end() && !g_refresh.display_prompt.empty()) ? g_refresh.display_prompt :
                             selected_record.is_object() && !selected_record.empty() ? selected :
                             published ? g_refresh.key : "";
    // Boot a saved alternate directly. A failed refresh can leave its previous
    // current record unusable, so waiting for a command after loading it is too late.
    if (!boot.empty() && json_get(json_get(library, "current"), "game") != boot)
      Lib::set_current("game", boot);
    spawn(w, ""); // refresh always starts from the new release, without a previous game snapshot
    w.down = true;
    if (!w.proc) refresh_failed("Could not start the game worker");
    else remove_old_copies();
  }
  if (g_refresh.phase != RefreshPhase::Loading) return;
  if (now - g_refresh.phase_tick > 90000) {
    refresh_failed("Timed out loading the game");
    stop_game_for_refresh();
    return;
  }
  if (!w.proc || w.loading) return;
  const ShmHeader& h = w.shm->h;
  if (h.cmd_seq != h.cmd_done) return;
  if (g_refresh.loading_key.empty() || next != g_pending.end()) {
    const std::string prompt = next != g_pending.end() ? next->second :
                               g_refresh.display_prompt.empty() ? g_refresh.key : g_refresh.display_prompt;
    g_refresh.loading_key = Lib::norm(prompt);
    if (next != g_pending.end()) g_pending.erase(next);
    if (strcmp(h.prompts[0].area, "game") || g_refresh.loading_key != h.prompts[0].current) {
      send_command(w, CMD_SET_PROMPT, ("game\n" + prompt).c_str());
      return;
    }
  }
  if (!strcmp(h.prompts[0].area, "game") && (g_refresh.loading_key == h.prompts[0].current || !strcmp(h.prompts[0].status, Boxes::NEW_SAVED)) &&
      !strstr(h.prompts[0].status, "not ported") && h.prompts[0].progress < 0) {
    if (g_refresh.loading_key == g_refresh.key || (g_refresh.key == Lib::SMASH_BROS_GAME &&
        Lib::saved_game_key(g_refresh.loading_key) == Lib::SMASH_BROS_GAME)) {
      const auto selected = json_get(json_get(read_library("prompts.json"), "game"), g_refresh.key);
      if (!selected.is_object() || selected.empty() || !strcmp(h.prompts[0].status, Boxes::NEW_SAVED)) {
        refresh_failed("The published game record could not be loaded");
        stop_game_for_refresh();
        return;
      }
    }
    log_line("Refresh game '%s': game pane showing '%s' in worker %lu", g_refresh.key.c_str(),
             g_refresh.loading_key.c_str(), GetProcessId(w.proc));
    w.down = false;
    g_refresh = {};
  }
}

// One prompt at a time per worker: the next goes once the worker has taken the last (its one command slot).
static bool prompt_worker_ready(int i) {
  const Worker& w = g_workers[i];
  return w.proc && !w.down && !w.loading && !w.swapping && w.shm->h.cmd_done == w.shm->h.cmd_seq &&
         g_lvl.worker != i && (i != 0 || (!game_refreshing() && stream_game_may_change(g_stream_mode)));
}

static void pump_prompts() {
  for (int i = 0; i < 2; ++i) {
    auto& paid = g_paid_prompts[i];
    auto& worker = g_workers[i];
    if (paid.sent_command) {
      if (paid.sent_spawn != worker.spawns) paid.sent_command = 0; // the worker restarted before acknowledging
      else if (worker.shm->h.cmd_done == paid.sent_command) {
        paid.queue.pop_front();
        paid.sent_command = 0;
      }
    }
    if (paid.sent_command || paid.queue.empty() || !prompt_worker_ready(i)) continue;
    const auto& tip = paid.queue.front();
    if (tip.area == "game") queue_platform_fighter_title(tip.prompt);
    send_command(worker, CMD_SET_PROMPT, (tip.area + "\n" + tip.prompt).c_str());
    paid.sent_command = worker.shm->h.cmd_seq;
    paid.sent_spawn = worker.spawns;
  }
  for (auto it = g_pending.begin(); it != g_pending.end();) {
    int i = it->first == "game" ? 0 : 1;
    if (!prompt_worker_ready(i)) { ++it; continue; }
    send_command(g_workers[i], CMD_SET_PROMPT, (it->first + "\n" + it->second).c_str());
    it = g_pending.erase(it);
  }
}

static void post(Worker& w, const std::string& name, const std::string& what);

static void pump_tips() {
  auto now = GetTickCount64();
  // The room worker drops its made-up chat while real Twitch chat is connected. Sent again every 2 s too,
  // so a restarted room worker (which starts with live_chat off) picks it up.
  static bool live_sent = false;
  static uint64_t live_at = 0;
  const bool real_only = g_tip_feed.chat_connected() || (!g_automated && !g_made_up_chat);
  if (g_workers[1].proc && (real_only != live_sent || now - live_at > 2000)) {
    live_sent = real_only, live_at = now;
    post(g_workers[1], "live_chat", live_sent ? "1" : "0");
  }
  // Save the real chat and learn who chats (tools/chatters.py; it refuses to run twice). Ends with Ore.
  static SDL_Process* chatters = nullptr;
  if (!g_automated && !chatters && g_tip_feed.chat_connected()) {
    const auto script = res_path("res://tools/chatters.py");
    const char* args[] = {"pythonw.exe", script.c_str(), "watch", g_tip_feed.room.c_str(), nullptr};
    if ((chatters = SDL_CreateProcess(args, false))) std::atexit([] { SDL_KillProcess(chatters, true); });
    log_line(chatters ? "chat: saving chatters" : "chat: could not start tools/chatters.py");
  }
  auto arrived = g_tip_feed.drain();
  static const char* fake = getenv("ORE_TIP_FAKE");
  static const uint64_t fake_at = now + 8000;
  static uint64_t fake_look = 0;
  static int fake_count = 0;
  if (fake || g_tip_feed.state() == TipFeed::State::Connected || g_tip_feed.state() == TipFeed::State::TipsOnly) g_truth_voice.start();
  g_truth_voice.beat(now);
  std::string texts;
  if (fake && now > fake_at) texts = fake, fake = nullptr;
  else if (now > fake_look) {
    fake_look = now + 1000;
    const auto trigger = res_path("res://engine/run/fake_tip.txt");
    std::error_code ec;
    if (std::filesystem::exists(trigger, ec)) {
      std::ifstream file(trigger);
      std::getline(file, texts);
      file.close();
      std::filesystem::remove(trigger, ec);
    }
  }
  if (!texts.empty()) {
    g_truth_voice.start();
    const auto bar = texts.find('|');
    const std::string n = std::to_string(++fake_count);
    const nlohmann::ordered_json tip = {{"type", "message"}, {"topic", "channel.tips"}, {"room", "fake"},
      {"data", {{"_id", "fake-tip-" + n}, {"status", "success"}, {"approved", "allowed"},
                {"donation", {{"amount", 5.0}, {"currency", "USD"}, {"message", "streamer_prompt: " + texts.substr(0, bar)},
                              {"user", {{"username", "TestViewer"}}}}}}}};
    const nlohmann::ordered_json redeem = {{"type", "message"}, {"topic", "channel.activities"},
      {"data", {{"type", "channelPointsRedemption"}, {"channel", "fake"}, {"_id", "fake-redeem-" + n},
                {"data", {{"displayName", "TestViewer"}, {"redemption", "Room prompt"},
                          {"message", bar == std::string::npos ? std::string() : texts.substr(bar + 1)}}}}}};
    if (bar != 0)
      if (auto t = read_stream_tip(tip, "fake")) arrived.push_back(*t);
    if (bar != std::string::npos)
      if (auto r = read_stream_redeem(redeem, "fake")) arrived.push_back(*r);
  }
  for (auto& tip : arrived) {
    if (!g_seen_tips.insert(tip.id).second) continue;
    if (tip.area.empty() && !tip.reward.empty()) {
      const std::string title = to_lower(tip.reward);
      const char* area = title.find("prompt") == std::string::npos && title.find("change") == std::string::npos ? nullptr
                       : title.find("streamer") != std::string::npos ? "streamer" : title.find("room") != std::string::npos ? "room" : nullptr;
      std::vector<std::string> saved;
      const Json presets = area ? json_get(read_library("prompts.json"), area, Json::object()) : Json::object();
      for (auto it = presets.begin(); it != presets.end(); ++it)
        if (it.key() != room_current(area)) saved.push_back(it.key());
      if (!saved.empty()) tip.area = area, tip.prompt = saved[GetTickCount64() % saved.size()];
    }
    g_commentary.interrupt(now);
    TipLine line = tip_line(tip);
    const auto voice = json_get(read_library("tune.json"), "tip_voice");
    line.wav = g_truth_voice.request(line.speech, voice.is_string() ? voice.get<std::string>() : "sora voice");
    line.deadline = now + 30000;
    g_tip_lines[tip.id] = std::move(line);
    if (!tip.area.empty() && !(tip.area == "streamer" && ask_nickname(tip.prompt, &tip))) paid_prompt_in(tip);
    g_tip_alerts.push_back(std::move(tip));
  }
  static ChatColours colours;
  for (auto& event : g_tip_feed.drain_audience()) {
    if (event.kind == StreamAudience::Subscription) {
      if (!g_seen_tips.insert("sub:" + event.id).second) continue;
      g_commentary.interrupt(now);
      g_subscriptions.push_back(std::move(event));
    } else {
      if (event.kind == StreamAudience::Chat) {
        const auto rgb = colours.resolve(event);
        if (g_workers[1].proc)
          post(g_workers[1], rgb.empty() ? "viewer_chat" : "viewer_rgb",
               rgb + Lib::_text(event.viewer, 30) + "\t" + Lib::_text(event.text, 150));
      }
      g_commentary.chat(std::move(event), now);
    }
  }
  if (g_tip_voice.speaking() || g_subscription_voice.speaking() || g_truth_voice.speaking(now)) return;
  if (!g_subscriptions.empty()) {
    auto sub = std::move(g_subscriptions.front());
    g_subscriptions.pop_front();
    g_tip_title = "New subscription";
    auto viewer = Lib::_text(sub.viewer, 50);
    auto speech = Lib::_text(sub.text, 240);
    g_tip_detail = (viewer.empty() ? "A viewer" : viewer) + " subscribed";
    if (!speech.empty()) g_tip_detail += "\n" + speech;
    g_subscription_voice.say(speech);
    if (g_autoplay_speech) g_commentary.thank_subscriber(viewer);
    g_tip_until = now + 6500;
    return;
  }
  if (now < g_tip_until || g_tip_alerts.empty()) return;
  TipLine& waiting = g_tip_lines[g_tip_alerts.front().id];
  const bool rendered = std::filesystem::exists(waiting.wav);
  if (!rendered && g_truth_voice.running() && now < waiting.deadline) return;
  const TipLine line = std::move(waiting);
  g_tip_lines.erase(g_tip_alerts.front().id);
  g_tip_alerts.pop_front();
  g_tip_title = line.title;
  g_tip_detail = line.detail;
  const bool truth = rendered && g_truth_voice.play(line.wav, now);
  log_line("tip alert: %s | %s | %s", g_tip_title.c_str(), g_tip_detail.c_str(),
           truth ? "saved voice" : g_tip_voice.say(line.speech) ? "Windows voice" : "no voice");
  g_tip_until = now + 6500;
}

static void post(Worker& w, const std::string& name, const std::string& what) { // into a worker's inbox
  ShmEvents& r = w.shm->h.from_shell;
  ShmEvent& e = r.e[r.head % kShmEvents];
  strncpy_s(e.name, name.c_str(), _TRUNCATE), strncpy_s(e.what, what.c_str(), _TRUNCATE);
  std::atomic_thread_fence(std::memory_order_release);
  r.head++;
}
void post_event(Worker& w, const std::string& name, const std::string& what) { post(w, name, what); }

// Each worker's events go to the other one as they are: the shell does not read them, but for the level editor's.
static void route_events() {
  for (int i = 0; i < 2; i++) {
    ShmEvents& r = g_workers[i].shm->h.to_shell;
    for (uint32_t head = r.head; g_tail[i] != head; g_tail[i]++) {
      if (head - g_tail[i] > (uint32_t)kShmEvents) g_tail[i] = head - kShmEvents;
      std::atomic_thread_fence(std::memory_order_acquire);
      ShmEvent e = r.e[g_tail[i] % kShmEvents];
      if (!strncmp(e.name, "ed_", 3)) editor_event(i, e.name, e.what); // stage 5c: the edit view's answers are the shell's
      else if (i == 1 && !strcmp(e.name, "preview_ready")) streamer_customiser_preview_ready(e.what);
      else if (i == 1 && !strcmp(e.name, "current_ready")) streamer_customiser_source_ready(e.what);
      else if (i == 0 && !strcmp(e.name, "rumble")) {
        if (g_pad && !g_automated) {
          const bool strong = !strcmp(e.what, "strong");
          SDL_RumbleGamepad(g_pad, strong ? 13500 : 3500, strong ? 8000 : 2200, strong ? 95 : 45);
        }
      }
      else if (!strcmp(e.name, "goal")) {
        if (!game_refreshing()) g_goal = e.what; // the game's idle warning or the auto-player's goal and plan (drawn here)
      }
      else {
        if (!g_automated && i == 0) {
          if (!strcmp(e.name, "ai")) g_autoplay_speech = e.what[0] == '1';
          if (!strcmp(e.name, "volume")) {
            float gain = static_cast<float>(atof(e.what));
            g_commentary.volume(gain);
            g_tip_voice.volume(gain);
            g_subscription_voice.volume(gain);
            g_usage_display.volume(gain);
          }
          if (!strcmp(e.name, "happened")) {
            auto parts = split(e.what, "\t");
            if (!parts.empty()) g_commentary.observe(parts[0], parts.size() > 1 ? parts[1] : "", GetTickCount64());
          }
        }
        if (g_workers[1 - i].proc) post(g_workers[1 - i], e.name, e.what);
      }
    }
  }
}

static nlohmann::json read_library(const char* name) { // read-only; anything broken reads as nothing
  try {
    std::ifstream f(g_library + "/" + name);
    nlohmann::json j = nlohmann::json::parse(f, nullptr, false);
    return j.is_discarded() ? nlohmann::json() : j;
  } catch (...) {
    return nlohmann::json();
  }
}

// Every prompt saved for an area in prompts.json, parsed again only when the file changed and a list is opened.
static const std::vector<std::string>& saved_prompts(const std::string& area) {
  static std::map<std::string, std::vector<std::string>> lists;
  static fs::file_time_type stamp;
  std::error_code ec;
  auto t = fs::last_write_time(g_library + "/prompts.json", ec);
  if (!ec && t != stamp) {
    stamp = t, lists.clear();
    nlohmann::json j = read_library("prompts.json");
    for (const char* a : {"streamer", "room", "game"})
      if (j.is_object() && j.contains(a) && j[a].is_object())
        for (auto& [k, r] : j[a].items())
          if (std::string_view(a) != "game" || !r.contains("campaign_stage") || r.value("prompt", k) == r.value("title", k))
            lists[a].push_back(r.is_object() && r.contains("prompt") && r["prompt"].is_string() ? r["prompt"].get<std::string>() : k);
  }
  return lists[area];
}

// A changed record: the on-screen game prompt's record rewritten in prompts.json from outside (a stage-two game record,
// background work) goes in again once the game worker is free. Streamer and room records changed by background work are
// shown at once by the worker itself (Boxes::poll), so they are not put in a second time here. The owner's own saves
// (F2 editor open, the level editor) are on screen already. prompts.json is parsed off the main loop (1.6 MB).
static void watch_record() {
  static fs::file_time_type stamp;
  static std::string prompt, rec, due; // the on-screen prompt and its record as last read; a prompt to put in again
  static std::string read_for;
  static bool read_owner;
  static std::future<std::string> reading;
  static ULONGLONG tick;
  if (game_refreshing()) {
    due.clear();
    prompt.clear();
    if (reading.valid() && reading.wait_for(std::chrono::seconds(0)) == std::future_status::ready) reading.get();
    return;
  }
  const ShmHeader& h = g_workers[0].shm->h;
  std::string cur = !strcmp(h.prompts[0].area, "game") ? h.prompts[0].current : "";
  if (reading.valid() && reading.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
    std::string r = reading.get();
    if (read_for != prompt) prompt = read_for, rec = r, due.clear(); // a new prompt on screen: its record as it loaded
    else if (r != rec) {
      rec = r;
      if (!read_owner) due = prompt, log_line("game record '%s' changed in prompts.json: goes in at the next free moment", prompt.c_str());
    }
  }
  if (!due.empty() && (due != cur || g_pending.count("game"))) due.clear(); // the box moved on
  if (!due.empty() && g_workers[0].proc && !g_workers[0].down && !g_workers[0].swapping && h.free) {
    log_line("game: free, the changed record '%s' goes in", due.c_str());
    std::string selection = due;
    if (Lib::saved_game_key(due) == Lib::SMASH_BROS_GAME) {
      const auto current = json_get(json_get(read_library("prompts.json"), "current"), "game");
      if (current.is_string() && Lib::norm(current.get<std::string>()) == due)
        selection = current.get<std::string>();
    }
    submit_prompt("game", selection), due.clear();
  }
  if (reading.valid() || GetTickCount64() - tick < 250) return;
  tick = GetTickCount64();
  std::error_code ec;
  auto t = fs::last_write_time(g_library + "/prompts.json", ec);
  if (ec) return;
  static std::string level; // the current record's level_file on disk ("" none): an edit to it reloads the record too
  static fs::file_time_type level_stamp;
  auto lt = level.empty() ? fs::file_time_type{} : fs::last_write_time(level, ec);
  if (ec) lt = {};
  if (t == stamp && lt == level_stamp && cur == prompt) return;
  stamp = t, level_stamp = lt, read_for = cur, read_owner = g_editor || g_lvl.worker >= 0;
  const std::string lookup = !cur.empty() && Lib::saved_game_key(cur) == Lib::SMASH_BROS_GAME ? Lib::SMASH_BROS_GAME : cur;
  reading = std::async(std::launch::async, [lookup] {
    nlohmann::json j = read_library("prompts.json");
    if (lookup.empty() || !j.is_object() || !j.contains("game") || !j["game"].is_object() || !j["game"].contains(lookup)) return level.clear(), std::string();
    const nlohmann::json& r = j["game"][lookup];
    level = r.contains("level_file") && r["level_file"].is_string() ? res_path(r["level_file"].get<std::string>()) : "";
    std::ifstream f(level, std::ios::binary);
    return r.dump() + (level.empty() ? "" : "\n" + std::string(std::istreambuf_iterator<char>(f), {})); // the level's text counts as part of the record
  });
}

void set_stream_mode(StreamMode mode) {
  if (mode == g_stream_mode) return;
  g_clean_room = g_open_clips = false;
  g_stream_mode = mode;
  auto settings = read_library("tune.json");
  if (settings.is_null()) settings = nlohmann::json::object();
  if (settings.is_object()) settings["stream_mode"] = stream_mode_key(mode);
  if (!settings.is_object() || !write_atomic(g_library + "/tune.json", settings.dump(2))) log_line("stream mode: could not save tune.json");
  log_line("stream mode: %s", stream_mode_key(mode));
}

std::string g_theme = "jelly";
static std::string g_theme_wanted; // set_theme's choice: swapped in at the next frame start (never mid-frame, under style pushes)

static fs::path themes_dir() { // the data root's assets, else the ones beside the engine (as shell_icon_texture looks)
  std::error_code ec;
  const fs::path data = res_path("res://assets/menus/themes");
  return fs::is_directory(data, ec) ? data : fs::path(ore_path("../assets/menus/themes"));
}

void set_theme(const std::string& id) {
  if (id == g_theme && g_theme_wanted.empty()) return;
  g_theme_wanted = id;
  auto settings = read_library("tune.json");
  if (settings.is_null()) settings = nlohmann::json::object();
  if (settings.is_object()) settings["theme"] = id;
  if (!settings.is_object() || !write_atomic(g_library + "/tune.json", settings.dump(2))) log_line("theme: could not save tune.json");
}

std::vector<std::pair<std::string, std::string>> theme_list() {
  std::vector<std::pair<std::string, std::string>> themes;
  std::error_code ec;
  for (const auto& e : fs::directory_iterator(themes_dir(), ec)) {
    const std::string id = e.path().filename().string();
    if (!e.is_directory(ec) || id.starts_with("_")) continue;
    const auto j = nlohmann::json::parse(std::ifstream(e.path() / "theme.json"), nullptr, false, true);
    themes.push_back({id, j.is_object() && j.contains("name") && j["name"].is_string() ? j["name"].get<std::string>() : id});
  }
  return themes;
}

// Hud engine: the game worker saves and stops; back in a game mode it starts again from that save (once a frame).
static void apply_stream_mode() {
  Worker& room = g_workers[1];
  static int sent_spawn = -1;
  static bool sent_mode = false;
  const bool chilling = g_stream_mode == StreamMode::JustChilling;
  if (room.proc && room.shm->h.state == WS_RUNNING && (sent_spawn != room.spawns || sent_mode != chilling)) {
    post(room, "chilling", chilling ? "1" : "0");
    sent_spawn = room.spawns;
    sent_mode = chilling;
  }
  Worker& w = g_workers[0];
  if (!stream_game_worker_runs(g_stream_mode)) {
    if (!w.proc || w.swapping || w.terminating || g_refresh.stop_tick) return;
    if (w.pending.empty()) w.pending = w.exe;
    DeleteFileA(state_path(w).c_str());
    send_command(w, CMD_SAVE_AND_EXIT, state_path(w).c_str());
    w.swapping = w.loading = true; // supervise kills it if the save takes over 3 s
    w.swap_tick = GetTickCount64();
  } else if (!w.proc && !w.down && !w.exe.empty() && !game_refreshing()) {
    if (!w.held.empty()) w.exe = std::exchange(w.held, "");
    spawn(w, fs::exists(state_path(w)) ? state_path(w) : "");
  }
}

static bool g_streamer_speech; // tune.json "autoplay_speech" (owner, 8 Dec 2026: off): the streamer's own talk and its caption on autoplay
static bool ask_ai_on() { // library/tune.json "ask_ai", looked at once a second
  static bool on;
  static ULONGLONG tick;
  if (GetTickCount64() - tick > 1000) {
    tick = GetTickCount64();
    nlohmann::json t = read_library("tune.json");
    on = t.is_object() && t.value("ask_ai", false) == true;
    g_streamer_speech = t.is_object() && t.value("autoplay_speech", false) == true;
  }
  return on;
}

static void prompt_art(ImDrawList* dl, ImVec2 p, bool painting) {
  const int beat = int(ImGui::GetTime() * 6) % 6;
  const auto point = [&](float x, float y) { return ImVec2{p.x + x, p.y + y}; };
  dl->AddRectFilled(p, point(20, 20), chrome::inset, 3);
  if (painting) {
    dl->AddRectFilled(point(2, 3), point(15, 17), chrome::text, 1);
    dl->AddCircleFilled(point(8, 8), 2.6f, chrome::accent_surface);
    dl->AddTriangleFilled(point(3, 15), point(8, 10), point(13, 15), chrome::accent);
    float x = 5.0f + (beat < 3 ? beat : 5 - beat) * 3;
    dl->AddLine(point(x, 13), point(x + 7, 4), chrome::ready, 3);
    dl->AddCircleFilled(point(x, 13), 2, chrome::accent_surface);
  } else {
    for (int i = 0; i <= beat; ++i) {
      float x = 2.0f + (i % 3) * 5, y = 14.0f - (i / 3) * 5;
      dl->AddRectFilled(point(x, y), point(x + 4, y + 4), i < 3 ? chrome::muted : chrome::ready);
    }
    float x = 3.0f + (beat % 3) * 5, y = 10.0f - (beat / 3) * 5;
    dl->AddLine(point(x, y), point(x + 4, y - 6), chrome::accent, 2);
    dl->AddLine(point(x - 2, y - 1), point(x + 3, y + 2), chrome::text, 3);
  }
}

struct WebcamRefresh {
  HANDLE process = nullptr;
  std::string prompt, previous, status;
  fs::path directory;
  unsigned revision = 0;
  ULONGLONG next_check = 0;
  court::Hand hand = court::Hand::None; // the model handed in for judging (the helper's "judging" file), then verdict.json's
  int remakes = 0, retries = 0, score = -1; // denied models made again (at most 2); not-assessed tries again (once); the last score
};
static std::map<std::string, WebcamRefresh> webcam_jobs;
static std::string g_verdict_note; // the judge's last word ("King Alden scored it 6 out of 10 ...") on the status line for 20 s
static ULONGLONG g_verdict_note_until = 0;
static bool live_webcam_test = false;
bool webcam_refresh_finished() {
  return !webcam_jobs["room"].process && !webcam_jobs["streamer"].process;
}
std::string webcam_refresh_status(const std::string& area) { return webcam_jobs[area].status; }
std::string webcam_requests() { return read_text(Lib::REQUESTS); }
bool webcam_refresh_succeeded() {
  return webcam_jobs["room"].status.starts_with("Saved ") && webcam_jobs["streamer"].status.starts_with("Saved ");
}

static void start_webcam_refresh(const std::string& area, const std::string& title, const std::string& current,
                                  const nlohmann::json& corrections, bool queued, bool retry) {
  auto& job = webcam_jobs[area];
  if (!g_auto_generation || job.process) return;
  const auto key = Lib::norm(title);
  if (key.empty()) return;
  auto library = read_library("prompts.json");
  if (!library.is_object() || !library.contains(area) || !library[area].is_object() || library[area].empty()) {
    job.status = "Cannot read " + area + " presets"; return;
  }
  const auto& presets = library[area];
  auto old = presets.value(key, nlohmann::json(nullptr));
  if (queued && Lib::resolve(area, title, true)["status"] == "exact") {
    show_prompt(area, title);
    job.status = "Loaded saved " + area + " preset " + title;
    return;
  }
  const auto previous_dir = job.directory;
  const int remakes = retry ? job.remakes : 0, retries = retry ? job.retries : 0;
  auto base = old.is_object() ? old : presets.value(Lib::norm(current), presets.begin().value());
  job.prompt = title;
  job.previous = current;
  job.revision = prompt_revision[area];
  job.hand = court::Hand::None, job.remakes = job.retries = 0, job.score = -1;
  job.directory = ore_path("run/refresh-" + area + "-" + std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount64()));
  std::error_code ec;
  nlohmann::json request = {{"area",area},{"key",key},{"prompt",title},{"original",old},{"base",base},
                            {"library",fs::absolute(g_library).string()},{"current",current},
                            {"queued",queued},{"remakes",remakes},{"retries",retries},
                            {"corrections",corrections}}; // the judge's "wrong" list from the last try: the builder's to-do
  if (!fs::create_directory(job.directory,ec) || !write_atomic((job.directory/"request.json").string(),request.dump())) {
    job.status = "Could not prepare the " + area + " refresh"; return;
  }
  if (retry) {
    for (auto file : {"retry.png", "retry.json"}) {
      if (fs::exists(previous_dir/file)) fs::rename(previous_dir/file,job.directory/file,ec);
    }
    fs::remove(previous_dir,ec);
  }
  const auto script = res_path(g_automated && !live_webcam_test ? "res://tests/webcam_refresh_fixture.py" : "res://tools/refresh_webcam.py");
  const auto directory = job.directory.string();
  const char* args[] = {"pythonw.exe",script.c_str(),directory.c_str(),nullptr};
  job.process = start_agent(args);
  job.status = job.process ? "Generating reference for " + title : "Cannot start the webcam refresh helper";
  if (!job.process) {
    fs::remove(job.directory/"request.json",ec);
    fs::remove(job.directory,ec);
  }
}

static std::map<std::string, std::deque<std::string>> g_webcam_line;
// An older shell could leave its coordinator running with the shared session.lock.
static bool is_checkout_coordinator(HANDLE proc) {
  using Query = NTSTATUS (NTAPI*)(HANDLE, ULONG, PVOID, ULONG, PULONG);
  auto query = reinterpret_cast<Query>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationProcess"));
  ULONG size = 0;
  if (!query) return false;
  query(proc, 60 /* ProcessCommandLineInformation */, nullptr, 0, &size);
  if (size < sizeof(UNICODE_STRING) || size > 131072) return false;
  std::vector<BYTE> data(size);
  if (query(proc, 60, data.data(), size, &size) < 0) return false;
  const auto& cmd = *reinterpret_cast<const UNICODE_STRING*>(data.data());
  int argc = 0;
  auto argv = CommandLineToArgvW(std::wstring(cmd.Buffer, cmd.Length / sizeof(wchar_t)).c_str(), &argc);
  if (!argv) return false;
  wchar_t image[MAX_PATH];
  DWORD length = MAX_PATH;
  std::error_code ec;
  const bool python = QueryFullProcessImageNameW(proc, 0, image, &length) &&
      (!_wcsicmp(fs::path(image).filename().c_str(), L"pythonw.exe") ||
       !_wcsicmp(fs::path(image).filename().c_str(), L"python.exe"));
  const bool owned = python && argc >= 3 &&
      fs::equivalent(argv[1], fs::u8path(res_path("res://tools/ore_judge.py")), ec);
  LocalFree(argv);
  return owned;
}

static void cancel_previous_coordinator() {
  const auto marker = json_parse(read_text(res_path("res://work/auto-generation/active-judge.json")));
  const auto pid = json_get(marker, "pid");
  if (!pid.is_number_unsigned()) return;
  const DWORD access = PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_SET_QUOTA | PROCESS_TERMINATE | SYNCHRONIZE;
  HANDLE root = OpenProcess(access, FALSE, pid.get<DWORD>());
  if (!root) return;
  BOOL ours = FALSE;
  if (g_agent_job) IsProcessInJob(root, g_agent_job, &ours);
  if (ours || WaitForSingleObject(root, 0) != WAIT_TIMEOUT || !is_checkout_coordinator(root) || !ensure_agent_job()) {
    CloseHandle(root);
    return;
  }
  // First contain future children, then adopt the descendants that predate the switch.
  if (!AssignProcessToJobObject(g_agent_job, root)) {
    log_line("Cannot attach previous coordinator %lu (error %lu)", GetProcessId(root), GetLastError());
    CloseHandle(root);
    return;
  }
  struct Member { DWORD pid; HANDLE handle; };
  std::vector<Member> family{{GetProcessId(root), root}};
  HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  std::multimap<DWORD, DWORD> children;
  PROCESSENTRY32W entry{sizeof entry};
  if (snapshot != INVALID_HANDLE_VALUE) {
    if (Process32FirstW(snapshot, &entry)) do {
      children.emplace(entry.th32ParentProcessID, entry.th32ProcessID);
    } while (Process32NextW(snapshot, &entry));
    CloseHandle(snapshot);
  }
  for (size_t i = 0; i < family.size(); ++i) {
    FILETIME parent_time{}, end{}, kernel{}, user{};
    if (!GetProcessTimes(family[i].handle, &parent_time, &end, &kernel, &user)) continue;
    const auto range = children.equal_range(family[i].pid);
    for (auto it = range.first; it != range.second; ++it) {
      HANDLE child = OpenProcess(access, FALSE, it->second);
      if (!child) continue;
      FILETIME created{};
      if (GetProcessTimes(child, &created, &end, &kernel, &user) && CompareFileTime(&created, &parent_time) > 0 &&
          AssignProcessToJobObject(g_agent_job, child))
        family.push_back({it->second, child});
      else CloseHandle(child);
    }
  }
  if (!TerminateJobObject(g_agent_job, agent_stopped_code)) log_line("Cannot cancel previous coordinator (error %lu)", GetLastError());
  for (const auto& member : family) CloseHandle(member.handle);
}

static void set_auto_generation(bool enabled) {
  g_auto_generation = enabled;
  if (enabled) {
    g_generation_status.clear();
    return;
  }
  if (g_agent_job && !TerminateJobObject(g_agent_job, agent_stopped_code))
    log_line("Auto Generation: cannot terminate job (error %lu)", GetLastError());
  if (!g_automated) cancel_previous_coordinator();
  g_generation_queue.clear();
  g_generation_retry_at = 0;
  g_webcam_line.clear();
  g_session_jobs.clear();
  g_generation_status = "Cancelled";
}

static void want_webcam_refresh(const std::string& area, const std::string& title) {
  if (!g_auto_generation) return;
  auto& line = g_webcam_line[area];
  if (std::find(line.begin(), line.end(), title) == line.end()) line.push_back(title);
}

static void tick_webcam_refresh() {
  for (auto& [area,job] : webcam_jobs) {
    if (!job.process || GetTickCount64() < job.next_check) continue;
    job.next_check = GetTickCount64() + 350;
    int code = 0;
    const bool judged = fs::exists(job.directory/"judging"); // handed in: the model waits for its verdict
    if (!agent_finished(job.process, code)) {
      if (judged) job.hand = court::Hand::In, job.status = "Judging the model for " + job.prompt;
      else if (fs::exists(job.directory/"phase.txt"))
        job.status = read_text((job.directory/"phase.txt").string()) + " for " + job.prompt;
      continue;
    }
    CloseHandle(job.process);
    job.process = nullptr;
    std::ifstream error(job.directory/"error.txt");
    std::string reason;
    std::getline(error,reason);
    error.close();
    // The verdict is Astra's (verdict.json from the helper's judge), never the exit code: approved, denied or not assessed.
    nlohmann::json verdict = nlohmann::json::parse(read_text((job.directory/"verdict.json").string()), nullptr, false);
    if (!verdict.is_object()) verdict = nlohmann::json::object();
    const std::string said = verdict.value("verdict", "");
    std::error_code ec;
    for (auto file : {"request.json","phase.txt","error.txt","judging","verdict.json"}) fs::remove(job.directory/file,ec);
    fs::remove(job.directory,ec);
    const unsigned revision = job.revision;
    const int remakes = job.remakes, retries = job.retries;
    const std::string where = area;
    const auto again = [&](const nlohmann::json& corrections) { // the same box revision: the result may still go on screen
      const std::string why = job.status;
      if (said == "denied") ++job.remakes;
      else ++job.retries;
      start_webcam_refresh(where, job.prompt, job.previous, corrections, false, true);
      job.revision = revision, job.remakes = remakes, job.retries = retries, job.status = why;
    };
    if (code == agent_stopped_code) {
      fs::remove_all(job.directory, ec);
      job.hand = court::Hand::None;
      job.status = "Refresh stopped";
    } else if (code == 0 && said == "approved") {
      job.hand = court::Hand::Approved, job.score = verdict.value("score", -1); // the court flies it to the webcam; it goes on when it lands
      for (const auto& slot : g_workers[1].shm->h.prompts)
        if (area == slot.area && prompt_revision[area] == job.revision && job.previous == slot.current)
          show_prompt(area, job.prompt, true);
      job.status = "Saved " + area + " preset " + job.prompt;
    } else if (said == "approved") { // approved but not saved (the preset was edited meanwhile): nothing goes on
      job.status = "Refresh failed: " + (reason.empty() ? area : reason);
    } else if (said == "denied") {
      job.score = verdict.value("score", -1);
      const auto wrong = verdict.value("wrong", nlohmann::json::array());
      if (remakes < 2) {
        job.status = "King Alden scored it " + std::to_string(job.score) + " out of 10: remaking " + job.prompt;
        again(wrong), job.remakes = remakes + 1;
      } else {
        job.status = "King Alden scored it " + std::to_string(job.score) + " out of 10: not shown. Kept the last one.";
        Lib::mark_request(area, job.prompt, {{"score", job.score}, {"wrong", wrong}});
      }
      job.hand = court::Hand::Denied;
    } else if (judged || code == 0) { // handed in (or finished) without a verdict: not assessed, never approved
      reason = verdict.value("reason", reason.empty() ? std::string("no verdict") : reason);
      if (retries < 1) job.status = "Could not be judged (" + reason + "): trying once more", again(nlohmann::json::array()), job.retries = retries + 1;
      else job.status = "Could not be judged (" + reason + "). Kept the last one.", Lib::mark_request(area, job.prompt, {{"not_assessed", reason}});
      job.hand = court::Hand::NotAssessed, job.score = -1;
    } else {
      job.status = "Refresh failed: " + (reason.empty() ? area : reason);
    }
    log_line("%s refresh: %s", area.c_str(), job.status.c_str());
    if (job.status.starts_with("King Alden scored") || job.status.starts_with("Could not be judged"))
      g_verdict_note = job.status, g_verdict_note_until = GetTickCount64() + 20000;
  }
  for (auto& [area, line] : g_webcam_line)
    if (g_auto_generation && !line.empty() && !webcam_jobs[area].process) {
      const std::string title = line.front();
      line.pop_front();
      start_webcam_refresh(area, title, room_current(area), nlohmann::json::array(), true);
    }
  for (const auto& item : g_lineup.due(now_s(), g_min_show)) submit_prompt(item.area, item.prompt);
}

static constexpr float prompt_action_width = 36;
static constexpr float prompt_refresh_gap = 26; // 4 + the 18 px loading ring + 4: every control in a row 4 apart

static void prompt_box(const char* area, const char* hint, Rect r, bool refresh = false) {
  const ShmPrompt* box = nullptr;
  for (auto& wk : g_workers)
    for (auto& p : wk.shm->h.prompts)
      if (!strcmp(p.area, area)) box = &p;
  float p = box ? box->progress : -1;
  bool next = g_pending.count(area) > 0;
  char loading[80];
  snprintf(loading, sizeof loading, "Loading... %d%%%s", (int)(std::max(p, 0.0f) * 100), next ? ", then your prompt goes in" : "");
  ImGui::PushID(area);
  ImDrawList* dl = ImGui::GetWindowDrawList();
  char* buf = g_box_text[area].data();
  const float history_width = r.h + 4;
  if (line_edit("##prompt", {r.x, r.y, r.w - history_width, r.h}, buf, 640, p < 0 && !next ? hint : loading))
    box_enter(area, buf), buf[0] = 0;
  ImGui::SetItemTooltip("Press Enter to submit (up to 150 characters)");
  ring(dl, ImVec2(r.x + r.w + 4, r.y + 4), p);
  ImGui::SetCursorScreenPos(ImVec2(r.x + r.w - r.h, r.y));
  ImGui::PushFont(g_chrome_font, 17);
  ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6, (r.h - ImGui::GetFontSize()) / 2));
  ImGui::SetNextWindowSizeConstraints(ImVec2(300, 0), ImVec2(600, 400));
  ImGui::PushStyleColor(ImGuiCol_Text, 0u);
  bool opened = chrome::combo("##saved", "", ImGuiComboFlags_NoPreview);
  ImGui::PopStyleColor();
  const ImVec2 center{r.x + r.w - r.h / 2, r.y + r.h / 2};
  const ImVec2 chevron[] = {{center.x - 4, center.y - 2}, {center.x, center.y + 2}, {center.x + 4, center.y - 2}};
  dl->AddPolyline(chevron, 3, opened ? chrome::text : chrome::accent, ImDrawFlags_None, 1.8f);
  if (opened) {
    chrome::window_bezel(3);
    const auto& prompts = saved_prompts(area);
    if (prompts.empty()) ImGui::TextDisabled("No saved prompts");
    for (auto& s : prompts)
      if (chrome::wrapped_choice(s.c_str())) show_prompt(area, s);
    ImGui::EndCombo();
  } else {
    ImGui::SetItemTooltip("Saved %s prompts", area);
  }
  ImGui::PopStyleVar();
  ImGui::PopFont();
  if (refresh) {
    std::string target = strip_edges(buf);
    if (target.empty() && box) target = box->current;
    ImGui::SetCursorScreenPos({r.x + r.w + prompt_refresh_gap, r.y});
    ImGui::BeginDisabled(!g_auto_generation || webcam_jobs[area].process || target.empty() || next || p >= 0 || !prompt_worker_ready(1));
    if (chrome::icon_button("##refresh", {prompt_action_width, r.h}, chrome::Glyph::Cycle)) {
      start_webcam_refresh(area, target, box ? box->current : "");
      if (webcam_jobs[area].process) buf[0] = 0;
    }
    ImGui::EndDisabled();
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
      ImGui::SetTooltip("Generate a Worker image and match this %s to it.\n%s",area,webcam_jobs[area].status.c_str());
  }
  ImGui::PopID();
}

// One worker's picture in its SubViewportContainer: stretched over the container with hard pixels, as Godot draws
// it; the wrench, Loading and build-failed overlays; the F1 test buttons; clicking it gives that area the keys.
static void draw_area(int i, Rect r) {
  Worker& w = g_workers[i];
  ShmHeader& h = w.shm->h;
  ImDrawList* dl = ImGui::GetWindowDrawList();
  // Fit the game's picture and use the same rect for pointer hit testing.
  if ((i == 0 || g_stream_mode == StreamMode::JustChilling) && g_lvl.worker < 0 && h.width && h.height) {
    const float scale = std::min(r.w / h.width, r.h / h.height);
    const float width = h.width * scale, height = h.height * scale;
    dl->AddRectFilled(r.min(), r.max(), IM_COL32_BLACK);
    r = {r.x + (r.w - width) * .5f, r.y + (r.h - height) * .5f, width, height};
  }
  ImVec2 mid(r.x + r.w / 2, r.y + r.h / 2);
  editor_area_rect(i, r.x, r.y, r.w, r.h);
  const ImU32 shade = IM_COL32(24, 24, 30, 255); // the switched-off television: dark in every theme, so its words are fixed light ones
  if (i == 0 && game_refreshing()) {
    dl->AddRectFilled(r.min(), r.max(), shade);
    const float s = std::min(90.0f, r.h * 0.4f);
    draw_wrench(dl, {mid.x, mid.y - s / 3}, s, IM_COL32(230, 180, 60, 255), shade);
    const char* heading = g_refresh.phase == RefreshPhase::Failed ? "Refresh failed" :
                          g_refresh.phase == RefreshPhase::Loading ? "Loading updated game" : "Refreshing game";
    const auto text_size = g_chrome_font->CalcTextSizeA(19, FLT_MAX, 0, heading);
    shell_text(dl, 19, mid.x - text_size.x / 2, mid.y + s / 2, IM_COL32(255, 244, 252, 255), heading);
    const std::string detail = g_refresh.phase == RefreshPhase::Failed ? g_refresh.status + ". Use Retry beside the Game prompt." :
                               g_refresh.phase == RefreshPhase::Published ? "Preparing the published game" :
                               g_refresh.phase == RefreshPhase::Loading ? g_refresh.title :
                               g_refresh.title + "  ÃƒÆ’Ã†â€™Ãƒâ€ Ã¢â‚¬â„¢ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã†â€™Ãƒâ€šÃ‚Â¢ÃƒÆ’Ã‚Â¢ÃƒÂ¢Ã¢â‚¬Å¡Ã‚Â¬Ãƒâ€¦Ã‚Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¬ÃƒÆ’Ã†â€™ÃƒÂ¢Ã¢â€šÂ¬Ã…Â¡ÃƒÆ’Ã¢â‚¬Å¡Ãƒâ€šÃ‚Â¢  " + g_generation_status;
    const auto detail_size = g_chrome_font->CalcTextSizeA(15, FLT_MAX, r.w - 40, detail.c_str());
    dl->PushClipRect(r.min(), r.max(), true);
    dl->AddText(g_chrome_font, 15, {mid.x - detail_size.x / 2, mid.y + s / 2 + 28},
                IM_COL32(202, 178, 199, 255), detail.c_str(), nullptr, r.w - 40);
    dl->PopClipRect();
    h.input = {};
    return;
  }
  if (h.frame != w.shown_frame && h.width && h.height) {
    if (!w.tex) {
      glGenTextures(1, &w.tex);
      glBindTexture(GL_TEXTURE_2D, w.tex);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
    glBindTexture(GL_TEXTURE_2D, w.tex);
    if (w.tex_w != (int)h.width || w.tex_h != (int)h.height) {
      w.tex_w = h.width, w.tex_h = h.height;
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w.tex_w, w.tex_h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    }
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, w.tex_w, w.tex_h, GL_RGBA, GL_UNSIGNED_BYTE, w.shm->pixels);
    w.shown_frame = h.frame;
  }
  if (w.tex) { // hard pixels (the backend samples linearly unless told)
    dl->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerNearest, nullptr);
    dl->AddImage((ImTextureID)(intptr_t)w.tex, r.min(), r.max(), ImVec2(0, 1), ImVec2(1, 0));
    dl->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear, nullptr);
  }
  ImGui::PushFont(g_plain, 13);
  if (w.down) {
    dl->AddRectFilled(r.min(), r.max(), shade);
    float s = std::min(90.0f, r.h * 0.4f);
    chrome::repair_wrench(dl, ImVec2(mid.x, mid.y - s / 3), s, shade);
    const char* t = "Crashed: being fixed";
    dl->AddText(ImVec2(mid.x - ImGui::CalcTextSize(t).x / 2, mid.y + s / 2), IM_COL32(240, 240, 240, 255), t);
  } else if (w.loading) {
    dl->AddRectFilled(r.min(), r.max(), IM_COL32(0, 0, 0, 170));
    ImVec2 ts = ImGui::CalcTextSize("Loading...");
    dl->AddText(ImVec2(mid.x - ts.x / 2, mid.y - ts.y / 2), IM_COL32(255, 255, 255, 255), "Loading...");
  }
  if (!w.held.empty()) { // an agent's build waits for this area's free moment
    const char* t = "New build ready: loads at the next loading screen";
    ImVec2 ts = ImGui::CalcTextSize(t);
    dl->AddRectFilled(ImVec2(r.x + 6, r.y + r.h - ts.y - 14), ImVec2(r.x + ts.x + 16, r.y + r.h - 6), IM_COL32(40, 90, 160, 230), 4);
    dl->AddText(ImVec2(r.x + 11, r.y + r.h - ts.y - 10), IM_COL32(255, 255, 255, 255), t);
  }
  if (g_debug && !g_clean_room) {
    ImGui::PushID(i);
    ImGui::SetCursorScreenPos(ImVec2(r.x + 6, r.y + r.h - 26));
    if (ImGui::SmallButton("Crash") && w.proc) send_command(w, CMD_DEBUG_CRASH);
    ImGui::SameLine();
    if (ImGui::SmallButton("Hang") && w.proc) send_command(w, CMD_DEBUG_HANG);
    ImGui::PopID();
    if (g_focus == i) dl->AddRect(r.min(), r.max(), IM_COL32(120, 120, 160, 255), 0.0f, ImDrawFlags_None, 2.0f);
  }
  ImGui::PopFont();

  ImVec2 m = ImGui::GetIO().MousePos;
  bool inside = m.x >= r.x && m.x < r.x + r.w && m.y >= r.y && m.y < r.y + r.h;
  if (ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered() && !ImGui::IsPopupOpen("Animations")) {
    if (inside) g_focus = i, ImGui::ClearActiveID(); // clicking a screen takes the cursor out of a prompt box
    else if (g_focus == i) g_focus = -1;
  }
  ShmInput& in = h.input;
  if (ImGui::GetIO().WantTextInput && g_focus == i) g_focus = -1; // typing in a prompt box never reaches the game
  // game.gd reads the keys wherever the pointer is (Input.is_physical_key_pressed) unless a box has the cursor
  const bool controlling_room = i == 1 && g_stream_mode == StreamMode::JustChilling && g_lvl.worker < 0;
  if (controlling_room && (g_editor || g_open_clips || ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup))) {
    in = {};
    return;
  }
  if (!streamer_customiser_active() && (!g_editor || g_automated || SDL_GetKeyboardFocus() == SDL_GetWindowFromID(g_play_window_id)) &&
      (g_focus == i || ((i == 0 || controlling_room || g_lvl.worker == i) && !ImGui::GetIO().WantTextInput))) { // the area being edited flies its camera
    int n = 0;
    const bool* keys = SDL_GetKeyboardState(&n);
    const bool fighter = i == 0 && uses_platform_fight_pad(h);
    for (int k = 0; k < 512; k++) in.keys[k] = (k < n && keys[k]) || (i == 0 && !fighter && g_pad_keys[k]) || ((i == 0 || controlling_room) && g_test_keys[k]);
    if (fighter) for (int k = 0; k < int(std::size(g_raw_pad)); k++) in.keys[490 + k] = g_raw_pad[k];
    in.mouse_x = (m.x - r.x) / r.w * h.width;
    in.mouse_y = (m.y - r.y) / r.h * h.height;
    SDL_Window* win = SDL_GetWindowFromID(g_play_window_id);
    const bool pointer_active = (i == 0 && g_lvl.worker < 0 ? inside : on_play_canvas(m)) || SDL_GetWindowRelativeMouseMode(win);
    in.mouse_buttons = (pointer_active ? SDL_GetMouseState(nullptr, nullptr) : 0) | (i == 0 ? g_test_buttons | (fighter ? 0 : g_pad_buttons) : 0);
    strncpy_s(in.text, g_text.c_str(), _TRUNCATE);
  } else {
    memset(&in, 0, sizeof in);
  }
}

// The monitor's chat (a RichTextLabel, font 16, autowrap): "[color=#..]who[/color]: text" per row; the row being
// read out is font 21 on a dark yellow band with ">> " in front.
static void draw_chat(ImDrawList* dl, const ShmScreen& sc, Rect r) {
  dl->PushClipRect(r.min(), r.max(), true);
  struct Line {
    std::vector<std::pair<std::string, ImU32>> spans;
    bool reading;
  };
  std::vector<Line> visible;
  float height = 0;
  // The worker publishes the last ten messages. Keep older rows in the tall
  // chat without changing the shared memory format used by running workers.
  static std::deque<ShmChatRow> history;
  static int last_spawn = -1;
  const size_t count = std::min<size_t>(sc.chat_rows, std::size(sc.chat));
  if (last_spawn != g_workers[1].spawns || count < std::size(sc.chat)) history.clear();
  last_spawn = g_workers[1].spawns;
  auto same = [](const ShmChatRow& a, const ShmChatRow& b) {
    return !strcmp(a.who, b.who) && !strcmp(a.colour, b.colour) && !strcmp(a.text, b.text);
  };
  size_t overlap = std::min(count, history.size());
  while (overlap && !std::equal(history.end() - overlap, history.end(), sc.chat, same)) --overlap;
  if (overlap == count) {
    for (size_t i = 0; i < count; ++i) history[history.size() - count + i].reading = sc.chat[i].reading;
  } else {
    history.resize(history.size() - overlap);
    for (auto& older : history) older.reading = 0;
    history.insert(history.end(), sc.chat, sc.chat + count);
    while (history.size() > 32) history.pop_front();
  }
  const size_t start = g_stream_mode == StreamMode::JustChilling ? 0 : history.size() - count;
  for (size_t i = start; i < history.size(); ++i) {
    const ShmChatRow& row = history[i];
    float size = row.reading ? 21.0f : 16.0f;
    std::vector<std::pair<std::string, ImU32>> chars; // one UTF-8 character and its colour
    auto add = [&](const std::string& t, ImU32 c) {
      for (size_t k = 0; k < t.size();) {
        size_t n = 1;
        while (k + n < t.size() && (t[k + n] & 0xC0) == 0x80) n++;
        chars.push_back({t.substr(k, n), c}), k += n;
      }
    };
    if (row.reading) add(">> ", hex("fff2b0"));
    add(row.who, hex(row.colour)), add(std::string(": ") + row.text, row.reading ? IM_COL32_WHITE : chrome::text); // the read row sits on its own dark band
    // words (with the spaces after them), each cut where the colour changes: a span is shaped on its own, as in Godot
    std::vector<std::vector<std::pair<std::string, ImU32>>> lines(1);
    float x = 0;
    for (size_t k = 0; k < chars.size();) {
      size_t e = k;
      while (e < chars.size() && chars[e].first != " ") e++;
      size_t sp = e;
      while (sp < chars.size() && chars[sp].first == " ") sp++;
      std::vector<std::pair<std::string, ImU32>> parts;
      for (size_t q = k; q < sp; q++)
        if (parts.empty() || parts.back().second != chars[q].second) parts.push_back(chars[q]);
        else parts.back().first += chars[q].first;
      float ww = 0, all = 0;
      for (auto& [t, c] : parts) all += text_w(g_pixel, size, t);
      std::string word;
      for (size_t q = k; q < e; q++) word += chars[q].first;
      ww = all - text_w(g_pixel, size, std::string(sp - e, ' '));
      if (x > 0 && x + ww > r.w) lines.emplace_back(), x = 0;
      if (ww > r.w) { // A URL or handle can be wider than the entire panel.
        for (size_t q = k; q < sp; ++q) {
          const float w = text_w(g_pixel, size, chars[q].first);
          if (x > 0 && x + w > r.w) lines.emplace_back(), x = 0;
          lines.back().push_back(chars[q]);
          x += w;
        }
      } else {
        for (auto& part : parts) lines.back().push_back(std::move(part));
        x += all;
      }
      k = sp;
    }
    for (auto& spans : lines) {
      visible.push_back({std::move(spans), row.reading != 0});
      height += row.reading ? 26.f : 20.f;
    }
  }
  size_t first = 0;
  while (first < visible.size() && height > r.h)
    height -= visible[first++].reading ? 26.f : 20.f;
  float y = r.y;
  for (size_t i = first; i < visible.size(); ++i) {
    const auto& line = visible[i];
    const float size = line.reading ? 21.f : 16.f, lh = line.reading ? 26.f : 20.f;
    float x = r.x;
    if (line.reading) {
      float end = x;
      for (const auto& [t, col] : line.spans) end += text_w(g_pixel, size, t);
      dl->AddRectFilled({x, y}, {end, y + lh}, hex("4a3d12"));
    }
    for (const auto& [t, col] : line.spans) {
      text_at(dl, g_pixel, size, x, y, col, t);
      x += text_w(g_pixel, size, t);
    }
    y += lh;
  }
  dl->PopClipRect();
}

// Over the television: the idle warning (yellow) and the last 20 s countdown (red) in its middle, or the auto-player's
// goal and plan along its top. The words are the game worker's (game/game.cpp Watch); the shell only draws them.
static void goal_line(ImDrawList* dl, Rect r) {
  if (g_goal.empty() || !g_workers[0].proc || g_workers[0].down || game_refreshing()) return;
  bool warn = g_goal.rfind("No input", 0) == 0, count = g_goal.rfind("No input:", 0) == 0;
  float size = warn ? 20.0f : 13.0f, lh = size + 4;
  std::vector<std::string> lines = wrap(g_pixel, size, g_goal, r.w - 24);
  float h = lines.size() * lh + 8, y = warn ? r.y + (r.h - h) / 2 : r.y;
  dl->AddRectFilled(ImVec2(r.x, y), ImVec2(r.x + r.w, y + h), IM_COL32(0, 0, 0, 180));
  for (auto& l : lines) text_at(dl, g_pixel, size, warn ? r.x + (r.w - text_w(g_pixel, size, l)) / 2 : r.x + 12, y + 4, hex(count ? "ff6a4a" : warn ? "ffd04a" : "9dffb0"), l), y += lh;
}

static GLuint g_coin_icon;
static court::Sheets g_court_sheets;

static void own_texture_filter(const ImDrawList*, const ImDrawCmd*) {
  static const auto bind = (void (APIENTRY*)(GLuint, GLuint))SDL_GL_GetProcAddress("glBindSampler");
  if (bind) bind(0, 0);
}

static GLuint shell_icon_texture(const char* name, int expected_width, int expected_height, bool smooth = false) {
  const std::string asset = std::string("assets/menus/") + name;
  int width, height, channels;
  auto* pixels = stbi_load(res_path("res://" + asset).c_str(), &width, &height, &channels, 4);
  if (!pixels) pixels = stbi_load(ore_path("../" + asset).c_str(), &width, &height, &channels, 4);
  if (!pixels) return 0;
  if (width != expected_width || height != expected_height) {
    stbi_image_free(pixels);
    return 0;
  }
  GLuint tex;
  glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
  if (smooth) {
    if (auto make = (void (APIENTRY*)(GLenum))SDL_GL_GetProcAddress("glGenerateMipmap")) make(GL_TEXTURE_2D);
    else return stbi_image_free(pixels), tex;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  }
  stbi_image_free(pixels);
  return tex;
}

static void draw_tip_settings() {
  using State = TipFeed::State;
  static bool saved_tried = false; // once per run: connect with the details saved last time
  if (!saved_tried && !g_automated) {
    saved_tried = true;
    std::string saved_room, saved_token;
    if (load_tip_login(saved_room, saved_token)) {
      log_line("tips: connecting with the saved StreamElements details");
      g_tip_feed.connect(std::move(saved_room), std::move(saved_token));
    }
  }
  State state = g_tip_feed.state();
  const char* status = "Disconnected";
  switch (state) {
  case State::Off: break;
  case State::Connecting: status = "Connecting to StreamElements"; break;
  case State::Connected: status = "Connected to StreamElements"; break;
  case State::TipsOnly: status = "Connected. Manual tip approvals are unavailable."; break;
  case State::Retrying: status = "Connection lost. Retrying."; break;
  case State::Rejected: status = "Connection rejected. Check the Account ID and JWT."; break;
  case State::Disconnecting: status = "Disconnecting"; break;
  }
  ImGui::SetCursorScreenPos({1176, 22});
  if (chrome::action(state == State::Connected || state == State::TipsOnly ? "Tips on" : "Tips", {80, 19}))
    ImGui::OpenPopup("StreamElements tips");
  ImGui::SetItemTooltip("%s", status);
  static char room[128], token[4096];
  if (!chrome::modal("StreamElements tips", ImGuiWindowFlags_AlwaysAutoResize)) return;
  ImGui::TextUnformatted(status);
  if (state == State::Connected || state == State::TipsOnly)
    ImGui::Text("Chat %s   Subscriptions %s", g_tip_feed.chat_connected() ? "connected" : "unavailable",
                g_tip_feed.activity_connected() ? "connected" : "unavailable");
  const auto align_buttons = [](std::initializer_list<const char*> others) {
    const auto& style = ImGui::GetStyle();
    float width = ImGui::CalcTextSize("Close").x + 2 * style.FramePadding.x;
    for (const char* label : others) width += ImGui::CalcTextSize(label).x + 2 * style.FramePadding.x + style.ItemSpacing.x;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.f, ImGui::GetContentRegionAvail().x - width));
  };
  if (state == State::Off || state == State::Rejected) {
    const float input_x = ImGui::GetCursorPosX() + ImGui::CalcTextSize("Account ID").x + 20;
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Account ID");
    ImGui::SameLine(input_x);
    ImGui::SetNextItemWidth(308);
    chrome::field([&] { return ImGui::InputTextWithHint("##tip_room", "Enter StreamElements account ID", room, sizeof room); });
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("JWT token");
    ImGui::SameLine(input_x);
    ImGui::SetNextItemWidth(308);
    chrome::field([&] { return ImGui::InputTextWithHint("##tip_token", "Enter StreamElements JWT token", token, sizeof token, ImGuiInputTextFlags_Password); });
    auto room_id = strip_edges(room);
    align_buttons({"Connect"});
    ImGui::BeginDisabled(room_id.empty() || !token[0]);
    if (chrome::action("Connect")) {
      std::string tok = strip_edges(token);
      if (!g_automated && !save_tip_login(room_id, tok)) log_line("tips: could not save the StreamElements details");
      g_tip_feed.connect(std::move(room_id), std::move(tok));
      SecureZeroMemory(token, sizeof token);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
  } else if (state != State::Disconnecting) {
    align_buttons({"Disconnect", "Forget saved login"});
    if (chrome::button("Disconnect")) g_tip_feed.disconnect();
    ImGui::SetItemTooltip("Stop for now; Ore connects again with the saved details next time it starts");
    ImGui::SameLine();
    if (chrome::button("Forget saved login")) {
      forget_tip_login();
      g_tip_feed.disconnect();
    }
    ImGui::SetItemTooltip("Disconnect and delete the saved Account ID and JWT from this PC");
    ImGui::SameLine();
  } else align_buttons({});
  if (chrome::button("Close")) {
    SecureZeroMemory(token, sizeof token);
    ImGui::CloseCurrentPopup();
  }
  ImGui::EndPopup();
}

static void draw_tip_alert() {
  if (GetTickCount64() >= g_tip_until) return;
  auto* dl = ImGui::GetForegroundDrawList();
  ImFont* font = g_chrome_font;
  constexpr float wrap_width = 476;
  const auto size = font->CalcTextSizeA(17, FLT_MAX, wrap_width, g_tip_detail.c_str());
  Rect box{388, 24, 504, 52 + size.y};
  panel(dl, box);
  dl->AddRectFilled({box.x + 1, box.y + 10}, {box.x + 4, box.y + box.h - 10}, chrome::accent, 2);
  dl->AddText(font, 21, {box.x + 14, box.y + 10}, chrome::accent, g_tip_title.c_str());
  dl->AddText(font, 17, {box.x + 14, box.y + 40}, chrome::text, g_tip_detail.c_str(), nullptr, wrap_width);
}

struct MemePic { const char* pose; const char* file; float v0, v1; };
static const MemePic kMemes[] = {
    {"arms_wide", "absolute-cinema.png", 0, 1},       {"explain", "ancient-aliens.jpg", 0, 1},
    {"refuse", "drake-hotline-bling.jpg", 0, 0.5f},   {"approve", "drake-hotline-bling.jpg", 0.5f, 1},
    {"pinch", "one-does-not-simply.jpg", 0, 1},       {"slump", "sad-pablo-escobar.jpg", 0, 1},
    {"steeple", "trade-offer.jpg", 0, 1},             {"present", "is-this-a-pigeon.jpg", 0, 1}};
constexpr int kMemeCount = sizeof kMemes / sizeof kMemes[0];
std::string g_meme_dir = "res://library/memes/single/";
int meme_count() { return kMemeCount; }
const char* meme_pose(int at) { return kMemes[((at % kMemeCount) + kMemeCount) % kMemeCount].pose; }
void meme_play(int at) {
  if (g_workers[1].proc) post(g_workers[1], "happened", std::string("pose:") + meme_pose(at));
}

void draw_meme_page() {
  struct Pic { GLuint tex = 0; int w = 0, h = 0; unsigned char* px = nullptr; };
  static Pic pics[kMemeCount], loading[kMemeCount];
  static std::string loaded;
  static std::atomic<int> state{0};
  if (state == 0 && loaded != g_meme_dir) {
    loaded = g_meme_dir, state = 1;
    std::thread([dir = loaded] {
      for (int i = 0, c; i < kMemeCount; i++)
        loading[i].px = stbi_load(res_path(dir + kMemes[i].file).c_str(), &loading[i].w, &loading[i].h, &c, 4);
      state = 2;
    }).detach();
  }
  if (state == 2) {
    for (int i = 0; i < kMemeCount; i++) {
      Pic& p = pics[i];
      if (p.tex) glDeleteTextures(1, &p.tex), p.tex = 0;
      p.w = loading[i].w, p.h = loading[i].h, p.px = loading[i].px, loading[i] = {};
      if (!p.px) continue;
      glGenTextures(1, &p.tex);
      glBindTexture(GL_TEXTURE_2D, p.tex);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, p.w, p.h, 0, GL_RGBA, GL_UNSIGNED_BYTE, p.px);
      stbi_image_free(p.px), p.px = nullptr;
    }
    state = 0;
  }
  constexpr float side = 150, gap = 8, label_h = 22;
  const int columns = std::max(1, static_cast<int>((ImGui::GetContentRegionAvail().x + gap) / (side + gap)));
  ImDrawList* dl = ImGui::GetWindowDrawList();
  ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(gap, gap));
  for (int i = 0; i < kMemeCount; i++) {
    const MemePic& m = kMemes[i];
    if (i % columns) ImGui::SameLine();
    const ImVec2 lo = ImGui::GetCursorScreenPos(), hi{lo.x + side, lo.y + side};
    ImGui::PushID(i);
    if (ImGui::InvisibleButton("##pose", {side, side})) meme_play(i);
    ImGui::PopID();
    const bool hot = ImGui::IsItemHovered();
    ImGui::SetItemTooltip("Click: the streamer does this pose");
    dl->AddRectFilled(lo, hi, chrome::accent_surface, 4);
    if (const Pic& p = pics[i]; p.tex && p.w && p.h) {
      const float ph = p.h * (m.v1 - m.v0), cut = std::min(static_cast<float>(p.w), ph);
      const float u = (1 - cut / p.w) / 2, v = (m.v1 - m.v0) * (1 - cut / ph) / 2;
      dl->AddImageRounded((ImTextureID)(intptr_t)p.tex, lo, hi, {u, m.v0 + v}, {1 - u, m.v1 - v}, IM_COL32_WHITE, 4);
    }
    dl->AddRectFilled({lo.x, hi.y - label_h}, hi, IM_COL32(0, 0, 0, 170), 4, ImDrawFlags_RoundCornersBottom);
    const float name_w = ImGui::CalcTextSize(m.pose).x;
    dl->AddText({lo.x + (side - name_w) / 2, hi.y - label_h + 3}, chrome::text, m.pose);
    dl->AddRect(lo, hi, hot ? chrome::accent : IM_COL32(0, 0, 0, 120), 4, 0, hot ? 2.f : 1.f);
  }
  ImGui::PopStyleVar();
}

static void chilling_controls(ImDrawList* dl, float x, float y, float height) {
  ImGui::SetCursorScreenPos({x, y});
  if (chrome::button("Animations", {126, height}) || g_open_clips) {
    g_open_clips = false;
    ImGui::OpenPopup("Animations");
  }
  ImGui::SetItemTooltip("Search all animations (L)");
  shell_text(dl, 14, x + 136, y + 5, chrome::text,
             "WASD  Walk    P  Auto / pause    Space  Wave    C  Cheer    X  Stop    -  Clean view");
  // Cover the chat temporarily so the avatar stays visible during selection.
  ImGui::SetNextWindowPos({888, 48});
  ImGui::SetNextWindowSize({380, 472});
  if (!ImGui::BeginPopup("Animations")) return;
  static const auto names = actor_clip_names();
  static char query[96]{};
  static std::vector<size_t> results;
  const bool opened = ImGui::IsWindowAppearing();
  ImGui::TextUnformatted("Play an animation");
  ImGui::SameLine(284);
  if (chrome::button("Close", {72, 23})) ImGui::CloseCurrentPopup();
  if (opened) ImGui::SetKeyboardFocusHere();
  ImGui::SetNextItemWidth(-1);
  const bool enter = ImGui::InputTextWithHint("##filter", "Search by name", query, sizeof query, ImGuiInputTextFlags_EnterReturnsTrue);
  const bool changed = ImGui::IsItemEdited() || opened;
  if (changed) {
    std::string match = query;
    std::replace(match.begin(), match.end(), ' ', '_');
    results.clear();
    for (size_t i = 0; i < names.size(); ++i)
      if (match.empty() || ImStristr(names[i].c_str(), nullptr, match.c_str(), nullptr)) results.push_back(i);
  }
  ImGui::Text("%d of %d clips", int(results.size()), int(names.size()));
  ImGui::Separator();
  int selected = enter && !results.empty() ? int(results.front()) : -1;
  if (ImGui::BeginChild("##clips", {0, 0})) {
    if (changed) ImGui::SetScrollY(0);
    if (results.empty()) ImGui::TextUnformatted("No matches. Try a shorter name.");
    ImGuiListClipper rows;
    rows.Begin(int(results.size()));
    while (rows.Step()) for (int i = rows.DisplayStart; i < rows.DisplayEnd; ++i) {
      std::string label = names[results[i]];
      std::replace(label.begin(), label.end(), '_', ' ');
      if (ImGui::Selectable(label.c_str())) selected = int(results[i]);
    }
  }
  ImGui::EndChild();
  if (selected >= 0) {
    post(g_workers[1], "chill_action", names[selected]);
    ImGui::CloseCurrentPopup();
  }
  ImGui::EndPopup();
}

static void draw_ui() {
  ImGuiViewport* vp = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(vp->Pos);
  ImGui::SetNextWindowSize(vp->Size);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0);
  ImGui::PushStyleColor(ImGuiCol_WindowBg, chrome::canvas);
  ImGui::Begin("screen", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                      ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoDocking);
  ImGui::PopStyleColor();
  ImGui::PopStyleVar(2);
  ImDrawList* dl = ImGui::GetWindowDrawList();
  ShmHeader &game = g_workers[0].shm->h, &room = g_workers[1].shm->h;
  const ShmScreen& sc = room.screen;
  bool customise = false;
  if (g_lvl.worker >= 0) { // stage 5c, the level editor: the edited area's edit view over the whole screen
    Rect r{0, 0, 1280, 720};
    draw_area(g_lvl.worker, r);
    if (g_lvl.ready && g_lvl.mode == "level" && g_lvl.rec.contains("edit_grid")) {
      ImGui::SetCursorPos({14, 12});
      ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {10, 5});
      ImGui::PushStyleColor(ImGuiCol_ChildBg, chrome::panel);
      ImGui::BeginChild("##view_tools", {g_lvl.projection == EdProjection::Top ? 570.0f : 225.0f, 37},
                        ImGuiChildFlags_Borders, ImGuiWindowFlags_NoScrollbar);
      ImGui::AlignTextToFramePadding();
      lvl_view_controls();
      ImGui::EndChild();
      ImGui::PopStyleColor();
      ImGui::PopStyleVar();
    }
    ImVec2 m = ImGui::GetIO().MousePos;
    const ShmHeader& h = g_workers[g_lvl.worker].shm->h;
    if (h.width && h.height && ImGui::IsWindowHovered() && !ImGui::IsAnyItemHovered() && ImGui::IsMouseClicked(0) &&
        m.x >= r.x && m.y >= r.y && m.x < r.x + r.w && m.y < r.y + r.h)
      lvl_plan_click((m.x - r.x) / r.w * h.width, (m.y - r.y) / r.h * h.height, h.width, h.height);
  } else if (g_clean_room && g_stream_mode == StreamMode::JustChilling) {
    draw_area(1, {0, 0, 1280, 720});
  } else if (sc.game_only && g_workers[1].proc && stream_game_worker_runs(g_stream_mode)) { // numpad -: the game alone over the whole window
    draw_area(0, {0, 0, 1280, 720});
    goal_line(dl, {0, 0, 1280, 720});
  } else {
    // left column, top down, 4 apart, with the same 12 margin all round: the television, the game's prompt row, the
    // status line, the agent court; the right column shares the 12 top and bottom margins
    constexpr float gap = 4, row_h = 27, band = 18, left_x = 12, left_r = 876, court_h = 66, status_h = 16;
    constexpr float court_y = 708 - court_h, status_y = court_y - gap - status_h, row_y = status_y - gap - row_h;
    constexpr Rect tv{left_x, 12, left_r - left_x, row_y - gap - 12};
    constexpr Rect game_view{tv.x + band, tv.y + band, tv.w - 2 * band, tv.h - 2 * band};
    const bool hud = g_stream_mode == StreamMode::HudEngine;
    viewport_frame(dl, tv, game_view, g_focus == 0);
    { // the stream mode tabs seated in the TV frame's top band, 4 apart, clear of the corner (Studio's top bar switch too)
      ImGui::PushFont(g_chrome_font, 12);
      float x = game_view.x + game_view.w - 6;
      for (StreamMode m : {StreamMode::JustChilling, StreamMode::HudEngine, StreamMode::GamePlaying, StreamMode::GameEngine}) {
        const float w = ImGui::CalcTextSize(stream_mode_label(m)).x + 18;
        x -= w;
        ImGui::SetCursorScreenPos({x, tv.y + 2});
        if (chrome::button(stream_mode_label(m), {w, band - 4}, g_stream_mode == m)) set_stream_mode(m);
        x -= gap;
      }
      ImGui::PopFont();
    }
    const bool chilling = g_stream_mode == StreamMode::JustChilling;
    if (chilling) {
      draw_area(1, game_view);
    } else if (hud) { // OBS keys this pure green out and shows the owner's own game under it: nothing else drawn inside
      dl->AddRectFilled(game_view.min(), game_view.max(), IM_COL32(0, 255, 0, 255));
    } else { // the goal line has its own strip at the top; the game's picture is fitted below it
      constexpr float goal_h = 25; // one goal_line row
      dl->AddRectFilled(game_view.min(), {game_view.x + game_view.w, game_view.y + goal_h}, IM_COL32_BLACK);
      draw_area(0, {game_view.x, game_view.y + goal_h, game_view.w, game_view.h - goal_h});
      chrome::icon(dl, chrome::Glyph::Eye, {23, 22}, 22);
      goal_line(dl, game_view);
    }
    // row under the game view: game prompt, its refresh, Open Studio (usage is Studio's Usage tab)
    const float studio_w = std::ceil(ImGui::CalcTextSize("Open Studio").x) + 2 * ImGui::GetStyle().FramePadding.x + 26; // + icon and its gap
    const float studio_x = hud ? left_r + gap : left_r - studio_w, game_refresh_x = studio_x - gap - prompt_action_width;
    if (stream_game_may_change(g_stream_mode)) {
      prompt_box("game", "Game prompt", {left_x, row_y, game_refresh_x - left_x - prompt_refresh_gap, row_h});
      ImGui::SetCursorScreenPos({game_refresh_x, row_y});
      ImGui::BeginDisabled(g_automated || !g_auto_generation || g_generation_session || g_lvl.worker == 0 ||
                           (game_refreshing() && g_refresh.phase != RefreshPhase::Failed) || refresh_target().empty());
      if (chrome::icon_button("##refresh_game", {prompt_action_width, row_h}, chrome::Glyph::Cycle))
        request_game_refresh();
      ImGui::EndDisabled();
      ImGui::SetItemTooltip("%s the typed or current game with King Alden (F5)",
                            g_refresh.phase == RefreshPhase::Failed ? "Retry regenerating" : "Regenerate");
    } else if (chilling) {
      chilling_controls(dl, left_x, row_y, row_h);
    } else {
      const float locked_w = g_chrome_font->CalcTextSizeA(15, FLT_MAX, 0, "Game locked").x;
      if (chrome::art.button != ImTextureID_Invalid) // the prompt box's shape, empty: the row keeps one input shape
        chrome::button_surface(dl, {left_x, row_y}, {studio_x - gap, row_y + row_h}, chrome::alpha(chrome::field_tint, 223));
      shell_text(dl, 15, left_x + 16, row_y + 4, chrome::muted, "Game locked");
      if (g_pending.count("game") || !g_paid_prompts[0].queue.empty())
        shell_text(dl, 13, left_x + 16 + locked_w + 8, row_y + 6, chrome::muted, "(game prompts wait for Game engine in Studio)");
    }
    if (!hud) {
      ImGui::SetCursorScreenPos({studio_x, row_y});
      if (chrome::action("Open Studio", {studio_w, row_h}, chrome::Glyph::Pick)) g_editor = true;
      ImGui::SetItemTooltip("Open Ore Studio (F2)");
    }
    // one line: the mode on the left, the latest status right-aligned; the status wins the room, neither overlaps
    const ShmHeader& latest = game.screen_status_at > room.screen_status_at ? game : room;
    {
      const char* mode = hud ? "" : sc.mode;
      const char* status = (hud || chilling) ? room.screen_status : latest.screen_status;
      const bool on_game = &latest == &game; // an unseen prompt: "making" only while its generator really runs
      if (!strcmp(status, Boxes::NEW_SAVED) && (on_game ? g_generation_session && !game_refreshing() :
                                                webcam_jobs["streamer"].process || webcam_jobs["room"].process))
        status = on_game ? Boxes::NEW_MAKING_GAME : Boxes::NEW_MAKING;
      if (!hud && !chilling && GetTickCount64() < g_verdict_note_until) status = g_verdict_note.c_str();
      const float mode_w = g_chrome_font->CalcTextSizeA(13, FLT_MAX, 0, mode).x;
      const float status_w = g_chrome_font->CalcTextSizeA(13, FLT_MAX, 0, status).x;
      const float status_x = std::max(left_r - status_w, left_x + std::min(mode_w, 300.0f) + 12);
      dl->PushClipRect({left_x, status_y}, {status_x - 12, status_y + status_h}, true);
      shell_text(dl, 13, left_x, status_y + 1, chrome::muted, mode);
      dl->PopClipRect();
      dl->PushClipRect({status_x, status_y}, {left_r, status_y + status_h}, true);
      shell_text(dl, 13, status_x, status_y + 1, chrome::accent, status);
      dl->PopClipRect();
    }
    static std::atomic<int> waiting{0}, making{0}; // library/work/in and taken, counted once a second off the render thread
    static std::once_flag counting;
    std::call_once(counting, [lib = g_library] {
      std::thread([lib] {
        for (std::error_code ec;; Sleep(1000)) {
          int n[2] = {0, 0};
          for (int i = 0; i < 2; i++)
            for (auto& e : fs::directory_iterator(lib + (i ? "/work/taken" : "/work/in"), ec)) {
              if (e.path().extension() != ".json") continue;
              // a whole unbuilt title (game job, prio "new") is the generation session's, not a part an agent can take
              const auto job = nlohmann::json::parse(std::ifstream(e.path()), nullptr, false);
              n[i] += !(job.is_object() && job.value("area", "") == "game" && job.value("prio", "") == "new");
            }
          waiting = n[0], making = n[1];
          // the pending list's requests (streamer and room with no record yet) and the screen line's wait, off the render thread
          static long long stamp = -1;
          std::error_code e2;
          const long long now_stamp = fs::last_write_time(lib + "/requests.json", e2).time_since_epoch().count() ^
                                      fs::last_write_time(lib + "/prompts.json", e2).time_since_epoch().count();
          if (now_stamp != stamp) {
            stamp = now_stamp;
            const auto asked = nlohmann::json::parse(std::ifstream(lib + "/requests.json"), nullptr, false);
            const auto made = nlohmann::json::parse(std::ifstream(lib + "/prompts.json"), nullptr, false);
            std::vector<court::Pending> list;
            for (const auto& r : asked.is_array() ? asked : nlohmann::json::array()) {
              const std::string area = r.is_object() ? r.value("area", "") : "";
              if ((area != "streamer" && area != "room") || r.contains("word") || r.contains("gear") || !r.value("prompt", nlohmann::json()).is_string()) continue;
              const std::string prompt = r["prompt"];
              if (!(made.is_object() && made.contains(area) && made[area].contains(Lib::norm(prompt)))) list.push_back({area, prompt, "waiting"});
            }
            std::lock_guard lock(g_requests_m);
            g_requests = std::move(list);
          }
          const auto tune = nlohmann::json::parse(std::ifstream(lib + "/tune.json"), nullptr, false);
          g_min_show = tune.is_object() && tune.contains("min_show_s") && tune["min_show_s"].is_number() ? tune["min_show_s"].get<int>() : 60;
        }
      }).detach();
    });
    static int parts_attempted = -1;
    static ULONGLONG parts_retry = 0, parts_stall = 0;
    int parts_code = 0;
    if (g_parts_session && agent_finished(g_parts_session, parts_code)) {
      CloseHandle(g_parts_session);
      g_parts_session = nullptr;
      parts_attempted = parts_code == agent_stopped_code || parts_code == 75 || waiting + making < parts_attempted ? -1 : waiting + making;
      parts_retry = GetTickCount64() + 10000;
      parts_stall = GetTickCount64() + 600000;
      log_line("Background parts: Astra exited %d (see parts.log)", parts_code);
    }
    if (!(waiting + making) || !g_auto_generation) parts_attempted = -1;
    if (g_studio_mechanic.empty() && !g_automated && g_auto_generation && waiting + making > 0 && (waiting + making != parts_attempted || GetTickCount64() >= parts_stall) &&
        !g_parts_session && !g_generation_session && g_generation_queue.empty() && !game_refreshing() &&
        !note_repair_active() && GetTickCount64() >= parts_retry) {
      const auto script = res_path("res://tools/ore_judge.py");
      const char* args[] = {"pythonw.exe", script.c_str(), "--parts", nullptr};
      parts_attempted = waiting + making; // taken jobs too: --parts returns interrupted claims and judges made ones
      g_parts_session = start_agent(args);
      if (!g_parts_session) log_line("Could not start the background parts coordinator (error %lu)", GetLastError());
    }
    // the agent court: Astra, the workers and the background pile, fed once a second
    static court::Sim court_sim;
    static court::Inputs court_in;
    static ULONGLONG court_next = 0, court_last = 0;
    static const bool court_fake = getenv("ORE_COURT_FAKE") != nullptr; // sample jobs for screenshots (see agent_court.cpp)
    static const std::string court_scene = court_fake ? getenv("ORE_COURT_FAKE") : ""; // carry / deny: one handed-in model
    static float cam_mid = 460; // the webcam's centre height, from the last frame's layout
    const ULONGLONG court_now = GetTickCount64();
    if (court_now >= court_next) {
      court_next = court_now + 1000;
      const auto phase = g_generation_session ? g_judge_phase : game.prompts[0].generation;
      const bool waiting_for_planner = g_generation_session ? g_judge_phase == GameGenerationPhase::Idle : !g_generation_queue.empty();
      court_in = {};
      court_in.phase = phase == GameGenerationPhase::Planning || waiting_for_planner ? court::Phase::Planning :
                       phase == GameGenerationPhase::Building ? court::Phase::Building : court::Phase::Idle;
      court_in.repair = note_repair_active();
      court_in.parts = g_parts_session != nullptr;
      court_in.waiting = waiting, court_in.making = making;
      court_in.tried = !g_parts_session && waiting + making == parts_attempted; // Astra looked at these and kept them pending
      if (!g_shared_task.empty()) court_in.judge_task = g_shared_task, court_in.jobs = g_shared_jobs;
      else {
        court_in.jobs = g_session_jobs;
        if (g_generation_session) court_in.judge_task = (g_judge_phase == GameGenerationPhase::Building ? "Building " :
                                                         g_judge_phase == GameGenerationPhase::Planning ? "Planning " : "Starting ") + g_generation_title;
        else if (court_in.repair) court_in.judge_task = "Starting repair " + active_repair_note();
        else if (g_parts_session) court_in.judge_task = "Checking background parts";
        else if (waiting_for_planner) court_in.judge_task = "Plan queued";
        else if (g_auto_generation && g_usage_display.worker_live()) court_in.judge_task = "Worker session active / awaiting task details";
      }
      bool worker_job = false;
      for (const auto& [area, job] : webcam_jobs) { // Worker streamer and room pictures
        if (!job.process && job.status.empty()) continue;
        court_in.jobs.push_back({"webcam-" + area, "ore-picture", "New " + area + " picture: " + job.status, false,
                                 job.process ? court::JobState::Live : job.status.starts_with("Saved ") ? court::JobState::Ok : court::JobState::Error, job.hand, job.score});
        worker_job |= job.process != nullptr;
      }
      if (platform_fighter_title_process) {
        court_in.jobs.push_back({"platform-fighter-title", "ore-picture",
                                 "Title art: " + platform_fighter_titles.front().title});
        worker_job = true;
      }
      for (const auto& pr : room.prompts) // the room worker building a new streamer or room
        if (pr.progress >= 0 && (!strcmp(pr.area, "streamer") || !strcmp(pr.area, "room")))
          court_in.jobs.push_back({std::string("build-") + pr.area, "ore-builder", std::string("Loading ") + pr.area + ": " + pr.current});
      for (const auto& j : court_in.jobs) worker_job |= court::is_worker(j.worker) && j.state == court::JobState::Live;
      if (g_auto_generation && !worker_job && g_usage_display.worker_live())
        court_in.jobs.push_back({"picture-live", "ore-picture", "Creating artwork"});
      court_in.cam_x = (chilling ? 444 : 1078) - left_x, court_in.cam_y = (chilling ? 300 : cam_mid) - court_y;
      if (court_fake) court::fake_jobs(court_in, court_now, court_scene);
    }
    const bool scene = court_scene == "carry" || court_scene == "deny";
    if (court_fake && !scene && !court_last) // start mid-story, agents already out at their stations
      for (int i = 0; i < 500; ++i) court_sim.step(.05f, court_in);
    if (court::fake_moment(court_sim, court_scene)) g_court_moment = true; // a fake scene holds still at its picture moment
    else court_sim.step(court_last ? (court_now - court_last) / 1000.0f : 0, court_in);
    for (const auto& id : court_sim.landed) // an approved model reached the webcam: its streamer or room goes on now
      if (id.rfind("webcam-", 0) == 0) g_lineup.release(id.substr(7), now_s());
    court_last = court_now;
    court::draw(dl, left_x, court_y, left_r - left_x, court_h, court_sim, court_in, g_court_sheets);
    draw_nickname_ask(left_x + 20, court_y + 4);
    draw_king_verdicts(left_x + 34, court_y, court_h);
    g_usage_display.draw_coins(g_chrome_font, g_coin_icon, 124, court_y + 3); // beside Astra's throne, before the sleepers
    // right column (x 888..1268), laid out from the bottom up, 4 apart: the room row, the streamer row, the prompt
    // label, the switch, the webcam, the chat input, the chat box; the chat box takes what is left
    constexpr float right_band = 9;
    const float label_h = g_chrome_font->CalcTextSizeA(13, FLT_MAX, 380, sc.prompt_label).y;
    const float y_room = 708 - row_h, y_box = y_room - gap - row_h, y_label = y_box - gap - label_h, y_switch = y_label - gap - row_h,
                y_cam = y_switch - gap - 265, y_say = (chilling ? y_switch : y_cam) - gap - row_h;
    const float mon_h = y_say - gap - 12;
    viewport_frame(dl, {888, 12, 380, mon_h}, {888 + right_band, 12 + right_band, 380 - 2 * right_band, mon_h - 2 * right_band}, false);
    if (!chrome::icon(dl, chrome::Glyph::Eye, {906, 30}, 16))
      dl->AddQuadFilled({906,24},{912,30},{906,36},{900,30}, chrome::accent);
    shell_text(dl, 17, 917, 22, chrome::text, "Live chat");
    dl->AddLine({900, 43}, {1256, 43}, chrome::edge);
    draw_chat(dl, sc, {900, 47, 356, mon_h - 55});
    ImGui::SetCursorScreenPos({1038, 22});
    if (chrome::action("Webcam queue", {134, 19})) ImGui::OpenPopup("Webcam queue");
    ImGui::SetNextWindowPos({880, 22}, ImGuiCond_Appearing, {1, 0});
    ImGui::SetNextWindowSizeConstraints({360, 45}, {360, 320});
    if (ImGui::BeginPopup("Webcam queue")) {
      ImGui::TextUnformatted("Coming up on the webcam");
      ImGui::Separator();
      std::vector<std::string> coming;
      if (getenv("ORE_PENDING_FAKE")) // screenshots: three entries
        coming = court::pending_lines({{"streamer", "a frog knight", "modelling"}, {"room", "neon arcade loft", "waiting"}, {"streamer", "pvstelblu", "ready 42s"}});
      else {
        std::vector<court::Pending> running, requests;
        for (const auto& [area, job] : webcam_jobs)
          if (job.process)
            running.push_back({area, job.prompt, job.hand == court::Hand::Denied ? "denied-remaking (" + std::to_string(job.score) + "/10)" :
                                                 job.hand == court::Hand::NotAssessed ? "not judged: trying again" : job.hand == court::Hand::In ? "judging" :
                                                 job.status.starts_with("Matching") ? "modelling" : "picture"});
        {
          std::lock_guard lock(g_requests_m);
          for (const auto& r : g_requests)
            if (Lib::norm(r.prompt) != room_current(r.area)) requests.push_back(r);
        }
        coming = court::pending_lines(court::pending(running, g_lineup, now_s(), g_min_show, requests), SIZE_MAX);
      }
      if (coming.empty()) ImGui::TextUnformatted("No pending requests");
      for (const auto& line : coming) ImGui::TextWrapped("%s", line.c_str());
      ImGui::EndPopup();
    }
    chrome::icon(dl, chrome::Glyph::Eye, {1258, mon_h + 6}, 18);
    if (!g_automated || g_shot_menus) draw_tip_settings();
    static char say[640];
    if (line_edit("##say", {888, y_say, 380, row_h}, say, sizeof say, "Type in chat: the streamer answers")) { // be a viewer
      if (strspn(say, " \t") != strlen(say) && g_workers[1].proc) {
        post(g_workers[1], "chat_in", say);
        if (!g_automated) g_commentary.chat({StreamAudience::Chat, "", "you", say}, GetTickCount64());
      }
      say[0] = 0;
    }
    const Rect webcam = chilling ? game_view : Rect{888 + right_band, y_cam + right_band, 380 - 2 * right_band, 247};
    if (!chilling) {
      cam_mid = webcam.y + webcam.h / 2;
      viewport_frame(dl, {888, y_cam, 380, 265}, webcam, g_focus == 1);
      draw_area(1, webcam);
      chrome::icon(dl, chrome::Glyph::Eye, {1258, y_cam + 257}, 17);
    }
    if (g_workers[1].proc && !g_workers[1].down) {
      float y = webcam.y + 6;
      for (const auto& job : room.prompts) {
        if (!job.area[0] || job.progress < 0) continue;
        bool painting = !strcmp(job.area, "streamer");
        const char* action = painting ? "Loading avatar" : "Loading room";
        const float x = webcam.x + 6;
        const float width = g_chrome_font->CalcTextSizeA(15, FLT_MAX, 0, action).x;
        dl->AddRectFilled({x, y}, {x + width + 38, y + 26}, chrome::panel, 4);
        prompt_art(dl, {x + 3, y + 3}, painting);
        shell_text(dl, 15, x + 28, y + 5, chrome::text, action);
        y += 29;
      }
    }
    auto speech_caption = g_automated ? std::string() : g_commentary.caption();
    if (!speech_caption.empty() || sc.caption[0]) {
      std::vector<std::string> lines = wrap(g_russo, 34, speech_caption.empty() ? sc.caption : speech_caption, webcam.w);
      float y = webcam.y + webcam.h - lines.size() * 42.0f;
      for (auto& l : lines) {
        float x = webcam.x + (webcam.w - text_w(g_russo, 34, l)) / 2;
        for (int a = 0; a < 16; a++) text_at(dl, g_russo, 34, x + 5 * cosf(a * 0.3927f), y + 5 * sinf(a * 0.3927f), IM_COL32_BLACK, l);
        text_at(dl, g_russo, 34, x, y, IM_COL32_WHITE, l);
        y += 42;
      }
    }
    ImGui::SetCursorScreenPos(ImVec2(888, y_switch));
    if (ImGui::InvisibleButton("##auto_generation", ImVec2(380, row_h), ImGuiButtonFlags_PressedOnClick)) {
      set_auto_generation(!g_auto_generation);
      auto settings = read_library("tune.json");
      if (settings.is_object()) {
        settings.erase("workers_stopped");
        settings["auto_generation"] = g_auto_generation;
      }
      if (!settings.is_object() || !write_atomic(g_library + "/tune.json", settings.dump(2)))
        g_generation_status = "Could not save Auto Generation setting";
    }
    ImGui::SetItemTooltip("Switch off to cancel generation, repairs and webcam refreshes immediately.\n%s", g_generation_status.c_str());
    if (ImGui::BeginPopupContextItem("generation_settings")) {
      chrome::window_bezel(3);
      auto settings = read_library("tune.json");
      bool helper = json_get(settings, "ask_ai") == true;
      if (ImGui::Checkbox("Ask Worker for prompt help", &helper) && settings.is_object()) {
        settings["ask_ai"] = helper;
        if (!write_atomic(g_library + "/tune.json", settings.dump(2))) g_generation_status = "Could not save setting";
      }
      bool made_up = g_made_up_chat;
      if (ImGui::Checkbox("Made-up chat (pretend viewers, only while Twitch chat is not connected)", &made_up) && settings.is_object()) {
        settings["made_up_chat"] = made_up;
        if (write_atomic(g_library + "/tune.json", settings.dump(2))) g_made_up_chat = made_up;
        else g_generation_status = "Could not save setting";
      }
      ImGui::EndPopup();
    }
    bool on = g_auto_generation;
    std::string ask = on ? "Auto Generation: ON" : "Auto Generation: OFF";
    const auto detail = !g_asset_request.empty() ? std::string("Image requested") : g_generation_status;
    if (!detail.empty()) ask += "   " + detail;
    const ImVec2 switch_lo{888, y_switch}, switch_hi{1268, y_switch + row_h};
    const float mid = y_switch + row_h / 2;
    if (chrome::art.button != ImTextureID_Invalid)
      chrome::button_surface(dl, switch_lo, switch_hi, chrome::alpha(chrome::field_tint, 225));
    else
      dl->AddRectFilled(switch_lo, switch_hi, chrome::panel, 5);
    dl->PushClipRect({888, y_switch}, {1218, y_switch + row_h}, true);
    shell_text(dl, 13, 888 + 16, mid - 7, chrome::art.button != ImTextureID_Invalid ? chrome::button_text : chrome::text, ask.c_str());
    dl->PopClipRect();
    dl->AddRectFilled({1222, mid - 8}, {1254, mid + 8}, on ? chrome::accent_surface : chrome::edge, 8);
    dl->AddRect({1222, mid - 8}, {1254, mid + 8}, chrome::rail, 8);
    const float knob = on ? 1246.f : 1230.f;
    dl->AddCircleFilled({knob, mid}, 6, on ? chrome::ready : chrome::muted);
    dl->AddText(g_chrome_font, 13, {888, y_label}, chrome::muted, sc.prompt_label, nullptr, 380); // in the status lines' font
    // both prompt rows share one field width, so ring, refresh and customise form straight columns
    constexpr float customize_x = 1268 - prompt_action_width;
    constexpr float prompt_w = customize_x - gap - 888 - prompt_refresh_gap - prompt_action_width;
    prompt_box("streamer", "Streamer prompt", {888, y_box, prompt_w, row_h}, true);
    ImGui::SetCursorScreenPos({customize_x, y_box});
    customise = chrome::icon_button("##customise", {prompt_action_width, row_h}, chrome::Glyph::Person);
    ImGui::SetItemTooltip("Customise the streamer");
    prompt_box("room", "Room prompt", {888, y_room, prompt_w, row_h}, true);
  }
  streamer_customiser(customise);
  if (!g_automated && !g_clean_room) draw_tip_alert();
  if (g_debug && !g_clean_room) { // F1: what the stage 1 screen showed
    ImGui::PushFont(g_plain, 13);
    std::string line;
    for (int i = 0; i < 2; i++) {
      char t[160];
      Worker& w = g_workers[i];
      snprintf(t, sizeof t, "%s: %s, build %d, %.1f fps, audio %s    ", i ? "Room" : "Game", worker_state_text(w), w.build, w.fps, w.shm->h.audio);
      line += t;
    }
    line += "click an area to give it the keys; F1 hides this, F2 editor, F3 quick note";
    dl->AddRectFilled(ImVec2(0, 0), ImVec2(1280, 18), IM_COL32(0, 0, 0, 200));
    dl->AddText(ImVec2(6, 2), IM_COL32(230, 230, 230, 255), line.c_str());
    ImGui::PopFont();
  }
  ImGui::End();
}

static int godot_key(SDL_Keycode k) { // SDL key -> Godot's Key code (stream.gd's _input and _press read these)
  if (k >= 'a' && k <= 'z') return (int)(k - 32);
  if (k >= 32 && k < 127) return (int)k;
  const int S = 1 << 22; // Godot's KEY_SPECIAL
  switch (k) {
  case SDLK_ESCAPE: return S + 1;
  case SDLK_TAB: return S + 2;
  case SDLK_BACKSPACE: return S + 4;
  case SDLK_RETURN: return S + 5;
  case SDLK_KP_ENTER: return S + 6;
  case SDLK_INSERT: return S + 7;
  case SDLK_DELETE: return S + 8;
  case SDLK_HOME: return S + 13;
  case SDLK_END: return S + 14;
  case SDLK_LEFT: return S + 15;
  case SDLK_UP: return S + 16;
  case SDLK_RIGHT: return S + 17;
  case SDLK_DOWN: return S + 18;
  case SDLK_PAGEUP: return S + 19;
  case SDLK_PAGEDOWN: return S + 20;
  case SDLK_LSHIFT: case SDLK_RSHIFT: return S + 21;
  case SDLK_LCTRL: case SDLK_RCTRL: return S + 22;
  case SDLK_LGUI: case SDLK_RGUI: return S + 23;
  case SDLK_LALT: case SDLK_RALT: return S + 24;
  case SDLK_CAPSLOCK: return S + 25;
  case SDLK_KP_MULTIPLY: return S + 0x81;
  case SDLK_KP_DIVIDE: return S + 0x82;
  case SDLK_KP_MINUS: return S + 0x83;
  case SDLK_KP_PERIOD: return S + 0x84;
  case SDLK_KP_PLUS: return S + 0x85;
  }
  if (k >= SDLK_KP_1 && k <= SDLK_KP_9) return S + 0x87 + (int)(k - SDLK_KP_1);
  if (k == SDLK_KP_0) return S + 0x86;
  if (k >= SDLK_F1 && k <= SDLK_F12) return S + 28 + (int)(k - SDLK_F1);
  return 0;
}

void inject_look(float dx, float dy) { g_look[0] += dx, g_look[1] += dy; } // as the captured mouse moving (self-test)
void inject_event(const std::string& name, const std::string& what) { if (g_workers[0].proc) post(g_workers[0], name, what); }

void inject_key(int code, bool typing, int scancode) { // a key press to both workers (also the self-test's keys)
  if (g_stream_mode == StreamMode::JustChilling) {
    if (typing || g_editor) return;
    if (code == '-' || code == godot_key(SDLK_KP_MINUS)) g_clean_room = !g_clean_room;
    else if (code == godot_key(SDLK_ESCAPE)) g_clean_room = false;
    else if (code == 'L' && !g_clean_room) g_open_clips = true;
    else if (code == 'P') post(g_workers[1], "chill_action", "pace");
    else if (code == 'X') post(g_workers[1], "chill_action", "stop");
    else if (code == 'C' || code == ' ') post(g_workers[1], "chill_action", code == 'C' ? "cheer" : "wave");
    return;
  }
  std::string what = std::to_string(code) + (typing ? " 1 " : " 0 ") + std::to_string(scancode);
  for (auto& w : g_workers)
    if (w.proc) post(w, "key", what);
}

// stream.gd _input, the shell's part: what the window receives goes to the workers as it is (a key press with
// whether a text box has the cursor, the mouse's movement and buttons); F11 and F1 are the window's own.
static void input_event(SDL_Window* win, const SDL_Event& e, bool pointer_active) {
  if (e.type == SDL_EVENT_GAMEPAD_ADDED && !g_pad) g_pad = SDL_OpenGamepad(e.gdevice.which);
  if (e.type == SDL_EVENT_GAMEPAD_REMOVED && g_pad && SDL_GetGamepadID(g_pad) == e.gdevice.which) {
    SDL_CloseGamepad(g_pad), g_pad = nullptr;
    int n = 0;
    if (SDL_JoystickID* ids = SDL_GetGamepads(&n)) g_pad = n ? SDL_OpenGamepad(ids[0]) : nullptr, SDL_free(ids); // another one still plugged in
  }
  if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
    bool alt = (e.key.mod & SDL_KMOD_ALT) != 0;
    if (e.key.key == SDLK_F11 || (e.key.key == SDLK_RETURN && alt)) {
      SDL_SetWindowFullscreen(win, !(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN));
      return;
    }
    if (streamer_customiser_active()) return;
    if (e.key.key == SDLK_F1) {
      g_debug = !g_debug;
      return;
    }
    if (e.key.key == SDLK_F5) {
      std::lock_guard lock(g_lock);
      request_game_refresh(); // does nothing outside Game engine
      return;
    }
    if (e.key.key == SDLK_F2) { // the editor (stage 5a); the Play button also goes back
      if (g_lvl.worker < 0) g_editor = !g_editor;
      else g_lvl.msg = "leave the level editor first (Leave)"; // the edit view is not the play screen
      return;
    }
    if (e.key.key == SDLK_F3) { // a quick bug note of the area under the pointer
      quick_note(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y);
      return;
    }
    if (int code = godot_key(e.key.key); code && g_lvl.worker < 0) { std::lock_guard lock(g_lock); inject_key(code, ImGui::GetIO().WantTextInput, e.key.scancode); } // the level editor's keys are its own
  }
  if (streamer_customiser_active()) return;
  if (e.type == SDL_EVENT_MOUSE_MOTION) g_motion[0] += e.motion.xrel, g_motion[1] += e.motion.yrel;
  if (e.type == SDL_EVENT_MOUSE_MOTION && SDL_GetWindowRelativeMouseMode(win)) g_look[0] += e.motion.xrel, g_look[1] += e.motion.yrel;
  std::lock_guard lock(g_lock); // the self-test thread posts under it too
  if (e.type == SDL_EVENT_TEXT_INPUT && g_lvl.worker < 0 && !g_editor && !ImGui::GetIO().WantTextInput && g_workers[0].proc)
    post(g_workers[0], "npc_text", e.text.text);
  if (pointer_active && e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && g_workers[1].proc) post(g_workers[1], "click", "");
  if (pointer_active && e.type == SDL_EVENT_MOUSE_WHEEL && e.wheel.y != 0 && g_workers[0].proc)
    post(g_workers[0], "wheel", e.wheel.y > 0 ? "-1" : "1"); // the sandbox's hotbar
}



// The controller as the keyboard and mouse (core/pad.h): held keys, a press per new button, the right stick as mouse look.
static void read_pad(SDL_Window* win) {
  static uint64_t last = SDL_GetTicksNS();
  const uint64_t now = SDL_GetTicksNS();
  const float dt = std::min((now - last) / 1e9f, 0.1f);
  last = now;
  uint8_t was[512];
  memcpy(was, g_pad_keys, sizeof was);
  memset(g_pad_keys, 0, sizeof g_pad_keys), g_pad_buttons = 0;
  std::fill(std::begin(g_raw_pad), std::end(g_raw_pad), 0);
  static uint8_t latch_keys[512], latch_raw[std::size(g_raw_pad)], latch_rt;
  static bool off = true;
  static int right_stick = 0;
  std::lock_guard lock(g_lock);
  const Worker& game = g_workers[0];
  const bool to_game = pad_to_game(g_pad, (SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS) != 0, streamer_customiser_active(),
                                   g_lvl.worker >= 0, g_focus, ImGui::GetIO().WantTextInput,
                                   !game_refreshing() && game.proc && game.shm && !game.loading && !game.swapping);
  const bool fresh = off;
  off = !to_game;
  if (!to_game) {
    right_stick = 0;
    return;
  }
  auto axis = [](SDL_GamepadAxis a) { return SDL_GetGamepadAxis(g_pad, a) / 32767.0f; };
  for (const PadKey& p : kPadKeys)
    if (p.axis != SDL_GAMEPAD_AXIS_INVALID ? axis(p.axis) * p.dir > kPadDeadzone : SDL_GetGamepadButton(g_pad, p.button)) g_pad_keys[p.key] = 1;
  auto button = [](SDL_GamepadButton b) { return SDL_GetGamepadButton(g_pad,b); };
  const float lx = axis(SDL_GAMEPAD_AXIS_LEFTX), ly = axis(SDL_GAMEPAD_AXIS_LEFTY);
  const bool active = std::hypot(lx,ly) > .20f, sx = active && std::abs(lx) > .20f, sy = active && std::abs(ly) > .56f;
  g_raw_pad[0] = sx ? lx > 0 : button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
  g_raw_pad[1] = sx ? lx < 0 : button(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
  g_raw_pad[2] = sy ? ly < 0 : button(SDL_GAMEPAD_BUTTON_DPAD_UP);
  g_raw_pad[3] = sy ? ly > 0 : button(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
  g_raw_pad[4] = button(SDL_GAMEPAD_BUTTON_SOUTH);
  g_raw_pad[5] = button(SDL_GAMEPAD_BUTTON_EAST);
  g_raw_pad[6] = button(SDL_GAMEPAD_BUTTON_WEST);
  g_raw_pad[7] = button(SDL_GAMEPAD_BUTTON_NORTH);
  g_raw_pad[8] = button(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
  g_raw_pad[9] = axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > .35f;
  g_raw_pad[10] = button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
  g_raw_pad[11] = button(SDL_GAMEPAD_BUTTON_START);
  g_raw_pad[12] = sx ? std::abs(lx) > .72f : button(SDL_GAMEPAD_BUTTON_DPAD_LEFT) || button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
  right_stick = pad_stick(axis(SDL_GAMEPAD_AXIS_RIGHTX), axis(SDL_GAMEPAD_AXIS_RIGHTY), right_stick);
  for (int d = 0; d < 4; d++) g_raw_pad[13 + d] = right_stick == d + 1;
  g_raw_pad[17] = axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > kPadDeadzone;
  g_raw_pad[18] = button(SDL_GAMEPAD_BUTTON_DPAD_UP);
  g_raw_pad[19] = button(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
  g_raw_pad[20] = button(SDL_GAMEPAD_BUTTON_DPAD_LEFT) || button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
  g_raw_pad[21] = button(SDL_GAMEPAD_BUTTON_RIGHT_STICK);
  uint8_t rt = axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > kPadDeadzone;
  pad_gate(g_pad_keys, latch_keys, 512, fresh);
  pad_gate(g_raw_pad, latch_raw, int(std::size(g_raw_pad)), fresh);
  pad_gate(&rt, &latch_rt, 1, fresh);
  if (rt) g_pad_buttons = SDL_BUTTON_LMASK;
  const float rx = axis(SDL_GAMEPAD_AXIS_RIGHTX), ry = axis(SDL_GAMEPAD_AXIS_RIGHTY), m = std::hypot(rx, ry);
  if (m > kPadDeadzone) { // as the mouse moving: 800 pixels a second at full tilt (about 2.4 turns of 0.003 rad a pixel)
    const float s = (m - kPadDeadzone) / (1 - kPadDeadzone) / m * 800.0f * dt;
    g_look[0] += rx * s, g_look[1] += ry * s;
  }
  if (game.shm && uses_platform_fight_pad(game.shm->h)) return;
  for (int k = 0; k < 512; k++)
    if (g_pad_keys[k] && !was[k])
      if (int code = godot_key(SDL_GetKeyFromScancode((SDL_Scancode)k, SDL_KMOD_NONE, false))) post(g_workers[0], "key", std::to_string(code) + " 0 " + std::to_string(k));
}

static void feed_workers(SDL_Window* win) { // once a frame: the pointer over the window, the mouse's movement, the debug switch
  ImVec2 m = ImGui::GetIO().MousePos;
  bool focused = g_test_focus >= 0 ? g_test_focus == 1 : (SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS) != 0;
  float gx = 0, gy = 0;
  SDL_GetGlobalMouseState(&gx, &gy);
  static float last_gx = gx, last_gy = gy;
  const SDL_Point global{(int)gx, (int)gy};
  SDL_Rect desk{};
  const bool away = !g_automated && !(SDL_GetWindowFlags(win) & SDL_WINDOW_MOUSE_FOCUS) &&
                    SDL_GetDisplayBounds(SDL_GetDisplayForPoint(&global), &desk) && desk.w > 0 && desk.h > 0;
  if (away) g_motion[0] = gx - last_gx, g_motion[1] = gy - last_gy;
  last_gx = gx, last_gy = gy;
  for (auto& w : g_workers) {
    w.shm->h.window_mouse[0] = std::clamp(m.x / kPlayWidth, 0.0f, 1.0f), w.shm->h.window_mouse[1] = std::clamp(m.y / kPlayHeight, 0.0f, 1.0f);
    if (away && &w == &g_workers[1])
      w.shm->h.window_mouse[0] = std::clamp((gx - desk.x) / desk.w, 0.0f, 1.0f), w.shm->h.window_mouse[1] = std::clamp((gy - desk.y) / desk.h, 0.0f, 1.0f);
    w.shm->h.debug = g_debug;
    w.shm->h.building = g_build_proc != nullptr;
    w.shm->h.focused = focused;
    w.shm->h.typing = ImGui::GetIO().WantTextInput || g_test_typing;
    w.shm->h.pad = g_pad != nullptr;
    w.shm->h.idle_hold = g_editor || streamer_customiser_active() || g_lvl.worker >= 0 ||
                       std::any_of(g_pending.begin(), g_pending.end(), [](const auto& p) { return p.first != "game" || stream_game_may_change(g_stream_mode); }) || // a held game prompt is not loading
                       std::any_of(std::begin(g_workers), std::end(g_workers), [](const Worker& x) { // the editor, a prompt loading
      return x.loading || x.swapping || std::any_of(std::begin(x.shm->h.prompts), std::end(x.shm->h.prompts), [](const ShmPrompt& p) { return p.area[0] && p.progress >= 0; });
    });
  }
  // stream.gd _mouse: the game asks for mouse look; captured, the mouse never presses or hovers the stream UI
  bool look = focused && !streamer_customiser_active() && !game_refreshing() && g_workers[0].proc && g_workers[0].shm->h.mouse_look;
  if (look != SDL_GetWindowRelativeMouseMode(win)) {
    SDL_SetWindowRelativeMouseMode(win, look);
    if (look) ImGui::ClearActiveID(); // gui_release_focus: keys go to the game, never into a prompt box
  }
  if (look && (g_look[0] || g_look[1])) post(g_workers[0], "look", std::to_string(g_look[0]) + " " + std::to_string(g_look[1]));
  g_look[0] = g_look[1] = 0;
  if ((g_motion[0] || g_motion[1]) && g_workers[1].proc) post(g_workers[1], "motion", std::to_string(g_motion[0]) + " " + std::to_string(g_motion[1]));
  g_motion[0] = g_motion[1] = 0;
}

static std::string g_theme_font; // theme.json "font": a file in assets/fonts/, else in %WINDIR%/Fonts ("" = Segoe UI)
static float g_theme_font_size = 17;

static void init_chrome(bool play) {
  chrome::apply();
  ImGuiIO& io = ImGui::GetIO();
  static std::map<std::pair<ImFontAtlas*, std::string>, ImFont*> loaded; // a switch back reuses the font already in the atlas
  std::vector<fs::path> files;
  const char* windows = getenv("WINDIR");
  if (!g_theme_font.empty()) {
    files.push_back(themes_dir() / "../../fonts" / g_theme_font);
    if (windows) files.push_back(fs::path(windows) / "Fonts" / g_theme_font);
  }
  const size_t theme_files = files.size();
  if (windows) files.push_back(fs::path(windows) / "Fonts" / "segoeui.ttf");
  ImFont* font = nullptr;
  size_t used = 0;
  for (; used < files.size() && !font; ++used) {
    std::error_code ec;
    if (!fs::is_regular_file(files[used], ec)) continue;
    ImFont*& f = loaded[{io.Fonts, files[used].string()}];
    if (!f) f = io.Fonts->AddFontFromFileTTF(files[used].string().c_str(), g_theme_font_size);
    font = f;
  }
  if (play && used > theme_files && theme_files) log_line("theme %s: font %s not found, using Segoe UI", g_theme.c_str(), g_theme_font.c_str());
  if (!font) {
    ImFont*& f = loaded[{io.Fonts, ""}];
    if (!f) f = io.Fonts->AddFontDefaultVector();
    font = f;
  }
  io.FontDefault = font;
  ImGui::GetStyle().FontSizeBase = g_theme_font_size;
  if (play) g_chrome_font = font;
}

// assets/menus/themes/<id>/: its palette, style numbers and font name, and its art (the old art's textures freed). A key
// missing from theme.json keeps jelly's value; an id without a readable theme.json falls back to jelly.
static void load_theme(std::string id) {
  static std::vector<ImU32> jelly_colours; // the compiled-in values, kept before the first theme changes them
  static std::vector<float> jelly_numbers;
  if (jelly_colours.empty()) {
    for (const auto& slot : chrome::palette) jelly_colours.push_back(*slot.value);
    for (const auto& slot : chrome::style_numbers) jelly_numbers.push_back(*slot.value);
  }
  auto j = nlohmann::json::parse(std::ifstream(themes_dir() / id / "theme.json"), nullptr, false, true);
  if (!j.is_object() && id != "jelly") {
    log_line("theme %s: no readable theme.json, using jelly", id.c_str());
    id = "jelly";
    j = nlohmann::json::parse(std::ifstream(themes_dir() / id / "theme.json"), nullptr, false, true);
  }
  g_theme = id;
  for (size_t i = 0; i < std::size(chrome::palette); ++i) *chrome::palette[i].value = jelly_colours[i];
  for (size_t i = 0; i < std::size(chrome::style_numbers); ++i) *chrome::style_numbers[i].value = jelly_numbers[i];
  std::string kept, unknown;
  const auto section = [&](const char* name) { return j.is_object() && j.contains(name) && j[name].is_object() ? j[name] : nlohmann::json::object(); };
  const auto colours = section("colors"), style = section("style"), font = section("font");
  for (const auto& slot : chrome::palette) {
    uint32_t value;
    if (colours.contains(slot.key) && theme::parse_hex(colours[slot.key], value)) *slot.value = value;
    else if (colours.contains(slot.key) || std::find_if(std::begin(theme::colour_keys), std::end(theme::colour_keys),
                                                        [&](const char* k) { return !strcmp(k, slot.key); }) != std::end(theme::colour_keys))
      kept += std::string(" colors.") + slot.key;
  }
  for (const auto& slot : chrome::style_numbers) {
    if (style.contains(slot.key) && style[slot.key].is_number()) *slot.value = style[slot.key].get<float>();
    else if (style.contains(slot.key)) kept += std::string(" style.") + slot.key;
  }
  for (const auto& [key, value] : colours.items())
    if (std::none_of(std::begin(chrome::palette), std::end(chrome::palette), [&](const auto& s) { return key == s.key; })) unknown += " colors." + key;
  for (const auto& [key, value] : style.items())
    if (std::none_of(std::begin(chrome::style_numbers), std::end(chrome::style_numbers), [&](const auto& s) { return key == s.key; })) unknown += " style." + key;
  if (!kept.empty() || !unknown.empty())
    log_line("theme %s: kept the default for%s%s%s", id.c_str(), kept.empty() ? " nothing" : kept.c_str(), unknown.empty() ? "" : "; unknown keys:", unknown.c_str());
  g_theme_font = font.contains("file") && font["file"].is_string() ? font["file"].get<std::string>() : "";
  g_theme_font_size = font.contains("size") && font["size"].is_number() ? std::clamp(font["size"].get<float>(), 8.f, 40.f) : 17.f;
  auto& art = chrome::art;
  ImTextureID* slots[] = {&art.bezel, &art.button, &art.active, &art.header, &art.icons[(int)chrome::Glyph::Eye],
                          &art.icons[(int)chrome::Glyph::Pick], &art.icons[(int)chrome::Glyph::Cycle], &art.icons[(int)chrome::Glyph::Person]};
  for (size_t i = 0; i < std::size(slots); ++i) {
    if (*slots[i] != ImTextureID_Invalid) {
      const GLuint old = (GLuint)*slots[i];
      glDeleteTextures(1, &old);
    }
    const auto& picture = theme::pictures[i];
    *slots[i] = shell_icon_texture(("themes/" + id + "/" + picture.file).c_str(), picture.width, picture.height, strcmp(picture.file, "frame.png") != 0);
  }
  std::string ids; // the GL names: a switch back reuses the freed ones
  for (const auto* slot : slots) ids += " " + std::to_string((unsigned)*slot);
  log_line("theme: %s, art%s", id.c_str(), ids.c_str());
}

int main(int argc, char** argv) {
  if (argc > 2 && !strcmp(argv[1], "--data")) { // --data <folder holding library/, assets/, game/>: ORE_DATA for this run and its workers
    std::error_code ec;
    std::string d = fs::absolute(argv[2], ec).generic_string();
    if (ec || !fs::is_directory(d + "/library")) return fprintf(stderr, "--data %s: no library/ folder there\n", argv[2]), 2;
    _putenv_s("ORE_DATA", d.c_str()), SetEnvironmentVariableA("ORE_DATA", d.c_str()); // before the first res_path call
    argv[2] = argv[0], argv += 2, argc -= 2;
  }
  bool selftest = argc > 1 && !strcmp(argv[1], "--selftest"); // "--selftest editor": the stage 5a checks only
  if (selftest && argc == 3 && !strcmp(argv[2], "usage")) return UsageDisplay::selftest();
  if (selftest && argc == 3 && !strcmp(argv[2], "stop-workers")) {
    g_automated = true;
    set_auto_generation(true);
    const char* tree[] = {"pythonw.exe", "-c",
      "import subprocess,sys,time; subprocess.Popen([sys.executable,'-c','import time;time.sleep(10)']);time.sleep(10)", nullptr};
    HANDLE root = start_agent(tree);
    if (!root) return 1;
    JOBOBJECT_BASIC_ACCOUNTING_INFORMATION info{};
    const auto deadline = GetTickCount64() + 5000;
    auto count = [&] { return QueryInformationJobObject(g_agent_job, JobObjectBasicAccountingInformation,
                                         &info, sizeof info, nullptr) ? info.ActiveProcesses : MAXDWORD; };
    while (count() != 2 && GetTickCount64() < deadline) Sleep(10);
    const bool saw_child = count() == 2;
    int code = 0;
    set_auto_generation(false);
    if (start_agent(tree) || WaitForSingleObject(root, 5000) != WAIT_OBJECT_0 ||
        !agent_finished(root, code) || code != agent_stopped_code) return 1;
    CloseHandle(root);
    const auto stopped_by = GetTickCount64() + 5000;
    while (count() && GetTickCount64() < stopped_by) Sleep(10);
    if (!saw_child || count()) return 1;
    set_auto_generation(true);
    const char* once[] = {"pythonw.exe", "-c", "pass", nullptr};
    HANDLE resumed = start_agent(once);
    if (!resumed || WaitForSingleObject(resumed, 5000) != WAIT_OBJECT_0 || !agent_finished(resumed, code)) return 1;
    CloseHandle(resumed);
    CloseHandle(g_agent_job);
    return code;
  }
  if (selftest && argc == 3 && !strcmp(argv[2], "planner-queue")) {
    // Use only the isolated test launcher written by planner_queue_test.py.
    const auto launcher = fs::path(res_path("res://tools/ore_judge.py"));
    if (read_text(launcher.string()).find("# Ore planner queue fixture\n") != 0) return 2;
    g_auto_generation = true;
    box_enter("game", "portal");
    box_enter("game", "portal");
    if (g_generation_queue.size() != 1) return 1;
    bool retried = false, planning = false, building = false;
    const auto deadline = GetTickCount64() + 20000;
    while (GetTickCount64() < deadline) {
      tick_generation();
      if (!g_generation_queue.empty() && g_generation_retry_at > GetTickCount64()) retried = true;
      if (g_judge_phase == GameGenerationPhase::Planning) planning = true;
      if (g_judge_phase == GameGenerationPhase::Building) building = true;
      // the fixture saves no game record, so a clean exit reads "Finished without a playable game"
      if (g_generation_status == "Session finished" || g_generation_status.rfind("Finished without", 0) == 0) return retried && planning && building ? 0 : 1;
      SDL_Delay(20);
    }
    return 1;
  }
  if (selftest && argc == 3 && !strcmp(argv[2], "title-jobs")) { // library/work fixture written by planner_queue_test.py
    g_auto_generation = true;
    title_jobs(true), title_jobs(true);
    box_enter("game", "zzq unbuilt title");
    const bool retired = fs::exists(Lib::work_dir("done/built.json")) && !fs::exists(Lib::work_dir("in/built.json"));
    return g_generation_queue.size() == 1 && Lib::norm(g_generation_queue.front()) == "zzq unbuilt title" && retired &&
           fs::exists(Lib::work_dir("in/unbuilt.json")) && fs::exists(Lib::work_dir("in/part.json")) ? 0 : 1;
  }
  if (selftest && argc == 3 && !strcmp(argv[2], "agent-status")) return court::selftest(); // the agent court, window-free
  std::string shot_dir = argc > 2 && !strcmp(argv[1], "--shot") ? argv[2] : "";
  bool shot_builder = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "builder");
  bool shot_studio = shot_builder || (!shot_dir.empty() && argc > 3 && !strcmp(argv[3], "studio"));
  if (shot_builder) SetEnvironmentVariableA("ORE_BUILDER_SHOT", "1");
  bool shot_usage = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "usage");
  bool shot_portal = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "portal-ui");
  const bool shot_menu_min = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "menus-min");
  const bool shot_menu_hd = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "menus-hd");
  const bool shot_tips = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "tips");
  g_shot_menus = shot_menu_min || shot_menu_hd || shot_tips;
  bool judge = argc > 2 && !strcmp(argv[1], "--judge"); // the judging shot (engine/judging/JUDGING_SHOT.md): run as --sim is
  bool sim = (argc > 2 && !strcmp(argv[1], "--sim")) || judge;
  bool automated = selftest || !shot_dir.empty() || sim; // hidden window, no sound, a scratch library
  if(argc==3 && !strcmp(argv[1],"--studio-mechanic")) g_studio_mechanic=argv[2];
  if(argc==2 && !strcmp(argv[1],"--studio-tutorial")) g_studio_mechanic="@tutorial";
  if (argc > 1 && !automated && g_studio_mechanic.empty()) { // a mistyped test argument must never fall through to a real play with sound
    fprintf(stderr, "usage: OreEngine [--selftest [editor|reload|usage] | --shot <folder> [studio|usage|menus-min|menus-hd|tips|stream-modes] | --sim <walk|feel|pic> ... | --judge <model|side|sheet|room|game> ...]\n");
    return 2;
  }
  g_automated = automated;
  for (const char* d : {"run", "build_log", "crashes/open", "crashes/fixed"}) fs::create_directories(ore_path(d));
  // The workers write the library through Godot's code paths. An automated run works on a scratch copy (of
  // STREAM_LIBRARY when the caller set one, else of the real library), so it never changes the real files.
  const char* given = getenv("STREAM_LIBRARY");
  g_library = given && *given ? given : res_path("res://library"); // the data root's (ORE_DATA), else the compiled-in one
  std::string scratch;
  if (automated) {
    scratch = ore_path("run/library_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    fs::create_directories(scratch, ec);
    for (const char* f : {"prompts.json", "requests.json", "words_learned.json", "tune.json"})
      fs::copy_file(g_library + "/" + f, scratch + "/" + f, fs::copy_options::overwrite_existing, ec);
    if (auto tune = read_library("tune.json"); tune.is_object()) // the screen line's wait is checked in court::selftest; runs swap at once
      tune["min_show_s"] = 0, write_atomic(scratch + "/tune.json", tune.dump(2));
    const std::string mode = sim && argc > 2 ? argv[2] : "";
    if (selftest || mode.ends_with("_checks") || mode == "checks" || mode == "trace" ||
        mode == "catalog_menus" || mode == "title_rollout" || mode == "title_overlays") {
      auto prompts = read_library("prompts.json");
      prompts.erase("saved_games_only");
      auto fixtures = Lib::read("res://library/catalog/mechanic_fixture_games.json", Json::object());
      for (const auto& [key, record] : fixtures.items())
        if (!prompts["game"].contains(key)) prompts["game"][key] = record;
      write_atomic(scratch + "/prompts.json", prompts.dump());
      fs::copy_file(res_path("res://library/catalog/scenario_fixtures.json"), scratch + "/title_scenarios.json",
                    fs::copy_options::overwrite_existing, ec);
    }
    g_library = scratch;
    SetEnvironmentVariableA("STREAM_LIBRARY", scratch.c_str());
    SetEnvironmentVariableA("AI_ASK_FAKE", nullptr);   // no canned answers and
    SetEnvironmentVariableA("ANTHROPIC_API_KEY", nullptr); // no API money from a test run
  }
  if (sim) { // ore_game.exe --sim on this scratch library with the silent driver (its GL window stays hidden)
    SetEnvironmentVariableA("SDL_AUDIO_DRIVER", "dummy");
    char self[MAX_PATH] = "";
    GetModuleFileNameA(nullptr, self, MAX_PATH);
    std::string here = fs::path(self).parent_path().string() + "/"; // the workers beside this exe: the build's, or a copy in engine/release
    std::string cmd = "\"" + here + "ore_game.exe\"";
    std::vector<std::string> args(argv + 1, argv + argc);
    if (judge && args[1] == "game") { // a game record's first view: the game's own picture (--sim pic), its HUD on
      std::string out = args.size() > 4 && args[3] == "--out" ? args[4] : res_path("res://library/pregen/sheets/game_" + args[2] + ".png");
      args = {"--sim", "pic", args[2], "1", "5", "hud", out}; // 5 s: past the title and loading screens, the auto-player has just set off
      fs::create_directories(fs::path(out).parent_path());
    } else if (judge) cmd = "\"" + here + "ore_room.exe\"";
    for (auto& a : args) cmd += " \"" + a + "\"";
    STARTUPINFOA si{sizeof si};
    PROCESS_INFORMATION pi;
    DWORD code = 2;
    if (CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi)) {
      WaitForSingleObject(pi.hProcess, INFINITE);
      GetExitCodeProcess(pi.hProcess, &code);
      CloseHandle(pi.hProcess), CloseHandle(pi.hThread);
    } else fprintf(stderr, "cannot start %s\n", cmd.c_str());
    std::error_code ec;
    fs::remove_all(scratch, ec);
    return (int)code;
  }
  log_init("shell", !automated);
  crash_install("shell", 0);
  g_usage_display.start();
  if (automated) {
    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "dummy");
    SetEnvironmentVariableA("SDL_AUDIO_DRIVER", "dummy"); // inherited by the workers
  }

  g_job = CreateJobObjectA(nullptr, nullptr);
  JOBOBJECT_EXTENDED_LIMIT_INFORMATION lim{};
  lim.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE; // workers and builds die with the shell
  SetInformationJobObject(g_job, JobObjectExtendedLimitInformation, &lim, sizeof lim);

  if (!automated) { // a test run starts in Game engine (its shots choose their mode)
    const auto mode = json_get(read_library("tune.json"), "stream_mode");
    g_stream_mode = stream_mode_parse(mode.is_string() ? mode.get<std::string>() : "");
  }
  remove_old_copies();
  for (auto& w : g_workers) {
    w.shm_name = "OreEngine_" + std::to_string(GetCurrentProcessId()) + "_" + w.name;
    HANDLE map = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(ShmBlock), w.shm_name.c_str());
    w.shm = (ShmBlock*)MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(ShmBlock));
    w.exe = copy_build(w);
    if (w.exe.empty()) w.down = true;
    else if (&w != &g_workers[0] || stream_game_worker_runs(g_stream_mode)) spawn(w, "");
  }

  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  const bool shot_hd = shot_menu_hd || shot_portal || (!shot_dir.empty() && argc > 3 && !strcmp(argv[3], "stream-modes")); // a 1920x1080 window, as OBS captures it
  const int play_width = shot_menu_min ? kPlayWidth / 2 : shot_hd ? kCanvasWidth : kPlayWidth;
  const int play_height = shot_menu_min ? kPlayHeight / 2 : shot_hd ? kCanvasHeight : kPlayHeight;
  SDL_Window* win = SDL_CreateWindow("Ore Engine", play_width, play_height,
                                     SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN);
  if (win) SDL_SetWindowMinimumSize(win, kPlayWidth / 2, kPlayHeight / 2);
  if (win && !automated) {
    set_window_icon(win, true);
    SDL_ShowWindow(win);
  }
  SDL_GLContext ctx = SDL_GL_CreateContext(win);
  SDL_GL_MakeCurrent(win, ctx);
  PlayCanvas canvas{win};
  if (!ctx || !canvas.init()) {
    log_line("cannot create the play canvas: %s", SDL_GetError());
    CloseHandle(g_job);
    SDL_Quit();
    return 2;
  }
  chrome::own_filter = own_texture_filter;
  g_coin_icon = shell_icon_texture("ore-coin.png", 144, 144, true);
  g_court_sheets = {shell_icon_texture("court/agent_ai.png", 192, 672), shell_icon_texture("court/agent_worker.png", 192, 672),
                    shell_icon_texture("court/judge.png", 256, 256), shell_icon_texture("court/props.png", 192, 192)};
  { // a test run's theme is ORE_THEME (default jelly), never the owner's choice
    const char* forced = getenv("ORE_THEME");
    const auto saved = json_get(read_library("tune.json"), "theme");
    load_theme(automated ? (forced && *forced ? forced : "jelly") : saved.is_string() ? saved.get<std::string>() : "jelly");
  }
  SDL_GL_SetSwapInterval(1);
  SDL_StartTextInput(win);
  ImGui::CreateContext();
  // The editor's panel layout is kept between openings and runs (never in library/); a test run's goes with its scratch library.
  static const std::string layout_ini = automated ? scratch + "/editor_layout.ini" : ore_path("run/editor_layout.ini");
  ImGui::GetIO().IniFilename = nullptr;
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable | ImGuiConfigFlags_NavEnableKeyboard;
  ImGui::GetIO().ConfigFlags &= ~ImGuiConfigFlags_NavEnableGamepad;
  ImGui_ImplSDL3_InitForOpenGL(win, ctx);
  ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, nullptr, 0);
  ImGui_ImplOpenGL3_Init("#version 330");
  init_chrome(true);
  { // Lib.font: hard pixels (no antialiasing), Godot's light hinting, the size as Godot sets it (nominal)
    ImFontConfig cfg;
    cfg.FontLoaderFlags = ImGuiFreeTypeLoaderFlags_Bitmap | ImGuiFreeTypeLoaderFlags_LightHinting | ImGuiFreeTypeLoaderFlags_Monochrome;
    ImGuiIO& io = ImGui::GetIO();
    g_plain = io.Fonts->AddFontDefaultBitmap();
    g_pixel = io.Fonts->AddFontFromFileTTF(ore_path("../assets/fonts/pixelify.ttf").c_str(), 15, &cfg);
    g_russo = io.Fonts->AddFontFromFileTTF(ore_path("../assets/fonts/russo.ttf").c_str(), 34, &cfg);
    g_font_file[g_pixel] = ore_path("../assets/fonts/pixelify.ttf"), g_font_file[g_russo] = ore_path("../assets/fonts/russo.ttf");
    if (!g_pixel) g_pixel = g_plain;
    if (!g_russo) g_russo = g_plain;
  }
  g_notes_dir = automated ? g_library + "/notes" : ore_path("notes"); // a test's notes go with its scratch library
  Lib::background_prompts = true;
  if (automated || (given && *given)) Lib::set_root(g_library); // the editor's prompt lists and simulator read (and its edits write) the workers' library
  const auto generation_settings = read_library("tune.json");
  g_auto_generation = json_get(generation_settings, "auto_generation") == true &&
                      json_get(generation_settings, "workers_stopped") != true;
  if (!automated && !g_auto_generation) cancel_previous_coordinator();
  g_made_up_chat = json_get(read_library("tune.json"), "made_up_chat") == true;
  if (!automated && g_studio_mechanic.empty()) log_unfinished_work(), title_jobs(true);
  if(!g_studio_mechanic.empty()) {g_editor=true;g_editor_focus="Game Builder";}
  if (selftest) selftest_start(argc > 2 && !strcmp(argv[2], "editor"), argc > 2 && !strcmp(argv[2], "reload"));
  live_webcam_test = !shot_dir.empty() && argc > 3 && !strcmp(argv[3], "webcam-refresh-live");
  if (!shot_dir.empty()) shot_start(shot_dir, shot_studio, shot_usage, shot_portal, argc > 3 && !strcmp(argv[3], "customise"),
                                  live_webcam_test || (argc > 3 && !strcmp(argv[3], "webcam-refresh")), shot_menu_min || shot_menu_hd, shot_tips,
                                  argc > 3 && !strcmp(argv[3], "stream-modes"));

  ImGuiContext* play_ui = ImGui::GetCurrentContext();
  ImGuiContext* editor_ui = nullptr;
  SDL_Window* editor = nullptr;
  g_play_window_id = SDL_GetWindowID(win);
  SDL_AddEventWatch(refresh_play_canvas, &canvas);
  for (bool quit = false, editor_was = false; !quit && g_selftest_result < 0;) {
    if (std::lock_guard lock(g_lock); !g_theme_wanted.empty()) { // Studio's Theme choice, between frames: both windows' style and font
      load_theme(std::exchange(g_theme_wanted, ""));
      init_chrome(true);
      if (editor_ui) {
        ImGui::SetCurrentContext(editor_ui);
        init_chrome(false);
        ImGui::SetCurrentContext(play_ui);
      }
    }
    if (g_editor != editor_was) {
      if (g_editor && !editor) {
        const int editor_width = shot_menu_min ? 640 : shot_menu_hd ? kCanvasWidth : (shot_builder || !g_studio_mechanic.empty()) ? 1440 : kEditorW;
        const int editor_height = shot_menu_min ? 480 : shot_menu_hd ? kCanvasHeight : (shot_builder || !g_studio_mechanic.empty()) ? 900 : kEditorH;
        editor = SDL_CreateWindow("Ore Studio", editor_width, editor_height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN);
        if (editor && SDL_GL_MakeCurrent(editor, ctx)) {
          set_window_icon(editor);
          g_editor_window_id = SDL_GetWindowID(editor);
          editor_ui = ImGui::CreateContext();
          ImGui::SetCurrentContext(editor_ui);
          ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable | ImGuiConfigFlags_NavEnableKeyboard;
          ImGui::GetIO().ConfigFlags &= ~ImGuiConfigFlags_NavEnableGamepad;
          ImGui::GetIO().IniFilename = layout_ini.c_str();
          ImGui_ImplSDL3_InitForOpenGL(editor, ctx);
          ImGui_ImplSDL3_SetGamepadMode(ImGui_ImplSDL3_GamepadMode_Manual, nullptr, 0);
          ImGui_ImplOpenGL3_Init("#version 330");
          SDL_SetWindowMinimumSize(editor, 640, 480);
          SDL_StartTextInput(editor);
          init_chrome(false);
          auto* fonts = ImGui::GetIO().Fonts;
          ImFont* heading = fonts->AddFontFromFileTTF(ore_path("../assets/fonts/pixelify.ttf").c_str(), 26);
          editor_set_fonts(fonts->AddFontDefaultBitmap(), heading);
        } else {
          log_line("cannot open editor: %s", SDL_GetError());
          if (editor) SDL_DestroyWindow(editor);
          editor = nullptr;
          g_editor = false;
        }
        ImGui::SetCurrentContext(play_ui);
        SDL_GL_MakeCurrent(win, ctx);
      }
      if (editor && !automated) {
        if (g_editor) { SDL_ShowWindow(editor); SDL_RaiseWindow(editor); }
        else { SDL_HideWindow(editor); SDL_RaiseWindow(win); }
      }
      editor_was = g_editor;
    }
    g_text.clear();
    for (SDL_Event e; SDL_PollEvent(&e);) {
      if (pad_event(e.type)) {
        input_event(win, e, false);
        continue;
      }
      if (editor && SDL_GetWindowFromEvent(&e) == editor) {
        ImGui::SetCurrentContext(editor_ui);
        ImGui_ImplSDL3_ProcessEvent(&e);
        if (e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED || (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F2)) {
          if (g_lvl.worker < 0) g_editor = false;
          else g_lvl.msg = "Leave the level editor to return to play.";
        }
        ImGui::SetCurrentContext(play_ui);
        continue;
      }
      if (e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && e.window.windowID == g_play_window_id) quit = true;
      const bool relative = SDL_GetWindowRelativeMouseMode(win);
      const bool motion = e.type == SDL_EVENT_MOUSE_MOTION;
      const bool button = e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP;
      const bool wheel = e.type == SDL_EVENT_MOUSE_WHEEL;
      bool pointer_active = true;
      if (!relative && (motion || button || wheel)) {
        const PlayFit fit(win);
        ImVec2 p;
        if (motion) {
          p = fit.to_canvas(e.motion.x, e.motion.y);
          e.motion.x = p.x;
          e.motion.y = p.y;
        } else if (button) {
          p = fit.to_canvas(e.button.x, e.button.y);
          ImGui::GetIO().AddMousePosEvent(p.x, p.y);
        } else {
          p = fit.to_canvas(e.wheel.mouse_x, e.wheel.mouse_y);
        }
        pointer_active = on_play_canvas(p);
      }
      if (!(relative && (motion || button || wheel)) && (!wheel || pointer_active))
        ImGui_ImplSDL3_ProcessEvent(&e);
      input_event(win, e, pointer_active);
      if (e.type == SDL_EVENT_QUIT) quit = true;
      if (e.type == SDL_EVENT_TEXT_INPUT) g_text += e.text.text;
    }
    read_pad(win);
    uint64_t frame_start = SDL_GetTicksNS();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    const PlayFit fit(win);
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = {kPlayWidth, kPlayHeight};
    io.DisplayFramebufferScale = {float(kCanvasWidth) / kPlayWidth, float(kCanvasHeight) / kPlayHeight};
    if (!automated && !SDL_GetWindowRelativeMouseMode(win)) {
      float mx, my;
      const auto buttons = SDL_GetMouseState(&mx, &my);
      if (SDL_GetMouseFocus() == win) {
        // A resize can change the fit even while the pointer stays still.
        const ImVec2 p = fit.to_canvas(mx, my);
        io.AddMousePosEvent(p.x, p.y);
      } else if (!buttons) {
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
      }
    }
    ImGui::NewFrame();
    {
      std::lock_guard lock(g_lock);
      for (auto& w : g_workers) supervise(w);
      apply_stream_mode();
      poll_build();
      if(g_studio_mechanic.empty()) watch_sources();
      watch_record();
      if (!automated) pump_tips();
      pump_prompts();
      if(g_studio_mechanic.empty()) {tick_platform_fighter_titles();tick_webcam_refresh();}
      route_events();
      g_usage_display.tick(GetTickCount64(), !automated);
      if (!automated) {
        auto& room = g_workers[1];
        bool active = g_streamer_speech && g_autoplay_speech && room.proc && !room.shm->h.screen.game_only;
        bool alert = g_tip_voice.speaking() || g_subscription_voice.speaking() || g_truth_voice.speaking(GetTickCount64()) ||
                     !g_subscriptions.empty() || !g_tip_alerts.empty() || GetTickCount64() < g_tip_until;
        g_commentary.tick(GetTickCount64(), active, ask_ai_on(), alert,
                          g_workers[0].shm->h.prompts[0].current);
      }
      if (!automated) {
        extern void studio_mechanic_tick();
        studio_mechanic_tick();
        if(g_studio_mechanic.empty()) {
          tick_generation();
          tick_note_repair(g_auto_generation && !g_generation_session && !game_refreshing());
          tick_game_refresh();
        }
      }
      draw_ui();
      editor_stream_tick();
      feed_workers(win);
      g_window_px[0] = fit.pixel_w, g_window_px[1] = fit.pixel_h;
      g_shell_frames++;
    }
    ImGui::Render();
    int fw = fit.pixel_w, fh = fit.pixel_h;
    glBindFramebuffer(GL_FRAMEBUFFER, canvas.target.fbo);
    glViewport(0, 0, kCanvasWidth, kCanvasHeight);
    glClearColor(0.08f, 0.08f, 0.1f, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    canvas.present(fit);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    const bool draw_editor = editor_ui && g_editor;
    if (draw_editor) {
      SDL_GL_SwapWindow(win);
      SDL_GL_MakeCurrent(editor, ctx);
      ImGui::SetCurrentContext(editor_ui);
      ImGui_ImplOpenGL3_NewFrame();
      ImGui_ImplSDL3_NewFrame();
      tutorial_input();
      ImGui::NewFrame();
      { std::lock_guard lock(g_lock); editor_draw(); }
      ImGui::Render();
      SDL_GetWindowSizeInPixels(editor, &fw, &fh);
      glViewport(0, 0, fw, fh);
      glClearColor(0.08f, 0.08f, 0.1f, 1);
      glClear(GL_COLOR_BUFFER_BIT);
      ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }
    if (const char* name = g_shot.load()) {
      std::vector<unsigned char> px(fw * fh * 4);
      glReadPixels(0, 0, fw, fh, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
      fs::create_directories(fs::path(name).parent_path());
      stbi_flip_vertically_on_write(1);
      stbi_write_png(name, fw, fh, 4, px.data(), fw * 4);
      g_shot = nullptr;
    }
    float ms = (SDL_GetTicksNS() - frame_start) / 1e6f;
    if (ms > g_longest_frame_ms) g_longest_frame_ms = ms;
    SDL_GL_SwapWindow(draw_editor ? editor : win);
    if (draw_editor) {
      ImGui::SetCurrentContext(play_ui);
      SDL_GL_MakeCurrent(win, ctx);
    }
    if (automated) SDL_Delay(7); // a hidden window does not wait for vsync: about 120 a second, over the workers' 90
  }
  SDL_RemoveEventWatch(refresh_play_canvas, &canvas);

  if (Worker& w = g_workers[0]; w.proc && !w.swapping) { // closing: a block world saves itself as Godot's does on quitting
    std::string tmp = ore_path("run/game_quit_state.json");
    send_command(w, CMD_SAVE_AND_EXIT, tmp.c_str());
    WaitForSingleObject(w.proc, 3000);
    DeleteFileA(tmp.c_str());
  }
  for (auto& w : g_workers)
    if (w.proc) TerminateProcess(w.proc, 1);
  if (g_generation_session) CloseHandle(g_generation_session);
  if (g_parts_session) CloseHandle(g_parts_session);
  if (g_agent_job) CloseHandle(g_agent_job);
  CloseHandle(g_job); // kill-on-close takes any running build with it
  if (editor_ui) {
    ImGui::SetCurrentContext(editor_ui);
    SDL_GL_MakeCurrent(editor, ctx);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext(editor_ui);
    ImGui::SetCurrentContext(play_ui);
    SDL_GL_MakeCurrent(win, ctx);
    SDL_DestroyWindow(editor);
  }
  if (!scratch.empty()) {
    Sleep(300); // the killed workers let go of the files
    std::error_code ec;
    fs::remove_all(scratch, ec);
  }
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();
  canvas.destroy();
  for (unsigned t : {g_court_sheets.claude, g_court_sheets.codex, g_court_sheets.judge, g_court_sheets.props}) glDeleteTextures(1, &t);
  glDeleteTextures(1, &g_coin_icon);
  for (const auto texture : {chrome::art.bezel, chrome::art.button, chrome::art.active, chrome::art.header,
                             chrome::art.icons[(int)chrome::Glyph::Eye],
                             chrome::art.icons[(int)chrome::Glyph::Pick], chrome::art.icons[(int)chrome::Glyph::Cycle],
                             chrome::art.icons[(int)chrome::Glyph::Person]}) {
    const GLuint id = (GLuint)texture;
    glDeleteTextures(1, &id);
  }
  g_usage_display.stop();
  SDL_Quit();
  return automated ? g_selftest_result.load() : 0;
}
