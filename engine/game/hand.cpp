// game/hand.gd's model and pose (its moving values are Hand::tick in sandbox.cpp) and game/creature_ai.gd light_level (the light the hand is lit by).
#include "game.h"
#include "orbit.h"
#include "library.h"
#include "sandbox.h"
#include <glm/gtc/matrix_transform.hpp>

constexpr float PI = 3.14159265358979f;

// Godot's BoxMesh and QuadMesh (size 1) as get_mesh_arrays gives them: the same corners, uvs (a box's faces share its
// texture in a 3 x 2 grid) and triangle order, front faces clockwise. alpha 0: unshaded (ps1_tint glows).
Mesh godot_mesh(bool quad, uint8_t alpha) {
  static const float BV[24][3] = {{-.5f, .5f, .5f}, {.5f, .5f, -.5f}, {.5f, .5f, .5f}, {-.5f, .5f, -.5f}, {-.5f, -.5f, .5f}, {.5f, -.5f, -.5f}, {.5f, -.5f, .5f}, {-.5f, -.5f, -.5f},
                                  {.5f, .5f, .5f}, {-.5f, .5f, -.5f}, {.5f, .5f, -.5f}, {-.5f, .5f, .5f}, {.5f, -.5f, .5f}, {-.5f, -.5f, -.5f}, {.5f, -.5f, -.5f}, {-.5f, -.5f, .5f},
                                  {.5f, .5f, .5f}, {-.5f, -.5f, .5f}, {-.5f, .5f, .5f}, {.5f, -.5f, .5f}, {.5f, .5f, -.5f}, {-.5f, -.5f, -.5f}, {-.5f, .5f, -.5f}, {.5f, -.5f, -.5f}};
  static const float BU[24][2] = {{0, 0}, {2 / 3.f, 0}, {1 / 3.f, 0}, {1, 0}, {0, .5f}, {2 / 3.f, .5f}, {1 / 3.f, .5f}, {1, .5f}, {1 / 3.f, 0}, {0, .5f}, {2 / 3.f, 0}, {1 / 3.f, .5f},
                                  {1 / 3.f, .5f}, {0, 1}, {2 / 3.f, .5f}, {1 / 3.f, 1}, {1 / 3.f, .5f}, {2 / 3.f, .5f}, {2 / 3.f, .5f}, {1, .5f}, {1 / 3.f, 1}, {2 / 3.f, 1}, {2 / 3.f, 1}, {1, 1}};
  static const uint32_t BI[36] = {0, 2, 4, 2, 6, 4, 1, 3, 5, 3, 7, 5, 8, 10, 12, 10, 14, 12, 9, 11, 13, 11, 15, 13, 16, 18, 20, 18, 22, 20, 17, 19, 21, 19, 23, 21};
  static const float QV[4][3] = {{.5f, -.5f, 0}, {-.5f, -.5f, 0}, {.5f, .5f, 0}, {-.5f, .5f, 0}};
  static const float QU[4][2] = {{1, 1}, {0, 1}, {1, 0}, {0, 0}};
  static const uint32_t QI[6] = {0, 1, 2, 1, 3, 2};
  static Mesh made[2][2];
  Mesh& m = made[quad][alpha ? 1 : 0];
  if (m.count) return m;
  std::vector<Vertex> v(quad ? 4 : 24);
  for (size_t i = 0; i < v.size(); i++) {
    const float* p = quad ? QV[i] : BV[i];
    const float* u = quad ? QU[i] : BU[i];
    v[i].pos = {p[0], p[1], p[2]}, v[i].uv = {u[0], u[1]}, v[i].col[3] = alpha;
  }
  return m = mesh_create(v, quad ? std::vector<uint32_t>(QI, QI + 6) : std::vector<uint32_t>(BI, BI + 36));
}

// A Node3D's transform: position, then rotation in Godot's default YXZ order.
static glm::mat4 node(glm::vec3 pos, glm::vec3 rot) {
  glm::mat4 m = glm::rotate(glm::translate(glm::mat4(1), pos), rot.y, {0, 1, 0});
  return glm::rotate(glm::rotate(m, rot.x, {1, 0, 0}), rot.z, {0, 0, 1});
}

// One part with hand.gd _mat: unshaded, no depth test, its colour scaled by the light; textured parts cut out at
// alpha 0.5 and drawn both sides, plain ones only their front.
static void hand_part(const glm::mat4& m, glm::vec3 size, glm::vec3 colour, float light, GLuint tex, GLuint white, bool quad = false) {
  Material mat;
  mat.tex = tex ? tex : white, mat.tint = colour * light, mat.scissor = tex != 0, mat.unsnapped = true;
  if (!tex) glEnable(GL_CULL_FACE), glFrontFace(GL_CW), glCullFace(GL_BACK);
  ps1_draw(godot_mesh(quad, 0), mat, glm::scale(m, size));
  glDisable(GL_CULL_FACE), glFrontFace(GL_CCW);
}

