if (fixture=="fighter_feedback") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using PlatformFight::Fx;
  using PlatformFight::Feedback;
  using Seat=std::array<Input,8>;
  const std::vector<std::string> toggles={"hit_flash","dash_smoke","attack_trails"};
  json record_toggles=json::object();
  for (const auto& t:toggles) {
    record_toggles[t]=state.on(t.c_str());
    state.flags[t]=true;
  }
  std::vector<std::string> heard;
  state.sound=[&heard](const std::string& e){heard.push_back(e);};
  auto bare=[](std::string e){if (!e.empty() && e[0]=='@') e.erase(0,1); return e.substr(0,e.find('@'));};

  json registry=json::object();
  for (const char* file:{"res://assets/sounds/sounds.json","res://assets/games/smash_bros_ultimate/audio/sounds.json"}) {
    const auto r=read_json(res_path(file));
    if (r.is_object()) for (auto it=r.begin();it!=r.end();++it) registry[it.key()]=it.value();
  }
  auto registered=[&](const std::string& id){
    if (!registry.contains(id) || !registry.at(id).is_object()) return false;
    const auto files=registry.at(id).value("files",json::array());
    if (!files.is_array() || files.empty()) return false;
    for (const auto& f:files) if (!f.is_string() || !std::filesystem::is_regular_file(res_path(f.get<std::string>()))) return false;
    return true;
  };
  auto resolve=[&](const std::string& e){
    const std::string b=bare(e);
    return state.cues.is_object()?state.cues.value(b,"platform_fighter_"+b):"platform_fighter_"+b;
  };
  auto hit_rank=[&](const std::string& e,const std::string& hero){
    const std::string b=bare(e);
    for (const char* k:{"_hit_light","_hit_heavy","_hit_rapid"}) if (b==hero+k) return 2;
    return (b=="hit_light" || b=="hit_heavy" || b=="hit_rapid")?1:0;
  };
  auto swing=[&](const std::string& e,const std::string& hero){
    const std::string b=bare(e);
    for (const char* k:{"swing_light","swing_heavy","swing_special"}) if (b==k || b==hero+"_"+k) return true;
    return false;
  };

  const auto arena=std::find_if(state.arenas.begin(),state.arenas.end(),[](const auto& a){return a.id=="observatory";});
  if (arena==state.arenas.end()) return std::puts("FAIL fighter_feedback: observatory arena missing"),2;
  state.arena=int(arena-state.arenas.begin());
  state.rules.cpus=1; state.rules.hazards=state.rules.items=false;
  state.rules.stocks=3; state.rules.minutes=7;
  const int count=int(state.profiles.size());
  std::vector<std::string> ids;
  for (const auto& p:state.profiles) ids.push_back(p.id);
  auto sorted=ids;
  std::sort(sorted.begin(),sorted.end());
  const bool unique=std::adjacent_find(sorted.begin(),sorted.end())==sorted.end();
  const auto fixture_runtime=read_json(dir+"/fixture/runtime.json");
  std::vector<std::string> expected;
  if (fixture_runtime.is_object() && fixture_runtime.contains("fighters"))
    for (const auto& f:fixture_runtime["fighters"]) expected.push_back(f.value("id",std::string()));
  const bool roster_ok=count==90 && unique && expected==ids;
  const int foe=0;
  const int fx_draw_limit=2*Feedback::capacity+2*Feedback::seats;

  struct Tick { std::vector<std::string> events; int dash=0,hit=0,guard=0,whiff=0,fx_draws=-1; bool active=false,grounded=false,contact=false,shielded=false,flash=false,trail=false; };
  int peak_objects=0,peak_tick=0,peak_window=0,peak_draws=0,peak_tris=0,peak_fx_draws=0,peak_ring=0;
  std::vector<std::string> captures;
  int capture_errors=0;
  auto aim=[&](){
    const auto& a=state.fighters[0];
    const auto& b=state.fighters[1];
    state.view_width=6.4f;
    const float cx=std::abs(b.p.x-a.p.x)>4.f?a.p.x:(a.p.x+b.p.x)*.5f;
    state.camera={std::clamp(cx,-6.f,6.f),1.73f+std::max(0.f,a.p.y)*.6f};
  };
  auto draws_now=[&](){
    glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);
    glViewport(0,0,w,h);
    View view;
    view.w=w; view.h=h;
    PlatformFight::scene(game,view,false);
    ps1_begin(view);
    PlatformFight::render(game,false);
    ps1_end();
    int d=0,t=0;
    ps1_counts(d,t);
    return d;
  };
  auto measure=[&](Tick& t){
    aim();
    const int all=draws_now();
    state.flags["attack_trails"]=false;
    const int no_trail=draws_now();
    for (const auto& k:toggles) state.flags[k]=false;
    const int none_on=draws_now();
    for (const auto& k:toggles) state.flags[k]=true;
    t.trail=all>no_trail;
    t.fx_draws=all-none_on;
    peak_fx_draws=std::max(peak_fx_draws,t.fx_draws);
  };
  auto snap=[&](const std::string& name,bool hud){
    aim();
    const bool ok=shot(name,false,false,!hud);
    int draws=0,tris=0;
    ps1_counts(draws,tris);
    peak_draws=std::max(peak_draws,draws); peak_tris=std::max(peak_tris,tris);
    if (ok) captures.push_back(name+".png"); else ++capture_errors;
    return ok;
  };
  auto run=[&](int hero,glm::vec2 at,float foe_x,int n,bool deep,const std::function<void(int,Seat&)>& drive,const std::function<void(int,const Tick&)>& look){
    state.choices[0]=hero; state.choices[1]=foe;
    state.start(); state.screen=Screen::Match; state.countdown=0;
    auto& a=state.fighters[0];
    auto& b=state.fighters[1];
    a.p=at; a.facing=1; b.p={foe_x,0}; b.facing=-1;
    std::vector<Tick> trace;
    std::vector<int> loud;
    int seen=state.fx.total;
    for (int j=0;j<n;++j) {
      Seat in{};
      drive(j,in);
      heard.clear();
      const float before=b.percent;
      const int hits=a.hits;
      state.step(in);
      Tick t;
      t.events=heard;
      const int fresh=state.fx.total-seen;
      peak_ring=std::max(peak_ring,fresh);
      for (int k=std::max(seen,state.fx.total-Feedback::capacity);k<state.fx.total;++k) {
        const auto& e=state.fx.events[k%Feedback::capacity];
        t.dash+=e.kind==Fx::Dash && e.seat==0;
        t.whiff+=e.kind==Fx::Whiff && e.seat==0;
        t.hit+=e.kind==Fx::Hit && e.seat==1;
        t.guard+=(e.kind==Fx::Shield || e.kind==Fx::Parry) && e.seat==1;
      }
      seen=state.fx.total;
      const auto& mark=state.fx.seat[1];
      t.flash=mark.flash_length>0 && state.ticks-mark.flash_tick>=0 && state.ticks-mark.flash_tick<mark.flash_length;
      t.active=a.action!=Action::Neutral && a.frame>=a.move.start && a.frame<a.move.start+a.move.active;
      t.grounded=a.grounded; t.shielded=b.shield;
      t.contact=b.percent>before || a.hits>hits;
      if (deep) measure(t);
      const int sounds=int(heard.size());
      loud.push_back(sounds);
      int window=0;
      for (int k=std::max(0,int(loud.size())-20);k<int(loud.size());++k) window+=loud[k];
      peak_tick=std::max(peak_tick,sounds); peak_window=std::max(peak_window,window);
      peak_objects=std::max(peak_objects,int(state.objects.size()));
      trace.push_back(t);
      look(j,trace.back());
    }
    return trace;
  };
  auto dashes=[](const std::vector<Tick>& trace,int from,int to,bool air_only){
    int found=0;
    for (int j=std::max(0,from);j<std::min(to,int(trace.size()));++j)
      if (!air_only || !trace[j].grounded) found+=trace[j].dash;
    return found;
  };
  auto none=[](int,const Tick&){};
  auto two=[](int v){char b[8];std::snprintf(b,sizeof(b),"%02d",v);return std::string(b);};
  auto dash_drive=[](int j,Seat& in){ if (j==3 || j>=5) in[0].x=1; };
  auto walk_drive=[](int j,Seat& in){ if (j>=3) in[0].x=1,in[0].walk=true; };
  auto air_drive=[](int j,Seat& in){ in[0].jump=j<4; if (j==10 || j>=12) in[0].x=1; };
  auto attack_drive=[](int at){ return [at](int j,Seat& in){ in[0].attack=j==at; }; };
  auto guard_drive=[](int j,Seat& in){ in[1].shield=true; in[0].attack=j==10; };

  json rows=json::array();
  json totals=json::object();
  auto verdict=[&](json& check,const std::string& name,const char* status,const std::string& reason){
    check["status"]=status;
    if (!reason.empty()) check["reason"]=reason;
    auto& t=totals[name];
    if (!t.is_object()) t={{"pass",0},{"fail",0},{"not_available",0}};
    const std::string s=status;
    const std::string key=s=="pass"?"pass":s=="fail"?"fail":"not_available";
    t[key]=t[key].get<int>()+1;
  };
  bool all_pass=roster_ok;
  float first_reach=-1;
  std::filesystem::create_directories(dir+"/representative");
  const std::array<int,3> reps{0,count/2,count-1};
  for (int hero=0;hero<count;++hero) {
    const std::string id=state.profiles[hero].id;
    const bool rep=std::find(reps.begin(),reps.end(),hero)!=reps.end();
    std::filesystem::create_directories(dir+"/"+id);
    if (rep) std::filesystem::create_directories(dir+"/sequences/"+id);
    const size_t first_capture=captures.size();
    peak_objects=peak_tick=peak_window=peak_draws=peak_tris=peak_fx_draws=peak_ring=0;
    json checks=json::object();

    auto dash=run(hero,{-1.5f,0},7.f,32,true,dash_drive,[&](int j,const Tick&){
      if (j==6) snap(id+"/fx_dash",false);
      if (rep && j==6) snap("representative/"+id+"_dash_smoke",true);
      if (rep && j>=4 && j<12) snap("sequences/"+id+"/dash_"+two(j-4),false);
    });
    auto walk=run(hero,{-1.5f,0},7.f,32,false,walk_drive,none);
    auto air=run(hero,{-1.5f,0},7.f,40,false,air_drive,none);
    {
      std::vector<std::string> audio;
      for (const auto& t:dash) for (const auto& e:t.events) if (bare(e)==id+"_dash" || bare(e)=="dash") audio.push_back(e);
      json c={{"ground_starts",dashes(dash,5,9,false)},{"early_starts",dashes(dash,0,5,false)},{"held_restarts",dashes(dash,9,32,false)},
        {"walk_starts",dashes(walk,0,32,false)},{"air_starts",dashes(air,0,40,true)},{"airborne_at_tap",air.size()>12 && !air[12].grounded},
        {"grounded_at_tap",dash.size()>5 && dash[5].grounded},{"dash_audio",audio},{"event","Fx::Dash seat 0 in State::fx.events"}};
      std::string why;
      if (!c["grounded_at_tap"].get<bool>()) why+="fighter was not grounded when the dash input landed; ";
      if (c["ground_starts"].get<int>()<1) why+="no Fx::Dash on grounded dash start; ";
      if (c["held_restarts"].get<int>()>0) why+="Fx::Dash re-emitted while the dash was held; ";
      if (c["walk_starts"].get<int>()>0) why+="Fx::Dash on walk; ";
      if (c["air_starts"].get<int>()>0) why+="Fx::Dash in the air; ";
      if (!c["airborne_at_tap"].get<bool>()) why+="air case was not airborne at the double tap, air absence unproven; ";
      verdict(c,"dash_smoke",why.empty()?"pass":"fail",why);
      checks["dash_smoke"]=c;
    }

    float reach=-1;
    for (float d:{.71f,.5f,1.f,1.4f}) {
      auto trial=run(hero,{-d*.5f,0},d*.5f,45,false,attack_drive(6),none);
      if (std::any_of(trial.begin(),trial.end(),[](const Tick& t){return t.contact;})) {reach=d;break;}
    }
    if (hero==0) first_reach=reach;
    bool hit_shot=false,trail_shot=false,shield_shot=false;
    std::vector<Tick> hit,guard;
    if (reach>0) hit=run(hero,{-reach*.5f,0},reach*.5f,45,true,attack_drive(6),[&](int j,const Tick& t){
      if (t.contact && !hit_shot) {
        hit_shot=true;
        snap(id+"/fx_hit",false);
        if (rep) snap("representative/"+id+"_hit_flash",true);
      }
      if (rep && j>=8 && j<16) snap("sequences/"+id+"/hit_"+two(j-8),false);
    });
    auto miss=run(hero,{-1.5f,0},7.f,45,true,attack_drive(6),[&](int j,const Tick& t){
      if (t.active && t.trail && !trail_shot) {
        trail_shot=true;
        snap(id+"/fx_trail",false);
        if (rep) snap("representative/"+id+"_attack_trail",true);
      }
      if (rep && j>=6 && j<14) snap("sequences/"+id+"/attack_"+two(j-6),false);
    });
    if (reach>0) guard=run(hero,{-reach*.5f,0},reach*.5f,45,true,guard_drive,[&](int,const Tick& t){
      if (t.guard && !shield_shot) {
        shield_shot=true;
        snap(id+"/fx_shield",false);
        if (rep) snap("representative/"+id+"_shield_response",true);
      }
    });

    {
      std::vector<std::string> hit_audio,miss_audio;
      int contact=-1;
      for (int j=0;j<int(hit.size());++j) {
        if (hit[j].contact && contact<0) contact=j;
        for (const auto& e:hit[j].events) hit_audio.push_back(e);
      }
      for (const auto& t:miss) for (const auto& e:t.events) miss_audio.push_back(e);
      std::string hit_event,miss_event;
      int best=0;
      for (const auto& e:hit_audio) if (hit_rank(e,id)>best) best=hit_rank(e,id),hit_event=e;
      for (const auto& e:miss_audio) if (swing(e,id)) {miss_event=e;break;}
      const std::string hid=hit_event.empty()?"":resolve(hit_event),mid=miss_event.empty()?"":resolve(miss_event);
      const bool hit_on_miss=std::any_of(miss_audio.begin(),miss_audio.end(),[&](const std::string& e){return hit_rank(e,id)>0;});
      json c={{"reach",reach},{"contact_tick",contact},{"hit_event",hit_event},{"hit_id",hid},{"hit_registered",!hid.empty() && registered(hid)},
        {"miss_event",miss_event},{"miss_id",mid},{"miss_registered",!mid.empty() && registered(mid)},
        {"hit_audio",hit_audio},{"miss_audio",miss_audio},{"hit_sound_on_miss",hit_on_miss}};
      std::string why;
      if (reach<0) why+="the attack never connected at 0.5 to 1.4 units; ";
      if (reach>0 && hit_event.empty()) why+="no hit sound event on contact; ";
      if (miss_event.empty()) why+="no swing sound on the missed attack; ";
      if (!hid.empty() && !c["hit_registered"].get<bool>()) why+="hit sound id "+hid+" not registered or its file is missing; ";
      if (!mid.empty() && !c["miss_registered"].get<bool>()) why+="miss sound id "+mid+" not registered or its file is missing; ";
      if (!hid.empty() && hid==mid) why+="hit and miss resolve to the same sound id; ";
      if (hit_on_miss) why+="a hit sound played on the miss; ";
      auto own=[&](const std::vector<std::string>& events,std::initializer_list<const char*> slots){
        for (const auto& e:events) for (const char* k:slots) {
          const std::string r=resolve(e);
          if (bare(e)==id+"_"+k && r!=resolve(k) && registered(r)) return r;
        }
        return std::string();
      };
      std::vector<std::string> dash_audio;
      for (const auto& t:dash) for (const auto& e:t.events) dash_audio.push_back(e);
      const std::string own_swing=own(miss_audio,{"swing_light","swing_heavy","swing_special"}),
        own_hit=own(hit_audio,{"hit_light","hit_heavy","hit_rapid"}),own_dash=own(dash_audio,{"dash"});
      c["own_swing_id"]=own_swing; c["own_hit_id"]=own_hit; c["own_dash_id"]=own_dash; c["dash_audio"]=dash_audio;
      if (own_swing.empty()) why+="no registered fighter-specific swing cue on the missed attack; ";
      if (own_hit.empty()) why+="no registered fighter-specific hit cue on contact; ";
      if (own_dash.empty()) why+="no registered fighter-specific dash cue on the dash; ";
      verdict(c,"hit_audio",why.empty()?"pass":"fail",why);
      checks["hit_audio"]=c;
    }
    {
      bool flash_hit=false,fxhit_hit=false,flash_guard=false,fxhit_guard=false,shield_event=false,fx_guard=false,shield_held=false;
      for (const auto& t:hit) flash_hit|=t.flash,fxhit_hit|=t.hit>0;
      for (const auto& t:guard) {
        flash_guard|=t.flash; fxhit_guard|=t.hit>0; fx_guard|=t.guard>0; shield_held|=t.shielded;
        shield_event|=std::any_of(t.events.begin(),t.events.end(),[&](const std::string& e){return bare(e)=="shield";});
      }
      json c={{"flash_on_hit",flash_hit},{"fx_hit_on_hit",fxhit_hit},{"flash_on_shield",flash_guard},{"fx_hit_on_shield",fxhit_guard},
        {"fx_shield_on_shield",fx_guard},{"shield_sound",shield_event},{"shield_held",shield_held}};
      std::string why;
      if (reach<0) why+="the attack never connected; ";
      else {
        if (!flash_hit || !fxhit_hit) why+="no Fx::Hit with victim flash on the unshielded hit; ";
        if (flash_guard || fxhit_guard) why+="normal hit flash fired on the shielded hit; ";
        if (!fx_guard) why+="no Fx::Shield or Fx::Parry on the shielded hit; ";
        if (!shield_held) why+="foe shield was never up; ";
      }
      verdict(c,"hit_flash",why.empty()?"pass":"fail",why);
      checks["hit_flash"]=c;
    }
    {
      int active=0,inside=0,edge=0,outside=0,whiffs=0;
      for (int j=0;j<int(miss.size());++j) {
        active+=miss[j].active;
        whiffs+=miss[j].whiff;
        if (!miss[j].trail) continue;
        if (miss[j].active) {++inside;continue;}
        const bool near=(j>0 && miss[j-1].active) || (j+1<int(miss.size()) && miss[j+1].active);
        near?++edge:++outside;
      }
      json c={{"active_ticks",active},{"trail_active",inside},{"trail_edge",edge},{"trail_outside",outside},{"whiff_events",whiffs},
        {"measure","attack_trails on vs off draw-call difference per tick"}};
      std::string why;
      if (active<1) why+="the attack had no active frames; ";
      if (inside<1) why+="no trail drawn during active frames; ";
      if (outside>0) why+="trail drawn more than one tick away from the active frames; ";
      verdict(c,"attack_trail",why.empty()?"pass":"fail",why);
      checks["attack_trail"]=c;
    }
    {
      json c={{"peak_fx_draws",peak_fx_draws},{"fx_draw_limit",fx_draw_limit},
        {"fx_draw_limit_source","2*Feedback::capacity + 2*Feedback::seats (fx.md caps: up to 2 meshes per ring event plus trail and accent per seat)"},
        {"peak_fx_events_per_tick",peak_ring},{"fx_event_ring_capacity",Feedback::capacity},
        {"peak_objects",peak_objects},{"peak_draws",peak_draws},{"peak_triangles",peak_tris},
        {"peak_sound_starts_per_tick",peak_tick},{"peak_sound_starts_20_ticks",peak_window},{"sound_voice_limit",nullptr},
        {"gaps","no engine constant for total draw calls, triangles, objects or simultaneous sound voices; those peaks are recorded only"}};
      const bool ok=peak_fx_draws<=fx_draw_limit && peak_ring<=Feedback::capacity;
      verdict(c,"budget",ok?"pass":"fail",ok?"":"FX draws or FX events per tick above the Feedback caps");
      checks["budget"]=c;
    }
    for (const char* k:{"dash_smoke","hit_audio","hit_flash","attack_trail","budget"}) all_pass&=checks[k]["status"]=="pass";
    rows.push_back({{"id",id},{"name",state.profiles[hero].name},{"index",hero},{"checks",checks},
      {"captures",std::vector<std::string>(captures.begin()+first_capture,captures.end())}});
    std::printf("fighter_feedback %d/%d %s reach=%.2f dash=%s audio=%s flash=%s trail=%s budget=%s captures=%zu\n",hero+1,count,id.c_str(),reach,
      checks["dash_smoke"]["status"].get<std::string>().c_str(),checks["hit_audio"]["status"].get<std::string>().c_str(),
      checks["hit_flash"]["status"].get<std::string>().c_str(),checks["attack_trail"]["status"].get<std::string>().c_str(),
      checks["budget"]["status"].get<std::string>().c_str(),captures.size()-first_capture);
    std::fflush(stdout);
  }

  json toggle_off={{"status","fail"},{"reason","roster empty"}};
  if (count>0) {
    for (const auto& t:toggles) state.flags[t]=false;
    auto dash=run(0,{-1.5f,0},7.f,32,false,dash_drive,none);
    auto hit=first_reach>0?run(0,{-first_reach*.5f,0},first_reach*.5f,45,false,attack_drive(6),none):std::vector<Tick>{};
    int trail_draws=0;
    auto miss=run(0,{-1.5f,0},7.f,45,false,attack_drive(6),[&](int,const Tick&){
      aim();
      const int off=draws_now();
      state.flags["attack_trails"]=true;
      const int on=draws_now();
      state.flags["attack_trails"]=false;
      trail_draws+=on>off;
    });
    int smoke=0,flashes=0,hits=0,whiffs=0;
    for (const auto& t:dash) smoke+=t.dash;
    for (const auto& t:hit) flashes+=t.flash,hits+=t.hit;
    for (const auto& t:miss) whiffs+=t.whiff;
    toggle_off={{"fighter",ids[0]},{"dash_events",smoke},{"hit_events",hits},{"flash_ticks",flashes},{"whiff_events",whiffs},
      {"hit_run",first_reach>0},{"trail_ticks_when_switched_back_on",trail_draws}};
    const bool off=smoke==0 && hits==0 && flashes==0 && whiffs==0 && first_reach>0;
    toggle_off["status"]=off && trail_draws>0?"pass":"fail";
    if (!(off && trail_draws>0)) toggle_off["reason"]="with hit_flash, dash_smoke and attack_trails off an FX event still fired, or the on-check for the trail found nothing to switch";
    for (const auto& t:toggles) state.flags[t]=true;
    all_pass&=toggle_off["status"]=="pass";
  }

  json gaps=json::array();
  for (const auto& t:toggles) if (!record_toggles[t].get<bool>())
    gaps.push_back("record switch "+t+" is off or absent in the smash bros ultimate record; this run switched it on in its own flags");
  gaps.push_back("no engine constant for total draw calls, triangles, objects or simultaneous sound voices; only peaks are recorded");
  const json out={{"mode","fighter_feedback"},{"pass",all_pass},
    {"roster",{{"count",count},{"unique",unique},{"matches_fixture",expected==ids},{"ok",roster_ok},{"ids",ids}}},
    {"bindings",{{"fx_state","State::fx (Feedback)"},{"events","Feedback::events ring, Fx::Dash/Hit/Shield/Parry/Whiff"},
      {"flash","FxSeat::flash_tick and flash_length"},{"trail","draw-call difference with attack_trails on and off"},
      {"audio","State::sound events resolved through State::cues to assets sounds.json"},{"toggles",toggles}}},
    {"record_toggles",record_toggles},{"toggle_off",toggle_off},
    {"totals",totals},{"gaps",gaps},{"capture_count",captures.size()},{"capture_errors",capture_errors},{"fighters",rows}};
  std::ofstream(dir+"/status.json")<<out.dump(1);
  state.sound={};
  std::printf("%s fighter_feedback fighters=%d unique=%d captures=%zu capture_errors=%d status=%s\n",all_pass?"PASS":"FAIL",count,int(unique),
              captures.size(),capture_errors,(dir+"/status.json").c_str());
  return all_pass?0:1;
}
