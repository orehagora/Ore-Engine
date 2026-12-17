// OreEngine.exe --selftest: drives the real shell from a second thread and checks crash isolation and live rebuild.
#include "shell.h"
#include "presentation.h"
#include "library.h"
#include "boxes.h"
#include "log.h"
#include <cstdarg>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <nlohmann/json.hpp>
#include <set>
#include <sstream>
#include <stb_image_write.h>
#include <thread>
#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <stb_image.h>
#include <vector>

// An unseen prompt, after its worker took it: listed once in the scratch requests.json, its box says so, `current` kept.
static int listed(const std::string& area, const std::string& prompt) {
  int n = 0;
  for (auto& r : Lib::read(Lib::REQUESTS, Json::array()))
    n += r.is_object() && r.value("area", "") == area && Lib::norm(r.value("prompt", "")) == Lib::norm(prompt);
  return n;
}
namespace fs = std::filesystem;

static Worker& game = g_workers[0];
static Worker& room = g_workers[1];
static bool g_failed;
static std::set<std::string> g_reports_at_start;

// Longest time each worker went without a new frame (same process) since gap_reset().
struct Gap { uint64_t frame; int spawns; ULONGLONG t, max; } g_gap[2];

// Every frame time each worker wrote (ShmHeader::frame_ms, a ring of 256) while g_record is on.
static bool g_record;
static std::vector<float> g_times[2], g_cpu[2];
static uint64_t g_seen[2];
static void frame_times() {
  for (int i = 0; i < 2; i++) {
    ShmHeader& h = g_workers[i].shm->h;
    uint64_t f = h.frame;
    if (g_record && g_seen[i] && f > g_seen[i]) // frame_ms[k % 256] is written while picture k is made: those before f are done
      for (uint64_t k = std::max(g_seen[i], f > 250 ? f - 250 : 0); k < f; k++) g_times[i].push_back(h.frame_ms[k % 256]), g_cpu[i].push_back(h.frame_cpu_ms[k % 256]);
    g_seen[i] = f;
  }
}
// The longest frame and the lowest rate over any one second of frames. Given the CPU times, a frame under 60 fps (over
// 16.7 ms) that was short in CPU time counts as one 90 fps frame: the rate of the worker's own work (the checks print both).
static std::pair<float, float> frame_stats(std::vector<float> t, const std::vector<float>* cpu = nullptr) {
  for (size_t i = 0; cpu && i < t.size(); i++)
    if (t[i] > 16.7f && (*cpu)[i] >= 0 && (*cpu)[i] < 11.1f) t[i] = 1000.0f / 90;
  float longest = 0, lowest = 1000;
  for (float x : t) longest = std::max(longest, x);
  for (size_t i = 0; i < t.size(); i++) {
    double sum = 0;
    size_t j = i;
    for (; j < t.size() && sum < 1000; j++) sum += t[j];
    if (sum >= 1000) lowest = std::min(lowest, (float)((j - i) * 1000.0 / sum));
  }
  return {longest, lowest};
}

// Worker i's frames over `ms`: {real overruns, long in wall time but short in CPU time}. Short: the render thread's
// own CPU time stayed inside one 90 fps frame (11.1 ms), so the rest of the frame it waited, preempted by other
// programs or held in a call (the worker's log line for that frame says where).
static std::pair<int, int> over(int i, float ms) {
  int real = 0, waited = 0;
  for (size_t k = 0; k < g_times[i].size(); k++)
    if (g_times[i][k] > ms) (g_cpu[i][k] >= 0 && g_cpu[i][k] < 11.1f ? waited : real)++;
  return {real, waited};
}

// Worker i's recorded frames against the 90 fps target (the owner's rule: 90 in play, never under 60); real = its
// frames under 60 fps that were real overruns. Over 12.5 ms (under 80 fps): a 90 fps frame (11.1 ms) late by more than the
// beat's own jitter (an idle room worker at 90 reached 12.1 ms).
static std::string rate_line(int i, int& real) {
  auto [longest, low] = frame_stats(g_times[i]);
  float own = frame_stats(g_times[i], &g_cpu[i]).second;
  double sum = 0;
  for (float x : g_times[i]) sum += x;
  auto [r16, w16] = over(i, 16.7f);
  auto [r12, w12] = over(i, 12.5f);
  real = r16;
  char b[400];
  snprintf(b, sizeof b, "%zu frames, average %.1f fps (target 90), lowest one-second %.1f fps (own work %.1f), longest %.1f ms; under 60 fps (over 16.7 ms) %d real overruns + %d long in wall time but short in CPU time; over 12.5 ms (under 80 fps) %d + %d",
           g_times[i].size(), sum > 0 ? g_times[i].size() * 1000.0 / sum : 0.0, low, own, longest, r16, w16, r12, w12);
  return b;
}

static void gap_tick() {
  std::lock_guard lock(g_lock);
  frame_times();
  ULONGLONG now = GetTickCount64();
  for (int i = 0; i < 2; i++) {
    Gap& g = g_gap[i];
    if (g_workers[i].shm->h.frame != g.frame || g_workers[i].spawns != g.spawns) {
      g.frame = g_workers[i].shm->h.frame, g.spawns = g_workers[i].spawns, g.t = now;
    }
    g.max = std::max(g.max, now - g.t);
  }
}
static void gap_reset() {
  { std::lock_guard lock(g_lock); for (int i = 0; i < 2; i++) g_gap[i] = {g_workers[i].shm->h.frame, g_workers[i].spawns, GetTickCount64(), 0}; }
}

static bool wait_for(const std::function<bool()>& cond, int ms) {
  for (ULONGLONG end = GetTickCount64() + ms;;) {
    gap_tick();
    { std::lock_guard lock(g_lock); if (cond()) return true; }
    if (GetTickCount64() > end) return false;
    Sleep(50);
  }
}
static void pause(int ms) { wait_for([] { return false; }, ms); }

static void shot_to(const std::string& path) { // the main loop saves the whole window there
  g_shot = path.c_str();
  wait_for([] { return !g_shot.load(); }, 2000);
}
static void shot(const char* name) { shot_to(ore_path(std::string("crashes/selftest/") + name + ".png")); } // overlays the checks cannot see

static void check(int n, bool ok, const char* fmt, ...) {
  char msg[1200]; // the frame checks print two workers' rates
  va_list a;
  va_start(a, fmt);
  vsnprintf(msg, sizeof msg, fmt, a);
  va_end(a);
  printf("CHECK %d %s  %s\n", n, ok ? "PASS" : "FAIL", msg);
  fflush(stdout);
  g_failed |= !ok;
}

static std::string read_file(const std::string& p) {
  std::ifstream f(p, std::ios::binary);
  std::stringstream s;
  s << f.rdbuf();
  return s.str();
}
static void write_file(const std::string& p, const std::string& text) { std::ofstream(p, std::ios::binary) << text; }

static std::set<std::string> open_reports() {
  std::set<std::string> s;
  std::error_code ec;
  for (auto& e : fs::directory_iterator(ore_path("crashes/open"), ec)) s.insert(e.path().string());
  return s;
}
// First report not in `before` whose name starts with section_ and whose text contains `needle`.
static std::string new_report(const std::set<std::string>& before, const char* section, const char* needle) {
  for (auto& p : open_reports())
    if (!before.count(p) && fs::path(p).filename().string().rfind(std::string(section) + "_", 0) == 0 &&
        read_file(p).find(needle) != std::string::npos)
      return p;
  return "";
}

static bool running(const Worker& w) { return w.proc && !w.down && !w.loading && !w.swapping && w.shm->h.frame > 5; }
static float status_angle(const Worker& w) {
  const char* a = strstr(w.shm->h.status, "angle=");
  return a ? (float)atof(a + 6) : -1;
}
// A number in a worker's status line: the one after `key` (or its n-th comma-separated part, pos=x,y,z).
static float status_raw(Worker& w, const char* key, int n = 0); // the same, for a wait_for condition (it holds g_lock)
static float status_num(Worker& w, const char* key, int n = 0) {
  std::lock_guard lock(g_lock);
  return status_raw(w, key, n);
}
static float status_raw(Worker& w, const char* key, int n) {
  const char* a = strstr(w.shm->h.status, key);
  if (!a) return -1e9f;
  a += strlen(key);
  for (; n > 0 && a; n--) a = strchr(a, ',') ? strchr(a, ',') + 1 : nullptr;
  return a ? (float)atof(a) : -1e9f;
}
static bool advancing(Worker& w, int ms) {
  uint64_t f0;
  int s0;
  { std::lock_guard lock(g_lock); f0 = w.shm->h.frame, s0 = w.spawns; }
  pause(ms);
  std::lock_guard lock(g_lock);
  return w.spawns == s0 && w.shm->h.frame > f0;
}

static const std::string kSource = ore_path("game/main.cpp");
static const std::string kBackup = ore_path("run/selftest_main.cpp.orig"); // the source as it was, while a run edits it
static std::string g_original;

static std::string with_colour(const char* rgb) {
  std::string s = g_original;
  size_t a = s.find("kCubeColour[3] = {") + 18, b = s.find('}', a);
  return s.replace(a, b - a, rgb);
}
// The owner's edit, saved as the code editor saves it: it swaps in at once (owner decision 9). A plain write_file of a
// source is a change from outside, an agent's: its build waits for a free moment.
static void owner_write(const std::string& text) {
  std::lock_guard lock(g_lock);
  if (!code_open(kSource)) printf("selftest: the code editor did not open %s: %s\n", kSource.c_str(), g_code.msg.c_str());
  g_code.text = text;
  code_save();
}

// A frame of each worker after now: what was sent to them has been handled (the room sees the game's events a frame
// after the game).
static void settle() {
  uint64_t g0, r0;
  { std::lock_guard lock(g_lock); g0 = game.shm->h.frame, r0 = room.shm->h.frame; }
  wait_for([&] { return game.shm->h.frame >= g0 + 2 && room.shm->h.frame >= r0 + 3; }, 2000);
}

