// game/village.gd: the block sandbox's village (game/sandbox/village.json), planned from the seed before the first
// chunks are made and laid over the seed's blocks (voxel structures), so the same seed always has the same village.
// The villagers are creatures.cpp's (_villagers, _villager); the first-opening loot is sandbox.cpp use_press.
#include "gdmath.h"
#include "sandbox.h"
using namespace gd;

static glm::vec2 from_angle(float a) { return {cosf(a), sinf(a)}; } // Vector2.from_angle

// Plans the village into vox.structures (empty when no dry flat spot was found).
Village Village::plan(Voxel& vox, glm::vec3 start, const Json& data, int seed) {
  GodotRng rng((uint64_t)(int64_t)(seed + 41));
  Json dist = json_get(data, "distance", Json{40, 64});
  glm::ivec2 best(0);
  double best_score = INF;
  for (int i = 0; i < 12; i++) {
    float a = (float)(rng.randf() * TAU);
    glm::vec2 at = glm::vec2(start.x, start.z) + from_angle(a) * rng.range(dist[0].get<float>(), dist[1].get<float>());
    glm::ivec2 c(roundi(at.x), roundi(at.y));
    int lo = 99, hi = -1;
    for (int z = -13; z < 14; z += 2)
      for (int x = -13; x < 14; x += 2) {
        int h = vox.top(c.x + x, c.y + z);
        lo = std::min(lo, h), hi = std::max(hi, h);
      }
    if (lo > vox.water + 1 && hi - lo < best_score) best_score = hi - lo, best = c;
  }
  Village out;
  if (best_score == INF) return out;
  out.center = glm::vec3(best.x + 0.5f, (float)(vox.top(best.x, best.y) + 1), best.y + 0.5f);
  auto& ids = vox.ids;
  int n = rng.range((int)data["huts"][0].get<double>(), (int)data["huts"][1].get<double>());
  double turn = rng.randf() * TAU;
  for (int i = 0; i < n; i++) {
    glm::vec2 off = from_angle((float)(turn + i * TAU / n)) * 10.0f;
    glm::ivec3 spot(best.x + roundi(off.x), 0, best.y + roundi(off.y));
    glm::vec2 to_mid(best.x - spot.x, best.y - spot.z);
    glm::ivec3 side = fabsf(to_mid.x) > fabsf(to_mid.y) ? glm::ivec3((int)sign(to_mid.x), 0, 0) : glm::ivec3(0, 0, (int)sign(to_mid.y));
    Hut hut = _hut(vox, spot, side, data, i == 0);
    out.huts.push_back(hut);
    if (i == 0) out.chests.push_back(hut.chest);
  }
  for (int z = -1; z < 2; z++) // the wheat field in the middle
    for (int x = -2; x < 3; x++) {
      int h = vox.top(best.x + x, best.y + z);
      _put(vox, {best.x + x, h, best.y + z}, ids.at("farmland"));
      _put(vox, {best.x + x, h + 1, best.y + z}, (x + z) % 2 == 0 ? ids.at("wheat_3") : ids.at("wheat_2"));
      for (int y = h + 2; y < h + 5; y++) _put(vox, {best.x + x, y, best.y + z}, 0);
    }
  return out;
}

Village::Hut Village::_hut(Voxel& vox, glm::ivec3 spot, glm::ivec3 side, const Json& data, bool with_chest) {
  auto& ids = vox.ids;
  int floor_y = 0;
  for (int z = -2; z < 3; z++)
    for (int x = -2; x < 3; x++) floor_y = std::max(floor_y, vox.top(spot.x + x, spot.z + z));
  int y = floor_y + 1;
  spot.y = y;
  glm::ivec3 across(side.z, 0, side.x), up(0, 1, 0);
  glm::ivec3 door = spot + side * 2, window = spot - side * 2 + up;
  int wall = ids.at(json_get(data, "wall", "stone_bricks").get<std::string>()), roof = ids.at(json_get(data, "roof", "planks").get<std::string>());
  for (int z = -2; z < 3; z++)
    for (int x = -2; x < 3; x++) {
      glm::ivec3 col(spot.x + x, 0, spot.z + z);
      for (int fy = vox.top(col.x, col.z) + 1; fy < y; fy++) _put(vox, {col.x, fy, col.z}, ids.at("dirt"));
      bool ring = abs(x) == 2 || abs(z) == 2;
      for (int cy = y; cy < y + 5; cy++) _put(vox, {col.x, cy, col.z}, cy == y + 2 ? roof : cy < y + 2 && ring ? wall : 0);
    }
  int open_door = side.x != 0 ? ids.at("door_z_open") : ids.at("door_open");
  _put(vox, door, open_door);
  _put(vox, door + up, open_door);
  _put(vox, window, ids.at("glass"));
  _put(vox, spot - side + across, ids.at("torch"));
  _put(vox, spot - side - across, ids.at("bed"));
  glm::ivec3 chest = spot + side - across;
  if (with_chest) _put(vox, chest, ids.at("chest"));
  return {spot, door, side, chest};
}

void Village::_put(Voxel& vox, glm::ivec3 c, int id) {
  if (c.y <= 0 || c.y >= Voxel::H) return;
  vox.structures[{c.x >> 4, c.z >> 4}][(c.x & 15) + (c.z & 15) * Voxel::W + c.y * Voxel::AREA] = id;
}
