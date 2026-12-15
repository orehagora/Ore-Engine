int fx_seats(const State& s) { return std::min(int(s.fighters.size()),Feedback::seats); }
void fx_push(State& s,Fx kind,int seat,int source,FxFrom from,glm::vec2 at,glm::vec2 dir,float power,bool strong) {
  s.fx.events[s.fx.total++%Feedback::capacity]={s.ticks,seat,source,kind,from,at,dir,power,strong};
}
void fx_touch(State& s,int target,int owner,int direction) {
  if (target<0 || target>=fx_seats(s)) return;
  auto& m=s.fx.seat[target];
  m.touch_tick=s.ticks;
  m.touch_owner=owner;
  m.touch_dir=direction<0?-1:1;
  m.touch_from=owner<0?FxFrom::Hazard:s.fx.source;
}
void fx_guard(State& s,int target,int owner,int direction,bool parry) {
  if (!s.on("hit_flash") || target<0 || target>=fx_seats(s)) return;
  const auto& b=s.fighters[target];
  const auto& p=s.profiles[b.profile];
  const glm::vec2 at=b.p+glm::vec2(0,p.height*.5f);
  fx_push(s,parry?Fx::Parry:Fx::Shield,target,owner,owner<0?FxFrom::Hazard:s.fx.source,at,{direction<0?-1.f:1.f,0},parry?1.f:.8f,false);
  auto& m=s.fx.seat[target];
  if (parry) ++m.parries; else ++m.guards;
  if (owner>=0 && owner<fx_seats(s)) s.fx.seat[owner].connected=true;
}
void fx_tick(State& s) {
  auto& fx=s.fx;
  const bool flash=s.on("hit_flash"), smoke=s.on("dash_smoke");
  const bool sudden=s.sudden>=0 && s.sudden<2;
  const int n=fx_seats(s);
  std::array<bool,Feedback::seats> reset{};
  for (int i=0;i<n;++i) {
    auto& f=s.fighters[i];
    auto& m=fx.seat[i];
    reset[i]=!m.live || sudden || f.stock!=m.stock || !active(f);
    const float gain=f.percent-m.percent;
    const bool touched=m.touch_tick==s.ticks;
    if (flash && !reset[i] && gain>.001f) {
      int source=touched?m.touch_owner:f.held_by>=0?f.held_by:f.attacker;
      if (source==i || source>=int(s.fighters.size())) source=-1;
      const auto& p=s.profiles[f.profile];
      const float speed=glm::length(f.launch);
      const float side=source>=0?(s.fighters[source].p.x>=f.p.x?1.f:-1.f):float(-f.facing);
      const glm::vec2 dir=speed>.01f?f.launch/speed:glm::vec2(touched?float(m.touch_dir):-side,0);
      const bool strong=gain>=11 || speed>=12;
      const glm::vec2 at=f.p+glm::vec2(side*p.width*.45f,p.height*.55f);
      fx_push(s,Fx::Hit,i,source,touched?m.touch_from:FxFrom::Direct,at,dir,std::clamp(gain/12.f+speed/18.f,.3f,2.f),strong);
      ++m.hits_taken;
      m.flash_tick=s.ticks;
      m.flash_length=strong?9:6;
      if (source>=0 && source<n) { ++fx.seat[source].hits_landed; fx.seat[source].connected=true; }
    }
    m.percent=f.percent;
    m.stock=f.stock;
    m.live=true;
  }
  for (int i=0;i<n;++i) {
    auto& f=s.fighters[i];
    auto& m=fx.seat[i];
    const bool fresh=f.action!=m.action || f.variant!=m.variant || f.frame<m.frame;
    const bool ended=fresh?f.action==Action::Neutral && !f.stun && f.held_by<0 && f.damage_at!=s.ticks:f.frame>=m.end;
    if (flash && !reset[i] && fx_normal(m.action) && !m.connected && m.frame>=m.start && m.frame<m.end && ended) {
      const auto& p=s.profiles[f.profile];
      const float reach=std::clamp(f.move.reach>0?f.move.reach:p.width*.5f+.5f,.5f,2.4f);
      fx_push(s,Fx::Whiff,i,-1,FxFrom::Melee,f.p+glm::vec2(f.facing*reach*.8f,p.height*.5f),{float(f.facing),0},.5f,false);
      ++m.whiffs;
      m.connected=true;
    }
    if (fresh) m.connected=false;
    const int x=f.prev.walk && !f.dash_frames?0:f.prev.x<0?-1:f.prev.x>0?1:0;
    if (!reset[i] && x && x!=m.x && f.grounded && f.action==Action::Neutral && !f.stun && !f.shield && !f.hang && f.held_by<0) {
      if (smoke) {
        const auto& p=s.profiles[f.profile];
        fx_push(s,Fx::Dash,i,-1,FxFrom::None,f.p,{float(x),0},std::clamp(p.height/1.72f,.5f,1.4f),false);
        ++m.dashes;
      }
      fighter_cue(s,i,CueDash);
    }
    m.x=x;
    m.action=f.action;
    m.variant=f.variant;
    m.frame=f.frame;
    m.start=f.move.start;
    m.end=f.move.start+f.move.active;
  }
  fx.source=FxFrom::Melee;
}
