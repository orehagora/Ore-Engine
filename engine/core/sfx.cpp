#include "sfx.h"
#include "sfx_pcm.h"
#include "library.h"
#include "log.h"
#include <windows.h>
#include <bcrypt.h>
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <mutex>

bool Sfx::voice = false; // owner, 25 Nov 2026: "just have no voice for now"
float Sfx::master = 1;

void Sfx::set_master(float v) { // pause.gd apply: AudioServer.set_bus_volume_db(0, linear_to_db(volume))
  master = std::clamp(v, 0.0f, 1.0f);
  for (Playing* p : {&_voice})
    if (p->s) SDL_SetAudioStreamGain(p->s, p->gain * master);
  for (auto& p : _players) SDL_SetAudioStreamGain(p.s, p.gain * master);
  for (auto& [c, p] : _loops) SDL_SetAudioStreamGain(p.s, p.gain * master);
}
const Json Sfx::BRIDGES = {{"out_question", {"One second, a question.", "Hang on, someone is asking."}},
                           {"out_comment", {"Hang on, chat.", "One second, reading this."}},
                           {"out_prompt", {"Oh, let me read this.", "Hold on, this one is different."}},
                           {"out_many", {"Lots of messages, one second.", "Okay, a few of you."}},
                           {"also", {"And,", "Also,"}},
                           {"back", {"Back to {recap}.", "So, {recap}."}},
                           {"link", {"Funny you say that.", "That fits, actually."}}};
static const char* CACHE = "res://assets/voice/cache";
static const char* VOICED = "res://assets/voice/voices"; // <voice name with dashes>/<id>.wav

static SDL_AudioDeviceID g_dev;
struct Wav { SDL_AudioSpec spec{}; std::vector<uint8_t> data; };
static std::map<std::string, Wav> g_wavs; // _cache: path -> samples ("" data = could not be read)
static std::mutex g_wavs_lock;            // a prompt's build thread reads its music ahead (Sfx::preload)

