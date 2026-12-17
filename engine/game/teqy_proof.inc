if (fixture=="teqy_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_up","tilt_forward","tilt_down","aerial_neutral","aerial_up","aerial_back","aerial_forward",
    "aerial_down","heavy_forward","heavy_up","heavy_down","taunt_up","taunt_side","taunt_down","special_up","special_neutral","special_side",
    "special_down","grab","throw_up","throw_forward","throw_back","throw_down","signature","pummel"};
  const std::string staged_root="res://work/custom-fighters/lord_tequilaa/staged/";
  const std::string game_dir=staged_root+"game/";
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv"),video_rows(dir+"/video_segments.tsv"),sheet_rows(dir+"/capture_frames.tsv");
  if (!plog || !ptsv || !video_rows) return std::puts("FAIL c_teqy proof could not open proof.log"),2;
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
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_teqy "+name+" "+detail;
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
    const json out={{"id","c_teqy"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",caps},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"preview_dir",game_dir},
      {"match",match},{"video_segments",segs}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_teqy proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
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
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_teqy") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  const auto profile_file=read_json(res_path(staged_root+"profile.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_a9f854e310be6a0b07f00c7a/request.json"));
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="lord_tequilaa";});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("id",std::string())=="lord_tequilaa" && entry.value("profile",std::string())=="c_teqy" && entry.value("staged",false) &&
                    entry.value("page",0)==2 && entry.value("slot",0)==4;
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    const float want_reach[]={.95f,1.15f,1.25f,1.3f,1.05f,1.2f,1.f};
    bool reach_ok=true;
    for (int k=0;k<7;++k) reach_ok&=same(p.reach[k],want_reach[k]);
    const float want_spec[4][8]={{12,5,38,1.2f,6,5,7,50},{9,3,40,1.35f,8,6,9,45},{8,12,50,1.f,5,6,9,84},{14,0,14,0,0,0,0,0}};
    bool spec_ok=true;
    for (int k=0;k<4;++k) {
      const auto& m=p.specials[k];
      spec_ok&=m.start==int(want_spec[k][0]) && m.active==int(want_spec[k][1]) && m.total==int(want_spec[k][2]) && same(m.reach,want_spec[k][3]) &&
               same(m.impact.damage,want_spec[k][4]) && same(m.impact.base,want_spec[k][5]) && same(m.impact.growth,want_spec[k][6]) && same(m.impact.angle,want_spec[k][7]);
    }
    verdict(hero==1 && p.rigged && same(p.weight,94) && same(p.height,1.8f) && same(p.width,.78f) && same(p.run,6.6f) && same(p.tempo,1) && p.jumps==1 &&
            reach_ok && spec_ok && p.name=="lord tequilaa" && p.moveset.empty(),
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" width="+num(p.width)+
            " run="+num(p.run)+" jumps="+std::to_string(p.jumps)+" reach="+std::to_string(reach_ok)+" specials="+std::to_string(spec_ok)+" rigged="+std::to_string(p.rigged));
  } else verdict(false,"staged_profile_loaded","c_teqy missing from the private fixture");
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
    for (const std::string f:{"model.glb","model.json","c_teqy.glb","c_teqy.json","c_teqy_actions.json","c_teqy_gourd.glb","c_teqy_gourd.json"}) if (!exists(game_dir+f)) missing+=" "+f;
    for (const std::string f:{"card.png","profile.json","roster_entry.json","request.json"}) if (!exists(staged_root+f)) missing+=" "+f;
    verdict(missing.empty(),"staged_files_present",missing.empty()?"preview_dir="+game_dir:"missing:"+missing);
  }
  {
    const auto* skin_model=load_glb(game_dir+"model.glb",json::object());
    bool skinned=false;
    std::string sockets;
    if (skin_model) for (const auto& n:skin_model->nodes) skinned|=!n.skin.empty();
    for (const char* s:{"near_palm","far_palm","halo","afro","gourd"}) {
      bool has=false;
      if (skin_model) for (const auto& n:skin_model->nodes) has|=n.name==s;
      if (!has) sockets+=std::string(" ")+s;
    }
    const auto acts=read_json(res_path(game_dir+"c_teqy_actions.json"));
    auto frames_of=[&](const std::string& c) {
      if (!acts.is_object() || !acts.contains("clips") || !acts["clips"].is_object() || !acts["clips"].contains(c)) return 0;
      const auto& k=acts["clips"][c];
      return k.is_object() && k.contains("keys") && k["keys"].is_array() && !k["keys"].empty()?k.value("frames",0):0;
    };
    std::vector<std::string> need={"idle","walk","run","jump","apex","fall","land","shield","parry","shield_break","charge","grab","hold","held","pummel",
      "ledge_attack","roll","dodge","spot","ledge_hang","ledge_climb","ledge_roll","ledge_jump","hurt","tumble","ko","revive","win","win_2","win_3","lose",
      "helpless","crouch","special_neutral_hold","signature_miss","lean_set_back","lean_set_forward","lean_set_back_air","lean_set_forward_air",
      "lean_hold_back","lean_hold_forward","lean_ease_back","lean_ease_forward","lean_feint_to_back","lean_feint_to_forward","lean_settle"};
    const std::vector<std::pair<std::string,int>> lengths={{"jab_1",16},{"jab_2",18},{"jab_3",28},{"dash_attack",38},{"tilt_up",26},{"tilt_forward",24},
      {"tilt_down",21},{"aerial_neutral",30},{"aerial_up",28},{"aerial_back",33},{"aerial_forward",32},{"aerial_down",42},{"heavy_forward",46},{"heavy_up",46},
      {"heavy_down",48},{"special_neutral",38},{"special_side",40},{"special_up",50},{"special_down",14},{"grab",32},{"pummel",13},{"throw_up",36},
      {"throw_forward",32},{"throw_back",40},{"throw_down",36},{"taunt_up",54},{"taunt_side",48},{"taunt_down",60},{"signature",100}};
    for (const auto& l:lengths) need.push_back(l.first);
    for (const char* v:{"tilt_up","tilt_forward","tilt_down","aerial_neutral","aerial_up","aerial_back","aerial_forward","aerial_down","heavy_forward",
                        "heavy_up","heavy_down","special_up","special_neutral","special_side"})
      for (const char* s:{"_leanb","_leanf"}) need.push_back(std::string(v)+s);
    std::string absent,wrong;
    for (const auto& c:need) if (frames_of(c)<=0) absent+=" "+c;
    for (const auto& l:lengths) if (frames_of(l.first)!=l.second) wrong+=" "+l.first+"="+std::to_string(frames_of(l.first))+"/"+std::to_string(l.second);
    verdict(skin_model && skinned && sockets.empty() && absent.empty() && wrong.empty(),"model_skinned_clips_sockets",
            "skinned="+std::to_string(skinned)+" nodes="+(sockets.empty()?std::string("5/5"):"missing:"+sockets)+
            " clips="+(absent.empty()?std::to_string(need.size())+"/"+std::to_string(need.size()):"missing:"+absent)+" lengths="+(wrong.empty()?std::string("exact"):"wrong:"+wrong));
  }
  {
    const auto& features=record["versus"]["platform"].contains("features")?record["versus"]["platform"]["features"]:json::object();
    const bool on=features.contains("fighter_lean_window") && features["fighter_lean_window"].is_boolean() && features["fighter_lean_window"].get<bool>() && state.on("fighter_lean_window");
    verdict(on,"switch_on_fighter_lean_window_in_record",on?"on":"off or absent in the record");
  }

  const std::string card_id="../../../../../work/custom-fighters/lord_tequilaa/staged/card";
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
  float edge=0;
  for (const auto& g:state.arenas[state.arena].ground) edge=std::max(edge,g.right);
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
    state.view_width=7.2f;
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
  auto fresh_teq=[](const Fighter& f){const auto& c=f.teq;return c.lean==0 && c.rock==0 && c.feints==0 && c.clock==0;};
  auto pin=[&](Fighter& f,glm::vec2 to){f.p=to;f.v={};f.grounded=to.y<=.01f;};
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto sway=[&](int x){run(1,[x](int,Seat& in){in[0].special=true;in[0].y=-1;in[0].x=x;});};
  auto until_clock=[&](int clock){for (int i=0;i<120 && A().teq.clock<clock;++i) run(1,nullptr);};
  auto snap=[&](const std::string& name,bool rival) {
    const auto& a=A();
    const auto& b=B();
    float left=a.p.x-.7f,right=a.p.x+.7f,low=a.p.y,high=a.p.y+state.profiles[a.profile].height;
    if (rival) {left=std::min(left,b.p.x-.6f);right=std::max(right,b.p.x+.6f);low=std::min(low,b.p.y);high=std::max(high,b.p.y+state.profiles[b.profile].height);}
    state.camera={(left+right)*.5f,(low+high)*.5f+.8f};
    state.view_width=std::clamp(std::max(right-left+1.6f,high-low+.6f)/.675f,3.2f,14.f);
    return shot(name,false,false,true);
  };

  const std::function<void(int,Seat&)> none=nullptr;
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
    if (filmed-1>first) {video_rows<<key<<"\t"<<first<<"\t"<<filmed-1<<"\t"<<label<<"\n"<<std::flush;segs.push_back(json{{"key",key},{"first",first},{"last",filmed-1},{"label",label}});}
    verdict(ok && captured,"move_"+key,detail+" capture="+(captured?"captures/"+key+".png":std::string("missing")));
  };
  auto landed=[&](const std::function<bool()>& ready) {
    auto seen=std::make_shared<float>(0.f);
    return std::function<bool()>([&,ready,seen]{const bool now=ready();const bool rose=B().percent>*seen;*seen=B().percent;return now && rose;});
  };
  auto deals=[&](std::vector<float> wanted){return std::function<std::string(bool&)>([&,wanted](bool& ok){ok=false;for (float v:wanted) ok|=same(B().percent,v);return pct();});};
  auto above=[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+1.1f};b.v.y=a.v.y;};
  auto hop=[](Fighter& a,Fighter& b){b.p={a.p.x+.6f,1.1f};b.v={};b.grounded=false;};

  film=true;
  int chain=0;
  trial("jab","Jab 1-3: Palm Drift (A, A, A)",.6f,false,90,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,7);return "chain="+std::to_string(chain)+" "+pct();},true);
  trial("dash_attack","Dash attack: Gliding Palm (run + A)",2.5f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),
        landed(is(Action::Dash,0)),deals({7,4,11}),true);
  trial("tilt_up","Up tilt: Rising Palm (W + A)",.6f,false,40,hop,press_at(0,0,1,&Input::attack),landed(is(Action::Tilt,1)),deals({6}),true);
  trial("tilt_forward","Forward tilt: Crane Palm (D + A)",1.f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Tilt,0)),deals({6,7}),true);
  trial("tilt_down","Down tilt: Root Sweep (S + A)",.9f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(is(Action::Tilt,2)),deals({4}),true);
  trial("aerial_neutral","Neutral air: Round Sway (air A)",.8f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(is(Action::Air,0)),deals({6}),true);
  trial("aerial_up","Up air: Skyward Palm (air W + A)",.4f,true,40,above,press_at(0,0,1,&Input::attack),landed(is(Action::Air,3)),deals({6}),true);
  trial("aerial_back","Back air: Turning Heel (air A + A key)",-1.f,true,44,nullptr,press_at(0,-1,0,&Input::attack),landed(is(Action::Air,2)),deals({9}),true);
  trial("aerial_forward","Forward air: Leading Arc (air D + A)",1.f,true,44,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Air,1)),deals({7,9}),true);
  trial("aerial_down","Down air: Weighted Drop (air S + A)",.3f,true,70,[](Fighter& a,Fighter& b){a.p={0,1.f};a.v={};a.grounded=false;b.p={.1f,0};b.v={};b.grounded=true;},
        [&](int t,Seat& in){if (!t) {in[0].attack=true;in[0].y=-1;}if (A().action==Action::Air && A().frame<14) {A().p={0,1.f};A().v={};}},landed(is(Action::Air,4)),deals({8,6}),true);
  trial("heavy_forward","Forward smash: Falling Palm (E)",1.1f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(is(Action::Heavy,0)),deals({14}),true);
  trial("heavy_up","Up smash: Crown Spin (E + W)",.5f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(is(Action::Heavy,1)),deals({12}),true);
  trial("heavy_down","Down smash: Twin Sweep (E + S)",.9f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(is(Action::Heavy,2)),deals({10}),true);
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  const char* taunt_labels[]={"Side taunt: Beckoning Sway (1)","Up taunt: Afro Shake (2)","Down taunt: Gourd Toast (3)"};
  const int taunt_total[]={48,54,60};
  for (int k:{1,0,2}) {
    int taunted=0;
    glm::vec2 rival_at{};
    trial(taunt_keys[k],taunt_labels[k],6.f,false,80,[&](Fighter&,Fighter& b){rival_at=b.p;},[&,k](int t,Seat& in){in[0].taunt=t==0?k+1:0;taunted+=A().action==Action::Taunt && A().variant==k;},
          [&,k]{return A().action==Action::Taunt && A().variant==k && A().frame>=24;},
          [&,k](bool& ok){ok=fresh_teq(A()) && B().percent==0 && glm::length(B().p-rival_at)<.001f && std::abs(taunted-taunt_total[k])<=1;
            return "taunt_ticks="+std::to_string(taunted)+" want="+std::to_string(taunt_total[k])+" lean="+std::to_string(A().teq.lean);},false);
  }
  bool rose_helpless=false;
  trial("special_up","Up special: Reed Rise (W + right click)",.5f,false,90,nullptr,[&](int t,Seat& in){if (!t) rose_helpless=false;rose_helpless|=A().helpless;in[0].special=!t;in[0].y=t?0:1;},
        landed(is(Action::Special,2)),[&](bool& ok){ok=same(B().percent,5) && rose_helpless;return pct()+" helpless="+std::to_string(rose_helpless);},true);
  trial("special_neutral","Neutral special: Gourd Pendulum (right click)",.9f,false,60,nullptr,press_at(0,0,0,&Input::special),landed(is(Action::Special,0)),deals({6}),true);
  trial("special_side","Side special: Drift Step (D + right click)",2.f,false,60,nullptr,press_at(0,1,0,&Input::special),landed(is(Action::Special,1)),deals({8}),true);
  trial("special_down","Down special: Sway Step, back lean (S + right click, no direction)",6.f,false,40,nullptr,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;},
        [&]{return A().teq.lean==1 && A().teq.clock==20;},[&](bool& ok){ok=A().teq.lean==1 && A().teq.sets==1 && B().percent==0;
          return "lean="+std::to_string(A().teq.lean)+" sets="+std::to_string(A().teq.sets)+" clock="+std::to_string(A().teq.clock);},false);
  trial("grab","Grab: Open Hand Catch (left Ctrl)",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{return A().action==Action::Grab && A().caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);},true);
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const char* throw_labels[]={"Forward throw: Roll the Coat (grab, D)","Back throw: Sway Over (grab, A)","Up throw: Rising Reed (grab, W)","Down throw: Soft Press (grab, S)"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1};
  const float throw_damage[]={7,9,6,5};
  int flipped=0;
  for (int d:{2,0,1,3}) {
    int facing=0;float start_x=0,travel=0;
    trial(throw_keys[d],throw_labels[d],.6f,false,80,nullptr,[&,d](int t,Seat& in){if(!t)start_x=A().p.x;travel=std::max(travel,A().p.x-start_x);in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];
            if (A().action==Action::Throw && A().frame==13) facing=A().facing;if (d==1 && A().action==Action::Throw && A().frame==15 && A().facing==-facing) flipped=1;},
          landed(is(Action::Throw,d)),[&,d](bool& ok){ok=same(B().percent,throw_damage[d]) && B().held_by<0 && (d!=1 || flipped);if(!d)verdict(same(travel,1.6f),"forward_throw_travel",num(travel));return pct()+" held_by="+std::to_string(B().held_by)+(d==1?" flipped_on_14="+std::to_string(flipped):"");},true);
  }
  std::vector<float> sig_hits;
  float sig_seen=0;
  trial("signature","Final Smash: Moonlit Procession (F)",1.2f,false,120,[&](Fighter& a,Fighter&){a.meter=100;sig_hits.clear();sig_seen=0;},press_at(0,0,0,&Input::signature),
        [&]{if (B().percent>sig_seen+.01f) sig_hits.push_back(B().percent-sig_seen);sig_seen=B().percent;return A().action==Action::Signature && A().frame>=50;},
        [&](bool& ok){ok=sig_hits.size()==7 && same(B().percent,29) && same(A().meter,0);return pct()+" hits="+std::to_string(sig_hits.size())+" meter="+num(A().meter);},true);
  trial("pummel","Pummel: Sleeve Tap (grab, A)",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;}),deals({1.2f}),true);
  {
    arrange(4.f,false);
    const int first=filmed;
    int used=-1;float total=0;
    sway(-1);
    until_clock(16);
    run(40,press_at(0,1,0,&Input::attack),[&](int){if (A().action==Action::Tilt && used<0) {used=A().teq.use;total=float(A().move.total);}});
    const int mid=filmed;
    arrange(5.f,false);
    sway(1);
    until_clock(16);
    int used_f=-1;const float from=A().p.x;float moved=0;
    run(70,press_at(0,1,0,&Input::special),[&](int){if (A().action==Action::Special && A().variant==1 && used_f<0) used_f=A().teq.use;moved=std::max(moved,A().p.x-from);});
    const int third=filmed;
    arrange(6.f,false);
    sway(-1);
    until_clock(20);
    sway(1);
    int feint=A().teq.rock;
    run(40,nullptr);
    if (filmed-1>first) {
      video_rows<<"lean_back_tilt\t"<<first<<"\t"<<mid-1<<"\tSway Step back lean, then forward tilt: short safe flick\n";
      video_rows<<"lean_forward_lunge\t"<<mid<<"\t"<<third-1<<"\tSway Step forward lean, then side special: 2.8 lunge\n";
      video_rows<<"lean_feint\t"<<third<<"\t"<<filmed-1<<"\tFeint: back lean, then re-rock forward (10 frames)\n"<<std::flush;
      segs.push_back(json{{"key","lean_back_tilt"},{"first",first},{"last",mid-1}});
      segs.push_back(json{{"key","lean_forward_lunge"},{"first",mid},{"last",third-1}});
      segs.push_back(json{{"key","lean_feint"},{"first",third},{"last",filmed-1}});
    }
    verdict(used==1 && same(total,22) && used_f==2 && moved>2.f && feint==2,"video_lean_segments","back_tilt_use="+std::to_string(used)+" total="+num(total)+
            " forward_side_use="+std::to_string(used_f)+" moved="+num(moved)+" feint_rock="+std::to_string(feint));
  }
  film=false;

  struct Want { int s,a,t; float d,b,g,ang; };
  struct Row { std::string key; Action act; int var; bool air; int x,y; bool Input::*button; Want c,bk,fw; bool lean; };
  const std::vector<Row> rows={
    {"dash_attack",Action::Dash,0,false,1,0,&Input::attack,{9,6,38,7,5,8,60},{},{},false},
    {"tilt_up",Action::Tilt,1,false,0,1,&Input::attack,{6,3,26,6,6,9,88},{8,3,24,5,5,8,90},{7,4,32,8,7,10,80},true},
    {"tilt_forward",Action::Tilt,0,false,1,0,&Input::attack,{7,3,24,6,6,8,40},{9,3,22,4,4,7,50},{8,4,34,9,8,10,38},true},
    {"tilt_down",Action::Tilt,2,false,0,-1,&Input::attack,{5,3,21,4,3,6,80},{6,3,19,3,2,5,80},{6,4,28,6,5,8,75},true},
    {"aerial_neutral",Action::Air,0,true,0,0,&Input::attack,{6,6,30,6,4,7,60},{8,5,26,5,3,6,60},{6,7,36,7,5,8,55},true},
    {"aerial_up",Action::Air,3,true,0,1,&Input::attack,{7,3,28,6,5,9,90},{9,3,25,5,4,8,90},{7,4,34,7,5,10,80},true},
    {"aerial_back",Action::Air,2,true,-1,0,&Input::attack,{9,3,33,9,6,9,45},{7,3,29,8,5,8,45},{11,3,38,11,7,10,45},true},
    {"aerial_forward",Action::Air,1,true,1,0,&Input::attack,{8,4,32,7,5,8,45},{10,3,30,5,4,7,45},{8,5,38,9,6,9,42},true},
    {"aerial_down",Action::Air,4,true,0,-1,&Input::attack,{14,4,42,8,6,8,-90},{12,3,36,6,4,6,80},{16,4,48,11,8,9,-90},true},
    {"heavy_forward",Action::Heavy,0,false,1,0,&Input::heavy,{16,3,46,14,8,10,40},{19,3,48,12,7,9,45},{18,4,54,17,9,11,38},true},
    {"heavy_up",Action::Heavy,1,false,0,1,&Input::heavy,{12,5,46,12,7,10,88},{14,4,44,10,6,9,90},{12,6,52,14,8,11,85},true},
    {"heavy_down",Action::Heavy,2,false,0,-1,&Input::heavy,{13,9,48,10,6,9,45},{13,9,48,8,5,8,45},{14,11,56,12,7,10,45},true},
    {"special_up",Action::Special,2,true,0,1,&Input::special,{8,12,50,5,6,9,84},{10,12,50,5,6,9,84},{8,12,54,5,6,9,84},true},
    {"special_neutral",Action::Special,0,false,0,0,&Input::special,{12,5,38,6,5,7,50},{10,6,36,5,5,7,80},{14,6,46,8,7,9,42},true},
    {"special_side",Action::Special,1,false,1,0,&Input::special,{9,3,40,8,6,9,45},{11,3,44,6,5,8,60},{20,4,58,11,8,10,40},true},
    {"special_down",Action::Special,3,false,0,-1,&Input::special,{14,0,14,0,0,0,0},{},{},false},
    {"grab",Action::Grab,-1,false,0,0,&Input::grab,{7,2,32,0,0,0,0},{},{},false},
    {"signature",Action::Signature,-1,false,0,0,&Input::signature,{20,4,64,3,0,0,40},{},{},false}};
  auto probe=[&](const Row& r,int lean,const Want& w) {
    arrange(14.f,false);
    if (r.act==Action::Signature) A().meter=100;
    if (r.act==Action::Dash) A().v.x=state.profiles[hero].run;
    if (r.air) {pin(A(),{-7.f,12.f});A().grounded=false;}
    if (lean) {sway(lean==2?1:-1);for (int i=0;i<40 && !(PlatformFight::teq_window(A().teq)==lean && A().action==Action::Neutral);++i) run(1,nullptr);}
    if (r.air) {A().p.y=std::max(A().p.y,8.f);A().v.y=0;}
    bool seen=false;int use=-1,last=-1;
    PlatformFight::Move m{};
    run(1,[&](int,Seat& in){in[0].*r.button=true;in[0].x=r.x;in[0].y=r.y;});
    for (int i=0;i<w.t+40;++i) {
      const auto& a=A();
      if (a.action==r.act && (r.var<0 || a.variant==r.var)) {if (!seen) {m=a.move;use=a.teq.use;}seen=true;last=std::max(last,a.frame);}
      else if (seen) break;
      if (r.air) {A().p.y=8.f;A().v.y=0;}
      run(1,nullptr);
    }
    const bool ok=seen && m.start==w.s && m.active==w.a && between(float(last+1),float(w.t),float(w.t+1)) && same(m.impact.damage,w.d) && same(m.impact.base,w.b) &&
                  same(m.impact.growth,w.g) && same(m.impact.angle,w.ang) && (r.act==Action::Signature || m.total==w.t) && (!r.lean || use==lean);
    const char* tag[]={"C","B","F"};
    verdict(ok,"frames_damage_kb_"+r.key+"_"+tag[lean],"start="+std::to_string(m.start)+" active="+std::to_string(m.active)+" total="+std::to_string(m.total)+
            " last_frame="+std::to_string(last)+" impact="+num(m.impact.damage)+"/"+num(m.impact.base)+"/"+num(m.impact.growth)+"/"+num(m.impact.angle)+" use="+std::to_string(use)+
            " want="+std::to_string(w.s)+"/"+std::to_string(w.a)+"/"+std::to_string(w.t)+" "+num(w.d)+"/"+num(w.b)+"/"+num(w.g)+"/"+num(w.ang));
  };
  for (const auto& r:rows) {
    probe(r,0,r.c);
    if (r.lean) {probe(r,1,r.bk);probe(r,2,r.fw);}
  }
  {
    arrange(.6f,false);
    int fields[3][3];
    for (auto& r:fields) r[0]=r[1]=r[2]=-1;
    int stop=0;
    run(90,[&](int t,Seat& in){in[0].attack=t%6==0 && !stop;},[&](int){
      const auto& a=A();
      if (a.action!=Action::Jab) return;
      const int v=std::clamp(a.variant,0,2);
      if (fields[v][0]<0) {fields[v][0]=a.move.start;fields[v][1]=a.move.active;fields[v][2]=a.move.total;}
      if (v==2) stop=1;
    });
    verdict(fields[0][0]==4 && fields[0][2]==16 && fields[1][0]==5 && fields[1][2]==18 && fields[2][0]==7 && fields[2][1]==3 && fields[2][2]==28,"frames_jab_1_2_3",
            "jab_1="+std::to_string(fields[0][0])+"/"+std::to_string(fields[0][1])+"/"+std::to_string(fields[0][2])+" jab_2="+std::to_string(fields[1][0])+"/"+
            std::to_string(fields[1][2])+" jab_3="+std::to_string(fields[2][0])+"/"+std::to_string(fields[2][1])+"/"+std::to_string(fields[2][2]));
  }
  {
    const int ts[4][2]={{12,32},{17,40},{14,36},{15,36}};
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
    verdict(hit_at>=2 && hit_at<=3 && same(B().percent-before,1.2f),"frames_pummel_hit_frame_3","hit_frame="+std::to_string(hit_at)+" dealt="+num(B().percent-before));
  }

  {
    arrange(14.f,false);
    sway(-1);
    bool attacked=false;int stop_clock=-1;
    run(20,[&](int t,Seat& in){in[0].attack=t<12 && t%2==0;in[0].x=1;},[&](int){attacked|=A().action==Action::Tilt;if (stop_clock<0 && A().action!=Action::Special) stop_clock=A().teq.clock;});
    verdict(!attacked && between(float(stop_clock),14,15) && A().teq.sets==1 && A().teq.lean==1,"gimmick_rock_14_no_attack_then_lean","attacked_in_rock="+std::to_string(attacked)+
            " actionable_clock="+std::to_string(stop_clock)+" sets="+std::to_string(A().teq.sets)+" lean="+std::to_string(A().teq.lean));
  }
  auto window_try=[&](int at_clock){
    arrange(14.f,false);
    sway(-1);
    until_clock(at_clock);
    const int clock=A().teq.clock;
    int use=-1,total=-1;
    run(30,press_at(0,1,0,&Input::attack),[&](int){if (A().action==Action::Tilt && use<0) {use=A().teq.use;total=A().move.total;}});
    return std::make_tuple(clock,use,total);
  };
  {
    auto [c1,u1,t1]=window_try(49);
    auto [c2,u2,t2]=window_try(50);
    verdict(c1==49 && u1==1 && t1==22 && c2==50 && u2==0 && t2==24,"gimmick_window_14_to_50_then_centre","clock49_use="+std::to_string(u1)+" total="+std::to_string(t1)+
            " clock50_use="+std::to_string(u2)+" total="+std::to_string(t2));
  }
  {
    arrange(14.f,false);
    sway(1);
    until_clock(73);
    const int at73=A().teq.lean;
    run(2,nullptr);
    verdict(at73==2 && A().teq.lean==0,"gimmick_lean_gone_at_74","lean_at_73="+std::to_string(at73)+" lean_after="+std::to_string(A().teq.lean)+" clock="+std::to_string(A().teq.clock));
  }
  {
    arrange(14.f,false);
    sway(-1);
    until_clock(20);
    sway(1);
    const int rock1=A().teq.rock,lean1=A().teq.lean,total1=A().move.total,win1=A().teq.wend-A().teq.set;
    for (int i=0;i<30 && !(PlatformFight::teq_window(A().teq) && A().action==Action::Neutral);++i) run(1,nullptr);
    sway(0);
    const int lean2=A().teq.lean,win2=A().teq.wend-A().teq.set,feints=A().teq.feints;
    for (int i=0;i<30 && !(PlatformFight::teq_window(A().teq) && A().action==Action::Neutral);++i) run(1,nullptr);
    sway(0);
    const int total3=A().move.total,rock3=A().teq.rock,lean3=A().teq.lean;
    run(8,nullptr);
    const int kept=A().teq.feints;
    run(32,nullptr);
    verdict(rock1==2 && lean1==2 && total1==10 && win1==30 && lean2==1 && win2==24 && feints==2 && total3==8 && rock3==3 && lean3==0 && kept==2 && A().teq.feints==0,
            "gimmick_feint_chain_36_30_24_settle_reset","feint1 lean="+std::to_string(lean1)+" rock="+std::to_string(total1)+" window="+std::to_string(win1)+
            " feint2 lean="+std::to_string(lean2)+" window="+std::to_string(win2)+" third total="+std::to_string(total3)+" lean="+std::to_string(lean3)+
            " chain_after_settle="+std::to_string(kept)+" chain_after_30_centre="+std::to_string(A().teq.feints));
  }
  {
    arrange(.7f,false);
    sway(-1);
    until_clock(20);
    sway(1);
    run(12,nullptr);
    const int before=A().teq.lean,chain=A().teq.feints;
    B().facing=-1;
    run(12,[](int t,Seat& in){in[1].attack=t==0;});
    verdict(before==2 && chain==1 && A().teq.lean==0 && A().teq.feints==0,"gimmick_damage_clears_lean_and_chain","before="+std::to_string(before)+" chain="+std::to_string(chain)+
            " after lean="+std::to_string(A().teq.lean)+" chain="+std::to_string(A().teq.feints));
    arrange(14.f,false);
    sway(1);
    until_clock(20);
    run(3,[](int,Seat& in){in[0].shield=true;});
    const int shielded=A().teq.lean;
    arrange(14.f,false);
    sway(1);
    until_clock(16);
    run(1,[](int,Seat& in){in[0].jump=true;});
    run(6,[](int,Seat& in){in[0].x=1;});
    const int jumped=A().teq.lean;
    verdict(shielded==0 && jumped==2,"gimmick_shield_clears_jump_walk_keep","after_shield="+std::to_string(shielded)+" after_jump_walk="+std::to_string(jumped));
  }
  {
    arrange(14.f,false);
    pin(A(),{-7.f,10.f});A().grounded=false;
    sway(-1);
    const bool first=A().action==Action::Special && A().variant==3;
    run(16,nullptr);
    const int lean=A().teq.lean;
    A().p.y=std::max(A().p.y,8.f);
    sway(1);
    const bool second=A().action==Action::Special && A().variant==3;
    verdict(first && lean==1 && !second && A().teq.air_used,"gimmick_air_one_per_airtime","first="+std::to_string(first)+" lean="+std::to_string(lean)+" second_refused="+std::to_string(!second));
    arrange(14.f,false);
    sway(1);
    until_clock(16);
    run(1,press_at(0,0,1,&Input::special));
    verdict(A().action==Action::Special && A().variant==2 && A().teq.use==2 && A().teq.lean==0,"gimmick_recovery_clears_lean","use="+std::to_string(A().teq.use)+" lean="+std::to_string(A().teq.lean));
  }
  {
    arrange(.9f,false);
    sway(-1);
    until_clock(16);
    run(30,press_at(0,0,-1,&Input::attack));
    const int kept_hit=A().teq.lean,kept=A().teq.kept;
    const float dealt=B().percent;
    arrange(6.f,false);
    sway(-1);
    until_clock(16);
    run(30,press_at(0,0,-1,&Input::attack));
    verdict(kept_hit==1 && kept==1 && same(dealt,3) && A().teq.lean==0,"gimmick_down_tilt_b_keeps_lean_on_hit_only","on_hit lean="+std::to_string(kept_hit)+" dealt="+num(dealt)+
            " on_miss lean="+std::to_string(A().teq.lean));
  }
  {
    arrange(14.f,false);
    sway(-1);
    until_clock(20);
    const float back_x=PlatformFight::teq_shift(A().teq);
    const float low=PlatformFight::teq_tall(A().teq);
    until_clock(62);
    const float easing=PlatformFight::teq_tall(A().teq);
    arrange(14.f,false);
    sway(1);
    until_clock(20);
    const float fwd=PlatformFight::teq_tall(A().teq);
    verdict(same(back_x,-.18f)&&same(PlatformFight::teq_shift(A().teq),.14f),"lean_offsets","back="+num(back_x)+" forward="+num(PlatformFight::teq_shift(A().teq)));
    verdict(same(low,1.58f/1.8f) && easing>low && easing<1 && same(fwd,1),"gimmick_back_lean_hurtbox_1_58","back="+num(low*1.8f)+" easing_at_62="+num(easing*1.8f)+" forward="+num(fwd*1.8f));
  }
  {
    auto lunge=[&](bool guard,float gap){
      arrange(gap,false);
      sway(1);
      until_clock(16);
      const float from=A().p.x;
      run(40,[&,guard](int t,Seat& in){in[0].special=t==0;in[0].x=t==0?1:0;in[1].shield=guard;});
      return A().p.x-from;
    };
    const float open=lunge(false,5.f),shut=lunge(true,2.2f);
    verdict(open>2.f && shut<open-.5f,"gimmick_forward_lunge_stops_on_shield","open="+num(open)+" shielded="+num(shut));
  }
  {
    arrange(.9f,false);
    run(50,[](int,Seat& in){in[0].special=true;});
    verdict(same(B().percent,10) && A().teq.hold==24,"neutral_special_hold_24_plus_4","dealt="+num(B().percent)+" hold="+std::to_string(A().teq.hold));
    arrange(14.f,false);
    A().meter=100;
    int total=-1;
    run(70,press_at(0,0,0,&Input::signature),[&](int){if (A().action==Action::Signature) total=A().move.total;});
    verdict(total==64 && A().teq.sig_miss && B().percent==0,"signature_miss_ends_at_64","total="+std::to_string(total));
  }
  {
    const auto kept_flags=state.flags;
    state.flags["fighter_lean_window"]=false;
    arrange(14.f,false);
    sway(-1);
    const bool rocked=A().action==Action::Special && A().variant==3 && A().move.total==14;
    run(20,nullptr);
    int use=-1,total=-1;
    run(30,press_at(0,1,0,&Input::attack),[&](int){if (A().action==Action::Tilt && use<0) {use=A().teq.use;total=A().move.total;}});
    verdict(rocked && use==0 && total==24 && A().teq.sets==0,"switch_off_fighter_lean_window","rock_still_plays="+std::to_string(rocked)+" next_tilt_use="+std::to_string(use)+
            " total="+std::to_string(total)+" sets="+std::to_string(A().teq.sets));
    state.flags=kept_flags;
    verdict(verdicts.value("gimmick_rock_14_no_attack_then_lean",false) && verdicts.value("gimmick_window_14_to_50_then_centre",false),"switch_on_fighter_lean_window","lean checks passed with the record switch on");
  }
  {
    arrange(8.f,false);
    sway(-1);
    until_clock(20);
    const int before=A().teq.lean;
    const int stock=A().stock;
    for (int i=0;i<400 && A().stock==stock;++i) {pin(A(),{0,-60.f});A().grounded=false;run(1,nullptr);}
    run(2,nullptr);
    verdict(before==1 && A().stock==stock-1 && fresh_teq(A()),"stock_reset_clears_lean","before="+std::to_string(before)+" stock="+std::to_string(stock)+">"+std::to_string(A().stock)+
            " lean_after="+std::to_string(A().teq.lean));
  }
  {
    arrange(8.f,false);
    sway(-1);
    run(20,nullptr);
    const bool set=A().teq.lean==1;
    B().stock=1;
    for (int t=0;t<240 && state.screen==Screen::Match;++t) {B().p={0,-60.f};B().v={};B().grounded=false;run(1,nullptr);}
    verdict(set && state.screen==Screen::Results && fresh_teq(A()) && fresh_teq(B()),"match_end_clears_teqy_state","set_before="+std::to_string(set)+" screen="+std::to_string(int(state.screen)));
  }
  arrange(9.f,false);
  run(30,nullptr);
  {
    auto& a=A();
    state.camera={a.p.x,a.p.y+1.6f};
    state.view_width=3.6f;
    verdict(a.action==Action::Neutral && shot("idle",false,false,true),"native_idle","neutral");
    state.view_width*=.94f;
    const bool front=shot("closeup",false,false,true);
    a.facing=-a.facing;
    run(2,nullptr);
    state.camera={a.p.x,a.p.y+1.6f};
    state.view_width=3.6f;
    const bool second=shot("second_angle",false,true,true);
    verdict(front && second,"native_closeup_second_angle","closeup="+std::to_string(front)+" second_angle="+std::to_string(second));
  }
  {
    arrange(6.0f,false);
    run(1,nullptr);
    sway(-1);until_clock(16);
    state.camera={A().p.x+0,A().p.y+1.6f};
    state.view_width=3.9f;
    verdict(PlatformFight::teq_window(A().teq)==1 && shot("gimmick",false,false,true),"native_gimmick","PlatformFight::teq_window(A().teq)==1");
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
  int sets=0,spends=0,feints=0,match_frames=0,match_ticks=0,last_sets=0,last_spends=0,last_feints=0;
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& c=state.fighters[0].teq;
    sets+=std::max(0,c.sets-last_sets);spends+=std::max(0,c.spends-last_spends);feints+=std::max(0,c.feinted-last_feints);
    last_sets=c.sets;last_spends=c.spends;last_feints=c.feinted;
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
  verdict(ended && fresh_teq(state.fighters[0]) && fresh_teq(state.fighters[1]),"cpu_match_end_teqy_state_clear","ended="+std::to_string(ended));
  verdict(sets>0 && spends>0,"cpu_match_uses_lean_and_variants","lean_sets="+std::to_string(sets)+" lean_attacks="+std::to_string(spends)+" feints="+std::to_string(feints)+
          " input=State::bot only, no injected state");
  match=json{{"ticks",state.ticks},{"winner",state.winner},{"lean_sets",sets},{"lean_attacks",spends},{"feints",feints},{"frames",match_frames}};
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
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_teqy";});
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
    verdict(live && id_of(0)=="c_teqy" && fresh_teq(A()) && player_shot,"select_player_by_id_starts_match","tile="+std::to_string(tile)+" seat0="+id_of(0));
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
    verdict(live && id_of(1)=="c_teqy" && acted>0 && moved>.5f,"select_cpu_by_id_acts","seat1="+id_of(1)+" action_ticks="+std::to_string(acted)+" moved="+num(moved));
    bool scene=false,paused=false,quit=false,clean=false,again=false,clean_next=false,lean_next=false;
    if (live && state.screen==Screen::Match) {
      run(30,nullptr);
      pin(A(),{-3.f,0.f});
      pin(B(),{4.5f,0.f});
      for (int i=0;i<120 && (A().action!=Action::Neutral || A().stun>0 || !A().grounded);++i) run(1,nullptr);
      sway(-1);
      run(18,nullptr);
      scene=A().teq.lean!=0;
      PlatformFight::escape(game);
      paused=state.screen==Screen::Paused;
      for (int i=0;i<4 && paused;++i) press(SDL_SCANCODE_DOWN);
      if (paused) press(SDL_SCANCODE_RETURN);
      quit=state.screen==Screen::Title;
      clean=quit && fresh_teq(state.fighters[0]) && fresh_teq(state.fighters[1]);
      again=quit && to_roster();
      const bool next_live=again && state.choices[0]==want && to_match();
      clean_next=next_live && fresh_teq(A()) && fresh_teq(B());
      if (next_live) {run(10,nullptr);sway(-1);run(18,nullptr);lean_next=A().teq.lean==1;}
    }
    verdict(scene && paused && quit && clean && again && clean_next && lean_next,"pause_exit_clears_teqy_state","lean_before="+std::to_string(scene)+" paused="+std::to_string(paused)+
            " title="+std::to_string(quit)+" clear="+std::to_string(clean)+" next_clear="+std::to_string(clean_next)+" next_lean="+std::to_string(lean_next));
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
    verdict(saved&&contact==19&&std::abs(B().percent-11)<.01f,"rear_sweep","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  {
    arrange(.94f,false);
    run(1,nullptr);
    sway(-1);until_clock(16);
    run(1,[](int,Seat& in){in[0].x=-1;});
    int contact=-1;
    bool saved=false;
    run(48,press_at(0,0,-1,&Input::heavy),[&](int){
      if(contact<0&&B().percent>.01f){
        contact=A().frame;
        saved=shot("back_lean_rear",false,false,true);
      }
    });
    verdict(saved&&contact==13&&std::abs(B().percent-8)<.01f,"back_lean_rear","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  {
    arrange(.94f,false);
    run(1,nullptr);
    sway(1);until_clock(16);
    run(1,[](int,Seat& in){in[0].x=-1;});
    int contact=-1;
    bool saved=false;
    run(48,press_at(0,0,-1,&Input::heavy),[&](int){
      if(contact<0&&B().percent>.01f){
        contact=A().frame;
        saved=shot("forward_lean_rear",false,false,true);
      }
    });
    verdict(saved&&contact==22&&std::abs(B().percent-9)<.01f,"forward_lean_rear","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }
  return finish();
}
