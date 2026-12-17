// stream/library.gd, function for function (same names, same order of the work, same files written).
#include "library.h"
#include "actor.h"
#include "log.h"
#include "world.h"
#include <windows.h>
#include <bcrypt.h>
#include <algorithm>
#include <filesystem>
#include <future>
#include <map>
#include <regex>
namespace fs = std::filesystem;
using S = std::vector<std::string>;

namespace Lib {
std::string platform_fighter_title_dir(const std::string& title) {
  UCHAR digest[32];
  if (BCryptHash(BCRYPT_SHA256_ALG_HANDLE, nullptr, 0, (PUCHAR)title.data(), (ULONG)title.size(),
                 digest, sizeof digest) < 0) return {};
  std::string path = "res://assets/games/smash_bros_ultimate/ui/prompt_titles/";
  constexpr char hex[] = "0123456789abcdef";
  for (auto byte : digest) {
    path += hex[byte >> 4];
    path += hex[byte & 15];
  }
  return path + "/";
}

std::string platform_fighter_wordmark(const std::string& directory) {
  if (directory.empty()) return {};
  std::error_code ec;
  const auto manifest = read_json(res_path(directory + "active.json"));
  const auto value = json_get(manifest, "version");
  const auto version = value.is_string() ? value.get<std::string>() : std::string{};
  if (version.size() == 32 && version.find_first_not_of("0123456789abcdef") == std::string::npos) {
    const auto generated = directory + version + "/wordmark.png";
    if (fs::is_regular_file(res_path(generated), ec)) return generated;
  }
  const auto installed = directory + "wordmark.png";
  return fs::is_regular_file(res_path(installed), ec) ? installed : std::string{};
}

const char* HOME = "res://library";
bool background_prompts = false;
std::string ROOT = HOME, PROMPTS = std::string(HOME) + "/prompts.json", REQUESTS = std::string(HOME) + "/requests.json",
            INDEX = "res://assets/index.json";
const char *PERSONAS = "res://library/personas.json", *CENSOR = "res://library/censor.json", *WORDS = "res://library/words.json",
           *LEARNED = "res://library/words_learned.json";
const Json COLOURS = {{"red", "#982c27"}, {"blue", "#2f55a8"}, {"navy", "#1c2a5a"}, {"green", "#48703f"}, {"yellow", "#cfa53e"},
  {"purple", "#6d3d94"}, {"white", "#dedad2"}, {"black", "#26262b"}, {"orange", "#d26a24"}, {"pink", "#d97ca4"}, {"brown", "#5a3a22"},
  {"grey", "#6e6e72"}, {"gray", "#6e6e72"}, {"blonde", "#d8b25e"}, {"blond", "#d8b25e"}, {"ginger", "#8a3b1c"}, {"silver", "#9a9aa8"},
  {"teal", "#2a7a78"}, {"tan", "#c9915f"}, {"pale", "#e0b090"}, {"dark", "#7c5034"}, {"olive", "#5b6236"}, {"khaki", "#a89870"},
  {"maroon", "#6a2228"}, {"beige", "#cdbb98"}};
const Json GROUPS = {
  {"hair", {"hair"}},
  {"jacket", {"torso", "uparm", "forearm", "collar", "jacket", "coat", "hood", "lapel", "tunic", "cardi", "sleeve", "duster"}},
  {"shirt", {"torso", "uparm", "forearm", "collar", "sleeve"}},
  {"hoodie", {"torso", "uparm", "forearm", "collar", "hood"}}, {"top", {"torso", "uparm", "forearm", "collar", "hood", "capelet", "tunic", "cardi", "sleeve"}},
  {"coat", {"torso", "uparm", "forearm", "collar", "coat", "jacket", "lapel", "duster", "cloak"}}, {"jumper", {"torso", "uparm", "forearm", "cardi", "sleeve"}},
  {"trousers", {"hips", "thigh"}}, {"pants", {"hips", "thigh"}}, {"jeans", {"hips", "thigh"}}, {"skirt", {"skirt", "hips"}},
  {"boots", {"foot", "shin", "boot"}}, {"shoes", {"foot", "sole"}}, {"skin", {"head", "neck", "hand", "ears", "mouth"}},
  {"scarf", {"scarf"}}, {"tie", {"tie"}}, {"hat", {"hat", "cap"}}, {"cap", {"hat", "cap"}}, {"apron", {"apron"}},
  {"robe", {"robe", "torso", "uparm", "forearm", "collar", "skirt", "hips", "thigh", "capelet"}},
  {"dress", {"skirt", "torso", "uparm", "forearm", "collar", "hips", "capelet"}},
  {"beard", {"beard", "moustache"}}, {"glasses", {"glasses"}}, {"sunglasses", {"glasses"}}, {"blindfold", {"acc_blindfold"}},
  {"mask", Json::array()}}; // "mask": no part; the head sheet's painted mask takes the colour (Actor::set_tints)
const Json OUTFIT = {"top", "coat", "robe", "trousers", "hat"};
const Json STOP = {"a", "an", "the", "with", "and", "in", "on", "of", "at", "to", "for", "his", "her", "their", "its", "is", "who", "wearing",
  "wears", "has", "very", "some", "guy", "person", "someone", "character"};
const Json SYNONYMS = {{"specs", "glasses"}, {"spectacles", "glasses"}, {"shades", "sunglasses"}, {"mustache", "moustache"}, {"tache", "moustache"},
  {"tee", "t-shirt"}, {"tshirt", "t-shirt"}, {"sweatshirt", "hoodie"}, {"jumpsuit", "bodysuit"}, {"gran", "grandma"}, {"grandad", "grandpa"},
  {"lady", "woman"}, {"bloke", "man"}, {"dude", "guy"}, {"spaceman", "astronaut"}};
const Json FACE_WORDS = {"beard", "bearded", "grey beard", "big beard", "old", "old woman", "stubble", "dark stubble"};
const Json ROOM_KEEP = {"desk", "gaming_chair", "office_chair", "keyboard", "mouse_and_pad", "webcam", "flat_monitor", "crt_monitor"};
const Json SLOTS = {"hat", "hair", "head", "glasses", "accessory", "prop", "clothing"};
// A character's voice: the first row whose tags it all has names a Voice Tool voice ($VOICE_TOOL_DIR/voices/voices.json).
// No row = the owner's own voice.
static const Json VOICES = Json::parse(R"([
  [["robot"], "cheerful robot"], [["ghost"], "ghost"], [["goblin"], "goblin"], [["monster"], "monster"], [["creature"], "monster"],
  [["zombie"], "monster"], [["alien"], "monster"], [["pirate"], "pirate captain"], [["soldier"], "soldier"], [["wizard"], "old wizard"],
  [["witch"], "villainess"], [["girl"], "kid girl"], [["boy"], "kid boy"], [["kid"], "kid boy"], [["child"], "kid boy"],
  [["old", "woman"], "old woman"], [["elder", "woman"], "old woman"], [["old"], "old wizard"], [["elder"], "old wizard"],
  [["woman"], "cosy streamer"], [["young"], "hype streamer"], [["teen"], "hype streamer"]])");
constexpr float PAINT_LIFT = 2.3f;

// ---------- small GDScript stand-ins ----------
static std::string str(const Json& v) { return v.is_string() ? v.get<std::string>() : ""; }
static bool truthy(const Json& v) {
  return v.is_boolean() ? v.get<bool>() : v.is_number() ? v.get<double>() != 0 : v.is_string() ? !v.get<std::string>().empty() : v.is_structured() && !v.empty();
}
static bool has(const Json& d, const std::string& k) { return json_has(d, k); }
static Json get(const Json& d, const std::string& k, const Json& fb = Json()) { return json_get(d, k, fb); }
static const Json& ref(const Json& d, const std::string& k) { // d.get(k, {}) without the copy (null iterates as empty)
  static const Json none;
  return d.is_object() && d.contains(k) ? d[k] : none;
}
static bool in(const std::string& s, const Json& arr) { return json_in(s, arr); }
static bool empty(const Json& v) { return !v.is_structured() || v.empty(); }
static Json arr(const S& v) { Json a = Json::array(); for (auto& s : v) a.push_back(s); return a; }
static S strs(const Json& a) { S v; if (a.is_array()) for (auto& s : a) v.push_back(str(s)); return v; }

std::string path_of(const std::string& res) { return res_path(res); } // the one resolver (log.cpp)

std::string _at(const std::string& path, bool writing) {
  if (ROOT == HOME || !begins_with(path, std::string(HOME) + "/")) return path;
  std::string moved = ROOT + "/" + path.substr(strlen(HOME) + 1);
  return writing || fs::exists(path_of(moved)) ? moved : path;
}

// A file is parsed once and kept while its time stamp and size stay the same (Godot re-reads it every time).
struct Cached { fs::file_time_type t; uintmax_t size = 0; bool loaded = false; Json j; std::future<Json> next; fs::file_time_type next_t; uintmax_t next_size = 0; };
static std::map<std::string, Cached> g_files;

static const Json* load(const std::string& path) {
  FrameTime ft(FP_FILES, path.c_str()); // the file's stamp looked at, and read and parsed when it changed
  std::string p = path_of(_at(path, false));
  std::error_code ec;
  auto t = fs::last_write_time(p, ec);
  if (ec) return nullptr;
  auto size = fs::file_size(p, ec);
  Cached& c = g_files[p];
  if (c.next.valid() && c.next.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
    Json fresh = c.next.get();
    if (c.next_t == t && c.next_size == size) c.j = std::move(fresh), c.t = t, c.size = size;
  }
  if (!c.loaded || c.t != t || c.size != size) {
    if (!c.loaded || !background_prompts || p != path_of(_at(PROMPTS, false))) c.j = json_parse(read_text(p)), c.t = t, c.size = size, c.loaded = true;
    else if (!c.next.valid()) c.next_t = t, c.next_size = size, c.next = std::async(std::launch::async, [p] { return json_parse(read_text(p)); });
  }
  return c.j.is_null() ? nullptr : &c.j;
}

Json read(const std::string& path, const Json& fallback) {
  const Json* j = load(path);
  return j ? *j : fallback;
}

const Json& read_ref(const std::string& path, const Json& fallback) {
  static const Json no_list = Json::array(), no_dict = Json::object(); // never a reference to the caller's temporary
  const Json* j = load(path);
  return j ? *j : fallback.is_array() ? no_list : no_dict;
}

bool dry;
static bool write_checked(const std::string& path, Json data) {
  if (dry) return true; // the editor's simulator: what a prompt would build, with nothing written
  FrameTime ft(FP_FILES, path.c_str());
  std::string p = path_of(_at(path, true)), text = json_text(data, "\t");
  if (!write_atomic(p, text)) return false;
  std::error_code ec;
  Cached& c = g_files[p];
  c.j = std::move(data);
  json_floats(c.j); // as it reads back: every number a float
  c.t = fs::last_write_time(p, ec), c.size = fs::file_size(p, ec), c.loaded = !ec;
  return true;
}

