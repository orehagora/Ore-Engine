if (fixture=="pvs_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_up","tilt_forward","tilt_down","aerial_neutral","aerial_up","aerial_back","aerial_forward",
    "aerial_down","heavy_forward","heavy_up","heavy_down","taunt_up","taunt_side","taunt_down","special_up","special_neutral","special_side",
    "special_down","grab","throw_up","throw_forward","throw_back","throw_down","signature","pummel"};
  const std::string staged_root="res://work/custom-fighters/pvstel_blu/staged/";
  const std::string game_dir=staged_root+"game/";
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv"),video_rows(dir+"/video_segments.tsv"),sheet_rows(dir+"/capture_frames.tsv");
  if (!plog || !ptsv || !video_rows) return std::puts("FAIL c_pvstel_blu proof could not open proof.log"),2;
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
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_pvstel_blu "+name+" "+detail;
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
    const json out={{"id","c_pvstel_blu"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",caps},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"preview_dir",game_dir},
      {"match",match},{"video_segments",segs}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_pvstel_blu proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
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
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_pvstel_blu") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  const auto profile_file=read_json(res_path(staged_root+"profile.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_3f2e8574e25fe818db530c5e/request.json"));
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="pvstel_blu";});
  const bool mochi_carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id.find("mochi")!=std::string::npos;});
  const bool mochi_profile=std::any_of(state.profiles.begin(),state.profiles.end(),[](const auto& p){return p.id.find("mochi")!=std::string::npos;});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("id",std::string())=="pvstel_blu" && entry.value("profile",std::string())=="c_pvstel_blu" && entry.value("staged",false) &&
                    entry.value("page",0)==2 && entry.value("slot",0)==6;
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    const float want_reach[]={.9f,1.1f,1.15f,1.3f,1.f,1.15f,.9f};
    bool reach_ok=true;
    for (int k=0;k<7;++k) reach_ok&=same(p.reach[k],want_reach[k]);
    const float want_spec[4][8]={{14,8,30,2.4f,4,3,2,25},{12,15,38,4.2f,4,3,0,30},{8,10,44,1.f,5,6,8,84},{10,33,28,6.f,5,4,4,30}};
    bool spec_ok=true;
    for (int k=0;k<4;++k) {
      const auto& m=p.specials[k];
      spec_ok&=m.start==int(want_spec[k][0]) && m.active==int(want_spec[k][1]) && m.total==int(want_spec[k][2]) && same(m.reach,want_spec[k][3]) &&
               same(m.impact.damage,want_spec[k][4]) && same(m.impact.base,want_spec[k][5]) && same(m.impact.growth,want_spec[k][6]) && same(m.impact.angle,want_spec[k][7]);
    }
    verdict(hero==1 && p.rigged && same(p.weight,90) && same(p.height,1.6f) && same(p.width,.78f) && same(p.run,6.1f) && same(p.tempo,1) && p.jumps==1 &&
            reach_ok && spec_ok && p.name=="pvstel blu" && p.moveset.empty(),
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" width="+num(p.width)+
            " run="+num(p.run)+" jumps="+std::to_string(p.jumps)+" reach="+std::to_string(reach_ok)+" specials="+std::to_string(spec_ok)+" rigged="+std::to_string(p.rigged));
  } else verdict(false,"staged_profile_loaded","c_pvstel_blu missing from the private fixture");
  verdict(!mochi_carded && !mochi_profile,"mochi_is_not_a_fighter","mochi_card="+std::to_string(mochi_carded)+" mochi_profile="+std::to_string(mochi_profile));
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
    for (const std::string f:{"model.glb","model.json","c_pvstel_blu.glb","c_pvstel_blu.json","c_pvstel_blu_actions.json","c_pvstel_blu_mochi.glb","c_pvstel_blu_mochi.json","c_pvstel_blu_mochi_actions.json"})
      if (!exists(game_dir+f)) missing+=" "+f;
    for (const std::string f:{"card.png","profile.json","roster_entry.json","request.json"}) if (!exists(staged_root+f)) missing+=" "+f;
    verdict(missing.empty(),"staged_files_present",missing.empty()?"preview_dir="+game_dir:"missing:"+missing);
  }
  {
    auto skin_check=[&](const std::string& glb,const std::vector<std::string>& want,std::string& joints) {
      const auto* m=load_glb(game_dir+glb,json::object());
      bool skinned=false;
      if (m) for (const auto& n:m->nodes) skinned|=!n.skin.empty();
      for (const auto& s:want) {
        bool has=false;
        if (m) for (const auto& n:m->nodes) has|=n.name==s;
        if (!has) joints+=" "+s;
      }
      return m && skinned;
    };
    std::string joints,mochi_joints;
    const bool body=skin_check("model.glb",{"head","near_hand","far_hand","collar"},joints);
    const bool panda=skin_check("c_pvstel_blu_mochi.glb",{"body","head","ear_l","ear_r","neckerchief","leg_fl"},mochi_joints);
    auto frames_of=[&](const json& acts,const std::string& c) {
      if (!acts.is_object() || !acts.contains("clips") || !acts["clips"].is_object() || !acts["clips"].contains(c)) return 0;
      const auto& k=acts["clips"][c];
      return k.is_object() && k.contains("keys") && k["keys"].is_array() && !k["keys"].empty()?k.value("frames",0):0;
    };
    const auto acts=read_json(res_path(game_dir+"c_pvstel_blu_actions.json"));
    const auto macts=read_json(res_path(game_dir+"c_pvstel_blu_mochi_actions.json"));
    std::vector<std::string> need={"idle","walk","run","jump","apex","fall","land","shield","parry","shield_break","charge","grab","hold","held","pummel",
      "ledge_attack","roll","dodge","spot","ledge_hang","ledge_climb","ledge_roll","ledge_jump","hurt","tumble","ko","revive","win","win_2","win_3","lose",
      "helpless","crouch","tilt_forward_point","tilt_up_point","heavy_down_solo","special_neutral_hold","special_neutral_charged","special_neutral_air",
      "special_neutral_fizzle","special_down_snack","special_down_hum","special_down_fizzle"};
    const std::vector<std::pair<std::string,int>> lengths={{"jab_1",14},{"jab_2",16},{"jab_3",26},{"dash_attack",36},{"tilt_up",24},{"tilt_forward",25},
      {"tilt_down",21},{"aerial_neutral",30},{"aerial_up",28},{"aerial_back",32},{"aerial_forward",36},{"aerial_down",44},{"heavy_forward",48},{"heavy_up",44},
      {"heavy_down",46},{"special_neutral",30},{"special_side",38},{"special_up",44},{"special_down",28},{"grab",32},{"pummel",12},{"throw_up",34},
      {"throw_forward",32},{"throw_back",40},{"throw_down",38},{"taunt_up",52},{"taunt_side",44},{"taunt_down",58},{"signature",96}};
    for (const auto& l:lengths) need.push_back(l.first);
    const std::vector<std::string> mochi_need={"idle","trot","curl","roll","uncurl","post_wait","post_ready","swat","hop_swat","ball_bump","belly_bump","belly_push",
      "rear_roll","back_bump","sit_on","flinch","bonk","nap","wake","snack","hum","taunt_up","taunt_side","taunt_down","win","signature"};
    std::string absent,wrong,mochi_absent;
    for (const auto& c:need) if (frames_of(acts,c)<=0) absent+=" "+c;
    for (const auto& c:mochi_need) if (frames_of(macts,c)<=0) mochi_absent+=" "+c;
    for (const auto& l:lengths) if (frames_of(acts,l.first)!=l.second) wrong+=" "+l.first+"="+std::to_string(frames_of(acts,l.first))+"/"+std::to_string(l.second);
    verdict(body && joints.empty() && absent.empty() && wrong.empty(),"model_skinned_clips_joints",
            "skinned="+std::to_string(body)+" joints="+(joints.empty()?std::string("4/4"):"missing:"+joints)+
            " clips="+(absent.empty()?std::to_string(need.size())+"/"+std::to_string(need.size()):"missing:"+absent)+" lengths="+(wrong.empty()?std::string("exact"):"wrong:"+wrong));
    verdict(panda && mochi_joints.empty() && mochi_absent.empty(),"mochi_model_skinned_clips","skinned="+std::to_string(panda)+" joints="+(mochi_joints.empty()?std::string("6/6"):"missing:"+mochi_joints)+
            " clips="+(mochi_absent.empty()?std::to_string(mochi_need.size())+"/"+std::to_string(mochi_need.size()):"missing:"+mochi_absent));
  }
  {
    const auto& features=record["versus"]["platform"].contains("features")?record["versus"]["platform"]["features"]:json::object();
    const bool on=features.contains("fighter_companion") && features["fighter_companion"].is_boolean() && features["fighter_companion"].get<bool>() && state.on("fighter_companion");
    verdict(on,"switch_on_fighter_companion_in_record",on?"on":"off or absent in the record");
  }

  const std::string card_id="../../../../../work/custom-fighters/pvstel_blu/staged/card";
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
    const float mx=a.pvs.placed?a.pvs.at.x:a.p.x;
    const float lo=std::min({a.p.x,b.p.x,mx}),hi=std::max({a.p.x,b.p.x,mx});
    state.camera={a.p.x+std::clamp((lo+hi)*.5f-a.p.x,-1.55f,1.55f),a.p.y+1.6f};
    state.view_width=6.45f;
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
  auto fresh=[](const Fighter& f){return PlatformFight::pvs_fresh(f.pvs);};
  auto pin=[&](Fighter& f,glm::vec2 to){f.p=to;f.v={};f.launch={};f.grounded=to.y<=.01f;};
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto settle=[&]{for (int i=0;i<160 && A().action!=Action::Neutral;++i) run(1,nullptr);};
  auto send=[&](int hold){run(1,[](int,Seat& in){in[0].special=true;});run(hold,[](int,Seat& in){in[0].special=true;});};
  auto ready=[&]{for (int i=0;i<160 && !(A().action==Action::Neutral && PlatformFight::pvs_ready(A().pvs));++i) run(1,nullptr);return PlatformFight::pvs_ready(A().pvs);};
  auto snap=[&](const std::string& name,bool rival) {
    const auto& a=A();
    const auto& b=B();
    float left=a.p.x-.7f,right=a.p.x+.7f,low=a.p.y,high=a.p.y+state.profiles[a.profile].height;
    if (a.pvs.placed) {left=std::min(left,a.pvs.at.x-.5f);right=std::max(right,a.pvs.at.x+.5f);low=std::min(low,a.pvs.at.y);}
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
    run(1,nullptr);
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

  auto capture_views=[&]() {
    arrange(9.f,false);
    run(30,nullptr);
    {
      auto& a=A();
      state.camera={a.p.x+.3f,a.p.y+1.63f};
      state.view_width=3.55f;
      verdict(a.action==Action::Neutral && shot("idle",false,false,true),"native_idle","neutral");
      state.view_width*=.94f;
    const bool front=shot("closeup",false,false,true);
      a.facing=-a.facing;
      run(2,nullptr);
      state.camera={a.p.x-.3f,a.p.y+1.63f};
      state.view_width=3.55f;
      const bool second=shot("second_angle",false,true,true);
      verdict(front && second,"native_closeup_second_angle","closeup="+std::to_string(front)+" second_angle="+std::to_string(second));
    }
    {
      arrange(3.2f,false);
      run(1,nullptr);
      send(0);const bool posted=ready();
      state.camera={A().p.x+(A().pvs.at.x-A().p.x)*.5f,A().p.y+1.63f};
      state.view_width=4.3f;
      verdict(posted && shot("gimmick",false,false,true),"native_gimmick","posted");
    }
  };
  if (std::filesystem::path(dir).filename()=="views-only") {
    capture_views();
    state.sound={};
    return failed.empty()?0:1;
  }
  film=true;
  int chain=0;
  trial("jab","Jab 1-3: Hood Tap, Mochi belly bump on the third",.6f,false,80,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,9) && A().pvs.bumps==1;return "chain="+std::to_string(chain)+" bumps="+std::to_string(A().pvs.bumps)+" "+pct();},true);
  trial("dash_attack","Dash attack: Sleeve Skid",2.2f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),
        landed(is(Action::Dash,0)),deals({6,4}),true);
  trial("tilt_up","Up tilt: Sleeve Lift (Mochi home)",.5f,false,40,nullptr,press_at(0,0,1,&Input::attack),landed(is(Action::Tilt,1)),deals({6}),true);
  trial("tilt_forward","Side tilt: Paw Poke, tip (Mochi home)",1.f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Tilt,0)),deals({7}),true);
  trial("tilt_down","Down tilt: Lace Flick",.9f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(is(Action::Tilt,2)),deals({4}),true);
  trial("aerial_neutral","Neutral air: Drawstring Whirl",.7f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(is(Action::Air,0)),deals({5,6}),true);
  trial("aerial_up","Up air: Sleeve Snap",.3f,true,40,[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+.7f};b.v.y=a.v.y;},press_at(0,0,1,&Input::attack),
        landed(is(Action::Air,3)),deals({6}),true);
  trial("aerial_back","Back air: Heel Shuffle",-1.f,true,44,nullptr,press_at(0,-1,0,&Input::attack),landed(is(Action::Air,2)),deals({10,6}),true);
  trial("aerial_forward","Forward air: Sneaker Swing, toe",1.1f,true,44,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Air,1)),deals({9,7}),true);
  trial("aerial_down","Down air: Cushion Drop, spike",.3f,true,70,[](Fighter& a,Fighter& b){a.p={0,1.f};a.v={};a.grounded=false;b.p={.1f,0};b.v={};b.grounded=true;},
        [&](int t,Seat& in){if (!t) {in[0].attack=true;in[0].y=-1;}if (A().action==Action::Air && A().frame<14) {A().p={0,1.f};A().v={};}},landed(is(Action::Air,4)),deals({8,5}),true);
  trial("heavy_forward","Side smash: Duo Shove, Mochi belly push",1.4f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(is(Action::Heavy,0)),deals({16,13}),true);
  trial("heavy_up","Up smash: Hood Up Hop",.4f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(is(Action::Heavy,1)),deals({12,9}),true);
  trial("heavy_down","Down smash: Twin Sweep, front",.9f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(is(Action::Heavy,2)),deals({10}),true);
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  const char* taunt_labels[]={"Side taunt: Wave and Bow (1)","Up taunt: Ear Circles (2)","Down taunt: Nap Break (3)"};
  const int taunt_total[]={44,52,58};
  for (int k:{1,0,2}) {
    int taunted=0;
    glm::vec2 rival_at{};
    trial(taunt_keys[k],taunt_labels[k],6.f,false,80,[&](Fighter&,Fighter& b){rival_at=b.p;},[&,k](int t,Seat& in){in[0].taunt=t==0?k+1:0;taunted+=A().action==Action::Taunt && A().variant==k;},
          [&,k]{return A().action==Action::Taunt && A().variant==k && A().frame>=24;},
          [&,k](bool& ok){ok=fresh(A()) && B().percent==0 && glm::length(B().p-rival_at)<.001f && std::abs(taunted-taunt_total[k])<=1;
            return "taunt_ticks="+std::to_string(taunted)+" want="+std::to_string(taunt_total[k]);},false);
  }
  bool rose_helpless=false;
  trial("special_up","Up special: Hood Hop",.5f,false,90,nullptr,[&](int t,Seat& in){if (!t) rose_helpless=false;rose_helpless|=A().helpless;in[0].special=!t;in[0].y=t?0:1;},
        landed(is(Action::Special,2)),[&](bool& ok){ok=same(B().percent,5) && rose_helpless;return pct()+" helpless="+std::to_string(rose_helpless);},true);
  trial("special_neutral","Neutral special: Stay Put, tap (Mochi rolls out and posts)",1.8f,false,60,nullptr,[&](int t,Seat& in){in[0].special=t==0;},
        [&]{return A().pvs.mode==1 && A().pvs.timer>=3;},[&](bool& ok){ok=same(B().percent,4) && A().pvs.mode==2 && A().pvs.roll_hits==1;
          return pct()+" mode="+std::to_string(A().pvs.mode)+" roll_hits="+std::to_string(A().pvs.roll_hits);},true);
  trial("special_side","Side special: Bamboo Pass, short toss (Mochi home)",1.6f,false,60,nullptr,press_at(0,1,0,&Input::special),
        [&]{return A().pvs.ball==1 && A().pvs.ball_t>=3;},deals({4}),true);
  int snack_total=0;
  trial("special_down","Down special: Snack (Mochi home, +6 stamina)",6.f,false,60,[&](Fighter& a,Fighter&){a.pvs.stamina=8;},[&](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;
          if (A().action==Action::Special && A().variant==3) snack_total=A().move.total;},
        [&]{return A().action==Action::Special && A().variant==3 && A().frame>=22;},[&](bool& ok){ok=A().pvs.snacks==1 && snack_total==44 && same(A().pvs.stamina,14) && B().percent==0 && A().pvs.snack>500;
          return "total="+std::to_string(snack_total)+" stamina="+num(A().pvs.stamina)+" snack_cooldown="+std::to_string(A().pvs.snack);},false);
  trial("grab","Grab: Sleeve Catch",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{return A().action==Action::Grab && A().caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);},true);
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const char* throw_labels[]={"Forward throw: Shoulder Roll","Back throw: Turn Around Toss","Up throw: Overhead Lift","Down throw: Cushion Press, Mochi sits on top"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1};
  const float throw_damage[]={6,8,6,6};
  int flipped=0;
  for (int d:{2,0,1,3}) {
    int facing=0;
    trial(throw_keys[d],throw_labels[d],.6f,false,80,nullptr,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];
            if (A().action==Action::Throw && A().frame==13) facing=A().facing;if (d==1 && A().action==Action::Throw && A().frame==16 && A().facing==-facing) flipped=1;},
          [&,d]{return A().action==Action::Throw && A().variant==d && A().frame>=(d==3?24:d==0?12:20);},[&,d](bool& ok){ok=same(B().percent,throw_damage[d]) && B().held_by<0 && (d!=1 || flipped);
            return pct()+" held_by="+std::to_string(B().held_by)+(d==1?" flipped_on_15="+std::to_string(flipped):"");},true);
  }
  std::vector<float> sig_hits;
  float sig_seen=0;
  trial("signature","Final Smash: Grove Roll",1.2f,false,120,[&](Fighter& a,Fighter&){a.meter=100;sig_hits.clear();sig_seen=0;},press_at(0,0,0,&Input::signature),
        [&]{if (B().percent>sig_seen+.01f) sig_hits.push_back(B().percent-sig_seen);sig_seen=B().percent;return A().action==Action::Signature && A().frame>=50;},
        [&](bool& ok){ok=sig_hits.size()==7 && same(B().percent,27) && same(A().meter,0);return pct()+" hits="+std::to_string(sig_hits.size())+" meter="+num(A().meter);},true);
  trial("pummel","Pummel: Hood Pat",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;}),deals({1.2f}),true);
  {
    arrange(3.2f,false);
    run(1,nullptr);
    int first=filmed;
    send(0);
    const bool posted=ready();
    pin(B(),{A().pvs.at.x+.75f,0.f});
    B().facing=-1;
    float before=B().percent;int hit_at=-1,pose_total=0,peak_cool=0;
    run(50,press_at(0,1,0,&Input::attack),[&](int t){if (hit_at<0 && B().percent>before+.01f) hit_at=t;if (A().action==Action::Tilt) pose_total=A().move.total;peak_cool=std::max(peak_cool,A().pvs.cool);});
    const float dealt=B().percent-before;
    const int cool=A().pvs.cool;
    verdict(peak_cool==45,"relay_cooldown","peak="+std::to_string(peak_cool));
    segment("relay_side",first,"Stay Put, then side tilt: Mochi swats from the post (right click, then D + left click)");
    verdict(posted && between(float(hit_at),15,17) && same(dealt,6) && pose_total==20 && A().pvs.relay_hits==1 && between(float(cool),25,45),"gimmick_side_tilt_relay_from_mochi",
            "posted="+std::to_string(posted)+" hit_tick="+std::to_string(hit_at)+" dealt="+num(dealt)+" pose_total="+std::to_string(pose_total)+" cool="+std::to_string(cool));
    arrange(3.2f,false);
    run(1,nullptr);
    first=filmed;
    send(0);
    ready();
    before=B().percent;hit_at=-1;
    run(50,[&](int t,Seat& in){B().p={A().pvs.at.x+.1f,A().pvs.at.y+.5f};B().v={};B().grounded=false;if (!t) {in[0].attack=true;in[0].y=1;}},
        [&](int t){if (hit_at<0 && B().percent>before+.01f) hit_at=t;});
    segment("relay_up",first,"Stay Put, then up tilt: Mochi hops and swats (right click, then W + left click)");
    verdict(between(float(hit_at),17,19) && same(B().percent-before,5) && A().pvs.relay_hits==1,"gimmick_up_tilt_relay_from_mochi","hit_tick="+std::to_string(hit_at)+" dealt="+num(B().percent-before));
    arrange(5.f,false);
    run(1,nullptr);
    first=filmed;
    send(40);
    const bool posted_far=ready();
    const float post=A().pvs.at.x-A().p.x;
    pin(B(),{A().p.x+post*.5f,0.f});
    B().facing=-1;
    before=B().percent;
    run(50,[&](int t,Seat& in){if (!t) {in[0].special=true;in[0].x=1;}if (t<48) pin(B(),{A().p.x+post*.5f,0.f});});
    const float pass=B().percent-before;
    segment("pass_crossfire",first,"Charged Stay Put, then Bamboo Pass bounces off Mochi (hold right click, then D + right click)");
    verdict(posted_far && post>3.f && same(pass,9) && A().pvs.bumps==1 && A().pvs.ball_hits==2,"gimmick_pass_bounces_off_mochi",
            "post_gap="+num(post)+" dealt="+num(pass)+" bumps="+std::to_string(A().pvs.bumps)+" ball_hits="+std::to_string(A().pvs.ball_hits));
    settle();
    first=filmed;
    const bool still=A().pvs.mode==2;
    pin(B(),{A().p.x+(A().pvs.at.x-A().p.x)*.5f,0.f});
    before=B().percent;
    int turn=-1;
    run(70,[&](int t,Seat& in){if (!t) {in[0].special=true;in[0].y=-1;}},[&](int t){if (turn<0 && A().pvs.mode==4) turn=t;});
    segment("call_home",first,"Come Along: whistle, Mochi rolls home through the rival (S + right click)");
    verdict(still && between(float(turn),17,19) && same(B().percent-before,5) && A().pvs.mode==0 && A().pvs.call_hits==1,"gimmick_come_along_rolls_home_5",
            "turn_tick="+std::to_string(turn)+" dealt="+num(B().percent-before)+" mode="+std::to_string(A().pvs.mode));
    arrange(6.f,false);
    run(5,nullptr);
    first=filmed;
    PlatformFight::pvs_hurt(state,0,11,1);
    const bool bonked=A().pvs.mode==5;
    run(40,nullptr);
    const bool napping=A().pvs.mode==6&&shot("sleep",false,false,true);
    int nap_ticks=0;
    run(1,[](int,Seat& in){in[0].special=true;in[0].y=-1;});
    nap_ticks=41-36;
    const bool humming=A().action==Action::Special && A().pvs.down==3;
    for (int i=0;i<400 && A().pvs.mode==6;++i) {run(1,nullptr);++nap_ticks;}
    for (int i=0;i<300 && A().pvs.mode!=0;++i) run(1,nullptr);
    segment("bonk_nap_hum",first,"An 11% hit bonks Mochi to nap; Hum wakes it 60 frames sooner (S + right click)");
    verdict(bonked && napping && humming && A().pvs.hums==1 && between(float(nap_ticks),238,242) && A().pvs.mode==0 && same(A().pvs.stamina,8),"gimmick_bonk_nap_300_hum_minus_60",
            "bonked="+std::to_string(bonked)+" hum="+std::to_string(humming)+" nap_ticks="+std::to_string(nap_ticks)+" stamina_home="+num(A().pvs.stamina));
  }
  film=false;

  {
    for(int j=0;j<2;++j){
      arrange(8.f,false);
      run(5,press_at(0,0,0,&Input::special));
      run(1,[&](int,Seat& in){if(j)in[0].jump=true;else in[0].shield=true;});
      const int left=A().pvs.lock;
      const bool stopped=A().action!=Action::Special&&A().pvs.mode==0;
      run(24,nullptr);
      verdict(stopped&&left==24&&!A().pvs.lock,j?"jump_cancel_send":"shield_cancel_send","lock="+std::to_string(left));
    }
    arrange(8.f,false);
    run(1,nullptr);A().pvs.mode=2;A().pvs.at=A().p+glm::vec2(2,0);
    run(5,press_at(0,0,-1,&Input::special));
    run(1,press_at(0,0,0,&Input::jump));
    verdict(A().pvs.call_lock==24&&A().pvs.mode==2&&!A().pvs.lock,"jump_cancel_call","lock="+std::to_string(A().pvs.call_lock));
    arrange(8.f,false);A().meter=100;A().pvs.mode=6;A().pvs.timer=220;
    run(2,press_at(0,0,0,&Input::signature));
    verdict(A().move.start==57&&A().move.total==126&&A().pvs.mode==0,"nap_grove_start","start="+std::to_string(A().move.start)+" total="+std::to_string(A().move.total));
    using PlatformFight::grove_guard;
    verdict(!grove_guard(7,0)&&grove_guard(8,0)&&grove_guard(90,0)&&!grove_guard(91,0)&&!grove_guard(37,30)&&grove_guard(38,30),"grove_guard_window","8..90 after wake");
  }
  struct Want { int s,a,t; float d,b,g,ang; };
  struct Row { std::string key; Action act; int var; bool air; int x,y; bool Input::*button; Want w; };
  const std::vector<Row> rows={
    {"dash_attack",Action::Dash,0,false,1,0,&Input::attack,{7,6,36,6,6,6,50}},
    {"tilt_up",Action::Tilt,1,false,0,1,&Input::attack,{6,4,24,6,5,7,85}},
    {"tilt_forward",Action::Tilt,0,false,1,0,&Input::attack,{7,3,25,5,4,6,38}},
    {"tilt_down",Action::Tilt,2,false,0,-1,&Input::attack,{5,3,21,4,4,2,72}},
    {"aerial_neutral",Action::Air,0,true,0,0,&Input::attack,{5,6,30,5,4,5,45}},
    {"aerial_up",Action::Air,3,true,0,1,&Input::attack,{6,3,28,6,5,7,90}},
    {"aerial_back",Action::Air,2,true,-1,0,&Input::attack,{8,3,32,10,6,9,45}},
    {"aerial_forward",Action::Air,1,true,1,0,&Input::attack,{8,4,36,7,5,8,42}},
    {"aerial_down",Action::Air,4,true,0,-1,&Input::attack,{14,4,44,8,5,6,-90}},
    {"heavy_forward",Action::Heavy,0,false,1,0,&Input::heavy,{16,3,48,13,7,9,38}},
    {"heavy_up",Action::Heavy,1,false,0,1,&Input::heavy,{12,5,44,12,7,9,88}},
    {"heavy_down",Action::Heavy,2,false,0,-1,&Input::heavy,{12,3,46,10,6,8,32}},
    {"special_up",Action::Special,2,true,0,1,&Input::special,{8,10,44,5,6,8,84}},
    {"special_neutral",Action::Special,0,false,0,0,&Input::special,{14,8,30,4,3,2,25}},
    {"special_side",Action::Special,1,false,1,0,&Input::special,{12,15,38,4,3,0,30}},
    {"special_down",Action::Special,3,false,0,-1,&Input::special,{20,0,44,0,0,0,0}},
    {"grab",Action::Grab,-1,false,0,0,&Input::grab,{7,2,32,0,0,0,0}},
    {"signature",Action::Signature,-1,false,0,0,&Input::signature,{27,54,96,9,7,8,50}}};
  for (const auto& r:rows) {
    arrange(14.f,false);
    run(1,nullptr);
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
    verdict(fields[0][0]==3 && fields[0][2]==14 && fields[1][0]==4 && fields[1][2]==16 && fields[2][0]==6 && fields[2][1]==3 && fields[2][2]==26,"frames_jab_1_2_3",
            "jab_1="+std::to_string(fields[0][0])+"/"+std::to_string(fields[0][1])+"/"+std::to_string(fields[0][2])+" jab_2="+std::to_string(fields[1][0])+"/"+
            std::to_string(fields[1][2])+" jab_3="+std::to_string(fields[2][0])+"/"+std::to_string(fields[2][1])+"/"+std::to_string(fields[2][2]));
  }
  {
    const int ts[4][2]={{12,32},{17,40},{15,34},{18,38}};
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
    arrange(8.f,false);
    run(1,nullptr);
    int launch=-1,rdy=-1,free=-1;
    run(90,press_at(0,0,0,&Input::special),[&](int t){if (launch<0 && A().pvs.mode==1) launch=t+1;if (rdy<0 && PlatformFight::pvs_ready(A().pvs)) rdy=t+1;
      if (free<0 && t>2 && A().action!=Action::Special) free=t+1;});
    verdict(between(float(launch),13,15) && between(float(rdy),29,31) && between(float(free),29,31),"gimmick_tap_send_launch_14_ready_30_free_30",
            "launch="+std::to_string(launch)+" ready="+std::to_string(rdy)+" free="+std::to_string(free));
    arrange(10.f,false);
    run(1,nullptr);
    launch=rdy=free=-1;
    const float from=A().pvs.at.x;
    run(110,[](int t,Seat& in){in[0].special=t<40;},[&](int t){if (launch<0 && A().pvs.mode==1) launch=t+1;if (rdy<0 && PlatformFight::pvs_ready(A().pvs)) rdy=t+1;
      if (free<0 && t>2 && A().action!=Action::Special) free=t+1;});
    const float rolled=A().pvs.at.x-from;
    verdict(between(float(launch),43,45) && between(float(rdy),75,77) && between(float(free),59,61) && between(rolled,3.5f,3.7f),"gimmick_charged_send_launch_44_ready_76_free_60_far_3_6",
            "launch="+std::to_string(launch)+" ready="+std::to_string(rdy)+" free="+std::to_string(free)+" rolled="+num(rolled));
  }
  {
    arrange(6.f,false);
    run(3,nullptr);
    PlatformFight::pvs_hurt(state,0,10,1);
    const bool light=A().pvs.mode==0 && same(A().pvs.stamina,6) && A().pvs.flinch>0;
    arrange(6.f,false);
    run(3,nullptr);
    PlatformFight::pvs_hurt(state,0,11,1);
    const bool heavy=A().pvs.mode==5 && A().pvs.bonks==1;
    verdict(light && heavy,"gimmick_10_flinches_11_bonks","flinch_10="+std::to_string(light)+" bonk_11="+std::to_string(heavy));
    arrange(3.f,false);
    run(2,nullptr);
    pin(B(),{A().pvs.at.x+.55f,0.f});
    B().facing=-1;
    run(30,[](int t,Seat& in){in[1].attack=t==0;});
    verdict(A().pvs.stamina<16 && A().pvs.flinches+A().pvs.bonks>=1,"gimmick_rival_attack_drains_mochi","stamina="+num(A().pvs.stamina)+" flinches="+std::to_string(A().pvs.flinches)+" "+pct());
    arrange(6.f,false);
    run(2,nullptr);
    A().pvs.stamina=12;A().pvs.quiet=0;
    run(200,nullptr);
    verdict(same(A().pvs.stamina,16),"gimmick_home_regen_1_per_20_after_90","stamina="+num(A().pvs.stamina));
  }
  {
    arrange(.6f,false);
    run(2,nullptr);
    PlatformFight::pvs_hurt(state,0,11,1);
    run(40,nullptr);
    const bool nap=A().pvs.mode==6;
    pin(B(),{A().p.x+.6f,0.f});
    chain=0;
    run(80,[&](int t,Seat& in){in[0].attack=t%6==0 && !(chain&4);},[&](int){if (A().action==Action::Jab) chain|=1<<std::clamp(A().variant,0,2);});
    const float jab=B().percent;
    settle();
    pin(B(),{A().p.x+1.6f,0.f});
    float before=B().percent;
    run(50,press_at(0,1,0,&Input::special));
    const float toss=B().percent-before;
    settle();
    int total=0;
    run(20,press_at(0,0,0,&Input::special),[&](int){if (A().action==Action::Special) total=std::max(total,A().move.total);});
    verdict(nap && chain==7 && same(jab,7) && same(toss,3) && total==14 && A().pvs.nsp==0,"gimmick_nap_solo_kit","nap="+std::to_string(nap)+" jab="+num(jab)+" toss="+num(toss)+" neutral_total="+std::to_string(total));
  }
  {
    arrange(8.f,false);
    run(1,nullptr);
    send(0);
    ready();
    int oldest=0;bool walked=false;
    for (int i=0;i<700 && A().pvs.mode!=0;++i) {run(1,nullptr);oldest=std::max(oldest,A().pvs.age);walked|=A().pvs.mode==3;}
    verdict(between(float(oldest),419,421) && walked && A().pvs.expired==1 && A().pvs.mode==0,"gimmick_post_expires_420_walks_home","oldest_age="+std::to_string(oldest)+" walked="+std::to_string(walked));
  }
  {
    arrange(14.f,false);
    run(1,nullptr);
    float peak=0;
    run(1,press_at(0,0,1,&Input::special));
    run(60,nullptr,[&](int){peak=std::max(peak,A().p.y);});
    arrange(14.f,false);
    run(1,nullptr);
    send(0);
    ready();
    pin(A(),{A().pvs.at.x-.8f,0.f});
    A().facing=1;
    float boosted=0;
    run(1,press_at(0,0,1,&Input::special));
    const bool boost=A().pvs.boost;
    run(60,nullptr,[&](int){boosted=std::max(boosted,A().p.y);});
    verdict(boost && boosted>peak+.25f,"gimmick_hood_hop_higher_beside_posted_mochi","plain_peak="+num(peak)+" boosted_peak="+num(boosted));
  }
  {
    arrange(6.f,false);
    run(1,nullptr);
    float right=-1e9f;
    for (const auto& g:state.arenas[state.arena].ground) right=std::max(right,g.right);
    pin(A(),{right-1.f,0.f});
    A().facing=1;
    run(1,nullptr);
    send(40);
    for (int i=0;i<120 && A().pvs.mode!=2;++i) run(1,nullptr);
    verdict(A().pvs.mode==2 && A().pvs.at.x<=right-.19f && A().pvs.at.y>-.05f,"gimmick_roll_stops_at_ledge","mochi_x="+num(A().pvs.at.x)+" ledge="+num(right));
  }
  {
    arrange(14.f,false);
    run(1,nullptr);
    run(1,[](int,Seat& in){in[0].special=true;in[0].y=-1;});
    settle();
    run(1,[](int,Seat& in){in[0].special=true;in[0].y=-1;});
    const bool fizzle=A().action==Action::Special && A().pvs.down==4 && A().move.total==14;
    verdict(A().pvs.snacks==1 && fizzle,"gimmick_snack_cooldown_600","snacks="+std::to_string(A().pvs.snacks)+" second_is_fizzle="+std::to_string(fizzle));
  }
  {
    const auto kept_flags=state.flags;
    state.flags["fighter_companion"]=false;
    arrange(.6f,false);
    run(1,nullptr);
    chain=0;
    run(80,[&](int t,Seat& in){in[0].attack=t%6==0 && !(chain&4);},[&](int){if (A().action==Action::Jab) chain|=1<<std::clamp(A().variant,0,2);});
    const float jab=B().percent;
    settle();
    run(1,press_at(0,0,0,&Input::special));
    const bool solo=A().action==Action::Special && A().pvs.nsp==3 && A().move.total==14;
    settle();
    run(1,[](int,Seat& in){in[0].special=true;in[0].y=-1;});
    const bool no_snack=A().action==Action::Special && A().pvs.down==4;
    verdict(same(jab,7) && solo && no_snack && A().pvs.mode==0,"switch_off_fighter_companion","jab="+num(jab)+" neutral_pose="+std::to_string(solo)+" down_fizzle="+std::to_string(no_snack));
    state.flags=kept_flags;
    verdict(verdicts.value("gimmick_side_tilt_relay_from_mochi",false) && verdicts.value("gimmick_pass_bounces_off_mochi",false),"switch_on_fighter_companion","relay and pass checks passed with the record switch on");
  }
  {
    arrange(8.f,false);
    run(1,nullptr);
    send(0);
    ready();
    const int before=A().pvs.mode;
    const int stock=A().stock;
    for (int i=0;i<400 && A().stock==stock;++i) {pin(A(),{0,-60.f});A().grounded=false;run(1,nullptr);}
    run(2,nullptr);
    verdict(before==2 && A().stock==stock-1 && fresh(A()),"stock_reset_returns_mochi_home","before="+std::to_string(before)+" stock="+std::to_string(stock)+">"+std::to_string(A().stock)+
            " mode_after="+std::to_string(A().pvs.mode)+" stamina="+num(A().pvs.stamina));
  }
  {
    arrange(8.f,false);
    run(1,nullptr);
    send(0);
    ready();
    const bool set=A().pvs.mode==2;
    B().stock=1;
    for (int t=0;t<240 && state.screen==Screen::Match;++t) {B().p={0,-60.f};B().v={};B().grounded=false;run(1,nullptr);}
    verdict(set && state.screen==Screen::Results && fresh(A()) && fresh(B()),"match_end_clears_pvstel_state","set_before="+std::to_string(set)+" screen="+std::to_string(int(state.screen)));
  }
  capture_views();

  state.rules.stocks=2;
  state.rules.minutes=4;
  state.choices[0]=hero;
  state.choices[1]=0;
  state.levels[0]=6;
  state.levels[1]=6;
  state.start();
  game.ai=true;
  film=true;
  int sends=0,uses=0,match_frames=0,match_ticks=0,last_sends=0,last_uses=0;
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& c=state.fighters[0].pvs;
    const int u=c.relays+c.passes+c.calls+c.snacks+c.hums;
    sends+=std::max(0,c.sends-last_sends);uses+=std::max(0,u-last_uses);
    last_sends=c.sends;last_uses=u;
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
  if(ended){
    const int team=state.winner,remaining=state.results;
    state.winner=state.fighters[0].team;state.results=100;
    const bool captured=shot("victory_fixture",true);
    state.winner=team;state.results=remaining;
    verdict(captured,"victory_fixture","forced winning team for visual inspection");
  }
  verdict(ended && result_shot && match_frames>0,"full_match_to_results","ticks="+std::to_string(state.ticks)+" winner="+std::to_string(state.winner)+" frames="+std::to_string(match_frames));
  verdict(ended && fresh(state.fighters[0]) && fresh(state.fighters[1]),"cpu_match_end_pvstel_state_clear","ended="+std::to_string(ended));
  verdict(sends>0 && uses>0,"cpu_match_uses_mochi_kit","sends="+std::to_string(sends)+" relay_pass_call_snack_hum="+std::to_string(uses)+" input=State::bot only, no injected state");
  match=json{{"ticks",state.ticks},{"winner",state.winner},{"sends",sends},{"uses",uses},{"frames",match_frames}};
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
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_pvstel_blu";});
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
    verdict(live && id_of(0)=="c_pvstel_blu" && fresh(A()) && player_shot,"select_player_by_id_starts_match","tile="+std::to_string(tile)+" seat0="+id_of(0));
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
    verdict(live && id_of(1)=="c_pvstel_blu" && acted>0 && moved>.5f,"select_cpu_by_id_acts","seat1="+id_of(1)+" action_ticks="+std::to_string(acted)+" moved="+num(moved));
    bool scene=false,paused=false,quit=false,clean=false,again=false,clean_next=false,post_next=false;
    if (live && state.screen==Screen::Match) {
      run(30,nullptr);
      pin(A(),{-3.f,0.f});
      pin(B(),{4.5f,0.f});
      A().facing=1;
      for (int i=0;i<120 && (A().action!=Action::Neutral || A().stun>0 || !A().grounded);++i) run(1,nullptr);
      send(0);
      run(30,nullptr);
      scene=A().pvs.mode!=0;
      PlatformFight::escape(game);
      paused=state.screen==Screen::Paused;
      for (int i=0;i<4 && paused;++i) press(SDL_SCANCODE_DOWN);
      if (paused) press(SDL_SCANCODE_RETURN);
      quit=state.screen==Screen::Title;
      clean=quit && fresh(state.fighters[0]) && fresh(state.fighters[1]);
      again=quit && to_roster();
      const bool next_live=again && state.choices[0]==want && to_match();
      clean_next=next_live && fresh(A()) && fresh(B());
      if (next_live) {run(10,nullptr);A().facing=1;pin(B(),{A().p.x+6.f,0.f});send(0);run(30,nullptr);post_next=A().pvs.mode==2;}
    }
    verdict(scene && paused && quit && clean && again && clean_next && post_next,"pause_exit_clears_pvstel_state","post_before="+std::to_string(scene)+" paused="+std::to_string(paused)+
            " title="+std::to_string(quit)+" clear="+std::to_string(clean)+" next_clear="+std::to_string(clean_next)+" next_post="+std::to_string(post_next));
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
    verdict(saved&&contact==19&&std::abs(B().percent-9)<.01f,"rear_sweep","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  {
    arrange(-.94f,false);
    run(1,nullptr);
    send(0);ready();
    int contact=-1;
    bool saved=false;
    run(48,press_at(0,0,-1,&Input::heavy),[&](int){
      if(contact<0&&B().percent>.01f){
        contact=A().frame;
        saved=shot("solo_rear",false,false,true);
      }
    });
    verdict(saved&&contact==22&&std::abs(B().percent-8)<.01f,"solo_rear","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  {
    bool intercepted=false;
    for(float gap:{3.2f,3.8f,4.4f,5.f,5.6f,6.2f,6.8f,7.4f,8.f,8.6f}){
      arrange(gap,false);run(1,nullptr);
      send(0);ready();
      bool flight=false;
      run(110,[](int t,Seat& in){in[1].special=t==0;},[&](int){
        for(const auto& o:state.objects)if(o.owner==1&&o.life>0)flight=true;
        if(!intercepted&&flight&&A().pvs.flinches&&A().percent==0){
          state.camera={A().pvs.at.x,1.1f};state.view_width=4.8f;
          intercepted=shot("projectile_intercept",false,false,true);
          plog<<"projectile gap="<<gap<<" stamina="<<A().pvs.stamina<<" fighter="<<A().percent<<"\n";
        }
      });
      if(intercepted)break;
    }
    verdict(intercepted,"posted_projectile","rival neutral special against posted Mochi");
  }
  return finish();
}
