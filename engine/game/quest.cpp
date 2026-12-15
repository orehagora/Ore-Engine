// Base quest_mission_engine (quest.h says what a record turns on). Behaviour here, numbers and names in the record.
#include "quest.h"
#include "combat.h"
#include "game.h"
#include "units/failure_policy.h"
#include "log.h"
#include "map.h"
#include "pack.h"
#include "pieces.h"
#include "progress.h"
#include "triggers.h"
#include "ui_kit.h"
#include "units/secrets.h"
#include <SDL3/SDL_keyboard.h>
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;

glm::mat4 camera(const Game& g); // main.cpp
static json list(const json& j) { return j.is_array() ? j : j.is_null() ? json::array() : json::array({j}); }
static bool none(glm::vec3 v) { return v.x >= INF; }
static std::string qid(const json& q, size_t i) { return q.value("id", "quest " + std::to_string(i + 1)); }
static const json& stages(const json& q) { static const json empty = json::array(); return q.contains("stages") && q["stages"].is_array() ? q["stages"] : empty; }
static int stage_at(const json& q, const json& id) { // a stage by its id (or its number)
  if (id.is_number()) return id.get<int>();
  for (size_t k = 0; k < stages(q).size(); k++)
    if (id.is_string() && stages(q)[k].value("id", "") == id.get<std::string>()) return (int)k;
  return -1;
}
static double killed(const Game& g, const std::string& kind) { // creatures killed in the walking sim's combat (all kinds: "")
  if (!g.arena) return 0;
  double n = 0;
  for (auto& [k, v] : g.arena->stats["killed"].items()) n += (kind.empty() || k == kind) && v.is_number() ? v.get<double>() : 0;
  return n;
}
static double hurt(const Game& g) { return g.arena ? g.arena->stats.value("hurt", 0.0) : 0; }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static bool talks(const Game& g) { return g.rec.contains("dialogue") || g.rec.contains("talk"); } // a dialogue base says "talk" itself

// ---------- what a quest is doing ----------
static json& state_of(QuestState& Q, const std::string& id) { return Q.st[id]; }
static std::string state(const QuestState& Q, const std::string& id) { // "" for a quest id the record does not have
  auto it = Q.st.find(id);
  return it != Q.st.end() && it->is_object() ? it->value("state", "") : "";
}

static void enter(Game& g, size_t qi, int k);
static void complete(Game& g, size_t qi);
static void says(UiPanel& p) { // while the panel shows, the auto-player's plan line says what it will press
  p.refresh = [was = p.refresh](Game& g, UiPanel& p) {
    if (was) was(g, p);
    std::string why;
    if (g.ai && g.ui && p.bot) p.bot(g, why), g.ui->why = why;
  };
}

static void activate(Game& g, size_t qi) {
  QuestState& Q = *g.quest;
  const json& q = Q.list[qi];
  json& s = state_of(Q, qid(q, qi));
  s["state"] = "active", s["t"] = 0.0, s["kills"] = killed(g, ""), s["hurt"] = hurt(g), s["died"] = false;
  g.happened("quest_start", qid(q, qi));
  if (stages(q).empty()) complete(g, qi);
  else enter(g, qi, 0);
}

