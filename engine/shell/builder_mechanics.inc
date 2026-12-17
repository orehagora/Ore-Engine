#include "mechanic_overlays.h"
#include <algorithm>
#include <cctype>
#include <map>
#include <vector>

namespace BuilderMech {
using J = nlohmann::json;

struct Entry {
  std::string id, name, category, group, status, notes, unavailable;
  std::string evidence, keywords;
  bool research=false;
  std::vector<std::string> needs;
  Json preset = Json::object();
};

struct Catalog {
  size_t generation=0;
  std::vector<Entry> entries;
  std::map<std::string, size_t> indices;
  std::map<std::string, std::vector<size_t>> categories;
  std::map<std::string, std::vector<size_t>> children;
  std::vector<size_t> roots;
  Json presets = Json::array();

  const Entry* find(const std::string& id) const {
    const auto it = indices.find(id);
    return it == indices.end() ? nullptr : &entries[it->second];
  }
};

static std::string string_at(const Json& object, const char* key) {
  const Json value = json_get(object, key, Json());
  return value.is_string() ? value.get<std::string>() : std::string{};
}

// Catalogue toggles are descriptive prose, not a generic JSON path schema.
static Json typed_patch(const std::string& id) {
  // The shared falling-board reader consumes these values on the next load.
  if (id == "bosses") return Json::parse(R"({"combat":{"health":20},"bosses":{"warden":{"kind":"zombie","called":"Warden","health":60,"scale":1.2,"ahead":4,"attacks":{"slam":{"shape":"mark","at":"self","radius":2,"windup":1.2,"damage":3,"recover":1.5}}}}})");
  if (id == "well-grid") return {{"grid_board",{{"w",10},{"h",20}}}};
  if (id == "piece-spawn-top") return {{"grid_board",{{"spawn",{{"x",3},{"y",0}}}}}};
  if (id == "piece-slide-repeat") return {{"grid_board",{{"frame_step",true},{"das",10},{"arr",3}}}};
  if (id == "soft-drop") return {{"grid_board",{{"frame_step",true},{"soft_rate",2},{"soft_points",1}}}};
  if (id == "hard-drop") return {{"grid_board",{{"frame_step",true},{"hard_drop",true},{"hard_points",2}}}};
  if (id == "lock-delay") return {{"grid_board",{{"frame_step",true},{"lock_frames",24},{"lock_resets",8}}}};
  if (id == "gravity-by-level") return {{"grid_board",{{"frame_step",true},{"gravity",{48,38,30,23,18,14,10,7,5,3}}}}};
  if (id == "score-by-lines") return {{"grid_board",{{"points",{0,100,300,500,800}}}}};
  if (id == "level-up-by-lines") return {{"grid_board",{{"per_level",8}}}};
  if (id == "line-clear-entry-delay") return {{"grid_board",{{"frame_step",true},{"clear_frames",15},{"entry_frames",6}}}};
  if (id == "randomiser-reroll") return {{"grid_board",{{"supply","reroll"}}}};
  if (id == "piece-shapes" || id == "randomiser-bag-seven") {
    auto shapes=Json::parse(R"({"dot":{"cells":[[0,0]]},"pair":{"cells":[[0,0],[1,0]]},"line":{"cells":[[0,0],[1,0],[2,0]]},"corner":{"cells":[[0,0],[0,1],[1,1]]},"square":{"cells":[[0,0],[1,0],[0,1],[1,1]]},"cross":{"cells":[[1,0],[0,1],[1,1],[2,1],[1,2]]},"cup":{"cells":[[0,0],[2,0],[0,1],[1,1],[2,1]]}})");
    Json board={{"pieces",shapes}};
    if(id=="randomiser-bag-seven") board["supply"]="bag";
    return {{"grid_board",board}};
  }
  if (id == "next-piece-preview") return {{"grid_board",{{"preview",3}}}};
  if (id == "hold-piece-swap") return {{"grid_board",{{"hold",true}}}};
  if (id == "ghost-landing-outline") return {{"grid_board",{{"ghost",true}}}};
  if (id == "rotate-wall-kick") return {{"grid_board",{{"kicks",Json::parse("[[0,0],[-1,0],[1,0],[0,-1],[-2,0],[2,0]]")}}}};
  if (id == "line-clear") return {{"grid_board",{{"frame_step",true},{"clear_frames",8}}}};
  if (id == "t-spin-scoring") return {{"grid_board",{{"scoring",{{"tspin",{400,800,1200,1600}},{"tspin_mini",{100,200,400}}}}}}};
  if (id == "combo-chain-bonus") return {{"grid_board",{{"scoring",{{"combo",75}}}}}};
  if (id == "back-to-back-bonus") return {{"grid_board",{{"scoring",{{"b2b",1.5}}}}}};
  if (id == "perfect-clear-bonus") return {{"grid_board",{{"scoring",{{"perfect",{0,800,1200,1800,2000}}}}}}};
  if (id == "first-person" || id == "mouse-look") return {{"fp", true}};
  if (id == "dash-freeze") return {{"platformer", {{"dash_freeze", 0.05}}}};
  if (id == "climbing") return {{"platformer", {{"grip", true}}}};
  if (id == "room-camera") return {{"platformer", {{"room_camera", true}}}};
  if (id == "hit-points") return {{"combat", {{"health", 20}}}};
  if (id == "melee-attack") return {{"melee", Json::object()}};
  if (id == "fall-respawn") return {{"traverse", {{"kill_y", -12.0}}}};
  if (id == "inventory") return {{"pack", Json::object()}};
  if (id == "round-end-skip") return {{"match", {{"rounds", {{"skip_s", 1.0}}}}}};
  // Arena::setup uses the game's built-in creatures and Survival knockback.
  if (id == "enemy-ai") return {{"combat", {{"place", {{{"kind", "zombie"}, {"at", {0, 0.1, -2.5}}}}}}}};
  if (id == "ambient-wildlife") return {{"combat", {{"place", {{{"kind", "goat"}, {"at", {-2, 0.1, -1}}}}}}}};
  if (id == "knockback" || id == "health-bar" || id == "walking-sim-combat") return {{"combat", Json::object()}};
  if (id == "creature-pathfinding") return {{"nav", {{"kinds", "hostile"}}}};
  if (id == "loot-drops") return {{"combat", {{"drops", {{"any", {{"coin", 1, 2}}}}}}}};
  if (id == "xp-levels") return {{"character", {{"curve", {{"base", 10}, {"per", 5}}}, {"xp", {{"/killed", 5}, {"discoveries", 2}}}}}};
  // Progress::setup reads continue points from authored items and provides the save menu.
  if (id == "checkpoints")
    return {{"saves", {{"rule", "checkpoint"}, {"at_gates", true}}},
            {"items", {{{"glb", "res://assets/level/checkpoint_flag/checkpoint_flag.glb"},
                        {"p", {1.5, 0.0, -1.5}}, {"checkpoint", "First checkpoint"}, {"spawn", 0.0}}}}};
  if (id == "level-flags") return {{"saves", {{"keep", {"flags", "world"}}}}};
  if (id == "save-slots") return {{"saves", {{"slots", 3}}}};
  if (id == "save-load") return {{"saves", {{"rule", "anywhere"}, {"slots", 3}}}};
  if (id == "achievements")
    return {{"achievements", {{{"id", "builder_first_win"}, {"name", "First Finish"},
                                {"text", "Complete the game once."}, {"at", "/ev/win"}, {"n", 1},
                                {"plan", "Reach the goal"}}}}};
  if (id == "positional-audio") return {{"positional_audio", {{"range", 40}, {"per_doubling", 6}}}};
  if (id == "music-ambience") return {{"ambience", "ambience_dungeon"}};
  if (id == "kill-feed") return {{"match", {{"kill_feed", {{"lines", 5}, {"secs", 5}}}}}};
  if (id == "round-end-summary" || id == "round-mvp") return {{"tactical", {{"pick", 0}, {"mvp", Json::object()}}}};
  if (id == "team-damage")
    return {{"match", {{"friendly_fire", true}}},
            {"tactical", {{"pick", 0}, {"team_damage", {{"bullets", 0.5}, {"grenades", 0.5}, {"own", 1.0}}}}}};
  return Json::object();
}

static bool included_in_base(const std::string& id) {
  return id == "piece-rotate" || id == "walking" || id == "real-time" || id == "interact-use" ||
         id == "creature-animation" || id == "reach-goal" || id == "pickups" ||
         id == "footsteps" || id == "title-menu" || id == "loading-screen" || id == "level-clear";
}

static Json game_preset(Json patch, const std::string& id, const std::string& mode) {
  // The World pane owns layout and progression targets. Mechanics can add configured
  // items or spawns but cannot replace the authored layout with a sample level.
  for (const char* key : {"title", "prompt", "genre", "level_file", "start", "goal", "next",
                          "sky", "ambient", "mechanic_overlays", "sections"})
    patch.erase(key);
  if (patch.contains("side") && patch["side"].is_object()) patch["side"].erase("tiles");
  if (patch.contains("items") && patch["items"].is_array()) {
    size_t index = 0;
    for (auto& item : patch["items"]) {
      if (item.is_object()) item["builder_id"] = "preset/" + id + "/" + mode + "/" + std::to_string(index);
      ++index;
    }
  }
  return patch;
}

static const Catalog& catalogue(const J& settings=J::object()) {
  const Json& source = Lib::read_ref(Mech::MECHANICS, Json::object());
  const auto rows = source.find("mechanics");
  const Json* first = rows != source.end() && rows->is_array() && !rows->empty() ? &rows->front() : nullptr;
  static const Json* last = nullptr;
  static Catalog cache;
  static J previous;
  static size_t lastRevision=0;
  J bindings=settings.value("bindings",J::object());
  if (first == last && previous==bindings && lastRevision==MechanicJobs::revision) return cache;
  lastRevision=MechanicJobs::revision;
  previous=bindings;
  for(auto& [id,job]:MechanicJobs::approved.items())
    if(!bindings.contains(id)) bindings[id]=job.at("binding");
  last = first;
  static size_t version=0;
  cache = Catalog{};
  cache.generation=++version;
  if (!first) return cache;
  for (const auto& row : *rows) {
    if (!row.is_object()) continue;
    Entry entry;
    entry.id = string_at(row, "id");
    if (entry.id.empty() || cache.find(entry.id)) continue;
    entry.name = string_at(row, "name");
    entry.category = string_at(row, "category");
    entry.group = string_at(row, "group");
    // Underwater is a state of Swimming on this mover. Its own walking
    // prerequisite would otherwise exclude it from every project.
    if(entry.id=="underwater") entry.group.clear();
    if(entry.id=="randomiser-bag-seven" || entry.id=="randomiser-reroll") entry.group="board-supply";
    entry.status = string_at(row, "status");
    entry.notes = string_at(row, "notes");
    entry.evidence = string_at(row,"where");
    Json needs = json_get(row, "needs", Json::array());
    if (needs.is_array())
      for (const auto& need : needs)
        if (need.is_string()) entry.needs.push_back(need.get<std::string>());
    if (entry.id == "round-end-summary" || entry.id == "round-mvp" || entry.id == "team-damage")
      entry.needs.push_back("team-match");
    const Json raw = json_get(row, "record", Json::object());
    for (const char* mode : {"any", "Walking sim"}) {
      Json patch = json_get(raw, mode, Json());
      if (!patch.is_object()) continue;
      patch = game_preset(std::move(patch), entry.id, mode);
      if (!patch.empty()) entry.preset[mode] = std::move(patch);
    }
    if (entry.status == "not done") entry.unavailable = "Unimplemented";
    else if (entry.preset.empty() && typed_patch(entry.id).empty() && !included_in_base(entry.id)) {
      const std::string toggle = string_at(row, "toggle");
      if (!raw.empty() && raw.contains("Block sandbox") && !raw.contains("Walking sim") && !raw.contains("any"))
        entry.unavailable = "Block sandbox only";
      else if (toggle.starts_with("streamer record")) entry.unavailable = "Streamer preset only";
      else if (toggle.starts_with("versus.platform") || toggle.starts_with("fighter profile"))
        entry.unavailable = "Requires an authored fighter";
      else if (toggle.starts_with("relay") || toggle.starts_with("chamber_select"))
        entry.unavailable = "Requires an authored relay campaign";
      else entry.unavailable = "No standalone configuration";
    }
    if(MechanicJobs::approved.contains(entry.id)) {
      entry.status="done";
      entry.evidence="Approved by Astra. "+MechanicJobs::approved.at(entry.id).value("review","");
    }
    if(bindings.contains(entry.id) && bindings[entry.id].is_object() && !bindings[entry.id].empty()) {
      auto patch=game_preset(Json::parse(bindings[entry.id].dump()),entry.id,"custom");
      if(!patch.empty()) {
        entry.preset={{"Walking sim",patch},{"custom_override",true}};
        entry.unavailable.clear();
      }
    }
    cache.presets.push_back({{"id", entry.id}, {"group", entry.group}, {"record", entry.preset}});
    cache.categories[entry.category].push_back(cache.entries.size());
    cache.indices.emplace(entry.id, cache.entries.size());
    cache.entries.push_back(std::move(entry));
  }
  // Research relationships describe provenance, not gameplay prerequisites.
  const auto& extra=Lib::read_ref("res://library/catalog/studio_mechanics.json",Json::array());
  for(const auto& row:extra) {
    if(!row.is_array() || row.size()!=7) continue;
    Entry e;
    e.id=row[0].get<std::string>();
    if(e.id.empty() || cache.find(e.id)) continue;
    e.research=true;
    e.name=e.id;
    std::replace(e.name.begin(),e.name.end(),'-',' ');
    std::replace(e.name.begin(),e.name.end(),'_',' ');
    e.category=row[1].get<std::string>();
    e.status=row[2].get<std::string>();
    e.notes=row[3].get<std::string>();
    e.evidence=row[4].get<std::string>();
    e.keywords=row[6].get<std::string>();
    e.unavailable=e.status=="done"?"Coded for a specific game. Needs a binding":"No verified implementation";
    for(auto& alias:row[5]) e.notes+="  Related: "+alias.get<std::string>();
    if(MechanicJobs::approved.contains(e.id)) {
      e.status="done";
      e.evidence="Approved by Astra. "+MechanicJobs::approved.at(e.id).value("review","");
    }
    if(bindings.contains(e.id) && bindings[e.id].is_object() && !bindings[e.id].empty()) {
      auto patch=game_preset(Json::parse(bindings[e.id].dump()),e.id,"custom");
      if(!patch.empty()) {
        e.preset={{"Walking sim",patch},{"custom_override",true}};
        e.unavailable.clear();
        cache.presets.push_back({{"id",e.id},{"group",""},{"record",e.preset}});
      }
    }
    cache.categories[e.category].push_back(cache.entries.size());
    cache.indices.emplace(e.id,cache.entries.size());
    cache.entries.push_back(std::move(e));
  }
  for(auto& e:cache.entries) {
    e.keywords+=" "+e.id+" "+e.name+" "+e.category+" "+e.notes;
    for(auto& c:e.keywords) c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }
  // Every dependency is an edge. Cover isolated cycles too (e.g. a paired camera
  // and look mode), without recursing back into an ancestor while drawing.
  for(size_t i=0;i<cache.entries.size();++i) {
    bool root=true;
    for(const auto& need:cache.entries[i].needs) if(cache.find(need)) {
      cache.children[need].push_back(i);
      root=false;
    }
    if(root) cache.roots.push_back(i);
  }
  std::set<size_t> reached;
  std::function<void(size_t)> visit=[&](size_t i) {
    if(!reached.insert(i).second) return;
    auto it=cache.children.find(cache.entries[i].id);
    if(it!=cache.children.end()) for(auto child:it->second) visit(child);
  };
  for(auto i:cache.roots) visit(i);
  for(size_t i=0;i<cache.entries.size();++i) if(!reached.contains(i)) {
    cache.roots.push_back(i);
    visit(i);
  }
  return cache;
}

static std::vector<std::string> requested(const J& settings) {
  std::vector<std::string> ids;
  if (!settings.is_object()) return ids;
  const auto it = settings.find("enabled");
  if (it == settings.end() || !it->is_array()) return ids;
  for (const auto& item : *it)
    if (item.is_string() && std::find(ids.begin(), ids.end(), item.get_ref<const std::string&>()) == ids.end())
      ids.push_back(item.get<std::string>());
  return ids;
}

struct Resolution {
  std::vector<std::string> ordered;
  std::set<std::string> active;
  std::map<std::string, std::string> groups, conflicts, blocked;
};

struct Issue {
  std::string conflict, blocked;
};

static bool collect(const Catalog& cat, const Entry& entry, Resolution& resolved, Issue& issue) {
  if (resolved.active.contains(entry.id)) return true;
  if (!entry.unavailable.empty()) {
    issue.blocked = entry.id;
    return false;
  }
  if (!entry.group.empty()) {
    const auto found = resolved.groups.find(entry.group);
    if (found != resolved.groups.end() && found->second != entry.id) {
      issue.conflict = found->second;
      return false;
    }
    resolved.groups.emplace(entry.group, entry.id);
  }
  // The catalogue includes intentional cycles, such as first person and mouse look.
  resolved.active.insert(entry.id);
  for (const auto& id : entry.needs)
    if (const auto* need = cat.find(id); need && !collect(cat, *need, resolved, issue)) return false;
  resolved.ordered.push_back(entry.id);
  return true;
}

static Resolution resolve(const Catalog& cat, const std::vector<std::string>& ids) {
  Resolution accepted;
  // Latest explicit selection wins. Roll back every dependency of a rejected branch.
  for (auto it = ids.rbegin(); it != ids.rend(); ++it) {
    const Entry* entry = cat.find(*it);
    if (!entry) continue;
    if(!entry->unavailable.empty()) {accepted.blocked.emplace(*it,*it);continue;}
    Resolution next = accepted;
    Issue issue;
    if (collect(cat, *entry, next, issue)) accepted = std::move(next);
    else if (!issue.blocked.empty()) accepted.blocked.emplace(*it, std::move(issue.blocked));
    else accepted.conflicts.emplace(*it, std::move(issue.conflict));
  }
  Resolution ordered;
  for (const auto& id : ids) {
    if (!accepted.active.contains(id)) continue;
    const Entry* entry = cat.find(id);
    Issue issue;
    collect(cat, *entry, ordered, issue);
  }
  ordered.conflicts = std::move(accepted.conflicts);
  ordered.blocked = std::move(accepted.blocked);
  return ordered;
}

static void offset_from_start(Json& point, const Json& start) {
  if (!start.is_array() || start.size() != 3 || !std::all_of(start.begin(), start.end(), [](const Json& n) { return n.is_number(); }))
    return;
  for (size_t axis = 0; axis < 3; ++axis) point[axis] = point[axis].get<double>() + start[axis].get<double>();
  point[1] = point[1].get<double>() - 0.12;
}

static Json choices(const Catalog& cat, const Resolution& resolved, const Json& start, Json& spawns) {
  Json result = Json::array();
  for (const auto& id : resolved.ordered) {
    const Entry* entry = cat.find(id);
    if (!entry || !entry->unavailable.empty()) continue;
    Json patch = entry->preset.contains("custom_override") ? Json::object() : typed_patch(id);
    if (patch.contains("combat") && patch["combat"].contains("place")) {
      for (auto& spawn : patch["combat"]["place"]) {
        offset_from_start(spawn["at"], start);
        spawns.push_back(std::move(spawn));
      }
      patch["combat"].erase("place");
    }
    if (entry->preset.empty() && patch.empty()) continue;
    Json items = Json::array();
    if (patch.contains("items")) {
      Json projected = game_preset(std::move(patch), id, "builder");
      items = std::move(projected["items"]);
      projected.erase("items");
      patch = std::move(projected);
      for (auto& item : items) offset_from_start(item["p"], start);
    }
    Json choice = {{"id", id}, {"patch", std::move(patch)}};
    if (!items.empty()) choice["append_items"] = std::move(items);
    if (entry->preset.contains("Walking sim")) choice["preset"] = "Walking sim";
    result.push_back(std::move(choice));
  }
  return result;
}

void apply(const J& settings, J& freshGameRecord) {
  if (!freshGameRecord.is_object() || freshGameRecord.value("genre", "Walking sim") != "Walking sim") return;
  const Catalog& cat = catalogue(settings);
  const Resolution resolved = resolve(cat, requested(settings));
  if (!resolved.active.contains("jumping")) freshGameRecord["ground_jump"] = false;
  const Json start = freshGameRecord.value("start", J::array());
  Json spawns = Json::array();
  Json overlays = choices(cat, resolved, start, spawns);
  if (overlays.empty()) return;
  Json authored = freshGameRecord;
  authored["mechanic_overlays"] = std::move(overlays);
  Json record = Mech::compose(std::move(authored), cat.presets).record;
  if(record.contains("grid_board") && record["grid_board"].is_object()) {
    auto& board=record["grid_board"];
    if(board.value("mode","")=="fall") {
      if(!board.contains("hard_drop")) board["hard_drop"]=false;
      if(!board.contains("kicks")) board["kicks"]=Json::parse("[[0,0]]");
      if(board.contains("scoring")) {
        if(!board["scoring"].contains("combo")) board["scoring"]["combo"]=0;
        if(!board["scoring"].contains("b2b")) board["scoring"]["b2b"]=1.0;
      }
    }
  }
  if (!spawns.empty()) {
    Json& place = record["combat"]["place"];
    if (!place.is_array()) place = Json::array();
    for (auto& spawn : spawns)
      if (std::find(place.begin(), place.end(), spawn) == place.end()) place.push_back(std::move(spawn));
  }
  freshGameRecord = std::move(record);
}

static std::string lower(std::string text) {
  for (char& ch : text) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  return text;
}

static void drag(const std::string& id,const char* type="ORE_MECHANIC") {
  if(ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID)) {
    ImGui::SetDragDropPayload(type,id.c_str(),id.size()+1);
    ImGui::TextUnformatted(id.c_str());
    ImGui::EndDragDropSource();
  }
}
static int filter=0;
static bool matches(const Entry& entry, const std::string& search) {
  if(filter==1 && entry.status!="done") return false;
  if(filter==2 && entry.status=="done") return false;
  return search.empty() || entry.keywords.find(search)!=std::string::npos;
}

