struct CthoPatch {
  glm::vec2 at{};
  float width=1.6f;
  int colour=0, age=0, armed=0, blink=0, surface=-1, port=0;
  bool live=false;
  bool fading=false;
};
struct CthoBurst {
  int left=0, kind=0, colour=0, mask=0;
  glm::vec2 at{};
  float width=1.6f;
  std::array<float,8> pulled{};
};
struct CthoState {
  int polarity=0, flip=0, lay_wait=0;
  std::array<CthoPatch,3> patches{};
  int burst=0, burst_kind=0, burst_colour=0;
  glm::vec2 burst_at{};
  bool drop=false; glm::vec2 drop_at{}; int drop_colour=0;
  int drag=0, pulse=0, hover=0;
  bool miss=false;
  int drop_age=0, aim=0, juggle_target=-1, juggle_tick=-1000, thrown=-1, fs_mask=0, fs_pull=0, recent=0, drag_at=-1;
  float smear_run=0, carry=0;
  bool side_used=false, cancelled=false, fs_hit=false, lay=false;
  CthoPatch leaving{}, leaving2{};
  std::array<CthoBurst,4> bursts{};
};
