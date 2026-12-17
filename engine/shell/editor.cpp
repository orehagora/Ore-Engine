// Stage 5a, new in Ore Engine (no Godot counterpart): the editor beside the stream screen (F2 / the Play button),
// bug notes pinned to the game, the room or the streamer (F3 for a quick one while playing) and a code editor for the workers'
// sources whose Save starts the shell's live rebuild.
#include "shell.h"
#include <shellapi.h>
#include "chrome.h"
#include "grid_level.h"
#include "library.h"
#include "log.h"
#include "streamer_thumbnails.h"
#include "usage_display.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <imgui_stdlib.h>
#include <stb_image_write.h>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <regex>
#include <set>
#include <sstream>
namespace fs = std::filesystem;

bool g_editor;
float g_play_at[2];
std::string g_notes_dir;
Note g_note;
Code g_code;
std::function<void()> g_in_frame;
bool g_layout_reset;
BuildResult g_build_result[2];
static bool g_quick;      // the quick note box is up (F3)
static ImFont* g_code_font;
static ImFont* g_studio_heading;
void editor_set_fonts(ImFont* code, ImFont* heading) { g_code_font = code, g_studio_heading = heading; }
float g_rect[2][4]; // each worker's picture on screen (x, y, w, h)

void editor_area_rect(int i, float x, float y, float w, float h) { g_rect[i][0] = x, g_rect[i][1] = y, g_rect[i][2] = w, g_rect[i][3] = h; }

