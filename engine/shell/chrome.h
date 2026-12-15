#pragma once
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace chrome {
inline ImU32 canvas = IM_COL32(10, 7, 13, 255);
inline ImU32 panel = IM_COL32(14, 8, 17, 255);
inline ImU32 inset = IM_COL32(10, 6, 14, 255);
inline ImU32 raised = IM_COL32(39, 16, 42, 255);
inline ImU32 edge = IM_COL32(112, 39, 85, 255);
inline ImU32 shadow = IM_COL32(8, 4, 10, 255);
inline ImU32 text = IM_COL32(255, 244, 252, 255);
inline ImU32 muted = IM_COL32(202, 178, 199, 255);
inline ImU32 rail = IM_COL32(188, 57, 129, 255);
inline ImU32 accent = IM_COL32(255, 132, 202, 255);
inline ImU32 accent_surface = IM_COL32(67, 19, 53, 255);
inline ImU32 hover_surface = IM_COL32(96, 25, 70, 255);
inline ImU32 active_surface = IM_COL32(122, 31, 84, 255);
inline ImU32 ready = IM_COL32(199, 234, 121, 255);
inline ImU32 warning = IM_COL32(248, 193, 89, 255);
inline ImU32 danger = IM_COL32(255, 151, 155, 255);
// Theme extras: the tint over button.png behind a text box, and the words on button.png / active.png / header.png.
inline ImU32 field_tint = IM_COL32(245, 175, 217, 255);
inline ImU32 button_text = IM_COL32(255, 244, 252, 255);
// The style numbers a theme may set ("style" in theme.json).
inline float window_rounding = 3, child_rounding = 2, popup_rounding = 5, frame_rounding = 5, tab_rounding = 6,
             scrollbar_rounding = 5, grab_rounding = 4, frame_border = 1, window_border = 1;
// frame.png's corner cut in texture pixels: 52 for art with deep corner facets, 24 for art whose corners sit inside the
// 24 px rail band (then corners and rails are drawn at one scale, so their lines meet).
inline float frame_corner = 52;
// theme.json keys -> the values above (main.cpp's theme loader fills them; a missing key keeps jelly's value).
struct ColourSlot { const char* key; ImU32* value; };
inline const ColourSlot palette[] = {
    {"canvas", &canvas}, {"panel", &panel}, {"inset", &inset}, {"raised", &raised}, {"edge", &edge}, {"shadow", &shadow},
    {"text", &text}, {"muted", &muted}, {"rail", &rail}, {"accent", &accent}, {"accent_surface", &accent_surface},
    {"hover_surface", &hover_surface}, {"active_surface", &active_surface}, {"ready", &ready}, {"warning", &warning},
    {"danger", &danger}, {"field_tint", &field_tint}, {"button_text", &button_text}};
struct NumberSlot { const char* key; float* value; };
inline const NumberSlot style_numbers[] = {
    {"window_rounding", &window_rounding}, {"child_rounding", &child_rounding}, {"popup_rounding", &popup_rounding},
    {"frame_rounding", &frame_rounding}, {"tab_rounding", &tab_rounding}, {"scrollbar_rounding", &scrollbar_rounding},
    {"grab_rounding", &grab_rounding}, {"frame_border", &frame_border}, {"window_border", &window_border},
    {"frame_corner", &frame_corner}};

inline ImU32 alpha(ImU32 colour, int a) { return (colour & ~IM_COL32_A_MASK) | (ImU32)a << IM_COL32_A_SHIFT; }

inline void repair_wrench(ImDrawList* dl, ImVec2 center, float size, ImU32 background) {
  const float swing = float(ImGui::GetTime() * 2.4);
  const float angle = -0.85f + 0.42f * cosf(swing * 4);
  const ImVec2 axis{cosf(angle), sinf(angle)};
  auto along = [&](float t) { return ImVec2(center.x + size * axis.x * t, center.y + size * axis.y * t); };
  dl->AddLine(along(-0.55f), along(0.32f), warning, size * 0.23f);
  dl->AddCircleFilled(along(-0.52f), size * 0.13f, warning);
  dl->AddCircleFilled(along(0.34f), size * 0.30f, warning);
  dl->AddCircleFilled(along(0.57f), size * 0.19f, background);
}

inline ImVec4 color(ImU32 value) { return ImGui::ColorConvertU32ToFloat4(value); }

inline void apply() {
  ImGuiStyle& s = ImGui::GetStyle();
  s.WindowPadding = {14, 12};
  s.FramePadding = {10, 5};
  s.ItemSpacing = {8, 7};
  s.ItemInnerSpacing = {7, 5};
  s.CellPadding = {8, 5};
  s.WindowRounding = window_rounding;
  s.ChildRounding = child_rounding;
  s.PopupRounding = popup_rounding;
  s.FrameRounding = frame_rounding;
  s.TabRounding = tab_rounding;
  s.ScrollbarRounding = scrollbar_rounding;
  s.GrabRounding = grab_rounding;
  s.FrameBorderSize = frame_border;
  s.WindowBorderSize = window_border;
  s.DockingSeparatorSize = 5;
  s.ScrollbarSize = 11;
  s.SeparatorTextBorderSize = 1;
  s.SeparatorTextPadding = {0, 8};
  auto set = [&](ImGuiCol slot, ImU32 value) { s.Colors[slot] = color(value); };
  set(ImGuiCol_Text, text);
  set(ImGuiCol_TextDisabled, muted);
  set(ImGuiCol_WindowBg, panel);
  set(ImGuiCol_ChildBg, inset);
  set(ImGuiCol_PopupBg, panel);
  set(ImGuiCol_Border, edge);
  set(ImGuiCol_BorderShadow, shadow);
  set(ImGuiCol_FrameBg, inset);
  set(ImGuiCol_FrameBgHovered, raised);
  set(ImGuiCol_FrameBgActive, accent_surface);
  set(ImGuiCol_TitleBg, inset);
  set(ImGuiCol_TitleBgActive, raised);
  set(ImGuiCol_TitleBgCollapsed, inset);
  set(ImGuiCol_MenuBarBg, panel);
  set(ImGuiCol_ScrollbarBg, inset);
  set(ImGuiCol_ScrollbarGrab, rail);
  set(ImGuiCol_ScrollbarGrabHovered, accent);
  set(ImGuiCol_ScrollbarGrabActive, accent);
  set(ImGuiCol_CheckMark, accent);
  set(ImGuiCol_SliderGrab, accent);
  set(ImGuiCol_SliderGrabActive, accent);
  set(ImGuiCol_Button, raised);
  set(ImGuiCol_ButtonHovered, hover_surface);
  set(ImGuiCol_ButtonActive, active_surface);
  set(ImGuiCol_Header, raised);
  set(ImGuiCol_HeaderHovered, hover_surface);
  set(ImGuiCol_HeaderActive, accent_surface);
  set(ImGuiCol_Separator, edge);
  set(ImGuiCol_SeparatorHovered, muted);
  set(ImGuiCol_SeparatorActive, accent);
  set(ImGuiCol_ResizeGrip, edge);
  set(ImGuiCol_ResizeGripHovered, muted);
  set(ImGuiCol_ResizeGripActive, accent);
  set(ImGuiCol_Tab, raised);
  set(ImGuiCol_TabHovered, hover_surface);
  set(ImGuiCol_TabSelected, active_surface);
  set(ImGuiCol_TabSelectedOverline, accent);
  set(ImGuiCol_TabDimmed, inset);
  set(ImGuiCol_TabDimmedSelected, accent_surface);
  set(ImGuiCol_TabDimmedSelectedOverline, muted);
  set(ImGuiCol_DockingPreview, accent_surface);
  set(ImGuiCol_DockingEmptyBg, canvas);
  set(ImGuiCol_TableHeaderBg, raised);
  set(ImGuiCol_TableBorderStrong, edge);
  set(ImGuiCol_TableBorderLight, raised);
  set(ImGuiCol_TableRowBgAlt, panel);
  set(ImGuiCol_InputTextCursor, accent);
  set(ImGuiCol_TextSelectedBg, accent_surface);
  set(ImGuiCol_NavCursor, accent);
  set(ImGuiCol_NavWindowingHighlight, accent);
  set(ImGuiCol_DragDropTarget, ready);
  set(ImGuiCol_ModalWindowDimBg, alpha(shadow, 190));
}

enum class Glyph { None, Pick, Cycle, Person, Eye };

struct Art {
  ImTextureID bezel = ImTextureID_Invalid;
  ImTextureID button = ImTextureID_Invalid;
  ImTextureID active = ImTextureID_Invalid;
  ImTextureID header = ImTextureID_Invalid;
  ImTextureID icons[5]{};
};
inline Art art;

inline void bezel(ImDrawList* dl, ImVec2 low, ImVec2 high, ImVec2 inside_low, ImVec2 inside_high,
                  ImU32 tint = IM_COL32_WHITE) {
  if (art.bezel == ImTextureID_Invalid) {
    dl->AddRect(low, high, edge, 3);
    return;
  }
  // The corner cuts keep the frame's corner facets out of the stretchable rails.
  const float u[] = {0, frame_corner / 960.f, 1 - frame_corner / 960.f, 1};
  const float v[] = {0, frame_corner / 540.f, 1 - frame_corner / 540.f, 1};
  const float x[] = {low.x, inside_low.x, inside_high.x, high.x};
  const float y[] = {low.y, inside_low.y, inside_high.y, high.y};
  for (int row = 0; row < 3; ++row) {
    for (int col = 0; col < 3; ++col) {
      if (row == 1 && col == 1) continue;
      ImVec2 uv0{u[col], v[row]}, uv1{u[col + 1], v[row + 1]};
      // Sample the solid rail separately from the deeper corner facets.
      if (col == 1 && row == 0) uv1.y = 24 / 540.f;
      if (col == 1 && row == 2) uv0.y = 1 - 24 / 540.f;
      if (row == 1 && col == 0) uv1.x = 24 / 960.f;
      if (row == 1 && col == 2) uv0.x = 1 - 24 / 960.f;
      dl->AddImage(art.bezel, {x[col], y[row]}, {x[col + 1], y[row + 1]}, uv0, uv1, tint);
    }
  }
}

inline void corner_facets(ImDrawList* draw, ImVec2 lo, ImVec2 hi, float size) {
  if (art.bezel == ImTextureID_Invalid || frame_corner <= 24) return; // corners inside the rail band have no wider facets
  for (int row = 0; row < 2; ++row) {
    for (int col = 0; col < 2; ++col) {
      const float x = col == 0 ? lo.x : hi.x - size;
      const float y = row == 0 ? lo.y : hi.y - size;
      const float w = frame_corner / 960.f, h = frame_corner / 540.f;
      draw->AddImage(art.bezel, {x, y}, {x + size, y + size},
                     {col == 0 ? 0.f : 1 - w, row == 0 ? 0.f : 1 - h},
                     {col == 0 ? w : 1.f, row == 0 ? h : 1.f});
    }
  }
}

inline void window_bezel(float thickness = 7.f, float facets = 0) {
  const ImVec2 lo = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
  if (size.x < thickness * 2 || size.y < thickness * 2) return;
  const ImVec2 hi{lo.x + size.x, lo.y + size.y};
  auto* draw = ImGui::GetWindowDrawList();
  auto* viewport = ImGui::GetWindowViewport();
  draw->PushClipRect(viewport->Pos, {viewport->Pos.x + viewport->Size.x, viewport->Pos.y + viewport->Size.y}, false);
  bezel(draw, lo, hi, {lo.x + thickness, lo.y + thickness}, {hi.x - thickness, hi.y - thickness});
  if (facets > 0) corner_facets(draw, lo, hi, facets);
  draw->PopClipRect();
}

inline ImDrawCallback own_filter = nullptr;
struct OwnFilter {
  ImDrawList* draw;
  explicit OwnFilter(ImDrawList* d) : draw(d) { if (own_filter) draw->AddCallback(own_filter, nullptr); }
  ~OwnFilter() { if (own_filter) draw->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerLinear, nullptr); }
};