static void run() {

  // 1. Both workers start and their frame counters advance.
  bool ok = wait_for([] { return running(game) && running(room); }, 20000);
  ok = ok && advancing(game, 500) && advancing(room, 500);
  check(1, ok, "both workers start and advance (game frame %llu, room frame %llu)", game.shm->h.frame, room.shm->h.frame);
  wait_for([] { return game.shm->h.audio[0] && room.shm->h.audio[0]; }, 5000);
  check(1, !strcmp(game.shm->h.audio, "dummy") && !strcmp(room.shm->h.audio, "dummy"), "sound in a test run goes to SDL's dummy audio driver only: game '%s', room '%s'",
        game.shm->h.audio, room.shm->h.audio);

  // 2. Crash the game once: report with symbolised frame, room unaffected, game restarted automatically.
  {
    auto before = open_reports();
    int spawns0 = game.spawns;
    gap_reset();
    { std::lock_guard lock(g_lock); send_command(game, CMD_DEBUG_CRASH); }
    std::string rep;
    bool got = wait_for([&] { return !(rep = new_report(before, "game", "debug_crash_now")).empty(); }, 5000);
    bool restarted = wait_for([&] { return game.spawns == spawns0 + 1 && running(game); }, 8000) && advancing(game, 500);
    check(2, got && restarted && g_gap[1].max < 500,
          "crash report %s names debug_crash_now: %s; game restarted and advancing: %s; room longest stall without a new frame %llu ms (sampled every 50 ms)",
          fs::path(rep).filename().string().c_str(), got ? "yes" : "no", restarted ? "yes" : "no", g_gap[1].max);
  }

  // 3. Crash twice within 10 s: the game stays down, the room keeps going.
  {
    wait_for([] { return GetTickCount64() - game.last_crash > 10500; }, 12000); // so this check does both crashes itself
    gap_reset();
    int crashes = 0;
    for (; crashes < 2 && !game.down; crashes++) {
      wait_for([] { return running(game); }, 8000);
      int s0 = game.spawns;
      { std::lock_guard lock(g_lock); send_command(game, CMD_DEBUG_CRASH); }
      wait_for([&] { return game.down || (game.spawns > s0 && running(game)); }, 8000);
    }
    pause(1500);
    std::string st;
    { std::lock_guard lock(g_lock); st = worker_state_text(game); }
    shot("shot_crashed");
    check(3, crashes == 2 && game.down && st == "crashed: being fixed" && g_gap[1].max < 500 && advancing(room, 500),
          "after %d crashes game state is '%s'; room longest stall without a new frame %llu ms (sampled every 50 ms)", crashes, st.c_str(), g_gap[1].max);
  }

  // 4. Hang the room: detected within ~3 s, killed, hang report, room restarts, game area unchanged.
  {
    auto before = open_reports();
    int room_spawns = room.spawns, game_spawns = game.spawns;
    uint64_t shell0 = g_shell_frames;
    { std::lock_guard lock(g_lock); send_command(room, CMD_DEBUG_HANG); }
    ULONGLONG t0 = GetTickCount64();
    bool killed = wait_for([&] { return room.spawns > room_spawns; }, 6000);
    ULONGLONG took = GetTickCount64() - t0;
    std::string rep = new_report(before, "room", "kind: hang");
    bool back = wait_for([] { return running(room); }, 8000) && advancing(room, 500);
    check(4, killed && took <= 3500 && !rep.empty() && back && game.spawns == game_spawns && game.down && g_shell_frames > shell0 + 30,
          "hang detected and killed after %llu ms; report %s; room back: %s; game untouched (still down, no restart): %s",
          took, rep.empty() ? "MISSING" : fs::path(rep).filename().string().c_str(), back ? "yes" : "no",
          game.spawns == game_spawns && game.down ? "yes" : "no");
  }

  // 5. Live rebuild. First build revives the downed game; second build swaps with saved state.
  {
    int room_spawns = room.spawns;
    owner_write(with_colour("0.20f, 0.70f, 0.95f"));
    bool revived = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.20,0.70,0.95"); }, 240000);
    check(5, revived, "first rebuild brought the downed game back (build %d, status '%s')", game.build, game.shm->h.status);

    wait_for([] { return status_angle(game) > 1.5f; }, 10000); // the cube has turned a while in this build
    float angle_before;
    int build0;
    { std::lock_guard lock(g_lock); angle_before = status_angle(game), build0 = game.build; }
    owner_write(with_colour("0.95f, 0.20f, 0.60f"));
    bool swapped = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.95,0.20,0.60"); }, 240000);
    pause(300);
    nlohmann::json state = nlohmann::json::parse(read_file(ore_path("run/game_state.json")), nullptr, false);
    float saved = state.is_object() ? state.value("angle", -1.0f) : -1.0f, now;
    { std::lock_guard lock(g_lock); now = status_angle(game); }
    check(5, swapped && game.build > build0 && saved >= angle_before && angle_before > 1 && now >= saved && room.spawns == room_spawns,
          "swap to build %d: angle before edit %.3f, saved %.3f, after restore %.3f; room restarts during rebuilds: %d",
          game.build, angle_before, saved, now, room.spawns - room_spawns);

    owner_write(g_original);
    bool back = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.90,0.45,0.15"); }, 240000);
    check(5, back, "source restored and rebuilt back to the original colour (build %d)", game.build);
  }

  // 6. Failed build: old code keeps running, badge state, log holds the compiler error; then recovery.
  {
    int build0 = game.build;
    owner_write(g_original + "\nint broken = ;\n");
    bool failed = wait_for([] { return game.build_failed && !game.building; }, 240000);
    std::string st;
    { std::lock_guard lock(g_lock); st = worker_state_text(game); }
    bool alive = advancing(game, 1000);
    shot("shot_build_failed");
    std::string log = read_file(ore_path("build_log/ore_game.txt"));
    size_t at = log.find("error C");
    std::string err = at == std::string::npos ? "" : log.substr(at, log.find('\n', at) - at);
    check(6, failed && st == "build failed" && alive && game.build == build0 && !err.empty(),
          "build failed: %s; state '%s'; old worker still advancing: %s; log: %s", failed ? "yes" : "no", st.c_str(),
          alive ? "yes" : "no", err.empty() ? "NO COMPILER ERROR FOUND" : err.c_str());

    owner_write(g_original);
    bool recovered = wait_for([&] { return !game.build_failed && game.build > build0 && running(game); }, 240000);
    { std::lock_guard lock(g_lock); st = worker_state_text(game); }
    check(6, recovered && st == "running", "source restored: build %d, state '%s'", game.build, st.c_str());
  }

  // 7. The prompt boxes, through the shell's own path (a box's Enter): each status line arrives in its own box, the
  // other worker never restarts or stalls, and the shell's frames stay short while a prompt builds.
  {
    wait_for([] { return running(game) && running(room); }, 20000);
    int room_spawns = room.spawns, game_spawns = game.spawns;
    auto box = [](Worker& w, int i) { return std::string(w.shm->h.prompts[i].status); };
    auto now = [](Worker& w, int i) { return std::string(w.shm->h.prompts[i].current); };
    gap_reset();
    g_longest_frame_ms = 0;
    const char* who = "old captain with a red coat";
    { std::lock_guard lock(g_lock); g_times[0].clear(), g_times[1].clear(), g_cpu[0].clear(), g_cpu[1].clear(), g_record = true; submit_prompt("streamer", who); }
    const std::string who0 = now(room, 0); // unseen (owner, 8 Dec 2026): nothing is composed, what shows stays
    bool built = wait_for([&] { return now(room, 0) == who0 && box(room, 0) == Boxes::NEW_SAVED && listed("streamer", who) == 1; }, 10000);
    pause(1500);
    std::string st;
    { std::lock_guard lock(g_lock); st = box(room, 0); }
    check(7, built && room.spawns == room_spawns && game.spawns == game_spawns && g_gap[0].max < 500 && advancing(room, 500),
          "unseen streamer prompt '%s': listed once, '%s' kept, status '%s'; room restarts %d; game restarts %d, longest game stall %llu ms", who, who0.c_str(), st.c_str(),
          room.spawns - room_spawns, game.spawns - game_spawns, g_gap[0].max);
    gap_reset();
    const std::string game0 = now(game, 0);
    { std::lock_guard lock(g_lock); submit_prompt("game", "gta fps"); }
    built = wait_for([&] { return now(game, 0) == game0 && box(game, 0) == Boxes::NEW_SAVED && listed("game", "gta fps") == 1; }, 10000);
    bool level = wait_for([] { return strstr(game.shm->h.status, "level=") != nullptr; }, 2000);
    pause(1500);
    { std::lock_guard lock(g_lock); st = box(game, 0); }
    check(7, built && level && room.spawns == room_spawns && game.spawns == game_spawns && g_gap[1].max < 500 && advancing(game, 500),
          "unseen game prompt 'gta fps': listed once, '%s' kept on screen, status '%s'; game restarts %d; room restarts %d, longest room stall %llu ms", game0.c_str(), st.c_str(),
          game.spawns - game_spawns, room.spawns - room_spawns, g_gap[1].max);
    { std::lock_guard lock(g_lock); submit_prompt("game", "minecraft"); }
    built = wait_for([&] { return now(game, 0) == "minecraft" && !box(game, 0).empty() && strstr(game.shm->h.status, "level=BLOCKWOOD RAMBLE"); }, 20000);
    pause(1500);
    { std::lock_guard lock(g_lock); st = box(game, 0); }
    check(7, built && st.find("not ported") == std::string::npos && game.spawns == game_spawns && room.spawns == room_spawns && advancing(game, 500),
          "game prompt 'minecraft': status '%s'; the block sandbox is on screen, no restart", st.c_str());
    { std::lock_guard lock(g_lock); g_record = false; }
    // every frame each worker made from the first prompt to the end of the last (the shell's old once-a-second sample
    // counted a freshly restarted worker's level build, before its first frame, as a low second: it is gone)
    // new games' loading and title screens are in these frames (not play): only real overruns over 33 ms fail here
    int g_real16, r_real16;
    std::string g_line = rate_line(0, g_real16), r_line = rate_line(1, r_real16);
    auto [g_real, g_wait] = over(0, 33);
    auto [r_real, r_wait] = over(1, 33);
    check(7, g_real == 0 && r_real == 0,
          "every worker frame while two unseen prompts were listed and the block sandbox prompt built: game %s; room %s; over 33 ms: game %d real overruns + %d long in wall time but short in CPU time, room %d + %d",
          g_line.c_str(), r_line.c_str(), g_real, g_wait, r_real, r_wait);
    check(7, g_longest_frame_ms < 50, "longest shell frame while the prompts built: %.1f ms", g_longest_frame_ms.load());
    shot("shot_prompts"); // after the frame check: saving a picture is a long frame of its own
  }

  // 8. A live rebuild keeps the prompt boxes and what they built: the game's box, its status line and the walking sim
  // the block sandbox the last prompt built (made again from its live state) all come back.
  {
    auto level = [] { const char* l = strstr(game.shm->h.status, "level="); return std::string(l ? l : ""); };
    std::string st0, now0, level0;
    { std::lock_guard lock(g_lock); st0 = game.shm->h.prompts[0].status, now0 = game.shm->h.prompts[0].current, level0 = level(); }
    int build0 = game.build, room_spawns = room.spawns;
    owner_write(with_colour("0.30f, 0.80f, 0.40f"));
    bool swapped = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.30,0.80,0.40"); }, 240000);
    pause(500);
    std::string st1, now1, level1;
    { std::lock_guard lock(g_lock); st1 = game.shm->h.prompts[0].status, now1 = game.shm->h.prompts[0].current, level1 = level(); }
    check(8, swapped && game.build > build0 && st1 == st0 && now1 == now0 && level1 == level0 && room.spawns == room_spawns,
          "after the swap to build %d the game box still reads '%s' / '%s' and shows %s (before: '%s' / %s); room restarts %d", game.build,
          now1.c_str(), st1.c_str(), level1.c_str(), now0.c_str(), level0.c_str(), room.spawns - room_spawns);
    owner_write(g_original);
    bool back = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.90,0.45,0.15"); }, 240000);
    check(8, back, "source restored and rebuilt back to the original colour (build %d)", game.build);
  }

  // 9. tests/test_stream.gd _takeover_checks, through the shell's key path: numpad + hands over and captures the mouse
  // for mouse look, the mouse turns the view, Escape pauses a walking sim and again resumes (on the title it only frees
  // the mouse), + hands back, = typed in a box does nothing, losing the window or a box taking the cursor frees the
  // mouse, numpad - shows the game alone with the human playing and again gives it back.
  {
    { std::lock_guard lock(g_lock); submit_prompt("game", "endless walking simulator through meadows, forests and ruins"); } // first person
    wait_for([] { return running(game) && !strcmp(game.shm->h.prompts[0].current, "endless walking simulator through meadows, forests and ruins") && game.shm->h.prompts[0].progress < 0; }, 20000);
    const int S = 1 << 22, KP_ADD = S + 0x85, KP_SUB = S + 0x83, ESC = S + 1, EQUAL = 61;
    auto has = [](const char* what) { std::lock_guard lock(g_lock); return strstr(game.shm->h.status, what) != nullptr; };
    auto key = [&](int code, bool typing = false) { { std::lock_guard lock(g_lock); inject_key(code, typing); } settle(); };
    auto label = [] { std::lock_guard lock(g_lock); return std::string(room.shm->h.screen.mode); };
    wait_for([] { return strstr(game.shm->h.status, "state=title") != nullptr; }, 20000); // the template's own title
    { std::lock_guard lock(g_lock); g_test_focus = 1; } // the hidden window has no focus, and since 5 Dec (733497c9) the shell forwards mouse look only to a focused window
    key(KP_ADD);
    auto st = [](const char* what) { return strstr(game.shm->h.status, what) != nullptr; }; // wait_for holds g_lock round its test
    // F2: since 733497c9 (5 Dec) the title never captures the mouse (game/main.cpp mouse(): on the title or while loading the
    // capture waits for play, g_start_capture); the human has control (ai=0) and the mouse stays free here
    bool took = wait_for([&] { return st("ai=0") && st("mouse=0"); }, 5000); // a bounded wait, not one early read (E13)
    key(ESC);
    wait_for([&] { return st("ai=0") && st("mouse=0") && st("state=title") && std::string(room.shm->h.screen.mode).rfind("YOU ARE PLAYING", 0) == 0; }, 5000);
    check(9, took && has("ai=0") && has("mouse=0") && has("state=title") && label().rfind("YOU ARE PLAYING", 0) == 0,
          "Escape only frees the mouse, the human keeps playing (on the title, where Escape is no pause): '%s' (took %d; %s)", label().c_str(), took, [] { std::lock_guard lock(g_lock); return std::string(game.shm->h.status); }().c_str());
    key(KP_ADD); // the auto-player starts the game
    wait_for([] { return strstr(game.shm->h.status, "state=play") != nullptr; }, 20000);
    key(KP_ADD);
    bool over = has("ai=0") && has("mouse=1") && game.shm->h.mouse_look && strstr(room.shm->h.screen.mode, "Mouse look on");
    check(9, over, "numpad + hands control to the human and asks for the mouse (mouse_look %u); the label reads '%s'", game.shm->h.mouse_look, room.shm->h.screen.mode);
    float y0 = status_num(game, "yaw="), p0 = status_num(game, "pitch=");
    { std::lock_guard lock(g_lock); inject_look(4, -2); } // the captured mouse's move (Godot's test: relative (4, -2))
    settle();
    float y1 = status_num(game, "yaw="), p1 = status_num(game, "pitch="), turned = remainderf(y1 - y0, 6.2831853f);
    check(9, turned < -0.01f && p1 > p0 + 0.005f, "the mouse turns the view right and up at once (yaw %.2f -> %.2f, pitch %.2f)", y0, y1, p1);
    { std::lock_guard lock(g_lock); inject_look(0, -100000); }
    settle();
    check(9, fabsf(status_num(game, "pitch=") - 1.3963f) < 0.002f, "looking up stops at 80 degrees (pitch %.3f)", status_num(game, "pitch="));
    key(ESC);
    pause(500);
    std::string a;
    { std::lock_guard lock(g_lock); a = game.shm->h.status; }
    pause(500);
    std::string b;
    { std::lock_guard lock(g_lock); b = game.shm->h.status; }
    auto pos = [](const std::string& st) { size_t i = st.find("pos="); return st.substr(i, st.find(' ', i) - i); };
    bool paused = has("pause=1") && has("mouse=0") && pos(a) == pos(b);
    key(ESC);
    check(9, paused && has("pause=0") && has("mouse=1") && has("ai=0"), "Escape pauses the walking sim (the menu, the mouse freed, the player still at %s) and again resumes with mouse look", pos(b).c_str());
    key(KP_ADD);
    check(9, has("ai=1") && has("mouse=0") && !game.shm->h.mouse_look, "+ again frees the mouse and the auto-player plays");
    key(EQUAL, true);
    check(9, has("ai=1"), "= typed in a prompt box does not swap who plays");
    key(EQUAL);
    check(9, has("ai=0") && has("mouse=1"), "the main-row +/= key takes over too");
    key(ESC), key(ESC); // pause, then resume (Escape while playing is the pause menu)
    { std::lock_guard lock(g_lock); g_test_focus = 1; } // the shell's focus flag as the window sends it: in, then out
    settle();
    { std::lock_guard lock(g_lock); g_test_focus = 0; }
    settle();
    check(9, has("ai=0") && has("mouse=0"), "losing the window frees the mouse (the shell's window focus)");
    key(KP_ADD), key(KP_ADD); // back to the auto-player and over again: the mouse captured
    bool looking = has("mouse=1");
    { std::lock_guard lock(g_lock); g_test_typing = true; } // the shell's flag for a prompt box holding the cursor
    settle();
    check(9, looking && has("mouse=0") && has("ai=0"), "a prompt box taking the cursor frees the mouse (the shell's typing flag)");
    key(EQUAL, true);
    check(9, has("ai=0"), "= typed in a prompt box does not hand back");
    { std::lock_guard lock(g_lock); g_test_typing = false, g_test_focus = -1; }
    key(KP_ADD);
    check(9, has("ai=1") && has("mouse=0"), "numpad + hands back from anywhere");
    key(KP_ADD);
    key(KP_SUB);
    wait_for([] { return room.shm->h.screen.game_only; }, 2000);
    bool alone = room.shm->h.screen.game_only && has("ai=0") && has("mouse=1") && game.shm->h.width == game_resolution.w && game.shm->h.height == game_resolution.h;
    key(KP_ADD), key(KP_ADD);
    check(9, room.shm->h.screen.game_only && has("ai=0"), "+ still swaps control inside game-only");
    key(KP_SUB);
    wait_for([] { return !room.shm->h.screen.game_only; }, 2000);
    check(9, alone && !room.shm->h.screen.game_only && has("ai=1") && has("mouse=0") && game.shm->h.width == game_resolution.w && game.shm->h.height == game_resolution.h,
          "numpad - shows the game alone (640 x 480) with the human playing and the mouse captured; again restores the stream and the auto-player");
  }

  // 10. Every worker frame across 60 s of auto-play, chunks being made as the player walks.
  {
    float walked0 = status_num(game, "walked=");
    { std::lock_guard lock(g_lock); g_times[0].clear(), g_times[1].clear(), g_cpu[0].clear(), g_cpu[1].clear(), g_record = true; }
    pause(60000);
    { std::lock_guard lock(g_lock); g_record = false; }
    float walked = status_num(game, "walked=") - walked0;
    int g_real, r_real;
    std::string g_line = rate_line(0, g_real), r_line = rate_line(1, r_real);
    check(10, g_real == 0 && r_real == 0 && walked > 150, "60 s of auto-play (%.0f m walked, chunks made on the way): game %s; room %s",
          walked, g_line.c_str(), r_line.c_str());
  }

  // 11. A live rebuild while the auto-player walks: after the swap the player is where it was (give or take what it
  // walked during the swap), still walking, with the same finds, and the watchdog did not stop the game.
  {
    auto num = [](const char* k) { return status_num(game, k); };
    int build0 = game.build;
    std::string st0;
    float x0 = num("pos="), w0 = num("walked="), found0 = num("found="), t0 = (float)GetTickCount64();
    { std::lock_guard lock(g_lock); st0 = game.shm->h.status; }
    owner_write(with_colour("0.60f, 0.30f, 0.90f"));
    bool swapped = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.60,0.30,0.90"); }, 240000);
    float took = ((float)GetTickCount64() - t0) / 1000;
    float w1 = num("walked="), found1 = num("found="), x1 = num("pos="), z1 = status_num(game, "pos=", 2);
    std::string st1;
    { std::lock_guard lock(g_lock); st1 = game.shm->h.status; }
    pause(2000);
    float w2 = num("walked=");
    // where the old worker saved: the walked total says how far it went between the save and now
    nlohmann::json saved = nlohmann::json::parse(read_file(ore_path("run/game_state.json")), nullptr, false);
    float sx = saved.is_object() ? saved["play"]["pos"][0].get<float>() : -1e9f, sz = saved.is_object() ? saved["play"]["pos"][2].get<float>() : -1e9f;
    float saved_walked = saved.is_object() ? saved.value("walked", -1.0f) : -1;
    float apart = sqrtf((x1 - sx) * (x1 - sx) + (z1 - sz) * (z1 - sz));
    std::string perf = read_file(ore_path("run/library_" + std::to_string(GetCurrentProcessId()) + "/perf_log.json"));
    bool not_paused = strstr(st1.c_str(), "paused=0") != nullptr && w2 > w1 + 3;
    check(11, swapped && game.build > build0 && saved_walked >= w0 && apart <= (w1 - saved_walked) + 0.5f && found1 >= found0 && not_paused,
          "swap to build %d took %.0f s while walking (x %.1f -> saved %.1f, z saved %.1f); after the restore the player is %.2f m from where it was saved, having walked %.2f m since; still walking (%.1f m in 2 s); finds %.0f -> %.0f; watchdog: '%s'; perf_log entries made while building: %s",
          game.build, took, x0, sx, sz, apart, w1 - saved_walked, w2 - w1, found0, found1, not_paused ? "game not paused" : "PAUSED",
          perf.find("\"building\"") != std::string::npos ? "yes (logged, not paused)" : "none");
    owner_write(g_original);
    bool back = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.90,0.45,0.15"); }, 240000);
    check(11, back, "source restored and rebuilt back to the original colour (build %d)", game.build);
  }

  // 12. A crash in the middle of play: the room and chat carry on, the restart comes back into the same game record.
  {
    wait_for([] { return running(game) && strstr(game.shm->h.status, "state=play"); }, 20000);
    wait_for([] { return GetTickCount64() - game.last_crash > 10500; }, 12000); // a single crash: restarted, not kept down
    auto level = [] { std::lock_guard lock(g_lock); const char* l = strstr(game.shm->h.status, "level="); return std::string(l ? l : ""); };
    std::string level0 = level();
    int spawns0 = game.spawns, room_spawns = room.spawns;
    float chat0 = status_num(room, "chat=");
    gap_reset();
    { std::lock_guard lock(g_lock); send_command(game, CMD_DEBUG_CRASH); }
    bool restarted = wait_for([&] { return game.spawns == spawns0 + 1 && running(game); }, 10000);
    bool playing = wait_for([] { return strstr(game.shm->h.status, "state=play") != nullptr; }, 15000);
    float chat1 = status_num(room, "chat=");
    check(12, restarted && playing && level() == level0 && room.spawns == room_spawns && g_gap[1].max < 500 && chat1 > chat0,
          "game crashed in play and came back into '%s' playing (was '%s'); room never restarted, longest room stall %llu ms; chat went on (%.0f -> %.0f messages)",
          level().c_str(), level0.c_str(), g_gap[1].max, chat0, chat1);
  }

  // 13-15: the block sandbox played by hand through the shell's own paths (stage 4b-1): held keys and mouse buttons
  // over the game, the captured mouse's moves, keys; a block broken under the crosshair by the "edit" event (the
  // mine button's _break, its drop flying into the bag).
  const int S = 1 << 22, KP_ADD = S + 0x85;
  auto has = [](const char* what) { std::lock_guard lock(g_lock); return strstr(game.shm->h.status, what) != nullptr; };
  auto key = [](int code) { { std::lock_guard lock(g_lock); inject_key(code); } settle(); };
  auto num = [](const char* k, int n = 0) { return status_num(game, k, n); };
  auto digest = [] { std::lock_guard lock(g_lock); const char* a = strstr(game.shm->h.status, "box="); return a ? (uint32_t)strtoul(a + 4, nullptr, 16) : 0u; };
  auto level = [] { std::lock_guard lock(g_lock); const char* l = strstr(game.shm->h.status, "level="); return std::string(l ? l : ""); };

  // 13. numpad + in the sandbox: the human with mouse look and the sandbox's label (tests/mouse_test.gd's first and
  // numpad checks); then 60 s of W and Space held across chunk borders with a block broken every second: every game
  // frame (rendering included), the longest, the lowest one-second rate, the chunk meshes made meanwhile.
  {
    wait_for([] { return running(game); }, 20000);
    { std::lock_guard lock(g_lock); submit_prompt("game", "minecraft"); }
    wait_for([] { return running(game) && strstr(game.shm->h.status, "state=play") && strstr(game.shm->h.status, "level=BLOCKWOOD RAMBLE"); }, 30000);
    key(KP_ADD);
    std::string label;
    { std::lock_guard lock(g_lock); label = room.shm->h.screen.mode; }
    check(13, has("ai=0") && has("mouse=1") && game.shm->h.mouse_look && label.rfind("Mouse look on", 0) == 0,
          "numpad + in the block sandbox: the human plays, the mouse captured for mouse look; the label reads '%s'", label.c_str());
    { std::lock_guard lock(g_lock); g_test_focus = 1; } // the window's focus, through the shell's flag (stays in from here)
    settle();
    { std::lock_guard lock(g_lock); g_test_focus = 0; }
    settle();
    bool away = has("mouse=0");
    { std::lock_guard lock(g_lock); g_test_focus = 1; }
    settle();
    check(13, away && has("mouse=1") && has("ai=0"), "the window losing focus frees the mouse; coming back takes it again (the shell's window focus)");
    { std::lock_guard lock(g_lock); inject_look(0, 150); } // a little down: the ground a few metres ahead under the crosshair
    { std::lock_guard lock(g_lock); inject_event("calm", ""); } // morning, no hostile near: a night death drops the bag (things picked up went -42)
    pause(500);
    float w0 = num("walked="), e0 = num("edits="), i0 = num("items=");
    { std::lock_guard lock(g_lock); g_times[0].clear(), g_times[1].clear(), g_cpu[0].clear(), g_cpu[1].clear(), g_record = true, g_test_keys[SDL_SCANCODE_W] = g_test_keys[SDL_SCANCODE_SPACE] = 1; }
    std::set<std::pair<int, int>> chunks;
    float lx = num("pos="), lz = num("pos=", 2);
    int turns = 0;
    float e_last = e0;
    for (int s = 0; s < 60; s++) {
      pause(1000);
      float x = num("pos="), z = num("pos=", 2), e = num("edits=");
      chunks.insert({(int)floorf(x / 16), (int)floorf(z / 16)});
      std::lock_guard lock(g_lock);
      if (s && e <= e_last) inject_look(0, 30); // the last edit found air (or water) under the crosshair: look a little lower
      e_last = e;
      inject_event("edit", "");
      if ((x - lx) * (x - lx) + (z - lz) * (z - lz) < 1.0f) inject_look(300, 0), turns++; // held up (a trunk, a wall): turn away
      lx = x, lz = z;
    }
    { std::lock_guard lock(g_lock); g_record = false, g_test_keys[SDL_SCANCODE_W] = g_test_keys[SDL_SCANCODE_SPACE] = 0; }
    float walked = num("walked=") - w0, edits = num("edits=") - e0, items = num("items=") - i0;
    std::string st;
    { std::lock_guard lock(g_lock); st = game.shm->h.status; }
    std::string mesh = st.substr(st.find("mesh="), st.find(" level=") - st.find("mesh="));
    key(KP_ADD);
    bool handed = has("ai=1") && has("mouse=0");
    key(KP_ADD);
    check(13, handed && has("ai=0") && has("mouse=1"), "numpad + hands back to the auto-player (mouse freed) and takes over again (captured)");
    int g_real, r_real;
    std::string g_line = rate_line(0, g_real), r_line = rate_line(1, r_real);
    check(13, g_real == 0 && r_real == 0 && chunks.size() >= 5 && edits >= 30 && items > 0,
          "60 s of sandbox play by hand (%.0f m walked through %zu chunks, %d turns, %.0f blocks broken, %.0f things picked up): game %s; room %s; meshes (longest ms off-thread / most triangles) and triangles drawn: %s",
          walked, chunks.size(), turns, edits, items, g_line.c_str(), r_line.c_str(), mesh.c_str());
  }

  // 14. A live rebuild during sandbox play, a screen open: the new worker restores the whole moment (the edited blocks,
  // the bag, where the player stands and looks, the velocity, the hotbar, health, hunger, the open screen, the time of
  // day, the random number states: one fingerprint of the old worker's saved sandbox and the restored one).
  {
    { std::lock_guard lock(g_lock); inject_event("calm", ""); } // morning, no hostile near: the old worker plays on for the whole rebuild (a minute under load) and a night boomer killed the idle player (empty bag, bag shut)
    key('2'); // the second hotbar slot
    key('E'); // the bag
    pause(500);
    float e0 = num("edits="), i0 = num("items=");
    int build0 = game.build, room_spawns = room.spawns;
    owner_write(with_colour("0.35f, 0.65f, 0.55f"));
    bool swapped = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.35,0.65,0.55") && strstr(game.shm->h.status, "box=") && !strstr(game.shm->h.status, "box=00000000"); }, 240000);
    nlohmann::json saved = nlohmann::json::parse(read_file(ore_path("run/game_state.json")), nullptr, false);
    uint32_t want = saved.is_object() ? saved.value("box_digest", 0u) : 0u, kept = digest();
    float sx = saved.is_object() ? saved["play"]["pos"][0].get<float>() : -1e9f, sz = saved.is_object() ? saved["play"]["pos"][2].get<float>() : -1e9f;
    float apart = sqrtf((num("pos=") - sx) * (num("pos=") - sx) + (num("pos=", 2) - sz) * (num("pos=", 2) - sz));
    check(14, swapped && game.build > build0 && kept && kept == want && num("edits=") == e0 && e0 > 0 && num("items=") == i0 && num("sel=") == 1 && num("open=") == 1 &&
                  apart < 0.02f && has("ai=0") && room.spawns == room_spawns,
          "swap to build %d during sandbox play with the bag open: the old worker's sandbox fingerprint %08x, the restored one %08x; edited cells %.0f -> %.0f, things carried %.0f -> %.0f, hotbar slot %.0f, bag open %.0f, %.2f m from where it was saved; room restarts %d",
          game.build, want, kept, e0, num("edits="), i0, num("items="), num("sel=") + 1, num("open="), apart, room.spawns - room_spawns);
    owner_write(g_original);
    bool back = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.90,0.45,0.15") && strstr(game.shm->h.status, "box=") && !strstr(game.shm->h.status, "box=00000000"); }, 240000);
    check(14, back && digest() != 0 && num("edits=") == e0 && num("open=") == 1, "source restored and rebuilt back to the original colour (build %d), the sandbox restored again (edited cells %.0f)",
          game.build, num("edits="));
  }

  // 15. A crash during sandbox play: the room and chat carry on and the game comes back into the same sandbox record.
  // The rule: a crash loses what Godot loses when it is killed, everything since the save file was last written (it
  // is written every 60 s of play, when the record changes, at a live rebuild's swap, by SAVE NOW and on closing).
  // Here the last write was the swap back: a block broken after it, and its drop, are lost; all before it is kept.
  {
    wait_for([] { return GetTickCount64() - game.last_crash > 10500; }, 12000); // a single crash: restarted, not kept down
    key('E'); // the bag shut again
    float e_saved = num("edits="), i_saved = num("items=");
    // one more block broken and its drop in the bag: not saved yet. The "sure" edit: dirt over the head, broken, so
    // there is always a new edited cell and a drop (the crosshair's block after the walk was sometimes air or water)
    { std::lock_guard lock(g_lock); inject_event("edit", "sure"); }
    wait_for([&] { const char* a = strstr(game.shm->h.status, "items="); return a && atof(a + 6) > i_saved; }, 5000);
    float e_new = num("edits="), i_new = num("items=");
    std::string level0 = level();
    int spawns0 = game.spawns, room_spawns = room.spawns;
    float chat0 = status_num(room, "chat=");
    gap_reset();
    { std::lock_guard lock(g_lock); send_command(game, CMD_DEBUG_CRASH); }
    bool restarted = wait_for([&] { return game.spawns == spawns0 + 1 && running(game); }, 10000);
    bool playing = wait_for([] { return strstr(game.shm->h.status, "state=play") != nullptr; }, 15000);
    float chat1 = status_num(room, "chat=");
    check(15, restarted && playing && level() == level0 && e_new > e_saved && num("edits=") == e_saved && e_saved > 0 && i_new > i_saved && num("items=") == i_saved &&
                  room.spawns == room_spawns && g_gap[1].max < 500 && chat1 > chat0,
          "game crashed in sandbox play and came back into '%s' (was '%s'): edited cells %.0f (%.0f before the crash, %.0f at the last save), things carried %.0f (%.0f, %.0f): the edit since the last save is lost, nothing more; room never restarted, longest room stall %llu ms; chat went on (%.0f -> %.0f messages)",
          level().c_str(), level0.c_str(), num("edits="), e_new, e_saved, num("items="), i_new, i_saved, g_gap[1].max, chat0, chat1);
  }

  // m=<creatures>,<realm>,<nearest hostile's health>,<pets> in the game's status (stage 4b-2)
  auto mob = [](int n) { return status_raw(game, "m=", n); }; // read inside wait_for conditions (g_lock held) or after them
  auto realm = [] { const char* a = strstr(game.shm->h.status, " m="); if (!a) return std::string(); a = strchr(a, ','); return std::string(a + 1, strcspn(a + 1, ",")); };

  // 16. A live rebuild mid-fight: a dusk walker coming at night and a tamed wolf beside the player. The new worker has
  // every creature back as it was saved (kind, place, health, state, target, the pet: the sandbox fingerprint covers
  // them) and the fight goes on: the walker's health keeps falling under the wolf's bites after the swap.
  {
    wait_for([] { return running(game) && strstr(game.shm->h.status, "state=play"); }, 20000);
    int build0 = game.build, room_spawns = room.spawns;
    // the build takes minutes under load, longer than a fight lasts: built from outside it is held while the game plays
    // (owner decision 9), the fight is staged once it is ready, and then let in as its five minutes would
    write_file(kSource, with_colour("0.75f, 0.25f, 0.25f"));
    bool built = wait_for([] { return !game.held.empty(); }, 600000);
    { std::lock_guard lock(g_lock); inject_event("fight", ""); }
    bool staged = built && wait_for([&] { return mob(0) == 2 && mob(3) == 1 && mob(2) > 0; }, 5000);
    bool fighting = wait_for([&] { return mob(2) > 0 && mob(2) < 200; }, 15000); // the wolf has bitten it
    { std::lock_guard lock(g_lock); game.held_tick = 0; } // swap now, mid-fight
    bool swapped = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.75,0.25,0.25"); }, 60000);
    nlohmann::json saved = nlohmann::json::parse(read_file(ore_path("run/game_state.json")), nullptr, false);
    uint32_t want = saved.is_object() ? saved.value("box_digest", 0u) : 0u, kept = digest();
    size_t n_saved = 0;
    double hp_saved = -1;
    if (saved.is_object() && saved["box"].is_object())
      for (auto& c : saved["box"]["live"]["mobs"]["live"]) n_saved++, hp_saved = c["name"] == "zombie" ? c["d"][0].get<double>() : hp_saved;
    float hp_after = status_num(game, "m=", 2);
    bool goes_on = wait_for([&] { return mob(2) < hp_after || mob(2) < 0; }, 15000); // bitten again, or fallen
    check(16, staged && fighting && swapped && game.build > build0 && kept && kept == want && n_saved == 2 && status_num(game, "m=", 3) == 1 && room.spawns == room_spawns && goes_on,
          "swap to build %d mid-fight: %zu creatures saved (the walker at %.0f of 200 health), fingerprint %08x restored %08x, the pet still tamed; the walker at %.0f after the swap and %.0f a moment later: the fight went on; room restarts %d",
          game.build, n_saved, hp_saved, want, kept, hp_after, status_num(game, "m=", 2), room.spawns - room_spawns);
    owner_write(g_original);
    bool back = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.90,0.45,0.15"); }, 240000);
    check(16, back, "source restored and rebuilt back to the original colour (build %d)", game.build);
  }

  // 17. A crash during the boss fight: through to the Hollow Steppe (saved there), the ashwing over the middle, then
  // the game crashes. The room and chat carry on; the game comes back from its last save, in the steppe, the dragon
  // there again (it has not fallen).
  {
    wait_for([] { return running(game) && strstr(game.shm->h.status, "state=play"); }, 20000);
    wait_for([] { return GetTickCount64() - game.last_crash > 10500; }, 12000); // a single crash: restarted, not kept down
    { std::lock_guard lock(g_lock); inject_event("boss", ""); }
    bool there = wait_for([&] { return realm() == "steppe" && mob(2) > 0; }, 20000);
    float boss_hp = status_num(game, "m=", 2);
    int spawns0 = game.spawns, room_spawns = room.spawns;
    float chat0 = status_num(room, "chat=");
    gap_reset();
    { std::lock_guard lock(g_lock); send_command(game, CMD_DEBUG_CRASH); }
    bool restarted = wait_for([&] { return game.spawns == spawns0 + 1 && running(game); }, 10000);
    bool back = wait_for([&] { return strstr(game.shm->h.status, "state=play") && realm() == "steppe" && mob(2) > 0; }, 30000);
    float chat1 = status_num(room, "chat=");
    check(17, there && restarted && back && room.spawns == room_spawns && g_gap[1].max < 500 && chat1 > chat0,
          "game crashed in the boss fight (the ashwing at %.0f health) and came back from its last save in the '%s' with the ashwing at %.0f; room never restarted, longest room stall %llu ms; chat went on (%.0f -> %.0f messages)",
          boss_hp, [] { std::lock_guard lock(g_lock); const char* a = strstr(game.shm->h.status, " m="); a = a ? strchr(a, ',') : nullptr; return a ? std::string(a + 1, strcspn(a + 1, ",")) : std::string(); }().c_str(), status_num(game, "m=", 2), g_gap[1].max, chat0, chat1);
  }

  // 18. tests/test_stream.gd _ring_checks through the shell's own prompt boxes (box_enter, the shell's waiting prompt,
  // each worker's ring): an area is busy from Enter until it is ready; a prompt entered meanwhile waits (the latest
  // only) and goes in once; a streamer's waiting prompt goes in once the first ring has run RING_MIN; what is typed in
  // a busy box stays; hammering Enter in all three boxes leaves each area on its latest prompt.
  {
    const char* walk = "endless walking simulator through meadows, forests and ruins";
    auto prog = [](Worker& w, int i) { return w.shm->h.prompts[i].progress; }; // under g_lock
    auto cur = [](Worker& w, int i) { return std::string(w.shm->h.prompts[i].current); };
    auto idle = [&] { return running(game) && running(room) && g_pending.empty() && prog(game, 0) < 0 && prog(room, 0) < 0 && prog(room, 1) < 0 &&
                             game.shm->h.cmd_done == game.shm->h.cmd_seq && room.shm->h.cmd_done == room.shm->h.cmd_seq; };
    wait_for(idle, 30000);
    { std::lock_guard lock(g_lock); box_enter("game", "minecraft"); }
    wait_for([] { return !g_pending.count("game"); }, 2000); // the game worker took it
    { std::lock_guard lock(g_lock); box_enter("game", "sunken chess pottery"), box_enter("game", walk); }
    settle();
    float p0;
    std::string next;
    { std::lock_guard lock(g_lock); p0 = prog(game, 0), next = g_pending.count("game") ? g_pending["game"] : ""; }
    check(18, p0 >= 0 && p0 < 0.2f && next == walk, "game: busy from Enter (%.2f), a prompt entered meanwhile waits: \"%s\" (the box reads \"Loading... , then your prompt goes in\")", p0, next.c_str());
    std::vector<float> ps;
    std::set<std::string> went_in;
    // sampled until the waiting prompt is sent (the first game was ready): Godot's frames up to the one it went in
    wait_for([&] { went_in.insert(cur(game, 0)); return !g_pending.count("game") || (ps.push_back(prog(game, 0)), false); }, 60000);
    wait_for([&] { went_in.insert(cur(game, 0)); return cur(game, 0) == walk; }, 60000);
    size_t free_at = std::find(ps.begin(), ps.end(), -1.0f) - ps.begin();
    bool rising = !ps.empty() && ps[0] >= 0;
    float most = 0;
    for (size_t i = 1; i < std::min(free_at, ps.size()); i++) rising &= ps[i] >= ps[i - 1], most = std::max(most, ps[i]);
    std::string samples; // shown when it fails
    for (size_t i = 0; !rising && i < ps.size(); i++) samples += (i ? " " : "; samples ") + std::to_string(ps[i]).substr(0, 5);
    check(18, rising && most >= 0.9f && !went_in.count("sunken chess pottery") && went_in.count("minecraft"),
          "game: the ring fills with the real loading (%zu samples, %.2f -> %.2f, never back), then only the latest waiting prompt went in (%zu loads)%s", ps.size(), ps.empty() ? -1.0f : ps[0], most,
          went_in.size(), samples.c_str());
    wait_for([] { return strstr(game.shm->h.status, "state=") && !strstr(game.shm->h.status, "state=loading") && game.shm->h.cmd_done == game.shm->h.cmd_seq; }, 30000);
    settle();
    { std::lock_guard lock(g_lock); p0 = prog(game, 0), next = g_pending.count("game") ? "waiting" : ""; }
    check(18, p0 == -1.0f && next.empty(), "game: free again, the ring is quiet, the box says what it is for");
    // streamer: the ring shows first, the build comes after; a second prompt waits for it
    // saved streamers (an unseen one builds nothing in play: stage 7)
    nlohmann::ordered_json lib = nlohmann::ordered_json::parse(read_file(ore_path("run/library_" + std::to_string(GetCurrentProcessId()) + "/prompts.json")), nullptr, false);
    std::vector<std::string> who;
    if (lib.is_object() && lib.contains("streamer"))
      for (auto& [k, v] : lib["streamer"].items()) if (who.size() < 3) who.push_back(k);
    while (who.size() < 3) who.push_back("");
    const std::string bloke = who[0], doc = who[1], cap = who[2];
    { std::lock_guard lock(g_lock); box_enter("streamer", bloke.c_str()); }
    wait_for(idle, 30000);
    ULONGLONG t0 = GetTickCount64();
    uint64_t f0;
    bool same;
    { std::lock_guard lock(g_lock); box_enter("streamer", doc.c_str()), f0 = room.shm->h.frame, same = cur(room, 0) == bloke && g_pending.count("streamer"); }
    wait_for([] { return !g_pending.count("streamer"); }, 2000);
    { std::lock_guard lock(g_lock); box_enter("streamer", cap.c_str()); }
    int64_t doc_frames = -1, first_done = -1;
    std::vector<std::string> seen;
    wait_for([&] {
      std::string c = cur(room, 0);
      if (seen.empty() || seen.back() != c) seen.push_back(c);
      if (doc_frames < 0 && c == doc) doc_frames = (int64_t)(room.shm->h.frame - f0);
      if (first_done < 0 && !g_pending.count("streamer")) first_done = (int64_t)(GetTickCount64() - t0); // the captain sent to the room
      return c == cap && prog(room, 0) < 0 && !g_pending.count("streamer");
    }, 30000);
    check(18, same && doc_frames >= 1 && seen.size() >= 2 && seen[seen.size() - 2] == doc && seen.back() == cap && first_done >= 300,
          "streamer: nothing built in the frame of Enter, built %lld frames later; the waiting prompt went in once the first ring had run %lld ms", doc_frames, first_done);
    // room: typing in a busy box is kept
    std::vector<std::string> rooms;
    if (lib.is_object() && lib.contains("room"))
      for (auto& [k, v] : lib["room"].items()) rooms.push_back(k);
    if (rooms.empty()) rooms.push_back("");
    { std::lock_guard lock(g_lock); box_enter("room", rooms[0].c_str()), strcpy_s(g_box_text["room"].data(), 640, "half typed"); }
    wait_for([] { return !g_pending.count("room"); }, 2000);
    wait_for(idle, 30000);
    std::string typed;
    { std::lock_guard lock(g_lock); typed = g_box_text["room"].data(), g_box_text["room"][0] = 0; }
    check(18, typed == "half typed" && cur(room, 1) == Lib::norm(rooms[0]), "room: what is typed while it loads stays in the box (the shell's box text)");
    // hammering Enter in all three boxes, empty ones too
    std::map<std::string, std::vector<std::string>> asks = {{"game", {walk, "minecraft"}}, {"streamer", {doc, cap}}, {"room", {rooms[0], rooms.back()}}};
    uint64_t s0 = g_shell_frames;
    {
      std::lock_guard lock(g_lock);
      for (int i = 0; i < 30; i++)
        for (auto& [area, a] : asks) box_enter(area, i % 3 == 0 ? "" : a[i % 2].c_str());
    }
    wait_for([&] { return idle() && !strstr(game.shm->h.status, "state=loading"); }, 60000);
    check(18, cur(game, 0) == "minecraft" && cur(room, 0) == cap && cur(room, 1) == Lib::norm(rooms.back()) && has("level=BLOCKWOOD RAMBLE"),
          "hammering Enter 90 times in all three boxes: each area ends on its latest prompt (%llu shell frames)", g_shell_frames - s0);
  }

  // 19. tests/mouse_test.gd's first check: a game worker started with start_control "player" (ORE_START_CONTROL, as
  // stream.gd's start_control; the crash's restart starts it) shows its title with the human in control; Enter
  // starts the game, the mouse captured once the view is ready (the window focused, through the shell's flag).
  {
    wait_for([] { return GetTickCount64() - game.last_crash > 10500; }, 12000); // a single crash: restarted, not kept down
    int spawns0 = game.spawns;
    SetEnvironmentVariableA("ORE_START_CONTROL", "player"); // inherited by the restarted worker only
    { std::lock_guard lock(g_lock); g_test_focus = 1; send_command(game, CMD_DEBUG_CRASH); }
    bool restarted = wait_for([&] { return game.spawns == spawns0 + 1 && running(game); }, 10000);
    SetEnvironmentVariableA("ORE_START_CONTROL", nullptr);
    bool title = wait_for([] { return strstr(game.shm->h.status, "state=title") && strstr(game.shm->h.status, "ai=0"); }, 30000);
    key(S + 5); // Enter
    wait_for([] { return strstr(game.shm->h.status, "state=play") != nullptr; }, 5000);
    settle();
    std::string label;
    { std::lock_guard lock(g_lock); label = room.shm->h.screen.mode; }
    check(19, restarted && title && has("state=play") && has("ai=0") && has("mouse=1") && game.shm->h.mouse_look && label.rfind("Mouse look on", 0) == 0,
          "start_control \"player\": the human plays from the start, the mouse captured once the view is ready, the label says so: '%s'", label.c_str());
    key(KP_ADD); // back to the auto-player
    { std::lock_guard lock(g_lock); g_test_focus = -1; }
  }

  // 35. Held builds (owner decision 9): a source changed from outside (an agent's) builds, but the new build waits while
  // the human plays and swaps in at the next free moment (the pause menu); the owner's edit (the code editor's save)
  // swaps in at once, mid-play.
  const char* walk = "endless walking simulator through meadows, forests and ruins";
  const char* kOrig = "colour=0.90,0.45,0.15";
  {
    { std::lock_guard lock(g_lock); submit_prompt("game", walk); }
    wait_for([&] { return running(game) && !strcmp(game.shm->h.prompts[0].current, walk) && strstr(game.shm->h.status, "state=title"); }, 30000);
    key(KP_ADD); // the human, on the title
    key(S + 5); // Enter: playing
    bool playing = wait_for([] { return strstr(game.shm->h.status, "state=play") && strstr(game.shm->h.status, "ai=0") && !game.shm->h.free; }, 5000);
    int build0 = game.build, spawns0 = game.spawns;
    write_file(kSource, with_colour("0.25f, 0.55f, 0.85f")); // from outside
    bool held = wait_for([] { return !game.held.empty(); }, 240000);
    pause(3000);
    bool waited;
    { std::lock_guard lock(g_lock); waited = !game.held.empty() && game.build == build0 + 1 && game.spawns == spawns0 && strstr(game.shm->h.status, kOrig) && strstr(game.shm->h.status, "state=play") && !game.shm->h.free; }
    shot("shot_build_held");
    check(35, playing && held && waited, "an outside change built (build %d) and is held while the human plays: the old build still on screen 3 s later (the 'New build ready' badge: crashes/selftest/shot_build_held.png)", game.build);
    key(S + 1); // Escape: the pause menu, a free moment
    bool swapped = wait_for([] { return running(game) && strstr(game.shm->h.status, "colour=0.25,0.55,0.85"); }, 30000);
    check(35, swapped && game.held.empty() && has("pause=1") && has("ai=0"), "paused: the held build swapped in (build %d) and came back paused, the human's: %s", game.build, swapped ? "yes" : "no");
    key(S + 1); // resume
    wait_for([] { return strstr(game.shm->h.status, "pause=0") && !game.shm->h.free; }, 5000);
    bool ever_held = false, free_seen = false;
    owner_write(g_original); // the owner's edit, mid-play
    bool at_once = wait_for([&] { ever_held |= !game.held.empty(); free_seen |= !game.swapping && game.shm->h.free; return running(game) && strstr(game.shm->h.status, kOrig); }, 240000);
    check(35, at_once && !ever_held && !free_seen && has("state=play") && has("pause=0"), "the code editor's save swapped in at once while playing, never held (build %d)", game.build);
  }

  // 36. A changed record: the on-screen game's record rewritten in prompts.json from outside goes in only at a free moment.
  {
    std::string lib_path = ore_path("run/library_" + std::to_string(GetCurrentProcessId()) + "/prompts.json"), text0 = read_file(lib_path);
    nlohmann::ordered_json lib = nlohmann::ordered_json::parse(text0, nullptr, false);
    std::string title0 = lib.is_object() ? lib["game"][walk].value("title", "") : "";
    lib["game"][walk]["title"] = "REWRITTEN BY WORK";
    write_file(lib_path, lib.dump(1, '\t'));
    pause(4000);
    bool waited = has("state=play") && !has("level=REWRITTEN BY WORK") && has(("level=" + title0).c_str());
    key(S + 1); // Escape: the pause menu, a free moment
    bool loaded = wait_for([] { return strstr(game.shm->h.status, "level=REWRITTEN BY WORK") != nullptr; }, 20000);
    check(36, !title0.empty() && waited && loaded, "the game record rewritten mid-play: still '%s' 4 s later while playing; paused, it loaded the new record: %s", title0.c_str(), loaded ? "yes" : "no");
    wait_for([] { return game.shm->h.free; }, 5000); // the new load: free again
    write_file(lib_path, text0);
    bool back = wait_for([&] { return strstr(game.shm->h.status, ("level=" + title0).c_str()) != nullptr; }, 20000);
    pause(2000);
    bool once = has(("level=" + title0).c_str());
    check(36, back && once, "the record put back loads at once on the free title: '%s'", title0.c_str());
    key(KP_ADD); // the auto-player again
  }
}