static std::string read_all(const std::string& p) {
  std::ifstream f(p, std::ios::binary);
  std::stringstream s;
  s << f.rdbuf();
  return s.str();
}
// Written beside and moved over the old file: a crash mid-write never leaves half a note or half a source file.
static bool write_atomic(const std::string& p, const std::string& text) {
  std::string tmp = p + ".ore_tmp";
  {
    std::ofstream f(tmp, std::ios::binary);
    if (!(f << text)) return false;
  }
  for (int i = 0; i < 20; i++) { // a worker reading the old file (the level editor's record) makes the move fail a moment
    if (MoveFileExA(tmp.c_str(), p.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
    Sleep(5);
  }
  return false;
}
static std::string stamp(const char* fmt) {
  time_t t = time(nullptr);
  tm lt;
  localtime_s(&lt, &t);
  char s[32];
  strftime(s, sizeof s, fmt, &lt);
  return s;
}

// ---------- bug notes ----------
static const char* prompt_of(const char* area) { // what the area's prompt box holds now
  for (auto& w : g_workers)
    for (auto& p : w.shm->h.prompts)
      if (!strcmp(p.area, area)) return p.current;
  return "";
}

std::string note_start(const std::string& area) {
  Worker& w = g_workers[area == "game" ? 0 : 1]; // the room worker draws the webcam: the room and the streamer
  fs::create_directories(g_notes_dir + "/open");
  fs::create_directories(g_notes_dir + "/fixed");
  std::string base = g_notes_dir + "/open/" + area + "_" + stamp("%Y%m%d_%H%M%S");
  const std::string first = base;
  for (int i = 2; fs::exists(base + ".json"); i++) base = first + "_" + std::to_string(i); // two in one second
  ShmHeader& h = w.shm->h;
  bool picture = false;
  if (h.width && h.height && h.width * h.height <= (uint32_t)kShmMaxPixels) {
    std::vector<uint8_t> px(w.shm->pixels, w.shm->pixels + h.width * h.height * 4);
    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255; // see-through panes leave alpha below 1
    stbi_flip_vertically_on_write(1);                       // the frame is bottom row first
    picture = stbi_write_png((base + ".png").c_str(), h.width, h.height, 4, px.data(), h.width * 4) != 0;
  }
  nlohmann::ordered_json j;
  j["area"] = area;
  j["text"] = "";
  j["time"] = stamp("%Y-%m-%d %H:%M:%S");
  j["prompt"] = prompt_of(area.c_str());
  if (area == "room") j["streamer_prompt"] = prompt_of("streamer");
  if (area == "streamer") j["room_prompt"] = prompt_of("room");
  j["picture"] = picture ? fs::path(base + ".png").filename().string() : "";
  j["build"] = w.build;
  j["worker_state"] = worker_state_text(w);
  j["worker_status"] = h.status;
  g_note = {base + ".json", "", j};
  write_atomic(g_note.path, j.dump(2));
  log_line("note started: %s", g_note.path.c_str());
  return g_note.path;
}

bool note_set_text(const std::string& text) {
  if (g_note.path.empty()) return false;
  g_note.text = text;
  g_note.j["text"] = text;
  return write_atomic(g_note.path, g_note.j.dump(2));
}

static void note_close() { // an empty note is not a note
  if (!g_note.path.empty() && g_note.text.find_first_not_of(" \t\r\n") == std::string::npos) {
    std::error_code ec;
    fs::remove(g_note.path, ec), fs::remove(fs::path(g_note.path).replace_extension(".png"), ec);
  }
  g_note = {};
}

static bool note_load(const std::string& path) {
  nlohmann::ordered_json j = nlohmann::ordered_json::parse(read_all(path), nullptr, false);
  if (!j.is_object()) return false;
  note_close();
  g_note = {path, j.value("text", ""), j};
  return true;
}

std::vector<std::string> notes_list(const char* folder) {
  std::vector<std::string> v;
  std::error_code ec;
  for (auto& e : fs::directory_iterator(g_notes_dir + "/" + folder, ec))
    if (e.path().extension() == ".json") v.push_back(e.path().string());
  std::sort(v.begin(), v.end());
  return v;
}

bool note_fixed(const std::string& path) {
  fs::create_directories(g_notes_dir + "/fixed");
  std::error_code ec;
  fs::path png = fs::path(path).replace_extension(".png"), to = fs::path(g_notes_dir) / "fixed";
  if (fs::exists(png)) fs::rename(png, to / png.filename(), ec);
  fs::rename(path, to / fs::path(path).filename(), ec);
  if (ec) return false;
  fs::remove(path + ".repair", ec);
  fs::remove(path + ".repairing", ec);
  if (g_note.path == path) g_note = {};
  return true;
}

bool over_streamer(float mx, float my) {
  // shortcut: a fixed box where the webcam frames the streamer (the middle 40%, below the top 15%); ask the room
  // worker for his real screen box if a room ever seats him off-centre
  float* r = g_rect[1];
  return mx >= r[0] + r[2] * 0.3f && mx < r[0] + r[2] * 0.7f && my >= r[1] + r[3] * 0.15f && my < r[1] + r[3];
}

void quick_note(float mx, float my) { // over the streamer on the webcam: the streamer, the rest of the webcam: the room, anywhere else: the game
  float* r = g_rect[1];
  bool room = mx >= r[0] && mx < r[0] + r[2] && my >= r[1] && my < r[1] + r[3] && g_workers[1].shm->h.screen.game_only == 0;
  note_close();
  note_start(!room ? "game" : over_streamer(mx, my) ? "streamer" : "room");
  g_quick = true;
}

// ---------- the code editor ----------
static const char* kCodeDirs[] = {"core", "game", "room"};

bool code_allowed(const std::string& path) {
  std::error_code ec;
  fs::path p = fs::weakly_canonical(fs::absolute(fs::path(path), ec), ec); // .. and links resolved
  if (ec || (p.extension() != ".cpp" && p.extension() != ".h")) return false;
  for (const char* d : kCodeDirs) {
    fs::path root = fs::weakly_canonical(ore_path(d), ec);
    if (ec) continue;
    fs::path rel = p.lexically_relative(root);
    if (!rel.empty() && *rel.begin() != ".." && !rel.is_absolute()) return true;
  }
  return false;
}

static std::string short_name(const std::string& path) { // "game/main.cpp"
  std::error_code ec;
  std::string rel = fs::path(path).lexically_relative(fs::weakly_canonical(ore_path(""), ec)).generic_string();
  return rel.empty() || rel.rfind("..", 0) == 0 ? path : rel;
}

bool code_open(const std::string& path) {
  if (!code_allowed(path)) { g_code.msg = "refused: only .cpp and .h files in engine/core, engine/game and engine/room open here"; return false; }
  std::error_code ec;
  std::string p = fs::weakly_canonical(path, ec).string();
  if (p == g_code.path) return true;
  if (g_code.text != g_code.saved) { g_code.msg = "unsaved changes in " + short_name(g_code.path) + ": Save or Discard first"; return false; }
  std::ifstream f(p, std::ios::binary);
  if (!f) { g_code.msg = "cannot read " + short_name(p); return false; }
  g_code.path = p, g_code.text = g_code.saved = read_all(p), g_code.msg = "", g_code.jump = 0, g_code.mark = 0, g_code.cursor = -1;
  return true;
}

bool code_save() {
  if (g_code.path.empty()) return false;
  if (!code_allowed(g_code.path)) { g_code.msg = "refused: " + g_code.path + " is outside engine/core, engine/game and engine/room"; return false; }
  if (!write_atomic(g_code.path, g_code.text)) { g_code.msg = "cannot write " + short_name(g_code.path); return false; }
  g_code.saved = g_code.text;
  std::string dir = short_name(g_code.path).substr(0, 4);
  g_code.msg = "saved " + stamp("%H:%M:%S") + ": rebuilding " + (dir == "core" ? "the game and the room" : dir == "room" ? "the room" : "the game");
  for (auto& r : g_build_result) r.done = false; // the next result is this save's
  log_line("code editor saved %s", g_code.path.c_str());
  return true;
}

bool code_jump(const BuildError& e) {
  if (!code_open(e.file)) return false;
  g_code.jump = g_code.mark = std::max(e.line, 1);
  size_t at = 0; // the line's first byte: the text cursor goes there
  for (int l = 1; l < g_code.mark; l++) {
    size_t n = g_code.text.find('\n', at);
    if (n == std::string::npos) break;
    at = n + 1;
  }
  g_code.cursor = (int)at, g_editor_focus = "Code";
  return true;
}

// MSVC lines in the build log: "<file>(<line>[,<col>]): [fatal ]error <code>: <text> [<project>]", and the linker's.
void editor_build_done(int i, bool ok) {
  BuildResult& r = g_build_result[i];
  r = {true, ok, stamp("%H:%M:%S"), {}};
  if (ok) return;
  std::ifstream f(ore_path(std::string("build_log/") + g_workers[i].target + ".txt"));
  static const std::regex compile(R"(^\s*(.+?)\((\d+)(?:,\d+)?\)\s*:\s*((?:fatal )?error\s+\w+\s*:.*?)\s*(?:\[[^\]]*\])?\s*$)");
  static const std::regex other(R"(^\s*(.*?(?:error|Error)\s+\w+\d+\s*:.*?)\s*(?:\[[^\]]*\])?\s*$)");
  std::set<std::string> seen; // MSBuild prints each error again in its summary
  std::smatch m;
  for (std::string line; std::getline(f, line);) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (std::regex_match(line, m, compile)) {
      if (seen.insert(m[1].str() + m[2].str() + m[3].str()).second) r.errors.push_back({m[1].str(), std::stoi(m[2].str()), m[3].str()});
    } else if (std::regex_match(line, m, other) && seen.insert(m[1].str()).second) {
      r.errors.push_back({"", 0, m[1].str()});
    }
  }
  if (r.errors.empty()) r.errors.push_back({"", 0, "the build failed with no compiler error line: see engine/build_log/" + std::string(g_workers[i].target) + ".txt"});
}

// ---------- the panels ----------
static void dock_bezel() { chrome::window_bezel(6); } // no strip after the tabs: it never lined up with the frame

static void toolbar() {
  static const char* map_review_error = nullptr;
  if (g_editor && !ImGui::GetIO().WantTextInput &&
      ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_G)) {
    const fs::path report = res_path("res://work/map-reviews/index.html");
    const auto result = reinterpret_cast<INT_PTR>(
        ShellExecuteW(nullptr, L"open", report.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
    map_review_error = result == SE_ERR_FNF || result == SE_ERR_PNF
        ? "Map review missing: work/map-reviews/index.html"
        : result <= 32 ? "Could not open work/map-reviews/index.html" : nullptr;
  }
  if (ImGui::Begin("Editor", nullptr, ImGuiWindowFlags_NoScrollbar)) chrome::window_bezel(7);
  const ImVec2 origin = ImGui::GetCursorScreenPos();
  const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
  auto* draw = ImGui::GetWindowDrawList(); // no strip behind the bar: its controls sit on the framed panel itself
  if (!chrome::icon(draw, chrome::Glyph::Eye, {origin.x + 14, origin.y + 13}, 35) &&
      !chrome::icon(draw, chrome::Glyph::Pick, {origin.x + 14, origin.y + 14}, 64 / 3.f)) // a theme without eye.png shows its logo
    draw->AddRectFilled({origin.x, origin.y + 5}, {origin.x + 6, origin.y + 21}, chrome::accent_surface);
  ImGui::SetCursorScreenPos({origin.x + 34, origin.y});
  ImGui::PushFont(g_studio_heading, 26);
  ImGui::PushStyleColor(ImGuiCol_Text, chrome::text);
  ImGui::TextUnformatted("Ore Studio");
  ImGui::PopStyleColor();
  ImGui::PopFont();
  // the stream mode (only switched here): what the television is and whether the game may change
  static const StreamMode modes[] = {StreamMode::GameEngine, StreamMode::GamePlaying, StreamMode::HudEngine, StreamMode::JustChilling};
  static const char* const tips[] = {"The Ore game on the TV; game prompts, F5 and paid game prompts change it",
                                     "The Ore game on the TV, locked: game prompts wait until Game engine",
                                     "Your own game through OBS: the TV is key green, the game worker stops; game prompts wait",
                                     "Fixed room camera with automatic pacing and gestures"};
  ImGui::SameLine(0, 24);
  for (int i = 0; i < std::size(modes); ++i) {
    if (i) ImGui::SameLine(0, 4);
    if (chrome::button(stream_mode_label(modes[i]), {}, g_stream_mode == modes[i])) set_stream_mode(modes[i]);
    ImGui::SetItemTooltip("%s", tips[i]);
  }
  { // the shell's look: every folder in assets/menus/themes/ (read when the list opens)
    static std::vector<std::pair<std::string, std::string>> themes = theme_list();
    std::string shown = g_theme;
    for (const auto& [id, name] : themes)
      if (id == g_theme) shown = name;
    ImGui::SameLine(0, 12);
    ImGui::SetNextItemWidth(130);
    if (chrome::combo("##theme", shown.c_str())) {
      if (ImGui::IsWindowAppearing()) themes = theme_list();
      for (const auto& [id, name] : themes)
        if (ImGui::Selectable(name.c_str(), id == g_theme)) set_theme(id);
      ImGui::EndCombo();
    }
    ImGui::SetItemTooltip("Theme: the look of Ore's menus (assets/menus/themes/README.md)");
  }
  const float controls = ImGui::CalcTextSize("Reset layout").x + 2 * ImGui::GetStyle().FramePadding.x + 88;
  ImGui::SameLine(std::max(ImGui::GetCursorPosX(), right - controls));
  if (chrome::action("Play", {80, 0})) {
    if (g_lvl.worker < 0) g_editor = false;
    else g_lvl.msg = "leave the level editor first (Leave)"; // the edit view is not the play screen
  }
  g_play_at[0] = (ImGui::GetItemRectMin().x + ImGui::GetItemRectMax().x) / 2, g_play_at[1] = (ImGui::GetItemRectMin().y + ImGui::GetItemRectMax().y) / 2;
  ImGui::SetItemTooltip("Back to the play screen (F2 toggles)\nCtrl+Shift+G: Open map review reports");
  ImGui::SameLine();
  if (chrome::button("Reset layout")) g_layout_reset = true;
  ImGui::SetItemTooltip("the panels back where they started (a moved layout is kept between openings and runs)");
  const ImVec2 divider = ImGui::GetCursorScreenPos();
  draw->AddLine(divider, {divider.x + ImGui::GetContentRegionAvail().x, divider.y}, chrome::rail);
  ImGui::Spacing();
  for (int i = 0; i < 2; ++i) {
    if (i) ImGui::SameLine(0, 24);
    const Worker& w = g_workers[i];
    ImU32 indicator = w.down || w.build_failed ? chrome::danger :
                      w.loading || w.swapping || w.building || !w.proc ? chrome::accent : chrome::ready;
    ImVec2 p = ImGui::GetCursorScreenPos();
    const float y = p.y + ImGui::GetTextLineHeight() / 2;
    draw->AddRectFilled({p.x + 1, y - 3}, {p.x + 7, y + 3}, indicator, 1);
    ImGui::Dummy({8, ImGui::GetTextLineHeight()});
    ImGui::SameLine(0, 5);
    ImGui::Text("%s", i == 0 ? "Game" : "Room");
    ImGui::SameLine();
    ImGui::TextDisabled("%s  /  build %d  /  %.0f fps", worker_state_text(w), w.build, w.fps);
  }
  if (map_review_error) {
    ImGui::SameLine();
    ImGui::TextColored(chrome::color(chrome::warning), "%s", map_review_error);
  } else if (ImGui::GetContentRegionAvail().x >= 660) {
    ImGui::SameLine();
    ImGui::TextDisabled("   F2 Play  /  F3 Quick note");
  }
  ImGui::End();
}

static HANDLE repair_session;
static std::string repair_status;
static std::string repair_path;
static std::string repair_label;
static ULONGLONG next_repair_scan;

bool note_repair_active() { return repair_session != nullptr; }
std::string active_repair_note() { return repair_label; }

static void start_repair(const std::string& path, const std::string& report) {
  const std::string launcher = res_path("res://tools/ore_judge.py");
  const char* args[] = {"pythonw.exe", launcher.c_str(), "--fix-note", path.c_str(), nullptr};
  // claim marks: .repair = the text being repaired; .repairing = unfinished (ore_judge.py removes it on success)
  if (!write_atomic(path + ".repairing", report) || !write_atomic(path + ".repair", report)) {
    repair_status = "Could not save repair request.";
    return;
  }
  repair_path = path;
  std::vector<std::string> ids;
  for (const char* folder : {"open", "fixed"})
    for (const auto& file : notes_list(folder)) ids.push_back(fs::path(file).stem().string());
  auto by_time = [](const std::string& id) { return id.substr(id.find('_') + 1); };
  std::sort(ids.begin(), ids.end(), [&](const auto& a, const auto& b) {
    return by_time(a) == by_time(b) ? a < b : by_time(a) < by_time(b);
  });
  repair_label = "#" + std::to_string(1 + (std::find(ids.begin(), ids.end(), fs::path(path).stem().string()) - ids.begin()));
  repair_session = start_agent(args);
  if (!repair_session) repair_status = "Could not start repair.";
}

void tick_note_repair(bool auto_start) {
  static std::set<std::string> failed; // failed in this run: retried at the next start or by Start fix, not in a loop
  if (static bool logged; !logged) { // start-up: unfinished repairs in the engine log
    logged = true;
    std::string waiting, interrupted;
    for (const auto& path : notes_list("open")) {
      auto note = nlohmann::json::parse(read_all(path), nullptr, false);
      const auto text = note.is_object() ? note.value("text", "") : "";
      if (fs::exists(path + ".repairing")) interrupted += " " + fs::path(path).stem().string();
      else if (text.find_first_not_of(" \t\r\n") != std::string::npos && text != read_all(path + ".repair")) waiting += " " + fs::path(path).stem().string();
    }
    log_line("Unfinished note repairs: waiting [%s ], claimed-and-interrupted [%s ]", waiting.c_str(), interrupted.c_str());
  }
  if (!repair_session) {
    if (!auto_start || GetTickCount64() < next_repair_scan) return;
    next_repair_scan = GetTickCount64() + 2000;
    for (const auto& path : notes_list("open")) {
      if ((g_editor || g_quick) && !g_note.path.empty() && fs::path(path) == fs::path(g_note.path)) continue;
      auto note = nlohmann::json::parse(read_all(path), nullptr, false);
      if (!note.is_object()) continue;
      const auto report = note.value("text", "");
      const bool unfinished = fs::exists(path + ".repairing") && !failed.count(path);
      if (report.find_first_not_of(" \t\r\n") == std::string::npos || (report == read_all(path + ".repair") && !unfinished)) continue;
      start_repair(path, report);
      break;
    }
    return;
  }
  int code;
  if (!agent_finished(repair_session, code)) return;
  CloseHandle(repair_session);
  repair_session = nullptr;
  if (code == agent_stopped_code) {
    repair_status = "Repair stopped. The note is pending.";
    return;
  }
  if (code == 75) next_repair_scan = GetTickCount64() + 10000; // .repairing stays: retried when Astra is free
  else if (code != 0) failed.insert(repair_path);
  repair_status = code == 0 ? "Repair session finished. Test the issue before marking it fixed."
                : code == 75 ? "King Alden is busy. Try Start fix again when the current job finishes."
                : "Repair failed. See work/auto-generation/repair.log and retry.";
}

static void notes_panel() {
  if (ImGui::Begin("Bug notes")) dock_bezel();
  if (repair_session) {
    ImGui::TextWrapped("Fixing %s", fs::path(repair_path).stem().string().c_str());
    ImGui::SameLine();
    const auto p = ImGui::GetCursorScreenPos();
    chrome::repair_wrench(ImGui::GetWindowDrawList(), {p.x + 10, p.y + 8}, 13, chrome::panel);
    ImGui::Dummy({22, 18});
  } else if (!repair_status.empty()) ImGui::TextWrapped("%s", repair_status.c_str());
  if (chrome::button("Game note")) note_close(), note_start("game");
  ImGui::SameLine();
  if (chrome::button("Room note")) note_close(), note_start("room");
  if (ImGui::GetContentRegionAvail().x > 310) ImGui::SameLine();
  if (chrome::button("Streamer note")) note_close(), note_start("streamer");
  if (!g_note.path.empty()) {
    ImGui::BeginDisabled(!g_auto_generation || repair_session || g_note.text.find_first_not_of(" \t\r\n") == std::string::npos);
    if (chrome::button("Start fix")) {
      if (note_set_text(g_note.text)) start_repair(g_note.path, g_note.text);
      else repair_status = "Could not save this note. Retry Start fix.";
    }
    ImGui::EndDisabled();
    ImGui::TextWrapped("%s note, %s. Draft saved as you type.", g_note.j.value("area", "").c_str(), g_note.j.value("time", "").c_str());
    ImGui::TextWrapped("prompt: %s", g_note.j.value("prompt", "").c_str());
    std::string text = g_note.text;
    bool esc = ImGui::IsKeyPressed(ImGuiKey_Escape, false); // ImGui's Escape puts back the text from before the click: never saved
    if (ImGui::InputTextMultiline("##note", &text, ImVec2(-1, 70)) && !esc) note_set_text(text);
    if (chrome::button("Done")) note_close();
    ImGui::SameLine();
    std::string p = g_note.path;
    if (chrome::button("Mark fixed")) note_fixed(p);
  }
  ImGui::SeparatorText("Open notes");
  static std::vector<std::pair<std::string, std::string>> list; // each open note and its text, read twice a second
  static ULONGLONG tick;
  if (GetTickCount64() - tick > 500) {
    tick = GetTickCount64(), list.clear();
    for (auto& p : notes_list("open")) {
      nlohmann::json j = nlohmann::json::parse(read_all(p), nullptr, false);
      list.push_back({p, j.is_object() ? j.value("text", "") : ""});
    }
  }
  ImGui::BeginChild("##list", {}, ImGuiChildFlags_Borders);
  if (list.empty()) ImGui::TextDisabled("No open notes");
  for (auto& [p, text] : list) {
    ImGui::PushID(p.c_str());
    if (chrome::small_button("Fixed")) note_fixed(p), tick = 0;
    ImGui::SameLine();
    std::string name = fs::path(p).stem().string(), first = p == g_note.path ? g_note.text : text;
    first = first.substr(0, first.find('\n'));
    if (ImGui::Selectable((name + "  " + first).c_str(), p == g_note.path)) note_load(p);
    ImGui::PopID();
  }
  ImGui::EndChild();
  ImGui::End();
}

static void files_panel() {
  if (ImGui::Begin("Files")) dock_bezel();
  static std::map<std::string, std::vector<std::string>> files;
  const auto& style = ImGui::GetStyle();
  const float heading_width = ImGui::CalcTextSize("Engine source").x;
  constexpr float refresh_width = 25;
  const bool inline_refresh = heading_width + style.ItemSpacing.x + refresh_width <= ImGui::GetContentRegionAvail().x;
  ImGui::TextDisabled("Engine source");
  if (inline_refresh) ImGui::SameLine();
  const bool refresh = chrome::icon_button("##refresh_files", {refresh_width, 21}, chrome::Glyph::Cycle, false);
  ImGui::SetItemTooltip("Refresh the source file list");
  if (refresh || files.empty()) {
    files.clear();
    for (const char* d : kCodeDirs) {
      std::error_code ec;
      for (auto& e : fs::recursive_directory_iterator(ore_path(d), ec))
        if (e.path().extension() == ".cpp" || e.path().extension() == ".h") files[d].push_back(fs::weakly_canonical(e.path(), ec).string());
      std::sort(files[d].begin(), files[d].end());
    }
  }
  ImGui::BeginChild("##sources", {}, ImGuiChildFlags_Borders);
  for (auto& [d, list] : files) {
    if (ImGui::TreeNodeEx(d.c_str(), ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_SpanAvailWidth)) {
      for (auto& p : list) {
        ImGui::PushID(p.c_str());
        bool open = p == g_code.path;
        if (ImGui::Selectable(fs::path(p).filename().string().c_str(), open)) code_open(p);
        ImGui::SetItemTooltip("%s", short_name(p).c_str());
        ImGui::PopID();
      }
      ImGui::TreePop();
    }
  }
  ImGui::EndChild();
  ImGui::End();
}

static void code_panel() {
  if (ImGui::Begin("Code")) dock_bezel();
  bool dirty = g_code.text != g_code.saved;
  if (g_code.path.empty()) {
    ImGui::BeginChild("##empty_code", {}, ImGuiChildFlags_Borders);
    ImGui::Dummy({0, 12});
    ImGui::PushFont(nullptr, 20);
    ImGui::TextUnformatted("Source editor");
    ImGui::PopFont();
    ImGui::TextWrapped("Choose a source file from the Files panel to open it here.");
    ImGui::EndChild();
    ImGui::End();
    return;
  }
  ImGui::BeginDisabled(!dirty);
  if (chrome::action("Save") || (dirty && ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows) && ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_S))) code_save();
  ImGui::SameLine();
  if (chrome::button("Discard")) g_code.text = g_code.saved;
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::TextColored(chrome::color(dirty ? chrome::accent : chrome::muted), "%s%s", short_name(g_code.path).c_str(), dirty ? "  (unsaved)" : "");
  if (!g_code.msg.empty()) ImGui::TextWrapped("%s", g_code.msg.c_str());

  // line numbers beside the text: both inside one scrolling child; the text box is as tall as the file, so it never
  // scrolls on its own
  ImGui::PushFont(g_code_font, 13);
  float lh = ImGui::GetTextLineHeight(), pad = ImGui::GetStyle().FramePadding.y;
  int lines = 1 + (int)std::count(g_code.text.begin(), g_code.text.end(), '\n');
  float widest = 0;
  for (size_t a = 0; a < g_code.text.size();) {
    size_t b = g_code.text.find('\n', a);
    if (b == std::string::npos) b = g_code.text.size();
    widest = std::max(widest, (float)(b - a)); // characters; the font is monospaced
    a = b + 1;
  }
  ImGui::BeginChild("##scroll", ImVec2(0, 0), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar);
  if (g_code.jump > 0) ImGui::SetScrollY(std::max(0.0f, (g_code.jump - 1) * lh - ImGui::GetWindowHeight() / 3)), g_code.jump = 0;
  ImDrawList* dl = ImGui::GetWindowDrawList();
  ImVec2 o = ImGui::GetCursorScreenPos();
  float gutter = ImGui::CalcTextSize("00000").x + 16, sy = ImGui::GetScrollY();
  dl->AddLine({o.x + gutter - 1, o.y + sy}, {o.x + gutter - 1, o.y + sy + ImGui::GetWindowHeight()}, chrome::edge);
  int first = std::max(0, (int)(sy / lh) - 1), last = std::min(lines, first + (int)(ImGui::GetWindowHeight() / lh) + 3);
  for (int l = first; l < last; l++) {
    char n[16];
    snprintf(n, sizeof n, "%5d", l + 1);
    float y = o.y + pad + l * lh;
    if (l + 1 == g_code.mark) dl->AddRectFilled(ImVec2(o.x, y), ImVec2(o.x + gutter - 4, y + lh), chrome::raised, 3);
    dl->AddText(ImVec2(o.x, y), l + 1 == g_code.mark ? chrome::danger : chrome::muted, n);
  }
  ImGui::SetCursorScreenPos(ImVec2(o.x + gutter, o.y));
  float w = std::max(ImGui::GetContentRegionAvail().x, widest * ImGui::CalcTextSize("M").x + 40);
  bool esc = ImGui::IsKeyPressed(ImGuiKey_Escape, false); // Escape only leaves the box (ImGui's would undo every edit since the click)
  std::string before = esc ? g_code.text : "";
  if (g_code.cursor >= 0 && ImGui::GetActiveID() != ImGui::GetID("##code")) ImGui::SetKeyboardFocusHere(); // a build error was clicked: the box takes the cursor
  ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0);
  ImGui::PushStyleColor(ImGuiCol_FrameBg, chrome::inset);
  ImGui::InputTextMultiline("##code", &g_code.text, ImVec2(w, lines * lh + pad * 2 + lh), ImGuiInputTextFlags_AllowTabInput | ImGuiInputTextFlags_CallbackAlways,
                            [](ImGuiInputTextCallbackData* d) {
                              if (g_code.cursor >= 0 && g_code.cursor <= d->BufTextLen) {
                                d->CursorPos = d->SelectionStart = d->SelectionEnd = g_code.cursor;
                                g_code.jump = g_code.mark; // scrolled there again: taking the focus scrolled the box to its top
                              }
                              g_code.cursor = -1;
                              return 0;
                            });
  ImGui::PopStyleColor();
  ImGui::PopStyleVar();
  if (esc) g_code.text = before;
  static int last_cursor = -1;
  if (ImGuiInputTextState* st = ImGui::GetInputTextState(ImGui::GetItemID())) {
    int c = st->GetCursorPos();
    if (c != last_cursor) { // the cursor moved: keep it in view
      last_cursor = c;
      float y = std::count(g_code.text.begin(), g_code.text.begin() + std::min((size_t)c, g_code.text.size()), '\n') * lh;
      if (y < ImGui::GetScrollY()) ImGui::SetScrollY(y);
      else if (y + 2 * lh > ImGui::GetScrollY() + ImGui::GetWindowHeight()) ImGui::SetScrollY(y + 2 * lh - ImGui::GetWindowHeight());
    }
  }
  ImGui::EndChild();
  ImGui::PopFont();
  ImGui::End();
}

