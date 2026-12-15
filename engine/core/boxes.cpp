#include "boxes.h"
#include "log.h"
#include <windows.h>
#include <cstdlib>
#include <filesystem>
#include <mutex>

namespace Lib {
bool wants_game_draft(const std::string& prompt);
bool save_game_draft(const std::string& prompt, const Json& answer);
}

static const char* TUNE = "res://library/tune.json";
static std::string env(const char* name) {
  const char* v = getenv(name);
  return v ? v : "";
}
static void set_env(const char* name, const char* value) { // both the CRT's copy (getenv) and the one children inherit
  _putenv_s(name, value ? value : "");
  SetEnvironmentVariableA(name, value);
}

std::string Boxes::apply(const std::string& area, const std::string& prompt, bool quiet) {
  if (Lib::norm(prompt) == "") return "empty";
  ULONGLONG t0 = GetTickCount64();
  Json res = Lib::resolve(area, prompt, !keyword);
  std::string st = res["status"];
  if (st == "new") { // unseen: what is on screen and `current` stay; listed once, made by the shell's Refresh route
    Lib::queue_prompt(area, prompt, json_get(res, "steam"));
    if (area == "game") Lib::plan(area, prompt, res); // the title's work/in job: the generation queue's own entry
    status[area] = NEW_SAVED;
    log_line("%s '%s': new prompt, listed for generation", area.c_str(), Lib::norm(prompt).c_str());
    return st;
  }
  status[area] = Lib::status_text(area, res); // the keyword engine says what it built from which words
  if (st == "retired" || st == "ambiguous") return st;
  wanted[area] = Lib::norm(prompt);
  Lib::plan(area, prompt, res); // create the stage-one plan before sending it to Claude
  Json tune = Lib::read(TUNE, Json::object());
  bool agent_game = area == "game" && json_get(tune, "auto_generation") == true;
  if (area == "game" && !agent_game && json_get(tune, "claude_game_plans") == true) {
    if (!quiet && st != "exact" && Lib::wants_game_draft(prompt) &&
        (env("ANTHROPIC_API_KEY") != "" || env("CLAUDE_ASK_FAKE") != ""))
      _ask_claude("game_plan", prompt);
  } else if (!agent_game && Lib::would_ask(area, prompt, res)) {
    _ask_claude(area, prompt);
  }
  if (res["rec"].empty()) return st;
  if (st != "closest") Lib::set_current(area, prompt);
  if (show) status[area] += show(area, res["rec"]);
  log_line("%s '%s': %s, built in %llu ms", area.c_str(), Lib::norm(prompt).c_str(), st.c_str(), GetTickCount64() - t0);
  return st;
}

bool Boxes::ask_on() { return json_get(Lib::read(TUNE, Json::object()), "ask_claude") == true; }

void Boxes::ask_switch(bool on) {
  if (!on) set_env("STREAM_ASK_LIVE", nullptr);
  Json t = Lib::read(TUNE, Json::object());
  t["ask_claude"] = on;
  Lib::write(TUNE, t);
}

bool Boxes::_live() { return ask_on() && live; }

bool Boxes::_can_ask() {
  return env("CLAUDE_ASK_FAKE") != "" || (_live() && (env("ANTHROPIC_API_KEY") != "" || Lib::desk_alive()));
}

int run_process(const std::string& cmdline, std::string* out) {
  SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE};
  HANDLE rd, wr;
  if (!CreatePipe(&rd, &wr, &sa, 0)) return -1;
  SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
  STARTUPINFOA si{sizeof si};
  si.dwFlags = STARTF_USESTDHANDLES;
  si.hStdOutput = si.hStdError = wr;
  si.hStdInput = INVALID_HANDLE_VALUE;
  PROCESS_INFORMATION pi;
  std::string cmd = cmdline;
  BOOL ok = CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
  CloseHandle(wr);
  if (!ok) { CloseHandle(rd); return -1; }
  char buf[4096];
  for (DWORD n; ReadFile(rd, buf, sizeof buf, &n, nullptr) && n;)
    if (out) out->append(buf, n);
  CloseHandle(rd);
  WaitForSingleObject(pi.hProcess, INFINITE);
  DWORD code = 1;
  GetExitCodeProcess(pi.hProcess, &code);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  return (int)code;
}