static void enter(Game& g, size_t qi, int k) {
  QuestState& Q = *g.quest;
  const json& q = Q.list[qi];
  std::string id = qid(q, qi);
  json obj = json::array();
  const json& st = stages(q)[k];
  for (auto& o : st.value("objectives", json::array())) obj.push_back({{"n", 0.0}, {"base", o.contains("defeat") ? killed(g, o["defeat"].get<std::string>()) : 0.0}, {"done", false}});
  json& s = state_of(Q, id);
  s["stage"] = k, s["st"] = 0.0, s["obj"] = obj, s["next"] = nullptr, s["died"] = false;
  g.happened("stage", id + "/" + st.value("id", std::to_string(k + 1)));
  if (!st.contains("choice")) return;
  const json& c = st["choice"]; // a choice: one panel, the option picked branches the quest
  UiPanel p;
  p.title = q.value("name", to_upper(id)), p.text = c.value("text", "");
  for (auto& o : c.value("options", json::array())) { Ui::MenuItem m; m.text = o.value("text", "OK"); p.items.push_back(m); }
  p.pick = [qi, k](Game& g, int i) {
    Ui::close(g);
    if (!g.quest || qi >= g.quest->list.size()) return;
    json o = stages(g.quest->list[qi])[k]["choice"]["options"][i];
    json& s = state_of(*g.quest, qid(g.quest->list[qi], qi));
    s["next"] = o.value("next", json()), s["chose"] = true;
    g.happened("choice", o.value("id", o.value("text", "")));
    Trig::run_steps(g, o.value("do", json()));
  };
  p.bot = [qi, k](Game& g, std::string& why) {
    json os = stages(g.quest->list[qi])[k]["choice"]["options"];
    int pick = 0;
    for (int i = 0; i < (int)os.size(); i++)
      if (os[i].value("bot", false)) pick = i;
    why = "choose " + os[pick].value("text", "OK") + " (the quest's choice)";
    return pick;
  };
  says(p);
  Ui::open(g, std::move(p));
}

static std::string clock_text(double s) {
  char t[32];
  snprintf(t, sizeof t, "%d:%02d", (int)s / 60, (int)s % 60);
  return t;
}

static void results(Game& g, size_t qi, bool won) { // a mission's end: the numbers, the grade; CONTINUE (or RETRY) goes on
  QuestState& Q = *g.quest;
  const json& q = Q.list[qi], m = q["mission"];
  json& s = state_of(Q, qid(q, qi));
  double t = s.value("t", 0.0), kills = killed(g, "") - s.value("kills", 0.0), dmg = hurt(g) - s.value("hurt", 0.0);
  const auto secrets = m.contains("secrets") ? Secrets::count(g, m["secrets"]) : Secrets::count(g);
  std::string grade = m.value("else", "C");
  for (auto& r : m.value("grade", json::array()))
    if (t <= r.value("time", 1e9) && kills >= r.value("kills", 0.0) && dmg <= r.value("hurt", 1e9) && secrets.found >= r.value("secrets", 0.0)) { grade = r.value("grade", "?"); break; }
  UiPanel p;
  p.title = won ? "MISSION COMPLETE" : "MISSION FAILED";
  p.text = q.value("name", "") + "\nTIME " + clock_text(t) + "\nKILLS " + std::to_string((int)kills) + "\nDAMAGE TAKEN " + std::to_string((int)dmg) +
           (m.contains("secrets") || secrets.total ? "\nSECRETS " + std::to_string(secrets.found) + "/" + std::to_string(secrets.total) : "") + (won ? "\nGRADE " + grade : "");
  const auto reward = q.value("reward", json::object());
  json data = {{"time", t}, {"kills", kills}, {"damage_taken", dmg}, {"secrets", secrets.found}};
  if (won) data["grade"] = grade, data["xp"] = reward.value("xp", 0), data["reward"] = reward.value("money", 0);
  const std::string summary = Ui::result_lines(g, "mission", data);
  if (!summary.empty()) p.text = q.value("name", "") + "\n" + summary;
  Ui::MenuItem item;
  item.text = won ? "CONTINUE" : "RETRY";
  p.items.push_back(item);
  if (won) s["grade"] = grade, g.happened("grade", grade);
  p.pick = [qi, won](Game& g, int) {
    Ui::close(g);
    if (!g.quest || qi >= g.quest->list.size()) return;
    if (won) {
      const auto& mission = g.quest->list[qi];
      g.happened("mission_return", qid(mission, qi));
      Trig::run_steps(g, mission.value("do", json()));
    } else activate(g, qi);
  };
  p.bot = [won](Game&, std::string& why) { return why = won ? "read the results and go on" : "try the mission again", 0; };
  says(p);
  Ui::open(g, std::move(p));
}

