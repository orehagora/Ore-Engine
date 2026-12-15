#include "floodworks.h"

#include "game.h"
#include "gd.h"
#include "hud.h"
#include "shared.h"
#include "talk.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <cmath>
#include <sstream>

void hud_put_named_text(uint8_t* px, int w, int h, const std::string& font, int size, float x, float y,
                        glm::vec4 color, const std::string& text, int outline);
float hud_named_text_w(const std::string& font, int size, const std::string& text);
int hud_named_text_h(const std::string& font, int size);

namespace Floodworks {
namespace {
const std::string serif = "cinzel";
const std::string approved_art = "res://assets/games/hollow_knight/approved_ui/";
constexpr glm::vec4 white{.97f,.93f,.83f,1};
constexpr glm::vec4 dark{.04f,.07f,.13f,1};
constexpr glm::vec4 amber{.99f,.79f,.37f,1};
constexpr glm::vec4 muted{.75f,.80f,.88f,1};

struct Gear { const char* flag; const char* name; const char* detail; };
constexpr std::array<Gear,5> gear{{
  {"line","Spring line","Press X at a reachable marked socket to pull across."},
  {"clamp","Clamp","Hold toward the marked rail and press Space to clamp."},
  {"sail","Sail","Hold Space in an active updraft to lift the sail."},
  {"boots","Insulated boots","Cross active conductor runs in the boots."},
  {"fork","Tuning fork","Press X near a marked fork terminal."}
}};

struct Button {
  std::string label;
  glm::vec4 bounds;
  int slot = -1;
  bool enabled = true;
};
int button_under(const std::vector<Button>& buttons, glm::vec2 at) {
  for (int i = 0; i < int(buttons.size()); ++i) {
    const auto b = buttons[i].bounds;
    if (buttons[i].enabled && at.x >= b.x && at.x < b.x + b.z && at.y >= b.y && at.y < b.y + b.w) return i;
  }
  return -1;
}
int menu_selection(const std::vector<Button>& buttons, int current, int direction) {
  if (buttons.empty()) return 0;
  const int end = int(buttons.size());
  int next = std::clamp(current + direction,0,end - 1);
  while (next >= 0 && next < end) {
    if (buttons[next].enabled) return next;
    next += direction ? direction : 1;
  }
  if (current >= 0 && current < end && buttons[current].enabled) return current;
  for (int i=0;i<end;++i) if (buttons[i].enabled) return i;
  return 0;
}
bool any_save(const State& s) {
  return std::any_of(s.save.at("slots").begin(),s.save.at("slots").end(),[](const auto& entry){ return entry.is_object(); });
}

std::vector<Button> buttons(const State& s) {
  std::vector<Button> result;
  auto add = [&](std::string label,float x,float y,float w,float h,int slot=-1,bool enabled=true) {
    result.push_back({std::move(label),{x,y,w,h},slot,enabled});
  };
  auto footer = [&](std::string label = "Back"){ add(std::move(label),220,420,200,32); };
  switch (s.page) {
    case Page::Title:
      if (any_save(s)) add("Continue",94,190,232,34);
      add("New Game",94,190+float(result.size())*41,232,34);
      if (s.on("settings")) add("Settings",94,190+float(result.size())*41,232,34);
      break;
    case Page::Continue:
    case Page::NewGame:
      for (int i=0;i<3;i++) {
        const auto& entry = s.save["slots"][i];
        const bool filled = entry.is_object();
        add("Slot " + std::to_string(i+1) + "    " + (filled ? entry.value("room","") : "Empty"),
            104,146.f+52.f*i,430,50,i,s.page==Page::Continue ? filled : !filled);
      }
      footer();
      break;
    case Page::NewConfirm:
      add("Begin",200,210,242,54);
      add("Back",200,264,242,39);
      break;
    case Page::Pause: {
      auto row = [&](const char* label){ add(label,200,114+float(result.size())*38,240,40); };
      row("Resume");
      if (s.on("map")) row("Map");
      row("Inventory");
      if (s.on("journal")) row("Journal");
      row("Keys");
      if (s.on("settings")) row("Settings");
      row("Return to Title");
      break;
    }
    case Page::Settings:
      add("Display",126,150,394,48);
      footer();
      break;
    case Page::Display:
      add(s.reduced_motion ? "Reduced Motion    On" : "Reduced Motion    Off",168,180,336,42);
      footer();
      result.back().bounds = {490,420,108,36};
      break;
    case Page::Map: {
      auto link = [&](const char* label) {
        const int i=int(result.size());
        add(label,64.f+(i%2)*262,382.f+(i/2)*22,250,20);
      };
      if (s.on("carriage") && s.has("carriage")) {
        if (s.seen.count("02C03")) link("Carriage Spine");
        if (s.has("carriage_05_ready")) link("Wind Index");
        if (s.has("carriage_09_ready")) link("Dry Orchard");
        if (s.has("carriage_12_ready")) link("Bell Basin");
      }
      if (s.has("selected") && !s.has("route_locked")) link("Revisit discharge choice");
      footer();
      result.back().bounds={520,430,100,30};
      break;
    }
    case Page::Inventory:
      for (int i=0;i<int(gear.size());++i) {
        const auto& tool=gear[i];
        add(tool.name,38.f+94*(i%4),144.f+110*(i/4),88,102,i,s.on(tool.flag)&&s.has(tool.flag));
      }
      add("Charms",385,424,116,42);
      footer();
      result.back().bounds={520,424,106,42};
      break;
    case Page::Charms:
      footer();
      break;
    case Page::Shop:
      add("Back",364,375,239,46);
      break;
    case Page::Journal:
      footer();
      result.back().bounds={522,416,98,42};
      break;
    case Page::Keys:
      footer();
      break;
    case Page::ReturnConfirm:
      add("Back",268,240,174,42);
      add("Return to Title",268,288,198,42);
      break;
    case Page::Gate:
      for (const auto& door : s.choices)
        add(s.rooms[door.target].name + "  " + s.rooms[door.target].id,110,108+float(result.size())*39,420,35);
      footer();
      break;
    case Page::SelectRoute:
      add("Send water east to the terraces",110,200,420,44);
      add("Retain water in the west reserve",110,255,420,44);
      break;
    case Page::Tutorial:
      add("Continue",230,229,180,45);
      break;
    case Page::Discovery:
      add("Continue",228,338,190,44);
      break;
    case Page::Defeat:
      add("Recover at inspection plate",184,280,296,46);
      break;
    case Page::Credits:
      if (s.act_frames >= 180) {
        add("Return to Title",250,300,204,38);
        add("Resume inspection",250,349,204,38);
      }
      break;
    default: break;
  }
  return result;
}

void page(State& s, Page target) { s.page = target; s.selection = 0; }
void persist(State& s) {
  if (!s.memory_profile) write_atomic(user_file("floodworks_slots.json"),s.save.dump(2));
}
void save_slot(State& s) {
  if (!s.on("checkpoints") || s.page == Page::Title) return;
  const Json data = s.snapshot();
  if (s.save["slots"][s.slot] != data) {
    s.save["slots"][s.slot] = data;
    persist(s);
  }
}
void back(State& s) {
  switch (s.page) {
    case Page::Title: break;
    case Page::Continue: case Page::NewGame: page(s,Page::Title); break;
    case Page::NewConfirm: page(s,Page::NewGame); s.selection=s.pending_slot; break;
    case Page::Loading: break;
    case Page::Play: page(s,Page::Pause); break;
    case Page::Pause: case Page::Gate: case Page::Shop: page(s,Page::Play); break;
    case Page::Charms: page(s,Page::Inventory); break;
    case Page::Opening: s.enter(s.room); page(s,Page::Tutorial); break;
    case Page::Tutorial: case Page::Discovery: case Page::Defeat: page(s,Page::Play); break;
    case Page::ReturnConfirm: page(s,Page::Pause); break;
    case Page::Display: page(s,Page::Settings); break;
    case Page::Settings: page(s,s.return_to); break;
    case Page::Map: case Page::Inventory: case Page::Journal: case Page::Keys: page(s,Page::Pause); break;
    case Page::Credits: s.act_frames = std::max(s.act_frames,180); break;
    case Page::SelectRoute:
      if (s.route.empty() && s.objective > 0) --s.objective;
      page(s,Page::Play);
      break;
  }
}
void load_page(State& s,Page target) {
  s.loading_target = target;
  s.loading_frames = 24;
  page(s,Page::Loading);
}

void fresh(State& s, int slot) {
  s.slot = slot;
  s.flags.clear();
  s.cleared.clear();
  s.seen.clear();
  s.earned.clear();
  s.route.clear();
  s.checkpoint = "01A01";
  s.active_cue.clear();
  s.cue_queue.clear();
  s.caption.clear();
  s.achievement_frames = s.note_frames = s.pressure = s.stun = 0;
  s.facing = 1;
  s.prev = {};
  s.speech_frames = s.cue_gap = s.release_failures = s.basin_hits = s.elapsed_frames = 0;
  s.movement_frames = s.encounter_frames = s.repair_frames = 0;
  s.enter(s.index.at("01A01"),false,true);
  s.act_frames = 0;
  load_page(s,Page::Opening);
  save_slot(s);
}
void choose(State& s, const std::vector<Button>& group, int selected) {
  if (selected < 0 || selected >= int(group.size()) || !group[selected].enabled) return;
  const std::string& name = group[selected].label;
  if (name == "Back") { back(s); return; }
  switch (s.page) {
    case Page::Title:
      if (name == "Continue") page(s,Page::Continue);
      else if (name == "New Game") page(s,Page::NewGame);
      else s.return_to = Page::Title, page(s,Page::Settings);
      break;
    case Page::Continue:
    case Page::NewGame: {
      const int slot = group[selected].slot;
      if (s.page == Page::NewGame) {
        s.pending_slot=slot;
        page(s,Page::NewConfirm);
      } else if (s.restore(s.save["slots"][slot])) {
        s.slot = slot;
        s.achievement_frames = s.note_frames = s.pressure = s.stun = 0;
        s.speech_frames = s.cue_gap = 0;
        s.active_cue.clear();
        s.caption.clear();
        s.cue_queue.clear();
        load_page(s,Page::Play);
      }
      break;
    }
    case Page::NewConfirm: fresh(s,s.pending_slot); break;
    case Page::Tutorial: case Page::Discovery: case Page::Defeat: page(s,Page::Play); break;
    case Page::Inventory:
      if (name=="Charms") page(s,Page::Charms);
      else s.selection=selected;
      break;
    case Page::ReturnConfirm: save_slot(s); page(s,Page::Title); break;
    case Page::Pause:
      if (name == "Resume") page(s,Page::Play);
      if (name == "Map") page(s,Page::Map);
      if (name == "Inventory") page(s,Page::Inventory);
      if (name == "Journal") page(s,Page::Journal);
      if (name == "Keys") page(s,Page::Keys);
      if (name == "Settings") s.return_to = Page::Pause, page(s,Page::Settings);
      if (name == "Return to Title") page(s,Page::ReturnConfirm);
      break;
    case Page::Settings: page(s,Page::Display); break;
    case Page::Display:
      s.reduced_motion = !s.reduced_motion;
      s.save["reduced_motion"] = s.reduced_motion;
      persist(s);
      break;
    case Page::Map:
      if (name == "Revisit discharge choice") {
        page(s,Page::SelectRoute);
        break;
      }
      {
        const std::string target = name == "Carriage Spine" ? "02C03" :
            name == "Wind Index" ? "05O01" : name == "Dry Orchard" ? "09C02" : "12O02";
        s.flags.insert("carriage_ridden");
        s.enter(s.index.at(target));
        save_slot(s);
      }
      break;
    case Page::Gate: {
      const Door door = s.choices[selected];
      s.change_room(door);
      save_slot(s);
      break;
    }
    case Page::SelectRoute:
      if (!s.has("route_locked")) s.route = selected == 0 ? "east" : "west";
      page(s,Page::Play);
      save_slot(s);
      break;
    case Page::Credits:
      if (selected == 0) {
        if (s.on("achievements")) s.earned.insert("field_report");
        save_slot(s);
        page(s,Page::Title);
      } else {
        s.enter(s.index.at(s.checkpoint));
      }
      break;
    default: break;
  }
}

void voice(Game& g, State& s) {
  if (s.speech_frames > 0) {
    if (--s.speech_frames == 0) {
      s.cue_gap = s.speech.at(s.active_cue).value("gap_frames",36);
      s.caption.clear();
      s.active_cue.clear();
    }
    return;
  }
  if (s.cue_gap) { --s.cue_gap; return; }
  if (s.page != Page::Play && s.page != Page::Opening && s.page != Page::Credits) return;
  if (s.cue_queue.empty()) return;
  s.active_cue = s.cue_queue.front();
  s.cue_queue.erase(s.cue_queue.begin());
  const auto& cue = s.speech.at(s.active_cue);
  const auto speaker = cue.value("speaker","");
  s.caption = (speaker.empty() ? "" : speaker+"   ") + cue.value("line", "");
  s.speech_frames = std::max(1, cue.value("frames",180));
  const auto audio = cue.value("audio", "");
  if (!audio.empty() && g.sfx) g.sfx(audio);
}

const char* action_hint(Action a) {
  switch(a) {
    case Action::Use: case Action::Breaker: case Action::Read:
    case Action::Take: case Action::Place: case Action::Tune: case Action::Ride: return "E";
    case Action::Crank: return "F";
    case Action::Socket: case Action::Fork: return "X";
    case Action::Clamp: return "Hold toward rail + Space";
    case Action::Sail: return "Hold Space";
    case Action::Boots: return "Cross in boots";
    case Action::PressurePlate: return "Step on plate";
  }
  return "";
}

// Positions default to the owner's approved crop placement. Only repeated or
// stateful elements (rows, masks, progress and markers) receive an override.
class ApprovedScreen {
public:
  ApprovedScreen(UiCanvas& canvas, const char* screen) : c(canvas), data(lookup(screen)) {}