static bool contains(const std::vector<std::string>& ids, const std::string& id) {
  return std::find(ids.begin(), ids.end(), id) != ids.end();
}

static std::string dependency_names(const Catalog& cat, const Entry& entry) {
  std::string text;
  for (const auto& need : entry.needs) {
    if (!text.empty()) text += ", ";
    const Entry* definition = cat.find(need);
    text += definition ? definition->name : need;
  }
  return text;
}

static bool needs_entry(const Catalog& cat, const std::string& id, const std::string& target,
                        std::set<std::string>& visited) {
  if (id == target) return true;
  const Entry* entry = cat.find(id);
  if (!entry || !visited.insert(id).second) return false;
  return std::any_of(entry->needs.begin(), entry->needs.end(), [&](const std::string& need) {
    return needs_entry(cat, need, target, visited);
  });
}

static std::string configure;
static bool draw_entry(const Catalog& cat, const Entry& entry, const Resolution& resolved,
                       std::vector<std::string>& ids,float nameWidth=0) {
  const bool explicit_choice = contains(ids, entry.id);
  const bool required = resolved.active.contains(entry.id) && !explicit_choice;
  bool checked = explicit_choice || required;
  ImGui::PushID(entry.id.c_str());
  if (required) ImGui::PushItemFlag(ImGuiItemFlags_MixedValue, true);
  float rowY=ImGui::GetCursorPosY();
  const bool changed = ImGui::Checkbox("##enable", &checked);
  if (required) ImGui::PopItemFlag();
  const bool checkbox_hover = ImGui::IsItemHovered();
  if(ImGui::IsItemClicked(1)) configure=entry.id;
  if (changed) {
    if (checked) {
      ids.erase(std::remove(ids.begin(), ids.end(), entry.id), ids.end());
      ids.push_back(entry.id);
    } else {
      std::erase_if(ids, [&](const std::string& id) {
        std::set<std::string> visited;
        return needs_entry(cat, id, entry.id, visited);
      });
    }
  }
  std::string label = entry.name;
  const bool coded=entry.status=="done";
  const char* code=coded?"Coded":entry.status=="partial"?"Partial":entry.status=="not done"?"Not coded":"Unverified";
  if(!nameWidth) {
    ImGui::SameLine();
    ImGui::TextColored(coded?ImVec4(.54f,.94f,.42f,1):ImVec4(1,.73f,.27f,1),"%s",code);
  }
  const auto phase=MechanicJobs::phase(entry.id);
  const auto conflict = resolved.conflicts.find(entry.id);
  const auto blocked = resolved.blocked.find(entry.id);
  if (!phase.empty()) label+=" ["+phase+"]";
  else if (conflict != resolved.conflicts.end()) label += " [conflict]";
  else if (!entry.unavailable.empty() || blocked != resolved.blocked.end()) label += " [pending]";
  else if (entry.preset.contains("custom_override")) label += " [custom]";
  else if (entry.status == "partial") label += " [partial]";
  ImGui::SameLine();
  float nameX=ImGui::GetCursorPosX();
  ImGui::PushTextWrapPos(nameWidth?nameX+nameWidth:0);
  ImGui::TextUnformatted(nameWidth?entry.name.c_str():label.c_str());
  drag(entry.id);
  if(ImGui::IsItemClicked(1)) configure=entry.id;
  ImGui::PopTextWrapPos();
  if (checkbox_hover || ImGui::IsItemHovered()) {
    ImGui::BeginTooltip();
    ImGui::PushTextWrapPos(ImGui::GetFontSize() * 32);
    ImGui::TextUnformatted(entry.id.c_str());
    if(!phase.empty()) ImGui::TextWrapped("%s  %s",phase.c_str(),MechanicJobs::status.at(entry.id).value("message","").c_str());
    else if(!coded) ImGui::TextWrapped("Enable to queue Sol and Astra. Runs with Auto Generation on.");
    if(!entry.evidence.empty()) ImGui::TextWrapped("Code: %s",entry.evidence.c_str());
    if(!entry.research && !entry.unavailable.empty()) ImGui::TextDisabled("Global preset pending");
    if (!entry.unavailable.empty()) ImGui::TextWrapped("%s in this game", entry.unavailable.c_str());
    else if (included_in_base(entry.id)) ImGui::TextUnformatted("Built into the base game");
    if (conflict != resolved.conflicts.end()) ImGui::TextWrapped("Conflicts with %s", conflict->second.c_str());
    if (blocked != resolved.blocked.end() && blocked->second != entry.id) {
      if (const Entry* need = cat.find(blocked->second))
        ImGui::TextWrapped("Requires %s (%s)", need->name.c_str(), need->unavailable.c_str());
    }
    if (required) ImGui::TextUnformatted("Enabled by a dependent mechanic. Uncheck to clear dependent selections.");
    if (!entry.needs.empty()) ImGui::TextWrapped("Requires %s", dependency_names(cat, entry).c_str());
    if (!entry.notes.empty()) ImGui::TextWrapped("%s", entry.notes.c_str());
    ImGui::PopTextWrapPos();
    ImGui::EndTooltip();
  }
  if(nameWidth) {
    float height=ImGui::CalcTextSize(entry.name.c_str(),nullptr,false,nameWidth).y;
    ImGui::SetCursorPos({nameX,rowY+std::max(height,ImGui::GetFrameHeight())});
    const char* state=conflict!=resolved.conflicts.end()?"Conflict":!entry.unavailable.empty() || blocked!=resolved.blocked.end()?"Pending":entry.preset.contains("custom_override")?"Custom":"Ready";
    ImGui::TextColored(coded?ImVec4(.54f,.94f,.42f,1):ImVec4(1,.73f,.27f,1),"%s  /  %s",code,phase.empty()?state:phase.c_str());
  }
  ImGui::PopID();
  return changed;
}

