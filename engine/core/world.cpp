#include "world.h"
#include "grid_level.h"
#include "log.h"
#include "gd.h"
#include <bit>
#include <filesystem>
#include <cmath>
#include <fstream>
#include <functional>
#include <glm/gtc/matrix_transform.hpp>
#include <map>
#include <mutex>
#include <set>
#define CGLTF_IMPLEMENTATION
#include <cgltf.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
using nlohmann::json;

// Chunks are made on the render thread while a prompt may be building on its own: the model caches are shared.
static std::recursive_mutex g_models;

json sidecar(const std::string& glb) {
  std::lock_guard lock(g_models);
  static std::map<std::string, json> cache;
  if (!cache.count(glb)) {
    std::string p = res_path(glb);
    cache[glb] = p.size() > 4 ? read_json(p.substr(0, p.size() - 4) + ".json") : json();
  }
  return cache[glb];
}

json read_json(const std::string& path) {
  std::ifstream f(path);
  json j = f ? json::parse(f, nullptr, false) : json();
  return j.is_discarded() ? json() : j;
}

glm::vec3 v3(const json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }

glm::mat4 node_local(const Node& n) {
  if (n.has_basis) return glm::translate(glm::mat4(1), n.pos) * glm::mat4(n.basis);
  return glm::scale(glm::translate(glm::mat4(1), n.pos) * glm::mat4_cast(n.rot), n.scale);
}

static GLuint image_texture(const uint8_t* bytes, int size, const char* what) {
  int w, h, c;
  uint8_t* px = stbi_load_from_memory(bytes, size, &w, &h, &c, 4);
  if (!px) { log_line("cannot read picture %s", what); return 0; }
  GLuint t = texture_create(px, w, h);
  stbi_image_free(px);
  return t;
}

GLuint texture_file(const std::string& path) {
  static std::map<std::string, GLuint> cache;
  if (!cache.count(path)) {
    std::ifstream f(path, std::ios::binary);
    std::string bytes((std::istreambuf_iterator<char>(f)), {});
    cache[path] = image_texture((const uint8_t*)bytes.data(), (int)bytes.size(), path.c_str());
  }
  return cache[path];
}

