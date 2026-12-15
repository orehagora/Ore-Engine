#pragma once
// The bits of Godot the prompt library's results depend on: its strings (code points, its own case tables), its JSON
// (every number read is a float; written with sorted keys and its float format), Color maths, String.hash(),
// snappedf, Array.sort_custom and the date string.
#include <cstdint>
#include <functional>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using Json = nlohmann::ordered_json; // keeps insertion order, as a GDScript Dictionary does

std::u32string u32(const std::string& s);
std::string u8(const std::u32string& s);
char32_t gd_lower(char32_t c);
char32_t gd_upper(char32_t c);
std::string to_lower(const std::string& s);
std::string to_upper(const std::string& s);
size_t ulen(const std::string& s);                      // code points
std::string left(const std::string& s, size_t n);       // first n code points
std::vector<std::string> split(const std::string& s, const std::string& sep); // allow_empty = false
std::string join(const std::vector<std::string>& v, const std::string& sep);
bool contains(const std::string& s, const std::string& what);
bool begins_with(const std::string& s, const std::string& what);
std::string trim_suffix(const std::string& s, const std::string& suffix);
std::string replace_all(std::string s, const std::string& from, const std::string& to);
std::string strip_edges(const std::string& s);
bool is_valid_hex_number(const std::string& s);

Json json_parse(const std::string& text); // null when it is not JSON; integers come back as floats
void json_floats(Json& j);               // every integer made a float, as Godot reads JSON
std::string json_text(const Json& j, const std::string& indent = ""); // JSON.stringify(j, indent) (sort_keys)
bool json_has(const Json& d, const std::string& k);  // Dictionary.has (false for a non-dictionary)
Json json_get(const Json& d, const std::string& k, const Json& fallback = Json()); // Dictionary.get
bool json_in(const Json& v, const Json& arr);        // `v in arr` (an array; ints equal floats)
bool json_eq(const Json& a, const Json& b);          // GDScript ==, ints equal floats
std::string read_text(const std::string& path);
bool write_atomic(const std::string& path, const std::string& text); // temp file + rename

struct GdColor { float r, g, b, a; };
GdColor color_html(const std::string& hex); // Color("#rrggbb")
std::string to_html(const GdColor& c);      // Color.to_html(false)
GdColor srgb_to_linear(const GdColor& c);
GdColor linear_to_srgb(const GdColor& c);
GdColor from_hsv(float h, float s, float v);

uint32_t gd_hash(const std::string& s); // String.hash(): djb2 over code points
double snappedf(double v, double step);
int64_t posmod(int64_t a, int64_t b);
std::string datetime_now(); // Time.get_datetime_string_from_system()

// Godot's Array.sort_custom (SortArray: introsort, then insertion sort). Not stable: the same order needs the same sort.
template <class T, class Less> void godot_sort(std::vector<T>& a, Less less) {
  auto median = [&](const T& x, const T& y, const T& z) -> const T& {
    if (less(x, y)) return less(y, z) ? y : less(x, z) ? z : x;
    return less(x, z) ? x : less(y, z) ? z : y;
  };
  auto partition = [&](int64_t first, int64_t last, T pivot) {
    for (;;) {
      while (less(a[first], pivot)) first++;
      last--;
      while (less(pivot, a[last])) last--;
      if (!(first < last)) return first;
      std::swap(a[first], a[last]);
      first++;
    }
  };
  std::function<void(int64_t, int64_t, int64_t)> intro = [&](int64_t first, int64_t last, int64_t depth) {
    while (last - first > 16) {
      if (depth-- == 0) { std::sort(a.begin() + first, a.begin() + last, less); return; } // shortcut: heap sort in Godot, never reached at our sizes
      int64_t cut = partition(first, last, median(a[first], a[first + (last - first) / 2], a[last - 1]));
      intro(cut, last, depth);
      last = cut;
    }
  };
  auto unguarded = [&](int64_t last, T v) {
    for (int64_t next = last - 1; less(v, a[next]); next--) a[last] = a[next], last = next;
    a[last] = v;
  };
  auto insertion = [&](int64_t first, int64_t last) {
    for (int64_t i = first + 1; i < last; i++) {
      T v = a[i];
      if (less(v, a[first])) {
        for (int64_t k = i; k > first; k--) a[k] = a[k - 1];
        a[first] = v;
      } else unguarded(i, v);
    }
  };
  int64_t n = (int64_t)a.size();
  if (n == 0) return;
  int64_t log = 0;
  for (int64_t k = n; k != 1; k >>= 1) log++;
  intro(0, n, log * 2);
  if (n > 16) {
    insertion(0, 16);
    for (int64_t i = 16; i < n; i++) unguarded(i, a[i]);
  } else insertion(0, n);
}