static void complete(Game& g, size_t qi) {
  QuestState& Q = *g.quest;
  const json& q = Q.list[qi];
  std::string id = qid(q, qi);
  state_of(Q, id)["state"] = "done";
  json r = q.value("reward", json::object());
  if (g.pack && r.value("money", 0) > 0) g.pack->add("money", r["money"].get<int>());
  json items = r.value("items", json::object()); // kept: a temporary's items() would dangle
  for (auto& [item, n] : items.items())
    if (g.pack && g.pack->add(item, n.get<int>()) == 0) g.happened("got", item);
    else if (!g.pack) log_line("quests: reward item '%s' needs the record's \"pack\"", item.c_str());
  if (int xp = r.value("xp", 0); xp > 0) {
    g.happened("xp", std::to_string(xp));
    if (g.ui && g.ui->vars.contains("xp")) Ui::set(g, "xp", Ui::value(g, "xp") + xp);
  }
  Trig::set_flag(g, "quest_" + id), Pieces::set_flag(g, "quest_" + id); // one store with "saves", else each base's own
  if (!q.contains("mission")) g.hud = "QUEST COMPLETE\n" + q.value("name", to_upper(id)), g.hud_t = 2.5f; // a mission's results screen says it
  g.sfx("level_clear");
  g.happened("quest", id);
  if (q.contains("mission") && q["mission"].value("results", true)) results(g, qi, true);
  else Trig::run_steps(g, q.value("do", json()));
}

static void fail(Game& g, size_t qi, const std::string& why) {
  QuestState& Q = *g.quest;
  const json& q = Q.list[qi];
  std::string id = qid(q, qi);
  state_of(Q, id)["state"] = q.value("retry", false) ? "open" : "failed";
  g.hud = "QUEST FAILED\n" + why, g.hud_t = 2.5f, g.sfx("game_over");
  g.happened("quest_failed", id);
  Trig::run_steps(g, q.value("fail_do", json()));
  if (q.contains("mission")) results(g, qi, false);
}

// ---------- objectives ----------
// How far an objective has come (done at its "n", default 1). Events are counted by the listener (setup).
static double have(Game& g, const json& o, json& os, double st, size_t slot, float dt) {
  if (o.contains("talk") && !talks(g) && o.contains("at") && os["n"].get<double>() == 0 && flat(g.player.position, v3(o["at"])) < o.value("r", 2.5f))
    g.happened("talk", o["talk"].get<std::string>()); // no dialogue base: walking up to them is the talk
  if (o.contains("event") || o.contains("boss") || o.contains("talk")) return os["n"];
  if (o.contains("defeat")) return killed(g, o["defeat"].get<std::string>()) - os["base"].get<double>();
  if (o.contains("have")) return Ui::value(g, "item:" + o["have"].get<std::string>());
  if (o.contains("survive")) return st >= o["survive"].get<double>() ? 1 : 0;
  return Trig::test(g, o, slot, dt) ? 1 : 0; // the trigger table's own: enter, look, timer, flag, not, counter
}
static double need(const json& o) { return o.contains("survive") ? 1 : o.value("n", 1.0); }

static bool starts(Game& g, const json& q, size_t qi, float dt) {
  for (auto& c : list(q.value("start", json()))) {
    if (c.contains("talk")) {
      if (!talks(g) && c.contains("at") && flat(g.player.position, v3(c["at"])) < c.value("r", 2.5f)) { g.happened("talk", c["talk"].get<std::string>()); continue; }
      if (!Trig::test(g, {{"event", "talk"}, {"what", c["talk"]}}, qi * 32 + 31, dt)) return false;
    } else if (!Trig::test(g, c, qi * 32 + 31, dt)) return false;
  }
  return true;
}

