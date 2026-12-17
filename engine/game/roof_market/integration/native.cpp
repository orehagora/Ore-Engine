#include "campaign.h"
#include "../runtime/runtime.h"
#include "../view/view.h"
#include "pad.h"
#include "library.h"

#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <iostream>
#include <fstream>
#include <set>
#include <stdexcept>
#include <string_view>
#include <stb_image_write.h>

namespace roof_market {
int autoplay();

namespace {

struct LaunchOptions {
  std::filesystem::path data = std::filesystem::path(ORE_ROOF_MARKET_ARTIFACTS) / "campaign" / "campaign.json";
  std::filesystem::path profile = std::filesystem::path(ORE_ROOF_MARKET_ARTIFACTS) / "profile" / "achievements.json";
  std::filesystem::path report, input, capture, review;
  std::uint64_t ticks{};
  std::string expect_screen, expect_stage, review_cell;
  bool hd{}, fast{}, jar_study{};
  CameraMode camera{CameraMode::Gameplay};
};

std::filesystem::path artifact(const std::filesystem::path& path) {
  const auto root = std::filesystem::weakly_canonical(ORE_ROOF_MARKET_ARTIFACTS);
  const auto target = std::filesystem::weakly_canonical(path);
  const auto relative = target.lexically_relative(root);
  if (relative.empty() || relative == "." || *relative.begin() == "..")
    throw std::runtime_error("verification output must be inside " + root.string());
  std::filesystem::create_directories(target.parent_path());
  return target;
}

struct Window {
  SDL_Window* window{};
  SDL_GLContext gl{};
  SDL_Gamepad* pad{};

  explicit Window(bool hd) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
      throw std::runtime_error(SDL_GetError());
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    window = SDL_CreateWindow(title, hd ? 1280 : 960, 720,
                              SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    gl = window ? SDL_GL_CreateContext(window) : nullptr;
    if (!gl || !gl_load()) {
      close();
      throw std::runtime_error("could not initialize Ore's native GL context");
    }
    SDL_GL_SetSwapInterval(1);
    int count = 0;
    SDL_JoystickID* ids = SDL_GetGamepads(&count);
    if (ids && count) pad = SDL_OpenGamepad(ids[0]);
    SDL_free(ids);
  }
  ~Window() { close(); }
  void close() {
    if (pad) SDL_CloseGamepad(pad);
    if (gl) SDL_GL_DestroyContext(gl);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
  }
  PictureSize pixels() const {
    PictureSize size{};
    SDL_GetWindowSizeInPixels(window, &size.w, &size.h);
    return size;
  }
};

ActionMask pad_actions(SDL_Gamepad* pad) {
  if (!pad || !SDL_GamepadConnected(pad)) return 0;
  ActionMask mask{};
  for (const auto& key : kPadKeys) {
    const bool down = key.axis == SDL_GAMEPAD_AXIS_INVALID ? SDL_GetGamepadButton(pad, key.button) :
                      key.dir * SDL_GetGamepadAxis(pad, key.axis) > kPadDeadzone * 32767;
    if (down) mask |= keyboard_action(key.key);
  }
  if (SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 16000) mask |= bit(Action::Pointer);
  return mask;
}

struct NativeInput {
  std::array<bool, SDL_SCANCODE_COUNT> keyboard{};
  ActionMask held{}, pressed{}, released{};
  bool mouse{}, focused{true};
  glm::dvec2 pointer{};

  void merge(ActionMask pad) {
    ActionMask current = pad | (mouse ? bit(Action::Pointer) : 0);
    for (std::size_t i = 0; i < keyboard.size(); ++i)
      if (keyboard[i]) current |= keyboard_action(static_cast<SDL_Scancode>(i));
    pressed |= current & ~held;
    released |= held & ~current;
    held = current;
  }