void audio_close() {
  if (g_dev) SDL_CloseAudioDevice(g_dev), g_dev = 0, SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

const char* audio_driver() {
  const char* d = g_dev ? SDL_GetCurrentAudioDriver() : nullptr;
  return d ? d : "";
}

static const Wav& wav(const std::string& path) {
  std::lock_guard lock(g_wavs_lock);
  if (!g_wavs.count(path)) {
    Wav& w = g_wavs[path];
    Uint8* buf = nullptr;
    Uint32 len = 0;
    if (SDL_LoadWAV(res_path(path).c_str(), &w.spec, &buf, &len)) w.data.assign(buf, buf + len), SDL_free(buf);
  }
  return g_wavs[path];
}

std::span<const unsigned char> sfx_pcm48_mono(const std::string& path) {
  const auto& w = wav(path);
  if (w.spec.freq != 48000 || w.spec.channels != 1 || w.spec.format != SDL_AUDIO_S16LE) return {};
  return w.data;
}

bool sfx_bind_stream(SDL_AudioStream* stream) {
  return g_dev && SDL_BindAudioStream(g_dev, stream);
}

std::string format(std::string text, const Json& fill) {
  for (auto& [k, v] : fill.items()) text = replace_all(text, "{" + k + "}", v.is_string() ? v.get<std::string>() : v.dump());
  return text;
}

std::string line_text(const Json& l) { return l.is_object() ? l.value("say", "") : l.is_string() ? l.get<std::string>() : ""; }

Sfx::~Sfx() {
  for (auto& p : _players) SDL_DestroyAudioStream(p.s);
  for (auto& [c, p] : _loops) SDL_DestroyAudioStream(p.s);
  if (_voice.s) SDL_DestroyAudioStream(_voice.s);
}

void Sfx::setup() {
  _sounds = Lib::read("res://assets/sounds/sounds.json", Json::object());
  _personas = Lib::read(Lib::PERSONAS, Json::object());
  if (!g_dev && SDL_InitSubSystem(SDL_INIT_AUDIO)) g_dev = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
  Json t = Lib::read("res://library/tune.json", Json::object());
  _gate = t.value("mouth_gate", _gate), _gain = t.value("mouth_gain", _gain), _up = t.value("mouth_attack", _up), _down = t.value("mouth_release", _down);
  if (!g_dev) log_line("no audio device: %s", SDL_GetError());
  else log_line("audio: %s driver", audio_driver());
}

void Sfx::set_voice(const std::string& persona_id, const Json& voice_name) {
  persona = persona_id;
  // Records saved before 7 Dec 2026 hold the old pitch shift [Hz, formant ratio]: read it as the voice that replaced it.
  static const std::map<int, std::string> OLD = {{80, "monster"}, {100, "old wizard"}, {135, "hype streamer"}, {215, "cosy streamer"}, {250, "kid girl"}};
  _voice_name = voice_name.is_string() ? voice_name.get<std::string>() : "";
  if (voice_name.is_array() && voice_name.size() == 2 && voice_name[0].is_number() && OLD.count((int)std::round(voice_name[0].get<double>())))
    _voice_name = OLD.at((int)std::round(voice_name[0].get<double>()));
  _bags.clear();
  // sfx.gd warms every fixed line of the personality here (asks the voice server): Ore Engine asks for nothing
}

void Sfx::warm(const std::string&, const Json&) {} // asks the voice server for lines: never from Ore Engine

void Sfx::process(float delta) {
  _voice_t += delta;
  float rms = 0;
  if (talking()) {
    const Wav& w = wav(_voice.file);
    rms = w.spec.format != SDL_AUDIO_S16 ? _gate + 0.5f / _gain
                                         : voice_rms((const int16_t*)w.data.data(), (int)w.data.size() / (2 * w.spec.channels), w.spec.channels, w.spec.freq, _voice_t);
  }
  _open = mic_open(rms, _open, delta, _gate, _gain, _up, _down);
  for (auto it = _players.begin(); it != _players.end();)
    if (SDL_GetAudioStreamQueued(it->s) <= 0 && SDL_GetAudioStreamAvailable(it->s) <= 0) SDL_DestroyAudioStream(it->s), it = _players.erase(it);
    else ++it;
  for (auto& [c, p] : _loops) { // another round goes in once less than a second is left
    const Wav& w = wav(p.file);
    if (SDL_GetAudioStreamQueued(p.s) < w.spec.freq * w.spec.channels * (int)SDL_AUDIO_BYTESIZE(w.spec.format))
      SDL_PutAudioStreamData(p.s, w.data.data(), (int)w.data.size());
  }
  // A line that was being rendered has arrived: say it, unless the moment has passed.
  if (voice && !_waiting.empty() && !talking()) {
    Json w = _waiting[0];
    if (SDL_GetTicks() > w["until"].get<uint64_t>()) _waiting.erase(0);
    else if (std::filesystem::exists(res_path(w["file"]))) _waiting.erase(0), _play(w["text"], w["file"]);
  }
}

// The voice only ever gets censored text (Lib.censor), so the file of a line is that of its censored words.
std::string Sfx::_file(const std::string& text) {
  std::string in = json_get(json_get(_personas, persona, Json::object()), "instruct", "").get<std::string>() + "|" + Lib::censor(text);
  UCHAR hash[20] = {};
  static BCRYPT_ALG_HANDLE sha1;
  if (!sha1) BCryptOpenAlgorithmProvider(&sha1, BCRYPT_SHA1_ALGORITHM, nullptr, 0);
  BCryptHash(sha1, nullptr, 0, (PUCHAR)in.data(), (ULONG)in.size(), hash, 20); // String.sha1_text()
  char id[17];
  for (int i = 0; i < 8; i++) snprintf(id + i * 2, 3, "%02x", hash[i]);
  if (_voice_name.empty()) return std::string(CACHE) + "/" + id + ".wav";
  return std::string(VOICED) + "/" + replace_all(_voice_name, " ", "-") + "/" + id + ".wav";
}

Json Sfx::_job(const std::string& text) {
  return {{"text", Lib::censor(text)}, {"instruct", json_get(json_get(_personas, persona, Json::object()), "instruct", "")}, {"voice", _voice_name}};
}

SDL_AudioStream* Sfx::_start(const std::string& file, float volume_db, bool loop, float pan) {
  const Wav& w = wav(file);
  if (w.data.empty() || !g_dev) return nullptr;
  // panned: a 16-bit mono or stereo sound as stereo with a gain a side (equal power); shortcut: other formats play centred
  const bool panned = pan != 0 && w.spec.format == SDL_AUDIO_S16 && (w.spec.channels == 1 || w.spec.channels == 2);
  SDL_AudioSpec out = w.spec;
  std::vector<int16_t> lr;
  if (panned) {
    const float a = (std::clamp(pan, -1.0f, 1.0f) + 1) * 0.7853982f, gl = cosf(a) * 1.4142f, gr = sinf(a) * 1.4142f;
    const int16_t* in = (const int16_t*)w.data.data();
    const size_t frames = w.data.size() / (2 * w.spec.channels);
    lr.resize(frames * 2);
    for (size_t i = 0; i < frames; i++) {
      const float l = in[i * w.spec.channels], r = in[i * w.spec.channels + w.spec.channels - 1];
      lr[i * 2] = (int16_t)std::clamp(l * gl, -32768.0f, 32767.0f), lr[i * 2 + 1] = (int16_t)std::clamp(r * gr, -32768.0f, 32767.0f);
    }
    out.channels = 2;
  }
  SDL_AudioStream* s = SDL_CreateAudioStream(&out, &out);
  SDL_SetAudioStreamGain(s, powf(10.0f, volume_db / 20.0f) * master);
  if (panned) SDL_PutAudioStreamData(s, lr.data(), (int)(lr.size() * 2));
  else SDL_PutAudioStreamData(s, w.data.data(), (int)w.data.size());
  if (!loop) SDL_FlushAudioStream(s);
  SDL_BindAudioStream(g_dev, s);
  queued.push_back(file);
  return s;
}

void Sfx::_play(const std::string& text, const std::string& file) {
  if (wav(file).data.empty()) return;
  said = Lib::censor(text); // also the caption
  if (_voice.s) SDL_DestroyAudioStream(_voice.s);
  _voice = {_start(file, 0, false), file, false, 1};
  _voice_t = 0;
}

bool Sfx::say_file(const std::string& path) {
  _play("", path);
  return _voice.s && _voice.file == path;
}

void Sfx::preload_file(const std::string& path) { wav(path); }

// The next item of a shuffled round: nothing comes up twice until the whole list has been used.
Json Sfx::_pick(const Json& items, const std::string& key) {
  if (!items.is_array() || items.empty()) return Json();
  Json& bag = _bags[key];
  if (!bag.is_array() || bag.empty()) {
    bag = items;
    for (int i = (int)bag.size() - 1; i >= 1; i--) std::swap(bag[i], bag[rng->next() % (i + 1)]); // Array.shuffle
  }
  Json out = bag.back();
  bag.erase(bag.size() - 1);
  return out;
}

void Sfx::preload(const std::string& id) {
  for (auto& f : json_get(json_get(_sounds, id, Json::object()), "files", Json::array())) wav(f);
}

void Sfx::play(const std::string& cue, float volume_db, float pan) {
  size_t at = cue.find('@'); // "id@n": n semitones up (a line clear's size, a combo's step)
  std::string id = cue.substr(0, at);
  Json file = _pick(json_get(json_get(_sounds, id, Json::object()), "files", Json::array()), id);
  if (!file.is_string() || wav(file).data.empty()) return;
  if (SDL_AudioStream* s = _start(file, volume_db, false, pan)) {
    if (at != std::string::npos) SDL_SetAudioStreamFrequencyRatio(s, powf(2.0f, (float)std::clamp(atof(cue.c_str() + at + 1), -24.0, 24.0) / 12.0f));
    _players.push_back({s, file, false, powf(10.0f, volume_db / 20.0f)});
  }
}

// One looping sound per channel ("music", "ambience"); an empty id stops it.
void Sfx::loop(const std::string& channel, const std::string& id, float volume_db) {
  if (_loops.count(channel)) SDL_DestroyAudioStream(_loops[channel].s), _loops.erase(channel);
  size_t at = id.find('@');
  Json files = json_get(json_get(_sounds, id.substr(0, at), Json::object()), "files", Json::array());
  if (files.empty() || wav(files[0]).data.empty()) return;
  if (SDL_AudioStream* s = _start(files[0], volume_db, true)) {
    if (at != std::string::npos) SDL_SetAudioStreamFrequencyRatio(s, powf(2.0f, (float)std::clamp(atof(id.c_str() + at + 1), -24.0, 24.0) / 12.0f));
    _loops[channel] = {s, files[0], true, powf(10.0f, volume_db / 20.0f)};
  }
}

// Says any text. Already rendered: it plays now (cutting in if urgent) and this returns true. Not rendered: it is
// said if it arrives within `wait` seconds; returns false.
bool Sfx::speak(const std::string& text, bool urgent, float wait) {
  if (text == "" || !voice) return false;
  std::string file = _file(text);
  if (std::filesystem::exists(res_path(file))) {
    if (talking() && !urgent) return false;
    _play(text, file);
    return true;
  }
  // sfx.gd asks the voice server for it here (_request): Ore Engine does not
  bool waiting = false;
  for (auto& w : _waiting) waiting |= w["text"] == text;
  if (wait > 0 && !waiting) _waiting.push_back({{"text", text}, {"file", file}, {"until", SDL_GetTicks() + (uint64_t)(wait * 1000)}});
  return false;
}

// One of the personality's lines for an event, with {thing} and {name} filled in. Small talk only uses lines that
// are ready. Returns the line ({"text", "chat"?}) or {}.
Json Sfx::say(const std::string& event, bool urgent, const Json& fill, float wait) {
  if (!voice || (talking() && !urgent)) return Json::object();
  Json lines = json_get(json_get(json_get(_personas, persona, Json::object()), "lines", Json::object()), event, Json::array());
  if (wait <= 0) { // small talk: whatever is ready
    Json ready = Json::array();
    for (auto& l : lines)
      if (std::filesystem::exists(res_path(_file(format(line_text(l), fill))))) ready.push_back(l);
    lines = ready;
  }
  Json line = _pick(lines, persona + event + (wait <= 0 ? "true" : "false"));
  if (line.is_null()) return Json::object();
  Json out = {{"text", format(line_text(line), fill)}};
  if (line.is_object()) out["chat"] = line["chat"];
  speak(out["text"], urgent, wait);
  return out;
}

// The answer to something a viewer typed: the first rule of the personality whose words appear in the message,
// otherwise a general acknowledgement. The viewer is always answered by name.
std::string Sfx::answer(const std::string& viewer, const std::string& message) {
  Json p = json_get(_personas, persona, Json::object());
  std::u32string in = u32(replace_all(to_lower(message), "?", " ? ")), cut; // RegEx "[^a-z0-9'?]+" -> " "
  for (char32_t c : in) {
    bool keep = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '\'' || c == '?';
    if (keep) cut += c;
    else if (cut.empty() || cut.back() != U'\x01') cut += U'\x01';
  }
  std::string text = " " + replace_all(u8(cut), "\x01", " ") + " ";
  Json options = json_get(p, "any", Json::array({"Thanks, {name}."}));
  for (auto& rule : json_get(p, "answers", Json::array())) { // whole words only: "yo" must not answer "you"
    bool hit = false;
    for (auto& w : rule["if"]) hit = hit || contains(text, w == "?" ? std::string("?") : " " + w.get<std::string>() + " ");
    if (hit) { options = rule["say"]; break; }
  }
  return format(line_text(_pick(options, persona + options.dump())), {{"name", viewer}});
}

bool Sfx::has_line(const std::string& text) { return voice && std::filesystem::exists(res_path(_file(text))); } // voice off: nothing is ever ready

void Sfx::prepare(const std::string&, int) {} // asks the voice server to render a line: never from Ore Engine

Json Sfx::pool(const std::string& event) {
  return json_get(json_get(json_get(_personas, persona, Json::object()), "lines", Json::object()), event, json_get(BRIDGES, event, Json::array()));
}

std::string Sfx::line(const std::string& event, const Json& fill) {
  Json l = _pick(json_get(json_get(json_get(_personas, persona, Json::object()), "lines", Json::object()), event, Json::array()), persona + event + "line");
  return l.is_null() ? "" : format(line_text(l), fill);
}

bool Sfx::talking() { return _voice.s && (SDL_GetAudioStreamQueued(_voice.s) > 0 || SDL_GetAudioStreamAvailable(_voice.s) > 0); }

static float voice_at(const Wav& w, SDL_AudioStream* s) { // seconds played of the voice line
  int queued = SDL_GetAudioStreamQueued(s), rate = w.spec.freq * w.spec.channels * SDL_AUDIO_BYTESIZE(w.spec.format);
  return rate ? (float)((int)w.data.size() - queued) / rate : 0;
}

// The word being spoken right now (for the caption), from how far through the line the voice is.
std::string Sfx::word() {
  if (!talking() || said == "") return "";
  const Wav& w = wav(_voice.file);
  int rate = w.spec.freq * w.spec.channels * SDL_AUDIO_BYTESIZE(w.spec.format);
  float length = rate ? (float)w.data.size() / rate : 0;
  std::vector<std::string> words = split(said, " ");
  double at = voice_at(w, _voice.s) / std::max(length, 0.1f) * (ulen(said) + words.size());
  for (auto& x : words)
    if ((at -= ulen(x) + 1) <= 0) return x;
  return words.empty() ? "" : words.back();
}

void Sfx::hush() {
  if (_voice.s) SDL_DestroyAudioStream(_voice.s);
  _voice = {};
  _open = 0;
  _waiting = Json::array();
}

// 0..1 loudness of the voice right now: drives the streamer's mouth (Godot reads the bus peak; here the samples).
float mic_open(float rms, float prev, float dt, float gate, float gain, float up, float down) {
  float want = std::clamp((rms - gate) * gain, 0.0f, 1.0f);
  return prev + (want - prev) * std::min(1.0f, (want > prev ? up : down) * dt);
}

float voice_rms(const int16_t* x, int frames, int channels, int freq, double t) {
  int a = std::max(0, (int)((t - 0.02) * freq)), b = std::min(frames, (int)((t + 0.02) * freq));
  double sum = 0;
  for (int i = a; i < b; i++) sum += (double)x[i * channels] * x[i * channels];
  return b > a ? (float)sqrt(sum / (b - a)) / 32768.0f : 0.0f;
}

float mic_level() {
  static SDL_AudioStream* mic;
  static bool tried;
  static float gate = 0.015f, gain = 6, rms, open;
  static uint64_t last;
  if (!g_dev) return 0;
  if (!tried) {
    tried = true;
    if (!strcmp(audio_driver(), "dummy")) return 0;
    Json t = Lib::read("res://library/tune.json", Json::object());
    gate = t.value("voice_gate", gate), gain = t.value("voice_gain", gain);
    SDL_AudioSpec spec{SDL_AUDIO_F32, 1, 16000};
    mic = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_RECORDING, &spec, nullptr, nullptr);
    if (mic) SDL_ResumeAudioStreamDevice(mic), log_line("microphone open: the streamer's mouth follows it");
  }
  if (!mic) return 0;
  if (SDL_GetAudioStreamAvailable(mic) > 8000 * 4) SDL_ClearAudioStream(mic);
  float buf[1024];
  double sum = 0;
  int n = 0;
  for (int got; (got = SDL_GetAudioStreamData(mic, buf, sizeof buf)) > 0; n += got / 4)
    for (int i = 0; i < got / 4; i++) sum += buf[i] * buf[i];
  if (n) rms = (float)sqrt(sum / n);
  uint64_t now = SDL_GetTicksNS();
  float dt = last ? (now - last) / 1e9f : 0;
  last = now;
  return open = mic_open(rms, open, dt, gate, gain);
}

float Sfx::voice_level() { return std::max(mic_level(), talking() ? _open : 0.0f); }
