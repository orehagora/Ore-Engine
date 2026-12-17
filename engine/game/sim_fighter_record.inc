struct RecordHandle {
  HANDLE value = nullptr;
  ~RecordHandle() { close(); }
  void close() {
    if (value && value != INVALID_HANDLE_VALUE) CloseHandle(value);
    value = nullptr;
  }
};

static void record_error(const char* operation) {
  throw std::system_error(int(GetLastError()), std::system_category(), operation);
}

class MatchEncoder {
  RecordHandle pipe, process;
public:
  MatchEncoder(fs::path executable, const fs::path& destination,const fs::path& logfile={}) {
    if (executable.empty()) {
      wchar_t located[MAX_PATH];
      const DWORD count = SearchPathW(nullptr, L"ffmpeg.exe", nullptr, MAX_PATH, located, nullptr);
      if (!count || count >= MAX_PATH) throw std::runtime_error("ffmpeg.exe is unavailable; pass --ffmpeg");
      executable = located;
    } else {
      executable = fs::absolute(executable);
    }
    if (!fs::is_regular_file(executable)) throw std::runtime_error("ffmpeg.exe is unavailable");

    SECURITY_ATTRIBUTES inherited{sizeof(inherited), nullptr, TRUE};
    RecordHandle reader, error_log;
    if (!CreatePipe(&reader.value, &pipe.value, &inherited, 1024 * 1024)) record_error("create encoder pipe");
    if (!SetHandleInformation(pipe.value, HANDLE_FLAG_INHERIT, 0)) record_error("protect encoder writer");
    error_log.value = CreateFileW((logfile.empty() ? destination.parent_path() / "encoder.log" : logfile).c_str(), GENERIC_WRITE,
                                 FILE_SHARE_READ, &inherited, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (error_log.value == INVALID_HANDLE_VALUE) record_error("create encoder log");

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = reader.value;
    startup.hStdOutput = startup.hStdError = error_log.value;
    PROCESS_INFORMATION spawned{};
    std::wstring command = L"\"" + executable.wstring() + L"\" -hide_banner -loglevel error -nostdin -n "
        L"-filter_threads 1 -f rawvideo -pixel_format rgba -video_size 640x480 -framerate 30 -i pipe:0 "
        L"-vf vflip -an -c:v libx264 -threads 2 -preset veryfast -crf 17 -pix_fmt yuv420p -movflags +faststart \""
        + destination.wstring() + L"\"";
    if (!CreateProcessW(executable.c_str(), command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW,
                        nullptr, nullptr, &startup, &spawned))
      record_error("start ffmpeg");
    process.value = spawned.hProcess;
    CloseHandle(spawned.hThread);
  }

  ~MatchEncoder() {
    pipe.close();
    if (process.value) WaitForSingleObject(process.value, 30000);
  }

  void frame(const std::vector<uint8_t>& rgba) {
    DWORD written = 0;
    if (!WriteFile(pipe.value, rgba.data(), DWORD(rgba.size()), &written, nullptr)) record_error("write encoder frame");
    if (written != rgba.size()) throw std::runtime_error("incomplete encoder frame");
  }

  void finish() {
    pipe.close();
    if (WaitForSingleObject(process.value, 60000) != WAIT_OBJECT_0)
      throw std::runtime_error("ffmpeg did not finish encoding");
    DWORD exit_code = 0;
    if (!GetExitCodeProcess(process.value, &exit_code)) record_error("read ffmpeg exit status");
    if (exit_code != 0) throw std::runtime_error("ffmpeg encoding failed; see encoder.log");
    process.close();
  }
};

static int record_frozen(const std::shared_ptr<State>& setup, int profile, const Trial& trial,
                         const Policy* policy, const Policy* opposing, const fs::path& requested_out,
                         const fs::path& ffmpeg, const std::string& label,
                         bool proof, bool reduced_motion) {
  constexpr int width = 640, height = 480, fps = 30;
  constexpr int winner_frames = fps * 2, scorecard_frames = fps;
  const auto out = fs::absolute(requested_out);
  fs::create_directories(out.parent_path());
  if (!fs::create_directory(out)) throw std::runtime_error("recording directory already exists");
  const auto temporary = out / "match.pending.mp4";
  std::unique_ptr<MatchEncoder> encoder;
  if (!proof) encoder=std::make_unique<MatchEncoder>(ffmpeg,temporary);
  json stills=json::object();
  std::ofstream events(out / "events.tsv", std::ios::binary);
  events.exceptions(std::ios::badbit | std::ios::failbit);
  events << "tick\tcue\tasset_key\n";

  GodotRng rng(22);
  Game game;
  quiet(game, rng);
  game.ready();
  game.rec = record("smash bros ultimate");
  game.state = "play";
  game.ai = false;
  game.platform_fight = setup;
  auto& state = *setup;
  state.reduce_motion=reduced_motion;

  int event_tick = 0;
  std::ofstream tracking(out / "broadcast.tsv", std::ios::binary);
  tracking.exceptions(std::ios::badbit | std::ios::failbit);
  tracking << "tick\tx\ty\twidth\tseat\tpx\tpy\tstock\tpercent\tshield\taction\tvariant\tframe\n";
  state.sound = [&](const std::string& cue) {
    const std::string base = cue.substr(0, cue.find('@'));
    events << event_tick << '\t' << cue << '\t' << state.cues.value(base, "platform_fighter_" + base) << '\n';
  };

  const Target target = target_create(width, height);
  std::vector<uint8_t> pixels(width * height * 4);
  int label_size = label.empty() ? 0 : 16;
  while (label_size > 8 && hud_text_w(label_size, label) > width - 24.f) --label_size;
  if (label_size && (label.find('\n') != std::string::npos || hud_text_w(label_size, label) > width - 24.f))
    throw std::runtime_error("recorded series caption does not fit");
  int frames = 0;
  const auto draw_frame = [&](const char* still=nullptr) {
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, width, height);
    View view;
    view.w = width;
    view.h = height;
    if (!PlatformFight::scene(game, view)) throw std::runtime_error("native fight scene is unavailable");
    ps1_begin(view);
    PlatformFight::render(game);
    ps1_end();
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    for (size_t i = 3; i < pixels.size(); i += 4) pixels[i] = 255;
    hud_draw(game, pixels.data(), width, height, {-1, -1});
    if (label_size > 0 && state.screen == Screen::Match) {
      if (PlatformFight::tournament_hud(state)) PlatformFight::tournament_caption(pixels.data(),width,height,label);
      else {
        const float x = std::max(12.f, (width - hud_text_w(label_size, label)) * .5f);
        hud_put_text(pixels.data(), width, height, label_size, x, 436.f, {1, 1, 1, 1}, label, 2);
      }
    }
    if (encoder) encoder->frame(pixels);
    if (still && !stills.contains(still)) {
      stbi_flip_vertically_on_write(1);
      if (!stbi_write_png((out/(std::string(still)+".png")).string().c_str(),width,height,4,pixels.data(),width*4))
        throw std::runtime_error("failed to save impact proof frame");
      stills[still]={{"native_tick",state.ticks},{"video_tick",std::max(0,event_tick-1)},
                     {"freeze",state.freeze},{"result_countdown",state.results},{"impact_ticks",state.impact_time}};
    }
    if (!proof) ++frames;
  };
  const auto on_step = [&](int step) {
    event_tick = step + 1;
    if (step) PlatformFight::follow_camera(state);
    if (step % 2 != 0 || state.screen==Screen::Results) return;
    for (int seat=0; seat<2; ++seat) {
      const auto& f=state.fighters[seat];
      tracking << event_tick << '\t' << state.camera.x << '\t' << state.camera.y << '\t'
               << state.view_width << '\t' << seat << '\t' << f.p.x << '\t' << f.p.y << '\t'
               << f.stock << '\t' << f.percent << '\t' << f.shield << '\t'
               << int(f.action) << '\t' << int(f.variant) << '\t' << f.frame << '\n';
    }
    if (!proof) { draw_frame(); return; }
    if (state.screen!=Screen::Match || state.countdown || !state.ticks) return;
    if (!stills.contains("08-guard") && (state.fighters[0].shield || state.fighters[1].shield))
      draw_frame("08-guard");
    if (!stills.contains("01-neutral") && !state.freeze && state.ticks>=35) draw_frame("01-neutral");
    if (!stills.contains("02-light-hit") && state.freeze==3 && state.impact_time==6)
      draw_frame("02-light-hit");
    if (!stills.contains("03-heavy-hit") && state.freeze>=6 && state.impact_time>=9)
      draw_frame("03-heavy-hit");
    if (!stills.contains("04-launch-smear") && !state.freeze)
      for (const auto& fighter:state.fighters)
        if (fighter.stun && glm::length(fighter.launch)>=13.f && state.ticks-fighter.damage_at<=7) {
          draw_frame("04-launch-smear");
          break;
        }
  };
  const Result result = match(state, profile, trial, policy, opposing,
                              Clock::time_point::max(), &state, on_step);
  const int winner_pose_time=state.results;
  for (int i = 0; i < winner_frames; ++i) {
    state.results=std::max(1,winner_pose_time-i*2);
    if (!proof) draw_frame();
    else if (i==0) draw_frame("05-final-ko");
    else if (i==8) draw_frame("06-winner");
  }
  state.results = 0;
  draw_frame(proof?"07-scorecard":nullptr);
  if (encoder) {
    for (int i = 1; i < scorecard_frames; ++i) {
      encoder->frame(pixels);
      ++frames;
    }
    encoder->finish();
  }
  events.close();

