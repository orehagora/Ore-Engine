#include "ps1.h"
#include "ps1_smear.h"
#include "log.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <deque>
#include <glm/gtc/type_ptr.hpp>
#include <mutex>
#include <thread>
#include <unordered_map>

// One vertex stage for every shader: Godot's POSITION snapped to the 320 x 240 grid every .gdshader uses (snap_res
// is never set, so it is that grid whatever the viewport size), world-space normal, view-space position for fog.
static const char* kVertex = R"(#version 330 core
layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 nrm;
layout(location = 2) in vec2 uv;
layout(location = 3) in vec4 col;
layout(location = 4) in vec2 uv2;
uniform mat4 model, view, proj;
uniform bool snap_off; // View::snap_off (a straight-down survey picture)
uniform bool unsnapped; // a StandardMaterial3D (the sandbox's hand): Godot's own vertex stage, no snapping
out vec3 v_view, v_world, v_nrm, v_local;
out vec2 v_uv, v_uv2;
out vec4 v_col;
void main() {
  vec4 w = model * vec4(pos, 1.0);
  vec4 vp = view * w;
  v_view = vp.xyz, v_world = w.xyz, v_nrm = mat3(model) * nrm, v_local = pos;
  v_uv = uv, v_uv2 = uv2, v_col = col;
  vec4 p = proj * vp;
  if (!unsnapped && !snap_off) p.xy = floor(p.xy / p.w * vec2(320.0, 240.0) + 0.5) / vec2(320.0, 240.0) * p.w;
  gl_Position = p;
})";

// ps1_outline.gdshader: the part again, inside out, pushed out along its normals, never thinner than 1.5 pixels.
static const char* kOutlineVertex = R"(#version 330 core
layout(location = 0) in vec3 pos;
layout(location = 1) in vec3 nrm;
uniform mat4 model, view, proj;
uniform float width;
uniform bool snap_off;
uniform vec2 viewport;
out vec3 v_view;
void main() {
  vec4 v = view * model * vec4(pos, 1.0);
  vec3 n = normalize((view * model * vec4(nrm, 0.0)).xyz);
  float px = (proj[3][3] > 0.5 ? 1.0 : -v.z) * 2.0 / (proj[1][1] * viewport.y); // a flat projection: one size at every depth
  v.xyz += n * max(width, 1.5 * px);
  v_view = v.xyz;
  vec4 p = proj * v;
  if (!snap_off) p.xy = floor(p.xy / p.w * vec2(320.0, 240.0) + 0.5) / vec2(320.0, 240.0) * p.w;
  gl_Position = p;
})";

// Godot's Compatibility renderer (drivers/gles3/shaders/scene.glsl + tonemap_inc.glsl): the shader's maths runs on
// raw values (textures, tints and vertex colours are not decoded), then ALBEDO and EMISSION are taken from sRGB to
// linear with its polynomial, lit (sun energy x PI cancels lambert's 1/PI), fogged, and written with its pow curve.
// Double-sided materials flip the normal on back faces, as Godot's side check does.
static const char* kFinish = R"(#version 330 core
in vec3 v_view, v_world, v_nrm, v_local;
in vec2 v_uv, v_uv2;
in vec4 v_col;
uniform vec3 ambient, sun, fog, fog_colour;
uniform int n_lights;
uniform vec3 l_at[8], l_col[8];
uniform float l_range[8];
out vec4 frag;
vec3 dec(vec3 c) { return c * (c * (c * 0.305306011 + 0.682171111) + 0.012522878); }
vec4 finish(vec3 c, float a) {
  float f = fog.z <= 0.0 ? 0.0 : fog.y > 0.0 ? smoothstep(fog.x, fog.y, length(v_view)) * fog.z
                                             : 1.0 - exp(-length(v_view) * fog.z);
  c = mix(c, fog_colour, f);
  return vec4(max(1.055 * pow(c, vec3(0.416666667)) - 0.055, 0.0), a);
}
vec3 lit(vec3 albedo, vec3 emission) {
  vec3 n = normalize(gl_FrontFacing ? v_nrm : -v_nrm);
  vec3 light = ambient + max(dot(n, sun), 0.0);
  for (int i = 0; i < n_lights; i++) { // Godot's omni attenuation (decay 1); energy x PI cancels lambert's 1/PI as for the sun
    vec3 d = l_at[i] - v_world;
    float dist = length(d), nd = dist / l_range[i];
    nd *= nd, nd *= nd, nd = max(1.0 - nd, 0.0), nd *= nd;
    light += l_col[i] * nd / max(dist, 0.0001) * max(dot(n, d / max(dist, 0.0001)), 0.0);
  }
  return dec(albedo) * light + dec(emission);
}
)";