static void build_panel() {
  if (ImGui::Begin("Build")) dock_bezel();
  ImGui::PushTextWrapPos(0);
  for (int i = 0; i < 2; i++) {
    Worker& w = g_workers[i];
    BuildResult& r = g_build_result[i];
    ImGui::PushID(i);
    if (w.building) ImGui::TextColored(chrome::color(chrome::warning), "%s: building...", w.target);
    else if (!r.done) ImGui::TextDisabled("%s: no build yet (build %d running)", w.target, w.build);
    else if (r.ok) ImGui::TextColored(chrome::color(chrome::ready), "%s: build ok at %s, now running build %d", w.target, r.at.c_str(), w.build);
    else {
      ImGui::TextColored(chrome::color(chrome::danger), "%s: build FAILED at %s, the old build %d keeps running. Click an error:", w.target, r.at.c_str(), w.build);
      for (size_t k = 0; k < r.errors.size(); k++) {
        auto& e = r.errors[k];
        std::string t = (e.file.empty() ? "" : short_name(e.file) + ":" + std::to_string(e.line) + "  ") + e.text;
        ImGui::PushID((int)k);
        if (ImGui::Selectable(t.c_str()) && !e.file.empty()) code_jump(e);
        ImGui::PopID();
      }
    }
    ImGui::PopID();
  }
  ImGui::PopTextWrapPos();
  ImGui::End();
}

static void quick_box() { // F3: one line over the top of the screen, saved as it is typed; Enter or Escape closes it
  if (!g_quick) return;
  if (g_note.path.empty()) { g_quick = false; return; }
  ImGui::SetNextWindowPos(ImVec2(44, 44), ImGuiCond_Always); // inside the television, the chat stays readable
  ImGui::SetNextWindowSize(ImVec2(800, 0));
  if (ImGui::Begin("Quick note", nullptr, ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoResize))
    chrome::window_bezel();
  ImGui::Text("%s note: saved as you type. Enter or Escape closes it.", g_note.j.value("area", "").c_str());
  static int appearing;
  if (ImGui::IsWindowAppearing()) appearing = 2;
  if (appearing > 0) ImGui::SetKeyboardFocusHere(), appearing--;
  if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) { note_close(), g_quick = false, ImGui::End(); return; } // before ImGui's own Escape empties the box
  ImGui::SetNextItemWidth(-1);
  std::string text = g_note.text;
  bool enter = ImGui::InputText("##quick", &text, ImGuiInputTextFlags_EnterReturnsTrue);
  if (text != g_note.text) note_set_text(text);
  if (enter) note_close(), g_quick = false;
  ImGui::End();
}

// ---------- stage 5b: the prompt lists, the record editor and the prompt simulator ----------
// The rules are the library's own (core/library.cpp resolve, through core/explain.cpp): the shell runs them on its main
// thread under g_lock, dry (nothing written). They are in-memory JSON work of a few ms once the files are parsed; an
// exception is caught and shown, so a bad record or word list cannot take the shell down.
std::string g_editor_focus;
RecordEdit g_rec;
Sim g_sim;
int limit_150(ImGuiInputTextCallbackData* d); // shell/main.cpp: a prompt box's 150 characters
static const char* kAreas[] = {"streamer", "room", "game"};

static std::string lower(std::string s) {
  for (auto& c : s) c = (char)tolower((unsigned char)c);
  return s;
}
static const Json& records(const std::string& area) {
  static const Json none = Json::object();
  const Json& lib = Lib::read_ref(Lib::PROMPTS, Json::object());
  return lib.is_object() && lib.contains(area) && lib[area].is_object() ? lib[area] : none;
}
static std::string prompt_of_rec(const Json& r, const std::string& key) {
  return r.is_object() && r.contains("prompt") && r["prompt"].is_string() && !r["prompt"].get<std::string>().empty() ? r["prompt"].get<std::string>() : key;
}
static void focus_if(const char* name) {
  if (g_editor_focus == name) ImGui::SetNextWindowFocus(), g_editor_focus.clear();
}

std::vector<std::string> prompt_list(const std::string& area, const std::string& search) {
  std::vector<std::string> v;
  std::string s = lower(search);
  for (auto& [k, r] : records(area).items())
    if (s.empty() || lower(k + "\n" + prompt_of_rec(r, k)).find(s) != std::string::npos) v.push_back(k);
  return v;
}

void prompt_load(const std::string& area, const std::string& key) {
  const Json& recs = records(area);
  if (recs.contains(key)) box_enter(area, prompt_of_rec(recs[key], key).c_str());
}

bool record_open(const std::string& area, const std::string& key) {
  const Json& recs = records(area);
  if (!recs.contains(key)) return false;
  g_rec = {area, key, json_text(recs[key], "\t"), "", recs[key]};
  return true;
}

bool record_save() {
  Json rec = json_parse(g_rec.text);
  if (!rec.is_object()) { g_rec.msg = "not saved: the text is not a JSON object"; return false; }
  std::string err = Lib::save_record(g_rec.area, g_rec.key, rec);
  g_rec.msg = err.empty() ? "saved " + stamp("%H:%M:%S") + " to prompts.json" : "not saved: " + err;
  if (err.empty()) g_rec.rec = rec;
  return err.empty();
}

void sim_set(const std::string& area, const std::string& text) {
  g_sim.area = area, g_sim.text = text;
  ULONGLONG t0 = GetTickCount64();
  try {
    g_sim.result = Lib::explain(area, text);
  } catch (const std::exception& e) { // a broken file or record: said, never a crash
    g_sim.result = {{"status", "error"}, {"status_line", ""}, {"lines", {std::string("the simulation failed: ") + e.what()}}, {"words", Json::array()}};
  }
  g_sim.result["ms"] = GetTickCount64() - t0;
}

void sim_try() {
  if (Lib::norm(g_sim.text) == "") return;
  box_enter(g_sim.area, g_sim.text.c_str());
  g_sim.msg = "sent to the " + g_sim.area + " box" + (g_sim.area == "streamer" ? ": the webcam shows the streamer" : g_sim.area == "room" ? ": the webcam shows the room" : ": the television shows it");
}

std::string sim_save_record() {
  Json rec = g_sim.result.value("rec", Json::object());
  std::string key = g_sim.result.value("key", "");
  if (!rec.is_object() || rec.empty()) return g_sim.msg = "nothing to save: this prompt builds nothing";
  if (g_sim.result.value("status", "") == "exact") return g_sim.msg = "already a record: open it in Prompts to change it";
  rec["prompt"] = left(Lib::censor(g_sim.text), 150);
  rec["by"] = "owner";
  std::string err;
  try { err = Lib::save_record(g_sim.area, key, rec); } catch (const std::exception& e) { err = e.what(); }
  sim_set(g_sim.area, g_sim.text);
  return g_sim.msg = err.empty() ? "saved as the " + g_sim.area + " record \"" + key + "\"" : "not saved: " + err;
}

std::string sim_save_word(const std::string& word, const std::string& meaning_json) {
  Json m = json_parse(meaning_json);
  std::string err;
  try { err = Lib::save_word(g_sim.area, word, m); } catch (const std::exception& e) { err = e.what(); }
  sim_set(g_sim.area, g_sim.text);
  if (err.empty()) g_sim.word.clear();
  return g_sim.msg = err.empty() ? "\"" + word + "\" saved to " + (g_sim.area == "game" ? "genres.json" : "the word list") : "not saved: " + err;
}

static void area_pick(int& area) {
  const char* labels[] = {"Streamer", "Room", "Game"};
  for (int i = 0; i < 3; i++) {
    if (i) ImGui::SameLine();
    if (area == i) {
      chrome::action(labels[i]);
    } else if (chrome::button(labels[i])) {
      area = i;
    }
  }
}

static void record_editor() { // the common fields as a form, the whole record as JSON; the two stay in step
  ImGui::SeparatorText((g_rec.area + " record: " + g_rec.key).c_str());
  bool changed = false;
  if (ImGui::BeginTable("##form", 2, ImGuiTableFlags_SizingStretchProp)) {
    for (auto& [k, v] : g_rec.rec.items()) {
      if (!v.is_string() && !v.is_number() && !v.is_boolean()) continue;
      ImGui::TableNextRow();
      ImGui::TableNextColumn(), ImGui::TextUnformatted(k.c_str());
      ImGui::TableNextColumn(), ImGui::SetNextItemWidth(-1), ImGui::PushID(k.c_str());
      if (v.is_string()) {
        std::string s = v.get<std::string>();
        if (ImGui::InputText("##v", &s)) v = s, changed = true;
      } else if (v.is_number()) {
        double d = v.get<double>();
        if (ImGui::InputDouble("##v", &d)) v = d, changed = true;
      } else {
        bool b = v.get<bool>();
        if (ImGui::Checkbox("##v", &b)) v = b, changed = true;
      }
      ImGui::PopID();
    }
    ImGui::EndTable();
  }
  if (changed) g_rec.text = json_text(g_rec.rec, "\t");
  if (chrome::action("Save record")) record_save();
  ImGui::SameLine();
  if (chrome::button("Close")) g_rec = {};
  ImGui::SameLine();
  ImGui::TextWrapped("%s", g_rec.msg.c_str());
  if (g_rec.key.empty()) return;
  if (ImGui::InputTextMultiline("##json", &g_rec.text, ImVec2(-1, -1), ImGuiInputTextFlags_AllowTabInput)) {
    Json j = json_parse(g_rec.text);
    if (j.is_object()) g_rec.rec = j;
  }
}

static void prompts_panel() {
  focus_if("Prompts");
  if (ImGui::Begin("Prompts")) dock_bezel();
  static int area = 0;
  static std::string search, picked;
  int was = area;
  area_pick(area);
  if (area != was) picked.clear();
  ImGui::SetNextItemWidth(-1);
  chrome::field([&] { return ImGui::InputTextWithHint("##search", "Search saved prompts", &search); });
  std::vector<std::string> list = prompt_list(kAreas[area], search);
  int at = (int)(std::find(list.begin(), list.end(), picked) - list.begin());
  ImGui::TextDisabled("%zu of %zu saved", list.size(), records(kAreas[area]).size());
  ImGui::SameLine();
  int step = chrome::small_button("< Prev") ? -1 : 0;
  ImGui::SameLine();
  if (chrome::small_button("Next >")) step = 1;
  if (step && !list.empty()) picked = list[std::clamp(at == (int)list.size() ? 0 : at + step, 0, (int)list.size() - 1)], prompt_load(kAreas[area], picked);
  ImGui::SameLine();
  ImGui::BeginDisabled(picked.empty());
  if (chrome::small_button("Edit record")) record_open(kAreas[area], picked);
  ImGui::EndDisabled();
  ImGui::BeginChild("##records", ImVec2(0, g_rec.key.empty() ? 0 : ImGui::GetContentRegionAvail().y * 0.4f), ImGuiChildFlags_Borders);
  if (list.empty()) ImGui::TextDisabled("No matching prompts");
  for (auto& k : list) {
    if (chrome::wrapped_choice(k.c_str(), k == picked)) picked = k, prompt_load(kAreas[area], k);
    ImGui::SetItemTooltip("click: into the %s box; Edit: its fields", kAreas[area]);
  }
  ImGui::EndChild();
  if (!g_rec.key.empty()) record_editor();
  ImGui::End();
}

// The draft belongs to the shell. The room worker renders it without applying a prompt or changing its saved state.
static struct {
  bool open = false;
  bool preview_needed = false, current_needed = false, copying = false;
  int worker_spawn = 0;
  std::string source, source_name, search, name, new_prompt, reply, message, current, current_reply;
  Json draft, previewed, colours, current_record;
} g_customiser;

bool streamer_customiser_active() { return g_customiser.open; }

static std::string streamer_preview_file() {
  return "streamer_preview_" + std::to_string(GetCurrentProcessId());
}

static std::string streamer_reply_file() {
  static unsigned revision = 0;
  return streamer_preview_file() + "_" + std::to_string(++revision) + ".json";
}

void streamer_customiser_preview_ready(const std::string& reply) {
  std::string path = ore_path("run/" + reply);
  if (g_customiser.open && reply == g_customiser.reply) {
    Json result = json_parse(read_text(path));
    g_customiser.reply.clear();
    g_customiser.colours = json_get(result, "colours", Json::object());
    if (json_get(result, "ready") != true) {
      g_customiser.previewed = Json();
      g_customiser.message = "The preview could not load this body.";
    }
  }
  std::error_code ec;
  fs::remove(path, ec);
}

static void preview_streamer() {
  Worker& room = g_workers[1];
  if (!room.proc || room.down || room.loading || room.swapping) return;
  std::string file = streamer_preview_file();
  std::string reply = streamer_reply_file();
  Json request = {{"record", g_customiser.draft}, {"reply", reply}};
  if (!::write_atomic(ore_path("run/" + file), request.dump())) {
    g_customiser.message = "Could not send the draft to the webcam.";
    g_customiser.preview_needed = false;
    return;
  }
  post_event(room, "stream_preview", file);
  g_customiser.preview_needed = false;
  g_customiser.reply = std::move(reply);
  g_customiser.previewed = g_customiser.draft;
}

static bool select_streamer(const std::string& key, const std::string& name, const Json& record) {
  if (key.empty() || !json_get(record, "actor").is_string()) return false;
  g_customiser.source = key;
  g_customiser.source_name = name;
  g_customiser.draft = record;
  for (const char* field : {"tints", "swap"})
    if (!json_get(g_customiser.draft, field).is_object()) g_customiser.draft[field] = Json::object();
  g_customiser.previewed = g_customiser.colours = Json();
  g_customiser.preview_needed = true;
  g_customiser.reply.clear();
  g_customiser.name = left(name, 143) + " custom";
  g_customiser.message.clear();
  return true;
}

static void select_saved_streamer(const std::string& key) {
  const Json& record = records("streamer")[key];
  select_streamer(key, prompt_of_rec(record, key), record);
}

static void select_current_streamer() {
  const Json& record = g_customiser.current_record;
  std::string name = prompt_of_rec(record, g_customiser.current);
  if (Lib::norm(name) != g_customiser.current) name = g_customiser.current;
  if (!select_streamer(g_customiser.current, name, record))
    g_customiser.message = "No streamer is active yet. Choose a saved preset or build a draft.";
}

void streamer_customiser_source_ready(const std::string& reply) {
  std::string path = ore_path("run/" + reply);
  if (g_customiser.open && reply == g_customiser.current_reply) {
    g_customiser.current_reply.clear();
    Json result = json_parse(read_text(path));
    g_customiser.current_record = json_get(result, "record");
    g_customiser.current = json_get(result, "key", "").get<std::string>();
    if (g_customiser.current.empty()) g_customiser.current = Lib::norm(prompt_of_rec(g_customiser.current_record, ""));
    if (!g_customiser.draft.is_object()) select_current_streamer();
  }
  std::error_code ec;
  fs::remove(path, ec);
}

static void request_current_streamer() {
  Worker& room = g_workers[1];
  if (room.down) {
    g_customiser.current_needed = false;
    return;
  }
  if (!room.proc || room.loading || room.swapping) return;
  g_customiser.current_needed = false;
  g_customiser.current_reply = streamer_reply_file();
  post_event(room, "stream_current", g_customiser.current_reply);
}

static void build_streamer_draft() {
  std::string name = strip_edges(Lib::censor(g_customiser.new_prompt));
  std::string key = Lib::norm(name);
  if (key.empty()) return;
  if (records("streamer").contains(key)) {
    select_saved_streamer(key);
    return;
  }
  if (select_streamer(key, name, json_get(Lib::build(key), "rec"))) return;
  if (select_streamer(key, name, Lib::compose("man"))) {
    g_customiser.message = "No matching look. A starter body is ready to edit.";
  } else {
    g_customiser.message = "No starter body found. Choose a saved preset and use Save as new preset.";
  }
}

constexpr int kStreamerThumbnail = 64;