Model model_read(const std::string& path) {
  Model m;
  cgltf_options opt{};
  cgltf_data* d = nullptr;
  if (cgltf_parse_file(&opt, path.c_str(), &d) != cgltf_result_success ||
      cgltf_load_buffers(&opt, d, path.c_str()) != cgltf_result_success || !d->scenes_count) {
    log_line("cannot load %s", path.c_str());
    if (d) cgltf_free(d);
    return m;
  }
  std::map<cgltf_image*, GLuint> images;
  std::map<const cgltf_node*, int> index;
  std::vector<std::pair<int, const cgltf_skin*>> skins;
  std::function<void(cgltf_node*, int)> add = [&](cgltf_node* n, int parent) {
    Node out{n->name ? n->name : "", parent, glm::vec3(0), glm::vec3(1), glm::quat(1, 0, 0, 0)};
    if (n->has_matrix) log_line("%s: node %s has a matrix, not TRS (not read)", path.c_str(), out.name.c_str());
    if (n->has_translation) out.pos = {n->translation[0], n->translation[1], n->translation[2]};
    if (n->has_rotation) out.rot = glm::quat(n->rotation[3], n->rotation[0], n->rotation[1], n->rotation[2]);
    if (n->has_scale) out.scale = {n->scale[0], n->scale[1], n->scale[2]};
    if (n->mesh) { // all primitives in one mesh: the part has one material (Godot's material_override)
      std::vector<Vertex> v;
      std::vector<uint32_t> idx;
      std::vector<glm::uvec4> sj;
      std::vector<glm::vec4> sw;
      for (size_t p = 0; p < n->mesh->primitives_count; p++) {
        cgltf_primitive& pr = n->mesh->primitives[p];
        uint32_t base = (uint32_t)v.size();
        for (size_t a = 0; a < pr.attributes_count; a++) {
          cgltf_attribute& at = pr.attributes[a];
          if (v.size() < base + at.data->count) v.resize(base + at.data->count);
          const bool skinning = n->skin && at.index == 0 && (at.type == cgltf_attribute_type_joints || at.type == cgltf_attribute_type_weights);
          if (skinning) sj.resize(v.size(), glm::uvec4(0)), sw.resize(v.size(), glm::vec4(0));
          for (size_t i = 0; i < at.data->count; i++) {
            Vertex& x = v[base + i];
            if (at.type == cgltf_attribute_type_position) cgltf_accessor_read_float(at.data, i, &x.pos.x, 3);
            if (at.type == cgltf_attribute_type_normal) cgltf_accessor_read_float(at.data, i, &x.nrm.x, 3);
            if (at.type == cgltf_attribute_type_texcoord && at.index == 0) cgltf_accessor_read_float(at.data, i, &x.uv.x, 2);
            if (skinning && at.type == cgltf_attribute_type_joints) {
              cgltf_uint u[4] = {0, 0, 0, 0};
              cgltf_accessor_read_uint(at.data, i, u, 4);
              sj[base + i] = glm::uvec4(u[0], u[1], u[2], u[3]);
            }
            if (skinning && at.type == cgltf_attribute_type_weights) cgltf_accessor_read_float(at.data, i, &sw[base + i].x, 4);
          }
        }
        size_t count = pr.indices ? pr.indices->count : v.size() - base;
        for (size_t i = 0; i < count; i++) idx.push_back(base + (uint32_t)(pr.indices ? cgltf_accessor_read_index(pr.indices, i) : i));
        if (p == 0) out.surface0 = v.size();
        cgltf_texture* t = pr.material ? pr.material->pbr_metallic_roughness.base_color_texture.texture : nullptr;
        if (p == 0 && t && t->image && t->image->buffer_view) {
          if (!images.count(t->image)) {
            cgltf_buffer_view* bv = t->image->buffer_view;
            images[t->image] = image_texture((const uint8_t*)bv->buffer->data + bv->offset, (int)bv->size, path.c_str());
          }
          out.mat.tex = images[t->image];
        }
      }
      out.mesh = mesh_create(v, idx);
      if (n->skin && !sj.empty() && !sw.empty()) {
        sj.resize(v.size(), glm::uvec4(0)), sw.resize(v.size(), glm::vec4(0));
        out.joints = std::move(sj), out.weights = std::move(sw);
      }
      out.verts = std::move(v), out.idx = std::move(idx);
    }
    m.nodes.push_back(out);
    int me = (int)m.nodes.size() - 1;
    index[n] = me;
    if (!m.nodes[me].joints.empty()) skins.push_back({me, n->skin});
    for (size_t i = 0; i < n->children_count; i++) add(n->children[i], me);
  };
  cgltf_scene* s = d->scene ? d->scene : d->scenes;
  for (size_t i = 0; i < s->nodes_count; i++) add(s->nodes[i], -1);
  for (const auto& [k, skin] : skins) {
    Node& nd = m.nodes[k];
    bool whole = skin->joints_count > 0;
    for (size_t j = 0; j < skin->joints_count && whole; j++) {
      auto it = index.find(skin->joints[j]);
      whole = it != index.end();
      glm::mat4 inverse(1);
      if (skin->inverse_bind_matrices) cgltf_accessor_read_float(skin->inverse_bind_matrices, j, &inverse[0][0], 16);
      nd.skin.push_back(whole ? it->second : -1);
      nd.inverse_bind.push_back(inverse);
    }
    if (!whole) {
      log_line("%s: skin of node %s names a joint outside the scene (drawn rigid)", path.c_str(), nd.name.c_str());
      nd.skin.clear(), nd.inverse_bind.clear(), nd.joints.clear(), nd.weights.clear();
    }
  }
  cgltf_free(d);
  return m;
}