void Quest::setup(Game& g) {
  g.quest = nullptr;
  // shortcut: walking sim only (the trigger table it is built on is off in the block sandbox); upgrade with that table
  if (g.box || !g.rec.contains("quests") || !g.rec["quests"].is_array()) return;
  auto Q = std::make_shared<QuestState>();
  g.quest = Q;
  Q->list = g.rec["quests"], Q->hud = g.rec.value("quest_hud", json::object());
  g.happened.add("quests", [wp = std::weak_ptr<QuestState>(Q)](const std::string& e, const std::string& w) { // counts only: nothing runs inside an event
    auto Q = wp.lock();
    if (!Q) return;
    for (size_t i = 0; i < Q->list.size(); i++) {
      if (state(*Q, qid(Q->list[i], i)) != "active") continue;
      json& s = Q->st[qid(Q->list[i], i)];
      if (!s.contains("obj")) continue;
      if (e == "died") s["died"] = true;
      const json& os = stages(Q->list[i])[s["stage"].get<int>()].value("objectives", json::array());
      for (size_t k = 0; k < os.size() && k < s["obj"].size(); k++) {
        const json& o = os[k];
        std::string want = o.contains("event") ? o.value("event", "") : o.contains("boss") ? "boss_down" : o.contains("talk") ? "talk" : "";
        std::string what = o.contains("event") ? o.value("what", "") : o.contains("boss") ? o.value("boss", "") : o.value("talk", "");
        if (!want.empty() && e == want && (what.empty() || what == w)) s["obj"][k]["n"] = s["obj"][k]["n"].get<double>() + 1;
      }
    }
  });
}

void Quest::start(Game& g) {
  if (!g.quest) return;
  g.quest->st = json::object(), g.quest->why = "";
  g.quest->tracked.clear();
  for (size_t i = 0; i < g.quest->list.size(); i++) g.quest->st[qid(g.quest->list[i], i)] = {{"state", "locked"}};
}

void Quest::begin(Game& g, const std::string& id) {
  if (!g.quest) return;
  for (size_t i = 0; i < g.quest->list.size(); i++) {
    const json& q = g.quest->list[i];
    if (qid(q, i) != id) continue;
    if (std::string st = state(*g.quest, id); st != "open" && st != "locked") return;
    for (auto& n : q.value("needs", json::array()))
      if (state(*g.quest, n.get<std::string>()) != "done") return log_line("quests: '%s' waits for '%s'", id.c_str(), n.get<std::string>().c_str());
    if (!q.contains("mission") || !q["mission"].contains("briefing")) return activate(g, i);
    g.quest->st[id]["state"] = "brief"; // a mission's briefing first: START begins it
    UiPanel p;
    p.title = q.value("name", to_upper(id)), p.text = q["mission"]["briefing"].get<std::string>();
    for (auto& s : stages(q))
      for (auto& o : s.value("objectives", json::array()))
        if (!o.value("fail", false)) p.text += "\n- " + o.value("text", "") + (o.value("optional", false) ? " (OPTIONAL)" : "");
    Ui::MenuItem m;
    m.text = "START";
    p.items.push_back(m);
    p.pick = [i](Game& g, int) { Ui::close(g); if (g.quest) activate(g, i); };
    p.bot = [](Game&, std::string& why) { return why = "read the briefing, then start the mission", 0; };
    says(p);
    return Ui::open(g, std::move(p));
  }
}

static void open_log(Game& g);

