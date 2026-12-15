// Input-driven footage, separate from static pose captures. One ordinary full
// match and a targeted sequence of player commands per staged fighter.
if (fixture=="fighter_proof") {
  using PlatformFight::Action;
  using PlatformFight::Input;
  if (state.profiles.size()!=2 && !(state.profiles.size()==1 && state.profiles.front().mario))return 2;
  const auto& p=state.profiles.back();
  const auto arena=std::find_if(state.arenas.begin(),state.arenas.end(),[](const auto& a){return a.id=="observatory";});
  if (arena==state.arenas.end()) return 2;
  state.arena=int(arena-state.arenas.begin());
  state.rules.cpus=1; state.rules.hazards=state.rules.items=false;
  state.rules.stocks=1; state.rules.minutes=3;
  state.choices[0]=int(state.profiles.size())-1; state.choices[1]=0;
  state.levels[0]=6;state.levels[1]=5;
  // A diagnostic checks state only. It cannot produce the match or media required for review.
  const bool diagnostic=std::filesystem::path(dir).filename()=="diagnostic";
  int failures=0,frames=0;
  std::ofstream log(dir+"/clocks.tsv"),audio(dir+"/events.tsv");
  log<<"frame\tsequence\ttick\taction\tvariant\tmove_frame\tinput_x\tinput_y\tbuttons\tpercent\thits\tcharge\tmeter\tx\ty\n";
  if (!audio || !log) return 2;
  auto capture=[&](const std::string& name,int j,const Input& cmd,bool hud) {
    const auto& f=state.fighters[0];
    log<<frames<<'\t'<<name<<'\t'<<j<<'\t'<<int(f.action)<<'\t'<<f.variant<<'\t'<<f.frame<<'\t'<<cmd.x<<'\t'<<cmd.y<<'\t'
       <<cmd.jump<<cmd.attack<<cmd.heavy<<cmd.special<<cmd.grab<<cmd.shield<<cmd.signature<<'\t'
       <<state.fighters[1].percent<<'\t'<<f.hits<<'\t'<<f.charge<<'\t'<<f.meter<<'\t'<<f.p.x<<'\t'<<f.p.y<<'\n';
    if (j%2) return true;
    char path[80];std::snprintf(path,sizeof(path),"frame_%04d",frames++);
    return diagnostic || shot(path,false,false,!hud);
  };
  auto cue=[&](const std::string& id){audio<<frames<<"\t"<<id<<"\n";};
  auto result=[&](bool ok,const std::string& name){
    failures+=!ok;
    const auto& f=state.fighters[0];
    std::printf("%s %s %s end=%d hits=%d damage=%.2f dealt=%.2f\n",ok?"PASS":"FAIL",p.id.c_str(),name.c_str(),frames,f.hits,state.fighters[1].percent,f.dealt);
    std::fflush(stdout);
  };
  // First verify each of the four pad directions via the real player bindings.
  if (p.id=="f22" || p.id=="f50" || p.id=="f54" || p.id=="f55" || p.id=="f56" || p.id=="f57" || p.id=="f58" || p.id=="f59" || p.id=="f60" || p.id=="f60e" || p.mario || p.kong || p.flutter || p.starfloat || p.id=="f07" || p.id=="f08" || p.id=="f10" || p.id=="f11" || p.id=="f13" || p.id=="f14" || p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f23" || p.id=="f25e" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f04" || p.id=="f78" || p.id=="f77" || p.id=="f76" || p.id=="f75" || p.id=="f74" || p.id=="f73" || p.id=="f72" || p.id=="f71" || p.id=="f70" || p.id=="f69" || p.id=="f68" || p.id=="f67" || p.relic() || p.id=="f65" || p.id=="f64" || p.id=="f63" || p.id=="f62" || p.id=="f61" || p.customizable) for (int i=0;i<3;++i) {
    state.start();state.screen=Screen::Match;state.countdown=0;
    input.keys[SDL_SCANCODE_1+i]=1;
    game.physics(1.f/60);
    const auto& f=state.fighters[0];
    result(f.action==Action::Taunt && f.variant==i,"taunt_key_"+std::to_string(1+i));
    input.keys[SDL_SCANCODE_1+i]=0;
    game.physics(1.f/60);
  }
  for (int i=0;i<4;++i) {
    state.start();state.screen=Screen::Match;state.countdown=0;
    input.keys[490]=i==1;input.keys[492]=i==2;input.keys[493]=i==3;input.keys[495]=1;
    game.physics(1.f/60);
    const auto& f=state.fighters[0];
    result(f.action==Action::Special && f.variant==i,"pad_special_"+std::to_string(i));
    input.keys[490]=input.keys[492]=input.keys[493]=input.keys[495]=0;
    game.physics(1.f/60);
  }
  state.start();state.screen=Screen::Match;state.countdown=0;
  input.mouse_buttons=4;
  PlatformFight::pointer(game,input,true);
  game.physics(1.f/60);
  result(state.fighters.front().action==Action::Special,"right_click");
  input.mouse_buttons=0;PlatformFight::pointer(game,input,true);
  state.sound=cue;
  std::vector<std::string> groups={"combo","dash","tilt_forward","tilt_up","tilt_down","smash_side","smash_up","smash_down",
    "air_neutral","air_forward","air_back","air_up","air_down","throw_forward","throw_back","throw_up","throw_down",
    "neutral","side","up","down","gimmick","signature","defense","ledge","pummel"};
  if (p.customizable) {
    for (int k=0;k<4;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      input.keys[SDL_SCANCODE_4+k]=1;game.physics(1.f/60);
      result(state.fighters[0].selection[k]==1,"selection_key_"+std::to_string(4+k));
      input.keys[SDL_SCANCODE_4+k]=0;game.physics(1.f/60);
    }
  }
  // Tall upward moves need a clear view of the full path in the scripted reel.
  for (int i=0;i<int(groups.size());++i) {
    state.start(); state.screen=Screen::Match;state.countdown=0;
    const auto& mode=groups[i];
    auto& f=state.fighters[0];auto& foe=state.fighters[1];
    float distance=i==1?1.48f:i==17?(p.armored()?3.f:1.55f):i==18?1.2f:i==19?.71f:i==20?.9f:i==21?(p.armored()?3.1f:6.f):i==22?(p.armored()?3.f:1.22f):i==23?5.f:.71f;
    if (i==10) distance=-distance;
    if (p.custom() && i==21) distance=1.22f;
    if(p.id=="f60e"){
      if(i==17)distance=2.22f;
      if(i==18 || i==20 || i==22)distance=.81f;
      if(i==21)distance=1.06f;
    }
    if(p.id=="f60"){
      if(i==17 || i==21)distance=2.22f;
      if(i==18 || i==20 || i==22)distance=.81f;
    }
    if(p.id=="f59"){
      if(i==17)distance=1.47f;
      if(i==18)distance=1.85f;
      if(i==19)distance=2.f;
      if(i==20)distance=3.7f;
      if(i==21)distance=2.32f;
    }
    if(p.id=="f58" && i==20)distance=1.87f;
    if(p.id=="f57" && (i==18 || i==21))distance=.74f;
    if(p.id=="f56") {
      if(i==17 || i==21)distance=2.f;
      if(i==18)distance=1.88f;
      if(i==20)f.percent=34;
    }
    if(p.id=="f55") {
      if(i==18)distance=3.11f;
      if(i==21)distance=2.2f;
      if(i==22)distance=2.4f;
    }
    if (p.id=="f54") {
      if(i==17 || i==18)distance=2.94f;
      if(i==21)distance=3.6f;
      if(i==22)distance=4.6f;
    }
    if (p.id=="f52") {
      if(i==21) {f.selection[0]=2;distance=.85f;}
      if(i==20) distance=.74f;
      if(i==22) distance=3.5f;
    }
    if (p.id=="f51" && i==21) distance=3.96f;
    if (p.id=="f50") {
      if (i==17 || i==21) distance=2.5f;
      if (i==18) distance=2.74f;
      if (i==20) distance=.73f;
    }
    if (p.id=="f22") {
      if (i==17 || i==21) distance=3.15f;
      if (i==18) distance=2.35f;
      if (i==20) distance=2.1f;
      if (i==19) f.grounded=false;
      if (i>=13 && i<=16) distance=1.46f;
    }
    f.p={-.5f*distance,p.id=="f22" && i==19?.98f:0.f};foe.p={.5f*distance,0};
    f.facing=1;foe.facing=distance<0?1:-1;
    if(p.id=="f61" && (i==19 || i==22)){f.p.x-=7.85f;foe.p.x-=7.85f;}
    if (i==1) f.v.x=p.run;
    if (i>=8 && i<=12) {f.grounded=false;f.p.y=.88f;f.v.y=1.1f;}
    if(p.id=="f53" && i==11) {
      f.v.y=4.12f;
      foe.grounded=false;foe.p.y=1.63f;foe.v.y=1.6f;
    }
    if(p.id=="f54" && (i==8 || i==11)) {f.v.y=4.2f;foe.grounded=false;foe.p.y=1.28f;foe.v.y=2.32f;}
    if(p.id=="f60" && i==11){f.v.y=3.7f;foe.grounded=false;foe.p.y=1.18f;foe.v.y=1.91f;}
    if(p.id=="f59" && (i==11 || i==12)){f.v.y=4.1f;foe.grounded=false;foe.p.y=1.21f;foe.v.y=1.96f;}
    if(p.id=="f58" && i==12){f.v.y=4.1f;foe.grounded=false;foe.p.y=1.21f;foe.v.y=1.96f;}
    if(p.id=="f55" && i==12)f.v.y=3.2f;
    if (p.id=="f52" && i==12) f.v.y=2.65f;
    if (p.id=="f50" && i==11) f.v.y=2.55f;
    if (i==22) f.meter=100;
    if (i==24) {f.grounded=false;f.hang=-1;f.p={arena->ground.front().left,-p.height*.61f};foe.p.x=4;}
    if(p.id=="f61" && i==20){f.art_time=850;f.halo_target.x=100;}
    if(p.id=="f61" && i==11){f.v.y=3.7f;foe.grounded=false;foe.p.y=1.18f;foe.v.y=1.91f;}
    if(p.id=="f62"){
      if(i==12){f.p.y=2.05f;f.v.y=0;foe.p.y=1.02f;foe.v.y=2;foe.grounded=false;}
      if(i==11){f.v.y=3;foe.grounded=false;foe.p.y=1.18f;foe.v.y=1.91f;}
      if(i==19 || i==22){f.p.x-=7.8f;foe.p.x-=7.8f;}
      if(i==17 || i==21 || i==22)foe.p.x=f.p.x+.9f;
      if(i==20)foe.p.x=f.p.x+.71f;
    }
    if(p.id=="f63"){
      if(i==17 || i==21)foe.p.x=f.p.x+2.22f;
      if(i==19 || i==22){f.p.x-=7.82f;foe.p.x-=7.82f;}
      if(i==20 || i==22)foe.p.x=f.p.x+.7f;
      if(i==9 || i==11 || i==12){
        f.v.y=5.8f;foe.grounded=false;foe.p.y=1.09f;foe.v.y=5.7f;
      }
    }
    if(p.id=="f64"){
      if(i==17)foe.p.x=f.p.x+1.93f;
      if(i==20)foe.p.x=f.p.x+.85f;
      if(i==19){f.p.x=-8;foe.p.x=-7.26f;}
      if(i==21)foe.p.x=f.p.x+1.34f;
      if(i==11 || i==12){f.v.y=5.1f;foe.grounded=false;foe.p.y=1.08f;foe.v.y=4.8f;}
    }
    if(p.id=="f65"){
      if(i==22){f.p.x-=2.53f;foe.p.x-=2.53f;}
      if(i==17 || i==21)foe.p.x=f.p.x+2;
      if(i==20)foe.p.x=f.p.x+2.35f;
      if(i>=8 && i<=12){f.v.y=5.1f;foe.grounded=false;foe.p.y=1.08f;foe.v.y=4.8f;}
    }
    if(p.relic()){
      if(i==17)foe.p.x=f.p.x+4.62f;
      if(i==18)foe.p.x=f.p.x+1.61f;
      if(i==20)foe.p.x=f.p.x+1.55f;
      if(i>=8 && i<=12){f.v.y=5.4f;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5.3f;}
      if(i==19){f.p.x=-8;foe.p.x=-7.28f;}
      if(i==21)foe.p.x=f.p.x+1.5f;
      if(i==22){f.p.x-=1.5f;foe.p.x-=1.5f;}
    }
    if(p.id=="f67"){
      if(i==17 || i==18)foe.p.x=f.p.x+2.f;
      if(i==21)foe.p.x=f.p.x+6.4f;
      if(i==19){f.p.x=-8;foe.p.x=-7.26f;}
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==22){f.p.x-=2.39f;foe.p.x-=2.39f;}
    }
    if(p.id=="f68"){
      if(i==17 || i==21)foe.p.x=f.p.x+2.86f;
      if(i==18)foe.p.x=f.p.x+3.56f;
      if(i==19){f.p.x=-8;foe.p.x=-7.22f;}
      if(i>=8 && i<=12){f.v.y=5.3f;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5.3f;}
      if(i==22){f.p.x-=1.52f;foe.p.x-=1.52f;}
    }
    if(p.id=="f69"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i>=1 && i<=22 && i!=10)foe.p.x=f.p.x+.82f;
      if(i==10)foe.p.x=f.p.x-.85f;
      if(i==19){f.p.x=-8;foe.p.x=-7.3f;}
      if(i==22){f.p.x=-7.1f;foe.p.x=-6.27f;}
    }
    if(p.id=="f70"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==17)foe.p.x=f.p.x+1.96f;
      if(i==19){f.p.x=-8;foe.p.x=-7.29f;}
      if(i==21)foe.p.x=f.p.x+4.48f;
      if(i==22){f.p.x=-8.78f;foe.p.x=-8.03f;}
    }
    if(p.id=="f71"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==18)foe.p.x=f.p.x+2.63f;
      if(i==20)foe.p.x=f.p.x+.88f;
      if(i==21){f.rebellion=97;foe.p.x=f.p.x+.85f;}
      if(i==22){f.p.x=-8.47f;foe.p.x=-7.72f;}
    }
    if(p.id=="f72"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==1)foe.p.x=f.p.x+1.69f;
      if(i==17 || i==21)foe.p.x=f.p.x+1.87f;
      if(i==20)state.ticks=60;
      if(i==18 || i==20)foe.p.x=f.p.x+.83f;
      if(i==19){f.p.x=-8;foe.p.x=-7.27f;}
    }
    if(p.id=="f73"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==17 || i==21)foe.p.x=f.p.x+1.84f;
      if(i==18){f.p.x=-3.43f;foe.p.x=-2.33f;state.ticks=60;}
      if(i==19){f.p.x=-6.5f;foe.p.x=-5.3f;}
      if(i==20)foe.p.x=f.p.x-2.36f;
    }
    if(p.id=="f74"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==17)foe.p.x=f.p.x+2.23f;
      if(i==18 || i==20)foe.p.x=f.p.x+1.04f;
      if(i==19){f.p.x=-6.5f;foe.p.x=-5.76f;}
      if(i==21){foe.p.x=f.p.x+1.13f;f.percent=100;state.ticks=60;}
    }
    if(p.id=="f75"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==17 || i==21)foe.p.x=f.p.x+2.47f;
      if(i==18)foe.p.x=f.p.x+2.35f;
      if(i==19){f.p.x=-6.5f;foe.p.x=-5.65f;}
      if(i==20)foe.p.x=f.p.x+1.17f;
    }
    if(p.id=="f76"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==17 || i==18 || i==21 || i==2 || i==5)foe.p.x=f.p.x+1.51f;
    }
    if(p.id=="f77"){
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==17)foe.p.x=3;
      if(i==19){f.p.x=-6;foe.p.x=-5.15f;}
      if(i==21){state.ticks=60;f.bench.table=f.p+glm::vec2(.84f,0);f.bench.stock[5]=1;foe.p.x=3;}
    }
    if(p.id=="f78"){
      state.ticks=60;
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==12){f.p.y=1.55f;foe.p.y=0;foe.grounded=true;foe.v.y=0;foe.p.x=f.p.x+.91f;}
      if(i==17 || i==18 || i==21)foe.p.x=f.p.x+2.54f;
      if(i==19){f.p.x=-6;foe.p.x=-5.12f;}
      if(i==20)foe.p.x=f.p.x+1.02f;
    }
    if(p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f23" || p.id=="f25e" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f14" || p.id=="f13" || p.id=="f11" || p.id=="f10" || p.id=="f08" || p.id=="f07" || p.starfloat){
      state.ticks=60;
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;f.p.y=foe.p.y=i==12?1.25f:1.06f;foe.v.y=5;}
      if(i==19){f.p.x=-6;foe.p.x=-5.29f;}
      if(i==18 || i==20)foe.p.x=f.p.x+.73f;
    }
    if(p.id=="f23"){
      if(i==18)foe.p.x=f.p.x+1.42f;
      if(i==20)foe.p.x=f.p.x+1.28f;
      if(i==21)foe.p.x=f.p.x-.87f;
      if(i==22)foe.p.x=f.p.x+1.52f;
    }
    if(p.id=="f48"){
      if(i==17 || i==21 || i==18)foe.p.x=f.p.x+3.18f;
      if(i==19){f.p.x=-8;foe.p.x=-5;}
      if(i==20)foe.p.x=f.p.x+4.3f;
      if(i==22)foe.p.x=f.p.x+1.42f;
      if(i>=8 && i<=12){f.v.y=5.3f;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5.3f;}
    }
    if(p.id=="f45"){
      if(i==17 || i==21)foe.p.x=f.p.x+2.86f;
      if(i==18)foe.p.x=f.p.x+1.82f;
      if(i==19){f.p.x=-8;foe.p.x=-6;}
      if(i==20)foe.p.x=f.p.x+1.11f;
      if(i>=8 && i<=12){f.v.y=5.3f;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5.3f;}
      if(i==22)foe.p.x=f.p.x+1.4f;
    }
    if(p.id=="f43"){
      if(i==1)foe.p.x=f.p.x+1.99f;
      if(i==17 || i==21)foe.p.x=f.p.x+3.2f;
      if(i==18)foe.p.x=f.p.x+1.65f;
      if(i==20)foe.p.x=f.p.x+2.57f;
      if(i==22)foe.p.x=f.p.x+2.03f;
    }
    if(p.id=="f40"){
      if(!i)foe.p.x=f.p.x+.79f;
      if(i==18)foe.p.x=f.p.x+2.07f;
      if(i==19){f.p.x=-8;foe.p.x=-6.34f;}
      if(i==22){f.p.x=-7;foe.p.x=-6.08f;}
    }
    if(p.id=="f38"){
      if(i==2)foe.p.x=f.p.x+1.16f;
      if(i==18)foe.p.x=f.p.x+2.94f;
      if(i==17 || i==21)foe.p.x=f.p.x+3.86f;
      if(i==19){f.p.x=-8;foe.p.x=-7.29f;}
      if(i==22){f.p.x=0;foe.p.x=1.43f;}
    }
    if(p.id=="f35"){
      if(i==2 || i==8)foe.p.x=f.p.x+1.18f;
      if(i==10)foe.p.x=f.p.x-1.35f;
      if(i==17 || i==21)foe.p.x=f.p.x+1.48f;
      if(i==19){f.p.x=-8;foe.p.x=-7.29f;}
      if(i==22){f.p.x=-6;foe.p.x=-4.47f;}
    }
    if(p.id=="f33"){
      if(i==17 || i==21)foe.p.x=f.p.x+1.19f;
      if(i==19){f.p.x=-8;foe.p.x=-7.29f;}
      if(i==22){f.p.x=-6;foe.p.x=-4.47f;}
    }
    if(p.id=="f31"){
      if(i==17 || i==21)foe.p.x=f.p.x+1.19f;
      if(i==18)foe.p.x=f.p.x+3.74f;
      if(i==19){f.p.x=-8;foe.p.x=-7.26f;}
      if(i==22){f.p.x=-8;foe.p.x=-7.22f;}
    }
    if(p.id=="f29"){
      if(i==17 || i==21)foe.p.x=f.p.x+2.4f;
      if(i==18)foe.p.x=f.p.x+2.45f;
      if(i==19){f.p.x=-8;foe.p.x=-7.23f;}
      if(i==20)foe.p.x=f.p.x+1.72f;
      if(i==22){f.p.x=-8;foe.p.x=-7.23f;}
    }
    if(p.id=="f27"){
      if(i==20)foe.p.x=f.p.x+3.05f;
      if(i==21)foe.p.x=f.p.x+.73f;
      if(i==19){f.p.x=-8;foe.p.x=-7.24f;}
    }
    if(p.id=="f25e"){
      if(i==17 || i==21)foe.p.x=f.p.x+1.19f;
      if(i==22){f.p.x=-8;foe.p.x=f.p.x+2.53f;}
    }
    if(p.id=="f21e"){
      if(i==17 || i==21)foe.p.x=f.p.x+1.19f;
      if(i==22)foe.p.x=f.p.x+4.8f;
    }
    if(p.id=="f20"){
      if(i==4)foe.p.x=f.p.x+.48f;
      if(i==17)foe.p.x=f.p.x+2.75f;
      if(i==20)foe.p.x=f.p.x+2.13f;
      if(i==21)foe.p.x=f.p.x+3.58f;
      if(i==9){f.p.x=-8;foe.p.x=-7.26f;f.p.y=foe.p.y=1.28f;f.v.y=foe.v.y=6;f.grounded=foe.grounded=false;}
    }
    if(p.id=="f18"){
      if(i==4 || i==5)foe.p.x=f.p.x+1.03f;
      if(i==17)foe.p.x=f.p.x+1.64f;
      if(i==21)foe.p.x=f.p.x+3.58f;
      if(i==22)foe.p.x=f.p.x+2.32f;
    }
    if(p.id=="f16"){
      if(i==17 || i==18 || i==20 || i==21)foe.p.x=f.p.x+1.43f;
    }
    if(p.id=="f15"){
      if(i==17)foe.p.x=f.p.x+1.61f;
      if(i==18 || i==19 || i==20)foe.p.x=f.p.x+.78f;
      if(i==21){f.duo.lost=true;foe.p.x=f.p.x+3;}
    }
    if(p.id=="f14"){
      if(i==19 || i==20){f.p.x=0;foe.p.x=.72f;}
      if(i==21)foe.p.x=f.p.x+.94f;
    }
    if(p.id=="f13"){
      if(i==17 || i==21)foe.p.x=f.p.x+.71f;
      if(i==20){foe.p.x=f.p.x+2.1f;state.seed=52;}
      if(i==19){f.p.x=0;foe.p.x=.72f;}
    }
    if(p.id=="f11"){
      if(i==21)foe.p.x=f.p.x-1.12f;
      if(i==17)foe.p.x=f.p.x+1.17f;
    }
    if(p.id=="f10"){
      if(i==19){f.grounded=false;f.p={0,2.24f};foe.p.x=f.p.x+3.42f;}
      if(i==21)foe.p.x=f.p.x+3.16f;
    }
    if(p.id=="f08"){
      if(i==22 || i==21)foe.p.x=f.p.x+.72f;
      if(i==19){f.p.x=-6;foe.p.x=-5.28f;}
    }
    if(p.flutter){
      state.ticks=60;
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==12)f.p.y=foe.p.y=2.1f;
      if(i==19){f.p.x=-3.1f;foe.p.x=1.42f;}
      if(i==18)foe.p.x=f.p.x+1.63f;
      if(i==20)foe.p.x=f.p.x+.67f;
    }
    if(p.id=="f04"){
      state.ticks=60;
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==18)foe.p.x=f.p.x+3;
      if(i==20)foe.p.x=f.p.x+.78f;
      if(i==19){f.p.x=-6;foe.p.x=-5.29f;}
    }
    if(p.kong){
      state.ticks=60;
      if(i==17 || i==21)foe.p.x=f.p.x+1.01f;
      if(i==5 || i==7)foe.p.x=f.p.x+1.36f;
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
    }
    if(p.mario){
      state.ticks=60;
      if(i>=8 && i<=12){f.v.y=5;foe.grounded=false;foe.p.y=1.06f;foe.v.y=5;}
      if(i==18 || i==20 || i==21 || i==22)foe.p.x=f.p.x+1.19f;
      if(i==19){f.p.x=-6;foe.p.x=-5.27f;}
    }
    const int n=p.id=="f48" && (i==17 || i==18 || i==19 || i==20 || i==21 || i==22)?(i==22?202:128):p.id=="f45" && (i==17 || i==18 || i==19 || i==20 || i==21 || i==22)?(i==22?202:128):p.id=="f43" && (i==18 || i==19 || i==20 || i==21 || i==22)?(i==22?202:128):p.id=="f40" && (i==18 || i==21 || i==22)?(i==22?192:111):p.id=="f38" && (i==21 || i==22)?(i==21?130:180):p.id=="f35" && (i==21 || i==22)?(i==21?144:180):p.id=="f33" && (i==21 || i==22)?(i==21?116:180):p.id=="f31" && (i==20 || i==17 || i==6)?112:p.id=="f27" && (i==18 || i==22 || i==16)?(i==22?198:121):p.id=="f25e" && i==18?121:p.id=="f23" && i==17?123:p.id=="f21e" && i==18?121:p.id=="f20" && i==19?151:p.id=="f16" && i==22?242:p.id=="f15" && i==3?98:p.id=="f11" && i==0?171:(p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f23" || p.id=="f25e" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f14" || p.id=="f13" || p.id=="f11" || p.id=="f10" || p.id=="f08" || p.id=="f07" || p.starfloat)?(i==25?36:i==22?158:i==0?132:i==21?143:i==19 || i==12?108:68):p.flutter?(i==25?36:i==22?157:i==17?112:i==12?100:i>=18?94:66):p.id=="f04"?(i==25?36:i==22?166:i==21?110:i==0?65:i>=17 || i==6 || i==9 || i==11?84:62):p.kong?(i==21?301:i==22?291:i==13?102:i==25?36:i==0?68:88):p.mario && i==25?36:p.mario && (i==12 || i==19 || i==22)?(i==22?152:88):p.id=="f78" && i==25?36:p.id=="f78" && i>=17 && i<=22?(i==18?180:i==21?179:i==22?158:91):p.id=="f77"?(i==25?36:i==22?162:i==20?139:i==6?116:i==4 || i==7?81:i==23?68:i==24?58:i==19?91:i==18?88:i>=13?68:52):p.id=="f76" && i==25?36:p.id=="f76" && i==22?213:p.id=="f75" && i==25?36:p.id=="f75" && (i==6 || i==8)?78:p.id=="f75" && i>=17 && i<=22?(i==22?151:112):p.id=="f74" && i==25?36:p.id=="f74" && i>=17 && i<=22?(i==22?158:104):p.id=="f73" && (i==6 || i==8)?80:p.id=="f73" && i==25?36:p.id=="f73" && i>=17 && i<=22?(i==22?154:i==21?156:91):p.id=="f72" && i==25?36:p.id=="f72" && i>=17 && i<=22?(i==22?148:138):p.id=="f71" && i==25?36:p.id=="f71" && i>=17 && i<=22?(i==18?294:i==22?182:118):p.id=="f70" && i==25?36:p.id=="f70" && i>=17 && i<=22?(i==22?164:148):p.id=="f69" && i==25?36:p.id=="f69" && i>=17 && i<=22?(i==22?176:135):p.id=="f68" && i==25?36:p.id=="f68" && i>=17 && i<=22?(i==22?167:126):p.id=="f67" && i==25?36:p.id=="f67" && i>=17 && i<=22?(i==22?149:123):p.relic() && i==25?36:p.relic() && (i<2 || i>=17 && i<=22)?(i==22?145:122):p.relic() && (i==8 || i==4)?71:p.id=="f65" && i==25?36:p.id=="f65" && i>=17 && i<=22?(i==21?152:i==22?159:99):p.id=="f64" && i==25?36:p.id=="f64" && i==22?274:p.id=="f64" && (i>=17 && i<=21 || i==11 || i==7)?(i==19 || i==21?131:88):p.id=="f63" && i==25?36:p.id=="f63" && (i==2 || i==9 || i==12 || i>=17 && i<=22)?(i==22?193:i==21?139:96):p.id=="f62" && i==25?36:p.id=="f62" && (i==1 || i==12 || (i>=17 && i<=22))?(i==22?168:i==21?139:100):p.id=="f61" && i==25?36:p.id=="f61" && i==22?201:p.id=="f61" && (i==18 || i==19 || i==21 || i==5)?103:p.id=="f60e" && i==25?36:p.id=="f60e" && i==22?152:p.id=="f60" && i==25?36:p.id=="f60" && (i==11 || i==21 || i==22)?111:p.id=="f59" && i==25?36:p.id=="f59" && i==22?120:p.id=="f59" && (i>=5 && i<=7 || i==11 || i==12 || i==18 || i==20)?80:p.id=="f58" && i==25?36:p.id=="f58" && i==12?72:p.id=="f58" && (i==1 || i==16 || (i>=5 && i<=7))?96:p.id=="f57" && (i==22 || i==7)?(i==22?154:83):p.id=="f56" && (i==22 || i==21 || i==18)?(i==22?203:i==21?128:98):p.id=="f55" && (i==22 || i==19 || i==12 || i==1)?(i==19?181:i==22?127:68):p.id=="f54" && (i==8 || i==11 || i==3 || i==18 || i==22)?(i==22?148:78):p.id=="f53" && (i==5 || i==11)?76:(p.id=="f22" || p.customizable) && i==22?136:p.id=="f51" && i==18?96:i==0?94:i==21?106:i==22?86:i==19?90:i==23?68:i==24?58:i>=13&&i<=16?68:i==25?46:i>=17?60:i>=5&&i<=7?56:42;
    float initial_x=foe.p.x,peak_push=0;
    int started=0,maxcharge=0,chain=0,jumps=0;
    int clay_hits=0;bool clay_values=true;
    float rise=0;
    bool shield=false,rolled=false,held=false,air=false,pulled=false,launched=false,fluttered=false;
    for (int j=0;j<n;++j) {
      std::array<Input,8> in{};
      auto& c=in[0];
      if (i==0) {
        c.attack=j==3 || j==32 || j==61;
        if (j>22 && foe.p.x-f.p.x>.91f && !c.attack) c.x=1;
      }
      if (i>=1 && i<=12 && j==(i==1||i>=8?0:4)) {
        c.attack=i<=4||i>=8; c.heavy=!c.attack;
        c.x=i==1||i==2||i==5||i==9?1:i==10?-1:0;
        c.y=i==3||i==6||i==11?1:i==4||i==7||i==12?-1:0;
      }
      if ((i>=13&&i<=16)||i==25) {
        c.grab=j==3;
        if (i==25) c.attack=j==17||j==31;
        else if(j==20) {c.x=i==13?1:i==14?-1:0;c.y=i==15?1:i==16?-1:0;}
      }
      if (i>=17&&i<=20&&j==5) {c.special=true;c.x=i==18;c.y=i==19?1:i==20?-1:0;}
      if(p.id=="f68" && i==0){c.attack=j==3;c.x=0;}
      if(p.id=="f67" && i==20 && j==12)in[1].attack=true;
      if(p.relic() && i==4 && j==19)c.attack=true;
      if(p.id=="f65" && i==18 && j==39)c.jump=true;
      if(p.id=="f64" && i==18 && j==38)c.jump=true;
      if(p.id=="f63"){
        if((i==2 || i==9) && (j==15 || j==27))c.attack=true;
        if(i==18 && j==21)c.special=true;
        if(i==20 && j==12)in[1].attack=true;
        if(i==22){
          if(j==19){c.heavy=true;c.x=1;}
          if(f.action==Action::Signature && f.chain_target>=0)c.attack=j%2;
        }
      }
      if(p.id=="f62"){
        if(i==18 && j==31)c.x=1;
        if(i==20 && j==13)in[1].attack=true;
      }
      if(p.id=="f61"){
        if(i==18 && (j==18 || j==28))c.special=true;
        if(i==19 && j==36)c.special=true;
        if(i==21){c.special=j==4;c.y=j==4?-1:0;c.shield=j==86;}
      }
      if(p.id=="f59" && i==18 && j==31)c.special=true;
      if (i==20 && (p.id=="f50" || p.id=="f52" || p.id=="f54" || p.id=="f57")) in[1].attack=j==12;
      if (i==21) {
        if(p.relic()){c.special=j==5;c.x=j>=3 && j<=5;}
        else if(p.id=="f64"){c.special=j>=4 && j<68;c.y=j==4?-1:0;}
        else if(p.id=="f60e"){
          c.x=j==4 || j==5?1:0;c.y=j==5 || j==6?-1:0;c.attack=j==6;
        }
        else if(p.id=="f60"){
          c.x=j==4 || j==5?-1:j==7 || j==8?1:0;c.y=j>=5 && j<=7?-1:0;c.special=j==8;
        }
        else if(p.id=="f59")c.special=j==4 || j==24;
        else if(p.id=="f57"){c.special=j==4;c.y=j==4?-1:0;c.x=j>5 && j<30;in[1].attack=j==12;}
        else if (p.id=="f55") c.special=j>=4 && j<74;
        else if (p.id=="f54") {in[1].special=j==3;c.special=j==21;c.y=c.special?-1:0;}
        else if (p.id=="f51") c.special=j==4;
        else if (p.armored() || p.kong || p.custom()) c.special=j>=4 && j<68;
        else c.jump=(j>=4 && j<=18)||(j>=26 && j<60)||(p.starfloat && j>=64 && j<81);
      }
      if(p.id=="f62" && i==21)c.special=j>=4 && j<106;
      if (i==22) c.signature=j==5;
      if (i==23) {c.shield=(j>=3 && j<20)||j==26;c.x=j==26?1:0;}
      if (i==24) c.shield=j==9;
      if(p.starfloat && i==21){
        c={};c.jump=j>=4 && j<=13 || j>=22 && j<=29 || j>=40 && j<=47 || j>=58 && j<=65 || j>=76 && j<=83 || j>=94 && j<=101;
      }
      if((p.id=="f04" || p.flutter) && !i && j>44)c={};
      if(p.kong){
        if(i==0 && j>=45)c={};
        if(i==13 && j>=20 && j<=46){c.x=1;c.attack=j==46;}
        if(i==21)c.special=j>=4 && j<268;
      }
      if(p.mario && i==21){c={};c.special=j>=4 && j<=71;c.y=j==4?-1:0;}
      if(p.id=="f78" && i==21){c={};c.special=j>=5 && j<=80;}
      if(p.id=="f77" && (i==0 || i==21)){c={};c.attack=!i && j==3;c.special=i==21 && j==5;}
      if(p.id=="f76" && i==21){c={};c.attack=j==4;c.x=j==4;c.special=j==9;}
      if(p.id=="f75" && i==21){c={};c.special=j>=5 && j<=76;}
      if(p.id=="f74" && i==21){c={};c.y=(j==3 || j==5)?-1:0;c.x=j==4?-1:j==6?1:0;c.special=j==6;}
      if(p.id=="f73" && i==21){c={};c.special=j>=5 && j<=126;}
      if(p.id=="f72"){
        if(i==20 && j==6)f.selection={0,8,17,18};
        if(i==20)c.attack=j==26;
        if(i==21){c.special=j>=5 && j<=68;c.x=c.y=0;}
      }
      if(p.id=="f71"){
        if(i==20 || i==21){
          c.special=j==5;c.y=c.special?-1:0;in[1].attack=j==12;
          if(i==21 && j==72)c.special=true;
        }
      }
      if(p.id=="f70"){
        if(i==17){c.special=j>=5 && j<=56;c.x=j==56;}
        if(i==18){c.special=j==5 || j==11;c.x=j==5;}
        if(i==21){c.special=j>=5 && j<=66;c.y=j==5?-1:0;}
      }
      if(p.id=="f69"){
        if(i==18 && f.caught>=0 && f.frame-f.slope==31)c.attack=true;
        if(i==20 || i==21){
          c.special=j==5;c.y=c.special?-1:0;in[1].attack=j==12;
          if(i==21 && j==68){c.attack=true;c.x=1;}
        }
      }
      if((p.id=="f45" || p.id=="f68") && (i==17 || i==21)){
        c.special=j==5 || j==54;
        if(j==12){
          PlatformFight::Object o{};o.kind=PlatformFight::Object::Kind::FireArrow;o.p=f.p+glm::vec2(1.19f,.72f);
          o.owner=1;o.source_profile=foe.profile;o.life=110;o.radius=.39f;o.v.x=-8;o.impact={i==17?5.f:8.f,6,8,53};
          state.objects.push_back(o);
        }
      }
      if(p.id=="f08"){
        if(i==0){c.attack=j>=3 && j<44;c.x=0;}
        if(i==21)c.x=j==4;
        if(i==19 && j>=16 && j<23)c.x=1;
      }
      if(p.id=="f10"){
        if(i==21 && j>=9 && j<=39)c.x=1;
        if(i==19){
          int u=j-13;
          if(u>=3 && u<11)c.x=1;
          if(u>=11 && u<32)c.y=-1;
          if(u>=32 && u<40)c.x=-1;
          if(u>=40 && u<49)c.y=1;
        }
      }
      if(p.id=="f11"){
        if(i==0 && j>=61 && j<70)c.attack=true;
        if(i==21){c.special=j==4;c.x=j==12?-1:0;}
      }
      if(p.id=="f13"){
        if(i==0 && j>=60)c={};
        if(i==17)in[1].attack=j==10;
        if(i==20 && j==48)c.attack=true;
        if(i==21){c={};c.jump=j>=4 && j<88;c.y=j==4?-1:0;c.attack=j==24;}
      }
      if(p.id=="f14"){
        if(i==0 && j>=60)c={};
        if(i==21)c.special=j>=4 && j<=58;
      }
      if(p.id=="f15"){
        if(i==0 && j>=60)c={};
        if(i==21){c={};c.y=j==5;c.special=j==5;}
        if(i==22 && j>=30 && j<78)c.x=1;
      }
      if(p.id=="f16"){
        if(i==21){c={};c.special=j>=4 && j<51;}
        if(i==0)c.x=0;
      }
      if(p.id=="f18"){
        if(i==9)foe.protection=f.frame<10?2:0;
        if(i==21){c={};in[1].special=j==4;if(j==18)c.special=true,c.x=1;}
      }
      if(p.id=="f20"){
        if(i==0)c.x=0;
        if(i==21){c={};in[1].special=j==4;if(j==18)c.special=true,c.y=-1;}
      }
      if(p.id=="f21e"){
        if(!i && j>58)c={};
        if(i==18 && f.action==Action::Special && f.frame==13)c.special=true;
        if(i==20 && j==11)in[1].attack=true;
        if(i==21){c={};c.special=j>=4 && j<68;}
      }
      if(p.id=="f23"){
        if(i==0 && j>20)c={};
        if(i==21){c={};c.special=j==4;c.x=j==15?-1:0;}
      }
      if(p.id=="f25e"){
        if(!i && j>20)c={};
        if(i==18 && f.action==Action::Special && f.frame==13)c.special=true;
        if(i==20 && j==11)in[1].attack=true;
        if(i==21){c={};c.special=j>=4 && j<68;}
      }
      if(p.id=="f27"){
        if(!i)c.attack=j==3,c.x=0;
        if(i==20 && j>=11 && j<=23)c.x=1,c.attack=j==19;
        if(i==21){c={};c.attack=j>=3 && j<44;}
      }
      if(p.id=="f29"){
        if(i==0)c.x=0;
        if(i==21){c={};c.special=j>=4 && j<68;}
      }
      if(p.id=="f31"){
        if(!i)c.x=0;
        if(i==20 && j==56)c.special=true,c.y=-1;
        if(i==21){c={};c.special=j>=4 && j<22;}
      }
      if(p.id=="f33"){
        if(!i)c.x=0;
        if(i==21){c={};c.special=j>=4 && j<=65;}
      }
      if(p.id=="f35"){
        if(!i)c.x=0;
        if(i==21){c={};c.special=j>=4 && j<=113;}
      }
      if(p.id=="f38"){
        if(!i)c.x=0;
        if(i==21){c={};c.special=j>=4 && j<=113;}
      }
      if(p.id=="f40"){
        if(!i){c={};c.attack=j==3 || j==32;}
        if(i==21){c={};c.special=j==3 || j==31;c.x=j==3;c.y=j==31?-1:0;}
      }
      if(p.id=="f43"){
        if(!i)c.x=0;
        if(i==21){c={};c.special=j>=4 && j<=65;}
      }
      if(p.id=="f45"){
        if(!i){c={};c.attack=j>=3 && j<46;}
        if(i==20 && j==48)c.special=true,c.y=-1;
      }
      if(p.id=="f48"){
        if(!i)c.x=0;
        if(i==19 && j>5 && j<19)c.x=1;
        if(i==21){c={};c.special=j>=4 && j<=65;}
        if(i==20 && j==14){
          PlatformFight::Object o{};o.kind=PlatformFight::Object::Kind::Ember;o.p=f.p+glm::vec2(2.6f,.8f);
          o.owner=1;o.source_profile=foe.profile;o.life=110;o.radius=.24f;o.v.x=4;o.impact={5,6,8,53};
          state.objects.push_back(o);
        }
      }
      float prior_percent=foe.percent;
      state.step(in);
      if(p.id=="f59" && i==18 && foe.percent>prior_percent){
        const float expected[]={2,1.8f,2.5f,2.5f,2.5f,3};
        clay_values &= clay_hits<6 && std::abs(foe.percent-prior_percent-expected[clay_hits])<.02f;
        ++clay_hits;
      }
      if(p.mario)peak_push=std::max(peak_push,foe.v.x);
      if (p.id=="f77" && i==21 && f.action==Action::Special && !f.variant && f.option==1 && f.frame==14)started=1;
      if (f.action==Action::Jab) chain|=1<<f.variant;
      if (f.action==Action::Dash && i==1) started=1;
      if (f.action==Action::Tilt && f.variant==i-2) started=1;
      if (f.action==Action::Heavy && f.variant==i-5) started=1;
      if (f.action==Action::Air && f.variant==i-8) started=1;
      if (f.action==Action::Throw && f.variant==i-13) started=1;
      if (f.action==Action::Special && f.variant==i-17) started=1;
      if (f.action==Action::Signature && i==22) started=1;
      if (f.action==Action::Climb && f.variant && i==24) started=1;
      shield|=f.shield;rolled|=f.action==Action::Dodge;held|=f.caught==1;air|=!f.grounded;
      maxcharge=std::max(maxcharge,f.charge);rise=std::max(rise,f.p.y);jumps=std::max(jumps,p.jumps-f.air_jumps);
      pulled|=foe.launch.x<-.5f;launched|=f.recovered;fluttered|=f.flutter_left>0;
      if (i==21 && !p.armored() && !p.kong && !p.mario && !p.custom() || i==23 || i==24) {
        state.camera={f.p.x,1.73f+f.p.y}; state.view_width=5.8f;
      } else {
        const auto center=(f.p+foe.p)*.5f;
        state.camera={center.x,1.73f+center.y};
        state.view_width=std::max({5.7f,std::abs(f.p.x-foe.p.x)+3.35f,(std::abs(f.p.y-foe.p.y)+3.4f)*1.5f});
      }
      if((p.id=="f61" || p.id=="f62" || p.id=="f63" || p.id=="f65") && (i==19 || i==22))state.view_width=std::max(6.95f,state.view_width+1.2f);
      if(p.id=="f69" && (i==18 || i==22)){state.view_width=i==22?9.27f:8.25f;state.camera={f.p.x,i==22?2.57f:1.81f};}
      if(p.id=="f70" && i==22){state.view_width=9.3f;state.camera={f.p.x+1.44f,2.74f};}
      if(p.id=="f74" && (i==21 || i==22)){
        state.view_width=std::max(state.view_width,i==21?8.93f:7.41f);state.camera={f.p.x+(i==21?1.81f:.87f),1.17f};
      }
      if(p.id=="f15" && i==22){state.camera={f.p.x+1.1f,1.53f};state.view_width=10.31f;}
      if(p.id=="f15" && (i==19 || i==21)){state.camera={f.p.x+.39f,f.p.y+1.11f};state.view_width=6.6f;}
      if(p.id=="f14" && i==22){state.camera={f.p.x-.14f,2.17f};state.view_width=9.4f;}
      if(p.id=="f14" && (i==18 || i==20 || i==15)){state.camera={f.p.x+.46f,2.28f};state.view_width=8.46f;}
      if(p.id=="f13" && i==19){state.camera={f.p.x+.35f,f.p.y+1.26f};state.view_width=7.2f;}
      if(p.id=="f11" && i==22){state.camera={f.p.x+.27f,1.52f};state.view_width=9.58f;}
      if(p.id=="f10" && (i==22 || i==19)){state.camera={f.p.x+.66f,i==19?f.p.y+1.06f:1.74f};state.view_width=8.8f;}
      if(p.id=="f23" && i==22){state.camera={f.p.x+.2f,f.p.y+1.56f};state.view_width=9.68f;}
      if(p.id=="f48" && i==22){state.camera={f.p.x+1.04f,1.54f};state.view_width=8.7f;}
      if(p.id=="f45" && i==22){state.camera={f.p.x+1.04f,1.25f};state.view_width=7.63f;}
      if(p.id=="f43" && i==22){state.camera={f.p.x+.81f,1.21f};state.view_width=6.54f;}
      if(p.id=="f40" && i==22){state.camera={f.p.x+.23f,2.04f};state.view_width=8.2f;}
      if(p.id=="f38" && i==22){state.camera={f.p.x,1.8f};state.view_width=11.96f;}
      if(p.id=="f35" && i==22){state.camera={f.p.x+3.1f,1.8f};state.view_width=11.96f;}
      if(p.id=="f33" && i==22){state.camera={f.p.x+1,1.8f};state.view_width=10.12f;}
      if(p.id=="f31" && (i==22 || i==6)){state.camera={f.p.x+.6f,1.92f};state.view_width=7.64f;}
      if(p.id=="f29" && i==22){state.camera={f.p.x+.85f,2.15f};state.view_width=7.36f;}
      if(p.id=="f27" && i==22){state.camera={f.p.x+.68f,1.36f};state.view_width=7.42f;}
      if(p.id=="f20" && i==22){state.camera={f.p.x+.55f,1.74f};state.view_width=8.26f;}
      if(p.id=="f07" && i==22){state.camera={f.p.x+.55f,1.82f};state.view_width=8.46f;}
      if(p.id=="f07" && i==15){state.camera.y=2.15f;state.view_width=7.5f;}
      if(p.mario && i==22){state.camera={f.p.x+2.99f,1.54f};state.view_width=9.21f;}
      if(p.id=="f78"){
        state.view_width=std::max(state.view_width,i==22?9.35f:8.24f);
        if(i==19){state.camera.y=(f.p.y+foe.p.y)*.5f+1.63f;state.view_width=std::max(state.view_width,(std::abs(f.p.y-foe.p.y)+5.3f)*1.55f);}
        if(i==3 || i==6 || i==11 || i==22)state.camera.y=2.13f+f.p.y;
      }
      if(p.id=="f76" && (i==2 || i==5 || i==9 || i==10 || i==17 || i==18 || i==21)){
        state.view_width=std::max(8.6f,state.view_width);state.camera.x=f.p.x+(i==10?-1.85f:1.85f);
      }
      if(p.id=="f75" && (i==19 || i==20 || i==22))state.view_width=std::max(state.view_width,i==22?8.37f:7.53f);
      if (!capture(mode,j,c,(i==21 && (p.id=="f77" || p.id=="f74")) || (i==20 && p.id=="f72") || (i==18 && p.id=="f73"))) return 2;
    }
    bool ok=started && f.hits>0;
    if (i==0) ok=chain==7 && f.hits>=1;
    if (i==17 && (p.starfloat||p.flutter)) ok&=pulled;
    if (i==19) ok=started && launched && rise>1.35f;
    if (i==21) ok=p.armored()||p.kong||p.custom() ? maxcharge==48 && f.hits>0 : p.flutter ? fluttered && jumps>0 : jumps>=2;
    if (i==22) ok&=f.meter==0;
    if(p.id=="f53") {
      const float values[]={9,11,13,10,14,17.7f,17.5f,11.5f,10,8,13,14.2f,15,7,10,13,7,4,13.5f,7,2,26,36};
      if(i<=22) ok&=std::abs(foe.percent-values[i])<.02f;
    }
    if (p.id=="f51") {
      if(i==17) ok&=foe.percent==15;
      if(i==18) ok&=f.hits==8;
      if(i==19) ok&=f.hits==3 && (foe.percent==11 || foe.percent==14);
      if(i==21) ok=std::abs(foe.percent-11.25f)<.01f;
      if(i==22) ok&=std::abs(foe.percent-56.4f)<.01f && rise>1.5f;
    }
    if (i==23) ok=shield && rolled;
    if (i==24) ok=started && !f.hang;
    if (i==25) ok=held && foe.percent>=((p.id=="f22" || p.id=="f50" || p.id=="f54" || p.id=="f55" || p.id=="f56" || p.id=="f57" || p.id=="f58" || p.id=="f59" || p.id=="f60" || p.id=="f60e" || p.mario || p.kong || p.flutter || p.starfloat || p.id=="f07" || p.id=="f08" || p.id=="f10" || p.id=="f11" || p.id=="f13" || p.id=="f14" || p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f23" || p.id=="f25e" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f04" || p.id=="f78" || p.id=="f77" || p.id=="f76" || p.id=="f75" || p.id=="f74" || p.id=="f73" || p.id=="f72" || p.id=="f71" || p.id=="f70" || p.id=="f69" || p.id=="f68" || p.id=="f67" || p.relic() || p.id=="f65" || p.id=="f64" || p.id=="f63" || p.id=="f62" || p.id=="f61" || p.customizable)?2:4);
    if(p.id=="f23"){
      const float totals[]={11,15,14,24,14,24,24,20,19,18,18.5f,13,19,13,10,13,7,30,12,16.6f,16,37,55};
      if(i==0)ok=chain==1 && f.hits==1;
      if(i==18)ok&=held;
      if(i==19)ok=held && f.hits==5 && rise>1;
      if(i==21)ok=f.facing<0 && f.hits==1;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f48"){
      const float totals[]={11,10,12,18,9,19,18,12,13,11,15,14,13,9,11,7,9,5,9,0,0,16,22};
      if(i==19)ok=started && rise>2.5f && f.p.x>-7 && !f.hits;
      if(i==20)ok=started && f.option && !f.hits && !f.percent;
      if(i==18)ok&=f.hits==3;
      if(i==22)ok&=f.hits==11;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.011f;
    }
    if(p.id=="f45"){
      const float totals[]={0,10,9,11,12,15,13.6f,6,9,7,9,8,8,9,11,10,6,9.5f,7,0,18,15.2f,45.5f};
      if(!i)ok=chain==7 && f.hits>=4 && std::abs(foe.percent-(f.hits+1))<.01f;
      if(i==19)ok=started && rise>2.5f && !f.hits;
      if(i==21 || i==17)ok=f.hits==1 && !f.stored_light;
      if(i==22)ok&=f.hits==5;
      if(i>0 && i<=22)ok&=std::abs(foe.percent-totals[i])<.011f;
    }
    if(p.id=="f43"){
      const float totals[]={8,8,9,5,7,14,13,12,8.5f,13,8,14,21,7,7,7,7,4,11,13,7,12,56.2f};
      if(i==19)ok=started && f.hits==11;
      if(i==12)ok&=f.hits==2;
      if(i==20)ok&=std::abs(foe.percent-7)<.011f;
      if(i==22)ok&=f.hits==17;
      if(i<=22 && i!=20)ok&=std::abs(foe.percent-totals[i])<.011f;
    }
    if(p.id=="f40"){
      const float totals[]={8,11,11,7,6,20.3f,18.2f,15.4f,8,11.9f,15.12f,12.6f,12.6f,5.6f,7.2f,6.4f,6.6f,0,15.1f,0,0,0,43.5f};
      if(!i)ok=chain==3 && f.hits==2;
      if(i==17)ok=started && f.sprouts==3 && f.buds[2]==2;
      if(i==19)ok=started && rise>2 && !f.hits;
      if(i==20)ok=started && f.buds[0]==1;
      if(i==21)ok=f.sprouts==2 && f.buds[0]==0 && f.hits>0 && foe.percent<15.1f;
      if(i==22)ok&=f.hits==12;
      if(i<=22 && i!=21)ok&=std::abs(foe.percent-totals[i])<.011f;
    }
    if(p.id=="f38"){
      const float totals[]={7.5f,8,11,8,6,14,14,12,12,7,14,11,8,7,7,6,8,7,7,0,10,20,40};
      if(i==21)ok=maxcharge==48 && f.hits==1;
      if(i==19)ok=started && rise>1.8f && !f.hits;
      if(i==20)ok&=f.hits==5;
      if(i==22)ok&=f.hits==5;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f35"){
      const float totals[]={10,13,11,8,10,19,16,16,12,12,16,13,14,10,10,11,6,2,24,17,0,15,35.8f};
      if(i==25)ok&=std::abs(foe.percent-3.2f)<.01f;
      if(i==18)ok&=f.percent==10 && f.hits==2;
      if(i==21)ok=f.hits==10;
      if(i==20)ok=started && f.trainer==1 && f.change_wait>0;
      if(i==19)ok&=f.hits==6;
      if(i==22)ok&=f.hits==15;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f33"){
      const float totals[]={7.5f,8,5,5,9,15,16,13,10,7,11,7,11.5f,8,8,7,7,0,8,12.8f,0,0,35.8f};
      if(i==17 || i==21)ok=(i==21?maxcharge==48:started) && !f.hits && foe.p.x-f.p.x>(i==21?2.65f:1.5f) && maxcharge==(i==21?48:0);
      if(i==20)ok=started && f.trainer==1 && f.change_wait>0;
      if(i==19)ok&=f.hits==8;
      if(i==22)ok&=f.hits==15;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f31"){
      const float totals[]={11,11,15,14.5f,12,22,18,12,21,15,16,14,20,9,9,11,9,11.65f,14,6,17,15,75};
      if(i==20)ok&=f.hits==1;
      if(i==21)ok=f.hits==2;
      if(i==22)ok&=f.hits==5;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f29"){
      const float totals[]={6,8,7,12,8,16,11,8,8,12,12,6.5f,11.5f,9,8,10,8,4,8,15,8,6,41};
      if(i==19)ok&=f.hits==7;
      if(i==21)ok&=maxcharge==48;
      if(i==22)ok&=f.hits==11;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f27"){
      const float totals[]={8,7,8,7,5,16,12,10,10,7,8,4,6,9,10,10,7.5f,12,15.1f,15,16,14,40.6f};
      if(i==25)ok=held && foe.percent==2;
      if(i==0)ok=chain==1 && f.hits==7;
      if(i==18)ok&=f.hits==12;
      if(i==20)ok&=f.p.x>initial_x-1.3f;
      if(i==21)ok=f.hits==13;
      if(i==22)ok&=f.hits==14;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f25e"){
      const float totals[]={6.5f,12,10.925f,10.45f,9,18,18,12.35f,11.4f,9.025f,10.925f,7.6f,11.85f,5,5,6,5,8,14.65f,21,8,50,47};
      if(i==0)ok=chain==1 && f.hits==1;
      if(i==19)ok&=f.hits==5 && rise>2 && f.grounded;
      if(i==21)ok&=f.percent==10;
      if(i==18)ok&=f.hits==4;
      if(i==20)ok&=!f.percent;
      if(i==22)ok&=f.hits==3;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.005f;
    }
    if(p.id=="f21e"){
      const float totals[]={8.075f,10.925f,11,7.6f,8.5f,15,17.25f,9.5f,12.825f,10.5f,11.875f,11.4f,12.35f,4,4,5,4,8.575f,13.775f,11,8,23,60};
      if(i==0)ok=chain==3 && f.hits==2;
      if(i==18)ok&=f.hits==4;
      if(i==20)ok&=!f.percent;
      if(i==22)ok&=f.p.x>initial_x-2.f;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.005f;
    }
    if(p.id=="f20"){
      const float totals[]={7.8f,10.5f,6,7.5f,13,16,17,15,11,9,13,9,13,7,9,8,5,3,7,17,5,4.8f,43};
      if(i==19)ok&=f.hits==8;
      if(i==21)ok=!f.percent && f.hits==1;
      if(i==22)ok&=f.hits==3;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.01f;
    }
    if(p.id=="f18"){
      const float totals[]={9.408f,11.5248f,10.584f,7.4088f,5.88f,17.2872f,16.464f,11.76f,5.88f,17.64f,14.112f,11.9952f,14.112f,9.408f,12.936f,8.232f,5.88f,5.88f,8.232f,14.112f,14.8176f,6.4f,27.5184f};
      if(i==20)ok&=f.hits==7;
      if(i==21)ok=!f.percent && f.hits==1;
      if(i==22)ok&=f.hits==8;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.001f;
    }
    if(p.id=="f16"){
      const float totals[]={7.4f,7,3,7,4.5f,13,26,10,6,4.5f,9.5f,7,12,7,7,6,6,1.5f,14.6f,12,11,9,53};
      if(i==19)ok=rise>2.8f;
      if(i==21)ok=f.hits==6;
      if(i==22)ok&=f.hits==17;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.021f;
    }
    if(p.id=="f15"){
      const float totals[]={9.625f,10.5f,15.75f,15.4f,10.5f,21,19.25f,22.75f,12.25f,24,17.5f,15.75f,14,8,6,8,6,7,15,16,10.8f};
      if(!i)ok=chain==3 && f.hits==4;
      if(i==3)ok&=f.hits==14;
      if(i==19)ok&=rise>3.5f;
      if(i==20)ok&=foe.hurt_pose==6;
      if(i==21)ok=f.duo.lost && rise>.58f && rise<1.4f && !foe.percent;
      if(i==22)ok&=foe.percent>=13 && f.halo_target.x>f.p.x+2;
      if(i<=20)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.id=="f14"){
      const float totals[]={11,12,13,11,15,23,34,16,24,13,19,15,18,12,12,11.5f,14,9,18,13,24,18,40};
      if(!i)ok=chain==3 && f.hits==2;
      if(i==18)ok&=held;
      if(i==6 || i==12)ok&=f.hits==2;
      if(i==19)ok=started && f.hits==8;
      if(i==21)ok=f.hits==10;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.id=="f13"){
      const float totals[]={5,10,7,10,7,15,17,15,13,15,12,10,11,10,11,8,8,21,12,11,5,13,30};
      if(!i)ok=chain==3 && f.hits==2;
      if(i==17)ok&=f.hits==6 && !f.percent;
      if(i==21)ok=f.hits==1 && rise>.1f && rise<.4f;
      if(i==22)ok&=foe.stun>0;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.id=="f11"){
      const float totals[]={14.6f,10,9,11,10,19,21,14,10,22,13,10,14,7.5f,7.5f,9,6,25,10,18,15,28,40};
      if(!i)ok=chain==31 && f.hits==10;
      if(i==19)ok&=held && f.hits==2;
      if(i==21)ok=f.hits==1 && f.facing==-1;
      if(i==22)ok&=f.hits==3;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.id=="f10"){
      const float totals[]={7.5f,10,10,9,4.5f,18,13,10,11,10,15,15,14,11,11,12,7,11,11,0,12,27};
      if(i==19)ok&=f.option && rise>4.68f && foe.percent==0;
      if(i==22)ok&=f.hits>=1 && foe.percent==8*f.hits;
      if(i<=21)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.id=="f08"){
      const float totals[]={4.2f,11,9,5,6,15,14,13,8.9f,11.8f,8.6f,6,13,10,9,8,5,6,6.2f,2,15,21.4f,37.8f};
      if(!i)ok=chain==1 && f.hits==3;
      if(i==22)ok&=f.hits==18;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.id=="f07"){
      const float totals[]={8.3f,6,6,8,8,14,16,14,9,12.1f,13,15,10.8f,7,8,8,9,3,8,23.2f,2,12,43};
      if(!i)ok=chain==15 && f.hits==9;
      if(i==21)ok=f.hits==4 && !foe.stun;
      if(i==22)ok&=f.hits==12;
      if(i<=22)ok&=std::abs(foe.percent-totals[i])<.02f;
    }
    if(p.starfloat){
      const float totals[]={7.6f,12,8,5,6,15,15,14,10,14,13,10,10.5f,5,8,10,12,10,19,12,18,0,44};
      if(!i)ok=chain==15 && f.hits==9;
      if(i==17)ok=held && f.stored_light==foe.profile+1;
      if(i==12)ok&=f.hits==7;
      if(i==19)ok&=f.hits==3;
      if(i==21)ok=jumps==5;
      if(i==22)ok&=f.hits==11;
      if(i==25)ok=held && std::abs(foe.percent-2)<.01f;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.02f;
      printf("puff %d jumps %d hits %d chain %d rise %.2f\n",i,jumps,f.hits,chain,rise);
    }
    if(p.flutter){
      const float totals[]={7,11,8,7,4.5f,14,14,12,10,15,12.5f,12,28,9,9,5,4,7,0,6,19,0,48.428571f};
      if(!i)ok=chain==3 && f.hits==2;
      if(i==10)ok&=f.hits==3;
      if(i==12)ok&=f.hits==13;
      if(i==17)ok=f.hits==1 && !foe.stun;
      if(i==18)ok&=foe.percent>=10 && foe.percent<=13.81f;
      if(i==19)ok=started && f.hits==1 && rise>.28f && rise<1.35f;
      if(i==22)ok&=f.hits==10;
      if(i==25)ok=held && std::abs(foe.percent-2.6f)<.02f;
      if(i<23 && i!=18 && i!=21)ok&=std::abs(foe.percent-totals[i])<.025f;
      printf("flutter %d rise %.2f jumps %d charge %d\n",i,rise,jumps,maxcharge);
    }
    if(p.id=="f04"){
      const float totals[]={11,10,9,13,12,12,18,10,19,12.8f,12,10.9f,10,10,10,12,8,5,12,12,9,28,25.5f};
      if(!i)ok=chain==3 && f.hits==2;
      if(i==19)ok&=f.hits==9;
      if(i==22)ok&=f.hits==11;
      if(i==6 || i==9 || i==11)ok&=f.hits==5;
      if(i==25)ok=held && std::abs(foe.percent-2.6f)<.01f;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.025f;
    }
    if(p.kong){
      const float totals[]={10,12,8,9,6,22,19,17,12,16,13,13,16,12,11,9,7,10,10,16,14,28,61.9f};
      if(!i)ok=chain==3 && f.hits==2;
      if(i==19)ok=started && f.hits==7;
      if(i==21)ok=maxcharge==240 && f.hits==1;
      if(i==22)ok&=f.hits==33;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.025f;
      if(i==25)ok=held && std::abs(foe.percent-3.2f)<.01f;
      printf("ape %d bits %d wind %d delta %.2f\n",i,chain,maxcharge,foe.p.x-initial_x);
    }
    if(p.mario){
      const float totals[]={7.9f,8,7,5.5f,7,14.7f,14,10,8,12,10.5f,7,14.5f,8,11,7,5,5,7,11,0,0,20.5f};
      if(i==18)ok&=foe.facing==1;
      if(i==20 || i==21)ok=foe.p.x-initial_x>(i==20?.25f:1.65f) && std::abs(peak_push-(i==20?4.2f:10.8f))<.01f && f.hits==0 && (i==20?maxcharge==0:maxcharge==48);
      if(i==19)ok&=f.hits==7;
      if(i==12)ok&=f.hits==7;
      if(i==22)ok&=f.hits==8;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.025f;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
      printf("plumber %d displacement %.3f facing %d charge %d push %.3f\n",i,foe.p.x-initial_x,foe.facing,maxcharge,peak_push);
    }
    if(p.id=="f78"){
      const float totals[]={8.5f,13,7.5f,12,8,13.5f,10.5f,10.5f,8.5f,8.5f,9.5f,7,20,6,6.5f,7,4,13.5f,8,7,8,39.2f,32};
      if(i==21)ok=maxcharge==60 && f.hits==8;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.024f;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    }
    if(p.id=="f77"){
      const float totals[]={3.4f,10.4f,3.4f,6.5f,11.2f,15,25.6f,17.6f,3.4f,10.5f,11.5f,6.5f,18,9,10,11,15,0,15.6f,5,20,0,60};
      if(!i)ok=chain==1 && f.hits==1;
      if(i==17)ok=started && f.bench.cycle==1 && f.bench.stock[1]==4;
      if(i==21)ok=started && f.bench.level==4 && !f.bench.stock[5] && f.bench.durability[1]==36;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.024f;
      if(i==25)ok&=std::abs(foe.percent-3)<.01f;
    }
    if(p.id=="f76"){
      const float totals[]={10,8,8,5,5,12,14,13,8.5f,8,8,4.5f,14,9,14,10,8,7.5f,7.5f,0,0,15.5f,39.4f};
      if(i==19)ok=started && rise>1.35f;
      if(i==20)ok=started && f.glove==1 && !f.hits;
      if(i==21)ok=f.hits==3;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.024f;
      if(i==25)ok&=std::abs(foe.percent-3)<.01f;
      if(i>=13 && i<=16)ok&=f.dragon_time>1100;
    }
    if(p.id=="f75"){
      const float totals[]={8,9,11,10,8,12,16,23,10.5f,8.5f,10,11.5f,19,6,7,9,5,12,17.25f,10.5f,30,29,45};
      if(i==19)ok=started && f.hits==3 && rise>1.35f;
      if(i==21)ok=maxcharge==48 && f.hits==1;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.024f;
      if(i==25)ok&=std::abs(foe.percent-3)<.01f;
    }
    if(p.id=="f74"){
      const float totals[]={13,13,12,11,3,18,16,12,7,11,15,9,17,10,10,6,8,8,13,11.9f,15,26,58};
      if(i==21)ok=f.hits==1;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.024f;
      if(i==25)ok&=std::abs(foe.percent-3)<.01f;
    }
    if(p.id=="f73"){
      const float totals[]={8.1f,12,7,10,5,16,13.5f,15,9.7f,15,8,7.4f,12,8.4f,11.4f,8.4f,5.6f,5.4f,22,0,9.22f,24.8f,54.3f};
      if(i==18)ok&=f.feathers==4;
      if(i==21)ok=f.hits==13;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.024f;
      if(i==25)ok&=std::abs(foe.percent-2.8f)<.01f;
    }
    if(p.id=="f72"){
      const float totals[]={10,13,13,9,7,16,14,11,9,10,12,7,16,7,9,7,6,9,17,7,15.5f,31,40};
      if(i==20)ok=started && f.mp<100;
      if(i==21)ok=maxcharge==48;
      if(i<23)ok&=std::abs(foe.percent-totals[i]*(i>=5 && i<=7 && f.critical?2:1))<.023f;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    }
    if(p.id=="f71"){
      const float totals[]={7.5f,8,8,8,6,14,12,12,7,7,9,6,8,8,10,7,7,5,11,11,2.4f,12.4f,49.6f};
      if(i==19)ok=started && f.hits==1;
      if(i==21)ok=f.spirit_ticks>0 && f.hits==4;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.023f;
      if(i==25)ok&=std::abs(foe.percent-3)<.01f;
    }
    if(p.id=="f70"){
      const float totals[]={9,10,11.5f,7,6,15,15,12,11,9,14.5f,10,11,11,11,12,8,18};
      if(i<=17)ok&=std::abs(foe.percent-totals[i])<.021f;
      if(i==18)ok&=f.hits>=5 && !foe.stun;
      if(i==19)ok&=f.hits==9 && std::abs(foe.percent-13.6f)<.02f;
      if(i==20)ok&=std::abs(foe.percent-8.4f)<.01f;
      if(i==21)ok=maxcharge==48 && foe.percent==26;
      if(i==22)ok&=f.hits==4 && foe.percent==34;
      if(i==25)ok&=std::abs(foe.percent-2.8f)<.01f;
    }
    if(p.id=="f69"){
      const float totals[]={12,13,12,9,9,16,17,17,13,12,11,9,14,12,14,12,9};
      if(i<=16)ok&=std::abs(foe.percent-totals[i])<.021f;
      if(i==17)ok&=foe.percent>=17;
      if(i==18)ok&=held && foe.percent==20;
      if(i==19)ok&=f.hits>=3;
      if(i==20)ok&=std::abs(foe.percent-2.4f)<.01f && f.revenge>1.5f;
      if(i==21)ok=f.hits==2 && foe.percent>20 && f.revenge==1;
      if(i==22)ok&=f.hits==6 && foe.percent==33;
      if(i==25)ok&=std::abs(foe.percent-3.2f)<.01f;
    }
    if(p.id=="f68"){
      const float totals[]={2,10,9,8,13,17,14,10,10,7,9,10,10,9,11,10,6,9.5f,18.7f,0,17.9f,15.2f,50.5f};
      if(!i)ok=f.hits==1;
      if(i==19)ok=started && rise>2.5f && !f.hits;
      if(i==21 || i==17)ok=f.hits==1 && !f.stored_light;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.022f;
      if(i==20)ok&=f.hits==6;
      if(i==22)ok&=f.hits==4;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    }
    if(p.id=="f67"){
      const float totals[]={12,15,11,12.5f,13,16.5f,17,18,12,13.5f,14.5f,14,12,10,11,16,5,13,16,3,12,17,48};
      if(i==21)ok=f.hits==1;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.022f;
      if(i==22)ok&=f.hits==4;
      if(i==18)ok&=!f.ejected && f.hits==2;
      if(i==25)ok&=std::abs(foe.percent-3.2f)<.01f;
    }
    if(p.relic()){
      const float totals[]={9,12,p.id=="f66e"?10.f:2.f,2,12,14,14,12,10,2,2,2,12,7,7,10,8,15,13,14,13.3f,11,48};
      if(i==21)ok=f.hits==2;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.022f;
      if(i==1 || i==19)ok&=f.hits==6;
      if(i==8 || i==0)ok&=f.hits==7;
      if(i==20)ok&=f.hits==9;
      if(i==22)ok&=f.hits==3;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    }
    if(p.id=="f65"){
      const float totals[]={8.5f,13.5f,10,7,6,20,17,16,9,11,16,12,12,9,11,12,7,4.5f,17,18,55,28.34135f,70};
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.021f;
      if(i==21)ok&=f.hits==5;
      if(i==22)ok&=f.hits==3;
      if(i==25)ok&=std::abs(foe.percent-3.2f)<.01f;
    }
    if(p.id=="f64"){
      const float totals[]={7.5f,8,10,6,9,14,19,12.5f,7,10,7.5f,11,10,8,9,6,7,.945f,11,16,9.4f,15,40};
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.026f;
      if(i==17)ok&=foe.ink_coat>0;
      if(i==19)ok&=f.hits==2;
      if(i==22)ok&=f.hits==33;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    }
    if(p.id=="f63"){
      const float totals[]={5,10,13,7.5f,5,14,17,21,8,14.3f,10,7.5f,13,10,9,7.5f,8,5.4f,13,7,0,10.8f,65};
      if(i==20)ok=started && f.percent==0 && f.cooldown[0]>0;
      if(i==22)ok&=f.hits==7 && f.power==8;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.026f;
    }
    if(p.id=="f62"){
      const float totals[]={7,13,10.5f,9,7.5f,11,13,11,7,9,12,10,0,7,8.5f,9.5f,9.5f,14,19,13.5f,10,31,41};
      if(i<23 && i!=12)ok&=std::abs(foe.percent-totals[i])<.026f;
      if(i==1)ok&=f.hits==6;
      if(i==12)ok=f.hits>=2 && foe.percent==3+2*(f.hits-1);
      if(i==19)ok&=f.hits==7;
      if(i==22)ok&=f.hits==16;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    }
    if(p.id=="f61"){
      const float totals[]={8,11,11,8,6,19,13,14,8,13,13,11,13,7,6,8.5f,7,8,19,14.5f,1,0,53.8f};
      if(i==21)ok=f.halo_target.x>16 && f.action!=Action::Special;
      if(i==22)ok&=f.hits==19 && rise>2;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
      if(i<23)ok&=std::abs(foe.percent-totals[i])<.025f;
    }
    if(p.id=="f60e"){
      const float target[]={8,12,6,2,1.6f,12,17,16,8,14,16,6.5f,12,9,12,8,6,4.5f,12,13,12,10,46.3f};
      if(i==21)ok=f.hits==2;
      if(i==22)ok&=f.hits==12;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
      if(i<23)ok&=std::abs(foe.percent-target[i])<.025f;
    }
    if(p.id=="f60"){
      const float target[]={8,12,6,2,1.6f,16,17,16,8,15,16,11,12,9,12,8,9,9,11,13,12,13.7f,41};
      if(i==21)ok=f.hits==5;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
      if(i<23)ok&=std::abs(foe.percent-target[i])<.025f;
    }
    if(p.id=="f59"){
      const float target[]={8,10,8,7,8,17,15,16,11,6.5f,10,12,15,8,9,6,5,11.8f,14.3f,0,8,14.12f,45};
      if(i==18)ok&=clay_values && clay_hits==6;
      if(i==19)ok&=rise>3.15f && !f.hits;
      if(i==21)ok=f.hits==3;
      if(i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
      if(i<23)ok&=std::abs(foe.percent-target[i])<.025f;
    }
    if(p.id=="f58" && i==25)ok&=std::abs(foe.percent-2.6f)<.01f;
    if(p.id=="f58" && i<23){
      const float target[]={7,14,6,6,10,16,13.2f,18,8,9,8,10,14.5f,10,11,7,12.4f,10,5.2f,18,9,20,8};
      ok&=std::abs(foe.percent-target[i])<.025f;
    }
    if(p.id=="f57" && i<23) {
      const float target[]={8.5f,12.5f,13.5f,10,9.5f,18.5f,18,50,8.5f,8,12.5f,16,19,8,9,7,5.5f,0,10,11.5f,10,13,42};
      if(i==17)ok=started && f.art==4;
      if(i==21)ok=f.percent==0;
      if(i==22)ok&=f.hits==14;
      ok&=std::abs(foe.percent-target[i])<.025f;
    }
    if(p.id=="f56" && i<23) {
      const float targets[]={8.5f,10,7.5f,6,6,16,10,15,11.5f,12.5f,15,13,11,8,11,9,6,5.5f,14.4f,12,12,18.2f,49};
      if(i==20)ok&=f.percent==22;
      if(i==22)ok&=f.hits==23;
      ok&=std::abs(foe.percent-targets[i])<.025f;
    }
    if(p.id=="f55" && i<23) {
      const float target[]={8,10,8,6.5f,6,15,17,13,10,7.65f,11.8f,10,13,8,11,5,10.5f,4.3f,4+6,5+6+7,9,16,48};
      if(i==21)ok=maxcharge==56;
      if(i==18 || i==22)ok&=f.hits==2;
      if(i==19)ok&=f.hits==3 && f.slope==3;
      ok&=std::abs(foe.percent-target[i])<.025f;
    }
    if(p.id=="f54" && i<23) {
      const float targets[]={7.1f,11,13,9.5f,8.5f,16,16,15,13.5f,10,12,10,11,9,10,8,5,10.5f,14.5f,0,3.9f,8.4f,40.8f};
      if(i==21)ok=f.percent==0;
      if(i==22)ok&=f.hits==13 && std::abs(foe.p.x-f.p.x)>0;
      ok&=std::abs(foe.percent-targets[i])<.03f;
    }
    if (p.id=="f50") {
      if (i==10) ok&=f.hits==3;
      if (i==11) ok&=f.hits==6;
      if (i==17) ok&=foe.percent==3;
      if (i==18) ok&=foe.percent==10;
      if (i==20) ok&=foe.percent==11 && f.percent==0;
      if (i==21) ok&=f.hits>=5;
      if (i==22) ok&=foe.percent==56;
    }
    if (p.id=="f22") {
      if (i==17) ok&=foe.percent==4;
      if (i>=13 && i<=16) ok&=f.hits==2 && foe.percent==6;
      if (i==21) ok&=foe.percent==12;
      if (i==20) ok&=f.hits==4;
      if (i==9 || i==10 || i==18) ok&=f.hits==2;
      if (i==19) ok&=f.hits==5;
      if (i==22) ok&=f.hits==17 && foe.percent==60;
    }
    result(ok,mode);
  }
  if (p.id=="f22") {
    state.start();state.screen=Screen::Match;state.countdown=0;
    auto& f=state.fighters[0];auto& b=state.fighters[1];
    f.p={-.4f,0};b.p={.4f,0};f.facing=1;b.facing=-1;
    bool grounded=true;
    for (int j=0;j<100;++j) {
      std::array<Input,8> in{};
      if (j==4) in[0].special=true,in[0].y=1;
      state.step(in);
      grounded&=f.grounded;
      state.camera={0,1.73f};state.view_width=5.7f;
      if (!capture("ground_spin",j,in[0],false)) return 2;
    }
    result(grounded && f.hits==11 && b.percent==13,"ground_spin");
  }
  if (p.id=="f22") {
    for(int trial=0;trial<9;++trial) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={trial==0?1.45f:trial==1?.63f:trial==5?1.32f:trial==6?2.1f:.87f,0};
      f.facing=1;b.facing=-1;
      if (trial==0 || trial>=7) {f.grounded=false;f.p.y=.98f;f.v.y=1.1f;}
      bool finish=false;
      int contacts=0;
      bool bounce_sequence=true;
      for(int t=0;t<165;++t) {
        std::array<Input,8> in{};
        auto& c=in[0];
        if(trial==0) c.grab=t==1;
        if(trial==1) c.attack=t==2 || (t>=30 && t<72);
        if(trial==2 || trial==3) {c.x=t==3;c.special=t==3;c.walk=trial==2;}
        if(trial==4) {c.y=t==3;c.special=t>=3 && t<60;}
        if(trial==5) {c.x=t==3;c.attack=t==3;}
        if(trial==6) {c.y=t==3?-1:0;c.special=t>=3 && t<=19;}
        if(trial==7) {
          c.attack=t==1;c.y=t==1?-1:0;
          if (f.frame<13 && f.action==Action::Air) b.p.x=4.f;
          else if (f.action==Action::Air && !f.hits) b.p.x=.85f;
        }
        if (trial==8) {
          c.attack=t==1;c.y=t==1?-1:0;
          // Reposition the same passive target under the bounce to test repeat eligibility.
          if(f.hits==1 && f.v.y<=.5f && !state.freeze) {
            b.p=f.p+glm::vec2(.32f,-.57f);b.v=b.launch={};b.grounded=false;
          }
        }
        float prior=b.percent;
        state.step(in);
        if(b.percent!=prior) {
          if (trial>=7) {
            const float expected_delta=contacts==0?(trial==7?15.f:18.f):9.f;
            bounce_sequence&=std::abs(b.percent-prior-expected_delta)<.01f;
            ++contacts;
          }
          std::printf("Variant %d tick %d frame %d delta %.2f\n",trial,t,f.frame,b.percent-prior);
          finish|=std::abs(b.percent-prior-2.5f)<.01f;
        }
        if (trial>=2 && trial<=3 && f.hits) break;
      }
      const float expected[]={4,0,11,13.2f,20.8f,11,9.6f,24,27};
      const char* names[]={"midair_hook","rapid_jab","close_arc","flick_arc","charged_spin","tilt_tip","held_bomb","late_down_air","rebound_recontact"};
      result(trial==1?finish && f.hits>=7:std::abs(b.percent-expected[trial])<.01f &&
             (trial<7 || (contacts==2 && bounce_sequence)),names[trial]);
    }
  }
  if (p.id=="f50") {
    for (int trial=0;trial<12;++trial) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={trial==3?1.25f:.68f,0};f.facing=1;b.facing=-1;
      if (trial==7) b.p.x=2.45f;
      if (trial==8) {f.grounded=false;f.p.y=.86f;f.v.y=1.2f;}
      if (trial==9) b.p.x=1.14f;
      if (trial==11) b.p.x=.41f;
      int jets=0;
      for(int t=0;t<100;++t) {
        std::array<Input,8> in{};
        if (trial<3) {
          in[0].special=t==3;in[0].y=t==3?-1:t>5?1:0;
          if (trial==1 && t>5) in[0].x=1;
          in[1].attack=trial!=2 && t==13;
        }
        if(trial==3) in[0].special=t==3,in[0].x=t==3;
        if(trial==4) in[0].taunt=t==2?3:0;
        if(trial==5) in[0].special=t==3,in[0].y=t==3;
        if(trial==6) in[0].attack=t==2 || (t>=30 && t<72);
        if(trial==7) in[0].special=t>=1 && t<58;
        if(trial==8) {
          in[0].attack=t==1;
          if (!f.hits) b.p.x=f.frame>=8?.7f:3.f;
        }
        if(trial>=9) {
          in[0].heavy=t==3;
          in[0].y=t==3?(trial==11?-1:1):0;
          if (trial==10 && !f.hits) b.p.x=f.frame>=25?.7f:3.f;
        }
        state.step(in);
        // Hitstop can repeat an age-one object across several captured frames.
        for (auto& o:state.objects) if (o.kind==PlatformFight::Object::Kind::Jet && o.age==1)
          jets|=f.frame==8?1:f.frame==20?2:4;
      }
      const float expected[]={13,12,0,12,.5f,2,11,10.8f,6,16,10,11};
      const char* labels[]={"vertical_counter","diagonal_counter","no_counter_on_whiff","reverse_shadow","taunt_hit","two_bursts","rapid_jab","partial_star","late_neutral_air","side_up_smash","late_up_smash","arm_down_smash"};
      result(trial==5?jets==3 && f.hits==2 && b.percent==4:trial==6?f.hits>=7:std::abs(b.percent-expected[trial])<.01f,labels[trial]);
    }
  }
  if (p.id=="f51") {
    const char* labels[]={"mach","exploding","dropkick","suplex","helicopter","uppercut","feint","counter_throw","second_bounce","high_tilt","low_tilt","reverse_kick","counter_whiff"};
    const float expected[]={17.9f,23,13,18,15,13,10,14,8.4f,8.5f,8.3f,26,0};
    for (int k=0;k<13;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      const int v=k<8?k/2:k==12?3:0, choice=k<8?k%2+1:k>=11?2:0;
      f.p={0,0};b.p={k==8?6.47f:k==11?-.75f:.75f,0};f.facing=1;b.facing=-1;
      for(int t=0;t<151;++t) {
        std::array<Input,8> in{};
        if (choice && (t==1 || (t==3 && choice==2))) in[0].cycle=v+1;
        if(t==6) {
          auto& c=in[0];c.attack=k==9 || k==10;c.special=!c.attack;
          c.x=v==1 || c.attack;c.y=v==2 || k==9?1:v==3 || k==10?-1:0;
        }
        if(k==7 && t==13) in[1].attack=true;
        if(k==11 && t==12) in[0].x=-1;
        state.step(in);
      }
      result(f.selection[v]==choice && std::abs(b.percent-expected[k])<.02f,labels[k]);
    }
    for(int k=0;k<7;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k==1?1.21f:k==2?-1.21f:.68f,0};f.facing=1;b.facing=-1;
      if(k>=3) {f.grounded=false;f.p.y=k==4?.98f:.56f;f.v.y=k==4?3.8f:1.6f;}
      if (k==1 || k==2) f.selection[0]=2;
      if (k==3) f.selection[2]=1;
      if (k==4) f.selection[3]=1;
      bool repeat=false,finish=false;
      for(int t=0;t<160;++t) {
        std::array<Input,8> in{};
        if(!k) in[0].attack=t==2 || (t>=30 && t<72);
        else if(k==6) in[0].attack=t==1;
        else if (t==1) {in[0].special=true;in[0].y=k==3?1:k>=4?-1:0;}
        if(k==2 && t==8) in[0].x=-1;
        if(k==6 && !f.hits) b.p.x=f.frame>=8?.72f:3.f;
        float before=b.percent;
        state.step(in);
        float delta=b.percent-before;
        if (delta>0) {
          repeat|=std::abs(delta-.5f)<.01f;finish|=std::abs(delta-2)<.01f;
          std::printf("Brawler variant %d tick %d damage %.2f\n",k,t,delta);
          if (k==5) break;
        }
      }
      const char* extra[]={"rapid_finish","foot_kick","reverse_foot_kick","air_helicopter","meteor_feint","aerial_assault","late_neutral"};
      const float values[]={0,25,28,13.5f,7,16,5};
      result(!k?repeat && finish:std::abs(b.percent-values[k])<.02f,extra[k]);
    }
  }
  if(p.id=="f52") {
    struct Trial {const char* label; int slot,choice; float range,damage; bool charge=false;};
    const Trial trials[]={
      {"gale_close",0,0,1.75f,13},{"gale_mid",0,0,3.35f,11},{"gale_far",0,0,5,10},
      {"light_close",0,1,1.7f,2},{"light_mid",0,1,3,3.5f},{"light_long",0,1,4.4f,5},{"light_far",0,1,6,6.5f},
      {"blur",0,2,.79f,12},{"blur_full",0,2,.79f,28.7f,true},{"flip",1,0,1,14},
      {"stab",1,1,1,8},{"stab_full",1,1,1,18.5f,true},{"fast_ring",1,2,2,8},{"slow_ring",1,2,2,1.1f},
      {"sky",2,1,.77f,21.2f},{"spin",2,2,.78f,14},{"spin_full",2,2,.78f,19.6f,true},
      {"counter_miss",3,0,.77f,0},{"counter_hit",3,0,.77f,8},{"reversal",3,1,.77f,6},
      {"reflect",3,1,3.6f,10.8f},{"thrust",3,2,1.24f,15},{"thrust_inside",3,2,.69f,12}};
    for(int k=0;k<static_cast<int>(std::size(trials));++k) {
      const auto& r=trials[k];
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={r.range,0};f.facing=1;b.facing=-1;
      int strikes=0;bool valid=true;
      for(int t=0;t<175;++t) {
        std::array<Input,8> in{};
        auto& c=in[0];
        if(r.choice && (t==1 || (t==3 && r.choice==2))) c.cycle=r.slot+1;
        if(t==(k==20?21:6)) {
          c.special=true;c.x=r.slot==1;c.y=r.slot==2?1:r.slot==3?-1:0;c.walk=k==13;
        }
        if(r.charge && t>6 && t<70) c.special=true;
        in[1].attack=k==18 && t==13;in[1].special=k==20 && t==3;
        float before=b.percent;
        state.step(in);
        if(b.percent>before) {
          ++strikes;
          if(k==13) valid&=std::abs(b.percent-before-1.1f)<.01f;
        }
      }
      std::printf("Sword %s damage %.2f hits %d self %.2f\n",r.label,b.percent,strikes,f.percent);
      result(f.selection[r.slot]==r.choice && f.percent==0 && (k==13?valid && strikes>1:std::abs(b.percent-r.damage)<.02f),r.label);
    }
  }
  if(p.id=="f52") {
    const char* checks[]={"shelf_contact","spin_rear","spin_late","edge_near","edge_far","counter_scaled","smash_rear","hilt","tip","air_late","spin_air","thrust_late","thrust_air","thrust_land"};
    float expected[]={3,12,10,19.8f,33,0,15,14,16,10,14,13,13,7};
    for(int k=0;k<14;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      if(!k) state.arenas[state.arena].shelves.push_back({-2,2,1.25f,1.25f});
      f.p={0,0};b.p={k==1||k==6?-.82f:k==4?6.f:k==7?.49f:k==8||k==12?1.3f:.86f,0};
      f.facing=1;b.facing=-1;
      if(k==1 || k==2 || k==10) f.selection[2]=2;
      if(k>=11) f.selection[3]=2;
      if(k==3 || k==4) f.meter=100;
      if(k==9 || k==10 || k>=12) {f.grounded=false;f.p.y=k>=12?1.08f:.64f;f.v.y=2.6f;}
      bool success=false;
      for(int t=0;t<168;++t) {
        std::array<Input,8> in{};
        auto& c=in[0];
        if(t==1) {
          if(k==3 || k==4) c.signature=true;
          else if(k>=6 && k<=8) {c.heavy=true;c.y=k==6?-1:0;c.x=k!=6;}
          else if(k==9) {c.attack=true;c.y=1;}
          else {c.special=true;c.y=k==5 || k>=11?-1:1;}
        }
        if(!k && t>5) c.y=-1;
        if(k==5 && t==2) in[1].heavy=true;
        if((k==2 || k==9 || k==11) && !f.hits)
          b.p.x=f.frame>=f.move.start+(k==2?8:k==9?3:4)?f.p.x+1.18f:4.f;
        if(k==13 && !f.hits) b.p.x=f.v.y < -9 && f.p.y<.26f?f.p.x+.96f:4.f;
        float before=b.percent;
        state.step(in);
        if(k==0 && f.slope==-f.frame && f.slope<0 && b.percent-before==3) success=true;
        if(k==5 && f.charge && b.percent>=9 && !f.percent) success=true;
        if(k>=12 && b.percent>before) {success=std::abs(b.percent-before-expected[k])<.02f;break;}
      }
      if(!k) state.arenas[state.arena].shelves.pop_back();
      std::printf("Variant %s %.2f self %.2f\n",checks[k],b.percent,f.percent);
      result(k==0 || k==5 || k>=12?success:std::abs(b.percent-expected[k])<.02f,checks[k]);
    }
  }
  if(p.id=="f53") {
    struct Trial {const char* label; int slot,choice; float range,damage;};
    const Trial trials[]={
      {"laser",0,1,3,5},{"petal",0,2,1.5f,13},{"stealth",1,1,2,12.1f},{"stealth_full",1,1,2,18},
      {"homing",1,2,2.6f,7.5f},{"super",1,2,3,14.5f},{"jump_kick",2,1,.74f,9},{"arm_rocket",2,2,.8f,0},
      {"drop",3,1,1,11},{"vortex",3,2,.8f,4},{"reflect",3,0,3.6f,9},{"absorb",3,2,3.6f,0},
      {"stored",0,0,2,0},{"tilt_mid",0,0,1.14f,10.5f},{"tilt_far",0,0,1.69f,8},{"tilt_late",0,0,.8f,8},
      {"rear_low",0,0,-.8f,14},{"air_far",0,0,2.6f,6},{"air_close",0,0,.42f,10},
      {"air_late",0,0,-.83f,11},{"air_low_late",0,0,.8f,12},{"mid_kick",2,1,.8f,8},{"late_kick",2,1,.8f,6}};
    for(int k=0;k<int(std::size(trials));++k) {
      const auto& r=trials[k];
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={r.range,0};f.facing=1;b.facing=-1;
      if(k==11) f.percent=20;
      float height=0;int saved=0;bool deltas=true;
      for(int t=0;t<172;++t) {
        std::array<Input,8> in{};auto& c=in[0];
        if(r.choice && (t==1 || (t==3 && r.choice==2))) c.cycle=r.slot+1;
        if(t==(k==10 || k==11?21:6)) {
          if(k>=13 && k<=20) {
            if(k>=17) {f.grounded=false;f.p.y=.84f;f.v.y=1.13f;}
            c.attack=k!=16;c.heavy=k==16;c.x=k==19?-1:k==13 || k==14 || k==17?1:0;
            c.y=k==15?1:k==16 || k==18 || k==20?-1:0;
          } else {c.special=true;c.x=r.slot==1;c.y=r.slot==2?1:r.slot==3?-1:0;c.walk=k==4;}
        }
        if(k==3 && t>6 && t<72)c.special=true;
        if(k==12) {c.special=(t>=6 && t<=35) || t==57;c.shield=t==35;}
        in[1].special=(k==10 || k==11) && t==3;
        if((k==15 || k>=19) && !f.hits) b.p.x=f.frame>=f.move.start+(k==15?2:k==22?8:3)?r.range:4.f;
        if(k==22 && !f.hits && f.frame>=f.move.start+8) {b.grounded=false;b.p.y=1.45f;b.v.y=0;}
        float before=b.percent;
        state.step(in);
        if((k==1 || k==8) && b.percent>before) {
          float delta=b.percent-before;
          std::printf("Contact %s %d %.2f\n",r.label,f.hits,delta);
          deltas&=std::abs(delta-(k==1?(f.hits==6?6.5f:1.3f):(f.hits==2?9.f:2.f)))<.01f;
        }
        height=std::max(height,f.p.y);saved=std::max(saved,f.stored_light);
      }
      std::printf("Prism %s hits %d damage %.3f self %.2f height %.2f stored %d\n",r.label,f.hits,b.percent,f.percent,height,saved);
      result(deltas && f.selection[r.slot]==r.choice && std::abs(b.percent-(k==12?4+22.f*saved/48:r.damage))<.025f &&
        (k!=7 || height>2) && (k!=12 || (saved>0 && !f.stored_light)) && f.percent==(k==11?14:0),r.label);
    }
  }
  if(p.id=="f53") {
    for(int k=0;k<4;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k>=2?3.4f:.71f,0};f.facing=1;b.facing=-1;
      if(k>=2) f.selection[k==2?1:2]=2;
      int contacts=0;bool order=true;float drift=0;
      for(int t=0;t<94;++t) {
        std::array<Input,8> in{};auto& c=in[0];
        if(k<2) {c.grab=t==3;if(t==20){c.x=k==0?-1:0;c.y=k==1;}}
        else if(t==2) {c.special=true;c.x=k==2;c.y=k==3;c.walk=true;}
        if(k==2 && t==12) {b.grounded=false;b.p.y=1.42f;b.v.y=4.f;}
        if(k==3 && t>=11 && t<35) c.x=-1;
        float before=b.percent;
        state.step(in);
        if(k==2) for(auto& o:state.objects) if(o.owner==0) drift=std::max(drift,o.p.y-.78f);
        if(k==3) drift=std::max(drift,-f.p.x);
        if(k<2 && b.percent>before) {
          order&=b.held_by<0 && b.percent-before==(contacts?3:7);++contacts;
        }
      }
      if(k>=2) std::printf("Prism travel %d %.3f damage %.2f\n",k,drift,b.percent);
      result(k<2?order && contacts==2+k:k==2?drift>.45f && b.percent==7.5f:drift>.8f && !b.percent,
        k==0?"back_release":k==1?"up_release":k==2?"homing_rise":"steering");
    }
  }
  if(p.id=="f54") {
    const char* labels[]={"no_target","outside_lock","burst_gap","warp_right","warp_diagonal","counter_miss","counter_heavy","loop_jab","tip_wing","rear_wing","middle_column","tip_column","late_base","late_middle","late_tip","low_air","late_dash","late_wing","vortex_pull"};
    const float dmg[]={0,0,0,0,0,0,19.5f,0,13,15,12,9,13,9,7,5,7,13,40.8f};
    for(int k=0;k<19;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k==0 || k==9?-.78f:k==1?6.4f:k==8?1.73f:k==18?4.7f:.72f,0};f.facing=1;b.facing=-1;
      if(k==16)f.v.x=p.run;
      if(k==18)f.meter=100;
      float max_x=0,high=0;bool loop=false,finish=false,pull=false;
      for(int t=0;t<161;++t) {
        std::array<Input,8> in{};auto& c=in[0];
        if(t==0){
          if(k<7){c.special=true;c.y=k==3 || k==4?1:k>4?-1:0;c.x=k==2;}
          else if(k==7 || k==15 || k==16) {c.attack=true;c.y=k==15?-1:0;c.x=k==16;}
          else if(k==18)c.signature=true;
          else {c.heavy=true;c.y=k==9 || k==17?-1:k>=10?1:0;}
        }
        if(k==6 && t==1)in[1].heavy=true;
        if(k==7 && t>=30 && t<62)c.attack=true;
        if((k==3 || k==4) && t>0 && t<12) {c.x=1;c.y=k==4;}
        if(k>=10 && k<=17 && !f.hits) {
          if(k==15 || k==10 || k==11 || k==13 || k==14) {b.grounded=false;b.p.y=k==15?.56f:k==10 || k==13?1.68f:3.26f;b.v.y=0;}
          if(k>=12 && k!=15)b.p.x=f.p.x+(f.frame>=f.move.start+4?.58f:3.2f);
        }
        float prior=b.percent;
        state.step(in);max_x=std::max(max_x,f.p.x);high=std::max(high,f.p.y);
        pull|=f.hits>=3 && f.hits<13 && b.p.x<3.1f;
        loop|=std::abs(b.percent-prior-.6f)<.01f;
        finish|=std::abs(b.percent-prior-3.5f)<.01f;
      }
      std::printf("Halo %s contacts %d damage %.2f x %.2f y %.2f\n",labels[k],f.hits,b.percent,max_x,high);
      result(k==7?loop && finish && f.hits>5:std::abs(b.percent-dmg[k])<.03f && (k!=3 || max_x>3.4f) &&
        (k!=4 || (high>2.4f && max_x>2.4f)) && (k!=18 || pull) && (k>=2 || !f.hits),labels[k]);
    }
  }
  if(p.id=="f55") {
    const char* tests[]={"cherry","strawberry","orange","apple","melon","galaxian","bell","key","early_pellet","full_pellet","curve","three_bounces","guest_bounce","water_push","tumble","mid_roll","late_roll","late_back","outer_ghost","late_side","late_up","late_down","rear_ghost"};
    const float targets[]={4.3f,6,7.5f,9.5f,12,9,7.5f,16,4,12,0,0,0,0,13,8.5f,6,7,16,9,8,7,13};
    for(int k=0;k<23;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k==8?.71f:k==9?5.1f:k==10 || k==11 || k==12?5.f:k==14?3.56f:k==18?1.32f:k==22?-.81f:2.1f,0};
      f.facing=1;b.facing=-1;
      float peak=0,shift=0;int jumps=0;bool guest=false;
      if(k>=15 && k<=17){f.grounded=false;f.p.y=.83f;f.v.y=2.1f;}
      for(int t=0;t<210;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<8)c.special=t<=10+k*8;
        if(k>=8 && k<11){c.special=t==0 || (k!=8 && t<64);c.x=t==0;if(k==10 && t>=12 && t<=35)c.y=1;}
        if(k>=11 && k<15 && t==0){c.special=true;c.y=k<13?1:-1;}
        if(k==12 && t==24){b.p={.19f,.66f};b.v.y=-3;b.grounded=false;}
        if(k==14 && t==51){c.heavy=true;c.x=1;}
        if(k>=15 && t==0){c.attack=k<=17;c.heavy=!c.attack;c.x=k==17?-1:k==18 || k==19?1:0;c.y=k==20?1:k>=21?-1:0;}
        if(((k>=15 && k<=17) || (k>=19 && k<=21)) && !f.hits)
          b.p.x=f.frame>=f.move.start+(k==15?3:k==17?4:k==20?8:6)?(k==17?-.74f:.75f):4.f;
        state.step(in);
        if(k==8 && b.percent>0)break;
        peak=std::max(peak,f.p.y);shift=std::max(shift,b.p.x-2.1f);guest|=b.v.y>9;
        jumps=std::max(jumps,f.slope);
      }
      std::printf("Orchard %s dmg %.2f rise %.2f shift %.2f jumps %d\n",tests[k],b.percent,peak,shift,jumps);
      result(k==10?peak>.63f:k==11?jumps==3 && peak>3.7f:k==12?guest:k==13?shift>.25f:
        std::abs(b.percent-targets[k])<.02f,tests[k]);
    }
  }
  if(p.id=="f55") {
    for(int k=0;k<6;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k==0?2.1f:5.5f,0};f.facing=1;b.facing=-1;
      if(k==1) {
        state.arenas[state.arena].shelves.push_back({-1,5,1.44f,1.44f});
        f.p.y=1.44f;
      }
      bool bounced=false;float delta=0;
      for(int t=0;t<215;++t) {
        std::array<Input,8> in{};
        if(!t){in[0].special=true;in[0].y=k==0?-1:k==1?0:1;}
        if(k==0 && t==52){in[1].heavy=true;in[1].x=-1;}
        if(k>=2 && f.slope==k/2 && f.frame>=f.move.start+(k%2?5:1) && f.action==Action::Special && !f.hits) {
          b.p=f.p+glm::vec2(.61f,.18f);b.grounded=false;b.v.y=f.v.y;
        }
        state.step(in);
        if(k==1)for(const auto& o:state.objects)if(o.kind==PlatformFight::Object::Kind::Fruit && o.age>16 && o.p.y>1.64f && o.v.y>2)bounced=true;
        if(k>=2 && b.percent>0){delta=b.percent;break;}
      }
      if(k==1)state.arenas[state.arena].shelves.pop_back();
      const char* labels[]={"return_hydrant","shelf_cherry","jump_early_min","jump_early_max","jump_mid_min","jump_mid_max"};
      const float values[]={13,0,5,7,6,8.42f};
      std::printf("Orchard %s self %.2f contact %.2f\n",labels[k],f.percent,delta);
      result(k==0?std::abs(f.percent-13)<.02f:k==1?bounced:std::abs(delta-values[k])<.02f,labels[k]);
    }
  }
  if(p.id=="f56") {
    const char* names[]={"elthunder","arcthunder","wind_loop","bronze_side","bronze_up","bronze_down","bronze_n","bronze_f","bronze_b","bronze_u","bronze_d","levin_peak","levin_side_late","levin_up_late","levin_low_late","levin_f_late","levin_b_late","levin_u_late","levin_d_late","late_dash","levin_restock","tome_restock","dry_drain","hold_bronze"};
    const float damage[]={11,23.6f,0,9.6f,9,8,6.9f,7.5f,9,7.8f,7.2f,15,10,10,12,5,5,5,8,6,0,0,0,7.5f};
    for(int k=0;k<24;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k<2?2.f:k==8?-.74f:k>=20 && k<=22?4.2f:.74f,0};f.facing=1;b.facing=-1;
      if(k>=3 && k<=10) {f.uses[0]=0;f.restore[0]=600;}
      if(k==20)f.uses[0]=1;
      if(k==21)f.uses[4]=1;
      if(k==19)f.v.x=p.run;
      if((k>=6 && k<=10) || (k>=15 && k<=18) || k==23) {f.grounded=false;f.p.y=.82f;f.v.y=2.5f;}
      bool loop=false,end=false,spent=false,blocked=false;
      for(int t=0;t<(k==20 || k==21?790:162);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<2)c.special=t<(k==0?33:47);
        if(k==2)c.attack=t==0 || (t>=30 && t<69);
        if(t==0 && k>=3){
          if(k==21 || k==22){c.special=true;c.y=-1;}
          else{
            c.heavy=k<=5 || (k>=11 && k<=14) || k==20;c.attack=!c.heavy;
            c.x=k==8 || k==16?-1:k==6 || k==4 || k==5 || k==9 || k==10 || k==11 || k==13 || k==14 || k==17 || k==18?0:1;
            c.y=k==4 || k==9 || k==11 || k==13 || k==17?1:k==5 || k==10 || k==14 || k==18?-1:0;
            c.walk=k==23;
          }
        }
        if(t==84 && k==21){c.special=true;c.y=-1;}
        if(t==84 && k==20){c.heavy=true;c.x=1;}
        if(k>=11 && k<=19 && !f.hits)b.p.x=f.p.x+(f.frame>=f.move.start+(k==11?2:k==19?3:5)?k==16?-.72f:.72f:3.2f);
        float prev=b.percent;state.step(in);
        loop|=std::abs(b.percent-prev-.9f)<.01f;end|=std::abs(b.percent-prev-2)<.01f;
        if(k==20 || k==21) {
          spent|=f.restore[k==20?0:4]>0;
          if(t==86)blocked=k==20?!f.levin:f.action!=Action::Special;
        }
      }
      std::printf("Tome %s %.2f hits %d spent %d blocked %d\n",names[k],b.percent,f.hits,spent,blocked);
      result(k==20 || k==21?spent && blocked && f.uses[k==20?0:4]==(k==20?8:3):k==2?loop && end:
        std::abs(b.percent-damage[k])<.025f && (k!=22 || f.percent==0) && (k!=23 || f.uses[0]==8),names[k]);
    }
  }
  if(p.id=="f56") {
    for(int k=0;k<4;++k) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={k>=2?.74f:3.5f,0};f.facing=1;b.facing=-1;
      if(k<2)f.uses[k?4:0]=1;
      if(k==2){f.uses[2]=0;f.restore[2]=720;}
      if(k==3){f.uses[3]=0;f.restore[3]=360;}
      bool spawned=false,picked=false,thrown=false,illegal=false;
      for(int t=0;t<185;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<2) {
          if(!t){c.heavy=!k;c.special=k;c.x=!k;c.y=k?-1:0;}
          c.grab=t==84 || t==101;
        }else{
          c.attack=t==3 || (k==3?t>=32 && t<58:t==32 || t==61);
          if(t>22 && b.p.x-f.p.x>.91f && !c.attack)c.x=1;
        }
        state.step(in);
        if(k>=2 && f.action==Action::Jab && f.variant==k)illegal=true;
        for(const auto& o:state.objects)if(o.kind==PlatformFight::Object::Kind::Ruin) {
          spawned|=o.pulse_tick==-1;picked|=o.pulse_tick==0;thrown|=o.pulse_tick==-2;
        }
      }
      const char* labels[]={"broken_blade","discarded_tome","empty_fire_jab","empty_wind_loop"};
      std::printf("Discard %s spawn %d pickup %d release %d damage %.2f\n",labels[k],spawned,picked,thrown,b.percent);
      result(k<2?spawned && picked && thrown && b.percent==(k?5:8):!illegal && std::abs(b.percent-3.5f)<.01f,labels[k]);
    }
  }
  if(p.id=="f56") {
    for(int k=1;k<=3;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={-5,0};f.facing=1;b.facing=-1;f.uses[k]=1;
      bool spent=false,locked=false;
      for(int t=0;t<765;++t) {
        std::array<Input,8> in{};
        if(!t || t==145){in[0].special=true;in[0].x=k==2;in[0].y=k==3;}
        state.step(in);
        if(t==45)spent=f.uses[k]==0 && f.restore[k]>0;
        if(t==147)locked=f.action!=Action::Special;
      }
      result(spent && locked && f.uses[k]==(k==1?20:k==2?6:18),k==1?"thunder_restock":k==2?"fire_restock":"wind_restock");
    }
  }
  if(p.id=="f23"){
    const char* labels[]={"palm","curl","inspect","late_dash","leg","apex","arm","late_neutral","inside_forward","inside_back","inside_down","up_close","up_mid","up_mid_close","up_late","up_late_close","air_punch","air_reverse","sky_choke","release_side","release_up","uppercut","rush_leg","air_rush","late_rush","landing","charge","late_charge","miss"};
    float want[]={0,0,0,11,13,13,21,14.25f,17,17,17,12,12,10,8,6,38,40,15,4,6,7,14,23,22,8,45,35,0};
    for(int k=0;k<29;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+1.67f;
      if(k==4 || k==6 || k==22)b.p.x=a.p.x+.44f;
      if(k==5)b.p.x=a.p.x+1.67f;
      if(k>=7 && k<=15){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.33f;a.v.y=b.v.y=5;
        if(k!=7 && k!=12 && k!=14)b.p.x=a.p.x+(k==9?-.43f:.43f);
      }
      if(k==16 || k==17 || k==18 || k>=23 && k<=25){a.grounded=false;a.p.y=1.32f;a.v.y=3.1f;}
      if(k==17)b.p.x=a.p.x-.81f;
      if(k==18 || k==19)b.p.x=a.p.x+1.57f;
      if(k==21){b.grounded=false;b.p.y=5;b.v.y=2;}
      if(k>=23 && k<=25)b.p.x=a.p.x+(k==23?.86f:k==24?2.09f:2.55f);
      if(k==26 || k==27 || k==28)b.p.x=a.p.x+(k==26?3.13f:k==27?5.76f:-3.11f);
      bool taunt=false,held=false;
      for(int t=0;t<(k==16 || k==17?116:k>=26?110:80);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k==3 || k==4 || k==5)c.attack=true,c.x=k!=5,c.y=k==5;
          if(k==6)c.heavy=true,c.y=1;
          if(k>=7 && k<=15)c.attack=true,c.x=k==8?1:k==9?-1:0,c.y=k>=11?1:k==10?-1:0;
          if(k>=16 && k<=25)c.special=true,c.x=k==18 || k==19,c.y=k==20 || k==21?1:k>=22?-1:0;
          if(k>=26)c.signature=true;
        }
        if(k==17 && t==13)c.x=-1;
        if((k==19 || k==20) && a.caught>=0)in[1].jump=in[1].attack=true;
        if(k==3 || k>=12 && k<=15 || k==24)b.protection=a.frame<a.move.start+(k==24?5:k>=14?6:3)-1?2:0;
        if(k==7)b.protection=a.frame<7 || a.frame>=13 && a.frame<18?2:0;
        if(k==25)b.protection=a.p.y>.2f?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        held|=a.caught==1;
        state.camera={(a.p.x+b.p.x)*.5f,std::max(1.45f,a.p.y+.88f)};state.view_width=std::max(6.8f,std::abs(a.p.x-b.p.x)+5.3f);
        if((t<32 || k==5 && t<60 || (k==16 || k==17) && t>=55 && t<89 || k>=18 && k<=21 && t<56 || k>=26 && t<79) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k>=18 && k<=20)ok&=held;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f48"){
    const char* labels[]={"hip","twirl","crouch","spinner","body","late_smash","rear","back_n","late_n","mid_up","late_up","ring","late_ring","recall","remote","lost","remote_bits","outside","rejoin"};
    float want[]={0,0,0,9,17,17,13,12,10,9,6,12,11,0,4.5f,0,9,0,0};
    const char* names[]={"jab","dash","tilt","rise","low","heavy","bend","twin","loop","somersault","kick","saturn","meteor"};
    float solo[]={7,7,7.5f,10,5.5f,12,12,7,10,8,11,10,8};
    float remote[]={4,3,4.5f,8,3.5f,7,6,5,3,3,4,4,5};
    for(int test=0;test<45;++test){
      int k=test<19?test:-1,idx=k<0?(test-19)%13:-1;bool away=test>=32;
      std::string label=k>=0?labels[k]:std::string(away?"luma_":"solo_")+names[idx];
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.14f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==4)b.p.x=a.p.x+.45f;
      if(k==6)b.p.x=a.p.x-.81f;
      if(k>=7 && k<=12 || idx>=8){
        a.p.x=0;b.p.x=k==7 || idx==10?-.74f:k==11?1.14f:.74f;
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.2f;a.v.y=b.v.y=4.6f;
      }
      if(k==13 || k==18)b.p.x=a.p.x-2.2f;
      if(k==14 || k==15 || k==16)b.p.x=a.p.x+(k==16?6.5f:5.13f);
      if(k==17)b.p.x=a.p.x+6.55f;
      if(k<0){
        if(idx==1)a.v.x=p.run;
        if(away){a.star_mode=2;a.star_pos=a.p+glm::vec2(4.2f,.99f);b.p.x+=4.2f;}
        else a.star_wait=203;
      }
      bool taunt=false,separate=false,recall=false,lost=false,returned=false;
      for(int t=0;t<(k==15?337:k==13 || k==14 || k==16 || k==18 || k==17?146:k==3 || idx==0?123:69);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k>=0 && k<3)c.taunt=k+1;
          if(k==4 || k==5 || k==6)c.heavy=true,c.x=k==4,c.y=k==5?1:k==6?-1:0;
          if(k>=7 && k<=12)c.attack=true,c.y=k>=11?-1:k>=9?1:0;
          if(k>=13 && k!=17)c.special=true;
          if(k==17)c.signature=true;
          if(idx>=1){
            c.heavy=idx>=5 && idx<=7;c.attack=!c.heavy;
            c.x=idx==1 || idx==2 || idx==5 || idx==9?1:idx==10?-1:0;
            c.y=idx==3 || idx==6 || idx==11?1:idx==4 || idx==7 || idx==12?-1:0;
          }
        }
        if(idx==0)c.attack=t==3 || t==32 || t==61;
        if(k==3 && t<50)c.attack=true;
        if(k==5 || k==8 || k==9 || k==10 || k==12)b.protection=a.frame<a.move.start+(k==10?7:3)-1?2:0;
        if(k==13 && t==52)c.special=true;
        if(k==14 && t==54)c.attack=true,c.x=1;
        if(k==15 && t==52)in[1].heavy=true,in[1].x=-1;
        if(k==15 && t==100)c.special=true,c.x=1;
        if(k==16 && t==56)c.special=true,c.x=1;
        if(k==18 && t>=50 && t<=89)c.x=-1;
        if(k==18 && t==100)c.special=true;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        separate|=a.star_mode==2;recall|=a.star_mode==3;lost|=a.star_wait>0;
        if(lost && !a.star_wait)returned=true;
        state.camera={(a.p.x+b.p.x)*.5f,(a.p.y+b.p.y)*.5f+1.01f};
        state.view_width=std::max(6.63f,std::max((std::abs(a.p.y-b.p.y)+4.4f)*1.42f,std::abs(a.p.x-b.p.x)+4.4f));
        if(k==13 || k==18){state.camera.x=0;state.view_width=12.8f;}
        if((k>=0 || idx==0 || idx==2 || idx==5 || idx==9) && (idx==0 || t<49 || k==3 && t<101 || k>=13 && t<116 || k==15 && t>=293) && !capture(label,t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-(k<0?(away?remote[idx]:solo[idx]):want[k]))<.011f;
      if(k>=0 && k<3)ok&=taunt;
      if(k==3)ok&=a.hits==14;
      if(k==13 || k==18)ok&=separate && recall && !a.star_mode;
      if(k==14 || k==16)ok&=separate;
      if(k==15)ok&=lost && returned;
      result(ok,label);
    }
  }
  if(p.id=="f45"){
    const char* labels[]={"shuffle","cheer","scratch","pot_late","wave","ball","dig","late_n","mid_f","late_f","mid_b","late_b","up1","up2","up3","up1_late","up2_late","up3_late","down1","down2","down3","down1_late","down2_late","down3_late","ride","ride_late","ride_pop","solo_late","solo_pop","plant","top","axe","chip","fall","fall_late","collateral","bail","purple_return","one_balloon","no_balloons"};
    float want[]={0,0,0,6,10,17,3,5,4,2.5f,5,3,8,10,13,4,5,6,8,10,13,4,5,6,15.4f,11,18,5,12,0,13,14,3,25,15,25,0,10.4f,0,0};
    for(int k=0;k<40;++k){
      auto saved=state.profiles[0];
      if(k==37){auto& x=state.profiles[0];x=p;x.id="f40";x.name="Olimar";x.height=1.19f;x.width=.74f;x.preview_dir="res://work/fighter-sheets/local-modeller-89/f40/game/";x.specials[1]={10,1,36,1,{9.1f,0,0,0}};}
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+3.38f;
      if(k==4 || k==6)b.p.x=a.p.x+1.36f;
      if(k>=7 && k<=23){
        a.p.x=0;b.p.x=.76f;a.grounded=b.grounded=false;a.p.y=b.p.y=1.27f;a.v.y=b.v.y=4.6f;
        if(k>=8 && k<12)b.p.x=(k<10?1:-1)*(k%2?4.09f:2.76f);
        if(k>=12)a.harvest=(k-12)%3;
      }
      if(k>=24 && k<=28)b.p.x=a.p.x+(k==24?1.82f:k==25 || k==27?3.69f:9.12f);
      if(k>=29 && k<=34)b.p.x=a.p.x+(k==32?2.54f:k==33?2.52f:k==34?3.46f:k==31?.59f:1.05f);
      if(k==35)b.p.x=a.p.x+3.1f;
      if(k==36 || k>=38)a.p.x=-8,b.p.x=-4;
      if(k==37){b.p.x=a.p.x+2.93f;b.buds[0]=4;}
      bool taunt=false,tree=false,stored=false,riding=false,cut=false;float peak=0;
      int ticks=k==35?138:k==37?105:k>=31 && k<=34?185:k==30?98:76;
      for(int t=0;t<ticks;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k==3 || k==4)c.attack=true,c.x=k==3,c.y=k==4?-1:0;
          if(k==5 || k==6)c.heavy=true,c.x=k==5,c.y=k==6?-1:0;
          if(k>=7 && k<=23)c.attack=true,c.x=k>=8 && k<=11?(k<10?1:-1):0,c.y=k>=12?(k<18?1:-1):0;
          if(k>=24 && k<=28)c.special=true,c.x=1;
          if(k==35)c.signature=true;
          if(k==36 || k>=38)c.special=true,c.y=1;
          if(k==37)in[1].special=true,in[1].x=-1;
        }
        if(k==5 || k==7 || k>=15 && k<=17 || k>=21 && k<=23)b.protection=a.frame<a.move.start+2?2:0;
        if(k>=24 && k<=26 && t<19)c.special=true;
        if(k>=29 && k<=34 && t%43==0 && (t==0 || k!=29 && t<=43 || k>=31 && t<=86 || k>=33 && t<=129))c.special=true,c.y=-1;
        if(k==31 && t<80 || (k==33 || k==34) && t<132)b.protection=2;
        if(k==30 && t==52)b.p.y=1.81f,b.grounded=false,b.v.y=1;
        if(k==36 && t==28)c.shield=true;
        if(k==37 && (t==7 || t==56))c.special=true;
        if(k>=38 && (t==14 || k==39 && t==22)){
          PlatformFight::Object o{};o.kind=PlatformFight::Object::Kind::Ember;o.owner=1;o.source_profile=b.profile;
          o.p=a.p+glm::vec2(t==14?-.42f:.42f,1.96f);o.life=15;o.radius=.17f;o.impact={4,5,7,42};state.objects.push_back(o);
        }
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        stored|=a.stored_light;peak=std::max(peak,a.p.y);
        if(k==36 && t==30)cut=!a.power;
        if(k>=38 && t==24)cut=a.power==(k==38?1:0);
        for(auto& o:state.objects){tree|=o.pressure==5;riding|=o.pressure==9 && o.mark;}
        state.camera={(a.p.x+b.p.x)*.5f,(a.p.y+b.p.y)*.5f+1.06f};
        state.view_width=std::max(6.61f,std::max((std::abs(a.p.y-b.p.y)+4.4f)*1.42f,std::abs(a.p.x-b.p.x)+4.4f));
        if((k<12 || k==14 || k==23 || k>=24) && (t<42 || k>=24 && (k<29 || k==35 || k>=36 || k==30 || k>=31 && t>=78)) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.011f;
      if(k<3)ok&=taunt;
      if(k>=24 && k<=28)ok&=riding==(k<=26);
      if(k>=29 && k<=34)ok&=tree;
      if(k==37)ok&=stored && !a.stored_light;
      if(k==36 || k>=38)ok&=cut && peak>1;
      result(ok,labels[k]);if(k==37)state.profiles[0]=saved;
    }
  }
  if(p.id=="f43"){
    const char* labels[]={"fairy","conduct","panic","body","rear","back_air","late_up","late_down","air_hook","tether","strong","far","return_arc","air_spin","charged_spin","outer","miss","landing"};
    float want[]={0,0,0,6,13,7,11,14,4,0,9.6f,5,3,14,20,5.4f,0,5};
    for(int k=0;k<18;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+1.06f;
      if(k==4)b.p.x=a.p.x-.85f;
      if(k>=5 && k<=8 || k==17){a.p.x=0;b.p.x=k==5?-.75f:k==8?2.27f:.74f;a.grounded=false;a.p.y=1.76f;a.v.y=4;}
      if(k>=5 && k<=8)b.grounded=false,b.p.y=a.p.y,b.v.y=a.v.y;
      if(k==9)b.p.x=a.p.x+2.24f;
      if(k==10 || k==12)b.p.x=a.p.x+1.75f;
      if(k==11)b.p.x=a.p.x+3.88f;
      if(k==13){a.p.x=-8;b.p.x=-7.32f;a.grounded=b.grounded=false;a.p.y=b.p.y=1.36f;a.v.y=b.v.y=3;}
      if(k==15)b.p.x=a.p.x+3.98f;
      if(k==16)b.p.x=a.p.x+5;
      bool taunt=false,grabbed=false,returned=false;
      for(int t=0;t<(k==14?161:k==16?127:k==9?32:k==10 || k==11?32:88);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k==3 || k>=5 && k<=7 || k==17)c.attack=true,c.x=k==3,c.y=k==6?1:k==7 || k==17?-1:0;
          if(k==4)c.heavy=true,c.y=-1;
          if(k==8 || k==9)c.grab=true;
          if(k>=10 && k<=15)c.special=true,c.x=k<=12,c.y=k==13 || k==14?1:k==15?-1:0;
          if(k==16)c.signature=true;
        }
        if(k==10 && t==4 || k==14 && t<62)c.special=true;
        if(k==6 || k==7)b.protection=a.frame<a.move.start+2?2:0;
        if(k==12)b.protection=t<34?2:0;
        if(k==17)b.protection=a.p.y>.25f?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;grabbed|=a.caught==1;
        for(auto& o:state.objects)if(o.age>=25 && o.v.x<0)returned=true;
        state.camera={(a.p.x+b.p.x)*.5f,(a.p.y+b.p.y)*.5f+.86f};state.view_width=std::max(6.3f,std::max((std::abs(a.p.y-b.p.y)+3.25f)*1.36f,std::abs(a.p.x-b.p.x)+4.4f));
        if((t<=52 || k>=12 && k<=15) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.011f;
      if(k<3)ok&=taunt;
      if(k==9)ok&=grabbed;
      if(k==12)ok&=returned;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f40"){
    float high[4]={};
    const char* colors[]={"red","yellow","blue","white","purple"};
    const char* kinds[]={"clean","mid","late","near","far","high_late","low","low_late","fair","bair","uair","dair","forward","back","up","down","send"};
    const float expected[][17]={
      {20.3f,14,8.4f,18.2f,14,15.4f,15.4f,12.6f,11.9f,15.12f,12.6f,12.6f,5.6f,7.2f,6.4f,6.6f,15.1f},
      {14.5f,10,6,13,10,11,11,9,8.5f,10.8f,9,9,7,9,8,8,12.5f},
      {14.5f,10,6,13,10,11,11,9,8.5f,10.8f,9,9,11.9f,15.3f,13.5f,12.9f,12.5f},
      {11.6f,8,4.8f,10.4f,8,8.8f,8.8f,7.2f,6.8f,8.64f,7.2f,7.2f,7,9,8,7.8f,19.3f},
      {23.2f,16,9.6f,20.8f,16,17.6f,17.6f,14.4f,13.6f,17.28f,14.4f,14.4f,7,9,8,8.6f,6}
    };
    const char* other[]={"roll_lie","hop_twice","sway","lift0","lift1","lift2","lift3","arm","rear","unpacked","outer","no_squad","pluck_cycle"};
    for(int n=0;n<98;++n){
      int k=n<85?n%17:n-85+17,color=n<85?n/17:0;
      std::string label=n<85?std::string(colors[color])+"_"+kinds[k]:other[k-17];
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;a.buds[0]=color;
      if(k==4)b.p.x=a.p.x+1.36f;
      if(k>=8 && k<=11){a.p.x=0;b.p.x=k==9?-.75f:.75f;a.grounded=b.grounded=false;a.p.y=b.p.y=1.22f;a.v.y=b.v.y=5;}
      if(k==16 || k==26)b.p.x=a.p.x+2.15f;
      if(k>=20 && k<=23){a.sprouts=k-20;a.p.x=-8;b.p.x=-6;}
      if(k==24)b.p.x=a.p.x+.42f;
      if(k==25)b.p.x=a.p.x-.74f;
      if(k==26)a.buds[0]=4;
      if(k==27)b.p.x=a.p.x+2.18f;
      if(k==28 || k==29)a.sprouts=0;
      bool taunt=false;
      for(int t=0;t<(k==27?182:k==29?130:k==16?100:70);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<8 || k==25 || k==28)c.heavy=true,c.x=k<3 || k==28,c.y=k>=3 && k<=5?1:k==28?0:k>=6?-1:0;
          if(k>=8 && k<=11)c.attack=true,c.x=k==8?1:k==9?-1:0,c.y=k==10?1:k==11?-1:0;
          if(k==16 || k==26)c.special=true,c.x=1;
          if(k>=17 && k<=19)c.taunt=k-16;
          if(k>=20 && k<=23)c.special=true,c.y=1;
          if(k==24)c.attack=true;
          if(k==27)c.signature=true;
        }
        if(k>=12 && k<=15){c.grab=t==3;if(t==20)c.x=k==12?1:k==13?-1:0,c.y=k==14?1:k==15?-1:0;}
        if(k==29)c.special=t%40==0;
        int delay=k==1?3:k==2?7:k==5 || k==7?4:0;
        if(delay)b.protection=a.frame<a.move.start+delay-1?2:0;
        if(k==26)for(auto& o:state.objects)o.overdrive=true;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-17;
        if(k>=20 && k<=23)high[k-20]=std::max(high[k-20],a.p.y);
        if(k==16 || k>=17 && k<20 || k==20 || k==23 || k>=24){
          state.camera={(a.p.x+b.p.x)*.5f,(a.p.y+b.p.y)*.5f+.86f};state.view_width=std::max(6.3f,std::max((std::abs(a.p.y-b.p.y)+3.25f)*1.36f,std::abs(a.p.x-b.p.x)+4.4f));
          if(k==27)state.camera.y=2.1f,state.view_width=8.25f;
          if(!capture(label,t,c,false))return 2;
        }
      }
      bool ok=std::abs(b.percent-(k<17?expected[color][k]:k==24?3.f:k==25?11.f:k==26?10.4f:k==27?41.5f:0.f))<.011f;
      if(k>=17 && k<=19)ok&=taunt;
      if(k>=20 && k<=23){ok&=high[k-20]>1 && (k==20 || high[k-20]<high[k-21]);std::printf("lift %d %.3f\n",k-20,high[k-20]);}
      if(k==29)ok&=a.sprouts==3 && a.buds[0]==2 && a.buds[1]==3 && a.buds[2]==4;
      result(ok,label);
    }
  }
  if(p.id=="f38"){
    const char* labels[]={"legs_run","flip","windmill","late_dash","legs","late_n","last_n","late_back","late_d","last_d","rear","home","miss","hop","full_dash","jump_dash","jump_charge","full_charge","spring_drop","bounce","guard"};
    float want[]={0,0,0,6,9,8,5,10,7,5,12,7,0,12,10.9f,3,6,13.6f,4,0,0};
    for(int k=0;k<21;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+2.08f;
      if(k==4)b.p.x=a.p.x+.43f;
      if(k>=5 && k<=9){a.p.x=0;b.p.x=k==7?-.72f:.72f;a.grounded=b.grounded=false;a.p.y=b.p.y=1.45f;a.v.y=b.v.y=5;}
      if(k==10)b.p.x=a.p.x-.82f;
      if(k==11)b.p.x=a.p.x-4.24f;
      if(k==12)b.p.x=a.p.x-8.42f;
      if(k==14 || k==15 || k==20)b.p.x=a.p.x+(k==14?3.67f:2.98f);
      if(k==16)b.p.x=a.p.x+1.71f;
      if(k==18 || k==19){a.p.x=-7;b.p.x=-6.68f;}
      if(k==18)a.p.y=2.56f,a.grounded=false;
      if(k==19)b.p.x=-3;
      bool taunt=false,turned=false,spring=false,bounced=false,blocked=false;
      for(int t=0;t<(k==17 || k==14 || k==19?125:70);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=9)c.attack=true,c.x=k==7?-1:k<5?1:0,c.y=k>=8?-1:0;
          if(k==10)c.heavy=true,c.y=-1;
          if(k>=11)c.special=true,c.x=k>=13 && k<=15 || k==20,c.y=k==16 || k==17?-1:k==18 || k==19?1:0;
        }
        if(k==20)in[1].shield=true;
        if((k==14 || k==17) && t<62)c.special=true;
        if((k==15 || k==16) && t==13)c.jump=true;
        if(k==3 || k>=5 && k<=9)b.protection=a.frame<a.move.start+(k==6 || k==9?7:3)-1?2:0;
        if(k==16)b.protection=t<13?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        turned|=a.facing<0 && a.v.x<0;
        for(auto& o:state.objects)if(o.kind==PlatformFight::Object::Kind::Wave)spring=true;
        bounced|=t>36 && a.v.y>12;
        blocked|=b.shield && b.shield_hp<49;
        state.camera={(a.p.x+b.p.x)*.5f,std::max(a.p.y,b.p.y)+.83f};state.view_width=std::max(6.75f,std::abs(a.p.x-b.p.x)+4.33f);
        if(k==18 || k==19){
          state.camera.y=(a.p.y+b.p.y)*.5f+.83f;
          state.view_width=std::max(state.view_width,(std::abs(a.p.y-b.p.y)+3.8f)*1.36f);
        }
        if((t<48 || (k==14 || k==17) && t<99 || k==19 && t<97) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k==13)ok&=a.hits==2;
      if(k==11)ok&=turned;
      if(k==18 || k==19)ok&=spring;
      if(k==19)ok&=bounced;
      if(k==20)ok&=blocked && a.p.x<b.p.x;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f35"){
    const char* labels[]={"flip","puff","roar","late_dash","tail","n_tail","back_body","back_tail","late_stomp","clean_claw","rear","miss_rush","far","cycle","late_head","late_body"};
    float want[]={0,0,0,10,7,9,11,14,8,13,16,0,38.3f,0,16.4f,19};
    for(int k=0;k<16;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+1.58f;
      if(k>=5 && k<=9){a.p.x+=2;b.p.x+=2;a.grounded=b.grounded=false;a.p.y=b.p.y=1.45f;a.v.y=b.v.y=5;}
      if(k==6 || k==7)b.p.x=a.p.x-(k==6?.46f:.9f);
      if(k==10)b.p.x=a.p.x-.82f;
      if(k==11)b.p.x=a.p.x-4.22f;
      if(k==12)b.p.x=a.p.x+5.51f;
      if(k==14)b.p.x=a.p.x+1.26f;
      bool taunt=false,locked=false,protected_swap=false;int forms=0;
      for(int t=0;t<(k==13?358:k==12?184:k==11?105:55);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=9)c.attack=true,c.x=k==5 || k==8?0:k==6 || k==7?-1:1,c.y=k==8?-1:0;
          if(k==10 || k>=14)c.heavy=true,c.y=k==10?-1:0,c.x=k>=14;
          if(k==12)c.signature=true;
          if(k==11)c.special=true,c.x=1;
        }
        if(k==13 && (t==0 || t==50 || t==155 || t==310))c.special=true,c.y=-1;
        if(k==3 || k==8 || k==9 || k>=14)b.protection=a.frame<a.move.start+(k==9?2:3)-1?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        if(t==61)locked=a.trainer==1;
        if(a.trainer && a.protection)protected_swap=true;
        forms|=1<<a.trainer;
        state.camera={(a.p.x+b.p.x)*.5f,1.55f};state.view_width=k==12?12.5f:std::max(5.6f,std::abs(a.p.x-b.p.x)+4.3f);
        if(k>=5 && k<=9){state.camera.y=std::max(a.p.y,b.p.y)+.91f;state.view_width=std::max(state.view_width,7.1f);}
        if((k!=13 || t<75 || t>=155 && t<=194 || t>=310) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k==13)ok&=locked && protected_swap && forms==7 && !a.trainer;
      if(k==11)ok&=a.percent==5 && a.p.x>1;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f33"){
    const char* labels[]={"tail_spin","flip","shell_spin","late_dash","late_n","late_f","early","mid","late","latest","rear","held_rush","far","cycle","push_miss"};
    float want[]={0,0,0,7,7,6,12,10,9,8,13,13.9f,38.3f,0,0};
    for(int k=0;k<15;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3){a.v.x=p.run;b.p.x=a.p.x+1.58f;}
      if(k==4 || k==5){a.grounded=b.grounded=false;a.p.y=b.p.y=1.45f;a.v.y=b.v.y=5;}
      if(k==10)b.p.x=a.p.x-.82f;
      if(k==12 || k==14)b.p.x=a.p.x+4.51f;
      bool taunt=false,locked=false,protected_swap=false;int forms=0;
      for(int t=0;t<(k==13?358:k==12?184:k==11?105:55);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=5)c.attack=true,c.x=k!=4;
          if(k>=6 && k<=10)c.heavy=true,c.y=k==10?-1:1;
          if(k==12)c.signature=true;
          if(k==14)c.special=true;
        }
        if(k==11 && t<62)c.special=true,c.x=1;
        if(k==13 && (t==0 || t==50 || t==155 || t==310))c.special=true,c.y=-1;
        if(k>=3 && k<=9)b.protection=a.frame<a.move.start+(k<6?3:k==6?2:6+3*(k-7))-1?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        if(t==61)locked=a.trainer==1;
        if(a.trainer && a.protection)protected_swap=true;
        forms|=1<<a.trainer;
        state.camera={(a.p.x+b.p.x)*.5f,1.55f};state.view_width=k==12?12.5f:std::max(5.6f,std::abs(a.p.x-b.p.x)+4.3f);
        if((k!=13 || t<75 || t>=155 && t<=194 || t>=310) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k==13)ok&=locked && protected_swap && forms==7 && !a.trainer;
      if(k==14)ok&=b.p.x-a.p.x>4.49f && b.p.x-a.p.x<4.53f;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f31"){
    const char* labels[]={"box_side","box_up","box_down","late_dash","body","air_fist","late_tilt","rear","leg","back_leg","late_leg","late_foot","late_up","outer","early","dropped","guide","plant","aim","miss","lift"};
    float want[]={3.1f,1.8f,3.1f,8,13,14,13.5f,14,14,14,9,10,10,8.6f,7,7,14,0,75,0,0};
    for(int k=0;k<21;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==1)b.p.x=a.p.x+1.31f;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+1.95f;
      if(k==4)b.p.x=a.p.x+.4f;
      if(k==5)b.grounded=false,b.p.y=.46f,b.v.y=3;
      if(k==7)b.p.x=a.p.x-.77f;
      if(k>=8 && k<=12){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.32f;a.v.y=b.v.y=5;
        b.p.x=a.p.x+(k==8?.43f:k==11?-.84f:k==12?.76f:-.42f);
      }
      if(k==13)b.p.x=a.p.x+3.55f;
      if(k==14 || k==15)b.p.x=a.p.x+(k==14?1.42f:2.68f);
      if(k==16)b.p.x=a.p.x+3.76f;
      if(k==18)b.p.x=a.p.x+2.88f;
      if(k==19 || k==20)b.p.x=a.p.x+6.54f;
      bool taunt=false,tile=false,guide=false,dropped=false;float peak=0;
      for(int t=0;t<(k<13?62:k>=18?153:97);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=6 || k>=8 && k<=12)c.attack=true,c.x=k==6 || k==12?0:k>=9?-1:1,c.y=k==6 || k==12;
          if(k==7)c.heavy=true,c.y=-1;
          if(k>=13 && k<=17 || k==20)c.special=true,c.x=k>=14 && k<=16,c.y=k==17?-1:k==20?1:0;
          if(k==18 || k==19)c.signature=true;
        }
        if(k==15 && t==17)c.shield=true;
        if(k==16 && t>=11 && t<14)c.y=1;
        if(k==18 && t>0 && t<=20)c.x=1;
        if(k==3 || k==6 || k>=10 && k<=12)b.protection=a.frame<a.move.start+(k<10?3:4)-1?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        peak=std::max(peak,a.p.y);
        for(auto& o:state.objects){tile|=o.pressure==3 && o.age>=70;guide|=o.v.y>4;dropped|=o.mark;}
        state.camera={(a.p.x+b.p.x)*.5f,std::max(1.46f,a.p.y+.92f)};state.view_width=std::max(6.4f,std::abs(a.p.x-b.p.x)+4.3f);
        if((t<43 || k>=13 && k<=17 && t<81 || k>=18 && t<121) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k==15)ok&=dropped;
      if(k==16)ok&=guide;
      if(k==17)ok&=tile;
      if(k==20)ok&=peak>2.6f;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f29"){
    const char* labels[]={"circular","toss","pose","late_dash","high","low","high_body","low_body","body","foot","back_leg","far","arm","base","middle","hold","kick","grab_air","stun","half","charged","edge","aim","miss","tether"};
    float want[]={0,0,0,5,8,8,6.5f,6.5f,6,6,10,6,2,3.2f,1.2f,4,14,5,4,5,6,32,41,0,0};
    for(int k=0;k<25;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+1.96f;
      if(k>=6 && k<=8 || k==12)b.p.x=a.p.x+.41f;
      if(k==9)b.p.x=a.p.x+1.05f;
      if(k==10 || k==17){a.grounded=b.grounded=false;a.p.y=b.p.y=1.33f;a.v.y=b.v.y=5;b.p.x=a.p.x+(k==10?-.44f:2.31f);}
      if(k==11 || k==14 || k==16 || k==24)b.p.x=a.p.x+1.75f;
      if(k==15 || k>=18 && k<=20)b.p.x=a.p.x+2.46f;
      if(k==21)b.p.x=a.p.x+2.02f;
      if(k==22)b.p.x=a.p.x+2.65f;
      if(k==23)b.p.x=a.p.x+5.51f;
      bool taunt=false,held=false;int stun=0;
      for(int t=0;t<(k==24?24:k<3?50:k>=18?149:72);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=10)c.attack=true,c.x=k==9?0:k==10?-1:1,c.y=k==4 || k==6?1:k==5 || k==7 || k==9?-1:0;
          if(k==11)c.heavy=true,c.y=-1;
          if(k>=12 && k<=16)c.special=true,c.x=k!=16,c.y=k==16?-1:0;
          if(k==17 || k==24)c.grab=true;
          if(k>=21 && k<=23)c.signature=true;
        }
        if(k==3)b.protection=a.frame<a.move.start+2?2:0;
        if(k==15 && t<18)c.special=true;
        if(k==16 && t==11)c.attack=true;
        if(k>=18 && k<=20)c.special=t<(k==18?1:k==19?34:63);
        if(k==22 && t>0 && t<=20)c.x=1;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        held|=a.caught==1;stun=std::max(stun,b.stun);
        state.camera={(a.p.x+b.p.x)*.5f,k>=21?2.17f:1.38f};state.view_width=std::max(k>=21?7.48f:6.3f,std::abs(a.p.x-b.p.x)+4.3f);
        if((t<46 || k>=18 && (k<=20?t<83:k<24 && t<121)) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k>=18 && k<=20)ok&=stun>=24+(k-18)*12;
      if(k==24)ok&=held;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f27"){
    const char* labels[]={"challenge","cape_spin","spread","tip","sour","late_tilt","rear","late_air","late_tornado","steer","late_loop","air_loop","stationary","retreat","sky_retreat","vanish","collateral","pursuit","miss","drift"};
    float want[]={0,0,0,6,6,5,13,7.5f,8,15.1f,12,12,16,13,14,0,10,0,0,0};
    for(int k=0;k<20;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==16){auto other=state.fighters[1];other.team=2;other.p={-2.93f,0};state.fighters.push_back(other);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)a.v.x=p.run,b.p.x=a.p.x+2.08f;
      if(k==4 || k==5)b.p.x=a.p.x+1.02f;
      if(k==6)b.p.x=a.p.x-.79f;
      if(k==7 || k==11 || k==14){a.grounded=b.grounded=false;a.p.y=b.p.y=1.36f;a.v.y=b.v.y=5;}
      if(k==8)b.p.x=a.p.x+2.79f;
      if(k==13 || k==14)b.p.x=a.p.x-1.73f;
      if(k>=17)b.p.x=a.p.x+6.7f;
      bool taunt=false;
      float rise=0;int jumps=0;
      for(int t=0;t<(k==17?153:k<3?40:94);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k==3 || k==4 || k==5 || k==7)c.attack=true,c.x=k==3,c.y=k==4 || k==5;
          if(k==6)c.heavy=true,c.y=-1;
          if(k>=8 && k<=15 || k==19)c.special=true,c.x=k==9,c.y=k==10 || k==11?1:k>=12 && k<=15?-1:0;
          if(k==16)c.grab=true;
          if(k==18)c.signature=true;
        }
        if(k==9 && t>=4 && t<57)c.y=1;
        if(k>=12 && k<=15 && t>5 && t<19)c.x=k==12?0:k==15?1:-1,c.attack=t==13 && k!=15;
        if(k==16 && t==20)c.y=1;
        if(k==17)c.jump=t%24<14 && t<120;
        if(k==19)c.special=t<32;
        if(k==5 || k==7 || k==10)b.protection=a.frame<a.move.start+(k==7?4:3)-1?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        rise=std::max(rise,a.p.y);jumps=std::max(jumps,p.jumps-a.air_jumps);
        state.camera={(a.p.x+b.p.x)*.5f,std::max(1.45f,a.p.y+.65f)};state.view_width=std::max(6.8f,std::abs(a.p.x-b.p.x)+5.3f);
        if((t<45 || k==9 && t<=78 || k==17 || k==16 && t<61) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k==9 || k==19)ok&=rise>.65f;
      if(k==15)ok&=a.p.x>0;
      if(k==16)ok&=state.fighters[2].percent==7;
      if(k==17)ok&=jumps==4;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f25e"){
    const char* labels[]={"rear_flourish","twirl","double","outer_windmill","rear","meteor","full_outer","near_full","counter_heavy","counter_miss","cap_fixture","partial","even_inner","even_outer","miss","full_miss"};
    for(int k=0;k<34;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      int seq=k-16,d2=seq/9,d3=(seq/3)%3-1,d4=seq%3-1;
      std::string title=k<16?labels[k]:std::string("branch_")+(d2?"u":"n")+(d3<0?"d":d3?"u":"n")+(d4<0?"d":d4?"u":"n");
      if(k==4)b.p.x=a.p.x-.76f;
      if(k==5){a.grounded=b.grounded=false;a.p.y=1.71f;b.p.y=1.13f;a.v.y=b.v.y=3;}
      if(k==6 || k==3)b.p.x=a.p.x+(k==6?1.56f:1.19f);
      if(k==12 || k==13)b.p.x=a.p.x+(k==12?.42f:1.31f);
      if(k==14)b.p.x=a.p.x-3;
      if(k==15)b.p.x=a.p.x+3.2f;
      bool taunt=false,broken=false,meteor=false;
      float lowest=55;
      int branch=0;
      for(int t=0;t<(k<3?43:k>=16?125:94);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k==5 || k==12 || k==13)c.attack=true,c.x=k==12 || k==13,c.y=k==3?1:k==5?-1:0;
          if(k==4 || k==3)c.heavy=true,c.y=k==4?-1:1;
          if(k==10)c.special=true,c.y=-1;
          if(k==8)in[1].heavy=true;
          if(k==9)c.special=true,c.y=-1;
          if(k==14)c.signature=true;
          if(k>=16)c.special=true,c.x=1;
        }
        if(k==8 && t==5)c.special=true,c.y=-1;
        if(k==10 && t==9){
          PlatformFight::Object o{};o.owner=1;o.source_profile=b.profile;o.kind=PlatformFight::Object::Kind::Ember;
          o.p=a.p+glm::vec2(.11f,.76f);o.radius=.43f;o.v.x=-2;o.life=6;o.impact={40,3,6,41};state.objects.push_back(o);
        }
        if(k==6 || k==7 || k==11 || k==15)c.special=t<(k==7?60:k==11?37:67);
        if(k>=16 && a.action==Action::Special && a.frame==13 && a.option<3){c.special=true;c.y=!a.option?d2:a.option==1?d3:d4;}
        state.step(in);
        if(k>=16 && a.action==Action::Special && a.variant==1 && a.frame==8 && a.slope==(!a.option?0:a.option==1?d2:a.option==2?d3:d4))branch|=1<<a.option;
        taunt|=a.action==Action::Taunt && a.variant==k;
        broken|=!b.shield && b.stun>=40;
        meteor|=b.launch.y<0;
        lowest=std::min(lowest,b.shield_hp);
        state.camera={(a.p.x+b.p.x)*.5f,1.38f};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+4.3f);
        if((k<16?(t<38 || (k==6 || k==7 || k==11 || k==15) && t<79):(a.action==Action::Special && (a.frame>=7 && a.frame<=9 || c.special || a.option==3 && d4<0 && a.frame<=21))) && !capture(title,t,c,false))return 2;
      }
      float want[]={0,0,0,17,14.25f,14.25f,36,47.83f,19.845f,0,50,8.f+39.83f*24.f/47,10.925f,10.925f,0,0};
      bool ok=std::abs(b.percent-(k<16?want[k]:9.45f+(d4<0?12.2f:d4?6.4f:5.2f)))<.005f;
      if(k<3)ok&=taunt;
      if(k==5)ok&=meteor;
      if(k==8)ok&=!a.percent;
      if(k==10 || k==7 || k==11)ok&=!a.percent;
      if(k==6 || k==15)ok&=a.percent==10;
      if(k>=16)ok&=branch==15 && a.hits==(d4<0?8:4);
      result(ok,title);
    }
  }
  if(p.id=="f21e"){
    const char* labels[]={"turn","twirl","mask","late_tilt","rear","meteor","late_blade","late_body","counter_heavy","counter_miss","break","pressure","even_inner","even_outer","miss","upper_air"};
    for(int k=0;k<34;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      int seq=k-16,d2=seq/9,d3=(seq/3)%3-1,d4=seq%3-1;
      std::string title=k<16?labels[k]:std::string("branch_")+(d2?"u":"n")+(d3<0?"d":d3?"u":"n")+(d4<0?"d":d4?"u":"n");
      if(k==4)b.p.x=a.p.x-.76f;
      if(k==5){a.grounded=b.grounded=false;a.p.y=1.71f;b.p.y=1.13f;a.v.y=b.v.y=3;}
      if(k==6 || k==7)b.p.x=a.p.x+(k==6?1.23f:.4f);
      if(k==12 || k==13)b.p.x=a.p.x+(k==12?.42f:1.31f);
      if(k==14)b.p.x=a.p.x-3;
      if(k==15)b.grounded=false,b.p.y=.79f,b.v.y=6.7f;
      bool taunt=false,broken=false,meteor=false;
      float lowest=55;
      int branch=0;
      for(int t=0;t<(k<3?43:k>=16?125:94);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k==3 || k==5 || k==12 || k==13)c.attack=true,c.x=k==12 || k==13,c.y=k==3?1:k==5?-1:0;
          if(k==4 || k==15)c.heavy=true,c.y=k==4?-1:1;
          if(k==6 || k==7)c.special=true,c.y=1;
          if(k==8)in[1].heavy=true;
          if(k==9)c.special=true,c.y=-1;
          if(k==14)c.signature=true;
          if(k>=16)c.special=true,c.x=1;
        }
        if(k==8 && t==5)c.special=true,c.y=-1;
        if(k==10 || k==11){in[1].shield=true;c.special=t==2 || k==10 && t>2 && t<=69;}
        if(k==3 || k==6 || k==7)b.protection=a.frame<a.move.start+2?2:0;
        if(k>=16 && a.action==Action::Special && a.frame==13 && a.option<3){c.special=true;c.y=!a.option?d2:a.option==1?d3:d4;}
        state.step(in);
        if(k>=16 && a.action==Action::Special && a.variant==1 && a.frame==8 && a.slope==(!a.option?0:a.option==1?d2:a.option==2?d3:d4))branch|=1<<a.option;
        taunt|=a.action==Action::Taunt && a.variant==k;
        broken|=!b.shield && b.stun>=40;
        meteor|=b.launch.y<0;
        lowest=std::min(lowest,b.shield_hp);
        state.camera={(a.p.x+b.p.x)*.5f,1.38f};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+4.3f);
        if((k<16?(t<38 || k==10 && t<79):(a.action==Action::Special && (a.frame>=7 && a.frame<=9 || a.option==3 && d4<0 && a.frame<=21))) && !capture(title,t,c,false))return 2;
      }
      float want[]={0,0,0,8.075f,14,14.25f,7,6,17.64f,0,0,0,11,11,0,14.25f};
      bool ok=std::abs(b.percent-(k<16?want[k]:9.025f+(d4<0?12.275f:d4?5.7f:4.75f)))<.005f;
      if(k<3)ok&=taunt;
      if(k==5)ok&=meteor;
      if(k==8)ok&=!a.percent;
      if(k==10)ok&=broken;
      if(k==11)ok&=lowest<25 && !broken;
      if(k>=16)ok&=branch==15 && a.hits==(d4<0?8:4);
      result(ok,title);
    }
  }
  if(p.id=="f20"){
    const char* labels[]={"beckon","juggle","wing","stun","air_dash","aim_left","aim_right","sour","mid","tip","legs","late_dash","late_wing","late_back","late_meteor","land","miss","rapid","jump_height","reflection"};
    float want[]={0,0,0,3,6,0,0,6.7f,12,10.5f,12,7.5f,12,7,8,3,0,6.6f,0,4.8f};
    for(int k=0;k<20;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3 || k==5 || k==6 || k==16 || k==18)b.p.x=4;
      if(k==4 || k>=13 && k<=15){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.39f;a.v.y=b.v.y=k==15?0:5;
        if(k==13)b.p.x=a.p.x-.79f;
      }
      if(k==7 || k==9)b.p.x=a.p.x+1.05f;
      if(k==10)b.p.x=a.p.x+.42f;
      if(k==11)a.v.x=p.run,b.p.x=a.p.x+1.88f;
      if(k==17)a.chain=32,a.jab=2;
      if(k==19)b.p.x=a.p.x+3.58f;
      bool taunt=false,stun=false,aim=false,reflect=false;float rise=0;
      for(int t=0;t<(k<3?47:k==17?112:89);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=6)c.special=true,c.x=k==4,c.y=k>=5;
          if(k>=7 && k<=9)c.attack=true,c.y=k==7?1:-1;
          if(k==10 || k==12)c.heavy=true,c.y=k==10?-1:0;
          if(k==11 || k>=13 && k<=15 || k==17)c.attack=true,c.x=k==11 || k==15?1:k==13?-1:0,c.y=k==14?-1:0;
          if(k==16)c.signature=true;
          if(k==18)c.jump=true;
          if(k==19)in[1].special=true;
        }
        if(k==19 && t==14)c.special=true,c.y=-1;
        if((k==5 || k==6) && t>=4 && t<=29)c.x=k==5?-1:1;
        if(k==17 && t<44)c.attack=true;
        if(k==11 || k>=12 && k<=14)b.protection=a.frame<a.move.start+(k==11?3:4)-1?2:0;
        if(k==15)b.protection=a.p.y>.20f?2:0;
        if(k==18 && t<20)c.jump=true;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        for(auto& o:state.objects)reflect|=o.reflections && !o.owner && std::abs(o.pocket_multiplier-1.2f)<.01f;
        stun|=b.stun>0;aim|=k==5?a.v.x<-10:a.v.x>10;
        rise=std::max(rise,a.p.y);
        state.camera={(a.p.x+b.p.x)*.5f,1.38f};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+4.3f);
        if((t<46 || k>=17 && t<85) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.01f;
      if(k<3)ok&=taunt;
      if(k==3)ok&=stun;
      if(k==5 || k==6)ok&=aim;
      if(k==18)ok&=rise>2.7f;
      if(k==19)ok&=reflect && !a.percent;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f18"){
    const char* labels[]={"roll","scuff","pat","bounce","reverse","late_rise","leg","arm","rear","late_dash","late_neutral","early_forward","late_forward","late_back","miss","lift","reflect"};
    float want[]={0,0,0,4.704f,8.232f,7.056f,8.232f,20.9328f,14.112f,7.056f,11.75f,11.76f,10.584f,8.232f,0,14.8176f,6.4f};
    for(int k=0;k<17;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)b.p.x=a.p.x+4.38f;
      if(k==6)b.p.x=a.p.x+.44f;
      if(k==8)b.p.x=a.p.x-.75f;
      if(k==9)a.v.x=p.run,b.p.x=a.p.x+1.91f;
      if(k>=10 && k<=13){a.grounded=b.grounded=false;a.p.y=b.p.y=1.42f;a.v.y=b.v.y=5;b.p.x=a.p.x+(k==13?-.81f:.84f);}
      if(k==14)b.p.x=a.p.x-3;
      if(k==16)b.p.x=a.p.x+3.58f;
      bool taunt=false,bounce=false,reverse=false,reflect=false;float rise=0;
      for(int t=0;t<(k<3?30:k==14?138:88);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=5)c.special=true,c.y=k==5,c.x=k==4;
          if(k==6)c.attack=true,c.y=-1;
          if(k==7 || k==8)c.heavy=true,c.y=k==8?-1:0;
          if(k>=9 && k<=13)c.attack=true,c.x=k==9 || k==11 || k==12?1:k==13?-1:0;
          if(k==14)c.signature=true;
          if(k==15)c.special=true,c.y=-1;
          if(k==16)in[1].special=true;
        }
        if(k==16 && t==14)c.special=true,c.x=1;
        if(k==15 && t<47)c.special=true;
        if(k==5 || k==9 || k==10 || k==12 || k==13)b.protection=a.frame<a.move.start+(k==5 || k==9?3:k==12?7:4)-1?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        for(auto& o:state.objects){
          bounce|=o.age>3 && o.v.y>0;
          reflect|=o.reflections && !o.owner && std::abs(o.pocket_multiplier-1.6f)<.01f;
        }
        reverse|=b.facing==1 && b.percent>0;
        rise=std::max(rise,a.p.y);
        state.camera={(a.p.x+b.p.x)*.5f,1.38f};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+4.3f);
        if((t<31 || (k==3 || k==15 || k==16) && t<66) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.001f;
      if(k<3)ok&=taunt;
      if(k==3)ok&=bounce;
      if(k==4)ok&=reverse;
      if(k==15)ok&=rise>.72f;
      if(k==16)ok&=reflect && !a.percent;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f16"){
    const char* labels[]={"dance","wire","block","vanish_exit","bank","far","rebound","outer_pull","miss","late_dash","nair_body","fair_body","bair_body","late_neutral","late_back","loop"};
    float want[]={0,0,0,5,4.5f,4.8f,24,13.6f,0,5,5,3.8f,7.5f,4,6,5.6f};
    for(int k=0;k<16;k++){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      a.grounded=b.grounded=true;a.protection=b.protection=0;a.meter=100;
      if(k==3)b.p.x=a.p.x+3.12f;
      if(k==5)b.p.x=a.p.x+5.8f,a.stored_light=6;
      if(k==6)b.p.x=a.p.x+1.4f;
      if(k==7)b.p.x=a.p.x+2.86f;
      if(k==8)b.p.x=a.p.x+6;
      if(k==9)a.v.x=8,b.p.x=a.p.x+1.89f;
      if(k>=10 && k<=14){a.grounded=false;a.p.y=1.12f;b.p.x=a.p.x+(k<13?.36f:.84f)*(k==12 || k==14?-1:1);}
      if(k==15)a.chain=30,a.jab=2;
      bool taunt=false,bank=false,again=false;
      for(int t=0;t<(k<3?28:k==4 || k==6 || k==15?92:61);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<3)c.taunt=k+1;
          if(k>=3 && k<=7)c.special=true,c.y=k==3?1:k==6?-1:0,c.x=k==7;
          if(k==8)c.signature=true;
          if(k>=9)c.attack=true,c.x=k==9 || k==11?1:k==12 || k==14?-1:0;
        }
        if(k==3 && t>1)c.x=1;
        if(k==4){c.special=t<23 || t==43;c.shield=t==22;}
        if(k==6 && !again && a.slope && a.frame>=19){c.special=true;again=true;}
        if(k==9 || k==13 || k==14)b.protection=a.frame<a.move.start+(k==9?3:4)-1?2:0;
        if(k==15 && t<44)c.attack=true;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k;
        bank|=a.stored_light==3 && a.action==Action::Neutral;
        state.camera={(a.p.x+b.p.x)*.5f,1.38f};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+4.3f);
        if((t<25 || k>=3 && k<=7 || k==15) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k<3)ok&=taunt;
      if(k==4)ok&=bank;
      if(k==6)ok&=again;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f15"){
    const char* labels[]={"body","sour","ice_late","paired_hammers","solo_spin","pink_spin","far_gust","solo_jab","loss","lag","peak","center","mid","edge","bear","condor","raise","hop","dance","miss","solo_lift"};
    float want[]={15.25f,21,4.4f,7,8.5f,6.375f,6,2,0,0,13,11,9,7,16,5,0,0,0,0,0};
    for(int k=0;k<21;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(!k || k==1)b.p.x=-1.51f;
      if(k==1){a.grounded=b.grounded=false;a.p.y=b.p.y=1.24f;a.v.y=b.v.y=5;}
      if(k==2)b.p.x=3.7f;
      if(k==4 || k==7 || k==20)a.duo.lost=true;
      if(k==5)b.p.x=-3.15f;
      if(k==6)b.p.x=-.53f;
      if(k==8){a.duo.damage=39;b.p.x=-2.78f;b.facing=1;}
      if(k==9 || k==19 || k==20)b.p.x=5;
      if(k>=10 && k<=15 || k==19){
        a.meter=100;
        float x[]={1.22f,.53f,.96f,1.64f,2.2f,-2.2f};
        if(k!=19)b.p.x=a.p.x+x[k-10];
      }
      bool taunt=false,lag=false,lost=false;float peak=0;
      int until=k==3?43:k==10?32:k>=11 && k<=13?46:k==14?55:k==15?74:110;
      for(int t=0;t<until;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(!k)c.heavy=true,c.y=1;
          if(k==1 || k==7)c.attack=true,c.x=k==1;
          if(k>=2 && k<=6)c.special=true,c.x=k==4 || k==5,c.y=k==6?-1:0;
          if(k==8)in[1].heavy=true;
          if(k>=10 && k<=15 || k==19)c.signature=true;
          if(k>=16 && k<=18)c.taunt=k-15;
          if(k==20)c.special=true,c.y=1;
        }
        if(k==8 && t==40)c.special=true,c.y=1;
        if(k==9)c.x=t<30;
        if(k>=11 && k<=13)b.protection=a.frame<38?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-16;
        lag|=a.p.x-a.duo.lag.x>.12f;
        lost|=a.duo.lost;peak=std::max(peak,a.p.y);
        state.camera={(a.p.x+b.p.x)*.5f,1.38f};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+4.3f);
        if(k>=10 && k<=15)state.camera.x=a.p.x,state.view_width=8.4f;
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || k<=9 && t<67 || k>=10 && k<=15 && t>=18) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k==8 || k==20)ok&=lost && peak>.58f && peak<1.4f && !a.percent;
      if(k==9)ok&=lag;
      if(k>=16 && k<=18)ok&=taunt;
      if(k==8 || k==20)std::printf("Partner lost=%d damage=%.1f height=%.2f\n",lost,a.duo.damage,peak);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f14"){
    const char* labels[]={"dash_late","smash_body","late_feet","late_body","shell_side","shell_land","rear","arm","body","brush_land","carry","bystander","air_spin","bomb_land","weak","strong","chomp","roar","wobble","aim","miss","empty_slam","air_crush"};
    float want[]={10,20,17,14,28,12,15,12,11,2,23.4f,18,19,11,0,0,0,0,0,40,0,0,20};
    for(int k=0;k<23;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==11){auto other=state.fighters[1];other.team=2;other.p={-2.84f,0};state.fighters.push_back(other);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(!k)a.v.x=p.run,b.p.x=-.03f;
      if(k==1 || k==3 || k==8)b.p.x=-1.5f;
      if(k==4)b.p.x=-.83f;
      if(k==6)b.p.x=-2.79f;
      if(k==7)b.p.x=-1.38f;
      if(k==7 || k==8 || k==12 || k==22){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.13f;
        a.v.y=b.v.y=5;
        if(k==12)a.p.x=0,b.p.x=.73f;
        if(k==22)a.p.y=b.p.y=3.67f,a.p.x=0,b.p.x=.71f,a.v.y=b.v.y=9;
      }
      if(k==9)a.grounded=false,a.p.y=1.6f;
      if(k==13)b.p.x=-.42f;
      if(k==19 || k==20)a.meter=100,b.p.x=2;
      if(k==21)b.p.x=4;
      bool taunt=false,held=false,stun=false;
      float peak=0;
      for(int t=0;t<(k==22?29:110);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(!k)c.attack=true,c.x=1;
          if(k>=1 && k<=6)c.heavy=true,c.y=k<=3?0:k<=5?1:-1;
          if(k>=7 && k<=9)c.attack=true,c.x=k<=8,c.y=k==9?-1:0;
          if(k==10 || k==11 || k==21)c.special=true,c.x=1;
          if(k==12 || k==13 || k==22)c.special=true,c.y=k==12?1:-1;
          if(k==14)in[1].attack=true;
          if(k==15)in[1].heavy=true;
          if(k>=16 && k<=18)c.taunt=k-15;
          if(k==19 || k==20)c.signature=true;
        }
        if(k==10 && t>=11 && t<32)c.x=1;
        if(k==19 && t>=4 && t<24)c.x=1;
        int delay=k==0 || k==2 || k==3?5:k==5?15:0;
        if(delay && a.frame<a.move.start+delay-1)b.protection=2;
        if(k==9 && !a.grounded)b.protection=a.p.y>.2f?2:0;
        if(k==13)b.protection=a.frame<31?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-16;
        held|=a.caught>=0;stun|=a.stun>0;peak=std::max(peak,a.p.y);
        state.camera={(a.p.x+b.p.x)*.5f,1.95f};state.view_width=std::max(7.1f,std::abs(a.p.x-b.p.x)+4.53f);
        if(k==12 || k==22)state.camera.y=a.p.y+1.13f;
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || k==12 && t<94 || (k>=9 && k<=15 || k>=19) && t<=72) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k==4)ok&=a.hits==2;
      if(k==10 || k==11)ok&=held && peak>.85f;
      if(k==11)ok&=state.fighters[2].percent==15;
      if(k==12)ok&=a.hits==12 && peak>2;
      if(k==14)ok&=!stun && std::abs(a.percent-2.2f)<.02f;
      if(k==15)ok&=stun && a.percent>5;
      if(k>=16 && k<=18)ok&=taunt;
      if(k==21)ok&=!held;
      if(k>=9 && k<=15)std::printf("Bowser %s held=%d peak=%.2f stun=%d received=%.1f collateral=%.1f\n",labels[k],held,peak,stun,a.percent,k==11?state.fighters[2].percent:0.f);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f13"){
    const char* labels[]={"clean_foot","late_foot","arm","pan","racket","smash_arm","ribbon","late_heart","late_arm","spin_arms","spin_body","knuckle","late_hip","counter_miss","bounce","glide","close_glide","turnip_a","turnip_b","turnip_c","turnip_d","hover","mid_sleep","far_sleep","fruit","dance","twirl","wink","field_miss"};
    float want[]={8,6,8,18,13.5f,15,12,12,10,6,5,14,7,0,12,0,0,5,10,16,24,0,20,10,30,0,0,0,0};
    for(int k=0;k<29;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(k==2 || k==5 || k==8 || k==10 || k==11)b.p.x=-1.49f;
      if(k==6)b.p.x=-.91f;
      if(k>=9 && k<=12){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.36f;a.v.y=b.v.y=5;
        if(k==12)b.p.x=-2.75f;
      }
      if(k==15 || k==16 || k==21)a.p.x=0,b.p.x=4;
      if(k>=17 && k<=20){unsigned seeds[]={52,33,128,56};state.seed=seeds[k-17];b.p.x=.13f;}
      if(k>=22)a.meter=100;
      if(k==22)b.p.x=1.45f;
      if(k==23)b.p.x=4.64f;
      if(k==24)a.percent=43;
      if(k==28)a.p.x=-6,b.p.x=6;
      bool taunt=false,bounce=false,sleep=false,fruit=false,closed=false;
      int hover=0,glide=0,pull=0;
      for(int t=0;t<(k==21?181:112);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<=2)c.attack=true,c.x=k<=1,c.y=k==2;
          if(k>=3 && k<=8)c.heavy=true,c.x=k<=4,c.y=k==4?-1:1;
          if(k>=9 && k<=12)c.attack=true,c.x=k==11?1:k==12?-1:0;
          if(k>=13 && k<=20)c.special=true,c.x=k==14,c.y=k>=17?-1:k>=15?1:0;
          if(k==22 || k==23 || k==24 || k==28)c.signature=true;
          if(k>=25 && k<=27)c.taunt=k-24;
        }
        if(k==16 && t==42)c.y=-1;
        if(k>=17 && k<=20 && t==46)c.attack=true;
        if(k==21)c.jump=t<164;
        int delay=k==0?2:k==1 || k==7 || k==8?6:k==9 || k==10 || k==12?5:0;
        if(delay && a.frame<a.move.start+delay-1)b.protection=2;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-25;
        bounce|=a.v.x<0 && a.v.y>3;
        if(a.flutter_left>0 && !a.v.y)++hover;
        if(a.action==Action::Special && a.variant==2 && a.frame>=32){
          if(a.v.y<0 && a.v.y>=-1.91f && !a.option)++glide;
          closed|=a.option && a.v.y<-3;
        }
        sleep|=b.hurt_pose==4 && b.stun>90;
        for(auto& o:state.objects)fruit|=o.pressure<0;
        pull=std::max(pull,a.stored_light);
        state.camera={(a.p.x+b.p.x)*.5f,a.p.y+1.24f};state.view_width=std::max(6.9f,std::abs(a.p.x-b.p.x)+3.12f);
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || t==92 || k>=15 && k<=24 && t<100) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k==14)ok&=bounce;
      if(k==15)ok&=glide>8;
      if(k==16)ok&=closed;
      if(k>=17 && k<=20)ok&=pull==k-16;
      if(k==21)ok&=hover>=80;
      if(k>=22 && k<=24)ok&=sleep && fruit;
      if(k==24)ok&=a.percent==23;
      if(k>=25 && k<=27)ok&=taunt;
      if(k>=15 && k<=24)std::printf("Peach %s glide=%d hover=%d pull=%d sleep=%d fruit=%d self=%.1f\n",labels[k],glide,hover,pull,sleep,fruit,a.percent);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f11"){
    const char* labels[]={"jab_short","dash_late","leg","high","low","high_leg","low_leg","smash_high","smash_low","dual_far","back_kick","knee_inside","knee_late","late_back","inner_up","late_up","inner_late","air_punch","air_reverse","mid_kick","late_kick","air_kick","air_mid","air_late","landing","beckon","kneel","salute","miss","dive_miss"};
    float want[]={8,6,8,10,10,9,9,20,20,25,18,6,3,8,9,9,8,22,25,11,7,15,12,9,9,0,0,0,0,0};
    for(int k=0;k<30;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(k==1)a.v.x=p.run,b.p.x=-.6f;
      if(k==2 || k==5 || k==6 || k==11 || k==14 || k==16)b.p.x=-1.5f;
      if(k==9)b.p.x=-.89f;
      if(k==10 || k==13 || k==18)b.p.x=-2.75f;
      if(k>=11 && k<=18 || k>=21 && k<=23){
        a.grounded=b.grounded=false;a.p.y=b.p.y=k>=17?3.57f:1.4f;a.v.y=b.v.y=k>=17?9:5;
      }
      if(k==20 || k==23)b.p.x=-.24f;
      if(k==1 || k==19)b.p.x=-.05f;
      if(k>=21 && k<=23){
        a.p={-.6f,3.2f};a.v.y=1;
        b.p={-.6f+(k==21?.84f:k==22?1.29f:1.96f),k==21?3.12f:k==22?2.85f:2.1f};b.v.y=0;
      }
      if(k==24){a.p={-4.3f,2.11f};a.grounded=false;b.p.x=-2.83f;}
      if(k==28 || k==29)a.meter=100,b.p.x=5;
      bool taunt=false,held=false;
      // Stop the late dive before its separate landing contact.
      for(int t=0;t<(k==23?23:108);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k>=1 && k<=6)c.attack=true,c.x=1,c.y=k==3 || k==5?1:k==4 || k==6?-1:0;
          if(k>=7 && k<=10)c.heavy=true,c.x=k<=8,c.y=k==7 || k==9?1:-1;
          if(k>=11 && k<=16)c.attack=true,c.x=k<=12?1:k==13?-1:0,c.y=k>=14;
          if(k>=17 && k<=24)c.special=true,c.y=k>=19?-1:0;
          if(k>=25 && k<=27)c.taunt=k-24;
          if(k==28)c.signature=true;
          if(k==29)c.special=true,c.y=1;
        }
        if(!k)c.attack=t==3 || t==32 || t==61;
        if(k==18 && t==12)c.x=-1;
        int delay=k==1 || k==13 || k==15 || k==16?5:k==12?3:k==19 || k==22?4:k==20 || k==23?9:0;
        if(delay && a.frame<a.move.start+delay-1)b.protection=2;
        if(k==24 && !a.grounded)b.protection=a.p.y>.25f?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-25;held|=a.caught>=0;
        state.camera={(a.p.x+b.p.x)*.5f,a.p.y+1.24f};state.view_width=std::max(6.9f,std::abs(a.p.x-b.p.x)+3.12f);
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || k>=17 && k<=24 && t<46) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k>=25 && k<=27)ok&=taunt;
      if(k==29)ok&=!held;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f10"){
    const char* labels[]={"air_dash","body","toes","mid_bat","tip_bat","up_charge","down_charge","late_spin","late_drop","late_meteor","bat_return","absorb","head","tail","launch","late_launch","bat_pose","nod","trace","steer_miss","shower_miss"};
    float want[]={13,7,3,20,22,1,1,7,8,12,8,0,11,1,25,21,0,0,0,0,0};
    for(int k=0;k<21;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(!k)a.v.x=p.run,b.p.x=-.6f,b.grounded=false,b.p.y=.65f,b.v.y=2;
      if(k==1)b.p.x=-1.55f;
      if(k==2 || k==3)b.p.x=-1.02f;
      if(k==4)b.p.x=-.64f;
      if(k>=7 && k<=9){a.grounded=b.grounded=false;a.p.y=b.p.y=1.4f;a.v.y=b.v.y=5;if(k==8)b.p.x=-2.71f;}
      if(k==10 || k==11)b.p.x=1.6f;
      if(k==11)a.percent=26;
      if(k==12 || k==13){b.grounded=false;b.p={k==12?-1.81f:-2.f,k==12?1.62f:.325f};b.v.y=k==12?4.f:0.f;}
      if(k==14 || k==15){b.p.x=-2.69f;}
      if(k==20)a.meter=100,b.p.x=5;
      bool taunt=false,turned=false,body=false;
      for(int t=0;t<(k==5 || k==6?21:105);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<=2)c.attack=true,c.x=k==0,c.y=k==1?1:k==2?-1:0;
          if(k==3 || k==4)c.heavy=true;
          if(k>=7 && k<=9)c.attack=true,c.x=k==8?-1:0,c.y=k==9?-1:0;
          if(k>=12 && k<=15)c.special=true,c.y=1;
          if(k>=16 && k<=18)c.taunt=k-15;
          if(k==20)c.signature=true;
        }
        if(k==5 || k==6)c.heavy=true,c.y=k==5?1:-1;
        if(k>=7 && k<=9 && a.frame<a.move.start+4)b.protection=2;
        if(k==10 || k==11){
          in[1].special=t==3;
          if(k==10)c.heavy=t==9;
          if(k==11 && t==21)c.special=true,c.y=-1;
        }
        if(k==14 || k==15){
          int u=t-8;
          if(u>=3 && u<11)c.x=1;
          if(u>=11 && u<28)c.y=-1;
          if(u>=28 && u<36)c.x=-1;
          if(u>=36 && u<45)c.y=1;
          if(k==15 && t>=43 && t<58)in[1].jump=true;
          if(!a.option || (k==15 && a.frame<22))b.protection=2;
        }
        if(k==19)c.special=t<51,c.x=t>=3 && t<43?-1:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-16;
        body|=a.option && a.action==Action::Special && a.variant==2 && a.v.y>8;
        for(auto& o:state.objects)turned|=o.owner==0 && o.reflections && o.pocket_multiplier==2;
        state.camera={(a.p.x+b.p.x)*.5f,1.72f};state.view_width=std::max(6.6f,std::abs(a.p.x-b.p.x)+3.12f);
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || k>=10 && k<=15 && t<=73) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k==10)ok&=turned && !a.percent;
      if(k==11){std::printf("PSI Magnet 26 -> %.2f\n",a.percent);ok&=a.percent>0 && a.percent<26;}
      if(k==14 || k==15)ok&=body;
      if(k>=16 && k<=18)ok&=taunt;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f08"){
    const char* labels[]={"jab_mid","jab_far","high_kick","low_kick","dash_late","shock_clean","shock_late","tail_early","tail_clean","tail_late","chop_tip","chop_late","screw_late","glider_land","screw_land","mid_jolt","late_jolt","air_jolt","smash_bash","switch","repeat","bolt","meteor","paw","glare","roll","miss","slope_jolt"};
    float want[]={1.2f,1,10,8,6,18,12,13,11,7,5,4,12,4,4,5,4,4.8f,10,3,0,8,6,0,0,0,0,5};
    for(int k=0;k<28;++k){
      auto saved=state.arenas[state.arena].ground;
      if(k==27)state.arenas[state.arena].ground={{-9,-2,0,0},{-2,9,0,2.75f}};
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(!k || k==7 || k==10)b.p.x=-1.07f;
      if(k==1)b.p.x=-.88f;
      if(k==4)a.v.x=p.run,b.p.x=-.6f;
      if(k>=10 && k<=14 || k==17){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.38f;a.v.y=b.v.y=k>=13 && k<=14?0:5.f;
        if(k==13)b.p.x=-2.72f;
        if(k==17)b.p.x=-.82f;
      }
      if(k==15 || k==16 || k==27)b.p.x=k==16?3.52f:1.43f;
      if(k==27)b.p.y=.8575f;
      if(k==19 || k==20){b.p={-.57f,1.91f};b.grounded=false;b.v.y=4;}
      if(k==21 || k==22){b.p={-1.81f,k==21?1.44f:2.78f};b.grounded=false;b.v.y=3.7f;}
      if(k==26)a.meter=100,b.p.x=5;
      bool turn=false,taunt=false,second=false;int slope=0;
      for(int t=0;t<96;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t){
          if(k<=4)c.attack=true,c.x=k>=2,c.y=k==2?1:k==3?-1:0;
          if(k>=5 && k<=9)c.heavy=true,c.y=k>=7;
          if(k>=10 && k<=14)c.attack=true,c.x=k==13?-1:0,c.y=k<=11?1:k==13?0:-1;
          if(k>=15 && k<=22 || k==27)c.special=true,c.x=k==18,c.heavy=k==18,c.y=k==19 || k==20?1:k==21 || k==22?-1:0;
          if(k>=23 && k<=25)c.taunt=k-22;
          if(k==26)c.signature=true;
        }
        if((k==19 || k==20) && t>=9 && t<=17)c.x=k==19,c.y=k==20;
        int delay=k==4 || k==11 || k==12?5:k==5 || k==8?3:k==6 || k==9?8:0;
        if(delay && a.frame<a.move.start+delay-1)b.protection=2;
        if((k==13 || k==14) && !a.grounded)b.protection=a.p.y>.15f?2:0;
        state.step(in);
        taunt|=a.action==Action::Taunt && a.variant==k-23;
        if(a.frame==18 && a.action==Action::Special){turn|=a.v.x>14;second|=a.power>0;}
        if(k==27)for(auto& o:state.objects)if(o.p.x>-.9f && std::abs(o.p.y-.23f-(o.p.x+2)*.25f)<.01f)++slope;
        state.camera={(a.p.x+b.p.x)*.5f,1.75f};state.view_width=std::max(6.f,std::abs(a.p.x-b.p.x)+3.21f);
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || (k>=13 && k<=22 || k==27) && t<=49) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k==19)ok&=turn && second;
      if(k==20)ok&=!turn && !second;
      if(k>=23 && k<=25)ok&=taunt;
      if(k==27)ok&=slope>5;
      state.arenas[state.arena].ground=saved;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f07"){
    const char* labels[]={"mid_chip","far_chip","shield_chip","air_burst","aim_left","aim_right","up_angle","low_angle","tail_tip","heel","late_dash","late_flip","late_kick","late_air","twirl","flame","kneel","miss","rapid","land_drill","land_tornado"};
    float want[]={2,1.3f,0,5,0,0,7,7,7,12,4,11,11,6,0,0,0,0,11.9f,1,2};
    for(int k=0;k<21;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={-2,0};b.p={-1.29f,0};a.facing=1;b.facing=-1;
      if(k<3)b.p.x=k==1?3.5f:.51f;
      if(k==3 || k==13 || k>=19){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.38f;a.v.y=b.v.y=k>=19?0:5.f;
      }
      if(k==4 || k==5 || k==17)b.p.x=4;
      if(k==8)b.p.x=-.99f;
      if(k==9)b.p.x=-1.5f;
      if(k==10)a.v.x=p.run,b.p.x=-.63f;
      if(k==17)a.meter=100;
      bool clean=true,taunt=false,aim=false;
      for(int t=0;t<(k==18?172:95);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==0){
          if(k<=5)c.special=true,c.x=k==3,c.y=k>=4;
          if(k==6 || k==7)c.attack=true,c.x=1,c.y=k==6?1:-1;
          if(k==8)c.attack=true,c.y=-1;
          if(k==9)c.heavy=true,c.y=-1;
          if(k==10)c.attack=true,c.x=1;
          if(k==11 || k==12)c.heavy=true,c.y=k==11;
          if(k==13)c.attack=true;
          if(k>=14 && k<=16)c.taunt=k-13;
          if(k==17)c.signature=true;
          if(k>=19)c.attack=true,c.x=k==20,c.y=k==19?-1:0;
        }
        if(k==2)in[1].shield=true;
        if(t>=4 && t<=24 && (k==4 || k==5))c.x=k==4?-1:1,c.y=1;
        if(k==18)c.attack=t==3 || t==32 || t>=61 && t<=110;
        if(k>=10 && k<=13 && a.frame<a.move.start+4)b.protection=2;
        if(k>=19 && !a.grounded)b.protection=a.p.y>.15f?2:0;
        state.step(in);clean&=!b.stun && !state.freeze;
        taunt|=a.action==Action::Taunt && a.variant==k-14;
        aim|=a.v.y>7 && a.v.x*(k==4?-1:1)>7;
        state.camera={(a.p.x+b.p.x)*.5f,1.55f};state.view_width=std::max(5.6f,std::abs(a.p.x-b.p.x)+3.21f);
        if((t==6 || t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || (k>=19 && t>=15 && t<=22) || k==18 && t>=58 && t<=143) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k<3)ok&=clean;
      if(k==4 || k==5)ok&=aim;
      if(k>=14 && k<=16)ok&=taunt;
      result(ok,labels[k]);
    }
  }
  if(p.starfloat){
    const char* labels[]={"mid_dash","late_dash","late_up","tip","neutral_mid","neutral_end","neutral_late","back_late","late_swing","high_inner","high_mid","high_mid_inner","high_late","high_late_inner","late_propeller","spit","copy_fire","charged","air_hammer","full_air","wave","stone_ring","pirouette","pose","wave_hand","miss","clear_copy","stomp_drop","rapid","land_drill"};
    float want[]={9,6,4,7,8,6,4,8,11,14,14,13,13,12,10,6,15,35,16,28,6,14,0,0,0,0,10,10,8.8f,2};
    for(int k=0;k<30;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==27){auto third=state.fighters[1];third.team=2;third.p={-.85f,0};state.fighters.push_back(third);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};b.p={.71f,0};a.facing=1;b.facing=-1;
      if(k<=1)a.v.x=p.run,b.p.x=k==1?2.03f:1.31f;
      if(k==3)b.p.x=.92f;
      if(k==7)b.p.x=-.7f;
      if(k==9 || k==11 || k==13)b.p.x=.49f;
      if(k>=4 && k<=7 || k==18 || k==19){
        a.grounded=b.grounded=false;a.p.y=b.p.y=k==19?3.1f:1.38f;a.v.y=b.v.y=k==19?11.f:5.f;
      }
      if(k==15 || k==16 || k==26)b.p.x=1.38f;
      if(k==20)b.p.x=3.12f;
      if(k==21)b.p.x=1.61f;
      if(k==25)a.meter=100,b.p.x=5.4f;
      if(k==27)b.p.x=.67f;
      if(k==29){a.grounded=false;a.p.y=1.44f;}
      bool copied=false,fire=false,taunted=false,wave=false,held=false;
      int hold=0;
      for(int t=0;t<175;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==(k<=1?0:4)){
          if(k<=14){c.heavy=k>=8;c.attack=!c.heavy;c.x=k<=1 || k==3 || k==8?1:k==7?-1:0;c.y=k==2 || k>=9 && k<=13?1:k==14?-1:0;}
          if(k>=15 && k<=21 || k==26)c.special=true,c.x=k>=17 && k<=19,c.y=k==20?1:k==21?-1:0;
          if(k>=22 && k<=24)c.taunt=k-21;
          if(k==25)c.signature=true;
          if(k==27)c.grab=true;
          if(k==29)c.attack=true,c.y=-1;
        }
        if(k==15)c.attack=t==18;
        if(k==16 && t==63)c.special=true;
        if(k==26 && t==65)c.taunt=2;
        if((k==17 || k==19) && t>=4 && t<68)c.special=true;
        if(k==27 && t==20)c.y=1;
        if(k==28)c.attack=t==3 || t==32 || t>=61 && t<=110;
        int delay=k==0 || k==4 || k==10 || k==11?4:k==1 || k==12 || k==13?9:k==5?8:k==6?11:k==2 || k==7 || k==8 || k==14?5:0;
        if(delay && a.frame<a.move.start+delay-1)b.protection=2;
        if(k==29 && !a.grounded)b.protection=a.p.y>.115f?2:0;
        state.step(in);hold=std::max(hold,a.charge);
        copied|=a.stored_light!=0;taunted|=a.action==Action::Taunt && a.variant==k-22;held|=a.caught>=0;
        for(auto& o:state.objects){
          fire|=o.kind==PlatformFight::Object::Kind::Ember && o.owner==0;
          wave|=o.kind==PlatformFight::Object::Kind::CutWave;
        }
        state.camera={.5f*(a.p.x+b.p.x),1.21f+.5f*(a.p.y+b.p.y)};
        state.view_width=std::max(5.3f,std::abs(a.p.x-b.p.x)+3.15f);
        if((t==12 || t==18 || t==24 || t==30 || t==40 || t==58 || t==72 || t==88 || k>=15 && k<=20 && t<95 || k==27 && t<62 || k==28 && t>=58 && t<156) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.021f;
      if(k==15)ok&=held && !copied;
      if(k==16)ok&=copied && fire && a.hits==2;
      if(k==17 || k==19)ok&=hold==48;
      if(k==20)ok&=wave;
      if(k>=22 && k<=24)ok&=taunted;
      if(k==26)ok&=copied && !a.stored_light;
      if(k==27)ok&=state.fighters[2].percent==7;
      result(ok,labels[k]);
    }
  }
  if(p.flutter){
    for(int k=0;k<2;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};b.p={.55f,0};a.facing=1;b.facing=-1;
      if(!k)b.profile=a.profile;
      bool encountered=false,ok=true;
      for(int t=0;t<23;++t){
        std::array<Input,8> in{};
        in[1].special=t==1;in[1].y=t==1?(k?1:-1):0;
        if(t==5){a.grounded=false;a.air_jumps=1;a.p.y=.24f;}
        in[0].jump=t>=5;
        float prior=a.percent;state.step(in);
        if(a.percent>prior){
          encountered=true;ok&=a.flutter_left>0 && !a.stun && a.v.y>0 && !b.power;
        }
        state.camera={.25f,2.17f};state.view_width=6.8f;
        if(!capture(k?"rise_armor":"hop_armor",t,in[0],false))return 2;
      }
      printf("Flutter contact %d received %.2f\n",k,a.percent);
      result(encountered && ok,k?"rise_armor":"hop_armor");
    }
  }
  if(p.flutter){
    const char* labels[]={"dash_late","tail_base","tail_tip","head_sweet","loop_late","sweep_tip","sweep_back","mid_kick","late_kick","dunk_tip","lay","steer","fast_roll","air_drop","stars","far_grab","tail_chase","dance","hops","miss","armor","aimed_egg","escape","slow_roll"};
    const float targets[]={8,5,4,15.5f,12,10,12,7,5,14,7,0,13.8f,12,4,9,0,0,0,0,0,6,7,10};
    for(int k=0;k<24;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};b.p={.72f,0};a.facing=1;b.facing=-1;
      if(k==0)a.v.x=p.run,b.p.x=1.54f;
      if(k==1)b.p.x=.41f;
      if(k==2 || k==3 || k==5 || k==9)b.p.x=1.06f;
      if(k==6)b.p.x=-.8f;
      if(k>=7 && k<=9){a.grounded=b.grounded=false;a.p.y=b.p.y=1.53f;a.v.y=b.v.y=5;}
      if(k==10 || k==22 || k==15)b.p.x=1.72f;
      if(k==11 || k==19 || k>=16 && k<=18)b.p.x=6.34f;
      if(k==12)b.p.x=1.43f;
      if(k==13)a.grounded=false,a.p.y=2.9f;
      if(k==14)b.p.x=2.08f;
      if(k==19)a.meter=100;
      if(k==20){a.grounded=false;a.p.y=.53f;a.air_jumps=1;b.p.x=.66f;}
      if(k==21){a.p.x=-3.17f;b.p.x=1.96f;}
      if(k==23)b.p.x=1.41f;
      bool trapped=false,escaped=false,turn=false,taunt=false,armored=false,gripped=false,arc=false,star=false;
      for(int t=0;t<126;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==(k==0?0:4)){
          if(k<=9){
            c.heavy=k>=3 && k<=6;c.attack=!c.heavy;
            c.x=k==0 || k==3 || k==9;c.y=k==1 || k==2 || k==5 || k==6?-1:k==4?1:0;
          }
          if(k>=10 && k<=14 || k>=21)c.special=true,c.x=k==11 || k==12 || k==21 || k==23,c.y=k==13 || k==14?-1:k==21?1:0;
          if(k==15)c.grab=true;
          if(k>=16 && k<=18)c.taunt=k-15;
          if(k==19)c.signature=true;
        }
        if(k==11 && t>14 && t<=36)c.x=-1;
        if(k==12 && t>=4 && t<=34)c.x=1;
        if(k==23 && t>=14 && t<21)c.x=-1;
        if(k==15){in[1].shield=t<19;c.x=t==23?1:0;}
        if(k==20){c.jump=t>=4 && t<=29;in[1].attack=t==2;}
        if(k==0 && a.frame<12 || k==4 && a.frame<21 || k==7 && a.frame<9 || k==8 && a.frame<14 || k==23 && a.frame<14)b.protection=2;
        state.step(in);
        trapped|=b.hurt_pose==5 && b.stun>30;
        escaped|=trapped && !b.stun;
        gripped|=a.caught==1 && in[1].shield;
        turn|=a.action==Action::Special && a.v.x<-1.5f && a.facing==-1;
        taunt|=a.action==Action::Taunt && a.variant==k-16;
        armored|=a.flutter_left>0 && a.percent>0 && !a.stun && a.v.y>0;
        for(auto& o:state.objects){
          star|=o.kind==PlatformFight::Object::Kind::PoundStar;
          arc|=o.kind==PlatformFight::Object::Kind::LobEgg && o.v.y<0 && o.v.x>7;
        }
        state.camera={.5f*(a.p.x+b.p.x),1.52f+.5f*(a.p.y+b.p.y)};state.view_width=std::max(6.2f,std::abs(a.p.x-b.p.x)+3.6f);
        if((t==12 || t==18 || t==24 || t==30 || t==44 || t==56 || t==70 || t==86 || (k==13 || k==14 || k==20 || k==21) && t<62 || k==22 && t>64 && t<106) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-targets[k])<.025f;
      if(k==10 || k==22)ok&=trapped && escaped;
      if(k==11)ok&=turn;
      if(k==14)ok&=star;
      if(k==15)ok&=gripped;
      if(k>=16 && k<=18)ok&=taunt;
      if(k==20)ok&=armored;
      if(k==21)ok&=arc;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f04"){
    const char* labels[]={"late_dash","tilt_body","tilt_foot","tilt_high","tilt_low","heel_air","knuckle_high","knuckle_low","blast","blast_high","blast_low","rear_sweep","late_neutral","sobat_foot","late_sobat","meteor","late_drop","cord_short","cord_long","grapple","store","homing","air_spin","seed_late","laser_close","laser_long","laser_fringe","thruster","salute","cannon","kneel","miss","rear_first","front_first"};
    float want[]={6,8,10,11,11,12,13,11,14,15,13.5f,12,8,14,9,14,10,2.5f,4,10,28,8,12,5,33.5f,30.5f,13,20.5f,0,0,0,0,20.5f,25.5f};
    for(int k=0;k<34;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k>=32){
        auto third=state.fighters[1];third.team=2;third.p={k==32?3.f:-.96f,0};
        state.fighters.push_back(third);
      }
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.facing=-1;b.p={.76f,0};
      if(k>=32){a.meter=100;b.p.x=k==32?-.96f:3.f;}
      if(k==0)a.v.x=p.run,b.p.x=1.36f;
      if(k==1)b.p.x=.39f;
      if(k>=2 && k<=4 || k>=8 && k<=10)b.p.x=1.12f;
      if(k==11 || k==13 || k==14)b.p.x=-1.04f;
      if(k>=12 && k<=18 || k==22){
        a.grounded=b.grounded=false;a.p.y=b.p.y=1.36f;a.v.y=b.v.y=5;
      }
      if(k==5){b.grounded=false;b.p.y=.65f;b.v.y=2;}
      if(k==18 || k==19 || k==20)b.p.x=2.97f;
      if(k==21)b.p.x=4.2f;
      if(k==22)a.p.x=-6,b.p.x=-5.29f;
      if(k==23)b.p.x=1.56f;
      if(k>=24 && k<=27 || k==31){
        a.meter=100;b.p.x=k==24?.87f:k==25?7.23f:k==26?3:k==27?-.96f:-4;
      }
      bool gripped=false,stored=false,taunted=false,slow=false,burst=false,rose=false,spike=false;
      for(int t=0;t<166;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==(k?4:0)){
          if(k<=16){
            c.heavy=k>=6 && k<=11;c.attack=!c.heavy;
            c.x=k<=4 || k>=6 && k<=10?1:k==13 || k==14?-1:0;
            c.y=k==3 || k==5 || k==6 || k==9?1:k==4 || k==7 || k==10 || k==11 || k==15 || k==16?-1:0;
          }
          if(k>=17 && k<=19)c.grab=true;
          if(k==21 || k==22 || k==23)c.special=true,c.x=k==21,c.y=k==22?1:k==23?-1:0;
          if(k>=24 && k<=27 || k>=31)c.signature=true;
          if(k>=28 && k<=30)c.taunt=k-27;
        }
        if(k==19){in[1].shield=t<23;if(t==23)c.x=1;}
        if(k==20){c.special=t>=4 && t<=43 || t>=62 && t<106;c.shield=t==43;}
        if(k==21 && t==3)c.x=1;
        if(k==26 && !b.percent)b.grounded=false,b.p.y=1.15f,b.v.y=0;
        if(k==0 && a.frame<12 || k==12 && a.frame<16 || k==14 && a.frame<14 || k==15 && a.frame<12 || k==16 && a.frame<16)b.protection=2;
        state.step(in);
        gripped|=a.caught==1 && in[1].shield;stored|=a.stored_light>0;rose|=a.p.y>2.2f;spike|=b.launch.y<-.2f && b.percent>0;
        taunted|=a.action==Action::Taunt && a.variant==k-28;
        for(auto& o:state.objects){
          slow|=o.kind==PlatformFight::Object::Kind::SolarComet && !o.pressure && std::abs(o.v.y)>.01f;
          burst|=o.kind==PlatformFight::Object::Kind::SolarSeed && o.age>=36;
        }
        state.camera={.5f*(a.p.x+b.p.x),1.43f+.5f*(a.p.y+b.p.y)};
        state.view_width=std::max(6.7f,std::abs(a.p.x-b.p.x)+3.6f);
        if((t==10 || t==16 || t==22 || t==30 || t==40 || t==50 || t==62 || t==74 || k==20 && t>85 && t<105 || k==22 && t<110 || k==23 && t<65 || k==15 && t<28 || k==24 && t<138) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(b.percent-want[k])<.025f;
      if(k==15)ok&=spike;
      if(k==19)ok&=gripped;
      if(k==20)ok&=stored;
      if(k==21)ok&=slow;
      if(k==22)ok&=rose && a.hits==12;
      if(k==23)ok&=burst;
      if(k>=32){
        auto pct=state.fighters[2].percent;
        printf("Two targets %d front %.2f rear %.2f\n",k,k==32?pct:b.percent,k==32?b.percent:pct);
        ok&=std::abs(pct-(k==32?25.5f:20.5f))<.025f && a.hits==25;
      }
      if(k>=28 && k<=30)ok&=taunted;
      result(ok,labels[k]);
    }
  }
  if(p.kong){
    const char* labels[]={"late_roll","high_swing","low_swing","elbow","hand","clap_arm","beat_arm","beat_late","late_lariat","late_rocket","late_hand","late_arm","leg","burial","air_head","air_sour","air_spin","air_pound","store","air_charge","cargo_back","cargo_up","cargo_down","chest","shake","shrug","miss","punch_cancel","air_boundary","cargo_jump"};
    const float want[]={9,9,9,8,10,21,14,18,9,8,15,13,13,10,10,8,19,11,28,25,13,12,11,0,0,0,0,0,10,12};
    for(int k=0;k<30;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.facing=-1;b.p={.74f,0};
      if(k==0)a.v.x=p.run,b.p.x=1.43f;
      if(k==3 || k==12 || k==15)b.p.x=.42f;
      if(k==4 || k==7 || k==10 || k==14)b.p.x=1.25f;
      if(k==9)b.p.x=-.88f;
      if(k==26)a.meter=100,b.p.x=4.62f;
      bool buried=false,stored=false,cargo=false,taunted=false,airborne=false,near_floor=false,jumped=false;
      float peak=0,travel=0;
      if(k>=8 && k<=12 || k>=14 && k<=17){
        a.grounded=b.grounded=false;a.p.y=b.p.y=k==17?3.54f:k==16?2.16f:1.45f;a.v.y=b.v.y=5;
      }
      int length=k==18?332:k==19?350:k==27?128:k==16?164:106;
      for(int t=0;t<length;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==(k==0?0:4)){
          if(k<=12){
            c.heavy=k>=5 && k<=7;c.attack=!c.heavy;
            c.x=k<=2 || k==5 || k==10 || k==11?1:k==9?-1:0;
            c.y=k==1 || k==3 || k==4?1:k==2 || k==6 || k==7 || k==12?-1:0;
          }
          if(k>=13 && k<=17)c.special=true,c.x=k<=15,c.y=k==16?1:k==17?-1:0;
          if(k>=20 && k<=22)c.grab=true;
          if(k>=23 && k<=25)c.taunt=k-22;
          if(k==26)c.signature=true;
        }
        if(k==28){
          if(t==4)c.special=true,c.x=1;
          if(a.action==Action::Special && a.frame==14){b.grounded=false;b.p.y=.075f;b.v.y=0;near_floor=true;}
        }
        if(k==29){c.grab=t==4;c.x=t>=20 && t<46;c.jump=t==30;c.attack=t==46;}
        if(k==18 || k==19 || k==27){
          int cut=k==19?258:104;
          c.special=t>=4 && t<=cut;c.shield=t==cut;
          if(k==18 && t>=131 && t<304)c.special=true;
          if(k==19){c.jump=t==271;c.special|=t==276;}
        }
        if(k>=20 && k<=22){
          if(t>=20 && t<45)c.x=1;
          if(t==46){c.attack=true;c.x=k==20?-1:0;c.y=k==21?1:k==22?-1:0;}
        }
        if((k==0 || k==7 || k>=8 && k<=11) && a.frame<a.move.start+4)b.protection=2;
        state.step(in);peak=std::max(peak,b.percent);
        if(k==29 && a.option && a.caught==1 && !a.grounded && a.p.y>.68f && b.p.y-a.p.y>1.3f)jumped=true;
        buried|=b.hurt_pose==4 && b.stun>50 && b.grounded;
        stored|=a.stored_light>0;airborne|=a.p.y>1.89f;
        taunted|=a.action==Action::Taunt && a.variant==k-23;
        if(a.action==Action::Grab && a.caught==1 && a.option && b.p.y>1.3f){cargo=true;travel=std::max(travel,a.p.x);}
        state.camera={.5f*(a.p.x+b.p.x),1.5f+.5f*(a.p.y+b.p.y)};state.view_width=7.45f;
        if((t==14 || t==20 || t==26 || t==34 || t==44 || t==54 || t==68 || t==82 || k==16 && t<136 || k==17 && t<48 || k==18 && t>264 || k==19 && t>270 && t<315) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(peak-want[k])<.02f;
      if(k==28)ok&=near_floor && !buried;
      if(k==29)ok&=jumped && travel>.5f;
      if(k==13)ok&=buried;
      if(k==16)ok&=a.hits==14 && airborne;
      if(k==17)ok&=a.hits==2;
      if(k==18 || k==19 || k==27)ok&=stored;
      if(k>=20 && k<=22)ok&=cargo && travel>.5f;
      if(k>=23 && k<=25)ok&=taunted;
      printf("option %d peak %.2f buried %d stored %d carried %.2f air %d\n",k,peak,buried,stored,travel,airborne);
      result(ok,labels[k]);
    }
  }
  if(p.mario){
    const char* labels[]={"dash_late","low_foot","fire_palm","rear_spin","neutral_late","meteor","meteor_late","drop_late","land_spin","bounce","reflect","splash","store","swing","cap_toss","thumb","tumble_taunt","whiff","angled","high_palm","high_spin"};
    const float targets[]={6,5,17.8f,12,5,14,10,7,2,4,6,0,0,11,0,0,0,0,0,23.14f,12.5f};
    for(int k=0;k<21;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==13){auto other=state.fighters[1];other.team=2;other.p={-1.06f,0};state.fighters.push_back(other);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.75f,0};
      if(k==0)a.v.x=p.run,b.p.x=1.48f;
      if(k==1 || k==2 || k==19)b.p.x=1.19f;
      if(k==3 || k==7)b.p.x=-.79f;
      if(k>=4 && k<=7){
        a.p.y=b.p.y=1.47f;a.grounded=b.grounded=false;a.v.y=b.v.y=5;
      }
      if(k==20){a.p.y=b.p.y=5;a.v.y=b.v.y=5;a.grounded=b.grounded=false;}
      if(k==8){a.p.y=1.44f;a.grounded=false;b.p.x=1.12f;}
      if(k==9)b.p.x=4.23f;
      if(k==10)b.p.x=3.58f;
      if(k==11 || k==12 || k==18)b.p.x=1.49f;
      if(k==17)b.p.x=4.7f;
      float peak=0,water=0;bool bounce=false,reflected=false,meteor=false,stored=false,angle=false,taunt=false;
      for(int t=0;t<120;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==(k==0?0:4)){
          if(k==20)c.attack=true,c.y=-1;
          if(k<=1 || k>=4 && k<=8 || k==17)c.attack=true,c.x=k==0 || k==5 || k==6 || k==17?1:k==7?-1:0,c.y=k==1 || k==8?-1:0;
          if(k==2 || k==3 || k==19)c.heavy=true,c.y=k==3?-1:0;
          if(k==9)c.special=true;
          if(k==10)in[1].special=true;
          if(k==13)c.grab=true;
          if(k>=14 && k<=16)c.taunt=k-13;
        }
        if(k==10 && t==18)c.special=true,c.x=1;
        if(k==11 || k==12 || k==18){
          c.special=t>=4 && t<=42;c.y=t==4?-1:k==18 && t>4 && t<=42?1:0;
          if(k==12){c.shield=t==39;if(t==63)c.special=true,c.y=-1;}
        }
        if(k==13 && t==20)c.x=-1;
        if(k==19 && t>=4 && t<80)c.heavy=true;
        if(k==0 && a.frame<12 || k==4 && a.frame<10 || k==5 && a.frame<12 || k==6 && a.frame<16 || k==7 && a.frame<14)b.protection=2;
        if(k==8 && !a.grounded)b.protection=a.p.y>.115f?2:0;
        state.step(in);peak=std::max(peak,b.percent);stored|=a.stored_light>0;
        meteor|=b.launch.y<-.2f && b.percent>0;taunt|=a.action==Action::Taunt && a.variant==k-14;
        for(const auto& o:state.objects){
          bounce|=o.kind==PlatformFight::Object::Kind::Ember && o.v.y>0;
          reflected|=o.reflections && o.owner==0 && std::abs(o.pocket_multiplier-1.5f)<.01f;
          if(o.kind==PlatformFight::Object::Kind::Spray){water=std::max(water,o.pressure);angle|=o.v.y>2;}
        }
        state.camera={.5f*(a.p.x+b.p.x),1.52f+.5f*(a.p.y+b.p.y)};
        state.view_width=std::max(6.37f,std::abs(a.p.x-b.p.x)+3.62f);
        if((t==14 || t==20 || t==26 || t==30 || t==36 || t==48 || t==64 || t==82 || (k==9 || k==10 || k==14) && t<52 || (k==3 || k==5 || k==6 || k==8) && t<36 || k==20 && t<=48) && !capture(labels[k],t,c,false))return 2;
        if(k==20 && t==48)break; // Sample airborne damage before the platform landing.
      }
      bool ok=std::abs(peak-targets[k])<.025f;
      if(k==5)ok&=meteor;
      if(k==9)ok&=bounce;
      if(k==10)ok&=reflected && !a.percent;
      if(k==11 || k==12 || k==18)ok&=water>.35f && b.p.x-a.p.x>2;
      if(k==12)ok&=stored;
      if(k==13)ok&=state.fighters[2].percent==8;
      if(k>=14 && k<=16)ok&=taunt;
      if(k==20)ok&=a.hits==6 && !a.grounded && a.frame>25;
      if(k==18)ok&=angle;
      printf("extra %d peak %.2f water %.2f dx %.2f bounce %d return %d stored %d meteor %d angle %d third %.1f\n",k,peak,water,b.p.x-a.p.x,bounce,reflected,stored,meteor,angle,k==13?state.fighters[2].percent:0.f);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f78"){
    const char* labels[]={"slice_mid","slice_tip","turn_mid","turn_tip","high_mid","high_tip","pierce","debris","ground_blade","edge_tip","thrust_mid","thrust_tip","rear_mid","rear_tip","arc_mid","arc_tip","mega","shadow_three","octa","barrier","back_hit","break_barrier","wing","extra_jump","armor","loss","miss","cancel","orbit","side_rush","wall","late_dash","late_slide","late_thrust","wing_behind","high_clean","lift_tip","plunge","charged","giga_bands","angle","barrier_cap","stack","air_miss","octa_entry","wall_expiry"};
    float totals[]={12,9,20,15,15.5f,11.5f,16.5f,13.5f,11.5f,13,10,11,14.5f,11.5f,11,8,23.6f,24,23.1f,0,0,0,9.75f,0,13.5f*1.3f,0,0,0,8,7,0,7,6,5.5f,0,17,14,0,26,39.2f,9,30,41.5f,0,0,0};
    for(int k=0;k<46;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==28 || k==39){
        auto tmp=state.fighters[1];tmp.team=2;tmp.p={3.27f,0};state.fighters.push_back(tmp);
        if(k==39){tmp.team=3;tmp.p={4.35f,0};state.fighters.push_back(tmp);}
      }
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.84f,0};
      if(k<16)b.p.x=k==6?2.73f:k==7?3.38f:k%2?2.88f:1.92f;
      if(k==9)a.p={8.42f,0},b.p={11.15f,0},b.grounded=false,b.v.y=4.11f;
      if(k==10 || k==11 || k==12 || k==13 || k==14 || k==15 || k==33 || k==37 || k==43){
        a.p.y=b.p.y=1.12f;a.grounded=b.grounded=false;a.v.y=b.v.y=5;
      }
      if(k==12 || k==13 || k==20)b.p.x*=-1;
      if(k==16 || k==17 || k==28 || k==39 || k==42)b.p.x=2.32f;
      if(k==20)b.facing=1;
      if(k==22 || k==23 || k==24 || k==25)a.percent=85;
      if(k==23 || k==25 || k==26 || k==27 || k==43)b.p.x=5.8f;
      if(k==44)b.p.x=3.33f;
      if(k==30 || k==45){a.p={state.arenas[state.arena].ground.front().left-2.12f,-.67f};a.grounded=false;a.v.y=2;b.p.x=3;}
      if(k==31)a.v.x=p.run,b.p.x=1.54f;
      if(k==34)a.percent=53,b.stock=2;
      if(k==35 || k==38)b.p.x=1.83f;
      if(k==36 || k==40){b.grounded=false;b.p={k==36?.66f:2.93f,k==36?2.28f:1.45f};b.v.y=3.43f;}
      if(k==37)a.p.y=.79f,b.p={.06f,0},b.grounded=true,b.v.y=0;
      float peak=0,guard=0,base=a.percent,other=0,outer_value=0;
      bool wing=false,wall=false,armor=false,octa=false,broken=false,cancel=false,jumped_from_wall=false;
      int jumps=0,orbs=0;
      for(int t=0;t<(k==42?315:k==17 || k==28?248:k==39?199:137);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==(k==31?0:4)){
          if(k<=1 || k==22 || k==26 || k==40)c.attack=true,c.x=1;
          if(k>=2 && k<=9 || k==24 || k==35 || k==38)c.heavy=true,c.x=k<=3 || k==24 || k==38,c.y=k==4 || k==5 || k==35?1:k>=6 && k<=9?-1:0;
          if(k>=10 && k<=15 || k==30 || k==31 || k==33 || k==43 || k==45)c.attack=true,c.x=k==12 || k==13?-1:k==14 || k==15 || k==43?0:1,c.y=k==14 || k==15 || k==43?1:0;
          if(k==32 || k==37)c.attack=true,c.y=-1;
          if(k==36)c.attack=true,c.y=1;
          if(k==19 || k==20 || k==21 || k==41)c.special=true,c.y=-1;
          if(k==27 || k==28)c.special=true,c.x=k==28;
          if(k==29)c.special=true,c.y=1;
        }
        if(k==16 && t>=4 && t<40 || k==39 && t>=4 && t<80)c.special=true;
        if((k==17 || k==42) && t>=4 && t<54 || k==42 && t>=93 && t<=141)c.special=true,c.x=1;
        if((k==18 || k==44) && t>=4 && t<20)c.special=true,c.y=k==44 && t>4?0:1,c.x=k==44 && t>4;
        if(k==29 && t>=5 && t<14)c.x=1;
        if((k==19 || k==20) && t==6)in[1].attack=true;
        if((k==21 || k==24 || k==41) && t==14){
          PlatformFight::Object o{};o.kind=PlatformFight::Object::Kind::FireArrow;o.p=a.p+glm::vec2(.56f,.84f);o.owner=1;o.source_profile=b.profile;o.life=80;o.radius=.42f;o.v.x=-8;o.impact={k==21?26.f:k==41?18.f:5.f,6,8,48};state.objects.push_back(o);
        }
        if(k==23 && (t==4 || t==25 || t==47))c.jump=true;
        if(k==25 && t==20)++a.ko;
        if(k==27 && t==12)c.shield=true;
        if(k==30 && t==23)c.jump=true;
        if(k==31 && a.frame<12 || k==32 && a.frame<12 || k==33 && a.frame<15 || k==35 && a.frame<20)b.protection=2;
        if(k==38 && t>4 && t<77)c.heavy=true;
        if(k==40 && t>=5 && t<=12)c.y=1;
        float vy=a.v.y;
        state.step(in);peak=std::max(peak,b.percent);guard=std::max(guard,a.sky.guard);
        if(wall && a.v.y>7 && !a.sky.wall)jumped_from_wall=true;
        wing|=a.sky.wing;wall|=a.sky.wall>0;octa|=a.sky.octa;broken|=a.stun>=38;
        armor|=a.action==Action::Heavy && a.percent>base;orbs=std::max(orbs,a.sky.orbs);
        if(k==23 && a.v.y>vy+2 && c.jump)++jumps;
        if(k==27 && t==13)cancel=a.action!=Action::Special;
        if(k==28 || k==39)other=std::max(other,state.fighters[2].percent);
        if(k==39)outer_value=std::max(outer_value,state.fighters[3].percent);
        state.camera={.5f*(a.p.x+b.p.x),1.63f+.5f*(a.p.y+b.p.y)};
        state.view_width=std::max({8.38f,std::abs(a.p.x-b.p.x)+4.43f,1.72f*(3.6f+std::abs(a.p.y-b.p.y))});
        if(k==30 || k==45){state.camera={state.arenas[state.arena].ground.front().left-1.11f,0};state.view_width=8.42f;}
        if((t==14 || t==20 || t==24 || t==32 || t==48 || t==78 || t==98 || t==162 || t==216 || t==266) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(peak-totals[k])<.03f;
      if(k==19)ok=guard>0 && !a.percent && std::abs(peak-12.5f-17.5f*std::min(1.f,guard/18))<.03f;
      if(k==20)ok&=a.percent>0 && !guard;
      if(k==21)ok&=broken && !a.percent;
      if(k==18)ok&=octa && a.hits==8;
      if(k==22 || k==34)ok&=wing;
      if(k==23)ok&=wing && jumps==3;
      if(k==24)ok&=armor;
      if(k==25)ok&=wing && !a.sky.wing;
      if(k==27)ok&=cancel;
      if(k==28)ok&=std::abs(other-7)<.02f;
      if(k==30)ok&=wall && jumped_from_wall;
      if(k==44)ok=octa && a.hits>1 && a.hits<8 && std::abs(peak-(7+2.3f*(a.hits-1)))<.03f;
      if(k==45)ok&=wall && !a.sky.wall && a.action!=Action::Air;
      if(k==37)ok=std::abs(peak-22)<.025f && a.hits==2;
      if(k==39)ok&=std::abs(other-24.2f)<.03f && std::abs(outer_value-16)<.03f;
      if(k==42)ok&=orbs==5;
      printf("celestial %d hit %.3f self %.1f guard %.1f wing %d jumps %d wall %d break %d armor %d orbs %d other %.1f outer_value %.1f\n",k,peak,a.percent,guard,wing,jumps,wall,broken,armor,orbs,other,outer_value);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f77"){
    const char* labels[]={"powered_cart","cart_capture","no_iron","wired","wire_edge","box_edge","build","no_block","table_call","lost_table","anvil_cancel","mining","rod_range","cart_escape","glide_late","up_axe","late_dash","late_forward","clean_back","unarmed","held_sweep","no_material","anvil_refall","no_anvil","rear_lava","repair","break_tool","moving_cut","surface_decay"};
    const float targets[]={19,0,0,28,14,10,0,0,0,0,10,0,0,0,3,8.775f,8.4f,12,13,2.72f,0,0,8,0,17.6f,0,6.12f,3.4f,0};
    for(int k=0;k<63;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];auto& w=a.bench;
      a.p={0,0};a.facing=1;b.facing=-1;b.p={.87f,0};
      int tier=k>=59?0:(k-29)%6-1,kind=k>=59?0:(k-29)/6;
      if(k>=29){w.level=std::max(0,tier);if(tier<0)w.durability.fill(0);}
      if(k==0)w.stock[4]=1;
      if(k==1 || k==13)b.p.x=4.06f;
      if(k==2 || k==23)w.stock[3]=0;
      if(k==4 || k==5)b.p.x=3.17f;
      if(k==6 || k==7 || k==10 || k==17 || k==18 || k==22 || k==23 || k==28 || k>=29 && kind>=3){
        a.p.y=2.7f;a.v.y=4.55f;a.grounded=false;
        if(k==17 || k==18 || k>=29){b.p.y=2.7f;b.v.y=4.55f;b.grounded=false;}
      }
      if(k==6 || k==7 || k==8 || k==11 || k==25 || k==28)b.p.x=4.5f;
      if(k==7 || k==21)w.stock.fill(0);
      if(k==9){w.table={.94f,0};w.bench_hp=2;b.p.x=2.24f;w.stock[5]=1;}
      if(k==12)b.p.x=2.87f;
      if(k==14)b.p={1.85f,2.64f},b.grounded=false,b.v.y=3.f;
      if(k==15)w.level=4;
      if(k==16 || k>=29 && kind==1)a.v.x=p.run,b.p.x=1.48f;
      if(k==18 || k==24 || k>=29 && kind==4)b.p.x=-.83f;
      if(k==19)w.durability.fill(0);
      if(k==22)b.p.x=3.89f;
      if(k==25)w.table={.88f,0},w.durability.fill(0);
      if(k==59)b.p.x=5;
      if(k==60)b.p.y=7.5f,b.grounded=false,b.v.y=10;
      if(k==61)w.durability[1]=0;
      if(k==26)w.durability[0]=1;
      bool caught=false,surface=false,returned=false,broken=false,moving=false,grip=false;float peak=0;int captured_frames=0;
      for(int t=0;t<(k==28?175:k==5?128:k==9?248:k==12?26:k>=59?123:k>=29?57:112);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==4){
          if(k<=2 || k==13)c.special=true,c.x=1;
          if(k>=3 && k<=5 || k==21)c.special=true,c.y=-1;
          if(k==6 || k==7 || k==8 || k==11 || k==25 || k==28)c.special=true,c.shield=k==8;
          if(k==9)c.special=in[1].attack=true;
          if(k==10 || k==22 || k==23)c.attack=true,c.y=-1;
          if(k==12)c.grab=true;
          if(k==14)c.special=true,c.y=1;
          if(k==15)c.attack=true,c.y=1;
          if(k==16 || k==17)c.attack=true,c.x=1;
          if(k==18)c.attack=true,c.x=-1;
          if(k==19 || k==26 || k==27)c.attack=true;
          if(k==24)c.heavy=true,c.y=-1;
          if(k>=29){c.heavy=kind==2;c.attack=!c.heavy;c.x=!kind?0:kind==4?-1:1;}
        }
        if(k==16 || k>=29 && kind==1){
          c={};if(!t)c.attack=true,c.x=1;
        }
        if(k>=59 && t==4){c={};c.heavy=true;c.y=k!=62;c.x=k==62;}
        if(k==9 && t==50)c.shield=c.special=true;
        if(k==9 && t==209)c.jump=true;
        if(k==62 && t>4 && t<80)c.heavy=true;
        if((k==1 || k==13) && t==15)c.jump=true;
        if(k==13 && w.prisoner==1)in[1].jump=true;
        if((k==3 || k==4) && t==47)c.special=true,c.y=-1;
        if(k==10 && t==14)c.jump=true;
        if(k==11 && t>=4 && t<=78)c.special=true;
        if(k==20 && t>=4 && t<=48)c.attack=true;
        if(k==26 && t==38)c.attack=true;
        if(k==27 && t>4 && t<=13)c.attack=true,c.x=1;
        if((k==16 && a.frame<12 || k==17 && a.frame<13 || k==18 && a.frame<12) && !peak)b.protection=2;
        if(k==22 && w.rebound && w.drop<=.3f && !peak)b.p={w.weight.x+.79f,0};
        if(k==14 && !peak && a.frame<17)b.protection=2;
        state.step(in);peak=std::max(peak,b.percent);
        captured_frames+=w.prisoner==1;caught|=w.prisoner==1;grip|=a.caught==1;
        surface|=a.grounded && a.p.y>1.65f && w.tiles[0].life;
        broken|=w.bench_hp<=0;returned|=broken && w.bench_hp>0;
        moving|=a.action==Action::Jab && a.p.x>.055f;
        state.camera={.5f*(a.p.x+b.p.x),1.28f+.5f*std::max(a.p.y,b.p.y)};
        state.view_width=std::max({6.45f,std::abs(a.p.x-b.p.x)+3.7f,1.6f*(3.23f+std::abs(a.p.y-b.p.y))});
        std::string label=k<29?labels[k]:k==59?"miss_wide":k==60?"miss_high":k==61?"bare_magma":k==62?"charge_sword":"tier_"+std::to_string(tier)+"_"+std::to_string(kind);
        if((t==12 || t==22 || k>=59 && (t==34 || t==72) || k<29 && (t==42 || t==68 || t==80 || t==108)) && !capture(label,t,c,false))return 2;
      }
      float expected=k<29?targets[k]:k==62?19.5f:k==61?18.2f:k>=59?0:(tier<0?.8f:tier==1?1.1f:tier==2?1.2f:tier==4?1.35f:1)*(kind==0?3.4f:kind==1?10.4f:kind==2?15:kind==3?10.5f:11.5f);
      bool ok=std::abs(peak-expected)<.024f;
      if(k==1 || k==13)ok&=caught && w.prisoner<0 && (k==1?captured_frames>=35:captured_frames<=16);
      if(k==6)ok&=surface && w.stock[0]==2;
      if(k==7)ok&=!surface;
      if(k==8)ok&=w.stock[1]==2 && glm::length(w.table-a.p)<1.23f;
      if(k==9)ok&=broken && returned && w.stock[1]==3 && w.stock[5]==1 && w.level==0 && std::abs(w.table.y)<.01f;
      if(k==10)ok&=w.cancelled;
      if(k==11)ok&=w.cycle>=3;
      if(k==12)ok&=grip;
      if(k==20)ok=a.hits>=2 && std::abs(peak-3.4f*a.hits)<.024f;
      if(k==25)ok&=w.durability[0]==12 && w.stock[1]==1;
      if(k==27)ok&=moving;
      if(k==28)ok&=surface && !w.tiles[0].life && a.grounded && a.p.y<.1f;
      printf("workshop %d actual %.3f want %.3f captured %d platform %d table %d restored %d cycle %d moved %d grip %d jump %d ride %d\n",k,peak,expected,caught,surface,broken,returned,w.cycle,moving,grip,w.cancelled,captured_frames);
      std::string label=k<29?labels[k]:k==59?"miss_wide":k==60?"miss_high":k==61?"bare_magma":k==62?"charge_sword":"tier_"+std::to_string(tier)+"_"+std::to_string(kind);
      result(ok,label.c_str());
    }
  }
  if(p.id=="f76"){
    const char* labels[]={"mega","dragon","ram_smash","mega_smash","dragon_smash","middle","tip","held_beam","boosted","expired","cycle","ram_air","mega_air","dragon_air","hook","tether","reflected","interrupted","aerial_smash","miss","powered_beam","up_angle","low_angle","opposite","rapid","back_sweep","boost_spin","left_charge","mega_charge","staggered_tap","air_mega","secondary_charge"};
    float totals[]={11,8,12.5f,21,16,16,13,12,9.2f,8,0,6,12,8.5f,9,0,9,0,16,0,12,8,8,7.5f,0,13,9.775f,18.4f,24.15f,7.5f,21,24.15f};
    for(int k=0;k<32;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.86f,0};
      if(k==0 || k==3 || k==12 || k==28 || k>=30)a.glove=1;
      if(k==1 || k==4 || k==13)a.glove=2;
      if(k==8 || k==20 || k==26)a.dragon_time=1200;
      if(k==9)a.dragon_time=2;
      if(k<=6 || k==18 || k>=27)b.p.x=k==6?3.76f:k==2?1.3f:2.27f;
      if(k==7 || k==19 || k==20)b.p.x=6;
      if(k==25 || k==23)b.p.x=-.86f;
      if(k==29 || k==31)b.p.x=-2.26f;
      if(k>=11 && k<=14 || k==18 || k==26 || k==30){
        a.p.y=b.p.y=1.08f;a.grounded=b.grounded=false;a.v.y=b.v.y=5;
      }
      if(k==15){a.p={-12,-.29f};a.grounded=false;b.p.x=4;}
      if(k==16)b.p.x=3.55f;
      if(k==21 || k==22){
        a.grounded=b.grounded=false;a.v.y=b.v.y=5;a.p.y=2;b.p={3.62f,k==21?3.4f:.6f};
      }
      bool ledge=false,reflect=false,rapid=false,last=false,dual=false,stopped=false;float peak=0;
      for(int t=0;t<(k==24?172:119);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==4){
          c.special=k<=4 || k>=10 && k<=15 || k==28;
          c.heavy=k>=2 && k<=7 || k==16 || k==18 || k==20 || k==25 || k>=27;
          c.attack=k==8 || k==9 || k==17 || k==19 || k>=21 && k<=24 || k==26;
          c.x=k<=9 || k>=17 && k<=23 || k>=27;
          c.y=k==10 || k==25?-1:k>=14 && k<=16?1:0;
        }

        if(k==10 && (t==34 || t==64)){c.special=true;c.y=-1;}
        if((k==7 || k==20 || k>=27) && t>4 && t<74){c.heavy=true;c.special=k==28;c.x=1;}
        if(k==16 && t==14){
          PlatformFight::Object o{};o.kind=PlatformFight::Object::Kind::FireArrow;o.p=a.p+glm::vec2(.98f,.74f);o.owner=1;o.source_profile=b.profile;o.life=100;o.radius=.42f;o.v.x=-8;o.impact={5,6,8,48};state.objects.push_back(o);
        }
        if(k==29 && t==40){c.special=true;c.x=-1;}
        if(k==30 && t>=4 && t<74){c.special=c.heavy=true;c.x=1;}
        if(k==31){
          c={};c.attack=t==4;c.x=t==4?1:t>=9?-1:0;
          c.special=c.heavy=t>=9 && t<=80;
        }
        if(k==17 && t==4)in[1].attack=true;
        if((k==21 || k==22) && t>=5 && t<=13)c.y=k==21?1:-1;
        if(k==23 && t==9){c.special=true;c.x=-1;}
        if(k==24 && t>=4 && t<75)c.attack=true;
        state.step(in);peak=std::max(peak,b.percent);ledge|=a.hang!=0;
        dual|=a.arms[0].tick && a.arms[1].tick;
        stopped|=a.stun && !a.arms[0].tick;
        rapid|=a.action==Action::Jab && a.variant==3;last|=a.action==Action::Jab && a.variant==4;
        reflect|=!state.objects.empty() && state.objects.front().owner==0;
        state.camera={.5f*(a.p.x+b.p.x),1.34f+std::max(a.p.y,b.p.y)*.5f};
        state.view_width=std::max({6.14f,std::abs(a.p.x-b.p.x)+3.6f,1.63f*(3.f+std::abs(a.p.y-b.p.y))});
        if(k==15){state.camera={-10.73f,.67f};state.view_width=7.66f;}
        if((t==12 || t==20 || t==30 || t==42 || t==72 || t==78 || k==24 && t%6==0) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(peak-totals[k])<.025f;
      if(k==10)ok&=a.glove==0;
      if(k==15)ok&=ledge;
      if(k==16)ok&=reflect && !a.percent;
      if(k==17)ok&=stopped && a.percent>0;
      if(k==23)ok&=dual;
      if(k==24)ok=rapid && last && peak>=18;
      if(k==28 || k==30)ok&=!dual && a.hits==1;
      if(k==29 || k==31)ok&=dual;
      printf("spring %d peak %.2f self %.2f ledge %d reflected %d rapid %d end %d dual %d stopped %d\n",k,peak,a.percent,ledge,reflect,rapid,last,dual,stopped);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f75"){
    const char* labels[]={"rapid","smash_level","smash_high","smash_low","high_shaft","low_shaft","sweep_back","dash_tip","forward_tip","rear_tip","ground_close","air_close","air_tip","shock","air_axe","air_shock","tether","tether_far","tether_meteor","tether_guard","cancel","commit","armor","bystander","spin_floor","pivot"};
    const float totals[]={13.9f,18,19.5f,17.25f,13,11.5f,23,13,12.75f,15,11.5f,9.5f,14.25f,8,25,8,0,17,10.5f,0,0,29,30,7,1,30};
    for(int k=0;k<26;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==23){auto copy=state.fighters[1];copy.team=2;copy.p={1.04f,0};state.fighters.push_back(copy);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.86f,0};
      if(k>=1 && k<=3 || k==8 || k==12)b.p.x=2.11f;
      if(k==6 || k==25)b.p.x=-.91f;
      if(k==7){a.v.x=p.run;b.p.x=2.17f;}
      if(k==9)b.p.x=-2.13f;
      if(k==13 || k==15)b.p.x=2.69f;
      if(k==8 || k==9 || k==11 || k==12 || k==14 || k==15){
        a.p.y=b.p.y=1.08f;a.grounded=b.grounded=false;a.v.y=b.v.y=5;
      }
      if(k==16){a.p={-12,-.29f};a.grounded=false;b.p.x=4;}
      if(k==17)b.p.x=4.15f;
      if(k==18){a.p.y=b.p.y=2.07f;a.grounded=b.grounded=false;b.percent=50;}
      if(k==20 || k==21)b.p.x=2.66f;
      if(k==24){a.p.y=1.74f;a.grounded=false;b.p.x=3.15f;}
      float peak=0,base=b.percent,self=0;bool ledge=false,meteor=false,rapid=false,last=false,pivot=false;int pull=0;float displacement=0;
      for(int t=0;t<161;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!k){c.attack=t==3 || t==32 || (t>=61 && t<=90);if(t>22 && b.p.x-a.p.x>.91f && !c.attack)c.x=1;}
        if(k>=1 && k<=6 && t==4){c.heavy=true;c.x=k<6;c.y=k==2 || k==4?1:k==1?0:-1;}
        if(k>=7 && k<=9 && !t){c.attack=true;c.x=k==9?-1:1;}
        if(k>=10 && k<=12 && t==4){c.special=true;c.x=1;}
        if((k>=13 && k<=15 || k==22 || k==25) && t==4){c.special=true;c.y=-1;}
        if(k==25 && t==9)c.x=-1;
        if(k>=16 && k<=19 && t==4){c.special=true;c.y=1;}
        if(k==19)in[1].shield=t<45;
        if(k==20 || k==21){c.special=t>=4 && t<=(k==20?26:48);c.shield=t==(k==20?25:49);}
        if(k==22)in[1].attack=t==22;
        if(k==23){c.grab=t==3;if(t==20)c.x=-1;}
        if(k==24){
          c.attack=t==0;
          if(a.frame==20){a.p.y=.13f;a.v.y=-10;b.p={a.p.x+.6f,0};}
        }
        state.step(in);peak=std::max(peak,b.percent-base);self=std::max(self,a.percent);
        rapid|=a.action==Action::Jab && a.variant==3;last|=a.action==Action::Jab && a.variant==4;
        if(k==16 && a.action==Action::Special && a.option==1){
          ++pull;displacement=std::max(displacement,a.p.x+12);
          state.camera={a.halo_target.x-1.12f,.12f};state.view_width=7.26f;
        }
        ledge|=a.hang!=0;meteor|=b.launch.y<-.2f && b.percent>60;pivot|=a.action==Action::Special && a.facing<0;
        if((t==14 || t==24 || t==36 || t==50 || (!k && t>=70 && t<114) || (k==16 || k==17) && t<=40 && !(t%4)) && !capture(labels[k],t,c,false))return 2;
      }
      bool ok=std::abs(peak-totals[k])<.025f;
      if(!k)ok&=rapid && last;
      if(k==16)ok&=ledge && pull>=10 && displacement>.41f;
      if(k==18)ok&=meteor;
      if(k==22)ok&=self>0;
      if(k==23)ok&=state.fighters[2].percent==5;
      if(k==25)ok&=pivot;
      printf("crest %d peak %.2f self %.2f ledge %d meteor %d extra %.1f\n",k,peak,self,ledge,meteor,k==23?state.fighters[2].percent:0.f);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f74"){
    const char* labels[]={"wave_hold","wave_air","wave_air_hold","punch_hold","punch_input","punch_input_hold","crack","crack_hold","crack_input","crack_input_hold","tackle_hold","tackle_input","tackle_input_hold","dunk_input","dodge_upper","geyser_middle","geyser_far","wolf","wolf_full","locked","left_punch","left_crack","left_geyser","left_wolf","tip","cancel_wave","short_charge","wolf_bystander","crack_foot","crack_foot_hold","geyser_full","taunt_command","crack_foot_input","crack_foot_input_hold","jab_command","tilt_go","miss_cancel","roll_attack","backward_party","taunt_cancel","negative_edge"};
    const float totals[]={9,10,11,14,16,17,12,12,14.4f,14.4f,13.9f,14.6f,16.6f,16.8f,11,23,20,25,25,13,16,14.4f,26,25,13,11,11.9f,25,15,18,26,16,18,21.6f,19,29,0,0,12,19,19};
    for(int k=0;k<41;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==27 || k==38){auto copy=state.fighters[1];copy.team=2;copy.p={k==27?2.22f:5.12f,0};state.fighters.push_back(copy);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];int face=k>=20 && k<=23?-1:1;
      a.p={0,0};a.facing=1;b.facing=-face;b.p={face*.88f,0};
      if(k==0 || k==1 || k==2)b.p.x=1.61f;
      if(k==1 || k==2){a.grounded=b.grounded=false;a.p.y=b.p.y=1.3f;a.v.y=b.v.y=3.21f;}
      if(k==15)b.p.x=2.43f;
      if(k==16)b.p.x=3.96f;
      if(k==24)b.p.x=1.56f;
      if(k==28 || k==29 || k==32 || k==33)b.p.x=2.24f;
      if((k>=15 && k<=18) || k==22 || k==23 || k==27 || k==30)a.percent=100;
      if(k==19)a.percent=99;
      bool strong=k==0 || k==2 || k==3 || k==5 || k==7 || k==9 || k==10 || k==12 || k==29 || k==33;
      if(k==35)a.percent=100;
      if(k==36 || k==37)b.p.x=4;
      int motion=0;
      int command=0;bool held=false;float peak=0,rise=0;bool canceled=false;
      for(int t=0;t<137;++t){
        std::array<Input,8> in{};auto& c=in[0];
        std::string seq=k==3?"6":k==4 || k==5 || k==20 || k==31?"236":k==6 || k==7 || k==28 || k==29?"4":
          k==8 || k==9 || k==21 || k==32 || k==33?"214":k==10?"8":k==11 || k==12 || k==26?std::string(k==26?23:24,'2')+"8":k==13?"623":
          k==15 || k==16 || k==19 || k==22?"2426":k==17 || k==23 || k==27?"2626":k==18?"236236":k==30?"21416":"5";
        int end=3+int(seq.size());
        if(t>=4 && t<=end){
          int n=seq[t-4]-'0';c.x=((n-1)%3-1)*face;c.y=(n-1)/3-1;
        }
        c.special=t==end || (strong && t>end && t<=end+9);
        if(k==14){c={};if(t==4){c.shield=true;c.y=-1;}c.attack=t==11;}
        if(k==24){c={};c.x=c.attack=t==4;}
        if(k==25){c={};c.attack=t==4;c.special=!canceled && a.action==Action::Jab && a.touched;if(c.special)canceled=true;}
        if(k==31 && t==end){c.special=false;c.taunt=1;}
        if(k==34 || k==35 || k==36 || k==39 || k==40){
          c={};if(t==4){c.attack=true;c.y=k==35?-1:0;}
          if(k==40 && !motion && t>4)c.attack=true;
          if(!motion && (a.touched || (k==36 && t==10)))motion=1;
          if(motion && t>=14 && !canceled){
            std::string path=k==35?"2426":"236";
            int n=path[motion-1]-'0';c.x=(n-1)%3-1;c.y=(n-1)/3-1;
            if(motion==int(path.size())){
              if(k==39)c.taunt=1;else if(k==36)c.special=true;else c.attack=k!=40;
              canceled=true;
            }else{++motion;if(k==40)c.attack=true;}
          }
        }
        if(k==37){c={};if(t==4){c.shield=true;c.x=-1;}c.attack=t==11;}
        if(k==38){c={};if(t==4){c.special=true;c.x=-1;}}
        state.step(in);peak=std::max(peak,b.percent);rise=std::max(rise,a.p.y);
        if(a.action==Action::Special || a.action==Action::Tilt){command=std::max(command,a.command);held|=a.strong_input;}
        if((t==12 || t==24 || t==36 || t==50 || (k==6 || k==14 || k==17 || k==11) && t>=14 && t<70 && t%3==0) && !capture(labels[k],t,c,true))return 2;
      }
      int want=k==4 || k==5 || k==20 || k==31?1:k==6 || k==7 || k==28 || k==29?8:k==8 || k==9 || k==21 || k==32 || k==33?2:
        k==11 || k==12?4:k==13?3:k==14?7:k==15 || k==16 || k==22 || k==30?5:k==17 || k==18 || k==23 || k==27?6:0;
      if(k==34 || k==39 || k==40)want=1;
      if(k==35)want=5;
      if(k==38)want=8;
      bool ok=std::abs(peak-totals[k])<.025f && command==want && (!strong || held);
      if(k==27)ok&=state.fighters[2].percent==15;
      if(k==25)ok&=canceled;
      if(k==11 || k==12)ok&=rise>2;
      printf("go %d peak %.2f command %d strong %d height %.2f extra %.1f\n",k,peak,command,held,rise,k==27?state.fighters[2].percent:0.f);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f73"){
    const char* labels[]={"rapid","spring_drop","spring_charge","feather_stock","egg_pickup","egg_expire","egg_steal","low_tip","side_tip","wing_late","wing_armor","burial","swing_extra","egg_bounce","wing_grab","charged_chop","charged_drill","charged_sweep"};
    for(int k=0;k<18;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;state.ticks=60;
      if(k==12){auto copy=state.fighters[1];copy.team=2;copy.p={1.39f,0};state.fighters.push_back(copy);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.82f,0};
      if(k==1){a.p.y=2.7f;a.grounded=false;b.p.x=.45f;}
      if(k==2 || k==3 || k==6 || k==13)b.p.x=6;
      if(k==3)a.stock=2;
      if(k==4 || k==5)b.p.x=3.16f;
      if(k==7 || k==8)b.p.x=1.55f;
      if(k==9)b.p.x=4.44f;
      if(k==10 || k==14){b.p.x=k==10?-.47f:-.73f;b.facing=1;}
      int uses=0,peakbounce=0;bool took=false,tossed=false,stumbled=false,armor=false,bury=false,rapid=false,last=false,grabbed=false;
      float rise=0,peak=0,self=0;int charge=0;
      for(int t=0;t<(k==3?566:k==5?164:146);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k==0){c.attack=t==3 || t==32 || (t>=61 && t<=90);if(t>22 && b.p.x-a.p.x>.91f && !c.attack)c.x=1;}
        if(k==1 || k==2){c.special=t==4 || (k==2 && t>=4 && t<=46);c.y=t==4;}
        if(k==3){
          if(t<420 && t%70==0){a.p={-4,0};a.v={};a.grounded=true;a.facing=1;c.x=1;c.special=true;}
          if(t==422)a.p.y=-50;
        }
        if(k>=4 && k<=6){
          if(t==4){c.special=true;c.y=-1;}
          if(t==50){auto& catcher=k==6?b:a;
            for(auto& egg:state.objects)if(egg.pressure==3){catcher.p={egg.p.x-.55f,0};catcher.v={};catcher.facing=1;}
            in[k==6].grab=true;
          }
          if(t==62 && k!=5)in[k==6].attack=true;
        }
        if((k==7 || k==8) && t==4){c.attack=true;c.y=k==7?-1:0;c.x=k==8;}
        if(k==9 || k==10 || k==14){
          if(t==4){c.x=1;c.special=true;}
          if(t==12 && k==14)in[1].grab=true;
          if(t==14 && k==10)in[1].attack=true;
        }
        if(k==11 || k==12){c.grab=t==3;if(t==20){c.y=k==11?-1:0;c.x=k==12?-1:0;}}
        if(k==13)c.special=t==4;
        if(k>=15 && t>=4 && t<=68){c.heavy=true;c.x=k==15;c.y=k==16?1:k==17?-1:0;}
        state.step(in);
        for(auto& egg:state.objects){
          peakbounce=std::max(peakbounce,egg.reflections);
          if(egg.pulse_tick==-2 && egg.owner==(k==6) && egg.pressure==3)tossed=true;
        }
        grabbed|=b.caught==0;
        armor|=b.action==Action::Jab && b.frame==b.move.start && a.wing_ticks && a.p.x-b.p.x<b.move.reach && a.percent==0;
        took|=(k==6?b:a).carrying_egg;rise=std::max(rise,a.p.y);peak=std::max(peak,b.percent);self=std::max(self,a.percent);
        uses=std::max(uses,5-a.feathers);charge=std::max(charge,a.charge);
        stumbled|=a.action==Action::Special && a.variant==1 && a.option<0;
        rapid|=a.action==Action::Jab && a.variant==3;last|=a.action==Action::Jab && a.variant==4;
        bury|=b.hurt_pose==4 && b.stun>50;
        if((k==0 && t>=70 && t<112 || k==3 && t<420 && t%70==22 || (k!=0 && k!=3 && (t==22 || t==56 || t==66 || t==90))) && !capture(labels[k],t,c,true))return 2;
      }
      bool ok=k==0?rapid && last && std::abs(peak-12.1f)<.025f:k==1?peak==3:k==2?charge==25 && rise>5:
        k==3?uses==5 && stumbled && a.stock==1 && a.feathers==5:k==4?took && tossed && std::abs(peak-9.22f)<.025f:
        k==5?took && std::abs(self-9.22f)<.025f:k==6?took && tossed && std::abs(self-9.22f)<.025f:k==7?peak==6:k==8?peak==9:
        k==9?peak==16:k==10?armor && self==0:k==11?bury:k==12?state.fighters[2].percent==8:
        k==13?peakbounce>=1 && peak>=3.79f && peak<5.4f:grabbed;
      if(k>=15)ok=charge==48 && std::abs(peak-1.3f*(k==15?16.f:k==16?13.5f:15.f))<.025f;
      printf("duo %d peak %.2f self %.2f height %.2f feathers %d used %d trip %d charge %d bounce %d pickup %d release %d other %.1f\n",k,peak,self,rise,a.feathers,uses,stumbled,charge,peakbounce,took,tossed,k==12?state.fighters[2].percent:0.f);
      result(ok,labels[k]);
    }
  }
  if(p.id=="f72"){
    for(int k=0;k<26;++k){
      const int entry=k==23?13:k>=24?7:k%21;
      int row=-1;
      for(int trial=1;trial<512;++trial){
        state.start();state.screen=Screen::Match;state.countdown=0;state.seed=trial*7981;state.ticks=60;
        auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.84f,0};
        if(k==18)a.percent=22;
        if(k==21)a.mp=0;
        if(k==23)a.mp=48.75f;
        if(k==24)b.p.x=6.1f;
        if(k==25)b.protection=90;
        std::array<Input,8> in{};in[0].special=true;in[0].y=-1;state.step(in);
        auto it=std::find(a.selection.begin(),a.selection.end(),entry);
        if(it!=a.selection.end()){row=int(it-a.selection.begin());break;}
      }
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      std::string label="command_"+std::to_string(k);
      int stock=a.stock,other=b.stock;float peak=0,height=0;bool effect=false,paid=false,ok=row>=0;
      for(int z=0;z<4;++z)for(int j=0;j<z;++j)ok&=a.selection[z]!=a.selection[j];
      for(int t=1;t<98;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t%3==0 && t<=3*row)c.y=-1;
        if(t==14){ok&=a.cursor==row;if(k==22)c.shield=true;else c.attack=true;}
        if(k==11 && a.spell==11 && a.frame+1==a.move.start){a.grounded=false;a.p.y=1.3f;}
        state.step(in);
        if(t==14)paid=(k==21 || k==22)?a.action!=Action::Special && a.mp==(k==21?0:100):
          a.spell>=0 && (k==20 || a.spell==entry) && a.mp==(entry==13?0:100-PlatformFight::costs[entry]);
        peak=std::max(peak,b.percent);height=std::max(height,a.p.y);
        effect|=entry==7?b.stun>60:k==11?a.iron>0:k==14?a.oomph>0:k==15?a.psyche>0:k==16?a.haste>0:k==17?a.bounce>0:k==18?a.percent==11 && a.heals==1:k==19?height>2:k==20?a.spell>=0 && a.spell<20:false;
        if((t==12 || t==30 || t==44) && !capture(label,t,c,true))return 2;
      }
      const float expected[]={15.5f,28,13.5f,25,22,17,35,0,1,3,1,15,50.1f,44.6f};
      ok&=paid;
      if(k<14)ok&=std::abs(peak-expected[k])<.025f || ((k==8 || k==9) && b.stock<other);
      if(k==12)ok&=a.stock<stock;
      if(k==7 || k==11 || (k>=14 && k<=20))ok&=effect;
      if(k==23)ok&=std::abs(peak-44.6f*.4875f)<.025f;
      else if(k>=21)ok&=peak==0 && !effect;
      printf("command %d row %d paid %d peak %.2f effect %d stock %d\n",k,row,paid,peak,effect,int(a.stock));
      result(ok,label.c_str());
    }
    for(int k=0;k<16;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.84f,0};
      if(k==9)a.mp=0;
      if(k==10)a.mp=34;
      if(k==11)state.seed=8;
      if(k==12)b.p.x=1.48f;
      if(k==13 || k==14){state.seed=k==13?8:1;b.p.x=1.48f;}
      if(k==15)b.p.x=4.4f;
      std::string label="tier_"+std::to_string(k);float low=a.mp,peak=0,height=0;bool crit=false;
      for(int t=0;t<122;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<10 || k==15){c.special=t>=4 && t<=(k>=9 || k%3==0?4:k%3==1?38:68);if(t==4){c.x=k/3==1;c.y=k/3==2;}}
        else if(t==4){c.heavy=k==11 || k==13 || k==14;c.attack=!c.heavy;c.x=k!=10;}
        state.step(in);
        peak=std::max(peak,b.percent);height=std::max(height,a.p.y);low=std::min(low,a.mp);crit|=a.critical;
        if((t==30 || t==44 || t==66 || t==78) && !capture(label,t,c,true))return 2;
      }
      const float expected[]={9,18,31,17,20,48,7,13,19,0,3,32,13,36,18,6};
      const int spend[]={6,16,36,8,18,42,5,9,18};
      bool ok=std::abs(peak-expected[k])<.025f;
      if(k<9)ok&=low==100-spend[k];
      if(k>=6 && k<9)ok&=height>1;
      if(k==10)ok&=a.mp>37;
      if(k==11 || k==13)ok&=crit;
      printf("tier %d peak %.2f low %.2f height %.2f crit %d\n",k,peak,low,height,crit);
      result(ok,label.c_str());
    }
  }
  if(p.id=="f71"){
    const char* names[]={"spirit_jab","spirit_dash","spirit_forward","spirit_up","spirit_low","spirit_heavy","spirit_rise","spirit_sweep","spirit_air","spirit_hook","spirit_reverse","spirit_spiral","spirit_invert","burst","eigaon","wings","tetrakarn","makarakarn","air_hook","tether","mid","far","burst_mid","burst_far","vault","twirl","dive","vault_spirit","twirl_spirit","dive_spirit","passive","damage","deplete","expiry","evade","counter_scale","vault_far","dive_far","dive_far_spirit"};
    const float values[]={11.9f,14,13,14,13,22,17,18,11,15,16,13,16,10,17,0,12,12.8f,5,0,3,1,6,3,3,3,4,4,4.5f,5.6f,0,0,0,0,5,24,.8f,1.2f,2};
    for(int k=0;k<39;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={.84f,0};
      if(k<18 || k==22 || k==23 || (k>=27 && k<=29) || k==32 || k==35 || k==38)a.spirit_ticks=1800;
      if(k==33)a.spirit_ticks=6;
      if(k==1)a.v.x=p.run;
      if(k==10)b.p.x=-.77f;
      if((k>=8 && k<=12) || k==18 || k==25 || k==26 || k==28 || k==29 || k>=37){
        a.grounded=false;a.p.y=1.35f;a.v.y=4.61f;b.grounded=false;b.p.y=1.4f;b.v.y=4.64f;
        if(k==26 || k==29 || k>=37){a.p.y=k>=37?4.38f:1.02f;b.p.y=0;b.v.y=0;b.grounded=true;}
      }
      if(k==19){a.p={-12,-.29f};a.grounded=false;a.v.y=0;}
      if(k==14 || k==17 || k==20 || k==22)b.p.x=3.32f;
      if(k==21 || k==23 || k==36)b.p.x=5.86f;
      if(k==15){a.p.x=-8;b.p.x=-7;}
      bool hang=false,dodge=false;float peak=0,maxpower=0;int drain=0;
      for(int t=0;t<(k==14?306:135);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!k){c.attack=t==3 || t==32 || t==61;if(t>22 && b.p.x-a.p.x>.91f && !c.attack)c.x=1;}
        if(k>=1 && k<=12 && !t){
          c.heavy=k>=5 && k<=7;c.attack=!c.heavy;
          c.x=k==1 || k==2 || k==5 || k==9?1:k==10?-1:0;
          c.y=k==3 || k==6 || k==11?1:k==4 || k==7 || k==12?-1:0;
        }
        if((k>=13 && k<=29 || k>=34) && t==3){
          c.special=true;c.x=k==14;c.y=k==15 || k==18 || k==19?1:k==16 || k==17 || k==35?-1:0;
        }
        if(t==6){
          c.jump=k==24 || k==27 || k==36;
          if(k==25 || k==28)c.y=1;
          if(k==26 || k==29 || k>=37)c.y=-1;
        }
        if(k==16)in[1].attack=t==10;
        if(k==35 && t==8){in[1].heavy=true;in[1].x=-1;}
        if(k==34 && t==18)c.x=-1;
        if((k==17 || k==31 || k==32) && t==12){
          PlatformFight::Object shot{};shot.kind=PlatformFight::Object::Kind::FireArrow;
          shot.owner=1;shot.source_profile=b.profile;shot.life=80;shot.radius=.33f;shot.p=a.p+glm::vec2(.92f,.83f);
          shot.v.x=-10;shot.impact={8,6,8,51};state.objects.push_back(shot);
        }
        int previous=a.spirit_ticks;
        state.step(in);peak=std::max(peak,a.p.y);hang|=a.hang!=0;dodge|=a.slope>0 && a.protection>0;
        maxpower=std::max(maxpower,a.rebellion);drain=std::max(drain,previous-a.spirit_ticks);
        if(k>=13 && k<=19 && t<(k==14?290:83)){
          state.camera={k==19?-10.f:k==15?-7.35f:1.16f,k==15?4.26f:k==19?.82f:k==18?2.25f:1.57f};
          state.view_width=k==15?13.41f:k==18?8.14f:6.91f;
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      bool ok=std::abs(b.percent-values[k])<.023f;
      if(k==15)ok&=peak>3.4f;
      if(k==19)ok&=hang;
      if(k==30)ok&=maxpower>1.21f && maxpower<1.27f;
      if(k==31)ok&=maxpower>10.4f && a.percent==8;
      if(k==32)ok&=drain>=128;
      if(k==33)ok&=!a.spirit_ticks && a.rebellion>0;
      if(k==34)ok&=dodge;
      if(!ok)std::printf("trial %d self=%.2f rise=%.2f gauge=%.3f delta=%d hang=%d\n",k,a.percent,peak,maxpower,drain,hang);
      result(ok,names[k]);
    }
  }
  if(p.id=="f71"){
    for(int k=0;k<8;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.p={k>=4?8.27f:k==0?3.37f:k==1?5.88f:.89f,0};b.facing=-1;
      if(k<2 || k>=6)a.spirit_ticks=1800;
      if(k==3)a.spirit_ticks=15;
      for(int t=0;t<100;++t){
        std::array<Input,8> in{};auto& c=in[0];
        c.special=k==3?t==25:k==2?t>=4 && t<31:t==4;
        if(k<2 || k==5 || k==7)c.jump=t==7;
        state.step(in);
      }
      const char* labels[]={"vault_spirit_mid","vault_spirit_far","repeat_neutral","after_expiry","out_of_range","vault_outside","burst_outside","rising_burst_outside"};
      bool ok=k>=4?b.percent==0:k==0?std::abs(b.percent-1.6f)<.01f:k==1?std::abs(b.percent-1.3f)<.01f:k==2?a.hits==2:b.percent==5 && !a.spirit_ticks;
      result(ok,labels[k]);
    }
  }
  if(p.id=="f70"){
    const char* names[]={"dash_late","tilt_head","tilt_tip","swing_head","sweep_back","pot","meteor_late","held_ball","late_ball","interrupted_ball","swallow","cloud_center","cloud_edge","full_center","full_edge","stem_far","full_close","footstool","rapid_bites","armor","stem_hurt","fire_bystander","save_charge","early_bite"};
    const float values[]={7,9,7,19,14,11,9,14,13,14,0,1.2f,.6f,2.7f,1.6f,12,18.2f,4,14.8f,8.4f,26,34,0,0};
    for(int k=0;k<24;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      if(k==21){auto other=state.fighters[1];other.team=2;other.p={6,0};state.fighters.push_back(other);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.facing=-1;b.p={1.59f,0};
      if(!k)a.v.x=p.run;
      if(k==4)b.p.x=-1.45f;
      if(k==5 || k==6){a.grounded=b.grounded=false;a.p.y=1;b.p.y=1.18f;a.v.y=b.v.y=4.65f;}
      if(k>=7 && k<=10)b.p.x=k==8?3.64f:k==9?.54f:4.3f;
      if(k==15)b.p.x=2.23f;
      if(k==16 || k==18 || k==19 || k==21)b.p.x=.73f;
      if(k==20)b.p.x=6.93f;
      if(k==23)b.p.x=4.6f;
      if(k==21)a.meter=100;
      if(k==17){b.grounded=false;b.p={.24f,1.61f};b.v.y=-3.8f;}
      bool noStun=true,armed=false,dropped=false,exposed=false,lifted=false,slammed=false;float first=0;
      for(int t=0;t<188;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=6 && !t){
          c.heavy=k==3 || k==4;c.attack=!c.heavy;
          c.x=k==0 || k==3 || k==5;c.y=k==1?1:k==2 || k==4 || k==6?-1:0;
        }
        if((k==0 || k==6) && !a.hits)b.p.x=a.p.x+(!t || a.frame<a.move.start+4?4.f:.75f);
        if(k>=7 && k<=10){
          c.special=t>=5 && t<=(k==10?23:56);
          if(k==7 && t==19){b.p={.07f,1.43f};b.grounded=false;b.v.y=2;}
          if(k==8)c.x=t==56;
          if(k==9)in[1].attack=t==21;
        }
        if((k>=11 && k<=14) || k==22){
          c.special=t==4 || (k<13?t==10:t==72);c.x=c.special;
          if(k==22)c.shield=t==32;
          if(k!=22)b.p.x=k==11 || k==13?1.16f:k==12?1.94f:2.45f;
        }
        if(k==15 || k==16 || k==19 || k==20 || k==23){
          c.special=t==4 || (k!=15 && t>=5 && t<67);c.y=t==4?-1:0;
          if(k==19)in[1].attack=t==22;
          if(k==20)in[1].attack=t==66;
          if(k==23)c.attack=t==25;
        }
        if(k==17)c.y=-1;
        if(k==18)c.attack=t==3 || t==32 || (t>=61 && t<=79);
        if(k==21){c.signature=t==5;if(t==73)state.fighters[2].p.x=1.54f;}
        state.step(in);
        if(!first && b.percent)first=b.percent;
        if(k==21 && a.frame==86 && b.p.y-a.p.y>1.31f)lifted=true;
        if(k==21 && a.frame==92 && b.p.y-a.p.y<.26f && b.percent==34)slammed=true;
        noStun&=!b.stun;
        armed|=a.stored_light>0;
        for(auto& o:state.objects)if(o.owner==0 && o.pressure==1 && o.pulse_tick==2)dropped=true;
        exposed|=a.percent>0 && a.frame>=13 && b.p.x-a.p.x>3;
        if((k==9 || k==13 || k==17 || k==18) && t<116){
          state.view_width=k==17?7.81f:6.31f;state.camera={.76f,k==17?2.07f:1.37f};
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      bool ok=std::abs((k>=11 && k<=14?first:b.percent)-values[k])<.022f;
      if(k==9)ok&=dropped && a.percent>0;
      if(k>=11 && k<=14)ok&=noStun && (k<13 || armed);
      if(k==19)ok=std::abs(a.percent-2.4f)<.01f && std::abs(b.percent-18.2f)<.01f;
      if(k==20)ok=a.percent>0 && !b.percent && exposed;
      if(k==21)ok&=state.fighters[2].percent==3 && lifted && slammed;
      if(k==22)ok=armed && !a.stored_light && first>1.2f && first<2.7f;
      if(!ok)std::printf("trial %d first=%.3f self=%.3f bank=%d dropped=%d exposed=%d\n",k,first,a.percent,armed,dropped,exposed);
      result(ok,names[k]);
      if(k==21)state.fighters.resize(2);
    }
  }
  if(p.id=="f70"){
    for(int k=0;k<4;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.p={.22f,1.55f};b.facing=-1;
      if(!k){b.grounded=false;b.v.y=-3;}
      if(k==1)b.p={6.93f,0};
      if(k==2)b.p={.78f,0};
      if(k==3)b.p={-4.31f,0};
      for(int t=0;t<145;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k==1)in[1].attack=t==66;
        if(k>=2){
          c.special=t>=4 && t<67;c.y=t==4?-1:0;
          if(k==2)c.attack=t==25;else c.x=t==27?-1:0;
        }
        state.step(in);
      }
      const char* names[]={"standing_no_bite","no_stem_safe","early_bite_near","turn_stem"};
      bool ok=!k?!b.percent:k==1?!a.percent:k==2?b.percent>0 && b.percent<26:b.percent==26;
      result(ok,names[k]);
    }
  }
  if(p.id=="f69"){
    const char* names[]={"whip_early","whip_missed","revenge_stack","revenge_throw","revenge_damage","tilt_hand","smash_foot","front_feet","back_foot","meteor_feet","dash_late","body_late","front_late_leg","front_late_foot","down_late_leg","down_late_foot","landing_near","landing_far","lariat_rear","revenge_timeout"};
    const float values[]={12,4,0,0,0,13,20,13,13,15,9,7,9,9.6f,8,9,10.8f,5.5f,13,0};
    for(int k=0;k<20;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};b.p={.84f,0};a.facing=1;b.facing=-1;
      if(k==10)a.v.x=p.run;
      if((k>=7 && k<=9) || (k>=11 && k<=15)){
        a.grounded=b.grounded=false;a.p.y=1;b.p.y=1.15f;a.v.y=b.v.y=4.65f;
      }
      if(k==18)b.p.x=-1.12f;
      if(k==19){a.revenge=2;a.revenge_ticks=3;}
      if(k==16 || k==17){a.p.x=-8;b.p.x=2;}
      bool held=false,boosted=false;float peak=0,first=0;
      for(int t=0;t<163;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=1){
          c.x=t==4;c.special=t==4;
          if(!k && a.caught>=0 && a.frame-a.slope==11)c.attack=true;
        }else if(k<=4){
          c.special=t==4 || (k==2 && t==66);c.y=c.special?-1:0;
          if(t==13 || (k==2 && t==75) || (k==4 && t==63)){
            PlatformFight::Object shot{};shot.p=a.p+glm::vec2(.02f,.76f);shot.owner=1;shot.source_profile=b.profile;shot.life=6;shot.radius=.3f;
            shot.impact={t==13?10.f:k==2?15.f:36.f,3,4,45};state.objects.push_back(shot);
          }
          if(k==3 && t==64){b.p.x=a.p.x+.76f;in[1].grab=true;}
          if(k==3 && t==82)in[1].y=1;
        }else if(k<=15){
          if(!t){
            c.attack=k!=6;c.heavy=k==6;c.x=k==8?-1:k==5 || k==6 || k==7 || k==10 || k==12 || k==13?1:0;
            c.y=k==9 || k>=14?-1:0;
          }
          if(!a.hits){
            float dist=k==12 || k==14 || k==11 || k==10?.81f:1.61f;
            if(k>=10 && (!t || a.frame<a.move.start+4))dist=5.f;
            b.p.x=a.p.x+(k==8?-dist:dist);
          }
        }else if(k<=17){
          c.special=t==4;c.y=t==4;
          if(a.action==Action::Special && a.frame>=a.move.start+34 && !a.hits)b.p.x=a.p.x+(k==16?.9f:1.87f);
        }else if(k==18)c.special=t==4;
        state.step(in);held|=a.caught>=0 || a.held_by>=0;
        peak=std::max(peak,a.revenge);boosted|=a.revenge_ticks>0;
        if(!first && b.percent)first=b.percent;
        if((k<=2 || k==16) && t<105){
          state.view_width=8.18f;state.camera={k==16?-6.7f:0.f,2.f};
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      bool ok=std::abs((k==18?first:b.percent)-values[k])<.021f;
      if(k<=1)ok&=held && a.percent==(k==1?4:0);
      if(k==2)ok=peak==3 && a.percent==10;
      if(k==3)ok=held && peak==2.25f && a.revenge==1;
      if(k==4)ok=peak==2.25f && a.revenge==1 && a.percent==40;
      if(k==19)ok=boosted && a.revenge==1;
      if(!ok)std::printf("trial %d first=%.3f peak=%.3f self=%.3f held=%d boost=%.3f\n",k,first,peak,a.percent,held,a.revenge);
      result(ok,names[k]);
    }
  }
  if(p.id=="f69"){
    for(int k=0;k<16;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;
      int swing=k/2;int dir=k%2?-1:1;
      for(int t=0;t<103 && !a.hits;++t){
        std::array<Input,8> in{};in[0].special=t==4;
        b.p.x=a.p.x+dir*(a.action==Action::Special && a.frame>=a.move.start+9*swing-1?1.13f:5.f);
        state.step(in);
      }
      const float expected[]={17,13,12,10,11,9,11,9,10,8,10,8,8,6,8,6};
      auto name=std::string("spin_")+(dir>0?"front_":"back_")+std::to_string(swing+1);
      result(a.hits==1 && b.percent==expected[k],name.c_str());
    }
  }
  if(p.id=="f69"){
    const char* test[]={"swing_early","swing_mid","swing_late","swing_latest","suplex_hitbox","suplex_outside"};
    for(int k=0;k<6;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto extra=state.fighters[1];extra.team=2;extra.p={6.1f,0};state.fighters.push_back(extra);
      auto& a=state.fighters[0];auto& b=state.fighters[1];auto& other=state.fighters[2];
      a.p={0,0};a.facing=1;b.p={.78f,0};b.facing=-1;
      for(int t=0;t<80;++t){
        std::array<Input,8> in{};in[0].grab=t==3;if(t==20)in[0].x=k<4?1:-1;
        if(a.action==Action::Throw && a.frame==(k<4?1+3*k:15))
          other.p=b.p+glm::vec2(k==5?-2.5f:.21f,0);
        state.step(in);
      }
      bool ok=other.percent==(k<4?4+2*k:k==4?14:0) && b.percent==(k<4?12:14);
      if(!ok)std::printf("collateral %.2f target %.2f\n",other.percent,b.percent);
      result(ok,test[k]);
      state.fighters.resize(2);
    }
  }
  if(p.id=="f68"){
    const char* names[]={"pot_late","pluck_far","cracker_late","sign_late","bucket_back","pom_late","front_mid","front_late","back_mid","back_late","up_late","down_late","slow_cast","cast_back","cast_up","cast_down","guard_line","manual_trap","early_cancel","tether","hall_extra","pocket_miss","reel_empty","balloon_pop","inbound_hook","repeat_hammer"};
    const float target[]={6,8,8,10,8,6,4,2.5f,5,3,5,5,9.5f,18.7f,18.7f,18.7f,0,17.9f,0,0,50.5f,0,0,0,16.2f,6};
    for(int k=0;k<26;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      if(k==20){auto extra=state.fighters[1];extra.team=2;extra.p={2.14f,0};state.fighters.push_back(extra);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.p={1.34f,0};b.facing=-1;
      if(!k){a.v.x=p.run;b.p.x=3.35f;}
      if(k==4)b.p.x=-1.21f;
      if(k>=5 && k<=11){a.grounded=false;a.p.y=1;a.v.y=4.3f;b.grounded=false;b.p.y=1.24f;b.v.y=4.2f;}
      if(k>=6 && k<=9)b.p.x=(k<8?1:-1)*(k%2?4.09f:2.76f);
      if(k>=12 && k<=16)b.p.x=2.69f;
      if(k==17 || k==22 || k==24)b.p.x=7.91f;
      if(k==25)b.p.x=.77f;
      if(k==19){a.p={-12,.88f};a.grounded=false;a.v.y=0;}
      if(k==20)a.meter=100;
      bool held=false,hang=false,cancel=false;float launch=0,rise=0;
      for(int t=0;t<144;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==0 && k<12){
          c.heavy=k>=2 && k<=4;c.attack=!c.heavy;
          c.x=k==0 || k==2 || k==6 || k==7?1:k==8 || k==9?-1:0;
          c.y=k==3 || k==10?1:k==1 || k==4 || k==11?-1:0;
        }
        if(k==2 || k==3 || k==5 || k==10 || k==11){
          if(!a.hits)b.p.x=(a.frame<a.move.start+(k==3?9:4) || t==0)?4:.82f;
        }
        if(k==12 && t>=2 && t<=4)c.x=1;
        if(k>=12 && k<=24 && t==4){
          c.special=k!=20;c.signature=k==20;c.x=k<=16 || k==19 || k==22 || k==24;
          c.y=k==17?-1:k==18 || k==23?1:0;
        }
        if(k>=13 && k<=15 && t>8 && t<38){c.x=k==13?-1:0;c.y=k==14?1:k==15?-1:0;}
        if(k==16)in[1].shield=t>=3 && t<65;
        if(k==17){
          if(t==53){c.special=true;c.y=-1;}
          if(t==67)b.p.x=1.61f;
        }
        if(k==18)c.shield=t==32;
        if(k==23 && (t==17 || t==23)){
          PlatformFight::Object shot{};shot.owner=1;shot.source_profile=b.profile;shot.life=5;
          shot.p=a.p+glm::vec2(t==17?-.42f:.42f,2.04f);shot.radius=.13f;shot.impact={6,7,8,45};
          state.objects.push_back(shot);
        }
        if(k==23 && t==20)held=a.power==1 && a.option==1;
        if(k==23 && t==25)hang=a.power==0 && a.option==3;
        if(k==22 || k==24)c.attack=t==36;
        if(k==24 && t==38)b.p.x=3.35f;
        if(k==25)c.attack=t==3 || t==37 || t==71;
        state.step(in);
        if(a.caught==1)held=true;
        hang|=a.hang!=0;rise=std::max(rise,a.p.y);
        if(t==48)cancel=a.action!=Action::Special;
        if(!launch && b.percent)launch=k==13?b.launch.x:b.launch.y;
        if((k==13 || k==19 || k==17) && t<105){
          state.camera={k==19?-10.f:1.69f,k==19?.8f:1.63f};state.view_width=7.63f;
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      bool ok=std::abs(b.percent-target[k])<.022f;
      if(k>=12 && k<=15)ok&=held;
      if(k==13)ok&=launch<0;
      if(k==14)ok&=launch>6;
      if(k==15)ok&=launch>0 && launch<5;
      if(k==16)ok&=!held;
      if(k==18)ok&=cancel && rise>1;
      if(k==19)ok&=hang;
      if(k==20)ok&=state.fighters[2].percent==25;
      if(k==21)ok&=!a.stored_light;
      if(k==24)ok&=held;
      if(k==25)ok&=a.hits==3;
      if(k==23)ok&=held && hang && cancel;
      if(k==22)ok&=a.action!=Action::Special;
      result(ok,names[k]);
      if(k==20)state.fighters.resize(2);
    }
  }
  if(p.id=="f67"){
    using PlatformFight::Object;
    const char* moves[]={"clap_hands","punch_tip","punch_high","punch_low","punch_high_close","punch_low_close","press_quake","kick_feet","back_fist","dash_late","upper_late_arm","upper_late_fist","leg_late_bury","leg_late_air","leg_late_quake","balloon_late","kick_late_legs","kick_late_feet","head_late","stamp_late","fall_late","plank","fall_meteor"};
    const float expected[]={13,19,19.95f,19.57f,17.325f,16.995f,4,15.5f,19,11,7.4f,8.9f,8,10,7,8,8,10,10,9,8,10,3};
    for(int k=0;k<23;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.facing=1;b.facing=-1;a.p={0,0};b.p={4,0};
      bool air=k==7 || k==8 || (k>=15 && k<=19);
      if(air){a.grounded=false;a.p.y=1.14f;a.v.y=5;}
      if(k==9)a.v.x=p.run;
      bool downward=false;
      float gap=k==8?-1.61f:k==6 || k==14?2.f:k<=3 || k==7 || k==11 || k==17?1.62f:.85f;
      for(int t=0;t<96;t++){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==0){
          c.heavy=(k>=1 && k<=6) || k>=20;c.attack=!c.heavy;
          c.x=k==8?-1:k<=5 || k==7 || k==9 || k==16 || k==17?1:0;
          c.y=k==10 || k==11 || k==18 || k>=20?1:k==6 || (k>=12 && k<=14) || k==19?-1:0;
        }
        if(t>=2 && t<=9 && k>=2 && k<=5)c.y=k%2?-1:1;
        if(!a.hits && (k<=8 || (a.frame>=a.move.start+(k>=21?7:k==20?3:5) && t>0))){
          b.p=a.p+glm::vec2(gap,0);b.v=a.v;b.grounded=a.grounded;
          if(k==13 || k==22){b.grounded=false;b.p.y=.54f;}
        }
        state.step(in);
        if(k==22 && a.hits && b.launch.y<-.1f)downward=true;
        if((k==2 || k==3) && t<44){state.camera={.75f,1.56f};state.view_width=6.4f;if(!capture(moves[k],t,c,false))return 2;}
      }
      result(std::abs(b.percent-expected[k])<.022f && (k!=22 || downward),moves[k]);
    }
    for(int k=0;k<3;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.p={1,0};b.facing=-1;
      bool sunk=false,out=false,back=false;
      for(int t=0;t<96;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==4){c.attack=k<2;c.special=k==2;c.y=k<2?-1:0;c.x=k==2;}
        if(k==1 && !a.hits){b.p.y=.18f;b.grounded=false;b.v.y=0;}
        state.step(in);
        sunk|=b.grounded && b.hurt_pose==4 && b.stun>30;
        out|=a.ejected;back|=out && !a.ejected;
      }
      result(k==2?out && back && a.hits==2:sunk==(k==0) && b.percent==13,k==2?"crown_recovered":k==0?"ground_bury":"air_no_bury");
    }
    const char* trials[]={"inhale_throw","steal_crown","counter_outer","reflect","armor_split","armor_break","armor_rear","throw_collateral","piledriver_bury","counter_ceiling","counter_outer_ceiling"};
    for(int k=0;k<11;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      if(k==7){auto extra=state.fighters[1];extra.team=2;extra.p={1.92f,0};state.fighters.push_back(extra);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};b.p={.81f,0};a.facing=1;b.facing=-1;
      bool held=false,missing=false,stolen=false,broken=false,buried=false,blocked=false,returned=false,flight=false,duplicate=false;
      float armor=0;
      if(k==0){b.p={1.8f,0};b.protection=32;}
      if(k==1){b.p={-.25f,0};b.protection=68;}
      if(k==2 || k==10)b.p.x=1.42f;
      if(k==3)b.p.x=3.15f;
      for(int t=0;t<202;t++){
        std::array<Input,8> in{};auto& c=in[0];
        if(k==0)c.special=t>=4 && t<=74;
        if(k==1){
          if(t==4 || t==69){c.special=true;c.x=1;}
          if(t>=23 && t<48)c.x=-1;
          if(t==31)a.p.x=-1.83f;
          for(const auto& crown:state.objects)if(crown.pressure==1 && crown.pulse_tick==0 && !stolen)in[1].grab=true;
          if(t==84){in[1].attack=true;b.facing=-1;}
        }
        if(k==2 || k==3 || k>=9){
          if(t==4){c.special=true;c.y=-1;}
          if(k!=3 && t==12){
            in[1].attack=true;
            b.p.x=(k==2 || k==10)?1.42f:.8f;
          }
          if(k!=3 && t==13){b.move.reach=2.1f;b.move.impact.damage=k>=9?42:4;}
        }
        if(k>=4 && k<=6 && t==4){c.attack=true;c.y=-1;a.grounded=false;a.p.y=.48f;a.v.y=5;}
        if(k>=4 && k<=6 && t==11){
          Object o{};o.kind=Object::Kind::Wave;o.source_profile=b.profile;o.owner=1;o.life=17;
          o.p=a.p+glm::vec2(k==6?-.31f:.31f,.95f);o.radius=.54f;o.impact={k==5?38.f:12.f,5,8,44};
          b.p.x=k==6?-1.5f:1.5f;state.objects.push_back(o);
        }
        if(k==3 && t==12){
          Object o{};o.kind=Object::Kind::Wave;o.source_profile=b.profile;o.owner=1;o.life=60;o.radius=.48f;
          o.p={1.1f,1};o.v.x=-8;o.impact={10,5,8,44};state.objects.push_back(o);
        }
        if(k==7 || k==8){c.grab=t==3;if(t==20){c.x=k==7;c.y=k==8?-1:0;}}
        state.step(in);
        held|=a.caught==1;missing|=a.ejected;broken|=a.stun>100;armor=std::max(armor,a.halo_target.x);
        buried|=b.grounded && b.stun>=55;
        if(k==1){
          for(const auto& o:state.objects)if(o.pressure==1 && o.pulse_tick==2)stolen=true;
          if(t==71)blocked=a.action!=Action::Special && a.ejected;
          for(const auto& crown:state.objects)if(crown.pressure==2 && crown.life>0){
            flight=true;duplicate|=!a.ejected;
          }
          returned|=stolen && !a.ejected;
        }
        if((k<=1 || k==5) && t<115){state.camera={k==1?-.91f:.45f,1.61f};state.view_width=k==1?6.1f:8.7f;if(!capture(trials[k],t,c,false))return 2;}
      }
      bool ok=k==0?held && a.dealt==12:k==1?missing && stolen && blocked && returned && flight && !duplicate && a.percent==6:k==2?std::abs(b.percent-8.4f)<.02f:
        k==3?b.percent==15 && !a.percent:k==4?a.percent==6 && armor>=6:k==5?broken && armor>=18 && !a.halo_target.x:k==6?a.percent==12 && !armor:
        k==7?b.percent==10 && state.fighters[2].percent==7:k==8?buried && b.percent==5:k==9?b.percent==50:b.percent==35;
      result(ok,std::string(trials[k])+" self "+std::to_string(a.percent)+" plate "+std::to_string(armor)+" flags "+std::to_string(held+2*missing+4*stolen+8*blocked+16*returned));
      if(k==7)state.fighters.resize(2);
    }
  }
  if(p.relic()){
    if(p.id=="f66e"){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;a.percent=145;b.p={1.54f,0};b.facing=-1;
      bool glass=false,aura=false;
      auto counterpart=p;counterpart.id="f66";
      for(int t=0;t<126;t++){
        std::array<Input,8> in{};if(t==4){in[0].special=true;in[0].y=-1;}
        state.step(in);
        for(const auto& o:state.objects)if(o.owner==0 && o.pressure==3){
          auto type=trap_attribute(o,p);
          if(o.pulse_tick<0)glass|=type==PlatformFight::TrapAttribute::None;
          else aura|=type==PlatformFight::TrapAttribute::Aura && trap_affects(type,true) && !trap_affects(trap_attribute(o,counterpart),true);
        }
      }
      result(glass && aura,"aura_and_fire_immunity");
      result(a.hits==9 && std::abs(a.dealt-13.3f)<.02f,"fixed_aura_at_145");
    }
    const char* distanceTests[]={"overhead_body","overhead_chain","overhead_tip","overhead_side_miss","upper_side_miss","wide_side_miss","loose_up","loose_side_miss","slide_late"};
    const float contact[]={2,10,12,0,0,0,1,0,3.5f};
    for(int k=0;k<9;k++){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.p={3.4f,0};b.facing=-1;
      if(k<4){a.p.y=.75f;a.v.y=5;a.grounded=false;}
      for(int t=0;t<76;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==4){c.attack=k!=4;c.heavy=k==4;c.y=k<6?1:k==8?-1:0;}
        if(k<6 && !a.hits){
          b.grounded=false;b.v=a.v;b.p=a.p+(k>=3?glm::vec2(2.63f,0):glm::vec2(.1f,k==0?.56f:k==1?1.64f:2.69f));
        }
        if(k==6 || k==7){
          c.attack=t>=4 && t<42;c.y=t>6;
          if(t>=17 && !a.hits){b.grounded=false;b.v={};b.p=a.p+(k==6?glm::vec2(.07f,1.63f):glm::vec2(1.7f,0));}
        }
        if(k==8){
          if(t==17)c.attack=true;
          if(a.frame>=23 && !a.hits)b.p.x=a.p.x+.91f;
        }
        state.step(in);
        if(k==2 && t<40){state.camera={0,3.1f};state.view_width=9.7f;if(!capture(distanceTests[k],t,c,false))return 2;}
      }
      result(k==6?b.percent>=1:std::abs(b.percent-contact[k])<.01f,distanceTests[k]);
    }
    const char* titles[]={"level_chain","level_tip","wide_chain","full_chain","full_tip","upper_tip","whirl_chain","whirl_tip","fair_chain","fair_tip","bair_chain","bair_tip","uair_chain","uair_tip","kick_late","slide_single","chain_hold","floor_trap","short_rush_tip"};
    const float values[]={10,12,10,16,18,16,14,16,10,12,10,12,10,12,7,5,0,10.4f,1.5f};
    for(int k=0;k<19;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.facing=1;b.facing=-1;a.p={0,0};
      float range=(k==1 || k==4 || k==5 || k==7 || k==9 || k==11 || k==13)?2.61f:1.84f;
      b.p={(k==10 || k==11)?-range:k==17?2.88f:k==15?.8f:range,0};
      if(k>=8 && k<=14){a.grounded=b.grounded=false;a.p.y=b.p.y=1.65f;a.v.y=b.v.y=5.3f;}
      bool held=false;float first=0;
      for(int t=0;t<112;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==4){
          c.heavy=k>=3 && k<=7;c.special=k==17;c.attack=!c.heavy && !c.special;
          c.x=k<2 || k==3 || k==4 || k==8 || k==9?1:k==10 || k==11?-1:0;
          c.y=k==2 || k==5 || k==12 || k==13?1:k==6 || k==7 || k==14 || k==15 || k==17?-1:0;
        }
        if((k==2 || k==5 || k==12 || k==13) && !a.hits){
          b.grounded=false;b.p=a.p+glm::vec2(.14f,range);b.v=a.v;
        }
        if(k==14)b.p.x=t<19?3:.82f;
        if(k==16 && t>=4 && t<54){c.attack=true;c.x=t>20;c.y=t>30;}
        if(k==18){c.attack=t==4 || t==33 || t==62;b.p.x=t<61?3:1.67f;}
        state.step(in);held|=a.action==Action::Jab && a.variant==3;
        if(!first && b.percent)first=b.percent;
        if((k==16 || k==17) && t<106){state.camera={1.54f,1.56f};state.view_width=7.3f;if(!capture(titles[k],t,c,false))return 2;}
      }
      bool ok=k==16?held && a.hits>0:k==18?first==1.5f:std::abs(b.percent-values[k])<.021f;
      result(ok,titles[k]);
    }
  }
  if(p.id=="f65"){
    const char* paths[]={"tail_spin_tip","triple_tip","wing_stab_tip","heel_clean","spin_late","plasma_late","air_jumps","two_captures","charge_interrupt"};
    for(int k=0;k<9;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      if(k==7)for(int j=2;j<=3;j++){auto extra=state.fighters[1];extra.team=j;extra.p={1.16f+.28f*j,0};state.fighters.push_back(extra);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.p={1.52f,0};b.facing=-1;
      if(k<=4){a.grounded=b.grounded=false;a.p.y=1.14f;b.p.y=k==3?.31f:1.1f;a.v.y=b.v.y=5;}
      if(k==5)b.p.x=6.5f;
      if(k==7)a.meter=100;
      if(k==8)b.p.x=.82f;
      int used=0;bool interrupted=false;
      for(int t=0;t<125;t++){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=4 && !t){c.attack=true;c.x=k==1;c.y=k==2?1:k==3?-1:0;}
        if(k==4)b.p.x=t<12?4:.82f;
        if(k==5)c.special=t==4;
        if(k==6)c.jump=t==3 || t==22 || t==40;
        if(k==7)c.signature=t==4;
        if(k==8){c.special=t>=4 && t<=36;in[1].attack=t==23;}
        state.step(in);
        used=std::max(used,p.jumps-a.air_jumps);
        if(k==8 && a.percent>=7 && a.action!=Action::Special)interrupted=true;
      }
      float targets[]={12,17,14,14,5,3.5f};
      bool ok=k<6?std::abs(b.percent-targets[k])<.01f:k==6?used==2:k==7?a.hits==6 && a.dealt==140 && state.fighters[3].percent==0:interrupted;
      result(ok,std::string(paths[k])+" received "+std::to_string(a.percent)+" jumps "+std::to_string(used));
      if(k==7)state.fighters.resize(2);
    }
    const char* names[]={"spear_tip","wing_tip","bash_tip","skewer_shaft","blitz_forward","blitz_back","blitz_down","needle","plasma_bounce","scream_ko","rush_wall","air_rush"};
    for(int k=0;k<12;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.p={k<3?1.53f:k==5?-1.45f:k==8?5.f:1.1f,0};b.facing=-1;
      auto backup=state.arenas[state.arena].ground;
      if(k==10){auto wall=backup.front();wall.left=1.92f;wall.right=4;wall.y=wall.end_y=1.6f;state.arenas[state.arena].ground.insert(state.arenas[state.arena].ground.begin(),wall);}
      if(k==6 || k==11){a.grounded=false;a.p.y=k==6?3.6f:2.4f;if(k==11){b.grounded=false;b.p.y=2.4f;}}
      if(k==9){a.meter=100;b.percent=30;a.p.x-=3.15f;b.p.x-=3.15f;}
      int stocks=b.stock;bool bounce=false,rapid=false,held=false;
      std::vector<float> changes;
      for(int t=0;t<137;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==4){
          c.attack=k<3;c.special=k>=3 && k!=7 && k!=9;c.signature=k==9;
          c.x=k==0 || k>=10;c.y=k==1 || (k>=4 && k<=6)?1:k==2 || k==3?-1:0;
        }
        if(k>=4 && k<=6 && t>=8 && t<21){c.x=k==4?1:k==5?-1:0;c.y=k==6?-1:0;}
        if(k==7)c.attack=t==4 || (t>=32 && t<65);
        state.step(in);
        if(a.hits>int(changes.size()))changes.push_back(a.dealt);
        for(auto& o:state.objects)if(o.owner==0 && o.v.y>0)bounce=true;
        rapid|=a.action==Action::Jab && a.variant==3;held|=a.caught==1;
        if(t<105 && k>=4){state.camera={.3f,1.7f};state.view_width=8;if(!capture(names[k],t,c,false))return 2;}
      }
      state.arenas[state.arena].ground=backup;
      const float total[]={13,9,9,5,16,16,20,0,4.5f,0,18,11};
      bool ok=k==7?rapid && a.hits>5:k==9?b.stock<stocks:std::abs(b.percent-total[k])<.02f;
      if(k==8)ok&=bounce;
      if(k==9)ok&=changes==std::vector<float>{15,55,70};
      if(k==10)ok&=changes==std::vector<float>{4,6,18};
      if(k>=10)ok&=held;
      result(ok,std::string(names[k])+" damage "+std::to_string(b.percent)+" hits "+std::to_string(a.hits));
    }
  }
  if(p.id=="f64"){
    for(int k=0;k<3;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.p={.71f,0};b.facing=-1;b.ink_coat=100;b.damage_at=state.ticks;
      float first=0;
      for(int j=0;j<(k?70:29);++j){
        std::array<Input,8> in{};auto& c=in[0];c.grab=j==3;
        if(j==18){c.attack=k==0;c.x=k==1;c.y=k==2;}
        state.step(in);if(!first && b.percent)first=b.percent;
      }
      bool ok=std::abs(first-(k==0?1.95f:k==1?7.5f:4.5f))<.02f && std::abs(b.percent-(k==0?1.95f:k==1?12.f:9.f))<.02f;
      result(ok,k==0?"marked_pummel":k==1?"marked_forward_throw":"marked_up_throw");
    }
    const char* names[]={"dry_brush","dry_upper","dry_upper_edge","dry_bucket","dry_bucket_far","dry_bucket_back","dry_bucket_back_far","wet_brush_edge","wet_upper_edge","wet_bucket_far","wet_bucket_back","wet_bucket_back_far","dry_roller","moving_dry","bury","spray_low","spray_emptying","refill_guard","refill_empty","refill_vulnerable","empty_burst","burst_full","jump_outer","jump_landing","jab_burst","dash_late","cross_toe","cross_late","rear_tip","down_tip","dry_throw","ink_damage","ink_cap","ink_fade","splash_mark","roller_reverse","refill_ko"};
    for(int k=0;k<37;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.p={.76f,0};b.facing=-1;
      if(k<7 || k==12 || k==13 || k==18 || k==20 || k==30 || k==36)a.uses[0]=0;
      if(k==2 || k==4 || k==7 || k==8 || k==9 || k==22 || k==26 || k==29)b.p.x=1.38f;
      if(k==5 || k==6 || k==10 || k==11 || k==28)b.p.x=k==5 || k==10?-.75f:-1.34f;
      if(k==15)a.uses[0]=21;
      if(k==16)a.uses[0]=6;
      if(k==17 || k==19)a.uses[0]=12;
      if(k==21)b.p.x=1.4f;
      if(k==22 || k==23){a.p.x=-8;b.p.x=k==22?-6.64f:-4.1f;}
      if(k==25 || k==27 || k==35)b.p.x=5;
      if(k==25)a.v.x=p.run;
      if(k>=26 && k<=29){a.grounded=b.grounded=false;a.p.y=b.p.y=1.08f;a.v.y=b.v.y=3.7f;}
      if(k==31 || k==32 || k==33){b.ink_coat=k==31?30:100;b.damage_at=state.ticks;}
      if(k==36){a.stock=2;a.p.y=-32;a.grounded=false;}
      bool buried=false,marked=false,dry=false,refill=false,reversed=false,land=false;
      for(int t=0;t<(k==33?690:224);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=11 && t==3){c.heavy=true;c.x=k==0 || k==7;c.y=c.x?0:k==1 || k==2 || k==8?1:-1;}
        if(k==12 || k==13 || k==14 || k==35){
          if(!t){c.special=true;c.x=1;}
          if(k==13)c.x=1;
          if(k==35 && t==22)c.x=-1;
        }
        if(k==15 || k==16 || k==34)c.special=!t;
        if(k>=17 && k<=19){c.special=t<68;c.shield=k!=18 && t<68;if(k==19)in[1].attack=t==23;}
        if(k==20 || k==21){c.special=t<69;c.y=!t?-1:0;}
        if(k==22 || k==23){
          if(!t){c.special=true;c.y=1;}
          if(k==23 && t==52)b.p.x=a.p.x+.75f;
        }
        if(k==24)c.attack=t==3 || (t>=32 && t<75);
        if(k>=25 && k<=29 && !t){c.attack=true;c.x=k==28?-1:k==29?0:1;c.y=k==29?-1:0;}
        if((k==25 || k==27) && a.frame==a.move.start+5 && !a.hits){b.p=a.p+glm::vec2(.75f,0);b.v=a.v;}
        if(k==30){c.grab=t==3;c.x=t==20;}
        if((k==31 || k==32) && t==3){c.x=1;c.attack=true;}
        state.step(in);
        buried|=b.stun>=46 && b.grounded;marked|=b.ink_coat>0;
        dry|=!a.uses[0];refill|=a.action==Action::Special && !a.variant && a.option;
        reversed|=a.facing<0 && a.v.x<-4;land|=a.grounded && a.landing>0;
        if((k==17 || k==23 || k==24 || k==35) && t<108){
          state.camera={a.p.x,a.p.y+1.25f};state.view_width=6.1f;
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      float values[]={12,14,10,10,5,9,4,16,14,7,11,6,2,3,11,.63f,.315f,0,0,0,0,15,6,8,0,6,12,7,10,12,3,12.5f,15,0,.945f,0,0};
      bool ok=std::abs(b.percent-values[k])<.025f;
      if(k==14)ok&=buried && marked;
      if(k==16)ok&=dry;
      if(k==17 || k==18)ok&=refill && a.uses[0]==100;
      if(k==19)ok&=refill && a.percent>0;
      if(k==20)ok&=!a.hits;
      if(k==23)ok&=land;
      if(k==24)ok=a.hits>=7 && marked && std::abs(b.percent-(6.5f+.4f*(a.hits-3)))<.025f;
      if(k==33)ok&=!b.ink_coat;
      if(k==34)ok&=marked;
      if(k==35)ok=reversed;
      if(k==36)ok=a.stock==1 && a.uses[0]==100;
      printf("ink %s supply=%d marked=%d buried=%d refill=%d land=%d\n",names[k],a.uses[0],marked,buried,refill,land);
      result(ok,names[k]);
    }
  }
  if(p.id=="f63"){
    for(int mode=0;mode<4;++mode){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,1.32f};a.v.y=4;a.grounded=false;a.facing=1;
      b.p={mode==1?.78f:5.f,1.32f};b.v.y=4;b.grounded=false;b.facing=-1;
      if(mode==3){a.grounded=true;a.p={-8,0};a.v={};b.p={-7.3f,0};b.grounded=true;b.v={};}
      int kicks=0;bool stage=false;
      for(int t=0;t<220;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(!t || (mode==3 && t==66) || ((mode==1 || mode==2) && (t==29 || t==54))){
          c.special=true;c.x=mode==3?0:1;c.y=mode==3;
        }
        if(mode==3 && t==59)c.jump=true;
        if(a.action==Action::Special && ((!mode && a.frame==17) || (mode==1 && a.skid==2 && a.frame==9) || (mode==3 && t>66 && a.frame==5))){
          b.p=a.p+glm::vec2(.72f,0);b.v=a.v;b.grounded=false;b.stun=0;b.launch={};stage=true;
        }
        state.step(in);kicks=std::max(kicks,a.skid);
      }
      bool ok=mode==0?stage && b.percent==6:mode==1?stage && kicks==2 && a.hits==2 && b.percent==12:
        mode==2?kicks==1 && !a.hits:stage && a.hits==14 && std::abs(b.percent-13)<.025f;
      printf("repeat %d hits %d damage %.2f kicks %d staged %d\n",mode,a.hits,b.percent,kicks,stage);
      result(ok,mode==0?"after_late":mode==1?"after_repeat_hit":mode==2?"after_repeat_whiff":"twist_both_contacts");
    }
    const char* names[]={"after_early","after_clean","after_down","air_twist","double_twist","witch_time","rapid","neutral_hold","moon_hold","late_neutral","late_dash","upper_late","trip_foot","back_foot","down_body","down_heel","straight_fist","upper_mid","upper_end","stomp_late","slide_mid","slide_late","slide_only","climax_expiry","climax_plain","climax_ko","climax_bonus","tilt_first","tilt_second","fair_first","fair_second","arts_escape"};
    for(int k=0;k<32;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      bool delayed=k==1 || (k>=9 && k<=11) || (k>=17 && k<=21);
      a.p={0,0};a.facing=1;b.p={delayed?5.f:k==12 || k==16 || k==15?1.3f:k==13?-1.27f:k==14?.32f:.72f,0};b.facing=-1;
      if(k<=3 || (k>=7 && k<=9) || (k>=13 && k<=15) || k==29 || k==30){
        a.grounded=false;a.p.y=1.17f;a.v.y=4.4f;b.grounded=false;b.p.y=1.17f;b.v.y=4.4f;
      }
      if(k==4){a.p.x=-8;b.p.x=-7.3f;}
      if(k==10)a.v.x=p.run;
      if(k>=23 && k<=26)a.meter=100;
      if(k==25)b.percent=55;
      bool slowed=false,triggered=false,reused=false,lag=false;
      int pulse=0;float high=0;
      for(int t=0;t<310 && state.screen==Screen::Match;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=2 && !t){c.special=true;c.x=1;}
        if(k==2 && t==2)c.y=-1;
        if(k==3 || k==4){
          if(!t || (k==4 && t==66)){c.special=true;c.y=1;}
          if(k==4 && t==59)c.jump=true;
        }
        if(k==5){if(!t){c.special=true;c.y=-1;}if(t==7)in[1].attack=true;in[1].x=t>14;}
        if(k==6)c.attack=t==3 || t==32 || (t>=61 && t<104);
        if(k==7 || k==8){c.attack=t<24;if(!t)c.y=k==8;}
        if((k==9 || k==10 || k==13 || k==14 || k==15 || k==29 || k==30) && !t){
          c.attack=true;c.x=k==13?-1:k==10 || k==29 || k==30?1:0;c.y=k==14 || k==15?-1:0;
        }
        if(t==3 && (k==11 || k==12 || (k>=16 && k<=19) || k==27 || k==28)){
          c.heavy=k>=16 && k<=19;c.attack=!c.heavy;c.x=k==16 || k>=27;c.y=k==11 || k==17 || k==18?1:k==12 || k==19?-1:0;
        }
        if(t==15 && (k==28 || k==30))c.attack=true;
        if(k>=20 && k<=22 && !t){c.special=true;c.x=1;}
        if(k>=23 && k<=26){
          if(!t)c.signature=true;
          if(t==15 && k!=23){c.heavy=true;c.x=1;}
          if(k==26 && a.chain_target>=0)c.attack=t%2;
        }
        if(k==31){if(!t){c.special=true;c.y=-1;}if(t==42)in[1].attack=true;}
        if(delayed && !a.hits && a.action!=Action::Neutral){
          int cutoff=k==1?2:k==18?7:k==19?11:k==21?10:k==17?4:5;
          if(a.frame-a.move.start>=cutoff-1){b.p=a.p+glm::vec2(.75f,0);b.v=a.v;}
        }
        bool rising=a.action==Action::Special && a.variant==2 && a.frame==6;
        state.step(in);
        if(!rising && a.action==Action::Special && a.variant==2 && a.frame==6)++pulse;
        slowed|=b.slow>0;triggered|=a.chain_target>=0;reused|=a.stored_light>=20;
        lag|=a.grounded && a.stun>=16;high=std::max(high,a.p.y);
        if((k==0 || k==2 || k==4 || k==6 || k==7 || k==8) && t<(k==6 || k==4?156:76)){
          state.camera={(a.p.x+b.p.x)*.5f,1.42f+(a.p.y+b.p.y)*.5f};
          state.view_width=std::max({6.6f,std::abs(a.p.x-b.p.x)+3.5f,(std::abs(a.p.y-b.p.y)+4.6f)*1.5f});
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      float totals[]={6,7,11.5f,6,0,0,0,11,10.5f,6,8,8,6,13,12,14,16,16,15,15,7.5f,7,8,0,52,107,65,3,6,4,7.3f,0};
      bool ok=std::abs(b.percent-totals[k])<.026f;
      if(k==4)ok=reused && lag && pulse>=2 && high>4;
      if(k==5)ok=slowed && !a.percent;
      if(k==6)ok=a.hits>8 && std::abs(b.percent-(10.5f+.2f*(a.hits-5)))<.03f;
      if(k==23)ok&=!triggered && !a.art_time;
      if(k==25)ok=state.winner==0 && state.screen==Screen::Results;
      if(k==31)ok=!slowed && a.percent>0;
      printf("witch %s peak=%.2f debt=%d lag=%d pulses=%d target=%.2f hits=%d\n",names[k],high,reused,lag,pulse,b.percent,a.hits);
      result(ok,names[k]);
    }
  }
  if(p.id=="f62"){
    for(int mode=0;mode<3;++mode){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};b.p={.76f,0};a.facing=1;b.facing=-1;
      if(mode==2){a.grounded=b.grounded=false;a.p.y=b.p.y=3.1f;}
      bool pinned=false,long_stun=false;
      for(int t=0;t<125;++t){
        std::array<Input,8> in{};
        if(!t){in[0].special=true;in[0].x=1;}
        if(t==25){in[0].x=-1;if(mode<2)b.p.x=5;}
        if(a.option==3 && a.frame==a.slope+(mode?6:2))b.p.x=a.p.x-.82f;
        state.step(in);
        pinned|=a.option==1;long_stun|=b.stun>=30;
        if(mode<2 && t<65){state.camera={a.p.x,1.44f};state.view_width=6.8f;}
        if(mode<2 && t<65 && !capture(mode?"back_kick_late":"back_kick",t,in[0],false))return 2;
      }
      bool pass=mode==2?(!pinned && !long_stun && a.hits==1 && b.percent==8):(pinned && long_stun && a.hits==2 && b.percent==(mode?14:19));
      result(pass,mode==2?"no_midair_pin":mode?"rear_late":"rear_clean");
    }
    const char* names[]={"pin_back","pin_jump","pin_drop","pin_wait","pin_tip","pin_air","shot_only","charged_shot","bite_charge","rapid","side_center","side_tip","down_middle","down_tip","upper_side","upper_tip","charge_ticks","late_neutral","late_wings","late_body","late_edge","pillar_mid","pillar_far","throw_tip","throw_back_tip","jab_tip","jab_end_tip","surge_ratio","kick_late"};
    for(int k=0;k<29;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      if(k==23 || k==24){auto extra=state.fighters[1];extra.team=2;extra.p={k==23?1.76f:-1.76f,0};state.fighters.push_back(extra);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      float dist[]={.74f,.74f,.74f,.74f,1.78f,.84f,3.48f,3.48f,.75f,.7f,1.34f,2.11f,-.85f,-1.72f,1.26f,.62f,.84f,5,5,5,5,1.88f,2.82f,.7f,.7f,1.23f,1.23f,.84f,.79f};
      a.p={0,0};a.facing=1;b.p={dist[k],0};b.facing=-1;
      if(k==21 || k==22)a.meter=100;
      if(k==5 || k==17 || k==18){a.grounded=false;a.p.y=.6f;a.v.y=2.4f;}
      bool exited=false,stunned=false;
      for(int t=0;t<205;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=5 || k==28){
          if(!t){c.special=true;c.x=1;}
          if(t==25){if(k==0)c.x=-1;if(k==1)c.jump=true;if(k==2)c.y=-1;if(k==28){c.x=1;b.p.x=5;}}
          if(k==28 && a.option==2 && a.frame==a.slope+6)b.p.x=a.p.x+.8f;
          if(k==1)exited|=a.v.y>7;
          if(k==2)exited|=t==29 && a.action==Action::Neutral;
        }
        if(k==6 || k==7 || k==8)c.special=!t || (k==7 && t<=67) || (k==8 && t>=14 && t<=45);
        if(k==9)c.attack=t==3 || (t>=32 && t<75);
        if(k>=10 && k<=16 && (t==3 || (k==16 && t>=3 && t<43))){
          c.heavy=true;c.x=k==10 || k==11 || k==16;c.y=k==12 || k==13?-1:k==14 || k==15?1:0;
        }
        if(k==15 && a.frame==a.move.start-1){b.grounded=false;b.p.y=1.08f;b.v.y=0;}
        if(k>=17 && k<=20){
          if(t==(k<19?0:3)){c.attack=true;c.x=k==18?-1:0;c.y=k>=19;}
          if(a.action!=Action::Neutral && a.frame==a.move.start+5){
            b.p=a.p+glm::vec2(k==18?-.8f:k==20?1.21f:.73f,0);b.v=a.v;
          }
        }
        if(k==21 || k==22)c.signature=!t;
        if(k==23 || k==24){c.grab=t==3;if(t==20)c.x=k==23?1:-1;}
        if(k==25 || k==26){
          c.attack=t==3 || (k==26 && (t==32 || t==61));
          if(c.attack)b.p.x=1.23f;
        }
        if(k==27){if(!t){c.y=-1;c.special=true;}if(t==2){in[1].heavy=true;in[1].x=-1;}}
        state.step(in);
        stunned|=b.stun>=16;
        if((k<3 || k==9) && t<(k==9?118:89)){
          state.camera={(a.p.x+b.p.x)*.5f,1.48f+(a.p.y+b.p.y)*.5f};
          state.view_width=std::max(6.6f,std::abs(a.p.x-b.p.x)+3.4f);
          if(!capture(names[k],t,c,false))return 2;
        }
      }
      float totals[]={12,7,7,7,15,8,4,11,24,0,12,16.7f,9,14,10,15,0,5.5f,9,6,9,38,36,7,8.5f,2.5f,8.5f,0,14};
      bool ok=std::abs(b.percent-totals[k])<.025f;
      if(k==1 || k==2)ok&=exited;
      if(k==6 || k==7)ok&=stunned;
      if(k==9)ok=a.hits>=7 && b.percent==7+.5f*(a.hits-3);
      if(k==16)ok=a.hits==4 && std::abs(b.percent-(3*.5f+11*(1+.3f*18/48)))<.025f;
      if(k==23 || k==24)ok&=state.fighters[2].percent==(k==23?10:12);
      if(k==27)ok=std::abs(b.percent-18)<.01f && a.percent==0;
      result(ok,names[k]);
    }
  }
  if(p.id=="f61"){
    auto reset_limit=[&](float distance){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,0};a.facing=1;b.p={distance,0};b.facing=-1;
    };
    for(int k=0;k<2;++k){
      reset_limit(.74f);
      auto& a=state.fighters[0];
      bool attempted=false;
      for(int t=0;t<100;++t){
        std::array<Input,8> in{};
        if(!t){in[0].special=true;in[0].x=1;}
        if(k && t==12)in[0].special=true;
        if(!attempted && a.action==Action::Special && a.frame-a.move.start==(k?18:9)){
          in[0].special=true;attempted=true;
        }
        state.step(in);
      }
      result(attempted && a.hits==1+k && a.dealt==(k?7.f:4.f),k?"cross_late_third":"cross_late_second");
    }
    const char* names[]={"limit_beam","limit_cross","limit_climb","touch","air_beam","air_limit_beam","late_beam","late_air_beam","cross_one","cross_two","rise_only","charge_expiry","cancel_resume","triple_center","triple_tip","meteor_tip","plunge_tip","leg_slide","late_dash","late_fair","late_uair","late_dair","late_upper","mid_upper"};
    for(int k=0;k<24;++k){
      reset_limit(k==6 || k==7?4.8f:k==13?1.06f:k==14 || k==15?1.5f:k==17?1.73f:k>=18?5.5f:.74f);
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      if(k==2){a.p.x-=8.1f;b.p.x-=8.1f;}
      bool powered=k<=3 || k==5,full=false,cancel=false;
      if(powered){a.art_time=840;a.halo_target.x=100;}
      if(k==4 || k==5 || k==7 || k==15 || k==16 || (k>=19 && k<=21)){
        a.grounded=false;a.p.y=.96f;a.v.y=3;
        if(k>=15){b.grounded=false;b.p.y=1.2f;b.v.y=3;}
        else {a.p.y=.63f;a.v.y=2.2f;}
      }
      if(k==18)a.v.x=p.run;
      for(int t=0;t<(k==11?1270:k==12?410:190);++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<13){
          c.special=!t || (k==9 && t==12) || (k==12 && t==97);
          if(c.special){c.x=k==1 || k==8 || k==9;c.y=k==2 || k==10?1:k==3 || k==11 || k==12?-1:0;}
          if(k==12 && t==58)c.shield=true;
        }else if(t==(k==17 || k==13 || k==14 || k>=22?4:0)){
          c.heavy=k==13 || k==14 || k>=22;c.attack=!c.heavy;
          c.x=k==13 || k==14 || k==15 || k==18 || k==19;
          c.y=k==16 || k==17 || k==21?-1:k==20 || k>=22?1:0;
        }
        if(k>=18 && !a.hits && a.action!=Action::Neutral && a.frame>=a.move.start+(k==23?3:7)){
          b.p=a.p+glm::vec2(.75f,0);b.v=a.v;
        }
        state.step(in);full|=a.art_time>0;
        if(k<3 && t<90){
          state.camera={(a.p.x+b.p.x)*.5f,1.61f+(a.p.y+b.p.y)*.5f};
          state.view_width=std::max({7.2f,std::abs(a.p.x-b.p.x)+3.5f,(std::abs(a.p.y-b.p.y)+4.8f)*1.5f});
          if(!capture(names[k],t,c,false))return 2;
        }
        if(t==85)cancel=a.action!=Action::Special && a.halo_target.x>10;
      }
      float expected[]={19,24,13,1,6.4f,15.2f,6,4.8f,4,7,7,0,0,18,19,14,15,7,8,11,8,8,8,12};
      int hits[]={7,5,2,1,1,7,1,1,1,2,2,0,0,3,3,1,1,1,1,1,1,1,1,1};
      bool ok=a.hits==hits[k] && std::abs(b.percent-expected[k])<.025f;
      if(powered)ok&=!a.art_time && a.halo_target.x<100;
      if(k==11)ok&=full && !a.art_time && !a.halo_target.x;
      if(k==12)ok&=cancel && full;
      result(ok,names[k]);
    }
  }
  if(p.id=="f60" || p.id=="f60e"){
    const bool ken=p.id=="f60e";
    auto reset_duel=[&](float distance,bool air=false){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      a.p={0,air?.76f:0};a.grounded=!air;a.v.y=air?2.5f:0.f;a.facing=1;
      b.p={distance,0};b.facing=-1;
    };
    auto score=[&](std::string name,float expected,bool condition=true){
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      printf("duel %s got %.3f expected %.3f hits %d command %d power %d extra %d\n",name.c_str(),b.percent,expected,a.hits,a.command,a.power,condition);
      result(condition && std::abs(b.percent-expected)<.024f,name);
    };
    for(int type=0;type<3;type++)for(int cmd=0;cmd<2;cmd++)for(int strength=0;strength<3;strength++)
      for(int air=0;air<=(type>0);air++)for(int rear=0;rear<=(type==1);rear++){
        reset_duel(type==0?2.31f:.76f,air);
        auto& a=state.fighters[0];auto& b=state.fighters[1];
        const char* moves[]={"236","214","623"};
        for(int j=0;j<100;j++){
          std::array<Input,8> in{};auto& c=in[0];
          if(j<3 && cmd){int digit=moves[type][j]-'0';c.x=(digit-1)%3-1;c.y=(digit-1)/3-1;}
          if(j==2 && !cmd){c.x=type==1;c.y=type==2;}
          if(j>=2 && j<3+strength*3){if(cmd)c.attack=true;else c.special=true;}
          if(rear && j==5)b.p.x=-.77f;
          state.step(in);
        }
        float expected=type==0?(9+.5f*strength)*(cmd?1.2f:1):type==1?
          ((rear?10+1.5f*strength:11+strength)-air)*(cmd?1.16f:1):(13+strength-air)*(cmd?1.2f:1);
        if(ken)expected=type==0?(4.5f+.5f*strength)*(cmd?1.25f:1):type==1?
          (air?9.f:12.f)*(cmd?1.16f:1):(!strength?13.f:strength==1?14.f:16.7f)*(cmd?1.2f:1);
        int hit_count=ken?(type==0?1:type==1?4:strength+1):1;
        score(std::string(type==0?"wave":type==1?"spin":"rise")+(cmd?"_command":"_standard")+
          (air?"_air":"_ground")+(rear?"_rear":"_front")+std::to_string(strength),expected,
          a.command==(cmd?type+1:0) && a.power==strength && a.hits==hit_count);
      }
    for(int mirror:{-1,1})for(int button=0;button<3;++button){
      reset_duel(mirror*2.3f);
      for(int j=0;j<68;++j){
        std::array<Input,8> in{};auto& c=in[0];
        c.y=j<=1?-1:0;c.x=j==1 || j==2?mirror:0;
        if(j==2){c.attack=button==0;c.special=button==1;c.taunt=button==2?1:0;}
        state.step(in);
      }
      score("facing_"+std::to_string(mirror)+"_button_"+std::to_string(button),ken?5.625f:10.8f,state.fighters[0].command==1);
    }
    if(ken){
      for(int mode=0;mode<5;++mode){
        reset_duel(mode==0?.8f:1.61f);
        auto& a=state.fighters[0];auto& b=state.fighters[1];
        a.meter=100;
        bool pulled=false;
        for(int j=0;j<230;++j){
          std::array<Input,8> in{};auto& c=in[0];
          c.signature=!j;
          if(mode==4 && j==2)b.p.x=-1.61f;
          if(mode>=2 && j && j<=24 && j%2==0){
            c.attack=mode==2 || (mode==4 && j%4==0);c.special=!c.attack;
          }
          state.step(in);
          if(a.hits && std::abs(b.p.x-a.p.x)<.65f)pulled=true;
        }
        const char* names[]={"shippu_close","column_plain","column_attack","column_special","column_rear_mixed"};
        score(names[mode],mode==0?46.3f:mode==1?28.6f:38.9f,a.hits==(mode==0?12:mode==1?14:21) && (!mode || pulled));
      }
      for(int k=0;k<2;++k)for(int held=0;held<2;++held)for(int dir:{-1,1}){
        reset_duel(.95f*dir);
        auto& a=state.fighters[0];
        std::string motion=k?"41236":"632";
        for(int j=0;j<85;++j){
          std::array<Input,8> in{};auto& c=in[0];
          if(j<int(motion.size())){
            int digit=motion[j]-'0';c.x=dir*((digit-1)%3-1);c.y=(digit-1)/3-1;
          }
          c.attack=j==int(motion.size())-1 || (held && j>=int(motion.size()) && j<18);
          state.step(in);
        }
        score(std::string(k?"oosoto":"nata")+(held?"_inazuma":"_tap")+std::to_string(dir),
           k?12:held?17:10,a.command==(k?4:5) && a.strong_input==bool(held) && a.hits==(k?1:2));
      }
      for(int k=0;k<5;k++){
        reset_duel(k==4?1.61f:1.13f,k>0 && k<4);
        auto& a=state.fighters[0];auto& b=state.fighters[1];
        if(k==4)a.meter=100;
        if(k==2)b.p.x=3.7f;
        for(int j=0;j<165;++j){
          std::array<Input,8> in{};auto& c=in[0];
          if(!k && j<7){c.attack=true;c.x=1;}
          if(k>0 && k<4 && !j){c.attack=true;c.y=k==3;}
          if(k==2 && a.action==Action::Air && a.frame>=a.move.start+4 && !a.hits)b.p.x=1.11f;
          if(k==4 && !j)c.signature=true;
          state.step(in);
        }
        const char* names[]={"held_fist","knee_outer","late_outer_knee","front_kick","shinryuken"};
        float vals[]={10,6.5f,4,6.5f,28.6f};
        score(names[k],vals[k],a.hits==(k==4?14:1));
      }
    }
    const char* trials[]={"held_close","held_far","tap_far","held_side","held_up","held_low","held_low_foot","heavy_foot","forward_far","back_foot","down_air","down_outer","focus_mid","focus_max","focus_absorb","focus_break","focus_dash","wave_final","fallback","duel_facing","heel_extra","jab_cancel","late_dash","late_knee","late_forward","late_outer","late_upper","late_rise","late_command_rise","wave_edge","wave_falling"};
    const float values[]={12,10,6.8f,9,12,7,5.5f,17.5f,9,13,15,11,10,17,12,0,0,23.5f,15,0,8,10.5f,8,4.5f,13,8,13.5f,7,8.4f,19,21};
    for(int k=0;k<31;k++){
      if(ken && (k==17 || k==18 || k>=27))continue;
      bool outer=k==1 || k==2 || (k>=6 && k<=9) || k==11 || k==25;
      bool late=k>=22 && k<=28;
      reset_duel(late?3.6f:k==17 || k>=29?3.1f:k==19?-1.16f:k==9?-1.06f:outer?1.06f:.72f,
        (k>=8 && k<=11) || (k>=23 && k<=25));
      if(k==20){auto copy=state.fighters[1];copy.team=2;copy.p={1.49f,0};state.fighters.push_back(copy);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];
      if(k==10 || k==11){b.grounded=false;b.p.y=1.02f;b.v.y=2.2f;}
      if(k==17 || k==18 || k>=29)a.meter=100;
      if(k==22)a.v.x=p.run;
      int edge=0,center=0,blast=0;
      bool absorbed=false,broken=false,dashed=false,turned=false,cancelled=false;
      for(int j=0;j<160;++j){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<7 && (j==0 || (j<7 && k!=2))){c.attack=true;c.x=k==2 || k==3;c.y=k==4?1:k>=5?-1:0;}
        if(k>=7 && k<=11 && !j){c.heavy=k==7;c.attack=k!=7;c.x=k<9?1:k==9?-1:0;c.y=k>=10?-1:0;}
        if(k>=12 && k<=16){
          c.special=j<(k==12?36:k==13?68:k==14?13:38);c.y=!j?-1:0;
          if(k==14 || k==15){
            if(j==4 || (k==15 && j==10)){
              PlatformFight::Object o{};o.owner=1;o.life=2;o.impact={4,5,7,55};o.p=a.p+glm::vec2(0,1);state.objects.push_back(o);
            }
          }
          if(k==16)c.x=j==18 || j==21;
        }
        if(k==17 || k==18 || k>=29)c.signature=!j;
        if(k==18){if(j==2)b.p.x=2.6f;if(j==14)b.p.x=.71f;}
        if((k==29 && a.hits<10) || (k==30 && !a.hits)){b.grounded=false;b.p.y=.92f;b.v.y=.4f;}
        if(k==19 && j<15)c.x=1;
        if(k==20){c.grab=j==2;c.y=j==20;}
        if(k==21){c.attack=!j;c.special=j==10;}
        if(late){
          if(k==28 && j<3){c.x=j!=1;c.y=j==0?0:-1;c.attack=j==2;}
          else if(!j){c.x=k==22 || k==24 || k==25;c.y=k>=26;c.attack=k<26;c.heavy=k==26;c.special=k==27;}
          if(a.action!=Action::Neutral && a.frame>=a.move.start+4 && !a.hits)
            b.p.x=a.p.x+(outer?1.08f:.71f);
        }
        float before=b.percent;
        state.step(in);
        if(k==17 || k>=29){
          float delta=b.percent-before;
          edge+=std::abs(delta-1)<.01f;center+=std::abs(delta-1.5f)<.01f;blast+=std::abs(delta-10)<.01f;
        }
        absorbed|=a.focus_hits && a.action==Action::Special && a.percent==4;
        broken|=a.percent==8 && a.stun>0;dashed|=j==21 && a.action==Action::Neutral && a.v.x>6;
        turned|=a.facing<0;cancelled|=j<=13 && a.action==Action::Special;
      }
      bool pass=k==14?absorbed:k==15?broken:k==16?dashed:k==19?turned:k==20?state.fighters[2].percent==15:k==21?cancelled:true;
      if(k==17 || k>=29){
        printf("wave sequence %d edge=%d center=%d blast=%d\n",k,edge,center,blast);
        pass&=blast==1 && edge+center==9 && edge==(k==29?9:k==30?5:0);
      }
      float points=values[k];
      if(ken){
        if(k==1)points=16;
        if(k==3)points=5;
        if(k==7)points=16;
        if(k==21)points=6;
        if(k==23)points=6.5f;
        if(k==24)points=12;
      }
      score(trials[k],points,pass);
    }
  }
  if(p.id=="f59"){
    for(int k=0;k<4;k++){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.p={k==0?2.07f:k==2?.8f:7.f,0};b.facing=-1;
      bool reversed=false,high=false,exposed=false,kicked=false,triggered=false;
      for(int j=0;j<165;++j){
        std::array<Input,8> in{};
        in[0].special=!j;
        if(k==0)in[1].attack=j==11;
        if(k==1){
          if(j>=12 && j<=28 && j%4==0)in[0].special=true;
          for(const auto& o:state.objects)if(o.kind==PlatformFight::Object::Kind::TrickCan && o.pressure>=5 && !a.hits){
            b.p=o.p+glm::vec2(.18f,-.52f);b.grounded=false;b.v=o.v;
          }
        }
        if(k==2){if(!j)in[0].y=1;in[1].attack=j==7;}
        if(k==3){
          if(j==39 || j==58){in[0].special=true;in[0].x=1;}
          if(j==54)in[0].special=true;
        }
        state.step(in);
        for(const auto& o:state.objects){
          if(o.kind==PlatformFight::Object::Kind::TrickCan){
            reversed|=o.owner==1 && o.v.x<0;
            kicked|=o.pressure==1 && j>=54 && j<58;
          }
          if(o.kind==PlatformFight::Object::Kind::Clay)triggered|=o.pulse_tick>=0 && j>=58;
        }
        high|=std::abs(b.percent-4.4f)<.01f;
        exposed|=a.recovered && a.percent>0 && !a.grounded;
      }
      const char* trials[]={"can_return","can_peak","lift_vulnerable","dual_followup"};
      printf("trial %s rider %.2f target %.2f reversed=%d peak=%d exposed=%d kicked=%d clay=%d\n",trials[k],a.percent,b.percent,reversed,high,exposed,kicked,triggered);
      result(k==0?reversed && std::abs(a.percent-12.32f)<.01f:k==1?high:k==2?exposed:kicked && triggered,trials[k]);
    }
    const char* names[]={"dash_late","wheel_late","fair_beak","fair_late","bair_beak","woodpecker","clay_no_follow","helper_1","helper_2","helper_3","helper_4","helper_5","duck_cancel","side_sweep","collateral"};
    float values[]={7,5,10,7.5f,12.5f,7.2f+2,2,8,9,10,11,8.5f,0,16,5};
    for(int k=0;k<15;k++){
      state.start();state.screen=Screen::Match;state.countdown=0;
      if(k==14){auto copy=state.fighters[1];copy.team=2;copy.p={1.47f,0};state.fighters.push_back(copy);}
      auto& a=state.fighters[0];auto& b=state.fighters[1];a.p={0,0};a.facing=1;b.p={k==5 || k==14?.71f:k==6?1.37f:k==13?-.89f:3.8f,0};
      if(!k)a.v.x=p.run;
      if(k>=1 && k<=4){a.grounded=false;a.p.y=.85f;a.v.y=1.8f;}
      if(k>=7 && k<=11)a.guest_cycle=k-7;
      int taps=0,ends=0;bool aired=false;
      for(int j=0;j<116;++j){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<=4 && !j){c.attack=true;c.x=k==1?0:k==4?-1:1;}
        if(k<=4 && !a.hits && (a.action==Action::Dash || a.action==Action::Air) && a.frame>=a.move.start+((k==2 || k==4)?-1:4))
          b.p.x=a.p.x+(k==4?-1.12f:1.13f);
        if(k==5)c.attack=j==3 || (j>=32 && j<71);
        if(k>=6 && k<=12 && !j){c.special=true;c.x=k==6;c.y=k==6?0:k==12?1:-1;}
        if(k==12 && j==25)c.attack=true;
        if(k==13 && !j){c.heavy=true;c.y=-1;}
        if(k==14){c.grab=j==3;c.y=j==20?-1:0;}
        float last=b.percent;state.step(in);
        aired|=a.action==Action::Air;
        if(k==5 && a.variant==3){taps+=std::abs(b.percent-last-.4f)<.01f;ends+=std::abs(b.percent-last-3)<.01f;}
      }
      bool pass=std::abs(b.percent-values[k])<.02f;
      if(k==5)pass&=taps==8 && ends==1;
      if(k==12)pass&=aired;
      if(k==14)pass&=state.fighters[2].percent==4;
      printf("flock %s %.2f taps=%d last=%d extra=%.2f\n",names[k],b.percent,taps,ends,k==14?state.fighters[2].percent:0);
      result(pass,names[k]);
    }
  }
  if(p.id=="f58"){
    for(int k=0;k<5;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];f.p={0,0};b.p={5,0};
      bool left=false,fired=false;
      for(int t=0;t<145 && !fired;++t){
        std::array<Input,8> in{};
        if(!t && k>=3){in[0].special=true;in[0].y=1;}
        if(k<3 || (k==3 && left && t>=18) || (k==4 && left && !f.ejected && f.grounded)){
          PlatformFight::Object o{};o.owner=1;o.life=14;o.radius=.18f;o.impact={10,4,6,48};
          o.p=f.p+glm::vec2(0,k==1?1.2f:k==2?.81f:.48f);state.objects.push_back(o);fired=true;
        }
        state.step(in);left|=f.ejected;
      }
      const char* trial[]={"low_car","high_rider","overlap_car","ejected_rider","restored_car"};
      printf("body %s %.3f left=%d\n",trial[k],f.percent,left);
      result(fired && std::abs(f.percent-(k==1 || k==3?11.5f:8.8f))<.02f,trial[k]);
    }
    for(int k=0;k<8;++k){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];f.p={0,.88f};f.grounded=false;f.v.y=1.3f;b.p={4,0};f.facing=1;
      const char* trials[]={"nair_mid","nair_late","fair_mid_base","fair_mid_tip","fair_late_base","fair_late_tip","bair_late","uair_late"};
      const float expect[]={7,5,6.5f,8,4,5,8,6.5f};
      for(int t=0;t<40 && !f.hits;++t){
        std::array<Input,8> in{};
        if(!t){in[0].attack=true;in[0].x=k==6?-1:k>=2 && k<=5?1:0;in[0].y=k==7;}
        if(f.action==Action::Air && f.frame>=f.move.start+((k==0 || k==2 || k==3)?2:5))
          b.p.x=f.p.x+(k==6?-1.08f:k==3 || k==5?1.04f:.7f);
        state.step(in);
      }
      printf("window %s %.2f\n",trials[k],b.percent);
      result(f.hits==1 && std::abs(b.percent-expect[k])<.02f,trials[k]);
    }
    const char* labels[]={"late_orb","late_charged","full_kart","short_skid","full_skid","close_hammer","far_hammer","landing_fair","landing_drill","repeat_jab","fork_tip","fair_tip","bair_tip"};
    const float counts[]={7,14,8.8f,10,16.3f,15,10,2,2,0,8,11,14};
    for(int k=0;k<13;k++) {
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];f.p={0,0};b.p={4.8f,0};f.facing=1;b.facing=-1;
      if(k==1)b.p.x=5.55f;
      if(k==9)b.p.x=.71f;
      if(k>=10)b.p.x=k==12?-1.02f:1.02f;
      if(k==7 || k==8 || k>10){f.grounded=false;f.p.y=k>10?1.f:.67f;f.v.y=1.2f;}
      bool left=false,hammer=false,rapid=false;int taps=0,ends=0;
      for(int t=0;t<155;t++){
        std::array<Input,8> in{};auto& c=in[0];
        if(k<7 && (!t || (k==1 && t<65))){c.special=true;c.x=k>=2 && k<=4;c.y=k>=5;}
        if(k>=2 && k<=4 && !f.hits) {
          int tick=f.frame-f.move.start;
          if(k>=3 && f.action==Action::Special && tick>=(k==3?-1:23))c.x=-1;
          b.p.x=f.p.x+(k==3 || tick>=23?.78f:3.7f);
        }
        if((k==5 || k==6) && t==19){c.attack=true;b.grounded=false;b.p=f.p+glm::vec2(k==5?.63f:1.04f,0);b.v=f.v;}
        if(k==7 || k==8){
          c.attack=!t;c.x=k==7 && !t;c.y=k==8 && !t?-1:0;
          if(!f.grounded && f.v.y<0 && f.p.y<.105f)b.p.x=f.p.x-.79f;
        }
        if(k==9)c.attack=!t || (t>=30 && t<69);
        if(k>=10 && !t){c.attack=true;c.x=k==12?-1:1;}
        float prior=b.percent;
        state.step(in);
        if(k==9 && f.variant==3){float delta=b.percent-prior;taps+=std::abs(delta-.5f)<.01f;ends+=std::abs(delta-3)<.01f;}
        left|=f.ejected;hammer|=f.mallet>0;rapid|=f.action==Action::Jab && f.variant==3;
      }
      bool pass=k==9?rapid && f.hits==11 && taps==8 && ends==1 && b.percent==11:std::abs(b.percent-counts[k])<.024f;
      if(k==5 || k==6)pass&=left && hammer && !f.ejected && f.grounded;
      printf("buggy %s %.2f hits %d left %d hammer %d rapid %d\n",labels[k],b.percent,f.hits,left,hammer,rapid);
      result(pass,labels[k]);
    }
  }
  if(p.id=="f57") {
    auto reset_arts=[&](){
      state.start();state.screen=Screen::Match;state.countdown=0;
      auto& f=state.fighters[0];auto& b=state.fighters[1];
      f.p={0,0};b.p={.74f,0};f.facing=1;b.facing=-1;
    };
    auto choose=[](Input& c,int k){c.x=k==1?1:k==3?-1:0;c.y=k==0?1:k==2?-1:0;};
    const int active_ticks[]={360,480,360,600,480},rest_ticks[]={1080,960,960,840,960};
    const char* school[]={"jump","speed","shield","buster","smash"};
    for(int k=0;k<5;++k){
      reset_arts();auto& f=state.fighters[0];auto& b=state.fighters[1];
      int live=0,rest=0;bool blocked=false;
      for(int t=0;t<active_ticks[k]+rest_ticks[k]+18;++t){
        std::array<Input,8> in{};int j=t<active_ticks[k]+15?t:t-active_ticks[k]-15;
        if(!j)in[0].special=true;
        if(j>=1 && j<9)choose(in[0],k);
        state.step(in);
        live+=f.art==k;rest+=f.art!=k && f.cooldown[k]>0;
        if(j==11 && t>active_ticks[k])blocked=f.art==-1;
      }
      std::printf("Art %s duration %d recharge %d blocked %d\n",school[k],live,rest,blocked);
      result(blocked && live==active_ticks[k] && rest==rest_ticks[k] && !f.cooldown[k],std::string(school[k])+"_timer");
      reset_arts();auto& a=state.fighters[0];auto& foe=state.fighters[1];
      float peak=0,speed=0,force=0;
      for(int t=0;t<95;++t){
        std::array<Input,8> in{};
        if(!t) in[0].special=true;
        if(t>0 && t<10)choose(in[0],k);
        if(t>=30) {
          if(k==0)in[0].jump=true;
          if(k==1)in[0].x=1;
          if(k>=2)in[k==2?1:0].attack=t==31;
        }
        state.step(in);
        peak=std::max(peak,a.p.y);speed=std::max(speed,a.v.x);force=std::max(force,glm::length(foe.launch));
      }
      std::printf("Art %s peak %.2f speed %.2f force %.2f dealt %.2f taken %.2f\n",school[k],peak,speed,force,foe.percent,a.percent);
      result(k==0?peak>3.7f:k==1?speed>9:k==2?std::abs(a.percent-1.65f)<.02f:k==3?std::abs(foe.percent-2.8f)<.02f:
        std::abs(foe.percent-1.1f)<.02f && force>3.6f,std::string(school[k])+"_effect");
    }
    const char* labels[]={"rear_clean","rear_tip","rear_land","rear_land_tip","front_tip","heavy_vision","empty_vision","outer_tilt","outer_low","outer_neutral","outer_forward","late_back","outer_up","outer_down","outer_smash","outer_pivot","late_air_slash","late_jab","late_up_tilt","outer_dash","aerial_stab"};
    const float expected[]={16,14,15,13,9,19.5f,0,12,7.5f,7.5f,6.5f,8.5f,13.5f,18,17,39,10.5f,4.2f,9,11,17.5f};
    for(int k=0;k<21;++k) {
      reset_arts();auto& f=state.fighters[0];auto& b=state.fighters[1];
      if(k<=3)b.facing=1;
      if(k>=9 && k<=13 || k==20){f.grounded=false;f.p.y=.74f;f.v.y=2.2f;}
      if(k==17){f.chain=23;f.jab=2;}
      if(k==19)f.v.x=p.run;
      if(k==20){b.grounded=false;b.p.y=.68f;b.v.y=2.2f;}
      for(int t=0;t<155;++t){
        std::array<Input,8> in{};auto& c=in[0];
        if(t==0){
          c.special=k<7 || k==16;c.heavy=k==14 || k==15;c.attack=!c.heavy && !c.special;
          c.x=k<5 || k==7 || k==10 || k==14 || k==19?1:k==11?-1:0;
          c.y=k==5 || k==6 || k==8 || k==13 || k==15 || k==20?-1:k==12 || k==16 || k==18?1:0;
        }
        if(k==5 && t==2)in[1].heavy=true;
        if(k!=5 && k!=6 && k!=20 && !f.hits) {
          bool delay=(k==2 || k==3)?(f.frame<15 || f.p.y>.084f):k==11 || k==18?f.frame<f.move.start+3:
            k==16?f.frame<f.move.start+4:k==17?f.frame<f.move.start+1:false;
          float gap=k==0 || k==2 || k==16 || k==17?.71f:1.22f;
          b.p.x=f.p.x+(delay?4.f:k==11?-gap:gap);
        }
        if(k==16 && !f.hits){b.grounded=false;b.p.y=f.p.y+.22f;b.v.y=f.v.y;}
        state.step(in);
      }
      std::printf("Arts %s damage %.2f hits %d\n",labels[k],b.percent,f.hits);
      result(std::abs(b.percent-expected[k])<.02f,labels[k]);
    }
    state.rules.cpus=2;state.choices[2]=0;
    reset_arts();
    if(state.fighters.size()>=3) {
      auto& f=state.fighters[0];auto& b=state.fighters[1];auto& c=state.fighters[2];c.p={1.9f,0};f.meter=100;
      for(int t=0;t<178;++t){std::array<Input,8> in{};in[0].signature=t==1;state.step(in);}
      std::printf("Chain %.2f %.2f\n",b.percent,c.percent);
      result(f.hits==28 && b.percent==42 && c.percent==32,"two_opponents");
      reset_arts();
      auto& first=state.fighters[0];auto& distant=state.fighters[1];auto& nearest=state.fighters[2];
      distant.p={1.9f,0};nearest.p={.74f,0};first.meter=100;
      for(int t=0;t<178;++t){std::array<Input,8> in{};in[0].signature=t==1;state.step(in);}
      std::printf("Swapped %.2f %.2f\n",distant.percent,nearest.percent);
      result(first.hits==28 && distant.percent==32 && nearest.percent==42,"reversed_seats");
    }else result(false,"two_opponents");
    state.rules.cpus=1;
    for(int k=0;k<2;++k){
      reset_arts();auto& a=state.fighters[0];auto& b=state.fighters[1];
      b.p.x=1.10f;
      for(int t=0;t<67;++t){
        std::array<Input,8> in{};
        if(!t){in[0].y=-1;in[0].special=true;}
        if(t>1 && t<22)in[0].x=k;
        in[1].attack=t==7;state.step(in);
      }
      result(!a.percent && b.percent==9+k,k?"forward_vision_outer":"vision_outer");
    }
    reset_arts();
    for(int t=0;t<53;++t){
      std::array<Input,8> in{};
      in[0].special=t==0 || t==30;
      if(t>=1 && t<=8)choose(in[0],0);
      if(t>=31 && t<=38)choose(in[0],3);
      state.step(in);
    }
    result(state.fighters[0].art==3 && state.fighters[0].cooldown[0]>1000,"art_switch");
  }
  if (p.custom() && p.technique[3].reflect) {
    state.start(); state.screen=Screen::Match;state.countdown=0;
    auto& f=state.fighters[0];auto& b=state.fighters[1];
    f.p={-1.8f,0};b.p={1.8f,0}; f.facing=1;b.facing=-1;
    bool returned=false;
    for (int j=0;j<76;++j) {
      std::array<Input,8> in{};
      in[1].special=j==3;
      if (j==21) in[0].special=true,in[0].y=-1;
      state.step(in);
      for (const auto& o:state.objects) returned|=o.owner==0 && o.reflections>0;
      state.camera={0,1.73f}; state.view_width=7.1f;
      if (!capture("reflection",j,in[0],false)) return 2;
    }
    result(returned && f.percent==0 && (p.id=="f07"?std::abs(b.percent-5.6f)<.01f:b.percent==6),"reflection");
  }
  if(diagnostic){std::printf("State diagnostic failures=%d, no footage or CPU match.\n",failures);state.sound={};return failures?1:0;}
  // Complete one unmodified AI match at normal speed with stock, camera, HUD and result transition.
  state.start();game.ai=true;
  int shown=0;
  for (int j=0;j<18000 && state.screen!=Screen::Results;++j) {
    game.physics(1.f/60);
    if (state.screen==Screen::Match && !state.countdown && shown<228) {
      if (!capture("match",shown++,{},true)) return 2;
    }
    if (shown==228) state.sound={};
  }
  result(state.screen==Screen::Results && state.winner>=0 && shown>0,"cpu_results");
  std::printf("Match %s ticks=%d winner=%d losses=%zu failures=%d\n",p.id.c_str(),state.ticks,state.winner,state.losses.size(),failures);
  if (!shot("winner",false,false,false)) return 2;
  state.sound={};
  return failures?1:0;
}