void write(const std::string& path, Json data) {
  write_checked(path, std::move(data));
}

// The shell and both workers update the same prompt library. Hold the mutex across the fresh read and the write.
template<class Edit>
static std::string update_prompts(Edit edit) {
  HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\OrePromptLibraryWrite");
  if (!mutex) return "cannot lock the prompt library";
  struct PromptLock {
    HANDLE mutex;
    bool held = false;
    ~PromptLock() {
      if (held) ReleaseMutex(mutex);
      CloseHandle(mutex);
    }
  } lock{mutex};
  DWORD wait = WaitForSingleObject(mutex, 2000);
  lock.held = wait == WAIT_OBJECT_0 || wait == WAIT_ABANDONED;
  if (!lock.held) return "the prompt library is busy";
  Json lib = json_parse(read_text(path_of(_at(PROMPTS, false))));
  if (!lib.is_object()) return "prompts.json does not read as an object";
  bool changed = true;
  std::string error = edit(lib, changed);
  if (!error.empty() || !changed) return error;
  return write_checked(PROMPTS, std::move(lib)) ? "" : "could not write prompts.json";
}

std::string save_record(const std::string& area, const std::string& key, const Json& rec, bool create_only, const Json* expected) {
  if (area != "streamer" && area != "room" && area != "game") return "no area \"" + area + "\"";
  if (norm(key) == "" || norm(key) != key) return "the record's key must be a prompt as the box reads it (\"" + norm(key) + "\")";
  if (!rec.is_object() || rec.empty()) return "a record is a JSON object";
  std::string error = update_prompts([&](Json& lib, bool&) -> std::string {
    Json& records = lib[area];
    if (!records.is_object()) records = Json::object();
    if (create_only && records.contains(key)) return "A preset already uses that name. Enter a different name.";
    if (expected && (!records.contains(key) || !json_eq(records.at(key), *expected)))
      return "This game changed on disk. Save under a new name to keep both versions.";
    if (get(get(records, key), "customised") == true && get(rec, "customised") != true) return "this is a manually customised preset";
    records[key] = rec;
    return "";
  });
  if (error.empty()) log_line("saved the %s record '%s'", area.c_str(), key.c_str());
  return error;
}

void set_root(const std::string& dir) {
  ROOT = dir;
  PROMPTS = dir + "/prompts.json";
  REQUESTS = dir + "/requests.json";
  SetEnvironmentVariableA("STREAM_LIBRARY", fs::absolute(path_of(dir)).string().c_str());
  _putenv_s("STREAM_LIBRARY", fs::absolute(path_of(dir)).string().c_str());
}

std::string paint(const std::string& hex) {
  GdColor c = srgb_to_linear(color_html(hex));
  c = {c.r / PAINT_LIFT, c.g / PAINT_LIFT, c.b / PAINT_LIFT, 1};
  return "#" + to_html(linear_to_srgb(c));
}

std::string norm(const std::string& prompt) {
  std::u32string out = u32(to_lower(censor(left(prompt, 150))));
  for (auto& c : out) c = c >= 32 ? c : U' ';
  return join(split(u8(out), " "), " ");
}

// ---------- the censor ----------
static std::map<char32_t, std::string> g_fold;
static std::regex g_slur, g_anywhere;
static Json g_allow;
static bool g_censor_ready;

std::string censor(const std::string& text8) {
  if (!g_censor_ready) {
    g_censor_ready = true;
    Json c = read(CENSOR, Json::object());
    Json fold = get(c, "fold", Json::object());
    for (auto& [letter, chars] : fold.items())
      for (char32_t ch : u32(str(chars))) g_fold[ch] = letter;
    for (char32_t ch : u32(str(get(c, "joiners", "")))) g_fold[ch] = "";
    auto pattern = [&](const char* key) {
      S stems;
      for (auto& w : get(c, key, Json::array())) {
        std::string s;
        for (char l : str(w)) s += std::string(1, l) + "+";
        stems.push_back(s);
      }
      return stems.empty() ? std::string("(?!)") : join(stems, "|");
    };
    g_slur = std::regex("^(?:" + pattern("words") + ")[szh]*$");
    g_anywhere = std::regex(pattern("anywhere"));
    g_allow = get(c, "allow", Json::array());
  }
  std::u32string text = u32(text8), out = text;
  size_t n = text.size();
  std::vector<std::string> canon(n); // per character: its letter, "" for a joiner, " " for a word break
  for (size_t i = 0; i < n; i++) {
    char32_t ch = gd_lower(text[i]);
    auto f = g_fold.find(ch);
    canon[i] = f != g_fold.end() ? f->second : ch >= 'a' && ch <= 'z' ? std::string(1, (char)ch) : " ";
  }
  struct Run { size_t s, e; std::string letters; bool single; };
  std::vector<Run> runs;
  auto joined = [&](size_t a, size_t b) { std::string s; for (size_t k = a; k < b; k++) s += canon[k]; return s; };
  for (size_t i = 0; i < n;) {
    size_t s = i;
    while (i < n && canon[i] != " ") i++;
    std::string letters = joined(s, i);
    if (letters.size() == 1 && !runs.empty() && runs.back().single) runs.back().e = i, runs.back().letters += letters;
    else if (!letters.empty()) runs.push_back({s, i, letters, letters.size() == 1});
    i = std::max(i, s + 1);
  }
  auto plain = [&](size_t k) { return gd_lower(text[k]) == gd_upper(text[k]); };
  for (auto& r : runs) {
    size_t a = r.s, b = r.e; // the run without look-alike symbols at its ends ("word!" is the word)
    while (a < b && plain(a)) a++;
    while (b > a && plain(b - 1)) b--;
    std::string core = joined(a, b);
    if (std::regex_search(r.letters, g_slur) || std::regex_search(core, g_slur) ||
        (std::regex_search(r.letters, g_anywhere) && !in(r.letters, g_allow) && !in(core, g_allow)))
      for (size_t k = r.s; k < r.e; k++) out[k] = U'*';
  }
  return u8(out);
}

// ---------- prompt -> record ----------
Json steam_title(const std::string& prompt) {
  std::u32string words;
  for (char32_t c : u32(left(prompt, 150))) {
    if (c == 0x2122 || c == 0x00AE || c == 0x00A9) continue;
    words.push_back(c < 32 || c == 0x00A0 ? U' ' : gd_lower(c));
  }
  const std::string key = join(split(u8(words), " "), " ");
  if (key.empty()) return Json::object();
  const Json& data = read_ref("res://library/steam_titles.json", Json::object());
  const Json& apps = ref(data, "apps");
  const Json& reviews = ref(data, "reviews");
  const auto result = [&](const std::string& id) {
    return has(apps, id) ? Json{{"appid", id}, {"name", apps[id]}, {"reviews", ref(reviews, id)}} : Json::object();
  };
  if (begins_with(key, "steam:")) {
    const std::string id = key.substr(6);
    if (has(apps, id)) return result(id);
  }
  const Json& candidates = ref(ref(data, "titles"), key);
  if (!candidates.is_array() || candidates.empty()) return Json::object();
  const std::string id = str(candidates.front());
  if (candidates.size() > 1 && ref(reviews, id) == ref(reviews, str(candidates[1])))
    return {{"matches", candidates}};
  return result(id);
}

static Json game_alias(const std::string& key, const Json& rollouts) {
  const Json& aliases = ref(rollouts, "aliases");
  Json alias = get(aliases, key, Json::object());
  if (alias.empty()) alias = get(aliases, join(Mech::_tokens(key), " "), Json::object());
  if (alias.empty()) {
    std::string words = key;
    for (char& c : words)
      if ((unsigned char)c < 128 && !isalnum((unsigned char)c)) c = ' ';
    alias = get(aliases, join(split(words, " "), " "), Json::object());
  }
  return alias;
}

static std::string saved_alias_key(const Json& records, const Json& alias, const Json& starter) {
  const std::string saved = str(get(alias, "saved", ""));
  if (!saved.empty() && has(records, saved)) return saved;
  const std::string canonical = norm(str(get(starter, "prompt", "")));
  return !canonical.empty() && has(records, canonical) ? canonical : "";
}

static std::string whole_words(const std::string& text) {
  std::string words = " ";
  for (unsigned char c : text) {
    const char ch = c < 128 && !isalnum(c) ? ' ' : (char)tolower(c);
    if (ch != ' ' || words.back() != ' ') words += ch;
  }
  if (words.back() != ' ') words += ' ';
  return words;
}

// A genre with a "saved" record in genres.json takes prompts that name it or one of its game aliases as whole words.
// "shared_game" gives those prompts one authored project before exact lookup while preserving their displayed names.
static std::string genre_saved_key(const Json& records, const std::string& key, const char* field = "saved") {
  const std::string k = whole_words(key);
  const Json& genres = read_ref("res://library/genres.json", Json::object());
  for (const auto& g : ref(genres, "genres")) {
    const std::string saved = str(ref(g, field));
    if (saved.empty() || !has(records, saved)) continue;
    const std::string word = str(get(g, "word", ""));
    S names = strs(get(g, "also", Json::array()));
    names.push_back(word);
    for (const auto& a : ref(genres, "aliases"))
      if (str(get(a, "means", "")) == word) names.push_back(str(get(a, "word", "")));
    for (const auto& n : names)
      if (const std::string w = whole_words(n); w.size() > 2 && k.find(w) != std::string::npos) return saved;
  }
  return "";
}

std::string saved_game_key(const std::string& prompt) {
  const std::string key = norm(censor(prompt));
  if (key.empty()) return "";
  const Json& records = ref(read_ref(PROMPTS, Json::object()), "game");
  if (const auto shared = genre_saved_key(records, key, "shared_game"); !shared.empty()) return shared;
  if (has(records, key)) return key;
  if (const std::string g = genre_saved_key(records, key); !g.empty()) return g;
  const Json& rollouts = read_ref("res://library/title_scenarios.json", Json::object());
  const Json alias = game_alias(key, rollouts);
  return saved_alias_key(records, alias, ref(ref(rollouts, "scenarios"), str(get(alias, "scenario", ""))));
}

// "plan_level": true selects the authored area-one plan, when present.
static Json _planned(Json res, const std::string& prompt, bool create = false) {
  Json& rec = res["rec"];
  if (get(rec, "plan_level") != true) return res;
  if (create) Mech::skeleton(prompt);
  Json lv = get(read(Mech::plan_path(prompt), Json::object()), "levels", Json::array());
  std::string f = lv.is_array() && !lv.empty() ? str(get(lv[0], "level")) : "";
  if (f.empty()) return res;
  Json level = get(read(f, Json::object()), "level", Json::object());
  for (auto& [k, v] : level.items()) rec[k] = v; // start, goal, saves, items
  return res;
}

