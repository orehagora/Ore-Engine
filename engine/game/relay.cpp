#include "relay.h"
#include "game.h"
#include "seats.h"
#include "log.h"
#include "triggers.h"
#include <SDL3/SDL_scancode.h>
#include <SDL3/SDL_video.h>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <charconv>
#include <cmath>

using nlohmann::json;
using glm::vec3;
namespace {
constexpr float width = 0.76f, height = 1.18f, capsule_height = 1.7f;
constexpr float cube_half = 0.32f;
constexpr std::array<std::string_view, 2> channel_tints{"channel_a", "channel_b"};
constexpr vec3 up{0, 1, 0};
constexpr std::array<const char*, 5> scaffold_events{
    "scaffold_boarded", "scaffold_stopped", "scaffold_restarted", "scaffold_arrived", "scaffold_rode"};

int pickup_tier(const json& pickup) {
  const auto tier = pickup.find("tier");
  // Catalogue records can round-trip a whole number through the library's double representation.
  return tier != pickup.end() && tier->is_number() && *tier == 2 ? 2 : 1;
}

int saved_projector_tier(const json& value) {
  if (value == 2) return 2;
  return value == 1 || value == true ? 1 : 0;
}

int available_channels(const json& spec, bool owned) {
  if (!spec.value("projector", true)) return 0;
  const int configured = std::clamp(spec.value("projector_channels", 2), 0, 2);
  const auto pickup = spec.find("projector_pickup");
  return pickup == spec.end() || owned ? configured : std::min(configured, pickup_tier(*pickup) - 1);
}

bool required_flags_met(const json& spec, const Game& g) {
  const auto flags = spec.find("required_flags");
  return flags == spec.end() || (flags->is_array() && std::all_of(flags->begin(), flags->end(), [&](const json& flag) {
    return flag.is_string() && g.flag(flag.get_ref<const std::string&>());
  }));
}

vec3 facing(const Game& g) {
  return {-sinf(g.yaw) * cosf(g.pitch), sinf(g.pitch), -cosf(g.yaw) * cosf(g.pitch)};
}
void aim(Game& g, vec3 dir) {
  if (glm::length(glm::vec2(dir.x, dir.z)) > 1.e-4f) g.yaw = atan2f(-dir.x, -dir.z);
  g.pitch = std::clamp(asinf(std::clamp(dir.y, -1.f, 1.f)), -1.396f, 1.396f);
}
vec3 point(const json& j, const char* key) { return v3(j.at(key)); }
glm::mat3 basis(const Relay::Gate& gate) { return {gate.right, gate.up, gate.normal}; }
glm::mat3 turn(const Relay::Gate& in, const Relay::Gate& out) {
  return glm::mat3(-out.right, out.up, -out.normal) * glm::transpose(basis(in));
}
Solid block(const json& j) { return {point(j, "p"), point(j, "s"), 0}; }

bool read_triplet(const json& value, vec3& result) {
  if (!value.is_array() || value.size() != 3) return false;
  for (int c = 0; c < 3; ++c) {
    if (!value[c].is_number()) return false;
    result[c] = value[c].get<float>();
    if (!std::isfinite(result[c])) return false;
  }
  return true;
}

bool read_swatch(const json& value, vec3& result) {
  if (value.is_string()) {
    const auto& hex = value.get_ref<const std::string&>();
    if (hex.size() != 7 || hex.front() != '#') return false;
    unsigned rgb = 0;
    const auto digits = std::from_chars(hex.data() + 1, hex.data() + hex.size(), rgb, 16);
    if (digits.ec != std::errc{} || digits.ptr != hex.data() + hex.size()) return false;
    result = vec3((rgb >> 16) & 255, (rgb >> 8) & 255, rgb & 255) / 255.f;
    return true;
  }
  return read_triplet(value, result) && glm::all(glm::greaterThanEqual(result, vec3(0))) &&
         glm::all(glm::lessThanEqual(result, vec3(1)));
}

bool draw_fixture(const json& config, vec3 at, const std::map<std::string_view, vec3>& shifts = {}) {
  const auto asset = config.find("model");
  if (asset == config.end() || !asset->is_string()) return false;
  const auto* model = load_glb(asset->get_ref<const std::string&>(), json::object());
  if (!model || model->nodes.empty()) return false;

  std::map<int, glm::mat4> local;
  for (size_t i = 0; i < model->nodes.size(); ++i) {
    const auto& node = model->nodes[i];
    const auto shift = shifts.find(node.name);
    if (shift != shifts.end())
      local.emplace(int(i), glm::translate(glm::mat4(1), shift->second) * node_local(node));
  }
  const auto placement = glm::scale(glm::translate(glm::mat4(1), at), vec3(config.value("model_scale", 1.f)));
  model_draw(*model, placement, local.empty() ? nullptr : &local);
  return true;
}

bool valid_projector_parts(const json& parts, bool needs_swatch) {
  if (!parts.is_array()) return false;
  for (const auto& part : parts) {
    vec3 p, s;
    if (!part.is_object() || !read_triplet(json_get(part, "p"), p) ||
        !read_triplet(json_get(part, "s"), s) || glm::any(glm::lessThanEqual(s, vec3(0))) ||
        (needs_swatch && !json_get(part, "swatch").is_string())) return false;
  }
  return true;
}

const json& default_relay_appearance() {
  static const json appearance = [] {
    json data = read_json(res_path("res://game/relay_appearance.json"));
    return data.is_object() ? data : read_json(ore_path("../game/relay_appearance.json"));
  }();
  return appearance;
}

// Slab intersections return the nearest face and its world-space normal.
bool hit_box(vec3 origin, vec3 dir, vec3 centre, vec3 size, float& t, vec3& normal, float yaw = 0) {
  const glm::mat3 rotation(glm::rotate(glm::mat4(1), yaw, up));
  const auto inverse = glm::transpose(rotation);
  origin = inverse * (origin - centre);
  dir = inverse * dir;
  float first = 0.0001f, last = t;
  int axis = -1;
  for (int i = 0; i < 3; ++i) {
    const float half = size[i] * 0.5f;
    if (fabsf(dir[i]) < 1.e-6f) {
      if (fabsf(origin[i]) > half) return false;
      continue;
    }
    float a = (-half - origin[i]) / dir[i], b = (half - origin[i]) / dir[i];
    if (a > b) std::swap(a, b);
    if (a > first) first = a, axis = i;
    last = std::min(last, b);
    if (first > last) return false;
  }
  if (axis < 0 || first >= t) return false;
  t = first;
  normal = vec3(0);
  normal[axis] = dir[axis] > 0 ? -1.f : 1.f;
  normal = rotation * normal;
  return true;
}

vec3 local(const Relay::Gate& gate, vec3 point) { return glm::transpose(basis(gate)) * (point - gate.centre); }
bool inside(vec3 relative, float w, float h) {
  return w > 0 && h > 0 && relative.x * relative.x / (w * w) + relative.y * relative.y / (h * h) <= 1.0f;
}
float segment_distance(vec3 point, const Relay::Ray& ray) {
  const vec3 segment = ray.to - ray.from;
  float length_squared = glm::dot(segment, segment);
  if (length_squared < 1.e-6f) return glm::distance(point, ray.from);
  return glm::distance(point, ray.from + segment * std::clamp(glm::dot(point - ray.from, segment) / length_squared, 0.f, 1.f));
}
bool in_zone(vec3 position, const json& zone) {
  return glm::all(glm::lessThanEqual(glm::abs(position - point(zone, "p")), point(zone, "s") * .5f));
}
bool pulse_hot(const json& zone, float elapsed) {
  const float period = std::max(.1f, zone.value("period", 3.f));
  const float phase = fmodf(elapsed + zone.value("offset", 0.f), period);
  return phase >= zone.value("hot_at", 1.7f) && phase < zone.value("cool_at", 2.75f);
}
}

std::shared_ptr<Relay> Relay::make(const json& record) {
  if (!record.contains("relay") || !record["relay"].is_object()) return {};
  auto relay = std::make_shared<Relay>();
  relay->spec = record["relay"];
  auto apply_appearance = [&](const json& appearance) {
    const json colours = json_get(appearance, "palette");
    if (colours.is_object())
      for (auto it = colours.begin(); it != colours.end(); ++it) {
        vec3 swatch;
        if (read_swatch(it.value(), swatch)) relay->palette[it.key()] = swatch;
      }
    const json parts = json_get(appearance, "projector_parts");
    if (valid_projector_parts(parts, true)) relay->projector_parts = parts;
    const json indicators = json_get(appearance, "projector_indicators");
    if (valid_projector_parts(indicators, false) && indicators.size() == relay->gates.size())
      relay->projector_indicators = indicators;
  };
  apply_appearance(default_relay_appearance());
  apply_appearance(json_get(relay->spec, "appearance"));
  relay->chamber = relay->spec.value("name", "Relay");
  relay->hint = relay->spec.value("hint", "");
  for (const auto& item : record.value("items", json::array())) {
    if (!item.contains("relay_surface")) continue;
    const vec3 normal = point(item, "relay_normal");
    relay->surfaces.push_back({item.at("relay_surface").get<std::string>(), point(item, "p"), point(item, "s"), normal});
  }
  if (relay->spec.contains("door")) relay->door = block(relay->spec["door"]);
  if (const auto turrets = relay->spec.find("turrat"); turrets != relay->spec.end() && turrets->is_array())
    for (auto sentry : *turrets) {
      sentry["role"] = "sentry";
      if (!sentry.contains("impact")) sentry["impact"] = 2.f;
      relay->spec["optics"]["objects"].push_back(sentry);
    }
  for (const auto& pane : json_get(relay->spec, "glass")) relay->panes.push_back(block(pane));
  return relay;
}

std::string Relay::look(const json& record) {
  if (!record.is_object()) return {};
  if (const auto it = record.find("relay_look"); it != record.end() && it->is_string()) return it->get<std::string>();
  return record.value("relay_campaign", "") == "portal2" ? "portal2" : "";
}

bool Relay::shows(const char* line) const {
  const auto hud = spec.find("hud");
  return hud == spec.end() || !hud->is_object() || hud->value(line, true);
}

bool Relay::hurt(Game& g, float damage) {
  const auto config = spec.find("health");
  if (config == spec.end()) {
    respawn(g);
    return true;
  }
  health -= damage;
  hurt_pulse = config->value("pulse", .4f);
  calm = 0;
  healing = false;
  g.happened("relay", "hurt");
  if (const auto cue = config->value("hurt", ""); !cue.empty()) g.sfx(cue);
  if (health > 0) return false;
  g.happened("relay", "died");
  respawn(g);
  return true;
}

float Relay::edge_alpha() const {
  const auto config = spec.find("health");
  if (config == spec.end()) return 0;
  const float most = std::max(1.f, config->value("max", 100.f));
  const float pulse = hurt_pulse / std::max(.01f, config->value("pulse", .4f));
  return std::clamp(std::max((1 - health / most) * config->value("flash", .7f), pulse), 0.f, 1.f);
}

void Relay::tick_health(Game& g, float dt) {
  const auto config = spec.find("health");
  if (config == spec.end()) return;
  hurt_pulse = std::max(0.f, hurt_pulse - dt);
  calm += dt;
  const float most = std::max(1.f, config->value("max", 100.f));
  if (health >= most || calm < config->value("delay", 1.f)) return;
  if (!healing) {
    healing = true;
    g.happened("relay", "heal");
    if (const auto cue = config->value("heal", ""); !cue.empty()) g.sfx(cue);
  }
  health = std::min(most, health + config->value("regen", 50.f) * dt);
}

bool Relay::sees(const Game& g, vec3 from, vec3 to, float range) const {
  const vec3 delta = to - from;
  const float length = glm::length(delta);
  if (length < .1f || length > range) return false;
  vec3 normal;
  for (const auto& solid : g.level.solids) {
    float reach = length - .01f;
    if (hit_box(from, delta / length, solid.centre, solid.size, reach, normal, solid.yaw)) return false;
  }
  return true;
}

const json* Relay::parts() const {
  const auto furnace = spec.find("incinerator");
  if (furnace == spec.end() || !spec.contains("cube")) return nullptr;
  const auto list = furnace->find("parts");
  return list == furnace->end() || !list->is_array() || list->empty() ? nullptr : &*list;
}

vec3 Relay::cube_home() const {
  const auto* list = parts();
  return list && part < list->size() ? point((*list)[part], "p") : point(spec.at("cube"), "p");
}

