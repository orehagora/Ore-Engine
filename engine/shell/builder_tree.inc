// Included inside Builder. All persistent edits live in Session::state for undo and save.
static J* area() {
  if(!s.state.contains("areas")) return nullptr;
  auto& all=s.state.at("areas");
  return all.contains(s.selection)?&all.at(s.selection):nullptr;
}
static bool model_image(const std::string& path,float size) {
  if(path.empty()) return false;
  auto texture=streamer_thumbnail(Json{{"actor",path}},nullptr);
  if(!texture) return false;
  ImGui::Image((ImTextureID)(intptr_t)texture,{size,size},{0,1},{1,0});
  if(ImGui::IsItemHovered()) ImGui::SetTooltip("%s",path.c_str());
  return true;
}
static std::string group_title(const std::string& id) {
  if(!s.state.contains("areas") || !s.state.at("areas").contains(id)) return id;
  return Areas::title(s.state.at("areas").at(id),id);
}
static std::string dropped(const char* type="ORE_MECHANIC") {
  if(!ImGui::BeginDragDropTarget()) return {};
  std::string id;
  if(auto payload=ImGui::AcceptDragDropPayload(type)) id=(const char*)payload->Data;
  ImGui::EndDragDropTarget();
  return id;
}
static void assign(const std::string& id) {
  if(id.empty()) return;
  if(auto a=area()) Areas::attach(*a,id);
  else if(BuilderMech::contains(Areas::branches,id)) s.status="Select a monster, NPC or trigger first.";
  else {
    auto& m=s.state["mechanics"];
    auto ids=BuilderMech::requested(m);
    std::erase(ids,id);
    ids.push_back(id);
    m["enabled"]=ids;
  }
}
// Project editor annotations through the preview camera. These never enter game items.
static void area_overlay(ImVec2 origin,float width) {
  if(!s.state.contains("areas")) return;
  auto draw=ImGui::GetWindowDrawList();
  draw->PushClipRect(origin,{origin.x+width,origin.y+width*.75f},true);
  auto forward=glm::vec3(-sinf(s.yaw)*cosf(s.pitch),sinf(s.pitch),-cosf(s.yaw)*cosf(s.pitch));
  auto right=glm::vec3(cosf(s.yaw),0,-sinf(s.yaw));
  auto up=glm::cross(right,forward);
  auto project=[&](glm::vec3 p,ImVec2& out) {
    auto v=p-s.center;
    float depth=s.distance+glm::dot(v,forward);
    if(depth<=.1f) return false;
    float pixels=.375f*width/(tanf(glm::radians(30.f))*depth);
    out={origin.x+width*.5f+pixels*glm::dot(v,right),origin.y+width*.375f-pixels*glm::dot(v,up)};
    return true;
  };
  std::vector<ImVec4> labels;
  for(auto& [id,a]:s.state.at("areas").items()) {
    auto p=v3(a.at("p"));
    ImVec2 anchor;
    if(!project(p,anchor)) continue;
    auto color=a.at("type")=="Trigger"?IM_COL32(75,229,249,255):IM_COL32(255,90,169,255);
    if(id==s.selection) {
      float radius=a.value("radius",2.f);
      ImVec2 last;
      bool visible=false;
      for(int k=0;k<=64;k++) {
        ImVec2 point;
        float angle=k*6.2831853f/64;
        bool show=project(p+glm::vec3(cosf(angle)*radius,0,sinf(angle)*radius),point);
        if(show && visible) draw->AddLine(last,point,color,1.6f);
        if(show) last=point;
        visible=show;
      }
    }
    auto label=Areas::title(a,id);
    auto size=ImGui::CalcTextSize(label.c_str());
    if(anchor.x<origin.x || anchor.x>origin.x+width || anchor.y<origin.y || anchor.y>origin.y+width*.75f) continue;
    ImVec2 tag{anchor.x+14,anchor.y-29};
    if(a.at("type")=="Trigger" || tag.x+size.x+6>origin.x+width) tag.x=anchor.x-size.x-14;
    tag.x=std::max(origin.x+3,tag.x);
    tag.y=std::max(origin.y+4,tag.y);
    for(size_t tries=0;tries<labels.size();++tries) {
      bool overlap=false;
      for(auto b:labels) if(tag.x<b.z && tag.x+size.x+8>b.x && tag.y<b.w && tag.y+size.y+6>b.y) {overlap=true;break;}
      if(!overlap) break;
      tag.y+=size.y+7;
    }
    if(tag.y+size.y+4>origin.y+width*.75f) continue;
    labels.push_back({tag.x,tag.y,tag.x+size.x+8,tag.y+size.y+6});
    draw->AddLine(anchor,{tag.x<anchor.x?tag.x+size.x:tag.x,tag.y+size.y*.5f},color,1.5f);
    draw->AddRectFilled({tag.x-2,tag.y-2},{tag.x+size.x+4,tag.y+size.y+2},IM_COL32(18,8,21,225),3);
    draw->AddText(tag,color,label.c_str());
  }
  draw->PopClipRect();
}
static void setup_bar() {
  auto& world=s.state["world"];
  auto genre=s.state.value("template","Choose genre");
  ImGui::TextUnformatted("1 Genre");ImGui::SameLine();
  ImGui::SetNextItemWidth(145);
  if(chrome::combo("##genre",genre.c_str())) {
    for(auto& [name,list]:Areas::genres) if(ImGui::Selectable(name.c_str(),genre==name)) {
      auto ids=BuilderMech::requested(s.state["mechanics"]);
      if(Areas::genres.contains(genre)) {for(auto& prior:Areas::genres.at(genre)) std::erase(ids,prior);}
      else if(ids==BuilderMech::requested(initial()["mechanics"])) ids.clear();
      for(auto& id:list) if(!BuilderMech::contains(ids,id)) ids.push_back(id);
      s.state["mechanics"]["enabled"]=ids;s.state["template"]=name;
    }
    ImGui::EndCombo();
  }
  ImGui::SameLine();
  if(chrome::button("+ Custom")) {
    s.state["template"]="Custom";
    s.state["mechanics"]["enabled"]=J::array();
  }
  if(genre=="Custom") {
    ImGui::SameLine();ImGui::SetNextItemWidth(120);
    auto name=s.state.value("genre_name","");
    if(ImGui::InputTextWithHint("##custom","Genre name",&name)) s.state["genre_name"]=name;
  }
  ImGui::SameLine();ImGui::TextUnformatted("2 World");ImGui::SameLine();
  BuilderWorld::Settings config(world);
  const char* labels[]={"Puzzle grid","Open world","Levels","Procedural"};
  ImGui::SetNextItemWidth(140);
  if(chrome::combo("##mode",labels[config.mode])) {
    for(int i=0;i<4;i++) if(ImGui::Selectable(labels[i],i==config.mode)) world["mode"]=BuilderWorld::modes[i],s.fit=true;
    ImGui::EndCombo();
  }
  if(config.mode==3) {
    ImGui::SameLine();ImGui::SetNextItemWidth(110);
    const char* kinds[]={"Infinite","Rooms","Floors"};
    if(chrome::combo("##shape",kinds[config.structure])) {
      for(int i=0;i<3;i++) if(ImGui::Selectable(kinds[i],i==config.structure)) world["structure"]=BuilderWorld::structures[i],s.fit=true;
      ImGui::EndCombo();
    }
  }
  if(ImGui::GetContentRegionAvail().x>350) ImGui::SameLine();
  ImGui::TextUnformatted("Seed");ImGui::SameLine();ImGui::SetNextItemWidth(100);
  if(ImGui::InputInt("##Seed",&config.seed,0)) world["seed"]=std::clamp(config.seed,0,999999999);
  ImGui::SameLine();if(chrome::button("Roll")) BuilderWorld::reseed(world);
  ImGui::SameLine();if(ImGui::Checkbox("Live update",&config.live)) world["live"]=config.live;
}
static void tree_node(J& a,const std::string& key) {
  bool checked=Areas::on(a,key);
  if(ImGui::Checkbox(key.c_str(),&checked)) Areas::toggle(a,key,checked);
  BuilderMech::drag(key);
  assign(dropped());
}
static void graph() {
  auto a=area();
  ImGui::SeparatorText(a?group_title(s.selection).c_str():"Game mechanics");
  if(a && a->at("type")!="Trigger") {
    float w=ImGui::GetContentRegionAvail().x/3;
    auto start=ImGui::GetCursorScreenPos();
    float step=ImGui::GetFrameHeight()+3;
    auto at=[&](int col,int row){return ImVec2(start.x+col*w,start.y+row*step+ImGui::GetFrameHeight()/2);};
    auto link=[&](int col,int row,int dest,float offset) {
      auto from=at(col,row),to=at(col+1,dest);
      from.x+=offset;
      float mid=to.x-12;
      ImVec2 points[]={from,{mid,from.y},{mid,to.y},to};
      ImGui::GetWindowDrawList()->AddPolyline(points,4,IM_COL32(219,63,137,210),0,1.5f);
    };
    if(w>117) {
      link(0,1,0,92);link(0,1,1,92);link(0,1,2,92);link(1,2,1,93);link(1,2,2,93);link(0,3,3,65);
    }
    auto node=[&](int col,int row,const char* label) {
      ImGui::SetCursorScreenPos({start.x+col*w,start.y+row*step});tree_node(*a,label);
    };
    node(0,1,"Enemy AI");node(1,0,"Roaming");node(1,1,"Chase");node(1,2,"Attacking");
    node(2,1,"Melee");node(2,2,"Spells");node(0,3,"Ally");node(1,3,"Follow");
    return;
  }
  if(a) {ImGui::TextWrapped("Trigger > %s",a->value("look",false)?"On look":"On enter");
    for(auto& action:a->at("actions")) ImGui::BulletText("%s",action.get<std::string>().c_str());
    return;
  }
  auto& m=s.state["mechanics"];
  auto& cat=BuilderMech::catalogue(m);
  auto ids=BuilderMech::requested(m);
  auto active=BuilderMech::resolve(cat,ids);
  ImGui::Button("Drop a mechanic with its requirements",{-1,0});assign(dropped());
  std::string remove;
  for(auto& id:ids) if(auto e=cat.find(id)) {
    ImGui::PushID(id.c_str());
    if(ImGui::SmallButton("x")) remove=id;
    ImGui::SameLine();
    ImGui::TextWrapped("%s%s",e->name.c_str(),active.active.contains(id)?"":" [pending or conflict]");
    if(!e->needs.empty()) ImGui::TextDisabled("  + %s",BuilderMech::dependency_names(cat,*e).c_str());
    ImGui::PopID();
  }
  if(!remove.empty()) {std::erase(ids,remove);m["enabled"]=ids;}
}
static void area_panel(J& a) {
  bool trigger=a.at("type")=="Trigger";
  auto& all=s.state["areas"];
  auto target=a.value("target","");
  if(!trigger || all.contains(target)) {
    auto& subject=trigger?all.at(target):a;
    if(model_image(Areas::model(subject.value("kind","")),64)) ImGui::SameLine();
    ImGui::BeginGroup();
    ImGui::TextWrapped("%s",group_title(trigger?target:s.selection).c_str());
    if(!trigger) {
      auto name=a.value("name","");
      ImGui::SetNextItemWidth(-1);
      if(ImGui::InputTextWithHint("##name","Character name",&name)) {
        if(name.empty()) a.erase("name"); else a["name"]=name;
      }
    } else ImGui::TextDisabled("Trigger target");
    ImGui::EndGroup();
  }
  auto p=v3(a.at("p"));
  ImGui::SetNextItemWidth(-1);
  if(ImGui::DragFloat3("##position",&p.x,.05f)) a["p"]={p.x,p.y,p.z};
  if(!trigger || std::find(a["actions"].begin(),a["actions"].end(),"Spawn monster")!=a["actions"].end()) {
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##kind",a.value("kind","").c_str())) {
      for(auto& kind:Areas::actors) if(!trigger || !kind.starts_with("h_"))
        if(streamer_selector_row(kind,kind==a.value("kind",""),Json{{"actor",Areas::model(kind)}})) a["kind"]=kind;
      ImGui::EndCombo();
    }
  }
  int count=a.value("count",1);
  if(!trigger && ImGui::SliderInt("Count",&count,1,12,"%d",ImGuiSliderFlags_AlwaysClamp)) a["count"]=count;
  float r=a.value("radius",4.f);
  if(ImGui::SliderFloat("Radius",&r,.5f,30.f,"%.1f m",ImGuiSliderFlags_AlwaysClamp)) a["radius"]=r;
  ImGui::Button("Drop mechanics here",{-1,38});assign(dropped());
  if(trigger) {
    bool look=a.value("look",false),once=a.value("once",true);
    if(ImGui::RadioButton("On enter",!look)) a["look"]=false;
    ImGui::SameLine();if(ImGui::RadioButton("On look",look)) a["look"]=true;
    if(ImGui::Checkbox("Once",&once)) a["once"]=once;
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##target",group_title(a.value("target","Choose actor group")).c_str())) {
      for(auto& [id,other]:all.items()) if(other.at("type")!="Trigger" && ImGui::Selectable(group_title(id).c_str())) a["target"]=id;
      ImGui::EndCombo();
    }
    std::string value=a.value("value","");
    ImGui::SetNextItemWidth(-1);
    if(ImGui::InputTextWithHint("##value","Door flag or level key",&value)) a["value"]=value;
    auto& actions=a["actions"];
    int remove=-1;
    for(int i=0;i<(int)actions.size();++i) {
      auto key=actions[i].get<std::string>();
      ImGui::PushID(i);
      if(ImGui::SmallButton("x")) remove=i;
      ImGui::SameLine(); ImGui::TextWrapped("%s%s",key.c_str(),Areas::valid(all,a,key)?"":" [needs target]");
      ImGui::PopID();
    }
    if(remove>=0) actions.erase(actions.begin()+remove);
    static std::string query;
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##action","Find an action",&query);
    for(auto& action:Areas::actions) if(lower(action).find(lower(query))!=std::string::npos &&
       std::find(actions.begin(),actions.end(),action)==actions.end()) {
      if(ImGui::Selectable(("+ "+action).c_str())) Areas::attach(a,action);
    }
  } else ImGui::TextWrapped("Edit this group's behaviour in the graph below the map.");
  auto& pending=a["pending"];
  for(int i=0;i<(int)pending.size();++i) {
    ImGui::PushID(100+i);
    if(ImGui::SmallButton("x")) {pending.erase(pending.begin()+i);ImGui::PopID();break;}
    ImGui::SameLine();ImGui::TextWrapped("Pending here: %s",pending[i].get<std::string>().c_str());
    ImGui::PopID();
  }
  if(chrome::button("Remove group")) {all.erase(s.selection);s.selection.clear();}
}
