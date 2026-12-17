#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <fstream>
#include <random>

namespace FighterTraining {
namespace fs = std::filesystem;
using Clock = std::chrono::steady_clock;
using namespace PlatformFight;

constexpr std::array<std::string_view,8> profiles{
  "c_ctho", "c_ladylimee", "c_teqy", "c_bonimonmon", "c_pvstel_blu",
  "c_keitoesque", "c_cosmic_bee", "c_tiger_heart"
};
constexpr std::array<const char*,7> knobs{
  "walk_in", "jab", "grab", "anti_air", "ranged_special", "guard", "retreat"
};
constexpr int budget = 3600;

struct Policy {
  std::array<int,knobs.size()> rate{};
};

static json encode(const Policy& policy, std::string_view profile) {
  json rates = json::object();
  for (size_t i = 0; i < knobs.size(); ++i) rates[knobs[i]] = policy.rate[i];
  return {{"schema", "ore.fighter_policy/1"}, {"profile", std::string(profile)}, {"rates_percent", rates}};
}

static Policy decode(const json& data, std::string_view profile) {
  if (data.at("schema") != "ore.fighter_policy/1" || data.at("profile") != std::string(profile))
    throw std::runtime_error("policy schema or fighter identity mismatch");
  Policy policy;
  const auto& rates = data.at("rates_percent");
  if (!rates.is_object() || rates.size() != knobs.size()) throw std::runtime_error("invalid policy rates");
  for (size_t i = 0; i < knobs.size(); ++i) {
    const auto& value = rates.at(knobs[i]);
    if (!value.is_number_integer() || value < 0 || value > 100)
      throw std::runtime_error("policy rates must be integers from 0 to 100");
    policy.rate[i] = value.get<int>();
  }
  return policy;
}

static void atomic_json(const fs::path& path, const json& data) {
  fs::path pending = path;
  pending += ".pending";
  std::ofstream output(pending, std::ios::binary | std::ios::trunc);
  output.exceptions(std::ios::failbit | std::ios::badbit);
  output << data.dump(2) << '\n';
  output.close();
  if (!MoveFileExW(pending.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    throw std::system_error(int(GetLastError()), std::system_category(), "publish " + path.string());
}

static uint32_t scramble(uint32_t value) {
  value ^= value >> 16;
  value *= 0x7feb352du;
  value ^= value >> 15;
  value *= 0x846ca68bu;
  return value ^ (value >> 16);
}

// All modifications are ordinary controller inputs. Native recovery, hitstun,
// active moves and character-specific button holds keep their existing logic.
static Input choose(State& state, int seat, const Policy* policy, uint32_t seed) {
  Input native = state.bot(seat);
  if (!policy) return native;
  const auto& me = state.fighters[seat];
  const auto& rival = state.fighters[1-seat];
  const auto& arena = state.arenas[state.arena];
  if (me.stock <= 0 || rival.stock <= 0 || !me.grounded || me.action != Action::Neutral ||
      me.stun || me.hang || me.held_by >= 0 || me.revival || state.freeze ||
      state.countdown || state.screen != Screen::Match || state.ticks % 6 != seat * 3 ||
      me.p.x < arena.ground.front().left + 1.5f || me.p.x > arena.ground.back().right - 1.5f)
    return native;

  const auto gap = rival.p - me.p;
  const auto distance = std::abs(gap.x);
  const int toward = gap.x < 0 ? -1 : 1;
  const auto try_rate = [&](size_t index) {
    const uint32_t roll = scramble(seed ^ (uint32_t(state.ticks) * 0x9e3779b9u) ^
                                   uint32_t(index * 1979 + seat)) % 100;
    return roll < uint32_t(policy->rate[index]);
  };
  Input input{};
  if (me.percent > 110 && distance < 3 && std::abs(gap.y) < 1 && try_rate(6)) {
    input.x = -toward;
    input.shield = !me.prev.shield;
  } else if (distance < 3 && std::abs(gap.y) < 1 && rival.action != Action::Neutral &&
             !me.prev.shield && try_rate(5)) {
    input.shield = true;
  } else if (distance >= 4 && distance < 9 && std::abs(gap.y) < 1 && !me.prev.special && try_rate(4)) {
    input.x = toward;
    input.special = true;
  } else if (distance < 2.4f && gap.y > 0.8f && gap.y < 3.6f && !me.prev.attack && try_rate(3)) {
    input.y = 1;
    input.attack = true;
  } else if (distance < 1.5f && std::abs(gap.y) < 0.7f && !me.prev.grab && try_rate(2)) {
    input.x = toward;
    input.grab = true;
  } else if (distance < 1.8f && std::abs(gap.y) < 0.7f && me.facing == toward && !me.prev.attack && try_rate(1)) {
    input.attack = true;
  } else if (distance >= 1.8f && distance < 4.5f && std::abs(gap.y) < 1 && try_rate(0)) {
    input.x = toward;
    input.walk = true;
  } else {
    return native;
  }
  return input;
}

struct Trial {
  int rival, arena, seat;
  uint32_t seed;
};

struct Result {
  int winner = -1, steps = 0;
  std::array<int,2> stocks{};
  std::array<float,2> percent{};
  uint64_t digest = 14695981039346656037ull;
  bool cutoff = false;
};

static Result match(const State& setup, int profile, const Trial& trial, const Policy* policy,
                    const Policy* opposing, Clock::time_point deadline, State* recording = nullptr,
                    const std::function<void(int)>& frame = {}) {
  State local;
  State& state = recording ? *recording : local;
  if (!recording) state = setup;
  state.rules = {1, 3, 7, false, false, false};
  state.arena = trial.arena;
  state.seed = trial.seed;
  state.choices[trial.seat] = profile;
  state.choices[1 - trial.seat] = trial.rival;
  state.levels[0] = state.levels[1] = 9;
  state.start();
  if (state.screen != Screen::Loading || state.fighters.size() != 2)
    throw std::runtime_error("native fighter match refused its configuration");
  if (frame) {
    state.names[0] = state.profiles[state.choices[0]].name;
    state.names[1] = state.profiles[state.choices[1]].name;
    frame(0);
  }

  Result result;
  while (state.screen != Screen::Results) {
    if (Clock::now() >= deadline) {
      result.cutoff = true;
      return result;
    }
    if (++result.steps > 60000) throw std::runtime_error("native match did not reach results");
    std::array<Input,8> inputs{};
    for (int seat = 0; seat < 2; ++seat) {
      auto& in = inputs[seat];
      in = choose(state, seat, seat == trial.seat ? policy : opposing, trial.seed);
      const unsigned bits = unsigned(in.x + 1) | (unsigned(in.y + 1) << 2) | (in.jump << 4) |
        (in.attack << 5) | (in.heavy << 6) | (in.special << 7) | (in.shield << 8) |
        (in.grab << 9) | (in.signature << 10) | (in.walk << 11) |
        (unsigned(in.taunt + 2) << 12) | (unsigned(in.cycle + 2) << 15) |
        (in.stick << 18) | (unsigned(in.lx + 2) << 19) | (unsigned(in.ly + 2) << 23);
      result.digest = (result.digest ^ bits) * 1099511628211ull;
    }
    state.step(inputs);
    if (frame) frame(result.steps);
  }
  result.cutoff = Clock::now() >= deadline;
  result.winner = state.winner;
  for (int seat = 0; seat < 2; ++seat) {
    result.stocks[seat] = state.fighters[seat].stock;
    result.percent[seat] = state.fighters[seat].percent;
  }
  return result;
}

static double fitness(const Result& result, int seat) {
  const double outcome = result.winner < 0 ? 0.0 : result.winner == seat ? 1.0 : -1.0;
  return outcome + .12 * (result.stocks[seat] - result.stocks[1-seat]) +
      .0005 * std::clamp(result.percent[1-seat] - result.percent[seat], -200.f, 200.f);
}

static json match_row(const State& setup, int profile, const Trial& trial, const Result& result) {
  return {{"profile", setup.profiles[profile].id}, {"rival", setup.profiles[trial.rival].id},
          {"stage", setup.arenas[trial.arena].id}, {"seat", trial.seat}, {"seed", trial.seed},
          {"winner_seat", result.winner}, {"steps", result.steps}, {"stocks", result.stocks},
          {"percent", result.percent}, {"input_digest", result.digest}};
}

static Policy mutate(Policy candidate, std::mt19937& rng, int generation) {
  const int changes = generation % 3 == 0 ? 3 : 1;
  for (int change = 0; change < changes; ++change) {
    const size_t index = rng() % candidate.rate.size();
    const int jump = 10 + 10 * int(rng() % 4);
    const int direction = candidate.rate[index] == 0 || rng() % 2 ? 1 : -1;
    candidate.rate[index] = std::clamp(candidate.rate[index] + direction * jump, 0, 100);
  }
  return candidate;
}

#include "sim_fighter_record.inc"
#include "sim_fighter_markers.inc"
#include "sim_fighter_victory.inc"

static int run(std::string mode, int argc, char** argv) {
  try {
    std::string profile, rival, stage, label;
    fs::path out, policy_dir, ffmpeg;
    int seat = 0;
    bool proof=false;
    bool reduced_motion=false;
    const bool marker_export=mode=="fighter-markers";
    const bool victory_export=mode=="fighter-victory";
    const bool frozen_match=marker_export || mode=="fighter-record";
    uint32_t root_seed = 14641;
    for (int i = 3; i < argc; i += 2) {
      if (i + 1 == argc) throw std::runtime_error("every option must have a value");
      const std::string option = argv[i], value = argv[i+1];
      if (option == "--profile") profile = value;
      else if (option == "--rival") rival = value;
      else if (option == "--out") out = value;
      else if (option == "--policy-dir") policy_dir = value;
      else if (option == "--stage" && frozen_match) stage = value;
      else if (option == "--proof" && mode == "fighter-record" && value=="stills") proof=true;
      else if (option == "--motion" && mode == "fighter-record" && value=="reduced") reduced_motion=true;
      else if (option == "--label" && mode == "fighter-record") label = value;
      else if (option == "--ffmpeg" && (mode == "fighter-record" || victory_export)) ffmpeg = value;
      else if (option == "--seat" && frozen_match && (value == "0" || value == "1")) seat = value == "1";
      else if (option == "--seed") {
        size_t end = 0;
        const auto seed = std::stoull(value, &end);
        if (end != value.size() || seed > UINT32_MAX) throw std::runtime_error("invalid seed");
        root_seed = uint32_t(seed);
      } else throw std::runtime_error("unknown fighter option: " + option);
    }
    auto setup = PlatformFight::make(record("smash bros ultimate"));
    if (!setup || !setup->on("seats") || !setup->on("stock") || !setup->on("time_limit"))
      throw std::runtime_error("competitive fighter record is unavailable");
    std::array<int,profiles.size()> entries{};
    for (size_t i = 0; i < profiles.size(); ++i) {
      auto found = std::find_if(setup->profiles.begin(), setup->profiles.end(),
                                [&](const auto& entry) { return entry.id == profiles[i]; });
      if (found == setup->profiles.end()) throw std::runtime_error("missing profile " + std::string(profiles[i]));
      entries[i] = int(found - setup->profiles.begin());
    }
    const auto profile_index = [&](std::string_view id) {
      if (id=="c_orehagora" && (frozen_match || victory_export)) {
        const auto accepted=std::find_if(setup->custom_roster.begin(),setup->custom_roster.end(),[&](const auto& card) {
          return card.profile>=0 && setup->profiles[card.profile].id==id;
        });
        if (accepted==setup->custom_roster.end()) throw std::runtime_error("verified Orehagora custom card is unavailable");
        return accepted->profile;
      }
      auto at = std::find(profiles.begin(), profiles.end(), id);
      if (at == profiles.end()) throw std::runtime_error("unrecognized fighter profile " + std::string(id));
      return entries[size_t(at - profiles.begin())];
    };
    if (mode == "fighter-smoke") {
      const Trial trial{entries[1], 0, 0, root_seed};
      const Policy base;
      const Policy decoded = decode(json::parse(encode(base, profiles[0]).dump()), profiles[0]);
      const Result original = match(*setup, entries[0], trial, nullptr, nullptr, Clock::time_point::max());
      const Result reloaded = match(*setup, entries[0], trial, &decoded, nullptr, Clock::time_point::max());
      if (match_row(*setup, entries[0], trial, original) != match_row(*setup, entries[0], trial, reloaded))
        throw std::runtime_error("baseline policy round-trip changed the native result");
      Policy probe;
      probe.rate[0] = 100;
      probe.rate[4] = 100;
      const Policy decoded_probe = decode(json::parse(encode(probe, profiles[0]).dump()), profiles[0]);
      const Result tactical = match(*setup, entries[0], trial, &decoded_probe, nullptr, Clock::time_point::max());
      if (tactical.digest == original.digest) throw std::runtime_error("policy did not change native inputs");
      const Result cutoff = match(*setup, entries[0], trial, nullptr, nullptr, Clock::now());
      if (!cutoff.cutoff || cutoff.steps != 0) throw std::runtime_error("deadline admitted a native step");
      std::printf("PASS baseline round-trip, tactical input changes, %zu profiles, %zu stages, cutoff\n%s\n",
                  entries.size(), setup->arenas.size(), match_row(*setup, entries[0], trial, tactical).dump().c_str());
      return 0;
    }
    const int selected = profile_index(profile);
    if (out.empty()) throw std::runtime_error("--out is required");
    if (victory_export) return record_victory_clip(setup,selected,out,ffmpeg);
    if (frozen_match) {
      if (policy_dir.empty() || rival.empty() || rival == profile)
        throw std::runtime_error("recording requires --policy-dir and a distinct --rival");
      const auto enemy = profile_index(rival);
      int arena = int(root_seed % setup->arenas.size());
      if (!stage.empty()) {
        const auto found = std::find_if(setup->arenas.begin(), setup->arenas.end(),
                                        [&](const auto& entry) { return entry.id == stage; });
        if (found == setup->arenas.end()) throw std::runtime_error("unknown competitive stage " + stage);
        arena = int(found - setup->arenas.begin());
      }
      const auto read_policy = [&](const std::string& id) -> std::optional<Policy> {
        if (id=="c_orehagora") return std::nullopt;
        return decode(read_json((policy_dir / id / "best_policy.json").string()), id);
      };
      const Trial trial{enemy,arena,seat,root_seed};
      const auto first=read_policy(profile);
      const auto second=read_policy(rival);
      const Policy* a=first ? &*first : nullptr;
      const Policy* b=second ? &*second : nullptr;
      if (marker_export) return export_markers(*setup,selected,trial,a,b,out);
      return record_frozen(setup,selected,trial,a,b,out,ffmpeg,label,proof,reduced_motion);
    }
    std::mt19937 rng(root_seed);
    if (mode == "fighter-eval") {
      if (policy_dir.empty()) throw std::runtime_error("--policy-dir is required");
      const Policy policy = decode(read_json((policy_dir / profile / "best_policy.json").string()), profile);
      Policy enemy_policy;
      if (!rival.empty()) {
        if (rival == profile) throw std::runtime_error("--rival must be a different fighter");
        profile_index(rival);
        enemy_policy = decode(read_json((policy_dir / rival / "best_policy.json").string()), rival);
      }
      json rows = json::array();
      for (int opponent : entries) {
        if (opponent == selected || (!rival.empty() && setup->profiles[opponent].id != rival)) continue;
        for (int seat = 0; seat < 2; ++seat) {
          const Trial trial{opponent, int(rng() % setup->arenas.size()), seat, uint32_t(rng())};
          if (rival.empty()) {
            json row = match_row(*setup, selected, trial, match(*setup, selected, trial, nullptr, nullptr, Clock::time_point::max()));
            row["strategy"] = "baseline";
            rows.push_back(row);
          }
          json row = match_row(*setup, selected, trial, match(*setup, selected, trial, &policy,
                               rival.empty() ? nullptr : &enemy_policy, Clock::time_point::max()));
          row["strategy"] = rival.empty() ? "trained_vs_baseline" : "trained_vs_trained";
          rows.push_back(row);
        }
      }
      fs::create_directories(out);
      atomic_json(out / "eval.json", {{"seed", root_seed}, {"matches", rows}});
      std::printf("PASS frozen-policy evaluation, %zu matches\n", rows.size());
      return 0;
    }
    if (!rival.empty() || !policy_dir.empty()) throw std::runtime_error("evaluation options supplied to training");
    if (!out.parent_path().empty()) fs::create_directories(out.parent_path());
    if (!fs::create_directory(out)) throw std::runtime_error("run directory already exists; refusing to repeat a timed run");
    std::ofstream results(out / "matches.jsonl");
    std::ofstream history(out / "generations.jsonl");
    results.exceptions(std::ios::badbit | std::ios::failbit);
    history.exceptions(std::ios::badbit | std::ios::failbit);
    Policy best;
    atomic_json(out / "best_policy.json", encode(best, profile));
    atomic_json(out / "checkpoint.json", {{"profile", profile}, {"status", "starting"}, {"budget_seconds", budget}, {"seed", root_seed}});

    int generation = 0;
    int promotions = 0;
    int total_matches = 0;
    const auto start = Clock::now();
    const auto deadline = start + std::chrono::seconds(budget);
    const auto seconds = [&](Clock::time_point now) { return std::chrono::duration<double>(now - start).count(); };
    std::printf("START %s budget_seconds=%d seed=%u\n", profile.c_str(), budget, root_seed);
    while (Clock::now() < deadline) {
      const Policy candidate = mutate(best, rng, generation);
      std::array<double,2> totals{};
      json rows = json::array();
      bool cutoff = false;
      for (int opponent : entries) {
        if (opponent == selected) continue;
        for (int seat = 0; seat < 2 && !cutoff; ++seat) {
          const Trial trial{opponent, int(rng() % setup->arenas.size()), seat, uint32_t(rng())};
          for (int version = 0; version < 2; ++version) {
            const Result result = match(*setup, selected, trial, version == 0 ? &best : &candidate, nullptr, deadline);
            if (result.cutoff) {
              cutoff = true;
              break;
            }
            totals[version] += fitness(result, seat);
            json row = match_row(*setup, selected, trial, result);
            row["generation"] = generation;
            row["strategy"] = version == 0 ? "incumbent" : "candidate";
            rows.push_back(row);
          }
        }
        if (cutoff) break;
      }
      const auto commit_time = Clock::now();
      const bool complete = !cutoff && commit_time < deadline;
      const bool promoted = complete && totals[1] > totals[0] + 0.025;
      if (promoted) {
        best = candidate;
        ++promotions;
        atomic_json(out / "best_policy.json", encode(best, profile));
      }
      for (auto& row : rows) {
        row["completed_generation"] = complete;
        results << row.dump() << '\n';
      }
      results.flush();
      total_matches += int(rows.size());
      if (!complete) break;
      ++generation;
      history << json{{"generation", generation-1}, {"candidate", encode(candidate, profile)}, {"scores", totals},
                      {"promoted", promoted}, {"elapsed_s", seconds(commit_time)}}.dump() << '\n';
      history.flush();
      atomic_json(out / "checkpoint.json", {{"profile", profile}, {"status", "training"}, {"seed", root_seed},
                  {"completed_matches", total_matches}, {"completed_generations", generation}, {"promotions", promotions},
                  {"elapsed_seconds", seconds(commit_time)}, {"budget_seconds", budget}, {"policy", encode(best, profile)}});
      std::printf("PROGRESS %s elapsed_s=%.9f generations=%d matches=%d promotions=%d\n", profile.c_str(),
                  seconds(commit_time), generation, total_matches, promotions);
    }
    const double observed = seconds(Clock::now());
    const json report{{"profile", profile}, {"status", "complete"}, {"seed", root_seed},
                      {"completed_matches", total_matches}, {"completed_generations", generation}, {"promotions", promotions},
                      {"elapsed_seconds", budget}, {"cutoff_observed_seconds", observed}, {"policy", encode(best, profile)}};
    atomic_json(out / "final_report.json", report);
    atomic_json(out / "checkpoint.json", report);
    std::printf("CUTOFF %s budget_seconds=%d observed_seconds=%.9f generations=%d matches=%d promotions=%d\n",
                profile.c_str(), budget, observed, generation, total_matches, promotions);
    return generation ? 0 : 1;
  } catch (const std::exception& error) {
    std::fprintf(stderr, "Fighter harness: %s\n", error.what());
    return 2;
  }
}
}
