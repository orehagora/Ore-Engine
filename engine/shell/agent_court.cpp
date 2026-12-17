#include "agent_court.h"
#include "chrome.h"
#include <imgui.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <map>
#include <sstream>

namespace court {

static constexpr float FLOOR = 63;                       // feet line, in strip pixels
static constexpr float WALK = 70, HAND_OUT = .7f, TOSS = .6f, HOP = .35f, VERDICT = 1.4f, FIND = .7f, FLY = 1.6f, THRONE = 112; // FIND: how long a find (clue, tick) shows at the end of a stop

// Each sleeping spot belongs to the same court member on every launch.
static constexpr const char* worker_names[] = {
  "Mira", "Pip", "Rowan", "Tess", "Bram", "Iris", "Finn", "Wren"
};
static_assert(std::size(worker_names) == Sim::max_agents);

static std::string task_label(const std::string& description) {
  // Older journals include comma-separated 16-digit desk IDs in the label.
  unsigned ids = 0;
  for (size_t i = 0; i < description.size();) {
    size_t end = description.find_first_not_of("0123456789abcdefABCDEF", i);
    if (end == std::string::npos) end = description.size();
    if (end - i == 16) ++ids;
    i = end + 1;
  }
  if (!ids) return description;
  const bool retry = description.find("retry") != std::string::npos;
  return std::string(retry ? "Retrying " : "Checking ") + std::to_string(ids) + (ids == 1 ? " queued part" : " queued parts");
}

std::vector<JobRow> parse_journal(std::istream& journal) {
  std::vector<JobRow> rows;
  std::map<std::string, size_t> by_id;
  std::map<std::string, std::string> task_tools;
  const auto finish = [&](const std::string& id, bool error) {
    if (auto it = by_id.find(id); it != by_id.end() && rows[it->second].state == JobState::Live)
      rows[it->second].state = error ? JobState::Error : JobState::Ok;
  };
  for (std::string line; std::getline(journal, line);) {
    auto row = nlohmann::json::parse(line, nullptr, false);
    if (!row.is_object()) continue;
    const auto event = row.value("event", "");
    const auto id = row.value("id", "");
    if (event == "worker_dispatched") {
      JobRow job;
      job.id = id;
      job.worker = row.value("worker", "agent");
      job.description = task_label(row.value("description", "Working on an assignment"));
      job.background = row.value("background", false);
      by_id[id] = rows.size();
      rows.push_back(std::move(job));
    } else if (event == "worker_tool_returned") {
      // a background dispatch returns at once; it ends with its task_notification, or here on an error
      const bool error = row.value("error", false);
      // real journals: a dispatch that started a task returns within a second while the worker runs on, so a
      // tool with a task (either order) also ends only with its task_notification
      const bool has_task = std::any_of(task_tools.begin(), task_tools.end(), [&](const auto& t) { return t.second == id; });
      if (auto it = by_id.find(id); it != by_id.end() && ((!rows[it->second].background && !has_task) || error)) finish(id, error);
    } else if (event == "task_started" && row["task"].is_string() && row["tool"].is_string()) {
      const auto tool = row["tool"].get<std::string>();
      task_tools[row["task"].get<std::string>()] = tool;
      if (auto it = by_id.find(tool); it != by_id.end() && rows[it->second].state == JobState::Ok) rows[it->second].state = JobState::Live;
    } else if (event == "task_notification" && row["task"].is_string()) {
      const std::string status = row["status"].is_string() ? row["status"].get<std::string>() : "";
      const bool error = status.find("fail") != std::string::npos || status.find("error") != std::string::npos ||
                         status.find("kill") != std::string::npos;
      if (row["tool"].is_string()) finish(row["tool"].get<std::string>(), error);
      finish(task_tools[row["task"].get<std::string>()], error);
    }
  }
  return rows;
}

bool is_worker(const std::string& worker) {
  return worker == "ore-game-programmer" || worker == "ore-astra" || worker.find("codex") != std::string::npos;
}

// The dedicated image worker draws. Other jobs use their role or the wording of their assignment.
Station station_for(const std::string& worker, const std::string& description, Phase phase, bool repair) {
  if (worker == "ore-picture" || worker == "ore-picture-image") return Station::Draw;
  if (worker == "ore-astra") return Station::PrePlan;
  if (repair) return Station::Bug;
  static const struct { const char* key; Station station; } table[] = {
      {"stitch", Station::Stitching}, {"integrat", Station::Stitching}, {"merg", Station::Stitching}, {"wiring", Station::Stitching},
      {"review", Station::PrePlan}, {"audit", Station::PrePlan}, {"check", Station::PrePlan}, {"judg", Station::PrePlan},
      {"pre plan", Station::PrePlan}, {"preplan", Station::PrePlan}, {"pre-plan", Station::PrePlan},
      {"bug", Station::Bug}, {"fix", Station::Bug}, {"repair", Station::Bug}, {"crash", Station::Bug},
      {"streamer", Station::Streamer}, {"avatar", Station::Streamer}, {"room", Station::Room},
      {"research", Station::Research}, {"study", Station::Research}, {"capture", Station::Research},
      {"extract", Station::Research}, {"source", Station::Research},
      {"plan", Station::Planning}, {"brief", Station::Planning}, {"script", Station::Planning},
      {"writ", Station::Planning}, {"workflow", Station::Planning}, {"dialogue", Station::Planning},
      {"cod", Station::Coding}, {"build", Station::Coding}, {"program", Station::Coding}, {"mak", Station::Coding},
  };
  std::string text = description;
  for (char& c : text) c = (char)std::tolower((unsigned char)c);
  for (const auto& [key, station] : table)
    for (size_t at = text.find(key); at != std::string::npos; at = text.find(key, at + 1))
      if (!at || !std::isalpha((unsigned char)text[at - 1])) return station;
  return phase == Phase::Planning ? Station::Planning : Station::Coding;
}

bool roams(Station station) {
  return station == Station::Research || station == Station::PrePlan || station == Station::Stitching;
}

float Sim::rnd() {
  seed ^= seed << 13, seed ^= seed >> 17, seed ^= seed << 5; // xorshift
  return (seed & 0xffffff) / (float)0x1000000;
}

float Sim::station_x(const Agent& a) const { return a.spot; }

// Roamers share the open floor between the sleepers and the work benches; the rest stand near their own bench.
// Up to 8 tries for a spot at least 26 px from every other working agent's spot.
float Sim::pick_spot(const Agent& a) {
  static constexpr float at[] = {0, 0, .56f, .63f, 0, .77f, .89f, .96f, .83f}; // planning, coding, bug, streamer, room, draw
  float best = 0, best_gap = -1;
  for (int tries = 0; tries < 8; ++tries) {
    const float x = roams(a.station) ? 250.f + rnd() * (.50f * width - 250.f)
                                     : std::min(width - 30.f, at[(int)a.station] * width + (rnd() - .5f) * 56.f);
    float gap = 1e9f;
    for (const auto& o : agents)
      if (&o != &a && o.has_job && (o.act == Agent::Out || o.act == Agent::Work)) gap = std::min(gap, std::abs(o.spot - x));
    if (gap > best_gap) best = x, best_gap = gap;
    if (gap >= 26) break;
  }
  return best;
}

Agent& Sim::add(bool codex) {
  int slot = 0;
  while (std::any_of(agents.begin(), agents.end(), [&](const Agent& a) { return a.slot == slot; })) ++slot;
  Agent& a = agents.emplace_back();
  a.codex = codex, a.slot = slot, a.x = 168.f + slot * 34.f;
  return a;
}

void Sim::step(float dt, const Inputs& in) {
  dt = std::clamp(dt, 0.f, .1f);
  time += dt, judge_t += dt, shake = std::max(0.f, shake - dt);
  landed.clear();
  if ((judge_left -= dt) <= 0) judge = Idle;
  for (bool codex : {false, true})
    if (std::none_of(agents.begin(), agents.end(), [&](const Agent& a) { return a.codex == codex; })) add(codex);
  for (const auto& row : in.jobs) { // a new job goes to a sleeping agent of its colour; with none free it waits
    if (row.state != JobState::Live ||
        std::any_of(agents.begin(), agents.end(), [&](const Agent& a) { return a.has_job && a.job.id == row.id; })) continue;
    const bool codex = is_worker(row.worker);
    auto it = std::find_if(agents.begin(), agents.end(), [&](const Agent& a) { return a.codex == codex && a.act == Agent::Sleep; });
    Agent* a = it != agents.end() ? &*it : (int)agents.size() < max_agents ? &add(codex) : nullptr;
    if (!a) continue;
    a->job = row, a->has_job = true, a->done = false, a->ok = true, a->act = Agent::Called, a->t = 0;
    a->station = station_for(row.worker, row.description, in.phase, in.repair);
    a->from_pile = row.background || in.parts;
    a->spot = pick_spot(*a);
  }
  for (auto& a : agents) {
    if (!a.has_job || a.done) continue;
    auto row = std::find_if(in.jobs.begin(), in.jobs.end(), [&](const JobRow& r) { return r.id == a.job.id; });
    if (row != in.jobs.end() && row->hand != a.seen && (a.act == Agent::Work || a.act == Agent::Carry || a.act == Agent::Wait)) {
      if (a.act == Agent::Work) a.act = Agent::Carry, a.t = 0, a.moving = false; // the model goes to the throne first
      if (row->hand == Hand::Approved || row->hand == Hand::Denied) a.verdict = row->hand;
      if (row->hand == Hand::NotAssessed) fx.push_back({Fx::Score, 66, 20, 0, 0, 0, 2.5f, "?"}); // no verdict: the model stays at the throne
      a.job.score = row->score;
      a.seen = row->hand;
    }
    if (row == in.jobs.end() || row->state != JobState::Live)
      a.done = true, a.ok = row == in.jobs.end() || row->state == JobState::Ok, a.order = ++finished;
  }
  const auto rank = [&](const Agent& me) {
    int r = 0;
    for (const auto& o : agents)
      r += &o != &me && (o.act == Agent::Back || o.act == Agent::Queue || o.act == Agent::Verdict) && o.order < me.order;
    return r;
  };
  const auto move = [&](Agent& a, float target) {
    const float d = target - a.x, s = std::min(std::abs(d), WALK * dt);
    if (s > 0) a.face = d > 0 ? 1.f : -1.f;
    const float before = a.walk;
    a.x += a.face * s, a.walk += s;
    if (std::floor(before / 14) != std::floor(a.walk / 14)) fx.push_back({Fx::Dust, a.x - a.face * 6, FLOOR - 1, 0, 0, 0, .45f});
    return std::abs(target - a.x) < .5f;
  };
  for (auto& a : agents) {
    const float before = a.t;
    a.t += dt;
    switch (a.act) {
    case Agent::Sleep: break;
    case Agent::Called:
      if (judge_left <= 0) {
        judge = HandOut, judge_t = 0, judge_left = HAND_OUT;
        fx.push_back(a.from_pile ? Fx{Fx::Scroll, 28, FLOOR - 34, a.x, FLOOR - 22, 0, TOSS}
                                 : Fx{Fx::Scroll, 92, FLOOR - 40, a.x, FLOOR - 22, 0, TOSS});
        a.act = Agent::Toss, a.t = 0;
      }
      break;
    case Agent::Toss: if (a.t >= TOSS) a.act = Agent::Wake, a.t = 0; break;
    case Agent::Wake: if (a.t >= HOP) a.act = Agent::Out, a.t = 0; break;
    case Agent::Out:
      if (move(a, a.spot)) a.act = Agent::Work, a.t = 0, a.moving = false, a.stop = 2.5f + 2.5f * rnd(), a.find = rnd() < .45f;
      break;
    case Agent::Work:
      if (a.done) { a.act = Agent::Back, a.t = 0; break; }
      if (!roams(a.station)) break;
      if (a.moving) { // walking to the next spot, then a new stop of 2.5-5 s; nearly half of the stops end with a find
        if (move(a, a.spot)) a.moving = false, a.t = 0, a.stop = 2.5f + 2.5f * rnd(), a.find = rnd() < .45f;
      } else if (a.t >= a.stop) {
        a.spot = pick_spot(a), a.moving = true;
      } else if (a.find && before < a.stop - FIND && a.t >= a.stop - FIND) { // the clue shows / the tick goes on
        if (a.station == Station::Research) fx.push_back({Fx::Sparkle, a.x + 12, FLOOR - 30, 0, 0, 0, .5f});
        if (a.station == Station::PrePlan) fx.push_back({Fx::Tick, a.x + 12, FLOOR - 40, 0, 0, 0, .5f});
      }
      break;
    case Agent::Back: if (move(a, 112.f + 14.f * rank(a))) a.act = Agent::Queue, a.t = 0, a.face = -1; break;
    case Agent::Queue:
      if (judge_left <= 0 && rank(a) == 0) {
        judge = a.ok ? Approve : Deny, judge_t = 0, judge_left = VERDICT;
        fx.push_back({a.ok ? Fx::Stamp : Fx::Cross, a.x, FLOOR - 52, 0, 0, 0, VERDICT});
        fx.push_back({a.ok ? Fx::Confetti : Fx::Puff, a.x, FLOOR - 30, (float)a.order, 0, 0, 1.1f});
        if (!a.ok) shake = .35f;
        a.act = Agent::Verdict, a.t = 0;
      }
      break;
    case Agent::Carry: if (move(a, THRONE)) a.act = Agent::Wait, a.t = 0, a.face = -1; break;
    case Agent::Wait: // no verdict row: the model waits at the throne (never an invented verdict)
      if (a.verdict == Hand::None && a.done) { a.act = Agent::Home, a.t = 0, a.has_job = false; break; } // never judged: home, no stamp
      if (a.verdict != Hand::None && judge_left <= 0) {
        a.ok = a.verdict == Hand::Approved, a.remake = !a.ok, a.verdict = Hand::None;
        judge = a.ok ? Approve : Deny, judge_t = 0, judge_left = VERDICT;
        fx.push_back({a.ok ? Fx::Stamp : Fx::Cross, a.x, FLOOR - 52, 0, 0, 0, VERDICT});
        if (a.ok) fx.push_back({Fx::Fly, a.x, FLOOR - 46, in.cam_x, in.cam_y, 0, FLY, a.job.id});
        else fx.push_back({Fx::Break, a.x + 28, FLOOR - 16, 0, 0, 0, 1.1f}), fx.push_back({Fx::Puff, a.x + 28, FLOOR - 14, 0, 0, 0, 1.1f}), shake = .35f;
        if (a.job.score >= 0) fx.push_back({Fx::Score, 66, 20, 0, 0, 0, 2.5f, std::to_string(a.job.score) + "/10"});
        a.act = Agent::Verdict, a.t = 0;
      }
      break;
    case Agent::Verdict:
      if (a.t < VERDICT) break;
      if (a.remake && !a.done) a.act = Agent::Out, a.t = 0, a.remake = false, a.spot = pick_spot(a); // denied: back to modelling
      else a.act = Agent::Home, a.t = 0, a.has_job = false, a.remake = false;
      break;
    case Agent::Home: if (move(a, 168.f + a.slot * 34.f)) a.act = Agent::Sleep, a.t = 0; break;
    }
  }
  for (auto& f : fx)
    if ((f.t += dt) >= f.life && f.kind == Fx::Fly) landed.push_back(f.id);
  fx.erase(std::remove_if(fx.begin(), fx.end(), [](const Fx& f) { return f.t >= f.life; }), fx.end());
  // extra sleepers leave after a while; one of each colour always stays
  for (size_t i = agents.size(); i-- > 0;) {
    const Agent& a = agents[i];
    if (a.act == Agent::Sleep && a.t > 10 &&
        std::count_if(agents.begin(), agents.end(), [&](const Agent& o) { return o.codex == a.codex; }) > 1)
      agents.erase(agents.begin() + i);
  }
}

// ---------- drawing (ImDrawList only, nearest-sampled sheets; coloured blocks when a sheet did not load) ----------

static float hash(int i) { return std::fmod(std::sin(i * 12.9898f) * 43758.5453f, 1.f) * .5f + .5f; }

void draw(ImDrawList* dl, float x0, float y0, float w, float h, const Sim& sim, const Inputs& in, const Sheets& sheets) {
  dl->AddRectFilled({x0, y0}, {x0 + w, y0 + h}, chrome::inset, 4);
  dl->AddRect({x0, y0}, {x0 + w, y0 + h}, chrome::edge, 4);
  const float sx = sim.shake > 0 ? std::sin(sim.time * 90) * 2.5f * sim.shake / .35f : 0;
  const float ox = x0 + sx, oy = y0;
  dl->PushClipRect({x0 + 1, y0 + 1}, {x0 + w - 1, y0 + h - 1}, true);
  dl->AddLine({x0 + 4, oy + FLOOR + 1}, {x0 + w - 4, oy + FLOOR + 1}, chrome::raised, 2);
  dl->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerNearest, nullptr);
  // a sprite from a 4-column sheet of `rows` rows; centred on x, feet on y, drawn at size s
  const auto sprite = [&](unsigned tex, int rows, int col, int row, float x, float y, float s, bool flip = false,
                          ImU32 tint = IM_COL32_WHITE) {
    if (!tex) return false;
    ImVec2 uv0{col / 4.f, row / (float)rows}, uv1{(col + 1) / 4.f, (row + 1) / (float)rows};
    if (flip) std::swap(uv0.x, uv1.x);
    dl->AddImage((ImTextureID)(intptr_t)tex, {x - s / 2, y - s}, {x + s / 2, y}, uv0, uv1, tint);
    return true;
  };
  const auto prop = [&](int col, int row, float x, float y, float s, ImU32 tint = IM_COL32_WHITE) {
    if (!sprite(sheets.props, 4, col, row, x, y, s, false, tint))
      dl->AddRectFilled({x - s / 4, y - s / 2}, {x + s / 4, y}, row == 3 && col == 1 ? chrome::danger : chrome::ready);
  };
  // the pile of background work behind the throne, sized by the waiting count
  if (in.waiting > 0) {
    const int size = in.waiting <= 2 ? 0 : in.waiting <= 6 ? 1 : in.waiting <= 15 ? 2 : 3;
    prop(size, 0, ox + 28, oy + FLOOR + 1, 48, in.tried ? IM_COL32(120, 112, 124, 150) : IM_COL32_WHITE); // grey: nothing to hand out
  }
  // Astra on the throne
  {
    static constexpr float dur[] = {1, VERDICT, VERDICT, HAND_OUT};
    const int frame = sim.judge == Sim::Idle ? (int)(sim.time * 3) % 4 : std::min(3, (int)(sim.judge_t / dur[sim.judge] * 4));
    if (!sprite(sheets.judge, 4, frame, sim.judge, ox + 66, oy + FLOOR + 1, 64)) {
      dl->AddRectFilled({ox + 40, oy + 6}, {ox + 92, oy + FLOOR}, chrome::active_surface, 3);
      dl->AddRectFilled({ox + 56, oy + 14}, {ox + 76, oy + 44}, chrome::accent, 2);
    }
    const float pulse = .5f + .5f * std::sin(sim.time * 4);
    for (float gx : {58.f, 74.f}) {
      dl->AddCircleFilled({ox + gx, oy + 8}, 2.5f + pulse * 1.5f, chrome::alpha(chrome::accent, (int)(60 + 90 * pulse)));
      dl->AddCircleFilled({ox + gx, oy + 8}, 1.5f, IM_COL32(255, 230, 245, 255));
    }
  }
  // the model a worker hands in: a small grey figure on a plinth (no judge picture in the webcam route)
  const auto model_icon = [&](float x, float y, float s, int alpha) {
    dl->AddRectFilled({x - s * .6f, y + s * .35f}, {x + s * .6f, y + s * .55f}, IM_COL32(90, 84, 100, alpha));
    dl->AddRectFilled({x - s * .3f, y - s * .25f}, {x + s * .3f, y + s * .35f}, IM_COL32(200, 196, 210, alpha), 2);
    dl->AddCircleFilled({x, y - s * .45f}, s * .25f, IM_COL32(220, 216, 228, alpha));
    dl->AddRect({x - s * .3f, y - s * .25f}, {x + s * .3f, y + s * .35f}, IM_COL32(40, 36, 50, alpha), 2);
  };
  // agents: sleepers first, so walkers pass in front of them
  const Agent* hovered = nullptr;
  const ImVec2 mouse = ImGui::GetIO().MousePos;
  for (int pass = 0; pass < 2; ++pass)
    for (const auto& a : sim.agents) {
      const bool lying = a.act == Agent::Sleep || a.act == Agent::Called || a.act == Agent::Toss;
      if (lying != (pass == 0)) continue;
      int row = 0, frame = 0;
      float lift = 0;
      bool flip = a.face < 0;
      switch (a.act) {
      case Agent::Sleep: case Agent::Called: case Agent::Toss: row = 1, frame = (int)(a.t * 2) % 4; break;
      case Agent::Wake: lift = 6 * std::sin(3.14159f * a.t / HOP); break;
      case Agent::Out: case Agent::Back: case Agent::Home: case Agent::Carry: frame = (int)(a.walk / 6) % 4; break;
      case Agent::Wait: row = 2, frame = (int)(a.t * 3) % 4, flip = true; break;
      case Agent::Work: {
        static constexpr int rows[] = {10, 9, 11, 7, 8, 6, 4, 5, 12}; // station -> magnifier, checklist, write, type, hologram, squash, makeup, build, draw
        if (a.moving) { frame = (int)(a.walk / 6) % 4; break; } // a roamer between two spots: the walk row
        row = rows[(int)a.station], frame = (int)(a.t * 6) % 4, flip = false;
        if (a.station == Station::Research || a.station == Station::PrePlan) // look about; frame 3 is the find
          frame = a.find && a.t >= a.stop - FIND ? 3 : (int)(a.t * 4) % 3;
        if (a.station == Station::Stitching) frame = std::min(3, (int)(a.t / a.stop * 4)); // the cubes come together once a stop
        if (a.station == Station::Draw && (int)(a.t * 6) % 16 >= 12) row = 13; // draw three times, then admire once
        if (a.t < .2f) lift = 3 * std::sin(3.14159f * a.t / .2f); // the little bounce on arrival
        break;
      }
      case Agent::Queue: row = 2, frame = (int)(a.t * 3) % 4, flip = true; break;
      case Agent::Verdict: row = 3, frame = a.ok ? (int)(a.t * 6) % 2 : a.t < .3f ? 2 : 3, flip = true; break;
      }
      const float x = ox + a.x, feet = oy + FLOOR + 1 - lift;
      if (!sprite(a.codex ? sheets.codex : sheets.claude, 14, frame, row, x, feet, 48, flip)) {
        const ImU32 c = a.codex ? IM_COL32(47, 140, 255, 255) : IM_COL32(240, 140, 40, 255);
        if (lying) dl->AddRectFilled({x - 15, feet - 12}, {x + 15, feet}, c, 3);
        else dl->AddRectFilled({x - 10, feet - 28}, {x + 10, feet}, c, 3);
      }
      if (lying) // Zzz drifting up
        for (int k = 0; k < 2; ++k) {
          const float p = std::fmod(sim.time * .5f + a.slot * .37f + k * .5f, 1.f);
          prop(2, 3, x + 10 + 8 * p, feet - 20 - 22 * p, 14 + 6 * p, IM_COL32(255, 255, 255, (int)(255 * (1 - p))));
        }
      if (a.act == Agent::Work && !a.moving) {
        if (a.station == Station::Planning) // the paper stack grows by a sheet every few seconds
          for (int s = 0, n = std::min(12, 1 + (int)(a.t / 3)); s < n; ++s) {
            dl->AddRectFilled({x + 20, feet - 3 - s * 2.f}, {x + 32, feet - 1 - s * 2.f}, IM_COL32(240, 236, 220, 255));
            dl->AddLine({x + 20, feet - 1 - s * 2.f}, {x + 32, feet - 1 - s * 2.f}, IM_COL32(150, 140, 130, 255));
          }
        if (a.station == Station::Stitching) // squares orbiting and converging on the hologram
          for (int i = 0; i < 5; ++i) {
            const float conv = std::fmod(a.t, 2.f) / 2.f, r = 18 * (1 - .8f * conv), ang = a.t * 3 + i * 6.2832f / 5;
            const ImVec2 c{x + 8 + r * std::cos(ang), feet - 30 + r * .5f * std::sin(ang)};
            dl->AddRectFilled({c.x - 1.5f, c.y - 1.5f}, {c.x + 1.5f, c.y + 1.5f}, IM_COL32(80, 240, 255, 255));
          }
        if (a.station == Station::Bug) { // bugs crawl in from the right and splat
          const float p = std::fmod(a.t, 2.4f) / 2.4f;
          if (p < .75f) prop((int)(a.t * 8) % 2, 2, x + 64 - 46 * p / .75f, feet, 22);
          else prop(p < .87f ? 2 : 3, 2, x + 18, feet, 22);
        }
      }
      if (a.act == Agent::Carry || a.act == Agent::Wait) model_icon(x, feet - 40, 12, 255);
      if (mouse.x >= x - 14 && mouse.x < x + 14 && mouse.y >= feet - 34 && mouse.y < feet) hovered = &a;
    }
  // effects
  for (const auto& f : sim.fx) {
    const float p = f.t / f.life;
    switch (f.kind) {
    case Fx::Scroll: {
      const float x = f.x + (f.x2 - f.x) * p, y = f.y + (f.y2 - f.y) * p - 30 * 4 * p * (1 - p);
      prop((int)(f.t * 12) % 4, 1, ox + x, oy + y + 10, 22);
      break;
    }
    case Fx::Stamp: case Fx::Cross: {
      const float q = std::min(1.f, f.t / .25f) - 1, pop = 1 + 2.7f * q * q * q + 1.7f * q * q; // ease out back
      const int alpha = p > .75f ? (int)(255 * (1 - p) / .25f) : 255;
      prop(f.kind == Fx::Stamp ? 0 : 1, 3, ox + f.x, oy + f.y + 13 * pop, 26 * pop, IM_COL32(255, 255, 255, alpha));
      break;
    }
    case Fx::Confetti:
      for (int i = 0; i < 16; ++i) {
        const int seed = (int)f.x2 * 31 + i;
        const float t = f.t, vx = (hash(seed) - .5f) * 120, vy = -70 - hash(seed + 7) * 60;
        const ImVec2 c{ox + f.x + vx * t, oy + f.y + vy * t + 110 * t * t};
        const ImU32 colours[] = {chrome::accent, chrome::ready, chrome::warning, IM_COL32(80, 240, 255, 255)};
        dl->AddRectFilled(c, {c.x + 2, c.y + 3}, colours[i % 4]);
      }
      break;
    case Fx::Puff:
      for (int i = 0; i < 5; ++i)
        dl->AddCircleFilled({ox + f.x + (i - 2) * 6 * (1 + p), oy + f.y - 6 * p - (i % 2) * 4}, 4 + 8 * p,
                            IM_COL32(150, 140, 150, (int)(170 * (1 - p))));
      break;
    case Fx::Break: // the denied model falls apart in front of the throne
      for (int i = 0; i < 6; ++i) {
        const float vx = (hash(i * 5) - .5f) * 70, vy = -30 - hash(i * 5 + 3) * 25, t = f.t; // stays under the coin counter
        const ImVec2 c{ox + f.x + vx * t, oy + f.y + vy * t + 140 * t * t};
        dl->AddRectFilled(c, {c.x + 3, c.y + 3}, IM_COL32(200, 196, 210, (int)(255 * (1 - p))));
      }
      break;
    case Fx::Fly: break; // drawn after the strip's clip: it leaves the court for the webcam
    case Fx::Score: { // Astra's score over the throne
      const ImVec2 size = ImGui::CalcTextSize(f.id.c_str()), c{ox + f.x - size.x / 2, oy + f.y - 4 * std::min(1.f, f.t * 4)};
      const int alpha = p > .8f ? (int)(255 * (1 - p) / .2f) : 255;
      dl->AddRectFilled({c.x - 3, c.y - 1}, {c.x + size.x + 3, c.y + size.y + 1}, IM_COL32(20, 12, 24, alpha * 3 / 4), 3);
      dl->AddText(c, IM_COL32(255, 230, 245, alpha), f.id.c_str());
      break;
    }
    case Fx::Dust:
      dl->AddCircleFilled({ox + f.x, oy + f.y - 3 * p}, 1.5f + 2 * p, IM_COL32(170, 150, 160, (int)(150 * (1 - p))));
      break;
    case Fx::Sparkle: prop(3, 3, ox + f.x, oy + f.y + 8, 12 + 8 * std::sin(3.14159f * p)); break;
    case Fx::Tick: {
      const float s = 1 + .5f * std::sin(3.14159f * std::min(1.f, p * 2));
      const ImVec2 pts[] = {{ox + f.x - 4 * s, oy + f.y}, {ox + f.x - 1 * s, oy + f.y + 3 * s}, {ox + f.x + 5 * s, oy + f.y - 4 * s}};
      dl->AddPolyline(pts, 3, IM_COL32(120, 240, 130, (int)(255 * (1 - p))), ImDrawFlags_None, 2.0f);
      break;
    }
    }
  }
  dl->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear, nullptr);
  dl->PopClipRect();
  for (const auto& f : sim.fx) // an approved model flies to the webcam and turns into the new streamer or room there
    if (f.kind == Fx::Fly) {
      const float p = f.t / f.life, e = p * p * (3 - 2 * p);
      const float fx = x0 + f.x + (f.x2 - f.x) * e, fy = y0 + f.y + (f.y2 - f.y) * e - 120 * 4 * p * (1 - p);
      model_icon(fx, fy, 12 + 20 * p, 255);
      if (p > .75f)
        for (int i = 0; i < 8; ++i) {
          const float r = 10 + 60 * (p - .75f) * 4, ang = i * .785f + p * 3;
          dl->AddCircleFilled({fx + r * std::cos(ang), fy + r * std::sin(ang)}, 2.5f, IM_COL32(255, 230, 245, (int)(255 * (1 - p) * 4)));
        }
    }
  // hover: who is who and what they are doing (this replaced the agent text line)
  if (!ImGui::IsMouseHoveringRect({x0, y0}, {x0 + w, y0 + h})) return;
  if (hovered) {
    if (hovered->act == Agent::Wait) ImGui::SetTooltip("%s\nHanded in the model: waiting for King Alden", worker_names[hovered->slot]);
    else if (hovered->has_job) ImGui::SetTooltip("%s\n%s", worker_names[hovered->slot], hovered->job.description.c_str());
    else ImGui::SetTooltip("%s\nAsleep, no job", worker_names[hovered->slot]);
  } else if (mouse.x >= ox + 34 && mouse.x < ox + 98) {
    ImGui::SetTooltip("King Alden (Astra review)\n%s", in.judge_task.empty() ? "Idle" : in.judge_task.c_str());
  } else if (mouse.x >= ox + 4 && mouse.x < ox + 34 && in.waiting + in.making > 0) {
    ImGui::SetTooltip("%d part%s waiting, %d being made%s", in.waiting, in.waiting == 1 ? "" : "s", in.making,
                      in.tried ? "\nKing Alden already tried these and kept them pending (work/auto-generation/parts.log)" : "");
  }
}

