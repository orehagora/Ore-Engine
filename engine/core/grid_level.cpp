#include "grid_level.h"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <limits>
#include <tuple>

using nlohmann::json;

namespace {
constexpr float epsilon = 0.000001f;
constexpr int max_cuts = 32;
constexpr const char* textures[] = {
    "asphalt", "brick", "cobblestone", "concrete", "dirt", "flagstone", "grass",
    "gravel", "metal_plate", "plaster", "rock_face", "sand", "wood_planks"};
using BlockFace = std::vector<glm::vec3>;
using Polygons = std::vector<BlockFace>;

float number(const json& value, float fallback) {
  if (!value.is_number()) return fallback;
  float result = value.get<float>();
  return std::isfinite(result) ? result : fallback;
}
glm::vec3 vector(const json& value, glm::vec3 fallback) {
  if (!value.is_array() || value.size() != 3) return fallback;
  return {number(value[0], fallback.x), number(value[1], fallback.y), number(value[2], fallback.z)};
}

void unique_point(BlockFace& points, glm::vec3 point) {
  if (std::none_of(points.begin(), points.end(), [&](glm::vec3 other) { return glm::length(point - other) < epsilon; }))
    points.push_back(point);
}

// Each cut keeps dot(normal, point) <= offset and seals the newly exposed face.
void clip(Polygons& polygons, glm::vec3 normal, float offset) {
  BlockFace cap;
  bool removed = false;
  for (BlockFace& face : polygons) {
    BlockFace kept;
    if (face.empty()) continue;
    glm::vec3 a = face.back();
    float da = glm::dot(normal, a) - offset;
    for (glm::vec3 b : face) {
      float db = glm::dot(normal, b) - offset;
      if ((da > epsilon) != (db > epsilon)) {
        glm::vec3 edge = glm::mix(a, b, std::clamp(da / (da - db), 0.0f, 1.0f));
        unique_point(kept, edge);
        unique_point(cap, edge);
      }
      if (db <= epsilon) unique_point(kept, b);
      else removed = true;
      a = b;
      da = db;
    }
    face = std::move(kept);
  }
  std::erase_if(polygons, [](const BlockFace& face) { return face.size() < 3; });
  if (!removed || polygons.empty() || cap.size() < 3) return;
  glm::vec3 centre(0);
  for (glm::vec3 p : cap) centre += p;
  centre /= float(cap.size());
  glm::vec3 u = glm::normalize(glm::cross(normal, fabsf(normal.y) < 0.9f ? glm::vec3(0, 1, 0) : glm::vec3(1, 0, 0)));
  glm::vec3 v = glm::cross(normal, u);
  auto angle = [&](glm::vec3 p) { return atan2f(glm::dot(p - centre, v), glm::dot(p - centre, u)); };
  std::sort(cap.begin(), cap.end(), [&](glm::vec3 a, glm::vec3 b) { return angle(a) < angle(b); });
  polygons.push_back(std::move(cap));
}

// The X/Z diagonal splits the cube into two wedges. Within either wedge the four
// upper and lower heights interpolate on planes, including along cut edges.
float height(const std::array<float, 8>& h, int base, glm::vec3 p) {
  if (p.x >= p.z) return h[base] * (1 - p.x) + h[base + 1] * (p.x - p.z) + h[base + 3] * p.z;
  return h[base] * (1 - p.z) + h[base + 2] * (p.z - p.x) + h[base + 3] * p.x;
}

std::pair<GLuint, float> texture(const std::string& id) {
  if (std::find(std::begin(textures), std::end(textures), id) == std::end(textures)) return {world_material().tex, 1};
  std::string path = "res://assets/textures/" + id;
  static std::map<std::string, float> tiles;
  auto [it, inserted] = tiles.try_emplace(id, 1);
  if (inserted) {
    json data = read_json(res_path(path + ".json"));
    if (data.is_object()) it->second = std::max(0.01f, number(data.value("tile_m", json()), 1));
  }
  GLuint result = texture_file(res_path(path + ".png"));
  return {result ? result : world_material().tex, it->second};
}
}

