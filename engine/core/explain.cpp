// Stage 5b, new in Ore Engine (no Godot counterpart): the editor's prompt simulator. explain() runs the very resolve()
// a prompt box runs, with write() switched off, and reads back why it came out so (build()'s phrases, Mech::resolve's
// words and clashes, _closest's score). save_record() and save_word() are the owner's edits to the library files.
#include "boxes.h"
#include "log.h"
#include <functional>
#include <map>
#include <regex>

namespace Lib {
static std::string str(const Json& v) { return v.is_string() ? v.get<std::string>() : ""; }
static const Json& at(const Json& d, const std::string& k) {
  static const Json none;
  return d.is_object() && d.contains(k) ? d[k] : none;
}

std::string status_text(const std::string& area, const Json& res) {
  std::string st = res["status"];
  std::string text = st == "exact"      ? "Loaded saved " + area
                     : st == "composed" ? "Built " + area + " from existing parts and saved it"
                     : st == "closest"  ? "No exact " + area + " yet: loaded the closest and queued the request"
                                        : "New " + area + " queued: needs new parts";
  return res.contains("note") ? res["note"].get<std::string>() : text;
}

bool would_ask(const std::string& area, const std::string& prompt, const Json& res) {
  return res["status"] != "retired" && res["status"] != "ambiguous"
      && (res["status"] != "exact" || is_local(area, res["rec"])) && !understood(area, norm(prompt));
}

std::string inline_json(const Json& j) {
  std::string s;
  if (j.is_object()) {
    for (auto& [k, v] : j.items()) s += (s.empty() ? "" : ", ") + Json(k).dump() + ": " + inline_json(v);
    return "{" + s + "}";
  }
  if (j.is_array()) {
    for (auto& v : j) s += (s.empty() ? "" : ", ") + inline_json(v);
    return "[" + s + "]";
  }
  return j.dump();
}

static std::string meaning_text(const Json& m) { // "adjective (colour): tint #c8831c"
  Json rest = Json::object();
  for (auto& [k, v] : m.items())
    if (k != "kind" && k != "sense" && k != "area") rest[k] = v;
  std::string s = str(m.value("kind", Json("")));
  if (str(m.value("sense", Json(""))) != "") s += " (" + str(m["sense"]) + ")";
  for (auto& [k, v] : rest.items()) s += std::string(s.empty() ? "" : ", ") + k + " " + (v.is_string() ? str(v) : inline_json(v));
  return s;
}

Json explain(const std::string& area, const std::string& prompt) {
  std::string key = norm(prompt), clean = censor(prompt);
  Json out = {{"area", area}, {"prompt", prompt}, {"key", key}, {"lines", Json::array()}, {"words", Json::array()}, {"rec", Json::object()}};
  auto line = [&](const std::string& s) { out["lines"].push_back(s); };
  auto word = [&](const std::string& w, const std::string& what, bool known) { out["words"].push_back({{"word", w}, {"what", what}, {"known", known}}); };
  if (key == "") {
    out["status"] = "empty", out["status_line"] = "";
    line("Empty prompt: nothing would load.");
    return out;
  }
  struct Dry { // nothing written, whatever happens inside
    bool was = dry;
    Dry() { dry = true; }
    ~Dry() { dry = was; }
  } dry_run;
  Json res = resolve(area, prompt);
  std::string st = res["status"];
  out["status"] = st, out["status_line"] = status_text(area, res), out["rec"] = res["rec"], out["ask"] = would_ask(area, prompt, res);
  if (res.contains("steam")) out["steam"] = res["steam"];
  if (st == "retired" || res.contains("steam")) {
    line(out["status_line"].get<std::string>());
    return out;
  }
  if (clean != prompt) line("Censored first: \"" + clean + "\"");
  const Json& recs = at(read_ref(PROMPTS, Json::object()), area);
  if (st == "exact") {
    const std::string record = res.value("record", key);
    out["record"] = record;
    if (record == key) line("Exact record: \"" + key + "\" is in prompts.json.");
    else line("Saved game alias: \"" + key + "\" opens \"" + record + "\".");
  } else {
    line("No exact record for \"" + key + "\".");
  }
  if (area == "streamer" && st != "exact") { // build() again, as resolve() just ran it: its phrases and words
    Json b = build(norm(clean));
    std::string base = str(b["base"]);
    std::map<std::string, bool> base_words, unknown;
    for (auto& w : _words(base)) base_words[w] = true;
    for (auto& w : b["unknown"]) unknown[str(w)] = true;
    if (!b["rec"].empty()) {
      line(base != "" ? "Base: \"" + base + "\"" + (recs.contains(base) ? " (a preset record)" : " (a dictionary noun)") : "Base: none named (the body is chosen by its tags)");
      line("Body: " + str(b["rec"].value("actor", Json(""))));
    }
    std::map<std::string, std::string> said; // word -> the phrase and meaning it took
    for (auto& f : b["found"]) {
      std::string m = meaning_text(f["meaning"]) + (f["meanings"].get<int>() > 1 ? "  [chosen out of " + std::to_string(f["meanings"].get<int>()) + " meanings]" : "");
      line("\"" + str(f["phrase"]) + "\" -> " + m);
      for (auto& w : _words(str(f["phrase"]))) said[w] = "\"" + str(f["phrase"]) + "\": " + m;
    }
    for (auto& w : _words(norm(clean))) {
      if (said.count(w)) word(w, said[w], true);
      else if (unknown.count(w)) word(w, "not understood", false);
      else if (base_words.count(w)) word(w, "part of the base \"" + base + "\"", true);
      else if (json_in(w, STOP)) word(w, "filler, skipped", true);
      else if (COLOURS.contains(w)) word(w, "colour " + str(COLOURS[w]), true);
      else word(w, "a part, garment or body word (compose)", true);
    }
    for (auto& w : b["unknown"]) line("\"" + str(w) + "\" -> not understood");
    if (!b["without"].empty()) line("Without (asked for, no part built yet): " + inline_json(b["without"]));
    Json rec = b["rec"];
    for (auto& [part, from] : at(rec, "swap").items()) line("Part " + part + ": " + (from.is_string() ? str(from) : inline_json(from)));
    if (!at(rec, "tints").empty()) {
      std::map<std::string, std::string> by; // colour -> its parts
      for (auto& [part, c] : rec["tints"].items()) by[str(c)] += (by[str(c)].empty() ? "" : ", ") + part;
      for (auto& [c, parts] : by) line("Colour " + c + " on: " + parts);
    }
  }
  if (area == "game" && st != "exact") { // Mech::resolve, as Mech::game ran it: the genre words left to right
    Json d = Mech::data();
    Json r = Mech::resolve(clean, d);
    for (auto& w : r["words"]) {
      Json hit = d["keys"][str(w["word"])];
      std::string names;
      for (auto& id : hit["mechanics"]) names += (names.empty() ? "" : ", ") + str(at(at(d["mech"], str(id)), "name"));
      std::string what = (str(w["genre"]) != "" ? "genre \"" + str(w["genre"]) + "\": " : "mechanic: ") + names;
      line("\"" + str(w["word"]) + "\" -> " + what);
      word(str(w["word"]), what, true);
    }
    for (auto& x : r["dropped"]) {
      std::string what = "clash (" + str(x["group"]) + "): " + str(at(at(d["mech"], str(x["id"])), "name")) + " from \"" + str(x["word"]) +
                         "\" left out, " + str(at(at(d["mech"], str(x["by"])), "name")) + " from \"" + str(x["by_word"]) + "\" came first and won";
      line(what);
    }
    for (auto& w : r["unknown"]) line("\"" + str(w) + "\" -> not understood"), word(str(w), "not understood", false);
    if (st == "composed") line("Base game: " + str(res["rec"].value("genre", Json("Walking sim"))) + (str(res["rec"].value("title", Json(""))) != "" ? ", \"" + str(res["rec"]["title"]) + "\"" : ""));
  }
  if (st == "closest") {
    int hits = 0;
    std::string best = _closest(recs, key, "", &hits);
    out["record"] = best, out["score"] = hits;
    line("Closest record: \"" + best + "\", reuse score " + std::to_string(hits) + " (words over 3 letters found in its prompt and tags)");
  }
  if (st == "queued") line("Nothing close enough: the request would be queued for new parts (requests.json) and nothing loads.");
  if (out["ask"] == true) line("Not every word is understood: with Ask Claude on (and a key), Claude would be asked.");
  return out;
}

static std::string fresh_path(const std::string& res, bool writing) { return path_of(_at(res, writing)); }

// One entry of a block whose entries are one line each ("\t\t<entry>,"): `same` finds the old line, `before` places
// a new one in order. The other lines are left exactly as they are.
static std::string put_line(std::string& text, const std::string& open, const std::string& close, const std::string& entry,
                            const std::function<bool(const std::string&)>& same, const std::function<bool(const std::string&)>& before) {
  size_t a = text.find(open);
  if (a == std::string::npos) return "no " + open;
  a = text.find('\n', a + open.size()); // the entries start on the next line
  size_t b = a == std::string::npos ? a : text.find(close, a);
  if (b == std::string::npos) return "the block " + open + " has no end";
  a++;
  std::vector<std::string> lines;
  for (size_t p = a; p < b;) {
    size_t e = text.find('\n', p);
    if (e == std::string::npos || e > b) e = b;
    lines.push_back(text.substr(p, e - p));
    p = e + 1;
  }
  bool crlf = !lines.empty() && !lines[0].empty() && lines[0].back() == '\r';
  auto body = [&](std::string l) { // the entry without its indent, comma and line end
    while (!l.empty() && (l.back() == '\r' || l.back() == ',' || l.back() == ' ')) l.pop_back();
    return l.substr(l.find_first_not_of('\t') == std::string::npos ? 0 : l.find_first_not_of('\t'));
  };
  std::string indent = lines.empty() ? "\t\t" : lines[0].substr(0, lines[0].find_first_not_of('\t'));
  size_t i = 0;
  bool replace = false;
  for (; i < lines.size(); i++) {
    if (same(body(lines[i]))) { replace = true; break; }
    if (before(body(lines[i]))) break;
  }
  if (replace) lines[i] = indent + entry;
  else lines.insert(lines.begin() + i, indent + entry);
  std::string mid;
  for (size_t k = 0; k < lines.size(); k++) // the last line's own newline is the one in front of `close`
    mid += indent + body(lines[k]) + (k + 1 < lines.size() ? "," : "") + (crlf ? "\r" : "") + (k + 1 < lines.size() ? "\n" : "");
  text = text.substr(0, a) + mid + text.substr(b);
  return "";
}

std::string save_word(const std::string& area, const std::string& word_in, const Json& meaning) {
  static const std::regex word_re("^[a-z0-9][a-z0-9' -]*$");
  std::string word = area == "game" ? join(Mech::_tokens(word_in), " ") : join(_words(word_in), " ");
  if (word == "" || ulen(word) > 40 || !std::regex_search(word, word_re)) return "\"" + word_in + "\" is not a word or phrase (letters, digits, ' and -)";
  if (area == "streamer") {
    bool ok = meaning.is_object() || (meaning.is_array() && !meaning.empty());
    for (auto& m : meaning.is_array() ? meaning : Json::array({meaning})) ok &= m.is_object() && !m.empty();
    if (!ok) return "a meaning is a JSON object (or a list of them), e.g. {\"kind\": \"adjective\", \"sense\": \"colour\", \"tint\": \"#20c0a0\"}";
    Json learned = read(LEARNED, Json::object());
    if (json_has(at(learned, "words"), word)) { // a learned word wins over words.json: it is changed where it lives
      learned = json_parse(read_text(fresh_path(LEARNED, false)));
      if (!learned.is_object()) return "words_learned.json does not read as an object: not written";
      learned["words"][word] = meaning.is_array() ? meaning : Json::array({meaning});
      write(LEARNED, learned); // its own style: Godot's stringify with tabs
      return "";
    }
    std::string text = read_text(fresh_path(WORDS, false)), key = Json(word).dump();
    std::string err = put_line(text, "\t\"words\": {", "\n\t}", key + ": " + inline_json(meaning),
                               [&](const std::string& l) { return l.rfind(key + ":", 0) == 0; },
                               [&](const std::string& l) { return l.size() > 1 && l.substr(1, l.find('"', 1) - 1) > word; });
    if (err != "") return "words.json: " + err;
    Json check = json_parse(text);
    if (!check.is_object() || at(at(check, "words"), word) != json_parse(meaning.dump())) return "words.json would not read back: not written";
    write_atomic(fresh_path(WORDS, true), text);
  } else if (area == "game") {
    std::string genre = str(at(meaning, "means"));
    Json genres = json_parse(read_text(fresh_path(Mech::GENRES, false)));
    bool known = false;
    for (auto& g : at(genres, "genres")) {
      if (str(g["word"]) == word || json_in(word, at(g, "also"))) return "\"" + word + "\" is a genre's own name in genres.json (it means \"" + str(g["word"]) + "\")";
      known |= str(g["word"]) == genre;
    }
    if (!known) return "no genre \"" + genre + "\" in genres.json";
    std::string text = read_text(fresh_path(Mech::GENRES, false));
    Json entry = {{"word", word}, {"means", genre}};
    std::string head = "{\"word\": " + Json(word).dump() + ",";
    std::string err = put_line(text, "\t\"aliases\": [", "\n\t]", inline_json(entry), [&](const std::string& l) { return l.rfind(head, 0) == 0; },
                               [](const std::string&) { return false; }); // a new alias goes at the end
    if (err != "") return "genres.json: " + err;
    if (!json_parse(text).is_object()) return "genres.json would not read back: not written";
    write_atomic(fresh_path(Mech::GENRES, true), text);
  } else {
    return "room prompts have no word list: a room is matched to records by their prompt and tags (edit a record's tags)";
  }
  log_line("editor saved the %s word '%s'", area.c_str(), word.c_str());
  return "";
}
} // namespace Lib