void queue_prompt(const std::string& area, const std::string& prompt, const Json& extra) {
  Json asked = read(REQUESTS, Json::array());
  if (!asked.is_array()) asked = Json::array();
  for (auto& r : asked)
    if (r.is_object() && get(r, "area") == area && !has(r, "word") && norm(str(get(r, "prompt", ""))) == norm(prompt)) return;
  Json entry = {{"area", area}, {"prompt", left(censor(prompt), 150)}, {"time", datetime_now()}};
  if (!extra.is_null()) entry["steam"] = extra;
  asked.push_back(entry);
  write(REQUESTS, asked);
}

void mark_request(const std::string& area, const std::string& prompt, const Json& judged) {
  queue_prompt(area, prompt);
  Json asked = read(REQUESTS, Json::array());
  for (auto& r : asked)
    if (r.is_object() && get(r, "area") == area && !has(r, "word") && norm(str(get(r, "prompt", ""))) == norm(prompt)) r["judged"] = judged;
  write(REQUESTS, asked);
}

Json resolve(const std::string& area, std::string prompt, bool saved_only) {
  prompt = censor(prompt);
  const Json& lib = read_ref(PROMPTS, Json::object());
  std::string key = norm(prompt);
  if (area == "game") {
    std::string words = key;
    for (char& c : words)
      if ((unsigned char)c < 128 && !isalnum((unsigned char)c)) c = ' ';
    words = join(split(words, " "), " ");
    for (const auto& retired : strs(get(lib, "retired_game_prompts", Json::array())))
      if (words == retired || begins_with(words, retired + " "))
        return {{"status", "retired"}, {"rec", Json::object()}, {"note", "This game has been removed from Ore."}};
  }
  const Json& recs = ref(lib, area);
  if (area != "game" && !has(recs, key) && recs.is_object()) { // "pvstel blu" is the saved "pvstelblu": spaces do not make a new one
    const auto squeeze = [](std::string s) { return s.erase(std::remove(s.begin(), s.end(), ' '), s.end()), s; };
    for (auto it = recs.begin(); it != recs.end(); ++it)
      if (squeeze(it.key()) == squeeze(key)) { key = it.key(); break; }
    const Json nick = get(get(read("res://library/nicknames.json", Json::object()), "yes", Json::object()), squeeze(key));
    if (area == "streamer" && nick.is_string() && has(recs, nick.get<std::string>())) key = nick.get<std::string>();
  }
  if (area == "game")
    if (const auto shared = genre_saved_key(recs, key, "shared_game"); !shared.empty()) {
      Json result = _planned({{"status", "exact"}, {"rec", recs[shared]}}, shared);
      result["record"] = shared;
      result["rec"]["display_title"] = strip_edges(left(prompt, 150));
      return result;
    }
  if (has(recs, key)) return area == "game" ? _planned({{"status", "exact"}, {"rec", recs[key]}}, prompt) : Json{{"status", "exact"}, {"rec", recs[key]}};
  if (area == "game") {
    if (const std::string g = genre_saved_key(recs, key); !g.empty()) return _planned({{"status", "exact"}, {"rec", recs[g]}}, g);
    const Json& rollouts = read_ref("res://library/title_scenarios.json", Json::object());
    const Json alias = game_alias(key, rollouts);
    const Json& starter = ref(ref(rollouts, "scenarios"), str(get(alias, "scenario", "")));
    const std::string saved = saved_alias_key(recs, alias, starter);
    if (!saved.empty()) return _planned({{"status", "exact"}, {"rec", recs[saved]}}, saved);
    if (get(lib, "saved_games_only") != true && starter.is_object() && !starter.empty()) {
      return {{"status", "exact"}, {"rec", starter}, {"note", "Original starter scenario"}};
    }
    const Json steam = steam_title(prompt);
    if (!steam.empty()) {
      if (steam.contains("matches")) {
        std::string hint;
        for (size_t i = 0; i < std::min<size_t>(4, steam["matches"].size()); ++i)
          hint += (i ? ", steam:" : "steam:") + str(steam["matches"][i]);
        return {{"status", "ambiguous"}, {"rec", Json::object()}, {"steam", steam},
                {"note", "Several Steam games share this name. Enter a Steam AppID, such as " + hint + "."}};
      }
      if (saved_only) return {{"status", "new"}, {"rec", Json::object()}, {"steam", steam}};
      queue_prompt(area, prompt, steam);
      return {{"status", "queued"}, {"rec", Json::object()}, {"steam", steam},
              {"note", "Steam title found: " + str(steam["name"]) + ". Added to Ore's game request list."}};
    }
    if (get(lib, "saved_games_only") == true && !saved_only) {
      queue_prompt(area, prompt);
      return {{"status", "queued"}, {"rec", Json::object()}, {"note", "Added to Ore's game request list."}};
    }
  }
  if (saved_only) return {{"status", "new"}, {"rec", Json::object()}}; // play: no keyword build, no closest record
  if (area == "streamer") {
    Json b = build(key);
    if (!empty(b["rec"])) {
      b["rec"]["prompt"] = left(prompt, 150);
      _queue_words(area, b["unknown"], prompt);
      return {{"status", "composed"}, {"rec", b["rec"]}, {"note", b["note"]}};
    }
  }
  Json m = Json::object();
  if (area == "game") {
    m = Mech::game(prompt, lib);
    if (!empty(get(m, "rec", Json::object()))) {
      _queue_words(area, m["unknown"], prompt);
      return _planned({{"status", "composed"}, {"rec", m["rec"]}, {"note", m["note"]}}, prompt, true);
    }
  }
  queue_prompt(area, prompt);
  std::string best = _closest(recs, key);
  Json out = {{"status", best != "" ? "closest" : "queued"}, {"rec", get(recs, best, Json::object())}};
  if (has(m, "note")) out["note"] = m["note"];
  return out;
}

std::string _closest(const Json& recs, const std::string& key, const std::string& genre, int* hits_out) {
  std::string best;
  int best_hits = 1;
  for (auto& [k, rec] : recs.items()) {
    int hits = 0;
    std::string hay = k + " " + join(strs(get(rec, "tags", Json::array())), " ");
    for (auto& w : split(key, " "))
      if (ulen(w) > 3 && contains(hay, w)) hits++;
    if (hits > best_hits && (genre == "" || get(rec, "genre", "Walking sim") == genre)) best_hits = hits, best = k;
  }
  if (hits_out) *hits_out = best == "" ? 0 : best_hits;
  return best;
}

// RegEx "\b<colour>\b( \w+)? +<noun>\b" on ASCII text, written out (750 of them per compose).
static bool colour_on(const std::string& t, const std::string& colour, const std::string& noun) {
  auto w = [&](size_t i) { return i < t.size() && (isalnum((unsigned char)t[i]) || t[i] == '_'); };
  auto noun_at = [&](size_t p) { // " +<noun>\b" from p
    if (p >= t.size() || t[p] != ' ') return false;
    while (p < t.size() && t[p] == ' ') p++;
    return t.compare(p, noun.size(), noun) == 0 && !w(p + noun.size());
  };
  for (size_t at = t.find(colour); at != std::string::npos; at = t.find(colour, at + 1)) {
    size_t e = at + colour.size();
    if ((at > 0 && w(at - 1)) || w(e)) continue;
    if (noun_at(e)) return true;
    if (e < t.size() && t[e] == ' ' && w(e + 1)) {
      size_t q = e + 1;
      while (w(q)) q++;
      if (noun_at(q)) return true;
    }
  }
  return false;
}