static bool draw_category(const Catalog& cat, const std::string& category, const std::vector<size_t>& rows,
                          const std::string& search, const Resolution& resolved, std::vector<std::string>& ids) {
  const bool filtered = !search.empty();
  if (filtered && std::none_of(rows.begin(), rows.end(), [&](size_t idx) { return matches(cat.entries[idx], search); }))
    return false;
  std::string title = category;
  if (!title.empty()) title[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(title[0])));
  if (filtered) ImGui::SetNextItemOpen(true, ImGuiCond_Always);
  if (category == "movement") ImGui::SetNextItemOpen(true, ImGuiCond_Once);
  ImGui::PushID(category.c_str());
  bool changed = false;
  if (ImGui::TreeNodeEx(title.c_str(), ImGuiTreeNodeFlags_SpanAvailWidth)) {
    const bool movement = !filtered && category == "movement";
    const std::vector<std::string> showcase = {"jumping", "double-jump", "dash", "dash-freeze", "refill-crystal", "climbing"};
    if (movement) {
      for (const auto& id : showcase) {
        const auto* entry = cat.find(id);
        if (!entry) continue;
        const bool nested = id == "double-jump" || id == "dash-freeze" || id == "refill-crystal";
        if (nested) ImGui::Indent();
        changed |= draw_entry(cat, *entry, resolved, ids);
        if (nested) ImGui::Unindent();
      }
    }
    size_t shown=0;
    const int pageKey=ImGui::GetID("page");
    auto storage=ImGui::GetStateStorage();
    int page=storage->GetInt(pageKey);
    int total=0;
    for(auto idx:rows) if(matches(cat.entries[idx],search)) ++total;
    if(page*60>=total) page=0;
    if(total>60) {
      if(ImGui::SmallButton("<")) page=std::max(0,page-1);
      ImGui::SameLine(); ImGui::Text("%d / %d",page+1,(total+59)/60);
      ImGui::SameLine(); if(ImGui::SmallButton(">")) page=std::min((total-1)/60,page+1);
      storage->SetInt(pageKey,page);
    }
    for (size_t idx : rows) {
      const auto& entry = cat.entries[idx];
      if (movement && contains(showcase, entry.id)) continue;
      if (matches(entry, search) && int(shown++/60)==page) changed |= draw_entry(cat, entry, resolved, ids);
    }
    ImGui::TreePop();
  }
  ImGui::PopID();
  return changed;
}

