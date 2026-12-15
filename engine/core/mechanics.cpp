// stream/mechanics.gd: genre words -> the game's mechanics, left to right, the earlier word wins a clash.
#include "library.h"
#include "mechanic_overlays.h"
#include "log.h"
#include <set>
#include <windows.h>
#include <bcrypt.h>
#undef near // windows.h's; game() has a variable of that name
#include <filesystem>
#include <regex>

namespace Mech {
const char *MECHANICS = "res://library/mechanics.json", *GENRES = "res://library/genres.json", *LEARNED = "res://library/words_learned.json";
const char* TITLES = "res://library/titles.json"; // tools/make_titles.py: the known titles stage one plans from
static Json g_cache = Json::object();

static std::string str(const Json& v) { return v.is_string() ? v.get<std::string>() : ""; }
static Json get(const Json& d, const std::string& k, const Json& fb = Json()) { return json_get(d, k, fb); }
static std::string gd_str(const Json& v) { return v.is_string() ? v.get<std::string>() : json_text(v); } // str(Variant), near enough

Json data() {
  std::string stamp; // made again when one of its files changed (the editor saves a genre word; new in Ore)
  for (const char* f : {GENRES, MECHANICS, LEARNED}) {
    std::error_code ec;
    std::string p = Lib::path_of(Lib::_at(f, false));
    stamp += p + std::to_string(std::filesystem::last_write_time(p, ec).time_since_epoch().count()) + "|";
  }
  static std::string g_stamp;
  if (stamp != g_stamp) g_cache = Json::object(), g_stamp = stamp;
  if (g_cache.empty()) {
    Json g = Lib::read(GENRES, Json::object());
    Json learned = Lib::read(LEARNED, Json::object());
    g_cache = build(get(Lib::read(MECHANICS, Json::object()), "mechanics", Json::array()), g,
                    learned.is_object() ? get(learned, "genres", Json::object()) : Json::object());
  }
  return g_cache;
}

Json build(const Json& mechs, const Json& genres, const Json& learned) {
  Json d = {{"mech", Json::object()}, {"keys", Json::object()}, {"ignore", Json::object()}, {"longest", 1}};
  auto put = [&](const std::string& phrase, const Json& ids, const std::string& genre) {
    std::string k = join(_tokens(phrase), " ");
    if (k != "" && !d["keys"].contains(k)) { // first writer wins: genres, then aliases, then learned, then mechanic names
      d["keys"][k] = {{"mechanics", ids}, {"genre", genre}};
      d["longest"] = std::max(d["longest"].get<int64_t>(), (int64_t)std::count(k.begin(), k.end(), ' ') + 1);
    }
  };
  for (auto& m : mechs) d["mech"][str(m["id"])] = m;
  Json by_genre = Json::object();
  for (auto& g : get(genres, "genres", Json::array())) {
    by_genre[str(g["word"])] = g["mechanics"];
    put(str(g["word"]), g["mechanics"], str(g["word"]));
    for (auto& w : get(g, "also", Json::array())) put(str(w), g["mechanics"], str(g["word"]));
  }
  for (auto& a : get(genres, "aliases", Json::array()))
    if (by_genre.contains(str(a["means"]))) put(str(a["word"]), by_genre[str(a["means"])], str(a["means"]));
  for (auto& [w, l] : learned.items()) {
    if (l.is_object() && get(l, "means", "").is_string() && by_genre.contains(str(get(l, "means", "")))) {
      put(w, by_genre[str(l["means"])], str(l["means"]));
    } else if (l.is_object() && get(l, "mechanics", Json::array()).is_array()) {
      Json ids = Json::array();
      for (auto& id : get(l, "mechanics", Json::array()))
        if (d["mech"].contains(str(id))) ids.push_back(id);
      put(w, ids, "");
    }
  }
  for (auto& m : mechs) {
    put(str(m["id"]), Json::array({m["id"]}), "");
    for (auto& w : get(m, "words", Json::array())) put(str(w), Json::array({m["id"]}), "");
  }
  for (auto& w : get(genres, "ignore", Json::array())) d["ignore"][join(_tokens(str(w)), " ")] = true;
  d["bases"] = Json::array(); // only the worlds a game starts in: the list also holds the mechanic-system bases (no "genre")
  for (auto& b : get(genres, "bases", Json::array()))
    if (b.is_object() && b.contains("genre")) d["bases"].push_back(b);
  return d;
}

static std::string name_of(const Json& d, const Json& id) { return gd_str(get(get(d["mech"], str(id), Json::object()), "name", id)); }

static Json pick_base(const Json& r, const Json& d) { // the first named mechanic only one base has picks it
  if (!d["bases"].is_array() || d["bases"].empty()) return Json::object(); // genres.json unreadable or without bases: no base (a check says why)
  Json base = d["bases"][0];
  for (auto& id : r["mechanics"]) {
    if (json_in(id, r["not_done"])) continue; // not built yet: it picks no base
    Json has = Json::array();
    for (auto& b : d["bases"])
      if (json_in(id, b["has"])) has.push_back(b);
    if (has.size() == 1) { base = has[0]; break; }
  }
  return base;
}

// What a mechanic writes into a record it is kept for: its mechanics.json "record", {"any": {...}} for every game type and
// {"<genre>": {...}} for one (both apply, "any" first).
static Json writes(const Json& d, const Json& id, const std::string& genre) {
  Json r = get(get(d["mech"], str(id), Json::object()), "record", Json::object()), out = Json::object();
  for (const std::string k : {std::string("any"), genre})
    if (get(r, k, Json()).is_object()) out.update(r[k]);
  return out;
}
// Both presets and tuning merge objects and replace unlike types. Only presets join lists.
static void put_in(Json& to, const Json& v, bool join_lists = true) {
  for (auto& [k, x] : v.items())
    if (to.contains(k) && to[k].is_object() && x.is_object()) put_in(to[k], x, join_lists);
    else if (join_lists && to.contains(k) && to[k].is_array() && x.is_array()) { for (auto& e : x) if (!json_in(e, to[k])) to[k].push_back(e); }
    else to[k] = x;
}

Composition compose(Json base, const Json& catalogue) {
  Composition result{std::move(base), {}, {}};
  if (!result.record.contains("mechanic_overlays")) return result;
  Json choices = std::move(result.record["mechanic_overlays"]);
  result.record.erase("mechanic_overlays");
  if (!choices.is_array()) {
    result.issues.push_back("mechanic_overlays must be an array");
    return result;
  }

  std::map<std::string, const Json*> by_id;
  for (const auto& mechanic : catalogue)
    if (mechanic.is_object()) by_id.emplace(str(get(mechanic, "id")), &mechanic);

  std::map<std::string, std::string> group_owner;
  std::set<std::string> selected;
  for (const auto& choice : choices) {
    const std::string id = str(get(choice, "id"));
    const auto issue = [&](const std::string& text) { result.issues.push_back((id.empty() ? "mechanic overlay" : id) + ": " + text); };
    const auto definition = by_id.find(id);
    if (id.empty() || definition == by_id.end()) {
      issue("unknown mechanic ID");
      continue;
    }
    const Json enabled = get(choice, "enabled", true);
    if (!enabled.is_boolean()) {
      issue("enabled must be a boolean");
      continue;
    }
    if (!enabled.get<bool>()) continue;
    if (selected.contains(id)) {
      issue("mechanic already enabled");
      continue;
    }
    const Json& mechanic = *definition->second;
    const std::string group = str(get(mechanic, "group"));
    if (!group.empty() && group_owner.contains(group)) {
      issue("shares the " + group + " group with " + group_owner.at(group));
      continue;
    }
    const Json presets = get(mechanic, "record", Json::object());
    const Json preset = get(choice, "preset", Json());
    const Json overrides = get(choice, "patch", Json::object());
    const Json defaults = get(choice, "defaults", true);
    const Json items = get(choice, "append_items", Json::array());
    if (!items.is_array() || std::any_of(items.begin(), items.end(), [](const Json& item) { return !item.is_object(); })) {
      issue("append_items must be an array of level items");
      continue;
    }
    if (!overrides.is_object() || !defaults.is_boolean() || (!preset.is_null() && !preset.is_string())) {
      issue("patch must be an object, defaults a boolean, and preset a name");
      continue;
    }
    Json patch = Json::object();
    if (defaults.get<bool>()) {
      const Json common = get(presets, "any");
      if (common.is_object()) patch = common;
      if (preset.is_string()) {
        const Json named = get(presets, str(preset));
        if (!named.is_object()) {
          issue("unknown preset " + str(preset));
          continue;
        }
        put_in(patch, named);
      }
    } else if (!preset.is_null()) {
      issue("a preset requires defaults to be enabled");
      continue;
    }
    if (patch.contains("mechanic_overlays") || overrides.contains("mechanic_overlays")) {
      issue("a patch cannot contain mechanic_overlays");
      continue;
    }
    if (patch.empty() && overrides.empty() && items.empty()) {
      issue("supply a configuration patch or select a named preset");
      continue;
    }
    put_in(result.record, patch);
    put_in(result.record, overrides, false);
    if (!items.empty()) put_in(result.record, {{"items", items}});
    selected.insert(id);
    result.enabled.push_back(id);
    if (!group.empty()) group_owner.emplace(group, id);
  }
  return result;
}

// Combined prompts (the owner may correct these rules):
// - A title inside a longer prompt keeps its saved record: a game name (a genres.json alias) that is also a saved game key, named as
//   whole words in a longer prompt ("valorant with toys"), is the record the game starts from; the other words switch their
//   mechanics on over it and apply their looks. The exact title alone never comes here (Lib::resolve loads it as it is).
// - Two titles ("<A> in <B>", "<A> with <B>", "<A> and <B>"): the world is the one the first mechanic only one world has picks
//   (pick_base: "minecraft" names the block world, "valorant" names no world, so "minecraft in valorant" and "valorant in
//   minecraft" are both the block world; with no world named it is the walking sim). The saved record of the title in that world
//   is the start; every rule of the other title the world can run is switched on, and every one it cannot is named
//   ("Not in the block sandbox yet: ...") and queued as a missing mechanic, never dropped silently.
// - Except "<A> in <B>" (genres.json "in" "words": in, inside, within, set in; the owner, 30 Nov 2026): B's saved record is the
//   base (map, match, bots, HUD) and A's saved record brings what "in" "takes" (body, movement, camera, guns) and, when A's
//   world differs, its "hands" (the block sandbox: snap blocks). Three titles: left to right, an "in" making all before it
//   the guest of the title after it. What B's world cannot run of A's is named and queued as above.
// - Look words (genres.json "looks": "toys", ...) change only the record's colours (sky, light, block palette, player tints).
Json game(const std::string& prompt, const Json& lib, Json d) {
  if (d.empty()) d = data();
  Json r = resolve(prompt, d);
  const Json& gfile = Lib::read_ref(GENRES, Json::object());
  Json look = Json::object(), looked = Json::array(); // look words found: they are understood, not unknown
  for (auto& lk : get(gfile, "looks", Json::array())) {
    Json ws = get(lk, "also", Json::array());
    ws.push_back(get(lk, "word", ""));
    bool hit = false;
    for (auto& w : ws)
      for (size_t i = r["unknown"].size(); i-- > 0;)
        if (r["unknown"][i] == w) r["unknown"].erase(i), hit = true;
    if (hit) put_in(look, get(lk, "record", Json::object())), looked.push_back(get(lk, "word", ""));
  }
  if (r["words"].empty()) return Json::object();
  Json base = pick_base(r, d);
  std::string genre = str(base["genre"]);
  std::string spoken = join(_tokens(prompt), " "), title; // the saved title in this world named inside a longer prompt (the longest)
  Json games = get(lib, "game", Json::object());
  // "A in B" (genres.json "in", the owner 30 Nov 2026): saved titles left to right; an "in" word between two makes the guest
  // (the first title before it) bring its body and controls to the title after it, which is the base
  const Json inr = get(gfile, "in", Json::object());
  std::string guest, host;
  {
    std::vector<std::string> tk = _tokens(prompt);
    std::string between;
    for (size_t i = 0; i < tk.size();) {
      std::vector<std::string> best;
      for (auto& a : get(gfile, "aliases", Json::array())) {
        std::vector<std::string> at = _tokens(str(get(a, "word", "")));
        if (!at.empty() && at.size() > best.size() && at.size() <= tk.size() - i && std::equal(at.begin(), at.end(), tk.begin() + i) && games.contains(join(at, " ")))
          best = at;
      }
      if (best.empty()) { between += " " + tk[i++]; continue; }
      i += best.size();
      std::string k = join(best, " ");
      if (host == "") host = k;
      else
        for (auto& w : get(inr, "words", Json::array()))
          if ((between + " ").find(" " + join(_tokens(str(w)), " ") + " ") != std::string::npos) { if (guest == "") guest = host; host = k; break; }
      between = "";
    }
    if (guest == host) guest = "";
  }
  Json hands = Json::object(); // A's hands in B's world, by A's genre (only when the worlds differ)
  if (guest != "") {
    title = host;
    std::string hg = str(get(games[host], "genre", "Walking sim")), gg = str(get(games[guest], "genre", "Walking sim"));
    for (auto& b : d["bases"])
      if (str(get(b, "genre", "")) == hg) base = b, genre = hg;
    if (gg != hg) hands = get(get(inr, "hands", Json::object()), gg, Json::object());
    for (auto& w : get(inr, "words", Json::array())) // "inside", "set in": understood words
      for (auto& t : _tokens(str(w)))
        for (size_t i = r["unknown"].size(); i-- > 0;)
          if (r["unknown"][i] == t) r["unknown"].erase(i);
  }
  for (auto& a : get(gfile, "aliases", Json::array())) {
    if (guest != "") break;
    std::string k = join(_tokens(str(get(a, "word", ""))), " ");
    if (k != "" && k != spoken && ulen(k) > ulen(title) && games.contains(k) && str(get(games[k], "genre", "Walking sim")) == genre &&
        (" " + spoken + " ").find(" " + k + " ") != std::string::npos)
      title = k;
  }
  Json kept = Json::array(), lacks = Json::array();
  // a base's mechanic counts once built (status not "not done"); a done mechanic that writes a record for this genre (or any) is built into it too
  auto has = [&](const Json& id) { return (json_in(id, base["has"]) && !json_in(id, r["not_done"])) || (json_in(id, r["done"]) && !writes(d, id, genre).empty()) || json_in(id, get(hands, "gives", Json::array())); };
  for (auto& id : r["mechanics"])
    if (has(id)) kept.push_back(id);
  for (const char* k : {"done", "partial"})
    for (auto& id : r[k])
      if (!has(id) && !(guest != "" && str(r["from"][str(id)]) == title)) lacks.push_back(id); // "A in B": B's own rules are in its record
  Json rq = r; // with a title, what the world cannot run is queued as missing too
  if (title != "")
    for (auto& id : lacks) rq["not_done"].push_back(id);
  queue(rq, prompt, d);
  const auto active = [&](const Json& record) {
    auto composed = compose(record, d["mech"]);
    for (const auto& issue : composed.issues) log_line("mechanic overlay: %s", issue.c_str());
    return std::move(composed.record);
  };
  Json rec = Json::object();
  const Json guest_rec = guest.empty() ? Json::object() : active(games[guest]);
  std::vector<std::string> took; // "A in B": what the guest brought
  if (title != "") {
    rec = active(games[title]);
    const Json takes = get(inr, "takes", Json::object());
    if (guest != "")
      for (auto& [k, called] : takes.items())
        if (guest_rec.contains(k)) {
          rec[k] = guest_rec[k];
          if (!rec[k].empty()) took.push_back(str(called));
        }
    if (!hands.empty()) put_in(rec, get(hands, "record", Json::object())), took.push_back(str(get(hands, "called", "")));
  } else if (!kept.empty()) {
    std::string near = Lib::_closest(games, Lib::norm(prompt), genre);
    rec = active(near != "" ? games[near] : Lib::_game_base(lib, genre, false));
  }
  if (!rec.empty()) {
    for (auto& id : kept)
      if (title == "" || (str(r["from"][str(id)]) != title && str(r["from"][str(id)]) != guest)) put_in(rec, writes(d, id, genre)); // the saved title's own rules are in it already
    put_in(rec, look);
    if (!look.empty() && rec.contains("tactical") && rec["tactical"].contains("maps") && rec["tactical"]["maps"].is_array())
      for (auto& m : rec["tactical"]["maps"]) put_in(m, look); // tactical.h copies the chosen map's sky and light over the record: the look goes on them too
    if (rec.contains("sandbox")) rec["sandbox"]["seed"] = posmod(gd_hash(Lib::norm(prompt)), 100000); // a block world of its own
    rec["prompt"] = left(prompt, 150);
    rec["by"] = "keywords";
  }
  std::vector<std::string> bits;
  if (!rec.empty()) {
    std::vector<std::string> names;
    std::vector<std::string> as_is; // "A in B": A's rules B's world has, left as B has them (only A's body and controls come)
    auto carried = [&](const Json& id) { // what it writes the guest brought (its guns), or its hands give it
      Json w = writes(d, id, genre);
      bool all = !w.empty();
      for (auto& [k, v] : w.items()) all = all && get(get(inr, "takes", Json::object()), k, Json()).is_string() && guest_rec.contains(k);
      return all || json_in(id, get(hands, "gives", Json::array()));
    };
    for (auto& id : kept)
      if (guest != "" && str(r["from"][str(id)]) == guest && !writes(d, id, genre).empty() && !carried(id)) as_is.push_back(name_of(d, id));
      else names.push_back(name_of(d, id) + (json_in(id, r["partial"]) ? " (partly)" : ""));
    bits.push_back("Built: " + to_lower(genre) + " with " + join(names, ", "));
    if (title != "") bits.push_back("Started from the saved " + title + (guest != "" ? " (its world, rules and screen)" : ""));
    if (guest != "") bits.push_back("From " + guest + ": " + (took.empty() ? std::string("nothing it could carry") : join(took, ", ")));
    if (!as_is.empty()) bits.push_back("As " + title + " has it: " + join(as_is, ", "));
    std::vector<std::string> lw;
    for (auto& w : looked) lw.push_back(str(w));
    if (!lw.empty()) bits.push_back("Look: " + join(lw, ", "));
  } else {
    bits.push_back("Nothing in these words is built yet");
  }
  Json rr = r;
  rr["partial"] = Json::array();
  std::string rest = status_line(rr, d);
  if (rest != "") bits.push_back(rest);
  if (!lacks.empty()) {
    std::vector<std::string> names;
    for (auto& id : lacks) names.push_back(name_of(d, id));
    bits.push_back("Not in the " + to_lower(genre) + " yet: " + join(names, ", "));
  }
  if (!r["unknown"].empty()) {
    std::vector<std::string> u;
    for (auto& w : r["unknown"]) u.push_back(str(w));
    bits.push_back("Did not understand: " + join(u, ", "));
  }
  return {{"rec", rec}, {"note", join(bits, ". ")}, {"unknown", r["unknown"]}};
}

std::vector<std::string> _tokens(const std::string& text) {
  std::string t = replace_all(replace_all(to_lower(text), "'", ""), "\xE2\x80\x99", "");
  for (char& c : t)
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) c = ' ';
  return split(t, " ");
}

