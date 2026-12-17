  if (mode=="ladylimee_proof" && argc==4) {
    const std::string out=std::filesystem::absolute(argv[3]).generic_string();
    const auto staged=read_json(res_path("res://work/custom-fighters/ladylimee/staged/profile.json"));
    auto runtime=read_json(res_path("res://assets/games/smash_bros_ultimate/runtime.json"));
    if (!staged.is_object() || staged.value("id",std::string())!="c_ladylimee" || !runtime.is_object() || !runtime.contains("fighters"))
      return std::puts("FAIL c_ladylimee fixture: staged profile or base runtime missing"),2;
    json base;
    for (const auto& f:runtime["fighters"]) if (f.is_object() && f.value("id",std::string())=="f01") base=f;
    if (base.is_null()) return std::puts("FAIL c_ladylimee fixture: base fighter f01 missing"),2;
    auto duel=runtime;
    duel["fighters"]=json::array({base,staged});
    for (const char* id:{"f38","f14","f04"})
      for (const auto& f:runtime["fighters"]) if (f.is_object() && f.value("id",std::string())==id) duel["fighters"].push_back(f);
    if (duel["fighters"].size()!=5) return std::puts("FAIL c_ladylimee fixture: counterplay fighter f38, f14 or f04 missing"),2;
    runtime["fighters"]=json::array({base,staged});
    json roster;
    roster["fighters"]=json::array({json{{"id","f01"},{"name",base.value("name",std::string("Mario"))},{"profile","f01"}}});
    for (const char* sub:{"/fixture/audio","/captures","/frames"}) std::filesystem::create_directories(out+sub);
    auto sounds=read_json(res_path("res://assets/games/smash_bros_ultimate/audio/sounds.json"));
    const auto fragment=read_json(res_path("res://work/custom-fighters/ladylimee/staged/game/audio/sounds.fragment.json"));
    if (!sounds.is_object()) sounds=json::object();
    if (fragment.is_object())
      for (const auto& e:fragment.items()) {
        const std::string cue=e.key().size()>17?e.key().substr(17):std::string();
        sounds[e.key()]=json{{"files",json::array({"res://work/custom-fighters/ladylimee/staged/game/audio/"+cue+".wav"})}};
      }
    std::ofstream(out+"/fixture/audio/sounds.json")<<sounds.dump(1);
    std::ofstream(out+"/fixture/runtime.json")<<runtime.dump(1);
    std::ofstream(out+"/fixture/roster.json")<<roster.dump(1);
    std::ofstream(out+"/fixture/duel_runtime.json")<<duel.dump(1);
    auto gallery=record("smash bros ultimate");
    auto& branch=gallery["versus"]["platform"];
    branch["data"]=out+"/fixture/runtime.json";
    branch["roster"]=out+"/fixture/roster.json";
    for (const char* k:{"fighter_orb_supply","fighter_redirect_marker","fighter_aimed_charge","fighter_bank_shot","fighter_recall","ground_zone_rim"}) branch["features"][k]=true;
    return stock_fight_capture(gallery,out,false,"ladylimee_proof");
  }
