#include "floodworks.h"

#include "game.h"
#include "world.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/constants.hpp>
#include <algorithm>
#include <cmath>

namespace Floodworks {
void draw_level(const State& state);

namespace {
const std::string model_path = "res://assets/games/hollow_knight/models/";

struct JointKey {
  float at;
  glm::quat rotation;
};
struct Animation {
  float duration;
  bool loop;
  std::map<int, std::vector<JointKey>> tracks;
};
struct Rig {
  const Model* model = nullptr;
  std::map<std::string, Animation> clips;
};

const Rig& floodworks_rig(const std::string& name) {
  static std::map<std::string, Rig> cache;
  auto [entry, first] = cache.try_emplace(name);
  auto& rig = entry->second;
  if (!first) return rig;
  rig.model = load_glb(model_path + name + ".glb", Json::object());
  if (!rig.model) return rig;
  const auto manifest = read_json(res_path(model_path + name + ".json"));
  if (!manifest.is_object() || !manifest.contains("clips")) return rig;
  for (const auto& [clip_id, clip] : manifest.at("clips").items()) {
    Animation animation{clip.at("duration"), clip.at("loop"), {}};
    if (animation.duration <= 0) continue;
    const auto& channels = clip.at("channels");
    for (int i = 0; i < int(rig.model->nodes.size()); ++i) {
      const auto channel = channels.find(rig.model->nodes[i].name);
      if (channel == channels.end() || channel->empty()) continue;
      auto& track = animation.tracks[i];
      for (const auto& key : *channel) {
        const glm::vec3 degrees{key.at(1), key.at(2), key.at(3)};
        track.push_back({key.at(0), glm::quat(glm::radians(degrees))});
      }
    }
    rig.clips.emplace(clip_id,std::move(animation));
  }
  return rig;
}

glm::quat floodworks_joint_pose(const std::vector<JointKey>& track, float time) {
  const auto next = std::upper_bound(track.begin(),track.end(),time,
      [](float at, const JointKey& key) { return at < key.at; });
  if (next == track.begin()) return track.front().rotation;
  if (next == track.end()) return track.back().rotation;
  const auto before = std::prev(next);
  const float blend = (time - before->at) / (next->at - before->at);
  return glm::slerp(before->rotation,next->rotation,blend);
}

void floodworks_actor(const std::string& id, glm::vec3 point, float scale, int facing,
                      const char* clip, float frames, float progress = -1.f) {
  const auto& rig = floodworks_rig(id);
  if (!rig.model) return;
  auto transform = glm::translate(glm::mat4(1),point);
  transform = glm::rotate(transform,facing > 0 ? -.24f : .24f - glm::pi<float>(),{0,1,0});
  transform = glm::scale(transform,glm::vec3(scale));
  std::map<int, glm::mat4> local;
  auto found = rig.clips.find(clip);
  if (found == rig.clips.end()) found = rig.clips.find("idle");
  if (found != rig.clips.end()) {
    const auto& a = found->second;
    const float time = progress >= 0 ? std::clamp(progress,0.f,1.f) : a.loop
      ? std::fmod(frames / (60.f * a.duration),1.f)
      : std::clamp(frames / (60.f * a.duration),0.f,1.f);
    for (const auto& [i, track] : a.tracks)
      local[i] = node_local(rig.model->nodes[i]) * glm::mat4_cast(floodworks_joint_pose(track,time));
  }
  model_draw(*rig.model,transform,&local);
}

void floodworks_reed(const State& s) {
  const char* clip = "idle";
  float progress = -1;
  if (s.stun) { clip = "hit"; progress = 1.f - s.stun / 45.f; }
  else if (s.pull) { clip = "pull"; progress = 1.f - s.pull / 24.f; }
  else if (s.clamped) clip = "clamp";
  else if (s.sail) clip = "glide";
  else if (s.attack) {
    clip = s.attack >= 11 ? "attack" : "recover";
    progress = s.attack >= 11 ? float(18-s.attack)/7 : float(11-s.attack)/11;
  } else if (!s.floor) {
    clip = s.v.y > .25f ? "jump" : "fall";
    progress = std::clamp(.55f - std::abs(s.v.y) / 16.f,.1f,.55f);
  } else if (s.boots) clip = "brace";
  else if (std::abs(s.v.x) > .4f) clip = "walk";
  floodworks_actor("reed",{s.p.x,s.p.y,0},1.18f,s.facing,clip,float(s.phase) * (std::abs(s.v.x) > 4.6f ? 1.36f : 1.f),progress);
}
}

bool scene(const Game& g, View& v, bool inspection) {
  if (!g.floodworks) return false;
  const auto& s = *g.floodworks;
  const auto& room = s.current();
  constexpr float fov = glm::radians(40.f);
  constexpr float aspect = 4.f / 3.f;
  const float visible_width = std::clamp(room.width + 2.f,12.f,16.f);
  const float half = visible_width * .5f;
  const float focus_x = room.width < visible_width ? room.width * .5f
      : std::clamp(s.p.x + float(s.facing) * 1.2f,half - 1.f,room.width - half + 1.f);
  const float focus_y = std::max(2.f, s.p.y + 1.65f);
  const float distance = half / (aspect * std::tan(fov * .5f));
  const glm::vec3 focus{focus_x,focus_y,0};
  const glm::vec3 offset = inspection ? glm::vec3(distance * .56f,distance * .28f,distance * .80f)
                                    : glm::vec3(0,1.05f,distance);
  v.sky = {.055f,.082f,.115f};
  v.ambient = {.36f,.39f,.45f};
  v.sun = glm::normalize(glm::vec3(-.34f,.72f,.71f));
  v.fog = {18.f,58.f,1.f};
  v.lights.clear();
  v.view = glm::lookAt(focus + offset,focus,{0,1,0});
  v.proj = glm::perspective(fov,aspect,.15f,100.f);
  return true;
}

void render(const Game& g) {
  if (!g.floodworks) return;
  const auto& s = *g.floodworks;
  if (!live_scene(s.page)) return;
  const auto& room = s.current();
  draw_level(s);
  const std::string& room_id = room.id;
  const char* npc = room_id=="01A01" || room_id=="02C03" || room_id=="17B06" ? "vale" :
                    room_id=="08C01" ? "hollis" : room_id=="09A04" ? "daro" :
                    room_id=="06C04" || room_id=="14A01" ? "neri" : nullptr;
  if (npc && !room.fixtures.empty()) {
    const auto at = room.fixtures.back().at;
    floodworks_actor(npc,{at.x + .68f,at.y,-.35f},1.20f,s.p.x >= at.x ? 1 : -1,
                     s.speech_frames ? "speak" : "idle",float(s.phase));
  }
  if (s.on("enemies") && (s.enemy_health || s.enemy_hit)) {
    constexpr std::array<const char*,9> names{"","haul_crawler","skid_fan","ring_warden","lock_beetle",
                                               "flash_jack","drum_tender","wind_meter","basin_latch"};
    const int threat = int(room.threat);
    const int cycle = s.enemy_cycle;
    const char* clip = !s.enemy_health ? "defeat" : s.enemy_hit ? "hit" : cycle >= 80 ? "recover" : cycle >= 55 ? "attack"
                           : cycle >= 32 ? "tell" : cycle >= 16 ? "walk" : "idle";
    const float progress = s.enemy_hit ? float(17-s.enemy_hit)/17 : cycle >= 80 ? float(cycle-80)/45 :
                          cycle >= 55 ? float(cycle-55)/25 : cycle >= 32 ? float(cycle-32)/23 : -1.f;
    if (threat > 0 && threat < int(names.size()))
      floodworks_actor(names[threat],{s.enemy.x,s.enemy.y,0},threat >= 6 ? 2.15f : 1.06f,
                       s.enemy.x <= s.p.x ? 1 : -1,clip,float(s.phase),progress);
  }
  if (s.on("release") && (room_id == "16A06" || room_id == "16B06" || room_id == "16C05")) {
    const int step = room_id == "16A06" ? 1 : room_id == "16B06" ? 2 : 3;
    const bool complete = s.has("release_" + std::to_string(step));
    const char* clip = complete ? "recover" : s.objective >= 2 ? "attack" : s.objective == 1 ? "tell" : "idle";
    const float y = room.fixtures.empty() ? 0.f : room.fixtures.back().at.y;
    floodworks_actor("release_actuator",{room.width*.58f,y - .3f,-1.6f},3.8f,1,clip,float(s.phase));
  }
  floodworks_reed(s);
}
}
