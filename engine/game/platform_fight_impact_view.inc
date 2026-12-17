bool ko_stage_hold(const State& s) {
  return s.screen==Screen::Results && s.results && victory_tick(s)<4 && tournament_hud(s) && !s.reduce_motion &&
      s.on("hit_flash") && !s.losses.empty() && s.losses.back().frame==s.ticks;
}

void draw_fighter_smear(const State& s, const Fighter& f, const Model& model, const glm::mat4& transform,
                        const std::map<int,glm::mat4>& pose, bool live) {
  const auto& profile=s.profiles[f.profile];
  if (!live || s.reduce_motion || tournament_name(profile.id).empty() || !s.on("attack_trails")) {
    model_draw(model,transform,&pose);
    return;
  }
  const int beat=f.frame-f.move.start;
  const auto velocity=f.v+f.launch;
  const float speed=glm::length(velocity);
  const int hit_age=s.ticks-f.damage_at;
  const bool launching=f.stun && speed>=8.f && hit_age>=0 && hit_age<=9;
  const bool swinging=(fx_normal(f.action) || f.action==Action::Special) && f.move.active>0 &&
      beat>=-1 && beat<=std::min(f.move.active,3);
  if (!launching && !swinging) {
    model_draw(model,transform,&pose);
    return;
  }
  const bool strong=launching ? speed>=13.f : f.action==Action::Heavy || f.action==Action::Dash;
  const auto direction=launching ? velocity/speed : glm::vec2(f.facing,0);
  const float distance=launching ? std::clamp(speed*.04f,.35f,.9f) : strong ? .54f : .33f;
  const float opacity=(strong ? .38f : .26f)*(launching ? 1.f-hit_age*.065f : 1.f);
  const auto tint=launching ? glm::vec3(.52f,.80f,1.f) : glm::vec3(1.f,.52f,.31f);
  ps1_smear_begin(tint,{-direction.x*distance,-direction.y*distance,-.13f},opacity,strong ? 2 : 1);
  model_draw(model,transform,&pose);
  ps1_smear_end();
}

void draw_stock_flash(const State& s) {
  if (!tournament_hud(s) || s.reduce_motion || !s.on("hit_flash") || s.losses.empty()) return;
  const auto& ko=s.losses.back();
  const int age=s.ticks-ko.frame;
  if (age<0 || age>4) return;
  const auto* flash=feedback_tinted(FxFlashFitMesh,10);
  if (!flash) return;
  const glm::vec2 spread(s.view_width*.36f,s.view_width*.18f);
  glm::vec2 at=s.camera;
  if (std::abs(ko.side)==1) at.x+=spread.x*float(ko.side);
  else at.y+=spread.y*(ko.side>0 ? 1.f : -1.f);
  const float size=1.05f-age*.13f;
  model_draw(*flash,feedback_at(at,.8f,.3f,glm::vec3(size)));
}