// ps1_tint.gdshader: grey texture x colour; vertex alpha 0 or glow = 1 glows; self_lit shows without scene light.
static const char* kTint = R"(
uniform sampler2D tex;
uniform sampler2D blend_tex;
uniform float blend_strength, blend_tile_ratio;
uniform vec3 tint;
uniform float gain, self_lit, glow;
uniform bool inspect_source_rgb;
uniform bool prelit_surface;
uniform bool plain, scissor;
uniform vec4 mouth_rect;
uniform vec2 mouth_shift;
uniform vec4 mask_rect; // a face mask painted blue-dark in the head's sheet: drawn in mask_tint (x < 0: its own paint)
uniform vec3 mask_tint;
void main() {
  vec2 uv = v_uv;
  if (uv.x >= mouth_rect.x && uv.y >= mouth_rect.y && uv.x < mouth_rect.x + mouth_rect.z && uv.y < mouth_rect.y + mouth_rect.w)
    uv += mouth_shift;
  vec4 t4 = textureGrad(tex, uv, dFdx(v_uv), dFdy(v_uv)); // unshifted gradients: no dark mip seam round the mouth
  if (inspect_source_rgb) { frag = vec4(t4.rgb, 1.0); return; }
  if (scissor && t4.a < 0.5) discard; // alpha scissor (a held item's picture)
  vec3 t = t4.rgb;
  if (blend_strength > 0.0)
    t = mix(t, texture(blend_tex, uv * blend_tile_ratio).rgb, clamp(v_uv2.x * blend_strength, 0.0, 1.0));
  t = plain ? vec3(dot(t, vec3(0.2126, 0.7152, 0.0722))) : t;
  vec3 c = t * v_col.rgb * tint * gain;
  // Fully prelit, unsnapped materials are authored in display RGB. Preserve
  // their colour without round-tripping through the approximate lighting curve.
  if (prelit_surface) {
    frag = vec4(c, t4.a); return;
  }
  if (mask_tint.x >= 0.0 && v_uv.x >= mask_rect.x && v_uv.y >= mask_rect.y && v_uv.x < mask_rect.x + mask_rect.z &&
      v_uv.y < mask_rect.y + mask_rect.w && t.b > t.r + 0.04)
    c = mask_tint * v_col.rgb * clamp(dot(t, vec3(0.2126, 0.7152, 0.0722)) / 0.22, 0.6, 1.4); // the paint's shading kept
  float l = (v_col.a < 0.5 || glow > 0.5) ? 1.0 : self_lit;
  frag = finish(lit(c * (1.0 - l), c * l), 1.0);
})";

// p_glass.gdshader: a smoky see-through visor with two reflection streaks drawn in the part's own space.
static const char* kGlass = R"(
uniform vec3 tint;
uniform bool energy_shell;
uniform mat4 view;
void main() {
  // Emissive glass uses the curved surface normals instead of visor streaks.
  if (energy_shell) {
    if (!gl_FrontFacing) discard;
    vec3 n = normalize(mat3(view) * v_nrm);
    float rim = pow(1.0 - clamp(n.z, 0.0, 1.0), 1.7);
    float glint = pow(max(0.0, dot(n, normalize(vec3(-0.46,0.65,0.60)))), 60.0);
    vec3 c = mix(tint, vec3(1.0), clamp(rim * 0.84 + glint, 0.0, 1.0));
    frag = finish(dec(c), min(0.94, 0.19 + 1.15 * rim + 0.66 * glint));
    return;
  }
  float d = v_local.x + v_local.y;
  float s1 = (1.0 - smoothstep(0.004, 0.012, abs(d - 0.11))) * step(0.05, v_local.y);
  float s2 = (1.0 - smoothstep(0.003, 0.008, abs(d + 0.1))) * step(v_local.y, -0.03);
  float shine = max(s1, s2 * 0.8);
  frag = finish(dec(mix(tint * 0.12, vec3(1.0), shine)), mix(0.4, 0.85, shine)); // unshaded
})";