inline ImVec2 snap(ImVec2 p) {
  const float s = ImGui::GetIO().DisplayFramebufferScale.x;
  return {std::round(p.x * s) / s, std::round(p.y * s) / s};
}

inline bool icon(ImDrawList* dl, Glyph glyph, ImVec2 center, float size, ImU32 tint = IM_COL32_WHITE) {
  const auto texture = art.icons[static_cast<int>(glyph)];
  if (texture == ImTextureID_Invalid) return false;
  const float half = size / 2;
  const OwnFilter filter(dl);
  const ImVec2 lo = snap({center.x - half, center.y - half});
  dl->AddImage(texture, lo, {lo.x + size, lo.y + size}, {0, 0}, {1, 1}, tint);
  return true;
}

inline void strip(ImDrawList* draw, ImTextureID texture, ImVec2 lo, ImVec2 hi, ImU32 tint) {
  const float cap = std::min((hi.x - lo.x) * .5f, (hi.y - lo.y) * .70f);
  const float x[] = {lo.x, lo.x + cap, hi.x - cap, hi.x};
  constexpr float u[] = {0, 50 / 360.f, 1 - 50 / 360.f, 1};
  const OwnFilter filter(draw);
  for (int i = 0; i < 3; ++i)
    draw->AddImage(texture, {x[i], lo.y}, {x[i + 1], hi.y}, {u[i], 0}, {u[i + 1], 1}, tint);
}