// The Python that can import the anthropic package, found once (the first that can, else plain "python").
std::string claude_python() {
  static std::string py;
  static std::mutex m;
  std::lock_guard lock(m);
  if (py.empty()) {
    py = "python";
    for (const char* cand : {"python", "py -3.13"})
      if (run_process(std::string(cand) + " -c \"import anthropic\"", nullptr) == 0) { py = cand; break; }
  }
  return py;
}

// Quote one argument for the Windows C runtime, including quotes after backslashes.
std::string quote_arg(const std::string& arg) {
  std::string quoted = "\"";
  size_t slashes = 0;
  for (char c : arg) {
    if (c == '\\') {
      ++slashes;
      continue;
    }
    quoted.append(c == '"' ? 2 * slashes + 1 : slashes, '\\');
    quoted += c;
    slashes = 0;
  }
  quoted.append(2 * slashes, '\\');
  return quoted + '"';
}

std::shared_ptr<Boxes::Ask> Boxes::start_ask(const std::string& area, const std::string& message) {
  auto a = std::make_shared<Ask>();
  std::string args = quote_arg(Lib::path_of("res://tools/claude_ask.py")) + " " + area + " " + quote_arg(message);
  a->thread = std::thread([a, args] {
    a->code = run_process(claude_python() + " " + args, &a->out);
    a->done = true;
  });
  return a;
}

void Boxes::_ask_claude(const std::string& area, const std::string& prompt) {
  const bool plan = area == "game_plan";
  const std::string box = plan ? "game" : area;
  std::string key = area + "|" + Lib::norm(prompt);
  if (asking_.count(key) || (!plan && Lib::no_answer(area, prompt))) return;
  if (!_can_ask()) {
    if (!headless) status[box] += _live() ? "; Claude prompt helper unavailable" : "; using local prompt matching";
    return;
  }
  if (env("CLAUDE_ASK_FAKE") == "") set_env("STREAM_ASK_LIVE", "1");
  auto a = start_ask(area, plan ? Lib::censor(left(prompt, 150)) : Lib::ask_text(area, prompt));
  a->area = area;
  a->prompt = prompt;
  a->api = env("CLAUDE_ASK_FAKE") != "" || env("ANTHROPIC_API_KEY") != "";
  asking_[key] = std::move(a);
  bool desk = env("CLAUDE_ASK_FAKE") == "" && env("ANTHROPIC_API_KEY") == "";
  status[box] += plan ? "; Claude is drafting the game plan..." : desk ? "; Sent to the desk: waiting for an answer..." : "; asking Claude...";
  log_line("asking Claude about %s '%s'", area.c_str(), Lib::norm(prompt).c_str());
}

void Boxes::ask_chat(const std::string& message) {
  if (!live || chat_ || env("ANTHROPIC_API_KEY").empty()) return;
  const uint64_t now = GetTickCount64();
  if ((chat_started_ && now - chat_started_ < 20000) || !ask_on() ||
      json_get(Lib::read(TUNE, Json::object()), "claude_live_chat") != true) return;
  std::string text = Lib::_text(message, 150);
  if (strip_edges(text).empty()) return;
  set_env("STREAM_ASK_LIVE", "1");
  chat_ = start_ask("chat_reply", text);
  chat_started_ = now;
}

std::string Boxes::take_chat_reply() {
  if (!chat_ || !chat_->done) return "";
  auto a = std::move(chat_);
  a->thread.join();
  if (a->code != 0) {
    if (a->code != 4) log_line("Claude chat: %s", left(a->out, 200).c_str());
    return "";
  }
  if (!ask_on() || json_get(Lib::read(TUNE, Json::object()), "claude_live_chat") != true) return "";
  return Lib::_text(json_get(json_parse(a->out), "reply"), 160);
}

GameGenerationPhase Boxes::game_generation_phase() const {
  auto current = wanted.find("game");
  if (current == wanted.end() || current->second.empty()) return GameGenerationPhase::Idle;
  for (auto [area, phase] : {std::pair{"game_plan", GameGenerationPhase::Planning},
                            std::pair{"game", GameGenerationPhase::Building}}) {
    auto ask = asking_.find(std::string(area) + "|" + current->second);
    if (ask != asking_.end() && ask->second->api) return phase;
  }
  return active_game_build_ == current->second ? GameGenerationPhase::Building : GameGenerationPhase::Idle;
}

