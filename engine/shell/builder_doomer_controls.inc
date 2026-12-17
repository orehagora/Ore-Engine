// Game Builder's existing preview, tool strip and World inspector host these controls.
static J doomer_palette=J::object();
static std::string doomer_piece;
static void doomer_paint(const std::string& only={});
static void doomer_add_sentry(const glm::vec3* point=nullptr);

static glm::vec3 doomer_rotate(glm::vec3 p,float yaw) {
  const auto angle=glm::radians(yaw);
  const auto sine=sinf(angle),cosine=cosf(angle);
  return {cosine*p.x+sine*p.z,p.y,-sine*p.x+cosine*p.z};
}
static const J& doomer_preview_state() {
  return BuilderDoomer::active(s.doomer_preview)?s.doomer_preview:s.state;
}
static J doomer_stage() {
  return doomer_palette.value(s.state.at("doomer_shooter").value("stage",""),J::object());
}
static bool doomer_vector(const char* label,J& value,int size) {
  float parts[3]={};
  if(BuilderDoomer::numbers(value,size))
    for(int i=0;i<size;i++) parts[i]=value[i].get<float>();
  const auto fieldLabel=std::string(label).substr(0,std::string_view(label).find("##"));
  ImGui::TextUnformatted(fieldLabel.c_str());
  ImGui::SetNextItemWidth(-1);
  const auto field=std::string("##")+label;
  const bool changed=size==3?ImGui::InputFloat3(field.c_str(),parts,"%.6g"):ImGui::InputFloat2(field.c_str(),parts,"%.6g");
  if(changed) {
    value=J::array();
    for(int i=0;i<size;i++) value.push_back(parts[i]);
  }
  return changed;
}

struct DoomerEditorView {
  glm::vec3 forward{-sinf(s.yaw)*cosf(s.pitch),sinf(s.pitch),-cosf(s.yaw)*cosf(s.pitch)};
  glm::vec3 right{cosf(s.yaw),0,-sinf(s.yaw)};
  glm::vec3 up=glm::cross(right,forward),eye=s.center-s.distance*forward;
  ImVec2 origin;
  float width;
  float focal() const {return width*.375f/tanf(glm::radians(30.f));}
  float depth(glm::vec3 p) const {return glm::dot(p-eye,forward);}
  ImVec2 project(glm::vec3 p) const {
    const auto d=p-eye;
    const auto k=focal()/depth(p);
    return {origin.x+width*.5f+k*glm::dot(d,right),origin.y+width*.375f-k*glm::dot(d,up)};
  }
  glm::vec3 ray(ImVec2 p) const {
    return forward+right*((p.x-origin.x-width*.5f)/focal())-up*((p.y-origin.y-width*.375f)/focal());
  }
};

static bool doomer_shown(const J& item) {
  return BuilderDoomer::box(item) &&
    (item.value("visible",true) || s.doomer_masks) &&
    (s.doomer_roof || item.at("id").get<std::string>().find("roof")==std::string::npos);
}

