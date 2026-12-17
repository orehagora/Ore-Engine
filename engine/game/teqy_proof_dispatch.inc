  if (mode=="teqy_proof" && argc==4) {
    const std::string out=std::filesystem::absolute(argv[3]).generic_string();
    const auto staged=read_json(res_path("res://work/custom-fighters/lord_tequilaa/staged/profile.json"));
    auto runtime=read_json(res_path("res://assets/games/smash_bros_ultimate/runtime.json"));
    if (!staged.is_object() || staged.value("id",std::string())!="c_teqy" || !runtime.is_object() || !runtime.contains("fighters"))
      return std::puts("FAIL c_teqy fixture: staged profile or base runtime missing"),2;
    json base;
    for (const auto& f:runtime["fighters"]) if (f.is_object() && f.value("id",std::string())=="f01") base=f;
    if (base.is_null()) return std::puts("FAIL c_teqy fixture: base fighter f01 missing"),2;
    runtime["fighters"]=json::array({base,staged});
    json roster;
    roster["fighters"]=json::array({json{{"id","f01"},{"name",base.value("name",std::string("Mario"))},{"profile","f01"}}});
    for (const char* sub:{"/fixture","/captures","/frames"}) std::filesystem::create_directories(out+sub);
    std::ofstream(out+"/fixture/runtime.json")<<runtime.dump(1);
    std::ofstream(out+"/fixture/roster.json")<<roster.dump(1);
    auto gallery=record("smash bros ultimate");
    auto& branch=gallery["versus"]["platform"];
    branch["data"]=out+"/fixture/runtime.json";
    branch["roster"]=out+"/fixture/roster.json";
    for (const char* k:{"fighter_lean_window","ground_zone_rim"}) branch["features"][k]=true;
    return stock_fight_capture(gallery,out,false,"teqy_proof");
  }
