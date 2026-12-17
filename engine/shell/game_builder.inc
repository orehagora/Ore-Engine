// The authoring state stores decisions and per-item edits. Rebuild from a clean
// base so removing a choice cannot leave a preset's merged fields behind.
#include "builder_areas.inc"
#include "builder_doomer.inc"
namespace Builder {
using J = nlohmann::json;
static J initial() {
  return {{"world",J::object()},{"mechanics",{{"enabled",{"jumping","dash","dash-freeze"}}}},
          {"edits",J::object()},{"points",J::object()},{"serial",0}};
}
static J compose(const J& state,J* markers=nullptr) {
  J r={{"genre","Walking sim"},{"player","res://assets/actors/cadet/cadet.glb"},
       {"cam",{{"offset",{0,4,6.5}}}},{"mover",{{"jump",1.0},{"gravity",22},{"speed",4},{"accel",30},{"lock",""}}},
       {"items",J::array()}};
  if(BuilderDoomer::active(state)) {
    BuilderDoomer::compose(state,r);
    return r;
  }
  auto world=state.at("world");
  BuilderWorld::Settings config(world);
  bool manual=config.mode==2 && world.value("manual",false);
  if(manual) world["count"]=1;
  BuilderWorld::apply(world,r);
  if(manual) {
    auto floor=r.at("items").at(0);
    r["items"]=J::array({floor});
    r.erase("goal");
  }
  if(state.at("points").contains("start")) r["start"]=state["points"]["start"];
  BuilderMech::apply(state.at("mechanics"),r);
  std::string scope=std::string(BuilderWorld::modes[config.mode])+"/";
  if(config.mode==3) scope+=std::string(BuilderWorld::structures[config.structure])+"/";
  if(manual) scope+="manual/";
  const auto& edits=state.at("edits");
  J items=J::array();
  int n=0;
  for(auto& item:r["items"]) {
    if(item.contains("builder_unit")) item["builder_id"]=scope+item.at("builder_id").get<std::string>();
    if(!item.contains("builder_id")) item["builder_id"]="preset/"+std::to_string(n++);
    auto it=edits.find(item.at("builder_id").get<std::string>());
    if(it==edits.end()) items.push_back(std::move(item));
    else if(it->is_object()) items.push_back(*it);
  }
  for(auto& [id,item]:edits.items())
    if(id.starts_with("placed/") && item.is_object()) items.push_back(item);
  r["items"]=std::move(items);
  for(auto& [key,p]:state.at("points").items())
    if(key=="start" || key=="goal" || key=="next") r[key]=p;
  if(state.contains("areas")) Areas::apply(state.at("areas"),r,markers);
  return r;
}
static J save_projection(J record,const J& state,const std::string& name) {
  const bool doomer=BuilderDoomer::active(state);
  record["prompt"]=doomer?Lib::norm(name):name;
  record["title"]=doomer?BuilderDoomer::title:name;
  record["builder"]=state;
  record["builder_approvals"]=MechanicJobs::keys();
  record["customised"]=true;
  return record;
}
struct Session {
  J state=initial(), saved=state, game;
  J doomer_preview;
  J markers=J::array();
  Json original;
  EdHistory undo;
  std::string title="My Game", key, status, brush="piece:key", selection, filter;
  int tool=0,unit=0,revision=0,received=0,spawns=-1;
  bool open=false, sending=false, pending=true, deferred=false, fit=true, gesture=false, external=false;
  bool dragging=false;
  glm::vec3 drag_start{};
  J drag_item;
  ULONGLONG last=0;
  glm::vec3 center{0};
  float distance=30,yaw=0.58f,pitch=-0.85f;
  std::string camera;
  std::string doomer_cell="A1",doomer_sentry;
  bool doomer_roof=false;
  bool doomer_masks=false;
  int index() const {
    if(selection.empty() || !game.contains("items")) return -1;
    int i=0;
    for(auto& item:game.at("items")) {
      if(item.value("builder_id","")==selection) return i;
      ++i;
    }
    return -1;
  }
  void changed(const J& before,bool force=false) {
    if(before==state) return;
    if(!gesture) undo.push(before);
    gesture=ImGui::IsMouseDown(0);
    status.clear();
    deferred=!force && !state["world"].value("live",true);
    pending=!deferred;
  }
  void frame_all() {
    if(fit) {
      if(BuilderDoomer::active(state)) {
        center={24,0,24};distance=51;yaw=0;pitch=-1.54f;fit=false;
        return;
      }
      glm::vec3 lo=v3(game["start"]),hi=lo;
      for(auto& item:game["items"]) if(item.contains("p") && item["p"].is_array() && item["p"].size()==3) {
        auto p=v3(item["p"]);
        lo=glm::min(lo,p); hi=glm::max(hi,p);
      }
      center=(hi+lo)*.5f;
      distance=std::clamp(glm::length(hi-lo)*.66f+6,10.f,260.f);
      fit=false;
    }
  }
  void rebuild() {
    markers=J::array();game=compose(state,&markers);
    doomer_preview=BuilderDoomer::active(state)?state:J();
    frame_all();
    pending=deferred=false;
    sending=true;
  }
  void send() {
    auto& w=g_workers[0];
    if(BuilderDoomer::active(state)) {
      if(spawns>=0 && w.proc && w.shm) post_event(w,"ed_builder_end","");
      spawns=-1;
      if(pending) rebuild();
      return;
    }
    if(!lvl_running(w)) return;
    if(w.spawns!=spawns) sending=true,spawns=w.spawns,camera.clear();
    auto now=GetTickCount64();
    if(pending && now-last>=110) rebuild();
    if(sending && game.is_object()) {
      J scene={{"revision",++revision}};
      for(auto k:{"items","world","start","goal","sun","sky","ambient","fog_range","platformer"})
        if(game.contains(k)) scene[k]=game[k];
      for(auto& marker:markers) scene["items"].push_back(marker);
      auto file=ore_path("run/builder-"+std::to_string(GetCurrentProcessId())+".json");
      if(!write_atomic(file,scene.dump())) {status="Could not write preview.";return;}
      post_event(w,"ed_builder",file);
      sending=false; last=now; camera.clear();
    }
    if(received!=revision && now-last>3500) sending=true;
    glm::vec3 eye=center+distance*glm::vec3(sinf(yaw)*cosf(pitch),-sinf(pitch),cosf(yaw)*cosf(pitch));
    char out[160];
    snprintf(out,sizeof out,"%.4f %.4f %.4f %.4f %.4f %d",eye.x,eye.y,eye.z,yaw,pitch,index());
    if(camera!=out) post_event(w,"ed_builder_cam",camera=out);
  }
  bool save() {
    auto name=Lib::norm(title);
    if(name.empty() || title.size()>150) {status="Use a game name of 1 to 150 characters.";return false;}
    if(external && name==key) {status="External level edits detected. Choose another name for this builder version.";return false;}
    if(deferred) {status="Apply the world changes before saving.";return false;}
    if(pending || game.is_null()) rebuild();
    J record=save_projection(game,state,title);
    if(BuilderDoomer::active(state)) {
      status=BuilderDoomer::validate(state,record);
      if(!status.empty()) return false;
      const auto stage=record.at("doomer_shooter").at("stage");
      if(name!=(stage=="L1"?BuilderDoomer::title:BuilderDoomer::nextKey)) {
        status="Use the saved key for the selected stage.";
        return false;
      }
      if(stage=="L1") {
        const auto& games=records("game");
        if(!games.contains(BuilderDoomer::nextKey) ||
           games.at(BuilderDoomer::nextKey).value("doomer_shooter",Json::object()).value("stage","")!="L2") {
          status="Save the L2 Builder project before linking L1.";
          return false;
        }
      }
    }
    // The library reads every number as a double, rounds floats and sorts keys.
    // Keep the same representation in the optimistic save guard as on disk.
    Json output=json_parse(json_text(Json::parse(record.dump()),""));
    status=Lib::save_record("game",name,output,name!=key,name==key ? &original : nullptr);
    if(!status.empty()) return false;
    key=name; original=std::move(output); saved=state; external=false;
    status="Saved "+title;
    return true;
  }
};
static Session s;
#include "builder_tree.inc"
#include "builder_doomer_controls.inc"
static void stop() {
  if(s.spawns>=0 && g_workers[0].proc && g_workers[0].shm)
    post_event(g_workers[0],"ed_builder_end","");
  s.spawns=-1;
  s.open=false;
}
static void load(const std::string& key) {
  Session fresh;
  fresh.open=true;
  fresh.revision=s.revision;
  if(!key.empty()) {
    const auto& all=records("game");
    if(!all.contains(key)) {s.status="Game no longer exists.";return;}
    fresh.original=all.at(key);
    fresh.key=key;
    fresh.title=prompt_of_rec(fresh.original,key);
    fresh.state=fresh.saved=J::parse(fresh.original.at("builder").dump());
    fresh.rebuild();
    auto disk=J::parse(fresh.original.dump());
    auto keys=disk.value("builder_approvals",J::array());
    for(auto field:{"builder","builder_approvals","prompt","title","customised"}) disk.erase(field);
    fresh.external=!json_eq(Json::parse(disk.dump()),json_parse(json_text(Json::parse(fresh.game.dump()),"")));
    if(fresh.external && keys!=MechanicJobs::keys()) {
      // Compare against the binding set that existed when this project was saved.
      auto current=MechanicJobs::approved;
      for(auto& [id,job]:current.items())
        if(std::find(keys.begin(),keys.end(),id)==keys.end()) MechanicJobs::approved.erase(id);
      ++MechanicJobs::revision;
      try {
        auto original=compose(fresh.state);
        fresh.external=!json_eq(Json::parse(disk.dump()),json_parse(json_text(Json::parse(original.dump()),"")));
      } catch(...) {fresh.external=true;}
      MechanicJobs::approved=std::move(current);++MechanicJobs::revision;
      if(!fresh.external) fresh.status="New mechanics applied. Save to update Play.";
    }
    if(fresh.external) fresh.status="External changes detected. Showing the last builder settings. Save under a new name.";
    if(BuilderDoomer::active(fresh.state) && fresh.original.value("title","")!=BuilderDoomer::title)
      fresh.status="The public title will be restored on save.";
  }
  s=std::move(fresh);
}
static void hit(const std::string& text) {
  int rev,tool,i;
  glm::vec3 p;
  float t;
  if(sscanf(text.c_str(),"%d %d %d %f %f %f %f",&rev,&tool,&i,&p.x,&p.y,&p.z,&t)!=7 ||
     rev!=s.revision || s.pending || s.deferred || !s.open) return;
  J before=s.state;
  auto& items=s.game["items"];
  if(tool>=6 && tool<=8 && t>0) {
    auto obj=Areas::create(tool,p);
    int serial=s.state.value("serial",0)+1;
    s.state["serial"]=serial;
    if(tool==8 && area() && area()->at("type")!="Trigger") obj["target"]=s.selection;
    s.selection=obj.value("type","")+" "+std::to_string(serial);
    s.state["areas"][s.selection]=obj;
  } else if(i>=(int)items.size() && i<(int)(items.size()+s.markers.size()) && (tool==0 || tool==3)) {
    s.selection=s.markers[i-items.size()].value("builder_id","");
    if(tool==3) {s.state["areas"].erase(s.selection);s.selection.clear();}
    else if(area()) {
      s.dragging=true;s.drag_item=*area();s.drag_start=v3(s.drag_item["p"]);
    }
  } else if(tool==2 && t>0) {
    J tmp={{"items",J::array()}};
    if(s.brush==BuilderWorld::model_path(BuilderWorld::floorModel)) {
      p.x=roundf(p.x*.5f)*2; p.z=roundf(p.z*.5f)*2;
      p.y=roundf(p.y*5.f)*.2f-.2f;
    } else if(s.state["world"].value("mode","")=="puzzle") {
      p.x=roundf(p.x); p.z=roundf(p.z);
    }
    int n=s.brush.starts_with("piece:")?ed_add_piece(tmp,s.brush.substr(6),p):ed_add(tmp,s.brush,p);
    if(n<0) return;
    auto item=tmp["items"][n];
    int serial=s.state.value("serial",0)+1;
    s.state["serial"]=serial;
    s.selection="placed/"+std::to_string(serial);
    item["builder_id"]=s.selection;
    if(item.contains("kind")) item["id"]="placed_"+std::to_string(serial);
    s.state["edits"][s.selection]=item;
  } else if((tool==4 || tool==5) && t>0) {
    s.state["points"][tool==4?"start":"goal"]={p.x,p.y+.1f,p.z};
  } else if(i>=0 && i<(int)items.size()) {
    auto item=items[i];
    s.selection=item.at("builder_id").get<std::string>();
    s.unit=item.value("builder_unit",s.unit);
    if(tool==0 && item.contains("p")) {
      s.dragging=true;
      s.drag_item=item;
      s.drag_start=v3(item["p"]);
    }
    if(tool==1) {
      item["yaw"]=item.value("yaw",0.f)+90.f;
      s.state["edits"][s.selection]=item;
    } else if(tool==3) {
      s.state["edits"][s.selection]=nullptr;
      s.selection.clear();
    }
  } else s.selection.clear();
  if(before!=s.state) { s.undo.push(before); s.pending=true; }
}
static void viewport() {
  auto& w=g_workers[0];
  const bool doomer=BuilderDoomer::active(s.state);
  if(doomer) doomer_toolbar();
  else {
  const char* tools[]={"Move","Rotate","Paint","Erase","Start","Goal"};
  for(int i=0;i<6;i++) {
    if(i && ImGui::GetContentRegionAvail().x>ImGui::CalcTextSize(tools[i]).x+26) ImGui::SameLine();
    if(chrome::button(tools[i],{},s.tool==i)) s.tool=i;
  }
  const char* placement[]={"Monster","NPC","Trigger"};
  for(int i=0;i<3;i++) {
    if(ImGui::GetContentRegionAvail().x>105) ImGui::SameLine();
    if(chrome::button(placement[i],{},s.tool==i+6)) s.tool=i+6;
    BuilderMech::drag(std::to_string(i+6),"ORE_PLACE");
  }
  if(s.tool==2) {
    if(chrome::button("Floor tile")) s.brush=BuilderWorld::model_path(BuilderWorld::floorModel);
    ImGui::SameLine();
    if(chrome::button("Wall")) s.brush=BuilderWorld::model_path(BuilderWorld::wallModel);
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##brush",s.brush.c_str())) {
      ImGui::InputTextWithHint("##filter","Find a piece or model",&s.filter);
      for(auto& a:palette()) if(lower(a.name).find(lower(s.filter))!=std::string::npos) {
        ImGui::PushID(a.path.c_str());
        if(ImGui::Selectable(a.name.c_str(),a.path==s.brush)) s.brush=a.path;
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
  }
  }
  ImGui::TextDisabled("RMB orbit  /  Middle pan  /  Wheel zoom");
  auto area=ImGui::GetContentRegionAvail();
  float width=std::max(80.f,std::min(area.x,(area.y-50)*4/3));
  if(!doomer && (!w.tex || !lvl_running(w))) { ImGui::TextWrapped("Waiting for the game worker in Game engine mode.");return; }
  if(!doomer && !s.received) { ImGui::TextDisabled("Preparing the 3D scene...");return; }
  ImGui::SetCursorPosX(ImGui::GetCursorPosX()+std::max(0.f,(area.x-width)*.5f));
  const auto origin=ImGui::GetCursorScreenPos();
  if(doomer) ImGui::InvisibleButton("##survey-view",{width,width*.75f});
  else ImGui::Image((ImTextureID)(intptr_t)w.tex,{width,width*.75f},{0,1},{1,0});
  auto& io=ImGui::GetIO();
  if(doomer) doomer_overlay(origin,width);
  else area_overlay(origin,width);
  auto drop=doomer?std::string{}:dropped("ORE_PLACE");
  if(!drop.empty() && s.received==s.revision && !s.deferred) {
    char args[100];
    snprintf(args,sizeof args,"%f %f %d %d",(io.MousePos.x-origin.x)/width,(io.MousePos.y-origin.y)/(width*.75f),std::stoi(drop),s.revision);
    post_event(w,"ed_builder_pick",args);
    s.tool=0;
  }
  if(!doomer) assign(dropped());
  if(!ImGui::IsMouseDown(0)) s.dragging=false;
  if(s.dragging && s.tool==0 && ImGui::IsMouseDragging(0) && !s.selection.empty()) {
    auto delta=ImGui::GetMouseDragDelta(0);
    float units=2*s.distance*tanf(glm::radians(30.f))/(width*.75f);
    float x=units*delta.x,z=units*delta.y/std::max(.18f,-sinf(s.pitch));
    auto p=s.drag_start+glm::vec3(cosf(s.yaw)*x+sinf(s.yaw)*z,0,-sinf(s.yaw)*x+cosf(s.yaw)*z);
    if(io.KeyShift) p.x=roundf(p.x),p.z=roundf(p.z);
    s.drag_item["p"]={p.x,p.y,p.z};
    if(Builder::area()) (*Builder::area())["p"]=s.drag_item["p"];
    else s.state["edits"][s.selection]=s.drag_item;
  }
  if(ImGui::IsItemHovered()) {
    s.distance=std::clamp(s.distance*powf(.87f,io.MouseWheel),2.f,300.f);
    if(ImGui::IsMouseDragging(1)) {
      s.yaw-=io.MouseDelta.x*.01f;
      s.pitch=std::clamp(s.pitch-io.MouseDelta.y*.01f,-1.54f,-.1f);
    }
    if(ImGui::IsMouseDragging(2)) {
      float dx=-io.MouseDelta.x*s.distance/width, dz=-io.MouseDelta.y*s.distance/width;
      s.center+=glm::vec3(cosf(s.yaw)*dx+sinf(s.yaw)*dz,0,-sinf(s.yaw)*dx+cosf(s.yaw)*dz);
    }
    if(doomer && ImGui::IsMouseClicked(0)) doomer_hit(origin,width);
    if(!doomer && ImGui::IsMouseClicked(0) && s.received==s.revision && !s.deferred) {
      char args[100];
      snprintf(args,sizeof args,"%f %f %d %d",(io.MousePos.x-origin.x)/width,(io.MousePos.y-origin.y)/(width*.75f),s.tool,s.revision);
      post_event(w,"ed_builder_pick",args);
    }
  }
  if(doomer) return;
  auto& world=s.state["world"];
  ImGui::Text("Room %02d",s.unit+1);
  ImGui::SameLine();
  bool pin=BuilderWorld::pinned(world,s.unit);
  if(ImGui::Checkbox("Pin room",&pin)) BuilderWorld::toggle_pin(world,s.unit);
  if(ImGui::GetContentRegionAvail().x>135) ImGui::SameLine();
  if(chrome::button("Regenerate")) {BuilderWorld::reseed(world);s.pending=true;s.deferred=false;}
  if(ImGui::GetContentRegionAvail().x>200) ImGui::SameLine();
  if(chrome::button("Fit view") && s.game.is_object()) {s.fit=true;s.frame_all();}
  ImGui::SameLine();
  ImGui::TextDisabled("%zu changes",s.state["edits"].size());
}
static void inspector() {
  int i=s.index();
  if(i<0) return;
  auto item=s.game.at("items")[i];
  ImGui::SeparatorText("Selection");
  if(model_image(item.value("glb",""),64)) ImGui::SameLine();
  ImGui::TextWrapped("%s",s.selection.c_str());
  if(s.state["edits"].contains(s.selection)) item=s.state["edits"][s.selection];
  if(!item.is_object()) return;
  auto p=v3(item["p"]);
  float rot=item.value("yaw",0.f),scale=item.value("scale",1.f);
  ImGui::TextUnformatted("Position  X / Y / Z");
  ImGui::SetNextItemWidth(-1);
  bool edit=ImGui::DragFloat3("##pos",&p.x,.05f,0,0,"%.2f");
  edit|=ImGui::DragFloat("Yaw",&rot,1);
  edit|=ImGui::DragFloat("Scale",&scale,.01f,.05f,50.f,"%.2f",ImGuiSliderFlags_AlwaysClamp);
  if(item.contains("kind")) for(auto k:{"id","key","flag","sets","next"}) {
    if(item.contains(k) && !item[k].is_string()) continue;
    auto val=item.value(k,"");
    if(ImGui::InputText(k,&val)) {if(val.empty()) item.erase(k); else item[k]=val; edit=true;}
  }
  if(edit) {
    item["p"]={p.x,p.y,p.z};item["yaw"]=rot;item["scale"]=scale;
    s.state["edits"][s.selection]=item;
  }
  if(chrome::button("Reset item")) s.state["edits"].erase(s.selection);
}
static void workspace() {
  if(!ImGui::IsMouseDown(0)) s.gesture=false;
  auto before=s.state;
  static bool started=false;
  if(!started && !g_studio_mechanic.empty()) {
    started=true;
    if(BuilderMech::catalogue().find(g_studio_mechanic)) {
      s.title="Mechanic test - "+g_studio_mechanic;
      s.state["mechanics"]["enabled"]=J::array({"jumping",g_studio_mechanic});
    }
  }
  static std::string requested;
  bool replace=false;
  ImGui::SetNextItemWidth(std::clamp(ImGui::GetContentRegionAvail().x*.21f,130.f,290.f));
  ImGui::InputTextWithHint("##title","Game name",&s.title);
  ImGui::SameLine();
  if(chrome::button("Open")) ImGui::OpenPopup("Builder games");
  if(ImGui::BeginPopup("Builder games")) {
    bool any=false;
    for(auto& [key,r]:records("game").items()) if(r.contains("builder") && r["builder"].is_object()) {
      any=true;
      if(ImGui::Selectable(key.c_str())) requested=key,replace=true;
    }
    if(!any) ImGui::TextDisabled("Save a builder game first.");
    ImGui::EndPopup();
  }
  ImGui::SameLine();
  if(chrome::button("+ New game")) requested.clear(),replace=true;
  if(replace) {
    if(s.saved!=s.state || (!s.key.empty() && Lib::norm(s.title)!=s.key)) ImGui::OpenPopup("Unsaved game");
    else {load(requested);return;}
  }
  if(ImGui::BeginPopupModal("Unsaved game",nullptr,ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::TextUnformatted("Discard your unsaved changes?");
    if(chrome::button("Discard")) {load(requested);ImGui::CloseCurrentPopup();}
    ImGui::SameLine();
    if(chrome::button("Cancel")) ImGui::CloseCurrentPopup();
    ImGui::EndPopup();return;
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(s.undo.past.empty());
  if(chrome::button("Undo") && s.undo.undo(s.state)) s.pending=true,s.deferred=false,before=s.state;
  ImGui::EndDisabled(); ImGui::SameLine();
  ImGui::BeginDisabled(s.undo.future.empty());
  if(chrome::button("Redo") && s.undo.redo(s.state)) s.pending=true,s.deferred=false,before=s.state;
  ImGui::EndDisabled(); ImGui::SameLine();
  if(chrome::action("Save")) s.save();
  if(ImGui::GetContentRegionAvail().x>146) ImGui::SameLine();
  if(chrome::button("Play from here")) {
    if(g_stream_mode!=StreamMode::GameEngine) s.status="Switch to Game engine to play.";
    else if(s.save()) {
      stop(); submit_prompt("game",s.title); g_editor=false; return;
    }
  }
  ImGui::Separator();
  const bool doomer=BuilderDoomer::active(s.state);
  if(doomer) {
    ImGui::TextUnformatted("First person  /  Levels  /  Build by hand");
    ImGui::SameLine();
    bool live=s.state["world"].value("live",true);
    if(ImGui::Checkbox("Live update",&live)) s.state["world"]["live"]=live;
  } else setup_bar();
  float width=ImGui::GetContentRegionAvail().x;
  float side=std::clamp(width*.225f,175.f,360.f);
  float h=std::max(160.f,ImGui::GetContentRegionAvail().y-35);
  ImGui::BeginChild("Mechanics",{side,h},ImGuiChildFlags_Borders);
  if(!doomer) {
  ImGui::SeparatorText("Characters & NPCs");
  if(area() && area()->at("type")!="Trigger") {
    if(model_image(Areas::model(area()->value("kind","")),42)) ImGui::SameLine();
    ImGui::TextWrapped("%s",group_title(s.selection).c_str());
  }
  if(ImGui::TreeNode("Actor behaviours")) {
    for(auto& key:Areas::branches) {
      if(area() && area()->at("type")!="Trigger") tree_node(*area(),key);
      else {ImGui::TextUnformatted(key.c_str());BuilderMech::drag(key);}
    }
    ImGui::TreePop();
  }
  }
  BuilderMech::draw(s.state["mechanics"]);
  ImGui::EndChild();ImGui::SameLine();
  ImGui::BeginChild("Live preview",{std::max(160.f,width-2*side-2*ImGui::GetStyle().ItemSpacing.x),h},ImGuiChildFlags_Borders);
  ImGui::SeparatorText("Live preview");
  float room=ImGui::GetContentRegionAvail().y;
  float graphHeight=ImGui::GetTextLineHeightWithSpacing()+4*(ImGui::GetFrameHeight()+3)+22;
  ImGui::BeginChild("Map",{-1,std::max(280.f,room-graphHeight-ImGui::GetStyle().ItemSpacing.y)});
  viewport();
  ImGui::EndChild();
  ImGui::BeginChild("Mechanic graph",{-1,graphHeight});
  if(doomer) doomer_mechanic_graph();
  else graph();
  ImGui::EndChild();
  ImGui::EndChild();ImGui::SameLine();
  ImGui::BeginChild("World",{side,h},ImGuiChildFlags_Borders);
  for(auto& id:BuilderMech::requested(s.state["mechanics"])) {
    if(!MechanicJobs::status.contains(id) || (doomer && MechanicJobs::phase(id)=="Ready")) continue;
    auto& job=MechanicJobs::status.at(id);
    ImGui::SeparatorText("Mechanic jobs");
    ImGui::TextWrapped("%s",id.c_str());
    ImGui::TextColored({1,.6f,.82f,1},"%s",MechanicJobs::phase(id).c_str());
    if(job.contains("history")) for(auto& step:job.at("history")) {
      ImGui::BulletText("%s",step.at("phase").get<std::string>().c_str());
      auto note=step.value("note","");
      if(!note.empty()) ImGui::TextWrapped("%s",note.c_str());
    }
    if(!job.value("message","").empty()) ImGui::TextWrapped("%s",job.value("message","").c_str());
    break;
  }
  if(doomer) doomer_inspector();
  else {
  if(s.state.contains("areas") && !s.state["areas"].empty()) {
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##focus",area()?group_title(s.selection).c_str():"Game & world")) {
      if(ImGui::Selectable("Game & world")) s.selection.clear();
      for(auto& [id,obj]:s.state["areas"].items()) if(ImGui::Selectable(group_title(id).c_str(),s.selection==id)) s.selection=id;
      ImGui::EndCombo();
    }
    if(area()) area_panel(*area());
  }
  ImGui::SeparatorText("World");
  auto& world=s.state["world"];
  if(BuilderWorld::draw(world) && (world.value("mode","procedural")!=before["world"].value("mode","procedural") ||
     world.value("structure","rooms")!=before["world"].value("structure","rooms"))) s.fit=true;
  if(world.value("mode","procedural")=="levels") {
    bool manual=world.value("manual",false);
    if(ImGui::Checkbox("Build by hand",&manual)) world["manual"]=manual,s.fit=true;
    if(manual) ImGui::TextWrapped("Paint from the starting tile. Place a goal or exit to finish.");
  }
  inspector();
  doomer_setup();
  }
  if(!s.state["world"].value("live",true) && chrome::action("Apply changes")) s.pending=true,s.deferred=false;
  ImGui::SeparatorText("Exit");
  auto next=s.state["points"].value("next","");
  ImGui::SetNextItemWidth(-1);
  if(ImGui::InputTextWithHint("##next","Next game key",&next)) {
    if(next.empty()) s.state["points"].erase("next"); else s.state["points"]["next"]=Lib::norm(next);
  }
  ImGui::EndChild();
  if(!BuilderDoomer::active(s.state) && before["mechanics"]!=s.state["mechanics"]) {
    auto prior=BuilderMech::requested(before["mechanics"]);
    const auto& cat=BuilderMech::catalogue(s.state["mechanics"]);
    for(auto& id:BuilderMech::requested(s.state["mechanics"])) if(!BuilderMech::contains(prior,id)) {
      const auto* entry=cat.find(id);
      if(entry && entry->status!="done" && !entry->preset.contains("custom_override")) MechanicJobs::request(id);
    }
  }
  if(!g_studio_mechanic.empty() && s.received==s.revision && s.received && !s.pending) {
    static std::string last,path;
    auto phase=MechanicJobs::phase(g_studio_mechanic);
    if(!phase.empty() && phase!=last && !g_shot.load()) {
      last=phase;
      std::string name;
      for(unsigned char c:phase) if(std::isalpha(c)) name+=char(c);
      path=res_path("res://work/studio-mechanics/live/"+name+".png");
      g_shot=path.c_str();
    }
  }
  s.changed(before,s.pending);
  s.send();
  ImGui::TextWrapped("%s   %s",s.deferred?"Apply changes to preview":s.pending || (!doomer && s.received!=s.revision)?"Updating preview":
    s.saved!=s.state || s.key!=Lib::norm(s.title)?"Unsaved edits":"Ready",s.status.empty()?MechanicJobs::message.c_str():s.status.c_str());
}
static bool panel() {
  if(s.open && !g_editor_focus.empty() && g_editor_focus!="Game Builder") stop();
  if(g_editor_focus=="Game Builder") {g_editor_focus.clear();s.open=true;}
  if(!s.open) {
    if(auto* level=ImGui::FindWindowByName("Level");level && level->DockId)
      ImGui::SetNextWindowDockID(level->DockId,ImGuiCond_FirstUseEver);
    if(ImGui::Begin("Game Builder")) {
      dock_bezel();
      if(g_lvl.worker>=0) ImGui::TextWrapped("Leave the Level editor before editing another game.");
      else if(chrome::action("Open Game Builder")) s.open=true;
    }
    ImGui::End();
    if(!s.open) return false;
  }
  auto* vp=ImGui::GetMainViewport();
  ImGui::SetNextWindowPos({vp->Pos.x,vp->Pos.y+84});
  ImGui::SetNextWindowSize({vp->Size.x,vp->Size.y-84});
  ImGui::Begin("Builder workspace",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings);
  bool first=true;
  for(auto label:{"Code","Prompts","Simulator","Level","Game Builder","Usage","Poses"}) {
    if(!first) ImGui::SameLine();
    first=false;
    bool selected=std::string_view(label)=="Game Builder";
    if(chrome::button(label,{},selected) && !selected) {g_editor_focus=label;stop();}
  }
  if(s.open) {
    try {workspace();}
    catch(const std::exception& e) {s.status=e.what();s.pending=false;s.deferred=true;log_line("Builder: %s",e.what());}
  }
  ImGui::End();
  return true;
}
}
void studio_mechanic_tick() {
  MechanicJobs::interactive=true;
  auto& session=Builder::s;
  const auto previousCount=MechanicJobs::approved.size();
  bool hadApproval=MechanicJobs::approved.contains(g_studio_mechanic);
  if(MechanicJobs::refresh()) {
    if(session.open && ((!hadApproval && MechanicJobs::approved.contains(g_studio_mechanic)) ||
       (g_studio_mechanic=="@tutorial" && MechanicJobs::approved.size()>previousCount))) {
      extern void studio_worker_ready();
      studio_worker_ready();
    }
    MechanicJobs::message="Astra approved new mechanics. Library updated.";
    if(!session.deferred) session.pending=true;
    if(session.open) session.status=MechanicJobs::message;
  }
}
static void builder_event(const std::string& name,const std::string& what) {
  if(name=="ed_built") Builder::s.received=atoi(what.c_str());
  else Builder::hit(what);
}
// Called only by --shot ... builder with the shell's disposable library.
bool builder_shot_state(int step) {
  using namespace Builder;
  if(step<0) return s.open && !s.pending && !s.sending && s.received>0 && s.received==s.revision;
  if(step==0) {
    s.state["template"]="ARPG";
    s.state["mechanics"]["enabled"]=Areas::genres.at("ARPG");
    s.selection="Monster 1";
    s.state["areas"][s.selection]=Areas::create(6,{1,0,1});
    s.state["areas"][s.selection]["name"]="Gatekeeper";
    s.state["serial"]=1;
    s.pending=true;
    return true;
  }
  if(step==1) {
    hit(std::to_string(s.revision)+" 8 -1 -1 0 1 30");
    Areas::attach(*area(),"Enable spells");
    s.pending=false;
    hit(std::to_string(s.revision)+" 2 -1 1.5 0 1.5 30");
    s.selection="Trigger 2";
    BuilderWorld::toggle_pin(s.state["world"],0);
    s.state["world"]["seed"]=78042;
    s.title="Studio preview "+std::to_string(GetCurrentProcessId());
    s.pending=true;
    return s.save();
  }
  if(step==2) BuilderWorld::reseed(s.state["world"]);
  if(step==3) s.state["world"]["structure"]="floors";
  if(step==4) s.state["world"]["structure"]="infinite";
  if(step==5) s.state["world"]["mode"]="puzzle";
  if(step==6) s.state["world"]["mode"]="levels";
  if(step==7) s.state["world"]["mode"]="open";
  if(step==8) {
    auto key=s.key;
    load(key);
    return !s.external && s.key==key && BuilderWorld::Settings(s.state["world"]).seed==78042 &&
      s.state.at("areas").size()==2 && s.state.at("areas").at("Monster 1").value("name","")=="Gatekeeper" && s.game.at("triggers").back().at("do").back().at("set")=="Monster 1/spells" &&
      s.game["items"].back().value("kind","")=="key" && s.save();
  }
  if(step==9) {
    stop();
    submit_prompt("game",s.title);
    return true;
  }
  s.fit=s.pending=true;
  return true;
}
bool builder_check(std::string& error,const std::string& dir) {
  using namespace Builder;
  try {
    // The automated shell does not tick the interactive mechanic broker.
    MechanicJobs::refresh();
    if(!BuilderMech::check(error) || !BuilderWorld::check(error)) return false;
    if(fs::is_regular_file(res_path(std::string(BuilderDoomer::samplesPath)+"palette.json")) &&
       !check_doomer_projects(error,dir)) return false;
    auto receipt=fs::path(dir)/"queue-test"/"request.json";
    if(!MechanicJobs::enqueue(receipt,"ai-rider-stats") || !MechanicJobs::enqueue(receipt,"ai-rider-stats") ||
       MechanicJobs::enqueue(receipt,"different") || J::parse(read_text(receipt.string())).at("id")!="ai-rider-stats") {
      error="Mechanic queue did not keep a unique request";return false;
    }
    // Exercise live approval on a scratch selection without launching either agent.
    auto pending=initial();
    pending["mechanics"]["enabled"]=J::array({"ai-rider-stats"});
    auto baseDraft=compose(pending);
    MechanicJobs::approved["ai-rider-stats"]={{"binding",{{"studio_fixture",42}}}};
    ++MechanicJobs::revision;
    auto applied=compose(pending);
    pending["mechanics"]["enabled"]=J::array();
    auto removed=compose(pending);
    MechanicJobs::approved.erase("ai-rider-stats");
    ++MechanicJobs::revision;
    if(baseDraft.contains("studio_fixture") || applied.value("studio_fixture",0)!=42 || removed.contains("studio_fixture")) {
      error="Live mechanic approval did not follow the current selection";return false;
    }
    const auto& catalogue=BuilderMech::catalogue();
    auto a=Areas::create(7,{0,0,0});
    Areas::attach(a,"melee-attack");
    if(a.at("Ally")!=false || !Areas::on(a,"Melee") || !Areas::on(a,"Enemy AI")) {error="Actor conflict";return false;}
    Areas::toggle(a,"Ally",true);
    if(Areas::on(a,"Melee") || Areas::on(a,"Enemy AI")) {error="Ally conflict";return false;}
    a["count"]=3;
    auto trigger=Areas::create(8,{0,0,0});
    trigger["target"]="A";Areas::attach(trigger,"Enable roaming");
    J groups={{"A",a},{"B",trigger}},output=J::object(),markers=J::array();
    Areas::apply(groups,output,&markers);
    if(markers.size()!=4 || output["combat"]["place"].size()!=3 || output["triggers"][0]["do"][0]["set"]!="A/roam") {error="Area output";return false;}
    J report=J::object();
    for(const auto& entry:catalogue.entries) {
      const auto chosen=BuilderMech::resolve(catalogue,{entry.id});
      if(entry.research) {
        report[entry.id]={{"code",entry.status},{"status","pending"},{"reason",entry.unavailable}};
        continue;
      }
      J base={{"genre","Walking sim"},{"start",{0,0.12,0}},{"items",J::array()}};
      auto record=base;
      BuilderMech::apply({{"enabled",J::array({entry.id})}},record);
      auto& row=report[entry.id];
      if(chosen.blocked.contains(entry.id)) {
        auto blocker=chosen.blocked.at(entry.id);
        row={{"status","pending"},{"requires",blocker},{"reason",catalogue.find(blocker)->unavailable}};
      } else if(chosen.conflicts.contains(entry.id)) {
        row={{"status","conflict"},{"with",chosen.conflicts.at(entry.id)}};
      } else {
        row={{"status",entry.preset.empty() && BuilderMech::typed_patch(entry.id).empty()?"built in":"configured"},
             {"active",chosen.ordered}};
      }
      if(!record.contains("items") || !record["items"].is_array() || record.at("start")!=base.at("start")) {
        error="Invalid layout after "+entry.id;return false;
      }
    }
    if(!write_atomic(dir+"/mechanics.json",report.dump(2))) {error="Unable to write catalogue results";return false;}
    auto configured=initial();
    configured["mechanics"]["bindings"]["dash-freeze"]={{"platformer",{{"dash_freeze",0.09}}}};
    if(compose(configured).at("platformer").at("dash_freeze")!=0.09) {error="Custom setting not applied";return false;}
    configured["mechanics"]["enabled"]={"jumping"};
    auto disabled=compose(configured);
    if(disabled.contains("platformer") && disabled["platformer"].contains("dash_freeze")) {error="Disabled setting remained";return false;}
    auto state=initial();
    auto base=compose(state);
    auto tile=base.at("items").at(0);
    auto id=tile.at("builder_id").get<std::string>();
    tile["p"]={2,3,4};
    state["edits"][id]=tile;
    state["edits"]["placed/1"]={{"builder_id","placed/1"},{"kind","key"},{"p",{5,6,7}}};
    BuilderWorld::reseed(state["world"]);
    auto next=compose(J::parse(state.dump()));
    if(next["items"][0]!=tile || next["items"].back()["kind"]!="key") {
      error="Regeneration dropped edits"; return false;
    }
    state["edits"][id]=nullptr;
    for(auto& item:compose(state).at("items").get<std::vector<J>>())
      if(item["builder_id"]==id) {error="Erased item restored";return false;}
    return true;
  } catch(const std::exception& e) {error=e.what();return false;}
}
