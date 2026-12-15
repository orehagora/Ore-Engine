#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Trace {
inline constexpr uint64_t seed = 127;
// The simulation records calls on the game thread. Live workers leave these null.
inline thread_local std::vector<const char*>* hooks = nullptr;
inline thread_local const std::string* user_dir = nullptr;
}

#define ORE_HOOK(name) (Trace::hooks ? Trace::hooks->push_back(name) : void())

int trace_main(const std::string& directory, const std::string& filter);