int Relay::fly(const Game& g, vec3& centre, vec3& velocity, float radius, float dt, vec3& normal) const {
  if (transfer(centre, velocity, radius, radius, dt)) return 1;
  const float speed = glm::length(velocity);
  const vec3 dir = velocity / std::max(speed, 1.e-4f);
  float reach = speed * dt;
  bool struck = false;
  for (const auto& solid : g.level.solids)
    struck = hit_box(centre, dir, solid.centre, solid.size + vec3(2 * radius), reach, normal, solid.yaw) || struck;
  for (size_t i = 0; i < panes.size(); ++i)
    if (!panes_broken[i]) struck = hit_box(centre, dir, panes[i].centre, panes[i].size + vec3(2 * radius), reach, normal) || struck;
  centre += dir * reach + normal * .002f;
  return struck ? 2 : 0;
}

bool Relay::blast(Game& g, vec3 at, const json& source) {
  const auto id = source.value("id", "");
  g.happened("rocket_blast", id);
  if (const auto cue = source.value("blast_cue", ""); !cue.empty()) g.sfx(cue);
  const float radius = source.value("radius", 2.5f);
  if (const auto target = source.find("target"); target != source.end() &&
      glm::distance(at, point(*target, "p")) < target->value("r", 3.f)) {
    const auto flag = target->value("flag", "rocket_target");
    g.set_flag(flag);
    g.happened("rocket_target", flag);
  }
  for (size_t i = 0; i < panes.size(); ++i) {
    if (panes_broken[i] || glm::length(glm::max(glm::abs(at - panes[i].centre) - panes[i].size * .5f, vec3(0))) > radius) continue;
    panes_broken[i] = true;
    const auto& pane = spec.at("glass")[i];
    const auto name = pane.value("id", "");
    g.set_flag(pane.value("flag", "broken_" + name));
    g.happened("glass_broken", name);
  }
  if (cooldown <= 0 && glm::distance(at, g.player.position + up * 1.f) < radius) return hurt(g, source.value("damage", 60.f));
  return false;
}

bool Relay::tick_rockets(Game& g, float dt) {
  const auto list = spec.find("rockets");
  if (list == spec.end() || !list->is_array()) return false;
  const vec3 chest = g.player.position + up * 1.f;
  for (size_t i = 0; i < launchers.size(); ++i) {
    const auto& source = (*list)[i];
    auto& state = launchers[i];
    const auto after = source.value("after", "");
    const vec3 p = point(source, "p");
    if ((!after.empty() && !g.flag(after)) || !sees(g, p, chest, source.value("range", 30.f))) {
      state = {};
      continue;
    }
    state.seen += dt;
    if (state.seen < source.value("spot_delay", 1.f)) continue;
    state.clock -= dt;
    if (state.clock > 0) continue;
    state.clock = std::max(.1f, source.value("period", 4.f));
    rockets.push_back({p, glm::normalize(chest - p) * source.value("speed", 8.f), 0, i});
    g.happened("rocket_fired", source.value("id", ""));
    if (const auto cue = source.value("launch_cue", ""); !cue.empty()) g.sfx(cue);
  }
  for (size_t r = 0; r < rockets.size();) {
    auto& rocket = rockets[r];
    const auto& source = (*list)[rocket.from];
    rocket.age += dt;
    vec3 normal(0);
    const int moved = fly(g, rocket.centre, rocket.velocity, .15f, dt, normal);
    if (moved == 1) g.happened("rocket_crossed", source.value("id", ""));
    const auto target = source.find("target");
    const bool aimed = target != source.end() && glm::distance(rocket.centre, point(*target, "p")) < target->value("r", 3.f);
    if (moved == 2 || aimed || rocket.age > source.value("life", 10.f) ||
        (cooldown <= 0 && glm::distance(rocket.centre, g.player.position + up * 1.f) < .55f)) {
      const vec3 at = rocket.centre;
      rockets.erase(rockets.begin() + r);
      if (blast(g, at, source)) return true;
      continue;
    }
    ++r;
  }
  return false;
}

void Relay::reset(Game& g) {
  gel_drops.clear();
  painted_targets.clear();
  drip_timer = 0;
  saw_curtain_cargo = false;
  if (spec.contains("projector_pickup")) {
    const auto campaign = g.rec.value("relay_campaign", "");
    const auto saved = read_json(user_file("relay_tools.json"));
    projector_owned = projector_owned || (!campaign.empty() &&
        saved_projector_tier(json_get(saved, campaign)) >= pickup_tier(spec["projector_pickup"]));
  }
  exit_field_crossed = false;
  for (const auto& check:json_get(spec,"bridge_observations")) g.set_flag(check.value("id",""),false);
  if (spec.contains("emitter")) for (const auto& cut:json_get(spec["emitter"],"power_cuts"))
    g.set_flag(cut.at("off").get<std::string>(),false);
  for (const auto& control:json_get(spec,"chamber_switches")) g.set_flag(control.value("id",""),false);
  if (spec.contains("optics")) for (const auto& em:json_get(spec["optics"],"emitters"))
    if (em.contains("record_blockage")) g.set_flag(em["record_blockage"].get<std::string>(),false);
  active_launch.clear();
  for (const char* flag : {"exit_field_crossed", "second_channel_placed", "relay_speed", "relay_bounce", "relay_receiver", "cube_intercepted", "funnel_ridden"})
    g.set_flag(flag, false);
  gates = {};
  install_anchors();
  traversals = flings = retries = 0;
  cooldown = message_time = door_lift = 0;
  elapsed = 0;
  stop_panel_seconds = 0;
  if (spec.contains("timed_stop")) {
    stop_panel = block(spec["timed_stop"]["panel"]);
    g.set_flag("stop_caught_cube", false);
  }
  guide_step = 0;
  guide_age = guide_settle = 0;
  guide_crossings = 0;
  message.clear();
  use_was = reset_was = clear_was = plate_down = receiver_on = door_open = coating_on = moved_bridge = false;
  door_latched = false;
  for (const char* key : {"launch", "return_launch"})
    if (spec.contains(key) && spec[key].contains("landmark"))
      g.set_flag("landed_" + spec[key]["landmark"].get<std::string>(), false);
  for (const char* key : {"launch", "return_launch"}) if (spec.contains(key) && spec[key].contains("id"))
    g.set_flag("launch_" + spec[key]["id"].get<std::string>(), false);
  if (spec.contains("launch")) g.set_flag("launch_with_cube", false);
  if (spec.contains("cube") && spec["cube"].value("air_catch", false)) g.set_flag("airborne_catch", false);
  signal_stage = 0;
  delivered_ballast = incinerated = ball_caught = false;
  balls.clear();
  ball_wait = 0;
  for (const char* flag : {"incinerated", "ball_caught"}) g.set_flag(flag, false);
  if (spec.contains("scaffold")) {
    scaffold = block(spec["scaffold"]);
    scaffold_fraction = ridden_distance = 0;
    scaffold_moving = false;
    for (auto name : scaffold_events) g.set_flag(name, false);
  }
  buttons_were = buttons;
  rays.clear();
  bridges.clear();
  cube = {};
  reset_optics(g);
  if (spec.contains("cube")) {
    cube.present = !spec["cube"].value("dispensed", false);
    cube.centre = point(spec["cube"], "p");
    cube.mirror = spec["cube"].value("mirror", false);
    ballast = {cube.centre, vec3(2 * cube_half), 0};
  }
  if (spec.contains("door")) door = block(spec["door"]);
  part = 0;
  if (const auto* list = parts()) {
    cube.present = false;
    for (size_t n = 1; n <= list->size(); ++n) g.set_flag("incinerated_" + std::to_string(n), false);
  }
  if (spec.contains("health")) health = std::max(1.f, spec["health"].value("max", 100.f));
  calm = hit_roll = 0;
  healing = false;
  rockets.clear();
  launchers.assign(json_get(spec, "rockets").size(), Launcher{});
  panes_broken.assign(panes.size(), false);
  for (const auto& pane : json_get(spec, "glass")) g.set_flag(pane.value("flag", "broken_" + pane.value("id", "")), false);
  for (const auto& target : json_get(spec, "rockets"))
    if (target.contains("target")) g.set_flag(target["target"].value("flag", "rocket_target"), false);
  scaffold_dir = 1;
  switch_timers.assign(json_get(spec, "chamber_switches").size(), 0.f);
  g.yaw = glm::radians(spec.value("yaw", 0.f));
  g.pitch = glm::radians(std::clamp(spec.value("pitch", 0.f), -89.f, 89.f));
}

void Relay::respawn(Game& g) {
  const int previous = retries;
  reset(g);
  retries = previous + 1;
  const auto flag = spec.value("intro_flag", "");
  g.player.position = spec.contains("retry_start") && (flag.empty() || g.flag(flag))
      ? point(spec, "retry_start") : point(g.rec, "start");
  g.player.velocity = vec3(0);
  g.player.on_floor = false;
  message = "Station checkpoint restored";
  message_time = 2.f;
  g.happened("relay", "reset");
}

bool Relay::linked() const { return gates[0].surface >= 0 && gates[1].surface >= 0; }

void Relay::install_anchors() {
  const auto initial = spec.value("initial_gates",json::array());
  for (size_t colour=0; colour<std::min(initial.size(),gates.size()); ++colour)
    if (initial[colour].is_string()) anchor(colour,initial[colour].get_ref<const std::string&>());
  const auto anchors = spec.value("anchors", json::array());
  for (size_t colour = 0; colour < std::min(anchors.size(), gates.size()); ++colour) {
    if (!anchors[colour].is_string()) continue;
    anchor(colour, anchors[colour].get_ref<const std::string&>());
  }
}

bool Relay::anchor(size_t channel, const std::string& surface_id) {
  if (channel >= gates.size()) return false;
  const auto surface = std::find_if(surfaces.begin(), surfaces.end(), [&](const Surface& s) { return s.id == surface_id; });
  if (surface == surfaces.end()) return false;
  const vec3 normal = surface->normal;
  const vec3 vertical = fabsf(normal.y) > .5f ? vec3(0, 0, -1) : up;
  const vec3 centre = surface->centre + normal * glm::dot(glm::abs(normal), surface->size) * .5f;
  gates[channel] = {static_cast<int>(surface - surfaces.begin()), centre, normal, glm::cross(vertical, normal), vertical};
  return true;
}

bool Relay::operational(const Game& g) const {
  const auto intro = spec.value("intro_flag", "");
  return (intro.empty() || g.flag(intro)) && !Trig::locked(g);
}

bool Relay::projector_available() const {
  return available_channels(spec, projector_owned) > 0;
}

void Relay::clear_campaign_projector(const Game& g) {
  const std::string campaign = g.rec.value("relay_campaign", "");
  if (campaign.empty()) return;
  const std::string path = user_file("relay_tools.json");
  auto saved = read_json(path);
  if (saved.is_object() && saved.erase(campaign)) write_atomic(path, saved.dump(1));
  if (g.relay && g.relay->spec.contains("projector_pickup")) {
    g.relay->projector_owned = false;
    g.relay->projector_views = {};
  }
}