Json resolve(const std::string& text, Json d) {
  if (d.empty()) d = data();
  auto t = _tokens(text);
  Json r = {{"words", Json::array()}, {"mechanics", Json::array()}, {"done", Json::array()}, {"partial", Json::array()}, {"not_done", Json::array()},
            {"dropped", Json::array()}, {"unknown", Json::array()}, {"from", Json::object()}};
  Json group_of = Json::object(); // clash group -> the mechanic holding it
  for (size_t i = 0; i < t.size();) {
    Json hit;
    size_t n = std::min<size_t>(d["longest"].get<int64_t>(), t.size() - i);
    for (; n > 0; n--) {
      std::string k = join(std::vector<std::string>(t.begin() + i, t.begin() + i + n), " ");
      if (d["keys"].contains(k)) {
        hit = d["keys"][k];
        r["words"].push_back({{"word", k}, {"genre", hit["genre"]}});
        break;
      }
    }
    if (hit.is_null()) {
      if (!d["ignore"].contains(t[i])) r["unknown"].push_back(t[i]);
      i++;
      continue;
    }
    i += n;
    std::string word = str(r["words"].back()["word"]);
    for (auto& id : hit["mechanics"]) {
      if (json_in(id, r["mechanics"])) continue;
      Json m = get(d["mech"], str(id), Json::object());
      std::string grp = str(get(m, "group", ""));
      if (grp != "" && group_of.contains(grp)) {
        r["dropped"].push_back({{"id", id}, {"word", word}, {"by", group_of[grp]}, {"by_word", r["from"][str(group_of[grp])]}, {"group", grp}});
        continue;
      }
      if (grp != "") group_of[grp] = id;
      r["mechanics"].push_back(id);
      r["from"][str(id)] = word;
      std::string st = str(get(m, "status", "not done"));
      r[st == "done" ? "done" : st == "partial" ? "partial" : "not_done"].push_back(id);
    }
  }
  return r;
}