  InputFrame take(const Window& window, PictureSize output) {
    InputFrame frame;
    frame.held = held;
    frame.pressed = pressed;
    frame.released = released;
    pressed = released = 0;
    const auto pixels = window.pixels();
    const auto fitted = fit_picture(output, pixels);
    int width = 0, height = 0;
    SDL_GetWindowSize(window.window, &width, &height);
    if (width <= 0 || height <= 0 || fitted.w <= 0 || fitted.h <= 0) return frame;
    glm::dvec2 scaled{pointer.x * pixels.w / width, pointer.y * pixels.h / height};
    scaled -= glm::dvec2{(pixels.w - fitted.w) / 2, pixels.h - fitted.h - (pixels.h - fitted.h) / 2};
    if (scaled.x < 0 || scaled.y < 0 || scaled.x >= fitted.w || scaled.y >= fitted.h) return frame;
    scaled *= glm::dvec2{double(output.w) / fitted.w, double(output.h) / fitted.h};
    if (const auto logical = view_pointer(scaled, output)) {
      frame.pointer = *logical;
      frame.pointer_inside = true;
    }
    return frame;
  }
};

class NativeAudio {
  struct Stream {
    SDL_AudioStream* handle{};
    Uint8* pcm{};
    Uint32 length{};
    bool started{};
    ~Stream() {
      if (handle) SDL_DestroyAudioStream(handle);
      SDL_free(pcm);
    }
  };
  struct Voice {
    std::unique_ptr<Stream> stream;
    int priority;
    bool ui;
    bool warning;
  };
  const Json assets_;
  const std::vector<std::string> one_shot_music_;
  std::map<std::string, std::unique_ptr<Stream>> tracks_;
  std::vector<Voice> cues_;
  std::string music_;
  std::uint64_t visit_{}, prior_tick_{}, dispatch_{};
  unsigned duck_ticks_{};
  bool have_dispatch_{};
  bool active_{};
  std::set<std::string> started_;

  bool one_shot(const std::string& id) const {
    return std::find(one_shot_music_.begin(), one_shot_music_.end(), id) != one_shot_music_.end();
  }

  static int priority(std::string_view id) {
    if (id == "death" || id == "timeout" || id == "goal" || id == "release" ||
        id == "relight" || id == "dawn" || id == "ending") return 4;
    if (id == "urgency" || id == "hurt" || id == "emerge") return 3;
    if (id == "transfer" || id == "power" || id == "life" || id == "fire" ||
        id == "hit" || id == "stomp" || id == "kick" || id == "rebound" ||
        id == "break" || id == "spring" || id == "relight_ready") return 2;
    return 1;
  }

  std::unique_ptr<Stream> open(const Json& files, const std::string& key) const {
    const auto path = files.value(key, std::string{});
    if (path.empty()) return {};
    SDL_AudioSpec format{};
    auto stream = std::make_unique<Stream>();
    if (!SDL_LoadWAV(Lib::path_of(path).c_str(), &format, &stream->pcm, &stream->length)) return {};
    stream->handle = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &format, nullptr, nullptr);
    if (!stream->handle) return {};
    return stream;
  }

public:
  NativeAudio(const CampaignSpec& spec, bool fast)
      : assets_(spec.tables.value("audio_assets", Json::object())),
        one_shot_music_(assets_.value("one_shot_music", std::vector<std::string>{})) {
    active_ = !fast && spec.enabled("event_audio") && assets_.contains("music") &&
              assets_.contains("cues") && SDL_InitSubSystem(SDL_INIT_AUDIO);
  }

