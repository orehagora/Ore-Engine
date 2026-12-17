#include "campaign.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace roof_market {
namespace {

constexpr auto left = bit(Action::Left), right = bit(Action::Right);
constexpr auto run = bit(Action::Run), jump = bit(Action::Jump), consent = bit(Action::Consent);
constexpr std::uint64_t frame_limit = 360000;
constexpr std::uint64_t cell_limit = 12000;
constexpr std::uint64_t screen_limit = 1200;
constexpr std::uint64_t wall_limit = 180;
constexpr int beam_width = 4, beam_depth = 4, macro_ticks = 36, commit_ticks = 18;

InputFrame player_input(ActionMask held, ActionMask previous) {
  InputFrame input;
  input.held = held;
  input.pressed = held & ~previous;
  input.released = previous & ~held;
  return input;
}

const char* screen_name(Screen screen) {
  constexpr std::array names{"title", "loading", "play", "pause", "keys", "game-over", "ending"};
  return names.at(static_cast<std::size_t>(screen));
}

Json point(const Vec3& v) { return Json::array({v.x, v.y, v.z}); }

Json observation(const ViewSnapshot& s, std::uint64_t frame) {
  return {{"frame", frame}, {"active_tick", s.tick}, {"screen_tick", s.screen_ticks},
          {"screen", screen_name(s.screen)}, {"stage", s.stage}, {"cell", s.cell},
          {"position", point(s.courier.position)}, {"velocity", point(s.courier.velocity)},
          {"courier_phase", s.courier.phase}, {"visit", s.visit},
          {"form", static_cast<int>(s.form)}, {"motion", static_cast<int>(s.motion)},
          {"lives", s.counters.lives}, {"time", s.counters.time}, {"score", s.counters.score},
          {"discs", s.counters.discs}, {"presentation", s.presentation_phase}, {"cues", s.cues},
          {"replay_available", s.replay_available}, {"continued", s.continued},
          {"shortcut_used", s.shortcut_used}, {"harder", s.harder}};
}

bool grounded(const ViewSnapshot& s) {
  return s.motion == Motion::Ground || s.motion == Motion::Crouch;
}

double top_at(const CollisionShape& shape, double x) {
  for (std::size_t i = 1; i < shape.profile.size(); ++i) {
    const auto& a = shape.profile[i - 1];
    const auto& b = shape.profile[i];
    if (x <= b.x && b.x > a.x)
      return a.y + (b.y - a.y) * std::clamp((x - a.x) / (b.x - a.x), 0., 1.);
  }
  return shape.bounds.max.y;
}

struct Break {
  double lip, receiver, rise;
};

class Driver {
  const CampaignSpec& spec_;
  std::vector<const CollisionShape*> floor_;
  std::vector<const Source*> movers_;
  std::vector<Break> gaps_;
  std::uint64_t first_tick_{}, jump_until_{}, unlock_{}, still_{}, recovery_until_{}, approach_hold_{};
  int recovery_count_{}, gate_step_{}, retries_{};
  ActionMask prior_{};
  bool kiln_crossing_{}, kiln_retreat_{}, wet_exit_{}, lower_stair_crossed_{}, dismounting_{};
  double last_x_{}, dismount_x_{};
  std::string intent_;

  ActionMask choose(ActionMask actions, const char* intent) {
    intent_ = intent;
    return actions;
  }

  ActionMask launch(const ViewSnapshot& s, ActionMask movement, int hold, const char* intent) {
    if (prior_ & jump) return choose(movement, "release jump before fresh press");
    jump_until_ = s.tick + hold;
    return choose(movement | jump, intent);
  }

  // Brake using observed speed. Reverse briefly if momentum carried us past the target.
  static ActionMask aim(const ViewSnapshot& s, double x, double tolerance = .08) {
    const double dx = x - s.courier.position.x;
    const double v = s.courier.velocity.x;
    const double braking = s.motion == Motion::Wet ? 6 : 20;
    const double stop = dx - v * std::abs(v) / (2 * braking);
    if (std::abs(stop) < tolerance) return 0;
    return stop < 0 ? left : right;
  }

  static bool stopped_at(const ViewSnapshot& s, double target) {
    return std::abs(s.courier.position.x - target) < .18 && std::abs(s.courier.velocity.x) < .16;
  }

  static ActionMask air_aim(const ViewSnapshot& s, double x) {
    const double v = s.courier.velocity.x;
    const double dx = x - s.courier.position.x;
    if (std::abs(dx) < .10 && std::abs(v) < .35) return 0;
    return dx - v * std::abs(v) / 16 < 0 ? left : right;
  }

  static ActionMask east_at(const ViewSnapshot& s, double speed) {
    if (s.courier.velocity.x >= speed) return 0;
    return right | (speed > 5.625 ? run : 0);
  }

  static const Pose* pose(const ViewSnapshot& s, const std::string& id) {
    for (const auto& p : s.poses)
      if (p.visible && p.id == id) return &p;
    return nullptr;
  }

  double deck_top(const Source& source, const Pose& p) const {
    return p.position.y + source.bounds.max.y - source.pivot.y;
  }

  std::vector<Break> breaks() const {
    std::vector<Break> result;
    for (std::size_t i = 1; i < floor_.size(); ++i) {
      const auto& a = *floor_[i - 1];
      const auto& b = *floor_[i];
      const double lip = a.bounds.max.x, receiver = b.bounds.min.x;
      const double rise = top_at(b, receiver) - top_at(a, lip);
      if (receiver > lip + .02 || (std::abs(receiver - lip) < .02 && rise > .22))
        result.push_back({lip, receiver, rise});
    }
    return result;
  }