// Both caches read a file outside the lock (a prompt building off the render thread may read many models; the render
// thread must never wait on that); the first one in keeps its copy.
const Model& model_cached(const std::string& path) {
  static std::map<std::string, Model> cache;
  {
    std::lock_guard lock(g_models);
    if (auto it = cache.find(path); it != cache.end()) return it->second;
  }
  Model m = model_read(path);
  std::lock_guard lock(g_models);
  return cache.emplace(path, std::move(m)).first->second;
}

const Model* load_glb(const std::string& res, const json& tints) {
  static std::map<std::string, Model> cache;
  std::string key = res + "|" + tints.dump();
  {
    std::lock_guard lock(g_models);
    if (auto it = cache.find(key); it != cache.end()) return &it->second;
  }
  std::string path = res_path(res);
  json side = read_json(path.substr(0, path.size() - 4) + ".json");
  json parts = side.is_object() ? side.value("parts", json::object()) : json::object();
  Model m = model_read(path);
  std::vector<glm::mat4> transforms;
  transforms.reserve(m.nodes.size());
  for (Node& n : m.nodes) { // _dress: each part its own colour on the model's grey paint
    transforms.push_back(n.parent < 0 ? node_local(n) : transforms[n.parent] * node_local(n));
    if (!n.mesh.count) continue;
    const Bounds& bounds = n.mesh.bounds;
    if (bounds.valid) {
      for (int corner = 0; corner < 8; ++corner) {
        const glm::vec4 point(corner & 1 ? bounds.high.x : bounds.low.x,
                              corner & 2 ? bounds.high.y : bounds.low.y,
                              corner & 4 ? bounds.high.z : bounds.low.z, 1);
        m.placed_bounds.include(glm::vec3(transforms.back() * point));
      }
    }
    std::string col = tints.is_object() && tints.contains(n.name) ? tints[n.name].get<std::string>() : parts.value(n.name, std::string("#bcbcbc"));
    if (!n.mat.tex) n.mat.tex = world_material().tex;
    n.mat.tint = hex_colour(col);
    n.mat.gain = 2; // greys are painted around 188/255 = 0.5 in linear light
    n.mat.glow = n.name.rfind("glow", 0) == 0 ? 1.0f : 0.0f;
  }
  std::lock_guard lock(g_models);
  return &cache.emplace(key, std::move(m)).first->second;
}

void model_draw(const Model& m, const glm::mat4& at, const std::map<int, glm::mat4>* local) {
  std::vector<glm::mat4> g(m.nodes.size());
  std::vector<char> shown(m.nodes.size());
  bool skinned = false;
  for (size_t i = 0; i < m.nodes.size(); i++) {
    const Node& n = m.nodes[i];
    auto o = local ? local->find((int)i) : decltype(local->end()){};
    g[i] = (n.parent < 0 ? at : g[n.parent]) * (local && o != local->end() ? o->second : node_local(n));
    shown[i] = n.visible && (n.parent < 0 || shown[n.parent]);
    if (!n.mesh.count || !shown[i]) continue;
    if (n.skin.empty()) ps1_draw(n.mesh, n.mat, g[i]);
    else skinned = true;
  }
  if (!skinned) return;
  static std::vector<Vertex> out;
  static std::vector<glm::mat4> joint;
  for (size_t i = 0; i < m.nodes.size(); i++) {
    const Node& n = m.nodes[i];
    if (n.skin.empty() || !n.mesh.count || !shown[i] || n.joints.size() != n.verts.size()) continue;
    joint.resize(n.skin.size());
    for (size_t k = 0; k < n.skin.size(); k++) joint[k] = g[n.skin[k]] * n.inverse_bind[k];
    out = n.verts;
    Mesh mesh = n.mesh;
    mesh.bounds = {};
    for (size_t v = 0; v < out.size(); v++) {
      const glm::uvec4 j = n.joints[v];
      const glm::vec4 w = n.weights[v];
      glm::mat4 blend(0);
      float total = 0;
      for (int c = 0; c < 4; c++)
        if (w[c] > 0 && j[c] < joint.size()) blend += w[c] * joint[j[c]], total += w[c];
      blend = total > 1e-6f ? blend * (1.0f / total) : at;
      out[v].pos = glm::vec3(blend * glm::vec4(out[v].pos, 1));
      const glm::vec3 normal = glm::mat3(blend) * out[v].nrm;
      out[v].nrm = glm::dot(normal, normal) > 1e-12f ? glm::normalize(normal) : out[v].nrm;
      mesh.bounds.include(out[v].pos);
    }
    if (mesh_update(n.mesh, out)) ps1_draw(mesh, n.mat, glm::mat4(1));
  }
}