// ---------- stage 5a: the editor (shell/editor.cpp) ----------
// Events as the window gets them: keys, the pointer, a click, typed text (the text is a literal that lives for the
// whole run, so SDL needs no copy).
static SDL_WindowID window_id() {
  return g_play_window_id.load();
}
static void push_key(SDL_Keycode k, SDL_Scancode sc) {
  for (bool down : {true, false}) {
    SDL_Event e{};
    e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    e.key.windowID = window_id(), e.key.key = k, e.key.scancode = sc, e.key.down = down;
    SDL_PushEvent(&e);
  }
}
static void push_pointer(float x, float y, bool click, SDL_WindowID id = window_id()) {
  SDL_Event e{};
  e.type = SDL_EVENT_MOUSE_MOTION;
  e.motion.windowID = id, e.motion.x = x, e.motion.y = y;
  SDL_PushEvent(&e);
  for (int k = 0; click && k < 2; k++) {
    SDL_Event b{};
    b.type = k ? SDL_EVENT_MOUSE_BUTTON_UP : SDL_EVENT_MOUSE_BUTTON_DOWN;
    b.button.windowID = id, b.button.button = SDL_BUTTON_LEFT, b.button.down = !k, b.button.clicks = 1, b.button.x = x, b.button.y = y;
    SDL_PushEvent(&b);
  }
}
static void push_text(const char* literal) {
  SDL_Event e{};
  e.type = SDL_EVENT_TEXT_INPUT;
  e.text.windowID = window_id(), e.text.text = literal;
  SDL_PushEvent(&e);
}
static void frames(int n) {
  uint64_t f = g_shell_frames;
  wait_for([&] { return g_shell_frames >= f + n; }, 3000);
}
static void shot5(const char* name) { shot_to(ore_path(std::string("judging/stage5a/") + name + ".png")); }
static bool in_frame(std::function<void()> f) { // f runs inside the main loop's next editor frame (ImGui's state is only safe there)
  { std::lock_guard lock(g_lock); g_in_frame = std::move(f); }
  return wait_for([] { return !g_in_frame; }, 3000);
}
static nlohmann::json read_json(const std::string& p) { return nlohmann::json::parse(read_file(p), nullptr, false); }