  bool nearby_threat(const ViewSnapshot& s, double horizon, double upper_margin) const {
    const auto& root = s.courier.position;
    const double height = s.form == Form::Base ? 1.05 : 1.55;
    for (const auto& p : s.poses) {
      if (!p.visible || p.cell != s.cell) continue;
      const auto sep = p.id.find('/');
      const auto found = spec_.encounters.find(p.id.substr(0, sep));
      const bool projectile = p.phase == "hostile" || (sep != std::string::npos && found != spec_.encounters.end());
      if (!projectile) {
        if (found == spec_.encounters.end()) continue;
        const auto& kind = found->second.kind;
        if (kind.starts_with("lift") || kind == "spring" || kind == "vine" ||
            kind == "jar" || kind == "rotating_bar" || kind == "kiln_guardian" ||
            p.phase == "hidden" || p.phase == "retracted" || p.phase == "inert")
          continue;
      }
      const double dx = p.position.x - root.x;
      const double dy = p.position.y - root.y;
      if (dy < -.55 || dy > height + upper_margin || dx < -.55) continue;
      const double closing = std::max(2., s.courier.velocity.x - p.velocity.x);
      if (dx < .72 + closing * horizon) return true;
    }
    return false;
  }

  ActionMask wet(const ViewSnapshot& s, double x) {
    const auto age = s.tick - first_tick_;
    if (s.cell == "8-4-D") {
      const auto& route = spec_.cases.at("wet_stopped_entry").at(s.form == Form::Base ? "base" : "grown");
      const auto& strokes = route.at("strokes");
      const bool stroke = std::any_of(strokes.begin(), strokes.end(), [&](const auto& tick) {
        return tick.template get<std::uint64_t>() == age;
      });
      const auto east = age >= route.at("east").get<std::uint64_t>() ? right : 0;
      return choose(east | (stroke && !(prior_ & jump) ? jump : 0), "wet duct signed stroke cadence");
    }
    if (s.cell == "8-4-C") return choose(right, "carry the wet seam into the descending ramp contact");
    const auto& p = s.courier.position;
    const auto& v = s.courier.velocity;
    const double body_height = s.form == Form::Base ? 1.05 : 1.55;
    if (s.cell.ends_with("-C") && (wet_exit_ || x >= 21.7)) {
      if (wet_exit_) {
        if (x > 23.3 || v.y > .01) return choose(right, "ride the emergence stroke onto the apron");
        wet_exit_ = false;
      }
      if (std::abs(x - 22.925) > .13 || std::abs(v.x) > .35)
        return choose(aim(s, p.x - x + 22.925), "brake below the water exit");
      if (p.y <= -1.39 && v.y < 0 && !(prior_ & jump)) {
        wet_exit_ = true;
        return choose(right | jump, "fresh stroke at the ramp launch depth");
      }
      return choose(0, "wait for the ramp launch depth");
    }
    // Keep the stroke apex under the wet ceiling. At the last metre use the
    // actual aperture so a rejected seam can be approached at a different depth.
    double stroke_y = s.form == Form::Base ? -2.38 : -2.46;
    for (const auto& [id, edge] : spec_.edges) {
      if (!edge.walk || edge.from != s.cell || !edge.has_aperture) continue;
      const double socket = (edge.aperture.min.x + edge.aperture.max.x) * .5;
      if (socket - p.x > 1.1) continue;
      const double ceiling = edge.aperture.max.y - body_height;
      if (p.y > ceiling - .04 && v.y >= 0) return choose(0, "brake above wet aperture");
      stroke_y = std::max(stroke_y, edge.aperture.min.y + .16);
      if (p.y < edge.aperture.min.y && v.y < 0 && socket - p.x < .35)
        return choose((prior_ & jump) ? 0 : jump, "rise before retrying wet aperture");
    }
    const bool stroke = v.y <= .02 && p.y <= stroke_y && !(prior_ & jump);
    return choose(right | (stroke ? jump : 0), stroke ? "stroke to retain safe depth" : "swim east");
  }

  ActionMask gate(const ViewSnapshot& s, double x) {
    const bool lower = (s.cell == "7-4-B" && gate_step_ == 0) ||
                       (s.cell == "8-4-B" && gate_step_ == 1);
    const std::string edge_id = s.stage + "-correct-" + std::to_string(gate_step_ + 1);
    const auto& edge = spec_.edges.at(edge_id);
    const double target = (edge.aperture.min.x + edge.aperture.max.x) * .5;
    const double low_floor = s.cell == "8-4-B" ? 2 : 1;
    if (s.cell == "7-4-B" && lower && x < 13.1) {
      if (x < 11.65 || s.courier.position.y > .02)
        return choose(aim(s, s.courier.position.x - x + 12), "board and hold the descending deck");
      return choose(right, "walk off the lowered deck");
    }
    const bool need_stair = !lower || (s.cell == "8-4-B" && !lower_stair_crossed_);
    const double stair_target = s.courier.position.x - x + (lower ? 16.4 : 16.);
    if (need_stair) {
      if (lower && x > 14.1 && s.courier.position.y > low_floor + 1.8 && grounded(s))
        lower_stair_crossed_ = true;
      if (!grounded(s))
        return choose(air_aim(s, stair_target) | (s.tick < jump_until_ ? jump : 0),
                      "land on the upper stair");
      if (s.courier.position.y < low_floor + 1.4) {
        // The high lip on 7-4 needs a standing jump from x8. The
        // horizontal approach begins after the character rises into the air.
        if (s.cell == "7-4-B") {
          const double launch_x = s.courier.position.x - x + 8;
          if (stopped_at(s, launch_x)) return launch(s, 0, 95, "jump from rest at the high stair");
          return choose(aim(s, launch_x), "align with the high stair approach");
        }
        if (x >= 7.55 && x < 9.55) return launch(s, right, 72, "jump onto the signed upper stair");
        if (x >= 9.55) return choose(left, "return to the upper stair approach");
        return choose(right, "approach the upper stair");
      }
    }
    if (grounded(s) && stopped_at(s, target) &&
        s.courier.position.y >= edge.aperture.min.y &&
        s.courier.position.y + (s.form == Form::Base ? 1.05 : 1.55) <= edge.aperture.max.y)
      return choose((prior_ & consent) ? 0 : consent, "fresh consent at the ordered mouth");
    return choose(aim(s, target), "align and brake at the ordered mouth");
  }