EditGrid edit_grid(const json& record) {
  EditGrid grid;
  json data = record.value("edit_grid", json::object());
  if (!data.is_object()) return grid;
  grid.size = glm::clamp(vector(data.value("size", json()), grid.size), glm::vec3(0.25f), glm::vec3(512));
  grid.step = std::clamp(number(data.value("step", json()), grid.step), 0.05f, 32.0f);
  return grid;
}

json grid_block(glm::vec3 p, glm::vec3 s) {
  return {{"block", true}, {"p", {p.x, p.y, p.z}}, {"s", {s.x, s.y, s.z}},
          {"texture", "concrete"}, {"texture_b", "metal_plate"}, {"blend", 0.0f}, {"gradient_axis", 1}};
}

bool is_grid_block(const json& item) {
  return item.is_object() && item.contains("block") && item["block"] == true;
}

bool grid_block_fits(const json& item, const EditGrid& grid) {
  BlockShape shape = block_shape(item);
  if (shape.triangles.empty()) return false;
  return glm::all(glm::greaterThanEqual(shape.low, glm::vec3(-0.001f))) &&
         glm::all(glm::lessThanEqual(shape.high, grid.size + glm::vec3(0.001f)));
}

json grid_map_blocks(const json& map) {
  const int version = map.at("version").get<int>();
  const int columns = map.at("columns").get<int>(), rows = map.at("rows").get<int>();
  const double step = map.at("cell_m").get<double>();
  const json& floors = map.at("floors");
  if ((version != 1 && version != 2) || columns < 1 || rows < 1 || columns > 128 || rows > 128 ||
      !(step >= 0.05 && step <= 32) || columns * step > 512 || rows * step > 512 ||
      !floors.is_array() || floors.empty() || floors.size() > 12)
    throw std::runtime_error("Grid map must fit a 512 m Ore grid with 0.05–32 m cells.");

  constexpr float thickness = 0.25f;
  float y = 0;
  json items = json::array();
  for (size_t index = 0; index < floors.size(); ++index) {
    const json& floor = floors.at(index);
    const double gap = floor.at("gap_m").get<double>();
    if ((index == 0 ? gap != 0 : !(gap >= 0.001 && gap <= 512)) || y + gap + thickness > 512)
      throw std::runtime_error("Floor elevations must fit inside the 512 m grid.");
    y += float(gap);
    const auto& cells = floor.at("cells");
    if (!cells.is_array() || cells.size() > size_t(columns * rows))
      throw std::runtime_error("Invalid grid-map cell list.");
    for (const json& cell : cells) {
      if (!cell.is_array() || cell.size() < 2 || cell.size() > 3 || !cell[0].is_number_integer() || !cell[1].is_number_integer())
        throw std::runtime_error("Invalid grid-map cell.");
      int x = cell[0], z = cell[1];
      if (x < 0 || z < 0 || x >= columns || z >= rows) throw std::runtime_error("Grid-map cell is outside the grid.");
      json block = grid_block({float((x + 0.5) * step), y + thickness * 0.5f, float((z + 0.5) * step)},
                             {float(step), thickness, float(step)});
      block["label"] = floor.at("name");
      if (cell.size() == 2) {
        items.push_back(std::move(block));
        continue;
      }
      const json& shape = cell[2];
      auto add_polygon = [&](const json& polygon) {
        if (!polygon.is_array() || polygon.size() < 3 || polygon.size() > max_cuts + 4)
          throw std::runtime_error("Invalid contour piece.");
        std::vector<glm::dvec2> points;
        for (const auto& point : polygon) {
          if (!point.is_array() || point.size() != 2) throw std::runtime_error("Invalid contour point.");
          glm::dvec2 p(point[0].get<double>(), point[1].get<double>());
          if (!(p.x >= 0 && p.x <= 1 && p.y >= 0 && p.y <= 1))
            throw std::runtime_error("Contour point is outside its cell.");
          if (points.empty() || glm::distance(points.back(), p) > 4 * epsilon) points.push_back(p);
        }
        if (points.size() > 1 && glm::distance(points.front(), points.back()) <= 4 * epsilon) points.pop_back();
        double area = 0;
        for (size_t k = 0; k < points.size(); ++k) {
          glm::dvec2 a = points[k], b = points[(k + 1) % points.size()];
          area += a.x * b.y - a.y * b.x;
        }
        if (area < 0) std::reverse(points.begin(), points.end());
        if (fabs(area) < 2e-8) throw std::runtime_error("Empty contour piece.");
        json cuts = json::array();
        for (size_t k = 0; k < points.size(); ++k) {
          glm::dvec2 a = points[k], d = points[(k + 1) % points.size()] - a;
          if (glm::length(d) < 1e-8) continue;
          glm::dvec2 outward = glm::normalize(glm::dvec2(d.y, -d.x));
          double offset = glm::dot(outward, a);
          if (std::any_of(points.begin(), points.end(), [&](glm::dvec2 p) { return glm::dot(outward, p) > offset + 1e-6; }))
            throw std::runtime_error("Contour pieces must be convex.");
          if (offset < std::max(0.0, outward.x) + std::max(0.0, outward.y) - 1e-8)
            cuts.push_back({outward.x, 0, outward.y, offset});
        }
        if (cuts.size() > max_cuts) throw std::runtime_error("A contour piece has too many edges for Ore.");
        json part = block;
        if (!cuts.empty()) part["cuts"] = std::move(cuts);
        if (block_shape(part).triangles.empty()) throw std::runtime_error("A contour piece is too small for Ore.");
        items.push_back(std::move(part));
      };
      if (shape.is_object()) {
        const json& parts = shape.at("parts");
        if (!parts.is_array() || parts.empty()) throw std::runtime_error("Invalid contour pieces.");
        for (const auto& polygon : parts) add_polygon(polygon);
      } else add_polygon(shape);
    }
  }
  return {{"edit_grid", {{"size", {columns * step, std::max(1.0f, y + thickness), rows * step}}, {"step", step}}},
          {"items", std::move(items)}};
}