GLuint streamer_thumbnail(const Json& record, const char* slot) {
  if (!json_get(record, "actor").is_string()) return 0;
  static std::map<std::string, GLuint> cache;
  static int rendered_frame = -1;
  Json look = {{"actor", record["actor"]}, {"tints", json_get(record, "tints", Json::object())},
               {"swap", json_get(record, "swap", Json::object())}};
  std::string key = std::string(slot ? slot : "") + "|" + look.dump();
  if (auto it = cache.find(key); it != cache.end()) return it->second;
  if (rendered_frame == ImGui::GetFrameCount()) return 0;
  rendered_frame = ImGui::GetFrameCount();
  static const bool ready = [] {
    if (!gl_load()) return false;
    ps1_init();
    return true;
  }();
  GLuint texture = ready ? render_streamer_thumbnail(look, slot ? slot : "", kStreamerThumbnail) : 0;
  cache.emplace(std::move(key), texture);
  return texture;
}

static bool streamer_selector_row(const std::string& label, bool selected, const Json& look, const char* slot = nullptr) {
  constexpr float inset = 4;
  constexpr float edge = (float)kStreamerThumbnail;
  ImGui::PushID(label.c_str());
  ImVec2 p = ImGui::GetCursorScreenPos();
  bool clicked = ImGui::Selectable("##item", selected, ImGuiSelectableFlags_None, ImVec2(0, edge + inset * 2));
  if (selected) ImGui::SetItemDefaultFocus();
  if (ImGui::IsItemVisible()) {
    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImVec2 min(p.x + inset, p.y + inset), max(min.x + edge, min.y + edge);
    if (GLuint texture = streamer_thumbnail(look, slot))
      draw->AddImageRounded((ImTextureID)(intptr_t)texture, min, max, ImVec2(0, 1), ImVec2(1, 0), IM_COL32_WHITE, 4);
    else
      draw->AddRectFilled(min, max, IM_COL32(45, 53, 64, 255), 4);
    float text_y = p.y + (edge + inset * 2 - ImGui::GetTextLineHeight()) * 0.5f;
    draw->AddText(ImVec2(max.x + 10, text_y), ImGui::GetColorU32(ImGuiCol_Text), label.c_str());
  }
  ImGui::PopID();
  return clicked;
}

static void streamer_model_pick(const char* label, const Json& index, Json& draft, const char* slot = nullptr) {
  std::string now = slot ? draft["swap"].value(slot, "") : draft.value("actor", "");
  std::string selected = now.empty() ? "Body default" : now == "none" ? "None" : fs::path(now).stem().string();
  ImGui::SetNextWindowSizeConstraints(ImVec2(310, 0), ImVec2(520, 450));
  if (!chrome::combo(label, selected.c_str())) return;
  if (slot) {
    if (streamer_selector_row("Body default", now.empty(), {{"actor", draft["actor"]}}, slot)) draft["swap"].erase(slot);
    if ((!strcmp(slot, "hat") || !strcmp(slot, "hair")) && streamer_selector_row("None", now == "none", Json(), slot))
      draft["swap"][slot] = "none";
  }
  for (const Json& entry : index) {
    bool fits = slot ? json_get(entry, "kind") == "streamer_part" && json_get(entry, "part") == slot : json_get(entry, "kind") == "actor";
    if (!fits) continue;
    std::string path = entry.value(slot ? "from" : "path", "");
    if (path.empty()) continue;
    std::string model = fs::path(path).stem().string();
    Json tags = json_get(entry, "tags", Json::array());
    std::string item = tags.empty() || !tags[0].is_string() ? model : tags[0].get<std::string>() + " (" + model + ")";
    if (streamer_selector_row(item, now == path, {{"actor", path}}, slot)) {
      if (slot) draft["swap"][slot] = path;
      else draft["actor"] = path;
    }
  }
  ImGui::EndCombo();
}

static void streamer_appearance(Json& draft) {
  const Json& index = Lib::read_ref(Lib::INDEX, Json::array());
  streamer_model_pick("Body", index, draft);
  streamer_model_pick("Face", index, draft, "head");
  streamer_model_pick("Hair", index, draft, "hair");
  streamer_model_pick("Headwear", index, draft, "hat");
  streamer_model_pick("Glasses", index, draft, "glasses");
  streamer_model_pick("Accessory", index, draft, "acc");
  Json& swap = draft["swap"];
  Json size = swap.value("scale", Json::array());
  const char* axes[] = {"Width", "Height", "Depth"};
  for (int i = 0; i < 3; ++i) {
    float value = size.is_array() && size.size() == 3 && size[i].is_number() ? size[i].get<float>() : 1.0f;
    if (ImGui::SliderFloat(axes[i], &value, Lib::SCALE_MIN[i], Lib::SCALE_MAX[i], "%.2fx")) {
      if (!size.is_array() || size.size() != 3) size = {1, 1, 1};
      size[i] = value;
      swap["scale"] = size;
    }
  }
  bool glow = swap.value("glow", false);
  if (ImGui::Checkbox("Glow", &glow)) swap["glow"] = glow;
  std::string persona = draft.value("persona", "");
  if (chrome::combo("Personality", persona.c_str())) {
    for (const auto& [id, value] : Lib::read_ref(Lib::PERSONAS, Json::object()).items())
      if (ImGui::Selectable(id.c_str(), persona == id)) draft["persona"] = id;
    ImGui::EndCombo();
  }
}

static void streamer_colours(Json& draft) {
  const Json& shown = g_customiser.previewed;
  if (!g_customiser.reply.empty() || json_get(shown, "actor") != draft["actor"] || json_get(shown, "swap") != draft["swap"]) {
    ImGui::TextWrapped("Update preview to see the colour controls for these parts.");
    return;
  }
  Json& tints = draft["tints"];
  for (const auto& [part, original] : g_customiser.colours.items()) {
    ImGui::PushID(part.c_str());
    GdColor c = color_html(tints.value(part, original.get<std::string>()));
    float rgb[] = {c.r, c.g, c.b};
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10);
    if (ImGui::ColorEdit3(part.c_str(), rgb, ImGuiColorEditFlags_DisplayHex))
      tints[part] = "#" + to_html({rgb[0], rgb[1], rgb[2], 1}).substr(0, 6);
    if (tints.contains(part)) {
      ImGui::SameLine();
      if (chrome::small_button("Reset")) tints.erase(part);
    }
    ImGui::PopID();
  }
}

static bool save_streamer_preset(bool copy) {
  std::string name = copy ? strip_edges(Lib::censor(g_customiser.name)) : g_customiser.source_name;
  std::string key = copy ? Lib::norm(name) : g_customiser.source;
  if (key.empty()) {
    g_customiser.message = "Enter a name for the new preset.";
    return false;
  }
  Json record = g_customiser.draft;
  for (const char* field : {"match", "match_est", "seen", "note", "rewrite", "missed"}) record.erase(field);
  record["prompt"] = name;
  record["by"] = "owner";
  record["customised"] = true;
  g_customiser.message = Lib::save_record("streamer", key, record, copy);
  if (!g_customiser.message.empty()) return false;
  box_enter("streamer", name.c_str());
  return true;
}

void streamer_customiser(bool open) {
  const char* title = "Streamer customiser";
  if (open) {
    g_customiser = {};
    g_customiser.open = true;
    g_customiser.worker_spawn = g_workers[1].spawns;
    g_customiser.current_needed = true;
    ImGui::OpenPopup(title);
  }
  if (!g_customiser.open) return;
  if (g_customiser.worker_spawn != g_workers[1].spawns) {
    g_customiser.worker_spawn = g_workers[1].spawns;
    g_customiser.preview_needed = g_customiser.draft.is_object();
    g_customiser.reply.clear();
    g_customiser.current_reply.clear();
    g_customiser.current_needed = !g_customiser.draft.is_object();
  }
  if (g_customiser.current_needed) request_current_streamer();
  if (g_customiser.preview_needed) preview_streamer();
  ImGuiViewport* viewport = ImGui::GetMainViewport();
  ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(ImVec2(std::min(820.0f, viewport->WorkSize.x - 24), std::min(520.0f, viewport->WorkSize.y - 24)), ImGuiCond_Appearing);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16, 14));
  if (chrome::modal(title, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoResize)) {
    if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
    ImGui::SetNextItemWidth(-1);
    const char* source_label = !g_customiser.source_name.empty() ? g_customiser.source_name.c_str() :
      g_customiser.current_needed || !g_customiser.current_reply.empty() ? "Opening current streamer..." : "Choose a saved streamer preset";
    ImGui::SetNextWindowSizeConstraints(ImVec2(0, 0), ImVec2(FLT_MAX, 460));
    if (chrome::combo("##source", source_label)) {
      ImGui::SetNextItemWidth(-1);
      if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
      chrome::field([&] { return ImGui::InputTextWithHint("##search", "Search presets", &g_customiser.search); });
      if (json_get(g_customiser.current_record, "actor").is_string() &&
          streamer_selector_row("Current streamer (" + g_customiser.current + ")", false, g_customiser.current_record))
        select_current_streamer();
      auto keys = prompt_list("streamer", g_customiser.search);
      const Json& presets = records("streamer");
      for (const std::string& key : keys) {
        if (presets.contains(key) && streamer_selector_row(key, key == g_customiser.source, presets[key])) {
          select_saved_streamer(key);
          break;
        }
      }
      ImGui::EndCombo();
    }
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.68f);
    bool build = chrome::field([&] {
      return ImGui::InputTextWithHint("##new_prompt", "Enter a streamer prompt", &g_customiser.new_prompt,
                                      ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackAlways, limit_150);
    });
    ImGui::SameLine();
    if (chrome::action("Build draft") || build) build_streamer_draft();
    bool close = false;
    if (g_customiser.draft.is_object()) {
      float available = ImGui::GetContentRegionAvail().x;
      const float height = ImGui::GetContentRegionAvail().y - ImGui::GetFrameHeightWithSpacing() * 2;
      ImGui::BeginChild("##preview", ImVec2(available * 0.42f, height), ImGuiChildFlags_AlwaysUseWindowPadding);
      ImGui::SeparatorText("Webcam preview");
      Worker& room = g_workers[1];
      if (room.tex) {
        // Leave room for the controls even when the status line appears. A
        // width-only fit can toggle the scrollbar (and image size) every frame.
        ImVec2 space = ImGui::GetContentRegionAvail();
        float controls = ImGui::GetFrameHeightWithSpacing() + ImGui::GetTextLineHeightWithSpacing()
                         + ImGui::GetStyle().ItemSpacing.y;
        float width = std::min(space.x, std::max(1.0f, space.y - controls) * 120 / 82);
        ImDrawList* draw = ImGui::GetWindowDrawList();
        draw->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerNearest, nullptr);
        ImGui::Image((ImTextureID)(intptr_t)room.tex, ImVec2(width, width * 82 / 120), ImVec2(0, 1), ImVec2(1, 0));
        draw->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear, nullptr);
        const ImVec2 lo = ImGui::GetItemRectMin(), hi = ImGui::GetItemRectMax();
        chrome::bezel(draw, {lo.x - 5, lo.y - 5}, {hi.x + 5, hi.y + 5}, lo, hi);
      }
      bool dirty = g_customiser.draft != g_customiser.previewed;
      ImGui::BeginDisabled(!dirty || g_customiser.preview_needed);
      if (chrome::button("Update preview")) {
        g_customiser.message.clear();
        g_customiser.preview_needed = true;
      }
      ImGui::EndDisabled();
      if (!g_customiser.reply.empty() || g_customiser.preview_needed) ImGui::TextUnformatted("Updating preview...");
      else if (dirty) ImGui::TextUnformatted("Preview has pending changes.");
      ImGui::EndChild();
      ImGui::SameLine();
      ImGui::BeginChild("##controls", ImVec2(0, height), ImGuiChildFlags_Borders);
      chrome::window_bezel(5);
      if (ImGui::BeginTabBar("##streamer_fields")) {
        if (chrome::tab("Appearance")) {
          streamer_appearance(g_customiser.draft);
          ImGui::EndTabItem();
        }
        if (chrome::tab("Colours")) {
          streamer_colours(g_customiser.draft);
          ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
      }
      ImGui::EndChild();
      if (g_customiser.copying) {
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.68f);
        if (ImGui::InputText("New preset name", &g_customiser.name,
                            ImGuiInputTextFlags_CallbackAlways, limit_150)) g_customiser.message.clear();
        close = chrome::button("Save copy") && save_streamer_preset(true);
      } else {
        close = chrome::action("Save preset") && save_streamer_preset(false);
        ImGui::SetItemTooltip("Save under \"%s\"", g_customiser.source_name.c_str());
        ImGui::SameLine();
        if (chrome::button("Save as new preset")) g_customiser.copying = true;
      }
      ImGui::SameLine();
    }
    close |= chrome::button("Cancel");
    if (!g_customiser.message.empty()) ImGui::TextWrapped("%s", g_customiser.message.c_str());
    if (close) {
      if (g_workers[1].proc) post_event(g_workers[1], "preview_close", "");
      std::error_code ec;
      fs::remove(ore_path("run/" + streamer_preview_file()), ec);
      g_customiser = {};
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }
  ImGui::PopStyleVar();
}

static std::vector<std::string> streamer_parts() { // every part tag a word can attach (hair ones as "<tag> hair")
  static std::vector<std::string> v;
  if (v.empty())
    for (auto& e : Lib::read_ref(Lib::INDEX, Json::array()))
      if (json_get(e, "kind") == "streamer_part")
        for (auto& t : e["tags"]) v.push_back(t.get<std::string>() + (json_get(e, "part") == "hair" ? " hair" : ""));
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
  return v;
}

static void word_editor() {
  ImGui::SeparatorText(("what \"" + g_sim.word + "\" means").c_str());
  Json m = json_parse(g_sim.meaning);
  if (g_sim.area == "game") {
    std::string now = m.is_object() ? m.value("means", "") : "";
    if (chrome::combo("genre", now.c_str())) {
      for (auto& g : json_get(Lib::read_ref(Mech::GENRES, Json::object()), "genres", Json::array()))
        if (ImGui::Selectable(g["word"].get<std::string>().c_str())) g_sim.meaning = Lib::inline_json({{"means", g["word"]}});
      ImGui::EndCombo();
    }
  } else {
    if (!m.is_object()) m = Json::object();
    float c[3] = {0.5f, 0.5f, 0.5f};
    GdColor was = color_html(m.value("tint", "#808080"));
    c[0] = was.r, c[1] = was.g, c[2] = was.b;
    if (ImGui::ColorEdit3("tint", c)) m["tint"] = "#" + to_html({c[0], c[1], c[2], 1}).substr(0, 6), m["kind"] = m.value("kind", "adjective"), g_sim.meaning = Lib::inline_json(m);
    std::string part = m.value("attach", "");
    if (chrome::combo("attach part", part.c_str())) {
      for (auto& p : streamer_parts())
        if (ImGui::Selectable(p.c_str())) m["attach"] = p, m["kind"] = m.value("kind", "adjective"), g_sim.meaning = Lib::inline_json(m);
      ImGui::EndCombo();
    }
    std::string body = m.value("body", "");
    ImGui::SetNextItemWidth(200);
    if (ImGui::InputTextWithHint("base body", "body tags, e.g. spacesuit", &body)) m["body"] = body, m["kind"] = "noun", g_sim.meaning = Lib::inline_json(m);
  }
  ImGui::SetNextItemWidth(-1);
  ImGui::InputText("##meaning", &g_sim.meaning);
  if (chrome::button("Save word")) sim_save_word(g_sim.word, g_sim.meaning);
  ImGui::SameLine();
  if (chrome::button("Cancel")) g_sim.word.clear();
}