static void editor_checks() {
  wait_for([] { return running(game) && running(room); }, 30000);
  int gs = game.spawns, rs = room.spawns;
  fs::create_directories(ore_path("judging/stage5a"));

  // 20. F2 opens the editor beside the untouched 1280 x 720 screen and the workers carry on; Play goes back.
  {
    bool was_off;
    { std::lock_guard lock(g_lock); was_off = !g_editor && g_window_px[0] == 1280 && g_window_px[1] == 720; }
    push_key(SDLK_F2, SDL_SCANCODE_F2);
    bool on = wait_for([] { return g_editor && g_editor_window_id && g_window_px[0] == 1280 && g_window_px[1] == 720; }, 3000);
    frames(5);
    bool going = advancing(game, 500) && advancing(room, 500);
    shot5("editor");
    check(20, was_off && on && going && game.spawns == gs && room.spawns == rs,
          "the play screen at start: %s; F2 opens the editor, window %d x %d; both workers advancing, no restart: %s", was_off ? "yes" : "no",
          g_window_px[0], g_window_px[1], going ? "yes" : "no");
    float x, y;
    { std::lock_guard lock(g_lock); x = g_play_at[0], y = g_play_at[1]; }
    push_pointer(x, y, true, g_editor_window_id);
    bool off = wait_for([] { return !g_editor && g_window_px[0] == 1280 && g_window_px[1] == 720; }, 3000);
    check(20, off && advancing(game, 500), "clicking Play (at %.0f, %.0f) goes back to the play screen (window %d x %d)", x, y, g_window_px[0], g_window_px[1]);
  }

  // 21. Bug notes: saved at once with area, text, time, the area's prompt and its picture from shared memory, and again
  // on every change; F3 over the webcam starts a room note typed through the window; Fixed moves a note.
  {
    std::string path, prompt;
    unsigned w, h;
    { std::lock_guard lock(g_lock); path = note_start("game"), prompt = game.shm->h.prompts[0].current, w = game.shm->h.width, h = game.shm->h.height; }
    nlohmann::json j0 = read_json(path);
    { std::lock_guard lock(g_lock); note_set_text("the tree floats"); }
    nlohmann::json j1 = read_json(path);
    { std::lock_guard lock(g_lock); note_set_text("the tree floats above the ground"); }
    nlohmann::json j = read_json(path);
    std::string png = fs::path(path).replace_extension(".png").string();
    int pw = 0, ph = 0, pc = 0;
    bool pic = stbi_info(png.c_str(), &pw, &ph, &pc) && pw == (int)w && ph == (int)h;
    bool fields = j.is_object() && j.value("area", "") == "game" && j.value("text", "") == "the tree floats above the ground" &&
                  j.value("time", "").size() == 19 && j.value("prompt", "?") == prompt && j.value("picture", "") == fs::path(png).filename().string();
    check(21, fields && j0.is_object() && j0.value("text", "?") == "" && j1.is_object() && j1.value("text", "") == "the tree floats" && pic,
          "note %s written on starting and on every change: area '%s', time '%s', prompt '%s', picture %d x %d (the game's frame %u x %u)",
          fs::path(path).filename().string().c_str(), j.value("area", "").c_str(), j.value("time", "").c_str(), j.value("prompt", "").c_str(), pw, ph, w, h);

    float rx, ry;
    { std::lock_guard lock(g_lock); rx = g_rect[1][0] + g_rect[1][2] * 0.12f, ry = g_rect[1][1] + g_rect[1][3] / 2; } // the room beside the streamer (check 33: on him)
    push_pointer(rx, ry, false);
    frames(3);
    push_key(SDLK_F3, SDL_SCANCODE_F3);
    bool up = wait_for([] { return !g_note.path.empty() && g_note.j.value("area", "") == "room"; }, 3000);
    frames(4);
    push_text("the lamp flickers");
    bool typed = wait_for([] { return g_note.text == "the lamp flickers"; }, 3000);
    std::string room_path, room_prompt, streamer;
    { std::lock_guard lock(g_lock); room_path = g_note.path, room_prompt = room.shm->h.prompts[1].current, streamer = room.shm->h.prompts[0].current; }
    shot5("quick_note");
    nlohmann::json r = read_json(room_path);
    check(21, up && typed && r.is_object() && r.value("area", "") == "room" && r.value("text", "") == "the lamp flickers" && r.value("prompt", "?") == room_prompt &&
                  r.value("streamer_prompt", "?") == streamer && fs::exists(fs::path(room_path).replace_extension(".png")),
          "F3 over the webcam (%.0f, %.0f) opens a room note; the typed text is on disk at once: '%s', prompt '%s', streamer '%s'", rx, ry,
          r.is_object() ? r.value("text", "").c_str() : "", r.is_object() ? r.value("prompt", "").c_str() : "", r.is_object() ? r.value("streamer_prompt", "").c_str() : "");
    push_key(SDLK_RETURN, SDL_SCANCODE_RETURN);
    bool closed = wait_for([] { return g_note.path.empty(); }, 3000);
    bool kept = fs::exists(room_path);
    bool fixed;
    { std::lock_guard lock(g_lock); fixed = note_fixed(path); }
    std::string to = g_notes_dir + "/fixed/" + fs::path(path).filename().string();
    std::vector<std::string> open;
    { std::lock_guard lock(g_lock); open = notes_list("open"); }
    nlohmann::json moved_j = read_json(to);
    bool moved = fixed && moved_j.is_object() && fs::exists(fs::path(to).replace_extension(".png")) && !fs::exists(path) && !fs::exists(png) &&
                 std::find(open.begin(), open.end(), path) == open.end() && moved_j.value("text", "") == "the tree floats above the ground";
    check(21, closed && kept && moved, "Enter closes the quick note and keeps it; Fixed moves %s and its picture to notes/fixed/; open notes left: %zu",
          fs::path(path).filename().string().c_str(), open.size());
    std::error_code ec;
    fs::copy_file(to, ore_path("judging/stage5a/sample_note.json"), fs::copy_options::overwrite_existing, ec);
    fs::copy_file(fs::path(to).replace_extension(".png"), ore_path("judging/stage5a/sample_note.png"), fs::copy_options::overwrite_existing, ec);
    { std::lock_guard lock(g_lock); g_editor = true, note_start("game"), note_set_text("arrows fly through the wall\nseen twice on the left"); }
    frames(10);
    shot5("notes");
  }

  // 22. The code editor opens and saves only .cpp / .h files under engine/core, engine/game and engine/room.
  {
    std::vector<std::string> refused = {ore_path("shell/main.cpp"), ore_path("core/../shell/shell.h"), res_path("res://library/prompts.json"),
                                        ore_path("core/log.txt"), ore_path("game/../../game/game.gd"), "C:/Windows/win.ini", ""};
    std::vector<std::string> allowed = {ore_path("core/log.h"), ore_path("game/main.cpp"), ore_path("room/main.cpp"), ore_path("game/./sandbox.h")};
    std::string bad;
    for (auto& p : refused)
      if (code_allowed(p)) bad += " allowed:" + p;
    for (auto& p : allowed)
      if (!code_allowed(p)) bad += " refused:" + p;
    bool open_refused, save_refused;
    std::string probe = ore_path("shell/selftest_probe.h");
    {
      std::lock_guard lock(g_lock);
      open_refused = !code_open(ore_path("shell/main.cpp"));
      Code keep = g_code;
      g_code.path = probe, g_code.text = "int x;", g_code.saved = "";
      save_refused = !code_save() && !fs::exists(probe);
      g_code = keep;
    }
    check(22, bad.empty() && open_refused && save_refused,
          "%zu paths refused (shell/, ..-escapes, the library, a .txt, Godot's .gd, C:/Windows, empty), %zu allowed; opening shell/main.cpp refused; saving into shell/ refused, nothing written%s",
          refused.size(), allowed.size(), bad.c_str());
  }

  // 23. Save in the code editor starts the live rebuild; a broken edit lists the compiler's error at its file and line
  // (clicking it jumps there) while the old build keeps running; saving the file back builds again.
  {
    int build0 = game.build;
    bool opened;
    std::string original;
    {
      std::lock_guard lock(g_lock);
      g_editor = true;
      opened = code_open(kSource), original = g_code.text, g_code.text += "\nint broken = ;\n";
      code_save();
    }
    int want = (int)std::count(original.begin(), original.end(), '\n') + 2;
    bool failed = wait_for([] { return g_build_result[0].done && !g_build_result[0].ok && !game.building; }, 240000);
    BuildError hit{};
    std::string errs;
    {
      std::lock_guard lock(g_lock);
      for (auto& e : g_build_result[0].errors) {
        std::error_code ec;
        errs += " " + (e.file.empty() ? e.text : fs::path(e.file).filename().string() + ":" + std::to_string(e.line));
        if (!e.file.empty() && fs::equivalent(e.file, kSource, ec) && e.line == want) hit = e;
      }
    }
    bool alive = advancing(game, 1000);
    bool jumped;
    { std::lock_guard lock(g_lock); jumped = !hit.file.empty() && code_jump(hit) && g_code.mark == want; }
    frames(10);
    int cursor = -1;
    in_frame([&] { ImGuiContext& g = *GImGui; cursor = g.ActiveId && g.InputTextState.ID == g.ActiveId ? g.InputTextState.GetCursorPos() : -1; });
    frames(2);
    in_frame([] { ImGui::ClearActiveID(); }); // the box lets go, as a click elsewhere would: it shows the text the test puts back below
    shot5("build_error");
    check(23, opened && failed && !hit.file.empty() && jumped && alive && game.build == build0,
          "Save of a broken game/main.cpp: the build failed, the error at main.cpp:%d listed (errors:%s), clicking it marks line %d; the old build %d still advancing: %s",
          want, errs.c_str(), g_code.mark, game.build, alive ? "yes" : "no");
    check(23, cursor == (int)original.size() + 1, "the code box took the text cursor at the start of line %d: byte %d (want %zu)", want, cursor, original.size() + 1);
    bool restored;
    { std::lock_guard lock(g_lock); g_code.text = original, restored = code_save() && read_file(kSource) == g_original; }
    bool rebuilt = wait_for([&] { return g_build_result[0].done && g_build_result[0].ok && game.build > build0 && running(game); }, 240000);
    frames(10);
    shot5("build_ok");
    check(23, restored && rebuilt, "the file saved back byte for byte: %s; built again, build %d running", restored ? "yes" : "no", game.build);
    { std::lock_guard lock(g_lock); g_editor = false; }
  }
}