void Quest::tick(Game& g, float dt) {
  if (!g.quest || g.state != "play") return;
  QuestState& Q = *g.quest;
  bool k = !g.ai && g.rec.value("quest_log", json(true)) != false && g.held("quest_log"); // the key table (game.h; the record's "keys" moves it)
  if (k && !Q.log_key) {
    bool shown = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "QUEST LOG";
    if (shown) Ui::close(g);
    else if (!g.ui || g.ui->panels.empty()) open_log(g);
  }
  Q.log_key = k;
  for (size_t i = 0; i < Q.list.size(); i++) {
    const json& q = Q.list[i];
    std::string id = qid(q, i);
    json& s = Q.st[id];
    std::string st = s.value("state", "locked");
    if (st == "locked") {
      bool ready = true;
      for (auto& n : q.value("needs", json::array())) ready = ready && state(Q, n.get<std::string>()) == "done";
      if (ready) s["state"] = st = "open";
    }
    bool panel = g.ui && !g.ui->panels.empty();
    if (st == "brief" && !panel) s["state"] = st = "open"; // its briefing was lost (a live rebuild): shown again
    if (st == "open" && starts(g, q, i, dt)) { Quest::begin(g, id); continue; }
    if (st != "active") continue;
    if (stages(q)[s["stage"].get<int>()].contains("choice") && !s.value("chose", false) && !panel) { enter(g, i, s["stage"].get<int>()); continue; } // its choice lost: asked again
    s["t"] = s["t"].get<double>() + dt, s["st"] = s["st"].get<double>() + dt;
    int k = s["stage"];
    const json& stage = stages(q)[k];
    const json& os = stage.value("objectives", json::array());
    const bool can_fail = Failure::objectives(g.rec);
    bool all = true, one = false, survive = false, failed = false;
    for (size_t j = 0; j < os.size() && !failed; j++) {
      const json& o = os[j];
      if (!can_fail && o.value("fail", false)) continue;
      bool req = !o.value("optional", false) && !o.value("fail", false);
      survive = survive || (o.contains("survive") && !s["obj"][j]["done"].get<bool>());
      if (!s["obj"][j]["done"].get<bool>()) {
        if (have(g, o, s["obj"][j], s["st"].get<double>(), i * 32 + j, dt) < need(o)) { all = all && !req; continue; }
        if (o.value("fail", false)) { fail(g, i, o.value("text", "")), failed = true; break; }
        s["obj"][j]["done"] = true, g.happened("objective", id + "/" + std::to_string(j + 1));
        if (o.contains("next")) s["next"] = o["next"];
      }
      one = one || req;
    }
    if (failed) continue;
    if (can_fail && s["died"].get<bool>() && (survive || q.value("fail_on_death", false))) { fail(g, i, "YOU DIED"); continue; }
    if (can_fail && stage.contains("time") && s["st"].get<double>() > stage["time"].get<double>() && !all) { fail(g, i, "OUT OF TIME"); continue; }
    if (stage.contains("choice") ? !s.value("chose", false) : !(stage.value("any", false) ? one : all)) continue;
    s.erase("chose");
    Trig::run_steps(g, stage.value("do", json()));
    json to = !s["next"].is_null() ? s["next"] : stage.value("next", json(k + 1));
    int n = to.is_string() && to.get<std::string>() == "done" ? -1 : stage_at(q, to);
    if (n < 0 || n >= (int)stages(q).size()) complete(g, i);
    else enter(g, i, n);
  }
}

// ---------- the quest log: one order for the screen, the tracker and the auto-player ----------
std::vector<std::string> Quest::log(const Game& g) {
  std::vector<std::string> out;
  if (!g.quest) return out;
  const QuestState& Q = *g.quest;
  for (const char* want : {"active", "brief", "open", "done", "failed"})
    for (int main = 1; main >= 0; main--)
      for (size_t i = 0; i < Q.list.size(); i++) {
        std::string id = qid(Q.list[i], i);
        if (Q.st.contains(id) && Q.st[id].value("state", "") == want && Q.list[i].value("main", false) == (bool)main) out.push_back(id);
      }
  if (!Q.tracked.empty() && state(Q, Q.tracked) == "active")
    if (auto selected = std::find(out.begin(), out.end(), Q.tracked); selected != out.end())
      std::rotate(out.begin(), selected, selected + 1);
  return out;
}

static size_t index_of(const Game& g, const std::string& id) {
  for (size_t i = 0; i < g.quest->list.size(); i++)
    if (qid(g.quest->list[i], i) == id) return i;
  return 0;
}

// The current objective of the quest the log puts first (j: its number; -1 none), and where it is.
static int current(const Game& g, const std::string& id, glm::vec3& at) {
  at = glm::vec3(INF);
  const json& q = g.quest->list[index_of(g, id)];
  const json& s = g.quest->st[id];
  if (s.value("state", "") != "active") return -1;
  const json& os = stages(q)[s["stage"].get<int>()].value("objectives", json::array());
  int pick = -1;
  for (int pass = 0; pass < 2 && pick < 0; pass++) // the required ones first, then the optional ones
    for (size_t j = 0; j < os.size() && pick < 0; j++)
      if (!s["obj"][j]["done"].get<bool>() && !os[j].value("fail", false) && os[j].value("optional", false) == (pass == 1)) pick = (int)j;
  if (pick < 0) return -1;
  const json& o = os[pick];
  if (o.contains("at")) at = v3(o["at"]);
  else if (o.contains("enter") || o.contains("look")) at = v3(o.contains("enter") ? o["enter"] : o["look"]);
  else if (o.contains("defeat") && g.arena) {
    float best = 1e9f;
    for (auto& c : g.arena->mobs.live)
      if (c && c->name == o["defeat"].get<std::string>() && c->mode != "dead" && glm::distance(c->p, g.player.position) < best) best = glm::distance(c->p, g.player.position), at = c->p;
  }
  return pick;
}