void vertex_colour(uint8_t out[4], glm::vec3 c, float a) {
  float f[4] = {c.r, c.g, c.b, a};
  for (int i = 0; i < 4; i++) out[i] = (uint8_t)std::clamp(f[i] * 255.0f, 0.0f, 255.0f);
}

const Material& world_material() {
  static Material m;
  if (!m.tex) {
    GodotRng rng(3);
    uint8_t px[16 * 16 * 4];
    for (int y = 0; y < 16; y++)
      for (int x = 0; x < 16; x++) {
        double g = 0.735 + rng.range(-0.06f, 0.06f) - (y % 8 == 0 || x % 8 == 0 ? 0.05 : 0.0);
        uint8_t* p = &px[(y * 16 + x) * 4];
        p[0] = p[1] = p[2] = (uint8_t)std::clamp((float)g * 255.0, 0.0, 255.0), p[3] = 255;
      }
    m.tex = texture_create(px, 16, 16);
    m.gain = 2;
  }
  return m;
}

// Six quads written out by hand; uvs in metres so the grey texture tiles.
void box_add(std::vector<Vertex>& v, std::vector<uint32_t>& idx, glm::vec3 p, glm::vec3 s, const uint8_t col[4]) {
  for (int a = 0; a < 3; a++)
    for (float side : {-1.0f, 1.0f}) {
      glm::vec3 n(0), u(0);
      n[a] = side, u[(a + 1) % 3] = 1;
      glm::vec3 w = glm::cross(n, u), c[4] = {n - u - w, n + u - w, n + u + w, n - u + w};
      uint32_t base = (uint32_t)v.size();
      for (auto& k : c) {
        Vertex x{p + k * s * 0.5f, n};
        x.uv = {glm::dot(x.pos, u), glm::dot(x.pos, w)};
        std::copy(col, col + 4, x.col);
        v.push_back(x);
      }
      for (int i : {0, 1, 2, 0, 2, 3}) idx.push_back(base + i); // counter-clockwise from outside (Godot's list is the mirror)
    }
}

