// Included by the game worker, which owns the SDL stream and the sound bank.
#include "doomer_sim.h"
#include "sfx_pcm.h"
#include <SDL3/SDL_audio.h>
#include <cstdlib>
#include <cstring>

namespace Doomer {
class Audio {
  static constexpr int Rate = 48000;
  static constexpr int FramesPerTick = Rate / 60;
  enum class Bus { World, Bed, Nail, Warning, Interface, Transition };
  using Clip = std::span<const unsigned char>;

  struct Voice {
    Clip pcm;
    std::string id, owner;
    Bus bus;
    uint64_t start;
    size_t cursor = 0;
    float left = 1, right = 1;
    bool loop = false;
  };

  SDL_AudioStream* stream = nullptr;
  std::map<std::string, std::vector<Clip>> clips;
  std::map<std::string, size_t> variants;
  std::vector<Voice> voices;
  uint64_t worldFrame = 0, eventFrame = 0;
  float duck = 0, master = 1;
  bool paused = false, inStep = false, timeline = false;
  const bool trace = std::getenv("ORE_DOOMER_AUDIO_TRACE") != nullptr;

  struct Lock {
    SDL_AudioStream* stream;
    explicit Lock(SDL_AudioStream* s) : stream(s) { SDL_LockAudioStream(stream); }
    ~Lock() { SDL_UnlockAudioStream(stream); }
  };

  static bool world(Bus bus) { return bus != Bus::Interface && bus != Bus::Transition; }
  static float gain(float db) { return std::pow(10.f, db / 20.f); }

  static void mix(Voice& voice, float gain, float& left, float& right) {
    int16_t sample;
    std::memcpy(&sample, voice.pcm.data() + voice.cursor, sizeof(sample));
    const float level = sample * (gain / 32768.f);
    left += voice.left * level;
    right += voice.right * level;
    voice.cursor += sizeof(sample);
    if (voice.loop && voice.cursor == voice.pcm.size()) voice.cursor = 0;
  }

  static void SDLCALL fill(void* data, SDL_AudioStream* output, int additional, int) {
    auto& audio = *static_cast<Audio*>(data);
    float block[512];
    int frames = (additional + 7) / 8;
    while (frames > 0) {
      const int count = std::min(frames, 256);
      for (int frame = 0; frame < count; ++frame) {
        const auto live = [&](const Voice& v) {
          return v.cursor < v.pcm.size() &&
            (!world(v.bus) || (!audio.paused && v.start <= audio.worldFrame));
        };
        if (!audio.paused) {
          const bool warning = std::any_of(audio.voices.begin(), audio.voices.end(),
            [&](const Voice& v) { return v.bus == Bus::Warning && live(v); });
          if (warning) audio.duck = std::min(1.f, audio.duck + 1.f / (Rate / 100));
          else audio.duck = std::max(0.f, audio.duck - 1.f / (Rate * 120 / 1000));
        }
        const float nail = gain(-6.f * audio.duck), bed = gain(-8.f * audio.duck);
        float left = 0, right = 0;
        for (auto& v : audio.voices) {
          if (live(v)) mix(v, v.bus == Bus::Bed ? bed : v.bus == Bus::Nail ? nail : 1.f, left, right);
        }
        block[2 * frame] = left * audio.master;
        block[2 * frame + 1] = right * audio.master;
        if (!audio.paused) ++audio.worldFrame;
      }
      if (!SDL_PutAudioStreamData(output, block, count * 2 * sizeof(float))) return;
      std::erase_if(audio.voices, [](const Voice& v) { return v.cursor == v.pcm.size(); });
      frames -= count;
    }
  }

  static void levels(Voice& voice, float db, float pan) {
    const float angle = (std::clamp(pan, -1.f, 1.f) + 1.f) * .7853981634f;
    const float amplitude = gain(-6.f + db) * 1.41421356f;
    voice.left = amplitude * std::cos(angle);
    voice.right = amplitude * std::sin(angle);
  }

  void add(const std::string& id, Bus bus, float db, float pan,
           bool loop = false, const std::string& owner = {}) {
    const auto found = clips.find(id);
    if (found == clips.end() || found->second.empty()) return;
    const auto& bank = found->second;
    const auto start = world(bus) && inStep ? eventFrame : worldFrame;
    Voice voice{bank[variants[id]++ % bank.size()], id, owner, bus, start};
    voice.loop = loop;
    levels(voice, db, pan);
    if (trace) log_line("doomer audio: %s owner=%s sample=%llu db=%.3f pan=%.3f",
                        id.c_str(), owner.c_str(), static_cast<unsigned long long>(start), db, pan);
    voices.push_back(std::move(voice));
  }

  void loop(const std::string& id, Bus bus, bool on, float db = 0, float pan = 0) {
    const auto it = std::find_if(voices.begin(), voices.end(),
      [&](const Voice& v) { return v.loop && v.id == id; });
    if (it == voices.end()) {
      if (on) add(id, bus, db, pan, true);
    } else if (on) levels(*it, db, pan);
    else voices.erase(it);
  }

  void clear(bool hard) {
    std::erase_if(voices, [hard](const Voice& v) {
      return hard || world(v.bus);
    });
    duck = 0;
    timeline = false;
    variants.clear();
    if (trace) log_line("doomer audio: %s reset", hard ? "hard" : "world");
  }

