#pragma once
// The bits of Godot's maths the creatures, the bow, the realms and the sandbox auto-player use (game.cpp keeps its own
// copies for game.gd). Vector3 maths is in floats as Godot's real_t; GDScript's own floats are doubles.
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace gd {
constexpr double PI = 3.14159265358979323846, TAU = 2 * PI;
constexpr float INFF = 1e30f; // Vector3.INF stand-in (game.h's INF)
inline float angle_difference(float from, float to) {
  double d = fmod((double)to - from, TAU);
  return (float)(fmod(2.0 * d, TAU) - d);
}
inline float wrapf(float v, float lo, float hi) { float r = hi - lo; return r == 0 ? lo : v - r * floorf((v - lo) / r); }
inline float lerp_angle(float from, float to, float w) { return from + angle_difference(from, to) * w; }
inline float move_toward(float from, float to, float d) { return fabsf(to - from) <= d ? to : from + (to > from ? d : -d); }
inline glm::vec3 move_toward(glm::vec3 from, glm::vec3 to, float d) { // Vector3.move_toward
  glm::vec3 v = to - from;
  float len = glm::length(v);
  return len <= d || len < 1e-5f ? to : from + v / len * d;
}
inline glm::vec3 rotated_y(glm::vec3 v, float a) { float c = cosf(a), s = sinf(a); return {v.x * c + v.z * s, v.y, -v.x * s + v.z * c}; }
inline glm::vec3 forward_at(double angle) { return rotated_y({0, 0, -1}, (float)angle); } // Vector3.FORWARD.rotated(UP, a)
inline glm::vec3 normalized(glm::vec3 v) { float n = glm::length(v); return n == 0 ? v : v / n; }
inline float sign(float v) { return v > 0 ? 1.0f : v < 0 ? -1.0f : 0.0f; }
inline int signi(int v) { return v > 0 ? 1 : v < 0 ? -1 : 0; }
inline int roundi(double v) { return (int)std::round(v); }
inline glm::ivec3 floor3(glm::vec3 p) { return {(int)floorf(p.x), (int)floorf(p.y), (int)floorf(p.z)}; }
inline float ease(float x, float c) { // Godot's ease() for 0 < c < 1 (ease out) and c >= 1 (ease in)
  if (x < 0) x = 0;
  if (x > 1) x = 1;
  if (c > 0) return c < 1 ? 1 - powf(1 - x, 1 / c) : powf(x, c);
  return 0;
}
// Basis.looking_at(dir, up) as a node's rotation: its -z towards dir
inline glm::mat4 looking_at(glm::vec3 pos, glm::vec3 dir, glm::vec3 up) {
  glm::vec3 z = -normalized(dir), x = normalized(glm::cross(up, z)), y = glm::cross(z, x);
  glm::mat4 m(1);
  m[0] = glm::vec4(x, 0), m[1] = glm::vec4(y, 0), m[2] = glm::vec4(z, 0), m[3] = glm::vec4(pos, 1);
  return m;
}
inline glm::mat4 rot(glm::vec3 axis, float a) { return glm::rotate(glm::mat4(1), a, axis); }
// AABB.intersects_ray: the entry point (or `from` when it starts inside); false when it misses
inline bool ray_box(glm::vec3 pos, glm::vec3 size, glm::vec3 from, glm::vec3 dir, glm::vec3& hit) {
  float tmin = -1e20f, tmax = 1e20f;
  for (int i = 0; i < 3; i++) {
    float lo = pos[i], hi = pos[i] + size[i];
    if (dir[i] == 0) {
      if (from[i] < lo || from[i] > hi) return false;
    } else {
      float c1 = (lo - from[i]) / dir[i], c2 = (hi - from[i]) / dir[i];
      if (c1 > c2) std::swap(c1, c2);
      if (c1 >= tmin) tmin = c1;
      if (c2 < tmax) {
        if (c2 < 0) return false;
        tmax = c2;
      }
      if (tmin > tmax) return false;
    }
  }
  hit = tmin < 0 ? from : from + dir * tmin;
  return true;
}
} // namespace gd
