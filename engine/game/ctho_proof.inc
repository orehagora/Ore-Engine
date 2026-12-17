if (fixture=="ctho_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_forward","tilt_up","tilt_down","aerial_neutral","aerial_forward","aerial_back",
    "aerial_up","aerial_down","heavy_forward","heavy_up","heavy_down","special_neutral","special_side","special_up","special_down",
    "grab","pummel","throw_forward","throw_back","throw_up","throw_down","taunt_up","taunt_side","taunt_down","signature"};
  const char* cue_ids[]={"c_ctho_lay_yellow","c_ctho_lay_black","c_ctho_armed_yellow","c_ctho_armed_black","c_ctho_flip","c_ctho_hit_yellow",
    "c_ctho_hit_black","c_ctho_guard","c_ctho_miss","c_ctho_blink","c_ctho_geyser","c_ctho_implosion","c_ctho_clear","c_ctho_dry",
    "c_ctho_puff","c_ctho_wave","c_ctho_burst"};
  const char* art_ids[]={"patch_star_outline","patch_star","patch_ripple_outline","patch_ripple","geyser_splash","implosion_ring","wave_yellow","wave_black"};
  const char* switch_ids[]={"fighter_polarity","floor_patch_zones","patch_detonation","status_drag","air_ink_drop","ledge_pull"};
  const std::string staged_root="res://work/custom-fighters/ctho/staged/";
  const std::string game_dir=staged_root+"game/";
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv");
  if (!plog || !ptsv) return std::puts("FAIL c_ctho proof could not open proof.log or events.tsv"),2;
  json verdicts=json::object(),shots=json::object();
  std::vector<std::string> failed,events;
  std::map<std::string,int> ever;
  int filmed=0,ticked=0;
  bool film=true;
  auto num=[](float v){char b[32];std::snprintf(b,sizeof(b),"%.2f",v);return std::string(b);};
  auto same=[](float a,float b){return std::abs(a-b)<.01f;};
  auto between=[](float v,float lo,float hi){return v>=lo && v<=hi;};
  auto verdict=[&](bool ok,const std::string& name,const std::string& detail) {
    verdicts[name]=ok;
    if (!ok) failed.push_back(name);
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_ctho "+name+" "+detail;
    std::puts(line.c_str());
    std::fflush(stdout);
    plog<<line<<"\n";
    plog.flush();
  };
  auto not_run=[&](const std::string& name,const std::string& why){verdict(false,name,"NOT RUN "+why);};
  json match=json::object();
  auto finish=[&]() {
    int have=0;
    for (const char* k:move_keys) have+=shots.contains(k);
    if (have!=27) verdict(false,"move_list_captures",std::to_string(have)+"/27");
    const bool pass=failed.empty() && have==27;
    const json out={{"id","c_ctho"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",shots},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"staged",true},{"preview_dir",game_dir},
      {"published",verdicts.contains("published_isolation")},{"match",match}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_ctho proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
      " captures="+std::to_string(have)+"/27 frames="+std::to_string(filmed);
    std::puts(line.c_str());
    plog<<line<<"\n";
    state.sound={};
    return pass?0:1;
  };
  state.sound=[&](const std::string& id){events.push_back(id);++ever[id];ptsv<<ticked<<"\t"<<id<<"\n";};
  auto heard=[&](const char* id){return std::any_of(events.begin(),events.end(),[&](const std::string& e){return e.rfind(id,0)==0;});};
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
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_ctho") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  const auto profile_file=read_json(res_path(staged_root+"profile.json"));
  const auto published=read_json(res_path("res://assets/games/smash_bros_ultimate/roster.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_0601e4d3d17f98b33647f405/request.json"));
  const auto staged_request=read_json(res_path(staged_root+"request.json"));
  auto lists=[](const json& r) {
    bool on=false;
    if (r.is_object() && r.contains("fighters") && r["fighters"].is_array())
      for (const auto& e:r["fighters"]) on|=e.is_object() && (e.value("profile",std::string())=="c_ctho" || e.value("id",std::string())=="ctho");
    return on;
  };
  const bool listed=lists(published);
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="ctho";});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("profile",std::string())=="c_ctho" && entry.value("staged",false) && !entry.value("verified",true) &&
                    entry.value("page",0)==2 && entry.value("slot",0)==2;
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    const float want_reach[]={1.05f,1.35f,1.25f,1.5f,1.f,1.3f,1.1f};
    bool reach_ok=true;
    for (int k=0;k<7;++k) reach_ok&=same(p.reach[k],want_reach[k]);
    const int want_spec[4][3]={{14,0,38},{10,12,44},{8,14,46},{18,0,32}};
    bool spec_ok=true;
    for (int k=0;k<4;++k) spec_ok&=p.specials[k].start==want_spec[k][0] && p.specials[k].active==want_spec[k][1] && p.specials[k].total==want_spec[k][2];
    spec_ok&=same(p.specials[1].reach,2.f) && same(p.specials[2].reach,1.2f) && same(p.specials[0].reach,1.4f) &&
             same(p.specials[1].impact.damage,6) && same(p.specials[2].impact.damage,6) && same(p.specials[2].impact.angle,84);
    verdict(hero==1 && state.profiles.size()==2 && p.rigged && same(p.weight,90) && same(p.height,1.96f) && same(p.width,.78f) && same(p.run,6.9f) &&
            same(p.tempo,1) && p.jumps==1 && reach_ok && spec_ok && p.name=="ctho" && p.moveset.empty(),
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" width="+num(p.width)+
            " run="+num(p.run)+" jumps="+std::to_string(p.jumps)+" reach="+std::to_string(reach_ok)+" specials="+std::to_string(spec_ok)+" rigged="+std::to_string(p.rigged)+
            " air_drift=default(Mario)");
  } else verdict(false,"staged_profile_loaded","c_ctho missing from the private fixture");
  bool matched=false;
  if (verified) {
    const auto& status=request["status"];
    const json card=request.contains("roster_entry")?request["roster_entry"]:json::object();
    auto mine=entry,theirs=card;
    if (mine.is_object()) {mine.erase("staged");mine.erase("verified");}
    if (theirs.is_object()) theirs.erase("verified");
    const bool same_profile=profile_file.is_object() && request.contains("runtime_profile") && profile_file==request["runtime_profile"];
    matched=status.value("review",std::string())=="passed" && status.value("approval",std::string())=="approved" && same_profile && mine==theirs;
    const auto copies=std::count_if(state.profiles.begin(),state.profiles.end(),[](const auto& p){return p.id=="c_ctho";});
    verdict(matched && copies==1 && state.profiles.size()==2 && !carded && !lists(read_json(dir+"/fixture/roster.json")),"published_isolation",
            "request_matches_staged="+std::to_string(matched)+" profile_matches="+std::to_string(same_profile)+" production_roster="+std::to_string(listed)+
            " fixture_copies="+std::to_string(copies)+" fixture_card_loaded="+std::to_string(carded));
  } else verdict(staged && !listed && !carded && !verified,"not_published",
          "staged_entry="+std::to_string(staged)+" production_roster="+std::to_string(listed)+" card_loaded="+std::to_string(carded)+" request_verified="+std::to_string(verified));
  {
    const bool copy=staged_request.is_object() && request.is_object() && staged_request.value("id",std::string())==request.value("id",std::string()) &&
                    staged_request.value("content_hash",std::string())==request.value("content_hash",std::string()) &&
                    staged_request.value("approval_record",json::object())==request.value("approval_record",json::object());
    const auto first=read_json(res_path("res://work/custom-fighters/requests/cf_da5404d0635b01c3dd05c87f/request.json"));
    const std::string mine=request.is_object()?request.value("created",std::string()):std::string(),theirs=first.is_object()?first.value("created",std::string()):std::string();
    const bool after=!mine.empty() && !theirs.empty() && theirs<mine;
    verdict(copy && after && staged,"staged_request_copy","matches_request="+std::to_string(copy)+" created="+mine+" orehagora_created="+theirs+
            " page2_slot2_after_orehagora="+std::to_string(after && staged));
  }
  if (hero<0 || !(staged || matched)) return finish();
  state.profiles[hero].preview_dir=game_dir;
  {
    std::string missing;
    for (const std::string f:{"model.glb","c_ctho.glb","c_ctho.json","c_ctho_actions.json","c_ctho_palette.png"}) if (!exists(game_dir+f)) missing+=" "+f;
    for (const std::string f:{"card.png","profile.json","roster_entry.json","request.json"}) if (!exists(staged_root+f)) missing+=" "+f;
    verdict(missing.empty(),"staged_files_present",missing.empty()?"preview_dir="+game_dir:"missing:"+missing);
    std::string art,audio;
    for (const char* a:art_ids) if (!exists(game_dir+"c_ctho_"+a+".png")) art+=std::string(" ")+a;
    for (const char* c:cue_ids) if (!exists(game_dir+"audio/"+c+".wav")) audio+=std::string(" ")+c;
    if (!exists(game_dir+"audio/sounds.fragment.json")) audio+=" sounds.fragment.json";
    if (art.empty()) verdict(true,"staged_effect_art","8/8 textures");
    else not_run("staged_effect_art","art/game exports missing, patch, splash, ring and band textures cannot be shown:"+art);
    verdict(audio.empty(),"staged_audio",audio.empty()?"17/17 cues and fragment":"missing:"+audio);
  }
  {
    const auto& features=record["versus"]["platform"].contains("features")?record["versus"]["platform"]["features"]:json::object();
    std::string absent;
    for (const char* k:switch_ids) {
      if (!features.contains(k) || !features[k].is_boolean() || !features[k].get<bool>() || !state.on(k)) absent+=std::string(" ")+k;
      state.flags[k]=true;
    }
    verdict(absent.empty(),"switches_on_in_record",absent.empty()?"six switches on":"off or absent in the record:"+absent);
  }

  const std::string card_id="../../../../../work/custom-fighters/ctho/staged/card";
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
  verdict(rules_seen && arena_seen && roster_seen,"menu_to_character_select",
          "rules="+std::to_string(rules_seen)+" arena="+std::to_string(arena_seen)+" roster="+std::to_string(roster_seen));
  {
    const bool page_one=shot("character_select_page_1",true);
    click(476,455);
    const bool on_two=state.roster_page==1;
    const bool page_two=shot("character_select_page_2",true);
    const int human=state.edit_seat;
    click(51,92);
    const bool human_pick=state.screen==Screen::Roster && state.roster_page==1 && human==0 && state.choices[0]==hero;
    const bool human_shot=shot("character_select_picked",true);
    click(150,460);
    const bool cpu_seat=state.edit_seat==1 && state.roster_page==1;
    click(51,92);
    const bool cpu_pick=state.screen==Screen::Roster && state.choices[1]==hero && state.profiles[state.choices[1]].id=="c_ctho";
    const bool cpu_shot=shot("character_select_cpu",true);
    press(SDL_SCANCODE_PAGEUP);
    const bool key_back=state.roster_page==0;
    press(500);
    const bool pad_next=state.roster_page==1;
    verdict(page_one && on_two && page_two && human_pick && human_shot && key_back && pad_next && state.custom_roster.front().name=="ctho",
            "character_select_page_2_human","page="+std::to_string(state.roster_page+1)+" seat="+std::to_string(human)+" choice="+std::to_string(state.choices[0])+
            " pageup="+std::to_string(key_back)+" bumper="+std::to_string(pad_next)+" fixture_tile=1 live_slot=2");
    verdict(cpu_seat && cpu_pick && cpu_shot,"character_select_page_2_cpu","seat="+std::to_string(state.edit_seat)+" choice="+std::to_string(state.choices[1]));
    const glm::ivec2 card=png_size(staged_root+"card.png"),want=png_size("res://assets/games/smash_bros_ultimate/roster_portraits/cards/f01.png");
    verdict(card.x>0 && card==want,"staged_card_portrait","card="+std::to_string(card.x)+"x"+std::to_string(card.y)+" roster_card="+std::to_string(want.x)+"x"+std::to_string(want.y)+
            " source=approved splash crop, drawn through the card path "+card_id);
    click(578,438);
    verdict(state.screen==Screen::Loading && state.fighters.size()>=2 && state.fighters[0].profile==hero && state.fighters[1].profile==hero,"selected_fighter_loads",
            "screen="+std::to_string(int(state.screen))+" seat0="+std::to_string(state.fighters.empty()?-1:state.fighters[0].profile)+
            " seat1="+std::to_string(state.fighters.size()<2?-1:state.fighters[1].profile));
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
  auto is=[&](Action act,int var){return std::function<bool()>([&state,act,var]{const auto& a=state.fighters[0];return a.action==act && (var<0 || a.variant==var);});};
  auto at=[&](Action act,int var,int f){return std::function<bool()>([&state,act,var,f]{const auto& a=state.fighters[0];return a.action==act && a.variant==var && a.frame>=f;});};
  auto pct=[&]{return "target="+num(B().percent)+" self="+num(A().percent);};
  auto count=[](const Fighter& f){int n=0;for (const auto& p:f.cth.patches) n+=p.live;return n;};
  auto active=[](const Fighter& f){int n=0;for (const auto& p:f.cth.patches) n+=p.live && !p.fading;return n;};
  auto fading=[](const Fighter& f){int n=0;for (const auto& p:f.cth.patches) n+=p.live && p.fading;for (const auto* p:{&f.cth.leaving,&f.cth.leaving2}) n+=p->live && p->fading;return n;};
  auto newest=[](const Fighter& f){int k=-1;for (int i=0;i<int(f.cth.patches.size());++i) if (f.cth.patches[i].live && !f.cth.patches[i].fading && (k<0 || f.cth.patches[i].age<f.cth.patches[k].age)) k=i;return k;};
  auto oldest=[](const Fighter& f){int k=-1;for (int i=0;i<int(f.cth.patches.size());++i) if (f.cth.patches[i].live && !f.cth.patches[i].fading && (k<0 || f.cth.patches[i].age>f.cth.patches[k].age)) k=i;return k;};
  auto snap=[&](const std::string& name,float spread=0.f) {
    const auto& a=A();
    const auto& b=B();
    const float tall=std::max(state.profiles[a.profile].height,state.profiles[b.profile].height);
    float left=std::min(a.p.x,b.p.x-spread),right=std::max(a.p.x,b.p.x+spread);
    float low=std::min(a.p.y,b.p.y),high=std::max(a.p.y,b.p.y)+tall;
    for (const auto* f:{&a,&b}) {
      for (const auto& p:f->cth.patches) if (p.live) {left=std::min(left,p.at.x-p.width*.5f);right=std::max(right,p.at.x+p.width*.5f);low=std::min(low,p.at.y);}
      if (f->cth.drop) {left=std::min(left,f->cth.drop_at.x);right=std::max(right,f->cth.drop_at.x);low=std::min(low,f->cth.drop_at.y);high=std::max(high,f->cth.drop_at.y);}
      if (f->cth.burst>0) {left=std::min(left,f->cth.burst_at.x-.7f);right=std::max(right,f->cth.burst_at.x+.7f);high=std::max(high,f->cth.burst_at.y+3.f);}
    }
    state.camera={(left+right)*.5f,(low+high)*.5f+.8f};
    state.view_width=std::clamp(std::max((right-left+1.6f)/.9f,(high-low+.6f)/.675f),3.2f,12.f);
    return shot(name,false,false,true);
  };
  auto landed=[&](const std::function<bool()>& ready) {
    auto seen=std::make_shared<float>(0.f);
    return std::function<bool()>([&,ready,seen]{const bool now=ready();const bool rose=B().percent>*seen;*seen=B().percent;return now && rose;});
  };
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto brush=[&](int x){run(40,[x](int t,Seat& in){in[0].special=t<14;in[0].x=t>0 && t<14?x:0;});};
  auto flip=[&]{run(34,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;});};
  auto unlock=[&]{for (int i=0;i<120 && A().cth.flip>0;++i) run(1,nullptr);};
  auto pin=[&](Fighter& f,glm::vec2 to){f.p=to;f.v={};f.grounded=to.y<=.01f;};

  auto tick=[&]{game.physics(1.f/60);};
  auto release=[&](const std::vector<int>& keys){for (int k:keys) input.keys[k]=0;input.mouse_buttons=0;PlatformFight::pointer(game,input,true);tick();tick();};
  auto bind=[&](const std::string& name,const std::vector<int>& keys,int mouse,bool air,const std::function<void()>& prep,const std::function<bool()>& seen) {
    arrange(6.f,air);
    A().meter=100;
    if (prep) prep();
    for (int k:keys) input.keys[k]=1;
    input.mouse_buttons=mouse;
    PlatformFight::pointer(game,input,true);
    bool ok=false;
    for (int t=0;t<8 && !ok;++t) {tick();ok=seen();}
    const int action=int(A().action),variant=A().variant;
    release(keys);
    verdict(ok,"input_"+name,"action="+std::to_string(action)+" variant="+std::to_string(variant));
  };
  const int pad_attack=496,pad_heavy=497,pad_special=495,pad_right=490,pad_left=491,pad_up=492,pad_down=493;
  auto running=[&]{A().v.x=state.profiles[hero].run;};
  bind("jab_pad_west",{pad_attack},0,false,nullptr,is(Action::Jab,0));
  bind("jab_mouse_left",{},1,false,nullptr,is(Action::Jab,0));
  bind("dash_attack_key_d",{SDL_SCANCODE_D,pad_attack},0,false,running,is(Action::Dash,0));
  bind("tilt_forward_key_d",{SDL_SCANCODE_D,pad_attack},0,false,nullptr,is(Action::Tilt,0));
  bind("tilt_up_key_w",{SDL_SCANCODE_W,pad_attack},0,false,nullptr,is(Action::Tilt,1));
  bind("tilt_down_key_s",{SDL_SCANCODE_S,pad_attack},0,false,nullptr,is(Action::Tilt,2));
  bind("aerial_neutral_pad",{pad_attack},0,true,nullptr,is(Action::Air,0));
  bind("aerial_forward_key_d",{SDL_SCANCODE_D,pad_attack},0,true,nullptr,is(Action::Air,1));
  bind("aerial_back_key_a",{SDL_SCANCODE_A,pad_attack},0,true,nullptr,is(Action::Air,2));
  bind("aerial_up_key_w",{SDL_SCANCODE_W,pad_attack},0,true,nullptr,is(Action::Air,3));
  bind("aerial_down_key_s",{SDL_SCANCODE_S,pad_attack},0,true,nullptr,is(Action::Air,4));
  bind("heavy_forward_key_e",{SDL_SCANCODE_E},0,false,nullptr,is(Action::Heavy,0));
  bind("heavy_forward_pad_north",{pad_heavy},0,false,nullptr,is(Action::Heavy,0));
  bind("heavy_up_key_e_w",{SDL_SCANCODE_E,SDL_SCANCODE_W},0,false,nullptr,is(Action::Heavy,1));
  bind("heavy_down_key_e_s",{SDL_SCANCODE_E,SDL_SCANCODE_S},0,false,nullptr,is(Action::Heavy,2));
  bind("special_neutral_pad_east",{pad_special},0,false,nullptr,is(Action::Special,0));
  bind("special_neutral_right_click",{},4,false,nullptr,is(Action::Special,0));
  bind("special_side_pad",{pad_right,pad_special},0,false,nullptr,is(Action::Special,1));
  bind("special_side_back_pad",{pad_left,pad_special},0,false,nullptr,is(Action::Special,1));
  bind("special_up_pad",{pad_up,pad_special},0,false,nullptr,is(Action::Special,2));
  bind("special_down_pad",{pad_down,pad_special},0,false,nullptr,is(Action::Special,3));
  bind("grab_key_ctrl",{SDL_SCANCODE_LCTRL},0,false,nullptr,is(Action::Grab,-1));
  bind("grab_pad_lb",{498},0,false,nullptr,is(Action::Grab,-1));
  bind("signature_key_f",{SDL_SCANCODE_F},0,false,nullptr,is(Action::Signature,-1));
  bind("signature_pad_rb",{500},0,false,nullptr,is(Action::Signature,-1));
  bind("jump_key_alt",{SDL_SCANCODE_LALT},0,false,nullptr,[&]{return !A().grounded && A().v.y>0;});
  bind("jump_pad_south",{494},0,false,nullptr,[&]{return !A().grounded && A().v.y>0;});
  bind("shield_key_shift",{SDL_SCANCODE_LSHIFT},0,false,nullptr,[&]{return A().shield;});
  bind("shield_pad_lt",{499},0,false,nullptr,[&]{return A().shield;});
  bind("walk_key_a",{SDL_SCANCODE_A},0,false,nullptr,[&]{return A().v.x<0;});
  bind("taunt_side_key_1",{SDL_SCANCODE_1},0,false,nullptr,is(Action::Taunt,0));
  bind("taunt_up_key_2",{SDL_SCANCODE_2},0,false,nullptr,is(Action::Taunt,1));
  bind("taunt_down_key_3",{SDL_SCANCODE_3},0,false,nullptr,is(Action::Taunt,2));
  auto held=[&](const std::string& name,int key,const std::function<bool()>& seen) {
    arrange(.6f,false);
    input.keys[SDL_SCANCODE_LCTRL]=1;
    tick();
    input.keys[SDL_SCANCODE_LCTRL]=0;
    bool caught=false;
    for (int t=0;t<20 && !caught;++t) {tick();caught=A().caught==1 && B().held_by==0;}
    input.keys[key]=1;
    bool ok=false;
    for (int t=0;t<8 && !ok;++t) {tick();ok=seen();}
    const int action=int(A().action),variant=A().variant;
    release({key});
    verdict(caught && ok,"input_"+name,"caught="+std::to_string(caught)+" action="+std::to_string(action)+" variant="+std::to_string(variant));
  };
  held("pummel_pad_west",pad_attack,[&]{return A().action==Action::Grab && A().pummel>0;});
  held("throw_forward_key_d",SDL_SCANCODE_D,is(Action::Throw,0));
  held("throw_back_key_a",SDL_SCANCODE_A,is(Action::Throw,1));
  held("throw_up_key_w",SDL_SCANCODE_W,is(Action::Throw,2));
  held("throw_down_key_s",SDL_SCANCODE_S,is(Action::Throw,3));

  std::ofstream sheet_rows(dir+"/capture_frames.tsv");
  auto trial=[&](const std::string& key,float gap,bool air,int n,const std::function<void(Fighter&,Fighter&)>& prep,
                 const std::function<void(int,Seat&)>& script,const std::function<bool()>& ready,const std::function<std::string(bool&)>& judge) {
    arrange(gap,air);
    if (prep) prep(A(),B());
    bool captured=false;
    run(n,script,[&](int t){
      if (captured || !ready()) return;
      captured=snap("captures/"+key);
      if (captured) sheet_rows<<key<<" "<<t<<" "<<int(A().action)<<" "<<A().variant<<" "<<A().frame<<" "<<A().charge<<"\n"<<std::flush;
    });
    bool ok=false;
    const std::string detail=judge(ok);
    if (captured) shots[key]="captures/"+key+".png";
    verdict(ok && captured,"move_"+key,detail+" capture="+(captured?"captures/"+key+".png":std::string("missing")));
  };
  auto deals=[&](std::vector<float> wanted){return [&,wanted](bool& ok){ok=false;for (float v:wanted) ok|=same(B().percent,v);return pct();};};
  auto patch_of=[&](float width,int colour){return [&,width,colour](bool& ok){
    const int k=newest(A());
    const bool laid=k>=0 && same(A().cth.patches[k].width,width) && A().cth.patches[k].colour==colour;
    ok=laid;
    return std::string("patch_width=")+(k>=0?num(A().cth.patches[k].width):std::string("none"))+" colour="+(k>=0?std::to_string(A().cth.patches[k].colour):std::string("-"));};};
  auto both=[](std::function<std::string(bool&)> x,std::function<std::string(bool&)> y){return [x,y](bool& ok){bool p=false,q=false;const auto d=x(p)+" "+y(q);ok=p && q;return d;};};

  int chain=0;
  trial("jab",.55f,false,90,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2 && a.frame>=6;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,8);return "chain="+std::to_string(chain)+" "+pct();});
  trial("dash_attack",1.48f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),landed(is(Action::Dash,0)),deals({7,4}));
  trial("tilt_forward",.8f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Tilt,0)),deals({5,7}));
  trial("tilt_up",.8f,false,40,nullptr,press_at(0,0,1,&Input::attack),landed(is(Action::Tilt,1)),deals({6}));
  trial("tilt_down",.8f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(is(Action::Tilt,2)),both(deals({4}),patch_of(.8f,0)));
  trial("aerial_neutral",.8f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(is(Action::Air,0)),deals({6}));
  trial("aerial_forward",.8f,true,44,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Air,1)),deals({7,9}));
  trial("aerial_back",-.9f,true,44,nullptr,press_at(0,-1,0,&Input::attack),landed(is(Action::Air,2)),deals({10,7}));
  trial("aerial_up",.4f,true,40,[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+1.1f};b.v.y=a.v.y;},press_at(0,0,1,&Input::attack),landed(is(Action::Air,3)),deals({6}));
  trial("aerial_down",.3f,true,70,[](Fighter& a,Fighter& b){a.p={0,1.9f};a.v={};b.p={.15f,0};b.v={};b.grounded=true;},
        press_at(0,0,-1,&Input::attack),landed(is(Action::Air,4)),deals({11,6}));
  trial("heavy_forward",.8f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(is(Action::Heavy,0)),deals({14}));
  trial("heavy_up",.5f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(is(Action::Heavy,1)),deals({12}));
  trial("heavy_down",.8f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(is(Action::Heavy,2)),deals({9}));
  trial("special_neutral",6.f,false,40,nullptr,press_at(0,0,0,&Input::special),[&]{return at(Action::Special,0,14)() && count(A())>0;},
        [&](bool& ok){bool laid=false;const auto d=patch_of(1.6f,0)(laid);ok=laid && heard("c_ctho_lay_yellow") && B().percent==0;return d+" lay_cue="+std::to_string(heard("c_ctho_lay_yellow"));});
  trial("special_side",2.f,false,50,nullptr,press_at(0,1,0,&Input::special),landed(is(Action::Special,1)),deals({6}));
  bool rose_helpless=false,rose_spent=false;
  trial("special_up",.5f,false,70,nullptr,[&](int t,Seat& in){if (!t) rose_helpless=rose_spent=false;rose_helpless|=A().helpless;rose_spent|=A().recovered;in[0].special=!t;in[0].y=t?0:1;},
        landed(is(Action::Special,2)),[&](bool& ok){ok=same(B().percent,6) && rose_spent && rose_helpless;return pct()+" recovered="+std::to_string(rose_spent)+" helpless="+std::to_string(rose_helpless);});
  trial("special_down",6.f,false,40,nullptr,press_at(0,0,-1,&Input::special),[&]{return at(Action::Special,3,18)() && A().cth.polarity==1;},
        [&](bool& ok){ok=A().cth.polarity==1 && heard("c_ctho_flip") && B().percent==0;return "polarity="+std::to_string(A().cth.polarity)+" flip_cue="+std::to_string(heard("c_ctho_flip"));});
  trial("grab",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);});
  trial("pummel",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;}),deals({1.2f}));
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1};
  const float throw_damage[]={7,9,6,5};
  for (int d=0;d<4;++d)
    trial(throw_keys[d],.6f,false,80,nullptr,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];},landed(is(Action::Throw,d)),
          [&,d](bool& ok){
            ok=same(B().percent,throw_damage[d]) && B().held_by<0;
            std::string extra;
            if (d==3) {bool laid=false;extra=" "+patch_of(.9f,0)(laid);ok=ok && laid;}
            return pct()+" held_by="+std::to_string(B().held_by)+extra;});
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  const int taunt_total[]={44,50,56};
  for (int k=0;k<3;++k) {
    int taunted=0;
    trial(taunt_keys[k],6.f,false,80,nullptr,[&,k](int t,Seat& in){in[0].taunt=t==0?k+1:0;taunted+=A().action==Action::Taunt && A().variant==k;},at(Action::Taunt,k,20),
          [&](bool& ok){ok=count(A())==0 && A().cth.polarity==0 && A().cth.flip==0 && B().percent==0 && std::abs(taunted-taunt_total[k])<=1;
            return "patches="+std::to_string(count(A()))+" polarity="+std::to_string(A().cth.polarity)+" taunt_ticks="+std::to_string(taunted)+" want="+std::to_string(taunt_total[k]);});
  }
  trial("signature",1.22f,false,130,[](Fighter& a,Fighter&){a.meter=100;},press_at(0,0,0,&Input::signature),at(Action::Signature,0,27),
        [&](bool& ok){ok=same(B().percent,22) && A().meter==0;return pct()+" meter="+num(A().meter);});
  film=false;

  arrange(.6f,false);
  {
    float before=-1;
    float gain[3]={-1,-1,-1};
    int peak=0;
    run(24,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},[&](int t){
      if (t==15) before=B().percent;
      if (t>=16 && t<19) gain[t-16]=B().percent-before;
      if (t>=16) peak=std::max(peak,A().pummel);
    });
    verdict(same(before,0) && same(gain[0],0) && same(gain[1],0) && same(gain[2],1.2f) && between(float(peak),11,12),"pummel_hits_on_frame_3",
            "dealt_by_frame="+num(gain[0])+","+num(gain[1])+","+num(gain[2])+" pummel_window="+std::to_string(peak));
  }

  struct Spec {
    std::string key;
    float gap;
    bool air;
    int n;
    Action act;
    int var, dir;
    float limit;
    std::function<void(Fighter&,Fighter&)> prep;
    std::function<void(int,Seat&)> script;
  };
  const float body=state.profiles[0].width*.35f;
  const auto& reach=state.profiles[hero].reach;
  auto above=[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+1.1f};b.v.y=a.v.y;};
  auto over=[](Fighter& a,Fighter& b){a.p={0,1.9f};a.v={};b.p={.15f,0};b.v={};b.grounded=true;};
  const std::vector<Spec> specs={
    {"jab",.71f,false,30,Action::Jab,0,1,reach[0]+body,nullptr,press_at(0,0,0,&Input::attack)},
    {"dash_attack",1.48f,false,50,Action::Dash,0,1,reach[2]+body,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack)},
    {"tilt_forward",.71f,false,40,Action::Tilt,0,1,reach[1]+body,nullptr,press_at(0,1,0,&Input::attack)},
    {"tilt_up",.71f,false,40,Action::Tilt,1,1,reach[1]+body,nullptr,press_at(0,0,1,&Input::attack)},
    {"tilt_down",.71f,false,40,Action::Tilt,2,1,reach[1]+body,nullptr,press_at(0,0,-1,&Input::attack)},
    {"aerial_neutral",.71f,true,40,Action::Air,0,1,1.1f+body,nullptr,press_at(0,0,0,&Input::attack)},
    {"aerial_forward",.71f,true,44,Action::Air,1,1,reach[5]+body,nullptr,press_at(0,1,0,&Input::attack)},
    {"aerial_back",-.9f,true,44,Action::Air,2,-1,reach[5]+body,nullptr,press_at(0,-1,0,&Input::attack)},
    {"aerial_up",.4f,true,40,Action::Air,3,1,.6f,above,press_at(0,0,1,&Input::attack)},
    {"aerial_down",.3f,true,70,Action::Air,4,1,.3f+state.profiles[0].width*.5f,over,press_at(0,0,-1,&Input::attack)},
    {"heavy_forward",.71f,false,70,Action::Heavy,0,1,reach[3]+body,nullptr,press_at(0,1,0,&Input::heavy)},
    {"heavy_up",.5f,false,60,Action::Heavy,1,1,.55f,nullptr,press_at(0,0,1,&Input::heavy)},
    {"heavy_down",.71f,false,60,Action::Heavy,2,1,reach[3]+body,nullptr,press_at(0,0,-1,&Input::heavy)},
    {"special_side",2.f,false,50,Action::Special,1,1,state.profiles[hero].specials[1].reach+body,nullptr,press_at(0,1,0,&Input::special)},
    {"special_up",.5f,false,70,Action::Special,2,1,state.profiles[hero].specials[2].reach+body,nullptr,press_at(0,0,1,&Input::special)},
    {"signature",1.22f,false,130,Action::Signature,0,1,5.f+body,[](Fighter& a,Fighter&){a.meter=100;},press_at(0,0,0,&Input::signature)},
  };
  auto mirror=[&]{for (Fighter* f:{&A(),&B()}) {f->p.x=-f->p.x;f->v.x=-f->v.x;f->facing=-f->facing;}};
  auto reach_pair=[&](const Spec& m,int side) {
    const int dir=m.dir*side;
    const std::function<void(int,Seat&)> script=[&m,side](int t,Seat& in){m.script(t,in);in[0].x*=side;};
    float home=0;
    auto setup=[&](float off){arrange(m.gap,m.air);if (m.prep) m.prep(A(),B());if (side<0) mirror();home=A().p.x*dir;B().p.x=dir*(home+off);B().v.x=0;};
    setup(-6.f);
    float ref=0,reach_max=-1e9f;
    bool marked=false;
    run(m.n,script,[&](int){
      const auto& a=A();
      if (a.action!=m.act || a.variant!=m.var) return;
      if (a.frame>=a.move.start && !marked) {marked=true;ref=a.p.x*dir-home;}
      if (a.frame>=a.move.start && a.frame<a.move.start+a.move.active) reach_max=std::max(reach_max,a.p.x*dir-home);
    });
    const bool probe=marked && B().percent==0;
    setup(ref+m.limit-.1f);
    run(m.n,script);
    const float inside=B().percent;
    setup(reach_max+m.limit+.1f);
    run(m.n,script);
    const bool outside=B().percent==0 && B().damage_at<0;
    verdict(probe && inside>0 && outside,"reach_"+m.key+(side>0?"_right":"_left"),"limit="+num(m.limit)+" in_range_dealt="+num(inside)+" out_of_range_dealt="+num(B().percent)+
            " first_active="+num(ref)+" farthest_active="+num(reach_max));
  };
  for (const auto& m:specs) for (int side:{1,-1}) reach_pair(m,side);

  film=true;
  for (int x:{0,1,-1}) {
    arrange(12.f,false);
    const float from=A().p.x;
    brush(x);
    const int k=newest(A());
    const float d=k>=0?A().cth.patches[k].at.x-from:0.f;
    const bool ok=k>=0 && (x==0?std::abs(d-1.2f)<.15f:x>0?std::abs(d-3.f)<.15f:d<-.3f);
    verdict(ok,x==0?"lay_neutral_1_2_in_front":x>0?"lay_forward_3_0_away":"lay_back_behind","offset="+(k>=0?num(d):std::string("none"))+" surface="+(k>=0?std::to_string(A().cth.patches[k].surface):std::string("-")));
  }
  film=false;

  arrange(12.f,false);
  {
    int appear=-1,appear_frame=-1,armed_tick=-1,armed_at_appear=-1,gone=-1;
    bool chime=false;
    run(360,press_at(0,0,0,&Input::special),[&](int t){
      const int k=newest(A());
      if (appear<0 && k>=0) {appear=t;appear_frame=A().frame;armed_at_appear=A().cth.patches[k].armed;}
      if (appear>=0 && armed_tick<0 && k>=0 && A().cth.patches[k].armed>=24) {armed_tick=t;chime=heard("c_ctho_armed_yellow");}
      if (appear>=0 && gone<0 && k<0) gone=t;
    });
    verdict(between(float(appear_frame),14,15) && armed_at_appear==0,"patch_appears_frame_14","frame="+std::to_string(appear_frame)+" armed_at_appear="+std::to_string(armed_at_appear));
    verdict(appear>=0 && armed_tick-appear==24 && chime,"armed_on_frame_24","appear_tick="+std::to_string(appear)+" armed_tick="+std::to_string(armed_tick)+" chime="+std::to_string(chime));
    verdict(appear>=0 && between(float(gone-appear),299,301),"patch_life_300","alive="+std::to_string(gone-appear));
  }

  auto footprint=[&](float off,int& moved_before,float& shift_before,float& shift_after) {
    arrange(12.f,false);
    B().p.x=8.f;
    int appear=-1;
    float start=0,at_23=0;
    glm::vec2 spot{};
    run(70,press_at(0,0,0,&Input::special),[&](int t){
      const int k=newest(A());
      if (k<0) return;
      auto& p=A().cth.patches[k];
      if (appear<0) {appear=t;spot={p.at.x+off,p.at.y};pin(B(),spot);start=B().p.x;}
      if (p.armed<24) {at_23=B().p.x;moved_before+=std::abs(B().p.x-start)>.001f;}
    });
    shift_before=at_23-start;
    shift_after=B().p.x-at_23;
  };
  {
    int m_in=0,m_out=0;
    float b_in=0,a_in=0,b_out=0,a_out=0;
    footprint(.75f,m_in,b_in,a_in);
    footprint(.85f,m_out,b_out,a_out);
    verdict(m_in==0 && m_out==0 && a_in>.03f && std::abs(a_out)<.001f,"patch_footprint_inside_outside",
            "inside_0.75: before_armed="+num(b_in)+" after="+num(a_in)+" outside_0.85: before_armed="+num(b_out)+" after="+num(a_out)+" judged_at=feet");
  }

  arrange(12.f,false);
  {
    flip();
    unlock();
    B().p.x=8.f;
    float start=0,centre=0;
    int drag=0;
    bool placed=false;
    run(80,press_at(0,0,0,&Input::special),[&](int){
      const int k=newest(A());
      if (k<0) return;
      const auto& p=A().cth.patches[k];
      if (!placed) {placed=true;centre=p.at.x;pin(B(),{p.at.x+.6f,p.at.y});start=B().p.x;}
      drag=std::max(drag,B().cth.drag);
    });
    const float pulled=start-B().p.x;
    const int k=newest(A());
    verdict(k>=0 && A().cth.patches[k].colour==1 && pulled>.1f && B().p.x>=centre-.05f && drag>0 && heard("c_ctho_lay_black") && heard("c_ctho_armed_black"),
            "black_pool_pulls_and_drags","pulled="+num(pulled)+" drag="+std::to_string(drag)+" lay_cue="+std::to_string(heard("c_ctho_lay_black")));
  }

  arrange(12.f,false);
  {
    int wait=0;
    bool dry=false,animated=false;
    run(60,[](int t,Seat& in){in[0].special=t==0 || t==45;},[&](int t){
      wait=std::max(wait,A().cth.lay_wait);
      if (t==46) {dry=heard("c_ctho_dry");animated=A().action==Action::Special;}
    });
    const int during=count(A());
    run(20,nullptr);
    brush(0);
    verdict(between(float(wait),35,36) && dry && !animated && during==1 && count(A())==2,"lay_cooldown_36_dry_click",
            "max_wait="+std::to_string(wait)+" dry_cue="+std::to_string(dry)+" animated="+std::to_string(animated)+" patches="+std::to_string(during)+"->"+std::to_string(count(A())));
  }

  arrange(12.f,false);
  {
    int wait=0;
    run(40,[](int t,Seat& in){in[0].special=t==0;in[0].shield=t>=6 && t<12;},[&](int){wait=std::max(wait,A().cth.lay_wait);});
    verdict(count(A())==0 && between(float(wait),17,18),"brush_shield_cancel_18","patches="+std::to_string(count(A()))+" max_wait="+std::to_string(wait));
  }

  arrange(12.f,false);
  {
    int before=0,peak=0,fade_ticks=0,low=3;
    for (int i=0;i<3;++i) {brush(0);run(20,nullptr);}
    const int k=oldest(A());
    before=k>=0?A().cth.patches[k].age:0;
    const int start=active(A());
    run(50,press_at(0,0,0,&Input::special),[&](int t){
      peak=std::max(peak,active(A()));
      if (t>=14) low=std::min(low,active(A()));
      fade_ticks+=fading(A())>0;
    });
    const int j=oldest(A());
    const int after=j>=0?A().cth.patches[j].age:0;
    verdict(start==3 && active(A())==3 && peak<=3 && low==3 && after<before && between(float(fade_ticks),11,13),"cap_3_oldest_fades",
            "active="+std::to_string(start)+"->"+std::to_string(active(A()))+" oldest_age_before="+std::to_string(before)+" oldest_age_after="+std::to_string(after)+
            " fade_ticks="+std::to_string(fade_ticks)+" want_fade=12");
  }

  arrange(12.f,false);
  {
    int swap=-1,swap_frame=-1,free_frame=-1,lock=0;
    run(40,press_at(0,0,-1,&Input::special),[&](int t){
      const auto& a=A();
      if (swap<0 && a.cth.polarity==1) {swap=t;swap_frame=a.frame;}
      if (a.action==Action::Special && a.variant==3) free_frame=a.frame+1;
      lock=std::max(lock,a.cth.flip);
    });
    verdict(between(float(swap_frame),18,19) && between(float(free_frame),32,33) && heard("c_ctho_flip"),"flip_swaps_frame_18_free_32",
            "swap_frame="+std::to_string(swap_frame)+" free_frame="+std::to_string(free_frame)+" cue="+std::to_string(heard("c_ctho_flip")));
    flip();
    const bool refused=A().cth.polarity==1;
    unlock();
    flip();
    verdict(between(float(lock),89,90) && refused && A().cth.polarity==0,"flip_lockout_90","max_lockout="+std::to_string(lock)+" second_flip_refused="+std::to_string(refused)+
            " after_lockout_polarity="+std::to_string(A().cth.polarity));
  }

  arrange(12.f,false);
  {
    int lock=0;
    run(40,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;in[0].shield=t>=6 && t<12;},[&](int){lock=std::max(lock,A().cth.flip);});
    verdict(A().cth.polarity==0 && between(float(lock),29,30),"flip_shield_cancel_30","polarity="+std::to_string(A().cth.polarity)+" max_lockout="+std::to_string(lock));
  }

  auto sweep=[&](const std::string& name,int y,int frame,const std::function<bool()>& done) {
    auto setup=[&]{arrange(-.8f,false);};
    setup();
    int mark=-1,mark_frame=-1;
    run(45,[y](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?y:0;},[&](int t){if (mark<0 && done()) {mark=t;mark_frame=A().frame;}});
    int before=-1,on=-1,lock=-1;
    bool before_ok=false,on_ok=false;
    for (int k=0;mark>0 && k<=mark && (before<0 || on<0);++k) {
      setup();
      int hit=-1;
      run(60,[y,k](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?y:0;in[1].attack=t==k;},[&](int t){if (hit<0 && A().percent>0) hit=t;});
      const bool result=done();
      if (hit==mark-1 && before<0) {before=k;before_ok=!result;lock=A().cth.flip;}
      if (hit==mark && on<0) {on=k;on_ok=result;}
    }
    if (before<0 || on<0) {not_run(name,"no rival press landed on tick "+std::to_string(mark-1)+" or "+std::to_string(mark)+" (mark_frame="+std::to_string(mark_frame)+")");return;}
    verdict(between(float(mark_frame),float(frame),float(frame+1)) && before_ok && on_ok && (y!=-1 || lock==0),name,
            "mark_frame="+std::to_string(mark_frame)+" hit_before_kept_out="+std::to_string(before_ok)+" hit_on_mark_kept="+std::to_string(on_ok)+" lockout_after_early_hit="+std::to_string(lock));
  };
  sweep("brush_hit_before_frame_14_stops_patch",0,14,[&]{return count(A())>0;});
  sweep("flip_hit_frame_17_no_swap_frame_18_swap",-1,18,[&]{return A().cth.polarity==1;});

  const std::function<void(int,Seat&)> flip_in=[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;};
  auto ready_patch=[&](int colour,float off,glm::vec2& spot)->bool {
    arrange(9.f,false);
    B().p.x=8.f;
    if (colour==1) flip();
    brush(0);
    const int k=newest(A());
    if (k<0) return false;
    spot={A().cth.patches[k].at.x+off,A().cth.patches[k].at.y};
    pin(B(),spot);
    return A().cth.patches[k].colour==colour && A().cth.patches[k].armed>=24;
  };
  auto set_polarity=[&](int want,glm::vec2 spot) {
    if (A().cth.polarity==want) return;
    for (int i=0;i<120 && A().cth.flip>0;++i) run(1,nullptr,[&](int){pin(B(),spot);});
    run(34,flip_in,[&](int){pin(B(),spot);});
  };
  struct Blast {bool ready=false;int blink=0,blink_tick=-1,burst_tick=-1,kind=0;float dealt=0,closest=99;bool live_after=true;};
  auto detonate=[&](int patch_colour,int hit_colour,bool still) {
    Blast r;
    glm::vec2 spot{};
    r.ready=ready_patch(patch_colour,.55f,spot);
    set_polarity(hit_colour,spot);
    r.ready=r.ready && A().cth.polarity==hit_colour && count(A())==1;
    B().facing=-1;
    const float before=B().percent,centre=spot.x-.55f;
    run(70,press_at(0,1,0,&Input::attack),[&](int t){
      int blink=0;
      for (const auto& p:A().cth.patches) blink=std::max(blink,p.blink);
      if (blink>0 && r.blink_tick<0) r.blink_tick=t;
      r.blink=std::max(r.blink,blink);
      if (r.blink_tick<0) pin(B(),spot);
      else r.closest=std::min(r.closest,std::abs(B().p.x-centre));
      if (r.burst_tick<0 && A().cth.burst>0) {r.burst_tick=t;r.kind=A().cth.burst_kind;if (still) snap(std::string(r.kind==1?"geyser":"implosion"),.8f);}
    });
    r.dealt=B().percent-before;
    r.live_after=count(A())>0;
    return r;
  };
  auto blast_text=[&](const Blast& r){return "ready="+std::to_string(r.ready)+" blink_max="+std::to_string(r.blink)+" blink_tick="+std::to_string(r.blink_tick)+
    " burst_tick="+std::to_string(r.burst_tick)+" kind="+std::to_string(r.kind)+" rival_took="+num(r.dealt)+" patch_left="+std::to_string(r.live_after)+" state_injected_hold=1";};
  {
    const Blast r=detonate(0,0,false);
    verdict(r.ready && r.blink==0 && r.burst_tick<0 && r.live_after && same(r.dealt,0),"detonate_same_colour_nothing",blast_text(r));
  }
  film=true;
  {
    const Blast r=detonate(1,0,true);
    verdict(r.ready && between(float(r.blink),7,8) && between(float(r.burst_tick-r.blink_tick),8,9) && r.kind==1 && same(r.dealt,7) && !r.live_after &&
            heard("c_ctho_blink") && heard("c_ctho_geyser"),"geyser_black_pool_yellow_hit",blast_text(r)+" cues="+std::to_string(heard("c_ctho_blink"))+std::to_string(heard("c_ctho_geyser")));
  }
  {
    const Blast r=detonate(0,1,true);
    verdict(r.ready && between(float(r.blink),7,8) && between(float(r.burst_tick-r.blink_tick),8,9) && r.kind==2 && same(r.dealt,5) && !r.live_after && r.closest<.35f &&
            heard("c_ctho_implosion"),"implosion_yellow_flare_black_hit",blast_text(r)+" closest_to_centre="+num(r.closest)+" cue="+std::to_string(heard("c_ctho_implosion")));
  }
  film=false;
  {
    arrange(12.f,false);
    B().p.x=8.f;
    flip();
    brush(0);
    pin(A(),{A().p.x+2.f,0});
    run(20,nullptr);
    brush(0);
    int k1=-1,k2=-1;
    for (int i=0;i<3;++i) {
      const auto& p=A().cth.patches[i];
      if (!p.live || p.fading || p.armed<24 || p.colour!=1) continue;
      if (k1<0 || p.age>A().cth.patches[k1].age) {k2=k1;k1=i;} else if (k2<0) k2=i;
    }
    const bool ready=k1>=0 && k2>=0;
    const glm::vec2 spot=ready?A().cth.patches[k2].at:glm::vec2(0.f);
    const float before=B().percent;
    int both=0;
    run(20,[&](int t,Seat&){if (!ready) return;if (t==0) A().cth.patches[k1].blink=8;if (t==2) A().cth.patches[k2].blink=8;},[&](int t){
      int alive=0;
      for (const auto& r:A().cth.bursts) alive+=r.kind>0;
      both=std::max(both,alive);
      if (ready && t<9) pin(B(),spot);
    });
    verdict(ready && both==2 && same(B().percent-before,7),"two_bursts_alive_at_once","ready="+std::to_string(ready)+" max_bursts_alive="+std::to_string(both)+
            " rival_on_second_took="+num(B().percent-before)+" state_injected_blink=1");
  }

  auto rival_clear=[&](const std::string& name,float off,bool special,bool ally) {
    glm::vec2 spot{};
    const bool ready=ready_patch(0,off,spot);
    if (ally) B().team=A().team;
    B().facing=-1;
    const float start=B().p.x;
    run(20,nullptr);
    const float drift=B().p.x-start;
    run(60,[special](int t,Seat& in){if (t==2) {if (special) in[1].special=true;else in[1].attack=true;}});
    const bool kept=count(A())>0;
    const bool ok=ready && (ally?kept && std::abs(drift)<.001f:!kept && heard("c_ctho_clear") && A().cth.burst==0);
    verdict(ok,name,"ready="+std::to_string(ready)+" patch_left="+std::to_string(kept)+" rival_drift="+num(drift)+" clear_cue="+std::to_string(heard("c_ctho_clear"))+
            " self="+num(A().percent));
  };
  rival_clear("rival_hit_clears_patch",1.f,false,false);
  rival_clear("rival_projectile_clears_patch",2.5f,true,false);
  rival_clear("teammate_unaffected_and_cannot_clear",.5f,false,true);
  state.rules.teams=false;

  {
    glm::vec2 spot{};
    const bool ready=ready_patch(0,8.f,spot);
    set_polarity(1,spot);
    const int k=newest(A());
    const int age=k>=0?A().cth.patches[k].age:-1;
    int recoloured=-1,own_lay=-1,min_age=age;
    run(80,press_at(0,1,0,&Input::special),[&](int){
      const auto& a=A();
      if (k>=0 && a.cth.patches[k].live) min_age=std::min(min_age,a.cth.patches[k].age);
      if (k>=0 && recoloured<0 && a.cth.patches[k].live && a.cth.patches[k].colour==1) recoloured=a.frame;
      if (own_lay<0 && active(a)==2 && a.action==Action::Special && a.variant==1) own_lay=a.frame;
    });
    const bool kept=k>=0 && A().cth.patches[k].live && A().cth.patches[k].colour==1 && min_age<=1 && A().cth.patches[k].armed>=24;
    const int j=newest(A());
    const bool laid=j>=0 && j!=k && A().cth.patches[j].colour==1 && between(float(own_lay),22,23);
    verdict(ready && kept && recoloured>=10 && laid,"smear_recolours_and_rearms","recoloured_on_frame="+std::to_string(recoloured)+" age="+std::to_string(age)+"->min "+
            std::to_string(min_age)+" armed="+(k>=0?std::to_string(A().cth.patches[k].armed):std::string("-"))+
            " own_lay_frame="+std::to_string(own_lay)+" patches="+std::to_string(active(A())));
  }

  auto& shelves=state.arenas[state.arena].shelves;
  const auto kept_shelves=shelves;
  auto ink=[&](const std::string& name,glm::vec2 from,float shelf_y,bool lays) {
    arrange(12.f,false);
    if (shelf_y>0) shelves.push_back(PlatformFight::Surface{from.x-1.5f,from.x+1.5f,shelf_y,shelf_y});
    pin(A(),from);
    A().grounded=false;
    int life=0;
    float prev=-1e9f,fall=0;
    bool dropped=false;
    run(120,press_at(0,0,0,&Input::special),[&](int){
      pin(A(),from);
      A().grounded=false;
      if (A().cth.drop) {
        ++life;
        dropped=true;
        if (prev>-1e8f) fall=prev-A().cth.drop_at.y;
        prev=A().cth.drop_at.y;
      }
    });
    const int k=newest(A());
    const float y=k>=0?A().cth.patches[k].at.y:-99.f;
    shelves=kept_shelves;
    const float floor_line=state.arenas[state.arena].bottom;
    const bool blasted=prev-.35f<floor_line;
    const bool ok=dropped && same(fall,.35f) && (lays?k>=0 && std::abs(y-std::max(shelf_y,0.f))<.05f:k<0 && (between(float(life),89,91) || (life<89 && blasted)));
    verdict(ok,name,"dropped="+std::to_string(dropped)+" fall_per_frame="+num(fall)+" frames_alive="+std::to_string(life)+" last_y="+num(prev)+" blast_bottom="+num(floor_line)+
            " patch_y="+(k>=0?num(y):std::string("none"))+
            " state_injected_hold=1"+(shelf_y>0?" state_injected_platform=1":""));
  };
  ink("ink_drop_lays_on_floor",{0.f,3.f},0.f,true);
  ink("ink_drop_lays_on_platform",{0.f,3.f},1.5f,true);
  ink("ink_drop_offstage_vanishes_90",{edge+3.f,3.f},0.f,false);

  arrange(12.f,false);
  {
    A().p={0,12.f};A().v={};A().grounded=false;
    bool first=false,second=false;
    run(52,[](int t,Seat& in){in[0].special=t==0 || t==47;in[0].x=t==0 || t==47?1:0;},[&](int t){
      if (t==0) first=A().action==Action::Special && A().variant==1;
      if (t==45) {A().p={0,12.f};A().v={};A().grounded=false;}
      if (t==48) second=A().action==Action::Special && A().variant==1;
    });
    verdict(first && !second,"smear_once_per_airtime","first="+std::to_string(first)+" second="+std::to_string(second)+" state_injected_airborne=1");
  }
  arrange(12.f,false);
  {
    A().p={0,6.f};A().v={};A().grounded=false;
    bool first=false,second=false;
    run(56,[](int t,Seat& in){in[0].special=t==0 || t==51;in[0].y=t==0 || t==51?1:0;},[&](int t){
      if (t==0) first=A().action==Action::Special && A().variant==2;
      if (t==50) {A().p={0,6.f};A().v={};A().grounded=false;A().helpless=false;}
      if (t==52) second=A().action==Action::Special && A().variant==2;
    });
    verdict(first && !second,"inkwell_rise_once_per_airtime","first="+std::to_string(first)+" second="+std::to_string(second)+" state_injected_helpless_cleared=1");
  }

  auto rise=[&](int polarity) {
    arrange(12.f,false);
    if (polarity) flip();
    float base=A().p.y;
    float top=base;
    run(60,press_at(0,0,1,&Input::special),[&](int){
      if (A().action==Action::Special && A().variant==2 && A().frame==7) base=A().p.y;
      top=std::max(top,A().p.y);
    });
    return top-base;
  };
  {
    const float yellow=rise(0),black=rise(1);
    verdict(between(yellow,2.95f,3.05f) && between(black,2.15f,2.25f) && yellow>black,"inkwell_rise_by_polarity","yellow_rise="+num(yellow)+" black_rise="+num(black)+" measured_from=frame_7_end");
  }
  {
    arrange(12.f,false);
    B().p.x=-edge+1.f;
    A().p={edge+1.f,-.5f};A().v={};A().grounded=false;A().recovered=false;A().facing=-1;A().cth.polarity=1;
    bool pulled=false;
    run(70,[](int t,Seat& in){if (!t) {in[0].special=true;in[0].y=1;in[0].x=-1;}},[&](int){pulled|=A().hang>0 || (A().grounded && std::abs(A().p.x)<edge);});
    verdict(pulled,"black_rise_ledge_pull","hang="+std::to_string(A().hang)+" end="+num(A().p.x)+","+num(A().p.y)+" edge="+num(edge)+" state_injected_polarity=1");
  }

  arrange(12.f,false);
  {
    A().p={0,4.f};A().v={};A().grounded=false;
    int hover=0;
    run(40,press_at(0,0,-1,&Input::attack),[&](int){hover=std::max(hover,A().cth.hover);});
    verdict(hover==8,"down_air_hover_8","hover="+std::to_string(hover));
  }

  auto uair_launch=[&](bool twice) {
    arrange(.4f,true);
    above(A(),B());
    if (twice) {
      run(40,press_at(0,0,1,&Input::attack));
      A().p={-.2f,.88f};A().v={0,5};A().grounded=false;
      above(A(),B());
      B().percent=0;B().stun=0;B().launch={};
    }
    float seen=B().percent,launch=0;
    run(30,press_at(0,0,1,&Input::attack),[&](int){if (B().percent>seen && launch==0) launch=std::max(glm::length(B().launch),glm::length(B().v));seen=B().percent;});
    return launch;
  };
  {
    const float fresh=uair_launch(false),juggle=uair_launch(true);
    verdict(fresh>0 && juggle>fresh*1.05f,"up_air_juggle_growth","fresh_launch="+num(fresh)+" second_within_90="+num(juggle)+" state_injected_reposition=1");
  }

  const int lag_want[]={8,10,12,7,18};
  const int lag_x[]={0,1,-1,0,0},lag_y[]={0,0,0,1,-1};
  for (int v=0;v<5;++v) {
    arrange(12.f,false);
    A().p={0,.3f};A().v={};A().grounded=false;
    int lag=0;
    bool landed_in_move=false,in_air_move=false;
    run(60,press_at(0,lag_x[v],lag_y[v],&Input::attack),[&](int){
      if (!A().grounded) in_air_move=A().action==Action::Air && A().variant==v;
      else if (in_air_move) {landed_in_move=true;lag=std::max(lag,A().stun);in_air_move=false;}
    });
    verdict(landed_in_move && between(float(lag),float(lag_want[v]-1),float(lag_want[v])),"landing_lag_"+std::string(move_keys[5+v]),
            "landing="+std::to_string(lag)+" want="+std::to_string(lag_want[v]));
  }

  arrange(.8f,false);
  {
    int charge=0;
    run(180,[](int t,Seat& in){in[0].heavy=t<100;in[0].x=t==0?1:0;},[&](int){charge=std::max(charge,A().charge);});
    verdict(same(B().percent,19.6f) && charge<=60,"side_smash_charge_limit_60","dealt="+num(B().percent)+" max_charge="+std::to_string(charge));
  }
  {
    arrange(.8f,false);
    run(70,[](int t,Seat& in){in[0].heavy=t==0;in[0].x=t==0?1:0;});
    const float plain=B().percent;
    arrange(.8f,false);
    int charge=0;
    run(180,[](int t,Seat& in){in[0].heavy=t<100;in[0].x=t==0?1:0;},[&](int){charge=std::max(charge,A().charge);});
    const float full=B().percent;
    verdict(same(plain,14) && charge>=59 && std::abs(full/plain-1.4f)<.005f,"side_smash_full_charge_damage_x1_4",
            "uncharged="+num(plain)+" full="+num(full)+" ratio="+num(plain>0?full/plain:0.f)+" max_charge="+std::to_string(charge));
  }
  {
    const float limit=reach[3]+body;
    arrange(4.f,false);
    const float from=A().p.x;
    pin(B(),{from+limit+.2f,0});
    B().facing=-1;
    int charge=0;
    float farthest=from;
    run(180,[](int t,Seat& in){in[0].heavy=t<100;in[0].x=t==0?1:0;},[&](int){charge=std::max(charge,A().charge);farthest=std::max(farthest,A().p.x);});
    verdict(charge>=59 && B().percent==0 && B().damage_at<0,"side_smash_full_charge_misses_past_listed_reach",
            "limit="+num(limit)+" rival_at="+num(limit+.2f)+" dealt="+num(B().percent)+" max_charge="+std::to_string(charge)+" ctho_moved="+num(farthest-from));
  }
  arrange(12.f,false);
  {
    A().v.x=state.profiles[hero].run;
    float carry=0,prev=A().p.x;
    bool dashed=false;
    run(50,press_at(0,1,0,&Input::attack),[&](int){
      if (A().action==Action::Dash) {dashed=true;carry+=A().p.x-prev;}
      prev=A().p.x;
    });
    verdict(dashed && between(carry,2.15f,2.25f),"dash_attack_carry_2_2","carry="+num(carry)+" state_injected_run_speed=1");
  }
  auto smear_travel=[&](bool air,float& dy) {
    arrange(12.f,false);
    if (air) {A().p={0,6.f};A().v={};A().grounded=false;}
    float x9=0,y9=0,x21=0,y21=0;
    bool seen9=false,seen21=false;
    run(50,press_at(0,1,0,&Input::special),[&](int){
      const auto& a=A();
      if (a.action!=Action::Special || a.variant!=1) return;
      if (a.frame==9) {x9=a.p.x;y9=a.p.y;seen9=true;}
      if (a.frame==21) {x21=a.p.x;y21=a.p.y;seen21=true;}
    });
    dy=y21-y9;
    return seen9 && seen21?x21-x9:0.f;
  };
  {
    float gdy=0,ady=0;
    const float ground=smear_travel(false,gdy);
    verdict(between(ground,2.35f,2.45f),"smear_ground_2_4","travel_frames_10_to_21="+num(ground));
    const float air=smear_travel(true,ady);
    verdict(between(air,1.55f,1.65f) && std::abs(ady)<.01f,"smear_air_1_6_level","travel_frames_10_to_21="+num(air)+" height_change="+num(ady)+" state_injected_airborne=1");
  }

  film=true;
  arrange(1.22f,false);
  {
    brush(0);
    const int laid=count(A());
    const float before=B().percent;
    A().meter=100;
    int left_at_press=-1;
    run(130,press_at(0,0,0,&Input::signature),[&](int t){if (t==1) left_at_press=active(A());});
    verdict(laid>0 && left_at_press==0 && same(B().percent-before,22) && count(A())==0 && A().meter==0 && heard("c_ctho_wave") && heard("c_ctho_burst"),"final_smash_hit_clears_patches",
            "dealt="+num(B().percent-before)+" patches="+std::to_string(laid)+"->"+std::to_string(left_at_press)+" at press+1->"+std::to_string(count(A()))+" meter="+num(A().meter)+
            " cues="+std::to_string(heard("c_ctho_wave"))+std::to_string(heard("c_ctho_burst")));
  }
  film=false;
  arrange(12.f,false);
  {
    A().meter=100;
    bool miss=false;
    int last=-1;
    run(130,press_at(0,0,0,&Input::signature),[&](int){miss|=A().cth.miss;if (A().action==Action::Signature) last=A().frame;});
    verdict(miss && between(float(last),69,70) && A().meter==0 && B().percent==0,"final_smash_whiff_ends_frame_70",
            "miss="+std::to_string(miss)+" last_frame="+std::to_string(last)+" meter="+num(A().meter));
  }

  arrange(9.f,false);
  {
    brush(0);
    flip();
    const bool set=count(A())>0 && A().cth.polarity==1 && A().cth.flip>0;
    A().p={0,-60.f};A().v={};A().grounded=false;
    int loss=-1,clear=-1;
    run(200,nullptr,[&](int t){if (loss<0 && A().stock<2) loss=t;if (loss>=0 && clear<0 && count(A())==0) clear=t;});
    const auto& c=A().cth;
    verdict(set && loss>=0 && clear>=0 && clear-loss<=30 && c.polarity==0 && c.flip==0 && c.lay_wait==0,"stock_loss_resets",
            "fade_ticks="+std::to_string(clear-loss)+" polarity="+std::to_string(c.polarity)+" lockout="+std::to_string(c.flip)+" lay_wait="+std::to_string(c.lay_wait));
  }

  {
    glm::vec2 spot{};
    const bool ready=ready_patch(1,.6f,spot);
    run(12,nullptr);
    const float ground_pull=spot.x-B().p.x;
    float up_x=0,down_x=0;
    bool high=false;
    run(80,[](int t,Seat& in){in[1].jump=t<6;},[&](int){
      if (!high && B().p.y>1.f) {high=true;up_x=B().p.x;}
      if (high && B().p.y>1.f) down_x=B().p.x;
    });
    verdict(ready && ground_pull>.1f && high && std::abs(down_x-up_x)<.01f,"pull_stops_on_jump",
            "ground_pull="+num(ground_pull)+" air_drift_above_1="+num(down_x-up_x)+" went_high="+std::to_string(high));
  }

  arrange(.8f,false);
  {
    flip();
    pin(B(),{.4f,0});
    B().facing=-1;
    int peak=0,after=0;
    float seen=0;
    int last_hit=-1,frozen=0;
    auto seen_tick=state.ticks;
    run(110,[](int t,Seat& in){in[0].attack=t==0 || t==8;},[&](int t){
      const bool held=state.ticks==seen_tick;
      seen_tick=state.ticks;
      if (B().percent>seen) {last_hit=t;after=0;frozen=0;}
      seen=B().percent;
      peak=std::max(peak,B().cth.drag);
      if (last_hit>=0 && B().cth.drag>0) {++after;frozen+=held;}
    });
    verdict(last_hit>=0 && between(float(peak),44,45) && between(float(after-frozen),43,46),"drag_45_no_stack","peak="+std::to_string(peak)+" frames_after_last_hit="+std::to_string(after-frozen)+" hitstop_steps="+std::to_string(frozen)+" steps_with_drag="+std::to_string(after));
  }
  auto run_speed=[&](bool dragged) {
    arrange(12.f,false);
    float top=0;
    run(40,[](int,Seat& in){in[1].x=-1;},[&](int){if (dragged) B().cth.drag=45;top=std::max(top,std::abs(B().v.x));});
    return top;
  };
  {
    const float free_run=run_speed(false),slow=run_speed(true);
    verdict(free_run>0 && between(slow/free_run,.65f,.75f),"drag_slows_30_percent","free="+num(free_run)+" dragged="+num(slow)+" state_injected_drag=1");
  }

  auto tilt_launch=[&](int polarity,float& dealt,int& drag) {
    arrange(.8f,false);
    if (polarity) flip();
    pin(B(),{.4f,0});
    B().facing=-1;
    float launch=0;
    drag=0;
    run(40,press_at(0,1,0,&Input::attack),[&](int){
      if (B().percent>0 && launch==0) launch=std::max(glm::length(B().launch),glm::length(B().v));
      drag=std::max(drag,B().cth.drag);
    });
    dealt=B().percent;
    return launch;
  };
  {
    float dy=0,db=0;
    int gy=0,gb=0;
    const float ly=tilt_launch(0,dy,gy);
    const bool crisp=heard("c_ctho_hit_yellow");
    const float lb=tilt_launch(1,db,gb);
    const bool dull=heard("c_ctho_hit_black");
    const float ratio=ly>0?lb/ly:0;
    verdict(dy>0 && same(dy,db) && between(ratio,.6f,.9f) && gy==0 && between(float(gb),44,45) && crisp && dull,"black_hit_modifier",
            "damage="+num(dy)+"/"+num(db)+" launch="+num(ly)+"/"+num(lb)+" ratio="+num(ratio)+" drag="+std::to_string(gy)+"/"+std::to_string(gb)+
            " cues="+std::to_string(crisp)+std::to_string(dull));
  }
  {
    arrange(.8f,false);
    run(60,press_at(0,0,-1,&Input::heavy));
    const float front=B().percent;
    const int front_drag=B().cth.drag;
    arrange(-.8f,false);
    B().facing=1;
    int rear_drag=0;
    run(60,press_at(0,0,-1,&Input::heavy),[&](int){rear_drag=std::max(rear_drag,B().cth.drag);});
    verdict(same(front,9) && front_drag==0 && same(B().percent,8) && rear_drag>0,"down_smash_two_colours_one_hit",
            "front="+num(front)+" front_drag="+std::to_string(front_drag)+" rear="+num(B().percent)+" rear_drag="+std::to_string(rear_drag));
  }
  {
    auto setup=[&]{arrange(-.8f,false);B().facing=1;};
    setup();
    int hit=-1;
    float seen=0;
    run(60,press_at(0,0,-1,&Input::heavy),[&](int t){if (hit<0 && B().percent>seen) hit=t;seen=B().percent;});
    const float open=B().percent;
    setup();
    run(60,[](int t,Seat& in){if (t==0) {in[0].heavy=true;in[0].y=-1;}in[1].shield=true;});
    const bool blocked=B().percent==0 && heard("c_ctho_guard");
    verdict(same(open,8) && hit>=0 && blocked,"rear_shield_heavy_down","open_rear_dealt="+num(open)+" open_hit_tick="+std::to_string(hit)+" shielded_took="+num(B().percent)+
            " guard_cue="+std::to_string(heard("c_ctho_guard")));
    bool parried=false;
    int used=-1;
    for (int k=1;k<=3 && hit>=0 && !parried;++k) {
      setup();
      const int let_go=hit-k;
      run(60,[let_go](int t,Seat& in){if (t==0) {in[0].heavy=true;in[0].y=-1;}in[1].shield=t<let_go;});
      if (B().parries>0 && B().percent==0) {parried=true;used=k;}
    }
    verdict(parried,"rear_parry_heavy_down","release_ticks_before_hit="+std::to_string(used)+" open_hit_tick="+std::to_string(hit));
  }
  {
    auto setup=[&]{arrange(-1.22f,false);B().facing=1;A().meter=100;};
    setup();
    int burst=-1;
    float seen=0;
    run(130,press_at(0,0,0,&Input::signature),[&](int t){if (burst<0 && B().percent-seen>=13.f) burst=t;seen=B().percent;});
    const float open=B().percent;
    verdict(same(open,22) && burst>=0,"rear_signature_waves_and_burst","rear_dealt="+num(open)+" burst_tick="+std::to_string(burst));
    setup();
    run(130,[](int t,Seat& in){in[0].signature=t==0;in[1].shield=t>=70;});
    const bool blocked=same(B().percent,8) && heard("c_ctho_guard");
    verdict(burst>=0 && blocked,"rear_shield_signature_burst","shielded_from_tick_70_took="+num(B().percent)+" want=8_from_waves guard_cue="+std::to_string(heard("c_ctho_guard")));
    bool parried=false;
    int used=-1;
    for (int k=1;k<=3 && burst>=0 && !parried;++k) {
      setup();
      const int let_go=burst-k;
      run(130,[let_go](int t,Seat& in){in[0].signature=t==0;in[1].shield=t>=70 && t<let_go;});
      if (B().parries>0 && same(B().percent,8)) {parried=true;used=k;}
    }
    verdict(parried,"rear_parry_signature_burst","release_ticks_before_burst="+std::to_string(used)+" burst_tick="+std::to_string(burst));
  }

  {
    int deck=-1;
    for (size_t i=0;i<state.arenas.size();++i) if (state.arenas[i].hazard==2) deck=int(i);
    const int kept_arena=state.arena;
    const auto kept_flags=state.flags;
    const bool flagged=state.on("hazards");
    auto slide=[](int t){return 5.f*std::sin(float(t)/60.f*.785398f);};
    bool laid=false;
    float drift=0,moved=0,rel=0,from=0;
    if (deck>=0) {
      state.arena=deck;
      if (!flagged) state.flags["hazards"]=true;
      state.rules.hazards=true;
      arrange(8.f,false);
      A().p={slide(state.ticks),2.4f};A().v={};A().grounded=true;
      B().p={-6.f,0};B().v={};B().grounded=true;
      run(100,press_at(0,0,0,&Input::special),[&](int){
        const int k=newest(A());
        if (k<0) return;
        const auto& p=A().cth.patches[k];
        if (!laid) {laid=std::abs(p.at.y-2.4f)<.07f;rel=p.at.x-slide(state.ticks);from=slide(state.ticks);}
        else drift=std::max(drift,std::abs(p.at.x-slide(state.ticks)-rel));
        moved=std::abs(slide(state.ticks)-from);
      });
    }
    state.arena=kept_arena;
    state.flags=kept_flags;
    state.rules.hazards=false;
    verdict(deck>=0 && laid && moved>.3f && drift<.03f,"patch_rides_moving_platform","arena="+std::to_string(deck)+" laid_on_platform="+std::to_string(laid)+
            " platform_moved="+num(moved)+" patch_drift="+num(drift)+" state_injected_platform_start=1 state_injected_hazards="+std::to_string(!flagged));
  }

  auto on_shelf=[&](float left,float right,float stand) {
    arrange(12.f,false);
    shelves.push_back(PlatformFight::Surface{left,right,3.f,3.f});
    if (stand<left || stand>right) shelves.push_back(PlatformFight::Surface{stand-1.f,left-.1f,3.f,3.f});
    A().p={stand,3.f};A().v={};A().grounded=true;
  };
  on_shelf(-.65f,-.15f,-1.6f);
  {
    int wait=0;
    run(50,press_at(0,0,0,&Input::special),[&](int){wait=std::max(wait,A().cth.lay_wait);});
    const bool puff=heard("c_ctho_puff");
    shelves=kept_shelves;
    verdict(count(A())==0 && puff && between(float(wait),17,18),"narrow_platform_lay_fails","patches="+std::to_string(count(A()))+" puff="+std::to_string(puff)+
            " max_wait="+std::to_string(wait)+" platform_width=0.5 state_injected_platform=1");
  }
  on_shelf(-.9f,.1f,-1.6f);
  {
    brush(0);
    const int k=newest(A());
    const bool fits=k>=0 && A().cth.patches[k].width<=1.01f && A().cth.patches[k].at.x-A().cth.patches[k].width*.5f>=-.91f &&
                    A().cth.patches[k].at.x+A().cth.patches[k].width*.5f<=.11f && std::abs(A().cth.patches[k].at.y-3.f)<.05f;
    shelves=kept_shelves;
    verdict(fits,"patch_shrinks_to_platform","width="+(k>=0?num(A().cth.patches[k].width):std::string("none"))+" centre="+(k>=0?num(A().cth.patches[k].at.x):std::string("-"))+
            " platform=-0.90..0.10 lay_point=-0.40 state_injected_platform=1");
  }
  on_shelf(-2.f,2.f,-1.5f);
  {
    brush(0);
    const int k=newest(A());
    const bool on=k>=0 && std::abs(A().cth.patches[k].at.y-3.f)<.05f;
    shelves=kept_shelves;
    run(3,nullptr);
    verdict(on && count(A())==0,"platform_removed_removes_patch","laid_on_platform="+std::to_string(on)+" patches_after_removal="+std::to_string(count(A()))+
            " state_injected_platform_removal=1");
  }

  film=true;
  state.choices[1]=hero;
  arrange(4.f,false);
  {
    run(40,[](int t,Seat& in){in[0].special=in[1].special=t==0;});
    const bool laid=count(A())==1 && count(B())==1;
    const int ka=newest(A()),kb=newest(B());
    const bool ports=ka>=0 && kb>=0 && A().cth.patches[ka].port==1 && B().cth.patches[kb].port==2;
    flip();
    const bool own=A().cth.polarity==1 && B().cth.polarity==0 && A().cth.flip>0 && B().cth.flip==0;
    verdict(laid && ports && own,"two_ctho_own_state_and_notches","laid="+std::to_string(laid)+" ports="+(ka>=0?std::to_string(A().cth.patches[ka].port):std::string("-"))+","+
            (kb>=0?std::to_string(B().cth.patches[kb].port):std::string("-"))+" polarity="+std::to_string(A().cth.polarity)+","+std::to_string(B().cth.polarity)+
            " lockout="+std::to_string(A().cth.flip)+","+std::to_string(B().cth.flip));
  }
  arrange(4.f,false);
  {
    run(40,[](int t,Seat& in){in[0].special=t<14;in[0].x=t>0 && t<14?1:0;in[1].special=t==0;in[1].y=t==0?-1:0;});
    const bool ready=count(A())==1 && B().cth.polarity==1;
    run(40,[](int t,Seat& in){if (t==2) {in[1].attack=true;in[1].x=-1;}});
    verdict(ready && count(A())==0 && A().cth.burst==0 && B().cth.burst==0 && heard("c_ctho_clear"),"two_ctho_owner_only_detonation",
            "ready="+std::to_string(ready)+" patches_left="+std::to_string(count(A()))+" bursts="+std::to_string(A().cth.burst)+","+std::to_string(B().cth.burst));
  }
  arrange(4.f,false);
  {
    run(40,[](int t,Seat& in){in[0].special=t==0;in[0].x=t>0 && t<14?1:0;});
    const bool ready=count(A())==1;
    run(50,[](int t,Seat& in){if (!t) {in[1].special=true;in[1].x=-1;}});
    const int k=newest(B());
    verdict(ready && count(A())==0 && k>=0 && active(B())==2 && B().cth.patches[k].port==2 && B().cth.patches[k].colour==B().cth.polarity,"two_ctho_theft_with_smear",
            "ready="+std::to_string(ready)+" owner_patches="+std::to_string(count(A()))+" thief_patches="+std::to_string(count(B()))+
            " port="+(k>=0?std::to_string(B().cth.patches[k].port):std::string("-")));
  }
  film=false;
  state.rules.cpus=2;
  state.choices[2]=hero;
  arrange(4.f,false);
  {
    const bool three=state.fighters.size()==3;
    if (three) {
      const float xs[]={-6.f,-1.5f,3.f};
      for (int i=0;i<3;++i) {auto& f=state.fighters[i];f.p={xs[i],0};f.v={};f.facing=1;f.grounded=true;}
      int peak=0;
      for (int round=0;round<3;++round)
        run(60,[](int t,Seat& in){in[0].special=in[1].special=in[2].special=t==0;},[&](int){
          int total=0;
          for (const auto& f:state.fighters) total+=active(f);
          peak=std::max(peak,total);
        });
      const int a=count(state.fighters[0]),b=count(state.fighters[1]),c=count(state.fighters[2]);
      verdict(peak<=8 && a+b+c==8 && c==2,"match_cap_8","per_ctho="+std::to_string(a)+","+std::to_string(b)+","+std::to_string(c)+" peak="+std::to_string(peak));
    } else not_run("match_cap_8","three-seat match did not start, fighters="+std::to_string(state.fighters.size()));
  }
  state.rules.cpus=1;
  state.choices[1]=0;
  state.choices[2]=0;

  auto guard_setup=[&](const Spec& m) {
    arrange(m.gap,m.air);
    if (m.prep) m.prep(A(),B());
    if (m.air && m.key!="aerial_down") {A().p.y=.45f;A().v.y=0;B().p.y=0;B().v={};B().grounded=true;}
  };
  for (const auto& m:specs) {
    if (m.key=="aerial_up") continue;
    guard_setup(m);
    int hit=-1;
    float seen=0,first=0;
    run(m.n,m.script,[&](int t){if (hit<0 && B().percent>seen) {hit=t;first=B().percent-seen;}seen=B().percent;});
    const float open=B().percent;
    guard_setup(m);
    run(m.n,[&](int t,Seat& in){m.script(t,in);in[1].shield=true;});
    const bool blocked=B().percent==0 && heard("c_ctho_guard");
    verdict(hit>=0 && blocked,"shield_"+m.key,"open_hit_tick="+std::to_string(hit)+" shielded_took="+num(B().percent)+" guard_cue="+std::to_string(heard("c_ctho_guard")));
    bool parried=false;
    int used=-1;
    for (int k=1;k<=3 && hit>=0 && !parried;++k) {
      guard_setup(m);
      const int let_go=hit-k;
      run(m.n,[&](int t,Seat& in){m.script(t,in);in[1].shield=t<let_go;});
      if (B().parries>0 && B().percent<=open-first+.01f) {parried=true;used=k;}
    }
    verdict(parried,"parry_"+m.key,"release_ticks_before_hit="+std::to_string(used)+" open_hit_tick="+std::to_string(hit));
  }
  arrange(12.f,false);
  run(40,press_at(0,1,0,&Input::attack));
  const bool whiff_cue=heard("c_ctho_miss") && !heard("c_ctho_hit_yellow");
  verdict(whiff_cue && ever.count("c_ctho_hit_yellow") && ever.count("c_ctho_burst"),"quiet_whiff_crisp_hit_strong_burst",
          "miss_cue_on_whiff="+std::to_string(whiff_cue)+" hit_cue_seen="+std::to_string(ever.count("c_ctho_hit_yellow"))+" burst_cue_seen="+std::to_string(ever.count("c_ctho_burst"))+
          " loudness_order=asserted_by_make_ctho_audio.py");

  int cpu_lays=0,cpu_flips=0,cpu_bursts=0,cpu_odd=0;
  auto cpu_watch=[&](int& lays,int& flips,int& bursts) {
    auto had=std::make_shared<std::array<int,3>>(std::array<int,3>{count(A()),A().cth.polarity,A().cth.burst});
    int* l=&lays;
    int* f=&flips;
    int* u=&bursts;
    return [&state,count,had,l,f,u](int) {
      const auto& a=state.fighters[0];
      const int c=count(a),p=a.cth.polarity,b=a.cth.burst;
      *l+=c>(*had)[0];
      *f+=p!=(*had)[1];
      *u+=b>0 && (*had)[2]==0;
      *had={c,p,b};
    };
  };
  auto bot_in=[&](int,Seat& in) {
    in[0]=state.bot(0);
    cpu_odd+=std::abs(in[0].x)>1 || std::abs(in[0].y)>1 || in[0].taunt<0 || in[0].taunt>3 || in[0].cycle!=0;
  };
  arrange(10.f,false);
  A().level=6;
  run(360,[&](int t,Seat& in){bot_in(t,in);in[1].x=B().p.x-A().p.x>2.5f?-1:0;},cpu_watch(cpu_lays,cpu_flips,cpu_bursts));
  int lay_tries=0;
  for (;lay_tries<10 && cpu_lays==0;++lay_tries) {
    arrange(5.6f,false);
    A().level=6;
    run(50,[&](int t,Seat& in){bot_in(t,in);in[1].x=B().p.x>A().p.x?-1:1;},cpu_watch(cpu_lays,cpu_flips,cpu_bursts));
  }
  {
    glm::vec2 spot{};
    const bool ready=ready_patch(1,.3f,spot);
    A().cth.polarity=0;
    A().cth.flip=0;
    A().level=6;
    run(240,bot_in,cpu_watch(cpu_lays,cpu_flips,cpu_bursts));
    verdict(ready && cpu_lays>0 && cpu_flips>0 && cpu_bursts>0 && cpu_odd==0,"cpu_lays_flips_detonates_staged",
            "lays="+std::to_string(cpu_lays)+" flips="+std::to_string(cpu_flips)+" detonations="+std::to_string(cpu_bursts)+" unusual_inputs="+std::to_string(cpu_odd)+
            " approach_tries="+std::to_string(lay_tries)+" state_injected_polarity=1");
  }

  {
    json spec=record;
    spec["versus"]["platform"]["data"]=dir+"/fixture/duel_runtime.json";
    const auto duel=PlatformFight::make(spec);
    auto slot=[&](const std::string& id){int k=-1;if (duel) for (size_t i=0;i<duel->profiles.size();++i) if (duel->profiles[i].id==id) k=int(i);return k;};
    const int own=slot("c_ctho");
    if (duel) {
      for (size_t i=0;i<duel->arenas.size();++i) if (duel->arenas[i].id=="observatory") duel->arena=int(i);
      duel->rules=state.rules;
      for (const char* k:switch_ids) duel->flags[k]=true;
    }
    const char* rival_ids[]={"f16","f14","f04"};
    const char* rival_kind[]={"fast","heavy","ranged"};
    for (int r=0;r<3;++r) {
      const int foe=slot(rival_ids[r]);
      const std::string name=std::string("whiff_punished_by_")+rival_kind[r]+"_"+rival_ids[r];
      if (own<0 || foe<0) {verdict(false,name,"duel fixture is missing c_ctho or "+std::string(rival_ids[r]));continue;}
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
      int landed_at=-1,hit_frame=-1;
      bool recovering=false;
      for (int t=0;t<80 && landed_at<0;++t) {
        Seat in{};
        in[0].heavy=t==0;
        in[0].x=t==0?1:0;
        in[1].attack=t==22;
        const bool late=a.action==Action::Heavy && a.variant==0 && a.frame>=a.move.start+a.move.active && a.frame<a.move.total;
        const float had=a.percent;
        s.step(in);
        if (a.percent>had) {landed_at=t;hit_frame=a.frame;recovering=late && a.attacker==1;}
      }
      verdict(landed_at>=0 && recovering && b.percent==0,name,"rival="+s.profiles[foe].name+" punish_tick="+std::to_string(landed_at)+" ctho_frame="+std::to_string(hit_frame)+
              " in_recovery="+std::to_string(recovering)+" ctho_took="+num(a.percent)+" rival_took="+num(b.percent));
    }
  }

  {
    const auto kept_flags=state.flags;
    for (const char* k:switch_ids) state.flags[k]=false;
    bool all_off=true;
    for (const char* k:switch_ids) all_off&=!state.on(k);
    arrange(12.f,false);
    brush(0);
    const int laid=count(A());
    flip();
    const bool flipped=A().cth.polarity!=0 || A().cth.flip!=0;
    arrange(.8f,false);
    run(40,press_at(0,1,0,&Input::attack));
    const float dealt=B().percent;
    state.flags=kept_flags;
    verdict(laid==0 && !flipped && all_off && (same(dealt,5) || same(dealt,7)) && state.profiles[hero].id=="c_ctho","all_switches_off_loads_no_patches_no_flip",
            "patches="+std::to_string(laid)+" flipped="+std::to_string(flipped)+" six_off="+std::to_string(all_off)+" side_tilt_dealt="+num(dealt));
  }

  {
    const auto kept_flags=state.flags;
    auto passed=[&](const char* n){return verdicts.contains(n) && verdicts[n].get<bool>();};
    auto only_off=[&](const char* key){state.flags=kept_flags;state.flags[key]=false;};
    auto pull_frame=[&] {
      arrange(12.f,false);
      B().p.x=-edge+1.f;
      A().p={edge+1.f,-.5f};A().v={};A().grounded=false;A().recovered=false;A().facing=-1;A().cth.polarity=1;
      int frame=-1,last=-1;
      run(20,[](int t,Seat& in){if (!t) {in[0].special=true;in[0].y=1;in[0].x=-1;}},[&](int){
        if (frame<0 && A().hang && last>=0) frame=last;
        last=A().action==Action::Special && A().variant==2?A().frame:-1;
      });
      return frame;
    };
    const int pull_on=pull_frame();
    verdict(passed("flip_swaps_frame_18_free_32") && passed("black_hit_modifier"),"switch fighter_polarity on","flip_swaps_frame_18_free_32 and black_hit_modifier passed with the record switch on");
    verdict(passed("patch_appears_frame_14") && passed("lay_neutral_1_2_in_front"),"switch floor_patch_zones on","patch_appears_frame_14 and lay_neutral_1_2_in_front passed with the record switch on");
    verdict(passed("geyser_black_pool_yellow_hit") && passed("implosion_yellow_flare_black_hit"),"switch patch_detonation on","geyser and implosion checks passed with the record switch on");
    verdict(passed("drag_45_no_stack") && passed("black_pool_pulls_and_drags"),"switch status_drag on","drag_45_no_stack and black_pool_pulls_and_drags passed with the record switch on");
    verdict(passed("ink_drop_lays_on_floor"),"switch air_ink_drop on","ink_drop_lays_on_floor passed with the record switch on");
    verdict(between(float(pull_on),7,9),"switch ledge_pull on","pulled_to_ledge_after_rise_frame="+std::to_string(pull_on)+" state_injected_polarity=1");

    only_off("fighter_polarity");
    arrange(12.f,false);
    flip();
    verdict(A().cth.polarity==0 && A().cth.flip==0 && !state.on("fighter_polarity") && !state.on("patch_detonation") && !state.on("status_drag") && !state.on("ledge_pull"),
            "switch fighter_polarity off","polarity="+std::to_string(A().cth.polarity)+" lockout="+std::to_string(A().cth.flip)+" dependants_off="+
            std::to_string(!state.on("patch_detonation") && !state.on("status_drag") && !state.on("ledge_pull")));

    only_off("floor_patch_zones");
    arrange(12.f,false);
    brush(0);
    verdict(count(A())==0 && !heard("c_ctho_lay_yellow") && !state.on("air_ink_drop") && !state.on("patch_detonation"),"switch floor_patch_zones off",
            "patches="+std::to_string(count(A()))+" lay_cue="+std::to_string(heard("c_ctho_lay_yellow")));

    only_off("patch_detonation");
    {
      const Blast r=detonate(1,0,false);
      verdict(r.ready && r.blink==0 && r.burst_tick<0 && r.live_after,"switch patch_detonation off",blast_text(r));
    }

    only_off("status_drag");
    {
      float dealt=0;
      int drag=0;
      tilt_launch(1,dealt,drag);
      verdict(dealt>0 && drag==0 && A().cth.polarity==1,"switch status_drag off","black_side_tilt_dealt="+num(dealt)+" drag="+std::to_string(drag));
    }

    only_off("air_ink_drop");
    arrange(12.f,false);
    {
      bool dropped=false;
      pin(A(),{0.f,3.f});
      A().grounded=false;
      run(40,press_at(0,0,0,&Input::special),[&](int){pin(A(),{0.f,3.f});A().grounded=false;dropped|=A().cth.drop;});
      verdict(!dropped && count(A())==0 && state.on("floor_patch_zones"),"switch air_ink_drop off","dropped="+std::to_string(dropped)+" patches="+std::to_string(count(A())));
    }

    only_off("ledge_pull");
    {
      const int pull_off=pull_frame();
      verdict(pull_off<0 || pull_off>9,"switch ledge_pull off","pulled_on_rise_frame="+std::to_string(pull_off)+" state_injected_polarity=1");
    }
    state.flags=kept_flags;
  }

  arrange(9.f,false);
  run(30,nullptr);
  {
    auto& a=A();
    const bool still=a.action==Action::Neutral && a.grounded && a.stock>0;
    state.camera={a.p.x,1.96f};
    state.view_width=4.2f;
    const bool idle=shot("idle");
    state.camera={a.p.x,a.p.y+1.7f};
    state.view_width=3.6f;
    const bool angled=shot("inspection",false,true);
    const bool front=shot("closeup",false,false,true);
    a.facing=-a.facing;
    run(2,nullptr);
    state.camera={a.p.x,a.p.y+1.3f};
    state.view_width=3.6f;
    const bool second=shot("second_angle",false,false,true);
    if (front) sheet_rows<<"idle 0 0 0 0 0\n"<<std::flush;
    verdict(still && idle && angled && front && second,"native_idle_inspection_closeup_second_angle",
            "idle="+std::to_string(idle)+" inspection="+std::to_string(angled)+" closeup="+std::to_string(front)+" second_angle="+std::to_string(second)+" action="+std::to_string(int(a.action)));
  }

  arrange(12.f,false);
  {
    brush(0);
    flip();
    for (int i=0;i<60 && A().cth.lay_wait>0;++i) run(1,nullptr);
    brush(-1);
    run(26,nullptr);
    int yellow=0,black=0;
    float left=A().p.x,right=A().p.x;
    for (const auto& p:A().cth.patches) if (p.live && p.armed>=24) {(p.colour?black:yellow)++;left=std::min(left,p.at.x-p.width*.5f);right=std::max(right,p.at.x+p.width*.5f);}
    B().p.x=right+1.5f;
    state.camera={(left+right)*.5f,1.4f};
    state.view_width=std::max(5.f,right-left+3.f);
    state.ground_zones=0;
    const bool pic=yellow>0 && black>0 && shot("gimmick",false,false,true);
    const int rim_on=state.ground_zones;
    if (pic) sheet_rows<<"gimmick 0 0 0 0 0\n"<<std::flush;
    verdict(pic,"gimmick_both_polarities_on_screen","armed_yellow="+std::to_string(yellow)+" armed_black="+std::to_string(black)+" polarity="+std::to_string(A().cth.polarity));
    verdict(pic && state.on("ground_zone_rim") && rim_on>=yellow+black,"switch ground_zone_rim on",
            "gimmick.png drew "+std::to_string(rim_on)+" raised ground zones for "+std::to_string(yellow+black)+" armed patches with the record switch on");
    const auto rim_flags=state.flags;
    state.flags["ground_zone_rim"]=false;
    state.ground_zones=0;
    const bool flat=shot("gimmick_rim_off",false,false,true);
    verdict(flat && state.ground_zones==0 && yellow+black>0 && !state.on("ground_zone_rim"),"switch ground_zone_rim off",
            "gimmick_rim_off.png drew "+std::to_string(state.ground_zones)+" raised zones; patches keep their flat decals");
    state.flags=rim_flags;
  }

  auto ctho_clear=[&](std::string& left) {
    bool ok=true;
    for (size_t i=0;i<state.fighters.size();++i) {
      const auto& c=state.fighters[i].cth;
      bool bursting=false;
      for (const auto& r:c.bursts) bursting|=r.kind>0 || r.left>0;
      const bool clean=count(state.fighters[i])==0 && !c.leaving.live && !c.leaving2.live && !c.drop && c.burst==0 && c.burst_kind==0 && !bursting && c.drag==0;
      if (!clean) left+=" seat"+std::to_string(i);
      ok=ok && clean;
    }
    return ok;
  };
  arrange(12.f,false);
  {
    brush(0);
    const int laid=count(A());
    B().cth.drag=45;
    B().stock=1;
    int ended=-1;
    run(240,nullptr,[&](int t){if (ended<0 && state.screen!=Screen::Match) ended=t;if (ended<0) {B().p={0,-60.f};B().v={};B().grounded=false;}});
    std::string left;
    const bool clean=ctho_clear(left);
    verdict(laid>0 && state.screen==Screen::Results && clean,"match_end_clears_ctho_state","patches_before="+std::to_string(laid)+" ended_tick="+std::to_string(ended)+
            " screen="+std::to_string(int(state.screen))+(left.empty()?"":" not_clear:"+left)+" state_injected_last_stock=1");
  }

  state.rules.stocks=2;
  state.rules.minutes=4;
  state.choices[0]=hero;
  state.choices[1]=0;
  state.levels[0]=6;
  state.levels[1]=6;
  state.start();
  game.ai=true;
  int lays=0,flips=0,bursts=0,drops=0,match_frames=0,match_ticks=0;
  int had_count=0,had_polarity=0,had_burst=0;
  bool had_drop=false;
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& f=state.fighters[0];
    const int c=count(f);
    lays+=c>had_count;
    flips+=f.cth.polarity!=had_polarity;
    bursts+=f.cth.burst>0 && had_burst==0;
    drops+=f.cth.drop && !had_drop;
    had_count=c;had_polarity=f.cth.polarity;had_burst=f.cth.burst;had_drop=f.cth.drop;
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
  {
    std::string left;
    const bool clean=ctho_clear(left);
    verdict(ended && clean,"cpu_match_end_ctho_state_clear","ended="+std::to_string(ended)+" patches_on_last_match_tick="+std::to_string(had_count)+(left.empty()?"":" not_clear:"+left));
  }
  verdict(lays>0 && flips>0,"cpu_uses_patches_and_flip","lays="+std::to_string(lays)+" flips="+std::to_string(flips)+" detonations="+std::to_string(bursts)+" drops="+std::to_string(drops));
  {
    std::string missing;
    for (const char* c:cue_ids) if (!ever.count(c)) missing+=std::string(" ")+c;
    verdict(missing.empty(),"events_have_all_ctho_cues",missing.empty()?"17/17 c_ctho_* cues in events.tsv":"never heard:"+missing);
  }
  film=false;
  {
    auto fresh=[&](const Fighter& f){const auto& c=f.cth;return count(f)==0 && fading(f)==0 && !c.drop && c.burst==0 && c.polarity==0 && c.flip==0 && c.lay_wait==0 && c.drag==0;};
    auto all_fresh=[&]{return std::all_of(state.fighters.begin(),state.fighters.end(),[&](const Fighter& f){return fresh(f);});};
    auto match_patches=[&]{int n=0;for (const auto& f:state.fighters) if (state.profiles[f.profile].id=="c_ctho") n+=active(f);return n;};
    auto to_roster=[&]{
      click(155,336);
      click(321,442);
      click(158,267);
      click(515,432);
      click(317,150);
      click(480,432);
      return state.screen==Screen::Roster && stage!=state.arenas.end() && state.arenas[state.arena].id=="observatory";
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
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_ctho";});
    const int tile=card==state.custom_roster.end()?-1:int(card-state.custom_roster.begin());
    const int want=tile<0?-1:card->profile;
    const float tx=51.f+59.f*(std::max(tile,0)%90%10),ty=92.f+37.f*(std::max(tile,0)%90/10);
    for (int i=0;i<8 && roster_open && tile>=0 && state.roster_page<1+tile/90;++i) click(476,455);
    for (int i=0;i<8 && roster_open && state.edit_seat!=0;++i) click(150,460);
    if (roster_open && tile>=0) click(tx,ty);
    const bool human_pick=tile>=0 && state.screen==Screen::Roster && state.edit_seat==0 && state.choices[0]==want;
    click(150,460);
    const bool cpu_seat=state.edit_seat==1;
    if (roster_open && tile>=0 && cpu_seat) click(tx,ty);
    const bool cpu_pick=tile>=0 && cpu_seat && state.screen==Screen::Roster && state.choices[1]==want;
    const bool live=roster_open && human_pick && cpu_pick && to_match();
    auto id_of=[&](int seat){return live?state.profiles[state.fighters[seat].profile].id:std::string("none");};
    const auto* skin_model=load_glb(game_dir+"model.glb",json::object());
    bool skinned=false;
    if (skin_model) for (const auto& n:skin_model->nodes) skinned|=!n.skin.empty();
    const auto acts=read_json(res_path(game_dir+"c_ctho_actions.json"));
    std::string no_clip;
    for (const char* c:{"idle","idle_black","walk","run","fall","jab_1","special_neutral","signature","helpless"}) {
      const bool has=acts.is_object() && acts.contains("clips") && acts["clips"].is_object() && acts["clips"].contains(c) &&
                     acts["clips"][c].is_object() && acts["clips"][c].value("frames",0)>0 && acts["clips"][c].contains("keys") && !acts["clips"][c]["keys"].empty();
      if (!has) no_clip+=std::string(" ")+c;
    }
    std::string off;
    for (const char* k:switch_ids) if (!state.on(k)) off+=std::string(" ")+k;
    const bool player_fresh=live && fresh(A());
    const bool cpu_fresh=live && fresh(B());
    const bool player_shot=live && shot("select_player_match");
    verdict(live && id_of(0)=="c_ctho" && skin_model && !skin_model->nodes.empty() && skinned && no_clip.empty() && off.empty() && player_fresh && player_shot,
            "select_player_by_id_starts_match","tile="+std::to_string(tile)+" page="+std::to_string(1+std::max(tile,0)/90)+" title="+std::to_string(titled)+
            " roster="+std::to_string(roster_open)+" human_pick="+std::to_string(human_pick)+" seat0="+id_of(0)+" model_nodes="+std::to_string(skin_model?int(skin_model->nodes.size()):0)+
            " skinned="+std::to_string(skinned)+" clips="+(no_clip.empty()?std::string("9/9"):"missing:"+no_clip)+" switches_off="+(off.empty()?std::string("none"):off)+
            " fresh_state="+std::to_string(player_fresh)+" shot="+std::to_string(player_shot));
    int acted=0,seat1_lays=0;
    float moved=0;
    if (live) {
      const float from=B().p.x;
      int had=count(B());
      for (int i=0;i<600 && state.screen==Screen::Match;++i) {
        tick();
        const auto& b=state.fighters[1];
        acted+=b.action!=Action::Neutral;
        moved=std::max(moved,std::abs(b.p.x-from));
        seat1_lays+=count(b)>had;
        had=count(b);
      }
    }
    verdict(live && cpu_pick && id_of(1)=="c_ctho" && cpu_fresh && acted>0 && moved>.5f,"select_cpu_by_id_acts",
            "cpu_seat="+std::to_string(cpu_seat)+" cpu_pick="+std::to_string(cpu_pick)+" seat1="+id_of(1)+" level="+std::to_string(state.levels[1])+
            " fresh_state="+std::to_string(cpu_fresh)+" action_ticks="+std::to_string(acted)+" moved="+num(moved)+" lays="+std::to_string(seat1_lays)+" ticks=600 bot_input=State::bot(1)");
    bool scene=false,paused=false,quit=false,clean_after=false,again=false,clean_next=false,laid_next=false;
    int focus=-1,live_n=0,fade_n=0,burst_n=0,drag_n=0,polarity=0,cap_after=-1,cap_next=-1;
    bool dropping=false;
    std::string left_after,left_next;
    if (live && state.screen==Screen::Match) {
      run(60,nullptr);
      pin(A(),{-3.f,0.f});
      A().facing=1;
      pin(B(),{4.5f,0.f});
      run(20,nullptr);
      flip();
      for (int x:{0,1,-1}) {brush(x);for (int i=0;i<60 && A().cth.lay_wait>0;++i) run(1,nullptr);}
      run(16,[](int t,Seat& in){in[0].special=t<14;});
      auto& r=A().cth.bursts[0];
      r.left=13;r.kind=2;r.colour=0;r.mask=0;r.at={A().p.x-2.5f,A().p.y};r.width=1.6f;
      A().cth.recent=0;
      B().cth.drag=45;
      A().cth.drop=true;A().cth.drop_at={A().p.x,A().p.y+3.f};A().cth.drop_colour=1;A().cth.drop_age=0;
      run(1,nullptr);
      live_n=active(A());fade_n=fading(A());burst_n=A().cth.burst;drag_n=B().cth.drag;dropping=A().cth.drop;polarity=A().cth.polarity;
      scene=state.screen==Screen::Match && live_n>=1 && fade_n>=1 && burst_n>0 && drag_n>0 && dropping;
      PlatformFight::escape(game);
      paused=state.screen==Screen::Paused;
      for (int i=0;i<4 && paused;++i) press(SDL_SCANCODE_DOWN);
      focus=state.selected;
      if (paused) press(SDL_SCANCODE_RETURN);
      quit=state.screen==Screen::Title;
      cap_after=match_patches();
      clean_after=quit && ctho_clear(left_after) && all_fresh() && cap_after==0;
      again=quit && to_roster();
      const bool next_live=again && state.choices[0]==want && state.choices[1]==want && to_match();
      cap_next=next_live?match_patches():-1;
      clean_next=next_live && ctho_clear(left_next) && all_fresh() && cap_next==0;
      if (next_live) {brush(0);laid_next=active(A())==1;}
    }
    verdict(scene && paused && focus==4 && quit && clean_after && again && clean_next && laid_next,"pause_exit_clears_ctho_state",
            "before_exit: patches="+std::to_string(live_n)+" fading="+std::to_string(fade_n)+" burst="+std::to_string(burst_n)+" rival_drag="+std::to_string(drag_n)+
            " drop="+std::to_string(dropping)+" polarity="+std::to_string(polarity)+" exit: paused="+std::to_string(paused)+" focus="+std::to_string(focus)+
            " title="+std::to_string(quit)+" after_exit: clear="+std::to_string(clean_after)+" match_cap_count="+std::to_string(cap_after)+(left_after.empty()?"":" not_clear:"+left_after)+
            " next_match: menu="+std::to_string(again)+" clear="+std::to_string(clean_next)+" match_cap_count="+std::to_string(cap_next)+(left_next.empty()?"":" not_clear:"+left_next)+
            " fresh_lay="+std::to_string(laid_next)+" route=pause menu Down x4 + Return on Quit to title; state_injected_burst=1 state_injected_drag=1 state_injected_drop=1 positions_pinned=1");
  }
  match=json{{"ticks",state.ticks},{"winner",state.winner},{"losses",state.losses.size()},{"lays",lays},{"flips",flips},{"detonations",bursts},{"ink_drops",drops},
             {"frames",match_frames},{"staged_cpu",{{"lays",cpu_lays},{"flips",cpu_flips},{"detonations",cpu_bursts}}}};
  return finish();
}