// The one first-person arm: a sleeve and a fist coloured like the player's own right forearm and hand (else neutral,
// hand.gd SKIN, SLEEVE); arm: the fist's place (the forearm runs back from it). fist false: the sleeve only.
void hand_arm(const Game& g, const glm::mat4& arm, float light, GLuint white, bool fist, bool grip) {
  auto tint = [&](const char* part, const char* fallback) {
    auto it = g.body.parts.find(part);
    return it != g.body.parts.end() && g.body.model.nodes[it->second].mesh.count ? g.body.model.nodes[it->second].mat.tint : hex_colour(fallback);
  };
  glm::vec3 sleeve = tint("forearm_R", "#4a5a78"), skin = tint("hand_R", "#d8a888");
  if (!grip) {
    hand_part(arm * node({0, 0, 0.08f}, glm::vec3(0)), {0.085f, 0.085f, 0.30f}, sleeve, light, 0, white);
    if (fist) hand_part(arm * node({0, 0, -0.11f}, glm::vec3(0)), glm::vec3(0.10f), skin, light, 0, white);
    return;
  }
  // a hand on a gun's grip: a near-black sleeve or glove is lifted so it reads against the dark gun; a lighter cuff at the wrist
  auto lum = [](glm::vec3 c) { return 0.3f * c.r + 0.59f * c.g + 0.11f * c.b; };
  if (lum(sleeve) < 0.2f) sleeve = glm::mix(sleeve, glm::vec3(0.42f, 0.45f, 0.52f), 0.45f);
  if (lum(skin) < 0.15f) skin = hex_colour("#d8a888"); // a black glove on a dark gun read as a grey slab: the bare skin hand instead (F6)
  // F7: y runs up the grip, z back along the forearm, -x is the side facing the eye (guns.cpp builds the frame)
  hand_part(arm * node({0, 0, 0.10f}, glm::vec3(0)), {0.08f, 0.08f, 0.26f}, sleeve, light, 0, white);
  hand_part(arm * node({0, 0, -0.04f}, glm::vec3(0)), {0.09f, 0.09f, 0.035f}, glm::min(sleeve * 1.5f + 0.15f, glm::vec3(1)), light, 0, white); // the cuff
  hand_part(arm * node({0, 0, -0.085f}, glm::vec3(0)), {0.055f, 0.10f, 0.05f}, skin, light, 0, white);              // the back of the hand
  hand_part(arm * node({0, -0.004f, -0.1275f}, glm::vec3(0)), {0.05f, 0.088f, 0.03f}, skin * 0.5f, light, 0, white); // dark between the fingers
  for (int f = 0; f < 4; f++) // four fingers stacked down the grip, wrapped round its front; the gaps show the dark line
    hand_part(arm * node({0, 0.033f - 0.023f * f, -0.1275f}, glm::vec3(0)), {0.06f, 0.019f, 0.035f}, skin * (f % 2 ? 0.88f : 1.0f), light, 0, white);
  hand_part(arm * node({-0.036f, 0.036f, -0.10f}, glm::vec3(0)), {0.018f, 0.02f, 0.06f}, skin * 0.93f, light, 0, white); // the thumb on the near side, high
}

