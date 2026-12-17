#pragma once

#include <span>
#include <string>

struct SDL_AudioStream;

// Read-only views into the existing worker cache. The cache owns the bytes.
std::span<const unsigned char> sfx_pcm48_mono(const std::string& path);
bool sfx_bind_stream(SDL_AudioStream* stream);