static const char* kSmear = R"(
uniform vec3 tint;
uniform float smear_opacity;
void main() {
  vec3 n = normalize(v_nrm);
  float light = 0.72 + 0.28 * abs(n.z);
  frag = finish(dec(tint * light), smear_opacity);
})";

static const char* kOutline = R"(
uniform vec3 colour;
void main() { frag = finish(dec(colour), 1.0); })";

// ps1_voxel.gdshader (block sandbox chunks, game/voxel.cpp).
static const char* kVoxel = R"(
uniform sampler2DArray tex;
uniform float gain, crack, crack_layer;
uniform vec3 target;
void main() {
  vec3 t = texture(tex, vec3(v_uv, v_uv2.x)).rgb;
  if (v_col.a > 0.7 && v_col.a < 0.9 && t.r < 0.08) discard;
  vec3 c = t * v_col.rgb * gain;
  vec3 cell = floor(v_world - v_nrm * 0.01);
  vec3 l = v_world - cell;
  vec2 q = abs(v_nrm.x) > 0.5 ? l.zy : abs(v_nrm.y) > 0.5 ? l.xz : l.xy;
  float line = min(0.03, 1.5 * max(fwidth(q.x), fwidth(q.y)));
  if (all(equal(cell, target))) {
    if (crack > 0.0) c *= texture(tex, vec3(q, crack_layer + min(floor(crack * 5.0), 4.0))).r;
    if (min(min(q.x, 1.0 - q.x), min(q.y, 1.0 - q.y)) < line) c = vec3(0.01);
  }
  if (v_col.a > 0.3 && v_col.a < 0.7) {
    float edge = min(min(q.x, 1.0 - q.x), min(q.y, 1.0 - q.y)), d = q.x - q.y;
    if (edge > 0.07 && abs(d - 0.25) > 0.035 && abs(d + 0.15) > 0.02) discard;
  }
  float k = v_col.a < 0.25 ? 1.0 : 0.06;
  frag = finish(lit(c * (1.0 - k), c * k), 1.0);
})";

// ps1.gdshader (the old code-built character): compiled here, drawn by no worker.
static const char* kPs1 = R"(
uniform sampler2D atlas;
uniform vec4 mouth_rect, eye_rect;
uniform vec2 mouth_shift, eye_shift;
bool inside(vec2 p, vec4 r) { return p.x >= r.x && p.y >= r.y && p.x < r.x + r.z && p.y < r.y + r.w; }
void main() {
  vec2 uv = v_uv;
  if (inside(uv, mouth_rect)) uv += mouth_shift;
  else if (inside(uv, eye_rect)) uv += eye_shift;
  vec3 c = texture(atlas, uv).rgb;
  frag = finish(lit(c, c * 0.06), 1.0);
})";

enum { P_TINT, P_GLASS, P_OUTLINE, P_VOXEL, P_PS1, P_SMEAR, P_COUNT };
static GLuint g_prog[P_COUNT];
static View g_view;
static glm::mat4 g_clip_from_world;
static int g_draws, g_tris;
static glm::vec3 g_smear_tint, g_smear_offset;
static float g_smear_opacity;
static int g_smear_copies;

// Off the render thread (a prompt being built) GL objects are only promised: a name with the top bit set stands in
// until the render thread makes the real one in gl_upload's time slices.
struct Upload { GLuint id; std::vector<Vertex> v; std::vector<uint32_t> idx; std::vector<std::vector<uint8_t>> levels; int w = 0, h = 0, layers = 0; };
static std::thread::id g_gl_thread;
static std::mutex g_up_lock;
static std::deque<Upload> g_up;
static GLuint g_promise = 0x80000000u;
static std::unordered_map<GLuint, GLuint> g_real; // promise -> GL name (render thread only)
static GLuint real(GLuint id) {
  if (!(id & 0x80000000u)) return id;
  auto it = g_real.find(id);
  return it == g_real.end() ? 0 : it->second;
}
static GLuint promise(Upload u) {
  std::lock_guard lock(g_up_lock);
  u.id = g_promise++;
  g_up.push_back(std::move(u));
  return g_up.back().id;
}
struct Pane { Mesh m; Material mat; glm::mat4 model; float depth; float smear_opacity=0; };
static std::vector<Pane> g_panes, g_smears;