  ActionMask kiln(const ViewSnapshot& s, double x, const Json& schedule) {
    // Session publishes a released bridge as an invisible marker.
    for (const auto& p : s.poses)
      if (p.id == s.cell + "-BRIDGE" && p.phase == "released")
        return choose(right, "walk to kiln dispatch");
    if (!kiln_crossing_) {
      const double target = s.courier.position.x - x + 6;
      if (!stopped_at(s, target)) return choose(aim(s, target), "stage on the safe kiln apron");
      const int period = schedule.at("period_ticks").get<int>();
      const auto& windows = schedule.at("branches").at("running_from_apron").at("reserved_positive");
      const int phase = static_cast<int>(s.tick % period);
      for (const auto& interval : windows) {
        if (phase >= interval[0].get<int>() + std::min(retries_, 3) * 6 &&
            phase <= interval[1].get<int>() &&
            !nearby_threat(s, .65, .3)) {
          kiln_crossing_ = true;
          break;
        }
      }
      if (!kiln_crossing_) return choose(0, "wait for kiln attack clearance");
    }
    if (x >= 25.45 && grounded(s)) kiln_retreat_ = true;
    if (kiln_retreat_) {
      if (x <= 23.9) kiln_retreat_ = false;
      else return choose(left, "restage west of the bridge release");
    }
    // Start the ascent on the approach so the courier clears the leading edge.
    if (grounded(s) && x >= 12.4 && x < 17.25)
      return launch(s, right | run, 70, "jump over the warden");
    if (x >= 22.7)
      return choose(right, "cross release on the dry receiver");
    return choose(right | run | (s.tick < jump_until_ && !grounded(s) ? jump : 0), "cross live kiln bridge");
  }

  ActionMask moving_deck(const ViewSnapshot& s, const Break& gap, const Source& source, const Pose& deck) {
    const double root = s.courier.position.x, y = s.courier.position.y;
    const double top = deck_top(source, deck);
    const double deck_width = source.bounds.max.x - source.bounds.min.x;
    const bool riding = grounded(s) && std::abs(y - top) < .08 &&
                        std::abs(root - deck.position.x) < deck_width / 2;
    const bool periodic = source.kind == "lift.loop" || source.kind == "lift.shuttle";
    const double dx = deck.position.x - root;
    if (riding) {
      if (periodic && gap.receiver - root > 1.0 && gap.receiver - deck.position.x <= 2.3) {
        dismounting_ = true;
        dismount_x_ = gap.receiver + 1.6;
        return launch(s, right, 100, "dismount the far shuttle dock");
      }
      if (periodic && gap.receiver - deck.position.x <= 1.0)
        return choose(right, "walk across the far shuttle dock");
      if (!periodic && source.kind.starts_with("lift.balance")) {
        for (const auto* other : movers_) {
          if (other->pivot.x <= source.pivot.x) continue;
          const auto* next = pose(s, other->id);
          if (next && top >= .9 && deck_top(*other, *next) - y <= 1.4) {
            dismounting_ = true;
            dismount_x_ = next->position.x;
            return launch(s, right | run, 100, "jump from near balance deck to far deck");
          }
          return choose(aim(s, deck.position.x), "load the near balance deck");
        }
        if (y > 2.55) {
          dismounting_ = true;
          dismount_x_ = gap.receiver + 1.6;
          return launch(s, right, 100, "dismount the far balance deck");
        }
      }
      if (!periodic && !source.kind.starts_with("lift.balance")) {
        for (const auto* floor : floor_) {
          if (std::abs(floor->bounds.min.x - gap.receiver) < .02 &&
              top <= top_at(*floor, gap.receiver) + .12)
            return choose(right, "step from the lowered deck");
        }
      }
      return choose(aim(s, deck.position.x), "ride the live deck");
    }

    if (!grounded(s)) {
      const double land_time = s.courier.velocity.y > 0 ?
          .45 + s.courier.velocity.y / 24 : std::max(.10, (y - top) / std::max(1., -s.courier.velocity.y));
      const double projected = dx + (deck.velocity.x - s.courier.velocity.x) * std::min(.55, land_time);
      const auto steer = projected > .13 ? right : projected < -.13 ? left : 0;
      return choose(steer | (s.tick < jump_until_ ? jump : 0), "steer toward the observed deck");
    }

    const double dock = gap.lip - (periodic && source.pivot.x < gap.lip ? 1.1 : .85);
    if (periodic && (std::abs(deck.position.x - source.pivot.x) > .30 ||
                     std::abs(deck.velocity.x) > 1.0))
      return choose(aim(s, dock), "wait at the near shuttle dock");
    if (root < dock - .2 || std::abs(s.courier.velocity.x) > 2.8)
      return choose(aim(s, dock), "brake at the deck boarding point");
    return launch(s, right, periodic ? 40 : 88, "board the visible deck");
  }