// ---------- stage 5b: the prompt lists and the prompt simulator (shell/editor.cpp, core/explain.cpp) ----------
static void shot5b(const char* name) { shot_to(ore_path(std::string("judging/stage5b/") + name + ".png")); }
static const ShmPrompt& box_of(const std::string& area) { // under g_lock
  Worker& w = area == "game" ? game : room;
  return w.shm->h.prompts[area == "room" ? 1 : 0];
}
// The prompt into its box as the editor sends it, then the box's own status line once its worker built it.
static std::string box_status(const std::string& area, const std::string& prompt, const std::string& expect) {
  std::string key = Lib::norm(prompt), st;
  const bool unseen = expect == Boxes::NEW_SAVED; // play keeps what shows: listed once instead of loaded
  bool got = wait_for([&] {
    const ShmPrompt& b = box_of(area);
    st = b.status;
    return g_pending.empty() && b.progress < 0 && (unseen ? key != b.current && listed(area, prompt) == 1 : key == b.current) && st.rfind(expect, 0) == 0;
  }, 30000);
  return got ? st : "(timed out; last: " + st + ")";
}

static void prompt_checks() {
  wait_for([] { return running(game) && running(room); }, 30000);
  fs::create_directories(ore_path("judging/stage5b"));
  std::string words_real = read_file(res_path("res://library/words.json")), genres_real = read_file(res_path("res://library/genres.json"));
  { std::lock_guard lock(g_lock); g_editor = true; }
  wait_for([] { return g_editor && g_editor_window_id; }, 3000);

  // 24. The Prompts panel lists every record of each box, searchable; a click loads it into its area; a record's
  // fields are edited and saved into prompts.json (the scratch library's) in the file's own style.
  {
    nlohmann::json lib = read_json(Lib::path_of(Lib::PROMPTS));
    std::string counts;
    bool all = lib.is_object(), search = true;
    {
      std::lock_guard lock(g_lock);
      for (const char* a : {"streamer", "room", "game"}) {
        size_t shown = prompt_list(a, "").size(), want = lib.value(a, nlohmann::json::object()).size(), hits = 0;
        for (auto& [k, r] : lib[a].items()) {
          std::string hay = k + "\n" + (r.is_object() && r.value("prompt", "") != "" ? r.value("prompt", "") : k);
          for (auto& ch : hay) ch = (char)tolower((unsigned char)ch);
          hits += hay.find("fps") != std::string::npos;
        }
        all &= shown == want && want > 0;
        search &= prompt_list(a, "FPS").size() == hits;
        counts += std::string(a) + " " + std::to_string(shown) + "/" + std::to_string(want) + "  ";
      }
      g_editor_focus = "Prompts";
    }
    check(24, all && search, "the Prompts panel lists each box's records as the library holds them (shown/in prompts.json): %s; a search lists the records holding it", counts.c_str());
    frames(5);
    shot5b("prompts");
    std::string key = "beach";
    std::string prompt = lib["game"][key].value("prompt", key);
    { std::lock_guard lock(g_lock); prompt_load("game", key); }
    std::string st = box_status("game", prompt, "");
    check(24, st != "" && st[0] != '(',"clicking the game record '%s' loads it into the game area: status '%s'", key.c_str(), st.c_str());
    bool opened;
    {
      std::lock_guard lock(g_lock);
      opened = record_open("game", key);
      g_rec.rec["title"] = "TEST TITLE", g_rec.text = json_text(g_rec.rec, "\t"); // as the form does
      record_save();
      g_editor_focus = "Prompts";
    }
    std::string text = read_file(Lib::path_of(Lib::PROMPTS));
    nlohmann::json after = read_json(Lib::path_of(Lib::PROMPTS));
    bool kept = after.is_object();
    for (const char* a : {"streamer", "room", "game"}) kept &= after.is_object() && after[a].size() == lib[a].size();
    check(24, opened && after.is_object() && after["game"][key].value("title", "") == "TEST TITLE" && kept && text.rfind("{\n\t\"", 0) == 0 &&
              fs::path(Lib::path_of(Lib::PROMPTS)).parent_path().filename().string().rfind("library_", 0) == 0,
          "the record editor saves '%s' with its new title into the scratch prompts.json (tabs as before, every area's count the same): %s", key.c_str(), g_rec.msg.c_str());
    frames(5);
    shot5b("record_editor");
  }

  // 25. The simulator explains the keyword engine; the real box loads only an exact record (an unseen prompt is listed,
  // nothing composed: owner, 8 Dec 2026): an exact record, a streamer with an unknown word, genre games, a camera clash.
  {
    const char* cases[][2] = {{"streamer", "old captain with a red coat zorbly"}, {"streamer", "ore"}, {"game", "gta fps"}, {"game", "fps third person shooter"}};
    for (auto& c : cases) {
      std::string line, status;
      { std::lock_guard lock(g_lock); sim_set(c[0], c[1]), line = g_sim.result.value("status_line", ""), status = g_sim.result.value("status", ""), box_enter(c[0], c[1]); }
      const std::string expect = status == "exact" ? line : Boxes::NEW_SAVED;
      std::string st = box_status(c[0], c[1], expect);
      check(25, !line.empty() && st.rfind(expect, 0) == 0, "%s '%s': the simulator says %s, '%s'; the box then reads '%s'", c[0], c[1], status.c_str(), line.c_str(), st.c_str());
    }
    std::string lines;
    { std::lock_guard lock(g_lock); sim_set("game", "fps third person shooter"), lines = json_text(g_sim.result["lines"]); }
    check(25, lines.find("clash (camera)") != std::string::npos && lines.find("came first and won") != std::string::npos, "the clash is explained: %s", lines.c_str());
  }

  // 26. An edited word mapping changes the simulation and lands in the scratch library's word list (one line, in its
  // style); the real words.json and genres.json are untouched.
  {
    const char* p = "old captain with a red coat zorbly";
    std::string before, after, msg, msg2, file = Lib::path_of(Lib::_at(Lib::WORDS, false));
    bool tinted = false;
    {
      std::lock_guard lock(g_lock);
      sim_set("streamer", p);
      for (auto& w : g_sim.result["words"]) if (w["word"] == "zorbly") before = w["what"].get<std::string>();
      g_sim.word = "zorbly", g_sim.meaning = "{\"kind\": \"adjective\", \"sense\": \"colour\", \"tint\": \"#20c0a0\"}";
      g_editor_focus = "Simulator";
    }
    frames(5);
    shot5b("simulator_word");
    {
      std::lock_guard lock(g_lock);
      msg = sim_save_word("zorbly", g_sim.meaning);
      file = Lib::path_of(Lib::_at(Lib::WORDS, false));
      for (auto& w : g_sim.result["words"]) if (w["word"] == "zorbly") after = w["what"].get<std::string>();
      for (auto& [part, c] : g_sim.result["rec"]["tints"].items()) tinted |= c == Lib::paint("#20c0a0");
    }
    nlohmann::json words = read_json(file);
    check(26, before == "not understood" && after.find("tint #20c0a0") != std::string::npos && tinted && words.is_object() &&
              words["words"]["zorbly"].value("tint", "") == "#20c0a0" && fs::path(file).parent_path() == fs::path(g_notes_dir).parent_path() &&
              read_file(res_path("res://library/words.json")) == words_real,
          "'zorbly' was '%s', remapped in the simulator: '%s' (%s), the streamer's outfit takes the colour; saved to %s, the real words.json unchanged", before.c_str(), after.c_str(), msg.c_str(), file.c_str());
    frames(5);
    shot5b("simulator");
    {
      std::lock_guard lock(g_lock);
      msg2 = sim_save_record();
      after = g_sim.result.value("status", "");
    }
    nlohmann::json lib = read_json(Lib::path_of(Lib::PROMPTS));
    check(26, after == "exact" && lib["streamer"].contains(Lib::norm(p)) && lib["streamer"][Lib::norm(p)].value("by", "") == "owner",
          "Save as record: '%s' (%s); the simulator now finds an exact record", msg2.c_str(), after.c_str());
  }

  // 27. Try it puts the simulated prompt into its live box; a game word mapped in the simulator is read by the game
  // worker too (its genre data is made again when genres.json changes).
  {
    std::string msg, line;
    {
      std::lock_guard lock(g_lock);
      sim_set("game", "zorbquest");
      msg = sim_save_word("zorbquest", "{\"means\": \"fps\"}");
      line = g_sim.result.value("status_line", "");
      sim_try();
    }
    std::string st = box_status("game", "zorbquest", Boxes::NEW_SAVED); // the keyword engine builds it; play only lists it
    check(27, line.rfind("Built: ", 0) == 0 && st == Boxes::NEW_SAVED && read_file(res_path("res://library/genres.json")) == genres_real,
          "game word 'zorbquest' mapped to fps (%s); Try it: the simulator said '%s', the game box lists the unseen prompt: '%s'; the real genres.json unchanged", msg.c_str(), line.c_str(), st.c_str());
    { std::lock_guard lock(g_lock); sim_set("streamer", "old captain with a red coat zorbly"), line = g_sim.result.value("status_line", ""), sim_try(); }
    st = box_status("streamer", "old captain with a red coat zorbly", line);
    check(27, st.rfind(line, 0) == 0, "Try it for a streamer: the room worker shows it, its box reads '%s'", st.c_str());
  }
  { std::lock_guard lock(g_lock); g_editor = false; }
}

// ---------- stage 5c: the level editor ----------
static void shot5c(const char* name) { shot_to(ore_path(std::string("judging/stage5c/") + name + ".png")); }
static int find_obj(const nlohmann::json& rec, const std::string& label) { // the first thing with that label (else the first model)
  auto objs = ed_objects(rec);
  int model = -1;
  for (int i = 0; i < (int)objs.size(); i++) {
    if (objs[i].label == label) return i;
    if (model < 0 && objs[i].item >= 0 && rec["items"][i].contains("glb")) model = i;
  }
  return model;
}
static int find_point(const nlohmann::json& rec, const std::string& key) {
  auto objs = ed_objects(rec);
  for (int i = 0; i < (int)objs.size(); i++)
    if (objs[i].key == key) return i;
  return -1;
}
static std::string world_field(const char* key) { // from the game worker's block-world line (under g_lock)
  size_t at = g_lvl.world.find(std::string(" ") + key + "=");
  if (g_lvl.world.rfind(std::string(key) + "=", 0) == 0) at = 0;
  else if (at != std::string::npos) at++;
  if (at == std::string::npos) return "";
  size_t a = at + strlen(key) + 1, b = std::string(key) == "last" ? std::string::npos : g_lvl.world.find(' ', a);
  return g_lvl.world.substr(a, b == std::string::npos ? std::string::npos : b - a);
}
static bool edit_on(Worker& w, int want_w) { return g_lvl.ready && w.shm->h.width == (uint32_t)want_w && strstr(w.shm->h.status, " ed=1,"); }
// The camera as the worker reported it on entering (to put it back for a picture).
static std::string cam_text() { return std::to_string(g_lvl.cam[0]) + " " + std::to_string(g_lvl.cam[1]) + " " + std::to_string(g_lvl.cam[2]) + " " + std::to_string(g_lvl.cam[3]) + " " + std::to_string(g_lvl.cam[4]); }
// Select by clicking the middle of the view after the camera has framed the thing: the worker's own pick answers.
static bool click_pick(int i) {
  { std::lock_guard lock(g_lock); lvl_select(i), lvl_frame(); }
  frames(10);
  { std::lock_guard lock(g_lock); lvl_select(-1); }
  push_pointer(640, 360, true); // through the window: the middle of the edit view (the worker's pixel 320, 180)
  return wait_for([&] { return g_lvl.sel == i; }, 3000);
}

