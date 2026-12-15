#pragma once
// The agent court: the strip under the game view where Judge (the judge) hands jobs to sleeping worker sprites,
// they walk to a work station, work, come back and are approved or denied. The sim is a plain struct stepped by
// step(dt, inputs) so it is checked without a window (selftest()); draw() only reads it.
#include <istream>
#include <map>
#include <string>
#include <vector>

struct ImDrawList;
struct ImFont;

namespace court {

enum class JobState { Live, Ok, Error };
enum class Hand { None, In, Approved, Denied, NotAssessed }; // a streamer/room model handed in, then Judge's verdict (or none)
struct JobRow {
  std::string id, worker, description;
  bool background = false;
  JobState state = JobState::Live;
  Hand hand = Hand::None;
  int score = -1; // Judge's score out of 10 with the verdict; -1 none
};
// Judge's events journal (worker_dispatched, worker_tool_returned, task_started, task_notification) as one row per job.
std::vector<JobRow> parse_journal(std::istream& journal);

enum class Station { Research, PrePlan, Planning, Coding, Stitching, Bug, Streamer, Room, Draw }; // Draw: Worker only
enum class Phase { Idle, Planning, Building };
bool is_worker(const std::string& worker);
Station station_for(const std::string& worker, const std::string& description, Phase phase, bool repair);
// A standing animation whose prop is in the agent's hands (magnifier, clipboard, hologram) lets the agent walk about
// while it works; one tied to furniture or the floor (desk, paper stack, easel, mannequin, house, bugs) stays put.
bool roams(Station station);

struct Inputs {
  std::string judge_task;            // Judge's coordinator task and phase, for the judge's tooltip
  Phase phase = Phase::Idle;
  bool repair = false, parts = false; // a bug repair session; the background parts coordinator
  int waiting = 0, making = 0;       // library/work/in and /taken, without whole-title jobs
  bool tried = false;                // Judge's parts run already looked at the waiting ones and kept them pending
  std::vector<JobRow> jobs;          // live and finished jobs; a held job missing from here finished fine
  float cam_x = 0, cam_y = 0;        // the webcam's centre from the strip's top left: where an approved model flies
};

struct Agent {
  enum Act { Sleep, Called, Toss, Wake, Out, Work, Back, Queue, Verdict, Home, Carry, Wait } act = Sleep; // Carry: a model to the throne; Wait: for Judge's verdict
  bool codex = false, has_job = false, done = false, ok = true, from_pile = false;
  int slot = 0, order = 0; // sleeping spot; finish order for the queue in front of the throne
  float x = 0, t = 0, face = 1, walk = 0;
  float spot = 0, stop = 0;          // Work: the spot it works at (a roamer's next one); how long this stop lasts
  bool moving = false, find = false; // a roamer walking to its next spot; this stop ends with a find (clue, tick)
  JobRow job;
  Station station = Station::Coding;
  Hand seen = Hand::None, verdict = Hand::None; // the job's hand-in state last acted on; a verdict still to play
  bool remake = false;                          // denied: back to the station after the verdict
};
struct Fx {
  enum Kind { Scroll, Stamp, Cross, Confetti, Puff, Dust, Sparkle, Tick, Fly, Break, Score } kind;
  float x, y, x2, y2, t, life;
  std::string id; // Fly: the job whose approved model lands on the webcam when it ends; Score: the text ("8/10", "?")
};

struct Sim {
  static constexpr int max_agents = 8;
  std::vector<Agent> agents;
  std::vector<Fx> fx;
  enum JudgeRow { Idle, Approve, Deny, HandOut } judge = Idle;
  float judge_t = 0, judge_left = 0, shake = 0, time = 0, width = 846;
  int finished = 0;
  std::vector<std::string> landed; // jobs whose approved model reached the webcam in the last step: the swap happens now
  void step(float dt, const Inputs& in);
  float station_x(const Agent& a) const;
  unsigned seed = 2463534242u;
private:
  float rnd();                       // 0..1, the sim's own so a run repeats
  float pick_spot(const Agent& a);   // a random free spot: anywhere on the roaming floor, or near the fixed station
  Agent& add(bool codex);
};

struct Sheets { unsigned claude = 0, codex = 0, judge = 0, props = 0; };
void draw(ImDrawList* dl, float x, float y, float w, float h, const Sim& sim, const Inputs& in, const Sheets& sheets);

// ORE_COURT_FAKE=1: replaces in.jobs with a cycling sample of jobs at every station, for screenshots.
// ORE_COURT_FAKE=carry / deny: one streamer job handed in (denied); fake_moment() says when the picture is due.
void fake_jobs(Inputs& in, unsigned long long now_ms, const std::string& scene = "");
bool fake_moment(const Sim& sim, const std::string& scene);

// The screen line (owner, 8 Dec 2026): a streamer or room put on screen stays min_show seconds; one ready sooner waits
// first in, first out, per area. A refresh of what is showing, and the first change after start-up, do not wait.
struct Lineup {
  struct Item { std::string area, prompt; double hold_until = 0; bool skip_wait = false; }; // hold: the court's carry
  std::vector<Item> line;
  std::map<std::string, double> shown; // area -> when its current one went on
  bool offer(const std::string& area, const std::string& prompt, const std::string& current, double now, double min_show, bool hold = false);
  std::vector<Item> due(double now, double min_show); // what goes on now (at most one per area)
  void release(const std::string& area, double now);  // the approved model landed: its held item may go
};
struct Pending { std::string area, prompt, state; };
// Not on screen yet: running jobs first, then the ready line (with its countdown), then requests.json; one entry each.
std::vector<Pending> pending(const std::vector<Pending>& running, const Lineup& lineup, double now, double min_show,
                             const std::vector<Pending>& requests);
std::vector<std::string> pending_lines(const std::vector<Pending>& rows, size_t cap = 8); // empty list: no lines

int selftest(); // window-free: prints PASS/FAIL lines, 0 when all pass

} // namespace court
