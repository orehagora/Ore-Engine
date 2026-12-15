#include "gd.h"
#include "godot_case.h"
#include "log.h"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <charconv>
#include <ctime>
#include <fstream>

std::u32string u32(const std::string& s) {
  std::u32string out;
  for (size_t i = 0; i < s.size();) {
    unsigned char c = s[i];
    int n = c < 0x80 ? 1 : c >> 5 == 6 ? 2 : c >> 4 == 14 ? 3 : c >> 3 == 30 ? 4 : 0;
    if (!n || i + n > s.size()) { out += 0xFFFD, i++; continue; }
    char32_t cp = n == 1 ? c : c & (0x7F >> n);
    for (int k = 1; k < n; k++) cp = (cp << 6) | (s[i + k] & 0x3F);
    out += cp, i += n;
  }
  return out;
}

std::string u8(const std::u32string& s) {
  std::string out;
  for (char32_t c : s) {
    if (c < 0x80) out += (char)c;
    else if (c < 0x800) out += (char)(0xC0 | c >> 6), out += (char)(0x80 | (c & 0x3F));
    else if (c < 0x10000) out += (char)(0xE0 | c >> 12), out += (char)(0x80 | (c >> 6 & 0x3F)), out += (char)(0x80 | (c & 0x3F));
    else out += (char)(0xF0 | c >> 18), out += (char)(0x80 | (c >> 12 & 0x3F)), out += (char)(0x80 | (c >> 6 & 0x3F)), out += (char)(0x80 | (c & 0x3F));
  }
  return out;
}

template <size_t N> static char32_t table(const uint32_t (&t)[N][2], char32_t c) {
  auto it = std::lower_bound(std::begin(t), std::end(t), c, [](const uint32_t* p, char32_t v) { return p[0] < v; });
  return it != std::end(t) && (*it)[0] == c ? (*it)[1] : c;
}
char32_t gd_lower(char32_t c) { return c >= 'A' && c <= 'Z' ? c + 32 : c < 128 ? c : table(kGodotLower, c); }
char32_t gd_upper(char32_t c) { return c >= 'a' && c <= 'z' ? c - 32 : c < 128 ? c : table(kGodotUpper, c); }

std::string to_lower(const std::string& s) {
  std::u32string u = u32(s);
  for (auto& c : u) c = gd_lower(c);
  return u8(u);
}
std::string to_upper(const std::string& s) {
  std::u32string u = u32(s);
  for (auto& c : u) c = gd_upper(c);
  return u8(u);
}

size_t ulen(const std::string& s) {
  size_t n = 0;
  for (unsigned char c : s) n += (c & 0xC0) != 0x80;
  return n;
}

std::string left(const std::string& s, size_t n) {
  std::u32string u = u32(s);
  return u.size() <= n ? s : u8(u.substr(0, n));
}

std::vector<std::string> split(const std::string& s, const std::string& sep) {
  std::vector<std::string> out;
  for (size_t a = 0;;) {
    size_t b = s.find(sep, a);
    std::string piece = s.substr(a, b == std::string::npos ? std::string::npos : b - a);
    if (!piece.empty()) out.push_back(piece);
    if (b == std::string::npos) return out;
    a = b + sep.size();
  }
}

std::string join(const std::vector<std::string>& v, const std::string& sep) {
  std::string out;
  for (size_t i = 0; i < v.size(); i++) out += (i ? sep : "") + v[i];
  return out;
}

bool contains(const std::string& s, const std::string& what) { return s.find(what) != std::string::npos; }
bool begins_with(const std::string& s, const std::string& what) { return s.rfind(what, 0) == 0; }
std::string trim_suffix(const std::string& s, const std::string& x) {
  return s.size() >= x.size() && s.compare(s.size() - x.size(), x.size(), x) == 0 ? s.substr(0, s.size() - x.size()) : s;
}
std::string replace_all(std::string s, const std::string& from, const std::string& to) {
  for (size_t at = 0; (at = s.find(from, at)) != std::string::npos; at += to.size()) s.replace(at, from.size(), to);
  return s;
}
std::string strip_edges(const std::string& s) { // Godot: every character up to 32 is an edge
  size_t a = 0, b = s.size();
  while (a < b && (unsigned char)s[a] <= 32) a++;
  while (b > a && (unsigned char)s[b - 1] <= 32) b--;
  return s.substr(a, b - a);
}
bool is_valid_hex_number(const std::string& s) { // String.is_valid_hex_number(false): an optional sign, then hex digits
  if (s.empty()) return false;
  size_t from = s.size() != 1 && (s[0] == '+' || s[0] == '-') ? 1 : 0;
  for (size_t i = from; i < s.size(); i++)
    if (!isxdigit((unsigned char)s[i])) return false;
  return true;
}

