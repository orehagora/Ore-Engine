#pragma once
// The PS1 renderer: the project's five Godot shaders (ps1_tint, p_glass, ps1_outline, ps1_voxel, ps1) in GLSL 3.30,
// lit the way Godot's Compatibility renderer (this project's renderer) lights them: ambient colour + one sun + omni
// lights, fog.
#include "gl.h"
#include <cstdint>
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Vertex {
  glm::vec3 pos, nrm;
  glm::vec2 uv;
  uint8_t col[4] = {255, 255, 255, 255}; // Godot keeps vertex colours as 8-bit too
  glm::vec2 uv2{0}; // UV2 (the voxel shader's texture layer in x)
};
struct Bounds {
  glm::vec3 low{0}, high{0};
  bool valid = false;
  void include(glm::vec3 point);
};
struct Mesh { GLuint vao = 0; int count = 0; Bounds bounds; };
Mesh mesh_create(const std::vector<Vertex>& v, const std::vector<uint32_t>& idx);
void mesh_free(Mesh& m); // its vertex array and both buffers
bool mesh_update(const Mesh& m, const std::vector<Vertex>& v);
// RGBA8 pixels, top row first -> nearest texels, mipmaps made as Godot's Image.generate_mipmaps makes them, sampled
// raw (undecoded) as Compatibility samples them.
GLuint texture_create(const uint8_t* rgba, int w, int h);
// A Texture2DArray (create_from_images): one RGBA8 picture per layer, all w x h, each mipmapped as texture_create does.
GLuint texture_array_create(const std::vector<std::vector<uint8_t>>& layers, int w, int h);
void texture_free(GLuint t); // render thread
// Called off the render thread (a prompt building), mesh_create and texture_create only promise the GL object; the
// render thread makes them in slices: gl_upload makes promised objects for about budget_ms, true when none are left.
bool gl_upload(double budget_ms);
void ps1_counts(int& draws, int& triangles); // of the picture since ps1_begin (the frame-rate log)

struct Material { // ps1_tint.gdshader's uniforms (p_glass reads the same ones) + the actor's outline pass
  GLuint tex = 0;
  glm::vec3 tint{1}; // as written (sRGB): Compatibility does not decode source_color uniforms
  float gain = 1, self_lit = 0.06f, glow = 0;
  bool plain = false, glass = false;
  bool scissor = false, unsnapped = false; // alpha scissor at 0.5; no vertex snapping (a StandardMaterial3D)
  glm::vec4 mouth_rect{0};
  glm::vec2 mouth_shift{0};
  glm::vec4 mask_rect{0};   // the sidecar's "mask" (uv): blue-dark paint there takes mask_tint
  glm::vec3 mask_tint{-1};  // a colour word's "mask"; x < 0: the paint as it is
  float outline = 0; // ps1_outline width in metres; 0 = no outline
  glm::vec3 outline_colour{1};
  GLuint blend_tex = 0; // second repeating texture, weighted by UV2.x
  float blend_strength = 0, blend_tile_ratio = 1;
};

struct View { // one picture: camera, target size and the record's environment
  glm::mat4 view{1}, proj{1};
  int w = 0, h = 0;
  glm::vec3 sky{0};     // sRGB
  glm::vec3 ambient{0}; // linear, energy applied
  glm::vec3 sun{0, 1, 0}; // unit vector towards the sun
  glm::vec3 fog{0};     // begin, end (0 = exponential), density (0 = no fog)
  bool snap_off = false; // no 320 x 240 vertex snap (the --sim pic top view)
  struct Omni { glm::vec3 at, colour; float range; }; // an OmniLight3D: colour linear x energy (attenuation 1)
  std::vector<Omni> lights; // at most 8, Compatibility's lights per object
};

void ps1_init();
void ps1_begin(const View& v);
// Tests render bounds against the current camera, including the PS1 vertex snap.
bool ps1_visible(const Bounds& bounds, const glm::mat4& model);
void ps1_draw(const Mesh& m, const Material& mat, const glm::mat4& model);
void ps1_end(); // the see-through panes, back to front after everything opaque
// ps1_voxel.gdshader (cull_back): a block sandbox chunk on its texture array; target = the looked-at block's lowest
// corner, crack 0..1 its mining progress, crack_layer the first crack picture.
void ps1_voxel(const Mesh& m, GLuint tex_array, const glm::mat4& model, glm::vec3 target, float crack, float crack_layer);

glm::vec3 srgb_to_linear(glm::vec3 c);
glm::vec3 hex_colour(const std::string& hex); // Godot Color("#rrggbb") -> sRGB 0..1
