#pragma once
#include "tip.h"
#include "speech_voice.h"
#include <atomic>
#include <mutex>
#include <thread>
#include <vector>

class TipFeed {
public:
  enum class State { Off, Connecting, Connected, TipsOnly, Retrying, Rejected, Disconnecting };

  State state() const { return state_; }
  void connect(std::string room, std::string token);
  void disconnect();
  std::vector<StreamTip> drain();
  std::vector<StreamAudience> drain_audience();
  bool chat_connected() const { return chat_; }
  std::string room; // the StreamElements account ID last connected with
  bool activity_connected() const { return activities_; }

private:
  void listen(std::stop_token stop, const std::string& room, const std::string& token);
  std::atomic<State> state_{State::Off};
  std::mutex mutex_;
  std::vector<StreamTip> received_;
  std::vector<StreamAudience> audience_;
  std::atomic<bool> chat_{false}, activities_{false};
  std::jthread worker_;
};