std::optional<glm::vec4> block_cut_plane(int face, glm::vec2 a, glm::vec2 b) {
  if (face < 0 || face > 5 || glm::length(b - a) < epsilon) return std::nullopt;
  int axis = face / 2;
  int u = (axis + (face % 2 == 0 ? 2 : 1)) % 3;
  int v = (axis + (face % 2 == 0 ? 1 : 2)) % 3;
  glm::vec3 normal(0);
  normal[u] = b.y - a.y;
  normal[v] = a.x - b.x;
  normal = glm::normalize(normal);
  return glm::vec4(normal, a.x * normal[u] + a.y * normal[v]);
}

BlockShape block_shape(const json& item) {
  BlockShape result;
  glm::vec3 centre = vector(item.value("p", json()), glm::vec3(0));
  glm::vec3 size = vector(item.value("s", json()), glm::vec3(1));
  if (glm::any(glm::lessThanEqual(size, glm::vec3(epsilon)))) return result;
  std::array<float, 8> h{0, 0, 0, 0, 1, 1, 1, 1};
  json heights = item.value("heights", json());
  if (heights.is_array() && heights.size() == h.size())
    for (int i = 0; i < 4; i++) {
      h[i] = std::clamp(number(heights[i], 0), 0.0f, 0.99f);
      h[i + 4] = std::clamp(number(heights[i + 4], 1), h[i] + 0.01f, 1.0f);
    }
  Polygons faces;
  for (int axis = 0; axis < 3; axis++)
    for (float side : {-1.0f, 1.0f}) {
      glm::vec3 n(0), u(0);
      n[axis] = side;
      u[(axis + 1) % 3] = 1;
      glm::vec3 v = glm::cross(n, u);
      faces.push_back({(1.0f + n - u - v) * 0.5f, (1.0f + n + u - v) * 0.5f,
                       (1.0f + n + u + v) * 0.5f, (1.0f + n - u + v) * 0.5f});
    }
  json cuts = item.value("cuts", json());
  if (cuts.is_array())
    for (size_t i = 0; i < std::min<size_t>(cuts.size(), max_cuts); i++) {
      const auto& row = cuts[i];
      if (!row.is_array() || row.size() != 4) continue;
      glm::vec3 normal(number(row[0], 0), number(row[1], 0), number(row[2], 0));
      float length = glm::length(normal);
      if (length > epsilon) clip(faces, normal / length, number(row[3], 0) / length);
    }

  float yaw = glm::radians(number(item.value("yaw", json()), 0));
  glm::mat3 rotation(glm::rotate(glm::mat4(1), yaw, {0, 1, 0}));
  bool flat = h == std::array<float, 8>{0, 0, 0, 0, 1, 1, 1, 1};
  result.box = flat && cuts.empty();
  glm::vec3 low(std::numeric_limits<float>::max()), high(-std::numeric_limits<float>::max());
  for (const BlockFace& face : faces) {
    const glm::vec3 diagonal(1, 0, -1);
    bool split = !flat &&
        std::any_of(face.begin(), face.end(), [&](glm::vec3 p) { return glm::dot(diagonal, p) < -epsilon; }) &&
        std::any_of(face.begin(), face.end(), [&](glm::vec3 p) { return glm::dot(diagonal, p) > epsilon; });
    for (int part = 0; part < (split ? 2 : 1); part++) {
      Polygons clipped{face};
      if (split) clip(clipped, part == 0 ? diagonal : -diagonal, 0);
      if (clipped.empty()) continue;
      BlockFace points = std::move(clipped.front());
      for (glm::vec3& p : points) {
        p.y = glm::mix(height(h, 0, p), height(h, 4, p), p.y);
        p = centre + rotation * ((p - 0.5f) * size);
        low = glm::min(low, p);
        high = glm::max(high, p);
      }
      for (size_t i = 1; i + 1 < points.size(); i++) {
        glm::vec3 normal = glm::cross(points[i] - points[0], points[i + 1] - points[0]);
        float length = glm::length(normal);
        if (length > epsilon * epsilon)
          result.triangles.push_back({{points[0], points[i], points[i + 1]}, normal / length});
      }
    }
  }
  double volume = 0;
  for (const auto& [points, normal] : result.triangles) {
    glm::dvec3 a = points[0] - centre, b = points[1] - centre, c = points[2] - centre;
    volume += glm::dot(a, glm::cross(b, c));
  }
  if (volume <= 1.e-8 * size.x * size.y * size.z) return {};
  result.low = low;
  result.high = high;
  return result;
}