World world_build(const json& rec) {
  World w;
  std::vector<Vertex> v, gv;
  std::vector<uint32_t> idx, gidx;
  const auto items = rec.find("items");
  const json empty = json::array();
  const json& placed = items == rec.end() ? empty : *items;
  // "box_tex": {"floor" | "walls" | "trim": "res://...png", "tile_m": 3}: plain boxes drawn with the map's own sheets by their shape
  // (thin and low: floor; 2 m tall or more: walls; the rest: trim); uvs in world metres, so a sheet runs on across boxes
  const json box_tex = rec.value("box_tex", json::object());
  const float tile_m = box_tex.is_object() ? std::max(0.25f, box_tex.value("tile_m", 3.0f)) : 3.0f;
  const float thin_m = box_tex.is_object() ? box_tex.value("thin_m", 0.0f) : 0.0f, top_shade = box_tex.is_object() ? box_tex.value("top_shade", 1.0f) : 1.0f;
  const bool raised_floor = box_tex.is_object() && box_tex.value("raised_floor", false);
  const float wall_m = box_tex.is_object() ? box_tex.value("wall_m", 0.0f) : 0.0f;
  const std::string floor_sheet = box_tex.is_object() ? box_tex.value("floor", "") : "";
  std::set<std::string> kits;
  if (!floor_sheet.empty())
    for (const json& k : box_tex.value("as_floor", json::array())) if (k.is_string()) kits.insert(k.get<std::string>());
  // a sheet lit by a bright map (ambient + sun over 1) would wash out to white: its boxes are toned so full light is about 1
  const glm::vec3 amb0 = srgb_to_linear(hex_colour(rec.value("ambient", "#8a86a8"))) * 0.7f;
  const float tone = std::clamp(1.0f / (std::max({amb0.x, amb0.y, amb0.z}) + rec.value("sun_strength", 1.0f)), 0.4f, 1.0f);
  std::map<std::string, std::pair<std::vector<Vertex>, std::vector<uint32_t>>> sheets;
  for (const json& it : placed) {
    if (is_grid_block(it)) continue;
    glm::vec3 p = v3(it.value("p", json{0, 0, 0}));
    if (it.contains("glb")) {
      float scale = it.value("scale", 1.0f), yaw = glm::radians(it.value("yaw", 0.0f));
      if (const Model* m = load_glb(it["glb"], it.value("c", json::object())); !m->nodes.empty()) {
        glm::mat4 at = glm::rotate(glm::translate(glm::mat4(1), p), yaw, {0, 1, 0});
        json side = sidecar(it["glb"]);
        if (kits.count(it["glb"].get<std::string>()) && side.is_object() && side.value("size", json()).is_array()) {
          auto& [kv, ki] = sheets[floor_sheet];
          const glm::vec3 ks = v3(side["size"]) * scale;
          const json sl = side.value("slope", json());
          const float top = sl.is_object() ? sl.value("top", sl.value("rise", ks.y)) * scale : 0;
          uint8_t white[4];
          vertex_colour(white, glm::vec3(tone), 1);
          const size_t from = kv.size();
          box_add(kv, ki, glm::vec3(0, ks.y * 0.5f, 0), ks, white);
          const glm::mat3 r = glm::mat3(glm::rotate(glm::mat4(1), yaw, {0, 1, 0}));
          for (size_t k = from; k < kv.size(); k++) {
            Vertex& x = kv[k];
            if (top > 0 && x.pos.y > 0.01f) x.pos.y = top * (0.5f - x.pos.z / ks.z);
            if (top > 0 && x.nrm.y > 0.5f) x.nrm = glm::normalize(glm::vec3(0, ks.z, top));
            x.pos = p + r * x.pos, x.nrm = r * x.nrm;
            const glm::vec3 n = glm::abs(x.nrm);
            x.uv = (n.y >= n.x && n.y >= n.z ? glm::vec2(x.pos.z, x.pos.x) : n.x >= n.z ? glm::vec2(x.pos.y, x.pos.z) : glm::vec2(x.pos.x, x.pos.y)) / tile_m;
          }
        } else {
          w.items.push_back({m, glm::scale(at, glm::vec3(scale)), it["glb"], scale});
          w.items.back().c = it.value("c", json::object());
        }
        if (side.is_object() && side.value("solid", json()).is_array() && !it.value("ghost", 0)) {
          glm::vec3 size = v3(side["solid"]) * scale;
          w.solids.push_back({p + glm::vec3(0, size.y * 0.5f, 0), size, yaw});
          // "cap": the wall sheet's mean grey: a plain lid in the wall's own colour, so a wall seen from above is one
          // unbroken line (the model's top face samples a strip of its sheet and reads as dashes)
          if (const float cap = side.value("cap", 0.0f); cap > 0) {
            const json& c = it.value("c", json::object());
            const std::string body = c.is_object() && c.contains("body") ? c["body"].get<std::string>()
                                     : side.value("parts", json::object()).value("body", std::string("#bcbcbc"));
            uint8_t col[4];
            vertex_colour(col, hex_colour(body) * (cap / 0.735f), 1); // drawn on the grey world sheet (0.735)
            const size_t from = v.size();
            box_add(v, idx, p + glm::vec3(0, size.y + 0.02f, 0), {size.x + 0.02f, 0.04f, size.z + 0.04f}, col);
            const glm::mat3 r = glm::mat3(glm::rotate(glm::mat4(1), yaw, {0, 1, 0}));
            for (size_t k = from; k < v.size(); k++)
              v[k].pos = p + r * (v[k].pos - p), v[k].nrm = r * v[k].nrm, v[k].uv = {0.3f, 0.3f}; // one texel: no grid lines
          }
        }
        if (side.is_object() && !it.value("ghost", 0)) // several boxes ("at": centre, "size", both in the model's space): a corridor's walls, floor and roof
          for (const json& b : side.value("solid_boxes", json::array()))
            w.solids.push_back({p + glm::vec3(glm::rotate(glm::mat4(1), yaw, {0, 1, 0}) * glm::vec4(v3(b["at"]) * scale, 1)), v3(b["size"]) * scale, yaw});
        if (side.is_object() && side.value("slope", json()).is_object() && !it.value("ghost", 0)) {
          const json& sl = side["slope"];
          w.slopes.push_back({p, yaw, sl.value("width", 2.0f) * scale, sl.value("run", 2.0f) * scale, sl.value("top", sl.value("rise", 1.0f)) * scale});
        }
      }
      continue;
    }
    if (!it.contains("s")) continue; // gameplay-only items, such as an exit volume
    if (!it.value("ghost", 0)) w.solids.push_back({p, v3(it["s"]), 0});
    uint8_t col[4];
    vertex_colour(col, srgb_to_linear(hex_colour(it["c"])), it.value("glow", 0) ? 0.0f : 1.0f);
    const bool glass = it.value("glass", 0);
    if (const glm::vec3 sz = v3(it["s"]); !glass && box_tex.is_object() && !box_tex.empty() && !it.value("glow", 0)) {
      const float narrow = std::min(sz.x, sz.z);
      const char* role = sz.y >= 2 ? (narrow < thin_m ? "trim" : "walls") : (p.y + sz.y * 0.5f <= 0.3f && sz.y < 1) || (raised_floor && narrow >= 0.6f) ? "floor" : "trim";
      if (const std::string sheet = box_tex.value(role, ""); !sheet.empty()) {
        auto& [sv, si] = sheets[sheet];
        const size_t from = sv.size();
        uint8_t white[4];
        vertex_colour(white, glm::vec3(tone), 1);
        box_add(sv, si, p, sz, white);
        for (size_t k = from; k < sv.size(); k++) {
          sv[k].uv /= tile_m;
          if (top_shade < 1 && sz.y >= 2 && sv[k].nrm.y > 0.5f) vertex_colour(sv[k].col, glm::vec3(tone * top_shade), 1);
        }
        if (const std::string cap = wall_m > 0 && std::string(role) == "walls" ? box_tex.value(sz.y >= wall_m ? box_tex.value("top", "trim") : "floor", "") : ""; !cap.empty()) {
          auto& [cv, ci] = sheets[cap];
          const size_t c0 = cv.size();
          box_add(cv, ci, p + glm::vec3(0, sz.y * 0.5f + 0.01f, 0), {sz.x + 0.02f, 0.02f, sz.z + 0.02f}, white);
          for (size_t k = c0; k < cv.size(); k++) cv[k].uv /= tile_m;
        }
        continue;
      }
    }
    const size_t from = v.size();
    box_add(glass ? gv : v, glass ? gidx : idx, p, v3(it["s"]), col);
    if (!glass && v3(it["s"]).y >= 2)
      for (size_t k = from; k < v.size(); k++)
        if (v[k].nrm.y > 0.5f) v[k].uv = {0.3f, 0.3f}; // a wall's top is one plain line from above, no grid
  }
  if (!idx.empty()) w.boxes = mesh_create(v, idx);
  for (auto& [sheet, mesh] : sheets) { // loaded with the level (a free moment), not while drawing
    Material m = world_material();
    if (GLuint t = texture_file(res_path(sheet))) m.tex = t;
    w.grid_meshes.push_back({mesh_create(mesh.first, mesh.second), m});
  }
  if (!gidx.empty()) w.panes = mesh_create(gv, gidx);
  build_grid_blocks(w, placed);
  w.env.sky = hex_colour(rec.value("sky", "#1b1526"));
  w.env.ambient = srgb_to_linear(hex_colour(rec.value("ambient", "#8a86a8"))) * 0.7f;
  json sun = rec.value("sun", json{-45, 30});
  // DirectionalLight3D rotation_degrees (pitch, yaw, 0), Godot's YXZ order; it shines down its -z.
  glm::mat4 r = glm::rotate(glm::rotate(glm::mat4(1), glm::radians(sun[1].get<float>()), {0, 1, 0}),
                            glm::radians(sun[0].get<float>()), {1, 0, 0});
  w.env.sun = glm::vec3(r * glm::vec4(0, 0, 1, 0)) * rec.value("sun_strength", 1.0f);
  if (rec.contains("fog") || rec.contains("fog_range")) {
    w.env.fog.z = rec.value("fog", 1.0f);
    if (rec.contains("fog_range")) w.env.fog.x = rec["fog_range"][0], w.env.fog.y = rec["fog_range"][1];
  }
  return w;
}

