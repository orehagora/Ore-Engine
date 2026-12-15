#pragma once
// stream/sfx.gd: sounds by id from assets/sounds/sounds.json and the streamer's voice. WAV files read at run time with
// SDL3 audio; a missing sound is silent, never an error. Same volumes and overlap rules: every play() is a player of
// its own (they overlap), one loop per channel, one voice (a line cuts in only when urgent).
// The voice: lines rendered by VelvetVoice (tools/voice_server.py) into assets/voice. The voice switch is off, as in sfx.gd (owner,
// 25 Nov 2026); switched on, only lines already rendered are said: Ore Engine never starts the voice server nor
// asks it for a line.
#include "gd.h"
#include "ore_api.h"
#include "world.h"
#include <map>

struct SDL_AudioStream;
void audio_close();
const char* audio_driver(); // the SDL audio driver in use ("" before the first sound; "dummy" in every automated run)
float mic_open(float rms, float prev, float dt, float gate, float gain, float up = 30, float down = 8);
float voice_rms(const int16_t* x, int frames, int channels, int freq, double t);
float mic_level();

struct Sfx {
  ORE_API static bool voice;          // THE VOICE SWITCH (sfx.gd `voice`)
  ORE_API static float master;        // the Master bus volume, 0..1 (the pause menu's VOLUME; Godot's AudioServer bus 0)
  void set_master(float v);   // every sound playing now follows at once
  static const Json BRIDGES;  // neutral bridges between the story and chat
  GodotRng* rng = nullptr;    // the stream's random numbers (Godot has one global generator)
  std::string persona, said;  // said: the line being spoken now (the caption)
  Json _personas;
  std::vector<std::string> queued; // every .wav handed to the audio device, in order (checked by the tests)

  virtual ~Sfx();
  void setup(); // _ready
  void set_voice(const std::string& persona_id, const Json& voice_name); // a VelvetVoice voice name; "" = the owner's own
  void warm(const std::string& event, const Json& fill);
  void process(float delta);
  std::string _file(const std::string& text);
  Json _job(const std::string& text);
  Json _pick(const Json& items, const std::string& key); // null when empty
  virtual void play(const std::string& id, float volume_db = 0, float pan = 0); // pan -1 left .. 1 right (positional_audio, game.h sfx_at)
  void preload(const std::string& id); // reads a sound's files ahead (off the render thread)
  void loop(const std::string& channel, const std::string& id, float volume_db = -12);
  virtual bool speak(const std::string& text, bool urgent = false, float wait = 30);
  virtual Json say(const std::string& event, bool urgent = false, const Json& fill = Json::object(), float wait = 12);
  std::string answer(const std::string& viewer, const std::string& message);
  virtual bool has_line(const std::string& text);
  virtual void prepare(const std::string& text, int priority = 3);
  Json pool(const std::string& event);
  std::string line(const std::string& event, const Json& fill = Json::object());
  virtual std::string word();
  virtual bool talking();
  bool pending() const { return !_waiting.empty(); }
  void hush();
  virtual float voice_level();
  bool say_file(const std::string& path);
  void preload_file(const std::string& path);

  Json _sounds;
  std::map<std::string, Json> _bags; // key -> lines not used yet this round
  std::string _voice_name; // "" = the owner's own voice (assets/voice/cache)
  Json _waiting = Json::array(); // [{"text", "file", "until": msec}]
  double _voice_t = 0;
  float _open = 0, _gate = 0.02f, _gain = 5, _up = 30, _down = 14;

private:
  struct Playing { SDL_AudioStream* s; std::string file; bool loop; float gain = 1; }; // gain: its own, before the Master bus
  std::vector<Playing> _players;
  std::map<std::string, Playing> _loops;
  Playing _voice{};
  void _play(const std::string& text, const std::string& file);
  SDL_AudioStream* _start(const std::string& file, float volume_db, bool loop, float pan = 0);
};

std::string format(std::string text, const Json& fill); // String.format({"key": value})
std::string line_text(const Json& l);                   // a personality line: a string or {"say", "chat"}