Json compose(const std::string& key, const Json& base) {
  const Json& index = read_ref(INDEX, Json::array());
  std::string spoken = " " + join(_words(key), " ") + " ";
  std::string text = replace_all(spoken, " bald on top ", " balding "); // balding hair, not the bald body
  Json best = Json::object();
  int best_hits = 0;
  std::string body_text = replace_all(text, " no hat ", " "); // "no hat" asks for no headwear: it is not the body tag "hat"
  for (auto& entry : index) {
    if (get(entry, "kind") != "actor" || get(entry, "rig") != "humanoid") continue;
    if (!empty(base)) {
      if (get(entry, "path") == get(base, "actor")) best = entry;
      continue;
    }
    int hits = 0;
    for (auto& tag : get(entry, "tags", Json::array()))
      if (contains(body_text, " " + str(tag) + " ")) hits++;
    if (hits > best_hits) best_hits = hits, best = entry;
  }
  if (empty(best)) return Json::object();
  std::string best_path = str(get(best, "path"));
  std::map<std::string, bool> used; // the prompt's words the result really acts on (see "missed")
  if (text != spoken) used["bald"] = used["top"] = true;
  for (auto& tag : get(best, "tags", Json::array()))
    if (contains(text, " " + str(tag) + " "))
      for (auto& w : split(str(tag), " ")) used[w] = true;
  Json swap = Json::object(), rank = Json::object(), won = Json::object();
  std::string sex;
  for (auto& t : get(best, "tags", Json::array()))
    if (sex.empty() && in(str(t), {"woman", "man", "girl", "boy"})) sex = str(t);
  bool worn = !empty(base) &&
              get(get(base, "swap", Json::object()), "hat", empty(get(best, "hat_tags", Json::array())) ? "none" : "own") != "none";
  for (auto& entry : index) {
    if (get(entry, "kind") != "streamer_part") continue;
    // a face with extras painted on (an eye patch) is only taken when the prompt names one of them
    Json needs = get(entry, "needs", Json::array());
    if (!empty(needs) && !std::any_of(needs.begin(), needs.end(), [&](const Json& w) { return contains(text, " " + str(w) + " "); })) continue;
    std::string part = str(entry["part"]), from = str(get(entry, "from"));
    const Json& tags = entry["tags"];
    for (size_t i = 0; i < tags.size(); i++) {
      std::string tag = str(tags[i]);
      if ((part == "head" && !in(tag, FACE_WORDS)) || (part == "hair" && COLOURS.contains(tag))) continue; // only a face the prompt asks for; a colour is a tint, not a hair shape
      if (worn && part == "hat" && GROUPS.contains(tag)) continue; // "a red hat" on a preset that wears one recolours it
      bool said = part == "hair" ? contains(text, " " + tag + " hair ") : contains(text, " " + tag + " ");
      // a borrowed face ("glasses", "old", "beard") comes from someone of the body's own sex when there is one
      Json r = {(int64_t)ulen(tag), (int64_t)(from == best_path), (int64_t)(part == "head" && in(sex, tags)), -(int64_t)i};
      Json was = get(rank, part, {0, 0, 0, -99});
      bool more = false; // Array > Array: element by element
      for (size_t k = 0; k < 4; k++)
        if (r[k].get<int64_t>() != was[k].get<int64_t>()) { more = r[k].get<int64_t>() > was[k].get<int64_t>(); break; }
      if ((said || (part == "hair" && ulen(tag) > 5 && contains(text, " " + tag + " "))) && more) {
        swap[part] = from;
        rank[part] = r;
        won[part] = tag + (part == "hair" ? " hair" : "");
      }
    }
  }
  for (auto& entry : index) // a part named by its library name ("hair_of_p_crop"): that piece, whatever its tags say
    if (get(entry, "kind") == "streamer_part") {
      std::string said = join(_words(str(get(entry, "name"))), " ");
      if (said.empty() || !contains(spoken, " " + said + " ")) continue;
      std::string part = str(entry["part"]);
      swap[part] = get(entry, "from"), won[part] = said, rank[part] = {99, 0, 0, 0};
    }
  for (auto& [part, w] : won.items())
    for (auto& x : split(str(w), " ")) used[x] = true;
  bool new_hair = get(swap, "hair", best_path) != best_path;
  S keys;
  for (auto& [p, v] : swap.items()) keys.push_back(p);
  for (auto& part : keys)
    if (swap[part] == best_path && !(part == "hat" && new_hair)) swap.erase(part); // the body's own headwear asked for by name stays on new hair
  if (has(swap, "head")) // a borrowed face, not its hair or headwear: the body's own (or the ones asked for) go on it
    for (const char* part : {"hair", "hat"}) swap[part] = get(swap, part, best_path);
  if (contains(text, " no hat ") || contains(text, " bare head ") || contains(text, " without a hat ")) {
    swap["hat"] = "none";
    used["no"] = used["hat"] = true;
  }
  if (!empty(base)) { // the preset's pieces stay unless a word replaces them
    Json mine = swap;
    swap = get(base, "swap", Json::object());
    for (const char* part : {"hair", "hat"})
      if (get(mine, part) == best_path && has(swap, part) && swap[part] != best_path) mine.erase(part); // a new face wears the preset's hair and hat
    if (has(mine, "hair") && !has(mine, "hat") && !has(swap, "hat")) mine["hat"] = best_path; // new hair keeps the preset's own headwear on
    for (auto& [k, v] : mine.items()) swap[k] = v;
  }
  { // "no <part>" (not the hat): the body's own built-in prop off ("no sword", "no staff"); Actor::setup hides that node
    S w = _words(key);
    Json own = get(best, "parts", Json::object()), hide = Json::array();
    for (size_t i = 0; i + 1 < w.size(); i++)
      if (w[i] == "no" && w[i + 1] != "hat" && own.contains(w[i + 1])) hide.push_back(w[i + 1]), used["no"] = used[w[i + 1]] = true;
    if (!hide.empty()) swap["hide"] = hide;
    if (contains(text, " no glasses ")) swap.erase("glasses"), used["no"] = used["glasses"] = true; // a preset's borrowed glasses off
  }
  Json parts = parts_of(best_path, swap); // the body's parts and the swapped-in ones ("red beard" on a borrowed face)
  Json tints = get(base, "tints", Json::object());
  Json bare = get(best, "skin", Json::array()); // the body's bare skin below the head: only a skin colour reaches it
  Json legs = get(best, "legs", Json::array()); // trouser legs the body models as "shin": trousers reach them, boots do not
  auto leg = [&](const std::string& part) { return std::any_of(legs.begin(), legs.end(), [&](const Json& l) { return begins_with(part, str(l)); }); };
  // a colour reaches its noun within one phrase only: "yellow coat, hair up" leaves the hair alone
  std::string cut = key;
  for (char& c : cut)
    if (strchr(",.;:!?", c) && c) c = '\n';
  S chunks;
  for (size_t a = 0;;) { // split("\n") keeps the empty pieces
    size_t b = cut.find('\n', a);
    chunks.push_back(join(_words(cut.substr(a, b == std::string::npos ? std::string::npos : b - a)), " "));
    if (b == std::string::npos) break;
    a = b + 1;
  }
  std::string phrases = join(chunks, " | ");
  for (auto& [colour, hex] : COLOURS.items())
    for (auto& [noun, starts] : GROUPS.items()) {
      if (!colour_on(phrases, colour, noun)) continue;
      if (noun == "mask") { tints["mask"] = paint(str(hex)), used[colour] = used[noun] = true; continue; }
      Json reach = starts;
      if (noun == "skin")
        for (auto& b : bare) reach.push_back(b);
      if (noun == "trousers" || noun == "pants" || noun == "jeans")
        for (auto& l : legs) reach.push_back(l);
      for (auto& p : parts) {
        std::string part = str(p);
        for (auto& start : reach)
          if (begins_with(part, str(start)) && (noun == "skin" || !in(part, bare)) && !(noun == "boots" && leg(part))) {
            tints[part] = paint(str(hex));
            used[colour] = used[noun] = true;
          }
      }
    }
  if (has(swap, "head")) { // the borrowed face keeps its own skin
    for (const char* part : {"head", "neck", "ears", "mouth"}) tints.erase(part);
  }
  Json missed = Json::array(); // words of the prompt the result does not show (empty = the library understood it all)
  for (auto& w : _words(key))
    if (!in(w, STOP) && !used.count(w) && !used.count(trim_suffix(w, "'s"))) missed.push_back(w);
  Json tags = get(best, "tags", Json::array());
  return {{"actor", best_path}, {"tints", tints}, {"swap", swap}, {"missed", missed}, {"persona", get(base, "persona", persona_for(tags))},
          {"voice", get(base, "voice", voice_for(tags))}};
}

Json parts_of(const std::string& actor, const Json& swap) {
  Json parts = Json::array();
  Json values = Json::array();
  for (auto& [k, v] : swap.items()) values.push_back(v);
  for (auto& entry : read_ref(INDEX, Json::array()))
    if (get(entry, "kind") == "actor" && (get(entry, "path") == actor || json_in(get(entry, "path"), values)))
      for (auto& [p, c] : entry["parts"].items()) parts.push_back(p);
  return parts;
}

struct Tok { std::string w; size_t s, e; };
static std::vector<Tok> _tokens(const std::string& text) { // RegEx "[a-z0-9][a-z0-9'-]*" on text.to_lower(), positions in code points
  std::vector<Tok> out;
  std::u32string t = u32(to_lower(text));
  auto start = [](char32_t c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); };
  for (size_t i = 0; i < t.size();) {
    if (!start(t[i])) { i++; continue; }
    size_t s = i;
    while (i < t.size() && (start(t[i]) || t[i] == '\'' || t[i] == '-')) i++;
    std::string w = u8(t.substr(s, i - s));
    out.push_back({SYNONYMS.contains(w) ? SYNONYMS[w].get<std::string>() : w, s, i});
  }
  return out;
}

std::vector<std::string> _words(const std::string& text) {
  S out;
  for (auto& t : _tokens(text)) out.push_back(t.w);
  return out;
}

static std::vector<S> _tag_phrases() {
  std::vector<S> out;
  for (auto& w : FACE_WORDS) out.push_back(_words(str(w)));
  for (auto& e : read_ref(INDEX, Json::array()))
    if (get(e, "kind") == "streamer_part")
      for (auto& t : e["tags"]) out.push_back(_words(str(t) + (get(e, "part") == "hair" ? " hair" : "")));
  return out;
}

static bool _inside(const S& words, int i, int size, const std::vector<S>& tags) {
  for (auto& t : tags) {
    int ts = (int)t.size();
    for (int j = std::max(0, i - ts + 1); j < std::min(i + size, (int)words.size() - ts + 1); j++)
      if ((j < i || j + ts > i + size) && std::equal(t.begin(), t.end(), words.begin() + j)) return true;
  }
  return false;
}

static std::string _tag_part(const std::string& tag) {
  for (auto& e : read_ref(INDEX, Json::array()))
    if (get(e, "kind") == "streamer_part" && in(tag, e["tags"])) return str(e["part"]);
  return "";
}

static bool approx(float a, float b) { // Math::is_equal_approx (float)
  if (a == b) return true;
  float tol = std::max(0.00001f * std::fabs(a), 0.00001f);
  return std::fabs(a - b) < tol;
}