void world_free(World& w) {
  if (w.boxes.count) mesh_free(w.boxes);
  if (w.panes.count) mesh_free(w.panes);
  for (auto& [mesh, material] : w.grid_meshes) mesh_free(mesh);
  w = World{};
}

void placed_draw(const Placed& p) {
  if (!p.visible) return;
  if (!p.local.empty()) model_draw(*p.model, p.at, &p.local);
  else if (ps1_visible(p.model->placed_bounds, p.at)) model_draw(*p.model, p.at);
}

void world_draw(const World& w) {
  const glm::mat4 identity(1);
  if (w.boxes.count && ps1_visible(w.boxes.bounds, identity)) ps1_draw(w.boxes, world_material(), identity);
  for (const auto& [mesh, material] : w.grid_meshes)
    if (material.outline > 0 || ps1_visible(mesh.bounds, identity)) ps1_draw(mesh, material, identity);
  for (const Placed& p : w.items) placed_draw(p);
  if (w.panes.count) {
    static const Material pane = [] { Material m; m.glass = true; return m; }();
    ps1_draw(w.panes, pane, identity); // queued, drawn blended at ps1_end
  }
  for (const Effect& f : w.fx) fx_draw(f.name, f.at, f.t);
}

float slope_floor(const Slope& s, float x, float z) {
  float c = cosf(s.yaw), sn = sinf(s.yaw), dx = x - s.p.x, dz = z - s.p.z;
  float lx = dx * c - dz * sn, lz = dx * sn + dz * c; // into the ramp's own space (turned back by its yaw)
  if (fabsf(lx) > s.width * 0.5f || fabsf(lz) > s.run * 0.5f) return -1e9f;
  return s.p.y + s.top * (s.run * 0.5f - lz) / s.run;
}