  void apply(const CampaignSpec& spec, const ViewSnapshot& snapshot, bool focused,
             std::uint64_t dispatch) {
    if (!active_) return;
    if (snapshot.visit != visit_ || snapshot.tick < prior_tick_) {
      for (auto it = tracks_.begin(); it != tracks_.end();) {
        if (it->first == "title" || it->first == "ending") ++it;
        else it = tracks_.erase(it);
      }
      cues_.clear();
      duck_ticks_ = 0;
    }
    visit_ = snapshot.visit;
    prior_tick_ = snapshot.tick;
    const bool fresh = !have_dispatch_ || dispatch_ != dispatch;
    have_dispatch_ = true;
    dispatch_ = dispatch;
    const bool paused = snapshot.music_paused || !focused;
    if (fresh && !paused && duck_ticks_) --duck_ticks_;
    std::erase_if(cues_, [](const auto& voice) {
      const auto device = voice.stream->handle;
      return SDL_GetAudioStreamQueued(device) == 0 && SDL_GetAudioStreamAvailable(device) == 0;
    });
    if (fresh && (std::find(snapshot.cues.begin(), snapshot.cues.end(), "death") != snapshot.cues.end() ||
                  std::find(snapshot.cues.begin(), snapshot.cues.end(), "timeout") != snapshot.cues.end() ||
                  std::find(snapshot.cues.begin(), snapshot.cues.end(), "transfer") != snapshot.cues.end()))
      cues_.clear();
    if (snapshot.music == "victory" && music_ != "victory")
      std::erase_if(cues_, [](const auto& voice) { return voice.priority < 4; });

    std::string requested_music;
    present_sound(spec, snapshot, [&](const std::string& id) {
      if (!fresh || !focused) return;
      const bool ui = id.rfind("ui_", 0) == 0;
      const int rank = priority(id);
      constexpr std::size_t max_voices = 8;
      auto victim = cues_.end();
      if (cues_.size() == max_voices) {
        victim = std::min_element(cues_.begin(), cues_.end(),
            [](const auto& a, const auto& b) { return a.priority < b.priority; });
        if (victim->priority > rank) return;
      }
      auto stream = open(assets_.at("cues"), id);
      if (!stream) return;
      if (!SDL_PutAudioStreamData(stream->handle, stream->pcm, static_cast<int>(stream->length)) ||
          !SDL_FlushAudioStream(stream->handle)) return;
      if (victim != cues_.end()) cues_.erase(victim);
      cues_.push_back({std::move(stream), rank, ui, id == "urgency"});
      if (started_.insert("cue/"+id).second) std::clog << "queued cue " << id << std::endl;
      if (rank >= 3) duck_ticks_ = 15;  // 125 ms at the fixed-step rate.
    }, [&](const std::string& id, bool) {
      requested_music = id;
    });

    // Keep the current stage bed under the warning. Star and outcomes keep
    // their session priority, and a pause can still suspend the warning.
    if (requested_music == "urgency" && std::any_of(cues_.begin(), cues_.end(),
                                                    [](const auto& voice) { return voice.warning; }))
      requested_music = music_ == "star" ? std::string{} : music_;
    if (music_ != requested_music) {
      if (auto old = tracks_.find(music_); old != tracks_.end()) {
        if (one_shot(music_) || !old->second) tracks_.erase(old);
        else SDL_PauseAudioStreamDevice(old->second->handle);
      }
      music_ = std::move(requested_music);
    }

    if (!music_.empty()) {
      if (!paused && !tracks_.contains(music_))
        tracks_[music_] = open(assets_.at("music"), music_);
      if (auto selected = tracks_.find(music_); selected != tracks_.end() && selected->second) {
        const auto& track = selected->second;
        if (paused) {
          SDL_PauseAudioStreamDevice(track->handle);
        } else {
          if (!one_shot(music_)) {
            if (SDL_GetAudioStreamQueued(track->handle) <= static_cast<int>(track->length / 2))
              SDL_PutAudioStreamData(track->handle, track->pcm, static_cast<int>(track->length));
          } else if (!track->started) {
            track->started = SDL_PutAudioStreamData(track->handle, track->pcm,
                                                    static_cast<int>(track->length));
            if (track->started) SDL_FlushAudioStream(track->handle);
          }
          SDL_SetAudioStreamGain(track->handle, .35f * (1.f - .40f * duck_ticks_ / 15.f));
          if (SDL_ResumeAudioStreamDevice(track->handle) && SDL_GetAudioStreamQueued(track->handle)>0 &&
              started_.insert("music/"+music_).second) std::clog << "playing music " << music_ << std::endl;
        }
      }
    }
    const auto voice_gain = [](const Voice& voice) { return .14f + .11f * voice.priority; };
    float weight = 0.f;
    for (const auto& voice : cues_)
      if (focused && (!paused || voice.ui)) weight += voice_gain(voice);
    const float gain_scale = weight > 1.f ? 1.f / weight : 1.f;
    for (const auto& voice : cues_) {
      const auto device = voice.stream->handle;
      if (!focused || (paused && !voice.ui)) SDL_PauseAudioStreamDevice(device);
      else {
        SDL_SetAudioStreamGain(device, voice_gain(voice) * gain_scale);
        SDL_ResumeAudioStreamDevice(device);
      }
    }
  }
};

struct Picture {
  Target native = target_create(viewport_width, viewport_height);
  Target present;
  PFNGLBLITFRAMEBUFFERPROC blit{};
  PictureSize output;
  std::vector<std::uint8_t> pixels = std::vector<std::uint8_t>(viewport_width * viewport_height * 4);
  std::vector<std::uint8_t> expanded;

