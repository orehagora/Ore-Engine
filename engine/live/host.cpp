#define CR_HOST CR_DISABLE
#include "cr.h"
#include "shared.h"
#include "worker_run.h"
#include <SDL3/SDL.h>
#include <windows.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>

static cr_plugin g_cr;
static WorkerRun g_run;
static std::string g_path, g_log;

static void say(const char* fmt, ...) {
  FILE* f = fopen(g_log.c_str(), "a");
  if (!f) return;
  time_t t = time(nullptr);
  tm l;
  localtime_s(&l, &t);
  fprintf(f, "%02d:%02d:%02d ", l.tm_hour, l.tm_min, l.tm_sec);
  va_list a;
  va_start(a, fmt);
  vfprintf(f, fmt, a);
  va_end(a);
  fputc('\n', f);
  fclose(f);
}

static ShmBlock* shm() { return (ShmBlock*)g_run.shm; }

static bool guest_written() {
  static ULONGLONG at;
  if (GetTickCount64() - at < 500) return false;
  at = GetTickCount64();
  HANDLE f = CreateFileA(g_path.c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, 0, nullptr);
  if (f == INVALID_HANDLE_VALUE) return false;
  FILETIME w, now;
  const bool got = GetFileTime(f, nullptr, nullptr, &w);
  CloseHandle(f);
  GetSystemTimeAsFileTime(&now);
  const auto ticks = [](FILETIME t) { return (uint64_t(t.dwHighDateTime) << 32) | t.dwLowDateTime; };
  return got && ticks(now) - ticks(w) > 10'000'000;
}

static int abandon_call(void (*f)(WorkerRun*)) {
  __try {
    f(&g_run);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return 0;
  }
  return 1;
}

static void abandon() {
  auto p = (cr_internal*)g_cr.p;
  if (!p || !p->handle) return;
  auto f = (void (*)(WorkerRun*))GetProcAddress((HMODULE)p->handle, "ore_guest_abandon");
  if (!f) return say("hot reload: the failed version has no ore_guest_abandon: its threads may still run");
  if (!abandon_call(f)) say("hot reload: stopping the failed version crashed too: its threads may still run");
}

int main(int argc, char** argv) {
  SDL_GetVersion();
  LoadLibraryA("opengl32.dll");
  char exe[MAX_PATH];
  GetModuleFileNameA(nullptr, exe, MAX_PATH);
  g_path = exe;
  g_path = g_path.substr(0, g_path.find_last_of("\\/") + 1) + "ore_game_guest.dll";
  std::vector<char*> args(argv, argv + argc);
  for (char* a : args) g_run.standalone |= !strcmp(a, "--shm");
  g_run.standalone = !g_run.standalone;
  static std::string flag = "--shm", name = "ore_live_" + std::to_string(GetCurrentProcessId());
  if (g_run.standalone) {
    HANDLE map = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(ShmBlock), name.c_str());
    auto* b = map ? (ShmBlock*)MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(ShmBlock)) : nullptr;
    if (!b) return fprintf(stderr, "cannot make shared memory\n"), 2;
    b->h.magic = kShmMagic, b->h.version = kShmVersion;
    args.push_back(flag.data()), args.push_back(name.data());
  }
  g_log = std::string(ORE_ROOT "/run/") + (g_run.standalone ? "game_live" : "game") + "_log.txt";
  args.push_back(nullptr);
  g_run.argc = int(args.size()) - 1, g_run.argv = args.data();
  if (!cr_plugin_open(g_cr, g_path.c_str())) return fprintf(stderr, "no guest at %s\n", g_path.c_str()), 2;
  g_cr.userdata = &g_run;
  unsigned seen = 0;
  int failure = 0;
  bool flagged = false;
  ULONGLONG said = 0;
  for (;;) {
    if (flagged && g_run.standalone && shm()) shm()->h.building = 0;
    flagged = false;
    const int r = cr_plugin_update(g_cr, !g_run.window || (!g_run.busy && guest_written()));
    if (!g_run.window) {
      say("hot reload: the first guest version did not start (cr failure %d, exit %d)", (int)g_cr.failure, g_run.exit);
      return g_run.exit ? g_run.exit : 2;
    }
    if (r == 1) return g_run.exit;
    if (g_cr.failure != failure) {
      failure = g_cr.failure;
      if (failure) {
        say("hot reload: the new version failed (cr failure %d), staying up on version %u in pid %lu", failure, g_cr.version, GetCurrentProcessId());
        if (failure != CR_BAD_IMAGE) abandon();
        flagged = true;
      }
    }
    if (g_cr.version != seen && !g_cr.failure) flagged |= seen != 0, seen = g_cr.version;
    if (flagged && shm()) shm()->h.building = 1;
    if (g_run.standalone && shm() && GetTickCount64() - said >= 3000) {
      said = GetTickCount64();
      say("hot reload status: frame=%llu %s", (unsigned long long)shm()->h.frame, shm()->h.status);
      if (DeleteFileA(ORE_ROOT "/run/hot_reload_stop")) say("hot reload: stop file seen, exiting"), TerminateProcess(GetCurrentProcess(), 0);
    }
  }
}