static std::string objective_line(const Game& g, const std::string& id, int j) {
  const json& q = g.quest->list[index_of(g, id)];
  const json& s = g.quest->st[id];
  const json& o = stages(q)[s["stage"].get<int>()]["objectives"][j];
  double n = need(o), h = o.contains("survive") ? s["st"].get<double>() : s["obj"][j]["done"].get<bool>() ? n : 0;
  if (o.contains("event") || o.contains("boss") || o.contains("talk")) h = s["obj"][j]["n"];
  if (o.contains("defeat")) h = killed(g, o["defeat"].get<std::string>()) - s["obj"][j]["base"].get<double>();
  if (o.contains("have")) h = Ui::value(g, "item:" + o["have"].get<std::string>());
  std::string t = o.value("text", "OBJECTIVE");
  if (o.contains("survive")) return t + " " + clock_text(std::max(0.0, o["survive"].get<double>() - h));
  return n > 1 ? t + " " + std::to_string((int)std::min(h, n)) + "/" + std::to_string((int)n) : t;
}

static void open_log(Game& g) {
  UiPanel p;
  p.title = "QUEST LOG";
  p.refresh = [](Game& g, UiPanel& p) {
    if (!g.quest) return;
    p.items.clear();
    std::vector<std::string> ids = Quest::log(g);
    for (auto& id : ids) {
      const json& q = g.quest->list[index_of(g, id)];
      std::string st = g.quest->st[id].value("state", "");
      Ui::MenuItem m;
      m.text = q.value("name", to_upper(id));
      m.right = std::string(q.value("main", false) ? "MAIN" : "SIDE") + (st == "active" || st == "brief" ? "" : " " + to_upper(st == "open" ? std::string("new") : st));
      if (st == "active" && id == g.quest->tracked) m.right += " TRACKED";
      p.items.push_back(m);
    }
    Ui::MenuItem close;
    close.text = "CLOSE";
    p.items.push_back(close);
    std::string id = p.sel < (int)ids.size() ? ids[p.sel] : ids.empty() ? "" : ids[0]; // the picked quest's stage and objectives
    p.text = "";
    if (id.empty() || g.quest->st[id].value("state", "") != "active") return;
    const json& q = g.quest->list[index_of(g, id)];
    const json& s = g.quest->st[id];
    p.text = stages(q)[s["stage"].get<int>()].value("text", "");
    const json& os = stages(q)[s["stage"].get<int>()].value("objectives", json::array());
    for (size_t j = 0; j < os.size(); j++)
      if (!os[j].value("fail", false)) p.text += std::string("\n") + (s["obj"][j]["done"].get<bool>() ? "[X] " : "[ ] ") + objective_line(g, id, (int)j) + (os[j].value("optional", false) ? " (OPTIONAL)" : "");
  };
  p.pick = [](Game& g, int i) {
    if (!g.quest || !g.ui || g.ui->panels.empty() || i < 0) return;
    const auto ids = Quest::log(g);
    if (i >= (int)ids.size()) return Ui::close(g);
    if (state(*g.quest, ids[i]) != "active") return;
    g.quest->tracked = ids[i];
    g.ui->panels.back().sel = 0;
  };
  p.bot = [](Game& g, std::string& why) { return why = "read the quest log, then close it", (int)g.ui->panels.back().items.size() - 1; };
  p.refresh(g, p);
  says(p);
  Ui::open(g, std::move(p));
}