  explicit Picture(PictureSize size) : present(target_create(size.w, size.h)), output(size) {
    blit = reinterpret_cast<PFNGLBLITFRAMEBUFFERPROC>(SDL_GL_GetProcAddress("glBlitFramebuffer"));
    if (!blit) throw std::runtime_error("could not initialize Ore presentation blit");
  }
  ~Picture() {
    for (const auto& target : {native, present}) {
      glDeleteRenderbuffers(1, &target.depth);
      glDeleteFramebuffers(1, &target.fbo);
      glDeleteTextures(1, &target.tex);
    }
  }

  const std::vector<std::uint8_t>& draw(const Window& window, const NativeScene& scene,
      const NativeInterface& ui, const CampaignSpec& spec, const ViewSnapshot& snapshot,
      const LaunchOptions& options, const InputFrame& input, bool present_image = true) {
    glBindFramebuffer(GL_FRAMEBUFFER, native.fbo);
    scene.draw(spec, snapshot, options.camera);
    glReadPixels(0, 0, viewport_width, viewport_height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    UiPresentation presentation;
    presentation.focus = snapshot.focus;
    if (input.pointer_inside && input.down(Action::Pointer))
      presentation.pressed = view_hit_target(snapshot.targets, input.pointer);
    ui.draw(spec, snapshot, presentation, pixels.data(), options.hd);
    const auto* image = &pixels;
    if (options.hd) {
      expand_scene(pixels.data(), game_resolution, full_hd, expanded);
      ui.draw_hd_text(spec, snapshot, expanded.data());
      image = &expanded;
    }
    if (!present_image) return *image;
    gl_active_texture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, present.tex);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, output.w, output.h, GL_RGBA, GL_UNSIGNED_BYTE, image->data());
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, present.fbo);
    const auto size = window.pixels();
    const auto fit = fit_picture(output, size);
    const auto x = (size.w - fit.w) / 2, y = (size.h - fit.h) / 2;
    blit(0, 0, output.w, output.h, x, y, x + fit.w, y + fit.h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    SDL_GL_SwapWindow(window.window);
    return *image;
  }

  void capture(const std::filesystem::path& path, const std::vector<std::uint8_t>& bottom_up) const {
    std::vector<std::uint8_t> pixels_top(bottom_up.size());
    const auto stride = output.w * 4;
    for (int y = 0; y < output.h; ++y)
      std::copy_n(bottom_up.data() + (output.h - 1 - y) * stride, stride, pixels_top.data() + y * stride);
    if (!stbi_write_png(path.string().c_str(), output.w, output.h, 4, pixels_top.data(), stride))
      throw std::runtime_error("could not write native capture " + path.string());
  }
};

