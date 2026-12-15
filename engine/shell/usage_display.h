#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

struct ImFont;
struct Sfx;

class UsageDisplay {
public:
  UsageDisplay();
  ~UsageDisplay();
  void start();
  void tick(uint64_t now, bool audio_enabled);
  void volume(float gain);
  void draw_details() const; // the Usage tab in Ore Studio: coins, tokens, cost and time per provider
  void draw_coins(ImFont* font, unsigned texture, float x, float y) const; // coin + "N coins" from (x, y), the spend burst above it
  bool claude_live() const { return live_[0]; }
  bool codex_live() const { return live_[1]; }
  void stop();
  static int selftest();

private:
  struct Provider {
    uint64_t input = 0, output = 0, cache_read = 0, cache_write = 0, tokens = 0, sequence = 0;
    double seconds = 0;
    std::optional<double> usd, active_since, api_seconds, last_seen, last_seconds, last_api_seconds, last_usd;
    std::vector<uint32_t> active_pids;
    bool available = false, active = false, estimated = false, unknown = false, last_estimated = false;
    double elapsed(double utc_now, bool live) const;
  };
  using Snapshot = std::array<Provider, 2>;
  static std::optional<Snapshot> read();
  void observe(const Snapshot& snapshot, uint64_t now, bool audible);
  bool cue_due(uint64_t now, bool audible);
  bool play_cue();
  uint64_t coins_spent() const;

  Snapshot providers_{};
  std::array<bool, 2> live_{};
  uint64_t coin_high_water_ = 0, burst_coins_ = 0, burst_start_ = 0, burst_ms_ = 0;
  uint64_t next_poll_ = 0, next_cue_ = 0, cue_observed_at_ = 0, now_ = 0;
  std::optional<float> gain_;
  bool pending_cue_ = false;
  std::unique_ptr<Sfx> sfx_;
};
