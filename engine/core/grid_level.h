#pragma once
#include "world.h"
#include <array>
#include <optional>
#include <span>

struct EditGrid {
  glm::vec3 size{24, 8, 24};
  float step = 1;
};
EditGrid edit_grid(const nlohmann::json& record);
nlohmann::json grid_block(glm::vec3 centre, glm::vec3 size);
bool is_grid_block(const nlohmann::json& item);
bool grid_block_fits(const nlohmann::json& item, const EditGrid& grid);
nlohmann::json grid_map_blocks(const nlohmann::json& map);

struct BlockShape {
  glm::vec3 low{0}, high{0};
  std::vector<BlockTriangle> triangles;
  bool box = false;
};
BlockShape block_shape(const nlohmann::json& item);
std::optional<glm::vec4> block_cut_plane(int face, glm::vec2 a, glm::vec2 b);
bool block_ray(const BlockTriangle& triangle, glm::vec3 origin, glm::vec3 direction, float& time);
float block_prism_gap(const BlockCollider& block, glm::vec2 point);
std::span<const char* const> block_textures();
void build_grid_blocks(World& world, const nlohmann::json& items);
