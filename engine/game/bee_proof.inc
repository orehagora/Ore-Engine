if (fixture=="bee_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using Fighter=PlatformFight::Fighter;
  using Seat=std::array<Input,8>;
  const char* move_keys[]={"jab","dash_attack","tilt_up","tilt_forward","tilt_down","aerial_neutral","aerial_up","aerial_back","aerial_forward",
    "aerial_down","heavy_forward","heavy_up","heavy_down","taunt_up","taunt_side","taunt_down","special_up","special_neutral","special_side",
    "special_down","grab","throw_up","throw_forward","throw_back","throw_down","signature","pummel"};
  const std::string staged_root="res://work/custom-fighters/cosmic_bee/staged/";
  const std::string game_dir=staged_root+"game/";
  std::ofstream plog(dir+"/proof.log"),ptsv(dir+"/events.tsv"),video_rows(dir+"/video_segments.tsv"),sheet_rows(dir+"/capture_frames.tsv");
  if (!plog || !ptsv || !video_rows) return std::puts("FAIL c_cosmic_bee proof could not open proof.log"),2;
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
    const std::string line=std::string(ok?"PASS":"FAIL")+" c_cosmic_bee "+name+" "+detail;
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
    const json out={{"id","c_cosmic_bee"},{"pass",pass},{"failed",failed},{"checks",verdicts},{"captures",caps},{"capture_count",have},
      {"frames",filmed},{"frame_pattern","frames/frame_%05d.png"},{"fps",30},{"fixture",dir+"/fixture"},{"preview_dir",game_dir},
      {"match",match},{"video_segments",segs}};
    std::ofstream(dir+"/results.json")<<out.dump(2);
    const std::string line=std::string(pass?"PASS":"FAIL")+" c_cosmic_bee proof checks="+std::to_string(verdicts.size())+" failed="+std::to_string(failed.size())+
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
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="c_cosmic_bee") hero=int(i);
  const auto entry=read_json(res_path(staged_root+"roster_entry.json"));
  verdict(hero>=0&&state.profiles[hero].bee&&state.on("pin_thread"),"staged_profile",std::to_string(hero));
  if(hero<0)return finish();
  state.profiles[hero].preview_dir=game_dir;
  const std::string card_id="../../../../../work/custom-fighters/cosmic_bee/staged/card";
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
    state.view_width=5.1f;
    state.camera={a.p.x+std::clamp((hi+lo)*.5f-a.p.x,- .75f,.75f),a.p.y+1.1f};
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
  auto press_at=[](int when,int x,int y,bool Input::*button){return [=](int t,Seat& in){if (t==when) {in[0].*button=true;in[0].x=x;in[0].y=y;}};};
  auto segment=[&](const std::string& key,int first,const std::string& label) {
    if (filmed-1<=first) return;
    video_rows<<key<<"\t"<<first<<"\t"<<filmed-1<<"\t"<<label<<"\n"<<std::flush;
    segs.push_back(json{{"key",key},{"first",first},{"last",filmed-1},{"label",label}});
  };
  auto capture_views=[&]() {
    arrange(9.f,false);
    run(30,nullptr);
    {
      auto& a=A();
      state.camera={a.p.x,a.p.y+1.53f};
      state.view_width=3.15f;
      verdict(a.action==Action::Neutral && shot("idle",false,false,true),"native_idle","neutral");
      state.view_width*=.94f;
    const bool front=shot("closeup",false,false,true);
      a.facing=-a.facing;
      run(2,nullptr);
      state.camera={a.p.x,a.p.y+1.53f};
      state.view_width=3.15f;
      const bool second=shot("second_angle",false,true,true);
      verdict(front && second,"native_closeup_second_angle","opposite facings");
    }
    {
      arrange(6.0f,false);
      run(1,nullptr);
      run(26,[](int t,Seat& in){in[0].special=t<22;});
      state.camera={A().p.x+(A().kei.orb.x-A().p.x)*.5f,A().p.y+1.53f};
      state.view_width=4.8f;
      verdict(A().kei.has_orb && shot("gimmick",false,false,true),"native_gimmick","A().kei.has_orb");
    }
  };
  if (std::filesystem::path(dir).filename()=="views-only") {
    capture_views();
    state.sound={};
    return failed.empty()?0:1;
  }
  film=true;
  const int order[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,26,21,22,23,24,25};
  const int xs[]={0,1,0,1,0,0,0,-1,1,0,1,0,0,0,0,0,0,0,1,0,0,0,1,-1,0,0,0};
  const int ys[]={0,0,1,0,-1,0,1,0,0,-1,0,1,-1,0,0,0,1,0,0,-1,0,1,0,0,-1,0,0};
  const int variants[]={2,0,1,0,2,0,3,2,1,4,0,1,2,1,0,2,2,0,1,3,0,2,0,1,3,0,0};
  const float gaps[]={.68f,2.2f,.45f,1.2f,1.13f,.8f,.25f,-1.12f,1.1f,.25f,1.36f,.4f,1.33f,4,4,4,.5f,2,2.4f,4,.62f,.62f,.62f,.62f,.62f,.5f,.62f};
  for(int k:order){
    std::string key=move_keys[k];
    arrange(gaps[k],k>=5&&k<=9);
    run(1,nullptr);
    if(k==1)A().v.x=state.profiles[hero].run;
    if(k==6)B().p.y=A().p.y+.65f;
    if(k==9){A().p.y=1.42f;A().v.y=1;B().p.y=0;B().grounded=true;B().v={};}
    if(k==25)A().meter=100;
    if(k==18)run(55,[](int t,Seat& in){in[0].special=t<27;});
    int first=filmed,chain=0,peak=0;
    bool captured=false,effect=false;
    Action act=k==0?Action::Jab:k==1?Action::Dash:k<5?Action::Tilt:k<10?Action::Air:k<13?Action::Heavy:k<16?Action::Taunt:k<20?Action::Special:k==20||k==26?Action::Grab:k==25?Action::Signature:Action::Throw;
    run(k==25?125:k==20?32:k==26?44:k==0?96:k>=21?84:k>=13&&k<=15?64:k==19?72:68,[&](int t,Seat& in){
      auto& u=in[0];
      if(!t){
        if(k<20){u.x=xs[k];u.y=ys[k];}
        if(k<10)u.attack=true;
        else if(k<13)u.heavy=true;
        else if(k<16)u.taunt=variants[k]+1;
        else if(k<20)u.special=true;
        else if(k==25)u.signature=true;
        else u.grab=true;
      }
      if(!k&&t%6==0&&!(chain&4))u.attack=true;
      if(k==17&&t<22)u.special=true;
      if(k==19&&t<40)u.special=true;
      if(t==20&&k>=21&&k<=24){u.x=xs[k];u.y=ys[k];}
      if(k==26&&t==20)u.attack=true;
    },[&](int t){
      const auto& a=A();
      if(!k&&a.action==Action::Jab)chain|=1<<std::clamp(a.variant,0,2);
      if(a.action!=act||(k!=20&&k!=26&&k!=25&&a.variant!=variants[k]))return;
      peak=std::max(peak,a.frame);
      const bool ready=k==20?a.caught==1:k==26?a.pummel>0:k>=13&&k<16?a.frame>=17:k==17?a.kei.has_orb:k==18?a.frame>=21:k==19?a.bee.pips==1&&a.p.y>.4f:k==25?a.frame>=36:a.frame>=a.move.start;
      if(ready&&!captured){captured=shot("captures/"+key,false,false,true);if(captured)caps[key]="captures/"+key+".png";sheet_rows<<key<<" "<<t<<" "<<int(a.action)<<" "<<a.variant<<" "<<a.frame<<" "<<a.charge<<"\n";}
      effect|=ready;
    });
    segment(key,first,key);
    const bool needs_hit=k<13||k==16||k==18||k>=21;
    verdict(captured&&effect&&(!needs_hit||B().percent>0)&&(k||chain==7),"move_"+key,pct()+" frame="+std::to_string(peak)+" chain="+std::to_string(chain)+" pin="+std::to_string(A().kei.has_orb));
  }
  film=false;
  capture_views();
  state.rules.stocks=2;state.rules.minutes=4;state.levels[0]=state.levels[1]=6;
  state.start();game.ai=true;
  int played=0,uses=0;
  for(;played<40000&&state.screen!=Screen::Results;++played){
    game.physics(1.f/60);
    if(state.screen==Screen::Match&&A().action==Action::Special&&A().frame==1)++uses;
  }
  game.ai=false;match={{"ticks",played},{"specials",uses},{"results",state.screen==Screen::Results}};
  verdict(state.screen==Screen::Results&&shot("match_results",true),"cpu_results","ticks="+std::to_string(played)+" specials="+std::to_string(uses));
  film=false;
  state.choices[0]=hero;
  state.choices[1]=0;
  state.rules.stocks=2;
  state.rules.teams=false;

  {
    arrange(-1.34f,false);
    run(1,nullptr);
    
    int contact=-1;
    bool saved=false;
    run(48,press_at(0,0,-1,&Input::heavy),[&](int){
      if(contact<0&&B().percent>.01f){
        contact=A().frame;
        saved=shot("rear_wing",false,false,true);
      }
    });
    verdict(saved&&contact==20&&std::abs(B().percent-7)<.01f,"rear_wing","first damage frame="+std::to_string(contact)+" damage="+num(B().percent));
  }

  for(int outer=0;outer<=1;++outer){
    arrange(outer?1.2f:.65f,false);run(1,nullptr);
    int at=-1;float speed=0;
    std::string label=outer?"tip":"body";
    run(30,press_at(0,1,0,&Input::attack),[&](int){
      if(B().percent>0&&at<0){
        at=A().frame;speed=glm::length(B().launch);
        plog<<label<<" launch="<<B().launch.x<<","<<B().launch.y<<"\n";
        if(!shot("thrust_"+label,false,false,true))at=-2;
      }
    });
    verdict(at==8&&same(B().percent,outer?7.f:3.f)&&speed>0,"thrust_"+label,pct()+" frame="+std::to_string(at)+" launch_speed="+num(speed));
  }
  for(int mode=0;mode<3;++mode){
    arrange(mode==1?1.12f:2.4f,false);run(1,nullptr);
    run(55,[](int t,Seat& in){in[0].special=t<27;});
    const bool placed=A().kei.has_orb;
    int at=-1;bool snap=false;
    std::string label=mode==0?"endpoint":mode==1?"path":"cancel";
    run(42,[&](int t,Seat& in){if(!t){in[0].x=1;in[0].special=true;}if(mode==2&&t==12)in[0].shield=true;},[&](int t){
      if(!snap&&(B().percent>0||mode==2&&t==12)){at=A().frame;snap=shot("needle_"+label,false,false,true);}
    });
    verdict(placed&&snap&&same(B().percent,mode==0?13.f:mode==1?4.f:0.f)&&A().kei.has_orb==(mode!=0)&&
      (mode==0?at==21:mode==1?at>=16&&at<21:A().action!=Action::Special),"needle_"+label,pct()+" contact="+std::to_string(at)+" pin="+std::to_string(A().kei.has_orb));
  }
  arrange(4.5f,false);run(1,nullptr);A().meter=100;
  run(100,press_at(0,0,0,&Input::signature),[&](int){if(A().frame==54)shot("last_star",false,false,true);});
  verdict(same(B().percent,12),"last_star",pct());
  return finish();
}

