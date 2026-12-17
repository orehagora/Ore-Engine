if (fixture=="kei_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_up","tilt_forward","tilt_down","aerial_neutral","aerial_up","aerial_back","aerial_forward",
    "aerial_down","heavy_forward","heavy_up","heavy_down","taunt_up","taunt_side","taunt_down","special_up","special_neutral","special_side",
    "special_down","grab","throw_up","throw_forward","throw_back","throw_down","signature","pummel"};
  const std::string staged_root="res://work/custom-fighters/keitoesque/staged/";
  const std::string game_dir=staged_root+"game/";
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv"),video_rows(dir+"/video_segments.tsv"),sheet_rows(dir+"/capture_frames.tsv");
  if (!plog || !ptsv || !video_rows) return std::puts("FAIL c_keitoesque proof could not open proof.log"),2;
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
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_keitoesque "+name+" "+detail;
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
    const json out={{"id","c_keitoesque"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",caps},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"preview_dir",game_dir},
      {"match",match},{"video_segments",segs}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_keitoesque proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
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
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_keitoesque") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  const auto profile_file=read_json(res_path(staged_root+"profile.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_1bb958e80791fa9bef8f0fcc/request.json"));
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="keitoesque";});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("id",std::string())=="keitoesque" && entry.value("profile",std::string())=="c_keitoesque" && entry.value("staged",false) &&
                    entry.value("page",0)==2 && entry.value("slot",0)==7;
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    const float want_reach[]={.96f,1.22f,1.15f,1.34f,1.f,1.18f,1.f};
    bool reach_ok=true;
    for (int k=0;k<7;++k) reach_ok&=same(p.reach[k],want_reach[k]);
    const float want_spec[4][8]={{14,20,38,1.f,4,4,5,45},{9,4,38,1.1f,5,5,7,40},{8,18,54,1.05f,3,6,8,80},{12,0,30,0,0,0,0,0}};
    bool spec_ok=true;
    for (int k=0;k<4;++k) {
      const auto& m=p.specials[k];
      spec_ok&=m.start==int(want_spec[k][0]) && m.active==int(want_spec[k][1]) && m.total==int(want_spec[k][2]) && same(m.reach,want_spec[k][3]) &&
               same(m.impact.damage,want_spec[k][4]) && same(m.impact.base,want_spec[k][5]) && same(m.impact.growth,want_spec[k][6]) && same(m.impact.angle,want_spec[k][7]);
    }
    verdict(hero==1 && p.rigged && p.fortune && same(p.weight,88) && same(p.height,1.64f) && same(p.width,.72f) && same(p.run,6.6f) && same(p.tempo,1) && p.jumps==1 &&
            reach_ok && spec_ok && p.name=="keitoesque" && p.moveset.empty(),
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" width="+num(p.width)+
            " run="+num(p.run)+" jumps="+std::to_string(p.jumps)+" reach="+std::to_string(reach_ok)+" specials="+std::to_string(spec_ok)+" rigged="+std::to_string(p.rigged)+
            " fortune="+std::to_string(p.fortune));
  } else verdict(false,"staged_profile_loaded","c_keitoesque missing from the private fixture");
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
    for (const std::string f:{"model.glb","model.json","c_keitoesque.glb","c_keitoesque.json","c_keitoesque_actions.json","c_keitoesque_orb.glb","c_keitoesque_card_star.glb",
         "c_keitoesque_card_crescent.glb","c_keitoesque_card_eye.glb","c_keitoesque_card_key.glb","c_keitoesque_card_tower.glb","c_keitoesque_card_wheel.glb"})
      if (!exists(game_dir+f)) missing+=" "+f;
    for (const std::string f:{"card.png","profile.json","roster_entry.json","request.json"}) if (!exists(staged_root+f)) missing+=" "+f;
    verdict(missing.empty(),"staged_files_present",missing.empty()?"preview_dir="+game_dir:"missing:"+missing);
  }
  {
    const auto* m=load_glb(game_dir+"model.glb",json::object());
    bool skinned=false;
    std::string joints;
    if (m) for (const auto& n:m->nodes) skinned|=!n.skin.empty();
    for (const std::string s:{"head","near_hand","far_hand","chest"}) {
      bool has=false;
      if (m) for (const auto& n:m->nodes) has|=n.name==s;
      if (!has) joints+=" "+s;
    }
    auto frames_of=[&](const json& acts,const std::string& c) {
      if (!acts.is_object() || !acts.contains("clips") || !acts["clips"].is_object() || !acts["clips"].contains(c)) return 0;
      const auto& k=acts["clips"][c];
      return k.is_object() && k.contains("keys") && k["keys"].is_array() && !k["keys"].empty()?k.value("frames",0):0;
    };
    const auto acts=read_json(res_path(game_dir+"c_keitoesque_actions.json"));
    std::vector<std::string> need={"idle","walk","run","jump","apex","fall","land","shield","parry","shield_break","charge","grab","hold","held","pummel",
      "ledge_attack","roll","dodge","spot","ledge_hang","ledge_climb","ledge_roll","ledge_jump","hurt","tumble","ko","revive","win","win_2","win_3","lose",
      "helpless","crouch","special_neutral_dry","special_down_read","signature_miss"};
    const std::vector<std::pair<std::string,int>> lengths={{"jab_1",14},{"jab_2",16},{"jab_3",26},{"dash_attack",36},{"tilt_up",24},{"tilt_forward",26},
      {"tilt_down",20},{"aerial_neutral",34},{"aerial_up",28},{"aerial_back",34},{"aerial_forward",36},{"aerial_down",42},{"heavy_forward",48},{"heavy_up",46},
      {"heavy_down",44},{"special_neutral_star",36},{"special_neutral_crescent",38},{"special_neutral_eye",40},{"special_neutral_key",34},{"special_neutral_tower",44},
      {"special_neutral_wheel",30},{"special_side",38},{"special_up",54},{"special_down",30},{"grab",32},{"pummel",14},{"throw_up",34},
      {"throw_forward",30},{"throw_back",40},{"throw_down",38},{"taunt_up",66},{"taunt_side",54},{"taunt_down",60},{"signature",130}};
    for (const auto& l:lengths) need.push_back(l.first);
    std::string absent,wrong;
    for (const auto& c:need) if (frames_of(acts,c)<=0) absent+=" "+c;
    for (const auto& l:lengths) if (frames_of(acts,l.first)!=l.second) wrong+=" "+l.first+"="+std::to_string(frames_of(acts,l.first))+"/"+std::to_string(l.second);
    verdict(m && skinned && joints.empty() && absent.empty() && wrong.empty(),"model_skinned_clips_joints",
            "skinned="+std::to_string(skinned)+" joints="+(joints.empty()?std::string("4/4"):"missing:"+joints)+
            " clips="+(absent.empty()?std::to_string(need.size())+"/"+std::to_string(need.size()):"missing:"+absent)+" lengths="+(wrong.empty()?std::string("exact"):"wrong:"+wrong));
  }
  {
    const auto& features=record["versus"]["platform"].contains("features")?record["versus"]["platform"]["features"]:json::object();
    const bool on=features.contains("fortune_queue") && features["fortune_queue"].is_boolean() && features["fortune_queue"].get<bool>() && state.on("fortune_queue");
    verdict(on,"switch_on_fortune_queue_in_record",on?"on":"off or absent in the record");
  }
  {
    PlatformFight::KeiState k{};
    PlatformFight::kei_deal(k,0);
    bool perm=true,repeat_ok=true;
    int seen[6][6]={},prev_close=-1,minimum=99,maximum=0;
    int last_at[6];
    for (int& v:last_at) v=-1;
    for (int r=0;r<3000;++r) {
      int mask=0,read[6];
      for (int j=0;j<6;++j) {read[j]=PlatformFight::kei_pop(k);mask|=1<<read[j];++seen[read[j]][j];}
      perm&=mask==63;
      if (r && read[0]==prev_close) repeat_ok=false;
      prev_close=read[5];
      for (int j=0;j<6;++j) {
        const int at=r*6+j;
        if (last_at[read[j]]>=0) {minimum=std::min(minimum,at-last_at[read[j]]);maximum=std::max(maximum,at-last_at[read[j]]);}
        last_at[read[j]]=at;
      }
    }
    bool even=true;
    for (auto& row:seen) for (int v:row) even&=between(float(v),380,620);
    verdict(perm && repeat_ok && even && minimum>=2 && maximum<=11,"gimmick_reading_one_each_no_repeat_opener",
            "readings=3000 each_once="+std::to_string(perm)+" opener_not_closer="+std::to_string(repeat_ok)+" positions_even="+std::to_string(even)+
            " gap="+std::to_string(minimum)+".."+std::to_string(maximum));
  }

  const std::string card_id="../../../../../work/custom-fighters/keitoesque/staged/card";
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
    const float mx=a.kei.has_orb?a.kei.orb.x:a.p.x;
    const float lo=std::min({a.p.x,b.p.x,mx}),hi=std::max({a.p.x,b.p.x,mx});
    state.camera={std::clamp((lo+hi)*.5f,-7.f,7.f),1.6f+std::max(0.f,std::min(a.p.y,b.p.y))*.6f};
    state.view_width=7.25f;
    state.camera={a.p.x+std::clamp((hi+lo)*.5f-a.p.x,-1.15f,1.15f),a.p.y+1.55f};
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
  auto fresh=[](const Fighter& f){return PlatformFight::kei_fresh(f.kei);};
  auto pin=[&](Fighter& f,glm::vec2 to){f.p=to;f.v={};f.launch={};f.grounded=to.y<=.01f;};
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto settle=[&]{for (int i=0;i<200 && A().action!=Action::Neutral;++i) run(1,nullptr);};
  auto top=[&](int kind){auto& c=A().kei;PlatformFight::kei_deal(c,0);for (int k=1;k<c.qn;++k) if (c.q[k]==kind) {std::swap(c.q[0],c.q[k]);break;}};
  auto snap=[&](const std::string& name,bool rival) {
    const auto& a=A();
    const auto& b=B();
    float left=a.p.x-.7f,right=a.p.x+.7f,low=a.p.y,high=a.p.y+state.profiles[a.profile].height+.9f;
    if (a.kei.has_orb) {left=std::min(left,a.kei.orb.x-.4f);right=std::max(right,a.kei.orb.x+.4f);}
    for (const auto& k:a.kei.cards) if (k.kind>=0) {left=std::min(left,k.p.x-.4f);right=std::max(right,k.p.x+.4f);}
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
  auto flying=[&]{for (const auto& k:A().kei.cards) if (k.kind>=0) return true;return false;};

  film=true;
  int chain=0;
  trial("jab","Jab 1-3: Flick (card taps and slap)",.6f,false,80,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,7);return "chain="+std::to_string(chain)+" "+pct();},true);
  trial("dash_attack","Dash attack: Slip Past",2.2f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),
        landed(is(Action::Dash,0)),deals({6,3}),true);
  trial("tilt_up","Up tilt: Overhand Deal",.5f,false,40,nullptr,press_at(0,0,1,&Input::attack),landed(is(Action::Tilt,1)),deals({6}),true);
  trial("tilt_forward","Side tilt: Long Deal, tip",1.f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Tilt,0)),deals({8}),true);
  trial("tilt_down","Down tilt: Low Deal",.9f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(is(Action::Tilt,2)),deals({4}),true);
  trial("aerial_neutral","Neutral air: Card Wheel",.7f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(is(Action::Air,0)),deals({5,3}),true);
  trial("aerial_up","Up air: Overhead Fan",.3f,true,40,[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+.7f};b.v.y=a.v.y;},press_at(0,0,1,&Input::attack),
        landed(is(Action::Air,3)),deals({6}),true);
  trial("aerial_back","Back air: Parting Card",-1.f,true,44,nullptr,press_at(0,-1,0,&Input::attack),landed(is(Action::Air,2)),deals({10,6}),true);
  trial("aerial_forward","Forward air: Pair Deal, two cards",1.f,true,44,[](Fighter& a,Fighter& b){b.v.y=a.v.y;},press_at(0,1,0,&Input::attack),landed(is(Action::Air,1)),deals({9,4,5}),true);
  trial("aerial_down","Down air: Plunging Ace, spike",.3f,true,70,[](Fighter& a,Fighter& b){a.p={0,1.f};a.v={};a.grounded=false;b.p={.1f,0};b.v={};b.grounded=true;},
        [&](int t,Seat& in){if (!t) {in[0].attack=true;in[0].y=-1;}if (A().action==Action::Air && A().frame<13) {A().p={0,1.f};A().v={};}},landed(is(Action::Air,4)),deals({11,7}),true);
  trial("heavy_forward","Side smash: Fan of Fate",1.4f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(is(Action::Heavy,0)),deals({14}),true);
  trial("heavy_up","Up smash: High Card",.4f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(is(Action::Heavy,1)),deals({13}),true);
  trial("heavy_down","Down smash: Both Sides, front",.9f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(is(Action::Heavy,2)),deals({9}),true);
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  const char* taunt_labels[]={"Side taunt: Cut the Deck (1)","Up taunt: Read the Stars (2)","Down taunt: Palm Reading (3)"};
  const int taunt_total[]={54,66,60};
  for (int k:{1,0,2}) {
    int taunted=0;
    glm::vec2 rival_at{};
    std::vector<int> before;
    trial(taunt_keys[k],taunt_labels[k],6.f,false,90,[&](Fighter& a,Fighter& b){rival_at=b.p;PlatformFight::kei_deal(a.kei,0);before.assign(a.kei.q,a.kei.q+3);},
          [&,k](int t,Seat& in){in[0].taunt=t==0?k+1:0;taunted+=A().action==Action::Taunt && A().variant==k;},
          [&,k]{return A().action==Action::Taunt && A().variant==k && A().frame>=24;},
          [&,k](bool& ok){const std::vector<int> after(A().kei.q,A().kei.q+3);ok=fresh(A()) && after==before && B().percent==0 && glm::length(B().p-rival_at)<.001f && std::abs(taunted-taunt_total[k])<=1;
            return "taunt_ticks="+std::to_string(taunted)+" want="+std::to_string(taunt_total[k])+" queue_kept="+std::to_string(after==before);},false);
  }
  bool rose_helpless=false;
  trial("special_up","Up special: Updraft",.5f,false,100,nullptr,[&](int t,Seat& in){if (!t) rose_helpless=false;rose_helpless|=A().helpless;in[0].special=!t;in[0].y=t?0:1;},
        landed(is(Action::Special,2)),[&](bool& ok){ok=same(B().percent,3) && rose_helpless;return pct()+" helpless="+std::to_string(rose_helpless);},true);
  trial("special_neutral","Neutral special: Draw, Star on top (fan of three, 3% each)",1.f,false,60,[&](Fighter&,Fighter&){top(0);},press_at(0,0,0,&Input::special),
        [&]{return flying() && A().frame>=16;},[&](bool& ok){const auto& c=A().kei;ok=same(B().percent,9) && c.draws==1 && c.ready==2 && c.kind_hits[0]==3;
          return pct()+" draws="+std::to_string(c.draws)+" ready="+std::to_string(c.ready)+" star_hits="+std::to_string(c.kind_hits[0]);},true);
  int cut_before[2]={};
  trial("special_side","Side special: Cut, top two cards swap on frame 9",1.f,false,60,[&](Fighter& a,Fighter&){PlatformFight::kei_deal(a.kei,0);cut_before[0]=a.kei.q[0];cut_before[1]=a.kei.q[1];},
        press_at(0,1,0,&Input::special),landed(is(Action::Special,1)),[&](bool& ok){const auto& c=A().kei;ok=same(B().percent,5) && c.swaps==1 && c.q[0]==cut_before[1] && c.q[1]==cut_before[0] && c.lock>100;
          return pct()+" swapped="+std::to_string(c.q[0]==cut_before[1])+" lock="+std::to_string(c.lock);},true);
  int orb_total=0;
  trial("special_down","Down special: set the orb (1.8 ahead, chest height)",6.f,false,50,nullptr,[&](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;
          if (A().action==Action::Special && A().variant==3) orb_total=A().move.total;},
        [&]{return A().kei.has_orb && A().kei.orb_life<=352;},[&](bool& ok){const auto& c=A().kei;const float dx=c.orb.x-A().p.x,dy=c.orb.y-A().p.y;
          ok=c.sets==1 && orb_total==30 && c.has_orb && between(dx,1.7f,1.9f) && between(dy,.9f,1.1f) && B().percent==0;
          return "total="+std::to_string(orb_total)+" orb_dx="+num(dx)+" orb_dy="+num(dy);},false);
  trial("grab","Grab: Catch the Draw",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{return A().action==Action::Grab && A().caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);},true);
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const char* throw_labels[]={"Forward throw: Deal Out","Back throw: Dealt Behind","Up throw: Cut to the Top","Down throw: Cut and Deal, top two swap, no lockout"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1};
  const float throw_damage[]={6,8,6,4};
  int flipped=0;
  for (int d:{2,0,1,3}) {
    int facing=0;
    int first_two[2]={};
    trial(throw_keys[d],throw_labels[d],.6f,false,80,[&](Fighter& a,Fighter&){PlatformFight::kei_deal(a.kei,0);first_two[0]=a.kei.q[0];first_two[1]=a.kei.q[1];},
          [&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];
            if (A().action==Action::Throw && A().frame==13) facing=A().facing;if (d==1 && A().action==Action::Throw && A().frame==16 && A().facing==-facing) flipped=1;},
          [&,d]{return A().action==Action::Throw && A().variant==d && A().frame>=(d==3?24:20);},[&,d](bool& ok){const auto& c=A().kei;
            const bool swap=d!=3 || (c.q[0]==first_two[1] && c.q[1]==first_two[0] && c.lock==0 && c.swaps==1);
            ok=same(B().percent,throw_damage[d]) && B().held_by<0 && (d!=1 || flipped) && swap;
            return pct()+" held_by="+std::to_string(B().held_by)+(d==1?" flipped_on_15="+std::to_string(flipped):"")+(d==3?" swap_no_lock="+std::to_string(swap):"");},true);
  }
  std::vector<float> sig_hits;
  float sig_seen=0;
  trial("signature","Final Smash: Full Spread (ring, six strikes, launch)",1.4f,false,170,[&](Fighter& a,Fighter&){a.meter=100;sig_hits.clear();sig_seen=0;},press_at(0,0,0,&Input::signature),
        [&]{if (B().percent>sig_seen+.01f){
          sig_hits.push_back(B().percent-sig_seen);
          if(sig_hits.size()<=7)shot("spread_"+std::to_string(sig_hits.size()-1),false,false,true);
        }sig_seen=B().percent;return A().action==Action::Signature && A().frame>=60;},
        [&](bool& ok){ok=sig_hits.size()==8 && same(B().percent,32) && same(A().meter,0);return pct()+" hits="+std::to_string(sig_hits.size())+" meter="+num(A().meter);},true);
  trial("pummel","Pummel: Shuffle Smack",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;}),deals({1.2f}),true);

  const char* card_names[]={"Star","Crescent","Eye","Key","Tower","Wheel"};
  const float card_gap[]={1.f,2.f,1.4f,2.5f,2.6f,1.1f};
  const int card_run[]={50,70,90,50,80,90};
  for (int kind=0;kind<6;++kind) {
    arrange(card_gap[kind],false);
    run(1,nullptr);
    top(kind);
    const int first=filmed;
    const float gap0=B().p.x-A().p.x;
    float closest=gap0;int stun=0;
    const glm::vec2 hold=B().p;
    run(card_run[kind],press_at(0,0,0,&Input::special),[&](int){closest=std::min(closest,B().p.x-A().p.x);stun=std::max(stun,B().stun);if (kind==5) pin(B(),hold);});
    const auto& c=A().kei;
    const float dealt=B().percent;
    bool ok=c.draws==1 && c.kind_hits[kind]>=1;
    std::string extra;
    if (kind==0) ok&=same(dealt,9);
    if (kind==1) ok&=dealt>=5 && c.kind_hits[1]>=1;
    if (kind==2) ok&=same(dealt,6);
    if (kind==3) {ok&=same(dealt,4) && gap0-closest>=1.f && stun>=14;extra=" pulled="+num(gap0-closest)+" stun="+std::to_string(stun);}
    if (kind==4) ok&=same(dealt,8);
    if (kind==5) {ok&=c.kind_hits[5]>=4 && same(dealt,3.f*c.kind_hits[5]);extra=" rehits_every_12="+std::to_string(c.kind_hits[5]);}
    segment(std::string("card_")+card_names[kind],first,std::string("Draw: ")+card_names[kind]+" card (plain)");
    verdict(ok,std::string("gimmick_card_")+card_names[kind],"dealt="+num(dealt)+" hits="+std::to_string(c.kind_hits[kind])+extra);
  }
  {
    arrange(3.f,false);
    run(1,nullptr);
    const int first=filmed;
    run(40,press_at(0,0,-1,&Input::special),nullptr);
    settle();
    top(0);
    run(1,nullptr);
    const bool orb_set=A().kei.has_orb;
    const auto saved_camera=state.camera;
    const float saved_width=state.view_width;
    state.camera={(A().p.x+A().kei.orb.x)*.5f,A().p.y+1.78f};
    state.view_width=4.2f;
    verdict(orb_set && shot("gimmick",false,false,true),"native_gimmick","orb set before Star");
    state.camera=saved_camera;
    state.view_width=saved_width;
    pin(B(),{A().p.x+1.6f,0.f});
    int launched=0;
    run(50,press_at(0,0,0,&Input::special),[&](int){int n=0;for (const auto& k:A().kei.cards) n+=k.kind==0;launched=std::max(launched,n);});
    const auto& c=A().kei;
    segment("lit_star",first,"Orb set, then Draw through it: lit Star, five cards");
    verdict(orb_set && c.lits==1 && launched==5 && !c.has_orb && c.orb_cool>0 && c.orb_cool<=60 && B().percent>=9 && B().percent<=12,"gimmick_lit_card_through_orb",
            "orb_set="+std::to_string(orb_set)+" lits="+std::to_string(c.lits)+" cards="+std::to_string(launched)+" cool="+std::to_string(c.orb_cool)+" "+pct());
  }
  {
    arrange(12.f,false);
    run(1,nullptr);
    A().kei.ready=1;
    A().kei.recharge=0;
    const int first=filmed;
    run(1,press_at(0,0,0,&Input::special));
    settle();
    const int empty=A().kei.ready;
    int total=0;
    run(1,press_at(0,0,0,&Input::special));
    const bool dry=A().kei.dry && A().action==Action::Special;
    run(30,nullptr,[&](int){if (A().action==Action::Special) total=std::max(total,A().move.total);});
    for (int i=0;i<200 && A().kei.ready==0;++i) run(1,nullptr);
    segment("hand_dry_flick",first,"Last ready card drawn; the next Draw is a dry flick; a card recharges in 105 frames");
    verdict(empty==0 && dry && total==22 && A().kei.dries==1 && A().kei.ready==1 && A().kei.draws==1,"gimmick_hand_empty_dry_flick",
            "ready_after_draw="+std::to_string(empty)+" dry_total="+std::to_string(total)+" ready_now="+std::to_string(A().kei.ready));
    arrange(12.f,false);
    run(1,nullptr);
    run(1,press_at(0,0,0,&Input::special));
    int at2=-1,at3=-1;
    for (int i=0;i<300 && at3<0;++i) {run(1,nullptr);if (at2<0 && A().kei.ready==2) at2=i;if (at2>=0 && A().kei.ready==3) at3=i;}
    verdict(at2>=0 && between(float(at3-at2),104,106),"gimmick_recharge_one_per_105","frames_to_refill="+std::to_string(at3-at2));
  }
  {
    arrange(.6f,false);
    run(1,nullptr);
    PlatformFight::kei_deal(A().kei,0);
    const int was=A().kei.q[0];
    run(30,[](int t,Seat& in){in[0].special=t==0;in[1].attack=t==0;});
    const auto& c=A().kei;
    verdict(c.draws==0 && c.ready==3 && c.q[0]==was && A().percent>0,"gimmick_hit_before_release_keeps_card","self="+num(A().percent)+" ready="+std::to_string(c.ready)+" top_kept="+std::to_string(c.q[0]==was));
  }
  {
    arrange(8.f,false);
    run(1,nullptr);
    run(1,press_at(0,1,0,&Input::special));
    settle();
    PlatformFight::kei_deal(A().kei,0);
    const int a=A().kei.q[0],b=A().kei.q[1];
    run(1,press_at(0,1,0,&Input::special));
    settle();
    verdict(A().kei.swaps==1 && A().kei.q[0]==a && A().kei.q[1]==b && A().kei.lock>0,"gimmick_cut_lockout_180","second_cut_swapped="+std::to_string(A().kei.swaps-1)+" lock="+std::to_string(A().kei.lock));
  }
  {
    const char* aims[]={"neutral","forward","up"};
    const glm::vec2 want[]={{1.8f,1.f},{3.2f,1.f},{1.f,1.9f}};
    std::string detail;
    bool ok=true;
    for (int k=0;k<3;++k) {
      arrange(12.f,false);
      run(1,nullptr);
      const int first=filmed;
      glm::vec2 d{-99.f};
      run(40,[k](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:k==2&&t>=4&&t<12?1:0;in[0].x=k==1&&t>=4&&t<12?1:0;},
          [&](int){if (d.x<-90 && A().kei.has_orb) d=A().kei.orb-A().p;});
      ok&=same(d.x,want[k].x) && same(d.y,want[k].y);
      detail+=std::string(aims[k])+"="+num(d.x)+","+num(d.y)+" ";
      if (k) segment(std::string("orb_")+aims[k],first,std::string("Orb set, stick ")+aims[k]+" at frame 8");
    }
    verdict(ok,"gimmick_orb_three_aims",detail);
  }
  {
    arrange(12.f,false);
    run(1,nullptr);
    run(30,press_at(0,0,-1,&Input::special));
    settle();
    PlatformFight::kei_deal(A().kei,0);
    const int was=A().kei.q[1];
    const int first=filmed;
    int total=0;
    run(40,press_at(0,0,-1,&Input::special),[&](int){if (A().action==Action::Special) total=std::max(total,A().move.total);});
    const auto& c=A().kei;
    segment("orb_read_burn",first,"Down special with the orb out: Read burns the top card");
    verdict(c.burns==1 && total==34 && c.q[0]==was && !c.has_orb && c.ready==3 && c.orb_cool>0,"gimmick_orb_read_burns_top_card",
            "burns="+std::to_string(c.burns)+" total="+std::to_string(total)+" next_on_top="+std::to_string(c.q[0]==was)+" ready="+std::to_string(c.ready));
  }
  {
    arrange(12.f,false);
    run(1,nullptr);
    run(1,press_at(0,0,-1,&Input::special));
    int life=0;
    for (int i=0;i<420 && (A().kei.has_orb || i<20);++i) {run(1,nullptr);life+=A().kei.has_orb;}
    const int cool=A().kei.orb_cool;
    verdict(between(float(life),358,362) && A().kei.expired==1 && between(float(cool),55,60),"gimmick_orb_expires_360_cool_60","life="+std::to_string(life)+" cool="+std::to_string(cool));
  }
  {
    arrange(6.f,false);
    run(1,nullptr);
    run(30,press_at(0,0,-1,&Input::special));
    const glm::vec2 orb=A().kei.orb;
    pin(B(),{orb.x+.5f,0.f});
    B().facing=-1;
    const int first=filmed;
    run(30,[](int t,Seat& in){in[1].attack=t==0;});
    segment("orb_pop",first,"The rival's jab pops the orb (150-frame cooldown)");
    verdict(A().kei.pops==1 && !A().kei.has_orb && A().kei.orb_cool>110,"gimmick_rival_hit_pops_orb_cool_150","pops="+std::to_string(A().kei.pops)+" cool="+std::to_string(A().kei.orb_cool));
  }
  {
    arrange(12.f,false);
    run(1,nullptr);
    run(1,press_at(0,0,-1,&Input::special));
    settle();
    const float x0=A().kei.orb.x;
    const int first=filmed;
    run(1,press_at(0,1,0,&Input::attack));
    settle();
    const float x1=A().kei.orb.x;
    run(1,press_at(0,1,0,&Input::attack));
    settle();
    segment("orb_shove",first,"Side tilt shoves her own orb 1.5 forward, once");
    verdict(same(x1-x0,1.5f) && same(A().kei.orb.x,x1) && A().kei.shoves==1 && A().kei.has_orb && A().kei.pops==0,"gimmick_tilt_shoves_orb_once","shove="+num(x1-x0)+" second="+num(A().kei.orb.x-x1));
  }
  film=false;

  struct Want { int s,a,t; float d,b,g,ang; };
  struct Row { std::string key; Action act; int var; bool air; int x,y; bool Input::*button; Want w; };
  const std::vector<Row> rows={
    {"dash_attack",Action::Dash,0,false,1,0,&Input::attack,{8,5,36,6,5,6,45}},
    {"tilt_up",Action::Tilt,1,false,0,1,&Input::attack,{6,4,24,6,6,9,84}},
    {"tilt_forward",Action::Tilt,0,false,1,0,&Input::attack,{7,3,26,6,6,8,40}},
    {"tilt_down",Action::Tilt,2,false,0,-1,&Input::attack,{5,3,20,4,4,5,80}},
    {"aerial_neutral",Action::Air,0,true,0,0,&Input::attack,{5,8,34,5,4,6,55}},
    {"aerial_up",Action::Air,3,true,0,1,&Input::attack,{6,4,28,6,6,9,88}},
    {"aerial_back",Action::Air,2,true,-1,0,&Input::attack,{8,3,34,10,7,10,35}},
    {"aerial_forward",Action::Air,1,true,1,0,&Input::attack,{7,9,36,4,3,3,50}},
    {"aerial_down",Action::Air,4,true,0,-1,&Input::attack,{13,4,42,11,8,6,-90}},
    {"heavy_forward",Action::Heavy,0,false,1,0,&Input::heavy,{16,4,48,14,8,10,40}},
    {"heavy_up",Action::Heavy,1,false,0,1,&Input::heavy,{12,5,46,13,7,9,88}},
    {"heavy_down",Action::Heavy,2,false,0,-1,&Input::heavy,{11,10,44,9,5,8,30}},
    {"special_up",Action::Special,2,true,0,1,&Input::special,{8,18,54,3,6,8,80}},
    {"special_neutral",Action::Special,0,false,0,0,&Input::special,{14,20,36,3,3,3,50}},
    {"special_side",Action::Special,1,false,1,0,&Input::special,{9,4,38,5,5,7,40}},
    {"special_down",Action::Special,3,false,0,-1,&Input::special,{12,0,30,0,0,0,0}},
    {"grab",Action::Grab,-1,false,0,0,&Input::grab,{7,2,32,0,0,0,0}},
    {"signature",Action::Signature,-1,false,0,0,&Input::signature,{19,5,64,4,0,0,0}}};
  for (const auto& r:rows) {
    arrange(14.f,false);
    run(1,nullptr);
    if (r.act==Action::Signature) A().meter=100;
    if (r.act==Action::Dash) A().v.x=state.profiles[hero].run;
    if (r.key=="special_neutral") top(0);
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
    const int want[6][2]={{14,36},{14,38},{14,40},{12,34},{16,44},{10,30}};
    std::string detail;
    bool ok=true;
    for (int kind=0;kind<6;++kind) {
      arrange(14.f,false);
      run(1,nullptr);
      top(kind);
      int s=-1,tot=-1,released=-1;
      run(60,press_at(0,0,0,&Input::special),[&](int t){if (A().action==Action::Special && s<0) {s=A().move.start;tot=A().move.total;}if (released<0 && A().kei.draws==1) released=A().frame;});
      ok&=s==want[kind][0] && tot==want[kind][1] && released==want[kind][0];
      detail+=std::string(card_names[kind])+"="+std::to_string(s)+"/"+std::to_string(tot)+"@"+std::to_string(released)+" ";
    }
    verdict(ok,"frames_draw_each_card_release_and_total",detail);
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
    const int ts[4][2]={{11,30},{18,40},{14,34},{17,38}};
    for (int d=0;d<4;++d) {
      arrange(.6f,false);
      int s=-1,tot=-1;
      run(80,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];},[&,d](int){if (A().action==Action::Throw && A().variant==d && s<0) {s=A().move.start;tot=A().move.total;}});
      verdict(s==ts[d][0] && tot==ts[d][1],std::string("frames_")+throw_keys[d],"start="+std::to_string(s)+" total="+std::to_string(tot));
    }
    for (int k=0;k<3;++k) {
      arrange(14.f,false);
      int n=0;
      run(90,[k](int t,Seat& in){in[0].taunt=t==0?k+1:0;},[&,k](int){n+=A().action==Action::Taunt && A().variant==k;});
      verdict(std::abs(n-taunt_total[k])<=1,std::string("frames_")+taunt_keys[k],"ticks="+std::to_string(n)+" want="+std::to_string(taunt_total[k]));
    }
    arrange(.6f,false);
    float before=-1;int hit_at=-1;
    run(26,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},[&](int t){if (t==15) before=B().percent;if (hit_at<0 && t>15 && B().percent>before+.01f) hit_at=t-16;});
    verdict(hit_at>=2 && hit_at<=3 && same(B().percent-before,1.2f),"frames_pummel_hit_frame_3","hit_frame="+std::to_string(hit_at)+" dealt="+num(B().percent-before));
  }
  {
    const auto kept_flags=state.flags;
    state.flags["fortune_queue"]=false;
    arrange(1.4f,false);
    run(1,nullptr);
    run(50,press_at(0,0,0,&Input::special));
    const float plain=B().percent;
    const bool no_cards=!flying() && A().kei.draws==0;
    settle();
    int total=0;
    run(30,press_at(0,0,-1,&Input::special),[&](int){if (A().action==Action::Special) total=std::max(total,A().move.total);});
    verdict(same(plain,4) && no_cards && !A().kei.has_orb && total==22 && A().kei.sets==0,"switch_off_fortune_queue","plain_draw="+num(plain)+" no_cards="+std::to_string(no_cards)+" down_total="+std::to_string(total));
    state.flags=kept_flags;
    verdict(verdicts.value("gimmick_lit_card_through_orb",false) && verdicts.value("gimmick_card_Key",false),"switch_on_fortune_queue","lit card and Key checks passed with the record switch on");
  }
  {
    arrange(8.f,false);
    run(1,nullptr);
    run(40,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;in[0].x=t>=4&&t<12?1:0;});
    top(0);
    run(21,press_at(0,0,0,&Input::special));
    const bool set=A().kei.has_orb && A().kei.ready<3;
    const int stock=A().stock;
    for (int i=0;i<400 && A().stock==stock;++i) {pin(A(),{0,-60.f});A().grounded=false;run(1,nullptr);}
    run(2,nullptr);
    verdict(set && A().stock==stock-1 && fresh(A()),"stock_reset_clears_queue_orb_hand","before="+std::to_string(set)+" stock="+std::to_string(stock)+">"+std::to_string(A().stock)+
            " ready="+std::to_string(A().kei.ready)+" orb="+std::to_string(A().kei.has_orb));
  }
  {
    arrange(8.f,false);
    run(1,nullptr);
    run(30,press_at(0,0,-1,&Input::special));
    const bool set=A().kei.has_orb;
    B().stock=1;
    for (int t=0;t<240 && state.screen==Screen::Match;++t) {B().p={0,-60.f};B().v={};B().grounded=false;run(1,nullptr);}
    verdict(set && state.screen==Screen::Results && fresh(A()) && fresh(B()),"match_end_clears_keitoesque_state","set_before="+std::to_string(set)+" screen="+std::to_string(int(state.screen)));
  }
  arrange(9.f,false);
  run(30,nullptr);
  {
    auto& a=A();
    state.camera={a.p.x+.3f,a.p.y+1.78f};
    state.view_width=4.0f;
    verdict(a.action==Action::Neutral && shot("idle",false,false,true),"native_idle","neutral");
    state.view_width*=.94f;
    const bool front=shot("closeup",false,false,true);
    a.facing=-a.facing;
    run(2,nullptr);
    state.camera={a.p.x-.3f,a.p.y+1.78f};
    state.view_width=4.0f;
    const bool second=shot("second_angle",false,true,true);
    verdict(front && second,"native_closeup_second_angle","closeup="+std::to_string(front)+" second_angle="+std::to_string(second));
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
  int draws=0,uses=0,match_frames=0,match_ticks=0,last_draws=0,last_uses=0;
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& c=state.fighters[0].kei;
    const int u=c.cuts+c.sets+c.burns+c.swaps;
    draws+=std::max(0,c.draws-last_draws);uses+=std::max(0,u-last_uses);
    last_draws=c.draws;last_uses=u;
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
  verdict(ended && fresh(state.fighters[0]) && fresh(state.fighters[1]),"cpu_match_end_keitoesque_state_clear","ended="+std::to_string(ended));
  verdict(draws>0 && uses>0,"cpu_match_uses_fortune_kit","draws="+std::to_string(draws)+" cut_set_burn_swap="+std::to_string(uses)+" input=State::bot only, no injected state");
  match=json{{"ticks",state.ticks},{"winner",state.winner},{"draws",draws},{"uses",uses},{"frames",match_frames}};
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
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_keitoesque";});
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
    verdict(live && id_of(0)=="c_keitoesque" && fresh(A()) && player_shot,"select_player_by_id_starts_match","tile="+std::to_string(tile)+" seat0="+id_of(0));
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
    verdict(live && id_of(1)=="c_keitoesque" && acted>0 && moved>.5f,"select_cpu_by_id_acts","seat1="+id_of(1)+" action_ticks="+std::to_string(acted)+" moved="+num(moved));
    bool scene=false,paused=false,quit=false,clean=false,again=false,clean_next=false,post_next=false;
    if (live && state.screen==Screen::Match) {
      arrange(7.5f,false);
      run(10,nullptr);
      run(30,press_at(0,0,-1,&Input::special));
      scene=A().kei.has_orb;
      PlatformFight::escape(game);
      paused=state.screen==Screen::Paused;
      for (int i=0;i<4 && paused;++i) press(SDL_SCANCODE_DOWN);
      if (paused) press(SDL_SCANCODE_RETURN);
      quit=state.screen==Screen::Title;
      clean=quit && fresh(state.fighters[0]) && fresh(state.fighters[1]);
      again=quit && to_roster();
      const bool next_live=again && state.choices[0]==want && to_match();
      clean_next=next_live && fresh(A()) && fresh(B());
      if (next_live) {run(10,nullptr);A().facing=1;pin(B(),{A().p.x+6.f,0.f});run(30,press_at(0,0,-1,&Input::special));post_next=A().kei.has_orb;}
    }
    verdict(scene && paused && quit && clean && again && clean_next && post_next,"pause_exit_clears_keitoesque_state","orb_before="+std::to_string(scene)+" paused="+std::to_string(paused)+
            " title="+std::to_string(quit)+" clear="+std::to_string(clean)+" next_clear="+std::to_string(clean_next)+" next_orb="+std::to_string(post_next));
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
    verdict(saved&&contact==18&&std::abs(B().percent-11)<.01f,"rear_sweep","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  {
    arrange(7,false);run(1,nullptr);
    bool dry=false;
    for(int j=0;j<3;++j){
      run(1,press_at(0,0,0,&Input::special));
      run(40,nullptr,[&](int){if(!A().kei.ready&&!dry)dry=shot("empty_forecast",false,false,true);});
    }
    verdict(dry&&A().kei.qn>=3,"empty_forecast","draws="+std::to_string(A().kei.draws));
  }
  return finish();
}