std::string status_line(const Json& r, Json d) {
  if (d.empty()) d = data();
  std::vector<std::string> bits;
  auto names = [&](const Json& ids) {
    std::vector<std::string> v;
    for (auto& id : ids) v.push_back(name_of(d, id));
    return join(v, ", ");
  };
  if (!r["not_done"].empty()) bits.push_back("Not built yet: " + names(r["not_done"]));
  if (!r["partial"].empty()) bits.push_back("Partly built: " + names(r["partial"]));
  for (auto& x : r["dropped"]) bits.push_back("Left out " + name_of(d, x["id"]) + ": " + name_of(d, x["by"]) + " from \"" + str(x["by_word"]) + "\" came first");
  return join(bits, "; ");
}

int queue(const Json& r, std::string prompt, Json d) {
  if (r["not_done"].empty()) return 0;
  if (d.empty()) d = data();
  Json asked = Lib::read(Lib::REQUESTS, Json::array());
  std::map<std::string, size_t> have; // mechanic -> its request in asked
  for (size_t i = 0; i < asked.size(); i++)
    if (asked[i].is_object() && get(asked[i], "area", "") == "mechanic") have[str(get(asked[i], "mechanic", ""))] = i;
  prompt = left(Lib::censor(prompt), 150);
  int added = 0;
  for (auto& id : r["not_done"]) {
    if (!have.count(str(id))) {
      asked.push_back({{"area", "mechanic"}, {"mechanic", id}, {"name", get(get(d["mech"], str(id), Json::object()), "name", id)},
                       {"words", Json::array()}, {"prompts", Json::array()}, {"time", datetime_now()}});
      have[str(id)] = asked.size() - 1;
      added++;
    }
    Json& q = asked[have[str(id)]];
    if (!json_in(r["from"][str(id)], q["words"])) q["words"].push_back(r["from"][str(id)]);
    if (!json_in(prompt, q["prompts"]) && q["prompts"].size() < 10) q["prompts"].push_back(prompt);
  }
  Lib::write(Lib::REQUESTS, asked);
  return added;
}

