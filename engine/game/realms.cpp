// game/realms.gd (box.realm): gateways, travel there and back, each realm's sky and light (sandbox.cpp _day and
// daylight read `here`), lava that burns, and the dragon of the last realm with its bells (game/sandbox/realms.json;
// the blocks come from voxel.cpp, far out along x in the same world, so they are saved with everything else).
#include "game.h"
#include "gdmath.h"
#include "sandbox.h"
using nlohmann::json;
using namespace gd;

static const glm::ivec3 UPI{0, 1, 0};

const json& Realms::realms() const { return box->vox.realms; }

// The middle of a realm (feet level on its floor).
glm::ivec3 Realms::middle(const std::string& name) const {
  const json& r = realms()[name];
  int x = (int)r["x"].get<double>();
  return {x, box->vox.top(x, 0) + 1, 0};
}

// Before the first chunks: each realm's arrival patch (7 x 7 of its ground, cleared 4 high), its way home (or the
// dragon's bells, the way home only once the dragon has fallen or is switched off).
void Realms::plan(bool no_boss) {
  Voxel& vox = box->vox;
  for (auto& [name, r] : realms().items()) {
    glm::ivec3 m = middle(name);
    for (int z = -3; z < 4; z++)
      for (int x = -3; x < 4; x++) {
        _put(m + glm::ivec3(x, -1, z), vox.ids.at(r["ground"].get<std::string>()));
        for (int y = 0; y < 4; y++) _put(m + glm::ivec3(x, y, z), 0);
      }
    int bells_n = (int)r.value("bells", 0.0);
    if (bells_n > 0) {
      for (int i = 0; i < bells_n; i++) {
        float a = (float)(i * TAU / bells_n);
        glm::vec2 at = glm::vec2(cosf(a), sinf(a)) * 12.0f;
        glm::ivec3 b(m.x + roundi(at.x), 0, roundi(at.y));
        b.y = vox.top(b.x, b.z) + 1;
        _put(b, vox.ids.at("bell_stone"));
      }
      if (!no_boss && !down.count(name)) continue;
    }
    _gate(r["gate"], m + glm::ivec3(0, 0, -3), true);
  }
}

// A gateway's blocks in its shape at a base cell (feet level of the opening / plate middle); lit = with its veil.
void Realms::_gate(const json& gate, glm::ivec3 b, bool lit, bool now) {
  Voxel& vox = box->vox;
  int frame = vox.ids.at(gate["frame"].get<std::string>()), veil = lit ? vox.ids.at(gate["veil"].get<std::string>()) : 0;
  auto put = [&](glm::ivec3 c, int id) { now ? vox.set_block(c, id) : _put(c, id); };
  if (gate["shape"] == "arch") {
    for (int y = 0; y < 3; y++) {
      put(b + glm::ivec3(-1, y, 0), frame);
      put(b + glm::ivec3(1, y, 0), frame);
      put(b + glm::ivec3(0, y, 0), veil);
    }
    for (int x : {-1, 0, 1}) put(b + glm::ivec3(x, 3, 0), frame);
  } else {
    for (int z : {-1, 0, 1})
      for (int x : {-1, 0, 1}) put(b + glm::ivec3(x, -1, z), frame);
    put(b, veil);
    put(b + UPI, veil);
  }
}

void Realms::_put(glm::ivec3 c, int id) {
  if (c.y <= 0 || c.y >= Voxel::H) return;
  box->vox.structures[{c.x >> 4, c.z >> 4}][(c.x & 15) + (c.z & 15) * Voxel::W + c.y * Voxel::AREA] = id;
}

// The use button with a key on a frame block: finds a whole gateway of that realm's shape round the block and
// lights it (the key is used up). False when the shape is not complete or realms are off.
bool Realms::activate(glm::ivec3 cell, const std::string& realm) {
  Voxel& vox = box->vox;
  if (!realms().contains(realm)) return false;
  const json& spec = box->game->rec["sandbox"];
  if (spec.contains("realms") && spec["realms"].is_boolean() && !spec["realms"].get<bool>()) return false;
  const json& gate = realms()[realm]["gate"];
  int frame = vox.ids.at(gate["frame"].get<std::string>()), veil = vox.ids.at(gate["veil"].get<std::string>());
  if (vox.get_block(cell) != frame) return false;
  for (int dy = -4; dy < 4; dy++)
    for (int dz = -2; dz < 3; dz++)
      for (int dx = -2; dx < 3; dx++) {
        glm::ivec3 b = cell + glm::ivec3(dx, dy, dz);
        if (gate["shape"] == "arch") {
          for (glm::ivec3 axis : {glm::ivec3(1, 0, 0), glm::ivec3(0, 0, 1)})
            if (_arch(b, axis, frame)) {
              for (int y = 0; y < 3; y++) vox.set_block(b + UPI * y, veil);
              return true;
            }
        } else if (_plate(b, frame)) {
          vox.set_block(b, veil);
          vox.set_block(b + UPI, veil);
          return true;
        }
      }
  return false;
}

