if (fixture=="fighter_pad") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  struct Redirect {
    std::string path;
    explicit Redirect(std::string p):path(std::move(p)) {std::filesystem::create_directories(path);Trace::user_dir=&path;}
    ~Redirect() {Trace::user_dir=nullptr;}
  } redirect(dir+"/user");
  std::ofstream padlog(dir+"/fighter_pad.log");
  int failed=0,checked=0;
  auto verdict=[&](bool ok,const std::string& name,const std::string& detail) {
    ++checked;
    failed+=!ok;
    const std::string line=std::string(ok?"PASS":"FAIL")+" fighter_pad "+name+" "+detail;
    std::puts(line.c_str());
    std::fflush(stdout);
    padlog<<line<<"\n";
    padlog.flush();
  };
  auto act=[](Action a) {
    switch (a) {
      case Action::Neutral: return std::string("Neutral");
      case Action::Jab: return std::string("Jab");
      case Action::Tilt: return std::string("Tilt");
      case Action::Dash: return std::string("Dash");
      case Action::Heavy: return std::string("Heavy");
      case Action::Air: return std::string("Air");
      case Action::Special: return std::string("Special");
      default: return "action"+std::to_string(int(a));
    }
  };
  int hero=-1;
  for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="f01") hero=int(i);
  if (hero<0) return std::puts("FAIL fighter_pad stock fighter f01 missing from the runtime"),2;
  const auto stage=std::find_if(state.arenas.begin(),state.arenas.end(),[](const auto& a){return a.id=="observatory";});
  if (stage!=state.arenas.end()) state.arena=int(stage-state.arenas.begin());
  state.rules.cpus=1;
  state.rules.hazards=state.rules.items=false;
  state.choices[0]=hero;
  state.choices[1]=hero;
  const uint32_t seed0=state.seed;
  game.ai=false;
  std::printf("INFO fighter_pad loaded_options scheme=%d stick_tilt=%d tap_jump=%d\n",state.pad_scheme,int(state.stick_tilt),int(state.tap_jump));

  struct Pad { float lx=0,ly=0,rx=0,ry=0; uint32_t buttons=0; int right=0; } pad;
  auto feed=[&] {
    for (int k=490;k<512;++k) input.keys[k]=0;
    auto set=[&](int bit,bool on){if (on) input.keys[490+bit]=1;};
    const bool active=std::hypot(pad.lx,pad.ly)>.20f;
    set(0,active && pad.lx>.20f);
    set(1,active && pad.lx<-.20f);
    set(2,active && pad.ly<-.56f);
    set(3,active && pad.ly>.56f);
    for (int b:{4,5,6,7,8,9,10,11,17,18,19,20,21}) set(b,(pad.buttons>>b&1)!=0);
    set(12,std::abs(pad.lx)>.72f);
    pad.right=pad_stick(pad.rx,pad.ry,pad.right);
    for (int d=0;d<4;++d) set(13+d,pad.right==d+1);
  };
  bool park=true;
  glm::vec2 parked{};
  int cpu_stick=0;
  auto tick=[&] {
    feed();
    game.physics(1.f/60);
    if (state.fighters.size()<2) return;
    auto& b=state.fighters[1];
    cpu_stick+=b.prev.stick;
    if (park && state.screen==Screen::Match) {
      b.p=parked;
      b.v={};
    }
  };
  auto hold=[&](int n){for (int i=0;i<n;++i) tick();};
  auto tap=[&](int bit){pad.buttons|=1u<<bit;tick();pad.buttons&=~(1u<<bit);tick();};
  auto reset=[&](int scheme,bool tilt) {
    pad=Pad{};
    feed();
    state.pad_scheme=scheme;
    state.stick_tilt=tilt;
    state.tap_jump=true;
    state.seed=seed0;
    state.decisions={};
    state.buffered={};
    state.start();
    state.screen=Screen::Match;
    state.countdown=0;
    state.pad_prev=state.pad_block=0;
    state.pad_charge=state.pad_smash=false;
    if (state.fighters.size()<2) return false;
    const auto& ground=state.arenas[state.arena].ground;
    parked=state.fighters[0].p.x<=0?glm::vec2(ground.back().right-1.f,ground.back().end_y):glm::vec2(ground.front().left+1.f,ground.front().y);
    for (int i=0;i<180;++i) {
      const auto& a=state.fighters[0];
      if (a.grounded && a.action==Action::Neutral && !a.stun && i>4) break;
      tick();
    }
    const auto& a=state.fighters[0];
    return a.grounded && a.action==Action::Neutral;
  };
  struct Seen { int fires=0; Action action=Action::Neutral; int variant=-1,facing=0,charge=0; };
  auto watch=[&](Seen& s) {
    const auto& a=state.fighters[0];
    s.fires+=a.prev.stick;
    if (s.fires && s.action==Action::Neutral && a.action!=Action::Neutral) s.action=a.action,s.variant=a.variant,s.facing=a.facing;
    s.charge=std::max(s.charge,a.charge);
  };
  auto flick=[&](float rx,float ry,int n) {
    Seen s;
    pad.rx=rx;pad.ry=ry;
    for (int i=0;i<n;++i) tick(),watch(s);
    pad.rx=pad.ry=0;
    for (int i=0;i<3;++i) tick(),watch(s);
    return s;
  };
  auto settle=[&] {
    for (int i=0;i<150 && state.fighters[0].action!=Action::Neutral;++i) tick();
    hold(2);
  };
  auto seen=[&](const Seen& s) {
    return "fires="+std::to_string(s.fires)+" action="+act(s.action)+" variant="+std::to_string(s.variant)+" facing="+std::to_string(s.facing)+" charge="+std::to_string(s.charge);
  };
  const char* dir_name[]={"right","left","up","down"};
  const float sx[]={1,-1,0,0},sy[]={0,0,-1,1};
  const char* scheme_name[]={"classic","ultimate"};
  const int jump_bit[]={4,6};

  for (int scheme=0;scheme<2;++scheme) {
    const std::string tag=std::string(scheme_name[scheme])+" ";
    for (int tilt=0;tilt<2;++tilt) {
      const Action want=tilt?Action::Tilt:Action::Heavy;
      for (int d=0;d<4;++d) {
        const bool ready=reset(scheme,tilt!=0);
        const int f0=state.fighters[0].facing;
        const Seen s=flick(sx[d],sy[d],1);
        const int variant=d<2?0:d==2?1:2,facing=d==0?1:d==1?-1:f0;
        verdict(ready && s.fires==1 && s.action==want && s.variant==variant && s.facing==facing,
                std::string(tilt?"tilt_stick ":"smash_stick ")+tag+dir_name[d],
                "want="+act(want)+"/"+std::to_string(variant)+"/facing"+std::to_string(facing)+" ready="+std::to_string(ready)+" "+seen(s));
      }
    }

    for (int n:{30,110}) {
      const bool ready=reset(scheme,false);
      pad.rx=1;
      int charge=0,max_frame=-1,held_frame=-1;
      bool auto_fired=false;
      for (int i=0;i<n;++i) {
        tick();
        const auto& a=state.fighters[0];
        if (a.action!=Action::Heavy) continue;
        charge=std::max(charge,a.charge);
        held_frame=a.frame;
        if (a.charge>=48) {
          if (max_frame<0) max_frame=a.frame;
          else if (a.frame>max_frame+1) auto_fired=true;
        }
      }
      const bool heavy_held=state.fighters[0].action==Action::Heavy;
      pad.rx=0;
      bool released=false;
      for (int i=0;i<4;++i) {
        tick();
        const auto& a=state.fighters[0];
        released|=a.action!=Action::Heavy || a.frame>held_frame;
      }
      const std::string detail="hold="+std::to_string(n)+" ready="+std::to_string(ready)+" charge="+std::to_string(charge)+"/48 held_frame="+std::to_string(held_frame)+
        " still_heavy_at_release="+std::to_string(heavy_held)+" released_advanced="+std::to_string(released)+" auto_fired_at_max="+std::to_string(auto_fired);
      if (n==30) verdict(ready && heavy_held && charge>0 && charge<48 && released,"smash_charge_release "+tag,detail);
      else verdict(ready && charge==48 && auto_fired,"smash_charge_max "+tag,detail);
    }

    {
      const bool ready=reset(scheme,true);
      Seen held;
      pad.rx=1;
      for (int i=0;i<90;++i) tick(),watch(held);
      const Action held_action=held.action;
      pad.rx=-.9f;pad.ry=.1f;
      Seen rolled;
      for (int i=0;i<20;++i) tick(),watch(rolled);
      pad.rx=pad.ry=0;
      tick();
      settle();
      const Seen up=flick(0,-1,2);
      settle();
      const Seen again=flick(1,0,2);
      verdict(ready && held.fires==1 && held_action==Action::Tilt && rolled.fires==0 && up.fires==1 && up.action==Action::Tilt && up.variant==1 &&
              again.fires==1 && again.action==Action::Tilt && again.variant==0,"rearm_tilt "+tag,
              "held90["+seen(held)+"] rolled_without_neutral["+seen(rolled)+"] up_after_neutral["+seen(up)+"] right_after_neutral["+seen(again)+"]");
    }
    {
      const bool ready=reset(scheme,false);
      Seen held;
      pad.rx=1;
      for (int i=0;i<150;++i) tick(),watch(held);
      pad.rx=0;
      tick();
      settle();
      const Seen again=flick(1,0,1);
      verdict(ready && held.fires==1 && held.action==Action::Heavy && again.fires==1 && again.action==Action::Heavy,"rearm_smash "+tag,
              "held150["+seen(held)+"] after_neutral["+seen(again)+"]");
    }

    const char* air_case[]={"forward_air_left_reversed","back_air_left_forward","up_air_left_forward","down_air_left_forward"};
    for (int c=0;c<4;++c) {
      const bool ready=reset(scheme,false);
      const int F=state.fighters[0].facing;
      const int left=c==0?-1:1;
      pad.buttons|=1u<<jump_bit[scheme];
      hold(5);
      pad.buttons&=~(1u<<jump_bit[scheme]);
      pad.lx=float(left*F);
      for (int i=0;i<20 && state.fighters[0].grounded;++i) tick();
      hold(4);
      const bool airborne=!state.fighters[0].grounded;
      const float px0=state.fighters[0].p.x;
      const int Ff=state.fighters[0].facing;
      Seen s;
      pad.rx=c==0?float(Ff):c==1?float(-Ff):0.f;
      pad.ry=c==2?-1.f:c==3?1.f:0.f;
      tick();watch(s);
      const int facing_fire=state.fighters[0].facing;
      pad.rx=pad.ry=0;
      for (int i=0;i<8;++i) tick(),watch(s);
      const auto& a=state.fighters[0];
      const float moved=(a.p.x-px0)*left*F,drift=a.v.x*left*F;
      pad.lx=0;
      const int want=c+1;
      verdict(ready && airborne && s.fires==1 && s.action==Action::Air && s.variant==want && facing_fire==Ff && moved>0 && drift>0,
              "aerial "+tag+air_case[c],"want=Air/"+std::to_string(want)+" facing_spawn="+std::to_string(F)+" facing_before_flick="+std::to_string(Ff)+
              " facing_after_flick="+std::to_string(facing_fire)+" left_stick="+std::to_string(left*F)+" right_stick_x="+std::to_string(c==0?Ff:c==1?-Ff:0)+
              " airborne="+std::to_string(airborne)+" drift_dx="+std::to_string(moved)+" drift_vx="+std::to_string(drift)+" "+seen(s));
    }
  }

  for (int scheme=0;scheme<2;++scheme)
    for (int k=0;k<2;++k) {
      const bool ready=reset(scheme,true);
      pad.lx=1;
      hold(30);
      const auto& a=state.fighters[0];
      const float speed=a.v.x,run=state.profiles[a.profile].run;
      const bool running=a.grounded && speed>run*.8f;
      const Seen s=flick(k?-1.f:1.f,0,1);
      pad.lx=0;
      settle();
      const int facing=k?-1:1;
      verdict(ready && running && s.fires==1 && s.action==Action::Tilt && s.variant==0 && s.facing==facing,
              std::string("tilt_while_running ")+scheme_name[scheme]+" "+(k?"left":"right"),
              "want=Tilt/0/facing"+std::to_string(facing)+" ready="+std::to_string(ready)+" vx_before="+std::to_string(speed)+" run="+std::to_string(run)+
              " running="+std::to_string(running)+" "+seen(s));
    }

  {
    auto east=[&](int slow) {
      Seen s;
      const bool ready=reset(1,false);
      pad.lx=.5f;
      hold(slow);
      pad.lx=1;
      pad.buttons|=1u<<5;
      for (int i=0;i<8;++i) {
        tick();
        const auto& a=state.fighters[0];
        s.charge=std::max(s.charge,a.charge);
        if (s.action==Action::Neutral && a.action!=Action::Neutral) s.action=a.action,s.variant=a.variant,s.facing=a.facing,s.fires=ready;
      }
      pad=Pad{};
      settle();
      return s;
    };
    const Seen quick=east(1),slow=east(6);
    verdict(quick.fires && quick.action==Action::Heavy && quick.variant==0 && quick.facing==1,"ultimate_left_flick_attack_smash",
            "want=Heavy/0/facing1 lead_ticks=1 "+seen(quick));
    verdict(slow.fires && slow.action==Action::Tilt && slow.variant==0 && slow.facing==1,"ultimate_slow_stick_attack_tilt",
            "want=Tilt/0/facing1 lead_ticks=6 "+seen(slow));
  }

  {
    int taunter=-1;
    for (size_t i=0;i<state.profiles.size();++i) if (state.profiles[i].id=="f07") taunter=int(i);
    const char* taunt_name[]={"side","up"};
    const int taunt_bit[]={20,18};
    for (int t=0;t<2;++t) {
      bool ready=false;
      Seen s;
      if (taunter>=0) {
        state.choices[0]=taunter;
        ready=reset(1,false);
        pad.buttons=1u<<taunt_bit[t];
        for (int i=0;i<3;++i) {
          tick();
          const auto& a=state.fighters[0];
          if (s.action==Action::Neutral && a.action!=Action::Neutral) s.action=a.action,s.variant=a.variant,s.facing=a.facing;
        }
        pad=Pad{};
        settle();
      }
      verdict(ready && s.action==Action::Taunt && s.variant==t,std::string("dpad_taunt ultimate ")+taunt_name[t],
              "fighter=f07 found="+std::to_string(taunter>=0)+" want=Taunt/"+std::to_string(t)+" ready="+std::to_string(ready)+" "+seen(s));
    }
    state.choices[0]=hero;
  }

  {
    const bool ready=reset(0,false);
    tap(11);
    const bool paused=state.screen==Screen::Paused;
    const auto& a=state.fighters[0];
    const int ticks0=state.ticks,frame0=a.frame;
    const Action action0=a.action;
    const int selected0=state.selected;
    Seen s;
    for (int d=0;d<4;++d) {
      pad.rx=sx[d];pad.ry=sy[d];
      pad.buttons=1u<<17|1u<<18|1u<<19|1u<<20|1u<<21;
      for (int i=0;i<5;++i) tick(),watch(s);
      pad.rx=pad.ry=0;
      pad.buttons=0;
      hold(2);
    }
    const bool still=state.screen==Screen::Paused && state.selected==selected0 && state.ticks==ticks0 && state.fighters[0].frame==frame0 && state.fighters[0].action==action0 && s.fires==0;
    const bool pause_shot=shot("pause",true);
    verdict(ready && paused && still && pause_shot,"pause_isolation","paused="+std::to_string(paused)+" selected="+std::to_string(selected0)+"->"+std::to_string(state.selected)+" ticks_frozen="+std::to_string(state.ticks==ticks0)+" "+seen(s)+" shot="+std::to_string(pause_shot));

    bool found=false;
    std::string route;
    for (int i=0;i<8 && !found;++i) {
      if (state.screen==Screen::Match) tap(11);
      if (state.screen!=Screen::Paused) break;
      state.selected=i;
      tap(4);
      route+=std::to_string(i)+":"+std::to_string(int(state.screen))+" ";
      found=state.screen==Screen::Controller;
      if (!found && state.screen!=Screen::Match && state.screen!=Screen::Paused) tap(5);
    }
    const bool classic_shot=found && shot("controller_classic_smash",true);
    bool scheme_flip=false,stick_flip=false,ultimate_shot=false,tilt_shot=false;
    if (found) {
      state.selected=0;
      tap(4);
      scheme_flip=state.pad_scheme==1;
      ultimate_shot=shot("controller_ultimate_smash",true);
      pad.ly=1;
      tick();
      pad.ly=0;
      tick();
      const int row=state.selected;
      tap(4);
      stick_flip=state.stick_tilt;
      tilt_shot=shot("controller_ultimate_tilt",true);
      route+="row_after_down="+std::to_string(row)+" ";
    }
    json saved=read_json(dir+"/user/stock_platform_fighter.json");
    if (!saved.is_object()) saved=read_json(dir+"/user/ore_stock_fighter.json");
    const bool persisted=saved.is_object() && saved.value("pad_scheme",std::string())=="ultimate" && saved.value("right_stick",std::string())=="tilt";
    verdict(found && scheme_flip && stick_flip && classic_shot && ultimate_shot && tilt_shot && persisted && state.fighters[0].prev.stick==false,"controller_menu",
            "route="+route+"scheme="+std::to_string(state.pad_scheme)+" stick_tilt="+std::to_string(state.stick_tilt)+" saved_to_out_user="+std::to_string(persisted)+
            " shots="+std::to_string(classic_shot)+std::to_string(ultimate_shot)+std::to_string(tilt_shot));

    if (found) tap(5);
    const bool back_paused=state.screen==Screen::Paused;
    state.selected=0;
    pad.rx=1;
    pad.buttons|=1u<<4;
    tick();
    const bool resumed=state.screen==Screen::Match;
    Seen leak;
    bool jumped=false,attacked=false;
    for (int i=0;i<15;++i) {
      tick();watch(leak);
      const Action now=state.fighters[0].action;
      jumped|=!state.fighters[0].grounded;
      attacked|=now==Action::Special || now==Action::Jab || now==Action::Tilt || now==Action::Heavy || now==Action::Air;
    }
    pad.rx=0;
    pad.buttons=0;
    hold(3);
    settle();
    const Seen after=flick(1,0,2);
    verdict(back_paused && resumed && leak.fires==0 && !jumped && !attacked && after.fires==1 && after.action==Action::Tilt,"resume_isolation",
            "back_to_pause="+std::to_string(back_paused)+" resumed="+std::to_string(resumed)+" scheme="+std::to_string(state.pad_scheme)+" held_stick_and_south_after_resume["+seen(leak)+"] jumped="+std::to_string(jumped)+
            " attacked="+std::to_string(attacked)+" fresh_flick["+seen(after)+"]");
  }

  {
    park=false;
    auto same=[](const Input& x,const Input& y) {
      return x.x==y.x && x.y==y.y && x.jump==y.jump && x.attack==y.attack && x.heavy==y.heavy && x.special==y.special && x.shield==y.shield &&
             x.grab==y.grab && x.signature==y.signature && x.walk==y.walk && x.taunt==y.taunt && x.cycle==y.cycle && x.stick==y.stick;
    };
    auto cpu_run=[&](int scheme,bool tilt) {
      std::vector<Input> seq;
      reset(scheme,tilt);
      for (int i=0;i<150;++i) tick(),seq.push_back(state.fighters[1].prev);
      return seq;
    };
    const auto a1=cpu_run(0,false),b1=cpu_run(1,true),a2=cpu_run(0,false);
    auto equal=[&](const std::vector<Input>& x,const std::vector<Input>& y) {
      if (x.size()!=y.size()) return false;
      for (size_t i=0;i<x.size();++i) if (!same(x[i],y[i])) return false;
      return true;
    };
    int active=0;
    for (const auto& in:a1) active+=in.x!=0 || in.jump || in.attack || in.heavy || in.special;
    const bool repeat=equal(a1,a2),options=equal(a1,b1);
    verdict(repeat && options && active>0,"cpu_options_isolation","cpu_ticks=150 cpu_active_ticks="+std::to_string(active)+" baseline_repeat_same="+std::to_string(repeat)+
            " classic_smash_vs_ultimate_tilt_same="+std::to_string(options));

    reset(0,false);
    Seen mine;
    int cpu_fire=0;
    for (int k=0;k<4;++k) {
      pad.lx=1;
      pad.rx=sx[k];pad.ry=sy[k];
      for (int i=0;i<4;++i) tick(),watch(mine),cpu_fire+=state.fighters[1].prev.stick;
      pad.rx=pad.ry=0;
      for (int i=0;i<30;++i) tick(),watch(mine),cpu_fire+=state.fighters[1].prev.stick;
    }
    pad=Pad{};
    hold(2);
    verdict(mine.fires>=1 && cpu_fire==0 && cpu_stick==0 && state.fighters.size()==2,"cpu_seat_isolation",
            "player_fires="+std::to_string(mine.fires)+" cpu_stick_ticks_this_run="+std::to_string(cpu_fire)+" cpu_stick_ticks_whole_run="+std::to_string(cpu_stick)+
            " seats="+std::to_string(state.fighters.size()));
  }

  const std::string line=std::string(failed?"FAIL":"PASS")+" fighter_pad checks="+std::to_string(checked)+" failed="+std::to_string(failed);
  std::puts(line.c_str());
  padlog<<line<<"\n";
  return failed?1:0;
}