bool Relay::shoot(Game& g, int colour, vec3 origin, vec3 direction) {
  if (colour < 0 || colour >= static_cast<int>(gates.size())) return false;
  const int channels = available_channels(spec, projector_owned);
  if (colour >= channels) {
    if (channels == 1 && colour == 1) {
      message = "The second channel is still locked";
      message_time = 1.4f;
      g.sfx("bump");
    }
    return false;
  }
  const auto anchors = spec.value("anchors", json::array());
  if (colour < static_cast<int>(anchors.size()) && anchors[colour].is_string()) {
    message = "This seam is fixed to the station";
    message_time = 1.4f;
    return false;
  }
  float nearest = 90.f;
  vec3 normal;
  const Solid* hit = nullptr;
  auto test = [&](const Solid& solid) {
    vec3 face;
    if (hit_box(origin, direction, solid.centre, solid.size, nearest, face, solid.yaw))
      hit = &solid, normal = face;
  };
  for (const auto& solid : g.level.solids) test(solid);
  std::vector<const Solid*> moving;
  append_solids(moving);
  for (const auto* solid : moving) {
    if (spec.value("projector_through_bridge", false) &&
        std::any_of(bridges.begin(), bridges.end(), [&](const Solid& b){return &b == solid;})) continue;
    test(*solid);
  }
  if (spec.contains("zones")) for (const auto& zone : spec["zones"]) {
    if (zone.value("mode", "") != "scrub") continue;
    vec3 face;
    if (in_zone(origin, zone) || hit_box(origin, direction, point(zone, "p"), point(zone, "s"), nearest, face))
      hit = nullptr;
  }
  for (size_t i = 0; hit && i < surfaces.size(); ++i) {
    const auto& surface = surfaces[i];
    if (glm::distance(surface.centre, hit->centre) > 0.002f ||
        glm::distance(surface.size, hit->size) > 0.002f || glm::dot(normal, surface.normal) < 0.999f) continue;
    if (surface.id == spec.value("coated_surface", "") && !coating_on) break;
    const vec3 portal_up = fabsf(normal.y) > .5f ? vec3(0, 0, -1) : up;
    const vec3 right = glm::cross(portal_up, normal);
    const vec3 centre = surface.centre + normal * glm::dot(glm::abs(normal), surface.size) * .5f;
    const float max_right = glm::dot(glm::abs(right), surface.size) * .5f - width - .04f;
    const float max_up = glm::dot(glm::abs(portal_up), surface.size) * .5f - height - .04f;
    if (max_right < 0 || max_up < 0) break;
    const vec3 strike = origin + direction * nearest - centre;
    const vec3 placed = surface.id == spec.value("coated_surface", "") || spec.value("fixed_sockets", true)
        ? centre
        : centre + right * std::clamp(glm::dot(strike, right), -max_right, max_right) +
          portal_up * std::clamp(glm::dot(strike, portal_up), -max_up, max_up);
    const auto& other = gates[1 - colour];
    if (static_cast<int>(i) == other.surface &&
        fabsf(glm::dot(other.centre - placed, right)) < 2 * width &&
        fabsf(glm::dot(other.centre - placed, portal_up)) < 2 * height) break;
    gates[colour] = {static_cast<int>(i), placed, normal, right, portal_up};
    g.happened(colour == 0 ? "portal_blue" : "portal_orange", surface.id);
    if (colour == 1 && !g.flag("second_channel_placed")) {
      g.set_flag("second_channel_placed");
      g.happened("relay", "second_channel_placed");
    }
    g.sfx("ui_select");
    message.clear();
    return true;
  }
  message = "Aim at a marked ceramic panel";
  message_time = 1.4f;
  g.sfx("bump");
  return false;
}

bool Relay::transfer(vec3& centre, vec3& velocity, float radius, float half_height,
                     float dt, vec3* look) const {
  if (!linked()) return false;
  for (int i = 0; i < 2; ++i) {
    const auto& in = gates[i];
    const auto& out = gates[1 - i];
    const float support = fabsf(in.normal.y) > .5f ? half_height : radius;
    const float next = glm::dot(velocity, in.normal);
    const vec3 at = local(in, centre);
    if (next >= -.01f || at.z < support - .095f) continue;
    const float time = (at.z - support - .025f) / -next;
    if (time > dt) continue;
    const vec3 projected = local(in, centre + std::max(0.f, time) * velocity);
    const float extent = fabsf(in.up.y) > .5f ? half_height : radius;
    if (!inside(projected, width - radius * .75f, height - extent * .78f)) continue;
    const auto rotation = turn(in, out);
    const auto exit_support = fabsf(out.normal.y) > .5f ? half_height : radius;
    centre = out.centre - out.right * projected.x + out.up * projected.y + out.normal * (exit_support + .12f);
    velocity = spec.value("keep_momentum", true) ? rotation * velocity : out.normal * std::min(glm::length(velocity), 2.f);
    if (look) *look = rotation * *look;
    return true;
  }
  return false;
}

void Relay::traverse(Game& g, vec3& feet, vec3& velocity, float dt) {
  if (cooldown > 0 || g.state != "play") return;
  vec3 centre = feet + up * (capsule_height * .5f);
  vec3 look = facing(g);
  if (!transfer(centre, velocity, .30f, capsule_height * .5f, dt, &look)) return;
  feet = centre - up * (capsule_height * .5f);
  g.player.on_floor = false;
  aim(g, look);
  cooldown = .13f;
  ++traversals;
  g.happened("relay", "crossing");
  if (glm::length(velocity) > 7.f) {
    ++flings;
    g.happened("relay", "fling");
  }
  g.sfx("ui_select");
}

void Relay::carry(Game& g) {
  const vec3 eye = g.player.position + up * Game::EYE;
  if (use_chamber_switch(g)) return;
  if (!cube.held && spec.contains("timed_stop")) {
    const auto& stop = spec["timed_stop"];
    const vec3 offset = point(stop, "control") - eye;
    if (glm::length(offset) < 2.45f && glm::dot(facing(g), glm::normalize(offset)) > .93f) {
      stop_panel_seconds = stop.value("seconds", .85f);
      g.happened("relay", "stop_raised");
      g.sfx("ui_select");
      return;
    }
  }
  if (auto it = spec.find("pedestals"); it != spec.end() && it->is_array()) for (const auto& pedestal : *it) {
    const vec3 offset = point(pedestal, "p") - eye;
    const auto& target = pedestal.at("surface").get_ref<const std::string&>();
    if (glm::length(offset) > 2.5f || glm::dot(facing(g), glm::normalize(offset)) < .86f) continue;
    if (anchor(pedestal.value("channel", 0), target)) {
      g.sfx("ui_select");
      g.happened("relay_pedestal", target);
      g.set_flag("relay_pedestal_" + target);
    }
    return;
  }
  if (cube.held) {
    cube.held = false;
    cube.velocity = vec3(g.player.velocity.x, 0, g.player.velocity.z) * .40f;
    const char* socket = cube.mirror ? "reflector_stand" : "plate";
    for (const char* target : {socket, cube.mirror && spec.value("latch_receiver", false) ? "plate" : "", "flow_load", "incinerator"}) {
      if (!*target || !spec.contains(target)) continue;
      const vec3 centre = point(spec[target], "p") + up * cube_half;
      const vec3 offset = centre - eye;
      const float snap_reach = std::clamp(spec["cube"].value("snap_reach", 2.2f), 1.f, 12.f);
      if (glm::length(offset) < snap_reach && glm::dot(facing(g), glm::normalize(offset)) > .94f) {
        cube.centre = ballast.centre = centre + up * .012f;
        cube.velocity = vec3(0);
        break;
      }
    }
    return;
  }
  if (use_optic(g)) return;
  if (spec.contains("control") && glm::distance(eye, point(spec["control"], "p")) < 2.5f &&
      glm::dot(facing(g), glm::normalize(point(spec["control"], "p") - eye)) > .55f) {
    coating_on = !coating_on;
    if (spec.contains("cube") && spec["control"].contains("launch_cube")) {
      const auto& launch = spec["control"]["launch_cube"];
      cube.present = true;
      cube.centre = ballast.centre = point(launch, "p");
      cube.velocity = point(launch, "velocity");
      g.happened("relay", "cube_launched");
    }
    g.sfx("ui_select");
    g.happened("relay", "control");
    return;
  }
  if (!cube.present) return;
  const vec3 dir = facing(g);
  const float along = glm::dot(cube.centre - eye, dir);
  const float pickup_reach = std::clamp(spec["cube"].value("pickup_reach", 2.45f), 1.f, 12.f);
  if (along <= 0 || along > pickup_reach || glm::distance(eye + dir * along, cube.centre) > .66f) return;
  float t = along;
  vec3 normal;
  for (const auto& solid : g.level.solids)
    if (hit_box(eye, dir, solid.centre, solid.size, t, normal, solid.yaw)) return;
  if (!door_open && door.size.y > 0 && hit_box(eye, dir, door.centre, door.size, t, normal)) return;
  cube.held = true;
  if (spec["cube"].value("air_catch", false) && !g.player.on_floor && fabsf(cube.velocity.y) > .05f) {
    g.set_flag("airborne_catch");
    g.happened("relay", "airborne_catch");
  }
  cube.velocity = vec3(0);
  g.happened("relay", "ballast");
  g.sfx("ui_select");
}

void Relay::append_solids(std::vector<const Solid*>& solids) const {
  if (spec.contains("scaffold")) solids.push_back(&scaffold);
  if (stop_panel_seconds > 0) solids.push_back(&stop_panel);
  if (door.size.y > 0 && !door_open) solids.push_back(&door);
  if (cube.present && !cube.held) solids.push_back(&ballast);
  for (const auto& bridge : bridges) solids.push_back(&bridge);
  for (size_t i = 0; i < panes.size(); ++i)
    if (i >= panes_broken.size() || !panes_broken[i]) solids.push_back(&panes[i]);
}

void Relay::update_scaffold(Game& g, float dt) {
  const auto config = spec.find("scaffold");
  if (config == spec.end()) return;
  const vec3 start = point(*config, "p"), track = point(*config, "to") - start;
  const float length = glm::length(track);
  if (length < .01f) return;
  const auto source = config->value("enabled_by", "receiver");
  const bool powered = source == "receiver" ? receiver_on : source == "plate" ? plate_down :
                       source == "receiver_and_plate" ? receiver_on && plate_down :
                       source == "control" ? coating_on : g.flag(source);
  const float speed = std::max(0.f, config->value("speed", 2.f));
  const bool ping_pong = config->value("ping_pong", false);
  const float direction = ping_pong ? (powered || (scaffold_fraction > 0 && scaffold_fraction < 1) ? scaffold_dir : 0.f)
                                    : powered ? 1.f : config->value("reverse_when_off", false) ? -1.f : 0.f;
  const float next = std::clamp(scaffold_fraction + direction * dt * speed / length, 0.f, 1.f);
  if (ping_pong && direction != 0 && (next >= 1 || next <= 0)) scaffold_dir = next >= 1 ? -1.f : 1.f;
  const vec3 delta = track * (next - scaffold_fraction);
  const auto atop = [&](vec3 feet, float radius) {
    const vec3 local = feet - scaffold.centre;
    const glm::vec2 edge = glm::max(glm::abs(glm::vec2(local.x, local.z)) -
                                   glm::vec2(scaffold.size.x, scaffold.size.z) * .5f, glm::vec2(0));
    return glm::length(edge) <= radius && fabsf(local.y - scaffold.size.y * .5f) < .06f;
  };
  const auto mark = [&](const char* name) {
    if (!g.flag(name)) { g.set_flag(name); g.happened("relay", name); }
  };
  const bool aboard = g.player.on_floor && atop(g.player.position, .18f);
  if (aboard) {
    mark("scaffold_boarded");
    g.player.position += delta;
    if (cube.held) cube.centre += delta;
    ridden_distance += glm::length(delta);
  } else ridden_distance = 0;
  if (cube.present && !cube.held && atop(cube.centre - up * cube_half, .10f)) {
    cube.centre += delta;
    ballast.centre = cube.centre;
  }
  if (!ping_pong && scaffold_moving && !powered && scaffold_fraction > 0 && scaffold_fraction < 1)
    mark("scaffold_stopped");
  if (powered && !scaffold_moving && next > scaffold_fraction && g.flag("scaffold_stopped"))
    mark("scaffold_restarted");
  if (next == 1 && next > scaffold_fraction) {
    mark("scaffold_arrived");
    if (aboard && ridden_distance >= std::min(length * .5f, 1.f)) mark("scaffold_rode");
  }
  scaffold_moving = ping_pong ? next != scaffold_fraction : powered && next > scaffold_fraction;
  scaffold_fraction = next;
  scaffold.centre = start + track * next;
}