Json build(const std::string& key) {
  Json d = dictionary();
  auto toks = _tokens(key);
  S words;
  for (auto& t : toks) words.push_back(t.w);
  int n = (int)words.size();
  std::vector<bool> free(n, true);
  auto tags = _tag_phrases();
  const Json& presets = ref(read_ref(PROMPTS, Json::object()), "streamer");
  std::string base;
  std::vector<int> span; // the base's token indices
  int heavy = 0;         // its words that are not fillers
  auto tinted = [&](const std::string& w) {
    for (auto& m : _meanings(d, w, "streamer"))
      if (has(m, "tint")) return true;
    return false;
  };
  // colour words may stand inside a preset's words ("guy in a red hoodie" is "guy in a hoodie" + "red hoodie")
  std::vector<int> all, cw;
  for (int j = 0; j < n; j++) {
    all.push_back(j);
    if (!COLOURS.contains(words[j]) && !tinted(words[j])) cw.push_back(j);
  }
  for (auto& [k, rec] : presets.items()) {
    if (!in(str(get(rec, "by")), {"claude", "desk"}) || !get(rec, "by").is_string()) continue;
    S kw = _words(k);
    int weight = (int)std::count_if(kw.begin(), kw.end(), [](const std::string& w) { return !in(w, STOP); }); // "a cowboy" is no longer than "skeleton"
    for (auto* list : {&all, &cw}) { // the words as typed first, then without the colour words
      int ls = (int)list->size(), ks = (int)kw.size();
      for (int i = 0; i < ls - ks + 1; i++) {
        if (!(weight > 0 && (weight > heavy || (weight == heavy && (*list)[i] > span[0])))) continue;
        bool same = true;
        for (int x = 0; x < ks && same; x++) same = words[(*list)[i + x]] == kw[x];
        if (same && !_inside(words, (*list)[i], (*list)[i + ks - 1] - (*list)[i] + 1, tags)) {
          base = k, heavy = weight;
          span.assign(list->begin() + i, list->begin() + i + ks);
        }
      }
    }
  }
  for (int j : span) free[j] = false;
  S say; // phrases compose() acts on: parts to wear, face words, an archetype's body words
  auto in_span = [&](int j) { return std::find(span.begin(), span.end(), j) != span.end(); };
  for (int j = span.empty() ? 0 : span[0]; j < (span.empty() ? 0 : span.back()); j++)
    if (!in_span(j) && COLOURS.contains(words[j])) // its garment is the next base word
      say.push_back(words[j] + " " + words[*std::find_if(span.begin(), span.end(), [&](int x) { return x > j; })]);
  struct Found { std::string phrase; Json ms; int end; };
  std::vector<Found> found;
  for (int i = 0; i < n;) {
    int step = 1;
    for (int size : {3, 2, 1}) {
      if (i + size > n || !std::all_of(free.begin() + i, free.begin() + i + size, [](bool f) { return f; }) || _inside(words, i, size, tags)) continue;
      std::string phrase = join(S(words.begin() + i, words.begin() + i + size), " ");
      Json ms = _meanings(d, phrase, "streamer");
      if (!ms.empty()) {
        found.push_back({phrase, ms, i + size});
        for (int j = i; j < i + size; j++) free[j] = false;
        step = size;
        break;
      }
    }
    i += step;
  }
  int noun = -1; // with no preset: the last thing-word with a body is the base, the others describe it
  for (int f = 0; f < (base == "" ? (int)found.size() : 0); f++)
    for (auto& m : found[f].ms)
      if (get(m, "kind") == "noun" && get(m, "body", "") != "") { noun = f; break; }
  std::vector<std::pair<Json, int>> effects;
  S senses, without;
  Json found_j = Json::array(); // each dictionary phrase and the meaning it took (the editor's simulator shows them)
  for (int f = 0; f < (int)found.size(); f++) {
    const Json& ms = found[f].ms;
    Json m;
    for (auto& x : ms)
      if ((get(x, "kind") == "noun") == (f == noun)) { m = x; break; }
    if (m.is_null()) m = ms[0];
    if (ms.size() > 1) senses.push_back(found[f].phrase + ": " + str(get(m, "sense", get(m, "kind", ""))));
    if (f == noun) base = found[f].phrase, say.push_back(str(m["body"]));
    for (const char* k : {"attach", "swap", "remove", "face", "say"})
      if (has(m, k)) say.push_back(str(m[k]));
    for (auto& g : get(m, "gear", Json::array())) {
      std::string part = _tag_part(str(g));
      if (f != noun && get(m, "kind") == "noun" && (part == "head" || part == "hair")) continue; // a thing-word describing another lends only what can be worn
      if (part == "") without.push_back(str(g));
      else say.push_back(str(g) + (part == "hair" ? " hair" : ""));
    }
    effects.push_back({m, found[f].end});
    found_j.push_back({{"phrase", found[f].phrase}, {"meaning", m}, {"meanings", ms.size()}});
  }
  std::u32string text = u32(key); // the base preset's words come out; dictionary words stay
  for (int j = n - 1; j >= 0; j--)
    if (in_span(j)) text.replace(toks[j].s, toks[j].e - toks[j].s, toks[j].e - toks[j].s, U' ');
  Json rec = compose(u8(text) + (say.empty() ? "" : ", " + join(say, ", ")), get(presets, base, Json::object()));
  Json out = {{"rec", rec}, {"base", base}, {"without", arr(without)}, {"unknown", Json::array()}, {"ask", Json::array()}, {"found", found_j}};
  if (empty(rec)) {
    for (auto& w : words)
      if (!in(w, STOP)) out["unknown"].push_back(w);
    for (auto& w : out["unknown"])
      if (!json_in(w, d["none"])) out["ask"].push_back(w);
    out["note"] = "Nothing to build from: no character word in the prompt";
    return out;
  }
  const Json& index = read_ref(INDEX, Json::array());
  Json info = Json::object();
  for (auto& e : index)
    if (get(e, "path") == rec["actor"]) info = e;
  Json parts = parts_of(str(rec["actor"]), rec["swap"]);
  Json bare = get(info, "skin", Json::array());
  bool on_skin = false;
  for (auto& t : get(info, "tags", Json::array())) on_skin |= json_in(t, get(d, "colour_on_skin", Json::array()));
  auto reach = [&](const Json& nouns) { // the parts these garment nouns reach on this streamer
    Json out = Json::array();
    for (auto& p : parts) {
      std::string part = str(p);
      if (!on_skin && in(part, bare)) continue;
      bool hit = false;
      for (auto& g : nouns)
        for (auto& s : GROUPS[str(g)]) hit |= begins_with(part, str(s));
      if (hit) out.push_back(part);
    }
    return out;
  };
  Json outfit = reach(OUTFIT);
  if (on_skin) {
    for (auto& p : reach(Json::array({"skin"}))) outfit.push_back(p);
    for (auto& p : bare) outfit.push_back(p);
  }
  std::map<std::string, bool> known; // dictionary words and the words they said for compose(): never "not understood"
  for (auto& f : found)
    for (auto& w : _words(f.phrase)) known[w] = true;
  for (auto& f : say)
    for (auto& w : _words(f)) known[w] = true;
  S missed;
  for (auto& w : rec["missed"])
    if (!known.count(str(w))) missed.push_back(str(w));
  for (auto& w : missed) // a colour word compose() found no garment for: the main outfit
    if (COLOURS.contains(w))
      for (auto& p : outfit) rec["tints"][str(p)] = paint(str(COLOURS[w]));
  missed.erase(std::remove_if(missed.begin(), missed.end(), [](const std::string& w) { return COLOURS.contains(w); }), missed.end());
  float grow[3] = {1, 1, 1};
  const Json& personas = read_ref(PERSONAS, Json::object());
  for (auto& [m, end] : effects) {
    if (has(m, "tint")) { // onto the garment named right after it ("crimson robe"), else the main outfit
      Json on = outfit;
      for (int j : {end, end + 1})
        if (j < n && GROUPS.contains(words[j])) {
          on = reach(Json::array({words[j]}));
          auto it = std::find(missed.begin(), missed.end(), words[j]);
          if (it != missed.end()) missed.erase(it);
          break;
        }
      for (size_t p = 0; p < on.size(); p++) {
        std::string c = str(m["tint"]) != "rainbow" ? str(m["tint"])
                                                    : to_html(from_hsv((float)((double)p / std::max(1.0, (double)on.size())), 0.7f, 0.8f));
        rec["tints"][str(on[p])] = paint(begins_with(c, "#") ? c : "#" + c);
      }
    }
    Json mat = get(get(d, "materials", Json::object()), str(get(m, "material", "")), Json::object());
    if (has(mat, "tint")) // a whole statue, skin and all
      for (auto& p : parts) rec["tints"][str(p)] = paint(str(mat["tint"]));
    if (truthy(get(mat, "glow", false))) rec["swap"]["glow"] = true;
    Json sc = get(m, "scale");
    if (sc.is_array() && sc.size() == 3)
      for (int k = 0; k < 3; k++) grow[k] *= sc[k].get<float>();
    Json mood = get(m, "mood", "");
    if (mood.is_string() && has(personas, str(mood))) rec["persona"] = mood;
  }
  bool one = true;
  for (int k = 0; k < 3; k++) {
    grow[k] = std::clamp(grow[k], SCALE_MIN[k], SCALE_MAX[k]);
    one &= approx(grow[k], 1.0f);
  }
  if (!one) rec["swap"]["scale"] = {snappedf(grow[0], 0.01), snappedf(grow[1], 0.01), snappedf(grow[2], 0.01)};
  rec.erase("missed");
  rec["by"] = "words";
  out["rec"] = rec;
  out["unknown"] = arr(missed);
  for (auto& w : missed)
    if (!in(w, d["none"])) out["ask"].push_back(w);
  S said;
  if (base != "") said.push_back(base);
  for (auto& f : found)
    if (f.phrase != base) said.push_back(f.phrase);
  std::string chunk;
  for (int j = 0; j <= n; j++) { // the words compose() acted on, in runs ("top hat")
    if (j < n && free[j] && !in(words[j], STOP) && std::find(missed.begin(), missed.end(), words[j]) == missed.end())
      chunk += (chunk != "" ? " " : "") + words[j];
    else if (chunk != "")
      said.push_back(chunk), chunk = "";
  }
  out["base"] = base;
  out["note"] = "Built: " + join(said, " + ") + (missed.empty() ? "" : ". Did not understand: " + join(missed, ", ")) +
                (without.empty() ? "" : ". Without: " + join(without, ", ") + " (requested)") + (senses.empty() ? "" : " (" + join(senses, "; ") + ")");
  return out;
}

Json dictionary() {
  Json d = read(WORDS, Json::object());
  Json l = read(LEARNED, Json::object());
  if (!l.is_object()) l = Json::object();
  Json words = get(d, "words", Json::object());
  Json learned = get(l, "words", Json::object());
  for (auto& [k, v] : learned.items()) words[k] = v;
  d["words"] = words;
  d["none"] = get(l, "none", Json::array());
  return d;
}

Json _meanings(const Json& d, const std::string& phrase, const std::string& area, int depth) {
  Json e = get(d["words"], phrase);
  Json list = e.is_array() ? e : e.is_object() ? Json::array({e}) : Json::array();
  Json out = Json::array();
  for (auto& m : list) {
    if (!m.is_object() || get(m, "area", area) != area) continue;
    if (has(m, "same_as")) {
      Json root = depth < 3 ? _meanings(d, str(m["same_as"]), area, depth + 1) : Json::array();
      if (root.empty()) root = Json::array({{{"kind", "adjective"}, {"sense", m["same_as"]}, {"say", m["same_as"]}}});
      for (auto& r : root) out.push_back(r);
    } else {
      out.push_back(m);
    }
  }
  return out;
}

bool understood(const std::string& area, const std::string& key) {
  if (area == "streamer") { // the keyword engine knows every word (or was already told it cannot place it)
    Json b = build(key);
    return !empty(b["rec"]) && b["ask"].empty();
  }
  if (area == "game" && !Mech::resolve(key)["words"].empty()) return true; // the genre words built it
  S words;
  for (auto& [k, v] : COLOURS.items()) words.push_back(k);
  for (auto& [k, v] : GROUPS.items()) words.push_back(k);
  for (auto& e : read_ref(INDEX, Json::array())) {
    std::string kind = str(get(e, "kind", ""));
    if (kind == "prop" || (area == "game" && in(kind, {"level_piece", "enemy", "critter", "pickup"})))
      for (auto& w : split(str(e["name"]), "_")) words.push_back(w);
  }
  for (auto& [k, rec] : ref(read_ref(PROMPTS, Json::object()), area).items()) {
    for (auto& t : strs(get(rec, "tags", Json::array()))) words.push_back(t);
    for (const char* where : {"world", "sandbox"})
      for (auto& b : get(get(rec, where, Json::object()), "biomes", Json::array())) words.push_back(str(get(b, "name")));
  }
  std::map<std::string, bool> known;
  for (auto& w : _words(join(words, " "))) known[w] = true;
  for (auto& w : _words(key))
    if (!in(w, STOP) && !known.count(trim_suffix(w, "'s"))) return false;
  return true;
}

// ---------- Worker's answers: untrusted data ----------
static Json _part_tints(const Json& entry, const std::string& colour) {
  Json tints = Json::object();
  if (colour != "")
    for (auto& [part, c] : ref(entry, "parts").items()) tints[part] = colour;
  return tints;
}

