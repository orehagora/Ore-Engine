#include "usage_display.h"

#include "chrome.h"
#include "sfx.h"
#include <SDL3/SDL.h>
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <string_view>

namespace {
constexpr const char* provider_names[] = {"Archived usage", "Codex"};
constexpr const char* provider_keys[] = {"claude", "codex"};
constexpr const char* cue = "pickup_gem";
constexpr uint64_t cue_interval = 3200;
constexpr uint64_t tokens_per_coin = 10000;

bool flag(const nlohmann::json& row, const char* key) {
  const auto field = row.find(key);
  return field != row.end() && (field->is_boolean() ? field->get<bool>() : field->is_number() && field->get<double>() > 0);
}

uint64_t count(const nlohmann::json& row, const char* key) {
  const auto field = row.find(key);
  if (field == row.end()) return 0;
  if (field->is_number_unsigned()) return field->get<uint64_t>();
  if (field->is_number_integer()) return std::max<int64_t>(0, field->get<int64_t>());
  return 0;
}

std::optional<double> amount(const nlohmann::json& row, const char* key) {
  const auto field = row.find(key);
  if (field == row.end() || !field->is_number()) return {};
  const double value = field->get<double>();
  return std::isfinite(value) && value >= 0 ? std::optional<double>(value) : std::nullopt;
}

bool process_live(uint32_t pid) {
  HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, pid);
  if (!process) return GetLastError() == ERROR_ACCESS_DENIED;
  const bool live = WaitForSingleObject(process, 0) == WAIT_TIMEOUT;
  CloseHandle(process);
  return live;
}

std::string tokens(uint64_t n) {
  if (n < 1000) return std::to_string(n);
  double value = static_cast<double>(n);
  char short_count[32];
  for (char unit : {'k', 'M', 'B', 'T', 'P', 'E'}) {
    value /= 1000;
    if (value < 999.95 || unit == 'E') {
      snprintf(short_count, sizeof short_count, "%.1f%c", value, unit);
      return short_count;
    }
  }
  return std::to_string(n);
}

std::string cost(std::optional<double> usd, bool estimated, bool unknown, bool compact) {
  if (!usd) return compact ? "USD --" : "USD unavailable";
  char amount_text[32];
  if (compact && *usd > 0 && *usd < .01) {
    snprintf(amount_text, sizeof amount_text, "<$0.01");
  } else if (compact && *usd >= 10000) {
    snprintf(amount_text, sizeof amount_text, "$%.1fk", *usd / 1000);
  } else {
    snprintf(amount_text, sizeof amount_text, compact ? "$%.2f" : "$%.6f", *usd);
  }
  if (compact) return std::string(estimated ? "~" : "") + amount_text + (unknown ? "+" : "");
  return std::string(amount_text) + (estimated ? " estimated" : " reported") + (unknown ? " + unavailable" : "") + " USD";
}

std::string duration(double seconds) {
  const auto elapsed = static_cast<uint64_t>(std::clamp(seconds, 0.0, 1.0e15));
  const auto hours = elapsed / 3600, minutes = elapsed / 60 % 60;
  char clock[32];
  if (hours) snprintf(clock, sizeof clock, "%llu:%02llu:%02llu", hours, minutes, elapsed % 60);
  else snprintf(clock, sizeof clock, "%llu:%02llu", minutes, elapsed % 60);
  return clock;
}

std::string call_duration(double seconds) {
  if (seconds < 1) return std::to_string(std::lround(seconds * 1000)) + " ms";
  return duration(seconds);
}
}

UsageDisplay::UsageDisplay() = default;
UsageDisplay::~UsageDisplay() = default;

void UsageDisplay::start() {
  if (auto snapshot = read()) providers_ = std::move(*snapshot);
  coin_high_water_ = coins_spent();
}

uint64_t UsageDisplay::coins_spent() const {
  const auto a = providers_[0].tokens, b = providers_[1].tokens;
  return a / tokens_per_coin + b / tokens_per_coin + (a % tokens_per_coin + b % tokens_per_coin) / tokens_per_coin;
}

double UsageDisplay::Provider::elapsed(double utc_now, bool live) const {
  if (!active || !active_since) return seconds;
  const double end = live ? utc_now : last_seen.value_or(*active_since);
  return seconds + std::max(0.0, std::min(end, utc_now) - *active_since);
}