  void spatial_loop(const char* id, const Game& game, glm::vec3 at, float range, bool on) {
    const glm::vec3 offset = at - game.player.position - glm::vec3(0, Game::EYE, 0);
    const glm::vec2 flat(offset.x, offset.z);
    const float distance = glm::length(offset), horizontal = glm::length(flat);
    const float pan = horizontal > .001f ?
      std::clamp(glm::dot(flat / horizontal, glm::vec2(std::cos(game.yaw), -std::sin(game.yaw))), -.8f, .8f) : 0.f;
    const float fringe = std::clamp(1.f - (distance - range) / 3.f, 0.f, 1.f);
    const float db = -24.f * std::min(distance / range, 1.f) + 20.f * std::log10(std::max(fringe, .0001f));
    // Keep a silent out-of-range loop advancing so approaching the source never restarts it.
    loop(id, Bus::Bed, on, db, pan);
  }

public:
  ~Audio() { close(); }

  void open(const Json& bank) {
    close();
    if (!bank.is_object()) return;
    for (const auto& [id, cue] : bank.items()) {
      for (const auto& path : json_get(cue, "files", Json::array())) {
        const auto pcm = sfx_pcm48_mono(path.get<std::string>());
        if (!pcm.empty() && pcm.size() % sizeof(int16_t) == 0) clips[id].push_back(pcm);
        else log_line("doomer audio: invalid 48 kHz mono PCM for %s", id.c_str());
      }
    }
    const SDL_AudioSpec format{SDL_AUDIO_F32, 2, Rate};
    stream = SDL_CreateAudioStream(&format, &format);
    if (!stream || !SDL_SetAudioStreamGetCallback(stream, fill, this) || !sfx_bind_stream(stream)) {
      log_line("doomer audio: could not bind the title mixer: %s", SDL_GetError());
      close();
    }
  }

  void close() {
    if (stream) SDL_DestroyAudioStream(stream);
    stream = nullptr;
    clips.clear();
    voices.clear();
    variants.clear();
    duck = 0;
    worldFrame = eventFrame = 0;
    paused = inStep = timeline = false;
  }

  void begin_step() {
    inStep = true;
    if (!stream) return;
    Lock lock(stream);
    if (paused) return;
    // Leave two fixed ticks of lookahead at low render rates. Consecutive
    // simulation steps, including catch-up steps, stay exactly 800 samples apart.
    eventFrame = timeline && eventFrame + FramesPerTick >= worldFrame ?
      eventFrame + FramesPerTick : worldFrame + 2 * FramesPerTick;
    timeline = true;
  }
  void end_step() { inStep = false; }

  void event(const std::string& id, float db, float pan, const std::string& owner) {
    if (!stream) return;
    Lock lock(stream);
    if (id == "doomer_audio_cancel") {
      if (!owner.empty()) std::erase_if(voices, [&](const Voice& v) { return v.owner == owner; });
      if (trace) log_line("doomer audio: cancelled %s", owner.c_str());
      return;
    }
    if (id == "doomer_audio_cut" || id == "doomer_audio_reset") {
      clear(id == "doomer_audio_reset");
      return;
    }
    Bus bus = Bus::World;
    if (id == "doomer_pause" || id == "doomer_resume" || id == "doomer_confirm") {
      if (id != "doomer_confirm") {
        paused = id == "doomer_pause";
        loop("doomer_pause_bed", Bus::Interface, paused);
      }
      bus = Bus::Interface;
    } else if (id == "doomer_gate" || id == "doomer_gate_accent" || id == "doomer_finish") {
      bus = Bus::Transition;
    } else if (id.starts_with("doomer_warning_")) bus = Bus::Warning;
    else if (id == "doomer_nail") bus = Bus::Nail;
    add(id, bus, db, pan, false, owner);
  }

  void sync(const Game& game) {
    if (!stream || !game.doomer) return;
    Lock lock(stream);
    master = Sfx::master;
    paused = game.pause_on;
    const auto& runtime = *game.doomer;
    const auto& hud = runtime.hud;
    const bool active = hud.activity == Activity::Playing || (paused && runtime.recovery == 0);
    loop("doomer_title_bed", Bus::Interface, hud.screen == Screen::Title);
    loop("doomer_pause_bed", Bus::Interface, paused);
    for (const char* id : {"doomer_play_bed", "doomer_extractor", "doomer_deck", "doomer_furnace"})
      loop(id, Bus::Bed, active);
    spatial_loop("doomer_gate_hum", game, runtime.stage.goal + glm::vec3(0, 1.45f, 0), 14.f, active);
    const auto& vent = runtime.stage.audio_vent;
    if (vent) spatial_loop("doomer_vent", game, *vent, 18.f, active);
    else loop("doomer_vent", Bus::Bed, false);
    if (!paused && active) {
      for (const auto& enemy : runtime.enemies) {
        for (auto& voice : voices) {
          if (voice.owner != enemy.id) continue;
          const auto mix = threat_mix(runtime, game, enemy.at({0, 1.60f, .52f}));
          levels(voice, mix.x, mix.y);
        }
      }
    }
  }
};
}