bool Realms::_arch(glm::ivec3 b, glm::ivec3 a, int frame) const {
  const Voxel& vox = box->vox;
  for (int y = 0; y < 3; y++)
    if (vox.get_block(b - a + UPI * y) != frame || vox.get_block(b + a + UPI * y) != frame || vox.get_block(b + UPI * y) != 0) return false;
  for (int k : {-1, 0, 1})
    if (vox.get_block(b + a * k + UPI * 3) != frame) return false;
  return true;
}

bool Realms::_plate(glm::ivec3 b, int frame) const {
  const Voxel& vox = box->vox;
  for (int z : {-1, 0, 1})
    for (int x : {-1, 0, 1})
      if (vox.get_block(b + glm::ivec3(x, -1, z)) != frame) return false;
  return vox.get_block(b) == 0 && vox.get_block(b + UPI) == 0;
}

// Every play tick: where the player is, travel through a veil, lava burns, bells cool, the dragon appears.
void Realms::tick(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f;
  Voxel& vox = box->vox;
  glm::vec3 p = box->game->player.position;
  here = vox.realm_at(p.x);
  _travel_t -= delta;
  for (auto& [b, t] : bells) t -= delta;
  glm::ivec3 feet = floor3(p);
  for (glm::ivec3 c : {feet, feet + UPI}) {
    int id = vox.get_block(c);
    if (id <= 0) continue;
    const json& d = vox.defs[id];
    if (d.contains("veil") && _travel_t <= 0) return travel(d["veil"]);
    if (d.value("harms", 0.0) > 0) {
      _harm_t -= delta;
      if (_harm_t <= 0) {
        _harm_t = 0.6;
        box->life.hurt((int)d["harms"].get<double>());
      }
    }
  }
  if (here != "") _dragon();
}

// Through a veil: into its realm, or home when already there.
void Realms::travel(const std::string& realm) {
  Game& g = *box->game;
  _travel_t = 2.0;
  if (here == realm) {
    g.player.position = return_at.x < INF ? return_at : box->life.home;
    box->tell("HOME");
    g.happened("biome", "home");
  } else {
    glm::vec3 v = box->vel;
    glm::vec3 back_off = glm::length(glm::vec2(v.x, v.z)) > 0.1f ? normalized(glm::vec3(v.x, 0, v.z)) * -1.5f : glm::vec3(0, 0, 1.5f);
    return_at = g.player.position + back_off;
    g.player.position = glm::vec3(middle(realm)) + glm::vec3(0.5f, 0, 2.5f);
    std::string called = realms()[realm].value("called", realm);
    box->tell(to_upper(called));
    g.happened("biome", called);
  }
  box->vel = glm::vec3(0);
  g.sfx("magic_cast");
}

// The realm's dragon over its middle while it has not fallen (and is not switched off).
void Realms::_dragon() {
  Mobs& mobs = box->mobs;
  if (down.count(here) || mobs.count("dragon") > 0) return;
  for (auto& name : mobs.order) {
    const Json& k = mobs.kinds[name]->k;
    if (json_get(k, "behaviour", "") == "dragon" && json_get(k, "spawn", "") == here && !json_get(k, "off", false).get<bool>()) {
      MobP c = mobs.spawn(name, glm::vec3(middle(here)) + glm::vec3(0, k["circle"][1].get<float>(), 0));
      if (c) box->game->happened("boss_start", json_get(k, "called", name).get<std::string>());
      return;
    }
  }
}

// The use button on a bell stone: the dragon comes down beside it to rest (a bell rings once every 20 s).
bool Realms::ring(glm::ivec3 cell) {
  if (bells.count(cell) && bells[cell] > 0) {
    box->tell("THE BELL IS STILL HUMMING");
    return false;
  }
  bells[cell] = 20.0;
  box->game->sfx("checkpoint");
  for (auto& c : box->mobs.live)
    if (json_get(c->k(), "behaviour", "") == "dragon" && c->mode != "dead") {
      c->land_at = glm::vec3(cell) + glm::vec3(0.5f + (float)json_get(c->k(), "land_offset", 2.0).get<double>(), 0, 0.5f); // beside the bell, clear of it
      c->land_t = json_get(c->k(), "land_time", 8.0).get<double>();
    }
  return true;
}

// The dragon has fallen: remembered, and a way home opens beside the middle.
void Realms::fallen(const std::string& realm) {
  down.insert(realm);
  _gate(realms()[realm]["gate"], middle(realm) + glm::ivec3(0, 0, -3), true, true);
  box->tell("A WAY HOME OPENS");
}