static void doomer_overlay(ImVec2 origin,float width) {
  DoomerEditorView view{.origin=origin,.width=width};
  auto* draw=ImGui::GetWindowDrawList();
  ImVec2 end={origin.x+width,origin.y+width*.75f};
  draw->PushClipRect(origin,end,true);
  draw->AddRectFilled(origin,end,IM_COL32(24,26,32,255));
  auto line=[&](glm::vec3 a,glm::vec3 b,ImU32 color,float thickness=1.f) {
    auto da=view.depth(a),db=view.depth(b);
    if(da<.1f && db<.1f) return;
    if(da<.1f) a=glm::mix(a,b,(.1f-da)/(db-da));
    if(db<.1f) b=glm::mix(b,a,(.1f-db)/(std::max(da,.1f)-db));
    draw->AddLine(view.project(a),view.project(b),color,thickness);
  };
  for(int offset=0;offset<=48;offset+=16) {
    const auto k=static_cast<float>(offset);
    line({k,0,0},{k,0,48},IM_COL32(100,108,128,255));
    line({0,0,k},{48,0,k},IM_COL32(100,108,128,255));
  }
  struct Face {float depth;std::vector<ImVec2> points;ImU32 color;bool selected;};
  std::vector<Face> faces;
  const int quads[6][4]={{0,2,3,1},{4,5,7,6},{0,1,5,4},{2,6,7,3},{0,4,6,2},{1,3,7,5}};
  const auto& draft=doomer_preview_state();
  for(const auto& [key,item]:draft.at("edits").items()) if(doomer_shown(item)) {
    const auto p=v3(item.at("p")),half=v3(item.at("size"))*.5f;
    const auto yaw=item.at("yaw").get<float>();
    glm::vec3 corners[8];
    for(int i=0;i<8;++i) corners[i]=p+doomer_rotate({i&1?half.x:-half.x,i&2?half.y:-half.y,i&4?half.z:-half.z},yaw);
    const auto color=BuilderDoomer::materials.at(item.at("material").get<std::string>());
    for(const auto& quad:quads) {
      const auto a=corners[quad[0]],b=corners[quad[1]],c=corners[quad[2]];
      if(glm::dot(glm::cross(b-a,c-a),view.eye-a)<=0) continue;
      Face face{view.depth((a+c)*.5f),{},color,key==s.selection};
      for(int i=0;i<4;++i) {
        const auto start=corners[quad[i]],end=corners[quad[(i+1)%4]];
        const auto za=view.depth(start),zb=view.depth(end);
        if(za>=.1f) face.points.push_back(view.project(start));
        if((za<.1f)!=(zb<.1f)) face.points.push_back(view.project(glm::mix(start,end,(.1f-za)/(zb-za))));
      }
      if(face.points.size()>=3) faces.push_back(std::move(face));
    }
  }
  std::sort(faces.begin(),faces.end(),[](const Face& a,const Face& b){return a.depth>b.depth;});
  for(const auto& face:faces) {
    const auto outline=face.selected?IM_COL32(255,241,162,255):face.color;
    const auto fill=(outline&~IM_COL32_A_MASK)|IM_COL32(0,0,0,74);
    draw->AddConvexPolyFilled(face.points.data(),static_cast<int>(face.points.size()),fill);
    draw->AddPolyline(face.points.data(),static_cast<int>(face.points.size()),outline,ImDrawFlags_Closed,face.selected?2.f:1.f);
  }
  for(size_t i=0;i<BuilderDoomer::cells.size();++i) {
    const auto label=BuilderDoomer::cells[i];
    const float x=16.f*(i%3),z=16.f*(i/3);
    if(s.doomer_cell==label && s.tool==2) {
      const ImU32 color=IM_COL32(255,241,162,255);
      line({x,0,z},{x+16,0,z},color,2);line({x+16,0,z},{x+16,0,z+16},color,2);
      line({x+16,0,z+16},{x,0,z+16},color,2);line({x,0,z+16},{x,0,z},color,2);
    }
    glm::vec3 p{x+8,0,z+8};
    if(view.depth(p)>.1f) draw->AddText(view.project(p),IM_COL32(255,255,255,255),label);
  }
  auto mark=[&](const J& position,const std::string& label,ImU32 color) {
    if(!BuilderDoomer::numbers(position,3)) return;
    const auto p=v3(position);
    if(view.depth(p)<.1f) return;
    auto pixel=view.project(p);
    draw->AddCircleFilled(pixel,4,color);
    draw->AddText({pixel.x+6,pixel.y-7},color,label.c_str());
  };
  for(auto label:{"start","goal"})
    mark(draft.at("points").value(label,J()),label,IM_COL32(98,223,255,255));
  const auto areas=draft.value("areas",J::object());
  for(const auto& [key,item]:areas.items()) if(BuilderDoomer::actor(item))
    mark(item["p"],item["id"].get<std::string>(),key==s.selection?IM_COL32(255,241,162,255):IM_COL32(255,144,176,255));
  draw->PopClipRect();
}

