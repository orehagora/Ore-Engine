// game/bow.gd (box.bow): hold the use button with the bow in hand to draw it, let go to shoot the first arrow kind in
// the bag; arrows fly on an arc, hurt the first creature they meet, or stick in a block for STICK s (MAX_STUCK at
// most); a burst arrow hurts every creature within its radius where it lands (never a block, never the player).
#include "game.h"
#include "gdmath.h"
#include "library.h"
#include "sandbox.h"
#include "guns.h"
using namespace gd;

void Bow::init(Sandbox* b) {
  box = b;
  for (auto& it : json_get(Lib::read("res://game/sandbox/items.json", Json::object()), "items", Json::array())) data[it["name"]] = it;
}

static const Json& entry(const std::map<std::string, Json>& d, const std::string& name) {
  static const Json none = Json::object();
  auto it = d.find(name);
  return it == d.end() ? none : it->second;
}

// The arrow kind the bow shoots now ("" = none carried).
std::string Bow::arrow() const {
  for (auto& s : box->inv)
    if (!s.empty() && entry(data, s.item).contains("hit")) return s.item;
  return "";
}

// How far the bow is drawn, 0..1 (the hand pulls back with it).
float Bow::pull() const { return (float)std::clamp(draw / json_get(entry(data, box->held()), "draw", 1.0).get<double>(), 0.0, 1.0); }

void Bow::tick(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f;
  const Json& bow = entry(data, box->held());
  if (box->using_ && bow.contains("shot") && arrow() != "") draw = std::min(draw + delta, bow["draw"].get<double>());
  else {
    if (draw >= MIN_DRAW && bow.contains("shot")) shoot(pull());
    draw = 0;
  }
  _fly(delta);
}

// Lets an arrow go along the crosshair at `power` (0..1) of the bow's full draw.
void Bow::shoot(float power) {
  std::string kind = arrow();
  const Json& bow = entry(data, box->held());
  if (kind.empty() || !bow.contains("shot") || !box->take(kind, 1)) return;
  const Json& a = data[kind];
  glm::vec3 dir = box->aim(), p = box->eye() + dir * 0.4f;
  float lo = bow["shot"][0].get<float>(), hi = bow["shot"][1].get<float>();
  double dmg = a["hit"][0].get<double>() + (a["hit"][1].get<double>() - a["hit"][0].get<double>()) * power;
  flying.push_back({p, dir * (lo + (hi - lo) * power), dmg, json_get(a, "burst", Json::array()), glm::translate(glm::mat4(1), p)});
  box->stats["shot"] = (box->stats.contains("shot") ? box->stats["shot"].get<int>() : 0) + 1;
  box->wear(1);
  box->game->sfx("shoot");
}

void Bow::_fly(double delta) {
  for (int i = (int)flying.size() - 1; i >= 0; i--) {
    Arrow& a = flying[i];
    a.v.y = (float)(a.v.y - GRAVITY * delta);
    glm::vec3 step = a.v * (float)delta, next = a.p + step;
    Mobs::Foe hit = box->mobs.pick(a.p, normalized(step), glm::length(step));
    if (!hit.empty()) {
      Arrow was = a;
      box->mobs.hurt(hit.c, (float)was.dmg, was.p);
      box->game->sfx("projectile_hit");
      _burst(was, was.p + normalized(step) * hit.t);
      flying.erase(flying.begin() + i);
      continue;
    }
    if (box->vox.solid(floor3(next))) { // sticks, its tip in the block
      Arrow was = a;
      _burst(was, was.p);
      glm::mat4 at = was.at;
      at[3] = glm::vec4(next - normalized(step) * 0.2f, 1);
      stuck.push_back({at, STICK});
      flying.erase(flying.begin() + i);
      if ((int)stuck.size() > MAX_STUCK) stuck.erase(stuck.begin());
      continue;
    }
    a.p = next;
    glm::vec3 n = normalized(a.v);
    a.at = looking_at(next, a.v, fabsf(n.y) < 0.99f ? glm::vec3(0, 1, 0) : glm::vec3(1, 0, 0));
    if (next.y < -8.0f || glm::distance(next, box->eye()) > 120.0f) flying.erase(flying.begin() + i);
  }
  for (int i = (int)stuck.size() - 1; i >= 0; i--) {
    stuck[i].t -= delta;
    if (stuck[i].t <= 0) stuck.erase(stuck.begin() + i);
  }
}

// A burst arrow's blast where it lands: every creature within its radius is hurt; no block, never the player.
void Bow::_burst(const Arrow& a, glm::vec3 at) {
  if (!a.burst.empty()) gun_blast(box->mobs, at, a.burst[0].get<float>(), a.burst[1].get<float>(), true, false, false); // the weapons' one blast (guns.h), flat
}

void Bow::render() const { // a thin stick, an unshaded StandardMaterial3D
  Material m;
  m.tex = box->_white, m.tint = hex_colour("#c8b088"), m.unsnapped = true;
  for (auto& a : flying) ps1_draw(godot_mesh(false, 0), m, glm::scale(a.at, {0.05f, 0.05f, 0.7f}));
  for (auto& s : stuck) ps1_draw(godot_mesh(false, 0), m, glm::scale(s.at, {0.05f, 0.05f, 0.7f}));
}