std::string learn(const std::string& word, const Json& answer) {
  std::string key = join(_tokens(word), " ");
  if (key == "" || ulen(key) > 40 || !answer.is_object()) return "not a word and an answer";
  Json d = data();
  Json entry;
  Json means = get(answer, "means", "");
  if (means.is_string() && str(means) != "") {
    bool known = false;
    for (auto& [k, v] : d["keys"].items()) known = known || v["genre"] == means;
    if (!known) return "no genre \"" + str(means) + "\"";
    entry = {{"means", means}};
  } else if (get(answer, "mechanics").is_array() && !answer["mechanics"].empty()) {
    Json ids = Json::array();
    for (auto& id : answer["mechanics"]) {
      if (!d["mech"].contains(gd_str(id))) return "no mechanic \"" + gd_str(id) + "\"";
      if (ids.size() < 8) ids.push_back(gd_str(id));
    }
    entry = {{"mechanics", ids}};
  } else if (get(answer, "new").is_object()) {
    const Json& n = answer["new"];
    std::string id = gd_str(get(n, "id", ""));
    std::map<std::string, bool> groups;
    for (auto& [k, m] : d["mech"].items()) groups[str(m["group"])] = true;
    static const std::regex id_re("^[a-z0-9]+(-[a-z0-9]+)*$");
    if (!std::regex_search(id, id_re) || ulen(id) > 40) return "bad id";
    if (!groups.count(gd_str(get(n, "group", "")))) return "no clash group \"" + gd_str(get(n, "group", "")) + "\"";
    if (!d["mech"].contains(id)) {
      Json m = {{"id", id}, {"name", left(Lib::censor(gd_str(get(n, "name", id))), 40)}, {"category", "learned"}, {"group", gd_str(get(n, "group", ""))},
                {"needs", Json::array()}, {"status", "not done"}, {"where", ""}, {"bot", "not done"},
                {"notes", left(Lib::censor(gd_str(get(n, "notes", ""))), 120)}};
      std::string text = read_text(Lib::path_of(Lib::_at(MECHANICS, false)));
      size_t end = text.rfind("\n\t]");
      if (end == std::string::npos) return "mechanics.json is not in its usual shape";
      text = text.substr(0, end) + ",\n\t\t" + json_text(m) + text.substr(end);
      if (!json_parse(text).is_object()) return "mechanics.json would break";
      write_atomic(Lib::path_of(Lib::_at(MECHANICS, true)), text);
    }
    entry = {{"mechanics", Json::array({id})}};
  } else {
    return "the answer maps to nothing";
  }
  Json learned = Lib::read(LEARNED, Json::object());
  if (!learned.is_object()) return "words_learned.json is not an object";
  Json g = get(learned, "genres", Json::object());
  g[key] = entry;
  learned["genres"] = g;
  Lib::write(LEARNED, learned);
  g_cache = Json::object();
  return "";
}