static bool dependency_tree(const Catalog& cat, size_t i, const Resolution& resolved,
                            std::vector<std::string>& ids, std::set<size_t>& ancestors) {
  if(!ancestors.insert(i).second) return false;
  const auto& entry=cat.entries[i];
  auto found=cat.children.find(entry.id);
  ImGui::PushID(static_cast<int>(i));
  bool expanded=false;
  if(found!=cat.children.end()) {
    expanded=ImGui::TreeNodeEx("##branch",ImGuiTreeNodeFlags_NoTreePushOnOpen|ImGuiTreeNodeFlags_OpenOnArrow);
    ImGui::SameLine();
  }
  bool changed=draw_entry(cat,entry,resolved,ids);
  if(expanded) {
    ImGui::Indent(10);
    for(auto child:found->second) changed|=dependency_tree(cat,child,resolved,ids,ancestors);
    ImGui::Unindent(10);
  }
  ImGui::PopID();
  ancestors.erase(i);
  return changed;
}

bool draw(J& settings) {
  ImGui::TextUnformatted("Mechanics");
  static char buffer[256] = {};
  static bool focused=false;
  if(!focused && !g_studio_mechanic.empty() && g_studio_mechanic!="@tutorial") {
    focused=true;
    snprintf(buffer,sizeof buffer,"%s",g_studio_mechanic.c_str());
  }
  ImGui::SetNextItemWidth(-1);
  ImGui::InputTextWithHint("##mechanic_search", "Search mechanics", buffer, sizeof(buffer));
  static int view=0;
  bool reset=false;
  if(chrome::button("List",{},view==0)) view=0,reset=true;
  ImGui::SameLine();
  if(chrome::button("Groups",{},view==1)) view=1,reset=true;
  ImGui::SameLine();
  if(chrome::button("Tree",{},view==2)) view=2,reset=true;
  if(reset) buffer[0]=0,filter=0;
  const Catalog& cat = catalogue(settings);
  if (cat.entries.empty()) {
    ImGui::TextWrapped("Mechanics catalogue unavailable.");
    return false;
  }
  std::vector<std::string> ids = requested(settings);
  const Resolution resolved = resolve(cat, ids);
  std::string search = lower(buffer);
  for(int n=0;n<3;++n) {
    if(n) ImGui::SameLine();
    if(chrome::button(n==0?"All":n==1?"Coded":"Pending",{},filter==n)) {
      filter=n;view=0;reset=true;
      if(!n) {buffer[0]=0;search.clear();}
    }
  }
  ImGui::TextDisabled("Drag a name  /  RMB to bind");
  static std::string editing,fragment,problem;
  if(!configure.empty()) {
    editing=configure; configure.clear();
    fragment=settings.value("bindings",J::object()).value(editing,J::object()).dump(2);
    problem.clear();
    ImGui::OpenPopup("Mechanic binding");
  }
  if(ImGui::BeginPopupModal("Mechanic binding",nullptr,ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::TextUnformatted(editing.c_str());
    ImGui::PushTextWrapPos(400);
    ImGui::TextUnformatted("Advanced: replace this game's preset with Ore JSON fields. Use fields your runtime supports. A binding cannot implement missing code. Switching off removes its contribution.");
    ImGui::PopTextWrapPos();
    ImGui::InputTextMultiline("##fragment",&fragment,{400,165});
    if(chrome::action("Bind")) {
      J patch=J::parse(fragment,nullptr,false);
      problem.clear();
      if(!patch.is_object() || patch.empty()) problem="Enter a non-empty JSON object.";
      else for(auto k:{"builder","customised","title","prompt","genre","items","world","level_file","start","goal","next","mechanic_overlays","sky","ambient","sections"})
        if(patch.contains(k)) problem=std::string("Reserved field: ")+k;
      if(problem.empty()) {
        settings["bindings"][editing]=patch;
        ImGui::CloseCurrentPopup();
      }
    }
    ImGui::SameLine();
    if(chrome::button("Restore default")) {
      if(settings.contains("bindings")) settings["bindings"].erase(editing);
      ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if(chrome::button("Cancel")) ImGui::CloseCurrentPopup();
    if(!problem.empty()) ImGui::TextWrapped("%s",problem.c_str());
    ImGui::EndPopup();
  }
  ImGui::TextDisabled("%u active / %u mechanics", static_cast<unsigned>(resolved.active.size()), static_cast<unsigned>(cat.entries.size()));
  for(auto& id:ids) {
    auto phase=MechanicJobs::phase(id);
    if(phase.empty() || phase=="Ready") continue;
    ImGui::TextWrapped("%s / %s",id.c_str(),phase.c_str());
    if(phase=="Blocked" || phase=="Rejected") {
      if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s",MechanicJobs::status.at(id).value("message","").c_str());
      if(ImGui::SmallButton("Retry job")) MechanicJobs::request(id);
    }
    break;
  }
  if (!resolved.blocked.empty() || !resolved.conflicts.empty())
    ImGui::TextDisabled("%u requested, pending or conflicting",
                        static_cast<unsigned>(resolved.blocked.size() + resolved.conflicts.size()));
  struct EndResults {~EndResults(){ImGui::EndChild();}};
  ImGui::BeginChild("Library results",{-1,-1});
  EndResults endResults;
  bool changed = false;
  if(reset) ImGui::SetScrollY(0);
  if(!view || !search.empty() || filter) {
    // Keep all matches in one scroll range. Measure wrapped labels only when
    // the catalogue, query or typography changes, then draw just visible rows.
    static std::vector<size_t> hits;
    static std::vector<float> offsets;
    static std::string lastQuery;
    static size_t generation=0;
    static float lastWidth=0,lastFont=0;
    auto query=std::to_string(filter)+search;
    const float width=ImGui::GetContentRegionAvail().x;
    const float nameWidth=std::max(32.f,width-ImGui::GetFrameHeight()-ImGui::GetStyle().ItemSpacing.x);
    if(query!=lastQuery || generation!=cat.generation || width!=lastWidth || lastFont!=ImGui::GetFontSize()) {
      if(query!=lastQuery || generation!=cat.generation) {
        hits.clear();lastQuery=query;generation=cat.generation;
        for(size_t i=0;i<cat.entries.size();++i) if(matches(cat.entries[i],search)) hits.push_back(i);
        std::sort(hits.begin(),hits.end(),[&](size_t l,size_t r){return cat.entries[l].name<cat.entries[r].name;});
        ImGui::SetScrollY(0);
      }
      lastWidth=width;lastFont=ImGui::GetFontSize();
      offsets.assign(1,0);
      for(auto i:hits) {
        float height=ImGui::CalcTextSize(cat.entries[i].name.c_str(),nullptr,false,nameWidth).y;
        offsets.push_back(offsets.back()+std::max(height,ImGui::GetFrameHeight())+ImGui::GetTextLineHeight()+10);
      }
    }
    if(hits.empty()) ImGui::TextDisabled("No matches. Select All to reset.");
    const float y=ImGui::GetCursorPosY(),scroll=ImGui::GetScrollY();
    size_t first=std::lower_bound(offsets.begin(),offsets.end(),scroll-y)-offsets.begin();
    if(first) --first;
    for(size_t j=first;j<hits.size() && y+offsets[j]<scroll+ImGui::GetWindowHeight();++j) {
      ImGui::SetCursorPosY(y+offsets[j]);
      changed|=draw_entry(cat,cat.entries[hits[j]],resolved,ids,nameWidth);
    }
    ImGui::SetCursorPosY(y+offsets.back());
    ImGui::Dummy({1,1});
    if(changed) settings["enabled"]=ids;
    return changed;
  }
  if(view==2) {
    std::set<size_t> ancestors;
    for(auto root:cat.roots) if(!cat.entries[root].research) changed|=dependency_tree(cat,root,resolved,ids,ancestors);
    if(ImGui::TreeNode("Research by category")) {
      for(const auto& [category,rows]:cat.categories) changed|=draw_category(cat,category,rows,search,resolved,ids);
      ImGui::TreePop();
    }
    if(changed) settings["enabled"]=ids;
    return changed;
  }
  const std::vector<std::string> first = {"movement", "platforming", "camera", "progression", "interaction"};
  for (const auto& category : first) {
    const auto found = cat.categories.find(category);
    if (found != cat.categories.end()) changed |= draw_category(cat, category, found->second, search, resolved, ids);
  }
  for (const auto& [category, rows] : cat.categories)
    if (!contains(first, category)) changed |= draw_category(cat, category, rows, search, resolved, ids);
  if (changed) settings["enabled"] = ids;
  return changed;
}

bool check(std::string& error) {
  const auto fail = [&](const char* message) { error = message; return false; };
  const Catalog& cat = catalogue();
  if (cat.entries.size() < 20000 || cat.entries.size() != cat.indices.size()) return fail("Builder mechanics catalogue is incomplete");
  for (const auto& entry : cat.entries) {
    for (const auto& dependency : entry.needs)
      if (dependency.find(':') == std::string::npos && !cat.find(dependency))
        return fail("Builder mechanics catalogue has an unknown dependency");
  }
  const J base = {{"genre", "Walking sim"}, {"start", {1, 2, 3}}};
  J game = base;
  BuilderMech::apply({{"enabled", {"dash-freeze", "refill-crystal", "double-jump"}}}, game);
  if (game.value("platformer", J::object()).value("dash_freeze", 0.0) != 0.05 ||
      !game["platformer"].value("dash", false) || !game["platformer"].value("refills", false) ||
      game["platformer"].value("jumps", 0) != 2 || game["items"].size() != 1 || game["start"] != base["start"] ||
      game["items"][0].value("builder_id", "") != "preset/refill-crystal/Walking sim/0")
    return fail("Builder mechanics did not compose typed settings, presets and dependencies");
  game = base;
  BuilderMech::apply({{"enabled", {"refill-crystal", "wind-zone"}}}, game);
  const J both_items = game.value("items", J::array());
  game = base;
  BuilderMech::apply({{"enabled", {"wind-zone"}}}, game);
  const J wind_items = game.value("items", J::array());
  if (both_items.size() != 2 || wind_items.size() != 1 || wind_items.back() != both_items.back() ||
      both_items.front().value("builder_id", "") == wind_items.back().value("builder_id", ""))
    return fail("Builder mechanics reused or moved a preset item ID when disabling another mechanic");
  game = base;
  BuilderMech::apply({{"enabled", {"mouse-look", "top-down"}}}, game);
  if (!game.contains("top_down") || game.value("fp", true)) return fail("Builder mechanics did not resolve a camera conflict");
  game = base;
  BuilderMech::apply({{"enabled", {"top-down", "mouse-look"}}}, game);
  if (game.contains("top_down") || !game.value("fp", false)) return fail("Builder mechanics did not resolve a dependency cycle");
  game = base;
  BuilderMech::apply({{"enabled", {"streamer-talk-mouth", "fighter-recall", "voxel-world", "relay-result"}}}, game);
  J no_jump = base;
  no_jump["ground_jump"] = false;
  if (game != no_jump) return fail("Builder mechanics applied an unsupported selection or its dependencies");
  game = base;
  BuilderMech::apply({{"enabled", {"side-scroller"}}}, game);
  if (!game.contains("side") || game["side"].contains("tiles") || game["start"] != base["start"])
    return fail("Builder mechanics replaced the authored level with catalogue tiles");
  game = base;
  BuilderMech::apply(J::object(), game);
  if (game != no_jump) return fail("Builder mechanics enabled jumping with an empty selection");
  game = base;
  BuilderMech::apply({{"enabled", {"jumping"}}}, game);
  if (!game.contains("ground_jump") || !game["ground_jump"].is_object())
    return fail("Builder mechanics did not enable ground jumping");
  game = base;
  game["items"] = {{{"builder_id", "world/0/floor"}}};
  BuilderMech::apply({{"enabled", {"checkpoints", "save-slots", "creature-pathfinding", "ambient-wildlife", "positional-audio"}}}, game);
  if (!game.contains("nav") || !game.contains("positional_audio") ||
      game.value("saves", J::object()).value("slots", 0) != 3 ||
      game["items"].size() != 2 || game["items"][0].value("builder_id", "") != "world/0/floor" ||
      game["items"][1].value("builder_id", "") != "preset/checkpoints/builder/0" ||
      game.value("combat", J::object()).value("place", J::array()).size() != 2)
    return fail("Builder mechanics did not append a checkpoint, restore dependent modes or combine creature spawns");
  return true;
}

} // namespace BuilderMech
