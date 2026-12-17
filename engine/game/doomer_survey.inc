#include "doomer_sim.h"

namespace DoomerSurvey {
namespace fs = std::filesystem;
using glm::vec3;

struct Cell {
  std::string id;
  vec3 eye;
};

static std::vector<Cell> read_cells(const std::string& stage) {
  const auto path = res_path("res://work/cinder-split/" + stage + "-survey-v4.json");
  const auto survey = read_json(path);
  const auto& rows = survey.at("cells");
  if (survey.at("rows") != 3 || survey.at("cols") != 3 || !rows.is_array() || rows.size() != 9)
    throw std::runtime_error(path + ": expected a 3 by 3 survey");

  std::vector<Cell> cells;
  std::set<std::string> ids;
  for (const auto& row : rows) {
    const int col = row.at("col").get<int>(), index = row.at("row").get<int>();
    if (col < 0 || col >= 3 || index < 0 || index >= 3)
      throw std::runtime_error(path + ": invalid row or column");
    const auto id = stage + "-" + char('A' + col) + char('1' + index);
    const int x = 8 + 16 * col, z = 8 + 16 * index;
    const auto camera = "Plan from (" + std::to_string(x) + ",32," + std::to_string(z) +
                        "), down, north up, 16 m square";
    const auto bounds = "X " + std::to_string(x - 8) + " to " + std::to_string(x + 8) +
                        " m, Z " + std::to_string(z - 8) + " to " + std::to_string(z + 8) + " m";
    if (row.at("id") != id || row.at("camera") != camera || row.at("bounds") != bounds ||
        !ids.insert(id).second)
      throw std::runtime_error(path + ": invalid calibration for " + id);
    cells.push_back({id, vec3(x, 32, z)});
  }
  return cells;
}

struct Capture {
  static constexpr int Size = 1024;
  Target target = target_create(Size, Size);
  std::vector<uint8_t> pixels = std::vector<uint8_t>(Size * Size * 4);

  ~Capture() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDeleteFramebuffers(1, &target.fbo);
    glDeleteTextures(1, &target.tex);
    glDeleteRenderbuffers(1, &target.depth);
  }

  void write(const Doomer::Runtime& runtime, const Game& game, const Cell& cell,
             bool angle, const fs::path& out) {
    View view = runtime.world.env;
    view.w = view.h = Size;
    view.snap_off = true;
    view.fog.z = 0;
    const vec3 centre(cell.eye.x, 0, cell.eye.z);
    if (angle) {
      vec3 offset(7, 18, 8);
      for (const auto& actor : runtime.enemies)
        if (actor.id == cell.id) offset = vec3(0, 18, 0) + actor.normal * 9.f;
      view.view = glm::lookAt(centre + offset, centre + vec3(0, 1, 0), vec3(0, 1, 0));
      view.proj = glm::perspective(glm::radians(65.f), 1.f, .045f, 120.f);
    } else {
      // +X points right and -Z points up. At 1024 px, 16 m gives exactly 64 px/m.
      view.view = glm::lookAt(cell.eye, centre, vec3(0, 0, -1));
      view.proj = glm::ortho(-8.f, 8.f, -8.f, 8.f, .045f, 120.f);
    }
    glBindFramebuffer(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, Size, Size);
    ps1_begin(view);
    runtime.draw(game, view.view);
    ps1_end();
    glReadPixels(0, 0, Size, Size, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    stbi_flip_vertically_on_write(1);
    const auto path = (out / (cell.id + (angle ? "-angle.png" : "-top.png"))).string();
    if (!stbi_write_png(path.c_str(), Size, Size, 4, pixels.data(), Size * 4))
      throw std::runtime_error("could not write " + path);
  }
};

static int run(const fs::path& out) {
  try {
    const auto library = Lib::read(Lib::PROMPTS, json::object());
    const auto& records = library.at("game");
    std::string key = "doomer shooter";
    Doomer::Runtime stages[2];
    std::vector<Cell> cells[2];
    for (int i = 0; i < 2; ++i) {
      const std::string stage = i == 0 ? "L1" : "L2";
      const auto found = records.find(key);
      if (found == records.end() || !found->contains("doomer_shooter"))
        throw std::runtime_error("missing saved " + stage + " Doomer project '" + key + "' in " + Lib::PROMPTS);
      if (!stages[i].configure(*found, false) || stages[i].stage.number != i + 1)
        throw std::runtime_error("invalid saved Doomer " + stage + " project '" + key + "'");
      cells[i] = read_cells(stage);
      key = Lib::norm(stages[i].stage.next);
    }

    if (fs::exists(out) && (!fs::is_directory(out) || !fs::is_empty(out)))
      throw std::runtime_error("output directory must be empty: " + out.string());
    fs::create_directories(out);
    Capture capture;
    glBindFramebuffer(GL_FRAMEBUFFER, capture.target.fbo);
    if (!capture.target.fbo || glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
      throw std::runtime_error("could not create the native survey framebuffer");

    Game game;
    for (int i = 0; i < 2; ++i) {
      auto& runtime = stages[i];
      const std::string stage = i == 0 ? "L1" : "L2";
      // Keep the same fitted scene for both views. Hide only the surveyed lid
      // on this private runtime before its render meshes are assembled.
      for (auto& box : runtime.stage.boxes)
        if (box.id == stage + "-roof") box.visible = false;
      runtime.prepare_render();
      runtime.spawn(game);
      runtime.held_model = nullptr; // No first-person viewmodel in survey cameras.
      gl_upload(1e9);
      const auto loaded = std::count_if(runtime.sentinel_models.begin(), runtime.sentinel_models.end(),
                                        [](const Model* model) { return model != nullptr; });
      if (loaded != 3)
        fprintf(stderr, "doomer_survey: %s has %d/3 loaded Sentinel models\n", stage.c_str(), int(loaded));
      for (const auto& cell : cells[i]) {
        capture.write(runtime, game, cell, false, out);
        capture.write(runtime, game, cell, true, out);
      }
      printf("doomer_survey: %s wrote 18 images (%zu fitted GLB instances, %d/3 Sentinel models)\n",
             stage.c_str(), runtime.world.items.size(), int(loaded));
    }
    return 0;
  } catch (const std::exception& e) {
    fprintf(stderr, "doomer_survey: %s\n", e.what());
    return 2;
  }
}
}