bool block_ray(const BlockTriangle& triangle, glm::vec3 o, glm::vec3 d, float& time) {
  const auto& [a, b, c] = triangle.points;
  float divisor = glm::dot(triangle.normal, d);
  if (fabsf(divisor) < epsilon) return false;
  float t = glm::dot(triangle.normal, a - o) / divisor;
  if (t < -epsilon || t >= time) return false;
  glm::vec3 p = o + d * t;
  for (int i = 0; i < 3; i++) {
    glm::vec3 start = triangle.points[i], end = triangle.points[(i + 1) % 3];
    if (glm::dot(glm::cross(end - start, p - start), triangle.normal) < -epsilon * glm::length(end - start))
      return false;
  }
  time = std::max(0.0f, t);
  return true;
}

// A level with vertical cuts has the same convex footprint at every height.
// Keep its side edges for the arena's cylinder and point collision queries.
static std::vector<BlockPrismSide> prism_sides(const BlockShape& shape) {
  constexpr float tolerance = 0.00001f;
  std::vector<BlockPrismSide> sides;
  for (const auto& face : shape.triangles) {
    const float y = std::abs(face.normal.y);
    if (y > 1.0f - tolerance) continue;
    if (y > tolerance) return {};
    for (int i = 0; i < 3; ++i) {
      const auto a = face.points[i], b = face.points[(i + 1) % 3];
      if (std::abs(a.y - shape.low.y) > tolerance || std::abs(b.y - shape.low.y) > tolerance) continue;
      const glm::vec2 start(a.x, a.z), end(b.x, b.z);
      if (glm::length(end - start) > tolerance)
        sides.push_back({start, end, glm::normalize(glm::vec2(face.normal.x, face.normal.z))});
    }
  }
  return sides;
}

