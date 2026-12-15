#pragma once
#include <string>

// Logs to stdout, to engine/run/<section>_log.txt and to a ring of the last 200 lines (for crash reports).
void log_init(const char* section, bool to_stdout = true);
void log_stop();
void log_line(const char* fmt, ...);
std::string log_tail(); // last 200 lines, oldest first
std::string ore_path(const std::string& rel); // ORE_ROOT + "/" + rel: the exes' own things (run/, crashes/, fonts, judging/)
// The data root holds library/, assets/, game/: env ORE_DATA (OreEngine --data <path> sets it; the workers inherit it),
// else the compiled-in ORE_ROOT/.. as before. res_path is the one res:// resolver (Lib::path_of is it too).
std::string data_root();
std::string res_path(const std::string& res); // "res://a/b" -> <data root>/a/b; any other path as it is

// Where a frame's wall time went, per thread (only the render thread's is reported). A FrameTime scope charges its
// time to one part; time in a nested scope goes to the inner part only. frame_report ends the frame: a frame over
// 16.7 ms (under 60 fps) logs one line with every part, "other" (outside every scope), the thread's CPU time and `note`; it returns
// that line ("" for a short frame). The thread's CPU time far below the wall time means it was not running: preempted
// or blocked in a call, not our work.
enum FramePart { FP_EVENTS, FP_SIM, FP_MOBS, FP_BOT, FP_CHUNKS, FP_UPLOAD, FP_DRAW, FP_HUD, FP_READ, FP_AUDIO, FP_FILES, FP_SLEEP, FP_N };
struct FrameTime {
  int prev;
  const char* what; // named: logged when this one scope takes over 5 ms (which file or call held the frame up)
  long long t0;
  explicit FrameTime(FramePart p, const char* what = nullptr);
  ~FrameTime();
};
std::string frame_report(double wall_ms, const char* note = "");
double frame_cpu_ms(); // the thread's CPU time in the frame frame_report last ended (-1 unknown)
double thread_cpu_ms(); // this thread's CPU time so far, counted as frame_cpu_ms is (a busy PC does not add to it)