struct FxModel { const Model* m; float life, from, to, rise; };
static std::mutex g_fx; // preloaded on a build thread, read while drawing
static std::map<std::string, FxModel> g_fx_models;

void fx_preload() {
  namespace fs = std::filesystem;
  std::error_code e;
  for (fs::directory_iterator d(res_path("res://assets/effects"), e), end; !e && d != end; d.increment(e)) {
    std::string n = d->path().filename().string(), glb = "res://assets/effects/" + n + "/" + n + ".glb";
    {
      std::lock_guard lock(g_fx);
      if (g_fx_models.count(n)) continue;
    }
    if (!fs::exists(res_path(glb))) continue;
    const Model* m = load_glb(glb, json::object());
    if (m->nodes.empty()) continue;
    json side = sidecar(glb), f = side.is_object() ? side.value("fx", json::object()) : json::object(), sc = f.value("scale", json{1, 1});
    std::lock_guard lock(g_fx);
    g_fx_models[n] = {m, f.value("life", 0.35f), sc[0].get<float>(), sc[1].get<float>(), f.value("rise", 0.0f)};
  }
}

static const FxModel* fx_model(const std::string& name) {
  std::lock_guard lock(g_fx);
  auto it = g_fx_models.find(name);
  return it == g_fx_models.end() ? nullptr : &it->second;
}

