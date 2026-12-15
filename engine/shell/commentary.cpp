#include "commentary.h"
#include "boxes.h"
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <windows.h>

static std::string speech_text(const Json& value, size_t limit) {
  return value.is_string() ? strip_edges(Lib::_text(value, limit)) : "";
}

void Commentary::chat(StreamAudience event, uint64_t now) {
  if (!event.id.empty()) {
    if (event.kind == StreamAudience::Chat && seen_.count(event.id)) return;
    if (seen_.insert(event.id).second) seen_order_.push_back(event.id);
    if (seen_order_.size() > 512) {
      seen_.erase(seen_order_.front());
      seen_order_.pop_front();
    }
  }
  if (event.kind != StreamAudience::Chat) {
    auto removed = [&](const Message& message) {
      return event.kind == StreamAudience::ClearChat ||
             (event.kind == StreamAudience::Delete && message.event.id == event.id) ||
             (event.kind == StreamAudience::ClearUser && !event.user_id.empty() && message.event.user_id == event.user_id);
    };
    std::erase_if(pending_, removed);
    std::erase_if(batch_, removed);
    return;
  }
  event.viewer = speech_text(event.viewer, 30);
  event.text = speech_text(event.text, 150);
  if (event.viewer.empty() || event.text.empty()) return;
  last_chat_ = now;
  lines_.clear();
  if (pending_.size() == 24) pending_.pop_front();
  pending_.push_back({std::move(event), now, ""});
}

void Commentary::observe(const std::string& event, const std::string& what, uint64_t now) {
  if (observations_.size() == 8) observations_.pop_front();
  observations_.push_back({event, what, now});
}

void Commentary::interrupt(uint64_t now) {
  if (speaking_story_ && !voice_.speaking()) ++sentence_;
  voice_.stop();
  speaking_story_ = false;
  next_speech_ = now + 650;
}

void Commentary::thank_subscriber(std::string viewer) {
  if (thanks_.size() == 8) thanks_.pop_front();
  thanks_.push_back(viewer.empty() ? "Thanks for subscribing!" : viewer + ", thanks for subscribing!");
}

void Commentary::request(uint64_t now, const std::string& title) {
  Json chat = Json::array(), observed = Json::array();
  while (!pending_.empty() && batch_.size() < 3) {
    auto& message = pending_.front();
    message.reply_id = "m" + std::to_string(batch_.size() + 1);
    chat.push_back({{"id", message.reply_id}, {"name", message.event.viewer}, {"text", message.event.text}});
    batch_.push_back(std::move(message));
    pending_.pop_front();
  }
  for (const auto& observation : observations_)
    observed.push_back({{"id", "e" + std::to_string(observed.size())}, {"event", observation.event},
                        {"what", observation.what}, {"ago", (now - observation.at) / 1000}});
  observations_.clear();
  Json context = {{"chat", chat}, {"observed", observed}, {"recent", recent_},
                  {"game", {{"name", title}, {"doing", "autoplaying"}}},
                  {"want", std::max<size_t>(1, chat.size())}};
  requested_ = now;
  next_request_ = now + (chat.empty() ? 14000 : 7000);
  auto args = quote_arg(Lib::path_of("res://tools/claude_talk.py")) + " --context " + quote_arg(context.dump(-1, ' ', true));
  SetEnvironmentVariableA("STREAM_ASK_LIVE", "1");
  request_ = std::async(std::launch::async, [args] {
    std::string output;
    if (run_process(claude_python() + " " + args, &output) != 0) return Json();
    output = strip_edges(output);
    return json_parse(output.substr(output.find_last_of('\n') + 1));
  });
}

void Commentary::finish(const Json& result) {
  const auto lines = json_get(result, "lines", Json::array());
  if (batch_.empty()) {
    if (!pending_.empty()) return;
    for (const auto& row : lines) {
      const auto kind = json_get(row, "kind");
      if (kind != "talk" && kind != "react") continue;
      auto text = speech_text(json_get(row, "text"), 160);
      if (!text.empty()) {
        lines_.push_back(std::move(text));
        break;
      }
    }
    return;
  }
  for (const auto& row : lines) {
    if (json_get(row, "kind") != "chat") continue;
    const auto to = speech_text(json_get(row, "to"), 8);
    for (auto& message : batch_)
      if (message.reply_id == to && message.reply.empty()) message.reply = speech_text(json_get(row, "text"), 160);
  }
  pending_.insert(pending_.begin(), std::make_move_iterator(batch_.begin()), std::make_move_iterator(batch_.end()));
  batch_.clear();
}

void Commentary::say(std::string text, uint64_t now) {
  if (voice_.say(text)) {
    caption_ = text;
    if (recent_.size() == 6) recent_.pop_front();
    recent_.push_back(std::move(text));
  }
  next_speech_ = now + 650;
}

void Commentary::tick(uint64_t now, bool active, bool use_claude, bool alert, const std::string& title) {
  if (!active) {
    if (active_since_) interrupt(now);
    active_since_ = 0;
    thanks_.clear();
    lines_.clear();
    batch_.clear();
    requested_ = 0;
  } else if (!active_since_) active_since_ = now;
  if (request_.valid() && request_.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
    auto result = request_.get();
    if (requested_ && active && use_claude) finish(result);
    else if (!batch_.empty()) finish(Json());
    requested_ = 0;
  } else if (requested_ && (now - requested_ >= 4000 || !use_claude)) {
    finish(Json());
    requested_ = 0;
  }
  if (!active || alert || voice_.speaking()) return;
  if (speaking_story_) {
    ++sentence_;
    speaking_story_ = false;
  }
  if (now < next_speech_) return;
  if (!thanks_.empty()) {
    say(std::move(thanks_.front()), now);
    thanks_.pop_front();
    return;
  }
  while (!pending_.empty() && now - pending_.front().at > 20000) pending_.pop_front();
  while (!observations_.empty() && now - observations_.front().at > 20000) observations_.pop_front();

  if (!batch_.empty()) return;
  if (!pending_.empty()) {
    if (use_claude && !request_.valid() && now >= next_request_ && pending_.front().reply.empty()) {
      request(now, title);
      return;
    }
    auto message = std::move(pending_.front());
    pending_.pop_front();
    const auto& viewer = message.event.viewer;
    say(message.reply.empty() ? viewer + ", thanks for chatting."
                              : viewer + ", " + message.reply, now);
    return;
  }
  if (!lines_.empty()) {
    say(std::move(lines_.front()), now);
    lines_.pop_front();
    return;
  }
  if (use_claude && !request_.valid() && now >= next_request_ && !observations_.empty()) {
    request(now, title);
    return;
  }
  if (now - std::max(last_chat_, active_since_) < 12000) return;
  if (stories_.is_null()) {
    stories_ = Lib::read("res://library/streamer_stories.json", Json::array());
    if (!stories_.is_array() || stories_.empty()) stories_ = Lib::read("res://library/stories.json", Json::array());
  }
  if (!stories_.is_array() || stories_.empty()) return;
  auto story = json_get(stories_[story_], "lines", Json::array());
  if (!story.is_array() || sentence_ >= story.size()) {
    story_ = (story_ + 1) % stories_.size();
    sentence_ = 0;
    next_speech_ = now + 5000;
    return;
  }
  say(speech_text(story[sentence_], 240), now);
  speaking_story_ = voice_.speaking();
  if (!speaking_story_) ++sentence_;
}