bool Boxes::_work_look() {
  if (GetTickCount64() - work_looked < 1000) return !work_ready_.empty();
  work_looked = GetTickCount64();
  work_ready_.clear();
  std::error_code ec;
  for (auto& e : std::filesystem::directory_iterator(Lib::work_dir("out"), ec))
    if (e.path().extension() == ".json" && json_has(json_parse(read_text(e.path().string())), "judged_by")) work_ready_.push_back(e.path().string());
  active_game_build_.clear();
  auto current = wanted.find("game");
  const char* key = getenv("ANTHROPIC_API_KEY");
  if (current != wanted.end() && !current->second.empty() && live && key && *key && ask_on()) {
    for (auto& e : std::filesystem::directory_iterator(Lib::work_dir("taken"), ec)) {
      if (e.path().extension() != ".json") continue;
      Json job = json_parse(read_text(e.path().string()));
      Json prompt = json_get(job, "prompt");
      if (json_get(job, "area") == "game" && prompt.is_string() && Lib::norm(prompt.get<std::string>()) == current->second) {
        active_game_build_ = current->second;
        break;
      }
    }
  }
  return !work_ready_.empty(); // a file without judged_by is left where it is
}

bool Boxes::answered() {
  for (auto& [k, a] : asking_)
    if (a->done) return true;
  return _work_look();
}

void Boxes::poll() {
  for (auto it = asking_.begin(); it != asking_.end();) {
    if (!it->second->done) { ++it; continue; }
    auto a = std::move(it->second);
    std::string key = it->first;
    it = asking_.erase(it);
    a->thread.join();
    _claude_answered(key, a->area, a->prompt, a->code, a->out);
  }
  if (!_work_look()) return;
  for (auto& f : work_ready_) {
    Json a = json_parse(read_text(f));
    auto s = [&](const char* k) { Json v = json_get(a, k, ""); return v.is_string() ? v.get<std::string>() : ""; };
    std::string area = s("area"), part = s("part"), score = json_text(json_get(a, "score", 0));
    Json rec = Lib::work_answer(a);
    std::error_code ec;
    std::filesystem::create_directories(Lib::work_dir("done"), ec);
    std::filesystem::rename(f, Lib::work_dir("done/" + std::filesystem::path(f).filename().string()), ec);
    if (rec.empty() || part == "") continue; // kept the old one (or a new prompt's scores saved): nothing new on screen
    log_line("background work: %s '%s' got a new %s (%s)", area.c_str(), Lib::norm(s("prompt")).c_str(), part.c_str(), score.c_str());
    if (show && wanted[area] == Lib::norm(s("prompt"))) status[area] = "Background work: a better " + part + " (" + score + ")" + show(area, rec);
  }
  work_ready_.clear();
}

void Boxes::_claude_answered(const std::string&, const std::string& area, const std::string& prompt, int code, const std::string& text) {
  Json answer = code == 0 ? json_parse(text) : Json();
  if (area == "game_plan") {
    bool saved = code == 0 && Lib::save_game_draft(prompt, answer);
    if (wanted["game"] == Lib::norm(prompt)) {
      status["game"] = saved ? "Claude drafted the game plan. Build work is queued." :
                              "Claude game plan was not saved. " + (code == 1 ? left(strip_edges(text), 160) : std::string("The draft was unusable or the plan changed."));
    }
    return;
  }
  Json rec = answer.is_object() ? Lib::from_claude(area, prompt, answer) : Json::object();
  if (rec.empty()) {
    if (code == 0 || code == 3) {
      Lib::mark_no_answer(area, prompt);
      status[area] = "Claude gave no usable answer for this " + area + ": kept what was there, it will not be asked again";
    } else {
      std::string t = strip_edges(text);
      status[area] = "No answer from Claude (try again later): " + t.substr(0, t.find('\n'));
    }
    return;
  }
  if (wanted[area] != Lib::norm(prompt)) return; // the box has moved on: keep the record for next time, show nothing
  Lib::set_current(area, prompt);
  std::string note = show ? show(area, rec) : "";
  status[area] = std::string(rec.value("by", "") == "desk" ? "The desk answered: built " : "Asked Claude: built ") + area + " from its description" + note;
}

void Boxes::withdraw() {
  Lib::desk_withdraw();
  if (chat_) {
    chat_->thread.detach();
    chat_.reset();
  }
  bool key = env("ANTHROPIC_API_KEY") != "";
  for (auto& [k, a] : asking_) {
    if (key) { a->thread.detach(); continue; } // a paid call (up to 45 s) is left to finish on its own, as in Godot
    while (!a->done) Lib::desk_withdraw(), Sleep(100); // a helper that only just started writes its request after the first sweep
    a->thread.join();
  }
  asking_.clear();
}
