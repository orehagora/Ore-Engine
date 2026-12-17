#pragma once
// stream/stream.gd, the parts that belong to the streamer (the room worker): live chat (_chat_line, viewer names,
// reactions to game events, a viewer's own message), the talk (_talk: the story told a sentence at a time with
// breaks to read chat; it needs the voice, which is off), and _puppet: the streamer's body at the desk (key presses,
// the mouse hand, chat glances, the cheer, the rage after a death, a flinch). The names are the GDScript ones.
#include "actor.h"
#include "sfx.h"

struct Stream {
  static const char* NAMES[8];
  static const Json CHAT_REACTS, LINES, REACTS, REACT_TIME, POSES;
  static constexpr double CHAT_WAIT = 10.0;

  // what the room worker hands it (stream.gd reaches these through its nodes)
  Sfx* sfx = nullptr;
  Actor* streamer = nullptr;
  GodotRng rng{0};     // Godot's global random numbers (randomize()d at start; tests seed it)
  Json _room_rec = Json::object();
  bool ai = true;      // game.ai as the game worker last reported it
  int intensity = 0;   // game.intensity: 0 calm (no combat in a walking sim)
  bool game_only = false;
  glm::vec2 mouse{0.5f}; // the pointer over the window, 0-1 (the human playing: the head looks there)
  double ticks_ms = 0;   // Time.get_ticks_msec()
  // what it gives back
  glm::vec3 cam_shift{0}; // _room_shake: the room camera's offset from where the room puts it
  float lean = 0;         // streamer.rotation.x
  std::string caption;    // _caption.text
  double puff = -1;
  bool puff_due = false;
  static constexpr double PUFF_PEAK = 0.2, PUFF_LIFE = 0.6;
  struct ChatLine { int id; std::string who, colour, text; };
  std::vector<ChatLine> _chat_lines;
  int _chat_count = 0, _reading = -1;

  // puppet state
  glm::vec3 _key_at{0}, _key_to{0}, _mouse_at{0};
  double _key_dip = 0, _click_dip = 0, _chat_glance = 0, _talk_in = 1.5; // GDScript floats are doubles: the frame a slam
  // lands on (and so the random numbers drawn) depends on them
  Json _gap = {{"calm", {1.5, 3.5}}, {"focus", {4.0, 8.0}}};
  std::string _react, _pose_now;
  double _rage = 0, _hold = 0;
  Json _breaks = Json::array(), _turn = Json::array();
  int _since = 2;
  double _last_break = -1000.0;
  Json _bridged = Json::object();
  std::string _back;
  double clock = -1.0; // tests drive the talk with a fake clock (seconds); -1 = the real one
  Json _story = Json::object();
  int _line = 0;
  Json _stats = {{"seconds", 0.0}, {"messages", 0}, {"questions", 0}};
  double chat_timer = 1.3; // the chat Timer's time_left (1.3 s, autostart)
  bool chat_paused = false;
  bool live_chat = false; // the shell is connected to the real Twitch chat: only real viewers' lines, none made up

  void puff_start(bool changed);
  bool puff_step(double dt);
  bool chilling = false;
  void tick(double delta);   // one frame: the chat timer, then _puppet (unless the game is alone on screen)
  void _on_game(const std::string& event, const std::string& what);
  void chat_in(const std::string& viewer, std::string text, bool real = true, const std::string& colour = "");
  static std::string _read(const std::string& viewer, const std::string& text, const std::string& reply);
  static std::string _kind(const std::string& text);
  bool _related(const std::string& text);
  static std::vector<std::string> _words(const std::string& text);
  double _now() const;
  std::string _recap();
  int _beat_in();
  std::string _bridge(const std::string& event);
  std::string _back_line();
  bool _take_break(double now);
  void set_game_only(bool on);
  void _press(int64_t code);
  void motion(float dx, float dy); // a mouse move while the human plays
  void click();                    // a mouse button while the human plays
  void _puppet(double delta);
  bool _desk_rage(double t);
  void _desk_pose(double t);
  void _room_shake(double amount);
  void _talk(double delta);
  std::string _asker(const Json& ask);
  void _next_story();
  int _chat_line(const std::string& text = "", const std::string& viewer = "", const std::string& colour = "");
  std::string chat_text() const; // _chat.text, the BBCode the monitor shows
  Json save() const;
  void load(const Json& j);

private:
  double randf_range(double a, double b) { return rng.range_d(a, b); }
  template <class T> const T& pick_random(const std::vector<T>& v) { return v[rng.next() % v.size()]; }
  Json pick_random(const Json& v) { return v[rng.next() % v.size()]; }
};