static GLuint compile(GLenum type, const char* a, const char* b = "") {
  GLuint s = glCreateShader(type);
  const char* src[2] = {a, b};
  glShaderSource(s, 2, src, nullptr);
  glCompileShader(s);
  GLint ok;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) { char msg[1024]; glGetShaderInfoLog(s, sizeof msg, nullptr, msg); log_line("shader: %s", msg); }
  return s;
}

void ps1_init() {
  g_gl_thread = std::this_thread::get_id();
  const char* frags[P_COUNT] = {kTint, kGlass, kOutline, kVoxel, kPs1, kSmear};
  for (int i = 0; i < P_COUNT; i++) {
    GLuint p = g_prog[i] = glCreateProgram();
    glAttachShader(p, compile(GL_VERTEX_SHADER, i == P_OUTLINE ? kOutlineVertex : kVertex));
    glAttachShader(p, compile(GL_FRAGMENT_SHADER, kFinish, frags[i]));
    glLinkProgram(p);
    GLint ok;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { char msg[1024]; glGetProgramInfoLog(p, sizeof msg, nullptr, msg); log_line("shader link %d: %s", i, msg); }
  }
}

// glGetUniformLocation is a driver call that searches by name: each program's locations are looked up once. GL calls
// cost most in a new process (the driver's threaded mode starts after about 100 frames), so a draw makes as few as it can.
static GLint at(GLuint p, const char* name) {
  static std::unordered_map<GLuint, std::unordered_map<std::string, GLint>> cache;
  auto& m = cache[p];
  auto it = m.find(name);
  return it != m.end() ? it->second : m[name] = glGetUniformLocation(p, name);
}
static GLuint g_used; // the program in use (only ps1.cpp changes it)
static void use(GLuint p) {
  if (p != g_used) glUseProgram(p), g_used = p;
}

// Only for reference inspection after ps1_begin. Never change gameplay lighting.
void ps1_inspect_source_rgb(bool enabled) {
  GLuint p = g_prog[P_TINT];
  use(p);
  glUniform1i(at(p, "inspect_source_rgb"), enabled);
}

void ps1_prelit_surface(bool enabled) {
  GLuint p = g_prog[P_TINT];
  use(p);
  glUniform1i(at(p, "prelit_surface"), enabled);
}

void ps1_begin(const View& v) {
  ps1_inspect_source_rgb(false);
  g_view = v;
  g_clip_from_world = v.proj * v.view;
  g_draws = g_tris = 0;
  glClearColor(v.sky.r, v.sky.g, v.sky.b, 1); // the target holds sRGB, as the sky colour is written
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glEnable(GL_DEPTH_TEST);
  glDepthMask(GL_TRUE);
  glDisable(GL_CULL_FACE);
  glDisable(GL_BLEND);
  glm::vec3 fog_colour = srgb_to_linear(v.sky);
  for (GLuint p : g_prog) {
    use(p);
    glUniformMatrix4fv(at(p, "view"), 1, GL_FALSE, glm::value_ptr(v.view));
    glUniformMatrix4fv(at(p, "proj"), 1, GL_FALSE, glm::value_ptr(v.proj));
    glUniform3fv(at(p, "ambient"), 1, &v.ambient.x);
    glUniform3fv(at(p, "sun"), 1, &v.sun.x);
    glUniform3fv(at(p, "fog"), 1, &v.fog.x);
    glUniform3fv(at(p, "fog_colour"), 1, &fog_colour.x);
    glUniform2f(at(p, "viewport"), (float)v.w, (float)v.h);
    glUniform1i(at(p, "snap_off"), v.snap_off);
    int n = (int)std::min<size_t>(v.lights.size(), 8);
    glUniform1i(at(p, "n_lights"), n);
    for (int i = 0; i < n; i++) {
      std::string k = "[" + std::to_string(i) + "]";
      glUniform3fv(at(p, ("l_at" + k).c_str()), 1, &v.lights[i].at.x);
      glUniform3fv(at(p, ("l_col" + k).c_str()), 1, &v.lights[i].colour.x);
      glUniform1f(at(p, ("l_range" + k).c_str()), v.lights[i].range);
    }
  }
}