static void doomer_hit(ImVec2 origin,float width) {
  DoomerEditorView view{.origin=origin,.width=width};
  const auto mouse=ImGui::GetIO().MousePos;
  const auto ray=view.ray(mouse);
  if(s.tool==2 || s.tool==4 || s.tool==5 || s.tool==6) {
    if(ray.y>=-.0001f) return;
    const auto p=view.eye-ray*(view.eye.y/ray.y);
    if(p.x<0 || p.x>=48 || p.z<0 || p.z>=48) return;
    if(s.tool==2) {
      const auto cell=BuilderDoomer::cells[int(p.z/16)*3+int(p.x/16)];
      if(s.doomer_cell!=cell) {s.doomer_cell=cell;doomer_piece.clear();}
      else doomer_paint(doomer_piece);
    } else if(s.tool==6) doomer_add_sentry(&p);
    else s.state["points"][s.tool==4?"start":"goal"]={p.x,0,p.z};
    return;
  }
  s.selection.clear();
  float nearestPixel=81.f;
  const auto& draft=doomer_preview_state();
  const auto areas=draft.value("areas",J::object());
  for(const auto& [key,item]:areas.items()) if(s.state.value("areas",J::object()).contains(key) &&
      BuilderDoomer::actor(item) && view.depth(v3(item["p"]))>.1f) {
    const auto p=view.project(v3(item["p"]));
    const auto distance=(p.x-mouse.x)*(p.x-mouse.x)+(p.y-mouse.y)*(p.y-mouse.y);
    if(distance<nearestPixel) {nearestPixel=distance;s.selection=key;}
  }
  if(s.selection.empty()) {
    float nearest=1e30f;
    for(const auto& [key,item]:draft.at("edits").items()) if(s.state["edits"].contains(key) && doomer_shown(item)) {
      const auto yaw=-item.at("yaw").get<float>();
      const auto localEye=doomer_rotate(view.eye-v3(item["p"]),yaw),localRay=doomer_rotate(ray,yaw),half=v3(item["size"])*.5f;
      float tEnter=.1f,tLeave=nearest;
      for(int axis=0;axis<3;++axis) {
        if(std::abs(localRay[axis])<.00001f) {
          if(std::abs(localEye[axis])>half[axis]) tLeave=-1;
          continue;
        }
        const auto a=(-half[axis]-localEye[axis])/localRay[axis],b=(half[axis]-localEye[axis])/localRay[axis];
        tEnter=std::max(tEnter,std::min(a,b));tLeave=std::min(tLeave,std::max(a,b));
      }
      if(tEnter<=tLeave) {nearest=tEnter;s.selection=key;}
    }
  }
  if(s.tool==3 && !s.selection.empty()) {
    if(area()) s.state["areas"].erase(s.selection);
    else s.state["edits"].erase(s.selection);
    s.selection.clear();
  }
}
static void doomer_open(const char* stage,bool sample) {
  const auto defaults=BuilderDoomer::defaults();
  const auto key=std::string(stage);
  auto input=sample?BuilderDoomer::read(std::string(BuilderDoomer::samplesPath)+key+".builder.json"):J::object();
  if((sample && !input.contains("builder")) || (!sample && !defaults.contains(key))) {
    s.status="The Builder project data could not be read.";
    return;
  }
  if(sample) s.state=std::move(input.at("builder"));
  else {
    const bool live=s.state["world"].value("live",true);
    s.state=initial();
    s.state["world"]={{"mode","levels"},{"manual",true},{"live",live}};
    s.state["template"]="First person";
    s.state["mechanics"]={{"enabled",BuilderDoomer::rows},{"bindings",defaults.at("bindings")}};
    s.state["points"] = defaults.at(key).at("points");
    s.state["areas"]=J::object();
    s.state["doomer_shooter"]=defaults.at(key).at("settings");
  }
  s.title=key=="L1"?BuilderDoomer::title:BuilderDoomer::nextKey;
  s.tool=0;s.selection.clear();s.fit=true;
  s.doomer_cell="A1";s.doomer_sentry.clear();doomer_piece.clear();
  doomer_palette=BuilderDoomer::layout();
}
static void doomer_setup() {
  if(s.state.at("world").value("mode","")!="levels" || !s.state.at("world").value("manual",false)) return;
  // Entering the title profile starts with an empty stage. Keep other authored content intact.
  if(!s.state.at("edits").empty() || !s.state.at("points").empty() ||
     !s.state.value("areas",J::object()).empty() || !s.key.empty()) return;
  if(!ImGui::TreeNode("doomer shooter authoring")) return;
  if(chrome::button("Empty L1")) doomer_open("L1",false);
  ImGui::SameLine();
  if(chrome::button("Empty L2")) doomer_open("L2",false);
  if(chrome::button("Open L1 sample")) doomer_open("L1",true);
  if(chrome::button("Open L2 sample")) doomer_open("L2",true);
  ImGui::TreePop();
}
static void doomer_paint(const std::string& only) {
  auto entries=doomer_stage().value("cells",J::object()).value(s.doomer_cell,J::array());
  auto& edits=s.state["edits"];
  size_t added=0;
  for(auto entry:entries) if(BuilderDoomer::box(entry)) {
    const auto id=entry.at("id").get<std::string>();
    if(!only.empty() && only!=id) continue;
    const auto key="placed/doomer/"+s.state["doomer_shooter"]["stage"].get<std::string>()+"/"+id;
    if(edits.contains(key)) continue;
    entry["cell"]=s.doomer_cell;
    edits[key]=std::move(entry);s.selection=key;++added;
  }
  if(!added) s.status="This selection has no unplaced fitted sections.";
}
static void doomer_add_sentry(const glm::vec3* point) {
  auto entries=doomer_stage().value("sentinels",J::array());
  for(auto sentinel:entries) if(BuilderDoomer::actor(sentinel) && sentinel["id"]==s.doomer_sentry) {
    auto& areas=s.state["areas"];
    for(const auto& item:areas) if(item.value("id","")==s.doomer_sentry) {
      s.status="Select or erase the existing Sentinel before placing this encounter again.";
      return;
    }
    int serial=s.state.value("serial",0)+1;
    s.state["serial"]=serial;
    s.selection="Sentinel "+std::to_string(serial);
    sentinel["type"]="Sentinel";
    if(point) sentinel["p"]={point->x,point->y,point->z};
    areas[s.selection]=std::move(sentinel);
    return;
  }
  s.status="Choose an encounter from the Sentinel palette.";
}
static void doomer_toolbar() {
  if(doomer_palette.empty()) doomer_palette=BuilderDoomer::layout();
  const std::pair<int,const char*> tools[]={{0,"Select"},{2,"Paint"},{3,"Erase"},{4,"Start"},{5,"Goal"},{6,"Sentinel"}};
  for(auto [tool,label]:tools) {
    if(tool && ImGui::GetContentRegionAvail().x>ImGui::CalcTextSize(label).x+24) ImGui::SameLine();
    if(chrome::button(label,{},s.tool==tool)) s.tool=tool;
  }
  if(chrome::button("Fit view")) {s.fit=true;s.frame_all();}
  ImGui::SameLine();
  ImGui::Checkbox("Show roof",&s.doomer_roof);
  if(ImGui::GetContentRegionAvail().x>120) ImGui::SameLine();
  ImGui::Checkbox("Show masks",&s.doomer_masks);
}
static void doomer_mechanic_graph() {
  ImGui::SeparatorText("Game mechanics");
  const auto mechanics=BuilderDoomer::mechanic_settings(s.state);
  const auto& catalogue=BuilderMech::catalogue(mechanics);
  const auto resolved=BuilderMech::resolve(catalogue,BuilderMech::requested(mechanics));
  for(const auto& id:BuilderDoomer::rows) {
    const auto* entry=catalogue.find(id);
    ImGui::BulletText("%s  /  %s",entry?entry->name.c_str():id.c_str(),
      resolved.active.contains(id)?"Active":resolved.blocked.contains(id) || resolved.conflicts.contains(id)?"Pending":"Off");
  }
}
static void doomer_inspector() {
  auto& profile=s.state.at("doomer_shooter");
  auto& points=s.state.at("points");
  auto& edits=s.state.at("edits");
  const auto stage=profile.value("stage","");
  ImGui::SeparatorText(stage=="L1"?"doomer shooter / L1":"doomer shooter / L2");
  ImGui::TextDisabled("%d pieces   /   %d sentries",int(edits.size()),int(s.state.at("areas").size()));
  if(chrome::button("Reload palette")) doomer_palette=BuilderDoomer::layout();
  const auto kit=doomer_stage();
  if(kit.empty()) ImGui::TextWrapped("Stage palette unavailable.");
  if(ImGui::CollapsingHeader("Fitted sections",ImGuiTreeNodeFlags_DefaultOpen)) {
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##DoomerCell",s.doomer_cell.c_str())) {
      for(auto cell:BuilderDoomer::cells) if(ImGui::Selectable(cell,s.doomer_cell==cell)) {
        s.doomer_cell=cell;doomer_piece.clear();s.tool=2;
      }
      ImGui::EndCombo();
    }
    if(chrome::button("Paint cell")) doomer_paint();
    const auto sections=kit.value("cells",J::object()).value(s.doomer_cell,J::array());
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##DoomerSection",doomer_piece.empty()?"Choose fitted section":doomer_piece.c_str())) {
      for(const auto& item:sections) if(BuilderDoomer::box(item)) {
        const auto id=item["id"].get<std::string>();
        const auto size=v3(item["size"]);
        ImGui::PushID(id.c_str());
        if(ImGui::Selectable(id.c_str(),doomer_piece==id)) {doomer_piece=id;s.tool=2;}
        if(ImGui::IsItemHovered()) ImGui::SetTooltip("Centre origin, %.3f × %.3f × %.3f m",size.x,size.y,size.z);
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
    ImGui::BeginDisabled(doomer_piece.empty());
    if(chrome::button("Paint section")) doomer_paint(doomer_piece);
    ImGui::EndDisabled();
  }
  if(ImGui::CollapsingHeader("Sentinels",ImGuiTreeNodeFlags_DefaultOpen)) {
    const auto entries=kit.value("sentinels",J::array());
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##DoomerEncounter",s.doomer_sentry.empty()?"Choose encounter":s.doomer_sentry.c_str())) {
      for(const auto& item:entries) if(BuilderDoomer::actor(item)) {
        const auto id=item["id"].get<std::string>();
        if(ImGui::Selectable(id.c_str(),id==s.doomer_sentry)) {s.doomer_sentry=id;s.tool=6;}
      }
      ImGui::EndCombo();
    }
    if(chrome::button("Place at survey")) doomer_add_sentry();
    auto model=profile.value("sentinel_glb","");
    ImGui::SetNextItemWidth(-1);
    if(ImGui::InputTextWithHint("##SentinelModel","Stage Sentinel GLB path",&model)) {
      if(model.empty()) profile.erase("sentinel_glb"); else profile["sentinel_glb"]=model;
    }
  }
  if(ImGui::CollapsingHeader("Start and goal",ImGuiTreeNodeFlags_DefaultOpen)) {
    doomer_vector("Start XYZ##ds",points["start"],3);
    auto yaw=profile.value("start_yaw_deg",0.f);
    ImGui::SetNextItemWidth(-1);
    if(ImGui::InputFloat("Start yaw",&yaw,0,0,"%.6g")) profile["start_yaw_deg"]=yaw;
    doomer_vector("Goal XYZ##ds",points["goal"],3);
    doomer_vector("Goal normal XYZ##ds",profile["goal_normal"],3);
    ImGui::TextUnformatted("Aperture 3.40 × 2.90 m");
  }
  ImGui::SeparatorText("Selection");
  ImGui::SetNextItemWidth(-1);
  const auto selected=area()?area()->value("id","Sentinel"):
    edits.contains(s.selection)?edits.at(s.selection).value("id",s.selection):std::string("Select placed item");
  if(chrome::combo("##DoomerSelection",selected.c_str())) {
    const auto areas=s.state.value("areas",J::object());
    for(const auto& [key,item]:areas.items()) if(item.value("type","")=="Sentinel") {
      ImGui::PushID(key.c_str());
      if(ImGui::Selectable(item.value("id",key).c_str(),key==s.selection)) {s.selection=key;s.tool=0;}
      ImGui::PopID();
    }
    for(const auto& [key,item]:edits.items()) if(key.starts_with("placed/doomer/") && item.is_object()) {
      ImGui::PushID(key.c_str());
      if(ImGui::Selectable(item.value("id",key).c_str(),key==s.selection)) {s.selection=key;s.tool=0;}
      ImGui::PopID();
    }
    ImGui::EndCombo();
  }
  if(auto sentinel=area()) {
    auto id=sentinel->value("id","");
    ImGui::SetNextItemWidth(-1);
    if(ImGui::InputText("Encounter ID",&id)) (*sentinel)["id"]=id;
    doomer_vector("Feet XYZ##ds",(*sentinel)["p"],3);
    doomer_vector("Blind normal XZ##ds",(*sentinel)["normal"],2);
    doomer_vector("Facing XZ##ds",(*sentinel)["facing"],2);
    if(chrome::button("Remove Sentinel")) {s.state["areas"].erase(s.selection);s.selection.clear();}
  } else if(edits.contains(s.selection)) {
    auto& piece=edits.at(s.selection);
    const auto previous=piece;
    auto id=piece.value("id","");
    ImGui::SetNextItemWidth(-1);
    if(ImGui::InputText("Survey ID",&id)) piece["id"]=id;
    doomer_vector("Centre XYZ##ds",piece["p"],3);
    doomer_vector("Size XYZ##ds",piece["size"],3);
    auto yaw=piece.value("yaw",0.f);
    ImGui::SetNextItemWidth(-1);
    if(ImGui::InputFloat("Yaw",&yaw,0,0,"%.6g")) piece["yaw"]=yaw;
    bool solid=piece.value("solid",true);
    if(ImGui::Checkbox("Solid",&solid)) piece["solid"]=solid;
    for(const auto& [key,label]:std::array<std::pair<const char*,const char*>,3>{{
        {"movement","Blocks movement"},{"shots","Blocks shots"},{"visible","Visible in game"}}}) {
      bool enabled=piece.value(key,key==std::string_view("visible")?true:solid);
      if(ImGui::Checkbox(label,&enabled)) piece[key]=enabled;
    }
    auto material=piece.value("material","wall");
    ImGui::SetNextItemWidth(-1);
    if(chrome::combo("##DoomerMaterial",material.c_str())) {
      for(const auto& [name,color]:BuilderDoomer::materials)
        if(ImGui::Selectable(name.c_str(),name==material)) piece["material"]=name;
      ImGui::EndCombo();
    }
    if(ImGui::TreeNode("Section model binding")) {
      auto model=piece.value("glb","");
      ImGui::SetNextItemWidth(-1);
      if(ImGui::InputTextWithHint("##SectionModel","Registered GLB path",&model)) {
        if(model.empty()) piece.erase("glb"); else piece["glb"]=model;
      }
      auto offset=piece.value("model_offset",J::array({0,0,0}));
      auto scale=piece.value("model_scale",J::array({1,1,1}));
      if(doomer_vector("Model offset XYZ",offset,3)) piece["model_offset"]=offset;
      if(doomer_vector("Model scale XYZ",scale,3)) piece["model_scale"]=scale;
      ImGui::TreePop();
    }
    if(previous!=piece && BuilderDoomer::box(previous) && BuilderDoomer::box(piece)) {
      for(auto& [key,child]:edits.items()) {
        if(key==s.selection || !BuilderDoomer::box(child) || child.value("parent","")!=previous.at("id").get<std::string>()) continue;
        const auto priorYaw=previous.at("yaw").get<float>();
        const auto ratio=v3(piece["size"])/v3(previous["size"]);
        const auto offset=doomer_rotate(v3(child["p"])-v3(previous["p"]),-priorYaw)*ratio;
        const auto p=v3(piece["p"])+doomer_rotate(offset,yaw);
        const auto dimensions=v3(child["size"])*ratio;
        child["p"]={p.x,p.y,p.z};
        child["size"]={dimensions.x,dimensions.y,dimensions.z};
        child["yaw"]=child.at("yaw").get<float>()+yaw-priorYaw;
        child["parent"]=piece["id"];
      }
    }
    if(chrome::button("Remove section")) {edits.erase(s.selection);s.selection.clear();}
  }
}

