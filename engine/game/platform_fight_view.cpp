#include "platform_fight.h"
#include "platform_fight_presentation.h"
#include "game.h"
#include "gd.h"
#include "hud.h"
#include "ps1_smear.h"
#include "library.h"
#include "shared.h"
#include "ui_kit.h"
#include <SDL3/SDL_clipboard.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_timer.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include <tuple>
#include <algorithm>
#include <cmath>
#include <cctype>
#include <unordered_map>
#include <atomic>
#include <cstring>
#include <filesystem>

namespace PlatformFight {
struct CreatorTask {
  std::atomic<bool> done{false};
  std::string out, error;
  int code = -1;
};
std::shared_ptr<CreatorTask> creator_submit(std::string body);
std::shared_ptr<CreatorTask> creator_pick_photo();
namespace {
const std::string asset_root = "res://assets/games/smash_bros_ultimate/";
const glm::vec4 ivory{.96f,.92f,.82f,1}, navy{.08f,.13f,.19f,1}, panel{.12f,.19f,.25f,1};
const Fighter* show_winner(const State& s);
int victory_tick(const State& s);
constexpr int victory_duration=450;
constexpr int victory_clock_origin=900;
const glm::vec4 copper{.92f,.49f,.31f,1}, mint{.54f,.87f,.76f,1};
const std::array<glm::vec4,8> seat_colors{{copper,mint,{.93f,.79f,.42f,1},{.69f,.70f,.96f,1},{.89f,.63f,.80f,1},{.59f,.86f,.51f,1},{.81f,.67f,.58f,1},{.73f,.89f,.96f,1}}};
struct Button {
  std::string label;
  glm::vec4 rect;
  int action;
  float change_split = -1;
};
enum { Play, Help, Back, Quit, Cpu, Level, Stock, Timer, Teams, Hazards, Items, Save, Next, Seat, Ready,
       RosterToggle, PagePrevious, PageNext, CreateFighter, NameField, PromptField, AddPhoto, UseModel, ClearFields, ReviewFighter, ArenaFirst = 32, Resume = 70, Motion, Controller, Rematch,
       ChangeRules, ChangeArena, Title, Easier, Harder, Shake, Marker, Framing, Continue, PadScheme, StickMode, TapJump, BindFirst = 90, ApplyKeys = 101, FighterFirst = 1000 };
constexpr int roster_page_size = 90;
constexpr uint32_t menu_left = 1, menu_right = 2, menu_up = 4, menu_down = 8, confirm = 16, cancel = 32, page_left = 64, page_right = 128;
const std::array<int,9> default_keys{SDL_SCANCODE_A,SDL_SCANCODE_D,SDL_SCANCODE_W,SDL_SCANCODE_S,SDL_SCANCODE_LALT,SDL_SCANCODE_E,SDL_SCANCODE_LSHIFT,SDL_SCANCODE_LCTRL,SDL_SCANCODE_F};
const std::array<const char*,9> key_labels{"Left","Right","Aim up","Aim down","Jump","Heavy","Shield","Grab","Signature"};

int key(const State& s, size_t i) {
  auto v = s.save.find("keys");
  if (v == s.save.end() || !v->is_array() || i >= v->size() || !(*v)[i].is_number_integer()) return default_keys[i];
  return std::clamp((*v)[i].get<int>(), 1, 480);
}
std::string save_file(const Game& g) { return user_file(g.rec.value("prompt", "smash bros ultimate") == "smash bros ultimate" ? "stock_platform_fighter.json" : "ore_stock_fighter.json"); }
void save_state(const Game& g, State& s) { write_atomic(save_file(g), s.save.dump(2)); }
void emit(State& s, const char* id) { if (s.sound) s.sound(id); }
void screen(State& s, Screen to) {
  if (to == Screen::Creator || s.screen == Screen::Creator) s.key_block = ~0u;
  if (s.screen == Screen::Paused && (to == Screen::Title || to == Screen::Rules || to == Screen::Arena)) for (auto& f : s.fighters) {f.cth = {};f.lim = {};f.teq = {};f.boni = {};f.pvs = {};f.kei = {};}
  s.screen = to;
  s.selected = to==Screen::Arena && s.arenas.size()==8 ? s.arena : 0;
  if (to == Screen::Roster) {
    s.roster_starters = false;
    s.roster_page = 0;
  }
}
bool catalog_open(const State& s) { return s.base_pending || !s.roster_starters && !s.roster.empty(); }
int starter_count(const State& s) {
  const auto uses = [](const std::vector<RosterEntry>& list,int p) { return std::any_of(list.begin(),list.end(),[p](const RosterEntry& e){return e.profile==p;}); };
  int n = int(s.profiles.size());
  while (n > 0 && uses(s.custom_roster,n-1) && !uses(s.roster,n-1)) --n;
  return n;
}
int base_pages(const State& s) { return s.base_pending ? 1 : std::max(1,((catalog_open(s) ? int(s.roster.size()) : starter_count(s)) + roster_page_size - 1) / roster_page_size); }
bool custom_pages(const State& s) { return catalog_open(s) && (s.base_pending || !s.custom_roster.empty() || s.roster.size() > 1); }
bool custom_page(const State& s) { return custom_pages(s) && s.roster_page >= base_pages(s); }
int page_first(const State& s) { return (s.roster_page - (custom_page(s) ? base_pages(s) : 0)) * roster_page_size; }
int roster_size(const State& s) { return custom_page(s) ? int(s.custom_roster.size()) : s.base_pending ? 0 : catalog_open(s) ? int(s.roster.size()) : starter_count(s); }
int roster_pages(const State& s) { return base_pages(s) + (custom_pages(s) ? std::max(1,(int(s.custom_roster.size()) + roster_page_size - 1) / roster_page_size) : 0); }
const RosterEntry* page_entry(const State& s,int i) {
  if (!catalog_open(s)) return nullptr;
  const auto& list = custom_page(s) ? s.custom_roster : s.roster;
  return i >= 0 && i < int(list.size()) ? &list[i] : nullptr;
}
bool start_ready(const State& s) {
  for (int seat = 0; seat <= s.rules.cpus && seat < 8; ++seat) {
    const int p = s.choices[seat];
    if (p < 0 || p >= int(s.profiles.size())) return false;
    if (s.base_pending && std::none_of(s.custom_roster.begin(),s.custom_roster.end(),[p](const RosterEntry& e){return e.profile==p;})) return false;
  }
  return true;
}
constexpr size_t name_cap = 40, prompt_cap = 150, actor_cap = 64;
int utf8_count(const std::string& t) { return int(std::count_if(t.begin(),t.end(),[](char c){return (c & 0xC0) != 0x80;})); }
void utf8_pop(std::string& t) {
  while (!t.empty()) {
    const char c = t.back();
    t.pop_back();
    if ((c & 0xC0) != 0x80) break;
  }
}
bool utf8_append(std::string& to,const std::string& from,size_t cap,bool paste) {
  for (size_t i = 0; i < from.size();) {
    const unsigned char b = from[i];
    const size_t n = b < 0x80 ? 1 : (b >> 5) == 6 ? 2 : (b >> 4) == 14 ? 3 : (b >> 3) == 30 ? 4 : 0;
    if (!n || i + n > from.size() || std::any_of(from.begin()+i+1,from.begin()+i+n,[](char c){return (c & 0xC0) != 0x80;})) { ++i; continue; }
    std::string ch = from.substr(i,n);
    i += n;
    if (b < 32 || b == 127 || (b == 0xC2 && (unsigned char)ch[1] < 0xA0)) {
      if (!paste) continue;
      ch = " ";
    }
    if (utf8_count(to) >= int(cap)) return false;
    to += ch;
  }
  return true;
}
bool actor_valid(const std::string& id) {
  return !id.empty() && id.size() <= actor_cap && id[0] >= 'a' && id[0] <= 'z' &&
         std::all_of(id.begin(),id.end(),[](char c){return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_';});
}
std::vector<std::string> actor_ids() {
  std::vector<std::string> ids;
  std::error_code ec;
  for (const auto& e : std::filesystem::directory_iterator(res_path("res://assets/actors"),ec)) {
    const auto id = e.path().filename().string();
    if (e.is_directory(ec) && actor_valid(id) && id != "o_ore" &&
        std::filesystem::is_regular_file(res_path("res://assets/_build/actors/"+id+"/"+id+".glb"),ec)) ids.push_back(id);
  }
  std::sort(ids.begin(),ids.end());
  ids.insert(ids.begin(),"o_ore");
  return ids;
}
std::string* creator_field(State& s,int action) {
  return action == NameField ? &s.creator_name : action == PromptField ? &s.creator_prompt : action == UseModel ? &s.creator_actor : nullptr;
}
bool creator_locked(State& s) {
  if (s.creator_task) return emit(s,"ui_reject"), true;
  s.creator_request.clear(); s.creator_note.clear(); s.creator_status.clear();
  return false;
}
void creator_type(State& s,int action,const std::string& text,bool paste) {
  auto* field = creator_field(s,action);
  if (!field || creator_locked(s)) return;
  const size_t cap = action == NameField ? name_cap : action == PromptField ? prompt_cap : actor_cap;
  bool fit = true;
  if (action == UseModel) {
    for (char c : text) {
      c = char(std::tolower((unsigned char)c));
      if (!actor_valid(s.creator_actor.empty() ? std::string(1,c) : "a"+std::string(1,c))) continue;
      if (s.creator_actor.size() < cap) s.creator_actor += c;
      else fit = false;
    }
  } else fit = utf8_append(*field,text,cap,paste);
  if (!fit) s.creator_status = std::string(action == NameField ? "Name" : action == PromptField ? "Description" : "Model id") +
    " limit reached: " + std::to_string(cap) + " characters";
}
bool blank(const std::string& t) { return std::all_of(t.begin(),t.end(),[](unsigned char c){return std::isspace(c);}); }
void creator_review(State& s) {
  if (s.creator_task || s.creator_dialog) return emit(s,"ui_reject");
  const std::string error = blank(s.creator_name) ? "Enter a character name" :
    blank(s.creator_prompt) ? "Enter a description" :
    utf8_count(s.creator_prompt) > int(prompt_cap) ? "The description is over 150 characters" :
    !s.creator_actor.empty() && !actor_valid(s.creator_actor) ? "The model id is not valid" : "";
  s.creator_note.clear();
  if (!error.empty()) { s.creator_status = error; return emit(s,"ui_reject"); }
  const Json body{{"name",s.creator_name},{"prompt",s.creator_prompt},
    {"actor",s.creator_actor.empty() ? Json() : Json(s.creator_actor)},{"photo",s.creator_photo.empty() ? Json() : Json(s.creator_photo)}};
  s.creator_task = creator_submit(body.dump(-1,' ',false,Json::error_handler_t::replace));
  s.creator_busy = true;
  s.creator_request.clear();
  s.creator_status = "Saving...";
  emit(s,"ui_confirm");
}
void creator_poll(State& s) {
  s.creator_count = utf8_count(s.creator_prompt);
  if (s.creator_dialog && s.creator_dialog->done) {
    if (!s.creator_dialog->out.empty() && !creator_locked(s)) s.creator_photo = s.creator_dialog->out;
    s.creator_dialog.reset();
  }
  if (!s.creator_task || !s.creator_task->done) return;
  const auto& task = *s.creator_task;
  const auto reply = Json::parse(task.out,nullptr,false);
  const bool object = reply.is_object();
  if (task.error.empty() && task.code == 0 && object && reply.contains("id") && reply["id"].is_string()) {
    s.creator_request = reply["id"].get<std::string>();
    s.creator_status = (reply.contains("reused") && reply["reused"] == true ? "Reopened existing fighter request " : "Saved as pending ") + s.creator_request;
    s.creator_note = "Chat can continue with " + s.creator_request;
    emit(s,"ui_confirm");
  } else {
    s.creator_status = !task.error.empty() ? task.error :
      object && reply.contains("error") && reply["error"].is_string() ? reply["error"].get<std::string>() :
      task.code != 0 ? "Saving failed (exit " + std::to_string(task.code) + ")" : "Saving failed: unreadable reply";
    emit(s,"ui_reject");
  }
  s.creator_task.reset();
  s.creator_busy = false;
}
void settings(State& s, const Json& v) {
  s.rules.cpus = std::clamp(v.value("cpus",1),1,7);
  s.rules.stocks = std::clamp(v.value("stocks",3),1,5);
  int minutes = v.value("minutes",7);
  s.rules.minutes = minutes == 3 || minutes == 5 ? minutes : 7;
  s.rules.teams = v.value("teams",false);
  s.rules.hazards = v.value("hazards",false);
  s.rules.items = v.value("items",false);
  s.reduce_motion = v.value("reduce_motion", false);
  s.show_hints = v.value("show_hints", false);
  if (v.contains("levels") && v["levels"].is_array())
    for (int i = 0; i < 8 && i < int(v["levels"].size()); ++i)
      if (v["levels"][i].is_number_integer()) s.levels[i] = std::clamp(v["levels"][i].get<int>(), 1, 9);
}

const Json& approved_screen(const std::string& screen_name) {
  static const Json manifest=read_json(res_path(asset_root+"ui/approved/manifest.json"));
  static const Json empty=Json::object();
  const auto screens=manifest.find("screens");
  if (screens==manifest.end()) return empty;
  const auto screen=screens->find(screen_name);
  return screen==screens->end()?empty:*screen;
}
glm::vec4 ui_rect(const Json& j, bool ends = true) {
  if (!j.is_array() || j.size()!=4) return {};
  const float x=j[0], y=j[1], w=j[2], h=j[3];
  return {x,y,ends?w-x:w,ends?h-y:h};
}
const Json& element(const std::string& page, const std::string& id) {
  return approved_screen(page).at("assets").at(id);
}
glm::vec4 element_rect(const std::string& page,const std::string& id) {
  return ui_rect(element(page,id).at("draw_xywh"),false);
}
glm::vec4 text_rect(const std::string& page,const std::string& id) {
  return ui_rect(approved_screen(page).at("live_text").at(id));
}
const Json& approved_control(const std::string& page,const std::string& id) {
  return approved_screen(page).at("controls").at(id);
}
std::string approved_page(const State& s) {
  switch (s.screen) {
    case Screen::Title: return "title";
    case Screen::Rules: return "versus_setup";
    case Screen::Arena: return "arena_select";
    case Screen::Roster: return "fighter_select";
    case Screen::Loading: return "loading";
    case Screen::Match: return "match_hud";
    case Screen::Paused: return "pause";
    case Screen::Keys: return "moves_keys";
    case Screen::Controller: return "controller";
    case Screen::Camera: return "camera";
    case Screen::Results: return s.results?"winner":"results";
    case Screen::Creator: return "creator";
  }
  return {};
}
constexpr std::array<int,7> rule_actions{Cpu,Level,Stock,Timer,Teams,Hazards,Items};
std::string rule_value(const State& s,int action) {
  switch(action) {
    case Cpu: return std::to_string(s.rules.cpus);
    case Level: return std::to_string(s.levels[1]);
    case Stock: return std::to_string(s.rules.stocks);
    case Timer: return std::to_string(s.rules.minutes)+":00";
    case Teams: return s.rules.teams?"On":"Off";
    case Hazards: return s.rules.hazards?"On":"Off";
    case Items: return s.rules.items?"On":"Off";
    default: return {};
  }
}
glm::vec4 tile_rect(int cell) {
  return ui_rect(approved_screen("fighter_select").at("grid").at("tile_bounds_xyxy").at(cell));
}
float change_split(const Json& entry) {
  if (!entry.contains("decrement_center_xy") || !entry.contains("increment_center_xy")) return -1;
  return (entry.at("decrement_center_xy")[0].get<float>() +
          entry.at("increment_center_xy")[0].get<float>()) * .5f;
}
const std::string eight_art=asset_root+"ui/approved/arena_eight/";
const Json& eight_layout() {
  static const Json layout=read_json(res_path(eight_art+"layout.json"));
  return layout;
}
// The bottom two controls each span a pair of columns.
int eight_navigation(int from,int x,int y,int arena) {
  if (from>=8) {
    if (y<0) return 4+(from-8)*2+arena%2;
    return std::clamp(from+x,8,9);
  }
  const int col=from%4;
  if (y>0) return from<4 ? from+4 : 8+col/2;
  if (y<0) return from>=4 ? from-4 : from;
  return from-col+std::clamp(col+x,0,3);
}
std::vector<Button> buttons(const State& s) {
  std::vector<Button> r;
  const auto page=approved_page(s);
  auto add = [&](int action,std::string label,glm::vec4 box,float split = -1) {
    r.push_back({std::move(label),box,action,split});
  };
  auto control = [&](int action,const char* id) {
    const auto& entry=approved_control(page,id);
    if (s.screen != Screen::Title || entry.value("enabled", true))
      add(action,entry.at("label"),ui_rect(entry.at("screen_rect_xyxy")),change_split(entry));
  };
  auto asset = [&](int action,const char* id,const char* label) { add(action,label,element_rect(page,id)); };
  switch (s.screen) {
    case Screen::Title:
      control(Play,"versus"); control(Help,"keys"); control(Quit,"quit");
      break;
    case Screen::Rules: {
      const std::array<bool,7> enabled{s.on("seats"),true,s.on("stock"),s.on("time_limit"),s.on("teams"),s.on("hazards"),s.on("pickups")};
      const auto& rows=approved_screen(page).at("setting_rows");
      for (int i=0;i<int(rule_actions.size());++i)
        if (enabled[i]) add(rule_actions[i],rows[i].at("label"),ui_rect(rows[i].at("row_bounds_xyxy")),change_split(rows[i]));
      control(Back,"back"); control(Save,"save_preset"); control(Next,"pick_arena");
      break;
    }
    case Screen::Arena:
      if (s.arenas.size()==8) {
        const auto& layout=eight_layout();
        for(int i=0;i<8;i++){
          const auto& a=s.arenas[i];
          add(ArenaFirst+i,a.name,ui_rect(layout.at("cards").at(a.id),false));
        }
        add(Back,"BACK",ui_rect(layout.at("controls").at("back")));
        add(Next,"CONFIRM",ui_rect(layout.at("controls").at("confirm")));
        break;
      }
      for (int i=0;i<std::min(10,int(s.arenas.size()));++i)
        add(ArenaFirst+i,s.arenas[i].name,element_rect(page,"a"+(i<9?std::string("0"):std::string())+std::to_string(i+1)+"_card"));
      control(Back,"back"); control(Next,"confirm");
      break;
    case Screen::Roster: {
      const int first=page_first(s);
      for (int i=first;i<std::min(first+roster_page_size,roster_size(s));++i) {
        const auto* entry=page_entry(s,i);
        add(FighterFirst+i,entry?entry->name:s.profiles[i].name,tile_rect(i-first));
      }
      if (custom_page(s)) {
        add(Back,"Back",{26,422,74,24});
        add(CreateFighter,"+ Create Fighter",{218,421,200,26});
        add(Ready,"Start",{533,422,74,24});
        add(Seat,s.edit_seat?"CPU "+std::to_string(s.edit_seat):"Human",{94,449,76,22});
        add(PagePrevious,"Prev",{226,449,56,22});
        add(PageNext,"Next",{354,449,56,22});
        break;
      }
      add(Back,"Back",{26,423,72,27});
      if (!s.base_pending && !s.roster.empty() && (s.roster.size()>1 || starter_count(s)>1))
        add(RosterToggle,catalog_open(s)?"Starters":"Roster",{103,444,77,26});
      add(Seat,s.edit_seat?"CPU "+std::to_string(s.edit_seat):"Human",{180,444,68,26});
      if (s.edit_seat) add(Level,"Lv. "+std::to_string(s.levels[s.edit_seat]),{246,444,52,26},272);
      if (roster_pages(s)>1) {
        add(PagePrevious,"Prev",{301,444,56,26});
        add(PageNext,"Next",{447,444,58,26});
      }
      add(Ready,"Start",{543,423,72,27});
      break;
    }
    case Screen::Paused:
      asset(Resume,"resume_focused","Resume"); asset(Help,"moves_keys","Moves / Keys");
      asset(Motion,"camera","Camera"); asset(Controller,"controller","Controller");
      asset(Title,"quit","Quit to title"); asset(Back,"back","Back");
      break;
    case Screen::Keys:
      for (int i=0;i<int(key_labels.size());++i)
        add(BindFirst+i,"",text_rect(page,"binding_"+std::to_string(i+1)));
      if (s.pending_keys.is_array()) add(ApplyKeys,"Apply bindings",{458,424,165,36});
      asset(Back,"back_focused","Back");
      break;
    case Screen::Controller:
      for (int i=0;i<2+(s.pad_scheme==1);++i) {
        const auto box=text_rect(page,"binding_"+std::to_string(i+1));
        add(PadScheme+i,"",box,box.x+box.z*.5f);
      }
      asset(Back,"back_focused","Back");
      break;
    case Screen::Camera:
      control(Shake,"shake"); control(Marker,"marker"); control(Framing,"framing");
      control(Motion,"motion"); control(Back,"back");
      break;
    case Screen::Results:
      if (s.results && show_winner(s)) add(Continue,"Continue",{258,438,124,42});
      else if (s.results) asset(Continue,"continue_focused","Continue");
      else {
        control(Rematch,"rematch");
        if (s.on("rules_menu")) control(ChangeRules,"change_rules");
        if (s.on("stage_menu")) control(ChangeArena,"pick_arena");
        control(Title,"title");
      }
      break;
    case Screen::Creator:
      add(NameField,"Character name",{28,63,583,50});
      add(PromptField,"Description",{37,115,566,228});
      add(AddPhoto,s.creator_photo.empty()?"Add photo":"Remove photo",{36,346,185,60});
      add(UseModel,"Use model",{238,346,182,60});
      add(ClearFields,"Clear",{432,346,173,60});
      add(Back,"Back",{112,409,145,57});
      add(ReviewFighter,"Review",{280,408,256,63});
      break;
    default: break;
  }
  return r;
}

bool in_rect(glm::vec2 p, const glm::vec4& r) { return p.x >= r.x && p.y >= r.y && p.x < r.x + r.z && p.y < r.y + r.w; }
void select_action(State& s, int action) {
  const auto group = buttons(s);
  const auto focus = std::find_if(group.begin(),group.end(),[action](const Button& button){return button.action==action;});
  s.selected = focus==group.end()?0:int(focus-group.begin());
}
void back(State& s) {
  switch (s.screen) {
    case Screen::Title: break;
    case Screen::Rules: screen(s,Screen::Title); break;
    case Screen::Arena: screen(s,s.on("rules_menu") ? Screen::Rules : Screen::Title); break;
    case Screen::Roster: screen(s,s.on("stage_menu") ? Screen::Arena : s.on("rules_menu") ? Screen::Rules : Screen::Title); break;
    case Screen::Match: screen(s,Screen::Paused); break;
    case Screen::Paused: screen(s,Screen::Match); break;
    case Screen::Camera: case Screen::Controller: screen(s,Screen::Paused); break;
    case Screen::Keys: s.capture_key=-1; s.pending_keys=nullptr; screen(s,s.keys_from); break;
    case Screen::Results: if (s.results) s.results=0; else screen(s,Screen::Title); break;
    case Screen::Loading: break;
    case Screen::Creator:
      screen(s,Screen::Roster);
      s.roster_page=std::clamp(s.creator_page,0,roster_pages(s)-1);
      select_action(s,CreateFighter);
      break;
  }
  emit(s,"ui_back");
}
int cycle(int value, int min, int max, int delta) { return min + (value - min + delta + max - min + 1) % (max - min + 1); }
void after_rules(State& s) {
  if (s.on("stage_menu")) screen(s,Screen::Arena);
  else if (s.on("roster_menu")) screen(s,Screen::Roster);
  else s.start();
}
void choose(Game& g, int action, int delta = 1) {
  auto& s = *g.platform_fight;
  if (action == Back) return back(s);
  if (action >= BindFirst && action < BindFirst + int(key_labels.size())) {
    s.capture_key = action-BindFirst;
    return emit(s,"ui_confirm");
  }
  if (action == ApplyKeys && s.pending_keys.is_array()) {
    s.save["keys"] = s.pending_keys;
    s.pending_keys = nullptr;
    s.capture_key = -1;
    save_state(g,s);
    return emit(s,"ui_confirm");
  }
  if (action >= ArenaFirst && action < Resume) { s.arena = action-ArenaFirst; return emit(s,"ui_confirm"); }
  if (s.screen == Screen::Roster && action >= FighterFirst) {
    const int index = action-FighterFirst;
    const auto* entry = page_entry(s,index);
    const int profile = catalog_open(s) ? (entry ? entry->profile : -1) : index;
    if (profile < 0 || profile >= int(s.profiles.size())) return emit(s,"ui_reject");
    s.choices[s.edit_seat] = profile;
    return emit(s,"ui_confirm");
  }
  switch (action) {
    case Play: if (s.on("rules_menu")) screen(s,Screen::Rules); else after_rules(s); break;
    case Help: s.keys_from = s.screen; screen(s,Screen::Keys); break;
    case Quit: g.state = "title"; s.toast = "Versus closed"; s.toast_time = 150; break;
    case Cpu: s.rules.cpus = cycle(s.rules.cpus,1,7,delta); break;
    case Level:
      if (s.screen == Screen::Roster) s.levels[s.edit_seat] = cycle(s.levels[s.edit_seat],1,9,delta);
      else { int l = cycle(s.levels[1],1,9,delta); for (int i = 1; i < 8; ++i) s.levels[i] = l; }
      break;
    case Stock: s.rules.stocks = cycle(s.rules.stocks,1,5,delta); break;
    case Timer: s.rules.minutes = cycle(s.rules.minutes/2,1,3,delta)*2+1; break;
    case Teams: s.rules.teams = !s.rules.teams; break;
    case Hazards: s.rules.hazards = !s.rules.hazards; break;
    case Items: s.rules.items = !s.rules.items; break;
    case Save:
      s.save["preset"] = {{"cpus",s.rules.cpus},{"stocks",s.rules.stocks},{"minutes",s.rules.minutes},
        {"teams",s.rules.teams},{"hazards",s.rules.hazards},{"items",s.rules.items},{"levels",s.levels},{"reduce_motion",s.reduce_motion}};
      save_state(g,s);
      s.toast = "Preset saved"; s.toast_time = 120;
      break;
    case Next:
      if (s.screen == Screen::Rules) after_rules(s);
      else if (s.on("roster_menu")) screen(s,Screen::Roster);
      else s.start();
      break;
    case Seat: s.edit_seat = cycle(s.edit_seat,0,s.rules.cpus,delta); select_action(s,action); break;
    case RosterToggle:
      s.roster_starters = !s.roster_starters;
      s.roster_page = 0;
      select_action(s,action);
      break;
    case PagePrevious: case PageNext:
      s.roster_page = cycle(s.roster_page,0,roster_pages(s)-1,action == PageNext ? 1 : -1);
      select_action(s,action);
      break;
    case Ready:
      if (!start_ready(s)) return emit(s,"ui_reject");
      s.start();
      break;
    case Rematch: s.start(); break;
    case CreateFighter:
      s.creator_page = s.roster_page;
      screen(s,Screen::Creator);
      if (s.creator_actors.empty()) s.creator_actors = actor_ids();
      break;
    case NameField: case PromptField: return;
    case AddPhoto:
      if (s.creator_dialog) return emit(s,"ui_reject");
      if (creator_locked(s)) return;
      if (!s.creator_photo.empty()) s.creator_photo.clear();
      else s.creator_dialog = creator_pick_photo();
      break;
    case UseModel: {
      const auto& ids = s.creator_actors;
      if (ids.empty()) return emit(s,"ui_reject");
      if (creator_locked(s)) return;
      const auto at = std::find(ids.begin(),ids.end(),s.creator_actor);
      s.creator_actor = at == ids.end() ? ids.front() : at+1 == ids.end() ? std::string() : *(at+1);
      break;
    }
    case ClearFields:
      if (creator_locked(s)) return;
      s.creator_name.clear(); s.creator_prompt.clear(); s.creator_actor.clear(); s.creator_photo.clear();
      break;
    case ReviewFighter: return creator_review(s);
    case Resume: screen(s,Screen::Match); break;
    case Motion:
      if (s.screen == Screen::Paused) screen(s,Screen::Camera);
      else { s.reduce_motion = !s.reduce_motion; s.save["reduce_motion"] = s.reduce_motion; save_state(g,s); }
      break;
    case Shake: s.camera_shake=!s.camera_shake; s.save["camera_shake"]=s.camera_shake; save_state(g,s); break;
    case Marker: s.camera_marker=!s.camera_marker; s.save["camera_marker"]=s.camera_marker; save_state(g,s); break;
    case Framing: s.camera_wide=!s.camera_wide; s.save["camera_wide"]=s.camera_wide; save_state(g,s); break;
    case Continue: s.results=0; break;
    case Controller: screen(s,Screen::Controller); break;
    case PadScheme: s.pad_scheme=!s.pad_scheme; s.save["pad_scheme"]=s.pad_scheme?"ultimate":"classic"; save_state(g,s); break;
    case StickMode: s.stick_tilt=!s.stick_tilt; s.save["right_stick"]=s.stick_tilt?"tilt":"smash"; save_state(g,s); break;
    case TapJump: s.tap_jump=!s.tap_jump; s.save["tap_jump"]=s.tap_jump; save_state(g,s); break;
    case ChangeRules: screen(s,Screen::Rules); break;
    case ChangeArena: screen(s,Screen::Arena); break;
    case Title: screen(s,Screen::Title); break;
    case Easier: case Harder:
      for (int i = 1; i <= s.rules.cpus; i++) s.levels[i] = std::clamp(s.levels[i] + (action == Harder ? 1 : -1),1,9);
      s.start();
      break;
    default: return;
  }
  emit(s,"ui_confirm");
}

int navigation(const std::vector<Button>& group, int selected, int x, int y) {
  if (group.empty()) return 0;
  int next = std::clamp(selected,0,int(group.size()-1));
  glm::vec2 from = glm::vec2(group[next].rect) + glm::vec2(group[next].rect.z,group[next].rect.w)*.5f;
  float distance = 1e9f;
  for (int i=0; i<int(group.size()); i++) {
    glm::vec2 to = glm::vec2(group[i].rect) + glm::vec2(group[i].rect.z,group[i].rect.w)*.5f;
    glm::vec2 gap = to-from;
    float primary = x*gap.x + y*gap.y, cross = std::abs(x*gap.y + y*gap.x);
    if (primary > 1 && primary + cross*3 < distance) distance = primary + cross*3, next=i;
  }
  return next;
}
void achievements(Game& g, State& s) {
  if (s.ach_saved || s.fighters.empty()) return;
  if (g.ai) return;
  s.ach_saved = true;
  Json stats=Json::array();
  for (int i=0;i<int(s.fighters.size());i++) {
    const auto& f=s.fighters[i];
    stats.push_back({{"seat",i},{"fighter",s.profiles[f.profile].id},{"ko",f.ko},{"falls",f.falls},{"damage",f.dealt},{"stocks",f.stock}});
  }
  s.save["last_match"]={{"arena",s.arenas[s.arena].id},{"frames",s.elapsed},{"winner",s.winner},{"seats",stats}};
  if (!s.on("achievements") || s.winner!=s.fighters.front().team) return save_state(g,s);
  auto& wins = s.save["arenas"];
  if (!wins.is_object()) wins = Json::object();
  wins[s.arenas[s.arena].id] = true;
  auto& known = s.save["achievements"];
  if (!known.is_object()) known = Json::object();
  const auto& f = s.fighters.front();
  auto unlock = [&](bool earns, const char* id, const char* label) {
    if (!earns || known.value(id,false)) return;
    known[id] = true;
    s.toast = label;
    s.toast_time = 240;
  };
  unlock(true,"first_clear","First clear");
  unlock(f.returns > 0,"rim_return","Rim return");
  unlock(f.parries >= 3,"clean_hold","Clean hold");
  unlock(f.stock == 1 && f.percent >= 100,"last_rivet","Last rivet");
  unlock(s.rules.hazards && !f.hazard_hit && (s.arenas[s.arena].hazard == 5 || s.arenas[s.arena].hazard == 9),"shift_sweep","Shift sweep");
  unlock(std::all_of(s.arenas.begin(),s.arenas.end(),[&](const auto& a){return wins.value(a.id,false);}),"all_arenas","All arenas");
  unlock(s.levels[1] >= 7,"expert_win","Expert clear");
  save_state(g,s);
}
}

bool owns(const Game& g) { return bool(g.platform_fight); }
void attach(Game& g) {
  if (!owns(g)) return;
  auto& s = *g.platform_fight;
  s.save = read_json(save_file(g));
  if (!s.save.is_object()) s.save = Json::object();
  if (s.save.contains("preset") && s.save["preset"].is_object()) settings(s,s.save["preset"]);
  s.reduce_motion = s.save.value("reduce_motion",s.reduce_motion);
  s.camera_shake = s.save.value("camera_shake",true);
  s.camera_marker = s.save.value("camera_marker",true);
  s.camera_wide = s.save.value("camera_wide",false);
  s.pad_scheme = s.save.value("pad_scheme",std::string("classic"))=="ultimate";
  s.stick_tilt = s.save.value("right_stick",std::string("smash"))=="tilt";
  s.tap_jump = s.save.value("tap_jump",true);
  auto name = [&](std::string v) {
    v = strip_edges(v);
    if (!v.empty() && std::none_of(s.name_pool.begin(),s.name_pool.end(),[&](const std::string& n){return to_lower(n)==to_lower(v);}))
      s.name_pool.push_back(std::move(v));
  };
  const auto names = read_json(res_path("res://library/screen_names.json"));
  if (names.is_array()) for (const auto& entry:names) if(entry.is_string()) name(entry.get<std::string>());
  const auto prompts = Json::parse(Lib::read_ref("res://library/prompts.json",Json::object()).dump(),nullptr,false);
  if (prompts.is_object() && prompts.contains("streamer") && prompts["streamer"].is_object())
    for (const auto& entry:prompts["streamer"].items()) name(entry.key());
  s.sound = [&g](const std::string& event) {
    const auto& s = *g.platform_fight;
    if (s.on("audio") && g.sfx) g.sfx(s.cues.value(event,"platform_fighter_"+event));
  };
  g.state = "title";
  g.load_visible = false;
  g.want = {};
  g.fp = false;
}
bool escape(Game& g) {
  if (!owns(g)) return false;
  back(*g.platform_fight);
  return true;
}
bool key_event(Game& g, int k) {
  if (!owns(g)) return false;
  auto& s=*g.platform_fight;
  if (s.screen == Screen::Creator) {
    g.accept = false;
    if (k == SDL_SCANCODE_ESCAPE) return false;
    const uint32_t bit = k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER ? confirm : k == SDL_SCANCODE_LEFT ? menu_left :
      k == SDL_SCANCODE_RIGHT ? menu_right : k == SDL_SCANCODE_UP ? menu_up : k == SDL_SCANCODE_DOWN ? menu_down : 0u;
    if (s.key_block & bit) return true;
    const auto group = buttons(s);
    s.selected = std::clamp(s.selected,0,int(group.size())-1);
    const int action = group[s.selected].action;
    auto* field = creator_field(s,action);
    const int x = (k == SDL_SCANCODE_RIGHT) - (k == SDL_SCANCODE_LEFT), y = (k == SDL_SCANCODE_DOWN) - (k == SDL_SCANCODE_UP);
    if (k == SDL_SCANCODE_BACKSPACE && field) { if (!creator_locked(s)) utf8_pop(*field); }
    else if (k == SDL_SCANCODE_V && s.creator_ctrl && field) {
      if (char* clip = SDL_GetClipboardText()) { creator_type(s,action,clip,true); SDL_free(clip); }
    } else if (k == SDL_SCANCODE_TAB) s.selected = cycle(s.selected,0,int(group.size())-1,s.creator_shift ? -1 : 1);
    else if (x || y) { s.selected = navigation(group,s.selected,x,y); emit(s,"ui_move"); }
    else if (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER) {
      if (action == NameField || action == PromptField) s.selected = std::min(s.selected+1,int(group.size())-1);
      else choose(g,action);
    }
    return true;
  }
  if (s.screen == Screen::Keys && s.capture_key >= 0) {
    if (k != SDL_SCANCODE_ESCAPE && k >= 4 && k < 480) {
      bool conflict = false;
      for (size_t i=0; i<default_keys.size(); i++) if (int(i) != s.capture_key && key(s,i)==k) conflict=true;
      if (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_EQUALS || k == SDL_SCANCODE_KP_PLUS) conflict=true;
      if (!conflict) {
        Json current = Json::array();
        for (size_t i=0; i<default_keys.size(); i++) current.push_back(int(i)==s.capture_key ? k : key(s,i));
        s.pending_keys = std::move(current);
        s.toast = "Apply to save binding";
      } else s.toast = "Key already assigned";
      s.toast_time = 120;
    }
    s.capture_key=-1;
    return true;
  }
  return false;
}
bool creator_text(Game& g, const std::string& typed) {
  if (!owns(g) || g.platform_fight->screen != Screen::Creator) return false;
  auto& s = *g.platform_fight;
  if (!typed.empty() && !s.creator_ctrl && !g.ai) {
    const auto group = buttons(s);
    creator_type(s,group[std::clamp(s.selected,0,int(group.size())-1)].action,typed,false);
  }
  return true;
}
void pointer(Game& g, const ShmInput& in, bool focused) {
  if (!owns(g)) return;
  auto& s = *g.platform_fight;
  uint32_t next = focused ? in.mouse_buttons : 0;
  const glm::vec2 at{in.mouse_x,in.mouse_y};
  const bool pressed = (next & 1) && !(s.mouse & 1);
  const bool moved = at != s.mouse_position;
  s.mouse_position=at;
  s.creator_ctrl = focused && (in.keys[SDL_SCANCODE_LCTRL] || in.keys[SDL_SCANCODE_RCTRL]);
  s.creator_shift = focused && (in.keys[SDL_SCANCODE_LSHIFT] || in.keys[SDL_SCANCODE_RSHIFT]);
  if (focused && (moved || pressed) && !g.ai && s.screen != Screen::Match) {
    const auto group = buttons(s);
    for (int i=0; i<int(group.size()); i++) if (in_rect(at,group[i].rect)) {
      if (s.screen != Screen::Creator || pressed) s.selected = i;
      const auto& button=group[i];
      if (pressed) {
        const float split = button.change_split >= 0 ? button.change_split : button.rect.x + button.rect.z*.5f;
        choose(g,button.action,at.x<split?-1:1);
      }
      break;
    }
  }
  s.mouse = next;
}
#include "platform_fight_pad.inc"
void tick(Game& g) {
  auto& s = *g.platform_fight;
  if (s.toast_time) --s.toast_time;
  creator_poll(s);
  g.state = s.screen == Screen::Match || s.screen == Screen::Paused ? "play" : "title";
  if (s.screen == Screen::Roster) s.roster_page = std::clamp(s.roster_page,0,roster_pages(s)-1);
  auto held = [&](int k) { return !g.typing && g.keys && g.keys[k]; };
  pad_track(s,held);
  // The shell reserves a separate input range for raw controller buttons and directional thresholds.
  const bool px = held(490), nx = held(491), py = held(492), ny = held(493);
  const bool south = held(494), east = held(495);
  const bool lb = held(498), rb = held(500), menu = held(501);
  const uint32_t pad = (nx ? menu_left : 0u) | (px ? menu_right : 0u) | (py ? menu_up : 0u) | (ny ? menu_down : 0u) |
                       (south ? confirm : 0u) | (east || menu ? cancel : 0u) | (lb ? page_left : 0u) | (rb ? page_right : 0u);
  const uint32_t board = (held(SDL_SCANCODE_LEFT) || held(key(s,0)) ? menu_left : 0u) |
                         (held(SDL_SCANCODE_RIGHT) || held(key(s,1)) ? menu_right : 0u) |
                         (held(SDL_SCANCODE_UP) || held(key(s,2)) ? menu_up : 0u) |
                         (held(SDL_SCANCODE_DOWN) || held(key(s,3)) ? menu_down : 0u) |
                         (held(SDL_SCANCODE_RETURN) || held(SDL_SCANCODE_KP_ENTER) ? confirm : 0u) |
                         (held(SDL_SCANCODE_PAGEUP) ? page_left : 0u) | (held(SDL_SCANCODE_PAGEDOWN) ? page_right : 0u);
  const bool accept = g.accept && !(s.key_block & confirm) && s.screen != Screen::Creator;
  g.accept = false;
  s.key_block &= board;
  const uint32_t fresh = (pad | (s.screen == Screen::Creator ? 0u : board & ~s.key_block)) & ~s.buttons;
  s.buttons = pad | board;
  if ((fresh & cancel) && !g.ai && (s.screen != Screen::Match || menu)) return back(s);
  if (s.screen == Screen::Loading) { s.step({}); return; }
  if (s.screen == Screen::Results && s.results && (g.ai || !(fresh & confirm) && !accept)) {
    if (s.results==victory_duration+1) s.results=1;
    s.step({});
    return;
  }
  if (s.screen == Screen::Roster && roster_pages(s)>1 && (fresh & (page_left|page_right)))
    return choose(g,(fresh & page_right)?PageNext:PagePrevious);
  if (s.screen != Screen::Match) {
    if (g.ai && s.screen != Screen::Paused && s.screen != Screen::Results) {
      if (s.screen == Screen::Creator) back(s);
      else if (start_ready(s)) s.start();
      return;
    }
    if (s.screen == Screen::Paused && g.ai) return screen(s,Screen::Match);
    auto group = buttons(s);
    if (group.empty()) return;
    s.selected = std::clamp(s.selected,0,int(group.size()-1));
    const int x = !!(fresh & menu_right) - !!(fresh & menu_left);
    const int y = !!(fresh & menu_down) - !!(fresh & menu_up);
    if (x || y) {
      auto id = group[s.selected].action;
      if (!y && group[s.selected].change_split >= 0) choose(g,id,x);
      else if(s.screen==Screen::Arena && s.arenas.size()==8) {
        s.selected=eight_navigation(s.selected,x,y,s.arena);
        if(s.selected<8) s.arena=s.selected;
        emit(s,"ui_move");
      } else { s.selected = navigation(group,s.selected,x,y); emit(s,"ui_move"); }
    }
    if (fresh & confirm || accept) choose(g,group[s.selected].action);
    g.accept = false;
    return;
  }
  g.accept = false;
  std::array<Input,8> in{};
  in[0] = g.ai ? s.bot(0) : player_input(s,held);
  if (!g.ai && (s.profiles[s.fighters.front().profile].id=="f22" || s.profiles[s.fighters.front().profile].id=="f50" || s.profiles[s.fighters.front().profile].id=="f54" || s.profiles[s.fighters.front().profile].id=="f55" || s.profiles[s.fighters.front().profile].id=="f56" || s.profiles[s.fighters.front().profile].id=="f57" || s.profiles[s.fighters.front().profile].id=="f58" || s.profiles[s.fighters.front().profile].id=="f59" || s.profiles[s.fighters.front().profile].id=="f60" || s.profiles[s.fighters.front().profile].id=="f48" || s.profiles[s.fighters.front().profile].id=="f45" || s.profiles[s.fighters.front().profile].id=="f43" || s.profiles[s.fighters.front().profile].id=="f40" || s.profiles[s.fighters.front().profile].id=="f38" || s.profiles[s.fighters.front().profile].id=="f35" || s.profiles[s.fighters.front().profile].id=="f33" || s.profiles[s.fighters.front().profile].id=="f31" || s.profiles[s.fighters.front().profile].id=="f29" || s.profiles[s.fighters.front().profile].id=="f27" || s.profiles[s.fighters.front().profile].id=="f25e" || s.profiles[s.fighters.front().profile].id=="f23" || s.profiles[s.fighters.front().profile].id=="f21e" || s.profiles[s.fighters.front().profile].id=="f20" || s.profiles[s.fighters.front().profile].id=="f18" || s.profiles[s.fighters.front().profile].id=="f16" || s.profiles[s.fighters.front().profile].id=="f15" || s.profiles[s.fighters.front().profile].id=="f14" || s.profiles[s.fighters.front().profile].id=="f13" || s.profiles[s.fighters.front().profile].id=="f11" || s.profiles[s.fighters.front().profile].id=="f10" || s.profiles[s.fighters.front().profile].id=="f08" || s.profiles[s.fighters.front().profile].id=="f07" || s.profiles[s.fighters.front().profile].starfloat || s.profiles[s.fighters.front().profile].flutter || s.profiles[s.fighters.front().profile].id=="f04" || s.profiles[s.fighters.front().profile].kong || s.profiles[s.fighters.front().profile].mario || s.profiles[s.fighters.front().profile].id=="f78" || s.profiles[s.fighters.front().profile].id=="f77" || s.profiles[s.fighters.front().profile].id=="f76" || s.profiles[s.fighters.front().profile].id=="f75" || s.profiles[s.fighters.front().profile].id=="f74" || s.profiles[s.fighters.front().profile].id=="f73" || s.profiles[s.fighters.front().profile].id=="f72" || s.profiles[s.fighters.front().profile].id=="f71" || s.profiles[s.fighters.front().profile].id=="f70" || s.profiles[s.fighters.front().profile].id=="f69" || s.profiles[s.fighters.front().profile].id=="f68" || s.profiles[s.fighters.front().profile].id=="f67" || s.profiles[s.fighters.front().profile].relic() || s.profiles[s.fighters.front().profile].id=="f65" || s.profiles[s.fighters.front().profile].id=="f64" || s.profiles[s.fighters.front().profile].id=="f63" || s.profiles[s.fighters.front().profile].id=="f62" || s.profiles[s.fighters.front().profile].id=="f61" || s.profiles[s.fighters.front().profile].id=="f60e" || s.profiles[s.fighters.front().profile].customizable || s.profiles[s.fighters.front().profile].pulse || s.profiles[s.fighters.front().profile].rigged || s.profiles[s.fighters.front().profile].id=="f04e"))
    in[0].taunt=held(SDL_SCANCODE_1)?1:held(SDL_SCANCODE_2)?2:held(SDL_SCANCODE_3)?3:pad_taunt(s,held);
  for (int i=1;i<int(s.fighters.size());i++) in[i] = s.bot(i);
  if (!g.ai && s.profiles[s.fighters.front().profile].customizable)
    for (int j=0;j<4;++j) if (held(SDL_SCANCODE_4+j)) in[0].cycle=j+1;
  s.step(in);
  const glm::vec2 p = s.fighters.front().p;
  g.player.position = {p.x,p.y,0};
  g.want = {float(in[0].x),0,0};
  if (s.screen == Screen::Results) {
    achievements(g,s);
    if (show_winner(s) && !s.reduce_motion) s.results=victory_clock_origin;
  }
  follow_camera(s);
}
#include "platform_fight_camera.inc"
std::string plan(const Game& g) {
  if (!owns(g)) return "";
  const auto& s = *g.platform_fight;
  if (s.screen == Screen::Results) return "Stock match complete";
  if (s.screen != Screen::Match || s.countdown) return "Set up stock match";
  return "Goal: remove opposing stocks. Approach, guard and recover using the visible arena.";
}
}

namespace PlatformFight {
#include "platform_fight_tournament_hud.inc"
namespace {
std::string clip_name(const Fighter& f, bool winner, const Profile& profile) {
  static constexpr const char* directions[] = {"forward","up","down"};
  static constexpr const char* air[] = {"neutral","forward","back","up","down","hook"};
  static constexpr const char* throws[] = {"forward","back","up","down"};
  static constexpr const char* specials[] = {"neutral","side","up","down"};
  if (winner) return "win";
  if(profile.id=="f78" && f.action==Action::Special){
    if(f.variant==2 && f.sky.octa)return "octa";
    if(f.variant<2 && f.charge && f.frame<f.move.start)return f.variant?"shadow":"focus";
  }
  if(profile.id=="f77" && f.action==Action::Special){
    if(!f.variant && f.option)return f.option==1?"craft":"build";
    if(f.variant==3 && f.option==3)return "wire";
  }
  if(profile.id=="f76"){
    if(f.action==Action::Jab && f.variant>=3)return f.variant==3?"rapid":"rapid_end";
    if(f.action==Action::Special && f.variant==2 && f.started_air)return "hook";
    if(f.action==Action::Special && !f.variant && f.option)return "right_air";
    if(f.arms[0].tick && f.arms[1].tick)return "dual";
  }
  if(profile.id=="f75"){
    if(f.action==Action::Jab && f.variant>=3)return f.variant==3?"rapid":"rapid_end";
    if(f.action==Action::Special && !f.variant && f.charge && f.frame<18)return "focus";
  }
  if(profile.id=="f74"){
    if(f.action==Action::Special){
      if(f.command==5)return "geyser";
      if(f.command==6)return "wolf";
      if(f.command==2 || f.command==8)return "crack";
      if(f.command==4)return "tackle_input";
    }
    if(f.action==Action::Tilt && f.command==7)return "dodge_upper";
  }
  if(profile.id=="f73"){
    if(f.action==Action::Jab && f.variant>=3)return f.variant==3?"rapid":"rapid_end";
    if(f.action==Action::Special){
      if(f.variant==2 && f.charge && f.frame<f.move.start)return "spring_hold";
      if(f.variant==1 && f.option<0)return "trip";
      if(!f.variant && f.option)return "barrage";
    }
    if(f.carrying_egg && f.action==Action::Neutral && !f.stun)return "egg_hold";
  }
  if(profile.id=="f72" && f.action==Action::Special){
    if(f.variant<3 && f.charge && f.frame<f.move.start)return "channel";
    if(f.variant==3 && f.spell>=0){
      if((f.spell>=4 && f.spell<=6) || f.spell==10)return "slash";
      if(f.spell==11)return "metal";
      if(f.spell==12 || f.spell==13)return "burst";
      if(f.spell==18)return "heal";
      if(f.spell==19)return "zoom";
      return "cast";
    }
  }
  if(profile.id=="f71"){
    if(f.apparition && f.action==Action::Neutral && !f.stun)return "summon";
    if(f.action==Action::Special){
      if(!f.variant && f.option)return f.option==1?"vault":f.option==2?"twirl":"dive";
      if(f.variant==2 && f.levin)return "wings";
      if(f.variant==3 && f.option)return f.option==2?"reflect":"counter";
    }
  }
  if(profile.id=="f70"){
    if(f.action==Action::Jab && f.variant>=3)return f.variant==4?"footstool":"rapid";
    if(f.action==Action::Special){
      if(!f.variant && f.option)return "spit";
      if(f.variant==3 && f.frame<f.move.start && f.charge)return "flex";
      if(f.variant==1 && !f.option && f.frame<f.move.start)return "inhale";
    }
  }
  if(profile.id=="f69" && f.action==Action::Special){
    if(f.variant==1 && f.power && f.frame-f.slope>=29 && f.option)
      return f.option==1?"drop":f.option==2?"clothesline":"clash";
    if(f.variant==2 && f.slope)return "impact";
    if(f.variant==3 && f.charge)return "bank";
  }
  if(profile.id=="f68"){
    if(f.action==Action::Special && !f.variant && f.power==1)return "release";
    if(f.action==Action::Special && f.variant==1 && f.power)return "reel";
  }
  if(profile.id=="f67"){
    if(f.action==Action::Heavy && !f.variant && f.option)return f.option==1?"punch_high":"punch_low";
    if(f.action==Action::Special && !f.variant && f.levin)return "inhale";
    if(f.action==Action::Special && f.variant==3 && f.charge)return "retaliate";
  }
  if(profile.relic()){
    if(f.action==Action::Jab && f.variant==3)return "chain_hold";
    if(f.action==Action::Tilt && f.variant==2 && f.option)return "slide_kick";
  }
  if(profile.id=="f65"){
    if(f.action==Action::Jab && f.variant==3)return "needle";
    if(f.action==Action::Special){
      if(!f.variant && f.charge && f.frame<f.move.start)return "windup";
      if(f.variant==2 && f.option)return f.option==1?"blitz_forward":f.option==2?"blitz_back":"blitz_down";
      if(f.variant==1 && f.levin)return "rush_throw";
    }
  }
  if(profile.id=="f64" && f.action==Action::Special){
    if(!f.variant && f.option)return "refill";
    if(f.variant==3 && f.frame<f.move.start && f.charge)return "windup";
  }
  if(profile.id=="f63"){
    if(f.action==Action::Special && f.variant==1){
      if(f.started_air)return f.reverse?"after_down":"after_up";
      if(f.option)return "slide_kick";
    }
    if(f.action==Action::Special && f.variant==3 && f.charge)return "time_stop";
    if(f.action==Action::Signature && f.art_time)return "climax_start";
    if(f.action==Action::Tilt && !f.variant && f.option)return f.option==1?"twist":"rising";
    if(f.action==Action::Air && f.variant==1 && f.option)return f.option==1?"sweep":"swing";
    if(f.action==Action::Air && f.option && (!f.variant || f.variant==3))return f.variant?"moon_hold":"spin_hold";
  }
  if(profile.id=="f62" && f.action==Action::Special){
    if(!f.variant && f.option)return "bite";
    if(f.variant==1 && f.option>=2)return f.option==2?"kick_front":"kick_back";
    if(f.variant==3 && f.charge)return "surge";
  }
  if(profile.id=="f61" && f.action==Action::Special){
    if(f.levin)return std::string("limit_")+specials[f.variant];
    if(f.variant==2 && f.option)return "plunge";
    if(f.variant==1 && f.option<2)return f.option?"cross_two":"cross_one";
  }
  if(profile.id=="f60" || profile.id=="f60e"){
    if(profile.id=="f60e" && f.action==Action::Special && f.command>=4){
      if(f.strong_input && f.frame>=f.move.start)return f.command==5?"nata_cancel":"oosoto_cancel";
      return f.command==5?"nata":"oosoto";
    }
    if(f.action==Action::Jab && f.strong_input)return f.close_input?"jab_close":"jab_far";
    if(f.action==Action::Tilt && f.strong_input)return std::string("strong_")+directions[f.variant];
    if(f.action==Action::Tilt && !f.variant && f.close_input)return "hook";
    if(f.action==Action::Signature && f.finisher_kind==2)return "distant";
    if(f.action==Action::Signature && f.finisher_kind==3)return "fallback";
  }
  if (profile.customizable && f.action==Action::Special && f.option)
    return std::string("special_")+specials[f.variant]+"_"+std::to_string(f.option);
  if(profile.id=="f45" && f.action==Action::Special){
    if(!f.variant && f.option)return "release";
    if(f.variant==3 && f.option)return f.option==1?"water":"chop";
  }
  if(profile.id=="f43"){
    if(f.action==Action::Air && f.variant==5)return "aerial_grab";
    if(f.action==Action::Special && f.variant==2 && f.started_air)return "air_spin";
  }
  if(profile.id=="f29"){
    if(f.action==Action::Air && f.variant==5)return "grab_air";
    if(f.action==Action::Tilt && !f.variant && f.slope)return f.slope>0?"tilt_high":"tilt_low";
    if(f.action==Action::Special && f.variant==3 && f.option)return "flip_kick";
    if(f.landing && f.option==16)return "aerial_down_land";
  }
  if(profile.id=="f31" && f.action==Action::Special && f.variant==3 && f.option)return "trigger";
  if (profile.id=="f51" && f.action==Action::Tilt && !f.variant && f.slope)
    return f.slope>0?"tilt_high":"tilt_low";
  if (f.action==Action::Taunt) return std::string("taunt_")+directions[f.variant];
  if(profile.id=="f14" && f.action==Action::Special && f.variant==2 && f.started_air)return "air_spin";
  if(profile.id=="f13"){
    if(f.action==Action::Neutral && f.flutter_left>0)return "hover";
    if(f.action==Action::Special && f.variant==3 && f.option)return "throw_item";
  }
  if(profile.id=="f11" && f.action==Action::Special && f.variant==3 && f.started_air)return "air_kick";
  if(profile.id=="f10" && f.action==Action::Special && f.variant==2 && f.option==1)return "thunder_launch";
  if (profile.custom() && f.action==Action::Special && f.variant==profile.windup && f.charge && f.frame<f.move.start)
    return "windup";
  if(profile.starfloat && f.action==Action::Special){
    if(!f.variant && f.option==2)return "spit";
    if(!f.variant && f.option==1)return "copy_fire";
    if(f.variant==1 && f.charge && f.frame<12)return "hammer_hold";
  }
  if(profile.flutter && f.action==Action::Special && f.variant==3 && f.started_air)return "special_down_air";
  if (profile.flutter && f.flutter_left>0 && !f.grounded && !f.stun && f.action==Action::Neutral) return "flutter";
  if (profile.starfloat && !f.grounded && f.air_jumps<profile.jumps && f.action==Action::Neutral && !f.stun && !f.hang && f.held_by<0 && !f.stand) return "star_float";
  if (f.stand) return "revive";
  if (f.hang) return "ledge_hang";
  if (profile.articulated() && f.held_by>=0) return "held";
  if(profile.id=="f04"){
    if(f.action==Action::Air && f.variant==5)return "aerial_grab";
    if(f.action==Action::Special && f.variant==2 && f.started_air)return "special_up_air";
  }
  if(profile.kong){
    if(f.action==Action::Grab && f.caught>=0 && f.option)return "cargo";
    if(f.action==Action::Throw && f.option){
      static const char* cargo_names[]={"cargo_forward","cargo_back","cargo_up","cargo_down"};
      return cargo_names[f.variant];
    }
    if(f.action==Action::Special && f.started_air && f.variant>=2)return f.variant==2?"special_up_air":"special_down_air";
  }
  if (profile.articulated() && f.action==Action::Grab && f.caught>=0) return f.pummel?"pummel":"hold";
  if (profile.id=="f03" && f.stun && glm::length(f.launch)>8 && f.percent>=100) return "ko";
  if (profile.id=="f03" && f.action==Action::Special && f.variant==0 && f.charge && f.frame<f.move.start)
    return "wind_hold";
  if ((profile.id=="f79"||profile.id=="f80") && f.stun && glm::length(f.launch)>8 && f.percent>=100) return "ko";
  if((profile.id=="f79"||profile.id=="f80")){
    if(f.f79.returning)return "catch";
    if(f.f79.flash)return "foresight";
    if(f.action==Action::Jab&&f.variant>=3)return f.variant==3?"rapid":"rapid_end";
    if(f.action==Action::Special&&f.variant==3)return "swap";
    if(f.action==Action::Special&&!f.variant&&f.charge&&f.frame<f.move.start)return "charge";
  }

  if (profile.id=="f81" && f.stun && glm::length(f.launch)>8 && f.percent>=100) return "ko";
  if(profile.id=="f81"){
    if(f.f81.squat)return "squat";
    if(f.action==Action::Jab&&f.variant==10)return "flash";
    if(f.action==Action::Tilt&&f.f81.code>=2){
      const char* names[]={"","","back_spin","jump_side","roundhouse","tsunami","stature","crouch_jab","crusher","crouch_spin","rise","splits","wind","electric","dragon","spin_hook"};
      return names[f.f81.code];
    }
    if(f.action==Action::Throw&&f.f81.code==16)return "throw_gates";
    if(f.action==Action::Special&&f.variant==3&&f.f81.phase)return f.f81.phase==3?"miss_upper":"slam";
  }

  if ((profile.id=="f82"||profile.id=="c_orehagora"||profile.id=="c_ctho"||profile.id=="c_ladylimee"||profile.lean_window()||profile.scarf_pin()||profile.companion()||profile.fortune) && f.stun && glm::length(f.launch)>8 && f.percent>=100) return "ko";
  if(profile.id=="f82"&&f.action==Action::Special){
    if(!f.variant&&f.f82.magic)return f.f82.magic==1?"thunder":"ice";
    if(f.variant==3&&f.f82.riposte)return "riposte";
  }
  if(profile.id=="f82"&&f.action==Action::Tilt&&!f.variant&&f.f82.stage)return f.f82.stage==1?"jab_2":"jab_3";
  if(profile.id=="f82"&&f.action==Action::Air&&f.variant<2&&f.f82.stage)return f.variant?(f.f82.stage==1?"fair_two":"fair_three"):(f.f82.stage==1?"nair_two":"nair_three");
  if(profile.id=="f82"&&f.action==Action::Neutral&&!f.grounded&&!f.air_jumps&&!f.stun&&f.jump_age<38)return "double_jump";

  if (profile.kong && f.action==Action::Special && f.variant==0 && f.charge && f.frame<f.move.start)
    return "punch_hold";
  if(profile.id=="f47" && f.action==Action::Special && f.variant==3 && f.f47.mistimed)return "breath_miss";
  if(profile.id=="f49" && f.action==Action::Heavy && !f.variant && f.f49.angle && (!f.charge || f.frame>=f.move.start))return f.f49.angle>0?"smash_high":"smash_low";
  if(profile.id=="f49" && f.f49.counter)return "slip_return";
  if(profile.id=="f49" && f.f49.uppercut)return "ko_uppercut";
  if (profile.pulse_kit() && profile.id!="f36" && f.action==Action::Special && f.variant==0 && f.charge && f.frame<f.move.start)
    return "pulse_hold";
  if (profile.mario && f.action==Action::Special && f.variant==3 && f.charge && f.frame<f.move.start)
    return "pump_hold";
  if (profile.articulated() && f.landing && f.grounded && f.action==Action::Neutral && !f.shield && glm::length(f.launch)<.1f) return "land";
  if(profile.id=="f49" && f.f49.prone)return "floor_rest";
  if(profile.id=="f49" && f.action==Action::FloorBlow)return "floor_strike";
  if(profile.id=="f49" && f.action==Action::TechRoll)return "roll";
  if(profile.id=="f49" && f.action==Action::Dodge && f.grounded && f.variant==2)return "spot";
  if (f.parry_pose) return "parry";
  if (f.stun > 33 && f.shield_hp < 21) return "shield_break";
  if (f.shield) return "shield";
  if (profile.articulated() && f.stun && glm::length(f.launch)<=8) {
    static constexpr const char* reactions[]={"hurt_head_light","hurt_head_heavy","hurt_leg_light","hurt_leg_heavy"};
    return reactions[std::clamp(f.hurt_pose,0,3)];
  }
  if (f.stun) return glm::length(f.launch)>8 ? "tumble" : "hurt";
  switch (f.action) {
    case Action::Taunt: return f.variant==0?"taunt_side":f.variant==1?"taunt_up":"taunt_down";
    case Action::Jab: if(f.f26.rapid)return "rapid"; if(f.f28.rapid)return "rapid"; if(f.f28e.rapid)return "rapid"; return "jab_" + std::to_string(f.variant+1);
    case Action::Tilt: return std::string("tilt_")+directions[f.variant];
    case Action::Dash: return "dash_attack";
    case Action::Heavy: if(profile.id=="f03"&&f.f03.second)return "follow"; return f.charge && f.frame < f.move.start ? "charge" : std::string("heavy_")+directions[f.variant];
    case Action::Air: if(f.variant==5)return profile.id=="f37"?"zair":"tether"; return std::string("aerial_")+air[f.variant];
    case Action::Grab: return "grab";
    case Action::Throw: return std::string("throw_")+throws[f.variant];
    case Action::Special:
      if(profile.id=="f36"&&f.variant==1){if(f.caught>=0)return f.f36.branch==3?"flip_jump":f.f36.branch==2?"flip_hit":"cling";if(f.f36.branch==1)return "flip_kick";}
      if(profile.id=="f36"&&f.variant==3&&f.f36.branch==8)return "shrug";
    if(profile.id=="f03"&&f.variant==2&&f.startedAir)return "spin_air";if(profile.id=="f03"&&f.variant==3&&f.f03.trigger)return "trigger"; return std::string("special_")+specials[f.variant==4?0:f.variant];
    case Action::Signature: return "signature";
    case Action::Dodge: if(profile.id=="f03"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f04e"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f09"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f12"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f13e"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f17"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f19"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f21"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f24"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f25"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f26"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f28"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f28e"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f30"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f32"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f34"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f36"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f37"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f39"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f41"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f42"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f44"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f46"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f47"&&f.grounded&&!f.variant)return "spot"; if((profile.id=="f79"||profile.id=="f80")&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f81"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="f82"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="c_orehagora"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="c_ctho"&&f.grounded&&!f.variant)return "spot"; if(profile.id=="c_ladylimee"&&f.grounded&&!f.variant)return "spot"; if(profile.lean_window()&&f.grounded&&!f.variant)return "spot"; if(profile.scarf_pin()&&f.grounded&&!f.variant)return "spot"; if(profile.companion()&&f.grounded&&!f.variant)return "spot"; if((profile.bee||profile.tiger||profile.fortune)&&f.grounded&&!f.variant)return "spot"; return f.grounded ? "roll" : "dodge";
    case Action::Climb: return f.variant ? "ledge_roll" : "ledge_climb";
    case Action::LedgeAttack: return "ledge_attack";
    case Action::LedgeJump: return "ledge_jump";
    default: break;
  }
  if (!f.grounded) return f.v.y > 2 ? "jump" : f.v.y > -2 ? "apex" : "fall";
  return std::abs(f.v.x) > 4.5f ? "run" : std::abs(f.v.x) > .2f ? "walk" : "idle";
}
struct Pose { glm::quat r{1,0,0,0}; glm::vec3 t{}; };
struct PoseKey { int frame; std::map<std::string,Pose> nodes; };
struct Clip { int frames; bool loop; std::vector<PoseKey> keys; };
using Clips = std::map<std::string, Clip>;
const Clips& motion(const std::string& path) {
  static std::map<std::string,Clips> cache;
  auto [entry, inserted] = cache.try_emplace(path);
  if (!inserted) return entry->second;
  Json spec = read_json(res_path(path));
  if (!spec.is_object() || !spec.contains("clips")) return entry->second;
  try {
    for (const auto& [name,j] : spec["clips"].items()) {
      Clip c{j.at("frames"),j.at("loop"),{}};
      for (const auto& k : j.at("keys")) {
        PoseKey frame{k.at("frame"),{}};
        for (const auto& [node,o] : k.at("offsets").items()) {
          Pose p;
          if (o.contains("rotation")) {
            const auto& r = o["rotation"];
            p.r = glm::normalize(glm::quat(r[3],r[0],r[1],r[2]));
          }
          if (o.contains("translation")) p.t = v3(o["translation"]);
          frame.nodes[node] = p;
        }
        c.keys.push_back(std::move(frame));
      }
      entry->second[name] = std::move(c);
    }
  } catch (const Json::exception&) { entry->second.clear(); }
  return entry->second;
}
Pose pose(const PoseKey& k, const std::string& node) {
  auto p=k.nodes.find(node);
  return p==k.nodes.end() ? Pose{} : p->second;
}

// The kit is ordinary depth-tested geometry. Every attachment uses the same
// interpolated transforms as the actor, including the hand and chest pivots.
void kit_draw(const char* name,const glm::mat4& at,float scale=1.f) {
  if (scale<=.001f) return;
  if (const auto* m=load_glb(asset_root+"props/f01_"+name+".glb",Json::object()))
    model_draw(*m,glm::scale(at,glm::vec3(scale)));
}
void mario_kit(const State& s,const Fighter& f,const Model& model,const glm::mat4& at,
               const std::map<int,glm::mat4>& local) {
  const float frame=float(f.frame), start=float(f.move.start);
  const float age=frame-start;
  auto ramp=[](float x) { x=std::clamp(x,0.f,1.f);return x*x*(3-2*x); };
  const float deploy=ramp(frame/6)*ramp((f.move.total-frame)/8);
  std::vector<glm::mat4> world(model.nodes.size());
  glm::mat4 chest=at;
  glm::vec3 palm{},other{};
  for (int i=0;i<int(model.nodes.size());++i) {
    const auto& n=model.nodes[i];
    const auto found=local.find(i);
    world[i]=(n.parent<0 ? at : world[n.parent])*(found==local.end()?node_local(n):found->second);
    if (n.name=="chest") chest=world[i];
    if (n.name=="mesh_palm_L" || n.name=="mesh_palm") {
      auto& hand=n.name=="mesh_palm_L"?palm:other;
      hand=glm::vec3(world[i]*glm::vec4((n.mesh.bounds.high+n.mesh.bounds.low)*.5f,1));
    }
  }
  auto anchor=[&](glm::vec3 p) {
    auto a=at;
    a[3]=glm::vec4(p,1);
    return a;
  };
  if (f.action==Action::Signature) {
    if (age<-12 || age>49) return;
    const float strength=ramp((age+12)/12)*ramp((49-age)/7);
    const float length=.19f+std::min(5.76f,1.18f+.134f*age)*ramp((age+6)/6);
    for(int j=0;j<2;++j) {
      const float phase=(s.reduce_motion?0.f:age*.23f)+glm::pi<float>()*j;
      auto flame=glm::rotate(glm::translate(at,{.51f,.9f,0}),phase,glm::vec3(1,0,0));
      kit_draw("flare",glm::scale(flame,glm::vec3(length,strength,strength)));
    }
  } else if(f.variant==0) {
    if (age<0) kit_draw("ember",anchor(palm),ramp(frame/start)*.85f);
  } else if(f.variant==1) {
    const float wind=ramp((age+9)/10);
    const float follow=ramp((age-3)/12);
    auto pivot=glm::rotate(anchor(palm),glm::mix(2.6f,-.15f,wind)-follow*2.4f,glm::vec3(0,1,0));
    // Drop the trailing edge to ankle height at the start of the reflect window.
    const float sweep=.22f-.59f*ramp((age+4)/4)+.69f*ramp(age/7);
    pivot=glm::rotate(pivot,sweep,glm::vec3(0,0,1));
    kit_draw("cape",pivot,deploy*ramp((age+10)/7)*ramp((19-age)/9));
  } else if(f.variant==2) {
    for(int j=0;j<7;j++) {
      float t=(age-2*j)/16;
      if (t<0 || t>1) continue;
      auto coin=glm::translate(at,{.36f+.17f*j,1.53f-1.5f*t+.18f*std::sin(t*glm::pi<float>()),.25f});
      if(!s.reduce_motion) coin=glm::rotate(coin,t*8.f,glm::vec3(0,1,0));
      kit_draw("token",coin,ramp(t*6)*ramp((1-t)*3));
    }
  } else {
    kit_draw("pack",chest,deploy);
    auto nozzle=anchor((palm+other)*.5f);
    kit_draw("spout",nozzle,deploy);
    if (f.charge && age<0)
      kit_draw("spray",glm::translate(nozzle,{.25f,0,0}),.18f+.22f*f.charge/48.f);
    if (age>=0 && age<13) {
      const float mist=(.56f+.37f*f.charge/48.f)*ramp((13-age)/5);
      auto tip=glm::translate(nozzle,{.18f,0,0});
      for (int j=0;j<3;j++) {
        const float length=std::min(1.f,(age+1)*.14f);
        kit_draw("spray",glm::translate(tip,{(.27f+j*.31f)*length,0,0}),mist);
      }
    }
  }
}
void kong_kit(const Profile& p,const Fighter& f,const Model& model,const glm::mat4& at,
              const std::map<int,glm::mat4>& local) {
  const int age=f.frame-f.move.start;
  const bool finale=f.action==Action::Signature;
  const auto dir=p.preview_dir.empty()?asset_root+"props/":p.preview_dir+"kit/";
  if(finale && age>=0 && age<=76 && f.power){
    if(const auto* leaves=load_glb(dir+"f02_jungle.glb",Json::object())){
      auto scene=glm::translate(glm::mat4(1.f),glm::vec3(at[3])+glm::vec3(.51f*f.facing,-.13f,-.94f));
      model_draw(*leaves,glm::scale(scene,{.75f,.77f,1.f}));
    }
  }
  if (!finale && f.variant==3 && !f.started_air && f.grounded && age>=0 && age<12) {
    if(const auto* dust=load_glb(dir+"f02_dust.glb",Json::object())){
      auto plume=glm::translate(glm::mat4(1.f),glm::vec3(at[3])+glm::vec3(.41f*f.facing,.02f,.51f));
      model_draw(*dust,glm::scale(plume,{1.1f+.13f*age,1.2f-.09f*age,1.f}));
    }
    const auto* ridge=load_glb(dir+"f02_shock.glb",Json::object());
    if (!ridge) return;
    for (float side:{0.f,glm::pi<float>()}) {
      auto base=glm::rotate(at,side,{0,1,0});
      base=glm::translate(base,{.42f+.114f*age,.015f,.02f});
      model_draw(*ridge,glm::scale(base,{.92f,1.65f*(1-age/12.f),1.f}));
    }
    return;
  }
  if (finale ? age<0 || age>74 || age>64 && age<70 :
      f.variant==0 ? f.charge<4 || age>5 :
      f.variant!=2 || age<0 || age>=f.move.active) return;
  const auto* streak=load_glb(dir+"f02_sweep.glb",Json::object());
  if (!streak) return;
  std::vector<glm::mat4> world(model.nodes.size());
  for (int i=0;i<int(model.nodes.size());++i) {
    const auto& node=model.nodes[i];
    auto found=local.find(i);
    world[i]=(node.parent<0?at:world[node.parent])*(found==local.end()?node_local(node):found->second);
    const bool near_hand=node.name=="near_hand";
    if (!near_hand && node.name!="far_hand") continue;
    if (finale ? near_hand!=(age/2%2==0) : !near_hand && f.variant!=2) continue;
    auto hand=at;
    hand[3]=world[i][3];
    if (!finale && f.variant==2) hand=glm::rotate(hand,float(age)*.34f,{0,1,0});
    else if (!finale && age<0) hand=glm::rotate(hand,float(f.charge)*.26f,{0,0,1});
    const float size=finale?.72f:f.variant==2?.85f:.52f+f.charge*.011f;
    model_draw(*streak,glm::scale(hand,glm::vec3(size)));
  }
}
void suit_effect(const Profile& p,const char* part,const glm::mat4& at,float scale) {
  if (scale<=.001f) return;
  const auto dir=p.preview_dir.empty()?asset_root+"props/":p.preview_dir+"kit/";
  if (const Model* mesh=load_glb(dir+p.id+"_"+part+".glb",Json::object()))
    model_draw(*mesh,glm::scale(at,glm::vec3(scale)));
}
void star_kit(const State& s,const Profile& p,const Fighter& f,const glm::mat4& at) {
  const int age=f.frame-f.move.start;
  if (age < -6 || age>=f.move.active+6) return;
  const float fade=std::clamp(std::min(age+6,f.move.active+6-age)/6.f,0.f,1.f);
  if (f.action==Action::Signature) {
    suit_effect(p,"star",glm::translate(at,{.94f,.40f,.18f}),1.32f*fade);
  } else if (f.variant==0) {
    auto wind=glm::translate(at,{0,.42f,0});
    if (!s.reduce_motion) wind=glm::rotate(wind,age*.22f,{1,0,0});
    suit_effect(p,"wind",wind,fade);
  } else if (f.variant==1) {
    suit_effect(p,"star",glm::translate(at,{.54f,.49f,.22f}),.77f*fade);
  } else if (f.variant==2) {
    auto rise=glm::rotate(glm::translate(at,{0,.16f,.20f}),glm::pi<float>()*.5f,{0,0,1});
    suit_effect(p,"streak",rise,fade);
  } else for (float side:{-1.f,1.f}) {
    auto ring=glm::translate(at,{side*.47f,.10f,.10f});
    if (side<0) ring=glm::rotate(ring,glm::pi<float>(),{0,1,0});
    suit_effect(p,"streak",ring,fade);
  }
}
void flutter_kit(const State& s,const Profile& p,const Fighter& f,const glm::mat4& at) {
  const int age=f.frame-f.move.start;
  if (f.variant==0 && age>=-4 && age<=11) {
    const float span=std::clamp(std::min((age+4)/4.f,(11-age)/6.f),0.f,1.f);
    auto tongue=glm::translate(at,{.548f,.828f,.03f});
    suit_effect(p,"tongue",glm::scale(tongue,{1.48f*span,1,1}),1);
  } else if (f.variant==1 && age>=-3 && age<=29) {
    const float span=std::clamp(std::min(age+3,29-age)/4.f,0.f,1.f);
    auto shell=glm::translate(at,{0,.70f,0});
    if (!s.reduce_motion) shell=glm::rotate(shell,-age*.29f,{0,0,1});
    suit_effect(p,"egg",shell,span*1.12f);
  } else if (!s.reduce_motion && f.variant>=2 && age>=0 && age<f.move.active) {
    for (float side:{-1.f,1.f}) {
      auto arc=glm::translate(at,{side*.32f,f.variant==3?.05f:.35f,side*.13f});
      if (side<0) arc=glm::rotate(arc,glm::pi<float>(),{0,1,0});
      suit_effect(p,"arc",arc,.76f+.16f*std::cos(age*.7f));
    }
  }
}
void suit_kit(const State& s,const Profile& p,const Fighter& f,const Model& model,const glm::mat4& at,
              const std::map<int,glm::mat4>& local) {
  const int age=f.frame-f.move.start;
  const bool ultimate=f.action==Action::Signature;
  if (ultimate || f.variant==0) {
    if (age>=0 || f.frame<3) return;
    std::vector<glm::mat4> world(model.nodes.size());
    glm::vec3 center{};
    int hands=0;
    for (int i=0;i<int(model.nodes.size());++i) {
      const auto& n=model.nodes[i];
      auto m=local.find(i);
      world[i]=(n.parent<0?at:world[n.parent])*(m==local.end()?node_local(n):m->second);
      if (n.name=="near_hand" || n.name=="far_hand") {
        center+=glm::vec3(world[i][3]); ++hands;
      }
    }
    if (hands!=2) return;
    auto held=at;
    held[3]=glm::vec4(center*.5f+glm::vec3(.14f*f.facing,0,0),1);
    if (!s.reduce_motion) held=glm::rotate(held,(f.frame+f.charge)*.16f,{1,0,0});
    suit_effect(p,"pulse",held,ultimate?f.frame/16.f:.26f+f.charge*.016f);
  } else if (!s.reduce_motion && age>=0 && age<f.move.active) {
    const float t=age/float(f.move.active);
    const float y=p.height*(f.variant==3?.28f:.54f);
    auto wake=glm::translate(at,{0,y,0});
    if (p.id=="f09" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f12" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f13e" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f17" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f19" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f21" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f24" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f25" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f26" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f28" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f28e" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f30" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f32" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f34" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f36" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f37" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f39" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f41" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f42" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f44" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f46" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f47" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (p.id=="f49" && f.variant==3) wake=glm::rotate(wake,age*.58f,{0,1,0});
    if (f.variant==2) wake=glm::rotate(wake,age*.31f,{0,1,0});
    if (f.variant==3 && p.suit==Profile::Suit::Eclipse) wake=glm::rotate(wake,glm::pi<float>(),{0,1,0});
    suit_effect(p,"wake",wake,(.56f+.44f*std::sin(t*glm::pi<float>()))*(f.variant==3?.77f:1.f));
  }
}
struct OrehagoraShade { int kind=0; float outline=0; };
OrehagoraShade orehagora_shade;
const Model* orehagora_tone(const Fighter& f,const Model* model);
const Model* feedback_flash(const State& s,const Fighter& f,const Model* model);
void orehagora_body(const State& s,const Fighter& f,const Model& model,std::map<int,glm::mat4>& local,bool winner);
std::string cth_dir(const Profile& p);
std::string cth_clip(const State& s,const Fighter& f,const std::string& name);
bool cth_time(const Fighter& f,const std::string& name,float& time);
void cth_body(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,std::map<int,glm::mat4>& local,bool winner);
void cth_draw(const State& s);
std::string lim_dir(const Profile& p);
std::string lim_clip(const State& s,const Fighter& f,const std::string& name);
bool lim_time(const Fighter& f,const std::string& name,float& time);
void lim_body(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,std::map<int,glm::mat4>& local,bool winner);
void lim_draw(const State& s);
std::string teq_clip(const State& s,const Fighter& f,const std::string& name);
bool teq_time(const Fighter& f,const std::string& name,float& time);
void teq_body(const State& s,const Fighter& f,const Model& model,const glm::mat4& transform,std::map<int,glm::mat4>& local,bool winner,const std::string& name);
void teq_draw(const State& s);
std::string boni_clip(const State& s,const Fighter& f,const std::string& name);
bool boni_time(const Fighter& f,const std::string& name,float& time);
void boni_draw(const State& s);
std::string pvs_clip(const State& s,const Fighter& f,const std::string& name);
bool pvs_time(const Fighter& f,const std::string& name,float& time);
void pvs_draw(const State& s);
std::string kei_clip(const State& s,const Fighter& f,const std::string& name);
bool kei_time(const Fighter& f,const std::string& name,float& time);
void kei_draw(const State& s);
bool contact_kit(const Profile& p){
  return p.tiger||p.bee||p.fortune||p.companion()||p.scarf_pin()||p.lean_window()||p.id=="c_ladylimee";
}
void fortune_hand(const State&,const Fighter&,const Model&,const glm::mat4&,const std::map<int,glm::mat4>&);
void draw_fighter_smear(const State&,const Fighter&,const Model&,const glm::mat4&,
                         const std::map<int,glm::mat4>&,bool);
void actor_draw(const State& s, const Fighter& f, bool winner,const std::string& pose_clip={},int pose_frame=-1,float winner_heading=-33.f) {
  const auto& base_profile=s.profiles[f.profile];
  Profile trainee;
  const bool vine=base_profile.id=="f34";
  bool team=base_profile.id=="f33" || base_profile.id=="f35" || vine;
  bool trio=team && (f.action==Action::Signature || pose_clip=="signature") && !(vine && pose_frame>=0);
  const int swap=vine?f.f34.partner:f.trainer;
  if(vine && !winner && pose_frame<0 && f.action==Action::Signature)
    for(int j:{1,2}){
      Fighter other=f;other.f34.partner=j;other.p.x+=(j==1?-1.39f:1.4f)*f.facing;other.p.y+=j==1?.21f:0;
      actor_draw(s,other,false,"signature",f.frame);
    }
  if(base_profile.id=="f30" && !winner && pose_frame<0 && f.action==Action::Signature && f.f30.lockMask && f.frame>=19 && f.frame<88)
    for(int j=0;j<2;j++){
      Fighter other=f;other.f30.lockMask=0;other.frame+=j?8:4;other.p.x+=f.facing*(j?1.91f:-.78f);
      other.p.y+=j?.46f:1.03f;other.facing=j?-f.facing:f.facing;actor_draw(s,other,false);
    }
  if(team && swap && !trio){
    trainee=base_profile;
    trainee.id=base_profile.id=="f35"?(swap==1?"f33":"f34"):base_profile.id=="f33"?(swap==1?"f34":"f35"):(swap==1?"f35":"f33");
    trainee.preview_dir.clear();
  }
  const auto& profile=team && swap && !trio?trainee:base_profile;
  const auto dir=profile.preview_dir.empty()?asset_root+"fighters/":profile.preview_dir;
  const auto file=profile.preview_dir.empty()?profile.id:"model";
  const Model* model=load_glb(dir+file+".glb",Json::object());
  if(profile.id=="f38" && (pose_clip=="signature" || f.action==Action::Signature) && (pose_frame<0?f.frame:pose_frame)>=20)
    model=load_glb(dir+"kit/f38_gold.glb",Json::object());
  if (!model || model->nodes.empty()) return;
  if(profile.id=="c_orehagora")model=orehagora_tone(f,model);
  model=feedback_flash(s,f,model);
  auto transform=glm::translate(glm::mat4(1),{f.p.x,f.p.y,0});
  if(profile.id=="f45" && f.action==Action::Special && f.variant==1 && f.option && f.frame>=10 && pose_frame<0)
    for(auto& o:s.objects)if(o.pressure==9 && o.mark && &s.fighters[o.owner]==&f)transform=glm::translate(transform,{0,.43f,0});
  if(f.hurt_pose==6 && f.stun>0 && f.attacker>=0){
    const auto& source=s.profiles[s.fighters[f.attacker].profile];
    if(source.id=="f15")suit_effect(source,"shell",glm::translate(transform,{0,.81f,.1f}),1.48f);
  }
  if(f.hurt_pose==5 && f.stun>0 && f.attacker>=0 && f.attacker<int(s.fighters.size())){
    auto& source=s.profiles[s.fighters[f.attacker].profile];
    if(source.flutter){
      auto at=glm::translate(transform,{0,.71f,.03f});
      if(f.stun>7){suit_effect(source,"egg",glm::rotate(at,.07f*std::sin(f.stun*.7f),{0,0,1}),1.15f);return;}
      suit_effect(source,"shards",at,1+(7-f.stun)*.13f);
    }
  }
  if(f.hurt_pose==4 && f.stun>0 && f.grounded)
    transform=glm::translate(transform,{0,-.39f*profile.height*std::min(1.f,f.stun/7.f),0});
  if(profile.id=="f12"&&!winner){
    int t=f.frame;
    if(f.action==Action::Signature)transform=glm::scale(transform,glm::vec3(1+10*std::clamp(std::min((t-9)/52.f,(88-t)/17.f),0.f,1.f)));
    if(f.action==Action::Taunt&&f.variant==2)transform=glm::scale(transform,glm::vec3(1,1-.61f*std::sin(t*.04363f),1));
    if(f.action==Action::Special&&f.variant==3&&t>4)transform=glm::scale(transform,glm::vec3(1.1f,.78f+.038f*std::cos(t*.19f),1));
  }
  if(f.f12.bloom||f.f12.nap)for(auto& kit:s.profiles)if(kit.id=="f12"){
    auto at=glm::translate(glm::mat4(1),{f.p.x,f.p.y+profile.height+.22f,.29f});
    if(f.f12.bloom)for(int j=0;j<6;j++)suit_effect(kit,"petal",glm::rotate(at,j*1.0472f+s.ticks*.04f,{0,0,1}),1.28f);
    if(f.f12.nap)suit_effect(kit,"wisp",at,1.12f);
    break;
  }
  if(f.f24.mindLock||f.f24.flashTime)for(auto& source:s.profiles)if(source.id=="f24"){
    for(int j:{-1,1})suit_effect(source,"arc",glm::translate(transform,glm::vec3(j*.69f,1.05f,.14f)),1.91f);
    if(f.f24.flashTime)suit_effect(source,"wave",glm::translate(transform,glm::vec3(0,1.56f,.1f)),1.53f);
    break;
  }
  if (winner) transform=glm::rotate(transform,glm::radians(winner_heading),{0,1,0});
  else if (f.facing<0) transform=glm::rotate(transform,glm::pi<float>(),{0,1,0});
  if(profile.id=="f10" && f.action==Action::Special && f.variant==2 && f.option==1 && pose_frame<0){
    transform=glm::translate(transform,{0,.65f,0});
    transform=glm::rotate(transform,std::atan2(f.v.y,std::abs(f.v.x)),{0,0,1});
    transform=glm::translate(transform,{0,-.65f,0});
  }
  if(!winner&&f.f36.slip>0){
    float frac=std::min(1.f,std::min(f.f36.slip/8.f,(33-f.f36.slip)/5.f));
    transform=glm::translate(transform,{.24f*frac,.21f*frac,0});
    transform=glm::rotate(transform,frac*1.38f,{0,0,1});
  }
  if(f.held_by>=0&&f.held_by<int(s.fighters.size())&&s.profiles[s.fighters[f.held_by].profile].id=="f39"&&s.fighters[f.held_by].action==Action::Special)return;
  if(f.f30.trip){transform=glm::translate(transform,glm::vec3(0,.32f,0));transform=glm::rotate(transform,1.25f,{0,0,1});}
  for(auto& kit:s.profiles){
    if(kit.id=="f37"&&f.f37.mirror<0)
      for(int j=-1;j<=1;j++)suit_effect(kit,"ice",glm::translate(transform,glm::vec3(.34f*j,.81f-.25f*std::abs(j),.38f)),j==0?2.57f:1.78f);
    if(kit.id=="f13e"&&profile.id!="f13e"&&f.f13e.root&&!winner)suit_effect(kit,"root",glm::translate(transform,{.54f,1.14f,.28f}),1.f);
    if(kit.id=="f82"&&f.f82.frozen)
      for(int j=-2;j<=2;j++){
        auto at=glm::translate(glm::mat4(1),glm::vec3(f.p.x+j*.21f,f.p.y+.44f+.12f*(2-std::abs(j)),.43f));
        suit_effect(kit,"ice",glm::rotate(at,1.57f-j*.21f,{0,0,1}),3.44f);
      }
  }
  if(!winner)for(const auto& a:s.fighters){
    const auto& p=s.profiles[a.profile];
    if(a.action!=Action::Throw||!contact_kit(p)||p.bee||p.fortune)continue;
    const int holder=int(&a-s.fighters.data());
    if(f.held_by!=holder&&!(f.attacker==holder&&f.stun&&a.frame>=a.move.start))continue;
    const bool press=a.variant==3,lift=a.variant==2&&(p.tiger||p.scarf_pin()),roll=!a.variant&&(p.lean_window()||p.companion());
    if(!press&&!lift&&!roll)continue;
    const float t=a.frame-float(a.move.start),u=glm::smoothstep(-11.f,-1.f,t)*(1-glm::smoothstep(p.companion()&&press?8.f:1.f,p.companion()&&press?14.f:7.f,t));
    const float arc=roll?std::sin(glm::pi<float>()*std::clamp((t+11)/15,0.f,1.f)):0.f;
    const float mid=profile.height*.48f;
    glm::vec2 goal=a.p+glm::vec2(a.facing*(press?.73f:lift?.23f:.89f-.68f*arc),press?.29f:lift?p.height+.12f:p.height*.68f+.54f*arc);
    const auto offset=(goal-f.p-glm::vec2(0,mid))*u;
    transform=glm::translate(transform,{offset.x*f.facing,mid+offset.y,-.14f*f.facing*u});
    transform=glm::rotate(transform,(roll?-2.17f:1.53f)*a.facing*f.facing*u,{0,0,1});
    transform=glm::translate(transform,{0,-mid,0});
  }
  std::map<int,glm::mat4> local;
  if(f.held_by>=0 && f.held_by<int(s.fighters.size())){
    const auto& holder=s.fighters[f.held_by];
    if(s.profiles[holder.profile].starfloat && holder.action==Action::Special && !holder.variant)return;
    if(s.profiles[holder.profile].kong && holder.option && (holder.action==Action::Grab || holder.action==Action::Throw)){
      float u=holder.action==Action::Grab?0.f:std::clamp(holder.frame/float(std::max(1,holder.move.start)),0.f,1.f);
      const float angle=-1.42f*(1.f-u)+(holder.variant==3?1.5f:0.f)*u;
      transform=glm::translate(transform,{0,.13f+.48f*u,.31f*f.facing*(1.f-u)});
      transform=glm::rotate(transform,angle*holder.facing*f.facing,{0,0,1});
      transform=glm::translate(transform,{0,-profile.height*.45f,0});
    }
    if((s.profiles[holder.profile].mario || s.profiles[holder.profile].id=="f78" || s.profiles[holder.profile].id=="f77" || s.profiles[holder.profile].id=="f76" || s.profiles[holder.profile].id=="f75" || s.profiles[holder.profile].id=="f73" || s.profiles[holder.profile].id=="f74") && holder.action==Action::Throw){
      float u=std::clamp(holder.frame/float(std::max(1,holder.move.start-1)),0.f,1.f);
      auto pivot=glm::vec3(0,profile.height*.48f,0);
      float angle=holder.variant==1?1.32f*std::min(1.f,3*u)*std::cos(9.425f*u):holder.variant==3?3.14f*u:holder.variant==2?1.42f*u:-.65f*u;
      transform=glm::translate(glm::rotate(glm::translate(transform,pivot),angle*holder.facing*f.facing,{0,0,1}),-pivot);
    }
    if(s.profiles[holder.profile].id=="f72" && holder.action==Action::Throw){
      float u=std::clamp(holder.frame/float(std::max(1,holder.move.start-1)),0.f,1.f);
      auto pivot=glm::vec3(0,profile.height*.48f,0);
      float angle=holder.variant==1?3.16f*u:holder.variant==3?-1.63f*u*u:holder.variant==2?1.42f*u:-.65f*u;
      transform=glm::translate(glm::rotate(glm::translate(transform,pivot),angle*holder.facing*f.facing,{0,0,1}),-pivot);
    }
    if(s.profiles[holder.profile].id=="f69" && holder.action==Action::Throw){
      float t=std::clamp(holder.frame/float(std::max(1,holder.move.start)),0.f,1.f);
      auto pivot=glm::vec3(0,profile.height*.48f,0);
      transform=glm::translate(glm::rotate(glm::translate(transform,pivot),t*(holder.variant==1?3.11f:1.51f)*holder.facing*f.facing,{0,0,1}),-pivot);
    }
    if((s.profiles[holder.profile].id=="f68" || s.profiles[holder.profile].id=="f67" || s.profiles[holder.profile].relic()) && holder.action==Action::Throw && holder.variant==2){
      auto pivot=glm::vec3(0,profile.height*.45f,0);
      float turn=std::clamp((holder.frame-4)*.12f,0.f,1.46f);
      transform=glm::translate(glm::rotate(glm::translate(transform,pivot),turn*holder.facing*f.facing,{0,0,1}),-pivot);
    }
    if(s.profiles[holder.profile].id=="f65" && holder.action==Action::Throw && holder.variant>=2){
      float u=std::clamp((holder.frame-3)/(holder.variant==2?11.f:17.f),0.f,1.f);
      glm::vec3 pivot(0,profile.height*.46f,0);
      transform=glm::translate(glm::rotate(glm::translate(transform,pivot),
        (holder.variant==2?1.54f:-1.85f)*u*holder.facing*f.facing,{0,0,1}),-pivot);
    }
    if((s.profiles[holder.profile].id=="f71" || s.profiles[holder.profile].id=="f70" || s.profiles[holder.profile].id=="f68" || s.profiles[holder.profile].id=="f67" || s.profiles[holder.profile].relic() || s.profiles[holder.profile].id=="f63" || s.profiles[holder.profile].id=="f64") && holder.action==Action::Throw && holder.variant==3){
      float u=std::clamp((holder.frame-3)/11.f,0.f,1.f);
      float hip=profile.height*.46f;
      transform=glm::translate(transform,{0,hip*(1-.58f*u),0});
      transform=glm::rotate(transform,u*glm::half_pi<float>()*holder.facing*f.facing,{0,0,1});
      transform=glm::translate(transform,{0,-hip,0});
    }
    if(s.profiles[holder.profile].id=="f60e" && holder.action==Action::Throw && holder.variant==1){
      const float angle=glm::radians(54.f*std::max(0,holder.frame-3)*holder.facing*f.facing);
      const glm::vec3 pivot(0,profile.height*.48f,0);
      transform=glm::translate(glm::rotate(glm::translate(transform,pivot),angle,{0,0,1}),-pivot);
    }
  }
  if(profile.id=="f17"&&!winner&&pose_frame<0&&f.action==Action::Special&&f.variant==2&&f.frame>=17&&f.frame<=33){
    for(int j=0;j<4;j++)suit_effect(profile,"arc",glm::rotate(glm::translate(glm::mat4(1),glm::vec3(f.p+glm::vec2(0,.92f),.21f)),j*1.571f+f.frame*.3f,{0,0,1}),.56f);
    return;
  }
  if(profile.id=="f24"&&pose_frame<0&&f.action==Action::Special&&f.variant==2&&f.frame>=9&&f.frame<16){
    suit_effect(profile,"ripple",glm::translate(transform,glm::vec3(.05f,.96f,.1f)),1.8f);return;
  }
  const auto& clips=motion(dir+profile.id+"_actions.json");
  auto name=pose_clip.empty()?clip_name(f,winner,profile):pose_clip;
  if(profile.id=="f23" && pose_clip.empty()){
    if(f.option==23 && f.landing)name="special_down_land";
    if(name=="special_down" && f.started_air)name="air_kick";
  }
  if(profile.id=="f25e" && pose_clip.empty() && f.action==Action::Special){
    if(f.variant==1 && f.option)name="dance_"+std::to_string(f.option+1)+(f.slope>0?"_up":f.slope<0?"_down":"_neutral");
    if(f.variant==3 && f.option)name="counter_hit";
  }
  if(profile.id=="f21e" && pose_clip.empty() && f.action==Action::Special){
    if(f.variant==1 && f.option)name="dance_"+std::to_string(f.option+1)+(f.slope>0?"_up":f.slope<0?"_down":"_neutral");
    if(f.variant==3 && f.option)name="counter_hit";
  }
  if(profile.id=="f20" && name=="land" && f.option==20)name="aerial_forward_land";
  if(profile.id=="f16" && name=="land" && f.option==16)name="aerial_down_land";
  if(profile.id=="f16" && pose_clip.empty() && f.action==Action::Special && !f.variant && f.slope && f.frame<5)name="windup";
  if(profile.id=="c_orehagora" && pose_clip.empty() && !winner){
    if(name=="special_neutral" && f.move.total==30)name="special_neutral_release";
    if(name=="special_down")name=f.ore.cast==4?"special_down_backstep":f.ore.arrive>0?"special_down_arrive":"special_down";
    if((name=="land" || name.rfind("hurt",0)==0) && f.action==Action::Neutral && f.grounded && f.variant==4 && f.move.total==44 && f.stun>0 && f.stun<=22 && glm::length(f.launch)<.1f)name="aerial_down_land";
  }
  if(profile.id=="c_ctho"){const auto chosen=cth_clip(s,f,name);if(clips.count(chosen))name=chosen;}
  if(profile.id=="c_ladylimee"){const auto chosen=lim_clip(s,f,name);if(clips.count(chosen))name=chosen;}
  if(profile.lean_window()){const auto chosen=teq_clip(s,f,name);if(clips.count(chosen))name=chosen;}
  if(profile.scarf_pin()){const auto chosen=boni_clip(s,f,name);if(clips.count(chosen))name=chosen;}
  if(profile.companion()){const auto chosen=pvs_clip(s,f,name);if(clips.count(chosen))name=chosen;}
  if(profile.tiger){
    if(f.action==Action::Special&&!f.variant&&f.frame==13&&f.tiger.hold)name="special_neutral_hold";
    else if(f.action==Action::Special&&f.variant==1&&f.pvs.air_used)name="special_side_air";
    else if(f.action!=Action::Signature&&f.action!=Action::Special)name=kei_clip(s,f,name);
  }
  if(profile.bee){
    if(f.action==Action::Special&&f.variant==3&&f.frame>=8)name="hover_hold";
    else if(f.action==Action::Special&&f.variant==0&&f.frame==11&&f.bee.aim)name="pin_aim";
    else if(f.action!=Action::Signature)name=kei_clip(s,f,name);
  }
  if(profile.fortune){const auto chosen=kei_clip(s,f,name);if(clips.count(chosen))name=chosen;}
  if(pose_clip.empty() && !winner){
    if(profile.id=="f19"&&f.action==Action::Special&&f.variant==1&&f.frame==12)name="pulse_hold";
    if(profile.id=="f24"&&f.action==Action::Special&&!f.variant&&f.f24.storing&&f.frame==12)name="pulse_hold";
    if(profile.id=="f21"&&f.action==Action::Special&&f.variant==3&&f.f21.counter)name="counter_hit";
    if(profile.id=="f21"&&f.action==Action::Special&&f.variant==1&&f.f21.chainStep>=2)name="dance"+std::to_string(f.f21.chainStep)+std::to_string(f.f21.branch);
    if(profile.id=="f25"&&f.action==Action::Special&&f.variant==3&&f.f25.counter)name="counter_hit";
    if(profile.id=="f25"&&f.action==Action::Special&&f.variant==1&&f.f25.chainStep>=2)name="dance"+std::to_string(f.f25.chainStep)+std::to_string(f.f25.branch);
    if(profile.id=="f32"&&f.action==Action::Special&&f.variant==3&&f.f32.counter)name="counter_hit";
    for(auto& bike:s.fighters)if(bike.f30.bikeLife&&bike.f30.carrier>=0&&bike.f30.carrier<int(s.fighters.size())&& &s.fighters[bike.f30.carrier]==&f)name="bike_carry";
    if(f.f30.throwing>0&&f.action==Action::Neutral)name="bike_throw";
    if(profile.id=="f30"&&f.action==Action::Special){
      if(!f.variant&&f.caught>=0)name="chew";
      if(f.variant==1&&f.f30.wheel)name="wheelie";
      if(f.variant==1&&f.f30.ride<0)name="taunt_down";
    }
  }
  if(profile.id=="f47" && f.motion_ticks<0){
    auto size=f.motion_ticks==-200?1.5f:.82f;
    transform=glm::translate(transform,glm::vec3(0,.86f*(1-size),0));
    transform=glm::scale(transform,glm::vec3(size,size,size*.25f));
  }
  if(profile.id=="f49" && f.action==Action::Signature && !winner){
    const float k=std::clamp(std::min(f.frame/10.f,(62-f.frame)/10.f),0.f,1.f);
    transform=glm::scale(transform,glm::vec3(1+.49f*k,1+.31f*k,1+.63f*k));
  }

  if (auto c=clips.find(name); c!=clips.end() && !c->second.keys.empty()) {
    const auto& clip=c->second;
    float time=s.ticks;
    if (pose_frame>=0) time=float(pose_frame);
    else if(profile.id=="f30" && name=="bike_throw")time=18-f.f30.throwing;
    else if(profile.id=="f30" && name=="chew")time=f.f30.bite;
    else if(profile.id=="f30" && name=="special_side")time=f.frame;
    else if(profile.id=="c_orehagora" && name=="special_side")time=f.ore.palm?21.f+float(f.frame-f.ore.palm):float(f.frame);
    else if(profile.id=="c_orehagora" && name=="special_down_arrive")time=14-f.ore.arrive;
    else if(profile.id=="c_orehagora" && name=="special_down")time=std::min(f.frame,clip.frames-1);
    else if(profile.id=="c_orehagora" && name=="aerial_down_land")time=22-f.stun;
    else if(profile.id=="c_orehagora" && name=="signature")time=f.frame;
    else if(profile.id=="c_ctho" && cth_time(f,name,time)){}
    else if(profile.id=="c_ladylimee" && lim_time(f,name,time)){}
    else if(profile.lean_window() && teq_time(f,name,time)){}
    else if(profile.scarf_pin() && boni_time(f,name,time)){}
    else if(profile.companion() && pvs_time(f,name,time)){}
    else if((profile.bee||profile.tiger||profile.fortune) && kei_time(f,name,time)){}
    else if(profile.id=="f30" && name=="wheelie")time=f.f30.wheel;
    else if (winner) time=s.reduce_motion?53:54-s.results;
    else if(profile.id=="f49" && f.action==Action::Special && name!="pulse_hold"){
      if(f.variant==0 && !f.f49.uppercut)time=f.frame<36?f.frame*12.f/35:13+(f.frame-36)*1.6f;
      else if(f.variant==1)time=f.frame<f.move.start?f.frame*10.f/f.move.start:11+.55f*(f.frame-f.move.start);
      else time=f.frame;
    }
    else if(profile.id=="f49" && (f.action==Action::Tilt || f.action==Action::Heavy || f.action==Action::Air || f.action==Action::Throw || f.action==Action::Jab) && name!="charge")time=f.frame;
    else if(profile.id=="f24" && name=="pulse_hold")time=f.f24.energy;
    else if((profile.id=="f79"||profile.id=="f80") && name=="catch")time=14-f.f79.returning;
    else if((profile.id=="f79"||profile.id=="f80") && name=="foresight")time=20-f.f79.flash;
    else if((profile.id=="f79"||profile.id=="f80"||profile.id=="f26"||profile.id=="f28"||profile.id=="f28e") && name=="rapid")time=f.frame;
    else if(profile.id=="f81" && name=="squat")time=7-f.f81.squat;
    else if(profile.id=="f81" && (name=="slam"||name=="tilt_up"||name=="tsunami"||name=="roundhouse"))time=std::min(f.frame,clip.frames-1);
    else if(profile.id=="f82" && name=="double_jump")time=f.jump_age;
    else if (name=="charge" || name=="pump_hold" || name=="punch_hold" || name=="pulse_hold" || name=="wind_hold" || name=="windup") time=f.charge;
    else if(profile.id=="f73" && name=="spring_hold")time=f.charge;
    else if(profile.id=="f75" && name=="focus")time=f.charge;
    else if(profile.id=="f78" && (name=="shadow" || name=="focus"))time=f.charge;
    else if(name=="hammer_hold")time=f.charge;
    else if(name=="thunder_launch")time=f.frame-17;
    else if(profile.id=="f16" && name=="windup")time=f.slope;
    else if(name=="cargo")time=f.frame;
    else if((profile.mario || profile.kong || profile.flutter || profile.starfloat || profile.id=="f48" || profile.id=="f45" || profile.id=="f43" || profile.id=="f40" || profile.id=="f38" || profile.id=="f35" || profile.id=="f33" || profile.id=="f31" || profile.id=="f29" || profile.id=="f27" || profile.id=="f25e" || profile.id=="f23" || profile.id=="f21e" || profile.id=="f20" || profile.id=="f18" || profile.id=="f16" || profile.id=="f15" || profile.id=="f14" || profile.id=="f13" || profile.id=="f11" || profile.id=="f10" || profile.id=="f08" || profile.id=="f07" || profile.id=="f04" || profile.id=="f78" || profile.id=="f77" || profile.id=="f76" || profile.id=="f75" || profile.id=="f74" || profile.id=="f73") && f.action!=Action::Neutral && f.action!=Action::Grab && f.action!=Action::Dodge && f.action!=Action::Climb)time=f.frame;
    else if(profile.id=="f72" && name=="channel")time=f.charge;
    else if(profile.id=="f72" && f.action!=Action::Neutral && f.action!=Action::Grab && f.action!=Action::Dodge && f.action!=Action::Climb)time=f.frame;
    else if(profile.id=="f71" && name=="summon")time=28-f.apparition;
    else if(profile.id=="f71" && f.action!=Action::Neutral && f.action!=Action::Grab && f.action!=Action::Dodge && f.action!=Action::Climb)time=f.frame;
    else if(profile.id=="f70" && (name=="flex" || name=="inhale"))time=f.charge;
    else if(profile.id=="f70" && name=="spit")time=f.frame-f.slope+10;
    else if(profile.id=="f70" && f.action!=Action::Neutral && f.action!=Action::Grab && f.action!=Action::Dodge && f.action!=Action::Climb)time=f.frame;
    else if(profile.id=="f62" && (name=="kick_front" || name=="kick_back" || name=="bite"))time=f.frame-f.slope;
    else if(profile.id=="f62" && name=="surge")time=f.frame-f.move.start-f.move.active;
    else if(profile.id=="f61" && name=="plunge")time=f.frame-f.slope;
    else if (profile.id=="f60e" && name=="distant"){
      const int end=51+3*f.stored_light;
      time=f.frame<=12?f.frame:f.frame<=end?12.f+39.f*(f.frame-12)/(end-12):51.f+33.f*(f.frame-end)/(84-end);
    }
    else if(name=="special_down_land" || name=="aerial_down_land" || name=="aerial_forward_land")time=8-f.landing;
    else if (name=="land") time=7-f.landing;
    else if (name=="pummel" && profile.id=="f49") time=(15-f.pummel)*.55f;
    else if (name=="pummel" && (profile.pulse || profile.rigged || profile.id=="f04e"))
      time=(profile.bee||profile.tiger||profile.fortune?14:profile.companion()?12:profile.scarf_pin()?12:profile.lean_window()?13:profile.id=="c_ladylimee"?14:profile.id=="c_ctho"?12:profile.id=="c_orehagora"?20:profile.id=="f81"?33:profile.id=="f30"||profile.id=="f39"?21:profile.id=="f32"||profile.id=="f41"?20:profile.id=="f42"?18:profile.id=="f36"?16:19)-f.pummel;
    else if (name=="pummel") time=8-f.pummel;
    else if(profile.id=="f46"&&(f.action==Action::Jab||((f.action==Action::Tilt||f.action==Action::Air)&&!f.variant)))time=f.frame-f.f46.shot*12;
    else if (name=="flutter") time=32-f.flutter_left;
    else if (name=="star_float") time=f.jump_age;
    else if (name=="parry") time=12-f.parry_pose;
    else if (name=="hold" || name=="held" || name=="tumble" || name=="ledge_hang") time=f.motion_ticks;
    else if(profile.id=="f36"&&f.action==Action::Special&&f.variant==1&&f.caught>=0)time=f.f36.branch?f.frame-f.f36.anchor:f.f36.holdTick;
    else if(profile.id=="f36"&&f.action==Action::Special&&f.variant==1&&f.f36.branch==1)time=f.frame-f.move.start+6;
    else if (f.action!=Action::Neutral) time=clip.loop?f.charge : float(f.frame)*clip.frames/std::max(1,f.move.total);
    else if (f.stand) time=300-f.stand;
    else if (f.stun) time=std::max(0,clip.frames-f.stun);
    else if (profile.articulated() && name=="shield") time=f.motion_ticks;
    else if (profile.articulated() && name=="jump") time=std::clamp(float(f.jump_age),0.f,26.f);
    else if (profile.articulated() && name=="apex") time=std::clamp((2.f-f.v.y)*3.f,0.f,12.f);
    else if (profile.articulated() && name=="fall") time=f.motion_ticks;
    else if (!f.grounded) time=std::max(0.f,clip.frames/2.f-std::abs(f.v.y));
    if (!winner && pose_frame<0 && !s.reduce_motion && f.stun && s.freeze>0 &&
        f.damage_at==s.ticks && !tournament_name(profile.id).empty())
      time=std::clamp(clip.frames*.22f,2.f,6.f);
    time=clip.loop?std::fmod(time,std::max(1,clip.frames)):std::min(time,float(clip.frames-1));
    auto next=std::upper_bound(clip.keys.begin(),clip.keys.end(),time,[](float t,const PoseKey& k){return t<k.frame;});
    auto first=next==clip.keys.begin()?next:std::prev(next);
    if (next==clip.keys.end()) next=first;
    const float t=next==first?0:std::clamp((time-first->frame)/float(next->frame-first->frame),0.f,1.f);
    for (int i=0;i<int(model->nodes.size());i++) {
      const auto& node=model->nodes[i];
      if (!first->nodes.contains(node.name) && !next->nodes.contains(node.name)) continue;
      const auto a=pose(*first,node.name), b=pose(*next,node.name);
      auto rotation=glm::slerp(a.r,b.r,t);
      if (profile.articulated() && f.facing<0 && (node.name=="chest" || node.name=="head"))
        rotation.y=-rotation.y, rotation.x=-rotation.x;
      local[i]=node_local(node)*glm::translate(glm::mat4(1),glm::mix(a.t,b.t,t))*glm::mat4_cast(rotation);
    }
  }
  if(profile.id=="f48"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float size){suit_effect(profile,k,glm::translate(transform,{x,y,z}),size);};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      auto parent=node.parent<0?transform:chain[node.parent];
      if(node.name=="luma"){
        if(f.star_wait)m=glm::scale(m,glm::vec3(.0001f));
        else if(f.star_mode){
          auto delta=f.star_pos-f.p-glm::vec2(.42f*f.facing,1.19f);
          m=glm::inverse(parent)*glm::translate(glm::mat4(1),{delta.x,delta.y,.13f})*parent*m;
        }
        local[j]=m;
      }
      chain[j]=parent*m;
      if(node.name=="near_hand")suit_effect(profile,"wand",glm::translate(chain[j],{0,-.045f,.025f}),1);
    }
    if(name=="tilt_up" || name=="aerial_up" || name=="aerial_down")fx("orbit",.1f,name=="aerial_down"?-.07f:1.91f,.08f,1.22f);
    if(name=="special_side" && pose_frame>=0)for(int j=0;j<3;++j)fx("bit",.94f+j*.4f,1.25f-j*.21f,.13f,1);
    if(name=="special_up")fx("launch",0,.27f,-.07f,1.32f);
    if(name=="special_down")suit_effect(profile,"vortex",glm::rotate(glm::translate(transform,{0,.68f,.03f}),t*.29f,{0,1,0}),1.36f);
    if(name=="signature" && t>=15 && t<=84){
      float x=pose_frame>=0?1.22f:(f.halo_target.x-f.p.x)*f.facing;
      fx(t>=75?"burst":"star",x,1.39f,-.21f,t>=75?1.62f:.52f+(t-15)*.029f);
    }
  }
  if(profile.id=="f60e"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* tag,float x,float y,float angle,float size){
      suit_effect(profile,tag,glm::rotate(glm::translate(transform,{x,y,.26f}),angle,glm::vec3(0,0,1)),size);
    };
    if(name=="special_neutral" && t<13)fx("chi",.17f,1.14f,t*.41f,.24f+.036f*t);
    if(name=="special_side" && t>=8 && t<35)fx("stream",0,1,.14f*std::cos(t*.52f),1);
    if(name=="special_down" && t<25)fx("ring",t<13?0:.52f,1.08f,t*.29f,.71f+.15f*f.power);
    if((name=="special_up" || name=="distant") && t>=8 && t<(name=="distant"?52+3*f.stored_light:31)){
      fx("blaze",.28f,1.02f,0,name=="distant"?1.8f:1);
      if(name=="distant")fx("blaze",.15f,1.96f,.27f*std::sin(t*.21f),1.11f);
    }
    if(name=="signature" && t>=11 && t<61){
      fx("stream",.36f,.89f,std::sin(.4f*t),1.05f);
      fx("burst",.91f,1+.49f*std::sin(.4f*t),.62f*t,.6f+.23f*std::cos(.69f*t));
    }
    if((name.find("nata")==0 || name.find("oosoto")==0 || name=="jab_far") && t>=9 && t<23)
      fx("burst",.93f,1.12f,t*.31f,.54f);
    return;
  }
  if(profile.id=="f60"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* key,float x,float y,float a,float scale){
      suit_effect(profile,key,glm::rotate(glm::translate(transform,{x,y,.25f}),a,glm::vec3(0,0,1)),scale);
    };
    if((name=="special_neutral" || name=="distant") && t<13)
      fx(f.command==4?"flame":"chi",.19f,.98f,t*.31f,.3f+.04f*t);
    if(name=="special_side" && t>7 && t<37)fx("stream",0,.89f,.11f*std::sin(.39f*t),1);
    if((name=="special_up" || name=="signature" || name=="fallback") && t>=7 && t<38)
      fx(name=="special_up"?"stream":"ink",.29f,1.12f,1.3f,name=="special_up"?.86f:1.2f);
    if(name=="special_down" && t<25)fx("ink",t<13?-.17f:.51f,1.07f,t<13?1.41f:.36f,.6f+.18f*f.power);
    return;
  }
  if(profile.id=="f59"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    auto prop=[&](const char* key,float x,float y,float z,float scale=1.f,float roll=0.f){
      suit_effect(profile,key,glm::rotate(glm::translate(transform,{x,y,z}),roll,glm::vec3(0,0,1)),scale);
    };
    if(name.find("heavy_")==0 && t>=12 && t<35){
      int stage=std::clamp((t-17)/6,0,2);
      float x=name=="heavy_up"?.15f:name=="heavy_down" && stage==1?-.95f:.81f+.22f*stage;
      float y=name=="heavy_up"?1.38f+.23f*stage:name=="heavy_down"?.28f:.83f;
      prop("flash",x,y,.39f,.67f+.21f*stage,t*.23f);
      if(name=="heavy_down")prop("flash",-x,y,.39f,.67f+.21f*stage,-t*.23f);
    }
    if(name=="signature" && t>=9 && t<74){
      if(t<35)for(int j=0;j<5;++j)prop("guestduck",(t-12)*.17f-j*.53f,1.02f+.34f*(j%3)+.18f*std::sin(.4f*t+j),.28f,.89f,.15f*std::sin(t*.54f+j));
      if(t>=24)for(int j=0;j<5;++j){
        float x=j<2?-.72f-j*.51f:2.03f+(j-2)*.56f;
        prop(("guest"+std::to_string(j)).c_str(),x,.56f+std::min(0.f,(t-30)*.1f),-.38f,.96f);
        if(t>=30 && t<60 && (t-30)%16<8)prop("spark",x+(j<2?.45f:-.45f),.86f,.28f,.68f,t*.22f);
      }
      if(t>=30)prop(t>=62?"spark":"flash",1.32f,.91f,.42f,t>=62?1.56f:1,t*.22f);
    }
    return;
  }
  if(profile.id=="f58") {
    int t=pose_frame>=0?pose_frame:f.frame;
    bool out=f.ejected || (pose_frame>=0 && name=="special_up" && t>=8);
    auto base=transform;
    if(f.skid && name=="special_side")base=glm::rotate(base,(t-f.skid)*.73f,glm::vec3(0,1,0));
    if(name=="signature" && t>=8 && t<58){
      const auto dir=profile.preview_dir.empty()?asset_root+"props/":profile.preview_dir+"kit/";
      auto shadow=load_glb(dir+"f58_shadow.glb",Json::object());
      if(shadow){
        std::map<int,glm::mat4> loc;
        std::vector<glm::mat4> joint(shadow->nodes.size());
        float wave=std::sin((t-12)*.21f);
        for(int k=0;k<int(shadow->nodes.size());++k){
          const auto& node=shadow->nodes[k];
          float angle=node.name=="near_arm"?1.57f+.77f*wave:node.name=="far_arm"?.51f-.54f*wave:node.name=="chest"?-.14f*wave:0;
          loc[k]=glm::rotate(node_local(node),angle,glm::vec3(0,0,1));
          joint[k]=(node.parent<0?base:joint[node.parent])*loc[k];
          if(node.name=="near_hand")suit_effect(profile,"brush",glm::rotate(joint[k],-1.3f,glm::vec3(0,0,1)),1);
        }
        model_draw(*shadow,base,&loc);
        suit_effect(profile,t<48?"paint":"burst",glm::translate(base,{1.4f,.99f,.6f}),t<48?std::min(1.f,t*.059f):1.4f);
        return;
      }
    }
    model_draw(*model,glm::translate(base,{0,out?0.f:.23f,0}),&local);
    auto part=[&](const char* tag,float x,float y,float z,float a=0,float scale=1){
      suit_effect(profile,tag,glm::rotate(glm::translate(base,{x,y,z}),a,glm::vec3(0,0,1)),scale);
    };
    if(out){
      if(f.mallet && t<f.mallet+14)part("mallet",.21f,.55f,.29f,1.5f-.19f*(t-f.mallet));
      return;
    }
    part("buggy",0,0,0);
    for(int k:{-1,1}){
      if(name=="special_side")for(int j:{-1,1})part("wheel",k*.37f,.2f,.39f*j,-t*.52f);
      if(name=="heavy_down")part("iron",k*.32f,.45f,.21f,k<0?3.14f:0);
      if(name=="aerial_neutral")part("glove",0,.55f,.38f,t*.38f+k*1.57f);
    }
    part("fan",0,.09f,0,0,.82f+.14f*std::sin(t*.8f));
    float u=std::sin(std::min(3.14f,t*.105f));
    if(name.find("jab_")==0 || name=="throw_forward" || name=="grab" || name=="throw_back")
      part("glove",.27f,.55f,.31f,name=="jab_2"?.34f:0,name=="jab_4"?.87f+.26f*std::sin(t*1.8f):.6f+.53f*u);
    if(name=="tilt_forward" || name=="tilt_up" || name=="taunt_forward")
      part("fork",.3f,.57f,.35f,name=="tilt_up"?1.57f:name=="taunt_forward"?t*.37f:.1f);
    if(name=="tilt_down")part("tongue",.43f,.38f,.26f,-.2f,.86f+.21f*std::sin(t*1.5f));
    if(name=="dash_attack")part("saw",.73f,.49f,.29f,-t*.57f);
    if(name=="aerial_forward" || name=="aerial_back")part("iron",0,.51f,.34f,name=="aerial_back"?3.1f:1.2f-.12f*t);
    if(name=="pummel" || name=="aerial_up" || name=="throw_up")part("mallet",.21f,.71f,.38f,name=="pummel"?.21f:2.65f-.1f*t);
    if(name=="heavy_forward")for(int k:{-1,1})part("drill",.44f,.53f+k*.15f,.32f,.04f*std::sin(t*k));
    if(name=="heavy_up")part("mixer",0,1.51f,.31f,t*.63f);
    if(name=="aerial_down" || name=="throw_down")part("drill",name=="throw_down"?.68f:0,name=="throw_down"?.86f:.28f,.19f,-1.57f,1+.1f*std::sin(t));
    if(name=="special_neutral")part("nozzle",.44f,.51f,.17f,0,.86f+.25f*f.charge/48.f);
    if(name=="signature" && t>=8 && t<58)part(t<48?"paint":"burst",1.4f,.99f,.6f,0,t<48?std::min(1.f,t*.059f):1.4f);
    if(name=="taunt_up")part("flame",.51f,1.31f,.18f,0,1+.15f*std::sin(t));
    if(name=="taunt_down")part("donut",.48f,1.01f,.39f,t*.1f);
    return;
  }
  if(f.hex_source>=0 && f.hex_source<int(s.fighters.size())){
    const auto& caster=s.profiles[s.fighters[f.hex_source].profile];
    suit_effect(caster,"curse",glm::translate(transform,{0,.06f,.21f}),f.hex_age<16?1.11f:.46f+.12f*std::cos(.17f*f.hex_age));
  }
  if(f.ink_coat){
    for(const auto& source:s.profiles)if(source.id=="f64"){
      if(f.stun>12 && f.grounded && !f.launch.x && !f.launch.y){
        transform=glm::translate(transform,{0,-profile.height*.34f,0});
        suit_effect(source,"pool",glm::translate(transform,{0,profile.height*.34f,.2f}),.92f);
      }
      auto splash=glm::translate(transform,{0,profile.height*.57f,.49f});
      suit_effect(source,"mark",splash,.39f+.007f*f.ink_coat);
      break;
    }
  }
  if(profile.id=="f23"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name=="signature" && t>=18 && t<=72){
      auto path=profile.preview_dir.empty()?asset_root+"props/":profile.preview_dir+"kit/";
      if(auto beast=load_glb(path+"f23_beast.glb",Json::object())){
        float wave=std::sin((t-45)*.57f),lift=std::abs(wave)*(t>=43?.15f:.035f);
        auto base=glm::translate(transform,{0,lift,0});
        std::map<int,glm::mat4> loc;
        for(int j=0;j<int(beast->nodes.size());++j){
          auto& n=beast->nodes[j];
          int side=n.name=="near_front" || n.name=="far_rear"?1:n.name=="far_front" || n.name=="near_rear"?-1:0;
          if(side)loc[j]=glm::rotate(node_local(n),side*wave*(t>=43?.69f:.17f),glm::vec3(0,0,1));
        }
        model_draw(*beast,base,&loc);
        if(t>=43)fx("trail",-1.1f,1.21f,-.11f,1.36f);
        return;
      }
    }
    if(name.find("heavy_")==0 || name=="taunt_down"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
        chain[j]=(node.parent<0?transform:chain[node.parent])*m;
        if(node.name=="near_hand")suit_effect(profile,"blade",glm::translate(chain[j],{.045f,-.12f,0}),1);
      }
    }
    if(name=="tilt_up" && t>=45 && t<=58)fx("volcano",1.13f,0,.05f,1);
    if(name=="special_neutral" && t<78)fx("aura",t<66?-.26f:1.11f,1.18f,.16f,.48f+std::min(t,70)*.01f);
    if(name=="special_side" && t>=9 && t<=32 || name=="special_up" && t>=10 && t<=34)fx("aura",.77f,1.17f,.17f,.74f);
    if(name=="air_kick" || name=="special_down" || name=="special_down_land"){
      fx("aura",.94f,.41f,.06f,.76f);
      if(t>=10 && t<=29)fx("trail",.67f,.39f,.08f,1);
    }
  }
  if(profile.id=="f29"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      chain[j]=(node.parent<0?transform:chain[node.parent])*m;
      if(node.name=="near_hand"){
        auto hand=glm::translate(chain[j],{.02f,-.083f,0});
        if(name=="taunt_up" && t>=12 && t<=42){
          float u=(t-12)/30.f;
          hand=glm::rotate(glm::translate(transform,{.41f,1.41f+4.21f*u*(1-u),.21f}),6.283f*u,{0,0,1});
        }
        suit_effect(profile,"light",hand,1);
        bool side=name=="special_side" && t>=6 && t<=22;
        bool grab=(name=="grab" || name=="grab_air") && t>=5 && t<=17;
        bool up=name=="heavy_up" && t>=13 && t<38;
        if(side || grab || up){
          auto at=glm::translate(transform,glm::vec3(glm::inverse(transform)*hand[3]));
          if(up)at=glm::rotate(at,1.57f,{0,0,1});
          suit_effect(profile,"ribbon",glm::scale(at,glm::vec3(up?1.35f:side?2.26f:1.87f,1,1)),1);
        }
        if(name=="windup")suit_effect(profile,"pulse",glm::translate(hand,{.36f,0,0}),1.28f);
      }
      if((node.name=="near_foot" || node.name=="far_foot") && (name=="special_up" || name=="heavy_forward" || name=="flip_kick" || name=="aerial_down") && t>=6 && t<=29)
        suit_effect(profile,"jet",glm::translate(chain[j],{.09f,-.14f,0}),.98f);
    }
    if(name=="special_neutral" && pose_frame>=0)fx("pulse",1.44f,1.14f,0,1.14f);
    if(name=="taunt_forward" || name=="aerial_neutral")suit_effect(profile,"arc",glm::rotate(glm::translate(transform,{0,.93f,.15f}),.23f*t,{0,0,1}),1.35f);
    if(name=="heavy_down" && t>=15 && t<24)fx("pulse",1.24f,.19f,.09f,1.65f);
    if(name=="signature"){
      float x=pose_frame>=0?1.3f:(f.halo_target.x-f.p.x)*f.facing;
      fx("ship",x,3.41f,-.51f,1.23f);
      if(t>=16 && t<=65)suit_effect(profile,"beam",glm::scale(glm::translate(transform,{x,0,-.12f}),glm::vec3(1,3.36f,1)),1);
      if(t>=58 && t<=71)fx("burst",x,.74f,-.12f,1.32f);
    }
  }
  if(team){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(base_profile,k,glm::translate(transform,{x,y,z}),scale);};
    auto beam=[&](const char* k,float x,float y,float width){
      suit_effect(base_profile,k,glm::scale(glm::translate(transform,{x,y,.07f}),{width,1.f,1.f}),1.f);
    };
    if(name=="special_down" && t<=24)fx("ball",.52f,.85f+.52f*std::sin(t*.13f),.44f,1.25f);
    if(profile.id=="f35"){
      if((name=="special_neutral" && t>=10 && t<=64 && (!f.option || t<=f.option+3)) || name=="throw_down" && t>=8 && t<=29){
        std::vector<glm::mat4> chain(model->nodes.size());
        for(int j=0;j<int(chain.size());++j){
          auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
          chain[j]=(node.parent<0?transform:chain[node.parent])*m;
          if(node.name!="head")continue;
          auto mouth=glm::translate(chain[j],{.33f,-.025f,0});
          suit_effect(profile,"stream",glm::scale(mouth,{name=="throw_down"?.59f:1.46f-.006f*t,1.f,1.f}),1+.08f*std::sin(t));
        }
      }
      if(name=="special_side" && t>=11 && t<=36){
        fx("side",-.1f,.9f,0,1.3f);
        fx("smoke",-1.14f,.45f,-.1f,.75f);
        if((pose_frame>=0 && t==17) || (f.option && t>=f.option+4 && t<=f.option+9))fx("burst",1.06f,.9f,.17f,1.17f);
      }
      if(name=="special_up" && t>=7 && t<=32)fx("up",0,.7f,0,1.22f);
      if(trio){
        for(int k=1;k<=2;k++){
          Fighter ally=f;ally.trainer=k;ally.action=Action::Special;ally.variant=0;ally.p.x+=(3-k)*1.45f*f.facing;ally.p.y+=(k-1)*.62f;
          actor_draw(s,ally,false,"special_neutral",12+t%10);
        }
        if(t>=21 && t<=81){
          beam("water",2.55f,.55f,2.95f);
          beam("solar",1.9f,1.44f,6.5f);
          for(int k=0;k<5;k++)fx("flame",.81f+1.6f*k+t%8*.19f,2.18f,-.02f,1.68f);
        }
      }
    }
    if(profile.id=="f33"){
      if(name=="special_neutral"){
        if(t<10)fx("charge",.19f,.54f,0,1.f+f.charge*.009f);
        else if(t<=23)beam("neutral",.4f-.36f*(1.9f+f.charge*.043f),.6f,1.9f+f.charge*.043f);
      }
      if(name=="special_side" && t>=10 && t<=31)fx("side",-.1f,.62f,0,1);
      if(name=="special_up" && t>=7 && t<=33)fx("up",0,-.03f,0,1.42f);
      if(name=="heavy_up" && t>=15 && t<=31){
        for(float x:{-.72f,.72f})fx("pillar",x,0,0,1.1f);
      }
      if(name=="heavy_down" && t>=15 && t<=25)for(float x:{-.91f,.91f})fx("splash",x,0,0,1.22f);
      if((name=="heavy_forward" || name=="tilt_down" || name=="dash_attack") && t>=7 && t<=23)fx("splash",.83f,.05f,.1f,name=="heavy_forward"?1.48f:1);
      if(trio){
        for(int k=1;k<=2;k++){
          Fighter ally=f;ally.trainer=k;ally.action=Action::Special;ally.variant=0;ally.p.x-=1.42f*k*f.facing;ally.p.y+=k*.75f;
          actor_draw(s,ally,false,"special_neutral",12+t%10);
        }
        if(t>=21 && t<=81){
          beam("finish",-.55f,.54f,4.3f);
          beam("solar",-1.f,1.51f,9.4f);
          for(int k=0;k<5;k++)fx("flame",-2.1f+2.17f*k+t%8*.25f,2.3f,-.02f,1.55f);
        }
      }
    }
  }
  if(profile.id=="f43"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    bool bow=name=="special_neutral" || name=="windup" && (!f.variant || pose_frame>=0);
    bool hook=name=="grab" || name=="aerial_grab";
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      chain[j]=(node.parent<0?transform:chain[node.parent])*m;
      bool near_hand=node.name=="near_hand";
      if(!near_hand && node.name!="far_hand")continue;
      auto hand=glm::translate(chain[j],{.025f,-.14f,near_hand?.025f:-.025f});
      auto at=glm::translate(transform,glm::vec3(glm::inverse(transform)*hand[3]));
      if(!near_hand){
        if(name=="special_side" || name=="special_down" || hook)fx("shield",-.34f,.82f,-.27f,.88f);
        else suit_effect(profile,bow?"bow":"shield",at,1);
        if(bow && (t<12 || pose_frame>=0 || name=="windup"))suit_effect(profile,"bolt",at,1);
      }else if(hook){
        float length=std::clamp(2.4f-.23f*std::abs(t-9),.24f,2.4f);
        suit_effect(profile,"line",glm::scale(at,{length,1.f,1.f}),1);
        suit_effect(profile,"tip",glm::translate(at,{length,0,0}),1);
      }else if(name=="special_side" || name=="special_down"){
        if(t<(name=="special_side"?10:12) || pose_frame>=0)suit_effect(profile,name=="special_side"?"arc":"orb",glm::translate(at,{.13f,.04f,.15f}),1.15f);
      }else if(!bow)suit_effect(profile,name=="taunt_up"?"baton":"blade",hand,1.f);
    }
    if(name=="taunt_forward")fx("fairy",.81f,1.38f+.14f*std::sin(t*.27f),.19f,1);
    if(name=="signature" && t>=20 && t<=81)fx("cage",.96f,.85f,.08f,1.2f);
    if((name=="special_up" || name=="air_spin") && t>=8 && t<=38)fx("up",0,.67f,0,.92f);
  }
  if(profile.id=="f45"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    glm::vec3 palm{},other{};
    std::vector<glm::mat4> world(model->nodes.size());
    for(int i=0;i<int(world.size());++i){
      const auto& n=model->nodes[i];auto found=local.find(i);
      world[i]=(n.parent<0?transform:world[n.parent])*(found==local.end()?node_local(n):found->second);
      if(n.name=="near_hand" || n.name=="far_hand"){
        auto pt=glm::vec3(glm::inverse(transform)*world[i]*glm::vec4(.015f,-.036f,0,1));
        if(n.name=="near_hand")palm=pt;else other=pt;
      }
    }
    auto fx=[&](const char* part,glm::vec3 pos,float a=0,float scale=1){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),a,{0,0,1}),scale);
    };
    if(name=="dash_attack" && (pose_frame>=0 || t<8))fx("pot",palm);
    if(name=="tilt_forward")fx("parasol",palm,-1.39f);
    if(name=="tilt_up")fx("stick",palm,1.29f);
    if(name=="tilt_down")fx("weed",{.8f,t<8?.01f:.04f*(t-8),.21f},t<8?0:.17f*t);
    if(name=="aerial_forward" || name=="aerial_back")fx("sling",palm,name=="aerial_back"?.5f:-.5f);
    if(name=="aerial_up" || name=="aerial_down"){
      int count=std::clamp(pose_frame>=0?f.charge:f.option,1,3);
      for(int j=0;j<count;j++)fx("turnip",palm+glm::vec3((j-(count-1)*.5f)*.29f,0,0),name=="aerial_up"?0:3.14f);
    }
    if(name=="heavy_forward")fx("ball",t<17?palm:glm::vec3(.94f,std::max(.24f,.85f-.068f*(t-17)),.19f));
    if(name=="heavy_up" && t>=9 && t<=36)fx("fireworks",{.57f,1.32f,.2f},.15f*t);
    if(name=="heavy_down" || name=="taunt_down")fx("shovel",palm,-.76f);
    if(name=="grab" || name=="hold" || name=="pummel" || name.find("throw_")==0){
      glm::vec3 point(.79f,.88f,.36f);
      if(f.caught>=0){auto delta=s.fighters[f.caught].p-f.p;point={delta.x*f.facing,delta.y+.81f,.34f};}
      else if(name=="throw_back")point={-.77f,.81f,.34f};
      else if(name=="throw_up")point={.55f,2.1f,.34f};
      else if(name=="throw_down")point={.8f,.57f,.34f};
      auto offset=point-palm;
      float turn=std::atan2(offset.y,offset.x)-.345f;
      float stretch=std::clamp(glm::length(glm::vec2(offset))/.83f,.62f,2.2f);
      auto basis=glm::rotate(glm::translate(transform,point),turn,{0,0,1});
      suit_effect(profile,"net",basis,name=="pummel"?.83f:1);
      suit_effect(profile,"netshaft",glm::scale(basis,{stretch,stretch,1}),1);
    }
    if(name=="special_neutral" || name=="release" || f.stored_light)fx("pocket",{.32f,.61f,.31f},t*.16f,.7f);
    if(name=="special_up" && t<89 && (pose_frame>=0 || f.power)){
      fx("seat",{0,-.04f,0});
      if(pose_frame>=0 || !(f.option&1))fx("red",{-.42f,1.9f,.08f},.07f*std::sin(.17f*t));
      if(pose_frame>=0 || !(f.option&2))fx("blue",{.42f,1.99f,-.06f},-.08f*std::sin(.17f*t));
    }
    if(name=="special_side" && pose_frame>=0)fx("helper",{0,-.19f,0});
    if(name=="special_down" && (pose_frame>=0 || t<12))fx("sapling",palm);
    if(name=="water"){fx("can",palm,-.35f);fx("water",{.92f,.21f,.12f});}
    if(name=="chop")fx("axe",palm,t<11?1.18f:-.42f);
    if(pose_frame>=0 && (name=="water" || name=="chop"))fx(name=="water"?"sapling":"tree",{1.12f,0,0});
    if(name=="signature" && t>=20 && t<=84){
      fx("house",{1.28f,0,-.17f},0,std::min(1.f,.29f+.015f*(t-20)));
      if(t>=73)fx("burst",{1.28f,1,.28f});
    }
    return;
  }
  if(profile.id=="f40"){
    int t=pose_frame<0?f.frame:pose_frame;
    const char* colors[]={"red","yellow","blue","white","purple"};
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name=="signature" && t>=16 && t<=86){
      float y=std::clamp(std::min(t-20,70-t)*.19f,0.f,2.68f);
      fx("ship",0,y,.1f,1.07f);
      if(t>=30 && t<=68)for(float x:{-1.f,1.f})fx("chomp",x*(1.13f+.34f*std::sin(t*.35f)),.19f*std::abs(std::sin(t*.43f)),.2f,1);
      if(t>=76)fx("burst",0,.8f,.1f,1.23f);
      if(t<78)return;
    }
    if(name=="special_up")for(float x:{-1.f,1.f})fx("wing",x*.39f,1.04f+.076f*std::sin(t*.84f),.11f,1.12f);
    int count=pose_frame>=0?3:f.sprouts;
    for(int j=0;j<count;j++){
      float x=-.54f-j*.49f,y=.034f*std::abs(std::sin((s.ticks+j*4)*.46f));
      if(name=="special_neutral" && j==count-1)x=.63f,y=std::clamp((t-7)*.064f,0.f,.4f);
      if(name=="special_down")x+=.32f*std::sin(.24f*t),y+=.34f*std::abs(std::sin(t*.19f));
      if(!j){
        if(name=="special_side" && (t<10 || pose_frame>=0))x=.43f+std::max(0,t-9)*.145f,y=.74f;
        if(name=="heavy_forward")x=.5f+std::clamp((t-12)*.155f,0.f,1.41f),y=.43f;
        if(name=="heavy_up" || name=="aerial_up")x=.21f,y=1.26f+.2f*std::sin(t*.51f);
        if(name=="aerial_back")x=-1.11f,y=.69f;
        if(name=="aerial_forward")x=.98f,y=.73f;
        if(name=="aerial_down")x=.25f,y=-.45f;
      }
      if(j<2 && name=="heavy_down")x=(j?-1:1)*1.22f,y=.15f;
      if(name=="grab" || name=="pummel" || name.find("throw_")==0)x=.43f+.32f*j,y=.43f;
      fx(colors[pose_frame>=0 && f.charge>=1 && f.charge<=5 && !j?f.charge-1:f.buds[j]],x,y,.18f,1);
    }
  }
  if(profile.id=="f38"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name=="special_up" && pose_frame>=0)fx("spring",0,-.39f,0,1);
    if(name=="special_neutral" && (pose_frame>=0 || f.slope && !f.option))fx("mark",pose_frame>=0?1.65f:(f.halo_target.x-f.p.x)*f.facing,pose_frame>=0?.77f:f.halo_target.y-f.p.y+.74f,.23f,1);
    if((name=="special_neutral" || name=="special_side" || name=="special_down" || name=="aerial_neutral" || name=="heavy_up") && t>4 && t<34){
      suit_effect(profile,"spin",glm::rotate(glm::translate(transform,{0,.61f,.03f}),t*.55f,{0,0,1}),1.14f);
    }
    if(name=="signature"){
      if(t<=27)fx("gems",0,.7f,.2f,1.42f);
      if(t>=20 && t<=82){
        auto m=glm::translate(transform,{0,.72f,-.05f});
        if(((t-13)/14)%2)m=glm::rotate(m,glm::pi<float>(),{0,1,0});
        suit_effect(profile,"trail",m,1.32f);
      }
    }
  }
  if(profile.id=="f31"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name.find("taunt_")==0 && t>=10 && t<=41){
      float u=std::max(0,t-27)*.077f;
      fx("box",u,.6f*std::sin(u*2.9f),.08f,1.08f);
      if(t<=27)return;
    }
    if(name=="special_up" || name=="heavy_up" || name=="heavy_forward" || name=="special_neutral"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
        chain[j]=(node.parent<0?transform:chain[node.parent])*m;
        if(node.name!="near_hand")continue;
        auto hand=glm::translate(chain[j],{.01f,-.1f,0});
        auto at=glm::translate(transform,glm::vec3(glm::inverse(transform)*hand[3]));
        if(name=="special_up" && t>=6 && t<=39)suit_effect(profile,"drone",at,1);
        if(name=="special_neutral" && t<13)suit_effect(profile,"orb",at,1);
        if(name=="heavy_up" || name=="heavy_forward")suit_effect(profile,"light",hand,1);
      }
    }
    if(name=="heavy_forward" && t>=17 && t<=26)fx("burst",1.14f,.46f,0,1);
    if(name=="heavy_up" && t>=17 && t<=46){
      float u=std::clamp((t-17)/24.f,0.f,1.f);
      fx(t>=41?"burst":"orb",.79f,.85f+2.4f*std::sin(3.14159f*u),0,1);
    }
    if(name=="special_neutral" && pose_frame>=0 && t>=13)fx("orb",1.12f,.91f,.11f,1);
    if(name=="special_side" && pose_frame>=0)fx("comet",1.75f,.92f,.11f,1);
    if(name=="special_down" && pose_frame>=0)fx("tile",.68f,0,.14f,1);
    if(name=="trigger" && pose_frame>=0)fx("burst",.72f,.48f,.06f,1);
    if(name=="signature"){
      float x=pose_frame>=0?1.45f:(f.halo_target.x-f.p.x)*f.facing;
      fx("target",x,.87f,.27f,1.12f);
      if(t>=11 && t<=87){
        int beat=(t-11)%14;
        if(t>=25 && beat<5)fx("burst",x,.65f,.11f,1.21f);
        if(t<81)suit_effect(profile,"trail",glm::rotate(glm::translate(transform,{x,.8f+(14-beat)*.19f,.1f}),-1.57f,{0,0,1}),1.5f);
      }
    }
  }
  if(profile.id=="f27"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name=="special_down" && t>=5 && t<=20){
      fx("cape",0,.5f,.06f,1);
      if(t>=8 && t<18)return;
    }
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      chain[j]=(node.parent<0?transform:chain[node.parent])*m;
      if(node.name=="near_hand"){
        if(name!="special_down" || pose_frame>=0 || f.option || t<6)suit_effect(profile,"blade",chain[j],1);
      }
    }
    if(name=="special_neutral" && t>=7 && t<=32)
      suit_effect(profile,"vortex",glm::rotate(glm::translate(transform,{0,.55f,0}),.54f*t,{0,1,0}),1.15f);
    if(name=="special_side" && t>=7 && t<=42)fx("rush",.21f,.52f,0,1.17f);
    if(name=="special_up" && t>=6 && t<28)
      suit_effect(profile,"arc",glm::rotate(glm::translate(transform,{0,.41f,.14f}),.19f*(t-6),{0,0,1}),1.1f);
    if(name=="special_down" && t>=21 && t<=26 && (f.option || pose_frame>=0))fx("arc",.28f,.5f,.14f,.93f);
    if(name=="signature" && t>=16 && t<=69 && (pose_frame>=0 || f.power)){
      for(int j=0;j<3;++j){
        float a=j*2.0944f+.21f*t,x=.77f+1.35f*std::cos(a),y=.58f+1.02f*std::sin(a);
        auto ghost=glm::translate(transform,{x,y,-.35f});
        if(x>.75f)ghost=glm::rotate(ghost,3.14159f,{0,1,0});
        suit_effect(profile,"shadow",ghost,.95f);
      }
      fx("arc",.5f,.54f,.12f,1.02f);
    }
  }
  if(profile.id=="f25e"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      chain[j]=(node.parent<0?transform:chain[node.parent])*m;
      if(node.name=="near_hand")suit_effect(profile,"blade",glm::translate(chain[j],{.035f,-.125f,.014f}),1);
    }
    if((name=="special_side" || name.find("dance_")==0) && t>=5 && (t<=12 || name=="dance_4_down" && t<=21))
      fx(name.find("_up")!=std::string::npos?"rise":name.find("_down")!=std::string::npos?"dive":"arc",.44f,.95f,.04f,.88f);
    if(name=="special_up" && t>=4 && t<17)fx("rise",.23f,.82f,.04f,1);
    if(name=="counter_hit" && t<=9 || name=="special_down" && t>=5 && t<=18 || name=="windup")fx("spark",.81f,1,.15f,.96f);
    if(name=="special_neutral" && t>=14 && t<23 || name=="special_up" && t>=33 && t<44)fx("ring",.76f,0,0,1.1f);
    if(name=="special_up" && t>=24 && t<=37)fx("dive",.39f,1,.12f,1);
    if(name=="signature"){
      fx("gauge",0,2.32f,.07f,1);
      float amount=std::clamp(1.f-(t-43)/8.f,.01f,1.f);
      suit_effect(profile,"fill",glm::scale(glm::translate(transform,{-.59f,2.32f,.16f}),glm::vec3(amount,1,1)),1);
      if(t>=7 && t<=49)fx("rush",.16f,.9f,-.04f,1.3f);
      if(t>=44 && t<=51)fx("spark",1.52f,1,.04f,1.36f);
    }
  }
  if(profile.id=="f21e"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      chain[j]=(node.parent<0?transform:chain[node.parent])*m;
      if(node.name=="near_hand")suit_effect(profile,"blade",glm::translate(chain[j],{0,-.075f,.015f}),1);
      if(node.name=="head" && name=="taunt_down" && t>=16 && t<=44)
        suit_effect(profile,"mask",glm::translate(chain[j],{.135f,.123f,0}),1);
    }
    if((name=="special_side" || name.find("dance_")==0) && t>=5 && (t<=12 || name=="dance_4_down" && t<=21))
      fx(name.find("_up")!=std::string::npos?"rise":name.find("_down")!=std::string::npos?"dive":"arc",.44f,.95f,.04f,.88f);
    if(name=="special_up" && t>=4 && t<17)fx("rise",.23f,.82f,.04f,1);
    if(name=="counter_hit" && t<=9 || name=="special_down" && t>=5 && t<=18 || name=="windup")fx("spark",.81f,1,.15f,.96f);
    if(name=="signature"){
      fx("gauge",0,2.32f,.07f,1);
      float amount=std::clamp(1.f-(t-24)/9.f,.01f,1.f);
      suit_effect(profile,"fill",glm::scale(glm::translate(transform,{-.59f,2.32f,.16f}),glm::vec3(amount,1,1)),1);
      if(t>=14 && t<=36)fx("rush",.16f,.9f,-.04f,1.3f);
      if(t>=24 && t<=31)fx("spark",1.52f,1,.04f,1.36f);
    }
  }
  if(profile.id=="f20"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name=="special_neutral" || name=="throw_back" || name=="throw_up" || name=="throw_down"){
      int start=name=="special_neutral"?10:name=="throw_back"?22:name=="throw_up"?26:30;
      float rot=name=="throw_back"?3.14159f:name=="throw_up"?1.57f:name=="throw_down"?-1.57f:0;
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
        chain[j]=(node.parent<0?transform:chain[node.parent])*m;
        if(node.name!="near_hand" || t<start-9 || t>start+9)continue;
        auto grip=glm::translate(chain[j],{.02f,-.098f,.01f});
        auto at=glm::rotate(glm::translate(transform,glm::vec3(glm::inverse(transform)*grip[3])),rot,{0,0,1});
        suit_effect(profile,"light",at,1);
        if(t>=start && t<=start+4 && (pose_frame>=0 || name!="special_neutral"))
          suit_effect(profile,"pulse",glm::translate(at,{.63f+(t-start)*.21f,0,0}),1);
      }
    }
    if(name=="special_side" && t>=6 && t<=21)fx("streak",0,.86f,.04f,1.55f);
    if(name=="special_up" && t>=6 && t<=44)fx("fire",0,.77f,0,1.11f);
    if(name=="tilt_down" && t>=5 && t<=13)fx("feather",0,.72f,.15f,1.18f);
    if(name=="special_down" && t>=4 && t<=19)fx("disk",.63f+.154f*(t-5),.74f,.12f,1.26f);
    if(name=="taunt_up" && t>=10 && t<=46)fx("disk",.5f,1.21f+.88f*std::abs(std::sin((t-10)*.261799f)),.24f*std::cos((t-10)*.261799f),.85f);
    if(name=="signature" && (pose_frame>=0 || f.power) && t>=19 && t<=74){
      for(int j=-1;j<=1;++j){
        float x=.82f+.18f*(t-44)-1.41f*std::abs(j);
        float y=1.35f+j*.87f;
        fx("ship",x,y,-.58f,1.23f);fx("streak",x-.54f,y,-.61f,1);
      }
      if(t>=62)fx("fire",.85f,.85f,.08f,1);
    }
  }
  if(profile.id=="f18"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* k,float x,float y,float z,float scale){suit_effect(profile,k,glm::translate(transform,{x,y,z}),scale);};
    if(name=="special_side" || name=="taunt_forward" || name=="heavy_forward" || name=="special_neutral"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
        chain[j]=(node.parent<0?transform:chain[node.parent])*m;
        if(node.name!="near_hand")continue;
        auto grip=glm::translate(chain[j],{-.015f,-.096f,.032f});
        auto at=glm::translate(transform,glm::vec3(glm::inverse(transform)*grip[3]));
        if(name=="special_side" && t>=4 && t<=27)suit_effect(profile,"sheet",glm::rotate(at,.23f*std::sin(.31f*t),{0,0,1}),1);
        if(name=="heavy_forward" && t>=13 && t<=24)suit_effect(profile,"spark",glm::translate(at,{.21f,0,0}),1.32f);
        if(name=="taunt_forward" && t>=12 && t<=45)suit_effect(profile,"capsule",glm::rotate(glm::translate(at,{0,.19f,.04f}),t*.28f,{0,0,1}),1);
        if(name=="special_neutral" && t<12)suit_effect(profile,"capsule",at,1);
      }
    }
    if(name=="special_neutral" && pose_frame>=0 && t>=12)fx("capsule",1.17f,.87f,.06f,1);
    if(name=="aerial_down" && t>=8 && t<=17)fx("spark",.11f,.01f,.08f,1);
    if(name=="special_up" && t>=5 && t<=16)fx("spark",.44f,1.52f,.14f,.9f);
    if(name=="special_down" && t>=6 && t<=37)suit_effect(profile,"cyclone",glm::rotate(glm::translate(transform,{0,.58f,0}),t*.53f,{0,1,0}),1.35f);
    if(name=="signature" && pose_frame>=0){
      fx("capsule",1.48f,1.27f,.12f,3.4f);fx("capsule",2.64f,.45f,.13f,3.4f);fx("trail",2.21f,.42f,.02f,1);
    }
  }
  if(profile.id=="f16"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* key,float x,float y,float z,float scale){
      suit_effect(profile,key,glm::translate(transform,{x,y,z}),scale);
    };
    if(name=="windup" || f.stored_light>0)fx("cluster",.45f,1.38f,.15f,.95f);
    if(name=="special_neutral" && pose_frame>=0)for(int j=0;j<3;++j)fx("shard",.99f+j*.38f,1.19f-j*.08f,.13f,1);
    if(name=="special_side" && t>=6 && t<=44){
      float x=pose_frame>=0?1.24f:(f.halo_target.x-f.p.x)*f.facing;
      if(t<=12)fx("orb",.85f,1.26f,.12f,1);
      else if(t<37)fx("orb",x,.65f,.14f,1);
      if(t>=25)fx(t<37?"vortex":"burst",x,.65f,.12f,1.27f);
    }
    if(name=="special_up" && t>=9 && t<=36){
      fx("smoke",0,.75f,.24f,1.22f);
      if(t>=13 && t<29 && pose_frame<0)return;
    }
    if(name=="taunt_forward"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
        chain[j]=(node.parent<0?transform:chain[node.parent])*m;
        if(node.name=="near_hand")suit_effect(profile,"wire",glm::translate(chain[j],{.02f,-.082f,-.007f}),1.13f);
      }
    }
    if(name=="special_down" && t<23 || name=="signature" && t<=65)fx("streak",.26f,.87f,-.12f,1.2f);
    if(name=="special_down" && t>=12 && t<=18 || name=="signature" && t>=13 && t<59)fx("arc",0,.78f,.13f,1);
    if(name=="signature" && t>=60 && t<=71)fx("flash",.86f,.91f,-.16f,1);
  }
  if(profile.id=="f15"){
    int t=pose_frame<0?f.frame:pose_frame;
    bool solo=f.duo.lost || (pose_frame>=0 && f.option==4);
    auto fx=[&](const char* key,float x,float y,float z,float scale){
      suit_effect(profile,key,glm::translate(transform,{x,y,z}),scale);
    };
    glm::vec3 blue{},pink{};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& node=model->nodes[j];auto m=local.count(j)?local[j]:node_local(node);
      if(node.name=="pink_hips"){
        if(solo)m=glm::scale(m,glm::vec3(.0001f));
        else if(pose_frame<0 && f.duo.history){
          auto lag=glm::clamp(f.duo.lag-f.p,glm::vec2(-.38f),glm::vec2(.38f));
          m[3].x+=lag.x*f.facing-(f.duo.stagger?.58f:0.f);m[3].y+=lag.y;
        }
        local[j]=m;
      }
      chain[j]=(node.parent<0?transform:chain[node.parent])*m;
      if(node.name=="near_hand" || (node.name=="pink_near_hand" && !solo)){
        auto grip=glm::translate(chain[j],{0,-.092f,0});
        suit_effect(profile,"mallet",grip,1);
        }
      if(node.name=="far_hand")blue=glm::vec3(chain[j][3]);
      if(node.name=="pink_hips")pink=glm::vec3(chain[j][3]);
    }
    if(name=="special_up" && !solo && t>=5 && t<=35){
      auto v=pink-blue;
      auto line=glm::rotate(glm::translate(glm::mat4(1),blue),std::atan2(v.y,v.x),{0,0,1});
      line=glm::rotate(line,-std::atan2(v.z,glm::length(glm::vec2(v))),{0,1,0});
      suit_effect(profile,"rope",glm::scale(line,{glm::length(v),1,1}),1);
    }
    if(name=="special_side" && t>=8 && t<=32)fx("side",0,.54f,0,1);
    if(name=="special_down" && t>=6 && t<=30)fx("down",.55f,.57f,.09f,1);
    if(name=="special_neutral" && pose_frame>=0)fx("chunk",1.12f,0,.05f,1);
    if(name=="signature" && t>=14 && t<=103){
      float x=pose_frame>=0?0:(f.halo_target.x-f.p.x)*f.facing;
      float rise=std::clamp(std::min((t-14)/10.f,(103-t)/18.f),0.f,1.f);
      fx("iceberg",x,0,-1.16f,rise);
      if(t>=25 && t<=84)fx("bear",x+2.2f+.026f*(t-48),0,.08f,1.19f);
      if(t>=32 && t<=90)fx("condor",x-2.2f+.078f*(t-67),1.67f+.33f*std::sin(t*.2f),0,1.14f);
    }
  }
  if(profile.id=="f14"){
    int t=pose_frame<0?f.frame:pose_frame;
    if(name=="special_neutral" && t>=15 && t<=31){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& n=model->nodes[j];chain[j]=(n.parent<0?transform:chain[n.parent])*(local.count(j)?local[j]:node_local(n));
        if(n.name=="head"){
          auto mouth=transform;mouth[3]=glm::translate(chain[j],{.386f,.081f,0})[3];
          suit_effect(profile,"flame",mouth,1.f-.08f*f.charge+.045f*std::sin(t*2.f));
        }
      }
    }
    if((name=="special_up" || name=="air_spin") && t>=9 && t<=(name=="air_spin"?45:33))
      suit_effect(profile,"up",glm::rotate(glm::translate(transform,{0,.94f,0}),t*.31f,{0,1,0}),1.15f);
    if((name=="special_down" && t>=31 && t<=39) || (name=="special_side" && t>=35 && t<=42 && (f.option || pose_frame>=0)) ||
       (name=="heavy_up" && t>=31 && t<=36) || (name=="aerial_down" && pose_frame>=0 && t>=25))
      suit_effect(profile,"shock",transform,1);
    if(name=="signature" && t>=3 && t<66){
      float k=std::clamp(std::min((t-3)/14.f,(66-t)/12.f),0.f,1.f);
      auto goal=pose_frame>=0?f.p+glm::vec2(1.27f,.99f):f.halo_target;
      if(t<=43)suit_effect(profile,"target",glm::translate(glm::mat4(1),glm::vec3(goal,1.33f)),1.28f);
      transform=glm::scale(transform,glm::vec3(1+1.06f*k));
      if(t>=36 && t<=48){
        std::vector<glm::mat4> chain(model->nodes.size());
        for(int j=0;j<int(chain.size());++j){
          auto& n=model->nodes[j];chain[j]=(n.parent<0?transform:chain[n.parent])*(local.count(j)?local[j]:node_local(n));
          if(n.name=="near_hand"){
            auto fist=glm::vec2(glm::translate(chain[j],{.034f,-.19f,.021f})[3]);
            float w=std::clamp(std::min((t-35)/5.f,(49-t)/5.f),0.f,1.f);
            // Lean into low targets while keeping the giant above the stage.
            float lean=std::clamp((fist.y-goal.y)*.33f,0.f,.55f)*w;
            transform=glm::rotate(transform,-lean,{0,0,1});
            auto delta=fist-f.p;
            float reach=delta.x*std::cos(lean)+f.facing*delta.y*std::sin(lean);
            float height=delta.y*std::cos(lean)-f.facing*delta.x*std::sin(lean);
            transform[3]+=glm::vec4((goal.x-f.p.x-reach)*w,std::max(.37f*lean,(goal.y-f.p.y-height)*w),0,0);
          }
        }
        if(t>=40)suit_effect(profile,"shock",glm::translate(glm::mat4(1),glm::vec3(goal.x,f.p.y,.31f)),1.27f);
      }
    }
  }
  if(profile.id=="f13"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* key,float x,float y,float z,float scale){
      suit_effect(profile,key,glm::translate(transform,{x,y,z}),scale);
    };
    bool crown=name=="aerial_forward" && t>=6 && t<=24;
    glm::mat4 hand(1),skirt(1);
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& n=model->nodes[j];
      chain[j]=(n.parent<0?transform:chain[n.parent])*(local.count(j)?local[j]:node_local(n));
      if(n.name=="near_hand")hand=glm::translate(chain[j],{.02f,-.062f,.045f});
      if(n.name=="skirt")skirt=chain[j];
      if(crown && (n.name.find("mesh_crown")==0 || n.name=="mesh_jewel"))local[j]=glm::scale(node_local(n),glm::vec3(.0001f));
      if(name=="taunt_down" && t>=17 && t<=29 && n.name=="mesh_eye_L"){
        glm::vec3 eye(.084f,.1005f,.039f);
        local[j]=glm::translate(glm::scale(glm::translate(glm::mat4(1),eye),{1,.1f,1}),-eye)*node_local(n);
      }
    }
    if((name=="tilt_forward" || name=="tilt_down") && t>=4 && t<=15){
      auto foot=transform;foot[3]=glm::translate(skirt,{.3966f,-.902f,.0746f})[3];
      float k=std::clamp(std::min((t-3)/5.f,(16-t)/5.f),0.f,1.f);
      suit_effect(profile,"shoe",glm::rotate(glm::translate(foot,{.04f*k,-.02f,.05f}),.99f,{0,0,1}),k);
    }
    if(name=="aerial_down" && t>=7 && t<=25){
      auto foot=transform;foot[3]=glm::translate(skirt,{.066f,-.947f,((t-8)/4)%2?-.11f:.11f})[3];
      suit_effect(profile,"shoe",glm::translate(foot,{.04f,-.11f,.04f}),1);
    }
    if(crown)suit_effect(profile,"crown",hand,1);
    if(name=="heavy_forward" || (name=="charge" && !f.variant))
      suit_effect(profile,f.slope>0?"pan":f.slope<0?"racket":"club",hand,1);
    if(name=="special_neutral" || name=="pummel" || name=="throw_forward" || name=="throw_down"){
      fx("helper",.49f,.16f,.34f,1);
      if(name=="special_neutral" && f.option)fx("heart",.91f,.89f,.32f,.65f);
    }
    if(name=="special_side" || name=="tilt_up" || name=="heavy_up" || name=="aerial_up")
      fx("heart",name=="special_side"?.58f:.22f,name=="special_side"?.88f:1.96f,.14f,1);
    if((name=="special_up" && t>=8 && !f.option) || name=="taunt_up"){
      auto grip=transform;grip[3]=hand[3];
      if(name=="taunt_up")grip=glm::rotate(grip,t*.23f,{0,1,0});
      suit_effect(profile,"up",grip,1);
    }
    if(f.stored_light || (name=="special_down" && t>=7) || (name=="throw_item" && t<7))
      suit_effect(profile,"turnip",glm::translate(hand,{.13f,0,0}),1+.05f*f.stored_light);
    if(name=="signature" && t>=12){
      for(int j=-3;j<=3;++j)fx("heart",j*.74f,1.61f+.58f*std::sin(j+t*.11f),-.19f,1);
      if(pose_frame>=0)for(float x:{-1.64f,0.f,1.64f})fx("peach",x,.33f,.32f,1);
    }
  }
  if(profile.id=="f11"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* key,float x,float y,float z,float scale){
      suit_effect(profile,key,glm::translate(transform,{x,y,z}),scale);
    };
    if(name=="signature" && t>=6 && t<=60){
      float x=t<21?1.02f+.52f*(t-12):t<27?-5.1f:1.12f+.42f*(t-36);
      fx("track",0,-.015f,-.41f,1);
      if(x>=-4.3f && x<=4.3f)fx("car",x,.02f,-.52f,1);
      if(t>=34 && t<43)fx("arc",1.17f,1,.22f,1.86f);
      if(t>=47 && t<55)fx("finish",1.22f,.87f,.13f,.84f);
    }
    if(name=="special_neutral" && t>=7 && t<40)fx("charge",.15f,1.01f,.13f,.72f);
    if(name=="special_side" && t>=8 && t<26)fx("side",0,1.1f,0,.91f);
    if(name=="special_up" && t>=9 && t<26)fx("up",.27f,1.18f,.1f,.81f);
    if((name=="special_down" || name=="air_kick") && t>=7 && t<=27)fx("down",0,.58f,0,.93f);
    if(name=="taunt_up")fx("neutral",.11f,.81f,0,.67f);
    if(name=="aerial_forward" || name=="special_neutral" || name=="heavy_forward"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];
        chain[j]=(node.parent<0?transform:chain[node.parent])*(local.count(j)?local[j]:node_local(node));
        if(node.name=="near_hand" && name=="special_neutral" && t>=38 && t<50)
          {
            auto center=glm::translate(chain[j],{.03f,-.159f,.02f});
            auto bird=transform;bird[3]=center[3];
            suit_effect(profile,"bird",bird,1);
          }
        if(node.name=="near_hand" && name=="heavy_forward" && t>=15 && t<=22)
          suit_effect(profile,"arc",glm::translate(chain[j],{.03f,-.159f,.02f}),.83f);
        if(node.name=="near_shin" && name=="aerial_forward" && t>=9 && t<=13)
          suit_effect(profile,"arc",glm::translate(chain[j],{.04f,0,.01f}),1);
      }
    }
  }
  if(profile.id=="f10"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* key,float x,float y,float z,float scale){
      suit_effect(profile,key,glm::translate(transform,{x,y,z}),scale);
    };
    bool bat=name=="heavy_forward" || name=="taunt_forward" || (name=="charge" && !f.variant);
    bool yo=name=="heavy_up" || name=="heavy_down" || (name=="charge" && f.variant);
    if(bat || yo){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& node=model->nodes[j];
        chain[j]=(node.parent<0?glm::mat4(1):chain[node.parent])*(local.count(j)?local[j]:node_local(node));
        if(node.name!="near_hand")continue;
        auto grip=glm::translate(chain[j],{0,-.03f,.018f});
        if(bat)suit_effect(profile,"bat",transform*grip,1);
        if(yo){
          bool high=name=="heavy_up";
          float phase=std::clamp((t-8)/22.f,0.f,1.f);
          glm::vec3 target=high?glm::vec3(-1.02f*std::cos(phase*3.14f),.32f+1.42f*std::sin(phase*3.14f),.34f):
            glm::vec3(name=="charge"?-.72f:1.2f*std::cos((phase-.38f)*4.1f),.15f,.27f);
          auto from=glm::vec3(grip[3]);target.z=from.z;
          auto delta=target-from;
          auto line=glm::rotate(glm::translate(transform,from),std::atan2(delta.y,delta.x),{0,0,1});
          suit_effect(profile,"string",glm::scale(line,{glm::length(delta),1,1}),1);
          suit_effect(profile,"yoyo",glm::translate(transform,target),1);
        }
      }
    }
    if(name=="special_down" && t>=5 && t<=29)fx("magnet",.42f,.71f,.12f,1.47f);
    if(name=="throw_down" && t>=7 && t<23)fx("fire",.84f,0,.27f,1);
    if(name=="thunder_launch")fx("magnet",0,.66f,.12f,1.35f);
    if(name=="taunt_down" || name=="pummel" || (name=="dash_attack" && t>=7 && t<=17) ||
       (name=="aerial_forward" && t>=9 && t<=23))fx("flash",.59f,.77f,.26f,.67f);
    if((name=="tilt_up" || name=="aerial_up") && t>=7 && t<=23)fx("flash",.21f,1.32f,.14f,.74f);
    if(pose_frame>=0){
      if(name=="special_neutral" || name=="windup")fx("flash",.92f,.91f,.12f,name=="windup"?1:1.85f);
      if(name=="special_side")fx("fire",1.13f,0,.13f,1);
      if(name=="special_up"){fx("tail",-.1f,1.59f,.09f,1);fx("thunder",.9f,1.59f,.09f,1);}
      if(name=="signature")for(int j=-1;j<=1;++j)
        suit_effect(profile,"meteor",glm::rotate(glm::translate(transform,{j*1.15f,1.82f-.42f*j,.1f}),-1.31f,{0,0,1}),1);
    }
  }
  if(profile.id=="f08"){
    int t=pose_frame<0?f.frame:pose_frame;
    auto fx=[&](const char* key,float x,float y,float z,float scale){
      suit_effect(profile,key,glm::translate(transform,{x,y,z}),scale);
    };
    if(name=="special_neutral" || name=="taunt_up" || name=="windup" || name=="signature" || name=="throw_forward" || name=="pummel"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& n=model->nodes[j];
        chain[j]=(n.parent<0?transform:chain[n.parent])*(local.count(j)?local[j]:node_local(n));
        if(n.name=="head")suit_effect(profile,"cheeks",chain[j],1);
      }
    }
    if(name=="special_neutral" && pose_frame>=0)fx("spark",.87f,.23f,.06f,1.24f);
    if(name=="special_side" && t>=9 && t<=23)fx("side",0,.52f,0,1);
    if(name=="windup")fx("charge",.41f,.48f,.09f,1);
    if(name=="special_up" && t>=6 && t<=23)fx("up",0,.51f,0,.82f);
    if(name=="special_down"){
      if(t>=4 && t<28)fx("cloud",0,3,0,1);
      if(t>=14 && t<26){
        float a=std::min(1.f,(t-13)/7.f);
        fx("bolt",0,3*(1-a),-.07f,a);
      }
      if(t>=20 && t<27)fx("ball",0,.57f,0,1.44f);
    }
    if(name=="heavy_forward" && t>=15 && t<=30)fx("spark",.83f,.56f,0,1.95f);
    if(name=="throw_forward" || name=="pummel")fx("spark",.53f,.52f,.24f,1);
    if((name=="heavy_down" && t>=16 && t<34) || (name=="aerial_neutral" && t>=5 && t<=21) ||
       ((name=="aerial_forward" || name=="aerial_down") && t>=9 && t<=25) || (name=="signature" && t>=6 && t<=70))
      fx("ball",0,.55f,0,name=="signature"?1.66f:1.19f);
    if(name=="signature" && t>=20 && t<69)fx("finish",-.44f,.56f,-.11f,.9f);
  }
  if(profile.id=="f07"){
    int t=pose_frame<0?f.frame:pose_frame;
    bool shots=name=="throw_back" || name=="throw_down" || name=="throw_up";
    if(shots || name=="special_neutral" || name=="taunt_forward" || name=="signature"){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& n=model->nodes[j];
        chain[j]=(n.parent<0?transform:chain[n.parent])*(local.count(j)?local[j]:node_local(n));
        if(n.name!="near_hand")continue;
        suit_effect(profile,"light",glm::translate(chain[j],{.04f,-.102f,.022f}),1);
        int start=name=="throw_back"?20:name=="throw_up"?24:8;
        if((shots && t>=start && t<start+(start==8?16:12) && t%4<3) || (name=="special_neutral" && pose_frame>=0) || (name=="signature" && t>=10 && t<=14))
          suit_effect(profile,"ray",glm::translate(chain[j],{.55f,-.102f,.022f}),1.33f);
      }
    }
    if(name=="signature" && t>=12 && t<=74){
      for(int j=-1;j<=1;++j){
        float x=(t-41)*.148f-std::abs(j)*1.2f;
        float y=2.59f+j*.55f;
        suit_effect(profile,"ship",glm::translate(transform,{x,y,j*.41f}),1);
        if(t>=21 && t<=60 && ((t-21)/4)%3==j+1){
          for(int k=1;k<10;++k){
            float u=k*.1f;
            suit_effect(profile,"ray",glm::translate(transform,{x*(1-u)+u*.81f,y*(1-u)+u*.91f,.18f}),.67f);
          }
        }
      }
      if(t>=62)suit_effect(profile,"finish",glm::translate(transform,{.81f,.92f,.13f}),.8f);
    }
    if(name=="taunt_up" || name=="special_up")suit_effect(profile,"up",glm::translate(transform,{0,.93f,0}),.86f);
    if(name=="special_side" && t>=7 && t<=22)suit_effect(profile,"side",glm::translate(transform,{0,.8f,0}),1);
    if(name=="special_down" && t>=5 && t<18)suit_effect(profile,"down",glm::translate(transform,{0,.8f,0}),1.24f);
  }
  if(profile.starfloat){
    int t=pose_frame<0?f.frame:pose_frame;
    if(name=="special_down" && t>=16 && t<=38){
      suit_effect(profile,"stone",transform,1);
      if(f.option || pose_frame>=0)for(float x:{-.84f,.84f})
        suit_effect(profile,"star",glm::translate(transform,{x,.31f,.12f}),.51f);
      return;
    }
    glm::mat4 hand(1),head(1);std::vector<glm::mat4> chain(model->nodes.size());
    for(int j=0;j<int(chain.size());++j){
      auto& n=model->nodes[j];
      chain[j]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(j)?local[j]:node_local(n));
      if(n.name=="near_hand")hand=chain[j];
      if(n.name=="head")head=chain[j];
    }
    if(f.stored_light || name=="copy_fire")
      suit_effect(profile,"cap",transform*glm::translate(head,{.075f,.27f,0}),1);
    if(name=="copy_fire" && pose_frame>=0)kit_draw("ember",glm::translate(transform,{1.23f,.51f,0}),1);
    if(name=="spit" && t>=18 && t<29)suit_effect(profile,"star",glm::translate(transform,{.83f+.1f*(t-18),.5f,.07f}),.72f);
    if(name=="special_side" || name=="hammer_hold"){
      suit_effect(profile,"hammer",transform*hand,1);
      if(f.charge>28)suit_effect(profile,"star",transform*glm::translate(hand,{.77f,.18f,.12f}),.8f);
    }
    if(name=="special_up")suit_effect(profile,"cutter",transform*hand,1);
    if(name=="signature" && t>=6 && t<=82){
      suit_effect(profile,"ultra",transform*hand,1);
      if(t>=12 && t<77)suit_effect(profile,"star",transform*glm::translate(hand,{1.53f,.11f,0}),.72f);
    }
    if(name=="dash_attack" || name=="taunt_up")suit_effect(profile,"star",glm::translate(transform,{name=="dash_attack"?-.34f:.59f,.64f,.08f}),.72f);
  }
  if(profile.flutter){
    int t=pose_frame<0?f.frame:pose_frame;
    if(name=="special_side" && t>=9 && t<=31){
      auto at=glm::translate(transform,{0,.66f,0});
      suit_effect(profile,"egg",glm::rotate(at,-t*.31f,{0,0,1}),1.09f);return;
    }
    if(name=="signature" && t>=17 && t<=71 && (pose_frame>=0 || f.power)){
      for(int k=0;k<6;++k){
        Fighter runner=f;
        runner.action=Action::Neutral;runner.power=0;
        float u=std::fmod((t-17)*.153f+1.46f*k,8.76f);
        runner.p=f.p+glm::vec2(f.facing*(u-3.54f),.1f+.33f*(k%2)+.11f*std::sin(t*.43f+k));
        actor_draw(s,runner,false,"run",(t+5*k)%18);
      }
    }
    if(name=="grab" && t>=3 && t<=16){
      auto at=glm::translate(transform,{.498f,.828f,0});
      float span=std::clamp(std::min(t-3,17-t)*.25f,0.f,1.f);
      suit_effect(profile,"tongue",glm::scale(at,{1.45f*span,1,1}),1);
    }
    if(name=="special_up" && t>=2 && (t<7 || pose_frame>=0))
      suit_effect(profile,"egg",glm::translate(transform,{.493f+.105f*std::max(0,t-7),1.125f+.085f*std::max(0,t-7),.36f}),.46f);
    if((name=="special_down" || name=="special_down_air") && t>=19 && t<33 && pose_frame>=0){
      for(float side:{-1.f,1.f})suit_effect(profile,"star",glm::translate(transform,{side*1.16f,.41f,.12f}),1);
    }
  }
  if(profile.id=="f04"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* key,glm::vec3 pos,float scale){
      suit_effect(profile,key,glm::translate(transform,pos),scale);
    };
    if(name=="special_down" && t>=9 && t<30){
      auto roll=glm::translate(transform,{0,.49f,0});
      suit_effect(profile,"shell",glm::rotate(roll,.25f*t,{0,0,1}),1);
      if(pose_frame>=0)fx("orb",{.7f,.24f,.14f},1.f);
      return;
    }
    std::vector<glm::mat4> chain(model->nodes.size());
    glm::vec3 wrist{},elbow{};
    for(int j=0;j<int(chain.size());++j){
      auto& n=model->nodes[j];
      chain[j]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(j)?local[j]:node_local(n));
      if(n.name=="near_hand")wrist=glm::vec3(chain[j][3]);
      if(n.name=="near_forearm")elbow=glm::vec3(chain[j][3]);
      if(n.parent>=0 && model->nodes[n.parent].name=="near_hand")local[j]=glm::scale(node_local(n),glm::vec3(.0001f));
    }
    auto x=glm::normalize(wrist-elbow);
    auto y=glm::normalize(glm::cross(std::abs(x.z)<.95f?glm::vec3(0,0,1):glm::vec3(0,1,0),x));
    auto cuff=glm::mat4(glm::vec4(x,0),glm::vec4(y,0),glm::vec4(glm::cross(x,y),0),glm::vec4(wrist,1));
    suit_effect(profile,"cuff",transform*cuff,1);
    auto tip=wrist+x*.3f;
    auto beam=[&](const char* part,glm::vec3 to,float width){
      auto span=to-tip;
      glm::mat4 proj=glm::translate(transform,tip);
      proj[0]=transform*glm::vec4(span,0);
      suit_effect(profile,part,glm::scale(proj,{1,width,width}),1);
    };
    if(name=="pulse_hold" || name=="special_neutral" && t<13 || name=="signature" && t<24)
      fx("pulse",tip,name=="signature"?.29f+t*.032f:.38f+.018f*f.charge);
    if(name=="special_side" && pose_frame>=0)fx("comet",tip+glm::vec3(.7f,0,0),f.option?1.39f:1.f);
    if(name=="signature" && t>=24 && t<=69){
      beam("ray",{9.4f,1.12f,tip.z},t>=64?2.17f:1.42f);
      fx("pulse",tip,t>=64?1.81f:.92f);
      fx("wake",{-.43f,1.04f,0},1.08f);
    }
    if(name=="grab" || name=="aerial_grab"){
      float reach=std::clamp(1.17f+.25f*(t-7),.94f,3.12f)*std::clamp((27-t)/10.f,0.f,1.f);
      if(t>=6 && t<23)beam("cord",{reach,1.05f,.13f},1.6f);
    }
    if(name=="special_up" || name=="special_up_air"){
      if(t>=7 && t<=40)suit_effect(profile,"wake",glm::rotate(glm::translate(transform,{0,1.f,0}),.31f*t,{0,0,1}),1.15f);
    }
    if(name=="aerial_forward" && t>=10 && t<=28 || name=="heavy_up" && t>=17 && t<=34 ||
       name=="heavy_forward" && t>=17 && t<24 || name=="tilt_down" && t>=8 && t<14)
      fx("pulse",tip,.65f+.15f*std::cos(t*1.57f));
  }
  if(profile.mario){
    int t=pose_frame>=0?pose_frame:f.frame;
    if(name=="taunt_forward" && t>=10 && t<=44){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int j=0;j<int(chain.size());++j){
        auto& n=model->nodes[j];
        chain[j]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(j)?local[j]:node_local(n));
        if(n.name=="mesh_hairBack")local[j]=glm::scale(node_local(n),glm::vec3(.0001f));
        if(n.name=="head")suit_effect(profile,"hair",transform*chain[j],1);
      }
    }
    if(name=="heavy_forward" && t>=13 && t<26)
      kit_draw("ember",glm::translate(transform,{1.22f,1.01f,.24f}),.82f);
  }
  if(profile.id=="f78"){
    auto& z=f.sky;int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* key,glm::vec3 pos,float scale=1,float ang=0){
      suit_effect(profile,key,glm::rotate(glm::translate(transform,pos),ang,{0,0,1}),scale);
    };
    glm::mat4 grip(1),other(1);
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int i=0;i<int(chain.size());++i){
      auto& n=model->nodes[i];
      chain[i]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(i)?local[i]:node_local(n));
      if(n.name=="near_hand")grip=glm::translate(chain[i],{.036f,-.084f,.04f});
      if(n.name=="far_hand")other=glm::translate(chain[i],{.036f,-.084f,-.04f});
    }
    if(z.wing)fx("wing",{-.132f,1.43f,-.14f});
    if(name=="tilt_forward" && f.slope)grip=glm::rotate(grip,.25f*f.slope,{0,0,1});
    if(name=="special_up" && pose_frame<0 && t>=8)grip=glm::rotate(grip,std::atan2(z.axis.y,z.axis.x*f.facing)-.75f,{0,0,1});
    suit_effect(profile,"blade",transform*grip,1);
    if(name=="focus" || name=="shadow" || name=="special_neutral" && (pose_frame>=0 || t<14) || name=="special_side" && (pose_frame>=0 || t<11))
      suit_effect(profile,name=="shadow" || name=="special_side"?"surge":f.charge<16?"flare":f.charge<47?"mega":"giga",transform*other,1);
    if(name=="aerial_neutral" && t>=4 && t<15 || name=="pummel" || name=="dash_attack" && t>=6 && t<=18 || name=="throw_forward")
      suit_effect(profile,"burst",transform*other,.57f);
    if(name=="heavy_down" && t>=17 && t<29)fx("debris",{2.88f,.07f,.16f},1.73f);
    if(z.flash)fx("debris",{.21f,.06f,.14f},1.68f);
    if(name=="special_down" && t>=4 && t<=29)fx("guard",{1.22f,1.02f,.3f},1.18f+std::min(.51f,z.guard*.033f));
    if(name=="special_up" && t>=8 && t<18 || name=="octa" && t>=8 && t<=32)
      fx("arc",{.18f,1.21f,.35f},1.15f,name=="octa"?t*.74f:.72f);
    if(name=="throw_back" && t>=7 && t<=19)for(float x:{-1.f,1.f})fx("spark",{x,1.5f,.41f},1.53f);
    if(name=="throw_down" && t>=7 && t<=27)fx("spark",{.88f,1.54f,.46f},1.12f);
    if(name=="signature" && t>=12 && t<=91 && (pose_frame>=0 || f.power)){
      fx("planet",{1.37f,1.33f,-1.36f},1.62f);
      for(int k=0;k<8;++k){
        float phi=.015f*t+.7854f*k;fx("star",{1.35f+2.66f*std::cos(phi),1.82f+1.89f*std::sin(phi),-.52f},.43f+.09f*(k%4));
      }
      if(t>=37)fx("nova",{1.42f,1.32f,t>=79?.44f:-.38f},std::min(1.52f,.34f+(t-37)*.029f));
    }
    if(pose_frame>=0 && name=="special_side")for(int k=0;k<3;++k){
      float phi=2.0944f*k;fx("spark",{2.09f+.96f*std::cos(phi),1.17f+.93f*std::sin(phi),.51f},.74f);
    }
  }
  if(profile.id=="f77"){
    auto& w=f.bench;
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](std::string part,glm::vec3 pos,float ang=0,float scale=1){
      suit_effect(profile,part.c_str(),glm::rotate(glm::translate(transform,pos),ang,{0,0,1}),scale);
    };
    glm::mat4 hand(1);
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int i=0;i<int(chain.size());++i){
      auto& n=model->nodes[i];
      chain[i]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(i)?local[i]:node_local(n));
      if(n.name=="near_hand")hand=transform*chain[i];
    }
    auto equip=[&](std::string part){suit_effect(profile,part.c_str(),hand,1);};
    auto tool=[&](std::string part){if(w.used>=0)equip(part+std::to_string(w.used));};
    if(name=="jab_1" || name=="tilt_forward" || name=="heavy_forward" || name=="aerial_neutral")tool("sword");
    if(name=="tilt_up" || name=="aerial_up")tool("axe");
    if(name=="dash_attack" || name=="aerial_forward" || name=="aerial_back" || name=="heavy_up")tool("pick");
    if(name=="special_neutral" && w.durability[1])equip("pick"+std::to_string(w.level));
    if(name=="tilt_down"){
      equip("flint");if(t>=7 && t<=30)fx("fire",{1.26f,0,.26f},0,1.13f);
    }
    if(name=="heavy_up" && t>=16 && t<50)fx("magma",{.31f,1.93f,.15f});
    if(name=="heavy_down"){
      equip("bucket");if(t>=16 && t<=39)for(float dx:{-1.f,1.f})fx("lava",{1.18f*dx,.03f,.28f});
    }
    if(name=="special_up" && t>=6)fx("wings",{-.3f,1.13f,-.11f},-.31f);
    if(name=="taunt_forward")equip("steak");
    if(name=="grab" || name=="throw_back" || name=="hold" || name=="grab_hold"){
      equip("rod");
      if(name=="grab" && t>=4 && t<25){
        glm::vec3 tip=glm::vec3(hand*glm::vec4(.9f,0,0,1));
        glm::vec3 end=glm::vec3(glm::inverse(transform)*glm::vec4(tip,1));
        float x=1.56f+1.78f*std::clamp(1-std::abs(t-8)*.12f,0.f,1.f);
        glm::vec3 v=glm::vec3(x,.82f,.34f)-end;
        suit_effect(profile,"line",glm::scale(glm::rotate(glm::translate(transform,end),std::atan2(v.y,v.x),{0,0,1}),{glm::length(v),1,1}),1);
        fx("bobber",{x,.82f,.34f});
      }
    }
    if(name=="throw_forward" && t>=5 && t<=16)fx("piston",{.51f,.89f,.24f});
    if(name=="throw_up" && t>=9 && t<25)fx("piston",{.76f,.34f,.26f},1.57f);
    if(name=="throw_down" && t>=10 && t<=29 && (pose_frame>=0 || w.stock[3] || f.power))fx("anvil",{1.01f,std::max(.78f,2.57f-.15f*(t-10)),.48f});
    if(name=="signature" && t>=10 && t<87){
      fx("piston",{.54f,.83f,.33f});
      if(pose_frame>=0 || f.power){
        fx("room",{1.73f,0,-.56f});fx("tnt",{2.36f,.06f,.26f});
        if(t>=72)fx("burst",{1.74f,1.f,.51f},0,1.62f);
      }
    }
    if(pose_frame>=0){
      if(name=="aerial_down")fx("anvil",{0,-.55f,.08f});
      if(name=="craft")fx("table",{1.02f,0,-.04f});
      if(name=="build")fx("block0",{0,-.8f,0});
      if(name=="special_side"){fx("cart",{0,0,.08f});fx("power",{.76f,0,.06f});}
      if(name=="special_down" || name=="wire")fx("tnt",{1.06f,0,.12f});
      if(name=="wire"){fx("trail",{.11f,.08f,.28f});fx("plate",{.09f,.06f,.27f});}
    }
  }
  if(profile.id=="f76"){
    int t=pose_frame>=0?pose_frame:f.frame;
    for(int k=0;k<2;++k){
      auto arm=f.arms[k];
      bool hook=!k && name=="hook";
      bool grab=name=="grab";
      int style=k?f.glove:(f.dragon_time || f.meter>=100?3:2);
      bool spin=k?name=="right_air":name=="aerial_neutral";
      if(pose_frame>=0 && (name=="dual" || (k?(name=="special_neutral" || name=="special_side"):
        (name=="tilt_forward" || name=="heavy_forward" || name=="aerial_forward" || name=="aerial_back")))){
        arm.tick=t;arm.start=name=="heavy_forward"?17:8;arm.style=style;arm.direction=name=="aerial_back"?-f.facing:f.facing;
        arm.length=name=="heavy_forward"?4.82f:name=="dual" && k?2.47f:3.46f;arm.beam=style>=2 && name=="heavy_forward";arm.aim=name=="dual"?(k?-1:1):f.slope;
      }
      if(!arm.tick && !spin && !hook && !grab && !(name=="special_down" && k))continue;
      float side=k?1.f:-1.f;
      int dir=arm.tick?arm.direction*f.facing:1;
      float len=arm.length;
      glm::vec3 goal(dir*len,1.03f+len*arm.aim*.21f,side*.18f);
      bool extend=arm.tick || grab || hook;
      if(grab)goal={.66f+.36f*std::clamp(1-std::abs(t-9)*.13f,0.f,1.f),1.f,side*.14f};
      if(hook){
        float u=std::clamp(std::min(t/9.f,(31-t)/10.f),0.f,1.f);
        goal=f.power?glm::vec3((f.halo_target.x-f.p.x)*f.facing,f.halo_target.y-f.p.y,-.14f):glm::vec3(.24f+1.62f*u,1.36f+2.07f*u,-.14f);
      }
      std::string prefix=k?"near_":"far_";
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int i=0;i<int(chain.size());++i){
        auto& n=model->nodes[i];
        glm::mat4 parent=n.parent<0?glm::mat4(1):chain[n.parent];
        chain[i]=parent*(local.count(i)?local[i]:node_local(n));
        bool wrist=n.name==prefix+"hand";
        if(!wrist && n.name!=prefix+"forearm")continue;
        glm::vec3 E(0,-.092f,side*.092f);
        if(!extend)goal=glm::vec3(parent*glm::vec4(E+glm::vec3(.096f,-.268f,side*.204f),1));
        glm::vec3 T=glm::vec3(glm::inverse(parent)*glm::vec4(goal,1)),delta=T-E;
        if(!wrist){
          if(extend && glm::length(delta)>.001f)
            local[i]=glm::translate(glm::mat4(1),E)*glm::mat4_cast(glm::quat(glm::vec3(0,-1,0),glm::normalize(delta)))*glm::scale(glm::mat4(1),{1,glm::length(delta)/.350223f,1});
          continue;
        }
        local[i]=glm::scale(glm::translate(glm::mat4(1),T),glm::vec3(.0001f));
        auto pivot=glm::vec3(parent*glm::vec4(E,1));
        float angle=std::atan2(goal.y-pivot.y,goal.x-pivot.x);
        auto hand=glm::rotate(glm::translate(transform,goal),angle,{0,0,1});
        if(arm.tick)style=arm.style;
        suit_effect(profile,style==0?"ram":style==1?"mega":"dragon",hand,style==3?1.2f:1.f);
        int age=arm.tick-arm.start;
        if(arm.tick && age>=6 && age<=13){
          if(style==0)suit_effect(profile,"ring",glm::translate(hand,{.35f+.16f*(age-6),0,0}),1);
          if(arm.beam)suit_effect(profile,"beam",glm::scale(hand,{3.18f+std::max(0.f,4.82f-len),1,1}),1);
        }
      }
    }
    if(name=="signature" && t>=12 && t<=93 && (pose_frame>=0 || f.power)){
      for(float side:{-1.f,1.f})model_draw(*model,glm::translate(transform,{.91f+side*.97f,.54f+.19f*std::sin(t*.29f*side),-.54f}),&local);
      suit_effect(profile,"burst",glm::translate(transform,{1.45f,1.1f,.19f}),t>=86?1.49f:.55f);
    }
  }
  if(profile.id=="f75"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float angle,float scale){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),angle,{0,0,1}),scale);
    };
    glm::mat4 grip(1);
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int i=0;i<int(chain.size());++i){
      auto& n=model->nodes[i];
      chain[i]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(i)?local[i]:node_local(n));
      if(n.name=="near_hand")grip=glm::translate(chain[i],{.008f,-.072f,.024f});
    }
    if(name=="signature" && t>=12 && t<=96 && (pose_frame>=0 || f.power)){
      fx("spirit",{-.83f,.56f+.18f*std::sin(.08f*t),-.39f},0,.97f);
      if(t>=39)fx("rupture",{1.45f,0,-.44f},0,t>=71?1.76f:1.33f);
    }
    if(name=="special_down" && t>=42 && t<59)fx("rupture",{1.54f,0,-.35f},0,std::clamp(.44f+.15f*(t-42),.4f,1.6f));
    model_draw(*model,transform,&local);
    const char* part="blade";
    if(name=="special_down" || name=="aerial_down" || name=="heavy_down")part="axe";
    if(name=="special_side" || name=="heavy_forward" || name=="aerial_forward" || name=="aerial_back")part="lance";
    if(name=="special_neutral" || name=="focus" || name=="aerial_neutral")part="bow";
    if(name=="heavy_forward" && t>9)grip=glm::rotate(grip,f.slope*.31f,{0,0,1});
    bool whip=name=="special_up" || name=="aerial_up" || name=="tilt_down" || name=="heavy_up" || name=="taunt_down" || name=="signature" || name=="throw_forward" || name=="throw_back" || name=="rapid";
    bool visible=name!="grab" && name!="hold" && name!="held" && name!="pummel" && name!="jab_1" && name!="jab_2" && name!="throw_up";
    if(whip && t>=5 && (t<=34 || name=="signature" || name=="taunt_down")){
      auto start=glm::vec3(grip[3]);
      float extent=name=="signature"?2.31f:name=="special_up"?3.51f:1.93f;
      auto end=start+glm::vec3(grip[0])*extent;
      if(name=="special_up"){
        end={1.84f,3.68f,.22f};
        if(f.option==1 && f.action==Action::Special){
          auto delta=f.halo_target-f.p;
          end={delta.x*f.facing,delta.y,.13f};
        }
        if(f.power>0 && f.power<=int(s.fighters.size()) && t>=9){
          auto delta=s.fighters[f.power-1].p-f.p;
          end={delta.x*f.facing,delta.y+1,.21f};
        }
      }
      float amount=std::min(1.f,(t-4)*.2f);
      if(name=="special_up" && t>25)amount=std::max(.22f,(35-t)*.1f);
      glm::vec3 last=start;
      for(int n=1;n<=9;++n){
        float u=n/9.f;
        auto pos=glm::mix(start,end,amount*u);
        pos.y+=.14f*std::sin(3.14159f*u)*std::sin(.3f*t+4*u);
        auto step=pos-last;float a=std::atan2(step.y,step.x);
        fx("link",last,a,glm::length(step)*1.04f);last=pos;
      }
    }else if(visible)suit_effect(profile,part,transform*grip,1);
    if(name=="focus")fx("star",glm::vec3(grip[3]),0,.81f+.026f*f.charge);
    return;
  }
  if(profile.id=="f74"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float angle,float scale){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),angle,{0,0,1}),scale);
    };
    auto hot=[&](const char* joint){
      std::vector<glm::mat4> chain(model->nodes.size());
      for(int i=0;i<int(chain.size());++i){
        auto& n=model->nodes[i];
        chain[i]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(i)?local[i]:node_local(n));
        if(n.name==joint)return glm::vec3(chain[i][3]);
      }
      return glm::vec3(.91f,1.14f,0);
    };
    if(name=="geyser" && t>=15 && t<=39){
      for(int j=0;j<3;++j){
        float u=std::clamp((t-14-j*2)*.18f,0.f,1.f);
        if(u>0)fx("geyser",{.94f+1.36f*j,0,-.21f},-.06f*j,u*(1.15f-.16f*j));
      }
    }
    if(name=="wolf" && t>=9 && t<=38){
      fx("flare",hot("near_hand"),-.18f*t,t<28?.7f:1.8f);
      if(t>=27)fx("wolf",{1.34f,1.16f,-.28f},.07f,1.21f);
    }
    if(name=="special_side" && t>=9 && t<=27)fx("flare",hot("near_hand"),-.29f*t,.57f+(f.command==1?.28f:0));
    if(name=="crack" && t>=8 && t<=24)fx("arc",{.52f,.97f,-.25f},-.21f*(t-10),1.1f);
    if((name=="special_up" || name=="tackle_input") && t>=7 && t<=28)fx("arc",{0,.82f,-.26f},t*.42f,name=="special_up"?.92f:1.23f);
    if(name=="special_down" && t>=15 && t<=31)fx("flare",hot("near_hand"),.32f*t,.83f);
    if(name=="signature" && (pose_frame>=0 || t<=12 || f.power)){
      if(t>=11 && t<48)fx("geyser",{1.14f,0,-.28f},0,.95f+.39f*((t-11)/12));
      if(t>=43 && t<=55)fx("arc",{.78f,1.28f,-.23f},-.21f*t,1.25f);
      if(t>=59 && t<96){
        fx("flare",{1.21f,1.05f,-.31f},.21f*t,1.4f);
        fx("wolf",{1.57f,1.83f,-.49f},.15f,1.54f);
      }
    }
    model_draw(*model,transform,&local);return;
  }
  if(profile.id=="f73"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float angle,float scale){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),angle,{0,0,1}),scale);
    };
    if(name=="special_side" && t>=9 && t<40){
      fx("flash",{0,.95f,-.48f},.11f*std::sin(.6f*t),1.17f);
      for(int i=0;i<5;++i){
        float u=(t+5*i)%23/23.f;
        fx("feather",{.31f-2.31f*u,.63f+.87f*std::sin(4*u+i)+.35f,.21f},-3.4f*u,.92f-u*.42f);
      }
    }
    if(name=="signature" && t>=8 && t<=89 && (pose_frame>=0 || t<=12 || f.power)){
      for(int i=0;i<4;++i){
        float angle=.19f*(t-12)+i*1.571f;
        float span=t<12?1.74f:t>=77?2.1f:.6f+1.12f*std::abs(std::sin(.19635f*(t-12)));
        fx("helper",{1.45f+span*std::cos(angle),1.56f+.68f*span*std::sin(angle),.43f*std::sin(angle)},angle+.67f,.88f);
      }
      if(t>=68)fx("helper",{1.42f,.96f+(t-77)*.08f,.19f},.05f,2.32f);
      if(t>=76)fx("flash",{1.45f,1.51f,-.24f},1.4f,1.64f);
    }
    model_draw(*model,transform,&local);return;
  }
  if(profile.id=="f72"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float a=0,float scale=1){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),a,{0,0,1}),scale);
    };
    glm::mat4 blade(1);glm::vec3 hand{},off{};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int i=0;i<int(chain.size());++i){
      auto& n=model->nodes[i];
      chain[i]=(n.parent<0?glm::mat4(1):chain[n.parent])*(local.count(i)?local[i]:node_local(n));
      if(n.name=="near_hand"){blade=chain[i];hand=glm::vec3(blade[3]);}
      if(n.name=="far_hand")off=glm::vec3(chain[i][3]);
    }
    if(name=="signature" && (pose_frame>=0 || f.power) && t>=12 && t<97){
      for(float j:{-1.f,1.f}){
        auto echo=glm::translate(transform,{1.24f+1.53f*j,.56f+.37f*j,-.47f});
        model_draw(*model,echo,&local);
        suit_effect(profile,"blade",echo*blade,1);
      }
      fx("final",{1.25f,1.2f,-.51f},.1f,1.12f);
      if(t>=68)fx("arc",{1.42f,1.06f,.31f},t*.23f,1.41f);
    }
    model_draw(*model,transform,&local);
    if(name!="cast" && name!="heal" && name!="channel" && name!="special_neutral" && name!="metal")
      suit_effect(profile,"blade",transform*blade,1);
    fx("shield",off+glm::vec3(.05f,0,-.04f),0,.89f);
    if(name=="taunt_down")fx("slime",{.78f,.35f*std::abs(std::sin(.15f*t)),.13f});
    if(f.critical && name.find("heavy_")==0 && t>=15 && t<=26)fx("star",hand+glm::vec3(.46f,0,.15f),.15f*t,1.5f);
    if(name=="channel")fx("star",hand,.13f*t,.47f+t/66.f);
    if(name=="special_side" && t>=11 && t<38 && f.power>=0)fx("bolt",{1.32f,0,.09f},0,.76f+.21f*f.power);
    if(name=="special_up" && t>=8 && t<54 && f.power>=0)fx("wind",{0,-.51f,.1f},0,.78f+.23f*f.power);
    if(f.bounce || f.iron || name=="metal")fx("ward",{0,.87f,.12f},0,1.13f);
    if(f.oomph || f.psyche || f.haste)fx("star",{-.32f,1.57f,.14f},.06f*s.ticks,.72f);
    if(f.spell>=0 && t>=10 && t<=38 && (pose_frame>=0 || f.action==Action::Special)){
      int n=f.spell;
      if(n<=5)fx(n==5?"ice":"blast",{1.39f,0,.12f},0,n==1?1.48f:1);
      if(n==6 || n==10)fx("arc",hand,t*.18f);
      if(n>=7 && n<=9)fx("shadow",{1.44f,1,.21f},t*.31f,n==9?2.1f:1);
      if(n==12 || n==13)fx(n==12?"blast":"ward",{0,n==12?0.f:1.f,.12f},0,std::min(2.7f,.45f+.16f*(t-10)));
      if(n>=14 && n<=17)fx(n==17?"ward":"star",{.32f,1.46f,.14f},t*.21f);
      if(n==18)fx("heart",{0,1.96f,.21f});
      if(n==19)fx("wind",{0,-.26f,.15f});
      if(n==20)fx("star",{.31f,1.67f,.2f},t*.23f);
    }
    return;
  }
  if(profile.id=="f71"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float a=0,float scale=1){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),a,{0,0,1}),scale);
    };
    glm::vec3 hand{};
    std::vector<glm::mat4> chain(model->nodes.size());
    for(int i=0;i<int(chain.size());++i){
      auto& n=model->nodes[i];auto mat=local.count(i)?local[i]:node_local(n);
      chain[i]=(n.parent<0?glm::mat4(1):chain[n.parent])*mat;
      if(n.name=="near_hand")hand=glm::vec3(chain[i]*glm::vec4(.015f,-.046f,0,1));
    }
    if(f.spirit_ticks || name=="summon" || name=="wings" || name=="reflect"){
      float beat=std::sin(.15f*s.ticks);
      glm::vec3 pos(name=="wings"?-.15f:-.71f,.26f+.075f*beat,-.29f);
      if(f.action!=Action::Neutral && f.frame>=f.move.start && f.frame<f.move.start+f.move.active)pos.x+=.72f;
      fx("spirit",pos,beat*.05f);
      auto basis=glm::translate(transform,pos+glm::vec3(0,1.37f,0));
      for(float sign:{-1.f,1.f}){
        auto wing=glm::scale(basis,{sign,1,1});
        suit_effect(profile,"wing",glm::rotate(wing,(name=="wings"?.65f:.21f)*beat,{0,0,1}),name=="wings"?1.24f:.89f);
      }
    }
    if(name=="signature" && t>=12 && t<=110 && (pose_frame>=0 || f.power)){
      fx("rush",{1.28f,1.05f,-.54f},.07f*std::sin(.23f*t),1.29f);
      if(t>23 && t<96){
        for(float sign:{-1.f,1.f}){
          auto echoPose=glm::translate(transform,{1.26f+sign*2.14f*std::sin(.155f*t),.24f+.33f*sign*std::cos(.22f*t),-.22f});
          model_draw(*model,glm::scale(echoPose,{sign*.89f,.89f,.89f}),&local);
        }
        fx("slice",{1.38f,1.16f,.26f},t*.37f,1.3f);
      }
      if(t>=99)fx("flash",{1.37f,1.18f,.36f},.15f*t,2.35f);
    }
    model_draw(*model,transform,&local);
    if(name=="special_neutral" || name=="vault" || name=="twirl" || name=="dive"){
      float angle=name=="dive"?-1.57f:name=="twirl"?.32f*t:name=="vault"?-.66f:0;
      fx("card",hand,angle);
      glm::vec3 dir(std::cos(angle),std::sin(angle),0);
      if(t>=8 && t<(f.spirit_ticks?19:12))fx("flash",hand+.44f*dir,.52f*t,.72f);
    }
    if(name=="special_up" && t>=5 && t<32){
      glm::vec3 dest=f.power==1?glm::vec3(f.halo_target,.24f):glm::vec3(1.83f,2.85f,.24f);
      auto diff=dest-hand;
      float u=std::clamp(std::min((t-4)/5.f,(32-t)/9.f),0.f,1.f);diff*=u;
      auto line=glm::rotate(glm::translate(transform,hand),std::atan2(diff.y,diff.x),{0,0,1});
      suit_effect(profile,"line",glm::scale(line,{glm::length(glm::vec2(diff)),1,1}),1);
      fx("star",hand+diff);
    }
    if(name=="throw_down" && t>=16 && t<33){
      fx("curse",{.87f,.01f,-.17f},.01f*t,1.12f);
      fx("star",{.88f,.29f,.29f},.21f*t,.93f);
    }
    if(name=="special_down" || name=="counter" || name=="reflect")fx("ward",{.56f,1.03f,.21f},t*.11f,name=="special_down"?.72f:1.29f);
    if((name.find("jab_")==0 || name=="tilt_forward" || name=="tilt_up" || name.find("heavy_")==0 || name=="aerial_neutral" || name=="aerial_back" || name=="aerial_down") && t>=3 && t<=26)
      fx("slice",hand,t*.18f,name.find("heavy_")==0?1.27f:.84f);
    return;
  }
  if(profile.id=="f70"){
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float a=0,float scale=1){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),a,{0,0,1}),scale);
    };
    float length=0;
    if(name=="special_down" && t>=10 && t<27){
      float u=std::clamp(std::min((t-9)/4.f,(27-t)/8.f),0.f,1.f);
      length=u*std::max(0.f,(pose_frame>=0?4.15f:f.move.reach)-.98f);
    }
    std::vector<glm::mat4> chain(model->nodes.size());
    glm::vec3 center{};
    for(int i=0;i<int(chain.size());++i){
      auto& n=model->nodes[i];
      auto parent=n.parent<0?glm::mat4(1):chain[n.parent];
      glm::mat4 mat=local.count(i)?local[i]:node_local(n);
      if(n.name=="head" && length>0){
        auto base=glm::vec3(parent*mat*glm::vec4(0,0,0,1));
        suit_effect(profile,"vine",glm::scale(glm::translate(transform,base),{length+.04f,1,1}),1);
        mat=glm::inverse(parent)*glm::translate(glm::mat4(1),{length,0,0})*parent*mat;local[i]=mat;
      }
      chain[i]=parent*mat;
      if(n.name=="head")center=glm::vec3(chain[i]*glm::vec4(.05f,.27f,0,1));
    }
    model_draw(*model,transform,&local);
    if(name=="aerial_back" && t>=7 && t<=18)fx("flame",center+glm::vec3(-.22f,0,.12f),3.14159f);
    if(name=="heavy_forward" && t>=9 && t<27)fx("thorns",center);
    if(name=="inhale" || f.stored_light)fx("cloud",{-.27f,.44f,.17f},.04f*t,.26f);
    if(name=="signature" && (pose_frame>=0 || f.power) && t>=12 && t<=106){
      float y=.16f+cage_height(t-12);
      auto giant=glm::scale(glm::translate(transform,{1.53f,t<=52?y-.16f:0.f,-.71f}),glm::vec3(1.79f));
      model_draw(*model,giant,&local);
      for(float x:{.48f,2.58f}){
        fx("cage",{x,y,.08f},0,.95f);
        if(t>=70 && t<=79)fx("fire",{x,y,.19f},0,.86f);
      }
    }
    return;
  }
  if(profile.id=="f69"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,glm::vec3 pos,float a=0,float scale=1){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),a,{0,0,1}),scale);
    };
    if(f.revenge_ticks || name=="bank"){
      fx("aura",{0,.69f,0},0,.94f+.08f*std::sin(t*.38f));
    }
    if(name=="special_neutral" && t>=5 && t<=75)
      suit_effect(profile,"spin",glm::rotate(transform,t*.37f,{0,1,0}),1);
    if((name=="special_side" || name=="drop" || name=="clothesline" || name=="clash") && (pose_frame>=0 || f.power) && t>=13 && t<=54)
      suit_effect(profile,"ropes",glm::rotate(glm::translate(transform,{-2.62f,0,-.24f}),.89f,{0,1,0}),1+.055f*std::sin(.35f*t));
    if(name=="special_up" && t>=11)fx("trail",{0,.91f,-.06f},t<36?0:2.7f);
    if(name=="impact" && (pose_frame>=0 || f.frame-f.slope<14))fx("burst",{0,.19f,.1f});
    if(name=="signature" && (pose_frame>=0 || f.power) && t>=12 && t<=112){
      fx("ring",{.65f,0,-.1f});
      if(t>=98)fx("burst",{1.06f,.2f,.31f},0,1.21f);
    }
    return;
  }
  if(profile.id=="f68"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    glm::vec3 palm{},other{};
    std::vector<glm::mat4> world(model->nodes.size());
    for(int i=0;i<int(world.size());++i){
      const auto& n=model->nodes[i];auto found=local.find(i);
      world[i]=(n.parent<0?transform:world[n.parent])*(found==local.end()?node_local(n):found->second);
      if(n.name=="near_hand" || n.name=="far_hand"){
        auto pt=glm::vec3(glm::inverse(transform)*world[i]*glm::vec4(.015f,-.036f,0,1));
        if(n.name=="near_hand")palm=pt;else other=pt;
      }
    }
    auto fx=[&](const char* part,glm::vec3 pos,float a=0,float scale=1){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,pos),a,{0,0,1}),scale);
    };
    if(name.find("jab_")==0)fx("hammer",palm,-.25f-1.27f*std::min(t/4.f,1.f));
    if(name=="dash_attack" && t<8)fx("pot",palm);
    if(name=="tilt_forward")fx("parasol",palm,-1.39f);
    if(name=="tilt_up")fx("broom",palm,.48f-.055f*t);
    if(name=="tilt_down")fx("weed",{.8f,t<8?.01f:.04f*(t-8),.21f},t<8?0:.17f*t);
    if(name=="aerial_neutral"){fx("pom",palm);fx("pom",other);}
    if(name=="aerial_forward" || name=="aerial_back")fx("sling",palm,name=="aerial_back"?.5f:-.5f);
    if(name=="aerial_up" || name=="aerial_down")fx("turnip",palm,name=="aerial_up"?0:3.14f);
    if(name=="heavy_forward"){
      fx("cracker",palm,-1.37f);
      if(t>=17 && t<28)fx("puff",{1.11f,.86f,.31f},.23f*t);
    }
    if(name=="heavy_up" && t>=14 && t<39)fx("sign",{.61f,std::min(.23f,.12f*(t-17)),.26f});
    if(name=="heavy_down"){
      fx("bucket",palm,t<22?-1.3f:1.35f);
      if(t>=17 && t<29)fx("water",{t<22?1.f:-1.f,.18f,.25f},t<22?0:3.14f);
    }
    if(name=="grab" || name=="hold" || name=="pummel" || name.find("throw_")==0){
      glm::vec3 point(.79f,.88f,.36f);
      if(f.caught>=0){auto delta=s.fighters[f.caught].p-f.p;point={delta.x*f.facing,delta.y+.81f,.34f};}
      else if(name=="throw_back")point={-.77f,.81f,.34f};
      else if(name=="throw_up")point={.55f,2.1f,.34f};
      else if(name=="throw_down")point={.8f,.57f,.34f};
      auto offset=point-palm;
      float turn=std::atan2(offset.y,offset.x)-.345f;
      float stretch=std::clamp(glm::length(glm::vec2(offset))/.83f,.62f,2.2f);
      auto basis=glm::rotate(glm::translate(transform,point),turn,{0,0,1});
      suit_effect(profile,"net",basis,name=="pummel"?.83f:1);
      suit_effect(profile,"netshaft",glm::scale(basis,{stretch,stretch,1}),1);
    }
    if(name=="special_neutral" || name=="release" || f.stored_light)fx("pocket",{.32f,.61f,.31f},t*.16f,.7f);
    if(name=="special_side" || name=="reel"){
      fx("rod",palm,-.78f);
      auto end=palm+glm::vec3(.62f,.64f,0);
      auto lure=pose_frame>=0?glm::vec3(name=="reel"?1.6f:3.3f,.67f,.25f):glm::vec3(f.halo_target,.26f);
      if(t>=11){
        auto delta=lure-end;
        auto basis=glm::rotate(glm::translate(transform,end),std::atan2(delta.y,delta.x),{0,0,1});
        suit_effect(profile,"thread",glm::scale(basis,{glm::length(glm::vec2(delta)),1,1}),1);
        fx("float",lure);
      }
    }
    if(name=="special_up" && t<89 && (pose_frame>=0 || f.power)){
      fx("seat",{0,-.04f,0});
      if(pose_frame>=0 || !(f.option&1))fx("red",{-.42f,1.9f,.08f},.07f*std::sin(.17f*t));
      if(pose_frame>=0 || !(f.option&2))fx("blue",{.42f,1.99f,-.06f},-.08f*std::sin(.17f*t));
    }
    if(name=="special_down" && t<15)fx("lloid",palm,0,.66f);
    if(name=="signature" && (pose_frame>=0 || f.power) && t>=12 && t<=94){
      fx("hall",{1.58f,0,-.17f},0,std::min(1.f,.28f+.019f*(t-12)));
      if(t>30 && t<80)fx("hammer",{2.28f,1.46f,.21f},std::sin(.45f*t),1.55f);
      if(t>=81)fx("puff",{1.62f,1.08f,.42f},.4f*t,2.26f);
    }
    return;
  }
  if(profile.id=="f67"){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    std::vector<glm::mat4> world(model->nodes.size());
    for(int i=0;i<int(world.size());++i){
      const auto& n=model->nodes[i];auto found=local.find(i);
      world[i]=(n.parent<0?transform:world[n.parent])*(found==local.end()?node_local(n):found->second);
      if(n.name=="head" && !f.ejected && !(name=="special_side" && t>=15 && t<46))
        suit_effect(profile,"crown",glm::translate(world[i],{-.025f,.44f,0}),1);
      if(n.name=="near_hand" && (name=="heavy_forward" || name=="punch_high" || name=="punch_low"))
        suit_effect(profile,"glove",glm::translate(world[i],{0,-.16f,0}),1);
      if(n.name=="chest" && (f.halo_target.x>=6 || name=="crack"))
        suit_effect(profile,"cracks",world[i],1.f);
    }
    auto fx=[&](const char* part,float x,float y,float z,float a,float size){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,{x,y,z}),a,{0,0,1}),size);
    };
    if((name=="special_neutral" || name=="inhale") && t>4 && t<=68){
      fx("horn",.77f,1.13f,.45f,-.08f,1);
      if(name=="inhale" && t>=18)for(int j=0;j<3;++j)fx("gust",1.47f+std::fmod(.051f*(85-t)+j*.48f,1.53f),1.1f,.28f,.05f,.68f+j*.17f);
    }
    if(name=="special_up" && t<73){
      fx("pack",-.49f,1.44f,.1f,0,1);
      suit_effect(profile,"rotor",glm::rotate(glm::translate(transform,{-.48f,2.47f,.1f}),t*.69f,{0,1,0}),1);
    }
    if(name=="retaliate" || (name=="special_down" && f.charge))fx("burst",.91f,1.17f,.41f,.12f*t,1.13f);
    if(name=="signature" && t>=24 && t<89 && (pose_frame>=0 || f.power)){
      fx("island",1.69f,.09f,-.38f,0,1.08f);
      if(t>=43)fx("beam",.56f,1.37f,.28f,-.22f,1);
      if(t>=49)fx("burst",1.81f,.74f,.39f,t*.09f,t<73?.85f:1.6f);
    }
    return;
  }
  if(profile.relic()){
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    glm::vec3 palm{},other{};
    std::vector<glm::mat4> world(model->nodes.size());
    for(int i=0;i<int(world.size());++i){
      const auto& n=model->nodes[i];auto found=local.find(i);
      world[i]=(n.parent<0?transform:world[n.parent])*(found==local.end()?node_local(n):found->second);
      if(n.name=="near_hand" || n.name=="far_hand"){
        auto pt=glm::vec3(glm::inverse(transform)*world[i]*glm::vec4(.035f,-.087f,0,1));
        if(n.name=="near_hand")palm=pt;else other=pt;
      }
    }
    auto fx=[&](const char* part,glm::vec3 at,float a,float scale){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,at),a,{0,0,1}),scale);
    };
    bool richter=profile.id=="f66e";
    bool upright=name=="throw_up" || name=="heavy_up" || name=="tilt_up" || name=="aerial_up" || (!richter && name=="taunt_up");
    bool back=name=="aerial_back" || (name=="heavy_down" && t>18);
    bool round=name=="aerial_neutral" || name=="dash_attack";
    bool rush=name=="jab_3";
    bool stretch=name=="taunt_forward";
    bool loose=name=="chain_hold";
    bool crack=!richter && name=="taunt_down";
    bool wide=upright || back || round || rush || loose || stretch || crack || name=="heavy_forward" ||
       name=="heavy_down" || name=="tilt_forward" || name=="aerial_forward";
    float angle=upright?1.52f:back?3.14f:round?t*.41f:rush?.45f*std::sin(.93f*t):crack?-.56f:-.05f;
    if(loose)angle=pose_frame>=0?.67f:std::atan2(float(f.option),float(f.slope*f.facing));
    int peak=name.find("heavy_")==0?17:name.find("aerial_")==0?10:8;
    float length=name.find("heavy_")==0?3.23f:rush || loose?2.1f:round?1.49f:2.87f;
    float open=wide?std::clamp(1.52f-std::abs(t-peak)*.15f,0.f,1.f):0;
    if(round || loose || rush || stretch || (wide && name.find("taunt_")==0))open=1;
    glm::vec3 tip=glm::mix(palm+glm::vec3(-.25f,-.27f,.04f),
      glm::vec3(length*std::cos(angle),.95f+length*std::sin(angle),.37f),open);
    if(name=="throw_up")tip={.44f,2.1f,.33f};
    if(crack)tip.y=.12f;
    if(stretch){palm.z+=.16f;tip=other;tip.z+=.16f;}
    glm::vec3 prev=palm;
    int links=wide?15:7;
    for(int k=1;k<=links;++k){
      float u=k/float(links);
      auto pos=glm::mix(palm,tip,u);
      pos.y-=std::sin(u*3.14159f)*(.38f-.34f*open);
      pos.z+=std::sin(u*3.14159f)*(.13f+.05f*std::sin(.3f*t));
      if(loose || rush)pos.y+=.12f*std::sin(t*.9f-7*u);
      auto delta=pos-prev;
      float yaw=-std::atan2(delta.z,delta.x);
      auto joint=glm::rotate(glm::translate(transform,prev),yaw,{0,1,0});
      joint=glm::rotate(joint,std::atan2(delta.y,glm::length(glm::vec2(delta.x,delta.z))),{0,0,1});
      joint=glm::rotate(joint,(k%2)*1.57f,{1,0,0});
      suit_effect(profile,"link",glm::scale(joint,{glm::length(delta)*5.8f,1,1}),1);
      prev=pos;
    }
    fx("tip",prev,t*.12f,wide?1:.78f);
    if(name=="special_neutral" && t<=16)fx("axe",palm,.15f*t,.86f);
    if(name=="special_side" && t<=13)fx("cross",palm,.17f*t,.78f);
    if(name=="special_down" && t<=14)fx("flask",palm,-.43f,1);
    if(name=="signature" && t>=11 && t<81 && (pose_frame>=0 || f.power)){
      fx("coffin",{1.5f,1.04f,-.33f},0,1);
      if(t>=24)for(int k=-1;k<=1;++k)fx("cross",{1.5f+.8f*k,1.25f+.58f*std::sin(t*.18f+k),.51f},t*.15f,1.43f);
      if(t>=57)fx("fire",{1.5f,.02f,.29f},0,1.62f);
    }
    return;
  }
  if(profile.id=="f65"){
    model_draw(*model,transform,&local);
    const int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,float x,float y,float z,float angle,float size){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,{x,y,z}),angle,{0,0,1}),size);
    };
    if(name=="windup" || (name=="special_neutral" && t>=9 && t<=42))
      fx("plasma",.78f,1.36f,.08f,t*.2f,name=="windup"?.55f+f.charge*.011f:.54f);
    if(name=="heavy_forward" && t>=15 && t<25)fx("flare",1.28f,1.14f,.2f,.42f*t,1.4f);
    if(name=="special_down" && t>=21 && t<=31)fx("flare",2.34f,.85f,.28f,.35f*t,.52f);
    if(name=="signature" && t>=12 && t<84 && (pose_frame>=0 || f.power)){
      fx("gunship",1.72f,2.12f+std::min(0.f,(67-t)*.1f),-.46f,.012f*(t-31),1.28f);
      if(t>=36 && t<=71)fx("stream",.64f,1.48f,.18f,.07f,.78f);
      if(t>=38)fx("flare",1.64f,1.48f,.02f,.14f*t,t<68?.8f:1.64f);
    }
    return;
  }
  if(profile.id=="f64"){
    const int t=pose_frame>=0?pose_frame:f.frame;
    const int ink=f.uses[0];
    auto fx=[&](const char* part,float x,float y,float z,float angle,float size){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,{x,y,z}),angle,{0,0,1}),size);
    };
    bool squid=name=="refill" || (name=="special_up" && t<67) || (name=="dash_attack" && t<7) ||
       name=="run" || name=="roll" || (name=="throw_up" && t>=9 && t<26) || (name=="throw_back" && t>=8 && t<=23);
    if(squid){
      float lift=name=="throw_up"?.59f:name=="special_up"?.72f:.39f;
      float angle=name=="special_up"?.27f*std::sin(t*.42f):name=="refill" || name=="throw_up"?.12f*std::sin(.26f*t):-.97f;
      auto form=glm::translate(transform,{0,lift,0});
      form=glm::rotate(form,angle,{0,0,1});
      form=glm::rotate(form,-1.18f,{0,1,0});
      suit_effect(profile,"squid",form,1.12f);
      if(name=="refill" || f.grounded)fx("pool",0,.06f,.14f,0,.96f);
    }else{
      model_draw(*model,transform,&local);
      std::vector<glm::mat4> joint(model->nodes.size());
      for(int i=0;i<int(joint.size());++i){
        const auto& n=model->nodes[i];auto a=local.find(i);
        auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
        if(n.name=="chest"){
          auto tank=glm::translate(at,{-.27f,.06f,0});
          suit_effect(profile,"tank",tank,1);
          suit_effect(profile,"fill",glm::scale(tank,{1,ink/100.f,1}),1);
        }
        if(n.name=="near_hand"){
          const char* part=name=="heavy_forward"?"brush":name=="heavy_down"?"bucket":name=="heavy_up"?"blaster":
            name=="special_side"?"roller":name=="windup" || (name=="special_down" && t<13)?"bomb":"sprayer";
          suit_effect(profile,part,at,1);
          if((name=="taunt_forward" || name=="jab_4" || (name=="throw_forward" && f.levin)) && t>=5)
            suit_effect(profile,"drop",glm::translate(at,{0,.78f+.15f*std::sin(.6f*t),0}),.88f);
        }
      }
      if(name=="special_side" && f.levin)fx("pool",.28f,.04f,0,0,1.1f);
      if(f.levin && name.find("heavy_")==0 && t>=16 && t<32)
        fx("bloom",name=="heavy_up"?0:name=="heavy_down" && t>=27?-1.23f:1.25f,name=="heavy_up"?1.66f:.48f,.33f,.24f*t,.76f);
    }
    if(name=="refill" || ink<100)fx("gauge",0,1.63f,.3f,0,ink/100.f);
    if(name=="signature" && t>=9 && t<119){
      fx("wail",.72f,.86f,.3f,0,1);
      if(t>=15)fx("stream",1.31f,.88f,-.45f,0,1+.044f*std::sin(t*.62f));
    }
    return;
  }
  if(profile.id=="f63"){
    model_draw(*model,transform,&local);
    const int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* part,float x,float y,float z,float a,float size){
      suit_effect(profile,part,glm::rotate(glm::translate(transform,{x,y,z}),a,{0,0,1}),size);
    };
    std::vector<glm::mat4> joint(model->nodes.size());
    for(int i=0;i<int(joint.size());++i){
      const auto& n=model->nodes[i];auto a=local.find(i);
      auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      bool foot=n.name=="near_foot" || n.name=="far_foot";
      if(foot || n.name=="near_hand" || n.name=="far_hand"){
        if(foot)at=glm::rotate(at,glm::pi<float>(),{0,1,0});
        else at=glm::rotate(at,-glm::half_pi<float>(),{0,0,1});
        suit_effect(profile,"charm",at,foot?.83f:1.f);
        if((foot && (name=="spin_hold" || name=="moon_hold")) || (!foot && (name=="special_neutral" || name=="jab_4")))
          suit_effect(profile,"spark",glm::translate(at,{.33f,0,0}),.59f+.2f*std::sin(.9f*t));
      }
    }
    if(f.flutter_left || name=="special_up" || name=="jump" || name=="time_stop" || name=="win"){
      for(float dir:{-1.f,1.f}){
        auto wing=glm::translate(transform,{-.14f,1.29f,.11f*dir});
        wing=glm::rotate(wing,dir*(.81f+.47f*std::sin((f.flutter_left?f.flutter_left:t)*.47f)),{0,1,0});
        suit_effect(profile,"wing",wing,1);
      }
    }
    if(name=="special_down" || name=="time_stop" || name=="climax_start" || f.art_time || name=="signature"){
      fx("dial",.1f,1.17f,-.56f,.014f*s.ticks,1.12f);
      fx("needle",.1f,1.17f,-.49f,-.045f*s.ticks,.9f);
    }
    if(f.art_time || name=="signature"){
      int count=f.art_time?int(f.halo_target.x*.8f):f.power;
      for(int j=0;j<std::min(8,count);++j)fx("spark",-.65f+.19f*j,2.35f,.12f,.1f*t,.38f);
    }
    if(name.find("heavy_")==0 && t>=10 && t<36){
      float scale=std::min({1.f,(t-9)/8.f,(36-t)/7.f});
      if(name=="heavy_forward")fx("fist",-.25f,1.19f,-.24f,0,scale);
      if(name=="heavy_up")fx("fist",.32f,.07f,-.24f,1.54f,scale);
      if(name=="heavy_down")fx("heel",1.14f,1.7f+.03f*std::abs(t-25),-.16f,.13f,scale);
    }
    if(name=="signature" && t>=7 && t<78){
      fx("maw",1.55f,1.91f,-.37f,.12f*std::sin(.34f*t),1.11f);
      fx("jaw",1.75f,1.81f,-.27f,.25f+.28f*std::cos(.63f*t),1.09f);
      if(t>49 && f.power>=8)fx("spark",1.28f,1.63f,.35f,t*.2f,2.6f);
    }
    return;
  }
  if(profile.id=="f62"){
    int t=pose_frame>=0?pose_frame:f.frame;
    bool dragon=(name=="signature" && t>=11 && t<86) || (name=="throw_up" && t>=9 && t<25) ||
        (name=="throw_down" && t>=12 && t<30) || name=="surge";
    bool wing=name=="special_up" || name=="aerial_back" || dragon;
    auto fx=[&](const char* tag,float x,float y,float z,float angle,float size){
      suit_effect(profile,tag,glm::rotate(glm::translate(transform,{x,y,z}),angle,{0,0,1}),size);
    };
    if(dragon){
      const auto kit=profile.preview_dir.empty()?asset_root+"props/":profile.preview_dir+"kit/";
      if(const auto* form=load_glb(kit+"f62_dragon.glb",Json::object())){
        auto body=glm::rotate(glm::translate(transform,{0,1.13f+.06f*std::sin(t*.23f),0}),
            name=="throw_down"?-.34f:.10f*std::sin(t*.2f),{0,0,1});
        std::map<int,glm::mat4> articulation;
        for(int n=0;n<int(form->nodes.size());++n){
          const auto& node=form->nodes[n];const auto& part=node.name;
          float turn=0;glm::vec3 axis{};
          if(part=="lower"){
            axis={.74f,.42f,0};turn=.17f+.14f*std::cos(t*.35f);
          }else if(part.find("leg")==0 || part.find("plate")==0){
            bool fore=part.back()=='1';
            axis={fore?.22f:-.43f,-.09f,0};
            float phase=(part.find('-')==std::string::npos?1.f:-1.f)*(fore?1.f:-1.f);
            turn=phase*.28f*std::sin(t*.21f)+(name=="throw_down" && fore?.65f:0.f);
          }else continue;
          auto pivot=glm::translate(glm::mat4(1),axis);
          articulation[n]=glm::translate(glm::rotate(pivot,turn,{0,0,1}),-axis)*node_local(node);
        }
        model_draw(*form,body,&articulation);
      }
      if(name=="signature" || name=="surge"){
        for(int k=-1;k<=1;++k)fx("pillar",1.37f*k+.33f,.08f,-.36f,.1f*k,.88f+.22f*std::sin(t*.28f+2*k));
        if(name=="signature" && t>=63)fx("roar",1.36f,1.6f,.34f,t*.18f,1.45f);
      }
    }else{
      model_draw(*model,transform,&local);
      std::vector<glm::mat4> joint(model->nodes.size());
      for(int i=0;i<int(joint.size());++i){
        const auto& n=model->nodes[i];auto a=local.find(i);
        auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
        if(n.name=="near_hand"){
          if(name=="bite" || name=="special_neutral" || name=="windup"){
            float open=name=="bite"?.075f:.43f;
            for(int side:{-1,1})suit_effect(profile,"jaw",glm::rotate(at,side*open,{0,0,1}),1);
            if(name=="windup")suit_effect(profile,"orb",glm::translate(at,{0,.67f,0}),.45f+.55f*f.charge/48);
          }else if(name=="heavy_forward" || name=="heavy_up" || name=="jab_1" || name=="jab_4" || name=="special_side" || name=="throw_forward" || name=="throw_back")
            suit_effect(profile,"fang",at,name=="heavy_forward"?1.16f:name=="jab_4"?.73f+.17f*std::sin(t*1.9f):.91f);
          else suit_effect(profile,"yato",at,1);
        }
        if(n.name=="far_hand" && (name=="heavy_up" || name=="aerial_neutral"))suit_effect(profile,"fang",at,.78f);
        if(n.name=="near_foot" && (name=="aerial_down" || name=="heavy_down"))
          suit_effect(profile,"fang",glm::rotate(at,name=="aerial_down"?3.14f:1.49f,{0,0,1}),.76f);
      }
      if(name=="special_down")fx("roar",0,1.0f,-.21f,t*.08f,.68f);
    }
    if(wing)for(int j:{-1,1}){
      auto base=glm::translate(transform,{-.18f,1.24f,.16f*j});
      base=glm::rotate(base,j*(.48f+.39f*std::sin(.31f*t)),{0,1,0});
      base=glm::rotate(base,j*.12f+.22f*std::sin(.32f*t),{0,0,1});
      suit_effect(profile,"wing",base,dragon?1.18f:.9f);
    }
    return;
  }
  if(profile.id=="f61"){
    model_draw(*model,transform,&local);
    const int t=pose_frame>=0?pose_frame:f.frame;
    const bool enhanced=name.find("limit_")==0;
    std::vector<glm::mat4> joint(model->nodes.size());
    for(int i=0;i<int(joint.size());++i){
      const auto& n=model->nodes[i];auto a=local.find(i);
      auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      if(n.name=="near_hand"){
        suit_effect(profile,"blade",at,1);
        if(enhanced || f.art_time || name=="signature" || name=="plunge" ||
            ((name.find("aerial_")==0 || name.find("heavy_")==0 || name.find("special_")==0) && t>6 && t<32 && name!="special_down"))
          suit_effect(profile,"trail",at,1);
      }
    }
    auto fx=[&](const char* tag,float x,float y,float angle,float scale){
      suit_effect(profile,tag,glm::rotate(glm::translate(transform,{x,y,.38f}),angle,{0,0,1}),scale);
    };
    if(f.art_time || enhanced || name=="special_down"){
      fx("aura",0,.88f,0,.93f+.08f*std::sin(.31f*s.ticks));
    }
    if(f.halo_target.x>0 && !winner)
      fx("gauge",0,2.15f,0,f.halo_target.x/100);
    if((name=="special_side" || name=="limit_side" || name.find("cross_")==0) && t>=9 && t<44){
      fx("cut",.85f,1.01f,.13f,1);
      if(t>=18 && name!="cross_one")fx("cut",1.02f,1.15f,1.64f,1);
      if(t>=27 && name.find("cross_")!=0)fx("cut",1.18f,.93f,-.92f,1.16f);
    }
    if(name=="limit_down" && t>=6 && t<=23)fx("burst",.09f,1.04f,t*.29f,1.42f);
    if(name=="signature" && t>=10 && t<=89){
      fx("cut",.91f,1.03f,t*.39f,1.42f);
      if(t>=77)fx("burst",.91f,.86f,t*.12f,1.72f);
    }
    return;
  }
  if(profile.id=="f57") {
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    std::vector<glm::mat4> joint(model->nodes.size());
    auto fx=[&](const char* tag,float x,float y,float size=1.f){
      suit_effect(profile,tag,glm::translate(transform,{x,y,.18f}),size);
    };
    for(int i=0;i<int(joint.size());++i) {
      const auto& n=model->nodes[i];auto a=local.find(i);
      auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      if(n.name!="near_hand")continue;
      suit_effect(profile,"blade",at,1);
      if(name.find("aerial_")==0 || name.find("heavy_")==0 || name.find("tilt_")==0 ||
         name=="signature" || name=="taunt_down" || name=="special_side" || name=="special_up")
        suit_effect(profile,"light",at,.85f+.09f*std::sin(t*.32f));
    }
    if(name=="special_neutral" || f.art>=0) {
      int index=pose_frame>=0?std::clamp(f.option,0,4):name=="special_neutral" && t<10?f.slope:f.art>=0?f.art:f.slope;
      fx(("art"+std::to_string(index)).c_str(),0,2.13f,name=="special_neutral"?1:.58f);
    }
    if(name=="special_down")fx("vision",.24f,.85f);
    if(name=="special_up")fx("sweep",.28f,1.14f);
    if(name=="signature" && t>=11 && t<76) {
      for(int side:{-1,1}){
        auto ally=glm::translate(transform,{1.07f+side*(1.46f+.26f*std::cos(t*.4f)),.06f*std::sin(t*.5f),-.34f});
        if(side>0)ally=glm::rotate(ally,3.14159f,{0,1,0});
        ally=glm::rotate(ally,.18f*std::sin(t*.47f+side),{0,0,1});
        suit_effect(profile,side>0?"echo":"star",ally,1);
        auto arm=glm::translate(ally,{.26f,1.18f,.19f});
        suit_effect(profile,"light",glm::rotate(arm,-1.49f+.83f*std::sin(t*.56f+side),{0,0,1}),.81f);
      }
    }
    return;
  }
  if(profile.id=="f56") {
    model_draw(*model,transform,&local);
    int t=pose_frame>=0?pose_frame:f.frame;
    bool combo=name=="signature";
    bool powered=combo || ((!pose_clip.empty()?f.uses[0]>0:f.levin) && (name.find("aerial_")==0 || name.find("heavy_")==0));
    std::vector<glm::mat4> joint(model->nodes.size());
    for(int i=0;i<int(joint.size());++i) {
      const auto& n=model->nodes[i];auto a=local.find(i);
      auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      if(n.name=="near_hand"){
        if(name=="taunt_forward")at[3].y+=.58f*std::sin(t*.052f);
        if(name=="heavy_up" && powered)at=glm::rotate(at,t*.33f,{0,0,1});
        suit_effect(profile,powered?"levin":"bronze",at,1);
      }
      if(n.name=="far_hand")suit_effect(profile,"tome",at,1);
    }
    auto fx=[&](const char* key,float x,float y,float size=1.f){
      suit_effect(profile,key,glm::translate(transform,{x,y,.17f}),size);
    };

    if(name=="special_neutral" && t<=12)fx("volt",.86f,1.04f,.44f+.018f*f.charge);
    if(name=="special_neutral" && f.charge==48 && t>=12 && t<=34)fx("thoron",.64f,1);
    if(name=="special_up" || name=="jab_4")fx("gust",name=="jab_4"?.91f:0,name=="jab_4"?.89f:.19f);
    if(name=="special_down" || name=="taunt_down") {
      fx("drain",.45f+.38f*std::cos(t*.22f),.95f+.36f*std::sin(t*.22f));
      fx("drain",.45f-.38f*std::cos(t*.22f),.95f-.36f*std::sin(t*.22f));
    }
    if(name=="jab_3")fx("fire",.96f,.91f,.64f);
    if(combo && t>=12 && t<=91) {
      const auto partner_dir=dir+"partner/";
      auto ally=load_glb(partner_dir+"model.glb",Json::object());
      const auto& moves=motion(partner_dir+"f25e_actions.json");
      auto c=moves.find(t>=68?"heavy_forward":"tilt_forward");
      if(ally && c!=moves.end() && !c->second.keys.empty()) {
        const auto& frames=c->second.keys;
        const auto& key=frames[std::min(int(frames.size()-1),t>=68?t-66:4+(t-12)%11)];
        auto tr=glm::translate(transform,{1.94f+.31f*std::sin(t*.39f),0,-.24f});
        tr=glm::rotate(tr,3.14159f,{0,1,0});
        std::map<int,glm::mat4> loc;
        std::vector<glm::mat4> joints(ally->nodes.size());
        for(int k=0;k<int(ally->nodes.size());++k){
          const auto& n=ally->nodes[k];
          auto j=pose(key,n.name);
          loc[k]=node_local(n)*glm::translate(glm::mat4(1),j.t)*glm::mat4_cast(j.r);
          joints[k]=(n.parent<0?tr:joints[n.parent])*loc[k];
          if(n.name=="near_hand")suit_effect(profile,"partner",glm::rotate(joints[k],-2.35f,{0,0,1}),1.f);
        }
        model_draw(*ally,tr,&loc);
      }
      fx("volt",1.04f,1,.66f+.18f*std::sin(t));
    }
    return;
  }
  if(profile.id=="f55") {
    int t=pose_frame>=0?pose_frame:f.frame;
    auto fx=[&](const char* key,float x,float y,float size=1.f){
      suit_effect(profile,key,glm::translate(transform,{x,y,.07f}),size);
    };
    if(name=="heavy_forward" && t>=13 && t<30)fx("scarlet",1.24f,.81f);
    if(name=="heavy_up" && t>=16 && t<30)fx("sky",0,1.52f);
    if(name=="heavy_down" && t>=14 && t<30){fx("rose",1.02f,.38f);fx("citrus",-1.02f,.38f);}
    if(name=="special_neutral" && t<10)fx(("fruit"+std::to_string(std::min(7,f.charge/8))).c_str(),0,1.63f,1.14f);
    if(name=="taunt_up")fx(("retro"+std::to_string((t/9)%4)).c_str(),0,1.63f);
    if(name=="special_side" && t<31) {
      for(int k=std::max(0,t-12);k<=Fighter::pellet_step;++k) {
        if(k!=Fighter::pellet_step && k%3)continue;
        auto pt=pose_clip.empty()?f.halo_target+f.trail[k]-f.p:glm::vec2(.14f*(k+1),.13f*std::sin(k*.18f));
        fx("dot",pt.x*f.facing,.67f+pt.y,k==Fighter::pellet_step?2.2f:1.f);
      }
    }
    if(name=="grab" && t>=4 && t<16)fx("grip",.79f,.73f);
    const bool giant=name=="signature" && t>=15 && t<80;
    if(giant || name=="taunt_forward" || (name=="dash_attack" && t>=6 && t<25) ||
       (name=="tilt_down" && t>=6 && t<=14) || (name=="special_side" && t>=12 && t<32) ||
       (name=="throw_down" && t>=10 && t<27) || name=="aerial_neutral") {
      auto at=glm::translate(transform,{0,giant?1.13f:name=="tilt_down"?.43f:.65f,0});
      if(giant && t>=47) at=glm::rotate(at,3.14159f,{0,1,0});
      if(name=="aerial_neutral")at=glm::rotate(at,-.27f*t,{0,0,1});
      float mouth=.23f+.23f*std::sin(t*.79f);
      for(int dir:{-1,1}) {
        std::string part=giant && t>=47?"red":"gold";
        part+=dir==1?"top":"bottom";
        suit_effect(profile,part.c_str(),glm::rotate(at,mouth*dir,{0,0,1}),giant?2.58f:1.12f);
      }
      return;
    }
    model_draw(*model,transform,&local);return;
  }
  if(profile.id=="f54" && name=="special_up" && f.frame>=9 && f.frame<=15 && pose_clip.empty()) {
    suit_effect(profile,"warp",glm::translate(transform,{0,.93f,0}),1);return;
  }
  if(profile.id=="c_orehagora")orehagora_body(s,f,*model,local,winner);
  if(profile.id=="c_ctho")cth_body(s,f,*model,transform,local,winner);
  if(profile.fortune&&!winner)fortune_hand(s,f,*model,transform,local);
  if(profile.id=="c_ladylimee")lim_body(s,f,*model,transform,local,winner);
  if(profile.lean_window())teq_body(s,f,*model,transform,local,winner,name);
#include "platform_fight_kit_draw.inc"
  if(profile.id=="f54") {
    const float t=pose_frame>=0?pose_frame:f.frame;
    auto effect=[&](const char* key,float x,float y,float size=1){
      suit_effect(profile,key,glm::translate(transform,{x,y,.06f}),size);
    };
    std::vector<glm::mat4> joint(model->nodes.size());
    for (int i=0;i<int(joint.size());++i) {
      const auto& n=model->nodes[i];auto a=local.find(i);
      auto at=joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      if(n.name=="near_hand"){
        if(name=="taunt_down")at[3].y+=.42f*std::sin(t*.053f);
        if(name=="taunt_forward" || name=="tilt_forward" || name=="tilt_up" || name=="aerial_neutral")
          at=glm::rotate(at,t*(name=="taunt_forward"?.21f:.41f),{0,0,1});
        suit_effect(profile,"staff",at,1);
      }
      if(n.name=="far_hand")suit_effect(profile,"shield",at,1);
    }
    if(name=="special_neutral" && t<=22) {
      if(!pose_clip.empty()) effect("reticle",1.43f,.86f);
      else if(f.slope>=0)suit_effect(profile,"reticle",glm::translate(glm::mat4(1),{f.halo_target.x,f.halo_target.y,.24f}),1);
    }
    if(name=="special_up")effect("warp",0,.93f);
    if(name=="special_down")effect("barrier",.66f,.96f);
    if(name=="heavy_up" && t>=14 && t<=29)effect("column",0,0);
    if((name=="heavy_forward" || name=="heavy_down") && t>=12 && t<=29)effect("wing",0,name=="heavy_down"?.09f:.58f);
    if(name=="heavy_down" && t>=12 && t<=29)suit_effect(profile,"wing",glm::rotate(transform,3.14159f,{0,1,0}),1);
    if(name=="aerial_up" || name=="tilt_up")effect("halo",0,1.89f);
    if(name=="aerial_neutral")effect("halo",0,.97f,1.28f);
    if(name.find("jab_")==0 || name=="pummel")effect("gleam",.85f,1.1f);
    if(name=="signature" && t>=10 && t<=63) {
      effect("hole",2.37f,.89f,1+.09f*std::sin(t*.4f));
      if(t>=46)effect("ray",.38f,.94f);
    }
    return;
  }
  if(profile.id=="f53") {
    auto fx=[&](const char* id,float x,float y,float size) {
      suit_effect(profile,id,glm::translate(transform,{x,y,.08f}),size);
    };
    const int t=f.frame;
    if(name=="signature" && t>=14 && t<=54) fx("beam",.48f,.87f,.97f+.055f*std::sin(t*1.5f));
    if(name=="special_down" || name=="special_down_2") fx(name=="special_down"?"mirror":"vortex",.42f,.79f,.94f);
    if(name=="special_up" || name=="special_up_1" || name=="special_up_2") fx("flare",.1f,.07f,.98f);
    if((name=="special_neutral" && t<12) || name=="windup" || f.stored_light)
      fx("orb",.76f,.91f,.45f+std::max(f.stored_light,f.charge)/48.f);
    if(name=="heavy_forward" && t>=17 && t<=35) fx("beam",.64f,.87f,.155f);
    if((name=="aerial_up" || name=="heavy_up" || name=="tilt_up") && t>=8) fx("flare",.18f,1.59f,.78f);
    if(name=="aerial_down" || name=="tilt_down" || name=="heavy_down") fx("flare",name=="aerial_down"?.1f:name=="heavy_down" && t>=27?-.52f:.52f,.41f,.74f);
    if(name=="aerial_back" || (name=="throw_back" && t>=16 && t<=22)) fx("flare",-.93f,.85f,.71f);
    if(name=="jab_3" || name=="tilt_forward" || name=="dash_attack") fx("flare",.99f,.86f,.69f);
    if(name=="throw_up" && t>=20 && t<=29) fx("orb",.19f,1.29f+.12f*((t-20)%4),.55f);
    return;
  }
  if (profile.id=="f52") {
    const bool disc=name=="special_side_2" || name=="special_neutral_1";
    std::vector<glm::mat4> joint(model->nodes.size());
    for (int i=0;i<int(joint.size());++i) {
      const auto& n=model->nodes[i];
      auto a=local.find(i);
      joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      if (n.name!="near_hand") continue;
      auto at=joint[i];
      if (name=="taunt_up") {
        float u=std::clamp((f.frame-12)/32.f,0.f,1.f);
        at[3].y+=3.6f*u*(1-u);at=glm::rotate(at,u*6.283185f,{0,0,1});
      }
      if (!disc) suit_effect(profile,"sword",at,1.f);
    }
    if (name=="special_up_2" || name=="special_down_1" || name=="aerial_neutral") {
      auto at=glm::translate(transform,{0,.8f,0});
      suit_effect(profile,"sweep",glm::rotate(at,f.frame*.27f,{0,1,0}),1);
    }
    return;
  }
  if (profile.id=="f51") {
    auto mid=glm::translate(transform,{0,.78f,.13f});
    if (name=="special_neutral" && f.frame<14) {
      suit_effect(profile,"shot",glm::translate(transform,{.26f,1.17f,.26f}),1);
    }
    if ((name=="special_side" || name=="special_side_1" || name=="special_up_1") && f.frame>=7 && f.frame<=27)
      suit_effect(profile,"speed",mid,1);
    if ((name=="special_neutral_1" || name=="signature" || name=="jab_4") && f.frame>=5 && f.frame<=(name=="signature"?50:23))
      suit_effect(profile,"flash",glm::translate(mid,{.8f,.13f,.17f}),.84f+.14f*std::cos(f.frame*1.84f));
    if (name=="special_neutral_2" && f.frame>=16 && f.frame<32)
      suit_effect(profile,"kick",mid,1);
    if ((name=="special_down" || name=="special_up") && f.grounded && f.charge>0 && f.charge<9)
      suit_effect(profile,"ring",glm::translate(transform,{0,.15f,0}),1);
    return;
  }
  if (profile.id=="f50") {
    const int t=f.frame;
    const bool heavy=name=="heavy_up" || name=="heavy_down" || name=="heavy_forward";
    const bool palms=name=="taunt_down";
    if (heavy || palms || name=="aerial_forward" || name=="jab_4") {
      std::vector<glm::mat4> joint(model->nodes.size());
      for(int i=0;i<int(joint.size());++i) {
        const auto& n=model->nodes[i];
        auto a=local.find(i);
        joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
        if (n.name!="near_hand" && !(n.name=="far_hand" && (palms || name=="heavy_up" || name=="heavy_down"))) continue;
        auto grip=transform;grip[3]=joint[i][3];
        if (name=="heavy_up") grip=glm::rotate(grip,1.52f,{0,0,1});
        if (name=="heavy_down") grip=glm::rotate(grip,n.name=="near_hand"?-.38f:3.52f,{0,0,1});
        suit_effect(profile,palms?"fountain":"kunai",grip,palms?.74f:1.f);
      }
    }
    auto mid=glm::translate(transform,{0,.76f,0});
    if (name=="aerial_neutral" && t>=5 && t<=15) suit_effect(profile,"wave",mid,1);
    if (name=="tilt_up") suit_effect(profile,"tongue",mid,1);
    if (name=="pummel") suit_effect(profile,"bind",mid,1.15f);
    if (name=="jab_3") suit_effect(profile,"bind",mid,1.f);
    if (name=="taunt_forward") suit_effect(profile,"wave",mid,.74f);
    if (name=="windup" || (name=="special_neutral" && t<11))
      suit_effect(profile,"star",glm::translate(mid,{.48f,0,.21f}),.51f+.55f*f.charge/48.f);
    if (name=="special_side" && t<15)
      suit_effect(profile,"shadow",glm::translate(transform,{(1.82f+.052f*f.charge)*t/14.f,.025f,0}),1);
    if (name=="special_up" && t>=8 && t<32)
      suit_effect(profile,"up",glm::translate(mid,{0,-.23f,0}),t<20?1.f:.84f);
    if (name=="special_down" && t>=5 && t<=31)
      suit_effect(profile,"decoy",glm::translate(transform,{.51f,.06f,.41f}),1);
    if (name=="signature" && t>=13 && t<=54) {
      suit_effect(profile,"mat",glm::translate(transform,{.82f,.08f,0}),1);
      suit_effect(profile,"moon",glm::translate(transform,{.71f,1.36f,-.55f}),1);
      suit_effect(profile,"wave",glm::rotate(glm::translate(mid,{1.f,.31f,0}),t*.46f,{0,0,1}),.88f);
    }
    return;
  }
  if (profile.id=="f22") {
    const bool bow=name=="windup" || name=="special_neutral";
    const bool toss=name=="special_side" || name=="special_down";
    const bool hook=name=="grab" || name=="aerial_hook";
    const bool sword=!bow && !toss && !hook && name!="taunt_down" && name!="taunt_forward" && name!="hold" && name!="held" &&
        name!="ledge_hang" && name!="aerial_back" && name!="aerial_neutral";
    std::vector<glm::mat4> joint(model->nodes.size());
    for (int i=0;i<int(joint.size());++i) {
      const auto& n=model->nodes[i];
      auto a=local.find(i);
      joint[i]=(n.parent<0?transform:joint[n.parent])*(a==local.end()?node_local(n):a->second);
      if (n.name=="far_hand" && !bow && !hook && !toss)
        suit_effect(profile,"shield",joint[i],1);
      if (n.name!="near_hand") continue;
      if (name=="taunt_down") suit_effect(profile,"milk",joint[i],1);
      auto at=transform;
      at[3]=joint[i][3];
      if (sword) suit_effect(profile,"sword",joint[i],1);
      if (hook) {
        const float extension=std::clamp(1.f-std::abs(float(f.frame-8))/8.f,.05f,1.f);
        suit_effect(profile,"hook",glm::scale(at,{extension,1,1}),1);
      }
      if (bow) {
        suit_effect(profile,"bow",at,1);
        if (f.frame<f.move.start) suit_effect(profile,"arrow",glm::translate(at,{-.07f,.0f,0}),1);
      }
      if (toss && f.frame<f.move.start)
        suit_effect(profile,name=="special_side"?"boomerang":"bomb",at,1);
    }
    if (f.action==Action::Signature && f.frame>=f.move.start && f.frame<f.move.start+33)
      suit_effect(profile,"finish",glm::translate(transform,{1.03f,.88f,0}),.92f+.08f*std::cos(f.frame*1.6f));
    return;
  }
  if (profile.mario && !winner && (f.action==Action::Special || f.action==Action::Signature))
    mario_kit(s,f,*model,transform,local);
  if(profile.id=="f03"&&!winner){
    auto show=[&](const char* name,float x,float y,float tilt,float scale,float z=.29f){
      auto mat=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,z));
      if(f.facing<0)mat=glm::rotate(mat,glm::pi<float>(),{0,1,0});
      suit_effect(profile,name,glm::rotate(mat,tilt,{0,0,1}),scale);
    };
    glm::vec2 hand(.49f,1.03f),off(.4f,.98f);
    std::vector<glm::mat4> joints(model->nodes.size());
    for(int i=0;i<int(model->nodes.size());i++){
      const auto& n=model->nodes[i];auto m=local.find(i);
      joints[i]=(n.parent<0?transform:joints[n.parent])*(m==local.end()?node_local(n):m->second);
      if(n.name=="near_hand"||n.name=="far_hand"){
        glm::vec2 delta=glm::vec2(joints[i][3])-f.p;delta.x*=f.facing;
        (n.name=="near_hand"?hand:off)=delta;
      }
    }
    int t=f.frame,v=f.variant;
    bool arc=f.action==Action::Special&&v==1,draw=f.action==Action::Special&&!v||f.action==Action::Signature;
    bool idle=f.action==Action::Neutral;
    if(!draw&&!arc&&!f.f03.carry&&!(f.action==Action::Special&&v==3)){
      float ang=.85f;
      if(f.action==Action::Jab)ang=v==1?-.21f:v==2?.52f:.07f;
      if(f.action==Action::Dash)ang=std::clamp(1.74f-.162f*(t-11),-.68f,1.46f);
      if(f.action==Action::Heavy||f.action==Action::Tilt)ang=v==1?1.42f+.75f*std::sin((t-10)*.39f):v==2?(f.action==Action::Heavy&&t>=20?3.45f:-.42f):.14f-.08f*std::clamp(t-f.move.start,-12,8);
      if(f.action==Action::Air)ang=v==4?-1.56f:v==3?1.55f:v==1?.25f*std::sin(.54f*t):2.51f;
      if(f.action==Action::Special&&v==2)ang=std::cos(t*.51f)<0?3.18f:.05f;
      if(f.action==Action::Taunt)ang=v==1?t*.27f:v==2?-1.09f:.35f;
      show("shard",hand.x+.03f,hand.y-.06f,ang,1.18f);
      if(f.action==Action::Special&&v==2&&t>=7&&t<=49)for(int j:{-1,1})show("trail",j*.87f,1+.17f*j*std::sin(t*.35f),j* .13f,1.74f);
    }
    if(draw){
      if(hand.x>off.x)off=hand;
      show("moon",off.x,off.y,0,f.action==Action::Signature?1.37f:1.12f);
      if(t<f.move.start)show("spark",off.x-.14f,off.y,0,1.5f);
      if(f.action==Action::Signature&&t>=24&&t<=37){
        for(int j=0;j<12;j++)show("trail",1.14f+1.21f*j,1.03f,0,1.83f);
        show("spark",3.1f,1.11f,0,2.51f);
      }
    }
    if(arc&&t<27||f.f03.arcCatch)show("arc",hand.x,hand.y,.24f*t,1.36f);
    if(f.f03.extra)show("spark",hand.x,hand.y,1.12f,1.42f);
    if(idle||f.action==Action::Taunt||f.shield){
      auto mat=glm::translate(glm::mat4(1),glm::vec3(f.p.x+(off.x+.12f)*f.facing,f.p.y+off.y,.39f));
      suit_effect(profile,"guard",glm::rotate(mat,.78f*f.facing,{0,1,0}),1.01f);
    }
    else show("guard",-.22f,.93f,-.26f,.9f,-.22f);
  }
  if((profile.id=="f79"||profile.id=="f80")&&!winner){
    auto show=[&](const char* name,float x,float y,float tilt,float scale,float z=.29f){
      auto mat=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,z));
      if(f.facing<0)mat=glm::rotate(mat,glm::pi<float>(),{0,1,0});
      suit_effect(profile,name,glm::rotate(mat,tilt,{0,0,1}),scale);
    };
    glm::vec2 hand(.49f,1.03f),off(.4f,.98f);
    std::vector<glm::mat4> joints(model->nodes.size());
    for(int i=0;i<int(model->nodes.size());i++){
      const auto& n=model->nodes[i];auto m=local.find(i);
      joints[i]=(n.parent<0?transform:joints[n.parent])*(m==local.end()?node_local(n):m->second);
      if(n.name=="near_hand"||n.name=="far_hand"){
        glm::vec2 delta=glm::vec2(joints[i][3])-f.p;delta.x*=f.facing;
        (n.name=="near_hand"?hand:off)=delta;
      }
    }
    int t=f.frame,v=f.variant;
    bool sun=profile.id=="f80",spec=f.action==Action::Special,fin=f.action==Action::Signature;
    float angle=.49f;
    if(f.action==Action::Air||f.action==Action::Heavy||f.action==Action::Tilt||f.action==Action::Jab){
      float tilt=std::clamp((f.move.start+2-t)*.24f,-.89f,1.11f);
      angle=tilt+(f.action==Action::Air?(v==2?3.14f:v==3?1.31f:v==4?-1.43f:0):f.action==Action::Jab?0:v==1?1.34f:v==2?-.64f:0);
      if(f.action==Action::Jab&&v==3)angle=.39f*std::sin(t*1.5f);
      if(f.action==Action::Air&&!v)angle=t*.37f;
    }
    if(f.action==Action::Heavy&&v==2&&t>=f.move.start+4)angle=.41f;
    if(spec)angle=v==2?(t<34?1.32f:-1.05f):v==3?t*.29f:v==1?0:sun?.65f*std::cos(t*.56f):.45f*t;
    if(f.action==Action::Taunt)angle=v==0?1.35f:v==1?.87f:-.56f;
    if(!f.f79.away)show("edge",hand.x,hand.y,angle,1.04f);
    if(fin||f.action==Action::Taunt&&v==1)show("wisp",-.67f,1.54f+.15f*std::sin(t*.2f),.12f,1.18f);
    if(spec&&v==3||f.f79.flash)for(int j=0;j<5;j++)show("trail",.61f*std::cos(t*.31f+j),.3f+j*.31f,t*.13f,1.05f);
    if(spec&&!v&&t<=51)for(int j:{-1,1})show("trail",j*.75f,1+.46f*std::sin(t*.4f+j),.34f*j,1.07f+f.charge*.016f);
    if(spec&&v==1&&sun&&t>=18&&t<=55)for(int j=0;j<4;j++)show("trail",-.7f+j*.52f,.82f+.5f*std::sin(t*.76f+j),.73f*std::cos(t*.3f+j),1.87f);
    if(fin&&t>=20&&t<=104)for(int j=-3;j<=3;j++)show("light",1.38f+.48f*j,1.32f+(sun?std::fmod(.26f*t+j+4,3.f):.14f*j),sun?-.24f:.13f*j,1.57f+std::abs(std::sin(t*.44f+j)));





























  }
  if(profile.id=="f81"&&!winner){
    auto show=[&](const char* name,float x,float y,float tilt,float scale,float z=.29f){
      auto mat=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,z));
      if(f.facing<0)mat=glm::rotate(mat,glm::pi<float>(),{0,1,0});
      suit_effect(profile,name,glm::rotate(mat,tilt,{0,0,1}),scale);
    };
    glm::vec2 hand(.49f,1.03f),off(.4f,.98f);
    std::vector<glm::mat4> joints(model->nodes.size());
    for(int i=0;i<int(model->nodes.size());i++){
      const auto& n=model->nodes[i];auto m=local.find(i);
      joints[i]=(n.parent<0?transform:joints[n.parent])*(m==local.end()?node_local(n):m->second);
      if(n.name=="near_hand"||n.name=="far_hand"){
        glm::vec2 delta=glm::vec2(joints[i][3])-f.p;delta.x*=f.facing;
        (n.name=="near_hand"?hand:off)=delta;
      }
    }
    int t=f.frame,v=f.variant;
    bool spec=f.action==Action::Special,end=f.action==Action::Signature;
    if(f.f81.rage)for(int j=0;j<6;j++)show("flare",.54f*std::cos(j*1.05f),.82f+.67f*std::sin(j*1.05f+s.ticks*.12f),.16f,1.05f,-.35f);
    if(spec||end||f.action==Action::Heavy||f.action==Action::Taunt&&v==2||f.action==Action::Throw&&v==2){
      for(int n=0;n<int(joints.size());n++)for(int sign:{-1,1}){
        if(model->nodes[n].name=="chest"){
          auto base=glm::translate(joints[n],glm::vec3(-.09f,.12f,.076f*sign));
          auto spread=glm::rotate(base,sign*.52f,{0,1,0});
          suit_effect(profile,"wing",glm::rotate(spread,1.85f+sign*(.27f+.17f*std::sin(t*.25f)),{0,0,1}),.93f);
        }
        if(model->nodes[n].name=="head"){
          auto brow=glm::translate(joints[n],glm::vec3(.017f,.103f,.047f*sign));
          suit_effect(profile,"horn",glm::rotate(brow,.37f*sign,{1,0,0}),.81f);
        }
      }
    }
    auto ray=[&](float angle,int n){
      for(int j=0;j<n;j++)show("beam",.22f+j*std::cos(angle),1.39f+j*std::sin(angle),angle,1.03f);
    };
    if(spec&&!v&&t>=27&&t<=43)ray(.235f*f.f81.aim-(f.startedAir?.24f:0),14);
    if(f.action==Action::Throw&&v==2&&t>=40&&t<=48)ray(1.19f,4);
    if(spec&&v==1&&t>=14&&t<=24||f.action==Action::Tilt&&f.f81.code==13){
      show("trail",hand.x,hand.y,.39f*t,1.32f);
      show("flare",hand.x,hand.y,-.53f*t,.91f);
    }
    if(end&&t>=20&&t<=87){ray(0,16);if(t>=39)for(int j:{-2,-1,1,2})ray(j*(.18f+.09f*std::sin(t*.32f)),14);}
    if(spec&&v==3&&f.f81.phase==2&&t<39)for(int j:{-1,1})show("flare",j*.72f,.32f,-j*.9f,2.2f);





























  }
  if(profile.id=="f82"&&!winner){
    auto show=[&](const char* name,float x,float y,float tilt,float scale,float z=.29f){
      auto mat=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,z));
      if(f.facing<0)mat=glm::rotate(mat,glm::pi<float>(),{0,1,0});
      suit_effect(profile,name,glm::rotate(mat,tilt,{0,0,1}),scale);
    };
    glm::vec2 hand(.49f,1.03f),off(.4f,.98f);
    std::vector<glm::mat4> joints(model->nodes.size());
    for(int i=0;i<int(model->nodes.size());i++){
      const auto& n=model->nodes[i];auto m=local.find(i);
      joints[i]=(n.parent<0?transform:joints[n.parent])*(m==local.end()?node_local(n):m->second);
      if(n.name=="near_hand"||n.name=="far_hand"){
        glm::vec2 delta=glm::vec2(joints[i][3])-f.p;delta.x*=f.facing;
        (n.name=="near_hand"?hand:off)=delta;
      }
    }
    int t=f.frame,v=f.variant;
    bool cast=f.action==Action::Special;
    float angle=.57f;
    if(f.action==Action::Jab||f.action==Action::Tilt||f.action==Action::Heavy||f.action==Action::Air)
      angle=(f.action==Action::Air&&v==2?3.14f:f.action==Action::Air&&v==4?-1.55f:v==1&&f.action!=Action::Air||f.action==Action::Air&&v==3?1.48f:v==2?-.65f:0)+std::clamp((f.move.start+2-t)*.21f,-.79f,1.4f);
    if(cast)angle=v==2?t*.43f:v==3?1.32f:v==1?std::atan2(f.f82.dashDir.y,std::abs(f.f82.dashDir.x)):f.f82.magic==1?1.45f:.07f;
    if(f.action==Action::Taunt)angle=v==0?t*.36f:1.23f;
    show("key",hand.x,hand.y,angle,1.15f);
    if(f.action==Action::Neutral&&!f.stun){
      show(f.f82.spell==1?"bolt":f.f82.spell==2?"ice":"flame",hand.x+.97f,hand.y+.62f,.21f,f.f82.spell==1?.12f:.51f);
    }
    if(f.action==Action::Taunt&&v==1&&t>17&&t<58)show("flame",hand.x+.34f,hand.y+1.18f,.17f*t,1.25f);
    if(cast&&v==1&&t>=17&&t<=28)show("trail",-.82f,1,angle,2.11f);
    if(cast&&v==2&&t>=9&&t<=43)for(int j:{-1,1})show("trail",j*.79f,1+.4f*std::sin(t*.4f+j),j*.32f,1.81f);
    if(f.action==Action::Signature&&t>=20&&t<=86){
      show("seal",1.71f,1.03f,0,t<48?1.81f:2.37f,-.36f);
      for(int j=0;j<8;j++){float r=j*.7854f+t*.044f,d=t>=78?1.68f:.89f;show("trail",1.71f+d*std::cos(r),1.03f+d*std::sin(r),r+(t>=78?0:1.57f),.85f);}
    }




























  }
  if (profile.kong && !winner && !s.reduce_motion && (f.action==Action::Special || f.action==Action::Signature))
    kong_kit(profile,f,*model,transform,local);
  if (profile.armored() && profile.id!="f04" && profile.id!="f04e" && !winner && (f.action==Action::Special || f.action==Action::Signature))
    suit_kit(s,profile,f,*model,transform,local);
  if (profile.flutter && !winner && f.action==Action::Special && f.variant!=2)
    flutter_kit(s,profile,f,transform);
  if (profile.starfloat && !winner && f.action==Action::Special && !f.variant && !f.option && f.caught<0 && !f.stored_light)
    star_kit(s,profile,f,transform);
  if (profile.custom() && profile.id!="f48" && profile.id!="f45" && profile.id!="f43" && profile.id!="f40" && profile.id!="f38" && profile.id!="f35" && profile.id!="f33" && profile.id!="f31" && profile.id!="f29" && profile.id!="f27" && profile.id!="f25e" && profile.id!="f23" && profile.id!="f21e" && profile.id!="f20" && profile.id!="f18" && profile.id!="f16" && profile.id!="f15" && profile.id!="f14" && profile.id!="f13" && profile.id!="f11" && profile.id!="f10" && profile.id!="f08" && profile.id!="f07" && !winner && (f.action==Action::Special || f.action==Action::Signature)) {
    const int j=f.action==Action::Signature?4:f.variant;
    const float t=f.frame-f.move.start;
    const float fade=std::clamp(std::min(t+5,f.move.active+6.f-t)/5.f,0.f,1.f);
    const char* part[]={"neutral","side","up","down","finish"};
    auto origin=glm::translate(transform,{0,profile.height*.46f,0});
    if (j==profile.windup && f.charge && t<0)
      suit_effect(profile,"charge",origin,.6f+.5f*f.charge/48.f);
    else if (fade>0) {
      if (!s.reduce_motion && j==2) origin=glm::rotate(origin,t*.35f,{0,1,0});
      suit_effect(profile,part[j],origin,fade*(1.f+.19f*f.charge/48.f));
    }
  }
}
#include "platform_fight_victory.inc"

void ground_zone_draw(const State& s,glm::vec2 at,float width,int shape,glm::vec3 body,glm::vec3 edge,bool armed,bool show_span=false,bool flash=false) {
  if (!s.on("ground_zone_rim")) return;
  ++s.ground_zones;
  static const GLuint white=[]{const uint8_t px[4]={255,255,255,255};return texture_create(px,1,1);}();
  static const Mesh quad=mesh_create({Vertex{{-.5f,0,0},{0,0,1},{0,0}},Vertex{{.5f,0,0},{0,0,1},{1,0}},Vertex{{.5f,1,0},{0,0,1},{1,1}},
    Vertex{{-.5f,1,0},{0,0,1},{0,1}}},{0,1,2,0,2,3});
  static const Mesh spike=mesh_create({Vertex{{-.5f,0,0},{0,0,1},{0,0}},Vertex{{.5f,0,0},{0,0,1},{1,0}},Vertex{{0,1,0},{0,0,1},{.5f,1}}},{0,1,2});
  static const Mesh dome=[]{
    std::vector<Vertex> v{Vertex{{0,0,0},{0,0,1},{.5f,0}}};
    std::vector<uint32_t> idx;
    for (int k=0;k<=8;++k) {
      const float a=glm::pi<float>()*k/8;
      v.push_back(Vertex{{.5f*std::cos(a),std::sin(a),0},{0,0,1},{.5f,1}});
      if (k) idx.insert(idx.end(),{0u,uint32_t(k),uint32_t(k+1)});
    }
    return mesh_create(v,idx);
  }();
  auto put=[&](const Mesh& m,glm::vec3 colour,float x,float y,float w,float h,float z) {
    Material mat;
    mat.tex=white;
    mat.tint=colour;
    mat.glow=1;
    mat.unsnapped=true;
    ps1_draw(m,mat,glm::scale(glm::translate(glm::mat4(1),{x,y,z}),{w,h,1}));
  };
  if(show_span){
    const glm::vec3 ink{.045f,.032f,.09f};
    const glm::vec3 light{1.f,.98f,.89f};
    if(flash)body=glm::mix(body,light,.6f);
    const float front=2.42f,y=at.y+.015f;
    const float cap=std::min(.065f,width*.12f);
    if(armed){
      put(quad,ink,at.x,y,width,.155f,front);
      put(quad,shape==0?edge:body,at.x,y+.035f,width-2*cap,.085f,front+.01f);
      for(int side:{-1,1}){
        const float end=at.x+side*(width-cap)*.5f;
        put(quad,ink,end,y,cap,.23f,front+.015f);
        put(quad,light,end,y+.04f,cap*.55f,.16f,front+.02f);
      }
    }else{
      for(int k=0;k<6;++k)put(quad,ink,at.x+width*((k+.5f)/6.f-.5f),y+.04f,width*.095f,.045f,front);
      return;
    }
  }
  const float z=.5f,grow=armed?1.f+.12f*std::sin(s.ticks*.2f):.45f,band=armed?.12f:.05f;
  if (armed) {
    put(quad,body,at.x,at.y,width,band,z);
    put(quad,edge,at.x,at.y+band,width,.035f,z+.002f);
  } else
    for (int k=0;k<6;++k) put(quad,edge,at.x-width*.5f+width*(k+.5f)/6,at.y,width/12,band,z);
  const float top=at.y+band;
  if (shape==0)
    for (int k=0;k<3;++k) {
      const float x=at.x+width*(k-1)/3.f,w=width/3.f,h=(k==1?.26f:.18f)*grow;
      put(dome,edge,x,top,w*(show_span?1.f:1.12f),h+.04f,z+.004f);
      put(dome,body,x,top,w*(show_span?.89f:1.f),h,z+.006f);
    }
  if (shape==1) {
    static const float tall[]={.2f,.34f,.55f,.34f,.2f};
    for (int k=0;k<5;++k) {
      const float x=at.x+width*(k-2)/6.f,h=tall[k]*grow;
      put(spike,edge,x,top,width/6.f*1.15f,h+.05f,z+.004f);
      put(spike,body,x,top,width/6.f,h,z+.006f);
    }
  }
  if (shape==2)
    for (int side:{-1,1}) {
      put(quad,edge,at.x+side*width*.5f,top,.1f,.4f*grow,z+.004f);
      put(quad,body,at.x+side*width*.5f,top,.06f,.36f*grow,z+.006f);
    }
  if (shape==3 || shape==4) {
    static const Mesh right=mesh_create({Vertex{{0,0,0},{0,0,1},{0,0}},Vertex{{1,.5f,0},{0,0,1},{1,.5f}},Vertex{{0,1,0},{0,0,1},{0,1}}},{0,1,2});
    static const Mesh left=mesh_create({Vertex{{1,0,0},{0,0,1},{1,0}},Vertex{{1,1,0},{0,0,1},{1,1}},Vertex{{0,.5f,0},{0,0,1},{0,.5f}}},{0,1,2});
    const Mesh& arrow=shape==3?right:left;
    const float sign=shape==3?1.f:-1.f,w=width*.24f,h=.34f*grow;
    for (int k=0;k<2;++k) {
      const float x=at.x+sign*width*(k*.3f-.15f)-w*.5f;
      put(arrow,edge,x-.03f,top-.03f,w+.06f,h+.06f,z+.004f);
      put(arrow,body,x,top,w,h,z+.006f);
    }
  }
}
#include "platform_fight_orehagora_view.inc"
#include "platform_fight_ctho_view.inc"
#include "platform_fight_ladylimee_view.inc"
#include "platform_fight_teqy_view.inc"
#include "platform_fight_boni_view.inc"
#include "platform_fight_pvs_view.inc"
#include "platform_fight_kei_view.inc"
#include "platform_fight_feedback_view.inc"
#include "platform_fight_impact_view.inc"

glm::vec2 project(const State& s, glm::vec2 world) {
  const bool koi=s.arenas[s.arena].id=="koi_hollow";
  const bool racing=s.arenas[s.arena].id=="redline";
  const bool sunbell=s.arenas[s.arena].id=="sunbell";
  const bool crucible=s.arenas[s.arena].id=="crucible";
  const bool canopy=s.arenas[s.arena].id=="canopy";
  const bool ovation=s.arenas[s.arena].id=="ovation";
  const bool polar=ovation || canopy || crucible || sunbell || s.arenas[s.arena].id=="frostbreak";
  if (polar || racing || koi || s.arenas[s.arena].id == "observatory" || s.arenas[s.arena].id == "sunken_halo") {
    const float width = s.view_width*((polar || racing)?(s.camera_wide?1.11f:.94f):koi?(s.camera_wide?1.09f:.87f):(s.camera_wide?1.12f:.90f));
    const float shake = s.reduce_motion || !s.camera_shake || !s.on("shake") ? 0 :
      ((s.shake%2)?1.f:-1.f)*s.shake/7.f*s.view_width/320;
    const auto p = world-s.camera+glm::vec2(-shake,ovation?-1.22f:canopy?-.91f:polar?.29f:racing?1.36f:koi?2.24f:.8f);
    return {320+p.x*640/width,240-p.y*(28.f/std::sqrt(28.f*28.f+((polar || racing)?36.f:koi?14.44f:25.f)))*640/width};
  }
  const auto p=world-s.camera;
  const float width=s.view_width*(s.camera_wide?1.18f:1.f);
  return {320+p.x*640/width,240-p.y*640/width};
}
void fill(UiCanvas& c, glm::vec4 r, glm::vec4 colour) { Ui::fill(c,r.x,r.y,r.z,r.w,colour); }
void plate(UiCanvas& c, glm::vec4 r, glm::vec4 edge, glm::vec4 face=panel) {
  fill(c,r,edge); fill(c,{r.x+2,r.y+2,r.z-4,r.w-4},face);
}
void fitted(UiCanvas& c, glm::vec4 r, const std::string& line, int size, glm::vec4 color=ivory) {
  while (size>8 && Ui::text_w(c.g,line,size)>r.z-8) --size;
  Ui::text(c,r.x+4,r.y+std::max(2.f,(r.w-size)*.5f),line,color,size,1,r.z-8);
}
const glm::vec4 ink{.15f,.055f,.18f,1};
void approved_art(UiCanvas& c,const std::string& page,const std::string& id,glm::vec4 r={}) {
  const auto& e=element(page,id);
  if (r.z==0) r=ui_rect(e.at("draw_xywh"),false);
  Ui::picture(c,asset_root+"ui/approved/"+e.at("path").get<std::string>(),r);
}
void artwork_focus_pointer(UiCanvas& c,float x,float center_y) {
  approved_art(c,"arena_select","focus_pointer",{x,center_y-11,15,22});
}
void live_label(UiCanvas& c,glm::vec4 r,const std::string& label,int size,glm::vec4 color=ink) {
  while (size>5 && (hud_text_w(size,label)>r.z-4 || hud_text_h(size)>r.w)) --size;
  const float x=r.x+std::floor((r.z-hud_text_w(size,label))*.5f);
  const float y=r.y+std::max(0.f,(r.w-hud_text_h(size))*.5f);
  hud_put_text(c.px,c.w,c.h,size,x,y,color,label,color==ink?0:1);
}
void live_label(UiCanvas& c,const std::string& page,const std::string& id,const std::string& label,int size,glm::vec4 color=ink) {
  live_label(c,text_rect(page,id),label,size,color);
}
void title_draw(UiCanvas& c,const std::string& page) {
  approved_art(c,page,"live_controls");
  for (const auto& spec : approved_screen(page).at("controls")) {
    if (spec.value("enabled", true)) continue;
    approved_art(c,page,spec.at("disabled_art"));
    live_label(c,ui_rect(spec.at("label_bounds_xyxy")),spec.at("label"),21,ink);
  }
  const auto canonical = c.g.rec.value("title", Lib::SMASH_BROS_GAME);
  const auto title = c.g.rec.value("display_title", canonical);
  if (title.empty() || title == Lib::SMASH_BROS_GAME) return;

  approved_art(c,page,"alias_title_backing");
  // Artwork can arrive while the shared game is open. Use a new immutable file for each result.
  thread_local std::string previous, directory, wordmark;
  thread_local Uint64 next_check = 0;
  const auto now = SDL_GetTicks();
  if (previous != title) {
    previous = title;
    directory = Lib::platform_fighter_title_dir(title);
    next_check = 0;
  }
  if (now >= next_check) {
    next_check = now + 500;
    wordmark = Lib::platform_fighter_wordmark(directory);
  }
  if (!wordmark.empty()) Ui::picture_contain(c,wordmark,{56,22,366,155});
}
// Refit the live scene below an artwork layer with a transparent opening.
void scene_preview(UiCanvas& c,glm::ivec4 r) {
  const std::vector<uint8_t> scene(c.px,c.px+size_t(c.w)*c.h*4);
  for (int dy=std::max(0,r.y);dy<std::min(c.h,r.y+r.w);++dy) {
    const int sy=c.h-1-(dy-r.y)*c.h/r.w;
    for (int dx=std::max(0,r.x);dx<std::min(c.w,r.x+r.z);++dx) {
      const int sx=(dx-r.x)*c.w/r.z;
      std::copy_n(scene.data()+(size_t(sy)*c.w+sx)*4,4,c.px+(size_t(c.h-1-dy)*c.w+dx)*4);
    }
  }
}
int menu_focus(const State& s,const std::vector<Button>& group) {
  if (group.empty()) return -1;
  return std::clamp(s.selected,0,int(group.size()-1));
}
void control_draw(UiCanvas& c,const std::string& page,const std::string& id,bool focused) {
  const auto& spec=approved_control(page,id);
  approved_art(c,page,spec.at(focused?"focused_art":"neutral_art"));
  live_label(c,ui_rect(spec.at("label_bounds_xyxy")),spec.at("label"),21,focused?ivory:ink);
  if (focused) {
    const auto& anchor=spec.at("pointer_anchor_xy");
    const float x=anchor[0], y=anchor[1];
    approved_art(c,"pause","focus_pointer",{x-11,y-9,15,18});
  }
}
void change_arrows(UiCanvas& c,const Json& spec,glm::vec4 tint) {
  const auto& left=spec.at("decrement_center_xy");
  const auto& right=spec.at("increment_center_xy");
  live_label(c,{left[0].get<float>()-10,left[1].get<float>()-12,20,24},"<",16,tint);
  live_label(c,{right[0].get<float>()-10,right[1].get<float>()-12,20,24},">",16,tint);
}
void roster_name(UiCanvas& c,glm::vec4 box,const std::string& name,glm::vec4 color) {
  std::array<std::string,2> lines{name,{}};
  int size=9;
  for (;size>5;--size) {
    if (Ui::text_w(c.g,name,size)<=box.z-4) break;
    if (2*hud_text_h(size)>box.w) continue;
    float best=box.z-4;
    for (size_t space=name.find(' ');space!=std::string::npos;space=name.find(' ',space+1)) {
      const auto left=name.substr(0,space), right=name.substr(space+1);
      const float width=std::max(Ui::text_w(c.g,left,size),Ui::text_w(c.g,right,size));
      if (width<=best) { best=width; lines={left,right}; }
    }
    // Keep the compound readable in a two-line tile while the focus detail shows its canonical spelling.
    if (lines[1].empty() && name=="Mii Swordfighter" &&
        std::max(hud_text_w(size,"Mii Sword-"),hud_text_w(size,"fighter"))<=box.z-4)
      lines={"Mii Sword-","fighter"};
    if (!lines[1].empty()) break;
  }
  const int line_height=hud_text_h(size);
  const int line_count=lines[1].empty()?1:2;
  for (int i=0;i<line_count;++i) {
    const float x=box.x+(box.z-hud_text_w(size,lines[i]))*.5f;
    const float y=box.y+(box.w-line_count*line_height)*.5f+i*line_height;
    hud_put_text(c.px,c.w,c.h,size,x,y,color,lines[i],0);
  }
}
void frame_rect(UiCanvas& c,glm::vec4 r,glm::vec4 color) {
  fill(c,{r.x,r.y,r.z,2},color); fill(c,{r.x,r.y+r.w-2,r.z,2},color);
  fill(c,{r.x,r.y,2,r.w},color); fill(c,{r.x+r.z-2,r.y,2,r.w},color);
}
float left_text(UiCanvas& c,float x,float middle,std::string text,int size,glm::vec4 color=ink,int anchor=0,float limit=0,int least=8) {
  const auto face=hud_pick_named_font("russo",text);
  if (limit>0) {
    while (size>least && hud_named_text_w(face,size,text)>limit) --size;
    while (!text.empty() && hud_named_text_w(face,size,text)>limit) utf8_pop(text);
  }
  const float width=hud_named_text_w(face,size,text);
  const float left=std::floor(x-width*anchor*.5f);
  hud_put_named_text(c.px,c.w,c.h,face,size,left,middle-hud_named_text_h(face,size)*.5f,color,text,0);
  return left+width;
}
void roster_draw(UiCanvas& c,const State& s) {
  const std::string page="fighter_select";
  const bool custom=custom_page(s);
  if (custom) Ui::picture(c,asset_root+"ui/custom/custom.png",{0,0,640,480});
  else approved_art(c,page,"screen");
  const auto group=buttons(s);
  const int focus=menu_focus(s,group);
  const int first=page_first(s);
  const auto& grid=approved_screen(page).at("grid");
  const int occupied=std::clamp(roster_size(s)-first,0,roster_page_size);
  const glm::vec4 cream{1,.961f,.847f,1}, yellow{1,.89f,.275f,1}, dim{.788f,.686f,.804f,1}, white{1,1,1,1};
  const auto upper=[](std::string text){ for (auto& ch:text) ch=char(std::toupper((unsigned char)ch)); return text; };
  for (int cell=0;cell<roster_page_size;++cell) {
    const auto box=tile_rect(cell);
    const bool focused=cell<occupied && cell==focus;
    if (custom) {
      if (cell>=occupied) continue;
      const auto* entry=page_entry(s,first+cell);
      const auto directory=asset_root+grid.at("portrait_directory").get<std::string>();
      const glm::vec4 card{box.x+1,box.y+1,box.z-2,box.w-2};
      if (entry && (Ui::picture(c,directory+"cards/"+entry->id+".png",card) || Ui::picture_contain(c,directory+entry->id+".png",card)))
        left_text(c,box.x+box.z*.5f,box.y+29,upper(group[cell].label),8,white,1,54,8);
      else {
        approved_art(c,page,focused?"tile_focused":"tile",box);
        auto name=ui_rect(grid.at("name_tile_xyxy"));
        name.x+=box.x; name.y+=box.y;
        roster_name(c,name,group[cell].label,focused?ivory:ink);
      }
      if (focused) frame_rect(c,box,yellow);
      continue;
    }
    approved_art(c,page,focused?"tile_focused":"tile",box);
    if (cell>=occupied) continue;
    auto name=ui_rect(grid.at("name_tile_xyxy"));
    name.x+=box.x; name.y+=box.y;
    if (const auto* found=page_entry(s,first+cell)) {
      const auto& entry=*found;
      const auto directory=grid.at("portrait_directory").get<std::string>();
      const float inset=focused?2.f:0.f;
      const glm::vec4 card{box.x+inset,box.y+inset,box.z-2*inset,box.w-2*inset};
      if (Ui::picture(c,asset_root+directory+"cards/"+entry.id+".png",card)) continue;
      auto well=ui_rect(grid.at("portrait_well_tile_xyxy"));
      const float width=std::floor(well.w*144.f/156.f);
      well.x+=box.x+(well.z-width)*.5f; well.y+=box.y; well.z=width;
      const auto file=directory+entry.id+".png";
      Ui::picture(c,asset_root+file,well);
    }
    roster_name(c,name,group[cell].label,focused?ivory:ink);
  }
  if (!custom) for (int i=occupied;i<int(group.size());++i)
    live_label(c,group[i].rect,group[i].label,13,i==focus?glm::vec4(1,.8f,.18f,1):ivory);
  const int choice=s.choices[s.edit_seat];
  const std::string chosen=choice>=0 && choice<int(s.profiles.size())?s.profiles[choice].name:"";
  const auto counter=std::to_string(s.roster_page+1)+" / "+std::to_string(roster_pages(s));
  if (custom) {
    for (int i=occupied;i<int(group.size());++i) {
      const auto& b=group[i];
      const bool create=b.action==CreateFighter, top=create || b.action==Back || b.action==Ready;
      const bool last=b.action==PageNext && s.roster_page+1>=roster_pages(s);
      const int size=create?20:top?14:13;
      const float center=b.rect.x+b.rect.z*.5f, middle=top?434.f:460.f;
      const float right=left_text(c,center,middle,upper(b.label),size,create?yellow:last?dim:i==focus?white:cream,1,b.rect.z-2);
      if (i==focus) fill(c,{2*center-right,middle+size*.45f+2,2*(right-center),2},yellow);
    }
    left_text(c,320,460,counter,13,cream,1);
    left_text(c,513,460,focus>=0 && group[focus].action>=FighterFirst?group[focus].label:chosen,14,cream,1,140);
    if (!occupied) left_text(c,320,242,"Create a fighter to fill this page",15,ink,1);
    return;
  }
  if (s.base_pending) {
    fill(c,{60,222,520,36},ink);
    live_label(c,{60,220,520,40},s.base_message,18,ivory);
  }
  std::string detail;
  if (focus>=0 && group[focus].action>=FighterFirst) {
    const auto* entry=page_entry(s,group[focus].action-FighterFirst);
    detail=group[focus].label;
    if (entry && entry->profile<0) detail+="  /  Combat pending";
  } else if (catalog_open(s) && !occupied) detail=s.base_pending?"":"Expansion slots";
  else detail=(s.edit_seat?"CPU "+std::to_string(s.edit_seat):"Human")+"  /  "+chosen;
  live_label(c,page,"selection",detail,14,ivory);
  live_label(c,{355,444,92,26},counter,14,ivory);
}
void creator_draw(UiCanvas& c,const State& s) {
  Ui::picture(c,asset_root+"ui/custom/creator.png",{0,0,640,480});
  const auto group=buttons(s);
  const int focus=menu_focus(s,group);
  const int action=focus>=0?group[focus].action:-1;
  const glm::vec4 rose{.576f,.192f,.345f,1}, plum{.388f,.188f,.318f,1}, dark{.196f,.075f,.208f,1}, gold{1,.8f,.18f,1};
  const auto caret=[&](int field,float x,float middle,int size) {
    if (action==field) fill(c,{x+1,middle-size*.5f,2,float(size)},dark);
  };
  left_text(c,55,86,"CHARACTER NAME",15,rose);
  caret(NameField,left_text(c,232,86,s.creator_name,22,dark,0,356,12),86,22);
  left_text(c,60,150,"DESCRIPTION",17,rose);
  left_text(c,575,150,std::to_string(s.creator_count)+" / 150",17,rose,2);
  const auto face=hud_pick_named_font("russo",s.creator_prompt);
  std::vector<std::string> lines;
  int size=21, pitch=29;
  do {
    --size;
    pitch=(size*29+10)/20;
    lines.clear();
    const auto fits=[&](const std::string& text){return hud_named_text_w(face,size,text)<=521;};
    std::string line;
    for (size_t at=0;at<=s.creator_prompt.size();) {
      size_t end=s.creator_prompt.find(' ',at);
      if (end==std::string::npos) end=s.creator_prompt.size();
      std::string word=s.creator_prompt.substr(at,end-at);
      at=end+1;
      const std::string next=line.empty()?word:line+" "+word;
      if (fits(next)) { line=next; continue; }
      if (!line.empty()) lines.push_back(line);
      while (!fits(word)) {
        std::string head=word;
        while (!head.empty() && !fits(head)) utf8_pop(head);
        if (head.empty()) break;
        lines.push_back(head);
        word.erase(0,head.size());
      }
      line=word;
    }
    if (!line.empty()) lines.push_back(line);
  } while (size>8 && 190+pitch*(int(lines.size())-1)+hud_named_text_h(face,size)*.5f>290);
  float end=60, last=190;
  for (size_t i=0;i<lines.size();++i) end=left_text(c,60,last=190.f+pitch*float(i),lines[i],size,dark);
  caret(PromptField,end,last,size);
  const bool photo=!s.creator_photo.empty();
  const std::string state=photo?"Photo added":"Photo optional";
  const float label=577-hud_named_text_w("russo",15,state);
  const bool thumb=photo && Ui::picture_contain(c,s.creator_photo,{label-28,294,20,20});
  if (thumb) frame_rect(c,{label-30,292,24,24},plum);
  left_text(c,577,304,state,15,plum,2);
  const float room=(thumb?label-30:label)-72;
  std::string model=s.creator_actor.empty()?std::string("None"):s.creator_actor=="o_ore"?std::string("Ore"):s.creator_actor;
  while (model.size()>1 && hud_named_text_w("russo",9,"Selected model   "+model)>room) model.erase(0,1);
  caret(UseModel,left_text(c,60,304,"Selected model   "+model,15,plum,0,room,9),304,15);
  const float wide=thumb?label-98:521;
  std::string status=s.creator_status, more=s.creator_note;
  const auto tone=hud_pick_named_font("russo",status);
  if (hud_named_text_w(tone,11,status)>wide) {
    size_t cut=status.size();
    while (cut!=std::string::npos && cut>0 && hud_named_text_w(tone,11,status.substr(0,cut))>wide) cut=status.rfind(' ',cut-1);
    if (cut!=std::string::npos && cut>0) { more=status.substr(cut+1); status.erase(cut); }
  }
  left_text(c,60,317,status,12,rose,0,wide,11);
  left_text(c,60,328,more,11,plum,0,521,11);
  left_text(c,129,376,photo?"REMOVE PHOTO":"ADD PHOTO",17,dark,1,131);
  left_text(c,328,376,"USE MODEL",17,dark,1,131);
  left_text(c,519,376,"CLEAR",17,dark,1,131);
  if (focus>=0) {
    const auto r=group[focus].rect;
    frame_rect(c,r,gold);
    frame_rect(c,{r.x+2,r.y+2,r.z-4,r.w-4},dark);
  }
}
const char* control_id(Screen screen,int action) {
  switch (screen) {
    case Screen::Title: return action==Play?"versus":action==Help?"keys":"quit";
    case Screen::Rules: return action==Back?"back":action==Save?"save_preset":action==Next?"pick_arena":nullptr;
    case Screen::Arena: return action==Back?"back":action==Next?"confirm":nullptr;
    case Screen::Camera: return action==Shake?"shake":action==Marker?"marker":action==Framing?"framing":action==Motion?"motion":"back";
    case Screen::Results: return action==Rematch?"rematch":action==ChangeRules?"change_rules":action==ChangeArena?"pick_arena":action==Title?"title":nullptr;
    default: return nullptr;
  }
}
void menu_draw(UiCanvas& c,const State& s) {
  if (s.screen==Screen::Roster) return roster_draw(c,s);
  if (s.screen==Screen::Creator) return creator_draw(c,s);
  const auto page=approved_page(s);
  if (const auto* winner=show_winner(s)) {
    const std::vector<uint8_t> actor(c.px,c.px+size_t(c.w)*c.h*4);
    Ui::picture(c,std::string(tournament_art)+"victory.png",{0,0,640,480});
    for (int y=69;y<std::min(c.h,285);++y)
      for (int x=225;x<std::min(c.w,424);++x) {
        const size_t index=(size_t(c.h-1-y)*c.w+x)*4;
        if (actor[index]!=actor[0] || actor[index+1]!=actor[1] || actor[index+2]!=actor[2])
          std::copy_n(actor.data()+index,4,c.px+index);
      }
    const std::string label(tournament_name(s.profiles[winner->profile].id));
    int size=35;
    while (size>15 && hud_named_text_w(tournament_font,size,label)>182.f) --size;
    const float x=324.f-hud_named_text_w(tournament_font,size,label)*.5f;
    const float y=374.f-hud_named_text_h(tournament_font,size)*.5f;
    hud_put_named_text(c.px,c.w,c.h,tournament_font,size,x,y,{1.f,.85f,.47f,1},label,2);
    return;
  }
  const auto group=buttons(s);
  const int focus=menu_focus(s,group);
  if (s.screen==Screen::Arena && s.arenas.size()==8) {
    Ui::picture(c,eight_art+"backing.png",{0,0,640,480});
    for(int i=0;i<8;i++){
      const auto r=group[i].rect;
      Ui::picture(c,eight_art+s.arenas[i].id+".png",r);
      live_label(c,{r.x+6,r.y+109,r.z-17,26},group[i].label,15);
    }
    const auto r=group[focus>=0 && focus<8 ? focus : s.arena].rect;
    Ui::picture(c,eight_art+"focus.png",{r.x-12,r.y-8,r.z+19,r.w+15});
    for(int i=8;i<10;i++){
      auto box=group[i].rect;
      if(i==focus) Ui::picture(c,eight_art+"pointer.png",{box.x-8,box.y+13,21,39});
      box.y-=3;
      live_label(c,box,group[i].label,24);
    }
    return;
  }
  if (s.screen==Screen::Arena) {
    const auto& windows=approved_screen(page).at("preview_windows_xy");
    for (int i=0;i<std::min(10,int(s.arenas.size()));++i) {
      const auto& p=windows[i];
      const float x=p[3][0], y=p[0][1], w=p[1][0].get<float>()-x+2, h=p[3][1].get<float>()-y+2;
      Ui::picture(c,asset_root+"arenas/"+s.arenas[i].id+".png",{x,y,w,h});
    }
    approved_art(c,page,"live_previews");
    for (int i=0;i<std::min(10,int(s.arenas.size()));++i)
      live_label(c,page,"arena_"+(i<9?std::string("0"):std::string())+std::to_string(i+1)+"_id",s.arenas[i].name,14);
    const int active=focus>=0 && group[focus].action>=ArenaFirst && group[focus].action<ArenaFirst+10
      ? group[focus].action-ArenaFirst : s.arena;
    approved_art(c,page,"card_focus_frame",group[active].rect);
  } else if (s.screen==Screen::Camera) {
    scene_preview(c,{410,126,211,203});
    approved_art(c,page,"live_preview");
    if (s.camera_marker) for (const auto* marker:{"preview_marker_down","preview_marker_right","preview_marker_left","preview_marker_up"})
      approved_art(c,page,marker);
  } else if (s.screen==Screen::Paused) {
    fill(c,{0,0,640,480},{.04f,.025f,.08f,.70f});
    approved_art(c,page,"header");
  } else if (s.screen==Screen::Title)
    title_draw(c,page);
  else if (s.screen==Screen::Rules || (s.screen==Screen::Results && !s.results))
    approved_art(c,page,"live_controls");
  else if (s.screen==Screen::Results && s.results && s.winner>=0) {
    // Composite the live 3D winner over the original artwork in its empty inset.
    // The scene pass draws only the actor against a uniform clear colour.
    const std::vector<uint8_t> actor(c.px,c.px+size_t(c.w)*c.h*4);
    approved_art(c,page,"screen");
    for (int y=91;y<std::min(c.h,302);++y)
      for (int x=197;x<std::min(c.w,440);++x) {
        const size_t p=(size_t(c.h-1-y)*c.w+x)*4;
        if (actor[p]!=actor[0] || actor[p+1]!=actor[1] || actor[p+2]!=actor[2])
          std::copy_n(actor.data()+p,4,c.px+p);
      }
  } else approved_art(c,page,"screen");

  if (s.screen==Screen::Keys) {
    for (int i=0;i<int(key_labels.size());++i) {
      const auto r=text_rect(page,"binding_"+std::to_string(i+1));
      const auto k=s.pending_keys.is_array()?s.pending_keys[i].get<int>():key(s,i);
      const std::string value=s.capture_key==i?"Press a key":SDL_GetScancodeName(SDL_Scancode(k));
      const auto tint=focus>=0 && group[focus].action==BindFirst+i?glm::vec4(.64f,.12f,.08f,1):ink;
      Ui::text(c,r.x,r.y+2,key_labels[i],tint,14);
      live_label(c,{r.x+98,r.y,r.z-98,r.w},value,14,tint);
    }
    const std::array<const char*,6> shortcuts{
      "Left mouse: Attack","Right mouse: Special","Down + jump: Drop through",
      "Up + special: Recover","Double-tap a direction: Dash","Escape: Pause or go back"};
    for (int i=0;i<int(shortcuts.size());++i)
      live_label(c,page,"shortcut_"+std::to_string(i+1),shortcuts[i],14);
  }
  if (s.screen==Screen::Controller) {
    const auto rows=controller_rows(s);
    for (int i=0;i<int(rows.size());++i) {
      const bool picked=focus>=0 && group[focus].action==PadScheme+i;
      live_label(c,page,"binding_"+std::to_string(i+1),rows[i],14,picked?glm::vec4(.64f,.12f,.08f,1):ink);
    }
  }
  if (s.screen==Screen::Results && s.results) {
    auto winner=std::find_if(s.fighters.begin(),s.fighters.end(),[&](const Fighter& f){return f.team==s.winner;});
    live_label(c,page,"fighter_name",s.winner<0 || winner==s.fighters.end()?"Draw":
      s.rules.teams?"Team "+std::to_string(s.winner+1):s.profiles[winner->profile].name,24);
  }
  if (s.screen==Screen::Results && !s.results) {
    std::vector<int> order;
    for (int i=0;i<int(s.fighters.size());++i) order.push_back(i);
    std::stable_sort(order.begin(),order.end(),[&](int a,int b){
      const auto& x=s.fighters[a]; const auto& y=s.fighters[b];
      return std::tuple(x.team==s.winner,x.stock,x.ko,x.dealt)>std::tuple(y.team==s.winner,y.stock,y.ko,y.dealt);
    });
    for (int i=0;i<int(order.size());++i) {
      const auto& fighter=s.fighters[order[i]];
      const auto suffix=std::to_string(i+1);
      live_label(c,page,"fighter_"+suffix,s.profiles[fighter.profile].name,19);
      live_label(c,page,"kos_"+suffix,std::to_string(fighter.ko),19);
      live_label(c,page,"falls_"+suffix,std::to_string(fighter.falls),19);
    }
  }
  for (int i=0;i<int(group.size());++i) {
    const auto& b=group[i];
    const bool focused=i==focus;
    if (b.action>=Cpu && b.action<=Items && s.screen==Screen::Rules) {
      const auto& row=approved_screen(page).at("setting_rows")[b.action-Cpu];
      if (focused) artwork_focus_pointer(c,b.rect.x+3,b.rect.y+b.rect.w*.5f);
      live_label(c,ui_rect(row.at("value_bounds_xyxy")),rule_value(s,b.action),19);
    } else if (const auto* id=control_id(s.screen,b.action)) {
      control_draw(c,page,id,focused);
      if (s.screen!=Screen::Camera || b.action==Back) continue;
      const auto& entry=approved_control(page,id);
      change_arrows(c,entry,focused?ivory:ink);
      const std::string value=b.action==Framing?(s.camera_wide?"Wide":"Auto"):
        (b.action==Shake?s.camera_shake:b.action==Marker?s.camera_marker:s.reduce_motion)?"On":"Off";
      live_label(c,ui_rect(entry.at("value_bounds_xyxy")),value,17,focused?ivory:ink);
    } else if (s.screen==Screen::Paused) {
      approved_art(c,page,focused?"focus_blank":"button_blank",b.rect);
      live_label(c,b.rect,b.label,20,focused?ivory:ink);
    } else if (b.action==ApplyKeys) {
      live_label(c,b.rect,b.label,14,focused?glm::vec4(1,.8f,.18f,1):ivory);
    }
  }
}
void special_effect(UiCanvas& c,const State& s,const Fighter& f) {
  if (s.profiles[f.profile].articulated()) return;
  const bool signature = f.action==Action::Signature;
  if ((!signature && f.action!=Action::Special) || f.frame<std::max(0,f.move.start-8)) return;
  static const auto effects = read_json(res_path(asset_root+"ui/special_effects.json"));
  if (!effects.contains("fighters")) return;
  const auto& profile = s.profiles[f.profile];
  static constexpr const char* names[]{"special_neutral","special_side","special_up","special_down"};
  const auto& fighters = effects["fighters"];
  const char* move = names[signature ? 0 : f.variant];
  if (!fighters.contains(profile.id) || !fighters[profile.id].contains(move)) return;
  const auto& fx = fighters[profile.id][move];
  const int fade = fx.value("fade_frames",8);
  const int last = f.move.start+f.move.active;
  if (f.frame > last+fade) return;
  const auto& offset=fx["anchor_from_feet"];
  const auto& size=fx["plane_size_m"];
  const auto& px=fx["slice"];
  glm::vec2 at=project(s,f.p+glm::vec2(f.facing*offset[0].get<float>(),offset[1].get<float>()));
  glm::vec2 extent=glm::vec2(size[0],size[1])*640.f/(s.view_width*(s.camera_wide?1.18f:1.f))*(signature?1.6f:1.f);
  float opacity = f.frame < f.move.start ? .30f : f.frame <= last ? .84f : .84f*(1.f-(f.frame-last)/float(fade));
  if (s.reduce_motion) opacity *= .63f;
  Ui::picture_slice(c,asset_root+"ui/special_effects.png",{px[0],px[1],px[2],px[3]},
                    {at.x-extent.x*.5f,at.y-extent.y*.5f,extent.x,extent.y},opacity,f.facing<0);
}
static constexpr std::array<glm::vec4,8> marker_colors{{
  {1.f,.30f,.31f,1},{.33f,.58f,1.f,1},{1.f,.80f,.28f,1},{.31f,.86f,.40f,1},
  {1.f,.44f,.72f,1},{.30f,.86f,1.f,1},{.73f,.46f,1.f,1},{.75f,.90f,.26f,1}
}};

static void draw_guard_shell(const State& s,int seat) {
  const auto& f=s.fighters[seat];
  if(!f.shield || !f.stock || f.revival || f.stand) return;
  static const Mesh sphere=[] {
    constexpr uint32_t rows=20,cols=40;
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    for(uint32_t i=0;i<=rows;++i) {
      float a=glm::pi<float>()*i/rows;
      for(uint32_t j=0;j<cols;++j) {
        float b=2.f*glm::pi<float>()*j/cols;
        glm::vec3 n{std::sin(a)*std::cos(b),std::sin(a)*std::sin(b),std::cos(a)};
        vertices.push_back(Vertex{n,n,{0,0}});
        if(i==rows) continue;
        uint32_t u=i*cols+j,v=i*cols+(j+1)%cols;
        if(i+1<rows) indices.insert(indices.end(),{u,u+cols,v+cols});
        if(i) indices.insert(indices.end(),{u,v+cols,v});
      }
    }
    return mesh_create(vertices,indices);
  }();
  Material shell;
  shell.glass=shell.plain=shell.unsnapped=true;
  shell.glow=1.f;
  shell.tint=glm::vec3(marker_colors[s.rules.teams?f.team:seat]);
  const float h=s.profiles[f.profile].height;
  const float strength=std::clamp(f.shield_hp/55.f,0.f,1.f);
  const float radius=std::max(h*.63f,.85f)*(.82f+.18f*strength);
  const auto center=glm::translate(glm::mat4(1),{f.p.x,f.p.y+.48f*h,0.f});
  ps1_draw(sphere,shell,glm::scale(center,glm::vec3(radius)));
}

void match_draw(UiCanvas& c,const State& s) {
  const auto& a=s.arenas[s.arena];
  if (s.screen==Screen::Loading) {
    scene_preview(c,{92,17,548,373});
    approved_art(c,"loading","live_preview");
    std::string code=a.id;
    std::transform(code.begin(),code.end(),code.begin(),[](unsigned char ch){return char(std::toupper(ch));});
    live_label(c,"loading","arena_code",code,30);
    return;
  }
  const std::string page="match_hud";
  if (s.on("clock_hud")) {
    const int time=std::max(0,s.rules.minutes*60-(s.elapsed+59)/60);
    const auto clock=std::to_string(time/60)+":"+ (time%60<10 ? "0" : "") + std::to_string(time%60);
    approved_art(c,page,"clock_plate");
    live_label(c,page,"clock",s.sudden>=0?"Tiebreak":clock,26);
  }
  const bool tournament=tournament_hud(s);
  const int total=int(s.fighters.size());
  for (int i=0;i<total;++i) {
    const auto& f=s.fighters[i];
    const auto color=seat_colors[s.rules.teams?f.team:i];
    const auto seat="seat_"+std::to_string(i+1);
    const auto box=element_rect(page,seat);
    if (!tournament && (s.on("stock_hud") || s.on("percent_hud"))) {
      approved_art(c,page,seat);
      if (s.on("percent_hud")) live_label(c,page,seat+"_damage",std::to_string(int(f.percent))+"%",18,ivory);
      if (s.on("stock_hud")) {
        const auto stocks=text_rect(page,seat+"_stocks");
        approved_art(c,page,"stock_pip",{stocks.x,stocks.y+7,12,15});
        live_label(c,{stocks.x+12,stocks.y,stocks.z-12,stocks.w},std::to_string(f.stock),16,ivory);
      }
    }
    if(f.stock && s.profiles[f.profile].id=="f74" && f.percent>=100){
      approved_art(c,page,"clock_plate",{box.x+36,box.y-26,76,27});
      live_label(c,{box.x+44,box.y-24,60,21},"GO!",18,ink);
    }
    if(f.stock && s.profiles[f.profile].id=="f78" && (f.sky.wing || f.charge && f.action==Action::Special)){
      std::string info=f.action==Action::Special && f.charge?(f.variant?"SHADOW":f.charge<16?"FLARE":f.charge<47?"MEGAFLARE":"GIGAFLARE"):"ONE WING";
      approved_art(c,page,"clock_plate",{box.x,box.y-22,149,22});
      live_label(c,{box.x+11,box.y-20,127,18},info,13,ink);
    }
    if(f.stock && s.profiles[f.profile].id=="f77"){
      auto& w=f.bench;
      static const char* grades[]={"WOOD","STONE","IRON","GOLD","GEM"};
      std::string info=std::string(grades[w.level])+" "+std::to_string(w.durability[0])+"/"+std::to_string(w.durability[1])+"/"+std::to_string(w.durability[2]);
      std::string stash;
      for(int i=0;i<7;++i)stash+=std::string(1,"DWSIGXR"[i])+std::to_string(w.stock[i])+" ";
      approved_art(c,page,"clock_plate",{box.x,box.y-42,155,22});
      approved_art(c,page,"clock_plate",{box.x,box.y-21,155,22});
      live_label(c,{box.x+9,box.y-41,137,18},info,12,ink);
      live_label(c,{box.x+8,box.y-20,139,18},stash,10,ink);
    }
    if(f.stock && s.profiles[f.profile].id=="f76"){
      approved_art(c,page,"clock_plate",{box.x,box.y-23,152,24});
      std::string glove=f.glove==0?"RAMRAM":f.glove==1?"MEGAWATT":"DRAGON";
      if(f.dragon_time || f.meter>=100)glove+=" +";
      live_label(c,{box.x+14,box.y-21,124,19},glove,14,ink);
    }
    if(f.stock && s.profiles[f.profile].id=="f73"){
      approved_art(c,page,"clock_plate",{box.x,box.y-23,152,24});
      live_label(c,{box.x+14,box.y-21,124,19},"FEATHERS "+std::to_string(f.feathers)+"/5",14,ink);
    }
    if(f.stock && s.profiles[f.profile].id=="f72"){
      float left=std::clamp(box.x,22.f,462.f);
      float base=std::clamp(box.y-17.f,100.f,456.f);
      auto plate=[&](float y){approved_art(c,page,"clock_plate",{left-21,y-2,196,24});};
      plate(base);
      live_label(c,{left,base,154,17},std::to_string(int(f.mp))+" MP",15,ink);
      if(f.action==Action::Special && f.variant==3 && f.spell<0){
        for(int row=0;row<4;++row){
          int index=f.selection[row];int price=costs[index];
          std::string value=price<0?"ALL":std::to_string(price);
          plate(base-84+20*row);
          live_label(c,{left,base-84+20*row,154,19},(f.cursor==row?"> ":"")+std::string(spells[index])+"  "+value,15,
            f.cursor==row?glm::vec4(.52f,.02f,.09f,1):ink);
        }
      }else if(f.action==Action::Special && f.variant==3 && f.spell>=0){
        plate(base-22);live_label(c,{left,base-22,154,21},spells[f.spell],16,ink);
      }
    }
    if(f.stock && s.profiles[f.profile].id=="f71")Ui::bar(c,box.x+53,box.y+41,83,3,f.spirit_ticks?f.spirit_ticks/1800.f:f.rebellion/100,f.spirit_ticks?mint:color);
    if (!tournament && s.on("signature_meter") && f.stock) Ui::bar(c,box.x+53,box.y+46,83,2,f.meter/100,mint);
    if (f.stock && !f.revival && !f.stand) {
      special_effect(c,s,f);
    }
    if (f.revival>25 && f.stock>=0 && s.ticks>0) {
      auto point=project(s,f.p);
      point.x=std::clamp(point.x,32.f,606.f); point.y=std::clamp(point.y,72.f,tournament ? 329.f : 386.f);
      fitted(c,{point.x-26,point.y-16,52,25},"KO",18,color);
    }
  }

  if (tournament && (s.on("stock_hud") || s.on("percent_hud"))) tournament_damage(c,s);
  if (s.camera_marker) {
    std::array<FighterMarker,8> marker{};
    for (int seat=0;seat<total;++seat) marker[seat]=fighter_marker(s,seat);
    if (total==2 && marker[0].visible && marker[1].visible &&
        std::abs(marker[0].x-marker[1].x)<26 && std::abs(marker[0].y-marker[1].y)<36) {
      const float center=std::clamp((marker[0].x+marker[1].x)*.5f,42.f,598.f);
      const float half=marker[0].x<=marker[1].x ? -13.f : 13.f;
      marker[0].x=center+half;
      marker[1].x=center-half;
    }
    for (int seat=0;seat<total;++seat) if (marker[seat].visible) {
      const auto& point=marker[seat];
      if (tournament) {
        const auto art=seat==0 ? "marker-p1.png" : "marker-p2.png";
        Ui::picture(c,std::string(tournament_art)+art,
                    {std::clamp(point.x-12,15.f,601.f),point.y-42,seat==0?24.f:26.f,seat==0?38.f:39.f});
      } else {
        // Match the generated stock HUD plates while keeping the glyphs bright over arena art.
        const auto color=marker_colors[s.rules.teams?s.fighters[seat].team:seat];
        const auto text=[&](const std::string& glyph,int size,float y) {
          const float x=point.x-hud_named_text_w(tournament_font,size,glyph)*.5f;
          hud_put_named_text(c.px,c.w,c.h,tournament_font,size,x,y,color,glyph,2);
        };
        text("P"+std::to_string(seat+1),14,point.y-37);
        text("\xE2\x96\xBC",17,point.y-22);
      }
    }
  }


  for (const auto& o:s.objects) {
    if (o.owner<0 || o.kind!=Object::Kind::Generic) continue;
    auto p=project(s,o.p);
    fill(c,{p.x-4,p.y-2,8,4},o.owner<0?copper:seat_colors[o.owner]);
  }
  if (s.impact_time>0 && !s.on("hit_flash")) {
    auto point=project(s,s.impact_point);
    float d=s.reduce_motion?3.f:3.f+s.impact_time*.55f;
    fill(c,{point.x-d,point.y-1,d*2,3},ivory);
    fill(c,{point.x-1,point.y-d,3,d*2},copper);
  }
  if (s.rules.hazards && (a.hazard==5 || a.hazard==9)) {
    int p=s.ticks%(a.hazard==5?600:720);
    if (p>0 && p<=72) fitted(c,{176,75,288,24},a.hazard==5?"Wind warning":"Floor sweep warning",17,copper);
    if (p>72 && p<(a.hazard==5?163:109) && s.sudden<0) {
      float x = a.hazard==5?0:(float(p-73)/35*20-10);
      auto at=project(s,{x,.45f});
      if (a.hazard==9) fill(c,{at.x-4,at.y-26,8,23},copper);
      else for(int d:{-1,0,1}) fill(c,{at.x-32.f+d*22,at.y-16.f+d*6,15,2},mint);
    }
  }
  if (s.countdown>0 || s.ticks<28) {
    static constexpr std::array<const char*,4> count{"go","one","two","three"};
    approved_art(c,"countdown",count[std::clamp((s.countdown+59)/60,0,3)]);
  }
  if (s.show_hints && s.elapsed>180 && s.elapsed<1180 && !s.fighters.empty()) {
    const auto& f=s.fighters.front();
    std::string hint=std::abs(f.p.x)>a.ground.back().right?"Aim up + special to recover":
      s.elapsed<650?"Jump with Left Alt or south face":"Shield with Left Shift or LT";
    fitted(c,{134,313,372,26},hint,15,ivory);
  }
}
}

FighterMarker fighter_marker(const State& s,int seat) {
  if (s.screen!=Screen::Match || seat<0 || seat>=int(s.fighters.size())) return {};
  const auto& f=s.fighters[seat];
  if (!f.stock || f.revival || f.stand) return {};
  const auto point=project(s,f.p+glm::vec2(0,s.profiles[f.profile].height+.28f));
  const float floor=tournament_hud(s) ? 333.f : 385.f;
  const bool off=point.x<32 || point.x>608 || point.y<72 || point.y>floor+3;
  if (off && (!s.camera_marker || !s.on("offscreen_marker"))) return {};
  return {std::clamp(point.x,30.f,610.f),std::clamp(point.y,70.f,floor),true};
}

bool scene(const Game& g, View& v, bool inspection) {
  if (!owns(g)) return false;
  const auto& s=*g.platform_fight;
  v.sky={.105f,.16f,.23f}; v.ambient={.46f,.47f,.51f}; v.sun=glm::normalize(glm::vec3(-.2f,1,1)); v.fog={};
  if (s.screen==Screen::Results && s.results && !ko_stage_hold(s)) {
    v.sky={0,1,0};
    v.view=glm::lookAt(glm::vec3(0,0,9),glm::vec3(0),glm::vec3(0,1,0));
    const auto* winner=show_winner(s);
    const float zoom=winner ? victory_scale(s.profiles[winner->profile]) : 84.f;
    v.proj=glm::ortho(-320.f/zoom,320.f/zoom,-240.f/zoom,240.f/zoom,.1f,20.f);
    return true;
  }
  const float dx = s.reduce_motion || !s.camera_shake || !s.on("shake") ? 0 : ((s.shake%2)?1.f:-1.f)*s.shake/7.f*s.view_width/320;
  const bool koi=s.arenas[s.arena].id=="koi_hollow";
  const bool racing=s.arenas[s.arena].id=="redline";
  const bool sunbell=s.arenas[s.arena].id=="sunbell";
  const bool crucible=s.arenas[s.arena].id=="crucible";
  const bool canopy=s.arenas[s.arena].id=="canopy";
  const bool ovation=s.arenas[s.arena].id=="ovation";
  const bool polar=ovation || canopy || crucible || sunbell || s.arenas[s.arena].id=="frostbreak";
  if (polar || racing || koi || s.arenas[s.arena].id == "observatory" || s.arenas[s.arena].id == "sunken_halo") {
    v.sky = {.34f,.46f,.87f};
    v.ambient = {.33f,.35f,.43f};
    v.sun = glm::normalize(glm::vec3(-.57f,1,.45f));
    if (s.arenas[s.arena].id == "sunken_halo") {
      v.sky={.035f,.18f,.20f};
      v.ambient={.52f,.52f,.54f};
      v.sun=glm::normalize(glm::vec3(-.3f,.72f,.86f));
    }
    if (koi) {
      v.sky={.024f,.071f,.114f};
      v.ambient={.39f,.42f,.51f};
      v.snap_off=true; // keep fine relief on the leaves stable at match resolution
      v.fog={30.f,52.f,.21f};
      for (int j=0;j<4;++j)
        v.lights.push_back({{2.77f+j*1.86f,4.87f,-11.4f},{6.15f,2.39f,.74f},4.6f});
      v.sun=glm::normalize(glm::vec3(-.38f,.67f,1));
    }
    if (racing) {
      v.sky={.89f,.72f,.64f};
      v.ambient={.54f,.50f,.53f};
      v.sun=glm::normalize(glm::vec3(-.51f,.78f,.69f));
      v.fog={31.f,69.f,.62f};
      v.snap_off=true;
    }
    if (ovation) {
      v.sky={.026f,.014f,.134f};
      v.ambient={.72f,.71f,.82f};
      v.sun=glm::normalize(glm::vec3(.22f,.65f,.95f));
      v.snap_off=true;
      v.fog={36.f,64.f,.33f};
      for(float side:{-1.f,1.f})
        v.lights.push_back({{side*7.6f,3.24f,-16.f},{1.4f,.92f,2.7f},6.1f});
    } else if (canopy) {
      v.sky={.46f,.89f,.88f};
      v.ambient={.49f,.56f,.54f};
      v.sun=glm::normalize(glm::vec3(-.36f,.84f,.69f));
      v.snap_off=true;
      v.fog={37.f,79.f,.76f};
      v.lights.push_back({{-6.15f,2.87f,-21.15f},{5.6f,5.4f,2.9f},6.5f});
      v.lights.push_back({{5.7f,2.42f,-24.4f},{6.1f,5.8f,3.6f},7.2f});
      v.lights.push_back({{-2.71f,1.36f,-35.1f},{3.2f,3.7f,1.8f},5.5f});
    } else if (crucible) {
      v.sky={.045f,.112f,.12f};
      v.ambient={.55f,.52f,.49f};
      v.sun=glm::normalize(glm::vec3(.29f,.79f,.58f));
      v.snap_off=true;
      v.fog={38.f,82.f,.52f};
      const float t=s.reduce_motion?0.f:s.ticks/60.f;
      v.lights.push_back({{-6.41f,2.63f,-12.5f},glm::vec3(7.12f,2.04f,.31f)*(1.f+.14f*std::sin(6*t)),4.8f});
      v.lights.push_back({{8.58f,1.1f,-15.75f},{2.7f,1.f,.31f},6.8f});
      v.lights.push_back({{0,-2.39f,2.1f},glm::vec3(2.3f,.65f,.09f)*(1.f+.1f*std::sin(t*5.1f)),2.46f});
    } else if (sunbell) {
      v.sky={.97f,.65f,.57f};
      v.ambient={.60f,.55f,.59f};
      v.sun=glm::normalize(glm::vec3(-.39f,.85f,1));
      v.fog={34.f,94.f,.55f};
      v.snap_off=true;
    } else if (polar) {
      v.sky={.085f,.26f,.5f};
      v.ambient={.41f,.47f,.61f};
      v.sun=glm::normalize(glm::vec3(-.45f,.79f,.48f));
      v.snap_off=true;
      v.fog={56.f,96.f,.22f};
      const float t=s.reduce_motion?0.f:s.ticks/60.f;
      v.lights.push_back({{-9.25f,-.48f,-34.3f},glm::vec3(2.9f,1.42f,.31f)*(1.08f+.63f*std::cos(t*1.35f)),4.f});
    }
    const glm::vec3 focus{s.camera.x+dx,s.camera.y-(ovation?-1.22f:canopy?-.91f:polar?.29f:racing?1.36f:koi?2.24f:.8f),0};
    const glm::vec3 offset = inspection ? glm::vec3(10,koi?12:11,27) : glm::vec3(0,(polar || racing)?6.f:koi?3.8f:5.f,28);
    const float w = s.view_width * ((polar || racing)?(s.camera_wide?.555f:.47f):koi?(s.camera_wide?.545f:.435f):(s.camera_wide ? .56f : .45f));
    v.view = glm::lookAt(focus+offset,focus,{0,1,0});
    v.proj = glm::ortho(-w,w,-w*.75f,w*.75f,.1f,140.f);
    return true;
  }
  const float w=s.view_width*(s.camera_wide?.59f:.5f), h=w*.75f;
  v.view=glm::lookAt(glm::vec3(s.camera.x+dx,s.camera.y,28),{s.camera.x+dx,s.camera.y,0},{0,1,0});
  v.proj=glm::ortho(-w,w,-h,h,.1f,90.f);
  return true;
}
static void render_move_effects(const State& s) {
  for(auto& f:s.fighters)if(s.profiles[f.profile].id=="f78"){
    auto& z=f.sky;
    auto fx=[&](const char* key,glm::vec2 pos,float size){
      suit_effect(s.profiles[f.profile],key,glm::translate(glm::mat4(1),glm::vec3(pos,.34f)),size);
    };
    if(z.flight || z.burst){
      bool blast=z.burst && z.fire_age>=(z.tier==2?7:z.tier?10:3);
      fx(blast?"burst":z.tier==2?"giga":z.tier?"mega":"flare",z.flare,blast?(.84f+.68f*z.tier):1);
    }
    if(z.surge)fx("surge",z.shadow,1);
    if(z.host>=0 && z.orbs)for(int k=0;k<z.orbs;++k){
      float phi=.098f*s.ticks+6.283185f*k/z.orbs;
      fx(z.timer<=4 && !k?"burst":"spark",s.fighters[z.host].p+glm::vec2(1.1f*std::cos(phi),1+.63f*std::sin(phi)),.82f);
    }
  }
  for(auto& f:s.fighters)if(s.profiles[f.profile].id=="f77"){
    auto& p=s.profiles[f.profile];auto& w=f.bench;
    auto draw=[&](std::string key,glm::vec2 pos,float z,float scale=1){
      suit_effect(p,key.c_str(),glm::translate(glm::mat4(1),glm::vec3(pos,z)),scale);
    };
    if(w.bench_hp>0)draw("table",w.table,-.52f);
    for(auto& tile:w.tiles)if(tile.life && (tile.life>24 || tile.life%6<4))draw("block"+std::to_string(tile.kind),tile.pos,-.02f);
    if(w.fuse){
      draw("tnt",w.box,.16f);
      if(w.wired){
        draw("plate",w.pad,.24f);auto v=w.box-w.pad;
        suit_effect(p,"trail",glm::scale(glm::rotate(glm::translate(glm::mat4(1),glm::vec3(w.pad,.17f)),std::atan2(v.y,v.x),{0,0,1}),{glm::length(v),1,1}),1);
      }
    }
    if(w.spark)draw("burst",w.box+glm::vec2(0,.62f),.4f,1.83f);
    if(w.anvil)draw("anvil",w.weight-glm::vec2(0,.55f*std::clamp(w.weight.y*2.f,0.f,1.f)),.1f);
    if(w.cart_ticks){
      draw("cart",w.cart,.15f);
      if(w.rail)for(int j=-1;j<2;++j)draw(w.powered?"power":"rail",w.cart+glm::vec2(j*.8f,0),.04f);
    }
  }
  for (const auto& o:s.objects) {
    if (o.kind==Object::Kind::Generic || o.pulse_tick<=-680) continue;
    auto at=glm::translate(glm::mat4(1),glm::vec3(o.p,.12f));
    if (o.v.x<0) at=glm::rotate(at,glm::pi<float>(),glm::vec3(0,1,0));
    at=glm::rotate(at,std::atan2(o.v.y,std::abs(o.v.x)),glm::vec3(0,0,1));
    if(o.kind==Object::Kind::CutWave){
      suit_effect(s.profiles.at(o.source_profile),"streak",at,1.49f);
      continue;
    }
    if(o.kind==Object::Kind::LobEgg || o.kind==Object::Kind::PoundStar){
      const auto& source=s.profiles.at(o.source_profile);
      auto turn=glm::rotate(at,o.age*.18f,{0,0,1});
      if(o.kind==Object::Kind::PoundStar)suit_effect(source,"star",turn,1);
      else if(o.pulse_tick>=0)suit_effect(source,"shards",turn,1.43f-.12f*o.life);
      else suit_effect(source,"egg",turn,.46f);
      continue;
    }
    if(o.kind==Object::Kind::SolarSeed || o.kind==Object::Kind::SolarComet){
      auto& source=s.profiles.at(o.source_profile);
      if(o.kind==Object::Kind::SolarComet)suit_effect(source,"comet",at,o.pressure?1.39f:1.f);
      else if(o.age>=36){suit_effect(source,"pulse",at,1.64f);suit_effect(source,"wake",at,1.2f);}
      else suit_effect(source,"orb",at,1+.11f*std::sin(o.age*.48f));
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f48"){
      suit_effect(s.profiles.at(o.source_profile),"bit",glm::rotate(at,.27f*o.age,{0,0,1}),1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f45"){
      auto& p=s.profiles.at(o.source_profile);
      const char* key=o.pressure==10?"burst":o.pressure==9?"helper":o.pressure==8?"chip":o.pressure>=6?"tree":o.pressure==5?"sapling":o.pressure==3?"pot":"pellet";
      if(o.pressure==7)at=glm::rotate(at,-o.v.x*std::min(1.53f,o.age*.093f),{0,0,1});
      if(o.pressure==9 && o.v.x<0)at=glm::rotate(at,glm::pi<float>(),{0,1,0});
      suit_effect(p,key,at,o.pressure==6?std::min(1.f,.18f+.1f*o.age):1.f);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f43"){
      auto& p=s.profiles.at(o.source_profile);
      if(o.pressure==1)suit_effect(p,"arc",glm::rotate(at,o.age*.38f,{0,0,1}),1);
      else if(!o.pressure)suit_effect(p,"bolt",glm::rotate(at,std::atan2(o.v.y,o.v.x),{0,0,1}),1);
      else suit_effect(p,o.pressure==4?"puff":"orb",at,o.pressure==4?1.73f:1.f);
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f40"){
      const char* colors[]={"red","yellow","blue","white","purple"};
      suit_effect(s.profiles.at(o.source_profile),colors[std::clamp(int(o.pressure),0,4)],glm::translate(at,{0,-.22f,o.pulse_tick>=0?.58f:.18f}),1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f38"){
      suit_effect(s.profiles.at(o.source_profile),"spring",at,1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f31"){
      auto& p=s.profiles.at(o.source_profile);
      suit_effect(p,o.pressure==4?"burst":o.pressure==3?"tile":o.pressure==1?"comet":"orb",o.pressure==3?glm::translate(at,{0,-.19f,0}):at,o.pressure==4?1.37f:1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f29"){
      suit_effect(s.profiles.at(o.source_profile),"pulse",at,1+o.pressure/125.f);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f20"){
      suit_effect(s.profiles.at(o.source_profile),"pulse",at,1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f18"){
      auto& p=s.profiles.at(o.source_profile);
      if(o.overdrive)suit_effect(p,"trail",at,1.39f);
      suit_effect(p,"capsule",glm::rotate(at,o.age*(o.overdrive?.073f:.19f),{0,0,1}),o.overdrive?3.4f:1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f16"){
      suit_effect(s.profiles.at(o.source_profile),"shard",at,1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f15"){
      auto& p=s.profiles.at(o.source_profile);
      auto ground=glm::translate(at,{0,-.16f,0});
      suit_effect(p,"chunk",ground,1);suit_effect(p,"trail",ground,1);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f13"){
      suit_effect(s.profiles.at(o.source_profile),o.pressure<0?"peach":"turnip",at,1+.05f*std::max(0.f,o.pressure));continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f10"){
      auto& p=s.profiles.at(o.source_profile);
      if(o.pressure==1)suit_effect(p,"flash",at,o.overdrive?2.7f:.76f+o.age*.012f);
      if(o.pressure==2)suit_effect(p,"fire",glm::translate(at,{0,o.overdrive?-.71f:-.23f,0}),o.overdrive?1.1f:.39f);
      if(o.pressure==3){
        suit_effect(p,"tail",glm::translate(at,{-1,0,0}),1);suit_effect(p,"thunder",at,1);
      }
      if(o.pressure==4)suit_effect(p,"meteor",at,1);
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f08"){
      suit_effect(s.profiles.at(o.source_profile),"spark",at,1.24f);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f07"){
      suit_effect(s.profiles.at(o.source_profile),"ray",at,1.23f);continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f75"){
      suit_effect(s.profiles.at(o.source_profile),"star",at,o.pressure>1?2.13f:1.4f);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f74"){
      suit_effect(s.profiles.at(o.source_profile),"wave",glm::translate(at,{0,-.36f,0}),1.09f);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f73"){
      const auto& source=s.profiles.at(o.source_profile);
      const char* part=o.pressure==4?"spring":o.pressure==3?"rear":"egg";
      suit_effect(source,part,glm::rotate(at,o.pressure==4?0.f:.13f*o.age,{0,0,1}),o.pressure==4?1.58f:1.14f);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f72"){
      auto& source=s.profiles.at(o.source_profile);
      suit_effect(source,"fire",glm::rotate(at,.18f*o.age,{0,0,1}),.73f+.3f*o.pressure);
      if(o.pressure==2)suit_effect(source,"fire",glm::translate(at,{-.29f,.26f,.08f}),.97f);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f71"){
      auto& source=s.profiles.at(o.source_profile);
      suit_effect(source,"orb",glm::rotate(at,o.age*.17f,{0,0,1}),o.pressure==2?1.55f:.84f);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f70"){
      auto& source=s.profiles.at(o.source_profile);
      if(o.pressure==2)suit_effect(source,"cloud",glm::translate(at,{0,0,-.48f*o.radius}),o.radius);
      else suit_effect(source,"ball",glm::rotate(at,.094f*o.age,{0,0,1}),1);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f68"){
      auto& source=s.profiles.at(o.source_profile);
      if(o.pressure==4){
        float lift=o.pulse_tick<0?-.52f:0.f;
        suit_effect(source,"lloid",glm::translate(at,{0,lift,0}),1);
        if(o.pulse_tick>0)suit_effect(source,"puff",at,o.pulse_tick>16?1.34f:.54f);
      }else suit_effect(source,o.pressure==3?"pot":"pellet",glm::rotate(at,.17f*o.age,{0,0,1}),1);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f67"){
      auto at=glm::translate(glm::mat4(1),glm::vec3(o.p,.42f));
      bool crown=o.pressure==1 || o.pressure==2;
      if(crown)at=glm::rotate(at,o.age*.39f,{0,1,0});
      suit_effect(s.profiles.at(o.source_profile),crown?"crown":"orb",at,crown?1.43f:1);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).relic()){
      const auto attr=trap_attribute(o,s.profiles.at(o.source_profile));
      bool burning=attr!=TrapAttribute::None;
      auto at=glm::translate(glm::mat4(1),glm::vec3(o.p,.23f));
      if(burning)at=glm::translate(at,{0,-.43f,0});
      else at=glm::rotate(at,o.age*.29f,{0,0,1});
      suit_effect(s.profiles.at(o.source_profile),burning?(attr==TrapAttribute::Aura?"aura":"fire"):o.pressure==3?"flask":o.pressure==1?"cross":"axe",at,burning?1+.11f*std::sin(o.age*.7f):1);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f65"){
      auto flame=glm::translate(glm::mat4(1),glm::vec3(o.p,.23f));
      suit_effect(s.profiles.at(o.source_profile),"plasma",glm::rotate(flame,o.age*.31f,{0,0,1}),.82f+.32f*o.pressure);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f64"){
      auto splash=glm::translate(glm::mat4(1),glm::vec3(o.p,.23f));
      suit_effect(s.profiles.at(o.source_profile),"drop",glm::rotate(splash,o.age*.31f,{0,0,1}),.8f+o.pressure);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f63"){
      auto flash=glm::translate(glm::mat4(1),glm::vec3(o.p,.23f));
      suit_effect(s.profiles.at(o.source_profile),"spark",glm::rotate(flash,o.age*.34f,{0,0,1}),.48f+.4f*o.pressure);
    }else     if(o.kind==Object::Kind::Wave && s.profiles.at(o.source_profile).id=="f62"){
      auto orb=glm::translate(glm::mat4(1),glm::vec3(o.p,.23f));
      suit_effect(s.profiles.at(o.source_profile),"orb",glm::rotate(orb,o.age*.25f,{0,0,1}),.8f+.52f*o.pressure);
    }else     if((o.kind==Object::Kind::Wave || o.kind==Object::Kind::FlareWave) && s.profiles.at(o.source_profile).id=="f61"){
      const auto& cloud=s.profiles.at(o.source_profile);
      auto wave=glm::translate(glm::mat4(1),glm::vec3(o.p,.22f));
      if(o.v.x<0)wave=glm::rotate(wave,glm::pi<float>(),{0,1,0});
      suit_effect(cloud,"beam",wave,o.kind==Object::Kind::Wave?.86f:1.14f);
      if(o.pulse_tick>=0)suit_effect(cloud,"burst",glm::rotate(wave,o.age*.21f,{0,0,1}),.82f);
    }else if(o.kind==Object::Kind::Wave || o.kind==Object::Kind::FlareWave || o.kind==Object::Kind::GrandWave){
      bool big=o.kind==Object::Kind::GrandWave;
      suit_effect(s.profiles.at(o.source_profile),o.kind==Object::Kind::FlareWave?"flame":"chi",at,(big?2.36f:1.f+.13f*o.pressure)*(1+.065f*std::sin(o.age*.8f)));
      if(big || o.pulse_tick>=0)suit_effect(s.profiles.at(o.source_profile),"stream",glm::rotate(at,o.age*.31f,glm::vec3(0,0,1)),big?1.25f:.58f);
    } else if(o.kind==Object::Kind::TrickCan || o.kind==Object::Kind::Clay || o.kind==Object::Kind::Guest){
      const auto& art=s.profiles.at(o.source_profile);
      at=glm::translate(glm::mat4(1),glm::vec3(o.p,.28f));
      if(o.kind==Object::Kind::Guest){
        if(o.reflections<0)at=glm::rotate(at,glm::pi<float>(),glm::vec3(0,1,0));
        int j=std::clamp(int(o.pressure),0,4);
        const int delay[]={17,21,25,31,19};
        int t=o.age-delay[j];
        suit_effect(art,("guest"+std::to_string(j)).c_str(),glm::rotate(at,t>=0 && t<7?.15f:0.f,glm::vec3(0,0,1)),1);
        if(t>=0 && t<7)for(int i=1;i<=5;++i)
          suit_effect(art,"spark",glm::translate(at,{i*.7f,.14f,0}),i==1?.56f:.17f);
      }else if(o.kind==Object::Kind::TrickCan)
        suit_effect(art,o.pulse_tick>=7?"spark":"can",glm::rotate(at,o.age*.18f,glm::vec3(0,0,1)),1);
      else {
        if(o.pulse_tick<17)suit_effect(art,"clay",glm::rotate(at,o.age*.23f,glm::vec3(0,1,0)),1);
        if(o.pulse_tick>=0)suit_effect(art,"flash",glm::rotate(at,o.age*.24f,glm::vec3(0,0,1)),o.pulse_tick>=17?1.22f:.77f);
      }
    } else if(o.kind==Object::Kind::ClownOrb || o.kind==Object::Kind::Walker || o.kind==Object::Kind::Buggy){
      auto& art=s.profiles.at(o.source_profile);
      if(o.kind==Object::Kind::ClownOrb)suit_effect(art,"orb",at,1+.24f*o.pressure);
      else if(o.pulse_tick>=8)suit_effect(art,"burst",at,o.kind==Object::Kind::Buggy?1.38f:1);
      else if(o.kind==Object::Kind::Buggy)suit_effect(art,"buggy",glm::translate(glm::mat4(1),glm::vec3(o.p.x,o.p.y-.23f,.12f)),1);
      else {
        suit_effect(art,"walker",at,1);
        for(int k:{-1,1})suit_effect(art,"step",glm::rotate(glm::translate(at,{0,-.07f,k*.09f}),k*.66f*std::sin(o.age*.51f),glm::vec3(0,0,1)),1);
      }
    } else if(o.kind==Object::Kind::Ruin) {
      suit_effect(s.profiles.at(o.source_profile),o.pressure>0?"tome":"ruin",at,1);
    } else if(o.kind==Object::Kind::Volt || o.kind==Object::Kind::Kindle) {
      suit_effect(s.profiles.at(o.source_profile),o.kind==Object::Kind::Kindle?"fire":"volt",at,o.kind==Object::Kind::Kindle?1:.66f+.21f*o.pressure);
    } else if(o.kind==Object::Kind::Fruit || o.kind==Object::Kind::Hydrant || o.kind==Object::Kind::Pad) {
      const auto& art=s.profiles.at(o.source_profile);
      if(o.kind==Object::Kind::Fruit)suit_effect(art,("fruit"+std::to_string(int(o.pressure))).c_str(),at,1);
      else if(o.kind==Object::Kind::Pad)suit_effect(art,o.pressure>=3?"pad3":o.pressure>=2?"pad2":"pad1",at,1);
      else {
        at=glm::translate(glm::mat4(1),glm::vec3(o.p,.16f));
        if(o.pulse_tick==-2)at=glm::rotate(at,.33f*o.age,{0,0,1});
        suit_effect(art,"hydrant",at,1);
        if((o.pulse_tick>=40 && o.pulse_tick<=54) || (o.pulse_tick>=98 && o.pulse_tick<=112))
          suit_effect(art,"water",at,1);
      }
    } else if(o.kind==Object::Kind::Gleam || o.kind==Object::Kind::Corona) {
      suit_effect(s.profiles.at(o.source_profile),o.kind==Object::Kind::Gleam?"gleam":"corona",at,.93f+.14f*std::sin(o.age*.8f));
    } else if(o.kind>=Object::Kind::Prism) {
      using K=Object::Kind;
      const char* key=o.kind==K::Pillar?"pillar":o.kind==K::Comet?"comet":o.kind==K::Veil?"veil":
        o.kind==K::Flash || o.kind==K::Spark?"flash":o.kind==K::Drop || o.kind==K::Petal?"petal":"orb";
      if(o.pulse_tick>=0 && o.kind!=K::Pillar) key="flare";
      suit_effect(s.profiles.at(o.source_profile),key,at,o.kind==K::Prism?.67f+.77f*o.pressure:1);
    } else if (o.kind==Object::Kind::Gale || o.kind==Object::Kind::Chakram || o.kind==Object::Kind::EdgeWave || o.kind==Object::Kind::LightDisc) {
      if (!s.reduce_motion && o.kind!=Object::Kind::EdgeWave)
        at=glm::rotate(at,o.age*.34f,o.kind==Object::Kind::Gale?glm::vec3(0,1,0):glm::vec3(0,0,1));
      suit_effect(s.profiles.at(o.source_profile),o.kind==Object::Kind::Gale?"gale":o.kind==Object::Kind::Chakram?"ring":o.kind==Object::Kind::EdgeWave?"edge":"light",at,1);
    } else if (o.kind==Object::Kind::ShotPut) {
      suit_effect(s.profiles.at(o.source_profile),"shot",at,1);
    } else if (o.kind==Object::Kind::WaterStar || o.kind==Object::Kind::Jet) {
      if (o.kind==Object::Kind::WaterStar && !s.reduce_motion) at=glm::rotate(at,o.age*.45f,{0,0,1});
      suit_effect(s.profiles.at(o.source_profile),o.kind==Object::Kind::Jet?"jet":"star",at,.72f+o.pressure*.65f);
    } else if (o.kind==Object::Kind::FireArrow || o.kind==Object::Kind::ReturningArc ||
        o.kind==Object::Kind::Bomb || o.kind==Object::Kind::Bloom) {
      const auto& source=s.profiles.at(o.source_profile);
      if (o.kind==Object::Kind::ReturningArc && !s.reduce_motion)
        at=glm::rotate(at,o.age*.49f,{0,0,1});
      suit_effect(source,o.kind==Object::Kind::FireArrow?"arrow":o.kind==Object::Kind::ReturningArc?"boomerang":
        o.kind==Object::Kind::Bomb?"bomb":"bloom",at,o.kind==Object::Kind::Bloom?.82f+.025f*o.age:1.f);
    } else if (o.kind==Object::Kind::Pulse) {
      if (o.source_profile<0 || o.source_profile>=int(s.profiles.size())) continue;
      const auto& p=s.profiles[o.source_profile];
#include "platform_fight_kit_objects.inc"
      if (!s.reduce_motion && p.id!="f12") at=glm::rotate(at,o.age*.22f,{1,0,0});
      suit_effect(p,"pulse",at,o.overdrive?2.25f:.64f+o.pressure*.62f);
      if (o.overdrive) suit_effect(p,"wake",at,1.34f);
    } else if (o.kind==Object::Kind::Ember) {
      if (!s.reduce_motion) at=glm::rotate(at,o.age*.27f,glm::vec3(1,0,0));
      kit_draw("ember",at,1.18f);
    } else {
      const int count=std::clamp(1+o.age/3,1,5);
      for (int j=0;j<count;++j) {
        auto jet=glm::translate(at,{-j*.47f,.025f*std::sin((o.age-j)*.52f),0});
        kit_draw("spray",jet,(.86f+o.pressure*.42f)*(1-j*.11f));
      }
    }
  }
}
// A move-list still uses the gameplay renderer at a specified clip key, with no AI or input simulation.
void render_move_pose(const State& s,const std::string& clip,int frame) {
  if (s.fighters.size()>1 && s.fighters[1].stock) actor_draw(s,s.fighters[1],false);
  actor_draw(s,s.fighters.front(),clip=="win",clip,frame);
  render_move_effects(s);
}

void render(const Game& g, bool inspection) {
  if (!owns(g)) return;
  const auto& s=*g.platform_fight;
  const bool stage_hold=ko_stage_hold(s);
  if (s.screen==Screen::Results && s.results && s.winner>=0 && !stage_hold) {
    if (const auto* winner=show_winner(s)) {
      victory_actor(s,*winner);
      return;
    }
    for (const auto& f:s.fighters) if (f.team==s.winner) {
      Fighter actor{};
      actor.profile=f.profile;
      actor.p={0,-.66f};
      actor.ko=f.ko;
      const auto& winner_profile=s.profiles[f.profile];
      const bool paired=winner_profile.companion()&&s.on("fighter_companion");
      if(paired)actor.p.x=-.24f;
      actor_draw(s,actor,true);
      if(paired)draw_mochi(winner_profile.preview_dir.empty()?asset_root+"fighters/":winner_profile.preview_dir,"win",{.56f,-.66f},-1,float(s.ticks),1.f);
      break;
    }
    return;
  }
  if (s.screen==Screen::Title || s.screen==Screen::Arena || s.screen==Screen::Roster || s.screen==Screen::Rules ||
      (s.screen==Screen::Results && !stage_hold) || s.screen==Screen::Creator || s.screen==Screen::Keys && s.keys_from==Screen::Title) return;
  const auto& a=s.arenas[s.arena];
  if(a.id=="ovation"){
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/ovation/" : "res://work/competitive-eight/ovation/preview/";
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto at=[](float x,float y,float z,float r=1.f){
      return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(r));
    };
    auto draw=[&](const char* name,const glm::mat4& m){
      if(const Model* model=load_glb(root+name,Json::object()))model_draw(*model,m);
    };
    draw("stands.glb",at(0,0,0));
    for(float side:{-1.f,1.f}){
      draw("tower.glb",glm::rotate(at(8.57f*side,2.08f,-21.f),-.23f*side,{0,0,1}));
      draw("light.glb",at(1.62f*side,.58f,-9.f));
      const float swing=side*(.39f+.24f*std::sin(.61f*t));
      draw("beam.glb",glm::rotate(at(1.62f*side,.94f,-9.f),-swing,{0,0,1}));
    }
    if(const Model* fans=load_glb(root+"fans.glb",Json::object())){
      std::map<int,glm::mat4> pose;
      for(int i=0;i<int(fans->nodes.size());++i){
        const auto& n=fans->nodes[i];
        float wave=std::sin(4.65f*t+.61f*i);
        pose[i]=at(0,.084f*std::max(0.f,wave),0)*node_local(n);
      }
      model_draw(*fans,at(0,0,0),&pose);
    }
    if(const Model* paper=load_glb(root+"foil.glb",Json::object())){
      for(int j=0;j<128;j++){
        const float q=std::fmod(.148f*t+.618034f*j,1.f);
        float x=7.8f*std::sin(j*51.623f)+.41f*std::sin(j+t*1.82f);
        float y=8.68f-5.81f*q;
        float scale=(.49f+.35f*std::cos(1.68f*j))*std::min(1.f,7.f*(1-q));
        model_draw(*paper,glm::rotate(at(x,y,-12.9f+.23f*std::cos(j*3.2f),scale),j+t*3.5f,glm::normalize(glm::vec3(.7f,.3f,1))));
      }
    }
    draw("deck.glb",at(0,0,0));
  } else if(a.id=="canopy"){
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/canopy/" : "res://work/competitive-eight/canopy/preview/";
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto at=[](float x,float y,float z,float r=1.f){
      return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(r));
    };
    auto draw=[&](const char* name,const glm::mat4& m){
      if(const Model* model=load_glb(root+name,Json::object()))model_draw(*model,m);
    };
    draw("mist.glb",at(0,-7.2f,-61.5f,1.f));
    draw("grove.glb",at(0,-6.37f,-48,1.03f));
    draw("pool.glb",at(.37f*std::sin(t*.74f),-7.74f+.078f*std::sin(t*1.4f),-3));
    for(int j=0;j<4;++j){
      const float x=j==0?-7.94f:j==1?7.23f:j==2?-3.21f:12.28f;
      const float z=j==0?-24.f:j==1?-28.f:j==2?-36.f:-31.f;
      const float y=j==0?1.04f:j==1?.04f:j==2?.91f:-1.37f;
      const float scale=j==2?.93f:j==1?1.29f:j==3?.89f:1.14f;
      if(const Model* bluff=load_glb(root+"bluff.glb",Json::object())){
        std::map<int,glm::mat4> growth;
        for(int i=0;i<int(bluff->nodes.size());++i){
          const auto& n=bluff->nodes[i];
          float angle=0.f;
          if(n.name=="Outcrop"||n.name=="Ferns")angle=j==1?-.48f:j==2?.68f:j==3?.16f:0.f;
          if(n.name=="Plumes"||n.name=="Vines")angle=.61f*j;
          growth[i]=glm::rotate(glm::mat4(1),angle,{0,1,0})*node_local(n);
        }
        model_draw(*bluff,at(x,y,z,scale),&growth);
      }
      const float front=z+scale*2.65f;
      if(const Model* falls=load_glb(root+"cascade.glb",Json::object())){
        std::map<int,glm::mat4> flow;
        for(int i=0;i<int(falls->nodes.size());++i){
          const auto& n=falls->nodes[i];
          const float wave=t*3.47f+1.83f*i+j;
          flow[i]=glm::scale(at(.022f*std::sin(wave),0,0),{1.f,1.f+.047f*std::cos(wave),1.f})*node_local(n);
        }
        model_draw(*falls,at(x,y+.43f,front,scale),&flow);
      }
      for(int i=0;i<37;++i){
        float q=std::fmod(.71f*t+.3819f*i+.37f*j,1.f);
        float u=.84f*std::sin(i*6.73f+j);
        float h=i<16?y+.35f-q*(y+7.94f):-7.78f+q*(1-q)*3.62f;
        draw("spray.glb",at(x+u*scale*(1+.62f*q),h,front+.83f+q*.94f,.44f+.4f*std::sin(3.14159f*q)));
      }
    }
    for(float dir:{-1.f,1.f}){
      for(int j=0;j<4;++j){
        float x=dir*(11.39f+.68f*(j%2));
        float y=j==0?8.35f:j==1?7.69f:j==2?-2.33f:-3.38f;
        auto base=at(x,y,-4.41f-j*.3f,j%2?1.37f:1.14f);
        draw("palm.glb",glm::rotate(base,dir*(j<2?1.28f:-1.14f)+.041f*std::sin(t*1.51f+j),{0,0,1}));
      }
    }
    if(const Model* bird=load_glb(root+"macaw.glb",Json::object())){
      for(int j=0;j<4;++j){
        std::map<int,glm::mat4> pose;
        float phase=9.25f*t+j*1.84f;
        for(int i=0;i<int(bird->nodes.size());++i){
          const auto& n=bird->nodes[i];
          if(n.name=="Port"||n.name=="Starboard"){
            const float angle=(n.name=="Port"?1.f:-1.f)*(.4f+.62f*std::sin(phase));
            pose[i]=glm::rotate(at(0,.051f,0),angle,{1,0,0})*at(0,-.051f,0)*node_local(n);
          }
        }
        float x=std::fmod(12.6f+t*1.92f-j*1.59f,29.f)-14.5f;
        const auto flight=at(x,3.59f+.26f*std::sin(t+j*1.24f)+.13f*j,-14.5f-j*.46f,.84f-.068f*j);
        model_draw(*bird,glm::rotate(flight,-.6f,{0,1,0}),&pose);
      }
    }
    draw("deck.glb",at(0,0,0));
  } else if (a.id=="crucible") {
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/crucible/" : "res://work/competitive-eight/crucible/preview/";
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto at=[](float x,float y,float z,float scale=1.f){
      return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(scale));
    };
    auto draw=[&](const char* file,const glm::mat4& m){
      if (const Model* model=load_glb(root+file,Json::object())) model_draw(*model,m);
    };
    draw("cave.glb",at(0,0,0));
    draw("lava.glb",at(.42f*std::sin(t*.71f),.098f*std::cos(t*1.77f),0));
    draw("mill.glb",at(-7.62f,-3.43f,-16.5f,1.13f));
    draw("mill.glb",at(10.36f,-5.66f,-19.6f,1.16f));
    draw("wheel.glb",glm::rotate(at(7.35f,2.71f,-12.8f),-.22f*t,{0,0,1}));
    draw("ladle.glb",at(-6.44f,1.98f,-14));
    draw("pour.glb",glm::scale(at(-6.2140f,0.8304f,-13.6107f),{1.f+.038f*std::sin(6*t),1.29f,1.f}));
    for(int j=0;j<40;++j){
      float f=std::fmod(t*.31f+j*.277f,1.f);
      const float x=(j%2?-1.f:1.f)*(2.11f+std::fmod(j*3.178f,8.45f)+.24f*std::sin(t+j));
      draw("spark.glb",at(x,-8.84f+f*7.9f,-7,.43f*std::sin(f*3.14159f)));
    }
    for(int j=0;j<9;++j){
      float u=std::fmod(j*.618f+t*.34f,1.f);
      draw("spark.glb",at(-5.51f+.4f*std::sin(6*u+j),-.04f+u*.77f,-13,.74f*(1-u)));
    }
    for(int j=0;j<5;++j) {
      float u=std::fmod(.2f*j+t*.126f,1.f);
      draw("smoke.glb",at(-9.89f+.52f*u,2.1f+3.67f*u,-17,.98f*std::sin(3.14159f*u)));
    }
    draw("deck.glb",at(0,0,0));
  } else if (a.id=="sunbell") {
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/sunbell/" : "res://work/competitive-eight/sunbell/preview/";
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto at=[](float x,float y,float z,float scale=1.f){
      return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(scale));
    };
    auto draw=[&](const char* name,const glm::mat4& m){
      if (const Model* model=load_glb(root+name,Json::object())) model_draw(*model,m);
    };
    draw("valley.glb",at(0,0,0));
    draw("town.glb",at(0,0,0));
    draw("pagoda.glb",at(-6.74f,-5.97f,-25,.98f));
    for (float dir : {-1.f,1.f}) {
      draw("branch.glb",glm::scale(glm::rotate(at(11.37f*dir,dir>0?2.11f:.85f,-4.6f),.024f*std::sin(t*1.34f+dir),{0,0,1}),{-dir,1.f,1.f}));
      draw("bell.glb",glm::rotate(at(dir*2.04f,-.64f,2.38f,1.12f),.114f*std::sin(t*2.9f+dir),{0,0,1}));
      for(int j=0;j<19;++j){
        const float q=std::fmod(t*(.39f+.081f*(j%5))+j*3.8f,12.f);
        const float x=dir*(10.8f-.48f*q+.92f*std::sin(q*1.15f+j)-.39f*(j%6));
        draw("petal.glb",glm::rotate(at(x,7.f-q,-3.57f-.18f*(j%5)),j+.97f*t,{.52f,.42f,1}));
      }
    }
    if(const auto* carp=load_glb(root+"carp.glb",Json::object())){
      const glm::vec2 joints[]={{0.000000f,0.000000f},{0.180000f,0.070064f},{0.570000f,0.165692f},{0.910000f,0.142496f},{1.230000f,0.040210f},{1.580000f,-0.094187f},{1.860000f,-0.161220f},{2.110000f,-0.163967f},{2.370000f,-0.108209f}};
      std::map<int,glm::mat4> pose;
      glm::mat4 chain(1);
      for(int i=0;i<9;++i){
        const auto pt=joints[i];
        chain=glm::rotate(chain*at(pt.x,pt.y,0),.063f*std::sin(2.68f*t-i*.82f),{0,0,1})*at(-pt.x,-pt.y,0);
        for(int k=0;k<int(carp->nodes.size());++k){
          const auto& n=carp->nodes[k];
          if(n.name=="Fin"+std::to_string(i)) pose[k]=chain*node_local(n);
        }
      }
      model_draw(*carp,at(3.45f,4.75f+.072f*std::sin(t),-6.1f,1.35f),&pose);
    }
    draw("roofs.glb",at(0,0,0));
  } else if (a.id == "frostbreak") {
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/frostbreak/" : "res://work/competitive-eight/frostbreak/preview/";
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto at=[](float x,float y,float z,float scale=1.f){
      return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(scale));
    };
    auto draw=[&](const char* name,const glm::mat4& m){
      if (const Model* model=load_glb(root+name,Json::object())) model_draw(*model,m);
    };
    draw("sky.glb",at(s.camera.x+.96f*std::sin(t*.19f),-8.72f+.28f*std::sin(.47f*t),-65,1.56f));
    draw("ridge.glb",at(0,-5.88f,-51));
    if (const Model* sea=load_glb(root+"ocean.glb",Json::object())) {
      std::map<int,glm::mat4> waves;
      for (int i=0;i<int(sea->nodes.size());++i) {
        const auto& n=sea->nodes[i];
        if (n.name.find("glow_wave")==0)
          waves[i]=at(.074f*std::sin(1.14f*t+.63f*std::atoi(n.name.c_str()+9)),0,0)*node_local(n);
      }
      model_draw(*sea,at(0,-5.4f,0),&waves);
    }
    draw("shore.glb",at(-10.51f,-3.99f,-36,1.12f));
    draw("beacon.glb",at(-9.34f,-3.66f,-36,1.04f));
    draw("shimmer.glb",at(-9.26f+.09f*std::sin(t),-5.32f,-20.4f,1.47f+.12f*std::sin(t*1.35f)));
    draw("shore.glb",at(11.1f,-4.09f,-43,.93f));
    for (int j=0;j<3;++j) {
      const float q=2.38f*t+j*1.62f;
      const auto home=at(8.98f+j*.62f+.085f*std::sin(q*.41f),-3.816f+.053f*std::abs(std::sin(q)),-43,.61f+.08f*(j%2));
      draw("penguin.glb",glm::rotate(home,.139f*std::sin(q),{0,0,1}));
    }
    const float dive=.73f*t;
    const auto pivot=at(7.86f+.52f*std::sin(dive),-5.36f-1.95f*(1-std::cos(dive)),-36.f,.84f);
    draw("whale.glb",glm::rotate(pivot,.42f*std::sin(dive+.51f),{0,0,1}));
    draw("ice.glb",glm::mat4(1));
  } else if (a.id == "redline") {
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/redline/" : "res://work/competitive-eight/redline/preview/";
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto draw=[&](const char* file,const glm::mat4& m){
      if (const Model* model=load_glb(root+file,Json::object())) model_draw(*model,m);
    };
    auto at=[](float x,float y,float z){
      return glm::translate(glm::mat4(1),{x,y,z});
    };
    const auto eye=inspection?glm::vec3(10,11,27):glm::vec3(0,6,28);
    const float width=s.view_width*(s.camera_wide?1.11f:.94f);
    const auto sky=at(s.camera.x,s.camera.y-1.36f,0)*
      glm::transpose(glm::lookAt(glm::vec3(0),-eye,{0,1,0}));
    draw("sky.glb",glm::scale(sky,{width,width,11.f}));
    const auto landscape=at(.14f*std::sin(.18f*t),.028f*std::sin(t*.32f),.33f*std::sin(.28f*t));
    draw("land.glb",landscape);
    for (int j=0;j<4;j++) {
      const auto pole=landscape*at(6.37f+j*1.32f,1.58f,-10.86f);
      draw("marker.glb",pole);
      draw("cloth.glb",glm::rotate(pole,.37f*std::sin(4.38f*t-j*.65f),{0,1,0}));
    }
    auto aircraft=[&](const glm::mat4& m,float turn){
      draw("plane.glb",m);
      draw("prop.glb",glm::rotate(m*at(0,-2.45f,0),turn,{0,0,1}));
    };
    for (int j=0;j<2;j++) {
      const float u=.47f*t-.37f*j-.23f;
      const auto race=at(7.85f*std::sin(u),1.52f+.8f*std::sin(2*u)+j*.42f,-17+1.61f*std::cos(u));
      const auto heading=glm::rotate(race,1.08f*std::cos(u),{0,1,0});
      const auto bank=glm::rotate(heading,.48f*std::sin(u+.5f),{0,0,1});
      aircraft(glm::scale(bank,glm::vec3(.089f)),t*7.71f);
      const float drift=std::cos(u);
      draw("trail.glb",glm::scale(race,{drift*.42f,.56f,1.f}));
    }
    aircraft(glm::mat4(1),t*5.63f);
  } else if (a.id == "koi_hollow") {
    const std::string root=s.arenas.size()==8 ? asset_root+"arenas/koi_hollow/" : "res://work/competitive-eight/koi-hollow/preview/";
    auto asset=[&](const char* path){return load_glb(root+path,Json::object());};
    auto draw=[&](const char* path,const glm::mat4& m){if (const Model* model=asset(path)) model_draw(*model,m);};
    const float t=s.reduce_motion?0.f:s.ticks/60.f;
    auto place=[](float x,float y,float z,float scale=1.f){
      return glm::scale(glm::translate(glm::mat4(1),{x,y,z}),glm::vec3(scale));
    };
    const float width=s.view_width*(s.camera_wide?1.09f:.87f);
    const glm::vec3 eye=inspection?glm::vec3(10,12,27):glm::vec3(0,3.8f,28);
    if (const Model* pond=asset("pond.glb")) {
      const auto sky=place(s.camera.x,s.camera.y-2.24f,0,width)*
        glm::transpose(glm::lookAt(glm::vec3(0),-eye,{0,1,0}));
      std::map<int,glm::mat4> ripple;
      for (int i=0;i<int(pond->nodes.size());++i) {
        auto& n=pond->nodes[i];
        if (n.name.find("glow_water")==0)
          ripple[i]=place(.004f*std::sin(.71f*t+.36f*std::atoi(n.name.c_str()+10)),0,0)*node_local(n);
      }
      model_draw(*pond,sky,&ripple);
    }
    draw("bridge.glb",place(-6.65f,3.11f,-12,.87f));
    for (int j=0;j<4;++j) {
      const float x=2.77f+j*1.86f;
      const auto hook=place(x,7.62f+.25f*std::cos(2.f*j),-10,.88f);
      draw("lantern.glb",glm::rotate(hook,.083f*std::sin(1.23f*t-.41f*j),{0,0,1})*place(0,-2.7f,0));
      draw("reeds.glb",place(x+.23f,2.96f,-13,.86f));
    }
    for (int side:{-1,1}) {
      draw("lotus.glb",place(8.98f*side,2.65f+.065f*std::sin(t+side),-9,1.65f));
      draw("lotus.glb",place(9.3f*side,-6.66f+.079f*std::sin(.93f*t+side),3,1.67f));
      for (int j=0;j<9;++j) {
        const float q=side*3.f+j*5.71f;
        draw("mote.glb",place(side*(6.9f+1.86f*std::cos(q+.41f*t)),
          (j%2==0?2.8f:-4.9f)+1.15f*std::sin(t*.54f+q),-4,1.09f+.78f*std::sin(q+t*1.28f)));
      }
      if (const Model* fish=asset("koi.glb")) {
        const float u=t*.43f+.31f*side, beat=t*4.1f+side;
        const auto at=place(side*(4.79f+1.43f*std::sin(u)),-6.64f+.17f*std::cos(2*u),3+1.85f*std::cos(u),1.48f);
        const auto swim=glm::rotate(at,std::atan2(-1.85f*std::sin(u),-side*1.43f*std::cos(u)),{0,1,0});
        const float pivot[]={0,-.39f,.05f,.23f,.41f,.53f};
        glm::mat4 bend[6]={glm::mat4(1)};
        for (int j=1;j<=5;++j) {
          auto joint=bend[j-1]*place(pivot[j],0,0);
          joint=glm::rotate(joint,.167f*std::sin(beat-.63f*j),{0,1,0});
          bend[j]=glm::rotate(joint,.046f*std::cos(beat-.63f*j),{0,0,1})*place(-pivot[j],0,0);
        }
        std::map<int,glm::mat4> pose;
        for (int i=0;i<int(fish->nodes.size());++i) {
          const auto& n=fish->nodes[i];
          if (n.name.find("swim")==0 && n.name.size()>4 && n.name[4]>='0' && n.name[4]<='5')
            pose[i]=bend[n.name[4]-'0']*node_local(n);
          if (n.name.find("pectoral")==0 || n.name.find("pelvic")==0) {
            const float angle=(n.name.find('A')!=std::string::npos?1.f:-1.f)*.19f*std::sin(beat*.71f);
            pose[i]=glm::rotate(glm::mat4(1),angle,{1,0,0})*node_local(n);
          }
        }
        // The exported fish nodes share an origin. Render translucent webs between painted rays.
        for (int i=0;i<int(fish->nodes.size());++i) {
          const auto& n=fish->nodes[i];
          if (!n.mesh.count || !n.visible) continue;
          auto mat=n.mat;
          if (n.name=="swim5" || n.name=="dorsal" || n.name=="pectoralA" || n.name=="pectoralB" ||
              n.name=="pelvicA" || n.name=="pelvicB") {
            mat.glass=true;
            mat.tint={6.05f,6.96f,7.81f};
          }
          if (n.name=="glow_ripple") {
            ps1_draw(n.mesh,mat,glm::translate(at,{.23f*std::sin(t*1.37f),.042f*std::sin(t),0})*node_local(n));
          } else {
            ps1_draw(n.mesh,mat,swim*(pose.count(i)?pose[i]:node_local(n)));
          }
        }
      }
    }
    draw("pads.glb",glm::mat4(1));
  } else if (a.id == "sunken_halo") {
    const std::string root = s.arenas.size()==8 ? asset_root+"arenas/sunken_halo/" : "res://work/competitive-eight/preview/";
    const auto draw = [&](const char* path,const glm::mat4& transform) {
      if (const Model* model=load_glb(root+path,Json::object())) model_draw(*model,transform);
    };
    const float t=s.reduce_motion ? 0.f : s.ticks/60.f;
    const float width=s.view_width*(s.camera_wide?1.12f:.90f);
    const glm::vec3 offset = inspection ? glm::vec3(10,11,27) : glm::vec3(0,5,28);
    const glm::mat4 sky = glm::scale(glm::translate(glm::mat4(1),{s.camera.x,s.camera.y-.8f,0}) *
      glm::transpose(glm::lookAt(glm::vec3(0),-offset,{0,1,0})),glm::vec3(width));
    const float pulse=.016f*std::sin(t*.79f);
    const float drift=.035f*std::sin(t*.123f);
    const float px=s.reduce_motion?0.f:std::clamp(s.camera.x/width,-.35f,.35f);
    draw("vault.glb",glm::scale(glm::translate(sky,{0,-.17f*pulse,0}),{1+pulse,1+pulse,1}));
    draw("ridge.glb",glm::translate(sky,{-.055f*px,0,0}));
    draw("clouds.glb",glm::translate(sky,{drift-.09f*px,.003f*std::sin(t*.49f),0}));
    draw("mist.glb",glm::translate(sky,{.045f*std::sin(t*.21f)-.095f*px,.005f*std::sin(t*.39f),0}));
    draw("temple.glb",glm::mat4(1));
  } else if (a.id == "observatory") {
    const std::string stage = asset_root+"stage_preview/";
    const glm::mat4 identity{1};
    auto stage_model = [&](const char* file, const glm::mat4& transform) {
      if (const Model* model = load_glb(stage+file,Json::object())) model_draw(*model,transform);
    };
    const float t = s.reduce_motion ? 0 : s.ticks/60.f;
    stage_model("backdrop.glb",identity);
    stage_model("observatory.glb",identity);
    stage_model("orrery.glb",glm::rotate(glm::translate(identity,{0,-3.03f,.6f}),t*.14f,{0,1,0}));
    stage_model("armillary.glb",glm::rotate(glm::translate(identity,{-6.7f,5.46f,-2.06f}),t*.24f,{0,1,0}));
  } else if (const Model* model=load_glb(asset_root+"arenas/"+a.id+".glb",Json::object())) {
    model_draw(*model,glm::mat4(1));
  }
  auto prop = [&](const std::string& name,float x,float y) {
    if (const Model* model=load_glb(asset_root+"props/"+name+".glb",Json::object()))
      model_draw(*model,glm::translate(glm::mat4(1),{x,y,.2f}));
  };
  if (s.cell_live) prop("signature_cell",s.cell.x,s.cell.y);
  for (const auto& o:s.objects) if(o.owner<0) prop("tie_scrap",o.p.x,o.p.y);
  render_move_effects(s);
  feedback_draw(s);
  orehagora_draw(s);
  cth_draw(s);
  lim_draw(s);
  teq_draw(s);
  boni_draw(s);
  pvs_draw(s);
  kei_draw(s);
  for(const auto& f:s.fighters)if(s.profiles[f.profile].tiger&&f.stock>0&&!f.revival){
    const auto& p=s.profiles[f.profile];
    auto h=tiger_heart(f);
    auto dir=p.preview_dir.empty()?asset_root+"fighters/":p.preview_dir;
    kei_prop(dir+p.id+(f.tiger.crack?"_heart_cracked.glb":"_heart.glb"),glm::vec2(h),h.z/.2f,1.570796f,0,1.04f);
    fight_effect_mesh("halo_ring",{h.x,h.y,1.f},{h.z*2.65f,h.z*2.65f,1},0,f.tiger.crack?glm::vec3(.76f,.78f,.83f):glm::vec3(1,.12f,.17f));
    glm::vec3 tint=f.tiger.crack?glm::vec3(.5f):f.tiger.strain>=24?glm::vec3(1,.12f,.04f):f.tiger.strain>=12?glm::vec3(1,.55f,.1f):glm::vec3(1,.87f,.34f);
    if(tiger_plate(f)||f.tiger.strain>=12||f.tiger.crack||(f.action==Action::Special&&f.variant==3)||f.action==Action::Taunt)
      for(int side:{-1,1}){
        const auto q=glm::vec2(h)+glm::vec2((h.z+.07f)*side,0);
        fight_effect_span(q+glm::vec2(-.04f*side,.14f),q+glm::vec2(.05f*side,0),.048f,1.12f,tint);
        fight_effect_span(q+glm::vec2(.05f*side,0),q+glm::vec2(-.04f*side,-.14f),.048f,1.12f,tint);
        if(tiger_plate(f))fight_effect_span(f.p+glm::vec2(.34f*side,1.52f),f.p+glm::vec2(.57f*side,1.37f),.055f,.79f,tint);
      }
    if(f.action==Action::Signature&&f.frame>=24&&f.frame<68){
      float r=(f.frame>=64?3.2f:1.9f)+.16f*((f.frame-24)%8);
      fight_effect_mesh("halo_ring",{f.p.x+.4f*f.facing,f.p.y+.84f,.87f},{r,r,1},0,tint);
    }
  }
  for(const auto& f:s.fighters)if(s.profiles[f.profile].bee&&f.stock>0&&!f.revival){
    const glm::vec3 cyan{.28f,.93f,1.f},gold{1,.76f,.23f},dim{.18f,.23f,.33f};
    auto spark=[&](glm::vec2 q,float r,glm::vec3 color){
      for(auto axis:{glm::vec2(r,0),glm::vec2(0,r)})boni_quad(q-axis,q+axis,r*.44f,color,.22f);
    };
    for(int n=0;n<2;n++)fight_effect_mesh("halo_diamond",{f.p.x+.22f*n-.11f,f.p.y+1.39f,.64f},{.74f,.84f,1},0,n<f.bee.pips?cyan:dim);
    if(f.action==Action::Special&&f.variant==3)fight_effect_mesh("halo_ring",{f.p.x,f.p.y-.04f,.4f},{1.22f,.32f,1},0,cyan);
    const auto a=f.action;
    const int v=f.variant;
    const bool run=a==Action::Special&&v==1;
    if((a==Action::Tilt||a==Action::Heavy||a==Action::Air||a==Action::Dash||a==Action::Jab||run||f.pummel)&&
       (f.pummel||(f.frame>=f.move.start-3&&f.frame<f.move.start+f.move.active))){
      bool back=a==Action::Air&&v==2||a==Action::Heavy&&v==2&&f.frame>=20;
      bool up=(a==Action::Tilt||a==Action::Heavy)&&v==1||a==Action::Air&&v==3;
      bool down=a==Action::Air&&v==4;
      float reach=f.pummel?.53f:run?.56f:f.move.reach;
      auto from=f.p+glm::vec2(0,.33f);
      auto to=f.p+glm::vec2(f.facing*(up?.2f:down?.06f:back?-reach:reach),up?1.28f:down?-.47f:(a==Action::Tilt||a==Action::Heavy)&&v==2?.12f:.52f);
      if(run&&f.frame>=21)to=f.bee.goal+glm::vec2(0,.52f);
      const bool tip=run?f.frame>=21:f.frame>=f.move.start&&f.frame<f.move.start+2;
      fight_effect_span(from,to,.064f,.55f,{.26f,.57f,.88f});
      fight_effect_span(from,to,.031f,.61f,{.88f,.97f,1});
      fight_effect_mesh("halo_diamond",{to,.67f},glm::vec3(tip?1.04f:.42f),.4f,cyan);
      if(tip)fight_effect_mesh("halo_diamond",{to,.72f},glm::vec3(.63f),.4f,{1,1,1});
    }
    if(f.kei.has_orb){
      const auto pin=f.kei.orb+glm::vec2(0,.18f);
      boni_quad(f.p+glm::vec2(0,.38f),pin,.015f,cyan,.04f);
      spark(pin,.19f,cyan);spark(pin,.08f,gold);
    }
    if(f.action==Action::Special&&!f.variant&&f.frame<12)spark(f.p+glm::vec2(f.facing*(.8f+.1f*f.bee.aim),.18f),.12f,gold);
    if(f.action==Action::Special&&f.variant==3)for(int n=1;n<=3;++n)spark(f.p-glm::vec2(0,n*.14f),.046f,cyan);
    if(f.action==Action::Signature&&f.frame<=60)for(int n=0;n<5;++n)spark(f.bee.origin+glm::vec2(f.facing*2.5f+n-2.f,.82f),f.frame>=30+6*n?.26f:.11f,n==4?gold:cyan);
    if(f.action==Action::Taunt&&f.variant==1&&f.frame>12&&f.frame<40)spark(f.p+glm::vec2(.3f*f.facing,1.6f),.18f,gold);
  }
  if (s.rules.hazards) {
    const float t=s.ticks/60.f;
    if(a.hazard==2) prop("a02_carrier",5*std::sin(t*.785398f),2.4f);
    if(a.hazard==6) for(int side:{-1,1}) prop("a06_lift",side*4.6f,2.75f+side*.95f*std::sin(t*.785398f));
    if(a.hazard==8) prop("a08_moving_shelf",6*std::sin(t*.628319f),2.8f);
  }
  draw_stock_flash(s);
  for(int seat=0;seat<int(s.fighters.size());++seat) draw_guard_shell(s,seat);
  for (const auto& f:s.fighters) if (f.stock && !f.revival && !(f.protection && !f.stand && f.protection%10>7 && !(s.profiles[f.profile].id=="f49" && (f.action==Action::Signature || f.action==Action::Special)))) actor_draw(s,f,false);
}
bool draw(const Game& g,uint8_t* px,int w,int h,glm::vec2 cursor) {
  if (!owns(g)) return false;
  const auto& s=*g.platform_fight;
  // The fighter is always rendered within the native gameplay frame. The shell scales that frame for presentation.
  UiCanvas canvas{g,px,w,h,cursor};
  if (s.screen==Screen::Match || s.screen==Screen::Loading || ko_stage_hold(s)) match_draw(canvas,s);
  else menu_draw(canvas,s);
  if (s.toast_time) {
    plate(canvas,{422,447,176,28},mint,navy);
    fitted(canvas,{426,448,168,25},s.toast,12);
  }
  return true;
}
}
#include "platform_fight_creator.inc"