inline void button_surface(ImDrawList* draw, ImVec2 lo, ImVec2 hi, ImU32 tint) {
  strip(draw, art.button, lo, hi, tint);
}

inline void header_surface(ImDrawList* draw, ImVec2 lo, ImVec2 hi) {
  const auto texture = art.header != ImTextureID_Invalid ? art.header : art.button;
  if (texture != ImTextureID_Invalid) strip(draw, texture, lo, hi, IM_COL32_WHITE);
}

inline void modal_title(const char* title, bool with_eye = false) {
  if (art.header == ImTextureID_Invalid) return;
  auto* draw = ImGui::GetWindowDrawList();
  const auto pos = ImGui::GetWindowPos();
  const float band = 8; // modal()'s window_bezel thickness: the strip sits inside it
  const ImVec2 lo{pos.x + band, pos.y + band};
  const ImVec2 hi{pos.x + ImGui::GetWindowWidth() - band, pos.y + band + ImGui::GetFrameHeight() - 4};
  const float y = (lo.y + hi.y) / 2;
  draw->PushClipRect(lo, hi, false);
  draw->AddRectFilled(lo, hi, panel);
  header_surface(draw, lo, hi);
  if (with_eye) icon(draw, Glyph::Eye, {lo.x + 24, y}, 32);
  const float font_size = ImGui::GetFontSize() * 1.16f;
  draw->AddText(ImGui::GetFont(), font_size, {lo.x + (with_eye ? 46 : 12), y - font_size / 2}, button_text, title);
  draw->PopClipRect();
}

