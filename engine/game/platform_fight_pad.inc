namespace {
enum PadBit { PadRight, PadLeft, PadUp, PadDown, PadSouth, PadEast, PadWest, PadNorth, PadLb, PadLt, PadRb, PadMenu, PadRun,
              StickRight, StickLeft, StickUp, StickDown, PadRt, DpadUp, DpadDown, DpadSide, StickClick, PadBits };
constexpr int pad_first = 490;
constexpr uint32_t pad_moves = 0xFu | 1u << PadRun, stick_bits = 0xFu << StickRight, smash_pair = 1u << PadEast | 1u << PadSouth;

template <class Held> uint32_t pad_raw(Held held) {
  uint32_t bits = 0;
  for (int k = 0; k < PadBits; ++k)
    if (held(pad_first + k)) bits |= 1u << k;
  return bits;
}
template <class Held> void pad_track(State& s, Held held) {
  const uint32_t raw = pad_raw(held);
  s.pad_block = s.screen == Screen::Match ? s.pad_block & raw : raw & ~pad_moves;
}
template <class Held> int pad_taunt(const State& s, Held held) {
  if (s.pad_scheme != 1) return 0;
  const uint32_t p = pad_raw(held) & ~s.pad_block;
  return p >> DpadSide & 1 ? 1 : p >> DpadUp & 1 ? 2 : p >> DpadDown & 1 ? 3 : 0;
}
template <class Held> Input player_input(State& s, Held held) {
  const uint32_t p = pad_raw(held) & ~s.pad_block;
  auto on = [&](int bit) { return (p >> bit & 1) != 0; };
  auto board = [&](size_t i) { return held(key(s, i)); };
  const bool ultimate = s.pad_scheme == 1;
  const bool side = ultimate && on(DpadSide), up = ultimate && on(DpadUp), down = ultimate && on(DpadDown);
  const bool grounded = !s.fighters.empty() && s.fighters.front().grounded;
  Input in{int((on(PadRight) && !side) || board(1)) - int((on(PadLeft) && !side) || board(0)),
           int((on(PadUp) && !up) || board(2)) - int((on(PadDown) && !down) || board(3)),
           board(4), bool(s.mouse & 1), board(5), bool(s.mouse & 4), board(6), board(7), board(8), !on(PadRun)};
  if (ultimate) {
    const bool smash = (p & smash_pair) == smash_pair && (s.pad_smash || (s.pad_prev & smash_pair) != smash_pair);
    if (s.pad_smash && !smash) s.pad_block |= p & smash_pair;
    s.pad_smash = smash;
    constexpr int flick_ticks = 4;
    s.pad_lx_age = !side && (p & 3) ? std::min(s.pad_lx_age + 1, 99) : 0;
    if (!side && on(PadRun) && !(s.pad_prev >> PadRun & 1) && s.pad_lx_age <= flick_ticks) s.pad_flick = flick_ticks;
    else if (s.pad_flick > 0) --s.pad_flick;
    if (s.pad_flick > 0 && grounded && !smash && on(PadEast) && !(s.pad_prev >> PadEast & 1)) s.pad_flick = -1;
    if (s.pad_flick < 0 && !on(PadEast)) s.pad_flick = 0;
    const bool flick = s.pad_flick < 0;
    in.jump |= on(PadWest) || on(PadNorth) || (s.tap_jump && on(PadUp) && !up);
    in.attack |= (on(PadEast) && !smash && !flick) || (smash && !grounded);
    in.special |= on(PadSouth) && !smash;
    in.heavy |= (smash || flick) && grounded;
    in.shield |= on(PadLt) || on(PadRt);
    in.grab |= on(PadLb) || on(PadRb);
    in.signature |= on(StickClick);
  } else {
    in.jump |= on(PadSouth);
    in.attack |= on(PadWest);
    in.heavy |= on(PadNorth);
    in.special |= on(PadEast);
    in.shield |= on(PadLt);
    in.grab |= on(PadLb);
    in.signature |= on(PadRb);
  }
  const uint32_t stick = p & stick_bits, fire = s.freeze > 0 ? 0 : stick & ~s.pad_prev;
  s.pad_prev = s.freeze > 0 ? (p & ~stick_bits) | (s.pad_prev & stick_bits) : p;
  if (!stick) s.pad_charge = false;
  if (fire) {
    int d = 0;
    while (!(fire >> (StickRight + d) & 1)) ++d;
    in.lx = in.x, in.ly = in.y;
    in.x = d == 0 ? 1 : d == 1 ? -1 : 0;
    in.y = d == 2 ? 1 : d == 3 ? -1 : 0;
    in.stick = true;
    s.pad_charge = grounded && !s.stick_tilt;
    in.heavy |= s.pad_charge;
    in.attack |= !s.pad_charge;
  } else if (s.pad_charge) in.heavy = true;
  return in;
}
const char* pad_scheme_name(const State& s) { return s.pad_scheme == 1 ? "Ultimate" : "Classic"; }
std::vector<std::string> controller_rows(const State& s) {
  std::vector<std::string> rows{std::string("Scheme: ") + pad_scheme_name(s), std::string("Right stick: ") + (s.stick_tilt ? "Tilt" : "Smash")};
  if (s.pad_scheme == 1) {
    rows.push_back(std::string("Tap jump: ") + (s.tap_jump ? "On" : "Off"));
    for (const char* line : {"East: Attack    South: Special", "East + South: Smash    West / North: Jump",
                             "LB / RB: Grab    LT / RT: Shield", "D-pad: Taunts    RS click: Signature"})
      rows.push_back(line);
  } else
    for (const char* line : {"Left stick / D-pad: Move    South: Jump", "West: Attack    North: Heavy", "East: Special / Back",
                             "LB: Grab    LT: Shield    RB: Signature", "Right stick: Aimed attack    Menu: Pause"})
      rows.push_back(line);
  return rows;
}
}