bool fx_spawn(World& w, const std::string& name, glm::vec3 at) {
  if (!fx_model(name)) return false;
  w.fx.push_back({name, at});
  return true;
}

void fx_step(World& w, double dt) {
  std::erase_if(w.fx, [&](Effect& f) { const FxModel* m = fx_model(f.name); return (f.t += dt) > (m ? m->life : 0); });
}

bool fx_draw(const std::string& name, glm::vec3 at, double t) {
  const FxModel* m = fx_model(name);
  if (!m) return false;
  float k = std::clamp((float)t / std::max(m->life, 1e-3f), 0.0f, 1.0f);
  model_draw(*m->m, glm::scale(glm::translate(glm::mat4(1), at + glm::vec3(0, m->rise * k, 0)), glm::vec3(m->from + (m->to - m->from) * k)));
  return true;
}

GodotRng::GodotRng(uint64_t seed) { // pcg32_srandom_r(seed, Godot's default stream)
  next();
  state += seed;
  next();
}

uint32_t GodotRng::next() {
  uint64_t old = state;
  state = old * 6364136223846793005ULL + inc;
  uint32_t xs = uint32_t(((old >> 18u) ^ old) >> 27u), rot = uint32_t(old >> 59u);
  return (xs >> rot) | (xs << ((0u - rot) & 31));
}

float GodotRng::randf() { // RandomPCG::randf: a second draw gives the bits, the first the exponent
  uint32_t e = next();
  if (!e) return 0;
  return ldexpf((float)(next() | 0x80000001u), -32 - std::countl_zero(e));
}

double GodotRng::randd() { // RandomPCG::randd: the exponent from one draw, 64 bits of significand from two more
  uint32_t e = next();
  if (!e) return 0;
  uint64_t hi = next();
  uint64_t significand = (hi << 32) | next() | 0x8000000000000001ULL;
  return ldexp((double)significand, -64 - std::countl_zero(e));
}

int GodotRng::range(int from, int to) {
  if (from == to) return from;
  uint32_t bound = uint32_t(std::abs(from - to)) + 1u, threshold = (0u - bound) % bound;
  for (;;)
    if (uint32_t r = next(); r >= threshold) return int(r % bound) + std::min(from, to);
}

static uint32_t murmur(uint32_t in, uint32_t seed) {
  in *= 0xcc9e2d51, in = (in << 15) | (in >> 17), in *= 0x1b873593;
  seed ^= in, seed = (seed << 13) | (seed >> 19);
  return seed * 5 + 0xe6546b64;
}

uint32_t godot_hash(std::initializer_list<int64_t> ints, const char* tail) {
  uint32_t h = murmur(28, 0x7F07C65); // Variant::ARRAY, HASH_MURMUR3_SEED
  for (int64_t i : ints) {
    uint64_t v = (uint64_t)i; // hash_one_uint64
    v = (~v) + (v << 18), v ^= v >> 31, v *= 21, v ^= v >> 11, v += v << 6, v ^= v >> 22;
    h = murmur((uint32_t)v, h);
  }
  if (tail) h = murmur(gd_hash(tail), h); // a String element hashes as String.hash()
  h ^= h >> 16, h *= 0x85ebca6b, h ^= h >> 13, h *= 0xc2b2ae35, h ^= h >> 16;
  return h;
}

static uint32_t fmix(uint32_t h) { h ^= h >> 16, h *= 0x85ebca6b, h ^= h >> 13, h *= 0xc2b2ae35, h ^= h >> 16; return h; }

uint32_t godot_hash_cell(int x, int y, int z, int64_t i) { // hash([Vector3i(x, y, z), i])
  uint32_t h = murmur(28, 0x7F07C65);
  h = murmur(fmix(murmur((uint32_t)z, murmur((uint32_t)y, murmur((uint32_t)x, 0x7F07C65)))), h); // Variant VECTOR3I
  uint64_t v = (uint64_t)i;
  v = (~v) + (v << 18), v ^= v >> 31, v *= 21, v ^= v >> 11, v += v << 6, v ^= v >> 22;
  return fmix(murmur((uint32_t)v, h));
}