inline bool modal(const char* title, ImGuiWindowFlags flags) {
  ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10, 10));
  const bool open = ImGui::BeginPopupModal(title, nullptr, flags);
  if (open) {
    window_bezel(8, 24); // modal_title's band
    modal_title(title, true);
  }
  ImGui::PopStyleVar();
  return open;
}

inline bool tab(const char* label) {
  if (!ImGui::BeginTabItem(label)) return false;
  if (art.active != ImTextureID_Invalid && ImGui::IsItemVisible()) {
    const ImVec2 lo = ImGui::GetItemRectMin(), hi = ImGui::GetItemRectMax();
    auto* draw = ImGui::GetWindowDrawList();
    strip(draw, art.active, lo, hi, IM_COL32_WHITE);
    const auto caption = ImGui::CalcTextSize(label);
    draw->AddText({lo.x + (hi.x - lo.x - caption.x) / 2, lo.y + (hi.y - lo.y - caption.y) / 2}, button_text, label);
    if (ImGui::IsItemFocused()) draw->AddRect(lo, hi, accent, 4);
  }
  return true;
}

template<class Draw>
inline bool field(Draw draw_widget, float width = 0) {
  if (art.button == ImTextureID_Invalid) return draw_widget();
  const ImVec2 lo = ImGui::GetCursorScreenPos();
  const ImVec2 hi{lo.x + (width > 0 ? width : ImGui::CalcItemWidth()), lo.y + ImGui::GetFrameHeight()};
  button_surface(ImGui::GetWindowDrawList(), lo, hi, alpha(field_tint, 223));
  ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_BorderShadow, IM_COL32(0, 0, 0, 0)); // else an offset dark outline sits beside the art
  ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, alpha(rail, 60));
  ImGui::PushStyleColor(ImGuiCol_FrameBgActive, alpha(rail, 83));
  ImGui::PushStyleColor(ImGuiCol_Text, button_text);
  // hints: the panel's muted ink when buttons share the panel's text colour, else a faded button ink (light on dark art)
  ImGui::PushStyleColor(ImGuiCol_TextDisabled, button_text == text ? muted : alpha(button_text, 165));
  const bool changed = draw_widget();
  ImGui::PopStyleColor(7);
  return changed;
}