static std::string key(std::string s) { // Lib::norm's spirit for a list entry: lower case, single spaces, trimmed
  std::string o;
  for (char c : s)
    if (!std::isspace((unsigned char)c)) o += (char)std::tolower((unsigned char)c);
    else if (!o.empty() && o.back() != ' ') o += ' ';
  if (!o.empty() && o.back() == ' ') o.pop_back();
  return o;
}

bool Lineup::offer(const std::string& area, const std::string& prompt, const std::string& current, double now, double min_show, bool hold) {
  const bool skip = key(prompt) == key(current) || !shown.count(area); // a refresh of what shows; the first since start-up
  const bool queued = std::any_of(line.begin(), line.end(), [&](const Item& i) { return i.area == area; });
  if (!hold && (skip || (!queued && now - shown[area] >= min_show))) return shown[area] = now, true;
  for (auto& i : line)
    if (i.area == area && key(i.prompt) == key(prompt)) return i.hold_until = std::max(i.hold_until, hold ? now + 30 : 0), false; // one entry
  line.push_back({area, prompt, hold ? now + 30 : 0, skip}); // shortcut: a held item goes anyway after 30 s if the court never lands it (court not drawn)
  return false;
}

std::vector<Lineup::Item> Lineup::due(double now, double min_show) {
  std::vector<Item> out;
  for (size_t i = 0; i < line.size(); ++i) {
    const Item& it = line[i];
    if (std::any_of(line.begin(), line.begin() + i, [&](const Item& o) { return o.area == it.area; })) continue; // first of its area only
    if (it.hold_until > now || (!it.skip_wait && shown.count(it.area) && now - shown[it.area] < min_show)) continue;
    shown[it.area] = now, out.push_back(it), line.erase(line.begin() + i--);
  }
  return out;
}