static void draw_with(GLuint p, const Mesh& m, const Material& mat, const glm::mat4& model) {
  use(p);
  glUniformMatrix4fv(at(p, "model"), 1, GL_FALSE, glm::value_ptr(model));
  glUniform3fv(at(p, "tint"), 1, &mat.tint.x);
  if (p == g_prog[P_GLASS]) {
    glUniform1i(at(p, "energy_shell"), mat.plain && mat.glow >= 1.f);
    glUniform1i(at(p, "unsnapped"), mat.unsnapped);
  }
  if (p == g_prog[P_TINT]) {
    glBindTexture(GL_TEXTURE_2D, real(mat.tex));
    glUniform1i(at(p, "blend_tex"), 1);
    glUniform1f(at(p, "blend_strength"), mat.blend_tex ? mat.blend_strength : 0.0f);
    if (mat.blend_tex && mat.blend_strength > 0) {
      gl_active_texture(GL_TEXTURE1);
      glBindTexture(GL_TEXTURE_2D, real(mat.blend_tex));
      gl_active_texture(GL_TEXTURE0);
      glUniform1f(at(p, "blend_tile_ratio"), mat.blend_tile_ratio);
    }
    glUniform1f(at(p, "gain"), mat.gain);
    glUniform1f(at(p, "self_lit"), mat.self_lit);
    glUniform1f(at(p, "glow"), mat.glow);
    glUniform1i(at(p, "plain"), mat.plain);
    glUniform1i(at(p, "scissor"), mat.scissor);
    glUniform1i(at(p, "unsnapped"), mat.unsnapped);
    glUniform4fv(at(p, "mouth_rect"), 1, &mat.mouth_rect.x);
    glUniform2fv(at(p, "mouth_shift"), 1, &mat.mouth_shift.x);
    glUniform4fv(at(p, "mask_rect"), 1, &mat.mask_rect.x);
    glUniform3fv(at(p, "mask_tint"), 1, &mat.mask_tint.x);
  }
  if (p == g_prog[P_OUTLINE]) {
    glUniform1f(at(p, "width"), mat.outline);
    glUniform3fv(at(p, "colour"), 1, &mat.outline_colour.x);
  }
  glBindVertexArray(real(m.vao));
  glDrawElements(GL_TRIANGLES, m.count, GL_UNSIGNED_INT, nullptr);
  g_draws++, g_tris += m.count / 3;
}

void ps1_counts(int& draws, int& triangles) { draws = g_draws, triangles = g_tris; }

bool ps1_visible(const Bounds& bounds, const glm::mat4& model) {
  if (!bounds.valid) return true;
  const glm::mat4 clip = glm::transpose(g_clip_from_world * model);
  const glm::vec4 centre((bounds.low + bounds.high) * 0.5f, 1);
  const glm::vec4 radius((bounds.high - bounds.low) * 0.5f, 0);
  const glm::vec4 w = clip[3];
  // Snapping changes x/y by at most half a snap unit times |w|, even across the eye plane.
  const float max_w = std::abs(glm::dot(w, centre)) + glm::dot(glm::abs(w), radius);
  const float snap[3] = {max_w / 640.0f, max_w / 480.0f, 0};
  for (int axis = 0; axis < 3; ++axis) {
    for (float side : {-1.0f, 1.0f}) {
      const glm::vec4 plane = w + side * clip[axis];
      const float extent = glm::dot(glm::abs(plane), radius);
      const float error = 1e-5f * (1 + glm::dot(glm::abs(w) + glm::abs(clip[axis]), glm::abs(centre) + radius));
      if (glm::dot(plane, centre) + extent < -snap[axis] - error) return false;
    }
  }
  return true;
}

void ps1_smear_begin(glm::vec3 tint, glm::vec3 offset, float opacity, int copies) {
  g_smears.clear();
  g_smear_tint=tint;
  g_smear_offset=offset;
  g_smear_opacity=std::clamp(opacity,0.f,1.f);
  g_smear_copies=std::clamp(copies,0,2);
}

void ps1_smear_end() {
  g_smear_copies=0;
  if (g_smears.empty()) return;
  std::sort(g_smears.begin(),g_smears.end(),[](const Pane& a,const Pane& b) { return a.depth<b.depth; });
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glDepthMask(GL_FALSE);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  const GLuint program=g_prog[P_SMEAR];
  use(program);
  for (const auto& smear : g_smears) {
    glUniform1f(at(program,"smear_opacity"),smear.smear_opacity);
    draw_with(program,smear.m,smear.mat,smear.model);
  }
  glDisable(GL_CULL_FACE);
  glDepthMask(GL_TRUE);
  glDisable(GL_BLEND);
  g_smears.clear();
}

