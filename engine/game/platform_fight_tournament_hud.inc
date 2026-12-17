namespace {
constexpr std::array<std::pair<std::string_view,std::string_view>,9> tournament_fighters{{
  {"c_ctho","CTHO"}, {"c_ladylimee","LADYLIMEE"}, {"c_teqy","TEQUILAA"},
  {"c_bonimonmon","BONIMONMON"}, {"c_pvstel_blu","SHU"}, {"c_keitoesque","KEITOESQUE"},
  {"c_cosmic_bee","COSMIC BEE"}, {"c_tiger_heart","TIGER HEART"}, {"c_orehagora","ORE"}
}};
constexpr auto tournament_art = "res://assets/games/smash_bros_ultimate/ui/tournament/";
constexpr auto tournament_font = "system_arial_bold";

static std::string_view tournament_name(std::string_view id) {
  for (const auto& [profile, name] : tournament_fighters) if (profile == id) return name;
  return {};
}

static void tournament_text(uint8_t* pixels, int width, int height, const std::string& label, int size,
                            float x, float y, float maximum, float anchor=0) {
  while (size > 10 && hud_named_text_w(tournament_font,size,label) > maximum) --size;
  const float left = std::floor(x - anchor*hud_named_text_w(tournament_font,size,label));
  hud_put_named_text(pixels,width,height,tournament_font,size,left,y,{1,1,1,1},label,2);
}

static void tournament_damage(UiCanvas& c, const State& s) {
  constexpr std::array<const char*,2> skin{"red","blue"};
  const std::array<glm::vec4,2> plate{{{13,343,306,75},{322,343,308,75}}};
  const std::array<glm::vec4,2> portrait{{{30,350,53,62},{331,350,63,62}}};
  for (size_t seat=0; seat<2; ++seat) {
    const auto& f=s.fighters[seat];
    const auto& profile=s.profiles[f.profile];
    Ui::picture(c,std::string(tournament_art)+skin[seat]+".png",plate[seat]);
    Ui::picture(c,std::string(tournament_art)+profile.id+"-"+skin[seat]+".png",portrait[seat]);
    const float x=seat==0 ? 90.f : 403.f;
    tournament_text(c.px,c.w,c.h,std::string(tournament_name(profile.id)),21,x,351,203);
    if (s.on("percent_hud"))
      tournament_text(c.px,c.w,c.h,std::to_string(int(f.percent))+"%",31,x,375,171);
    if (s.on("signature_meter") && f.stock && f.meter>0)
      Ui::bar(c,x+102,407,85,2,f.meter/100,mint);
    if (s.on("stock_hud"))
      tournament_text(c.px,c.w,c.h,"x"+std::to_string(f.stock),21,seat==0 ? 298.f : 612.f,382,44,1);
  }
}
}

bool tournament_hud(const State& s) {
  return s.fighters.size()==2 && !s.rules.teams &&
      std::all_of(s.fighters.begin(),s.fighters.end(),[&](const Fighter& fighter) {
        return fighter.profile>=0 && fighter.profile<int(s.profiles.size()) &&
            !tournament_name(s.profiles[fighter.profile].id).empty();
      });
}

void tournament_caption(uint8_t* pixels, int width, int height, const std::string& value) {
  std::string caption=value;
  std::transform(caption.begin(),caption.end(),caption.begin(),[](unsigned char ch) { return char(std::toupper(ch)); });
  tournament_text(pixels,width,height,caption,22,width*.5f,433,width-40.f,.5f);
}
