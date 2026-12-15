if (fixture=="orehagora_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_forward","tilt_up","tilt_down","aerial_neutral","aerial_forward","aerial_back",
    "aerial_up","aerial_down","heavy_forward","heavy_up","heavy_down","special_neutral","special_side","special_up","special_down",
    "grab","pummel","throw_forward","throw_back","throw_up","throw_down","taunt_up","taunt_side","taunt_down","signature"};
  std::ofstream orelog(dir+"/proof.log"),cues(dir+"/events.tsv");
  if (!orelog || !cues) return std::puts("FAIL c_orehagora proof could not open proof.log or events.tsv"),2;
  json verdicts=json::object(),shots=json::object();
  std::vector<std::string> failed,events;
  int filmed=0,ticked=0;
  bool film=true;
  auto num=[](float v){char b[32];std::snprintf(b,sizeof(b),"%.2f",v);return std::string(b);};
  auto same=[](float a,float b){return std::abs(a-b)<.01f;};
  auto verdict=[&](bool ok,const std::string& name,const std::string& detail) {
    verdicts[name]=ok;
    if (!ok) failed.push_back(name);
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_orehagora "+name+" "+detail;
    std::puts(line.c_str());
    std::fflush(stdout);
    orelog<<line<<"\n";
    orelog.flush();
  };
  auto finish=[&](const json& match) {
    int have=0;
    for (const char* k:move_keys) have+=shots.contains(k);
    if (have!=27) verdict(false,"move_list_captures",std::to_string(have)+"/27");
    const bool pass=failed.empty() && have==27;
    const json out={{"id","c_orehagora"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",shots},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"staged",true},{"published",verdicts.contains("published_isolation")},{"match",match}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_orehagora proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
      " captures="+std::to_string(have)+"/27 frames="+std::to_string(filmed);
    std::puts(line.c_str());
    orelog<<line<<"\n";
    state.sound={};
    return pass?0:1;
  };
  state.sound=[&](const std::string& id){events.push_back(id);cues<<ticked<<"\t"<<id<<"\n";};
  auto heard=[&](const char* id){return std::any_of(events.begin(),events.end(),[&](const std::string& e){return e.rfind(id,0)==0;});};

  int hero=-1;
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_orehagora") hero=int(i);
  const auto entry=read_json(res_path("res://work/custom-fighters/orehagora/staged/roster_entry.json"));
  const auto published=read_json(res_path("res://assets/games/smash_bros_ultimate/roster.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_da5404d0635b01c3dd05c87f/request.json"));
  auto lists=[](const json& r) {
    bool on=false;
    if (r.is_object() && r.contains("fighters") && r["fighters"].is_array())
      for (const auto& e:r["fighters"]) on|=e.is_object() && (e.value("profile",std::string())=="c_orehagora" || e.value("id",std::string())=="orehagora");
    return on;
  };
  const bool listed=lists(published);
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="orehagora";});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("profile",std::string())=="c_orehagora" && !entry.value("verified",false);
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    verdict(hero==1 && state.profiles.size()==2 && p.rigged && same(p.weight,80) && same(p.height,1.48f) && same(p.run,8.5f) && p.jumps==1,
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" run="+num(p.run)+" rigged="+std::to_string(p.rigged));
  } else verdict(false,"staged_profile_loaded","c_orehagora missing from the private fixture");
  bool matched=false;
  if (verified) {
    const auto profile=read_json(res_path("res://work/custom-fighters/orehagora/staged/profile.json"));
    const auto& status=request["status"];
    const json card=request.contains("roster_entry")?request["roster_entry"]:json::object();
    auto mine=entry,theirs=card;
    if (mine.is_object()) {mine.erase("staged");mine.erase("verified");}
    if (theirs.is_object()) theirs.erase("verified");
    const std::string want=card.is_object()?card.value("profile",std::string()):std::string();
    const bool same_profile=profile.is_object() && request.contains("runtime_profile") && profile==request["runtime_profile"];
    matched=status.value("review",std::string())=="passed" && status.value("approval",std::string())=="approved" && same_profile &&
            card.is_object() && card.value("id",std::string())=="orehagora" && want=="c_orehagora" && mine.is_object() && mine==theirs &&
            hero>=0 && state.profiles[hero].id==want;
    const auto copies=std::count_if(state.profiles.begin(),state.profiles.end(),[](const auto& p){return p.id=="c_orehagora";});
    const bool fixture_listed=lists(read_json(dir+"/fixture/roster.json"));
    verdict(matched && !listed && copies==1 && state.profiles.size()==2 && !carded && !fixture_listed,"published_isolation",
            "request_matches_staged="+std::to_string(matched)+" profile_matches="+std::to_string(same_profile)+" roster_id="+(card.is_object()?card.value("id",std::string()):std::string("missing"))+
            " base_roster="+std::to_string(listed)+" fixture_copies="+std::to_string(copies)+" fixture_profiles="+std::to_string(state.profiles.size())+
            " fixture_card_loaded="+std::to_string(carded)+" fixture_roster="+std::to_string(fixture_listed));
  } else verdict(staged && !listed && !carded && !verified,"not_published",
          "staged_entry="+std::to_string(staged)+" production_roster="+std::to_string(listed)+" card_loaded="+std::to_string(carded)+" request_verified="+std::to_string(verified));
  if (hero<0 || !(staged || matched)) return finish(json());
  state.custom_roster={PlatformFight::RosterEntry{entry.value("id",std::string()),entry.value("name",std::string()),entry.value("short_name",std::string()),hero}};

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
  verdict(rules_seen && arena_seen && roster_seen,"menu_to_character_select",
          "rules="+std::to_string(rules_seen)+" arena="+std::to_string(arena_seen)+" roster="+std::to_string(roster_seen));
  const bool page_one=shot("character_select_page_1",true);
  click(476,455);
  const bool on_two=state.roster_page==1;
  const bool page_two=shot("character_select_page_2",true);
  click(51,92);
  const bool picked=state.screen==Screen::Roster && state.roster_page==1 && state.choices[state.edit_seat]==hero;
  const bool picked_shot=shot("character_select_picked",true);
  press(SDL_SCANCODE_PAGEUP);
  const bool key_back=state.roster_page==0;
  press(500);
  const bool pad_next=state.roster_page==1;
  verdict(page_one && on_two && page_two && picked && picked_shot && key_back && pad_next && state.custom_roster.front().name=="Orehagora",
          "character_select_page_2_slot_1","page="+std::to_string(state.roster_page+1)+" seat="+std::to_string(state.edit_seat)+
          " choice="+std::to_string(state.choices[state.edit_seat])+" pageup="+std::to_string(key_back)+" bumper="+std::to_string(pad_next));
  click(578,438);
  verdict(state.screen==Screen::Loading && !state.fighters.empty() && state.fighters.front().profile==hero,"selected_fighter_loads",
          "screen="+std::to_string(int(state.screen))+" seat0="+std::to_string(state.fighters.empty()?-1:state.fighters.front().profile));

  if (stage!=state.arenas.end()) state.arena=int(stage-state.arenas.begin());
  state.rules.cpus=1;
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
    events.clear();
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
    state.camera={std::clamp((a.p.x+b.p.x)*.5f,-7.f,7.f),1.6f+std::max(0.f,std::min(a.p.y,b.p.y))*.6f};
    state.view_width=std::clamp(std::abs(a.p.x-b.p.x)+4.2f,6.2f,12.f);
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
  auto plant=[&]{run(30,[](int t,Seat& in){in[0].special=t==0;});return A().ore.shadow>=0;};
  auto is=[&](Action act,int var){return std::function<bool()>([&state,act,var]{const auto& a=state.fighters[0];return a.action==act && (var<0 || a.variant==var);});};
  auto at=[&](Action act,int var,int f){return std::function<bool()>([&state,act,var,f]{const auto& a=state.fighters[0];return a.action==act && a.variant==var && a.frame>=f;});};
  auto pct=[&]{return "target="+num(B().percent)+" self="+num(A().percent);};
  auto snap=[&](const std::string& name,float spread=0.f) {
    const auto& a=A();
    const auto& b=B();
    const auto& o=a.ore;
    const float tall=std::max(state.profiles[a.profile].height,state.profiles[b.profile].height);
    float left=std::min(a.p.x,b.p.x-spread),right=std::max(a.p.x,b.p.x+spread);
    const float low=std::min(a.p.y,b.p.y),high=std::max(a.p.y,b.p.y)+tall;
    for (const glm::vec2 q:{o.shadow>=0?o.at:a.p,o.strike>0?o.strike_at:a.p,o.night>=0?o.night_at:a.p}) {left=std::min(left,q.x);right=std::max(right,q.x);}
    state.camera={(left+right)*.5f,(low+high)*.5f+.8f};
    state.view_width=std::clamp(std::max((right-left+1.6f)/.9f,(high-low+.6f)/.675f),3.2f,12.f);
    return shot(name,false,false,true);
  };
  auto landed=[&](const std::function<bool()>& ready) {
    auto seen=std::make_shared<float>(0.f);
    return std::function<bool()>([&,ready,seen]{const bool now=ready();const bool rose=B().percent>*seen;*seen=B().percent;return now && rose;});
  };

  auto bind=[&](const std::string& name,const std::vector<int>& keys,int mouse,const std::function<bool()>& seen) {
    arrange(6.f,false);
    A().meter=100;
    for (int k:keys) input.keys[k]=1;
    input.mouse_buttons=mouse;
    PlatformFight::pointer(game,input,true);
    bool ok=false;
    for (int t=0;t<8 && !ok;++t) {game.physics(1.f/60);ok=seen();}
    const int action=int(A().action),variant=A().variant;
    for (int k:keys) input.keys[k]=0;
    input.mouse_buttons=0;
    PlatformFight::pointer(game,input,true);
    game.physics(1.f/60);
    game.physics(1.f/60);
    verdict(ok,"input_"+name,"action="+std::to_string(action)+" variant="+std::to_string(variant));
  };
  bind("jab_pad_west",{496},0,is(Action::Jab,0));
  bind("jab_mouse_left",{},1,is(Action::Jab,0));
  bind("tilt_forward_key_d",{SDL_SCANCODE_D,496},0,is(Action::Tilt,0));
  bind("tilt_up_key_w",{SDL_SCANCODE_W,496},0,is(Action::Tilt,1));
  bind("tilt_down_key_s",{SDL_SCANCODE_S,496},0,is(Action::Tilt,2));
  bind("heavy_key_e",{SDL_SCANCODE_E},0,is(Action::Heavy,0));
  bind("heavy_pad_north",{497},0,is(Action::Heavy,0));
  bind("special_neutral_pad_east",{495},0,is(Action::Special,0));
  bind("special_side_pad",{490,495},0,is(Action::Special,1));
  bind("special_up_pad",{492,495},0,is(Action::Special,2));
  bind("special_down_pad",{493,495},0,is(Action::Special,3));
  bind("special_right_click",{},4,is(Action::Special,0));
  bind("grab_key_ctrl",{SDL_SCANCODE_LCTRL},0,is(Action::Grab,-1));
  bind("grab_pad_lb",{498},0,is(Action::Grab,-1));
  bind("signature_key_f",{SDL_SCANCODE_F},0,is(Action::Signature,-1));
  bind("signature_pad_rb",{500},0,is(Action::Signature,-1));
  bind("jump_key_alt",{SDL_SCANCODE_LALT},0,[&]{return !A().grounded && A().v.y>0;});
  bind("jump_pad_south",{494},0,[&]{return !A().grounded && A().v.y>0;});
  bind("shield_key_shift",{SDL_SCANCODE_LSHIFT},0,[&]{return A().shield;});
  bind("shield_pad_lt",{499},0,[&]{return A().shield;});
  bind("walk_key_a",{SDL_SCANCODE_A},0,[&]{return A().v.x<0;});
  bind("taunt_side_key_1",{SDL_SCANCODE_1},0,is(Action::Taunt,0));
  bind("taunt_up_key_2",{SDL_SCANCODE_2},0,is(Action::Taunt,1));
  bind("taunt_down_key_3",{SDL_SCANCODE_3},0,is(Action::Taunt,2));

  auto trial=[&](const std::string& key,float gap,bool air,int n,const std::function<void(Fighter&,Fighter&)>& prep,
                 const std::function<void(int,Seat&)>& script,const std::function<bool()>& ready,const std::function<std::string(bool&)>& judge) {
    arrange(gap,air);
    if (prep) prep(A(),B());
    bool captured=false;
    run(n,script,[&](int){if (!captured && ready()) captured=snap("captures/"+key);});
    bool ok=false;
    const std::string detail=judge(ok);
    if (captured) shots[key]="captures/"+key+".png";
    verdict(ok && captured,"move_"+key,detail+" capture="+(captured?"captures/"+key+".png":std::string("missing")));
  };
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto deals=[&](std::vector<float> wanted){return [&,wanted](bool& ok){ok=false;for (float v:wanted) ok|=same(B().percent,v);return pct();};};

  int chain=0;
  trial("jab",.71f,false,90,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2 && a.frame>=4;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,7);return "chain="+std::to_string(chain)+" "+pct();});
  trial("dash_attack",1.48f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),landed(at(Action::Dash,0,7)),deals({7,4}));
  trial("tilt_forward",.71f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(at(Action::Tilt,0,6)),deals({7}));
  trial("tilt_up",.71f,false,40,nullptr,press_at(0,0,1,&Input::attack),landed(at(Action::Tilt,1,5)),deals({6}));
  trial("tilt_down",.71f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(at(Action::Tilt,2,5)),deals({5}));
  trial("aerial_neutral",.71f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(at(Action::Air,0,5)),deals({6,3}));
  trial("aerial_forward",.71f,true,40,nullptr,press_at(0,1,0,&Input::attack),landed(at(Action::Air,1,7)),deals({8}));
  trial("aerial_back",-.9f,true,40,nullptr,press_at(0,-1,0,&Input::attack),landed(at(Action::Air,2,9)),deals({10,6}));
  trial("aerial_up",.4f,true,40,[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+.95f};b.v.y=a.v.y;},press_at(0,0,1,&Input::attack),landed(at(Action::Air,3,6)),deals({7}));
  trial("aerial_down",.3f,true,60,[](Fighter& a,Fighter& b){a.p={0,1.9f};a.v={};b.p={.15f,0};b.v={};b.grounded=true;},
        press_at(0,0,-1,&Input::attack),landed(at(Action::Air,4,15)),deals({11,7}));
  trial("heavy_forward",.71f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(at(Action::Heavy,0,18)),deals({15}));
  trial("heavy_up",.5f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(at(Action::Heavy,1,14)),deals({13}));
  trial("heavy_down",.71f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(at(Action::Heavy,2,16)),deals({11}));
  trial("special_neutral",6.f,false,34,nullptr,press_at(0,0,0,&Input::special),at(Action::Special,0,10),
        [&](bool& ok){ok=A().ore.shadow>=0 && heard("c_orehagora_plant") && B().percent==0;return "shadow="+std::to_string(A().ore.shadow)+" plant_cue="+std::to_string(heard("c_orehagora_plant"));});
  trial("special_side",2.f,false,50,nullptr,press_at(0,1,0,&Input::special),
        landed([&]{const auto& a=A();return a.action==Action::Special && a.variant==1 && a.ore.palm && a.frame>=a.ore.palm;}),deals({8}));
  bool rose_helpless=false,rose_spent=false;
  trial("special_up",.5f,false,70,nullptr,[&](int t,Seat& in){if (!t) rose_helpless=rose_spent=false;rose_helpless|=A().helpless;rose_spent|=A().recovered;in[0].special=!t;in[0].y=t?0:1;},
        landed(at(Action::Special,2,8)),[&](bool& ok){ok=same(B().percent,5) && rose_spent && rose_helpless;return pct()+" recovered="+std::to_string(rose_spent)+" helpless="+std::to_string(rose_helpless);});
  float back_from=0;
  trial("special_down",6.f,false,34,[&](Fighter& a,Fighter&){back_from=a.p.x;},press_at(0,0,-1,&Input::special),at(Action::Special,3,10),
        [&](bool& ok){const float moved=A().p.x-back_from;ok=moved<-.5f && moved>-1.8f && A().ore.shadow<0 && B().percent==0;return "backstep="+num(moved);});
  trial("grab",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);});
  trial("pummel",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1 && a.pummel>0;}),deals({1.2f}));
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1},throw_start[]={12,17,11,15};
  const float throw_damage[]={7,9,6,5};
  for (int d=0;d<4;++d)
    trial(throw_keys[d],.6f,false,80,nullptr,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];},landed(at(Action::Throw,d,throw_start[d])),
          [&,d](bool& ok){ok=same(B().percent,throw_damage[d]) && B().held_by<0;return pct()+" held_by="+std::to_string(B().held_by);});
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  for (int k=0;k<3;++k)
    trial(taunt_keys[k],6.f,false,40,nullptr,[k](int t,Seat& in){in[0].taunt=t==0?k+1:0;},at(Action::Taunt,k,20),
          [&](bool& ok){ok=A().ore.shadow<0 && A().ore.cooldown==0 && A().ore.stored<0 && B().percent==0;return "shadow="+std::to_string(A().ore.shadow)+" cooldown="+std::to_string(A().ore.cooldown);});
  trial("signature",1.22f,false,110,[](Fighter& a,Fighter&){a.meter=100;},press_at(0,0,0,&Input::signature),landed(at(Action::Signature,0,44)),
        [&](bool& ok){ok=same(B().percent,30) && A().meter==0;return pct()+" meter="+num(A().meter);});
  bool clone_still=false,last_hit_still=false,release_still=false;
  arrange(1.22f,false);
  A().meter=100;
  {
    float seen=0;
    run(110,press_at(0,0,0,&Input::signature),[&](int){
      const auto& a=A();
      const bool rose=B().percent>seen;
      seen=B().percent;
      if (a.action!=Action::Signature || !a.ore.locked) return;
      if (!clone_still && a.frame==40) clone_still=snap("eclipse_clones",1.9f);
      if (!last_hit_still && a.frame>=72 && rose) last_hit_still=snap("eclipse_last_hit");
    });
  }

  const float stored_damage[]={4.2f,3.6f,3.f};
  const char* tilt_names[]={"tilt_forward","tilt_up","tilt_down"};
  auto replay=[&](int v,int dir,int mode) {
    arrange(9.f,false);
    auto& o=A().ore;
    const bool planted=plant();
    A().facing=dir;
    run(30,[&](int t,Seat& in){if (t) return;in[0].attack=true;in[0].x=v==0?dir:0;in[0].y=v==1?1:v==2?-1:0;});
    const int stored=o.stored,facing=o.stored_facing;
    run(12,[&](int,Seat& in){in[0].x=-dir;});
    run(14,nullptr);
    auto& b=B();
    b.p=o.at+glm::vec2(dir*.7f,0);b.v={};b.facing=-dir;b.grounded=true;
    const float before=b.percent;
    int struck=-1,prior=-1,post=-1,last=b.stun;
    bool committed=false,flashed=false;
    run(40,[&](int t,Seat& in){in[0].special=t==0;in[0].attack=t==3;in[1].shield=mode==2;if (mode==1 && t==8) B().stun=4;},
        [&](int){
          const auto& a=A();
          if (struck<0 && a.ore.cast==2 && a.ore.flash>0) flashed=true;
          if (struck<0 && (B().percent>before || a.ore.strike>0)) {struck=a.frame;committed=a.action==Action::Special && a.variant==0;prior=last;post=B().stun;}
          last=B().stun;
          if (!release_still && mode==0 && v==0 && dir==1 && a.ore.strike==10) release_still=snap("stored_tilt_release");
        });
    const float want=mode==2?0.f:stored_damage[v];
    const bool ok=planted && stored==v && facing==dir && same(B().percent-before,want) && struck==12 && committed && flashed &&
                  o.shadow<0 && o.cooldown>0 && (mode!=1 || post<=prior);
    const std::string name=mode==1?"replay_keeps_hitstun":mode==2?"replay_shielded_spends_shadow":std::string("replay_")+tilt_names[v]+(dir>0?"_right":"_left");
    verdict(ok,name,"planted="+std::to_string(planted)+" stored="+std::to_string(stored)+" facing="+std::to_string(facing)+" dealt="+num(B().percent-before)+
            " strike_frame="+std::to_string(struck)+" committed="+std::to_string(committed)+" flash="+std::to_string(flashed)+
            " cooldown="+std::to_string(o.cooldown)+" stun="+std::to_string(prior)+"->"+std::to_string(post));
  };
  for (int v=0;v<3;++v) for (int dir:{1,-1}) {film=v==1;replay(v,dir,0);}
  film=false;
  replay(0,1,1);
  replay(0,1,2);
  verdict(clone_still && last_hit_still && release_still,"proof_root_stills","eclipse_clones="+std::to_string(clone_still)+" eclipse_last_hit="+std::to_string(last_hit_still)+
          " stored_tilt_release="+std::to_string(release_still));

  arrange(9.f,false);
  {
    const bool planted=plant();
    run(4,[](int t,Seat& in){in[0].special=t==0;});
    verdict(planted && A().action!=Action::Special && A().ore.shadow>=0,"replay_needs_stored_tilt","action="+std::to_string(int(A().action))+" shadow="+std::to_string(A().ore.shadow));
  }

  film=true;
  arrange(8.f,false);
  {
    auto& o=A().ore;
    const bool planted=plant();
    const glm::vec2 home=o.at;
    run(30,press_at(0,1,0,&Input::attack));
    const int had=o.stored;
    run(20,[](int,Seat& in){in[0].x=1;});
    run(10,nullptr);
    int lost=-2,flash=0,arrive=0;
    bool acted=false;
    run(90,[&](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;if (o.arrive>0 && o.arrive<12) in[0].attack=t%2==0;},
        [&](int t){
          if (!t) lost=o.stored;
          if (o.cast==3) flash=std::max(flash,o.flash);
          arrive=std::max(arrive,o.arrive);
          if (o.arrive>0 && A().action!=Action::Special && A().action!=Action::Neutral) acted=true;
        });
    const bool ok=planted && had==0 && lost==-1 && flash>=7 && arrive>=13 && !acted && std::abs(A().p.x-home.x)<.15f && std::abs(A().p.y-home.y)<.15f &&
                  o.shadow<0 && o.cooldown>0 && heard("c_orehagora_return") && B().percent==0;
    verdict(ok,"return_retraces_route","home="+num(home.x)+" end="+num(A().p.x)+","+num(A().p.y)+" stored_before="+std::to_string(had)+" stored_after="+std::to_string(lost)+
            " flash="+std::to_string(flash)+" arrival_lag="+std::to_string(arrive)+" acted_in_lag="+std::to_string(acted)+" cue="+std::to_string(heard("c_orehagora_return")));
  }

  arrange(8.f,false);
  {
    auto& o=A().ore;
    const bool planted=plant();
    const glm::vec2 home=o.at;
    run(30,[](int,Seat& in){in[0].x=1;});
    run(10,nullptr);
    int fire=-1;
    bool aimed=false,was_returning=false,hit_returning=false;
    float took=0;
    run(60,[&](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;in[1].attack=t==fire;},
        [&](int t){
          auto& a=A();
          auto& b=B();
          const float side=a.p.x>home.x?1.f:-1.f;
          if (fire<0 && o.returning) {fire=t+1;b.p={home.x,0};b.v={};b.facing=int(side);b.grounded=true;}
          else if (fire>=0 && !aimed && b.action==Action::Jab && o.returning) {
            aimed=true;
            const float lead=.4f*float(std::max(0,b.move.start-b.frame-1));
            b.p.x=std::clamp(a.p.x-side*lead,std::min(home.x,a.p.x),std::max(home.x,a.p.x))-side*.55f;
          }
          if (a.percent>took && was_returning) hit_returning=true;
          took=a.percent;
          was_returning=o.returning;
        });
    verdict(planted && aimed && hit_returning && B().percent==0 && B().damage_at<0,"return_vulnerable_and_harmless",
            pct()+" aimed="+std::to_string(aimed)+" hit_while_returning="+std::to_string(hit_returning)+" state_injected_rival_position=1");
  }
  film=false;

  arrange(8.f,false);
  {
    auto& o=A().ore;
    const bool planted=plant();
    A().p={edge+1.f,-1.f};A().grounded=false;A().v={};A().recovered=false;
    o.path[1]={edge-1.f,-1.f};o.path_len=2;o.last=A().p;o.travel=0;
    const glm::vec2 from=A().p;
    bool started=false,inside=false,stopped=false;
    run(40,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;},
        [&](int){started|=o.returning;inside|=A().p.x<edge;stopped|=o.arrive>0 && A().p.x>edge;});
    verdict(planted && started && stopped && !inside,"return_stopped_by_wall","from="+num(from.x)+" end="+num(A().p.x)+" edge="+num(edge)+" state_injected_path=1");
  }

  arrange(8.f,true);
  run(3,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;});
  verdict(A().action!=Action::Special,"backtrack_no_airborne_fallback","action="+std::to_string(int(A().action)));

  arrange(8.f,false);
  {
    const bool planted=plant();
    bool spent=false,began=false;
    run(12,[](int t,Seat& in){in[0].jump=t<5;in[0].special=t==8;in[0].y=t==8?-1:0;},
        [&](int t){if (t==8) {spent=A().recovered;began=A().action==Action::Special && A().variant==3;}});
    verdict(planted && began && spent,"airborne_return_spends_recovery","began="+std::to_string(began)+" recovered="+std::to_string(spent));
  }

  arrange(8.f,false);
  {
    const bool planted=plant();
    A().grounded=false;A().p.y=1.5f;A().recovered=true;
    run(3,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;});
    const bool refused=A().action!=Action::Special && A().ore.shadow>=0;
    arrange(8.f,false);
    A().grounded=false;A().p.y=1.5f;A().recovered=true;
    run(3,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?1:0;});
    const bool rise_refused=A().action!=Action::Special;
    verdict(planted && refused && rise_refused,"recovery_shared_with_night_rise","return_refused="+std::to_string(refused)+" rise_refused="+std::to_string(rise_refused)+" state_injected_recovered=1");
  }

  auto exposed=[&](const std::string& name,bool ally,int how) {
    arrange(8.f,false);
    auto& o=A().ore;
    const bool planted=plant();
    const glm::vec2 home=o.at;
    run(16,[how](int,Seat& in){in[0].x=how?1:-1;});
    run(8,nullptr);
    auto& b=B();
    if (how) b.p={A().p.x+(how==2?.55f:.7f),0};
    else b.p={home.x+.6f,0};
    b.v={};b.facing=-1;b.grounded=true;
    if (ally) b.team=A().team;
    bool held=false;
    run(30,[how](int t,Seat& in){if (how==2) in[1].grab=t==2;else in[1].attack=t==2;},[&](int){held|=A().held_by==1;});
    const bool broke=o.shadow<0 && o.gone_kind==1 && o.cooldown>0;
    const bool ok=planted && (ally?o.shadow>=0:broke && (how==0?A().percent==0 && heard("c_orehagora_break"):how==1?A().percent>0:held));
    verdict(ok,name,"shadow="+std::to_string(o.shadow)+" gone_kind="+std::to_string(o.gone_kind)+" cooldown="+std::to_string(o.cooldown)+" "+pct()+
            " held="+std::to_string(held)+" break_cue="+std::to_string(heard("c_orehagora_break")));
  };
  film=true;
  exposed("rival_attack_breaks_shadow",false,0);
  film=false;
  exposed("ally_cannot_break_shadow",true,0);
  exposed("hit_on_body_breaks_shadow",false,1);
  exposed("grab_breaks_shadow",false,2);

  arrange(8.f,false);
  {
    int alive=0,kind=0,cool=0;
    run(230,[](int t,Seat& in){in[0].special=t==0;},[&](int){const auto& o=A().ore;if (o.shadow>=0) ++alive;else if (alive && !kind) kind=o.gone_kind,cool=o.cooldown;});
    verdict(alive>=179 && alive<=181 && kind==2 && cool>0,"shadow_expires_at_180","alive="+std::to_string(alive)+" gone_kind="+std::to_string(kind)+" cooldown="+std::to_string(cool));
  }

  arrange(8.f,false);
  {
    int alive=0,kind=0;
    run(200,[](int t,Seat& in){in[0].special=t==0;if (t>=30) in[0].x=((t-30)/18)%2?-1:1;},
        [&](int){const auto& o=A().ore;if (o.shadow>=0) ++alive;else if (alive && !kind) kind=o.gone_kind;});
    verdict(kind==2 && alive<170 && A().percent==0,"shadow_expires_after_8_units","alive="+std::to_string(alive)+" gone_kind="+std::to_string(kind));
  }

  arrange(8.f,false);
  {
    const bool planted=plant();
    A().ore.at={edge+2.f,0};
    run(2,nullptr);
    verdict(planted && A().ore.shadow<0 && A().ore.gone_kind==2,"shadow_expires_without_surface","gone_kind="+std::to_string(A().ore.gone_kind)+" state_injected_position=1");
  }

  arrange(8.f,false);
  {
    const bool planted=plant();
    run(30,press_at(0,1,0,&Input::attack));
    A().p={0,-60.f};A().grounded=false;A().v={};A().ore.last=A().p;
    bool lost=false;
    run(150,nullptr,[&](int){lost|=A().stock<2;});
    const auto& o=A().ore;
    verdict(planted && lost && o.shadow<0 && o.stored<0 && o.path_len==0 && !o.returning,"stock_loss_resets_shadow","stock="+std::to_string(A().stock)+" shadow="+std::to_string(o.shadow)+" path="+std::to_string(o.path_len));
  }

  arrange(8.f,false);
  {
    const bool planted=plant();
    A().meter=100;
    run(3,press_at(0,0,0,&Input::signature));
    verdict(planted && A().action==Action::Signature && A().ore.shadow<0 && A().ore.gone_kind==2,"own_finisher_removes_shadow","gone_kind="+std::to_string(A().ore.gone_kind));
  }

  arrange(8.f,false);
  {
    const bool planted=plant();
    run(40,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;});
    const int cool=A().ore.cooldown;
    run(16,press_at(0,0,0,&Input::special));
    const bool blocked=A().ore.shadow<0;
    run(100,nullptr);
    const bool again=plant();
    verdict(planted && cool>0 && blocked && again,"cooldown_90_blocks_plant","cooldown="+std::to_string(cool)+" blocked="+std::to_string(blocked)+" replanted="+std::to_string(again));
  }

  arrange(8.f,false);
  {
    const bool planted=plant();
    run(40,[](int t,Seat& in){in[0].taunt=t==0?2:0;});
    verdict(planted && A().ore.shadow>=0 && A().ore.stored<0,"taunt_with_shadow_is_cosmetic","stored="+std::to_string(A().ore.stored));
  }

  arrange(8.f,false);
  {
    auto& a=A();
    a.grounded=false;a.p={-4.f,7.f};a.v={};a.ore.slip=false;
    bool first=false,airborne=true;
    run(44,[](int t,Seat& in){in[0].special=t==0;in[0].x=t==0?1:0;},[&](int t){if (!t) first=A().action==Action::Special && A().variant==1;airborne&=!A().grounded;});
    run(3,[](int t,Seat& in){in[0].special=t==0;in[0].x=t==0?1:0;});
    const bool refused=!(A().action==Action::Special && A().variant==1);
    verdict(first && airborne && refused,"slipstream_once_per_airtime","first="+std::to_string(first)+" airborne="+std::to_string(airborne)+" second_refused="+std::to_string(refused));
  }

  arrange(8.f,false);
  A().meter=100;
  run(100,press_at(0,0,0,&Input::signature));
  verdict(A().meter==0 && B().percent==0 && A().ore.locked==0,"signature_miss_spends_meter","meter="+num(A().meter)+" "+pct());

  state.choices[1]=hero;
  arrange(4.f,false);
  {
    run(30,[](int t,Seat& in){in[0].special=in[1].special=t==0;});
    const bool both=A().ore.shadow>=0 && B().ore.shadow>=0 && std::abs(A().ore.at.x-B().ore.at.x)>1.f;
    run(30,press_at(0,1,0,&Input::attack));
    const bool own=A().ore.stored==0 && B().ore.stored<0;
    auto& b=B();
    b.p={A().ore.at.x+.6f,0};b.v={};b.facing=-1;b.ore.last=b.p;
    A().p.x-=2.f;A().ore.last=A().p;
    run(20,[](int t,Seat& in){in[1].attack=t==2;});
    const bool split=A().ore.shadow<0 && B().ore.shadow>=0;
    verdict(both && own && split,"two_orehagoras_own_one_shadow_each","both="+std::to_string(both)+" own_store="+std::to_string(own)+" rival_break_only_theirs="+std::to_string(split));
  }
  state.choices[1]=0;
  film=false;

  {
    auto armed=[&] {
      arrange(9.f,false);
      auto& o=A().ore;
      const bool planted=plant();
      A().facing=1;
      run(30,press_at(0,1,0,&Input::attack));
      run(14,nullptr);
      auto& b=B();
      b.p=o.at+glm::vec2(.7f,0);b.v={};b.facing=-1;b.grounded=true;
      return planted && o.stored==0;
    };
    const bool ready=armed();
    int release=-1;
    run(30,[](int t,Seat& in){in[0].special=t==0;},[&](int t){if (release<0 && A().ore.strike>0) release=t;});
    const float reference=B().percent;
    int fire=-1,kind=0,cool=0,cast=-1;
    bool struck=false,cut=false;
    float rival=-1;
    for (int f=0;f<release && fire<0;++f) {
      armed();
      int hit=-1;
      bool seen=false;
      run(30,[f](int t,Seat& in){in[0].special=t==0;in[1].attack=t==f;},[&](int t){
        seen|=A().ore.strike>0;
        if (hit>=0 || A().percent<=0) return;
        hit=t;
        if (t==release) {kind=A().ore.gone_kind;cool=A().ore.cooldown;cast=A().ore.cast;cut=A().ore.shadow<0 && A().action!=Action::Special;}
      });
      if (hit==release) {fire=f;struck=seen;rival=B().percent;}
    }
    verdict(ready && release>=0 && same(reference,4.2f) && fire>=0 && !struck && same(rival,0) && kind==1 && cool>0 && cast==0 && cut,
            "replay_cancelled_by_hit_on_release_tick","release_tick="+std::to_string(release)+" uninterrupted_dealt="+num(reference)+" rival_fire_tick="+std::to_string(fire)+
            " replay_struck="+std::to_string(struck)+" rival_took="+num(rival)+" gone_kind="+std::to_string(kind)+" cooldown="+std::to_string(cool)+
            " cast="+std::to_string(cast)+" cancelled="+std::to_string(cut));
  }

  {
    int deck=-1;
    for (size_t i=0;i<state.arenas.size();++i) if (state.arenas[i].hazard==2) deck=int(i);
    const int kept_arena=state.arena;
    const auto kept_flags=state.flags;
    const bool flagged=state.on("hazards");
    auto slide=[](int t){return 5.f*std::sin(float(t)/60.f*.785398f);};
    bool planted=false,returned=false,arrived=false,stood=false,fell=false;
    float moved=0,drift=1e9f,miss=1e9f;
    if (deck>=0) {
      state.arena=deck;
      if (!flagged) state.flags["hazards"]=true;
      state.rules.hazards=true;
      arrange(8.f,false);
      auto& o=A().ore;
      A().p={slide(state.ticks),2.4f};A().v={};A().grounded=true;
      B().p={-6.f,0};B().v={};B().grounded=true;
      planted=plant() && std::abs(o.at.y-2.4f)<.07f;
      const float from=slide(state.ticks),rel=o.at.x-from;
      run(10,[](int,Seat& in){in[0].x=-1;in[0].walk=true;});
      run(6,nullptr);
      run(60,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;},[&](int){
        if (o.returning && !returned) {returned=true;moved=std::abs(slide(state.ticks)-from);drift=std::abs(o.dest.x-slide(state.ticks)-rel);}
        if (returned && !arrived && o.arrive>0) {arrived=true;miss=glm::length(A().p-o.dest);}
        if (arrived && A().p.y<2.f) fell=true;
      });
      stood=arrived && A().grounded && std::abs(A().p.y-2.4f)<.07f && std::abs(A().p.x-slide(state.ticks))<1.5f;
    }
    const bool clean=A().percent==0 && heard("c_orehagora_return");
    state.arena=kept_arena;
    state.flags=kept_flags;
    state.rules.hazards=false;
    verdict(deck>=0 && planted && returned && moved>.5f && drift<.03f && arrived && miss<.05f && stood && !fell && clean,"return_to_shadow_on_moving_platform",
            "arena="+std::to_string(deck)+" planted="+std::to_string(planted)+" platform_moved="+num(moved)+" shadow_drift="+num(drift)+" arrival_miss="+num(miss)+
            " stood_on_platform="+std::to_string(stood)+" fell="+std::to_string(fell)+" cue="+std::to_string(heard("c_orehagora_return"))+
            " state_injected_platform_start=1 state_injected_hazards="+std::to_string(!flagged));
  }

  auto hang_out=[&](int side,float out,float low) {
    arrange(8.f,false);
    auto& a=A();
    a.p={side*(edge+out),low};a.v={};a.grounded=false;a.recovered=false;a.air_jumps=0;a.facing=-side;a.ore.last=a.p;
    auto& b=B();
    b.p={-side*6.f,0};b.v={};b.grounded=true;
  };
  auto rise_in=[](int when,int x){return [=](int t,Seat& in){if (t==when) {in[0].special=true;in[0].y=1;in[0].x=x;}};};
  bool cast_pic=false,teleport_pic=false,reversal_pic=false,arrival_pic=false;
  for (int side:{1,-1}) {
    film=side>0;
    hang_out(side,1.8f,-.8f);
    auto& o=A().ore;
    const float lip=side*(edge-.3f);
    B().p={lip-side*1.6f,0};B().facing=side;
    int cast_at=-1;
    bool marker=false,helpless=false;
    float top=-99;
    run(24,rise_in(0,-side),[&](int t){
      const auto& a=A();
      if (cast_at<0 && a.ore.cast==5) cast_at=t;
      marker|=a.ore.night>=0 && a.ore.flash>0;
      top=std::max(top,a.v.y);
      helpless|=a.helpless;
      if (side>0 && !cast_pic && a.ore.cast==5 && a.frame>=6) cast_pic=snap("captures/night_rise_cast");
    });
    const glm::vec2 mark=o.night_at;
    const bool cast_ok=cast_at>=0 && cast_at<2 && marker && o.night>=0 && same(mark.x,lip) && same(mark.y,0) && A().recovered && top<5.f && !helpless &&
                       heard("c_orehagora_plant") && B().percent==0;
    verdict(cast_ok,std::string("night_rise_cast_")+(side>0?"right":"left"),"cast_tick="+std::to_string(cast_at)+" mark="+num(mark.x)+","+num(mark.y)+" lip="+num(lip)+
            " recovered="+std::to_string(A().recovered)+" peak_vy="+num(top)+" helpless="+std::to_string(helpless)+" cue="+std::to_string(heard("c_orehagora_plant")));
    int warp=-1,lag=0;
    bool still=true;
    run(30,rise_in(6,0),[&](int t){
      const auto& a=A();
      if (a.ore.cast==6 && a.frame>0 && a.frame<6) still&=std::abs(a.v.x)<.01f && std::abs(a.v.y)<.01f;
      if (warp<0 && a.ore.arrive>0) {
        warp=t;
        if (side>0 && !arrival_pic) arrival_pic=snap("captures/night_rise_arrival");
      }
      lag=std::max(lag,a.ore.arrive);
      if (side>0 && !teleport_pic && a.ore.cast==6 && a.frame>=3) teleport_pic=snap("captures/night_rise_teleport");
    });
    const bool landed_ok=warp>=0 && std::abs(A().p.x-mark.x)<.05f && std::abs(A().p.y-mark.y)<.05f && A().grounded && o.night<0 && lag>=13 && still &&
                         heard("c_orehagora_return") && B().percent==0 && B().damage_at<0;
    verdict(landed_ok,std::string("night_rise_teleport_")+(side>0?"right":"left"),"warp_tick="+std::to_string(warp)+" end="+num(A().p.x)+","+num(A().p.y)+" mark="+num(mark.x)+
            " grounded="+std::to_string(A().grounded)+" arrival_lag="+std::to_string(lag)+" held_still="+std::to_string(still)+" rival_took="+num(B().percent));
  }
  film=false;

  hang_out(1,1.8f,-.8f);
  {
    auto& o=A().ore;
    run(24,rise_in(0,-1));
    const float from=A().p.x;
    run(16,[](int,Seat& in){in[0].x=1;});
    const float drift=A().p.x-from;
    const bool kept=o.night>=0;
    run(10,rise_in(0,0));
    verdict(kept && drift>.1f && A().grounded && std::abs(A().p.x-(edge-.3f))<.05f,"night_rise_drift_then_teleport",
            "drift="+num(drift)+" decoy_kept="+std::to_string(kept)+" end="+num(A().p.x)+" grounded="+std::to_string(A().grounded));
  }

  hang_out(1,1.8f,-.8f);
  {
    auto& o=A().ore;
    const glm::vec2 hold=A().p;
    int alive=0,kind=0;
    bool refused=true;
    run(90,[](int t,Seat& in){if (!t || t==80) {in[0].special=true;in[0].y=1;in[0].x=t?0:-1;}},[&](int t){
      A().p=hold;A().v={};
      if (o.night>=0) ++alive;
      else if (alive && !kind) kind=o.gone_kind;
      if (t>=80 && A().action==Action::Special) refused=false;
    });
    verdict(alive>=71 && alive<=72 && kind==2 && refused && A().recovered,"night_rise_expires_at_72_without_second_recovery",
            "alive="+std::to_string(alive)+" gone_kind="+std::to_string(kind)+" late_tap_refused="+std::to_string(refused)+" state_injected_hold=1");
  }

  struct Rise {int accept=-1,broke=-1,special=-1;bool warped=false;glm::vec2 mark{};};
  auto rise_twice=[&](int n,bool guard,const std::function<void(int,Seat&)>& later) {
    hang_out(1,1.8f,-.8f);
    if (guard) {B().p={edge-.75f,0};B().facing=1;}
    auto& o=A().ore;
    const glm::vec2 hold=A().p;
    Rise r;
    run(n,[&](int t,Seat& in){if (!t) {in[0].special=true;in[0].y=1;in[0].x=-1;}else if (later) later(t,in);},[&](int t){
      if (!t) r.mark=o.night_at;
      if (o.cast<6 && r.accept<0) {A().p=hold;A().v={};}
      if (r.accept<0 && o.cast==6) r.accept=t;
      if (r.broke<0 && t && o.night<0 && o.gone_kind==1) r.broke=t;
      if (t && A().action==Action::Special) r.special=t;
      r.warped|=o.cast==7 && o.arrive>0;
    });
    return r;
  };
  auto tap=[](int when){return [=](int t,Seat& in){if (t==when) {in[0].special=true;in[0].y=1;}};};
  for (int late:{66,71}) {
    const Rise r=rise_twice(90,false,tap(late));
    const bool ok=r.accept==late && r.warped && std::abs(A().p.x-r.mark.x)<.05f && std::abs(A().p.y-r.mark.y)<.05f && A().grounded && A().ore.night<0;
    verdict(ok,"night_rise_late_tap_"+std::to_string(late)+"_completes","accept_tick="+std::to_string(r.accept)+" teleported="+std::to_string(r.warped)+
            " end="+num(A().p.x)+","+num(A().p.y)+" mark="+num(r.mark.x)+","+num(r.mark.y)+" state_injected_hold=1");
  }
  {
    const Rise r=rise_twice(40,false,tap(4));
    verdict(r.accept>=23 && r.accept<=24 && r.warped && std::abs(A().p.x-r.mark.x)<.05f && A().grounded,"night_rise_quick_double_tap_buffers",
            "accept_tick="+std::to_string(r.accept)+" teleported="+std::to_string(r.warped)+" end="+num(A().p.x)+" state_injected_hold=1");
  }
  {
    const Rise r=rise_twice(60,false,[](int t,Seat& in){in[0].special=t<40;in[0].y=t<40?1:0;});
    verdict(r.accept<0 && !r.warped && A().ore.night>=0,"night_rise_held_button_never_reactivates",
            "accept_tick="+std::to_string(r.accept)+" teleported="+std::to_string(r.warped)+" night="+std::to_string(A().ore.night)+" state_injected_hold=1");
  }
  {
    auto rival=[](int t,Seat& in){in[1].attack=t==40;};
    const Rise dry=rise_twice(80,true,rival);
    const int when=dry.broke-3;
    Rise r;
    if (dry.broke>=0 && when>=24) r=rise_twice(80,true,[=](int t,Seat& in){rival(t,in);if (t==when) {in[0].special=true;in[0].y=1;}});
    verdict(r.accept==when && r.broke>=r.accept && r.broke<=r.accept+5 && !r.warped && A().ore.night<0 && heard("c_orehagora_break") && A().percent==0,
            "night_rise_break_during_teleport_cancels","break_tick="+std::to_string(r.broke)+" accept_tick="+std::to_string(r.accept)+" teleported="+std::to_string(r.warped)+
            " dry_break="+std::to_string(dry.broke)+" state_injected_hold=1");
  }
  {
    const Rise r=rise_twice(90,false,tap(72));
    verdict(r.accept<0 && !r.warped && A().ore.night<0 && A().ore.gone_kind==2 && r.special<72 && A().recovered,"night_rise_expired_tap_rejected",
            "accept_tick="+std::to_string(r.accept)+" teleported="+std::to_string(r.warped)+" last_special_tick="+std::to_string(r.special)+" gone_kind="+std::to_string(A().ore.gone_kind)+
            " state_injected_hold=1");
  }

  hang_out(1,1.8f,-.8f);
  {
    auto& o=A().ore;
    B().p={edge-.75f,0};B().facing=1;
    run(26,[](int t,Seat& in){if (!t) {in[0].special=true;in[0].y=1;in[0].x=-1;}in[1].attack=t==14;});
    const bool broke=o.night<0 && o.gone_kind==1 && heard("c_orehagora_break");
    run(4,rise_in(0,0));
    verdict(broke && A().action!=Action::Special && A().percent==0,"night_rise_decoy_breaks",
            "broken="+std::to_string(broke)+" gone_kind="+std::to_string(o.gone_kind)+" tap_after_break="+std::to_string(int(A().action))+" self="+num(A().percent));
  }

  arrange(8.f,false);
  {
    auto& o=A().ore;
    A().p={4.f,0};A().ore.last=A().p;
    B().p={4.7f,0};B().v={};B().facing=-1;
    int cast=0;
    run(20,[](int t,Seat& in){if (!t) {in[0].special=true;in[0].y=1;}in[1].attack=t==2;},[&](int){cast=std::max(cast,o.cast);});
    verdict(cast==5 && A().percent>0 && o.night<0 && o.gone_kind==1 && o.cast==0 && A().action!=Action::Special,"night_rise_cast_cancelled_by_hit",
            "cast_seen="+std::to_string(cast)+" self="+num(A().percent)+" night="+std::to_string(o.night)+" gone_kind="+std::to_string(o.gone_kind));
  }

  hang_out(1,1.8f,-.8f);
  {
    auto& o=A().ore;
    bool lost=false;
    run(26,rise_in(0,-1),[&](int t){if (t==2) o.night_at={edge+3.f,0};if (t==3) lost=o.night<0 && o.gone_kind==2;});
    run(4,rise_in(0,0));
    verdict(lost && A().action!=Action::Special,"night_rise_rejects_lost_destination","lost="+std::to_string(lost)+" tap_action="+std::to_string(int(A().action))+" state_injected_destination=1");
  }

  hang_out(1,5.f,-.8f);
  {
    auto& o=A().ore;
    float top=-99;
    bool helpless=false;
    run(36,rise_in(0,-1),[&](int){top=std::max(top,A().v.y);helpless|=A().helpless;});
    verdict(o.night<0 && top>10.f && helpless && A().recovered,"night_rise_no_landing_falls_back_to_leap",
            "night="+std::to_string(o.night)+" peak_vy="+num(top)+" helpless="+std::to_string(helpless));
  }

  arrange(8.f,false);
  {
    auto& o=A().ore;
    const bool planted=plant();
    A().p={edge+1.8f,-.8f};A().v={};A().grounded=false;A().recovered=false;A().air_jumps=0;o.last=A().p;
    run(24,rise_in(0,-1));
    const bool cast=o.night>=0 && A().recovered;
    run(3,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;});
    verdict(planted && cast && o.shadow>=0 && !o.returning && A().action!=Action::Special,"night_rise_shares_recovery_with_backtrack",
            "cast="+std::to_string(cast)+" shadow="+std::to_string(o.shadow)+" returning="+std::to_string(o.returning)+" state_injected_position=1");
  }

  {
    int deck=-1;
    for (size_t i=0;i<state.arenas.size();++i) if (state.arenas[i].hazard==2) deck=int(i);
    const int kept_arena=state.arena;
    const auto kept_flags=state.flags;
    const bool flagged=state.on("hazards");
    auto slide=[](int t){return 5.f*std::sin(float(t)/60.f*.785398f);};
    bool cast=false,stood=false;
    float drift=0,moved=0;
    if (deck>=0) {
      state.arena=deck;
      if (!flagged) state.flags["hazards"]=true;
      state.rules.hazards=true;
      arrange(8.f,false);
      auto& o=A().ore;
      A().p={slide(state.ticks),0};A().v={};A().grounded=true;A().ore.last=A().p;
      B().p={-8.f,0};B().v={};B().grounded=true;
      const float from=slide(state.ticks);
      float rel=0;
      run(24,rise_in(0,0),[&](int t){
        if (!t) {cast=o.night>=0 && std::abs(o.night_at.y-2.4f)<.07f;rel=o.night_at.x-slide(state.ticks);}
        else if (o.night>=0) drift=std::max(drift,std::abs(o.night_at.x-slide(state.ticks)-rel));
      });
      moved=std::abs(slide(state.ticks)-from);
      run(30,rise_in(0,0));
      stood=A().grounded && std::abs(A().p.y-2.4f)<.07f && std::abs(A().p.x-slide(state.ticks))<1.5f;
    }
    state.arena=kept_arena;
    state.flags=kept_flags;
    state.rules.hazards=false;
    verdict(deck>=0 && cast && moved>.3f && drift<.03f && stood,"night_rise_tracks_moving_platform",
            "arena="+std::to_string(deck)+" cast="+std::to_string(cast)+" platform_moved="+num(moved)+" decoy_drift="+num(drift)+" stood="+std::to_string(stood)+
            " state_injected_hazards="+std::to_string(!flagged));
  }

  auto armed_right=[&] {
    arrange(9.f,false);
    auto& o=A().ore;
    const bool planted=plant();
    A().facing=1;
    run(30,press_at(0,1,0,&Input::attack));
    run(10,[](int,Seat& in){in[0].x=1;});
    run(14,nullptr);
    return planted && o.stored==0 && o.stored_facing==1 && A().p.x>o.at.x+.4f;
  };
  film=true;
  {
    const bool ready=armed_right();
    auto& o=A().ore;
    int flip=-1;
    bool auto_fired=false;
    run(42,press_at(0,-1,0,&Input::special),[&](int t){
      if (flip<0 && o.turn==12) flip=t;
      auto_fired|=o.strike>0;
      if (!reversal_pic && o.turn==6) {
        state.camera={(A().p.x+o.at.x)*.5f,1.6f};
        state.view_width=std::max(4.5f,std::abs(A().p.x-o.at.x)+3.f);
        reversal_pic=shot("captures/slipstream_reversal",false,false,true);
      }
    });
    const bool turned=flip>=0 && o.stored_facing==-1 && o.flipped && o.stored==0 && o.shadow>=0 && heard("parry") && !auto_fired && A().p.x<o.at.x;
    verdict(ready && turned,"slipstream_reverses_stored_tilt","flip_tick="+std::to_string(flip)+" stored_facing="+std::to_string(o.stored_facing)+" end="+num(A().p.x)+
            " shadow_x="+num(o.at.x)+" cue="+std::to_string(heard("parry"))+" auto_fired="+std::to_string(auto_fired));
    run(42,press_at(0,1,0,&Input::special));
    const bool once=o.stored_facing==-1 && A().p.x>o.at.x;
    verdict(ready && turned && once,"slipstream_reversal_once","stored_facing_after_second_cross="+std::to_string(o.stored_facing)+" end="+num(A().p.x));
    auto& b=B();
    b.p=o.at+glm::vec2(-.7f,0);b.v={};b.facing=1;b.grounded=true;
    const float before=b.percent;
    float push=0;
    int facing=0;
    run(30,press_at(0,0,0,&Input::special),[&](int){if (!facing && o.strike>0) {facing=o.strike_facing;push=B().launch.x+B().v.x;}});
    verdict(ready && turned && same(B().percent-before,4.2f) && facing==-1 && push<0,"slipstream_reversed_replay_release",
            "dealt="+num(B().percent-before)+" strike_facing="+std::to_string(facing)+" release_x="+num(push)+" state_injected_rival_position=1");
  }
  film=false;

  {
    const bool ready=armed_right();
    auto& o=A().ore;
    run(42,press_at(0,-1,0,&Input::special));
    const bool flipped=o.flipped;
    bool back=false,fired=false;
    run(14,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;},[&](int){back|=o.returning;fired|=o.strike>0;});
    verdict(ready && flipped && back && !fired && B().percent==0,"slipstream_reversal_keeps_backtrack",
            "flipped="+std::to_string(flipped)+" returning="+std::to_string(back)+" auto_fired="+std::to_string(fired));
  }

  arrange(9.f,false);
  {
    auto& o=A().ore;
    const bool planted=plant();
    run(12,[](int,Seat& in){in[0].x=1;});
    run(14,nullptr);
    run(42,press_at(0,-1,0,&Input::special));
    verdict(planted && o.shadow>=0 && o.stored<0 && !o.flipped && o.stored_facing==1 && o.turn==0 && A().p.x<o.at.x,"slipstream_without_stored_tilt_changes_nothing",
            "flipped="+std::to_string(o.flipped)+" stored_facing="+std::to_string(o.stored_facing)+" end="+num(A().p.x));
  }

  hang_out(1,1.8f,-.8f);
  {
    auto& o=A().ore;
    A().level=6;
    bool cast=false,warped=false,landed=false;
    run(80,[&](int,Seat& in){in[0]=state.bot(0);},[&](int){
      cast|=o.cast==5;
      if (o.cast==7 && o.arrive>0) {warped=true;landed|=A().grounded && std::abs(A().p.x)<edge;}
    });
    verdict(cast && warped && landed && A().stock==2,"cpu_night_rise_recovers",
            "cast="+std::to_string(cast)+" teleported="+std::to_string(warped)+" landed_on_stage="+std::to_string(landed)+" stock="+std::to_string(A().stock));
  }

  hang_out(1,1.8f,-.8f);
  {
    auto& o=A().ore;
    A().level=6;
    run(24,rise_in(0,-1));
    const glm::vec2 hold=A().p;
    B().p=o.night_at;B().v={};B().grounded=true;
    bool drifted=false,early=false;
    int warp_at=-1;
    run(50,[&](int,Seat& in){in[0]=state.bot(0);if (o.night>=0 && o.night<60) {drifted|=in[0].x==-1;early|=in[0].special;}},[&](int){
      if (o.cast<6 && o.night>=0) {A().p=hold;A().v={};}
      if (warp_at<0 && o.cast>=6) warp_at=o.night>=0?o.night:99;
    });
    verdict(drifted && !early && warp_at>=60,"cpu_drifts_while_decoy_guarded","drift_input="+std::to_string(drifted)+" tapped_early="+std::to_string(early)+
            " teleport_window_tick="+std::to_string(warp_at)+" state_injected_hold=1");
  }

  {
    const bool ready=armed_right();
    auto& o=A().ore;
    A().level=6;
    auto& b=B();
    b.p=o.at+glm::vec2(-1.4f,0);b.v={};b.facing=1;b.grounded=true;
    bool slipped=false,turned=false;
    run(80,[&](int,Seat& in){in[0]=state.bot(0);},[&](int){slipped|=A().action==Action::Special && A().variant==1;turned|=o.turn==12;});
    verdict(ready && slipped && turned,"cpu_uses_slipstream_reversal",
            "slipstream="+std::to_string(slipped)+" reversed="+std::to_string(turned)+" stored_facing="+std::to_string(o.stored_facing)+" rival_took="+num(B().percent)+
            " state_injected_rival_position=1");
  }

  if (cast_pic) shots["night_rise_cast"]="captures/night_rise_cast.png";
  if (teleport_pic) shots["night_rise_teleport"]="captures/night_rise_teleport.png";
  if (reversal_pic) shots["slipstream_reversal"]="captures/slipstream_reversal.png";
  if (arrival_pic) shots["night_rise_arrival"]="captures/night_rise_arrival.png";
  verdict(cast_pic && teleport_pic && reversal_pic && arrival_pic,"upgrade_captures","night_rise_cast="+std::to_string(cast_pic)+" night_rise_teleport="+std::to_string(teleport_pic)+
          " slipstream_reversal="+std::to_string(reversal_pic)+" night_rise_arrival="+std::to_string(arrival_pic));

  arrange(9.f,false);
  run(30,nullptr);
  {
    const auto& a=A();
    const bool still=a.action==Action::Neutral && a.grounded && a.stock>0;
    state.camera={a.p.x,1.73f};
    state.view_width=3.85f;
    const bool idle=shot("idle");
    state.camera={a.p.x,a.p.y+1.54f};
    state.view_width=3.2f;
    const bool angled=shot("inspection",false,true);
    const bool front=shot("closeup",false,false,true);
    verdict(still && idle && angled && front,"native_idle_and_inspection_shots",
            "idle="+std::to_string(idle)+" inspection="+std::to_string(angled)+" closeup="+std::to_string(front)+" action="+std::to_string(int(a.action)));
  }

  arrange(9.f,false);
  {
    auto& o=A().ore;
    const bool planted=plant();
    run(30,press_at(0,1,0,&Input::attack));
    run(12,[](int,Seat& in){in[0].x=-1;});
    run(14,nullptr);
    state.camera={(A().p.x+o.at.x)*.5f,1.6f};
    state.view_width=std::max(4.6f,std::abs(A().p.x-o.at.x)+3.f);
    const float half=state.view_width*(state.camera_wide?.56f:.45f);
    const bool armed=A().stock>0 && o.shadow>=0 && o.stored==0 && o.stored_facing==1 && o.cast==0;
    const bool framed=std::abs(o.at.x-state.camera.x)+.4f<half && std::abs(A().p.x-state.camera.x)+.4f<half;
    const bool pic=armed && framed && shot("gimmick",false,false,true);
    verdict(planted && armed && framed && pic,"gimmick_stored_tilt_on_screen",
            "shadow="+std::to_string(o.shadow)+" stored="+std::to_string(o.stored)+" facing="+std::to_string(o.stored_facing)+" at="+num(o.at.x)+
            " camera="+num(state.camera.x)+" half_width="+num(half)+" shot="+std::to_string(pic));
  }

  arrange(.6f,false);
  {
    float before=-1;
    int pose[3]={-1,-1,-1};
    float gain[3]={-1,-1,-1};
    run(24,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},[&](int t){
      if (t==15) before=B().percent;
      if (t>=16 && t<19) {pose[t-16]=A().action==Action::Grab && A().caught==1?20-A().pummel:-1;gain[t-16]=B().percent-before;}
    });
    const bool ok=same(before,0) && pose[0]==1 && pose[1]==2 && pose[2]==3 && same(gain[0],0) && same(gain[1],0) && same(gain[2],1.2f);
    verdict(ok,"pummel_hits_on_frame_3","frames="+std::to_string(pose[0])+","+std::to_string(pose[1])+","+std::to_string(pose[2])+
            " dealt="+num(gain[0])+","+num(gain[1])+","+num(gain[2]));
  }

  const float body=state.profiles[0].width*.35f;
  auto reach_pair=[&](const std::string& key,float gap,bool air,int n,Action act,int var,int dir,float limit,
                      const std::function<void(Fighter&,Fighter&)>& prep,const std::function<void(int,Seat&)>& script) {
    float home=0;
    auto setup=[&](float off){arrange(gap,air);if (prep) prep(A(),B());home=A().p.x*dir;B().p.x=dir*(home+off);B().v.x=0;};
    setup(-6.f);
    float ref=0,reach_max=-1e9f;
    bool marked=false;
    run(n,script,[&](int){
      const auto& a=A();
      if (a.action!=act || a.variant!=var) return;
      const bool open=act==Action::Special && var==1?a.ore.palm>0:a.frame>=a.move.start;
      if (open && !marked) {marked=true;ref=a.p.x*dir-home;}
      if (a.frame>=a.move.start && a.frame<a.move.start+a.move.active) reach_max=std::max(reach_max,a.p.x*dir-home);
    });
    const bool probe=marked && B().percent==0;
    setup(ref+limit-.1f);
    run(n,script);
    const float inside=B().percent;
    setup(reach_max+limit+.1f);
    run(n,script);
    const bool outside=B().percent==0 && B().damage_at<0;
    verdict(probe && inside>0 && outside,"reach_"+key,"limit="+num(limit)+" in_range_dealt="+num(inside)+" out_of_range_dealt="+num(B().percent)+
            " first_active="+num(ref)+" farthest_active="+num(reach_max));
  };
  reach_pair("jab",.71f,false,30,Action::Jab,0,1,1.f+body,nullptr,press_at(0,0,0,&Input::attack));
  reach_pair("dash_attack",1.48f,false,50,Action::Dash,0,1,1.2f+body,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack));
  reach_pair("tilt_forward",.71f,false,40,Action::Tilt,0,1,1.35f+body,nullptr,press_at(0,1,0,&Input::attack));
  reach_pair("tilt_up",.71f,false,40,Action::Tilt,1,1,1.1f+body,nullptr,press_at(0,0,1,&Input::attack));
  reach_pair("tilt_down",.71f,false,40,Action::Tilt,2,1,1.15f+body,nullptr,press_at(0,0,-1,&Input::attack));
  reach_pair("aerial_neutral",.71f,true,40,Action::Air,0,1,.95f+body,nullptr,press_at(0,0,0,&Input::attack));
  reach_pair("aerial_forward",.71f,true,40,Action::Air,1,1,1.15f+body,nullptr,press_at(0,1,0,&Input::attack));
  reach_pair("aerial_back",-.9f,true,40,Action::Air,2,-1,1.2f+body,nullptr,press_at(0,-1,0,&Input::attack));
  reach_pair("aerial_up",.4f,true,40,Action::Air,3,1,.6f,[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+.95f};b.v.y=a.v.y;},press_at(0,0,1,&Input::attack));
  reach_pair("aerial_down",.3f,true,60,Action::Air,4,1,.9f+body,[](Fighter& a,Fighter& b){a.p={0,1.9f};a.v={};b.p={.15f,0};b.v={};b.grounded=true;},
             press_at(0,0,-1,&Input::attack));
  reach_pair("heavy_forward",.71f,false,70,Action::Heavy,0,1,1.4f+body,nullptr,press_at(0,1,0,&Input::heavy));
  reach_pair("heavy_up",.5f,false,60,Action::Heavy,1,1,.55f,nullptr,press_at(0,0,1,&Input::heavy));
  reach_pair("heavy_down",.71f,false,60,Action::Heavy,2,1,1.3f+body,nullptr,press_at(0,0,-1,&Input::heavy));
  reach_pair("special_side",2.f,false,50,Action::Special,1,1,1.f+body,nullptr,press_at(0,1,0,&Input::special));
  reach_pair("special_up",.5f,false,70,Action::Special,2,1,1.f+body,nullptr,press_at(0,0,1,&Input::special));
  reach_pair("signature",1.22f,false,110,Action::Signature,0,1,1.2f+body,[](Fighter& a,Fighter&){a.meter=100;},press_at(0,0,0,&Input::signature));

  {
    json spec=record;
    spec["versus"]["platform"]["data"]=dir+"/fixture/duel_runtime.json";
    const auto duel=PlatformFight::make(spec);
    auto slot=[&](const std::string& id){int k=-1;if (duel) for (size_t i=0;i<duel->profiles.size();++i) if (duel->profiles[i].id==id) k=int(i);return k;};
    const int own=slot("c_orehagora");
    if (duel) {
      for (size_t i=0;i<duel->arenas.size();++i) if (duel->arenas[i].id=="observatory") duel->arena=int(i);
      duel->rules=state.rules;
    }
    const char* rival_ids[]={"f16","f01","f14","f04"};
    const char* rival_names[]={"Sheik","Mario","Bowser","Samus"};
    for (int r=0;r<4;++r) {
      const int foe=slot(rival_ids[r]);
      const std::string name=std::string("whiff_punished_by_")+rival_ids[r];
      if (own<0 || foe<0 || duel->profiles[foe].name!=rival_names[r]) {verdict(false,name,"duel fixture is missing c_orehagora or "+std::string(rival_ids[r]));continue;}
      auto& s=*duel;
      s.choices[0]=own;
      s.choices[1]=foe;
      s.start();
      s.screen=Screen::Match;
      s.countdown=0;
      auto& a=s.fighters[0];
      auto& b=s.fighters[1];
      a.p={0,0};b.p={-.9f,0};
      a.v={};b.v={};
      a.facing=b.facing=1;
      a.grounded=b.grounded=true;
      int landed=-1,hit_frame=-1;
      bool recovering=false;
      for (int t=0;t<70 && landed<0;++t) {
        Seat in{};
        in[0].heavy=t==0;
        in[0].x=t==0?1:0;
        in[1].attack=t==22;
        const bool late=a.action==Action::Heavy && a.variant==0 && a.frame>=a.move.start+a.move.active && a.frame<a.move.total;
        const float had=a.percent;
        s.step(in);
        if (a.percent>had) {landed=t;hit_frame=a.frame;recovering=late && a.attacker==1;}
      }
      verdict(landed>=0 && recovering && b.percent==0,name,"rival="+s.profiles[foe].name+" punish_tick="+std::to_string(landed)+" ore_frame="+std::to_string(hit_frame)+
              " in_recovery="+std::to_string(recovering)+" ore_took="+num(a.percent)+" rival_took="+num(b.percent));
    }
  }

  state.rules.stocks=2;
  state.rules.minutes=4;
  state.choices[0]=hero;
  state.choices[1]=0;
  state.levels[0]=6;
  state.levels[1]=6;
  state.start();
  game.ai=true;
  int plants=0,replays=0,returns=0,match_frames=0,match_ticks=0,was_cast=0,rises=0,warps=0,flips=0;
  bool had=false,was_returning=false;
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& o=state.fighters[0].ore;
    if (o.shadow>=0 && !had) ++plants;
    if (o.cast==2 && was_cast!=2) ++replays;
    if (o.returning && !was_returning) ++returns;
    if (o.cast==5 && was_cast!=5) ++rises;
    if (o.cast==6 && was_cast!=6) ++warps;
    if (o.turn==12) ++flips;
    had=o.shadow>=0;was_cast=o.cast;was_returning=o.returning;
    if (!state.countdown && match_ticks%2==0 && match_frames<1500) {
      char n[40];
      std::snprintf(n,sizeof(n),"frames/frame_%05d",filmed);
      if (shot(n)) ++filmed,++match_frames;
    }
  }
  game.ai=false;
  const bool ended=state.screen==Screen::Results && state.winner>=0;
  const bool result_shot=ended && shot("match_results",true);
  verdict(ended && result_shot && match_frames>0,"full_match_to_results","ticks="+std::to_string(state.ticks)+" winner="+std::to_string(state.winner)+
          " losses="+std::to_string(state.losses.size())+" frames="+std::to_string(match_frames));
  verdict(plants>0,"cpu_uses_second_step","plants="+std::to_string(plants)+" replays="+std::to_string(replays)+" returns="+std::to_string(returns)+
          " night_casts="+std::to_string(rises)+" night_teleports="+std::to_string(warps)+" reversals="+std::to_string(flips));
  return finish(json{{"ticks",state.ticks},{"winner",state.winner},{"losses",state.losses.size()},{"plants",plants},{"replays",replays},{"returns",returns},
                     {"night_casts",rises},{"night_teleports",warps},{"reversals",flips},{"frames",match_frames}});
}
