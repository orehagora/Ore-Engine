if (fixture=="boni_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_up","tilt_forward","tilt_down","aerial_neutral","aerial_up","aerial_back","aerial_forward",
    "aerial_down","heavy_forward","heavy_up","heavy_down","taunt_up","taunt_side","taunt_down","special_up","special_neutral","special_side",
    "special_down","grab","throw_up","throw_forward","throw_back","throw_down","signature","pummel"};
  const std::string staged_root="res://work/custom-fighters/bonimonmon/staged/";
  const std::string game_dir=staged_root+"game/";
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv"),video_rows(dir+"/video_segments.tsv"),sheet_rows(dir+"/capture_frames.tsv");
  if (!plog || !ptsv || !video_rows) return std::puts("FAIL c_bonimonmon proof could not open proof.log"),2;
  json verdicts=json::object(),caps=json::object(),match=json::object(),segs=json::array();
  std::vector<std::string> failed;
  int filmed=0,ticked=0;
  bool film=false;
  auto num=[](float v){char b[32];std::snprintf(b,sizeof(b),"%.2f",v);return std::string(b);};
  auto same=[](float a,float b){return std::abs(a-b)<.01f;};
  auto between=[](float v,float lo,float hi){return v>=lo && v<=hi;};
  auto verdict=[&](bool ok,const std::string& name,const std::string& detail) {
    verdicts[name]=ok;
    if (!ok) failed.push_back(name);
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_bonimonmon "+name+" "+detail;
    std::puts(line.c_str());
    std::fflush(stdout);
    plog<<line<<"\n";
    plog.flush();
  };
  auto finish=[&]() {
    int have=0;
    for (const char* k:move_keys) have+=caps.contains(k);
    if (have!=27) verdict(false,"move_list_captures",std::to_string(have)+"/27");
    const bool pass=failed.empty() && have==27;
    const json out={{"id","c_bonimonmon"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",caps},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"preview_dir",game_dir},
      {"match",match},{"video_segments",segs}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_bonimonmon proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
      " captures="+std::to_string(have)+"/27 frames="+std::to_string(filmed);
    std::puts(line.c_str());
    plog<<line<<"\n";
    state.sound={};
    return pass?0:1;
  };
  state.sound=[&](const std::string& id){ptsv<<ticked<<"\t"<<id<<"\n";};
  auto exists=[](const std::string& res){std::error_code e;return std::filesystem::is_regular_file(res_path(res),e);};
  auto png_size=[](const std::string& res) {
    std::ifstream f(res_path(res),std::ios::binary);
    unsigned char h[24]{};
    f.read(reinterpret_cast<char*>(h),24);
    if (!f) return glm::ivec2(0);
    auto be=[&](int o){return int((unsigned(h[o])<<24)|(unsigned(h[o+1])<<16)|(unsigned(h[o+2])<<8)|unsigned(h[o+3]));};
    return glm::ivec2(be(16),be(20));
  };

  int hero=-1;
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_bonimonmon") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  const auto profile_file=read_json(res_path(staged_root+"profile.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_8d6ea45081930cf29129c54b/request.json"));
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="bonimonmon";});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("id",std::string())=="bonimonmon" && entry.value("profile",std::string())=="c_bonimonmon" && entry.value("staged",false) &&
                    entry.value("page",0)==2 && entry.value("slot",0)==5;
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    const float want_reach[]={.8f,1.55f,1.f,2.1f,.85f,1.6f,1.1f};
    bool reach_ok=true;
    for (int k=0;k<7;++k) reach_ok&=same(p.reach[k],want_reach[k]);
    const float want_spec[4][8]={{14,4,40,2.6f,2,3,0,45},{11,3,38,2.f,6,5,9,35},{9,4,46,2.3f,3,3,3,80},{6,0,24,0,0,0,0,0}};
    bool spec_ok=true;
    for (int k=0;k<4;++k) {
      const auto& m=p.specials[k];
      spec_ok&=m.start==int(want_spec[k][0]) && m.active==int(want_spec[k][1]) && m.total==int(want_spec[k][2]) && same(m.reach,want_spec[k][3]) &&
               same(m.impact.damage,want_spec[k][4]) && same(m.impact.base,want_spec[k][5]) && same(m.impact.growth,want_spec[k][6]) && same(m.impact.angle,want_spec[k][7]);
    }
    verdict(hero==1 && p.rigged && same(p.weight,56) && same(p.height,1.f) && same(p.width,.6f) && same(p.run,6.1f) && same(p.tempo,1) && p.jumps==1 &&
            reach_ok && spec_ok && p.name=="bonimonmon" && p.moveset.empty(),
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" width="+num(p.width)+
            " run="+num(p.run)+" jumps="+std::to_string(p.jumps)+" reach="+std::to_string(reach_ok)+" specials="+std::to_string(spec_ok)+" rigged="+std::to_string(p.rigged));
  } else verdict(false,"staged_profile_loaded","c_bonimonmon missing from the private fixture");
  if (verified) {
    const json card=request.contains("roster_entry")?request["roster_entry"]:json::object();
    auto mine=entry,theirs=card;
    if (mine.is_object()) {mine.erase("staged");mine.erase("verified");}
    if (theirs.is_object()) theirs.erase("verified");
    const bool same_profile=profile_file.is_object() && request.contains("runtime_profile") && profile_file==request["runtime_profile"];
    verdict(same_profile && mine==theirs && !carded,"published_isolation","request_matches_staged="+std::to_string(mine==theirs)+" profile_matches="+std::to_string(same_profile)+
            " fixture_card_loaded="+std::to_string(carded));
  } else verdict(staged && !carded,"not_published","staged_entry="+std::to_string(staged)+" card_loaded="+std::to_string(carded));
  if (hero<0 || !staged) return finish();
  state.profiles[hero].preview_dir=game_dir;
  {
    std::string missing;
    for (const std::string f:{"model.glb","model.json","c_bonimonmon.glb","c_bonimonmon.json","c_bonimonmon_actions.json"}) if (!exists(game_dir+f)) missing+=" "+f;
    for (const std::string f:{"card.png","profile.json","roster_entry.json","request.json"}) if (!exists(staged_root+f)) missing+=" "+f;
    verdict(missing.empty(),"staged_files_present",missing.empty()?"preview_dir="+game_dir:"missing:"+missing);
  }
  {
    const auto* skin_model=load_glb(game_dir+"model.glb",json::object());
    bool skinned=false;
    std::string joints;
    if (skin_model) for (const auto& n:skin_model->nodes) skinned|=!n.skin.empty();
    for (const char* s:{"head","near_hand","far_hand","scarf_upper_4","scarf_lower_4"}) {
      bool has=false;
      if (skin_model) for (const auto& n:skin_model->nodes) has|=n.name==s;
      if (!has) joints+=std::string(" ")+s;
    }
    const auto acts=read_json(res_path(game_dir+"c_bonimonmon_actions.json"));
    auto frames_of=[&](const std::string& c) {
      if (!acts.is_object() || !acts.contains("clips") || !acts["clips"].is_object() || !acts["clips"].contains(c)) return 0;
      const auto& k=acts["clips"][c];
      return k.is_object() && k.contains("keys") && k["keys"].is_array() && !k["keys"].empty()?k.value("frames",0):0;
    };
    std::vector<std::string> need={"idle","walk","run","jump","apex","fall","land","shield","parry","shield_break","charge","grab","hold","held","pummel",
      "ledge_attack","roll","dodge","spot","ledge_hang","ledge_climb","ledge_roll","ledge_jump","hurt","tumble","ko","revive","win","win_2","win_3","lose",
      "helpless","crouch","special_neutral_pinned","pin_taut","reel","reel_arrive","reel_arrive_air","special_up_hoist","special_down_hush"};
    const std::vector<std::pair<std::string,int>> lengths={{"jab_1",13},{"jab_2",15},{"jab_3",26},{"dash_attack",34},{"tilt_up",28},{"tilt_forward",27},
      {"tilt_down",22},{"aerial_neutral",34},{"aerial_up",26},{"aerial_back",32},{"aerial_forward",34},{"aerial_down",42},{"heavy_forward",48},{"heavy_up",46},
      {"heavy_down",50},{"special_neutral",40},{"special_side",38},{"special_up",46},{"special_down",34},{"grab",34},{"pummel",12},{"throw_up",34},
      {"throw_forward",33},{"throw_back",38},{"throw_down",37},{"taunt_up",54},{"taunt_side",42},{"taunt_down",60},{"signature",100}};
    for (const auto& l:lengths) need.push_back(l.first);
    std::string absent,wrong;
    for (const auto& c:need) if (frames_of(c)<=0) absent+=" "+c;
    for (const auto& l:lengths) if (frames_of(l.first)!=l.second) wrong+=" "+l.first+"="+std::to_string(frames_of(l.first))+"/"+std::to_string(l.second);
    verdict(skin_model && skinned && joints.empty() && absent.empty() && wrong.empty(),"model_skinned_clips_joints",
            "skinned="+std::to_string(skinned)+" joints="+(joints.empty()?std::string("5/5"):"missing:"+joints)+
            " clips="+(absent.empty()?std::to_string(need.size())+"/"+std::to_string(need.size()):"missing:"+absent)+" lengths="+(wrong.empty()?std::string("exact"):"wrong:"+wrong));
  }
  {
    const auto& features=record["versus"]["platform"].contains("features")?record["versus"]["platform"]["features"]:json::object();
    const bool on=features.contains("fighter_scarf_pin") && features["fighter_scarf_pin"].is_boolean() && features["fighter_scarf_pin"].get<bool>() && state.on("fighter_scarf_pin");
    verdict(on,"switch_on_fighter_scarf_pin_in_record",on?"on":"off or absent in the record");
  }

  const std::string card_id="../../../../../work/custom-fighters/bonimonmon/staged/card";
  state.custom_roster={PlatformFight::RosterEntry{card_id,entry.value("name",std::string()),entry.value("short_name",std::string()),hero}};
  const auto stage=std::find_if(state.arenas.begin(),state.arenas.end(),[](const auto& a){return a.id=="observatory";});
  click(155,336);
  click(321,442);
  click(158,267);
  const bool rules_seen=state.screen==Screen::Rules;
  click(515,432);
  const bool arena_seen=state.screen==Screen::Arena;
  click(317,150);
  click(480,432);
  const bool roster_seen=state.screen==Screen::Roster && stage!=state.arenas.end() && state.arenas[state.arena].id=="observatory";
  verdict(rules_seen && arena_seen && roster_seen,"menu_to_character_select","rules="+std::to_string(rules_seen)+" arena="+std::to_string(arena_seen)+" roster="+std::to_string(roster_seen));
  {
    click(476,455);
    const bool on_two=state.roster_page==1;
    const int human=state.edit_seat;
    click(51,92);
    const bool human_pick=state.screen==Screen::Roster && human==0 && state.choices[0]==hero;
    const bool human_shot=shot("character_select_picked",true);
    click(150,460);
    const bool cpu_seat=state.edit_seat==1;
    click(51,92);
    const bool cpu_pick=state.screen==Screen::Roster && state.choices[1]==hero;
    const bool cpu_shot=shot("character_select_cpu",true);
    verdict(on_two && human_pick && human_shot,"character_select_page_2_human","page="+std::to_string(state.roster_page+1)+" choice="+std::to_string(state.choices[0]));
    verdict(cpu_seat && cpu_pick && cpu_shot,"character_select_page_2_cpu","seat="+std::to_string(state.edit_seat)+" choice="+std::to_string(state.choices[1]));
    const glm::ivec2 card=png_size(staged_root+"card.png"),want=png_size("res://assets/games/smash_bros_ultimate/roster_portraits/cards/f01.png");
    verdict(card.x>0 && card==want,"staged_card_portrait","card="+std::to_string(card.x)+"x"+std::to_string(card.y)+" roster_card="+std::to_string(want.x)+"x"+std::to_string(want.y));
    click(578,438);
    verdict(state.screen==Screen::Loading && state.fighters.size()>=2 && state.fighters[0].profile==hero && state.fighters[1].profile==hero,"selected_fighter_loads",
            "screen="+std::to_string(int(state.screen)));
  }
  state.edit_seat=0;
  if (stage!=state.arenas.end()) state.arena=int(stage-state.arenas.begin());
  state.rules.cpus=1;
  state.rules.teams=false;
  state.rules.hazards=state.rules.items=false;
  state.rules.stocks=2;
  state.rules.minutes=4;
  state.choices[0]=hero;
  state.choices[1]=0;
  auto A=[&]()->Fighter&{return state.fighters[0];};
  auto B=[&]()->Fighter&{return state.fighters[1];};
  auto arrange=[&](float gap,bool air) {
    state.start();
    state.ticks=30;
    state.screen=Screen::Match;
    state.countdown=0;
    auto& a=A();
    auto& b=B();
    a.p={-.5f*gap,0};b.p={.5f*gap,0};
    a.v={};b.v={};
    a.facing=1;b.facing=gap<0?1:-1;
    if (air) {a.grounded=false;a.p.y=.88f;a.v.y=5;b.grounded=false;b.p.y=1.06f;b.v.y=5;}
  };
  auto advance=[&](const Seat& in) {
    state.step(in);
    ++ticked;
    const auto& a=A();
    const auto& b=B();
    state.camera={a.p.x+std::clamp((b.p.x-a.p.x)*.5f,-1.25f,1.25f),a.p.y+.8f+state.profiles[a.profile].height*.5f};
    state.view_width=4.2f;
    if (film && ticked%2==0) {
      char n[40];
      std::snprintf(n,sizeof(n),"frames/frame_%05d",filmed);
      if (shot(n)) ++filmed;
    }
  };
  auto run=[&](int n,const std::function<void(int,Seat&)>& script,const std::function<void(int)>& watch=nullptr) {
    for (int t=0;t<n;++t) {
      Seat in{};
      if (script) script(t,in);
      advance(in);
      if (watch) watch(t);
    }
  };
  auto tick=[&]{game.physics(1.f/60);};
  auto is=[&](Action act,int var){return std::function<bool()>([&state,act,var]{const auto& a=state.fighters[0];return a.action==act && (var<0 || a.variant==var);});};
  auto pct=[&]{return "target="+num(B().percent)+" self="+num(A().percent);};
  auto fresh=[](const Fighter& f){return PlatformFight::boni_fresh(f.boni);};
  auto pin=[&](Fighter& f,glm::vec2 to){f.p=to;f.v={};f.grounded=to.y<=.01f;};
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto tack=[&](int aim){run(18,[aim](int t,Seat& in){in[0].special=t==0;in[0].y=t>0 && t<14?aim:0;});};
  auto ready=[&]{for (int i=0;i<80 && !(A().action==Action::Neutral && A().boni.pin && A().boni.age>=6);++i) run(1,nullptr);return A().boni.pin;};
  auto settle=[&]{for (int i=0;i<120 && A().action!=Action::Neutral;++i) run(1,nullptr);};
  auto snap=[&](const std::string& name,bool rival) {
    const auto& a=A();
    const auto& b=B();
    float left=a.p.x-.7f,right=a.p.x+.7f,low=a.p.y,high=a.p.y+state.profiles[a.profile].height;
    if (rival) {left=std::min(left,b.p.x-.6f);right=std::max(right,b.p.x+.6f);low=std::min(low,b.p.y);high=std::max(high,b.p.y+state.profiles[b.profile].height);}
    state.camera={(left+right)*.5f,(low+high)*.5f+.8f};
    state.view_width=std::clamp(std::max(right-left+1.6f,high-low+.6f)/.675f,3.2f,14.f);
    return shot(name,false,false,true);
  };
  auto segment=[&](const std::string& key,int first,const std::string& label) {
    if (filmed-1<=first) return;
    video_rows<<key<<"\t"<<first<<"\t"<<filmed-1<<"\t"<<label<<"\n"<<std::flush;
    segs.push_back(json{{"key",key},{"first",first},{"last",filmed-1},{"label",label}});
  };

  auto trial=[&](const std::string& key,const std::string& label,float gap,bool air,int n,const std::function<void(Fighter&,Fighter&)>& prep,
                 const std::function<void(int,Seat&)>& script,const std::function<bool()>& when,const std::function<std::string(bool&)>& judge,bool rival) {
    arrange(gap,air);
    if (prep) prep(A(),B());
    bool captured=false;
    const int first=filmed;
    run(n,script,[&](int t){
      if (!when() || captured) return;
      captured=snap("captures/"+key,rival);
      if (captured) sheet_rows<<key<<" "<<t<<" "<<int(A().action)<<" "<<A().variant<<" "<<A().frame<<" "<<A().charge<<"\n"<<std::flush;
    });
    bool ok=false;
    const std::string detail=judge(ok);
    if (captured) caps[key]="captures/"+key+".png";
    segment(key,first,label);
    verdict(ok && captured,"move_"+key,detail+" capture="+(captured?"captures/"+key+".png":std::string("missing")));
  };
  auto landed=[&](const std::function<bool()>& ready_now) {
    auto seen=std::make_shared<float>(0.f);
    return std::function<bool()>([&,ready_now,seen]{const bool now=ready_now();const bool rose=B().percent>*seen;*seen=B().percent;return now && rose;});
  };
  auto deals=[&](std::vector<float> wanted){return std::function<std::string(bool&)>([&,wanted](bool& ok){ok=false;for (float v:wanted) ok|=same(B().percent,v);return pct();});};

  film=true;
  int chain=0;
  trial("jab","Jab 1-3: Mitten Pat, Mitten Pat 2, Tail Flick (A, A, A)",.6f,false,80,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,5.2f);return "chain="+std::to_string(chain)+" "+pct();},true);
  trial("dash_attack","Dash attack: Snowplow (run + A)",2.2f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),
        landed(is(Action::Dash,0)),deals({4,2.5f}),true);
  trial("tilt_up","Up tilt: Tassel Toss (W + A)",.5f,false,40,nullptr,press_at(0,0,1,&Input::attack),landed(is(Action::Tilt,1)),deals({4}),true);
  trial("tilt_forward","Forward tilt: Long Pat, tip (D + A)",1.4f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Tilt,0)),deals({4.5f}),true);
  trial("tilt_down","Down tilt: Snowdrift (S + A)",.9f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(is(Action::Tilt,2)),deals({3}),true);
  trial("aerial_neutral","Neutral air: Whirl (air A)",.7f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(is(Action::Air,0)),deals({3.5f,2}),true);
  trial("aerial_up","Up air: Tassel Pop (air W + A)",.3f,true,40,[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+.7f};b.v.y=a.v.y;},press_at(0,0,1,&Input::attack),
        landed(is(Action::Air,3)),deals({3.5f}),true);
  trial("aerial_back","Back air: Tail Swing, tip (air A + A key)",-1.2f,true,44,nullptr,press_at(0,-1,0,&Input::attack),landed(is(Action::Air,2)),deals({6}),true);
  trial("aerial_forward","Forward air: Scarf Swat, tip (air D + A)",1.2f,true,44,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Air,1)),deals({4.5f}),true);
  trial("aerial_down","Down air: Plumb Line (air S + A)",.3f,true,70,[](Fighter& a,Fighter& b){a.p={0,1.f};a.v={};a.grounded=false;b.p={.1f,0};b.v={};b.grounded=true;},
        [&](int t,Seat& in){if (!t) {in[0].attack=true;in[0].y=-1;}if (A().action==Action::Air && A().frame<16) {A().p={0,1.f};A().v={};}},landed(is(Action::Air,4)),deals({5,3}),true);
  trial("heavy_forward","Forward smash: Long Wave, tip (E)",1.5f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(is(Action::Heavy,0)),deals({8}),true);
  trial("heavy_up","Up smash: Tassel Spire (E + W)",.4f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(is(Action::Heavy,1)),deals({7.5f}),true);
  trial("heavy_down","Down smash: Ring Around, front (E + S)",.9f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(is(Action::Heavy,2)),deals({5.5f}),true);
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  const char* taunt_labels[]={"Side taunt: Small Wave (1)","Up taunt: Count Snowflakes (2)","Down taunt: Sit on Scarf (3)"};
  const int taunt_total[]={42,54,60};
  for (int k:{1,0,2}) {
    int taunted=0;
    glm::vec2 rival_at{};
    trial(taunt_keys[k],taunt_labels[k],6.f,false,80,[&](Fighter&,Fighter& b){rival_at=b.p;},[&,k](int t,Seat& in){in[0].taunt=t==0?k+1:0;taunted+=A().action==Action::Taunt && A().variant==k;},
          [&,k]{return A().action==Action::Taunt && A().variant==k && A().frame>=24;},
          [&,k](bool& ok){ok=fresh(A()) && B().percent==0 && glm::length(B().p-rival_at)<.001f && std::abs(taunted-taunt_total[k])<=1;
            return "taunt_ticks="+std::to_string(taunted)+" want="+std::to_string(taunt_total[k]);},false);
  }
  bool rose_helpless=false;
  trial("special_up","Up special: Hoist, tip on a rival (W + right click)",.5f,false,90,nullptr,[&](int t,Seat& in){if (!t) rose_helpless=false;rose_helpless|=A().helpless;in[0].special=!t;in[0].y=t?0:1;},
        landed(is(Action::Special,2)),[&](bool& ok){ok=same(B().percent,3) && rose_helpless;return pct()+" helpless="+std::to_string(rose_helpless);},true);
  int pinned_kind=0;
  trial("special_neutral","Neutral special: Tack, pins the rival (right click)",1.8f,false,40,nullptr,[&](int t,Seat& in){in[0].special=t==0;if (A().boni.pin) pinned_kind=A().boni.pin;},
        landed(is(Action::Special,0)),[&](bool& ok){ok=same(B().percent,2) && pinned_kind==2;return pct()+" pin="+std::to_string(pinned_kind);},true);
  trial("special_side","Side special: Lash, tip (D + right click)",1.6f,false,60,nullptr,press_at(0,1,0,&Input::special),landed(is(Action::Special,1)),deals({6}),true);
  float hush_tall=1;int hush_total=0;
  trial("special_down","Down special: Hush, no pin (S + right click)",6.f,false,40,nullptr,[&](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;
          if (A().action==Action::Special && A().variant==3) {hush_total=A().move.total;if (A().frame==8) hush_tall=PlatformFight::boni_tall(A().boni);}},
        [&]{return A().action==Action::Special && A().variant==3 && A().frame>=8;},[&](bool& ok){ok=A().boni.snaps==0 && hush_total==24 && same(hush_tall,.55f) && B().percent==0;
          return "total="+std::to_string(hush_total)+" hurtbox="+num(hush_tall)+" "+pct();},false);
  trial("grab","Grab: Scarf Catch (left Ctrl)",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{return A().action==Action::Grab && A().caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);},true);
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const char* throw_labels[]={"Forward throw: Scarf Fling (grab, D)","Back throw: Turn Around (grab, A)","Up throw: Lift Loop (grab, W)","Down throw: Snow Press (grab, S)"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1};
  const float throw_damage[]={4,5,3.5f,3};
  int flipped=0;
  for (int d:{2,0,1,3}) {
    int facing=0;
    trial(throw_keys[d],throw_labels[d],.6f,false,80,nullptr,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];
            if (A().action==Action::Throw && A().frame==13) facing=A().facing;if (d==1 && A().action==Action::Throw && A().frame==15 && A().facing==-facing) flipped=1;},
          landed(is(Action::Throw,d)),[&,d](bool& ok){ok=same(B().percent,throw_damage[d]) && B().held_by<0 && (d!=1 || flipped);return pct()+" held_by="+std::to_string(B().held_by)+(d==1?" flipped_on_14="+std::to_string(flipped):"");},true);
  }
  std::vector<float> sig_hits;
  float sig_seen=0;
  trial("signature","Final Smash: Whiteout (F)",1.2f,false,120,[&](Fighter& a,Fighter&){a.meter=100;sig_hits.clear();sig_seen=0;},press_at(0,0,0,&Input::signature),
        [&]{if (B().percent>sig_seen+.01f) sig_hits.push_back(B().percent-sig_seen);sig_seen=B().percent;return A().action==Action::Signature && A().frame>=50;},
        [&](bool& ok){ok=sig_hits.size()==5 && same(B().percent,21) && same(A().meter,0);return pct()+" hits="+std::to_string(sig_hits.size())+" meter="+num(A().meter);},true);
  trial("pummel","Pummel: Tug (grab, A)",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;}),deals({1}),true);
  {
    arrange(2.4f,false);
    int first=filmed;
    tack(0);
    const bool tagged=ready() && A().boni.pin==2;
    run(1,press_at(0,0,0,&Input::special));
    const bool reeling=A().action==Action::Special && A().boni.mode==1;
    settle();
    const float gap=std::abs(B().p.x-A().p.x);
    segment("tack_reel",first,"Tack tags the rival, then Reel pulls in (right click twice)");
    verdict(tagged && reeling && A().boni.reels==1 && A().boni.pin==0 && between(gap,.45f,.8f),"gimmick_tack_then_reel_stops_short_of_rival",
            "tagged="+std::to_string(tagged)+" reel="+std::to_string(reeling)+" end_gap="+num(gap));
    arrange(2.4f,false);
    first=filmed;
    tack(0);
    const bool tagged2=ready() && A().boni.pin==2;
    const float before=B().percent;
    run(1,press_at(0,0,-1,&Input::special));
    const bool snapping=A().action==Action::Special && A().variant==3 && A().boni.snap;
    int total=0;
    run(40,nullptr,[&](int){if (A().action==Action::Special && A().variant==3) total=A().move.total;});
    segment("tack_snap",first,"Tack tags the rival, then Snap cracks the line (S + right click)");
    verdict(tagged2 && snapping && total==34 && same(B().percent-before,4) && A().boni.snaps==1 && A().boni.pin==0,"gimmick_snap_on_rival_4",
            "snap="+std::to_string(snapping)+" total="+std::to_string(total)+" dealt="+num(B().percent-before));
    arrange(8.f,false);
    first=filmed;
    tack(-1);
    const bool floor_pin=ready() && A().boni.pin==1 && A().boni.at.y<.1f;
    const glm::vec2 goal=A().boni.at;
    const float from=A().p.x;
    run(1,press_at(0,0,1,&Input::special));
    const bool hoisting=A().action==Action::Special && A().variant==2 && A().boni.hoist;
    settle();
    segment("tack_floor_hoist",first,"Tack pins the floor ahead, then Hoist reels to the pin (W + right click)");
    verdict(floor_pin && hoisting && A().boni.hoists==1 && A().p.x>from+.3f && std::abs(A().p.x-goal.x)<.3f && !A().helpless,"gimmick_hoist_uses_surface_pin",
            "floor_pin="+std::to_string(floor_pin)+" hoist="+std::to_string(hoisting)+" moved="+num(A().p.x-from)+" to_pin="+num(A().p.x-goal.x));
  }
  film=false;

  struct Want { int s,a,t; float d,b,g,ang; };
  struct Row { std::string key; Action act; int var; bool air; int x,y; bool Input::*button; Want w; };
  const std::vector<Row> rows={
    {"dash_attack",Action::Dash,0,false,1,0,&Input::attack,{9,6,34,4,4,6,40}},
    {"tilt_up",Action::Tilt,1,false,0,1,&Input::attack,{7,4,28,4,6,9,84}},
    {"tilt_forward",Action::Tilt,0,false,1,0,&Input::attack,{8,3,27,4.5f,5,8,40}},
    {"tilt_down",Action::Tilt,2,false,0,-1,&Input::attack,{5,3,22,3,3,5,70}},
    {"aerial_neutral",Action::Air,0,true,0,0,&Input::attack,{6,8,34,3.5f,4,6,40}},
    {"aerial_up",Action::Air,3,true,0,1,&Input::attack,{7,3,26,3.5f,5,6,88}},
    {"aerial_back",Action::Air,2,true,-1,0,&Input::attack,{8,4,32,6,6,10,40}},
    {"aerial_forward",Action::Air,1,true,1,0,&Input::attack,{9,4,34,4.5f,5,9,45}},
    {"aerial_down",Action::Air,4,true,0,-1,&Input::attack,{12,4,42,5,4,6,-90}},
    {"heavy_forward",Action::Heavy,0,false,1,0,&Input::heavy,{16,5,48,8,7,13,40}},
    {"heavy_up",Action::Heavy,1,false,0,1,&Input::heavy,{13,6,46,7.5f,7,12,88}},
    {"heavy_down",Action::Heavy,2,false,0,-1,&Input::heavy,{12,11,50,5.5f,5,9,40}},
    {"special_up",Action::Special,2,true,0,1,&Input::special,{9,4,46,3,3,3,80}},
    {"special_neutral",Action::Special,0,false,0,0,&Input::special,{14,4,40,2,3,0,45}},
    {"special_side",Action::Special,1,false,1,0,&Input::special,{11,3,38,6,5,9,35}},
    {"special_down",Action::Special,3,false,0,-1,&Input::special,{6,0,24,0,0,0,0}},
    {"grab",Action::Grab,-1,false,0,0,&Input::grab,{8,2,34,0,0,0,0}},
    {"signature",Action::Signature,-1,false,0,0,&Input::signature,{20,6,100,4,3,0,40}}};
  for (const auto& r:rows) {
    arrange(14.f,false);
    if (r.act==Action::Signature) A().meter=100;
    if (r.act==Action::Dash) A().v.x=state.profiles[hero].run;
    if (r.air) {pin(A(),{-7.f,8.f});A().grounded=false;}
    bool seen=false;int last=-1;
    PlatformFight::Move m{};
    run(1,[&](int,Seat& in){in[0].*r.button=true;in[0].x=r.x;in[0].y=r.y;});
    for (int i=0;i<r.w.t+40;++i) {
      const auto& a=A();
      if (a.action==r.act && (r.var<0 || a.variant==r.var)) {if (!seen) m=a.move;seen=true;last=std::max(last,a.frame);}
      else if (seen) break;
      if (r.air) {A().p.y=8.f;A().v.y=0;}
      run(1,nullptr);
    }
    const auto& w=r.w;
    const bool ok=seen && m.start==w.s && m.active==w.a && between(float(last+1),float(w.t),float(w.t+1)) && same(m.impact.damage,w.d) && same(m.impact.base,w.b) &&
                  same(m.impact.growth,w.g) && same(m.impact.angle,w.ang) && m.total==w.t;
    verdict(ok,"frames_damage_kb_"+r.key,"start="+std::to_string(m.start)+" active="+std::to_string(m.active)+" total="+std::to_string(m.total)+
            " last_frame="+std::to_string(last)+" impact="+num(m.impact.damage)+"/"+num(m.impact.base)+"/"+num(m.impact.growth)+"/"+num(m.impact.angle)+
            " want="+std::to_string(w.s)+"/"+std::to_string(w.a)+"/"+std::to_string(w.t)+" "+num(w.d)+"/"+num(w.b)+"/"+num(w.g)+"/"+num(w.ang));
  }
  {
    arrange(.6f,false);
    int fields[3][3];
    for (auto& r:fields) r[0]=r[1]=r[2]=-1;
    int stop=0;
    run(80,[&](int t,Seat& in){in[0].attack=t%6==0 && !stop;},[&](int){
      const auto& a=A();
      if (a.action!=Action::Jab) return;
      const int v=std::clamp(a.variant,0,2);
      if (fields[v][0]<0) {fields[v][0]=a.move.start;fields[v][1]=a.move.active;fields[v][2]=a.move.total;}
      if (v==2) stop=1;
    });
    verdict(fields[0][0]==3 && fields[0][2]==13 && fields[1][0]==3 && fields[1][2]==15 && fields[2][0]==5 && fields[2][1]==3 && fields[2][2]==26,"frames_jab_1_2_3",
            "jab_1="+std::to_string(fields[0][0])+"/"+std::to_string(fields[0][1])+"/"+std::to_string(fields[0][2])+" jab_2="+std::to_string(fields[1][0])+"/"+
            std::to_string(fields[1][2])+" jab_3="+std::to_string(fields[2][0])+"/"+std::to_string(fields[2][1])+"/"+std::to_string(fields[2][2]));
  }
  {
    const int ts[4][2]={{13,33},{18,38},{14,34},{17,37}};
    for (int d=0;d<4;++d) {
      arrange(.6f,false);
      int s=-1,tot=-1;
      run(80,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];},[&,d](int){if (A().action==Action::Throw && A().variant==d && s<0) {s=A().move.start;tot=A().move.total;}});
      verdict(s==ts[d][0] && tot==ts[d][1],std::string("frames_")+throw_keys[d],"start="+std::to_string(s)+" total="+std::to_string(tot));
    }
    for (int k=0;k<3;++k) {
      arrange(14.f,false);
      int n=0;
      run(80,[k](int t,Seat& in){in[0].taunt=t==0?k+1:0;},[&,k](int){n+=A().action==Action::Taunt && A().variant==k;});
      verdict(std::abs(n-taunt_total[k])<=1,std::string("frames_")+taunt_keys[k],"ticks="+std::to_string(n)+" want="+std::to_string(taunt_total[k]));
    }
    arrange(.6f,false);
    float before=-1;int hit_at=-1;
    run(26,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},[&](int t){if (t==15) before=B().percent;if (hit_at<0 && t>15 && B().percent>before+.01f) hit_at=t-16;});
    verdict(hit_at>=1 && hit_at<=2 && same(B().percent-before,1),"frames_pummel_hit_frame_2","hit_frame="+std::to_string(hit_at)+" dealt="+num(B().percent-before));
  }

  {
    arrange(1.8f,false);
    int kind=0,oldest=0,cool=-1;
    run(140,press_at(0,0,0,&Input::special),[&](int){kind=std::max(kind,A().boni.pin);oldest=std::max(oldest,A().boni.age);if (kind && !A().boni.pin && cool<0) cool=A().boni.cool;});
    verdict(kind==2 && between(float(oldest),88,90) && A().boni.pin==0 && between(float(cool),28,30) && A().boni.releases==1,"gimmick_rival_pin_lasts_90",
            "kind="+std::to_string(kind)+" oldest_age="+std::to_string(oldest)+" cool_at_release="+std::to_string(cool));
    arrange(14.f,false);
    kind=0;oldest=0;
    tack(-1);
    run(170,nullptr,[&](int){kind=std::max(kind,A().boni.pin);oldest=std::max(oldest,A().boni.age);});
    verdict(kind==1 && between(float(oldest),148,150) && A().boni.pin==0,"gimmick_surface_pin_lasts_150","kind="+std::to_string(kind)+" oldest_age="+std::to_string(oldest));
  }
  {
    arrange(14.f,false);
    int total=0;
    run(1,press_at(0,0,0,&Input::special));
    for(int j=0;j<60&&A().action==Action::Special;++j){total=A().move.total;run(1,nullptr);}
    verdict(A().boni.cool==30&&shot("tack_recovery"),"tack_boundary","first neutral cooldown="+std::to_string(A().boni.cool));
    const int cool=A().boni.cool;
    run(1,press_at(0,0,0,&Input::special));
    const bool refused=A().action!=Action::Special;
    for (int i=0;i<60 && A().boni.cool>0;++i) run(1,nullptr);
    run(1,press_at(0,0,0,&Input::special));
    const bool again=A().action==Action::Special && A().variant==0;
    verdict(total==40 && A().boni.misses>=1 && cool==30 && refused && again,"gimmick_miss_40_then_cooldown_30","total="+std::to_string(total)+" cool_after_move="+std::to_string(cool)+
            " refused="+std::to_string(refused)+" after_cooldown="+std::to_string(again));
  }
  {
    arrange(1.8f,false);
    int total=0;
    run(50,[](int t,Seat& in){in[0].special=t==0;in[1].shield=true;},[&](int){if (A().action==Action::Special) total=A().move.total;});
    verdict(total==46 && A().boni.pin==0 && A().boni.bounces==1 && B().percent==0,"gimmick_shield_bounces_tip","total="+std::to_string(total)+" pin="+std::to_string(A().boni.pin)+" "+pct());
  }
  {
    arrange(14.f,false);
    tack(-1);
    ready();
    const float from=A().p.x,goal=A().boni.at.x;
    run(1,press_at(0,0,0,&Input::special));
    int arrive=-1,total=0;
    run(50,nullptr,[&](int){if (A().action==Action::Special && A().boni.mode==1) {arrive=A().boni.arrive;total=A().move.total;}});
    verdict(arrive>=8 && total==arrive+10 && std::abs(A().p.x-goal)<.3f && A().p.x>from && A().boni.pin==0,"gimmick_reel_to_floor_pin_10_lag",
            "arrive="+std::to_string(arrive)+" total="+std::to_string(total)+" to_pin="+num(A().p.x-goal));
  }
  {
    arrange(1.6f,false);
    tack(-1);
    const bool floor=ready() && A().boni.pin==1;
    const float before=B().percent;
    run(1,press_at(0,0,-1,&Input::special));
    run(40,nullptr);
    verdict(floor && same(B().percent-before,5) && A().boni.snaps==1,"gimmick_snap_surface_zone_5","floor_pin="+std::to_string(floor)+" dealt="+num(B().percent-before));
  }
  {
    arrange(14.f,false);
    tack(-1);
    ready();
    run(3,[](int,Seat& in){in[0].shield=true;});
    verdict(A().boni.pin==0 && A().boni.cool>=55,"gimmick_shield_releases_cooldown_60","pin="+std::to_string(A().boni.pin)+" cool="+std::to_string(A().boni.cool));
    arrange(2.4f,false);
    tack(0);
    ready();
    const bool tagged=A().boni.pin==2;
    run(20,[](int t,Seat& in){in[1].attack=t==0;});
    verdict(tagged && A().boni.cuts==1 && A().boni.pin==0 && A().percent==0,"gimmick_rival_attack_cuts_line","tagged="+std::to_string(tagged)+" cuts="+std::to_string(A().boni.cuts)+" "+pct());
    arrange(2.4f,false);
    tack(0);
    ready();
    const bool tagged2=A().boni.pin==2;
    pin(B(),{A().p.x+4.f,0.f});
    run(2,nullptr);
    verdict(tagged2 && A().boni.pin==0 && A().boni.cuts==0,"gimmick_beyond_3_2_releases","tagged="+std::to_string(tagged2)+" pin="+std::to_string(A().boni.pin));
    arrange(1.4f,false);
    tack(-1);
    ready();
    const bool floor=A().boni.pin==1;
    pin(B(),{A().p.x+.7f,0.f});
    B().facing=-1;
    run(12,[](int t,Seat& in){in[1].attack=t==0;});
    verdict(floor && A().percent>0 && A().boni.pin==0,"gimmick_hit_on_bonimonmon_releases","floor_pin="+std::to_string(floor)+" "+pct());
  }
  {
    arrange(2.6f,false);
    tack(-1);
    const bool floor=ready() && A().boni.pin==1;
    const float pin_x=A().boni.at.x;
    pin(B(),{pin_x+1.5f,0.f});
    run(1,press_at(0,1,0,&Input::special));
    const bool lash=A().boni.lash && A().boni.pin==0;
    run(40,nullptr);
    verdict(floor && lash && same(B().percent,6),"gimmick_lash_starts_at_surface_pin","lash_from_pin="+std::to_string(lash)+" "+pct());
  }
  {
    arrange(14.f,false);
    pin(A(),{-7.f,8.f});A().grounded=false;
    run(1,press_at(0,0,1,&Input::special));
    const bool first=A().action==Action::Special && A().variant==2 && A().boni.air_used;
    run(50,nullptr,[&](int){A().p={-7.f,8.f};A().v={};});
    A().helpless=false;
    const bool still_air=!A().grounded;
    run(1,press_at(0,0,1,&Input::special));
    const bool refused=!(A().action==Action::Special && A().variant==2);
    pin(A(),{0.f,.6f});A().grounded=false;A().helpless=false;
    for (int i=0;i<200 && !A().grounded;++i) run(1,nullptr);
    run(2,nullptr);
    verdict(first && still_air && refused && !A().boni.air_used,"gimmick_one_air_use_restored_on_landing","first="+std::to_string(first)+" refused="+std::to_string(refused)+
            " restored="+std::to_string(!A().boni.air_used));
  }
  {
    const auto kept_flags=state.flags;
    state.flags["fighter_scarf_pin"]=false;
    arrange(1.8f,false);
    run(30,press_at(0,0,0,&Input::special));
    const bool no_pin=A().boni.pin==0 && A().boni.pins==0 && same(B().percent,2);
    settle();
    run(1,press_at(0,0,-1,&Input::special));
    const bool hush=A().action==Action::Special && A().variant==3 && A().boni.hush;
    verdict(no_pin && hush,"switch_off_fighter_scarf_pin","tack_hits_without_pin="+std::to_string(no_pin)+" down_special_hush="+std::to_string(hush));
    state.flags=kept_flags;
    verdict(verdicts.value("gimmick_rival_pin_lasts_90",false) && verdicts.value("gimmick_snap_on_rival_4",false),"switch_on_fighter_scarf_pin","pin checks passed with the record switch on");
  }
  {
    arrange(8.f,false);
    tack(-1);
    ready();
    const int before=A().boni.pin;
    const int stock=A().stock;
    for (int i=0;i<400 && A().stock==stock;++i) {pin(A(),{0,-60.f});A().grounded=false;run(1,nullptr);}
    run(2,nullptr);
    verdict(before==1 && A().stock==stock-1 && fresh(A()),"stock_reset_clears_pin","before="+std::to_string(before)+" stock="+std::to_string(stock)+">"+std::to_string(A().stock)+
            " pin_after="+std::to_string(A().boni.pin));
  }
  {
    arrange(8.f,false);
    tack(-1);
    ready();
    const bool set=A().boni.pin==1;
    B().stock=1;
    for (int t=0;t<240 && state.screen==Screen::Match;++t) {B().p={0,-60.f};B().v={};B().grounded=false;run(1,nullptr);}
    verdict(set && state.screen==Screen::Results && fresh(A()) && fresh(B()),"match_end_clears_bonimonmon_state","set_before="+std::to_string(set)+" screen="+std::to_string(int(state.screen)));
  }
  arrange(9.f,false);
  run(30,nullptr);
  {
    auto& a=A();
    state.camera={a.p.x,a.p.y+1.f};
    state.view_width=2.4f;
    verdict(a.action==Action::Neutral && shot("idle",false,false,true),"native_idle","neutral");
    state.view_width*=.94f;
    const bool front=shot("closeup",false,false,true);
    a.facing=-a.facing;
    run(2,nullptr);
    state.camera={a.p.x,a.p.y+1.f};
    state.view_width=2.4f;
    const bool second=shot("second_angle",false,true,true);
    verdict(front && second,"native_closeup_second_angle","closeup="+std::to_string(front)+" second_angle="+std::to_string(second));
  }
  {
    arrange(2.4f,false);
    run(1,nullptr);
    tack(0);const bool tagged=ready() && A().boni.pin==2;
    state.camera={A().p.x+(B().p.x-A().p.x)*.5f,A().p.y+1.0f};
    state.view_width=4.8f;
    verdict(tagged && shot("gimmick",false,false,true),"native_gimmick","tagged");
  }

  state.rules.stocks=2;
  state.rules.minutes=4;
  state.choices[0]=hero;
  state.choices[1]=0;
  state.levels[0]=6;
  state.levels[1]=6;
  state.start();
  game.ai=true;
  film=true;
  int tacks=0,pins=0,spends=0,match_frames=0,match_ticks=0,last_tacks=0,last_pins=0,last_spends=0;
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& c=state.fighters[0].boni;
    const int sp=c.reels+c.snaps+c.hoists+c.lashes;
    tacks+=std::max(0,c.tacks-last_tacks);pins+=std::max(0,c.pins-last_pins);spends+=std::max(0,sp-last_spends);
    last_tacks=c.tacks;last_pins=c.pins;last_spends=sp;
    if (!state.countdown && match_ticks%2==0 && match_frames<1200) {
      char n[40];
      std::snprintf(n,sizeof(n),"frames/frame_%05d",filmed);
      if (shot(n)) ++filmed,++match_frames;
    }
  }
  game.ai=false;
  film=false;
  const bool ended=state.screen==Screen::Results && state.winner>=0;
  const bool result_shot=ended && shot("match_results",true);
  verdict(ended && result_shot && match_frames>0,"full_match_to_results","ticks="+std::to_string(state.ticks)+" winner="+std::to_string(state.winner)+" frames="+std::to_string(match_frames));
  verdict(ended && fresh(state.fighters[0]) && fresh(state.fighters[1]),"cpu_match_end_bonimonmon_state_clear","ended="+std::to_string(ended));
  verdict(tacks>0 && pins>0 && spends>0,"cpu_match_uses_tack_pin_and_spends","tacks="+std::to_string(tacks)+" pins="+std::to_string(pins)+" reel_snap_hoist_lash="+std::to_string(spends)+
          " input=State::bot only, no injected state");
  match=json{{"ticks",state.ticks},{"winner",state.winner},{"tacks",tacks},{"pins",pins},{"spends",spends},{"frames",match_frames}};
  {
    auto to_roster=[&]{
      click(155,336);
      click(321,442);
      click(158,267);
      click(515,432);
      click(317,150);
      click(480,432);
      return state.screen==Screen::Roster;
    };
    auto to_match=[&]{
      click(578,438);
      const bool loading=state.screen==Screen::Loading;
      for (int i=0;i<400 && !(state.screen==Screen::Match && !state.countdown);++i) tick();
      return loading && state.screen==Screen::Match && !state.countdown && state.fighters.size()==2;
    };
    for (int i=0;i<4 && state.screen!=Screen::Title;++i) {PlatformFight::escape(game);tick();}
    const bool titled=state.screen==Screen::Title;
    const bool roster_open=titled && to_roster();
    const auto card=std::find_if(state.custom_roster.begin(),state.custom_roster.end(),[&](const auto& e){
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_bonimonmon";});
    const int tile=card==state.custom_roster.end()?-1:int(card-state.custom_roster.begin());
    const int want=tile<0?-1:card->profile;
    const float tx=51.f+59.f*(std::max(tile,0)%90%10),ty=92.f+37.f*(std::max(tile,0)%90/10);
    for (int i=0;i<8 && roster_open && tile>=0 && state.roster_page<1+tile/90;++i) click(476,455);
    for (int i=0;i<8 && roster_open && state.edit_seat!=0;++i) click(150,460);
    if (roster_open && tile>=0) click(tx,ty);
    const bool human_pick=tile>=0 && state.screen==Screen::Roster && state.choices[0]==want;
    click(150,460);
    const bool cpu_seat=state.edit_seat==1;
    if (roster_open && tile>=0 && cpu_seat) click(tx,ty);
    const bool cpu_pick=tile>=0 && cpu_seat && state.choices[1]==want;
    const bool live=roster_open && human_pick && cpu_pick && to_match();
    auto id_of=[&](int seat){return live?state.profiles[state.fighters[seat].profile].id:std::string("none");};
    const bool player_shot=live && shot("select_player_match");
    verdict(live && id_of(0)=="c_bonimonmon" && fresh(A()) && player_shot,"select_player_by_id_starts_match","tile="+std::to_string(tile)+" seat0="+id_of(0));
    int acted=0;
    float moved=0;
    if (live) {
      const float from=B().p.x;
      for (int i=0;i<600 && state.screen==Screen::Match;++i) {
        tick();
        acted+=state.fighters[1].action!=Action::Neutral;
        moved=std::max(moved,std::abs(state.fighters[1].p.x-from));
      }
    }
    verdict(live && id_of(1)=="c_bonimonmon" && acted>0 && moved>.5f,"select_cpu_by_id_acts","seat1="+id_of(1)+" action_ticks="+std::to_string(acted)+" moved="+num(moved));
    bool scene=false,paused=false,quit=false,clean=false,again=false,clean_next=false,pin_next=false;
    if (live && state.screen==Screen::Match) {
      run(30,nullptr);
      pin(A(),{-3.f,0.f});
      pin(B(),{4.5f,0.f});
      A().facing=1;
      for (int i=0;i<120 && (A().action!=Action::Neutral || A().stun>0 || !A().grounded);++i) run(1,nullptr);
      tack(-1);
      run(4,nullptr);
      scene=A().boni.pin!=0;
      PlatformFight::escape(game);
      paused=state.screen==Screen::Paused;
      for (int i=0;i<4 && paused;++i) press(SDL_SCANCODE_DOWN);
      if (paused) press(SDL_SCANCODE_RETURN);
      quit=state.screen==Screen::Title;
      clean=quit && fresh(state.fighters[0]) && fresh(state.fighters[1]);
      again=quit && to_roster();
      const bool next_live=again && state.choices[0]==want && to_match();
      clean_next=next_live && fresh(A()) && fresh(B());
      if (next_live) {run(10,nullptr);A().facing=1;pin(B(),{A().p.x+6.f,0.f});tack(-1);run(4,nullptr);pin_next=A().boni.pin==1;}
    }
    verdict(scene && paused && quit && clean && again && clean_next && pin_next,"pause_exit_clears_bonimonmon_state","pin_before="+std::to_string(scene)+" paused="+std::to_string(paused)+
            " title="+std::to_string(quit)+" clear="+std::to_string(clean)+" next_clear="+std::to_string(clean_next)+" next_pin="+std::to_string(pin_next));
  }
  film=false;
  state.choices[0]=hero;
  state.choices[1]=0;
  state.rules.stocks=2;
  state.rules.teams=false;

  {
    arrange(-.94f,false);
    run(1,nullptr);
    
    int contact=-1;
    bool saved=false;
    run(48,press_at(0,0,-1,&Input::heavy),[&](int){
      if(contact<0&&B().percent>.01f){
        contact=A().frame;
        saved=shot("rear_sweep",false,false,true);
      }
    });
    verdict(saved&&contact==20&&std::abs(B().percent-6.5)<.01f,"rear_sweep","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  {
    arrange(.94f,false);run(1,nullptr);
    bool front=false;
    run(32,press_at(0,0,-1,&Input::heavy),[&](int){if(A().frame==12&&same(B().percent,5.5f))front=true;});
    verdict(front&&same(B().percent,5.5f),"ring_front_once","front frame 12 "+pct());
  }
  return finish();
}
