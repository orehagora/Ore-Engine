#pragma once
#include <string>

class TipVoice {
public:
  explicit TipVoice(bool alternate = false) : alternate_(alternate) {}
  TipVoice(const TipVoice&) = delete;
  ~TipVoice();
  bool say(const std::string& text);
  bool speaking() const;
  void stop();
  void volume(float gain);

private:
  struct Impl;
  Impl* impl_ = nullptr;
  bool alternate_;
  float gain_ = 1.0f;
};