void Relay::update_beam(Game& g) {
  rays.clear();
  bridges.clear();
  const bool had_signal = receiver_on;
  receiver_on = false;
  if (!spec.contains("emitter")) return;
  const auto& emitter = spec["emitter"];
  for (const auto& cut : json_get(emitter,"power_cuts")) {
    if (g.flag(cut.value("off","")) && !g.flag(cut.value("restore",""))) return;
  }
  const std::string mode = emitter.value("mode", "beam");
  const auto sequence = spec.find("receiver_sequence");
  const bool sequential = sequence != spec.end() && !sequence->empty();
  vec3 origin = point(emitter, "p"), dir = point(emitter, "dir");
  bool reflected = false, redirected = false;
  for (int segment = 0; segment < 6; ++segment) {
    float distance = 45.f;
    vec3 normal;
    for (const auto& solid : g.level.solids) hit_box(origin, dir, solid.centre, solid.size, distance, normal, solid.yaw);
    if (spec.contains("zones")) for (const auto& zone : spec["zones"])
      if (zone.value("mode", "") == "scrub") hit_box(origin, dir, point(zone, "p"), point(zone, "s"), distance, normal);
    const bool hits_cube = mode == "beam" && !reflected && cube.present &&
        hit_box(origin, dir, cube.centre, vec3(cube_half * 2), distance, normal);
    int portal = -1;
    if (linked()) for (int i = 0; i < 2; ++i) {
      const auto& gate = gates[i];
      const float dot = glm::dot(dir, gate.normal);
      if (dot >= -.001f) continue;
      const float t = -glm::dot(origin - gate.centre, gate.normal) / dot;
      if (t < .015f || t > distance + .015f || !inside(local(gate, origin + dir * t), width, height)) continue;
      distance = t;
      portal = i;
    }
    const vec3 end = origin + dir * distance;
    rays.push_back({origin, end});
    if (mode == "bridge" && fabsf(dir.y) < .01f && distance > .15f) {
      const bool upright = emitter.value("upright", false);
      const vec3 side = glm::abs(glm::cross(up, dir));
      const vec3 extent = glm::abs(end - origin) + side * (upright ? .15f : 1.6f) +
                          up * (upright ? emitter.value("height", 3.9f) : .22f);
      bridges.push_back({(origin + end) * .5f - up * (upright ? 0.f : .11f), extent, 0});
    }
    if (mode == "beam" && spec.contains("receiver") && segment_distance(point(spec["receiver"], "p"), rays.back()) < .32f)
      receiver_on = true;
    if (portal >= 0) {
      const auto& in = gates[portal];
      const auto& out = gates[1 - portal];
      const auto rotation = turn(in, out);
      origin = out.centre + rotation * (end - in.centre) + out.normal * .025f;
      dir = rotation * dir;
      redirected = true;
    } else if (hits_cube && cube.mirror && emitter.contains("reflection")) {
      dir = point(emitter, "reflection");
      origin = cube.centre + dir * (cube_half + .03f);
      reflected = true;
    } else break;
  }
  if (sequential) {
    if (signal_stage < sequence->size()) {
      const auto target = point((*sequence)[signal_stage], "p");
      if (std::any_of(rays.begin(), rays.end(), [&](const Ray& ray) { return segment_distance(target, ray) < .32f; })) {
        ++signal_stage;
        g.happened("relay", "receiver_" + std::to_string(signal_stage));
        g.sfx("ui_select");
      }
    }
    receiver_on = signal_stage == sequence->size();
  }
  if (mode == "bridge" && redirected && !moved_bridge) {
    moved_bridge = true;
    g.happened("relay", "bridge");
  }
  if (redirected && bridges.size()>1) for (const auto& check : json_get(spec,"bridge_observations")) {
    const auto id=check.value("id","");
    const auto surface=check.value("surface","");
    if (g.flag(id) || (surfaces[gates[0].surface].id!=surface && surfaces[gates[1].surface].id!=surface)) continue;
    const auto body=check.value("body","player");
    if ((body=="cube" && (!cube.present || cube.held)) || (body=="carried" && !cube.held)) continue;
    const vec3 feet=body=="cube" ? cube.centre-up*cube_half : g.player.position;
    if (check.contains("z_range") && (feet.z<check["z_range"][0].get<float>() || feet.z>check["z_range"][1].get<float>())) continue;
    for (size_t j=1;j<bridges.size();++j) {
      const auto& b=bridges[j];
      if (std::abs(feet.y-b.centre.y-b.size.y*.5f)>.13f ||
          std::abs(feet.x-b.centre.x)>b.size.x*.5f+.08f || std::abs(feet.z-b.centre.z)>b.size.z*.5f+.08f) continue;
      g.set_flag(id);g.happened("bridge_support",id);break;
    }
  }
  if (spec.value("latch_receiver", false) && had_signal) receiver_on = true;
  if (receiver_on && !had_signal) {
    g.set_flag("relay_receiver");
    g.happened("relay", "receiver");
  }
}

const Relay::Ray* Relay::flow_at(vec3 position) const {
  if (!spec.contains("emitter") || spec["emitter"].value("mode", "") != "flow") return nullptr;
  const auto ray = std::find_if(rays.begin(), rays.end(), [&](const Ray& r) {
    return segment_distance(position, r) <= .82f && glm::distance(r.from, r.to) >= .05f;
  });
  return ray == rays.end() ? nullptr : &*ray;
}

vec3 Relay::flow_direction(const Ray& ray) const {
  const bool reverse = coating_on != spec["emitter"].value("reversed", false);
  return glm::normalize(ray.to - ray.from) * (reverse ? -1.f : 1.f);
}

void Relay::guide(Game& g, vec3& movement, float dt) {
  movement = vec3(0);
  if (g.load_visible) return;
  if (guide_step >= spec["guide"].size()) {
    // The exit can hold a completed puzzle while its closing conversation plays.
    if (g.trig && !g.trig->runs.empty()) {
      guide_age = 0;
      return;
    }
    guide_age += dt;
    if (guide_age > 2.f) respawn(g);
    return;
  }
  const auto& action = spec["guide"][guide_step];
  if (Trig::locked(g) && !action.contains("wait")) return;
  const bool begin = guide_age <= 0;
  guide_age += dt;
  auto face_target = [&](vec3 target) {
    vec3 direction = target - g.player.position - up * Game::EYE;
    if (glm::length(direction) > .001f) aim(g, glm::normalize(direction));
  };
  auto walk = [&](vec3 direction) {
    direction.y = 0;
    if (glm::length(direction) < .001f) return;
    movement = glm::normalize(direction);
    g.yaw = atan2f(-movement.x, -movement.z);
  };
  if (begin && action.contains("aim")) face_target(point(action, "aim"));
  bool complete = false;
  if (action.contains("run_to")) {
    const vec3 d = point(action, "run_to") - g.player.position;
    complete = glm::length(glm::vec2(d.x, d.z)) < action.value("stop", .25f);
    if (!complete && !Trig::locked(g)) walk(d);
  } else if (action.contains("walk")) {
    vec3 d = point(action, "walk") - g.player.position;
    if (guide_settle > 0 || glm::length(glm::vec2(d.x, d.z)) < action.value("stop", .21f)) {
      guide_settle += dt;
      complete = action.value("moving", false) || guide_settle >= .20f;
    } else if (!Trig::locked(g)) walk(d);
  } else if (action.contains("walk_through")) {
    if (begin) guide_crossings = traversals;
    complete = traversals > guide_crossings;
    if (!complete) walk(point(action, "axis"));
  } else if (action.contains("drive")) {
    complete = guide_age >= action.value("seconds", .25f);
    if (!complete) walk(point(action, "drive"));
  } else if (action.contains("shoot")) {
    if (begin && operational(g)) shoot(g, action["shoot"].get<int>(), g.player.position + up * Game::EYE, facing(g));
    complete = guide_age >= .05f;
  } else if (action.contains("use")) {
    if (begin && operational(g)) carry(g);
    complete = guide_age >= .05f;
  } else if (action.contains("jump")) {
    movement.y = 1;
    complete = true;
  } else if (action.contains("flag")) complete = g.flag(action["flag"].get<std::string>());
  else if (action.contains("crossings")) complete = traversals >= action["crossings"].get<int>();
  else if (action.contains("flings")) complete = flings >= action["flings"].get<int>();
  else if (action.contains("aim") && !action.contains("wait")) {
    face_target(point(action, "aim"));
    complete = guide_age >= .82f;
  } else complete = guide_age >= action.value("wait", 0.f);

  if (complete) {
    ++guide_step;
    guide_age = guide_settle = 0;
  } else if (guide_age > std::max(action.value("timeout", 8.f), action.value("wait", 0.f) + 1.f)) {
    log_line("relay guide %s timed out at action %zu (%s), position %.2f %.2f %.2f", chamber.c_str(), guide_step + 1,
             action.dump().c_str(), g.player.position.x, g.player.position.y, g.player.position.z);
    respawn(g);
    movement = vec3(0);
  }
}

