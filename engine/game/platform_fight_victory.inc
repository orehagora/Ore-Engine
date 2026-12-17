const Fighter* show_winner(const State& s) {
  if (s.screen!=Screen::Results || !s.results || s.winner<0 || s.rules.teams) return nullptr;
  for (const auto& fighter:s.fighters)
    if (fighter.team==s.winner && fighter.profile>=0 && fighter.profile<int(s.profiles.size()) &&
        !tournament_name(s.profiles[fighter.profile].id).empty()) return &fighter;
  return nullptr;
}

int victory_tick(const State& s) {
  return s.results>victory_duration ? victory_clock_origin-s.results : std::max(0,54-s.results);
}

struct Celebration {
  std::string_view id;
  const char* reaction;
  const char* movement;
  const char* finish;
  float travel;
  float bob;
};

constexpr std::array<Celebration,9> celebrations{{
  {"c_ctho","win","walk","taunt_up",22,0},
  {"c_ladylimee","taunt_down","walk","win",-20,0},
  {"c_teqy","taunt_side","run","taunt_forward",23,4},
  {"c_bonimonmon","taunt_side","walk","win",-19,2},
  {"c_pvstel_blu","taunt_down","walk","taunt_up",17,5},
  {"c_keitoesque","taunt_up","walk","taunt_forward",-23,3},
  {"c_cosmic_bee","win","fall","taunt_side",25,18},
  {"c_tiger_heart","win","run","taunt_up",-16,2},
  {"c_orehagora","taunt_up","walk","win",22,8}
}};

float victory_scale(const Profile& profile) {
  return std::min(176.f/std::max(.9f,profile.height),98.f/std::max(.6f,profile.width));
}

void victory_actor(const State& s,const Fighter& winner) {
  const auto& profile=s.profiles[winner.profile];
  const auto style=std::find_if(celebrations.begin(),celebrations.end(),
                                [&](const auto& motion){return motion.id==profile.id;});
  if (style==celebrations.end()) return;
  const int tick=s.reduce_motion?0:victory_tick(s);
  const bool crossing=tick>=120 && tick<254;
  const bool finishing=tick>=254;
  const float stride=glm::smoothstep(0.f,1.f,std::clamp((tick-120)/134.f,0.f,1.f));
  const float looping=finishing?std::sin(float(tick-254)*.0314f):0.f;
  const float sway=(crossing?std::sin(stride*glm::pi<float>()):0.f)*style->bob;
  const float scale=victory_scale(profile);
  Fighter actor{};
  actor.profile=winner.profile;
  actor.ko=winner.ko;
  actor.p={(2.f+style->travel*(stride-(finishing?.45f*(1.f-looping)*.5f:0.f)))/scale,(-41.f+sway)/scale};
  const float turn=-33.f + (crossing ? std::copysign(30.f,style->travel)*std::sin(stride*glm::pi<float>()) : 0.f);
  const char* requested=crossing?style->movement:finishing?style->finish:style->reaction;
  const auto dir=profile.preview_dir.empty()?asset_root+"fighters/":profile.preview_dir;
  const auto& clips=motion(dir+profile.id+"_actions.json");
  auto clip=clips.find(requested);
  if (clip==clips.end()) clip=clips.find("win");
  if (clip==clips.end()) return;
  const int duration=std::max(1,clip->second.frames);
  const int time=crossing ? (tick-120)%duration : finishing ? int((.5f+.5f*looping)*(duration-1)) :
      std::min(duration-1,int(tick*(duration-1)/108.f));
  actor_draw(s,actor,true,clip->first,time,turn);
}