void json_floats(Json& j) {
  if (j.is_number_integer()) j = (double)j.get<int64_t>();
  else if (j.is_number_unsigned()) j = (double)j.get<uint64_t>();
  else if (j.is_structured())
    for (auto& v : j) json_floats(v);
}

Json json_parse(const std::string& text) {
  Json j = Json::parse(text, nullptr, false);
  if (j.is_discarded()) return Json();
  json_floats(j);
  return j;
}

static std::string num(double v) { // JSON.stringify of a float
  if (v == 0) return "0.0";
  if (std::isnan(v)) return "nan";
  if (std::isinf(v)) return v < 0 ? "-inf" : "inf";
  int decimals = std::max(1, 14 - (int)std::floor(std::log10(std::fabs(v))));
  char buf[400];
  std::string s(buf, std::to_chars(buf, buf + sizeof buf, v, std::chars_format::fixed, std::min(decimals, 32)).ptr); // printf's "%.*f", faster
  if (s.find('.') != std::string::npos) {
    while (s.back() == '0') s.pop_back();
    if (s.back() == '.') s.pop_back();
  }
  return s.find('.') == std::string::npos ? s + ".0" : s;
}

static void quote(std::string& out, const std::string& s) { // String.json_escape
  out += '"';
  for (char c : s) {
    switch (c) {
    case '\\': out += "\\\\"; break;
    case '\b': out += "\\b"; break;
    case '\f': out += "\\f"; break;
    case '\n': out += "\\n"; break;
    case '\r': out += "\\r"; break;
    case '\t': out += "\\t"; break;
    case '\v': out += "\\v"; break;
    case '"': out += "\\\""; break;
    default: out += c;
    }
  }
  out += '"';
}

static void stringify(std::string& out, const Json& j, const std::string& ind, int cur) {
  const char *end = ind.empty() ? "" : "\n", *colon = ind.empty() ? ":" : ": ";
  auto pad = [&](int n) { for (int i = 0; i < n; i++) out += ind; };
  switch (j.type()) {
  case Json::value_t::null: out += "null"; break;
  case Json::value_t::boolean: out += j.get<bool>() ? "true" : "false"; break;
  case Json::value_t::number_integer: out += std::to_string(j.get<int64_t>()); break;
  case Json::value_t::number_unsigned: out += std::to_string(j.get<uint64_t>()); break;
  case Json::value_t::number_float: out += num(j.get<double>()); break;
  case Json::value_t::string: quote(out, j.get_ref<const std::string&>()); break;
  case Json::value_t::array: {
    if (j.empty()) { out += "[]"; break; }
    out += '[', out += end;
    for (size_t i = 0; i < j.size(); i++) {
      if (i) out += ',', out += end;
      pad(cur + 1);
      stringify(out, j[i], ind, cur + 1);
    }
    out += end;
    pad(cur);
    out += ']';
    break;
  }
  case Json::value_t::object: {
    if (j.empty()) { out += "{}"; break; }
    std::vector<std::pair<const std::string*, const Json*>> kv;
    for (auto it = j.begin(); it != j.end(); ++it) kv.push_back({&it.key(), &it.value()});
    std::sort(kv.begin(), kv.end(), [](auto& a, auto& b) { return *a.first < *b.first; }); // UTF-8 byte order is code point order
    out += '{', out += end;
    for (size_t i = 0; i < kv.size(); i++) {
      if (i) out += ',', out += end;
      pad(cur + 1);
      quote(out, *kv[i].first);
      out += colon;
      stringify(out, *kv[i].second, ind, cur + 1);
    }
    out += end;
    pad(cur);
    out += '}';
    break;
  }
  default: out += "null";
  }
}

std::string json_text(const Json& j, const std::string& indent) {
  std::string out;
  out.reserve(1 << 16);
  stringify(out, j, indent, 0);
  return out;
}

bool json_has(const Json& d, const std::string& k) { return d.is_object() && d.contains(k); }
Json json_get(const Json& d, const std::string& k, const Json& fallback) { return json_has(d, k) ? d[k] : fallback; }

