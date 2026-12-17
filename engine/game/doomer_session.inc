bool Game::doomer_action(Doomer::HudAction action) {
  using namespace Doomer;
  if (!doomer || action != HudAction::Activate || doomer->hud.activity != Activity::Ready) return false;
  auto& r = *doomer;
  if (r.hud.screen != Screen::Title && r.hud.screen != Screen::Results) return false;
  accept = false;
  cue(*this,"doomer_audio_reset");
  cue(*this,"doomer_confirm");
  if (r.hud.screen == Screen::Title) {
    r.spawn(*this);
    cue(*this,"doomer_entry");
    if (mouse) mouse(true);
  } else {
    r.pending_replay = true;
    r.hud.activity = Activity::Loading;
    state = "loading";
  }
  return true;
}

const Doomer::HudState* Game::doomer_hud() const {
  return doomer ? &doomer->hud : nullptr;
}

void Game::doomer_input(glm::vec2 movement, bool jump, bool fire, bool reload) {
  if (!doomer || pause_on || doomer->hud.activity != Doomer::Activity::Playing) return;
  doomer->sample({movement,glm::vec2(0),jump,fire,reload});
}

void Game::doomer_pause(bool on) {
  using namespace Doomer;
  auto& r = *doomer;
  if (r.hud.activity == Activity::Loading) {
    r.pause_arrival = on;
    return;
  }
  if (r.hud.screen != Screen::Gameplay || r.hud.activity == Activity::LoadFailed || pause_on == on) return;
  pause_on = on;
  r.hud.activity = on ? Activity::Paused : r.recovery ? Activity::Recovering : Activity::Playing;
  r.flush();
  if (mouse) mouse(!on);
  cue(*this,on ? "doomer_pause" : "doomer_resume");
  if (!on && std::exchange(r.entry_pending,false)) cue(*this,"doomer_entry");
}

void Game::doomer_tick() {
  using namespace Doomer;
  auto& r = *doomer;
  const bool confirm = std::exchange(accept,false);
  if (confirm && !typing && doomer_action(HudAction::Activate)) return;
  if (r.hud.activity == Activity::Loading) {
    if (r.transfer_ticks && --r.transfer_ticks) return;
    const bool replay = r.pending_replay;
    const auto key = replay ? r.stage.replay : r.stage.next;
    json next = record_of(key);
    auto loaded = std::make_shared<Runtime>();
    if (!loaded->configure(next,false) || loaded->stage.number != (replay ? 1 : 2)) {
      r.hud.activity = Activity::LoadFailed;
      state = r.hud.screen == Screen::Results ? "win" : "play";
      if (mouse) mouse(false);
      if (status) status("doomer shooter: could not load " + key);
      return;
    }
    loaded->prepare_render();
    loaded->hud.elapsed_ticks = replay ? 0 : r.hud.elapsed_ticks;
    loaded->crossing_adjustment = replay ? 0 : r.crossing_adjustment;
    loaded->hud.timer_enabled = loaded->stage.timed && (replay || r.hud.timer_enabled);
    const bool pause = r.pause_arrival;
    doomer = loaded;
    rec = std::move(next);
    level.env = loaded->world.env;
    _speedrun_timer = loaded->hud.timer_enabled;
    _speedrun_seconds = (loaded->hud.elapsed_ticks + loaded->crossing_adjustment) / 60.0;
    loaded->spawn(*this);
    if (pause) {
      loaded->entry_pending = true;
      doomer_pause(true);
    } else {
      if (mouse) mouse(true);
      cue(*this,"doomer_entry");
    }
    return;
  }
  r.step(*this);
  _speedrun_seconds = (r.hud.elapsed_ticks + r.crossing_adjustment) / 60.0;
}