void Lineup::release(const std::string& area, double now) {
  for (auto& i : line)
    if (i.area == area && i.hold_until > now) { i.hold_until = now; return; }
}

std::vector<Pending> pending(const std::vector<Pending>& running, const Lineup& lineup, double now, double min_show,
                             const std::vector<Pending>& requests) {
  std::vector<Pending> out;
  const auto add = [&](const Pending& p) {
    if (std::none_of(out.begin(), out.end(), [&](const Pending& o) { return o.area == p.area && key(o.prompt) == key(p.prompt); })) out.push_back(p);
  };
  for (const auto& p : running) add(p);
  std::map<std::string, double> on = lineup.shown; // when each queued item goes on, in line order
  for (const auto& i : lineup.line) {
    const double at = std::max(i.hold_until, i.skip_wait || !on.count(i.area) ? now : std::max(now, on[i.area] + min_show));
    on[i.area] = at;
    add({i.area, i.prompt, i.hold_until > now ? "ready" : "ready " + std::to_string((int)std::ceil(at - now)) + "s"});
  }
  for (const auto& p : requests) add({p.area, p.prompt, "waiting"});
  return out;
}

std::vector<std::string> pending_lines(const std::vector<Pending>& rows, size_t cap) {
  std::vector<std::string> lines;
  for (size_t i = 0; i < rows.size() && i < cap; ++i) lines.push_back(rows[i].area + ": " + rows[i].prompt + " - " + rows[i].state);
  if (rows.size() > cap) lines.push_back("+" + std::to_string(rows.size() - cap) + " more");
  return lines;
}

