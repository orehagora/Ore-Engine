#pragma once
#include "gd.h"
#include "tip_feed.h"
#include <deque>
#include <future>
#include <unordered_set>

class Commentary {
public:
  void chat(StreamAudience event, uint64_t now);
  void observe(const std::string& event, const std::string& what, uint64_t now);
  void interrupt(uint64_t now);
  void thank_subscriber(std::string viewer);
  void tick(uint64_t now, bool active, bool use_claude, bool alert, const std::string& title);
  void volume(float gain) { voice_.volume(gain); }
  std::string caption() const { return voice_.speaking() ? caption_ : ""; }

private:
  struct Message {
    StreamAudience event;
    uint64_t at;
    std::string reply;
    std::string reply_id;
  };
  struct Observation {
    std::string event, what;
    uint64_t at;
  };
  TipVoice voice_;
  Json stories_;
  std::deque<Message> pending_, batch_;
  std::deque<Observation> observations_;
  std::deque<std::string> thanks_, lines_, recent_;
  std::unordered_set<std::string> seen_;
  std::deque<std::string> seen_order_;
  std::future<Json> request_;
  uint64_t last_chat_ = 0, next_speech_ = 0, next_request_ = 0, requested_ = 0, active_since_ = 0;
  size_t story_ = 0, sentence_ = 0;
  bool speaking_story_ = false;
  std::string caption_;

  void request(uint64_t now, const std::string& title);
  void finish(const Json& result);
  void say(std::string text, uint64_t now);
};
