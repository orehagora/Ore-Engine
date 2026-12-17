#pragma once
#include <nlohmann/json_fwd.hpp>
#include <optional>
#include <unordered_map>
#include <string>

struct StreamTip {
  std::string id, viewer, area, prompt;
  std::string amount, currency, reward;
};

// An approved, completed tip may also be a paid prompt. Unqualified messages remain ordinary tips.
std::optional<StreamTip> read_stream_tip(const nlohmann::ordered_json& message, const std::string& room);

std::optional<StreamTip> read_stream_redeem(const nlohmann::ordered_json& message, const std::string& room);

struct StreamAudience {
  enum Kind { Chat, Subscription, Delete, ClearUser, ClearChat } kind;
  std::string id, viewer, text, user_id;
  std::string provider, colour;
};

// Live colours belong to the viewer, not to a message or to a room worker.
struct ChatColours {
  std::unordered_map<std::string, std::string> selected;
  std::string resolve(const StreamAudience& chat);
};

std::optional<StreamAudience> read_stream_audience(const nlohmann::ordered_json& message, const std::string& room);