  json summary = match_row(state, profile, trial, result);
  summary["winner_profile"] = result.winner < 0 ? json(nullptr) : json(state.profiles[state.choices[result.winner]].id);
  summary["status"] = "complete";
  summary["fps"] = fps;
  summary["tournament_hud"] = PlatformFight::tournament_hud(state);
  summary["frames"] = frames;
  summary["width"] = width;
  summary["height"] = height;
  summary["winner_frames"] = winner_frames;
  summary["scorecard_frames"] = scorecard_frames;
  summary["music_key"] = "platform_fighter_" + state.arenas[state.arena].id + "_bed";
  const auto strategy=[](const Policy* config,const std::string& id) {
    return config ? encode(*config,id) : json{{"profile",id},{"mode","native_cpu"},{"level",9}};
  };
  summary["native_markers"]=PlatformFight::tournament_hud(state);
  summary["policies"]={strategy(policy,state.profiles[profile].id),strategy(opposing,state.profiles[trial.rival].id)};
  if (proof) {
    summary["proof_stills"]=stills;
    summary["reduced_motion"]=reduced_motion;
  }
  if (encoder && !MoveFileExW(temporary.c_str(), (out / "match.mp4").c_str(), MOVEFILE_WRITE_THROUGH))
    record_error("publish video");
  atomic_json(out / "result.json", summary);
  std::printf("%s\n", summary.dump().c_str());
  return 0;
}