Json clean(const std::string& area, const Json& a0) {
  Json a = a0.is_object() ? a0 : Json::object();
  Json out = {{"missing", Json::array()}};
  for (auto& m : get(a, "missing").is_array() ? a["missing"] : Json::array())
    if (_text(m, 60) != "" && out["missing"].size() < 3) out["missing"].push_back(_text(m, 60));
  std::map<std::string, Json> models; // index name -> entry
  for (auto& e : read_ref(INDEX, Json::array())) models[str(get(e, "name", ""))] = e;
  auto model = [&](const Json& p, size_t most) {
    auto it = p.is_object() ? models.find(_text(get(p, "model"), most)) : models.end();
    return it != models.end() ? it->second : Json::object();
  };
  if (area == "streamer") {
    out["rewrite"] = _text(get(a, "rewrite"), 150); // the pre-generated presets' shape (pregen_build.gd)
    if (get(a, "words").is_array()) out["words"] = _clean_words(a["words"]);
  } else if (area == "room") {
    out["remove"] = Json::array(); // template furniture that does not fit: only names in the current room, never the setup
    Json here = Json::array();
    for (auto& it : get(_room_now(), "items", Json::array())) here.push_back(_item_name(it));
    for (auto& r : get(a, "remove").is_array() ? a["remove"] : Json::array()) {
      std::string n = _text(r, 40);
      if (in(n, here) && n != "" && !in(n, ROOM_KEEP) && !in(n, out["remove"])) out["remove"].push_back(n);
    }
    out["wall"] = _colour(get(a, "wall"));
    out["floor"] = _colour(get(a, "floor"));
    out["props"] = Json::array();
    for (auto& p : get(a, "props").is_array() ? a["props"] : Json::array()) {
      Json e = model(p, 60);
      if (get(e, "kind") == "prop" && out["props"].size() < 6) // on the floor behind the streamer, never in front of the webcam
        out["props"].push_back({{"glb", e["path"]}, {"p", {_num(get(p, "x"), -2.0, 2.0), 0.0, _num(get(p, "z"), -2.2, -0.8)}},
                                {"yaw", _num(get(p, "yaw"), -180.0, 180.0)}, {"scale", 1.0}, {"c", _part_tints(e, _colour(get(p, "c")))}});
    }
  } else if (area == "game") {
    out["title"] = to_upper(_text(get(a, "title"), 24));
    out["sky"] = _colour(get(a, "sky"));
    out["genre"] = to_lower(_text(get(a, "genre"), 20)) == "block sandbox" ? "Block sandbox" : "Walking sim";
    out["palette"] = Json::object(); // block sandbox: block name -> colour, only blocks that exist (game/sandbox/blocks.json)
    Json blocks = Json::array();
    for (auto& b : get(read_ref("res://game/sandbox/blocks.json", Json::object()), "blocks", Json::array()))
      if (!in(str(get(b, "name")), {"air", "water", "deepstone"})) blocks.push_back(get(b, "name"));
    for (auto& b : get(a, "blocks").is_array() ? a["blocks"] : Json::array()) {
      std::string n = b.is_object() ? replace_all(to_lower(_text(get(b, "name"), 30)), " ", "_") : "";
      if (in(n, blocks) && _colour(get(b, "c")) != "" && out["palette"].size() < 8) out["palette"][n] = _colour(get(b, "c"));
    }
    out["biomes"] = Json::array();
    for (auto& b : get(a, "biomes").is_array() ? a["biomes"] : Json::array())
      if (b.is_object() && out["biomes"].size() < 4)
        out["biomes"].push_back({{"name", to_lower(_text(get(b, "name"), 30))}, {"ground", _colour(get(b, "ground"))}});
    out["add"] = Json::array();
    for (auto& p : get(a, "add").is_array() ? a["add"] : Json::array()) {
      Json e = model(p, 60);
      if (in(str(get(e, "kind")), {"level_piece", "enemy", "critter", "pickup", "prop"}) && out["add"].size() < 6)
        out["add"].push_back({{"glb", e["path"]}, {"scale", {1.0, 1.0}}, {"w", _num(get(p, "w"), 0.1, 5.0)}});
    }
  }
  return out;
}

static bool approx_d(double a, double b) {
  if (a == b) return true;
  double tol = std::max(0.00001 * std::fabs(a), 0.00001);
  return std::fabs(a - b) < tol;
}

Json _clean_words(const Json& items, size_t most) {
  std::map<std::string, std::string> tags;
  std::map<std::string, bool> bodies;
  for (auto& e : read_ref(INDEX, Json::array())) {
    if (get(e, "kind") == "streamer_part") {
      for (auto& t : e["tags"]) tags[str(t)] = str(e["part"]);
    } else if (get(e, "kind") == "actor" && get(e, "rig") == "humanoid") {
      for (auto& t : get(e, "tags", Json::array())) bodies[str(t)] = true;
    }
  }
  Json d = dictionary();
  auto known = [&](const std::string& w) {
    return tags.count(w) || bodies.count(w) || d["words"].contains(w) || COLOURS.contains(w) || GROUPS.contains(w) || in(w, FACE_WORDS);
  };
  const Json& personas = read_ref(PERSONAS, Json::object());
  static const std::regex word_re("^[a-z][a-z' -]*$");
  Json out = Json::array();
  for (size_t i = 0; i < std::min(most, items.size()); i++) { // a live answer: at most 8 words
    const Json& it = items[i];
    if (!it.is_object()) continue;
    std::string word = to_lower(_text(get(it, "word"), 30)), kind = to_lower(_text(get(it, "kind"), 12)), sense = to_lower(_text(get(it, "sense"), 30));
    if (!std::regex_search(word, word_re) || d["words"].contains(word)) continue; // an answer never redefines a dictionary word
    Json gear = Json::array();
    for (auto& g : get(it, "missing").is_array() ? it["missing"] : Json::array()) {
      std::string slot = g.is_object() ? to_lower(_text(get(g, "slot"), 12)) : "", gname = g.is_object() ? to_lower(_text(get(g, "name"), 40)) : "";
      if (in(slot, SLOTS) && gname != "" && gear.size() < 3) gear.push_back({{"slot", slot}, {"name", gname}, {"look", _text(get(g, "look"), 160)}});
    }
    Json m = Json::object();
    if (kind == "same") {
      std::string root = to_lower(_text(get(it, "same_as"), 40));
      if (known(root)) m = {{"same_as", root}};
    } else if (kind == "adjective") {
      m = {{"kind", "adjective"}, {"sense", sense}};
      std::string attach = to_lower(_text(get(it, "attach"), 40));
      if (attach != "" && !tags.count(attach)) continue; // a mapping onto a part nothing has: rejected
      if (attach != "") m["attach"] = attach + (tags[attach] == "hair" ? " hair" : "");
      if (_colour(get(it, "tint")) != "") m["tint"] = _colour(get(it, "tint"));
      double s = get(it, "scale").is_number() ? _num(it["scale"], 0.8, 1.25) : 1.0;
      if (!approx_d(s, 1.0)) m["scale"] = {s, s, s};
      if (has(get(d, "materials", Json::object()), _text(get(it, "material"), 20))) m["material"] = _text(get(it, "material"), 20);
      if (has(personas, _text(get(it, "mood"), 20))) m["mood"] = _text(get(it, "mood"), 20);
      if (m.size() <= 2) m = Json::object();
    } else if (kind == "noun" || kind == "gear") {
      S body;
      if (kind == "noun")
        for (auto& w : _words(_text(get(it, "body"), 80)))
          if (bodies.count(w)) body.push_back(w);
      Json wears = Json::array();
      for (auto& g : get(it, "gear").is_array() ? it["gear"] : Json::array())
        if (tags.count(to_lower(_text(g, 40)))) wears.push_back(to_lower(_text(g, 40)));
      for (auto& g : gear) wears.push_back(g["name"]); // still to be built: used as soon as a part with that name exists
      if (!body.empty() || !wears.empty()) {
        Json six = Json::array();
        for (size_t k = 0; k < std::min<size_t>(6, wears.size()); k++) six.push_back(wears[k]);
        m = {{"kind", "noun"}, {"sense", sense}, {"body", join(body, " ")}, {"gear", six}};
      }
    } else if (kind == "none") {
      m = {{"none", true}};
    }
    if (!m.empty()) out.push_back({{"word", word}, {"kind", kind}, {"meaning", m}, {"gear", gear}});
  }
  return out;
}

void learn(const std::string& area, const Json& items) {
  Json l = read(LEARNED, Json::object());
  if (!l.is_object()) l = Json::object();
  Json words = get(l, "words", Json::object()), none = get(l, "none", Json::array());
  for (auto& it : items) {
    if (it["kind"] == "none") {
      if (!json_in(it["word"], none)) none.push_back(it["word"]);
    } else {
      Json m = it["meaning"];
      if (!has(m, "same_as") && !has(m, "area")) m["area"] = area;
      words[str(it["word"])] = Json::array({m});
    }
    for (auto& g : it["gear"]) _queue_gear(area, g, str(it["word"]));
  }
  l["words"] = words;
  l["none"] = none;
  write(LEARNED, l);
}

void _queue_gear(const std::string& area, const Json& g, const std::string& word) {
  Json asked = read(REQUESTS, Json::array());
  Json* same = nullptr;
  for (auto& r : asked)
    if (!same && r.is_object() && get(r, "gear") == g["name"] && get(r, "slot") == g["slot"]) same = &r;
  if (!same)
    asked.push_back({{"area", area}, {"gear", g["name"]}, {"slot", g["slot"]}, {"look", g["look"]}, {"words", Json::array({word})}, {"time", datetime_now()}});
  else if (!json_in(word, (*same)["words"]))
    (*same)["words"].push_back(word);
  write(REQUESTS, asked);
}

void _queue_words(const std::string& area, const Json& words, const std::string& prompt) {
  Json asked = read(REQUESTS, Json::array());
  Json fresh = Json::array();
  for (auto& w : words) {
    bool old = false;
    for (auto& r : asked) old |= r.is_object() && get(r, "word") == w && get(r, "area") == area;
    if (!old) fresh.push_back(w);
  }
  for (auto& w : fresh) asked.push_back({{"area", area}, {"word", w}, {"prompt", left(prompt, 150)}, {"time", datetime_now()}});
  if (!fresh.empty()) write(REQUESTS, asked);
}

std::string ask_text(const std::string& area, const std::string& prompt) {
  if (area != "streamer") return norm(prompt);
  Json b = build(norm(prompt));
  return "base: " + (str(b["base"]) != "" ? str(b["base"]) : "none") + "; unknown words: " + join(strs(b["ask"]), ", ");
}

