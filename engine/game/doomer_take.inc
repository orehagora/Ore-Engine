// Include at file scope in sim.cpp, after pic().
#include "doomer_sim.h"
#include <SDL3/SDL_keyboard.h>
#include <array>
#include <stdexcept>

namespace DoomerTake {
constexpr float Dt = 1.0f / 60;

static const char* screen_name(Doomer::Screen screen) {
  switch (screen) {
    case Doomer::Screen::Title: return "title";
    case Doomer::Screen::Gameplay: return "gameplay";
    case Doomer::Screen::Results: return "results";
  }
  return "unknown";
}

static const char* activity_name(Doomer::Activity activity) {
  switch (activity) {
    case Doomer::Activity::Ready: return "ready";
    case Doomer::Activity::Playing: return "playing";
    case Doomer::Activity::Recovering: return "recovering";
    case Doomer::Activity::Loading: return "loading";
    case Doomer::Activity::Paused: return "paused";
    case Doomer::Activity::LoadFailed: return "load_failed";
  }
  return "unknown";
}

static glm::vec2 pair(const json& data) {
  if (!data.is_array() || data.size() != 2)
    throw std::runtime_error("expected a pair of numbers");
  glm::vec2 result(data[0].get<float>(), data[1].get<float>());
  if (!std::isfinite(result.x) || !std::isfinite(result.y))
    throw std::runtime_error("pair must be finite");
  return result;
}

struct Condition {
  std::string screen, activity;
  int stage = 0;

  bool active() const { return !screen.empty() || !activity.empty() || stage != 0; }
  bool matches(const Doomer::HudState& hud) const {
    return (screen.empty() || screen == screen_name(hud.screen)) &&
           (activity.empty() || activity == activity_name(hud.activity)) &&
           (!stage || stage == hud.stage);
  }
};

struct Segment {
  std::string name;
  int ticks;
  std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
  glm::vec2 mouse{0}, steer{0}, aim_deg{0};
  bool steering, aiming, fire, retry, arrive, jump_on_z;
  float radius, launch_z;
  Condition until;

  explicit Segment(const json& row)
      : name(row.at("name").get<std::string>()), ticks(row.at("ticks").get<int>()),
        steering(row.contains("steer_xz")), aiming(row.contains("aim_deg")),
        fire(row.value("fire", false)), retry(row.value("retry", false)),
        arrive(row.value("arrive", steering && !row.contains("until"))),
        jump_on_z(row.contains("jump_at_z")), radius(row.value("radius", 0.12f)),
        launch_z(row.value("jump_at_z", 0.0f)) {
    if (!row.at("ticks").is_number_integer() || ticks < 1 || ticks > 360000 ||
        !std::isfinite(radius) || radius < 0.045f || radius > 5.0f ||
        !std::isfinite(launch_z))
      throw std::runtime_error("invalid ticks, steer radius or launch coordinate");
    if (steering) steer = pair(row.at("steer_xz"));
    if (aiming) aim_deg = pair(row.at("aim_deg"));
    if (row.contains("mouse")) mouse = pair(row.at("mouse"));
    if (row.contains("keys")) {
      const auto& names = row.at("keys");
      if (!names.is_array()) throw std::runtime_error("keys must be an array");
      for (const auto& key : names) {
        const auto code = SDL_GetScancodeFromName(key.get<std::string>().c_str());
        if (code <= SDL_SCANCODE_UNKNOWN || code >= SDL_SCANCODE_COUNT)
          throw std::runtime_error("unknown key " + key.dump());
        keys[code] = 1;
      }
    }
    if (row.value("jump", false)) keys[SDL_SCANCODE_SPACE] = 1;
    if (row.value("interact", false)) keys[SDL_SCANCODE_E] = 1;
    if (row.value("confirm", false) || retry) keys[SDL_SCANCODE_RETURN] = 1;
    if (row.contains("until")) {
      const auto& cond = row.at("until");
      until = {cond.value("screen", ""), cond.value("activity", ""), cond.value("stage", 0)};
      if (!until.active() || until.stage < 0 || until.stage > 2)
        throw std::runtime_error("invalid or empty until condition");
    }
    if ((arrive && (!steering || until.active())) ||
        (steering && (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_A] ||
                      keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_D])) ||
        (jump_on_z && keys[SDL_SCANCODE_SPACE]) ||
        (aiming && mouse != glm::vec2(0)))
      throw std::runtime_error("conflicting steer, aim or jump input");
  }
};