  void draw(const char* id,glm::vec4 bounds = {}) const {
    for (const auto& element : data.at("elements"))
      if (element["id"] == id) { picture(element,bounds); return; }
  }
  void backdrop() const {
    if (data.contains("menu_backing")) picture(data.at("menu_backing"),{});
  }
  void fitting(glm::vec4 r,const std::string& value,int size,int align=0,glm::vec4 color=white) const {
    std::vector<std::string> lines;
    for (;size>0;--size) {
      lines.clear();
      std::string line;
      auto flush=[&]{ lines.push_back(line); line.clear(); };
      std::istringstream words(value);
      std::string para,word;
      while (std::getline(words,para)) {
        std::istringstream row(para);
        while (row >> word) {
          std::string candidate=line.empty() ? word : line+" "+word;
          if (!line.empty() && hud_named_text_w(serif,size,candidate)>r.z-4) flush();
          line += line.empty() ? word : " "+word;
        }
        flush();
      }
      const float pitch=float(hud_named_text_h(serif,size))+3;
      if (pitch*lines.size()>r.w-4 ||
          std::any_of(lines.begin(),lines.end(),[&](const auto& l){return hud_named_text_w(serif,size,l)>r.z-4;})) continue;
      float y=r.y+(r.w-pitch*lines.size())*.5f;
      for (const auto& l:lines) {
        const float remaining=r.z-4-hud_named_text_w(serif,size,l);
        const float x=r.x+2+(align==1 ? std::floor(remaining*.5f) : align==2 ? remaining : 0.f);
        hud_put_named_text(c.px,c.w,c.h,serif,size,x,y,color,l,1);
        y+=pitch;
      }
      break;
    }
  }
private:
  UiCanvas& c;
  const Json& data;
  static const Json& lookup(const char* screen) {
    static const Json manifest=read_json(res_path(approved_art+"manifest.json"));
    static const Json empty={{"elements",Json::array()}};
    if (!manifest.is_object() || !manifest.contains("screens")) return empty;
    const auto& screens=manifest.at("screens");
    return screens.contains(screen) ? screens.at(screen) : empty;
  }
  void picture(const Json& element,glm::vec4 target) const {
    if (target.z<=0) {
      const auto& at=element.at("placement_xy");
      const auto& size=element.at("size");
      target={at[0].get<float>(),at[1].get<float>(),size[0].get<float>(),size[1].get<float>()};
    }
    Ui::picture(c,approved_art+element.at("path").get<std::string>(),target);
  }
};

void shade(UiCanvas& c,float alpha) {
  Ui::fill(c,0,0,640,480,{dark.r,dark.g,dark.b,alpha});
}

const char* art_screen(const State& s) {
  switch (s.page) {
    case Page::Title: return any_save(s) ? "title" : "title-clean";
    case Page::Continue: case Page::NewGame: return "save-slots";
    case Page::NewConfirm: return "new-game-confirmation";
    case Page::Loading: return "loading";
    case Page::Opening: return "opening";
    case Page::Tutorial: return "tutorial";
    case Page::Pause: return "pause";
    case Page::Map: return "map";
    case Page::Inventory: return "inventory";
    case Page::Charms: return "charms";
    case Page::Shop: return "shop";
    case Page::Journal: return "journal";
    case Page::Keys: return "keys";
    case Page::Settings: return "settings";
    case Page::Display: return "display";
    case Page::ReturnConfirm: return "return-confirmation";
    case Page::Discovery: return "item-discovery";
    case Page::Defeat: return "defeat";
    case Page::Credits: return "ending";
    case Page::Play: return "gameplay-hud";
    default: return "gate";
  }
}

void draw_play_hud(UiCanvas& c,const State& s) {
  ApprovedScreen a(c,"gameplay-hud");
  a.draw("focus-shell");
  for (int i=0;i<5;++i) {
    constexpr const char* full[]={"full-health-1","full-health-2","full-health-3","full-health-4","full-health-4"};
    a.draw(i<s.health ? full[i] : "empty-health",{60.f+26*i,20,22,30});
  }
  a.draw("focus-track");
  const ApprovedScreen backing(c,"dialogue");
  backing.draw("caption-backing-sample",{86,60,83,5});
  if (s.pressure>0) a.draw("focus-fill-sample",{76,62,96.f*std::clamp(s.pressure,0,5)/5.f,6});
  const Room& r=s.current();
  backing.draw("caption-backing-sample",{12,414,616,61});
  if (s.objective < int(r.fixtures.size())) {
    const auto& f=r.fixtures[s.objective];
    const std::string label=std::to_string(s.objective+1)+"/"+std::to_string(r.fixtures.size())+
        "   "+action_hint(f.action)+"   "+f.label;
    a.fitting({34,418,568,31},label,13);
    if (f.action==Action::Tune) a.fitting({34,448,568,23},"Index "+std::to_string(s.dial)+"    Reference "+std::to_string(f.target),11,0,amber);
    else if (!s.carried.empty()) a.fitting({34,448,568,23},"Carrying "+s.carried,11,0,amber);
    else if (std::any_of(r.doors.begin(),r.doors.end(),[](const auto& door){return door.spur;}))
      a.fitting({34,448,310,23},"Up + E   Service passage",11,0,muted);
  } else if (s.cleared.count(r.id)) a.fitting({34,423,310,26},"Route open",13);
  if (r.vendor && glm::distance(*r.vendor,s.p)<=1.2f)
    a.fitting({34,389,258,25},"E   Vendor",12,0,amber);
  if (!s.note_frames || s.achievement_frames || s.note=="Route open")
    a.fitting({365,447,237,24},r.name+"   "+r.id,10,2,muted);

  if (!s.caption.empty()) {
    ApprovedScreen dialogue(c,"dialogue");
    dialogue.draw("caption-backing-sample",{50,295,547,114});
    dialogue.draw("caption-frame",{36,286,574,125});
    const auto& cue=s.speech.at(s.active_cue);
    dialogue.fitting({82,296,476,29},cue.value("speaker",""),15,0,amber);
    dialogue.fitting({82,328,476,66},cue.value("line",""),16);
  }
  if (s.achievement_frames) {
    ApprovedScreen toast(c,"achievement");
    toast.draw("toast-backing-sample",{398,394,218,48});
    toast.draw("toast-frame");
    toast.draw("toast-emblem");
    toast.fitting({449,395,161,20},"Achievement Unlocked",10,0,amber);
    toast.fitting({449,416,161,27},s.achievement,12);
  } else if (s.note_frames && s.note!="Route open") {
    a.fitting({344,448,258,23},s.note,10,2,amber);
  }
}

void draw_map(UiCanvas& c,const State& s,const ApprovedScreen& a) {
  std::array<int,17> total{}, discovered{};
  for (const auto& r:s.rooms) if (!r.optional) {
    ++total[r.district-1];
    if (s.seen.count(r.id)) ++discovered[r.district-1];
  }
  for (int i=0;i<17;i++) {
    const float x=65.f+(i%3)*172, y=97.f+(i/3)*44;
    if (s.current().district==i+1) a.draw("location-marker",{x-22,y+2,19,18});
    if (discovered[i]) {
      const auto& name=std::find_if(s.rooms.begin(),s.rooms.end(),[&](const auto& r){return r.district==i+1;})->name;
      a.fitting({x,y,166,20},name,12);
      a.fitting({x,y+19,166,17},std::to_string(discovered[i])+"/"+std::to_string(total[i])+" traversed",9,0,muted);
    } else a.fitting({x,y,166,30},"Unsurveyed",10,0,muted);
  }
  a.draw("legend-divider");
  a.draw("legend-player",{35,357,20,19});
  a.fitting({59,351,119,30},"Current district",10);
}

void draw_inventory(const State& s,const ApprovedScreen& a,const std::vector<Button>& group,int selected) {
  a.fitting({206,49,228,42},"Inventory",27,1);
  const int slots=8;
  for (int i=0;i<slots;++i) {
    const glm::vec4 r{38.f+94*(i%4),144.f+110*(i/4),88,102};
    a.draw(i==selected && i<int(gear.size()) ? "selected-slot-frame" : "idle-slot-frame",r);
    if (i<int(gear.size()) && group[i].enabled) a.fitting({r.x+5,r.y+10,r.z-10,r.w-20},gear[i].name,12,1);
  }
  a.draw("detail-divider");
  if (selected>=0 && selected<int(gear.size()) && group[selected].enabled) {
    a.fitting({434,127,180,57},gear[selected].name,18);
    a.fitting({434,199,180,100},gear[selected].detail,14);
  } else {
    a.fitting({434,127,180,57},"Equipment",18);
    a.fitting({434,199,180,100},"Recovered tools appear here.",14);
  }
}

}

bool live_scene(Page p) {
  switch (p) {
    case Page::Play: case Page::Pause: case Page::NewConfirm: case Page::ReturnConfirm:
    case Page::Opening: case Page::Tutorial: case Page::Defeat: case Page::Discovery:
    case Page::Credits: case Page::Gate: case Page::SelectRoute: case Page::Shop: return true;
    default: return false;
  }
}

void attach(Game& g) {
  if (!g.floodworks) return;
  auto& s = *g.floodworks;
  s.save = s.memory_profile ? Json::object() : read_json(user_file("floodworks_slots.json"));
  if (!s.save.is_object()) s.save = Json::object();
  if (!s.save["slots"].is_array() || s.save["slots"].size()!=3) s.save["slots"] = {nullptr,nullptr,nullptr};
  s.reduced_motion = s.save.value("reduced_motion",false);
  g.state = "title";
  g.fp = false;
}
bool escape(Game& g) {
  if (!g.floodworks) return false;
  back(*g.floodworks);
  return true;
}
void pointer(Game& g,const ShmInput& in,bool focused) {
  if (!g.floodworks) return;
  auto& s = *g.floodworks;
  const auto next = focused ? in.mouse_buttons : 0u;
  if (!g.ai && (next & 1) && !(s.mouse & 1)) {
    const auto group = buttons(s);
    int i=button_under(group,{in.mouse_x,in.mouse_y});
    if (i>=0) choose(s,group,i);
  }
  s.mouse = next;
}
void tick(Game& g) {
  auto& s = *g.floodworks;
  auto key=[&](int k){return !g.typing && g.keys && g.keys[k];};
  const bool up=key(SDL_SCANCODE_UP)||key(SDL_SCANCODE_W)||key(492);
  const bool down=key(SDL_SCANCODE_DOWN)||key(SDL_SCANCODE_S)||key(493);
  const bool left=key(SDL_SCANCODE_LEFT)||key(SDL_SCANCODE_A)||key(491);
  const bool right=key(SDL_SCANCODE_RIGHT)||key(SDL_SCANCODE_D)||key(490);
  const bool ok=key(SDL_SCANCODE_RETURN)||key(SDL_SCANCODE_KP_ENTER)||key(494);
  const uint32_t nav = (up?1:0) | (down?2:0) | (ok?4:0);
  const uint32_t fresh_nav = nav & ~s.nav;
  s.nav = nav;
  const auto old_room = s.room;
  const auto old_flags = s.flags.size();
  const auto old_cleared = s.cleared.size();
  const auto old_page = s.page;
  const bool old_floor = s.floor;
  const int old_objective = s.objective, old_enemy = s.enemy_health, old_health = s.health;
  const bool old_pull = s.pull > 0, old_attack = s.attack > 0;
  const bool old_release_one = s.has("release_1"), old_release_two = s.has("release_2"),
             old_release_three = s.has("release_3");
  std::array<bool,gear.size()> previous_gear{};
  for (int i=0;i<int(gear.size());++i) previous_gear[i]=s.has(gear[i].flag);
  if (s.page == Page::Loading && --s.loading_frames <= 0) page(s,s.loading_target);
  if (s.page == Page::Play || s.page == Page::Opening || s.page == Page::Credits) {
    Input in = g.ai ? s.bot() : Input{int(right)-int(left),int(up)-int(down),
                  key(SDL_SCANCODE_SPACE)||key(494), key(SDL_SCANCODE_F)||key(496),
                  key(SDL_SCANCODE_E)||key(495)|| (s.page == Page::Opening && ok), key(SDL_SCANCODE_X)||key(497)};
    const auto vendor=s.current().vendor;
    if (!g.ai && s.page==Page::Play && vendor && in.use && !s.prev.use &&
        glm::distance(*vendor,s.p)<=1.2f) {
      s.prev=in;
      page(s,Page::Shop);
    } else {
      g.want={float(in.axis),0,0};
      s.step(in);
    }
  }
  if (old_page==Page::Opening && s.page==Page::Play && !g.ai) page(s,Page::Tutorial);
  if (s.page==Page::Play && !g.ai && old_page==Page::Play) {
    for (int i=0;i<int(gear.size());++i) {
      const auto& tool=gear[i];
      if (!previous_gear[i] && s.on(tool.flag) && s.has(tool.flag)) {
        s.discovered_gear=tool.flag;
        page(s,Page::Discovery);
        break;
      }
    }
  }
  const auto group = buttons(s);
  if (!group.empty()) {
    const int direction=int(!!(fresh_nav & 2))-int(!!(fresh_nav & 1));
    s.selection=menu_selection(group,s.selection,direction);
    if (g.ai) {
      if (s.page == Page::Title) choose(s,group,any_save(s) ? 1 : 0);
      else if (s.page == Page::NewGame) {
        if (s.selection==int(group.size()-1)) page(s,Page::Continue);
        else choose(s,group,s.selection);
      }
      else if (s.page == Page::Continue) choose(s,group,s.selection);
      else if (s.page == Page::NewConfirm || s.page == Page::SelectRoute || s.page==Page::Defeat ||
               s.page==Page::Tutorial || s.page==Page::Discovery) choose(s,group,0);
      else if (s.page == Page::Gate) {
        const int next = s.bot_passage();
        const int target = next >= 0 ? s.current().doors[next].target : -1;
        const auto choice = std::find_if(s.choices.begin(),s.choices.end(),[&](const auto& d){ return d.target==target; });
        choose(s,group,choice == s.choices.end() ? 0 : int(choice - s.choices.begin()));
      }
      else if (s.page == Page::Pause) back(s);
    } else if (s.page==old_page && ((fresh_nav & 4) || g.accept)) choose(s,group,s.selection);
  }
  g.accept = false;
  g.state = s.page == Page::Play ? "play" : "title";
  g.pause_on = s.page == Page::Pause || s.page == Page::Map || s.page == Page::Keys ||
               s.page == Page::Journal || s.page == Page::Inventory || s.page == Page::Charms ||
               s.page == Page::ReturnConfirm || s.page == Page::Shop;
  g.player.position = {s.p.x,s.p.y,0};
  if (s.on("audio") && g.sfx) {
    if (s.has("release_3") && !old_release_three) g.sfx("floodworks_release_c");
    else if (s.has("release_2") && !old_release_two) g.sfx("floodworks_release_b");
    else if (s.has("release_1") && !old_release_one) g.sfx("floodworks_release_a");
    else if (s.room != old_room && s.current().district == 16 && s.current().plate) g.sfx("floodworks_alarm");
    else if (s.health < old_health || s.enemy_health < old_enemy && s.room == old_room) g.sfx("floodworks_impact");
    else if (s.pull && !old_pull) g.sfx("floodworks_line");
    else if (s.attack && !old_attack) g.sfx("floodworks_crank");
    else if (s.floor && !old_floor) g.sfx("floodworks_land");
    else if (s.room != old_room || s.objective > old_objective) g.sfx("floodworks_ready");
    else if (s.page != old_page) g.sfx("floodworks_menu");
  }
  if (s.room != old_room || s.flags.size()!=old_flags || s.cleared.size()!=old_cleared ||
      s.page == Page::Credits && old_page != s.page) save_slot(s);
  voice(g,s);
}
std::string plan(const Game& g) {
  const auto& s = *g.floodworks;
  if (s.page != Page::Play) return "Choose an inspection slot or a passage.";
  const auto& room = s.current();
  if (s.objective >= int(room.fixtures.size())) return "Continue through the right passage.";
  return "Inspect " + room.fixtures[s.objective].label;
}

bool draw(const Game& g,uint8_t* px,int w,int h,glm::vec2 pointer) {
  if (!g.floodworks) return false;
  const auto& s = *g.floodworks;
  UiCanvas c{g,px,w,h,pointer};
  if (s.page==Page::Play) { draw_play_hud(c,s); return true; }

  ApprovedScreen a(c,art_screen(s));
  if (s.page==Page::Loading) {
    a.draw("static-loading-illustration");
    return true;
  }
  if (s.page==Page::Opening) {
    a.draw("subtitle-backing-sample",{119,394,409,34});
    a.draw("subtitle-frame");
    const std::string line=s.caption.empty() ? "Receiving Deck    E or Enter to begin" : s.caption;
    a.fitting({124,396,399,31},line,12,1);
    return true;
  }
  shade(c,s.page==Page::Shop ? .33f : live_scene(s.page) ? .65f : 1.f);
  if (s.page==Page::Shop) Ui::fill(c,330,0,310,480,{dark.r,dark.g,dark.b,.56f});
  a.backdrop();
  a.draw("header-crest");
  a.draw("heading-divider");
  a.draw("footer-divider");
  a.draw("footer-left");
  a.draw("footer-right");

  const auto group=buttons(s);
  const int hover=button_under(group,pointer);
  const int selected=hover>=0 ? hover : menu_selection(group,s.selection,0);
  auto title=[&](const char* name,glm::vec4 where) { a.fitting(where,name,28,1); };
  switch (s.page) {
    case Page::Title:
      a.draw("wordmark");
      break;
    case Page::Continue: case Page::NewGame:
      title(s.page==Page::Continue ? "Continue" : "New Game",{176,67,286,42});
      break;
    case Page::NewConfirm:
      title("Begin a new inspection?",{164,127,312,62});
      break;
    case Page::Pause:
      title("Paused",{210,49,220,39});
      break;
    case Page::Settings:
      title("Settings",{186,65,268,45});
      break;
    case Page::Display:
      title("Display",{216,85,208,51});
      break;
    case Page::ReturnConfirm:
      title("Return to Title?",{164,84,312,52});
      a.fitting({168,138,304,52},"Progress is saved at the current checkpoint.",13,1);
      break;
    case Page::Map:
      title("Map",{236,51,168,40});
      draw_map(c,s,a);
      break;
    case Page::Inventory:
      draw_inventory(s,a,group,selected);
      break;
    case Page::Charms:
      title("Charms",{223,34,194,39});
      a.fitting({81,95,117,34},"Equipped",16);
      for (int i=0;i<3;++i) a.draw("equipped-empty",{220.f+79*i,80,62,70});
      a.draw("equipped-divider");
      for (int i=0;i<8;++i)
        a.draw("idle-slot-frame",{44.f+94*(i%4),184.f+92*(i/4),88,86});
      a.draw("detail-divider");
      a.fitting({444,234,177,95},"No charms collected",16);
      break;
    case Page::Shop:
      title("Shop",{399,65,178,43});
      a.draw("selected-item-frame",{353,374,264,48});
      a.fitting({370,190,242,50},"No offers available",16,1);
      break;
    case Page::Journal:
      title("Journal",{227,41,186,37});
      a.draw("index-frame-left");
      a.draw("index-frame-right");
      a.draw("index-frame-top");
      a.draw("index-frame-bottom");
      a.draw("entry-divider");
      a.fitting({45,111,128,50},s.current().id,16,1);
      a.fitting({45,169,128,78},s.current().name,14,1);
      a.fitting({212,96,369,202},s.current().brief,17);
      a.fitting({212,296,368,40},"Stations recorded   "+std::to_string(s.cleared.size()),14);
      if (!s.route.empty())
        a.fitting({220,349,364,39},(s.has("route_locked")?"Confirmed release   ":"Provisional release   ")+s.route,13,0,amber);
      break;
    case Page::Keys: {
      title("Keys",{219,65,202,43});
      constexpr const char* keys[]={"A / D or Left / Right   Move","Space   Jump (hold for height)",
          "F   Crank strike","E   Interact","X   Use spring-line socket or fork terminal",
          "Up + E   Enter marked service passage","Escape   Pause or go back"};
      for (int i=0;i<int(std::size(keys));++i) {
        const float y=142.f+36*i;
        a.fitting({142,y,360,30},keys[i],15);
        if (i+1<int(std::size(keys))) a.draw("key-row-rule",{136,y+28,362,10});
      }
      break;
    }
    case Page::Gate:
      title("Choose passage",{146,45,348,53});
      break;
    case Page::SelectRoute:
      title("Select discharge",{146,50,348,48});
      a.fitting({128,111,384,54},"The route is provisional until you confirm it at Dropwork Court.",15,1);
      break;
    case Page::Tutorial:
      title("Move and jump",{185,113,270,53});
      a.fitting({156,173,328,48},"A / D to move. Hold Space to jump higher.",15,1);
      break;
    case Page::Discovery: {
      const auto tool=std::find_if(gear.begin(),gear.end(),[&](const auto& item){return s.discovered_gear==item.flag;});
      if (tool!=gear.end()) {
        title(tool->name,{165,241,310,45});
        a.fitting({150,287,340,46},tool->detail,15,1);
      }
      break;
    }
    case Page::Defeat:
      a.draw("state-divider");
      title("Inspection interrupted",{134,172,372,69});
      break;
    case Page::Credits:
      a.draw("state-divider");
      title(s.route=="west"?"The reserve holds":"Water reaches the terraces",{146,171,348,75});
      if (s.act_frames<180) a.fitting({115,292,410,94},s.caption,16,1);
      break;
    default: break;
  }
  if (s.page==Page::Pause) a.fitting({219,414,202,34},"Enter Select    Esc Back",12,1);
  if (s.page==Page::Title) a.fitting({33,425,282,34},"W / S Move    Enter Select",12,0);
  for (int i=0;i<int(group.size());++i) {
    const auto& b=group[i];
    const auto r=b.bounds;
    const bool active=selected==i && b.enabled;
    if (s.page==Page::Inventory && b.slot>=0) continue;
    if (s.page==Page::Title && active) a.draw("selection-moth",{46,r.y-2,44,38});
    if ((s.page==Page::Continue || s.page==Page::NewGame) && b.slot>=0)
      a.draw(active?"selected-slot-frame":"empty-slot-frame",r);
    if (s.page==Page::Pause && active) a.draw("selected-row-frame",r);
    if (s.page==Page::Settings && b.label!="Back") a.draw(active?"selected-row-frame":"idle-row-frame",r);
    if (s.page==Page::NewConfirm && active) a.draw("selected-button-frame",r);
    if (active && (s.page==Page::Display || s.page==Page::ReturnConfirm || s.page==Page::Credits))
      a.draw("selection-arrow",{r.x-41,r.y+3,34,32});
    const bool left=s.page==Page::Title || s.page==Page::Display || s.page==Page::Credits;
    const int size=s.page==Page::Title?23:s.page==Page::Map?12:16;
    a.fitting({r.x+8,r.y,r.z-16,r.w},b.label,size,left?0:1,
              active?amber:b.enabled?white:muted);
  }
  return true;
}
}