int run_window(const CampaignSpec& spec, Session& session, const LaunchOptions& options) {
  Window window(options.hd);
  ps1_init();
  NativeScene scene;
  NativeInterface ui(spec.tables.value("interface_root", std::string("res://assets/games/roof_market_verification/")));
  std::set<std::string> reviewed;
  for (const auto& resource : ui.missing_resources())
    std::cerr << "Pending approved presentation resource " << resource << '\n';
  Picture picture(options.hd ? full_hd : game_resolution);
  NativeInput input;
  InputFrame last_input;
  NativeAudio audio(spec, options.fast);
  double accumulator = 0.0;
  constexpr double step = 1.0 / ticks_per_second;
  std::uint64_t prior = SDL_GetTicksNS(), ticks = 0;
  bool active = true;
  while (active) {
    SDL_Event event;
    const auto pad_mask = pad_actions(window.pad);
    while (SDL_PollEvent(&event)) {
      switch (event.type) {
      case SDL_EVENT_QUIT: case SDL_EVENT_WINDOW_CLOSE_REQUESTED: active = false; break;
      case SDL_EVENT_KEY_DOWN: case SDL_EVENT_KEY_UP:
        if (event.key.scancode < SDL_SCANCODE_COUNT)
          input.keyboard[event.key.scancode] = event.key.down;
        break;
      case SDL_EVENT_MOUSE_MOTION:
        input.pointer = {event.motion.x, event.motion.y};
        break;
      case SDL_EVENT_MOUSE_BUTTON_DOWN: case SDL_EVENT_MOUSE_BUTTON_UP:
        input.pointer = {event.button.x, event.button.y};
        if (event.button.button == SDL_BUTTON_LEFT) input.mouse = event.button.down;
        break;
      case SDL_EVENT_WINDOW_FOCUS_LOST:
        // A bounded input replay owns its clock. Keep ordinary live focus handling unchanged.
        if (options.ticks && !options.input.empty()) break;
        input.focused = false;
        input.keyboard.fill(false);
        input.mouse = false;
        input.merge(0);
        if (session.snapshot().screen == Screen::Play && !options.fast) {
          InputFrame back;
          back.pressed = back.held = bit(Action::Back);
          session.step(back);
          ++ticks;
        }
        audio.apply(spec, session.snapshot(), false, ticks);
        input.pressed = input.released = 0;
        break;
      case SDL_EVENT_WINDOW_FOCUS_GAINED: input.focused = true; break;
      case SDL_EVENT_GAMEPAD_ADDED:
        if (!window.pad) window.pad = SDL_OpenGamepad(event.gdevice.which);
        break;
      case SDL_EVENT_GAMEPAD_REMOVED:
        if (window.pad && !SDL_GamepadConnected(window.pad)) {
          SDL_CloseGamepad(window.pad);
          window.pad = nullptr;
        }
        break;
      default: break;
      }
      input.merge(input.focused ? pad_mask : 0);
    }
    if (!active) break;
    input.merge(input.focused ? pad_mask : 0);
    const auto now = SDL_GetTicksNS();
    if (options.fast) accumulator = step * 120;
    else if (input.focused) accumulator += std::min(.10, (now - prior) * 1e-9);
    else accumulator = 0.0;
    prior = now;
    while (accumulator >= step && (!options.ticks || ticks < options.ticks)) {
      last_input = input.take(window, picture.output);
      session.step(last_input);
      audio.apply(spec, session.snapshot(), input.focused, ticks + 1);
      accumulator -= step;
      ++ticks;
    }
    const auto snapshot = session.snapshot();
    if (!options.review.empty() && (options.review_cell.empty() || options.review_cell == snapshot.cell)
        && snapshot.screen == Screen::Play && snapshot.presentation_phase.empty()
        && reviewed.insert(snapshot.cell).second) {
      auto camera = options;
      for (const auto& [mode, suffix] : {std::pair{CameraMode::Gameplay,"follow"},
                                        std::pair{CameraMode::MatchedCell,"match"},
                                        std::pair{CameraMode::InspectCell,"inspect"}}) {
        camera.camera = mode;
        const auto& pixels = picture.draw(window, scene, ui, spec, snapshot, camera, last_input);
        const auto base = options.review / (snapshot.cell + "-" + suffix);
        picture.capture(base.string()+".png", pixels);
        // Store the exact camera and pose inputs alongside each native frame.
        const auto lens = view_camera(spec,snapshot,mode);
        const auto matrix = [](const glm::mat4& m) {
          Json rows = Json::array();
          for (int i=0;i<4;++i) rows.push_back({m[0][i],m[1][i],m[2][i],m[3][i]});
          return rows;
        };
        const auto actor = [](const Pose& p) {
          return Json{{"id",p.id},{"cell",p.cell},{"phase",p.phase},{"visible",p.visible},
                      {"position",{p.position.x,p.position.y,p.position.z}},
                      {"velocity",{p.velocity.x,p.velocity.y,p.velocity.z}},{"facing",p.facing}};
        };
        Json actors=Json::array();
        for (const auto& pose:snapshot.poses) actors.push_back(actor(pose));
        std::ofstream record(base.string()+".json");
        record << Json{{"cell",snapshot.cell},{"stage",snapshot.stage},{"frame",ticks},{"mode",suffix},
                       {"tick",snapshot.tick},{"visit",snapshot.visit},{"screen_ticks",snapshot.screen_ticks},
                       {"form",static_cast<int>(snapshot.form)},{"motion",static_cast<int>(snapshot.motion)},
                       {"view_rows",matrix(lens.view)},{"projection_rows",matrix(lens.proj)},
                       {"size",{lens.w,lens.h}},{"courier",actor(snapshot.courier)},{"poses",actors}}.dump();
        record.close();
        if (!record) throw std::runtime_error("could not record inspection metadata");
      }
    }
    const auto& image = picture.draw(window, scene, ui, spec, snapshot, options, last_input);
    if (!options.review.empty() && snapshot.screen == Screen::Ending &&
        reviewed.insert("Ending").second)
      picture.capture(options.review / "Ending.png", image);
    if (options.ticks && ticks >= options.ticks) {
      if (options.jar_study && snapshot.cell == "1-2-A") {
        // This pose exists only in the inspection capture. Keep the normal frame onscreen.
        const auto& jar = spec.encounters.at("1-2-A-E01");
        if (jar.kind != "jar_threat" || jar.cell != snapshot.cell)
          throw std::runtime_error("--jar-study requires the authored 1-2-A jar threat");
        const auto& trajectory = jar.data.at("trajectory");
        const auto& mouth = trajectory.at("mouth_xyz");
        const Pose jar_pose{jar.id, jar.cell, jar.kind,
                            {mouth.at(0).get<double>(), mouth.at(1).get<double>(), mouth.at(2).get<double>()},
                            {}, jar.data.at("dir_initial_x").get<double>(), true};
        auto study = snapshot;
        const auto existing = std::find_if(study.poses.begin(), study.poses.end(),
                                           [&](const Pose& pose) { return pose.id == jar.id; });
        if (existing == study.poses.end()) study.poses.push_back(jar_pose);
        else *existing = jar_pose;
        picture.capture(options.capture, picture.draw(window, scene, ui, spec, study, options, last_input, false));
      } else if (!options.capture.empty()) {
        picture.capture(options.capture, image);
      }
      constexpr std::array names{"title", "loading", "play", "pause", "keys", "game-over", "ending"};
      const auto screen = names.at(static_cast<std::size_t>(snapshot.screen));
      if (!options.expect_screen.empty() && options.expect_screen != screen)
        throw std::runtime_error(std::string("expected screen ") + options.expect_screen + ", observed " + screen);
      if (!options.expect_stage.empty() && options.expect_stage != snapshot.stage)
        throw std::runtime_error("expected stage " + options.expect_stage + ", observed " + snapshot.stage);
      return 0;
    }
    SDL_Delay(1);
  }
  return options.ticks ? 2 : 0;
}

} // namespace

