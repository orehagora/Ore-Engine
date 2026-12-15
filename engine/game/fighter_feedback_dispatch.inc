if (mode=="fighter_feedback" && (argc==4 || (argc==5 && std::string(argv[4])=="movesheets"))) {
  const std::string out=std::filesystem::absolute(argv[3]).generic_string();
  const auto runtime=read_json(res_path("res://assets/games/smash_bros_ultimate/runtime.json"));
  const auto roster=read_json(res_path("res://assets/games/smash_bros_ultimate/roster.json"));
  const auto ore=read_json(res_path("res://work/custom-fighters/orehagora/staged/profile.json"));
  const auto card=read_json(res_path("res://work/custom-fighters/orehagora/staged/roster_entry.json"));
  if (!runtime.is_object() || !runtime.contains("fighters") || !runtime["fighters"].is_array() || !roster.is_object() || !roster.contains("fighters") ||
      !ore.is_object() || ore.value("id",std::string())!="c_orehagora")
    return std::puts("FAIL fighter_feedback: installed runtime, roster or staged Orehagora profile missing"),2;
  json base;
  for (const auto& f:runtime["fighters"]) if (f.is_object() && f.value("id",std::string())=="f01") base=f;
  if (base.is_null()) return std::puts("FAIL fighter_feedback: base fighter f01 missing"),2;
  auto use=[&](const json& data,const json& list,const std::string& at){
    std::filesystem::create_directories(at);
    std::ofstream(at+"/runtime.json")<<data.dump(1);
    std::ofstream(at+"/roster.json")<<list.dump(1);
    auto gallery=record("smash bros ultimate");
    auto& branch=gallery["versus"]["platform"];
    branch["data"]=at+"/runtime.json";
    branch["roster"]=at+"/roster.json";
    return gallery;
  };
  if (argc==4) {
    auto all=runtime;
    all["fighters"].push_back(ore);
    auto list=roster;
    list["fighters"].push_back({{"id",card.is_object()?card.value("id",std::string("orehagora")):std::string("orehagora")},{"name","Orehagora"},{"profile","c_orehagora"}});
    return stock_fight_capture(use(all,list,out+"/fixture"),out,false,"fighter_feedback");
  }
  const std::vector<std::vector<std::string>> clips={{"idle"},{"jab_1","jab_2","jab_3"},{"tilt_forward","tilt_up","tilt_down"},{"dash_attack"},
    {"heavy_forward","heavy_up","heavy_down"},{"aerial_neutral","aerial_forward","aerial_back","aerial_up","aerial_down"},{"grab"},
    {"throw_forward","throw_back","throw_up","throw_down"},{"special_neutral","special_side","special_up","special_down"},{"signature"},
    {"spot","roll","roll","dodge"},{"ledge_climb","ledge_roll"},{"ledge_attack"},{"ledge_jump"},{"taunt_side","taunt_up","taunt_down"}};
  const json one_card={{"fighters",json::array({json{{"id","f01"},{"name",base.value("name",std::string("Mario"))},{"profile","f01"}}})}};
  json rows=json::array();
  int failed=0;
  const int installed=int(runtime["fighters"].size());
  for (const auto& fighter:runtime["fighters"]) {
    const std::string id=fighter.value("id",std::string());
    json row={{"id",id}};
    const std::filesystem::path moves=res_path("res://work/fighter-sheets/local-modeller-89/"+id+"/moves");
    if (id.empty() || !std::filesystem::is_directory(moves)) {
      row["status"]="fail"; row["reason"]="no existing moves folder";
      rows.push_back(row); ++failed; continue;
    }
    json requests=read_json((moves/"poses.json").generic_string());
    std::string source="poses.json";
    if (!requests.is_array() || requests.empty()) {
      source="frames.tsv";
      requests=json::array();
      const auto actions=read_json(res_path("res://assets/games/smash_bros_ultimate/fighters/"+id+"_actions.json"));
      const json own=actions.is_object() && actions.contains("clips") && actions["clips"].is_object()?actions["clips"]:json::object();
      std::ifstream tsv(moves/"frames.tsv");
      std::string label;
      int sample=0,action=0,variant=0,move=0,extra=0;
      while (tsv>>label>>sample>>action>>variant>>move>>extra) {
        std::string file=label;
        for (auto& ch:file) {
          if (ch>='A' && ch<='Z') ch=char(ch-'A'+'a');
          if (!((ch>='a' && ch<='z') || (ch>='0' && ch<='9') || ch=='_' || ch=='-')) ch='_';
        }
        const bool named=own.contains(label);
        std::string clip=label;
        if (!named) {
          const auto& set=clips[std::clamp(action,0,int(clips.size())-1)];
          clip=set[std::clamp(variant,0,int(set.size())-1)];
        }
        json spec={{"file",file},{"clip",clip},{"frame",action?move:sample},{"title",label},{"source","frames.tsv"},{"approximate",!named}};
        if (action==8 && variant>=0 && variant<4) spec["variant"]=variant;
        requests.push_back(spec);
      }
    }
    if (!requests.is_array() || requests.empty()) {
      row["status"]="fail"; row["reason"]="neither poses.json nor frames.tsv gave any move";
      rows.push_back(row); ++failed; continue;
    }
    std::filesystem::path stage=moves/"feedback_2026-12-14";
    for (int k=2;std::filesystem::exists(stage);++k) stage=moves/("feedback_2026-12-14_r"+std::to_string(k));
    std::filesystem::create_directories(stage);
    std::ofstream(stage/"poses.json")<<requests.dump(1);
    std::error_code ec;
    if (std::filesystem::is_regular_file(moves/"frames.tsv")) std::filesystem::copy_file(moves/"frames.tsv",stage/"source_frames.tsv",ec);
    auto data=runtime;
    data["fighters"]=id=="f01"?json::array({base}):json::array({base,fighter});
    auto gallery=use(data,one_card,out+"/movesheets/"+id+"/fixture");
    for (const char* t:{"hit_flash","dash_smoke","attack_trails"}) gallery["versus"]["platform"]["features"][t]=true;
    const int rc=stock_fight_capture(gallery,stage.generic_string(),false,"fighter_poses");
    json fx=json::array();
    for (const char* name:{"fx_dash","fx_hit","fx_shield","fx_trail"}) {
      const std::filesystem::path from=out+"/"+id+"/"+name+".png";
      if (std::filesystem::is_regular_file(from) && std::filesystem::copy_file(from,stage/(std::string(name)+".png"),ec)) fx.push_back(name);
    }
    row["status"]=rc==0?"pass":"fail";
    row["source"]=source; row["requests"]=requests.size(); row["stage"]=stage.generic_string(); row["rc"]=rc; row["fx_copied"]=fx;
    failed+=rc!=0;
    rows.push_back(row);
    std::printf("fighter_feedback movesheet %s %s source=%s poses=%zu rc=%d\n",rc?"FAIL":"PASS",id.c_str(),source.c_str(),requests.size(),rc);
    std::fflush(stdout);
  }
  const bool pass=failed==0 && installed==89;
  std::filesystem::create_directories(out+"/movesheets");
  std::ofstream(out+"/movesheets/status.json")<<json({{"mode","fighter_feedback movesheets"},{"pass",pass},{"installed",installed},{"failed",failed},
    {"orehagora","skipped: its approved sheet in work/custom-fighters/orehagora/moves is left untouched"},{"fighters",rows}}).dump(1);
  std::printf("%s fighter_feedback movesheets installed=%d failed=%d\n",pass?"PASS":"FAIL",installed,failed);
  return pass?0:1;
}