std::optional<UsageDisplay::Snapshot> UsageDisplay::read() {
  static const auto path = res_path("res://work/auto-generation/usage-display.json");
  const auto data = read_json(path);
  if (!data.is_object()) return {};
  Snapshot snapshot;
  bool found = false;
  for (size_t i = 0; i < snapshot.size(); ++i) {
    const auto row = data.find(provider_keys[i]);
    if (row == data.end() || !row->is_object()) continue;
    auto& p = snapshot[i];
    found = p.available = true;
    p.input = count(*row, "input_tokens");
    p.output = count(*row, "output_tokens");
    p.cache_read = count(*row, "cache_read_tokens");
    p.cache_write = count(*row, "cache_write_tokens");
    p.tokens = count(*row, "tokens");
    p.sequence = count(*row, "usage_sequence");
    p.seconds = amount(*row, "seconds").value_or(0);
    p.active_since = amount(*row, "active_since");
    p.api_seconds = amount(*row, "api_seconds");
    p.last_seen = amount(*row, "last_seen");
    p.last_seconds = amount(*row, "last_seconds");
    p.last_api_seconds = amount(*row, "last_api_seconds");
    p.last_usd = amount(*row, "last_cost_usd");
    p.last_estimated = flag(*row, "last_estimated");
    if (const auto pids = row->find("active_pids"); pids != row->end() && pids->is_array()) {
      for (const auto& pid : *pids) {
        if (!pid.is_number_unsigned()) continue;
        const auto number = pid.get<uint64_t>();
        if (number > 0 && number <= UINT32_MAX) p.active_pids.push_back(static_cast<uint32_t>(number));
      }
    }
    p.active = flag(*row, "active");
    p.estimated = flag(*row, "estimated");
    p.unknown = flag(*row, "unknown_cost");
    if (flag(*row, "known_cost")) p.usd = amount(*row, "cost_usd");
  }
  if (!found) return {};
  return snapshot;
}

void UsageDisplay::observe(const Snapshot& snapshot, uint64_t now, bool audible) {
  bool new_usage = false;
  bool reset = false;
  for (size_t i = 0; i < snapshot.size(); ++i) {
    const auto& next = snapshot[i];
    if (!next.available) continue;
    reset |= next.sequence < providers_[i].sequence;
    if (next.sequence > providers_[i].sequence && next.tokens > 0) {
      new_usage = true;
      if (audible) {
        pending_cue_ = true;
        cue_observed_at_ = now;
      }
    }
    providers_[i] = next;
  }
  const auto total = coins_spent();
  if (reset) {
    coin_high_water_ = total;
    burst_coins_ = 0;
  } else if (total > coin_high_water_) {
    if (new_usage) {
      const auto count = total - coin_high_water_;
      // A continuous stream can extend a visible burst. Work per frame stays bounded.
      if (now - burst_start_ >= burst_ms_) burst_coins_ = 0;
      burst_coins_ += count;
      burst_start_ = now;
      burst_ms_ = 800 + 70 * std::min<uint64_t>(burst_coins_ - 1, 10);
    }
    coin_high_water_ = total;
  }
}

bool UsageDisplay::cue_due(uint64_t now, bool audible) {
  if (!audible || now - cue_observed_at_ > 4500) pending_cue_ = false;
  if (!pending_cue_ || !gain_ || now < next_cue_) return false;
  pending_cue_ = false;
  next_cue_ = now + cue_interval;
  return true;
}

bool UsageDisplay::play_cue() {
  static GodotRng rng(7);
  if (!sfx_) {
    sfx_ = std::make_unique<Sfx>();
    sfx_->rng = &rng;
    sfx_->setup();
    sfx_->set_master(gain_.value_or(0));
  }
  sfx_->play(cue, -20);
  const bool queued = !sfx_->queued.empty();
  sfx_->queued.clear();
  return queued;
}

void UsageDisplay::tick(uint64_t now, bool audio_enabled) {
  now_ = now;
  // At launch, retain fresh reports briefly until the first worker volume event arrives.
  const bool audible = audio_enabled && gain_.value_or(1) > 0;
  if (now >= next_poll_) {
    next_poll_ = now + 750;
    if (auto snapshot = read()) observe(*snapshot, now, audible);
    for (size_t i = 0; i < providers_.size(); ++i) {
      const auto& p = providers_[i];
      live_[i] = p.active && std::any_of(p.active_pids.begin(), p.active_pids.end(), process_live);
    }
  }
  if (cue_due(now, audible)) play_cue();
  if (sfx_) sfx_->process(0);
}