Json from_ai(const std::string& area, std::string prompt, const Json& answer) {
  prompt = censor(prompt);
  Json a = clean(area, answer);
  Json lib = read(PROMPTS, Json::object());
  Json rec = Json::object();
  std::string by = answer.is_object() && get(answer, "by") == "desk" ? "desk" : "claude";
  if (area == "streamer") {
    if (has(a, "words")) { // an answer about unknown words only: it teaches the dictionary; the streamer is rebuilt, not saved
      if (a["words"].empty()) return Json::object();
      learn("streamer", a["words"]);
      Json b = build(norm(prompt));
      if (!empty(b["rec"])) {
        b["rec"]["prompt"] = left(prompt, 150);
        b["rec"]["by"] = by;
        b["rec"]["note"] = b["note"];
      }
      return b["rec"];
    }
    rec = compose(norm(str(a["rewrite"])));
  } else if (area == "room") {
    rec = _room_now();
    if (!empty(rec)) {
      Json kept = Json::array();
      for (auto& it : rec["items"])
        if (!json_in(_item_name(it), a["remove"])) kept.push_back(it);
      rec["items"] = kept;
    }
    for (auto& it : has(rec, "items") ? rec["items"] : Json::array()) {
      if (!has(it, "glb") && it["p"][1].get<double>() < 0.0 && a["floor"] != "") it["c"] = a["floor"];
      else if (!has(it, "glb") && it["s"][1].get<double>() >= 2.0 && a["wall"] != "") it["c"] = a["wall"];
    }
    if (!empty(rec))
      for (auto& p : a["props"]) rec["items"].push_back(p);
  } else if (area == "game") {
    rec = _game_base(lib, str(a["genre"]));
    if (a["genre"] == "Block sandbox" && !empty(rec)) { // its own biomes and block colours, a world of its own
      Json picked = Json::array();
      for (auto& b : rec["sandbox"]["biomes"])
        for (auto& p : a["biomes"])
          if (p["name"] == get(b, "name")) { picked.push_back(b); break; }
      if (!picked.empty()) rec["sandbox"]["biomes"] = picked;
      Json pal = get(rec["sandbox"], "palette", Json::object());
      for (auto& [k, v] : a["palette"].items()) pal[k] = v;
      rec["sandbox"]["palette"] = pal;
      rec["sandbox"]["seed"] = posmod(gd_hash(norm(prompt)), 100000);
      a["biomes"] = Json::array();
    }
    Json kept = Json::array();
    for (auto& pick : a["biomes"]) {
      // Godot's filter keeps references: a biome of this record is changed in place, a borrowed one is a fresh copy
      Json* mine = nullptr;
      if (rec.is_object() && rec.contains("world") && rec["world"].contains("biomes"))
        for (auto& b : rec["world"]["biomes"])
          if (!mine && get(b, "name") == pick["name"]) mine = &b;
      Json borrowed;
      if (!mine)
        for (auto& [k, r] : ref(lib, "game").items()) {
          for (auto& b : get(get(r, "world", Json::object()), "biomes", Json::array()))
            if (get(b, "name") == pick["name"]) { borrowed = b; break; }
          if (!borrowed.is_null()) break;
        }
      Json* b = mine ? mine : borrowed.is_null() ? nullptr : &borrowed;
      if (b && !json_in(*b, kept)) {
        if (pick["ground"] != "") (*b)["ground"] = pick["ground"];
        for (auto& p : a["add"]) (*b)["props"].push_back(p);
        kept.push_back(*b);
      }
    }
    if (!kept.empty()) rec["world"]["biomes"] = kept;
    for (const char* k : {"title", "sky"})
      if (a[k] != "" && !empty(rec)) rec[k] = a[k];
  }
  if (empty(rec)) return Json::object();
  calm(rec);
  rec["prompt"] = left(prompt, 150);
  if (area == "streamer") rec["rewrite"] = a["rewrite"];
  rec["by"] = by; // desk: answered by a Worker session (tools/desk.py), kept for review
  if (std::string error = save_record(area, norm(prompt), rec); !error.empty()) {
    log_line("cannot save answer: %s", error.c_str());
    return Json::object();
  }
  if (!a["missing"].empty()) {
    Json asked = read(REQUESTS, Json::array());
    asked.push_back({{"area", area}, {"prompt", left(prompt, 150)}, {"rewrite", get(a, "rewrite", "")}, {"missing", a["missing"]}, {"by", by},
                     {"time", datetime_now()}});
    write(REQUESTS, asked);
  }
  return rec;
}

Json& calm(Json& rec) {
  if (get(rec, "genre", "") != "Walking sim") return rec;
  std::map<std::string, bool> enemy;
  for (auto& e : read_ref(INDEX, Json::array()))
    if (get(e, "kind") == "enemy") enemy[str(e["path"])] = true;
  auto keep = [&](Json& list) {
    Json out = Json::array();
    for (auto& p : list)
      if (!enemy.count(str(get(p, "glb", "")))) out.push_back(p);
    list = out;
  };
  if (has(rec, "world") && has(rec["world"], "biomes"))
    for (auto& b : rec["world"]["biomes"]) keep(b["props"]);
  if (has(rec, "items")) keep(rec["items"]);
  return rec;
}

Json _game_base(const Json& lib, const std::string& genre, bool now) {
  Json games = get(lib, "game", Json::object());
  Json cur = get(games, str(get(get(lib, "current", Json::object()), "game", "")), Json::object());
  if (now && !empty(cur) && get(cur, "genre", "Walking sim") == genre) return cur; // a game built from words is current but not saved
  const auto& fixtures = read_ref("res://library/catalog/mechanic_fixture_games.json", Json::object());
  const std::string base = genre == "Walking sim" ? "endless walking simulator through meadows, forests and ruins" :
                           genre == "Block sandbox" ? "endless block world to mine, craft and build in" : "";
  if (!base.empty() && fixtures.contains(base)) return fixtures[base];
  std::vector<Json> same;
  for (auto& [k, r] : games.items())
    if (get(r, "genre", "Walking sim") == genre) same.push_back(r);
  godot_sort(same, [](const Json& x, const Json& y) { return !has(x, "by") && has(y, "by"); });
  return same.empty() ? Json::object() : same[0];
}

Json _room_now() {
  const Json& lib = read_ref(PROMPTS, Json::object());
  return get(get(lib, "room", Json::object()), str(get(get(lib, "current", Json::object()), "room", "")), Json::object());
}

std::string _item_name(const Json& it) {
  if (has(it, "glb")) {
    std::string f = str(it["glb"]);
    f = f.substr(f.rfind('/') == std::string::npos ? 0 : f.rfind('/') + 1);
    return f.rfind('.') == std::string::npos ? f : f.substr(0, f.rfind('.'));
  }
  if (!has(it, "s") || !it["s"].is_array() || it["s"].empty()) return "";
  double lo = 1e300;
  for (auto& v : it["s"]) lo = std::min(lo, v.get<double>());
  return lo <= 0.02 ? "posters" : "";
}

bool is_local(const std::string& area, const Json& rec) {
  return area == "streamer" && get(rec, "by", has(rec, "swap") && has(rec, "prompt") ? "local" : "") == "local";
}

bool desk_alive() {
  std::error_code ec;
  fs::path alive = path_of(ROOT + "/desk/alive");
  auto t = fs::last_write_time(alive, ec);
  return !ec && std::chrono::duration<double>(fs::file_time_type::clock::now() - t).count() < 90;
}

void desk_withdraw() {
  std::error_code ec;
  for (auto& e : fs::directory_iterator(path_of(ROOT + "/desk/in"), ec)) fs::remove(e.path(), ec);
}

bool no_answer(const std::string& area, const std::string& prompt) {
  return in(norm(prompt), ref(ref(read_ref(PROMPTS, Json::object()), "no_answer"), area));
}

void mark_no_answer(const std::string& area, const std::string& prompt) {
  std::string error = update_prompts([&](Json& lib, bool&) -> std::string {
    lib["no_answer"] = get(lib, "no_answer", Json::object());
    Json keys = get(lib["no_answer"], area, Json::array());
    std::string key = norm(prompt);
    if (!in(key, keys)) keys.push_back(key);
    lib["no_answer"][area] = std::move(keys);
    return "";
  });
  if (!error.empty()) log_line("cannot mark missing answer: %s", error.c_str());
}

std::string _text(const Json& v, size_t most) {
  std::u32string out = u32(left(str(v), most));
  for (auto& c : out) c = c >= 32 && c != 127 ? c : U' ';
  return censor(join(split(u8(out), " "), " ")); // every string of Worker's answer (titles, rewrite, missing...)
}

double _num(const Json& v, double lo, double hi) { return v.is_number() ? std::clamp(v.get<double>(), lo, hi) : (lo + hi) * 0.5; }

std::string _colour(const Json& v) {
  std::string s = to_lower(strip_edges(str(v)));
  if (COLOURS.contains(s)) return str(COLOURS[s]);
  return ulen(s) == 7 && begins_with(s, "#") && is_valid_hex_number(s.substr(1)) ? s : "";
}

std::string persona_for(const Json& tags) {
  std::string best;
  int best_hits = -1;
  for (auto& [id, p] : read_ref(PERSONAS, Json::object()).items()) {
    int hits = 0;
    for (auto& t : tags) hits += json_in(t, get(p, "fits", Json::array()));
    if (hits > best_hits) best_hits = hits, best = id;
  }
  return best;
}

Json voice_for(const Json& tags) {
  for (auto& v : VOICES) {
    bool all = true;
    for (auto& t : v[0]) all = all && json_in(t, tags);
    if (all) return v[1];
  }
  return "";
}

void set_current(const std::string& area, const std::string& prompt) {
  const std::string key = norm(prompt);
  std::string error = update_prompts([&](Json& lib, bool& changed) -> std::string {
    const Json& current = ref(lib, "current");
    const std::string selected = area == "game" && !genre_saved_key(ref(lib, "game"), key, "shared_game").empty() ?
                                 strip_edges(left(censor(prompt), 150)) : key;
    changed = ref(current, area) != selected;
    if (changed) lib["current"][area] = selected;
    return "";
  });
  if (!error.empty()) log_line("cannot set current prompt: %s", error.c_str());
}

// ---------- background work (new in Ore): a record's "match" {part: 0-100} and "seen"; jobs out, judged answers in ----------
Json part_names(const std::string& area, const Json& rec) {
  Json out = Json::array();
  auto add = [&](const std::string& p) { if (p != "" && !in(p, out)) out.push_back(p); };
  if (area == "streamer" && get(rec, "actor").is_string()) {
    for (auto& p : parts_of(str(rec["actor"]), get(rec, "swap", Json::object()))) add(str(p));
    add("body");
  } else if (area == "room") {
    for (auto& it : get(rec, "items", Json::array())) add(_item_name(it));
    add("shell"); // the plain boxes: walls, floor, shelves
  }
  return out;
}

bool replaces(int old_score, int new_score) { return new_score >= old_score + 3 || (old_score < 80 && new_score >= 80); }

std::string work_dir(const std::string& sub) { return path_of(_at(std::string(HOME) + "/work/" + sub, true)); }

static int score_of(const Json& v) { return v.is_number() ? std::clamp((int)std::lround(v.get<double>()), 0, 100) : -1; }

static Json part_value(const std::string& area, const Json& rec, const std::string& part) {
  if (area == "streamer") return part == "body" ? get(rec, "actor") : get(get(rec, "swap", Json::object()), part, get(rec, "actor"));
  Json shell = Json::array();
  for (auto& it : get(rec, "items", Json::array())) {
    if (part != "shell" && _item_name(it) == part) return it;
    if (_item_name(it) == "") shell.push_back(it);
  }
  return part == "shell" ? shell : Json();
}