void Relay::tick(Game& g, vec3& movement, float dt) {
  elapsed += dt;
  cooldown = std::max(0.f, cooldown - dt);
  message_time = std::max(0.f, message_time - dt);
  const bool controls = !g.ai && !g.typing && !Trig::locked(g);
  const bool quiet_controls = g.rec.value("quiet_controls", false);
  const bool key_reset = controls && (quiet_controls ? g.held("relay_reset") : g.keys && g.keys[SDL_SCANCODE_R]);
  const bool key_clear = controls && (quiet_controls ? g.held("relay_clear") : g.keys && g.keys[SDL_SCANCODE_Q]);
  const bool key_use = controls && (quiet_controls ? g.held("relay_use") : g.keys && g.keys[SDL_SCANCODE_E]);
  const vec3 old_position = g.player.position;
  if ((key_reset && !reset_was) || old_position.y < spec.value("kill_y", -6.f) ||
      fabsf(old_position.x) > 80.f || fabsf(old_position.z) > 80.f) {
    respawn(g);
    reset_was = key_reset;
    movement = vec3(0);
    return;
  }
  if (key_clear && !clear_was) {
    gates = {};
    install_anchors();
  }
  if (!projector_owned && spec.contains("projector_pickup") && operational(g)) {
    const auto& pickup = spec["projector_pickup"];
    if (glm::distance(old_position, point(pickup, "p")) < pickup.value("reach", 1.3f)) {
      projector_owned = true;
      projector_views = {};
      const int tier = pickup_tier(pickup);
      const auto campaign = g.rec.value("relay_campaign", "");
      if (!campaign.empty()) {
        const std::string path = user_file("relay_tools.json");
        auto saved = read_json(path);
        if (!saved.is_object()) saved = json::object();
        const int previous = saved_projector_tier(json_get(saved, campaign));
        if (pickup.contains("tier") || previous == 2) saved[campaign] = std::max(tier, previous);
        else saved[campaign] = true;
        write_atomic(path, saved.dump(1));
      }
      g.happened("relay", tier == 2 ? "projector_upgraded" : "projector_acquired");
      g.sfx("ui_select");
    }
  }
  if (projector_owned && spec.contains("projector_pickup")) {
    const char* flag = pickup_tier(spec["projector_pickup"]) == 2 ? "projector_upgraded" : "projector_acquired";
    if (!g.flag(flag)) g.set_flag(flag);
  }
  reset_was = key_reset;
  clear_was = key_clear;
  if (controls && operational(g)) {
    const vec3 eye = g.player.position + up * Game::EYE;
    if ((buttons & 1) && !(buttons_were & 1)) shoot(g, 0, eye, facing(g));
    if ((buttons & 4) && !(buttons_were & 4)) shoot(g, 1, eye, facing(g));
    if (key_use && !use_was) carry(g);
  }
  if (g.ai && guided()) guide(g, movement, dt);
  buttons_were = buttons;
  use_was = key_use;
  tick_health(g, dt);
  if (const auto* list = parts(); list && !cube.present && !incinerated && part < list->size()) {
    const auto after = (*list)[part].value("after", "");
    if (after.empty() || g.flag(after)) {
      cube = {};
      cube.present = true;
      cube.centre = ballast.centre = cube_home();
      g.happened("relay", "part_" + std::to_string(part + 1));
    }
  }

  if (cube.present) {
    stop_panel_seconds = std::max(0.f, stop_panel_seconds - dt);
    if (cube.held) {
      const vec3 eye = g.player.position + up * Game::EYE;
      const vec3 dir = facing(g);
      float reach = std::clamp(spec["cube"].value("carry_distance", 1.5f), .65f, 10.f);
      vec3 normal;
      for (const auto& solid : g.level.solids) hit_box(eye, dir, solid.centre, solid.size, reach, normal, solid.yaw);
      if (!door_open && door.size.y > 0) hit_box(eye, dir, door.centre, door.size, reach, normal);
      cube.centre = eye + dir * std::max(.15f, reach - .36f) - up * .13f;
    } else if (spec.contains("partner_handoff") && g.seats && g.seats->count >= 2 &&
               !g.flag("partner_load_delivered") && g.flag("partner_at_handoff") &&
               (g.flag("partner_carrying_load") || glm::distance(cube.centre, g.seats->seat[1].player.position + up * .55f) < 1.35f)) {
      const auto& partner = g.seats->seat[1].player;
      if (!g.flag("partner_carrying_load")) {
        g.set_flag("partner_carrying_load");
        g.happened("partner", "received_load");
      }
      cube.centre = partner.position + up * 1.1f;
      cube.velocity = vec3(0);
      if (g.flag("partner_at_socket")) {
        cube.centre = point(spec["partner_handoff"], "socket") + up * (cube_half + .012f);
        g.set_flag("partner_load_delivered");
        g.happened("partner", "delivered_load");
      }
      ballast.centre = cube.centre;
    } else {
      const Ray* tow = spec.contains("ballast_delivery") && !delivered_ballast ? flow_at(cube.centre) : nullptr;
      if (tow) cube.velocity = flow_direction(*tow) * 6.2f;
      else cube.velocity.y -= json_get(g.rec, "mover", json::object()).value("gravity", 12.f) * dt;
      if (transfer(cube.centre, cube.velocity, cube_half, cube_half, dt))
        g.happened("relay", "ballast_crossing");
      for (int axis = 0; axis < 3; ++axis) {
        vec3 direction(0);
        direction[axis] = cube.velocity[axis];
        float reach = dt;
        vec3 normal;
        for (const auto& solid : g.level.solids)
          hit_box(cube.centre, direction, solid.centre, solid.size + vec3(2 * cube_half - .004f), reach, normal, solid.yaw);
        if (!door_open && door.size.y > 0)
          hit_box(cube.centre, direction, door.centre, door.size + vec3(2 * cube_half - .004f), reach, normal);
        if (spec.contains("scaffold"))
          hit_box(cube.centre, direction, scaffold.centre, scaffold.size + vec3(2 * cube_half - .004f), reach, normal);
        if (stop_panel_seconds > 0 && hit_box(cube.centre, direction, stop_panel.centre,
              stop_panel.size + vec3(2 * cube_half - .004f), reach, normal) &&
            !g.flag("stop_caught_cube")) {
          g.set_flag("stop_caught_cube");
          g.happened("relay", "stop_caught_cube");
        }
        for (size_t i = 0; i < bridges.size(); ++i) {
          const Solid& bridge = bridges[i];
          if (hit_box(cube.centre, direction, bridge.centre, bridge.size + vec3(2 * cube_half - .004f), reach, normal) &&
              i > 0 && spec.contains("control") && spec["control"].contains("launch_cube") && !g.flag("cube_intercepted")) {
            g.set_flag("cube_intercepted");
            g.happened("relay", "cube_intercepted");
          }
        }
        cube.centre += direction * std::max(0.f, reach - (reach < dt ? .0002f : 0.f));
        if (reach < dt) cube.velocity[axis] = 0;
      }
      if (cube.centre.y < spec.value("kill_y", -6.f)) {
        cube.centre = cube_home();
        cube.velocity = vec3(0);
      }
      if (const auto spring = spec.find("cube_spring"); spring != spec.end() &&
          cube.velocity.y <= 0 && in_zone(cube.centre, *spring))
        cube.velocity = point(*spring, "velocity");
      if (spec.contains("incinerator") && in_zone(cube.centre, spec["incinerator"])) {
        cube.present = false;
        const auto* list = parts();
        if (list) {
          const auto name = "incinerated_" + std::to_string(++part);
          g.set_flag(name);
          g.happened("relay", name);
        }
        if (!list || part >= list->size()) {
          incinerated = true;
          g.set_flag("incinerated");
          g.happened("relay", "incinerated");
        }
        g.sfx("ui_select");
      }
      if (tow && in_zone(cube.centre, spec["ballast_delivery"])) {
        delivered_ballast = true;
        cube.velocity = vec3(0);
        g.happened("relay", "ballast_delivered");
        g.sfx("ui_select");
      }
      ballast.centre = cube.centre;
    }
  }
  if (spec.contains("plate")) {
    const auto& plate = spec["plate"];
    const vec3 p = point(plate, "p");
    const bool partner_on = plate.value("partner", false) && g.seats && g.seats->count >= 2 &&
        glm::distance(g.seats->seat[1].player.position, p) < .62f;
    const bool on = partner_on || (cube.present && !cube.held && glm::distance(cube.centre - up * cube_half, p) < .67f) ||
        (!plate.value("ballast_only", false) && glm::distance(g.player.position, p) < .62f);
    if (on && !plate_down) {
      g.sfx("ui_select");
      if (cube.present && !cube.held && glm::distance(cube.centre - up * cube_half, p) < .67f)
        g.happened("relay", "plate_loaded");
    }
    plate_down = on;
  }
  update_beam(g);
  if (spec.contains("optics")) tick_optics(g, dt);
  update_scaffold(g, dt);
  tick_chamber_devices(g, dt);
  if (tick_ball(g, dt) || tick_rockets(g, dt)) {
    movement = vec3(0);
    return;
  }
  if (spec.contains("emitter") && spec["emitter"].value("hazard", false) && cooldown <= 0) {
    const auto waist = old_position + up * 1.02f;
    for (const auto& ray : rays) if (segment_distance(waist, ray) < .27f) {
      respawn(g);
      movement = vec3(0);
      return;
    }
  }
  const bool uses_signal = spec.contains("receiver") || spec.contains("receiver_sequence") ||
      (spec.contains("optics") && spec["optics"].contains("sensors"));
  const auto door_flags = spec.find("door_flags");
  const bool switches = door_flags == spec.end() || (door_flags->is_array() &&
      std::all_of(door_flags->begin(), door_flags->end(), [&](const json& flag) {
        return flag.is_string() && g.flag(flag.get_ref<const std::string&>());
      }));
  const bool powered = switches && (!spec.contains("plate") || plate_down) && (!uses_signal || receiver_on) &&
      (!spec.contains("ballast_delivery") || delivered_ballast) &&
      (!spec.contains("energy_ball") || ball_caught) &&
      (!spec.contains("incinerator") || !spec.contains("cube") || incinerated) &&
      (!spec.value("require_control", false) || coating_on);
  if (powered && spec.value("latch_door", false)) door_latched = true;
  if (spec.contains("door")) {
    door = block(spec["door"]);
    if (!powered && !door_latched && door_open && glm::distance(g.player.position + up, door.centre) < 1.3f)
      door_lift = std::max(door_lift, .91f);
    else door_lift = std::clamp(door_lift + dt * (powered || door_latched ? 2.5f : -2.5f), 0.f, 1.f);
    door_open = door_lift > .90f;
    door.centre.y += door.size.y * door_lift;
  }
  const auto launch_from = [&](const json& launch) {
    for (const auto& flag : json_get(launch,"required_flags"))
      if (!g.flag(flag.get<std::string>())) return;
    if (g.player.on_floor && glm::distance(g.player.position, point(launch, "p")) < .72f) {
      if (launch.contains("velocity")) g.player.velocity = point(launch, "velocity");
      if (launch.contains("target") && launch.contains("landmark") && launch.value("flight_time",0.f) > 0) {
        active_launch = spec.contains("launch") && &launch == &spec.at("launch") ? "launch" : "return_launch";
        takeoff = g.player.position;
        launched_carrying = cube.held;
        launch_gravity = json_get(g.rec, "mover", json::object()).value("gravity", 17.f);
        launch_age = 0;
      }
      g.player.on_floor = false;
      g.happened("relay", "launch");
      if (launch.contains("id")) {
        const auto id = launch["id"].get<std::string>();
        g.happened("launch", id);
        g.set_flag("launch_" + id);
      }
      if (cube.held) {
        g.happened("relay", "launch_with_cube");
        g.set_flag("launch_with_cube");
      }
    }
  };
  if (spec.contains("launch")) launch_from(spec["launch"]);
  if (spec.contains("return_launch")) launch_from(spec["return_launch"]);
  for (const auto& zone : spec.value("zones", json::array())) {
    const auto mode = zone.value("mode", "");
    if (mode == "scrub") {
      if (in_zone(old_position, zone)) {
        const auto anchors = spec.find("anchors");
        bool cleared = false;
        for (size_t i = 0; i < gates.size(); ++i) {
          if (anchors != spec.end() && i < anchors->size() && (*anchors)[i].is_string()) continue;
          if (gates[i].surface < 0) continue;
          gates[i] = Gate{};
          cleared = true;
        }
        if (cleared) g.happened("relay", "scrub");
        if (zone.value("exit_field", false) && !exit_field_crossed) {
          exit_field_crossed = true;
          g.set_flag("exit_field_crossed");
          g.happened("relay", "exit_field_crossed");
        }
      }
      if (cube.present && in_zone(cube.centre, zone)) {
        cube.held = false;
        cube.velocity = vec3(0);
        cube.centre = ballast.centre = cube_home();
        g.happened("relay", "ballast_scrubbed");
      }
      continue;
    }
    if (!in_zone(old_position, zone)) continue;
    if (mode == "hazard") {
      g.happened("relay", "hazard");
      respawn(g);
      movement = vec3(0);
      return;
    }
    if (mode == "speed" || mode == "bounce") {
      const auto enabled = zone.value("require_flag", "");
      if (!enabled.empty() && !g.flag(enabled)) continue;
    }
    const vec3 heading{movement.x, 0, movement.z};
    if (mode == "speed" && g.player.on_floor && glm::length(heading) > .15f) {
      const vec3 boosted = glm::normalize(heading) * std::clamp(zone.value("speed", 10.5f), 1.f, 40.f);
      g.player.velocity.x = boosted.x;
      g.player.velocity.z = boosted.z;
      if (!g.flag("relay_speed")) {
        g.set_flag("relay_speed");
        g.happened("relay", "speed");
      }
    }
    if (mode == "bounce" && g.player.on_floor) {
      g.player.velocity.y = std::clamp(zone.value("velocity", 8.5f), 1.f, 40.f);
      g.player.on_floor = false;
      if (!g.flag("relay_bounce")) {
        g.set_flag("relay_bounce");
        g.happened("relay", "bounce");
      }
    }
    if (mode == "pulse" && pulse_hot(zone, elapsed)) {
      respawn(g);
      movement = vec3(0);
      return;
    }
  }
  if (const Ray* ray = flow_at(g.player.position + up * .85f)) {
    if (spec["emitter"].value("track_ride", false) && !g.flag("funnel_ridden")) {
      g.set_flag("funnel_ridden");
      g.happened("relay", "funnel_ridden");
    }
    const vec3 steer = glm::clamp(movement, vec3(-1), vec3(1)) * 3.6f;
    g.player.velocity = flow_direction(*ray) * 5.f + steer + up * (json_get(g.rec, "mover", json::object()).value("gravity", 12.f) * dt);
    g.player.on_floor = false;
  }
}

void Relay::launch_velocity(vec3 feet, vec3& velocity, float dt) {
  if (active_launch.empty() || dt <= 0) return;
  const auto& launch = spec.at(active_launch);
  const float duration = launch.at("flight_time").get<float>();
  launch_age = std::min(duration, launch_age + dt);
  vec3 next = glm::mix(takeoff, point(launch, "target"), launch_age / duration);
  next.y += .5f * launch_gravity * launch_age * (duration - launch_age);
  // Sweep the regular player collider through this step of the parabola.
  // Allow the final downward step to register a contact at the destination height.
  if (launch_age == duration && launch.value("contact", "floor") == "floor") next.y -= .001f;
  velocity = (next - feet) / dt;
}

void Relay::check_launch_contact(Game& g, bool crossed) {
  if (active_launch.empty()) return;
  const auto& launch = spec.at(active_launch);
  const auto& body = g.player;
  const bool expired = launch_age >= launch.at("flight_time").get<float>();
  if (!body.on_floor && !body.on_wall && !crossed && !expired) return;
  const auto contact = crossed ? "portal" : body.on_wall ? "wall" : body.on_floor ? "floor" : "air";
  const auto target = point(launch, "target");
  const auto error = glm::distance(body.position, target);
  const auto landmark = launch.at("landmark").get<std::string>();
  const bool hit = launch.value("contact", "floor") == contact && error <= launch.value("tolerance", .15f);
  const auto pos = body.position;
  if (landing_checks.size() == 128) landing_checks.erase(landing_checks.begin());
  landing_checks.push_back({{"landmark", landmark}, {"contact", contact}, {"hit", hit},
                            {"takeoff",{takeoff.x,takeoff.y,takeoff.z}}, {"target",launch.at("target")},
                            {"position",{pos.x,pos.y,pos.z}}, {"error_m",error},
                            {"flight_s",launch_age},{"carrying_at_takeoff",launched_carrying}});
  if (hit) g.set_flag("landed_" + landmark);
  g.happened(hit ? "launch_landed" : "launch_missed", landmark);
  active_launch.clear();
}

