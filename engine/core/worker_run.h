#pragma once
#include <cstdint>

struct WorkerRun {
  int argc = 0;
  char** argv = nullptr;
  void* window = nullptr;
  void* gl = nullptr;
  void* shm = nullptr;
  uint64_t last = 0, next = 0;
  uint32_t tail = 0, seen_cmd = 0;
  bool cmd_open = false, busy = false, standalone = false;
  int exit = 0;
  char restore[260] = {};
};
