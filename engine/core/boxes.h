#pragma once
// stream/stream.gd's prompt boxes: apply() (resolve, the status line, set `current`, show), the "Ask Claude" switch
// and _ask_claude (tools/claude_ask.py in a background thread; the answer is taken in on the worker's own frame).
#include "library.h"
#include "shared.h"
#include <atomic>
#include <map>
#include <memory>
#include <thread>

struct Boxes {
  std::function<std::string(const std::string& area, const Json& rec)> show; // returns a note for the status line ("" none)
  bool live = false;     // a real play: the shell's window, never --selftest, --shot or a test
  bool headless = true;  // Godot's DisplayServer "headless": the "; Ask Claude is OFF" note is left out
  bool keyword = false;  // the old keyword engine answers an unseen prompt (compose, closest, genre build): its own checks only, never play
  // an unseen prompt in play: nothing changes on screen; the shell shows NEW_MAKING* while its generator runs
  static constexpr const char* NEW_SAVED = "New prompt saved to the list: it is made the next time the list is processed.";
  static constexpr const char* NEW_MAKING = "New prompt: making a picture, then a model (about 15 minutes). Showing the last one until it is ready.";
  static constexpr const char* NEW_MAKING_GAME = "New prompt: Fable is making this game. Showing the last one until it is ready.";
  std::map<std::string, std::string> status; // area -> its status line
  std::map<std::string, std::string> wanted; // area -> normalised prompt last typed in its box

  std::string apply(const std::string& area, const std::string& prompt, bool quiet = false);
  void ask_switch(bool on);                 // _ask_switch(on, save = true): remembered in library/tune.json
  bool ask_on();                            // library/tune.json "ask_claude" == true
  bool _live();
  bool _can_ask();
  void poll();                              // every frame: a finished ask goes to _claude_answered
  void withdraw();                          // _exit_tree: desk requests withdrawn, their helpers waited for
  size_t asking() const { return asking_.size(); }
  void ask_chat(const std::string& message); // room render thread, separate from the prompt jobs
  std::string take_chat_reply();
  bool answered();                          // an ask has finished, or a judged file waits in library/work/out: poll() has something to take in
  GameGenerationPhase game_generation_phase() const;
  uint64_t work_looked = 0;                 // when work/out was last looked at (at most once a second; a test sets 0 to look now)

private:
  struct Ask {
    std::string area, prompt;
    bool api = false;
    std::thread thread;
    std::atomic<bool> done{false};
    int code = 1;
    std::string out;
  };
  std::map<std::string, std::shared_ptr<Ask>> asking_; // "area|normalised prompt"
  std::shared_ptr<Ask> chat_;
  uint64_t chat_started_ = 0;
  static std::shared_ptr<Ask> start_ask(const std::string& area, const std::string& message);
  std::vector<std::string> work_ready_;                // judged work/out files found by the last look
  std::string active_game_build_;                     // normalized prompt with a claimed build job
  bool _work_look();
  void _ask_claude(const std::string& area, const std::string& prompt);
  void _claude_answered(const std::string& key, const std::string& area, const std::string& prompt, int code, const std::string& text);
};

int run_process(const std::string& cmdline, std::string* out); // OS.execute with stderr read too; exit code, -1 if it did not start
std::string claude_python();
std::string quote_arg(const std::string& arg);