static void simulator_panel() {
  focus_if("Simulator");
  if (ImGui::Begin("Simulator")) dock_bezel();
  int area = (int)(std::find(std::begin(kAreas), std::end(kAreas), g_sim.area) - std::begin(kAreas));
  area_pick(area);
  ImGui::SetNextItemWidth(-1);
  std::string text = g_sim.text;
  bool typed = ImGui::InputTextWithHint("##sim", "type a prompt: see what it would build, nothing applied", &text, ImGuiInputTextFlags_CallbackEdit, limit_150);
  if (typed || kAreas[area] != g_sim.area || (g_sim.result.is_null() && !text.empty())) sim_set(kAreas[area], text);
  ImGui::BeginDisabled(Lib::norm(g_sim.text) == "");
  if (chrome::button("Try it")) sim_try();
  ImGui::SetItemTooltip("into the live %s box, as if typed there", g_sim.area.c_str());
  ImGui::SameLine();
  if (chrome::button("Save as record")) sim_save_record();
  ImGui::SetItemTooltip("the result as a %s record under this prompt (prompts.json)", g_sim.area.c_str());
  ImGui::SameLine();
  if (chrome::button("Run again")) sim_set(g_sim.area, g_sim.text);
  ImGui::EndDisabled();
  if (!g_sim.msg.empty()) ImGui::TextWrapped("%s", g_sim.msg.c_str());
  const Json& r = g_sim.result;
  if (r.is_object() && r.contains("status")) {
    std::string st = r["status"];
    ImVec4 col = chrome::color(st == "exact" ? chrome::ready : st == "composed" ? chrome::accent :
                              st == "closest" ? chrome::warning : chrome::danger);
    ImGui::TextColored(col, "%s  (%llu ms, nothing written)", st.c_str(), (unsigned long long)r.value("ms", 0));
    ImGui::PushTextWrapPos(0);
    if (!r.value("status_line", "").empty()) ImGui::TextColored(ImVec4(1, 0.85f, 0.55f, 1), "box: %s", r.value("status_line", "").c_str());
    for (auto& l : r["lines"]) ImGui::Bullet(), ImGui::TextWrapped("%s", l.get<std::string>().c_str()); // BulletText does not wrap
    ImGui::PopTextWrapPos();
    if (!r["words"].empty() && ImGui::BeginTable("##words", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchProp)) {
      ImGui::TableSetupColumn("word"), ImGui::TableSetupColumn("matched"), ImGui::TableSetupColumn("");
      ImGui::TableHeadersRow();
      for (auto& w : r["words"]) {
        std::string word = w["word"];
        ImGui::TableNextRow();
        ImGui::TableNextColumn(), ImGui::TextUnformatted(word.c_str());
        ImGui::TableNextColumn();
        if (w["known"] == true) ImGui::TextWrapped("%s", w["what"].get<std::string>().c_str());
        else ImGui::TextColored(ImVec4(1, 0.45f, 0.45f, 1), "%s", w["what"].get<std::string>().c_str());
        ImGui::TableNextColumn(), ImGui::PushID(word.c_str());
        if (chrome::small_button("Change")) {
          g_sim.word = word;
          Json now = g_sim.area == "game" ? Json() : json_get(Lib::dictionary()["words"], word);
          if (now.is_array() && now.size() == 1) now = now[0];
          g_sim.meaning = !now.is_null() ? Lib::inline_json(now) : g_sim.area == "game" ? "{\"means\": \"fps\"}" : "{\"kind\": \"adjective\", \"sense\": \"colour\", \"tint\": \"#20c0a0\"}";
        }
        ImGui::PopID();
      }
      ImGui::EndTable();
    }
    if (!g_sim.word.empty()) word_editor();
  }
  ImGui::End();
}

// ---------- stage 5c: the level editor ----------
// The edit view is the edited area's worker's own picture (shell/main.cpp draw_ui shows it over the screen); this keeps
// the edited record, its undo and its save, and sends the worker each change as a file it reads (run/edit_*_rec.json).
LevelEdit g_lvl;
static std::string lvl_in(int i) { return ore_path(std::string("run/edit_") + g_workers[i].name + "_in.json"); }   // the worker writes what it shows
static std::string lvl_out(int i) { return ore_path(std::string("run/edit_") + g_workers[i].name + "_rec.json"); } // the shell writes the edited record
static bool lvl_running(const Worker& w) { return w.proc && !w.down && !w.loading && !w.swapping && w.shm->h.frame > 5; }

static void lvl_send() { // the edited record to the worker now
  if (g_lvl.worker < 0 || g_lvl.mode == "world") return;
  if (!g_lvl.rec.contains("edit_grid")) g_lvl.projection = EdProjection::Perspective;
  if (!write_atomic(lvl_out(g_lvl.worker), g_lvl.rec.dump())) // tried again by lvl_tick
    return g_lvl.send = true, log_line("level editor: could not write %s", lvl_out(g_lvl.worker).c_str());
  post_event(g_workers[g_lvl.worker], "ed_rec", lvl_out(g_lvl.worker));
  g_lvl.send = false, g_lvl.sent = GetTickCount64();
}

bool lvl_enter(int i) {
  if (g_lvl.worker >= 0 || i < 0 || i > 1 || !lvl_running(g_workers[i])) return false;
  g_lvl = LevelEdit{};
  g_lvl.worker = i, g_lvl.spawns = g_workers[i].spawns;
  std::error_code ec;
  fs::remove(lvl_in(i), ec);
  post_event(g_workers[i], "ed_on", lvl_in(i));
  g_lvl.msg = "waiting for the " + std::string(g_workers[i].name) + " worker...";
  log_line("level editor: edit mode in the %s worker", g_workers[i].name);
  return true;
}

void lvl_leave(bool play) {
  if (g_lvl.worker < 0) return;
  if (g_workers[g_lvl.worker].proc) post_event(g_workers[g_lvl.worker], "ed_off", play ? "play" : "");
  log_line("level editor: left the %s worker's edit mode%s", g_workers[g_lvl.worker].name, play ? " (play from here)" : "");
  g_lvl = LevelEdit{};
}

bool lvl_dirty() { return g_lvl.ready && g_lvl.rec != g_lvl.orig; }
int lvl_unsaved_blocks() {
  size_t at = g_lvl.world.find("unsaved=");
  return at == std::string::npos ? 0 : atoi(g_lvl.world.c_str() + at + 8);
}

void lvl_select(int i) {
  if (g_lvl.worker < 0) return;
  g_lvl.sel = i;
  post_event(g_workers[g_lvl.worker], "ed_sel", std::to_string(i));
}

bool lvl_change(const std::function<bool(nlohmann::json&)>& f) {
  if (!g_lvl.ready || g_lvl.mode == "world") return false;
  nlohmann::json before = g_lvl.rec;
  if (!f(g_lvl.rec)) return false;
  g_lvl.hist.push(before);
  lvl_send();
  return true;
}

static void lvl_after_history() {
  int n = (int)ed_objects(g_lvl.rec).size();
  if (g_lvl.placement == 1 && !g_lvl.rec.contains("edit_grid")) g_lvl.placement = 0;
  if (g_lvl.sel >= n) lvl_select(n - 1);
  lvl_send();
  post_event(g_workers[g_lvl.worker], "ed_sel", std::to_string(g_lvl.sel));
}
bool lvl_undo() {
  if (!g_lvl.ready || !g_lvl.hist.undo(g_lvl.rec)) return false;
  return lvl_after_history(), true;
}
bool lvl_redo() {
  if (!g_lvl.ready || !g_lvl.hist.redo(g_lvl.rec)) return false;
  return lvl_after_history(), true;
}

std::string lvl_save() {
  if (!g_lvl.ready) return "nothing open";
  if (g_lvl.key.empty()) return g_lvl.msg = "not saved: this " + g_lvl.area + " has no prompt to file it under";
  std::string err;
  try {
    Json lib = json_parse(read_text(Lib::path_of(Lib::_at(Lib::PROMPTS, false)))); // as the file is now
    Json fresh = lib.is_object() && lib.contains(g_lvl.area) && lib[g_lvl.area].contains(g_lvl.key) ? lib[g_lvl.area][g_lvl.key] : Json::parse(g_lvl.orig.dump());
    nlohmann::json merged = ed_merge(nlohmann::json::parse(fresh.dump()), g_lvl.orig, g_lvl.rec);
    err = Lib::save_record(g_lvl.area, g_lvl.key, Json::parse(merged.dump()));
  } catch (const std::exception& e) { err = e.what(); }
  if (err.empty()) g_lvl.orig = g_lvl.rec;
  return g_lvl.msg = err.empty() ? "saved " + stamp("%H:%M:%S") + ": the " + g_lvl.area + " record \"" + g_lvl.key + "\" in prompts.json" : "not saved: " + err;
}

void lvl_discard() {
  if (!g_lvl.ready) return;
  if (g_lvl.mode == "world") { // made again from its save: the old world never saves its unsaved blocks (hold_save)
    g_lvl.rec = g_lvl.orig;
    write_atomic(lvl_out(0), g_lvl.rec.dump());
    post_event(g_workers[0], "ed_reload", lvl_out(0));
    g_lvl.msg = "block changes thrown away: the world is made again from its save";
    return;
  }
  lvl_change([](nlohmann::json& r) { bool d = r != g_lvl.orig; r = g_lvl.orig; return d; });
  g_lvl.msg = "back as last saved";
}

void lvl_click(float px, float py) {
  if (!g_lvl.ready) return;
  if (g_lvl.worker == 0 && g_lvl.placement != 0) {
    g_lvl.target_item = g_lvl.sel;
    nlohmann::json request = {{"x", px}, {"y", py}, {"mode", g_lvl.placement}, {"item", g_lvl.target_item},
                              {"asset", g_lvl.placement_asset}, {"layer", g_lvl.grid_layer}, {"id", ++g_lvl.target_request}};
    post_event(g_workers[0], "ed_target", request.dump());
    return;
  }
  post_event(g_workers[g_lvl.worker], "ed_click", std::to_string(px) + " " + std::to_string(py));
}
void lvl_view_controls() {
  if (!g_lvl.ready || g_lvl.mode != "level" || !g_lvl.rec.contains("edit_grid")) return;
  const char* names[] = {"3D", "Top", "Front", "Side"};
  for (int i = 0; i < 4; i++) {
    if (i) ImGui::SameLine();
    EdProjection next = EdProjection(i);
    if (ImGui::RadioButton(names[i], g_lvl.projection == next) && g_lvl.projection != next) {
      g_lvl.projection = next;
      g_lvl.placement = 0;
      ++g_lvl.target_request;
      post_event(g_workers[0], "ed_view", std::to_string(i));
    }
  }
  if (g_lvl.projection == EdProjection::Top) {
    int previous_tool = g_lvl.plan_tool;
    ImGui::SameLine(0, 22);
    ImGui::RadioButton("Select", &g_lvl.plan_tool, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Paint cell", &g_lvl.plan_tool, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Erase cell", &g_lvl.plan_tool, 2);
    if (g_lvl.plan_tool != previous_tool) {
      g_lvl.placement = 0;
      ++g_lvl.target_request;
    }
    ImGui::SameLine(0, 16);
    ImGui::Text("Layer %.2f m", g_lvl.grid_layer);
  }
}

void lvl_plan_click(float px, float py, int width, int height) {
  if (g_lvl.projection != EdProjection::Top || !g_lvl.plan_tool || g_lvl.placement) {
    lvl_click(px, py);
    return;
  }
  EditGrid grid = edit_grid(g_lvl.rec);
  EdView plan;
  plan.projection = EdProjection::Top;
  plan.plan_size = grid.size;
  glm::vec3 p = plan.ray_origin(px, py, width, height);
  constexpr float thickness = 0.25f, tolerance = 0.001f;
  float step = grid.step, layer = g_lvl.grid_layer;
  glm::vec3 centre((floorf(p.x / step) + 0.5f) * step, layer + thickness * 0.5f,
                  (floorf(p.z / step) + 0.5f) * step);
  nlohmann::json block = grid_block(centre, {step, thickness, step});
  if (!grid_block_fits(block, grid)) return;
  int selected = -1;
  if (lvl_change([&](nlohmann::json& rec) {
    if (g_lvl.plan_tool == 2 && !rec.contains("items")) return false;
    auto& items = rec["items"];
    if (!items.is_array()) {
      if (g_lvl.plan_tool == 2) return false;
      items = nlohmann::json::array();
    }
    auto matches = [&](const nlohmann::json& item) {
      if (!is_grid_block(item)) return false;
      glm::vec3 s = v3(item["s"]), at = v3(item["p"]);
      return fabsf(s.x - step) < tolerance && fabsf(s.z - step) < tolerance &&
             fabsf(at.x - centre.x) < tolerance && fabsf(at.z - centre.z) < tolerance &&
             fabsf(at.y - s.y * 0.5f - layer) < tolerance && fabsf(s.y - thickness) < tolerance;
    };
    if (g_lvl.plan_tool == 1) {
      if (std::any_of(items.begin(), items.end(), matches)) return false;
      selected = (int)items.size();
      items.push_back(std::move(block));
      return true;
    }
    size_t count = items.size();
    items.erase(std::remove_if(items.begin(), items.end(), matches), items.end());
    return items.size() != count;
  })) lvl_select(selected);
}
void lvl_frame() {
  if (g_lvl.ready && g_lvl.sel >= 0) post_event(g_workers[g_lvl.worker], "ed_frame", std::to_string(g_lvl.sel));
}
void lvl_world(const std::string& name, const std::string& what) {
  if (g_lvl.ready && g_lvl.mode == "world") post_event(g_workers[0], name, what);
}
void lvl_regen(int seed) {
  if (!g_lvl.ready || g_lvl.mode != "world") return;
  g_lvl.rec["sandbox"]["seed"] = (double)seed;
  write_atomic(lvl_out(0), g_lvl.rec.dump());
  post_event(g_workers[0], "ed_regen", lvl_out(0));
  g_lvl.msg = "a new world from seed " + std::to_string(seed) + ": not saved until Save world";
}
std::string lvl_world_save(bool confirmed) {
  if (!g_lvl.ready || g_lvl.mode != "world") return "nothing open";
  if (!confirmed) return g_lvl.msg = "not saved: the world save is only written after Yes in the panel";
  if (g_lvl.rec != g_lvl.orig) { // a new seed: the record keeps it, or the save (checked against the record's seed) would never load
    std::string r = lvl_save();
    if (r.rfind("saved", 0) != 0) return r;
  }
  post_event(g_workers[0], "ed_wsave", "");
  return g_lvl.msg = "saving the world to " + g_lvl.save_path;
}

