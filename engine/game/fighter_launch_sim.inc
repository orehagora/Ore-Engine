if (mode=="fighter_launch" && argc==4) {
  using PlatformFight::Action;
  using PlatformFight::Input;
  using PlatformFight::Screen;
  using Seat=std::array<Input,8>;
  const std::string out=std::filesystem::absolute(argv[3]).generic_string();
  const auto runtime=read_json(res_path("res://assets/games/smash_bros_ultimate/runtime.json"));
  const auto roster=read_json(res_path("res://assets/games/smash_bros_ultimate/roster.json"));
  const auto ore=read_json(res_path("res://work/custom-fighters/orehagora/staged/profile.json"));
  const auto card=read_json(res_path("res://work/custom-fighters/orehagora/staged/roster_entry.json"));
  if (!runtime.is_object() || !runtime.contains("fighters") || !runtime["fighters"].is_array() || !roster.is_object() || !roster.contains("fighters") ||
      !ore.is_object() || ore.value("id",std::string())!="c_orehagora")
    return std::puts("FAIL fighter_launch: installed runtime, roster or staged Orehagora profile missing"),2;
  auto all=runtime;
  all["fighters"].push_back(ore);
  auto list=roster;
  list["fighters"].push_back({{"id",card.is_object()?card.value("id",std::string("orehagora")):std::string("orehagora")},{"name","Orehagora"},{"profile","c_orehagora"}});
  const std::string fixture=std::filesystem::path(out).parent_path().generic_string()+"/fighter_launch_fixture";
  std::filesystem::create_directories(fixture);
  std::ofstream(fixture+"/runtime.json")<<all.dump(1);
  std::ofstream(fixture+"/roster.json")<<list.dump(1);
  auto gallery=record("smash bros ultimate");
  gallery["versus"]["platform"]["data"]=fixture+"/runtime.json";
  gallery["versus"]["platform"]["roster"]=fixture+"/roster.json";
  const auto made=PlatformFight::make(gallery);
  if (!made || made->arenas.empty() || made->profiles.size()<3) return std::puts("FAIL fighter_launch: platform fight state did not load from the fixture"),2;
  auto& s=*made;

  const int count=int(s.profiles.size());
  std::vector<std::string> ids,expected;
  for (const auto& p:s.profiles) ids.push_back(p.id);
  for (const auto& f:all["fighters"]) expected.push_back(f.value("id",std::string()));
  auto sorted=ids;
  std::sort(sorted.begin(),sorted.end());
  const bool unique=std::adjacent_find(sorted.begin(),sorted.end())==sorted.end();
  const bool roster_ok=count==90 && unique && expected==ids;

  const int arena_index=s.arena;
  const auto& arena=s.arenas[arena_index];
  auto ground_y=[&](float x){
    for (const auto& g:arena.ground) if (x>=g.left && x<=g.right) return g.y+(g.end_y-g.y)*(x-g.left)/std::max(1e-4f,g.right-g.left);
    return std::nanf("");
  };

  std::vector<int> by_weight;
  for (int k=0;k<count;++k) by_weight.push_back(k);
  std::sort(by_weight.begin(),by_weight.end(),[&](int x,int y){
    const auto& p=s.profiles[x];
    const auto& q=s.profiles[y];
    return p.weight!=q.weight?p.weight<q.weight:p.id<q.id;
  });
  int medium=by_weight[count/2];
  const float median_weight=s.profiles[medium].weight;
  for (int k=count/2;k<count && s.profiles[by_weight[k]].weight==median_weight;++k)
    if (s.profiles[by_weight[k]].id!="f15") { medium=by_weight[k]; break; }
  struct Class { std::string name; int profile; std::string why; };
  const std::vector<Class> classes={
    {"light",by_weight.front(),"lightest weight in the loaded roster"},
    {"medium",medium,"median roster weight (balance.md middleweight); f15 at that weight is a two-body fighter whose partner can take hits, so the next fighter at the same weight is used"},
    {"heavy",by_weight.back(),"heaviest weight in the loaded roster"}};

  struct Dir { const char* name; int x,y,variant; bool angled; };
  const std::array<Dir,5> dirs{{{"side",1,0,0,false},{"up",0,1,1,false},{"down",0,-1,2,false},{"side_up",1,1,0,true},{"side_down",1,-1,0,true}}};
  const std::array<float,3> high{110.f,130.f,150.f};
  const std::array<float,6> spacing{.71f,.5f,1.f,1.4f,.3f,1.8f};
  const int settle=8,limit=900,rest=30,hold_cap=150,full_charge=48,follow_frame=22;

  struct Hit { int step; float damage,before; glm::vec2 launch,velocity; int stun; };
  struct Trial { bool grounded=false,started=false,ko=false,launch_ko=false,follow_started=false; int variant=-1,side=0,ko_step=-1,steps=0,follow_step=-1,release_step=-1,release_frame=-1,charge=0; float ko_percent=0; std::vector<Hit> hits; std::string end;
    bool airborne=false; int stun_end=-1,input_step=-1,land_step=-1,steer=0,jumps=0,specials=0; glm::vec2 land{}; };
  auto trial=[&](int att,int def,const Dir& d,float pre,float dist,int again=-1,bool hold=false,bool recover=false)->Trial {
    Trial t;
    s.rules={};
    s.arena=arena_index;
    s.choices[0]=att; s.choices[1]=def;
    s.start();
    if (s.fighters.size()!=2) { t.end="start_refused"; return t; }
    s.screen=Screen::Match; s.countdown=0; s.loading=0;
    auto& a=s.fighters[0];
    auto& b=s.fighters[1];
    a.p={-dist,ground_y(-dist)}; b.p={0.f,ground_y(0.f)};
    a.v=b.v={}; a.facing=1; b.facing=-1;
    const Seat idle{};
    for (int k=0;k<settle;++k) s.step(idle);
    t.grounded=a.grounded && b.grounded && s.losses.empty();
    if (!t.grounded) { t.end="not_grounded"; return t; }
    b.percent=pre;
    Seat press{};
    press[0].heavy=true; press[0].x=d.x; press[0].y=d.y;
    float last=b.percent;
    int still=0;
    for (int k=0;k<limit;++k) {
      Seat in=k==0?press:idle;
      if (k>0 && hold) in[0].heavy=true;
      else if (k>0 && again>=0 && t.follow_step<0 && a.action==Action::Heavy && a.frame>=again && !s.freeze) { in=press; t.follow_step=k; }
      if (recover && !t.hits.empty() && !b.stun && !s.freeze) {
        if (t.stun_end<0) t.stun_end=k;
        if (b.offstage>0 || b.hang) {
          const Input r=s.bot(1);
          in[1].x=r.x; in[1].y=r.y; in[1].jump=r.jump; in[1].special=r.special;
          if (t.input_step<0 && (r.x || r.y || r.jump || r.special)) t.input_step=k;
          t.steer+=r.x!=0; t.jumps+=r.jump; t.specials+=r.special;
        }
      }
      s.step(in);
      if (recover && !t.hits.empty()) {
        if (!b.grounded) t.airborne=true;
        else if (t.airborne && t.land_step<0 && !b.hang) { t.land_step=k; t.land=b.p; }
      }
      if (hold) {
        t.charge=std::max(t.charge,a.charge);
        if (a.charge>=full_charge || a.action!=Action::Heavy || k>=hold_cap) { hold=false; t.release_step=k+1; t.release_frame=a.frame; }
      }
      if (k==t.follow_step) t.follow_started=a.action==Action::Heavy && a.frame<again;
      if (k==0) {
        t.started=a.action==Action::Heavy;
        t.variant=a.variant;
        if (!t.started) { t.end="no_heavy"; return t; }
        if (d.angled && a.variant!=0) { t.end="not_supported"; return t; }
      }
      if (b.percent>last+1e-4f) t.hits.push_back({k,b.percent-last,last,b.launch,b.v,b.stun});
      last=b.percent;
      if (!s.losses.empty()) {
        const auto& l=s.losses.front();
        t.steps=k+1;
        if (l.seat!=1) { t.end="attacker_lost"; return t; }
        t.ko=true; t.side=l.side; t.ko_percent=l.percent; t.ko_step=k; t.launch_ko=l.side!=-2;
        t.end=t.launch_ko?"blast_zone":"fell_bottom";
        return t;
      }
      bool owned=false;
      for (const auto& o:s.objects) owned|=o.owner==0;
      if (a.action==Action::Neutral && !owned && b.grounded && b.stun==0 && !s.freeze) {
        if (++still>=rest) { t.end="landed"; t.steps=k+1; return t; }
      } else still=0;
    }
    t.end="cap"; t.steps=limit;
    return t;
  };

  json rows=json::array(),failures=json::array(),unsupported=json::array(),setup_kos=json::array(),setup_rows=json::array(),setup_failures=json::array();
  std::vector<std::string> attacked,started_any;
  json tally=json::object();
  auto bump=[&](const std::string& key,bool ko){
    auto& t=tally[key];
    if (!t.is_object()) t={{"runs",0},{"ko",0}};
    t["runs"]=t["runs"].get<int>()+1;
    t["ko"]=t["ko"].get<int>()+(ko?1:0);
  };
  auto row_of=[&](int att,const Dir& d,const Class& c,float pre,float dist,const Trial& t,int full){
    const int n=int(t.hits.size());
    float setup=0;
    for (int k=0;k+1<n;++k) setup+=t.hits[k].damage;
    json r={{"attacker",s.profiles[att].id},{"direction",d.name},{"defender",s.profiles[c.profile].id},{"weight_class",c.name},
      {"percent",pre},{"distance",dist},{"variant",t.variant},{"end",t.end},{"hits",n},{"full_hits",full},
      {"setup_hits",std::max(0,n-1)},{"setup_damage",setup},{"final_landed",n>0 && n>=full},
      {"ko",t.ko},{"launch_ko",t.launch_ko},{"side",t.side},{"ko_percent",t.ko_percent},{"steps",t.steps}};
    if (n) {
      const auto& f=t.hits.back();
      r["final_damage"]=f.damage; r["final_prehit"]=f.before; r["final_step"]=f.step;
      r["final_launch"]=json::array({f.launch.x,f.launch.y}); r["final_velocity"]=json::array({f.velocity.x,f.velocity.y});
      if (t.ko) r["frames_to_ko"]=t.ko_step-f.step;
    }
    if (t.ko && n && n<full) r["ko_by_setup_hit"]=true;
    return r;
  };
  auto fail=[&](const json& r,const std::string& rule,const std::string& reason){
    failures.push_back({{"fighter",r["attacker"]},{"move","heavy"},{"direction",r["direction"]},{"percent",r["percent"]},
      {"weight_class",r["weight_class"]},{"defender",r["defender"]},{"rule",rule},{"reason",reason},{"end",r["end"]}});
  };
  auto setup_fail=[&](const json& r,const std::string& rule,const std::string& reason){
    setup_failures.push_back({{"fighter",r["attacker"]},{"move","heavy"},{"direction",r["direction"]},{"percent",r["percent"]},
      {"weight_class",r["weight_class"]},{"defender",r["defender"]},{"rule",rule},{"reason",reason},{"end",r["end"]}});
  };

  for (int att=0;att<count;++att) {
    attacked.push_back(s.profiles[att].id);
    bool any_heavy=false;
    int ko150=0,runs150=0;
    const size_t fails_before=failures.size();
    for (const auto& d:dirs) for (const auto& c:classes) {
      const std::string& who=s.profiles[att].id;
      const bool setup_move=(who=="f29" && std::string(d.name)=="down") || (who=="f03" && std::string(d.name)=="side");
      Trial zero;
      float dist=-1;
      for (float dd:spacing) {
        zero=trial(att,c.profile,d,0.f,dd);
        if (zero.end=="no_heavy" || zero.end=="not_supported" || zero.end=="start_refused" || zero.end=="attacker_lost") break;
        if (!zero.hits.empty()) { dist=dd; break; }
      }
      any_heavy|=zero.started;
      if (zero.end=="not_supported") {
        if (&c==&classes.front()) unsupported.push_back({{"fighter",s.profiles[att].id},{"direction",d.name},{"variant",zero.variant}});
        break;
      }
      const int full=int(zero.hits.size());
      json r0=row_of(att,d,c,0.f,dist,zero,full);
      if (dist<0 && zero.end!="no_heavy" && zero.end!="start_refused" && zero.end!="attacker_lost" && zero.end!="not_grounded") r0["end"]="no_contact";
      (setup_move?setup_rows:rows).push_back(r0);
      if (!setup_move) bump(std::string("0/")+c.name,zero.ko);
      if (zero.ko) fail(r0,"no_forced_kill_at_0",std::string("stock lost at 0% via ")+(zero.launch_ko?"blast zone":"bottom fall"));
      if (dist<0) {
        const std::string why=r0["end"].get<std::string>();
        for (float pre:high) {
          json r=r0; r["percent"]=pre;
          (setup_move?setup_rows:rows).push_back(r);
          if (!setup_move) bump(std::to_string(int(pre))+"/"+c.name,false);
        }
        json r=r0; r["percent"]=150.f;
        if (setup_move) setup_fail(r,"setup_connects_at_150",why=="no_contact"?"the setup never connected from 0.3 to 1.8 units":"setup could not be tested: "+why);
        else fail(r,"ko_at_150",why=="no_contact"?"the heavy never connected from 0.3 to 1.8 units":"heavy could not be tested: "+why);
        runs150+=!setup_move;
        continue;
      }
      for (float pre:high) {
        const Trial t=trial(att,c.profile,d,pre,dist);
        json r=row_of(att,d,c,pre,dist,t,full);
        (setup_move?setup_rows:rows).push_back(r);
        if (!setup_move) bump(std::to_string(int(pre))+"/"+c.name,t.launch_ko);
        if (t.ko && !t.hits.empty() && int(t.hits.size())<full)
          setup_kos.push_back({{"fighter",s.profiles[att].id},{"direction",d.name},{"defender",s.profiles[c.profile].id},{"percent",pre},{"hit",int(t.hits.size())},{"of",full}});
        if (pre==150.f && setup_move) {
          if (t.hits.empty()) setup_fail(r,"setup_connects_at_150","no hit landed at 150% ("+t.end+")");
          else if (t.ko) setup_fail(r,"setup_survives_at_150",std::string("the setup took the stock at 150% via ")+(t.launch_ko?"blast zone":"bottom fall"));
        } else if (pre==150.f) {
          ++runs150;
          if (t.launch_ko) ++ko150;
          else {
            std::string why=t.end;
            if (t.end=="fell_bottom") why="stock lost through the bottom, not a launch";
            else if (t.hits.empty()) why="no hit landed at 150%";
            else if (int(t.hits.size())<full) why="final hit did not land after "+std::to_string(t.hits.size())+" of "+std::to_string(full)+" hits; survived";
            else why="final hit landed and the defender survived ("+t.end+")";
            fail(r,"ko_at_150",why);
          }
        }
      }
    }
    if (any_heavy) started_any.push_back(s.profiles[att].id);
    std::printf("fighter_launch A %d/%d %s ko150=%d/%d failures=%zu\n",att+1,count,s.profiles[att].id.c_str(),ko150,runs150,failures.size()-fails_before);
    std::fflush(stdout);
  }

  json focus_rows=json::array(),focus_failures=json::array();
  auto focus_fail=[&](const json& r,const std::string& rule,const std::string& reason){
    focus_failures.push_back({{"case",r["case"]},{"fighter",r["attacker"]},{"direction",r["direction"]},{"percent",r["percent"]},{"defender",r["defender"]},
      {"distance",r["distance"]},{"rule",rule},{"reason",reason},{"end",r["end"]},{"hit_connected",r["hit_connected"]}});
  };
  auto index_of=[&](const std::string& id){ return int(std::find(ids.begin(),ids.end(),id)-ids.begin()); };
  auto blocked=[](const Trial& t){ return t.end=="no_heavy" || t.end=="not_supported" || t.end=="start_refused" || t.end=="attacker_lost" || t.end=="not_grounded"; };
  auto later=[](const Trial& t){ int n=0; for (const auto& h:t.hits) n+=t.follow_step>=0 && h.step>=t.follow_step; return n; };
  auto focus_row=[&](const std::string& name,int att,const Dir& d,const Class& c,float pre,float dist,const Trial& t,int full,bool follow,bool charged){
    json r=row_of(att,d,c,pre,dist,t,full);
    r["case"]=name;
    const int n=int(t.hits.size()),m=later(t);
    float early=0,late=0;
    for (int k=0;k<n;++k) (k<n-m?early:late)+=t.hits[k].damage;
    r["first_swing_hits"]=n-m; r["first_swing_damage"]=early;
    if (n>m) { const auto& h=t.hits[n-m-1]; r["first_swing_step"]=h.step; r["first_swing_launch"]=json::array({h.launch.x,h.launch.y}); }
    r["hit_connected"]=m?"follow":n?"first":"none";
    if (follow) {
      r["follow_press_step"]=t.follow_step; r["follow_started"]=t.follow_started; r["follow_hits"]=m; r["follow_damage"]=late;
      if (m) { const auto& h=t.hits.back(); r["follow_step"]=h.step; r["follow_launch"]=json::array({h.launch.x,h.launch.y}); }
    }
    if (charged) { r["charge_reached"]=t.charge; r["charge_full"]=t.charge>=full_charge; r["release_step"]=t.release_step; r["release_frame"]=t.release_frame; }
    if (!n && !blocked(t)) r["end"]="no_contact";
    return r;
  };
  const Dir& side=dirs[0];
  const Dir& down=dirs[2];
  const int f03=index_of("f03"),f29=index_of("f29");
  if (f03>=count || f29>=count) focus_failures.push_back({{"rule","fighter_missing"},{"reason","f03 or f29 is not in the loaded roster"}});
  if (f03<count) for (const auto& c:classes) {
    Trial zero;
    float dist=-1;
    for (float dd:spacing) {
      zero=trial(f03,c.profile,side,0.f,dd,follow_frame);
      if (blocked(zero)) break;
      if (later(zero)) { dist=dd; break; }
    }
    const int full=int(zero.hits.size());
    json r0=focus_row("f03_side_finisher",f03,side,c,0.f,dist,zero,full,true,false);
    focus_rows.push_back(r0);
    if (zero.ko) focus_fail(r0,"no_forced_kill_at_0",std::string("stock lost at 0% via ")+(zero.launch_ko?"blast zone":"bottom fall"));
    if (dist<0) {
      json r=r0; r["percent"]=150.f;
      focus_fail(r,"finisher_ko_at_150",zero.follow_started?"second swing started but never connected from 0.3 to 1.8 units":"second swing never started ("+zero.end+")");
      continue;
    }
    for (float pre:high) {
      const Trial t=trial(f03,c.profile,side,pre,dist,follow_frame);
      json r=focus_row("f03_side_finisher",f03,side,c,pre,dist,t,full,true,false);
      focus_rows.push_back(r);
      if (pre!=150.f) continue;
      if (!t.follow_started || int(t.hits.size())<=later(t))
        focus_fail(r,"setup_first_swing_link",!t.follow_started?"the second press did not start the second swing":"the first swing did not connect before the second press");
      std::string why;
      if (!t.follow_started) why=t.ko?"stock lost to the first swing before the second press":"second swing never started ("+t.end+")";
      else if (!later(t)) why="second swing missed";
      else if (!t.launch_ko) why=t.end=="fell_bottom"?"second swing landed; stock lost through the bottom, not a launch":"second swing landed and the defender survived ("+t.end+")";
      if (!why.empty()) focus_fail(r,"finisher_ko_at_150",why);
    }
  }
  if (f29<count) for (const auto& c:classes) for (float dd:{.71f,1.6f}) for (float pre:{0.f,150.f}) {
    const Trial t=trial(f29,c.profile,down,pre,dd);
    const std::string zone=dd<1.13f?"inner":"outer";
    json r=focus_row("f29_down_"+zone,f29,down,c,pre,dd,t,1,false,false);
    const std::string hit=t.hits.empty()?"none":t.hits.back().damage>7.f?"inner":"outer";
    r["role"]="evidence"; r["zone_intended"]=zone; r["zone_hit"]=hit;
    r["buried"]=!t.hits.empty() && t.hits.back().launch==glm::vec2(0.f) && t.hits.back().velocity==glm::vec2(0.f);
    r["stun"]=t.hits.empty()?0:t.hits.back().stun;
    focus_rows.push_back(r);
    if (!t.hits.empty() && (!r["buried"].get<bool>() || t.hits.back().stun!=31))
      focus_fail(r,"setup_bury_stun","expected zero launch and stun 31, got "+std::string(r["buried"].get<bool>()?"zero":"nonzero")+" launch and stun "+std::to_string(t.hits.back().stun));
    if (t.ko) focus_fail(r,"setup_survives",std::string("the bury took the stock via ")+(t.launch_ko?"blast zone":"bottom fall"));
    if (hit!=zone) focus_fail(r,"intended_hit_missed",hit=="none"?"no hit landed":"the "+hit+" hit connected instead of the "+zone+" hit");
  }
  for (const auto& ca:classes) for (const auto& c:classes) {
    Trial zero;
    float dist=-1;
    for (float dd:spacing) {
      zero=trial(ca.profile,c.profile,side,0.f,dd,-1,true);
      if (blocked(zero)) break;
      if (!zero.hits.empty()) { dist=dd; break; }
    }
    const int full=int(zero.hits.size());
    json r0=focus_row("charged_side",ca.profile,side,c,0.f,dist,zero,full,false,true);
    focus_rows.push_back(r0);
    if (zero.charge<full_charge) focus_fail(r0,"full_charge_reached","charge reached "+std::to_string(zero.charge)+" of "+std::to_string(full_charge));
    if (zero.ko && (zero.launch_ko || zero.hits.empty())) focus_fail(r0,"no_forced_kill_at_0",std::string("fully charged release took a stock at 0% via ")+(zero.launch_ko?"blast zone":"bottom fall"));
    else if (zero.ko) {
      const int level=s.levels[1];
      s.levels[1]=9;
      const Trial rr=trial(ca.profile,c.profile,side,0.f,dist,-1,true,true);
      s.levels[1]=level;
      const bool back=rr.end=="landed" && !rr.ko && rr.land_step>=0;
      const auto& h=zero.hits.back();
      json rp={{"case","charged_side_recovery_replay"},{"attacker",r0["attacker"]},{"defender",r0["defender"]},{"weight_class",c.name},{"direction",side.name},{"percent",0.f},{"distance",dist},
        {"idle_end",zero.end},{"idle_exit_side",zero.side},{"idle_launch",json::array({h.launch.x,h.launch.y})},{"idle_launch_speed",glm::length(h.launch)},
        {"idle_hit_step",h.step},{"idle_ko_step",zero.ko_step},{"idle_ticks_hit_to_ko",zero.ko_step-h.step},
        {"replay_policy","seat 1 idle until hit and hitstun end; then, only while offstage or hanging, the x, y, jump and special of State::bot(1) at CPU level 9; attack, heavy, grab, signature, shield and taunt dropped; no DI"},
        {"replay_cpu_level",9},{"replay_hits",int(rr.hits.size())},{"replay_launch_speed",rr.hits.empty()?0.f:glm::length(rr.hits.back().launch)},
        {"replay_hitstun_end_step",rr.stun_end},{"replay_first_input_step",rr.input_step},{"replay_steer_ticks",rr.steer},{"replay_jump_presses",rr.jumps},{"replay_special_presses",rr.specials},
        {"replay_recovered",back},{"replay_land_step",rr.land_step},{"replay_land_position",rr.land_step<0?json():json::array({rr.land.x,rr.land.y})},
        {"replay_end",rr.end},{"replay_exit_side",rr.side},{"replay_stocks_lost",rr.ko?1:0},{"verdict",back?"pass":"fail"}};
      focus_rows.push_back(rp);
      if (!back) focus_fail(r0,"no_forced_kill_at_0","fully charged release took a stock at 0% via bottom fall and the recovery replay did not return safely ("+rr.end+")");
    }
    if (dist<0) {
      json r=r0; r["percent"]=150.f;
      focus_fail(r,"charged_ko_at_150","the charged heavy never connected from 0.3 to 1.8 units ("+zero.end+")");
      continue;
    }
    const Trial t=trial(ca.profile,c.profile,side,150.f,dist,-1,true);
    json r=focus_row("charged_side",ca.profile,side,c,150.f,dist,t,full,false,true);
    focus_rows.push_back(r);
    if (t.charge<full_charge) focus_fail(r,"full_charge_reached","charge reached "+std::to_string(t.charge)+" of "+std::to_string(full_charge));
    if (!t.launch_ko) focus_fail(r,"charged_ko_at_150",t.hits.empty()?"no hit landed at 150%":t.end=="fell_bottom"?"stock lost through the bottom, not a launch":"charged hit landed and the defender survived ("+t.end+")");
  }
  const bool focus_ok=focus_failures.empty();
  std::printf("fighter_launch F rows=%zu failures=%zu\n",focus_rows.size(),focus_failures.size());
  std::fflush(stdout);

  int fail0=0,fail150=0;
  for (const auto& f:failures) (f["rule"]=="no_forced_kill_at_0"?fail0:fail150)+=1;
  const bool coverage_ok=int(attacked.size())==count && int(started_any.size())==count;
  const bool part_a=roster_ok && coverage_ok && failures.empty();

  const uint32_t base_seed=20261214u;
  const int matches=12,match_limit=60000;
  const std::array<std::array<int,2>,6> pairings{{{0,0},{0,1},{0,2},{1,1},{1,2},{2,2}}};
  const std::array<int,3> cpu_levels{5,7,9};
  const float rare_fraction=.10f;
  const int max_300=0;
  uint32_t lcg=base_seed;
  auto pick=[&](int band){
    const int lo=band*count/3,hi=(band+1)*count/3;
    lcg=lcg*1664525u+1013904223u;
    return by_weight[lo+int((lcg>>8)%uint32_t(hi-lo))];
  };
  json games=json::array(),stocks=json::array();
  std::vector<float> percents;
  int sudden_losses=0,timeouts=0,refused=0;
  float end_peak=0;
  for (int m=0;m<matches;++m) {
    const auto& pr=pairings[m%pairings.size()];
    const int p0=pick(pr[0]),p1=pick(pr[1]),level=cpu_levels[m%cpu_levels.size()];
    s.seed=base_seed+uint32_t(m)*2654435761u;
    s.rules={};
    s.arena=arena_index;
    s.choices[0]=p0; s.choices[1]=p1;
    s.levels[0]=s.levels[1]=level;
    s.start();
    json g={{"match",m},{"seed",s.seed},{"seats",json::array({s.profiles[p0].id,s.profiles[p1].id})},{"weights",json::array({s.profiles[p0].weight,s.profiles[p1].weight})},
      {"bands",json::array({pr[0],pr[1]})},{"level",level},{"stocks",s.rules.stocks},{"minutes",s.rules.minutes}};
    if (s.fighters.size()!=2) { g["end"]="start_refused"; ++refused; games.push_back(g); continue; }
    size_t seen=0;
    int steps=0;
    for (;steps<match_limit && s.screen!=Screen::Results;++steps) {
      Seat in{};
      for (int j=0;j<2;++j) in[j]=s.bot(j);
      const bool sudden=s.sudden>=0;
      s.step(in);
      for (;seen<s.losses.size();++seen) {
        const auto& l=s.losses[seen];
        stocks.push_back({{"match",m},{"seat",l.seat},{"fighter",s.profiles[s.fighters[l.seat].profile].id},{"percent",l.percent},
          {"side",l.side},{"credited",l.attacker>=0},{"tick",l.frame},{"sudden_death",sudden}});
        if (sudden) ++sudden_losses; else percents.push_back(l.percent);
      }
    }
    const bool done=s.screen==Screen::Results;
    timeouts+=!done;
    json left=json::array();
    for (const auto& f:s.fighters) { left.push_back({{"stock",f.stock},{"percent",f.percent}}); if (f.stock>0) end_peak=std::max(end_peak,f.percent); }
    g["end"]=done?"results":"step_limit"; g["steps"]=steps; g["winner"]=s.winner; g["tiebreak"]=s.sudden>=0; g["left"]=left;
    games.push_back(g);
    std::printf("fighter_launch B %d/%d %s vs %s level=%d steps=%d end=%s\n",m+1,matches,s.profiles[p0].id.c_str(),s.profiles[p1].id.c_str(),level,steps,done?"results":"step_limit");
    std::fflush(stdout);
  }
  int at200=0,at300=0;
  float peak=0;
  json buckets=json::object();
  for (float p:percents) {
    at200+=p>=200; at300+=p>=300; peak=std::max(peak,p);
    const int lo=std::min(300,int(p/50)*50);
    const std::string key=lo>=300?"300+":std::to_string(lo)+"-"+std::to_string(lo+49);
    buckets[key]=buckets.value(key,0)+1;
  }
  const int total=int(percents.size());
  const float share=total?float(at200)/total:0.f;
  const bool part_b=total>0 && refused==0 && timeouts==0 && at300<=max_300 && share<=rare_fraction;

  const bool setup_ok=setup_failures.empty();
  const bool pass=part_a && part_b && focus_ok && setup_ok;
  json picked=json::array();
  for (const auto& c:classes) picked.push_back({{"class",c.name},{"fighter",s.profiles[c.profile].id},{"name",s.profiles[c.profile].name},{"weight",s.profiles[c.profile].weight},{"why",c.why}});
  json light_band=json::array(),medium_band=json::array(),heavy_band=json::array();
  for (int k=0;k<count;++k) (k<count/3?light_band:k<2*count/3?medium_band:heavy_band).push_back(s.profiles[by_weight[k]].id);
  const bool balance_md=std::filesystem::is_regular_file(res_path("res://work/fighter-launch/balance.md"));
  const json result={{"mode","fighter_launch"},{"pass",pass},
    {"roster",{{"count",count},{"unique",unique},{"matches_fixture",expected==ids},{"ok",roster_ok}}},
    {"arena",{{"index",arena_index},{"id",arena.id},{"name",arena.name},{"blast",json::array({arena.horizontal,arena.ceiling,arena.bottom})},{"hazard",arena.hazard},
      {"centre_y",ground_y(0.f)}}},
    {"thresholds",{{"no_ko_percent",0},{"must_ko_percent",150},{"measured_percents",json::array({110,130})},
      {"must_ko_counts","stock loss through a side or top blast zone; a bottom-zone loss is not a launch KO"},
      {"forced_kill_counts","any stock loss, any zone"},
      {"rare_200_max_fraction",rare_fraction},{"max_stocks_at_300",max_300},
      {"source",std::string("0% and 150% from the brief and launch-impl-assignment.md; side/top-only KO matches balance.md; 10% rare share and 0 at 300% are ko_test choices, balance.md states none")+(balance_md?"":"; balance.md missing at run time")}}},
    {"inputs",{{"heavy","Part A rows: Input.heavy pressed for one step (uncharged tap) with x/y held that step"},
      {"finisher","focus f03_side_finisher: side tap, then a fresh Input.heavy press (x=+1) on the first step the attacker is in the heavy at frame >= follow_press_frame with no hit freeze; spacing searched until the second swing connects"},
      {"follow_press_frame",follow_frame},
      {"charged","focus charged_side: Input.heavy held from the side press until the attacker's charge reaches full_charge (or the heavy ends, or hold_cap steps), then released"},
      {"full_charge",full_charge},{"hold_cap_steps",hold_cap},{"heavy_charge_on",s.on("heavy_charge")},
      {"bury","focus f29_down_inner/outer: down tap at 0.71 (inner, gap < 1.13) and 1.6 (outer) units, evidence of which zone hit and whether it buried"},
      {"directions",json::array({"side x=+1","up y=+1","down y=-1","side_up x=+1 y=+1 (angled side, only where it stays variant 0)","side_down x=+1 y=-1 (angled side, only where it stays variant 0)"})},
      {"defender","no input: unshielded, no steering, no recovery"},
      {"recovery_replay","focus charged_side only: a 0% bottom-fall stock loss is replayed with the same attacker input; the case passes only if the charged_side_recovery_replay row has replay_recovered true; side and top losses are never replayed"},{"spacing",json::array({.71,.5,1.,1.4,.3,1.8})},
      {"settle_steps",settle},{"step_limit",limit},{"landed_after_still_steps",rest}}},
    {"weight_classes",picked},
    {"part_a",{{"pass",part_a},{"runs",rows.size()},{"failures_at_0",fail0},{"failures_at_150",fail150},{"tally",tally},
      {"coverage",{{"ok",coverage_ok},{"attacked",attacked},{"heavy_started",started_any},
        {"defended",json::array({s.profiles[classes[0].profile].id,s.profiles[classes[1].profile].id,s.profiles[classes[2].profile].id})}}},
      {"angled_unsupported",unsupported},{"setup_hit_kos",setup_kos},{"failures",failures},{"rows",rows}}},
    {"part_b",{{"pass",part_b},{"matches",matches},{"base_seed",base_seed},{"levels",cpu_levels},{"step_limit",match_limit},
      {"bands",{{"light",light_band},{"medium",medium_band},{"heavy",heavy_band}}},
      {"stocks_lost",total},{"at_200_plus",at200},{"at_300_plus",at300},{"share_200_plus",share},{"max_percent",peak},
      {"distribution",buckets},{"sudden_death_losses_excluded",sudden_losses},{"timeouts",timeouts},{"refused",refused},
      {"surviving_peak_percent",end_peak},{"games",games},{"stocks",stocks}}},
    {"focus",{{"pass",focus_ok},{"runs",focus_rows.size()},{"failures",focus_failures},{"rows",focus_rows}}},
    {"setup_checks",{{"pass",setup_ok},{"cases",json::array({"f29 down tap","f03 side tap (first swing only)"})},
      {"rule","Part A tap at the first contact spacing must connect and leave the defender alive at 150%; these rows are kept out of part_a rows, tally and ko_at_150"},
      {"focus_rules",json::array({"setup_bury_stun","setup_survives","setup_first_swing_link","finisher_ko_at_150"})},
      {"runs",setup_rows.size()},{"failures",setup_failures},{"rows",setup_rows}}},
    {"limits",json::array({"standard default arena only","centre defender only","unshielded, no steering, no recovery",
      "Part A rows are uncharged tap heavies only; multi-press finishers and charged releases are tested only in the focus section",
      "focus finisher covers f03 side heavy only; focus charge covers the side heavy of the light, medium and heavy class fighters only",
      "Part A takes the first spacing in the list that makes contact, so a stronger far or near zone of a spacing-dependent heavy is not tested there",
      "CPU sample is 12 matches, not an endurance test","Part B 200%+ share is noisy at this sample size"})}};
  std::ofstream(out)<<result.dump(1);
  std::printf("%s fighter_launch roster=%d partA=%s fail0=%d fail150=%d partB=%s focus=%s focus_failures=%zu setup=%s setup_failures=%zu stocks=%d at200=%d at300=%d max=%.1f out=%s\n",pass?"PASS":"FAIL",count,
              part_a?"pass":"fail",fail0,fail150,part_b?"pass":"fail",focus_ok?"pass":"fail",focus_failures.size(),setup_ok?"pass":"fail",setup_failures.size(),total,at200,at300,peak,out.c_str());
  return pass?0:1;
}
