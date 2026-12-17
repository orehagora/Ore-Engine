#include "../contracts.h"
#include "../runtime/runtime.h"
#include "gd.h"
#include <SDL3/SDL_timer.h>
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <deque>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace roof_market {
namespace {

constexpr int display_tick = 48;
constexpr int loading_ticks = 240;
constexpr int retry_card_ticks = 60;
constexpr int death_ticks = 180;
constexpr int ordinary_clear_ticks = 72;
constexpr int kiln_presentation_ticks = 480;
constexpr int kiln_outbound_ticks = 240;
constexpr std::size_t shortcut_edge_goal = 7;
constexpr ActionMask all_actions = (bit(Action::Pointer) << 1) - 1;
constexpr ActionMask movement = bit(Action::Left) | bit(Action::Right);
enum class Presentation { None, Death, Clear, Kiln, Final };

struct ProfilePayload {
  std::string receipt;
  std::set<std::string> awards;
  std::string shortcut_edge;
};

bool is_shortcut_exit(const Edge& edge) {
  return edge.kind == "Optional one-way" && edge.feature == "shortcut" && !edge.walk;
}

class ProfileLock {
public:
  explicit ProfileLock(const std::string& path) {
    file_ = CreateFileA((path + ".lock").c_str(), GENERIC_READ | GENERIC_WRITE,
                       FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file_ != INVALID_HANDLE_VALUE)
      locked_ = LockFileEx(file_, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0, &region_) != 0;
  }
  ~ProfileLock() {
    if (locked_) UnlockFileEx(file_, 0, 1, 0, &region_);
    if (file_ != INVALID_HANDLE_VALUE) CloseHandle(file_);
  }
  explicit operator bool() const { return locked_; }
private:
  HANDLE file_{INVALID_HANDLE_VALUE};
  OVERLAPPED region_{};
  bool locked_{};
};

std::string identity(const std::string& source, const std::string& phase, int ordinal) {
  return source + "|" + phase + "|" + std::to_string(ordinal);
}

Vec3 read_point(const Json& data) {
  return {data.at(0).get<double>(), data.at(1).get<double>(), data.at(2).get<double>()};
}

bool overlaps(const UiTarget& target, const glm::dvec2& p) {
  return p.x >= target.min.x && p.x < target.max.x && p.y >= target.min.y && p.y < target.max.y;
}

int event_priority(EventKind kind) {
  switch (kind) {
  case EventKind::Lethal: return 0;
  case EventKind::ShotHit: return 1;
  case EventKind::Stomp: case EventKind::ShellHit: return 2;
  case EventKind::Hurt: return 3;
  case EventKind::Pickup: case EventKind::Credit: case EventKind::Life: return 4;
  case EventKind::KilnRanged: return 5;
  case EventKind::KilnBridge: return 6;
  case EventKind::Clear: return 7;
  case EventKind::Transfer: return 8;
  case EventKind::Checkpoint: return 9;
  default: return 10;
  }
}

} // namespace

namespace {
// Value-owned state that participates in simulation. Keep file handles and
// persistence bookkeeping in Session::State, outside the copied payload.
struct SessionStateData {
  AttemptState attempt;
  Screen screen{Screen::Title}, keys_from{Screen::Title};
  Presentation presentation{Presentation::None};
  std::uint64_t visit{}, attempt_number{}, frame{}, screen_ticks{}, last_transaction{}, run{};
  std::int64_t lives{3}, score{200}, cumulative_discs{}, best{}, debits{};
  int loading_hold{loading_ticks};
  std::size_t stage_index{}, ordered_clears{};
  std::string checkpoint, destination, kiln_result, opening_cell;
  int opening_clock{};
  double opening_star_until{-1};
  std::string camera_chart;
  double camera_x{};
  bool harder{}, continued{}, shortcut_used{}, replay_available{}, has_transaction{};
  bool deathless_kiln_armed{};
  bool continue_available{}, hd_text{};
  ActionMask blocked{}, raw_previous{};
  UiAction focus{UiAction::Play};
  std::set<std::string> actor_phase_payments;
  std::set<std::string> star_victims;
  std::vector<std::string> cues, toasts;
};
} // namespace

struct Session::State : SessionStateData {
  const CampaignSpec& spec;
  const std::string profile_path;
  const std::string nonce;
  const bool predicting;
  std::deque<ProfilePayload> profile_queue;
  bool trace_enabled{};
  ActionMask trace_previous{};
  std::ifstream input_trace;
  std::ofstream report;
  Json trace_row;

  State(const CampaignSpec& campaign, std::string path)
      : spec(campaign), profile_path(std::move(path)),
        nonce(datetime_now() + "/" + std::to_string(SDL_GetPerformanceCounter())), predicting(false) {}

  explicit State(const State& source)
      : SessionStateData(source), spec(source.spec), predicting(true) {}

  std::string mode() const {
    std::string value;
    if (harder) value += 'R';
    if (shortcut_used) value += 'S';
    if (continued) value += 'C';
    return value.empty() ? "N" : value;
  }

  void log(const char* type, const std::string& id, const Json& detail = {}) {
    if (predicting || !report.is_open() || !report) return;
    Json row{{"frame", frame}, {"tick", attempt.tick}, {"visit", visit},
                   {"stage", attempt.stage}, {"cell", attempt.cell}, {"type", type}, {"id", id},
                   {"lives", lives}, {"score", score}, {"discs", cumulative_discs}};
    if (!detail.is_null()) row["detail"] = detail;
    report << row.dump() << '\n';
    report.flush();
  }

  void sound(const std::string& cue) {
    if (spec.enabled("event_audio") && !cue.empty() &&
        std::find(cues.begin(), cues.end(), cue) == cues.end()) {
      cues.push_back(cue);
      log("cue", cue);
    }
  }

  void submit_awards(const std::string& cause, const std::set<std::string>& requested,
                     const std::string& committed_shortcut = {}) {
    if (predicting || !spec.enabled("award_dispatch") ||
        (requested.empty() && committed_shortcut.empty())) return;
    ProfilePayload payload{nonce + "/" + std::to_string(run) + "/" + std::to_string(visit) + "/" +
                            std::to_string(attempt_number) + "/" + cause, {}, {}};
    const auto event_mode = mode();
    for (const auto& row : spec.tables.at("decisions").at("award_eligibility")) {
      const auto id = row.at("id").get<std::string>();
      if (!row.at("modes").value(event_mode, false)) continue;
      if (requested.count(id)) payload.awards.insert(id);
      // Cumulative progress accepts ordinary fresh runs only. Freeze eligibility here.
      if (id == "shortcut" && !harder && !continued) payload.shortcut_edge = committed_shortcut;
    }
    if (!payload.awards.empty() || !payload.shortcut_edge.empty())
      profile_queue.push_back(std::move(payload));
  }

  void flush_profile() {
    if (predicting || profile_queue.empty() || profile_path.empty()) return;
    const ProfileLock lock(profile_path);
    if (!lock) return;
    while (!profile_queue.empty() && !profile_path.empty()) {
      std::error_code error;
      const bool exists = std::filesystem::exists(profile_path, error);
      if (error) return;
      Json all = Json::object();
      if (exists) {
        std::ifstream input(profile_path, std::ios::binary);
        if (!input) return;
        all = Json::parse(input, nullptr, false);
        if (!all.is_object()) return;
      }
      if (!all.contains(title)) all[title] = Json::object();
      Json& profile = all[title];
      if (!profile.is_object()) return;
      for (auto key : {"earned", "tally", "receipts"})
        if (!profile.contains(key)) profile[key] = Json::object();
      if (!profile["earned"].is_object() || !profile["tally"].is_object() || !profile["receipts"].is_object())
        return;
      const auto& payload = profile_queue.front();
      if (profile["receipts"].contains(payload.receipt)) {
        profile_queue.pop_front();
        continue;
      }
      auto awards = payload.awards;
      std::set<std::string> shortcut_edges;
      const auto saved_edges = profile.find("shortcut_edges");
      if (saved_edges != profile.end()) {
        if (!saved_edges->is_array()) return;
        for (const auto& value : *saved_edges) {
          if (!value.is_string()) return;
          const auto& id = value.get_ref<const std::string&>();
          const auto edge = spec.edges.find(id);
          if (edge == spec.edges.end() || !is_shortcut_exit(edge->second)) return;
          shortcut_edges.insert(id);
        }
      }
      if (!payload.shortcut_edge.empty() && shortcut_edges.insert(payload.shortcut_edge).second) {
        profile["shortcut_edges"] = shortcut_edges;
        if (shortcut_edges.size() == shortcut_edge_goal && !profile["earned"].contains("shortcut"))
          awards.insert("shortcut");
      }
      std::vector<std::string> newly_earned;
      for (const auto& id : awards) {
        if (!profile["earned"].contains(id)) {
          profile["earned"][id] = datetime_now();
          newly_earned.push_back(id);
        }
        const auto tally = profile["tally"].find(id);
        constexpr auto max_tally = (std::numeric_limits<std::int64_t>::max)();
        if (tally != profile["tally"].end() &&
            (!tally->is_number_integer() ||
             (tally->is_number_unsigned() && tally->get<std::uint64_t>() >= static_cast<std::uint64_t>(max_tally)) ||
             tally->get<std::int64_t>() < 0 || tally->get<std::int64_t>() == max_tally)) return;
        profile["tally"][id] = profile["tally"].value(id, std::int64_t{0}) + 1;
      }
      profile["receipts"][payload.receipt] = awards;
      if (!write_atomic(profile_path, all.dump(1))) return;
      for (const auto& id : newly_earned) {
        toasts.push_back(id);
        log("achievement", id);
      }
      profile_queue.pop_front();
    }
  }

  void enter(Screen next, UiAction target = UiAction::Back) {
    screen = next;
    focus = target;
    screen_ticks = 0;
    blocked |= raw_previous;
    log("screen", std::to_string(static_cast<int>(screen)));
  }

  void reset_attempt(Form form, bool retry) {
    const Stage& stage = spec.stages.at(stage_index);
    auto paid = retry ? std::move(attempt.paid) : std::set<std::string>{};
    attempt = {};
    attempt.paid = std::move(paid);
    attempt.stage = stage.id;
    attempt.cell = stage.entry_cell;
    attempt.position = stage.spawn;
    attempt.visit = visit;
    attempt.harder = harder;
    attempt.form = form;
    attempt.clock_ticks = spec.enabled("clock") ? stage.clock_seconds * display_tick : 0;
    if (retry && !checkpoint.empty()) {
      const auto& row = spec.cases.at("checkpoint_bindings").at(checkpoint);
      attempt.cell = row.at("second_retry");
      attempt.position = read_point(row.at("stage_xyz"));
      attempt.runtime["checkpoint"] = checkpoint;
      if (checkpoint == "CP-2-2") attempt.motion = Motion::Wet;
    }
    ++attempt_number;
    camera_chart.clear();
    follow_camera();
    has_transaction = false;
    kiln_result.clear();
    star_victims.clear();
    presentation = Presentation::None;
    loading_hold = retry ? retry_card_ticks : loading_ticks;
    enter(Screen::Loading);
  }

  void follow_camera() {
    const auto it = spec.cells.find(attempt.cell);
    if (it == spec.cells.end()) return;
    const auto& chart = it->second.chart;
    double low = it->second.bounds.min.x, high = it->second.bounds.max.x;
    for (const auto& [id, cell] : spec.cells) {
      if (cell.stage != attempt.stage || cell.chart != chart) continue;
      low = std::min(low, cell.bounds.min.x);
      high = std::max(high, cell.bounds.max.x);
    }
    const bool continuing = camera_chart == chart && opening_cell == attempt.cell;
    const double desired = high - low >= 24.0 ? std::clamp(attempt.position.x, low + 12.0, high - 12.0) :
                                                    (low + high) * .5;
    camera_x = continuing && spec.enabled("side.cam.no_back") ? std::max(desired, camera_x) : desired;
    camera_chart = chart;
  }

  void admit_stage(std::size_t index, Form form) {
    stage_index = index;
    checkpoint.clear();
    actor_phase_payments.clear();
    ++visit;
    reset_attempt(form, false);
  }

  void new_run(bool hard, bool via_continue) {
    const std::size_t start = via_continue ? static_cast<std::size_t>(spec.stages[stage_index].world - 1) * 4 : 0;
    ++run;
    lives = 3;
    score = via_continue ? 0 : 200;
    cumulative_discs = 0;
    debits = 0;
    ordered_clears = 0;
    harder = hard;
    continued = via_continue;
    deathless_kiln_armed = !hard && !via_continue;
    if (!via_continue) shortcut_used = false;
    replay_available = continue_available = false;
    best = std::max(best, score);
    admit_stage(start, Form::Base);
  }

  void begin_presentation(Presentation next) {
    presentation = next;
    screen_ticks = 0;
    blocked |= raw_previous;
  }

  void die(bool timeout, const AttemptEvent* cause = nullptr) {
    if (presentation != Presentation::None) return;
    if (timeout) attempt.clock_ticks = 0;
    lives = std::max<std::int64_t>(0, lives - 1);
    ++debits;
    sound(timeout ? "timeout" : "death");
    begin_presentation(Presentation::Death);
    log("debit", timeout ? "timeout" : "death",
        Json{{"source", cause ? cause->source : attempt.stage}, {"toi", cause ? cause->toi : 1.0},
             {"position", {attempt.position.x, attempt.position.y, attempt.position.z}},
             {"contact", cause ? cause->data : Json{}}});
  }

  bool ordered_finish() const {
    return ordered_clears == spec.stages.size() && !continued && !shortcut_used;
  }

  void update_presentation() {
    if (presentation == Presentation::Death) {
      if (screen_ticks < death_ticks) return;
      if (lives > 0) {
        reset_attempt(Form::Base, true);
      } else {
        presentation = Presentation::None;
        continue_available = spec.enabled("continue");
        enter(Screen::GameOver, continue_available ? UiAction::Continue : UiAction::Home);
      }
      return;
    }
    if ((presentation == Presentation::Kiln || presentation == Presentation::Final) &&
        screen_ticks == ticks_per_second) {
      sound("relight");
      if (presentation == Presentation::Kiln && attempt.stage == "1-4")
        submit_awards("1-4-relight", {"world_one"});
      if (presentation == Presentation::Final && harder && ordered_finish())
        submit_awards("8-4-relight", {"repeat_clear"});
      flush_profile();
    }
    if (presentation == Presentation::Final) {
      if (screen_ticks == 3 * ticks_per_second) sound("dawn");
      if (screen_ticks < 6 * ticks_per_second) return;
      std::set<std::string> awards;
      if (!harder && ordered_finish()) awards = {"first_clear", "no_shortcuts"};
      if (lives >= 10) awards.insert("ten_lives");
      submit_awards("ENDING", awards);
      replay_available = spec.enabled("repeat") && !harder && ordered_finish();
      presentation = Presentation::None;
      const auto ending_focus = harder ? UiAction::Back :
          replay_available ? UiAction::Replay : UiAction::Keys;
      enter(Screen::Ending, ending_focus);
      sound("ending");
      return;
    }
    const auto hold = presentation == Presentation::Clear ? ordinary_clear_ticks :
                         kiln_presentation_ticks + kiln_outbound_ticks;
    if (screen_ticks < static_cast<unsigned>(hold)) return;
    const auto stage = std::find_if(spec.stages.begin(), spec.stages.end(), [&](const Stage& row) {
      return row.id == destination;
    });
    if (stage == spec.stages.end()) throw std::runtime_error("clear has no numbered destination");
    const auto form = attempt.form;
    const bool world_five = attempt.stage == "4-4" && stage->id == "5-1" && !kiln_result.empty();
    if (world_five) submit_awards("4-4-to-5-1", {"world_five"});
    admit_stage(static_cast<std::size_t>(stage - spec.stages.begin()), form);
  }

  bool harder_ending() const { return screen == Screen::Ending && harder; }

  void return_to_title() {
    continue_available = replay_available = false;
    enter(Screen::Title, UiAction::Play);
  }

  bool allowed(UiAction action) const {
    if (harder_ending()) return false;
    switch (action) {
    case UiAction::Play: return screen == Screen::Title;
    case UiAction::Keys: return spec.enabled("keys") &&
        (screen == Screen::Title || screen == Screen::Pause || screen == Screen::Ending);
    case UiAction::Resume: return screen == Screen::Pause;
    case UiAction::Continue: return screen == Screen::GameOver && continue_available;
    case UiAction::Home: return screen == Screen::GameOver || screen == Screen::Ending;
    case UiAction::Replay: return screen == Screen::Ending && replay_available;
    case UiAction::Back: return screen == Screen::Keys;
    }
    return false;
  }

  void menu_action(UiAction action) {
    if (!allowed(action)) return;
    switch (action) {
    case UiAction::Play: new_run(false, false); break;
    case UiAction::Replay: new_run(true, false); break;
    case UiAction::Continue: new_run(harder, true); break;
    case UiAction::Keys: keys_from = screen; enter(Screen::Keys); break;
    case UiAction::Back:
      enter(keys_from, keys_from == Screen::Title ? UiAction::Play :
            keys_from == Screen::Pause ? UiAction::Resume :
            replay_available ? UiAction::Replay : UiAction::Keys);
      break;
    case UiAction::Resume: enter(Screen::Play); break;
    case UiAction::Home:
      return_to_title();
      break;
    }
    sound("ui_select");
  }

  InputFrame filter(InputFrame input) {
    if (trace_enabled) {
      input = {};
      if (!trace_row.is_object() || trace_row.at("frame").get<std::uint64_t>() < frame) {
        std::string line;
        if (std::getline(input_trace, line)) {
          trace_row = Json::parse(line);
          if (trace_row.at("frame").get<std::uint64_t>() < frame)
            throw std::runtime_error("input trace frames must be strictly ascending");
        } else {
          trace_row = nullptr;
        }
      }
      input.held = trace_previous;
      if (trace_row.is_object() && trace_row.at("frame").get<std::uint64_t>() == frame) {
        input.held = trace_row.at("held").get<ActionMask>() & all_actions;
        if (trace_row.contains("pointer")) {
          input.pointer = {trace_row["pointer"][0].get<double>(), trace_row["pointer"][1].get<double>()};
          input.pointer_inside = true;
        }
      }
      input.pressed = input.held & ~trace_previous;
      input.released = trace_previous & ~input.held;
      trace_previous = input.held;
    }
    blocked &= input.held | input.pressed;
    input.pressed &= ~blocked;
    raw_previous = input.held;
    input.held &= ~blocked;
    if ((input.held & movement) == movement) {
      input.held &= ~movement;
      input.pressed &= ~movement;
    }
    return input;
  }
};

Session::Session(const CampaignSpec& spec, const std::string& profile_path)
    : state_(std::make_unique<State>(spec, profile_path)) {}
Session::Session(std::unique_ptr<State> state) : state_(std::move(state)) {}
Session::~Session() = default;

std::unique_ptr<Session> Session::fork_for_prediction() const {
  return std::unique_ptr<Session>(new Session(std::make_unique<State>(*state_)));
}

const AttemptState& Session::attempt_state() const { return state_->attempt; }

Session::AttemptStatus Session::attempt_status() const {
  const auto& s = *state_;
  if (s.presentation == Presentation::Death || s.screen == Screen::GameOver) return AttemptStatus::Failed;
  if (s.presentation != Presentation::None) return AttemptStatus::Cleared;
  return s.screen == Screen::Play ? AttemptStatus::Active : AttemptStatus::Inactive;
}

void Session::configure_verification(bool hd_text, const std::string& input_trace,
                                     const std::string& report_path) {
  auto& s = *state_;
  if (s.predicting) throw std::logic_error("prediction sessions cannot attach verification files");
  s.hd_text = hd_text;
  if (!input_trace.empty()) {
    s.input_trace.open(input_trace);
    if (!s.input_trace) throw std::runtime_error("cannot open verification input trace");
    s.trace_enabled = true;
  }
  if (!report_path.empty()) {
    s.report.open(report_path, std::ios::app);
    if (!s.report) throw std::runtime_error("cannot open verification receipt log");
    s.log("screen", "Title");
  }
}

void Session::step(const InputFrame& raw_input) {
  auto& s = *state_;
  ++s.frame;
  ++s.screen_ticks;
  s.cues.clear();
  s.toasts.clear();
  auto input = s.filter(raw_input);
  s.flush_profile();
  if (s.presentation != Presentation::None) {
    s.update_presentation();
    return;
  }
  if (s.screen == Screen::Loading) {
    if (s.screen_ticks >= static_cast<unsigned>(s.loading_hold)) s.enter(Screen::Play);
    return;
  }
  if (s.screen == Screen::Play) {
    const bool locked = s.attempt.lock_ticks > 0;
    if (!locked && input.fresh(Action::Back) && s.spec.enabled("pause")) {
      s.enter(Screen::Pause, UiAction::Resume);
      s.sound("ui_select");
      return;
    }
    if (locked) {
      s.blocked |= s.raw_previous;
      input = {};
      input.owner = ActionOwner::Locked;
    } else {
      input.owner = ActionOwner::Attempt;
      if (!s.spec.enabled("ranged") || s.attempt.form != Form::Ranged) {
        input.pressed &= ~bit(Action::Fire);
        input.held &= ~bit(Action::Fire);
      }
    }
    s.opening_clock = s.attempt.clock_ticks;
    s.opening_star_until = s.attempt.runtime.value("star_until", -1.0);
    s.opening_cell = s.attempt.cell;
    auto transaction = step_attempt(s.spec, s.attempt, input);
    apply_session_event(transaction);
    s.follow_camera();
    if (s.spec.enabled("clock") && s.presentation == Presentation::None && s.kiln_result.empty()) {
      s.attempt.clock_ticks = std::max(0, s.opening_clock - 1);
      if (s.attempt.clock_ticks == 99 * display_tick) s.sound("urgency");
    } else if (s.presentation != Presentation::Death) {
      s.attempt.clock_ticks = s.opening_clock;
    }
    s.flush_profile();
    return;
  }
  if (s.harder_ending()) {
    if (input.fresh(Action::Back)) {
      s.return_to_title();
      s.sound("ui_select");
    }
    return;
  }
  if (input.fresh(Action::Back)) {
    if (s.screen == Screen::Pause) s.menu_action(UiAction::Resume);
    else if (s.screen == Screen::Keys) s.menu_action(UiAction::Back);
    else if (s.screen == Screen::GameOver || s.screen == Screen::Ending) s.menu_action(UiAction::Home);
    return;
  }
  if (input.fresh(Action::Keys) && s.allowed(UiAction::Keys)) {
    s.menu_action(UiAction::Keys);
    return;
  }
  const auto view = snapshot();
  if (input.fresh(Action::Pointer) && input.pointer_inside) {
    for (const auto& target : view.targets)
      if (overlaps(target, input.pointer)) {
        s.menu_action(target.action);
        return;
      }
  }
  std::vector<UiAction> actions;
  for (const auto& target : view.targets)
    if (std::find(actions.begin(), actions.end(), target.action) == actions.end())
      actions.push_back(target.action);
  if (!actions.empty()) {
    const auto current = std::find(actions.begin(), actions.end(), s.focus);
    const std::size_t selected = current == actions.end() ? 0 : static_cast<std::size_t>(current - actions.begin());
    if (input.fresh(Action::Left) || input.fresh(Action::Climb))
      s.focus = actions[(selected + actions.size() - 1) % actions.size()];
    else if (input.fresh(Action::Right) || input.fresh(Action::Consent))
      s.focus = actions[(selected + 1) % actions.size()];
  }
  if (input.fresh(Action::Accept) || input.fresh(Action::Jump)) s.menu_action(s.focus);
}

void Session::apply_session_event(const AttemptTransaction& transaction) {
  auto& s = *state_;
  if (s.screen != Screen::Play || s.presentation != Presentation::None ||
      transaction.visit != s.visit || (s.has_transaction && transaction.tick <= s.last_transaction)) return;
  s.has_transaction = true;
  s.last_transaction = transaction.tick;

  std::vector<const AttemptEvent*> ordered;
  for (const auto& event : transaction.events)
    if (event.eligible && std::isfinite(event.toi) && event.toi > 0.0 && event.toi <= 1.0)
      ordered.push_back(&event);
  std::stable_sort(ordered.begin(), ordered.end(), [](const auto* a, const auto* b) {
    return std::make_tuple(a->toi, event_priority(a->kind), a->edge.empty() ? a->source : a->edge, a->ordinal) <
           std::make_tuple(b->toi, event_priority(b->kind), b->edge.empty() ? b->source : b->edge, b->ordinal);
  });

  const bool clock_running = s.spec.enabled("clock") && s.kiln_result.empty();
  if (clock_running && s.opening_clock <= 0) {
    s.die(true);
    return;
  }
  std::string cell = s.opening_cell;
  const auto eligible_edge = [&](const AttemptEvent& event) -> const Edge* {
    const auto edge = s.spec.edges.find(event.edge);
    if (edge == s.spec.edges.end() || (edge->second.from != cell &&
        !(edge->second.walk && edge->second.to == cell)) ||
        (!edge->second.feature.empty() && !s.spec.enabled(edge->second.feature))) return nullptr;
    return &edge->second;
  };
  for (auto first = ordered.begin(); first != ordered.end();) {
    auto last = std::find_if(first, ordered.end(), [&](const auto* event) { return event->toi != (*first)->toi; });
    const auto lethal = std::find_if(first, last, [](const auto* event) {
      return event->kind == EventKind::Lethal && event->independent;
    });
    if (lethal != last) {
      s.die(false, *lethal);
      return;
    }
    const auto kiln = s.spec.cases.at("kilns").find(cell);
    const auto kiln_end = s.spec.cases.at("kilns").end();
    const auto legal_terminal = [&](const AttemptEvent& event) {
      if (event.kind == EventKind::KilnBridge || event.kind == EventKind::KilnRanged)
        return s.kiln_result.empty() && s.spec.enabled("kiln_result") && kiln != kiln_end &&
               (event.kind != EventKind::KilnRanged || s.spec.enabled("kiln_ranged"));
      if (event.kind != EventKind::Clear) return false;
      const auto* edge = eligible_edge(event);
      return edge && (edge->kind == "Ordinary one-way" || edge->kind == "Terminal") &&
             (kiln == kiln_end || !s.kiln_result.empty());
    };
    const bool final_clock_boundary = clock_running && s.opening_clock == 1 && (*first)->toi >= 1.0 - 1e-9 &&
                                      s.kiln_result.empty();
    if (final_clock_boundary && std::none_of(first, last, [&](const auto* event) {
      return legal_terminal(*event);
    })) {
      s.die(true);
      return;
    }

    bool edge_committed = false;
    std::set<std::string> awards;
    std::string committed_shortcut;
    for (auto it = first; it != last; ++it) {
      const auto& event = **it;
      if (event.kind == EventKind::Timeout) {
        if (s.kiln_result.empty()) s.die(true, &event);
        continue;
      }
      if (event.kind == EventKind::Checkpoint) {
        const auto& bindings = s.spec.cases.at("checkpoint_bindings");
        const auto binding = bindings.find(event.source);
        if (!edge_committed && s.checkpoint.empty() && s.spec.enabled("checkpoint") &&
            binding != bindings.end() && binding->at("second_retry") == cell) {
          s.checkpoint = event.source;
          s.log("checkpoint", event.source);
        }
        continue;
      }
      if (event.kind == EventKind::Transfer || event.kind == EventKind::Clear) {
        const auto* edge = eligible_edge(event);
        if (edge_committed || !edge) continue;
        if (event.kind == EventKind::Clear && !legal_terminal(event)) continue;
        edge_committed = true;
        if (edge->kind == "Optional one-way") {
          s.shortcut_used = true;
          if (edge->from == cell && is_shortcut_exit(*edge)) committed_shortcut = edge->id;
          s.destination = s.spec.cells.at(edge->to).stage;
          s.begin_presentation(Presentation::Clear);
        } else if (event.kind == EventKind::Clear) {
          s.destination = edge->id == "ENDING" ? "ENDING" : s.spec.cells.at(edge->to).stage;
          if (s.stage_index == s.ordered_clears) ++s.ordered_clears;
          if (s.attempt.stage == "1-1") {
            awards.insert("stage_one");
            const auto marker = event.data.value("marker_fraction", 0.0);
            if (marker >= .8 && marker <= 1.0) awards.insert("high_goal");
            if (s.spec.enabled("clock") && (s.opening_clock + display_tick - 1) / display_tick >= 200)
              awards.insert("timer_200");
          }
          if (s.destination == "ENDING") {
            s.begin_presentation(Presentation::Final);
          } else {
            s.begin_presentation(s.kiln_result.empty() ? Presentation::Clear : Presentation::Kiln);
          }
        } else {
          if (s.deathless_kiln_armed && edge->id == "1-4-BC" && cell == edge->from) {
            s.deathless_kiln_armed = false;
            if (s.debits == 0 && !s.shortcut_used && !s.continued)
              awards.insert("deathless_kiln");
          }
          cell = edge->from == cell ? edge->to : edge->from;
          if (edge->lock_ticks) s.blocked |= s.raw_previous;
        }
        s.log("edge", edge->id);
        s.sound(event.cue);
        continue;
      }
      if (event.kind == EventKind::KilnBridge || event.kind == EventKind::KilnRanged) {
        if (!legal_terminal(event) || edge_committed) continue;
        s.kiln_result = event.kind == EventKind::KilnRanged ? "ranged" : "bridge";
        if (event.kind == EventKind::KilnRanged) {
          s.score += 5000;
          s.best = std::max(s.best, s.score);
          awards.insert("ranged_kiln");
        }
        s.sound(event.cue.empty() ? "release" : event.cue);
        s.log("kiln", s.kiln_result);
        continue;
      }
      if (event.kind == EventKind::Achievement) {
        // Runtime witnesses can only request local, physics-dependent awards.
        if (event.cue == "stomp_five" || event.cue == "shell_three" ||
            event.cue == "invincible_three" || event.cue == "hidden_block")
          awards.insert(event.cue);
        continue;
      }
      if (event.kind != EventKind::Credit || !event.cue.empty()) s.sound(event.cue);
      if (event.kind == EventKind::Contact && event.phase == "presentation") {
        s.log("kiln_presentation", event.source);
        s.sound("relight_ready");
      }
      if (event.kind == EventKind::Contact && event.source == "1-1-A-P04" && event.phase == "bump")
        awards.insert("hidden_block");
      if (event.kind == EventKind::Pickup && s.spec.rewards.count(event.source)) {
        const auto& eligible = s.spec.tables.at("decisions").at("power_sources");
        if (event.data.is_object() && event.data.value("fresh_credit", false) &&
            std::find(eligible.begin(), eligible.end(), Json(event.source)) != eligible.end()) {
          if (event.phase == "growth") { awards.insert("power"); awards.insert("grown"); }
          if (event.phase == "ranged") { awards.insert("power"); awards.insert("ranged"); }
          if (event.phase == "star") awards.insert("power");
        }
        if (event.phase == "star") {
          const auto now = transaction.tick + event.toi;
          if (s.opening_star_until <= now) s.star_victims.clear();
          s.opening_star_until = std::max(s.opening_star_until, now + 1200.0);
        }
      }
      if (!s.spec.enabled("visit_credit") || event.source.empty() ||
          (event.score <= 0 && event.discs <= 0 && event.lives <= 0)) continue;
      const auto reward = s.spec.rewards.find(event.source);
      const auto actor = s.spec.encounters.find(event.source);
      if (reward == s.spec.rewards.end() && actor == s.spec.encounters.end()) continue;
      if (reward != s.spec.rewards.end() && !reward->second.feature.empty() &&
          !s.spec.enabled(reward->second.feature)) continue;
      if (reward != s.spec.rewards.end() && reward->second.kind == "Timed multi-disc block" &&
          (event.ordinal < 0 || event.ordinal >= 10)) continue;
      const auto key = identity(event.source, event.phase, event.ordinal);
      if (actor != s.spec.encounters.end() &&
          !s.actor_phase_payments.insert(identity(event.source, event.phase, 0)).second) {
        s.attempt.paid.insert(key);
        continue;
      }
      if (!s.attempt.paid.insert(key).second) continue;
      if (actor != s.spec.encounters.end() && event.phase == "defeat" &&
          s.opening_star_until > transaction.tick + event.toi &&
          std::none_of(first, last, [&](const auto* witness) {
            return witness->source == event.source && (witness->kind == EventKind::ShotHit ||
                   witness->kind == EventKind::Stomp || witness->kind == EventKind::ShellHit);
          }) && s.star_victims.insert(event.source).second && s.star_victims.size() == 3)
        awards.insert("invincible_three");
      const int rung = event.data.value("rung", 0);
      if (rung == 5 || rung == 3) {
        for (auto witness = first; witness != last; ++witness) {
          if ((*witness)->source != event.source) continue;
          if (rung == 5 && (*witness)->kind == EventKind::Stomp) awards.insert("stomp_five");
          if (rung == 3 && (*witness)->kind == EventKind::ShellHit) awards.insert("shell_three");
        }
      }
      if (event.discs > 0) {
        const auto prior = s.cumulative_discs;
        s.cumulative_discs += event.discs;
        s.score += static_cast<std::int64_t>(event.discs) * 200;
        if (prior < 25 && s.cumulative_discs >= 25) awards.insert("discs_25");
        if (s.spec.enabled("disc_life")) {
          const auto extra = s.cumulative_discs / 100 - prior / 100;
          s.lives += extra;
          if (prior < 100 && extra > 0) awards.insert("discs_100");
        }
      } else {
        s.score += std::max(0, event.score);
        s.lives += std::max(0, event.lives);
      }
      s.best = std::max(s.best, s.score);
      s.sound(event.cue);
      s.log("receipt", key);
    }
    if (!awards.empty() || !committed_shortcut.empty()) {
      const auto cause = std::to_string(transaction.tick) + "/" + std::to_string(first - ordered.begin());
      s.submit_awards(cause, awards, committed_shortcut);
    }
    if (s.presentation != Presentation::None) return;
    first = last;
  }
  if (clock_running && s.opening_clock == 1 && s.kiln_result.empty()) s.die(true);
}

ViewSnapshot Session::snapshot() const {
  const auto& s = *state_;
  ViewSnapshot view = s.attempt.cell.empty() ? ViewSnapshot{} : attempt_view(s.spec, s.attempt);
  view.screen = s.screen;
  view.keys_from = s.keys_from;
  view.stage = s.attempt.stage;
  view.cell = s.attempt.cell;
  view.form = s.attempt.form;
  view.motion = s.attempt.motion;
  view.tick = s.attempt.tick;
  view.visit = s.visit;
  view.screen_ticks = s.screen_ticks;
  view.harder = s.harder;
  view.shortcut_used = s.shortcut_used;
  view.continued = s.continued;
  view.replay_available = s.replay_available;
  view.continue_available = s.continue_available;
  view.hd_text = s.hd_text;
  view.focus = s.focus;
  view.cues = s.cues;
  view.toasts = s.toasts;
  view.counters = {s.lives, s.score, s.cumulative_discs % 100,
                   (s.attempt.clock_ticks + display_tick - 1) / display_tick, s.best, view.stage};
  if (!s.spec.enabled("disc_life")) view.counters.discs = s.cumulative_discs;
  view.poses.clear();
  for (const auto& [id, pose] : s.attempt.poses) {
    view.poses.push_back(pose);
    const auto reward = s.spec.rewards.find(id);
    if (reward != s.spec.rewards.end()) view.poses.back().position -= reward->second.visual_offset;
  }
  if (s.kiln_result == "bridge")
    view.poses.push_back({view.cell + "-BRIDGE", view.cell, "released", {}, {}, 1.0, false});
  if (const auto it = s.spec.cells.find(view.cell); it != s.spec.cells.end()) {
    const auto& cell = it->second;
    const auto& camera = cell.data.at("cameras");
    const auto span = camera.value("proposed_follow_span_wh", Json::array({24, 18}));
    const auto entry = camera.value("proposed_entry_follow_target_xyz", Json::array({12, 1, 0}));
    view.camera.target = {s.camera_x, read_point(entry).y, 0};
    view.camera.eye = view.camera.target + Vec3{0, 0, 30};
    view.camera.span = {span[0].get<double>(), span[1].get<double>()};
  }
  switch (s.presentation) {
  case Presentation::Death:
    view.presentation_phase = s.screen_ticks < 28 ? "death_rise" :
                              s.screen_ticks < 80 ? "death_fall" : "death_hold";
    break;
  case Presentation::Clear: view.presentation_phase = "clear"; break;
  case Presentation::Kiln: case Presentation::Final:
    view.presentation_phase = s.screen_ticks < ticks_per_second ? "response" :
                              s.screen_ticks < 3 * ticks_per_second ? "relight" :
                              s.presentation == Presentation::Final ? "dawn" : "outbound";
    break;
  case Presentation::None: break;
  }
  if (s.spec.enabled("event_audio")) {
    view.music_paused = s.screen == Screen::Pause || (s.screen == Screen::Keys && s.keys_from == Screen::Pause);
    if (s.screen == Screen::Title || (s.screen == Screen::Keys && s.keys_from == Screen::Title)) view.music = "title";
    else if (s.screen == Screen::Ending || (s.screen == Screen::Keys && s.keys_from == Screen::Ending)) view.music = "ending";
    else if (s.presentation != Presentation::None && s.presentation != Presentation::Death) view.music = "victory";
    else if (s.presentation == Presentation::None && (s.screen == Screen::Play || view.music_paused)) {
      if (s.spec.enabled("star") && s.attempt.runtime.value("star_until", -1.0) > s.attempt.tick) view.music = "star";
      else if (s.spec.enabled("clock") && view.counters.time < 100) view.music = "urgency";
      else view.music = s.spec.stages[s.stage_index].data.value("family", "ground");
    }
  }
  if (view.screen != Screen::Play && view.screen != Screen::Loading) {
    view.targets = view_targets(s.spec, view);
    view.targets.erase(std::remove_if(view.targets.begin(), view.targets.end(),
        [&](const UiTarget& target) { return !s.allowed(target.action); }), view.targets.end());
  }
  return view;
}

} // namespace roof_market
