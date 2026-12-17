#include "extras_a.h"
#include "achievements.h"
#include "hud.h"
#include "doomer_state.h"
#include "doomer_ui.h"
#include "relay.h"
#include "units/failure_policy.h"
#include "progress.h"
#include "clock.h"
#include "talk.h"
#include "life.h"
#include "gd.h"
#include "library.h"
#include "sandbox.h"
#include "seats.h"
#include "combat.h"
#include "guns.h"
#include "melee.h"
#include "pack.h"
#include "ui_kit.h"
#include "charbuild.h"
#include "orbit.h"
#include "stance.h"
#include "boss.h"
#include "triggers.h"
#include "quest.h"
#include "cursor.h"
#include "versus.h"
#include "platform_fight.h"
#include "pm_session.h"
#include "floodworks.h"
#include "build.h"
#include "waves.h"
#include "towers.h"
#include "rts.h"
#include "swim.h"
#include "vehicle.h"
#include "map.h"
#include "roads.h"
#include "match.h"
#include "squad.h"
#include "scroll.h"
#include "cams.h"
#include "stealth.h"
#include "stalker.h"
#include "race.h"
#include "board.h"
#include "shot.h"
#include "sport.h"
#include "tactical.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <hb.h>
#include <stb_image.h>
#include <array>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <mutex>
#include <optional>
#include <sstream>
#include <string_view>
using nlohmann::json;

// ---------- text, as Godot's text server draws a FontFile with antialiasing off ----------
struct Font {
  FT_Face face = nullptr;
  hb_font_t* hb[64] = {};
};
static FT_Library g_ft;

static Font* font_file(const std::string& path) {
  static std::map<std::string, Font> fonts;
  Font& f = fonts[path];
  if (!f.face) {
    if (!g_ft) FT_Init_FreeType(&g_ft);
    if (FT_New_Face(g_ft, path.c_str(), 0, &f.face)) f.face = nullptr;
  }
  return f.face ? &f : nullptr;
}

// Lib.font: the named font, else the one whose genres best match the words ("press_start" when none does).
static Font* lib_font(std::string named, const std::string& words = "") {
  static const auto path = res_path("res://assets/fonts/fonts.json");
  static json all;
  static std::optional<std::filesystem::file_time_type> stamp;
  static std::chrono::steady_clock::time_point next_check;
  auto now = std::chrono::steady_clock::now();
  if (now >= next_check) {
    next_check = now + std::chrono::milliseconds(250);
    std::error_code ec;
    auto modified = std::filesystem::last_write_time(path, ec);
    if (ec) {
      all = nullptr;
      stamp.reset();
    } else if (stamp != modified) {
      all = read_json(path);
      stamp = modified;
    }
  }
  if (!all.contains(named)) {
    named = "press_start";
    size_t best = 0;
    std::string low = to_lower(words);
    for (const auto& [id, e] : all.items()) {
      size_t hits = 0;
      if (auto genres = e.find("genres"); genres != e.end())
        for (const auto& genre : *genres)
          if (const auto& tag = genre.get_ref<const std::string&>(); contains(low, tag)) hits += ulen(tag);
      if (hits > best) best = hits, named = id;
    }
  }
  return font_file(res_path("res://assets/fonts/" + named + ".ttf"));
}
// pause.gd's panel has no font of its own: Godot's fallback theme font (Open Sans SemiBold 16, antialiased),
// saved out of Godot by engine/tools/godot_game.gd.
static Font* default_font() { return font_file(std::string(ORE_ROOT) + "/game/default_font.ttf"); }

struct Glyph { int left, top, w, h; std::vector<uint8_t> a; };
struct Line { std::vector<std::pair<unsigned, float>> glyphs; float width = 0; };

static void set_size(Font* f, int size) { FT_Set_Pixel_Sizes(f->face, 0, size); }
static int ascent(Font* f, int size) { set_size(f, size); return (int)(f->face->size->metrics.ascender / 64); }
static int height(Font* f, int size) { set_size(f, size); return (int)((f->face->size->metrics.ascender - f->face->size->metrics.descender) / 64); }

static const Line& shape(Font* f, int size, const std::string& t) {
  static std::map<std::tuple<Font*, int, std::string>, Line> cache;
  auto key = std::make_tuple(f, size, t);
  if (auto it = cache.find(key); it != cache.end()) return it->second;
  if (cache.size() > 2000) cache.clear();
  hb_font_t*& font = f->hb[std::min(size, 63)];
  if (!font) {
    font = hb_font_create(hb_face_create(hb_blob_create((const char*)f->face->stream->base, (unsigned)f->face->stream->size, HB_MEMORY_MODE_READONLY, nullptr, nullptr), 0));
    hb_font_set_scale(font, size * 64, size * 64);
  }
  hb_buffer_t* b = hb_buffer_create();
  hb_buffer_add_utf8(b, t.c_str(), (int)t.size(), 0, (int)t.size());
  hb_buffer_guess_segment_properties(b);
  hb_shape(font, b, nullptr, 0);
  unsigned n = 0;
  hb_glyph_info_t* info = hb_buffer_get_glyph_infos(b, &n);
  hb_glyph_position_t* pos = hb_buffer_get_glyph_positions(b, &n);
  Line& out = cache[key];
  for (unsigned i = 0; i < n; i++) {
    out.glyphs.push_back({info[i].codepoint, out.width + roundf(pos[i].x_offset / 64.0f)});
    out.width += roundf(pos[i].x_advance / 64.0f); // each advance rounded to a whole pixel, as Godot's
  }
  hb_buffer_destroy(b);
  return out;
}

static const Glyph& glyph(Font* f, int size, unsigned gid, bool aa) {
  static std::map<std::tuple<Font*, int, unsigned, bool>, Glyph> cache;
  auto key = std::make_tuple(f, size, gid, aa);
  if (auto it = cache.find(key); it != cache.end()) return it->second;
  Glyph& g = cache[key];
  set_size(f, size);
  if (FT_Load_Glyph(f->face, gid, FT_LOAD_TARGET_LIGHT) || FT_Render_Glyph(f->face->glyph, aa ? FT_RENDER_MODE_NORMAL : FT_RENDER_MODE_MONO)) return g;
  FT_Bitmap& bm = f->face->glyph->bitmap;
  g = {f->face->glyph->bitmap_left, f->face->glyph->bitmap_top, (int)bm.width, (int)bm.rows};
  g.a.resize(g.w * g.h);
  for (int y = 0; y < g.h; y++)
    for (int x = 0; x < g.w; x++)
      g.a[y * g.w + x] = aa ? bm.buffer[y * bm.pitch + x] : (bm.buffer[y * bm.pitch + x / 8] >> (7 - x % 8) & 1) * 255;
  return g;
}

struct HudTextLayer {
  struct Run {
    Font* font;
    int size;
    float x, y;
    glm::vec4 colour;
    std::string value;
    int outline;
    float clip;
  };
  std::vector<Run> runs;

  void fade(float opacity) {
    for (auto& run : runs) run.colour.a *= 1.f - opacity;
  }
};

struct Canvas {
  uint8_t* px;
  int w, h;
  HudTextLayer* text_layer = nullptr;
  glm::ivec2 origin{};
  void blend(int x, int y, glm::vec4 c) { // c in 0-1, top row 0
    if (x < 0 || y < 0 || x >= w || y >= h || c.a <= 0) return;
    uint8_t* p = px + ((h - 1 - y) * w + x) * 4;
    for (int i = 0; i < 3; i++) p[i] = (uint8_t)std::clamp(p[i] + (c[i] * 255 - p[i]) * c.a + 0.5f, 0.0f, 255.0f);
    p[3] = 255;
  }
  void fill(float x, float y, float fw, float fh, glm::vec4 c) {
    if (c.a <= 0 || w <= 0 || h <= 0) return;
    const int left = std::clamp((int)roundf(x), 0, w), right = std::clamp((int)roundf(x + fw), 0, w);
    const int top = std::clamp((int)roundf(y), 0, h), bottom = std::clamp((int)roundf(y + fh), 0, h);
    if (left >= right || top >= bottom) return;
    const glm::vec3 source = glm::vec3(c) * 255.0f;
    for (int yy = top; yy < bottom; ++yy) {
      uint8_t* p = px + 4 * ((size_t)(h - 1 - yy) * w + left);
      for (int xx = left; xx < right; ++xx, p += 4) {
        for (int i = 0; i < 3; ++i)
          p[i] = (uint8_t)std::clamp(p[i] + (source[i] - p[i]) * c.a + 0.5f, 0.0f, 255.0f);
        p[3] = 255;
      }
    }
  }
};

static glm::vec4 rgba(const std::string& hex, float a = 1) { return glm::vec4(hex_colour(hex), a); }

// One line with its top at y; outline: Godot's outline_size (drawn first, a disc of half that round each pixel).
// clip > 0: a clip_text Button's width (the text server draws only the glyphs whose advance ends inside it).
static void raster_text(Canvas& cv, Font* f, int size, float x, float y, glm::vec4 col, const std::string& t,
                        int outline, bool aa, float clip, glm::vec2 offset = {}, glm::vec2 scale = {1, 1}) {
  const int base = (int)floorf(offset.y + (floorf(y) + ascent(f, size)) * scale.y);
  const int raster_size = std::max(1, (int)roundf(size * scale.y));
  outline = (int)roundf(outline * scale.y);
  const int r = outline / 2;
  float rr = outline * outline / 4.0f; // a disc of radius outline / 2 (3: the 8 pixels round, 2: the 4 beside)
  const Line& ln = shape(f, size, t);
  for (int pass = outline > 0 ? 0 : 1; pass < 2; pass++)
    for (size_t k = 0; k < ln.glyphs.size(); k++) {
      auto [gid, at] = ln.glyphs[k];
      if (clip > 0 && (k + 1 < ln.glyphs.size() ? ln.glyphs[k + 1].second : ln.width) > clip) break;
      const Glyph& g = glyph(f, raster_size, gid, aa);
      int ox = (int)floorf(offset.x + floorf(x + at) * scale.x) + g.left, oy = base - g.top;
      for (int yy = 0; yy < g.h; yy++)
        for (int xx = 0; xx < g.w; xx++) {
          float a = g.a[yy * g.w + xx] / 255.0f;
          if (a <= 0) continue;
          if (pass == 1) { cv.blend(ox + xx, oy + yy, glm::vec4(glm::vec3(col), col.a * a)); continue; }
          for (int dy = -r; dy <= r; dy++)
            for (int dx = -r; dx <= r; dx++)
              if (dx * dx + dy * dy <= rr) cv.blend(ox + xx + dx, oy + yy + dy, glm::vec4(0, 0, 0, col.a * a));
        }
    }
}

std::vector<std::string>* hud_text_log = nullptr;

static void text(Canvas& cv, Font* f, int size, float x, float y, glm::vec4 col, const std::string& t,
                 int outline = 0, bool aa = false, float clip = 0) {
  if (!f || col.a <= 0 || t.empty()) return;
  if (hud_text_log) hud_text_log->push_back(t);
  if (cv.text_layer) {
    cv.text_layer->runs.push_back({f, size, x + cv.origin.x, y + cv.origin.y, col, t, outline, clip});
    return;
  }
  raster_text(cv, f, size, x, y, col, t, outline, aa, clip);
}

static float width(Font* f, int size, const std::string& t) { return f ? shape(f, size, t).width : 0; }

// Ink bounds include overhangs and portions of glyphs outside the font's line metrics.
static glm::vec4 text_ink(Font* font, int size, const std::string& value, int outline) {
  glm::vec4 bounds(0);
  const int base = ascent(font, size);
  for (const auto& [id, at] : shape(font, size, value).glyphs) {
    const auto& g = glyph(font, size, id, true);
    if (g.w == 0 || g.h == 0) continue;
    bounds.x = std::min(bounds.x, floorf(at) + g.left);
    bounds.y = std::min(bounds.y, float(base - g.top));
    bounds.z = std::max(bounds.z, floorf(at) + g.left + g.w);
    bounds.w = std::max(bounds.w, float(base - g.top + g.h));
  }
  const int radius = outline / 2;
  return bounds + glm::vec4(-radius, -radius, radius, radius);
}
// Godot's autowrap (WORD_SMART): breaks at spaces, the space at a break dropped.
static std::vector<std::string> wrap(Font* f, int size, const std::string& t, float w) {
  std::vector<std::string> lines{""};
  for (auto& word : split(t, " ")) {
    std::string& line = lines.back();
    if (!line.empty() && width(f, size, line + " " + word) > w) lines.push_back(word);
    else line += (line.empty() ? "" : " ") + word;
  }
  return lines;
}

constexpr int LINE_SPACING = 3; // the default theme's Label line_spacing

// game.gd fit_size: the largest size (max_size down to 6) at which the text wraps to at most `lines` lines.
static int fit_size(Font* f, const std::string& t, float w, int max_size, int lines = 3) {
  for (int size = max_size; size > 5; size--)
    if ((int)wrap(f, size, t, w).size() * height(f, size) <= height(f, size) * lines + 0.5f) return size;
  return 6;
}

int hud_fit(const std::string& font, const std::string& text, float w, int max_size, int* lines) {
  Font* f = lib_font(font);
  int size = fit_size(f, text, w, max_size);
  *lines = (int)wrap(f, size, text, w).size();
  return size;
}

static std::string words_of(const json& rec) {
  std::string tags;
  for (auto& t : rec.value("tags", json::array())) tags += (tags.empty() ? "" : " ") + t.get<std::string>();
  return rec.value("genre", "") + " " + tags;
}

static std::vector<std::string> lines_of(const std::string& t) { // split at "\n", empty lines kept
  std::vector<std::string> out{""};
  for (char c : t)
    if (c == '\n') out.push_back("");
    else out.back() += c;
  return out;
}

// Keep the label inside both its parent and the viewport, including the outline.
static void label(Canvas& cv, Font* f, int size, float x, float y, float w, float h, glm::vec4 col, const std::vector<std::string>& lines, int outline, bool aa = false) {
  if (!f || lines.empty()) return;
  const float pad = outline / 2 + 1;
  const float right = std::min(float(cv.w), x + w) - pad;
  const float bottom = std::min(float(cv.h), y + h) - pad;
  x = std::max(0.f, x) + pad;
  y = std::max(0.f, y) + pad;
  w = right - x, h = bottom - y;
  if (w <= 0 || h <= 0) return;
  std::vector<std::string> rows;
  int lh, capacity;
  for (;; --size) {
    rows.clear();
    for (const auto& line : lines) {
      if (width(f, size, line) <= w) { rows.push_back(line); continue; }
      for (const auto& part : wrap(f, size, line, w)) {
        if (width(f, size, part) <= w) { rows.push_back(part); continue; }
        std::string fragment;
        for (size_t i = 0; i < part.size();) {
          size_t end = i + 1;
          while (end < part.size() && (uint8_t(part[end]) & 0xc0) == 0x80) ++end;
          auto glyph = part.substr(i, end - i);
          if (!fragment.empty() && width(f, size, fragment + glyph) > w) {
            rows.push_back(fragment);
            fragment.clear();
          }
          fragment += glyph;
          i = end;
        }
        rows.push_back(fragment);
      }
    }
    lh = height(f, size);
    capacity = int((h + LINE_SPACING) / (lh + LINE_SPACING));
    if (size <= 6 || int(rows.size()) <= capacity) break;
  }
  if (capacity < 1 || rows.empty()) return;
  size_t first = 0;
  if (rows.size() > size_t(capacity)) {
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    first = ((seconds / 4) % ((rows.size() + capacity - 1) / capacity)) * capacity;
  }
  const auto count = std::min(size_t(capacity), rows.size() - first);
  y += floorf((h - count * lh - (count - 1) * LINE_SPACING) / 2);
  for (size_t i = first; i < first + count; ++i, y += lh + LINE_SPACING)
    text(cv, f, size, x + floorf((w - width(f, size, rows[i])) / 2), y, col, rows[i], outline, aa);
}

struct MenuLayout {
  Font* title, *body;
  int title_size, item_size;
  bool large_labels;
  std::string align;
  float x, w, y, step, first;
  std::vector<std::string> name, items;
  glm::vec4 row(int i) const { return {x, first + i * step, w, step - 3}; }
};

static bool menu_shown(const Game& g) {
  return g.state == "title" && g.hud_visible && g.hud_t <= 0 && !g.hud.empty();
}

static const json& menu_art() {
  static const json manifest = [] {
    auto curated = read_json(res_path("res://assets/menus/titles.json"));
    auto catalog = read_json(res_path("res://assets/menus/catalog.json"));
    if (!curated.is_object()) curated = json::object();
    if (catalog.is_object()) curated.update(catalog);
    return curated;
  }();
  return manifest;
}

static std::string menu_art_title(const json& rec) {
  auto title = rec.value("title", "");
  auto tac = rec.find("tactical");
  return rec.contains("match") && tac != rec.end() && tac->is_object() ? tac->value("title_was", title) : title;
}

bool hud_menu_accent(const Game& g, glm::vec3& accent) {
  if (!g.rec.is_object()) return false;
  if (hud_ember_court(g)) {
    accent = hex_colour("#ffd180");
    return true;
  }
  const auto& manifest = menu_art();
  auto entry = manifest.find(menu_art_title(g.rec));
  if (entry == manifest.end()) return false;
  accent = hex_colour(entry->value("accent", "#f7c46b"));
  return true;
}

