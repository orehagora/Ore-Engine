#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <vector>

struct PictureSize { int w, h; };
inline constexpr PictureSize game_resolution{640, 480};
inline constexpr PictureSize full_hd{1920, 1080};

inline PictureSize fit_picture(PictureSize src, PictureSize dst) {
  if (dst.w * src.h > dst.h * src.w) return {dst.h * src.w / src.h, dst.h};
  return {dst.w, dst.w * src.h / src.w};
}

// Both buffers are bottom-up RGBA. Expand each distinct scanline only once.
inline void expand_scene(const uint8_t* scene, PictureSize src, PictureSize dst, std::vector<uint8_t>& out) {
  auto fit = fit_picture(src, dst);
  const int left = (dst.w - fit.w) / 2, bottom = (dst.h - fit.h) / 2;
  out.resize(size_t(dst.w) * dst.h * 4);
  static thread_local std::vector<int> columns;
  static thread_local int source_width = 0;
  if (source_width != src.w || int(columns.size()) != fit.w) {
    columns.resize(fit.w);
    for (int x = 0; x < fit.w; ++x) columns[x] = x * src.w / fit.w;
    source_width = src.w;
  }
  int previous = -1;
  for (int y = 0; y < dst.h; ++y) {
    auto* row = out.data() + size_t(y) * dst.w * 4;
    auto black = [&](int begin, int end) {
      const uint32_t rgba = 0xff000000u;
      for (int x = begin; x < end; ++x) std::memcpy(row + x * 4, &rgba, 4);
    };
    if (y < bottom || y >= bottom + fit.h) { black(0, dst.w); continue; }
    const int sy = (y - bottom) * src.h / fit.h;
    if (sy == previous) std::memcpy(row, row - dst.w * 4, dst.w * 4);
    else {
      black(0, left);
      black(left + fit.w, dst.w);
      const auto* source = scene + size_t(sy) * src.w * 4;
      for (int x = 0; x < fit.w; ++x)
        std::memcpy(row + (left + x) * 4, source + columns[x] * 4, 4);
    }
    previous = sy;
  }
}