bool Relay::tick_ball(Game& g, float dt) {
  if (!spec.contains("energy_ball")) return false;
  const auto& source = spec["energy_ball"];
  const vec3 catcher = point(source, "catcher");
  ball_wait -= dt;
  if (balls.empty() && !ball_caught && ball_wait <= 0)
    balls.push_back({point(source, "p"), glm::normalize(point(source, "dir")) * source.value("speed", 6.f), 0});
  for (size_t i = 0; i < balls.size();) {
    auto& ball = balls[i];
    ball.age += dt;
    vec3 normal(0);
    if (fly(g, ball.centre, ball.velocity, .15f, dt, normal) == 2) ball.velocity = glm::reflect(ball.velocity, normal);
    if (glm::distance(ball.centre, catcher) < .5f) {
      ball_caught = true;
      g.set_flag("ball_caught");
      g.happened("relay", "ball_caught");
      g.sfx("ui_select");
      balls.clear();
      return false;
    }
    if (cooldown <= 0 && glm::distance(ball.centre, g.player.position + up * 1.f) < .55f) {
      balls.clear();
      g.happened("relay", "ball_hit");
      respawn(g);
      return true;
    }
    if (ball.age > source.value("life", 8.f)) {
      balls.erase(balls.begin() + i);
      ball_wait = source.value("period", 1.f);
      g.happened("relay", "ball_spent");
      continue;
    }
    ++i;
  }
  return false;
}

bool Relay::ready_to_exit(const Game& g) const {
  const auto flag = spec.value("exit_flag", "");
  return (!spec.contains("door") || door_open) &&
      (!spec.contains("projector_pickup") || projector_owned) &&
      (!spec.value("require_exit_field", false) || exit_field_crossed) &&
      (!spec.value("require_second_channel", false) || g.flag("second_channel_placed")) &&
      required_flags_met(spec, g) &&
      (flag.empty() || g.flag(flag)) && (!spec.value("require_control", false) || coating_on) &&
      (!spec.contains("ballast_delivery") || delivered_ballast) &&
      (!spec.contains("energy_ball") || ball_caught) &&
      (!spec.contains("incinerator") || !spec.contains("cube") || incinerated) &&
      (!spec.value("require_bridge", false) || moved_bridge) &&
      traversals >= spec.value("required_crossings", 0) && flings >= spec.value("required_flings", 0) &&
      std::all_of(mobile_optics.begin(), mobile_optics.end(), [&](const MobileOptic& sentry) {
        const auto& cfg = spec.at("optics").at("objects")[&sentry - mobile_optics.data()];
        return !cfg.value("required", false) || sentry.disabled;
      });
}

std::string Relay::controls_hint() const {
  const int channels = available_channels(spec, projector_owned);
  if (channels == 0) return has_use() ? "E  USE   R  RESET" : "WASD  WALK   MOUSE  LOOK";
  const auto anchors = spec.value("anchors", json::array());
  if (channels == 1)
    return has_use() ? "L MOUSE  LINK   E  USE   Q  CLEAR   R  RESET" : "L MOUSE  LINK   Q  CLEAR   R  RESET";
  if (anchors.size() > 1 && anchors[1].is_string()) return "L MOUSE  LINK   Q  CLEAR   R  RESET";
  return has_use() ? "L/R MOUSE  LINK   E  USE   Q  CLEAR   R  RESET" : "L/R MOUSE  LINK   Q  CLEAR   R  RESET";
}

std::string Relay::status() const {
  if (message_time > 0 && !message.empty()) return message;
  if (const auto pickup = spec.find("projector_pickup"); pickup != spec.end() && !projector_owned)
    return pickup_tier(*pickup) == 2 ? "Recover the second-channel module" : "Recover the traversal tool";
  if (door_latched) return "Reach the marked exit";
  if (const auto sequence = spec.find("receiver_sequence"); sequence != spec.end() && signal_stage < sequence->size())
    return "Route " + std::to_string(signal_stage + 1) + "/" + std::to_string(sequence->size()) + ": " + (*sequence)[signal_stage].value("name", "receiver");
  if (spec.contains("ballast_delivery") && !delivered_ballast) return "Send ballast through the flow sampler";
  if (spec.contains("energy_ball") && !ball_caught) return "Link the charge into its catcher";
  if (spec.contains("incinerator") && spec.contains("cube") && !incinerated) return "Drop the ballast into the furnace";
  if (spec.contains("receiver")) return receiver_on ? "Receiver powered" : "Receiver offline";
  if (spec.contains("plate")) return plate_down ? "Plate engaged" : "Plate needs ballast";
  if (spec.value("require_control", false) && !coating_on) return "Valve offline";
  if (traversals < spec.value("required_crossings", 0)) {
    if (linked()) return "Step through the linked portals";
    const int channels = available_channels(spec, projector_owned);
    if (channels == 0) return "Use the chamber's portal controls";
    if (channels == 1) return spec.value("single_channel_hint", "Place your portal on a marked panel");
    return "Place both portals";
  }
  return "Reach the marked exit";
}

json Relay::save() const {
  json placed = json::array();
  for (const auto& gate : gates) placed.push_back({gate.surface, {gate.centre.x, gate.centre.y, gate.centre.z}});
  json saved = {{"gates", placed}, {"crossings", traversals}, {"flings", flings}, {"retries", retries},
          {"coating", coating_on}, {"bridge", moved_bridge},
          {"cube", {cube.centre.x, cube.centre.y, cube.centre.z}}, {"held", cube.held}};
  if (spec.value("latch_door", false)) saved["door_latched"] = door_latched;
  if (!active_launch.empty()) saved["flight"] = {{"pad",active_launch},{"takeoff",{takeoff.x,takeoff.y,takeoff.z}},
      {"age",launch_age},{"gravity",launch_gravity},{"carrying",launched_carrying}};
  if (spec.value("latch_receiver", false)) saved["receiver_latched"] = receiver_on;
  if (spec.contains("projector_pickup")) saved["projector_owned"] = projector_owned;
  if (spec.contains("cube") && spec["cube"].value("dispensed", false)) {
    saved["dispensed"] = cube.present;
    saved["cube_velocity"] = {cube.velocity.x, cube.velocity.y, cube.velocity.z};
  }
  if (spec.value("require_exit_field", false)) saved["exit_field_crossed"] = exit_field_crossed;
  if (spec.contains("receiver_sequence")) saved["signal_stage"] = signal_stage;
  if (!mobile_optics.empty()) {
    saved["carried_optic"] = carried_optic;
    for (const auto& obj : mobile_optics)
      saved["mobile_optics"].push_back({{"p",{obj.p.x,obj.p.y,obj.p.z}},
          {"velocity",{obj.velocity.x,obj.velocity.y,obj.velocity.z}},{"disabled",obj.disabled}});
  }
  if (spec.contains("zones")) saved["elapsed"] = elapsed;
  if (spec.contains("ballast_delivery")) saved["ballast_delivered"] = delivered_ballast;
  if (spec.contains("incinerator")) saved["incinerated"] = incinerated;
  if (spec.contains("energy_ball")) {
    saved["ball_caught"] = ball_caught;
    saved["ball_wait"] = ball_wait;
    saved["balls"] = json::array();
    for (const auto& ball : balls)
      saved["balls"].push_back({{ball.centre.x, ball.centre.y, ball.centre.z}, {ball.velocity.x, ball.velocity.y, ball.velocity.z}, ball.age});
  }
  if (spec.contains("scaffold")) {
    saved["scaffold_fraction"] = scaffold_fraction;
    saved["ridden_distance"] = ridden_distance;
    saved["scaffold_moving"] = scaffold_moving;
  }
  if (spec.contains("timed_stop")) {
    saved["stop_panel_seconds"] = stop_panel_seconds;
    saved["cube_velocity"] = {cube.velocity.x, cube.velocity.y, cube.velocity.z};
  }
  if (spec.contains("gel_dropper")) saved["painted_targets"] = painted_targets;
  if (parts()) saved["part"] = {part, cube.present};
  if (spec.contains("health")) saved["health"] = {health, calm, hit_roll};
  if (spec.contains("rockets")) {
    saved["rockets"] = json::array();
    for (const auto& r : rockets)
      saved["rockets"].push_back({{r.centre.x, r.centre.y, r.centre.z}, {r.velocity.x, r.velocity.y, r.velocity.z}, r.age, r.from});
    saved["launchers"] = json::array();
    for (const auto& l : launchers) saved["launchers"].push_back({l.seen, l.clock});
  }
  if (!panes.empty()) saved["panes_broken"] = panes_broken;
  if (spec.contains("scaffold") && spec["scaffold"].value("ping_pong", false)) saved["scaffold_dir"] = scaffold_dir;
  if (spec.contains("chamber_switches")) saved["switch_timers"] = switch_timers;
  return saved;
}

void Relay::restore(Game& g, const json& saved) {
  if (!saved.is_object()) return;
  const float yaw = g.yaw, pitch = g.pitch;
  reset(g);
  if (const auto f = saved.find("flight"); f != saved.end()) {
    auto pad = f->value("pad","");
    if ((pad=="launch" || pad=="return_launch") && spec.contains(pad) && spec[pad].contains("target")) {
      active_launch=pad; takeoff=point(*f,"takeoff"); launch_age=f->value("age",0.f);
      launch_gravity=f->value("gravity",17.f); launched_carrying=f->value("carrying",false);
    }
  }
  if (spec.contains("gel_dropper")) {
    painted_targets = saved.value("painted_targets",std::vector<std::string>{});
    for (const auto& flag : painted_targets) g.set_flag(flag);
  }
  if (spec.contains("scaffold")) {
    scaffold_fraction = std::clamp(saved.value("scaffold_fraction", 0.f), 0.f, 1.f);
    ridden_distance = std::max(0.f, saved.value("ridden_distance", 0.f));
    scaffold_moving = saved.value("scaffold_moving", false);
    scaffold.centre = glm::mix(point(spec["scaffold"], "p"), point(spec["scaffold"], "to"), scaffold_fraction);
  }
  projector_owned = projector_owned || (spec.contains("projector_pickup") && saved.value("projector_owned", false));
  exit_field_crossed = spec.value("require_exit_field", false) && saved.value("exit_field_crossed", false);
  receiver_on = spec.value("latch_receiver", false) && saved.value("receiver_latched", false);
  g.yaw = yaw;
  g.pitch = pitch;
  if (saved.contains("gates") && saved["gates"].size() == 2) for (int i = 0; i < 2; ++i) {
    const auto anchors = spec.find("anchors");
    if (anchors != spec.end() && i < static_cast<int>(anchors->size()) && (*anchors)[i].is_string()) continue;
    const auto& entry = saved["gates"][i];
    const auto idx = entry[0].get<int>();
    if (idx < 0 || idx >= static_cast<int>(surfaces.size())) continue;
    const auto normal = surfaces[idx].normal;
    const vec3 portal_up = fabsf(normal.y) > .5f ? vec3(0, 0, -1) : up;
    gates[i] = {idx, v3(entry[1]), normal, glm::cross(portal_up, normal), portal_up};
  }
  traversals = saved.value("crossings", 0);
  flings = saved.value("flings", 0);
  retries = saved.value("retries", 0);
  if (spec.contains("timed_stop")) {
    stop_panel_seconds = saved.value("stop_panel_seconds", 0.f);
    if (saved.contains("cube_velocity")) cube.velocity = v3(saved["cube_velocity"]);
  }
  coating_on = saved.value("coating", false);
  moved_bridge = saved.value("bridge", false);
  signal_stage = std::min(saved.value("signal_stage", size_t(0)), spec.value("receiver_sequence", json::array()).size());
  elapsed = saved.value("elapsed", 0.f);
  delivered_ballast = saved.value("ballast_delivered", false);
  load_optics(g,saved);
  door_latched = spec.value("latch_door", false) && saved.value("door_latched", false);
  if (spec.contains("cube") && spec["cube"].value("dispensed", false)) {
    cube.present = saved.value("dispensed", false);
    if (saved.contains("cube_velocity")) cube.velocity = point(saved, "cube_velocity");
  }
  if (const auto* list = parts(); list && saved.contains("part")) {
    part = std::min(saved["part"][0].get<size_t>(), list->size());
    cube.present = saved["part"][1].get<bool>();
    for (size_t n = 1; n <= part; ++n) g.set_flag("incinerated_" + std::to_string(n));
  }
  if (const auto it = saved.find("health"); it != saved.end() && spec.contains("health"))
    health = (*it)[0].get<float>(), calm = (*it)[1].get<float>(), hit_roll = (*it)[2].get<float>();
  for (const auto& r : saved.value("rockets", json::array()))
    if (r[3].get<size_t>() < launchers.size()) rockets.push_back({v3(r[0]), v3(r[1]), r[2].get<float>(), r[3].get<size_t>()});
  if (const auto it = saved.find("launchers"); it != saved.end() && it->size() == launchers.size())
    for (size_t i = 0; i < launchers.size(); ++i) launchers[i] = {(*it)[i][0].get<float>(), (*it)[i][1].get<float>()};
  if (const auto it = saved.find("panes_broken"); it != saved.end() && it->size() == panes.size())
    for (size_t i = 0; i < panes.size(); ++i)
      if ((panes_broken[i] = (*it)[i].get<bool>()))
        g.set_flag(spec["glass"][i].value("flag", "broken_" + spec["glass"][i].value("id", "")));
  scaffold_dir = saved.value("scaffold_dir", 1.f);
  if (const auto it = saved.find("switch_timers"); it != saved.end() && it->size() == switch_timers.size())
    switch_timers = it->get<std::vector<float>>();
  if (cube.present && saved.contains("cube")) {
    cube.centre = ballast.centre = point(saved, "cube");
    cube.held = saved.value("held", false);
  }
  if (spec.contains("incinerator") && saved.value("incinerated", false)) {
    incinerated = true;
    cube.present = cube.held = false;
    g.set_flag("incinerated");
  }
  if (spec.contains("energy_ball")) {
    ball_caught = saved.value("ball_caught", false);
    if (ball_caught) g.set_flag("ball_caught");
    ball_wait = saved.value("ball_wait", 0.f);
    for (const auto& ball : saved.value("balls", json::array()))
      balls.push_back({v3(ball[0]), v3(ball[1]), ball[2].get<float>()});
  }
}

