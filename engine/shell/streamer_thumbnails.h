#pragma once

#include "actor.h"
#include "gd.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <string_view>

// Render the donor part itself, or the complete outfit for a body or saved preset.
inline GLuint render_streamer_thumbnail(const Json& record, std::string_view slot, int size) {
  using nlohmann::json;
  Actor actor;
  if (!actor.setup(record.value("actor", ""), json_get(record, "tints", Json::object()),
                   json_get(record, "swap", Json::object()))) return 0;
  const Model& model = actor.model;
  std::vector<int> headwear = actor.head_extras();
  auto part = [&](const char* name) {
    auto it = actor.parts.find(name);
    return it != actor.parts.end() ? it->second : -1;
  };
  int head = part("head"), hair = part("hair");
  if (slot == "hair" && hair < 0) slot = "head"; // a shaved donor has no separate hair mesh
  struct Piece {
    glm::mat4 pose{1};
    bool selected = false;
    bool visible = false;
  };
  std::vector<Piece> pieces(model.nodes.size());
  glm::vec3 direction = glm::normalize(glm::vec3(slot == "glasses" ? 0.14f : 0.34f, slot == "hat" ? 0.34f : 0.13f, 1.0f));
  glm::mat4 camera = glm::lookAt(glm::vec3(0), -direction, glm::vec3(0, 1, 0));
  glm::vec3 low(1e9f), high(-1e9f);
  glm::mat4 scale(1);
  Json growth = json_get(json_get(record, "swap"), "scale");
  if (slot.empty() && growth.is_array() && growth.size() == 3) scale = glm::scale(scale, v3(growth));
  for (int i = 0; i < (int)model.nodes.size(); ++i) {
    const Node& node = model.nodes[i];
    const Piece* parent = node.parent >= 0 ? &pieces[node.parent] : nullptr;
    Piece& piece = pieces[i];
    piece.pose = (parent ? parent->pose : scale) * node_local(node);
    piece.visible = node.visible && (!parent || parent->visible);
    bool hat = std::find(headwear.begin(), headwear.end(), i) != headwear.end();
    bool child = parent && parent->selected;
    if (slot.empty()) piece.selected = piece.visible;
    else if (slot == "head") piece.selected = i == head || (child && !hat && i != hair);
    else if (slot == "hair") piece.selected = i == hair || child;
    else if (slot == "hat") piece.selected = hat || child;
    else if (slot == "glasses") piece.selected = node.name.starts_with("glasses") || child;
    else if (slot == "acc") piece.selected = node.name.starts_with("acc_") || child;
    if (!piece.selected || !node.mesh.count) continue;
    glm::mat4 from_model = camera * piece.pose;
    for (const Vertex& v : node.verts) {
      glm::vec3 p = from_model * glm::vec4(v.pos, 1);
      low = glm::min(low, p);
      high = glm::max(high, p);
    }
  }
  if (low.x > high.x) return 0;

  float half = std::max({high.x - low.x, high.y - low.y, 0.001f}) * 0.59f;
  glm::vec3 centre = (low + high) * 0.5f;
  float distance = (high.z - low.z) + half * 4;
  View view;
  view.view = glm::translate(glm::mat4(1), -centre - glm::vec3(0, 0, distance)) * camera;
  view.proj = glm::ortho(-half, half, -half, half, half * 0.1f, distance * 2);
  view.w = view.h = size;
  view.sky = slot == "glasses" ? glm::vec3(0.43f, 0.47f, 0.53f) : glm::vec3(0.22f, 0.25f, 0.30f);
  view.ambient = glm::vec3(0.64f);
  view.sun = glm::normalize(glm::vec3(-0.38f, 0.72f, 0.55f));
  view.snap_off = true;

  GLint framebuffer, viewport[4];
  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &framebuffer);
  glGetIntegerv(GL_VIEWPORT, viewport);
  Target target = target_create(size, size);
  glViewport(0, 0, size, size);
  ps1_begin(view);
  for (size_t i = 0; i < pieces.size(); ++i)
    if (pieces[i].selected && model.nodes[i].mesh.count)
      ps1_draw(model.nodes[i].mesh, model.nodes[i].mat, pieces[i].pose);
  ps1_end();
  glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
  glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
  glDeleteFramebuffers(1, &target.fbo);
  glDeleteRenderbuffers(1, &target.depth);
  return target.tex;
}