  ActionMask dry(const ViewSnapshot& s, double x) {
    const auto& p = s.courier.position;
    if ((s.cell == "2-2-A" || s.cell == "7-2-A") && x <= 8.55)
      return choose(s.courier.velocity.x < 3.65 ? right : 0, "walk into water with controlled speed");
    if (s.cell == "4-4-B" || s.cell == "7-4-B" || s.cell == "8-4-B") return gate(s, x);
    if (const auto it = spec_.cases.at("kilns").find(s.cell); it != spec_.cases.at("kilns").end())
      return kiln(s, x, *it);

    if (s.tick < recovery_until_) return choose(left, "back up on support for a fresh run-up");
    if (dismounting_ && !grounded(s))
      return choose(air_aim(s, dismount_x_) | (s.tick < jump_until_ ? jump : 0), "steer the deck dismount");
    if (grounded(s)) dismounting_ = false;
    const double half = s.form == Form::Base ? .325 : .41;
    const bool on_ground = grounded(s);
    for (const auto& gap : gaps_) {
      if (p.x < gap.lip - 4.0 || p.x > gap.receiver + .18) continue;
      if (!movers_.empty()) {
        const auto* source = movers_.front();
        if (movers_.size() == 2 && p.x > (source->pivot.x + movers_[1]->pivot.x) * .5)
          source = movers_[1];
        if (const auto* deck = pose(s, source->id)) {
          if (!on_ground && s.tick < jump_until_ &&
              std::abs(p.x - deck->position.x) > .5 && p.x > deck->position.x &&
              deck->position.x >= gap.receiver - 2.3)
            return choose(right | jump, "hold through far-deck dismount");
          return moving_deck(s, gap, *source, *deck);
        }
      }
      const double width = gap.receiver - gap.lip;
      double launch_x = gap.lip - (gap.rise >= 2.5 ? 1.2 : .31);
      int hold = gap.rise >= 1.4 || width >= 4 ? 110 : 28;
      double speed = 9.375;
      if (width < .1) launch_x = gap.lip - 1.55;
      if (s.cell == "2-1-C") {
        hold = 1;
        speed = s.form == Form::Base ? 4.0 : 4.25;
        launch_x = gap.lip - half - .17;
      }
      if (s.cell == "1-1-A") {
        hold = 4;
        speed = s.form == Form::Base ? 7.625 : 7.875;
        launch_x = gap.lip - half - .08;
      }
      if (s.cell == "1-1-B") hold = 10;
      if ((s.cell == "1-2-C" || s.cell == "4-2-C") && gap.rise < 0)
        return choose(right | run, "run off the lip under the overhead shelf");
      if (on_ground && p.x < launch_x) return choose(east_at(s, speed), "set gap approach speed");
      if (on_ground && p.x >= launch_x && p.x <= gap.lip + half - .045) {
        if (std::abs(s.courier.velocity.x) < 3.0 && width >= 2.9 && recovery_count_ < 2) {
          ++recovery_count_;
          recovery_until_ = s.tick + 51;
          return choose(left, "restore speed before the gap");
        }
        return launch(s, right | run, hold, "jump the surveyed floor break");
      }
      if (p.x > gap.lip - 2.0)
        return choose(right | run | (!on_ground && s.tick < jump_until_ ? jump : 0),
                      "continue across the floor break");
    }
    if (on_ground && still_ >= wall_limit && recovery_count_ < 2) {
      ++recovery_count_;
      return launch(s, right, 45, "try a fresh jump at a blocked approach");
    }
    if (on_ground && nearby_threat(s, retries_ ? .34 : .24, .1))
      return launch(s, right | run, 46, "jump an observed ground threat");
    return choose(right | run | (!on_ground && s.tick < jump_until_ ? jump : 0), "advance on the main route");
  }

public:
  explicit Driver(const CampaignSpec& spec) : spec_(spec) {}

  void entered(const ViewSnapshot& before, const ViewSnapshot& s) {
    first_tick_ = s.tick;
    jump_until_ = recovery_until_ = still_ = 0;
    recovery_count_ = 0;
    gate_step_ = 0;
    wet_exit_ = kiln_crossing_ = kiln_retreat_ = lower_stair_crossed_ = dismounting_ = false;
    last_x_ = s.courier.position.x;
    unlock_ = (before.cell == "4-4-B" || before.cell == "7-4-B" || before.cell == "8-4-B") &&
              before.stage == s.stage && before.screen == Screen::Play ? s.tick + 49 : 0;
    floor_.clear();
    movers_.clear();
    for (const auto& [id, shape] : spec_.shapes)
      if (shape.cell == s.cell && shape.kind == "surface" && shape.mask == "terrain")
        floor_.push_back(&shape);
    std::sort(floor_.begin(), floor_.end(), [](const auto* a, const auto* b) {
      return a->bounds.min.x < b->bounds.min.x;
    });
    gaps_ = breaks();
    for (const auto& [id, source] : spec_.encounters)
      if (source.cell == s.cell && source.kind.starts_with("lift")) movers_.push_back(&source);
    std::sort(movers_.begin(), movers_.end(), [](const auto* a, const auto* b) {
      return a->pivot.x < b->pivot.x;
    });
  }

  void retry() {
    ++retries_;
    approach_hold_ = std::min(retries_, 4) * 23;
  }

  bool ordered_return(const ViewSnapshot& before, const ViewSnapshot& s,
                      int previous_prefix, int prefix) {
    if (previous_prefix == prefix || before.cell != s.cell || s.screen != Screen::Play ||
        !(s.cell == "7-4-B" || s.cell == "8-4-B")) return false;
    gate_step_ = prefix;
    unlock_ = s.tick + 49;
    return true;
  }

  ActionMask input(const ViewSnapshot& s, ActionMask prior) {
    prior_ = prior;
    if (s.screen == Screen::Title) return choose(bit(Action::Accept), "accept Play");
    if (s.screen == Screen::Ending) return choose(bit(Action::Back), "return from Ending to Title");
    if (s.screen != Screen::Play || !s.presentation_phase.empty())
      return choose(0, "wait for native presentation");
    if (s.tick < unlock_) return choose(0, "wait for signed transfer lock");
    if (s.tick < approach_hold_ && s.motion != Motion::Wet)
      return choose(0, "vary threat timing after the native retry");

    still_ = std::abs(s.courier.position.x - last_x_) < .0007 ? still_ + 1 : 0;
    last_x_ = s.courier.position.x;
    const auto& cell = spec_.cells.at(s.cell);
    const double x = last_x_ - cell.origin_x;
    return s.motion == Motion::Wet ? wet(s, x) : dry(s, x);
  }

  const std::string& intent() const { return intent_; }
  std::uint64_t still() const { return still_; }

  bool scripted(const ViewSnapshot& s) const {
    if (s.screen != Screen::Play || !s.presentation_phase.empty() || s.tick < unlock_ ||
        s.tick < approach_hold_ || s.motion == Motion::Wet) return true;
    const double x = s.courier.position.x;
    const double local = x - spec_.cells.at(s.cell).origin_x;
    if (((s.cell == "2-2-A" || s.cell == "7-2-A") && local <= 8.55) ||
        s.cell == "4-4-B" || s.cell == "7-4-B" || s.cell == "8-4-B" ||
        s.cell == "2-1-C" || spec_.cases.at("kilns").contains(s.cell))
      return true;
    if (dismounting_) return true;
    if (movers_.empty() && s.cell != "1-2-C" && s.cell != "4-2-C") return false;
    return std::any_of(gaps_.begin(), gaps_.end(), [&](const Break& b) {
      return x >= b.lip - 4.0 && x <= b.receiver + .18;
    });
  }