static void level_checks() {
  wait_for([] { return running(game) && running(room); }, 30000);
  fs::create_directories(ore_path("judging/stage5c"));
  { std::lock_guard lock(g_lock); g_editor = true, g_editor_focus = "Level"; }
  wait_for([] { return g_editor && g_editor_window_id; }, 3000);
  const std::string prompts = Lib::path_of(Lib::PROMPTS);

  // 28. The room: edit mode in the room worker (no restart), its things listed from the record it shows; a click in the
  // view selects; move, turn, scale, duplicate, delete, add from the palette change the record and the worker shows each;
  // Save writes the scratch prompts.json; undo back to the start; leaving returns to normal play.
  {
    int gs = game.spawns, rs = room.spawns;
    bool entered;
    { std::lock_guard lock(g_lock); entered = lvl_enter(1); }
    bool ready = wait_for([] { return edit_on(room, 640) && g_lvl.cam[1] != 0; }, 8000);
    nlohmann::json orig, lib0 = read_json(prompts);
    std::string key, cam0;
    { std::lock_guard lock(g_lock); orig = g_lvl.orig, key = g_lvl.key, cam0 = cam_text(); }
    size_t n = orig.value("items", nlohmann::json::array()).size();
    bool same = lib0["room"].contains(key) && lib0["room"][key] == orig;
    check(28, entered && ready && same && n > 0 && room.spawns == rs && game.spawns == gs && advancing(room, 500) && advancing(game, 500),
          "edit mode in the room worker, no restart (picture %ux%u); it shows the room record '%s' as prompts.json holds it: %s (%zu items, %zu things listed); the game plays on",
          room.shm->h.width, room.shm->h.height, key.c_str(), same ? "yes" : "no", n, ed_objects(orig).size());
    int bed = find_obj(orig, "bed");
    bool picked = click_pick(bed);
    check(28, bed >= 0 && picked, "framed and clicked in the middle of the view: the worker picked thing %d ('%s'), selected in the list", bed, bed >= 0 ? ed_objects(orig)[bed].label.c_str() : "?");
    std::string lamp = "res://assets/props/table_lamp/table_lamp.glb";
    int copy = -1, added = -1, after_del = -1;
    bool steps;
    {
      std::lock_guard lock(g_lock);
      steps = lvl_change([&](nlohmann::json& r) { return ed_move(r, bed, {0.5f, 0, 0}); }) && lvl_change([&](nlohmann::json& r) { return ed_turn(r, bed, 15); }) &&
              lvl_change([&](nlohmann::json& r) { return ed_scale(r, bed, 1.1f); }) && lvl_change([&](nlohmann::json& r) { return (copy = ed_duplicate(r, bed)) >= 0; }) &&
              lvl_change([&](nlohmann::json& r) { after_del = ed_delete(r, copy); return true; }) &&
              lvl_change([&](nlohmann::json& r) { return (added = ed_add(r, lamp, {g_lvl.drop[0], g_lvl.drop[1], g_lvl.drop[2]})) >= 0; });
      lvl_select(bed);
      post_event(room, "ed_camset", cam0);
    }
    bool shown = wait_for([&] { return status_raw(room, " ed=", 1) == n + 1 && status_raw(room, " ed=", 2) == bed; }, 3000);
    nlohmann::json now;
    { std::lock_guard lock(g_lock); now = g_lvl.rec; }
    const nlohmann::json &a = orig["items"][bed], &b = now["items"][bed];
    bool expect = fabs(b["p"][0].get<double>() - std::round((a["p"][0].get<double>() + 0.5) * 1000) / 1000) < 1e-6 && b["yaw"] != a["yaw"] && b["scale"] != a["scale"] &&
                  copy == (int)n && after_del == (int)n - 1 && added == (int)n && now["items"].size() == n + 1 && now["items"][n]["glb"] == lamp;
    frames(8);
    shot5c("room_editor");
    check(28, steps && expect && shown, "moved 0.5 m, turned 15 degrees, scaled 1.1, duplicated and deleted, a table lamp added where the view looks: the record holds each (%zu items) and the worker shows it: %s",
          now["items"].size(), shown ? "yes" : "no");
    std::string msg;
    { std::lock_guard lock(g_lock); msg = lvl_save(); }
    nlohmann::json lib1 = read_json(prompts);
    bool others = lib1["game"] == lib0["game"] && lib1["streamer"] == lib0["streamer"];
    for (auto& [k, v] : lib0["room"].items())
      if (k != key) others &= lib1["room"][k] == v;
    check(28, msg.rfind("saved", 0) == 0 && lib1["room"][key]["items"] == now["items"] && others && read_file(prompts).rfind("{\n\t\"", 0) == 0,
          "Save: %s; the scratch prompts.json holds the edited items, every other record as it was", msg.c_str());
    int undone = 0;
    bool back;
    { std::lock_guard lock(g_lock); while (lvl_undo()) undone++; back = g_lvl.rec == orig; msg = lvl_save(); }
    nlohmann::json lib2 = read_json(prompts);
    bool shows = wait_for([&] { return status_raw(room, " ed=", 1) == n; }, 3000);
    check(28, undone == 6 && back && lib2["room"][key] == orig && shows, "%d undo steps back to the record as it was, saved again: prompts.json holds the original record: %s; the worker shows it: %s",
          undone, lib2["room"][key] == orig ? "yes" : "no", shows ? "yes" : "no");
    { std::lock_guard lock(g_lock); lvl_leave(); }
    bool left = wait_for([] { return g_lvl.worker < 0 && room.shm->h.width == 120 && strstr(room.shm->h.status, " ed=0,"); }, 3000);
    check(28, left && room.spawns == rs && game.spawns == gs && advancing(room, 500), "Leave: the room worker back to its webcam picture (%ux%u), never restarted", room.shm->h.width, room.shm->h.height);
  }

  // 29. A game level (a walking sim): its things and its start point in the game worker's edit view; added, moved, saved;
  // Play from here leaves edit mode with the player at the camera and the game playing on.
  {
    { std::lock_guard lock(g_lock); box_enter("game", "beach"); }
    std::string st = box_status("game", "beach", "Loaded saved");
    wait_for([] { return strstr(game.shm->h.status, "state=play"); }, 20000);
    int gs = game.spawns, rs = room.spawns;
    bool entered;
    { std::lock_guard lock(g_lock); entered = lvl_enter(0); }
    bool ready = wait_for([] { return edit_on(game, 640) && g_lvl.mode == "level" && g_lvl.cam[1] != 0; }, 8000);
    nlohmann::json orig, lib0 = read_json(prompts);
    std::string key, mode;
    { std::lock_guard lock(g_lock); orig = g_lvl.orig, key = g_lvl.key, mode = g_lvl.mode; }
    size_t n = orig.value("items", nlohmann::json::array()).size();
    check(29, entered && ready && key == "beach" && game.spawns == gs && advancing(game, 500) && advancing(room, 500),
          "'beach' (%s) in the game worker's edit mode '%s', no restart; %zu fixed things and the start point listed", st.c_str(), mode.c_str(), n);
    std::string rock = "res://assets/level/rock_large/rock_large.glb";
    int added = -1, start = find_point(orig, "start");
    glm::vec3 drop;
    bool steps;
    {
      std::lock_guard lock(g_lock);
      drop = {g_lvl.drop[0], g_lvl.drop[1], g_lvl.drop[2]};
      steps = lvl_change([&](nlohmann::json& r) { return (added = ed_add(r, rock, drop)) >= 0; });
      start = find_point(g_lvl.rec, "start");
      steps = steps && lvl_change([&](nlohmann::json& r) { return ed_move(r, start, {2, 0, 0}); });
    }
    bool shown = wait_for([&] { return status_raw(game, " ed=", 1) == n + 1; }, 3000);
    bool picked = click_pick(added);
    { std::lock_guard lock(g_lock); post_event(game, "ed_camset", std::to_string(drop.x) + " " + std::to_string(drop.y + 3) + " " + std::to_string(drop.z + 7) + " 0 -0.35"); }
    frames(10);
    shot5c("level_editor");
    check(29, steps && shown && picked, "a large rock added where the view looks (%.1f, %.1f, %.1f), the start moved 2 m: the worker shows the rock (%.0f things); a click picks it: %s",
          drop.x, drop.y, drop.z, status_num(game, " ed=", 1), picked ? "yes" : "no");
    std::string msg;
    nlohmann::json now;
    { std::lock_guard lock(g_lock); msg = lvl_save(), now = g_lvl.rec; }
    nlohmann::json lib1 = read_json(prompts), saved = lib1["game"][key];
    check(29, msg.rfind("saved", 0) == 0 && saved["items"] == now["items"] && saved["start"] == now["start"] && saved["world"] == lib0["game"][key]["world"] &&
                  lib1["room"] == lib0["room"],
          "Save: %s; prompts.json's 'beach' has the rock and the new start; its world (with what the game leaves out at load) as stored", msg.c_str());
    float cx, cz;
    { std::lock_guard lock(g_lock); cx = g_lvl.cam[0], cz = g_lvl.cam[2]; lvl_leave(true); }
    bool left = wait_for([] { return g_lvl.worker < 0 && game.shm->h.width == game_resolution.w && game.shm->h.height == game_resolution.h && strstr(game.shm->h.status, " ed=0,"); }, 3000);
    float px = status_num(game, "pos="), pz = status_num(game, "pos=", 2);
    bool plays = advancing(game, 1000) && strstr(game.shm->h.status, "state=play");
    check(29, left && fabsf(px - cx) < 1.5f && fabsf(pz - cz) < 1.5f && plays && game.spawns == gs && room.spawns == rs,
          "Play from here: edit mode left, the player at the camera (%.1f, %.1f; camera %.1f, %.1f), the game playing on, no restart", px, pz, cx, cz);
  }

  // 30. The block world: fly, place and remove blocks, fill and clear a box, undo; Save writes the world as the game
  // saves it (only after the panel's confirm) into the scratch save folder, and it reloads; a new seed makes a new
  // world that is not saved; the spawn point.
  {
    { std::lock_guard lock(g_lock); box_enter("game", "minecraft"); }
    std::string st = box_status("game", "minecraft", "Loaded saved");
    wait_for([] { return strstr(game.shm->h.status, "state=play") && strstr(game.shm->h.status, " box="); }, 60000);
    int gs = game.spawns;
    bool entered;
    { std::lock_guard lock(g_lock); entered = lvl_enter(0); }
    bool ready = wait_for([] { return edit_on(game, 640) && g_lvl.mode == "world" && !g_lvl.world.empty(); }, 8000);
    std::string save, scratch = fs::absolute(Lib::path_of(Lib::ROOT)).string();
    size_t blocks;
    float px = status_num(game, "pos="), py = status_num(game, "pos=", 1), pz = status_num(game, "pos=", 2);
    { std::lock_guard lock(g_lock); save = g_lvl.save_path, blocks = g_lvl.blocks.size(); }
    bool scratch_save = fs::absolute(save).string().rfind(scratch, 0) == 0;
    check(30, entered && ready && blocks > 10 && scratch_save && game.spawns == gs, "'minecraft' (%s): the block world in edit mode, %zu blocks in the palette; its save %s is in the scratch library: %s",
          st.c_str(), blocks, save.c_str(), scratch_save ? "yes" : "no");
    auto line = [](const char* k) { std::lock_guard lock(g_lock); return world_field(k); };
    auto wait_last = [](const std::string& start) { return wait_for([&] { return world_field("last").rfind(start, 0) == 0; }, 8000); };
    int e0 = atoi(line("edits").c_str());
    {
      std::lock_guard lock(g_lock);
      post_event(game, "ed_camset", std::to_string(px) + " " + std::to_string(py + 10) + " " + std::to_string(pz) + " 0 -1.5"); // straight down over the player
      lvl_world("ed_tool", "place stone");
    }
    frames(30); // the chunks under the camera
    { std::lock_guard lock(g_lock); lvl_click(320, 180); }
    bool placed = wait_last("placed stone");
    std::string at = line("last");
    int e1 = atoi(line("edits").c_str());
    { std::lock_guard lock(g_lock); lvl_world("ed_tool", "remove"), lvl_click(320, 180); }
    bool removed = wait_last("removed");
    check(30, placed && removed && e1 >= e0 && atoi(line("unsaved").c_str()) == 2, "a click placed a stone (%s: %d -> %d edited cells), the remove tool took it away (%s)", at.c_str(), e0, e1, line("last").c_str());
    int x, y, z;
    sscanf(at.c_str(), "placed stone at %d,%d,%d", &x, &y, &z);
    {
      std::lock_guard lock(g_lock);
      char box[96];
      snprintf(box, sizeof box, "%d %d %d %d %d %d", x - 2, y, z - 2, x + 1, y + 2, z + 1);
      lvl_world("ed_box", box), lvl_world("ed_fill", "stone");
    }
    bool filled = wait_last("filled with stone");
    int e2 = atoi(line("edits").c_str());
    { std::lock_guard lock(g_lock); lvl_world("ed_undo"); }
    bool undone = wait_last("undone");
    { std::lock_guard lock(g_lock); lvl_world("ed_fill", "stone"); }
    wait_last("filled with stone");
    { std::lock_guard lock(g_lock); post_event(game, "ed_camset", std::to_string(x + 6.5f) + " " + std::to_string(y + 5.0f) + " " + std::to_string(z + 6.5f) + " 0.785 -0.5"); }
    frames(20);
    shot5c("world_editor");
    check(30, filled && undone && e2 >= e1 + 40, "a 4 x 3 x 4 box filled with stone (%d edited cells), undone, filled again; the yellow box and the stone in the picture", e2);
    std::string before = read_file(save), refused;
    { std::lock_guard lock(g_lock); refused = lvl_world_save(false); }
    frames(5);
    bool kept = read_file(save) == before;
    { std::lock_guard lock(g_lock); lvl_world_save(true); }
    bool saved = wait_last("saved");
    nlohmann::json file = read_json(save);
    int cells = 0;
    nlohmann::json edits = file.is_object() ? file.value("edits", nlohmann::json::object()) : nlohmann::json::object(); // kept: items() of a temporary would dangle
    for (auto& [k, flat] : edits.items()) cells += (int)flat.size() / 2;
    int e3 = atoi(line("edits").c_str());
    check(30, kept && refused.rfind("not saved", 0) == 0 && saved && cells == e3 && atoi(line("unsaved").c_str()) == 0,
          "without the confirm nothing is written (%s); with it the world is saved as the game saves it (%s, %s): %d edited cells in the file, %d in the world", refused.c_str(),
          saved ? "saved" : "not saved", line("last").c_str(), cells, e3);
    { std::lock_guard lock(g_lock); lvl_discard(); }
    bool reloaded = wait_last("reloaded") && wait_for([&] { return atoi(world_field("edits").c_str()) == cells && strstr(game.shm->h.status, " box="); }, 30000);
    int seed0 = atoi(line("seed").c_str());
    std::string bytes = read_file(save);
    { std::lock_guard lock(g_lock); lvl_regen(seed0 + 1); }
    bool regen = wait_for([&] { return atoi(world_field("seed").c_str()) == seed0 + 1 && atoi(world_field("unsaved").c_str()) >= 1; }, 30000);
    nlohmann::json lib_now = read_json(prompts);
    bool untouched = read_file(save) == bytes && lib_now.is_object() && lib_now["game"]["minecraft"]["sandbox"]["seed"] == (double)seed0;
    { std::lock_guard lock(g_lock); lvl_discard(); }
    bool back = wait_for([&] { return atoi(world_field("seed").c_str()) == seed0 && atoi(world_field("edits").c_str()) == cells && atoi(world_field("unsaved").c_str()) == 0; }, 30000);
    check(30, reloaded && regen && untouched && back, "the world made again from its save holds the %d saved cells: %s; seed %d -> %d makes a new world, the save and the record untouched: %s; thrown away, back to seed %d: %s",
          cells, reloaded ? "yes" : "no", seed0, seed0 + 1, untouched ? "yes" : "no", seed0, back ? "yes" : "no");
    { std::lock_guard lock(g_lock); lvl_world("ed_spawn"); }
    bool spawn = wait_last("spawn at");
    std::string home = line("home");
    { std::lock_guard lock(g_lock); lvl_discard(), lvl_leave(); }
    bool left = wait_for([] { return g_lvl.worker < 0 && game.shm->h.width == game_resolution.w && game.shm->h.height == game_resolution.h && strstr(game.shm->h.status, " ed=0,"); }, 5000) && advancing(game, 500);
    check(30, spawn && left && read_file(save) == bytes && game.spawns == gs, "the spawn point set at the cross (home %s), thrown away; Leave: back to play, the save as saved, no restart", home.c_str());
  }

  // 31. A crash while editing takes only the edited area down: the room crashes in edit mode and comes back into it with
  // the shell's unsaved edits; a second crash leaves the wrench over the edit view, the game plays on; a new build brings
  // the room back, still in edit mode.
  {
    int gs = game.spawns;
    bool entered;
    { std::lock_guard lock(g_lock); entered = lvl_enter(1); }
    bool ready = wait_for([] { return edit_on(room, 640); }, 8000);
    size_t n;
    { std::lock_guard lock(g_lock); n = g_lvl.rec["items"].size(); lvl_change([](nlohmann::json& r) { return ed_add(r, "res://assets/props/table_lamp/table_lamp.glb", {0, 0, 0}) >= 0; }); }
    wait_for([&] { return status_raw(room, " ed=", 1) == n + 1; }, 3000);
    wait_for([] { return GetTickCount64() - room.last_crash > 10500; }, 12000); // this check makes both crashes itself
    gap_reset();
    int s0 = room.spawns;
    { std::lock_guard lock(g_lock); send_command(room, CMD_DEBUG_CRASH); }
    bool again = wait_for([&] { return room.spawns == s0 + 1 && running(room) && status_raw(room, " ed=", 0) == 1 && status_raw(room, " ed=", 1) == n + 1; }, 15000);
    check(31, entered && ready && again && lvl_dirty() && g_gap[0].max < 500, "the room crashed in edit mode: restarted, back in edit mode showing the unsaved lamp (%.0f items); the game's longest stall %llu ms",
          status_num(room, " ed=", 1), g_gap[0].max);
    { std::lock_guard lock(g_lock); send_command(room, CMD_DEBUG_CRASH); }
    bool down = wait_for([] { return room.down; }, 8000);
    pause(800);
    shot5c("crash_in_edit_mode");
    check(31, down && g_lvl.worker == 1 && lvl_dirty() && advancing(game, 500) && game.spawns == gs && g_gap[0].max < 500,
          "a second crash: the room stays down (the wrench over the edit view), the shell keeps the edits, the game plays on (no restart, longest stall %llu ms)", g_gap[0].max);
    write_file(ore_path("room/main.cpp"), read_file(ore_path("room/main.cpp"))); // the same text, newer: the live rebuild makes a new build
    bool revived = wait_for([&] { return running(room) && status_raw(room, " ed=", 0) == 1 && status_raw(room, " ed=", 1) == n + 1; }, 300000);
    check(31, revived, "a new build brought the room back (build %d) into edit mode with the unsaved lamp", room.build);
    { std::lock_guard lock(g_lock); lvl_discard(), lvl_leave(); }
    wait_for([] { return g_lvl.worker < 0 && room.shm->h.width == 120; }, 3000);
  }
  { std::lock_guard lock(g_lock); g_editor = false; }
}

