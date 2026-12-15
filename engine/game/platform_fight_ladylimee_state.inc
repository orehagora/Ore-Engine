struct LimOrb { int state=0, wait=0, total=84;
  int since=0;
};
struct LimShot {
  glm::vec2 at{}, v{};
  int kind=0, age=0, life=0, bounces=0, object=-1, slot=-1;
  bool live=false, bent=false;
  int slot2=-1, mask=0;
};
struct LimCrest {
  glm::vec2 at{}, point{1,0};
  int age=0, crack=0, surface=-1, port=0, slot=-1;
  bool live=false, locked=false;
};
struct LimState {
  std::array<LimOrb,4> orbs{};
  LimCrest crest{};
  int crest_wait=0;
  std::array<LimShot,12> shots{};
  int charge=0, aim=0, tier=0;
  int recall=0, fizzle=0;
  int bend=0; glm::vec2 bend_at{};
  int burst=0; glm::vec2 burst_at{};
  int chime=0, pulse=0;
  bool lifted=false;
  bool hold=false, held_all=false, placed=false;
  int fire_at=0, mode=0, sx=0, sy=0, held_slot=-1, hurt=0;
  int plan=0, plan_x=0, plan_y=0, plan_t=0;
  float carry=0;
};
