#include "log.h"
#include <windows.h>
#include <intrin.h>
#include <cstdarg>
#include <cstdio>
#include <ctime>
#include <condition_variable>
#include <mutex>
#include <thread>

static char g_ring[200][256];
static int g_next, g_count;
static FILE* g_file;
static bool g_stdout = true;
static std::mutex g_mutex;
// The lines go out (stdout, the file) on a thread of their own, so a frame never waits on the disk (measured: a log
// flush during a live rebuild's link held a frame 28 ms). The ring, which crash reports read, is written at once.
static std::string g_out; // lines not written out yet (under g_mutex)
static std::condition_variable g_wake;
static bool g_log_stop;
static HANDLE g_log_thread;
static void drain() {
  std::string s;
  { std::lock_guard lock(g_mutex); s.swap(g_out); }
  if (s.empty()) return;
  if (g_stdout) fputs(s.c_str(), stdout), fflush(stdout);
  if (g_file) fputs(s.c_str(), g_file), fflush(g_file);
}
static struct AtExit { ~AtExit() { drain(); } } g_at_exit; // what is still waiting when the program ends

std::string ore_path(const std::string& rel) { return std::string(ORE_ROOT) + "/" + rel; }
std::string data_root() { // read once: the shell's --data sets ORE_DATA before the first call, a worker inherits it
  static const std::string root = [] { const char* d = getenv("ORE_DATA"); return d && *d ? std::string(d) : std::string(ORE_ROOT) + "/.."; }();
  return root;
}
std::string res_path(const std::string& res) { return res.rfind("res://", 0) == 0 ? data_root() + "/" + res.substr(6) : res; }

void log_init(const char* section, bool to_stdout) {
  g_stdout = to_stdout;
  g_file = fopen(ore_path(std::string("run/") + section + "_log.txt").c_str(), "a");
  g_log_stop = false;
  std::thread t([] {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
    for (;;) {
      {
        std::unique_lock lock(g_mutex);
        g_wake.wait(lock, [] { return !g_out.empty() || g_log_stop; });
        if (g_out.empty()) break;
      }
      drain();
    }
  });
  DuplicateHandle(GetCurrentProcess(), t.native_handle(), GetCurrentProcess(), &g_log_thread, SYNCHRONIZE, FALSE, 0);
  t.detach();
}

void log_stop() {
  { std::lock_guard lock(g_mutex); g_log_stop = true; }
  g_wake.notify_all();
  if (g_log_thread) WaitForSingleObject(g_log_thread, INFINITE), CloseHandle(g_log_thread), g_log_thread = nullptr;
  if (g_file) fclose(g_file), g_file = nullptr;
}

void log_line(const char* fmt, ...) {
  char msg[220];
  va_list a;
  va_start(a, fmt);
  vsnprintf(msg, sizeof msg, fmt, a);
  va_end(a);
  time_t t = time(nullptr);
  tm lt;
  localtime_s(&lt, &t);
  {
    std::lock_guard lock(g_mutex);
    char* line = g_ring[g_next];
    snprintf(line, 256, "%02d:%02d:%02d %s", lt.tm_hour, lt.tm_min, lt.tm_sec, msg);
    g_next = (g_next + 1) % 200;
    if (g_count < 200) g_count++;
    g_out += line, g_out += '\n';
  }
  g_wake.notify_one();
}

std::string log_tail() {
  // No lock: called from the crash handler, which may have interrupted a log_line.
  std::string s;
  for (int i = 0; i < g_count; i++) s += g_ring[(g_next - g_count + i + 200) % 200], s += '\n';
  return s;
}

static LONGLONG qpc() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }
static double qpc_ms(LONGLONG d) {
  static const LONGLONG f = [] { LARGE_INTEGER x; QueryPerformanceFrequency(&x); return x.QuadPart; }();
  return d * 1000.0 / f;
}
// QueryThreadCycleTime counts in TSC ticks: their rate from the TSC against the performance counter since start
static const LONGLONG g_q0 = qpc();
static const unsigned long long g_tsc0 = __rdtsc();
static thread_local double t_part[FP_N];
static thread_local int t_cur = -1;
static thread_local LONGLONG t_since;
static thread_local ULONG64 t_cycles;
static thread_local double t_cpu = -1;
double frame_cpu_ms() { return t_cpu; }
double thread_cpu_ms() {
  ULONG64 cyc;
  QueryThreadCycleTime(GetCurrentThread(), &cyc);
  return cyc / ((__rdtsc() - g_tsc0) / qpc_ms(qpc() - g_q0));
}

FrameTime::FrameTime(FramePart p, const char* what) : prev(t_cur), what(what) {
  LONGLONG n = t0 = qpc();
  if (t_cur >= 0) t_part[t_cur] += qpc_ms(n - t_since);
  t_cur = p, t_since = n;
}
FrameTime::~FrameTime() {
  LONGLONG n = qpc();
  t_part[t_cur] += qpc_ms(n - t_since);
  t_cur = prev, t_since = n;
  if (what && qpc_ms(n - t0) > 5) log_line("slow call: %s %.1f ms", what, qpc_ms(n - t0));
}

std::string frame_report(double wall, const char* note) {
  ULONG64 cyc;
  QueryThreadCycleTime(GetCurrentThread(), &cyc);
  double per_ms = (__rdtsc() - g_tsc0) / qpc_ms(qpc() - g_q0), cpu = t_cycles ? (cyc - t_cycles) / per_ms : -1;
  t_cycles = cyc, t_cpu = cpu;
  std::string line;
  if (wall > 16.7) { // under 60 fps
    static const char* names[FP_N] = {"events", "sim", "mobs", "bot", "chunks", "upload", "draw", "hud", "read", "audio", "files", "sleep"};
    char buf[400];
    int n = snprintf(buf, sizeof buf, "long frame %.1f ms, cpu %.1f ms:", wall, cpu);
    double rest = wall;
    for (int i = 0; i < FP_N; i++) {
      rest -= t_part[i];
      if (t_part[i] >= 0.1) n += snprintf(buf + n, sizeof buf - n, " %s %.1f", names[i], t_part[i]);
    }
    snprintf(buf + n, sizeof buf - n, " other %.1f%s%s", rest, *note ? "; " : "", note);
    line = buf;
  }
  for (double& x : t_part) x = 0;
  if (!line.empty()) log_line("%s", line.c_str()); // its own write counts in the next frame
  return line;
}