// ---------- the auto-player ----------
glm::vec3 Quest::aim(Game& g, glm::vec3 goal) {
  if (!g.quest) return goal;
  QuestState& Q = *g.quest;
  for (auto& id : log(g)) {
    glm::vec3 at;
    const json& q = Q.list[index_of(g, id)];
    std::string st = Q.st[id].value("state", "");
    if (st == "active") {
      int j = current(g, id, at);
      bool bot = j >= 0 && stages(q)[Q.st[id]["stage"].get<int>()]["objectives"][j].value("bot", true);
      if (bot && !none(at)) {
        const json& o = stages(q)[Q.st[id]["stage"].get<int>()]["objectives"][j];
        if (o.contains("look") && g.fp && glm::distance(at, g.player.position) < o.value("range", 12.0f) * 0.8f) g._glance = at, g._linger = 0.25f; // stand and look (game.cpp _aim)
        return g.pieces ? Pieces::aim(g, at) : at; // a key or lever on the way first
      }
      return goal; // the leading quest's objective has no place: the game's own errands (triggers, fights) serve it
    }
    if (st == "open")
      for (auto& c : list(q.value("start", json())))
        if (c.contains("at") || c.contains("enter")) return v3(c.contains("at") ? c["at"] : c["enter"]); // walk to its giver
  }
  return goal;
}

std::string Quest::plan(const Game& g, const std::string& now) {
  if (!g.quest) return "";
  const QuestState& Q = *g.quest;
  for (auto& id : log(g)) {
    const json& q = Q.list[index_of(g, id)];
    std::string st = Q.st[id].value("state", ""), name = q.value("name", to_upper(id)), kind = q.value("main", false) ? "main" : "side";
    glm::vec3 at;
    if (st == "open")
      for (auto& c : list(q.value("start", json())))
        if (c.contains("at") || c.contains("enter")) {
          int m = (int)flat(v3(c.contains("at") ? c["at"] : c["enter"]), g.player.position);
          return "Goal: start the " + kind + " quest " + name + " (the quest log's next). Plan: walk to " + (c.contains("talk") ? "talk to " + c["talk"].get<std::string>() : std::string("where it starts")) + ", " + std::to_string(m) + " m; now: " + now + ".";
        }
    if (st != "active") continue;
    int j = current(g, id, at);
    if (j < 0) return "";
    const json& stage = stages(q)[Q.st[id]["stage"].get<int>()];
    const json& o = stage["objectives"][j];
    std::string how = o.contains("talk") ? "talk to " + o["talk"].get<std::string>()
                      : o.contains("defeat") ? "defeat the " + o["defeat"].get<std::string>()
                      : o.contains("boss") ? "defeat " + o["boss"].get<std::string>()
                      : o.contains("have") ? "get " + o["have"].get<std::string>()
                      : o.contains("survive") ? "stay alive"
                      : o.contains("look") ? "look at the spot"
                      : o.contains("enter") ? "walk to the place"
                      : o.contains("event") ? "make '" + o["event"].get<std::string>() + " " + o.value("what", "") + "' happen"
                                            : "do what the objective asks";
    if (!none(at)) how += ", " + std::to_string((int)flat(at, g.player.position)) + " m away";
    char sn[32];
    snprintf(sn, sizeof sn, ", stage %d/%d", Q.st[id]["stage"].get<int>() + 1, (int)stages(q).size());
    return "Goal: " + kind + " quest " + name + sn + ": " + objective_line(g, id, j) + " (the quest log's first). Plan: " + how + "; now: " + now + ".";
  }
  return "";
}