  double landing_penalty(const AttemptState& a) const {
    const double x = a.position.x;
    if (a.grounded) {
      for (const auto& b : gaps_)
        if (b.receiver > b.lip + .2 && x > b.lip - .65 && x < b.receiver + .12)
          return .45;
      return 0;
    }
    // A descending branch needs a receiver. Estimate its reach only for
    // ranking, after the real collision sweep has advanced every tick.
    const double ahead = x + a.velocity.x * .17;
    for (const auto* floor : floor_) {
      const double sample = std::clamp(ahead, floor->bounds.min.x, floor->bounds.max.x);
      const double drop = a.position.y - top_at(*floor, sample);
      if (std::abs(ahead - sample) <= .45 && drop >= -.08 && drop <= 3.3)
        return .18;
    }
    return a.velocity.y < 0 ? 1.55 : .65;
  }
};

bool death_phase(const ViewSnapshot& s) { return s.presentation_phase.starts_with("death_"); }

struct InputMacro {
  ActionMask movement;
  int delay, hold;
};

constexpr std::array macros{
    InputMacro{right | run, 0, 0}, InputMacro{right, 0, 0},
    InputMacro{0, 0, 0}, InputMacro{left, 0, 0}, InputMacro{left | run, 0, 0},
    InputMacro{right | run, 0, 1}, InputMacro{right | run, 0, 10},
    InputMacro{right | run, 0, 22}, InputMacro{right | run, 0, 36},
    InputMacro{right, 0, 10}, InputMacro{right, 0, 36},
    InputMacro{right | run, 10, 36}, InputMacro{right | run, 22, 36},
    InputMacro{0, 0, 36}, InputMacro{left, 0, 36}};

using Inputs = std::array<ActionMask, macro_ticks * beam_depth>;

struct Candidate {
  std::unique_ptr<Session> session;
  Inputs inputs{};
  int length{};
  ActionMask held{};
  double score{}, damage{};
  bool progressed{};
};

class Pilot {
  const CampaignSpec& spec_;
  Driver& driver_;
  Inputs plan_{};
  int cursor_{}, committed_{};
  int without_progress_{}, backoff_ticks_{};
  double high_water_{};
  bool measuring_{};
  std::string intent_;
  std::uint64_t searches_{}, speculative_steps_{};

  static auto bucket(const Candidate& candidate) {
    const auto& a = candidate.session->attempt_state();
    return std::tuple{std::lround(a.position.x * 2), std::lround(a.position.y * 2),
                      std::lround(a.velocity.x / 2), std::lround(a.velocity.y / 3),
                      a.motion, a.form, (candidate.held & jump) != 0};
  }

  double threat_penalty(const AttemptState& a) const {
    double penalty = 0;
    for (const auto& [id, p] : a.poses) {
      if (!p.visible || p.cell != a.cell || p.phase == "inert" || p.phase == "hidden" ||
          p.phase == "retracted") continue;
      const auto source = spec_.encounters.find(id);
      if (p.phase != "hostile" &&
          (source == spec_.encounters.end() || source->second.kind.starts_with("lift") ||
           source->second.kind == "spring" || source->second.kind == "vine" ||
           source->second.kind == "jar" || source->second.kind == "hatch")) continue;
      const double dx = p.position.x - a.position.x;
      const double dy = p.position.y - a.position.y;
      if (dx < -.8 || dx > 2.25 || dy < -.75 || dy > (a.form == Form::Base ? 1.25 : 1.75))
        continue;
      penalty = std::max(penalty, (2.25 - std::abs(dx)) * .55);
    }
    return penalty;
  }

  bool advance(Candidate& node, ActionMask held, const AttemptState& root,
               const std::string& next_cell) {
    const auto form = node.session->attempt_state().form;
    node.session->step(player_input(held, node.held));
    ++speculative_steps_;
    node.inputs[node.length++] = held;
    node.held = held;
    const auto& a = node.session->attempt_state();
    const auto status = node.session->attempt_status();
    if (status == Session::AttemptStatus::Failed) return false;
    if (a.form < form) node.damage += 7.;
    if (status == Session::AttemptStatus::Cleared) {
      node.progressed = root.cell.ends_with("-C");
      return node.progressed;
    }
    if (a.cell != root.cell) {
      node.progressed = a.cell == next_cell;
      return node.progressed;
    }
    return true;
  }

  double rank(const Candidate& candidate, const AttemptState& root) const {
    if (candidate.progressed) return 1000. - .1 * candidate.length - candidate.damage;
    const auto& a = candidate.session->attempt_state();
    const double progress = a.position.x - root.position.x;
    const double distance = backoff_ticks_ ? -std::abs(progress + 1.8) : progress;
    return distance + std::clamp(a.velocity.x, -5., 9.375) * .12 - candidate.damage -
           driver_.landing_penalty(a) - threat_penalty(a) -
           (std::abs(progress) < .3 && std::abs(a.velocity.x) < .4 ? .7 : 0.);
  }