bool json_eq(const Json& a, const Json& b) {
  if (a.is_number() && b.is_number()) return a.get<double>() == b.get<double>();
  if (a.type() != b.type()) return false;
  if (a.is_array()) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++)
      if (!json_eq(a[i], b[i])) return false;
    return true;
  }
  if (a.is_object()) {
    if (a.size() != b.size()) return false;
    for (auto& [k, v] : a.items())
      if (!b.contains(k) || !json_eq(v, b[k])) return false;
    return true;
  }
  return a == b;
}

bool json_in(const Json& v, const Json& arr) {
  if (!arr.is_array()) return false;
  for (auto& x : arr)
    if (json_eq(x, v)) return true;
  return false;
}

std::string read_text(const std::string& path) {
  FrameTime ft(FP_FILES, path.c_str());
  std::ifstream f(path, std::ios::binary);
  std::string text;
  char chunk[32 * 1024];
  do {
    f.read(chunk, sizeof chunk);
    text.append(chunk, static_cast<size_t>(f.gcount()));
  } while (f);
  return text;
}

bool write_atomic(const std::string& path, const std::string& text) {
  FrameTime ft(FP_FILES, path.c_str());
  std::string tmp = path + ".tmp" + std::to_string(GetCurrentProcessId());
  {
    std::ofstream f(tmp, std::ios::binary);
    if (!(f << text)) return false;
  }
  for (int i = 0; i < 20; i++) { // another program reading the file can hold it for a moment
    if (MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
    Sleep(5);
  }
  DeleteFileA(tmp.c_str());
  return false;
}

GdColor color_html(const std::string& code) {
  std::string c = begins_with(code, "#") ? code.substr(1) : code;
  if ((c.size() != 6 && c.size() != 8) || !std::all_of(c.begin(), c.end(), [](char x) { return isxdigit((unsigned char)x); }))
    return {0, 0, 0, 1}; // shortcut: 3/4-digit and named colours are never in the library
  auto hex = [&](size_t i) { return (float)std::stoi(c.substr(i, 2), nullptr, 16) / 255.0f; };
  return {hex(0), hex(2), hex(4), c.size() == 8 ? hex(6) : 1.0f};
}

std::string to_html(const GdColor& c) {
  std::string out;
  for (float v : {c.r, c.g, c.b}) {
    int x = std::clamp((int)roundf(v * 255.0f), 0, 255);
    char b[3];
    snprintf(b, 3, "%02x", x);
    out += b;
  }
  return out;
}

static float lin(float x) { return x < 0.04045f ? x * (1.0f / 12.92f) : powf(float((x + 0.055f) * (float)(1.0 / (1.0 + 0.055))), 2.4f); }
static float srgb(float x) { return x < 0.0031308f ? 12.92f * x : x == 1.0f ? 1.0f : (1.0f + 0.055f) * powf(x, 1.0f / 2.4f) - 0.055f; } // Godot gives 1 exactly for 1
GdColor srgb_to_linear(const GdColor& c) { return {lin(c.r), lin(c.g), lin(c.b), c.a}; }
GdColor linear_to_srgb(const GdColor& c) { return {srgb(c.r), srgb(c.g), srgb(c.b), c.a}; }

GdColor from_hsv(float h, float s, float v) {
  if (s == 0.0f) return {v, v, v, 1};
  h *= 6.0f;
  h = fmodf(h, 6);
  int i = (int)floorf(h);
  float f = h - i, p = v * (1.0f - s), q = v * (1.0f - s * f), t = v * (1.0f - s * (1.0f - f));
  switch (i) {
  case 0: return {v, t, p, 1};
  case 1: return {q, v, p, 1};
  case 2: return {p, v, t, 1};
  case 3: return {p, q, v, 1};
  case 4: return {t, p, v, 1};
  default: return {v, p, q, 1};
  }
}

uint32_t gd_hash(const std::string& s) {
  uint32_t h = 5381;
  for (char32_t c : u32(s)) h = (h << 5) + h + c;
  return h;
}

double snappedf(double v, double step) { return step != 0 ? std::floor(v / step + 0.5) * step : v; }
int64_t posmod(int64_t a, int64_t b) {
  int64_t m = a % b;
  return (m < 0) != (b < 0) && m ? m + b : m;
}

std::string datetime_now() {
  time_t t = time(nullptr);
  tm lt;
  localtime_s(&lt, &t);
  char buf[32];
  strftime(buf, sizeof buf, "%Y-%m-%dT%H:%M:%S", &lt);
  return buf;
}