// ---------- stage-1 game plans (new in Ore; the file shape is tools/game_plan.py's) ----------
std::string plan_path(const std::string& prompt) {
  std::string k = Lib::norm(prompt), name;
  for (size_t i = 0; i < k.size(); i++) { // the [a-z0-9]+ runs joined by "-"
    bool w = (k[i] >= 'a' && k[i] <= 'z') || (k[i] >= '0' && k[i] <= '9');
    if (w && !name.empty() && i > 0 && !((k[i - 1] >= 'a' && k[i - 1] <= 'z') || (k[i - 1] >= '0' && k[i - 1] <= '9'))) name += '-';
    if (w) name += k[i];
  }
  name = name.substr(0, 60);
  while (!name.empty() && name.back() == '-') name.pop_back();
  unsigned char h[20] = {};
  BCryptHash(BCRYPT_SHA1_ALG_HANDLE, nullptr, 0, (PUCHAR)k.data(), (ULONG)k.size(), h, sizeof h);
  char hex[9];
  snprintf(hex, sizeof hex, "%02x%02x%02x%02x", h[0], h[1], h[2], h[3]);
  return std::string(Lib::HOME) + "/games/" + name + "-" + hex + ".json";
}

// The known title a prompt names (the longest key found as whole words), else the one sharing most mechanics (3 or more).
static std::string closest_title(const std::string& prompt, const std::vector<std::string>& t, const Json& ids,
                                 const Json& titles, const Json& aliases, std::string& ref, std::string& how,
                                 Json& steam) {
  const std::string exact = join(t, " ");
  for (const auto& [stem, entry] : titles.items())
    if (json_in(exact, get(entry, "keys", Json::array()))) {
      ref = exact, how = "name";
      return stem;
    }
  const std::string alias = str(get(aliases, exact, ""));
  if (!alias.empty() && titles.contains(alias)) {
    ref = exact, how = "name";
    return alias;
  }
  steam = Lib::steam_title(Lib::censor(prompt));
  if (steam.contains("appid")) {
    ref = str(steam["name"]), how = "steam";
    return "steam_" + str(steam["appid"]);
  }
  std::string best;
  size_t most = 0;
  for (auto& [stem, e] : titles.items())
    for (auto& k : get(e, "keys", Json::array())) {
      auto kt = split(str(k), " ");
      if (kt.size() > most && !(kt.size() == 1 && kt[0].size() < 4) && std::search(t.begin(), t.end(), kt.begin(), kt.end()) != t.end()) // a short one-word name ("n") is any word
        most = kt.size(), best = stem, ref = str(k), how = "name";
    }
  if (best != "") return best;
  size_t fewest = 0;
  most = 2;
  for (auto& [stem, e] : titles.items()) {
    size_t n = 0, all = get(e, "mechanics", Json::array()).size();
    for (auto& id : ids) n += json_in(id, e["mechanics"]);
    if (n > most || (n == most && n > 2 && all < fewest)) most = n, fewest = all, best = stem, ref = stem, how = "mechanics";
  }
  return best;
}