bool fake_moment(const Sim& sim, const std::string& scene) { // the court picture is due: mid-carry, or the denied model in pieces
  for (const auto& a : sim.agents)
    if (scene == "carry" && a.act == Agent::Carry && a.x < a.spot - 220) return true;
  for (const auto& f : sim.fx)
    if (scene == "deny" && f.kind == Fx::Break && f.t > .25f) return true;
  return false;
}

void fake_jobs(Inputs& in, unsigned long long now_ms, const std::string& scene) {
  if (scene == "carry" || scene == "deny") {
    in.jobs = {{"webcam-streamer", "ore-picture", "New streamer picture: a frog knight", false, JobState::Live,
                scene == "carry" ? Hand::In : Hand::Denied}};
    in.cam_x = 1078 - 12, in.cam_y = 462 - 642; // the stream layout's webcam centre less the court's corner (main.cpp)
    return;
  }
  static const char* sample[][2] = {
      {"ore-planner", "Valorant source study A"}, {"ore-picture", "Tetris title screen picture"}, {"ore-planner", "Writing the build brief"},
      {"ore-game-programmer", "Coding the grapple hook"}, {"ore-modeller", "Stitching animations to models"},
      {"ore-game-programmer", "Fixing bug #3"}, {"ore-builder", "Building streamer: pvstelblu"}, {"ore-planner", "Pre plan for tetris"}};
  const unsigned long long s = now_ms / 1000;
  in.jobs.clear();
  for (int i = 0; i < 8; ++i) {
    const unsigned long long c = s + i * 4, round = c / 48;
    JobRow job{"fake" + std::to_string(i) + "-" + std::to_string(round), sample[i][0], 
               sample[i][1], i == 1};
    job.state = c % 48 < 40 ? JobState::Live : i % 3 == 1 ? JobState::Error : JobState::Ok;
    in.jobs.push_back(job);
  }
  in.judge_task = "Building portal 2 (Worker subscription)", in.phase = Phase::Building, in.waiting = 9, in.making = 2;
}