  bool plan(const Session& live, ActionMask held, ActionMask baseline) {
    const auto& root = live.attempt_state();
    std::string next_cell = root.stage + (root.cell.ends_with("-A") ? "-B" : "-C");
    if (root.cell.ends_with("-C")) next_cell.clear();
    Candidate start{live.fork_for_prediction()};
    start.held = held;
    if (baseline == (right | run) && root.grounded && driver_.still() < 20 && !backoff_ticks_ &&
        !(held & jump) && threat_penalty(root) == 0) {
      Candidate straight{start.session->fork_for_prediction()};
      straight.held = held;
      const double min_progress = std::max(.3, root.velocity.x * .28);
      bool safe = true;
      for (int i = 0; i < macro_ticks && safe && !straight.progressed; ++i) {
        safe = advance(straight, right | run, root, next_cell);
        const auto& a = straight.session->attempt_state();
        safe = safe && (straight.progressed || (a.grounded && threat_penalty(a) == 0));
      }
      if (safe && straight.damage == 0 && (straight.progressed ||
          (straight.session->attempt_state().position.x - root.position.x >= min_progress &&
           driver_.landing_penalty(straight.session->attempt_state()) == 0))) {
        plan_ = straight.inputs;
        committed_ = std::min(commit_ticks, straight.length);
        intent_ = "validated straight approach";
        return true;
      }
    }

    ++searches_;
    std::vector<Candidate> beam;
    beam.push_back(std::move(start));
    Inputs best{};
    int best_length = 0;
    int survival_ticks = 0;
    Inputs survival{};
    for (int depth = 0; depth < beam_depth; ++depth) {
      std::vector<Candidate> children;
      for (const auto& parent : beam) {
        const auto& state = parent.session->attempt_state();
        for (const auto& macro : macros) {
          if (macro.hold && !state.grounded && !(parent.held & jump) &&
              macro.delay == 0 && macro.hold != macro_ticks) continue;
          Candidate child{parent.session->fork_for_prediction(), parent.inputs,
                          parent.length, parent.held, 0., parent.damage};
          int delay = macro.delay;
          // A full hold can continue an airborne jump. A grounded branch
          // needs one released tick before it can initiate a new jump.
          if (macro.hold && !delay && state.grounded && (parent.held & jump)) delay = 1;
          bool safe = true;
          for (int t = 0; t < macro_ticks && safe && !child.progressed; ++t) {
            const bool pressing = t >= delay && t < delay + macro.hold;
            safe = advance(child, macro.movement | (pressing ? jump : 0), root, next_cell);
          }
          if (!safe) {
            if (!depth && child.length - 1 > survival_ticks) {
              survival_ticks = child.length - 1;
              survival = child.inputs;
            }
            continue;
          }
          child.score = rank(child, root);
          children.push_back(std::move(child));
        }
      }
      if (children.empty()) break;
      std::stable_sort(children.begin(), children.end(), [](const Candidate& a, const Candidate& b) {
        return a.score > b.score;
      });
      best = children.front().inputs;
      best_length = children.front().length;
      if (children.front().progressed) break;
      beam.clear();
      std::set<decltype(bucket(children.front()))> occupied;
      for (auto& child : children) {
        if (!occupied.insert(bucket(child)).second) continue;
        beam.push_back(std::move(child));
        if (beam.size() == beam_width) break;
      }
    }
    if (!best_length) {
      if (!survival_ticks) return false;
      plan_ = survival;
      committed_ = std::max(1, std::min(6, survival_ticks / 2));
      intent_ = "brief escape before a predicted dead end";
      return true;
    }
    plan_ = best;
    committed_ = std::min(commit_ticks, best_length);
    intent_ = "predictive dry traversal";
    return true;
  }

public:
  Pilot(const CampaignSpec& spec, Driver& driver) : spec_(spec), driver_(driver) {}

  ActionMask input(const Session& live, const ViewSnapshot& s, ActionMask held) {
    const auto baseline = driver_.input(s, held);
    if (driver_.scripted(s) || live.attempt_state().lock_ticks > 0) {
      entered();
      const bool locked = live.attempt_state().lock_ticks > 0 && s.screen == Screen::Play &&
                          s.presentation_phase.empty();
      intent_ = locked ? "release controls during transfer lock" : driver_.intent();
      return locked ? 0 : baseline;
    }
    const double x = s.courier.position.x;
    if (!measuring_ || x > high_water_ + .3) {
      high_water_ = x;
      without_progress_ = 0;
      measuring_ = true;
    } else {
      ++without_progress_;
    }
    // Try a bounded change of run-up after stagnation, including tiny
    // oscillations that the stationary-frame counter would miss.
    if (backoff_ticks_ > 0) --backoff_ticks_;
    if (without_progress_ >= 144 && !backoff_ticks_ && grounded(s)) {
      without_progress_ = 0;
      backoff_ticks_ = 36;
      cursor_ = committed_ = 0;
    }
    if (cursor_ == committed_) {
      cursor_ = committed_ = 0;
      if (!plan(live, held, baseline)) {
        intent_ = "no surviving rollout, release and replan";
        return 0;
      }
    }
    return plan_[cursor_++];
  }