void ps1_draw(const Mesh& m, const Material& mat, const glm::mat4& model) {
  for (int i=1; i<=g_smear_copies; ++i) {
    Material silhouette;
    silhouette.tint=g_smear_tint;
    auto echo=model;
    echo[3]+=glm::vec4(g_smear_offset*float(i),0);
    g_smears.push_back({m,silhouette,echo,(g_view.view*echo)[3].z,g_smear_opacity/float(i)});
  }
  if (mat.glass) { // blend_mix, depth_draw_never: drawn last
    g_panes.push_back({m, mat, model, (g_view.view * model)[3].z});
    return;
  }
  draw_with(g_prog[P_TINT], m, mat, model);
  if (mat.outline > 0) {
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    draw_with(g_prog[P_OUTLINE], m, mat, model);
    glDisable(GL_CULL_FACE);
  }
}

void ps1_voxel(const Mesh& m, GLuint tex_array, const glm::mat4& model, glm::vec3 target, float crack, float crack_layer) {
  if (!ps1_visible(m.bounds, model)) return;
  GLuint p = g_prog[P_VOXEL];
  use(p);
  glBindTexture(GL_TEXTURE_2D_ARRAY, real(tex_array));
  glUniform1f(at(p, "gain"), 2.0f);
  glUniform3fv(at(p, "target"), 1, &target.x);
  glUniform1f(at(p, "crack"), crack);
  glUniform1f(at(p, "crack_layer"), crack_layer);
  glEnable(GL_CULL_FACE); // cull_back
  glCullFace(GL_BACK);
  draw_with(p, m, Material{}, model);
  glDisable(GL_CULL_FACE);
}

void ps1_end() {
  std::sort(g_panes.begin(), g_panes.end(), [](const Pane& a, const Pane& b) { return a.depth < b.depth; });
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDepthMask(GL_FALSE);
  for (const auto& pane : g_panes) draw_with(g_prog[P_GLASS],pane.m,pane.mat,pane.model);
  glDepthMask(GL_TRUE);
  glDisable(GL_BLEND);
  g_panes.clear();
}

static GLuint upload_mesh(const std::vector<Vertex>& v, const std::vector<uint32_t>& idx) {
  FrameTime ft(FP_UPLOAD);
  GLuint vao, vbo, ebo;
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);
  glGenBuffers(1, &vbo);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vertex), v.data(), GL_STATIC_DRAW);
  glGenBuffers(1, &ebo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * 4, idx.data(), GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, nrm));
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
  glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex), (void*)offsetof(Vertex, col));
  glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv2));
  for (int i = 0; i < 5; i++) glEnableVertexAttribArray(i);
  return vao;
}

void Bounds::include(glm::vec3 point) {
  if (valid) {
    low = glm::min(low, point);
    high = glm::max(high, point);
  } else {
    low = high = point;
    valid = true;
  }
}

Mesh mesh_create(const std::vector<Vertex>& v, const std::vector<uint32_t>& idx) {
  Mesh m;
  for (const Vertex& vertex : v) m.bounds.include(vertex.pos);
  m.vao = std::this_thread::get_id() == g_gl_thread ? upload_mesh(v, idx) : promise(Upload{0, v, idx});
  m.count = (int)idx.size();
  return m;
}

bool mesh_update(const Mesh& m, const std::vector<Vertex>& v) {
  const GLuint vao = real(m.vao);
  if (!vao || v.empty()) return false;
  GLint vbo = 0;
  glBindVertexArray(vao);
  glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &vbo);
  if (!vbo) return false;
  glBindBuffer(GL_ARRAY_BUFFER, (GLuint)vbo);
  glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vertex), v.data(), GL_STREAM_DRAW);
  return true;
}

void mesh_free(Mesh& m) {
  FrameTime ft(FP_UPLOAD);
  GLint vbo = 0, ebo = 0;
  GLuint vao = real(m.vao);
  glBindVertexArray(vao);
  glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &vbo);
  glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING, &ebo);
  glBindVertexArray(0);
  GLuint b[2] = {(GLuint)vbo, (GLuint)ebo};
  glDeleteBuffers(2, b);
  glDeleteVertexArrays(1, &vao);
  g_real.erase(m.vao);
  m = Mesh{};
}

