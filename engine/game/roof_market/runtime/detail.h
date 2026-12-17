#pragma once

#include "runtime.h"
#include "../../gdmath.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <optional>
#include <string_view>
#include <utility>

namespace roof_market::runtime {

constexpr double dt = 1.0 / ticks_per_second;
constexpr double eps = 1e-8;
constexpr double skin = .01;
constexpr double support_tolerance = .02;
constexpr double never = std::numeric_limits<double>::infinity();

inline bool has(std::string_view s, std::string_view part) {
  return s.find(part) != std::string_view::npos;
}
inline const Json& field(const Json& j, const char* key) {
  static const Json missing;
  if (!j.is_object()) return missing;
  const auto it = j.find(key);
  return it == j.end() ? missing : *it;
}
inline double number(const Json& j, const char* key, double fallback = 0) {
  const auto& n = field(j, key);
  return n.is_number() ? n.get<double>() : fallback;
}
inline std::string string(const Json& j, const char* key, std::string fallback = {}) {
  const auto& s = field(j, key);
  return s.is_string() ? s.get<std::string>() : std::move(fallback);
}
inline Vec3 vec(const Json& a, Vec3 fallback = {}) {
  if (!a.is_array() || a.size() != 3) return fallback;
  for (int i = 0; i < 3; ++i) if (!a[i].is_number()) return fallback;
  return {a[0].get<double>(), a[1].get<double>(), a[2].get<double>()};
}
inline Json pack(Vec3 p) { return Json::array({p.x, p.y, p.z}); }
inline Bounds box(const Json& a, Bounds fallback = {}) {
  if (!a.is_array() || a.size() != 3) return fallback;
  for (int i = 0; i < 3; ++i) {
    if (!a[i].is_array() || a[i].size() != 2 || !a[i][0].is_number() || !a[i][1].is_number())
      return fallback;
    fallback.min[i] = a[i][0].get<double>();
    fallback.max[i] = a[i][1].get<double>();
  }
  return fallback;
}
inline double wrap(double a, double period) {
  return period > 0 ? a - std::floor(a / period) * period : a;
}
inline double sign(double a) { return (a > eps) - (a < -eps); }
inline Bounds translated(Bounds b, Vec3 p) { return {b.min + p, b.max + p}; }
inline Bounds centered(Vec3 size) { return {-size * .5, size * .5}; }
inline Bounds hull(Form form, bool crouch = false) {
  if (form == Form::Base) return {{-.325, 0, -.30}, {.325, 1.05, .30}};
  return {{-.41, 0, -.33}, {.41, crouch ? .90 : 1.55, .33}};
}
inline bool overlap(Bounds a, Bounds b, int axis) {
  return std::min(a.max[axis], b.max[axis]) - std::max(a.min[axis], b.min[axis]) > eps;
}
inline bool overlap(Bounds a, Bounds b) {
  return overlap(a,b,0) && overlap(a,b,1) && overlap(a,b,2);
}
inline bool fit(Bounds a, Bounds b, double tol = eps) {
  for (int i = 0; i < 3; ++i) if (a.min[i] < b.min[i]-tol || a.max[i] > b.max[i]+tol) return false;
  return true;
}

struct Path {
  Vec3 p{}, v{}, a{};
  Vec3 at(double t) const { return p + v*t + a*(.5*t*t); }
  Vec3 velocity(double t) const { return v + a*t; }
  Path relative(Vec3 speed) const { return {p, v-speed, a}; }
};
struct Solid {
  std::string id, cell, mask;
  Bounds bounds;
  Vec3 velocity{};
  double slope{}, intercept{}, thickness{};
  bool profiled{}, hidden{};
  double top(double x, double t = 0) const {
    if (!profiled) return bounds.max.y + velocity.y*t;
    return slope * std::clamp(x-velocity.x*t, bounds.min.x, bounds.max.x) + intercept + velocity.y*t;
  }
};

struct Hit { double time{never}; Vec3 normal{}; };
Hit sweep(const Path&, Bounds moving, const Solid&, double limit, bool includes_overlap = false);
double plane(double position, double velocity, double accel, double target, double limit, int direction);
std::vector<Solid> terrain(const CampaignSpec&, const AttemptState&, const std::set<std::string>& cells,
                           const std::vector<glm::dvec2>& dense_profile_windows = {});
bool clear(const std::vector<Solid>&, Bounds, Vec3);
const Json& kiln(const CampaignSpec&, const std::string& cell);
const Json& source_data(const Source&);

struct Entity {
  std::string id, cell, kind, family, phase, source;
  Bounds body;
  Path path;
  double expires{never};
  bool top{}, shot{}, star{}, shell{}, hurt{}, wet{}, solid{}, projectile{}, friendly{};
};

} // namespace roof_market::runtime