  void entered() {
    cursor_ = committed_ = without_progress_ = backoff_ticks_ = 0;
    measuring_ = false;
  }
  const std::string& intent() const { return intent_; }
  std::uint64_t searches() const { return searches_; }
  std::uint64_t speculative_steps() const { return speculative_steps_; }
};

constexpr std::uint64_t opening_frame_limit = 3000;
constexpr std::uint64_t opening_step_budget = 600000;
constexpr std::uint64_t replay_handoff = 1588;

// Verified held-input changes from host-check/clear1.jsonl. The opening is
// selected at Title so the trace retains its original clocks and input edges.
constexpr std::array<std::pair<std::uint64_t, ActionMask>, 13> opening_replay{{
    {1, bit(Action::Accept)}, {2, 0}, {245, right | run}, {416, right | run | jump},
    {530, right | run}, {834, right | run | jump}, {849, right | run},
    {961, right | run | jump}, {1050, right | run}, {1255, right | run | jump},
    {1277, right | run}, {1380, right | run | jump}, {1490, right | run}
}};

bool opening_sync(std::uint64_t frame, const ViewSnapshot& s) {
  if (s.counters.lives != 3 || death_phase(s)) return false;
  switch (frame) {
  case 1: return s.screen == Screen::Loading && s.cell == "1-1-A" && s.visit == 1;
  case 241: return s.screen == Screen::Play && s.cell == "1-1-A" && s.tick == 0;
  case 692: return s.screen == Screen::Play && s.cell == "1-1-B" && s.tick == 451;
  case 1143: return s.screen == Screen::Play && s.cell == "1-1-C" && s.tick == 902;
  case 1516: return s.cell == "1-1-C" && s.tick == 1275 && s.presentation_phase == "clear";
  case replay_handoff:
    return s.screen == Screen::Loading && s.cell == "1-2-A" && s.visit == 2 && s.tick == 0;
  default: return true;
  }
}

bool check_predictive_opening(const CampaignSpec& spec, const Session& live, Json& evidence) {
  auto scratch = live.fork_for_prediction();
  Driver driver(spec);
  Pilot pilot(spec, driver);
  auto view = scratch->snapshot();
  ActionMask held = 0;
  std::set<std::string> cells;
  std::uint64_t frame = 0;
  bool success = false;
  for (; frame < opening_frame_limit && pilot.speculative_steps() < opening_step_budget;) {
    auto before = std::move(view);
    const auto next = pilot.input(*scratch, before, held);
    scratch->step(player_input(next, held));
    held = next;
    ++frame;
    view = scratch->snapshot();
    if (death_phase(view) || view.screen == Screen::GameOver || view.shortcut_used ||
        view.continued || view.harder) break;
    if (view.screen == Screen::Play) cells.insert(view.cell);
    if (view.cell != before.cell || (view.screen == Screen::Play && before.screen == Screen::Loading)) {
      driver.entered(before, view);
      pilot.entered();
    }
    if (view.stage == "1-2") {
      success = view.screen == Screen::Loading && view.cell == "1-2-A" && view.visit == 2 &&
                before.presentation_phase == "clear" && cells.count("1-1-A") &&
                cells.count("1-1-B") && cells.count("1-1-C");
      break;
    }
    if (driver.still() >= wall_limit * 4) break;
  }
  evidence = {{"predictive_opening_reached_handoff", success}, {"frames", frame},
              {"searches", pilot.searches()}, {"speculative_steps", pilot.speculative_steps()},
              {"last_observation", observation(view, frame)}};
  return success;
}

void milestone(Json& report, const char* event, const ViewSnapshot& s, std::uint64_t frame) {
  auto row = observation(s, frame);
  row["event"] = event;
  report["milestones"].push_back(std::move(row));
}

} // namespace