namespace {
glm::mat4 pose(vec3 position, vec3 size) {
  return glm::scale(glm::translate(glm::mat4(1), position), size);
}
glm::mat4 portal_pose(const Relay::Gate& gate, float offset) {
  glm::mat4 transform(basis(gate));
  transform[3] = glm::vec4(gate.centre + gate.normal * offset, 1);
  return transform;
}
Material painted(vec3 colour, float glow = 0) {
  Material mat = world_material();
  mat.tint = colour;
  mat.self_lit = .36f;
  mat.glow = glow;
  return mat;
}
void drop_shader(GLuint shader) {
  auto erase = reinterpret_cast<PFNGLDELETESHADERPROC>(SDL_GL_GetProcAddress("glDeleteShader"));
  if (erase) erase(shader);
}
GLuint shader(GLenum type, const char* source) {
  GLuint id = glCreateShader(type);
  glShaderSource(id, 1, &source, nullptr);
  glCompileShader(id);
  GLint ok = 0;
  glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
  if (ok) return id;
  char error[512];
  glGetShaderInfoLog(id, sizeof error, nullptr, error);
  log_line("relay window shader: %s", error);
  drop_shader(id);
  return 0;
}
void drop_target(Target& target) {
  if (target.fbo) {
    glDeleteFramebuffers(1, &target.fbo);
    glDeleteRenderbuffers(1, &target.depth);
    glDeleteTextures(1, &target.tex);
    target = {};
  }
}
void drop_program(GLuint program) {
  auto erase = reinterpret_cast<PFNGLDELETEPROGRAMPROC>(SDL_GL_GetProcAddress("glDeleteProgram"));
  if (erase) erase(program);
}
}

void Relay::make_meshes() {
  if (box.count) return;
  std::vector<Vertex> vertices;
  std::vector<uint32_t> indices;
  const uint8_t white[4] = {255, 255, 255, 255};
  box_add(vertices, indices, vec3(0), vec3(1), white);
  box = mesh_create(vertices, indices);
  vertices.clear();
  indices.clear();
  constexpr int sides = 40;
  for (int i = 0; i <= sides; ++i) {
    const float angle = glm::two_pi<float>() * i / sides;
    for (float scale : {.94f, 1.10f}) {
      Vertex v{{cosf(angle) * width * scale, sinf(angle) * height * scale, 0}, {0, 0, 1}, {0, 0}};
      vertices.push_back(v);
    }
    if (i < sides) {
      const auto n = static_cast<uint32_t>(2 * i);
      for (const auto offset : {0u, 1u, 3u, 0u, 3u, 2u}) indices.push_back(n + offset);
    }
  }
  ring = mesh_create(vertices, indices);
  vertices.clear();
  indices.clear();
  vertices.push_back({{}, {0, 0, 1}, {}});
  for (int i = 0; i <= sides; ++i) {
    const float angle = glm::two_pi<float>() * i / sides;
    vertices.push_back({{cosf(angle) * width, sinf(angle) * height, 0}, {0, 0, 1}, {}});
    if (i < sides) {
      indices.push_back(0);
      indices.push_back(static_cast<uint32_t>(i + 1));
      indices.push_back(static_cast<uint32_t>(i + 2));
    }
  }
  aperture = mesh_create(vertices, indices);
}

vec3 Relay::tint(std::string_view role) const {
  const auto swatch = palette.find(role);
  return swatch == palette.end() ? Material{}.tint : swatch->second;
}

void Relay::draw_props() const {
  if (!box.count) return;
  draw_chamber_devices();
  draw_optics();
  auto draw_box = [&](vec3 p, vec3 s, vec3 t, float glow = 0.f) { ps1_draw(box, painted(t, glow), pose(p, s)); };
  if (spec.contains("scaffold") && !draw_fixture(spec["scaffold"], scaffold.centre)) {
    draw_box(scaffold.centre, scaffold.size, tint("plate_base"));
    const vec3 top = scaffold.centre + up * (scaffold.size.y * .5f + .004f);
    draw_box(top, {scaffold.size.x * .88f, .008f, scaffold.size.z * .85f}, tint("door_body"));
    for (int side : {-1, 1})
      draw_box(top + vec3(side * scaffold.size.x * .47f, 0, 0), {.055f, .011f, scaffold.size.z * .92f}, tint("launcher"), .35f);
  }
  if (spec.contains("timed_stop")) {
    const auto ext = stop_panel.size;
    const bool active = stop_panel_seconds > 0;
    const float angle = active ? 0.f : 1.56f;
    auto pivot = glm::translate(glm::mat4(1.f), stop_panel.centre - up * ext.y * .5f);
    pivot = glm::rotate(pivot, angle, vec3(0,0,1));
    pivot = glm::translate(pivot, up * ext.y * .5f);
    ps1_draw(box, painted(tint("door_body")), glm::scale(pivot, ext));
    ps1_draw(box, painted(tint("channel_a"), .65f),
             glm::scale(glm::translate(pivot, vec3(-ext.x*.52f,ext.y*.33f,0)), vec3(.022f,.09f,ext.z*.84f)));
  }
  if (!projector_owned && spec.contains("projector_pickup")) {
    const auto& pickup = spec["projector_pickup"];
    draw_fixture(pickup, point(pickup, "p"));
  }
  if (coating_on && spec.contains("coated_surface"))
    for (const auto& surface : surfaces) {
      if (surface.id != spec["coated_surface"].get<std::string>()) continue;
      const vec3 mask = glm::abs(surface.normal);
      const vec3 face = surface.centre + surface.normal * (glm::dot(mask, surface.size) * .5f + .002f);
      draw_box(face, surface.size * (vec3(1) - mask) * .94f + mask * .004f, tint("surface_coating"), .23f);
    }
  const auto* list = parts();
  if (cube.present && !draw_fixture(list && part < list->size() && (*list)[part].contains("model") ? (*list)[part] : spec["cube"], cube.centre)) {
    draw_box(cube.centre, vec3(2 * cube_half), tint(cube.mirror ? "mirror_body" : "ballast_body"));
    draw_box(cube.centre + up * .02f, {.657f, .12f, .657f}, tint("ballast_band"));
    draw_box(cube.centre + up * .325f, {.33f, .025f, .33f}, tint(cube.mirror ? "channel_a" : "ballast_mark"), .3f);
  }
  if (door.size.y > 0) {
    const auto& fixture = spec["door"];
    const vec3 base = point(fixture, "p") - up * (door.size.y * .5f);
    const float slide = door_lift * fixture.value("leaf_travel", 1.f);
    if (!draw_fixture(fixture, base, {{"left_leaf", {-slide, 0, 0}}, {"right_leaf", {slide, 0, 0}}})) {
      draw_box(door.centre, door.size, tint("door_body"));
      draw_box(door.centre, {door.size.x + .015f, .10f, door.size.z + .02f},
               tint(door_open ? "door_open" : "door_closed"), .55f);
    }
  }
  if (spec.contains("plate")) {
    const auto& fixture = spec["plate"];
    const vec3 pos = point(fixture, "p");
    if (!draw_fixture(fixture, pos, {{"moving_tread", {0, plate_down ? -.033f : 0.f, 0}}})) {
      draw_box(pos + up * .025f, {1.32f, .05f, 1.32f}, tint("plate_base"));
      draw_box(pos + up * (plate_down ? .045f : .08f), {1.03f, .055f, 1.03f},
               tint(plate_down ? "plate_pressed" : "plate_idle"), .35f);
    }
  }
  if (const auto wire = spec.find("status_path"); wire != spec.end() && wire->is_array()) {
    const vec3 colour = tint(plate_down || door_latched ? "door_open" : "channel_a");
    for (size_t i = 1; i < wire->size(); ++i) {
      const vec3 from = v3((*wire)[i - 1]), to = v3((*wire)[i]);
      const int dots = std::max(1, int(glm::distance(from, to) / .25f));
      const bool climbs = fabsf(to.y - from.y) > .01f;
      for (int n = 0; n < dots; ++n)
        draw_box(glm::mix(from, to, float(n) / dots),
                 climbs ? vec3(.075f, .075f, .024f) : vec3(.075f, .017f, .075f), colour, .8f);
    }
  }
  if (const auto pad = spec.find("return_launch"); pad != spec.end())
    draw_box(point(*pad, "p") + up * .035f, {1.45f, .065f, 1.45f}, tint("launcher"), .5f);
  if (const auto launch = spec.find("launch"); launch != spec.end()) {
    vec3 swatch;
    const bool has_override = read_swatch(json_get(*launch, "colour"), swatch);
    draw_box(point(*launch, "p") + up * .035f, {1.45f, .065f, 1.45f},
             has_override ? swatch : tint("launcher"), .5f);
  }
  if (spec.contains("receiver"))
    draw_box(point(spec["receiver"], "p"), {.48f, .48f, .48f}, tint(receiver_on ? "receiver_on" : "receiver_ready"), .55f);
  if (spec.contains("energy_ball")) {
    draw_box(point(spec["energy_ball"], "catcher"), {.6f, .6f, .6f}, tint(ball_caught ? "receiver_on" : "receiver_ready"), .55f);
    for (const auto& ball : balls) draw_box(ball.centre, vec3(.3f), tint("receiver_on"), .9f);
  }
  for (const auto& source : json_get(spec, "rockets"))
    if (!draw_fixture(source, point(source, "p"))) draw_box(point(source, "p"), vec3(.7f), tint("emitter"), .45f);
  for (const auto& rocket : rockets) draw_box(rocket.centre, vec3(.24f), tint("pulse_hot"), .9f);
  for (size_t i = 0; i < panes.size(); ++i)
    if (i >= panes_broken.size() || !panes_broken[i]) draw_box(panes[i].centre, panes[i].size, {.66f, .82f, .88f}, .12f);
  if (spec.contains("incinerator"))
    draw_box(point(spec["incinerator"], "p"), point(spec["incinerator"], "s") * vec3(1, .05f, 1), tint(incinerated ? "delivery_present" : "delivery_missing"), .5f);
  if (const auto sequence = spec.find("receiver_sequence"); sequence != spec.end())
    for (size_t i = 0; i < sequence->size(); ++i) {
      const auto origin = point((*sequence)[i], "p");
      draw_box(origin, {.55f, .56f, .48f}, tint(i < signal_stage ? "receiver_on" : i == signal_stage ? "receiver_ready" : "receiver_waiting"), .55f);
      for (size_t tick = 0; tick <= i; ++tick)
        draw_box(origin + vec3((tick - i * .5f) * .12f, -.37f, 0), {.05f, .13f, .07f}, tint("receiver_marks"), .65f);
    }
  if (spec.contains("reflector_stand"))
    draw_box(point(spec["reflector_stand"], "p") + up * .016f, {.78f, .025f, .78f}, tint("reflector_stand"), .35f);
  if (spec.contains("flow_load"))
    draw_box(point(spec["flow_load"], "p") + up * .016f, {.87f, .025f, .87f}, tint("flow_load"), .50f);
  if (spec.contains("ballast_delivery"))
    draw_box(point(spec["ballast_delivery"], "p") - up * .29f, {.84f, .033f, .73f}, tint(delivered_ballast ? "delivery_present" : "delivery_missing"), .50f);
  if (spec.contains("control"))
    draw_box(point(spec["control"], "p"), {.30f, .48f, .30f}, tint(coating_on ? "control_on" : "control_off"), .45f);
  for (const auto& zone : spec.value("zones", json::array())) {
    const auto mode = zone.value("mode", "");
    if (mode != "pulse" && mode != "scrub") continue;
    const vec3 p = point(zone, "p"), s = point(zone, "s");
    if (mode == "scrub") {
      const bool across_x = s.x > s.z;
      const vec3 span = across_x ? vec3(s.x, 0, 0) : vec3(0, 0, s.z);
      const vec3 rail = across_x ? vec3(s.x, .026f, .026f) : vec3(.026f, .026f, s.z);
      const vec3 field = tint("scrub_field");
      for (float side : {-1.f, 1.f})
        draw_box(p + span * side * .5f, {.08f, s.y, .08f}, field, .72f);
      for (int line = -2; line <= 2; ++line)
        draw_box(p + up * (line * s.y / 5.f), rail, field, .50f);
      continue;
    }
    const bool hot = pulse_hot(zone, elapsed);
    const vec3 colour = tint(hot ? "pulse_hot" : "pulse_safe");
    for (float side : {-1.f, 1.f})
      draw_box(p + vec3(s.x * side * .5f, .90f, 0), {.10f, 1.50f, .14f}, colour, .84f);
    if (hot) for (float y : {.2f, .70f, 1.2f})
      draw_box(p + up * y, {s.x, .036f, .042f}, colour, .81f);
  }
  if (spec.contains("emitter")) {
    const auto& emitter = spec["emitter"];
    const std::string mode = emitter.value("mode", "beam");
    draw_box(point(emitter, "p") - point(emitter, "dir") * .15f, {.35f, .35f, .35f}, tint("emitter"), .45f);
    for (const auto& bridge : bridges) {
      if (!spec["emitter"].value("upright", false)) {
        draw_box(bridge.centre, bridge.size, tint("bridge"), .42f);
        continue;
      }
      const auto extent = bridge.size;
      const vec3 line{extent.x, .035f, extent.z};
      for (int stripe = 0; stripe <= 10; ++stripe)
        draw_box(bridge.centre + up * extent.y * (stripe / 10.f - .5f), line,
                 tint("bridge"), stripe == 0 || stripe == 10 ? .9f : .32f);
    }
    if (mode != "bridge") for (const auto& ray : rays) {
      const vec3 delta = ray.to - ray.from;
      const float length = glm::length(delta);
      if (length < .01f) continue;
      const vec3 direction = delta / length;
      const vec3 axis = fabsf(direction.y) > .9f ? vec3(1, 0, 0) : up;
      const auto transform = glm::inverse(glm::lookAt((ray.from + ray.to) * .5f, ray.to, axis));
      const float girth = mode == "flow" ? .11f : .05f;
      if (mode == "flow" && emitter.value("helical", false)) {
        const vec3 side = glm::normalize(glm::cross(direction, axis));
        const vec3 perpendicular = glm::cross(side, direction);
        const int steps = std::clamp(static_cast<int>(length * 6.f), 3, 165);
        auto coil = [&](int i, float phase) {
          const float f = i / static_cast<float>(steps);
          const float a = phase + f * length * 1.9f - elapsed * 2.f;
          return ray.from + f * delta + .67f * (cosf(a) * side + sinf(a) * perpendicular);
        };
        for (float phase : {0.f, glm::pi<float>()}) {
          vec3 a = coil(0, phase);
          for (int i = 1; i <= steps; ++i) {
            const vec3 b = coil(i, phase);
            const vec3 tangent = glm::normalize(b - a);
            const vec3 basis_up = fabsf(tangent.y) > .93f ? vec3(1,0,0) : up;
            const auto local = glm::inverse(glm::lookAt((a+b)*.5f,b,basis_up));
            ps1_draw(box, painted(tint("flow"), .68f), glm::scale(local, {.045f,.045f,glm::distance(a,b)}));
            a = b;
          }
        }
        continue;
      }
      ps1_draw(box, painted(tint(mode == "flow" ? "flow" : "beam"), .8f),
               glm::scale(transform, {girth, girth, length}));
    }
  }
}