// ---------- editor polish: the drag handle's picture, streamer notes, the kept panel layout ----------
static int count_px(Worker& w, int want) { // pixels of the worker's frame near pure red / green / blue / magenta (0 / 1 / 2 / 3), under g_lock
  ShmHeader& h = w.shm->h;
  int n = 0;
  for (size_t i = 0; i < (size_t)h.width * h.height; i++) {
    const uint8_t* p = w.shm->pixels + i * 4;
    if (want == 3) { n += p[0] > 200 && p[2] > 200 && p[1] < 150; continue; } // the turn ring
    int c = p[want], o1 = p[(want + 1) % 3], o2 = p[(want + 2) % 3];
    n += c > 200 && o1 < 130 && o2 < (want == 2 ? 170 : 130); // the blue arrow is (64, 115, 255)
  }
  return n;
}

static void polish_checks() {
  wait_for([] { return running(game) && running(room); }, 30000);
  fs::create_directories(ore_path("judging/stage5c"));

  // 32. The drag handle in the room's edit view: a thing selected and looked at shows the x / y / z arrows (red, green,
  // blue) that are not there with nothing selected; a picture of it for the owner.
  {
    { std::lock_guard lock(g_lock); g_editor = true, g_editor_focus = "Level"; }
    wait_for([] { return g_editor && g_editor_window_id; }, 3000);
    bool entered;
    { std::lock_guard lock(g_lock); entered = lvl_enter(1); }
    bool ready = wait_for([] { return edit_on(room, 640) && g_lvl.cam[1] != 0; }, 8000);
    nlohmann::json rec;
    { std::lock_guard lock(g_lock); rec = g_lvl.rec; }
    int bed = find_obj(rec, "bed");
    { std::lock_guard lock(g_lock); lvl_select(bed), lvl_frame(); }
    bool shown = wait_for([&] { return status_raw(room, " ed=", 2) == bed; }, 3000);
    frames(10);
    int on[4], off[4];
    { std::lock_guard lock(g_lock); for (int c = 0; c < 4; c++) on[c] = count_px(room, c); }
    shot5c("gizmo");
    { std::lock_guard lock(g_lock); lvl_select(-1); }
    wait_for([] { return status_raw(room, " ed=", 2) == -1; }, 3000);
    frames(10);
    { std::lock_guard lock(g_lock); for (int c = 0; c < 4; c++) off[c] = count_px(room, c); }
    check(32, entered && ready && bed >= 0 && shown && on[2] > off[2] + 20 && on[3] > off[3] + 100, // red drowns in orange walls and the hovered arrow turns yellow: judge by blue + the ring
          "the room's '%s' selected and looked at: the drag handle's blue / ring pixels %d / %d, with nothing selected %d / %d; picture judging/stage5c/gizmo.png",
          bed >= 0 ? ed_objects(rec)[bed].label.c_str() : "?", on[2], on[3], off[2], off[3]);
    { std::lock_guard lock(g_lock); lvl_leave(); }
    wait_for([] { return g_lvl.worker < 0 && room.shm->h.width == 120; }, 3000);
  }

  // 33. F3 over the streamer on the webcam opens a streamer note: open/streamer_<time>.json with the streamer's prompt
  // (and the room's), its picture the webcam's frame.
  {
    { std::lock_guard lock(g_lock); g_editor = false; }
    wait_for([] { return g_window_px[0] == 1280 && g_window_px[1] == 720; }, 3000);
    frames(5);
    float sx, sy;
    bool on_him;
    { std::lock_guard lock(g_lock); sx = g_rect[1][0] + g_rect[1][2] / 2, sy = g_rect[1][1] + g_rect[1][3] * 0.6f, on_him = over_streamer(sx, sy); }
    push_pointer(sx, sy, false);
    frames(3);
    push_key(SDLK_F3, SDL_SCANCODE_F3);
    bool up = wait_for([] { return !g_note.path.empty() && g_note.j.value("area", "") == "streamer"; }, 3000);
    frames(4);
    push_text("the beard clips the collar");
    bool typed = wait_for([] { return g_note.text == "the beard clips the collar"; }, 3000);
    std::string path, streamer, room_prompt;
    unsigned w, h;
    { std::lock_guard lock(g_lock); path = g_note.path, streamer = room.shm->h.prompts[0].current, room_prompt = room.shm->h.prompts[1].current, w = room.shm->h.width, h = room.shm->h.height; }
    push_key(SDLK_RETURN, SDL_SCANCODE_RETURN);
    bool closed = wait_for([] { return g_note.path.empty(); }, 3000);
    nlohmann::json j = read_json(path);
    std::string png = fs::path(path).replace_extension(".png").string();
    int pw = 0, ph = 0, pc = 0;
    bool pic = stbi_info(png.c_str(), &pw, &ph, &pc) && pw == (int)w && ph == (int)h;
    bool fields = j.is_object() && j.value("area", "") == "streamer" && j.value("text", "") == "the beard clips the collar" && j.value("prompt", "?") == streamer &&
                  j.value("room_prompt", "?") == room_prompt && j.value("picture", "") == fs::path(png).filename().string() && j.value("time", "").size() == 19;
    bool named = fs::path(path).filename().string().rfind("streamer_", 0) == 0 && fs::path(path).parent_path().filename() == "open";
    check(33, on_him && up && typed && closed && fields && pic && named,
          "F3 over the streamer (%.0f, %.0f) opens a streamer note %s: prompt '%s', room_prompt '%s', fields on disk: %s; its picture is the webcam's frame %d x %d (room worker %u x %u)",
          sx, sy, fs::path(path).filename().string().c_str(), j.is_object() ? j.value("prompt", "").c_str() : "", j.is_object() ? j.value("room_prompt", "").c_str() : "",
          fields ? "yes" : "no", pw, ph, w, h);
    std::error_code ec;
    fs::copy_file(path, ore_path("judging/stage5c/sample_streamer_note.json"), fs::copy_options::overwrite_existing, ec);
    fs::copy_file(png, ore_path("judging/stage5c/sample_streamer_note.png"), fs::copy_options::overwrite_existing, ec);
  }

  // 34. The panel layout is the owner's: Files moved into Bug notes' place stays there after the editor is closed and
  // opened again, and is in the layout file (the next run reads it); Reset layout puts the default back.
  {
    auto dock_of = [](const char* name) { ImGuiWindow* w = ImGui::FindWindowByName(name); return w ? w->DockId : 0u; };
    auto open_editor = [](bool on) {
      { std::lock_guard lock(g_lock); g_editor = on; }
      bool ok = wait_for([on] { return on ? g_editor && g_editor_window_id && g_window_px[0] == 1280 && g_window_px[1] == 720 : g_window_px[0] == 1280 && g_window_px[1] == 720; }, 3000);
      frames(6);
      return ok;
    };
    bool opened = open_editor(true);
    ImGuiID files0 = 0, notes = 0, moved = 0;
    in_frame([&] {
      files0 = dock_of("Files"), notes = dock_of("Bug notes");
      if (notes) ImGui::DockBuilderDockWindow("Files", notes); // as if dragged onto Bug notes' tab bar
    });
    frames(6);
    in_frame([&] { moved = dock_of("Files"); });
    bool closed = open_editor(false), again = open_editor(true);
    ImGuiID kept = 0, notes_after = 0;
    std::string ini;
    in_frame([&] {
      kept = dock_of("Files"), notes_after = dock_of("Bug notes");
      ini = ImGui::GetIO().IniFilename ? ImGui::GetIO().IniFilename : "";
      if (!ini.empty()) ImGui::SaveIniSettingsToDisk(ini.c_str()); // as ImGui does itself 5 s after a change and on closing
    });
    shot5c("layout_kept");
    std::string text = read_file(ini);
    auto ini_dock = [&](const char* name) { // "0x........" after DockId= in the window's section of the layout file
      size_t at = text.find(std::string("[Window][") + name + "]");
      size_t d = at == std::string::npos ? at : text.find("DockId=", at);
      return d == std::string::npos ? std::string() : text.substr(d + 7, 10);
    };
    bool in_file = !ini_dock("Files").empty() && ini_dock("Files") == ini_dock("Bug notes");
    std::error_code ec;
    bool scratch = fs::equivalent(fs::path(ini).parent_path(), fs::path(Lib::path_of(Lib::ROOT)), ec);
    check(34, opened && notes && files0 && files0 != notes && moved == notes && closed && again && kept == notes && notes_after == notes && in_file && scratch,
          "Files moved beside Bug notes (dock 0x%08X -> 0x%08X); closed and opened again it is still there (0x%08X); the layout file %s (the scratch library's: %s) holds it: %s",
          files0, notes, kept, ini.c_str(), scratch ? "yes" : "no", in_file ? "yes" : "no");
    { std::lock_guard lock(g_lock); g_layout_reset = true; }
    frames(6);
    ImGuiID reset = 0, notes_reset = 0;
    in_frame([&] { reset = dock_of("Files"), notes_reset = dock_of("Bug notes"); });
    check(34, reset && notes_reset && reset != notes_reset, "Reset layout: Files back in a place of its own (0x%08X, Bug notes 0x%08X)", reset, notes_reset);
    open_editor(false);
  }
}

static void reload_check() {
  const char* prompt = "endless walking simulator through meadows, forests and ruins";
  const auto playable = [] {
    const char* status = game.shm->h.status;
    return running(game) && strstr(status, "state=play") && strstr(status, "ai=0") &&
           strstr(status, "pause=0") && !game.shm->h.free;
  };
  if (!wait_for([] { return running(game) && running(room); }, 20000)) {
    check(35, false, "reload: workers did not start");
    return;
  }
  {
    std::lock_guard lock(g_lock);
    g_test_focus = 1;
    submit_prompt("game", prompt);
  }
  if (!wait_for([&] { return !strcmp(game.shm->h.prompts[0].current, prompt) &&
                             strstr(game.shm->h.status, "state=title"); }, 30000)) {
    check(35, false, "reload: walking game did not reach the title");
    return;
  }
  {
    std::lock_guard lock(g_lock);
    if (strstr(game.shm->h.status, "ai=1")) inject_key((1 << 22) + 0x85); // Numpad +: human control
  }
  settle();
  { std::lock_guard lock(g_lock); inject_key((1 << 22) + 5); } // Enter: start
  if (!wait_for(playable, 5000)) {
    check(35, false, "reload: game did not enter unpaused human play");
    return;
  }
  int game_spawns, room_spawns;
  uint64_t shell_frames, room_frame;
  {
    std::lock_guard lock(g_lock);
    game_spawns = game.spawns;
    room_spawns = room.spawns;
    shell_frames = g_shell_frames;
    room_frame = room.shm->h.frame;
    g_test_keys[SDL_SCANCODE_W] = 1;
  }
  const float walked = status_num(game, "walked=");
  bool moved = wait_for([&] { return status_raw(game, "walked=") > walked + 0.5f; }, 3000);
  const bool hot = game.exe.find("ore_game_live") != std::string::npos;
  const ULONGLONG edited = GetTickCount64();
  owner_write(with_colour("0.25f, 0.55f, 0.85f"));
  ULONGLONG swap = 0;
  bool kept_playing = false, held = false;
  uint64_t first_frame = 0;
  bool changed = wait_for([&] {
    if (game.swap_tick) swap = game.swap_tick;
    if (game.building && playable()) kept_playing = true;
    held |= !game.held.empty();
    if (game.spawns != game_spawns && game.shm->h.frame && !first_frame) first_frame = GetTickCount64();
    return game.build_failed || (playable() && strstr(game.shm->h.status, "colour=0.25,0.55,0.85"));
  }, 240000);
  ULONGLONG ready = GetTickCount64();
  const float restored_walked = status_num(game, "walked=");
  bool resumed = wait_for([&] { return playable() && status_raw(game, "walked=") > restored_walked + 0.5f; }, 3000);
  bool continuous;
  {
    std::lock_guard lock(g_lock);
    g_test_keys[SDL_SCANCODE_W] = 0;
    changed = changed && !game.build_failed && game.spawns == game_spawns + (hot ? 0 : 1);
    continuous = room.spawns == room_spawns && room.shm->h.frame > room_frame && g_shell_frames > shell_frames;
  }
  const ULONGLONG interruption = swap && ready >= swap ? ready - swap : 0;
  check(35, moved && changed && kept_playing && !held && continuous && restored_walked > walked + 0.5f && resumed && (hot || interruption > 0),
        "reload: edit to playable %llu ms, swap to first sampled frame %llu ms, swap to playable %llu ms; old game played during compile %d, held %d, shell and room continued %d, walking %.1f -> %.1f, resumed %d",
        ready - edited, swap && first_frame >= swap ? first_frame - swap : 0, interruption,
        kept_playing, held, continuous, walked, restored_walked, resumed);
  if (changed) {
    owner_write(g_original);
    bool reverted = wait_for([&] { return playable() && strstr(game.shm->h.status, "colour=0.90,0.45,0.15"); }, 240000);
    check(35, reverted, "reload: restored original source and worker while playing");
  }
}

static void meme_checks() {
  wait_for([] { return running(game) && running(room); }, 30000);
  frames(10);
  const auto reacts = [](const char* pose) {
    const std::string want = std::string("react=") + pose + " ";
    return wait_for([&] { return strstr(room.shm->h.status, want.c_str()) != nullptr; }, 3000);
  };
  int played = 0;
  for (int i = 0; i < meme_count(); i++) {
    { std::lock_guard lock(g_lock); meme_play(i); }
    played += reacts(meme_pose(i));
  }
  check(37, played == meme_count(), "the pose page: %d of %d poses make the streamer react", played, meme_count());
  { std::lock_guard lock(g_lock); g_meme_dir = "res://library/memes/no_such_folder/"; }
  frames(30);
  { std::lock_guard lock(g_lock); meme_play(0); }
  const bool still = running(room) && reacts(meme_pose(0));
  { std::lock_guard lock(g_lock); g_meme_dir = "res://library/memes/single/"; }
  frames(30);
  check(38, still, "the pose page with its pictures missing still plays '%s'", meme_pose(0));
}

void selftest_start(bool editor_only, bool reload_only) {
  // A run that was killed left its edit in the source: the copy it kept is put back first. Then this run keeps one.
  if (fs::exists(kBackup)) write_file(kSource, read_file(kBackup)), printf("selftest: game/main.cpp restored from %s (a killed run's edit)\n", kBackup.c_str());
  g_original = read_file(kSource);
  write_file(kBackup, g_original);
  std::thread([editor_only, reload_only] {
    g_reports_at_start = open_reports();
    try {
      if (reload_only) reload_check();
      else {
        if (!editor_only) run();
        editor_checks();
        prompt_checks();
        level_checks();
        polish_checks();
        meme_checks();
      }
    } catch (const std::exception& e) {
      check(0, false, "exception: %s", e.what());
    }
    // Clean up whatever happened: original source back, test crash reports out of open/.
    if (!g_original.empty() && read_file(kSource) != g_original) write_file(kSource, g_original);
    if (read_file(kSource) == g_original) fs::remove(kBackup);
    fs::create_directories(ore_path("crashes/selftest"));
    for (auto& p : open_reports())
      if (!g_reports_at_start.count(p)) {
        std::error_code ec;
        fs::rename(p, ore_path("crashes/selftest/") + fs::path(p).filename().string(), ec);
      }
    printf("RESULT %s\n", g_failed ? "FAIL" : "PASS");
    fflush(stdout);
    g_selftest_result = g_failed ? 1 : 0;
  }).detach();
}

