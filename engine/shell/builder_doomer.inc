// The surveyed kit is an editor palette. Only copied placements enter a saved game.
namespace BuilderDoomer {
using J=nlohmann::json;
static constexpr auto settingsKey="doomer_shooter";
static constexpr auto layoutPath="res://assets/games/doomer_shooter/kit/layout.native.json";
static constexpr auto samplesPath="res://work/cinder-split/authoring/";
static constexpr auto title="doomer shooter";
static constexpr auto nextKey="doomer shooter l2";
static const std::vector<std::string> rows={"first-person","jumping","hit-points","shooting",
  "ammo-clip-reload","ammo-unlimited","speedrun-timer"};
static const std::map<std::string,ImU32> materials={
  {"grate",IM_COL32(110,213,187,255)},{"wall",IM_COL32(113,139,161,255)},
  {"boiler",IM_COL32(197,156,119,255)},{"molten",IM_COL32(255,171,103,255)},
  {"gate",IM_COL32(98,223,255,255)}};
static const std::array<const char*,9> cells={"A1","B1","C1","A2","B2","C2","A3","B3","C3"};

static J read(const std::string& path) {
  auto result=J::parse(read_text(res_path(path)),nullptr,false);
  return result.is_object()?result:J::object();
}
static J layout() {return read(layoutPath);}
static J defaults() {
  static const J data=J::parse(
#include "builder_doomer_defaults.inc"
  );
  return data;
}
static bool active(const J& state) {return state.contains(settingsKey) && state.at(settingsKey).is_object();}
static bool numbers(const J& value,size_t count) {
  if(!value.is_array() || value.size()!=count) return false;
  return std::all_of(value.begin(),value.end(),[](const J& n){
    return n.is_number() && std::isfinite(n.get<float>());
  });
}
static bool box(const J& item) {
  if(!item.is_object() || !item.contains("p") || !numbers(item["p"],3) ||
     !item.contains("size") || !numbers(item["size"],3) || !item.contains("yaw") ||
     !item["yaw"].is_number() || !std::isfinite(item["yaw"].get<float>()) ||
     !item.contains("solid") || !item["solid"].is_boolean() ||
     !item.contains("material") || !item["material"].is_string() ||
     !materials.contains(item["material"].get<std::string>()) ||
     !item.contains("id") || !item["id"].is_string() || item["id"]=="") return false;
  return std::all_of(item["size"].begin(),item["size"].end(),[](const J& n){return n.get<float>()>0;});
}
static bool actor(const J& item) {
  if(!item.is_object() || !item.contains("id") || !item["id"].is_string()) return false;
  for(auto key:{"p","normal","facing"})
    if(!item.contains(key) || !numbers(item[key],key==std::string_view("p")?3:2)) return false;
  for(auto key:{"normal","facing"})
    if(std::hypot(item[key][0].get<float>(),item[key][1].get<float>())<.0001f) return false;
  return true;
}
static J mechanic_settings(const J& state) {
  const auto& current=state.at("mechanics");
  std::vector<std::string> selected;
  for(const auto& id:BuilderMech::requested(current))
    if(BuilderMech::contains(rows,id)) selected.push_back(id);
  return {{"enabled",selected},{"bindings",current.value("bindings",J::object())}};
}
static void compose(const J& state,J& record) {
  record["items"]=J::array();
  record["start"]={0,0,0};
  record["next"]="";
  const auto& points=state.at("points");
  for(auto key:{"start","goal","next"}) if(points.contains(key)) record[key]=points[key];
  BuilderMech::apply(mechanic_settings(state),record);
  record["items"]=J::array();
  for(auto key:{"triggers","world","level_file","enemy_ai","fall_respawn","checkpoints"}) record.erase(key);
  if(record.contains("combat") && record["combat"].is_object()) record["combat"].erase("place");
  auto data=state.at(settingsKey);
  data["boxes"]=J::array();
  data["sentinels"]=J::array();
  for(const auto& [key,item]:state.at("edits").items()) if(key.starts_with("placed/doomer/") && item.is_object()) {
    auto piece=item;
    piece.erase("cell");
    piece["builder_id"]=key;
    data["boxes"].push_back(std::move(piece));
  }
  if(state.contains("areas")) for(const auto& [key,item]:state.at("areas").items()) if(item.value("type","")=="Sentinel") {
    auto sentinel=item;
    sentinel.erase("type");
    sentinel["builder_id"]=key;
    data["sentinels"].push_back(std::move(sentinel));
  }
  record[settingsKey]=std::move(data);
}
static std::string validate(const J& state,const J& record) {
  const auto& data=record.at(settingsKey);
  const auto stage=data.value("stage","");
  if(data.value("version",0)!=4 || (stage!="L1" && stage!="L2")) return "Choose a version 4 stage.";
  if(state.at("world").value("mode","")!="levels" || !state.at("world").value("manual",false))
    return "Choose Levels and Build by hand.";
  if(!state.at("points").contains("start") || !numbers(record.at("start"),3) ||
     !record.contains("goal") || !numbers(record.at("goal"),3))
    return "Enter Start and Goal XYZ.";
  const auto normal=data.value("goal_normal",J());
  if(!numbers(normal,3) || normal[1]!=0 || std::abs(glm::length(v3(normal))-1.f)>.0001f ||
     !data.contains("start_yaw_deg") || !data["start_yaw_deg"].is_number() ||
     !std::isfinite(data["start_yaw_deg"].get<float>()) ||
     data.value("goal_width_m",0.)!=3.4 || data.value("goal_height_m",0.)!=2.9 ||
     data.value("replay_key","")!=title) return "Check the goal normal, yaw and surveyed aperture.";
  if(record.value("next","")!=(stage=="L1"?nextKey:"")) return "Check Exit for the selected stage.";
  if(data["boxes"].empty()) return "Paint at least one surveyed section.";
  std::set<std::string> ids;
  for(const auto& item:data["boxes"])
    if(!box(item) || !ids.insert(item["id"].get<std::string>()).second)
      return "Check box dimensions, material and unique survey IDs.";
  for(const auto& item:data["boxes"]) {
    const auto parent=item.value("parent","");
    if(!parent.empty() && !ids.contains(parent)) return "Place the matching blind panel for "+parent+".";
    if(item.contains("model_offset") && !numbers(item["model_offset"],3))
      return "Enter a finite model offset.";
    if(item.contains("model_scale") && (!numbers(item["model_scale"],3) ||
       std::any_of(item["model_scale"].begin(),item["model_scale"].end(),[](const J& n){return n.get<float>()<=0;})))
      return "Enter positive model scale values.";
  }
  ids.clear();
  for(const auto& item:data["sentinels"])
    if(!actor(item) || !ids.insert(item["id"].get<std::string>()).second)
      return "Check Sentinel coordinates, directions and unique encounter IDs.";
  if(ids!=std::set<std::string>{stage+"-A2",stage+"-B1",stage+"-C2"})
    return "Place the three stage Sentinels A2, B1 and C2.";
  const auto mechanics=mechanic_settings(state);
  const auto result=BuilderMech::resolve(BuilderMech::catalogue(mechanics),BuilderMech::requested(mechanics));
  for(const auto& id:rows) if(id!="speedrun-timer" && !result.active.contains(id))
    return "Resolve the required mechanic: "+id;
  if(!record.value("fp",false) || record.value("combat",J::object()).value("health",0)!=100 ||
     record.value("guns",J::object()).value("carry",J())!=J::array({"doomer_nailgun"}))
    return "Apply the first-person, 100 HP and nailgun bindings.";
  if(BuilderMech::contains(BuilderMech::requested(mechanics),"speedrun-timer") && !result.active.contains("speedrun-timer"))
    return "Resolve the selected speedrun timer.";
  return {};
}
}