inline bool combo(const char* label, const char* preview, ImGuiComboFlags flags = 0) {
  const float width = (flags & ImGuiComboFlags_NoPreview) ? ImGui::GetFrameHeight() : ImGui::CalcItemWidth();
  if (art.button == ImTextureID_Invalid) return ImGui::BeginCombo(label, preview, flags);
  ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 0)); // the art is the arrow's surface
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, alpha(rail, 100));
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, alpha(rail, 120));
  const bool bare = flags & ImGuiComboFlags_NoPreview;
  auto* draw = ImGui::GetWindowDrawList();
  const ImVec2 lo = ImGui::GetCursorScreenPos();
  const bool open = field([&] {
    if (bare) ImGui::PushStyleColor(ImGuiCol_Text, 0u);
    const bool o = ImGui::BeginCombo(label, preview, flags);
    if (bare) ImGui::PopStyleColor();
    return o;
  }, width);
  ImGui::PopStyleColor(3);
  if (bare) {
    const float cx = std::floor(lo.x + width / 2) + .5f, cy = std::floor(lo.y + width / 2) + .5f, r = std::floor(width * .19f);
    const ImVec2 points[] = {{cx - r, cy - r / 2}, {cx, cy + r / 2}, {cx + r, cy - r / 2}};
    draw->AddPolyline(points, 3, text, 2.f);
  }
  return open;
}

inline bool button(const char* label, ImVec2 size = {}, bool primary = false) {
  if (art.button == ImTextureID_Invalid) return ImGui::Button(label, size);
  const auto& style = ImGui::GetStyle();
  const char* label_end = std::strstr(label, "##");
  const ImVec2 text_size = ImGui::CalcTextSize(label, label_end);
  const ImVec2 lo = ImGui::GetCursorScreenPos();
  const ImVec2 available = ImGui::GetContentRegionAvail();
  auto extent = [](float value, float natural, float room) {
    return value > 0 ? value : value < 0 ? std::max(4.f, room + value) : natural;
  };
  const ImVec2 hi{lo.x + extent(size.x, text_size.x + 2 * style.FramePadding.x, available.x),
                  lo.y + extent(size.y, text_size.y + 2 * style.FramePadding.y, available.y)};
  const auto texture = primary && art.active != ImTextureID_Invalid ? art.active : art.button;
  auto* draw = ImGui::GetWindowDrawList();
  strip(draw, texture, lo, hi, ImGui::GetColorU32(IM_COL32_WHITE));
  ImVec4 ink_colour = ImGui::GetStyleColorVec4(ImGuiCol_Text); // the theme's text becomes the button's own ink
  if (ImGui::ColorConvertFloat4ToU32(ink_colour) == text) ink_colour = color(button_text);
  const ImU32 ink = ImGui::GetColorU32(ink_colour);
  ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_BorderShadow, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, alpha(rail, 85));
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, alpha(rail, 120));
  ImGui::PushStyleColor(ImGuiCol_Text, 0u);
  const bool clicked = ImGui::Button(label, size);
  ImGui::PopStyleColor(6);
  if (text_size.x > 0 && ImGui::IsItemVisible()) {
    const ImVec2 min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
    const float slack = max.x - min.x - 2 * style.FramePadding.x - text_size.x;
    const float x = min.x + style.FramePadding.x + std::max(0.f, slack * style.ButtonTextAlign.x);
    const float y = std::floor((min.y + max.y - text_size.y) / 2 - 1.f);
    const ImVec4 clip{min.x, min.y, max.x, max.y};
    draw->AddText(ImGui::GetFont(), ImGui::GetFontSize(), {x, y}, ink, label, label_end, 0, &clip);
  }
  return clicked;
}