float block_prism_gap(const BlockCollider& block, glm::vec2 point) {
  float closest = std::numeric_limits<float>::infinity();
  bool inside = !block.prism_sides.empty();
  for (const auto& side : block.prism_sides) {
    const glm::vec2 offset = point - side.start, edge = side.end - side.start;
    inside &= glm::dot(offset, side.outward) <= epsilon;
    const float along = std::clamp(glm::dot(offset, edge) / glm::dot(edge, edge), 0.0f, 1.0f);
    const glm::vec2 gap = offset - along * edge;
    closest = std::min(closest, glm::dot(gap, gap));
  }
  return inside ? 0 : std::sqrt(closest);
}

std::span<const char* const> block_textures() { return textures; }

void build_grid_blocks(World& world, const json& items) {
  struct Batch { std::vector<Vertex> vertices; std::vector<uint32_t> indices; };
  std::map<std::tuple<std::string, std::string, float>, Batch> batches;
  for (const auto& item : items) {
    if (!is_grid_block(item)) continue;
    BlockShape shape = block_shape(item);
    if (shape.triangles.empty()) continue;
    std::string first = item.value("texture", "concrete"), second = item.value("texture_b", "metal_plate");
    float strength = std::clamp(number(item.value("blend", json()), 0), 0.0f, 1.0f);
    auto& batch = batches[{first, strength > 0 ? second : "", strength}];
    int axis = std::clamp(item.value("gradient_axis", 1), 0, 2);
    bool reverse = item.value("gradient_reverse", false);
    float tile = texture(first).second;
    glm::vec3 tint = hex_colour(item.value("c", "#ffffff"));
    for (const BlockTriangle& triangle : shape.triangles) {
      glm::vec3 n = glm::abs(triangle.normal);
      int side = n.y >= n.x && n.y >= n.z ? 1 : n.x >= n.z ? 0 : 2;
      for (glm::vec3 p : triangle.points) {
        Vertex vertex{p, triangle.normal, glm::vec2(p[(side + 1) % 3], p[(side + 2) % 3]) / tile};
        vertex_colour(vertex.col, tint, 1);
        float factor = (p[axis] - shape.low[axis]) / std::max(epsilon, shape.high[axis] - shape.low[axis]);
        vertex.uv2.x = reverse ? 1 - factor : factor;
        batch.indices.push_back((uint32_t)batch.vertices.size());
        batch.vertices.push_back(vertex);
      }
    }
    if (item.value("ghost", 0)) continue;
    if (shape.box) world.solids.push_back({vector(item["p"], glm::vec3(0)), vector(item["s"], glm::vec3(1)),
                                          glm::radians(number(item.value("yaw", json()), 0))});
    else {
      auto sides = prism_sides(shape);
      world.grid_colliders.push_back({shape.low, shape.high, std::move(shape.triangles), std::move(sides)});
    }
  }
  for (auto& [key, batch] : batches) {
    const auto& [first, second, strength] = key;
    auto [tex, tile] = texture(first);
    Material material;
    material.tex = tex;
    if (strength > 0) {
      auto [blend, blend_tile] = texture(second);
      material.blend_tex = blend;
      material.blend_strength = strength;
      material.blend_tile_ratio = tile / blend_tile;
    }
    world.grid_meshes.push_back({mesh_create(batch.vertices, batch.indices), material});
  }
}