void hand_draw(const Game& g, const glm::mat4& cam) {
  if (!g.box || !g.box->hand.visible || (g.orbit && !g.orbit->first_person())) return; // the orbit camera (orbit.h) shows the whole body instead
  const Sandbox& box = *g.box;
  const Hand& h = box.hand;
  static const Json shapes = json_get(Lib::read("res://game/sandbox/items.json", Json::object()), "held", Json::object()); // tool kind or item -> {grip, boxes}
  std::string it = box.held();
  const Item* info = box.item(it);
  Json shape = Json::object(); // shape_of: by its name first (the torch), else by its icon shape (pick, axe...)
  if (info) shape = shapes.contains(it) ? shapes[it] : shapes.contains(info->shape) ? shapes[info->shape] : Json::object();
  float jab = sinf(h.swing * PI); // out and back
  glm::vec3 at = glm::vec3(0.30f, -0.30f, -0.56f) + glm::vec3(-0.08f * jab, 0.06f * jab - 0.10f * h.kick, -0.18f * jab - 0.08f * h.push + 0.08f * h.kick);
  at += glm::vec3(cosf(h._bob) * 0.012f, -fabsf(sinf(h._bob)) * 0.018f, 0.0f);
  glm::vec3 rot(0.22f + 0.25f * jab - 0.3f * h.kick, 0.28f, 0.0f); // the fist end up and in, towards the crosshair
  if (box.life.eat_t > 0) { // up to the mouth, nibbling
    at = glm::vec3(0.08f, -0.16f + 0.015f * sinf(box.life.eat_t * 25.0f), -0.34f);
    rot = glm::vec3(0.1f, 0.9f, 0.0f);
  }
  float pull = box.bow.draw > 0 ? box.bow.pull() : 0.0f;
  if (pull > 0) { // drawing the bow: it comes to the middle, upright, and back towards the eye as the draw grows
    at = glm::vec3(0.1f, -0.2f, -0.5f + 0.1f * pull) + glm::vec3(0, 0.004f, 0) * sinf((float)box.bow.draw * 40.0f) * pull;
    rot = glm::vec3(0, 0.1f, 0);
  }
  glm::mat4 arm = cam * node(at, rot);
  glDisable(GL_DEPTH_TEST); // over the world: the hand never sinks into a block
  hand_arm(g, arm, h.light, box._white, it.empty() || !shape.empty());
  if (info && !shape.empty()) { // a tool from its boxes, gripped by the fist; a swing swings the head down round the wrist
    glm::mat4 wrist = arm * node({0, 0, -0.11f}, pull > 0 ? glm::vec3(-0.1f, 0, 0) : glm::vec3(-0.55f - 1.1f * jab, 0.0f, 0.25f));
    glm::vec3 grip(shape["grip"][0].get<float>(), shape["grip"][1].get<float>(), shape["grip"][2].get<float>());
    std::vector<std::pair<float, std::function<void()>>> parts; // drawn far to near, as Godot's transparent pass sorts them
    for (auto& b : shape["boxes"]) {
      std::string c = b["c"];
      glm::vec3 colour = hex_colour(c[0] == '#' ? c : info->ic.value(c, std::string("#808080")));
      glm::vec3 size(b["size"][0].get<float>(), b["size"][1].get<float>(), b["size"][2].get<float>());
      glm::mat4 m = wrist * node(glm::vec3(b["at"][0].get<float>(), b["at"][1].get<float>(), b["at"][2].get<float>()) - grip, glm::vec3(0));
      parts.push_back({(glm::inverse(cam) * m)[3].z, [=, &box] { hand_part(m, size, colour, h.light, 0, box._white); }});
    }
    std::stable_sort(parts.begin(), parts.end(), [](auto& a, auto& b) { return a.first < b.first; });
    for (auto& [z, draw] : parts) draw();
  } else if (info && info->block > 0 && box.vox._small[info->block] == 0) { // a block: a small cube with its faces
    hand_part(arm * node({-0.01f, 0.05f, -0.17f}, {0.2f, 0.6f, 0.0f}), glm::vec3(0.16f), glm::vec3(1), h.light, info->face.tex, box._white);
  } else if (info) { // anything else: its flat icon
    hand_part(arm * node({-0.01f, 0.05f, -0.17f}, {0.0f, 1.3f, 0.5f}), {0.24f, 0.24f, 1.0f}, glm::vec3(1), h.light, info->icon().tex, box._white, true);
  }
  glEnable(GL_DEPTH_TEST);
}

// ---------- game/creature_ai.gd light_level: 0..15 at a cell, block light (8 cells round a torch) or sky light ----------
int Mobs::light_level(glm::ivec3 cell) const {
  constexpr float LIT = 8.0f;
  constexpr int SKY = 15, SKY_STEP = 2;
  const Voxel& vox = box->vox;
  int leaves = vox.ids.count("leaves") ? vox.ids.at("leaves") : -2;
  auto hides_sky = [&](int id) { return id < 0 || (vox._opaque[id] == 1 && id != leaves); };
  int level = 0;
  for (auto& [l, id] : vox.lights) level = std::max(level, (int)ceilf(LIT - glm::distance(glm::vec3(l), glm::vec3(cell))));
  int sun = (int)ceilf(box->daylight() * SKY);
  if (sun <= level) return level;
  std::map<glm::ivec3, int, CellLess> seen{{cell, 0}};
  std::vector<glm::ivec3> todo{cell};
  static const glm::ivec3 SIX[6] = {{-1, 0, 0}, {1, 0, 0}, {0, 0, -1}, {0, 0, 1}, {0, 1, 0}, {0, -1, 0}};
  for (size_t i = 0; i < todo.size();) { // breadth first: the first open-sky cell found is the nearest
    glm::ivec3 at = todo[i];
    int steps = seen[at];
    i++;
    int y = at.y + 1; // open to the sky: nothing over it hides the sky
    while (y < Voxel::H && !hides_sky(vox.get_block({at.x, y, at.z}))) y++;
    if (y >= Voxel::H) return std::max(level, sun - SKY_STEP * steps);
    if (sun - SKY_STEP * (steps + 1) <= level || todo.size() > 4000) continue; // a huge open cave counts as lit, never as dark
    for (auto& d : SIX)
      if (!seen.count(at + d) && !hides_sky(vox.get_block(at + d))) seen[at + d] = steps + 1, todo.push_back(at + d);
  }
  return todo.size() <= 4000 ? level : std::max(level, 1);
}