// ImGui::SmallButton's size (no vertical padding, on the text baseline) on the theme's button art.
inline bool small_button(const char* label) {
  ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {ImGui::GetStyle().FramePadding.x, 0});
  const bool clicked = button(label);
  ImGui::PopStyleVar();
  return clicked;
}

inline bool wrapped_choice(const char* label, bool selected = false) {
  const ImVec2 pos = ImGui::GetCursorScreenPos();
  const float width = std::max(1.f, ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x);
  const float height = ImGui::CalcTextSize(label, nullptr, false, width).y;
  ImGui::PushID(label);
  const bool clicked = ImGui::Selectable("##choice", selected, ImGuiSelectableFlags_None, {0, height});
  ImGui::PopID();
  if (ImGui::IsItemVisible())
    ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(), ImGui::GetFontSize(), pos,
                                       ImGui::GetColorU32(ImGuiCol_Text), label, nullptr, width);
  return clicked;
}

inline void action_icon(Glyph glyph, ImVec2 center, float size) {
  auto* dl = ImGui::GetWindowDrawList();
  if (icon(dl, glyph, center, size, ImGui::GetColorU32(IM_COL32_WHITE))) return;
  const ImU32 ink = ImGui::GetColorU32(ImGuiCol_Text);
  const float x = center.x, y = center.y;
  if (glyph == Glyph::Pick) {
    dl->AddLine({x-4,y+5},{x+3,y-4},ink,2);
    dl->AddTriangleFilled({x-6,y-4},{x+1,y-5},{x+6,y+2},ink);
  } else if (glyph == Glyph::Cycle) {
    dl->PathArcTo(center, 5, -.5f, 4.35f, 12);
    dl->PathStroke(ink, 0, 1.8f);
    dl->AddTriangleFilled({x+5,y-5},{x+1,y-4},{x+5,y-1},ink);
  } else if (glyph == Glyph::Person) {
    dl->AddCircleFilled({x, y - 3}, 3.2f, ink);
    dl->AddRectFilled({x - 6, y + 1}, {x + 6, y + 6}, ink, 3, ImDrawFlags_RoundCornersTop);
  }
}

inline bool action(const char* label, ImVec2 size = {}, Glyph glyph = Glyph::None) {
  ImGui::PushStyleColor(ImGuiCol_Text, text);
  ImGui::PushStyleColor(ImGuiCol_Button, accent_surface);
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered, hover_surface);
  ImGui::PushStyleColor(ImGuiCol_ButtonActive, active_surface);
  constexpr float icon_size = 64 / 3.f, gap = 4;
  const float text_width = ImGui::CalcTextSize(label).x;
  const float group_left = (size.x - text_width - icon_size - gap) / 2;
  if (glyph != Glyph::None) {
    const float padding = ImGui::GetStyle().FramePadding.x;
    const float slack = std::max(1.f, size.x - 2 * padding - text_width);
    const float alignment = std::clamp((group_left + icon_size + gap - padding) / slack, 0.f, 1.f);
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, {alignment, 0.5f});
  }
  bool pressed = button(label, size, true);
  if (glyph != Glyph::None) {
    ImGui::PopStyleVar();
    const auto min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
    if (ImGui::IsItemVisible())
      action_icon(glyph, {min.x + group_left + icon_size / 2, (min.y + max.y) / 2}, icon_size);
  }
  ImGui::PopStyleColor(4);
  return pressed;
}

inline bool icon_button(const char* id, ImVec2 size, Glyph glyph, bool primary = true) {
  const bool pressed = button(id, size, primary);
  if (ImGui::IsItemVisible()) {
    const auto min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
    action_icon(glyph, {(min.x + max.x) / 2, (min.y + max.y) / 2}, std::min(19.f, size.y - 5));
  }
  return pressed;
}
}