void UsageDisplay::volume(float gain) {
  gain_ = std::clamp(gain, 0.0f, 1.0f);
  if (*gain_ <= 0) pending_cue_ = false;
  if (sfx_) sfx_->set_master(*gain_);
}

void UsageDisplay::stop() {
  sfx_.reset();
}

void UsageDisplay::draw_coins(ImFont* font, unsigned texture, float x0, float y0) const {
  auto* dl = ImGui::GetWindowDrawList();
  const auto coin = [&](float x, float y, float w, float h) {
    const chrome::OwnFilter filter(dl);
    const ImVec2 lo = chrome::snap({x-w/2, y-h/2});
    if (texture) dl->AddImage(static_cast<ImTextureID>(texture), lo, {lo.x+w, lo.y+h});
    else dl->AddCircleFilled({x,y}, h*.34f, chrome::accent, 8);
  };
  coin(x0 + 12, y0 + 12, 24, 24);
  const auto spent = tokens(coins_spent()) + " coins";
  dl->AddText(font, 12, {x0 + 24, y0 + 5}, chrome::accent, spent.c_str());
  const auto elapsed = now_ - burst_start_;
  if (!burst_coins_ || elapsed >= burst_ms_) return;
  // Coins peel off a stack, turn edge-on and sink into the slot. Large reports
  // run several coins concurrently; the label carries the full amount.
  const float t = static_cast<float>(elapsed) / burst_ms_;
  const int sprites = static_cast<int>(std::min<uint64_t>(9, burst_coins_));
  const float x = x0, y = y0 - 57; // just above the coin label (the court is at the bottom of the screen)
  dl->AddRectFilled({x,y}, {x+202,y+53}, chrome::inset, 7);
  dl->AddRect({x,y}, {x+202,y+53}, chrome::edge, 7);
  dl->AddText(font, 13, {x+11,y+7}, chrome::muted, "ORE SPENT");
  const auto label = "-" + std::to_string(burst_coins_);
  dl->AddText(font, 22, {x+11,y+22}, chrome::text, label.c_str());
  dl->AddRectFilled({x+169,y+37}, {x+194,y+41}, chrome::edge, 2);
  for (int i = 0; i < sprites; ++i) {
    const float duration = sprites == 1 ? .86f : .42f;
    const float start = sprites == 1 ? 0.f : .54f * i / (sprites-1);
    const float p = (t-start)/duration;
    if (p < 0 || p >= 1) continue;
    const float arc = 4*p*(1-p);
    const float size = 27.f * (1 - .82f*p*p);
    coin(x+100+81*p, y+35-22*arc+3*p, size*(.16f+.84f*std::abs(std::cos(6.2832f*p))), size);
  }
}

void UsageDisplay::draw_details() const {
  const double utc_now = static_cast<double>(std::time(nullptr));
  ImGui::Text("%llu Ore coins spent", coins_spent());
  const auto remainder = (providers_[0].tokens % tokens_per_coin + providers_[1].tokens % tokens_per_coin) % tokens_per_coin;
  ImGui::TextDisabled("1 coin per 10,000 tokens  |  %llu / 10,000 toward next coin", remainder);
  if (ImGui::BeginTable("##providers", 2, ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit)) {
    for (const size_t i : {size_t{1}, size_t{0}}) {
      const auto& p = providers_[i];
      ImGui::TableNextColumn();
      if (i == 1)
        ImGui::TextColored(chrome::color(live_[i] ? chrome::ready : chrome::text), "%s  %s", provider_names[i], live_[i] ? "Live" : "Idle");
      else
        ImGui::TextUnformatted(provider_names[i]);
      if (i == 1) ImGui::TextUnformatted("ChatGPT subscription");
      if (!p.available) {
        ImGui::TextDisabled("Usage unavailable");
        continue;
      }
      if (i == 1 && p.api_seconds && *p.api_seconds > 0) ImGui::TextDisabled("Includes historical API usage");
      ImGui::Text("%llu tokens", p.tokens);
      ImGui::TextUnformatted(cost(p.usd, p.estimated, p.unknown, false).c_str());
      ImGui::Text("Provider time  %s", duration(p.elapsed(utc_now, live_[i])).c_str());
      if (p.api_seconds && *p.api_seconds > 0) ImGui::Text("API time  %s", duration(*p.api_seconds).c_str());
      if (p.last_seconds) ImGui::Text("Last call  %s  |  %s", call_duration(*p.last_seconds).c_str(),
                                    cost(p.last_usd, p.last_estimated, false, false).c_str());
      if (p.last_api_seconds) ImGui::Text("Last API call  %s", call_duration(*p.last_api_seconds).c_str());
      ImGui::Separator();
      ImGui::Text("Input                %llu", p.input);
      ImGui::Text("Output             %llu", p.output);
      ImGui::Text("Cache read      %llu", p.cache_read);
      ImGui::Text("Cache write     %llu", p.cache_write);
    }
    ImGui::EndTable();
  }
}