// OreEngine.exe --shot <folder>: once both workers have drawn for a few seconds, each worker's own picture at its
// native size (from shared memory), the whole window, and the workers' status lines and frame rates.
// The optional "studio" and "usage" arguments also capture those panels.
void shot_start(const std::string& dir, bool studio, bool usage, bool portal_ui, bool customise, bool webcam_refresh,
                bool menus, bool tips, bool stream_modes) {
  std::thread([dir, studio, usage, portal_ui, customise, webcam_refresh, menus, tips, stream_modes] {
    bool ok = wait_for([] { return running(game) && running(room); }, 30000);
    if (portal_ui && ok) {
      { std::lock_guard lock(g_lock); submit_prompt("game", "portal 2"); }
      ok = wait_for([] { return game.shm->h.width == 828 && game.shm->h.height == 573; }, 30000);
      { std::lock_guard lock(g_lock); inject_key((1 << 22) + 0x83); }
      ok &= wait_for([] { return room.shm->h.screen.game_only && game.shm->h.width == 1920 &&
                                 game.shm->h.height == 1080; }, 10000);
    }
    pause(5000);
    const char* court_scene = getenv("ORE_COURT_FAKE");
    if (court_scene && (!strcmp(court_scene, "carry") || !strcmp(court_scene, "deny")))
      ok &= wait_for([] { return g_court_moment.load(); }, 60000), pause(300);
    fs::create_directories(dir);
    std::string text;
    {
      std::lock_guard lock(g_lock);
      for (Worker* w : {&game, &room}) {
        ShmHeader& h = w->shm->h;
        std::vector<uint8_t> px(w->shm->pixels, w->shm->pixels + h.width * h.height * 4);
        for (size_t i = 3; i < px.size(); i += 4) px[i] = 255; // see-through panes leave alpha below 1
        stbi_flip_vertically_on_write(1);
        stbi_write_png((dir + "/" + w->name + ".png").c_str(), h.width, h.height, 4, px.data(), h.width * 4);
        char line[400];
        snprintf(line, sizeof line, "%s: %s, %ux%u, %.1f fps, status: %s\n", w->name, worker_state_text(*w), h.width, h.height, w->fps, h.status);
        text += line;
      }
    }
    shot_to(dir + "/screen.png");
    if (getenv("ORE_THEME_SWITCH") && ok) { // Studio's Theme list, live, both ways (writes only this run's scratch tune.json)
      for (const char* id : {"scribble", "jelly"}) {
        { std::lock_guard lock(g_lock); set_theme(id); }
        frames(5);
        shot_to(dir + "/switched_" + id + ".png");
        std::lock_guard lock(g_lock);
        text += std::string("theme switch to ") + id + ": now " + g_theme + "\n";
        ok &= g_theme == id;
      }
    }
    const auto click_shell = [](float x, float y) {
      float scale;
      {
        std::lock_guard lock(g_lock);
        scale = g_window_px[0] / 1280.f;
      }
      push_pointer(x * scale, y * scale, true);
      frames(5);
    };
    if (getenv("ORE_TEST_GENERATION_SWITCH") && ok) {
      auto enabled = [] { std::lock_guard lock(g_lock); return g_auto_generation; };
      if (!enabled()) click_shell(1238, 615);
      const char* args[] = {"pythonw.exe", "-c",
        "import subprocess,sys,time; subprocess.Popen([sys.executable,'-c','import time;time.sleep(60)']);time.sleep(60)", nullptr};
      HANDLE proc;
      { std::lock_guard lock(g_lock); proc = start_agent(args); }
      pause(400);
      click_shell(1238, 615);
      int code = 0;
      ok &= !enabled() && proc && WaitForSingleObject(proc, 1500) == WAIT_OBJECT_0 &&
            agent_finished(proc, code) && code == agent_stopped_code;
      if (proc) CloseHandle(proc);
      shot_to(dir + "/generation-off.png");
      ok &= advancing(game, 500) && advancing(room, 500);
      click_shell(1238, 615);
      ok &= enabled();
      shot_to(dir + "/generation-on.png");
      text += ok ? "Auto Generation click cancelled active work; both renderers advanced; switched on again.\n"
                 : "Auto Generation switch test failed.\n";
    }
    if (getenv("ORE_TEST_WEBCAM_QUEUE") && ok) {
      click_shell(1104, 31);
      shot_to(dir + "/webcam-queue.png");
      push_key(SDLK_ESCAPE, SDL_SCANCODE_ESCAPE);
      frames(4);
    }
    if (tips && ok) {
      click_shell(1216, 31);
      shot_to(dir + "/tips.png");
      ok &= fs::is_regular_file(dir + "/tips.png");
    }
    if (menus && ok) {
      click_shell(786, 674);
      shot_to(dir + "/saved-prompts.png");
      push_key(SDLK_ESCAPE, SDL_SCANCODE_ESCAPE);
      frames(4);
      click_shell(400, 620);
      shot_to(dir + "/usage.png");
      push_key(SDLK_ESCAPE, SDL_SCANCODE_ESCAPE);
      frames(4);
      {
        std::lock_guard lock(g_lock);
        quick_note(350, 200);
        note_set_text("A door stays closed after reaching its switch.");
      }
      frames(5);
      shot_to(dir + "/quick-note.png");
      push_key(SDLK_RETURN, SDL_SCANCODE_RETURN);
      ok &= wait_for([] { return g_note.path.empty(); }, 5000);
    }
    if (stream_modes && ok) { // the play screen in each stream mode, then Studio's selector; a game prompt waits outside Game engine
      std::string game_prompt;
      {
        std::lock_guard lock(g_lock);
        game_prompt = game.shm->h.prompts[0].current;
        set_stream_mode(StreamMode::GamePlaying);
        submit_prompt("game", game_prompt);
      }
      pause(1500);
      bool held;
      {
        std::lock_guard lock(g_lock);
        held = g_pending.count("game") == 1 && running(game);
      }
      shot_to(dir + "/game_playing.png");
      { std::lock_guard lock(g_lock); set_stream_mode(StreamMode::HudEngine); }
      const bool stopped = wait_for([] { return !game.proc; }, 10000);
      pause(3000); // no respawn while in Hud engine
      bool stayed;
      {
        std::lock_guard lock(g_lock);
        stayed = !game.proc && g_pending.count("game") == 1 && running(room);
      }
      shot_to(dir + "/hud_engine.png");
      { std::lock_guard lock(g_lock); set_stream_mode(StreamMode::JustChilling); }
      auto clip_seen = [](const char* clip) {
        return wait_for([&] { return !game.proc && strstr(room.shm->h.status, clip); }, 4000);
      };
      bool paced = clip_seen("clip=walk ");
      pause(500);
      shot_to(dir + "/just_chilling.png");
      { std::lock_guard lock(g_lock); inject_key('P'); inject_key('-'); }
      bool idle = clip_seen("clip=idle ");
      pause(400);
      shot_to(dir + "/chilling_clean.png");
      { std::lock_guard lock(g_lock); inject_key(' '); }
      bool wave = clip_seen("clip=wave ");
      { std::lock_guard lock(g_lock); inject_key('C'); }
      bool cheer = clip_seen("clip=cheer ");
      { std::lock_guard lock(g_lock); inject_key('P'); }
      bool resumed = clip_seen("clip=walk ");
      pause(550);
      shot_to(dir + "/chilling_walk.png");
      { std::lock_guard lock(g_lock); inject_key('-'); }
      { std::lock_guard lock(g_lock); inject_key('X'); g_test_focus = 1; }
      bool stopped_clip = clip_seen("clip=idle ");
      auto position = [] {
        std::lock_guard lock(g_lock);
        float x = 0, z = 0;
        if (auto p = strstr(room.shm->h.status, " x=")) sscanf(p, " x=%f z=%f", &x, &z);
        return std::pair{x,z};
      };
      auto hold = [](int key, int ms) {
        { std::lock_guard lock(g_lock); g_test_keys[key] = 1; }
        pause(ms);
        { std::lock_guard lock(g_lock); g_test_keys[key] = 0; }
        frames(5);
      };
      // Pacing may have stopped at either wall. Walk towards the lane centre
      // before testing individual directions and typing suppression.
      const float offset = position().first;
      if (fabsf(offset) > .03f) hold(offset < 0 ? SDL_SCANCODE_D : SDL_SCANCODE_A, int(fabsf(offset) * 870));
      const auto before = position();
      { std::lock_guard lock(g_lock); g_test_typing = true; }
      frames(4);
      hold(SDL_SCANCODE_A, 180);
      bool typing_safe = position() == before;
      { std::lock_guard lock(g_lock); g_test_typing = false; }
      frames(4);
      hold(SDL_SCANCODE_A, 230);
      const auto a = position();
      hold(SDL_SCANCODE_D, 170);
      const auto d = position();
      hold(SDL_SCANCODE_S, 190);
      const auto s = position();
      hold(SDL_SCANCODE_W, 160);
      const auto w = position();
      bool moved = a.first < before.first && d.first > a.first && s.second > d.second && w.second < s.second;
      { std::lock_guard lock(g_lock); inject_key('L'); }
      frames(12);
      shot_to(dir + "/animations.png");
      push_text("neck stretch");
      frames(8);
      shot_to(dir + "/animations_search.png");
      push_key(SDLK_RETURN, SDL_SCANCODE_RETURN);
      bool picked = clip_seen("clip=neck_stretching ");
      pause(650);
      shot_to(dir + "/chilling_manual.png");
      { // Exercise the live RGB payload separately from the simulated chat.
        std::lock_guard lock(g_lock);
        post_event(room, "viewer_rgb", "80deffSky\thello");
        post_event(room, "viewer_rgb", "80deffSky\tnice room");
        post_event(room, "viewer_rgb", "ffa080Sky\tchanged my colour");
      }
      bool chat_rgb = wait_for([] {
        const auto& sc = room.shm->h.screen;
        int blue = 0, orange = 0;
        for (unsigned i = 0; i < std::min<unsigned>(sc.chat_rows, std::size(sc.chat)); ++i) {
          const auto& line = sc.chat[i];
          if (strcmp(line.who, "Sky")) continue;
          blue += !strcmp(line.colour, "80deff");
          orange += !strcmp(line.colour, "ffa080");
        }
        return blue == 2 && orange == 1;
      }, 2000);
      ok &= chat_rgb;
      text += chat_rgb ? "Live chat colours passed\n" : "Live chat colours failed\n";
      shot_to(dir + "/chat_colours.png");
      hold(SDL_SCANCODE_A, 160);
      bool interrupted = clip_seen("clip=idle ");
      bool natural = wait_for([] { return strstr(room.shm->h.status, "random=1") != nullptr; }, 8500);
      { std::lock_guard lock(g_lock); inject_key('P'); g_test_focus = -1; }
      bool auto_again = clip_seen("clip=walk ");
      char control_report[300];
      snprintf(control_report, sizeof control_report, "stop %d typing %d WASD %d (x %.2f %.2f %.2f z %.2f %.2f %.2f) search %d interrupt %d random %d pace %d\n",
               stopped_clip, typing_safe, moved, before.first, a.first, d.first, d.second, s.second, w.second, picked, interrupted, natural, auto_again);
      text += control_report;
      ok &= paced && idle && wave && cheer && resumed && stopped_clip && typing_safe && moved && picked && interrupted && natural && auto_again;
      text += ok ? "Just Chilling pacing, idle, wave, cheer and resume passed\n" : "Just Chilling failed\n";
      { std::lock_guard lock(g_lock); g_editor = true; }
      bool studio_open = wait_for([] { return g_editor_window_id.load() != 0; }, 5000);
      frames(5);
      shot_to(dir + "/studio_topbar.png");
      { std::lock_guard lock(g_lock); g_editor = false; set_stream_mode(StreamMode::GameEngine); }
      const bool back = wait_for([] { return running(game) && g_pending.count("game") == 0; }, 30000);
      pause(1500);
      shot_to(dir + "/game_engine.png");
      char line[200];
      snprintf(line, sizeof line, "stream modes: prompt held in Game playing %d, worker stopped in Hud %d, stayed stopped %d, studio %d, back with prompt sent %d\n",
               held, stopped, stayed, studio_open, back);
      text += line;
      ok &= held && stopped && stayed && studio_open && back;
    }
    if (webcam_refresh && ok) {
      for (float y : {667.f, 697.f}) {
        push_pointer(y < 680 ? 1210.f : 1250.f, y, true);
        frames(8);
      }
      ok &= wait_for([] { return webcam_refresh_finished(); }, 3600000);
      // ORE_JUDGE_EXPECT: the canned judge (ORE_JUDGE_FAKE) is meant to deny or fail; both boxes end on that status, the
      // previous preset stays, and the request carries the judge's word. ORE_JUDGE_RUNS counts the helper's tries.
      if (const char* expect = getenv("ORE_JUDGE_EXPECT")) {
        std::string requests;
        { std::lock_guard lock(g_lock); requests = webcam_requests(); }
        for (const char* area : {"streamer", "room"}) {
          const std::string status = webcam_refresh_status(area);
          text += std::string("judge ") + area + ": " + status + "\n";
          ok &= status.rfind(expect, 0) == 0;
        }
        text += "requests: " + requests + "\n";
        ok &= requests.find("\"judged\"") != std::string::npos;
      } else ok &= webcam_refresh_succeeded();
      pause(1700);
    }
    if ((customise || webcam_refresh || menus) && ok) {
      click_shell(1250, 667);
      ok &= wait_for([] { return streamer_customiser_active(); }, 5000);
      pause(1500);
      shot_to(dir + "/customise.png");
      frames(1);
      shot_to(dir + "/customise-next.png");
    }
    if (portal_ui && ok) {
      // A click in the pillarbox must leave the title open.
      push_pointer(150, 465, false);
      frames(4);
      { std::lock_guard lock(g_lock); g_test_buttons = 1; }
      frames(5);
      { std::lock_guard lock(g_lock); g_test_buttons = 0; }
      frames(4);
      ok = strstr(game.shm->h.status, "state=title") != nullptr;
      // The first route occupies the same native rectangle as in the embedded view.
      push_pointer(480, 465, false);
      frames(4);
      { std::lock_guard lock(g_lock); g_test_buttons = 1; }
      frames(5);
      { std::lock_guard lock(g_lock); g_test_buttons = 0; }
      ok &= wait_for([] { return strstr(game.shm->h.status, "state=play") != nullptr; }, 15000);
      if (ok) {
        pause(2000);
        shot_to(dir + "/bedroom.png");
        std::lock_guard lock(g_lock);
        text += "Bedroom at 1080p: " + std::to_string(game.fps) + " fps.\n";
        ok = game.shm->h.width == 1920 && strstr(game.shm->h.status, "paused=0");
      }
    }
    if (usage) {
      push_pointer(400, 620, true);
      frames(5);
      shot_to(dir + "/usage.png");
      ok &= fs::is_regular_file(dir + "/usage.png");
    }
    const bool builderShot=studio && GetEnvironmentVariableA("ORE_BUILDER_SHOT",nullptr,0);
    if (studio && !builderShot) {
      for (const char* area : {"room", "streamer"}) {
        const bool painting = !strcmp(area, "streamer");
        { std::lock_guard lock(g_lock); box_enter(area, painting ? "old captain with a red coat" : "a small wooden room"); }
        bool active = wait_for([&] { return room.shm->h.prompts[painting ? 0 : 1].progress >= 0; }, 10000);
        if (active) shot_to(dir + (painting ? "/painting.png" : "/building.png"));
        ok &= active;
      }
    }
    if (studio || menus) {
      {
        std::lock_guard lock(g_lock);
        if (studio && !builderShot) {
          note_start("game");
          note_set_text("A door stays closed after reaching its switch.");
        }
        g_editor = true;
      }
      bool opened = wait_for([] { return g_editor_window_id.load() != 0; }, 5000);
      if (opened) {
        in_frame([] {}); // let the first frame build the default dock layout
        opened = in_frame([] { g_editor_focus = "Prompts"; });
        frames(3);
        shot_to(dir + "/studio.png");
        if (builderShot) {
          extern bool builder_check(std::string&,const std::string&);
          extern bool builder_shot_state(int);
          std::string reason;
          std::atomic<bool> checked=false,finished=false;
          opened &= in_frame([&] { checked=builder_check(reason,dir); g_editor_focus="Game Builder"; finished=true; });
          if(!wait_for([&] {return finished.load();},10000)) ok=false;
          text += checked ? "Builder checks passed\n" : "Builder failure: "+reason+"\n";
          ok &= checked;
          int step=0;
          for(const char* name:{"builder","edited","regenerated","floors","infinite","puzzle","levels","open","reopened"}) {
            bool changed=false;
            {std::lock_guard lock(g_lock); changed=builder_shot_state(step++);}
            const bool ready=changed && wait_for([] {return builder_shot_state(-1);},15000);
            text+=std::string(name)+(ready?" acknowledged\n":" failed\n");
            ok &= ready;
            frames(6);
            shot_to(dir+"/"+name+".png");
            if(!ready) break;
          }
          opened &= in_frame([] { g_editor_focus="Code"; });
        }
        bool source_opened = false;
        {
          std::lock_guard lock(g_lock);
          source_opened = code_open(ore_path("core/level_edit.h"));
        }
        if (source_opened && in_frame([] { g_editor_focus = "Code"; })) {
          frames(3);
          shot_to(dir + "/studio-code.png");
        } else opened = false;
        if (menus && opened) {
          opened = in_frame([] { g_editor_focus = "Simulator"; });
          frames(3);
          shot_to(dir + "/studio-simulator.png");
          opened &= in_frame([] { g_editor_focus = "Level"; });
          frames(3);
          shot_to(dir + "/studio-level.png");
        }
      }
      ok &= opened && fs::is_regular_file(dir + "/studio.png") && fs::is_regular_file(dir + "/studio-code.png");
        if(builderShot && ok) {
          extern bool builder_shot_state(int);
          {std::lock_guard lock(g_lock); builder_shot_state(9); g_editor=false;}
          const bool loaded=wait_for([] {return strstr(game.shm->h.status,"level=Studio preview ")!=nullptr;},20000);
          text+=loaded?"Builder game loaded in play\n":"Builder play failed\n";
          ok &= loaded;
          if(loaded) {frames(15);shot_to(dir+"/play.png");}
        }
    }
    write_file(dir + "/status.txt", text);
    printf("%sSHOT %s\n", text.c_str(), ok ? "DONE" : "FAILED: capture incomplete");
    fflush(stdout);
    g_selftest_result = ok ? 0 : 1;
  }).detach();
}