static void builder_event(const std::string&,const std::string&);
void editor_event(int i, const std::string& name, const std::string& what) {
  if (!i && (name=="ed_built" || name=="ed_builder_hit")) return builder_event(name,what);
  if (i != g_lvl.worker) return; // an answer for an edit mode already left
  if (name == "ed_ready") {
    nlohmann::json j = nlohmann::json::parse(read_text(what), nullptr, false);
    if (!j.is_object() || !j.value("rec", nlohmann::json()).is_object()) return void(g_lvl.msg = "the worker's record did not read: " + what);
    if (g_lvl.ready) { // the worker restarted (a crash or a live rebuild) and is back in edit mode: it shows the edits again
      if (g_lvl.mode != "world") lvl_send(), post_event(g_workers[i], "ed_sel", std::to_string(g_lvl.sel));
      else g_lvl.rec = g_lvl.orig, g_lvl.msg = "the game worker restarted: its unsaved block changes came back from engine/run/game_block_edits.json (a new seed's world does not)";
      if (g_lvl.mode == "level") {
        post_event(g_workers[i], "ed_grid_y", std::to_string(g_lvl.grid_layer));
        post_event(g_workers[i], "ed_view", std::to_string(int(g_lvl.projection)));
      }
      return;
    }
    g_lvl.ready = true;
    g_lvl.mode = j.value("mode", "room"), g_lvl.area = i == 1 ? "room" : "game";
    g_lvl.rec = g_lvl.orig = j["rec"];
    g_lvl.grid_layer = j.value("grid_layer", 0.0f);
    g_lvl.key = Lib::norm(g_lvl.rec.value("prompt", ""));
    g_lvl.save_path = j.value("save", "");
    g_lvl.blocks.clear();
    for (auto& b : j.value("blocks", nlohmann::json::array())) g_lvl.blocks.push_back(b);
    g_lvl.msg = "editing the " + g_lvl.area + " \"" + g_lvl.key + "\"" + (g_lvl.mode == "world" ? " (the block world)" : "");
  } else if (name == "ed_target") {
    using nlohmann::json;
    json result = json::parse(what, nullptr, false);
    if (!result.is_object() || result.value("id", 0u) != g_lvl.target_request || g_lvl.placement == 0) return;
    if (!result.contains("p")) {
      g_lvl.msg = "Aim at a floor, wall, or the active grid layer.";
      return;
    }
    glm::vec3 point = v3(result["p"]);
    int added = -1;
    bool changed = false;
    if (g_lvl.placement == 1) {
      EditGrid grid = edit_grid(g_lvl.rec);
      glm::vec3 size(g_lvl.block_size[0], g_lvl.block_size[1], g_lvl.block_size[2]), normal = v3(result["normal"]);
      int axis = 0;
      for (int i = 1; i < 3; i++) if (fabsf(normal[i]) > fabsf(normal[axis])) axis = i;
      glm::vec3 centre;
      for (int i = 0; i < 3; i++) {
        float max_cell = std::max(0.0f, floorf((grid.size[i] - size[i]) / grid.step));
        centre[i] = std::clamp(floorf(point[i] / grid.step), 0.0f, max_cell) * grid.step + size[i] * 0.5f;
      }
      float support = glm::dot(glm::abs(normal), size) * 0.5f;
      centre[axis] += (support - glm::dot(normal, centre - point)) / normal[axis];
      json item = grid_block(centre, size);
      if (grid_block_fits(item, grid)) changed = lvl_change([&](json& rec) {
        if (!rec.contains("items")) rec["items"] = json::array();
        rec["items"].push_back(item);
        added = (int)rec["items"].size() - 1;
        return true;
      });
      if (!changed) g_lvl.msg = "The block must fit inside the grid. Change its size or choose another face.";
    } else if (g_lvl.placement == 2 && g_lvl.target_item == g_lvl.sel) {
      changed = lvl_change([&](json& rec) { return ed_set_pos(rec, g_lvl.target_item, point); });
      if (!changed) g_lvl.msg = "The object is already there or would extend outside the grid.";
    } else if (g_lvl.placement == 3) {
      changed = lvl_change([&](json& rec) {
        const std::string& asset = g_lvl.placement_asset;
        added = asset.rfind("piece:", 0) == 0 ? ed_add_piece(rec, asset.substr(6), point) : ed_add(rec, asset, point);
        return added >= 0;
      });
    }
    if (added >= 0) lvl_select(added);
    if (changed) {
      if (g_lvl.placement == 2) g_lvl.placement = 0;
      g_lvl.msg = "Edit applied";
    }
  } else if (name == "ed_pick") lvl_select(atoi(what.c_str()));
  else if (name == "ed_drag") { // the drag handle: one drag, one undo step; the record goes back at most every 80 ms
    if (g_lvl.ready && g_lvl.mode != "world" && g_lvl.hist.drag(g_lvl.rec, what)) g_lvl.send = true;
  }
  else if (name == "ed_cam") sscanf(what.c_str(), "%f %f %f %f %f %f %f %f", &g_lvl.cam[0], &g_lvl.cam[1], &g_lvl.cam[2], &g_lvl.cam[3], &g_lvl.cam[4], &g_lvl.drop[0], &g_lvl.drop[1], &g_lvl.drop[2]);
  else if (name == "ed_world") g_lvl.world = what;
}

static bool g_gesture;
static void lvl_tick() { // every frame: a drag's record out, a restarted worker back into edit mode
  if (g_lvl.worker < 0) return;
  Worker& w = g_workers[g_lvl.worker];
  if (g_gesture && !ImGui::IsMouseDown(0) && !ImGui::IsAnyItemActive()) g_gesture = false, g_lvl.send = true; // the press is over: sent once more now
  if (g_lvl.send && GetTickCount64() - g_lvl.sent > 80) lvl_send();
  if (w.spawns != g_lvl.spawns && lvl_running(w)) {
    g_lvl.spawns = w.spawns;
    post_event(w, "ed_on", lvl_in(g_lvl.worker));
    log_line("level editor: the %s worker restarted, edit mode sent again", w.name);
  }
}

// The palette: the models in assets/index.json that make sense as level things.
struct Asset { std::string name, kind, path, describe; };
static const std::vector<Asset>& palette() {
  static std::vector<Asset> list;
  if (list.empty())
    for (auto& e : read_json(res_path("res://assets/index.json"))) {
      std::string kind = e.value("kind", ""), path = e.value("path", "");
      if ((kind == "prop" || kind == "level_piece" || kind == "pickup" || kind == "critter") && path.size() > 4 && path.substr(path.size() - 4) == ".glb")
        list.push_back({e.value("name", ""), kind, path, e.value("describe", "")});
    }
  static const nlohmann::json pieces = ed_pieces(); // kept: a range-for over a temporary's part dangles
  if (list.empty() || list.back().kind != "piece") // the level pieces (game/level_parts.json): doors, keys, levers, lifts...
    for (auto& [k, v] : pieces.items()) list.push_back({k, "piece", "piece:" + k, v.value("name", k) + " (level piece, game/pieces.h)"});
  return list;
}

static std::string hex_of(const float c[3]) {
  char t[8];
  snprintf(t, sizeof t, "#%02x%02x%02x", (int)std::lround(std::clamp(c[0], 0.0f, 1.0f) * 255), (int)std::lround(std::clamp(c[1], 0.0f, 1.0f) * 255), (int)std::lround(std::clamp(c[2], 0.0f, 1.0f) * 255));
  return t;
}
// One mouse press (a drag, a colour picked, a number typed) is one undo step; the record goes to the worker at most
// every 80 ms meanwhile, and once more when it ends.
static void gesture() {
  if (!g_gesture) g_lvl.hist.push(g_lvl.rec), g_gesture = true;
  g_lvl.send = true;
}
static void colour_field(const char* label, nlohmann::json& field) {
  glm::vec3 c = hex_colour(field.is_string() ? field.get<std::string>() : "#bcbcbc");
  float f[3] = {c.r, c.g, c.b};
  if (ImGui::ColorEdit3(label, f, ImGuiColorEditFlags_NoInputs)) gesture(), field = hex_of(f);
}
static bool drag_field(const char* label, float* v, int n, float speed, const char* fmt) {
  bool changed = n == 1 ? ImGui::DragFloat(label, v, speed, 0, 0, fmt) : ImGui::DragFloat3(label, v, speed, 0, 0, fmt);
  if (changed) gesture();
  return changed;
}

static void lvl_keys() { // the editor's keys over the edit view (never while a text box has the cursor)
  ImGuiIO& io = ImGui::GetIO();
  if (!g_lvl.ready || io.WantTextInput) return;
  bool ctrl = io.KeyCtrl;
  auto hit = [](ImGuiKey k) { return ImGui::IsKeyPressed(k, true); };
  if (g_lvl.mode == "world") {
    if (ctrl && hit(ImGuiKey_Z)) lvl_world(io.KeyShift ? "ed_redo" : "ed_undo");
    if (ctrl && hit(ImGuiKey_Y)) lvl_world("ed_redo");
    return;
  }
  float step = io.KeyShift ? 1.0f : io.KeyAlt ? 0.01f : 0.1f;
  // arrows move along the world axis nearest the camera's own forward / right
  float yaw = g_lvl.cam[3];
  glm::vec3 f(-sinf(yaw), 0, -cosf(yaw));
  if (fabsf(f.x) > fabsf(f.z)) f = glm::vec3(f.x > 0 ? 1.0f : -1.0f, 0, 0);
  else f = glm::vec3(0, 0, f.z > 0 ? 1.0f : -1.0f);
  glm::vec3 r(-f.z, 0, f.x), d(0);
  if (hit(ImGuiKey_UpArrow)) d += f;
  if (hit(ImGuiKey_DownArrow)) d -= f;
  if (hit(ImGuiKey_RightArrow)) d += r;
  if (hit(ImGuiKey_LeftArrow)) d -= r;
  if (hit(ImGuiKey_PageUp)) d.y += 1;
  if (hit(ImGuiKey_PageDown)) d.y -= 1;
  int s = g_lvl.sel;
  if (d != glm::vec3(0)) lvl_change([&](nlohmann::json& rec) { return ed_move(rec, s, d * step); });
  bool box = s >= 0 && s < (int)g_lvl.rec.value("items", nlohmann::json::array()).size() && !g_lvl.rec["items"][s].contains("glb");
  if (hit(ImGuiKey_RightBracket)) lvl_change([&](nlohmann::json& rec) { return ed_turn(rec, s, box ? 90.0f : io.KeyShift ? 90.0f : 15.0f); });
  if (hit(ImGuiKey_LeftBracket)) lvl_change([&](nlohmann::json& rec) { return ed_turn(rec, s, box ? -90.0f : io.KeyShift ? -90.0f : -15.0f); });
  if (hit(ImGuiKey_Equal) || hit(ImGuiKey_KeypadAdd)) lvl_change([&](nlohmann::json& rec) { return ed_scale(rec, s, 1.1f); });
  if (hit(ImGuiKey_Minus) || hit(ImGuiKey_KeypadSubtract)) lvl_change([&](nlohmann::json& rec) { return ed_scale(rec, s, 1 / 1.1f); });
  if (hit(ImGuiKey_Delete)) {
    int next = s;
    if (lvl_change([&](nlohmann::json& rec) { int n0 = (int)ed_objects(rec).size(); next = ed_delete(rec, s); return (int)ed_objects(rec).size() < n0; })) lvl_select(next);
  }
  if (ctrl && hit(ImGuiKey_D)) {
    int copy = -1;
    if (lvl_change([&](nlohmann::json& rec) { return (copy = ed_duplicate(rec, s)) >= 0; })) lvl_select(copy);
  }
  if (ctrl && hit(ImGuiKey_Z)) io.KeyShift ? lvl_redo() : lvl_undo();
  if (ctrl && hit(ImGuiKey_Y)) lvl_redo();
  if (ctrl && hit(ImGuiKey_S)) lvl_save();
  if (!ctrl && hit(ImGuiKey_F)) lvl_frame();
  if (hit(ImGuiKey_Escape)) {
    if (g_lvl.placement) g_lvl.placement = 0;
    else lvl_select(-1);
  }
}

static void lvl_grid_controls() {
  using nlohmann::json;
  ImGui::SeparatorText("Block grid");
  EditGrid grid = edit_grid(g_lvl.rec);
  float size[] = {grid.size.x, grid.size.y, grid.size.z}, step = grid.step;
  bool resize = ImGui::DragFloat3("Grid size X / Y / Z (m)", size, 0.25f, 0.25f, 512, "%.2f", ImGuiSliderFlags_AlwaysClamp);
  resize |= ImGui::DragFloat("Cell size (m)", &step, 0.05f, 0.05f, 32, "%.2f", ImGuiSliderFlags_AlwaysClamp);
  if (resize) {
    EditGrid next{{size[0], size[1], size[2]}, step};
    bool fits = true;
    const json items = g_lvl.rec.value("items", json::array());
    for (const auto& item : items)
      if (is_grid_block(item) && !grid_block_fits(item, next)) { fits = false; break; }
    if (fits) {
      gesture();
      g_lvl.rec["edit_grid"] = {{"size", {size[0], size[1], size[2]}}, {"step", step}};
      grid = next;
    } else g_lvl.msg = "Resize would put a block outside the grid.";
  }
  if (ImGui::DragFloat("Layer Y (m)", &g_lvl.grid_layer, 0.05f, 0, grid.size.y, "%.2f", ImGuiSliderFlags_AlwaysClamp) ||
      g_lvl.grid_layer > grid.size.y) {
    g_lvl.grid_layer = std::clamp(g_lvl.grid_layer, 0.0f, grid.size.y);
    post_event(g_workers[0], "ed_grid_y", std::to_string(g_lvl.grid_layer));
  }
  lvl_view_controls();
  if (g_lvl.placement == 1) ImGui::TextWrapped("Click to place a block on the active layer or an exposed block face.");
  if (g_lvl.placement == 2) ImGui::TextWrapped("Click the wall or floor to move the selected object.");
  if (g_lvl.placement == 3) ImGui::TextWrapped("Click the wall or floor to place the palette object.");
  if (!g_lvl.rec.contains("edit_grid")) {
    if (chrome::button("Enable grid")) lvl_change([&](json& rec) {
      rec["edit_grid"] = {{"size", {grid.size.x, grid.size.y, grid.size.z}}, {"step", grid.step}};
      return true;
    });
    return;
  }
  if (chrome::button("Small block")) {
    std::fill_n(g_lvl.block_size, 3, grid.step);
    g_lvl.placement = 1;
    ++g_lvl.target_request;
  }
  ImGui::SameLine();
  if (chrome::button("Large block")) {
    std::fill_n(g_lvl.block_size, 3, grid.step * 4);
    g_lvl.placement = 1;
    ++g_lvl.target_request;
  }
  ImGui::SameLine();
  if (chrome::button("Select (Esc)")) g_lvl.placement = 0;
  if (ImGui::DragFloat3("Block size X / Y / Z (m)", g_lvl.block_size, 0.05f, 0.05f, 512, "%.2f", ImGuiSliderFlags_AlwaysClamp))
    ++g_lvl.target_request;
}

