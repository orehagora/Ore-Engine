#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "gd.h"
#include "library.h"
#include <windows.h>
#include <bcrypt.h>
#include <mmsystem.h>
#include <SDL3/SDL.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "bcrypt.lib")

class TruthVoice {
public:
  void start() {
    if (server_) return;
    const auto script = res_path("res://tools/voice_server.py");
    const char* env = std::getenv("VELVETVOICE_DIR");
    const Json paths = Json::parse(read_text(res_path("res://local_paths.json")), nullptr, false);
    const std::string velvet = env ? env : paths.is_object() ? paths.value("VELVETVOICE_DIR", std::string()) : std::string();
    const std::string python = velvet.empty() ? "pythonw" : velvet + "/venv/Scripts/pythonw.exe";
    const char* args[] = {python.c_str(), script.c_str(), nullptr};
    server_ = SDL_CreateProcess(args, false);
    if (server_) std::atexit([] { SDL_KillProcess(server_, true); });
  }

  bool running() const {
    int code = 0;
    return server_ && !SDL_WaitProcess(server_, false, &code);
  }

  void beat(uint64_t now) {
    if (!server_ || now < beat_at_) return;
    beat_at_ = now + 5000;
    std::ofstream(res_path("res://library/voice_queue/alive"), std::ios::trunc) << now;
  }

  std::string request(const std::string& speech, const std::string& voice) {
    const std::string text = Lib::censor(speech), in = "|" + text;
    UCHAR hash[20] = {};
    BCryptHash(BCRYPT_SHA1_ALG_HANDLE, nullptr, 0, (PUCHAR)in.data(), (ULONG)in.size(), hash, 20);
    char id[17];
    for (int i = 0; i < 8; i++) snprintf(id + i * 2, 3, "%02x", hash[i]);
    std::string folder = voice;
    for (char& ch : folder)
      if (ch == ' ') ch = '-';
    const std::string wav = res_path("res://assets/voice/voices/" + folder + "/" + id + ".wav");
    if (running() && !std::filesystem::exists(wav))
      write_atomic(res_path(std::string("res://library/voice_queue/0_") + id + folder + ".json"),
                   nlohmann::ordered_json{{"text", text}, {"instruct", ""}, {"voice", voice}}.dump());
    return wav;
  }

  bool play(const std::string& wav, uint64_t now) {
    std::ifstream f(wav, std::ios::binary);
    unsigned char head[44] = {};
    f.read(reinterpret_cast<char*>(head), sizeof head);
    const uint32_t rate = head[28] | head[29] << 8 | head[30] << 16 | static_cast<uint32_t>(head[31]) << 24;
    std::error_code ec;
    const auto size = std::filesystem::file_size(wav, ec);
    if (!f || ec || !rate || !PlaySoundW(std::filesystem::path(wav).c_str(), nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT)) return false;
    until_ = now + (size - 44) * 1000 / rate;
    return true;
  }

  bool speaking(uint64_t now) const { return now < until_; }

private:
  static inline SDL_Process* server_ = nullptr;
  uint64_t beat_at_ = 0, until_ = 0;
};
