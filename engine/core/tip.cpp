#include "tip.h"
#include "gd.h"
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <string_view>

static std::string field(const Json& obj, const char* key) {
  auto it = obj.find(key);
  return it != obj.end() && it->is_string() ? it->get<std::string>() : std::string{};
}

std::string ChatColours::resolve(const StreamAudience& chat) {
  const auto identity = chat.provider + ":" + (chat.user_id.empty() ? "name:" + to_lower(chat.viewer) : "id:" + chat.user_id);
  if (!chat.colour.empty()) return selected[identity] = chat.colour;
  auto found = selected.find(identity);
  return found == selected.end() ? std::string{} : found->second;
}

std::optional<StreamAudience> read_stream_audience(const Json& message, const std::string& room) {
  if (room.empty() || field(message, "type") != "message") return {};
  const auto data = message.find("data");
  if (data == message.end() || !data->is_object()) return {};
  const auto topic = field(message, "topic");
  if (topic == "channel.chat" && field(message, "room") == room) {
    const auto event = field(*data, "event");
    if (event == "message_deleted") return StreamAudience{StreamAudience::Delete, field(*data, "message_id")};
    if (event == "chat_cleared") return StreamAudience{StreamAudience::ClearChat};
    if (event == "user_cleared") return StreamAudience{StreamAudience::ClearUser, {}, {}, {}, field(json_get(*data, "user"), "id")};
    if (event != "message") return {};
    const Json author = json_get(*data, "author");
    for (const auto& role : json_get(author, "roles"))
      if (role == "bot") return {};
    StreamAudience chat{StreamAudience::Chat, field(*data, "id"), field(author, "name"), field(*data, "text"), field(author, "id")};
    if (chat.viewer.empty()) chat.viewer = field(author, "login");
    chat.provider = field(*data, "provider");
    auto rgb = field(author, "color");
    if (rgb.starts_with('#')) rgb.erase(0, 1);
    if (rgb.size() == 6 && rgb.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos)
      chat.colour = to_lower(rgb);
    if (!chat.id.empty() && !chat.viewer.empty() && !chat.text.empty()) return chat;
  } else if (topic == "channel.activities" && field(*data, "channel") == room && field(*data, "type") == "subscriber") {
    const Json details = json_get(*data, "data");
    StreamAudience sub{StreamAudience::Subscription, field(*data, "_id"), field(details, "displayName"), field(details, "message")};
    if (sub.id.empty()) sub.id = field(message, "id");
    if (sub.viewer.empty()) sub.viewer = field(details, "username");
    if (sub.text.empty()) sub.text = field(json_get(details, "message"), "text");
    if (!sub.id.empty()) return sub;
  }
  return {};
}

static std::string clean_prompt(const std::string& text) {
  auto prompt = u32(strip_edges(text));
  for (char32_t& ch : prompt) {
    if (ch < 32 || ch == 127) ch = U' ';
  }
  return strip_edges(u8(prompt.substr(0, 150)));
}

std::optional<StreamTip> read_stream_redeem(const Json& message, const std::string& room) {
  if (room.empty() || field(message, "type") != "message" || field(message, "topic") != "channel.activities") return {};
  const auto data = message.find("data");
  if (data == message.end() || !data->is_object() || field(*data, "channel") != room ||
      field(*data, "type") != "channelPointsRedemption") return {};
  const Json details = json_get(*data, "data");
  if (!details.is_object()) return {};
  StreamTip redeem;
  redeem.id = field(*data, "_id");
  if (redeem.id.empty()) redeem.id = field(message, "id");
  if (redeem.id.empty()) return {};
  redeem.id = "redeem:" + redeem.id;
  redeem.viewer = strip_edges(left(field(details, "displayName"), 50));
  if (redeem.viewer.empty()) redeem.viewer = strip_edges(left(field(details, "username"), 50));
  for (const char* key : {"redemption", "title", "rewardTitle", "reward", "item"})
    if (redeem.reward.empty()) redeem.reward = strip_edges(left(field(details, key), 60));
  if (redeem.reward.empty()) redeem.reward = strip_edges(left(field(json_get(details, "reward"), "title"), 60));
  if (redeem.reward.empty()) return {};
  std::string text;
  for (const char* key : {"message", "input", "userInput", "user_input"})
    if (text.empty()) text = field(details, key);
  if (text.empty()) text = field(json_get(details, "message"), "text");
  const std::string title = to_lower(redeem.reward);
  if (title.find("prompt") == std::string::npos && title.find("change") == std::string::npos) return redeem;
  for (const char* area : {"streamer", "room", "game"}) {
    if (title.find(area) == std::string::npos) continue;
    redeem.prompt = clean_prompt(text);
    if (!redeem.prompt.empty()) redeem.area = area;
    break;
  }
  return redeem;
}

std::optional<StreamTip> read_stream_tip(const Json& message, const std::string& room) {
  auto topic = field(message, "topic");
  if (room.empty() || field(message, "room") != room || field(message, "type") != "message" ||
      (topic != "channel.tips" && topic != "channel.tips.moderation")) return {};
  auto data = message.find("data");
  if (data == message.end() || field(*data, "status") != "success" || field(*data, "approved") != "allowed") return {};
  auto donation = data->find("donation");
  if (donation == data->end()) return {};
  auto amount = donation->find("amount");
  if (amount == donation->end() || !amount->is_number()) return {};
  double value = amount->get<double>();
  StreamTip tip;
  tip.id = field(*data, "_id");
  tip.currency = field(*donation, "currency");
  if (tip.id.empty() || !std::isfinite(value) || value <= 0 ||
      tip.currency.size() != 3 || tip.currency.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos) return {};
  std::ostringstream formatted;
  formatted.imbue(std::locale::classic());
  formatted << std::fixed << std::setprecision(2) << value;
  tip.amount = formatted.str();
  auto user = donation->find("user");
  if (user != donation->end()) tip.viewer = strip_edges(left(field(*user, "username"), 50));

  if (tip.currency != "USD") return tip;
  const std::string message_text = strip_edges(field(*donation, "message"));
  const auto sep = message_text.find(':');
  if (sep == std::string::npos) return tip;
  std::string command = to_lower(strip_edges(message_text.substr(0, sep)));
  for (char& c : command)
    if (c == ' ') c = '_';
  for (const auto& [area, minimum] : {std::pair{"game", 100}, {"room", 10}, {"streamer", 1}}) {
    if (command != std::string(area) + "_prompt" || value < minimum) continue;
    tip.prompt = clean_prompt(message_text.substr(sep + 1));
    if (!tip.prompt.empty()) tip.area = area;
    break;
  }
  return tip;
}
