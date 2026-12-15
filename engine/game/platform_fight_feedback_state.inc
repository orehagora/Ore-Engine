enum class Fx : uint8_t { None, Hit, Shield, Parry, Whiff, Dash };
enum class FxFrom : uint8_t { None, Melee, Projectile, Direct, Hazard };
struct FxEvent {
  int tick=-1, seat=-1, source=-1;
  Fx kind=Fx::None;
  FxFrom from=FxFrom::None;
  glm::vec2 at{}, dir{1,0};
  float power=0;
  bool strong=false;
};
struct FxSeat {
  int flash_tick=-1000, flash_length=0;
  int hits_taken=0, hits_landed=0, guards=0, parries=0, whiffs=0, dashes=0;
  int touch_tick=-1, touch_owner=-1, touch_dir=1;
  FxFrom touch_from=FxFrom::None;
  float percent=0;
  int stock=0, x=0, frame=0, variant=0, start=0, end=0;
  Action action=Action::Neutral;
  bool live=false, connected=false;
};
inline bool fx_normal(Action a) {
  return a==Action::Jab || a==Action::Tilt || a==Action::Dash || a==Action::Heavy || a==Action::Air || a==Action::LedgeAttack || a==Action::FloorBlow;
}
struct Feedback {
  static constexpr int capacity=48, seats=8;
  std::array<FxEvent,capacity> events{};
  int total=0;
  FxFrom source=FxFrom::Melee;
  std::array<FxSeat,seats> seat{};
};
