enum FighterCue { CueSwingLight, CueSwingHeavy, CueSwingSpecial, CueHitLight, CueHitHeavy, CueHitRapid, CueDash };
constexpr const char* cue_slot[] = {"swing_light", "swing_heavy", "swing_special", "hit_light", "hit_heavy", "hit_rapid", "dash"};
constexpr int cue_cap[] = {3, 3, 3, 4, 4, 2, 2};
constexpr int cue_gap[] = {6, 6, 6, 4, 4, 5, 12};
void voice(State& s, const std::string& id) { if (s.sound && s.cues.contains(id)) s.sound(id); }
void register_cues(State& s, const std::string& data) {
  auto known = read_json(res_path(data.substr(0, data.rfind('/') + 1) + "audio/sounds.json"));
  if (!known.is_object()) known = read_json(res_path("res://assets/games/smash_bros_ultimate/audio/sounds.json"));
  if (!known.is_object()) return;
  for (const auto& e : known.items())
    if (e.key().rfind("platform_fighter_", 0) == 0 && !s.cues.contains(e.key().substr(17))) s.cues[e.key().substr(17)] = e.key();
}
bool fighter_cue(State& s, int i, FighterCue slot) {
  auto& g = s.cue_gate;
  if (!s.sound || i < 0 || i >= 8 || i >= int(s.fighters.size())) return false;
  int& next = slot <= CueSwingSpecial ? g.swing[i] : slot == CueDash ? g.dash[i] : g.strike[i];
  if (g.tick != s.ticks) g.tick = s.ticks, g.count = 0;
  if (s.ticks < next || g.count >= cue_cap[slot]) return false;
  const std::string own = s.profiles[s.fighters[i].profile].id + "_" + cue_slot[slot];
  const std::string id = s.cues.contains(own) ? own : s.cues.contains(cue_slot[slot]) ? std::string(cue_slot[slot]) : std::string();
  if (id.empty()) return false;
  next = s.ticks + cue_gap[slot];
  ++g.count;
  const int pitch = slot == CueSwingLight || slot == CueHitRapid || slot == CueDash ? (s.ticks + i) % 3 - 1 : 0;
  s.sound(pitch ? id + "@" + std::to_string(pitch) : id);
  return true;
}
void strike_cue(State& s, int owner, bool strong) {
  if (owner < 0 || owner >= 8 || owner >= int(s.fighters.size())) { cue(s, strong ? "hit_heavy" : "hit_light"); return; }
  const bool rapid = !strong && s.ticks < s.cue_gate.rapid[owner];
  s.cue_gate.rapid[owner] = s.ticks + 12;
  fighter_cue(s, owner, strong ? CueHitHeavy : rapid ? CueHitRapid : CueHitLight);
}
void swing_cues(State& s) {
  for (int i = 0; i < int(s.fighters.size()) && i < 8; ++i) {
    const auto& f = s.fighters[i];
    const bool moved = s.cue_gate.frame[i] != f.frame + 1;
    s.cue_gate.frame[i] = f.frame + 1;
    if (!moved || !active(f) || f.frame != f.move.start) continue;
    const bool heavy = f.move.impact.damage >= 11;
    switch (f.action) {
      case Action::Jab: case Action::Tilt: case Action::Air: case Action::LedgeAttack: case Action::FloorBlow:
        fighter_cue(s, i, heavy ? CueSwingHeavy : CueSwingLight); break;
      case Action::Heavy: case Action::Dash: fighter_cue(s, i, CueSwingHeavy); break;
      case Action::Special: case Action::Signature: fighter_cue(s, i, CueSwingSpecial); break;
      default: break;
    }
  }
}