static bool set_part(const std::string& area, Json& rec, const std::string& part, const Json& v) {
  if (area == "streamer") {
    if (!v.is_string()) return false;
    if (part == "body") rec["actor"] = v;
    else rec["swap"][part] = v;
    return true;
  }
  Json out = Json::array();
  bool done = false;
  for (auto& it : get(rec, "items", Json::array())) {
    std::string n = _item_name(it);
    if (part == "shell" ? n == "" : (!done && n == part)) {
      if (part != "shell") out.push_back(v);
      done = true;
    } else {
      out.push_back(it);
    }
  }
  if (part == "shell") {
    if (!v.is_array()) return false;
    for (auto& it : v) out.push_back(it);
  } else if (!v.is_object() || !done) {
    return false;
  }
  rec["items"] = out;
  return true;
}

static std::string job_id(const std::string& area, const std::string& key, const std::string& part, int tries) {
  uint64_t h = 1469598103934665603ull; // FNV-1a of area|prompt|part (|try from the 2nd): the same job keeps its id
  for (unsigned char c : area + "|" + key + "|" + part + (tries > 1 ? "|" + std::to_string(tries) : "")) h = (h ^ c) * 1099511628211ull;
  char id[17];
  snprintf(id, sizeof id, "%016llx", (unsigned long long)h);
  return id;
}

static void job(const std::string& area, const std::string& prompt, const Json& rec, const std::string& part, const char* prio, int tries = 1) {
  if (area == "streamer" && head_own(part)) return; // drawn from the head model: its own answer would change nothing on screen
  std::string id = job_id(area, norm(prompt), part, tries);
  for (const char* f : {"in", "taken", "made", "out", "done"})
    if (fs::exists(work_dir(std::string(f) + "/" + id + ".json"))) return;
  Json match = get(rec, "match", Json::object());
  Json old = area == "game" ? Json{{"value", nullptr}, {"score", 0}} : part == "" ? Json{{"value", rec}, {"score", 0}} : Json{{"value", part_value(area, rec, part)}, {"score", score_of(get(match, part))}};
  Json j = {{"id", id}, {"area", area}, {"prompt", left(censor(prompt), 150)}, {"part", part}, {"old", old}, {"prio", prio}};
  if (tries > 1) j["try"] = tries;
  std::error_code ec;
  fs::create_directories(work_dir("in"), ec);
  write_atomic(work_dir(std::string("in/") + id + ".json"), json_text(j, "\t"));
}

static void queue_game_parts(const std::string& prompt) {
  for (auto& m : get(read(Mech::plan_path(prompt), Json::object()), "missing", Json::array()))
    if (str(m) != "") job("game", prompt, Json::object(), str(m), "new");
}

void plan(const std::string& area, const std::string& prompt, const Json& res) {
  std::string key = norm(prompt), st = str(get(res, "status"));
  if (dry || key == "") return;
  if (area == "game") {
    if (st == "exact") return;
    Mech::skeleton(prompt);
    queue_game_parts(prompt);
    return;
  }
  if (area != "streamer" && area != "room") return;
  const Json& rec = ref(res, "rec");
  if (st == "exact" && get(rec, "customised") == true) return;
  Json parts = part_names(area, rec), match = get(rec, "match", Json::object());
  // a closest record is someone else's; seeded estimates (match_est) still get one unseen-prompt round
  bool seen = (st == "exact" || st == "composed") && get(rec, "seen") == true && get(rec, "match_est") != true;
  for (auto& p : parts) seen = seen && score_of(get(match, str(p))) >= 0;
  if (!seen) return job(area, prompt, rec, "", "new");
  for (auto& p : parts) {
    int s = score_of(match[str(p)]);
    if (s < 80) job(area, prompt, rec, str(p), "high");
    else if (s <= 90) job(area, prompt, rec, str(p), "low");
  }
}

bool wants_game_draft(const std::string& prompt) {
  if (dry || !saved_game_key(prompt).empty()) return false;
  Json p = read(Mech::plan_path(prompt), Json::object());
  return get(p, "key") == norm(prompt) && get(p, "stage") == 1 &&
         get(p, "passed") == false && !p.contains("ai_draft");
}

bool save_game_draft(const std::string& prompt, const Json& answer) {
  if (!answer.is_object() || !wants_game_draft(prompt)) return false;
  std::string path = Mech::plan_path(prompt);
  Json p = read(path, Json::object()), draft = Json::object();
  for (const char* field : {"loop", "first_goal", "layout"}) {
    std::string line = strip_edges(_text(get(answer, field), 220));
    if (line.empty()) return false;
    draft[field] = line;
  }
  Json ids = get(answer, "mechanics"), data = Mech::data();
  if (!ids.is_array() || ids.size() > 8) return false;
  draft["mechanics"] = Json::array();
  for (auto& id : ids) {
    if (!id.is_string() || !data["mech"].contains(str(id)) || json_in(id, p["removed"])) return false;
    if (json_in(id, draft["mechanics"])) continue;
    draft["mechanics"].push_back(id);
    bool planned = false;
    for (auto& mech : p["mechanics"]) planned |= get(mech, "id") == id;
    if (planned) continue;
    const Json& mechanic = data["mech"][str(id)];
    Json record = get(mechanic, "record", Json::object());
    if (get(mechanic, "status") != "done" ||
        (!record.contains("any") && !record.contains(str(p["base_genre"])))) return false;
    if (!json_in(id, p["missing"])) p["missing"].push_back(id);
  }
  if (p["levels"].empty()) {
    const char* area = p["base_genre"] == "Block sandbox" ? "world: starting area" : "level: area 1, hand-built (no converted level)";
    if (!json_in(area, p["missing"])) p["missing"].push_back(area);
  }
  p["ai_draft"] = draft;
  if (!write_atomic(path_of(_at(path, true)), json_text(p, "\t"))) return false;
  queue_game_parts(prompt);
  return true;
}

// A game job's answer: its value is a record patch {"set": {<json pointer>: value}, "remove": [<pointer>], "level_file",
// "why"} on the prompt's game record (the saved one, else the record the prompt builds now). With a score, the owner's
// rule against the part's last score in "work_scores" (not "match": a game's "match" is the team match).
static Json game_answer(const Json& a, const std::string& key, const std::string& part, int score) {
  Json p = get(a, "value");
  if (!p.is_object()) return Json::object();
  Json rec = get(ref(read(PROMPTS, Json::object()), "game"), key, Json::object());
  if (rec.empty()) { // no saved record yet: the one the prompt builds, worked out with nothing written
    bool was = dry;
    dry = true, rec = get(resolve("game", str(get(a, "prompt"))), "rec", Json::object()), dry = was;
    if (rec.empty() && score >= 0 && !part.empty()) {
      Json p = read(Mech::plan_path(key), Json::object());
      std::string genre = str(get(p, "base_genre"));
      if (get(p, "ai_draft").is_object() && json_in(part, get(p, "missing", Json::array())) &&
          (genre == "Walking sim" || genre == "Block sandbox"))
        rec = _game_base(read(PROMPTS, Json::object()), genre, false);
    }
    if (rec.empty()) return Json::object();
    rec["prompt"] = left(censor(str(get(a, "prompt"))), 150), rec["by"] = "work";
  }
  Json scores = get(rec, "work_scores", Json::object());
  if (score >= 0 && part != "" && !replaces(std::max(0, score_of(get(get(scores, part, Json::object()), "score"))), score)) return Json::object();
  try {
    Json set = get(p, "set", Json::object()); // kept: a temporary's items() would dangle
    for (auto& [k, v] : set.items()) rec[Json::json_pointer(k)] = v;
    for (auto& k : get(p, "remove", Json::array())) {
      Json::json_pointer ptr(str(k));
      if (ptr.empty() || !rec.contains(ptr)) continue;
      Json& parent = rec[ptr.parent_pointer()];
      if (parent.is_array()) parent.erase(std::stoul(ptr.back()));
      else parent.erase(ptr.back());
    }
  } catch (const std::exception& e) {
    log_line("work: game answer for '%s' has a bad pointer (%s): not applied", key.c_str(), e.what());
    return Json::object();
  }
  if (get(p, "level_file").is_string()) rec["level_file"] = p["level_file"];
  if (part != "") scores[part] = {{"score", score >= 0 ? Json(score) : Json()}, {"why", _text(get(p, "why"), 300)}}, rec["work_scores"] = scores;
  log_line("work: game '%s' patched for '%s' (%s)", key.c_str(), part.c_str(), _text(get(p, "why"), 120).c_str());
  return save_record("game", key, rec) == "" ? rec : Json::object();
}

Json work_answer(const Json& a) {
  std::string area = str(get(a, "area")), part = str(get(a, "part")), key = norm(str(get(a, "prompt")));
  int score = score_of(get(a, "score"));
  if (area == "game" && key != "") return game_answer(a, key, part, score);
  if ((area != "streamer" && area != "room") || key == "" || (part != "" && score < 0)) return Json::object();
  Json rec = get(ref(read(PROMPTS, Json::object()), area), key, Json::object());
  if (get(rec, "customised") == true) return Json::object();
  if (rec.empty() && area == "streamer") { // a keyword-built streamer becomes a saved record once seen
    rec = build(key)["rec"];
    if (!rec.empty()) rec["prompt"] = left(censor(str(get(a, "prompt"))), 150), rec["by"] = "work";
  }
  if (rec.empty()) return Json::object();
  Json match = get(rec, "match", Json::object());
  if (part == "") { // a new prompt seen: its value scores every part
    Json v = get(a, "value", Json::object());
    for (auto& p : part_names(area, rec))
      if (score_of(get(v, str(p))) >= 0) match[str(p)] = score_of(v[str(p)]);
    rec["seen"] = true;
    rec.erase("match_est");
  } else {
    if (!in(part, part_names(area, rec))) return Json::object();
    bool won = replaces(std::max(0, score_of(get(match, part))), score) && set_part(area, rec, part, get(a, "value"));
    if (won && area == "room" && part != "shell" && _item_name(a["value"]) != part && _item_name(a["value"]) != "") { // a room part is named after its glb: score the new name
      if (!in(part, part_names(area, rec))) match.erase(part); // kept while duplicates of the old model remain
      part = _item_name(a["value"]);
    }
    if (won) match[part] = score;
    int now = score_of(get(match, part)), tries = std::max(1, score_of(get(a, "try")));
    if (now < 80 && tries < 3) { // still under 80: keep working on it, three tries at most
      Json r = rec;
      r["match"] = match;
      job(area, str(get(a, "prompt")), r, part, "high", tries + 1);
    } else if (now < 80) { // gave up: a job-less marker in done/ under the next try's id, so it is never queued again
      std::error_code ec;
      fs::create_directories(work_dir("done"), ec);
      std::string id = job_id(area, key, part, tries + 1);
      write_atomic(work_dir("done/" + id + ".json"), json_text({{"id", id}, {"area", area}, {"prompt", get(a, "prompt")}, {"part", part}, {"gave_up", true}, {"tries", tries}, {"score", now}}, "\t"));
    }
    if (!won) return Json::object();
  }
  rec["match"] = match;
  return save_record(area, key, rec) == "" ? rec : Json::object();
}
} // namespace Lib
