#pragma once
// stream/library.gd and stream/mechanics.gd: prompt -> record (exact, the keyword engine, the genre-word rule, closest,
// queued), the censor, the AI's answers checked as untrusted data, and the library files they read and write. The
// names are the GDScript ones so the two can be read side by side. Paths are Godot's ("res://library/...").
#include "gd.h"
#include "ore_api.h"

namespace Lib {
extern ORE_API const char* HOME;
extern ORE_API std::string ROOT, PROMPTS, REQUESTS, INDEX;
extern ORE_API bool background_prompts;
extern const char *PERSONAS, *CENSOR, *WORDS, *LEARNED;
extern const Json COLOURS, GROUPS, STOP, SYNONYMS, OUTFIT, FACE_WORDS, ROOM_KEEP, SLOTS;
constexpr float SCALE_MIN[3] = {0.8f, 0.85f, 0.8f}, SCALE_MAX[3] = {1.3f, 1.12f, 1.3f};

std::string path_of(const std::string& res); // res:// (or a plain path) -> a file on disk
Json read(const std::string& path, const Json& fallback);
const Json& read_ref(const std::string& path, const Json& fallback); // read-only data, not copied
void write(const std::string& path, Json data);
void set_root(const std::string& dir);
std::string _at(const std::string& path, bool writing);

std::string paint(const std::string& hex);
std::string norm(const std::string& prompt);
std::string censor(const std::string& text);
Json steam_title(const std::string& prompt);
Json resolve(const std::string& area, std::string prompt, bool saved_only = false); // saved_only (play): a saved record or status "new"
void queue_prompt(const std::string& area, const std::string& prompt, const Json& extra = Json()); // into requests.json, once
// The judge's last word on a listed prompt ({"score", "wrong"} or {"not_assessed": why}) as its entry's "judged".
void mark_request(const std::string& area, const std::string& prompt, const Json& judged);
std::string _closest(const Json& recs, const std::string& key, const std::string& genre = "", int* hits = nullptr); // hits: its score (new in Ore)
Json compose(const std::string& key, const Json& base = Json::object());
Json parts_of(const std::string& actor, const Json& swap);
Json build(const std::string& key);
Json dictionary();
Json _meanings(const Json& d, const std::string& phrase, const std::string& area, int depth = 0);
std::vector<std::string> _words(const std::string& text);
bool understood(const std::string& area, const std::string& key);
Json clean(const std::string& area, const Json& a);
Json _clean_words(const Json& items, size_t most = 8);
void learn(const std::string& area, const Json& items);
void _queue_gear(const std::string& area, const Json& g, const std::string& word);
void _queue_words(const std::string& area, const Json& words, const std::string& prompt);
std::string ask_text(const std::string& area, const std::string& prompt);
Json from_ai(const std::string& area, std::string prompt, const Json& answer);
Json& calm(Json& rec);
Json _game_base(const Json& lib, const std::string& genre, bool now = true);
Json _room_now();
std::string _item_name(const Json& it);
bool is_local(const std::string& area, const Json& rec);
bool desk_alive();
void desk_withdraw();
bool no_answer(const std::string& area, const std::string& prompt);
void mark_no_answer(const std::string& area, const std::string& prompt);
std::string _text(const Json& v, size_t most);
double _num(const Json& v, double lo, double hi);
std::string _colour(const Json& v);
std::string persona_for(const Json& tags);
Json voice_for(const Json& tags);
void set_current(const std::string& area, const std::string& prompt);
inline constexpr char SMASH_BROS_GAME[] = "smash bros ultimate";
std::string platform_fighter_title_dir(const std::string& title); // exact submitted title, including case
std::string platform_fighter_wordmark(const std::string& directory);
std::string saved_game_key(const std::string& prompt); // saved record backing a game prompt or alias, without planning

// ---------- stage 5b, new in Ore Engine (core/explain.cpp): the editor's prompt simulator and its edits ----------
extern ORE_API bool dry;                                                      // while set, write() writes nothing (a simulation)
std::string status_text(const std::string& area, const Json& res);    // a prompt box's status line for resolve()'s result
bool would_ask(const std::string& area, const std::string& prompt, const Json& res); // the box would ask the AI
Json explain(const std::string& area, const std::string& prompt);     // resolve() run dry, and why: lines, words, rec
std::string save_record(const std::string& area, const std::string& key, const Json& rec, bool create_only = false, const Json* expected = nullptr);
std::string save_word(const std::string& area, const std::string& word, const Json& meaning);
std::string inline_json(const Json& j);                               // one line, Godot's ", " and ": " spacing

// ---------- background work, new in Ore (library/work/, tools/desk.py jobs/take/made/judged): per-part match scores ----------
Json part_names(const std::string& area, const Json& rec);   // streamer: parts_of() + "body"; room: each item's _item_name + "shell"
bool replaces(int old_score, int new_score);                  // the owner's rule: 3+ better, or the first to reach 80
void plan(const std::string& area, const std::string& prompt, const Json& res); // after resolve(): work/in jobs; a game's stage-1 plan
std::string work_dir(const std::string& sub);                 // library/work/<sub> on disk
Json work_answer(const Json& a);                              // one work/out file: the saved record when it changed it, else {}
} // namespace Lib

namespace Mech {
extern ORE_API const char *MECHANICS, *GENRES, *LEARNED;
Json data();
Json build(const Json& mechs, const Json& genres, const Json& learned = Json::object());
Json game(const std::string& prompt, const Json& lib, Json d = Json::object()); // d: data() unless given (a check's own statuses)
std::vector<std::string> _tokens(const std::string& text);
Json resolve(const std::string& text, Json d = Json::object());
std::string status_line(const Json& r, Json d = Json::object());
int queue(const Json& r, std::string prompt, Json d = Json::object());
std::string learn(const std::string& word, const Json& answer);
std::string plan_path(const std::string& prompt); // res://library/games/<tokens>-<sha1 8>.json, as tools/game_plan.py path
bool skeleton(const std::string& prompt);         // writes the stage-1 plan when none exists; true if written
} // namespace Mech