// layers > 0: a texture array, each level holding every layer's picture one after another
static GLuint upload_texture(const std::vector<std::vector<uint8_t>>& levels, int w, int h, int layers = 0) {
  FrameTime ft(FP_UPLOAD);
  GLenum target = layers ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D;
  GLuint t;
  glGenTextures(1, &t);
  glBindTexture(target, t);
  glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_LINEAR); // Godot's filter_nearest_mipmap
  glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  for (size_t lod = 0; lod < levels.size(); lod++, w = std::max(w / 2, 1), h = std::max(h / 2, 1))
    if (layers) gl_tex_image_3d(target, (GLint)lod, GL_RGBA8, w, h, layers, 0, GL_RGBA, GL_UNSIGNED_BYTE, levels[lod].data());
    else glTexImage2D(target, (GLint)lod, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, levels[lod].data());
  return t;
}

static std::vector<std::vector<uint8_t>> mipmaps(const uint8_t* rgba, int w, int h) {
  std::vector<std::vector<uint8_t>> levels{std::vector<uint8_t>(rgba, rgba + w * h * 4)};
  for (int lw = w, lh = h; lw > 1 || lh > 1;) {
    // Godot's _generate_po2_mipmap: (a + b + c + d + 2) >> 2 of the stored sRGB bytes.
    const std::vector<uint8_t>& level = levels.back();
    int nw = std::max(lw / 2, 1), nh = std::max(lh / 2, 1), right = lw == 1 ? 0 : 4, down = lh == 1 ? 0 : lw * 4;
    std::vector<uint8_t> next(nw * nh * 4, 0);
    for (int y = 0; y < nh; y++)
      for (int x = 0; x < nw; x++)
        for (int c = 0; c < 4; c++) {
          const uint8_t* s = &level[y * 2 * down + x * 2 * right + c];
          next[(y * nw + x) * 4 + c] = uint8_t((s[0] + s[right] + s[down] + s[down + right] + 2) >> 2);
        }
    levels.push_back(std::move(next)), lw = nw, lh = nh;
  }
  return levels;
}

GLuint texture_create(const uint8_t* rgba, int w, int h) {
  std::vector<std::vector<uint8_t>> levels = mipmaps(rgba, w, h);
  if (std::this_thread::get_id() == g_gl_thread) return upload_texture(levels, w, h);
  Upload u{0};
  u.levels = std::move(levels), u.w = w, u.h = h;
  return promise(std::move(u));
}

GLuint texture_array_create(const std::vector<std::vector<uint8_t>>& layers, int w, int h) {
  std::vector<std::vector<uint8_t>> levels;
  for (auto& layer : layers) {
    auto own = mipmaps(layer.data(), w, h);
    levels.resize(own.size());
    for (size_t lod = 0; lod < own.size(); lod++) levels[lod].insert(levels[lod].end(), own[lod].begin(), own[lod].end());
  }
  if (std::this_thread::get_id() == g_gl_thread) return upload_texture(levels, w, h, (int)layers.size());
  Upload u{0};
  u.levels = std::move(levels), u.w = w, u.h = h, u.layers = (int)layers.size();
  return promise(std::move(u));
}

void texture_free(GLuint t) {
  FrameTime ft(FP_UPLOAD);
  GLuint id = real(t);
  glDeleteTextures(1, &id);
  g_real.erase(t);
}

bool gl_upload(double budget_ms) {
  FrameTime ft(FP_UPLOAD);
  auto t0 = std::chrono::steady_clock::now();
  for (;;) {
    Upload u;
    {
      std::lock_guard lock(g_up_lock);
      if (g_up.empty()) return true;
      u = std::move(g_up.front());
      g_up.pop_front();
    }
    g_real[u.id] = u.levels.empty() ? upload_mesh(u.v, u.idx) : upload_texture(u.levels, u.w, u.h, u.layers);
    if (std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() > budget_ms) {
      std::lock_guard lock(g_up_lock);
      return g_up.empty();
    }
  }
}

glm::vec3 srgb_to_linear(glm::vec3 c) {
  for (int i = 0; i < 3; i++) c[i] = c[i] < 0.04045f ? c[i] / 12.92f : powf((c[i] + 0.055f) / 1.055f, 2.4f);
  return c;
}

glm::vec3 hex_colour(const std::string& hex) {
  unsigned v = std::stoul(hex[0] == '#' ? hex.substr(1, 6) : hex.substr(0, 6), nullptr, 16);
  return glm::vec3((v >> 16) & 255, (v >> 8) & 255, v & 255) / 255.0f;
}