static void lvl_grid_import() {
  using nlohmann::json;
  if (!ImGui::TreeNode("Import 2D grid map")) return;
  static std::string path;
  ImGui::InputTextWithHint("##gridMapPath", "Full path to the Grid Map Editor JSON", &path);
  ImGui::BeginDisabled(path.empty());
  if (chrome::button("Replace grid blocks...")) ImGui::OpenPopup("Replace grid blocks?");
  ImGui::EndDisabled();
  if (ImGui::BeginPopupModal("Replace grid blocks?", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
    chrome::window_bezel();
    ImGui::TextUnformatted("Replace this level's grid blocks with floors from the grid map? Other objects stay in place.");
    if (chrome::button("Import floors")) {
      try {
        std::ifstream input(fs::u8path(path), std::ios::binary);
        if (!input) throw std::runtime_error("Could not open the grid map file.");
        json map = grid_map_blocks(json::parse(input));
        EditGrid dimensions = edit_grid(map);
        dimensions.size = glm::max(dimensions.size, edit_grid(g_lvl.rec).size);
        lvl_change([&](json& rec) {
          json items = json::array();
          if (rec.contains("items") && rec["items"].is_array())
            for (const auto& item : rec["items"])
              if (!is_grid_block(item)) items.push_back(item);
          for (auto& item : map["items"]) items.push_back(std::move(item));
          rec["items"] = std::move(items);
          rec["edit_grid"] = {{"size", {dimensions.size.x, dimensions.size.y, dimensions.size.z}},
                              {"step", dimensions.step}};
          return true;
        });
        lvl_select(-1);
        g_lvl.msg = "Imported grid-map floors. Undo restores the previous blocks.";
      } catch (const std::exception& error) { g_lvl.msg = std::string("Grid map import: ") + error.what(); }
      ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (chrome::button("Cancel")) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }
  ImGui::TreePop();
}

static void lvl_block_properties(nlohmann::json& item) {
  using nlohmann::json;
  auto update_shape = [&](json next) {
    if (!grid_block_fits(next, edit_grid(g_lvl.rec))) {
      g_lvl.msg = "The shape must have volume and fit inside the grid.";
      return;
    }
    gesture();
    item = std::move(next);
  };
  glm::vec3 size = v3(item["s"]);
  float sizes[] = {size.x, size.y, size.z};
  if (ImGui::DragFloat3("Size X / Y / Z (m)", sizes, 0.02f, 0.01f, 512, "%.3f", ImGuiSliderFlags_AlwaysClamp)) {
    json next = item;
    next["s"] = {sizes[0], sizes[1], sizes[2]};
    update_shape(std::move(next));
  }
  if (ImGui::TreeNode("Vertex heights")) {
    std::array<float, 8> heights = item.value("heights", std::array<float, 8>{0, 0, 0, 0, 1, 1, 1, 1});
    static const char* labels[] = {"X- Z-", "X+ Z-", "X- Z+", "X+ Z+"};
    bool changed = false;
    for (int side = 0; side < 2; side++) {
      ImGui::TextUnformatted(side ? "Top (% of block height)" : "Bottom (% of block height)");
      for (int k = 0; k < 4; k++) {
        int index = k + side * 4;
        ImGui::PushID(index);
        float percent = heights[index] * 100;
        if (ImGui::SliderFloat(labels[k], &percent, side ? heights[k] * 100 + 1 : 0,
                               side ? 100 : heights[k + 4] * 100 - 1, "%.1f%%", ImGuiSliderFlags_AlwaysClamp)) {
          heights[index] = percent / 100;
          changed = true;
        }
        ImGui::PopID();
      }
    }
    if (changed) {
      json next = item;
      next["heights"] = heights;
      update_shape(std::move(next));
    }
    if (chrome::button("Reset heights") && item.contains("heights")) {
      json next = item;
      next.erase("heights");
      update_shape(std::move(next));
    }
    ImGui::TreePop();
  }
  if (ImGui::TreeNode("Straight-line cuts")) {
    static int face = 3, endpoint = 0;
    static float a[2] = {0, 0.25f}, b[2] = {0.75f, 1};
    static bool flip = false;
    const char* names[] = {"Left (Z / Y)", "Right (Y / Z)", "Bottom (X / Z)", "Top (Z / X)", "Front (Y / X)", "Back (X / Y)"};
    ImGui::Combo("Face", &face, names, 6);
    ImGui::TextWrapped("Click two points to draw a line. The shaded side is kept through the block.");
    constexpr float side = 104;
    ImVec2 origin = ImGui::GetCursorScreenPos();
    if (ImGui::InvisibleButton("Cut preview", {side, side})) {
      ImVec2 mouse = ImGui::GetIO().MousePos;
      float* p = endpoint ? b : a;
      p[0] = std::clamp((mouse.x - origin.x) / side, 0.0f, 1.0f);
      p[1] = std::clamp(1 - (mouse.y - origin.y) / side, 0.0f, 1.0f);
      endpoint = 1 - endpoint;
    }
    auto screen = [&](glm::vec2 p) { return ImVec2(origin.x + p.x * side, origin.y + (1 - p.y) * side); };
    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(origin, {origin.x + side, origin.y + side}, IM_COL32(25, 32, 43, 255));
    glm::vec2 start(a[0], a[1]), end(b[0], b[1]);
    if (flip) std::swap(start, end);
    auto distance = [&](glm::vec2 p) { return (end.x - start.x) * (p.y - start.y) - (end.y - start.y) * (p.x - start.x); };
    const glm::vec2 square[] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
    std::vector<ImVec2> polygon;
    for (int k = 0; k < 4; k++) {
      glm::vec2 p = square[k], q = square[(k + 1) % 4];
      float dp = distance(p), dq = distance(q);
      if (dp >= 0) polygon.push_back(screen(p));
      if ((dp < 0) != (dq < 0)) polygon.push_back(screen(glm::mix(p, q, dp / (dp - dq))));
    }
    if (polygon.size() >= 3) draw->AddConvexPolyFilled(polygon.data(), (int)polygon.size(), IM_COL32(39, 107, 122, 255));
    draw->AddLine(screen(start), screen(end), IM_COL32(247, 187, 91, 255), 2);
    draw->AddCircleFilled(screen(start), 3, IM_COL32_WHITE);
    draw->AddCircleFilled(screen(end), 3, IM_COL32_WHITE);
    ImGui::SliderFloat2("Point A", a, 0, 1, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat2("Point B", b, 0, 1, "%.3f", ImGuiSliderFlags_AlwaysClamp);
    ImGui::Checkbox("Flip kept side", &flip);
    if (chrome::button("Apply cut")) {
      if (auto cut = block_cut_plane(face, start, end)) {
        json next = item;
        if (!next.contains("cuts")) next["cuts"] = json::array();
        if (next["cuts"].size() < 32) {
          next["cuts"].push_back({cut->x, cut->y, cut->z, cut->w});
          update_shape(std::move(next));
        } else g_lvl.msg = "This block has reached 32 cuts.";
      } else g_lvl.msg = "The cut needs two distinct points.";
    }
    if (item.contains("cuts") && !item["cuts"].empty()) {
      ImGui::SameLine();
      if (chrome::button("Remove last cut")) {
        json next = item;
        next["cuts"].erase(next["cuts"].end() - 1);
        update_shape(std::move(next));
      }
    }
    ImGui::TreePop();
  }
  if (ImGui::TreeNode("Surface textures")) {
    json tint = item.value("c", json("#ffffff"));
    colour_field("Tint", tint);
    if (tint != item.value("c", json("#ffffff"))) item["c"] = std::move(tint);
    for (const auto& [key, label, fallback] : {std::array{"texture", "Base texture", "concrete"},
                                              std::array{"texture_b", "Blend texture", "metal_plate"}}) {
      std::string value = item.value(key, fallback);
      if (chrome::combo(label, value.c_str())) {
        for (const char* name : block_textures())
          if (ImGui::Selectable(name, value == name) && value != name) gesture(), item[key] = name;
        ImGui::EndCombo();
      }
    }
    float strength = item.value("blend", 0.0f) * 100;
    if (ImGui::SliderFloat("Gradient strength", &strength, 0, 100, "%.0f%%", ImGuiSliderFlags_AlwaysClamp))
      gesture(), item["blend"] = strength / 100;
    int axis = item.value("gradient_axis", 1);
    if (ImGui::Combo("Gradient direction", &axis, "X\0Y\0Z\0")) gesture(), item["gradient_axis"] = axis;
    bool reverse = item.value("gradient_reverse", false);
    if (ImGui::Checkbox("Reverse gradient", &reverse)) gesture(), item["gradient_reverse"] = reverse;
    ImGui::TreePop();
  }
}

static void lvl_properties() {
  auto objs = ed_objects(g_lvl.rec);
  int s = g_lvl.sel;
  if (s < 0 || s >= (int)objs.size()) return void(ImGui::TextDisabled("nothing selected: click a thing in the view or the list"));
  ImGui::SeparatorText(objs[s].label.c_str());
  float p[3] = {objs[s].p.x, objs[s].p.y, objs[s].p.z};
  if (drag_field("position", p, 3, 0.01f, "%.3f")) ed_set_pos(g_lvl.rec, s, {p[0], p[1], p[2]});
  if (objs[s].item >= 0) {
    nlohmann::json& it = g_lvl.rec["items"][objs[s].item];
    if (is_grid_block(it)) lvl_block_properties(it);
    else if (it.contains("glb")) {
      float yaw = it.value("yaw", 0.0f), sc = it.value("scale", 1.0f);
      if (drag_field("turn (yaw)", &yaw, 1, 0.5f, "%.1f")) it["yaw"] = std::round(yaw * 10) / 10;
      if (drag_field("scale", &sc, 1, 0.005f, "%.3f") && sc > 0.01f) it["scale"] = std::round(sc * 1000) / 1000;
      nlohmann::json side = sidecar(it["glb"].get<std::string>()), parts = side.is_object() ? side.value("parts", nlohmann::json::object()) : nlohmann::json::object(); // the model's own part colours
      if (!parts.empty()) ImGui::TextDisabled("part colours (the model's own until changed)");
      for (auto& [part, def] : parts.items()) {
        if (!it.contains("c") || !it["c"].is_object()) it["c"] = nlohmann::json::object();
        nlohmann::json field = it["c"].value(part, def);
        nlohmann::json was = field;
        colour_field(part.c_str(), field);
        if (field != was) it["c"][part] = field;
        if (it["c"].empty()) it.erase("c");
      }
    } else {
      float sz[3] = {0.1f, 0.1f, 0.1f};
      if (it.contains("s") && it["s"].is_array()) sz[0] = it["s"][0], sz[1] = it["s"][1], sz[2] = it["s"][2];
      if (drag_field("size", sz, 3, 0.01f, "%.3f")) it["s"] = {std::round(std::max(0.01f, sz[0]) * 1000) / 1000, std::round(std::max(0.01f, sz[1]) * 1000) / 1000, std::round(std::max(0.01f, sz[2]) * 1000) / 1000};
      if (it.contains("c") && it["c"].is_string()) colour_field("colour", it["c"]);
    }
    if (it.contains("kind")) { // a level piece's links (pieces.h): its name, key colour, the flag it sets or follows, the level after
      ImGui::TextDisabled("level piece links (empty: none)");
      for (const char* f : {"id", "key", "sets", "flag", "next", "creature"}) {
        if (it.contains(f) && !it[f].is_string()) continue;
        std::string v = it.value(f, std::string());
        if (ImGui::InputText(f, &v)) {
          gesture();
          if (v.empty()) it.erase(f);
          else it[f] = v;
        }
      }
    }
    if (g_lvl.worker == 0 && (it.contains("glb") || it.contains("s"))) {
      if (chrome::button("Snap to wall or floor")) {
        g_lvl.placement = 2;
        ++g_lvl.target_request;
      }
      ImGui::SameLine();
    }
    if (chrome::button("Duplicate")) {
      int copy = -1;
      if (lvl_change([&](nlohmann::json& rec) { return (copy = ed_duplicate(rec, s)) >= 0; })) lvl_select(copy);
    }
    ImGui::SameLine();
    if (chrome::button("Delete")) {
      int next = s;
      if (lvl_change([&](nlohmann::json& rec) { next = ed_delete(rec, s); return true; })) lvl_select(next);
    }
    ImGui::SameLine();
  }
  if (chrome::button("Look at it (F)")) lvl_frame();
}

static void lvl_palette() {
  static std::string search;
  static int kind = 0;
  const char* kinds[] = {"all", "prop", "level_piece", "pickup", "critter", "piece"};
  ImGui::SetNextItemWidth(140);
  ImGui::Combo("##kind", &kind, kinds, 6);
  ImGui::SameLine(), ImGui::SetNextItemWidth(-1);
  ImGui::InputTextWithHint("##find", "search models (assets/index.json)", &search);
  static std::string picked;
  std::string s = lower(search);
  ImGui::BeginChild("##palette", ImVec2(0, 150), ImGuiChildFlags_Borders);
  for (auto& a : palette()) {
    if (kind && a.kind != kinds[kind]) continue;
    if (!s.empty() && lower(a.name + " " + a.describe).find(s) == std::string::npos) continue;
    if (ImGui::Selectable((a.name + "  (" + a.kind + ")").c_str(), picked == a.path)) picked = a.path;
    if (ImGui::IsItemHovered() && !a.describe.empty()) ImGui::SetTooltip("%s", a.describe.c_str());
  }
  ImGui::EndChild();
  ImGui::BeginDisabled(picked.empty());
  if (g_lvl.worker == 0) {
    if (chrome::button("Place on wall or floor")) {
      g_lvl.placement = 3;
      g_lvl.placement_asset = picked;
      ++g_lvl.target_request;
    }
    ImGui::SameLine();
  }
  if (chrome::button("Add where the view looks")) {
    int added = -1;
    glm::vec3 at(g_lvl.drop[0], g_lvl.drop[1], g_lvl.drop[2]);
    if (lvl_change([&](nlohmann::json& rec) { return (added = picked.rfind("piece:", 0) == 0 ? ed_add_piece(rec, picked.substr(6), at) : ed_add(rec, picked, at)) >= 0; })) lvl_select(added);
  }
  ImGui::EndDisabled();
}

static void lvl_world_panel() {
  ImGui::TextWrapped("%s", g_lvl.world.c_str());
  ImGui::SeparatorText("tool (left click in the view)");
  if (size_t at = g_lvl.world.find(" tool="); at != std::string::npos) g_lvl.tool = g_lvl.world.substr(at + 6, g_lvl.world.find(' ', at + 6) - at - 6); // as the worker has it
  for (const char* t : {"place", "remove", "corner"}) {
    if (ImGui::RadioButton(t, g_lvl.tool == t)) g_lvl.tool = t, lvl_world("ed_tool", g_lvl.tool == "place" ? "place " + g_lvl.block : g_lvl.tool);
    ImGui::SameLine();
  }
  ImGui::NewLine();
  static std::string search;
  ImGui::SetNextItemWidth(-1);
  ImGui::InputTextWithHint("##bfind", "search blocks", &search);
  ImGui::BeginChild("##blocks", ImVec2(0, 130), ImGuiChildFlags_Borders);
  for (auto& b : g_lvl.blocks)
    if ((search.empty() || b.find(lower(search)) != std::string::npos) && ImGui::Selectable(b.c_str(), g_lvl.block == b)) {
      g_lvl.block = b, g_lvl.tool = "place";
      lvl_world("ed_tool", "place " + b);
    }
  ImGui::EndChild();
  ImGui::SeparatorText("box fill (corner tool, or type the corners)");
  static int a[3], c[3];
  auto parse = [](const char* key, int* v) {
    size_t at = g_lvl.world.find(key);
    if (at != std::string::npos) sscanf(g_lvl.world.c_str() + at + strlen(key), "%d,%d,%d", &v[0], &v[1], &v[2]);
  };
  if (!ImGui::IsAnyItemActive()) parse(" a=", a), parse(" b=", c);
  bool typed = ImGui::InputInt3("corner A", a);
  typed |= ImGui::InputInt3("corner B", c);
  if (typed) lvl_world("ed_box", std::to_string(a[0]) + " " + std::to_string(a[1]) + " " + std::to_string(a[2]) + " " + std::to_string(c[0]) + " " + std::to_string(c[1]) + " " + std::to_string(c[2]));
  if (chrome::button(("Fill with " + g_lvl.block).c_str())) lvl_world("ed_fill", g_lvl.block);
  ImGui::SameLine();
  if (chrome::button("Clear to air")) lvl_world("ed_fill", "air");
  ImGui::SameLine();
  if (chrome::button("Undo (Ctrl+Z)")) lvl_world("ed_undo");
  ImGui::SameLine();
  if (chrome::button("Redo (Ctrl+Y)")) lvl_world("ed_redo");
  ImGui::SeparatorText("world");
  static int seed = 0;
  if (!ImGui::IsAnyItemActive()) seed = (int)g_lvl.rec.value("sandbox", nlohmann::json::object()).value("seed", 1.0);
  ImGui::SetNextItemWidth(120);
  ImGui::InputInt("seed", &seed);
  ImGui::SameLine();
  if (chrome::button("Make the world from this seed")) lvl_regen(seed);
  if (chrome::button("Set the spawn point at the cross")) lvl_world("ed_spawn");
  ImGui::SetItemTooltip("the block in the middle of the view: where a new player and a knocked-out one wake");
  if (chrome::button("Save world...")) ImGui::OpenPopup("Save the block world?");
  ImGui::SameLine();
  if (chrome::button("Throw away block changes")) lvl_discard();
  if (ImGui::BeginPopupModal("Save the block world?", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
    chrome::window_bezel();
    ImGui::Text("This replaces the saved world of \"%s\":", g_lvl.key.c_str());
    ImGui::TextUnformatted(g_lvl.save_path.c_str());
    if (g_lvl.rec != g_lvl.orig) ImGui::TextColored(ImVec4(1, 0.7f, 0.3f, 1), "The new seed is saved in the game's record too (prompts.json).");
    if (chrome::button("Yes, save it")) lvl_world_save(true), ImGui::CloseCurrentPopup();
    ImGui::SameLine();
    if (chrome::button("Cancel")) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }
}

struct StudioPropJob {
  HANDLE process = nullptr;
  std::string request, status, task, retained;
  ULONGLONG poll_at = 0;
};
static StudioPropJob prop_job;

static void open_prop_result(bool folder) {
  auto& job = prop_job;
  auto path = fs::path(res_path("res://work/local-ai/outputs/props")) / job.retained;
  if (!folder) path /= "ore.png";
  if (reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL)) <= 32)
    job.status = "Could not open " + path.string();
}

static void start_studio_prop(bool revision, bool clipboard) {
  auto& job = prop_job;
  if (job.process || !g_auto_generation) return;
  const auto helper = res_path("res://tools/studio_prop.py");
  const auto python = res_path("res://work/local-ai/venv/Scripts/python.exe");
  const auto dir = fs::path(res_path("res://work/local-ai/outputs/editor"));
  std::error_code ec;
  fs::create_directories(dir, ec);
  job.request = (dir / ("prop-" + std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount64()) + ".json")).string();
  const nlohmann::json spec = {{"task", job.task}, {"clipboard", clipboard}, {"previous", revision ? job.retained : ""}};
  if (ec || !write_atomic(job.request, spec.dump())) {
    job.status = "Could not save the prop request.";
    return;
  }
  const char* args[] = {python.c_str(), helper.c_str(), job.request.c_str(), nullptr};
  job.process = start_agent(args);
  job.status = job.process ? "Starting Local Modeller..." : "Could not start the local Python environment.";
  if (job.process) job.task.clear();
}

static void tick_studio_prop() {
  auto& job = prop_job;
  if (!job.process || GetTickCount64() < job.poll_at) return;
  job.poll_at = GetTickCount64() + 500;
  int code = 0;
  bool done = agent_finished(job.process, code);
  auto info = nlohmann::json::parse(read_all(job.request), nullptr, false);
  if (info.is_object() && info.contains("status") && info["status"].is_string())
    job.status = info["status"].get<std::string>();
  if (!done) return;
  CloseHandle(job.process);
  job.process = nullptr;
  if (code == agent_stopped_code) job.status = "Modeling stopped. Previous results are unchanged.";
  else if (!info.is_object() || !info.contains("status") || !info.contains("job"))
    job.status = "Local Modeller exited without a result. Check " + job.request;
  else if (code != 0) job.status += " See " + fs::path(job.request).replace_extension(".log").string();
  else if (info["job"].is_string()) {
    const auto name = info["job"].get<std::string>();
    if (name.starts_with("local-modeller-") && name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-") == std::string::npos) {
      job.retained = name;
      open_prop_result(false);
    }
  }
}

static void studio_prop_controls() {
  auto& job = prop_job;
  static bool revise = false;
  static bool clipboard = false;
  if (chrome::button("Use Local AI")) {
    revise = false;
    ImGui::OpenPopup("Use Local AI");
  }
  ImGui::SetItemTooltip("Create or revise a standalone 3D prop with Local Modeller");
  const ImVec2 space = ImGui::GetMainViewport()->WorkSize;
  ImGui::SetNextWindowSizeConstraints({0, 0}, {space.x * .94f, space.y * .92f});
  ImGui::SetNextWindowSize({std::min(526.f, space.x * .94f), 0}, ImGuiCond_Always);
  if (ImGui::BeginPopupModal("Use Local AI", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
    chrome::window_bezel();
    ImGui::SeparatorText("Local Modeller  /  3D prop");
    if (!job.retained.empty()) {
      if (ImGui::RadioButton("New prop", !revise)) revise = false;
      ImGui::SameLine();
      if (ImGui::RadioButton("Revise last prop", revise)) revise = true;
    }
    if (revise) {
      ImGui::TextWrapped("Ore will reuse the last reference and model. Describe only the change you want.");
      ImGui::TextWrapped("Example: Make the drawer pull smaller and keep the legs the same.");
    } else {
      ImGui::TextWrapped("1. Supply one clear image of your prop. Use PNG, JPEG or WebP.");
      if (ImGui::RadioButton("Choose a file", !clipboard)) clipboard = false;
      ImGui::SameLine();
      if (ImGui::RadioButton("Use clipboard", clipboard)) clipboard = true;
      ImGui::TextWrapped("%s", clipboard ? "Copy one image or image file before submitting. Ore reads it only when you submit." :
                         "The file picker opens after you submit. Cancel it to skip the job.");
      ImGui::Spacing();
      ImGui::TextWrapped("2. Optionally describe the size in metres, materials, colors and important details.");
      ImGui::TextWrapped("Example: A 0.76 m tall oak desk with tapered legs, one drawer and a brass pull.");
    }
    ImGui::Spacing();
    ImGui::TextUnformatted(revise ? "Revision details" : "Prop description (optional)");
    ImGui::InputTextMultiline("##propBrief", &job.task, {-1, ImGui::GetTextLineHeight() * 3.6f});
    ImGui::TextWrapped("Local Modeller runs in local model on this computer. Blender saves an editable model and GLB. Ore opens the preview automatically.");
    ImGui::TextWrapped("Matching requests reuse saved results. Nothing is added to the level automatically.");
    if (!g_auto_generation) ImGui::TextWrapped("Turn on Auto Generation on the play screen to submit.");
    if (job.process) ImGui::TextWrapped("A prop job is already running.");
    ImGui::BeginDisabled(job.process || !g_auto_generation || (revise && job.task.find_first_not_of(" \t\r\n") == std::string::npos));
    if (chrome::button(revise ? "Submit revision" : clipboard ? "Model copied image" : "Choose file and model", {}, true)) {
      start_studio_prop(revise, clipboard);
      if (job.process) ImGui::CloseCurrentPopup();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (chrome::button("Cancel") || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }
  if (!job.status.empty()) ImGui::TextWrapped("%s", job.status.c_str());
  if (!job.retained.empty()) {
    if (chrome::button("Open model folder")) open_prop_result(true);
    if (ImGui::GetContentRegionAvail().x > 295) ImGui::SameLine();
    if (chrome::button("View Ore capture")) open_prop_result(false);
  }
}


static void level_panel() {
  focus_if("Level");
  if (ImGui::Begin("Level")) dock_bezel();
  if (g_lvl.worker < 0) {
    ImGui::TextWrapped("Edit the room on the webcam, or the game on the television: a level's things, or the block world. "
                       "The edit view runs inside that area's own worker; the other area keeps playing.");
    if (chrome::button("Edit the room")) lvl_enter(1);
    ImGui::SameLine();
    if (chrome::button("Edit the game")) lvl_enter(0);
    ImGui::SameLine();
    if (chrome::button("Load Switchyard")) box_enter("game", "switchyard");
    studio_prop_controls();
    if (!g_lvl.msg.empty()) ImGui::TextWrapped("%s", g_lvl.msg.c_str());
    ImGui::End();
    return;
  }
  bool dirty = lvl_dirty(), world = g_lvl.mode == "world";
  ImGui::PushTextWrapPos(0);
  ImGui::TextColored(chrome::color(dirty || lvl_unsaved_blocks() ? chrome::warning : chrome::ready), "%s%s", g_lvl.msg.c_str(),
                     dirty ? "  (changes not saved)" : lvl_unsaved_blocks() ? "  (block changes not saved)" : "");
  ImGui::PopTextWrapPos();
  if (!world) {
    if (chrome::button("Save")) lvl_save();
    ImGui::SameLine();
    ImGui::BeginDisabled(g_lvl.hist.past.empty());
    if (chrome::button("Undo")) lvl_undo();
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::BeginDisabled(g_lvl.hist.future.empty());
    if (chrome::button("Redo")) lvl_redo();
    ImGui::EndDisabled();
    ImGui::SameLine();
  }
  if (chrome::button("Leave")) {
    if (dirty || lvl_unsaved_blocks()) g_lvl.leave_play = false, ImGui::OpenPopup("Leave the level editor?");
    else lvl_leave();
  }
  if (g_lvl.worker == 0) {
    ImGui::SameLine();
    if (chrome::button("Play from here")) {
      if (dirty || lvl_unsaved_blocks()) g_lvl.leave_play = true, ImGui::OpenPopup("Leave the level editor?");
      else lvl_leave(true);
    }
    ImGui::SetItemTooltip("leave edit mode with the player where the camera is");
  }
  if (ImGui::BeginPopupModal("Leave the level editor?", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
    chrome::window_bezel();
    ImGui::TextUnformatted(world ? "The block changes are not saved." : "The changes to this record are not saved.");
    if (!world && chrome::button(g_lvl.leave_play ? "Save and play" : "Save and leave")) {
      lvl_save();
      if (!lvl_dirty()) lvl_leave(g_lvl.leave_play), ImGui::CloseCurrentPopup();
    }
    if (!world) ImGui::SameLine();
    if (chrome::button(g_lvl.leave_play ? "Discard and play" : "Discard and leave"))
      lvl_discard(), lvl_leave(g_lvl.leave_play), ImGui::CloseCurrentPopup();
    ImGui::SameLine();
    if (chrome::button("Stay")) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();
  }
  ImGui::PushTextWrapPos(0);
  if (g_lvl.projection == EdProjection::Perspective)
    ImGui::TextDisabled("view: right button held + move: look; WASD fly, Q/E down/up, Shift fast");
  ImGui::PopTextWrapPos();
  if (!g_lvl.ready) return void(ImGui::End());
  if (world) {
    lvl_world_panel();
    ImGui::End();
    return;
  }
  if (g_lvl.worker == 0) {
    lvl_grid_controls();
    lvl_grid_import();
  }
  ImGui::PushTextWrapPos(0);
  ImGui::TextDisabled("drag the handle: arrows move (x red, y green, z blue), the ring turns, the white cube scales (up: bigger); Ctrl held: 0.25 m / 15 degree / 0.1 steps");
  ImGui::TextDisabled("click: select; arrows / PgUp PgDn move (Shift x10, Alt x0.1); [ ] turn; - = scale; Del; Ctrl+D copy; Ctrl+Z / Ctrl+Y; Ctrl+S save; F look at");
  ImGui::PopTextWrapPos();
  auto objs = ed_objects(g_lvl.rec);
  ImGui::SeparatorText(("things (" + std::to_string(objs.size()) + ")").c_str());
  ImGui::BeginChild("##things", ImVec2(0, 190), ImGuiChildFlags_Borders);
  for (int i = 0; i < (int)objs.size(); i++) {
    ImGui::PushID(i);
    if (ImGui::Selectable(objs[i].label.c_str(), g_lvl.sel == i)) lvl_select(i);
    if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(0)) lvl_frame();
    if (g_lvl.sel == i && ImGui::IsWindowAppearing()) ImGui::SetScrollHereY();
    ImGui::PopID();
  }
  ImGui::EndChild();
  lvl_properties();
  studio_prop_controls();
  ImGui::SeparatorText("add a model");
  lvl_palette();
  ImGui::SeparatorText("the record's light");
  for (const char* k : {"sky", "ambient"})
    if (g_lvl.rec.contains(k) && g_lvl.rec[k].is_string()) colour_field(k, g_lvl.rec[k]), ImGui::SameLine();
  ImGui::NewLine();
  if (g_lvl.rec.contains("sun") && g_lvl.rec["sun"].is_array() && g_lvl.rec["sun"].size() == 2) {
    float sun[2] = {g_lvl.rec["sun"][0], g_lvl.rec["sun"][1]};
    if (ImGui::DragFloat2("sun (down, round)", sun, 0.5f, -180, 180, "%.1f")) gesture(), g_lvl.rec["sun"] = {std::round(sun[0] * 10) / 10, std::round(sun[1] * 10) / 10};
  }
  ImGui::End();
}

#include "builder_jobs.inc"
#include "builder_mechanics.inc"
#include "builder_world.inc"
#include "game_builder.inc"

void editor_stream_tick() {
  if (!g_editor) Builder::stop();
  tick_studio_prop();
  quick_box();
  lvl_tick();
  if (g_editor) lvl_keys();
}

extern UsageDisplay g_usage_display;
// Generation usage (moved here from the play screen): a tab beside Level; a layout saved before it existed docks it there too.
static void usage_panel() {
  if (ImGuiWindow* level = ImGui::FindWindowByName("Level"); level && level->DockId)
    ImGui::SetNextWindowDockID(level->DockId, ImGuiCond_FirstUseEver);
  if (ImGui::Begin("Usage")) {
    dock_bezel();
    g_usage_display.draw_details();
  }
  ImGui::End();
}

static void poses_panel() {
  if (ImGuiWindow* level = ImGui::FindWindowByName("Level"); level && level->DockId)
    ImGui::SetNextWindowDockID(level->DockId, ImGuiCond_FirstUseEver);
  if (ImGui::Begin("Poses")) {
    dock_bezel();
    draw_meme_page();
  }
  ImGui::End();
}

void editor_draw() {
  if (g_in_frame) {
    auto f = std::move(g_in_frame);
    g_in_frame = nullptr, f();
  }
  ImGuiViewport* vp = ImGui::GetMainViewport();
  ImGuiID dock = ImGui::GetID("studio_dock");
  if (!ImGui::DockBuilderGetNode(dock) || g_layout_reset) {
    g_layout_reset = false;
    ImGui::DockBuilderRemoveNode(dock);
    ImGui::DockBuilderAddNode(dock, ImGuiDockNodeFlags_DockSpace | ImGuiDockNodeFlags_PassthruCentralNode);
    ImGui::DockBuilderSetNodeSize(dock, vp->Size);
    ImGuiID bar, body, work, code, bottom, notes, files, build;
    ImGui::DockBuilderSplitNode(dock, ImGuiDir_Up, 84.0f / std::max(vp->Size.y, 480.0f), &bar, &body);
    ImGui::DockBuilderSplitNode(body, ImGuiDir_Left, .23f, &files, &work);
    ImGui::DockBuilderSplitNode(work, ImGuiDir_Down, .28f, &bottom, &code);
    ImGui::DockBuilderSplitNode(bottom, ImGuiDir_Left, .53f, &notes, &build);
    if (ImGuiDockNode* n = ImGui::DockBuilderGetNode(bar)) n->LocalFlags |= ImGuiDockNodeFlags_NoTabBar;
    ImGui::DockBuilderDockWindow("Editor", bar);
    ImGui::DockBuilderDockWindow("Code", code);
    ImGui::DockBuilderDockWindow("Prompts", code); // stage 5b: tabs beside Code
    ImGui::DockBuilderDockWindow("Simulator", code);
    ImGui::DockBuilderDockWindow("Level", code); // stage 5c
    ImGui::DockBuilderDockWindow("Game Builder", code);
    ImGui::DockBuilderDockWindow("Usage", code);
    ImGui::DockBuilderDockWindow("Poses", code);
    g_editor_focus = "Code";
    ImGui::DockBuilderDockWindow("Bug notes", notes);
    ImGui::DockBuilderDockWindow("Files", files);
    ImGui::DockBuilderDockWindow("Build", build);
    ImGui::DockBuilderFinish(dock);
  }
  ImGui::DockSpaceOverViewport(dock, vp, ImGuiDockNodeFlags_PassthruCentralNode);
  toolbar();
  if (Builder::panel()) return;
  focus_if("Code");
  code_panel();
  prompts_panel();
  simulator_panel();
  level_panel();
  usage_panel();
  poses_panel();
  lvl_keys();
  notes_panel();
  files_panel();
  build_panel();
}
