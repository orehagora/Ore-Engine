// Shared authored rules for preview, play and the inspector.
namespace Areas {
using J=nlohmann::json;
using Names=std::vector<std::string>;
static const std::map<std::string,Names> genres={
  {"ARPG",{"third-person","jumping","dash","hit-points","melee-attack","inventory","xp-levels","loot-drops"}},
  {"Adventure",{"third-person","jumping","interact-use","inventory","checkpoints"}},
  {"Platformer",{"jumping","double-jump","dash","dash-freeze","fall-respawn","checkpoints"}},
  {"First person",{"first-person","jumping","hit-points","interact-use"}},
  {"Puzzle",{"third-person","interact-use","checkpoints"}},
  {"Survival",{"jumping","inventory","hit-points","melee-attack","loot-drops"}},
  {"Custom",{}}
};
static const Names actors={"skeleton_warrior","zombie","slime","wolf","goat","boar","h_farmer","h_healer","h_builder"};
static std::string model(const std::string& kind) {
  return "res://assets/"+std::string(kind.starts_with("h_")?"actors/":"enemies/")+kind+"/"+kind+".glb";
}
static std::string title(const J& a,const std::string& id) {
  auto name=a.value("name","");
  if(name.empty() && a.at("type")!="Trigger") {
    static const auto creatures=Lib::read("res://game/sandbox/creatures.json",Json::object()).value("creatures",Json::object());
    auto kind=a.value("kind","");
    name=creatures.contains(kind)?creatures.at(kind).value("called",kind):kind;
    if(!name.empty()) name[0]=static_cast<char>(std::toupper(static_cast<unsigned char>(name[0])));
  }
  return name.empty()?id:name+"  /  "+id;
}
static const Names branches={"Enemy AI","Roaming","Chase","Attacking","Melee","Spells","Ally","Follow"};
static const Names actions={"Enable chase","Enable melee","Enable spells","Enable roaming","Open door","Set flag","Spawn monster","Rain","Next level","Win"};
static bool on(const J& a,const std::string& k){return a.value(k,false);}
static void toggle(J& a,const std::string& k,bool value) {
  a[k]=value;
  if(value && (k=="Ally" || k=="Follow")) {
    a["Ally"]=true;
    for(auto field:{"Enemy AI","Chase","Attacking","Melee","Spells"}) a[field]=false;
  }
  if(value && (k=="Enemy AI" || k=="Chase" || k=="Attacking" || k=="Melee" || k=="Spells")) {
    a["Enemy AI"]=true;a["Ally"]=false;a["Follow"]=false;
    if(k=="Melee" || k=="Spells") a["Attacking"]=true;
    if(k=="Attacking" && !on(a,"Spells")) a["Melee"]=true;
  }
  if(!value && k=="Enemy AI") for(auto field:{"Chase","Attacking","Melee","Spells"}) a[field]=false;
  if(!value && k=="Attacking") a["Melee"]=a["Spells"]=false;
  if(!value && k=="Ally") a["Follow"]=false;
  if(!on(a,"Melee") && !on(a,"Spells")) a["Attacking"]=false;
}
static J create(int tool,glm::vec3 p) {
  J a={{"type",tool==8?"Trigger":tool==7?"NPC":"Monster"},{"p",{p.x,p.y,p.z}},
       {"radius",tool==8?2.f:4.f},{"count",1},{"kind",tool==7?"h_farmer":"skeleton_warrior"},
       {"actions",J::array()},{"pending",J::array()}};
  if(tool!=8) {
    toggle(a,"Roaming",true);
    if(tool==6) {toggle(a,"Chase",true);toggle(a,"Melee",true);}
    else toggle(a,"Ally",true);
  }
  return a;
}
static std::string branch(const std::string& id) {
  static const std::map<std::string,std::string> map={{"enemy-ai","Enemy AI"},{"melee-attack","Melee"},
    {"magic-spells","Spells"},{"patrol-ai","Roaming"},{"enemy-walker-patrol","Roaming"}};
  return map.contains(id)?map.at(id):id;
}
static void attach(J& a,std::string id) {
  auto name=branch(id);
  if(a.at("type")=="Trigger") {
    if(name=="Melee" || name=="Attacking") name="Enable melee";
    if(name=="Spells") name="Enable spells";
    if(name=="Chase" || name=="Enemy AI") name="Enable chase";
    if(name=="Roaming") name="Enable roaming";
    if(BuilderMech::contains(actions,name)) {
      if(std::find(a["actions"].begin(),a["actions"].end(),name)==a["actions"].end()) a["actions"].push_back(name);
      return;
    }
  } else if(BuilderMech::contains(branches,name)) {
    if(name=="Enemy AI") {
      toggle(a,"Roaming",true);toggle(a,"Chase",true);toggle(a,"Melee",true);
    } else toggle(a,name,true);
    return;
  }
  auto& pending=a["pending"];
  if(std::find(pending.begin(),pending.end(),id)==pending.end()) pending.push_back(id);
}
static bool valid(const J& areas,const J& a,const std::string& action) {
  if(action.starts_with("Enable ")) {
    auto id=a.value("target","");
    return areas.contains(id) && areas.at(id).at("type")!="Trigger" &&
      (action=="Enable roaming" || on(areas.at(id),"Enemy AI"));
  }
  return (action!="Set flag" && action!="Open door" && action!="Next level") || !a.value("value","").empty();
}
static void apply(const J& areas,J& record,J* markers=nullptr) {
  for(auto& [id,a]:areas.items()) {
    bool trigger=a.at("type")=="Trigger";
    auto kind=a.value("kind","zombie");
    auto p=v3(a.at("p"));
    float r=a.value("radius",3.f);
    if(trigger) {
      J list=J::array();
      for(auto& row:a.at("actions")) {
        auto action=row.get<std::string>();
        if(!valid(areas,a,action)) continue;
        if(action.starts_with("Enable ")) list.push_back({{"set",a.at("target").get<std::string>()+"/"+(action=="Enable roaming"?"roam":action.substr(7))}});
        if(action=="Set flag" || action=="Open door") list.push_back({{"set",a.at("value")}});
        if(action=="Next level") list.push_back({{"level",a.at("value")}});
        if(action=="Win") list.push_back({{"win",true}});
        if(action=="Rain") list.push_back({{"weather","rain"},{"hours",6}});
        if(action=="Spawn monster") {
          if(!record.contains("combat")) record["combat"]=J::object();
          list.push_back({{"spawn",kind},{"at",a.at("p")}});
        }
      }
      J when={{"enter",a.at("p")},{"r",r}};
      if(a.value("look",false)) when={{"look",a.at("p")},{"range",r},{"within",15}};
      if(!list.empty()) record["triggers"].push_back({{"id",id},{"when",when},{"once",a.value("once",true)},{"do",list}});
    }
    int count=trigger?1:a.value("count",1);
    for(int i=0;i<count;++i) {
      auto at=p;
      if(i) {
        float d=r*sqrtf(float(i)/count);
        at.x+=d*cosf(i*2.4f);at.z+=d*sinf(i*2.4f);
      }
      J point={at.x,at.y+.05f,at.z};
      if(markers) {
        std::string path=trigger?BuilderWorld::model_path("checkpoint_flag"):model(kind);
        markers->push_back({{"glb",path},{"p",point},{"builder_id",id}});
      }
      if(trigger) continue;
      J ai={{"id",id},{"home",a.at("p")},{"radius",r},{"enemy",on(a,"Enemy AI")},{"roam",on(a,"Roaming")},
            {"chase",on(a,"Chase")},{"follow",on(a,"Follow")},{"melee",on(a,"Melee")},{"spells",on(a,"Spells")}};
      record["combat"]["place"].push_back({{"kind",kind.starts_with("h_")?"goat":kind},{"at",point},{"studio_ai",ai}});
      if(kind.starts_with("h_")) record["combat"]["place"].back()["model"]="res://assets/actors/"+kind+"/"+kind+".glb";
    }
  }
}
} // Areas