int UsageDisplay::selftest() {
  UsageDisplay display;
  display.volume(.5f);
  Snapshot report;
  report[0].available = report[1].available = true;
  report[0].tokens = 113;
  report[0].sequence = 3;
  display.providers_ = report; // an existing snapshot is read silently before opening Ore
  display.observe(report, 0, true);
  bool ok = !display.cue_due(0, true);
  UsageDisplay coin_test;
  Snapshot counts{};
  counts[0].available = counts[1].available = true;
  counts[0].tokens = 6100;
  counts[1].tokens = 3899;
  counts[0].sequence = counts[1].sequence = 1;
  coin_test.observe(counts, 1000, false);
  ok &= coin_test.coins_spent() == 0 && coin_test.burst_coins_ == 0;
  counts[1].tokens++;
  counts[1].sequence++;
  coin_test.observe(counts, 2000, false);
  ok &= coin_test.coins_spent() == 1 && coin_test.burst_coins_ == 1;
  coin_test.observe(counts, 3000, false);
  ok &= coin_test.burst_start_ == 2000;
  counts[0].tokens += 1000000000;
  counts[0].sequence++;
  coin_test.observe(counts, 4000, false);
  ok &= coin_test.burst_coins_ == 100000 && coin_test.burst_ms_ == 1500;
  counts[0].tokens -= 10000;
  coin_test.observe(counts, 6000, false);
  counts[0].tokens += 10000;
  counts[0].sequence++;
  coin_test.observe(counts, 7000, false);
  ok &= coin_test.burst_start_ == 4000;
  report[0].sequence++;
  report[0].tokens += 5;
  display.observe(report, 1000, true);
  ok &= display.cue_due(1000, true);
  display.observe(report, 1200, true);
  ok &= !display.cue_due(4200, true);
  report[0].sequence++;
  report[0].tokens += 8;
  report[1].sequence++;
  report[1].tokens = 37;
  display.observe(report, 4300, true);
  ok &= display.cue_due(4300, true) && !display.cue_due(4301, true);
  report[1].sequence++;
  report[1].tokens += 9;
  display.observe(report, 4400, true);
  ok &= !display.cue_due(7499, true) && display.cue_due(7500, true);
  report[1].sequence++;
  report[1].tokens += 14;
  display.observe(report, 7600, false);
  ok &= !display.cue_due(7600, false) && !display.cue_due(11000, true);
  UsageDisplay fresh;
  fresh.observe(report, 50, true); // no snapshot was present before the first recorded charge
  ok &= !fresh.cue_due(50, true);
  fresh.volume(.5f);
  ok &= fresh.cue_due(100, true);
  UsageDisplay muted_start;
  muted_start.observe(report, 50, true);
  muted_start.volume(0);
  muted_start.volume(.5f);
  ok &= !muted_start.cue_due(100, true);
  UsageDisplay late_volume;
  late_volume.observe(report, 50, true);
  late_volume.volume(.5f);
  ok &= !late_volume.cue_due(4600, true);
  report[0].active = true;
  report[0].seconds = 7;
  report[0].active_since = 10;
  report[0].last_seen = 15;
  ok &= report[0].elapsed(29, true) == 26 && report[0].elapsed(29, false) == 12;
  ok &= process_live(GetCurrentProcessId());
  ok &= cost(.006, true, true, true) == "~<$0.01+" && cost({}, false, true, false) == "USD unavailable" &&
        call_duration(.34) == "340 ms";
  SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
  const bool init = SDL_Init(SDL_INIT_AUDIO);
  const char* driver = SDL_GetCurrentAudioDriver();
  const bool dummy = init && driver && std::string_view(driver) == "dummy";
  display.volume(.5f);
  const bool played = dummy && display.play_cue();
  display.stop();
  SDL_Quit();
  printf("Generation usage cue timing and cost labels: %s\n", ok ? "PASS" : "FAIL");
  printf("Generation usage sound queued on SDL dummy driver: %s\n", played ? "PASS" : "FAIL");
  return ok && played ? 0 : 1;
}
