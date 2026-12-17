if (fixture=="ladylimee_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_forward","tilt_up","tilt_down","aerial_neutral","aerial_forward","aerial_back",
    "aerial_up","aerial_down","heavy_forward","heavy_up","heavy_down","special_neutral","special_side","special_up","special_down",
    "grab","pummel","throw_forward","throw_back","throw_up","throw_down","taunt_up","taunt_side","taunt_down","signature"};
  const char* cue_ids[]={"c_ladylimee_bolt","c_ladylimee_bolt_charged","c_ladylimee_charge_full","c_ladylimee_lob","c_ladylimee_bounce",
    "c_ladylimee_hit","c_ladylimee_guard","c_ladylimee_miss","c_ladylimee_crest_place","c_ladylimee_crest_lock","c_ladylimee_crest_bend",
    "c_ladylimee_crest_break","c_ladylimee_crest_fade","c_ladylimee_orb_ready","c_ladylimee_empty","c_ladylimee_recall","c_ladylimee_lift",
    "c_ladylimee_shards","c_ladylimee_crown","c_ladylimee_lance"};
  const char* art_ids[]={"bolt_hit","crest_crack","bell_ring","bend_tick"};
  const char* prop_ids[]={"sceptre","orb","orb_ring","ring_seg","bolt","bolt_charged","crest_outline","crest","crest_aim","crest_dot","shard","lance","crown","pillar","puff"};
  const char* switch_ids[]={"fighter_orb_supply","fighter_redirect_marker","fighter_aimed_charge","fighter_bank_shot","fighter_recall"};
  const std::string staged_root="res://work/custom-fighters/ladylimee/staged/";
  const std::string game_dir=staged_root+"game/";
  const float chest_lo=1.04f,chest_hi=1.36f;
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv");
  if (!plog || !ptsv) return std::puts("FAIL c_ladylimee proof could not open proof.log or events.tsv"),2;
  json verdicts=json::object(),caps=json::object();
  std::vector<std::string> failed,events;
  std::map<std::string,int> ever;
  int filmed=0,ticked=0;
  bool film=true;
  auto num=[](float v){char b[32];std::snprintf(b,sizeof(b),"%.2f",v);return std::string(b);};
  auto same=[](float a,float b){return std::abs(a-b)<.01f;};
  auto near=[](float a,float b,float e){return std::abs(a-b)<=e;};
  auto between=[](float v,float lo,float hi){return v>=lo && v<=hi;};
  auto verdict=[&](bool ok,const std::string& name,const std::string& detail) {
    verdicts[name]=ok;
    if (!ok) failed.push_back(name);
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_ladylimee "+name+" "+detail;
    std::puts(line.c_str());
    std::fflush(stdout);
    plog<<line<<"\n";
    plog.flush();
  };
  auto not_run=[&](const std::string& name,const std::string& why){verdict(false,name,"NOT RUN "+why);};
  auto passed=[&](const char* n){return verdicts.contains(n) && verdicts[n].get<bool>();};
  json match=json::object(),segs=json::array();
  auto finish=[&]() {
    int have=0;
    for (const char* k:move_keys) have+=caps.contains(k);
    if (have!=27) verdict(false,"move_list_captures",std::to_string(have)+"/27");
    const bool pass=failed.empty() && have==27;
    const json out={{"id","c_ladylimee"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",caps},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"staged",true},{"preview_dir",game_dir},
      {"published",verdicts.contains("published_isolation")},{"match",match},{"video_segments",segs}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_ladylimee proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
      " captures="+std::to_string(have)+"/27 frames="+std::to_string(filmed);
    std::puts(line.c_str());
    plog<<line<<"\n";
    state.sound={};
    return pass?0:1;
  };
  state.sound=[&](const std::string& id){events.push_back(id);++ever[id];ptsv<<ticked<<"\t"<<id<<"\n";};
  auto heard=[&](const char* id){return std::find(events.begin(),events.end(),std::string(id))!=events.end();};
  auto times=[&](const char* id){return int(std::count(events.begin(),events.end(),std::string(id)));};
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
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_ladylimee") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  const auto profile_file=read_json(res_path(staged_root+"profile.json"));
  const auto published=read_json(res_path("res://assets/games/smash_bros_ultimate/roster.json"));
  const auto request=read_json(res_path("res://work/custom-fighters/requests/cf_7e34eaa988fede9344d37bce/request.json"));
  const auto staged_request=read_json(res_path(staged_root+"request.json"));
  auto lists=[](const json& r) {
    bool on=false;
    if (r.is_object() && r.contains("fighters") && r["fighters"].is_array())
      for (const auto& e:r["fighters"]) on|=e.is_object() && (e.value("profile",std::string())=="c_ladylimee" || e.value("id",std::string())=="ladylimee");
    return on;
  };
  const bool listed=lists(published);
  const bool carded=std::any_of(state.custom_roster.begin(),state.custom_roster.end(),[](const auto& e){return e.id=="ladylimee";});
  const bool verified=request.is_object() && request.contains("status") && request["status"].is_object() && request["status"].value("verified",false);
  const bool staged=entry.is_object() && entry.value("id",std::string())=="ladylimee" && entry.value("profile",std::string())=="c_ladylimee" && entry.value("staged",false) &&
                    !entry.value("verified",true) && entry.value("page",0)==2 && entry.value("slot",0)==3;
  if (hero>=0) {
    const auto& p=state.profiles[hero];
    const float want_reach[]={.84f,1.1f,1.f,1.3f,.94f,1.12f,.82f};
    bool reach_ok=true;
    for (int k=0;k<7;++k) reach_ok&=same(p.reach[k],want_reach[k]);
    const float want_spec[4][8]={{15,1,38,8.8f,4,3,4,40},{17,1,44,6.5f,6,4,6,50},{8,20,48,1.1f,3,5,7,80},{14,1,36,3.2f,0,0,0,0}};
    bool spec_ok=true;
    for (int k=0;k<4;++k) {
      const auto& m=p.specials[k];
      spec_ok&=m.start==int(want_spec[k][0]) && m.active==int(want_spec[k][1]) && m.total==int(want_spec[k][2]) && same(m.reach,want_spec[k][3]) &&
               same(m.impact.damage,want_spec[k][4]) && same(m.impact.base,want_spec[k][5]) && same(m.impact.growth,want_spec[k][6]) && same(m.impact.angle,want_spec[k][7]);
    }
    verdict(hero==1 && state.profiles.size()==2 && p.rigged && same(p.weight,84) && same(p.height,1.78f) && same(p.width,.74f) && same(p.run,6.1f) &&
            same(p.tempo,1) && p.jumps==1 && reach_ok && spec_ok && p.name=="ladylimee" && p.moveset.empty(),
            "staged_profile_loaded","profiles="+std::to_string(state.profiles.size())+" weight="+num(p.weight)+" height="+num(p.height)+" width="+num(p.width)+
            " run="+num(p.run)+" jumps="+std::to_string(p.jumps)+" reach="+std::to_string(reach_ok)+" specials="+std::to_string(spec_ok)+" rigged="+std::to_string(p.rigged)+
            " air_drift=default(Mario)");
  } else verdict(false,"staged_profile_loaded","c_ladylimee missing from the private fixture");
  if (hero>=0) {
    const auto others=std::count_if(state.profiles.begin(),state.profiles.end(),[](const auto& q){return q.fx_behind;});
    verdict(state.profiles[hero].fx_behind,"switch_on_fx_behind_bodies","her profile record has fx_behind_bodies true");
    verdict(others==1,"switch_off_fx_behind_bodies","profiles with the switch="+std::to_string(others)+" of "+std::to_string(state.profiles.size()));
  }
  bool matched=false;
  if (verified) {
    const auto& status=request["status"];
    const json card=request.contains("roster_entry")?request["roster_entry"]:json::object();
    auto mine=entry,theirs=card;
    if (mine.is_object()) {mine.erase("staged");mine.erase("verified");}
    if (theirs.is_object()) theirs.erase("verified");
    const bool same_profile=profile_file.is_object() && request.contains("runtime_profile") && profile_file==request["runtime_profile"];
    matched=status.value("review",std::string())=="passed" && status.value("approval",std::string())=="approved" && same_profile && mine==theirs;
    const auto copies=std::count_if(state.profiles.begin(),state.profiles.end(),[](const auto& p){return p.id=="c_ladylimee";});
    verdict(matched && copies==1 && state.profiles.size()==2 && !carded && !lists(read_json(dir+"/fixture/roster.json")),"published_isolation",
            "request_matches_staged="+std::to_string(matched)+" profile_matches="+std::to_string(same_profile)+" production_roster="+std::to_string(listed)+
            " fixture_copies="+std::to_string(copies)+" fixture_card_loaded="+std::to_string(carded));
  } else verdict(staged && !listed && !carded && !verified,"not_published",
          "staged_entry="+std::to_string(staged)+" production_roster="+std::to_string(listed)+" card_loaded="+std::to_string(carded)+" request_verified="+std::to_string(verified));
  {
    const bool copy=staged_request.is_object() && request.is_object() && staged_request.value("id",std::string())==request.value("id",std::string()) &&
                    staged_request.value("content_hash",std::string())==request.value("content_hash",std::string()) &&
                    staged_request.value("approval_record",json::object())==request.value("approval_record",json::object());
    const auto ctho_request=read_json(res_path("res://work/custom-fighters/requests/cf_0601e4d3d17f98b33647f405/request.json"));
    const std::string mine=request.is_object()?request.value("created",std::string()):std::string(),theirs=ctho_request.is_object()?ctho_request.value("created",std::string()):std::string();
    const std::string my_id=request.is_object()?request.value("id",std::string()):std::string(),their_id="cf_0601e4d3d17f98b33647f405";
    const bool after=!mine.empty() && !theirs.empty() && (theirs<mine || (theirs==mine && their_id<my_id));
    verdict(copy && after && staged,"staged_request_copy","matches_request="+std::to_string(copy)+" created="+mine+" ctho_created="+theirs+
            " ordered_after_ctho="+std::to_string(after)+" page2_slot3="+std::to_string(staged));
  }
  if (hero<0 || !(staged || matched)) return finish();
  state.profiles[hero].preview_dir=game_dir;
  {
    std::string missing;
    for (const std::string f:{"model.glb","model.json","c_ladylimee.glb","c_ladylimee.json","c_ladylimee_actions.json","c_ladylimee_palette.png"}) if (!exists(game_dir+f)) missing+=" "+f;
    for (const char* pr:prop_ids) for (const char* ext:{".glb",".json"}) if (!exists(game_dir+"c_ladylimee_"+pr+ext)) missing+=std::string(" c_ladylimee_")+pr+ext;
    for (const std::string f:{"card.png","profile.json","roster_entry.json","request.json"}) if (!exists(staged_root+f)) missing+=" "+f;
    verdict(missing.empty(),"staged_files_present",missing.empty()?"preview_dir="+game_dir:"missing:"+missing);
    std::string art,audio;
    for (const char* a:art_ids) if (!exists(game_dir+"c_ladylimee_"+a+".png")) art+=std::string(" ")+a;
    for (const char* c:cue_ids) if (!exists(game_dir+"audio/"+c+".wav")) audio+=std::string(" ")+c;
    if (!exists(game_dir+"audio/sounds.fragment.json")) audio+=" sounds.fragment.json";
    if (art.empty()) verdict(true,"staged_effect_art","4/4 Picture Maker exports");
    else not_run("staged_effect_art","art/game exports missing, bolt hit, crest crack, bell ring and bend tick cannot be shown:"+art);
    verdict(audio.empty(),"staged_audio",audio.empty()?"20/20 cues and fragment":"missing:"+audio);
  }
  {
    const auto* skin_model=load_glb(game_dir+"model.glb",json::object());
    bool skinned=false;
    std::string sockets;
    if (skin_model) for (const auto& n:skin_model->nodes) skinned|=!n.skin.empty();
    for (const char* s:{"halo","near_palm","far_palm"}) {
      bool has=false;
      if (skin_model) for (const auto& n:skin_model->nodes) has|=n.name==s;
      if (!has) sockets+=std::string(" ")+s;
    }
    const auto acts=read_json(res_path(game_dir+"c_ladylimee_actions.json"));
    auto frames_of=[&](const std::string& c) {
      if (!acts.is_object() || !acts.contains("clips") || !acts["clips"].is_object() || !acts["clips"].contains(c)) return 0;
      const auto& k=acts["clips"][c];
      return k.is_object() && k.contains("keys") && k["keys"].is_array() && !k["keys"].empty()?k.value("frames",0):0;
    };
    std::vector<std::string> need={"idle","walk","run","jump","apex","fall","land","shield","parry","shield_break","charge","jab_1","jab_2","jab_3",
      "tilt_forward","tilt_up","tilt_down","dash_attack","aerial_neutral","aerial_forward","aerial_back","aerial_up","aerial_down","aerial_down_land",
      "heavy_forward","heavy_up","heavy_down","special_neutral","special_side","special_up","special_down","grab","hold","held","pummel",
      "throw_forward","throw_back","throw_up","throw_down","ledge_attack","roll","dodge","spot","ledge_hang","ledge_climb","ledge_roll","ledge_jump",
      "hurt","hurt_head_light","hurt_head_heavy","hurt_leg_light","hurt_leg_heavy","tumble","ko","revive","win","taunt_up","taunt_side","taunt_forward",
      "taunt_down","signature","special_down_recall","special_down_fizzle","helpless","crouch","turn","run_brake","jump_squat","knockdown","get_up",
      "get_up_attack","win_2","win_3","lose"};
    for (int k=0;k<8;++k) {need.push_back("special_neutral_aim_"+std::to_string(k));need.push_back("special_neutral_fire_"+std::to_string(k));}
    std::string absent;
    for (const auto& c:need) if (frames_of(c)<=0) absent+=" "+c;
    const std::vector<std::pair<std::string,int>> lengths={{"jab_1",14},{"jab_2",16},{"jab_3",26},{"dash_attack",36},{"tilt_up",24},{"tilt_forward",26},
      {"tilt_down",20},{"aerial_neutral",28},{"aerial_up",26},{"aerial_back",30},{"aerial_forward",32},{"aerial_down",40},{"heavy_forward",48},{"heavy_up",46},
      {"heavy_down",44},{"special_neutral",38},{"special_side",44},{"special_up",48},{"special_down",36},{"special_down_recall",42},{"special_down_fizzle",22},
      {"grab",32},{"pummel",14},{"throw_up",34},{"throw_forward",30},{"throw_back",40},{"throw_down",36},{"taunt_up",52},{"taunt_side",44},{"taunt_forward",44},
      {"taunt_down",60},{"signature",112}};
    std::string wrong;
    for (const auto& l:lengths) if (frames_of(l.first)!=l.second) wrong+=" "+l.first+"="+std::to_string(frames_of(l.first))+"/"+std::to_string(l.second);
    for (int k=0;k<8;++k) {const std::string c="special_neutral_fire_"+std::to_string(k);if (frames_of(c)!=31) wrong+=" "+c+"="+std::to_string(frames_of(c))+"/31";}
    verdict(skin_model && !skin_model->nodes.empty() && skinned && sockets.empty() && absent.empty() && wrong.empty(),"model_skinned_clips_sockets",
            "nodes="+std::to_string(skin_model?int(skin_model->nodes.size()):0)+" skinned="+std::to_string(skinned)+" sockets="+(sockets.empty()?std::string("3/3"):"missing:"+sockets)+
            " clips="+(absent.empty()?std::to_string(need.size())+"/"+std::to_string(need.size()):"missing:"+absent)+" lengths="+(wrong.empty()?std::string("exact"):"wrong:"+wrong));
  }
  {
    const auto& features=record["versus"]["platform"].contains("features")?record["versus"]["platform"]["features"]:json::object();
    std::string absent;
    for (const char* k:switch_ids) {
      if (!features.contains(k) || !features[k].is_boolean() || !features[k].get<bool>() || !state.on(k)) absent+=std::string(" ")+k;
      state.flags[k]=true;
    }
    verdict(absent.empty(),"switches_on_in_record",absent.empty()?"five switches on":"off or absent in the record:"+absent);
  }

  const std::string card_id="../../../../../work/custom-fighters/ladylimee/staged/card";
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
    const bool cpu_pick=state.screen==Screen::Roster && state.choices[1]==hero && state.profiles[state.choices[1]].id=="c_ladylimee";
    const bool cpu_shot=shot("character_select_cpu",true);
    press(SDL_SCANCODE_PAGEUP);
    const bool key_back=state.roster_page==0;
    press(500);
    const bool pad_next=state.roster_page==1;
    verdict(page_one && on_two && page_two && human_pick && human_shot && key_back && pad_next && state.custom_roster.front().name=="ladylimee",
            "character_select_page_2_human","page="+std::to_string(state.roster_page+1)+" seat="+std::to_string(human)+" choice="+std::to_string(state.choices[0])+
            " pageup="+std::to_string(key_back)+" bumper="+std::to_string(pad_next)+" fixture_tile=1 live_slot=3");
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
  std::function<void()> cam;
  auto advance=[&](const Seat& in) {
    state.step(in);
    ++ticked;
    const auto& a=A();
    const auto& b=B();
    state.camera={std::clamp((a.p.x+b.p.x)*.5f,-7.f,7.f),1.6f+std::max(0.f,std::min(a.p.y,b.p.y))*.6f};
    state.view_width=std::clamp(std::abs(a.p.x-b.p.x)+4.2f,6.2f,12.f);
    if (cam) cam();
    else if(film && filmed<865){
      state.camera={a.p.x+std::clamp((b.p.x-a.p.x)*.5f,-1.3f,1.3f),a.p.y+1.68f};
      state.view_width=7.2f;
    }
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
  auto orbs_ready=[](const Fighter& f){int n=0;for (const auto& o:f.lim.orbs) n+=o.state==0;return n;};
  auto counting=[](const Fighter& f){int n=0;for (const auto& o:f.lim.orbs) n+=o.state==2 && o.wait<o.total;return n;};
  auto shots_of=[](const Fighter& f,int kind){int n=0;for (const auto& s:f.lim.shots) n+=s.live && (kind<0 || s.kind==kind);return n;};
  auto first_shot=[](const Fighter& f,int kind){for (int i=0;i<int(f.lim.shots.size());++i) if (f.lim.shots[i].live && (kind<0 || f.lim.shots[i].kind==kind)) return i;return -1;};
  auto alive=[](const Fighter& f){std::array<bool,12> a{};for (int i=0;i<12;++i) a[i]=f.lim.shots[i].live;return a;};
  auto fresh_of=[](const Fighter& f,const std::array<bool,12>& was,int kind){std::vector<int> k;for (int i=0;i<12;++i) if (f.lim.shots[i].live && !was[i] && (kind<0 || f.lim.shots[i].kind==kind)) k.push_back(i);return k;};
  auto speed=[](glm::vec2 v){return glm::length(v);};
  auto unit=[](glm::vec2 v){const float l=glm::length(v);return l>1e-5f?v/l:glm::vec2(0.f);};
  auto radius_of=[&](const Fighter& f,int k){const int o=k>=0?f.lim.shots[k].object:-1;return o>=0 && o<int(state.objects.size())?state.objects[o].radius:0.f;};
  auto lim_clear=[&](const Fighter& f){const auto& l=f.lim;return !l.crest.live && shots_of(f,-1)==0 && l.charge==0 && l.recall==0 && l.fizzle==0 && l.burst==0 && l.bend==0 && l.crest_wait==0;};
  auto lim_fresh=[&](const Fighter& f){return lim_clear(f) && orbs_ready(f)==4 && !f.lim.lifted;};
  auto snap=[&](const std::string& name,bool rival) {
    const auto& a=A();
    const auto& b=B();
    float left=a.p.x-.6f,right=a.p.x+.6f,low=a.p.y,high=a.p.y+state.profiles[a.profile].height;
    auto add=[&](glm::vec2 q,float r){left=std::min(left,q.x-r);right=std::max(right,q.x+r);low=std::min(low,q.y-r);high=std::max(high,q.y+r);};
    if (rival) {add(b.p,.6f);add({b.p.x,b.p.y+state.profiles[b.profile].height},.1f);}
    const auto& l=a.lim;
    if (l.crest.live) {add(l.crest.at,1.4f);add(l.crest.at+l.crest.point*5.8f,.3f);}
    for (const auto& s:l.shots) if (s.live) add(s.at,.4f);
    if (l.burst>0) add(l.burst_at,.8f);
    if (l.bend>0) add(l.bend_at,.4f);
    state.camera={(left+right)*.5f,(low+high)*.5f+.8f};
    state.view_width=std::clamp(std::max(right-left+1.6f,high-low+.6f)/.675f,3.2f,14.f);
    return shot(name,false,false,true);
  };
  auto landed=[&](const std::function<bool()>& ready) {
    auto seen=std::make_shared<float>(0.f);
    return std::function<bool()>([&,ready,seen]{const bool now=ready();const bool rose=B().percent>*seen;*seen=B().percent;return now && rose;});
  };
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto pin=[&](Fighter& f,glm::vec2 to){f.p=to;f.v={};f.grounded=to.y<=.01f;};
  const std::function<void(int,Seat&)> tap=[](int t,Seat& in){in[0].special=t==0;};
  auto hold=[](int R,int x,int y){return std::function<void(int,Seat&)>([=](int t,Seat& in){in[0].special=R<=0 || t<R-1;if (t>0 && in[0].special) {in[0].x=x;in[0].y=y;}});};
  auto decree_in=[](int sx,int sy){return std::function<void(int,Seat&)>([=](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;if (t>=13 && t<=24) {in[0].x=sx;in[0].y=sy;}});};
  const std::function<void(int,Seat&)> recall_in=[](int t,Seat& in){in[0].special=t<15;in[0].y=t<15?-1:0;};
  const std::function<void(int,Seat&)> lob=[](int t,Seat& in){if (!t) {in[0].special=true;in[0].x=1;}};
  auto decree=[&](int sx,int sy){run(40,decree_in(sx,sy));};
  auto far_apart=[&]{arrange(12.f,false);pin(B(),{edge-.5f,0.f});B().facing=-1;};
  auto count_born=[&](int n,const std::function<void(int,Seat&)>& script,int kind){int made=0;auto was=alive(A());run(n,script,[&](int){made+=int(fresh_of(A(),was,kind).size());was=alive(A());});return made;};
  int own_port=-1;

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

  film=false;
  float lob_reach=2.5f;
  {
    arrange(16.f,false);
    pin(B(),{edge-.3f,0.f});
    run(110,lob,[&](int){const int k=first_shot(A(),4);if (k<0 || lob_reach!=2.5f) return;const auto& s=A().lim.shots[k];if (s.v.y<0 && s.at.y-A().p.y<1.f) lob_reach=(s.at.x-A().p.x)*A().facing;});
  }
  film=true;

  std::ofstream sheet_rows(dir+"/capture_frames.tsv");
  auto trial=[&](const std::string& key,float gap,bool air,int n,const std::function<void(Fighter&,Fighter&)>& prep,
                 const std::function<void(int,Seat&)>& script,const std::function<bool()>& when,const std::function<std::string(bool&)>& judge,bool rival) {
    arrange(gap,air);
    if (prep) prep(A(),B());
    bool captured=false;
    run(n,script,[&](int t){
      if (!when() || captured) return;
      captured=snap("captures/"+key,rival);
      if (captured) sheet_rows<<key<<" "<<t<<" "<<int(A().action)<<" "<<A().variant<<" "<<A().frame<<" "<<A().charge<<"\n"<<std::flush;
    });
    bool ok=false;
    const std::string detail=judge(ok);
    if (captured) caps[key]="captures/"+key+".png";
    verdict(ok && captured,"move_"+key,detail+" capture="+(captured?"captures/"+key+".png":std::string("missing")));
  };
  auto deals=[&](std::vector<float> wanted){return std::function<std::string(bool&)>([&,wanted](bool& ok){ok=false;for (float v:wanted) ok|=same(B().percent,v);return pct();});};
  auto above=[](Fighter& a,Fighter& b){b.p={a.p.x+.2f,a.p.y+1.1f};b.v.y=a.v.y;};
  auto over=[](Fighter& a,Fighter& b){a.p={0,.9f};a.v={};a.grounded=false;b.p={.15f,0};b.v={};b.grounded=true;};
  auto hop=[](Fighter& a,Fighter& b){b.p={a.p.x+.6f,1.1f};b.v={};b.grounded=false;};

  int chain=0;
  trial("jab",.55f,false,90,nullptr,[&](int t,Seat& in){if (!t) chain=0;in[0].attack=t%6==0 && !(chain&4);},
        landed([&]{const auto& a=A();if (a.action==Action::Jab) chain|=1<<std::clamp(a.variant,0,2);return a.action==Action::Jab && a.variant==2 && a.frame>=6;}),
        [&](bool& ok){ok=chain==7 && same(B().percent,7);return "chain="+std::to_string(chain)+" "+pct();},true);
  trial("dash_attack",1.48f,false,50,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack),landed(is(Action::Dash,0)),deals({6,3}),true);
  trial("tilt_forward",1.3f,false,40,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Tilt,0)),deals({6,8}),true);
  trial("tilt_up",.6f,false,40,hop,press_at(0,0,1,&Input::attack),landed(is(Action::Tilt,1)),deals({5}),true);
  trial("tilt_down",1.1f,false,40,nullptr,press_at(0,0,-1,&Input::attack),landed(is(Action::Tilt,2)),deals({4}),true);
  trial("aerial_neutral",.8f,true,40,nullptr,press_at(0,0,0,&Input::attack),landed(is(Action::Air,0)),deals({5,3}),true);
  trial("aerial_forward",1.2f,true,44,nullptr,press_at(0,1,0,&Input::attack),landed(is(Action::Air,1)),deals({6,9}),true);
  trial("aerial_back",-1.f,true,44,nullptr,press_at(0,-1,0,&Input::attack),landed(is(Action::Air,2)),deals({5,7}),true);
  trial("aerial_up",.4f,true,40,above,press_at(0,0,1,&Input::attack),landed(is(Action::Air,3)),deals({5}),true);
  trial("aerial_down",.3f,true,70,[](Fighter& a,Fighter& b){a.p={0,1.f};a.v={};a.grounded=false;b.p={.1f,0};b.v={};b.grounded=true;},
        [&](int t,Seat& in){if (!t) {in[0].attack=true;in[0].y=-1;}if (A().action==Action::Air && A().frame<12) {A().p={0,1.f};A().v={};}},landed(is(Action::Air,4)),deals({8}),true);
  trial("heavy_forward",1.15f,false,70,nullptr,press_at(0,1,0,&Input::heavy),landed(is(Action::Heavy,0)),deals({13}),true);
  trial("heavy_up",.5f,false,60,nullptr,press_at(0,0,1,&Input::heavy),landed(is(Action::Heavy,1)),deals({12}),true);
  trial("heavy_down",1.05f,false,60,nullptr,press_at(0,0,-1,&Input::heavy),landed(is(Action::Heavy,2)),deals({9}),true);
  trial("special_neutral",5.f,false,70,nullptr,tap,[&]{const int k=first_shot(A(),1);return k>=0 && std::abs(A().lim.shots[k].at.x-A().p.x)>1.5f;},
        [&](bool& ok){ok=same(B().percent,4) && heard("c_ladylimee_bolt") && heard("c_ladylimee_hit");return pct()+" bolt_cue="+std::to_string(heard("c_ladylimee_bolt"))+" hit_cue="+std::to_string(heard("c_ladylimee_hit"));},true);
  trial("special_side",lob_reach,false,110,nullptr,lob,[&]{const int k=first_shot(A(),4);return k>=0 && std::abs(A().lim.shots[k].at.x-A().p.x)>1.f;},
        [&](bool& ok){ok=same(B().percent,6) && heard("c_ladylimee_lob");return pct()+" lob_reach="+num(lob_reach)+" lob_cue="+std::to_string(heard("c_ladylimee_lob"));},true);
  bool rose_helpless=false,rose_spent=false;
  int lift_orbs=4;
  trial("special_up",.3f,true,70,over,[&](int t,Seat& in){if (!t) rose_helpless=rose_spent=false;rose_helpless|=A().helpless;rose_spent|=A().recovered;lift_orbs=orbs_ready(A());in[0].special=!t;in[0].y=t?0:1;},
        landed(is(Action::Special,2)),[&](bool& ok){ok=same(B().percent,3) && rose_spent && rose_helpless && lift_orbs==4 && heard("c_ladylimee_lift");
          return pct()+" recovered="+std::to_string(rose_spent)+" helpless="+std::to_string(rose_helpless)+" orbs="+std::to_string(lift_orbs)+" lift_cue="+std::to_string(heard("c_ladylimee_lift"));},true);
  trial("special_down",7.f,false,45,nullptr,decree_in(0,0),[&]{return A().lim.crest.live && A().lim.crest.locked;},
        [&](bool& ok){ok=A().lim.crest.live && heard("c_ladylimee_crest_place") && B().percent==0 && orbs_ready(A())==3;
          return "crest="+std::to_string(A().lim.crest.live)+" orbs="+std::to_string(orbs_ready(A()))+" place_cue="+std::to_string(heard("c_ladylimee_crest_place"))+" "+pct();},false);
  trial("grab",.6f,false,24,nullptr,press_at(0,0,0,&Input::grab),[&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;},
        [&](bool& ok){ok=A().caught==1 && B().held_by==0;return "caught="+std::to_string(A().caught);},true);
  trial("pummel",.6f,false,34,nullptr,[](int t,Seat& in){in[0].grab=t==0;in[0].attack=t==16;},
        landed([&]{const auto& a=A();return a.action==Action::Grab && a.caught==1;}),deals({1}),true);
  const char* throw_keys[]={"throw_forward","throw_back","throw_up","throw_down"};
  const int throw_x[]={1,-1,0,0},throw_y[]={0,0,1,-1};
  const float throw_damage[]={6,8,5,4};
  for (int d=0;d<4;++d)
    trial(throw_keys[d],.6f,false,80,nullptr,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];},landed(is(Action::Throw,d)),
          [&,d](bool& ok){ok=same(B().percent,throw_damage[d]) && B().held_by<0;return pct()+" held_by="+std::to_string(B().held_by);},true);
  const char* taunt_keys[]={"taunt_side","taunt_up","taunt_down"};
  const int taunt_total[]={44,52,60};
  for (int k=0;k<3;++k) {
    int taunted=0;
    glm::vec2 rival_at{};
    trial(taunt_keys[k],6.f,false,80,[&](Fighter&,Fighter& b){rival_at=b.p;},[&,k](int t,Seat& in){in[0].taunt=t==0?k+1:0;taunted+=A().action==Action::Taunt && A().variant==k;},at(Action::Taunt,k,k==2?16:20),
          [&,k](bool& ok){ok=lim_fresh(A()) && B().percent==0 && B().stun==0 && glm::length(B().p-rival_at)<.001f && std::abs(taunted-taunt_total[k])<=1;
            return "orbs="+std::to_string(orbs_ready(A()))+" crest="+std::to_string(A().lim.crest.live)+" shots="+std::to_string(shots_of(A(),-1))+" rival_moved="+num(glm::length(B().p-rival_at))+
                   " taunt_ticks="+std::to_string(taunted)+" want="+std::to_string(taunt_total[k]);},false);
  }
  std::vector<float> sig_hits;
  float sig_seen=0;
  trial("signature",3.f,false,130,[&](Fighter& a,Fighter&){a.meter=100;sig_hits.clear();sig_seen=0;},press_at(0,0,0,&Input::signature),
        [&]{if (B().percent>sig_seen+.01f) sig_hits.push_back(B().percent-sig_seen);sig_seen=B().percent;const int k=first_shot(A(),7);return k>=0 && A().frame>=24 && std::abs(A().lim.shots[k].at.x-A().p.x)>1.2f;},
        [&](bool& ok){bool sizes=!sig_hits.empty();for (float h:sig_hits) sizes=sizes && (same(h,3) || same(h,8));
          ok=sizes && same(A().meter,0) && heard("c_ladylimee_crown") && heard("c_ladylimee_lance");
          return pct()+" hits="+std::to_string(sig_hits.size())+" sizes_3_or_8="+std::to_string(sizes)+" meter="+num(A().meter);},true);
  film=false;

  auto timing=[&](const std::string& key,float gap,bool air,Action act,int var,int start,int active,int total,bool fields,
                  const std::function<void(Fighter&,Fighter&)>& prep,const std::function<void(int,Seat&)>& script) {
    arrange(gap,air);
    if (air) {A().p={0,12.f};A().v={};A().grounded=false;}
    if (prep) prep(A(),B());
    int s=-1,ac=-1,tot=-1,last=-1;
    run(total+60,script,[&](int){
      const auto& a=A();
      if (a.action!=act || (var>=0 && a.variant!=var)) return;
      s=a.move.start;ac=a.move.active;tot=a.move.total;last=std::max(last,a.frame);
    });
    const bool ok=(!fields || ((start<0 || s==start) && (active<0 || ac==active) && tot==total)) && between(float(last+1),float(total),float(total+1));
    verdict(ok,"timing_"+key,"start="+std::to_string(s)+" active="+std::to_string(ac)+" total="+std::to_string(tot)+" last_frame="+std::to_string(last)+
            " want="+std::to_string(start)+"/"+std::to_string(active)+"/"+std::to_string(total));
  };
  timing("jab_1",14.f,false,Action::Jab,0,3,2,14,true,nullptr,press_at(0,0,0,&Input::attack));
  {
    arrange(.55f,false);
    int fields[3][3];
    for (auto& r:fields) r[0]=r[1]=r[2]=-1;
    int last=-1,stop=0;
    run(90,[&](int t,Seat& in){in[0].attack=t%6==0 && !stop;},[&](int){
      const auto& a=A();
      if (a.action!=Action::Jab) return;
      const int v=std::clamp(a.variant,0,2);
      if (fields[v][0]<0) {fields[v][0]=a.move.start;fields[v][1]=a.move.active;fields[v][2]=a.move.total;}
      if (v==2) {stop=1;last=std::max(last,a.frame);}
    });
    verdict(fields[1][0]==4 && fields[1][1]==2 && fields[1][2]==16 && fields[2][0]==6 && fields[2][1]==3 && fields[2][2]==26 && between(float(last+1),26,27),"timing_jab_2_jab_3",
            "jab_2="+std::to_string(fields[1][0])+"/"+std::to_string(fields[1][1])+"/"+std::to_string(fields[1][2])+" jab_3="+std::to_string(fields[2][0])+"/"+
            std::to_string(fields[2][1])+"/"+std::to_string(fields[2][2])+" jab_3_last_frame="+std::to_string(last)+" want 4/2/16 6/3/26");
  }
  timing("dash_attack",14.f,false,Action::Dash,0,8,4,36,true,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack));
  timing("tilt_forward",14.f,false,Action::Tilt,0,7,3,26,true,nullptr,press_at(0,1,0,&Input::attack));
  timing("tilt_up",14.f,false,Action::Tilt,1,6,4,24,true,nullptr,press_at(0,0,1,&Input::attack));
  timing("tilt_down",14.f,false,Action::Tilt,2,5,3,20,true,nullptr,press_at(0,0,-1,&Input::attack));
  timing("aerial_neutral",14.f,true,Action::Air,0,6,6,28,true,nullptr,press_at(0,0,0,&Input::attack));
  timing("aerial_forward",14.f,true,Action::Air,1,9,4,32,true,nullptr,press_at(0,1,0,&Input::attack));
  timing("aerial_back",14.f,true,Action::Air,2,8,3,30,true,nullptr,press_at(0,-1,0,&Input::attack));
  timing("aerial_up",14.f,true,Action::Air,3,7,3,26,true,nullptr,press_at(0,0,1,&Input::attack));
  timing("aerial_down",14.f,true,Action::Air,4,12,3,40,true,nullptr,press_at(0,0,-1,&Input::attack));
  timing("heavy_forward",14.f,false,Action::Heavy,0,17,3,48,true,nullptr,press_at(0,1,0,&Input::heavy));
  timing("heavy_up",14.f,false,Action::Heavy,1,12,4,46,true,nullptr,press_at(0,0,1,&Input::heavy));
  timing("heavy_down",14.f,false,Action::Heavy,2,11,-1,44,true,nullptr,press_at(0,0,-1,&Input::heavy));
  timing("special_neutral_tap",14.f,false,Action::Special,0,15,1,38,true,nullptr,tap);
  timing("special_side",14.f,false,Action::Special,1,17,1,44,true,nullptr,lob);
  timing("special_up",14.f,false,Action::Special,2,8,20,48,true,nullptr,press_at(0,0,1,&Input::special));
  timing("special_down_decree",14.f,false,Action::Special,3,14,1,36,true,nullptr,decree_in(0,0));
  timing("special_down_recall",14.f,false,Action::Special,3,12,4,42,true,nullptr,[](int t,Seat& in){
    in[0].special=t==0 || (t>=46 && t<61);in[0].x=t==0?1:0;in[0].y=t>=46 && t<61?-1:0;});
  timing("special_down_fizzle",14.f,false,Action::Special,3,-1,0,22,true,nullptr,recall_in);
  timing("grab",14.f,false,Action::Grab,-1,7,2,32,true,nullptr,press_at(0,0,0,&Input::grab));
  {
    const int ts[4][3]={{12,1,30},{18,1,40},{15,1,34},{16,1,36}};
    for (int d=0;d<4;++d)
      timing(throw_keys[d],.6f,false,Action::Throw,d,ts[d][0],ts[d][1],ts[d][2],true,nullptr,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];});
  }
  for (int k=0;k<3;++k) timing(taunt_keys[k],14.f,false,Action::Taunt,k,-1,0,taunt_total[k],false,nullptr,[k](int t,Seat& in){in[0].taunt=t==0?k+1:0;});
  timing("signature",14.f,false,Action::Signature,-1,22,51,112,true,[](Fighter& a,Fighter&){a.meter=100;},press_at(0,0,0,&Input::signature));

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
    verdict(same(before,0) && same(gain[0],0) && same(gain[1],0) && same(gain[2],1) && between(float(peak),13,14),"pummel_hits_on_frame_3_window_14",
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
  const std::vector<Spec> specs={
    {"jab",.71f,false,30,Action::Jab,0,1,reach[0]+body,nullptr,press_at(0,0,0,&Input::attack)},
    {"dash_attack",1.48f,false,50,Action::Dash,0,1,reach[2]+body,[&](Fighter& a,Fighter&){a.v.x=state.profiles[hero].run;},press_at(0,1,0,&Input::attack)},
    {"tilt_forward",.71f,false,40,Action::Tilt,0,1,reach[1]+body,nullptr,press_at(0,1,0,&Input::attack)},
    {"tilt_up",.71f,false,40,Action::Tilt,1,1,reach[1]+body,hop,press_at(0,0,1,&Input::attack)},
    {"tilt_down",.71f,false,40,Action::Tilt,2,1,reach[1]+body,nullptr,press_at(0,0,-1,&Input::attack)},
    {"aerial_neutral",.71f,true,40,Action::Air,0,1,reach[4]+body,nullptr,press_at(0,0,0,&Input::attack)},
    {"aerial_forward",.71f,true,44,Action::Air,1,1,reach[5]+body,nullptr,press_at(0,1,0,&Input::attack)},
    {"aerial_back",-.9f,true,44,Action::Air,2,-1,reach[5]+body,nullptr,press_at(0,-1,0,&Input::attack)},
    {"aerial_up",.4f,true,40,Action::Air,3,1,reach[5]+body,above,press_at(0,0,1,&Input::attack)},
    {"aerial_down",.3f,true,70,Action::Air,4,1,.3f+state.profiles[0].width*.5f,[](Fighter& a,Fighter& b){a.p={0,1.f};a.v={};a.grounded=false;b.p={.1f,0};b.v={};b.grounded=true;},
     [&](int t,Seat& in){if (!t) {in[0].attack=true;in[0].y=-1;}if (A().action==Action::Air && A().frame<12) {A().p.y=1.f;A().v={};}}},
    {"heavy_forward",.71f,false,70,Action::Heavy,0,1,reach[3]+body,nullptr,press_at(0,1,0,&Input::heavy)},
    {"heavy_up",.5f,false,60,Action::Heavy,1,1,.25f+body,nullptr,press_at(0,0,1,&Input::heavy)},
    {"heavy_down",.71f,false,60,Action::Heavy,2,1,reach[3]+body,nullptr,press_at(0,0,-1,&Input::heavy)},
    {"heavy_down_rear",-.71f,false,60,Action::Heavy,2,-1,reach[3]+body,nullptr,press_at(0,0,-1,&Input::heavy)},
    {"special_up",.3f,true,70,Action::Special,2,1,.7f,over,press_at(0,0,1,&Input::special)},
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
      if (a.frame>=a.move.start && a.frame<a.move.total) reach_max=std::max(reach_max,a.p.x*dir-home);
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
  auto reach_shot=[&](const std::string& key,int kind,int n,const std::function<void(int,Seat&)>& script,int side) {
    const std::function<void(int,Seat&)> mirrored=[&script,side](int t,Seat& in){script(t,in);in[0].x*=side;};
    auto setup=[&](float off){arrange(4.f,false);pin(A(),{-side*(edge-1.f),0.f});A().facing=side;pin(B(),{A().p.x+side*off,0.f});B().facing=-side;};
    setup(-.8f);
    const float home=A().p.x;
    float far_x=-1e9f,radius=0;
    run(n,mirrored,[&](int){
      for (int i=0;i<12;++i) {
        const auto& s=A().lim.shots[i];
        if (!s.live || s.kind!=kind) continue;
        far_x=std::max(far_x,(s.at.x-home)*side+std::abs(s.v.x)/60.f);
        radius=std::max(radius,radius_of(A(),i));
      }
    });
    const float limit=radius;
    const bool probe=far_x>0 && B().percent==0;
    setup(far_x+limit-.1f);
    run(n,mirrored);
    const float inside=B().percent;
    setup(far_x+limit+.1f);
    run(n,mirrored);
    const bool outside=B().percent==0 && B().damage_at<0;
    verdict(probe && inside>0 && outside,"reach_"+key+(side>0?"_right":"_left"),"shot_radius="+num(radius)+" limit="+num(limit)+" farthest_centre="+num(far_x)+
            " in_range_dealt="+num(inside)+" out_of_range_dealt="+num(B().percent));
  };
  for (int side:{1,-1}) {
    reach_shot("tap_bolt",1,80,tap,side);
    reach_shot("full_bolt",3,150,hold(0,0,0),side);
    reach_shot("court_lob",4,130,lob,side);
  }

  const int lag_want[]={8,12,10,6,18};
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
  arrange(12.f,false);
  {
    int lag=-1;
    bool rose=false;
    run(220,press_at(0,0,1,&Input::special),[&](int){if (!A().grounded) rose=true;else if (rose && lag<0) lag=A().stun;});
    verdict(rose && between(float(lag),13,14),"landing_lag_special_up","landing="+std::to_string(lag)+" want=14 measured_on_first_grounded_tick");
  }

  far_apart();
  {
    int drop_frame=-1,before=-1;
    run(40,tap,[&](int){if (drop_frame<0 && orbs_ready(A())<4) drop_frame=A().frame;if (A().action==Action::Special && A().frame==14) before=orbs_ready(A());});
    verdict(before==4 && between(float(drop_frame),15,16) && orbs_ready(A())==3,"court_spend_at_release",
            "orbs_on_frame_14="+std::to_string(before)+" spent_on_frame="+std::to_string(drop_frame)+" orbs_after="+std::to_string(orbs_ready(A())));
  }
  far_apart();
  {
    int start[4]={-1,-1,-1,-1},done[4]={-1,-1,-1,-1},total[4]={0,0,0,0};
    int overlap=0,chime=0;
    run(340,[](int t,Seat& in){in[0].special=t==0 || t==40;},[&](int t){
      const auto& o=A().lim.orbs;
      overlap=std::max(overlap,counting(A()));
      chime=std::max(chime,A().lim.chime);
      for (int i=0;i<4;++i) {
        if (start[i]<0 && o[i].state==2 && o[i].wait<o[i].total) {start[i]=t;total[i]=o[i].total;}
        if (start[i]>=0 && done[i]<0 && o[i].state==0) done[i]=t;
      }
    });
    int used=0;
    bool spans=true;
    std::string text;
    for (int i=0;i<4;++i) if (start[i]>=0) {
      ++used;
      spans=spans && done[i]>=0 && total[i]==84 && between(float(done[i]-start[i]),83,85);
      text+=" slot"+std::to_string(i)+"="+std::to_string(start[i])+".."+std::to_string(done[i])+"/"+std::to_string(total[i]);
    }
    verdict(used==2 && spans && overlap==1 && times("c_ladylimee_orb_ready")==2 && chime>0,"court_refill_84_one_at_a_time",
            "returns:"+text+" max_counting="+std::to_string(overlap)+" ready_cues="+std::to_string(times("c_ladylimee_orb_ready"))+" chime="+std::to_string(chime));
  }
  arrange(12.f,false);
  {
    int slot=-1,start=-1,done=-1,prev_wait=-1,stun_ticks=0,bad=0;
    run(420,[&](int t,Seat& in){
      in[0].special=t==0;
      if (slot>=0 && done<0 && t%24==0) {pin(B(),{A().p.x-.7f*A().facing,0.f});B().facing=A().facing;in[1].attack=true;}
    },[&](int t){
      const auto& o=A().lim.orbs;
      if (slot<0) for (int i=0;i<4;++i) if (o[i].state==2 && o[i].wait<o[i].total) {slot=i;start=t;prev_wait=o[i].wait;}
      if (slot>=0 && done<0 && t>start) {
        if (o[slot].state==0) done=t;
        else {
          if (A().stun>0 && A().lim.hurt>0) {++stun_ticks;bad+=o[slot].wait<prev_wait;}
          prev_wait=o[slot].wait;
        }
      }
    });
    verdict(slot>=0 && done>=0 && stun_ticks>=10 && bad==0 && done-start>=83+stun_ticks-1,"court_refill_paused_in_hitstun",
            "return_ticks="+std::to_string(done-start)+" hitstun_ticks_while_counting="+std::to_string(stun_ticks)+" decrements_in_hitstun="+std::to_string(bad)+
            " rival_repositioned_behind_each_press=1");
  }
  far_apart();
  {
    int fired=0,bad=0,peak=0,empty_with_orbs=0,prev_ready=4;
    size_t seen=0;
    auto was=alive(A());
    run(420,[](int t,Seat& in){in[0].special=t%38==0;},[&](int){
      const auto made=fresh_of(A(),was,1);
      if (!made.empty()) {fired+=int(made.size());if (prev_ready==0) ++bad;}
      was=alive(A());
      for (;seen<events.size();++seen) if (events[seen]=="c_ladylimee_empty") empty_with_orbs+=prev_ready!=0;
      prev_ready=orbs_ready(A());
      peak=std::max(peak,shots_of(A(),1));
    });
    const int empties=times("c_ladylimee_empty");
    verdict(fired>=4 && empties>=1 && bad==0 && empty_with_orbs==0,"court_empty_cue_no_shot",
            "bolts="+std::to_string(fired)+" empty_cues="+std::to_string(empties)+" bolts_fired_at_0_orbs="+std::to_string(bad)+" empty_cue_with_orbs="+std::to_string(empty_with_orbs));
    verdict(peak>=1 && peak<=3,"tap_bolts_at_most_3","peak_live_tap_bolts="+std::to_string(peak)+" cadence=one press per 38 ticks for 420 ticks");
  }

  far_apart();
  {
    int spawn=-1,life=0,k=-1;
    float v0=0;
    glm::vec2 first{},last{};
    run(90,tap,[&](int){
      if (k<0) {k=first_shot(A(),1);if (k>=0) {spawn=A().frame;v0=speed(A().lim.shots[k].v);first=A().lim.shots[k].at;}}
      if (k>=0 && A().lim.shots[k].live && A().lim.shots[k].kind==1) {++life;last=A().lim.shots[k].at;}
    });
    verdict(between(float(spawn),15,16) && near(v0,11,.02f) && between(float(life),47,49) && heard("c_ladylimee_bolt"),"tap_bolt_frame_15_speed_11_life_48",
            "spawn_frame="+std::to_string(spawn)+" speed="+num(v0)+" life="+std::to_string(life)+" travel="+num(glm::length(last-first))+" cue="+std::to_string(heard("c_ladylimee_bolt")));
  }
  auto charged=[&](int R,int want_kind,float want_speed,int want_life,float want_damage,const std::string& name) {
    arrange(6.f,false);
    int spawn=-1,life=0,k=-1,last=-1,orbs_before=-1,kind=-1;
    float v0=0;
    run(160,hold(R,0,0),[&](int){
      if (A().action==Action::Special && A().variant==0) last=std::max(last,A().frame);
      if (k<0) {k=first_shot(A(),-1);if (k>=0) {spawn=A().frame;v0=speed(A().lim.shots[k].v);kind=A().lim.shots[k].kind;orbs_before=orbs_ready(A());}}
    });
    const float dealt=B().percent;
    far_apart();
    k=-1;
    run(160,hold(R,0,0),[&](int){
      if (k<0) k=first_shot(A(),-1);
      else if (A().lim.shots[k].live && A().lim.shots[k].kind==kind) ++life;
    });
    const bool ok=kind==want_kind && between(float(spawn),float(R+5),float(R+6)) && between(float(last+1),float(R+31),float(R+32)) && near(v0,want_speed,.02f) &&
                  between(float(life+1),float(want_life-1),float(want_life+1)) && orbs_before==2 && same(dealt,want_damage) && heard("c_ladylimee_bolt_charged");
    verdict(ok,name,"kind="+std::to_string(kind)+" release_frame="+std::to_string(R)+" spawn_frame="+std::to_string(spawn)+" free_frame="+std::to_string(last+1)+
            " speed="+num(v0)+" life_unblocked="+std::to_string(life+1)+" orbs_after_release="+std::to_string(orbs_before)+" target="+num(dealt));
  };
  charged(20,2,8,66,6,"partial_bolt_r20");
  arrange(6.f,false);
  {
    int peak=0,full_tick=-1,cue_tick=-1,release_tick=-1,fire_tick=-1,kind=-1,orbs_after=-1;
    float v0=0;
    size_t seen=0;
    run(170,hold(0,0,0),[&](int t){
      const auto& l=A().lim;
      if (l.charge>peak) peak=l.charge;
      if (full_tick<0 && l.charge>=40) full_tick=t;
      for (;seen<events.size();++seen) if (cue_tick<0 && events[seen]=="c_ladylimee_charge_full") cue_tick=t;
      if (peak>0 && release_tick<0 && l.charge==0) release_tick=t;
      if (fire_tick<0) {const int k=first_shot(A(),-1);if (k>=0) {fire_tick=t;kind=l.shots[k].kind;v0=speed(l.shots[k].v);orbs_after=orbs_ready(A());}}
    });
    verdict(between(float(peak),47,48) && full_tick>=0 && cue_tick==full_tick && kind==3 && between(float(fire_tick-release_tick),5,6) && near(v0,8,.02f) && orbs_after==2 &&
            same(B().percent,9),"full_bolt_auto_release_48",
            "max_charge="+std::to_string(peak)+" full_tick="+std::to_string(full_tick)+" full_cue_tick="+std::to_string(cue_tick)+" release_tick="+std::to_string(release_tick)+
            " fire_tick="+std::to_string(fire_tick)+" kind="+std::to_string(kind)+" speed="+num(v0)+" orbs_after="+std::to_string(orbs_after)+" "+pct());
  }
  {
    far_apart();
    const int tap_kind=count_born(90,hold(9,0,0),1);
    far_apart();
    const int part_kind=count_born(90,hold(10,0,0),2);
    verdict(tap_kind==1 && part_kind==1,"release_9_tap_10_charged","release_frame_9_tap_bolts="+std::to_string(tap_kind)+" release_frame_10_partial_bolts="+std::to_string(part_kind));
  }
  {
    const int dx[]={1,1,0,-1,-1,-1,0,1},dy[]={0,1,1,1,0,-1,-1,-1};
    std::string text;
    bool all=true;
    for (int k=0;k<8;++k) {
      far_apart();
      int aim=-1;
      glm::vec2 v{};
      bool got=false;
      run(60,hold(20,dx[k],dy[k]),[&](int t){
        if (t==15) aim=A().lim.aim;
        if (!got) {const int i=first_shot(A(),2);if (i>=0) {got=true;v=unit(A().lim.shots[i].v);}}
      });
      const float ang=float(k)*.785398f;
      const glm::vec2 want={std::cos(ang)*A().facing,std::sin(ang)};
      const bool ok=got && aim==k && glm::length(v-want)<.02f;
      all=all && ok;
      text+=" "+std::to_string(k)+":aim="+std::to_string(aim)+",v="+num(v.x)+","+num(v.y);
    }
    verdict(all,"aim_eight_directions",text);
  }
  far_apart();
  {
    int k=-1,bounce_tick=-1,max_bounces=0;
    float before=0,after=0,vy_after=0;
    run(100,hold(20,1,-1),[&](int t){
      if (k<0) k=first_shot(A(),2);
      if (k<0 || !A().lim.shots[k].live) return;
      const auto& s=A().lim.shots[k];
      max_bounces=std::max(max_bounces,s.bounces);
      if (bounce_tick<0 && s.bounces==1) {bounce_tick=t;after=speed(s.v);vy_after=s.v.y;}
      else if (bounce_tick<0) before=speed(s.v);
    });
    verdict(bounce_tick>=0 && near(before,8,.02f) && near(after,6.8f,.03f) && vy_after>0 && max_bounces==1 && heard("c_ladylimee_bounce"),"bank_shot_once_at_85",
            "speed_before="+num(before)+" after="+num(after)+" after_vy="+num(vy_after)+" max_bounces="+std::to_string(max_bounces)+" cue="+std::to_string(heard("c_ladylimee_bounce")));
  }
  far_apart();
  {
    int peak_charged=0,peak_lob=0;
    run(130,[](int t,Seat& in){in[0].special=t<11 || (t>=45 && t<56);},[&](int){peak_charged=std::max(peak_charged,shots_of(A(),2)+shots_of(A(),3));});
    far_apart();
    run(140,[](int t,Seat& in){if (t==0 || t==46) {in[0].special=true;in[0].x=1;}},[&](int){peak_lob=std::max(peak_lob,shots_of(A(),4));});
    verdict(peak_charged==1 && peak_lob==1,"charged_at_most_1_lob_at_most_1","peak_charged="+std::to_string(peak_charged)+" peak_lob="+std::to_string(peak_lob));
  }
  far_apart();
  {
    int k=-1,spawn=-1,max_bounces=0,life=0;
    float vx=0,vy1=0,vy5=0;
    run(130,lob,[&](int t){
      if (k<0) {k=first_shot(A(),4);if (k>=0) {spawn=A().frame;vx=std::abs(A().lim.shots[k].v.x);vy1=A().lim.shots[k].v.y;life=0;}}
      if (k<0 || !A().lim.shots[k].live || A().lim.shots[k].kind!=4) return;
      ++life;
      if (life==5) vy5=A().lim.shots[k].v.y;
      max_bounces=std::max(max_bounces,A().lim.shots[k].bounces);
      (void)t;
    });
    verdict(between(float(spawn),17,18) && near(vx,7,.02f) && vy5<vy1 && max_bounces==2 && life<=91 && heard("c_ladylimee_lob") && heard("c_ladylimee_bounce"),
            "lob_frame_17_speed_7_two_bounces","spawn_frame="+std::to_string(spawn)+" horizontal="+num(vx)+" vy_first="+num(vy1)+" vy_fifth="+num(vy5)+
            " bounces="+std::to_string(max_bounces)+" life="+std::to_string(life));
  }

  film=true;
  arrange(12.f,false);
  {
    int appear=-1,appear_frame=-1,lock_frame=-1,lock_tick=-1,gone=-1,back=-1,slot=-1,fade_total=-1,age0=-1;
    glm::vec2 offset{},point{};
    bool held=false,lock_cue=false,place_cue=false,fade_cue=false;
    const float home=A().p.x;
    run(380,decree_in(0,0),[&](int t){
      const auto& c=A().lim.crest;
      if (appear<0 && c.live) {appear=t;appear_frame=A().frame;offset={c.at.x-home,c.at.y-A().p.y};point=c.point;slot=c.slot;age0=c.age;own_port=c.port;
        held=slot>=0 && slot<4 && A().lim.orbs[slot].state==1 && orbs_ready(A())==3;place_cue=heard("c_ladylimee_crest_place");}
      if (appear>=0 && lock_tick<0 && c.locked) {lock_tick=t;lock_frame=A().frame;lock_cue=heard("c_ladylimee_crest_lock");}
      if (appear>=0 && gone<0 && !c.live) {gone=t;fade_cue=heard("c_ladylimee_crest_fade");}
      if (gone>=0 && fade_total<0 && slot>=0 && A().lim.orbs[slot].state==2) fade_total=A().lim.orbs[slot].total;
      if (gone>=0 && back<0 && orbs_ready(A())==4) back=t;
    });
    verdict(between(float(appear_frame),14,15) && age0==0 && near(offset.x,3.2f*A().facing,.05f) && between(offset.y,chest_lo,chest_hi) && near(point.x,float(A().facing),.01f) &&
            near(point.y,0,.01f) && held && place_cue,"crest_tell_frame_14",
            "frame="+std::to_string(appear_frame)+" age="+std::to_string(age0)+" ahead="+num(offset.x)+" height="+num(offset.y)+" point="+num(point.x)+","+num(point.y)+
            " orb_held="+std::to_string(held)+" place_cue="+std::to_string(place_cue));
    verdict(between(float(lock_frame),26,27) && lock_cue,"crest_lock_frame_26","lock_frame="+std::to_string(lock_frame)+" lock_cue="+std::to_string(lock_cue));
    verdict(appear>=0 && between(float(gone-appear),299,301) && fade_cue && fade_total==30 && between(float(back-gone),29,31),"crest_unused_fades_300_orb_back_30",
            "life="+std::to_string(gone-appear)+" fade_cue="+std::to_string(fade_cue)+" orb_total="+std::to_string(fade_total)+" back_after="+std::to_string(back-gone));
  }
  arrange(12.f,false);
  {
    glm::vec2 locked_point{},later{};
    bool locked=false,steer_shot=false,line_shot=false,stub_shot=false;
    int steer_age=-1,line_age=-1,stub_age=-1;
    run(60,[](int t,Seat& in){in[0].special=t==0;in[0].y=t==0?-1:0;if (t>=13 && t<=23) in[0].y=1;if (t==24) {in[0].x=1;in[0].y=1;}if (t>=25 && t<=34) {in[0].x=0;in[0].y=-1;}},
        [&](int t){
          const auto& c=A().lim.crest;
          if (!locked && c.locked) {locked=true;locked_point=c.point;}
          if (t==40) later=c.point;
          if (c.live && !c.locked && c.age==6 && !steer_shot) {steer_age=c.age;steer_shot=snap("crest_steer",false);}
          if (c.live && c.locked && c.age==20 && !line_shot) {line_age=c.age;line_shot=snap("crest_exit_line",false);}
          if (c.live && c.locked && c.age==40 && !stub_shot) {stub_age=c.age;stub_shot=snap("crest_stub",false);}
        });
    const glm::vec2 want=glm::vec2(.7071f*A().facing,.7071f);
    verdict(locked && glm::length(locked_point-want)<.02f && glm::length(later-want)<.02f,"crest_steer_last_value_frame_25_kept",
            "point_at_lock="+num(locked_point.x)+","+num(locked_point.y)+" point_after_stick_change="+num(later.x)+","+num(later.y)+" want="+num(want.x)+","+num(want.y));
    verdict(steer_shot && line_shot && stub_shot,"crest_aim_and_exit_line_captured",
            "crest_steer.png age="+std::to_string(steer_age)+" (8 live dots) crest_exit_line.png age="+std::to_string(line_age)+" (8 dots after lock) crest_stub.png age="+
            std::to_string(stub_age)+" (3-dot stub), crest drawn at 1.3x, aim marker at the long point");
  }
  film=false;

  auto break_at=[&](bool on_lock,const std::string& name) {
    int mark=-1;
    float cx=0;
    const auto din=decree_in(0,0);
    far_apart();
    run(40,din,[&](int t){const auto& c=A().lim.crest;if (mark<0 && (on_lock?c.locked:c.live)) {mark=t;cx=c.at.x;}});
    if (mark<0) {not_run(name,"no crest in the clean run");return;}
    for (int k=0;k<=mark;++k) {
      far_apart();
      pin(B(),{cx+.45f*A().facing,0.f});
      B().facing=-A().facing;
      int act=-1,gone=-1,back=-1,slot=-1,total=-1;
      bool cue=false;
      run(170,[&,k](int t,Seat& in){din(t,in);in[1].attack=t==k;},[&](int t){
        const auto& b=B();
        if (act<0 && b.action==Action::Jab && b.frame>=b.move.start) act=t;
        const auto& c=A().lim.crest;
        if (c.live) slot=c.slot;
        if (t>=mark && gone<0 && !c.live) {gone=t;cue=heard("c_ladylimee_crest_break");}
        if (gone>=0 && total<0 && slot>=0 && A().lim.orbs[slot].state==2) total=A().lim.orbs[slot].total;
        if (gone>=0 && back<0 && orbs_ready(A())==4) back=t;
      });
      if (act!=mark) continue;
      verdict(between(float(gone),float(mark),float(mark+1)) && cue && total==90 && between(float(back-gone),89,91),name,
              "rival_jab_active_tick="+std::to_string(act)+" mark_tick="+std::to_string(mark)+" broken_tick="+std::to_string(gone)+" break_cue="+std::to_string(cue)+
              " orb_total="+std::to_string(total)+" back_after="+std::to_string(back-gone)+" rival_pinned_at_crest=1");
      return;
    }
    not_run(name,"no rival jab press became active on tick "+std::to_string(mark));
  };
  break_at(false,"crest_break_on_tell_frame_90_return");
  break_at(true,"crest_break_on_first_locked_frame_90_return");

  far_apart();
  {
    int recall_last=-1,gone=-1,back=-1,slot=-1,total=-1;
    decree(0,0);
    const bool set=A().lim.crest.live && A().lim.crest.locked;
    slot=A().lim.crest.slot;
    run(140,recall_in,[&](int t){
      if (A().action==Action::Special && A().variant==3) recall_last=std::max(recall_last,A().frame);
      if (gone<0 && !A().lim.crest.live) gone=t;
      if (gone>=0 && total<0 && slot>=0 && A().lim.orbs[slot].state==2) total=A().lim.orbs[slot].total;
      if (back<0 && orbs_ready(A())==4) back=t;
    });
    const int end=recall_last+1-1;
    verdict(set && between(float(recall_last+1),42,43) && gone>=0 && total==30 && between(float(back-end),29,31) && heard("c_ladylimee_recall"),"recall_cancels_crest_42_lag_orb_30_after",
            "crest_set="+std::to_string(set)+" recall_frames="+std::to_string(recall_last+1)+" crest_gone_tick="+std::to_string(gone)+" orb_total="+std::to_string(total)+
            " back_after_recall_end="+std::to_string(back-end)+" recall_cue="+std::to_string(heard("c_ladylimee_recall")));
  }
  far_apart();
  {
    decree(0,0);
    const bool first=A().lim.crest.live;
    const int first_age=A().lim.crest.age;
    int wait=0,popped=-1,during=0;
    run(40,decree_in(0,0),[&](int t){
      wait=std::max(wait,A().lim.crest_wait);
      if (popped<0 && (!A().lim.crest.live || A().lim.crest.age<first_age)) popped=t;
      during+=A().lim.crest.live && A().lim.crest_wait>0;
    });
    const bool none_after=!A().lim.crest.live;
    run(20,decree_in(0,0),[&](int){during+=A().lim.crest.live && A().lim.crest_wait>0;});
    for (int i=0;i<90 && (A().lim.crest_wait>0 || A().action!=Action::Neutral);++i) run(1,nullptr);
    decree(0,0);
    verdict(first && popped>=0 && between(float(wait),44,45) && none_after && during==0 && A().lim.crest.live,"second_placement_pops_first_45_wait",
            "first="+std::to_string(first)+" popped_tick="+std::to_string(popped)+" max_wait="+std::to_string(wait)+" crest_during_wait="+std::to_string(during)+
            " placed_after_wait="+std::to_string(A().lim.crest.live));
  }
  arrange(12.f,false);
  {
    A().p={-8.f,6.f};A().v={};A().grounded=false;
    glm::vec2 spot{};
    float y10=0,y20=0,drift=0;
    bool placed=false;
    run(40,decree_in(0,0),[&](int){
      const auto& c=A().lim.crest;
      if (A().frame==10) y10=A().p.y;
      if (A().frame==20) y20=A().p.y;
      if (!placed && c.live) {placed=true;spot=c.at;}
      else if (placed && c.live) drift=std::max(drift,glm::length(c.at-spot));
    });
    verdict(placed && y20<y10 && drift<.001f && A().lim.crest.surface==-1,"air_placement_world_fixed_keeps_fall",
            "placed="+std::to_string(placed)+" y_frame10="+num(y10)+" y_frame20="+num(y20)+" crest_drift="+num(drift)+" surface="+std::to_string(A().lim.crest.surface)+" state_injected_airborne=1");
  }
  arrange(12.f,false);
  {
    A().p={0,.35f};A().v={};A().grounded=false;
    int landed_frame=-1;
    bool ever_crest=false;
    run(40,decree_in(0,0),[&](int){if (landed_frame<0 && A().grounded) landed_frame=A().frame;ever_crest|=A().lim.crest.live;});
    verdict(landed_frame>=0 && landed_frame<14 && !ever_crest && orbs_ready(A())==4,"air_landing_before_14_cancels_no_spend",
            "landed_frame="+std::to_string(landed_frame)+" crest="+std::to_string(ever_crest)+" orbs="+std::to_string(orbs_ready(A()))+" state_injected_airborne=1");
  }
  {
    int deck=-1;
    for (size_t i=0;i<state.arenas.size();++i) if (state.arenas[i].hazard==2) deck=int(i);
    const int kept_arena=state.arena;
    const auto kept_flags=state.flags;
    const bool flagged=state.on("hazards");
    auto slide=[](int t){return 5.f*std::sin(float(t)/60.f*.785398f);};
    bool placed=false,broke=false,cue=false;
    float drift=0,moved=0,rel=0,from=0;
    int surface=-1,total=-1,slot=-1,back=-1,gone=-1;
    if (deck>=0) {
      state.arena=deck;
      if (!flagged) state.flags["hazards"]=true;
      state.rules.hazards=true;
      arrange(8.f,false);
      A().p={slide(state.ticks),2.4f};A().v={};A().grounded=true;
      B().p={-6.f,0};B().v={};B().grounded=true;
      run(80,decree_in(0,0),[&](int){
        const auto& c=A().lim.crest;
        if (!c.live) return;
        if (!placed) {placed=true;surface=c.surface;slot=c.slot;rel=c.at.x-slide(state.ticks);from=slide(state.ticks);}
        else drift=std::max(drift,std::abs(c.at.x-slide(state.ticks)-rel));
        moved=std::abs(slide(state.ticks)-from);
      });
      state.rules.hazards=false;
      run(130,nullptr,[&](int t){
        if (gone<0 && !A().lim.crest.live) {gone=t;cue=heard("c_ladylimee_crest_break");}
        if (gone>=0 && total<0 && slot>=0 && A().lim.orbs[slot].state==2) total=A().lim.orbs[slot].total;
        if (gone>=0 && back<0 && slot>=0 && A().lim.orbs[slot].state==0) back=t;
      });
      broke=gone>=0 && gone<=1;
    }
    state.arena=kept_arena;
    state.flags=kept_flags;
    state.rules.hazards=false;
    verdict(deck>=0 && placed && surface>=0 && moved>.3f && drift<.03f,"crest_rides_moving_platform","arena="+std::to_string(deck)+" placed="+std::to_string(placed)+
            " surface="+std::to_string(surface)+" platform_moved="+num(moved)+" crest_drift="+num(drift)+" state_injected_platform_start=1 state_injected_hazards="+std::to_string(!flagged));
    verdict(deck>=0 && placed && broke && cue && total==90 && between(float(back-gone),89,91),"crest_breaks_when_platform_removed",
            "broken_tick_after_removal="+std::to_string(gone)+" break_cue="+std::to_string(cue)+" orb_total="+std::to_string(total)+" back_after="+std::to_string(back-gone)+
            " state_injected_platform_removal=1");
  }
  {
    int mark=-1;
    const auto din=decree_in(0,0);
    arrange(-.8f,false);
    run(40,din,[&](int t){if (mark<0 && A().lim.crest.live) mark=t;});
    int before=-1,on=-1;
    bool before_ok=false,on_ok=false;
    for (int k=0;mark>0 && k<=mark+1 && (before<0 || on<0);++k) {
      arrange(-.8f,false);
      int hit=-1;
      run(70,[&,k](int t,Seat& in){din(t,in);in[1].attack=t==k;},[&](int t){if (hit<0 && A().percent>0) hit=t;});
      const bool crest=A().lim.crest.live;
      const int r=orbs_ready(A());
      if (hit==mark-1 && before<0) {before=k;before_ok=!crest && r==4;}
      if (hit==mark+1 && on<0) {on=k;on_ok=crest && r==3;}
    }
    if (before<0) not_run("decree_hit_before_14_no_crest_no_spend","no rival press landed on tick "+std::to_string(mark-1));
    else verdict(before_ok,"decree_hit_before_14_no_crest_no_spend","press_tick="+std::to_string(before)+" mark_tick="+std::to_string(mark));
    if (on<0) not_run("decree_hit_after_14_crest_stays","no rival press landed on tick "+std::to_string(mark+1));
    else verdict(on_ok,"decree_hit_after_14_crest_stays","press_tick="+std::to_string(on)+" mark_tick="+std::to_string(mark));
  }
  arrange(-.8f,false);
  {
    bool hit=false,kept=false,next=false;
    int k=-1;
    run(60,[](int t,Seat& in){in[0].special=t==0;in[1].attack=t==20;},[&](int){
      if (k<0) k=first_shot(A(),1);
      if (hit && !next) {next=true;kept=kept && k>=0 && A().lim.shots[k].live;}
      if (!hit && A().percent>0) {hit=true;kept=k>=0 && A().lim.shots[k].live;}
    });
    verdict(hit && kept,"bolt_survives_owner_hit","hit="+std::to_string(hit)+" bolt_live_after_hit="+std::to_string(kept));
  }
  {
    int found=-1,born_n=0,charge=-1,r=-1;
    for (int k=0;k<=14 && found<0;++k) {
      arrange(-.8f,false);
      int hit=-1,charge_before=0;
      bool struck=false;
      int made=0;
      auto was=alive(A());
      run(100,[&,k](int t,Seat& in){in[0].special=!struck && t<70;in[1].attack=t==k;},[&](int t){
        if (hit<0 && A().percent>0) {hit=t;struck=true;}
        if (!struck) charge_before=A().lim.charge;
        made+=int(fresh_of(A(),was,-1).size());
        was=alive(A());
      });
      if (hit!=14) continue;
      found=k;born_n=made;charge=A().lim.charge;r=orbs_ready(A());
      (void)charge_before;
    }
    if (found<0) not_run("held_charge_hit_frame_15_no_spend","no rival press landed on tick 14 (frame 15)");
    else verdict(born_n==0 && charge==0 && r==4,"held_charge_hit_frame_15_no_spend","press_tick="+std::to_string(found)+" shots="+std::to_string(born_n)+
                 " charge_after="+std::to_string(charge)+" orbs="+std::to_string(r));
  }
  auto stock_check=[&] {
    arrange(12.f,false);
    decree(0,0);
    run(20,tap);
    const bool set=A().lim.crest.live && shots_of(A(),1)>0;
    A().p={0,-60.f};A().v={};A().grounded=false;
    int loss=-1;
    bool clean=false,objects=true;
    run(200,nullptr,[&](int t){
      if (loss<0 && A().stock<2) {loss=t;clean=lim_clear(A());objects=std::none_of(state.objects.begin(),state.objects.end(),[](const PlatformFight::Object& o){return o.owner==0 && o.life>0;});}
    });
    verdict(set && loss>=0 && clean && objects && orbs_ready(A())==4,"stock_loss_resets_orbs_crest_shots",
            "set="+std::to_string(set)+" loss_tick="+std::to_string(loss)+" clear_on_loss_tick="+std::to_string(clean)+" no_owned_objects="+std::to_string(objects)+
            " orbs_after_respawn="+std::to_string(orbs_ready(A())));
  };
  stock_check();

  struct Bend {bool set=false;int bend_tick=-1,bends=0,after_bad=0;float before=0,after=0,self=0;glm::vec2 v_after{},point{};};
  auto bend_test=[&](int sx,int sy,const std::function<void(int,Seat&)>& fire,int kind,bool still,bool move_crest,glm::vec2 put)->Bend {
    Bend r;
    far_apart();
    decree(sx,sy);
    if (move_crest) A().lim.crest.at=put;
    const glm::vec2 centre=A().lim.crest.at;
    r.set=A().lim.crest.live && A().lim.crest.locked;
    r.point=A().lim.crest.point;
    const float self=A().percent;
    int k=-1;
    float last_speed=0;
    events.clear();
    run(110,fire,[&](int){
      if (k<0) k=first_shot(A(),kind);
      if (k<0 || !A().lim.shots[k].live) return;
      const auto& s=A().lim.shots[k];
      if (!s.bent) {last_speed=speed(s.v);return;}
      if (r.bend_tick<0) {
        r.bend_tick=ticked;r.before=last_speed;r.after=speed(s.v);r.v_after=s.v;
        if (still && A().lim.crest.locked && snap("gimmick",false)) sheet_rows<<"gimmick 0 0 0 0 0\n"<<std::flush;
      } else if (glm::length(unit(s.v)-unit(r.v_after))>.01f) ++r.after_bad;
    });
    r.bends=times("c_ladylimee_crest_bend");
    r.self=A().percent-self;
    (void)centre;
    return r;
  };
  film=true;
  {
    const Bend r=bend_test(0,1,tap,1,true,false,{});
    verdict(r.set && r.bend_tick>=0 && near(r.before,11,.02f) && near(r.after,11,.02f) && glm::dot(unit(r.v_after),r.point)>.999f && near(r.point.y,1,.01f) &&
            r.after_bad==0 && r.bends==1 && same(r.self,0),"bend_tap_along_point_same_speed",
            "speed="+num(r.before)+"->"+num(r.after)+" v="+num(r.v_after.x)+","+num(r.v_after.y)+" point="+num(r.point.x)+","+num(r.point.y)+" bend_cues="+std::to_string(r.bends)+
            " direction_changes_after="+std::to_string(r.after_bad));
    verdict(r.bend_tick>=0 && std::filesystem::is_regular_file(dir+"/gimmick.png"),"gimmick_crest_bend_on_screen","gimmick.png on the bend tick with the crest locked");
  }
  {
    const Bend r=bend_test(-1,0,tap,1,false,false,{});
    verdict(r.set && r.bend_tick>=0 && r.v_after.x*A().facing<0 && r.after_bad==0 && r.bends==1 && same(r.self,0),"bend_once_per_shot",
            "crest_points_back v_after="+num(r.v_after.x)+","+num(r.v_after.y)+" bend_cues="+std::to_string(r.bends)+" direction_changes_after="+std::to_string(r.after_bad)+
            " self_damage="+num(r.self));
  }
  {
    const Bend r=bend_test(0,1,hold(20,0,0),2,false,false,{});
    verdict(r.set && r.bend_tick>=0 && near(r.before,8,.02f) && near(r.after,8,.02f) && glm::dot(unit(r.v_after),r.point)>.999f && r.after_bad==0,"charged_bolt_bends_same_speed",
            "speed="+num(r.before)+"->"+num(r.after)+" bend_cues="+std::to_string(r.bends));
  }
  film=false;
  {
    glm::vec2 put{};
    bool found=false;
    far_apart();
    run(80,lob,[&](int){const int k=first_shot(A(),4);if (k<0 || found) return;const auto& s=A().lim.shots[k];if ((s.at.x-A().p.x)*A().facing>=2.f) {put=s.at;found=true;}});
    const Bend r=bend_test(0,0,lob,4,false,true,put);
    verdict(found && r.set && r.bend_tick>=0 && near(r.after,r.before,.05f) && glm::dot(unit(r.v_after),r.point)>.999f && r.after_bad==0,"lob_bends_into_straight_line",
            "speed="+num(r.before)+"->"+num(r.after)+" v="+num(r.v_after.x)+","+num(r.v_after.y)+" direction_changes_after="+std::to_string(r.after_bad)+" state_injected_crest_on_lob_path=1");
  }
  {
    float path_y=-1,rad=0;
    far_apart();
    run(30,tap,[&](int){const int k=first_shot(A(),1);if (k>=0 && path_y<0) {path_y=A().lim.shots[k].at.y;rad=radius_of(A(),k);}});
    const float thr=.7f+rad;
    auto edge_run=[&](float off,float& d_before,float& d_at,bool& straight)->int {
      far_apart();
      decree(0,1);
      if (!A().lim.crest.locked || path_y<0) return -2;
      A().lim.crest.at.y=path_y+off;
      const glm::vec2 c=A().lim.crest.at;
      int k=-1,bend=-1;
      glm::vec2 v0{};
      straight=true;
      run(80,tap,[&](int t){
        if (k<0) {k=first_shot(A(),1);if (k>=0) v0=A().lim.shots[k].v;}
        if (k<0 || !A().lim.shots[k].live) return;
        const auto& s=A().lim.shots[k];
        const float d=glm::length(s.at-c);
        straight=straight && glm::length(s.v-v0)<.01f;
        if (!s.bent) d_before=d;
        else if (bend<0) {bend=t;d_at=d;}
      });
      return bend;
    };
    float in_before=-1,in_at=-1,out_before=-1,out_at=-1;
    bool in_straight=false,out_straight=false;
    const int in_bend=edge_run(thr-.05f,in_before,in_at,in_straight);
    const int out_bend=edge_run(thr+.05f,out_before,out_at,out_straight);
    verdict(path_y>0 && in_bend>=0 && in_before>thr && in_at<=thr+.19f && out_bend==-1 && out_straight,"bend_only_on_crest_contact",
            "contact_radius="+num(thr)+" inside_pass: tick_before_distance="+num(in_before)+" bend_tick_distance="+num(in_at)+" outside_pass: bent="+std::to_string(out_bend>=0)+
            " straight="+std::to_string(out_straight)+" bolt_height="+num(path_y)+" state_injected_crest_height=1");
  }

  far_apart();
  {
    decree(0,0);
    const glm::vec2 cat=A().lim.crest.at,cpt=A().lim.crest.point;
    const int slot=A().lim.crest.slot;
    const bool set=A().lim.crest.live && A().lim.crest.locked;
    pin(A(),{cat.x-1.f*A().facing,0.f});
    pin(B(),{cat.x+2.5f*A().facing,0.f});
    B().facing=-A().facing;
    std::vector<float> angles,hits;
    float sp=0,seen=0;
    int burst=-1,first=-1,life=0,gone=-1,total=-1,back=-1;
    auto was=alive(A());
    run(150,press_at(0,1,0,&Input::heavy),[&](int){
      const int t=state.ticks;
      const auto made=fresh_of(A(),was,6);
      if (burst<0 && !made.empty()) {
        burst=t;first=made.front();
        for (int k:made) if (A().lim.shots[k].v.y>A().lim.shots[first].v.y) first=k;
        for (int k:made) {
          const auto& s=A().lim.shots[k];
          float d=(std::atan2(s.v.y,s.v.x)-std::atan2(cpt.y,cpt.x))*57.29578f;
          while (d>180) d-=360;
          while (d<-180) d+=360;
          angles.push_back(d);
          sp=std::max(sp,speed(s.v));
        }
      }
      if (first>=0 && A().lim.shots[first].live && A().lim.shots[first].kind==6) life=std::max(life,A().lim.shots[first].age);
      if (burst>=0 && gone<0 && !A().lim.crest.live) gone=t;
      if (gone>=0 && total<0 && slot>=0 && A().lim.orbs[slot].state==2) total=A().lim.orbs[slot].total;
      if (gone>=0 && back<0 && slot>=0 && A().lim.orbs[slot].state==0) back=t;
      if (B().percent>seen+.01f) hits.push_back(B().percent-seen);
      seen=B().percent;
      was=alive(A());
    });
    std::sort(angles.begin(),angles.end());
    const bool fan=angles.size()==3 && near(angles[0],-20,1) && near(angles[1],0,1) && near(angles[2],20,1);
    bool fives=!hits.empty();
    for (float h:hits) fives=fives && h>4.99f && same(std::fmod(h+.005f,5.f),.005f);
    std::string text;
    for (float a:angles) text+=" "+num(a);
    verdict(set && fan && near(sp,12,.02f) && between(float(life),23,25) && between(float(gone-burst),0,1) && total==60 && between(float(back-gone),59,61) &&
            heard("c_ladylimee_shards") && A().lim.burst>=0 && fives,"gavel_bursts_own_crest_three_shards",
            "angles:"+text+" speed="+num(sp)+" shard_life="+std::to_string(life)+" crest_gone_after="+std::to_string(gone-burst)+" orb_total="+std::to_string(total)+
            " back_after="+std::to_string(back-gone)+" shard_hits="+std::to_string(hits.size())+" each_5="+std::to_string(fives)+" state_injected_position=1");
  }
  arrange(12.f,false);
  {
    int fired=0;
    auto was=alive(A());
    run(170,[&](int t,Seat& in){
      in[0].special=t==0 || t==44 || (t>=84 && t<99);
      in[0].x=t==0?1:0;
      in[0].y=t>=84 && t<99?-1:0;
      if (t>=84) {pin(B(),{A().p.x+2.f*A().facing,0.f});B().facing=-A().facing;}
    },[&](int){fired+=int(fresh_of(A(),was,-1).size());was=alive(A());});
    (void)fired;
  }
  {
    arrange(12.f,false);
    pin(B(),{edge-.3f,0.f});
    int out_before=-1,recall_shots=0;
    float rs=0;
    bool restored=false;
    std::array<int,12> kinds{};
    run(190,[&](int t,Seat& in){
      in[0].special=t==0 || t==44 || (t>=84 && t<99);
      in[0].x=t==0?1:0;
      in[0].y=t>=84 && t<99?-1:0;
      if (t>=84) {pin(B(),{A().p.x+2.f*A().facing,0.f});B().facing=-A().facing;}
    },[&](int t){
      if (t==83) out_before=4-orbs_ready(A());
      for (int k=0;k<12;++k) {
        const auto& q=A().lim.shots[k];
        const int now=q.live?q.kind:0;
        if (now==5 && kinds[k]!=5) {++recall_shots;rs=std::max(rs,speed(q.v));}
        kinds[k]=now;
      }
      if (t>95 && orbs_ready(A())==4) restored=true;
    });
    verdict(out_before==2 && recall_shots==2 && near(rs,18,.02f) && same(B().percent,4) && restored && heard("c_ladylimee_recall"),"recall_returns_orbs_hits_2",
            "orbs_out_before="+std::to_string(out_before)+" recall_orbs="+std::to_string(recall_shots)+" speed="+num(rs)+" rival_took="+num(B().percent)+
            " supply_restored="+std::to_string(restored)+" state_injected_rival_position=1");
  }
  arrange(12.f,false);
  {
    const glm::vec2 rival=B().p;
    int fizzle=0,last=-1,made=0;
    auto was=alive(A());
    run(60,recall_in,[&](int){
      fizzle=std::max(fizzle,A().lim.fizzle);
      if (A().action==Action::Special && A().variant==3) last=std::max(last,A().frame);
      made+=int(fresh_of(A(),was,-1).size());
      was=alive(A());
    });
    verdict(fizzle>0 && between(float(last+1),22,23) && made==0 && orbs_ready(A())==4 && !A().lim.crest.live && A().lim.crest_wait==0 && B().percent==0 &&
            glm::length(B().p-rival)<.001f,"fizzle_22_nothing_changed",
            "fizzle_peak="+std::to_string(fizzle)+" frames="+std::to_string(last+1)+" shots="+std::to_string(made)+" orbs="+std::to_string(orbs_ready(A()))+" "+pct());
  }
  {
    arrange(12.f,false);
    float base=A().p.y,top=base;
    bool helpless=false;
    run(80,press_at(0,0,1,&Input::special),[&](int){
      if (A().action==Action::Special && A().variant==2 && A().frame==7) base=A().p.y;
      top=std::max(top,A().p.y);
      helpless|=A().helpless;
    });
    const int orbs=orbs_ready(A());
    verdict(between(top-base,3.15f,3.25f) && helpless && orbs==4 && heard("c_ladylimee_lift"),"sceptre_lift_rise_3_2_helpless_no_orb",
            "rise="+num(top-base)+" measured_from=frame_7_end helpless="+std::to_string(helpless)+" orbs="+std::to_string(orbs));
    arrange(12.f,false);
    A().p={0,6.f};A().v={};A().grounded=false;
    bool first=false,second=false;
    run(60,[](int t,Seat& in){in[0].special=t==0 || t==51;in[0].y=t==0 || t==51?1:0;},[&](int t){
      if (t==0) first=A().action==Action::Special && A().variant==2;
      if (t==50) {A().p={0,6.f};A().v={};A().grounded=false;A().helpless=false;}
      if (t==52) second=A().action==Action::Special && A().variant==2;
    });
    verdict(first && !second && A().lim.lifted,"sceptre_lift_once_per_airtime","first="+std::to_string(first)+" second="+std::to_string(second)+" lifted="+std::to_string(A().lim.lifted)+
            " state_injected_helpless_cleared=1");
  }
  {
    auto gem=[&](int place_frame,int& hit_frame,glm::vec2& push,float& dealt) {
      arrange(12.f,false);
      A().p={0,2.2f};A().v={};A().grounded=false;
      pin(B(),{4.f,0.f});
      hit_frame=-1;push={};
      run(60,[&](int t,Seat& in){
        if (!t) {in[0].attack=true;in[0].y=-1;}
        if (A().action==Action::Air && A().variant==4 && A().frame<16) {A().p={0,2.2f};A().v={};}
        if (A().action==Action::Air && A().variant==4 && A().frame+1>=place_frame && hit_frame<0) pin(B(),{.1f,1.2f});
      },[&](int){
        if (hit_frame<0 && B().percent>0) {hit_frame=A().frame;push=glm::length(B().launch)>.01f?B().launch:B().v;}
      });
      dealt=B().percent;
    };
    int f12=-1,f13=-1,f14=-1;
    glm::vec2 p12{},p13{},p14{};
    float d12=0,d13=0,d14=0;
    gem(12,f12,p12,d12);
    gem(13,f13,p13,d13);
    gem(14,f14,p14,d14);
    verdict(f12==12 && f13==13 && f14==14 && p12.y<0 && p13.y<0 && p14.y>0 && same(d12,8) && same(d13,8) && same(d14,8),"gem_drop_spike_first_two_active_frames",
            "frame12: hit_frame="+std::to_string(f12)+" push_y="+num(p12.y)+" frame13: hit_frame="+std::to_string(f13)+" push_y="+num(p13.y)+" frame14: hit_frame="+std::to_string(f14)+
            " push_y="+num(p14.y)+" dealt="+num(d12)+","+num(d13)+","+num(d14)+" state_injected_hold=1 state_injected_rival_entry=1");
  }
  {
    auto smash=[&](float gap,int& hit_frame) {
      arrange(gap,false);
      if (gap<0) B().facing=1;
      hit_frame=-1;
      run(60,press_at(0,0,-1,&Input::heavy),[&](int){if (hit_frame<0 && B().percent>0) hit_frame=A().frame;});
      return B().percent;
    };
    int ff=-1,rf=-1,cf=-1;
    const float front=smash(.8f,ff),rear=smash(-.8f,rf),centre=smash(.1f,cf);
    verdict(same(front,9) && between(float(ff),11,12) && same(rear,10) && between(float(rf),18,19) && (same(centre,9) || same(centre,10)),"down_smash_front_11_rear_18_one_hit",
            "front="+num(front)+" at_frame="+std::to_string(ff)+" rear="+num(rear)+" at_frame="+std::to_string(rf)+" overlapping_target="+num(centre));
  }
  {
    const int release_want[]={12,18,15,16};
    for (int d=0;d<4;++d) {
      arrange(.6f,false);
      int release_frame=-1,flip_frame=-1;
      const int face=A().facing;
      run(80,[&,d](int t,Seat& in){in[0].grab=t==0;if (t==16) in[0].x=throw_x[d],in[0].y=throw_y[d];},[&](int){
        if (A().action!=Action::Throw || A().variant!=d) return;
        if (release_frame<0 && B().held_by<0) release_frame=A().frame;
        if (flip_frame<0 && A().facing!=face) flip_frame=A().frame;
      });
      verdict(between(float(release_frame),float(release_want[d]),float(release_want[d]+1)),std::string(throw_keys[d])+"_release_frame",
              "release_frame="+std::to_string(release_frame)+" want="+std::to_string(release_want[d]));
      if (d==1) verdict(between(float(flip_frame),16,17),"throw_back_flips_on_16","flip_frame="+std::to_string(flip_frame));
    }
  }
  film=true;
  arrange(12.f,false);
  {
    A().meter=100;
    pin(B(),{A().p.x-3.f,0.f});
    std::vector<int> frames;
    std::vector<float> ys;
    int peak=0,last=-1,first=-1,life=0,first_age=0,final_k=-1,final_age=0,final_life=0;
    float x0=A().p.x,drift=0,sp=0,origin=0,travel=0;bool far_shot=false;
    run(150,press_at(0,0,0,&Input::signature),[&](int){
      for (int k=0;k<12;++k) {
        const auto& q=A().lim.shots[k];
        if (!q.live || q.kind!=7 || q.age!=1) continue;
        frames.push_back(A().frame);ys.push_back(q.at.y-A().p.y);sp=std::max(sp,speed(q.v));
        if (first<0) first=k;
        if (frames.size()==6){final_k=k;origin=x0+.6f;}
      }
      if (first>=0 && first_age>=0) {
        const auto& q=A().lim.shots[first];
        if (q.live && q.kind==7 && q.age>first_age) {++life;first_age=q.age;}
        else if (!q.live || q.age<first_age) first_age=-1;
      }
      if (final_k>=0 && A().lim.shots[final_k].live && A().lim.shots[final_k].kind==7 && A().lim.shots[final_k].age>final_age) {++final_life;final_age=A().lim.shots[final_k].age;
        travel=std::abs(A().lim.shots[final_k].at.x-origin);
        if(travel>=13.98f&&!far_shot){
          auto camera=state.camera;float width=state.view_width;
          state.camera={x0+7,1.4f};state.view_width=20;
          far_shot=shot("last_lance_range",false,false,true);
          state.camera=camera;state.view_width=width;
        }}
      peak=std::max(peak,shots_of(A(),7));
      if (A().action==Action::Signature) {last=std::max(last,A().frame);drift=std::max(drift,std::abs(A().p.x-x0));}
    });
    const int want[]={22,32,42,52,62,72};
    bool timed=frames.size()==6;
    for (int i=0;timed && i<6;++i) timed=between(float(frames[i]),float(want[i]),float(want[i]+1));
    const bool lanes=ys.size()==6 && ys[0]<ys[2] && ys[2]<ys[1] && near(ys[3],ys[0],.01f) && near(ys[4],ys[1],.01f) && near(ys[5],ys[2],.01f);
    std::string text;
    for (size_t i=0;i<frames.size();++i) text+=" "+std::to_string(frames[i])+"@"+num(ys[i]);
    verdict(far_shot&&travel>=13.98f,"last_lance_range","travel="+num(travel));
    verdict(timed && lanes && peak==2 && near(sp,24,.02f) && life==20 && between(float(final_life),35,37) && between(float(last+1),112,113) && drift<.001f,
            "coronation_volley_spawns_lanes_rooted","lances:"+text+" peak_alive="+std::to_string(peak)+" speed="+num(sp)+" first_life="+std::to_string(life)+
            " (36-frame maximum, oldest retires at two live) last_life="+std::to_string(final_life)+" frames="+std::to_string(last+1)+" drift="+num(drift));
    verdict(same(A().meter,0) && B().percent==0,"coronation_volley_miss_spends_meter","meter="+num(A().meter)+" rival_behind_took="+num(B().percent));
  }
  film=false;

  far_apart();
  {
    const glm::vec2 rival=B().p;
    const float rival_pct=B().percent;
    run(40,decree_in(0,0));
    int held=0,ready=orbs_ready(A());
    for (const auto& o:A().lim.orbs) held+=o.state==1;
    verdict(A().lim.crest.live && held==1 && ready==3 && shots_of(A(),-1)==0 && A().lim.charge==0 && glm::length(B().p-rival)<.001f && same(B().percent,rival_pct) && B().stun==0,
            "decree_changes_only_crest_and_one_orb","crest="+std::to_string(A().lim.crest.live)+" held_orbs="+std::to_string(held)+" ready="+std::to_string(ready)+
            " shots="+std::to_string(shots_of(A(),-1))+" rival_moved="+num(glm::length(B().p-rival)));
  }
  arrange(12.f,false);
  {
    int still_taunting=0;
    run(30,[](int t,Seat& in){in[0].taunt=t==0?2:0;if (t>=10 && t<20) {in[0].attack=t==10;in[0].special=t==12;in[0].jump=t==14;in[0].shield=t==16;in[0].grab=t==18;}},
        [&](int t){if (t>=10 && t<=25) still_taunting+=A().action==Action::Taunt;});
    pin(B(),{A().p.x+.6f*A().facing,0.f});
    B().facing=-A().facing;
    bool ended=false;
    run(30,[](int t,Seat& in){in[1].attack=t==0;},[&](int){if (A().percent>0 && A().action!=Action::Taunt) ended=true;});
    verdict(still_taunting==16 && ended,"taunt_cancels_only_by_hit","taunt_ticks_through_inputs="+std::to_string(still_taunting)+"/16 ended_by_hit="+std::to_string(ended));
  }
  far_apart();
  {
    run(20,tap);
    for (int i=0;i<200 && counting(A())==0;++i) run(1,nullptr);
    int slot=-1;
    for (int i=0;i<4;++i) if (A().lim.orbs[i].state==2 && A().lim.orbs[i].wait<A().lim.orbs[i].total) slot=i;
    const int w0=slot>=0?A().lim.orbs[slot].wait:-1;
    int taunting=0;
    run(40,[](int t,Seat& in){in[0].taunt=t==0?3:0;},[&](int){taunting+=A().action==Action::Taunt && A().variant==2;});
    const int w1=slot>=0?A().lim.orbs[slot].wait:-1;
    verdict(slot>=0 && taunting>=30 && between(float(w0-w1),39,40),"taunt_down_keeps_orb_timer","wait="+std::to_string(w0)+"->"+std::to_string(w1)+" taunt_ticks="+std::to_string(taunting));
  }

  {
    auto cue_set=[&](const std::function<void(int,Seat&)>& fire,int mode,bool super) {
      if (mode==2) far_apart(); else arrange(5.f,false);
      if (super) {A().meter=100;if (mode==2) {pin(B(),{A().p.x-3.f*A().facing,0.f});B().facing=A().facing;}}
      run(super?140:120,[&](int t,Seat& in){fire(t,in);in[1].shield=mode==1;});
      return std::array<bool,3>{heard("c_ladylimee_hit"),heard("c_ladylimee_guard"),heard("c_ladylimee_miss")};
    };
    std::string text;
    bool ok=true;
    const char* labels[]={"tap","partial","final_smash"};
    for (int s=0;s<3;++s) {
      const auto fire=s==0?tap:s==1?hold(20,0,0):std::function<void(int,Seat&)>(press_at(0,0,0,&Input::signature));
      const auto h=cue_set(fire,0,s==2),g=cue_set(fire,1,s==2),m=cue_set(fire,2,s==2);
      if (s<2) ok=ok && h[0] && !h[1] && !h[2] && g[1] && !g[0] && !g[2] && m[2] && !m[0] && !m[1];
      else ok=ok && h[0] && !h[1] && g[1] && !g[0] && m[2] && !m[0] && !m[1];
      text+=std::string(" ")+labels[s]+": hit="+std::to_string(h[0])+std::to_string(h[1])+std::to_string(h[2])+" guard="+std::to_string(g[0])+std::to_string(g[1])+std::to_string(g[2])+
            " miss="+std::to_string(m[0])+std::to_string(m[1])+std::to_string(m[2]);
    }
    verdict(ok,"hit_guard_miss_cues_distinct",text+" (flags are hit,guard,miss cues heard)");
  }
  arrange(5.f,false);
  {
    float low=B().shield_hp,start=B().shield_hp;
    run(80,[](int t,Seat& in){in[0].special=t==0;in[1].shield=true;},[&](int){low=std::min(low,B().shield_hp);});
    verdict(B().percent==0 && heard("c_ladylimee_guard") && low<start,"rival_shield_blocks_tap_bolt","rival_took="+num(B().percent)+" shield="+num(start)+"->"+num(low));
  }
  {
    auto drop=[&](bool behind,bool& bent)->float {
      arrange(6.f,false);
      bent=false;
      if (behind) {
        decree(0,0);
        if (!A().lim.crest.locked) return -1;
      }
      std::vector<glm::vec2> path;
      if (behind) {
        const auto kept=B().p;
        pin(B(),{edge-.3f,0.f});
        auto probe=state.fighters;
        (void)probe;
        run(70,hold(20,1,1),[&](int){const int k=first_shot(A(),2);if (k>=0) path.push_back(A().lim.shots[k].at);});
        arrange(6.f,false);
        decree(0,0);
        pin(B(),{A().p.x+1.2f*A().facing,0.f});
        (void)kept;
        glm::vec2 spot{};
        for (const auto& q:path) if ((q.x-B().p.x)*A().facing>=1.5f) {spot=q;break;}
        if (spot==glm::vec2(0.f)) return -1;
        A().lim.crest.at=spot;
        A().lim.crest.point=unit(glm::vec2(B().p.x,B().p.y+.9f)-spot);
      }
      float worst=0,prev=B().shield_hp;
      run(110,[&](int t,Seat& in){hold(20,behind?1:0,behind?1:0)(t,in);in[1].shield=true;},[&](int){
        worst=std::max(worst,prev-B().shield_hp);
        prev=B().shield_hp;
        for (const auto& s:A().lim.shots) bent|=s.live && s.bent;
      });
      return B().percent==0?worst:-1;
    };
    bool fb=false,bb=false;
    const float front=drop(false,fb),back=drop(true,bb);
    verdict(front>0 && back>0 && bb && near(front,back,.05f) && B().shield_hp>0,"crest_bend_into_shield_from_behind_standard_damage",
            "front_shield_drop="+num(front)+" behind_shield_drop="+num(back)+" bent="+std::to_string(bb)+" shield_left="+num(B().shield_hp)+" state_injected_crest_on_path=1");
  }
  {
    int used=-1;
    bool refl=false,dropped=false,kept_dir=false,bent=false;
    for (int k=0;k<=30 && !refl;++k) {
      arrange(3.f,false);
      bool seen_mine=false;
      int obj=-1;
      glm::vec2 v_in{};
      run(60,[&,k](int t,Seat& in){in[0].special=t==0;if (t==k) {in[1].special=true;in[1].x=-1;}},[&](int){
        seen_mine|=shots_of(A(),1)>0;
        if (obj<0) for (int i=0;i<int(state.objects.size());++i) if (state.objects[i].owner==1 && state.objects[i].v.x*A().facing<0 && seen_mine) {obj=i;v_in=state.objects[i].v;}
        if (obj>=0 && !refl) {
          refl=B().percent==0;
          dropped=shots_of(A(),1)==0;
          if (refl) {
            const int s=0;
            A().lim.orbs[s].state=1;
            auto& c=A().lim.crest;
            c={};
            c.at=state.objects[obj].p+unit(v_in)*1.f;
            c.point={0.f,1.f};
            c.live=c.locked=true;
            c.age=30;
            c.slot=s;
            c.port=own_port;
          }
        }
        if (refl && obj<int(state.objects.size())) {
          const auto& o=state.objects[obj];
          kept_dir=glm::dot(unit(o.v),unit(v_in))>.999f;
        }
        for (const auto& s:A().lim.shots) bent|=s.live && s.bent;
      });
      if (refl) used=k;
    }
    if (used<0) not_run("reflected_shot_belongs_to_reflector_no_bend","Mario's cape did not reflect a tap bolt for any press tick 0..30 (bolt not backed by an engine Object?)");
    else verdict(dropped && kept_dir && !bent && !heard("c_ladylimee_crest_bend"),"reflected_shot_belongs_to_reflector_no_bend",
                 "cape_press_tick="+std::to_string(used)+" dropped_from_shots="+std::to_string(dropped)+" direction_kept_through_crest="+std::to_string(kept_dir)+
                 " bend_cue="+std::to_string(heard("c_ladylimee_crest_bend"))+" state_injected_crest_on_reflected_path=1");
  }
  {
    far_apart();
    decree(0,0);
    const bool set=A().lim.crest.live;
    const float cx=A().lim.crest.at.x;
    state.rules.teams=true;
    B().team=A().team;
    pin(B(),{cx+.45f*A().facing,0.f});
    B().facing=-A().facing;
    run(40,[](int t,Seat& in){in[1].attack=t==2;});
    const bool kept=A().lim.crest.live;
    state.rules.teams=false;
    verdict(set && kept && !heard("c_ladylimee_crest_break"),"ally_hit_does_not_break_crest","crest_kept="+std::to_string(kept)+" rival_pinned_at_crest=1");
  }

  film=true;
  state.choices[1]=hero;
  arrange(8.f,false);
  {
    run(40,[](int t,Seat& in){in[0].special=in[1].special=t==0;in[0].y=in[1].y=t==0?-1:0;});
    const bool both=A().lim.crest.live && B().lim.crest.live && A().lim.crest.port!=B().lim.crest.port;
    run(40,tap);
    const int ra=orbs_ready(A()),rb=orbs_ready(B());
    verdict(both && ra==2 && rb==3,"two_ladylimee_own_orbs_and_crests","crests="+std::to_string(A().lim.crest.live)+std::to_string(B().lim.crest.live)+
            " ports="+std::to_string(A().lim.crest.port)+","+std::to_string(B().lim.crest.port)+" orbs="+std::to_string(ra)+","+std::to_string(rb));
  }
  arrange(8.f,false);
  {
    run(40,decree_in(0,1));
    const bool set=A().lim.crest.live && A().lim.crest.locked;
    bool rival_bent=false,own_bent=false;
    run(70,[](int t,Seat& in){in[1].special=t==0;},[&](int){for (const auto& s:B().lim.shots) rival_bent|=s.live && s.bent;});
    pin(B(),{edge-.3f,0.f});
    B().facing=-1;
    for (int i=0;i<120 && (A().lim.crest_wait>0 || A().action!=Action::Neutral || A().stun>0 || !A().grounded);++i) run(1,nullptr);
    if (!A().lim.crest.live) run(40,decree_in(0,1));
    run(70,tap,[&](int){for (const auto& s:A().lim.shots) own_bent|=s.live && s.bent;});
    verdict(set && !rival_bent && own_bent,"two_ladylimee_crest_bends_only_owner","crest="+std::to_string(set)+" other_ladylimee_bolt_bent="+std::to_string(rival_bent)+
            " owner_bolt_bent="+std::to_string(own_bent));
  }
  arrange(8.f,false);
  {
    decree(0,0);
    const bool set=A().lim.crest.live;
    const float cx=A().lim.crest.at.x;
    pin(B(),{cx+.45f*A().facing,0.f});
    B().facing=-A().facing;
    run(40,[](int t,Seat& in){in[1].attack=t==2;});
    verdict(set && !A().lim.crest.live && heard("c_ladylimee_crest_break"),"two_ladylimee_rival_breaks_crest","crest_left="+std::to_string(A().lim.crest.live)+
            " break_cue="+std::to_string(heard("c_ladylimee_crest_break"))+" rival_pinned_at_crest=1");
  }
  film=false;
  state.choices[1]=0;

  {
    auto play=[&](bool counter,bool& set,bool& broke,bool& bent)->float {
      arrange(12.f,false);
      pin(A(),{edge-1.f,0.f});
      A().facing=1;
      pin(B(),{-edge+1.f,0.f});
      run(40,decree_in(0,1));
      const auto c=A().lim.crest;
      set=c.live && c.locked && c.point.y>.99f;
      broke=false;
      if (counter) {
        run(30,[](int t,Seat& in){in[1].attack=t==0;},[&](int){if (B().action!=Action::Air || B().frame<1) {B().p={c.at.x+.5f,c.at.y-.6f};B().v={};B().grounded=false;}broke|=!A().lim.crest.live;});
        broke=!A().lim.crest.live;
      }
      const float before=B().percent;
      const glm::vec2 hover={c.at.x,c.at.y+2.6f};
      bent=false;
      run(70,tap,[&](int){B().p=hover;B().v={};B().grounded=false;for (const auto& s:A().lim.shots) bent|=s.live && s.bent;});
      return B().percent-before;
    };
    bool s1=false,b1=false,n1=false,s2=false,b2=false,n2=false;
    film=true;
    const float won=play(false,s1,b1,n1);
    const float lost=play(true,s2,b2,n2);
    film=false;
    verdict(s1 && n1 && same(won,4),"signature_play_bolt_curves_into_recovering_rival","crest_up_off_stage="+std::to_string(s1)+" bent="+std::to_string(n1)+" rival_took="+num(won)+
            " state_injected_rival_hold=1");
    verdict(s2 && b2 && !n2 && same(lost,0),"signature_play_countered_by_breaking_crest","crest_set="+std::to_string(s2)+" broken_first="+std::to_string(b2)+" bent="+std::to_string(n2)+
            " rival_took_from_bolt="+num(lost)+" state_injected_rival_hold=1");
  }
  {
    auto punish=[&](const std::string& key,float height,const std::function<void(int,Seat&)>& move,const std::function<bool()>& window) {
      int used=-1,frame=-1;
      for (int k=0;k<60 && used<0;++k) {
        arrange(12.f,false);
        pin(A(),{0.f,height});
        A().facing=1;
        if (height>0) A().grounded=false;
        pin(B(),{-.9f,0.f});
        B().facing=1;
        bool was=false,open=false;
        int hit=-1,f=-1;
        run(90,[&,k](int t,Seat& in){move(t,in);in[1].attack=t==k;},[&](int t){
          if (hit<0 && A().percent>0) {hit=t;open=was && B().percent==0;f=A().frame;}
          was=window();
        });
        if (open) {used=k;frame=f;}
      }
      verdict(used>=0,"whiff_punish_"+key,"rival_press_tick="+std::to_string(used)+" ladylimee_frame_when_hit="+std::to_string(frame));
    };
    punish("tap_bolt_recovery_22",0.f,tap,[&]{const auto& a=A();return a.action==Action::Special && a.variant==0 && a.frame>=16 && a.frame<38;});
    punish("side_smash_recovery_28",0.f,press_at(0,1,0,&Input::heavy),[&]{const auto& a=A();return a.action==Action::Heavy && a.variant==0 && a.frame>=20 && a.frame<48;});
    punish("grab_miss_recovery_23",0.f,press_at(0,0,0,&Input::grab),[&]{const auto& a=A();return a.action==Action::Grab && a.caught<0 && a.frame>=9 && a.frame<32;});
    punish("gem_drop_landing_18",.9f,press_at(0,0,-1,&Input::attack),[&]{const auto& a=A();return a.grounded && a.stun>0 && a.percent==0;});
  }

  {
    json duel_spec=record;
    duel_spec["versus"]["platform"]["data"]=dir+"/fixture/duel_runtime.json";
    const auto duel=PlatformFight::make(duel_spec);
    auto slot=[&](const std::string& id){int k=-1;if (duel) for (size_t i=0;i<duel->profiles.size();++i) if (duel->profiles[i].id==id) k=int(i);return k;};
    const int own=slot("c_ladylimee");
    if (duel) {
      for (size_t i=0;i<duel->arenas.size();++i) if (duel->arenas[i].id=="observatory") duel->arena=int(i);
      duel->rules=state.rules;
      for (const char* k:switch_ids) duel->flags[k]=true;
    }
    auto begin=[&](int foe)->bool{
      if (!duel || own<0 || foe<0) return false;
      auto& s=*duel;
      s.choices[0]=own;
      s.choices[1]=foe;
      s.start();
      s.screen=Screen::Match;
      s.countdown=0;
      if (s.fighters.size()<2) return false;
      for (auto& f:s.fighters) {f.v={};f.grounded=true;}
      return true;
    };
    {
      const int foe=slot("f38");
      int close=-1,hit=-1,made=0;
      if (begin(foe)) {
        auto& s=*duel;
        auto& a=s.fighters[0];
        auto& b=s.fighters[1];
        a.p={-4.f,0};b.p={4.f,0};a.facing=1;b.facing=-1;
        for (auto& o:a.lim.orbs) {o.state=2;o.wait=o.total=84;}
        for (int t=0;t<180 && hit<0;++t) {
          Seat in{};
          const float d=std::abs(b.p.x-a.p.x);
          in[1].x=d>.9f?(a.p.x<b.p.x?-1:1):0;
          in[1].attack=d<=1.1f && t%8==0;
          in[0].special=t%20==0;
          const auto was=alive(a);
          int empty=0;
          for (const auto& o:a.lim.orbs) empty+=o.state!=0;
          s.step(in);
          if (empty==4) made+=int(fresh_of(a,was,-1).size());
          if (close<0 && std::abs(b.p.x-a.p.x)<=1.f) close=t;
          if (a.percent>0) hit=t;
        }
      }
      verdict(close>=0 && close<=60 && hit>=0 && made==0,"fast_rival_f38_closes_8_and_hits_at_0_orbs",
              "closed_8_in="+std::to_string(close)+" hit_tick="+std::to_string(hit)+" shots_while_empty="+std::to_string(made)+" state_injected_orbs_empty=1");
    }
    {
      const int foe=slot("f14");
      float nearest=99,dealt=0;
      if (begin(foe)) {
        auto& s=*duel;
        auto& a=s.fighters[0];
        auto& b=s.fighters[1];
        a.p={-4.5f,0};b.p={3.5f,0};a.facing=1;b.facing=-1;
        for (int t=0;t<240;++t) {
          Seat in{};
          in[1].x=b.p.x>a.p.x+1.2f?-1:0;
          in[0].special=t%40==0 && t<160;
          s.step(in);
          nearest=std::min(nearest,std::abs(b.p.x-a.p.x));
        }
        dealt=b.percent;
      }
      verdict(dealt>=8 && nearest<=1.5f,"heavy_rival_f14_walks_through_tap_bolts","rival_took="+num(dealt)+" closest="+num(nearest));
    }
    {
      const int foe=slot("f04");
      bool set=false,broke=false;
      int total=-1,slot_held=-1;
      if (begin(foe)) {
        auto& s=*duel;
        auto& a=s.fighters[0];
        auto& b=s.fighters[1];
        a.p={-3.f,0};b.p={3.2f,0};a.facing=1;b.facing=-1;
        const auto din=decree_in(0,0);
        for (int t=0;t<40;++t) {Seat in{};din(t,in);s.step(in);}
        set=a.lim.crest.live && a.lim.crest.locked;
        slot_held=a.lim.crest.slot;
        for (int t=0;t<80 && !broke;++t) {
          Seat in{};
          in[1].special=t==0;
          s.step(in);
          broke=!a.lim.crest.live;
          if (broke && slot_held>=0) total=a.lim.orbs[slot_held].total;
        }
        if (broke && slot_held>=0 && total!=90) {Seat in{};s.step(in);total=a.lim.orbs[slot_held].total;}
      }
      verdict(set && broke && total==90,"ranged_rival_f04_projectile_breaks_crest","crest_set="+std::to_string(set)+" broken="+std::to_string(broke)+" orb_total="+std::to_string(total));
    }
  }

  {
    const char* kinds[]={"projectile","melee","mobility","guard","NO EFFECT"};
    for (int direction=0;direction<4;++direction) {
      const auto expected=state.profiles[hero].specials[direction];
      auto me=[&]()->Fighter&{return state.fighters[0];};
      auto setup=[&]{
        state.choices[0]=hero;
        state.choices[1]=0;
        state.start();
        state.screen=Screen::Match;
        state.countdown=0;
        Seat press{};
        press[0].special=true;
        if (direction==1) press[0].x=1;
        if (direction==2) press[0].y=1;
        if (direction==3) press[0].y=-1;
        state.step(press);
        auto& foe=state.fighters[1];
        foe.p=me().p+glm::vec2(me().facing*std::clamp(expected.reach*.7f,.6f,1.4f),0.f);
        foe.v={};
        foe.facing=-me().facing;
      };
      setup();
      const bool timing_ok=me().action==Action::Special && me().variant==direction && me().move.start==expected.start && me().move.active==expected.active &&
                           me().move.total==expected.total;
      const int window_end=expected.start+std::max(expected.active,1)+1;
      const glm::vec2 home=me().p;
      int spawn_at=-1,hit_at=-1,move_at=-1;
      bool foreign=false,backward=false;
      for (int t=0;t<expected.total+120 && me().action==Action::Special && me().variant==direction;++t) {
        const int frame=me().frame;
        const auto count=state.objects.size();
        state.step({});
        const auto& f=me();
        const int at_frame=f.action==Action::Special?f.frame:frame+1;
        const auto& foe=state.fighters[1];
        if (state.objects.size()>count) {
          if (spawn_at<0) spawn_at=at_frame;
          for (size_t k=count;k<state.objects.size();++k) {foreign=foreign || state.objects[k].owner!=0;backward=backward || state.objects[k].v.x*f.facing<-.1f;}
        }
        if (hit_at<0 && (foe.percent>0 || foe.stun>0 || glm::length(foe.launch)>0)) hit_at=at_frame;
        if (move_at<0 && (glm::length(f.v)>1.f || glm::length(f.p-home)>.25f)) move_at=at_frame;
      }
      int type=spawn_at>=0?0:hit_at>=0?1:move_at>=0?2:4;
      bool effect=false;
      if (type==0) effect=!foreign && !backward && spawn_at>=expected.start && spawn_at<=window_end;
      if (type==1) effect=hit_at>=expected.start && hit_at<=window_end;
      if (type==2) effect=move_at>=expected.start-1 && move_at<=expected.total+1;
      std::string probe;
      if (type==4) {
        setup();
        const int probe_frame=expected.start+std::max(expected.active,1)/2;
        for (int t=0;t<expected.total+120 && me().action==Action::Special && me().frame<probe_frame;++t) state.step({});
        const bool inside=me().action==Action::Special && me().variant==direction && me().frame>=expected.start;
        const float taken=me().percent;
        auto& foe=state.fighters[1];
        foe.p=me().p+glm::vec2(me().facing*.6f,0.f);
        foe.v={};
        foe.facing=-me().facing;
        Seat jab{};
        jab[1].attack=true;
        state.step(jab);
        for (int t=0;t<20;++t) state.step({});
        const bool guarded=inside && me().percent==taken;
        if (guarded) {type=3;effect=true;}
        probe=" guard_probe=rival_jab inside="+std::to_string(inside)+" took="+num(me().percent-taken);
      }
      int explicit_result=-1;
      std::string note;
      if (direction==3) {
        setup();
        auto& f=me();
        explicit_result=0;
        if (f.action==Action::Special && f.variant==3 && !f.lim.crest.live && !f.lim.crest_wait && orbs_ready(f)==4) {
          const glm::vec2 base=f.p;
          const int face=f.facing;
          int tell=-1,tell_frame=-1,lock_frame=-1,stop=-1,last=-1,gone=-1,back=-1,slot=-1,fade_total=-1;
          bool ok=true,quiet=true;
          PlatformFight::LimCrest c0{};
          for (int t=0;t<380;++t) {
            const auto count=state.objects.size();
            state.step({});
            const auto& g=me();
            const auto& c=g.lim.crest;
            const auto& foe=state.fighters[1];
            for (size_t k=count;k<state.objects.size();++k) quiet=quiet && state.objects[k].impact.damage==0;
            quiet=quiet && !(foe.percent>0 || foe.stun>0 || glm::length(foe.launch)>0);
            if (g.action==Action::Special && g.variant==3) last=g.frame;
            else if (stop<0) stop=last+1;
            if (tell<0 && c.live) {
              tell=t;tell_frame=g.frame;c0=c;slot=c.slot;
              ok=ok && c.age==0 && !c.locked && near(c.at.x-base.x,3.2f*face,.05f) && between(c.at.y-base.y,chest_lo,chest_hi) && near(c.point.x,float(face),.01f) &&
                 near(c.point.y,0,.01f) && c.surface==-1 && slot>=0 && slot<4 && g.lim.orbs[slot].state==1 && orbs_ready(g)==3;
            }
            if (tell>=0 && gone<0) {
              if (!c.live) {gone=t;if (slot>=0 && slot<4) fade_total=g.lim.orbs[slot].total;}
              else {
                ok=ok && c.slot==slot && glm::length(c.at-c0.at)<.001f;
                if (lock_frame<0 && c.locked) lock_frame=g.frame;
              }
            }
            if (gone>=0 && back<0 && slot>=0 && slot<4 && g.lim.orbs[slot].state==0) back=t;
          }
          note="tell f"+std::to_string(tell_frame)+" lock f"+std::to_string(lock_frame)+" free "+std::to_string(stop)+" life "+std::to_string(gone-tell)+
               " fade_total "+std::to_string(fade_total)+" back "+std::to_string(back-gone)+" quiet "+std::to_string(quiet);
          explicit_result=ok && quiet && between(float(tell_frame),14,15) && between(float(lock_frame),26,27) && between(float(stop),36,37) && between(float(gone-tell),299,301) &&
                          fade_total==30 && between(float(back-gone),29,31)?1:0;
        }
      }
      const bool effect_final=explicit_result>=0?explicit_result==1:effect;
      verdict(timing_ok && effect_final && (explicit_result>=0 || type!=4),"generic_special_"+std::to_string(direction),
              "SPECIAL c_ladylimee "+std::to_string(direction)+" type="+kinds[type]+" timing="+std::to_string(timing_ok)+" start="+std::to_string(expected.start)+
              " active="+std::to_string(expected.active)+" total="+std::to_string(expected.total)+" spawn="+std::to_string(spawn_at)+" hit="+std::to_string(hit_at)+
              " move="+std::to_string(move_at)+probe+(explicit_result>=0?" explicit_equivalent=state_lim_3 result="+std::to_string(explicit_result)+" "+note:std::string()));
    }
    state.choices[0]=hero;
    state.choices[1]=0;
  }

  {
    const auto kept_flags=state.flags;
    auto only_off=[&](const char* key){state.flags=kept_flags;state.flags[key]=false;};
    verdict(state.on("fighter_orb_supply") && passed("court_spend_at_release") && passed("court_refill_84_one_at_a_time") && passed("court_empty_cue_no_shot"),
            "switch_on_fighter_orb_supply","court_spend_at_release, court_refill_84_one_at_a_time and court_empty_cue_no_shot passed with the record switch on");
    verdict(state.on("fighter_redirect_marker") && passed("crest_tell_frame_14") && passed("bend_tap_along_point_same_speed"),
            "switch_on_fighter_redirect_marker","crest_tell_frame_14 and bend_tap_along_point_same_speed passed with the record switch on");
    verdict(state.on("fighter_aimed_charge") && passed("aim_eight_directions") && passed("partial_bolt_r20") && passed("full_bolt_auto_release_48"),
            "switch_on_fighter_aimed_charge","aim_eight_directions, partial_bolt_r20 and full_bolt_auto_release_48 passed with the record switch on");
    verdict(state.on("fighter_bank_shot") && passed("bank_shot_once_at_85"),"switch_on_fighter_bank_shot","bank_shot_once_at_85 passed with the record switch on");
    verdict(state.on("fighter_recall") && passed("recall_returns_orbs_hits_2") && passed("recall_cancels_crest_42_lag_orb_30_after"),"switch_on_fighter_recall",
            "recall_returns_orbs_hits_2 and recall_cancels_crest_42_lag_orb_30_after passed with the record switch on");

    only_off("fighter_orb_supply");
    {
      far_apart();
      const int bolts=count_born(50,tap,-1);
      far_apart();
      const int lobs=count_born(60,lob,-1);
      far_apart();
      decree(0,0);
      const bool crest=A().lim.crest.live;
      arrange(.8f,false);
      run(40,press_at(0,1,0,&Input::attack));
      const float dealt=B().percent;
      const bool dependants=!state.on("fighter_redirect_marker") && !state.on("fighter_recall") && !state.on("fighter_aimed_charge") && !state.on("fighter_bank_shot");
      verdict(bolts==0 && lobs==0 && !crest && dependants && (same(dealt,6) || same(dealt,8)),"switch_off_fighter_orb_supply",
              "bolts="+std::to_string(bolts)+" lobs="+std::to_string(lobs)+" crest="+std::to_string(crest)+" dependants_off="+std::to_string(dependants)+" side_tilt_dealt="+num(dealt));
    }
    only_off("fighter_redirect_marker");
    {
      far_apart();
      decree(0,0);
      const bool crest=A().lim.crest.live;
      far_apart();
      const int bolts=count_born(50,tap,1);
      verdict(!crest && bolts==1 && state.on("fighter_orb_supply"),"switch_off_fighter_redirect_marker","crest="+std::to_string(crest)+" tap_bolts="+std::to_string(bolts));
    }
    only_off("fighter_aimed_charge");
    {
      far_apart();
      int peak=0;
      auto was=alive(A());
      int charged_n=0;
      run(120,hold(0,1,1),[&](int){peak=std::max(peak,A().lim.charge);charged_n+=int(fresh_of(A(),was,2).size()+fresh_of(A(),was,3).size());was=alive(A());});
      verdict(peak==0 && charged_n==0,"switch_off_fighter_aimed_charge","max_charge="+std::to_string(peak)+" charged_bolts="+std::to_string(charged_n));
    }
    only_off("fighter_bank_shot");
    {
      far_apart();
      int k=-1,bounces=0;
      run(100,hold(20,1,-1),[&](int){if (k<0) k=first_shot(A(),2);if (k>=0 && A().lim.shots[k].live) bounces=std::max(bounces,A().lim.shots[k].bounces);});
      verdict(k>=0 && bounces==0,"switch_off_fighter_bank_shot","shot="+std::to_string(k>=0)+" bounces="+std::to_string(bounces));
    }
    only_off("fighter_recall");
    {
      far_apart();
      int recall_shots=0,recall_peak=0;
      bool lob_kept=false;
      auto was=alive(A());
      run(80,[](int t,Seat& in){in[0].special=t==0 || (t>=46 && t<61);in[0].x=t==0?1:0;in[0].y=t>=46 && t<61?-1:0;},[&](int t){
        recall_shots+=int(fresh_of(A(),was,5).size());
        was=alive(A());
        recall_peak=std::max(recall_peak,A().lim.recall);
        if (t==62) lob_kept=shots_of(A(),4)>0;
      });
      verdict(recall_shots==0 && recall_peak==0 && lob_kept && state.on("fighter_orb_supply"),"switch_off_fighter_recall",
              "recall_orbs="+std::to_string(recall_shots)+" recall="+std::to_string(recall_peak)+" lob_still_out="+std::to_string(lob_kept));
    }
    state.flags=kept_flags;
  }

  arrange(9.f,false);
  run(30,nullptr);
  for (int i=0;i<80 && std::abs(std::fmod(state.ticks*.02f,glm::half_pi<float>())-.67f)>.011f;++i) run(1,nullptr);
  {
    auto& a=A();
    const bool still=a.action==Action::Neutral && a.grounded && a.stock>0;
    state.camera={a.p.x,1.78f};
    state.view_width=4.2f;
    const bool idle=shot("idle");
    state.camera={a.p.x,a.p.y+1.6f};
    state.view_width=3.6f;
    const bool angled=shot("inspection",false,true);
    const bool front=shot("closeup",false,false,true);
    a.facing=-a.facing;
    run(2,nullptr);
    state.camera={a.p.x,a.p.y+1.6f};
    state.view_width=3.6f;
    const bool second=shot("second_angle",false,false,true);
    if (front) sheet_rows<<"idle 0 0 0 0 0\n"<<std::flush;
    verdict(still && idle && angled && front && second,"native_idle_inspection_closeup_second_angle",
            "idle="+std::to_string(idle)+" inspection="+std::to_string(angled)+" closeup="+std::to_string(front)+" second_angle="+std::to_string(second)+" action="+std::to_string(int(a.action)));
  }

  far_apart();
  {
    decree(0,0);
    run(20,tap);
    const bool set=A().lim.crest.live && shots_of(A(),1)>0;
    B().stock=1;
    int ended=-1;
    run(240,nullptr,[&](int t){if (ended<0 && state.screen!=Screen::Match) ended=t;if (ended<0) {B().p={0,-60.f};B().v={};B().grounded=false;}});
    std::string left;
    bool clean=true;
    for (size_t i=0;i<state.fighters.size();++i) if (!lim_clear(state.fighters[i])) {clean=false;left+=" seat"+std::to_string(i);}
    verdict(set && state.screen==Screen::Results && clean,"match_end_clears_ladylimee_state","set_before="+std::to_string(set)+" ended_tick="+std::to_string(ended)+
            " screen="+std::to_string(int(state.screen))+(left.empty()?"":" not_clear:"+left)+" state_injected_last_stock=1");
  }

  {
    std::ofstream video_rows(dir+"/video_segments.tsv");
    auto in_view=[&](glm::vec2 q){return std::abs(q.x-state.camera.x)<=.45f*state.view_width-.3f && std::abs(q.y-state.camera.y+.8f)<=.3375f*state.view_width-.3f;};
    auto her_seen=[&]{const auto& a=A();return in_view(a.p+glm::vec2(0,state.profiles[a.profile].height-.1f)) && a.p.y>=state.camera.y-.8f-.135f*state.view_width-.05f &&
                                                std::abs(a.p.x-state.camera.x)<=.45f*state.view_width-.3f;};
    glm::vec3 eye{};
    bool eye_set=false;
    auto follow=[&](bool rival){eye_set=false;cam=[&,rival]{
      const auto& a=A();
      const auto& b=B();
      const glm::vec2 chest=a.p+glm::vec2(0,1.04f);
      float left=a.p.x-.8f,right=a.p.x+.8f,low=a.p.y,high=a.p.y+state.profiles[a.profile].height;
      auto add=[&](glm::vec2 q,float r){left=std::min(left,q.x-r);right=std::max(right,q.x+r);low=std::min(low,q.y-r);high=std::max(high,q.y+r);};
      if (rival) {add(b.p,.6f);add({b.p.x,b.p.y+state.profiles[b.profile].height},.2f);}
      if (a.lim.crest.live) {add(a.lim.crest.at,1.4f);add(a.lim.crest.at+a.lim.crest.point*5.8f,.3f);}
      for (const auto& s:a.lim.shots) if (s.live && glm::length(s.at-chest)<6.5f) add(s.at,.6f);
      const float vw=std::clamp(std::max({right-left+1.6f,(high-low+1.2f)/.675f,(high-a.p.y+.5f)/.4725f}),6.2f,12.f);
      const glm::vec3 want{(left+right)*.5f,std::min((low+high)*.5f,a.p.y+.135f*vw-.15f)+.8f,vw};
      eye=eye_set?glm::mix(eye,want,.2f):want;
      eye_set=true;
      state.camera={eye.x,eye.y};
      state.view_width=eye.z;
    };};
    auto segment=[&](const std::string& key,const std::string& label,int first,int frames_ok,const std::string& name,bool ok,const std::string& detail) {
      const int last=filmed-1;
      const bool made=last>first;
      if (made) {video_rows<<key<<"\t"<<first<<"\t"<<last<<"\t"<<label<<"\n"<<std::flush;segs.push_back(json{{"key",key},{"first",first},{"last",last},{"label",label}});}
      verdict(ok && made,name,detail+" frames="+std::to_string(first)+".."+std::to_string(last)+" in_frame="+std::to_string(frames_ok)+" normal_zoom=6.2..12 file=video_segments.tsv");
    };
    film=true;
    {
      far_apart();
      follow(false);
      const int first=filmed;
      int peak=0,aim=-1,kind=-1,k=-1,both=0,seen_at=filmed;
      glm::vec2 dir{};
      run(130,hold(55,1,1),[&](int){
        peak=std::max(peak,A().lim.charge);
        if (k<0) {k=first_shot(A(),-1);if (k>=0) {kind=A().lim.shots[k].kind;dir=unit(A().lim.shots[k].v);aim=A().lim.aim;}}
        if (filmed!=seen_at) {seen_at=filmed;both+=k>=0 && A().lim.shots[k].live && her_seen() && in_view(A().lim.shots[k].at);}
      });
      cam=nullptr;
      const glm::vec2 want=glm::vec2(.7071f*A().facing,.7071f);
      segment("held_bolt_aimed_full","Neutral special: Lime Bolt held, aimed up-forward, full charge (hold right click + W D)",first,both,"video_held_bolt_aimed_full",
              peak>=40 && heard("c_ladylimee_charge_full") && aim==1 && kind==3 && glm::length(dir-want)<.02f && heard("c_ladylimee_bolt_charged") && both>=15,
              "max_charge="+std::to_string(peak)+" aim="+std::to_string(aim)+" kind="+std::to_string(kind)+" v="+num(dir.x)+","+num(dir.y)+" full_cue="+std::to_string(heard("c_ladylimee_charge_full")));
    }
    {
      arrange(12.f,false);
      pin(B(),{edge-.3f,0.f});
      follow(false);
      const int first=filmed;
      int out_before=-1,recall_shots=0,returning=0,seen_at=filmed;
      bool restored=false;
      std::array<int,12> kinds{};
      run(150,[&](int t,Seat& in){
        in[0].special=t==0 || t==44 || (t>=84 && t<99);
        in[0].x=t==0?1:0;
        in[0].y=t>=84 && t<99?-1:0;
      },[&](int t){
        if (t==83) out_before=4-orbs_ready(A());
        int live=0,shown=0;
        for (int k=0;k<12;++k) {
          const auto& q=A().lim.shots[k];
          const int now=q.live?q.kind:0;
          if (now==5) {++live;shown+=in_view(q.at);}
          if (now==5 && kinds[k]!=5) ++recall_shots;
          kinds[k]=now;
        }
        if (t>95 && orbs_ready(A())==4) restored=true;
        if (filmed!=seen_at) {seen_at=filmed;returning+=live>0 && shown==live && her_seen();}
      });
      cam=nullptr;
      segment("recall_orbs_return","Down special: Recall (hold S + right click 15 frames): Court Lob and Lime Bolt orbs fly back",first,returning,"video_recall_orbs_return",
              out_before==2 && recall_shots==2 && restored && heard("c_ladylimee_recall") && returning>=4,
              "orbs_out_before="+std::to_string(out_before)+" recall_orbs="+std::to_string(recall_shots)+" supply_restored="+std::to_string(restored));
    }
    {
      arrange(12.f,false);
      const auto& pr=state.profiles[B().profile];
      const glm::vec2 crest_at=A().p+glm::vec2(3.2f*A().facing,1.04f);
      const glm::vec2 hover={crest_at.x+2.2f*A().facing,crest_at.y+2.2f-pr.height*.45f};
      pin(B(),hover);
      B().facing=-A().facing;
      follow(true);
      const int first=filmed;
      std::vector<glm::vec2> points;
      bool placed=false,locked=false,bent=false;
      glm::vec2 locked_point{};
      int frames=0,shown=0,seen_at=filmed;
      const float before=B().percent;
      run(115,[&](int t,Seat& in){
        B().p=hover;B().v={};B().grounded=false;
        in[0].special=t==0 || t==40;
        in[0].y=t==0?-1:0;
        if (t>=13 && t<=16) {in[0].x=1;in[0].y=-1;}
        if (t>=17 && t<=20) {in[0].x=1;in[0].y=0;}
        if (t>=21 && t<=24) {in[0].x=1;in[0].y=1;}
      },[&](int){
        const auto& c=A().lim.crest;
        placed|=c.live;
        if (c.live && !c.locked && (points.empty() || glm::length(points.back()-c.point)>.01f)) points.push_back(c.point);
        if (c.live && c.locked && !locked) {locked=true;locked_point=c.point;}
        for (const auto& s:A().lim.shots) bent|=s.live && s.bent;
        if (filmed!=seen_at) {
          seen_at=filmed;
          ++frames;
          bool all=her_seen() && in_view(B().p+glm::vec2(0,pr.height*.5f)) && (!c.live || in_view(c.at));
          for (const auto& s:A().lim.shots) if (s.live) all=all && in_view(s.at);
          shown+=all;
        }
      });
      cam=nullptr;
      const float won=B().percent-before;
      segment("crest_play_continuous","Crest play, one shot: plant, steer the point (dots follow), lock, bolt bends into the rival",first,shown,"video_crest_play_continuous",
              placed && points.size()>=3 && locked && glm::length(locked_point-glm::vec2(.7071f*A().facing,.7071f))<.02f && bent && same(won,4) && frames>0 && shown*10>=frames*9,
              "steered_points="+std::to_string(points.size())+" locked_point="+num(locked_point.x)+","+num(locked_point.y)+" bent="+std::to_string(bent)+" rival_took="+num(won)+
              " frames_all_in_view="+std::to_string(shown)+"/"+std::to_string(frames)+" state_injected_rival_hold=1");
    }
    film=false;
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
  int places=0,bends=0,recalls=0,match_frames=0,match_ticks=0;
  bool had_crest=false,had_recall=false;
  std::array<bool,12> had_bent{};
  for (int j=0;j<40000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen!=Screen::Match || state.fighters.empty()) continue;
    ++match_ticks;
    const auto& f=state.fighters[0];
    places+=f.lim.crest.live && !had_crest;
    had_crest=f.lim.crest.live;
    for (int i=0;i<12;++i) {const bool b=f.lim.shots[i].live && f.lim.shots[i].bent;bends+=b && !had_bent[i];had_bent[i]=b;}
    const bool rc=f.lim.recall>0 || shots_of(f,5)>0;
    recalls+=rc && !had_recall;
    had_recall=rc;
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
    bool clean=true;
    for (size_t i=0;i<state.fighters.size();++i) if (!lim_clear(state.fighters[i])) {clean=false;left+=" seat"+std::to_string(i);}
    verdict(ended && clean,"cpu_match_end_ladylimee_state_clear","ended="+std::to_string(ended)+(left.empty()?"":" not_clear:"+left));
  }
  verdict(places>0 && bends>0 && recalls>0,"cpu_match_places_bends_recalls","crest_placements="+std::to_string(places)+" bends="+std::to_string(bends)+" recalls="+std::to_string(recalls)+
          " input=State::bot only, no injected state");
  match=json{{"ticks",state.ticks},{"winner",state.winner},{"losses",state.losses.size()},{"crest_placements",places},{"bends",bends},{"recalls",recalls},{"frames",match_frames}};
  {
    std::string missing;
    for (const char* c:cue_ids) if (!ever.count(c)) missing+=std::string(" ")+c;
    verdict(missing.empty(),"events_have_all_ladylimee_cues",missing.empty()?"20/20 c_ladylimee_* cues in events.tsv":"never heard:"+missing);
  }
  film=false;
  {
    auto all_fresh=[&]{return std::all_of(state.fighters.begin(),state.fighters.end(),[&](const Fighter& f){return lim_fresh(f);});};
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
      return e.profile>=0 && e.profile<int(state.profiles.size()) && state.profiles[e.profile].id=="c_ladylimee";});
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
    std::string off;
    for (const char* k:switch_ids) if (!state.on(k)) off+=std::string(" ")+k;
    const bool player_fresh=live && lim_fresh(A());
    const bool cpu_fresh=live && lim_fresh(B());
    const bool player_shot=live && shot("select_player_match");
    verdict(live && id_of(0)=="c_ladylimee" && off.empty() && player_fresh && player_shot,"select_player_by_id_starts_match",
            "tile="+std::to_string(tile)+" page="+std::to_string(1+std::max(tile,0)/90)+" title="+std::to_string(titled)+" roster="+std::to_string(roster_open)+
            " human_pick="+std::to_string(human_pick)+" seat0="+id_of(0)+" switches_off="+(off.empty()?std::string("none"):off)+" fresh_state="+std::to_string(player_fresh)+
            " shot="+std::to_string(player_shot));
    int acted=0,seat1_shots=0;
    float moved=0;
    if (live) {
      const float from=B().p.x;
      auto was=alive(B());
      for (int i=0;i<600 && state.screen==Screen::Match;++i) {
        tick();
        const auto& b=state.fighters[1];
        acted+=b.action!=Action::Neutral;
        moved=std::max(moved,std::abs(b.p.x-from));
        seat1_shots+=int(fresh_of(b,was,-1).size());
        was=alive(b);
      }
    }
    verdict(live && cpu_pick && id_of(1)=="c_ladylimee" && cpu_fresh && acted>0 && moved>.5f,"select_cpu_by_id_acts",
            "cpu_seat="+std::to_string(cpu_seat)+" cpu_pick="+std::to_string(cpu_pick)+" seat1="+id_of(1)+" level="+std::to_string(state.levels[1])+
            " fresh_state="+std::to_string(cpu_fresh)+" action_ticks="+std::to_string(acted)+" moved="+num(moved)+" shots="+std::to_string(seat1_shots)+" ticks=600 bot_input=State::bot(1)");
    bool scene=false,paused=false,quit=false,clean_after=false,again=false,clean_next=false,placed_next=false;
    int focus=-1;
    std::string left_after,left_next,scene_detail;
    auto all_clear=[&](std::string& left){bool ok=true;for (size_t i=0;i<state.fighters.size();++i) if (!lim_clear(state.fighters[i])) {ok=false;left+=" seat"+std::to_string(i);}return ok;};
    if (live && state.screen==Screen::Match) {
      run(60,nullptr);
      pin(A(),{-3.f,0.f});
      A().facing=1;
      pin(B(),{4.5f,0.f});
      run(20,nullptr);
      for (int i=0;i<120 && (A().action!=Action::Neutral || A().stun>0 || !A().grounded || A().lim.crest_wait>0);++i) run(1,nullptr);
      decree(0,0);
      run(16,tap);
      scene=state.screen==Screen::Match && A().lim.crest.live && shots_of(A(),1)>0 && orbs_ready(A())<4;
      scene_detail=" crest_live="+std::to_string(A().lim.crest.live)+" bolts="+std::to_string(shots_of(A(),1))+" orbs="+std::to_string(orbs_ready(A()))+
                   " action="+std::to_string(int(A().action))+" screen="+std::to_string(int(state.screen));
      PlatformFight::escape(game);
      paused=state.screen==Screen::Paused;
      for (int i=0;i<4 && paused;++i) press(SDL_SCANCODE_DOWN);
      focus=state.selected;
      if (paused) press(SDL_SCANCODE_RETURN);
      quit=state.screen==Screen::Title;
      clean_after=quit && all_clear(left_after);
      again=quit && to_roster();
      const bool next_live=again && state.choices[0]==want && state.choices[1]==want && to_match();
      clean_next=next_live && all_clear(left_next) && all_fresh();
      if (next_live) {decree(0,0);placed_next=A().lim.crest.live && orbs_ready(A())==3;}
    }
    verdict(scene && paused && focus==4 && quit && clean_after && again && clean_next && placed_next,"pause_exit_clears_ladylimee_state",
            "before_exit: crest="+std::to_string(scene)+scene_detail+" exit: paused="+std::to_string(paused)+" focus="+std::to_string(focus)+" title="+std::to_string(quit)+
            " after_exit: clear="+std::to_string(clean_after)+(left_after.empty()?"":" not_clear:"+left_after)+" next_match: menu="+std::to_string(again)+
            " clear="+std::to_string(clean_next)+(left_next.empty()?"":" not_clear:"+left_next)+" fresh_crest="+std::to_string(placed_next)+
            " route=pause menu Down x4 + Return on Quit to title");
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
    verdict(saved&&contact==18&&std::abs(B().percent-10)<.01f,"rear_sweep","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }
  return finish();
}