static MenuLayout menu_layout(const Game& g, int w, int h) {
  MenuLayout m{};
  const auto title = menu_art_title(g.rec);
  const auto& manifest = menu_art();
  static const json defaults = json::object();
  auto entry = manifest.find(title);
  const auto& design = entry == manifest.end() ? defaults : *entry;
  m.large_labels = design.value("large_labels", false);
  m.title = lib_font(design.value("font", g.rec.value("font", "")), words_of(g.rec));
  if (!m.title) m.title = default_font();
  m.body = m.large_labels ? default_font() : lib_font("russo");
  if (!m.body) m.body = m.title;
  auto lines = lines_of(g.hud);
  m.items = g.menu_items();
  if (g.front < 0) {
    const auto aliases = design.value("action_labels", json::object());
    for (auto& item : m.items) item = aliases.value(item, item);
    if (!m.items.empty() && lines.size() > 2 && lines[2] == "> DELETE WORLD? <") m.items[0] = "DELETE WORLD?";
  }
  std::string name = g.front < 0 && entry != manifest.end() ? design.value("display_title", title) : lines.front();
  m.align = design.value("align", "left");
  m.w = floorf(w * (m.align == "centre" ? 0.72f : 0.56f));
  m.x = floorf(m.align == "centre" ? (w - m.w) / 2 : m.align == "right" ? w * 0.92f - m.w : w * 0.08f);
  for (m.title_size = std::clamp(h / 6, 10, 46); ; m.title_size--) {
    m.name = wrap(m.title, m.title_size, name, m.w);
    if (m.title_size == 6 || (m.name.size() <= 2 &&
        std::all_of(m.name.begin(), m.name.end(), [&](const auto& l) { return width(m.title, m.title_size, l) <= m.w; }))) break;
  }
  for (m.item_size = std::clamp(h / 16, 8, 20); m.item_size > 6; m.item_size--)
    if (std::all_of(m.items.begin(), m.items.end(), [&](const auto& l) { return width(m.body, m.item_size, l) <= m.w - 13; }) &&
        m.items.size() * (height(m.body, m.item_size) + 9) < h * 0.52f) break;
  m.step = height(m.body, m.item_size) + 9;
  float name_h = m.name.size() * (height(m.title, m.title_size) + 2);
  float gap = std::max(9.0f, h * 0.08f);
  m.y = floorf(std::max(5.0f, (h - name_h - gap - m.items.size() * m.step) * 0.43f));
  m.first = m.y + name_h + gap;
  return m;
}

static bool in_menu_row(glm::vec4 r, glm::vec2 p) {
  return p.x >= r.x && p.x < r.x + r.z && p.y >= r.y && p.y < r.y + r.w;
}

struct MenuPlate {
  std::vector<uint8_t> pixels;
  int w = 0, h = 0;
};

static const MenuPlate& menu_plate(const std::string& path, int components = 3) {
  static std::map<std::pair<std::string, int>, MenuPlate> plates;
  static std::mutex mutex;
  auto key = std::make_pair(path, components);
  {
    std::lock_guard lock(mutex);
    if (auto it = plates.find(key); it != plates.end()) return it->second;
  }
  MenuPlate plate;
  if (!path.empty()) {
    int channels;
    auto file = res_path(path);
    if (auto* p = stbi_load(file.c_str(), &plate.w, &plate.h, &channels, components)) {
      plate.pixels.assign(p, p + (size_t)plate.w * plate.h * components);
      stbi_image_free(p);
    }
  }
  // Plates are immutable after insertion. Image decoding never holds the cache lock.
  std::lock_guard lock(mutex);
  return plates.try_emplace(std::move(key), std::move(plate)).first->second;
}

static std::vector<glm::vec4> tactical_rows(const Game& g, int w, int h) {
  std::vector<glm::vec4> rows;
  const int count = (int)g.menu_items().size();
  for (int i = 0; i < std::min(count, g.tactical_tab_count()); i++)
    rows.push_back({w * 0.055f, h * (0.245f + i * 0.086f), w * 0.335f, h * 0.075f});
  for (int i = g.tactical_tab_count(); i < count; i++) {
    int j = i - g.tactical_tab_count();
    float y = g.tac->hub_tab == "SETTINGS" ? 0.58f : 0.79f;
    rows.push_back({w * (0.46f + (j % 2) * 0.24f), h * (y + (j / 2) * 0.092f), w * 0.225f, h * 0.077f});
  }
  return rows;
}

static void menu_sprite(Canvas& cv, const MenuPlate& plate, glm::vec4 rect, glm::vec3 tint = glm::vec3(1),
                        const glm::vec3* accent = nullptr, bool monochrome = false) {
  int x0 = (int)roundf(rect.x), y0 = (int)roundf(rect.y);
  int w = (int)roundf(rect.z), h = (int)roundf(rect.w);
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      const auto* pixel = &plate.pixels[((size_t)(y * plate.h / h) * plate.w + x * plate.w / w) * 4];
      auto rgb = glm::vec3(pixel[0], pixel[1], pixel[2]) / 255.0f;
      if (monochrome) rgb = glm::vec3(glm::mix(0.75f, 1.0f, std::max({rgb.r, rgb.g, rgb.b})));
      if (accent) {
        float chroma = std::clamp((rgb.r - std::max(rgb.g, rgb.b)) * 2, 0.0f, 1.0f);
        rgb = glm::mix(rgb, *accent * rgb.r, chroma);
      }
      rgb *= tint;
      cv.blend(x0 + x, y0 + y, {rgb, pixel[3] / 255.0f});
    }
}

#include "doomer_ui.inc"

bool hud_ember_court(const Game& g) {
  return g.tactical_hub() && (json_get(g.rec, "prompt", "") == "valorant" || (g.rec.contains("screen_art") && g.rec["screen_art"].contains("hud")));
}

static constexpr auto tactical_art = "res://assets/menus/ore-tactical/";
static constexpr auto generic_button = "res://assets/menus/valorant-ps1/button.png";