static Json reference_studies(const Json& requested, const Json& removed, const std::string& steam_appid) {
  const Json& catalogue = Lib::read_ref("res://library/steam_reference_facts.json", Json::object());
  if (!catalogue.is_object()) return Json::array();
  struct Candidate { size_t matches; Json evidence; };
  std::vector<Candidate> candidates;
  for (const auto& [appid, study] : catalogue.items()) {
    const bool exact = !steam_appid.empty() && steam_appid == appid;
    if (!steam_appid.empty() && !exact) continue;
    std::set<std::string> matches;
    Json evidence = Json::array();
    for (const auto& row : get(study, "observations", Json::array())) {
      const std::string mechanic = str(get(row, "mechanic"));
      if (mechanic.empty() || json_in(mechanic, removed)) continue;
      if (!exact && !json_in(mechanic, requested)) continue;
      evidence.push_back(row);
      matches.insert(mechanic);
    }
    if (!exact && matches.empty()) continue;
    Json entry = {{"steam_appid", appid}, {"title", get(study, "title")},
                  {"scope", get(study, "scope")}, {"checked_on", get(study, "checked_on")},
                  {"observations", std::move(evidence)}};
    if (exact) {
      entry["other_facts"] = get(study, "other_facts", Json::array());
      entry["open"] = get(study, "open", Json::array());
    }
    candidates.push_back({matches.size(), std::move(entry)});
  }
  std::stable_sort(candidates.begin(), candidates.end(), [](const Candidate& a, const Candidate& b) {
    return a.matches > b.matches;
  });
  Json result = Json::array();
  for (size_t i = 0; i < std::min<size_t>(3, candidates.size()); ++i)
    result.push_back(std::move(candidates[i].evidence));
  return result;
}

static Json achievement_plan(const std::string& title, const std::string& how, const Json& mechanics,
                             const Json& removed) {
  Json rows = Json::array();
  auto allowed = [&](const Json& needs) {
    for (const auto& id : needs)
      if (json_in(id, removed)) return false;
    return true;
  };
  if (how == "name") {
    const Json& catalogue = Lib::read_ref("res://library/title_achievements.json", Json::object());
    const auto titles = catalogue.find("titles");
    if (titles != catalogue.end()) {
      const auto entry = titles->find(title);
      if (entry != titles->end())
        for (const auto& goal : get(*entry, "achievements", Json::array()))
          if (allowed(get(goal, "mechanics", Json::array()))) rows.push_back(goal);
    }
    if (!rows.empty()) return rows;
  }

  const Json rules = Lib::read_ref("res://library/achievement_rules.json", Json::object());
  int intro = 0, mastery = 0;
  for (const auto& rule : get(rules, "rules", Json::array())) {
    const std::string tier = str(get(rule, "tier"));
    const Json needs = get(rule, "mechanics", Json::array());
    if (needs.empty() || !allowed(needs)) continue;
    const bool completion = tier == "completion";
    if (get(rule, "id") != "first-objective") {
      bool available = true;
      for (const auto& id : needs) available &= json_in(id, mechanics);
      if (!available) continue;
    }
    if (!completion) {
      int& count = tier == "intro" ? intro : mastery;
      if (count >= 2) continue;
      ++count;
    }
    rows.push_back({
        {"id", get(rule, "id")}, {"condition", get(rule, "condition")}, {"tier", tier}, {"scope", "objective"},
        {"locations", Json::array({{{"section", "area1"}, {"site", get(rule, "site")}}})},
        {"mechanics", needs},
    });
    if (completion) break;
  }
  return rows;
}