void Relay::draw() const {
  draw_props();
  for (int i = 0; i < 2; ++i) {
    if (gates[i].surface < 0) continue;
    if (!view_valid[i]) ps1_draw(aperture, painted(tint("portal_unlinked")), portal_pose(gates[i], .013f));
    ps1_draw(ring, painted(tint(channel_tints[i]), .8f), portal_pose(gates[i], .022f));
  }
}

void Relay::render_views(const Game& g, const View& view) {
  make_meshes();
  view_valid = {};
  if (!linked() || view.w <= 0 || view.h <= 0) return;
  if (!window_program) {
    const GLuint vert = shader(GL_VERTEX_SHADER, R"(
      #version 330 core
      layout(location=0) in vec3 position;
      uniform mat4 mvp;
      void main() { gl_Position = mvp * vec4(position, 1.0); }
    )");
    const GLuint frag = shader(GL_FRAGMENT_SHADER, R"(
      #version 330 core
      uniform sampler2D linked_view;
      uniform vec2 resolution;
        uniform vec2 viewport_origin;
      out vec4 colour;
        void main() { colour = vec4(texture(linked_view, (gl_FragCoord.xy - viewport_origin) / resolution).rgb, 1.0); }
    )");
    if (vert && frag) {
      GLuint candidate = glCreateProgram();
      glAttachShader(candidate, vert);
      glAttachShader(candidate, frag);
      glLinkProgram(candidate);
      GLint linked_program = 0;
      glGetProgramiv(candidate, GL_LINK_STATUS, &linked_program);
      if (linked_program) window_program = candidate;
      else drop_program(candidate);
    }
    if (vert) drop_shader(vert);
    if (frag) drop_shader(frag);
    if (!window_program) return;
  }
  GLint target = 0, viewport[4];
  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &target);
  glGetIntegerv(GL_VIEWPORT, viewport);
  if (view_width != view.w || view_height != view.h) {
    view_width = view.w;
    view_height = view.h;
    for (auto& buffer : views) {
      drop_target(buffer);
      buffer = target_create(view_width, view_height);
    }
  }
  const glm::mat4 camera = glm::inverse(view.view);
  for (int i = 0; i < 2; ++i) {
    const auto& entry = gates[i];
    const auto& exit = gates[1 - i];
    if (glm::dot(vec3(camera[3]) - entry.centre, entry.normal) <= .045f) continue;
    const auto rotation = turn(entry, exit);
    glm::mat4 remote = glm::mat4(rotation) * camera;
    remote[3] = glm::vec4(exit.centre + rotation * (vec3(camera[3]) - entry.centre), 1);
    View pass = view;
    pass.view = glm::inverse(remote);
    // Make the destination portal's plane the virtual camera's near plane.
    const glm::vec4 plane_world(exit.normal, -glm::dot(exit.normal, exit.centre + exit.normal * .025f));
    const glm::vec4 plane = glm::transpose(remote) * plane_world;
    const glm::vec4 corner = glm::inverse(pass.proj) *
        glm::vec4(plane.x < 0 ? -1.f : 1.f, plane.y < 0 ? -1.f : 1.f, 1, 1);
    const float divisor = glm::dot(plane, corner);
    if (divisor < .001f) continue;
    const auto clip = plane * (2.f / divisor);
    for (int axis = 0; axis < 4; ++axis) pass.proj[axis][2] = clip[axis] - pass.proj[axis][3];
    glBindFramebuffer(GL_FRAMEBUFFER, views[i].fbo);
    glViewport(0, 0, view.w, view.h);
    ps1_begin(pass);
    world_draw(g.level);
    draw_props();
    ps1_end();
    view_valid[i] = true;
  }
  glBindFramebuffer(GL_FRAMEBUFFER, target);
  glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

void Relay::draw_windows(const View& view) const {
  if (!view_valid[0] && !view_valid[1]) return;
  GLint old_program = 0, old_texture_unit = 0;
  glGetIntegerv(GL_CURRENT_PROGRAM, &old_program);
  glGetIntegerv(GL_ACTIVE_TEXTURE, &old_texture_unit);
  glUseProgram(window_program);
  gl_active_texture(GL_TEXTURE0);
  glUniform1i(glGetUniformLocation(window_program, "linked_view"), 0);
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  glUniform2f(glGetUniformLocation(window_program, "viewport_origin"), float(viewport[0]), float(viewport[1]));
  glUniform2f(glGetUniformLocation(window_program, "resolution"), static_cast<float>(view.w), static_cast<float>(view.h));
  for (int i = 0; i < 2; ++i) {
    if (!view_valid[i]) continue;
    const auto mvp = view.proj * view.view * portal_pose(gates[i], .017f);
    glUniformMatrix4fv(glGetUniformLocation(window_program, "mvp"), 1, GL_FALSE, glm::value_ptr(mvp));
    glBindTexture(GL_TEXTURE_2D, views[i].tex);
    glBindVertexArray(aperture.vao);
    glDrawElements(GL_TRIANGLES, aperture.count, GL_UNSIGNED_INT, nullptr);
  }
  glBindVertexArray(0);
  gl_active_texture(old_texture_unit);
  glUseProgram(old_program);
}

vec3 Relay::channel_colour(size_t channel) const { return tint(channel_tints.at(channel)); }

void Relay::draw_projector(const glm::mat4& camera) const {
  if (!box.count) return;
  const auto appearance = json_get(spec, "appearance");
  const size_t available = static_cast<size_t>(available_channels(spec, projector_owned));
  const auto resource = appearance.is_object() ? appearance.value("projector_model", "") : "";
  if (!resource.empty()) {
    const auto mount = appearance.value("projector_mount", json_get(sidecar(resource), "mount"));
    const auto* model = load_glb(resource, json::object());
    if (model && !model->nodes.empty() && mount.is_object()) {
      const size_t state = (gates[0].surface >= 0 ? 1 : 0) | (gates[1].surface >= 0 ? 2 : 0);
      auto& view = projector_views[state];
      if (!view) {
        view = std::make_unique<Model>(*model);
        const auto channels = mount.value("channels", json::array());
        for (size_t channel = 0; channel < std::min(channels.size(), gates.size()); ++channel) {
          const auto names = channels[channel].value("nodes", std::vector<std::string>{});
          const bool enabled = channel < available;
          const bool active = enabled && (state & (size_t{1} << channel)) != 0;
          for (auto& node : view->nodes) {
            if (std::find(names.begin(), names.end(), node.name) == names.end()) continue;
            node.mat.tint = enabled ? channel_colour(channel) * (active ? 1.f : .45f) : vec3(.16f);
            node.mat.glow = active ? 1.f : 0.f;
            node.mat.self_lit = .28f;
          }
        }
      }
      const auto at = camera * glm::translate(glm::mat4(1), point(mount, "view_offset")) *
          glm::rotate(glm::mat4(1), glm::radians(mount.value("view_yaw_deg", 0.f)), up);
      glClear(GL_DEPTH_BUFFER_BIT);
      model_draw(*view, at);
      const auto hands = appearance.value("projector_hands", "");
      if (!hands.empty())
        if (const auto* grip_model = load_glb(hands, json::object())) model_draw(*grip_model, at);
      return;
    }
  }
  const auto grip = camera * glm::translate(glm::mat4(1), {.23f, -.20f, -.61f}) *
      glm::rotate(glm::mat4(1), .22f, up);
  glDisable(GL_DEPTH_TEST);
  for (const auto& part : projector_parts)
    ps1_draw(box, painted(tint(part.at("swatch").get_ref<const std::string&>())),
             grip * pose(point(part, "p"), point(part, "s")));
  for (size_t channel = 0; channel < std::min(projector_indicators.size(), available); ++channel) {
    const auto& indicator = projector_indicators[channel];
    ps1_draw(box, painted(tint(channel_tints[channel]), gates[channel].surface >= 0 ? .68f : .22f),
             grip * pose(point(indicator, "p"), point(indicator, "s")));
  }
  glEnable(GL_DEPTH_TEST);
}

void Relay::release() {
  if (!box.count) return;
  mesh_free(box);
  mesh_free(ring);
  mesh_free(aperture);
  for (auto& target : views) drop_target(target);
  if (window_program) drop_program(window_program);
  window_program = 0;
}

#include "relay_optics.inc"
#include "relay_chamber_devices.inc"