bool hud_ember_icon(uint8_t* px, int w, int h, const std::string& id, float x, float y, int size, bool dim) {
  if (id.empty() || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") != std::string::npos) return false;
  const auto file = id + ".png";
  for (const char* prefix : {"res://assets/ore-tactical/abilities/icons/", tactical_art, "res://assets/menus/ember-court/hud/"}) {
    const auto& plate = menu_plate(prefix + file, 4);
    if (plate.pixels.empty()) continue;
    Canvas cv{px, w, h};
    const bool monochrome = std::string_view(prefix).find("/ore-tactical/") != std::string_view::npos;
    menu_sprite(cv, plate, {x, y, size, size}, glm::vec3(dim ? 0.46f : 1.0f), nullptr, monochrome);
    return true;
  }
  return false;
}

static void scale_menu_background(Canvas& cv, const MenuPlate& background, float brightness, float opacity) {
  const float w = (float)cv.w, h = (float)cv.h;
  if (!background.pixels.empty()) {
    float scale = std::max(w / background.w, h / background.h);
    float left = (background.w - w / scale) * 0.45f, top = (background.h - h / scale) * 0.5f;
    for (int y = 0; y < cv.h; y++) {
      int sy = std::clamp((int)(top + y / scale), 0, background.h - 1);
      for (int x = 0; x < cv.w; x++) {
        int sx = std::clamp((int)(left + x / scale), 0, background.w - 1);
        const auto* src = &background.pixels[((size_t)sy * background.w + sx) * 3];
        if (opacity < 1.f) {
          cv.blend(x, y, {glm::vec3(src[0], src[1], src[2]) * (brightness / 255.f), opacity});
          continue;
        }
        auto* dst = cv.px + ((size_t)(cv.h - 1 - y) * cv.w + x) * 4;
        for (int c = 0; c < 3; c++) dst[c] = (uint8_t)(src[c] * brightness);
        dst[3] = 255;
      }
    }
  } else {
    cv.fill(0, 0, w, h, rgba("#19212f", opacity));
  }
}

static void menu_background(Canvas& cv, const std::string& path, float brightness, float opacity = 1.f) {
  const auto& plate = menu_plate(path);
  if (cv.w <= 0 || cv.h <= 0) return;
  if (opacity != 1.f || plate.pixels.empty()) {
    scale_menu_background(cv, plate, brightness, opacity);
    return;
  }

  // Opaque backgrounds depend only on the saved plate, viewport and brightness.
  struct ScaledPlate {
    const MenuPlate* source = nullptr;
    int w = 0, h = 0;
    float brightness = 0;
    uint64_t used = 0;
    std::vector<uint8_t> pixels;
  };
  static thread_local std::array<ScaledPlate, 4> cache;
  static thread_local uint64_t age = 0;
  auto entry = std::find_if(cache.begin(), cache.end(), [&](const ScaledPlate& item) {
    return item.source == &plate && item.w == cv.w && item.h == cv.h && item.brightness == brightness;
  });
  if (entry == cache.end()) {
    entry = std::min_element(cache.begin(), cache.end(), [](const ScaledPlate& a, const ScaledPlate& b) { return a.used < b.used; });
    entry->pixels.resize((size_t)cv.w * cv.h * 4);
    Canvas target{entry->pixels.data(), cv.w, cv.h};
    scale_menu_background(target, plate, brightness, opacity);
    entry->source = &plate;
    entry->w = cv.w;
    entry->h = cv.h;
    entry->brightness = brightness;
  }
  entry->used = ++age;
  std::memcpy(cv.px, entry->pixels.data(), entry->pixels.size());
}

void hud_tactical_background(uint8_t* pixels, int width, int height, float brightness) {
  Canvas cv{pixels, width, height};
  menu_background(cv, std::string(tactical_art) + "background.png", brightness);
}

struct MenuLayers {
  std::string background;
  const MenuPlate* logo = nullptr;
  const MenuPlate* button = nullptr;
  std::string title;
};

static MenuLayers title_layers(const json& design) {
  const std::string id = design.value("layers", "");
  if (id.empty() || id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") != std::string::npos) return {};
  const std::string folder = "res://assets/menus/" + id + "/";
  const auto& background = menu_plate(folder + "background.png");
  const bool live_title = design.value("live_title", false);
  const auto* logo = live_title ? nullptr : &menu_plate(folder + "title.png", 4);
  const auto& button = menu_plate(folder + "button.png", 4);
  if (background.pixels.empty() || (logo && logo->pixels.empty()) || button.pixels.empty()) return {};
  return {folder + "background.png", logo, &button, live_title ? design.value("display_title", "") : ""};
}

static MenuLayers title_layers(const Game& g) {
  const auto& manifest = menu_art();
  const auto entry = manifest.find(menu_art_title(g.rec));
  return entry == manifest.end() ? MenuLayers{} : title_layers(*entry);
}

void hud_preload_menu(const json& record) {
  if (record.contains("doomer_shooter")) {
    for (const char* filename : {"title-background.png", "logo.png", "start.png", "results-background.png",
                                 "results-time-backing.png", "retry.png", "heart.png", "ammo.png", "crosshair.png"})
      Doomer::UI::art(filename);
    return;
  }
  const auto& manifest = menu_art();
  if (auto entry = manifest.find(menu_art_title(record)); entry != manifest.end() && !title_layers(*entry).button) {
    if (const auto file = entry->value("file", ""); !file.empty()) menu_plate("res://assets/menus/" + file);
  }
  menu_plate(generic_button, 4);
  if (record.contains("tactical")) {
    menu_plate(std::string(tactical_art) + "background.png");
    for (const char* image : {"button.png", "button-active.png", "panel.png", "instrument.png"})
      menu_plate(std::string(tactical_art) + image, 4);
  }
}

static void draw_layered_button(Canvas& cv, const MenuPlate& plate, glm::vec4 row, glm::vec3 accent, bool focused) {
  menu_sprite(cv, plate, row, glm::vec3(focused ? 1.13f : 0.91f));
  if (focused && row.z > 10 && row.w > 8) {
    cv.fill(row.x + 5, row.y + 3, row.z - 10, 1, {accent, 1});
    cv.fill(row.x + 5, row.y + row.w * 0.5f - 2, 2, 5, {accent, 1});
  }
}

static std::vector<glm::vec4> layered_rows(const MenuLayout& menu, int w, int h) {
  std::vector<glm::vec4> rows;
  const float left = floorf(w * 0.07f), width = floorf(w * (menu.large_labels ? 0.57f : 0.43f));
  const float first = floorf(h * (menu.large_labels ? 0.40f : 0.51f));
  const float bottom = h * (menu.large_labels ? 0.03f : 0.06f);
  const float step = floorf(std::min(h * (menu.large_labels ? 0.11f : 0.10f),
                                  (h - first - bottom) / std::max<size_t>(1, menu.items.size())));
  const float gap = menu.large_labels ? 2 : 3;
  for (size_t i = 0; i < menu.items.size(); i++)
    rows.push_back({left, first + i * step, width, step - gap});
  return rows;
}

static void layered_title(const Game& g, Canvas& cv, glm::vec2 pointer, const MenuLayers& art) {
  auto layout = menu_layout(g, cv.w, cv.h);
  auto rows = layered_rows(layout, cv.w, cv.h);
  // The opaque title plate, logo and buttons are static between selection changes.
  // Repainting them pixel by pixel dominates the full-HD menu frame.
  int hover = -1;
  for (int i = 0; i < (int)rows.size(); ++i) if (in_menu_row(rows[i], pointer)) hover = i;
  const bool cacheable = !cv.text_layer && cv.h >= 540 && !Relay::look(g.rec).empty();
  auto key = std::make_tuple(cv.w, cv.h, g.front, g.menu_sel, hover, layout.name, layout.items,
                             layout.title, layout.body, art.background, art.button, art.logo, art.title);
  static thread_local decltype(key) saved_key;
  static thread_local std::vector<uint8_t> saved;
  if (cacheable && !saved.empty() && saved_key == key) {
    std::memcpy(cv.px, saved.data(), saved.size());
    return;
  }
  menu_background(cv, art.background, g.front < 0 ? 1.0f : 0.58f);
  glm::vec3 accent;
  hud_menu_accent(g, accent);
  float x = floorf(cv.w * 0.07f);
  if (g.front < 0 && !art.title.empty()) {
    Font* font = layout.body;
    const float top = floorf(cv.h * .10f);
    const float bottom = rows.empty() ? cv.h * .36f : rows.front().y - cv.h * .04f;
    int size = std::clamp(cv.h / 7, 7, 63);
    auto ink = text_ink(font, size, art.title, 2);
    while (size > 6 && (ink.z - ink.x > cv.w * .49f - 4 || ink.w - ink.y > bottom - top - 4))
      ink = text_ink(font, --size, art.title, 2);
    text(cv, font, size, x - ink.x + 2, floorf((top + bottom - ink.w - ink.y) / 2), rgba("#fff2df"), art.title, 2, true);
  } else if (g.front < 0 && art.logo) {
    float scale = std::min(cv.w * 0.49f / art.logo->w, cv.h * (layout.large_labels ? 0.24f : 0.29f) / art.logo->h);
    float height = art.logo->h * scale;
    const float centre = cv.h * (layout.large_labels ? 0.245f : 0.30f);
    menu_sprite(cv, *art.logo, {x, centre - height / 2, art.logo->w * scale, height});
  } else {
    for (size_t i = 0; i < layout.name.size(); i++)
      text(cv, layout.title, layout.title_size, x, cv.h * 0.14f + i * (height(layout.title, layout.title_size) + 2),
           rgba("#fff2df"), layout.name[i], 2);
  }
  int title_label_size = std::max(7, cv.h / 19);
  if (layout.large_labels && !rows.empty()) {
    title_label_size = std::clamp(cv.h / 13, 7, 28);
    while (title_label_size > 6 && std::any_of(layout.items.begin(), layout.items.end(), [&](const auto& caption) {
      const auto ink = text_ink(layout.body, title_label_size, caption, 0);
      return ink.z - ink.x > rows.front().z - 16 || ink.w - ink.y > rows.front().w - 4;
    })) --title_label_size;
  }
  for (size_t i = 0; i < rows.size(); i++) {
    const auto row = rows[i];
    draw_layered_button(cv, *art.button, row, accent, (int)i == g.menu_sel || in_menu_row(row, pointer));
    const auto& caption = layout.items[i];
    int size = title_label_size;
    if (!layout.large_labels)
      while (size > 6 && (width(layout.body, size, caption) > row.z - 20 || height(layout.body, size) > row.w - 3)) size--;
    const auto ink = text_ink(layout.body, size, caption, layout.large_labels ? 0 : 2);
    float tx = row.x + floorf((row.z - ink.x - ink.z) / 2);
    float ty = row.y + floorf((row.w - ink.y - ink.w) / 2);
    text(cv, layout.body, size, tx, ty, rgba("#fff2df"), caption, layout.large_labels ? 0 : 2, layout.large_labels,
         layout.large_labels ? 0 : row.z - 12);
  }
  if (cacheable) {
    saved.assign(cv.px, cv.px + size_t(cv.w) * cv.h * 4);
    saved_key = std::move(key);
  }
}

static bool readable_route(const Game& g) {
  return g.front >= 0 && g.rec.value("readable_route_menu", false);
}

static std::vector<glm::vec4> route_rows(const Game& g, int w, int h) {
  const int count = (int)g.menu_items().size();
  if (!count) return {};
  const float width = floorf(std::min(w * .84f, h * 2.20f));
  const float gap = std::max(3.f, floorf(h * .043f));
  const float step = floorf(std::min(h * .19f, (h * .63f + gap) / count));
  const float left = floorf((w - width) / 2.f);
  const float top = floorf((h - (step * count - gap)) / 2.f + h * .13f);
  std::vector<glm::vec4> rows;
  for (int i = 0; i < count; ++i)
    rows.push_back({left, top + step * i, width, step - gap});
  return rows;
}

static void route_title(const Game& g, Canvas& cv, glm::vec2 pointer) {
  const auto layout = menu_layout(g, cv.w, cv.h);
  const auto rows = route_rows(g, cv.w, cv.h);
  if (rows.empty()) return;
  const auto art = title_layers(g);
  if (art.button) menu_background(cv, art.background, .34f);
  else cv.fill(0, 0, (float)cv.w, (float)cv.h, rgba("#132331"));
  glm::vec3 accent = hex_colour("#90dfdb");
  hud_menu_accent(g, accent);
  const auto heading = lines_of(g.hud).front();
  const float margin = std::max(4.f, floorf(cv.h * .055f));
  const auto first = rows.front();
  int heading_size = fit_size(layout.body, heading, first.z, std::clamp(cv.h / 9, 10, 30), 1);
  label(cv, layout.body, heading_size, first.x, first.y * .26f, first.z, first.y * .55f,
        rgba("#f7f1e1"), {heading}, 0);
  for (size_t i = 0; i < rows.size(); ++i) {
    const auto row = rows[i];
    const bool focused = (int)i == g.menu_sel || in_menu_row(row, pointer);
    cv.fill(row.x, row.y, row.z, row.w, rgba(focused ? "#2a4149" : "#17272d", .98f));
    cv.fill(row.x, row.y, row.z, 1, focused ? glm::vec4(accent, 1) : rgba("#546670"));
    if (focused) cv.fill(row.x, row.y, 3, row.w, {accent, 1});
    const auto& caption = layout.items[i];
    int size = fit_size(layout.body, caption, row.z - margin * 2, std::clamp(cv.h / 12, 10, 23), 1);
    label(cv, layout.body, size, row.x + margin, row.y, row.z - margin * 2, row.w, rgba("#fff5e4"), {caption}, 0);
  }
}

static void draw_menu_button(Canvas& cv, glm::vec4 r, bool focused, bool active, const glm::vec3* accent) {
  const auto& button = menu_plate(generic_button, 4);
  if (!button.pixels.empty())
    menu_sprite(cv, button, r, focused ? glm::vec3(1.25f, 1.15f, 1.07f) : glm::vec3(0.82f), accent);
  else
    cv.fill(r.x, r.y, r.z, r.w, rgba("#273142"));
  if ((focused || active) && r.z > 6 && r.w > 6) {
    glm::vec3 ink = accent ? *accent : hex_colour("#ff786c");
    cv.fill(r.x + 3, r.y + 3, r.z - 6, r.w - 6, {ink, focused ? 0.35f : 0.19f});
    cv.fill(r.x + 3, r.y + 3, std::max(1.0f, cv.w * 0.006f), r.w - 6, {ink, 1});
  }
}

void hud_tactical_button(uint8_t* pixels, int width, int height, glm::vec4 rect, bool focused, bool active) {
  Canvas cv{pixels, width, height};
  const auto& art = menu_plate(std::string(tactical_art) + (focused || active ? "button-active.png" : "button.png"), 4);
  if (art.pixels.empty()) draw_menu_button(cv, rect, focused, active, nullptr);
  else menu_sprite(cv, art, rect);
  if (focused) cv.fill(rect.x + 3, rect.y + 3, 2, std::max(1.f, rect.w - 6), rgba("#ffd180"));
}

void hud_menu_button(const Game& g, uint8_t* pixels, int width, int height, glm::vec4 rect, glm::vec3 accent, bool focused, bool active) {
  Canvas cv{pixels, width, height};
  if (auto layers = title_layers(g); layers.button)
    draw_layered_button(cv, *layers.button, rect, accent, focused || active);
  else
    draw_menu_button(cv, rect, focused, active, &accent);
}

static void tactical_title(const Game& g, Canvas& cv, glm::vec2 pointer) {
  if (g.tac && g.tac->results_up && g.tac->screens(g, cv.px, cv.w, cv.h)) return; // the last match's results: PLAY AGAIN or MENU
  if (UiCanvas ui{g, cv.px, cv.w, cv.h, pointer}; Ui::art(ui, "menu", g.menu_sel == 0 || in_menu_row(Ui::art_rect(g, "menu", "@0", cv.w, cv.h), pointer) ? 0 : -1)) return; // screen_art: PLAY only
  const float w = (float)cv.w, h = (float)cv.h;
  const glm::vec4 gold = rgba("#ffd180"), cream = rgba("#fff0d8"), muted = rgba("#cec4d7");
  hud_tactical_background(cv.px, cv.w, cv.h, 1.0f);
  Font* font = lib_font("russo");
  if (!font) font = default_font();
  int body = std::max(7, (int)(h * 0.048f));
  int heading = std::max(10, (int)(h * 0.064f));
  auto title = g.tac->spec.value("menu_title", menu_art_title(g.rec));
  if (title.empty()) title = Game::game_name(g.rec);
  const int logo_size = fit_size(font, title, w * 0.85f, std::clamp(cv.h / 7, 14, 48), 1);
  const float divider = h * 0.205f;
  cv.fill(w * 0.055f, h * 0.059f, std::max(2.f, w * 0.011f), h * 0.113f, gold);
  cv.fill(w * 0.055f, divider, w * 0.89f, 1, rgba("#777088"));
  text(cv, font, logo_size, w * 0.085f, h * 0.055f, cream, title);

  const glm::vec4 panel{w * 0.435f, h * 0.245f, w * 0.51f, h * 0.683f};
  const auto& card = menu_plate(std::string(tactical_art) + "panel.png", 4);
  if (card.pixels.empty()) cv.fill(panel.x, panel.y, panel.z, panel.w, rgba("#201e31"));
  else menu_sprite(cv, card, panel);
  const float inset = w * 0.026f;
  const float tx = panel.x + inset;
  const float content_w = panel.z - inset * 2;
  float ty = panel.y + h * 0.034f;
  const auto info = g.tactical_menu_info();
  for (size_t i = 0; i < info.size(); i++) {
    int size = i == 0 ? heading : body;
    for (const auto& line : wrap(font, size, info[i], content_w)) {
      text(cv, font, size, tx, ty, i == 0 ? gold : muted, line, 0, false, content_w);
      ty += height(font, size) + std::max(1.0f, h * 0.009f);
    }
  }

  auto rows = tactical_rows(g, cv.w, cv.h);
  auto items = g.menu_items();
  for (size_t i = 0; i < rows.size(); i++) {
    auto r = rows[i];
    bool focused = (int)i == g.menu_sel || in_menu_row(r, pointer);
    bool active = (items[i] == "HOME" ? "PLAY" : items[i]) == g.tac->hub_tab;
    hud_tactical_button(cv.px, cv.w, cv.h, r, focused, active);
    const int size = fit_size(font, items[i], r.z - 11, body, 1);
    float x = r.x + (r.z - width(font, size, items[i])) / 2;
    float y = r.y + (r.w - height(font, size)) / 2;
    text(cv, font, size, x, y, focused || active ? gold : cream, items[i]);
  }
}

static void title_menu(const Game& g, Canvas& cv, glm::vec2 pointer) {
  if (UiCanvas ui{g, cv.px, cv.w, cv.h, pointer}; Ui::approved_title(ui)) return;
  if (g.tactical_hub()) return tactical_title(g, cv, pointer);
  if (readable_route(g)) return route_title(g, cv, pointer);
  if (auto art = title_layers(g); art.button) return layered_title(g, cv, pointer, art);
  if (UiCanvas ui{g, cv.px, cv.w, cv.h, pointer}; Ui::art(ui, "menu", g.menu_sel)) return; // the record's ui "art" title picture: its buttons are the items
  const auto& manifest = menu_art();
  auto entry = manifest.find(menu_art_title(g.rec));
  const std::string file = entry == manifest.end() ? "" : entry->value("file", "");
  const auto& plate = menu_plate(file.empty() ? "" : "res://assets/menus/" + file);
  MenuLayout m = menu_layout(g, cv.w, cv.h);
  auto accent_rgb = hex_colour(entry == manifest.end() ? "#f7c46b" : entry->value("accent", "#f7c46b"));
  float pan = entry == manifest.end() ? 0.5f : entry->value("pan", 0.5f);
  float grade = entry == manifest.end() ? 0.0f : entry->value("grade", 0.0f);
  float scale = plate.pixels.empty() ? 1.0f : std::max((float)cv.w / plate.w, (float)cv.h / plate.h);
  float inset = (plate.w * scale - cv.w) * pan, top = (plate.h * scale - cv.h) * 0.5f;
  for (int x = 0; x < cv.w; x++) {
    int screen_x = m.align == "right" ? cv.w - 1 - x : x;
    int sx = std::clamp((int)((screen_x + inset) / scale), 0, std::max(0, plate.w - 1));
    float shade = m.align == "centre" ? 0.84f - 0.58f * std::abs(2.0f * x / cv.w - 1) :
                  0.12f + 0.79f * (1.0f - std::clamp((float)screen_x / (cv.w * 0.76f), 0.0f, 1.0f));
    for (int y = 0; y < cv.h; y++) {
      if (!plate.pixels.empty()) {
        int sy = std::min(plate.h - 1, (int)((y + top) / scale));
        const auto* p = &plate.pixels[((size_t)sy * plate.w + sx) * 3];
        auto* dst = cv.px + ((size_t)(cv.h - 1 - y) * cv.w + x) * 4;
        for (int channel = 0; channel < 3; channel++)
          dst[channel] = (uint8_t)(p[channel] * (1.0f - grade * (1.0f - accent_rgb[channel])));
        dst[3] = 255;
      }
      cv.blend(x, y, {0.02f, 0.03f, 0.055f, shade});
    }
  }
  const glm::vec4 accent(accent_rgb, 1);
  auto align_text = [&](Font* face, int size, const std::string& label) {
    float available = m.w - width(face, size, label);
    return m.x + (m.align == "centre" ? available / 2 : m.align == "right" ? available : 0);
  };
  float rule = m.w * 0.24f;
  cv.fill(m.x + (m.align == "centre" ? (m.w - rule) / 2 : m.align == "right" ? m.w - rule : 0),
          m.y - 4, rule, 2, accent);
  for (size_t i = 0; i < m.name.size(); i++) {
    const auto& line = m.name[i];
    float x = align_text(m.title, m.title_size, line);
    float y = m.y + i * (height(m.title, m.title_size) + 2);
    text(cv, m.title, m.title_size, x + 2, y + 2, {accent_rgb * 0.70f, 1}, line, 2);
    text(cv, m.title, m.title_size, x, y, rgba("#fff2df"), line, 0);
  }
  for (int i = 0; i < (int)m.items.size(); i++) {
    auto r = m.row(i);
    bool focused = i == g.menu_sel;
    bool hover = in_menu_row(r, pointer);
    draw_menu_button(cv, r, focused || hover, false, &accent_rgb);
    float label_x = r.x + floorf((r.z - width(m.body, m.item_size, m.items[i])) / 2);
    float label_y = r.y + floorf((r.w - height(m.body, m.item_size)) / 2);
    text(cv, m.body, m.item_size, label_x, label_y, rgba("#fff2df"), m.items[i], 0, true, r.z - 8);
  }
  auto lines = lines_of(g.hud);
  if (!lines.empty() && lines.back().starts_with("RANK "))
    text(cv, m.body, m.item_size, m.x, m.first + m.items.size() * m.step + 4, accent, lines.back(), 1);
}

std::vector<glm::vec4> hud_menu_rows(const Game& g, int w, int h) {
  if (const auto* doomer = g.doomer_hud()) {
    const auto row = Doomer::UI::action_rect(g, w, h);
    return doomer->screen == Doomer::Screen::Title && row.z > 0 ? std::vector<glm::vec4>{row}
                                                               : std::vector<glm::vec4>{};
  }
  if (!menu_shown(g)) return {};
  if (glm::vec4 play = Ui::approved_play_rect(g, w, h); play.z > 0) return {play};
  if (g.tactical_hub() && g.tac->results_up) return {Ui::art_rect(g, "game_over", "@0", w, h), Ui::art_rect(g, "game_over", "@1", w, h)}; // PLAY AGAIN, MENU
  if (g.tactical_hub() && Ui::art_rect(g, "menu", "@0", w, h).z > 0) return {Ui::art_rect(g, "menu", "@0", w, h)}; // screen_art: the picture's PLAY
  if (g.tactical_hub()) return tactical_rows(g, w, h);
  if (readable_route(g)) return route_rows(g, w, h);
  std::vector<glm::vec4> rows;
  if (Ui::art_rect(g, "menu", "", w, h).z > 0) { // ui "art": the picture's buttons
    for (int i = 0; i < (int)g.menu_items().size(); i++) rows.push_back(Ui::art_rect(g, "menu", "@" + std::to_string(i), w, h));
    return rows;
  }
  MenuLayout m = menu_layout(g, w, h);
  if (title_layers(g).button) return layered_rows(m, w, h);
  for (int i = 0; i < (int)m.items.size(); i++) rows.push_back(m.row(i));
  return rows;
}

static void pause_menu(Game& g, Canvas* cv, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act);
static bool sandbox_pause(Game& g, Canvas* cv, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act);
static bool sandbox_ui(Game& g, Canvas* cv, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act, int press = 1, bool shift = false);
static void arena_ui(const Game& g, Canvas& cv, int w, int h);
static void orbit_ui(const Game& g, Canvas& cv, int w, int h);
static void stance_ui(const Game& g, Canvas& cv, int w, int h);
static void cursor_ui(const Game& g, Canvas& cv);
static void fx_ui(Canvas& cv, Font* f, float lh, int w, int h, const Effects& fx, const FxBook& book, float top = 3);
static void trig_ui(const Game& g, Canvas& cv, int w, int h) { // triggers.h: a cutscene's black bars, a timed prompt's time left, the fade
  const TrigState& s = *g.trig;
  if (Trig::locked(g)) cv.fill(0, 0, (float)w, h * 0.1f, glm::vec4(0, 0, 0, 1)), cv.fill(0, h * 0.9f, (float)w, h * 0.1f + 1, glm::vec4(0, 0, 0, 1));
  if (s.qte.is_object()) {
    float left = std::clamp(1 - s.qte["t"].get<float>() / s.qte["window"].get<float>(), 0.0f, 1.0f);
    cv.fill(w * 0.3f, h * 0.64f, w * 0.4f, 4, glm::vec4(0, 0, 0, 0.6f)), cv.fill(w * 0.3f, h * 0.64f, w * 0.4f * left, 4, glm::vec4(1, 0.85f, 0.2f, 1));
  }
  if (s.fade > 0) cv.fill(0, 0, (float)w, (float)h, glm::vec4(0, 0, 0, s.fade));
}

// swimming_deep_water: ten bubbles, shown only while breath is short of full; the last ones blink when drowning
static void breath_ui(const Game& g, Canvas& cv, float x, float y) {
  if (!g.swim || g.swim->breath >= g.swim->breath_max) return;
  float part = g.swim->breath / std::max(0.1f, g.swim->breath_max) * 10;
  bool blink = part <= 0 && fmodf(g.swim->drown_t, 0.5f) < 0.25f;
  for (int i = 0; i < 10; i++) {
    float bx = x + (9 - i) * 9, fill = std::clamp(part - i, 0.0f, 1.0f); // fills from the right, as the hunger under it
    cv.fill(bx, y + 1, 7, 7, {0.05f, 0.1f, 0.2f, 0.8f});
    if (fill > 0) cv.fill(bx + 1, y + 2 + 5 * (1 - fill), 5, 5 * fill, glm::vec4(hex_colour("#8ad0ff"), 1));
    else if (blink) cv.fill(bx + 1, y + 2, 5, 5, {0.8f, 0.1f, 0.1f, 1});
  }
}

static float panel_top(const Game& g, int h, int& n) { // the panel's first row (rows 9 px apart, at the bottom)
  n = std::clamp((int)g.overflow.size() - g.panel_page * 5, 0, 5);
  return h - 9.0f * n - 4;
}

static void tactical_lobby(const Game& g, Canvas& cv, glm::vec2 pointer) {
  const bool searching = g.tac->phase == "queue";
  const char* panel_title = searching ? "SEARCHING FOR A MATCH" : g.tac->spec.value("stage_select", false) || !tac_feature(g.tac->spec, "agent_select") ? "SELECT A STAGE" : "AGENT SELECT";
  const bool panel_ready = g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == panel_title;
  if (searching || !panel_ready) {
    if (g.tactical_hub()) hud_tactical_background(cv.px, cv.w, cv.h, 0.46f);
    else cv.fill(0, 0, (float)cv.w, (float)cv.h, rgba("#19212f"));
    auto title = g.tac->spec.value("menu_title", menu_art_title(g.rec));
    if (auto entry = menu_art().find(menu_art_title(g.rec)); entry != menu_art().end())
      title = entry->value("display_title", title);
    if (title.empty()) title = Game::game_name(g.rec);
    Font* font = lib_font("russo");
    if (!font) font = default_font();
    label(cv, font, 14, 8, cv.h * 0.12f, cv.w - 16.0f, 24, rgba("#fff2df"), {title}, 0);
    if (!panel_ready)
      label(cv, font, 10, 8, cv.h * 0.40f, cv.w - 16.0f, 32, rgba("#fff2df"), {panel_title}, 0);
  }
  if (panel_ready) Ui::draw(g, cv.px, cv.w, cv.h, pointer);
  if (g.pause_on) pause_menu(const_cast<Game&>(g), &cv, pointer, cv.w, cv.h, nullptr);
}

static void achievement_toast(const Game& g, Canvas& cv) {
  if (!g.ach || g.ach->toasts.empty() || g.pause_on || g.load_visible ||
      (g.state != "play" && g.state != "win") || !g.rec.value("achievement_toast", false)) return;
  Font* font = lib_font("russo");
  if (!font) font = default_font();
  const float scale = std::clamp(cv.h / 230.f, .78f, 2.f);
  const float margin = std::round(9.f * scale);
  const float icon_size = std::round(25.f * scale);
  const int title_size = std::max(10, (int)std::round(12.f * scale));
  const int eyebrow_size = std::max(8, (int)std::round(8.f * scale));
  const std::string caption = "Achievement unlocked";
  const auto& name = g.ach->toasts.front();
  const float width_left = cv.w - 5 * margin - icon_size;
  const auto name_lines = wrap(font, title_size, name, std::max(1.f, width_left));
  const float text_h = height(font, eyebrow_size) + 2 + height(font, title_size) * name_lines.size();
  float text_w = width(font, eyebrow_size, caption);
  for (const auto& line : name_lines) text_w = std::max(text_w, width(font, title_size, line));
  const float panel_w = std::min(cv.w - margin * 2, text_w + icon_size + margin * 3);
  const float panel_h = std::max(icon_size, text_h) + 2 * margin;
  const float x = cv.w - panel_w - margin;
  const float y = cv.h - panel_h - margin - (hud_ember_court(g) ? 34.0f : 0.0f);
  const float alpha = std::clamp(g.ach->toast_left * 3.f, 0.f, 1.f);
  cv.fill(x + 2, y + 2, panel_w, panel_h, rgba("#07111c", alpha * .48f));
  cv.fill(x, y, panel_w, panel_h, rgba("#152b38", alpha * .97f));
  cv.fill(x, y, panel_w, 1, rgba("#77d5dc", alpha));
  const float ix = x + margin, iy = y + (panel_h - icon_size) / 2;
  cv.fill(ix, iy, icon_size, icon_size, rgba("#233f49", alpha));
  cv.fill(ix, iy + icon_size - 1, icon_size, 1, rgba("#77d5dc", alpha * .72f));
  const auto gold = rgba("#f6c36c", alpha), shine = rgba("#ffedb4", alpha);
  auto trophy = [&](float dx, float dy, float w, float h, glm::vec4 c) {
    cv.fill(ix + icon_size * dx, iy + icon_size * dy, icon_size * w, icon_size * h, c);
  };
  trophy(.22f, .28f, .56f, .09f, gold);
  trophy(.22f, .37f, .08f, .13f, gold);
  trophy(.70f, .37f, .08f, .13f, gold);
  trophy(.29f, .47f, .42f, .08f, gold);
  trophy(.35f, .22f, .30f, .32f, shine);
  trophy(.45f, .53f, .10f, .16f, gold);
  trophy(.32f, .69f, .36f, .09f, gold);
  const float tx = ix + icon_size + margin;
  float ty = y + (panel_h - text_h) / 2;
  text(cv, font, eyebrow_size, tx, ty, rgba("#9cdae1", alpha), caption, 0, true, panel_w - (tx - x) - margin);
  ty += height(font, eyebrow_size) + 2;
  for (const auto& line : name_lines) {
    text(cv, font, title_size, tx, ty, rgba("#fff1d4", alpha), line, 0, true, panel_w - (tx - x) - margin);
    ty += height(font, title_size);
  }
}

static void campaign_loading(const Game& g, Canvas& cv) {
  const float a = std::clamp(g.load_alpha, 0.f, 1.f);
  if (cv.text_layer) cv.text_layer->fade((2.f - a) * a);
  const bool solo = g.transfer_screen == "solo-modern" || g.transfer_screen == "solo-historical";
  const bool course = g.transfer_screen == "coop-course";
  std::string plate = g.transfer_screen;
  if (course) {
    int frame = std::min(3, int(4 * g.load_t / Game::LOAD_MIN));
    plate += "-0" + std::to_string(1 + frame);
  } else if (plate == "entry") plate = "menu-launch";
  cv.fill(0, 0, float(cv.w), float(cv.h), {0, 0, 0, a});
  const float light = solo ? .22f + .78f * std::min(1.f, g.load_t / .55f) : 1.f;
  menu_background(cv, "res://assets/menus/portal2-transitions/" + plate + ".png", light, a);
  if (solo) {
    Font* font = lib_font("russo");
    const float scale = std::max(cv.w / 960.f, cv.h / 540.f);
    const float x = std::clamp(443 * scale - (960 * scale - cv.w) * .45f, 6.f, cv.w * .50f);
    const float room = cv.w - x - 8;
    const int size = fit_size(font, "APERTURE", room, std::clamp(int(cv.h * .082f), 13, 30), 1);
    const auto ink = glm::vec4(.86f * light, .92f * light, light, a);
    text(cv, font, size, x, cv.h * .5f - height(font, size), ink, "APERTURE", 0, true);
    const std::string sub = g.transfer_screen == "solo-historical" ? "SCIENCE INNOVATORS" : "LABORATORIES";
    const int subsize = fit_size(font, sub, room, std::clamp(int(cv.h * .056f), 11, 20), 1);
    text(cv, font, subsize, x, cv.h * .5f, ink, sub, 0, true);
  }
  if (solo || g.transfer_screen == "entry") {
    const float radius = std::max(5.f, cv.h * .039f);
    const float cx = cv.w - radius - 5, cy = radius + 4;
    const int tick = int(g.load_t * 9) % 12;
    for (int i = 0; i < 12; ++i) {
      const float angle = i * .523599f;
      const float glow = 1.f - ((tick + 12 - i) % 12) / 14.f;
      cv.fill(roundf(cx + cosf(angle) * radius), roundf(cy + sinf(angle) * radius), 2, 2,
              {glow * .73f, glow * .85f, glow, a});
    }
    const int step = std::max(3, cv.w / 80), size = std::max(2, step - 1);
    const int active = int(std::min(1.f, g.load_t / Game::LOAD_MIN) * 16);
    for (int i = 0; i < 16; ++i)
      cv.fill(float(cv.w - (17 - i) * step), float(cv.h - 2 * step), float(size), float(size),
              i < active ? glm::vec4(.22f, .78f, .97f, a) : glm::vec4(.28f, .31f, .36f, a));
  }
}

// Build one-line cues against the actual font advances. Balance a four-word clause
// as two pairs and keep punctuation with the word the actor speaks.
struct SubtitleCue { std::string text; float end; };

static std::vector<SubtitleCue> subtitle_cues(Font* font, int size, float max_width, const std::string& line) {
  std::vector<SubtitleCue> cues;
  std::vector<std::string> clause;
  float end = 0;
  auto flush = [&] {
    for (size_t i = 0; i < clause.size();) {
      const size_t left = clause.size() - i;
      const size_t count = left == 4 ? 2 : std::min<size_t>(3, left);
      std::string phrase = clause[i++];
      for (size_t j = 1; j < count && width(font, size, phrase + " " + clause[i]) <= max_width; ++j)
        phrase += " " + clause[i++];
      // Approximate syllable length between recorded line boundaries.
      end += 2.f + .55f * phrase.size() + 1.5f * std::count(phrase.begin(), phrase.end(), ' ');
      if (std::string_view(".,!?;").find(phrase.back()) != std::string_view::npos) end += 2.f;
      cues.push_back({std::move(phrase), end});
    }
    clause.clear();
  };
  std::istringstream words(line);
  for (std::string word; words >> word;) {
    // Keep unusually long words readable without clipping at the viewport limit.
    if (width(font, size, word) > max_width) {
      flush();
      std::string part;
      for (size_t k = 0; k < word.size();) {
        size_t next = k + 1;
        while (next < word.size() && (static_cast<unsigned char>(word[next]) & 0xc0) == 0x80) ++next;
        auto ch = word.substr(k, next-k);
        if (!part.empty() && width(font, size, part + ch) > max_width) {
          clause.push_back(part);
          flush();
          part.clear();
        }
        part += ch;
        k = next;
      }
      clause.push_back(part);
    } else clause.push_back(word);
    if (std::string_view(".!?,;").find(word.back()) != std::string_view::npos) flush();
  }
  flush();
  return cues;
}

static void draw_subtitle(Canvas& cv, const Game& g) {
  Font* font = default_font();
  if (!font) return;
  const int size = std::clamp(cv.h / 34, 11, 36);
  const int max_w = cv.w / 2, max_h = cv.h / 2;
  const int panel_h = height(font, size) + 4;
  if (max_w <= 10 || panel_h > max_h) return;
  static std::string last_line;
  static int last_width = 0, last_size = 0;
  static std::vector<SubtitleCue> cues;
  const auto line = g.ex && g.rec.contains("language") ? Extras::tr(g.rec, g.ex->lang, g.hud) : g.hud;
  if (last_line != line || last_width != max_w || last_size != size) {
    last_line = line;
    last_width = max_w;
    last_size = size;
    cues = subtitle_cues(font, size, max_w - 10.f, line);
  }
  if (cues.empty()) return;
  const float progress = std::clamp(1.f - g.hud_t / g.trig->caption_duration, 0.f, 1.f);
  auto cue = std::find_if(cues.begin(), cues.end(), [&](const auto& c) { return c.end > progress * cues.back().end; });
  const auto& phrase = (cue == cues.end() ? cues.back() : *cue).text;
  const float tw = width(font, size, phrase);
  if (tw > max_w - 10) return;
  const float pw = ceilf(tw) + 10, x = floorf((cv.w - pw) / 2), y = floorf(cv.h * .89f) - panel_h;
  cv.fill(x, y, pw, panel_h, {.035f,.048f,.056f,.88f});
  text(cv, font, size, x + 5, y + 2, {.98f,.96f,.90f,1}, phrase, 0, true);
}

bool hud_speedrun_glyphs_match(const std::vector<uint8_t>& unbound, const std::vector<uint8_t>& actual,
                               const std::string& expected_time) {
  constexpr int w = 640, h = 480, size = 16;
  auto region_equal = [](const auto& a, const auto& b) {
    for (int y = 0; y < 32; ++y) {
      const int offset = 4 * ((h - 1 - y) * w + w / 2 - 64);
      if (!std::equal(a.begin() + offset, a.begin() + offset + 128 * 4, b.begin() + offset)) return false;
    }
    return true;
  };
  if (expected_time.empty()) return region_equal(unbound, actual);
  Font* font = default_font();
  if (!font) return false;
  auto expected = unbound;
  Canvas cv{expected.data(), w, h};
  raster_text(cv, font, size, floorf((w - width(font, size, expected_time)) / 2), 5,
              glm::vec4(1), expected_time, 2, true, 0);
  return !region_equal(unbound, expected) && region_equal(expected, actual);
}

void hud_draw(const Game& g, uint8_t* px, int w, int h, glm::vec2 pointer, HudTextLayer* text_layer, glm::ivec2 origin) {
  if (Doomer::UI::draw(g, px, w, h, pointer, text_layer, origin)) return;
  if (g.moba) return PM::hud(g,px,w,h);
  if (PlatformFight::draw(g, px, w, h, pointer)) return;
  if (Floodworks::draw(g, px, w, h, pointer)) return;
  Canvas cv{px, w, h, text_layer, origin};
  if (g.rec.is_null()) return;
  const bool campaign_load = g.load_visible && !g.transfer_screen.empty() && g.transfer_screen != "passage";
  if (campaign_load && g.state == "loading") {
    campaign_loading(g, cv);
    return;
  }
  Font* f = lib_font(g.rec.value("font", ""), words_of(g.rec));
  if (g.state == "title" && g.ui && !g.ui->panels.empty() && g.rec.contains("chamber_select")) return Ui::draw(g, px, w, h, pointer);
  if (menu_shown(g)) {
    title_menu(g, cv, pointer);
    if (campaign_load) campaign_loading(g, cv);
    else if (g.load_visible) {
      const float a = std::clamp(g.load_alpha, 0.f, 1.f);
      cv.fill(0, 0, (float)w, (float)h, {0.02f, 0.03f, 0.055f, a});
      if (text_layer) text_layer->fade(a);
    }
    return;
  }
  if (g.state == "play" && g.tac && (g.tac->phase == "queue" || g.tac->phase == "select")) {
    tactical_lobby(g, cv, pointer);
    return;
  }
  if (Ui::showing_stage_results(g)) {
    Ui::draw(g, px, w, h, pointer);
    achievement_toast(g, cv);
    return;
  }
  Font* campaign_font = !Relay::look(g.rec).empty() ? default_font() : nullptr;
  if (g.relay && g.state == "play" && !g.pause_on && !Trig::locked(g)) {
    const auto& relay = *g.relay;
    const float cx = w * .5f, cy = h * .5f;
    const glm::vec4 light{.91f, .97f, .94f, 1};
    const glm::vec4 inactive{.48f, .54f, .54f, 1};
    cv.fill(cx, cy - 2, 1, 5, light);
    cv.fill(cx - 5, cy, 3, 1, relay.gates[0].surface >= 0 ? glm::vec4(relay.channel_colour(0), 1) : inactive);
    cv.fill(cx + 3, cy, 3, 1, relay.gates[1].surface >= 0 ? glm::vec4(relay.channel_colour(1), 1) : inactive);
    const glm::vec4 status_ink{.72f, .84f, .83f, 1};
    if (const float edge = relay.edge_alpha(); edge > 0) {
      const float band = std::max(4.f, h * .05f);
      for (const auto& r : {glm::vec4(0, 0, w, band), glm::vec4(0, h - band, w, band), glm::vec4(0, band, band, h - 2 * band), glm::vec4(w - band, band, band, h - 2 * band)})
        cv.fill(r.x, r.y, r.z, r.w, {.85f, .05f, .04f, edge});
    }
    const bool bedroom = g.rec.value("campaign_stage", "") == "sp_a1_intro1";
    if (campaign_font && !bedroom) {
      const int heading_size = std::clamp(h / 34, 12, 32), status_size = std::clamp(h / 40, 11, 28);
      float y = 7;
      for (const auto& line : wrap(campaign_font, heading_size, relay.shows("name") ? relay.chamber : "", w - 16.f)) {
        text(cv, campaign_font, heading_size, 8, y, light, line, 2, true);
        y += height(campaign_font, heading_size);
      }
      y += 1;
      for (const auto& line : wrap(campaign_font, status_size, relay.shows("status") ? relay.status() : "", w - 16.f)) {
        text(cv, campaign_font, status_size, 8, y, status_ink, line, 2, true);
        y += height(campaign_font, status_size);
      }
    } else if (!bedroom) {
      if (relay.shows("name")) text(cv, f, 12, 8, 7, light, relay.chamber, 2);
      if (relay.shows("status")) text(cv, f, 9, 8, 23, status_ink, relay.status(), 2);
    }
    if (!g.rec.value("quiet_controls", false) && relay.shows("hint")) text(cv, f, 9, 8, h - 28.f, light, relay.hint, 2);
  }
  if (g.hud_visible && !g.hud.empty() && !(campaign_font && g.pause_on)) {
    if (g.state == "play" && g.trig && g.trig->caption_duration > 0 && g.hud == g.trig->caption_line) {
      draw_subtitle(cv, g);
    } else // _hud: full rect, centred, outline 6
      label(cv, f, (int)g.rec.value("font_size", 16.0), 0, 0, (float)w, (float)h, glm::vec4(1), lines_of(g.hud), 6);
  }
  const bool tactical_skin = hud_ember_court(g);
  if (tactical_skin && g.state == "play" && g.tac->phase == "match" && g.match &&
      g.match->state != "lobby" && !g.pause_on && (!g.ui || g.ui->panels.empty()) &&
      (Ui::art_rect(g, "hud", "", w, h).z <= 0 || (g.held("scores") && !g.ai && !g.tac->spec.contains("side_tags")))) { // the plates hold the plain HUD's numbers: none under the record's HUD picture
    const auto& frame = menu_plate(std::string(tactical_art) + "instrument.png", 4);
    if (!frame.pixels.empty()) {
      menu_sprite(cv, frame, {(w - 140.f) / 2, 3, 140, 25});
      menu_sprite(cv, frame, {4, h - 34.f, 66, 30});
      menu_sprite(cv, frame, {w - 70.f, h - 34.f, 66, 30});
    }
  }
  Quest::draw(g, px, w, h);       // quest.h: the tracker and the objective's marker (under any panel)
  const bool shop_on_top = g.tac && g.tac->spec.contains("shop_grid") && g.ui && !g.ui->panels.empty() && g.ui->panels.back().title == "BUY";
  if (!shop_on_top) Ui::draw(g, px, w, h, pointer); // the record's "ui" widgets and panels (ui_kit.cpp)
  Extras::draw(g, px, w, h);       // extras_a: the state's screen filter, subtitles, status lines (nothing without its keys)
  Talk::draw(g, px, w, h, pointer); // a conversation's text box and choices (talk.cpp)
  Life::hud(g, px, w, h);          // the resident near: friendship, mood, needs, chat and gift keys (life.h)
  CharBuild::draw(g, px, w, h);    // a character build's meters, ability keys and level (nothing without one)
  if (g.box) sandbox_ui(const_cast<Game&>(g), &cv, pointer, w, h, nullptr); // its own layer, over the game's label
  if (g.arena && g.state == "play") arena_ui(g, cv, w, h);
  if (g.waves && g.state == "play") g.waves->draw(g, px, w, h); // the wave counter (waves.h)
  if (g.rts && g.state == "play") g.rts->draw(g, px, w, h); // stock, queue, research; side-coloured health bars (rts.h)
  if (g.towers && g.state == "play") g.towers->draw(g, px, w, h); // lanes, spots, towers, lives and gold (towers.h)
  if (!g.box && g.state == "play") breath_ui(g, cv, 4, h - (g.arena && Failure::show_health(g.rec) ? 22.0f : 12.0f)); // the walking sim's, over its hearts
  if (g.board && g.state == "play" && !g.pause_on) { UiCanvas bc{g, px, w, h, glm::vec2(-1)}; g.board->hud(g, bc); } // board_trick_sports: score, combo, balance (board.h)
  if (g.sport && g.state == "play" && !g.pause_on) { UiCanvas pc{g, px, w, h, glm::vec2(-1)}; g.sport->hud(g, pc); } // ball_sport_team_ai: score, clock, whistles (sport.h)
  if (g.shot && g.state == "play" && !g.pause_on) { UiCanvas sc{g, px, w, h, glm::vec2(-1)}; g.shot->hud(g, sc); } // aim_power_shot: the power gauge (shot.h)
  if (g.match && g.state == "play") g.match->draw(g, px, w, h); // the team match's score, clock and board (match.h)
  if (g.squad && g.state == "play") g.squad->draw(g, px, w, h); // the squad list, its order, downed and revive (squad.h)
  if (g.scroll && g.state == "play") g.scroll->hud(g, px, w, h); // the distance, best, passed; PRESS SPACE, CRASHED (scroll.h)
  if (g.cams && g.state == "play") g.cams->hud(g, px, w, h); // fixed_and_bank_cameras: the monitor's feed look
  if (g.stalker && g.state == "play") g.stalker->draw(g, px, w, h); // static, the sanity bar, the jumpscare (stalker.h)
  if (g.stealth && g.state == "play") g.stealth->draw(g, px, w, h); // the light gem (stealth.h)
  if (g.versus && g.state == "play") g.versus->hud(g, px, w, h); // versus_fighting_core: health bars, round pips, the timer
  if (g.orbit && !g.orbit->first_person() && g.state == "play" && !g.pause_on) orbit_ui(g, cv, w, h); // third_person_camera_and_aim: reticle, lock marker
  if (g.stance && g.state == "play" && !g.pause_on && !(g.box && g.box->open)) stance_ui(g, cv, w, h); // the stamina bar (stance.h)
  // screen_art's round end and results pictures stand alone: no ammo or minimap over them
  const bool result_art = (g.match && g.tac && (g.match->state == "end" || g.match->state == "over") &&
                           Ui::art_rect(g, g.match->state == "end" ? "round_end" : "game_over", "", w, h).z > 0 && !(g.held("scores") && !g.ai)) ||
                          (g.match && g.tac && g.match->state == "round" && g.tac->spec.contains("side_tags") && g.held("scores") && !g.ai);
  if (g.guns && !result_art) g.guns->hud(px, w, h); // guns_hitscan_projectile: spread ticks, rounds, reload bar
  if (g.rides && !g.pause_on) { UiCanvas uc{g, px, w, h, glm::vec2(-1)}; g.rides->hud(g, uc); } // flight_mover: the instrument strip (flight.cpp)
  if (g.race && !g.pause_on) { UiCanvas uc{g, px, w, h, glm::vec2(-1)}; g.race->hud(g, uc); } // race_manager_ai: place, lap, time, results
  if (std::string c = g.state == "play" ? Clock::line(g) : ""; !c.empty()) { // the clock base: top right (the sandbox: under its compass)
    static Font* s = lib_font("silkscreen");
    text(cv, s, 8, floorf(w - width(s, 8, c) - 4), g.box ? 14.0f : 3.0f, glm::vec4(1), c, 3);
  }
  if (g.speedrun_timer_enabled() && (g.state == "play" || g.state == "win")) {
    const int size = std::clamp(h / 30, 10, 24);
    const std::string time = g.speedrun_time_text();
    Font* font = default_font();
    text(cv, font, size, floorf((w - width(font, size, time)) / 2), 5, glm::vec4(1), time, 2, true);
  }
  if (g.cursor && g.state == "play" && !g.pause_on) cursor_ui(g, cv);
  if (g.map && !result_art && !(tactical_skin && g.ui && !g.ui->panels.empty())) {
    UiCanvas mc{g, px, w, h, pointer};
    Map::draw(g, mc);
  }
  if (g.roads) Roads::hud(g, px, w, h); // road_network_traffic: the wanted stars // maps_radar_fog: minimap, compass, area name, the map screen
  if (g.keys_shown && g.state == "play" && !g.pause_on && !g.rec.value("quiet_controls", false)) { // the key list (F12)
    static Font* s = lib_font("silkscreen");
    cv.fill(0, 0, (float)w, (float)h, glm::vec4(0, 0, 0, 0.55f));
    float x = 4, y = 4, col = 0;
    for (auto& l : g.key_lines()) {
      if (y + 9 > h) x += col + 8, y = 4, col = 0; // the next column
      text(cv, s, 8, x, y, glm::vec4(1), l, 3), col = std::max(col, width(s, 8, l)), y += 9;
    }
  }
  if (g.input_note_t > 0 && g.state == "play" && !g.pause_on && !g.keys_shown) { // the record's "input": controller or keyboard, once a load
    static Font* s = lib_font("silkscreen");
    auto lines = wrap(s, 8, Game::input_notice(g.rec, g.pad), w - 24.0f);
    float lw = 0, a = std::min(1.0f, g.input_note_t);
    for (auto& l : lines) lw = std::max(lw, width(s, 8, l));
    float x = floorf((w - lw) / 2), y = 24;
    cv.fill(x - 4, y - 3, lw + 8, 9.0f * lines.size() + 4, glm::vec4(0, 0, 0, 0.7f * a));
    for (auto& l : lines) text(cv, s, 8, floorf((w - width(s, 8, l)) / 2), y, glm::vec4(1, 1, 1, a), l, 3), y += 9;
  }
  if (g.panel_open && g.state == "play") { // the MORE ACTIONS panel (key "panel"): 1-5 or a click picks (game.cpp settle_keys)
    static Font* s = lib_font("silkscreen");
    int n;
    float y = panel_top(g, h, n);
    cv.fill(2, y - 11, w - 4.0f, 9.0f * (n + 1) + 4, glm::vec4(0, 0, 0, 0.7f));
    text(cv, s, 8, 4, y - 9, rgba("#ffe9a0"), "MORE ACTIONS (" + g.key_name("panel") + ": NEXT PAGE / CLOSE)", 3);
    for (int i = 0; i < n; i++) text(cv, s, 8, 4, y + 9.0f * i, glm::vec4(1), std::to_string(i + 1) + " " + Game::key_row(g.overflow[g.panel_page * 5 + i])->says, 3);
  }
  if (!g.box && g.pause_on) {
    const auto hover = g.rec.value("quiet_controls", false) ? pointer : glm::vec2(-1);
    pause_menu(const_cast<Game&>(g), &cv, hover, w, h, nullptr);
  }
  if (g.trig && (g.state == "play" || (g.state == "win" && g.rec.value("lift_transition", false)))) {
    trig_ui(g, cv, w, h);
    if (text_layer) text_layer->fade(g.trig->fade);
  }
  achievement_toast(g, cv);
  if (g.prog && g.prog->since < Progress::FADE) { // back at a continue point
    const float a = 1.f - g.prog->since / Progress::FADE;
    cv.fill(0, 0, (float)w, (float)h, glm::vec4(0, 0, 0, a));
    if (text_layer) text_layer->fade(a);
  }
  if (shop_on_top) Ui::draw(g, px, w, h, pointer);
  if (campaign_load) campaign_loading(g, cv);
  else if (g.load_visible) { // _loading_screen (a layer above): the sky darkened, the name, the record's title, LOADING and its bar
    glm::vec3 sky = hex_colour(g.rec.value("sky", "#1b1526")) * (1 - 0.72f);
    float a = std::clamp(g.load_alpha, 0.0f, 1.0f);
    if (text_layer) text_layer->fade(a);
    if (tactical_skin) menu_background(cv, std::string(tactical_art) + "background.png", .85f, a);
    else cv.fill(0, 0, (float)w, (float)h, glm::vec4(sky, a));
    std::string name = Game::game_name(g.rec), sub = g.rec.value("title", "");
    if (to_lower(sub) == to_lower(name)) sub = "";
    float cw = (float)w - 24;
    int size = fit_size(f, name, std::max(80.0f, (float)w - 24), 28);
    std::vector<std::string> lines = wrap(f, size, name, cw);
    if (lines.size() > 3) lines.resize(3);
    Font* small = lib_font("silkscreen");
    std::string dots = "LOADING" + std::string((int)(g.load_t * 3.0f) % 4, '.');
    float hn = lines.size() * height(f, size) + (lines.size() - 1) * LINE_SPACING, hs = sub.empty() ? 0 : (float)height(small, 10), hd = (float)height(small, 8);
    float total = hn + (sub.empty() ? 0 : hs + 4) + 4 + hd + 4 + 5, y = floorf((h - total) / 2);
    glm::vec4 white(1, 1, 1, a);
    label(cv, f, size, 12, y, cw, hn, white, lines, 4);
    y += hn + 4;
    if (!sub.empty()) label(cv, small, 10, 12, y, cw, hs, white, {sub}, 4), y += hs + 4;
    label(cv, small, 8, 12, y, cw, hd, white, {dots}, 4);
    y += hd + 4;
    float bx = floorf((w - 90) / 2.0f);
    cv.fill(bx, y, 90, 5, glm::vec4(0, 0, 0, 0.6f * a));
    cv.fill(bx, y, 90 * std::min(1.0f, g.load_t / Game::LOAD_MIN), 5, rgba("#ffe9a0", a));
  }
}

void hud_present(Game& g, uint8_t* scene, PictureSize native, PictureSize output,
                 std::vector<uint8_t>& frame, glm::vec2 pointer) {
  HudTextLayer text_layer;
  Seats::hud(g, scene, native.w, native.h, pointer, false, &text_layer);
  expand_scene(scene, native, output, frame);
  const auto fit = fit_picture(native, output);
  const glm::vec2 offset{(output.w - fit.w) / 2, (output.h - fit.h + 1) / 2};
  const glm::vec2 scale{float(fit.w) / native.w, float(fit.h) / native.h};
  Canvas cv{frame.data(), output.w, output.h};
  for (const auto& run : text_layer.runs) {
    if (run.colour.a <= 0) continue;
    raster_text(cv, run.font, run.size, run.x, run.y, run.colour, run.value,
                run.outline, true, run.clip, offset, scale);
  }
}

// ---------- the pause menu (game/pause.gd, every game but the block sandbox) ----------
// Godot's default theme: font 16 (its fallback font, antialiased), Buttons a flat Color(0.1, 0.1, 0.1, 0.6) with
// corners of 3 and the text 4 px in from top and bottom; Labels plain. The panel: Color(0.05, 0.05, 0.07, 0.92), a
// 1 px #8a7a5a border, 5 px in; the buttons' column beside the controls or options column, 8 apart.
static const char* CONTROLS_GAME[] = {"WASD / ARROWS WALK", "SPACE JUMP, ENTER START", "MOUSE LOOK", "ESC: PAUSE", "NUMPAD +: AUTO-PLAYER", "NUMPAD -: GAME ONLY"};
static const char* BUTTONS[] = {"RESUME", "CONTROLS", "OPTIONS", "SAVE NOW", "AUTO-PLAYER"};
static constexpr const char* RELAY_KEY_ROWS[] = {"relay_forward", "relay_left", "relay_backward", "relay_right",
                                                  "jump", "relay_use", "relay_clear", "relay_reset"};

// Fitted to the picture: the largest text size (16 down to 6) at which the button column, the options page and the
// widest controls line fit inside the frame less MARGIN each side; a controls list taller than the room shows a window
// of rows that W/S or the wheel moves (g.pause_scroll, hud_scroll), with a "MORE" line under it.
constexpr float MARGIN = 4;
static std::vector<glm::vec4>* g_rects = nullptr; // hud_pause_check's collector: every rect the menu lays out
static void rect(float x, float y, float w, float h) { if (g_rects) g_rects->push_back({x, y, w, h}); }
struct PageWindow { int first = 0, shown = 0; bool more = false; };
// the controls rows that fit in `room` px (lh a row): all, or a window at g.pause_scroll with a MORE line under it
static PageWindow page_window(Game& g, int n, float room, float lh) {
  PageWindow p;
  int fit = std::max(1, (int)floorf(room / lh));
  p.more = n > fit, p.shown = p.more ? std::max(1, fit - 1) : n;
  g.pause_scroll = p.first = std::clamp(g.pause_scroll, 0, std::max(0, n - p.shown));
  return p;
}
static std::string more_line(const PageWindow& p, int n) { return "W/S: MORE  " + std::to_string(p.first + 1) + "-" + std::to_string(p.first + p.shown) + " OF " + std::to_string(n); }

static void pause_menu(Game& g, Canvas* cv, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act) {
  const json ui_rec = g.rec.value("ui", json());
  const bool art = ui_rec.is_object() && ui_rec.contains("art"); // ui "art" screens: the panel in their bevelled lavender and lettering
  const glm::vec4 lav_hi(0.80f, 0.76f, 0.95f, 1), lav(0.51f, 0.43f, 0.77f, 1), lav_lo(0.32f, 0.25f, 0.55f, 1), shade(0.03f, 0.02f, 0.08f, 1);
  Font* f = art && lib_font("russo") ? lib_font("russo") : default_font();
  if (!f) return;
  glm::vec3 accent;
  bool themed = cv && hud_menu_accent(g, accent);
  auto title_ink = art ? lav_hi : themed ? glm::vec4(accent, 1) : rgba("#ffe9a0");
  auto bevel = [&](float bx, float by, float bw, float bh, int t, glm::vec4 hi, glm::vec4 lo) { // light top and left, dark bottom and right
    cv->fill(bx, by, bw, t, hi), cv->fill(bx, by, t, bh, hi), cv->fill(bx, by + bh - t, bw, t, lo), cv->fill(bx + bw - t, by, t, bh, lo);
  };
  bool inv = g.options["invert_y"].is_boolean() ? g.options["invert_y"].get<bool>() : g.options["invert_y"].get<double>() != 0;
  const bool quiet_relay = g.relay && g.rec.value("quiet_controls", false);
  std::vector<std::string> controls;
  if (quiet_relay) {
    for (const char* action : RELAY_KEY_ROWS)
      controls.push_back(g.key_name(action) + ": " + Game::key_row(action)->says);
    controls.insert(controls.end(), {"ARROWS: WALK", "MOUSE: LOOK",
                                    "LMB: FIRST APERTURE", "RMB: SECOND APERTURE",
                                    "ESC: PAUSE", "NUMPAD +: AUTO-PLAYER", "NUMPAD -: GAME-ONLY",
                                    "RESTORE DEFAULT KEYS"});
  } else if (const json own = g.rec.value("controls", json()); own.is_array() && !own.empty()) {
    for (auto& l : own) if (l.is_string()) controls.push_back(l.get<std::string>());
  } else {
    controls.assign(std::begin(CONTROLS_GAME), std::end(CONTROLS_GAME));
    auto live = g.key_lines();
    controls.insert(controls.end(), live.begin(), live.end());
  }
  const auto button_label = [&](int i) { return quiet_relay && i == 1 ? "KEYS" : BUTTONS[i]; };
  const json items = g.rec.value("pause_items", json()); // a record's own list: only those buttons (tetris: RESUME)
  const auto shown = [&](int i) { return !items.is_array() || std::find(items.begin(), items.end(), BUTTONS[i]) != items.end(); };
  int nb = 0;
  for (int i = 0; i < 5; i++) nb += shown(i);
  const std::string key_note = !g.relay_key_message.empty() ? g.relay_key_message :
      g.relay_rebind.empty() ? "Select an action to rebind" : "Press a key or Esc to cancel";
  int S = 16, lh = 0, pad = 0, knob = 8, box = 16;
  float col_w = 0, col_h = 0, ctl_w = 0, opt_w = 0, opt_h = 0;
  for (S = quiet_relay ? std::clamp(h / 28, 16, 40) : art ? std::clamp(h / 18, 16, 40) : 16; S >= 6; S--) {
    lh = height(f, S), pad = std::max(1, S / 4), knob = std::max(4, S / 2), box = std::max(8, S);
    col_w = width(f, S, "PAUSED"), ctl_w = 0;
    for (int i = 0; i < 5; ++i) col_w = std::max(col_w, width(f, S, button_label(i)) + 2.0f * pad);
    for (auto& l : controls) ctl_w = std::max(ctl_w, width(f, S, l));
    if (quiet_relay) {
      const int count = (int)controls.size();
      ctl_w = std::max({ctl_w, width(f, S, key_note), width(f, S, more_line({count - 2, 2, true}, count))});
    }
    col_h = lh + nb * (lh + 2.0f * pad + 1) + lh + 6;
    opt_w = std::max({90.0f * S / 16, width(f, S, "MOUSE SPEED"), width(f, S, "INVERT Y") + box + 8}), opt_h = 2.0f * (lh + 1 + knob + 1) + std::max<float>(lh, box) + 4;
    const float page_widths[] = {0, ctl_w, opt_w};
    const float needed_w = quiet_relay ? page_widths[std::clamp(g.page, 0, 2)] : std::max(ctl_w, opt_w);
    if (col_w + 8 + needed_w + 10 <= w - 2 * MARGIN && std::max(col_h, opt_h) + 10 <= h - 2 * MARGIN) break;
  }
  S = std::max(S, 6);
  const int bh = lh + 2 * pad;
  float room_w = std::max(1.0f, w - 2 * MARGIN - col_w - 18); // a page never wider than the frame leaves it (clipped at size 6)
  float page_w = 0, page_h = 0;
  PageWindow win;
  if (g.page == 1) {
    const float spacing = quiet_relay ? lh + 2.f : (float)lh;
    const float note_height = quiet_relay ? lh + 4.f : 0.f;
    win = page_window(g, (int)controls.size(), h - 2 * MARGIN - 10 - note_height, spacing);
    page_w = std::min(room_w, std::max(ctl_w, win.more ? width(f, S, more_line(win, (int)controls.size())) : 0.0f));
    page_h = (win.shown + win.more) * spacing + note_height;
  }
  if (g.page == 2) page_w = std::min(room_w, opt_w), page_h = opt_h;
  const bool alone = art && g.page == 0 && g.said.empty(); // art panel with only its column: the same margin on every side
  const float edge = art ? 12.0f : 5.0f;
  float cw = alone ? col_w : col_w + 8 + page_w, ch = alone ? lh + nb * (bh + 1.0f) : std::max(col_h, page_h), pw = cw + 2 * edge, ph = ch + 2 * edge;
  float x = floorf((std::max((float)w, pw) - pw) / 2), y = floorf((std::max((float)h, ph) - ph) / 2);
  rect(x, y, pw, ph);
  auto inside = [&](float rx, float ry, float rw, float rh) { return at.x >= rx && at.x < rx + rw && at.y >= ry && at.y < ry + rh; };
  glm::vec4 button(0.1f, 0.1f, 0.1f, 0.6f), grey(0.875f, 0.875f, 0.875f, 1);
  if (cv && art) cv->fill(x, y, pw, ph, glm::vec4(0.06f, 0.04f, 0.12f, 0.97f)), bevel(x, y, pw, ph, 3, lav_hi, lav_lo), bevel(x + 3, y + 3, pw - 6, ph - 6, 1, lav, lav);
  else if (cv) {
    cv->fill(x, y, pw, ph, glm::vec4(0.05f, 0.05f, 0.07f, 0.92f));
    glm::vec4 border = themed ? title_ink : rgba("#8a7a5a");
    cv->fill(x, y, pw, 1, border), cv->fill(x, y + ph - 1, pw, 1, border), cv->fill(x, y, 1, ph, border), cv->fill(x + pw - 1, y, 1, ph, border);
  }
  float cx = x + edge, cy = y + edge, tx = art ? cx + floorf((col_w - width(f, S, "PAUSED")) / 2) : cx;
  if (cv && art) text(*cv, f, S, tx + 1, cy + 1, shade, "PAUSED", 0, true);
  if (cv) text(*cv, f, S, tx, cy, title_ink, "PAUSED", 0, true);
  rect(cx, cy, width(f, S, "PAUSED"), (float)lh);
  cy += lh + 1;
  for (int i = 0; i < 5; cy += shown(i++) ? bh + 1 : 0) {
    if (!shown(i)) continue;
    rect(cx, cy, col_w, (float)bh);
    if (cv) {
      if (art) {
        cv->fill(cx, cy, col_w, (float)bh, inside(cx, cy, col_w, (float)bh) ? lav_hi * glm::vec4(0.85f, 0.85f, 0.85f, 1) : lav);
        bevel(cx, cy, col_w, (float)bh, 2, lav_hi, lav_lo);
        text(*cv, f, S, cx + floorf((col_w - width(f, S, button_label(i))) / 2) + 1, cy + pad + 1, shade, button_label(i), 0, true);
      } else if (themed) {
        bool active = (i == 1 && g.page == 1) || (i == 2 && g.page == 2);
        hud_menu_button(g, cv->px, cv->w, cv->h, {cx, cy, col_w, (float)bh}, accent,
                        inside(cx, cy, col_w, (float)bh), active);
      } else {
        cv->fill(cx + 1, cy, col_w - 2, (float)bh, button);
        cv->fill(cx, cy + 1, 1, (float)bh - 2, button), cv->fill(cx + col_w - 1, cy + 1, 1, (float)bh - 2, button);
      }
      text(*cv, f, S, art ? cx + floorf((col_w - width(f, S, button_label(i))) / 2) : cx + pad, cy + pad, art ? glm::vec4(1) : grey, button_label(i), 0, true);
    } else if (inside(cx, cy, col_w, (float)bh)) {
      std::string b = BUTTONS[i];
      if (b == "RESUME") g.set_pause(false);
      else if (b == "CONTROLS") {
        g.page = g.page == 1 ? 0 : 1, g.said = "", g.pause_scroll = 0;
        g.relay_rebind.clear(), g.relay_key_message.clear();
      } else if (b == "OPTIONS") {
        g.page = g.page == 2 ? 0 : 2, g.said = "";
        g.relay_rebind.clear(), g.relay_key_message.clear();
      }
      else if (b == "SAVE NOW") g.page = 0, g.said = g.prog ? Progress::save_now(g) : g.box && g.box->world.save() ? "SAVED" : "SAVING IS OFF";
      else if (b == "AUTO-PLAYER") g.set_pause(false), act(b);
      return;
    }
  }
  if (!g.said.empty()) {
    int notice_size = S;
    if (quiet_relay)
      while (notice_size > 6 && text_ink(f, notice_size, g.said, 0).z > col_w) --notice_size;
    if (cv) text(*cv, f, notice_size, cx, cy, rgba("#8aff5a"), g.said, 0, true, quiet_relay ? 0 : col_w);
    rect(cx, cy, std::min(col_w, width(f, notice_size, g.said)), (float)lh);
  }
  float px = cx + col_w + 8, py = y + 5;
  if (g.page == 1) {
    const float spacing = quiet_relay ? lh + 2.f : (float)lh;
    for (int i = win.first; i < win.first + win.shown; i++, py += spacing) {
      const char* action = quiet_relay && i < (int)std::size(RELAY_KEY_ROWS) ? RELAY_KEY_ROWS[i] : nullptr;
      const bool reset = quiet_relay && i == (int)controls.size() - 1;
      const bool over = inside(px, py, page_w, spacing);
      if (cv) {
        if ((action || reset) && (over || (action && g.relay_rebind == action)))
          cv->fill(px, py, page_w, spacing - 1.f, rgba("#304650"));
        text(*cv, f, S, px, py, action || reset ? title_ink : glm::vec4(1), controls[i], 0, true, page_w);
      } else if (over && action) {
        g.relay_rebind = action;
        g.relay_key_message.clear();
        return;
      } else if (over && reset) {
        g.reset_relay_keys();
        return;
      }
      rect(px, py, action || reset ? page_w : std::min(page_w, width(f, S, controls[i])), (float)lh);
    }
    if (win.more) {
      std::string m = more_line(win, (int)controls.size());
      if (cv) text(*cv, f, S, px, py, rgba("#ffe9a0"), m, 0, true, page_w);
      rect(px, py, std::min(page_w, width(f, S, m)), (float)lh);
      py += spacing;
    }
    if (quiet_relay) {
      if (cv) text(*cv, f, S, px, py + 4, title_ink, key_note, 0, true, page_w);
      rect(px, py + 4, std::min(page_w, width(f, S, key_note)), (float)lh);
    }
  }
  if (g.page == 2) { // MOUSE SPEED 0.25-3, VOLUME 0-1, INVERT Y
    auto slider = [&](const char* name, const char* key, float lo, float hi, float step) {
      if (cv) text(*cv, f, S, px, py, glm::vec4(1), name, 0, true, page_w);
      rect(px, py, std::min(page_w, width(f, S, name)), (float)lh);
      py += lh + 1;
      float v = g.options[key].get<float>(), k = (v - lo) / (hi - lo);
      rect(px, py, page_w, (float)knob);
      if (cv) cv->fill(px, py + knob / 4, page_w, knob / 2.0f, button), cv->fill(px + k * (page_w - knob), py, (float)knob, (float)knob, grey);
      else if (inside(px, py, page_w, (float)knob)) {
        v = lo + std::clamp((at.x - px) / page_w, 0.0f, 1.0f) * (hi - lo);
        g.options[key] = roundf(v / step) * step;
        g.apply_options();
        g.save_options();
      }
      py += knob + 1;
    };
    slider("MOUSE SPEED", "look", 0.25f, 3.0f, 0.05f);
    slider("VOLUME", "volume", 0.0f, 1.0f, 0.05f);
    rect(px, py, std::min(page_w, box + 4 + width(f, S, "INVERT Y")), (float)std::max(lh, box));
    if (cv) {
      cv->fill(px, py, (float)box, (float)box, button);
      if (inv) cv->fill(px + box / 4, py + box / 4, box / 2.0f, box / 2.0f, grey);
      text(*cv, f, S, px + box + 4, py + std::max(0, box - lh) / 2.0f, grey, "INVERT Y", 0, true, page_w - box - 4);
    } else if (inside(px, py, page_w, (float)std::max(lh, box))) {
      g.options["invert_y"] = !inv;
      g.apply_options();
      g.save_options();
    }
  }
}

bool hud_click(Game& g, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act, int button, bool shift) {
  if (g.doomer_hud()) return Doomer::UI::click(g, at, w, h, button) || g.pause_on;
  if (g.state == "title") {
    if (button != 1) return false;
    auto rows = hud_menu_rows(g, w, h);
    for (int i = 0; i < (int)rows.size(); i++)
      if (in_menu_row(rows[i], at)) return g.menu_choose(i), true;
    return false;
  }
  if (g.panel_open && button == 1) { // a row of the MORE ACTIONS panel
    int n;
    float y = panel_top(g, h, n);
    if (at.y >= y && at.y < y + 9.0f * n) return g.panel_pick(g.panel_page * 5 + (int)((at.y - y) / 9)), true;
  }
  if (Talk::click(g, at, w, h, button)) return true; // a conversation's choices, or talking to someone in reach (talk.cpp)
  if (Ui::click(g, at, w, h, button)) return true; // a ui panel or screen mode's buttons (ui_kit.cpp)
  if (g.box) return sandbox_ui(g, nullptr, at, w, h, act, button, shift);
  if (g.pause_on && button == 1) pause_menu(g, nullptr, at, w, h, act);
  return g.pause_on;
}

bool hud_scroll(Game& g, int by) {
  if (!g.pause_on || g.page != 1) return false;
  g.pause_scroll = std::max(0, g.pause_scroll + by); // the top is clamped when the page is laid out
  return true;
}

std::string hud_pause_check(Game& g, int w, int h) {
  int page = g.page, scroll = g.pause_scroll;
  std::string why;
  for (int p = 0; p < 3 && why.empty(); p++)
    for (int s : {0, 1, 1000000}) {
      std::vector<glm::vec4> rs;
      g_rects = &rs, g.page = p, g.pause_scroll = s;
      if (g.box) sandbox_pause(g, nullptr, glm::vec2(-1), w, h, nullptr);
      else pause_menu(g, nullptr, glm::vec2(-1), w, h, nullptr);
      g_rects = nullptr;
      char b[160];
      if (rs.size() < 7) { why = "page " + std::to_string(p) + ": nothing laid out"; break; }
      glm::vec4 P = rs[0];
      if (P.x < MARGIN - 0.5f || P.y < MARGIN - 0.5f || P.x + P.z > w - MARGIN + 0.5f || P.y + P.w > h - MARGIN + 0.5f) {
        snprintf(b, sizeof b, "page %d: the panel %.0f,%.0f %.0fx%.0f leaves the %dx%d frame's margin", p, P.x, P.y, P.z, P.w, w, h);
        why = b;
        break;
      }
      for (size_t i = 1; i < rs.size() && why.empty(); i++)
        if (glm::vec4 r = rs[i]; r.x < P.x || r.y < P.y || r.x + r.z > P.x + P.z + 0.5f || r.y + r.w > P.y + P.w + 0.5f)
          snprintf(b, sizeof b, "page %d scroll %d: row %d (%.0f,%.0f %.0fx%.0f) outside the panel", p, s, (int)i, r.x, r.y, r.z, r.w), why = b;
      if (!why.empty()) break;
    }
  g.page = page, g.pause_scroll = scroll;
  return why;
}

// ---------- the block sandbox's widgets ----------
// sandbox.gd _hud / _show / _fill / _slot / _box, crafting.gd build / show / follow / _press / _scroll / _wear,
// survival.gd hud / _marks / _show and pause.gd's sandbox panel, laid out as Godot's containers lay them out in the
// game's own low-resolution view (the ui theme: Silkscreen 8, Labels 11 high, transparent Buttons with no margins).
// One walk over the rects serves a picture (cv) and a mouse button at a pixel (cv null): the widget under it acts as
// its gui_input would. button: 1 left, 2 right, 4 / 5 wheel up / down.
static const glm::vec4 BLACK(0, 0, 0, 1), WHITE(1);
static glm::vec4 gold() { return rgba("#ffe9a0"); }
static Font* silk() {
  static Font* const font = lib_font("silkscreen");
  return font;
}

static void flat(Canvas& cv, float x, float y, float w, float h, glm::vec4 bg, glm::vec4 border, int bw) { // StyleBoxFlat, square corners
  cv.fill(x + bw, y + bw, w - 2 * bw, h - 2 * bw, bg);
  if (bw <= 0) return;
  cv.fill(x, y, w, (float)bw, border), cv.fill(x, y + h - bw, w, (float)bw, border);
  cv.fill(x, y + bw, (float)bw, h - 2 * bw, border), cv.fill(x + w - bw, y + bw, (float)bw, h - 2 * bw, border);
}

static void picture(Canvas& cv, const uint8_t* px, int pw, int ph, float x, float y, float alpha = 1) { // a TextureRect, nearest
  for (int j = 0; j < ph; j++)
    for (int i = 0; i < pw; i++) {
      const uint8_t* p = px + (j * pw + i) * 4;
      cv.blend((int)x + i, (int)y + j, glm::vec4(p[0] / 255.0f, p[1] / 255.0f, p[2] / 255.0f, p[3] / 255.0f * alpha));
    }
}

// A Label's one line: left (0), centred (1) or right (2) in [x, x + w].
static void line(Canvas& cv, Font* f, int size, float x, float y, float w, int align, glm::vec4 col, const std::string& t, int outline = 0) {
  float tw = width(f, size, t);
  text(cv, f, size, x + (align == 0 ? 0 : align == 1 ? floorf((w - tw) / 2) : std::max(0.0f, w - tw)), y, col, t, outline);
}

// The same presentation is available to both world movers. Encounter state belongs to the boss.
static void boss_bar(const Game& g, Canvas& cv, Font* f, float lh, const Mobs& mobs) {
  auto config = g.rec.find("boss_health_bar");
  if (config != g.rec.end() && *config == false) return;
  const bool configured = config != g.rec.end() && config->is_object();
  const bool encounter_only = configured && json_get(*config, "visibility", "") == "encounter";
  const auto boss = Boss::shown(mobs, g.player.position, encounter_only);
  if (!boss) return;
  const bool bottom = configured && json_get(*config, "anchor", "") == "bottom";
  std::vector<MobP> parts;
  if (boss->fight)
    for (auto& weak : boss->fight->parts)
      if (auto part = weak.lock(); part && part->mode != "dead" && part->k()["boss_part"].value("own", false))
        parts.push_back(std::move(part));

  float span = (float)std::min(140, std::max(0, cv.w - 8));
  float bx = floorf((cv.w - span) / 2.0f);
  float name_y = bottom ? std::max(3.0f, cv.h - 8.0f - lh - 6.0f * parts.size()) : 3.0f;
  float y = name_y + lh + 1;
  const auto fraction = [](const Mob& actor) {
    const double max_hp = json_get(actor.k(), "health", 1.0).get<double>();
    return max_hp > 0 ? (float)std::clamp(actor.hp / max_hp, 0.0, 1.0) : 0.0f;
  };
  line(cv, f, 8, bx, name_y, span, 1, rgba("#ffd0a0"), to_upper(json_get(boss->k(), "called", boss->name).get<std::string>()), 2);
  UiCanvas ui{g, cv.px, cv.w, cv.h, glm::vec2(-1)};
  Ui::bar(ui, bx, y, span, 4, fraction(*boss), rgba("#d8402a"));
  for (float t : Boss::ticks(*boss)) cv.fill(bx + roundf(span * t), y, 1, 4, {0, 0, 0, 0.9f});
  for (const auto& part : parts) {
    y += 6;
    cv.fill(bx + span / 4, y, span / 2, 2, {0.1f, 0.02f, 0.02f, 0.85f});
    cv.fill(bx + span / 4, y, roundf(span / 2 * fraction(*part)), 2, rgba("#e8a030"));
  }
}

// sandbox.gd _slot + _fill: a panel `s` px square, the item's icon in the middle, its count bottom right, a worn
// tool's uses left as a bar.
static void slot_view(Canvas& cv, const Sandbox& b, float x, float y, int s, const Slot& it, bool picked, float icon_a = 1) {
  int bw = picked ? 2 : 1;
  flat(cv, x, y, (float)s, (float)s, {0, 0, 0, 0.55f}, picked ? gold() : glm::vec4(0.55f, 0.55f, 0.55f, 0.8f), bw);
  const Item* item = it.empty() ? nullptr : b.item(it.item);
  if (!item) return;
  picture(cv, item->icon().rgba.data(), 16, 16, x + s / 2 - 8, y + s / 2 - 8, icon_a);
  if (it.n > 1) line(cv, silk(), 8, x + s - 13, y + s - 10, 12, 2, WHITE, std::to_string(it.n), 2);
  float left = it.wear && item->uses ? (float)*it.wear / item->uses : 1.0f;
  if (left < 1) {
    cv.fill(x + 2, y + s - 5, (float)s - 4, 3, BLACK);
    cv.fill(x + 2, y + s - 5, std::max(1.0f, roundf((s - 4) * left)), 2, glm::mix(rgba("#d83a2a"), rgba("#5ad83a"), left));
  }
}

// survival.gd _marks: a full (8), half (4) or empty (0) mark from an 8 x 8 shape, a dark shadow a pixel down and right.
static void mark(Canvas& cv, const Json& rows, int fill, const std::string& on, const std::string& off, bool mirror, float x, float y) {
  uint8_t img[9 * 9 * 4] = {};
  for (int pass = 0; pass < 2; pass++)
    for (int yy = 0; yy < 8; yy++)
      for (int xx = 0; xx < 8; xx++) {
        if (rows[yy].get<std::string>()[xx] == '.') continue;
        bool lit = mirror ? xx >= 8 - fill : xx < fill;
        glm::vec3 c = pass == 0 ? glm::vec3(0) : hex_colour(lit ? on : off);
        uint8_t* p = img + ((yy + 1 - pass) * 9 + xx + 1 - pass) * 4;
        p[0] = (uint8_t)(c.r * 255), p[1] = (uint8_t)(c.g * 255), p[2] = (uint8_t)(c.b * 255), p[3] = pass == 0 ? 204 : 255;
      }
  picture(cv, img, 9, 9, x, y);
}
static int fill_of(int v, int i) { return v >= i * 2 + 2 ? 8 : v == i * 2 + 1 ? 4 : 0; }

// A Button of the sandbox's theme: no margins, a faint white box while the mouse is over it (font_hover_color).
// True when the mouse is over it (clicks).
static bool button(Canvas* cv, glm::vec2 at, float x, float y, float w, float h, const std::string& t, bool clip = false, bool disabled = false) {
  bool over = at.x >= x && at.y >= y && at.x < x + w && at.y < y + h && !disabled;
  if (!cv) return over;
  if (over) cv->fill(x, y, w, h, {1, 1, 1, 0.12f});
  text(*cv, silk(), 8, x, y + floorf((h - height(silk(), 8)) / 2), disabled ? rgba("#7a7466") : over ? gold() : rgba("#e8e0c8"), t, 0, false, clip ? w : 0);
  return false;
}

static const char* CONTROLS_BOX[] = {"WASD WALK, SPACE JUMP", "MOUSE LOOK", "HOLD LEFT: MINE / HIT", "RIGHT: USE / PLACE", "HOLD RIGHT: EAT",
                                     "WHEEL, 1-9: HOTBAR", "E: BAG + CRAFTING", "SHIFT+CLICK: MOVE ALL", "ESC: CLOSE / PAUSE", "NUMPAD +: AUTO-PLAYER",
                                     "NUMPAD -: GAME ONLY"};

// The default theme's pictures pause.gd's slider and check box show (saved out of Godot by engine/tools/godot_sandbox.gd theme).
struct Png { int w = 0, h = 0; std::vector<uint8_t> px; };
static const Png& theme_png(const std::string& name) {
  static std::map<std::string, Png> cache;
  Png& p = cache[name];
  if (p.px.empty()) {
    int c;
    if (uint8_t* d = stbi_load((std::string(ORE_ROOT) + "/game/" + name + ".png").c_str(), &p.w, &p.h, &c, 4)) p.px.assign(d, d + p.w * p.h * 4), stbi_image_free(d);
  }
  return p;
}

// A StyleBoxFlat with corner radius r and Godot's anti-aliased edge (a 1 px feather across the outline).
static void rounded(Canvas& cv, float x, float y, float w, float h, float r, glm::vec4 c) {
  for (int yy = (int)y; yy < (int)(y + h); yy++)
    for (int xx = (int)x; xx < (int)(x + w); xx++) {
      glm::vec2 p(xx + 0.5f - x, yy + 0.5f - y), q = glm::max(glm::abs(p - glm::vec2(w, h) * 0.5f) - (glm::vec2(w, h) * 0.5f - r), 0.0f);
      float d = glm::length(q) - r; // outside the rounded rect, in px
      cv.blend(xx, yy, glm::vec4(glm::vec3(c), c.a * std::clamp(0.5f - d, 0.0f, 1.0f)));
    }
}

// pause.gd built inside the sandbox's ui: its own panel, the sandbox's controls and the VIEW slider.
static bool sandbox_pause(Game& g, Canvas* cv, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act) {
  Font* f = silk();
  const int lh = height(f, 8), SL = 16, CB = 24; // HSlider 16 high (its grabber), CheckBox 24 (Godot's own measure)
  bool inv = g.options["invert_y"].is_boolean() ? g.options["invert_y"].get<bool>() : g.options["invert_y"].get<double>() != 0;
  float col_w = width(f, 8, "PAUSED");
  for (auto b : BUTTONS) col_w = std::max(col_w, width(f, 8, b));
  float col_h = 7.0f * lh + 6;
  float page_w = 0, page_h = 0;
  std::vector<std::string> controls(std::begin(CONTROLS_BOX), std::end(CONTROLS_BOX)), live = g.key_lines(); // + this record's bases' keys (the key table)
  controls.insert(controls.end(), live.begin(), live.end());
  // the pixel font stays at 8 (its own size: the column fits any real frame); the controls page is windowed and clipped
  float room_w = std::max(1.0f, w - 2 * MARGIN - col_w - 18);
  PageWindow win;
  if (g.page == 1) {
    for (auto& l : controls) page_w = std::max(page_w, width(f, 8, l));
    win = page_window(g, (int)controls.size(), h - 2 * MARGIN - 10, (float)lh);
    if (win.more) page_w = std::max(page_w, width(f, 8, more_line(win, (int)controls.size())));
    page_w = std::min(page_w, room_w), page_h = (win.shown + win.more) * (float)lh;
  }
  if (g.page == 2) page_w = std::min(room_w, std::max({90.0f, width(f, 8, "MOUSE SPEED"), width(f, 8, "VIEW (CHUNKS)"), 20 + width(f, 8, "INVERT Y")})), page_h = 3.0f * (lh + SL) + CB + 6;
  float pw = col_w + 8 + page_w + 10, ph = std::max(col_h, page_h) + 10;
  float x = floorf((std::max((float)w, pw) - pw) / 2), y = floorf((std::max((float)h, ph) - ph) / 2);
  rect(x, y, pw, ph);
  if (cv) flat(*cv, x, y, pw, ph, {0.05f, 0.05f, 0.07f, 0.92f}, rgba("#8a7a5a"), 1);
  float cx = x + 5, cy = y + 5;
  if (cv) text(*cv, f, 8, cx, cy, gold(), "PAUSED");
  rect(cx, cy, width(f, 8, "PAUSED"), (float)lh);
  cy += lh + 1;
  for (int i = 0; i < 5; i++, cy += lh + 1)
    if (rect(cx, cy, col_w, (float)lh), button(cv, at, cx, cy, col_w, (float)lh, BUTTONS[i])) {
      std::string b = BUTTONS[i];
      if (b == "RESUME") g.set_pause(false);
      else if (b == "CONTROLS") g.page = g.page == 1 ? 0 : 1, g.said = "", g.pause_scroll = 0;
      else if (b == "OPTIONS") g.page = g.page == 2 ? 0 : 2, g.said = "";
      else if (b == "SAVE NOW") g.page = 0, g.said = g.box->world.save() ? "SAVED" : "SAVING IS OFF";
      else if (b == "AUTO-PLAYER") g.set_pause(false), act(b);
      return true;
    }
  if (!g.said.empty()) {
    if (cv) text(*cv, f, 8, cx, cy, rgba("#8aff5a"), g.said, 0, false, col_w);
    rect(cx, cy, std::min(col_w, width(f, 8, g.said)), (float)lh);
  }
  float px = cx + col_w + 8, py = y + 5;
  if (g.page == 1) {
    for (int i = win.first; i < win.first + win.shown; i++, py += lh) {
      if (cv) text(*cv, f, 8, px, py, WHITE, controls[i], 0, false, page_w);
      rect(px, py, std::min(page_w, width(f, 8, controls[i])), (float)lh);
    }
    if (win.more) {
      std::string m = more_line(win, (int)controls.size());
      if (cv) text(*cv, f, 8, px, py, gold(), m, 0, false, page_w);
      rect(px, py, std::min(page_w, width(f, 8, m)), (float)lh);
    }
  }
  if (g.page == 2) {
    auto slider = [&](const char* name, const char* key, float lo, float hi, float step) { // HSlider: a run of width - 16 for the grabber
      if (cv) text(*cv, f, 8, px, py, WHITE, name);
      rect(px, py, std::min(page_w, width(f, 8, name)), (float)lh);
      rect(px, py + lh + 1, page_w, (float)SL);
      py += lh + 1;
      float k = (g.options[key].get<float>() - lo) / (hi - lo), area = page_w - 16;
      bool over = at.x >= px && at.y >= py && at.x < px + page_w && at.y < py + SL;
      if (cv) {
        rounded(*cv, px, py + 4, page_w, 8, 4, {0.102f, 0.102f, 0.102f, 0.6f});
        rounded(*cv, px, py + 4, floorf(area * k + 8), 8, 4, {1, 1, 1, over ? 0.75f : 0.4f});
        const Png& grab = theme_png("slider_grabber");
        if (!grab.px.empty()) picture(*cv, grab.px.data(), grab.w, grab.h, px + floorf(k * area), py);
      } else if (over) {
        float v = lo + std::clamp((at.x - px - 8) / area, 0.0f, 1.0f) * (hi - lo);
        v = roundf(v / step) * step;
        g.options[key] = std::string(key) == "view" ? Json((int)v) : Json(v);
        g.apply_options();
        g.save_options();
        return true;
      }
      py += SL + 1;
      return false;
    };
    if (slider("MOUSE SPEED", "look", 0.25f, 3.0f, 0.05f) || slider("VIEW (CHUNKS)", "view", 2, 6, 1) || slider("VOLUME", "volume", 0.0f, 1.0f, 0.05f)) return true;
    rect(px, py, page_w, (float)CB);
    if (cv) { // CheckBox: the theme's Button box and colours, the default theme's icon, 4 px, the text
      bool hover = at.x >= px && at.y >= py && at.x < px + page_w && at.y < py + CB;
      if (hover) cv->fill(px, py, page_w, (float)CB, {1, 1, 1, 0.12f});
      const Png& icon = theme_png(inv ? "checkbox_on" : "checkbox_off");
      if (!icon.px.empty()) picture(*cv, icon.px.data(), icon.w, icon.h, px, py + 4);
      text(*cv, f, 8, px + 20, py + floorf((CB - lh) / 2.0f), hover ? gold() : rgba("#e8e0c8"), "INVERT Y");
    } else if (at.x >= px && at.y >= py && at.x < px + page_w && at.y < py + CB) {
      g.options["invert_y"] = !inv;
      g.apply_options();
      g.save_options();
      return true;
    }
  }
  return false;
}

static bool sandbox_ui(Game& g, Canvas* cv, glm::vec2 at, int w, int h, const std::function<void(const std::string&)>& act, int press, bool shift) {
  Sandbox& b = *g.box;
  Crafting& c = b.bench;
  Font* f = silk();
  const int lh = height(f, 8);
  static const Json shapes = Lib::read("res://game/sandbox/items.json", Json::object())["shapes"];
  bool play = g.state == "play";
  auto over = [&](float x, float y, float ww, float hh) { return at.x >= x && at.y >= y && at.x < x + ww && at.y < y + hh; };
  // the crosshair (a CenterContainer's zero-size Control: its middle floored)
  if (cv && play && !b.open && !g.pause_on) {
    float mx = floorf(w / 2.0f), my = floorf(h / 2.0f);
    cv->fill(mx - 4, my - 1, 9, 3, {0, 0, 0, 0.6f}), cv->fill(mx - 1, my - 4, 3, 9, {0, 0, 0, 0.6f});
    cv->fill(mx - 3, my, 7, 1, WHITE), cv->fill(mx, my - 3, 1, 7, WHITE);
  }
  // the bottom column (3 px up from the bottom, 4 apart): the name spot, the bars, the level, the hotbar
  if (cv) {
    bool bars = play && !b.open;
    float bw = 9 * 20 + 8, x0 = floorf((w - bw) / 2), y = h - 3.0f;
    if (bars) {
      y -= 20;
      for (int i = 0; i < 9; i++) slot_view(*cv, b, x0 + i * 21, y, 20, b.inv[i], i == b.sel);
      y -= 4 + 9; // the level centred on a thin bar
      cv->fill(x0, y + 6, bw, 3, {0, 0, 0, 0.75f});
      cv->fill(x0, y + 7, roundf(bw * b.life.level_part()), 1, rgba("#7ae05a"));
      line(*cv, f, 8, x0, y - 4, bw, 1, rgba("#a8ff80"), b.life.level() > 0 ? std::to_string(b.life.level()) : "", 2);
      y -= 4 + 19;
      int armour = b.armour.empty() || !b.item(b.armour.item) ? 0 : b.item(b.armour.item)->armour, hunger = (int)ceilf(b.life.hunger);
      const bool show_health = Failure::show_health(g.rec);
      for (int i = 0; i < 10; i++) {
        if (show_health) mark(*cv, shapes["heart"], fill_of(b.life.hp, i), "#e8403a", "#4a1616", false, x0 + i * 9, y + 10);
        mark(*cv, shapes["pip"], fill_of(hunger, i), "#d89a40", "#3e2a14", true, x0 + bw - 90 + (9 - i) * 9, y + 10); // hunger fills from the right
        if (show_health && armour > 0) mark(*cv, shapes["plate"], fill_of(armour, i), "#c8ccd8", "#3a3c44", false, x0 + i * 9, y);
      }
      breath_ui(g, *cv, x0 + bw - 90, y); // over the hunger, while short of breath (swim.h)
      y -= 4;
    }
    y -= lh;
    line(*cv, f, 8, 0, y, (float)w, 1, WHITE, b.name_line(), 2);
    if (play) line(*cv, f, 8, w - 96.0f, 3, 92, 2, WHITE, b.compass(), 2); // facing and where, top right
    if (play) fx_ui(*cv, f, lh, w, h, b.life.fx, b.fxbook);
    if (play) boss_bar(g, *cv, f, lh, b.mobs);
  }
  // the bag screen: a centred panel (4 px in), the screen's column and the recipe helper's beside it (4 apart)
  if (b.open) {
    bool chest = b.chest_at != NOWHERE, fur = c.furnace_at != NOWHERE, top = !chest && !b.trading;
    // trading: the TRADE head and up to six of a villager's trades under the bag (sandbox.gd _rows), the cursor's row marked
    Json trade_rows = b.trading ? b.listed() : Json::array();
    int first = std::clamp(b.cursor - 2, 0, std::max(0, (int)trade_rows.size() - 6)), trade_n = std::min(6, std::max(0, (int)trade_rows.size() - first));
    const char* TRADE_HEAD = "TRADE   (CLICK, OR UP/DOWN + ENTER)";
    auto trade_text = [&](int k) {
      const Json& r = trade_rows[first + k];
      std::vector<std::string> parts;
      for (auto& [it, cnt] : r["from"].items()) parts.push_back(std::to_string(cnt.get<int>()) + " " + Sandbox::nice(it));
      int rn = r["n"].get<int>();
      std::string at_s = r.value("at", "");
      return to_upper(std::string(first + k == b.cursor ? "> " : "  ") + Sandbox::nice(r["make"].get<std::string>()) + (rn > 1 ? " x" + std::to_string(rn) : "") + " = " + join(parts, ", ") +
                      (at_s.empty() ? "" : "  (" + at_s + ")"));
    };
    float row_h = std::max(9.0f, (float)lh);
    int n = c.size, gw = 16 * n + n - 1;
    Json res = fur ? Json::object() : c.result();
    std::string cost = res.contains("levels") ? std::to_string(res["levels"].get<int>()) + " LEVEL" : "";
    float mid_w = std::max(width(f, 8, "->"), fur ? 14.0f : 0.0f), out_w = std::max(20.0f, width(f, 8, cost));
    float top_h = std::max(fur ? 37.0f : (float)gw, 35.0f), col_w = 152;
    if (chest) col_w = std::max(col_w, width(f, 8, "CHEST   (SHIFT+CLICK: TO THE BAG)"));
    if (b.trading) {
      col_w = std::max(col_w, width(f, 8, TRADE_HEAD));
      for (int k = 0; k < trade_n; k++) col_w = std::max(col_w, width(f, 8, trade_text(k)));
    }
    float col_h = (chest ? lh + 2 + 50 + 2 : 0) + (top ? top_h + 2 : 0) + lh + 2 + 67 + (b.trading ? 2 + lh + trade_n * (2 + row_h) : 0);
    Json rows = c.known();
    bool side = c.helper && top && !fur;
    int shown = side ? std::clamp((int)rows.size() - c.help_first, 0, 13) : 0;
    float side_w = side ? std::max(92.0f, width(f, 8, "YOU CAN MAKE")) : 0, side_h = side ? lh + 11.0f * shown : 0;
    float pw = col_w + (side ? 4 + side_w : 0) + 8, ph = std::max(col_h, side_h) + 8;
    float px = floorf((w - pw) / 2), py = floorf((h - ph) / 2), x = px + 4, y = py + 4;
    if (cv) flat(*cv, px, py, pw, ph, {0.07f, 0.06f, 0.08f, 0.9f}, rgba("#8a7a5a"), 1);
    // a slot: drawn, or the mouse button on it given to crafting.gd _press
    auto slot = [&](float sx, float sy, int s, std::vector<Slot>& slots, int i, const char* where, bool picked = false, const std::string& ghost = "") {
      if (cv) {
        slot_view(*cv, b, sx, sy, s, slots[i], picked);
        if (!ghost.empty() && slots[i].empty() && b.item(ghost)) picture(*cv, b.item(ghost)->icon().rgba.data(), 16, 16, sx, sy, 0.35f);
        return false;
      }
      if (!over(sx, sy, (float)s, (float)s) || (press != 1 && press != 2)) return false;
      c.click(where, slots, i, press, shift);
      return true;
    };
    if (chest) {
      if (cv) text(*cv, f, 8, x, y, gold(), "CHEST   (SHIFT+CLICK: TO THE BAG)");
      y += lh + 2;
      std::vector<Slot>& slots = b.world.chest(b.chest_at);
      for (int j = 0; j < 27; j++)
        if (slot(x + j % 9 * 17, y + j / 9 * 17, 16, slots, j, "chest")) return true;
      y += 50 + 2;
    }
    if (top) { // armour, the grid (or the furnace), the arrow, the result, "?" (3 apart)
      float tx = x;
      if (cv) slot_view(*cv, b, tx, y + floorf((top_h - 16) / 2), 16, b.armour, false);
      else if (over(tx, y + floorf((top_h - 16) / 2), 16, 16) && press == 1) return c._wear(), true;
      tx += 16 + 3;
      Crafting::Burn burn = fur && c.burn.count(c.furnace_at) ? c.burn.at(c.furnace_at) : Crafting::Burn{};
      if (!fur) {
        for (int i = 0; i < 9; i++)
          if (i % 3 < n && i / 3 < n && slot(tx + i % 3 * 17, y + i / 3 * 17, 16, c.grid, i, "grid", false, c.ghost[i])) return true;
        tx += gw + 3;
        if (cv) line(*cv, f, 8, tx, y + floorf((top_h - lh) / 2), mid_w, 0, gold(), "->");
      } else { // the furnace: input over fuel, a flame between; the smelt's progress under the arrow
        std::vector<Slot>& fs = c.furnace(c.furnace_at);
        if (slot(tx, y, 16, fs, 0, "furnace") || slot(tx, y + 21, 16, fs, 1, "furnace")) return true;
        if (cv) cv->fill(tx, y + 17, 16, 3, burn.left > 0 ? rgba("#ff9a3a") : glm::vec4(0.2f, 0.2f, 0.2f, 0.6f));
        tx += 16 + 3;
        float my = y + floorf((top_h - (lh + 4 + 2)) / 2);
        if (cv) {
          line(*cv, f, 8, tx, my, mid_w, 0, gold(), "->");
          cv->fill(tx, my + lh + 4, 14, 2, {0, 0, 0, 0.6f});
          cv->fill(tx, my + lh + 4, roundf(14 * burn.t / Crafting::SMELT_TIME), 2, WHITE);
        }
      }
      tx += mid_w + 3;
      float oy = y + floorf((top_h - (20 + 4 + lh)) / 2); // the result over its cost
      if (cv) {
        Slot s;
        bool short_ = false;
        if (fur) s = c.furnace(c.furnace_at)[2];
        else if (!res.empty()) {
          s.item = res["make"], s.n = res["n"];
          if (res.contains("wear")) s.wear = res["wear"].get<int>();
          short_ = res.contains("levels") && b.life.level() < res["levels"].get<int>();
        }
        slot_view(*cv, b, tx, oy, 20, s, false, short_ ? 0.4f : 1.0f);
        line(*cv, f, 8, tx, oy + 24, out_w, 0, rgba(short_ ? "#ff6a5a" : "#8aff5a"), cost);
      } else if (over(tx, oy, 20, 20) && press == 1) {
        if (fur) c.click("furnace", c.furnace(c.furnace_at), 2, 1, shift);
        else c.take(shift);
        return true;
      }
      tx += out_w + 3;
      if (!fur && button(cv, at, tx, y, width(f, 8, "?"), (float)lh, "?") && press == 1) {
        c.helper = !c.helper, c.help_first = 0, b._ui_dirty = true;
        return true;
      }
      y += top_h + 2;
    }
    if (cv) text(*cv, f, 8, x, y, gold(), "BAG");
    y += lh + 2;
    for (int k = 0; k < Sandbox::SLOTS; k++) { // the bag rows, then the hotbar row at the bottom
      int i = k < 27 ? 9 + k : k - 27;
      if (slot(x + k % 9 * 17, y + k / 9 * 17, 16, b.inv, i, "bag", i == b.sel)) return true;
    }
    if (b.trading) {
      float ty = y + 67 + 2;
      if (cv) text(*cv, f, 8, x, ty, gold(), TRADE_HEAD);
      ty += lh;
      for (int k = 0; k < trade_n; k++) {
        ty += 2;
        const Json& r = trade_rows[first + k];
        if (button(cv, at, x, ty, col_w, row_h, trade_text(k), false, !b.lacks(r).empty()) && press == 1) {
          b.cursor = first + k;
          b.craft(r);
          b._ui_dirty = true;
          return true;
        }
        ty += row_h;
      }
    }
    if (side) { // YOU CAN MAKE: 13 rows, the wheel scrolls them
      float sx = x + col_w + 4, sy = py + 4;
      if (cv) text(*cv, f, 8, sx, sy, gold(), "YOU CAN MAKE");
      sy += lh;
      for (int k = 0; k < shown; k++, sy += 11) {
        const Json& r = rows[c.help_first + k];
        std::string where = r.value("at", ""), t = Sandbox::nice(r["make"].get<std::string>()) + (r["n"].get<int>() > 1 ? " x" + std::to_string(r["n"].get<int>()) : "") +
                                                     (where == "workbench" ? "  (BENCH)" : where == "furnace" ? "  (FURNACE)" : "");
        if (!button(cv, at, sx, sy, side_w, 11, to_upper(t), true)) continue;
        if (press == 1) c.show_ghost(r);
        else if (press == 4 || press == 5) // crafting.gd _scroll
          c.help_first = std::clamp(c.help_first + (press == 5 ? 1 : -1), 0, std::max(0, (int)rows.size() - 13)), b._ui_dirty = true;
        return true;
      }
    }
  }
  if (g.pause_on && (cv || press == 1) && sandbox_pause(g, cv, at, w, h, act)) return true;
  if (!cv) return false;
  cv->fill(0, 0, (float)w, (float)h, {0.8f, 0.05f, 0.05f, b.life.flash}); // hurt
  if (b.life.dead && !(g.squad && g.squad->me_down)) { // KNOCKED OUT, and when you wake (downed: squad.h draws its own)
    cv->fill(0, 0, (float)w, (float)h, {0.35f, 0.02f, 0.02f, 0.7f});
    std::string sub = "BACK HOME IN " + std::to_string((int)ceilf(b.life._dead_t)) + "   (YOUR THINGS WAIT WHERE YOU FELL)";
    float big = (float)height(f, 16), y = floorf((h - (big + 4 + lh)) / 2);
    line(*cv, f, 16, 0, y, (float)w, 1, WHITE, "KNOCKED OUT", 3);
    line(*cv, f, 8, 0, y + big + 4, (float)w, 1, WHITE, sub, 3);
  }
  cv->fill(0, 0, (float)w, (float)h, {0, 0, 0.02f, b.life.dark}); // asleep
  if (b.open && !c.hand.empty() && b.item(c.hand.item)) { // the cursor stack at the mouse (crafting.gd follow), over everything
    picture(*cv, b.item(c.hand.item)->icon().rgba.data(), 16, 16, at.x - 8, at.y - 8);
    if (c.hand.n > 1) text(*cv, f, 8, at.x - 2, at.y - 1, WHITE, std::to_string(c.hand.n), 2);
  }
  return false;
}

// walking_sim_combat_core: the sandbox's hearts (10, scaled to the record's health), its hurt flash and KNOCKED OUT
static void arena_ui(const Game& g, Canvas& cv, int w, int h) {
  const Survival& life = g.arena->life;
  const bool tactical_hud = hud_ember_court(g);
  static const Json shapes = Lib::read("res://game/sandbox/items.json", Json::object())["shapes"];
  if (Failure::show_health(g.rec)) {
    if (!tactical_hud) {
      const int v = (int)ceilf(life.hp * 20.0f / std::max(1, life.max_hp));
      for (int i = 0; i < 10; i++) mark(cv, shapes["heart"], fill_of(v, i), "#e8403a", "#4a1616", false, 4.0f + i * 9, h - 12.0f);
    }
    cv.fill(0, 0, (float)w, (float)h, {0.8f, 0.05f, 0.05f, life.flash});
  }
  fx_ui(cv, silk(), (float)height(silk(), 8), w, h, life.fx, g.arena->fxbook, tactical_hud ? 64.0f : 3.0f);
  boss_bar(g, cv, silk(), (float)height(silk(), 8), g.arena->mobs);
  if (g.arena->melee) g.arena->melee->hud(g, cv.px, w, h); // third_person_melee_combat: stamina and guard
  if (g.pack && Ui::native_currency(g, "wallet") && g.pack->spec.value("hud", false)) { // the pack's "hud": the wallet top right
    std::string m = std::to_string(g.pack->count("money")) + " " + g.pack->called("money");
    text(cv, silk(), 8, w - 4.0f - width(silk(), 8, m), 3, WHITE, m, 2);
  }
  if (tactical_hud || !life.dead || (g.squad && g.squad->me_down)) return; // matches and squads draw their own knockout state
  Font* f = silk();
  cv.fill(0, 0, (float)w, (float)h, {0.35f, 0.02f, 0.02f, 0.7f});
  float big = (float)height(f, 16), y = floorf((h - (big + 4 + height(f, 8))) / 2);
  line(cv, f, 16, 0, y, (float)w, 1, WHITE, "KNOCKED OUT", 3);
  line(cv, f, 8, 0, y + big + 4, (float)w, 1, WHITE, "BACK AT THE START IN " + std::to_string((int)ceilf(life._dead_t)), 3);
}

// status effects, top left: each one's colour and seconds left; a harmful one tints the edge (the sandbox's and the arena's)
static void fx_ui(Canvas& cv, Font* f, float lh, int w, int h, const Effects& fx, const FxBook& book, float top) {
  if (fx.live.empty()) return;
  float ex = 3;
  for (auto& e : fx.live)
    if (const FxKind* k = book.kind(e.kind)) {
      std::string secs = std::to_string((int)ceil(e.left));
      cv.fill(ex, top + floorf((lh - 7) / 2.0f), 7, 7, rgba(k->tint)), text(cv, f, 8, ex + 9, top, WHITE, secs, 2), ex += 13 + width(f, 8, secs);
    }
  if (auto* e = fx.worst()) {
    glm::vec4 t = rgba(book.kind(e->kind)->tint, 0.4f);
    cv.fill(0, 0, (float)w, 2, t), cv.fill(0, h - 2.0f, (float)w, 2, t), cv.fill(0, 2, 2, h - 4.0f, t), cv.fill(w - 2.0f, 2, 2, h - 4.0f, t);
  }
}
// ---------- for ui_kit.cpp: the HUD's own boxes, Silkscreen text and pictures ----------
void hud_put_fill(uint8_t* px, int w, int h, float x, float y, float fw, float fh, glm::vec4 c) { Canvas cv{px, w, h}; cv.fill(x, y, fw, fh, c); }
void hud_put_text(uint8_t* px, int w, int h, int size, float x, float y, glm::vec4 c, const std::string& t, int outline) { Canvas cv{px, w, h}; text(cv, silk(), size, x, y, c, t, outline); }
void hud_put_rgba(uint8_t* px, int w, int h, const uint8_t* rgba, int pw, int ph, float x, float y, float alpha) { Canvas cv{px, w, h}; picture(cv, rgba, pw, ph, x, y, alpha); }
float hud_text_w(int size, const std::string& t) { return width(silk(), size, t); }
int hud_text_h(int size) { return height(silk(), size); }
static Font* named_hud_font(const std::string& font) {
  if (font == "system_arial_bold") {
    static Font* arial = []() -> Font* {
#ifdef _WIN32
      if (const char* windows = std::getenv("WINDIR"))
        return font_file((std::filesystem::path(windows) / "Fonts" / "arialbd.ttf").string());
#endif
      return nullptr;
    }();
    return arial ? arial : lib_font("russo");
  }
  if (font != "system_cjk") return lib_font(font);
  static Font* cjk = []() -> Font* {
#ifdef _WIN32
    if (const char* windows = std::getenv("WINDIR")) {
      const auto fonts = std::filesystem::path(windows) / "Fonts";
      if (auto* face = font_file((fonts / "YuGothB.ttc").string())) return face;
      return font_file((fonts / "msgothic.ttc").string());
    }
#else
    return font_file("/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc");
#endif
    return nullptr;
  }();
  return cjk;
}
std::string hud_pick_named_font(const std::string& preferred, const std::string& value) {
  auto covers = [&](Font* font) {
    if (!font) return false;
    const auto& glyphs = shape(font, 16, value).glyphs;
    return std::all_of(glyphs.begin(), glyphs.end(), [](const auto& glyph) { return glyph.first != 0; });
  };
  if (covers(named_hud_font(preferred))) return preferred;
  if (covers(named_hud_font("system_cjk"))) return "system_cjk";
  return preferred;
}
void hud_put_named_text(uint8_t* px, int w, int h, const std::string& font, int size, float x, float y,
                        glm::vec4 color, const std::string& value, int outline) {
  Canvas cv{px,w,h};
  text(cv,named_hud_font(font),size,x,y,color,value,outline,true);
}
float hud_named_text_w(const std::string& font,int size,const std::string& value) {
  return width(named_hud_font(font),size,value);
}
int hud_named_text_h(const std::string& font,int size) {
  auto* face=named_hud_font(font);
  return face ? height(face,size) : height(silk(),size);
}


// third_person_camera_and_aim (orbit.h): over the shoulder, a reticle in the middle (red over a creature; the block
// sandbox keeps its own crosshair); locked on, four ticks round the creature's chest.
static void orbit_ui(const Game& g, Canvas& cv, int w, int h) {
  const Orbit& o = *g.orbit;
  const glm::vec4 shade(0, 0, 0, 0.6f);
  if (o.blend > 0.5f && !g.box) {
    glm::vec4 c = aim_at(g).mob ? glm::vec4(1, 0.25f, 0.2f, 1) : glm::vec4(1);
    float mx = floorf(w / 2.0f), my = floorf(h / 2.0f);
    for (auto [x, y, fw, fh] : {std::array<float, 4>{mx - 6, my, 4, 1}, {mx + 3, my, 4, 1}, {mx, my - 6, 1, 4}, {mx, my + 3, 1, 4}, {mx, my, 1, 1}})
      cv.fill(x - 1, y - 1, fw + 2, fh + 2, shade), cv.fill(x, y, fw, fh, c);
  }
  glm::vec2 s;
  if (o.lock && o.screen(g, o.lock->p + glm::vec3(0, o.lock->k()["h"].get<float>() * 0.6f, 0), w, h, s)) {
    float x = floorf(s.x), y = floorf(s.y);
    for (auto [dx, dy, fw, fh] : {std::array<float, 4>{-7, -1, 3, 3}, {5, -1, 3, 3}, {-1, -7, 3, 3}, {-1, 5, 3, 3}})
      cv.fill(x + dx - 1, y + dy - 1, fw + 2, fh + 2, shade), cv.fill(x + dx, y + dy, fw, fh, glm::vec4(1, 0.85f, 0.2f, 1));
  }
}

// movement_stances_stamina (stance.h): the stamina bar while it is not full (red while winded); in the sandbox over the
// hunger pips, elsewhere bottom left under the hearts.
static void stance_ui(const Game& g, Canvas& cv, int w, int h) {
  const Stance& s = *g.stance;
  if (s.stamina >= s.max && !s.winded) return;
  float bw = 88, x = g.box ? floorf((w - 188.0f) / 2) + 188 - 90 : 4, y = g.box ? h - 58.0f : h - 4.0f;
  cv.fill(x - 1, y - 1, bw + 2, 4, {0, 0, 0, 0.75f});
  cv.fill(x, y, roundf(bw * (float)(s.stamina / std::max(1.0, s.max))), 2, rgba(s.winded ? "#d84030" : "#e8d84a"));
}

// cursor_world_picking (cursor.cpp draws; this lends it the HUD's fill and the small outlined text)
static void cursor_ui(const Game& g, Canvas& cv) {
  Cursor::Fill fill = [&](float x, float y, float w, float h, glm::vec4 c) { cv.fill(x, y, w, h, c); };
  Cursor::Text say = [&](float x, float y, glm::vec4 c, const std::string& t) { text(cv, silk(), 8, x, y, c, t, 2); };
  if (g.build) Build::hud(g, fill, say); // grid_build_mode: the ghost's outline, the tool line (under the pointer)
  Cursor::draw(g, fill, say);
}