int autoplay() {
  const auto root = std::filesystem::path(ORE_ROOF_MARKET_ARTIFACTS);
  const auto folder = root / "autoplay";
  const auto data = root / "campaign" / "campaign.json";
  const auto replay_path = folder / "input.jsonl";
  const auto report_path = folder / "report.json";
  const auto receipts_path = folder / "session.jsonl";
  Json report{{"format", 1}, {"complete", false}, {"tick_rate_hz", ticks_per_second},
              {"campaign", data.generic_string()}, {"input_trace", replay_path.generic_string()},
              {"session_receipts", receipts_path.generic_string()},
              {"frame_limit", frame_limit}, {"cell_frame_limit", cell_limit},
              {"screen_frame_limit", screen_limit}, {"frames", 0},
              {"deaths", 0}, {"retries", 0}, {"input_changes", 0},
              {"search_limits", {{"width", beam_width}, {"depth", beam_depth},
                                 {"macro_ticks", macro_ticks}, {"commit_ticks", commit_ticks},
                                 {"opening_frames", opening_frame_limit},
                                 {"opening_step_budget", opening_step_budget}}},
              {"milestones", Json::array()}, {"stages", Json::array()},
              {"first_unresolved_failure", nullptr}};
  ViewSnapshot s;
  std::uint64_t frame = 0;
  ActionMask held = 0;
  std::string intent = "initialize autoplay";
  try {
    std::filesystem::create_directories(folder);
    std::ofstream replay(replay_path, std::ios::trunc);
    if (!replay) throw std::runtime_error("cannot create autoplay input trace");
    {
      std::ofstream receipts(receipts_path, std::ios::trunc);
      if (!receipts) throw std::runtime_error("cannot create autoplay session receipts");
    }
    const auto spec = load_campaign(data);
    Session session(spec);
    session.configure_verification(false, {}, receipts_path.string());
    Driver driver(spec);
    Pilot pilot(spec, driver);
    s = session.snapshot();
    if (s.screen != Screen::Title || s.focus != UiAction::Play)
      throw std::runtime_error("expected normal title with Play selected");
    milestone(report, "start", s, frame);
    report["opening_preflight"] = Json::object();
    const bool use_replay = !check_predictive_opening(spec, session, report["opening_preflight"]);
    report["verified_opening_replay_used"] = use_replay;
    std::size_t replay_change = 0;
    std::size_t stage_count = 0;
    std::set<std::string> stage_cells;
    std::uint64_t cell_entry = 0, screen_entry = 0;
    bool ended = false, clear_seen = false, pending_retry = false, bridge_seen = false;
    while (frame < frame_limit) {
      const auto before = s;
      const auto input_frame = frame + 1;
      const int previous_prefix = session.attempt_state().prefix;
      ActionMask next;
      if (use_replay && input_frame <= replay_handoff) {
        next = held;
        if (replay_change < opening_replay.size() && opening_replay[replay_change].first == input_frame)
          next = opening_replay[replay_change++].second;
        intent = "verified fresh-start opening replay";
      } else {
        next = pilot.input(session, before, held);
        intent = pilot.intent();
      }
      if (frame == 0 || next != held) {
        replay << Json{{"frame", input_frame}, {"held", next}}.dump() << '\n';
        if (!replay) throw std::runtime_error("failed writing autoplay input trace");
        report["input_changes"] = report["input_changes"].get<int>() + 1;
      }
      session.step(player_input(next, held));
      held = next;
      frame = input_frame;
      s = session.snapshot();
      if (use_replay && frame <= replay_handoff && !opening_sync(frame, s))
        throw std::runtime_error("verified opening playback diverged from the fresh-start trace");
      report["searches"] = pilot.searches();
      report["speculative_steps"] = pilot.speculative_steps();

      if (s.continued || s.shortcut_used || s.harder)
        throw std::runtime_error("session left the ordinary ordered campaign");
      const bool stage_changed = s.stage != before.stage;
      if (stage_changed) {
        if (stage_count >= spec.stages.size() || s.stage != spec.stages[stage_count].id ||
            s.visit != stage_count + 1 || s.cell != spec.stages[stage_count].entry_cell ||
            s.screen != Screen::Loading || (stage_count && !clear_seen))
          throw std::runtime_error("unexpected stage admission, visit, entry cell or missing clear");
        ++stage_count;
        stage_cells.clear();
        clear_seen = false;
        bridge_seen = false;
        report["stages"].push_back({{"stage", s.stage}, {"admitted_frame", frame},
                                    {"visit", s.visit}, {"cells", Json::array()}});
        milestone(report, "stage_admitted", s, frame);
      }
      if (s.screen != before.screen) {
        screen_entry = frame;
        auto transition = observation(s, frame);
        transition["event"] = "screen_transition";
        transition["from_screen"] = screen_name(before.screen);
        report["milestones"].push_back(std::move(transition));
      }
      if (death_phase(s) && !death_phase(before)) {
        milestone(report, "death", s, frame);
        report["deaths"] = report["deaths"].get<int>() + 1;
        pending_retry = true;
      }
      if (pending_retry && s.screen == Screen::Loading && before.screen == Screen::Play) {
        milestone(report, "retry_loading", s, frame);
        report["retries"] = report["retries"].get<int>() + 1;
        driver.retry();
        pending_retry = false;
      }
      if (s.cell != before.cell || (s.screen == Screen::Play && before.screen == Screen::Loading)) {
        cell_entry = frame;
        driver.entered(before, s);
        pilot.entered();
        auto entry = observation(s, frame);
        entry["event"] = "cell_entered";
        entry["from_cell"] = before.cell;
        report["milestones"].push_back(std::move(entry));
      }
      if (s.screen == Screen::Play && stage_cells.insert(s.cell).second)
        report["stages"].back()["cells"].push_back(s.cell);
      if (driver.ordered_return(before, s, previous_prefix, session.attempt_state().prefix)) {
        pilot.entered();
        auto entry = observation(s, frame);
        entry["event"] = "ordered_local_return";
        entry["from_position"] = point(before.courier.position);
        report["milestones"].push_back(std::move(entry));
      }
      if (!bridge_seen && std::any_of(s.poses.begin(), s.poses.end(), [&](const Pose& p) {
            return p.id == s.cell + "-BRIDGE" && p.phase == "released";
          })) {
        bridge_seen = true;
        milestone(report, "bridge_released", s, frame);
      }

      if (!s.presentation_phase.empty() && !death_phase(s) && !clear_seen) {
        for (const auto& suffix : {"-A", "-B", "-C"}) {
          if (!stage_cells.count(s.stage + suffix)) throw std::runtime_error("clear omitted a main-route cell");
        }
        if (s.stage == "8-4" && !stage_cells.count("8-4-D"))
          throw std::runtime_error("final clear omitted the wet duct");
        if (s.stage.ends_with("-4") && !bridge_seen)
          throw std::runtime_error("kiln clear lacked the observed bridge release");
        clear_seen = true;
        report["stages"].back()["clear_frame"] = frame;
        milestone(report, "clear_presentation", s, frame);
      }

      if (s.screen == Screen::GameOver)
        throw std::runtime_error("all session lives exhausted before ordered campaign completion");
      if (s.screen == Screen::Ending && !ended) {
        if (stage_count != spec.stages.size() || !clear_seen ||
            (spec.enabled("repeat") && !s.replay_available))
          throw std::runtime_error("ending lacks evidence of the ordinary ordered finish");
        ended = true;
        report["ending_frame"] = frame;
        milestone(report, "ending_observed", s, frame);
      }
      if (s.screen == Screen::Title) {
        if (!ended || before.screen != Screen::Ending)
          throw std::runtime_error("returned to Title before observing the ordered ending");
        report["returned_to_title_frame"] = frame;
        milestone(report, "title_restored", s, frame);
        break;
      }
      if (s.screen != Screen::Play && frame - screen_entry >= screen_limit)
        throw std::runtime_error("native screen transition exceeded its frame budget");
      if (s.screen == Screen::Play && frame - cell_entry >= cell_limit)
        throw std::runtime_error("cell progression exceeded its frame budget");
      if (driver.still() >= wall_limit * 4 && intent != "wait for kiln attack clearance" &&
          intent != "wait at the near shuttle dock")
        throw std::runtime_error("no horizontal progress after the bounded recovery window");
    }
    if (!report.contains("returned_to_title_frame"))
      throw std::runtime_error("global frame budget exhausted before returning to Title");
    replay.close();
    if (!replay) throw std::runtime_error("failed closing autoplay input trace");
    report["complete"] = true;
  } catch (const std::exception& error) {
    auto failure = observation(s, frame);
    failure["reason"] = error.what();
    failure["decision"] = intent;
    failure["held"] = held;
    failure["visible_poses"] = Json::array();
    for (const auto& p : s.poses) {
      if (p.visible && p.cell == s.cell)
        failure["visible_poses"].push_back({{"id", p.id}, {"phase", p.phase},
                                            {"position", point(p.position)}, {"velocity", point(p.velocity)}});
    }
    report["first_unresolved_failure"] = std::move(failure);
    std::cerr << "Roof Market autoplay frame " << frame << ' ' << s.cell << " x="
              << s.courier.position.x << " y=" << s.courier.position.y << ": " << error.what() << '\n';
  }
  report["frames"] = frame;
  report["final"] = observation(s, frame);
  std::ofstream output(report_path, std::ios::trunc);
  output << report.dump(2) << '\n';
  output.close();
  if (!output) {
    std::cerr << "Cannot write Roof Market autoplay report " << report_path << '\n';
    return 1;
  }
  std::cout << "Roof Market autoplay report " << report_path << '\n';
  return report.at("complete").get<bool>() ? 0 : 1;
}

} // namespace roof_market