// Ore yaw zero faces north (-Z), with mouse X decreasing yaw. Read the
// resulting yaw every tick and feed the next correction through Game::look.
static void aim(Game& game, float yaw, float pitch) {
  if (game.look_speed <= 0) throw std::runtime_error("mouse look sensitivity is zero");
  const float turn = std::remainder(yaw - game.yaw, glm::radians(360.0f));
  const float rise = pitch - game.pitch;
  const float cap = glm::radians(12.0f);
  game.look({-std::clamp(turn, -cap, cap) / game.look_speed,
             -std::clamp(rise, -cap, cap) / game.look_speed * (game.invert_y ? -1 : 1)});
}

static glm::vec2 xz(glm::vec3 point) { return {point.x, point.z}; }

static void steer(Game& game, const Segment& segment,
                  std::array<uint8_t, SDL_SCANCODE_COUNT>& keys) {
  const glm::vec2 delta = segment.steer - xz(game.player.position);
  const float distance = glm::length(delta);
  if (distance <= segment.radius) return;
  const glm::vec2 direction = delta / distance;
  if (!segment.aiming && segment.mouse == glm::vec2(0))
    aim(game, std::atan2(-direction.x, -direction.y), 0.0f);
  const float speed_towards = glm::dot(xz(game.player.velocity), direction);
  // Reserve the displacement during the approved five-tick ground stop.
  if (segment.arrive && distance <= segment.radius * 0.5f +
                                       std::max(speed_towards, 0.0f) * (2.0f * Dt)) return;
  const glm::vec2 forward(-std::sin(game.yaw), -std::cos(game.yaw));
  const glm::vec2 right(-forward.y, forward.x);
  const float front = glm::dot(forward, direction);
  const float side = glm::dot(right, direction);
  constexpr float DiagonalCut = 0.38268343f; // sin(22.5 degrees)
  if (!segment.aiming && segment.mouse == glm::vec2(0)) {
    if (front >= 0.9999619f) keys[SDL_SCANCODE_W] = 1; // within half a degree
  } else {
    keys[SDL_SCANCODE_W] = front > DiagonalCut;
    keys[SDL_SCANCODE_S] = front < -DiagonalCut;
    keys[SDL_SCANCODE_D] = side > DiagonalCut;
    keys[SDL_SCANCODE_A] = side < -DiagonalCut;
  }
}

struct Capture {
  Target target{};
  std::vector<uint8_t> pixels;
  static constexpr int W = Doomer::Width, H = Doomer::Height;