static bool check_doomer_projects(std::string& error,const std::string& dir) {
  const auto layout=BuilderDoomer::layout();
  for(auto stage:{"L1","L2"}) {
    const auto draft=BuilderDoomer::read(std::string(BuilderDoomer::samplesPath)+stage+".builder.json");
    auto state=draft.at("builder");
    auto record=compose(state);
    error=BuilderDoomer::validate(state,record);
    if(!error.empty()) return false;
    const auto& data=record.at("doomer_shooter");
    const auto& survey=layout.at(stage);
    const auto& boxes=data.at("boxes");
    size_t count=0;
    for(const auto& [cell,pieces]:survey.at("cells").items()) for(auto piece:pieces) {
      const auto key=std::string("placed/doomer/")+stage+"/"+piece.at("id").get<std::string>();
      piece["builder_id"]=key;
      if(std::find(boxes.begin(),boxes.end(),piece)==boxes.end() || state.at("edits").at(key).at("cell")!=cell) {
        error="Survey piece did not round-trip: "+key;return false;
      }
      ++count;
    }
    if(boxes.size()!=count || data.at("sentinels").size()!=3 || record.value("speedrun_timer",J())!=true ||
       !record.at("items").empty() || record.contains("triggers") ||
       (record.contains("combat") && record.at("combat").contains("place"))) {
      error="Unexpected Studio stage content";return false;
    }
    for(auto actor:survey.at("sentinels")) {
      const auto& sentinels=data.at("sentinels");
      const auto found=std::find_if(sentinels.begin(),sentinels.end(),[&](const J& saved){return saved.at("id")==actor.at("id");});
      if(found==sentinels.end()) {error="Missing survey Sentinel";return false;}
      actor["builder_id"]=found->at("builder_id");
      if(actor!=*found) {error="Survey Sentinel did not round-trip";return false;}
    }
    const auto saved=save_projection(record,state,draft.at("prompt").get<std::string>());
    const auto reopened=J::parse(saved.dump());
    if(compose(reopened.at("builder"))!=record || reopened.at("title")!=BuilderDoomer::title) {
      error="Stage save did not recompose";return false;
    }
    auto edited=reopened.at("builder");
    const auto boxKey=boxes.front().at("builder_id").get<std::string>();
    const auto actorKey=data.at("sentinels").front().at("builder_id").get<std::string>();
    edited["edits"][boxKey]["p"]={11,2,13};
    edited["areas"][actorKey]["p"]={9,0,15};
    edited["points"]["goal"]={4,0,9};
    auto enabled=BuilderMech::requested(edited["mechanics"]);
    std::erase(enabled,"speedrun-timer");
    edited["mechanics"]["enabled"]=enabled;
    const auto changed=compose(edited);
    const auto& projected=changed.at("doomer_shooter");
    if(projected.at("boxes").front().at("p")!=J::array({11,2,13}) ||
       projected.at("sentinels").front().at("p")!=J::array({9,0,15}) ||
       changed.at("goal")!=J::array({4,0,9}) || changed.contains("speedrun_timer")) {
      error="Stage edits did not reach the play record";return false;
    }
    if(!write_atomic(dir+"/doomer-"+stage+".json",saved.dump(2))) {
      error="Could not export checked Builder record";return false;
    }
  }
  return true;
}