static Json actor_roster(const std::string& title, const std::string& how, const Json& playable,
                         const Json& goals, const Json& removed) {
  Json goal_ids = Json::array();
  for (const auto& goal : goals) goal_ids.push_back(get(goal, "id"));
  if (how == "name") {
    const Json& manifest = Lib::read_ref("res://library/title_actor_rosters.json", Json::object());
    const auto titles = manifest.find("titles");
    if (titles != manifest.end()) {
      const auto entry = titles->find(title);
      if (entry != titles->end()) {
        Json roster = *entry, bindings = Json::array();
        for (const auto& binding : get(roster, "achievement_bindings", Json::array()))
          if (json_in(get(binding, "achievement_id"), goal_ids)) bindings.push_back(binding);
        roster["achievement_bindings"] = std::move(bindings);
        return roster;
      }
    }
  }

  Json active = playable, slots = Json::array(), bindings = Json::array();
  for (const auto& goal : goals)
    for (const auto& id : get(goal, "mechanics", Json::array()))
      if (!json_in(id, active) && !json_in(id, removed)) active.push_back(id);
  const Json& rules = Lib::read_ref("res://library/actor_roster_rules.json", Json::object());
  bool other_ai = false;
  for (auto slot : get(rules, "slots", Json::array())) {
    const bool player = get(slot, "role") == "player";
    Json needs = get(slot, "mechanics", Json::array());
    if (!player) {
      bool available = !needs.empty();
      for (const auto& id : needs) available &= json_in(id, active) && !json_in(id, removed);
      if (!available) continue;
    } else if (!active.empty()) {
      needs.push_back(active.front());
    }
    slot["source_label"] = get(slot, "label");
    slot["mechanics"] = needs;
    slot["sections"] = Json::array({"area1"});
    slot["achievement_ids"] = Json::array();
    const bool autonomous = !player && get(slot, "ai") != "NA";
    slot["autonomous"] = autonomous;
    other_ai |= autonomous;
    for (const auto& goal : goals) {
      if (player) continue;
      const Json required = get(goal, "mechanics", Json::array());
      bool used = false;
      for (const auto& id : needs) used |= json_in(id, required);
      if (used) slot["achievement_ids"].push_back(get(goal, "id"));
    }
    slots.push_back(std::move(slot));
  }
  for (const auto& goal : goals) {
    const Json id = get(goal, "id");
    Json targets = Json::array();
    for (const auto& slot : slots)
      if (json_in(id, get(slot, "achievement_ids", Json::array()))) targets.push_back(get(slot, "id"));
    if (!targets.empty())
      bindings.push_back({{"achievement_id", id}, {"sections", Json::array({"area1"})}, {"slot_ids", targets}});
  }
  return {{"non_player_ai", other_ai ? "required" : "NA"}, {"actors", slots}, {"achievement_bindings", bindings}};
}