// ---------- window-free checks (OreEngine --selftest agent-status) ----------

int selftest() {
  bool all = true;
  const auto check = [&](bool ok, const char* what) {
    printf("Agent court: %s: %s\n", what, ok ? "PASS" : "FAIL");
    all &= ok;
  };
  {
    std::vector<std::string> names(std::begin(worker_names), std::end(worker_names));
    names.push_back("King Alden");
    std::sort(names.begin(), names.end());
    check(std::adjacent_find(names.begin(), names.end()) == names.end(), "every court member has a distinct permanent name");
  }
  { // the journal as rows, including the old agent-status case
    const std::string sent = R"({"event":"worker_dispatched","worker":"ore-game-programmer","id":"a","description":"Fixing bug #1"})";
    std::istringstream active(sent);
    auto rows = parse_journal(active);
    bool ok = rows.size() == 1 && rows[0].worker == "ore-game-programmer" && rows[0].description == "Fixing bug #1" && rows[0].state == JobState::Live;
    std::istringstream returned(sent + "\n" + R"({"event":"worker_tool_returned","id":"a"})");
    rows = parse_journal(returned);
    ok &= rows.size() == 1 && rows[0].state == JobState::Ok;
    std::istringstream failed(sent + "\n" + R"({"event":"worker_tool_returned","id":"a","error":true})");
    ok &= parse_journal(failed)[0].state == JobState::Error;
    std::istringstream background(R"({"event":"worker_dispatched","worker":"ore-picture","id":"b","description":"x","background":true})"
                                  "\n" R"({"event":"worker_tool_returned","id":"b"})" "\n"
                                  R"({"event":"task_started","task":"t","tool":"b"})");
    rows = parse_journal(background);
    ok &= rows.size() == 1 && rows[0].state == JobState::Live && rows[0].worker == "ore-picture";
    std::istringstream notified(R"({"event":"worker_dispatched","worker":"ore-picture","id":"b","description":"x","background":true})"
                                "\n" R"({"event":"task_started","task":"t","tool":"b"})" "\n"
                                R"({"event":"task_notification","task":"t","status":"failed"})");
    ok &= parse_journal(notified)[0].state == JobState::Error;
    // the real order (Tetris run, 6 Dec): dispatch, task_started, returned within a second, notification minutes later
    const std::string real = sent + '\n' + R"({"event":"task_started","task":"t","tool":"a"})" + '\n' +
                             R"({"event":"worker_tool_returned","id":"a","error":false})";
    std::istringstream running(real);
    ok &= parse_journal(running)[0].state == JobState::Live;
    std::istringstream done(real + '\n' + R"({"event":"task_notification","task":"t","tool":"a","status":"completed"})");
    ok &= parse_journal(done)[0].state == JobState::Ok;
    check(ok, "journal rows (dispatch, return, error, background, task notification)");
  }
  { // the station table, with real Astra wording
    const struct { const char* text; Phase phase; bool repair; Station want; const char* worker = "ore-modeller"; } cases[] = {
        {"Valorant source study B", Phase::Planning, false, Station::Research},
        {"Game appeal research", Phase::Planning, false, Station::Research},
        {"Pre plan for tetris", Phase::Planning, false, Station::PrePlan},
        {"Independent review of the five made desk jobs", Phase::Building, false, Station::PrePlan},
        {"Writing the build brief", Phase::Planning, false, Station::Planning},
        {"Coding the grapple hook", Phase::Building, false, Station::Coding},
        {"Maker slice A: desk jobs 1-7", Phase::Building, false, Station::Coding},
        {"Stitching animations to models", Phase::Building, false, Station::Stitching},
        {"Integrating the HUD", Phase::Building, false, Station::Stitching},
        {"Fixing bug #1", Phase::Building, false, Station::Bug},
        {"Portal 2 collision repair", Phase::Building, false, Station::Bug},
        {"Anything at all", Phase::Building, true, Station::Bug},
        {"New streamer image", Phase::Idle, false, Station::Streamer},
        {"Building room: a cosy loft", Phase::Idle, false, Station::Room},
        {"Mushroom forest props", Phase::Planning, false, Station::Planning}, // "room" inside a word does not count
        {"Something unknown", Phase::Building, false, Station::Coding},
        {"Something unknown", Phase::Idle, false, Station::Coding},
        {"Fixing bug #1", Phase::Building, true, Station::Draw, "ore-picture"}, // Worker draws, whatever the words say
        {"New streamer picture", Phase::Idle, false, Station::Draw, "ore-picture"},
        {"Valorant source study B", Phase::Planning, false, Station::Draw, "ore-picture"},
        {"Check build readiness", Phase::Building, true, Station::PrePlan, "ore-astra"},
        {"Coding the grapple hook", Phase::Building, false, Station::Coding, "ore-game-programmer"},
        {"Model the room", Phase::Building, false, Station::Room, "ore-local_modeller"},
    };
    bool ok = true;
    for (const auto& c : cases)
      if (station_for(c.worker, c.text, c.phase, c.repair) != c.want) printf("  station mismatch: %s\n", c.text), ok = false;
    check(ok, "station table");
  }
  const auto run = [](Sim& s, Inputs& in, float seconds, auto&& watch) {
    for (float t = 0; t < seconds; t += .05f) s.step(.05f, in), watch(s);
  };
  { // roaming: which stations walk about, and a researcher that does
    bool ok = roams(Station::Research) && roams(Station::PrePlan) && roams(Station::Stitching) && !roams(Station::Planning) &&
              !roams(Station::Coding) && !roams(Station::Bug) && !roams(Station::Streamer) && !roams(Station::Room) && !roams(Station::Draw);
    Sim s;
    Inputs in;
    in.phase = Phase::Planning;
    for (const char* id : {"r1", "r2", "r3"}) in.jobs.push_back({id, "ore-planner", "Tetris source study"});
    in.jobs.push_back({"c1", "ore-game-programmer", "Coding the board"});
    std::vector<float> stops;
    bool sparkle = false, walked = false, coder_still = true, in_zone = true;
    float coder_x = -1;
    run(s, in, 90, [&](const Sim& sim) {
      for (const auto& f : sim.fx) sparkle |= f.kind == Fx::Sparkle;
      for (const auto& a : sim.agents) {
        if (a.act != Agent::Work) continue;
        if (a.station == Station::Coding) coder_still &= coder_x < 0 || a.x == coder_x, coder_x = a.x;
        if (a.job.id != "r1") continue;
        walked |= a.moving;
        in_zone &= a.x > 240 && a.x < .5f * sim.width + 10;
        if (!a.moving && (stops.empty() || std::abs(stops.back() - a.x) > 1)) stops.push_back(a.x);
      }
    });
    float gap = 1e9f; // the three researchers' spots are apart
    for (const auto& a : s.agents)
      for (const auto& o : s.agents)
        if (&a < &o && a.has_job && o.has_job && roams(a.station) && roams(o.station)) gap = std::min(gap, std::abs(a.spot - o.spot));
    ok &= sparkle && walked && coder_still && in_zone && stops.size() >= 4 && gap >= 26;
    if (!ok) printf("  sparkle %d walked %d coder_still %d in_zone %d stops %d gap %.0f\n", sparkle, walked, coder_still, in_zone, (int)stops.size(), gap);
    check(ok, "roaming: researchers wander between spread-out spots and find clues; a coder stays at its desk");
  }
  { // idle: one orange and one blue agent asleep
    Sim s;
    Inputs in;
    run(s, in, 1, [](const Sim&) {});
    bool ok = s.agents.size() == 2 && s.agents[0].codex != s.agents[1].codex;
    for (const auto& a : s.agents) ok &= a.act == Agent::Sleep;
    check(ok, "idle court: two agents asleep");
  }
  for (bool error : {false, true}) {
    Sim s;
    Inputs in;
    in.phase = Phase::Building;
    in.jobs.push_back({"j1", "ore-game-programmer", "Coding the grapple hook"});
    run(s, in, 20, [](const Sim&) {});
    const auto it = std::find_if(s.agents.begin(), s.agents.end(), [](const Agent& a) { return a.has_job; });
    bool ok = it != s.agents.end() && it->codex && it->act == Agent::Work && it->station == Station::Coding &&
              std::abs(it->x - s.station_x(*it)) < 1;
    if (!error) check(ok, "Worker programming job: blue agent works at the type station");
    in.jobs[0].state = error ? JobState::Error : JobState::Ok;
    bool verdict = false, shook = false;
    run(s, in, 30, [&](const Sim& sim) {
      verdict |= sim.judge == (error ? Sim::Deny : Sim::Approve);
      shook |= sim.shake > 0;
    });
    ok = verdict && shook == error;
    for (const auto& a : s.agents) ok &= a.act == Agent::Sleep && !a.has_job;
    check(ok, error ? "job error: deny, shake, back asleep" : "job ok: approve, back asleep");
  }
  { // a Worker job: a blue agent draws at the drawing station, and is judged like the others
    Sim s;
    Inputs in;
    in.jobs.push_back({"c1", "ore-picture", "Coding the grapple hook"});
    run(s, in, 20, [](const Sim&) {});
    const auto it = std::find_if(s.agents.begin(), s.agents.end(), [](const Agent& a) { return a.has_job; });
    bool ok = it != s.agents.end() && it->codex && it->act == Agent::Work && it->station == Station::Draw;
    in.jobs[0].state = JobState::Ok;
    bool approved = false;
    run(s, in, 30, [&](const Sim& sim) { approved |= sim.judge == Sim::Approve; });
    check(ok && approved, "Worker job: blue agent draws, then approved");
  }
  { // 12 jobs: at most 8 agents, the rest wait for a free sprite
    Sim s;
    Inputs in;
    for (int i = 0; i < 12; ++i)
      in.jobs.push_back({"k" + std::to_string(i), i % 3 ? "ore-modeller" : "ore-picture", "Coding part " + std::to_string(i)});
    size_t most = 0;
    run(s, in, 30, [&](const Sim& sim) { most = std::max(most, sim.agents.size()); });
    int working = 0;
    for (const auto& a : s.agents) working += a.has_job;
    check(most <= (size_t)Sim::max_agents && working == Sim::max_agents, "12 jobs: at most 8 agents");
    for (auto& j : in.jobs) j.state = JobState::Ok;
    run(s, in, 90, [](const Sim&) {});
    bool ok = s.agents.size() == 2;
    for (const auto& a : s.agents) ok &= a.act == Agent::Sleep;
    check(ok, "after 12 jobs: extra agents leave, two remain asleep");
  }
  const auto holder = [](const Sim& s) -> const Agent* {
    for (const auto& a : s.agents)
      if (a.has_job) return &a;
    return nullptr;
  };
  { // (a) approved: carried to the throne, waits with no verdict row, and the streamer goes on only when the model lands
    Sim s;
    Inputs in;
    in.cam_x = 1066, in.cam_y = -200;
    in.jobs.push_back({"webcam-streamer", "ore-picture", "New streamer picture"});
    run(s, in, 20, [](const Sim&) {});
    in.jobs[0].hand = Hand::In;
    bool carried = false, judged_early = false;
    run(s, in, 15, [&](const Sim& sim) { for (const auto& a : sim.agents) carried |= a.act == Agent::Carry; });
    run(s, in, 10, [&](const Sim& sim) { judged_early |= sim.judge == Sim::Approve || sim.judge == Sim::Deny; });
    const Agent* a = holder(s);
    const bool waiting = a && a->act == Agent::Wait && std::abs(a->x - THRONE) < 1;
    Lineup line;
    line.offer("streamer", "pvstelblu", "ore", 0, 60);             // what shows now went on at 0 s
    line.offer("streamer", "frog knight", "pvstelblu", 100, 60, true); // the approved one, held for the carry
    in.jobs[0].hand = Hand::Approved, in.jobs[0].state = JobState::Ok;
    float verdict_at = -1, landed_at = -1, went_at = -1;
    for (float t = 0; t < 10; t += .05f) {
      s.step(.05f, in);
      if (verdict_at < 0 && s.judge == Sim::Approve) verdict_at = t;
      for (const auto& id : s.landed)
        if (id == "webcam-streamer") landed_at = t, line.release("streamer", 100 + t);
      if (!line.due(100 + t, 60).empty() && went_at < 0) went_at = t;
    }
    const Agent* after = holder(s);
    const bool ok = carried && !judged_early && waiting && verdict_at >= 0 && landed_at >= verdict_at + FLY - .1f && went_at == landed_at && !after;
    if (!ok) printf("  carried %d judged_early %d waiting %d verdict %.2f landed %.2f went %.2f\n", carried, judged_early, waiting, verdict_at, landed_at, went_at);
    check(ok, "a handed-in model is carried to the throne, waits for Astra, and the approved streamer goes on when it lands");
  }
  { // (a) denied: the model breaks apart, no swap, the worker goes back to modelling; a new hand-in is carried again
    Sim s;
    Inputs in;
    in.jobs.push_back({"webcam-room", "ore-picture", "New room picture"});
    run(s, in, 20, [](const Sim&) {});
    in.jobs[0].hand = Hand::In;
    run(s, in, 15, [](const Sim&) {});
    in.jobs[0].hand = Hand::Denied; // the job stays live: the remake
    bool broke = false, shook = false, landed = false;
    run(s, in, 15, [&](const Sim& sim) {
      for (const auto& f : sim.fx) broke |= f.kind == Fx::Break;
      shook |= sim.shake > 0, landed |= !sim.landed.empty();
    });
    const Agent* a = holder(s);
    const bool back = a && a->act == Agent::Work;
    in.jobs[0].hand = Hand::In;
    bool again = false;
    run(s, in, 5, [&](const Sim& sim) { for (const auto& g : sim.agents) again |= g.act == Agent::Carry; });
    if (!(broke && shook && !landed && back && again)) printf("  broke %d shook %d landed %d back %d again %d\n", broke, shook, landed, back, again);
    check(broke && shook && !landed && back && again, "a denied model breaks apart, nothing swaps, the worker goes back to modelling");
  }
  { // not assessed: no verdict, so no stamp; "?" over the throne, the model waits there, and goes home when the job ends
    Sim s;
    Inputs in;
    in.jobs.push_back({"webcam-streamer", "ore-picture", "New streamer picture"});
    run(s, in, 20, [](const Sim&) {});
    in.jobs[0].hand = Hand::In;
    run(s, in, 15, [](const Sim&) {});
    in.jobs[0].hand = Hand::NotAssessed;
    bool asked = false, stamped = false, waited = true;
    run(s, in, 6, [&](const Sim& sim) {
      for (const auto& f : sim.fx) asked |= f.kind == Fx::Score && f.id == "?", stamped |= f.kind == Fx::Stamp || f.kind == Fx::Cross;
      const Agent* a = holder(sim);
      waited &= a && a->act == Agent::Wait;
    });
    in.jobs[0].state = JobState::Error;
    run(s, in, 10, [&](const Sim& sim) { for (const auto& f : sim.fx) stamped |= f.kind == Fx::Stamp || f.kind == Fx::Cross; });
    const bool home = !holder(s);
    // a denied one shows Astra's score over the throne
    Sim d;
    Inputs din;
    din.jobs.push_back({"webcam-room", "ore-picture", "New room picture"});
    run(d, din, 20, [](const Sim&) {});
    din.jobs[0].hand = Hand::In;
    run(d, din, 15, [](const Sim&) {});
    din.jobs[0].hand = Hand::Denied, din.jobs[0].score = 6;
    bool six = false;
    run(d, din, 5, [&](const Sim& sim) { for (const auto& f : sim.fx) six |= f.kind == Fx::Score && f.id == "6/10"; });
    if (!(asked && !stamped && waited && home && six)) printf("  asked %d stamped %d waited %d home %d six %d\n", asked, stamped, waited, home, six);
    check(asked && !stamped && waited && home && six, "not assessed: \"?\" over the throne, no stamp, the model waits, then home; a denied one shows 6/10");
  }
  { // (b) the pending list: running, then ready with its countdown, then waiting; one entry each; capped; empty draws nothing
    Lineup line;
    line.offer("streamer", "ore", "", 0, 60);
    line.offer("streamer", "Pvstelblu", "ore", 5, 60);
    auto rows = pending({{"room", "neon loft", "picture"}}, line, 10, 60, {{"streamer", "pvstelblu  ", "waiting"}, {"room", "Cosy Den", "waiting"}});
    auto lines = pending_lines(rows);
    bool ok = lines.size() == 3 && lines[0] == "room: neon loft - picture" && lines[1] == "streamer: Pvstelblu - ready 50s" &&
              lines[2] == "room: Cosy Den - waiting";
    std::vector<Pending> many;
    for (int i = 0; i < 12; ++i) many.push_back({"room", "room " + std::to_string(i), "waiting"});
    const auto capped = pending_lines(many);
    ok &= capped.size() == 9 && capped.back() == "+4 more" && pending_lines({}).empty();
    if (!ok) for (const auto& l : lines) printf("  %s\n", l.c_str());
    check(ok, "pending list: order, states, one entry per prompt, 8 lines and +N more, nothing when empty");
  }
  { // (c) the one-minute line: two ready streamers 5 s apart go on at 60 s and 120 s; rooms apart; a duplicate is one entry
    Lineup line;
    bool ok = line.offer("streamer", "a", "ore", 0, 60);   // the first since start-up goes on at once
    ok &= !line.offer("streamer", "b", "a", 5, 60) && !line.offer("streamer", "c", "a", 10, 60) && !line.offer("streamer", "B", "a", 11, 60);
    ok &= line.line.size() == 2 && line.offer("room", "den", "loft", 6, 60); // rooms have their own line
    ok &= line.due(59.9, 60).empty();
    auto b = line.due(60, 60);
    ok &= b.size() == 1 && b[0].prompt == "b" && line.due(119.9, 60).empty();
    auto c = line.due(120, 60);
    ok &= c.size() == 1 && c[0].prompt == "c" && line.offer("streamer", "c", "c", 121, 60); // a refresh of what shows: no wait
    check(ok, "one-minute line: ready streamers go on 60 s apart, rooms apart, a duplicate is one entry, a refresh does not wait");
  }
  return all ? 0 : 1;
}

} // namespace court