  ~Capture() {
    if (!target.fbo) return;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &target.fbo);
    glDeleteTextures(1, &target.tex);
    glDeleteRenderbuffers(1, &target.depth);
  }
  void open() {
    pixels.resize(W * H * 4);
    target = target_create(W, H);
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
    if (!target.fbo || glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
      throw std::runtime_error("could not create the native recording framebuffer");
  }
  void write(Game& game, Doomer::Screen screen, const std::filesystem::path& out, int frame) {
    if (screen == Doomer::Screen::Gameplay) {
      const glm::mat4 cam = camera(game);
      View view = game.level.env;
      Clock::env(game, view);
      view.view = glm::inverse(cam);
      // Use main.cpp's native Doomer projection and pic()'s readback path.
      view.proj = glm::perspective(glm::radians(Doomer::VerticalFov), float(W) / H, .045f, 120.0f);
      view.w = W;
      view.h = H;
      glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
      glViewport(0, 0, W, H);
      ps1_begin(view);
      game.draw(view.view);
      ps1_end();
      hand_draw(game, cam);
      glReadPixels(0, 0, W, H, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    } else {
      std::fill(pixels.begin(), pixels.end(), 0); // main.cpp's HUD-only title and results
    }
    hud_draw(game, pixels.data(), W, H, {-1.0f, -1.0f});
    for (size_t i = 3; i < pixels.size(); i += 4) pixels[i] = 255;
    char filename[32];
    snprintf(filename, sizeof filename, "frame_%08d.png", frame);
    stbi_flip_vertically_on_write(1);
    if (!stbi_write_png((out / filename).string().c_str(), W, H, 4, pixels.data(), W * 4))
      throw std::runtime_error("could not write " + (out / filename).string());
  }
};

static int run(const std::string& script_path, const std::string& out_path, bool fast) {
  try {
    const json script = read_json(script_path);
    const std::string prompt = script.at("prompt").get<std::string>();
    const auto& rows = script.at("segments");
    if (prompt.empty() || !rows.is_array() || rows.empty())
      throw std::runtime_error("expected a prompt and a nonempty segments array");
    std::vector<Segment> segments;
    for (const auto& row : rows) segments.emplace_back(row);
    fast = fast || !script.value("capture", true);
    const json resolved = Lib::resolve("game", prompt, true);
    json record = resolved.at("rec");
    if (resolved.value("status", "") != "exact" || !record.contains("doomer_shooter") ||
        record.at("doomer_shooter").value("stage", "") != "L1")
      throw std::runtime_error("prompt must resolve to the saved native L1 project: " + prompt);

    const std::filesystem::path out(out_path);
    if (std::filesystem::exists(out) && !std::filesystem::is_empty(out))
      throw std::runtime_error("output directory must be empty: " + out_path);
    std::filesystem::create_directories(out);
    std::ofstream trace(out / "trace.jsonl", std::ios::binary);
    if (!trace) throw std::runtime_error("could not open trace.jsonl");

    GodotRng rng(script.value("seed", std::uint64_t{42}));
    std::array<uint8_t, SDL_SCANCODE_COUNT> keys{};
    json events = json::array();
    Game game;
    struct ReleaseGame {
      Game& game;
      ~ReleaseGame() { game.free_all(); }
    } release{game};
    quiet(game, rng);
    game.happened = [&](const std::string& event, const std::string& what) {
      events.push_back({event, what});
    };
    game.sfx = [&](const std::string& cue) { events.push_back({"sfx", cue}); };
    game.ready();
    game.set_ai(false);
    game.keys = keys.data();
    calm(record); // normal worker show() preparation
    auto level = Game::prepare(record);
    hud_preload_menu(level.rec);
    gl_upload(1e9);
    game.load_record(std::move(level));
    if (game.doomer) {
      const auto& sim = *game.doomer;
      fprintf(stderr,"Doomer take L%d: %zu world models, held '%s' (%zu nodes), %zu sentries loaded\n",
              sim.stage.number, sim.world.items.size(), sim.stage.held_glb.c_str(),
              sim.held_model ? sim.held_model->nodes.size() : size_t(0),
              size_t(std::count_if(sim.sentinel_models.begin(),sim.sentinel_models.end(),
                               [](const auto* m){ return m != nullptr; })));
    }
    if (!game.doomer_hud()) throw std::runtime_error("native Doomer HUD state unavailable after load");

    Capture capture;
    if (!fast) capture.open();
    int tick = 0;
    bool held_confirm = false;
    bool held_escape = false;
    for (const auto& segment : segments) {
      bool complete = false;
      bool jumped = false;
      for (int local = 0; local < segment.ticks; ++local, ++tick) {
        const Doomer::HudState before = *game.doomer_hud();
        keys = segment.keys;
        if (before.screen == Doomer::Screen::Gameplay &&
            before.activity == Doomer::Activity::Playing) {
          if (segment.aiming)
            aim(game, glm::radians(segment.aim_deg.x), glm::radians(segment.aim_deg.y));
          else if (segment.mouse != glm::vec2(0))
            game.look(segment.mouse);
          if (segment.steering) steer(game, segment, keys);
          if (segment.jump_on_z && !jumped && game.player.position.z <= segment.launch_z) {
            keys[SDL_SCANCODE_SPACE] = 1;
            jumped = true;
          }
        }
        const bool confirm = keys[SDL_SCANCODE_RETURN] || keys[SDL_SCANCODE_KP_ENTER] ||
                             keys[SDL_SCANCODE_SPACE];
        const bool activate = confirm && !held_confirm &&
            (before.screen == Doomer::Screen::Results ||
             (before.screen == Doomer::Screen::Title && !segment.retry));
        held_confirm = confirm;
        game.accept = activate;
        const bool escape = keys[SDL_SCANCODE_ESCAPE];
        if (escape && !held_escape && before.screen == Doomer::Screen::Gameplay)
          game.doomer_pause(before.activity == Doomer::Activity::Loading || !game.pause_on);
        held_escape = escape;
        const auto down = [&](int key) { return keys[key] ? 1.0f : 0.0f; };
        game.doomer_input({down(SDL_SCANCODE_D) - down(SDL_SCANCODE_A),
                           down(SDL_SCANCODE_W) - down(SDL_SCANCODE_S)},
                          keys[SDL_SCANCODE_SPACE], segment.fire, keys[SDL_SCANCODE_R]);
        step(game, Dt);
        gl_upload(1e9);
        const auto* current = game.doomer_hud();
        if (!current) throw std::runtime_error("native Doomer HUD state lost during " + segment.name);
        const auto hud = *current;
        // Retry commits a load before the first frame of the new stage.
        const bool accepted = activate && before.activity == Doomer::Activity::Ready &&
            (before.screen != hud.screen || (before.screen == Doomer::Screen::Results &&
                                            hud.activity == Doomer::Activity::Loading));
        const glm::vec3 pos = game.player.position;
        const glm::vec3 velocity = game.player.velocity;
        const int frame = !fast && tick % 2 == 0 ? tick / 2 : -1;
        trace << json({
            {"tick", tick}, {"segment", segment.name}, {"segment_tick", local},
            {"frame", frame}, {"position", {pos.x, pos.y, pos.z}},
            {"velocity", {velocity.x, velocity.y, velocity.z}}, {"yaw", game.yaw},
            {"pitch", game.pitch}, {"health", hud.health}, {"ammo", hud.ammo},
            {"reload_tick", hud.reload_tick}, {"damage_ticks", hud.damage_ticks},
            {"screen", screen_name(hud.screen)}, {"activity", activity_name(hud.activity)},
            {"stage", hud.stage}, {"clock_ticks", hud.elapsed_ticks}, {"assisted", hud.assisted},
            {"input", {{"w", keys[SDL_SCANCODE_W] != 0}, {"a", keys[SDL_SCANCODE_A] != 0},
                       {"s", keys[SDL_SCANCODE_S] != 0}, {"d", keys[SDL_SCANCODE_D] != 0},
                       {"jump", keys[SDL_SCANCODE_SPACE] != 0}, {"interact", keys[SDL_SCANCODE_E] != 0},
                       {"reload", keys[SDL_SCANCODE_R] != 0}, {"activate", activate},
                       {"accepted", accepted}, {"fire", segment.fire}}},
            {"events", events}
        }).dump() << '\n';
        if (!trace) throw std::runtime_error("could not write trace.jsonl");
        events.clear();
        if (frame >= 0) capture.write(game, hud.screen, out, frame);
        if (hud.activity == Doomer::Activity::LoadFailed)
          throw std::runtime_error("native stage load failed during " + segment.name);
        if ((segment.until.active() && segment.until.matches(hud)) ||
            (segment.arrive && hud.activity == Doomer::Activity::Playing &&
             glm::distance(xz(pos), segment.steer) <= segment.radius &&
             glm::length(xz(velocity)) <= 0.12f)) {
          ++tick;
          complete = true;
          break;
        }
      }
      if (!complete && (segment.until.active() || segment.arrive))
        throw std::runtime_error("timed out in " + segment.name + " at tick " + std::to_string(tick));
    }
    trace.close();
    if (!trace) throw std::runtime_error("could not finish trace.jsonl");
    printf("doomer_take: %d ticks, %d PNGs, %s\n", tick, fast ? 0 : (tick + 1) / 2, out_path.c_str());
    return 0;
  } catch (const std::exception& e) {
    fprintf(stderr, "doomer_take: %s\n", e.what());
    return 2;
  }
}
} // namespace DoomerTake