// ---------- the tracker and the marker ----------
void Quest::draw(const Game& g, uint8_t* px, int w, int h) {
  if (!g.quest || g.state != "play" || g.pause_on || g.load_visible) return;
  std::vector<std::string> ids = log(g);
  if (ids.empty() || g.quest->st[ids[0]].value("state", "") != "active") return;
  const std::string& id = ids[0];
  const json& q = g.quest->list[index_of(g, id)];
  const json& s = g.quest->st[id];
  const json& stage = stages(q)[s["stage"].get<int>()];
  UiCanvas cv{g, px, w, h, glm::vec2(-1)};
  json at = g.quest->hud.value("at", json{-4, 12});
  float x = at[0].get<float>(), y = at[1].get<float>(), lh = 10;
  bool right = x < 0;
  auto line = [&](const std::string& t, glm::vec4 c) {
    Ui::text(cv, right ? 0 : x, y, t, c, 8, right ? 2 : 0, right ? w + x : 0);
    y += lh;
  };
  line(q.value("name", to_upper(id)), glm::vec4(1, 0.914f, 0.627f, 1));
  if (stage.contains("time")) line("TIME " + clock_text(std::max(0.0, stage["time"].get<double>() - s["st"].get<double>())), glm::vec4(1, 0.5f, 0.4f, 1));
  const json& os = stage.value("objectives", json::array());
  for (size_t j = 0; j < os.size(); j++)
    if (!os[j].value("fail", false)) line((s["obj"][j]["done"].get<bool>() ? "+ " : "- ") + objective_line(g, id, (int)j), s["obj"][j]["done"].get<bool>() ? glm::vec4(0.6f, 0.9f, 0.5f, 1) : glm::vec4(1));
  glm::vec3 p;
  if (!g.quest->hud.value("marker", true) || current(g, id, p) < 0 || none(p)) return;
  glm::mat4 view = glm::inverse(camera(g)), proj = glm::perspective(glm::radians(g.fp ? 70.0f : 50.0f), (float)w / h, 0.2f, 120.0f); // as ui_kit's pops
  glm::vec4 c = proj * view * glm::vec4(p + glm::vec3(0, 1, 0), 1);
  glm::vec2 sp = glm::vec2(c.x, -c.y) / std::max(fabsf(c.w), 1e-3f);
  if (c.w < 0) sp = -sp * 1e3f; // behind: towards the edge it is past
  float m = std::max(fabsf(sp.x), fabsf(sp.y));
  if (m > 0.9f) sp *= 0.9f / m; // held inside the picture's edge
  glm::vec2 at2((sp.x * 0.5f + 0.5f) * w, (sp.y * 0.5f + 0.5f) * h);
  glm::vec4 gold(1, 0.85f, 0.2f, 1);
  Ui::fill(cv, at2.x - 1, at2.y - 4, 3, 9, gold), Ui::fill(cv, at2.x - 4, at2.y - 1, 9, 3, gold), Ui::fill(cv, at2.x - 2, at2.y - 2, 5, 5, gold); // a diamond-ish mark
  std::string d = std::to_string((int)glm::distance(p, g.player.position)) + "M";
  Ui::text(cv, at2.x - Ui::text_w(g, d) / 2, at2.y + 6, d, gold);
}

// ---------- kept by a checkpoint, a save slot and a live rebuild ----------
json Quest::dump(const Game& g) {
  return g.quest ? json{{"st", g.quest->st}, {"tracked", g.quest->tracked}} : json();
}
void Quest::undump(Game& g, const json& j) {
  if (!g.quest || !j.is_object() || !j.contains("st")) return;
  g.quest->st = j["st"];
  g.quest->tracked = j.value("tracked", "");
}
static const bool blips = (Map::blips([](const Game& g, std::vector<Blip>& out) { // the map's minimap, screen and compass show each active quest's objective (map.h)
  if (!g.quest) return;
  for (size_t i = 0; i < g.quest->list.size(); i++) {
    std::string id = qid(g.quest->list[i], i);
    glm::vec3 at;
    if (g.quest->st.contains(id) && current(g, id, at) >= 0 && !none(at)) out.push_back({"objective", at, g.quest->list[i].value("name", id)});
  }
}), true);
static const bool verb = (Ui::verb("quest", [](Game& g, const std::vector<std::string>& w) { if (g.quest && w.size() > 1) Quest::begin(g, w[1]); }), true); // a dialogue line's {"quest": id}
static bool part = Progress::part("quests", [](Game& g) { return Quest::dump(g); }, [](Game& g, const json& j, bool) { Quest::undump(g, j); });