int run_native_view(const CampaignSpec& spec, Session& session) {
  return run_window(spec, session, LaunchOptions{});
}

int native_entry(int argc, char** argv) {
  try {
    if (argc == 2 && std::string_view(argv[1]) == "--autoplay") return autoplay();
    if (argc == 2 && std::string_view(argv[1]) == "--runtime-checks") {
      const auto errors = runtime_checks();
      for (const auto& error : errors) std::cerr << error << '\n';
      if (errors.empty()) std::cout << "Roof Market runtime checks passed\n";
      return errors.empty() ? 0 : 1;
    }
    LaunchOptions options;
    bool decimal_ticks = false, match_camera = false;
    for (int i = 1; i < argc; ++i) {
      const std::string flag = argv[i];
      const auto argument = [&]() {
        if (++i >= argc) throw std::runtime_error("missing value for " + flag);
        return std::string(argv[i]);
      };
      if (flag == "--data") options.data = argument();
      else if (flag == "--profile") options.profile = argument();
      else if (flag == "--input") options.input = argument();
      else if (flag == "--report") options.report = argument();
      else if (flag == "--capture") options.capture = argument();
      else if (flag == "--review") options.review = argument();
      else if (flag == "--review-cell") options.review_cell = argument();
      else if (flag == "--ticks") {
        const auto value = argument();
        options.ticks = std::stoull(value);
        decimal_ticks = value.find_first_not_of("0123456789") == std::string::npos;
      }
      else if (flag == "--expect-screen") options.expect_screen = argument();
      else if (flag == "--expect-stage") options.expect_stage = argument();
      else if (flag == "--fast") options.fast = true;
      else if (flag == "--jar-study") options.jar_study = true;
      else if (flag == "--hd-text") options.hd = true;
      else if (flag == "--camera") {
        const auto value = argument();
        match_camera = value == "match";
        if (match_camera) options.camera = CameraMode::MatchedCell;
        else if (value == "inspect") options.camera = CameraMode::InspectCell;
        else if (value != "follow") throw std::runtime_error("camera must be follow, match or inspect");
      } else {
        throw std::runtime_error("unrecognized verification argument " + flag);
      }
    }
    if (options.jar_study &&
        (!options.fast || options.input.empty() || !decimal_ticks || !options.ticks ||
         options.capture.empty() || !match_camera))
      throw std::runtime_error("--jar-study requires --fast, --input, positive decimal --ticks, --capture and --camera match");
    if (options.jar_study && !std::filesystem::is_regular_file(options.input))
      throw std::runtime_error("--jar-study requires an input trace file");
    if (options.fast && (options.input.empty() || !options.ticks))
      throw std::runtime_error("--fast requires --input and --ticks");
    if (!options.capture.empty() && !options.ticks)
      throw std::runtime_error("--capture requires --ticks");
    if ((!options.expect_screen.empty() || !options.expect_stage.empty()) && !options.ticks)
      throw std::runtime_error("screen and stage assertions require --ticks");
    options.profile = artifact(options.profile);
    if (!options.report.empty()) options.report = artifact(options.report);
    if (!options.capture.empty()) options.capture = artifact(options.capture);
    if (options.jar_study && std::filesystem::is_directory(options.capture))
      throw std::runtime_error("--jar-study requires a capture file path");
    if (!options.review.empty()) {
      options.review = artifact(options.review);
      std::filesystem::create_directories(options.review);
    }
    const auto spec = load_campaign(options.data);
    Session session(spec, options.profile.string());
    session.configure_verification(options.hd, options.input.string(), options.report.string());
    return run_window(spec, session, options);
  } catch (const std::exception& error) {
    std::cerr << "Roof Market verification: " << error.what() << '\n';
    return 1;
  }
}

} // namespace roof_market
