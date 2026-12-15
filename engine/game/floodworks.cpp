#include "floodworks.h"

#include <algorithm>
#include <cmath>
#include <deque>
#include <stdexcept>

namespace Floodworks {
namespace {
constexpr float dt = 1.f / 60;
constexpr float speed = 6.3f;
constexpr float gravity = 23.f;
constexpr float jump_speed = 9.65f;
constexpr float body_radius = .26f;

float height_at(const Deck& deck, float x) {
  return glm::mix(deck.start.y, deck.end.y, (x - deck.start.x) / (deck.end.x - deck.start.x));
}

float floor_below(const Room& room, float x, float ceiling, int phase = 0, int* deck_index = nullptr) {
  float best = -100;
  if (deck_index) *deck_index = -1;
  for (int i = 0; i < int(room.decks.size()); ++i) {
    const Deck& deck = room.decks[i];
    const float displacement = travel(deck,phase);
    const float local_x = x - deck.motion.x * displacement;
    if (local_x < deck.start.x || local_x > deck.end.x) continue;
    const float level = height_at(deck, local_x) + deck.motion.y * displacement;
    if (level <= ceiling && level > best) {
      best = level;
      if (deck_index) *deck_index = i;
    }
  }
  return best;
}

float approach(float from, float to, float step) {
  return from + std::clamp(to - from, -step, step);
}

Action action(const std::string& name) {
  if (name == "use") return Action::Use;
  if (name == "crank") return Action::Crank;
  if (name == "line") return Action::Socket;
  if (name == "clamp") return Action::Clamp;
  if (name == "sail") return Action::Sail;
  if (name == "boots") return Action::Boots;
  if (name == "fork") return Action::Fork;
  if (name == "breaker") return Action::Breaker;
  if (name == "read") return Action::Read;
  if (name == "take") return Action::Take;
  if (name == "place") return Action::Place;
  if (name == "tune") return Action::Tune;
  if (name == "ride") return Action::Ride;
  if (name == "plate") return Action::PressurePlate;
  throw std::invalid_argument("Unknown floodworks fixture action");
}

Threat threat(const std::string& name) {
  if (name == "crawler") return Threat::Crawler;
  if (name == "fan") return Threat::Fan;
  if (name == "warden") return Threat::Warden;
  if (name == "beetle") return Threat::Beetle;
  if (name == "jack") return Threat::Jack;
  if (name == "drum") return Threat::Drum;
  if (name == "meter") return Threat::Meter;
  if (name == "latch") return Threat::Latch;
  return Threat::None;
}

int period(Threat threat) {
  switch (threat) {
    case Threat::Fan: return 128;
    case Threat::Warden: return 157;
    case Threat::Beetle: return 140;
    case Threat::Jack: return 174;
    case Threat::Drum: return 188;
    case Threat::Meter: return 190;
    case Threat::Latch: return 210;
    default: return 146;
  }
}

bool boss(Threat threat) { return threat >= Threat::Drum; }

glm::vec2 location(const Json& point) { return {point.at(0).get<float>(), point.at(1).get<float>()}; }

void message(State& s, const std::string& text) {
  s.note = text;
  s.note_frames = 155;
}

void achieve(State& s, const std::string& flag, const char* title) {
  if (s.on("achievements") && s.earned.insert(flag).second) {
    s.achievement = title;
    s.achievement_frames = 155;
  }
}

void award_achievements(State& s) {
  if (s.has("feed")) achieve(s,"dispatch","First Dispatch");
  if (s.has("line_used") && s.has("clamp_used") && s.has("sail_used")) achieve(s,"crossing","Crossing Ledger");
  if (s.has("carriage_05_ready") && s.has("carriage_09_ready") && s.has("carriage_12_ready") && s.has("carriage_ridden"))
    achieve(s,"local_service","Local Service");
  if (s.has("low_ready") && !s.basin_hits) achieve(s,"dry_feet","Dry Feet");
  if (s.has("release_3") && !s.release_failures) achieve(s,"clean_release","Clean Release");
}

void trigger(State& s, const std::string& cue) {
  if (s.on("speech") && s.speech.contains(cue) && s.flags.insert("voice_" + cue).second)
    s.cue_queue.push_back(cue);
}

bool grant(State& s, const Room& r) {
  bool ready = true;
  for (const Grant& g : r.grants) {
    if (s.has(g.flag) || std::any_of(g.unless.begin(), g.unless.end(), [&](const auto& id){ return s.has(id); })) continue;
    if (!s.needs(g.needs)) {
      ready = false;
      continue;
    }
    if (g.flag == "selected" && s.route.empty()) { ready = false; continue; }
    if (g.flag == "route_locked" && s.route.empty()) { ready = false; continue; }
    if (g.flag == "diagnostics" && !s.needs({"east_tested", "west_tested"})) { ready = false; continue; }
    s.flags.insert(g.flag);
    for (const auto& id : g.removes) s.flags.erase(id);
    if (g.flag == "feed") {
      std::erase(s.cue_queue,"dispatch_idle");
      trigger(s,"dispatch_ack");
    }
    if (g.flag == "survey") {
      std::erase(s.cue_queue,"survey_idle");
      trigger(s,"survey_ack");
    }
    if (g.flag == "sail") std::erase(s.cue_queue,"hollis_idle");
    if (g.flag == "low_ready") trigger(s,"basin");
    if (g.flag == "selected") {
      std::erase(s.cue_queue,"choice_idle");
      trigger(s,"choice_" + s.route);
    }
  }
  award_achievements(s);
  return ready;
}

void hurt(State& s) {
  if (s.stun) return;
  s.stun = 44;
  s.v = {-s.facing * 3.6f, 3.4f};
  if (s.current().district == 12) ++s.basin_hits;
  if (--s.health == 0) {
    s.recover();
    s.page = Page::Defeat;
    s.selection = 0;
  }
}

void complete(State& s) {
  Room const& r = s.current();
  if (!grant(s,r)) return;
  if (s.cleared.insert(r.id).second) {
    message(s, r.optional ? "Service recorded" : "Route open");
    if (r.id == "17C06" && s.has("report_done") && !s.route.empty()) {
      s.flags.insert("ending_" + s.route);
      s.page = Page::Credits;
      s.act_frames = 0;
    }
  }
}
}

float travel(const Deck& deck,int step) {
  if (!deck.interval) return 0;
  const float cycle = float(step % deck.interval) / deck.interval;
  return .5f - .5f * std::cos(cycle * 6.2831853f);
}

glm::vec2 hazard_shift(const Hazard& hazard,int frame) {
  const float blend = (1.f - std::cos(6.2831853f * float(frame % hazard.repeat) / hazard.repeat))*.5f;
  return hazard.shift * blend;
}

bool State::on(const char* feature) const { return features.value(feature, false); }
bool State::has(const std::string& key) const { return flags.count(key) != 0; }
bool State::needs(const std::vector<std::string>& need) const {
  return std::all_of(need.begin(),need.end(),[&](const std::string& f){ return has(f); });
}

std::shared_ptr<State> make(const Json& record) {
  const auto config = record.find("floodworks");
  if (config == record.end() || !config->is_object()) return {};
  auto result = std::make_shared<State>();
  try {
    result->title = record.at("title").get<std::string>();
    result->features = config->at("features");
    result->speech = config->value("speech", Json::object());
    result->memory_profile = config->value("memory_profile",false);
    const auto& data = config->at("rooms");
    if (!data.is_array() || data.empty()) return {};
    auto authored_room = [&](const Json& value) {
      Room r;
      r.id = value.at("id");
      r.name = value.at("name");
      r.district = value.at("district");
      r.brief = value.at("brief");
      r.width = value.at("width");
      r.height = value.at("height");
      r.optional = value.at("optional");
      r.plate = value.at("plate");
      if (value.contains("vendor")) r.vendor=location(value.at("vendor").at("at"));
      r.threat = threat(value.at("threat"));
      r.threat_x = value.at("threat_x");
      r.clamp_x = value.at("clamp_x");
      r.socket_x = location(value.at("socket")).x;
      r.socket_y = location(value.at("socket")).y;
      r.wind_left = location(value.at("wind")).x;
      r.wind_right = location(value.at("wind")).y;
      r.water_left = location(value.at("water")).x;
      r.water_right = location(value.at("water")).y;
      for (const auto& d : value.at("decks")) {
        Deck deck{{d.at(0),d.at(1)},{d.at(2),d.at(3)},d.at(4)};
        if (d.size() == 8) {
          deck.motion = {d.at(5),d.at(6)};
          deck.interval = d.at(7);
        }
        if (deck.start.x >= deck.end.x || deck.depth <= 0) throw std::invalid_argument("Invalid floodworks deck");
        r.decks.push_back(deck);
      }
      if (r.decks.empty()) throw std::invalid_argument("No floodworks decks");
      for (const auto& d : value.at("fixtures")) {
        Fixture fixture{location(d.at("at")),action(d.at("action")),d.at("label"),d.at("timed"),
                       d.value("part",""),d.value("target",0)};
        for (const auto& survey : d.value("surveys",Json::array())) fixture.surveys.push_back(location(survey));
        for (const auto& control : d.value("alternative",Json::array())) fixture.alternative.push_back(location(control));
        if (fixture.surveys.size()>31) throw std::invalid_argument("Too many floodworks survey points");
        r.fixtures.push_back(std::move(fixture));
      }
      for (const auto& d : value.at("grants"))
        r.grants.push_back({d.at("flag"), d.value("needs", std::vector<std::string>{}),
                            d.value("unless",std::vector<std::string>{}),d.value("removes",std::vector<std::string>{})});
      for (const auto& d : value.value("hazards",Json::array())) {
        const int repeat = d.at("repeat"), tell = d.at("tell"), active = d.at("active");
        if (repeat <= 0 || tell < 0 || active <= tell || active > repeat) throw std::invalid_argument("Invalid timed lane");
        r.hazards.push_back({location(d.at("low")),location(d.at("high")),location(d.at("shift")),repeat,tell,active});
      }
      return r;
    };
    for (const auto& value : data) {
      Room r = authored_room(value);
      if (!result->index.emplace(r.id, int(result->rooms.size())).second) return {};
      result->rooms.push_back(std::move(r));
    }
    for (size_t i = 0; i < data.size(); ++i)
      for (const auto& d : data[i].at("doors"))
        result->rooms[i].doors.push_back({result->index.at(d.at("target").get<std::string>()),
                                        d.at("forward"),d.at("spur"),d.at("needs")});
    const Json alternate = config->value("west",Json::object());
    for (const auto& [id,value] : alternate.items()) {
      const int index = result->index.at(id);
      Room room = authored_room(value);
      room.doors = result->rooms[index].doors;
      result->west.emplace(index,std::move(room));
    }
  } catch (const std::exception&) {
    return {};
  }
  return result;
}

void State::enter(int destination, bool from_right, bool revive) {
  if (elapsed_frames || seen.size())
    witness("depart",{{"distance",distance},{"complete",cleared.count(current().id)!=0},{"resolved",objective},
                     {"available",current().fixtures.size()},{"enemy_remaining",enemy_health}});
  room = destination;
  const Room& r = current();
  seen.insert(r.id);
  const float x = from_right ? r.width - 1.1f : 1.0f;
  p = {x, floor_below(r,x,5)};
  enemy = {r.threat_x, floor_below(r,r.threat_x,5)};
  enemy_health = on("enemies") && (!boss(r.threat) || on("bosses")) && r.threat != Threat::None && !cleared.count(r.id)
      ? (boss(r.threat) ? 4 + (r.id.back() % 2) : 2) : 0;
  objective = cleared.count(r.id) ? int(r.fixtures.size()) : 0;
  page = Page::Play;
  phase = idle_frames = attack = pull = freeze = buffer = enemy_hit = 0;
  enemy_clock = enemy_cycle = enemy_lane = 0;
  baited = false;
  lure_x = r.threat_x - 2.15f;
  standing_deck = -1;
  distance = 0;
  dial = circuit = 0;
  carried.clear();
  objective_ready = false;
  sail_started = false;
  observations = 0;
  coyote = 6;
  polarity = line_spent = clamped = sail = boots = struck = false;
  floor = true;
  v = {};
  witness("enter",{{"from_right",from_right},{"checkpoint",r.plate},{"enemy_integrity",enemy_health}});
  if (revive || (r.plate && on("checkpoints"))) {
    checkpoint = r.id;
    health = 5;
  }
  if (r.id == "06A01") trigger(*this,"survey");
  if (r.id == "08C01") trigger(*this,"hollis");
  if (r.id == "14A01") trigger(*this,"choice");
}

void State::recover() {
  witness("recover",{{"target",checkpoint},{"position",{p.x,p.y}}});
  if (current().district == 16) ++release_failures;
  auto recovery = index.find(checkpoint);
  enter(recovery != index.end() && on("checkpoints") ? recovery->second : room, false, true);
  message(*this,"Recovered at the inspection plate");
}

bool State::change_room(const Door& door) {
  if (!needs(door.needs)) return false;
  if (door.forward && (!cleared.count(current().id) || current().optional)) return false;
  const auto& next = rooms[door.target];
  witness("passage",{{"to",next.id},{"side_exit",door.spur}});
  const bool walk_back = !door.forward && !door.spur && !current().optional &&
                         next.district == current().district && next.id < current().id;
  enter(door.target,walk_back);
  return true;
}

void State::step(Input input) {
  ++clock;
  if (note_frames) --note_frames;
  if (achievement_frames) --achievement_frames;
  if (page == Page::Opening) {
    if (++act_frames >= 270 || input.use && !prev.use) enter(room);
    prev = input;
    return;
  }
  if (page == Page::Credits) {
    ++act_frames;
    prev = input;
    return;
  }
  if (page != Page::Play) { prev = input; return; }
  ++elapsed_frames;
  const Room& r = current();
  if (++idle_frames >= 1500) {
    if (has("voice_dispatch") && !has("feed")) trigger(*this,"dispatch_idle");
    if (r.district==6 && has("voice_survey") && !has("survey")) trigger(*this,"survey_idle");
    if (r.id=="08C01" && !has("sail")) trigger(*this,"hollis_idle");
    if (r.district==14 && has("voice_choice") && !has("selected")) trigger(*this,"choice_idle");
  }
  if (!on("movement")) return;
  if (freeze) { --freeze; return; }
  ++phase;
  if (standing_deck >= 0) {
    const Deck& riding = r.decks[standing_deck];
    p += riding.motion * (travel(riding,phase) - travel(riding,phase-1));
  }
  const bool pressed = input.jump && !prev.jump;
  const bool hit = input.crank && !prev.crank;
  const bool interact = input.use && !prev.use;
  const bool tool = input.tool && !prev.tool;
  if (pressed) buffer = 7;
  else if (buffer) --buffer;
  if (floor) coyote = 6;
  else if (coyote) --coyote;
  if (stun) --stun;
  if (enemy_hit) --enemy_hit;
  if (attack) --attack;
  if (hit && on("melee") && !attack) { attack = 18; struck = false; }
  if (input.axis) facing = input.axis;
  if (enemy_health && (enemy_clock || std::abs(r.threat_x-p.x) < 4.4f)) ++enemy_clock;
  const int cycle = enemy_cycle = enemy_clock % period(r.threat);
  const bool enemy_active = cycle >= 55 && cycle < 80;
  const bool enemy_open = cycle >= 80;
  if (enemy_health) {
    const bool machine = boss(r.threat);
    const bool reverse = enemy_lane%2 != 0;
    const float arc = r.threat == Threat::Fan ? 1.65f : r.threat == Threat::Warden ? .85f : machine ? 2.80f : 1.1f;
    const float stroke = std::clamp((cycle-55)/25.f,0.f,1.f);
    lure_x = std::clamp(r.threat_x+(reverse ? 2.0f : -1.65f),r.socket_x+.34f,r.width-1.04f);
    if (cycle == 1) baited = false;
    if (cycle >= 28 && cycle < 55 && std::abs(lure_x-p.x) < .94f &&
        p.y < r.socket_y+.9f) baited = true;
    const float direction = reverse ? 1.f : -1.f;
    const float attack_x = r.threat_x + direction*arc*stroke;
    const float recoil = std::clamp((cycle-86)/42.f,0.f,1.f);
    const float rested_x = r.threat_x + .29f*std::sin(enemy_clock*.045f);
    enemy.x = std::clamp(enemy_active ? attack_x : enemy_open ? glm::mix(attack_x,rested_x,recoil) : rested_x,
                         std::max(.65f,r.socket_x-.36f), r.width-.65f);
    enemy.y = floor_below(r,enemy.x,r.socket_y + 1,phase);
    if (r.threat == Threat::Beetle) enemy.y += cycle < 55 ? 1.5f : enemy_active ? 1.5f*(1.f-stroke) : 0.f;
    const bool elevated_lane = r.threat == Threat::Drum && reverse;
    const float contact_height = elevated_lane ? 1.08f : 0.f;
    if (elevated_lane && cycle < 80) enemy.y += contact_height;
    if (enemy_active && p.x > 1.8f && std::abs(enemy.x-p.x)<(machine ? 1.19f : .67f) &&
        std::abs(enemy.y-p.y)<(elevated_lane ? .60f : .74f)) hurt(*this);
    if (&r != &current() || page != Page::Play) { prev = input; return; }
    if (attack == 13 && enemy_open && !struck && std::abs(enemy.y - p.y) < 1.25f &&
        facing * (enemy.x - p.x) > -.25f && facing * (enemy.x - p.x) < 1.8f) {
      struck = true;
      enemy_hit = 17;
      freeze = boss(r.threat) ? 3 : 2;
      pressure = std::min(5,pressure + 1);
      --enemy_health;
      if (machine && enemy_health == 2) {
        enemy_lane = 1;
        enemy_clock = 78;
        message(*this,"Second lane. Read the high tell.");
      }
      witness("strike",{{"remaining",enemy_health},{"x",p.x},{"phase",cycle}});
    }
  }
  if (on("enemies")) for (const auto& h : r.hazards) {
    const int state = phase % h.repeat;
    if (state < h.tell || state >= h.active) continue;
    const auto delta = hazard_shift(h,phase);
    const auto lo = h.low + delta, hi = h.high + delta;
    if (p.x+.24f > lo.x && p.x-.24f < hi.x && p.y+.4f > lo.y && p.y < hi.y) {
      witness("lane_hit",{{"x",p.x},{"y",p.y},{"phase",state}});
      hurt(*this);
      if (&r != &current()) { prev = input; return; }
      break;
    }
  }

  const float line_range = has("line_charge") ? 8.6f : 6.6f;
  const bool near_socket = r.socket_x > p.x - .25f && r.socket_x - p.x < line_range && r.socket_y - p.y < 1.6f && p.x > 1.8f;
  if (tool && on("line") && has("line") && near_socket && !line_spent && !pull && facing > 0 &&
      objective < int(r.fixtures.size()) && r.fixtures[objective].action == Action::Socket) {
    pull = 24;
    line_spent = true;
    floor = false;
    v.y = 4.3f;
  }
  clamped = on("clamp") && has("clamp") && r.clamp_x > 0 && std::abs(r.clamp_x - p.x) < .54f &&
      input.axis && p.y > -1.6f && p.y < r.socket_y + 1.9f;
  sail = on("sail") && has("sail") && input.jump && p.x >= r.wind_left && p.x < r.wind_right;
  if (sail && p.x < r.wind_left+.8f) sail_started = true;
  const bool in_water = p.x >= r.water_left && p.x < r.water_right && p.y < r.socket_y + .85f &&
      (phase % 180 < 124);
  if (enemy_health && (std::abs(enemy.x - p.x) < 2.8f || attack || stun)) ++encounter_frames;
  else if (objective < int(r.fixtures.size()) && (interact || !input.axis && input.vertical)) ++repair_frames;
  else if (input.axis || input.jump || pull) ++movement_frames;
  boots = on("boots") && has("boots") && in_water;
  if (buffer && (coyote || clamped) && !pull) {
    v.y = jump_speed;
    if (clamped) {
      flags.insert("clamp_used");
      objective_ready = true;
      v.x = input.axis * 3.2f;
    }
    buffer = coyote = 0;
    floor = false;
  }
  if (!input.jump && prev.jump && v.y > 3.2f && !pull && !sail) v.y *= .46f;
  const float previous_x = p.x;
  const float previous_y = p.y;
  if (pull) {
    standing_deck = -1;
    const float target_x = r.socket_x + .86f;
    p.x = approach(p.x,target_x,(target_x - p.x) / pull + .11f);
    p.y = approach(p.y,r.socket_y + .68f,.18f);
    if (--pull == 0) {
      p = {target_x, r.socket_y + .68f};
      v = {};
      flags.insert("line_used");
      objective_ready = true;
    }
  } else {
    v.x = approach(v.x,input.axis * speed,(floor ? 56.f : 43.f) * dt);
    if (in_water && !boots) v.x = approach(v.x,-3.75f,59 * dt);
    v.y = sail ? approach(v.y,1.65f,25.f * dt) : std::max(clamped ? -1.f : -13.f, v.y - gravity * dt);
    if (sail_started && sail && p.x > r.socket_x - .3f) {
      flags.insert("sail_used");
      objective_ready = true;
    }
    p += v * dt;
    if (r.clamp_x > 0 && !objective_ready && previous_x < r.clamp_x-.28f && p.x > r.clamp_x-.28f &&
        p.y > -1.6f && p.y < r.socket_y + 1.9f) {
      p.x = r.clamp_x-.28f;
      v.x = 0;
    }
    const float step_up = floor && v.y <= 0 ? .23f : .015f;
    const float ground = floor_below(r,p.x,previous_y + step_up,phase,&standing_deck);
    floor = v.y <= 0 && p.y <= ground + (floor ? .035f : .0001f);
    if (floor) {
      p.y = ground;
      line_spent = false;
      v.y = 0;
    } else standing_deck = -1;
  }
  if (p.y < -5.3f) {
    recover();
    prev = input;
    return;
  }
  distance += std::abs(p.x-previous_x);

  if (objective < int(r.fixtures.size())) {
    const auto& fixture = r.fixtures[objective];
    auto close_to = [&](glm::vec2 at) { return std::abs(p.x-at.x)<1.06f && std::abs(p.y-at.y)<.85f; };
    const bool close = close_to(fixture.at) ||
        std::any_of(fixture.alternative.begin(),fixture.alternative.end(),close_to);
    for (size_t i=0; i<fixture.surveys.size(); ++i) {
      if (on("repair") && floor && close_to(fixture.surveys[i]) && !(observations&(1u<<i))) {
        observations |= 1u<<i;
        witness("survey",{{"x",p.x},{"y",p.y},{"mark",i+1}});
      }
    }
    const bool surveyed = observations == (1u<<fixture.surveys.size())-1;
    const bool safe = phase % 162 >= 50 && phase % 162 < 123;
    bool solved = false;
    switch (fixture.action) {
      case Action::Use:
        solved = on("repair") && close && interact && (!fixture.timed || safe);
        if (close && interact && fixture.timed && !safe) {
          message(*this,"Wait for the steady indicator");
          if (r.district == 16) ++release_failures;
        }
        break;
      case Action::Crank: solved = on("melee") && close && attack == 13; break;
      case Action::Socket: solved = on("line") && close && objective_ready && !pull && p.x >= fixture.at.x; break;
      case Action::Clamp: solved = on("clamp") && close && objective_ready; break;
      case Action::Sail:
        solved = on("sail") && close && floor && objective_ready && p.x >= r.socket_x;
        if (solved && r.id=="08C02") trigger(*this,"hollis_ack");
        break;
      case Action::Boots: solved = on("boots") && close && boots && floor; break;
      case Action::Fork:
        if (on("fork") && has("fork") && close && tool) polarity = !polarity;
        solved = polarity;
        break;
      case Action::Breaker:
        solved = enemy_health <= 0 || (on("repair") && close && interact && enemy_open &&
                    (!boss(r.threat) || baited));
        if (!solved && close && interact && boss(r.threat) && !baited)
          message(*this,"Draw the sweep to its lit mark, then cross behind it");
        if (solved && enemy_health > 0 && r.id=="03C03" && enemy_lane==0) {
          enemy_lane = 1;
          enemy_clock = 0;
          enemy_health = 2;
          baited = false;
          message(*this,"The second lane is live");
          witness("encounter_phase",{{"method","breaker"},{"lane",enemy_lane}});
          solved = false;
        }
        if (solved) {
          witness("encounter_resolution",{{"method",enemy_health ? "breaker" : "crank"},{"phase",cycle}});
          enemy_health = 0;
        }
        break;
      case Action::Read:
        solved = on("repair") && close && interact && floor && surveyed && (!fixture.target || facing == fixture.target);
        if (close && interact && !solved) message(*this,surveyed ? "Face the mark from the inspection deck" :
                                                 "Visit both visible sight marks before recording");
        break;
      case Action::Take:
        solved = on("repair") && close && interact && carried.empty() && (!fixture.timed || safe);
        if (solved) carried = fixture.part;
        break;
      case Action::Place:
        solved = on("repair") && close && interact && carried == fixture.part;
        if (solved) carried.clear();
        break;
      case Action::Tune:
        if (on("repair") && close && interact) {
          dial = (dial+1)%4;
          if (dial == fixture.target) solved = true;
          else message(*this,"Index "+std::to_string(dial)+"    Reference "+std::to_string(fixture.target));
        }
        break;
      case Action::Ride:
        solved = on("repair") && interact && standing_deck >= 0 && r.decks[standing_deck].interval &&
                 travel(r.decks[standing_deck],phase) >= .57f;
        if (close && interact && !solved) message(*this,"Board the carrier and use the marked travel stroke");
        break;
      case Action::PressurePlate: solved = on("release") && close && floor; break;
    }
    if (solved) {
      if (r.id == "01A01" && objective == 0) trigger(*this,"dispatch");
      if (r.id == "02C03" && objective == 2) trigger(*this,"carriage_ack");
      if (r.id == "03C04" && objective == 0) flags.insert("line");
      if (r.id == "05C01" && objective == 0) flags.insert("clamp");
      if (r.id == "11B04" && objective == 0) flags.insert("boots");
      if (r.id == "13B03" && objective == 0) flags.insert("fork");
      if (r.id == "14B02" && objective == int(r.fixtures.size())-1) flags.insert("east_tested");
      if (r.id == "14B04" && objective == int(r.fixtures.size())-1) flags.insert("west_tested");
      if (r.id == "17B06") trigger(*this,"ending_" + route);
      if (r.id == "16A01" && route.empty()) {
        message(*this,"Choose a discharge at the Split Reservoir");
        solved = false;
      } else if (r.id == "14C01" && on("route") && !has("route_locked")) {
        page = Page::SelectRoute;
        selection = route == "west" ? 1 : 0;
      }
      if (solved) {
        witness("fixture",{{"action",int(fixture.action)},{"label",fixture.label},
                           {"x",p.x},{"y",p.y},{"phase",phase},{"safe_window",safe},{"dial",dial}});
        ++objective;
        objective_ready = false;
        sail_started = false;
        observations = 0;
        dial = 0;
      }
    }
  }
  if (objective == int(r.fixtures.size()) && page == Page::Play) complete(*this);

  if (page == Page::Play) {
    auto doors = [&](bool forwards, bool spurs) {
      choices.clear();
      for (const auto& d : r.doors) {
        if (d.forward != forwards || d.spur != spurs || !needs(d.needs)) continue;
        if (forwards && !cleared.count(r.id)) continue;
        choices.push_back(d);
      }
      if (choices.size() == 1) change_room(choices.front());
      else if (choices.size() > 1) page = Page::Gate, selection = 0;
      else if (forwards) message(*this,cleared.count(r.id) ? "Inspect the required route flags" : "Complete the active station");
    };
    if (interact && input.vertical > 0) doors(false, true);
    else if (p.x >= r.width - body_radius && previous_x < r.width - body_radius) {
      p.x = r.width - body_radius;
      doors(true,false);
    } else if (p.x <= body_radius && previous_x > body_radius) {
      p.x = body_radius;
      doors(false,false);
    } else p.x = std::clamp(p.x,body_radius,r.width - body_radius);
  }
  prev = input;
}

Json State::snapshot() const {
  return {{"version",1},{"room",current().id},{"checkpoint",checkpoint},{"flags",flags},{"cleared",cleared},
          {"seen",seen},{"earned",earned},{"route",route},{"release_failures",release_failures},
          {"basin_hits",basin_hits},{"elapsed_frames",elapsed_frames},{"movement_frames",movement_frames},
          {"repair_frames",repair_frames},{"encounter_frames",encounter_frames}};
}

void State::witness(const char* event,Json detail) {
  if (!memory_profile) return;
  detail["frame"] = elapsed_frames;
  detail["screen"] = current().id;
  detail["event"] = event;
  trial.push_back(std::move(detail));
}

bool State::restore(const Json& data) {
  if (!data.is_object() || data.value("version",0) != 1) return false;
  try {
    const auto room_id = data.at("room").get<std::string>();
    if (!index.count(room_id)) return false;
    flags = data.at("flags").get<std::set<std::string>>();
    cleared = data.at("cleared").get<std::set<std::string>>();
    seen = data.at("seen").get<std::set<std::string>>();
    earned = data.at("earned").get<std::set<std::string>>();
    route = data.value("route","");
    checkpoint = data.value("checkpoint",room_id);
    release_failures = data.value("release_failures",0);
    basin_hits = data.value("basin_hits",0);
    elapsed_frames = data.value("elapsed_frames",0);
    movement_frames = data.value("movement_frames",0);
    repair_frames = data.value("repair_frames",0);
    encounter_frames = data.value("encounter_frames",0);
    enter(index.at(room_id));
    return true;
  } catch (const std::exception&) {
    return false;
  }
}

Input State::bot() const {
  Input in;
  const auto& r = current();
  if (page == Page::Opening) { in.use = !prev.use; return in; }
  if (page != Page::Play) return in;
  const auto* fixture = objective < int(r.fixtures.size()) ? &r.fixtures[objective] : nullptr;
  const int passage = fixture ? -1 : bot_passage();
  const Door* next = passage < 0 ? nullptr : &r.doors[passage];
  const bool right_exit = !next || next->forward;
  float tx = fixture ? fixture->at.x : right_exit ? r.width + 1 : -1;
  if (fixture) for (size_t i=0;i<fixture->surveys.size();++i) {
    if (!(observations&(1u<<i))) {
      tx = fixture->surveys[i].x;
      break;
    }
  }
  if (fixture && fixture->action == Action::Ride) {
    auto it = std::find_if(r.decks.begin(),r.decks.end(),[](const auto& deck){return deck.interval;});
    if (it != r.decks.end()) tx = standing_deck >= 0 && r.decks[standing_deck].interval
        ? p.x : (it->start.x + it->end.x)*.5f + it->motion.x*travel(*it,phase);
  }
  if (fixture && fixture->action == Action::Clamp && !objective_ready)
    tx = r.clamp_x + (p.x > r.clamp_x+.05f ? .23f : -.26f);
  if (fixture && fixture->action == Action::Sail)
    tx = r.socket_x + (objective_ready ? .50f : .22f);
  if (std::abs(p.x - tx) > .65f) in.axis = tx >= p.x ? 1 : -1;
  const float ground_ahead = floor_below(r,p.x + in.axis*.64f,p.y + .3f,phase);
  if (in.axis && floor && ground_ahead < p.y - .38f) in.jump = !prev.jump;
  else if (!floor && v.y > 0) in.jump = prev.jump;
  if (fixture) {
    const bool close = std::abs(p.x - tx) < .85f;
    if (fixture->action == Action::Socket && !pull) in.tool = p.x > r.socket_x - 6.f && !prev.tool;
    if (fixture->action == Action::Sail)
      in.jump = !objective_ready && p.x > r.wind_left - .42f;
    if (fixture->action == Action::Clamp) {
      if (!objective_ready && std::abs(p.x-r.clamp_x)<.50f) in.axis = p.x > r.clamp_x ? -1 : 1;
      in.jump |= !prev.jump && std::abs(p.x-r.clamp_x)<.52f || !floor && v.y>0 && prev.jump;
    }
    if (fixture->action == Action::Ride) in.use = !prev.use;
    if (close) {
      in.use = !prev.use;
      in.crank = !prev.crank;
      in.tool |= !prev.tool && fixture->action == Action::Fork;
      if (fixture->action == Action::Read && fixture->target && fixture->target != facing)
        in.axis = fixture->target;
    }
    if (fixture->action == Action::Breaker && boss(r.threat) && enemy_health > 0 && !baited) {
      if (std::abs(p.x - lure_x) > .55f) in.axis = lure_x > p.x ? 1 : -1;
      else in.axis = 0;
      if (in.axis && floor && floor_below(r,p.x+in.axis*.64f,p.y+.3f,phase) < p.y-.38f)
        in.jump = !prev.jump;
    }
  } else if (next && next->spur) {
    in.vertical = 1;
    in.use = !prev.use;
  }
  return in;
}

int State::bot_passage() const {
  const int unset = -1;
  int target = -1;
  std::vector<int> first(rooms.size(),unset);
  std::deque<int> pending;
  first[room] = -2;
  pending.push_back(room);
  while (!pending.empty()) {
    int at = pending.front();
    pending.pop_front();
    if (at != room && !cleared.count(rooms[at].id)) {
      if (target < 0 || rooms[at].id < rooms[target].id) target = at;
      continue;
    }
    for (int i=0;i<int(rooms[at].doors.size());++i) {
      const Door& d = rooms[at].doors[i];
      if (first[d.target] != unset || rooms[d.target].optional || !needs(d.needs)) continue;
      first[d.target] = at == room ? i : first[at];
      pending.push_back(d.target);
    }
  }
  return target < 0 ? -1 : first[target];
}
}