bool skeleton(const std::string& prompt) {
  std::string file = Lib::path_of(Lib::_at(plan_path(prompt), true));
  if (Lib::dry || Lib::norm(prompt) == "" || std::filesystem::exists(file)) return false; // never over a plan someone made
  Json r = resolve(prompt), d = data(), T = Lib::read_ref(TITLES, Json::object()), titles = get(T, "titles", Json::object());
  auto t = _tokens(prompt);
  Json removed = Json::array(); // the prompt asks to drop these: "without X", "no X", "minus X" up to the next joining word
  static const std::vector<std::string> NEG = {"without", "no", "minus", "remove", "except"}, JOIN = {"and", "with", "but", "plus", "or", "in", "on"};
  for (size_t i = 0; i < t.size(); i++) {
    if (std::find(NEG.begin(), NEG.end(), t[i]) == NEG.end()) continue;
    std::vector<std::string> ph;
    for (size_t j = i + 1; j < t.size() && std::find(JOIN.begin(), JOIN.end(), t[j]) == JOIN.end(); j++) ph.push_back(t[j]);
    Json drop = resolve(join(ph, " "), d); // kept alive: a range-for over a temporary's member dangles
    for (auto& id : drop["mechanics"])
      if (!json_in(id, removed)) removed.push_back(id);
  }
  for (auto& x : r["dropped"])
    if (!json_in(x["id"], removed)) removed.push_back(x["id"]);
  Json steam;
  std::string ref, how, stem = closest_title(prompt, t, r["mechanics"], titles, get(T, "aliases", Json::object()), ref, how, steam);
  if (steam.contains("matches")) return false;
  Json title = get(titles, stem, Json::object()), base = pick_base(r, d);
  auto runs_in = [&](const Json& id, const Json& b) { // built, and base b runs it (its own, or the mechanic writes a record for any game or b's)
    Json m = get(d["mech"], str(id), Json::object()), rec = get(m, "record", Json::object());
    return str(get(m, "status", "")) == "done" && (json_in(id, b["has"]) || rec.contains("any") || rec.contains(str(b["genre"])));
  };
  size_t best_n = 0;
  for (auto& b : stem != "" && d["bases"].is_array() ? d["bases"] : Json::array()) { // a known title: the base that runs most of its mechanics
    size_t n = 0;
    for (auto& id : get(title, "mechanics", Json::array())) n += runs_in(id, b);
    if (n > best_n) best_n = n, base = b;
  }
  Json mechs = Json::array(), missing = Json::array(), groups = Json::object();
  auto m_of = [&](const Json& id) { return get(d["mech"], str(id), Json::object()); };
  auto add = [&](const Json& id, const char* from) { // built: score 100; partly built or not built: still missing
    std::string grp = str(get(m_of(id), "group", ""));
    if (json_in(id, removed) || json_in(id, missing) || (grp != "" && groups.contains(grp) && groups[grp] != id)) return; // a clash group's first holder stays
    for (auto& m : mechs)
      if (m["id"] == id) return;
    if (grp != "") groups[grp] = id;
    if (runs_in(id, base)) mechs.push_back({{"id", id}, {"from", from}, {"score", 100}});
    else missing.push_back(id);
  };
  if (how != "steam")
    for (auto& id : r["mechanics"]) add(id, "prompt");
  for (auto& id : get(title, "mechanics", Json::array())) add(id, "title");
  for (auto& id : stem == "" ? base["has"] : Json::array()) // a known title's plan is the title's mechanics, not the whole base's
    if (str(get(m_of(id), "status", "")) != "not done") add(id, "base"); // a base's not-built mechanic is not yet the base's
  Json levels = Json::array(), ach = Json::array(), ui = Json::array(), features = Json::array(), kinds = get(T, "kinds", Json::object());
  int count = (int)get(get(title, "count", Json::object()), "n", 0).get<double>();
  if (stem != "") {
    std::string lvl = str(get(title, "level", "")), from = stem;
    size_t share = 0;
    for (auto& [s, e] : titles.items()) { // no converted level: the same-style title's that shares most mechanics stands in
      if (how == "steam" || (lvl != "" && from == stem)) break;
      size_t n = 1;
      for (auto& id : get(e, "mechanics", Json::array())) n += json_in(id, title["mechanics"]);
      if (str(get(e, "level", "")) != "" && e["archetype"] == title["archetype"] && n > share) share = n, lvl = str(e["level"]), from = s;
    }
    Json area = {{"id", "area1"}, {"name", "Area 1"}, {"level", lvl}, {"level_from", from}, {"match", 0}, {"needs", Json::array()}};
    if (get(Lib::read_ref(Lib::PROMPTS, Json::object()), "game", Json::object()).contains(Lib::norm(prompt))) area["record"] = Lib::norm(prompt); // the played record is area 1
    levels.push_back(area);
    if (lvl == "") missing.push_back("level: area 1, hand-built (no converted level)");
    if (count > 1) missing.push_back("level: areas 2 to " + std::to_string(count) + " (" + str(get(title["count"], "of", "")) + ")");
    for (auto& m : get(title, "models", Json::array())) missing.push_back("model: " + str(m));
  }
  Json planned = Json::array();
  for (auto& m : mechs) planned.push_back(m["id"]);
  for (auto& id : missing)
    if (d["mech"].contains(str(id))) planned.push_back(id);
  auto kind = [&](const std::string& k) {
    for (auto& a : ach)
      if (a["kind"] == k) return;
    if (kinds.contains(k)) ach.push_back({{"kind", k}, {"at", kinds[k]}});
  };
  static const std::vector<std::string> NOT_FEATURES = {"camera", "movement", "combat", "autoplayer", "time"};
  for (auto& id : planned) {
    for (auto& k : get(get(T, "kind_of", Json::object()), str(id), Json::array())) kind(str(k));
    Json w = get(get(T, "ui_of", Json::object()), str(id), Json());
    bool shown = false;
    for (auto& u : ui) shown = shown || u["label"] == get(w, "label", "");
    if (w.is_object() && !shown) ui.push_back({{"mechanic", id}, {"kind", w["kind"]}, {"label", w["label"]}});
    std::string cat = str(get(m_of(id), "category", ""));
    if (!w.is_object() && std::find(NOT_FEATURES.begin(), NOT_FEATURES.end(), cat) == NOT_FEATURES.end()) features.push_back(get(m_of(id), "name", id));
  }
  if (!levels.empty() || ach.empty()) kind("wins"); // a planned area's goal reached is a win (tools/make_titles.py kinds_of)
  Json plan = {{"prompt", left(Lib::censor(prompt), 150)}, {"key", Lib::norm(prompt)}, {"stage", 1}, {"passed", false},
               {"base_genre", base["genre"]}, {"title_ref", ref}, {"title", stem}, {"title_from", how}, {"mechanics", mechs}, {"removed", removed},
               {"features", features}, {"layout_style", get(title, "archetype", "")}, {"layout", get(title, "layout", "")}, {"ui", ui},
               {"levels", levels}, {"level_count", count}, {"achievements", ach}, {"missing", missing}};
  if (how == "steam") {
    plan["steam"] = steam;
    const Json& details = Lib::read_ref("res://library/steam_title_details.json", Json::object());
    const auto apps = details.find("apps");
    if (apps != details.end()) {
      const Json entry = get(*apps, str(steam["appid"]), Json::object());
      if (!entry.empty()) plan["steam_details"] = entry;
    }
  }
  if (how != "name") {
    Json studies = reference_studies(r["mechanics"], removed, str(get(steam, "appid")));
    if (!studies.empty()) plan["reference_studies"] = std::move(studies);
  }
  // A similarity match can seed mechanics. The achievement plan follows the prompt's own playable mechanics.
  Json playable = Json::array();
  for (const auto& mechanic : mechs)
    if (how == "name" || get(mechanic, "from") != "title") playable.push_back(get(mechanic, "id"));
  plan["achievement_plan"] = achievement_plan(stem, how, playable, removed);
  plan["actor_roster"] = actor_roster(stem, how, playable, plan["achievement_plan"], removed);
  if (how == "name") {
    const Json& manifest = Lib::read_ref("res://library/title_mechanic_requirements.json", Json::object());
    const auto title_index = manifest.find("titles");
    const Json requirements = title_index == manifest.end() ? Json::object() : get(*title_index, stem, Json::object());
    Json applicable = Json::array();
    for (const auto& row : get(requirements, "mechanics", Json::array()))
      if (!json_in(get(row, "id"), removed) && !json_in(get(row, "catalogue_id"), removed))
        applicable.push_back(row);
    plan["mechanic_requirements"] = std::move(applicable);
  }
  std::error_code ec;
  std::filesystem::create_directories(std::filesystem::path(file).parent_path(), ec);
  return write_atomic(file, json_text(plan, "\t"));
}
} // namespace Mech
