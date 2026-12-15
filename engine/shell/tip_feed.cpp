#include "tip_feed.h"
#include "log.h"
#include <windows.h>
#include <sapi.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Networking.Sockets.h>
#include <winrt/Windows.Storage.Streams.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <memory>
#include <utility>

using namespace std::chrono_literals;
using winrt::Windows::Foundation::AsyncStatus;
using winrt::Windows::Foundation::Uri;
using winrt::Windows::Networking::Sockets::MessageWebSocket;
using winrt::Windows::Networking::Sockets::SocketMessageType;
using winrt::Windows::Storage::Streams::DataWriter;
using Json = nlohmann::ordered_json;

namespace {
constexpr auto tips_topic = "channel.tips";
constexpr auto moderation_topic = "channel.tips.moderation";
constexpr auto chat_topic = "channel.chat";
constexpr auto activities_topic = "channel.activities";

struct Inbox {
  std::mutex mutex;
  std::condition_variable_any changed;
  std::deque<std::string> messages;
  bool closed = false;
};

template<class Action> void finish(Action action) {
  if (action.wait_for(5s) == AsyncStatus::Started) {
    action.Cancel();
    throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
  }
  action.get();
}

void subscribe(const MessageWebSocket& socket, const char* topic, const std::string& room, const std::string& token) {
  Json subscription = {{"type", "subscribe"}, {"nonce", topic},
                       {"data", {{"topic", topic}, {"room", room}, {"token", token}, {"token_type", "jwt"}}}};
  DataWriter writer(socket.OutputStream());
  writer.WriteString(winrt::to_hstring(subscription.dump()));
  finish(writer.StoreAsync());
  writer.DetachStream();
}
} // namespace

void TipFeed::connect(std::string room, std::string token) {
  if (state_ != State::Off && state_ != State::Rejected) return;
  state_ = State::Connecting;
  this->room = room;
  worker_ = std::jthread([this, room = std::move(room), token = std::move(token)](std::stop_token stop) {
    try {
      winrt::init_apartment();
    } catch (const winrt::hresult_error&) {
      state_ = State::Rejected;
      return;
    }
    listen(stop, room, token);
    winrt::uninit_apartment();
    if (stop.stop_requested() || state_ != State::Rejected) state_ = State::Off;
  });
}

void TipFeed::disconnect() {
  state_ = State::Disconnecting;
  worker_.request_stop();
}

std::vector<StreamTip> TipFeed::drain() {
  std::lock_guard lock(mutex_);
  return std::exchange(received_, {});
}

std::vector<StreamAudience> TipFeed::drain_audience() {
  std::lock_guard lock(mutex_);
  return std::exchange(audience_, {});
}

void TipFeed::listen(std::stop_token stop, const std::string& room, const std::string& token) {
  while (!stop.stop_requested()) {
    chat_ = false;
    activities_ = false;
    try {
      MessageWebSocket socket;
      socket.Control().MessageType(SocketMessageType::Utf8);
      socket.Control().MaxMessageSize(64 * 1024);
      auto inbox = std::make_shared<Inbox>();
      auto message_event = socket.MessageReceived(winrt::auto_revoke, [inbox](auto&&, auto&& event) {
        try {
          auto reader = event.GetDataReader();
          auto text = winrt::to_string(reader.ReadString(reader.UnconsumedBufferLength()));
          std::lock_guard lock(inbox->mutex);
          inbox->messages.push_back(std::move(text));
          inbox->changed.notify_one();
        } catch (const winrt::hresult_error&) {
          // A frame can be discarded if the socket closes during delivery.
        }
      });
      auto close_event = socket.Closed(winrt::auto_revoke, [inbox](auto&&, auto&&) {
        std::lock_guard lock(inbox->mutex);
        inbox->closed = true;
        inbox->changed.notify_one();
      });
      finish(socket.ConnectAsync(Uri(L"wss://astro.streamelements.com/")));
      std::string subscribed_room;
      bool requested_tips = false, answered_moderation = false;
      while (!stop.stop_requested()) {
        std::string frame;
        {
          std::unique_lock lock(inbox->mutex);
          auto ready = [&] { return inbox->closed || !inbox->messages.empty(); };
          if (answered_moderation) inbox->changed.wait(lock, stop, ready);
          else inbox->changed.wait_for(lock, stop, 8s, ready);
          if (stop.stop_requested() || inbox->messages.empty()) break;
          frame = std::move(inbox->messages.front());
          inbox->messages.pop_front();
        }
        Json message = Json::parse(frame, nullptr, false);
        if (!message.is_object()) continue;
        auto type = message.find("type");
        if (type == message.end()) continue;
        if (*type == "welcome" && !requested_tips) {
          requested_tips = true;
          subscribe(socket, tips_topic, room, token);
        } else if (*type == "response" && requested_tips) {
          auto nonce = message.find("nonce");
          if (nonce == message.end()) continue;
          auto data = message.find("data");
          if (*nonce == tips_topic && subscribed_room.empty()) {
            if (auto error = message.find("error"); error != message.end() && !error->is_null()) {
              if (*error == "err_unauthorized" || *error == "err_bad_request") {
                state_ = State::Rejected;
                return;
              }
              break;
            }
            if (data == message.end() || !data->is_object() || !data->contains("room") || !(*data)["room"].is_string()) break;
            subscribed_room = (*data)["room"].get<std::string>();
            if (subscribed_room.empty()) break;
            std::this_thread::sleep_for(110ms); // Astro accepts one subscription command per 100 ms.
            if (!stop.stop_requested()) subscribe(socket, moderation_topic, subscribed_room, token);
          } else if (*nonce == moderation_topic && !subscribed_room.empty()) {
            answered_moderation = true;
            state_ = message.contains("error") && !message["error"].is_null() ? State::TipsOnly : State::Connected;
            std::this_thread::sleep_for(110ms);
            if (!stop.stop_requested()) subscribe(socket, chat_topic, subscribed_room, token);
            std::this_thread::sleep_for(110ms);
            if (!stop.stop_requested()) subscribe(socket, activities_topic, subscribed_room, token);
          } else if (*nonce == chat_topic) {
            chat_ = !message.contains("error") || message["error"].is_null();
          } else if (*nonce == activities_topic) {
            activities_ = !message.contains("error") || message["error"].is_null();
          }
        } else if (*type == "message") {
          if (auto tip = read_stream_tip(message, subscribed_room)) {
            std::lock_guard lock(mutex_);
            received_.push_back(std::move(*tip));
          }
          if (auto data = message.find("data"); data != message.end() && data->is_object() &&
              data->value("type", "") == "channelPointsRedemption")
            log_line("redeem: %s", data->value("data", Json::object()).dump().substr(0, 600).c_str());
          if (auto redeem = read_stream_redeem(message, subscribed_room)) {
            std::lock_guard lock(mutex_);
            received_.push_back(std::move(*redeem));
          }
          if (auto activity = read_stream_audience(message, subscribed_room)) {
            std::lock_guard lock(mutex_);
            if (audience_.size() >= 256) audience_.erase(audience_.begin());
            audience_.push_back(std::move(*activity));
          }
        } else if (*type == "reconnect") break;
      }
    } catch (const winrt::hresult_error&) {
      // Retry transport failures without writing frame contents or credentials to the log.
    }
    if (stop.stop_requested()) break;
    state_ = State::Retrying;
    Inbox retry;
    std::unique_lock lock(retry.mutex);
    retry.changed.wait_for(lock, stop, 3s, [] { return false; });
  }
  chat_ = false;
  activities_ = false;
}
