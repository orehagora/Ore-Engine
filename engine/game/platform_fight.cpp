#include "platform_fight.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <functional>
#include <limits>
#include <string>
#include <tuple>
#include <numbers>
#include "world.h"

namespace PlatformFight {
namespace {
constexpr float dt = 1.0f / 60, gravity = 23.5f;
float sign(float x) { return x < 0 ? -1.f : 1.f; }
float approach(float start, float target, float amount) {
  return start + std::clamp(target - start, -amount, amount);
}
void cue(State& s, const char* name) { if (s.sound) s.sound(name); }
float floor_at(const Surface& floor, float x) {
  return glm::mix(floor.y, floor.end_y, std::clamp((x - floor.left) / (floor.right - floor.left), 0.f, 1.f));
}
bool over(const Surface& floor, float x) { return floor.left <= x && x <= floor.right; }
float ground_at(const Arena& a, float x) {
  for (const auto& floor : a.ground) if (over(floor, x)) return floor_at(floor, x);
  return -1000.f;
}
bool active(const Fighter& f) { return f.stock > 0 && f.revival == 0; }
bool enemy(const Fighter& a, const Fighter& b) { return a.team != b.team && active(b); }
#include "platform_fight_audio.inc"
void clear_move(Fighter& f) { f.f49.fromAir=false;f.f49.rushTarget=-1;f.f49.angle=0;f.f49.reversed=f.f49.early=f.f49.uppercut=f.f49.counter=false; f.action = Action::Neutral; f.frame = f.charge = 0; f.touched = 0; }
void begin(Fighter& f, Action action, Move move, int variant = 0) {
  clear_move(f);
  f.action = action;
  f.move = move;
  f.variant = variant;
}
uint32_t random(State& s) {
  s.seed ^= s.seed << 13;
  s.seed ^= s.seed >> 17;
  return s.seed ^= s.seed << 5;
}
constexpr Move light{4, 3, 21, 0, {3,3,5,18}};
constexpr Move tilt{8, 4, 28, 0, {7,5,9,34}};
constexpr Move dash{8, 7, 36, 0, {8,6,9,33}};
constexpr Move heavy{17, 5, 47, 0, {15,8,14,30}};
constexpr Move air{6, 8, 36, 0, {7,5,8,37}};
constexpr Move directional_air{10, 5, 42, 0, {9,6,10,32}};
constexpr Move grab{7, 3, 34, 0, {}};
constexpr Move signature{24, 8, 62, 0, {21,11,17,38}};
constexpr Move dodge{3, 14, 25, 0, {}};
constexpr Move ledge_attack{21, 3, 52, 1.4, {7,6,8,32}};
Impact impact(const Json& v) { return {v.at(0),v.at(1),v.at(2),v.at(3)}; }
Surface surface(const Json& v) { return {v[0],v[1],v[2],v.size() > 3 ? v[3].get<float>() : v[2].get<float>()}; }

void spawn(State& s, int i, bool revive, bool tie = false) {
  auto& f = s.fighters[i];
  const auto& a = s.arenas[s.arena];
  const auto& p = s.profiles[f.profile];
  const float side = a.ground.back().right;
  const float x = (i % 2 ? 1.f : -1.f) * side * (tie ? 0.23f : 0.22f * (i / 2 + 1));
  const Fighter old = f;
  f = {};
  if(p.fortune&&revive)f.kei.rng=old.kei.rng;
  if(p.id=="f71" && revive)f.rebellion=20;
  f.selection=old.selection;
  f.stock = old.stock;f.f26.oil=old.f26.oil;f.f26.liquid=old.f26.liquid;f.f26.previous=old.f26.previous;
  f.f30.gas=old.f30.gas;f.f30.bikeLife=old.f30.bikeLife;f.f30.bikeAt=old.f30.bikeAt;f.f30.bikeWait=old.f30.bikeWait;f.f30.bikeHP=old.f30.bikeHP;
  f.level = old.level;
  f.profile = old.profile;
  f.team = old.team;
  f.ko = old.ko;
  f.falls = old.falls;
  f.parries = old.parries;
  f.dealt = old.dealt;f.hits=old.hits;
  f.returns = old.returns;
  f.hazard_hit = old.hazard_hit;
  f.facing = x < 0 ? 1 : -1;
  f.p = {x, ground_at(a, x) + (revive ? 4.6f : 0.f)};
  f.grounded = !revive;
  if(p.id=="f77"){
    f.bench.table={x-f.facing*1.23f,ground_at(a,x)};
    if(revive){f.bench.stock=old.bench.stock;f.bench.cycle=old.bench.cycle;}
  }
  if(p.id=="f64")f.uses[0]=100;
  f.air_jumps = p.jumps;
  f.stand = revive ? 300 : 0;
  f.protection = revive ? 300 : (tie ? 120 : 0);
  f.percent = tie ? 300.f : 0.f;
  if (revive) cue(s, "revive");
}
void release_grab(State& s, int i) {
  auto& f = s.fighters[i];
  if (f.caught >= 0) s.fighters[f.caught].held_by = -1;
  if (f.held_by >= 0) s.fighters[f.held_by].caught = -1;
  f.caught = f.held_by = -1;
}
bool flutter_armor(const Profile& profile,const Fighter& b,float damage,Action meaning){
  return profile.flutter && b.flutter_left>0 && !b.grounded && damage>0 && damage<10 &&
         meaning!=Action::Throw && meaning!=Action::Grab && meaning!=Action::Signature;
}
void ore_drop(State& s,int i,int kind);
#include "platform_fight_feedback.inc"
float orbsize(int t){return std::clamp(1.f-(t-7)*.005f,.5f,1.f);}
float aura(const State& s,const Fighter& f){
  float m=f.percent<65?.66f+.34f*f.percent/65:1+.67f*std::min(125.f,f.percent-65)/125;
  int rivals=0;for(auto& b:s.fighters)if(f.team!=b.team)rivals=std::max(rivals,b.stock);
  float stocks[]={1.4f,1.2f,1,.915f,.83f};
  return std::clamp(m*stocks[std::clamp(f.stock-rivals,-2,2)+2],.6f,1.8f);
}
int launch_stun(float speed) { return int(7 + std::min(speed, 40.f) * 1.05f); }
constexpr float launcher_growth = 6;
float launch_speed_of(const Impact& data, float percent, float weight) {
  const float late = data.growth >= launcher_growth ? std::max(0.f, percent - 60) / 90 : 0.f;
  return std::max(0.f, (data.base + data.growth * (1 + late * late) * percent / 100) * 100 / weight);
}
float finisher_floor(float prehit) {
  const float late = std::max(0.f, prehit - 60) / 90;
  return 52 * late * late;
}
bool hit(State& s, int owner, int target, Impact data, int direction, Action meaning = Action::Neutral, bool graded = false, float contact_low = -999.f) {
  auto& b = s.fighters[target];
  if(meaning==Action::Grab&&s.profiles[b.profile].id=="f42"&&b.action==Action::Special&&b.variant==2&&b.frame<25)return false;
  if (!active(b) || b.stand || b.held_by >= 0) return false;
  if(s.profiles[b.profile].companion()&&b.action==Action::Signature&&grove_guard(b.frame,b.pvs.wake_delay))return false;
  fx_touch(s,target,owner,direction);
  const bool canGain=owner>=0 && meaning!=Action::Grab && meaning!=Action::Throw;
  const bool sourceBox=owner>=0 && s.profiles[s.fighters[owner].profile].id=="f49";
  const bool targetBox=s.profiles[b.profile].id=="f49";
  if(b.protection){
    if(!canGain || !(targetBox||sourceBox))return false;
    if(targetBox && b.action==Action::Special && b.variant==3 && b.frame==5){}
    else{
      if(targetBox)b.f49.power=std::min(100.f,b.f49.power+data.damage);
      if(sourceBox)s.fighters[owner].f49.power=std::min(100.f,s.fighters[owner].f49.power+data.damage*.3f);
      return true;
    }
  }
  if(!b.f79.flash&&s.profiles[b.profile].id=="f80"&&b.action==Action::Dodge&&owner>=0&&meaning!=Action::Signature&&meaning!=Action::Grab&&b.frame>=2&&b.frame<=(b.variant==2?7:b.variant>=3?5:6)){
    b.percent+=data.damage*.5f;auto& a=s.fighters[owner];a.dealt+=data.damage*.5f;++a.hits;a.f79.timeSlow=36;
    b.f79.flash=20;b.protection=15;b.launch={};if(!b.grounded)b.v={0,-5};cue(s,"parry");return true;
  }
  if(b.protection)return false;
  if(s.profiles[b.profile].id=="f82"&&owner>=0&&meaning!=Action::Grab&&meaning!=Action::Throw&&meaning!=Action::Neutral&&meaning!=Action::Signature&&b.action==Action::Special&&b.variant==3&&!b.f82.riposte&&b.frame>=8&&b.frame<=25&&(s.fighters[owner].p.x-b.p.x)*b.facing>=0){
    auto& src=s.fighters[owner];src.stun=27;clear_move(src);src.v={};src.launch={};
    begin(b,Action::Special,{25,5,49,2.3f,{std::clamp(data.damage*1.5f,9.f,50.f),9,12,58}},3);
    b.f82.riposte=true;b.protection=30;s.freeze=5;cue(s,"parry");return true;
  }
  if(b.protection)return false;
  if(owner>=0 && s.fighters[owner].sky.wing && meaning!=Action::Signature)data.damage*=1.3f;
  if(s.profiles[b.profile].id=="f78" && b.action==Action::Special && b.variant==3 && b.frame>=4 && b.frame<16 &&
    owner>=0 && meaning!=Action::Grab && meaning!=Action::Throw && meaning!=Action::Signature &&
    (s.fighters[owner].p.x-b.p.x)*b.facing>=-.1f){
    if(data.damage>25){b.stun=41;clear_move(b);cue(s,"hit_heavy");return true;}
    b.sky.guard=std::max(b.sky.guard,data.damage);b.frame=15;cue(s,"parry");return true;
  }
  if(s.profiles[b.profile].id=="f75" && b.action==Action::Special && b.variant==3 && b.frame>=13 && b.frame<43 &&
     data.damage<30 && meaning!=Action::Throw && meaning!=Action::Signature && meaning!=Action::Grab){
    if(s.on("percent"))b.percent+=data.damage;
    return true;
  }
  if(s.profiles[b.profile].id=="f73" && b.wing_ticks && b.action==Action::Special && b.variant==1 &&
     meaning!=Action::Throw && meaning!=Action::Grab && meaning!=Action::Signature)return false;
  if(b.iron){
    if(owner>=0 && s.profiles[s.fighters[owner].profile].id=="f72" && s.fighters[owner].spell==10 && meaning==Action::Special)b.banished=true;
    else return false;
  }
  if(s.profiles[b.profile].tiger&&!b.shield&&meaning!=Action::Throw&&meaning!=Action::Grab&&data.damage>0){
    auto& c=b.tiger;
    int plate=tiger_plate(b);
    if(c.weak){
      c.crack=180;data.damage=std::round(data.damage*12.5f)*.1f;data.growth*=1.15f;cue(s,"shield_break");
    }else if(plate){
      if(b.action!=Action::Signature)c.strain=std::min(36.f,c.strain+data.damage);
      if(c.strain>=36)c.crack=180;
      else if(data.damage<=plate){
        if(s.on("percent"))b.percent+=data.damage;
        if(owner>=0){s.fighters[owner].dealt+=data.damage;++s.fighters[owner].hits;}
        s.freeze=4;cue(s,"parry");return true;
      }
    }
  }
  if(b.oomph)data.damage*=1.2f;
  if(b.haste)data.growth*=1.1f;
  if(owner>=0 && s.profiles[s.fighters[owner].profile].id=="f72" && data.damage>0 && meaning!=Action::Signature &&
     (meaning!=Action::Neutral && meaning!=Action::Special || (meaning==Action::Special && s.fighters[owner].variant==3 && s.fighters[owner].spell>=4 && s.fighters[owner].spell<=6))){
    auto& a=s.fighters[owner];
    if(a.oomph){data.damage*=1.6f;data.base*=1.1f;}
    if(a.psyche){data.damage*=1.2f;data.base*=1.2f;a.psyche=0;}
    if(meaning!=Action::Special && !b.shield)a.mp=std::min(100.f,a.mp+data.damage*.8f);
  }
  if (meaning == Action::Grab && owner >= 0) {
    release_grab(s, target);
    b.held_by = owner;
    s.fighters[owner].caught = target;
    if(s.profiles[b.profile].id=="c_orehagora")ore_drop(s,target,1);
    b.shield = false;
    b.v = b.launch = {};
    cue(s, "grab");
    return true;
  }
  if(s.profiles[b.profile].id=="f39"&&b.action==Action::Special&&meaning!=Action::Throw){
    bool block=b.variant==2&&((b.frame>=22&&b.frame<=34)||(b.frame>=69&&b.frame<=76))||
      (b.variant==3&&b.grounded&&b.f39.released&&b.frame<=31&&data.damage<=14);
    if(block){b.percent+=data.damage;if(owner>=0){s.fighters[owner].dealt+=data.damage;s.fighters[owner].hits++;}return true;}
  }
  if(owner>=0&&s.profiles[s.fighters[owner].profile].id=="f41"){
    float m=aura(s,s.fighters[owner]);data.damage*=m;data.base*=m;data.growth*=m;
  }
  if(owner>=0&&s.profiles[b.profile].id=="f41"&&b.action==Action::Special&&b.variant==3&&!b.f41.counter&&b.frame>=5&&b.frame<=24&&meaning!=Action::Throw&&meaning!=Action::Signature){
    b.f41.counter=owner+1;b.frame=0;b.move={8,3,47,1.63f,{12.5f,9,13,38}};b.protection=17;
    b.v=b.launch={};b.touched=0;s.freeze=4;return true;
  }
  if(owner>=0 && s.fighters[owner].f47.breathing && meaning!=Action::Signature)data.damage*=1.20f+.05f*s.fighters[owner].f47.freshness;
  if(b.f47.breathing)data.damage*=.9f;
  const bool boxer=s.profiles[b.profile].id=="f49";
  const bool ko=owner>=0 && s.fighters[owner].f49.uppercut && s.fighters[owner].move.impact.damage==35;
  if(ko)b.shield=false;
  if(!ko && boxer && meaning!=Action::Throw && owner>=0 && b.action==Action::Special && b.variant==3 && !b.f49.counter && b.frame>=5 && b.frame<=27){
    b.f49.counter=true;b.protection=18;b.facing=s.fighters[owner].p.x<b.p.x?-1:1;
    b.move={16,6,49,1.55f,{std::clamp(1.5f*data.damage,10.f,42.f),8,11,55}};
    b.frame=0;b.v.x=0;return true;
  }
  if (!ko &&meaning != Action::Throw && !b.shield && s.on("parry") && b.shield_release <= 3) {
    ++b.parries;
    b.parry_pose = 12;
    b.shield_release = 100;
    if (graded && owner >= 0) s.fighters[owner].stun += 3;
    s.freeze = std::max(s.freeze, 2);
    cue(s, "parry");
    fx_guard(s,target,owner,direction,true);
    return true;
  }
  if(b.shield && canGain){
    if(targetBox)b.f49.power=std::min(100.f,b.f49.power+data.damage);
    if(sourceBox)s.fighters[owner].f49.power=std::min(100.f,s.fighters[owner].f49.power+data.damage*.3f);
  }
  if(owner>=0 && s.profiles[s.fighters[owner].profile].id=="f69" && meaning!=Action::Signature && data.damage>0){
    auto& cat=s.fighters[owner];
    bool special=cat.action==Action::Special;
    if(cat.revenge_ticks && !(special && (cat.variant==3 || (cat.variant==1 && cat.option==3)))){
      data.damage*=1+(cat.revenge-1)*(b.shield?.2f:1.f);
      if(!(cat.action==Action::Jab && cat.variant<2) && !(special && cat.variant==2 && data.damage<=5*cat.revenge)){
        cat.revenge=1;cat.revenge_ticks=0;
      }
    }
  }
  if(owner>=0&&s.profiles[s.fighters[owner].profile].id=="f81"){
    auto& a=s.fighters[owner];
    if(a.f81.rage&&!(a.action==Action::Special&&a.variant==3&&a.f81.code>=20))data.damage*=1.1f;
    if(a.action==Action::Jab&&a.variant==9)b.shield=false;
    if(b.shield&&a.action==Action::Tilt&&a.f81.code==13){b.shield=false;b.stun=13;b.v.x=direction*7.f;return true;}
  }
  if (b.shield) {
    if(owner>=0 && s.profiles[s.fighters[owner].profile].id=="f21e" && meaning==Action::Special && !s.fighters[owner].variant)
      b.shield_hp-=19.f+14.f*s.fighters[owner].charge/48.f;
    b.shield_hp -= 1.1f * data.damage + 1.5f;
    if(owner>=0&&s.profiles[s.fighters[owner].profile].id=="f21"&&meaning==Action::Special&&!s.fighters[owner].variant)b.shield_hp-=22+18*s.fighters[owner].charge/60.f;
    s.freeze = std::max(s.freeze, 2);
    cue(s, "shield");
    fx_guard(s,target,owner,direction,false);
    return true;
  }
  const auto& profile = s.profiles[b.profile];
  if((profile.id=="f21e" || profile.id=="f25e") && b.action==Action::Special && b.variant==3 && !b.option && b.frame>=5 && b.frame<19 &&
     meaning!=Action::Throw && meaning!=Action::Signature && owner>=0 && data.damage>0){
    b.facing=s.fighters[owner].p.x>=b.p.x?1:-1;
    b.option=1;b.protection=9;
    begin(b,Action::Special,{4,5,27,1.83f,{profile.id=="f25e"?std::clamp(1.35f*data.damage,8.f,50.f):std::max(8.f,1.2f*data.damage),8,11,49}},3);cue(s,"parry");return true;
  }
  if(profile.id=="f15" && owner>=0 && !b.duo.lost && !b.duo.stagger && meaning!=Action::Throw &&
     meaning!=Action::Signature && data.damage>0 && (s.fighters[owner].p.x-b.p.x)*b.facing<-.35f){
    b.duo.damage+=data.damage;
    b.duo.stagger=27;
    b.duo.lost=b.duo.damage>=42.f;
    ++s.fighters[owner].hits;s.fighters[owner].dealt+=data.damage;
    cue(s,b.duo.lost?"launch":"hit_light");return true;
  }
  if(profile.id=="f13" && b.action==Action::Special && !b.variant && b.frame>=5 && b.frame<=31 &&
      owner>=0 && meaning!=Action::Throw && meaning!=Action::Signature && data.damage>0){
    if(!b.option){b.frame=12;b.option=1;b.facing=s.fighters[owner].p.x<b.p.x?-1:1;cue(s,"parry");}
    return true;
  }
  if(profile.id=="f13e"&&b.action==Action::Special&&!b.variant&&b.frame>=9&&b.frame<=34&&owner>=0&&meaning!=Action::Signature){
    b.facing=s.fighters[owner].p.x>b.p.x?1:-1;
    begin(b,Action::Special,{2,16,60,2.2f,{3.5f,0,0,0}},4);
    b.protection=22;b.v.y=0;return true;
  }
  if(profile.id=="f13e"&&b.action==Action::Heavy&&b.variant==1&&b.frame>=14&&b.frame<=20&&data.angle<0)return false;
  b.f13e.nap=0;
  if (b.action == Action::Special && b.variant == 3 && b.frame >= b.move.start && b.frame < b.move.start + b.move.active && owner >= 0) {
    if(profile.id=="f71" && !b.option && data.damage>0 && meaning!=Action::Throw && meaning!=Action::Signature){
      bool spirit=b.spirit_ticks>0;
      if(!spirit){
        if(s.on("percent"))b.percent+=.4f*data.damage;
        b.rebellion+=1.3f*.4f*6.7368f*data.damage;
      }
      b.option=spirit?1:3;b.frame=18;b.protection=19;
      auto& foe=s.fighters[owner];
      if(glm::length(foe.p-b.p)<2.53f)
        hit(s,target,owner,{spirit?std::max(12.f,1.6f*data.damage):2.4f,spirit?10.f:5.f,10,49},foe.p.x>=b.p.x?1:-1,Action::Special);
      cue(s,"parry");return true;
    }
    if(profile.id=="f69" && !b.charge && data.damage>0 && meaning!=Action::Throw && meaning!=Action::Signature){
      b.revenge=std::min(3.f,b.revenge+(.075f*data.damage+.5f)*(1-.25f*(b.revenge-1)));
      b.revenge_loss=0;b.revenge_ticks=3600;b.charge=1;b.protection=19;b.frame=b.move.start+b.move.active;
      if(s.on("percent"))b.percent+=data.damage*.4f;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(b,s.fighters[j]) && glm::length(s.fighters[j].p-b.p)<2.02f)
        hit(s,target,j,{2.4f,4,0,49},s.fighters[j].p.x>=b.p.x?1:-1,Action::Special);
      cue(s,"parry");return true;
    }
    if(profile.id=="f67" && !b.charge && data.damage>0 && meaning!=Action::Throw && meaning!=Action::Signature &&
        (s.fighters[owner].p.x-b.p.x)*b.facing>=0){
      b.charge=1;b.frame=b.move.start+b.move.active;b.protection=12;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(b,s.fighters[j])){
        float dx=(s.fighters[j].p.x-b.p.x)*b.facing;
        if(dx<0 || dx>2.56f || std::abs(s.fighters[j].p.y-b.p.y)>1.55f)continue;
        float retaliation=std::clamp(1.5f*data.damage,12.f,50.f);
        hit(s,target,j,{dx<=1.21f?retaliation:.7f*retaliation,7,10,42},b.facing);
      }
      return true;
    }
    if(profile.id=="f63" && !b.charge && data.damage>0 && meaning!=Action::Throw && meaning!=Action::Signature){
      b.charge=1;b.frame=b.move.start+b.move.active;b.protection=15;
      s.fighters[owner].slow=std::max(35,112-b.cooldown[0]/3);
      b.cooldown[0]=240;cue(s,"parry");return true;
    }
    if(profile.id=="f62" && !b.charge && data.damage>0 && meaning!=Action::Throw && meaning!=Action::Signature){
      b.charge=1;b.frame=b.move.start+b.move.active;b.protection=13;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(b,s.fighters[j]) && glm::length(s.fighters[j].p-b.p)<2.16f)
        hit(s,target,j,{std::max(10.f,1.2f*data.damage),8,12,84},s.fighters[j].p.x<b.p.x?-1:1);
      return true;
    }
    if(profile.id=="f57" && !b.charge && data.damage>0) {
      b.charge=1;b.protection=10;b.frame=b.move.start+b.move.active;
      bool outer=std::abs(s.fighters[owner].p.x-b.p.x)>1.08f;
      const float minimum=b.reverse?(outer?10:13):(outer?9:10);
      hit(s,target,owner,{std::max(minimum,data.damage*1.3f),7,11,43},b.facing);
      return true;
    }
    if(profile.id=="f54" && !b.charge && data.damage>0) {
      b.charge=1;b.frame=b.move.start+b.move.active;b.protection=11;
      hit(s,target,owner,{data.damage*1.3f,7,10,44},b.facing);
      return true;
    }
    if (profile.id=="f52" && !b.option && !b.charge) {
      b.charge=1;b.frame=b.move.start+b.move.active;b.protection=11;
      hit(s,target,owner,{std::max(8.f,1.5f*data.damage),7,9,42},b.facing);
      return true;
    }
    if (profile.id=="f51" && b.option==2 && !b.charge) {
      b.charge=1;b.frame=b.move.start+b.move.active;
      b.protection=14;
      const bool dealt=hit(s,target,owner,{std::max(14.f,data.damage*1.5f),8,12,125},b.facing);
      if (dealt) for (int j=0;j<int(s.fighters.size());++j)
        if(j!=owner && enemy(b,s.fighters[j]) && glm::length(s.fighters[j].p-b.p)<1.14f)
          hit(s,target,j,{9,6,8,49},b.facing);
      return true;
    }
    if (profile.id=="f50" && !b.charge) {
      const int x=b.prev.x, y=b.prev.y;
      auto& source=s.fighters[owner];
      b.charge=1;b.frame=b.move.start+b.move.active;
      b.facing=source.p.x>=b.p.x?1:-1;
      b.p=source.p+glm::vec2(-.66f*b.facing,y?.47f:0);
      b.protection=12;
      hit(s,target,owner,{y?(x?12.f:13.f):11.f,8,12,y?(x?51.f:85.f):33.f},b.facing);
      return true;
    }
    if (!profile.articulated() && b.profile == 1 && !b.touched) {
      b.touched = uint8_t(1 << owner);
      return true;
    }
    if (!profile.articulated() && b.profile == 6 && !b.touched) {
      b.touched = uint8_t(1 << owner);
      Impact reply = b.move.impact;
      if (b.frame >= b.move.start + 3) reply.base *= 1.1f, reply.growth *= 1.1f;
      clear_move(b);
      hit(s, target, owner, reply, b.facing);
      return true;
    }
  }
  if(profile.id=="f21"&&b.action==Action::Special&&meaning!=Action::Grab&&meaning!=Action::Throw&&meaning!=Action::Signature){
    if(b.variant==3&&!b.f21.counter&&b.frame>=6&&b.frame<=27&&owner>=0){
      b.f21.counter=true;b.facing=s.fighters[owner].p.x>=b.p.x?1:-1;
      begin(b,Action::Special,{4,3,40,1.96f,{std::clamp(1.2f*data.damage,8.f,50.f),8,10,42}},3);
      b.protection=7;s.freeze=5;return true;
    }




  }
  if(profile.id=="f70" && b.action==Action::Special && b.variant==3 && b.frame>=9 &&
     b.frame<b.move.start+5 && data.damage<(b.frame<b.move.start?15:12) && meaning!=Action::Throw && meaning!=Action::Signature){
    if(s.on("percent"))b.percent+=.8f*data.damage;
    return true;
  }
  if(profile.id=="f69"){
    if(b.revenge_ticks && (meaning==Action::Throw || (b.revenge_loss+=data.damage)>=36)){
      b.revenge=1;b.revenge_ticks=0;
    }
    if(b.action==Action::Special && b.variant==1 && b.caught>=0 && meaning!=Action::Throw && data.damage<12){
      if(s.on("percent"))b.percent+=data.damage;
      return true;
    }
  }
  if(s.profiles[b.profile].id=="f58" && owner>=0 && meaning!=Action::Throw){
    if(contact_low<-900){
      const auto& a=s.fighters[owner];
      bool upper=((meaning==Action::Tilt || meaning==Action::Heavy) && a.variant==1) || (meaning==Action::Air && a.variant==3);
      bool lower=((meaning==Action::Tilt || meaning==Action::Heavy) && a.variant==2) || (meaning==Action::Air && a.variant==4);
      contact_low=a.p.y+(upper?.72f:lower?.08f:.31f)*s.profiles[a.profile].height;
    }
    data.damage*=(b.ejected || contact_low>b.p.y+.74f)?1.15f:.88f;
  }
  if(b.art==2){data.damage*=.55f;data.base*=.6f;data.growth*=.6f;}
  if(b.art==0 || b.art==3)data.damage*=1.15f;
  if(b.art==4){data.growth*=1.16f;data.base*=1.16f;}
  if(owner>=0 && meaning!=Action::Signature) {
    int art=s.fighters[owner].art;
    if(art==1 || art==2)data.damage*=.75f;
    if(art==3){data.damage*=1.4f;data.base*=.7f;data.growth*=.7f;}
    if(art==4){data.damage*=.55f;data.base*=1.35f;data.growth*=1.35f;}
  }
  if(profile.id=="f67" && owner>=0 && meaning!=Action::Throw && meaning!=Action::Signature && data.damage>0 &&
     (s.fighters[owner].p.x-b.p.x)*b.facing>=0 && (contact_low<-900 || (contact_low>b.p.y+.12f && contact_low<b.p.y+1.42f))){
    bool plated=b.action==Action::Dash || (b.action==Action::Tilt && !b.variant) ||
        (b.action==Action::Air && (!b.variant || b.variant>=3)) || (b.action==Action::Heavy && b.variant);
    if(plated && b.frame>=3 && b.frame<b.move.start+b.move.active){
      float lost=data.damage*.5f;
      b.halo_target.x+=lost;
      if(s.on("percent"))b.percent+=lost;
      auto& striker=s.fighters[owner];striker.dealt+=lost;++striker.hits;
      if(b.halo_target.x>=18.01f){
        clear_move(b);b.stun=150;b.halo_target.x=18.01f;b.restore[0]=150;
        cue(s,"shield_break");
      }else cue(s,"shield");
      return true;
    }
  }
  if(profile.id=="f65" && b.action==Action::Special && !b.variant && b.charge && b.frame<b.move.start &&
      owner>=0 && (s.fighters[owner].p.x-b.p.x)*b.facing>=0 && (contact_low<-900 || contact_low>b.p.y+.86f)){
    if(s.on("percent"))b.percent+=5;
    data.base+=3;cue(s,"hit_heavy");
  }
  if(profile.id=="f71" && data.damage>0){
    if(b.spirit_ticks)b.spirit_ticks=std::max(0,b.spirit_ticks-int(16*data.damage));
    else b.rebellion+=1.3f*data.damage;
  }
  if(profile.id=="f09"&&b.action==Action::Heavy&&b.variant==1&&b.frame>=9&&b.frame<=13&&owner>=0&&s.fighters[owner].p.y>b.p.y+1.21f)return false;
  b.f12.nap=0;
  if(profile.id=="f25"&&b.action==Action::Special&&meaning!=Action::Grab&&meaning!=Action::Throw&&meaning!=Action::Signature){
    if(b.variant==3&&!b.f25.counter&&b.frame>=8&&b.frame<=29&&owner>=0){
      b.f25.counter=true;b.facing=s.fighters[owner].p.x>=b.p.x?1:-1;
      begin(b,Action::Special,{4,2,40,1.96f,{std::clamp(1.35f*data.damage,8.f,50.f),8,10,42}},3);
      b.protection=5;s.freeze=5;return true;
    }
    if(b.variant==2&&!b.startedAir&&b.frame>=4&&b.frame<=10){
      if(s.on("percent"))b.percent+=data.damage;
      if(owner>=0){s.fighters[owner].dealt+=data.damage;s.fighters[owner].hits++;}return true;
    }
  }
  bool armor=false;
  if(profile.id=="f28"&&b.action==Action::Special&&meaning!=Action::Throw&&meaning!=Action::Signature){
    if(contact_low<-998&&b.variant==3&&!b.f28.mirror&&b.frame>=7&&b.frame<=b.move.total-18&&owner>=0&&std::abs(s.fighters[owner].p.y-b.p.y)<1.15f*orbsize(b.frame)){
      b.f28.barrier-=data.damage;if(b.f28.barrier<=0){b.f28.broken=600;clear_move(b);b.stun=18;}return true;
    }
    armor=b.variant==1&&!b.startedAir&&b.frame>=11&&(!b.f28.swing||b.frame<b.f28.swing);
  }
  if(profile.id=="f28e"&&b.action==Action::Special&&meaning!=Action::Throw&&meaning!=Action::Signature){
    if(contact_low<-998&&b.variant==3&&!b.f28e.mirror&&b.frame>=7&&b.frame<=b.move.total-18&&owner>=0&&std::abs(s.fighters[owner].p.y-b.p.y)<1.15f*orbsize(b.frame)){
      b.f28e.barrier-=data.damage;if(b.f28e.barrier<=0){b.f28e.broken=600;clear_move(b);b.stun=18;}return true;
    }
    armor=b.variant==1&&!b.startedAir&&b.frame>=11&&(!b.f28e.swing||b.frame<b.f28e.swing);
  }
  if(profile.id=="f30"&&b.action==Action::Special&&meaning!=Action::Throw&&meaning!=Action::Signature){
    if((b.variant==3&&b.f30.stage==3&&b.frame>=4&&b.frame<=13)||(b.variant==1&&b.f30.wheel==10)){
      if(s.on("percent"))b.percent+=data.damage;if(owner>=0){s.fighters[owner].dealt+=data.damage;s.fighters[owner].hits++;}return true;
    }
    if(b.variant==1&&b.f30.ride>0){
      b.f30.bikeHP=std::max(0.f,b.f30.bikeHP-data.damage);
      float force=(data.base+data.growth*(b.percent+data.damage)/100.f)*10;
      if(force<=20&&b.f30.bikeHP>0){b.percent+=data.damage;if(owner>=0){s.fighters[owner].dealt+=data.damage;s.fighters[owner].hits++;}return true;}
      if(force<=60)data.base=data.growth=0;
      if(b.f30.bikeHP<=0){b.f30.bikeWait=360;b.f30.bikeLife=0;b.f30.bikeGround=!b.grounded;}
      else{b.f30.driver=target;b.f30.bikeAt=b.p;b.f30.bikeLife=600;b.f30.rollBike=b.v.x*.61f;b.f30.bikeTouch=0;}
      b.f30.ride=0;}
  }
  if(profile.id=="f32"&&b.action==Action::Special&&meaning!=Action::Grab&&meaning!=Action::Throw&&meaning!=Action::Signature){
    if(b.variant==3&&!b.f32.counter&&b.frame>=9&&b.frame<=33&&owner>=0){
      b.f32.counter=true;b.facing=s.fighters[owner].p.x>=b.p.x?1:-1;
      begin(b,Action::Special,{4,2,43,2.14f,{std::max(10.f,1.2f*data.damage),8,10,44}},3);
      b.protection=4;s.freeze=5;return true;
    }
    if((!b.variant&&b.charge>=105&&b.frame>=20&&b.frame<30)||(b.variant==2&&b.frame>=(b.startedAir?15:5)&&b.frame<=35)){
      if(s.on("percent"))b.percent+=data.damage;
      if(owner>=0){s.fighters[owner].dealt+=data.damage;s.fighters[owner].hits++;}return true;
    }
  }
  // Coverage increases damage but uses the original percent delta for launch.
  const float ink_bonus=data.damage*std::min(.5f,b.ink_coat/120.f);
  const float prehit=b.percent;
  if (s.on("percent")) b.percent += data.damage+ink_bonus;
  if (s.on("signature_meter")) {
    b.meter = std::min(100.f, b.meter + 0.8f * data.damage);
    if (owner >= 0 && meaning != Action::Signature) {
      auto& a = s.fighters[owner];
      if(s.profiles[a.profile].id!="f63" || !a.art_time)a.meter = std::min(100.f, a.meter + 1.5f * data.damage);
    }
  }
  if (owner >= 0) {
    auto& a = s.fighters[owner];
    if(s.profiles[a.profile].id=="f61" && !a.art_time && meaning!=Action::Signature && !(meaning==Action::Special && a.levin))
      a.halo_target.x=std::min(100.f,a.halo_target.x+.4f*data.damage);
    if(s.profiles[a.profile].id=="f63" && a.art_time>0 && meaning!=Action::Signature){
      a.halo_target.x+=data.damage;
      if(a.halo_target.x>=10 && a.chain_target<0){a.chain_target=target;b.stun=40;}
    }
    a.dealt += data.damage+ink_bonus;
    if(data.damage>0 || s.profiles[a.profile].id!="f81") ++a.hits;
  }
  if(profile.id=="f61" && !b.art_time)b.halo_target.x=std::min(100.f,b.halo_target.x+data.damage);
  if(profile.id=="f14" && data.damage>0 && data.damage<=2.5f && meaning!=Action::Throw && meaning!=Action::Signature && !b.stun){
    cue(s,"parry");return true;
  }
  if(flutter_armor(profile,b,data.damage,meaning)){
    cue(s,"parry");return true;
  }
  if (armor||(data.damage <= 0&&!(meaning==Action::Throw&&owner>=0&&s.profiles[s.fighters[owner].profile].id=="f81"))) return true;
  if(b.sky.wing && b.action==Action::Heavy && b.frame>=7 && b.frame<b.move.start && data.damage<=20 &&
    meaning!=Action::Throw && meaning!=Action::Grab && meaning!=Action::Signature){cue(s,"parry");return true;}
  if((profile.id=="f60" || profile.id=="f60e") && b.action==Action::Special && b.variant==3 && b.frame<b.move.start &&
     !b.focus_hits && meaning!=Action::Throw && meaning!=Action::Signature && data.damage<=25.f){
    ++b.focus_hits;cue(s,"parry");return true;
  }
  if(owner>=0&&meaning==Action::Special&&s.profiles[s.fighters[owner].profile].id=="f26"&&s.fighters[owner].variant==1&&s.fighters[owner].f26.digit==1)return true;
  if(profile.id=="f36"&&b.action==Action::Special&&b.variant==2&&b.frame>=7&&!b.f36.pack)b.f36.pack=1;
  if(profile.id=="f46"&&!b.grounded){
    b.recovered=false;
    for(auto& o:s.objects)if(o.prop==3&&o.owner==target&&!o.parked&&o.source_profile==b.profile)o.life=0;
  }
  if(boxer&&meaning!=Action::Throw&&!ko&&(
    (b.action==Action::Special&&b.variant==0&&b.frame<b.move.start&&((b.f49.uppercut&&b.grounded&&b.frame>=8)||(!b.f49.uppercut&&data.damage<=8.f+6.f*b.charge/87.f)))||
    (b.action==Action::Heavy&&(b.variant==0?(b.frame>=(b.f49.angle<0?9:8)&&b.frame<=15):b.variant==1?(b.frame>=8&&b.frame<=13):((b.frame>=7&&b.frame<=10)||(b.frame>=15&&b.frame<=17))))))return true;
  b.helpless=false;
  if(profile.id=="f44")b.recovered=false;
  b.f39.buried=b.f42.buried=b.f47.buried=0;
  b.f82.floatJump=b.f82.frozen=0;
  b.attacker = owner;
  b.damage_at = s.ticks;
  if(profile.id=="c_orehagora")ore_drop(s,target,1);
  if(profile.id=="f81"&&meaning!=Action::Throw&&meaning!=Action::Grab){
    float plating=0;
    if(b.grounded&&data.damage<=3&&data.base+data.growth*b.percent/100.f<3.2f)plating=3;
    if(b.action==Action::Heavy&&b.frame>=7&&b.frame<=(b.variant==0?24:b.variant==1?11:15))plating=b.variant?6:10;
    if(b.action==Action::Special&&b.variant==3&&!b.f81.phase&&b.frame>=5&&b.frame<=13)plating=b.f81.code>=20?999:10;
    if(data.damage<=plating)return true;
  }
  b.f81.squat=0;  release_grab(s, target);
  clear_move(b);
  b.hang = 0;
  if (s.on("launch")) {
    if (data.angle < 0 && b.grounded) data.angle = 55;
    const float angle = data.angle * std::numbers::pi_v<float> / 180;
    const bool finisher = meaning == Action::Heavy && owner >= 0 && s.fighters[owner].action == Action::Heavy && data.growth >= launcher_growth;
    const float speed = std::max(launch_speed_of(data, b.percent-ink_bonus, profile.weight), finisher ? finisher_floor(prehit) : 0.f);
    b.launch = speed * glm::vec2(direction * std::cos(angle), std::sin(angle));
    b.v = {};
    if (speed > 0) b.grounded = false;
    b.stun = launch_stun(speed);
    if(boxer && b.f49.power_age>=240 && b.stun && glm::length(b.launch)>8.f){b.f49.power=0;b.f49.power_age=0;}
    if(boxer)b.f49.prone=0;
  }
  const bool strong = data.damage >= 11 || glm::length(b.launch) >= 12;
  b.hurt_pose = (data.angle <= 23 ? 2 : 0) + (strong ? 1 : 0);
  if (profile.articulated()) b.motion_ticks=0;
  b.parry_pose = b.landing = 0;
  const std::string unowned;
  const std::string& striker=owner>=0?s.profiles[s.fighters[owner].profile].id:unowned;
  const bool sig=meaning==Action::Signature;
  const bool held=(sig&&(striker=="f17"||striker=="f19")&&data.damage<20)||(sig&&(striker=="f21"||striker=="f25"||striker=="f30"||striker=="f32"||striker=="f34")&&data.base<=0)||
    (sig&&(striker=="f39"||striker=="f41"))||(striker=="f42"&&((meaning==Action::Special&&s.fighters[owner].variant==1&&data.damage<2)||sig));
  if(!held)s.freeze = std::max(s.freeze, strong ? 7 : 3);
  s.shake = strong ? 7 : 2;
  s.impact_point = b.p + glm::vec2(0, profile.height * 0.55f);
  s.impact_time = strong ? 10 : 6;
  strike_cue(s, owner, strong);
  if (strong && profile.id!="f19" && profile.id!="f24") voice(s, profile.id + "_hurt");
  return true;
}
void finish(State& s, int winner) {
  s.winner = winner;
  s.screen = s.on("results_menu") ? Screen::Results : Screen::Title;
  s.results = 54;
  s.selected = 0;
  cue(s, "result");
  if (s.sound && winner >= 0) {
    auto f=std::find_if(s.fighters.begin(),s.fighters.end(),[&](const Fighter& a){return a.team==winner;});
    if (f!=s.fighters.end()) voice(s, s.profiles[f->profile].id+"_win");
  }
}
void tiebreak(State& s, const std::vector<int>& teams) {
  s.sudden = 0;
  s.tie = teams;
  s.objects.clear();
  s.cell_live = false;
  s.countdown = 180;
  for (int i = 0; i < int(s.fighters.size()); i++) {
    auto& f = s.fighters[i];
    f.stock = std::find(teams.begin(), teams.end(), f.team) != teams.end();
    if (f.stock) spawn(s, i, false, true);
    else f.revival = 0;
  }
  cue(s, "tie_open");
}
std::vector<int> leaders(const State& s) {
  std::array<int, 8> scores{};
  for (const auto& f : s.fighters) scores[f.team] += f.stock;
  int max = *std::max_element(scores.begin(), scores.end());
  std::vector<int> found;
  for (int t = 0; t < int(scores.size()); t++) if (scores[t] == max && max > 0) found.push_back(t);
  return found;
}
void moving(const Arena& arena, int ticks, std::vector<Surface>& floors) {
  float t = ticks * dt;
  if (arena.hazard == 2) {
    float x = 5 * std::sin(t * 0.785398f);
    floors.push_back({x - 1.5f, x + 1.5f, 2.4f, 2.4f});
  } else if (arena.hazard == 6) {
    for (int side : {-1, 1}) {
      float y = 2.75f + side * .95f * std::sin(t * .785398f);
      floors.push_back({side * 4.6f - 1.35f, side * 4.6f + 1.35f, y, y});
    }
  } else if (arena.hazard == 8) {
    float x = 6 * std::sin(t * .628319f);
    floors.push_back({x - 1.5f, x + 1.5f, 2.8f, 2.8f});
  }
}
}

bool State::on(const char* feature) const {
  auto i = flags.find(feature);
  if (i == flags.end() || !i->is_boolean() || !i->get<bool>()) return false;
  const std::string key(feature);
  if (key == "stock") return on("blast");
  if (key == "revival" || key == "stock_hud") return on("stock");
  if (key == "percent") return on("launch");
  if (key == "percent_hud") return on("percent");
  if (key == "clock_hud") return on("time_limit");
  if (key == "tiebreak") return on("time_limit") && on("stock");
  if (key == "parry") return on("shield");
  if (key == "ledge_regrab") return on("ledge");
  if (key == "launch_steering") return on("launch");
  if (key == "drop_through") return on("soft_floors");
  if (key == "signature_meter") return on("specials") && on("percent");
  if (key == "pickups") return on("signature_meter");
  if (key == "teams") return on("seats");
  if (key == "patch_detonation") return on("floor_patch_zones") && on("fighter_polarity");
  if (key == "status_drag" || key == "ledge_pull") return on("fighter_polarity");
  if (key == "air_ink_drop") return on("floor_patch_zones");
  if (key == "fighter_redirect_marker" || key == "fighter_recall" || key == "fighter_aimed_charge" || key == "fighter_bank_shot") return on("fighter_orb_supply");
  return true;
}

namespace {
std::string text(const Json& v, const char* key) {
  const auto i = v.find(key);
  return i != v.end() && i->is_string() ? i->get<std::string>() : std::string{};
}
bool safe_id(const std::string& id) {
  return !id.empty() && id.size() <= 64 && id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") == std::string::npos;
}
std::string title_key(const std::string& title) {
  std::string out;
  for (unsigned char c : title) {
    if (c >= 0x80 || std::isalnum(c)) out += c >= 0x80 ? char(c) : char(std::tolower(c));
    else if (!out.empty() && out.back() != ' ') out += ' ';
  }
  if (!out.empty() && out.back() == ' ') out.pop_back();
  return out;
}
Move move_of(const Json& m) { return {m.at(0), m.at(1), m.at(2), m.at(3), impact(m.at(4))}; }
Profile load_profile(const Json& v, const Json& branch) {
  Profile p{v.at("id"), v.at("name"), v.at("width"), v.at("height"), v.at("weight"), v.at("run"), v.at("tempo"), v.at("jumps"), v.at("reach"), {}};
  for (int j = 0; j < 4; j++) p.specials[j] = move_of(v.at("specials").at(j));
  p.moveset = v.value("moveset", "");
  p.fx_behind = v.value("fx_behind_bodies", false);
  p.mario = p.moveset == "mario";
  if (v.contains("options")) {
    p.customizable=true;
    for (int j=0;j<4;++j) for(int k=0;k<2;++k) p.options[j][k]=move_of(v.at("options").at(j).at(k));
  }
  p.kong = v.value("moveset", "") == "donkey_kong";
  p.flutter = v.value("moveset","")=="flutter";
  p.starfloat = v.value("moveset","")=="starfloat";
  if (v.contains("techniques")) {
    p.finisher=move_of(v.at("finisher"));
    p.windup=v.value("windup",-1);
    for (int j=0;j<5;++j) {
      const auto& spec=v.at("techniques").at(j);
      p.technique[j]={spec.value("dx",0.f),spec.value("dy",0.f),spec.value("radius",false),spec.value("reflect",false)};
    }
  }
  if (v.value("moveset","")=="solar_suit") p.suit=Profile::Suit::Solar;
  if (v.value("moveset","")=="eclipse_suit") p.suit=Profile::Suit::Eclipse;
  for (const char* k : {"f09","f12","f13e","f17","f19","f21","f24","f25","f26","f28","f28e","f30","f32","f34","f36","f37","f39","f41","f42","f44","f46","f47","f49"}) p.pulse = p.pulse || p.id==k;
  for (const char* k : {"f03","f79","f80","f81","f82","c_orehagora","c_ctho","c_ladylimee","c_teqy","c_bonimonmon","c_pvstel_blu"}) p.rigged = p.rigged || p.id==k;
  p.rigged = p.rigged || v.value("rigged",false);
  p.tiger = v.value("brace_break",false);
  p.bee = v.value("pin_thread",false);
  p.fortune = v.value("fortune_queue",false);
  if (safe_id(p.id)) {
    const auto stage="res://work/fighter-sheets/local-modeller-89/"+p.id+"/";
    if (branch.at("data")==stage+"test/runtime.json") p.preview_dir=stage+"game/";
  }
  return p;
}
Json base_set(const std::string& title, const std::string& key) {
  const auto file = read_json(res_path("res://assets/games/platform_fighters/sets.json"));
  if (!file.is_object() || !file.contains("sets") || !file["sets"].is_array()) return {};
  const auto& sets = file["sets"];
  Json found;
  size_t best = 0;
  for (const auto& set : sets) {
    if (!set.is_object() || !set.contains("aliases") || !set["aliases"].is_array()) continue;
    for (const auto& alias : set["aliases"]) {
      const auto a = alias.is_string() ? title_key(alias.get<std::string>()) : std::string{};
      if (a.size() > best && (" " + title + " ").find(" " + a + " ") != std::string::npos) { found = set; best = a.size(); }
    }
  }
  if (!found.is_null()) return found;
  for (const auto& set : sets)
    if (set.is_object() && set.contains("records") && set["records"].is_array())
      for (const auto& name : set["records"])
        if (name.is_string() && title_key(name.get<std::string>()) == key) return set;
  return {};
}
bool installed(const std::string& res) {
  std::error_code e;
  return std::filesystem::is_regular_file(res_path(res), e);
}
void load_cards(State& s, const Json& branch, const std::vector<std::string>& scopes) {
  struct Card { std::string created, request; RosterEntry slot; std::string profile; bool added = false; Profile runtime{}; };
  const std::string root = "res://work/custom-fighters/requests/";
  std::vector<std::string> names;
  std::error_code e;
  for (std::filesystem::directory_iterator it(res_path(root), e), end; !e && it != end; it.increment(e))
    names.push_back(it->path().filename().string());
  std::sort(names.begin(), names.end());
  const auto data = branch.at("data").get<std::string>();
  const auto fighters = data.substr(0, data.rfind('/') + 1) + "fighters/";
  std::vector<std::string> taken, added;
  for (const auto& slot : s.roster) taken.push_back(slot.id);
  std::vector<Card> cards;
  for (const auto& name : names) {
    if (name.size() != 27 || name.rfind("cf_", 0) != 0 || name.find_first_not_of("0123456789abcdef", 3) != std::string::npos) continue;
    try {
      const auto rec = read_json(res_path(root + name + "/request.json"));
      if (!rec.is_object() || text(rec, "schema") != "ore.custom_fighter.request/1" || text(rec, "id") != name) continue;
      const auto hash = text(rec, "content_hash");
      if (hash.size() != 64 || hash.find_first_not_of("0123456789abcdef") != std::string::npos || hash.compare(0, 24, name, 3, 24) != 0) continue;
      const auto& status = rec.at("status");
      if (!status.is_object() || text(status, "review") != "passed" || text(status, "approval") != "approved" ||
          !status.contains("verified") || status["verified"] != true) continue;
      const auto scope = rec.find("title_scope");
      if (scope != rec.end() && !scope->is_null() && (!scope->is_string() ||
          std::find(scopes.begin(), scopes.end(), title_key(scope->get<std::string>())) == scopes.end())) continue;
      const auto& entry = rec.at("roster_entry");
      if (!entry.is_object()) continue;
      Card card{text(rec, "created"), name, {text(entry, "id"), text(entry, "name"), text(entry, "short_name")}, text(entry, "profile")};
      if (!safe_id(card.slot.id) || card.slot.name.find_first_not_of(" \t\r\n") == std::string::npos || !safe_id(card.profile)) continue;
      const auto known = [&](const std::string& id) {
        return std::any_of(s.profiles.begin(), s.profiles.end(), [&](const auto& p) { return p.id == id; }) ||
               std::find(added.begin(), added.end(), id) != added.end();
      };
      if (rec.contains("runtime_profile")) {
        card.runtime = load_profile(rec["runtime_profile"], branch);
        card.added = true;
        if (card.runtime.id != card.profile || card.runtime.name.empty() || known(card.profile)) continue;
      } else if (!std::any_of(s.profiles.begin(), s.profiles.end(), [&](const auto& p) { return p.id == card.profile; })) continue;
      if (!installed(fighters + card.profile + ".glb") || !installed(fighters + card.profile + "_actions.json")) continue;
      if (std::find(taken.begin(), taken.end(), card.slot.id) != taken.end()) continue;
      taken.push_back(card.slot.id);
      if (card.added) added.push_back(card.profile);
      cards.push_back(std::move(card));
    } catch (const Json::exception&) {
    }
  }
  std::stable_sort(cards.begin(), cards.end(), [](const Card& a, const Card& b) {
    return std::tie(a.created, a.request) < std::tie(b.created, b.request);
  });
  for (auto& card : cards) {
    if (card.added) s.profiles.push_back(card.runtime);
    const auto p = std::find_if(s.profiles.begin(), s.profiles.end(), [&](const auto& k) { return k.id == card.profile; });
    card.slot.profile = int(p - s.profiles.begin());
    s.custom_roster.push_back(card.slot);
  }
}
}

std::shared_ptr<State> make(const Json& record) {
  auto versus = record.find("versus");
  if (versus == record.end() || !versus->is_object() || !versus->contains("platform")) return {};
  const auto& branch = (*versus)["platform"];
  if (!branch.is_object() || !branch.value("enabled", false)) return {};
  try {
    Json data = read_json(res_path(branch.at("data").get<std::string>()));
    auto s = std::make_shared<State>();
    s->flags = branch.value("features", Json::object());
    s->cues = data.value("sounds", Json::object());
    register_cues(*s, branch.at("data").get<std::string>());
    s->walk_scale = data.value("walk_scale", .65f);
    if (data.contains("scrap_impact")) s->scrap_impact = impact(data["scrap_impact"]);
    for (const auto& v : data.at("fighters")) s->profiles.push_back(load_profile(v, branch));
    const size_t base_count = s->profiles.size();
    const auto key = title_key(text(record, record.contains("prompt") ? "prompt" : "title"));
    const auto shown = text(record, "display_title");
    const auto set = base_set(shown.empty() ? key : title_key(shown), key);
    s->base_pending = set.is_object() && set.contains("pending") && set["pending"] == true;
    const auto roster_path = s->base_pending ? std::string{} : branch.contains("roster") ? branch["roster"].get<std::string>() :
      set.is_object() ? text(set, "roster") : std::string{};
    if (!roster_path.empty()) {
      const auto catalog = read_json(res_path(roster_path));
      if (catalog.is_object() && catalog.contains("fighters") && catalog["fighters"].is_array()) {
        for (const auto& entry : catalog["fighters"]) {
          if (!entry.is_object()) continue;
          RosterEntry slot{entry.value("id", ""), entry.value("name", ""), entry.value("short_name", "")};
          if (slot.name.empty() || slot.id.empty() ||
              slot.id.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") != std::string::npos) continue;
          if (std::any_of(s->roster.begin(), s->roster.end(), [&](const auto& existing) { return existing.id == slot.id; })) continue;
          const auto profile_id = entry.value("profile", "");
          const auto profile = std::find_if(s->profiles.begin(), s->profiles.end(), [&](const auto& p) { return p.id == profile_id; });
          if (profile != s->profiles.end()) slot.profile = int(profile - s->profiles.begin());
          s->roster.push_back(std::move(slot));
        }
      }
    }
    std::vector<std::string> scopes;
    if (set.is_object()) {
      scopes.push_back(title_key(text(set, "id")));
      for (const char* list : {"aliases", "records"})
        if (set.contains(list) && set[list].is_array())
          for (const auto& name : set[list]) if (name.is_string()) scopes.push_back(title_key(name.get<std::string>()));
    } else scopes.push_back(key);
    load_cards(*s, branch, scopes);
    if (s->base_pending) {
      std::vector<Profile> kept;
      for (auto& slot : s->custom_roster) {
        const Profile p = s->profiles[slot.profile];
        auto at = std::find_if(kept.begin(), kept.end(), [&](const auto& k) { return k.id == p.id; });
        if (at == kept.end()) { kept.push_back(p); at = kept.end() - 1; }
        slot.profile = int(at - kept.begin());
      }
      s->profiles = std::move(kept);
    }
    const auto preview = branch.find("arena_preview");
    // Preview fixtures keep the original index mapping for individual stage tests.
    const bool tournament=preview==branch.end() && data.contains("competitive_arenas");
    for (const auto& live : data.at(tournament?"competitive_arenas":"arenas")) {
      const auto& v = preview != branch.end() && live.at("id") == "a03" ? *preview : live;
      Arena a{v.at("id"), v.at("name"), {}, {}, v.at("blast")[0], v.at("blast")[1], v.at("blast")[2], {}, v.value("gust_accel",0.f), v.value("hazard", 0)};
      if (v.contains("hazard_impact")) a.hazard_impact=impact(v["hazard_impact"]);
      for (const auto& floor : v.at("ground")) a.ground.push_back(surface(floor));
      for (const auto& floor : v.at("shelves")) a.shelves.push_back(surface(floor));
      if (a.ground.empty()) return {};
      if (a.id=="sunbell" && (a.ground.size()!=2 || a.shelves.size()!=1 ||
          a.ground.front().right>=a.ground.back().left)) return {};
      s->arenas.push_back(std::move(a));
    }
    if (s->arenas.empty() || (s->profiles.empty() && !s->base_pending)) return {};
    const size_t picks = s->base_pending || !base_count ? s->profiles.size() : base_count;
    for (int i = 0; i < int(s->choices.size()); ++i) s->choices[i] = picks ? int(i % picks) : 0;
    return s;
  } catch (const Json::exception&) {
    return {};
  }
}

void State::start() {
  rules.cpus = on("seats") ? std::clamp(rules.cpus, 1, 7) : 1;
  rules.stocks = on("stock") ? std::clamp(rules.stocks, 1, 5) : 1;
  rules.teams = rules.teams && on("teams");
  rules.hazards = rules.hazards && on("hazards");
  rules.items = rules.items && on("pickups");
  for (int i = 0; i <= rules.cpus; ++i) {
    const int pick = choices[i];
    if (pick >= 0 && pick < int(profiles.size()) && (!base_pending ||
        std::any_of(custom_roster.begin(), custom_roster.end(), [&](const auto& slot) { return slot.profile == pick; }))) continue;
    toast = "No fighters available";
    toast_time = 120;
    return;
  }
  auto possible = name_pool;
  names[0] = "Human";
  for (int i=1; i<=rules.cpus; ++i) {
    if (possible.empty()) names[i] = "CPU " + std::to_string(i);
    else {
      const size_t pick = random(*this) % possible.size();
      names[i] = possible[pick];
      possible.erase(possible.begin()+pick);
    }
  }
  fighters.assign(rules.cpus + 1, {});
  objects.clear();
  losses.clear();
  decisions = {};
  buffered = {};
  ticks = elapsed = freeze = impact_time = shake = 0;
  fx = {};
  cue_gate = {};
  sudden = winner = -1;
  tie.clear();
  cell_live = auto_done = ach_saved = false;
  camera = {0, 3}; view_width = 25;
  for (int i = 0; i < int(fighters.size()); i++) {
    auto& f = fighters[i];
    f.stock = rules.stocks;
    f.profile = choices[i];
    f.team = rules.teams ? i % 2 : i;
    f.level = levels[i];
    spawn(*this, i, false);
  }
  screen = Screen::Loading;
  loading = 72;
  countdown = 180;
  cue(*this, "round_in");
}

namespace {
bool fresh(bool now, bool prev) { return now && !prev; }
bool pressed(const Input& a) { return a.x || a.y || a.jump || a.attack || a.special || a.heavy || a.grab || a.signature || a.shield; }
bool from_kit(const State& s,const Object& o,const char* id){return o.source_profile>=0&&o.source_profile<int(s.profiles.size())&&s.profiles[o.source_profile].id==id;}
int heavy_frame(const Profile& p,const Fighter& f){
  const int v=f.variant;
  if(p.id=="f03")return f.f03.second?-1:v==0?8:v==1?4:3;
  if(p.id=="f04e")return v==1?5:2;
  if(p.id=="f09")return v==0?4:v==1?6:2;
  if(p.id=="f12")return v==1?8:4;
  if(p.id=="f13e")return v==0?5:v==1?9:2;
  if(p.id=="f17")return v==0?10:v==1?3:2;
  if(p.id=="f19")return v==0?13:4;
  if(p.id=="f21")return v==0?3:v==1?5:4;
  if(p.id=="f24")return v==0?12:v==1?2:15;
  if(p.id=="f25")return v==0?6:v==1?4:3;
  if(p.id=="f26")return v==0?7:v==1?15:6;
  if(p.id=="f28"||p.id=="f28e")return v==0?3:2;
  if(p.id=="f30")return v==2?2:4;
  if(p.id=="f32")return v==0?24:v==1?11:5;
  if(p.id=="f34")return v==0?9:v==1?7:6;
  if(p.id=="f36")return v==0?4:v==1?1:2;
  if(p.id=="f37")return v==0?7:v==1?4:5;
  if(p.id=="f39")return v==0?33:v==1?6:3;
  if(p.id=="f41")return v==0?3:v==1?11:4;
  if(p.id=="f42")return v==0?6:v==1?7:3;
  if(p.id=="f44")return v==0?6:v==1?3:2;
  if(p.id=="f46")return v?4:9;
  if(p.id=="f79")return v==2?2:5+v;
  if(p.id=="f80")return v==2?2:3+v;
  return f.move.start-1;
}
#include "platform_fight_orehagora.inc"
#include "platform_fight_ctho.inc"
#include "platform_fight_ladylimee.inc"
#include "platform_fight_teqy.inc"
#include "platform_fight_boni.inc"
#include "platform_fight_pvs.inc"
#include "platform_fight_kei.inc"
#include "platform_fight_bee.inc"
#include "platform_fight_tiger.inc"

void backpack_drop(State& s,int seat,int type,int count=0){
  auto& f=s.fighters[seat];
  Object o{};o.kind=Object::Kind::Wave;o.owner=seat;o.source_profile=f.profile;o.pressure=float(type);o.life=90;o.radius=.28f;
  if(type==1 || type==2){
    o.p=f.p+glm::vec2(f.facing*.918f,1.319f);
    o.v={f.facing*(type==1?7.8f:12.6f),type==1?1.95f:0.f};
    o.impact=type==1?Impact{5.4f,4,6,32}:Impact{count<=6?2.4f:count<=12?1.6f:.8f,0,0,0};
  }else if(type==3){
    o.p=f.p+glm::vec2(-f.facing*.711f,1.12f);o.v={-4.28f*f.facing,2.48f};
    o.life=138;o.impact={9.22f,7,9,64};o.radius=.34f;
  }else{
    o.p=f.p+glm::vec2(0,.16f);o.v={0,-3.25f};o.impact={3,5,7,65};o.life=55;o.radius=.62f;
    if(f.grounded){o.mark=true;o.life=19;o.v={};}
  }
  s.objects.push_back(o);
}
int terry_motion(const Fighter& f,const Input& in){
  const int code=f.motion_code;
  const bool released=f.prev.attack && !in.attack && (in.x!=f.prev.x || in.y!=f.prev.y);
  if(!fresh(in.attack,f.prev.attack) && !fresh(in.special,f.prev.special) && !(in.taunt==1 && !f.prev.taunt) && !released)return 0;
  if(f.grounded && f.percent>=100 && (code%100000==21416 || code%10000==2426))return 5;
  if(f.grounded && f.percent>=100 && (code==236236 || code%10000==2626))return 6;
  if(f.tackle_window && in.y>0)return 4;
  if(code%1000==236)return 1;
  if(code%1000==214)return 2;
  if(code%1000==623)return 3;
  return 0;
}
void start_attack(State& s, Fighter& f, const Profile& p, const Input& in) {
  if(f.carrying_egg || fresh(in.grab,f.prev.grab)){
    int seat=int(&f-s.fighters.data());
    for(auto& o:s.objects){
      if(o.kind!=Object::Kind::Wave || o.pressure!=3 || s.profiles[o.source_profile].id!="f73" || o.life<1)continue;
      if(f.carrying_egg && o.pulse_tick==seat){
        if(in.attack || in.grab || in.special){
          if(in.x)f.facing=in.x;
          f.carrying_egg=false;o.owner=seat;o.pulse_tick=-2;o.touched=0;
          o.v={f.facing*9.3f,2.43f+in.y*4.f};o.p=f.p+glm::vec2(.69f*f.facing,1.01f);
          cue(s,"launch");return;
        }
      }else if(!f.carrying_egg && o.pulse_tick<0 && glm::length(o.p-f.p-glm::vec2(0,.8f))<1.65f){
        o.pulse_tick=seat;o.v={};o.owner=seat;f.carrying_egg=true;cue(s,"cell_pick");return;
      }
    }
  }
  const int aimed = p.id=="f04e"&&in.x?0: in.y > 0 ? 1 : in.y < 0 ? 2 : 0;
  Move m{};
  Action action = Action::Neutral;
  int variant = aimed;
  int command=0;
  if((p.id=="f79"||p.id=="f80")&&(f.f79.away||f.f79.returning))return;
  if(p.id=="f03"&&fresh(in.grab,f.prev.grab)){
    for(auto& o:s.objects)if(o.life>0&&from_kit(s,o,"f03")&&glm::length(f.p-o.p)<.94f){
      if(o.prop==5&&!f.f03.extra){f.f03.extra=true;o.life=0;return;}
      if(o.prop==3&&o.wait==2&&!f.f03.carry){o.wait=1;o.owner=int(&f-s.fighters.data());f.f03.carry=true;return;}
    }
  }
  if(f.f13e.root&&(fresh(in.attack,f.prev.attack)||fresh(in.grab,f.prev.grab))){
    Object o{};o.owner=int(&f-&s.fighters[0]);o.source_profile=f.profile;for(int t=0;t<int(s.profiles.size());t++)if(s.profiles[t].id=="f13e")o.source_profile=t;o.kind=Object::Kind::Pulse;
    o.prop=f.f13e.root;o.life=160;o.target=f.facing;o.p=f.p+glm::vec2(f.facing*.44f,1.18f);
    o.v=in.grab?glm::vec2(0,-2):in.y?glm::vec2(in.x*5.f,in.y*11.f):glm::vec2(f.facing*12.f,1.44f);
    o.mark=in.grab;o.radius=.29f;f.f13e.root=0;s.objects.push_back(o);begin(f,Action::Jab,{1,0,17,0,{}},1);return;
  }
  if(p.id=="f42"&&fresh(in.attack,f.prev.attack))for(auto& o:s.objects)if(o.prop==3&&o.life>0&&from_kit(s,o,"f42")){
    int i=int(&f-s.fighters.data());if(o.target==i){o.target=-1;o.owner=i;o.v={13.f*f.facing,5.f*in.y};o.touched=0;o.wait=0;o.impact.damage=8;return;}
    if(o.target<0&&glm::length(o.p-f.p)<1.17f){o.target=i;o.owner=i;o.v={};o.wait=0;return;}
  }
  if(p.id=="f46")for(auto& o:s.objects)if(o.prop==1&&o.life>0&&from_kit(s,o,"f46")){
    if(o.attached>=0 && &s.fighters[o.attached]==&f && fresh(in.attack,f.prev.attack)){
      o.attached=-1;o.parked=false;o.life=60;o.age=0;o.touched=0;o.nextHit={};o.impact.damage=3;
      o.v=glm::normalize(glm::vec2(float(in.x?in.x:in.y?0:f.facing),float(in.y)))*11.f;
      o.p=f.p+glm::vec2(0,.85f)+o.v*.05f;return;
    }
    if(o.attached<0&&fresh(in.grab,f.prev.grab)&&glm::length(o.p-f.p-glm::vec2(0,.65f))<1.15f){
      o.attached=int(&f-s.fighters.data());o.owner=o.attached;o.life=600;o.v={};return;
    }
  }
  if((p.id=="f60" || p.id=="f60e") && (fresh(in.attack,f.prev.attack) || fresh(in.special,f.prev.special) || (in.taunt==1 && !f.prev.taunt)) && s.on("specials")){
    int code=f.motion_code;
    if(p.id=="f60e" && code%1000==632 && in.attack)command=5;
    else if(code==41236)command=4;
    else if(code%1000==623)command=3;
    else if(code%1000==214)command=2;
    else if(code%1000==236)command=1;
  }
  if(p.id=="f74" && s.on("specials")){
    command=terry_motion(f,in);
    if(command){
      action=Action::Special;f.started_air=!f.grounded;
      variant=command==3?3:command==4?2:command>=5?0:1;
      if(variant==2 && !f.grounded && f.recovered)return;
      m=p.specials[variant];f.motion_code=f.tackle_window=0;
    }
  }
  if(command && p.id!="f74"){
    variant=command>=4?0:command-1;
    if(variant==2 && f.recovered && !f.grounded)return;
    m=p.specials[variant];action=Action::Special;f.started_air=!f.grounded;f.motion_code=0;
  } else if (command){
    // Terry already resolved the facing-dependent special above.
  } else if (fresh(in.grab, f.prev.grab) && s.on("grab_throw")) {
    int seat=int(&f-&s.fighters[0]);
    for(auto& object:s.objects) if(object.kind==Object::Kind::Ruin && object.pulse_tick==seat) {
      object.pulse_tick=-2;object.owner=seat;object.life=55;object.touched=0;
      object.v={10.4f*f.facing,1.9f};object.p=f.p+glm::vec2(.41f*f.facing,.91f);
      begin(f,Action::Grab,{7,0,18,0,{}},0);return;
    }
    for(auto& object:s.objects) if(object.kind==Object::Kind::Ruin && object.pulse_tick==-1 && glm::length(f.p-object.p)<1.28f) {
      object.pulse_tick=seat;object.life=250;object.v={};cue(s,"item");return;
    }
    m = grab; m.reach = p.reach[6]; action = Action::Grab;
  } else if (fresh(in.signature, f.prev.signature) && s.on("signature_meter")) {
    if (f.meter < 100) { cue(s, "ui_reject"); return; }
    m = signature; m.reach = 1.6f * p.specials[0].reach; action = Action::Signature; f.meter = 0;
    if (p.kong) m = {8,72,105,1.55f,{12,0,0,0}};
    if (p.pulse_kit()) m={24,8,62,8.f,{20,10,15,41}};
    if(p.id=="f09"){m={10,76,112,0,{}};f.f09.suction=-1;}
    if (p.id=="f12")m={10,77,105,0,{}};
    if (p.id=="f13e")m={30,1,107,0,{}};
    if(p.id=="f17"){m={12,66,93,0,{}};f.f17.prey=-1;f.f17.center=f.p+glm::vec2(f.facing*1.65f,1.3f);}
    if(p.id=="f19"){m={5,72,100,1.46f,{}};f.f19.prey=-1;f.f19.origin=f.p;}
    if(p.id=="f21"){m={12,38,76,1.86f,{}};f.f21.lockMask=0;f.f21.origin=f.p;}
    if(p.id=="f24")m={23,0,84,0,{}};
    if(p.id=="f25"){m={12,52,91,2.12f,{}};f.f25.lockMask=0;f.f25.origin=f.p;}
    if(p.id=="f26"){m={12,80,102,1,{}};f.f26.home=f.p;f.f26.load=f.f26.stretch=0;}
    if(p.id=="f28"){
      m={32,10,68,1.6f,{40,14,18,51}};f.f28.home=f.p;f.f28.mark=f.p+glm::vec2(1.8f*f.facing,0);f.f28.aimHold=0;
    }
    if(p.id=="f28e")m={12,13,76,24,{39,14,18,36}};
    if(p.id=="f30"){m={10,89,129,1.4f,{}};f.f30.lockMask=0;f.f30.origin=f.p;}
    if(p.id=="f32"){m={12,97,136,2.08f,{}};f.f32.lockMask=0;f.f32.origin=f.p;}
    if(p.id=="f34")m={15,61,100,10.f,{}};
    if(p.id=="f36"){m={1,0,144,0,{}};f.f36.startAt=f.p;f.f36.locked=-1;for(auto& mark:f.f36.firstHit)mark=0;}
    if(p.id=="f37"){m={51,0,398,0,{}};f.f37.mirror=0;f.f37.rushX=f.f37.rushY=0;}
    if(p.id=="f39"){m={15,2,125,1.84f,{8,0,0,0}};f.f39.helmet=false;}
    if(p.id=="f41"){m={1,0,125,0,{}};f.f41.aim=0;}
    if(p.id=="f42")m={12,0,124,0,{}};
    if(p.id=="f44")m={12,0,83,0,{}};
    if(p.id=="f46")m={18,0,88,0,{}};
    if(p.id=="f47")m={10,0,74,0,{}};
    if(p.id=="f49")m={12,31,62,1.45f,{3,0,0,0}};
    if (p.flutter) m={9,60,91,1.82f,{1,0,0,0}};
    if(p.starfloat)m={12,63,94,2.18f,{3,0,0,0}};
    if (p.custom()) m=p.finisher;
  } else if (fresh(in.special, f.prev.special) && s.on("specials")) {
    variant = p.id=="f03"&&in.x?1: (p.id=="f79"||p.id=="f80")&&in.x?1: p.id=="f81"&&in.x?1: p.id=="f82"&&in.x?1: in.y > 0 ? 2 : in.y < 0 ? 3 : in.x ? 1 : 0;
    if ( (variant == 2 || (variant==1&&p.id=="f44")) &&(p.id=="f42"?!f.f42.fuel: f.recovered && !f.grounded && f.ore.night<0)) return;
    m = p.specials[variant]; action = Action::Special;
    if(p.id=="f49"){
      if(variant==1 && f.f49.side_spent && !f.grounded)return;
      if(variant==0)m=f.f49.power>=100?Move{9,3,f.grounded?76:75,1.31f,{f.grounded?35.f:13.f,13,18,78}}:Move{36,10,49,1.29f,{12,6,9,31}};
      if(variant==1)m={25,7,f.grounded?77:70,1.47f,{14,7,10,42}};
      if(variant==2)m={3,24,50,1.27f,{3,0,0,85}};
      if(variant==3)m={5,0,56,0,{}};
    }
    f.option=f.selection[variant];
    if (p.customizable && f.option) m=p.options[variant][f.option-1];
    f.started_air=!f.grounded;f.reverse=false;f.slope=0;
  } else if (fresh(in.heavy, f.prev.heavy) && f.grounded) {
    m = heavy; m.reach = p.reach[3]; action = Action::Heavy;
    if (aimed == 1) m.impact = {14,8,14,79};
    if (aimed == 2) m.impact = {13,9,13,16};
  } else if (fresh(in.attack, f.prev.attack)) {
    if (!f.grounded) {
      variant = aimed == 1 ? 3 : aimed == 2 ? 4 : in.x == f.facing ? 1 : in.x == -f.facing ? 2 : 0;
      m = variant ? directional_air : air;
      if (variant == 2) m.impact = {10,7,10,26};
      if (variant == 3) m.impact = {8,6,10,77};
      if (variant == 4) m.impact = {10,6,10,-55};
      m.reach = p.reach[variant ? 5 : 4]; action = Action::Air;
    } else if (std::abs(f.v.x) > p.run * .8f && in.x && !in.y && !in.stick) {
      m = dash; m.reach = p.reach[2]; action = Action::Dash;
    } else if (aimed || in.x) {
      m = tilt; m.reach = p.reach[1]; action = Action::Tilt;
      if (aimed == 1) m.impact.angle = 80;
      if (aimed == 2) m.impact = {6,4,7,22};
    } else {
      variant = f.chain ? f.jab : 0;
      f.jab = (variant + 1) %(p.id=="f42"?2: 3);
      f.chain = 35;
      m = light; m.reach = p.reach[0]; action = Action::Jab;
      if (variant == 1) m.impact.angle = 20;
      if (variant == 2) m.impact = {5,5,8,35};
    }
  }
  if(p.id=="f76" && !f.grounded && in.x && !in.y && fresh(in.heavy,f.prev.heavy) && !in.special){
    variant=in.x==f.facing?1:2;action=Action::Air;m=directional_air;m.start=10;f.strong_input=true;
  }else if(p.id=="f76")f.strong_input=false;
  if (action == Action::Neutral) return;
  if((p.id=="f60" || p.id=="f60e")){
    f.command=command;f.power=0;f.focus_hits=0;f.strong_input=false;f.close_input=false;f.finisher_kind=0;
    float distance=999;
    for(const auto& other:s.fighters)if(enemy(f,other))distance=std::min(distance,glm::length(other.p-f.p));
    f.close_input=distance<.92f;
    if(action==Action::Jab){m.start=5;m.impact.damage=variant==2?5:1.5f;}
    if(action==Action::Tilt)m.impact.damage=variant==0?(f.close_input?6:6.8f):variant==1?2:1.6f;
    if(action==Action::Dash)m.active=10;
    if(action==Action::Heavy)m.active=9;
    if(action==Action::Air)m.active=10;
    if(action==Action::Signature){
      f.finisher_kind=distance<=1.15f?1:2;
      if(p.id=="f60e" && f.finisher_kind==2){m.reach=1.86f;f.stored_light=0;}
    }
    if(p.id=="f60e" && command>=4)m={10,12,42,1.5f,{12,7,11,36}};
  }
  if(p.id=="f59"){
    if(action==Action::Jab)m.impact.damage=variant==2?5:1.5f;
    if(action==Action::Tilt)m.impact.damage=variant==1?7:8;
    if(action==Action::Dash){m.active=11;m.impact.damage=10;}
    if(action==Action::Heavy)m.active=13;
    if(action==Action::Air)m.active=variant==3?13:10;
  }
  if(p.id=="f58") {
    f.skid=f.mallet=0;
    if(action==Action::Jab)m.impact.damage=variant==2?3:2;
    if(action==Action::Tilt){m.impact.damage=variant?6:8;if(variant==2)m.active=9;}
    if(action==Action::Dash){m.active=16;m.total=43;}
    if(action==Action::Heavy){m.active=variant==2?7:16;if(variant==2)m.impact.damage=18;}
    if(action==Action::Air){m.active=variant==4?17:10;m.impact.damage=variant==3?10:8;}
  }
  if(p.id=="f23"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.jab=f.chain=0;variant=0;m={7,4,27,1.24f,{11,6,9,39}};}
    if(action==Action::Tilt && variant==1)m={48,7,72,2.1f,{24,8,13,72}};
    if(action==Action::Heavy)m={variant==1?20:variant?17:23,variant==2?13:6,variant?variant==1?54:56:59,1.89f,{24,9,14,variant==1?81.f:38.f}};
    if(action==Action::Air)m.active=variant?10:15;
    if(action==Action::Special)f.started_air=!f.grounded;
  }
  if(p.id=="f48"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.chain=45;m={variant==2?5:4,3,variant==2?22:19,1.23f,{2,2,2,36}};}
    if(action==Action::Dash)m.start=8,m.active=7,m.total=34;
    if(action==Action::Tilt)m.start=8,m.total=27;
    if(action==Action::Heavy)m.start=variant==1?15:17,m.active=variant==2?10:7,m.total=variant==2?46:44;
    if(action==Action::Air)m.start=variant==4?10:variant==2?9:variant==3?8:6,m.active=variant==1?13:11,m.total=variant==4?34:variant==1?33:variant?31:30;
    if(action==Action::Signature)f.halo_target=f.p+glm::vec2(1.22f*f.facing,0);
  }
  if(p.id=="f45"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.chain=0;variant=0;m={4,2,18,1.13f,{1,0,0,0}};}
    if(action==Action::Dash)m.start=8,m.total=33;
    if(action==Action::Tilt)m.start=8,m.total=variant==1?28:26,m.active=variant==1?7:3,m.reach=1.54f;
    if(action==Action::Heavy)m.start=variant==1?12:17,m.active=variant==1?21:8,m.total=variant==1?49:44,m.reach=1.61f;
    if(action==Action::Air){
      m.start=!variant?6:variant==4?10:8;m.active=9;m.total=variant==4?34:variant?29:28;
      if(variant>=3){f.option=1+f.harvest;f.harvest=(f.harvest+1)%3;}
    }
    if(action==Action::Grab)m.reach=1.51f;
    if(action==Action::Special && !variant)f.option=f.stored_light;
    if(action==Action::Special && variant==3)for(auto& o:s.objects)
      if(o.owner>=0 && &s.fighters[o.owner]==&f && o.kind==Object::Kind::Wave && o.life>0 && (o.pressure==5 || o.pressure==6))f.option=int(o.pressure)-4;
    if(action==Action::Signature)f.halo_target=f.p+glm::vec2(f.facing*1.28f,0);
  }
  if(p.id=="f43"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.chain=44;m={variant==2?5:4,3,variant==2?21:18,1.28f,{variant==2?4.f:2.f,variant==2?5.f:1.f,variant==2?8.f:1.f,36}};}
    if(action==Action::Tilt)m.start=8,m.total=26;
    if(action==Action::Heavy)m.start=variant==1?15:17,m.active=variant==2?10:5,m.total=variant==2?46:44;
    if(action==Action::Air)m.start=!variant?6:variant==4?10:variant==3?8:9,m.active=!variant?7:9,m.total=variant==4?38:variant?30:28;
    if(action==Action::Grab){if(!f.grounded){action=Action::Air;variant=5;m={8,6,36,2.8f,{4,5,7,42}};}else m.reach=2.62f;}
    if(action==Action::Special){f.started_air=!f.grounded;if(variant==2 && f.started_air)m.active=25,m.total=53;}
    if(action==Action::Signature)f.halo_target=f.p+glm::vec2(.96f*f.facing,0);
  }
  if(p.id=="f40"){
    f.power=f.option=0;
    if(action==Action::Jab){f.chain=43;f.jab=variant?0:1;m={4,3,20,1.13f,{4,variant?5.f:1.f,variant?8.f:1.f,37}};}
    if(action==Action::Dash)m.start=8,m.active=7,m.total=34;
    if(action==Action::Tilt)m.start=variant==1?7:8,m.active=variant==1?16:4,m.total=variant==1?34:26;
    if(action==Action::Heavy)m.start=variant==1?15:17,m.active=11,m.total=44,m.reach=1.92f;
    if(action==Action::Air)m.start=!variant?6:variant==4?10:variant==2?9:8,m.active=!variant?13:5,m.total=!variant?33:variant==4?34:variant==2?31:28,m.reach=1.48f;
    if(action==Action::Signature)f.halo_target=f.p;
  }
  if(p.id=="f38"){
    f.option=f.power=f.slope=0;
    if(action==Action::Jab){f.chain=44;m={variant==2?5:4,3,variant==2?21:18,1.12f,{variant==2?4.f:variant?1.5f:2.f,variant==2?5.f:1.f,variant==2?8.f:1.f,36}};}
    if(action==Action::Tilt)m.start=8,m.active=variant==2?4:7,m.total=variant==2?26:28,m.reach=1.36f;
    if(action==Action::Heavy)m.start=variant==1?12:17,m.active=variant==1?22:5,m.total=variant==1?51:44;
    if(action==Action::Air)m.start=variant==4?10:variant==2?9:variant==3?7:6,m.active=variant==1?16:variant==3?7:11,m.total=variant==4?38:variant==2?32:variant==1?34:variant?29:30;
    if(action==Action::Signature)f.halo_target=f.p;
    if(action==Action::Special)f.started_air=!f.grounded;
  }
  if(p.id=="f35"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.chain=44;m={variant==2?5:4,3,variant==2?23:19,1.24f,{variant==2?5.f:2.5f,variant==2?5.f:1.f,variant==2?8.f:1.f,36}};}
    if(action==Action::Tilt)m.start=8,m.total=27,m.reach=1.58f;
    if(action==Action::Heavy)m.start=variant==1?15:17,m.active=variant==1?9:7,m.total=variant==1?49:46;
    if(action==Action::Air)m.start=variant==2 || variant==4?10:8,m.active=7,m.total=variant==4?36:variant==2?34:variant==1?32:variant?29:30,m.reach=1.65f;
    if(action==Action::Special && f.trainer && variant<3){
      if(!variant)m={10,5,39,3.4f,{f.trainer==1?0.f:7.f,4,5,32}};
      if(variant==1)m={10,17,47,1.52f,{8,8,9,45}};
      if(variant==2)m={8,17,49,1.32f,{f.trainer==1?9.f:11.f,6,8,66}};
    }
  }
  if(p.id=="f33"){
    f.power=0;
    if(action==Action::Jab){f.chain=44;m={variant==2?5:4,3,variant==2?21:18,1.07f,{variant==2?4.f:variant?1.5f:2.f,variant==2?5.f:1.f,variant==2?8.f:1.f,36}};}
    if(action==Action::Tilt)m.start=8,m.total=26;
    if(action==Action::Heavy)m.start=variant==1?15:17,m.active=variant==1?15:5,m.total=variant==1?46:44;
    if(action==Action::Air)m.start=!variant || variant==2 || variant==4?6:8,m.active=variant==2 || variant==4?16:7,m.total=variant==4?35:variant==2?34:variant==1?29:variant?28:26;
    if(action==Action::Special && f.trainer && variant<3){
      if(!variant)m={10,5,39,3.4f,{f.trainer==1?7.f:6.f,4,5,32}};
      if(variant==1)m={10,17,47,1.52f,{f.trainer==1?8.f:19.f,8,9,45}};
      if(variant==2)m={8,17,49,1.32f,{f.trainer==1?11.f:9.f,6,8,66}};
    }
  }
  if(p.id=="f31"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.chain=45;m={variant==2?5:4,3,21,1.14f,{variant==2?6.f:2.5f,variant==2?6.f:1.f,variant==2?9.f:1.f,32}};}
    if(action==Action::Tilt && !variant)m.active=9,m.reach=1.42f;
    if(action==Action::Heavy){m.start=variant?17:19;m.total=variant==1?59:47;m.active=variant==1?25:variant==2?11:5;}
    if(action==Action::Air)m.start=!variant?6:variant==4?8:10,m.active=!variant || variant==4?13:9;
    if(action==Action::Signature)f.halo_target=f.p+glm::vec2(.78f*f.facing,0);
    if(action==Action::Special && variant==3)for(auto& o:s.objects)
      if(o.source_profile==f.profile && o.kind==Object::Kind::Wave && o.pressure==3 && o.life>0 && &s.fighters[o.owner]==&f)f.option=1;
  }
  if(p.id=="f29"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.chain=45;m={variant==2?5:4,3,21,1.07f,{variant==2?3.f:1.5f,variant==2?5.f:1.f,variant==2?8.f:1.f,32}};}
    if(action==Action::Tilt && in.x){f.slope=in.y;variant=0;m={8,4,29,1.38f,{7,5,8,37}};}
    if(action==Action::Tilt && variant==1)m.active=8;
    if(action==Action::Heavy)m.active=variant==1?19:variant==2?5:10,m.reach=variant==2?2.26f:1.51f;
    if(action==Action::Air && variant==1)m.active=8;
    if(action==Action::Air && !variant)m.reach=1.79f;
    if(action==Action::Grab){
      if(!f.grounded){action=Action::Air;variant=5;m={8,7,39,2.74f,{5,5,8,38}};}
      else m.reach=2.14f;
    }
    if(action==Action::Signature)f.halo_target=f.p+glm::vec2(.77f*f.facing,0);
  }
  if(p.id=="f27"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){variant=f.jab=f.chain=0;m={4,20,32,1.29f,{1,0,0,0}};}
    if(action==Action::Tilt){m.active=!variant?13:7;m.total=variant?29:34;m.reach=1.36f;}
    if(action==Action::Heavy)m.active=variant==1?11:variant==2?10:5;
    if(action==Action::Air){if(variant==1 || variant==2)m.start=7;m.active=9;m.reach=1.28f;}
  }
  if(p.id=="f25e"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.jab=f.chain=variant=0;m={4,4,21,1.46f,{6.5f,6,8,36}};}
    if(action==Action::Dash)m.reach=1.59f,m.impact.damage=12;
    if(action==Action::Tilt)m={8,6,29,1.56f,{variant==2?9.f:variant==1?10.45f:10.925f,5,8,variant==1?79.f:34.f}};
    if(action==Action::Heavy)m.reach=1.76f,m.active=variant==2?11:variant==1?13:6;
    if(action==Action::Air)m.reach=1.54f,m.active=variant?7:9;
  }
  if(p.id=="f21e"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){f.jab=variant?0:1;f.chain=variant?0:44;m={variant?5:4,4,21,1.46f,{variant?4.75f:3.325f,variant?6.f:1.f,variant?8.f:1.f,36}};}
    if(action==Action::Dash)m.reach=1.59f,m.impact.damage=10.925f;
    if(action==Action::Tilt)m={8,7,29,1.56f,{variant==2?8.5f:11.f,5,8,variant==1?79.f:34.f}};
    if(action==Action::Heavy)m.reach=1.76f,m.active=variant==2?11:6;
    if(action==Action::Air)m.reach=1.54f,m.active=variant?7:9;
  }
  if(p.id=="f20"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){
      f.chain=45;
      m=variant==2?Move{3,20,31,1.21f,{.3f,0,0,0}}:Move{4,3,21,1.16f,{1.5f,1,1,21}};
    }
    if(action==Action::Heavy)m.active=8;
    if(action==Action::Tilt && variant==1)m.active=8;
    if(action==Action::Air){
      m.active=variant==1?16:!variant?13:9;
      if(variant==1)m.start=8;
    }
  }
  if(p.id=="f18"){
    f.power=f.option=0;
    if(action==Action::Jab){
      m.start=variant==2?5:4;m.reach=1.14f;f.chain=43;
      m.impact=variant==2?Impact{4.704f,5,8,48}:Impact{variant?1.764f:2.94f,1,1,25};
    }
    if(action==Action::Heavy && variant==2)m.active=11;
    if(action==Action::Air && variant==1)m.start=8,m.active=11;
    if(action==Action::Air && variant==2)m.active=9;
  }
  if(p.id=="f16"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){
      f.chain=45;
      m=variant==2?Move{3,20,31,1.22f,{.3f,0,0,0}}:Move{variant?4:3,3,variant?18:17,1.12f,{variant?1.6f:2.f,1,1,21}};
    }
    if(action==Action::Dash)m={5,10,32,1.28f,{7,5,7,43}};
    if(action==Action::Tilt)m={5,variant==1?9:4,variant==1?29:24,1.26f,{variant==2?4.5f:3.f,4,6,variant==1?78.f:43.f}};
    if(action==Action::Heavy)m={variant?11:12,variant==1?5:variant?8:10,variant?42:44,1.5f,{5,7,10,variant==1?79.f:42.f}};
    if(action==Action::Air)m={variant==4?15:variant==1?5:variant?4:3,variant==3?11:13,variant==4?46:variant==3?35:32,1.32f,{10,5,8,variant==3?81.f:variant==4?270.f:36.f}};
    if(action==Action::Special && variant==3){f.grounded=false;f.coyote=0;f.v={5.f*f.facing,4.f};}
    if(action==Action::Signature){f.halo_target=f.p;f.v.x=8.f*f.facing;}
  }
  if(p.id=="f15"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab){
      f.jab=variant?0:1;f.chain=variant?0:38;
      m.impact=variant?Impact{3.5f,5,7,35}:Impact{2,1,1,18};
    }
    if(action==Action::Tilt && variant==1)m.active=21,m.total=36;
    if(action==Action::Air)m.total=variant?42:36;
    if(action==Action::Heavy || action==Action::Dash || action==Action::Tilt || action==Action::Jab || action==Action::Air)m.active=std::max(m.active,3);
    if(action==Action::Signature)f.halo_target=f.p;
  }
  if(p.id=="f14"){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){
      f.jab=variant?0:1;f.chain=variant?0:38;
      m.impact=variant?Impact{7,5,8,35}:Impact{4,1,1,18};
    }
    if(action==Action::Dash || action==Action::Tilt || action==Action::Heavy)m.active=16;
    if(action==Action::Air)m.active=15,m.total=variant?42:36;
    if(action==Action::Special && variant==2 && f.started_air)m.active=34,m.total=60;
    if(action==Action::Signature)f.halo_target=f.p+glm::vec2(f.facing*1.21f,.91f);
  }
  if(p.id=="f13"){
    f.power=f.option=f.slope=0;
    if(f.stored_light && fresh(in.attack,f.prev.attack) && !in.special){
      action=Action::Special;variant=3;m={7,1,29,0,{}};f.option=1;
    }else if(action==Action::Jab){
      f.jab=variant?0:1;f.chain=variant?0:38;
      m.impact=variant?Impact{3,5,7,35}:Impact{2,1,1,18};
    }
    if(action==Action::Heavy && in.x && in.y){variant=0;f.slope=in.y;m.impact=heavy.impact;}
    if(action==Action::Dash || action==Action::Heavy || action==Action::Tilt)m.active=14;
    if(action==Action::Heavy && variant==2)m.active=19,m.total=49;
    if(action==Action::Air)m.active=14,m.total=variant?42:36;
    if(action==Action::Special && variant==3 && !f.option && (!f.grounded || f.stored_light))return;
  }
  if(p.id=="f11"){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){m.total=21;m.impact=variant==2?Impact{5,5,8,35}:Impact{1.5f,1,1,18};}
    if(action==Action::Tilt || action==Action::Heavy){
      if(in.x && in.y){variant=0;f.slope=in.y;m.impact=action==Action::Tilt?tilt.impact:heavy.impact;}
      m.active=13;
    }
    if(action==Action::Dash)m.active=13;
    if(action==Action::Air){m.active=15;m.total=variant?42:36;}
  }
  if(p.id=="f10"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab)m.impact=variant==2?Impact{4,5,8,35}:Impact{variant?1.5f:2.f,1,1,18};
    if(action==Action::Dash || action==Action::Tilt || action==Action::Heavy)m.active=13;
    if(action==Action::Air)m.active=14,m.total=variant?42:36;
    if(action==Action::Heavy && !variant)m.reach=1.44f;
  }
  if(p.id=="f08"){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){m={4,4,18,.98f,{1.4f,0,0,0}};f.jab=f.chain=0;}
    if(action==Action::Tilt && in.x && in.y){variant=0;f.slope=in.y;m.impact=tilt.impact;}
    if(action==Action::Dash || action==Action::Heavy || action==Action::Tilt)m.active=14;
    if(action==Action::Heavy && variant==2)m.active=16,m.total=50;
    if(action==Action::Air){
      m.active=16;m.total=variant==1 || variant==2?43:variant?42:36;
    }
    if(action==Action::Special && variant==1)f.option=in.heavy;
    if(action==Action::Special && variant==2){f.slope=in.x;f.option=in.y;}
  }
  if(p.id=="f07"){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){
      if(variant<2)m.impact={variant?1.f:1.7f,1,1,18};
      else {m={4,16,24,1.13f,{.6f,0,0,0}};f.chain=f.jab=0;}
    }
    if(action==Action::Tilt && in.x && in.y){variant=0;f.slope=in.y;m.impact=tilt.impact;}
    if(action==Action::Dash || action==Action::Heavy || action==Action::Tilt)m.active=14;
    if(action==Action::Air){
      m.active=variant==4?19:variant==1?17:15;
      m.total=variant==4?47:variant==1?43:variant?42:36;
    }
  }
  if(p.starfloat){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){
      if(variant<2)m.impact={variant?1.6f:1.8f,1,1,18};
      else {m={4,16,24,1.13f,{.2f,0,0,0}};f.chain=f.jab=0;}
    }
    if(action==Action::Dash || action==Action::Heavy || action==Action::Tilt)m.active=14;
    if(action==Action::Air)m.active=variant==4?16:15,m.total=variant==4?47:variant?42:36;
    if(action==Action::Special){
      if(!variant && f.stored_light)f.option=1;
      if(variant==1)m.reach=1.61f;
    }
  }
  if(p.flutter){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){f.jab=1-variant;m.impact.damage=variant?4:3;}
    if(action==Action::Dash || action==Action::Heavy || action==Action::Tilt)m.active=11;
    if(action==Action::Grab)m.total=34;
    if(action==Action::Air){m.active=variant==4?25:14;if(variant==4)m.total=47;}
  }
  if(p.id=="f04"){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){f.jab=1-variant;m.impact.damage=variant?8:3;}
    if(action==Action::Grab){
      if(!f.grounded){action=Action::Air;variant=5;m={7,13,42,3.15f,{2.5f,4,6,32}};}
      else m={7,10,34,3.12f,{}};
    }
    if(action==Action::Dash)m.active=11;
    if(action==Action::Tilt || action==Action::Heavy){
      if(in.x){variant=0;f.slope=in.y;m.impact.angle=36+11*in.y;}
      m.active=action==Action::Heavy && variant==1?17:10;
    }
    if(action==Action::Air && variant!=5)m.active=variant==1?17:13;
    if(action==Action::Signature)m={12,53,87,9.35f,{1,0,0,0}};
    if(action==Action::Special){
      if(variant==1)f.option=!f.prev.x && !in.walk;
      if(variant==2)m.active=f.started_air?34:25;
    }
  }
  if(p.kong){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab){f.jab=1-variant;m.impact.damage=variant?6:4;if(variant)m.impact.angle=68;}
    if(action==Action::Dash)m.active=12;
    if(action==Action::Tilt){
      if(in.x){variant=0;f.slope=in.y;m.impact={8,5,8,36};}
      m.active=8;
    }
    if(action==Action::Air)m.active=13;
    if(action==Action::Heavy)m.active=9;
    if(action==Action::Special && variant==2){m.active=f.started_air?40:25;m.total=f.started_air?60:57;}
    if(action==Action::Special && variant==3 && f.started_air)m.active=9;
  }
  if(p.mario){
    f.power=f.slope=f.option=0;
    if(action==Action::Jab)m.impact.damage=!variant?2.2f:variant==1?1.7f:4.f;
    if(action==Action::Dash)m.active=11,m.total=36;
    if(action==Action::Tilt)m.active=8,m.total=28;
    if(action==Action::Heavy)m.active=variant==2?10:6;
    if(action==Action::Air)m.active=variant==4?16:12,m.total=variant?42:36;
    if(action==Action::Special && variant==2){m.active=13;m.reach=1.34f;}
    if(action==Action::Special && !variant)m.impact.damage=5;
    if(action==Action::Signature)m={24,43,88,6.28f,{2,0,0,0}};
  }
  if(p.id=="f78"){
    f.power=f.option=f.slope=0;f.sky.octa=false;f.sky.guard=0;
    if(action==Action::Jab)m.impact.damage=!variant?2.5f:variant==1?2.f:4.f;
    if(action==Action::Dash)m.active=11,m.total=41;
    if(action==Action::Tilt)m.active=12;
    if(action==Action::Heavy)m.active=13;
    if(action==Action::Air)m.active=14,m.total=variant==4?55:41;
    if(action==Action::Special){
      if(!variant && (f.sky.flight || f.sky.burst))return;
      if(variant==1 && f.sky.surge)return;
      if(variant==2)f.sky.axis=glm::normalize(glm::vec2(float(in.x),1));
    }
  }
  if(p.id=="f77"){
    auto& w=f.bench;f.option=f.power=0;w.action_tool=-1;
    if(action==Action::Jab){variant=f.jab=f.chain=0;m.total=17;}
    if(action==Action::Grab)m.total=37;
    if(action==Action::Dash){m.active=11;m.total=41;}
    if(action==Action::Air){
      m.active=11;m.total=variant==4?55:variant?41:34;
      if(variant==4 && (!w.stock[3] || w.anvil))return;
    }
    if(action==Action::Tilt && variant==2){m.active=19;m.total=42;}
    if(action==Action::Heavy && variant){m.active=variant==1?31:19;m.total=variant==1?66:55;}
    if(action==Action::Jab || (action==Action::Tilt || action==Action::Heavy || action==Action::Air) && !variant)w.action_tool=0;
    if(action==Action::Dash || action==Action::Air && (variant==1 || variant==2) || action==Action::Heavy && variant==1)w.action_tool=1;
    if(action==Action::Tilt && variant==1 || action==Action::Air && variant==3)w.action_tool=2;
    if(w.action_tool>=0){
      w.used=w.durability[w.action_tool]>0?w.level:-1;
      if(w.used==3)m.total=std::max(m.start+m.active+2,m.total-5);
    }
    if(action==Action::Special){
      if(!variant){
        if(!f.grounded){f.option=2;m.start=6;m.total=19;}
        else if(w.bench_hp>0 && glm::length(w.table-f.p)<1.35f){f.option=1;m.start=14;m.total=31;}
      }
      if(variant==1 && (!w.stock[3] || w.cart_ticks))return;
      if(variant==3 && w.fuse){f.option=3;m.start=8;m.total=32;}
    }
  }
  if(p.id=="f76"){
    f.option=f.power=f.slope=0;
    if(action==Action::Jab)m.impact.damage=!variant?2.5f:variant==1?2:5.5f;
    if(action==Action::Tilt){m.active=10;if(!variant)m.total=37;}
    if(action==Action::Dash)m.active=12;
    if(action==Action::Heavy)m.active=13;
    if(action==Action::Air)m.active=11;
    if(action==Action::Special && variant==2)f.option=f.started_air;
    if(action==Action::Special && variant==1 && in.heavy){f.slope=1;m.start=17;m.total=47;}
    if(action==Action::Special && !variant && !f.grounded){f.option=1;m.start=6;}
    if(action==Action::Special && variant==3 && f.arms[1].tick)return;
  }
  if(p.id=="f75"){
    f.option=f.power=f.slope=0;f.halo_target={};
    if(action==Action::Jab)m.impact.damage=!variant?1.5f:variant==1?2:4.5f;
    if(action==Action::Tilt)m.impact.damage=!variant?11:variant==1?10:8;
    if(action==Action::Dash)m.active=8;
    if(action==Action::Heavy){
      if(in.x){variant=0;f.slope=in.y;m.impact.angle=30+in.y*13.f;}
      m.active=variant?13:6;if(variant==2)m.total=51;
    }
    if(action==Action::Air){m.active=variant==0?13:10;m.total=variant==4?47:41;if(variant==4)m.start=15;}
  }
  if(p.id=="f74"){
    f.command=command;f.strong_input=false;f.option=f.power=f.slope=0;
    if(action==Action::Jab){m.impact.damage=!variant?3:variant==1?1:7;m.active=variant==1?4:3;}
    if(action==Action::Dash)m.active=13;
    if(action==Action::Air)m.active=12;
    if(action==Action::Tilt)m.impact.damage=!variant?12:variant==1?11:3;
    if(action==Action::Heavy){m.active=9;m.impact.damage=!variant?18:variant==1?16:12;}
    if(action==Action::Special){
      if(variant==1 && !command && in.x*f.facing<0)f.command=8;
      if(f.command==2 || f.command==8)m={10,11,54,2.23f,{3,0,0,0}};
      if(f.command==5)m={18,18,64,4.73f,{26,11,16,68}};
      if(f.command==6)m={11,20,70,1.75f,{5,0,0,0}};
    }
  }
  if(p.id=="f73"){
    f.option=f.power=f.slope=f.wing_ticks=0;
    if(action==Action::Jab){m.impact.damage=variant==2?3.7f:2.2f;m.start=4;m.total=variant==2?29:21;}
    if(action==Action::Tilt){m.start=8;m.active=10;m.total=32;}
    if(action==Action::Dash){m.start=8;m.active=12;m.total=41;}
    if(action==Action::Heavy){m.start=17;m.active=variant==1?22:6;m.total=variant==1?51:47;}
    if(action==Action::Air){m.start=!variant?6:variant==1?14:10;m.active=!variant?22:12;m.total=41;}
    if(action==Action::Special && variant==1 && !f.feathers){f.option=-1;m.total=42;cue(s,"ui_reject");}
    if(action==Action::Special && variant==3)for(auto& obj:s.objects)
      if(obj.source_profile==f.profile && obj.owner==int(&f-s.fighters.data()) && obj.kind==Object::Kind::Wave && obj.pressure==3)return;
  }
  if(p.id=="f72"){
    f.spell=-1;f.option=f.slope=f.power=f.cursor=0;f.critical=false;
    if(action==Action::Jab)m.impact.damage=variant==2?4:3;
    if(action==Action::Air)m.active=11;
    if(action==Action::Tilt && !variant)m.active=9;
    if(action==Action::Heavy)f.critical=(random(s)%8)==0;
    if(action==Action::Special && variant==3){
      for(int i=0;i<4;++i){
        int pick;
        do{pick=random(s)%21;}while((pick==18 && !f.heals) || std::find(f.selection.begin(),f.selection.begin()+i,pick)!=f.selection.begin()+i);
        f.selection[i]=pick;
      }
    }
  }
  if(p.id=="f71"){
    f.option=f.power=f.slope=0;
    if(action==Action::Dash || action==Action::Tilt || action==Action::Air)m.active=14;
    if(action==Action::Special && variant==2)f.levin=f.spirit_ticks>0;
  }
  if(p.id=="f70"){
    f.option=f.slope=f.power=0;
    if(action==Action::Jab)m.impact.damage=variant==0?2.4f:variant==1?2.2f:4.4f;
    if(action==Action::Tilt && !variant)m.active=10;
    if(action==Action::Heavy)m.active=11;
    if(action==Action::Dash)m.active=11;
    if(action==Action::Air)m.active=variant?10:17;
    if(action==Action::Special && variant==1 && f.stored_light)f.option=1;
  }
  if(p.id=="f69"){
    f.power=f.option=f.slope=0;
    if(action==Action::Jab)m.impact.damage=variant==0?2.5f:variant==1?2.8f:6.7f;
    if(action==Action::Dash)m.active=12;
    if(action==Action::Air)m.active=12;
    if(action==Action::Heavy)m.impact.damage=17;
  }
  if(p.id=="f68"){
    f.option=f.power=f.slope=0;f.levin=false;f.chain_target=-1;
    if(action==Action::Jab){m.impact.damage=2;f.jab=0;variant=0;}
    if(action==Action::Heavy)m.active=variant==1?14:10;
    if(action==Action::Air)m.active=12;
    if(action==Action::Special && variant==1){
      f.levin=!f.prev.x;
      f.halo_target={0,0};
    }
  }
  if(p.id=="f67"){
    f.option=f.power=f.slope=0;f.levin=false;f.chain_target=-1;
    if(action==Action::Jab)m.impact.damage=variant==2?7:2.5f;
    if(action==Action::Dash)m.active=13;
    if(action==Action::Tilt)m.active=variant==2?12:9;
    if(action==Action::Heavy)m.active=variant==1?16:7;
    if(action==Action::Air)m.active=13;
    if(action==Action::Special && variant==1 && f.ejected){cue(s,"ui_reject");return;}
  }
  if(p.relic()){
    f.option=f.power=f.slope=0;f.levin=false;
    if(action==Action::Jab){
      m.impact.damage=2;
      if(variant==2)m={4,17,34,2.23f,{1,0,0,0}};
    }
    if(action==Action::Dash)m={8,21,46,1.82f,{1.7f,0,0,0}};
    if(action==Action::Tilt && variant==2)m={8,21,41,1.74f,{5,0,0,0}};
    if(action==Action::Air && !variant)m={6,19,36,1.82f,{1,0,0,0}};
    if(action==Action::Air && variant==4){m.active=14;m.reach=1.55f;}
    if(action==Action::Special && variant==1)f.levin=!f.prev.x && in.x;
  }
  if(p.id=="f65"){
    f.option=f.power=f.slope=0;f.levin=false;f.started_air=!f.grounded;
    if(action==Action::Jab)m.impact.damage=variant==2?5:variant?1.5f:2;
    if(action==Action::Dash)m.impact.damage=13.5f;
    if(action==Action::Heavy)m.impact.damage=variant==0?20:variant==1?17:16;
    if(action==Action::Air){m.active=variant==1?13:10;m.total=std::max(m.total,m.start+m.active+8);}
  }
  if(p.id=="f64"){
    f.option=0;f.power=0;f.levin=false;
    if(action==Action::Jab)m.impact.damage=variant==2?3.5f:2;
    if(action==Action::Dash){m.impact.damage=8;m.active=10;}
    if(action==Action::Tilt){m.impact.damage=variant==0?10:variant==1?6:3;if(variant==2)m.active=9;}
    if(action==Action::Air)m.active=11;
    if(action==Action::Heavy){
      m.active=variant==2?13:10;
      f.levin=f.uses[0]>=10;
      if(f.levin)f.uses[0]-=10;
    }
    if(action==Action::Special){
      if(!variant && f.uses[0]==0){f.option=1;m={10,1,120,0,{}};}
      if(variant==3 && f.uses[0]<25){cue(s,"ui_reject");return;}
      if(variant==1)f.levin=f.uses[0]>0;
    }
  }
  if(p.id=="f63"){
    f.option=f.slope=f.power=0;
    if(action==Action::Jab)m.impact.damage=variant==2?2.2f:1.4f;
    if(action==Action::Dash)m={9,11,38,1.48f,{10,7,9,42}};
    if(action==Action::Tilt){
      if(!variant)m={7,28,47,1.61f,{3,0,0,0}};
      if(variant==1)m={7,10,32,1.54f,{1.5f,0,0,0}};
    }
    if(action==Action::Air){
      m.active=variant==1?23:variant==4?29:17;m.total=variant==1?47:variant==4?56:39;
      if(variant==4)f.v.y=2.1f;
    }
    if(action==Action::Heavy)m.active=variant==2?15:10;
    if(action==Action::Special && variant==1 && f.started_air){
      if(f.skid>=2 || (f.skid && !f.ejected))return;
      ++f.skid;f.ejected=false;f.reverse=f.prev.y<0;
    }
    if(action==Action::Signature){
      f.art_time=195;f.halo_target.x=0;f.chain_target=-1;
      for(auto& other:s.fighters)if(enemy(f,other))other.slow=195;
      m={1,1,9,0,{0,0,0,0}};
    }
  }
  if(p.id=="f62"){
    f.option=f.slope=f.power=0;f.chain_target=-1;
    if(action==Action::Jab)m.impact.damage=variant==2?3:2;
    if(action==Action::Dash)m={7,21,45,1.6f,{2,0,0,0}};
    if(action==Action::Tilt){m.active=9;m.impact.damage=variant==0?10.5f:variant==1?9.f:7.5f;}
    if(action==Action::Air){
      m.active=variant==4?32:11;m.total=variant==4?59:m.total;
      if(variant==4)f.v.y=1.8f;
    }
    if(action==Action::Heavy && variant==1)m.reach=1.43f;
    if(action==Action::Special && variant==1 && f.grounded){
      f.grounded=false;f.v.y=3.4f;f.coyote=0;
    }
  }
  if(p.id=="f61"){
    f.started_air=!f.grounded;f.levin=false;f.option=0;f.slope=0;
    if(action==Action::Jab)m.impact.damage=variant==0?2.5f:variant==1?2.f:3.5f;
    if(action==Action::Dash)m={9,13,41,1.72f,{11,6,10,49}};
    if(action==Action::Tilt){
      m.impact.damage=variant==0?11:variant==1?8:6;
      if(variant==2)f.v.x=6*f.facing;
    }
    if(action==Action::Heavy){
      m.active=variant==0?17:variant==1?12:9;
      m.total=std::max(m.total,m.start+m.active+17);
    }
    if(action==Action::Air)m.active=variant==4?19:10;
    if(action==Action::Signature)f.chain_target=-1;
    if(action==Action::Special){
      f.levin=f.art_time>0;
      if(f.levin){f.art_time=0;f.halo_target.x=0;}
      if(variant==1)f.option=f.levin?2:0;
    }
  }
  if(p.id=="f57") {
    if(action==Action::Jab)m.impact.damage=variant==0?2.f:variant==1?1.5f:5;
    if(action==Action::Tilt)m.active=7;
    if(action==Action::Air)m.active=variant>=3?10:7;
    if(action==Action::Heavy)m.active=variant==2?21:10;
    if(action==Action::Signature)f.chain_target=-1;
  }
  if(p.id=="f56") {
    f.levin=false;
    if(action==Action::Special && !f.uses[variant+1]) {cue(s,"ui_reject");return;}
    if(action==Action::Jab){
      if(variant==2 && !f.uses[2]) {f.chain=0;f.jab=0;cue(s,"ui_reject");return;}
      if(variant==2 && --f.uses[2]==0)f.restore[2]=720;
      m.impact.damage=variant==0?2.f:variant==1?1.5f:5.f;
    }
    if(action==Action::Dash)m.impact.damage=10;
    if(action==Action::Tilt)m.impact.damage=variant?6.f:7.5f;
    if(action==Action::Air || action==Action::Heavy) {
      f.levin=f.uses[0]>0 && (action==Action::Heavy || !in.walk);
      if(f.levin && --f.uses[0]==0)f.restore[0]=600;
      m.active=9;
    }
  }
  if(p.id=="f55") {
    if(action==Action::Jab)m.impact.damage=variant==2?4:2;
    if(action==Action::Dash){m.active=13;m.total=40;}
    if(action==Action::Tilt)m.impact.damage=variant==0?8:variant==1?6.5f:6;
    if(action==Action::Heavy)m.active=12;
    if(action==Action::Air){m.active=variant==4?13:10;m.impact.damage=variant==1?7.65f:variant==2?11.8f:10;}
    if(action==Action::Special && variant==1) {
      for(int k=0;k<19;++k) f.trail[k]={.151f*(k+1)*f.facing,0};
    }
    if(action==Action::Signature) f.halo_target=f.p;
  }
  if(p.id=="f54") {
    if(action==Action::Jab) {m.impact.damage=variant==0?3.f:variant==1?.6f:3.5f;if(variant==1)m.impact={.6f,0,0,0};}
    if(action==Action::Dash) m.impact.damage=11;
    if(action==Action::Tilt) {m.active=variant==1?16:variant==0?9:5;m.total=37;}
    if(action==Action::Air) {m.impact.damage=variant==1?10:variant==2?12:11;m.active=variant==3?16:variant?6:19;}
    if(action==Action::Heavy) {m.active=10;if(variant==1)m.reach=.81f;}
    if(action==Action::Special && variant==2) f.halo_target={0,1};
  }
  if (p.id=="f53") {
    if(action==Action::Jab) {m.impact.damage=variant==0?1.7f:variant==1?1.8f:1.f;if(variant==2)m.active=5;}
    if(action==Action::Dash) m.impact.damage=11;
    if(action==Action::Tilt) m.impact.damage=variant==1?10:variant?14:13;
    if(action==Action::Heavy) m.active=variant==2?11:19;
    if(action==Action::Air) {m.active=variant==3?19:7;m.impact.damage=!variant?10:variant==1?8:variant==2?13:variant==4?15:1.7f;}
    if(action==Action::Special && variant==1 && f.option==2) f.reverse=!in.walk && !f.prev.x;
  }
  if (p.id=="f52") {
    if (action==Action::Dash) m.impact.damage=10;
    if (action==Action::Tilt) {m.start=7;m.active=5;m.total=29;m.impact.damage=variant==0?12:variant==1?7:8;}
    if (action==Action::Heavy) m.active=variant==1?13:10;
    if (action==Action::Air) {
      m.active=variant==1?9:variant==4?11:7;
      m.impact.damage=variant==0?8:variant==2?14:16;
    }
    if (action==Action::Special && variant==1 && f.option==2) f.reverse=!in.walk && !f.prev.x;
  }
  if (p.id=="f51") {
    if (action==Action::Jab) m.impact.damage=variant==0?1.8f:variant==1?1.f:2.f;
    if (action==Action::Dash) m.impact.damage=11;
    if (action==Action::Tilt) {
      f.slope=in.x?in.y:0;if (in.x) variant=0;
      m.start=7;m.active=5;m.total=29;
      m.impact.damage=variant==1?6.f:f.slope>0?8.5f:f.slope<0?8.3f:8.f;
      if (in.x) m.impact.angle=34;
    }
    if (action==Action::Heavy) m.impact.damage=variant==0?18:variant==1?14:13;
    if (action==Action::Air) {
      m.active=variant==1?8:7;
      m.impact.damage=variant==0?10:variant==1?5:variant==2?12:variant==3?9:13;
    }
  }
  if (p.id=="f50") {
    if (action==Action::Jab) m.impact.damage=variant==2?3:2;
    if (action==Action::Dash) m.impact.damage=8;
    if (action==Action::Tilt) {m.start=7;m.active=5;m.total=29;m.impact.damage=variant==0?7.3f:variant==1?4.5f:4.f;}
    if (action==Action::Heavy) {m.active=variant==1?11:5;m.impact.damage=variant==2?13:14;}
    if (action==Action::Air) {
      m.active=variant==3?11:variant==2?9:7;
      m.impact.damage=variant==0?11:variant==1?14:8;
    }
  }
  if (p.id=="f22") {
    if (action==Action::Grab && !f.grounded) {
      action=Action::Air;variant=5;m={7,6,34,1.68f,{4,4,6,36}};
    }
    if (action==Action::Jab) m.impact.damage=variant==0?2.f:variant==1?1.5f:3.5f;
    if (action==Action::Tilt) {m.start=7;m.active=5;m.total=29;}
    if (action==Action::Dash) m.impact.damage=11;
    if (action==Action::Tilt) m.impact.damage=variant==0?12:variant==1?8:10;
    if (action==Action::Heavy) m.active=variant==1?13:10;
    if (action==Action::Air) m.active=variant==1||variant==2?10:7;
    if (action==Action::Special && variant==2 && f.grounded) m.active=31;
    if (action==Action::Special && variant==1 && in.x && !f.prev.x && !in.walk) m.impact.damage=13.2f;
  }
  if (action != Action::Special && action != Action::Signature) {
    m.start = int(std::ceil(m.start * p.tempo));
    m.total = int(std::ceil(m.total * p.tempo));
  }
  if(p.id=="f03"){
    f.startedAir=!f.grounded;f.f03.tilt=in.y;f.f03.bounce=0;f.f03.second=false;
    if(action==Action::Jab){f.jab=f.chain=variant=0;m={7,2,23,1.86f,{3,0,0,0}};}
    if(action==Action::Tilt){Move a[]={{15,5,39,2.04f,{13,7,11,39}},{8,5,35,1.78f,{11,6,8,84}},{10,2,30,1.85f,{9,7,7,76}}};m=a[variant];}
    if(action==Action::Dash)m={20,4,56,2.03f,{14,6,10,55}};
    if(action==Action::Heavy){Move a[]={{17,2,50,2.16f,{7,1,2,36}},{10,36,77,1.87f,{4,0,0,0}},{12,14,56,2.04f,{17,8,12,35}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{7,25,38,1.45f,{11,6,8,45}},{16,10,51,1.96f,{8,0,0,0}},{6,12,30,1.49f,{5,0,0,0}},{11,30,59,1.57f,{15,7,10,84}},{14,51,79,1.32f,{18,7,10,-76}}};m=a[variant];}
    if(action==Action::Grab){
      bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;
      m={pivot?10:dash?9:6,2,pivot?37:dash?42:34,1.15f,{}};
    }
    if(action==Action::Special){
      f.f03.fast=in.x!=f.prev.x;
      if(variant==2&&f.startedAir)m={8,42,79,1.84f,{4,0,0,0}};
      if(variant==3||variant==1){
        f.f03.trigger=false;
        for(auto& o:s.objects)if(o.owner>=0&&o.life>0&&from_kit(s,o,"f03")){
          if(variant==1&&o.prop==2&& &s.fighters[o.owner]==&f)return;
          if(variant==3&&o.prop==3&& &s.fighters[o.target]==&f){if(o.wait==1&&o.target!=o.owner)return;f.f03.trigger=true;m.start=12;}
        }
      }
    }
    if(action==Action::Signature)m={24,2,76,38,{35,14,18,32}};
  }
  if(p.id=="f09"){
    if(action==Action::Special){
      f.startedAir=!f.grounded;for(auto& n:f.f09.cyclones)n=0;f.f09.taps=0;f.f09.impactHit=false;f.f09.rare=false;
      if(variant==1){f.f09.rare=random(s)%10==0;if(!f.grounded)m.total=79;}
      if(variant==2&&!f.grounded){m.start=6;m.active=18;}
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={2,2,18,1.31f,{2,0,0,0}};}
    if(action==Action::Tilt){Move a[]={{5,3,32,1.53f,{9,5,7,41}},{5,6,27,1.32f,{6,5,8,87}},{5,4,13,1.33f,{5,5,6,74}}};m=a[variant];}
    if(action==Action::Dash)m={4,22,47,1.51f,{2,0,0,0}};
    if(action==Action::Heavy){if(in.x)variant=0;Move a[]={{12,2,41,1.56f,{15,9,12,41}},{9,5,39,1.37f,{14,9,12,88}},{6,10,37,1.48f,{15,8,10,29}}};m=a[variant];if(!variant)m.impact.angle+=in.y*13.f;}
    if(action==Action::Air){Move a[]={{3,29,44,1.42f,{12,6,8,48}},{7,4,23,1.43f,{8,5,7,39}},{6,8,44,1.54f,{14,7,10,39}},{5,7,26,1.43f,{11,6,8,79}},{10,5,28,1.34f,{10,7,9,-78}}};m=a[variant];}
    if(action==Action::Grab){
      bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;f.f09.airGrab=!f.grounded;
      if(f.f09.airGrab)m={14,0,52,0,{}};else m={pivot?17:dash?16:14,pivot?8:7,pivot?49:dash?51:47,2.72f,{}};
    }
  }
  if(p.id=="f12"){
    if(action==Action::Special){
      f.startedAir=!f.grounded;f.f12.rollSpeed=0;f.f12.aim=0;f.f12.reversal=0;f.f12.bounced=false;
      if(variant==2&&f.recovered&&!f.grounded)return;
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={5,2,16,1.14f,{3,0,0,0}};}
    if(action==Action::Tilt){Move a[]={{7,4,24,1.39f,{10,5,7,41}},{9,5,24,1.31f,{9,5,8,87}},{10,3,30,1.33f,{10,5,6,74}}};m=a[variant];}
    if(action==Action::Dash)m={5,16,39,1.34f,{12,6,8,44}};
    if(action==Action::Heavy){Move a[]={{16,9,49,1.54f,{16,9,12,41}},{16,4,45,1.31f,{15,9,12,88}},{14,3,48,1.39f,{11,8,10,29}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{6,25,43,1.39f,{11,6,8,48}},{8,13,36,1.43f,{9,5,7,39}},{10,2,35,1.49f,{13,7,10,39}},{9,13,39,1.38f,{9,6,8,79}},{7,26,52,1.34f,{2,4,5,68}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?10:dash?9:6,2,pivot?34:dash?39:32,1.18f,{}};}
  }
  if(p.id=="f13e"){
    if(action==Action::Special){
      if(variant==3&&(!f.grounded||f.f13e.root))return;
      f.startedAir=!f.grounded;f.f13e.waitHit=0;
      if(variant==1){f.f13e.tool=f.dash_frames||!f.prev.x;if(!f.grounded)m.total=87;}
      if(variant==2){f.f13e.open=false;f.recovered=true;}
      f.f13e.hover=0;
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={2,1,27,1.21f,{2,0,0,0}};}
    if(action==Action::Tilt){Move a[]={{7,9,36,1.65f,{7,5,7,41}},{9,5,37,1.45f,{8,5,8,87}},{8,2,23,1.36f,{7,5,6,74}}};m=a[variant];}
    if(action==Action::Dash)m={6,14,37,1.48f,{4,0,0,0}};
    if(action==Action::Heavy){
      if(in.x)variant=0;
      f.f13e.tool=in.y;
      Move a[]={{15,3,45,1.87f,{in.y>0?18.f:in.y<0?13.5f:15.f,9,12,in.y>0?58.f:in.y<0?25.f:39.f}},{14,7,44,1.45f,{17,9,12,88}},{6,26,54,1.54f,{3,7,9,38}}};m=a[variant];
    }
    if(action==Action::Air){Move a[]={{5,15,48,1.48f,{13,6,8,58}},{16,5,57,1.59f,{15,6,10,39}},{6,8,53,1.55f,{12,6,9,39}},{10,10,45,1.55f,{4,0,0,0}},{12,20,38,1.46f,{5,6,8,79}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?10:dash?9:6,2,pivot?39:dash?44:36,1.33f,{}};}
  }
  if(p.id=="f17"){
    if(action==Action::Special){
      for(auto& tick:f.f17.spinTicks)tick=0;f.startedAir=!f.grounded;f.f17.warpX=in.x;f.f17.warpY=1;
      if(variant==3)for(auto& o:s.objects)if(o.owner==int(&f-&s.fighters[0])&&o.prop==3&&o.life>0){if(!o.mark&&!o.wait&&o.age>=15)o.wait=1;return;}
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={4,4,24,1.43f,{2.5f,0,0,0}};}
    if(action==Action::Tilt){Move a[]={{12,2,36,1.71f,{11.5f,6,10,38}},{7,13,29,1.62f,{7.2f,4,6,87}},{5,7,21,1.44f,{5.5f,4,5,74}}};m=a[variant];}
    if(action==Action::Dash)m={6,7,35,1.56f,{12,6,9,55}};
    if(action==Action::Heavy){Move a[]={{16,9,49,1.68f,{13,10,13,41}},{9,26,63,1.42f,{5,9,12,88}},{5,10,37,1.64f,{12,9,12,33}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{6,18,50,1.52f,{5,6,8,58}},{6,5,49,1.68f,{4,6,9,39}},{6,5,49,1.72f,{4,7,10,39}},{14,6,54,1.6f,{17,6,9,82}},{14,11,44,1.56f,{16,7,11,-84}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?14:dash?13:10,2,pivot?42:dash?47:39,1.36f,{}};}
  }
  if(p.id=="f19"){
    if(action==Action::Special){
      f.startedAir=!f.grounded;f.f19.smashB=in.x&&!f.prev.x;f.f19.leg=0;f.f19.vector={in.x,1};f.f19.struck=false;
      if(variant==1&&f.startedAir)m.total=86;
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={2,2,16,1.02f,{1.2f,1,1,45}};}
    if(action==Action::Tilt){Move a[]={{5,8,24,1.27f,{8,7,9,37}},{7,8,23,1.17f,{5,4,6,89}},{7,2,18,1.28f,{6,4,5,71}}};m=a[variant];}
    if(action==Action::Dash)m={6,10,34,1.21f,{8,6,8,59}};
    if(action==Action::Heavy){Move a[]={{16,18,53,1.48f,{8,9,12,41}},{9,3,40,1.21f,{14,10,12,88}},{8,17,50,1.31f,{8,8,11,36}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{3,25,39,1.17f,{7,6,8,58}},{10,14,39,1.28f,{3.5f,6,9,39}},{5,27,54,1.26f,{2.5f,7,10,39}},{4,6,26,1.25f,{4,5,5,82}},{14,13,47,1.16f,{13,7,11,-81}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?9:dash?8:6,2,pivot?36:dash?39:31,1.04f,{}};}
  }
  if(p.id=="f21"){
    if(action==Action::Special){
      f.startedAir=!f.grounded;f.f21.counter=false;f.f21.chainStep=1;f.f21.branch=0;f.f21.queue=-1;f.f21.sweep=0;
      if(variant==1&&f.startedAir)m.total=29;
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={5,2,25,1.65f,{3,1,1,69}};}
    if(action==Action::Tilt){Move a[]={{8,4,33,1.78f,{9,6,10,38}},{6,7,33,1.65f,{6,6,8,83}},{7,2,23,1.78f,{7,4,6,28}}};m=a[variant];}
    if(action==Action::Dash)m={13,4,49,1.58f,{13,6,9,55}};
    if(action==Action::Heavy){Move a[]={{10,4,51,1.96f,{13,10,13,41}},{13,5,58,1.66f,{13,9,12,88}},{6,18,55,1.79f,{8,7,11,33}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{6,16,49,1.69f,{7,6,8,58}},{6,3,37,1.76f,{8,6,9,39}},{7,5,39,1.68f,{9,7,10,39}},{5,5,45,1.67f,{9.5f,6,9,82}},{9,5,59,1.63f,{12,7,11,48}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?10:dash?9:6,2,pivot?37:dash?42:34,1.14f,{}};}
  }
  if(p.id=="f25"){
    if(action==Action::Special){
      f.startedAir=!f.grounded;f.f25.counter=false;f.f25.chainStep=1;f.f25.branch=0;f.f25.queue=-1;f.f25.sweep=0;for(auto& x:f.f25.lastFire)x=0;if(variant==2)m.active=13;
      if(variant==1&&f.startedAir)m.total=29;
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={5,3,22,1.52f,{7.5f,4,6,69}};}
    if(action==Action::Tilt){Move a[]={{8,3,33,1.68f,{12.5f,6,10,38}},{6,6,38,1.55f,{12,6,8,83}},{7,2,21,1.58f,{11,4,6,28}}};m=a[variant];}
    if(action==Action::Dash)m={13,4,45,1.58f,{13,6,9,55}};
    if(action==Action::Heavy){Move a[]={{13,2,53,1.91f,{20,10,13,41}},{12,12,58,1.48f,{10,9,12,88}},{6,17,62,1.79f,{15,7,11,33}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{6,16,45,1.59f,{8.5f,6,8,58}},{10,3,29,1.66f,{11,6,9,39}},{8,3,35,1.58f,{12,7,10,39}},{5,8,41,1.56f,{9,6,9,82}},{16,2,51,1.53f,{15,7,11,-80}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?11:dash?10:7,2,pivot?39:dash?44:36,1.14f,{}};}
  }
  if(p.id=="f26"){
    f.f26.rapid=false;f.f26.spill=false;
    if(action==Action::Special){
      f.startedAir=!f.grounded;f.f26.pan=f.f26.repeat=f.f26.turn=f.f26.absorb=0;
      if(variant==1){
        int r=1+int(random(s)%(f.f26.previous?8:9));if(f.f26.previous&&r>=f.f26.previous)++r;
        f.f26.previous=f.f26.digit=r;
        Impact judge[]={{2,0,0,0},{4,3,4,38},{6,4,6,155},{8,4,7,45},{3,4,7,79},{12,9,13,18},{14,6,8,46},{13,4,0,90},{32,15,23,42}};
        m.impact=judge[r-1];m.active=r==5?12:8;
      }
      if(variant==3&&f.f26.oil==3){
        f.f26.spill=true;f.f26.pour=std::clamp(f.f26.liquid,16.f,48.f);m={2,6,49,2.05f,{f.f26.pour,9,15,39}};
      }
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={4,2,15,1.26f,{3,0,0,0}};}
    if(action==Action::Tilt){Move a[]={{8,13,37,1.64f,{10,6,9,38}},{10,13,33,1.4f,{7,5,7,80}},{6,3,42,1.44f,{9,8,9,29}}};m=a[variant];}
    if(action==Action::Dash)m={6,14,38,1.39f,{10,6,9,55}};
    if(action==Action::Heavy){Move a[]={{17,2,42,1.82f,{14,9,13,41}},{21,5,38,1.41f,{16,10,13,82}},{12,5,37,1.82f,{13,7,9,33}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{7,17,42,1.44f,{4,6,8,65}},{10,4,47,1.27f,{3,0,0,0}},{10,13,39,1.62f,{3,6,8,42}},{9,0,42,1.16f,{}},{12,27,49,1.24f,{11,6,10,-84}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?10:dash?9:6,2,pivot?37:dash?42:34,1.14f,{}};}
  }
  if(p.id=="f28"){
    f.f28.rapid=false; f.f28.swing=0;
    if(action==Action::Special){
      if(!variant)for(auto& o:s.objects)if(o.life>0&&o.prop==1&&o.owner>=0&& &s.fighters[o.owner]==&f)return;
      f.f28.aimPause=f.f28.turnPause=0;
      f.f28.mirror=variant==3&&f.f28.broken;
      m=p.specials[variant];if(!variant)m.total=f.grounded?46:43;if(f.f28.mirror)m.total=24;f.startedAir=!f.grounded;f.f28.rushX=0;f.f28.rushY=1;
      if(variant==1&&f.startedAir)m={19,18,104,1.35f,{9.f,6,9,80}};
    }
    if(action==Action::Jab){Move a[]={{4,2,25,1.16f,{2,0,0,0}},{5,2,29,1.26f,{2,0,0,0}},{3,1,31,1.53f,{4,5,8,50}}};m=a[variant];}
    if(action==Action::Tilt){Move a[]={{10,5,39,1.56f,{7,6,8,38}},{6,11,32,1.28f,{5,6,7,83}},{6,2,25,1.33f,{6,4,5,76}}};m=a[variant];}
    if(action==Action::Dash)m={7,3,38,1.55f,{11,6,9,65}};
    if(action==Action::Heavy){Move a[]={{10,13,54,1.79f,{10,9,13,41}},{6,13,51,1.43f,{8,8,12,87}},{5,16,40,1.80f,{12,6,9,32}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{4,22,54,1.39f,{4.5f,6,7,50}},{11,9,46,1.66f,{6,6,8,38}},{10,3,40,1.78f,{8,7,10,39}},{10,14,40,1.38f,{5,7,10,82}},{10,3,36,1.47f,{10,6,9,-86}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?10:dash?9:6,2,pivot?37:dash?42:34,1.14f,{}};}
  }
  if(p.id=="f28e"){
    f.f28e.rapid=false; f.f28e.swing=0;
    if(action==Action::Special){
      if(!variant)for(auto& o:s.objects)if(o.life>0&&o.prop==1&&o.owner>=0&& &s.fighters[o.owner]==&f)return;
      f.f28e.aimPause=f.f28e.turnPause=0;
      f.f28e.mirror=variant==3&&f.f28e.broken;
      m=p.specials[variant];if(!variant)m.total=f.grounded?46:43;if(f.f28e.mirror)m.total=24;f.startedAir=!f.grounded;f.f28e.rushX=0;f.f28e.rushY=1;
      if(variant==1&&f.startedAir)m={19,18,104,1.35f,{9.5f,6,9,30}};
    }
    if(action==Action::Jab){Move a[]={{4,2,25,1.16f,{2,0,0,0}},{5,2,29,1.26f,{2,0,0,0}},{3,1,31,1.53f,{4,5,8,50}}};m=a[variant];}
    if(action==Action::Tilt){Move a[]={{10,5,39,1.56f,{7,6,8,38}},{6,11,32,1.28f,{5,6,7,83}},{6,2,25,1.33f,{6,4,5,76}}};m=a[variant];}
    if(action==Action::Dash)m={7,3,38,1.55f,{11,6,9,65}};
    if(action==Action::Heavy){Move a[]={{10,13,54,1.79f,{10,9,13,41}},{6,13,51,1.43f,{8,8,12,87}},{5,16,40,1.80f,{12,6,9,32}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{4,22,54,1.39f,{4.5f,6,7,50}},{11,9,46,1.66f,{6,6,8,38}},{10,3,40,1.78f,{8,7,10,39}},{10,14,40,1.38f,{5,7,10,82}},{10,3,36,1.47f,{10,6,9,-86}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?10:dash?9:6,2,pivot?37:dash?42:34,1.14f,{}};}
  }
  if(p.id=="f32"){
    if(action==Action::Special){
      Move a[]={{30,5,78,1.55f,{10,7,10,75}},{16,38,54,1.27f,{9,6,10,48}},{15,128,144,1.21f,{6,0,0,0}},{9,0,73,0,{}}};
      m=a[variant];f.startedAir=!f.grounded;f.f32.slash=f.f32.plunge=0;f.f32.counter=false;
    }
    if(action==Action::Jab){Move a[]={{4,2,23,1.07f,{2.5f,0,0,0}},{3,2,27,1.24f,{2.5f,0,0,0}},{5,4,40,1.72f,{7,5,8,43}}};m=a[variant];}
    if(action==Action::Tilt){Move a[]={{12,2,41,1.94f,{13.5f,7,10,39}},{11,11,39,1.68f,{12,7,9,83}},{7,2,28,1.82f,{8,6,7,73}}};m=a[variant];}
    if(action==Action::Dash)m={15,5,47,1.78f,{14,7,10,47}};
    if(action==Action::Heavy){Move a[]={{31,5,83,2.18f,{19,9,14,42}},{25,7,70,1.97f,{17,8,12,87}},{13,24,70,1.95f,{16,8,12,39}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{10,13,59,1.97f,{7.5f,5,7,77}},{11,5,51,2.01f,{13,7,9,44}},{7,3,54,1.86f,{14,7,10,38}},{13,6,56,1.94f,{11,8,10,86}},{16,2,54,1.41f,{15,7,11,-83}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?11:dash?10:7,2,pivot?39:dash?44:36,1.18f,{}};}
  }
  if(p.id=="f34"){
    if(action==Action::Special){
      Move a[]={{7,1,75,1.14f,{3,2,0,84}},{24,0,48,0,{}},{15,3,47,2.5f,{11,7,10,61}},{1,0,39,0,{}}};
      m=a[variant];f.startedAir=!f.grounded;f.f34.burst=0;f.f34.angle=in.x;f.f34.quick=in.x&&in.x!=f.prev.x;
      if(variant==3){if(f.f34.cool)return;f.f34.cool=140;f.protection=25;}
      if(f.f34.partner&&variant<3){
        if(!variant)m={9,0,44,0,{}};
        if(variant==1)m={8,15,51,1.1f,{f.f34.partner==1?19.f:13.f,8,11,44}};
        if(variant==2)m={5,22,53,1.14f,{f.f34.partner==1?11.f:9.f,7,9,68}};
      }
    }
    if(action==Action::Jab)m=variant==2?Move{4,60,68,1.46f,{.5f,0,0,0}}:Move{variant?5:7,2,27,1.46f,{2,0,0,0}};
    if(action==Action::Tilt){Move a[]={{10,13,45,1.48f,{1.5f,0,0,0}},{7,7,32,1.32f,{7,6,8,84}},{4,3,31,1.51f,{5.5f,5,5,42}}};m=a[variant];}
    if(action==Action::Dash)m={4,16,43,1.16f,{12,7,10,44}};
    if(action==Action::Heavy){Move a[]={{15,6,59,1.61f,{16,8,12,42}},{26,4,59,1.38f,{17,9,13,87}},{13,2,45,1.92f,{12,7,11,32}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{7,23,41,1.29f,{1,0,0,0}},{14,5,48,1.69f,{12,7,9,44}},{7,9,43,1.64f,{3,0,0,0}},{12,2,51,1.21f,{15,8,12,86}},{11,2,63,1.37f,{10,7,9,-83}}};m=a[variant];}
    if(action==Action::Grab)m={13,2,std::abs(f.v.x)>p.run*.6f?(f.v.x*in.x<0?44:48):42,1.73f,{}};
  }
  if(p.id=="f36"){
    if(action==Action::Special){
      Move kit[]={{16,2,48,.86f,{3,4,6,45}},{18,19,61,1.09f,{}},{8,28,58,1.13f,{10,6,10,67}},{20,0,39,0,{}}};
      m=kit[variant];f.f36.branch=f.f36.anchor=f.f36.boost=f.f36.holdTick=0;f.startedAir=!f.grounded;f.f36.drift=0;
      if(variant==1){f.f36.drift=std::abs(f.v.x)>p.run*.7f?9.3f:6.8f;if(f.startedAir)m.total=47;}
      if(variant==2)f.recovered=true;
    }
    if(action==Action::Jab){Move j[]={{3,1,19,1.05f,{2,0,0,0}},{5,1,20,1.11f,{1.5f,0,0,0}},{5,1,34,1.23f,{4,5,8,45}}};m=j[variant];}
    if(action==Action::Tilt){Move t[]={{10,7,36,1.53f,{10,6,9,35}},{6,6,29,1.22f,{6,5,8,87}},{4,2,18,1.13f,{5.5f,4,6,26}}};m=t[variant];}
    if(action==Action::Dash)m={8,16,40,1.21f,{2,0,0,0}};
    if(action==Action::Heavy){Move t[]={{12,12,50,1.55f,{5,0,0,0}},{5,19,53,1.32f,{2.5f,0,0,0}},{7,7,50,1.48f,{12,8,11,30}}};m=t[variant];}
    if(action==Action::Air){Move t[]={{8,13,48,1.23f,{6,5,8,66}},{6,11,46,1.38f,{10,6,10,41}},{5,4,30,1.35f,{9,6,9,38}},{4,4,36,1.11f,{7,6,9,86}},{15,2,46,1.18f,{13,7,11,-81}}};m=t[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
      m.start=pivot?11:dash?10:7;m.total=pivot?39:dash?44:36;m.active=2;m.reach=pivot?1.33f:1.19f;}
  }
  if(p.id=="f41"){
    if(action==Action::Special){
      Move kit[]={{17,0,51,0,{}},{24,2,63,2.52f,{11.5f,7,10,36}},{46,2,73,1.21f,{6,7,10,52}},{5,0,70,0,{}}};
      m=kit[variant];f.f41.steer={0,1};f.f41.counter=f.f41.charging=0;f.f41.airPalm=!f.grounded;
      if(variant==1)m.reach*=1+1.12f*(aura(s,f)-1);
      if(variant==2){f.grounded=false;f.recovered=true;f.coyote=0;}
    }
    if(action==Action::Jab){Move t[]={{5,2,24,1.1f,{2.5f,0,0,0}},{5,2,26,1.21f,{2,0,0,0}},{9,2,35,1.34f,{3,6,7,46}}};m=t[variant];}
    if(action==Action::Dash)m={7,9,41,1.46f,{10,6,8,65}};
    if(action==Action::Tilt){Move t[]={{12,5,32,1.44f,{4,0,0,0}},{6,8,32,1.21f,{6,6,8,85}},{7,4,20,1.21f,{5,5,6,46}}};m=t[variant];}
    if(action==Action::Heavy){Move t[]={{19,4,54,1.95f,{16,10,14,41}},{15,9,63,1.4f,{4,0,0,0}},{16,3,51,1.65f,{14,9,12,34}}};m=t[variant];}
    if(action==Action::Air){Move t[]={{10,12,42,1.36f,{8,0,0,0}},{7,2,28,1.18f,{6,6,8,53}},{13,4,49,1.56f,{14,8,12,38}},{10,4,38,1.22f,{11,7,10,83}},{4,9,30,1.22f,{5,0,0,0}}};m=t[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
      m.start=pivot?11:dash?10:7;m.active=2;m.total=pivot?42:dash?46:39;m.reach=pivot?1.57f:dash?1.43f:1.19f;}
  }
  if(p.id=="f42"){
    if(action==Action::Special){
      if(variant==3)for(auto& o:s.objects)if(o.prop==3&&o.life>0&&from_kit(s,o,"f42")){
        if(o.target!=int(&f-s.fighters.data()))return;
        o.life=0;f.f42.windup=std::max(f.f42.windup,int(o.pressure*98));
      }
      Move kit[]={{25,3,49,1.05f,{7,0,0,0}},{13,32,85,1.45f,{1.5f,0,0,0}},{1,0,25,0,{}},{9,0,42,0,{}}};
      m=kit[variant];f.f42.extend=f.f42.aim=0;f.startedAir=!f.grounded;
    }
    if(action==Action::Jab)m={3,2,20,1.25f,{3,variant?6.f:0.f,5,35}};
    if(action==Action::Dash)m={7,2,31,1.47f,{7,6,8,66}};
    if(action==Action::Tilt){
      Move t[]={{7,3,33,1.48f,{10,6,7,38}},{4,4,26,1.25f,{3,0,0,0}},{3,1,14,1.32f,{5,3,5,31}}};m=t[variant];
    }
    if(action==Action::Heavy){
      Move t[]={{16,2,54,2.19f,{15,9,14,40}},{10,9,48,1.35f,{3,0,0,0}},{7,10,45,1.46f,{3.5f,0,0,0}}};m=t[variant];
    }
    if(action==Action::Air){
      Move t[]={{14,19,47,1.51f,{9.5f,5,8,46}},{6,3,35,1.23f,{7,6,8,40}},{19,14,52,1.62f,{15,8,12,37}},{7,18,51,1.32f,{1.5f,0,0,0}},{20,7,69,1.31f,{12,8,10,-84}}};m=t[variant];
    }
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
      m.start=pivot?10:dash?9:6;m.active=2;m.total=pivot?40:dash?45:37;m.reach=pivot?1.57f:dash?1.43f:1.19f;}
  }
  if(p.id=="f44"){
    if(action==Action::Special){
      Move kit[]={{15,5,52,1.12f,{7,3,5,38}},{18,3,44,1.1f,{3,0,0,0}},{18,21,66,1.13f,{4,0,0,0}},{6,2,30,1.12f,{4,5,6,65}}};
      m=kit[variant];f.f44.rushX=variant==1?f.facing:0;f.f44.rushY=variant==1?0:1;f.startedAir=!f.grounded;
    }
    if(action==Action::Jab)m={4,1,variant==2?34:21,1.08f,{variant==2?4.f:2.f,variant==2?6.f:0.f,5,35}};
    if(action==Action::Dash)m={11,8,37,1.33f,{11,6,10,66}};
    if(action==Action::Tilt){
      Move t[]={{8,3,34,1.42f,{5,0,0,0}},{7,5,35,1.24f,{10,6,10,85}},{5,2,27,1.28f,{6,4,5,49}}};m=t[variant];
    }
    if(action==Action::Heavy){
      Move h[]={{20,4,41,1.75f,{15,9,13,36}},{13,11,47,1.29f,{6,0,0,0}},{14,9,43,1.59f,{14,9,12,28}}};m=h[variant];
    }
    if(action==Action::Air){
      Move hits[]={{7,20,42,1.21f,{12,6,9,48}},{7,3,40,1.4f,{9,6,8,52}},{13,3,44,1.57f,{15,7,11,35}},{7,3,38,1.26f,{12,6,11,83}},{16,2,53,1.23f,{15,7,11,-85}}};
      m=hits[variant];
    }
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
      m.start=pivot?9:dash?8:6;m.active=2;m.total=pivot?39:dash?44:36;m.reach=pivot?1.57f:dash?1.43f:1.19f;}
  }
  if(p.id=="f47"){
    if(action==Action::Special){
      f.f47.early=f.f47.solarFire=f.f47.exhaled=f.f47.mistimed=false;f.f47.hoops=0;
      if(!variant){f.f47.solarFire=f.f47.sun==90;m={21,0,f.f47.solarFire?56:39,0,{}};}
      if(variant==1){
        if(f.f47.headerWait)return;
        if(!f.grounded&&!f.f47.headerLift){f.v.y=5.6f;f.f47.headerLift=true;}
        m={31,3,56,1.12f,{15,7,11,-55}};
      }
      if(variant==2)m={6,35,56,1.24f,{5,4,6,77}};
      if(variant==3){f.f47.breathing=0;f.f47.freshness=1.f-f.f47.fatigue/2400.f;f.f47.window=39+f.f47.fatigue/80;m={f.f47.window,0,f.f47.window+57,0,{}};}
    }
    if(action==Action::Jab){int at[]={4,3,5},dur[]={25,29,39};m.start=at[variant];m.total=dur[variant];m.impact={variant==2?3.f:2.f,1,2,55};}
    if(action==Action::Tilt){Move t[]={{6,5,32,1.46f,{11,6,10,32}},{5,8,29,1.23f,{10,6,10,85}},{9,5,38,1.39f,{13.5f,7,10,43}}};m=t[variant];}
    if(action==Action::Dash)m={6,14,38,1.27f,{10,6,9,52}};
    if(action==Action::Air){
      Move hits[]={{9,6,34,1.18f,{5,0,0,75}},{9,7,35,1.4f,{12,6,11,37}},{5,8,48,1.45f,{13.5f,7,10,21}},{6,6,39,1.25f,{10,6,11,82}},{15,5,39,1.24f,{14,6,10,-88}}};
      m=hits[variant];
    }
    if(action==Action::Heavy){Move h[]={{16,5,56,1.64f,{15.5f,9,13,37}},{11,10,54,1.4f,{18,10,15,84}},{18,4,46,1.68f,{12,8,12,19}}};m=h[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f;bool pivot=dash && in.x*f.v.x<0;m.start=pivot?10:dash?9:6;m.reach=pivot?1.55f:dash?1.41f:1.15f;m.total=pivot?37:dash?42:34;}
  }
  if(p.id=="f04e"){
    f.f04e.angle=in.y;f.f04e.aim=0;f.startedAir=!f.grounded;
    if(action==Action::Jab){variant=0;f.chain=f.jab=0;m={3,2,17,1.21f,{3,1,1,20}};}
    if(action==Action::Tilt){Move a[]={{8,3,33,1.63f,{10,6,7,38}},{15,4,39,1.49f,{13,7,8,83}},{6,3,44,1.52f,{12,7,8,74}}};m=a[variant];}
    if(action==Action::Dash)m={8,11,41,1.38f,{10,6,9,56}};
    if(action==Action::Heavy){Move a[]={{10,2,48,1.85f,{14,9,13,39}},{11,18,56,1.6f,{3,0,0,0}},{9,10,44,1.66f,{10,7,11,27}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{8,15,45,1.54f,{10,6,7,44}},{6,26,59,1.63f,{3,0,0,0}},{9,6,41,1.65f,{14,7,10,36}},{5,13,39,1.47f,{3,0,0,0}},{17,7,48,1.57f,{10,7,9,50}}};m=a[variant];}
    if(action==Action::Grab){
      bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;
      if(!f.grounded){action=Action::Air;variant=5;m={8,12,59,3.12f,{2.5f,0,0,0}};}
      else m={pivot?18:dash?17:15,8,pivot?62:dash?67:59,3.22f,{}};
    }
    if(action==Action::Special){
      if(!variant&&f.f04e.energy==125)m.total=60;if(variant==1){f.f04e.fast=in.x!=f.prev.x;m.start=f.f04e.fast?21:18;m.total=!f.grounded?59:f.f04e.fast?57:54;}
      if(variant==2&&!f.grounded)m.start=5;
      if(variant==3)m.total=f.grounded?47:48;
    }
    if(action==Action::Signature)m={8,73,108,24.f,{1,0,0,0}};
  }
  if(p.id=="f24"){
    if(action==Action::Special){
      f.startedAir=!f.grounded;f.f24.warpX=in.x;f.f24.warpY=1;
      if(!variant){f.f24.storing=f.f24.energy<133;m=f.f24.storing?Move{21,0,48,0,{}}:Move{16,0,39,0,{}};}
      if(variant==1&&f.startedAir&&!f.f24.hover){f.v.y=2.8f;f.f24.hover=1;}
    }
    if(action==Action::Jab){variant=0;f.jab=f.chain=0;m={5,2,21,1.42f,{3,1,1,73}};}
    if(action==Action::Tilt){Move a[]={{10,2,35,2.13f,{12,6,8,38}},{8,6,29,1.98f,{7,4,6,87}},{6,2,23,1.95f,{5,4,5,74}}};m=a[variant];}
    if(action==Action::Dash)m={10,11,38,1.7f,{12,6,9,55}};
    if(action==Action::Heavy){Move a[]={{19,4,52,2.05f,{20,10,13,41}},{9,17,68,1.48f,{10,9,12,88}},{21,3,40,1.79f,{16,9,12,33}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{7,22,49,1.59f,{4,6,8,58}},{7,3,39,1.66f,{13,6,9,39}},{13,5,39,2.32f,{13,7,10,39}},{10,5,39,2.09f,{12,6,9,82}},{15,4,47,1.53f,{14,7,11,53}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?11:dash?10:7,2,pivot?42:dash?47:39,1.36f,{}};}
  }
  if(p.id=="f30"){
    if(action==Action::Special){
      Move a[]={{8,9,41,1.24f,{}},{20,9999,10020,1.54f,{}},{6,25,53,1.33f,{5,0,0,0}},{16,3,79,1.09f,{}}};
      m=a[variant];f.startedAir=!f.grounded;f.f30.openTicks=f.f30.chew=f.f30.bite=f.f30.ride=f.f30.turn=f.f30.wheel=0;f.f30.tiltBike=0;
      if(variant==1){
        if(f.f30.bikeLife&&f.f30.carrier<0&&glm::distance(f.f30.bikeAt,f.p)<1.58f){f.f30.bikeLife=0;m.start=24;}
        else if(f.f30.bikeLife||f.f30.bikeWait||f.f30.bikeGround){m={1,0,39,0,{}};f.f30.ride=-1;}
        if(m.start==20){f.f30.bikeHP=18;if(!f.grounded)f.v.y=6.4f;}
        f.f30.speedBike=1.3f;
      }
      if(variant==3){
        int n=f.f30.reserve=f.f30.gas;f.f30.stage=n>=6600?3:n>=3300?2:n>=900?1:0;
        if(f.f30.stage==1)m={10,2,64,1.39f,{12+3.5f*(n-900)/2400.f,6,8,46}};
        if(f.f30.stage==2)m={8,4,54,1.68f,{20+9.9f*(n-3300)/3300.f,9,12,68}};
        if(f.f30.stage==3)m={12,18,63,1.95f,{27,11,14,71}};
      }
    }
    if(action==Action::Jab)m=variant?Move{4,2,29,1.23f,{7,6,8,43}}:Move{8,2,27,1.19f,{5,0,0,0}};
    if(action==Action::Tilt){Move a[]={{12,4,39,1.46f,{13,7,10,39}},{8,8,27,1.21f,{6,5,8,83}},{5,1,17,1.19f,{4,4,6,30}}};m=a[variant];}
    if(action==Action::Dash)m={5,19,48,1.21f,{11,7,10,47}};
    if(action==Action::Heavy){Move a[]={{18,2,65,1.58f,{20,9,13,42}},{11,3,57,1.37f,{17,8,12,87}},{8,29,61,1.61f,{13,8,10,39}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{4,39,45,1.39f,{6,0,0,0}},{5,13,37,1.32f,{7,6,8,44}},{9,3,49,1.38f,{12,7,10,38}},{8,2,46,1.36f,{13,8,10,86}},{9,13,47,1.23f,{1.3f,0,0,0}}};m=a[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={pivot?12:dash?11:8,3,pivot?38:dash?43:35,1.18f,{}};}
  }
  if(p.id=="f37"){
    if(action==Action::Special){
      Move kit[]={{40,0,66,0,{}},{21,0,52,0,{}},{20,0,142,0,{}},{19,1,27,1.41f,{8,7,10,15}}};
      m=kit[variant];f.f37.mirror=f.f37.rushX=f.f37.rushY=0;f.startedAir=!f.grounded;
      if(variant==2)f.recovered=true;
    }
    if(action==Action::Jab){Move j[]={{2,1,19,.91f,{2.5f,0,0,0}},{3,1,19,.98f,{1.5f,0,0,0}},{6,2,29,1.11f,{3.5f,4,7,45}}};m=j[variant];}
    if(action==Action::Tilt){Move t[]={{7,3,25,1.41f,{7.5f,6,8,38}},{4,13,33,1.08f,{1.5f,0,0,0}},{3,2,15,1.02f,{5,3,5,30}}};m=t[variant];}
    if(action==Action::Dash)m={13,5,37,1.54f,{9,6,9,48}};
    if(action==Action::Heavy){Move t[]={{14,2,45,1.71f,{14,9,13,39}},{28,27,98,1.22f,{2,0,0,0}},{20,22,59,1.91f,{17,9,12,31}}};m=t[variant];}
    if(action==Action::Air){Move t[]={{7,20,44,1.19f,{2,0,0,0}},{9,4,41,1.35f,{9,6,9,45}},{15,8,39,1.41f,{9,6,9,42}},{7,4,31,1.04f,{11,6,10,85}},{10,26,56,1.1f,{3.5f,0,0,0}}};m=t[variant];}
    if(action==Action::Grab){
      if(!f.grounded){action=Action::Air;variant=5;m={9,13,51,2.15f,{5,3,5,42}};}
      else{bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
        m.start=pivot?15:dash?14:12;m.total=pivot?49:dash?54:46;m.active=6;m.reach=2.12f;}
    }
  }
  if(p.id=="f39"){
    if(action==Action::Special){
      Move kit[]={{17,0,74,0,{}},{29,1,58,1.58f,{10,5,7,41}},{69,49,119,1.04f,{15,8,10,-86}},{27,3,76,1.89f,{12,9,12,45}}};
      m=kit[variant];f.f39.jet=f.f39.aim=f.f39.spit=f.f39.slam=0;f.f39.jumped=f.f39.released=f.f39.cancelled=false;
      if(variant==1)for(auto& o:s.objects)if(o.prop==1&&o.life>0&&from_kit(s,o,"f39")){
        if(glm::length(o.p-f.p)>1.65f||o.pressure>=3)return;
        f.f39.aim=0;f.f39.jet=int(o.pressure)+1;o.life=0;}
      if(variant==2){f.grounded=false;f.recovered=true;f.coyote=0;}
    }
    if(action==Action::Jab){Move t[]={{10,2,32,1.32f,{2.5f,0,0,0}},{11,2,27,1.44f,{2.2f,0,0,0}},{5,1,54,1.67f,{.5f,0,0,0}}};m=t[variant];f.f39.fin=0;}
    if(action==Action::Dash)m={26,16,66,1.47f,{16,10,12,35}};
    if(action==Action::Tilt){Move t[]={{12,12,48,1.77f,{2,0,0,0}},{7,7,38,1.35f,{10,5,9,83}},{6,6,37,1.32f,{10,5,9,37}}};m=t[variant];}
    if(action==Action::Heavy){Move t[]={{40,5,77,2.52f,{25,11,16,39}},{17,8,67,1.54f,{16,9,13,85}},{14,9,52,1.66f,{13,9,12,27}}};m=t[variant];}
    if(action==Action::Air){Move t[]={{7,23,39,1.34f,{12,5,8,55}},{13,3,41,1.66f,{12,6,10,42}},{17,3,37,1.71f,{16,8,13,35}},{10,16,44,1.54f,{1,0,0,0}},{22,2,47,1.45f,{15,8,12,-85}}};m=t[variant];}
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
      m.start=pivot?12:dash?11:8;m.active=3;m.total=pivot?42:dash?47:39;m.reach=pivot?1.57f:dash?1.43f:1.19f;}
  }
  if(p.id=="f46"){
    if(action==Action::Special){
      for(auto& o:s.objects)if(o.source_profile==f.profile && o.life>0 && o.prop==variant+1 && variant!=2 )return;
      Move specials[]={{16,0,42,0,{}},{19,0,44,0,{}},{7,0,41,0,{}},{9,0,35,0,{}}};
      m=specials[variant];f.f46.aimX=f.facing;f.f46.aimY=0;
    }
    if(action==Action::Jab||((action==Action::Tilt||action==Action::Air)&&!variant)){
      m={7,1,action==Action::Jab?35:33,.53f,{action==Action::Air?2.f:1.f,0,0,0}};
      if(action==Action::Tilt)m.active=0;
      if(action==Action::Jab)variant=0;
      f.f46.shot=0;f.f46.fireAgain=false;
    }
    if(action==Action::Dash)m={7,29,59,1.15f,{1.2f,0,0,0}};
    if(action==Action::Tilt&&variant)m=variant==1?Move{6,11,70,1.19f,{17,7,12,85}}:Move{5,17,46,1.4f,{8,5,8,38}};
    if(action==Action::Air&&variant){
      Move airHits[]={{9,9,40,1.42f,{8,6,10,40}},{4,8,44,1.35f,{3,0,0,0}},{11,0,53,0,{}},{23,0,64,0,{}}};
      m=airHits[variant-1];
    }
    if(action==Action::Heavy){
      Move heavyHits[]={{19,0,54,0,{}},{8,24,68,1.36f,{2,0,0,0}},{17,17,78,1.59f,{17,10,13,69}}};
      m=heavyHits[variant];
    }
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&in.x*f.v.x<0;
      m.start=pivot?10:dash?9:6;m.active=2;m.total=pivot?40:dash?45:37;m.reach=pivot?1.65f:dash?1.4f:1.17f;}
  }
  if(p.id=="f49"){
    if(action==Action::Air){
      const Move airMoves[]={{2,1,15,.93f,{2,1,2,70}},{10,3,36,1.16f,{5,3,5,28}},{11,2,37,1.1f,{6,4,5,24}},{5,4,41,1.08f,{5,3,6,80}},{7,4,27,1.f,{5,2,6,-66}}};
      m=airMoves[variant];
    }
    if(action==Action::Grab){
      const bool moving=std::abs(f.v.x)>p.run*.6f;
      const bool pivot=moving && in.x && f.v.x*in.x<0;
      m.start=pivot?14:moving?13:9;m.active=2;m.total=pivot?41:moving?46:38;m.reach=pivot?1.58f:moving?1.46f:1.12f;
    }
    if(action==Action::Jab){m.start=variant==2?4:1;m.active=variant==2?2:1;m.total=variant==2?29:16;m.impact.damage=variant==2?5.f:1.5f;}
    if(action==Action::Tilt){
      const Move tilts[]={{4,10,37,1.35f,{4,0,0,0}},{4,7,29,1.21f,{6.5f,5,9,86}},{3,2,25,1.15f,{8,4,7,62}}};
      m=tilts[variant];
    }
    if(action==Action::Dash){m.start=7;m.active=3;m.total=33;m.impact.damage=10;}
    if(action==Action::Heavy){
      if(in.x)variant=0;
      const Move smash[]={{14,2,43,1.46f,{20,9,13,38}},{10,5,47,1.32f,{21,9,13,83}},{10,9,42,1.51f,{13,8,12,20}}};
      m=smash[variant];if(!variant && in.y<0){m.start=15;m.active=1;m.impact={24,7,8,28};}
      if(!variant && in.y>0)m.impact.angle=72;
    }
  }
  if((p.id=="f79"||p.id=="f80")){
    const bool sun=p.id=="f80";int r=sun?0:1;
    f.startedAir=!f.grounded;f.f79.stage=f.f79.tier=f.f79.locked=0;f.f79.dust=false;f.f79.extended=in.x!=f.prev.x;f.f79.landingCost=0;
    if(action==Action::Jab){f.jab=f.chain=variant=0;m={2+r,3,20+r,1.39f,{sun?2.f:3.f,0,0,0}};}
    if(action==Action::Tilt){
      Move a[]={{8+4*r,2,sun?25:37,1.94f,{sun?5.5f:11.5f,6,9,46}},{7+4*r,6,sun?26:39,1.64f,{sun?4.f:9.5f,6,9,83}},{5+4*r,3,sun?20:26,1.98f,{sun?4.f:8.f,5,7,71}}};m=a[variant];
    }
    if(action==Action::Dash)m={sun?9:17,2,sun?39:52,2.16f,{sun?8.5f:12.5f,7,10,56}};
    if(action==Action::Heavy){
      Move a[]={{sun?14:20,4,sun?49:67,2.14f,{sun?13.5f:20.f,10,13,37}},{sun?9:15,sun?19:19,sun?52:66,1.66f,{sun?2.f:3.5f,0,0,0}},{sun?8:12,9,sun?44:47,1.99f,{sun?10.5f:13.5f,8,10,34}}};m=a[variant];
    }
    if(action==Action::Air){
      Move a[]={{sun?8:11,sun?12:12,sun?50:56,1.61f,{sun?2.f:10.f,sun?0.f:6.f,sun?0.f:9.f,51}},{sun?8:11,4,sun?37:48,1.89f,{sun?7.f:12.f,6,9,42}},{sun?10:16,3,sun?33:49,1.88f,{sun?7.5f:14.f,7,10,39}},{sun?9:13,5,sun?30:57,1.64f,{sun?6.f:10.f,6,9,83}},{sun?13:17,4,sun?40:65,1.65f,{sun?8.f:12.f,7,10,48}}};m=a[variant];
    }
    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;m={(pivot?12:dash?11:6)+r,2,(pivot?38:dash?43:36)+r,1.11f,{}};}
    if(action==Action::Special){
      Move a[]={{sun?9:13,sun?32:21,sun?67:58,2.12f,{}},{sun?18:14,sun?37:2,sun?100:f.startedAir?50:55,1.66f,{sun?2.f:8.f,0,0,0}},{sun?10:13,sun?3:88,72,1.53f,{sun?7.f:4.f,0,0,0}},{0,0,32,0,{}}};
      m=a[variant];
    }
    if(action==Action::Signature)m={20,79,121,3.43f,{sun?8.f:12.f,0,0,0}};
  }























  if(p.id=="f81"){
    int x=in.x*f.facing,y=in.y;
    f.f81.stage=f.f81.phase=f.f81.aim=f.f81.locked=f.f81.code=0;f.startedAir=!f.grounded;f.f81.blocked=false;
    if(f.grounded&&(in.attack||in.special)&&f.f81.command==3&&f.f81.clock){
      action=Action::Tilt;variant=0;f.f81.code=in.special?15:f.f81.clock==9?13:12;
    }else if(f.grounded&&in.attack){
      if(x>0&&!y&&f.dash_frames>0&&f.run_input_age<=3)f.f81.code=11;
      else if(y<0&&f.f81.crouch>=6)f.f81.code=x==0?7:x>0?8:9;
      else if(!x&&!y&&f.f81.rise)f.f81.code=10;
      else if(y>0&&x)f.f81.code=x>0?4:3;
      else if(y<0&&x)f.f81.code=x>0?5:6;
      else if(x<0)f.f81.code=2;
      if(f.f81.code){action=Action::Tilt;variant=0;}
    }
    if(action==Action::Jab){f.jab=f.chain=variant=0;m={6,2,22,1.35f,{3,0,0,0}};}
    if(action==Action::Tilt){
      Move a[]={{12,5,40,1.74f,{14.5f,7,10,38}},{9,2,29,1.36f,{6,0,0,0}},{16,3,45,1.41f,{15,7,9,17}}};m=a[variant];
      if(f.f81.code){
        Move z[]={{},{},{11,3,34,1.85f,{15,7,10,49}},{14,4,39,1.97f,{13.5f,7,9,46}},{14,3,42,1.84f,{6,0,0,0}},{10,2,36,1.71f,{7,0,0,0}},{13,3,39,1.69f,{9,3,4,17}},{7,2,26,1.12f,{5,3,4,36}},{14,3,50,1.84f,{16.5f,8,12,44}},{11,6,35,1.7f,{11,5,7,24}},{13,2,40,1.46f,{12,2,3,66}},{13,3,40,1.9f,{18,8,12,48}},{8,4,35,1.43f,{13.5f,7,8,83}},{8,4,35,1.48f,{14.5f,7,8,84}},{20,6,52,1.55f,{22,9,12,80}},{10,27,66,1.69f,{6,0,0,0}}};m=z[f.f81.code];
      }
    }
    if(action==Action::Dash)m={15,5,47,1.88f,{16,7,10,42}};
    if(action==Action::Heavy){Move a[]={{25,2,67,1.94f,{26,10,14,39}},{12,5,47,1.49f,{19,8,12,84}},{17,3,46,1.64f,{17,6,10,16}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{8,9,28,1.39f,{11,6,9,-76}},{8,7,30,1.74f,{13,6,9,43}},{11,8,45,1.81f,{16,7,10,40}},{4,6,33,1.46f,{12,7,10,83}},{17,23,57,1.32f,{6,0,0,0}}};m=a[variant];}
    if(action==Action::Grab){
      bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&x<0;
      if(f.f81.command==6&&f.f81.clock){f.f81.code=16;m={7,2,36,1.23f,{}};}
      else{m={pivot?10:dash?9:7,2,dash?43:39,1.16f,{}};if(pivot)f.facing=-f.facing;}
    }
    if(action==Action::Special){
      Move a[]={{27,17,f.startedAir?67:82,14,{11,6,9,40}},{16,7,f.startedAir?68:66,1.01f,{11,2,3,33}},{12,26,66,1.43f,{18,9,11,63}},{14,2,f.startedAir?59:49,1.24f,{}}};m=a[variant];
      if(variant==3&&f.f81.rage&&f.grounded){f.f81.code=20;m.total=57;}
    }
    if(action==Action::Signature)m={20,63,115,16,{8,0,0,0}};
    f.f81.command=f.f81.rise=0;
  }























  if(p.id=="f82"){
    f.f82.stage=f.f82.locked=0;f.startedAir=!f.grounded;f.f82.riposte=false;
    if(action==Action::Jab){f.jab=f.chain=variant=0;m={5,8,36,1.81f,{2.8f,2,1,45}};}
    if(action==Action::Tilt){Move a[]={{13,5,41,1.94f,{7.2f,6,7,47}},{8,29,53,1.55f,{.8f,0,0,0}},{9,2,31,1.82f,{5.2f,6,6,77}}};m=a[variant];}
    if(action==Action::Dash)m={7,18,47,1.58f,{9.6f,7,9,54}};
    if(action==Action::Heavy){Move a[]={{16,5,52,2.03f,{15.4f,9,13,39}},{11,9,52,1.35f,{.6f,0,0,0}},{20,4,55,2.12f,{15.2f,8,12,37}}};m=a[variant];}
    if(action==Action::Air){Move a[]={{8,13,41,1.58f,{3.8f,2,1,49}},{10,6,43,1.93f,{4.8f,2,2,50}},{13,3,37,1.91f,{13.2f,8,10,40}},{10,9,41,1.74f,{12.2f,6,11,84}},{15,30,57,1.19f,{9.8f,6,9,56}}};m=a[variant];}






    if(action==Action::Grab){bool dash=std::abs(f.v.x)>p.run*.6f,pivot=dash&&f.v.x*in.x<0;

      m={pivot?11:dash?10:7,2,pivot?37:dash?41:35,1.15f,{}};
    }
    if(action==Action::Special){
      f.f82.magic=f.f82.spell;
      Move a[]={{16,0,41,0,{}},{17,11,48,1.44f,{5.2f,5,4,53}},{9,35,65,1.62f,{3.8f,0,0,0}},{7,0,51,0,{}}};m=a[variant];
      if(!variant&&f.f82.magic==1)m={f.startedAir?29:30,0,69,0,{}};
      if(!variant&&f.f82.magic==2)m={35,2,55,1.23f,{1.8f,0,0,0}};
    }
    if(action==Action::Signature)m={20,61,108,4.8f,{16,0,0,0}};
  }












  if(p.id=="c_orehagora"&&!ore_attack(s,f,action,m,variant,in.x))return;
  if(p.id=="c_ctho"&&!cth_attack(s,f,action,m,variant,in.x))return;
  if(p.id=="c_ladylimee"&&!lim_attack(s,f,action,m,variant,in.x))return;
  if(p.lean_window()&&!teq_attack(s,f,action,m,variant,in.x))return;
  if(p.scarf_pin()&&!boni_attack(s,f,action,m,variant))return;
  if(p.companion()&&!pvs_attack(s,f,action,m,variant))return;
  if(p.tiger&&!tiger_attack(s,f,action,m,variant))return;
  if(p.bee&&!bee_attack(s,f,action,m,variant))return;
  if(p.fortune&&!kei_attack(s,f,action,m,variant))return;
  begin(f, action, m, variant);
  if(p.id=="f30"&&action==Action::Jab&&variant)f.chain=f.jab=0;
  if(p.id=="f49" && action==Action::Special)f.f49.fromAir=!f.grounded;
  if(p.id=="f49" && action==Action::Heavy && !variant)f.f49.angle=in.y;
  if(p.id=="f49" && action==Action::Special && !variant && f.f49.power>=100){f.f49.uppercut=true;f.f49.power=0;f.f49.power_age=0;}
  if(p.id=="f53" && action==Action::Special && !variant && !f.option) {
    f.charge=f.stored_light;f.stored_light=0;
  }
}
void ledge_input(State& s, Fighter& f, const Input& in) {
  const auto& arena=s.arenas[s.arena];
  // Split stages retain the exact endpoint selected when the ledge was caught.
  if (arena.id!="sunbell")
    f.p.x = f.hang < 0 ? arena.ground.front().left : arena.ground.back().right;
  const int inward = -f.hang;
  f.facing = inward;
  f.v = f.launch = {};
  if (in.y < 0 || in.x == -inward) {
    f.p.x -= inward * .64f; f.hang = f.protection = 0; return;
  }
  const bool jump = fresh(in.jump, f.prev.jump);
  const bool attack = fresh(in.attack, f.prev.attack);
  const bool roll = s.on("dodge") && fresh(in.shield, f.prev.shield);
  if (!(jump || attack || roll || in.x == inward)) return;
  f.hang = 0;
  f.p.y = ground_at(s.arenas[s.arena], f.p.x);
  f.p.x += inward * .12f;
  if (jump) {
    begin(f, Action::LedgeJump, {0,0,14,0,{}});
    f.v.y = 9.5f;
    f.protection = 11;
  } else if (attack) {
    begin(f, Action::LedgeAttack, ledge_attack);if(s.profiles[f.profile].id=="f37")f.move.impact.damage=9;if(s.profiles[f.profile].id=="f39")f.move.impact.damage=10;if(s.profiles[f.profile].id=="f49")f.move.impact.damage=9;
    f.protection = 23;
  } else {
    begin(f, Action::Climb, {0,0,roll ? 44 : 33, 0, {}}, roll ? 1 : 0);
    f.protection = roll ? 23 : 27;
  }
  if (f.regrabs > 1) f.protection = 0;
}
void shade(State& s,Fighter& f,int i,int prop){
  Object ball{};ball.owner=i;ball.source_profile=f.profile;ball.kind=Object::Kind::Pulse;ball.life=prop==1?34:prop==2?48:92;ball.prop=prop;
  float c=prop?0.f:f.f24.energy/133.f;
  ball.pressure=c;ball.radius=prop==2?1.2f:prop?.38f:.37f+.39f*c;
  ball.p=f.p+glm::vec2(.64f*f.facing,1.f);ball.overdrive=prop==2;
  ball.impact=prop==2?Impact{40,15,18,49}:prop?Impact{2.4f,2,2,30}:Impact{4+21*c,4+5*c,7+7*c,42};
  ball.v={f.facing*(prop?14.f:7.6f+5*c),0};
  if(prop==1&&f.f24.prey>=0){auto delta=s.fighters[f.f24.prey].p+glm::vec2(0,.85f)-ball.p;if(glm::length(delta)>.02f)ball.v=glm::normalize(delta)*19.f;}
  s.objects.push_back(ball);
  if(!prop){f.v.x-=f.facing*(f.grounded?2.5f:4.5f)*c;f.f24.energy=0;}
}
bool firing(const Fighter& f){return f.action==Action::Jab || ((f.action==Action::Tilt||f.action==Action::Air)&&!f.variant);}
void emitEnergy(State& s,Fighter& f,int i,int type){
  Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.owner=i;o.prop=type;o.life=90;
  o.p=f.p+glm::vec2(.62f*f.facing,.92f);o.v={10.f*f.facing,0};o.radius=.21f;
  switch(type){
    case 1:o.v=glm::normalize(glm::vec2(float(f.f46.aimX),float(f.f46.aimY)))*9.f;o.p=f.p+glm::vec2(0,.87f)+o.v*.052f;o.impact={5,3,6,48};o.life=55;break;
    case 2:o.impact={1.5f,0,0,0};o.life=51;break;
    case 3:for(auto& prior:s.objects)if(prior.prop==3&&prior.owner==i)prior.life=0;
      o.parked=f.grounded;o.p=f.p;o.v={};o.life=o.parked?130:40;o.radius=.68f;f.v.y=14.4f;f.grounded=false;f.recovered=true;f.coyote=0;break;
    case 4:o.p=f.p+glm::vec2(0,.83f);o.v={};o.impact={1.5f,0,0,0};o.radius=1.03f;o.life=115;break;
    case 5:o.life=30;o.radius=.127f;o.v.x=14.f*f.facing;o.impact={2,1,2,33};break;
    case 6:o.life=24;o.radius=.28f+.22f*f.charge/48.f;o.v.x=15.f*f.facing;o.impact={11.5f*(1.f+.3f*f.charge/48.f),8,12,37};break;
    case 7:o.p=f.p+glm::vec2(0,1.58f);o.v={0,4.5f};o.radius=.56f;o.life=54;o.impact={3,0,0,0};break;
    case 8:o.p=f.p+glm::vec2(0,.3f);o.v={0,-12.f};o.life=13;o.radius=.38f;o.impact={14,8,12,47};break;
    case 9:o.life=42;o.v.x=15.f*f.facing;o.radius=.55f;o.impact={3,0,0,0};o.overdrive=true;break;
  }
  s.objects.push_back(o);
}
void special(State& s, Fighter& f, int i) {
  const int v = f.variant;
  const auto& profile = s.profiles[f.profile];
  if(profile.id=="c_orehagora"){if(v==1||v==2)cue(s,v==2?"jump":"launch");return;}
  if(profile.id=="c_ctho")return;
  if(profile.id=="c_ladylimee")return;
  if(profile.lean_window())return;
  if(profile.scarf_pin())return;
  if(profile.companion())return;
  if(profile.fortune||profile.bee||profile.tiger)return;
  if(profile.id=="f23"){
    if(f.action==Action::Signature)return;
    if(v==2){f.v={2.f*f.facing,13.1f};f.recovered=true;f.grounded=false;f.coyote=0;}
    if(v==3)f.v={9.7f*f.facing,f.started_air?-7.9f:0.f};
    return;
  }
  if(profile.id=="f48"){
    if(f.action==Action::Signature)return;
    if(!v && !f.star_wait){
      if(f.star_mode)f.star_mode=3;
      else{
        f.star_mode=1;f.star_age=0;f.star_hits=0;f.star_dir=f.facing;f.star_force=f.charge/48.f;
        f.star_pos=f.p+glm::vec2(f.facing*.51f,.93f);
      }
    }
    if(v==2){f.recovered=true;f.grounded=false;f.coyote=0;f.v={f.slope*6.1f,14.6f};}
    return;
  }
  if(profile.id=="f45"){
    if(f.action==Action::Signature)return;
    if(!v){
      for(auto& o:s.objects)if(o.pulse_tick==-680-i){
        o.pulse_tick=-1;o.owner=i;o.touched=0;o.age=0;o.life=120;
        o.p=f.p+glm::vec2(.61f*f.facing,.84f);o.v={std::max(6.f,std::abs(o.v.x))*f.facing,1.15f};
        o.pocket_multiplier*=1.9f;f.stored_light=0;f.power=1;
        if(s.profiles[o.source_profile].id=="f40" && o.pressure==4)o.overdrive=true;
        break;
      }
    }
    if(v==2){f.recovered=true;f.grounded=false;f.coyote=0;f.v={0,6.7f};f.power=2;}
    if(v==1){
      Object o{};o.kind=Object::Kind::Wave;o.pressure=9;o.source_profile=f.profile;o.owner=i;o.life=70;
      o.p=f.p+glm::vec2(.52f*f.facing,.45f);o.v.x=9.9f*f.facing;o.mark=f.option;s.objects.push_back(o);
    }
    if(v==3 && f.grounded){
      bool chip=false;
      for(auto& o:s.objects)if(o.owner==i && o.source_profile==f.profile && o.kind==Object::Kind::Wave && o.life>0 && (o.pressure==5 || o.pressure==6)){
        if(glm::length(o.p-f.p)>1.86f){f.option=2;break;}
        if(o.pressure==5){o.pressure=6;o.age=0;o.life=650;o.touched=0;return;}
        if(!o.mark){o.mark=true;chip=true;}
        else{o.pressure=7;o.v.x=f.facing;o.age=0;o.life=32;o.touched=0;}
        break;
      }
      if(!f.option || chip){
        Object o{};o.kind=Object::Kind::Wave;o.pressure=chip?8:5;o.owner=i;o.source_profile=f.profile;
        o.p=f.p+glm::vec2(f.facing*1.08f,chip?.75f:0.f);o.life=chip?34:520;o.v.x=chip?6.65f*f.facing:0;
        s.objects.push_back(o);
      }
    }
    return;
  }
  if(profile.id=="f43"){
    if(f.action==Action::Signature)return;
    if(v==2){if(f.started_air)f.recovered=true,f.v.y=10;return;}
    Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;o.pressure=v;
    o.life=90;o.radius=.27f;o.p=f.p+glm::vec2(f.facing*.57f,.88f);
    if(!v){o.v={f.facing*(9.f+f.charge*.14f),.92f};o.impact={4+8*f.charge/48.f,5,7,38};}
    if(v==1){o.mark=f.option;o.v={f.facing*10.5f,2.46f};}
    if(v==3)o.v={f.facing*3.75f,3.1f};
    s.objects.push_back(o);return;
  }
  if(profile.id=="f40"){
    if(f.action==Action::Signature)return;
    if(v==0 && f.sprouts<3){f.buds[f.sprouts++]=f.next_bud;f.next_bud=(f.next_bud+1)%5;}
    if(v==1 && f.sprouts){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;o.life=88;
      o.p=f.p+glm::vec2(.52f*f.facing,.72f);o.v={9.75f*f.facing,2.4f};o.pressure=f.buds[0];o.radius=.33f;
      f.buds[0]=f.buds[1];f.buds[1]=f.buds[2];--f.sprouts;
      s.objects.push_back(o);
    }
    if(v==2){f.recovered=true;f.grounded=false;f.coyote=0;f.v.y=10.2f-f.sprouts*1.6f;}
    if(v==3){
      for(auto& o:s.objects)if(o.source_profile==f.profile && o.owner==i && o.life>0 && o.kind==Object::Kind::Wave && o.pulse_tick>-680){
        if(f.sprouts<3)f.buds[f.sprouts++]=int(o.pressure);o.life=0;
      }
      if(f.sprouts>1)std::rotate(f.buds.begin(),f.buds.begin()+1,f.buds.begin()+f.sprouts);
    }
    return;
  }
  if(profile.id=="f38"){
    if(f.action==Action::Signature)return;
    if(v==2){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.p=f.p;o.life=f.started_air?85:130;o.mark=f.started_air;o.radius=.49f;
      o.v.y=o.mark?-5:0;s.objects.push_back(o);
      f.v.y=15.6f;f.grounded=false;f.recovered=true;f.coyote=0;
    }
    return;
  }
  if(profile.id=="f33" || profile.id=="f35"){
    if(f.action==Action::Signature)return;
    if(v==3 && !f.change_wait){f.trainer=(f.trainer+1)%3;f.change_wait=140;f.protection=25;cue(s,"jump");}
    if(v==2){f.grounded=false;f.coyote=0;f.recovered=true;f.v={0,9};}
    return;
  }
  if(profile.id=="f31"){
    if(f.action==Action::Signature)return;
    if(v==2){f.grounded=false;f.coyote=0;f.recovered=true;f.v={0,9};return;}
    if(v==3 && f.option){
      for(auto& o:s.objects)if(o.source_profile==f.profile && o.owner==i && o.kind==Object::Kind::Wave && o.pressure==3)o.mark=true;
      return;
    }
    Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;o.pressure=v;
    o.life=v==3?601:84;o.radius=.34f;
    o.p=f.p+glm::vec2(f.facing*(v==3?.69f:.72f),v==3?.19f:v==1?.99f:1.26f);
    if(!v){o.v={f.facing*(f.option?7.6f:4.8f),1.8f};o.impact={f.option?4.25f:.9f,0,0,0};}
    if(v==1)o.v.x=f.facing*9.76f;
    s.objects.push_back(o);return;
  }
  if(profile.id=="f29"){
    if(f.action==Action::Signature)return;
    if(!v){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.p=f.p+glm::vec2(.78f*f.facing,1.14f);o.life=46;o.radius=.36f;o.v.x=12*f.facing;
      o.pressure=f.charge;o.impact={4+2.f*f.charge/48,1,1,17};s.objects.push_back(o);
    }
    if(v==2){f.v={1.97f*f.facing,13.3f};f.grounded=false;f.recovered=true;f.coyote=0;}
    return;
  }
  if(profile.id=="f27"){
    if(f.action==Action::Special && v==2){
      f.v={f.facing*3.4f,13.7f};f.grounded=false;f.coyote=0;f.recovered=true;
    }
    return;
  }
  if(profile.id=="f25e"){
    if(f.action==Action::Special){
      if(v==2){f.v={f.facing*1.45f,14.2f};f.grounded=false;f.recovered=true;f.coyote=0;}
      if(!v && f.charge==48 && s.on("percent"))f.percent+=10;
    }
    return;
  }
  if(profile.id=="f21e"){
    if(f.action==Action::Special && v==2){f.v={f.facing*3.1f,13.9f};f.grounded=false;f.recovered=true;f.coyote=0;f.protection=4;}
    return;
  }
  if(profile.id=="f20"){
    if(f.action==Action::Signature)return;
    if(!v){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.p=f.p+glm::vec2(.88f*f.facing,.96f);o.life=41;o.radius=.35f;o.v.x=16*f.facing;
      o.impact={3,2,2,19};s.objects.push_back(o);
    }else if(v==1)f.v={14.f*f.facing,0};
    return;
  }
  if(profile.id=="f18"){
    if(f.action==Action::Special && v==2){
      f.grounded=false;f.recovered=true;f.coyote=0;f.v={f.facing*3.f,11.3f};
    }
    return;
  }
  if(profile.id=="f16")return;
  if(profile.id=="f15"){
    if(f.action==Action::Signature)return;
    if(v==1){f.v.x=4.8f*f.facing;f.option=f.duo.lost?1:f.duo.stagger?2:0;}
    if(v==2){
      f.option=f.duo.lost || f.duo.stagger;
      f.grounded=false;f.recovered=true;f.coyote=0;f.v={f.facing*1.88f,f.option?6.2f:14.4f};
    }
    return;
  }
  if(profile.id=="f14"){
    if(f.action==Action::Signature){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto& b=s.fighters[j];
        if(glm::length(b.p+glm::vec2(0,.9f)-f.halo_target)<1.42f)
          hit(s,i,j,{40,13,16,39},b.p.x<f.p.x?-1:1,Action::Signature);
      }
    }else if(v==1)f.v.x=f.facing*4.3f;
    else if(v==2){
      if(f.started_air){f.grounded=false;f.recovered=true;f.v.y=11.1f;f.coyote=0;}
      f.v.x=f.facing*3.2f;
    }else if(v==3 && !f.started_air){f.grounded=false;f.v={f.facing*.88f,8.26f};f.coyote=0;}
    return;
  }
  if(profile.id=="f13"){
    if(f.action==Action::Signature){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto& b=s.fighters[j];float dist=glm::length(b.p-f.p);
        if(dist>10.f || b.shield)continue;
        if(hit(s,i,j,{dist<2.25f?30.f:dist<5?20.f:10.f,0,0,0},f.facing,Action::Signature)){
          b.stun=140;b.hurt_pose=4;b.launch=b.v={};
        }
      }
      for(float x:{-1.64f,0.f,1.64f}){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
        o.p=f.p+glm::vec2(x,2.78f);o.life=410;o.pressure=-1;s.objects.push_back(o);
      }
    }else if(v==1)f.v.x=f.facing*9.2f;
    else if(v==2){f.grounded=false;f.recovered=true;f.coyote=0;f.v={1.8f*f.facing,12.3f};}
    else if(v==3){
      if(!f.option){
        unsigned roll=random(s)%100;
        f.stored_light=roll<80?1:roll<94?2:roll<99?3:4;
      }else if(f.stored_light){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
        o.p=f.p+glm::vec2(.54f*f.facing,1.06f);o.v={8.5f*f.facing,1.12f+f.prev.y*5.f};o.life=104;o.radius=.43f;
        constexpr float strength[]={0,5,10,16,24};
        o.pressure=float(f.stored_light);o.impact={strength[f.stored_light],6,8,43};s.objects.push_back(o);f.stored_light=0;
      }
    }
    return;
  }
  if(profile.id=="f11"){
    if(f.action==Action::Signature)return;
    if(!v)f.v.x=3.2f*f.facing;
    if(v==1)f.v.x=11.4f*f.facing;
    if(v==2){f.v={2.45f*f.facing,13.6f};f.grounded=false;f.recovered=true;f.coyote=0;}
    if(v==3)f.v={f.facing*(f.started_air?8.2f:12.5f),f.started_air?-10.4f:0.f};
    return;
  }
  if(profile.id=="f10")return;
  if(profile.id=="f08"){
    if(f.action==Action::Signature)return;
    if(!v){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.p=f.p+glm::vec2(.45f*f.facing,f.started_air?.61f:.23f);o.life=100;o.radius=.41f;
      o.v={6.95f*f.facing,f.started_air?-5.f:0.f};o.pressure=f.started_air?1:0;
      o.impact={6,4,6,36};s.objects.push_back(o);
    }
    if(v==1){
      float tap=f.option?10.f:6.2f;
      f.move.impact.damage=tap+(21.4f-tap)*f.charge/48.f;
      f.v.x=f.facing*(9.5f+f.charge*.19f);f.v.y=1.7f;
    }
    return;
  }
  if(profile.id=="f07"){
    if(f.action==Action::Signature)return;
    if(!v){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.p=f.p+glm::vec2(.75f*f.facing,.794f);o.life=35;o.radius=.39f;o.v.x=15*f.facing;
      o.impact={3,0,0,0};s.objects.push_back(o);
    }else if(v==1)f.v={12.f*f.facing,0};
    return;
  }
  if (profile.custom()) {
    if((profile.id=="f60" || profile.id=="f60e")){
      bool final=f.action==Action::Signature;
      if(profile.id=="f60e" && final && f.finisher_kind==2){
        for(auto& foe:s.fighters){
          if(&foe==&f || !active(foe) || foe.protection || foe.stand || foe.held_by>=0 || foe.shield)continue;
          auto gap=foe.p-f.p;
          if(std::abs(gap.x)<=1.86f && std::abs(gap.y)<=2.6f)
            foe.p.x=f.p.x+std::clamp(gap.x,-.42f,.42f);
        }
      }
      if(profile.id=="f60e" && (final || f.command>=4))return;
      if(final && f.finisher_kind==1)return;
      if(!v || final){
        Object o{};o.owner=i;o.source_profile=f.profile;o.life=95;
        o.kind=final?Object::Kind::GrandWave:f.command==4?Object::Kind::FlareWave:Object::Kind::Wave;
        o.p=f.p+glm::vec2(.61f*f.facing,.91f);o.v={f.facing*(final?7.6f:6.6f+2.4f*f.power),0};
        o.radius=final?1.02f:.48f;o.pressure=f.power;
        o.impact={(9.f+.5f*f.power)*(f.command?1.2f:1.f),6,9,36};
        if(profile.id=="f60e")o.impact.damage=(4.5f+.5f*f.power)*(f.command?1.25f:1);
        s.objects.push_back(o);
      }else if(v==2){
        f.recovered=true;f.grounded=false;f.coyote=0;f.v={f.facing*2.9f,10.4f+1.35f*f.power};
      }
      return;
    }
    if(profile.id=="f59"){
      if(f.action==Action::Signature)return;
      if(v==2){
        f.recovered=true;f.grounded=false;f.coyote=0;f.v={0,8.4f};return;
      }
      Object o{};o.owner=i;o.source_profile=f.profile;o.life=220;o.impact=f.move.impact;
      o.kind=v==0?Object::Kind::TrickCan:v==1?Object::Kind::Clay:Object::Kind::Guest;
      for(const auto& old:s.objects)if(old.kind==o.kind && old.owner==i && old.life>0)return;
      if(v==0){o.p=f.p+glm::vec2(.52f*f.facing,.47f);o.v={4.6f*f.facing,3.4f};o.radius=.48f;}
      if(v==1){o.p=f.p+glm::vec2(.45f*f.facing,.66f);o.v={6.6f*f.facing,.86f};o.life=85;o.radius=.54f;}
      if(v==3){
        o.p=f.p+glm::vec2(.39f*f.facing,.61f);o.pressure=float(f.guest_cycle++%5);
        o.reflections=f.facing;o.life=103;
      }
      s.objects.push_back(o);return;
    }
    if(profile.id=="f58"){
      if(f.action==Action::Signature)return;
      if(v==1){f.v.x=f.facing*10.3f;return;}
      Object o{};o.owner=i;o.source_profile=f.profile;o.life=100;o.impact=f.move.impact;
      if(v==0){
        o.kind=Object::Kind::ClownOrb;o.pressure=f.charge/48.f;o.radius=.53f;
        o.p=f.p+glm::vec2(.58f*f.facing,.6f);o.v.x=f.facing*(7.8f+o.pressure*4);
      }else if(v==2){
        o.kind=Object::Kind::Buggy;o.p=f.p+glm::vec2(0,.64f);o.v={1.1f*f.facing,-1.f};o.radius=.91f;
        f.ejected=true;f.grounded=false;f.coyote=0;f.v={1.7f*f.facing,13.8f};f.recovered=true;
      }else {
        o.kind=Object::Kind::Walker;o.p=f.p+glm::vec2(.56f*f.facing,.32f);o.v.x=f.facing*3.35f;o.life=230;o.radius=.48f;
        for(auto& old:s.objects)if(old.kind==o.kind && old.owner==i)old.life=0;
      }
      s.objects.push_back(o);return;
    }
    if(profile.id=="f78"){
      if(f.action==Action::Signature)return;
      auto& z=f.sky;
      if(!v){
        z.tier=f.charge<16?0:f.charge<47?1:2;z.dir=f.facing;
        z.flare=f.p+glm::vec2(.83f*f.facing,1.13f);z.flight=z.tier==2?32:z.tier==1?42:54;
        z.fire_age=0;cue(s,"cell_pick");
      }
      if(v==1){
        z.surge=28;z.charge=f.charge;z.side=f.facing;z.shadow=f.p+glm::vec2(f.facing*.82f,1.19f);
      }
      if(v==2){
        f.grounded=!f.started_air && z.axis.y<=0;f.coyote=0;f.recovered=true;
        f.v=z.axis*(z.octa?10.6f:14.8f);
      }
      return;
    }
    if(profile.id=="f77"){
      if(f.action==Action::Signature)return;
      auto& w=f.bench;
      if(v==0){
        if(f.option==2){
          if(std::abs(f.p.x)>s.arenas[s.arena].ground.back().right+4 || f.p.y>10.f || f.p.y< -3.f)return;
          glm::vec2 pos={std::round(f.p.x/.8f)*.8f,f.p.y-.8f};
          for(auto& b:w.tiles)if(b.life && glm::length(b.pos-pos)<.75f)return;
          for(int mat=0;mat<4;++mat)if(w.stock[mat]){
            for(auto& b:w.tiles)if(!b.life){
              b={pos,120+mat*60,mat};--w.stock[mat];f.v.y=0;f.grounded=false;cue(s,"item");return;
            }
            break;
          }
        }else if(f.option==1){
          if(w.bench_hp<=0 || glm::length(w.table-f.p)>=1.35f)return;
          for(int mat=5;mat>=1;--mat){
            int cost=mat==3?4:mat<=2?2:1;
            if(w.stock[mat]<cost)continue;
            w.stock[mat]-=cost;w.level=mat-1;
            static const int uses[]={12,20,28,9,36};w.durability.fill(uses[w.level]);cue(s,"cell_pick");return;
          }
        }else{
          static const int vein[]={1,0,2,3,1,2,6,3,0,4,1,3,2,6,3,5};
          int mat=vein[w.cycle++%16];
          w.stock[mat]=std::min(mat==5?1:mat==4?2:mat==3?8:16,w.stock[mat]+1);
          int tool=mat==1?2:1;w.durability[tool]=std::max(0,w.durability[tool]-1);cue(s,"item");
        }
      }else if(v==1){
        --w.stock[3];w.powered=w.stock[4] && w.stock[6];
        if(w.powered){--w.stock[4];--w.stock[6];}
        w.riding=true;w.cart=f.p;w.cart_dir=f.facing;w.cart_ticks=69;w.cart_hits=w.rail=0;w.prisoner=-1;
      }else if(v==2){f.grounded=false;f.coyote=0;f.v={5.82f*f.facing,10.8f};f.recovered=true;}
      else if(f.option==3){
        if(w.stock[6] && !w.wired && glm::length(f.p-w.box)<5.2f){--w.stock[6];w.pad=f.p;w.wired=true;}
      }else{
        if(w.stock[0]+w.stock[1]+w.stock[2]+w.stock[3]<3)return;
        for(int j=0;j<3;++j)for(int m=0;m<4;++m)if(w.stock[m]){--w.stock[m];break;}
        w.box=f.p+glm::vec2(.94f*f.facing,0);w.fuse=94;w.wired=false;
      }
      return;
    }
    if(profile.id=="f76"){
      if(f.action==Action::Signature)return;
      if(v==2 && !f.started_air){f.v.y=12.3f;f.grounded=false;f.coyote=0;f.protection=6;}
      if(v==3){f.glove=(f.glove+1)%3;cue(s,"cell_pick");}
      return;
    }
    if(profile.id=="f75"){
      if(f.action==Action::Signature)return;
      if(!v){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
        bool charged=f.charge==48;
        o.p=f.p+glm::vec2(.66f*f.facing,1.38f);o.v={f.facing*(charged?23.2f:14.5f),0};
        o.pressure=charged?2:1;o.life=89;o.radius=charged?.43f:.21f;
        o.impact=charged?Impact{29,11,16,41}:Impact{12,6,8,41};s.objects.push_back(o);
      }
      if(v==2){f.v.y=1.5f;f.coyote=0;}
      return;
    }
    if(profile.id=="f74"){
      if(f.action==Action::Signature || f.command>=5)return;
      if(!v){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
        o.pressure=f.started_air?2:1;o.p=f.p+glm::vec2(f.facing*.66f,f.started_air?.74f:.38f);
        o.v={f.facing*(f.strong_input?9.32f:6.38f),0};o.life=f.started_air?13:87;o.radius=.58f;
        o.impact={float(8+(f.strong_input?1:0)+(f.started_air?2:0)),6,8,40};s.objects.push_back(o);
        if(f.started_air)f.v.y=1.23f;
      }
      if(v==2 || v==3){f.grounded=false;f.coyote=0;f.v.y=v==2?7.4f:6.3f;if(v==2)f.recovered=true;}
      return;
    }
    if(profile.id=="f73"){
      if(f.action==Action::Signature)return;
      if(!v){
        f.option=f.prev.special?1:0;f.power=1;
        backpack_drop(s,i,f.option?2:1,1);
        if(f.option)f.move.total=160;
      }
      if(v==1 && f.option!=-1 && f.feathers){--f.feathers;f.wing_ticks=24;f.v={f.facing*11.6f,0};}
      if(v==2){backpack_drop(s,i,4);f.grounded=false;f.recovered=true;f.coyote=0;f.v.y=10.f+.09f*f.charge;}
      if(v==3)backpack_drop(s,i,3);
      return;
    }
    if(profile.id=="f72"){
      if(f.action==Action::Signature)return;
      if(v<3){
        const int cost[3][3]={{6,16,36},{8,18,42},{5,9,18}};
        f.power=f.charge>=48?2:f.charge>=20?1:0;
        int need=cost[v][f.power];
        if(f.mp<need){
          f.power=-1;cue(s,"ui_reject");
          if(v==2){f.grounded=false;f.v.y=2.41f;f.recovered=true;}
          return;
        }
        f.mp-=need;
        if(!v){
          f.bank=0;
          Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
          o.p=f.p+glm::vec2(.73f*f.facing,1.03f);o.v={f.facing*(7.1f+3.31f*f.power),0};
          o.life=61;o.radius=.44f+.19f*f.power;o.pressure=f.power+1;
          o.impact={9,7,10,44};s.objects.push_back(o);
        }
        if(v==2){f.grounded=false;f.recovered=true;f.coyote=0;f.v.y=6.4f+f.power*2.14f;}
      }else{
        if(f.spell==11){f.iron=300;f.move.total=312;if(!f.grounded)f.v.y=-15;}
        if(f.spell==14)f.oomph=600;
        if(f.spell==15)f.psyche=1;
        if(f.spell==16)f.haste=600;
        if(f.spell==17)f.bounce=720;
        if(f.spell==18){f.percent=std::max(0.f,f.percent-11);f.heals=std::max(0,f.heals-1);}
        if(f.spell==19){f.grounded=false;f.protection=54;f.v.y=15;}
        cue(s,"cell_pick");
      }
      return;
    }
    if(profile.id=="f71"){
      if(f.action==Action::Signature)return;
      if(v==1){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.pressure=f.spirit_ticks?2:1;
        o.life=48;o.radius=f.spirit_ticks?.56f:.37f;o.p=f.p+glm::vec2(.76f*f.facing,1.05f);
        o.v={10.7f*f.facing,-1.12f};o.impact={1,0,0,0};s.objects.push_back(o);
      }
      if(v==2 && f.levin){
        f.recovered=true;f.grounded=false;f.coyote=0;f.v.y=10.1f;f.protection=12;
      }
      return;
    }
    if(profile.id=="f70"){
      if(f.action==Action::Signature)return;
      if(v<2){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
        o.pressure=v?2:1;o.pulse_tick=0;o.life=v?94:360;
        if(v){
          o.p=f.p+glm::vec2(f.facing*1.06f,.8f);o.v={f.facing*1.1f,0};
          o.radius=1.09f+.63f*(f.charge/48.f);o.reflections=f.charge;f.stored_light=0;
        }else{
          o.p=f.p+glm::vec2(.03f,1.85f);o.radius=.63f;o.impact={14,7,9,65};f.power=1;
        }
        s.objects.push_back(o);
      }
      if(v==2){f.recovered=true;f.grounded=false;f.coyote=0;f.v.y=7;}
      if(v==3)f.move.reach=f.option==1?1.18f:2.61f+f.charge*.071f;
      return;
    }
    if(profile.id=="f69"){
      if(f.action==Action::Special && v==2){
        f.recovered=true;f.grounded=false;f.coyote=0;f.v={0,13};
      }
      return;
    }
    if(profile.id=="f68"){
      if(f.action==Action::Signature)return;
      if(!v){
        for(auto& o:s.objects)if(o.pulse_tick==-680-i){
          o.pulse_tick=-1;o.owner=i;o.touched=0;o.age=0;o.life=120;
          o.p=f.p+glm::vec2(.61f*f.facing,.84f);o.v={std::max(6.f,std::abs(o.v.x))*f.facing,1.15f};
          o.pocket_multiplier*=1.9f;f.stored_light=0;f.power=1;break;
        }
      }
      if(v==2){f.recovered=true;f.grounded=false;f.coyote=0;f.v={0,6.7f};f.power=2;}
      if(v==3){
        for(auto& o:s.objects)if(o.owner==i && o.kind==Object::Kind::Wave && o.pressure==4 && o.life>0){
          if(o.pulse_tick<0)o.pulse_tick=0;
          f.power=1;return;
        }
        if(!f.grounded)return;
        Object o{};o.kind=Object::Kind::Wave;o.pressure=4;o.source_profile=f.profile;o.owner=i;
        o.p=f.p+glm::vec2(.65f*f.facing,.03f);o.life=600;o.radius=.99f;s.objects.push_back(o);
      }
      return;
    }
    if(profile.id=="f67"){
      if(f.action==Action::Signature || v==3)return;
      if(v==2){f.recovered=true;f.grounded=false;f.coyote=0;f.v={0,8.8f};return;}
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.life=v?285:85;o.radius=.44f;o.pressure=float(v);o.impact=f.move.impact;
      o.p=f.p+glm::vec2(.77f*f.facing,v?1.23f:.95f);
      o.v={f.facing*(v?10.7f:9.1f),0};
      if(v)f.ejected=true;
      s.objects.push_back(o);return;
    }
    if(profile.relic()){
      if(f.action==Action::Signature)return;
      if(v==2){f.grounded=false;f.recovered=true;f.coyote=0;f.v={0,12.7f};return;}
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;
      o.life=110;o.radius=.43f;o.pressure=float(v);o.impact=f.move.impact;
      o.p=f.p+glm::vec2(.55f*f.facing,1.12f);
      if(!v)o.v={6.3f*f.facing,6.4f};
      if(v==1){
        for(auto& other:s.objects)if(other.owner==i && other.kind==o.kind && other.pressure==1 && other.life>0)return;
        o.v={f.facing*(f.levin?11.1f:8.7f),0};o.p.y-=.31f;o.impact.damage=f.levin?8:6;
      }
      if(v==3)o.v={6.8f*f.facing,-1.16f};
      s.objects.push_back(o);return;
    }
    if(profile.id=="f65")return;
    if(profile.id=="f64"){
      if(f.action==Action::Signature)return;
      if(v==2){
        f.recovered=true;f.grounded=false;f.coyote=0;f.v={0,13.65f};
      }else if(v==3){
        f.uses[0]-=25;
        Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Bomb;
        o.p=f.p+glm::vec2(.55f*f.facing,.88f);
        o.pressure=f.charge/48.f;o.v={f.facing*(4.5f+4*o.pressure),2.9f};
        o.life=65;o.radius=.35f;o.impact={9.4f+5.6f*o.pressure,7,11,49};s.objects.push_back(o);
      }
      return;
    }
    if(profile.id=="f63"){
      if(f.action==Action::Signature)return;
      if(v==1){
        if(f.started_air){
          f.stored_light+=8;f.v={f.facing*7.4f,f.reverse?-11.f:6.45f};
        }else f.v.x=9.4f*f.facing;
      }else if(v==2){
        f.recovered=true;f.grounded=false;f.coyote=0;
        f.stored_light+=10;f.v={0,10.3f};
      }
      return;
    }
    if(profile.id=="f62"){
      if(f.action==Action::Signature)return;
      if(!v){
        Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;o.life=77;
        o.p=f.p+glm::vec2(.67f*f.facing,.87f);o.v={f.facing*(7.f+.12f*f.charge),0};
        o.radius=.37f+.005f*f.charge;o.pressure=f.charge/48.f;o.impact={4+7*o.pressure,0,0,0};s.objects.push_back(o);
      }else if(v==1){
        const auto& arena=s.arenas[s.arena];
        const float x=f.p.x+f.facing*.88f;
        float surface=ground_at(arena,x);
        for(const auto& ledge:arena.shelves)if(over(ledge,x) && floor_at(ledge,x)<=f.p.y+.15f)
          surface=std::max(surface,floor_at(ledge,x));
        if(surface>=f.p.y-1.22f && surface<=f.p.y+.15f){f.v={};f.option=1;}
        else {f.option=0;f.move.total=f.frame+19;}
      }else if(v==2){
        f.recovered=true;f.grounded=false;f.coyote=0;f.v={f.facing*1.88f,8.8f};
      }
      return;
    }
    if(profile.id=="f61"){
      if(f.action==Action::Signature)return;
      if(!v){
        Object o{};o.owner=i;o.source_profile=f.profile;o.life=94;
        o.kind=f.levin?Object::Kind::FlareWave:Object::Kind::Wave;
        o.p=f.p+glm::vec2(.63f*f.facing,.84f);o.v={f.facing*(f.levin?11.f:8.5f),0};
        o.radius=.61f;o.pressure=f.started_air?.8f:1.f;
        o.impact={8*o.pressure,6,9,36};s.objects.push_back(o);
      }else if(v==2){
        f.grounded=false;f.coyote=0;f.v={f.facing*1.45f,f.levin?15.8f:10.6f};f.recovered=!f.levin;
      }
      return;
    }
    if(profile.id=="f57") {
      if(f.action==Action::Signature)return;
      if(!v) {
        constexpr int seconds[]={6,8,6,10,8},delay[]={18,16,16,14,16};
        int pick=f.slope;
        if(f.cooldown[pick]>0){cue(s,"ui_reject");return;}
        if(f.art>=0)f.cooldown[f.art]=60*delay[f.art];
        f.art=pick;f.art_time=60*seconds[pick];f.cooldown[pick]=60*delay[pick];
      }
      if(v==1){f.grounded=false;f.v={8.f*f.facing,4.2f};f.coyote=0;}
      if(v==2){f.grounded=false;f.v={1.45f*f.facing,12.3f};f.recovered=true;f.coyote=0;}
      return;
    }
    if(profile.id=="f56") {
      if(f.action==Action::Signature) return;
      int tier=f.charge/16;
      int cost=v==0?(tier==0?1:tier==1?3:tier==2?5:8):v==2?2:1;
      f.uses[v+1]=std::max(0,f.uses[v+1]-cost);
      if(!f.uses[v+1])f.restore[v+1]=v==2?360:720;
      if(v==2){f.v.y=9.f;f.grounded=false;f.coyote=0;f.recovered=true;}
      else if(v<2) {
        Object o{};o.owner=i;o.source_profile=f.profile;o.life=70;o.radius=.59f;
        o.impact=f.move.impact;o.kind=v?Object::Kind::Kindle:Object::Kind::Volt;
        o.p=f.p+glm::vec2(.58f*f.facing,.83f);o.pressure=tier;
        if(v)o.v={f.facing*6.5f,-1.1f};
        else {
          o.v.x=f.facing*(tier==3?21.f:10.f);
          if(tier==1)o.impact.damage=11;
          if(tier==2)o.impact={6,0,0,0};
          if(tier==3)o.impact={2.6f,0,0,0};
        }
        s.objects.push_back(o);
      }
      return;
    }
    if(profile.id=="f55") {
      if(f.action==Action::Signature || v==1) return;
      Object o{};o.owner=i;o.source_profile=f.profile;o.life=95;o.impact=f.move.impact;
      if(v==0) {
        o.kind=Object::Kind::Fruit;o.p=f.p+glm::vec2(.45f*f.facing,.74f);o.radius=.51f;
        int k=std::min(7,f.charge/8);
        const float points[]={4.3f,6,7.5f,9.5f,12,9,7.5f,16};
        o.pressure=float(k);o.impact.damage=points[k];o.v.x=f.facing*(k==7?16.f:k==4?5.4f:8.f);
        if(k==0 || k==1 || k==3 || k==6)o.v.y=1.5f;
      } else {
        o.kind=v==2?Object::Kind::Pad:Object::Kind::Hydrant;
        for(auto& old:s.objects)if(old.owner==i && old.kind==o.kind)old.life=0;
        o.life=v==2?260:310;o.radius=.61f;
        if(v==2) {
          o.p=f.p;f.v.y=10.8f;f.grounded=false;f.recovered=true;f.coyote=0;
          o.pressure=1;f.slope=1;
        } else {
          o.p=f.p+glm::vec2(.64f*f.facing,1.17f);o.v.y=-3.7f;
        }
      }
      s.objects.push_back(o);return;
    }
    if(profile.id=="f54") {
      if(f.action==Action::Special && v==2) {
        f.p+=3.65f*glm::normalize(f.halo_target);
        f.protection=11;f.grounded=false;f.v={};f.launch={};f.coyote=0;f.recovered=true;
      }
      if(f.action==Action::Special && v==1) {
        Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Corona;
        o.p=f.p+glm::vec2(2.94f*f.facing,.84f);o.life=20;o.radius=.86f;o.impact=f.move.impact;
        s.objects.push_back(o);
      }
      return;
    }
    if(profile.id=="f53") {
      if(f.action==Action::Signature) return;
      if(v==2) {
        f.grounded=false;f.recovered=true;f.coyote=0;
        f.v={f.facing*(f.option==2?5.f:1.2f),f.option==2?15.f:12.8f};
      } else if(v<2 || f.option==1) {
        using K=Object::Kind;
        Object o{};o.owner=i;o.source_profile=f.profile;o.life=80;
        o.p=f.p+glm::vec2(.59f*f.facing,.78f);o.radius=.52f;
        o.impact=f.move.impact;o.pressure=f.charge/48.f;
        if(v==0) {
          o.kind=f.option==1?K::Flash:f.option==2?K::Petal:K::Prism;
          if(!f.option) o.impact.damage=4+22*o.pressure;
          o.v.x=f.facing*(f.option==1?19.f:10.f);
        } else if(v==1) {
          o.kind=f.option==1?K::Veil:f.option==2?K::Comet:K::Pillar;
          if(f.option==1) o.impact.damage=12.1f+5.9f*o.pressure;
          if(f.option==2) {o.pressure=f.reverse?1:0;o.impact.damage=f.reverse?14.5f:7.5f;}
          o.v.x=f.facing*(f.option==2 && f.reverse?14.f:7.f);
        } else {o.kind=K::Drop;o.v={2.f*f.facing,-1.7f};}
        s.objects.push_back(o);
      }
      return;
    }
    if (profile.id=="f52" && f.action==Action::Special) {
      if ((v==0 && f.option<2) || (v==1 && f.option==2)) {
        Object o{};o.owner=i;o.source_profile=f.profile;o.life=84;
        o.kind=v==1?Object::Kind::Chakram:f.option?Object::Kind::LightDisc:Object::Kind::Gale;
        o.p=f.p+glm::vec2(.59f*f.facing,.77f);o.pressure=f.reverse?1.f:0.f;
        o.v={f.facing*(v==1?(f.reverse?13.f:4.f):f.option?10.f:6.8f),0};o.radius=.48f;
        o.impact=f.move.impact;s.objects.push_back(o);
      } else if (v==1) {
        f.v.x=f.facing*11.f;
        if(!f.option) {f.grounded=false;f.v.y=4.f;}
      } else if (v==2 && (f.option!=2 || f.started_air)) {
        f.v={f.facing*(f.option==1?5.5f:1.8f),12.9f};f.grounded=false;f.recovered=true;f.coyote=0;
      } else if(v==3 && f.option==2) {
        f.v.x=11*f.facing;if (f.started_air) f.v.y=-11;
      }
      return;
    }
    if (profile.id=="f51" && f.action==Action::Special) {
      if (v==0 && !f.option) {
        Object ball{};ball.kind=Object::Kind::ShotPut;ball.owner=i;ball.source_profile=f.profile;
        ball.p=f.p+glm::vec2(.59f*f.facing,1.12f);ball.v={6.6f*f.facing,3.f};
        ball.life=115;ball.impact=f.move.impact;ball.radius=.42f;s.objects.push_back(ball);
      }
      if (v==1) f.v.x=f.facing*(f.option==1?12.5f:6.6f);
      if (v==2 || (v==3 && f.option!=2)) {
        f.grounded=false;f.coyote=0;
        if(v==2) { f.recovered=true;f.v={f.facing*(f.option==1?6.4f:1.6f),f.option==1?9.3f:12.6f}; }
        else f.v={f.facing*(f.option==1?5.1f:1.1f),7.1f};
      }
      return;
    }
    if (profile.id=="f50" && f.action==Action::Special) {
      if (v==0) {
        Object o{};o.kind=Object::Kind::WaterStar;o.owner=i;o.source_profile=f.profile;
        o.pressure=f.charge/48.f;o.life=61;o.radius=.37f+.19f*o.pressure;
        o.p=f.p+glm::vec2(.59f*f.facing,.83f);o.v={f.facing*(11.f-5.f*o.pressure),0};
        o.impact={3.f+7.8f*std::min(1.f,f.charge/47.f),4,7,38};s.objects.push_back(o);
      } else if (v==1) {
        f.p.x+=f.facing*(1.82f+.052f*f.charge);
        f.protection=4;
      } else if (v==2) {
        f.recovered=true;f.grounded=false;f.coyote=0;
      }
      return;
    }
    if (profile.id=="f22" && f.action==Action::Special) {
      if (v==2) {
        if (!f.grounded) { f.v={f.facing*2.1f,13.6f}; f.recovered=true; f.coyote=0; }
        return;
      }
      Object o{};
      o.owner=i; o.source_profile=f.profile; o.impact=f.move.impact;
      o.p=f.p+glm::vec2(.52f*f.facing,.84f);
      o.pressure=f.charge/48.f;
      if (v==0) {
        o.kind=Object::Kind::FireArrow; o.life=43; o.radius=.38f;
        o.v={f.facing*(10.f+8.f*o.pressure),0};
        o.impact.damage=4.f+8.f*o.pressure;
      } else if (v==1) {
        o.kind=Object::Kind::ReturningArc; o.life=91; o.radius=.43f;
        o.v={f.facing*9.f,1.8f};
      } else {
        o.kind=Object::Kind::Bomb; o.life=43; o.radius=.29f;
        o.pressure=f.prev.special?1.f:0.f;
        o.v={f.facing*4.5f,2.2f};
      }
      s.objects.push_back(o);
      return;
    }
    const auto& m=profile.technique[f.action==Action::Signature?4:v];
    voice(s, profile.id+(s.ticks%2?"_effort_1":"_effort_2"));
    if (m.dx!=0) f.v.x=m.dx*f.facing;
    if (m.dy!=0) {f.v.y=m.dy; f.grounded=false; f.coyote=0;}
    if (f.action==Action::Special && v==2) f.recovered=true;
    if (f.action==Action::Special && v==profile.windup) {
      const float energy=f.charge/48.f;
      f.move.impact.damage+=8.f*energy;
      f.move.impact.base+=3.f*energy;
      f.move.impact.growth+=4.f*energy;
      f.move.reach+=.35f*energy;
    }
    return;
  }
  if (profile.starfloat) {
    voice(s, profile.id+(s.ticks%2?"_effort_1":"_effort_2"));
    if(!v && f.stored_light){
      const int source=f.stored_light-1;
      if(s.profiles[source].mario){
        Object shot{};shot.kind=Object::Kind::Ember;shot.owner=i;shot.source_profile=source;
        shot.p=f.p+glm::vec2(.48f*f.facing,.52f);
        shot.v={7.2f*f.facing,-2.4f};shot.life=40;shot.radius=.38f;shot.impact=s.profiles[source].specials[0].impact;shot.impact.damage=5;s.objects.push_back(shot);
      }
    }
    if(v==1){f.move.impact.damage=(f.started_air?16:19)+f.charge*(f.started_air?12.f:16.f)/48;f.v.x=f.facing*1.24f;}
    if (v==2) {
      f.v={f.facing*.86f,11.2f}; f.grounded=false;
      f.recovered=true; f.coyote=0;
    }
    if (v==3) { f.v={0,-14.f}; f.grounded=false; }
    return;
  }
  if (profile.flutter) {
    voice(s, profile.id+(s.ticks%2?"_effort_1":"_effort_2"));
    f.flutter_left=0;
    if (v==1) { f.v.x=9.f*f.facing; cue(s,"roll"); }
    if (v==2) {
      f.v.y=std::max(f.v.y,5.2f);
      f.grounded=false;f.recovered=true;f.coyote=0;
      Object egg{};egg.owner=i;egg.source_profile=f.profile;egg.kind=Object::Kind::LobEgg;
      egg.life=85;egg.radius=.46f;egg.impact={6,5,8,62};
      egg.p=f.p+glm::vec2(.44f*f.facing,1.21f);egg.v={f.facing*(6.32f+f.slope*1.52f),6.12f-.8f*f.slope};
      s.objects.push_back(egg);
    }
    if (v==3) { f.v={0,-14.f}; f.grounded=false; }
    return;
  }
  if(profile.id=="f04"){
    if(f.action==Action::Signature){cue(s,"hit_heavy");return;}
    voice(s, profile.id+(s.ticks%2?"_effort_1":"_effort_2"));
    if(v==2){f.v={2.6f*f.facing,13.f};f.grounded=false;f.coyote=0;f.recovered=true;return;}
    Object o{};o.owner=i;o.source_profile=f.profile;
    o.p=f.p+glm::vec2((v?.969f:.929f)*f.facing,1.384f);
    if(!v){
      o.kind=Object::Kind::Pulse;o.pressure=f.charge/48.f;o.radius=.31f+.21f*o.pressure;
      o.v.x=f.facing*(9.6f+2.4f*o.pressure);o.life=54;
      o.impact={5+23*o.pressure,4+5*o.pressure,6+6*o.pressure,32};
      f.v.x-=f.facing*(.35f+1.2f*o.pressure);
    }else if(v==1){
      o.kind=Object::Kind::SolarComet;o.pressure=float(f.option);o.v.x=f.facing*(f.option?13.2f:7.4f);
      o.radius=.38f;o.life=83;o.impact={f.option?12.f:8.f,6,10,35};
    }else{
      o.kind=Object::Kind::SolarSeed;o.life=43;o.p=f.p+glm::vec2(.26f*f.facing,.33f);
      o.v.x=1.09f*f.facing;o.radius=.52f;o.impact={4,0,0,0};
      f.v={-1.66f*f.facing,3.6f};f.grounded=false;f.coyote=0;cue(s,"roll");
    }
    s.objects.push_back(o);return;
  }
  if(profile.id=="f04e"){
    if(f.action==Action::Signature)return;
    if(v==2){f.v={3.6f*f.facing,12.6f};f.grounded=false;f.recovered=true;f.coyote=0;return;}
    Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Pulse;
    o.p=f.p+glm::vec2(.84f*f.facing,1.09f);o.prop=1;
    if(!v){
      o.pressure=f.f04e.energy/125.f;o.life=61;o.radius=.23f+.36f*o.pressure;
      o.v.x=f.facing*(10.f+5*o.pressure);
      o.impact={f.f04e.energy==125?28.f:5+21.1f*o.pressure,6+4*o.pressure,6+7*o.pressure,40};
      f.v.x-=f.facing*(.6f+o.pressure*2.4f);f.f04e.energy=0;
    }else if(v==1){
      o.prop=f.f04e.fast?3:2;o.life=f.f04e.fast?68:101;o.radius=.32f;o.v.x=(f.f04e.fast?1.8f:7.4f)*f.facing;
      o.impact={f.f04e.fast?12.f:8.f,6,8,39};
    }else{
      o.prop=4;o.p=f.p+glm::vec2(.38f*f.facing,.32f);o.v.y=-.4f;o.life=91;o.radius=.46f;
      o.impact={4,0,0,90};f.v.y=4.2f;f.grounded=false;
    }
    s.objects.push_back(o);return;
  }
  if(profile.id=="f09")return;
  if(profile.id=="f12")return;
  if(profile.id=="f13e")return;
  if(profile.id=="f17")return;
  if(profile.id=="f19"){
    if(f.action==Action::Special&&!v){
      Object o{};o.kind=Object::Kind::Pulse;o.prop=f.startedAir?2:1;o.owner=i;o.source_profile=f.profile;o.life=f.startedAir?101:85;
      o.p=f.p+glm::vec2(.47f*f.facing,.54f);o.radius=.35f;o.v={f.facing*6.35f,f.startedAir?-6.5f:1.65f};o.impact={f.startedAir?10.f:7.f,5,6,51};s.objects.push_back(o);
    }
    return;
  }
  if(profile.id=="f21")return;
  if(profile.id=="f24"){
    if(f.action==Action::Signature)shade(s,f,i,2);
    else if(!v)shade(s,f,i,0);
    return;
  }
  if(profile.id=="f25")return;
  if(profile.id=="f26")return;
  if(profile.id=="f28"){
    if(f.action==Action::Special&&v==0){
      Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.owner=i;o.prop=1;o.pressure=f.charge/60.f;
      o.impact={3.27f+5.33f*o.pressure,3,4,38};o.radius=.22f;o.life=46;
      o.p=f.p+glm::vec2(.45f*f.facing,1.04f);
      o.v=(10.f+5.4f*o.pressure)*(f.f28.rushY==2?glm::vec2(0,1):glm::vec2(f.facing,0));
      s.objects.push_back(o);
    }return;
  }
  if(profile.id=="f28e"){
    if(f.action==Action::Special&&v==0){
      Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.owner=i;o.prop=1;o.pressure=f.charge/60.f;
      o.impact={5.5f+8.5f*o.pressure,4,6,38};o.radius=.26f;o.life=41;
      o.p=f.p+glm::vec2(.45f*f.facing,1.04f);
      o.v=(12.f+8.f*o.pressure)*(f.f28e.rushY==2?glm::vec2(0,1):glm::vec2(f.facing,0));
      s.objects.push_back(o);
    }return;
  }
  if(profile.id=="f30")return;
  if(profile.id=="f32")return;
  if(profile.id=="f34")return;
  if(profile.id=="f36")return;
  if(profile.id=="f37")return;
  if(profile.id=="f39"){
    if(f.action==Action::Special&&v==1){
      Object o{};o.kind=Object::Kind::Pulse;o.prop=1;o.pressure=float(f.f39.jet);o.owner=i;o.source_profile=f.profile;o.life=146;
      o.p=f.p+glm::vec2(.94f*f.facing,1.f);o.v={(f.f39.aim>0?4.5f:f.f39.aim<0?11.f:8.5f)*f.facing,3.6f+3.8f*f.f39.aim};
      o.radius=.32f;o.impact={14,6,10,49};s.objects.push_back(o);
    }
    return;
  }
  if(profile.id=="f41"){
    if(f.action==Action::Special&&!v){
      Object o{};o.kind=Object::Kind::Pulse;o.prop=1;o.owner=i;o.source_profile=f.profile;o.life=53;
      o.pressure=f.f41.auraCharge/99.f;o.p=f.p+glm::vec2(.75f*f.facing,.97f);o.v={(8+6*o.pressure)*f.facing,0};
      o.radius=(.27f+.33f*o.pressure)*aura(s,f);o.impact={6+11.2f*o.pressure,6,10,43};
      s.objects.push_back(o);f.f41.auraCharge=0;
    }
    return;
  }
  if(profile.id=="f42"){
    if(f.action==Action::Special&&v==2){f.grounded=false;f.coyote=0;return;}
    if(f.action==Action::Special&&v==1)return;
    Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;
    o.p=f.p+glm::vec2(.57f*f.facing,1.23f);
    if(f.action==Action::Signature){o.prop=4;o.life=110;o.overdrive=true;o.v={12.f*f.facing,0};o.radius=.53f;}
    else if(v==0){
      if(f.f42.beam<60)return;
      bool full=f.f42.beam>=1200;o.prop=full?2:1;o.life=full?43:20;o.v={(full?18.f:21.f)*f.facing,8.f*f.f42.aim};o.radius=full?.41f:.26f;
      o.impact={full?15.f:4.5f,5,9,41};f.f42.beam=0;
    }else{
      float u=f.f42.windup/98.f;o.pressure=u;o.prop=3;o.life=285;o.radius=.28f;o.p.y-=.48f;
      o.v={(7+8*u)*f.facing,1};o.impact={3.6f+7.1f*u,5,9,58};f.f42.windup=0;
    }
    s.objects.push_back(o);return;
  }
  if(profile.id=="f44"){
    if(f.action==Action::Signature){
      Object o{};o.kind=Object::Kind::Pulse;o.prop=2;o.owner=i;o.source_profile=f.profile;o.life=24;o.overdrive=true;
      o.p=f.p+glm::vec2(.7f*f.facing,1.07f);o.v={13.f*f.facing,0};o.radius=.82f;s.objects.push_back(o);
    }
    if(f.action==Action::Special&&(v==1||v==2)){
      f.recovered=true;f.grounded=false;f.coyote=0;
    }
    return;
  }
  if(profile.id=="f46"){emitEnergy(s,f,i,f.action==Action::Signature?9:v+1);return;}
  if(profile.id=="f47"){
    if(f.action==Action::Signature)return;
    if(v==2){f.v={.65f*f.facing,8.7f};f.grounded=false;f.recovered=true;f.coyote=0;return;}
    if(v==3)return;
    Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.owner=i;
    if(v==0){
      o.pressure=f.f47.sun/90.f;o.prop=1;o.radius=.22f+.36f*o.pressure;
      o.v={f.facing*(8.6f+o.pressure*2.4f),0};o.impact={5+o.pressure*16,4+4*o.pressure,7+6*o.pressure,37};
      o.p=f.p+glm::vec2(.65f*f.facing,1.16f);o.life=70;
      if(f.f47.sun==90)f.percent=std::max(0.f,f.percent-2.f);
      f.f47.sun=0;f.f47.solarFire=false;
    }else{
      f.f47.headerWait=60;o.prop=2;o.radius=.35f;o.p=f.p+glm::vec2(.81f*f.facing,1.7f);o.life=164;
      o.v={8.4f*f.facing,f.f47.early?1.2f:-2.6f};
      o.impact={f.f47.early?12.3f:10.3f,5,7,39};
    }
    s.objects.push_back(o);return;
  }
  if(profile.id=="f49"){
    if(f.action==Action::Signature){f.v.x=f.facing*15;f.protection=33;}
    else if(v==0){
      if(f.f49.uppercut){f.v={2.1f*f.facing,6.f};f.grounded=false;}
      else {f.v.x=f.facing*(8.8f+f.charge*.107f)*(f.f49.fromAir?.78f:1.f);f.move.impact.damage=(12.f+18.f*f.charge/87.f-(f.f49.reversed?2.f:0.f))*(f.f49.fromAir?.8f:1.f);if(f.charge==87)f.move.total=144;}
    }else if(v==1){f.v.x=f.facing*10.5f;}
    else if(v==3 && f.f49.counter)f.v.x=f.facing*7.f;
    else if(v==2){f.v={1.1f*f.facing,f.grounded?12.15f:8.8f};f.grounded=false;f.recovered=true;f.coyote=0;}
    return;
  }
  if (profile.armored()) {
    const bool dark=profile.suit==Profile::Suit::Eclipse;
    voice(s, profile.id+(s.ticks%2?"_effort_1":"_effort_2"));
    if (f.action==Action::Signature || v==0) {
      Object pulse{};
      pulse.kind=Object::Kind::Pulse;
      pulse.source_profile=f.profile;
      pulse.overdrive=f.action==Action::Signature;
      pulse.pressure=pulse.overdrive?1.f:f.charge/48.f;
      pulse.owner=i;
      pulse.impact=f.move.impact;
      if (!pulse.overdrive) {
        pulse.impact.damage+=pulse.pressure*(dark?9.f:10.f);
        pulse.impact.base+=pulse.pressure*3.f;
        pulse.impact.growth+=pulse.pressure*4.f;
      }
      const float speed=pulse.overdrive?14.f:(dark?7.8f:9.6f)+2.4f*pulse.pressure;
      pulse.p=f.p+glm::vec2(.72f*f.facing,.69f*profile.height);
      pulse.v={speed*f.facing,0};
      pulse.radius=pulse.overdrive?.7f:.30f+.19f*pulse.pressure;
      pulse.life=pulse.overdrive?34:int(60.f*f.move.reach/speed);
      s.objects.push_back(pulse);
      f.v.x-=f.facing*(.35f+1.2f*pulse.pressure);
    } else if (v==1) {
      f.v.x=f.facing*(dark?8.1f:9.3f);
      if (dark && !f.grounded) f.v.y=2.8f;
    } else if (v==2) {
      f.v={f.facing*(dark?3.7f:2.6f),dark?12.1f:13.f};
      f.grounded=false; f.recovered=true; f.coyote=0;
    } else {
      f.v.x=f.facing*(dark?-5.5f:6.5f);
      f.protection=std::max(f.protection,6);
      if (!f.grounded) f.v.y=std::min(-5.f,f.v.y);
      cue(s,"roll");
    }
    return;
  }
  if(profile.id=="f03"){
    cue(s,v==2?"jump":"launch");
    if(v==2){
      if(f.startedAir){f.v={3.1f*f.facing,11.94f};f.grounded=false;f.recovered=true;f.coyote=0;}
      return;
    }
    if(v==3&&f.f03.trigger){
      for(auto& o:s.objects)if(o.target==i&&o.prop==3&&from_kit(s,o,"f03")&&!(o.wait==1&&o.owner!=i)){o.owner=i;o.wait=3;o.life=4;o.touched=0;f.f03.carry=false;}
      return;
    }
    Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Pulse;
    o.p=f.p+glm::vec2(.72f*f.facing,1.01f);
    if(!v){
      float power=f.charge/36.f;o.prop=1;o.life=47;o.radius=.36f;
      o.impact={(4+8*power)*(f.f03.extra?.75f:1.f),4+3*power,5+3*power,42};
      o.v={f.facing*(9.3f+7*power),1.03f};o.pressure=power;
      if(f.f03.extra){s.objects.push_back(o);o.wait=3;o.life+=3;o.p.y+=.13f;f.f03.extra=false;}
    }else if(v==1){
      o.prop=2;o.life=130;o.radius=.45f;o.pressure=f.f03.fast?1.2f:1.f;
      o.v={f.facing*8.6f*o.pressure,3.3f*f.f03.tilt};o.impact={8*o.pressure,5,6,47};
    }else{
      o.prop=3;o.target=i;o.life=1801;o.radius=.36f;o.wait=1;f.f03.carry=true;o.impact={1,2,1,50};
    }
    s.objects.push_back(o);return;
  }
  if((profile.id=="f79"||profile.id=="f80")){cue(s,v==2?"jump":"launch");return;}
























  if(profile.id=="f81"){cue(s,v==2?"jump":"launch");return;}
























  if(profile.id=="f82"){cue(s,v==2?"jump":"launch");return;}
























  if (profile.kong) {
    voice(s, profile.id + (s.ticks % 2 ? "_effort_1" : "_effort_2"));
    if (v==0) {
      const float power=std::min(10,f.charge/24)/10.f;
      f.move.impact.damage=10+(f.started_air?15.f:18.f)*power;
      f.move.impact.base+=4.f*power;
      f.move.impact.growth+=5.f*power;
      f.v.x=f.facing*(1.5f+power*2.f);
    } else if (v==1) {
      f.v.x=f.facing*6.4f;
    } else if (v==2) {
      f.v={f.facing*5.2f,f.started_air?11.6f:0.f};
      f.grounded=!f.started_air;
      f.recovered=f.started_air;
      f.coyote=0;
    } else if (f.grounded) {
      f.v.x=0;
      s.shake=std::max(s.shake,4);
      cue(s,"hit_heavy");
    } else f.v.y=std::min(f.v.y,-7.f);
    return;
  }
  if (profile.mario) {
    voice(s, profile.id + (s.ticks % 2 ? "_effort_1" : "_effort_2"));
    if (v == 1) return; // the moving cape is handled by the melee and object passes
    if (v == 2) {
      f.v = {f.facing * 2.6f, 12.8f};
      f.grounded = false;
      f.recovered = true;
      f.coyote = 0;
      return;
    }
    Object shot{};
    shot.owner = i;
    shot.impact = f.move.impact;
    if (v == 0) {
      shot.kind = Object::Kind::Ember;
      shot.p = f.p + glm::vec2(.58f * f.facing, .92f);
      shot.v = {7.2f * f.facing, -2.4f};
      shot.radius = .38f;
      shot.life = 40;
    } else {
      shot.kind = Object::Kind::Spray;
      shot.pressure = f.charge / 48.f;
      shot.p = f.p + glm::vec2(.58f * f.facing, 1.02f);
      shot.v = {f.facing * (8.4f + 3.f * shot.pressure), .45f+2.75f*f.slope};
      shot.radius = .5f;
      shot.life = 17 + f.charge/4;
      f.v.x -= f.facing * (.6f + shot.pressure);
    }
    s.objects.push_back(shot);
    return;
  }
  if (v == 2) {
    f.v.y = 12.8f; f.v.x += f.facing * (f.profile == 2 ? 4.f : 1.8f);
    f.grounded = false; f.recovered = true;
    return;
  }
  if (v == 1 && (f.profile == 1 || f.profile == 2 || f.profile == 5 || f.profile == 6)) {
    f.v.x = f.facing * (f.profile == 5 ? 14.f : 9.f);
    if (f.profile == 5) f.protection = 4;
  }
  if (v == 3 && f.profile == 2) f.v.x = -f.facing * 5.f, f.v.y = 4.f, f.grounded = false;
  Object o{};
  o.owner = i;
  voice(s, s.profiles[f.profile].id + (s.ticks % 2 ? "_effort_1" : "_effort_2"));
  o.impact = f.move.impact;
  o.p = f.p + glm::vec2(f.facing * .5f, .48f);
  if (v == 0 && f.profile != 5 && f.profile != 7) {
    o.v = {f.facing * 7.f, 0};
    if (f.profile == 4 || f.profile == 6) o.v.y = 2.2f;
    o.life = int((f.move.reach - .5f) * 60 / 7);
    const int sparks = f.profile == 1 ? 3 : 1;
    for (int k = 0; k < sparks; k++) {
      auto spark = o;
      if (sparks == 3) spark.v.y += (k - 1) * 2.7f;
      s.objects.push_back(spark);
    }
  }
  if ((v == 3 && f.profile <= 3 && f.profile != 1) || (v == 1 && f.profile == 4)) {
    o.p.x += f.facing * f.move.reach * .62f;
    o.life = 125;
    o.mark = f.profile == 0;
    o.slow = o.mark ? 0 : 65;
    o.radius = .85f;
    s.objects.push_back(o);
  }
}
void move_fighter(State& s, int i, const Input& in, const std::vector<Surface>& floors, const std::vector<Surface>& old_floors) {
  auto& f = s.fighters[i];
  auto& a = s.arenas[s.arena];
  const auto& p = s.profiles[f.profile];
  if(p.id=="f48"){
    if(f.star_wait){if(!--f.star_wait){f.star_mode=0;f.star_health=10;cue(s,"cell_pick");}}
    else if(f.star_mode==1){
      f.star_pos.x+=f.star_dir*(.185f+.066f*f.star_force);
      if(++f.star_age>=20)f.star_mode=2;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && !(f.star_hits&(1<<j))){
        auto g=f.star_pos-s.fighters[j].p;
        if(std::abs(g.x)<.66f && g.y>=-.13f && g.y<1.84f){
          hit(s,i,j,{5+11*f.star_force,5,8,42},f.star_dir,Action::Special);f.star_hits|=1<<j;
        }
      }
    }else if(f.star_mode==3){
      auto delta=f.p+glm::vec2(.42f*f.facing,1.f)-f.star_pos;
      if(glm::length(delta)<.37f)f.star_mode=0;else f.star_pos+=glm::normalize(delta)*.35f;
    }else if(f.star_mode==2 && glm::length(f.star_pos-f.p)>10)f.star_mode=3;
  }
  if(f.wing_ticks)--f.wing_ticks;
  if(p.id=="f72"){
    if(f.oomph)--f.oomph;
    if(f.bounce)--f.bounce;
    if(f.haste)--f.haste;
    if(f.iron)--f.iron;
    if(!f.iron && f.action!=Action::Special && !f.stand && s.ticks%60==0)f.mp=std::min(100.f,f.mp+1);
  }
  if(p.id=="f71"){
    if(f.apparition)--f.apparition;
    if(f.spirit_ticks){
      if(f.action!=Action::Signature)--f.spirit_ticks;
    }else if(!f.stand){
      f.rebellion+=.00925f;
      if(f.rebellion>=100){
        f.rebellion=0;f.spirit_ticks=1800;f.apparition=28;cue(s,"cell_pick");
      }
    }
  }
  if(f.hex_source>=0 && f.hex_source<int(s.fighters.size())){
    int tick=++f.hex_age;auto& caster=s.fighters[f.hex_source];
    bool open=f.greater_hex?tick<=12 && tick%3==0:tick==4;
    if(open || (tick>=30 && tick%30==0)){
      float damage=open?(f.greater_hex?(tick==12?2.5f:.5f):2.f):f.greater_hex?1.5f:1.f;
      if(s.on("percent"))f.percent+=damage;
      caster.dealt+=damage;++caster.hits;
      if(open && (!f.greater_hex || tick==12)){
        f.stun=11;f.launch={caster.facing*3.31f,4.18f};f.grounded=false;cue(s,"hit_light");
      }
    }
    if(tick>=240)f.hex_source=-1;
  }
  if(p.id=="f70" && f.chain_target>=0 && (f.chain_target>=int(s.fighters.size()) ||
      s.fighters[f.chain_target].grounded || !active(s.fighters[f.chain_target])))f.chain_target=-1;
  if(p.id=="f70" && f.grounded && f.action==Action::Neutral && !f.stun && in.y<0 && !in.x && !in.attack && !in.heavy && !in.special && !in.jump && !in.grab && !in.shield && !in.signature){
    for(auto& other:s.fighters)if(enemy(f,other) && int(&other-s.fighters.data())!=f.chain_target && !other.grounded && other.v.y<0 &&
      std::abs(other.p.x-f.p.x)<.61f && other.p.y-f.p.y>1.03f && other.p.y-f.p.y<1.71f){
      f.chain_target=int(&other-s.fighters.data());begin(f,Action::Jab,{3,5,20,1.13f,{4,7,6,88}},4);break;
    }
  }
  if(f.ink_coat && s.ticks%6==0 && s.ticks-f.damage_at>=60)--f.ink_coat;
  if(p.id=="f64" && f.action==Action::Neutral && !f.stun && f.grounded && in.shield && in.special && f.uses[0]<100){
    begin(f,Action::Special,{10,1,120,0,{}},0);f.option=1;f.shield=false;
  }
  if(p.id=="f63"){
    if(f.cooldown[0]>0)--f.cooldown[0];
    if(f.art_time>0 && f.chain_target>=0){
      f.art_time=0;f.power=0;f.protection=82;
      release_grab(s,i);begin(f,Action::Signature,{9,56,83,4.2f,{7,0,0,0}});
      for(auto& other:s.fighters)if(enemy(f,other))other.slow=0;
    }else if(f.art_time>0)--f.art_time;
  }
  if(p.id=="f61"){
    if(f.art_time>0 && !--f.art_time)f.halo_target.x=0;
    if(f.halo_target.x>=100 && !f.art_time){f.art_time=900;cue(s,"cell_pick");}
  }
  if(p.id=="f57") {
    for(int j=0;j<5;++j)if(j!=f.art && f.cooldown[j]>0)--f.cooldown[j];
    if(f.art_time>0 && --f.art_time==0)f.art=-1;
  }
  if(p.id=="f56") {
    constexpr int max_uses[]={8,20,6,18,3};
    for(int j=0;j<5;++j)if(f.restore[j]>0 && --f.restore[j]==0)f.uses[j]=max_uses[j];
  }
  if(f.change_wait>0)--f.change_wait;
  if(f.f03.carry&&!f.stun&&f.action==Action::Neutral&&((!f.grounded&&fresh(in.grab,f.prev.grab))||(p.id!="f03"&&fresh(in.attack,f.prev.attack)))){
    for(auto& o:s.objects)if(o.prop==3&&o.owner==i&&o.wait==1&&from_kit(s,o,"f03")){
      o.wait=2;o.age=0;o.touched=0;o.v=in.grab?glm::vec2(0,-2):glm::vec2(8.6f*f.facing,2.3f);f.f03.carry=false;
      begin(f,Action::Tilt,{6,0,23,0,{}},0);
    }
  }
  if(p.id=="f03"){
    if(f.stun||f.hang||f.grounded)f.helpless=false;
    if(f.f03.arcCatch)--f.f03.arcCatch;
    if(f.action==Action::Jab&&in.attack){
      if(!f.variant&&f.frame>=11)begin(f,Action::Jab,{5,2,25,1.86f,{3,0,0,0}},1);
      else if(f.variant==1&&f.frame>=7)begin(f,Action::Jab,{6,2,34,2.f,{4,6,6,43}},2);
    }
    if(f.action==Action::Heavy&&!f.variant&&!f.f03.second&&f.frame>=21&&f.frame<40&&fresh(in.heavy,f.prev.heavy)){
      begin(f,Action::Heavy,{10,2,60,2.13f,{13,9,12,42}},0);f.f03.second=true;
    }
    if(f.action==Action::Neutral&&!f.stun&&fresh(in.attack,f.prev.attack)&&(f.f03.carry||f.f03.extra)){
      if(f.f03.carry){
        for(auto& o:s.objects)if(o.owner==i&&o.prop==3&&o.wait==1&&from_kit(s,o,"f03")){
          o.wait=2;o.touched=0;o.v={f.facing*(in.y?4.4f:8.6f),in.y>0?9.f:in.y<0?-6.f:2.3f};o.age=0;
        }
        f.f03.carry=false;
      }else{
        Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Pulse;o.p=f.p+glm::vec2(f.facing*.7f,1);
        o.prop=6;o.life=47;o.radius=.39f;o.v={f.facing*8.f,1};o.impact={in.x?3.9f:2.1f,4,4,43};s.objects.push_back(o);f.f03.extra=false;
      }
      begin(f,Action::Tilt,{6,0,23,0,{}},0);
    }
  }
  if(p.id=="f04e"){
    if(f.grounded||f.stun||f.hang)f.helpless=false;
    if(f.action==Action::Jab&&!f.variant&&f.frame>=14&&in.attack)begin(f,Action::Jab,{6,4,29,1.52f,{8,6,7,49}},1);
    if(f.action==Action::Special&&!f.variant&&f.frame>=13&&f.frame<16&&(in.shield||in.jump))clear_move(f);
    if(f.action==Action::Signature)f.f04e.aim=std::clamp(f.f04e.aim+in.y*.039f,-2.5f,2.5f);
  }
  if(p.id=="f09"){
    if(f.grounded||f.hang||f.stun)f.helpless=false;if(f.grounded||f.hang)f.f09.liftSpent=false;
    if(f.action==Action::Jab&&in.attack){
      if(!f.variant&&f.frame>=4)begin(f,Action::Jab,{3,2,18,1.34f,{2,0,0,0}},1);
      else if(f.variant==1&&f.frame>=5)begin(f,Action::Jab,{6,2,30,1.4f,{4,5,6,38}},2);
    }
  }
  if(f.f12.nap>0){f.f12.nap=std::max(0,f.f12.nap-((pressed(in)&&!pressed(f.prev))?4:1));f.stun=f.f12.nap+1;}
  if(f.f12.bloom>0&&!--f.f12.bloom)f.f12.artist=-1;
  if(f.f12.bloom>0&&f.f12.bloom%30==0&&s.on("percent")){f.percent+=1;if(f.f12.artist>=0)s.fighters[f.f12.artist].dealt+=1;}
  if(p.id=="f12"){
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&!f.variant&&f.frame>=6&&in.attack)begin(f,Action::Jab,{5,2,16,1.19f,{3,5,5,38}},1);
  }
  if(f.f13e.nap>0){f.f13e.nap=std::max(0,f.f13e.nap-((pressed(in)&&!pressed(f.prev))?4:1));f.stun=f.f13e.nap+1;}
  if(p.id=="f13e"){
    if(f.grounded||f.hang||f.stun){f.helpless=f.f13e.open=false;f.f13e.hover=0;if(!f.stun)f.f13e.floated=false;}
    if(f.action==Action::Jab&&!f.variant&&f.frame>=6&&in.attack)begin(f,Action::Jab,{2,2,29,1.29f,{3,5,5,38}},1);
    if(f.action==Action::Special&&f.variant==2&&f.frame>=35){
      if(in.y<0)f.f13e.open=false;
      if(in.y>0)f.f13e.open=true;
    }
    if(!in.jump)f.f13e.hover=0;
    if(in.jump&&!f.f13e.floated&&!f.stun&&!f.hang&&!f.recovered&&(f.action==Action::Neutral||f.action==Action::Air)&&(in.y<0||(!f.grounded&&f.v.y<=0))){
      f.f13e.floated=true;f.f13e.hover=150;f.grounded=false;f.coyote=0;f.buffer=0;f.p.y+=.12f;
    }
  }
  if(p.id=="f17"){
    if(f.f17.light)--f.f17.light;
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab){
      if(f.variant==0&&f.frame>=8&&in.attack)begin(f,Action::Jab,{4,1,10,1.56f,{.4f,0,0,0}},1);
      else if(f.variant==1&&!in.attack)begin(f,Action::Jab,{6,2,42,1.7f,{3,6,7,54}},2);
      else if(f.variant==1&&f.frame>=5){f.frame=3;f.touched=0;}
    }
  }
  if(p.id=="f19"){
    if(f.f19.floorSpark)--f.f19.floorSpark;
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&f.frame>=6&&in.attack)begin(f,Action::Jab,{2,2,16,1.02f,{1.2f,1,1,45}});
  }
  if(p.id=="f21"){
    if(f.f21.bright)--f.f21.bright;if(f.action!=Action::Heavy)f.f21.liftMask=0;
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&!f.variant&&f.frame>=10&&in.attack)begin(f,Action::Jab,{4,2,28,1.75f,{4,6,7,45}},1);
    if(f.action==Action::Special&&f.variant==1&&f.f21.chainStep<4){
      int part=f.f21.chainStep,early=part==1?12:part==2?8:f.f21.branch!=0?8:7;
      if(in.special&&!f.prev.special&&f.frame>=2&&f.frame<=(part==1?30:part==2?29:24))f.f21.queue=in.y>0?1:in.y<0&&part>=2?2:0;
      if(f.f21.queue>=0&&f.frame>=early-1){
        f.f21.branch=f.f21.queue;f.f21.queue=-1;int j=f.f21.branch;
        Move seq[3][3]={{{5,3,38,1.74f,{3,0,0,0}},{4,4,38,1.66f,{3,0,0,0}},{}},
                       {{4,3,43,1.71f,{4,0,0,0}},{5,3,43,1.65f,{4,0,0,0}},{5,3,43,1.66f,{4,0,0,0}}},
                       {{7,3,55,1.84f,{6,8,12,39}},{6,5,44,1.71f,{7,7,10,82}},{7,15,74,1.74f,{5,6,9,33}}}};
        begin(f,Action::Special,seq[part-1][j],1);f.f21.chainStep++;
      }
    }
  }
  if(p.id=="f24"){
    if(f.grounded||f.hang||f.stun){f.helpless=false;f.f24.jumpDelay=0;if(f.grounded)f.f24.hover=0;}
    if(f.action==Action::Jab){
      if(f.variant==0&&f.frame>=11&&in.attack)begin(f,Action::Jab,{5,1,300,1.63f,{.8f,0,0,0}},1);
      else if(f.variant==1&&(!in.attack||f.frame>=297))begin(f,Action::Jab,{6,2,40,1.76f,{2.5f,6,7,54}},2);
      else if(f.variant==1&&f.frame>=5&&f.frame%3==1){f.frame=4;f.touched=0;}
    }
  }
  if(p.id=="f25"){
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Special&&f.variant==1&&f.f25.chainStep<4){
      int part=f.f25.chainStep,early=part==1?12:part==2?8:f.f25.branch==2?8:7;
      if(in.special&&!f.prev.special&&f.frame>=2&&f.frame<=early+13)f.f25.queue=in.y>0?1:in.y<0&&part>=2?2:0;
      if(f.f25.queue>=0&&f.frame>=early-1){
        f.f25.branch=f.f25.queue;f.f25.queue=-1;int j=f.f25.branch;
        Move seq[3][3]={{{5,3,38,1.74f,{3,0,0,0}},{4,3,38,1.66f,{3,0,0,0}},{}},
                       {{4,3,43,1.71f,{4,0,0,0}},{5,3,43,1.65f,{4,0,0,0}},{5,3,44,1.66f,{4,0,0,0}}},
                       {{7,3,58,1.84f,{6,8,12,39}},{6,5,44,1.71f,{7,7,10,82}},{7,15,71,1.74f,{5,6,9,33}}}};
        begin(f,Action::Special,seq[part-1][j],1);f.f25.chainStep++;
      }
    }
  }
  if(f.f26.ice&&--f.f26.ice){f.v={};f.launch={};return;}
  if(f.f26.buried&&--f.f26.buried){f.v={};f.launch={};return;}
  if(p.id=="f26"){
    if(f.action==Action::Jab){
      if(f.f26.rapid&&!in.attack){begin(f,Action::Jab,{2,1,34,1.62f,{3,5,7,51}},2);f.f26.rapid=false;}
      else if(!f.variant&&f.frame>=6&&in.attack){begin(f,Action::Jab,{5,99,106,1.55f,{.8f,0,0,0}},1);f.f26.rapid=true;}
      else if(f.f26.rapid&&f.frame>=94)f.frame=4;
    }
    if(f.action==Action::Special&&f.variant==2&&f.frame>=37){
      if(in.y<0||in.attack||in.heavy){clear_move(f);f.f26.chute=in.attack||in.heavy?0:7;f.stun=f.f26.chute;if(in.attack)f.prev.attack=false;}
    }
    if(f.action==Action::Special&&f.variant==3&&!f.f26.spill){
      if(f.f26.absorb){--f.f26.absorb;f.protection=2;if(!f.f26.absorb)clear_move(f);return;}
      if(!f.f26.turn&&in.x&&in.x!=f.facing)f.f26.turn=6;
      if(f.f26.turn&&!--f.f26.turn)f.facing=-f.facing;
    }
  }
  if(p.id=="f28"){
    if(f.f28.broken){if(--f.f28.broken==0)f.f28.barrier=15;}else if(f.action!=Action::Special||f.variant!=3)f.f28.barrier=std::min(15.f,f.f28.barrier+.07f);
    if(f.action==Action::Jab){
      if(f.f28.rapid&&f.frame>=96&&in.attack)f.frame=6;
      if(f.f28.rapid&&!in.attack){begin(f,Action::Jab,{4,2,47,1.52f,{2,6,7,48}},2);f.f28.rapid=false;f.chain=f.jab=0;}
      else if(!f.f28.rapid&&f.variant<2&&in.attack&&f.frame>=7){
        if(!f.variant)begin(f,Action::Jab,{5,2,29,1.26f,{2,0,0,0}},1);
        else if(f.prev.attack){begin(f,Action::Jab,{6,96,106,1.46f,{.5f,0,0,0}},2);f.f28.rapid=true;}
        else begin(f,Action::Jab,{3,1,31,1.53f,{4,5,8,50}},2);
        f.jab=(f.variant+1)%3;
      }
    }
  }
  if(p.id=="f28e"){
    if(f.f28e.broken){if(--f.f28e.broken==0)f.f28e.barrier=15;}else if(f.action!=Action::Special||f.variant!=3)f.f28e.barrier=std::min(15.f,f.f28e.barrier+.07f);
    if(f.action==Action::Jab){
      if(f.f28e.rapid&&f.frame>=96&&in.attack)f.frame=6;
      if(f.f28e.rapid&&!in.attack){begin(f,Action::Jab,{4,2,47,1.52f,{2,6,7,48}},2);f.f28e.rapid=false;f.chain=f.jab=0;}
      else if(!f.f28e.rapid&&f.variant<2&&in.attack&&f.frame>=7){
        if(!f.variant)begin(f,Action::Jab,{5,2,29,1.26f,{2,0,0,0}},1);
        else if(f.prev.attack){begin(f,Action::Jab,{6,96,106,1.46f,{.5f,0,0,0}},2);f.f28e.rapid=true;}
        else begin(f,Action::Jab,{3,1,31,1.53f,{4,5,8,50}},2);
        f.jab=(f.variant+1)%3;
      }
    }
  }
  if(p.id=="f30"){
    if(f.f30.gas<6600)++f.f30.gas;
    if(f.f30.bikeWait)--f.f30.bikeWait;
    if(f.grounded)f.f30.bikeGround=false;
    if(f.f30.carrier>=0&&f.f30.bikeLife&&f.f30.carrier>=int(s.fighters.size()))f.f30.carrier=-1;
    if(f.f30.carrier>=0){
      auto& holder=s.fighters[f.f30.carrier];f.f30.bikeAt=holder.p+glm::vec2(-.12f*f.facing,1.39f);
      if(!active(holder)||holder.stun){f.f30.carrier=-1;f.f30.rollBike=0;}
    }
    if(f.f30.bikeLife&&f.f30.carrier<0){
      f.f30.bikeLife--;f.f30.bikeAt.x+=f.f30.rollBike*dt;f.f30.rollBike*=.956f;
      if(std::abs(f.f30.bikeAt.x)>a.horizontal||!f.f30.bikeLife){f.f30.bikeLife=0;f.f30.bikeWait=360;f.f30.bikeGround=!f.grounded;}
      if(f.f30.bikeAt.y>0)f.f30.bikeAt.y=std::max(0.f,f.f30.bikeAt.y-(std::abs(f.f30.rollBike)>6?.061f:.115f));
      if(std::abs(f.f30.bikeAt.x)>a.ground.back().right){f.f30.bikeAt.y-=.19f;if(f.f30.bikeAt.y<-3){f.f30.bikeLife=0;f.f30.bikeWait=360;f.f30.bikeGround=!f.grounded;}}
      for(int k=0;k<int(s.fighters.size());k++){
        auto& b=s.fighters[k];if(!active(b)||!f.f30.bikeLife)continue;
        if(k!=i&&b.action!=Action::Neutral&&b.move.impact.damage>0&&b.frame==b.move.start&&glm::distance(b.p,f.f30.bikeAt)<1.68f){
          f.f30.bikeHP-=b.move.impact.damage;
          if(f.f30.bikeHP<=0){f.f30.bikeLife=0;f.f30.bikeWait=360;f.f30.bikeGround=!f.grounded;break;}
        }
        if(k==f.f30.driver||f.f30.bikeTouch&(1<<k)||glm::distance(glm::vec2(b.p.x,std::clamp(f.f30.bikeAt.y,b.p.y,b.p.y+1.05f)),f.f30.bikeAt)>1.04f||std::abs(f.f30.rollBike)<1)continue;
        if(hit(s,f.f30.driver<0?i:f.f30.driver,k,{3.5f,4,5,34},f.f30.rollBike<0?-1:1))f.f30.bikeTouch|=1<<k;
      }
    }
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&!f.variant&&f.frame>=9&&in.attack){clear_move(f);f.chain=12;f.jab=1;f.prev.attack=false;}
  }
  if(f.f30.trip)--f.f30.trip;if(f.f30.throwing)--f.f30.throwing;
  if(f.action==Action::Neutral&&!f.stun&&f.held_by<0){
    for(auto& cycle:s.fighters)if(cycle.f30.bikeLife){
      if(cycle.f30.carrier==i&&fresh(in.attack,f.prev.attack)){
        f.f30.throwing=18;cycle.f30.carrier=-1;cycle.f30.driver=i;cycle.f30.rollBike=13.f*(in.x?in.x:f.facing);cycle.f30.bikeAt=f.p+glm::vec2(.72f*(in.x?in.x:f.facing),1.51f);cycle.f30.bikeTouch=0;return;
      }
      if(cycle.f30.carrier<0&&fresh(in.grab,f.prev.grab)&&glm::distance(f.p,cycle.f30.bikeAt)<1.44f){
        cycle.f30.carrier=i;cycle.f30.rollBike=0;cycle.f30.bikeAt=f.p+glm::vec2(-.12f*f.facing,1.39f);return;
      }
    }
  }
  if(p.id=="f32"){
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&f.variant<2&&f.frame>=8&&in.attack){int n=f.variant+1;clear_move(f);f.chain=12;f.jab=n;f.prev.attack=false;}
  }
  if(p.id=="f34"){
    if(f.f34.cool)--f.f34.cool;
    if(f.action==Action::Jab&&f.variant<2&&f.frame>=9&&in.attack){int n=f.variant+1;clear_move(f);f.chain=12;f.jab=n;f.prev.attack=false;}
  }
  if(f.f36.slip>0)--f.f36.slip;
  if(p.id=="f36"){
    if(f.f36.cool)--f.f36.cool;
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&f.variant<2&&f.frame>=5&&in.attack){clear_move(f);f.prev.attack=false;}
    if(f.f36.pack){
      Object o{};o.kind=Object::Kind::Pulse;o.prop=3;o.owner=i;o.source_profile=f.profile;o.p=f.p+glm::vec2(0,.77f);
      o.v={-5.f*f.facing,6};o.life=92;o.impact={4,3,5,53};o.radius=.44f;s.objects.push_back(o);f.f36.pack=0;
    }
    if(f.action==Action::Special&&!f.variant&&f.frame>=13&&f.frame<16&&in.shield){
      clear_move(f);f.prev.shield=false;
    }
  }
  if(f.f37.mirror<0){++f.f37.mirror;if(f.f37.mirror<0)return;}
  if(p.id=="f37"){
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.f37.mirror<0){++f.f37.mirror;f.v={};f.launch={};if(f.f37.mirror<0)return;}
    if(f.action==Action::Jab&&f.variant<2&&f.frame>=4&&in.attack){clear_move(f);f.prev.attack=false;}
  }
  if(f.f39.buried){f.f39.buried=std::max(0,f.f39.buried-1-3*int(in.x!=f.prev.x||fresh(in.attack,f.prev.attack)));f.stun=f.f39.buried+1;}
  if(p.id=="f39"){
    if(f.action==Action::Jab&&f.variant<2&&f.frame>=(f.variant?21:12)&&(in.attack||fresh(in.attack,f.prev.attack))){
      clear_move(f);f.prev.attack=false;f.chain=30;
    }
    if(f.action==Action::Jab&&f.variant==2&&!f.f39.fin&&f.frame>=5&&!in.attack){f.f39.fin=f.frame+4;f.move.total=f.frame+49;f.move.active=50;}
    if(f.action==Action::Special){
      if(!f.variant){
        if(in.special)f.move.total=std::max(f.move.total,f.frame+20);
        if(f.caught>=0&&!f.f39.spit&&(!in.special||in.attack||f.frame>145)){f.f39.spit=f.frame+6;f.move.total=f.frame+29;}
      }
      if(f.variant==1&&f.frame<29)f.f39.aim=in.y;
      if(f.variant==2&&f.frame>20&&!f.f39.slam&&(fresh(in.special,f.prev.special)||in.y>0&&f.prev.y<=0)){
        f.f39.cancelled=true;clear_move(f);f.v.y=0;
      }
      if(f.variant==3&&f.frame==17&&!f.f39.released){
        if(in.special){
          f.f39.jet++;--f.frame;
          if(f.f39.jet>136&&(f.f39.jet-136)%20==0&&f.percent<100)f.percent=std::min(f.percent+1,100.f);
          if(!f.f39.jumped&&f.grounded&&fresh(in.jump,f.prev.jump)){f.v.y=9;f.f39.jumped=true;f.grounded=false;}
        }else{
          f.f39.released=true;float q=std::min(1.f,f.f39.jet/136.f);
          f.move.impact={f.f39.jet>=136?(f.grounded?40.f:32.f):(f.grounded?12.f:11.f)+17.8f*q,9+7*q,12+(f.f39.jet>=136?2:6*q),45};
          if(f.f39.jet>=136){f.move.total=86;f.move.active=2;}
        }
      }
    }
  }
  if(p.id=="f41"){
    f.f41.power=aura(s,f);
    if(f.grounded||f.stun||f.hang)f.helpless=false;
    if(f.action==Action::Jab&&f.variant<2&&f.frame>=(f.variant?7:11)&&fresh(in.attack,f.prev.attack))clear_move(f);
    if(f.action==Action::Signature)f.f41.aim=std::clamp(f.f41.aim+in.x,-38,38);
    if(f.action==Action::Special){
      if(!f.variant&&f.frame==8&&f.f41.auraCharge<99){
        if(in.shield||in.jump){clear_move(f);f.stun=4;}
        else if(in.special){++f.f41.auraCharge;++f.f41.charging;--f.frame;
          if(f.f41.charging%6==1)for(int k=0;k<int(s.fighters.size());k++){
            auto& b=s.fighters[k];if(enemy(f,b)&&glm::length(b.p-f.p-glm::vec2(-.47f*f.facing,0))<(.56f+.38f*f.f41.auraCharge/99.f)*f.f41.power)
              hit(s,i,k,{.7f,0,0,0},f.facing,Action::Special);
          }
        }
      }
      if(f.variant==2&&(in.x||in.y)&&f.frame<46){
        auto d=glm::normalize(glm::vec2(in.x,in.y));auto v=f.frame<22?d:glm::mix(f.f41.steer,d,.16f);
        if(glm::length(v)>.1f)f.f41.steer=glm::normalize(v);
        if(std::abs(f.f41.steer.x)>.1f)f.facing=f.f41.steer.x>0?1:-1;
      }
      if(f.variant==3&&f.f41.counter&&f.frame==3){
        auto& b=s.fighters[f.f41.counter-1];int side=in.x?in.x:-f.facing;
        f.p=b.p+glm::vec2(-.78f*side,0);f.facing=side;f.grounded=b.grounded;
      }
    }
  }
  if(p.id=="f42"){
    if(f.grounded&&f.f42.fuel<143){f.f42.refill+=143;f.f42.fuel=std::min(143,f.f42.fuel+f.f42.refill/90);f.f42.refill%=90;if(f.f42.fuel==143)f.f42.refill=0;}
    f.f42.beam=std::min(1200,f.f42.beam+1);
    if(f.action==Action::Jab&&f.frame>=10&&!f.variant&&fresh(in.attack,f.prev.attack))clear_move(f);
    if(f.action==Action::Signature)f.f42.aim=std::clamp(f.f42.aim+in.y,-32,32);
    if(f.action==Action::Special){
      if(!f.variant&&f.frame<25)f.f42.aim=in.y;
      if(f.variant==1&&f.frame<36&&fresh(in.special,f.prev.special)){
        f.f42.extend=std::min(f.f42.extend+6,22);f.move.total=85+f.f42.extend;f.move.active=32+f.f42.extend;}
      if(f.variant==2&&f.frame>=24&&(in.attack||in.shield||!f.f42.fuel||(!in.special&&in.y<=0)))clear_move(f);
      if(f.variant==3&&f.frame==6&&f.f42.windup<98){
        if(in.shield||in.jump)clear_move(f);
        else if(in.special){++f.f42.windup;--f.frame;}
      }
    }
  }
  if(p.id=="f44"){
    if(f.f44.mirror)--f.f44.mirror;
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.action==Action::Jab&&f.frame>=6&&f.variant<2&&fresh(in.attack,f.prev.attack))clear_move(f);
    if(f.action==Action::Special){
      if(f.frame<18&&f.variant==1)f.f44.rushY=in.y;
      if(f.frame<18&&f.variant==2&&(in.x||in.y)){f.f44.rushX=in.x;f.f44.rushY=in.y;if(in.x)f.facing=in.x;}
      if(f.variant==3&&f.frame>=9&&in.special)f.move.total=std::max(f.move.total,f.frame+13);
    }
  }
  if(p.id=="f46"){
    if(f.action==Action::Special&&f.variant==3&&f.frame>=9){
      for(auto& o:s.objects)if(o.prop==4&&o.owner==i&&!o.parked&&o.life>0&&from_kit(s,o,"f46")){
        if(!in.special||f.frame>=49){o.parked=true;o.v.x=f.facing*10.f;o.life=55;o.age=0;o.touched=0;o.nextHit={};o.impact={3.8f,3,5,39};f.move.total=f.frame+55;}
        else f.move.total=f.frame+35;
      }
    }
    if(f.action==Action::Special&&!f.variant&&f.frame<16&&(in.x||in.y)){
      f.f46.aimX=in.x;f.f46.aimY=in.y;
      if(f.f46.aimX*f.facing<0){f.move.start=18;f.move.total=44;}
    }
    if(firing(f)&&f.f46.shot<2&&fresh(in.attack,f.prev.attack))f.f46.fireAgain=true;
    if(firing(f)&&f.f46.shot<2&&f.frame==12*(f.f46.shot+1)&&(f.f46.fireAgain||in.attack)){
      ++f.f46.shot;f.f46.fireAgain=false;f.move.total+=12;f.move.start+=12;f.touched=0;
      if(f.action==Action::Jab)f.variant=f.f46.shot;
    }
  }
  if(p.id=="f47"){
    if(f.f47.breathing)--f.f47.breathing;
    if(f.f47.fatigue)--f.f47.fatigue;
    if(f.action==Action::Jab && f.frame>=9 && f.variant<2 && fresh(in.attack,f.prev.attack))clear_move(f);
    if(f.action==Action::Special){
      if(!f.variant && f.frame<f.move.start){
        if(in.shield){clear_move(f);f.stun=4;}
        else if(fresh(in.special,f.prev.special))f.f47.solarFire=true;
      }else if(f.variant==1 && f.frame<f.move.start){
        if(f.frame>=9 && in.shield){
          Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.owner=i;o.prop=2;o.radius=.35f;o.p=f.p+glm::vec2(.72f*f.facing,1.88f);o.loose=true;f.f47.headerWait=60;o.life=130;o.v={.5f*f.facing,0};o.impact={8.8f,4,6,42};s.objects.push_back(o);
          clear_move(f);f.stun=15;
        }else if(!f.f47.early && fresh(in.special,f.prev.special)){f.f47.early=true;f.move.start=std::max(15,f.frame+1);f.move.total=f.move.start+25;}
      }else if(f.variant==2 && f.frame>=6 && f.frame<42 && fresh(in.special,f.prev.special) && f.f47.hoops<5){
        f.v.y=std::min(11.1f,f.v.y+2.6f);++f.f47.hoops;
      }else if(f.variant==3 && !f.f47.exhaled && !f.f47.mistimed){
        const int tick=f.frame+1;
        if(in.shield){f.f47.fatigue=2400;clear_move(f);f.stun=f.grounded||f.dodge_spent?5:0;}
        else if(fresh(in.attack,f.prev.attack) || fresh(in.special,f.prev.special) || (!in.special && f.prev.special && f.frame>3) || tick>f.f47.window+8){
          f.f47.fatigue=2400;
          f.f47.exhaled=tick>=f.f47.window && tick<=f.f47.window+8;
          f.f47.mistimed=!f.f47.exhaled;
          f.move.total=tick+(f.f47.exhaled?(f.grounded?24:15):48);
          if(f.f47.exhaled){f.f47.breathing=528+int(204*f.f47.freshness);f.percent=std::max(0.f,f.percent-2);}
        }
      }
    }
  }
  if(f.f47.buried){--f.f47.buried;f.v=f.launch={};f.stun=f.f47.buried+1;}
  if(f.f47.headerWait)--f.f47.headerWait;
  if(f.grounded)f.f47.headerLift=false;
  if(p.id=="f49"){
    if(f.grounded)f.f49.side_spent=f.f49.wallUsed=false;
    if(f.f49.techWindow)--f.f49.techWindow;
    if(!f.grounded && fresh(in.shield,f.prev.shield) && f.stun)f.f49.techWindow=11;
    if(f.f49.prone){
      if(in.attack){f.f49.prone=f.stun=0;begin(f,Action::FloorBlow,{7,11,42,1.35f,{7,5,7,21}});f.protection=10;}
      else if(in.x || in.jump){f.f49.prone=f.stun=0;begin(f,Action::TechRoll,{0,0,26,0,{}});f.v.x=6.f*in.x;f.protection=12;}
      else {--f.f49.prone;f.stun=f.f49.prone+1;}
    }
    if(f.f49.power>=100)++f.f49.power_age;
    if(f.action==Action::Special){
      if(!f.variant && !f.f49.uppercut && f.frame<f.move.start && in.shield)clear_move(f);
      else if(!f.variant && !f.f49.uppercut && f.frame==f.move.start-1 && (!in.special || f.charge==87) && in.x){f.f49.reversed=f.facing!=in.x;f.facing=in.x;}
      else if(f.variant==1 && f.frame<f.move.start && !f.f49.early && fresh(in.special,f.prev.special)){
        f.f49.early=true;
        const int at=std::max(8,f.frame+1);
        f.move.total-=f.move.start-at;f.move.start=at;
      }
      else if((f.variant==2 && f.frame<3)||(f.variant==1 && f.grounded && f.frame<4))f.protection=2;
    }
  }
  if((p.id=="f79"||p.id=="f80")){
    bool sun=p.id=="f80";int r=sun?0:1;
    if(f.f79.flash)--f.f79.flash;if(f.action==Action::Signature)f.protection=2;
    if(f.grounded||f.hang||f.stun)f.helpless=false;
    if(f.f79.returning){if(in.shield||in.jump)f.f79.returning=0;else --f.f79.returning;}
    if(f.action==Action::Jab){
      if(!f.variant&&f.frame>=4+2*r&&in.attack)begin(f,Action::Jab,{4+r,2,30+r,1.64f,{2,0,0,0}},1);
      else if(f.variant==1&&f.frame>=11+r&&in.attack){
        if(in.y<0||fresh(in.attack,f.prev.attack))begin(f,Action::Jab,{8+r,140,160,1.78f,{sun?.4f:.6f,0,0,0}},3);
        else if(f.frame>=12+r)begin(f,Action::Jab,{4+r,3,sun?29:35,1.88f,{sun?4.f:5.f,6,7,45}},2);
      }else if(f.variant==3&&f.frame>=8+r&&(!in.attack||f.frame>=144))begin(f,Action::Jab,{6,2,37,1.88f,{sun?3.f:5.f,7,8,48}},4);
    }
  }
  if(p.id=="f81"){
    if(f.percent>=100&&!f.f81.rage&&!f.f81.spent){f.f81.rage=true;f.f81.rageAt=f.percent;}
    if(f.f81.rage&&(17.6f*(f.percent-f.f81.rageAt)+110*f.f81.rageMiss>=650)){f.f81.spent=true;f.f81.rage=false;}
    if(f.f81.rage&&f.action==Action::Grab&&f.f81.code!=16&&f.caught<0&&f.frame==f.move.start+f.move.active)++f.f81.rageMiss;
    if(f.f81.rise)--f.f81.rise;
    if(f.f81.clock&&!--f.f81.clock)f.f81.command=0;
    if(f.action==Action::Neutral&&f.grounded&&!f.stun){
      for(auto& b:s.fighters)if(enemy(f,b)&&std::abs(b.p.x-f.p.x)>.06f){f.facing=b.p.x>f.p.x?1:-1;break;}
      int x=in.x*f.facing,y=in.y;
      if(y<0)++f.f81.crouch;else{if(f.f81.crouch>=6)f.f81.rise=19;f.f81.crouch=0;}
      if(in.x!=f.prev.x||y!=f.prev.y){
        if(x==1&&!y){f.f81.command=1;f.f81.clock=12;}
        else if(!x&&y<0){f.f81.command=f.f81.command==1?2:f.f81.command==4?5:0;f.f81.clock=12;}
        else if(x==1&&y<0){f.f81.command=f.f81.command==2?3:f.f81.command==5?6:4;f.f81.clock=9;
          if(f.f81.command==3){f.v.x=5.4f*f.facing;f.protection=3;}}
      }
    }else f.f81.crouch=0;
    int t=f.frame,v=f.variant,c=f.f81.code;
    if(f.action==Action::Jab&&v<9&&in.attack){
      int next[]={8,8,7,12,13,25,15,18,16},starts[]={7,7,11,12,24,14,18,16,29},totals[]={26,30,39,39,52,42,46,48,70};
      float val[]={3,2,3,3,4,1.5f,1.5f,5,12};
      if(v==1&&t>=12&&fresh(in.attack,f.prev.attack))begin(f,Action::Jab,{7,4,36,1.62f,{9,7,9,43}},10);
      else if(t>=next[v])begin(f,Action::Jab,{starts[v],v==0||v==2||v==4?2:1,totals[v],1.62f,{val[v],v==8?9.f:0.f,v==8?11.f:0.f,44}},v+1);
    }
    if(f.action==Action::Tilt){
      if((c==12||c==13||c==15)&&t==5&&(in.attack||in.special)){
        if(f.f81.rage){f.f81.code=21;f.frame=5;f.action=Action::Special;f.variant=3;f.move={10,4,54,1.5f,{}};}
        else if(c!=15){f.f81.code=14;f.move={20,6,52,1.59f,{22,9,12,80}};}
      }
      if(in.attack){
        if(!c&&v==1&&t==10){f.move.active=18;f.move.total=52;}
        if(c==5&&t==12){f.move.active=19;f.move.total=54;}
        if(c==4&&(t==19||t==33||t==53)){f.move.active=t==19?19:t==33?38:56;f.move.total=t==19?64:t==33?81:100;}
      }
    }
  }
  if(p.id=="f82"){
    if(f.stun||f.hang||f.grounded){f.helpless=false;f.f82.floatJump=0;}
    if(f.f82.riposte&&f.action==Action::Special&&f.variant==3&&f.frame<=6&&f.move.start==25&&in.x==-f.facing){
      f.facing=-f.facing;f.move.start=31;f.move.total=55;f.protection=36-f.frame;
    }
    int v=f.variant,t=f.frame;
    if(in.attack&&f.f82.stage<2){
      bool second=f.f82.stage==1;
      if(f.action==Action::Jab&&t>=(second?17:18)){
        ++f.f82.stage;begin(f,Action::Jab,second?Move{10,8,45,1.94f,{4.2f,6,7,49}}:Move{7,4,37,1.86f,{2.6f,2,1,45}},f.f82.stage);
      }else if(f.action==Action::Tilt&&!v&&t>=(second?17:20)&&f.move.impact.damage<7){
        ++f.f82.stage;begin(f,Action::Tilt,second?Move{10,5,45,2.f,{6.4f,7,8,46}}:Move{7,4,35,1.96f,{3.6f,2,1,45}},0);
      }else if(f.action==Action::Air&&v<2&&t>=(second?19:22)){
        ++f.f82.stage;begin(f,Action::Air,second?Move{9,5,41,1.92f,{6.8f,6,8,47}}:Move{6,5,33,1.92f,{v?4.f:3.5f,2,2,48}},v);
      }
    }
    if(f.action==Action::Special){
      if(v==2&&t>=49&&in.special&&in.x){f.facing=in.x;f.f82.stage=0;begin(f,Action::Special,{17,11,48,1.44f,{5.2f,5,4,53}},1);}
      if(!v&&!f.f82.magic&&t==36&&in.special)f.frame=0;
      if(v==1&&f.f82.stage<2&&t>=27&&t<40&&(in.special||in.attack)){
        f.f82.autoAim=in.special;f.f82.dashDir={float(in.x),float(in.y)};f.f82.stage++;
        begin(f,Action::Special,{17,11,f.f82.stage==1?60:64,1.42f,{in.special?5.2f:3.f,5,4,47}},1);
      }
    }
  }
  if (f.protection) --f.protection;
  ++f.motion_ticks;
  if (f.landing) --f.landing;
  if(f.f42.buried){
    f.f42.buried=std::max(0,f.f42.buried-1-int(fresh(in.attack,f.prev.attack)||in.x!=f.prev.x||in.jump!=f.prev.jump)*3);
    f.stun=f.f42.buried+1;
  }
  if (f.pummel) --f.pummel;
  if (f.parry_pose) --f.parry_pose;
  if (f.slow) --f.slow;
  if (f.f79.timeSlow && (--f.f79.timeSlow%2)) return;
  if (f.chain) --f.chain;
  ++f.run_input_age;
  if (!in.x) f.dash_frames = 0;
  if (in.x && in.x != f.prev.x) {
    if (in.x == f.run_direction && f.run_input_age <= 13) f.dash_frames = 1;
    else f.dash_frames = 0;
    f.run_direction = in.x;
    f.run_input_age = 0;
  }
  if (f.stand) {
    --f.stand;
    if (!pressed(in) && f.stand) return;
    f.protection = 60 + f.stand / 5;
    f.stand = 0;
    f.prev = {};
  }
  if(f.f24.flashTime)--f.f24.flashTime;
  if(f.f24.mindLock){f.v=f.launch={};return;}
  if(f.action==Action::Special&&p.id=="f36"&&f.variant==1&&f.caught>=0)f.recovered=false;
  if (f.held_by >= 0) return;
  if (f.hang) {
    ledge_input(s, f, in);
    if (f.hang) return;
  }
  if(p.id=="f74"){
    if(in.y<0)f.held_down=std::min(24,f.held_down+1);else f.held_down=0;
    if(f.held_down==24)f.tackle_window=8;else if(f.tackle_window)--f.tackle_window;
    if(f.action==Action::Dodge && f.grounded && f.option==1 && f.frame>=2 && f.frame<17 && fresh(in.attack,f.prev.attack)){
      begin(f,Action::Tilt,{6,4,33,1.88f,{11,8,9,80}},1);
      f.command=7;f.v.x=0;f.protection=6;
    }
  }
  if((p.id=="f60" || p.id=="f60e" || p.id=="f74")){
    if(s.fighters.size()==2 && f.grounded && f.action==Action::Neutral && !f.stun){
      auto gap=s.fighters[1-i].p.x-f.p.x;
      if(std::abs(gap)>.03f)f.facing=gap>0?1:-1;
    }
    if(++f.motion_age>(p.id=="f74"?32:20))f.motion_code=0;
    int digit=5+in.x*f.facing+3*in.y;
    if(digit!=5 && digit!=f.motion_code%10){
      if(!f.motion_code)f.motion_age=0;
      f.motion_code=(f.motion_code%(p.id=="f74"?100000:10000))*10+digit;
    }
    if(p.id=="f74"){
      bool cancel=(f.action==Action::Jab && f.variant<2) || (f.action==Action::Tilt && f.command!=7) ||
        (f.action==Action::Air && (!f.variant || f.variant==3 || f.variant==4));
      if(f.touched && cancel && f.frame<f.move.start+12 && (fresh(in.special,f.prev.special) || terry_motion(f,in)))clear_move(f);
    }else if(f.touched && (f.action==Action::Jab || f.action==Action::Tilt || (f.action==Action::Heavy && f.variant==2)) &&
       fresh(in.special,f.prev.special) && f.frame<f.move.start+10)clear_move(f);
  }
  if(p.id=="f63" && f.action==Action::Special && f.variant==1 && f.started_air &&
      f.ejected && f.skid==1 && !f.grounded && f.frame>=f.move.start+12 &&
      fresh(in.special,f.prev.special) && in.x && !in.y)clear_move(f);
  if(p.companion()&&f.action==Action::Special&&!f.stun&&
     ((fresh(in.jump,f.prev.jump)&&(f.grounded||f.air_jumps>0))||(f.grounded&&fresh(in.shield,f.prev.shield)))){
    auto& c=f.pvs;
    if(!f.variant&&(c.nsp==1||c.nsp==2)&&f.frame<14){
      c.lock=25;c.uncurl=9;c.hold=0;c.nsp=0;clear_move(f);
    }else if(f.variant==3&&c.down==1&&f.frame<10){
      c.call_lock=25;c.down=0;clear_move(f);
    }
  }
  if(p.scarf_pin()&&f.action==Action::Special&&!f.variant&&f.boni.mode==1&&f.boni.pin&&f.frame>=8&&
     fresh(in.jump,f.prev.jump)&&(f.grounded||f.air_jumps>0)){
    boni_release(f.boni,61);
    clear_move(f);
  }
  if (!f.f13e.hover&&fresh(in.jump, f.prev.jump)) f.buffer = 5;
  if(p.id=="f13"){
    if(f.grounded || f.hang)f.flutter_left=0;
    if(f.flutter_left>0 && (!in.jump || f.stun || (f.action!=Action::Neutral && f.action!=Action::Air)))f.flutter_left=-1;
    if(in.jump && !f.flutter_left && !f.stun && !f.hang && !f.recovered &&
       (f.action==Action::Neutral || f.action==Action::Air) && (in.y<0 || (!f.grounded && f.v.y<=0))){
      f.flutter_left=150;f.grounded=false;f.coyote=f.buffer=0;f.p.y+=.15f;
    }
  }
  if (f.buffer) --f.buffer;
  if(p.id=="f46" && f.buffer && f.grounded && (firing(f)||f.action==Action::Special&&f.variant==3)){
    f.grounded=false;f.v.y=10.4f;f.coyote=f.buffer=f.jump_age=0;
    if(firing(f)){f.action=Action::Air;f.variant=0;f.move.active=1;f.move.impact.damage=2;}
  }
  if(f.f82.frozen>0)--f.f82.frozen;   if (f.stun) --f.stun;
  if (f.action == Action::Grab && f.caught >= 0) {
    if(p.id=="f63" && f.pummel==4){
      if(s.on("percent"))s.fighters[f.caught].percent+=.7f;
      f.dealt+=.7f;cue(s,"hit_light");
    }
    const bool cargo=p.kong && f.option;
    const bool lift=p.kong && !cargo && in.x==f.facing && !in.y;
    if(lift){f.option=1;f.frame=0;f.move.total=135;f.pummel=0;}
    if(cargo){
      f.v.x=2.3f*in.x;
      if(fresh(in.jump,f.prev.jump) && f.grounded){f.grounded=false;f.v.y=8;f.coyote=0;}
    }
    if (!cargo && !lift && fresh(in.attack, f.prev.attack) && (!p.articulated() || !f.pummel)) {
      auto& target = s.fighters[f.caught];
      const float tap=(p.fortune||p.bee||p.tiger)?0.f:p.companion()?0.f:p.scarf_pin()?0.f:p.lean_window()?0.f:p.id=="c_ladylimee"?0.f:p.id=="c_ctho"?0.f:p.id=="c_orehagora"?0.f:p.id=="f48"?1.3f:p.id=="f45"?1.3f:p.id=="f43"?1.f:p.id=="f40"?1.f:p.id=="f38"?1.3f:p.id=="f35"?1.6f:p.id=="f33"?1.f:p.id=="f31" || p.id=="f29"?1.3f:p.id=="f27"?1.f:p.id=="f25e"?1.3f:p.id=="f23"?1.6f: p.id=="f21e" || p.id=="f20"?1.3f:p.id=="f18"?1.5288f: p.id=="f16" || p.id=="f15"?1.f:p.id=="f14"?1.6f:(p.id=="f13" || p.id=="f11" || p.id=="f10")?1.3f:(p.id=="f08" || p.id=="f07" || p.starfloat)?1.f:p.flutter?1.3f:p.id=="f04"?1.3f:p.kong?1.6f:p.mario?1.3f:p.id=="f78"?(f.sky.wing?1.69f:1.3f):p.id=="f77"?1.5f:p.id=="f76"?1.5f:p.id=="f75"?1.5f:p.id=="f74"?1.5f:p.id=="f73"?1.4f:p.id=="f72"?1.3f:p.id=="f71"?1.5f:p.id=="f70"?1.4f:p.id=="f69"?1.6f:p.id=="f68"?1.3f:p.id=="f67"?1.6f:p.relic()?1.3f:p.id=="f65"?1.6f:p.id=="f64"?1.3f:p.id=="f63"?.6f:(p.id=="f61" || p.id=="f62")?1.3f:p.id=="f56"?1.5f:(p.customizable || (p.id=="f60" || p.id=="f60e") || p.id=="f59" || p.id=="f58" || p.id=="f57" || p.id=="f54" || p.id=="f55")?1.3f:(p.id=="f22" || p.id=="f50")?1.f:p.id=="f81"?0.f:p.id=="f19"?1.4f:(p.id=="f30"||p.id=="f32"||p.id=="f39")?1.6f:(p.id=="f36"||p.id=="f49")?1.f:(p.id=="f79"||p.id=="f80")?1.5f:p.id=="f41"?1.3f*f.f41.power:(p.pulse||p.rigged||p.id=="f04e")?1.3f:2.f;
      const float marked_tap=tap*(1+std::min(.5f,target.ink_coat/120.f));
      target.percent += s.on("percent") ? marked_tap : 0.f;
      f.dealt += marked_tap;
      if (p.articulated()) { f.pummel = p.id=="f81"?33:p.id=="f36"?16:p.id=="f49"?15:(p.id=="f03"||p.id=="f19"||p.id=="f42"||p.id=="f82")?18:p.id=="f32"?20:(p.id=="f30"||p.id=="f39")?21:p.id=="f41"?(f.f41.power<1?19:f.f41.power>1?21:20):(p.pulse||p.rigged||p.id=="f04e")?19:8; if(p.id!="f81"&&p.id!="c_orehagora"&&p.id!="c_ctho"&&p.id!="c_ladylimee"&&p.id!="c_teqy"&&p.id!="c_bonimonmon"&&p.id!="c_pvstel_blu"&&!p.fortune)cue(s,"hit_light"); }
      if(p.id=="f03"||p.id=="f04e"||p.id=="f79"||p.id=="f80"||p.id=="f82")++f.hits;
      if(p.id=="f19"&&s.on("percent"))f.percent+=.1f;
      if(p.id=="f49")f.f49.power=std::min(100.f,f.f49.power+.3f);
      if(p.id=="c_orehagora")f.ore.pulse=1;
      if(p.id=="c_ctho")f.cth.pulse=1;
      if(p.id=="c_ladylimee")f.lim.pulse=1;
      if(p.lean_window())f.teq.pulse=1;
      if(p.scarf_pin())f.boni.pulse=1;
      if(p.companion())f.pvs.pulse=1;
      if(p.fortune||p.bee||p.tiger)f.kei.pulse=1;
    }
    if(p.id=="f81"&&f.pummel==29){float amount=f.f81.rage?3.74f:3.4f;s.fighters[f.caught].percent+=amount;f.dealt+=amount;++f.hits;cue(s,"hit_light");}
    if(p.id=="c_orehagora"&&f.ore.pulse&&f.pummel<=17){auto& target=s.fighters[f.caught];const float amount=1.2f*(1+std::min(.5f,target.ink_coat/120.f));if(s.on("percent"))target.percent+=amount;f.dealt+=amount;f.ore.pulse=0;cue(s,"hit_light");}
    if(p.id=="c_ctho")cth_pummel(s,f);
    if(p.id=="c_ladylimee")lim_pummel(s,f);
    if(p.lean_window())teq_pummel(s,f);
    if(p.scarf_pin())boni_pummel(s,f);
    if(p.companion())pvs_pummel(s,f);
    if(p.fortune||p.bee||p.tiger)kei_pummel(s,f);
    if(p.id=="f81"&&f.f81.code==16){begin(f,Action::Throw,{81,1,104,0,{1,10,13,145}},1);}
    else if(p.id=="f81"&&f.f81.rage&&!in.x&&!in.y&&f.frame>8){begin(f,Action::Special,{0,0,74,0,{}},3);f.f81.phase=1;f.f81.code=20;}
    else if (!lift &&((cargo ? fresh(in.attack,f.prev.attack) || fresh(in.grab,f.prev.grab) || in.y : in.x || in.y) || f.frame >= f.move.total - 1)) {
      int d = in.y > 0 ? 2 : in.y < 0 ? 3 : in.x == -f.facing ? 1 : 0;
      constexpr std::array<Impact,4> throws{{{8,7,10,37},{9,7,11,150},{8,6,11,86},{7,5,8,70}}};
      begin(f, Action::Throw, {12 + 4*d,1,45,0,throws[d]}, d);if(p.id=="f49"){
        const int at[]={17,19,12,16},length[]={44,47,40,44},dmg[]={4,5,3,3};
        f.move.start=at[d];f.move.total=length[d];f.move.impact.damage=float(dmg[d]);
      }
      if(p.id=="f03"){f.f03.tilt=in.x;int t[]={13,14,28,24},n[]={37,38,49,48};float val[]={2.5f,2.5f,2,3};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f04e"){int t[]={16,12,20,21},n[]={41,49,42,42};float val[]={10,10,7,8};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f09"){int t[]={15,15,18,29},n[]={37,37,39,40};float val[]={9,10,8,3};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f12"){int t[]={12,26,9,62},n[]={35,49,37,83};float val[]={5,10,8,6};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f13e"){int t[]={16,21,26,34},n[]={39,49,49,52};float val[]={8,9,6,7};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f17"){int t[]={30,27,30,42},n[]={49,49,49,61};float val[]={10,12,11,2};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f19"){int t[]={27,26,15,19},n[]={43,49,35,39};float val[]={6,9,5,4};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f21"){int t[]={18,19,13,20},n[]={34,44,44,46};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=d==2?5:4;}
      if(p.id=="f24"){int t[]={19,30,43,18},n[]={81,54,79,41};float val[]={3,11,12,5};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];f.f24.prey=f.caught;if(!d)f.move.impact={3,8,3,32};}
      if(p.id=="f25"){int t[]={15,8,13,16},n[]={31,44,44,41};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=d==2?6:5;}
      if(p.id=="f26"){int t[]={26,26,26,35};float v[]={8,8,12,4};f.move.start=t[d];f.move.total=d==3?49:40;f.move.impact.damage=v[d];}
      if(p.id=="f28"){int t[]={14,29,15,16},n[]={27,38,37,31};float v[]={4,8,7,4};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f28e"){int t[]={14,29,15,16},n[]={27,38,37,31};float v[]={4,8,7,4};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f30"){int t[]={21,48,25,30},n[]={54,69,43,54};float val[]={8,7,4,7};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f32"){int t[]={8,22,20,40},n[]={32,37,42,57};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=4;}
      if(p.id=="f34"){int t[]={17,20,21,19},n[]={37,35,39,34};float v[]={5,12,5,7};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f36"){int t[]={21,18,19,22},n[]={31,51,26,31},dmg[]={9,12,4,7};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=float(dmg[d]);}
      if(p.id=="f37"){int t[]={23,20,25,41},n[]={52,52,55,57};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=d==3?11:10;}
      if(p.id=="f39"){int t[]={14,19,19,26},n[]={37,41,39,41};float v[]={6,9,5,6};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f41"){int t[]={7,14,17,28},n[]={21,35,37,50};float v[]={3,10,6,7};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f42"){int t[]={11,12,58,50},n[]={23,26,81,75};float v[]={8,10,12,5};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f44"){int t[]={11,24,27,26},n[]={32,47,45,40};float v[]={4,5,2,8.5f};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f46"){int t[]={10,18,12,17},n[]={32,43,39,39};float v[]={8,11,7,4.5f};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=v[d];}
      if(p.id=="f47"){int t[]={38,21,28,24};float v[]={7,6,8,7};f.move.start=t[d];f.move.total=49;f.move.impact.damage=v[d];}
      if((p.id=="f79"||p.id=="f80")){int t[]={11,17,9,28},n[]={27,35,29,48};bool sun=p.id=="f80";float val[]={sun?2.5f:5.5f,sun?2.5f:4.f,sun?4.f:5.f,sun?3.f:4.f};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="f81"){int t[]={42,46,14,35},n[]={75,83,65,54};float val[]={2,14,2,1};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];if(d==2)f.move.impact.base=f.move.impact.growth=0;}
      if(p.id=="f82"){int t[]={16,11,13,19},n[]={41,57,37,39};float val[]={3,11.8f,6.8f,4.6f};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="c_orehagora"){int t[]={12,17,11,15},n[]={32,42,34,40};float val[]={7,9,6,5};f.move.start=t[d];f.move.total=n[d];f.move.impact.damage=val[d];}
      if(p.id=="c_ctho")cth_throw(f,d);
      if(p.id=="c_ladylimee")lim_throw(f,d);
      if(p.lean_window())teq_throw(f,d);
      if(p.scarf_pin())boni_throw_move(f,d);
      if(p.companion())pvs_throw_move(f,d);
      if(p.tiger)tiger_throw(f,d);
      if(p.bee)bee_throw(f,d);
      if(p.fortune)kei_throw_move(f,d);
      if (p.id=="f22") f.move.impact.damage=6;
      if (p.id=="f50") f.move.impact.damage=d==2?5.f:d==3?5.f:d==1?9.f:8.f;
      if (p.id=="f51") f.move.impact.damage=d==2?11.f:d==3?6.f:9.f;
      if((p.id=="f60" || p.id=="f60e"))f.move.impact.damage=d==0?9:d==1?12:d==2?8:p.id=="f60e"?3:4;
      if(p.id=="f59")f.move.impact.damage=d==0?8:d==1?9:d==2?6:5;
      if(p.id=="f58")f.move.impact.damage=d==0?7:d==1?11:d==2?7:4;
      if(p.kong){
        f.move.impact.damage=cargo?(d==1?13:d==3?11:12):(d==1?11:d==2?9:d==3?7:12);
        f.v.x=0;
      }
      if(p.id=="f23")f.move.impact.damage=!d?8:d==1?5:d==2?3:7;
      if(p.id=="f48"){f.move.start=14;f.move.total=31;f.move.impact.damage=d==1?11:d==2?7:9;}
      if(p.id=="f45"){f.move.start=14;f.move.total=30;f.move.impact.damage=d==0?9:d==1?11:d==2?10:6;}
      if(p.id=="f43"){f.move.start=14;f.move.total=30;f.move.impact.damage=d==1?7:d==2?2:4;}
      if(p.id=="f40"){
        constexpr float value[][5]={{5.6f,7,11.9f,7,7},{7.2f,9,15.3f,9,9},{5.4f,7,12.5f,7,7},{5.6f,7,11.9f,7,7}};
        f.move.start=14;f.move.total=30;f.move.impact.damage=value[d][f.buds[0]];
      }
      if(p.id=="f38"){f.move.start=d==3?20:14;f.move.total=d==3?36:30;f.move.impact.damage=!d?6:d==1?7:5;}
      if(p.id=="f35"){f.move.start=d==3?29:d==2?23:14;f.move.total=d==3?41:d==2?39:32;f.move.impact.damage=d==3?1:d==2?3:10;}
      if(p.id=="f33"){f.move.start=14;f.move.total=29;f.move.impact.damage=!d?6:d==1?8:5;}
      if(p.id=="f31")f.move.impact.damage=d==2?4:9;
      if(p.id=="f29")f.move.impact.damage=d==1?6:d==2?8:4;
      if(p.id=="f27")f.move.impact.damage=d==2?10:d==3?2:3;
      if(p.id=="f25e")f.move.impact.damage=d==2?6:5;
      if(p.id=="f21e")f.move.impact.damage=d==2?5:4;
      if(p.id=="f20"){f.move.impact.damage=d==0?3:d==1?6:d==2?4:2;f.slope=f.caught;}
      if(p.id=="f18")f.move.impact.damage=!d?9.408f:d==1?12.936f:d==2?8.232f:5.88f;
      if(p.id=="f16"){f.move.impact.damage=d<2?2:3;f.move.start=d==0?12:d==1?14:d==2?16:22;f.move.total=36;}
      if(p.id=="f15")f.move.impact.damage=d==1 || d==3?6:5;
      if(p.id=="f14"){
        f.move.impact.damage=d==2?2:d==3?4:12;
        if(d==2)f.move.start=24;
      }
      if(p.id=="f13")f.move.impact.damage=d==1?9:d==2?6:d==3?7:8;
      if(p.id=="f11")f.move.impact.damage=d==3?6:d==2?5:4;
      if(p.id=="f10")f.move.impact.damage=d==3?4:d==2?12:11;
      if(p.id=="f08"){
        f.move.impact.damage=!d?2:d==1?9:5;
        if(!d)f.move.start=20;
      }
      if(p.id=="f07"){f.move.impact.damage=d==0?3:d==3?1:2;f.slope=f.caught;}
      if(p.starfloat)f.move.impact.damage=d==0?5:d==1?8:d==2?10:2;
      if(p.flutter)f.move.impact.damage=d==2?5:d==3?4:9;
      if(p.id=="f04")f.move.impact.damage=d==2?7:d==3?8:10;
      if(p.mario)f.move.impact.damage=d==0?8:d==1?11:d==2?7:5;
      if(p.id=="f78")f.move.impact.damage=d==0?3:d==1?3.5f:d==2?3:4;
      if(p.id=="f77")f.move.impact.damage=d==0?6:d==1?10:8;
      if(p.id=="f76")f.move.impact.damage=d==1?14:d==2?8:4;
      if(p.id=="f75")f.move.impact.damage=d==1?7:d==3?2:3;
      if(p.id=="f74")f.move.impact.damage=d<2?10:d==2?1:8;
      if(p.id=="f73")f.move.impact.damage=d==1?11.4f:d==3?5.6f:3;
      if(p.id=="f72")f.move.impact.damage=d==1?9:d==3?6:7;
      if(p.id=="f71")f.move.impact.damage=d==0?8:d==1?10:7;
      if(p.id=="f70")f.move.impact.damage=d==0?8:d==1?11:d==2?12:3;
      if(p.id=="f69"){
        f.move.impact.damage=d==0?12:d==1?14:d==2?12:9;
        f.move.impact.angle=d==0?37:d==1?143:d==2?86:72;
      }
      if(p.id=="f68")f.move.impact.damage=d==0?9:d==1?11:d==2?10:6;
      if(p.id=="f67")f.move.impact.damage=d==0?10:d==1?11:d==2?16:5;
      if(p.relic())f.move.impact.damage=d==2?4:d==3?8:7;
      if(p.id=="f65")f.move.impact.damage=d==0?9:d==1?11:d==2?4:7;
      if(p.id=="f64"){f.levin=f.uses[0]>=5;f.move.impact.damage=d==1?9.f:d==3?7.f:3.f;}
      if(p.id=="f63")f.move.impact.damage=d==0?3.f:d==1?6.f:d==2?4.5f:5.f;
      if(p.id=="f62")f.move.impact.damage=d<2?2.f:3.f;
      if (p.id=="f61") f.move.impact.damage=d<2?3.f:d==2?4.f:7.f;
      if (p.id=="f57") f.move.impact.damage=d==0?5.f:d==1?6.f:d==2?4.f:2.5f;
      if(p.id=="f56") f.move.impact.damage=d==0?8.f:d==1?11.f:d==2?9.f:6.f;
      if(p.id=="f55") f.move.impact.damage=d==0?8.f:d==1?11.f:d==2?5.f:6.f;
      if(p.id=="f54") f.move.impact.damage=d==0?9.f:d==1?10.f:d==2?8.f:5.f;
      if (p.id=="f53") {f.move.impact.damage=7;f.slope=f.caught;}
      if (p.id=="f52") f.move.impact.damage=d==2?5.f:d==3?4.f:6.f;
    }
  }
  if(p.id=="f49" && f.action==Action::Jab){
    if(f.variant<2 && f.frame>=4 && fresh(in.attack,f.prev.attack))clear_move(f);
    else if(f.variant==1 && in.attack && f.frame>=6)begin(f,Action::Jab,{4,6,12,1.16f,{.5f,0,0,0}},3);
    else if(f.variant==3){
      if(!in.attack)begin(f,Action::Jab,{5,1,34,1.32f,{3,6,10,38}},4);
      else if(f.frame>=9)f.frame=3;
    }
  }
  bool used=false;
  if(f.action==Action::Neutral&&!f.stun&&!f.helpless)for(auto& o:s.objects){
    if(o.life<=0||!(o.prop==1||o.prop==2)||!from_kit(s,o,"f36"))continue;
    bool pick=fresh(in.grab,f.prev.grab)||fresh(in.attack,f.prev.attack);
    if(o.target==i&&pick){
      o.target=-1;o.owner=i;o.touched=0;++o.reflections;o.age=0;
      o.p=f.p+glm::vec2(.57f*f.facing,.77f);o.v={float(in.x?in.x:f.facing)*11.f,in.y*7.f+1.7f};
      o.impact.damage=o.prop==2?5.3f:6.f;used=true;break;
    }
    if(o.target<0&&pick&&std::abs(o.p.x-f.p.x)<1.08f&&std::abs(o.p.y-f.p.y-.56f)<1.04f){
      o.target=i;o.owner=i;o.v={};o.touched=0;used=true;break;}
  }
  const bool free = f.action == Action::Neutral && !f.stun&&!f.helpless&&!used;
  if (p.customizable && free && in.cycle>=1 && in.cycle<=4 && !f.prev.cycle) {
    int& selected=f.selection[in.cycle-1];selected=(selected+1)%3;cue(s,"ui_move");
  }
  if (free) {
    if (fresh(in.shield, f.prev.shield) && (in.x || in.y || !f.grounded) && s.on("dodge") && (f.grounded || !f.dodge_spent)) {
      begin(f, Action::Dodge, dodge);
      if(p.id=="f74")f.option=f.grounded && !in.x && in.y<0;
      struct DodgeFrames{const char* id;int t[9];};
      static const DodgeFrames dodge_frames[]={{"f03",{25,29,34,44,84,93,68,61,73}},{"f04e",{25,29,34,44,84,93,68,61,73}},{"f13e",{25,29,34,44,84,93,68,61,73}},{"f17",{25,29,34,44,84,93,68,61,73}},{"f19",{25,29,34,44,84,93,68,61,73}},{"f24",{25,29,34,44,84,93,68,61,73}},{"f44",{25,29,34,44,84,93,68,61,73}},{"f09",{25,29,34,57,113,127,88,81,96}},{"f12",{26,30,35,63,132,158,96,85,106}},{"f21",{21,30,35,49,84,98,70,63,76}},{"f25",{21,30,35,49,84,98,70,63,76}},{"f32",{21,30,35,49,84,98,70,63,76}},{"f26",{25,29,34,52,84,98,70,63,76}},{"f28",{25,29,34,52,84,98,70,63,76}},{"f28e",{25,29,34,52,84,98,70,63,76}},{"f30",{21,30,35,50,84,98,70,63,76}},{"f34",{21,30,35,56,84,98,70,63,76}},{"f36",{24,28,33,44,86,96,68,62,74}},{"f37",{25,29,34,56,117,126,85,75,95}},{"f39",{28,32,37,43,86,96,66,58,72}},{"f41",{25,29,34,48,98,108,74,65,91}},{"f42",{25,29,34,50,100,111,75,68,83}},{"f46",{25,29,34,45,84,98,70,63,76}},{"f47",{25,29,34,57,107,124,88,80,96}},{"f79",{25,29,34,49,97,109,75,68,83}},{"f80",{31,35,38,44,85,95,66,59,73}},{"f81",{25,29,34,47,90,100,72,64,78}},{"f82",{25,29,34,54,95,105,79,74,84}},{"c_orehagora",{25,29,34,44,84,93,68,61,73}},{"c_ctho",{25,29,34,44,84,93,68,61,73}},{"c_ladylimee",{25,29,34,44,84,93,68,61,73}},{"c_teqy",{25,29,34,44,84,93,68,61,73}},{"c_bonimonmon",{25,29,34,44,84,93,68,61,73}},{"c_pvstel_blu",{25,29,34,44,84,93,68,61,73}}};
      for(const auto& d:dodge_frames)if(p.id==d.id||((p.fortune&&std::string(d.id)=="f03")||(p.bee&&std::string(d.id)=="f12")||(p.tiger&&std::string(d.id)=="f23"))){f.variant=f.grounded?(!in.x?0:in.x==f.facing?1:2):(!in.x&&!in.y?3:4);f.move.total=f.variant<4?d.t[f.variant]:in.y>0?d.t[in.x?4:5]:in.y<0?d.t[in.x?6:7]:d.t[8];}
      if(p.id=="f49"){
        f.variant=!in.x && (f.grounded||!in.y)?2:in.x==f.facing?0:1;
        f.move.total=f.grounded?(f.variant==2?23:f.variant?32:26):(!in.x && !in.y?49:in.x?(in.y>0?81:in.y<0?64:72):in.y>0?89:62);
      }
      f.dodge_spent = !f.grounded;
      f.shield = false;
      f.v.x = (p.id=="f74" && f.grounded && !in.x?0:in.x ? in.x : (p.pulse||p.rigged||p.id=="f04e")?0:-f.facing) * (f.grounded ? 8.f : 5.f);
      if (!f.grounded) f.v.y = in.y * 4.f;
      cue(s, "roll");
    } else {
      if(p.id=="f77" && f.bench.missing==0 && in.shield && f.grounded && fresh(in.special,f.prev.special)){
        auto& w=f.bench;
        for(int n:{1,2,3})if(w.stock[n]){
          --w.stock[n];w.table=f.p+glm::vec2(.89f*f.facing,0);w.bench_hp=16;w.missing=0;cue(s,"item");break;
        }
      }
      const bool guard = s.on("shield") && f.grounded && in.shield;
      if (f.shield && !guard) f.shield_release = 0;
      if (!f.shield && guard) f.motion_ticks = 0;
      f.shield = guard;
      if (!guard) {
        // Preserve the facing on a backward aerial so its back kick is reachable.
        if (p.id!="f81" && in.x && !(p.id=="f76" && !f.grounded && in.heavy) && !(p.id=="f74" && (in.special || terry_motion(f,in))) && !((p.id=="f60" || p.id=="f60e" || p.id=="f74") && s.fighters.size()==2) && !(p.articulated() && !f.grounded && fresh(in.attack,f.prev.attack)) && !(in.stick && !f.grounded)) f.facing = in.x;
        bool readyJump=false;
        if(p.id=="f81"&&f.grounded&&in.y>=0&&(f.buffer||f.f81.squat)){
          if(!f.f81.squat){f.f81.squat=7;f.f81.shortHop=false;}
          else if(!--f.f81.squat){f.buffer=1;readyJump=true;}
          if(!in.jump)f.f81.shortHop=true;
          if(f.f81.squat)f.buffer=0;
        }else f.f81.squat=0;
        if (f.buffer) {
          const bool drop = in.y < 0 && f.grounded && s.on("drop_through") && std::abs(f.p.y - ground_at(a, f.p.x)) > .2f;
          if (f.grounded || f.coyote || (s.on("air_jump") && f.air_jumps)) {
            f.v.y = drop ? -2.f : p.id=="f20"?12.35f:p.id=="f81"?(f.grounded||f.coyote?(readyJump&&f.f81.shortHop?5.9f:6.9f):12.4f):f.grounded || f.coyote ? (p.id=="f09"?11.46f:10.4f) : p.id=="f09"?10.77f:p.id=="f12"?5.65f+.29f*f.air_jumps:10.f;
            if (!f.grounded && !f.coyote) {
              if(p.id=="f63"){f.recovered=false;f.flutter_left=26;}
              --f.air_jumps;
              if(p.id=="f24"){f.f24.jumpDelay=9;f.v.y=1.5f;}
              if(p.id=="f82"){f.f82.floatJump=16;f.v.y=2.4f;}
              if (p.flutter) f.flutter_left=32;
              if (p.starfloat) f.v.y=6.5f+.57f*f.air_jumps;
            }
            cue(s, drop ? "drop" : f.grounded || f.coyote ? "jump" : "double");
            if (drop) f.p.y -= .12f;
            if (!drop && f.art==0)f.v.y*=1.37f;
            if (!drop && std::abs(f.v.x) >= p.run*.80f) f.v.x += 1.8f * sign(f.v.x);
            f.grounded = false;
            f.coyote = f.buffer = f.jump_age = 0;
          }
        }
        if ((p.id=="f22" || p.id=="f50" || p.id=="f54" || p.id=="f55" || p.id=="f56" || p.mario || p.kong || p.flutter || p.starfloat || p.id=="f07" || p.id=="f08" || p.id=="f10" || p.id=="f11" || p.id=="f13" || p.id=="f14" || p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f25e" || p.id=="f23" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f04" || p.id=="f78" || p.id=="f77" || p.id=="f76" || p.id=="f75" || p.id=="f74" || p.id=="f73" || p.id=="f72" || p.id=="f71" || p.id=="f70" || p.id=="f69" || p.id=="f68" || p.id=="f67" || p.relic() || p.id=="f65" || p.id=="f64" || p.id=="f63" || p.id=="f62" || p.id=="f61" || p.id=="f57" || p.id=="f58" || p.id=="f59" || (p.id=="f60" || p.id=="f60e") || p.customizable || p.pulse || p.rigged || p.id=="f04e") && !(p.id=="f74" && terry_motion(f,in)) && !((p.id=="f60" || p.id=="f60e") && in.taunt==1 && (f.motion_code%1000==236 || f.motion_code%1000==214 || f.motion_code%1000==623)) && f.grounded && in.taunt>0 && in.taunt<=3 && !f.prev.taunt && !pressed(in))
          {if(p.id=="f81")f.f81.code=0;begin(f,Action::Taunt,p.id=="f50" && in.taunt==3?Move{21,10,60,1.05f,{.5f,1,2,80}}:p.id=="f09" && in.taunt==3?Move{45,1,69,1.04f,{2,9,8,-80}}:p.id=="f81" && in.taunt==1?Move{18,46,89,1.88f,{6,0,0,0}}:Move{0,0,p.pulse||p.rigged||p.id=="f04e"?72:60,0,{}},in.taunt-1);}
        else if(p.id!="f81"||!f.f81.squat)start_attack(s, f, p, in);
      }
    }
  } else {
    f.shield = false;
  }
  ++f.shield_release;
  if (f.shield) {
    f.shield_hp -= .18f;
    f.shield_release = 100;
  } else if (!in.shield && f.shield_release > 30) {
    f.shield_hp = std::min(55.f, f.shield_hp + .12f);
  }
  if (f.shield_hp <= 0) {
    f.shield_hp = 20; f.shield = false; f.stun = 45; f.shield_release = 100;
    if(p.id=="f12"){f.grounded=false;f.launch={0,56};f.v={};f.stun=120;f.attacker=-1;} cue(s, "shield_break");
  }
  if (++f.jump_age < 12 && p.id!="f81" && !f.f82.floatJump && f.prev.jump && !in.jump && f.v.y > 4.4f) f.v.y = 4.4f;
  if (f.coyote) --f.coyote;
  if (!p.pulse && !p.rigged && p.id!="f04e" && f.action == Action::Dodge && f.frame >= 3 && f.frame <= 16) f.protection = std::max(f.protection, 1);
  if(p.id=="f49" && f.action==Action::Dodge){
    int start=f.grounded?(f.variant==2?3:4):2;
    int end=f.grounded?(f.variant==0?12:14):(f.variant==2?26:18);
    if(f.frame+1>=start && f.frame+1<=end)f.protection=std::max(f.protection,1);
  }
  if (p.id=="f53" && f.action==Action::Special && !f.variant && !f.option && in.shield && f.frame<f.move.start) {
    f.stored_light=f.charge;clear_move(f);
  }
  if(p.id=="f72" && f.action==Action::Special){
    if(f.variant==3 && f.spell<0){
      if(f.frame && in.y && !f.prev.y)f.cursor=(f.cursor+4-in.y)%4;
      if(in.shield || in.jump || f.slope>=260){clear_move(f);return;}
      if(f.frame && (fresh(in.attack,f.prev.attack) || fresh(in.special,f.prev.special))){
        int pick=f.selection[f.cursor];float cost=costs[pick]<0?f.mp:float(costs[pick]);
        if(f.mp<cost || cost<=0){cue(s,"ui_reject");clear_move(f);return;}
        f.mp-=cost;f.power=int(cost);f.option=pick;f.move.impact.damage=cost;
        if(pick==20)pick=random(s)%20;
        f.spell=pick;f.frame=0;f.slope=0;
        f.move.total=pick==13?78:pick==19?72:48;
      }else if(f.frame){++f.slope;f.frame=0;}
    }
    if(f.variant<3 && f.frame+1==f.move.start && in.shield){clear_move(f);return;}
  }
  if(p.id=="f70" && f.action==Action::Special){
    if(f.variant==3 && f.frame<13){
      if(in.x)f.facing=in.x;
      if(in.attack){f.option=1;f.frame=12;}
    }
    if(f.variant==1 && f.frame<12){
      if(f.option){f.charge=f.stored_light;}
      else if(in.shield){f.stored_light=std::max(1,f.charge);clear_move(f);}
      else if(f.frame && (fresh(in.special,f.prev.special) || in.attack)){f.option=2;}
      else if(f.charge==48){f.stored_light=48;clear_move(f);}
    }
  }
  if(p.id=="f43" && f.action==Action::Special && f.variant==2 && !f.started_air && f.frame==7 && in.special && f.charge<48){--f.frame;++f.charge;}
  if(p.id=="f38" && f.action==Action::Special && (f.variant==1 || f.variant==3) && f.frame==f.move.start-1 && in.special && f.charge<48){--f.frame;++f.charge;}
  if(p.id=="f33" && !f.trainer && f.action==Action::Special && f.variant==1 && f.frame==9 && in.special && f.charge<48){--f.frame;++f.charge;}
  if(p.id=="f78" && f.action==Action::Special){
    if(f.variant<2 && f.frame<f.move.start && in.shield){clear_move(f);return;}
    if(f.variant<2 && f.frame==f.move.start-1 && in.special && f.charge<(f.variant?32:60)){--f.frame;++f.charge;}
    if(f.variant==2 && f.frame<9){
      if(in.x || in.y)f.sky.axis=glm::normalize(glm::vec2(float(in.x),float(in.y)));
      if(f.frame==7 && in.special){f.sky.octa=true;f.move.total=62;}
    }
  }
  if(p.id=="f76" && f.action==Action::Special && !f.started_air && f.variant==1 && f.slope && f.frame==16 && in.heavy && f.charge<48)--f.frame,++f.charge;
  if(p.id=="f75"){
    if(f.action==Action::Special && f.variant==3 && f.frame<18 && in.x)f.facing=in.x;
    if(f.action==Action::Heavy && !f.variant && f.frame<17 && in.y)f.slope=in.y;
    if(f.action==Action::Special && !f.variant && f.frame<18 && f.charge<24 && (in.shield || in.jump)){clear_move(f);return;}
  }
  if(p.id=="f03"&&f.action==Action::Special&&in.special&&((!f.variant&&f.frame==15&&f.charge<36)||(f.variant==2&&!f.startedAir&&f.frame==3&&f.charge<60))){
    ++f.charge;
  }else if(p.id=="f04e"&&f.action==Action::Special&&f.variant==0&&f.frame==13&&in.special&&f.f04e.energy<125){
    if(++f.f04e.energy==125)clear_move(f);
  }else if(p.id=="f19"&&f.action==Action::Special&&f.variant==1&&f.frame==12&&in.special&&f.charge<90){
    ++f.charge;
  }else if(p.id=="f21"&&f.action==Action::Special&&!f.variant&&in.special&&f.frame==11&&f.charge<60){
    f.charge++;if(in.y)f.f21.sweep=in.y;
  }else if(p.id=="f24"&&f.action==Action::Special&&!f.variant&&f.f24.storing&&f.frame==12){
    if(in.shield||in.jump){clear_move(f);f.stun=4;if(in.jump)f.buffer=5;}
    else if(!in.special){f.f24.storing=false;++f.frame;}
    else if(++f.f24.energy==133){clear_move(f);f.f24.storing=false;}
  }else if(p.id=="f25"&&f.action==Action::Special&&!f.variant&&in.special&&f.frame==11&&f.charge<239){
    f.charge++;if(in.x)f.facing=in.x;
  }else if(p.id=="f28"&&f.action==Action::Signature&&f.frame==16&&in.signature&&f.f28.aimHold<150){
    ++f.f28.aimHold;
    f.f28.mark.x=std::clamp(f.f28.mark.x+in.x*.137f,-9.25f,9.25f);f.f28.mark.y=std::clamp(f.f28.mark.y+in.y*.103f,-1.3f,5.4f);
  }else if(p.id=="f28"&&f.action==Action::Special&&!f.variant&&f.frame==15&&(f.f28.turnPause||(in.special&&f.charge<60))){
    if(!f.f28.turnPause&&!f.f28.aimPause&&in.x&&in.x!=f.facing){f.f28.turnPause=7;f.facing=in.x;}
    if(!f.f28.turnPause&&!f.f28.aimPause&&in.y&&(in.y>0?2:1)!=f.f28.rushY){f.f28.aimPause=7;f.f28.rushY=in.y>0?2:1;}
    if(f.f28.turnPause)--f.f28.turnPause;else if(f.f28.aimPause)--f.f28.aimPause;else f.charge++;
    f.move.start=f.f28.rushY==2?17:16;f.move.total=f.f28.rushY==2?(f.startedAir?41:43):(f.startedAir?43:46);
  }else if(p.id=="f28e"&&f.action==Action::Special&&!f.variant&&f.frame==15&&(f.f28e.turnPause||(in.special&&f.charge<60))){
    if(!f.f28e.turnPause&&!f.f28e.aimPause&&in.x&&in.x!=f.facing){f.f28e.turnPause=7;f.facing=in.x;}
    if(!f.f28e.turnPause&&!f.f28e.aimPause&&in.y&&(in.y>0?2:1)!=f.f28e.rushY){f.f28e.aimPause=7;f.f28e.rushY=in.y>0?2:1;}
    if(f.f28e.turnPause)--f.f28e.turnPause;else if(f.f28e.aimPause)--f.f28e.aimPause;else f.charge++;
    f.move.start=f.f28e.rushY==2?17:16;f.move.total=f.f28e.rushY==2?(f.startedAir?41:43):(f.startedAir?43:46);
  }else if(p.id=="f32"&&f.action==Action::Special&&in.special&&((!f.variant&&f.frame==19&&f.charge<209)||(f.variant==1&&f.frame==15&&f.charge<85))){
    ++f.charge;
  }else if(p.id=="f47"&&f.action==Action::Special&&!f.variant&&f.frame==17&&!f.f47.solarFire){
    for(auto& b:s.fighters)if(enemy(f,b)&&std::abs(b.p.y-f.p.y)<1.25f&&(b.p.x-f.p.x)*f.facing>0&&(b.p.x-f.p.x)*f.facing<1.3f)b.v.x=f.facing*1.2f;
    f.f47.sun=std::min(90,f.f47.sun+1);f.charge=f.f47.sun;
    if(f.f47.sun==90){clear_move(f);f.stun=4;}
  }else if(p.id=="f49"&&f.action==Action::Special&&!f.variant&&f.frame==f.move.start-1&&in.special&&!f.f49.uppercut&&f.charge<87){
    ++f.charge;
  }else if((p.id=="f79"||p.id=="f80")&&f.action==Action::Special&&!f.variant&&f.frame==(p.id=="f80"?4:9)&&in.special&&f.charge<(p.id=="f80"?60:43)){
    ++f.charge;
    if(p.id=="f80"&&f.charge%10==0)for(int j=0;j<int(s.fighters.size());j++){
      auto& b=s.fighters[j];if(enemy(f,b)&&glm::length(b.p-f.p)<1.14f)hit(s,i,j,{.5f,0,0,0},f.facing,Action::Special);
    }
  }else if((p.id=="f81"||p.id=="f82")&&f.action==Action::Heavy&&f.frame==(p.id=="f81"?(f.variant==2?2:5):(f.variant==0?5:f.variant==1?6:2))&&in.heavy&&s.on("heavy_charge")&&f.charge<48){
    ++f.charge;
  }else
  if(p.id=="f75" && f.action==Action::Special && !f.variant && f.frame==17 && (in.special || f.charge>=24) && f.charge<48){
    ++f.charge;
  }else
  if(p.id=="f73" && f.action==Action::Special && f.variant==2 && f.frame==9 && in.special && f.charge<25){
    ++f.charge;
  }else
  if(p.id=="f72" && f.action==Action::Special && f.variant<3 && f.frame==f.move.start-1 && in.special && f.charge<48){
    ++f.charge;
  }else
  if(p.id=="f70" && f.action==Action::Special && f.frame==f.move.start-1 && f.charge<48 &&
     ((f.variant==3 && in.special && !f.option) || (f.variant==1 && !f.option))){
    ++f.charge;
  }else
  if((p.id=="f60" || p.id=="f60e") && f.action==Action::Special && f.variant==3 && in.special && f.frame==f.move.start-1 && f.charge<48){
    ++f.charge;
  } else if(p.starfloat && f.action==Action::Special && f.variant==1 && f.frame==11 && in.special && f.charge<48){
    ++f.charge;
  } else if(p.kong && f.action==Action::Special && !f.variant && f.frame==15 && in.special && f.charge<240){
    ++f.charge;
  } else if (((p.mario && f.variant==3) || (p.armored() && p.id!="f04e" && f.variant==0) || (p.custom() && f.variant==p.windup)) && f.action == Action::Special && f.frame == f.move.start - 1 && in.special && f.charge < 48) {
    ++f.charge;
  } else if(p.id=="f58" && f.action==Action::Special && !f.variant && f.frame==f.move.start-1 && in.special && f.charge<48){
    ++f.charge;
  } else if(p.id=="f56" && f.action==Action::Special && !f.variant && f.frame==f.move.start-1 && in.special && f.charge<48) {
    ++f.charge;
  } else if (p.id=="f55" && f.action==Action::Special && f.variant<2 && f.frame==f.move.start-1 && in.special && f.charge<(f.variant?48:56)) {
    ++f.charge;
  } else if (p.id=="f53" && f.action==Action::Special && f.frame==f.move.start-1 && in.special && f.charge<48 &&
              ((!f.variant && !f.option) || (f.variant==1 && f.option==1))) {
    ++f.charge;
  } else if (p.id=="f52" && f.action==Action::Special && f.frame==f.move.start-1 && in.special && f.charge<48 &&
      ((f.variant==0 && f.option==2) || (f.variant==1 && f.option==1) || (f.variant==2 && f.option==2 && !f.started_air))) {
    ++f.charge;
  } else if (p.id=="f50" && f.action==Action::Special && f.variant==1 && f.frame==f.move.start-1 && in.special && f.charge<48) {
    ++f.charge;
  } else if (p.id=="f22" && f.action==Action::Special && f.variant==2 && f.grounded && f.frame==f.move.start-1 && in.special && f.charge<48) {
    ++f.charge;
  } else if (f.action == Action::Heavy && p.id!="f81" && p.id!="f82" && f.frame == heavy_frame(p,f) && in.heavy && s.on("heavy_charge") && f.charge < 48) {
    ++f.charge;
  } else {
    ++f.frame;
  }
  if((p.id=="f60" || p.id=="f60e")){
    int beat=f.frame-f.move.start;
    if(f.action==Action::Special){
      if(f.variant<3){
        if(beat<0 && (in.attack || in.special))f.power=std::max(f.power,f.frame>=7?2:f.frame>=4?1:0);
      }else{
        f.power=f.charge>=44?2:f.charge>=18?1:0;
        if(beat<0 && f.charge>2 && in.x && !f.prev.x && f.dash_frames){
          clear_move(f);f.v.x=in.x*p.run*1.5f;
        }
      }
      if(f.variant==1 && beat>=0 && beat<24){f.v.x=f.facing*(5.5f+1.35f*f.power);if(f.started_air)f.v.y=.4f;}
    }
    if((f.action==Action::Jab && !f.variant || f.action==Action::Tilt) && f.frame==4 && in.attack){
      f.strong_input=true;f.move.start=10;f.move.total=36;f.move.active=8;
      if(f.action==Action::Jab){f.move.reach=1.53f;f.move.impact={f.close_input?12.f:10.f,7,10,f.close_input?78.f:32.f};f.chain=0;}
    }
    if(f.action==Action::Throw && f.caught>=0){
      if(f.variant==3 && beat==-5){
        float points=p.id=="f60e"?3:5;
        if(s.on("percent"))s.fighters[f.caught].percent+=points;
        f.dealt+=points;++f.hits;cue(s,"hit_light");
      }
      if(f.variant==2 && !beat)for(int j=0;j<int(s.fighters.size());++j)
        if(j!=f.caught && enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-s.fighters[f.caught].p)<1.27f)
          hit(s,i,j,{15,7,12,68},f.facing);
    }
    if(p.id=="f60e" && f.action==Action::Special && f.command>=4 && beat==-1)f.strong_input=in.attack;
    if(p.id=="f60e" && f.action==Action::Signature){
      if(f.finisher_kind==2 && beat<=10 && (fresh(in.attack,f.prev.attack)||fresh(in.special,f.prev.special)))
        f.stored_light=std::min(7,f.stored_light+1);
      if(beat==(f.finisher_kind==1?44:39+3*f.stored_light)){f.grounded=false;f.coyote=0;f.v.y=f.finisher_kind==1?6.2f:11.2f;}
    }else if(f.action==Action::Signature && f.finisher_kind!=2){
      if(beat==1 && !f.touched)f.finisher_kind=3;
      if(beat==24){f.grounded=false;f.coyote=0;f.v.y=9.4f;}
    }
  }
  if(p.id=="f59"){
    if(f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{2,13,23,1.28f,{.4f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack)f.frame=2;
    if(f.action==Action::Special && f.variant==2 && f.frame>f.move.start && f.frame<=f.move.start+34){
      f.v.y=7.4f;f.v.x=in.x*4.7f;
      if(f.frame>=f.move.start+14 && fresh(in.attack,f.prev.attack)){
        clear_move(f);begin(f,Action::Air,{5,10,35,1.16f,{11,5,8,55}},0);
      }
    }
    if(fresh(in.special,f.prev.special) && !f.stun){
      const bool can_live=std::any_of(s.objects.begin(),s.objects.end(),[&](const Object& o){
        return o.owner==i && o.kind==Object::Kind::TrickCan && o.life>0 && o.pulse_tick<0;
      });
      for(auto& o:s.objects)if(o.owner==i && o.life>0 && o.pulse_tick<0 && !in.y){
        if(o.kind==Object::Kind::Clay && (in.x || !can_live)){
          o.pulse_tick=0;o.v={};o.life=27;
          if(f.action==Action::Special && f.frame==1)clear_move(f);
          break;
        }
        if(o.kind==Object::Kind::TrickCan && !in.y && !in.x){
          o.v={f.facing*(4.6f+.35f*o.pressure),3.95f};o.touched=0;++o.pressure;
          for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) &&
            glm::length(s.fighters[j].p+glm::vec2(0,.6f)-o.p)<.99f)hit(s,i,j,{1.8f,0,0,0},f.facing);
          if(o.pressure>=8)o.pulse_tick=0;
          if(f.action==Action::Special && f.frame==1)clear_move(f);
          break;
        }
      }
    }
    if(f.action==Action::Throw && f.variant==3 && f.frame==f.move.start && f.caught>=0){
      for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j]) &&
        glm::length(s.fighters[j].p-s.fighters[f.caught].p)<1.15f)hit(s,i,j,{4,5,6,48},f.facing);
    }
  }
  if(p.id=="f58") {
    int t=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{2,13,23,1.2f,{.5f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack)f.frame=2;
    if(f.action==Action::Special && f.variant==1 && t>=0 && t<36) {
      if(!f.skid && in.x==-f.facing) {f.skid=f.frame;f.touched=0;}
      f.v.x=f.skid?0:f.facing*(9+std::min(6.f,t*.28f));
    }
    if(f.action==Action::Special && f.variant==2 && f.ejected && t>=3 && !f.mallet && fresh(in.attack,f.prev.attack)){
      f.mallet=f.frame;f.touched=0;
    }
    if(f.action==Action::Throw && f.caught>=0 && ((!f.variant && t==-4) || (f.variant==3 && t>=-21 && t<0 && t%3==0))) {
      float points=f.variant?1.2f:3.f;
      if(s.on("percent"))s.fighters[f.caught].percent+=points;
      ++f.hits;f.dealt+=points;cue(s,"hit_light");
    }
  }
  if(p.id=="f23"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && v!=3 && f.caught>=0 && t==f.move.start-4){
      int pts=v==2?10:5;
      if(s.on("percent"))s.fighters[f.caught].percent+=pts;
      ++f.hits;f.dealt+=pts;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(!v && t>2 && t<42 && !f.option && in.x*f.facing<0){f.facing=-f.facing;f.option=1;}
      if(v==1 && t>=6 && t<=20 && !f.option)f.v.x=8.3f*f.facing;
      if((v==1 || v==2) && f.caught>=0){
        int j=f.caught;auto& b=s.fighters[j];
        bool escape=b.prev.jump && b.prev.attack;
        if(escape || t>=(v==1?30:32)){
          release_grab(s,i);f.option=2;
          float n=escape?(v==1?4:6):v==2?9:f.started_air?15:12;
          hit(s,i,j,{n,6,9,v==2?58.f:22.f},f.facing,Action::Throw);
          if(v==2){f.recovered=false;f.v={-4.f*f.facing,4.6f};}
        }else if(v==2 && t>=14 && t<=26 && (t-14)%4==0){
          if(s.on("percent"))b.percent+=1.9f;
          ++f.hits;f.dealt+=1.9f;cue(s,"hit_light");
        }else if(v==1 && f.started_air && t>19)f.v.y=-8;
      }
      if(v==3 && t>=12 && t<=23 && !f.started_air)f.v.x=9.7f*f.facing;
    }
    if(f.action==Action::Signature && t>=46 && t<=66)f.v.x=f.option?1.f*f.facing:19.f*f.facing;
    if((f.action==Action::Air && !v && t<=17) || (f.action==Action::Heavy && v==2 && t<=29) ||
       (f.action==Action::Signature && t<=46)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=8;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(f.action==Action::Heavy?(.76f-1.52f*(t-17)/12.f):f.action==Action::Signature?1.3f:.74f),.06f);
      }
    }
  }
  if(p.id=="f48"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Jab && !v && t==12 && in.attack){f.variant=3;f.frame=0;f.move={4,21,33,1.35f,{.3f,0,0,0}};f.chain=0;f.power=0;return;}
    if(f.action==Action::Special){
      if(v==1 && !f.star_wait && (t==10 || t==16 || t==22)){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=59;o.radius=.27f;
        o.p=f.star_mode?f.star_pos:f.p+glm::vec2(f.facing*.58f,1.07f);
        o.v={f.facing*11.67f,(16-t)*.28f};o.impact={3,0,0,0};
        s.objects.push_back(o);
      }
      if(v==2 && t<=9 && in.x)f.slope=in.x;
      if(v==3 && t>=8 && t<=35)for(auto& o:s.objects)if(o.life>0 && o.owner!=i && o.pulse_tick>-680){
        auto delta=f.p+glm::vec2(0,.93f)-o.p;float r=glm::length(delta);
        if(r<.67f){o.life=0;f.option++;cue(s,"cell_pick");}
        else if(r<=5.1f)o.v=glm::normalize(delta)*13.25f;
      }
    }
    if(f.action==Action::Signature && t>=20 && t<=75 && ((t<=65 && !(t%5)) || t==75)){
      float size=1.4f+.033f*(t-20);
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.halo_target)<size)
        hit(s,i,j,t==75?Impact{12,10,13,46}:Impact{1,0,0,0},f.facing,Action::Signature);
    }
    bool strike=f.action==Action::Jab || f.action==Action::Dash || f.action==Action::Tilt || f.action==Action::Heavy || f.action==Action::Air;
    if(strike && t>=f.move.start && t<f.move.start+f.move.active){
      int age=t-f.move.start;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto& b=s.fighters[j];
        if((f.power&(1<<j)) && !b.shield && !b.stand && b.held_by<0){b.stun=9;b.v=b.launch={};b.p=f.p+glm::vec2(.73f*f.facing,0);}
        for(int partner=0;partner<2;++partner){
          if(partner && (f.star_wait || f.star_mode==1 || f.star_mode==3))continue;
          auto g=b.p-(partner && f.star_mode?f.star_pos-glm::vec2(0,.86f):f.p);
          float x=g.x*f.facing,dist=std::abs(x),n=0;
          if(dist>(partner?1.41f:1.52f) || std::abs(g.y)>1.39f)continue;
          bool more=false,once=false;
          if(f.action==Action::Jab && x>=-.18f){
            if(v==3 && age%4==0){more=age<20;n=more?(partner?.1f:.3f):(partner?1.5f:2.5f);}
            if(v!=3 && !age)n=v==2?(partner?2.f:3.f):(partner?1.f:2.f);
          }
          if(f.action==Action::Dash && x>=-.39f){
            if(!age)n=3,more=!partner;
            if(!partner && age==6)n=4;
          }
          if(f.action==Action::Tilt && !age && (v==1 || x>=-.16f))n=partner?(v==1?8:v?3.5f:4.5f):(v==1?10:v?5.5f:7.5f);
          if(f.action==Action::Heavy){
            if(!v && !age && x>=-.16f)n=partner?(x<.69f?5:7):12;
            if(v==1)n=partner?(age<3?6:5):12,once=true;
            if(v==2 && ((!age && x>=0) || (age==8 && x<0)))n=partner?(age?4:5):(age?9:7);
          }
          if(f.action==Action::Air){
            if(!v && x>=0 && age<6)n=partner?3:age<3?10:7,once=true;
            if(!v && x<0 && age==6)n=partner?4:8;
            if(v==1 && x>=0 && !(age%3)){if(!partner){more=age<12;n=more?1:4;}else if(!age)n=3;}
            if(v==2 && x<0 && !age)n=partner?4:11;
            if(v==3)n=partner?4:age<3?10:age<7?5:2,once=true;
            if(v==4)n=partner?5:age>=3?6:dist<.83f?8:7,once=true;
          }
          int bit=1<<(j+8*partner);
          if(!n || once && (f.slope&bit))continue;
          bool held=more || partner && (f.power&(1<<j)) || (f.action==Action::Jab && v<2);
          if(hit(s,i,j,{n,held?0.f:5.f,held?0.f:8.f,f.action==Action::Air && v==4?-61.f:48.f},x<0?-f.facing:f.facing,f.action)){
            if(once)f.slope|=bit;
            if(!partner){if(more && !b.shield)f.power|=1<<j;else f.power&=~(1<<j);}
          }
        }
      }
    }
  }
  if(p.id=="f45"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Jab && t==9 && v!=2){
      f.variant=in.attack?1-v:2;f.frame=0;f.touched=0;f.move.start=in.attack?4:5;
      if(!in.attack)f.move.impact={2,5,7,39},f.move.total=21;
    }
    if(f.action==Action::Special && v==1 && t<10 && in.special && t>=6)f.option=1;
    if(f.action==Action::Special && v==2 && t>=8 && t<=57 && f.power){
      if(t>20 && (in.shield || fresh(in.attack,f.prev.attack))){f.power=0;f.move.total=t+7;f.v.y=0;}
      else f.v={in.x*3.6f,(f.power==2?6.7f:3.35f)*(t<48?1.f:.51f)};
    }
    if(t==f.move.start && (f.action==Action::Dash || f.action==Action::Air && (v==1 || v==2))){
      Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=57;
      o.pressure=f.action==Action::Dash?3.f:float(v);
      int dir=o.pressure==2?-f.facing:f.facing;
      o.p=f.p+glm::vec2(.55f*dir,.85f);o.v={dir*(o.pressure==3?7.85f:13.7f),o.pressure==3?1.45f:0};
      o.radius=o.pressure==3?.5f:.34f;o.impact={10,5,9,41};s.objects.push_back(o);
    }
    if((f.action==Action::Heavy || f.action==Action::Tilt) && v==1 && t>=f.move.start && t<f.move.start+f.move.active)
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=8;b.v=b.launch={};b.grounded=false;b.p=f.p+glm::vec2(f.facing*.69f,.18f);
      }
    if(f.action==Action::Signature && t>=20 && t<=76){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto& b=s.fighters[j];auto g=b.p-f.halo_target;
        if(t==20 && std::abs(g.x)<1.11f && std::abs(g.y)<1.8f && !b.shield && !b.protection)f.power|=1<<j;
        if(f.power&(1<<j)){
          b.p=f.halo_target;b.v=b.launch={};b.stun=9;
          if((t-20)%14==0)hit(s,i,j,t==76?Impact{15,11,14,43}:Impact{t==20?.5f:10.f,0,0,0},f.facing,Action::Signature);
        }else if(std::abs(g.x)<2.4f && std::abs(g.y)<1.81f && (t==34 || t==76))
          hit(s,i,j,t==34?Impact{10,0,0,0}:Impact{15,11,14,43},f.facing,Action::Signature);
      }
    }
  }
  if(p.id=="f43"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && v!=1 && f.caught>=0 && t==10){
      float amount=v==2?5:3;
      if(s.on("percent"))s.fighters[f.caught].percent+=amount;
      ++f.hits;f.dealt+=amount;cue(s,"hit_light");
    }
    if(f.action==Action::Air && v==4 && t==10)f.v.y=-11;
    if(f.action==Action::Special && v==1 && t>1 && t<10 && in.special && !f.prev.special)f.option=1;
    if(f.action==Action::Special && v==2){
      if(f.started_air && t>=8 && t<=32){f.grounded=false;f.coyote=0;f.v={in.x*3.6f,8.9f};}
      if(t>=8 && t<f.move.start+f.move.active)
        for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
          auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
          b.stun=8;b.v=b.launch={};b.grounded=false;b.p=f.p+glm::vec2(f.facing*.74f,.04f);
        }
    }
    if(f.action==Action::Signature && t>=20 && t<=78){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto& b=s.fighters[j];auto g=b.p-f.p;
        if(t==20 && g.x*f.facing>=0 && g.x*f.facing<=3.1f && std::abs(g.y)<1.8f && !b.shield && !b.protection)f.power|=1<<j;
        if(!(f.power&(1<<j)) || !active(b) || b.stand)continue;
        b.p=f.halo_target;b.v=b.launch={};b.stun=10;
        if(t==20 || t==70 || t==78 || t>=26 && t<=65 && (t-26)%3==0)
          hit(s,i,j,t==78?Impact{14,11,14,43}:Impact{t==20?1.f:t==70?2.f:2.8f,0,0,0},f.facing,Action::Signature);
      }
    }
  }
  if(p.id=="f40"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && v>=2 && f.caught>=0 && t==10){
      float amount=v==3 && f.buds[0]==3?.8f:v==3 && f.buds[0]==4?1.6f:1.f;
      if(s.on("percent"))s.fighters[f.caught].percent+=amount;
      ++f.hits;f.dealt+=amount;cue(s,"hit_light");
    }
    if(f.action==Action::Special && v==1 && t>=19 && in.special && in.y<0 && !f.prev.special){
      begin(f,Action::Special,{8,1,32,1,{}},3);return;
    }
    if(f.action==Action::Grab)f.move.reach=f.sprouts*.58f+.73f;
    if(f.action==Action::Special && v==2 && t>=9 && t<=36){
      f.grounded=false;f.coyote=0;f.v={3.76f*in.x,10.2f-f.sprouts*1.6f};
    }
    if(f.action==Action::Signature && t>=20 && t<=78){
      f.p=f.halo_target;f.v={};
      if(t==20 || t==29 || t==70 || t==78 || t>=35 && t<=63 && (t-35)%4==0)
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto g=s.fighters[j].p-f.p;float x=std::abs(g.x);
          if(x<=2.65f && std::abs(g.y)<2.54f)
            hit(s,i,j,t==78?Impact{x<1.44f?12.f:10.f,11,14,55}:Impact{t>29 && t<70?.1875f:10.f,0,0,0},f.facing,Action::Signature);
        }
    }
    if((f.action==Action::Tilt && v==1 || f.action==Action::Air && !v || f.action==Action::Dash) && t>=f.move.start && t<f.move.start+f.move.active)
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=8;b.v=b.launch={};b.grounded=false;b.p=f.p+glm::vec2(f.facing*.65f,.04f);
      }
  }
  if(p.id=="f38"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && f.caught>=0 && ((!v || v==2) && t==10 || v==3 && t>=8 && t<=16 && !(t%4))){
      if(s.on("percent"))s.fighters[f.caught].percent+=1;
      ++f.hits;f.dealt+=1;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(!v && t>=10 && t<=28){
        if(f.touched){if(!f.option){f.v={-3.f*f.facing,5.f};f.option=1;f.grounded=false;f.coyote=0;}}
        else{
          float best=7.3f;glm::vec2 dir(f.facing,-.15f);
          for(auto& b:s.fighters)if(enemy(f,b)){
            auto g=b.p-f.p;float r=glm::length(g);
            if(r>.03f && r<best){best=r;dir=g/r;f.halo_target=b.p;f.facing=g.x<0?-1:1;f.slope=1;}
          }
          f.grounded=false;f.coyote=0;f.v=dir*(14.f+f.charge*.09f);
        }
      }
      if((v==1 || v==3) && t>=f.move.start && t<=31){
        if(v==1 && t==8){f.grounded=false;f.coyote=0;f.v.y=3.8f;}
        if(!f.option && in.jump && t>=14){
          f.option=t;f.touched=f.power=0;f.grounded=false;f.coyote=0;f.v.y=9.4f;
        }
        if(!f.option)f.v.x=f.facing*(v==1?11.6f+f.charge*.091f:7.7f+f.charge*.129f);
      }
      if(v==2 && t>=8 && t<=23)f.v.x=in.x*4.f;
    }
    if(f.action==Action::Signature && t>=20 && t<=76){
      int phase=(t-20)/14,k=(t-20)%14;
      float direction=(phase%2?-1.f:1.f);
      f.p.x=f.halo_target.x+(phase?direction:1.f)*std::sin(k*.2244f)*3.6f*f.facing;
      f.p.y=f.halo_target.y;f.v={};
      if(!k)for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto g=s.fighters[j].p-f.p;
        if(std::abs(g.x)<2.15f && std::abs(g.y)<1.96f)hit(s,i,j,phase==4?Impact{10,11,14,42}:Impact{phase?6.f:12.f,0,0,0},f.facing,Action::Signature);
      }
    }
    if((f.action==Action::Tilt && v!=2 || f.action==Action::Air && (v==1 || v==3) || f.action==Action::Heavy && v==1 || f.action==Action::Special && v==3 && !f.option) && t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=8;b.v=b.launch={};b.grounded=false;
        if(f.action!=Action::Tilt)b.p=f.p+glm::vec2(f.facing*.68f,.05f);
      }
    }
  }
  if(p.id=="f35"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && f.caught>=0){
      if(v==2 && t<=23){f.p.y+=t<=11?.18f:-.165f;f.grounded=false;f.v.y=0;}
      if(v==2 && t==18 || v==3 && t>=9 && t<=25 && (t-9)%4==0){
        float amount=v==2?8.f:1.f;
        if(s.on("percent"))s.fighters[f.caught].percent+=amount;
        ++f.hits;f.dealt+=amount;cue(s,"hit_light");
      }
    }
    if(f.action==Action::Special){
      if(!f.trainer && !v && t>=10 && !in.special && !f.option){f.option=t;f.move.total=std::min(t+15,80);}
      if(v==1 && t>=f.move.start && t<=32){
        if(!f.trainer && t==12 && s.on("percent"))f.percent+=5;
        if(f.power && !f.option){f.option=t-1;if(s.on("percent"))f.percent+=5;f.move.total=f.option+41;}
        f.v.x=f.option?0.f:f.facing*(f.trainer==2?3.f:14.3f);
      }
      if(v==2 && t>=8 && t<=30){f.v={in.x*3.f,9.6f};f.grounded=false;f.coyote=0;}
      if(v==2 && t==31)f.v.y=2.3f;
      if(!v && f.trainer==1 && t>=10 && t<=21)for(auto& b:s.fighters)if(enemy(f,b) && (b.p.x-f.p.x)*f.facing>0 && std::abs(b.p.x-f.p.x)<3 && std::abs(b.p.y-f.p.y)<1.08f && !b.protection)b.p.x+=f.facing*.055f;
    }
    if((f.action==Action::Heavy && v==1 || f.action==Action::Special && !f.trainer && (v==2 || v==1 && f.option && t<=f.option+5)) && t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*.86f,.05f);
      }
    }
  }
  if(p.id=="f33" || p.id=="f35" && f.action==Action::Signature){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && v!=1 && f.caught>=0 && t==10){
      if(s.on("percent"))s.fighters[f.caught].percent+=2;
      ++f.hits;f.dealt+=2;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(v==1 && t>=10 && t<=29)f.v.x=f.facing*(f.trainer==1?3.f:10.4f+f.charge*.09f);
      if(v==2 && t>=8 && t<=30){f.v={in.x*3.f,8.6f};f.grounded=false;f.coyote=0;}
      if(v==2 && t==31)f.v.y=2.3f;
      if(!f.trainer && !v && t>=10 && t<=21)for(auto& b:s.fighters)if(enemy(f,b)){
        auto g=b.p-f.p;float x=g.x*f.facing;
        if(x>0 && x<2.8f+.075f*f.charge && std::abs(g.y)<1.08f && !b.protection){
          b.p.x+=f.facing*(.038f+.0022f*f.charge);b.v.x=f.facing*(2.1f+.105f*f.charge);
        }
      }
    }
    if(f.action==Action::Signature && t>=22 && t<=78 && (t-22)%4==0){
      int n=(t-22)/4;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto g=s.fighters[j].p-f.p;float x=g.x*f.facing;
        if(x>=-.1f && x<=8.4f && std::abs(g.y)<2.5f)
          hit(s,i,j,n==14?Impact{7.5f,11,14,44}:Impact{n<5?(x<3?.5f:1.f):n<9?.2f:5.f,0,0,0},f.facing,Action::Signature);
      }
    }
    if((f.action==Action::Air && (v==2 || v==4) || f.action==Action::Heavy && v==1 && t<=19 || f.action==Action::Special && v==2 && !f.trainer) &&
       t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(f.action==Action::Air && v==2?-.65f:.65f),.05f);
      }
    }
  }
  if(p.id=="f31"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && v==2 && f.caught>=0 && t==16){
      if(s.on("percent"))s.fighters[f.caught].percent+=7;
      ++f.hits;f.dealt+=7;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(!v && t>1 && t<13 && in.special)f.option=1;
      if(v==2 && t>=9 && t<=32){f.v={in.x*3.5f,7.4f};f.grounded=false;f.coyote=0;}
      if(v==2 && t==33)f.v.y=2.3f;
    }
    if(f.action==Action::Signature){
      if(t<=77)f.halo_target.x+=in.x*.105f;
      if(t>=25 && t<=81 && (t-25)%14==0)
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto& b=s.fighters[j];
          if(std::abs(b.p.x-f.halo_target.x)<1.32f && std::abs(b.p.y-f.halo_target.y)<3.3f)
            hit(s,i,j,t==81?Impact{15,11,13,64}:Impact{15,0,0,0},f.facing,Action::Signature);
        }
    }
    if(f.action==Action::Taunt && t==32){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto g=s.fighters[j].p-f.p;float x=g.x*f.facing;
        if(x>=-.18f && x<=1.73f && std::abs(g.y)<1.32f)hit(s,i,j,{x<.96f?3.1f:1.8f,4,5,47},f.facing,Action::Taunt);
      }
    }
    if((f.action==Action::Tilt && !v || f.action==Action::Air && (v==4 || !v) || f.action==Action::Heavy && v==1) &&
       t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=10;b.v=b.launch={};b.grounded=false;
        if(f.action!=Action::Tilt)b.p=f.p+glm::vec2(f.facing*.73f,.05f);
      }
    }
  }
  if(p.id=="f29"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && f.caught>=0 && t==f.move.start-4){
      int pts=v==0?5:v==3?4:2;
      if(s.on("percent"))s.fighters[f.caught].percent+=pts;
      ++f.hits;f.dealt+=pts;cue(s,"hit_light");
    }
    if(f.action==Action::Air && v==4 && t==10)f.v.y=-11;
    if(f.action==Action::Special && v==1 && t==9)f.option=in.special?1:0;
    if(f.action==Action::Special && v==3){
      if(t==3){f.grounded=false;f.coyote=0;f.v={5.2f*f.facing,7.52f};f.protection=7;}
      if(t>=4 && t<=19){
        if(in.attack)f.option=1;
        if(in.x)f.v.x=in.x*5.2f;
      }
      if(t==19)f.v.y=-6.6f;
    }
    if(f.action==Action::Signature){
      if(t<58)f.halo_target.x+=in.x*.094f;
      if(t==62 || (t>=18 && t<=54 && (t-18)%4==0)){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto& b=s.fighters[j];float dx=std::abs(b.p.x-f.halo_target.x);
          if(dx<1.73f && b.p.y-f.p.y>-.78f && b.p.y-f.p.y<4.1f){
            if(hit(s,i,j,t==62?Impact{dx<.79f?25.f:20.f,11,14,63}:Impact{dx<.79f?1.6f:1.2f,0,0,0},f.facing,Action::Signature) && t<62 && !b.shield){
              b.stun=8;b.v=b.launch={};
            }
          }
        }
      }
    }
    if((f.action==Action::Tilt && v==1 || f.action==Action::Heavy && v<2 || f.action==Action::Air && v==1 ||
        f.action==Action::Special && v==2) && t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=10;b.v=b.launch={};b.grounded=false;b.p=f.p+glm::vec2(f.facing*.77f,.06f);
      }
    }
  }
  if(p.id=="f27"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Jab && t==21 && in.attack)f.frame=3;
    if(f.action==Action::Throw && f.caught>=0){
      if((v<2 && t==f.move.start-4) || (v==3 && t>=3 && t<=21 && t%2)){
        float val=v==3?(t==21?1.f:.5f):v?7:6;
        if(s.on("percent"))s.fighters[f.caught].percent+=val;
        ++f.hits;f.dealt+=val;cue(s,"hit_light");
      }
      if(v==2 && t==20)for(int j=0;j<int(s.fighters.size());++j)
        if(j!=f.caught && enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.56f)
          hit(s,i,j,{7,6,8,69},f.facing,Action::Throw);
    }
    if(f.action==Action::Special){
      if(!v && t>=8 && t<=28){
        f.v.x=in.x?in.x*6.1f:4.5f*f.facing;
        if(in.special){f.grounded=false;f.coyote=0;f.v.y=3;}
      }
      if(v==1 && t>=8 && t<=41){f.v={9.3f*f.facing,in.y*4.3f};if(in.y>0)f.grounded=false,f.coyote=0;}
      if(v==2 && t>8 && t<=25)f.v.x=f.facing*5.7f*std::cos((t-8)*.23f);
      if(v==3){
        if(t>=6 && t<=18){f.protection=3;f.v={};if(in.x)f.slope=in.x;}
        if(t==18)f.p.x+=f.slope*2.39f;
        if(t>=9 && t<=21 && (in.attack || in.special))f.option=1;
      }
      if(!f.grounded && t>=f.move.total-1){f.frame=f.move.total-2;f.recovered=true;f.air_jumps=0;}
    }
    bool hold=f.action==Action::Air && (v==1 || v==2) || f.action==Action::Heavy && v==1 ||
      f.action==Action::Tilt && !v || f.action==Action::Jab || f.action==Action::Special && (v==1 || v==2) || f.action==Action::Signature;
    if(hold && t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=10;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(f.action==Action::Air && v==2?-.75f:.75f),.07f);
      }
    }
  }
  if(p.id=="f25e"){
    int t=f.frame;
    if(f.action==Action::Special && f.variant==1){
      if(f.option<3 && t>=10 && t<=24 && fresh(in.special,f.prev.special)){
        ++f.option;f.slope=f.option==1?std::max(0,int(in.y)):int(in.y);
        f.frame=1;f.touched=0;f.move.active=f.option==3 && f.slope<0?13:4;
      }
      if(f.frame<=7)f.v.x=f.facing*1.69f;
    }
    if(f.action==Action::Special && f.variant==2 && t>=26 && !f.grounded)f.v={0,-16.8f};
    if(f.action==Action::Signature){
      if(t>=7 && t<14)f.v.x=f.facing*14.7f;
      if(t==14)f.halo_target=f.p+glm::vec2(f.facing*.93f,0);
      if(f.power && t>14 && t<=47){
        float u=std::clamp((t-19)/11.f,0.f,1.f)-std::clamp((t-35)/12.f,0.f,1.f);
        if(t==29 || t==45)f.facing=-f.facing;
        f.p=f.halo_target+glm::vec2((t>=29 && t<45?-f.facing:f.facing)*(2*u-1)*.93f,.66f*std::sin(u*3.14159f));
        f.v={};f.protection=3;
      }
    }
    bool dance=f.action==Action::Special && f.variant==1 && f.frame<=f.move.start+f.move.active-1;
    if(dance || (f.action==Action::Air && !f.variant && t<=14 || f.action==Action::Heavy && f.variant==1 && t<=29 ||
       f.action==Action::Special && f.variant==2 && t<=36 || f.action==Action::Signature && t<=47)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0 || !b.stun && dance)continue;
        b.stun=12;b.v=b.launch={};b.grounded=false;b.p=f.action==Action::Signature?f.halo_target:f.p+glm::vec2(.87f*f.facing,.06f);
      }
    }
  }
  if(p.id=="f21e"){
    int t=f.frame;
    if(f.action==Action::Special && f.variant==1){
      if(f.option<3 && t>=10 && t<=24 && fresh(in.special,f.prev.special)){
        ++f.option;f.slope=f.option==1?std::max(0,int(in.y)):int(in.y);
        f.frame=1;f.touched=0;f.move.active=f.option==3 && f.slope<0?13:4;
      }
      if(f.frame<=7)f.v.x=f.facing*1.6f;
    }
    if(f.action==Action::Signature && t>=14 && t<=33)f.v.x=f.touched?0:17.4f*f.facing;
    bool dance=f.action==Action::Special && f.variant==1 && f.frame<=f.move.start+f.move.active-1;
    if(dance || (f.action==Action::Air && !f.variant && t<=14 || f.action==Action::Heavy && f.variant==1 && t<=20)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0 || !b.stun)continue;
        b.stun=12;b.v=b.launch={};b.grounded=false;b.p=f.p+glm::vec2(.87f*f.facing,.06f);
      }
    }
  }
  if(p.id=="f20"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Jab && v==2 && t==20 && in.attack)f.frame=2;
    if(f.action==Action::Throw && f.slope>=0 && f.slope<int(s.fighters.size())){
      auto& b=s.fighters[f.slope];
      if(t==f.move.start+(v?6:-4) && active(b) && !b.stand && !b.protection && (f.caught==f.slope || (b.attacker==i && b.stun))){
        float amount=!v || v==2?4:3;
        if(s.on("percent"))b.percent+=amount;
        ++f.hits;f.dealt+=amount;cue(s,"hit_light");
      }
    }
    if(f.action==Action::Special && v==2){
      if(t<29){
        f.v={};if(t>3 && (in.x || in.y))f.slope=in.x,f.option=in.y;
      }else if(t==29){
        auto aim=glm::vec2(f.slope,f.option);
        if(!f.slope && !f.option)aim={0,1};
        if(f.slope)f.facing=f.slope;
        f.v=glm::normalize(aim)*14.f;f.recovered=true;f.grounded=false;f.coyote=0;
      }
    }
    if(f.action==Action::Special && v==1 && t>=8 && t<=17)f.v={14.f*f.facing,0};
    if(t>=f.move.start && t<f.move.start+f.move.active && (f.action==Action::Jab || f.action==Action::Air ||
      f.action==Action::Heavy || f.action==Action::Tilt || f.action==Action::Signature || f.action==Action::Special && v==2)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*.72f,.06f);
      }
    }
  }
  if(p.id=="f18"){
    int t=f.frame;
    if(f.action==Action::Special && !f.variant && t==12){
      Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=89;o.radius=.33f;
      o.p=f.p+glm::vec2(.68f*f.facing,.94f);o.v={8.2f*f.facing,-2.5f};o.impact={5.88f,4,6,36};
      s.objects.push_back(o);
    }
    if(f.action==Action::Special && f.variant==3 && t>=8 && t<=34){
      if(in.x)f.v.x=3.1f*in.x;
      if(in.special){f.grounded=false;f.coyote=0;f.v.y=2.75f;}
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.shield)continue;
        b.p=f.p+glm::vec2(.58f*f.facing,.07f);b.stun=6;b.v=b.launch={};b.grounded=false;
      }
    }
    if(f.action==Action::Signature && t>=18 && t<=57 && (t-18)%13==0){
      int k=(t-18)/13;
      const float values[][4]={{3.528f,3.7632f,3.9984f,4.2336f},{2.7048f,2.94f,3.0576f,3.2928f}};
      for(int rear=0;rear<2;++rear){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=65;o.radius=.66f;
        o.overdrive=true;o.pressure=rear?2:1;
        o.p=f.p+glm::vec2((.92f-rear*1.04f)*f.facing,rear?1.19f:.48f);o.v.x=11.4f*f.facing;
        o.impact={values[rear][k],rear && k==3?11.f:0.f,rear && k==3?14.f:0.f,42};
        s.objects.push_back(o);
      }
    }
  }
  if(p.id=="f16"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw && f.caught>=0 && t==f.move.start-4){
      float pts=v<2?5.f:3.f;
      if(s.on("percent"))s.fighters[f.caught].percent+=pts;
      ++f.hits;f.dealt+=pts;cue(s,"hit_light");
    }
    if(f.action==Action::Jab && v==2 && t==20 && in.attack)f.frame=2;
    if(f.action==Action::Air && v==4 && t==15)f.v.y=-9;
    if(f.action==Action::Special){
      if(!v){
        if(t==4 && in.special && f.stored_light<6){
          if(!(f.slope++%8))++f.stored_light;
          if(in.shield)clear_move(f);
          else f.frame=3;
        }else if(in.shield && t<=4)clear_move(f);
        else if(t>=5 && t<=15 && t%2){
          if(t==5)f.option=std::max(1,f.stored_light),f.stored_light=0;
          if((t-5)/2<f.option){
            Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=29;o.radius=.22f;
            o.p=f.p+glm::vec2(.47f*f.facing,.82f);o.v={18.f*f.facing,f.grounded?0.f:-5.f};o.impact={1.5f,0,0,0};
            s.objects.push_back(o);
          }
        }
      }
      if(v==1){
        if(t==12)f.halo_target=f.p+glm::vec2(1.24f*f.facing,.65f);
        if(t>=12 && t<=37)for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto& b=s.fighters[j];auto delta=f.halo_target-b.p-glm::vec2(0,.65f);
          float r=glm::length(delta);
          if(t>=25 && t<37 && r<1.97f && !b.shield && !b.protection)b.p+=delta*.17f;
          if((t==12 && r<.76f) || (t==25 && r<1.95f) || (t==37 && r<1.52f))
            hit(s,i,j,t==37?Impact{12.6f,7,10,57}:Impact{1,0,0,0},f.facing,Action::Special);
        }
      }
      if(v==2){
        if(t==12 && f.grounded)f.p.y+=.24f;
        if(t>=12 && t<=29){f.protection=3;f.grounded=false;f.coyote=0;f.recovered=true;f.v={};}
        if(t==29){f.p+=glm::vec2(3.13f*in.x,in.y<0?-1.5f:in.x?.42f:3.43f);f.v.y=4.1f;}
        if(t==12 || t==30)for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(f.p-s.fighters[j].p)<1.43f)
          hit(s,i,j,t==12?Impact{12,7,9,56}:Impact{5,5,7,67},f.facing,Action::Special);
      }
      if(v==3){
        if(t<15)f.v.x=f.facing*4.5f;
        if(t==14)f.v.y=-4;
        if(t>17 && t<35 && f.slope && f.option<2 && fresh(in.special,f.prev.special)){
          ++f.option;f.slope=f.touched=0;f.frame=0;f.grounded=false;f.coyote=0;
          if(in.x)f.facing=in.x>0?1:-1;
          f.v={5.f*f.facing,3.2f};
        }
      }
    }
    if(f.action==Action::Signature){
      if(t==8){
        f.halo_target=f.p;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto& b=s.fighters[j];auto g=b.p-f.p;
          if(g.x*f.facing>=-.36f && g.x*f.facing<2.3f && std::abs(g.y)<1.45f && !b.shield &&
             hit(s,i,j,{1,0,0,0},f.facing,Action::Signature)){f.power|=1<<j;f.halo_target=b.p;}
        }
      }
      if(f.power && t>8 && t<=64){
        int n=(t-17)/3;
        f.facing=t<17 || t>=60 || n%2==0?1:-1;
        f.p=f.halo_target+glm::vec2(-.75f*f.facing,.17f+.29f*(n%3));f.v={};f.protection=3;
        for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
          auto& b=s.fighters[j];if(!active(b))continue;
          b.p=f.halo_target;b.stun=6;b.v=b.launch={};
          if(t==64)hit(s,i,j,{12,12,15,43},f.facing,Action::Signature);
          else if(t==13 || (t>=17 && t<=56 && !((t-17)%3)))
            hit(s,i,j,{t==13 || n%4==2 || n==13?2.f:3.f,0,0,0},f.facing,Action::Signature);
        }
      }
    }
    if(f.action==Action::Heavy || f.action==Action::Tilt || f.action==Action::Jab || f.action==Action::Air)
      if(t>=f.move.start && t<f.move.start+f.move.active)for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.shield)continue;
        b.stun=6;b.v=b.launch={};b.p=f.p+glm::vec2(.7f*f.facing,.05f);
      }
  }
  if(p.id=="f15"){
    auto& pair=f.duo;int t=f.frame;
    if(pair.stagger>0)--pair.stagger;
    if(!pair.history){pair.prior=pair.lag=f.p;pair.history=true;}
    pair.lag=pair.prior;pair.prior=f.p;
    if(f.action==Action::Throw && f.caught>=0 && (f.variant==0 || f.variant==2) && t==f.move.start-4){
      if(s.on("percent"))s.fighters[f.caught].percent+=3;
      ++f.hits;f.dealt+=3;cue(s,"hit_light");
    }
    if(f.action==Action::Special && !f.variant && (t==13 || (t==15 && !pair.lost && !pair.stagger))){
      Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=96;o.radius=.38f;
      o.p=f.p+glm::vec2((t==13?.97f:.42f)*f.facing,.16f);o.v.x=6.6f*f.facing;o.impact={3.5f,3,4,35};
      s.objects.push_back(o);
    }
    if(f.action==Action::Special && f.variant==1 && t>=9 && t<29){
      if(in.x)f.v.x=in.x*4.8f;
      if(in.special && !pair.lost)f.v.y=2.13f,f.grounded=false;
    }
    if(f.action==Action::Signature){
      if(t>=20 && t<=90)f.halo_target.x+=in.x*.085f;
      float x=f.halo_target.x;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto& b=s.fighters[j];float dx=std::abs(b.p.x-x),dy=b.p.y-f.halo_target.y;
        float d=0;
        if(t==23 && dx<1.51f && std::abs(dy)<2.56f)d=13;
        if((t==39 || t==58 || t==77) && dx<=1.88f && dy>-.81f && dy<2.56f)d=dx<.71f?11:dx<1.22f?9:7;
        if(t==48 && std::abs(b.p.x-x-2.2f*f.facing)<.76f && std::abs(dy)<1.34f)d=16;
        if(t==67 && std::abs(b.p.x-x+2.2f*f.facing)<.91f && std::abs(dy-.82f)<1.2f)d=5;
        if(d)hit(s,i,j,{d,6,9,65},b.p.x>x?1:-1,Action::Signature);
      }
    }
    if((f.action==Action::Special && (f.variant==1 || f.variant==3) || (f.action==Action::Tilt && f.variant==1)) &&
       t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=8;b.v=b.launch={};b.grounded=false;
        if(f.action!=Action::Special || f.variant!=3){
          bool rear=f.action==Action::Special && (b.p.x-f.p.x)*f.facing<-.99f;
          b.p=f.p+glm::vec2((rear?-1.17f:.66f)*f.facing,.12f);
        }
      }
    }
  }
  if(p.id=="f14"){
    int t=f.frame;
    if(f.action==Action::Throw && f.caught>=0){
      bool spin=f.variant==2 && t>=4 && t<=20 && !(t%2);
      if(spin || (f.variant==3 && t==16)){
        float n=!spin?10.f:t==20?4.f:t==18?2.f:.5f;
        if(s.on("percent"))s.fighters[f.caught].percent+=n;
        ++f.hits;f.dealt+=n;cue(s,"hit_light");
      }
    }
    if(f.action==Action::Air && f.variant==4 && t==10)f.v.y=-10;
    if(f.action==Action::Signature && t<40){
      f.halo_target.x=std::clamp(f.halo_target.x+in.x*.138f,f.p.x-6.f,f.p.x+6.f);
      f.halo_target.y=std::clamp(f.halo_target.y+in.y*.108f,f.p.y+.45f,f.p.y+4.6f);
      f.facing=f.halo_target.x>=f.p.x?1:-1;
    }
    if(f.action==Action::Special){
      if(!f.variant && t==32 && in.special && f.charge<6){
        f.frame=15;f.touched=0;++f.charge;f.move.reach=2.13f-f.charge*.15f;
      }
      if(f.variant==1 && f.caught>=0){
        if(t<27)f.v.x=in.x*5.3f;
        if(t==26)f.v.y=-10.1f;
        if(t>=36 && (f.grounded || t>=43)){
          int target=f.caught;release_grab(s,i);
          float amount=18+5.4f*std::min(1.f,std::abs(f.p.x-f.halo_target.x)/1.25f);
          hit(s,i,target,{amount,9,12,61},f.facing,Action::Throw);
          for(int j=0;j<int(s.fighters.size());++j)if(j!=target && enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.83f)
            hit(s,i,j,{15,8,10,76},s.fighters[j].p.x<f.p.x?-1:1,Action::Special);
          f.option=2;
        }
      }
      if(f.variant==3 && t==27)f.v.y=-13.4f;
    }
    bool air=f.action==Action::Air && !f.variant && t<=18;
    bool tilt=f.action==Action::Tilt && f.variant==2 && t<=14;
    bool spin=f.action==Action::Special && f.variant==2 && t<=(f.started_air?43:31);
    bool crush=f.action==Action::Special && f.variant==3 && t<=27;
    if(air || tilt || spin || crush)for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
      auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
      b.stun=9;b.v=b.launch={};b.grounded=false;
      b.p=f.p+glm::vec2(f.facing*.68f,crush?-.46f:.11f);
    }
  }
  if(p.id=="f13"){
    int t=f.frame;
    if(f.action==Action::Heavy && !f.variant && t<=14 && in.y)f.slope=in.y;
    if(f.action==Action::Throw && f.caught>=0 && t==f.move.start-4){
      float n=f.variant==3?1:2;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      ++f.hits;f.dealt+=n;cue(s,"hit_light");
    }
    if(f.action==Action::Special && f.variant==2 && t>=32){
      if(in.y<0)f.option=1;
      if(in.y>0)f.option=0;
      if(!f.grounded && t==53)f.frame=42;
      if(f.grounded)clear_move(f);
    }
    bool air=f.action==Action::Air && f.variant>=3;
    bool chain=f.action==Action::Dash?t<=14:f.action==Action::Heavy && f.variant==2?t<=35:
      air?t<=(f.variant==3?16:22):f.action==Action::Special && (f.variant==2?t<=25:!f.variant && t<=28);
    if(chain)for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
      auto& b=s.fighters[j];if(!active(b) || b.shield || b.stand || b.held_by>=0)continue;
      b.stun=9;b.v=b.launch={};b.grounded=false;
      b.p=f.p+glm::vec2(f.facing*.74f,air && f.variant==4?-.34f:.13f);
    }
  }
  if(p.id=="f11"){
    int t=f.frame;
    if(f.action==Action::Jab){
      if(f.variant==2 && t<4 && in.attack && t>1)f.option=1;
      if(f.variant==2 && t==13 && f.option){
        begin(f,Action::Jab,{4,16,24,1.27f,{.6f,0,0,0}},3);f.chain=f.jab=0;
      }
      if(f.variant==3 && t==23){
        if(in.attack){f.frame=0;f.touched=0;}
        else begin(f,Action::Jab,{4,4,24,1.24f,{3,6,8,38}},4);
      }
    }
    if(f.action==Action::Throw && f.caught>=0 && f.variant!=3 && t==f.move.start-4){
      float n=f.variant==2?4:3.5f;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      ++f.hits;f.dealt+=n;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(!f.variant && t>2 && t<21 && in.x==-f.facing && !f.reverse){f.reverse=true;f.facing=in.x;}
      if(f.variant==2 && f.caught>=0 && t==18){
        int j=f.caught;release_grab(s,i);
        hit(s,i,j,{13,8,11,54},f.facing,Action::Throw);f.recovered=false;f.option=1;f.v={-3.1f*f.facing,7.5f};
      }
    }
    bool sustain=(f.action==Action::Air && !f.variant && t<=13) || (f.action==Action::Heavy && f.variant==1 && t<=24) ||
      (f.action==Action::Jab && f.variant>=2) || (f.action==Action::Signature && t<=50);
    if(sustain)for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
      auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
      b.stun=9;b.v=b.launch={};b.grounded=false;
      b.p=f.p+glm::vec2(f.facing*(f.action==Action::Signature?1.12f:.73f),f.action==Action::Heavy?.58f:.07f);
    }
  }
  if(p.id=="f10"){
    int t=f.frame;
    if(f.action==Action::Throw && f.variant==3 && f.caught>=0 && t>=8 && t<=20 && t%4==0){
      float n=t==20?1.5f:.5f;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      ++f.hits;f.dealt+=n;cue(s,"hit_light");
    }
    if(f.action==Action::Heavy && f.variant && f.charge && f.charge%12==1 && t==16){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto gap=glm::abs(s.fighters[j].p-f.p);
        if(gap.x<1.08f && gap.y<.94f)hit(s,i,j,{1,0,0,0},f.facing,Action::Heavy);
      }
    }
    auto cast=[&](int type,glm::vec2 at,glm::vec2 v,int life){
      Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;
      o.pressure=float(type);o.p=at;o.v=v;o.life=life;s.objects.push_back(o);
    };
    if(f.action==Action::Special){
      if(!f.variant && t==1)cast(1,f.p+glm::vec2(.88f*f.facing,.88f),{},81);
      if(f.variant==1 && t==10)cast(2,f.p+glm::vec2(.52f*f.facing,.72f),{9.f*f.facing,f.started_air?-5.f:0.f},54);
      if(f.variant==2 && t==9)cast(3,f.p+glm::vec2(0,1.32f),{0,7.8f},93);
      if(f.variant==2 && !f.option && t>=12){
        for(const auto& o:s.objects)if(o.owner==i && o.kind==Object::Kind::Wave && o.pressure==3 && o.life>0){
          f.frame=12;f.v={};break;
        }
      }
      if(f.variant==3 && t==26 && in.special && f.charge<12){++f.charge;f.frame=16;}
    }
    if(f.action==Action::Signature && t>=8 && t<=68 && (t-8)%12==0){
      constexpr float spread[]={1.17f,-1.26f,2.14f,.04f,-2.08f,1.43f};
      float x=spread[(t-8)/12]*f.facing+in.x*1.32f;
      cast(4,f.p+glm::vec2(x-.91f*f.facing,4.46f),{4.2f*f.facing,-17.5f},25);
    }
    if((f.action==Action::Dash || (f.action==Action::Air && (f.variant==1 || f.variant==3))) && t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;b.p=f.p+glm::vec2(f.facing*.66f,.12f);
      }
    }
  }
  if(p.id=="f08"){
    int t=f.frame;
    if(f.action==Action::Jab && t==17 && in.attack){f.frame=0;f.touched=0;}
    if(f.action==Action::Throw && f.caught>=0 && ((!f.variant && t>=4 && t<=16 && !(t%4)) || (f.variant==2 && t==15))){
      float n=f.variant?3:2;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      ++f.hits;f.dealt+=n;cue(s,"hit_light");
    }
    if(f.action==Action::Special && f.variant==2){
      if(t<6 && (in.x || in.y)){f.slope=in.x;f.option=in.y;}
      if(t>7 && t<18 && (in.x || in.y) && (in.x!=f.slope || in.y!=f.option))
        f.power=5+3*in.x+in.y;
      if(t==6 || (t==18 && f.power)){
        int x=t==6?f.slope:(f.power-1)/3-1,y=t==6?f.option:(f.power-1)%3-1;
        f.v=glm::normalize(glm::vec2(x,y))*17.f;f.grounded=false;f.coyote=0;f.recovered=true;
        if(x)f.facing=x;
      }
      if(t>=12 && t<18)f.v={};
      if(t==24)f.v*=.24f;
    }
    bool final=f.action==Action::Signature;
    if(final && t>=20 && t<=68){
      if(t==20)f.v.x=f.facing*11.f;
      if(f.power && t>=24){
        f.v.x=t==68?0.f:((t-24)%8<4?-1.f:1.f)*13.f*f.facing;
        f.v.y=t==68?0.f:((t-24)%16<8?1.f:-1.f)*3.5f;
      }
    }
    bool air=f.action==Action::Air && f.variant<=2;
    if((air || (f.action==Action::Heavy && f.variant==2) || final) && t>=f.move.start && t<f.move.start+f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(air && f.variant==2?-.61f:.61f),.05f);
      }
    }
  }
  if(p.id=="f07"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==2 && f.frame==23){
      if(in.attack){f.frame=0;f.touched=0;}
      else begin(f,Action::Jab,{4,4,24,1.24f,{2,6,8,38}},3);
    }
    if(f.action==Action::Throw && f.slope>=0 && f.slope<int(s.fighters.size())){
      bool elbow=!f.variant && f.frame==8;
      bool shot=f.variant==3?(f.frame>=8 && f.frame<=20 && f.frame%4==0):
        (f.variant==1 || f.variant==2) && age>=4 && age<=12 && age%4==0;
      auto& b=s.fighters[f.slope];
      if((elbow || shot) && active(b) && !b.stand && !b.protection && (f.caught==f.slope || (b.attacker==i && b.stun))){
        if(s.on("percent"))b.percent+=elbow?4:2;
        ++f.hits;f.dealt+=elbow?4:2;cue(s,"hit_light");
      }
    }
    bool fire=f.action==Action::Special && f.variant==2;
    if(f.action==Action::Special && !f.variant && f.frame==17 && in.special)f.frame=1;
    if(fire && f.frame<25){
      f.v={};
      if(f.frame>3 && (in.x || in.y)){f.slope=in.x;f.option=in.y;}
    }
    if(fire && f.frame==25){
      auto aim=glm::vec2(f.slope,f.option);
      if(!f.slope && !f.option)aim={0,1};
      if(f.slope)f.facing=f.slope;
      f.v=glm::normalize(aim)*14.5f;f.recovered=true;f.grounded=false;f.coyote=0;
    }
    bool air=f.action==Action::Air && (f.variant==1 || f.variant>=3);
    bool rapid=f.action==Action::Jab && f.variant>=2;
    if((air || (fire && f.frame<=25) || rapid || f.action==Action::Signature) && age<f.move.active && (age>=0 || rapid)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(air && f.variant>=3?.38f:rapid?.67f:.81f),air && f.variant==4?-.23f:.06f);
      }
    }
  }
  if(p.starfloat){
    int age=f.frame-f.move.start;
    if(f.action==Action::Taunt)f.stored_light=0;
    if(f.action==Action::Jab && f.variant==2 && f.frame==23){
      if(in.attack){f.frame=0;f.touched=0;}
      else begin(f,Action::Jab,{4,4,24,1.24f,{3,6,8,38}},3);
    }
    if(f.action==Action::Throw && f.caught>=0 && f.variant==3 && f.frame>=3 && f.frame<=21 && f.frame%2){
      if(s.on("percent"))s.fighters[f.caught].percent+=1;
      f.dealt+=1;cue(s,"hit_light");
    }
    if(f.action==Action::Throw && f.variant==2){
      if(f.frame==5){f.grounded=false;f.coyote=0;f.v.y=8;}
      if(f.frame==15)f.v.y=-11.f;
    }
    if(f.action==Action::Special && f.variant==2 && f.frame==25)f.v.y=-14.f;
    if(f.action==Action::Special && !f.variant && f.caught>=0){
      if(in.attack || in.x)f.option=2;
      if(f.frame==20){
        int target=f.caught;auto& b=s.fighters[target];
        release_grab(s,i);b.p=f.p+glm::vec2(.65f*f.facing,.17f);
        if(f.option!=2 && s.profiles[b.profile].mario)f.stored_light=b.profile+1;
        hit(s,i,target,{f.option==2?6.f:10.f,7,9,f.option==2?22.f:51.f},f.facing,Action::Throw);
      }
    }
    bool air=f.action==Action::Air && (f.variant==1 || f.variant==4);
    bool cutter=f.action==Action::Special && f.variant==2;
    bool rapid=f.action==Action::Jab && f.variant>=2;
    if((air || cutter || rapid || f.action==Action::Signature) && age<f.move.active && (age>=0 || rapid)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield || b.held_by>=0)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(air && f.variant==4?.38f:rapid?.67f:.81f),air && f.variant==4?-.23f:.06f);
      }
    }
  }
  if(p.id=="f04"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Throw && f.variant==2 && f.frame==15 && f.caught>=0){
      if(s.on("percent"))s.fighters[f.caught].percent+=5;
      f.dealt+=5;cue(s,"hit_light");
    }
    if(f.action==Action::Special && !f.variant && age<0){
      if(f.frame==1 && f.stored_light){f.charge=f.stored_light;f.stored_light=0;}
      if(in.shield){f.stored_light=f.charge;clear_move(f);return;}
    }
    if(f.action==Action::Grab && f.caught<0)f.move.reach=std::clamp(1.17f+.25f*age,1.17f,3.12f);
    const bool spin=f.action==Action::Special && f.variant==2;
    if(age>0 && age<f.move.active && (spin || f.action==Action::Signature || f.action==Action::Heavy && f.variant==1 || f.action==Action::Air && (f.variant==1 || !f.variant || f.variant==3))){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.shield || b.stand || b.held_by>=0)continue;
        b.v=b.launch={};b.stun=9;b.grounded=false;
        if(f.action!=Action::Signature)b.p=f.p+glm::vec2(f.facing*(spin?.53f:.68f),spin?.44f:f.action==Action::Heavy || f.variant==3?.8f:.05f);
        else b.p.y=f.p.y+(f.power&(1<<(8+j))?1.12f:.12f);
      }
    }
  }
  if(p.kong){
    int age=f.frame-f.move.start;
    if(f.action==Action::Special && !f.variant && age<0){
      if(f.frame==1 && f.stored_light){f.charge=f.stored_light;f.stored_light=0;}
      if(in.shield){f.stored_light=f.charge;clear_move(f);return;}
    }
    const bool spin=f.action==Action::Special && f.variant==2;
    const bool pound=f.action==Action::Special && f.variant==3 && f.started_air;
    if(age>0 && (spin || pound || f.action==Action::Signature) && age<f.move.active){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.shield || b.stand || b.held_by>=0)continue;
        b.v=b.launch={};b.stun=8;b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(spin?.87f:1.f),pound?-.16f:.12f);
      }
    }
  }
  if(p.mario){
    int age=f.frame-f.move.start;
    if(f.action==Action::Throw && f.variant==1 && f.caught>=0 && age>=-11 && age<0){
      for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j]) && !(f.power&(1<<j)) && glm::length(s.fighters[j].p-f.p)<1.44f)
        if(hit(s,i,j,{8,6,9,48},s.fighters[j].p.x>f.p.x?1:-1,Action::Throw))f.power|=1<<j;
    }
    if(f.action==Action::Tilt && !f.variant && age<0 && in.y)f.slope=in.y;
    if(f.action==Action::Special && f.variant==3 && f.frame<15){
      if(f.frame==1 && f.stored_light){f.charge=f.stored_light;f.stored_light=0;}
      if(in.shield){f.stored_light=f.charge;clear_move(f);return;}
      if(f.frame>1 && in.y)f.slope=in.y;
    }
    bool rise=f.action==Action::Special && f.variant==2 && age>0 && age<=12;
    bool tornado=f.action==Action::Air && f.variant==4 && age>0 && age<=15;
    if(rise || tornado || f.action==Action::Signature && age>0 && age<=42){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.stand || b.shield)continue;
        b.v=b.launch={};b.stun=8;b.grounded=false;
        float dx=rise?.51f:tornado?.46f:std::max((b.p.x-f.p.x)*f.facing,std::min(5.69f,.85f+.116f*age));
        b.p=f.p+glm::vec2(f.facing*dx,rise?.49f:tornado?-.18f:.1f+.33f*std::sin(age*.33f));
      }
    }
  }
  if(p.id=="f78"){
    int age=f.frame-f.move.start;
    auto& z=f.sky;
    if(f.action==Action::Throw && f.variant!=3 && age==-3 && f.caught>=0){
      float n=(f.variant==2?4:3)*(z.wing?1.3f:1.f);
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Tilt && !f.variant && age<0 && in.y)f.slope=in.y;
    if(f.action==Action::Air && f.variant==4)f.v.y=age>=0?-13.2f:1.9f;
    if(f.action==Action::Air && f.variant==1 && age>=0 && age<=5 && !z.wall && !f.power && f.p.y<-.25f){
      float edge=f.facing>0?a.ground.front().left:a.ground.back().right;
      if((edge-f.p.x)*f.facing>.43f && (edge-f.p.x)*f.facing<2.75f){
        z.wall=38;f.power=1;f.v=f.launch={};
      }
    }
    if(z.wall){
      if(f.action!=Action::Air || f.stun)z.wall=0;
      else if(in.jump){z.wall=0;clear_move(f);f.v={-3.f*f.facing,9.84f};f.buffer=0;}
      else{--z.wall;f.v=f.launch={};f.frame=f.move.start;}
    }
    if(f.action==Action::Special && f.variant==2 && age>=0 && age<(z.octa?25:14))f.v=z.axis*(z.octa?10.6f:14.8f);
    if(f.action==Action::Signature && age>0 && age<=69 || f.action==Action::Special && f.variant==2 && z.octa && age>0 && age<=21){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+(f.action==Action::Signature?glm::vec2(f.facing*1.41f,.37f):z.axis*.89f);
      }
    }
  }
  if(p.id=="f77"){
    auto& w=f.bench;int age=f.frame-f.move.start;
    if(f.action==Action::Throw && f.variant!=1 && age==-3 && f.caught>=0){
      int n=f.variant==3?(w.stock[3]?7:0):3;
      if(n){if(n==7)--w.stock[3];if(s.on("percent"))s.fighters[f.caught].percent+=n;f.dealt+=n;++f.hits;cue(s,"hit_light");}
      f.power=n;
    }
    bool swing=f.action==Action::Jab || f.action==Action::Air || f.action==Action::Dash || f.action==Action::Tilt || f.action==Action::Heavy;
    if(swing && age==0 && w.action_tool>=0 && w.used>=0){
      int& n=w.durability[w.action_tool];n=std::max(0,n-(f.action==Action::Heavy?2:1));
    }
    if((f.action==Action::Jab || f.action==Action::Tilt && f.variant<2) && in.attack && age>=0){
      if(in.x)f.v.x=2.7f*in.x;
      if(f.frame>=f.move.total-2){
        f.frame=0;f.touched=0;w.used=w.durability[w.action_tool]>0?w.level:-1;
      }
    }
    if(f.action==Action::Air && f.variant==4){
      if(!age && w.stock[3]){
        --w.stock[3];w.weight=f.p;w.anvil=110;w.cancelled=w.rebound=false;w.fall_hits=0;w.drop=-10.2f;
      }
      if(w.anvil && age>0 && fresh(in.jump,f.prev.jump)){
        w.cancelled=true;clear_move(f);f.v.y=7.6f;f.buffer=0;
      }
      if(w.anvil && !w.cancelled)f.v.y=w.drop;
    }
    if(f.action==Action::Special){
      if(!f.variant && !f.option && in.jump){
        f.option=2;f.frame=0;f.move.start=6;f.move.total=19;f.v.y=9.4f;f.grounded=false;f.buffer=0;
      }else if(!f.variant && f.option!=1 && f.frame>=f.move.total-2 && in.special){
        f.frame=0;if(f.option==2 && in.x)f.v.x=in.x*4.6f;
      }
      if(f.variant==1 && w.riding && age>0){
        if(in.jump){w.riding=false;clear_move(f);f.grounded=false;f.v.y=8.72f;f.buffer=0;}
        else f.v.x=w.cart_dir*(w.powered?12.48f:9.4f)*std::max(.5f,1.f-age*.008f);
      }
      if(f.variant==2 && age>0 && age<60){
        f.v.x=f.facing*(in.y<0?10.76f:7.47f);
        f.v.y=age<12?10.33f:age<23?4.74f:in.y>0?.68f:in.y<0?-6.3f:-1.44f;
      }
    }
    if(f.action==Action::Signature && age>0 && age<=64){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=10;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(1.68f*f.facing,.14f);
      }
    }
  }
  if(p.id=="f76"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant<2 && f.frame==10 && in.attack){
      int next=f.variant+1;
      begin(f,Action::Jab,{4,4,22,1.64f,{next==1?2.f:5.5f,0,0,0}},next);
      f.jab=(next+1)%3;f.chain=35;
    }
    if(f.action==Action::Jab && f.variant==2 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{3,21,24,1.87f,{.5f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==24){
      if(in.attack)f.frame=0;else begin(f,Action::Jab,{4,4,21,1.94f,{5,6,8,45}},4);
    }
    if(f.action==Action::Throw && f.caught>=0 && f.variant!=1 && age==-3){
      float n=f.variant==2?2:f.variant==3?4:5;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Air && f.variant==4 && age>=0)f.v.y=-10.2f;
    if(f.action==Action::Special && f.variant==2){
      if(!f.started_air && age>0 && age<14)f.v={in.x*4.28f,11.6f};
      if(f.started_air && age>=0 && age<12 && !f.power && s.on("ledge") && f.regrabs<(s.on("ledge_regrab")?3:1)){
        for(const auto& edge:s.arenas[s.arena].ground){
          float x=f.facing>0?edge.left:edge.right,y=floor_at(edge,x);
          float dx=(x-f.p.x)*f.facing,dy=y-f.p.y;
          if(dx<=0 || dx>4.12f || dy<-.54f || dy>4.32f)continue;
          if(std::any_of(s.fighters.begin(),s.fighters.end(),[&](const Fighter& k){return k.hang==-f.facing && std::abs(k.p.x-x)<.6f;}))continue;
          f.power=1;f.slope=age;f.halo_target={x,y};break;
        }
      }
      if(f.started_air && f.power){
        int step=age-f.slope;
        auto goal=f.halo_target-glm::vec2(0,p.height*.61f);
        f.v=f.launch={};f.grounded=false;
        if(step>3)f.p=glm::mix(f.p,goal,1.f/std::max(1,15-step));
        if(step>=14){f.p=goal;f.hang=-f.facing;f.protection=f.regrabs++?0:20;clear_move(f);cue(s,"ledge");}
      }
    }
    if(f.action==Action::Signature && f.power && age>0 && age<=76){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=8;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*1.42f,.22f+.57f*std::sin(age*.041f));
      }
    }
  }
  if(p.id=="f75"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==2 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{3,21,24,1.93f,{.4f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==24){
      if(in.attack)f.frame=0;else begin(f,Action::Jab,{4,3,21,1.86f,{3.5f,6,8,36}},4);
    }
    if(f.action==Action::Throw && f.caught>=0){
      if(f.variant!=1 && age==-3){
        float n=f.variant==2?6:3;
        if(s.on("percent"))s.fighters[f.caught].percent+=n;
        f.dealt+=n;++f.hits;cue(s,"hit_light");
      }
      if(f.variant==1 && f.frame>=8 && age<0){
        for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j]) && !(f.touched&(1<<j)) &&
            glm::length(s.fighters[j].p-s.fighters[f.caught].p)<1.55f && hit(s,i,j,{5,6,7,46},f.facing,Action::Heavy))f.touched|=1<<j;
      }
    }
    if(f.action==Action::Special && f.variant==2){
      if(f.started_air && age>=0 && age<9 && !f.power && !f.option && s.on("ledge") && f.regrabs<(s.on("ledge_regrab")?3:1)){
        for(const auto& edge:s.arenas[s.arena].ground){
          float x=f.facing>0?edge.left:edge.right,y=floor_at(edge,x);
          float dx=(x-f.p.x)*f.facing,dy=y-f.p.y;
          if(dx>0 && dx<4.26f && dy>-.55f && dy<4.35f){
            if(std::any_of(s.fighters.begin(),s.fighters.end(),[&](const Fighter& k){return k.hang==-f.facing && std::abs(k.p.x-x)<.6f;}))continue;
            f.option=1;f.slope=age;f.halo_target={x,y};break;
          }
        }
      }
      if(f.option==1 && !f.power){
        int step=age-f.slope;
        auto goal=f.halo_target-glm::vec2(0,p.height*.61f);
        f.v=f.launch={};f.grounded=false;
        if(step>3)f.p=glm::mix(f.p,goal,1.f/std::max(1,15-step));
        if(step>=14){
          f.p=goal;f.hang=-f.facing;f.protection=f.regrabs++?0:20;clear_move(f);cue(s,"ledge");
        }
      }
      if(f.power && age>0 && age<=21){
        auto& b=s.fighters[f.power-1];b.stun=8;b.v=b.launch={};b.grounded=false;
        float u=std::clamp(age/21.f,0.f,1.f);
        f.grounded=false;f.v={0,3.5f};
        b.p=f.p+glm::mix(f.halo_target,glm::vec2(.42f*f.facing,-.68f),u);
      }
      if(f.power && age>21 && age<35){f.v.y=8.39f;f.grounded=false;}
      if(f.power && age==35)clear_move(f);
    }
    if(f.action==Action::Signature && f.power && age>0 && age<=66){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*1.37f,.23f+.69f*std::sin(age*.047f));
      }
    }
  }
  if(p.id=="f74"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Throw && f.caught>=0 && f.variant==2 && age==-3){
      if(s.on("percent"))s.fighters[f.caught].percent+=5;
      f.dealt+=5;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(f.frame==5)f.strong_input=in.attack || in.special;
      if(f.command==6){
        if(f.frame>=4 && age<12 && !f.power){
          float travel=11.5f;
          for(const auto& target:s.fighters)if(enemy(f,target) && !target.protection && std::abs(target.p.y-f.p.y)<1.18f){
            float ahead=(target.p.x-f.p.x)*f.facing;
            if(ahead>=0)travel=std::min(travel,std::max(0.f,(ahead-.87f)/dt));
          }
          f.v.x=f.facing*travel;
        }
        if(f.power)f.v.x=0;
      }
      if(f.variant==1){
        bool flip=f.command==2 || f.command==8;
        if(f.command==1 && age>=-2 && age<3)f.protection=2;
        if(flip && age==-4){f.grounded=false;f.coyote=0;f.v.y=4.22f;}
        if(age>=-2 && age<(flip?11:13))f.v.x=f.facing*(flip?3.34f:f.strong_input?8.7f:6.6f);
      }
      if(f.variant==2){
        if(f.command==4 && age<10)f.protection=2;
        if(age>0 && age<=17)f.v={in.x*3.2f,(f.strong_input?8.97f:7.54f)+(f.command==4?1.2f:0)};
      }
      if(f.variant==3){
        if(f.command==3 && age<6)f.protection=2;
        if(age>0 && age<14)f.v={f.facing*1.84f,5.4f};
        if(age>=14 && age<28 && !f.grounded)f.v={f.facing*1.47f,-8.74f};
      }
    }
    if(f.action==Action::Special && f.option && age>0 && (f.variant==2 && age<=16 || f.variant==3 && age<=17)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.option&(1<<j)){
        auto& b=s.fighters[j];if(b.attacker!=i)continue;
        b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*.82f,.07f);
      }
    }
    if(f.power && age>0 && (f.action==Action::Signature && age<=76 || f.action==Action::Special && f.command==6 && age<=19)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*1.17f,.16f+(f.action==Action::Signature?.88f*std::abs(std::sin(age*.083f)):0));
      }
    }
  }
  if(p.id=="f73"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Jab){
      if(f.variant==2 && f.frame==11 && in.attack)begin(f,Action::Jab,{3,21,24,1.78f,{.4f,0,0,0}},3);
      if(f.variant==3 && f.frame==24){
        if(in.attack)f.frame=0;else begin(f,Action::Jab,{4,3,21,1.83f,{1.6f,5,7,46}},4);
      }
    }
    if(f.action==Action::Throw && f.caught>=0){
      if((!f.variant || f.variant==2) && age==-3){
        if(s.on("percent"))s.fighters[f.caught].percent+=5.4f;
        f.dealt+=5.4f;++f.hits;cue(s,"hit_light");
      }
      if(f.variant==1 && f.frame>=8 && age<0){
        for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j]) && !(f.touched&(1<<j)) &&
             glm::length(s.fighters[j].p-s.fighters[f.caught].p)<1.56f && hit(s,i,j,{8,6,8,44},f.facing,Action::Heavy))f.touched|=1<<j;
      }
    }
    if(f.action==Action::Air && f.variant==4 && age>=0)f.v.y=-9.6f;
    if(f.action==Action::Special && age>0){
      if(!f.variant && f.option==1){
        f.v.x=in.x*p.run*.69f;
        if(in.jump && !f.prev.jump && (f.grounded || f.air_jumps>0)){
          if(!f.grounded)--f.air_jumps;f.grounded=false;f.v.y=8.2f;
        }
        if(in.shield || !in.special || f.power>=20){f.option=2;f.move.total=f.frame+12;}
        else if(age%6==0){backpack_drop(s,i,2,++f.power);cue(s,"launch");}
      }
      if(f.variant==1 && f.wing_ticks)f.v={11.6f*f.facing,0};
      if(f.variant==2 && age<=13){f.v={in.x*3.8f,10.f+.09f*f.charge};if(age==13)f.move.total=f.frame+5;}
    }
    if(f.action==Action::Signature && f.power && age>0 && age<=65){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*1.45f,.16f+.79f*std::sin(age*.0483f));
      }
    }
  }
  if(p.id=="f72"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Special && age>0){
      if(f.variant==2 && f.power>=0 && age<16+12*f.power){
        f.v={in.x*3.92f,6.4f+2.14f*f.power};
        if(age<=(f.power==2?25:15))for(int j=0;j<int(s.fighters.size());++j)if(f.option&(1<<j)){
          auto& target=s.fighters[j];
          if(target.stun && target.attacker==i){
            target.grounded=false;target.v=target.launch={};target.p.y=f.p.y;
          }
        }
      }
      if(f.variant==3 && f.spell==12 && age==20)f.banished=true;
      if(f.variant==3 && f.spell==19){
        if(age<16)f.v.y=14;
        if(age==17){f.p={0,6};f.v={0,-6};f.grounded=false;}
      }
    }
    if(f.action==Action::Signature && f.power && age>0 && age<=61){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];b.stun=9;b.v=b.launch={};b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*1.29f,.12f+.61f*std::sin(age*.0515f));
      }
    }
  }
  if(p.id=="f71"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Special){
      if(!f.variant){
        if(age<0){
          if(!f.started_air && in.jump){f.option=1;f.grounded=false;f.v.y=9.5f;f.coyote=0;f.buffer=0;}
          if(f.started_air && in.y>0)f.option=2;
          if(f.started_air && in.y<0)f.option=3;
        }
        if(age>4 && age<32 && in.x && !f.slope){
          f.slope=f.frame;f.protection=8;f.v.x=in.x*9.f;
        }
        if(age>=16 && age<36 && (in.special || in.attack) && !f.option && age%16==0)f.frame=f.move.start;
      }
      if(f.variant==2 && age>=0){
        if(f.levin && age<35)f.v={in.x*4.19f,age<24?10.08f:5.4f};
        if(!f.levin && f.started_air && age<15 && !f.power){
          for(auto& edge:s.arenas[s.arena].ground){
            float x=f.facing>0?edge.left:edge.right,y=floor_at(edge,x);
            float dx=(x-f.p.x)*f.facing,dy=y-f.p.y;
            if(dx>0 && dx<3.46f && dy>-.57f && dy<3.84f){
              f.halo_target={dx,dy};f.power=2;
              f.p={x-.21f*f.facing,y-p.height*.61f};f.hang=-f.facing;f.v={};clear_move(f);break;
            }
          }
        }
      }
      if(f.variant==3 && f.frame==37 && in.special && !f.option && !f.spirit_ticks && f.charge<58){
        ++f.charge;--f.frame;
      }
    }
    if(f.action==Action::Signature && f.power && age>=0 && age<=92){
      auto& victim=s.fighters[f.power-1];
      victim.p=f.p+glm::vec2(1.39f*f.facing,.21f+.52f*std::abs(std::sin(age*.134f)));
      victim.stun=9;victim.v=victim.launch={};victim.grounded=false;
    }
  }
  if(p.id=="f70"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==3 && f.frame==18 && in.attack)f.frame=2;
    if(f.action==Action::Jab && f.variant==2 && f.frame==11 && in.attack){
      begin(f,Action::Jab,{3,17,24,1.55f,{.6f,0,0,0}},3);
    }
    if(f.action==Action::Throw && f.caught>=0 && ((!f.variant && age==-5) || (f.variant==3 && (age==-16 || age==-8)))){
      float n=f.variant?2.5f:3;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Special && age>=0){
      if(!f.variant && !f.slope && age>0){
        if(!f.grounded)f.v.y=std::max(-1.8f,f.v.y);
        if(in.x || !in.special || age>=300 || !f.power){
          for(auto& o:s.objects)if(o.owner==i && o.kind==Object::Kind::Wave && o.pressure==1 && !o.pulse_tick){
            if(in.x){
              f.facing=in.x;o.pulse_tick=1;o.age=0;o.v={in.x*9.6f,1.28f};o.life=87;
              f.option=1;cue(s,"launch");
            }else o.life=0;
          }
          f.slope=f.frame;f.move.total=f.frame+24;
        }
      }
      if(f.variant==2 && age<53){
        if(age>12 && in.shield){f.move.total=f.frame+4;f.v.y=0;f.slope=1;}
        else if(!f.slope)f.v={4.95f*in.x,age<41?6.3f:3.1f};
      }
    }
    if(f.action==Action::Signature && age>=0 && age<=80 && f.power){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];
        b.p=f.p+glm::vec2(f.facing*(b.p.x*f.facing<f.p.x*f.facing+1.46f?.48f:2.58f),.16f+cage_height(age));
        b.stun=8;b.v=b.launch={};b.grounded=false;
      }
    }
  }
  if(p.id=="f69"){
    if(f.revenge_ticks && !--f.revenge_ticks)f.revenge=1;
    if(f.revenge_ticks && f.frame==f.move.total-1 && !f.touched &&
        (f.action==Action::Air || f.action==Action::Tilt || f.action==Action::Heavy || f.action==Action::Dash))
      f.revenge_ticks=std::max(1,f.revenge_ticks-120);
    int age=f.frame-f.move.start;
    if(f.action==Action::Special && age>=0){
      if(f.variant==0 && age<66)f.v.x=2.4f*in.x;
      if(f.variant==1){
        if(age<=10 && f.caught<0 && !f.power){
          f.v.x=7.7f*f.facing;
          for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
            auto dist=s.fighters[j].p-f.p;
            if(dist.x*f.facing<-.16f || dist.x*f.facing>1.44f || std::abs(dist.y)>1.3f)continue;
            if(hit(s,i,j,{},f.facing,Action::Grab)){f.slope=f.frame;f.power=1;f.v.x=0;break;}
          }
        }
        if(f.caught>=0){
          int t=f.frame-f.slope;
          if(t>0 && !f.option && (fresh(in.attack,f.prev.attack) || fresh(in.special,f.prev.special)))f.option=t<29?1:2;
          if(t>=34){
            int victim=f.caught;release_grab(s,i);
            if(!f.option){f.option=3;if(s.on("percent"))f.percent+=4;}
            f.move.total=f.frame+(f.option==3?26:20);
            hit(s,i,victim,{f.option==1?12.f:f.option==2?20.f:4.f,8,12,f.option==1?85.f:f.option==2?27.f:61.f},f.facing,Action::Throw);
          }
        }else if(!f.power && age>10)f.move.total=f.move.start+32;
      }
      if(f.variant==2 && !f.slope){
        if(age<20)f.v={f.facing*.64f,11.9f};
        else if(age<25)f.v={1.f*f.facing,0};
        else f.v={f.facing*7.6f,-14.1f};
      }
    }
    if(f.action==Action::Throw && !f.variant && f.caught>=0 && f.frame<=11 && f.frame%3==2){
      int phase=f.frame/3;
      for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j]) && !(f.touched&(1<<j)) &&
        glm::length(s.fighters[j].p-s.fighters[f.caught].p)<1.19f){
        if(hit(s,i,j,{4.f+phase*2,7,10,40},f.facing,Action::Throw))f.touched|=1<<j;
      }
    }
    if(f.action==Action::Signature && f.power && age>=0 && age<86){
      auto& b=s.fighters[f.power-1];
      float t=std::clamp((age-18.f)/60.f,0.f,1.f);
      b.p=f.p+glm::vec2(f.facing*(age<18?.84f+1.48f*std::sin(age*.17453f):1.06f),.07f+2.57f*std::sin(3.141593f*t));
      b.v=b.launch={};b.stun=8;b.grounded=false;
    }
  }
  if(p.id=="f68"){
    const int age=f.frame-f.move.start;
    if(!age && (f.action==Action::Dash || (f.action==Action::Air && (f.variant==1 || f.variant==2)))){
      Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=57;
      o.pressure=f.action==Action::Dash?3.f:float(f.variant);
      int dir=o.pressure==2?-f.facing:f.facing;
      o.p=f.p+glm::vec2(.55f*dir,.85f);o.v={dir*(o.pressure==3?7.85f:13.7f),o.pressure==3?1.45f:0};
      o.radius=o.pressure==3?.5f:.34f;o.impact={10,5,9,41};s.objects.push_back(o);
    }
    if(f.action==Action::Special && age>=0){
      if(f.variant==1){
        float& cast=f.halo_target.x;
        float speed=f.levin?.34f:.19f;
        if(!f.power && (age>=300 || (age>=2 && (fresh(in.attack,f.prev.attack) || fresh(in.special,f.prev.special)))))f.power=1;
        if(!f.power)cast=std::min(f.levin?6.41f:4.09f,cast+speed);
        else if(f.power==1)cast=std::max(.57f,cast-.32f);
        f.halo_target.y=.53f+.81f*std::sin(std::min(1.f,cast/(f.levin?6.41f:4.09f))*3.14159f);
        glm::vec2 hook=f.p+glm::vec2(cast*f.facing,f.halo_target.y);
        if(f.caught<0 && f.power<2){
          for(int j=0;j<int(s.fighters.size());++j){
            auto& prey=s.fighters[j];
            if(!enemy(f,prey) || glm::length(prey.p+glm::vec2(0,.8f)-hook)>.72f)continue;
            if(prey.shield || (prey.action==Action::Special && prey.variant==3)){f.power=2;f.move.total=f.frame+14;break;}
            if(hit(s,i,j,{},f.facing,Action::Grab)){
              f.option=f.power?2:f.levin?1:0;f.power=1;f.slope=age;break;
            }
          }
          if(!f.grounded && f.caught<0 && f.power<2){
            for(const auto& edge:s.arenas[s.arena].ground){
              float x=f.facing>0?edge.left:edge.right;float y=floor_at(edge,x);
              if(glm::length(hook-glm::vec2(x,y))<.84f && (x-f.p.x)*f.facing>0){
                f.p={x-.21f*f.facing,y-p.height*.61f};f.v={};f.hang=-f.facing;clear_move(f);break;
              }
            }
          }
        }
        if(f.caught>=0 && cast<.69f && age-f.slope>=6){
          int victim=f.caught;release_grab(s,i);f.power=2;f.move.total=f.frame+16;
          float damage=f.option==1?18.7f:f.option==2?16.2f:9.5f;
          hit(s,i,victim,{damage,7,10,in.y>0?82.f:in.y<0?23.f:42.f},in.x?in.x:f.facing,Action::Throw);
        }else if(f.power==1 && f.caught<0 && cast<.69f){f.power=2;f.move.total=f.frame+12;}
      }
      if(f.variant==2 && age<81 && f.power){
        if(age>12 && (in.shield || fresh(in.attack,f.prev.attack))){f.power=0;f.move.total=f.frame+7;f.v.y=0;}
        else f.v={in.x*3.6f,(f.power==2?5.7f:2.85f)*(age<54?1.f:.51f)};
      }
    }
    if(f.action==Action::Signature && age>=0 && age<71){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& target=s.fighters[j];target.p=f.p+glm::vec2(f.facing*1.54f,.12f);
        target.v=target.launch={};target.stun=6;
      }
    }
  }
  if(p.id=="f67"){
    const int age=f.frame-f.move.start;
    if(f.restore[0]){if(!--f.restore[0])f.halo_target.x=0;}
    else f.halo_target.x=std::max(0.f,f.halo_target.x-.005f);
    if(f.ejected){
      bool out=false;
      for(const auto& o:s.objects)if(o.kind==Object::Kind::Wave && o.source_profile==f.profile && o.life>0 &&
          ((o.owner==i && o.pressure==1) || (o.pressure==2 && o.pulse_tick==-2-i)))out=true;
      if(!out)f.ejected=false;
    }
    if(f.action==Action::Heavy && !f.variant && age<0 && in.y)f.option=in.y>0?1:2;
    if(f.action==Action::Throw && !f.variant && !age){
      for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j]) &&
         std::abs(s.fighters[j].p.x-f.p.x)<2.3f && std::abs(s.fighters[j].p.y-f.p.y)<1.5f)
        hit(s,i,j,{7,5,8,40},f.facing);
    }
    if(f.action==Action::Signature && age>=0 && age<64){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& target=s.fighters[j];target.p=f.p+glm::vec2(f.facing*1.53f,.15f);
        target.v=target.launch={};target.stun=6;
      }
      if(age>=7 && age<=15)f.v.x=6*f.facing;
    }
    if(f.action==Action::Special && age>=0){
      if(!f.variant){
        if(in.special && age>=6 && age<=39)f.levin=true;
        if(f.levin && f.caught<0 && !f.power && age>=9 && age<=39){
          for(int j=0;j<int(s.fighters.size());++j){
            auto& prey=s.fighters[j];float dx=(prey.p.x-f.p.x)*f.facing;
            if(!enemy(f,prey) || dx<0 || dx>3.72f || std::abs(prey.p.y-f.p.y)>1.43f)continue;
            prey.p.x-=.115f*f.facing;
            if(dx<=1.35f && hit(s,i,j,{},f.facing,Action::Grab)){
              f.slope=age;
              for(auto& ball:s.objects)if(ball.owner==i && ball.kind==Object::Kind::Wave && ball.pressure==0 && ball.v.x*f.facing<0)ball.life=0;
              break;
            }
          }
        }
        if(f.caught>=0 && age-f.slope>=9){
          int j=f.caught;release_grab(s,i);f.power=1;
          hit(s,i,j,{12,8,12,in.y>0?82.f:38.f},in.x?in.x:f.facing,Action::Throw);
        }
      }
      if(f.variant==2 && age>0 && age<=49){
        f.v={in.x*3.46f,age<32?7.45f:3.66f};
      }
    }
  }
  if(p.relic()){
    const int age=f.frame-f.move.start;
    if(f.action==Action::Throw && f.variant==2 && age==-5 && f.caught>=0){
      if(s.on("percent"))s.fighters[f.caught].percent+=6;
      f.dealt+=6;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Jab){
      if(!f.variant && f.frame==11 && in.attack)begin(f,Action::Jab,{1,30,90,2.2f,{1,3,2,43}},3);
      if(f.variant==3){
        if(!in.attack){if(f.move.active)f.move.total=f.frame+6;f.move.active=0;}
        else {f.option=in.y;f.slope=in.x;f.frame=1+f.frame%30;}
      }
      if(f.variant==2 && age==16 && in.attack)f.frame=f.move.start+4;
    }
    if(f.action==Action::Dash && age>=0 && age<20)f.v.x=1.85f*f.facing;
    if(f.action==Action::Air && f.variant==4 && age==0)f.v.y=-9;
    if(f.action==Action::Tilt && f.variant==2){
      if(age>=0 && age<10)f.v.x=4.6f*f.facing;
      if(age>=0 && age<=12 && in.attack && !f.prev.attack)f.option=1;
      if(age==12 && f.option){f.v={6.f*f.facing,4.2f};f.grounded=false;f.coyote=0;}
    }
    if(f.action==Action::Special && f.variant==2 && age>0 && age<20)f.v.y=9.2f;
    if(f.action==Action::Signature && age>=0 && age<58){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& target=s.fighters[j];target.p=f.p+glm::vec2(f.facing*1.5f,.22f);
        target.v=target.launch={};target.stun=5;
      }
    }
  }
  if(p.id=="f65"){
    const int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{2,13,25,1.79f,{.7f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack)f.frame=2;
    if(f.action==Action::Air && f.variant==4 && !age)f.v.y=-13;
    if(f.action==Action::Throw && f.variant==2 && age==-5 && f.caught>=0){
      if(s.on("percent"))s.fighters[f.caught].percent+=8;
      f.dealt+=8;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Signature){
      if(age>=0 && age<8)f.v.x=11*f.facing;
      if(age>=8)f.v.x=0;
      // Carry the captured fighters to the ship until the last impact.
      if(age>=0 && age<=60)for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& passenger=s.fighters[j];
        if(passenger.attacker!=i || !active(passenger)){f.power&=~(1<<j);continue;}
        passenger.p=f.p+glm::vec2(f.facing*1.39f,.64f);
        passenger.v=passenger.launch={};passenger.grounded=false;
      }
    }
    if(f.action==Action::Special){
      if(!f.variant && age>=0 && age%6==0 && age/6<=f.charge/12){
        Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;o.life=95;
        o.pressure=f.charge/48.f;o.impact={4.5f+1.1682692f*o.pressure,0,0,32};
        o.p=f.p+glm::vec2(.76f*f.facing,1.24f);o.radius=.29f;
        o.v={10.2f*f.facing,-4.f+.045f*age};s.objects.push_back(o);cue(s,"hit_light");
      }
      if(f.variant==1 && age>=0 && !f.levin){
        f.v.x=f.facing*(f.caught<0?11.f:7.8f);
        if(f.caught>=0){
          auto& b=s.fighters[f.caught];
          int drag=age-f.slope;
          float h=ground_at(s.arenas[s.arena],f.p.x+f.facing*.83f);
          bool wall=h>f.p.y+.65f;
          if(wall || (f.grounded && h<f.p.y-.72f) || in.jump || age>=53 || (!f.grounded && drag>=10)){
            int victim=f.caught;release_grab(s,i);f.levin=true;f.v.x=0;
            if(in.jump){f.v.y=7;f.grounded=false;}
            hit(s,i,victim,{wall?12.f:7.f,7,11,52},wall?-f.facing:f.facing,Action::Throw);
            f.move.total=f.frame+19;
          }else if(f.grounded && drag>0 && drag%6==0){
            if(s.on("percent"))b.percent+=2;
            f.dealt+=2;++f.hits;cue(s,"hit_light");
          }
        }else if(age>=20){f.levin=true;f.v.x=0;f.move.total=f.frame+21;}
      }
      if(f.variant==2){
        if(age<0){f.v.y=0;if(in.x)f.option=in.x*f.facing>0?1:2;else if(in.y<0)f.option=3;else if(in.y>0)f.option=0;}
        if(age>=0 && age<16 && !f.levin){
          f.recovered=true;f.grounded=false;f.coyote=0;
          f.v={f.facing*(f.option==1?16.f:f.option==2?-16.f:0),f.option==0?17.f:f.option==3?-18.f:1.5f};
        }
      }
    }
  }
  if(p.id=="f64"){
    const int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack && f.uses[0])
      begin(f,Action::Jab,{2,13,23,1.54f,{.4f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack && f.uses[0])f.frame=2;
    if(f.action==Action::Throw && f.caught>=0 && age==-5 && (f.variant==2 || (f.variant==0 && f.uses[0]>=5))){
      float n=(f.variant?3:5)*(1+std::min(.5f,s.fighters[f.caught].ink_coat/120.f));
      if(!f.variant)f.uses[0]-=5;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(f.option && !f.variant){
        if(age>=0 && !f.power){
          f.uses[0]=std::min(100,f.uses[0]+2);
          if(f.uses[0]==100 || (!in.special && age>6)){f.power=1;f.move.total=f.frame+12;}
        }
      }else if(!f.variant && age>=0 && age%4==0 && age<75){
        if(!f.uses[0] || (!in.special && age>=12)){f.move.total=f.frame+10;f.move.active=age;}
        else{
          Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Wave;o.life=15;
          o.pressure=f.uses[0]>30?.3f:f.uses[0]>8?.2f:.1f;
          o.impact={o.pressure,0,0,0};o.p=f.p+glm::vec2(.64f*f.facing,.69f);
          o.v={f.facing*12.5f,.21f};o.radius=.3f;s.objects.push_back(o);
          f.uses[0]=std::max(0,f.uses[0]-2);
        }
      }
      if(f.variant==1 && age>=0 && age<46){
        if(age>=8 && (fresh(in.jump,f.prev.jump) || fresh(in.special,f.prev.special))){
          if(in.jump){f.v.y=8.2f;f.grounded=false;f.coyote=0;}
          clear_move(f);
        }else{
          if(in.x && age>=8 && in.x!=f.facing){f.facing=in.x;f.touched=0;}
          f.levin=f.uses[0]>0;
          f.v.x=f.facing*(f.levin?6.7f:in.x?4.8f:3.2f);
          if(f.levin && !(age%4))--f.uses[0];
        }
      }
      if(f.variant==2 && age>=0 && age<14)f.v.x=in.x*5.6f;
    }
  }
  if(p.id=="f63"){
    int age=f.frame-f.move.start;
    if(f.flutter_left>0)--f.flutter_left;
    if(f.action==Action::Jab && f.variant==2 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{2,17,27,1.53f,{.2f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack)f.frame=2;
    if(f.action==Action::Tilt && !f.variant && age>=0 && fresh(in.attack,f.prev.attack) && age<=(f.option?20:10))
      f.option=std::min(2,f.option+1);
    if(f.action==Action::Air){
      if(f.variant==1 && age>=0 && fresh(in.attack,f.prev.attack) && age<=(f.option?18:9))f.option=std::min(2,f.option+1);
      if(f.variant==4 && !age)f.v.y=-10.6f;
      if((!f.variant || f.variant==3) && age==6 && in.attack)f.option=1;
    }
    if(f.action==Action::Special){
      if(!f.variant && age>=0 && age<=24 && age%8==0){
        Object o{};o.kind=Object::Kind::Wave;o.owner=i;o.source_profile=f.profile;o.life=39;
        o.pressure=f.charge/48.f;o.p=f.p+glm::vec2(.59f*f.facing,1.13f);o.v={f.facing*17.f,.75f};o.radius=.33f;
        o.impact={1.35f*(1+o.pressure),0,0,0};s.objects.push_back(o);
      }
      if(f.variant==1){
        if(f.started_air && age<0 && in.y<0)f.reverse=true;
        if(!f.started_air && age>=1 && age<=15 && (in.special || in.attack))f.option=1;
      }
      if(f.variant==2 && age>=0 && age<=21)f.v.x=in.x*3.4f;
    }
    if(f.action==Action::Throw && f.caught>=0 && age==-5){
      float n=f.variant?3:7;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Signature && f.chain_target>=0){
      auto& victim=s.fighters[f.chain_target];
      if(age>=0 && age<42 && (fresh(in.attack,f.prev.attack)||fresh(in.special,f.prev.special)))f.power=std::min(8,f.power+1);
      if(age<55 && active(victim)){
        victim.p=f.p+glm::vec2(f.facing*1.25f,1.18f);victim.v=victim.launch={};victim.stun=15;victim.grounded=false;
      }
    }
  }
  if(p.id=="f62"){
    int age=f.frame-f.move.start;
    if(f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack)
      begin(f,Action::Jab,{2,13,23,1.46f,{.5f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack)f.frame=2;
    if(f.action==Action::Heavy && !f.variant && age==-1 && f.charge && f.charge%6==0){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
        auto delta=s.fighters[j].p-f.p;
        if(std::abs(delta.y)<1.2f && delta.x*f.facing>0 && delta.x*f.facing<1.34f)
          hit(s,i,j,{.5f,0,0,0},f.facing,Action::Heavy);
      }
    }
    if(f.action==Action::Air && !age){
      if(f.variant==4)f.v.y=-9.3f;
      if(f.variant==2)f.v.x=f.facing*5.2f;
    }
    if(f.action==Action::Special && age>0){
      if(!f.variant && !f.option){
        if(in.special && f.power<20)++f.power;
        else if(age>=6){f.option=1;f.slope=f.frame;}
      }
      if(f.variant==1 && f.option==1){
        if(age>=6 && (in.jump || in.y<0 || age>=49)){
          if(in.jump){f.grounded=false;f.v.y=9.2f;f.coyote=0;}
          clear_move(f);
        }else if(age>=6 && (in.x || fresh(in.attack,f.prev.attack) || fresh(in.special,f.prev.special))){
          f.option=in.x==-f.facing?3:2;f.slope=f.frame;f.move.total=f.frame+31;
          f.v.x=(f.option==3?-1:1)*f.facing*8.1f;
        }
      }
      if(f.variant==2 && age<=24){f.v.y=8.5f;f.v.x=3.4f*in.x;}
    }
    if(f.action==Action::Throw && f.caught>=0 && age==-5){
      float n=f.variant==0?5:6.5f;
      if(f.variant<2){
        for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught && enemy(f,s.fighters[j])){
          auto delta=s.fighters[j].p-f.p;int dir=f.variant?-f.facing:f.facing;
          if(std::abs(delta.y)<1.5f && delta.x*dir>0 && delta.x*dir<=2.14f)
            hit(s,i,j,{delta.x*dir>1.29f?(f.variant?12.f:10.f):n,7,10,42},dir,Action::Throw);
        }
      }
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
  }
  if(p.id=="f61"){
    const int age=f.frame-f.move.start;
    if(f.action==Action::Special && !f.levin){
      if(f.variant==3 && f.frame>=5){
        if(in.shield || in.jump || fresh(in.special,f.prev.special) || f.art_time)clear_move(f);
        else {f.halo_target.x=std::min(100.f,f.halo_target.x+100.f/320.f);if(f.frame==29)f.frame=9;}
      }
      if(f.variant==1 && fresh(in.special,f.prev.special) && age>=-4 && age<=(f.option?18:9))
        f.option=std::min(2,f.option+1);
      if(f.variant==2 && age>=6 && age<=26 && !f.option && fresh(in.special,f.prev.special)){
        f.option=1;f.slope=f.frame;f.v.y=-13.5f;
      }
    }
    if(f.action==Action::Throw && f.caught>=0 && f.variant!=3 && (age==-4 || (f.variant==2 && age==-9))){
      float n=!f.variant?4: f.variant==1?3:age==-9?2:2.5f;
      if(s.on("percent"))s.fighters[f.caught].percent+=n;
      f.dealt+=n;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Signature && f.chain_target>=0 && age>=1 && age<=72){
      auto& victim=s.fighters[f.chain_target];
      if(active(victim)){
        float lift=std::min({2.75f,age*.14f,(72-age)*.26f});
        f.p.y=f.halo_target.y+lift;victim.p=f.p+glm::vec2(.84f*f.facing,0);
        f.v=victim.v=victim.launch={};f.grounded=victim.grounded=false;
      }
    }
  }
  if(p.id=="f57") {
    if(f.action==Action::Special) {
      if(!f.variant && f.frame<=f.move.start && (f.frame==1 || in.x || in.y))
        f.slope=in.y>0?0:in.x>0?1:in.y<0?2:in.x<0?3:4;
      if(f.variant==3) f.reverse=in.x==f.facing;
    }
    if(f.action==Action::Throw && f.caught>=0 && f.frame==f.move.start-4) {
      if(s.on("percent"))s.fighters[f.caught].percent+=3;
      f.dealt+=3;++f.hits;cue(s,"hit_light");
    }
  }
  if(p.id=="f56") {
    if(f.action==Action::Special && f.variant==2 && f.frame==f.move.start+10)f.v.y=11.6f;
    if(f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack && f.uses[3]) {
      if(!--f.uses[3]) f.restore[3]=360;
      begin(f,Action::Jab,{2,13,23,1.31f,{.9f,0,0,0}},3);
    }
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack && f.uses[3]) {
      if(!--f.uses[3]) f.restore[3]=360;
      f.frame=2;
    }
  }
  if(p.id=="f55") {
    int t=f.frame-f.move.start;
    if(f.action==Action::Special && f.variant==1) {
      if(t<0) {
        int start=std::min(17,f.charge/3);
        glm::vec2 pos=start?f.trail[start-1]:glm::vec2(0);
        float step=.151f+.002f*f.charge;
        for(int k=start;k<19;++k){
          pos+=glm::normalize(glm::vec2(f.facing,float(in.y)))*step;
          f.trail[k]=pos;
        }
        f.halo_target=f.p;
      } else if(t<19) {
        f.p=f.halo_target+f.trail[t];f.v={};f.launch={};
        if(f.trail[t].y>.03f) f.grounded=false;
      }
    }
    if(f.action==Action::Throw && f.variant==3 && f.caught>=0 && (t==-12 || t==-8 || t==-4)) {
      if(s.on("percent")) s.fighters[f.caught].percent+=1.5f;
      f.dealt+=1.5f;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Signature && t>=0 && t<=64) {
      f.p.x=f.halo_target.x+.184f*(32-std::abs(32-t))*f.facing;
      f.protection=6;f.v={};f.launch={};
      if(t==32)f.touched=0;
    }
  }
  if(p.id=="f54") {
    if(f.action==Action::Jab && f.variant==1 && f.frame==9 && in.attack)
      begin(f,Action::Jab,{2,13,23,1.18f,{.6f,0,0,0}},3);
    if(f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack) f.frame=2;
    if(f.action==Action::Special && f.variant==2 && f.frame<f.move.start && (in.x || in.y))
      f.halo_target={float(in.x),float(in.y)};
    if(f.action==Action::Special && !f.variant) {
      const int t=f.frame-f.move.start;
      if(t<=0) {
        float best=6;f.slope=-1;
        for(int j=0;j<int(s.fighters.size());++j) {
          auto& foe=s.fighters[j];
          if(!enemy(f,foe) || (foe.p.x-f.p.x)*f.facing<0) continue;
          const float dist=glm::length(foe.p-f.p);
          if(dist<best){best=dist;f.slope=j;}
        }
        if(f.slope>=0) f.halo_target=s.fighters[f.slope].p+glm::vec2(0,.77f);
      }
      if(t>=0 && t<=10 && t%5==0 && f.slope>=0) {
        Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Gleam;
        o.p=f.p+glm::vec2(.4f*f.facing,1.25f);o.life=39;o.radius=.48f;
        auto delta=s.fighters[f.slope].p+glm::vec2(0,.74f)-o.p;
        o.v=delta*(14.f/std::max(.1f,glm::length(delta)));
        o.impact=f.move.impact;s.objects.push_back(o);
      }
    }
  }
  if ((p.id=="f22" || p.id=="f50" || p.id=="f51") && f.action==Action::Jab && f.variant==1 && f.frame==10 && in.attack)
    begin(f,Action::Jab,{2,13,23,1.18f,{.3f,0,0,0}},3);
  if ((p.id=="f22" || p.id=="f50" || p.id=="f51") && f.action==Action::Jab && f.variant==3 && f.frame==14 && in.attack)
    f.frame=2;
  if(p.id=="f03" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f04e" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f09" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,29,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f12" && f.action==Action::Dodge){
    int lo[]={3,4,5,4,4},hi[]={17,15,16,32,22};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f13e" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f17" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f19" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f21" && f.action==Action::Dodge){
    int lo[]={3,4,5,4,4},hi[]={17,15,16,31,22};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f24" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f25" && f.action==Action::Dodge){
    int lo[]={3,4,5,4,4},hi[]={17,15,16,31,22};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f26" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,29,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f28" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,29,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f28e" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,29,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f30" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,29,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f32" && f.action==Action::Dodge){
    int lo[]={3,4,5,4,4},hi[]={17,15,16,31,22};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f34" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,29,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f36"&&f.action==Action::Special&&in.special){
    if(!f.variant&&f.frame==16&&f.charge<107){--f.frame;++f.charge;}
    if(f.variant==2&&f.frame==8&&f.charge<60){--f.frame;++f.charge;}
  }
  if(p.id=="f36" && f.action==Action::Dodge){
    int lo[]={3,4,4,2,2},hi[]={16,14,15,27,19};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f37" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,30,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f39" && f.action==Action::Dodge){
    int lo[]={3,4,5,4,4},hi[]={18,16,17,32,23};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f41" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,28,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f42" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,27,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f44" && f.action==Action::Dodge){
    int lo[]={3,4,5,2,2},hi[]={17,15,16,26,20};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f46" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,30,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f47" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,28,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f47" && f.action==Action::Heavy && f.variant==1 && f.frame>=9 && f.frame<=12)f.protection=std::max(1,f.protection);
  if(p.id=="f49" && f.action==Action::Special && f.variant==1 && f.frame==4){
    f.v={f.facing*5.4f,f.grounded?6.9f:4.3f};f.grounded=false;f.f49.side_spent=true;
  }
  if(p.id=="f49" && f.action==Action::Special && f.variant==3 && !f.f49.counter && f.frame==4)f.protection=2;
  if(p.id=="f49" && f.action==Action::Throw && f.frame==f.move.start-2 && f.caught>=0){
    auto& b=s.fighters[f.caught];b.percent+=4;f.dealt+=4;++f.hits;f.f49.power=std::min(100.f,f.f49.power+1.2f);
  }
  if((p.id=="f79"||p.id=="f80") && f.action==Action::Dodge){
    const bool sun=p.id=="f80";
    int lo[]={sun?7:3,sun?7:4,sun?8:5,sun?6:3,sun?6:3},hi[]={sun?21:17,sun?18:15,sun?19:16,sun?33:30,sun?24:21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if(p.id=="f81" && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,30,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if((p.id=="f82"||p.id=="c_orehagora"||p.id=="c_ctho"||p.id=="c_ladylimee"||p.lean_window()||p.scarf_pin()||p.companion()||p.fortune||p.bee||p.tiger) && f.action==Action::Dodge){
    int lo[]={3,4,5,3,3},hi[]={17,15,16,30,21};
    if(f.frame>=lo[f.variant] && f.frame<=hi[f.variant])f.protection=std::max(1,f.protection);
  }
  if ((f.action == Action::Special || ((p.armored() || p.custom() || p.pulse) && f.action==Action::Signature)) && f.frame == f.move.start) special(s, f, i);
  if(p.id=="f03"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Special&&v==2&&f.startedAir&&t==49)f.helpless=true;
    if(f.action==Action::Dash&&t==12){f.v.y=2.9f;f.grounded=false;}
    if(f.action==Action::Throw&&f.caught>=0){
      int at[]={12,12,26,22};
      if(t==at[v]){float value=v==2?(f.f03.tilt?4.f:5.f):3.f;
          if(v==2)for(int j=0;j<int(s.fighters.size());j++)if(j!=f.caught&&enemy(f,s.fighters[j])){
            auto dist=glm::length(s.fighters[j].p-f.p);
            if(dist<1.8f)hit(s,i,j,{dist>1.18f?4.f:5.f,4,6,76},f.facing,Action::Throw);
          }if(s.on("percent"))s.fighters[f.caught].percent+=value;f.dealt+=value;++f.hits;}
    }
    if(f.action==Action::Heavy&&!v&&!f.f03.second&&t==17&&f.percent==0){
      Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Pulse;
      o.prop=4;o.life=33+f.charge/6;o.radius=.37f;o.p=f.p+glm::vec2(1.97f*f.facing,.96f);
      o.v.x=9.7f*f.facing;o.impact={5+8*f.charge/48.f,5,5,43};s.objects.push_back(o);
    }
    if(f.action==Action::Signature){f.protection=2;f.v={};}
  }
  if(p.id=="f04e"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Special&&v==2){
      if(t>=3&&t<=(f.startedAir?4:6))f.protection=std::max(1,f.protection);
      if(t==28)f.helpless=true;
    }
    if(f.action==Action::Special&&v==3&&in.y<0&&!f.startedAir&&t==43)f.move.total=44;
    if(f.action==Action::Throw&&v==2&&t==15&&f.caught>=0){if(s.on("percent"))s.fighters[f.caught].percent+=5;f.dealt+=5;++f.hits;}
    if(f.action==Action::Signature){f.v={};f.protection=2;}
  }
  if(p.id=="f09"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){f.protection=2;f.v={};}
    if(f.action==Action::Grab&&f.f09.airGrab&&t==14){
      Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;o.prop=2;o.target=f.facing;o.life=55;
      o.impact={5,5,4,47};o.p=f.p+glm::vec2(f.facing*.67f,.92f);o.radius=.39f;o.v={f.facing*9.f,0};s.objects.push_back(o);
    }
    if(f.action==Action::Special){
      if(!v&&t==17){
        Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;o.prop=1;o.target=f.facing;o.life=51;
        o.impact={6,4,5,41};o.p=f.p+glm::vec2(f.facing*.63f,1.01f);o.radius=.33f;o.v={f.facing*7.65f,0};s.objects.push_back(o);
      }
      if(v==1){
        if(t==17&&in.special&&f.charge<90){f.frame--;f.charge++;}
        if(t>=18&&t<=22)f.protection=1;
        if(t==22){f.grounded=false;f.coyote=0;f.v.y=3.1f;f.move.impact.damage=f.f09.rare?25.f:6.16667f+14.83333f*f.charge/90;}
        if(t>=22&&t<=60&&!f.f09.impactHit)f.v.x=f.facing*(f.f09.rare?17.3f:6.f+f.charge*.09f);
      }
      if(v==2){
        if(t>=f.move.start&&t<=f.move.start+2)f.protection=1;
        if(t==f.move.start){f.grounded=false;f.coyote=0;f.recovered=true;f.v={f.facing*1.78f,14.21f};}
        if(t==108&&!f.grounded)f.helpless=true;
      }
      if(v==3){
        if(f.startedAir?t<=7:t>=4&&t<=8)f.protection=1;
        if(t>1&&t<=33&&fresh(in.special,f.prev.special)&&!f.f09.liftSpent){
          f.f09.taps++;f.grounded=false;f.coyote=0;f.v.y=std::min(5.f,std::max(0.f,f.v.y)+2.37f);
        }
        if(t==34&&f.f09.taps)f.f09.liftSpent=true;
      }
    }
    if(f.action==Action::Throw&&f.caught>=0){
      if(v==3&&t==18){if(s.on("percent"))s.fighters[f.caught].percent+=3;f.dealt+=3;f.hits++;}
      if((v==2&&t==15)||(v==3&&t>=18&&t<=28))for(int j=0;j<int(s.fighters.size());j++)if(j!=f.caught&&enemy(f,s.fighters[j])&&!(f.touched&(1<<j))&&glm::length(s.fighters[j].p-f.p)<1.54f){
        if(hit(s,i,j,{v==2?6.f:3.f,4,6,76},f.facing))f.touched|=1<<j;
      }
    }
  }
  if(p.id=="f12"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){f.protection=2;f.v={};}
    if(f.action==Action::Air&&v==2&&t==12)f.facing=-f.facing;
    if(f.action==Action::Special){
      if(!v&&t==15){
        if(in.special&&f.charge<37){--f.frame;++f.charge;}
        else{
          f.move.active=22+71*f.charge/37;f.move.total=14+f.move.active+(f.grounded?31:36);
          f.f12.rollSpeed=7.25f+5.5f*f.charge/37;
        }
      }
      if(v==1&&t<13&&in.y)f.f12.aim=in.y;
      if(v==1&&t==13){f.v.x=6.82f*f.facing;if(!f.grounded)f.v.y=f.f12.aim*3.61f+.91f;}
      if(v==3&&t<=27)f.protection=1;
    }
    if(f.action==Action::Throw&&f.caught>=0&&((!v&&t==10)||(v==3&&t==60))){
      float d=!v?5:6;if(s.on("percent"))s.fighters[f.caught].percent+=d;f.dealt+=d;f.hits++;
    }
  }
  if(p.id=="f13e"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Heavy&&!v&&t<=14&&in.y){f.f13e.tool=in.y;f.move.impact=in.y>0?Impact{18,9,12,58}:Impact{13.5f,9,12,25};}
    if(f.action==Action::Signature)f.protection=2;
    if(f.action==Action::Special){
      if(v==4&&(t==2||t==6||t==8||t==12||t==14||t==17)){
        Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;o.prop=8;o.life=22;
        o.impact=t==17?Impact{3.5f,6,8,49}:Impact{3.5f,0,0,0};o.p=f.p+glm::vec2(f.facing*.37f,.71f+.14f*(t%4));o.radius=.4f;
        o.v={f.facing*8.3f,(t%5-2)*1.36f};s.objects.push_back(o);
      }
      if(!v&&t==8)f.protection=1;
      if(v==1){
        if(!f.grounded&&!f.f13e.waitHit)f.move.total=87;
        if(t>=13&&t<=36&&!f.f13e.waitHit){
          f.v={f.facing*(f.f13e.tool?10.8f:7.46f),0};
          for(auto& b:s.fighters)if(enemy(f,b)&&std::abs(b.p.y-f.p.y)<1.38f&&(b.p.x-f.p.x)*f.facing>-.18f&&(b.p.x-f.p.x)*f.facing<1.24f){f.f13e.waitHit=t+2;break;}
        }
        if(t==f.f13e.waitHit){f.grounded=false;f.coyote=0;f.v={-f.facing*4.3f,5.25f};f.move.total=t+18;}
      }
      if(v==2){
        if(t==7){f.grounded=false;f.coyote=0;f.recovered=true;}
        if(t>=7&&t<=31)f.v.y=10.68f;
        if(t==34)f.f13e.open=true;
        if(t>34&&f.frame>=85)f.frame=60;
      }
      if(v==3&&t==16){auto n=random(s)%10000;f.f13e.root=n<8870?1:n<9560?2:n<9730?3:n<9900?4:n<9940?5:6;}
    }
    if(f.action==Action::Throw&&f.caught>=0){
      int h[]={14,20,19,30};if(v==1&&t<=22)f.protection=1;
      if(t==h[v]){float d=v==3?1.f:2.f;if(s.on("percent"))s.fighters[f.caught].percent+=d;f.dealt+=d;f.hits++;}
    }
  }
  if(p.id=="f17"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature)f.protection=2;
    if(f.action==Action::Special){
      if(!v&&t>=4&&t<=13)f.protection=1;
      if(v==2){
        if(t<=16&&(in.x||in.y)){f.f17.warpX=in.x;f.f17.warpY=in.y;}
        if(t>=17&&t<=34){f.protection=1;f.v={};f.launch={};}
        if(t==34){
          float height=f.p.y;
          f.p+=glm::normalize(glm::vec2(f.f17.warpX,f.f17.warpY))*4.57f;
          if(height>=0&&f.p.y<0&&f.p.x>=a.ground.front().left&&f.p.x<=a.ground.back().right)f.p.y=0;
          f.grounded=f.p.y==0&&f.p.x>=a.ground.front().left&&f.p.x<=a.ground.back().right;f.coyote=0;f.recovered=true;
        }
        if(t==75&&!f.grounded)f.helpless=true;
      }
      if((v==1&&t==18)||(v==3&&t==1)){
        Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;o.prop=v;o.life=v==1?75:154;
        o.p=f.p+glm::vec2(f.facing*(v==1?.55f:-.82f),v==1?1.03f:0.f);o.target=f.facing;o.age=v==1?17:0;
        s.objects.push_back(o);
      }
      if(v==1||v==3)for(auto& o:s.objects)if(o.owner==i&&o.source_profile==f.profile&&o.prop==v&&!o.wait){
        if(v==1){o.pressure=in.y;if(t>=30&&(!in.special||t>=56)){o.wait=1;f.move.total=t+39;}}
        else if(t>=15&&!in.special){o.wait=1;f.move.total=t+39;}
      }
    }
    if(f.action==Action::Throw&&v==3&&f.caught>=0&&(t==25||t==30||t==35||t==39)){
      if(s.on("percent"))s.fighters[f.caught].percent+=1.5f;f.dealt+=1.5f;f.hits++;
    }
  }
  if(p.id=="f19"){
    int t=f.frame,v=f.variant;
    auto cost=[&](float n){if(s.on("percent"))f.percent+=n;};
    if(f.action==Action::Tilt&&v==0&&t==5)cost(1);
    if(f.action==Action::Heavy){
      if(!v&&t==16)cost(2);
      if(v==2){if(t==8)cost(1.3f);if(t>=7&&t<=10)f.protection=1;}
    }
    if(f.action==Action::Air&&(v==1||v==2||v==4)&&t==f.move.start)cost(1.5f);
    if(f.action==Action::Special){
      if(!v&&t==18)cost(.7f);
      if(v==1&&t==17){cost(1.8f);float c=f.charge/90.f;float base=f.f19.smashB?7.8f:4.f;f.move.impact={base+(33-base)*c,5+8*c,6+9*c,39};
        f.v={f.facing*(8.2f+c*11),f.startedAir?2.4f:3.1f};f.grounded=false;f.coyote=0;}
      if(v==2){
        if(t<8&&(in.x||in.y))f.f19.vector={in.x,in.y};
        if(t==8){f.f19.vector=glm::normalize(f.f19.vector);f.f19.leg=1;cost(.9f);f.grounded=false;f.recovered=true;f.coyote=0;}
        if(t>=18&&t<=25&&f.f19.leg==1&&(in.x||in.y)){
          auto next=glm::normalize(glm::vec2(in.x,in.y));
          if(glm::dot(f.f19.vector,next)<.7f){f.f19.vector=next;f.f19.leg=2;f.move.total=70;cost(1.4f);f.frame=25;t=25;}
        }
        if(t==f.move.total&&!f.grounded)f.helpless=true;
      }
      if(v==3){
        if(t==2){f.f19.bolt=f.p+glm::vec2(0,5.75f);f.f19.origin=f.p;}
        if(t>=9&&t<=48&&!f.f19.struck&&f.f19.bolt.y>-50){
          f.f19.bolt.y=f.f19.origin.y+5.75f-(t-9)*.285f;
          for(const auto& floor:a.ground)if(over(floor,f.f19.bolt.x)&&floor_at(floor,f.f19.bolt.x)>f.p.y+1.18f&&f.f19.bolt.y<=floor_at(floor,f.f19.bolt.x)&&f.f19.bolt.y+.29f>=floor_at(floor,f.f19.bolt.x))f.f19.bolt.y=-99;
          if(t>=13&&std::abs(f.p.x-f.f19.bolt.x)<.67f&&std::abs(f.f19.bolt.y-f.p.y-.90f)<.24f){
            f.f19.struck=true;f.move.total=t+40;f.move.start=t;f.move.active=6;f.touched=0;cost(3.5f);f.v.y=f.grounded?0:5.72f;
          }else for(int j=0;j<int(s.fighters.size());j++){
            auto& b=s.fighters[j];if(!enemy(f,b)||(f.touched&(1<<j))||std::abs(b.p.x-f.f19.bolt.x)>.47f||std::abs(b.p.y+.91f-f.f19.bolt.y)>.54f)continue;
            bool spike=t<16;if(hit(s,i,j,{spike?6.f:4.f,3,3,spike?-85.f:72.f},f.facing,Action::Special))f.touched|=1<<j;
          }
        }
        if(f.f19.struck&&t<f.move.start+10)f.protection=1;
      }
    }
    if(f.action==Action::Throw&&f.caught>=0){
      float h=v==0&&t>=11&&t<=23&&(t-11)%4==0?1.5f:v==2&&t==14?5.f:v==3&&t==14?4.f:0;
      if(h){if(s.on("percent"))s.fighters[f.caught].percent+=h;f.dealt+=h;f.hits++;if(!v)cost(.2f);}
    }
    if(f.action==Action::Signature){
      f.protection=2;if(t==5)cost(3.2f);
      if(t>=24&&t<45&&f.f19.prey<0)f.v={f.facing*22,0};
      if(t==45&&f.f19.prey<0){f.v={};f.move.total=60;}
      if(f.f19.prey>=0&&t<=75){
        float a=t*.45f;f.p=f.f19.origin+glm::vec2(1.22f*std::cos(a),.82f*std::sin(a)+.99f);f.v={};f.launch={};
        if(t==75)cost(3.5f);else if(t>=33&&(t-33)%6==0)cost(.2f);
      }
    }
  }
  if(p.id=="f21"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      f.protection=2;
      if(t>=12&&!f.f21.lockMask){
        if(t>=49||(t>13&&in.signature&&!f.prev.signature)||(f.grounded&&(f.p.x+f.facing*.55f<a.ground.front().left||f.p.x+f.facing*.55f>a.ground.back().right))){f.v={};f.f21.lockMask=-1;f.move.total=t+20;}
        else f.v={25.f*f.facing,0};
      }
    }
    if(f.action==Action::Special){
      if(v==3&&!f.f21.counter&&t==5)f.protection=1;
      if(!v&&t==17&&f.startedAir)f.v.x=f.facing*(2.f+.18f*f.charge);
      if(v==1&&f.startedAir&&f.f21.chainStep==1&&t<=9)f.v.y=std::max(f.v.y,.15f);
      if(v==2){
        if(t<=5&&(t>=4||f.startedAir))f.protection=1;
        if(t==5){if(in.x)f.facing=in.x;f.v={f.facing*(in.x?5.6f:4.6f),14.65f};f.grounded=false;f.recovered=true;f.coyote=0;}
        if(t==42)f.helpless=true;
      }
    }
    if(f.action==Action::Air&&v==2&&t==7)f.facing=-f.facing;
  }
  if(p.id=="f24"){
    int t=f.frame,v=f.variant;
    if(f.f24.jumpDelay&&!--f.f24.jumpDelay)f.v.y=12.3f;
    if(f.action==Action::Special){
      if(v==3&&t>=10&&t<=16)f.protection=1;
      if(v==2){
        if(t<=8&&(in.x||in.y)){f.f24.warpX=in.x;f.f24.warpY=in.y;}
        if(t>=9&&t<=19){f.protection=1;f.v={};f.launch={};}
        if(t==16){
          auto d=glm::normalize(glm::vec2(f.f24.warpX,f.f24.warpY));float height=f.p.y;
          f.p+=d*4.37f;
          if(height>=0&&f.p.y<0&&f.p.x>=a.ground.front().left&&f.p.x<=a.ground.back().right)f.p.y=0;
          f.grounded=false;f.coyote=0;f.recovered=true;
        }
        if(t==44&&!f.grounded)f.helpless=true;
      }
      if(v==1&&f.caught>=0){
        auto& b=s.fighters[f.caught];
        if(t>=21&&t<=33&&t%2){if(s.on("percent"))b.percent+=1.15f;f.dealt+=1.15f;f.hits++;}
        if(t==39){int who=f.caught;release_grab(s,i);b.facing=-b.facing;hit(s,i,who,{1,3,2,82},f.facing,Action::Throw);}
      }
    }
    if(f.action==Action::Throw){
      if(!v&&t>=33&&t<=61&&(t-33)%7==0)shade(s,f,i,1);
      if(v==3&&t==16&&f.caught>=0){if(s.on("percent"))s.fighters[f.caught].percent+=4;f.dealt+=4;f.hits++;}
    }
  }
  if(p.id=="f25"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Special){
      if(v==3&&!f.f25.counter&&t==7)f.protection=1;
      if(!v&&t==21&&f.charge==239&&s.on("percent"))f.percent+=10;
      if(v==1&&f.startedAir&&f.f25.chainStep==1&&t<=9)f.v.y=std::max(f.v.y,.15f);
      if(v==2){
        if(t<9&&in.x)f.f25.sweep=in.x*f.facing>0?1:-1;
        if(t==9){f.protection=1;f.v={f.facing*(2.65f+2.35f*f.f25.sweep),14.35f-std::max(0,f.f25.sweep)*2.1f};f.grounded=false;f.recovered=true;f.coyote=0;}
        if(t==42)f.helpless=true;
      }
    }
    if(f.action==Action::Air&&v==2&&t==8)f.facing=-f.facing;
  }
  if(p.id=="f28"&&f.action==Action::Signature){
    int t=f.frame;f.protection=2;f.v=f.launch={};f.grounded=false;
    if(t<=16)f.p=f.f28.home+glm::vec2(0,std::min(t,16)*.11f);
    else if(t<=45)f.p=f.f28.mark+glm::vec2(f.facing*(t-37)*.315f,(37-t)*.185f+.46f);
    else f.p=f.f28.home+glm::vec2(0,std::max(0.f,(59-t)*.088f));
    if(t<59)return;
  }
  if(p.id=="f30"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw&&f.caught>=0){
      int tick[]={20,24,24,22};if(t==tick[v])for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];if(j!=f.caught&&enemy(f,b)&&glm::distance(b.p,f.p)<1.65f)
          hit(s,i,j,{v==1?8.f:4.f,6,7,54},f.facing,Action::Throw);
      }
    }
    if(f.action==Action::Special){
      if(v==0){
        auto eat=[&](bool bike,bool explosive){
          f.f30.chew=t;f.move.active=0;f.move.total=t+(bike?55:25);f.f30.gas=std::min(6600,f.f30.gas+90);
          f.percent=std::max(0.f,f.percent+(explosive?3.6f:-1.f));
          if(explosive)for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])&&glm::distance(s.fighters[j].p,f.p)<1.72f)
            hit(s,i,j,{13,7,9,49},f.facing,Action::Special);
        };
        if(!f.f30.chew&&f.caught<0){
          if(t==2&&f.f30.bikeLife&&f.f30.carrier<0&&glm::distance(f.f30.bikeAt,f.p)<1.66f){f.f30.bikeLife=0;f.f30.bikeWait=360;f.f30.bikeGround=!f.grounded;eat(true,false);}
          if(t==16&&in.special&&f.f30.openTicks++<48){f.frame=15;f.move.total=41;}
          if(t>=9&&t<=16){
            auto mouth=f.p+glm::vec2(.71f*f.facing,1.18f);
            if(s.cell_live&&glm::distance(s.cell,mouth)<1){s.cell_live=false;eat(false,false);}
            for(auto& o:s.objects)if(!f.f30.chew&&o.life>0&&o.owner!=i&&glm::distance(o.p,mouth)<.94f){o.life=0;eat(false,o.kind==Object::Kind::Ember);}
          }
        }
        if(f.caught>=0){
          auto& b=s.fighters[f.caught];++f.f30.bite;
          if(f.f30.bite%12==1){b.percent+=2.4f;f.dealt+=2.4f;f.hits++;f.percent=std::max(0.f,f.percent-.6f);}
          if(f.f30.bite>=11&&(!in.special||f.f30.bite>=61)){
            int j=f.caught;release_grab(s,i);f.move.active=0;f.move.total=t+19;f.f30.chew=t;hit(s,i,j,{5,6,8,47},f.facing,Action::Throw);
          }else f.move.total=t+30;
        }
      }
      if(v==1&&f.f30.ride>=0&&t>=f.move.start){
        ++f.f30.ride;
        if(in.jump&&!f.prev.jump||in.shield){
          f.f30.driver=i;f.f30.bikeLife=600;f.f30.bikeAt=f.p;f.f30.rollBike=f.f30.speedBike*f.facing;f.f30.bikeTouch=0;f.f30.ride=0;
          if(in.jump){f.v.x+=f.f30.tiltBike*f.facing*3;f.v.y=9.1f+f.f30.tiltBike*2;f.grounded=false;f.coyote=0;}clear_move(f);
        }else{
          if(!f.grounded)f.f30.tiltBike=std::clamp(f.f30.tiltBike+in.x*f.facing*.035f,-.56f,.56f);else f.f30.tiltBike=0;
          if(f.grounded&&!f.f30.turn&&!f.f30.wheel&&in.x==-f.facing){f.f30.turn=1;f.facing=-f.facing;f.touched=0;f.f30.speedBike=2;}
          else if(f.f30.turn&&++f.f30.turn>45)f.f30.turn=0;
          if(f.grounded&&!f.f30.turn&&!f.f30.wheel&&in.y>0){f.f30.wheel=1;f.touched=0;}
          else if(f.f30.wheel){
            if(in.y<0&&f.f30.wheel<54)f.f30.wheel=54;
            else if(f.f30.wheel>=53&&f.f30.wheel<54&&in.y>0)f.f30.wheel=53;
            else if(++f.f30.wheel>64)f.f30.wheel=0;
          }
          f.f30.speedBike=std::clamp(f.f30.speedBike+(in.x==f.facing?.43f:.22f),.6f,11.2f);
          f.v.x=f.facing*f.f30.speedBike*(f.f30.turn?.42f:1.f);
        }
      }
      if(v==2){if(t==6){f.v={1.88f*f.facing,12.77f};f.grounded=false;f.coyote=0;f.recovered=true;}if(t>=7&&t<31&&in.x)f.v.x=3.42f*in.x;if(t>=31&&!f.grounded)f.helpless=true;}
      if(v==3&&t==f.move.start){f.f30.gas=0;if(f.f30.stage>=2){f.v.y=f.f30.stage==3?13.35f:8.32f;f.grounded=false;f.coyote=0;}}
    }
    if(f.action==Action::Signature&&t<=10)f.v.x=9.7f*f.facing;
  }
  if(p.id=="f32"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw&&f.caught>=0){
      int tick[]={5,20,18,35};if(t==tick[v]){float n=v%2?3.f:3.5f;if(s.on("percent"))s.fighters[f.caught].percent+=n;f.dealt+=n;f.hits++;}
    }
    if(f.action==Action::Special){
      if(v==3&&!f.f32.counter&&t==8)f.protection=1;
      if(!v&&t==30&&f.charge==209&&s.on("percent"))f.percent+=10;
      if(v==1&&t>=16){
        if(!f.f32.slash){
          f.v.x=(10.f+f.charge*.091f)*f.facing;
          for(auto& b:s.fighters)if(enemy(f,b)&&(b.p.x-f.p.x)*f.facing>-.1f&&(b.p.x-f.p.x)*f.facing<1.27f&&std::abs(b.p.y-f.p.y)<1.52f){
            f.f32.slash=t;f.move.total=t+(f.startedAir?44:34);break;
          }
          if(t==53&&!f.grounded&&!f.f32.slash)f.helpless=true;
        }
        if(f.f32.slash)f.v.x*=.45f;
      }
      if(v==2){
        if(t==35){f.v={f.facing*1.87f,12.7f};f.grounded=false;f.recovered=true;f.coyote=0;}
        if(t>=61&&!f.f32.plunge)f.v.y=-16.4f;
      }
    }
  }
  if(p.id=="f34"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw&&f.caught>=0&&(v==0||v==2)&&t==f.move.start-1){
      float n=v?4:5;if(s.on("percent"))s.fighters[f.caught].percent+=n;f.dealt+=n;f.hits++;
    }
    if(f.action==Action::Jab&&v==2&&t>=10&&(!in.attack||t>=61)){
      begin(f,Action::Jab,{4,2,39,1.6f,{2,6,7,44}},3);
    }
    if(f.action==Action::Air&&t==f.move.start){if(v==3)f.v.y-=2.4f;if(v==4)f.v.y=1.7f;}
    if(f.action==Action::Special){
      auto shoot=[&](int k,float speed,float rise,float damage){
        Object o{};o.kind=Object::Kind::Pulse;o.prop=k;o.source_profile=f.profile;o.owner=i;
        o.p=f.p+glm::vec2((k==1?.18f:.56f)*f.facing,k==1?1.05f:.69f);o.v={speed*f.facing,rise};
        o.life=k==1?22:51;o.radius=k==1?.19f:.29f;o.impact={damage,k==1&&damage<3?0.f:4.f,4,k==1?87.f:43.f};
        s.objects.push_back(o);
      };
      if(v==3&&t==16)f.f34.partner=(f.f34.partner+1)%3;
      if(f.f34.partner){
        if(!v&&t>=9&&t<=31&&(t-9)%5==0)shoot(f.f34.partner==1?3:4,10,.23f,f.f34.partner==1?1.5f:0.f);
        if(v==1&&t<=21)f.v.x=f.facing*(f.f34.partner==1?14.f:9.f);
        if(v==2&&t==5){f.v={f.facing*3.f,13.f};f.grounded=false;}
      }else if(v==0){
        if(t>=13&&!f.f34.burst&&t%6==1){
          for(int j=0;j<int(s.fighters.size());j++){
            auto& b=s.fighters[j];auto delta=b.p-f.p;
            if(enemy(f,b)&&std::abs(delta.x)<.62f&&std::abs(delta.y)<.52f)
              hit(s,i,j,{2,1,0,89},f.facing,Action::Special);
          }
        }
        if(t>=13&&(t-13)%6==0&&!f.f34.burst){
          bool last=t>=31&&(!in.special||t>=121);shoot(1,0,9,last?3.f:1.5f);
          if(last){f.f34.burst=t;f.move.total=t+(f.startedAir?31:44);}
          else f.move.total=t+50;
        }
      }else if(v==1&&t==24)shoot(2,f.f34.quick?11.8f:9.15f,1.28f+((s.ticks*13+i*7)%9-4)*.073f,8);
      else if(v==2&&t==5&&!f.grounded&&!f.f34.lifted){f.v.y=std::max(2.42f,f.v.y+.93f);f.f34.lifted=true;}
      else if(v==2&&t<=14&&in.x)f.f34.angle=in.x;
    }
  }
  if(p.id=="f36"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw&&v==2&&t==17&&f.caught>=0){++s.fighters[f.caught].percent;++f.dealt;++f.hits;}
    if(f.action==Action::Special){
      if(!v&&t==16){
        if(f.charge>=107&&in.special){f.f36.branch=9;f.move={16,4,121,1.77f,{23,11,15,49}};}
        else{
          float ratio=std::min(1.f,f.charge/106.f);Object o{};o.kind=Object::Kind::Pulse;o.prop=1;o.owner=i;o.source_profile=f.profile;o.life=119;
          o.p=f.p+glm::vec2(.71f*f.facing,.87f);o.v={(8.6f+6*ratio)*f.facing,2.2f+2*ratio};o.radius=.28f;
          o.impact={4.8f+9*ratio,4+ratio*3,6+ratio*4,35};s.objects.push_back(o);
        }
      }
      if(v==1){
        if(t==5&&!f.f36.branch){f.grounded=false;f.coyote=0;f.v.y=7.21f;}
        if(t>=6&&t<=36&&!f.f36.branch&&f.caught<0&&(fresh(in.attack,f.prev.attack)||fresh(in.special,f.prev.special))){
          f.f36.branch=1;f.move={t+6,20,t+32,1.4f,{14,8,11,40}};f.touched=0;f.recovered=true;}
        if(f.caught>=0){
          auto& b=s.fighters[f.caught];++f.f36.holdTick;f.v={};f.move.total=t+30;
          if(!f.f36.branch){
            if(f.f36.holdTick==11||f.f36.holdTick==29||(f.f36.holdTick>=59&&(f.f36.holdTick-59)%30==0)){
              b.percent++;f.dealt++;f.hits++;}
            if(fresh(in.jump,f.prev.jump)||fresh(in.attack,f.prev.attack)||fresh(in.special,f.prev.special)||f.f36.holdTick==90){
              f.f36.branch=in.jump?3:2;f.f36.anchor=t;}
          }else{
            int n=t-f.f36.anchor;
            if(n==18){b.percent+=3;f.dealt+=3;f.hits++;}
            if(n==(f.f36.branch==3?27:21)){
              int k=f.caught;release_grab(s,i);
              if(f.f36.branch==3){b.grounded=false;f.v.y=10;f.grounded=false;}
              hit(s,i,k,f.f36.branch==3?Impact{8,7,9,-82}:Impact{7,8,11,35},f.facing,Action::Throw);
              f.move.active=0;f.move.total=t+15;f.f36.branch=4;
            }
          }
        }
      }
      if(v==2&&t==8){f.grounded=false;f.coyote=0;f.f36.boost=1;f.f36.drift=in.x*.94f;f.recovered=true;}
      if(v==2&&t==36&&f.f36.boost==1)f.helpless=true;
      if(v==3&&t==20){
        bool busy=f.f36.cool>0;for(auto& o:s.objects)if(o.prop==2&&o.maker==i&&o.source_profile==f.profile&&o.life>0)busy=true;
        if(busy){f.f36.branch=8;f.move.total=54;}
        else{Object o{};o.kind=Object::Kind::Pulse;o.owner=i;o.source_profile=f.profile;o.life=720;o.prop=2;o.maker=i;
          o.p=f.p+glm::vec2(-.54f*f.facing,1.34f);o.v={-f.facing*(in.x?5.7f:3.54f),5.46f};
          o.impact={3.8f,0,0,0};o.radius=.38f;s.objects.push_back(o);f.f36.cool=85;}
      }
    }
    if(f.action==Action::Signature){
      f.protection=2;f.grounded=false;f.v=f.launch={};
      auto strike=[&](float dmg,float radius,float base){
        for(int k=0;k<int(s.fighters.size());k++)if(enemy(f,s.fighters[k])){
          auto& rival=s.fighters[k];float gap=glm::distance(rival.p,f.p);
          if(t>17&&t<105)for(auto pos:f.f36.copies)gap=std::min(gap,glm::distance(pos,rival.p));
          if(gap<=radius&&hit(s,i,k,{dmg,base,base,44},f.facing,Action::Signature)&&!f.f36.firstHit[k])f.f36.firstHit[k]=t;
        }
      };
      if(t<=16){if(t%4==0)strike(1,1.45f,0);}
      else if(t<105){
        float phase=(t-17)*.215f;
        f.p=f.f36.startAt+glm::vec2(f.facing*4.55f*std::sin(phase),1.23f-1.21f*std::cos(phase*2));
        f.f36.copies[0]=f.f36.startAt+glm::vec2(-f.facing*4.12f*std::cos(phase*.8f),1.4f+1.3f*std::sin(phase*.8f));
        f.f36.copies[1]=f.f36.startAt+glm::vec2(f.facing*3.35f*std::cos(phase*1.26f),1.77f+1.72f*std::sin(phase*2.52f));
        if(t==17)strike(10,1.32f,2);else if(t%3==0)strike(2,1.13f,0);
      }else if(t==105){
        float best=-1;int stamp=999;
        for(int k=0;k<int(s.fighters.size());k++)if(enemy(f,s.fighters[k])){
          float hp=s.fighters[k].percent;int mark=f.f36.firstHit[k]?f.f36.firstHit[k]:998;
          if(hp>best||(hp==best&&mark<stamp)){best=hp;stamp=mark;f.f36.locked=k;}
        }
        f.f36.aimAt=f.f36.locked>=0?s.fighters[f.f36.locked].p:f.f36.startAt;
      }else if(t<=119){
        if(f.f36.locked>=0&&active(s.fighters[f.f36.locked]))f.f36.aimAt=s.fighters[f.f36.locked].p;
        f.p+=(f.f36.aimAt-f.p)/float(120-t);
        if(t==119)for(int k=0;k<int(s.fighters.size());k++)if(enemy(f,s.fighters[k])&&glm::distance(f.p,s.fighters[k].p)<1.61f)
          hit(s,i,k,{k==f.f36.locked?20.f:15.f,13,16,46},f.facing,Action::Signature);
      }else{
        f.p=f.f36.startAt+glm::vec2(0,(144-t)*.097f);
        if(t==139)strike(10,1.33f,9);
      }
    }
  }
  if(p.id=="f37"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Heavy&&v==1&&t<=7&&(t!=4||f.charge==0))f.protection=1;
    if(f.action==Action::Special){
      if(!v){
        if(t>=12&&t<36)f.f37.rushX=std::clamp(f.f37.rushX+in.x,-22,22);
        if(t==36&&in.special&&f.charge<52){++f.charge;--f.frame;f.f37.rushX=std::clamp(f.f37.rushX+in.x,-22,22);}
        if(t==40){
          Object o{};o.kind=Object::Kind::Pulse;o.prop=1;o.owner=i;o.source_profile=f.profile;o.life=5;
          o.p=f.p+glm::vec2(1.65f*f.facing+f.f37.rushX*.16f,.89f);o.radius=.82f+.01f*f.charge;
          o.impact={10+.25f*f.charge,6,10,27};s.objects.push_back(o);
        }
      }
      if(v==1&&t==21){
        Object o{};o.kind=Object::Kind::Pulse;o.prop=2;o.owner=i;o.source_profile=f.profile;o.life=19;
        o.p=f.p+glm::vec2(.68f*f.facing,.82f);o.v={13.f*f.facing,0};o.radius=.22f;o.impact={3,0,0,0};s.objects.push_back(o);f.v.x=-3.f*f.facing;
      }
      if(v==2&&t==20){
        Object o{};o.kind=Object::Kind::Pulse;o.prop=3;o.owner=i;o.source_profile=f.profile;o.life=77;
        o.p=f.p+glm::vec2(0,.81f);o.v={0,9};o.radius=.31f;o.impact={2.5f,0,0,0};s.objects.push_back(o);
      }
      if(v==2&&f.f37.mirror>0&&t-f.f37.mirror<=8)f.protection=1;
      if(v==2&&t==f.move.total-1&&!f.grounded)f.helpless=true;
      if(v==3&&t==19&&in.special)--f.frame;
      if(v==3&&f.frame>=7&&f.frame<=18)for(auto& other:s.fighters)if(enemy(f,other)&&!other.shield&&!other.stand&&!other.hang){
        float dx=(other.p.x-f.p.x)*f.facing;
        if(dx>1.05f&&dx<2.05f&&std::abs(other.p.y-f.p.y)<1.31f)other.p.x-=f.facing*std::min(.036f,dx-1.05f);
      }
    }
    if(f.action==Action::Signature){
      f.protection=2;f.f37.rushX=std::clamp(f.f37.rushX+in.x,-65,65);f.f37.rushY=std::clamp(f.f37.rushY+in.y,-30,30);
      constexpr int rain[]={51,75,99,123,147,171,194,217,240,263,286,308,330,352};
      if(f.f37.mirror<14&&t==rain[f.f37.mirror]){int j=f.f37.mirror++;
        Object o{};o.kind=Object::Kind::Pulse;o.prop=5;o.owner=i;o.source_profile=f.profile;o.life=60;
        o.p=f.p+glm::vec2((j%2?-1:1)*(2.8f+(j%5)*.68f),7.1f);
        auto& stage=s.arenas[s.arena].ground;
        float center=(stage.front().left+stage.back().right)*.5f;
        glm::vec2 focus(center+.1f*f.f37.rushX,ground_at(s.arenas[s.arena],center)+.78f+.12f*f.f37.rushY);
        o.v=glm::normalize(focus-o.p)*24.f;
        o.radius=.42f;o.impact={6.5f,3,5,33};s.objects.push_back(o);
      }
    }
  }
  if(p.id=="f39"){
    int t=f.frame;
    if(f.action==Action::Jab&&f.variant==2&&!f.f39.fin)f.move.active=f.move.total=t+60;
    if(f.action==Action::Throw&&f.variant!=3&&t==f.move.start-(f.variant?3:2)&&f.caught>=0){s.fighters[f.caught].percent+=4;f.dealt+=4;f.hits++;}
    if(f.action==Action::Special){
      if(!f.variant){
        if(t>=17&&!f.f39.spit&&f.caught<0)for(int k=0;k<int(s.fighters.size());k++){
          auto& b=s.fighters[k];float x=(b.p.x-f.p.x)*f.facing;
          if(!enemy(f,b)||x<-.07f||x>2.4f||std::abs(b.p.y-f.p.y)>1.17f)continue;
          if(x>1.12f)b.p.x-=.13f*f.facing;
          else if(hit(s,i,k,{},f.facing,Action::Grab)){f.f39.aim=t;break;}
        }
        if(f.caught>=0&&t>=f.f39.aim+4&&t<=f.f39.aim+17)f.protection=1;
        if(f.caught>=0&&t==f.f39.spit){int k=f.caught;release_grab(s,i);hit(s,i,k,{12,9,10,28},f.facing,Action::Throw);}
      }
      if(f.variant==2){
        if(t>=18&&t<=21)f.protection=1;
        if(f.f39.slam&&t==f.f39.slam+5)for(int side:{-1,1}){
          Object o{};o.kind=Object::Kind::Pulse;o.prop=2;o.owner=i;o.source_profile=f.profile;o.life=20;o.p=f.p+glm::vec2(.93f*side,.38f);
          o.v={side*8.f,0};o.radius=.32f;o.impact={5,4,7,41};o.touched=f.touched;s.objects.push_back(o);}
      }
    }
    if(f.action==Action::Signature){
      f.protection=2;
      if(t==18){f.f39.helmet=f.touched!=0;if(f.f39.helmet)f.touched&=-f.touched;if(!f.f39.helmet)f.move.total=52;}
      if(f.f39.helmet&&t>=18&&t<=105)for(int k=0;k<int(s.fighters.size());k++)if(f.touched&(1<<k)){
        auto& b=s.fighters[k];if(!active(b))continue;
        b.p=f.p+glm::vec2(1.75f*f.facing,.24f);b.stun=8;b.v=b.launch={};
        if(t>=25&&t<=80&&t%5==0)hit(s,i,k,{1.8f,0,0,0},f.facing,Action::Signature);
        if(t==90)hit(s,i,k,{20,0,0,0},f.facing,Action::Signature);
        if(t==105)hit(s,i,k,{10,14,16,40},f.facing,Action::Signature);
      }
    }
  }
  if(p.id=="f41"){
    if(f.action==Action::Throw&&(f.variant==0||f.variant==2)&&f.frame==f.move.start-1&&f.caught>=0){
      float d=5*f.f41.power;s.fighters[f.caught].percent+=d;f.dealt+=d;f.hits++;}
    if(f.action==Action::Special){
      if(f.variant==1){
        if(f.frame==9&&!f.f41.airPalm)for(int k=0;k<int(s.fighters.size());k++){
          auto& b=s.fighters[k];float x=(b.p.x-f.p.x)*f.facing;
          if(enemy(f,b)&&x>-.08f&&x<1.f&&std::abs(b.p.y-f.p.y)<.96f&&hit(s,i,k,{},f.facing,Action::Grab)){
            f.move={23,2,42,1.7f,{10,7,8,35}};break;}
        }
        if(f.frame==29&&f.caught>=0){int k=f.caught;release_grab(s,i);hit(s,i,k,{13,8,12,42},f.facing,Action::Throw);}
      }
      if(f.variant==3&&((!f.f41.counter&&f.frame==4)||(f.f41.counter&&f.frame<=17)))f.protection=1;
      if(f.variant==2&&f.frame>=73&&!f.grounded)f.helpless=true;
    }
    if(f.action==Action::Signature){
      int t=f.frame;f.protection=2;
      if(t>=30&&t<=110&&t%5==0)for(int k=0;k<int(s.fighters.size());k++){
        auto& b=s.fighters[k];float y=f.p.y+1-b.p.y;
        if(enemy(f,b)&&y>0&&std::abs(b.p.x-f.p.x-y*f.f41.aim/57.f)<1.11f)
          hit(s,i,k,t==110?Impact{11.5f,14,17,58}:Impact{.8f,0,0,0},f.facing,Action::Signature);
      }
    }
  }
  if(p.id=="f44"){
    if(f.action==Action::Special&&f.variant==0&&f.frame==16){
      Object o{};o.kind=Object::Kind::Pulse;o.prop=1;o.owner=i;o.source_profile=f.profile;o.life=36;
      o.p=f.p+glm::vec2(.98f*f.facing,.98f);o.v={13.8f*f.facing,0};o.radius=.41f;o.impact={6,4,5,38};s.objects.push_back(o);
    }
    if(f.action==Action::Special&&f.variant==3&&f.frame>=5&&f.frame<=8)f.protection=std::max(1,f.protection);
    if(f.action==Action::Throw&&f.variant!=3&&f.frame==f.move.start-1&&f.caught>=0){
      float d=f.variant==1?6:5;s.fighters[f.caught].percent+=d;f.dealt+=d;f.hits++;
    }
    if(f.action==Action::Special&&(f.variant==1||f.variant==2)&&f.frame>=f.move.total&&!f.grounded)f.helpless=true;
  }
  if(p.id=="f46"){
    if(f.frame==f.move.start){
      if(firing(f))emitEnergy(s,f,i,5);
      if(f.action==Action::Heavy&&!f.variant)emitEnergy(s,f,i,6);
      if(f.action==Action::Air&&f.variant>=3)emitEnergy(s,f,i,f.variant+4);
      if(f.action==Action::Tilt&&f.variant==1){f.grounded=false;f.v.y=8.3f;f.coyote=0;}
      if(f.action==Action::Tilt&&f.variant==2)f.v.x=8.5f*f.facing;
    }
    if((f.action==Action::Tilt&&f.variant==1&&f.frame>=5&&f.frame<=7)||(f.action==Action::Special&&f.variant==2&&f.frame>=7&&f.frame<=10))f.protection=std::max(1,f.protection);
    if(f.action==Action::Dash&&f.frame>=7&&f.frame<27)f.v.x=3.f*f.facing;
  }
  if(p.id=="f47" && f.action==Action::Signature && f.frame>=10 && f.frame<=50 && (f.frame-10)%8==0){
    int k=(f.frame-10)/8;
    Object o{};o.kind=Object::Kind::Pulse;o.prop=3;o.source_profile=f.profile;o.owner=i;o.overdrive=true;o.pose=k;
    o.p=f.p+glm::vec2(.75f*f.facing,.89f);o.life=72;o.radius=k==5?.74f:.49f;
    float hits[]={2,2.2f,2.5f,3,2.5f,12};o.impact=k==5?Impact{12,12,17,39}:Impact{hits[k],0,0,0};
    o.v={f.facing*(k==5?5.8f:9.4f+.48f*k),k==5?0.f:(k%2?1.f:-1.f)*(1.1f+.26f*k)};s.objects.push_back(o);
  }
  if(p.id=="f47" && f.action==Action::Throw && f.frame==f.move.start-2 && f.caught>=0 && f.variant<2){s.fighters[f.caught].percent+=3;f.dealt+=3;f.hits++;}
  if((p.id=="f79"||p.id=="f80")){
    const bool sun=p.id=="f80";
    int t=f.frame,v=f.variant;
    if(f.action==Action::Throw&&f.caught>=0&&(v==0&&t==10||v==1&&t==15||v==3&&t==20)){
      float value=v==0&&!sun?3.5f:v==3?4.f:3.f;
      s.fighters[f.caught].percent+=value;f.dealt+=value;++f.hits;cue(s,"hit_light");
    }
    if(f.action==Action::Special){
      if(v==3){
        if(t>=6&&t<=18)f.protection=1;
        if(t==12){const std::string to=sun?"f79":"f80";for(int k=0;k<int(s.profiles.size());++k)if(s.profiles[k].id==to){f.profile=k;break;}cue(s,"roll");}
      }else if(!v&&t>=(sun?5:10)){
        f.f79.tier=f.charge>=(sun?60:43)?2:f.charge>=21?1:0;
        if(sun&&((t>=7&&t<=12)||f.f79.tier==2&&(t<=12||t>=16&&t<=20)))f.protection=1;
        if(f.f79.tier){f.move.active=50;f.move.total=sun?72:f.f79.tier==2?74:66;}
        if(!sun)f.v.x=in.x*2.9f;
      }else if(v==1&&sun){
        if(t>=18&&t<=54){f.v.x=f.facing*8.4f;f.v.y=0;}
        if(t==55){f.v.x=0;f.helpless=!f.grounded;f.f79.landingCost=18;}
      }else if(v==1&&!sun&&t==16){
        Object o{};o.owner=i;o.source_profile=f.profile;o.prop=1;o.life=200;o.radius=1.04f;o.kind=Object::Kind::Pulse;
        o.p=f.p+glm::vec2(.73f*f.facing,1.02f);o.v={f.facing*(f.f79.extended?9.8f:6.4f),0};o.target=i;o.wait=f.f79.extended;
        f.f79.away=true;s.objects.push_back(o);
      }else if(v==2){
        if(t==f.move.start){f.v={f.facing*2.2f,sun?12.6f:13.5f};f.grounded=false;f.recovered=true;f.coyote=0;f.helpless=true;f.f79.landingCost=sun?15:54;}
        if(sun){
          if(t>=15&&t<=40&&(in.special||in.attack)){f.f79.dust=true;f.f79.landingCost=20;}
          if(!f.f79.dust&&t==40||f.f79.dust&&t>=41&&t<=45){
            Object o{};o.owner=i;o.source_profile=f.profile;o.prop=f.f79.dust?3:2;o.life=18;o.radius=.48f;o.kind=Object::Kind::Pulse;
            o.p=f.p+glm::vec2(.57f*f.facing,.65f);o.v={f.facing*(f.f79.dust?float(3+4*(t-41)):9.f),-17};
            o.impact={f.f79.dust?2.5f:2.f,f.f79.dust?4.f:0.f,3,45};s.objects.push_back(o);
          }
         }else{f.move.total=112;if(t>=41)f.v.y=-15;
          for(int j=0;j<int(s.fighters.size());++j)if((f.f79.locked&(1<<j))&&t<=41){
            auto& other=s.fighters[j];other.v=f.v;other.p=f.p+glm::vec2(.65f*f.facing,.04f);
            if(t==41&&enemy(f,other)&&hit(s,i,j,{5,0,0,0},f.facing,Action::Special)){
              other.v=f.v;other.launch={};other.stun=16;
            }
          }
        }
      }
    }
  }
  if(p.id=="f81"){
    int v=f.variant,t=f.frame,c=f.f81.code;
    if(f.action==Action::Tilt){
      if((c==13&&t<=8)||(c==14&&(t<=5||t>=12&&t<=19))||(c==15&&t>=4&&t<=9)||(!c&&v==2&&t>=13&&t<=15))f.protection=1;
    }
    if(f.action==Action::Jab&&t==1)f.v.x=3.11f*f.facing;
    if(f.action==Action::Air&&v==4&&t>=17&&t<=39)f.v.y=-12;
    if(f.action==Action::Throw){
      if(f.caught>=0){
        float val=c==16?(t==32?10.f:t==80?13.f:0.f):v==0&&(t==11||t==39)?5.f:v==3&&t==34?7.f:0.f;
        if(val){auto& b=s.fighters[f.caught];val*=f.f81.rage?1.1f:1.f;b.percent+=val;f.dealt+=val;++f.hits;cue(s,"hit_light");}
        if(v==2&&t==14)f.f81.locked=1<<f.caught;
        if(v==1&&c!=16&&t==45){
          float dmg=f.f81.rage?15.4f:14.f;s.fighters[f.caught].percent+=dmg;f.dealt+=dmg;++f.hits;cue(s,"hit_heavy");
          f.move.impact.damage=0;
        }
      }
      if(v==2&&t==40)for(int j=0;j<int(s.fighters.size());++j)if(f.f81.locked&(1<<j)&&glm::length(s.fighters[j].p-f.p)<3.1f)hit(s,i,j,{10,8,11,83},f.facing,Action::Throw);
    }
    if(f.action==Action::Special){
      if(v==0&&t<=27&&t>=5&&in.y)f.f81.aim=in.y;
      if(v==1){
        if(t>=6&&t<=9)f.protection=1;
        if(t>=16&&t<=22&&!f.f81.blocked)f.v.x=22*f.facing;
        else if(t==23||f.f81.blocked)f.v.x=0;
      }
      if(v==2&&t==12){f.v={2.8f*f.facing,13.64f};f.grounded=false;f.recovered=true;f.coyote=0;}
      if(v==3){
        if(c==21&&t<=3)f.protection=1;
        if(!f.f81.phase&&c>=20&&t==f.move.start+f.move.active)++f.f81.rageMiss;
        if(!f.f81.phase&&c<20&&t==16){
          f.f81.phase=3;f.move.start=23;f.move.active=4;f.move.reach=1.73f;f.move.impact={10,6,6,79};
          f.v={2.9f*f.facing,f.startedAir?2.2f:3.4f};f.grounded=false;f.coyote=0;
        }
        if(f.f81.phase==1&&f.caught>=0){
          f.protection=2;
          if(t==1){f.v={2.2f*f.facing,8.7f};f.grounded=false;f.coyote=0;}
          if(t>=15)f.v.y=-13;
          if(t>=15)for(int j=0;j<int(s.fighters.size());++j)if(j!=f.caught&&enemy(f,s.fighters[j])&&!(f.f81.locked&(1<<j))&&glm::length(s.fighters[j].p-f.p)<1.53f){
            if(hit(s,i,j,{c==21?18.f:c==20?15.f:10.f,6,8,45},f.facing,Action::Special))f.f81.locked|=1<<j;
          }
          if((t>15&&f.grounded)||t>=54){
            int j=f.caught;auto& b=s.fighters[j];release_grab(s,i);
            if(c>=20){float impact=c==21?13.f:11.5f;f.f81.rage=false;f.f81.spent=true;f.dealt+=impact;b.percent+=impact;++f.hits;}
            b.p=f.p+glm::vec2(.72f*f.facing,0);
            hit(s,i,j,{c==21?16.f:c==20?13.f:17.f,c>=20?12.f:9.f,13,69},f.facing,Action::Throw);
            f.f81.phase=2;f.move.total=t+40;
          }
        }
      }
    }
  }
  if(p.id=="f82"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Tilt&&!v&&!f.f82.stage&&t==13&&in.attack)f.move.impact={5.2f,2,1,47};
    if(f.action==Action::Heavy&&v==2&&t>=3&&t<=6)f.protection=1;
    if(f.action==Action::Throw&&v==1&&t>=11&&t<=31){
      if(t==11)f.f82.thrown=f.caught;
      for(int j=0;j<int(s.fighters.size());j++)if(j!=f.f82.thrown&&enemy(f,s.fighters[j])&&!(f.touched&(1<<j))&&glm::length(s.fighters[j].p-f.p)<1.65f)
        if(hit(s,i,j,{7.6f,6,7,53},-f.facing,Action::Throw))f.touched|=1<<j;
    }
    if(f.action==Action::Throw&&!v&&t==15&&f.caught>=0){s.fighters[f.caught].percent+=5;f.dealt+=5;++f.hits;cue(s,"hit_light");}
    if(f.action==Action::Air&&v==4&&t>=15&&t<=44)f.v.y=-13.8f;
    if(f.action==Action::Special){
      if(!v){
        if(t==(f.f82.magic==2?15:f.move.start))f.f82.spell=(f.f82.magic+1)%3;
        if((!f.f82.magic&&t>=14&&t<=15)||(f.f82.magic==2&&t>=13&&t<=14))
          for(auto& foe:s.fighters)if(enemy(f,foe)&&!foe.shield&&(foe.p.x-f.p.x)*f.facing>0&&glm::length(foe.p-f.p)<1.48f)foe.v.x=1.6f*f.facing;
        bool bolt=f.f82.magic==1&&(t==f.move.start||t==f.move.start+14||t==58);
        bool ice=f.f82.magic==2&&(t==15||t==18||t==20||t==23||t==25||t==28||t==30||t==33);
        if(bolt||ice||(!f.f82.magic&&t==16)){
          Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Pulse;o.prop=f.f82.magic+1;
          o.life=bolt?(f.startedAir&&t<58?25:24):ice?14:41;o.wait=bolt?(t<40?1:t<50?2:3):0;o.radius=bolt?.69f:ice?.44f:.35f;
          o.p=f.p+glm::vec2(f.facing*(bolt?(1.15f+(o.wait-1)*1.23f)*(f.startedAir?.83f:1.f):.61f),.92f);
          o.v={f.facing*(bolt?0.f:ice?8.6f:9.6f),ice?float(t%5-2)*1.13f:0.f};
          o.impact=bolt?Impact{5.2f,4,5,63}:ice?Impact{t==33?3.6f:2.4f,0,0,0}:Impact{5.6f,4,6,36};
          s.objects.push_back(o);
        }
      }else if(v==1){
        if(t==17){
          auto d=f.f82.stage?f.f82.dashDir:glm::vec2(f.facing,0);
          if(f.f82.stage&&f.f82.autoAim){float dist=8;for(auto& b:s.fighters)if(enemy(f,b)&&glm::length(b.p-f.p)<dist){d=b.p-f.p;dist=glm::length(d);}}
          if(glm::length(d)<.06f)d={f.facing*1.f,0};
          f.f82.dashDir=glm::normalize(d);if(std::abs(d.x)>.01f)f.facing=d.x>0?1:-1;
        }
        if(t>=17&&t<=27){f.v=f.f82.dashDir*14.5f;if(f.v.y>0)f.grounded=false;}
        else if(t==28||t<17&&f.f82.stage)f.v={};
        if(t>=28&&!f.grounded)f.helpless=true;
      }else if(v==2){
        if(t==9){f.v={2.2f*f.facing,11.3f};f.grounded=false;f.recovered=true;f.coyote=0;}
        if(t>=50)f.helpless=true;
      }else if(!f.f82.riposte&&(t==7||t==8))f.protection=1;
    }
  }
  if(p.id=="f53") {
    int t=f.frame-f.move.start;
    if(f.action==Action::Air && f.variant==1 && !t) {
      Object o{};o.owner=i;o.source_profile=f.profile;o.life=38;o.kind=Object::Kind::Spark;
      o.p=f.p+glm::vec2(.48f*f.facing,.55f);o.v={11.f*f.facing,0};o.radius=.51f;
      o.impact=f.move.impact;s.objects.push_back(o);f.v.x=-2*f.facing;
    }
    if(f.action==Action::Throw && (f.variant==1 || f.variant==2) && (t==4 || (t==8 && f.variant==2))) {
      auto& target=s.fighters[f.slope];
      if(active(target) && target.attacker==i && glm::length(target.p-f.p)<3.f) {
        if(s.on("percent")) target.percent+=3;
        ++f.hits;f.dealt+=3;cue(s,"hit_light");s.impact_point=target.p+glm::vec2(0,.73f);s.impact_time=5;
      }
    }
    if(f.action==Action::Throw && f.caught>=0 && t==-4 && !f.variant) {
      const float first=f.variant?3.f:4.f;
      if(s.on("percent")) s.fighters[f.caught].percent+=first;
      f.dealt+=first;f.move.impact.damage-=first;++f.hits;
    }
    if(f.action==Action::Special && f.variant==2 && f.option==2 && t>=0 && t<18 && in.x) f.v.x=6*in.x;
  }
  if (p.id=="f52") {
    int t=f.frame-f.move.start;
    if(f.action==Action::Signature && t>=0 && t<41 && t%4==0) {
      Object o{};o.owner=i;o.source_profile=f.profile;o.life=55;o.kind=Object::Kind::EdgeWave;
      o.p=f.p+glm::vec2(.61f*f.facing,.75f);o.v={14.f*f.facing,0};o.radius=.51f;
      o.impact={1.8f,t==40?9.f:0.f,t==40?13.f:0.f,39};o.overdrive=true;s.objects.push_back(o);
    }
    if(f.action==Action::Special && f.variant==2 && !f.option && t==12) f.v.y=-15;
    if(f.action==Action::Throw && f.caught>=0 && t==-4) {
      const float first=f.variant>=2?2.f:3.f;
      if(s.on("percent")) s.fighters[f.caught].percent+=first;
      f.dealt+=first;f.move.impact.damage-=first;++f.hits;
    }
  }
  if (p.id=="f51" && f.action==Action::Special) {
    const int t=f.frame-f.move.start;
    if ((f.variant==2 || f.variant==3) && !f.option && f.charge) ++f.charge;
    if (f.variant==0 && f.option==2 && t<0 && !f.reverse && in.x==-f.facing) {f.reverse=true;f.facing*=-1;}
    if (f.variant==2 && !f.option && t==13) f.v.y=-15;
    if (f.variant==3 && f.option!=2 && t==9) f.v.y=-12;
    if (f.variant==1 && f.option==2 && t==1 && f.touched) {
      f.v.y=6.8f;f.grounded=false;
    }
    if (f.variant==1 && f.option==2 && t==10) f.v.y=-12;
    if (f.variant==1 && f.option==2 && t==18 && f.caught>=0) {
      int target=f.caught;release_grab(s,i);
      hit(s,i,target,{18,8,12,67},f.facing,Action::Throw);
    }
    if (f.variant==1 && !f.option && f.touched) f.v.x=0;
  }
  if (p.id=="f51" && f.action==Action::Signature && f.touched && f.frame<49) {
    f.v.y=4.9f;f.grounded=false;
    for(int j=0;j<int(s.fighters.size());++j) if (f.touched & (1<<j)) {
      auto& b=s.fighters[j];
      if (b.stun && !b.shield) {b.grounded=false;b.v.y=f.v.y;}
    }
  }
  if (p.id=="f51" && f.action==Action::Throw && f.caught>=0 && f.frame==f.move.start-4 && (f.variant==1 || f.variant==3)) {
    const float first=f.variant==1?4.f:2.f;
    if(s.on("percent")) s.fighters[f.caught].percent+=first;
    f.dealt+=first;f.move.impact.damage-=first;++f.hits;
  }
  if (p.flutter) {
    int age=f.frame-f.move.start;
    if(f.action==Action::Special && f.variant==2 && age<0 && in.x)f.slope=in.x*f.facing;
    if(f.action==Action::Special && f.variant==1 && age>=0 && age<23){
      if(in.x)f.v.x=approach(f.v.x,in.x*10.f,1.42f);
      if(std::abs(f.v.x)>.7f)f.facing=f.v.x>0?1:-1;
    }
    if(f.action==Action::Special && f.variant==3 && !f.started_air && f.frame==7){
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(f.p-s.fighters[j].p)<1.12f)
        if(hit(s,i,j,{4,0,0,0},f.facing,Action::Special) && !s.fighters[j].shield && !flutter_armor(s.profiles[s.fighters[j].profile],s.fighters[j],4,Action::Special))s.fighters[j].stun=25;
    }
    bool tail=f.action==Action::Air && f.variant==2;
    bool kick=f.action==Action::Air && f.variant==4;
    if((tail || kick || f.action==Action::Signature) && age>0 && age<=(tail?10:kick?24:59)){
      for(int j=0;j<int(s.fighters.size());++j)if(f.power&(1<<j)){
        auto& b=s.fighters[j];if(!active(b) || b.shield || b.stand || b.held_by>=0)continue;
        b.v=b.launch={};b.stun=8;b.grounded=false;
        b.p=f.p+glm::vec2(f.facing*(tail?-.67f:kick?.35f:.92f),kick?-.44f:0.f);
      }
    }
    if(f.action==Action::Signature && age>=6)f.v.x=0;
    if (f.action==Action::Special && f.variant==3 && f.frame==4 && f.grounded) {
      f.v.y=6.3f; f.grounded=false; f.coyote=0;
    }
    if (f.action==Action::Signature && f.frame==f.move.start) f.v.x=8.4f*f.facing;
    if (f.flutter_left) {
      if (!in.jump || f.stun || f.grounded || f.action!=Action::Neutral) f.flutter_left=0;
      else { --f.flutter_left; f.v.y+=.22f; }
    }
  }
  if (f.action == Action::Dash && f.frame == f.move.start) f.v.x = f.facing * ((p.id=="f03"||p.id=="f79"||p.id=="f80")?3.4f:(p.id=="f81"||p.id=="f82")?6.4f:8.f);

  if (p.starfloat && f.action==Action::Special && f.variant==3 && f.frame==3 && f.grounded) {
    f.v.y=6.3f; f.grounded=false; f.coyote=0;
  }
  if (p.id=="f50" && f.action==Action::Special && f.variant==2 && (f.frame==8 || f.frame==20)) {
    glm::vec2 axis=glm::normalize(glm::vec2(float(in.x),in.x||in.y?float(in.y):1.f));
    f.v=axis*12.7f;
    Object o{};o.owner=i;o.source_profile=f.profile;o.kind=Object::Kind::Jet;
    o.life=14;o.radius=.85f;o.impact={2,1,2,55};o.p=f.p+glm::vec2(0,.69f);o.v=-axis*6.3f;
    s.objects.push_back(o);
  }
  if (p.id=="f50" && f.action==Action::Throw && f.caught>=0 && f.variant==0 && f.frame==8) {
    if (s.on("percent")) s.fighters[f.caught].percent+=3.5f;
    f.move.impact.damage=4.5f;f.dealt+=3.5f;++f.hits;cue(s,"hit_light");
  }
  if (p.id=="f22" && f.action==Action::Throw && f.caught>=0 && f.frame==f.move.start-4) {
    const float opening=f.variant==2?4.f:3.f;
    if (s.on("percent")) s.fighters[f.caught].percent+=opening;
    f.move.impact.damage=6.f-opening; f.dealt+=opening; ++f.hits; cue(s,"hit_light");
  }
  if (f.action == Action::Throw && f.frame == f.move.start && f.caught >= 0) {
    int target = f.caught;
    release_grab(s, i);
    bool thrown=false;
    if(p.id=="f69" && f.variant==1){
      const auto center=s.fighters[target].p;
      for(int j=0;j<int(s.fighters.size());++j){
        if(!enemy(f,s.fighters[j]) || glm::length(s.fighters[j].p-center)>1.17f)continue;
        bool connected=hit(s,i,j,f.move.impact,f.facing,j==target?Action::Throw:Action::Heavy);
        if(j==target)thrown=connected;
      }
    }else thrown=hit(s, i, target, f.move.impact, f.facing, Action::Throw);
    if(thrown && p.id=="f73" && f.variant==3){
      auto& buried=s.fighters[target];buried.stun=67;buried.hurt_pose=4;buried.grounded=true;buried.v=buried.launch={};buried.p.y=f.p.y;
    }
    if(thrown && p.id=="f76")f.dragon_time=1200;
    if(thrown && p.id=="f67" && f.variant==3){
      auto& buried=s.fighters[target];buried.stun=60;buried.hurt_pose=4;buried.grounded=true;buried.v=buried.launch={};buried.p.y=f.p.y;
    }
    if(thrown && p.id=="f64" && f.variant==0 && f.levin)
      s.fighters[target].ink_coat=std::min(100,int(s.fighters[target].ink_coat)+20);
    if(thrown && p.id=="f42"&&f.variant==3){auto& b=s.fighters[target];b.launch=b.v={};b.f42.buried=b.stun=33+int(b.percent*.5f);b.p.y=f.p.y;}
  }
  if(p.id=="f28"&&f.action==Action::Throw&&f.caught>=0){
    int t[]={12,0,13,13};float v[]={6,0,4,2};
    if(f.frame==t[f.variant]){auto& b=s.fighters[f.caught];b.percent+=v[f.variant];f.dealt+=v[f.variant];++f.hits;}
  }
  if(p.id=="f28e"&&f.action==Action::Throw&&f.caught>=0){
    int t[]={12,0,13,13};float v[]={6,0,4,2};
    if(f.frame==t[f.variant]){auto& b=s.fighters[f.caught];b.percent+=v[f.variant];f.dealt+=v[f.variant];++f.hits;}
  }
  if (f.action != Action::Neutral && f.frame >= f.move.total) {
    if(p.id=="f28"&&f.action==Action::Special&&f.variant==2&&!f.grounded)f.helpless=true;
    if(p.id=="f28e"&&f.action==Action::Special&&f.variant==2&&!f.grounded)f.helpless=true;
    release_grab(s, i);
    clear_move(f);
  }
  float speed = f.slow ? p.run * .56f : p.run;if(p.id=="f09"&&!f.grounded)speed*=.71f;if(p.id=="f12"&&!f.grounded)speed*=1.2f;if(p.tiger&&!f.grounded)speed*=.75f;if(p.bee&&!f.grounded)speed*=1.1f;
  if((p.id=="f79"||p.id=="f80")&&!f.grounded)speed*=.86f;
  if(p.id=="f03"&&!f.grounded)speed*=.86f;
  if(p.id=="f04e"&&!f.grounded)speed*=.931f;
  if(p.id=="f81"&&!f.grounded)speed*=.65f;
  if(p.id=="f82"&&!f.grounded)speed*=.86f;
  if(p.id=="c_orehagora"&&!f.grounded)speed*=6.82f/p.run;
  speed*=cth_speed(f);
  if(f.sky.wing)speed*=1.25f;
  if(f.haste)speed*=1.67f;
  if(f.art==1)speed*=1.45f;
  if(f.art==2)speed*=.65f;
  if (in.walk && !f.dash_frames && f.grounded) speed *= s.walk_scale;
  if (!f.grounded && std::abs(f.v.x)>p.run && in.move_x() == int(sign(f.v.x)) && f.jump_age < 55)
    speed += 1.8f;
  if(f.f47.breathing)speed*=f.grounded&&!in.walk?1.1f+.03f*f.f47.freshness:1.16f+.04f*f.f47.freshness;
  if(p.id=="f49" && !f.grounded)speed=p.run*(1.208f/2.464f);
  if(p.id=="f49" && f.grounded && in.walk && !f.dash_frames)speed=p.run*(1.386f/2.464f);
  if (f.shield) speed = 0;
  const bool mobile=p.id=="f46"&&(firing(f)||f.action==Action::Special&&f.variant==3&&f.frame<49);
  if(mobile)speed*=.71f;
  if (free || (mobile && (f.action!=Action::Special||in.special)) || !f.grounded && (f.action != Action::Dodge && !f.stun)) {
    f.v.x = approach(f.v.x, in.move_x() * speed, (p.id=="f03"?(f.grounded?(in.x?32.f:24.f):10.5f):p.id=="f04e"?(f.grounded?(in.x?30.5f:21.f):11.f):p.id=="f09"?(f.grounded?(!in.x?13.7f:34.f):8.4f):((p.id=="f79"||p.id=="f80")?(f.grounded?(in.x?32.f:24.f):10.5f):p.id=="f81"?(f.grounded?(in.x?32.f:24.f):10.5f):p.id=="f82"?(f.grounded?(in.x?32.f:24.f):10.5f):f.grounded ? 35.f : p.id=="f12"?19.f: 13.f)) * dt);
  } else {
    f.v.x = approach(f.v.x, 0, (f.grounded ? 15.f*(f.f47.breathing?1.10f+.03f*f.f47.freshness:1.f) : 2.f) * dt);
  }
  if (f.action == Action::Climb && f.variant) f.v.x = f.facing * (f.frame < 15 ? 3.3f : 0);
  if (!f.grounded) {
    const bool aiming_down=(f.action==Action::Special&&f.frame==1&&(p.id=="f03"||p.id=="f79"||p.id=="f80"||p.id=="f81"||p.id=="f82"||(p.id=="f04e"&&f.variant==3)))||(p.articulated() && f.action==Action::Air && f.variant==4 && f.frame==1);
    const bool fall_lock=(p.id=="f12"&&f.action==Action::Special&&(f.variant==1||(f.variant==3&&f.frame==1)))||((p.id=="f17"||p.id=="f24")&&f.action==Action::Special&&f.variant==2);
    if (!fall_lock && !aiming_down && s.on("fast_fall") && f.v.y <= 0 && in.move_y() < 0 && f.prev.move_y() >= 0) f.v.y = -15;
    const float breath=f.f47.breathing?1.16f+.04f*f.f47.freshness:1.f;
    float fall_cap=-15.f*breath,pull=gravity*breath;if(p.tiger&&f.v.y<0){pull*=1.35f;fall_cap*=1.35f;}if(p.bee&&f.v.y<0){pull*=.8f;fall_cap*=.8f;}
    if(p.id=="f04e"){if(f.v.y>-11.f)fall_cap=-10.85f;pull*=.92f;}
    if(p.id=="f09"&&!f.stun){if(f.v.y>-10.f)fall_cap=-8.2f;if(f.v.y<0)pull=18.4f;}
    if(p.id=="f12"&&!f.stun&&f.v.y<0)pull=14.5f;
    if(p.id=="f82"&&!f.stun)pull*=.72f;
    f.v.y = std::max(fall_cap, f.v.y - pull * dt);
    if(p.id=="f13"){
      if(f.flutter_left>0 && !f.stun && (f.action==Action::Neutral || f.action==Action::Air)){
        f.v.y=0;if(!--f.flutter_left)f.flutter_left=-1;
      }
      if(f.action==Action::Special && f.variant==2 && f.frame>=32 && !f.option)f.v.y=std::max(f.v.y,-1.89f);
    }
    if (p.starfloat && f.action==Action::Neutral && !f.stun && in.jump && f.air_jumps<p.jumps && in.y>=0)
      f.v.y=std::max(-3.2f,f.v.y);
  }
  if(f.f82.floatJump>0){
    if((f.action==Action::Special&&f.variant==2)||(f.action==Action::Air&&f.variant==4)||in.y<0)f.f82.floatJump=0;
    else{--f.f82.floatJump;f.v.y+=.69f;}
  }
  if(p.id=="f09"&&f.action==Action::Signature)f.v={};
  if(p.id=="f12"&&f.action==Action::Special&&!f.variant&&f.frame>=15&&!f.f12.bounced){
    if(f.frame<15+f.move.active){
      if(in.x==-f.facing){if(++f.f12.reversal==6){f.facing=-f.facing;f.f12.reversal=0;f.touched=0;}}
      else f.f12.reversal=0;
      if(f.grounded)for(auto& floor:a.ground)if(over(floor,f.p.x)){
        float slope=(floor.y-floor.end_y)*f.facing/std::max(.01f,floor.right-floor.left);
        f.f12.rollSpeed=std::clamp(f.f12.rollSpeed+slope*.62f,6.f,19.25f);break;
      }
      f.v.x=f.facing*f.f12.rollSpeed*(1-f.f12.reversal*.17f);
    }else f.v.x*=.78f;
  }
  if(p.id=="f12"&&f.action==Action::Special&&f.variant==1&&f.frame>=13&&f.frame<=28&&!f.grounded)f.v.y=std::max(-3.4f,f.v.y);
  if(p.id=="f12"&&f.action==Action::Signature)f.v={};
  if(f.f13e.hover>0){f.f13e.hover--;f.v.y=0;}
  if(f.f13e.open)f.v.y=std::max(f.v.y,-2.15f);
  if(p.id=="f17"&&f.action==Action::Special&&f.variant==2&&f.frame>=17&&f.frame<=34)f.v={};
  if(p.id=="f36"&&f.action==Action::Special){
    if(f.variant==1){
      if(f.caught>=0)f.v={};
      else if(f.frame>=5&&f.frame<36&&f.f36.branch<2)f.v.x=f.facing*f.f36.drift;
    }
    if(f.variant==2){
      if(f.frame<8&&!f.grounded)f.v.y=std::max(-1.1f,f.v.y);
      if(f.f36.boost==1&&f.frame<=35){
        f.f36.drift=std::clamp(f.f36.drift+.074f*in.x,-1.96f,1.96f);
        float power=7.3f+.15f*f.charge;
        f.v=glm::vec2(std::sin(f.f36.drift),std::cos(f.f36.drift))*power;
      }
    }
  }
  if(p.id=="f36"&&f.action==Action::Signature)f.v={};
  if(p.id=="f37"&&f.action==Action::Special&&f.variant==2){
    if(f.f37.mirror>0&&f.frame-f.f37.mirror<30){f.v=glm::vec2(f.f37.rushX,f.f37.rushY)*.01f;f.grounded=false;}
    else if(!f.f37.mirror&&f.frame<97)f.v={};
  }
  if(p.id=="f37"&&f.action==Action::Signature)f.v={};
  if(p.id=="f19"&&f.action==Action::Special){
    if(f.variant==2&&f.frame>=8&&f.frame<=35)f.v=(f.frame<=15||(f.f19.leg==2&&f.frame>=25&&f.frame<=32))?f.f19.vector*24.f:glm::vec2(0);
    if(f.variant==1&&f.frame>=17&&f.frame<=52&&!f.touched)f.v.y=std::max(-1.6f,f.v.y);
  }
  if(p.id=="f24"&&!f.grounded){
    if(f.action==Action::Special&&f.variant==2&&f.frame>=9&&f.frame<=19)f.v={};
    else if(f.v.y<-5.2f&&f.v.y>-14.f)f.v.y=-5.2f;
  }
  if(p.id=="f26"){
    int t=f.frame,v=f.variant;
    auto emit=[&](int kind,glm::vec2 pos,glm::vec2 speed,int life,Impact data,float size){
      Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.prop=kind;o.owner=i;o.p=f.p+pos;o.v=speed;o.impact=data;o.life=life;o.radius=size;s.objects.push_back(o);
    };
    if(f.action==Action::Special){
      if(v==0){
        if(t==18){
          ++f.f26.pan;f.touched=0;float vx=in.x*f.facing>0?6.3f:in.x?1.6f:4.1f;
          emit(1,{f.facing*.95f,.81f},{f.facing*vx,(in.x*f.facing>0?2.64f:in.x?5.45f:4.f)+(random(s)%4)*.27f},63,{5,4,4,57},.26f);
        }
        if(t==49&&f.f26.pan<5&&in.special)f.frame=17;
      }
      if(v==1&&t==16&&f.f26.digit==1)f.percent+=12;
      if(v==2){
        if(t>=5&&t<=13)f.protection=1;
        if(t==3){f.grounded=false;f.v.y=15.8f;f.recovered=true;f.coyote=0;}
        if(t>=37){f.v.y=std::max(-2.16f,f.v.y);if(t==300)f.frame=110;}
      }
      if(v==3){
        if(f.f26.spill&&t==2){f.f26.oil=0;f.f26.liquid=0;}
        if(!f.f26.spill&&in.special&&t>=30&&t==f.move.total-13)f.move.total+=33;
      }
    }
    if(f.action==Action::Air){
      if(v==1&&t==14)emit(2,{f.facing*1.03f,.88f},{f.facing*.24f,-2.85f},38,{12,7,11,64},.33f);
      if(v==3&&t==9)emit(3,{0,1.04f},{0,2.3f},34,{1.8f,0,0,0},1.17f);
      if(v==4){if(t<=11)f.v.y=.08f;else if(t<=38)f.v.y=-13.2f;}
    }
    if(f.action==Action::Heavy&&v==1&&t>=21&&t<=25)f.protection=1;
    if(f.action==Action::Signature){
      f.protection=2;f.v=f.launch={};f.grounded=false;
      if(t<12)f.p.x=f.f26.home.x-f.facing*.063f*t;
      else if(t<91){
        if(in.special||in.attack)f.f26.stretch=9;else if(f.f26.stretch)--f.f26.stretch;
        f.p.x+=f.facing*(a.horizontal*2+.8f)/79;
        f.p.y=std::clamp(f.p.y+in.y*.14f,-1.8f,5.f);
        if(f.p.x*f.facing>a.horizontal-.28f)f.p.x=f.facing*(a.horizontal-.28f);
        for(int j=0;j<int(s.fighters.size());j++){
          auto& b=s.fighters[j];if(!enemy(f,b))continue;
          auto gap=b.p-f.p;int bit=1<<j;
          if(f.f26.load&bit){
            float dest=f.p.x+f.facing*1.15f,stop=-999,slope=0;
            for(auto& floor:floors){
              if(!over(floor,dest))continue;
              float top=floor_at(floor,dest);
              if(b.p.y>=top-.045f&&f.p.y<top&&top>stop){
                stop=top;slope=(floor.end_y-floor.y)/std::max(.01f,floor.right-floor.left);
              }
            }
            if(stop>-900){
              b.p={dest,stop};
              if(f.p.y<stop-.44f){f.f26.load&=~bit;b.held_by=-1;
                float normal=90+std::atan(slope)*57.29578f;
                hit(s,i,j,{30,9,12,normal},1,Action::Signature);}
              continue;
            }
            b.p=f.p+glm::vec2(f.facing*1.15f,0);b.damage_at=s.ticks;b.attacker=i;b.v=b.launch={};
            if(t%12==0){b.percent+=4.9f;f.dealt+=4.9f;f.hits++;}
          }else if(!(f.touched&bit)&&std::abs(gap.y)<1.54f){
            float dx=gap.x*f.facing;
            if(dx>=.75f&&dx<(f.f26.stretch?3.18f:1.86f)&&gap.y<.68f){
              if(hit(s,i,j,{4.9f,0,0,0},f.facing,Action::Signature)&&!b.shield){f.f26.load|=bit;b.held_by=i;f.touched|=bit;}
            }else if(std::abs(dx)<.85f&&hit(s,i,j,{15,8,11,42},f.facing,Action::Signature))f.touched|=bit;
          }
        }
      }else{
        for(auto& b:s.fighters)if(b.held_by==i)b.held_by=-1;
        f.f26.load=0;f.p=f.f26.home;
      }
      return;
    }
  }
  if(p.id=="f28"&&f.action==Action::Special){
    auto& k=f.f28;int t=f.frame;
    if(f.variant==1){
      if(t>=f.move.start&&t<=35&&!k.swing){
        f.v={f.facing*(f.startedAir?9.25f:11.15f),f.startedAir?.65f:0.f};
        for(auto& b:s.fighters)if(enemy(f,b)&&(b.p.x-f.p.x)*f.facing>=-.12f&&(b.p.x-f.p.x)*f.facing<1.21f&&std::abs(b.p.y-f.p.y)<1.17f){
          k.swing=t+2;f.move.total=k.swing+(f.startedAir?51:49);f.v.x=0;break;
        }
      }
      if(t==35&&!k.swing)k.swing=37;
      if(k.swing&&t>=k.swing&&t<k.swing+4){f.grounded=false;f.v.y=3.1f;}
    }
    if(f.variant==2){
      if(t<=19&&t>=(f.startedAir?15:9))f.protection=1;
      if(t<15){if(in.x||in.y){k.rushX=in.x;k.rushY=in.y;}f.v={};}
      if(t>=15&&t<40){
        if(k.rushY<0)k.rushY=0;
        if(!k.rushY&&!k.rushX)k.rushY=1;
        if(t==15&&!k.rushY&&f.grounded)f.p.y+=.08f;
        f.recovered=true;f.grounded=false;f.coyote=0;
        f.v=glm::normalize(glm::vec2(k.rushX,k.rushY))*(t<33?15.f:8.f);
        if(t==39)f.v*=.28f;
      }
    }
    if(f.variant==3&&!k.mirror&&t>=7&&t<=f.move.total-18&&(t-7)%4==0){
      for(auto& b:s.fighters)if(enemy(f,b)&&std::abs(b.p.y-f.p.y)<1.1f*orbsize(t)&&std::abs(b.p.x-f.p.x)<1.56f*orbsize(t)){
        b.v.x+=(b.p.x<f.p.x?-1:1)*1.65f;
      }
    }
    if(f.variant==3&&!k.mirror&&in.special&&t>=25&&t<107)f.move.total=t+18;
  }
  if(p.id=="f28e"&&f.action==Action::Special){
    auto& k=f.f28e;int t=f.frame;
    if(f.variant==1){
      if(t>=f.move.start&&t<=35&&!k.swing){
        f.v={f.facing*(f.startedAir?9.25f:11.15f),f.startedAir?.65f:0.f};
        for(auto& b:s.fighters)if(enemy(f,b)&&(b.p.x-f.p.x)*f.facing>=-.12f&&(b.p.x-f.p.x)*f.facing<1.21f&&std::abs(b.p.y-f.p.y)<1.17f){
          k.swing=t+2;f.move.total=k.swing+(f.startedAir?51:49);f.v.x=0;break;
        }
      }
      if(t==35&&!k.swing)k.swing=37;
      if(k.swing&&t>=k.swing&&t<k.swing+4){f.grounded=false;f.v.y=3.1f;}
    }
    if(f.variant==2){
      if(t<=19&&t>=(f.startedAir?15:9))f.protection=1;
      if(t<15){if(in.x||in.y){k.rushX=in.x;k.rushY=in.y;}f.v={};}
      if(t>=15&&t<40){
        if(k.rushY<0)k.rushY=0;
        if(!k.rushY&&!k.rushX)k.rushY=1;
        if(t==15&&!k.rushY&&f.grounded)f.p.y+=.08f;
        f.recovered=true;f.grounded=false;f.coyote=0;
        f.v=glm::normalize(glm::vec2(k.rushX,k.rushY))*(t<33?15.f:8.f);
        if(t==39)f.v*=.28f;
      }
    }
    if(f.variant==3&&!k.mirror&&t>=7&&t<=f.move.total-18&&(t-7)%4==0){
      for(auto& b:s.fighters)if(enemy(f,b)&&std::abs(b.p.y-f.p.y)<1.1f*orbsize(t)&&std::abs(b.p.x-f.p.x)<1.56f*orbsize(t)){
        b.v.x+=(b.p.x<f.p.x?-1:1)*1.65f;
      }
    }
    if(f.variant==3&&!k.mirror&&in.special&&t>=25&&t<107)f.move.total=t+18;
  }
  if(p.id=="f39"&&f.action==Action::Special){
    if(f.variant==2&&!f.f39.slam){
      f.grounded=false;f.v.x=in.x*4.6f;
      f.v.y=f.frame<=17?.2f:f.frame<=51?10.6f:f.frame<69?.12f:-19.f;
    }
    if(f.variant==3&&!f.f39.released)f.v.x=in.x*2.4f;
    if(!f.variant&&f.caught>=0){if(in.x)f.facing=in.x;f.v.x=in.x*2.25f;}
  }
  if(p.id=="f41"){
    if(f.action==Action::Special&&f.variant==2){
      if(f.frame<22)f.v={0,.12f};
      else if(f.frame<=46)f.v=f.f41.steer*((3.05f+3.f*f.f41.power)*(13.4f/6.05f));
      else if(f.frame==47)f.v*=.2f;
    }
    if(f.action==Action::Air&&f.variant==4&&f.frame<=11)f.v.y=0;
    if(f.action==Action::Signature){
      f.grounded=false;
      if(f.frame<=20)f.v=(glm::vec2(0,3.3f)-f.p)*(60.f/(21-f.frame));else f.v={0,f.frame<112?0.f:-8.f};
    }
  }
  if(p.id=="f42"){
    if(f.action==Action::Special&&f.variant==1&&f.frame>=13&&f.frame<=44+f.f42.extend)f.v.x=in.x*3.7f;
    if(f.action==Action::Special&&f.variant==2){
      if(!f.startedAir&&f.frame>=2&&f.frame<=4)f.protection=1;
      if(f.f42.fuel&&(f.frame==1||in.special||in.y>0)){
        --f.f42.fuel;f.v.y=std::clamp(f.v.y+.95f,3.5f,5.65f);f.v.x=in.x*5.2f;
      }
      if(f.frame==24&&f.f42.fuel&&(in.special||in.y>0))f.move.total=f.frame+150;
    }
    if(f.action==Action::Air&&f.variant==2&&f.frame==19)f.v.x+=f.facing*3.5f;
    if(f.action==Action::Throw&&f.variant==2&&f.frame<=58){
      f.grounded=false;f.v.y=f.frame<=29?6.2f:-6.2f;
    }
  }
  if(p.id=="f44"&&f.action==Action::Special){
    if(f.variant==1){
      if(f.frame>=18&&f.frame<=20)f.v={f.facing*53.f,19.f+f.f44.rushY*10.f};
      else if(f.frame==21)f.v={1.4f*f.facing,1.2f};
      else if(f.frame<18&&!f.grounded)f.v.y=std::max(-1.f,f.v.y);
    }
    if(f.variant==2){
      if(f.frame>=18&&f.frame<=37)f.v=glm::normalize(glm::vec2(float(f.f44.rushX),float(f.f44.rushY)))*(f.f44.rushY==1&&!f.f44.rushX?14.5f:12.5f);
      else if(f.frame==38)f.v*=.23f;
      else if(f.frame<18&&!f.grounded)f.v.y=std::max(-.5f,f.v.y);
    }
  }
  const float launch_speed = glm::length(f.launch);
  if (launch_speed > 0) {
    if (s.on("launch_steering") && f.stun > launch_stun(launch_speed) - 8 && (in.x || in.y)) {
      const float current = std::atan2(f.launch.y, f.launch.x);
      const float target = std::atan2(float(in.y), float(in.x));
      const float turn = std::clamp(std::remainder(target - current, 6.2831853f), -.02618f, .02618f);
      f.launch = launch_speed * glm::vec2(std::cos(current + turn), std::sin(current + turn));
    }
    f.launch *= std::max(0.f, launch_speed - .4f) / launch_speed;
  }
  const int gust_phase=s.ticks%600;
  if (s.rules.hazards && a.hazard==5 && s.sudden<0 && gust_phase>=73 && gust_phase<163 &&
      std::abs(f.p.x)<3.f && !f.protection) {
    f.v.x=std::min(f.v.x+a.gust*dt,p.run+2.f);
    f.hazard_hit=true;
  }
  if(p.id=="c_orehagora")ore_motion(s,i,in);
  if(p.id=="c_ctho")cth_motion(s,i,in);
  if(p.id=="c_ladylimee")lim_motion(s,i,in);
  if(p.lean_window())teq_motion(s,i,in);
  if(p.scarf_pin())boni_motion(s,i,in);
  if(p.companion())pvs_motion(s,i,in);
  if(p.tiger)tiger_motion(s,i,in);
  if(p.bee)bee_motion(s,i,in);
  if(p.fortune)kei_motion(s,i,in);
  auto prev = f.p;
  if (f.grounded) {
    for (std::size_t k = 0; k < old_floors.size(); k++) {
      const auto& old = old_floors[k];
      if (!over(old, f.p.x) || std::abs(f.p.y - floor_at(old, f.p.x)) > .07f) continue;
      f.p.x += floors[k].left - old.left;
      f.p.y += floors[k].y - old.y;
      prev = f.p;
      break;
    }
  }
  f.p += (f.v + f.launch) * dt;
  const bool was_grounded = f.grounded;
  float top = -1000.f;
  for (const auto& floor : floors) {
    if (!over(floor, f.p.x) || f.v.y + f.launch.y > .1f) continue;
    if(p.id=="f39"&&f.action==Action::Special&&f.variant==2&&!f.f39.slam&&f.frame>=69&&in.y<0&&floor_at(floor,f.p.x)>ground_at(a,f.p.x)+.1f)continue;
    float y = floor_at(floor, f.p.x);
    float prior = floor_at(floor, prev.x);
    if(p.id=="f52" && f.action==Action::Special && f.variant==2 && !f.option &&
       f.frame>=f.move.start+12 && in.y<0 && y>ground_at(a,f.p.x)+.2f &&
       prev.y>=prior-.03f && f.p.y<=y+.02f) {
      if(f.slope>=0) {f.slope=-f.frame;f.touched=0;}
      continue;
    }
    if ((over(floor, prev.x) && was_grounded && std::abs(prev.y - prior) < .08f) ||
        (prev.y >= prior - .03f && f.p.y <= y + .02f) ||
        (was_grounded && floor.left >= a.ground.front().left && floor.right <= a.ground.back().right && std::abs(prev.y - y) <= .61f && std::abs(y - ground_at(a, f.p.x)) < .01f))
      top = std::max(top, y);
  }
  f.grounded = top > -900;
  f.offstage = !f.grounded && (f.p.x < a.ground.front().left || f.p.x > a.ground.back().right || f.p.y < -.65f) ? f.offstage + 1 : 0;
  if (f.grounded) {
    f.f34.lifted=false;f.p.y = top; f.v.y = 0; f.air_jumps = p.jumps + int(f.sky.wing); f.recovered = f.dodge_spent = false; f.regrabs = 0;
    if (!was_grounded) {
      if(p.id=="f49" && f.action==Action::Dodge){
        f.protection=0;f.stun=f.variant==2?10:std::clamp(11+f.frame/5,11,19);clear_move(f);
      }
      if(p.id=="f49" && f.action==Action::Special && f.variant==1 && f.f49.fromAir){f.move.total+=7;f.f49.fromAir=false;}
      if(p.id=="f49" && f.stun && glm::length(f.launch)>8.f){
        if(f.f49.techWindow){
          f.f49.techWindow=f.stun=0;f.protection=15;f.launch={};begin(f,Action::TechRoll,{0,0,26,0,{}});f.v.x=6.5f*in.x;
        }else{f.f49.prone=32;f.stun=32;f.launch={};}
      }
      f.landing = 7;
      if(p.id=="f69" && f.action==Action::Special && f.variant==2 && f.frame>=f.move.start+20){
        f.slope=f.frame;f.touched=0;f.v.x=0;f.move.total=f.frame+23;
      }
      if(p.id=="f58"){
        f.ejected=false;
        if(f.action==Action::Air && (f.variant==1 || f.variant==4) && f.frame>=f.move.start && f.frame<f.move.start+f.move.active+4) {
          for(int j=0;j<int(s.fighters.size());++j) {
            auto& target=s.fighters[j];
            if(enemy(f,target) && glm::length(target.p-f.p)<1.2f)
              hit(s,i,j,{2,4,7,58},target.p.x>=f.p.x?1:-1);
          }
        }
      }
      if(p.id=="f16" && f.action==Action::Air && f.variant==4 && f.frame>=15){
        f.option=16;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.51f)
          hit(s,i,j,{2,5,8,62},f.facing,Action::Air);
      }
      if(p.id=="f14"){
        bool crush=f.action==Action::Special && f.variant==3 && f.frame>=27 && !f.option;
        bool brush=f.action==Action::Air && f.variant==4 && f.frame>=10;
        if(crush || brush){
          f.option=1;
          for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
            auto gap=glm::abs(s.fighters[j].p-f.p);
            if(gap.y<1.31f && gap.x<1.73f)hit(s,i,j,{crush?11.f:2.f,6,8,63},f.facing,Action::Air);
          }
        }
      }
      if(p.id=="f11" && f.action==Action::Special && f.variant==3 && f.started_air && f.frame>=8 && f.frame<=30 && !f.option){
        f.option=1;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto gap=glm::abs(s.fighters[j].p-f.p);
          if(gap.y<1.21f && gap.x<1.46f)hit(s,i,j,{9,5,8,59},f.facing,Action::Special);
        }
      }
      if(p.id=="f08" && f.action==Action::Air && (f.variant==2 || f.variant==4) && f.frame>=10 && f.frame<36){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto gap=glm::abs(s.fighters[j].p-f.p);
          if(gap.y<1.24f && gap.x<1.22f)hit(s,i,j,{4,5,7,61},f.facing,Action::Air);
        }
      }
      if(p.id=="f43" && f.action==Action::Air && f.variant==4 && f.frame>=10){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.61f)
          hit(s,i,j,{5,5,7,58},f.facing,Action::Air);
      }
      if(p.id=="f29" && f.action==Action::Air && f.variant==4 && f.frame>=10){
        f.option=16;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.55f)
          hit(s,i,j,{5.5f,5,7,58},f.facing,Action::Air);
      }
      if(p.id=="f23" && f.action==Action::Special && f.variant==3 && f.started_air && f.frame>=12){
        f.option=23;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.45f)
          hit(s,i,j,{8,5,7,58},f.facing,Action::Special);
      }
      if(p.id=="f20" && f.action==Action::Air && f.variant==1 && f.frame>=8 && f.frame<36){
        f.option=20;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.36f)
          hit(s,i,j,{3,5,7,61},f.facing,Action::Air);
      }
      if(p.id=="f07" && f.action==Action::Air && (f.variant==1 || f.variant==4) && f.frame>=10 && f.frame<36){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto gap=glm::abs(s.fighters[j].p-f.p);
          if(gap.y<1.24f && gap.x<1.22f)hit(s,i,j,{f.variant==1?2.f:1.f,5,7,61},f.facing,Action::Air);
        }
      }
      if(p.starfloat){
        bool drill=f.action==Action::Air && f.variant==4 && f.frame>=10;
        bool cutter=f.action==Action::Special && f.variant==2 && f.frame>=25;
        bool stone=f.action==Action::Special && f.variant==3 && f.frame>=16 && !f.option;
        bool drop=f.action==Action::Throw && f.variant==2 && f.frame>=15;
        if(drill || stone || cutter || drop){
          if(stone)f.option=1;
          for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
            auto& b=s.fighters[j];float x=std::abs(b.p.x-f.p.x);
            if(std::abs(b.p.y-f.p.y)>1.24f || x>(stone?1.98f:1.22f))continue;
            if(hit(s,i,j,{drill?2.f:cutter?5.f:drop?7.f:x<1.06f?18.f:14.f,7,11,65},b.p.x>=f.p.x?1:-1,Action::Air))f.power|=1<<j;
          }
          if(cutter){
            Object wave{};wave.kind=Object::Kind::CutWave;wave.source_profile=f.profile;wave.owner=i;
            wave.p=f.p+glm::vec2(.65f*f.facing,.31f);wave.v.x=f.facing*8.64f;wave.life=38;
            wave.touched=uint8_t(f.power);wave.radius=.48f;wave.impact={6,5,9,39};s.objects.push_back(wave);
          }
        }
      }
      if(p.flutter && f.action==Action::Special && f.variant==3 && f.frame>=17 && !f.option){
        f.option=1;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.35f)
          if(hit(s,i,j,{f.started_air?12.f:15.f,8,12,72},s.fighters[j].p.x<f.p.x?-1:1,Action::Special))f.power|=1<<j;
        for(int side:{-1,1}){
          Object star{};star.owner=i;star.source_profile=f.profile;star.kind=Object::Kind::PoundStar;
          star.life=19;star.radius=.44f;star.p=f.p+glm::vec2(.58f*side,.35f);star.v={6.5f*side,1.63f};
          star.impact={4,4,6,40};star.touched=uint8_t(f.power);s.objects.push_back(star);
        }
        s.shake=5;cue(s,"hit_heavy");
      }
      if(p.id=="f57" && f.action==Action::Special && f.variant==1) f.slope=f.frame;
      if(p.id=="f52" && f.action==Action::Special && ((f.variant==2 && !f.option) || (f.variant==3 && f.option==2))) {
        f.slope=f.frame;
        f.touched=0;
      }
      if (p.id=="f51" && f.action==Action::Special && !f.option && f.variant>=2 &&
          f.frame>f.move.start+8 && !f.charge) f.charge=1;
      f.motion_ticks = 0;
      if (f.below) ++f.returns, f.below = false;
      if(p.id=="f65" && f.action==Action::Special && f.variant==2 && f.option==3 && !f.levin && f.frame>=f.move.start){
        f.levin=true;f.move.active=0;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.84f)
          hit(s,i,j,{5,6,9,66},f.facing,Action::Special);
      }
      if(p.id=="f64" && f.action==Action::Special && f.variant==2 && f.frame>f.move.start){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.68f)
          hit(s,i,j,{8,7,9,68},f.facing,Action::Special);
      }
      if(p.id=="f63"){
        if(((f.action==Action::Air && f.variant==4) || (f.action==Action::Special && f.variant==1 && f.reverse && f.started_air)) && f.frame>=f.move.start){
          for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.52f)
            hit(s,i,j,{5,6,10,62},f.facing,Action::Air);
        }
        if(f.stored_light)f.stun=std::max(f.stun,8+f.stored_light);
        f.stored_light=f.skid=0;f.ejected=false;
      }
      if(p.mario && f.action==Action::Air && f.variant==4 && f.frame>=f.move.start){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.38f)
          hit(s,i,j,{2,4,7,62},f.facing,Action::Air);
      }
      if(p.id=="f78" && f.action==Action::Air && f.variant==4 && f.frame>=f.move.start){
        f.sky.flash=9;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])){
          auto d=s.fighters[j].p-f.p;
          if(std::abs(d.x)<1.76f && d.y>-.74f && d.y<1.2f)
            hit(s,i,j,{std::abs(d.x)<.67f?7.f:5.f,6,9,65},f.facing,Action::Air);
        }
      }
      if(p.id=="f76" && f.action==Action::Air && f.variant==4 && f.frame>=f.move.start){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.52f)
          hit(s,i,j,{3,6,8,61},f.facing,Action::Air);
      }
      if(p.id=="f75" && f.action==Action::Air && !f.variant && f.frame>=f.move.start){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.47f)
          hit(s,i,j,{1,5,6,61},f.facing,Action::Air);
      }
      if(p.id=="f73" && f.action==Action::Air && f.variant==4 && f.frame>=f.move.start){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.56f)
          hit(s,i,j,{2,5,7,60},f.facing,Action::Air);
      }
      if(p.id=="f62" && f.action==Action::Air && f.variant==4 && f.frame>=f.move.start){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.55f)
          hit(s,i,j,{3,6,8,62},f.facing,Action::Air);
      }
      if(p.id=="f61" && f.action==Action::Special && f.variant==2 && f.option){
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && glm::length(s.fighters[j].p-f.p)<1.76f)
          hit(s,i,j,{3.5f,6,9,64},f.facing,Action::Special);
      }
      if((p.pulse||p.rigged)&&p.id!="f21"&&p.id!="f25"&&p.id!="f26"&&p.id!="f30"&&p.id!="f32"&&p.id!="f34"&&p.id!="f49"&&f.action==Action::Dodge){f.stun=f.variant==3?10:std::clamp(20-f.frame/4,11,19);clear_move(f);}
      if(p.id=="f09"&&f.action==Action::Special&&f.variant==1&&f.frame>=22){clear_move(f);f.stun=f.f09.impactHit?32:41;}
      if(p.id=="f09"&&f.action==Action::Grab&&f.f09.airGrab){if(f.frame<14){f.frame=8;f.move.total=28;}else{clear_move(f);f.stun=20;}}
      if(p.id=="f13e"&&f.action==Action::Special&&f.variant==1&&f.startedAir&&!f.f13e.waitHit){clear_move(f);f.stun=35;}
      if(p.id=="f30"&&f.action==Action::Special&&f.variant==1&&f.f30.ride<0)clear_move(f);
      if(p.id=="f32"&&f.helpless){f.stun=std::max(30,f.stun);f.helpless=false;}
      if(p.id=="f46"&&f.action==Action::Air&&firing(f)){f.action=Action::Jab;f.variant=f.f46.shot;f.move.impact.damage=1;}
      if(p.id=="f32"&&f.action==Action::Special&&f.variant==2&&f.frame>=35){
        f.f32.plunge=f.frame;f.move.total=f.frame+36;f.v={};
      }else if(p.id=="f36"&&f.action==Action::Special&&f.variant==1&&f.caught>=0){
      }else if(p.id=="f36"&&f.action==Action::Special&&f.variant==2&&f.f36.boost==1&&f.frame<36){
        f.f36.boost=2;f.percent+=5;f.move={f.frame,2,f.frame+57,1.72f,{18,9,12,62}};f.touched=0;
      }else if(p.id=="f39"&&f.action==Action::Special&&f.variant==2){
        f.f39.slam=f.frame;f.move.total=f.frame+60;f.move.active=61;
      }else if(p.id=="f41"&&f.action==Action::Special&&f.variant==2&&f.frame<46){
        if(f.f41.steer.y<-.55f&&f.frame>=22){f.move={f.frame,1,f.frame+37,1.4f,{4,6,9,74}};f.frame=46;f.move.start=46;f.move.total=83;f.v.y=4;}
      }else if(p.id=="f44"&&f.action==Action::Special&&f.variant==2&&f.frame>=18&&f.frame<=37&&!f.f44.rushY){
        f.v.y=0;
      }else
      if(p.id=="f25e" && f.action==Action::Special && f.variant==2 && f.frame>=26){
        if(f.frame<36)f.frame=36;
      }else if (f.action == Action::Air || f.helpless || f.f39.cancelled || (f.action == Action::Special && (f.variant == 2 || (f.variant==1 && (((p.id=="f28"||p.id=="f28e")&&f.startedAir) || p.id=="f36" || p.id=="f37" || p.id=="f44"))) && p.id!="f12" && p.id!="f32" && !p.customizable && !(p.id=="f69" && f.slope))) {
        int lag = f.action == Action::Air ? f.variant ? 13 : 10 : 24;
        if(p.id=="f03"){
          int l[]={6,11,6,14,19},lo[]={3,0,0,10,9},hi[]={36,53,29,43,65};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):30;f.helpless=false;
        }
        if(p.id=="f04e"){
          int l[]={9,14,14,18,12,8},lo[]={7,0,8,2,3,0},hi[]={35,47,42,34,34,60};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):24;f.helpless=false;
        }
        if(p.id=="f09"){
          int l[]={8,13,10,7,12},lo[]={2,0,2,0,5},hi[]={36,21,33,19,24};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):45;f.helpless=false;
        }
        if(p.id=="f12"){
          int l[]={9,9,8,9,12},lo[]={3,3,3,3,0},hi[]={40,28,26,35,42};
          lag=f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant];
        }
        if(p.id=="f13e"){
          int l[]={7,13,11,7,8},lo[]={4,9,4,4,11},hi[]={36,41,30,41,38};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):f.f13e.open?26:40;f.f13e.open=false;
        }
        if(p.id=="f17"){
          int l[]={12,15,16,12,12},lo[]={3,2,2,3,3},hi[]={38,43,45,54,40};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):30;f.helpless=false;
        }
        if(p.id=="f19"){
          int l[]={7,12,18,11,22},lo[]={2,9,4,3,0},hi[]={35,34,38,18,32};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):24;f.helpless=false;
          if(f.action==Action::Air&&f.variant==4&&lag){
            if(s.on("percent"))f.percent+=.5f;f.f19.floorSpark=5;
            for(int j=0;j<int(s.fighters.size());j++){auto& b=s.fighters[j];if(enemy(f,b)&&glm::length(b.p-f.p)<1.4f)hit(s,i,j,{4,5,5,49},b.p.x<f.p.x?-1:1,Action::Air);}
          }
        }
        if(p.id=="f21"){
          int l[]={7,10,10,8,14},lo[]={0,0,2,2,2},hi[]={47,36,32,38,55};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):24;f.helpless=false;
        }
        if(p.id=="f24"){
          int l[]={10,8,10,8,11},lo[]={0,0,2,2,3},hi[]={46,37,38,36,42};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):20;f.helpless=false;
        }
        if(p.id=="f25"){
          int l[]={9,8,10,8,14},lo[]={0,0,2,2,2},hi[]={47,31,32,38,52};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):30;f.helpless=false;
        }
        if(p.id=="f26"){
          int l[]={7,17,18,12,22},lo[]={2,0,9,0,5},hi[]={40,42,38,44,50};
          lag=f.action==Action::Special?7:(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);
          if(f.action==Action::Air&&lag&&(f.variant==2||f.variant==4)){
            for(int j=0;j<int(s.fighters.size());j++){
              auto& b=s.fighters[j];
              if(enemy(f,b)&&std::abs(b.p.x-f.p.x)<1.47f&&std::abs(b.p.y-f.p.y)<1.08f&&(f.variant==4||(b.p.x-f.p.x)*f.facing<=.08f))
                hit(s,i,j,{f.variant==4?3.5f:3.f,4,5,63},f.variant==2?-f.facing:f.facing,Action::Air);
            }
          }
        }
        if(p.id=="f28"){
          int l[]={14,12,8,14,12},lo[]={3,0,0,4,6},hi[]={30,28,28,37,36};
          lag=f.action!=Action::Air?(f.helpless||f.variant==2?40:30):(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.helpless=false;
        }
        if(p.id=="f28e"){
          int l[]={14,12,8,14,12},lo[]={3,0,0,4,6},hi[]={30,28,28,37,36};
          lag=f.action!=Action::Air?(f.helpless||f.variant==2?40:30):(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.helpless=false;
        }
        if(p.id=="f30"&&f.action==Action::Air){int t[]={7,10,16,7,18},early[]={3,4,4,3,2},late[]={43,27,34,37,42};lag=f.frame<=early[f.variant]||f.frame>=late[f.variant]?0:t[f.variant];}
        if(p.id=="f30"&&f.action==Action::Special)lag=20;
        if(p.id=="f32"&&f.action==Action::Air){int t[]={8,14,11,9,14},early[]={2,0,2,5,4},late[]={50,42,35,51,48};lag=f.frame<=early[f.variant]||f.frame>=late[f.variant]?0:t[f.variant];}
        if(p.id=="f34"&&f.action==Action::Air){int t[]={16,13,7,11,13},early[]={3,2,6,0,2},late[]={41,39,43,41,52};lag=f.frame<=early[f.variant]||f.frame>=late[f.variant]?0:t[f.variant];}
        if(p.id=="f36"){
          int l[]={8,16,7,9,17},lo[]={3,2,2,0,14},hi[]={27,26,20,27,35};
          lag=f.action==Action::Special||f.helpless?(f.variant==1?(f.f36.branch==1?18:26):30):(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.helpless=false;
        }
        if(p.id=="f37"){
          int l[]={12,7,9,7,16,8},lo[]={0,0,2,0,0,0},hi[]={37,34,34,34,47,52};
          lag=f.action==Action::Special||f.helpless?(f.variant==1?19:30):(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.helpless=false;
        }
        if(p.id=="f39"){
          int l[]={9,18,13,13,18},lo[]={2,4,4,4,6},hi[]={35,40,33,42,44};
          lag=f.f39.cancelled?30:(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.f39.cancelled=false;}
        if(p.id=="f41"){
          int l[]={5,9,14,13,12},lo[]={4,0,4,0,0},hi[]={36,28,41,29,25};
          lag=f.action==Action::Special||f.helpless?(f.move.total==83?37:f.frame<48?28:40):(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.helpless=false;
        }
        if(p.id=="f42"){
          int l[]={7,9,13,13,12},hi[]={33,25,46,40,45};
          lag=f.action==Action::Special||f.frame>=hi[f.variant]?0:l[f.variant];
        }
        if(p.id=="f44"){
          int l[]={9,10,15,10,19},lo[]={6,0,7,3,4},hi[]={39,30,19,31,36};
          lag=f.action==Action::Special||f.helpless?(f.variant==1?29:36):(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);f.helpless=false;
        }
        if(p.id=="f46"){
          int l[]={0,11,20,20,14},lo[]={0,2,3,0,4},hi[]={0,39,40,51,55};
          lag=f.action==Action::Special?0:(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);
        }
        if(p.id=="f47"){int l[]={8,7,12,9,12};int lo[]={5,8,2,5,0},hi[]={33,25,43,36,35};lag=f.action==Action::Special?30:(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]);}
        if(p.id=="f49"){
          const int land[]={10,13,16,13,18},cancel[]={15,35,36,40,25};
          lag=f.action==Action::Special?30:(f.frame>=cancel[f.variant]?0:land[f.variant]);
        }
        if((p.id=="f79"||p.id=="f80")){
          const bool sun=p.id=="f80";
          int l[]={sun?13:15,sun?10:14,sun?10:14,8,sun?11:14},lo[]={sun?7:10,sun?3:2,sun?3:5,0,4},hi[]={sun?38:41,sun?36:46,sun?26:38,sun?16:25,sun?29:34};
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):f.f79.landingCost;
          if(sun&&f.action==Action::Air&&!f.variant&&lag)
            for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])&&glm::length(f.p-s.fighters[j].p)<1.71f)hit(s,i,j,{4,5,6,63},f.facing,Action::Air);
          if(!sun&&f.action==Action::Special&&f.variant==2&&f.frame>=41){
            Object o{};o.owner=i;o.source_profile=f.profile;o.prop=4;o.life=12;o.radius=1.49f;o.kind=Object::Kind::Pulse;
            o.p=f.p+glm::vec2(.61f*f.facing,.91f);o.impact={9,8,10,71};s.objects.push_back(o);
          }
          f.helpless=false;
        }



        if(p.id=="f81"){
          int l[]={7,10,10,8,35},lo[]={0,0,4,0,0},hi[]={25,25,35,30,50};
          if(f.action==Action::Air&&f.variant==4&&f.frame>=17&&f.frame<=39)
            for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])&&glm::length(s.fighters[j].p-f.p)<1.61f)hit(s,i,j,{10,6,7,63},f.facing,Action::Air);
          lag=f.action==Action::Air?(f.frame<=lo[f.variant]||f.frame>=hi[f.variant]?0:l[f.variant]):24;
        }



        if(p.id=="f82"){
          int l[]={9,12,11,10,28},lo[]={0,2,4,0,0},hi[]={30,38,37,32,46};
          lag=f.action==Action::Air?(f.frame<=(f.f82.stage?0:lo[f.variant])||f.frame>=(f.f82.stage==1?28:f.f82.stage==2?36:hi[f.variant])?0:l[f.variant]+f.f82.stage):f.variant==1?20:21;
          if(f.action==Action::Air&&f.variant==4&&f.frame>=15&&f.frame<=44)
            for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j])&&glm::length(s.fighters[j].p-f.p)<1.55f)hit(s,i,j,{5.5f,5,6,62},f.facing,Action::Air);
          f.helpless=false;
        }
        if(p.id=="c_orehagora"){lag=f.action==Action::Air?(f.variant==4?22:f.variant?13:10):24;f.helpless=false;}
        if(p.id=="c_ctho"){lag=cth_landing(f);f.helpless=false;}
        if(p.id=="c_ladylimee"){lag=lim_landing(f);f.helpless=false;}
        if(p.lean_window()){lag=teq_landing(f);f.helpless=false;}
        if(p.scarf_pin()){lag=boni_landing(f);f.helpless=false;}
        if(p.companion()){lag=pvs_landing(f);f.helpless=false;}
        if(p.tiger&&f.action==Action::Air){static constexpr int times[]={10,14,13,9,20};lag=times[std::clamp(f.variant,0,4)];}
        if(p.bee&&f.action==Action::Air){static constexpr int landing[]={8,10,12,6,16};lag=landing[std::clamp(f.variant,0,4)];}
        if(p.fortune){lag=kei_landing(f);f.helpless=false;}



        clear_move(f); f.stun = std::max(f.stun, lag);
      }
      f.launch.y = 0;
    }
  } else {
    if (was_grounded) f.coyote = 4;
    const bool split=a.id=="sunbell";
    for (int endpoint=0;endpoint<(split?4:2);++endpoint) {
      const int side=(endpoint%2)?1:-1;
      const auto& edge = split?a.ground[endpoint/2]:(side < 0 ? a.ground.front() : a.ground.back());
      const float x = side < 0 ? edge.left : edge.right;
      const float y = floor_at(edge, x);
      if (std::abs(f.p.x - x) < 1.4f && f.p.y < y - .3f) f.below = true;
      if(p.id=="f49" && !f.f49.wallUsed && !f.stun && f.action==Action::Neutral && side*in.x>0 && fresh(in.jump,f.prev.jump) &&
         side*(f.p.x-x)>=0 && side*(f.p.x-x)<.40f && f.p.y<y-.22f && f.p.y>y-1.6f){
        f.v={side*5.6f,9.2f};f.f49.wallUsed=true;f.facing=side;f.buffer=0;break;
      }
      if(p.id=="f49" && f.action==Action::Special && !f.variant)continue;
      bool agile=p.id=="f19"&&f.action==Action::Special&&f.variant==2;
      bool dolphin=p.id=="f21"&&f.action==Action::Special&&f.variant==2;
      bool line=p.id=="f04e"&&f.action==Action::Air&&f.variant==5&&f.frame>=8&&f.frame<20&&side*f.facing<0&&side*(f.p.x-x)>0;
      bool tether=(p.id=="f34"&&!f.f34.partner&&f.action==Action::Special&&f.variant==2&&f.frame>=13&&f.frame<=17&&
        (f.p.x-x)*side>=0&&std::abs(f.p.x-x)<2.65f&&y-f.p.y>.4f&&y-f.p.y<3.15f)||(p.id=="f37"&&f.action==Action::Air&&f.variant==5&&f.frame>=7&&f.frame<=21&&std::abs(f.p.x-x)<2.28f&&std::abs(f.p.y+.9f-y)<1.65f);
      if ((p.id=="f17"&&f.action==Action::Special&&f.variant==2&&f.frame<34)||(p.id=="f24"&&f.action==Action::Special&&f.variant==2&&f.frame<16)||(p.id=="f39"&&f.action==Action::Special&&f.variant==2&&f.frame>=69)||!s.on("ledge") || (f.stun && !(p.id=="f37"&&tether)) || (!tether && ((!line && side * in.x >= 0) || (agile?f.frame<14:dolphin?(f.frame<8||(f.facing==side&&f.frame<41)):f.v.y + f.launch.y > .1f) ||
          std::abs(f.p.x - x) > (line?3.12f:.55f) || f.p.y + p.height * .61f < y - .8f || f.p.y + p.height * .61f > y + .25f)) ||
          std::any_of(s.fighters.begin(), s.fighters.end(), [=](const Fighter& k) { return k.hang == side && (!split || std::abs(k.p.x-x)<.01f); }))
        continue;
      const int max = s.on("ledge_regrab") ? 3 : 1;
      if (f.regrabs >= max) continue;
      f.protection = f.regrabs++ ? 0 : 20;
      if(p.id=="f28"&&f.action==Action::Signature)continue;
      if(p.id=="f28"&&f.action==Action::Special&&f.variant==2&&f.frame<24)continue;
      if(p.id=="f28e"&&f.action==Action::Special&&f.variant==2&&f.frame<24)continue;
      f.helpless=false;f.f34.lifted=false;if(p.id=="f44")f.recovered=false;f.hang = side; f.p = {x, y - p.height * .61f}; f.v = f.launch = {};
      clear_move(f);
      cue(s, "ledge");
      break;
    }
  }
}
void spring_inputs(Fighter& f,const Input& in){
  if(f.dragon_time)--f.dragon_time;
  if(f.stun || f.held_by>=0 || f.hang){f.arms={};return;}
  const bool left=(f.action==Action::Tilt && !f.variant) || (f.action==Action::Heavy && !f.variant) ||
      (f.action==Action::Air && (f.variant==1 || f.variant==2));
  const bool right=f.action==Action::Special && (f.variant==1 || (!f.variant && !f.option));
  if(!left && !right)return;
  for(int k=0;k<2;++k){
    auto& arm=f.arms[k];
    const bool primary=k?right:left;
    if(!arm.tick && ((primary && f.frame==1) || (!primary && (k?fresh(in.special,f.prev.special):fresh(in.attack,f.prev.attack) || fresh(in.heavy,f.prev.heavy) && !in.special)))){
      arm={};arm.tick=1;
      arm.style=k?f.glove:(f.dragon_time || f.meter>=100?3:2);
      arm.direction=in.x?in.x:f.facing;
      arm.smash=primary?(left?(f.action==Action::Heavy || f.action==Action::Air && f.strong_input):f.slope!=0):fresh(in.heavy,f.prev.heavy);
      arm.start=primary?f.move.start:(arm.smash?17:8);
      arm.aim=in.y;
      if(!primary && f.frame==1)arm.start+=3;
      f.move.total=std::max(f.move.total,f.frame+arm.start+18);
    }
    if(!arm.tick)continue;
    if(arm.tick<arm.start && in.y)arm.aim=in.y;
    if(!primary && arm.smash && f.grounded && arm.tick==arm.start && arm.hold<48 && in.heavy && (k?in.special:true)){
      ++arm.hold;--arm.tick;++f.move.total;
    }
    if(arm.smash && arm.tick<=arm.start && (primary?f.charge:arm.hold)>15)arm.charged=true;
    if(primary && f.frame<arm.start)arm.tick=f.frame;
    if(arm.smash && arm.style>=2 && arm.tick>=arm.start && arm.tick<=arm.start+9 && (k?in.special:in.attack || in.heavy))arm.beam=true;
  }
}
void spring_contacts(State& s,int i){
  auto& f=s.fighters[i];
  if(f.stun || f.held_by>=0 || !active(f)){f.arms={};return;}
  for(int k=0;k<2;++k){
    auto& arm=f.arms[k];if(!arm.tick)continue;
    int age=arm.tick-arm.start;
    int span=arm.style==1?9:6;
    float reach=arm.style==1?4.32f:arm.style==0?5.13f:4.82f;
    if(!arm.smash)reach-=.52f;
    float u=age<0?std::clamp(1+age/5.f,0.f,1.f):age<=span?1.f:std::clamp(1-(age-span)/10.f,0.f,1.f);
    arm.length=.64f+(reach-.64f)*u;
    if(age>span+10){arm={};continue;}
    auto shorten=[&](){
      for(int j=0;j<int(s.fighters.size());++j)if(arm.struck&(1<<j)){
        float contact=(s.fighters[j].p.x-f.p.x)*arm.direction;
        arm.length=std::min(arm.length,std::max(.64f,contact-.21f));
      }
    };
    shorten();
    if(age>=0 && age<=span+6){
      for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];if(!enemy(f,b))continue;
        auto diff=b.p-f.p;
        float dx=diff.x*arm.direction;
        if(dx<-.15f || std::abs(diff.y-arm.aim*std::min(dx,reach)*.21f)>.99f)continue;
        bool disc=arm.style==0;
        bool extra=age>=span && (disc || arm.beam);
        if(extra){
          if(arm.extra&(1<<j) || dx>reach+(disc?.95f:3.18f))continue;
          if(!disc && dx<reach-.61f)continue;
          float dmg=disc?(arm.charged?4.f:2.5f):(arm.charged || arm.style==3?12.f:7.f);
          if(hit(s,i,j,{dmg,7,10,44},arm.direction,Action::Special))arm.extra|=1<<j;
        }else if(age<span && dx<=reach && !(arm.struck&(1<<j))){
          float dmg=0;
          if(!arm.smash)dmg=disc?5:arm.style==1?11:arm.style==2?8:9.2f;
          else{
            bool mid=dx>=1.62f && dx<3.32f;
            float base=disc?(dx<3.32f?10:12):arm.style==1?(mid?21:19):mid?16:dx<1.62f?12:13;
            dmg=base*(arm.style==3?1.25f:arm.charged?1.15f:1.f);
          }
          Impact contact=disc?Impact{dmg,0,0,0}:Impact{dmg,arm.smash?8.f:5.f,arm.smash?11.f:8.f,42};
          if(hit(s,i,j,contact,arm.direction,arm.smash?Action::Heavy:Action::Tilt)){
            arm.struck|=1<<j;shorten();
            if(disc && !b.shield){b.stun=10;b.launch=b.v={};}
          }
        }
      }
    }
    ++arm.tick;
  }
}
bool regal_guard(const Fighter& b,float height){
  if(b.action==Action::Tilt&&b.variant==1&&b.frame>=7&&b.frame<=13&&height>=1.26f)return true;
  return b.action==Action::Special&&b.variant==2&&b.frame>=69&&!b.f39.slam&&height<=.53f;
}
void melee(State& s, int i) {
  auto& f = s.fighters[i];
  if (!active(f) || f.frame < f.move.start || f.frame >= f.move.start + f.move.active) return;
  if (f.f24.mindLock||f.action == Action::Neutral || f.action == Action::Throw || f.action == Action::Dodge || f.action == Action::Climb ||
      (f.action == Action::Grab && f.caught >= 0)) return;
  if (f.action==Action::Special && s.profiles[f.profile].id=="f03" && f.variant!=2) return;
  if(f.action==Action::Special&&(s.profiles[f.profile].id=="f79"||s.profiles[f.profile].id=="f80")&&f.variant==3)return;

  if (f.action == Action::Special && s.profiles[f.profile].mario && (f.variant==0 || f.variant==3)) return;
  if (s.profiles[f.profile].armored() || s.profiles[f.profile].id=="f24" || s.profiles[f.profile].id=="f41" || s.profiles[f.profile].id=="f46" || s.profiles[f.profile].id=="f47"){
    if(s.profiles[f.profile].id=="f04"){if(f.action==Action::Special && f.variant!=2)return;}
    else if(s.profiles[f.profile].id!="f04e" && (f.action==Action::Signature || (f.action==Action::Special && f.variant==0)))return;
  }
  if (f.action == Action::Special && !s.profiles[f.profile].articulated() && ((f.variant == 0 && f.profile != 5 && f.profile != 7) ||
      (f.variant == 3 && (f.profile <= 3 || f.profile == 6)) || (f.variant == 1 && (f.profile == 4 || f.profile == 5)))) return;
  const auto& p = s.profiles[f.profile];
  int direction = f.action == Action::Air && f.variant == 2 ? -f.facing : f.facing;
  Impact data = f.move.impact;
  if(p.id=="c_orehagora"&&!ore_frame(f,data))return;
  if(p.id=="c_ctho"&&!cth_frame(s,f,data))return;
  if(p.id=="c_ladylimee"&&!lim_frame(s,f,data))return;
  if(p.lean_window()&&!teq_frame(s,f,data))return;
  if(p.scarf_pin()&&!boni_frame(s,f,data))return;
  if(p.companion()&&!pvs_frame(s,f,data))return;
  if(p.tiger&&(f.action==Action::Signature||(f.action==Action::Heavy&&f.variant==2&&f.frame>=16&&f.frame<22)))return;
  if(p.bee&&(f.action==Action::Signature||(f.action==Action::Special&&f.variant!=2)||(f.action==Action::Heavy&&f.variant==2&&f.frame>=14&&f.frame<20)))return;
  if(p.fortune&&!kei_frame(s,f,data))return;
  ore_struck(s,i,data);
  cth_struck(s,i,data);
  lim_struck(s,i,data);
  pvs_struck(s,i,data);
  kei_struck(s,i,data);
  if(p.id=="f03"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Heavy&&v==1){
      if(t>15&&t<25||t>30&&t<41)return;
      if(t==25||t==41)f.touched=0;
      if(t>=41)data={11,9,13,85};else if(t>=25)data.damage=3;
    }
    if(f.action==Action::Heavy&&v==2){
      if(t>13&&t<24)return;if(t==24)f.touched=0;
      if(t>=24){direction=-direction;data={12,8,11,37};}
    }
    if(f.action==Action::Air){
      if(!v&&t>8)data.damage=6;
      if(v==1||v==2){
        int a=v==1?17:8,b=v==1?24:15;
        if(t>a&&t<b)return;
        if(t==b)f.touched=0;
        if(t>=b)data={v==1?10.f:7.f,7,9,41};
      }
      if(v==3&&t>=14)data.damage=13;
      if(v==4){
        if(f.f03.bounce&&t<f.f03.bounce+30)return;
        if(f.f03.bounce&&t==f.f03.bounce+30)f.touched=0;
        if(f.f03.bounce)data={11,6,7,50};else if(t>=20)data={15,7,9,50};
      }
    }
    if(f.action==Action::Special&&v==2){
      if(f.startedAir){
        bool rear=(t>=12&&t<=13)||(t>=19&&t<=20)||(t>=26&&t<=27)||(t>=38&&t<=39);
        if(t==8||t==16||t==22||t==31||t==47)f.touched=0;
        if(!rear&&t!=8&&t!=9&&t!=16&&t!=17&&t!=22&&t!=23&&t!=31&&t!=32&&t<47)return;
        if(rear)direction=-direction;
        data=t>=47?Impact{4,8,11,65}:Impact{t<=9?4.f:2.f,0,0,0};
      }else data={float(t<9?14:t<14?12:t<24?9:7)*(1+f.charge*.006f),7,11,41};
    }
  }
  if(p.id=="f04e"){
    int v=f.variant,t=f.frame;
    if(f.action==Action::Signature){
      if(t%3!=2)return;
      f.touched=0;data={1,0,0,0};
    }
    if(f.action==Action::Special){
      if(v!=2)return;
      int start=f.startedAir?5:4;
      if(f.startedAir?(t>27||(t-start)%2):(t!=4&&t!=7&&t!=10&&t!=12&&t!=15&&t!=18&&t!=21&&t!=24&&t!=25))return;
      f.touched=0;data=t==(f.startedAir?27:25)?Impact{f.startedAir?1.f:2.f,8,10,75}:Impact{!f.startedAir&&t==4?3.f:1.f,0,0,90};
    }
    if(f.action==Action::Dash&&t>=10)data.damage=6;
    if(f.action==Action::Heavy){
      if(v==1){if((t-11)%4>1)return;if((t-11)%4==0)f.touched=0;if(t>=27)data={6,9,14,85};}
      if(v==2){if(t>10&&t<17)return;if(t==17)f.touched=0;if(t>=17){direction=-direction;data={12,8,11,32};}}
    }
    if(f.action==Action::Air){
      if(v==0&&t>=14){if(t==14)f.touched=0;direction=-direction;data.damage=t<=15?9:8;}
      if(v==0&&t==12||v==0&&t==13)return;
      if(v==1){if((t-6)%6>1)return;if((t-6)%6==0)f.touched=0;if(t>=30)data={5,7,9,46};else if(t>=12)data.damage=1.6f;}
      if(v==3){if(t==15||t<16&&t%2==0)return;if(t<17)f.touched=0;if(t>=16)data={4,6,9,86};else if(t>5)data.damage=1.3f;}
      if(v==4&&t>=19&&t<=21)data={14,7,11,-80};
      if(v==5&&t>=16){if(t==16)f.touched=0;data={4,5,6,43};}
    }
  }
  if(p.id=="f09"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      int d=t>=26&&t<43?-f.facing:f.facing;
      for(auto& o:s.objects)if(o.owner!=i&&glm::length(o.p-f.p)<4.4f){
        if(t<64){o.p+=(f.p+glm::vec2(.55f*d,1)-o.p)*.22f;o.v={};}
        if(t==64){o.owner=i;o.v={f.facing*12.f,3};}
      }
      for(int j=0;j<int(s.fighters.size());j++){
        auto& b=s.fighters[j];if(!enemy(f,b)||b.protection||b.stand)continue;
        glm::vec2 gap=b.p-f.p;
        if(t<61&&!(f.touched&(1<<j))&&gap.x*d>-.22f&&std::abs(gap.x)<4.52f&&std::abs(gap.y)<1.75f){
          f.touched|=1<<j;release_grab(s,j);clear_move(b);b.shield=false;b.hang=0;b.v=b.launch={};
        }
        if(!(f.touched&(1<<j)))continue;
        if(t<70){b.stun=4;b.v=b.launch={};b.p+=(f.p+glm::vec2(.65f*f.facing,.3f)-b.p)*.25f;}
        if(t==61||t==65||t==69){float amt=t==69?10.1f:10.f;if(s.on("percent"))b.percent+=amt;f.dealt+=amt;f.hits++;}
        if(t==70)hit(s,i,j,{10,13,17,54},f.facing,Action::Signature);
      }
      return;
    }
    if(f.action==Action::Dash){
      if(t!=4&&t!=8&&t!=12&&t!=16&&t!=25)return;
      f.touched=0;if(t==25)data={4,6,8,48};
    }
    if(f.action==Action::Heavy&&v==2&&t>7){if(t<14)return;direction*=-1;}
    if(f.action==Action::Air){
      if(!v&&t>5)data.damage=6;
      if(v==3&&t>7)data.damage=7;
      if(v==4&&t>10)data={8,5,7,47};
    }
    if(f.action==Action::Special){
      if(!v||v==1&&f.f09.impactHit)return;
      if(v==3){
        if(t!=40&&t>33)return;
        f.touched=0;data=t==40?Impact{4,7,8,79}:Impact{2,0,0,0};
      }
    }
  }
  if(p.id=="f12"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      float radius=6.5f*std::clamp((t-9)/52.f,.1f,1.f);
      for(auto& o:s.objects)if(t<66&&glm::length(o.p-f.p)<radius)o.v.x=o.p.x<f.p.x?-6:6;
      for(int j=0;j<int(s.fighters.size());j++){
        auto& b=s.fighters[j];if(!enemy(f,b)||b.protection||b.stand)continue;
        float x=b.p.x-f.p.x;int dir=x<0?-1:1;
        if(glm::length(b.p-f.p)>radius+.48f)continue;
        if(t<66)b.p.x+=dir*.049f;
        if(t==66)hit(s,i,j,{10,2,0,70},dir,Action::Signature);
        if(t==72)hit(s,i,j,{25,11,14,47},dir,Action::Signature);
      }
      return;
    }
    if(f.action==Action::Dash&&t>=8)data.damage=8;
    if(f.action==Action::Tilt&&v==1&&t>=11)data.damage=8;
    if(f.action==Action::Heavy&&!v&&t>=20)data.damage=14;
    if(f.action==Action::Air){
      if((!v&&t>=8)||(v==1&&t>=10))data.damage=6;
      if(v==4){if((t-7)%3==2)return;if((t-7)%3==0)f.touched=0;if(t<31)data={1.5f,0,0,0};}
    }
    if(f.action==Action::Special){
      if(v==2){
        if(!(t>=27&&t<=36||t>=61&&t<=70||t>=100&&t<=115))return;
        if(t==27||t==61||t==100)f.touched=0;
        for(int j=0;j<int(s.fighters.size());j++){
          auto& b=s.fighters[j];if(!enemy(f,b)||b.stand||b.protection||b.shield||!b.grounded||b.held_by>=0||b.hang||b.f12.nap||f.touched&(1<<j))continue;
          if(glm::length(b.p-f.p)>(t>=100?3.6f:2.75f))continue;
          release_grab(s,j);clear_move(b);b.v=b.launch={};b.f12.nap=int(112+b.percent*1.71f);b.stun=b.f12.nap;f.touched|=1<<j;
        }
        return;
      }
      if(!v){if(f.f12.bounced||f.f12.reversal)return;data.damage=std::clamp(10+10*f.charge/37.f+std::max(0.f,f.f12.rollSpeed-12.75f)*2,10.f,33.f);}
    }
  }
  if(p.id=="f13e"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      for(int j=0;j<int(s.fighters.size());j++){
        auto& b=s.fighters[j];if(!enemy(f,b)||b.protection||b.stand)continue;
        float x=glm::length(b.p-f.p);float d=x<3?30:x<6?20:10;
        b.shield=false;if(hit(s,i,j,{d,0,0,0},f.facing,Action::Signature)&&!b.hang){b.f13e.nap=int(115+d*12+b.percent);b.stun=b.f13e.nap;}
      }
      for(int n=-1;n<=1;n++){
        Object o{};o.kind=Object::Kind::Pulse;o.source_profile=f.profile;o.owner=i;o.prop=7;o.life=540;o.p=f.p+glm::vec2(n*2.32f,3.5f);s.objects.push_back(o);
      }
      return;
    }
    if(f.action==Action::Dash){if(t>9&&t<17)return;if(t==17)f.touched=0;if(t>=17)data={6,6,8,58};}
    if(f.action==Action::Heavy&&v==2){if((t-6)%4>1)return;if((t-6)%4==0)f.touched=0;if(t<30)data={2,0,0,0};}
    if(f.action==Action::Air){
      if(v==3){if(t==14)return;if(t==15)f.touched=0;if(t>=15)data={6,6,8,79};}
      if(v==4){if((t-12)%6>1)return;if((t-12)%6==0)f.touched=0;if(t<30)data={2,0,0,0};}
    }
    if(f.action==Action::Special){
      if(!v||v==3)return;
      if(v==1&&t!=f.f13e.waitHit)return;
      if(v==2){
        if(t<34){
          if(t!=7&&t!=11&&t!=16&&t!=21&&t!=26&&t!=31)return;
          f.touched=0;data=t==31?Impact{2,5,6,85}:Impact{t==7?3.f:1.f,0,0,0};
        }else{if(!f.f13e.open)return;if(t==34)f.touched=0;data={2,4,5,45};}
      }
      if(v==4)return;
    }
  }
  if(p.id=="f17"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];if(!enemy(f,b)||b.stand||b.protection||b.held_by>=0)continue;
        auto delta=f.f17.center-b.p-glm::vec2(0,.85f);float r=glm::length(delta);
        if(r>6)continue;
        if(t<74&&!b.shield){
          if(f.f17.prey<0&&t<26&&r<2.65f&&hit(s,i,j,{7,0,0,0},f.facing,Action::Signature))f.f17.prey=j;
          if(f.f17.prey==j){
            if(t==26)hit(s,i,j,{3,0,0,0},f.facing,Action::Signature);
            b.launch=b.v={};b.stun=3;b.p+=delta*.22f;
          }else b.p+=delta*.041f;
        }
        if(t==74){
          if(f.f17.prey==j){if(hit(s,i,j,{60,9,11,49},f.facing,Action::Signature)&&b.percent>=100)b.p.y=s.arenas[s.arena].bottom-2;}
          else if(r<2.2f)hit(s,i,j,{15,7,9,60},f.facing,Action::Signature);
        }
      }
      return;
    }
    if(f.action==Action::Jab&&!v){if(t!=4&&t!=7)return;f.touched=0;}
    if(f.action==Action::Heavy){
      if(!v){if(t%2)return;f.touched=0;if(t<24)data={1,0,0,0};}
      if(v==1){if(t!=34&&(t>29||(t-9)%4))return;f.touched=0;if(t<34)data={t<25?2.f:.8f,0,0,0};}
      if(v==2&&t>6){if(t<13)return;direction*=-1;data.damage=10;}
    }
    if(f.action==Action::Air&&!v){if((t-6)%4)return;f.touched=0;if(t<22)data={2.5f,0,0,0};}
    if(f.action==Action::Special){
      if(!v){if(t>22&&t!=26)return;f.touched=0;data=t==26?Impact{5,6,8,52}:Impact{2,0,0,0};}
      if(v==2&&t>7){if(t<35)return;if(t==35)f.touched=0;data={f.startedAir?12.f:10.f,7,10,80};}
    }
  }
  if(p.id=="f19"){
    int v=f.variant,t=f.frame;
    if(f.action==Action::Signature){
      if(t<=20&&((t-5)%3==0)){
        for(int j=0;j<int(s.fighters.size());j++){auto& b=s.fighters[j];if(enemy(f,b)&&glm::length(b.p-f.p)<1.26f)hit(s,i,j,{.3f,0,0,0},f.facing,Action::Signature);}
      }else if(t>=24&&t<45&&f.f19.prey<0){
        for(int j=0;j<int(s.fighters.size());j++){auto& b=s.fighters[j];if(!enemy(f,b)||glm::length(b.p-f.p)>1.41f||b.shield)continue;
          if(hit(s,i,j,{1,0,0,0},f.facing,Action::Signature)){f.f19.prey=j;f.f19.origin=b.p;f.v={};break;}
        }
      }else if(f.f19.prey>=0&&t<=75){
        auto& b=s.fighters[f.f19.prey];b.stun=9;b.v=b.launch={};b.p=f.f19.origin+glm::vec2(0,.66f);b.grounded=false;
        if(t==75)hit(s,i,f.f19.prey,{21,13,18,53},f.facing,Action::Signature);
        else if(t>=33&&(t-33)%6==0)hit(s,i,f.f19.prey,{1.6f,0,0,0},f.facing,Action::Signature);
      }
      return;
    }
    if(f.action==Action::Special&&v==3&&!f.f19.struck)return;
    if(f.action==Action::Dash&&t>=10)data.damage=6;
    if(f.action==Action::Air){
      if(!v&&t>=10)data.damage=5;
      if(v==4&&t>17)data={13,7,8,49};
      if(v==1){if((t-10)%4==3)return;if((t-10)%4==0)f.touched=0;if(t<22)data={3.5f,0,0,0};}
      if(v==2){int start=t>=30?30:t>=26?26:t>=19?19:t>=15?15:t>=11?11:5;if(t-start>1)return;if(t==start)f.touched=0;if(t<30)data={2,0,0,0};}
    }
    if(f.action==Action::Heavy){
      if(!v){if((t-16)%3==0)f.touched=0;if(t<31)data={2,0,0,0};}
      if(v==2){int start=t>=23?23:t>=19?19:t>=15?15:t>=11?11:8;if(t-start>1)return;if(t==start)f.touched=0;if(t<23)data={1.5f,0,0,0};}
    }
  }
  if(p.id=="f21"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      if(f.f21.lockMask)return;
      for(int j=0;j<int(s.fighters.size());j++){
        auto& b=s.fighters[j];auto delta=b.p-f.p;
        if(!enemy(f,b)||delta.x*f.facing<-.32f||delta.x*f.facing>1.65f||std::abs(delta.y)>1.38f)continue;
        if(hit(s,i,j,{60,25,24,38},f.facing,Action::Signature)){f.f21.lockMask=1;f.move.total=t+28;f.v={};break;}
      }
      return;
    }
    if(f.action==Action::Air){
      if(v==2)direction=f.facing;
      if(v==0){if(t<8)data={3.5f,0,0,0};else if(t<15)return;else if(t==15)f.touched=0;}
    }
    if(f.action==Action::Special){
      if(v==1&&f.f21.chainStep==4&&f.f21.branch==2){if((t-7)%3==0)f.touched=0;if(t<19)data={2,0,0,0};}
    }
    if(f.action==Action::Heavy){
      if(v==1&&t==15)f.touched&=~f.f21.liftMask;
      if(v==2&&t>7){if(t<21)return;if(t==21)f.touched=0;direction=-direction;}
    }
  }
  if(p.id=="f24"){
    int t=f.frame;
    if(f.action==Action::Air&&!f.variant){
      if((t-7)%4>=2)return;
      if((t-7)%4==0)f.touched=0;
      if(t<27)data={1.6f,0,0,0};
    }
    if(f.action==Action::Heavy&&f.variant==1){
      if(t==9||t==14||t==18||t==22)f.touched=0;
      if(t==12||t==13||t==16||t==17||t==20||t==21)return;
      if(t<22)data={2,0,0,0};
    }
  }
  if(p.id=="f25"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      if(t==12){
        for(int j=0;j<int(s.fighters.size());j++){
          auto& b=s.fighters[j];auto gap=b.p-f.p;
          if(!enemy(f,b)||b.shield||b.protection||std::abs(gap.x)>2.02f||std::abs(gap.y)>1.63f)continue;
          if(hit(s,i,j,{1,0,0,0},f.facing,Action::Signature))f.f25.lockMask|=1<<j;
        }
        if(!f.f25.lockMask)f.move.total=42;
      }
      if(f.f25.lockMask){
        f.protection=2;
        for(int j=0;j<int(s.fighters.size());j++)if(f.f25.lockMask&(1<<j)){
          auto& b=s.fighters[j];if(!enemy(f,b))continue;
          b.stun=7;b.v=b.launch={};b.p=f.p+glm::vec2(.98f*f.facing,.13f);b.grounded=false;
          if(t==63)hit(s,i,j,{35,14,19,43},f.facing,Action::Signature);
          else if(t>12&&t<=48&&(t-12)%4==0)hit(s,i,j,{1,0,0,0},f.facing,Action::Signature);
        }
      }
      return;
    }
    if(f.action==Action::Air){
      if(v==2)direction=f.facing;
      if(v==0){if(t<8)data={6,0,0,0};else if(t<15)return;else if(t==15)f.touched=0;}
    }
    if(f.action==Action::Special){
      if(v==1&&f.f25.chainStep==4&&f.f25.branch==2){if((t-7)%3==0)f.touched=0;if(t<19)data={2,0,0,0};}
      if(v==2){
        if(t==9)data={f.startedAir?4.5f:5.5f,0,0,0};
        else if(t>=11&&t<=19){f.touched=0;data={f.startedAir?1.f:1.1f,0,0,0};}
        else if(t==20||t==21){if(t==20)f.touched=0;data={f.startedAir?6.f:8.f,7,11,64};}
        else return;
      }
    }
    if(f.action==Action::Heavy){
      if(v==1){if(t==12)data={1,0,0,0};else if(t==13)data={2,0,0,0};else if(t==15||t==17||t==19){f.touched=0;data={2,0,0,0};}else if(t==22)f.touched=0;else if(t!=23)return;}
      if(v==2&&t>7){if(t<21)return;if(t==21)f.touched=0;direction=-direction;}
    }
  }
  if(p.id=="f26"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Jab&&f.f26.rapid){if((t-5)%6)return;f.touched=0;}
    if(f.action==Action::Dash&&t>=10)data.damage=6.5f;
    if(f.action==Action::Special){
      if(v==1&&f.f26.digit==5){if((t-16)%3==0)f.touched=0;if(t<25)data={3,0,0,0};}
      if(v==2){if(t<5)data={3,11.8f,0,90};else if(t<9)return;else if(t==9)f.touched=0;}
      if(v==3&&!f.f26.spill)return;
    }
    if(f.action==Action::Tilt&&v==1){if(t<=12)data={7,0,0,0};else if(t<20)return;else if(t==20)f.touched=0;}
    if(f.action==Action::Air){
      if(!v){if((t-7)%5==4)return;if((t-7)%5==0)f.touched=0;if(t<22)data={3,0,0,0};}
      if(v==2){if((t-10)%4==0)f.touched=0;if(t<22)data={2,0,0,0};}
      if(v==4&&t>13)data.angle=65;
    }
  }
  if(p.id=="f28"){
    const int t=f.frame,v=f.variant;
    if(f.action==Action::Special){
      if(v!=1||!f.f28.swing||t<f.f28.swing||t>=f.f28.swing+3)return;
    }
    if(f.action==Action::Signature){
      if(t<32||t>41)return;
    }
    if(f.action==Action::Jab&&f.f28.rapid){if(t%2)return;f.touched=0;}
    if(f.action==Action::Tilt&&v==1){
      if(t<=8)data={4,0,0,0};else if(t<15)return;else if(t==15)f.touched=0;
    }
    if(f.action==Action::Heavy){
      if(!v){if(t==10)data={5,0,0,0};else if(t==21)f.touched=0;else if(t<21)return;}
      if(v==1){if(t<=7)data={3,0,0,0};else if(t==10){data={2,0,0,0};f.touched=0;}else if(t==18)f.touched=0;else return;}
      if(v==2&&t>6){if(t<18)return;direction=-direction;if(t==18)f.touched=0;}
    }
    if(f.action==Action::Air){
      if(!v&&t%3==0)return;
      if(!v||v==3){int last=v?22:25;if((t-f.move.start)%3==0)f.touched=0;if(t<last)data={v?1.5f:.7f,0,0,0};}
      if(v==1){if(t==14||t==18)f.touched=0;if(t==13||t==16||t==17)return;if(t<18)data={2.5f,0,0,0};}
      if(v==4&&t>10)data.angle=54;
    }
  }
  if(p.id=="f28e"){
    const int t=f.frame,v=f.variant;
    if(f.action==Action::Special){
      if(v!=1||!f.f28e.swing||t<f.f28e.swing||t>=f.f28e.swing+3)return;
    }
    if(f.action==Action::Signature){
      if(t==12)data={1,0,0,0};else if(t==24)f.touched=0;else return;
    }
    if(f.action==Action::Jab&&f.f28e.rapid){if(t%2)return;f.touched=0;}
    if(f.action==Action::Tilt&&v==1){
      if(t<=8)data={4,0,0,0};else if(t<15)return;else if(t==15)f.touched=0;
    }
    if(f.action==Action::Heavy){
      if(!v){if(t==10)data={5,0,0,0};else if(t==21)f.touched=0;else if(t<21)return;}
      if(v==1){if(t<=7)data={3,0,0,0};else if(t==10){data={2,0,0,0};f.touched=0;}else if(t==18)f.touched=0;else return;}
      if(v==2&&t>6){if(t<18)return;direction=-direction;if(t==18)f.touched=0;}
    }
    if(f.action==Action::Air){
      if(!v&&t%3==0)return;
      if(!v||v==3){int last=v?22:25;if((t-f.move.start)%3==0)f.touched=0;if(t<last)data={v?1.5f:.7f,0,0,0};}
      if(v==1){if(t==14||t==18)f.touched=0;if(t==13||t==16||t==17)return;if(t<18)data={2.5f,0,0,0};}
      if(v==4&&t>10)data.angle=54;
    }
  }
  if(p.id=="f30"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      if(t==10){
        f.f30.origin=f.p;f.v={};
        for(int j=0;j<int(s.fighters.size());++j){
          auto& b=s.fighters[j];auto delta=b.p-f.p;
          if(!enemy(f,b)||b.shield||b.protection||delta.x*f.facing<-.5f||delta.x*f.facing>1.85f||std::abs(delta.y)>1.64f)continue;
          float before=f.dealt;
          if(hit(s,i,j,{10,0,0,0},f.facing,Action::Signature)&&f.dealt>before)f.f30.lockMask|=1<<j;
        }
        if(!f.f30.lockMask)f.move.total=46;
      }
      if(!f.f30.lockMask)return;
      f.protection=2;
      f.p=f.f30.origin;f.p.x+=f.facing*.26f*std::sin(t*.8f);f.v={};
      for(int j=0;j<int(s.fighters.size());++j)if(f.f30.lockMask&(1<<j)){
        auto& b=s.fighters[j];if(!enemy(f,b))continue;
        b.stun=7;b.v=b.launch={};b.p=f.p+glm::vec2(.95f*f.facing,t>=88?.92f:.18f);b.grounded=false;
        float d=t>=20&&t<=80&&(t-20)%4==0?1.3f:t==88?12:t==98?10:0;
        if(d)hit(s,i,j,{d,t==98?13.f:0.f,t==98?18.f:0.f,55},f.facing,Action::Signature);
      }
      return;
    }
    if(f.action==Action::Special){
      if(!v){
        if(f.caught>=0||f.f30.chew)return;
        for(int j=0;j<int(s.fighters.size());j++){
          auto& b=s.fighters[j];float x=(b.p.x-f.p.x)*f.facing;
          if(enemy(f,b)&&x>-.14f&&x<1.24f&&std::abs(b.p.y-f.p.y)<1.33f&&hit(s,i,j,{},f.facing,Action::Grab))break;
        }
        return;
      }
      if(v==1){
        if(f.f30.ride<=0)return;
        if(f.f30.turn){
          if(f.f30.turn==6||f.f30.turn==19)f.touched=0;
          if(f.f30.turn<6||f.f30.turn>25)return;
          data={f.f30.turn<19?7.f:3.f,3,5,41};
        }else if(f.f30.wheel){
          if(f.f30.wheel<4||f.f30.wheel>54)return;
          if(f.f30.wheel==4||f.f30.wheel==54)f.touched=0;
          data={f.f30.wheel==54?13.f:f.f30.wheel<9?8.3f:5.f,5,8,48};
        }else data={f.f30.speedBike,5,8,47};
      }
      if(v==2){
        if(t>=24&&t<29)return;
        if(t==8||t==12||t==16||t==20||t==29)f.touched=0;
        data=t<8?Impact{5,0,0,0}:t>=29?Impact{4,7,9,79}:Impact{t<16?1.5f:1.f,0,0,0};
        for(int j=0;j<int(s.fighters.size());++j){
          auto& b=s.fighters[j];if(!enemy(f,b)||f.touched&(1<<j))continue;
          auto delta=b.p-f.p;
          if(t>=29)data.angle=std::abs(delta.x)>.95f?49:81;
          if(std::abs(delta.x)>1.41f||std::abs(delta.y)>1.81f)continue;
          if(hit(s,i,j,data,f.facing,f.action)){
            f.touched|=1<<j;
            if(t<29&&!b.shield&&!b.parry_pose){b.stun=11;b.p.y=f.p.y+.27f;b.grounded=false;b.v.y=std::max(2.f,f.v.y);}
          }
        }
        return;
      }
      if(v==3){
        if(!f.f30.stage){
          for(int j=0;j<int(s.fighters.size());++j){auto& b=s.fighters[j];
            if(enemy(f,b)&&b.grounded&&!b.shield&&!b.protection&&!b.f30.trip&&glm::distance(b.p,f.p)<1.14f){
              clear_move(b);b.f30.trip=b.stun=27;b.v={};b.attacker=i;
            }
          }
          return;
        }
        if(f.f30.stage==3&&t>=14)data.damage=20;
      }
    }
    if(f.action==Action::Dash&&t>=9)data.damage=5;
    if(f.action==Action::Tilt&&v==1&&t>10)data.damage=5;
    if(f.action==Action::Heavy&&v==1&&t>=13)data.damage=13;
    if(f.action==Action::Heavy&&v==2&&t>=18)data.damage=t>=28?5:10;
    if(f.action==Action::Air){
      if(!v){if(t==18||t==19)return;if(t==20)f.touched=0;if(t>=20)data={t<27?4.f:5.f,5,8,56};}
      if(v==1&&t>=7)data.damage=4.5f;
      if(v==4){if(!(t%2))return;f.touched=0;if(t==21)data={4,6,8,59};}
    }
  }
  if(p.id=="f32"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Signature){
      if(t==12){
        for(int j=0;j<int(s.fighters.size());++j){
          auto& b=s.fighters[j];auto delta=b.p-f.p;
          if(!enemy(f,b)||b.shield||b.protection||delta.x*f.facing<-.2f||delta.x*f.facing>2.18f||std::abs(delta.y)>2)continue;
          float before=f.dealt;
          if(hit(s,i,j,{5,0,0,0},f.facing,Action::Signature)&&f.dealt>before)f.f32.lockMask|=1<<j;
        }
        if(!f.f32.lockMask)f.move.total=52;
      }
      if(!f.f32.lockMask)return;
      f.protection=2;
      float rise=std::min(std::clamp((t-15)/11.f,0.f,1.f),std::clamp((108-t)/14.f,0.f,1.f));
      f.p=f.f32.origin+glm::vec2(.63f*f.facing*rise,3.8f*rise);f.grounded=rise<=0;f.v={};
      for(int j=0;j<int(s.fighters.size());++j)if(f.f32.lockMask&(1<<j)){
        auto& b=s.fighters[j];if(!enemy(f,b))continue;
        b.stun=7;b.v=b.launch={};b.p=f.p+glm::vec2(.91f*f.facing,.17f*rise);b.grounded=false;
        float d=t==21?3:t>=26&&t<=86&&(t-26)%5==0?2:t==91?5:t==98?4:t==108?10:0;
        if(d)hit(s,i,j,{d,t==108?13.f:0.f,t==108?18.f:0.f,55},f.facing,Action::Signature);
      }
      return;
    }
    if(f.action==Action::Special){
      if(!v){
        float c=f.charge/209.f;
        for(int j=0;j<int(s.fighters.size());j++){
          auto& b=s.fighters[j];if(!enemy(f,b)||f.touched&(1<<j))continue;
          float x=(b.p.x-f.p.x)*f.facing,y=b.p.y-f.p.y;
          int n=x<1.85f?0:x<3.52f?1:2;
          if(x<-(.18f+.94f*c)||x>5.34f||y<-.6f||y>2.4f+c*1.3f||n>int(c*2.01f))continue;
          float cap=n==0?(y>2.2f?26.f:y>1.1f?28.f:35.f):n==1?(y>1.1f?25.f:31.f):(y>1.1f?22.f:27.f);
          if(hit(s,i,j,{10+(cap-10)*c,7+c*5,11,76},x<0?-f.facing:f.facing,f.action)){
            f.touched|=1<<j;
            if(b.shield&&f.charge==209&&!n)b.shield_hp=0;
          }
        }
        return;
      }
      if(v==1){if(!f.f32.slash||t<f.f32.slash+2||t>f.f32.slash+4)return;data={9+7*f.charge/85.f,f.startedAir?5.f:8.f,10,44};}
      if(v==2){
        bool landed=t==f.f32.plunge;
        if(!landed&&t>20&&t!=44&&t!=51&&t!=54&&t!=57&&t<61)return;
        if(f.f32.plunge&&!landed)return;
        if(landed||t==44||t==51||t==54||t==57||t==61)f.touched=0;
        data=landed?Impact{6,8,9,52}:Impact{t<=16?6.f:t<=20?4.f:t==44?2.f:t<61?1.f:3.f,0,0,0};
        for(int j=0;j<int(s.fighters.size());++j){
          auto& b=s.fighters[j];if(!enemy(f,b)||f.touched&(1<<j))continue;
          auto delta=b.p-f.p;
          bool linked=t>=44&&b.attacker==i&&b.stun>0;
          if(std::abs(delta.x)>1.52f||(!linked&&std::abs(delta.y)>(t<=20?2.5f:1.91f)))continue;
          bool meteor=t>=61&&!landed;
          if(meteor)data={3,6,5,-90};
          if(hit(s,i,j,data,f.facing,f.action)){
            f.touched|=1<<j;
            if(!landed&&!meteor&&!b.shield&&!b.parry_pose){b.stun=std::max(b.stun,t<=20?35:21);b.p.y=f.p.y+(t<=20?1.13f:.19f);b.grounded=false;b.v.y=t<=20?6.f:0.f;}
          }
        }
        return;
      }
    }
    if(f.action==Action::Tilt&&v==1&&t>16)data.damage=8;
    if(f.action==Action::Air&&!v&&t>=15)data.damage=6;
    if(f.action==Action::Heavy){
      if(!v&&t>=33)data.damage=22;
      if(v==1&&t>=30)data.damage=10;
      if(v==2){if(t>15&&t<32)return;if(t>=32){if(t==32)f.touched=0;direction=-f.facing;data.damage=t<=33?19:9;}}
    }
  }
  if(p.id=="f34"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Dash&&t>=12)data.damage=10;
    if(f.action==Action::Heavy&&!v&&t>=19)data.damage=14;
    if(f.action==Action::Jab&&v==2){if((t-4)%3)return;f.touched=0;}
    if(f.action==Action::Tilt&&!v){if(t%2)return;f.touched=0;if(t==22)data={2,5,7,41};}
    if(f.action==Action::Air&&!v){if(t==27)return;if((t-7)%3==0)f.touched=0;if(t>=28)data={2,5,6,54};}
    if(f.action==Action::Air&&v==2){if(t==13){f.touched=0;data={6,7,9,36};}else if(t>13)data={6,7,9,36};else if(t>9)return;}
    if(f.action==Action::Signature){
      for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];if(!enemy(f,b))continue;
        float x=(b.p.x-f.p.x)*f.facing;
        if(x<0||x>10||std::abs(b.p.y-f.p.y)>1.78f)continue;
        int u=t-15;
        if(u<60&&u%4==0)hit(s,i,j,{x<4?.5f:1.f,0,0,0},f.facing,f.action);
        if(u<60&&u%2==0)hit(s,i,j,{.2f,0,0,0},f.facing,f.action);
        if(u>=10&&u<=50&&(u-10)%10==0)hit(s,i,j,{u==50?7.5f:5.f,0,0,0},f.facing,f.action);
        if(u==60)hit(s,i,j,{5,12,17,38},f.facing,f.action);
      }
      return;
    }
  }
  if(p.id=="f36"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Tilt&&!v&&t>=12)data.damage=7;
    if(f.action==Action::Air&&v==1&&t>=10)data.damage=8;
    if(f.action==Action::Dash){if(t==16||t==22)f.touched=0;if((t>9&&t<16)||(t>17&&t<22))return;if(t>=22)data={3,6,9,53};}
    if(f.action==Action::Heavy){
      if(!v){if(t>13&&t<21)return;if(t==21)f.touched=0;if(t>=21)data={11,9,13,45};}
      if(v==1){if(t==12||t==19)f.touched=0;if((t>8&&t<12)||(t>15&&t<19))return;if(t>=19)data={6,8,12,85};}
      if(v==2){if(t>8&&t<12)return;if(t>=12){direction=-f.facing;data={15,10,13,32};}}
    }
    if(f.action==Action::Special){
      if(v==1){if(f.caught>=0||f.f36.branch>=2)return;if(f.f36.branch==1)data.damage=t<f.move.start+5?14:t<f.move.start+10?12:10;}
      if(v==2&&f.f36.boost==1)data.damage=t<10?10:t<17?8:6;
    }
  }
  if(p.id=="f37"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Tilt&&v==1){if(t>4&&t<7)return;if(t==7)f.touched=0;if(t>=7)data={t<=10?8.f:5.f,6,9,88};}
    if(f.action==Action::Heavy&&v==1){if(t==29)return;if(t==30)f.touched=0;
      if(t>=30)data={t<33?21.f:t<38?20.f:t<43?18.f:t<48?16.f:14.f,10,14,86};}
    if(f.action==Action::Heavy&&v==2){
      f.move.reach=t>=39?2.12f:t>=29?1.86f:1.45f;
      if(t==29||t==39)f.touched=0;
      if((t>22&&t<29)||(t>31&&t<39))return;data.damage=t<29?17:t<39?14:11;}
    if(f.action==Action::Air){
      if(!v){if(t!=7&&t!=12&&t!=17&&t!=26)return;f.touched=0;if(t==26)data={4,6,9,60};}
      if(v==4){if((t-10)%8>=3)return;if((t-10)%8==0)f.touched=0;if(t>=34)data={5,7,11,-86};}
      if(v==5&&t>=13)data.damage=3;
    }
    if(f.action==Action::Special&&v==2){
      int n=t-f.f37.mirror+1;if(!f.f37.mirror)return;
      if(n==3||n==16||n==19||n==22||n==25||n==28)return;
      if(n==1||n==4||n==6||n==8||n==10||n==12||n==14||n==17||n==20||n==23||n==26||n==29)f.touched=0;
      data=n>=29?Impact{10,8,11,60}:Impact{n<=2?5.f:n<14?2.f:1.5f,0,0,0};
    }
  }
  if(p.id=="f39"){
    int t=f.frame;
    if(f.action==Action::Jab&&f.variant==2){
      if(t==f.f39.fin)data={3,6,8,42};else if(f.f39.fin||((t-5)%3))return;
      f.touched=0;
    }
    if(f.action==Action::Dash&&t>=28)data.damage=13;
    if(f.action==Action::Tilt){
      if(!f.variant){if(t!=12&&t!=16&&t!=20&&t!=23)return;f.touched=0;if(t==23)data={3,7,9,48};}
      if(f.variant==2&&t>=8)data.damage=6;
    }
    if(f.action==Action::Air){
      if(!f.variant&&t>=9)data.damage=7;
      if(f.variant==3){if(t<24&&t%2)return;if(t<25)f.touched=0;if(t>=24)data={5,8,10,88};}
    }
    if(f.action==Action::Special&&f.variant==2&&f.f39.slam){
      if(t<f.f39.slam+3||t>f.f39.slam+4)return;data={12,8,11,65};
    }
  }
  if(p.id=="f41"){
    int t=f.frame;
    if(f.action==Action::Tilt&&!f.variant&&t>=15){if(t==15)f.touched=0;data={6,6,9,42};}
    if(f.action==Action::Heavy&&f.variant==1&&t>=18){if(t==18)return;if(t==19)f.touched=0;data={14,9,12,86};}
    if(f.action==Action::Air&&!f.variant&&t>14){if(t<18)return;if(t==18)f.touched=0;data={6,5,8,46};}
    if(f.action==Action::Air&&f.variant==4&&t>5){if(t<11)return;if(t==11)f.touched=0;data={6,7,8,59};}
  }
  if(p.id=="f42"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Tilt&&v==1&&t>=6){if(t==6)f.touched=0;data={5,5,7,84};}
    if(f.action==Action::Heavy&&v==1&&t>=12){if(t<14)return;if(t==14)f.touched=0;data={14,9,13,85};}
    if(f.action==Action::Heavy&&v==2){if(t!=7&&t!=8&&t!=11&&t!=12&&t!=16)return;if(t==11||t==16)f.touched=0;if(t==16)data={5,8,11,32};}
    if(f.action==Action::Air&&v==3){if(t!=7&&t!=9&&t!=13&&t!=17&&t!=23&&t!=24)return;if(t!=24)f.touched=0;if(t>=23)data={4,7,11,84};}
    if(f.action==Action::Special&&v==1){
      if(t==44+f.f42.extend)data={3,10,12,35};
      else if(t>35+f.f42.extend+(f.f42.extend==22?3:0)||(t-13)%5)return;
      f.touched=0;
    }
  }
  if(p.id=="f44"){
    int t=f.frame;
    if(f.action==Action::Tilt&&!f.variant&&t>=9){if(t==9)f.touched=0;data={6,6,9,42};}
    if(f.action==Action::Dash&&t>=15)data.damage=8;
    if(f.action==Action::Heavy&&f.variant==1){if(t>15&&t<20)return;if(t==20)f.touched=0;if(t>=20)data={12,8,12,85};}
    if(f.action==Action::Heavy&&f.variant==2){if(t>15&&t<21)return;if(t>=21)direction=-f.facing;}
    if(f.action==Action::Air&&!f.variant&&t>=10)data.damage=8;
    if(f.action==Action::Special&&f.variant==1&&t==20)f.touched=0;
    if(f.action==Action::Special&&f.variant==2){
      if(t>20&&t!=27&&t!=29&&t!=31&&t<37)return;
      if(t==27||t==29||t==31||t==37)f.touched=0;
      if(t>=37)data={f.startedAir?6.f:5.f,7,10,52};else if(t>20)data={2.5f,0,0,0};
    }
  }
  if(p.id=="f46"){
    int t=f.frame;
    if(f.action==Action::Dash){
      if(t==35)data={4,6,9,60};else if(t>25||(t-7)%3)return;
      f.touched=0;
    }
    if(f.action==Action::Heavy&&f.variant==1){
      if(t==31)data={6,8,12,84};else if(t!=8){if((t-11)%4)return;data={1.5f,0,0,0};}
      f.touched=0;
    }
    if(f.action==Action::Heavy&&f.variant==2)data.damage=t==17?17:t<20?14:9;
    if(f.action==Action::Tilt&&f.variant==1)data.damage=t==6?17:t<=9?12:8;
    if(f.action==Action::Tilt&&f.variant==2&&t>=9)data.damage=5;
    if(f.action==Action::Air&&f.variant==2){
      if(t==4||t==7||t==10)f.touched=0;
      if(t>=10)data={5,6,10,38};else if(t>=7)data.damage=4;
    }
  }
  if(p.id=="f47" && f.action==Action::Special && f.variant==2){
    const int t=f.frame-f.move.start;if(t%17)return;f.touched=0;
    if(t<34)data={5,0,0,0};
  }
  if(p.id=="f47" && f.action==Action::Air && !f.variant){
    int t=f.frame-f.move.start;if(t==3)f.touched=0;
    if(t>=3)data={9,6,10,70};
  }
  if(p.id=="f49"){
    int t=f.frame-f.move.start;
    if(f.action==Action::FloorBlow){if(t>1 && t<9)return;if(t<9)direction=-direction;else if(t==9)f.touched=0;}
    else if(f.action==Action::Special && f.variant==2){
      if(t!=0 && t!=3 && t!=7 && t!=11 && t!=15 && t!=23)return;
      f.touched=0;
      data=t==23?Impact{3,9,14,83}:Impact{t?1.f:3.f,0,0,85};
    }else if(f.action==Action::Signature){
      if(f.f49.rushTarget<0 && t>=5){f.v.x=0;f.move.active=0;f.protection=0;return;}
      if(f.f49.rushTarget>=0 && t%5)return;
      f.touched=0;data=t==30?Impact{16,13,17,40}:Impact{f.f49.rushTarget>=0?8.f:t?2.f:3.f,0,0,0};
    }else if(f.action==Action::Tilt && f.variant==0){
      if(t>1 && t<8)return;
      if(t==8)f.touched=0;
      data=t>=8?Impact{8,7,9,32}:Impact{4,0,0,0};
    }else if(f.action==Action::Jab && f.variant==3){if(t%2)return;f.touched=0;}
    else if(f.action==Action::Heavy && f.variant==2){
      if(t>1 && t<7)return;
      if(t>=7){direction=-direction;if(t==7)f.touched=0;}
    }else if(f.action==Action::Heavy && f.variant==1 && t)data.damage=15;
    else if(f.action==Action::Special && !f.variant && !f.f49.uppercut && f.charge<87){
      data.damage=std::max(f.f49.fromAir?6.4f:8.f,data.damage-(t>=6?4.f:t>=3?2.f:0.f));
    }
  }
  const bool f80sun=p.id=="f80";
  if((p.id=="f79"||p.id=="f80")){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Jab&&v==3){if((t-f.move.start)%4)return;f.touched=0;}
    if(f.action==Action::Heavy&&v==1){
      if(f80sun){
        if(t!=9&&t!=12&&t!=17&&t!=22&&t!=26)return;
        f.touched=0;if(t==26)data={6,8,10,86};else if(t!=9)data.damage=1.5f;
      }else if(t>=17){if(t==17)f.touched=0;data={t>=24?12.f:13.5f,8,12,84};}
    }
    if(f.action==Action::Heavy&&v==2){
      if(t>=f.move.start+3&&t<f.move.start+6)return;
      if(t>=f.move.start+6){direction=-direction;if(t==f.move.start+6)f.touched=0;}
    }
    if(f.action==Action::Air){
      if(!v&&f80sun){if(t!=8&&t!=11&&t!=14)return;f.touched=0;if(t==11)data.damage=3;if(t==14)data={3,5,6,56};}
      if(!v&&!f80sun&&t>=17)data.damage=8;
      if(v==2&&t>=f.move.start+2)data.damage=f80sun?6.5f:12;
      if(v==4&&f80sun&&t>=16)data.damage=6;
      if(v==4&&!f80sun&&t==18)data={14,8,10,-75};
    }
    if(f.action==Action::Special){
      if(!v){
        bool full=f.f79.tier==2;
        if(f80sun){
          if(t!=9&&t!=20&&t!=30&&t!=40&&!(full&&t==49))return;
          data=t==(full?49:40)?Impact{full?17.f:6.f+f.charge*.13f,9,12,42}:Impact{full?4.f:2.f+.025f*f.charge,0,0,0};
        }else{
          if(!f.f79.tier&&t!=13&&t!=27&&t!=33)return;
          if(f.f79.tier==1&&t!=16&&t!=29&&t!=39&&t!=47)return;
          if(full&&t!=16&&t!=25&&t!=35&&t!=44&&t!=51)return;
          data=t==(full?51:f.f79.tier?47:33)?Impact{full?13.f:f.f79.tier?10.f:7.f,9,12,48}:Impact{float(3+f.f79.tier),0,0,0};
        }
        f.touched=0;
      }
      if(v==1&&!f80sun)data.damage=f.f79.extended?8.f:6.f;
      if(v==1&&f80sun){
        if(t!=18&&t!=25&&t!=32&&t!=39&&t!=46&&t!=54)return;
        f.touched=0;data=t==54?Impact{7,7,10,44}:Impact{t==18?2.f:2.5f,0,0,0};
      }
      if(v==2&&!f80sun){if(t>15&&t<41)return;if(t==41)f.touched=f.f79.locked;if(t>=41)data={5,0,0,0};}
    }
    if(f.action==Action::Signature){
      if(t!=20&&t!=98&&(f80sun?(t<30||t>94||(t-30)%4):(t<36||t>93||(t-36)%3)))return;
      f.touched=0;
    }
  }
  if(p.id=="f81"){
    int t=f.frame,c=f.f81.code,v=f.variant;
    if(f.action==Action::Tilt){
      if(c==4||c==5||c==15||!c&&v==1){
        if(t>f.move.start+2){
          if(c==4){
            if(t==30||t==49||t==67)f.touched=0;else return;
            data=t==67?Impact{10.5f,7,10,48}:Impact{3,0,0,0};
          }else{
            if(t!=(c==5?26:c==15?34:24))return;f.touched=0;
            data={c==5?10.5f:c==15?14.5f:10.f,7,10,c==15?43.f:78.f};
          }
        }
      }
      if(c==14)data.damage=t==20?22:t==21?18:t==22?16:14;
    }
    if(f.action==Action::Taunt){
      if(t!=18&&t!=31&&t!=47&&t!=62)return;
      f.touched=0;data=t==62?Impact{6,6,8,39}:Impact{t==18?6.f:3.f,0,0,0};
    }
    if(f.action==Action::Special){
      if(!v)data={float(11+f.f81.aim-int(f.startedAir)),6,9,40+20.f*f.f81.aim};
      if(v==1&&t>16)data={6,5,6,44};
      if(v==2)data.damage=t<=13?18:t<=15?16:t<=19?13:t<=24?10:7;
    }
    if(f.action==Action::Air){
      if(v==4&&t>=19){if(t==19)f.touched=0;data={15,6,9,55};}
      if(v==1&&t>=10||v==2&&t>=14)data.damage=10;
      if(v==3&&t>=7)data.damage=9;
    }
    if(f.action==Action::Signature){
      if(t!=20&&t!=39&&t!=82&&(t<43||t>79||(t-43)%4))return;
      f.touched=0;
    }
  }
  if(p.id=="f82"){
    int t=f.frame,v=f.variant;
    if(f.action==Action::Jab&&!v&&t==5)return;
    if(f.action==Action::Dash&&t>12)data.damage=t>18?7.2f:7.6f;
    if(f.action==Action::Tilt&&v==1){
      if(t<33&&(t>29||t%4>1))return;
      if(t==33||t<33&&t%4==0)f.touched=0;
      if(t>=33)data={4.6f,7,7,85};else if(t>=28)data.damage=1.2f;
    }
    if(f.action==Action::Heavy){
      if(!v&&t>=18)data.damage=13.8f;
      if(v==1){if(t>12&&t<16)return;if(t==16)f.touched=0;if(t>=16)data={14.6f,8,12,86};}
    }
    if(f.action==Action::Special&&v==2){
      int starts[]={9,17,20,24,27,31,41};bool window=false;
      for(int h:starts){if(t==h)f.touched=0;if(t>=h&&t<h+3)window=true;}
      if(!window)return;
      if(t>=41)data={4.6f,8,10,60};else if(t>=17)data.damage=2.1f;
    }
    if(f.action==Action::Signature){
      if(t==48||t==80)f.touched=0;
      if(t>26&&t!=48&&t!=80)return;
      if(t>=48)data=t==48?Impact{24,0,0,0}:Impact{10,14,18,44};
      else if(t>=23)data.damage=7;
    }
  }
  Impact common=data;
  if(p.id=="f48" && f.action!=Action::Grab)return;
  if(f.frame==f.move.start && data.damage>0 && f.action!=Action::Grab){
    for(auto& b:s.fighters)if(enemy(f,b) && s.profiles[b.profile].id=="f48" && !b.star_wait){
      auto pos=b.star_mode?b.star_pos:b.p+glm::vec2(.48f*b.facing,1.04f);
      auto g=pos-f.p;float x=g.x*direction;
      if(x>=-.3f && x<f.move.reach+.49f && std::abs(g.y-.9f)<1.2f){
        if(companion_depleted(b.star_health,data.damage)){b.star_wait=240;b.star_mode=0;cue(s,"hit_heavy");}
      }
    }
  }
  const bool young=p.id=="f22";
  const int beat=f.frame-f.move.start;
  const bool frog=p.id=="f50";
  const bool brawler=p.id=="f51";
  const bool ken=p.id=="f60e";
  const bool duel=p.id=="f60" || ken;
  if(duel){
    if(f.action==Action::Dash)data.damage=beat<4?12:8;
    if(ken && f.action==Action::Jab && f.strong_input && !f.close_input){
      if(beat && beat!=7)return;
      f.touched=0;data=beat?Impact{10,7,10,39}:Impact{6,0,0,0};
    }
    if(f.action==Action::Tilt && f.strong_input){
      if(!f.variant && !ken){
        if(beat && beat!=7)return;
        f.touched=0;data=beat?Impact{6,6,10,39}:Impact{3,0,0,0};
      }else if(f.variant==1)data.damage=12;
    }
    if(f.action==Action::Heavy)data.damage=!f.variant?16:f.variant==1?(beat<4?17:13.5f):16;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<4?8:4.5f;
      if(f.variant==3 && ken)data.damage=6.5f;
      if(f.variant==3 && !ken){
        if(beat && beat!=6)return;
        f.touched=0;data=beat?Impact{6,7,9,80}:Impact{5,0,0,0};
      }
    }
    if(f.action==Action::Special){
      if(!f.variant){
        if(!ken || f.command<4)return;
        if(f.command==5){
          if(beat && beat!=7)return;
          f.touched=0;data=beat?Impact{f.strong_input?12.f:5.f,6,10,55}:Impact{5,0,0,0};
        }else{
          if(beat!=(f.strong_input?7:0))return;
          data={12,8,10,f.strong_input?68.f:30.f};
        }
      }
      if(ken && f.variant==1){
        if(beat%6 || beat>18)return;
        f.touched=0;data=beat==18?Impact{3,7,9,35}:Impact{3,0,0,0};
        data.damage=(f.started_air && beat?2.f:3.f)*(f.command?1.16f:1);
      }
      if(ken && f.variant==2){
        if(beat%4 || beat>4*f.power)return;
        f.touched=0;
        float value=!f.power?13.f:f.power==1?(beat?6.f:8.f):!beat?2.2f:beat==4?8.f:6.5f;
        data=beat==4*f.power?Impact{value,7,10,78}:Impact{value,0,0,0};
        if(f.command)data.damage*=1.2f;
      }
      if(!ken && f.variant==2)data.damage=(beat>=5?7.f:13.f+f.power-(f.started_air?1:0))*(f.command?1.2f:1);
      if(f.variant==3)data.damage=f.power==2?17:f.power==1?10:12;
    }
    if(ken && f.action==Action::Signature){
      if(f.finisher_kind==1){
        if(beat%4 || beat>44)return;
        data=beat==44?Impact{7,10,17,49}:Impact{!beat?1.f:beat<=16?3.2f:beat==20?4.f:4.3f,0,0,0};
      }else{
        const int last=39+3*f.stored_light;
        if(beat%3 || beat>last)return;
        data=beat==last?Impact{13,10,16,81}:Impact{beat && f.stored_light?1.3f:1.2f,0,0,0};
      }
      f.touched=0;
    }else if(f.action==Action::Signature){
      if(f.finisher_kind==2)return;
      if(f.finisher_kind==1){
        if(beat%8 || beat>24)return;
        data=beat==24?Impact{20,10,15,80}:Impact{beat?10.f:1.f,0,0,0};
      }else{
        if(beat%4 || beat>24)return;
        data=beat==24?Impact{5,8,12,77}:Impact{2,0,0,0};
      }
      f.touched=0;
    }
  }
  const bool flock=p.id=="f59";
  if(flock){
    if(f.action==Action::Special)return;
    if(f.action==Action::Jab && f.variant==3){
      if(beat%3)return;
      f.touched=0;data=beat==12?Impact{3,7,9,45}:Impact{.4f,0,0,0};
    }
    if(f.action==Action::Dash)data.damage=beat<4?10:7;
    if(f.action==Action::Heavy){
      if(beat%6)return;
      f.touched=0;
      float tap=f.variant==0?4:f.variant==1?2.5f:5;
      data=beat==12?Impact{f.variant==0?9.f:f.variant==1?10.f:6.f,8,12,f.variant==1?82.f:36.f}:Impact{tap,0,0,0};
    }
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<4?11:5;
      if(f.variant==3){
        if(beat%6)return;
        f.touched=0;data=beat==12?Impact{6,7,10,80}:Impact{3,0,0,0};
      }
      if(f.variant==4){
        if(beat!=0 && beat!=7)return;
        f.touched=0;data=beat?Impact{10,7,11,-70}:Impact{5,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat%16)return;
      f.touched=0;data=beat==48?Impact{6,10,16,53}:Impact{beat==0?5.f:beat==16?10.f:24.f,0,0,0};
    }
  }
  const bool buggy=p.id=="f58";
  if(buggy) {
    auto stream=[&](int step,int end,float tap,float final_value,float angle) {
      if(beat%step || beat>end)return false;
      f.touched=0;data=beat==end?Impact{final_value,7,10,angle}:Impact{tap,0,0,0};return true;
    };
    if(f.action==Action::Jab && f.variant==3 && !stream(3,12,.5f,3,42))return;
    if(f.action==Action::Dash && !stream(3,15,2,4,42))return;
    if(f.action==Action::Tilt && f.variant==2 && !stream(4,8,2,6,36))return;
    if(f.action==Action::Heavy && f.variant==0 && !stream(3,15,1,11,38))return;
    if(f.action==Action::Heavy && f.variant==1 && !stream(3,15,!beat?1.f:beat==12?2.3f:1.3f,6,74))return;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<3?8:beat<6?7:5;
      if(f.variant==3)data.damage=beat<4?10:6.5f;
      if(f.variant==4 && !stream(2,16,1.5f,2.5f,70))return;
    }
    if(f.action==Action::Special){
      if(f.variant==0 || f.variant==3)return;
      if(f.variant==1){
        if(f.skid && f.frame>f.skid+7)return;
        float u=std::clamp((f.skid?f.skid-f.move.start:beat)/24.f,0.f,1.f);
        data.damage=f.skid?10+6.3f*u:5.2f+3.6f*u;
      }else if(!f.mallet || f.frame>=f.mallet+9)return;
    }
    if(f.action==Action::Signature && !stream(34,34,3,5,44))return;
  }
  if(p.mario){
    if(f.action==Action::Dash)data.damage=beat<5?8:6;
    if(f.action==Action::Tilt)data.damage=f.variant==1?5.5f:7;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<5?8:5;
      if(f.variant==1)data={beat<3?12.f:beat<7?14.f:10.f,7,10,beat>=3 && beat<7?-82.f:42.f};
      if(f.variant==2)data.damage=beat<5?10.5f:7;
      if(f.variant==3)data.damage=7;
      if(f.variant==4){
        if(beat%3)return;
        f.touched=0;data=beat==15?Impact{5.5f,5,9,68}:Impact{1.4f,0,0,0};
      }
    }
    if(f.action==Action::Heavy){
      if(f.variant==2){if(beat!=0 && beat!=6)return;f.touched=0;direction=beat?-f.facing:f.facing;data.damage=beat?12:10;}
      if(f.variant==1)data.damage=14;
    }
    if(f.action==Action::Special){
      if(f.variant==1)data.damage=7;
      if(f.variant==2){
        if(beat%2)return;
        f.touched=0;data=beat==12?Impact{3,7,10,77}:Impact{beat?.6f:5.f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat%6)return;
      f.touched=0;data={beat<12?2.f:beat<30?2.5f:3.f,beat==42?14.f:0.f,beat==42?19.f:0.f,37};
    }
  }
  const bool nova=p.id=="f78";
  if(nova){
    if(f.action==Action::Dash)data.damage=beat<5?13:7;
    if(f.action==Action::Tilt && f.variant==1){
      if(beat && beat<3)return;
      if(beat==3)f.touched=0;
      if(!beat)data={1,0,0,0};
    }
    if(f.action==Action::Tilt && f.variant==2)data.damage=beat<5?8:6;
    if(f.action==Action::Air && !f.variant)data.damage=8.5f;
    if(f.action==Action::Special){
      if(f.variant<2)return;
      if(f.variant==2){
        if(f.sky.octa){
          if(beat%3)return;
          f.touched=0;data=beat==21?Impact{7,8,10,55}:Impact{2.3f,0,0,0};
        }else if(beat>7)return;
      }else{
        if(beat%3)return;
        float u=std::min(1.f,f.sky.guard/18.f);
        bool counter=f.sky.guard>0;
        f.touched=0;data=beat==9?Impact{counter?6.5f+11.5f*u:5.f,counter?8.f:4.f,9,48}:Impact{counter?2+2*u:1.f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat && beat!=33 && beat!=69)return;
      f.touched=0;data=beat==69?Impact{15,18,23,45}:Impact{beat?10.f:7.f,0,0,0};
    }
  }
  const bool builder=p.id=="f77";
  if(builder){
    float factor=f.bench.used<0?.8f:f.bench.used==1?1.1f:f.bench.used==2?1.2f:f.bench.used==4?1.35f:1.f;
    if(f.action==Action::Jab || f.action==Action::Tilt && !f.variant || f.action==Action::Air && !f.variant)
      data={3.4f*factor,1.1f,2,25};
    if(f.action==Action::Dash)data.damage=(beat>=5?8.4f:10.4f)*factor;
    if(f.action==Action::Tilt && f.variant==1 || f.action==Action::Air && f.variant==3)data.damage=6.5f*factor;
    if(f.action==Action::Air){
      if(f.variant==1)data.damage=(beat<4?10.5f:12.f)*factor;
      if(f.variant==2)data.damage=(beat<3?11.5f:13.f)*factor;
      if(f.variant==4)return;
    }
    if(f.action==Action::Heavy && !f.variant)data.damage=15*factor;
    if(f.action==Action::Heavy && f.variant==1){
      if(beat%3 || (!beat && f.bench.used<0))return;
      f.touched=0;data=beat==30?Impact{14,9,12,84}:Impact{!beat?7.4f*factor:beat==3?1.f:.4f,0,0,0};
    }
    if((f.action==Action::Tilt || f.action==Action::Heavy) && f.variant==2){
      if(beat%3)return;
      bool lava=f.action==Action::Heavy;
      f.touched=0;data=beat==18?Impact{lava?14.f:6.4f,7,10,38}:Impact{lava?.6f:.8f,0,0,0};
    }
    if(f.action==Action::Special){
      if(f.variant!=2)return;
      data.damage=beat<10?5:3;
    }
    if(f.action==Action::Signature){
      if(beat && beat!=64)return;
      f.touched=0;data=beat?Impact{45,16,20,47}:Impact{15,0,0,0};
    }
  }
  const bool springs=p.id=="f76";
  if(springs){
    if(f.action==Action::Jab && f.variant==3){if(beat%4)return;f.touched=0;data={.5f,0,0,0};}
    if(f.action==Action::Heavy && !f.variant || f.action==Action::Tilt && !f.variant ||
       f.action==Action::Air && (f.variant==1 || f.variant==2))return;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=f.dragon_time || f.meter>=100?9.775f:8.5f;
      if(f.variant==4)data.damage=beat<5?11:9;
    }
    if(f.action==Action::Special){
      if(!f.variant && f.option)data={f.glove==0?6.f:f.glove==1?12.f:8.5f,6,9,46};
      else if(f.variant==2 && f.started_air && !f.power)data={f.dragon_time || f.meter>=100?10.35f:9.f,6,9,72};
      else return;
    }
    if(f.action==Action::Signature){
      if(beat && beat!=76 && (beat<8 || beat>59 || (beat-8)%3))return;
      f.touched=0;data=beat==76?Impact{15,17,20,45}:Impact{beat?.8f:10.f,0,0,0};
    }
  }
  const bool crest=p.id=="f75";
  if(crest){
    if(f.action==Action::Jab && f.variant==3){if(beat%4)return;f.touched=0;data={.4f,0,0,0};}
    if(f.action==Action::Heavy){
      if(f.variant==1){
        if(beat%4 || beat>12)return;
        f.touched=0;data=beat==12?Impact{10,10,12,83}:Impact{2,0,0,0};
      }
      if(f.variant==2){if(beat && beat!=12)return;data.damage=23;}
    }
    if(f.action==Action::Air){
      if(!f.variant || f.variant==3){
        int end=f.variant?8:12;
        if(beat%4 || beat>end)return;
        f.touched=0;data=beat==end?Impact{f.variant?5.5f:3.f,6,8,f.variant?77.f:45.f}:Impact{f.variant?3.f:2.5f,0,0,0};
      }
      if(f.variant==4)data.damage=19;
    }
    if(f.action==Action::Special){
      if(!f.variant)return;
      if(f.variant==2){
        if(beat && beat!=6 && beat!=21)return;
        f.touched=0;
      }
      if(f.variant==3 && beat && beat!=4)return;
    }
    if(f.action==Action::Signature){
      if(beat && beat!=34 && beat!=66)return;
      f.touched=0;data=beat==66?Impact{15,19,20,44}:Impact{beat?20.f:10.f,0,0,0};
    }
  }
  const bool terry=p.id=="f74";
  if(terry){
    if(f.action==Action::Jab && f.variant==1){
      if(beat && beat!=3)return;
      f.touched=0;data=beat?Impact{2,3,5,20}:Impact{1,0,0,0};
    }
    if(f.action==Action::Dash)data.damage=beat<5?13:10;
    if(f.action==Action::Heavy && f.variant==1)data.damage=beat<4?16:18;
    if(f.action==Action::Air){
      bool clean=beat<5;
      data.damage=!f.variant?(clean?7:5):f.variant==1?(clean?11:8):f.variant==2?(clean?15:12):f.variant==3?9:15;
    }
    if(f.action==Action::Special){
      bool held=f.strong_input;
      if(!f.variant){
        if(f.command==6){
          if(beat<19 && f.power)return;
          if(beat==19){if(!f.power)return;f.touched=0;}
          data=beat==19?Impact{20,14,16,48}:Impact{5,0,0,0};
        }else if(f.command!=5)return;
      }else if(f.variant==1){
        if(f.command==8 || f.command==2){
          if(beat && beat!=5 && beat!=10)return;
          f.touched=0;
        }else data.damage=beat>=5?(f.command==1?14:12):(f.command==1?16:13)+(held?1:0);
      }else if(f.variant==2){
        bool charged=f.command==4;
        if(beat%(charged?2:4))return;
        f.touched=0;
        data=beat==16?Impact{(charged?8.f:7.f)+(held?2:0),8,10,82}:Impact{!beat?(charged?4.5f:4.f):.3f,0,0,0};
      }else{
        if(beat && beat!=5 && beat<17)return;
        if(beat<=17)f.touched=0;
        bool cmd=f.command==3;
        data=beat<17?Impact{(beat?2.f:1.f)*(cmd?1.2f:1.f),0,0,0}:
          Impact{beat>=21?(cmd?16.8f:14.f):(cmd?13.2f:12.f),8,10,cmd && held?-63.f:42.f};
      }
    }
    if(f.action==Action::Signature){
      if(beat && beat!=12 && beat!=24 && beat!=38 && beat!=52 && beat!=61 && beat!=76)return;
      f.touched=0;data=beat==76?Impact{10,19,21,44}:Impact{beat==24?18.f:6.f,0,0,0};
    }
  }
  const bool pair=p.id=="f73";
  if(pair){
    if(f.action==Action::Jab && f.variant==3){
      if(beat%4)return;
      f.touched=0;data={.4f,0,0,0};
    }
    if(f.action==Action::Dash)data.damage=beat<5?12:8;
    if(f.action==Action::Heavy){
      // Shared heavy-attack scaling runs after per-hit base damage.
      if(f.variant==1){
        if(beat%3 || beat>21)return;
        f.touched=0;data=beat==21?Impact{3.5f,10,14,82}:Impact{(beat?1.5f:1.f),0,0,0};
      }else data.damage=(!f.variant?16:15);
    }
    if(f.action==Action::Air){
      if(!f.variant){
        if(beat%3 || beat>21)return;
        f.touched=0;data=beat==21?Impact{4.1f,7,9,50}:Impact{.8f,0,0,0};
      }else if(f.variant==1)data.damage=beat<5?15:12;
      else if(f.variant==2 || f.variant==3){
        int last=f.variant==2?8:6;
        if(beat>last || beat%(f.variant==2?4:6))return;
        f.touched=0;data=beat==last?Impact{f.variant==2?4.8f:5.8f,7,10,f.variant==2?31.f:81.f}:Impact{1.6f,0,0,0};
      }else data.damage=10;
    }
    if(f.action==Action::Special){
      if(f.variant!=1 || f.option<0 || !f.wing_ticks)return;
      data.damage=beat<9?22:16;
    }
    if(f.action==Action::Signature){
      if(beat!=65 && (beat>56 || beat%8))return;
      f.touched=0;data=beat==65?Impact{16.3f,17,18,50}:Impact{beat?4.f:10.f,0,0,0};
    }
  }
  const bool hero=p.id=="f72";
  if(hero){
    if(f.action==Action::Tilt && !f.variant){
      if(beat && beat!=7)return;
      f.touched=0;data=beat?Impact{8,6,10,45}:Impact{5,0,0,0};
    }
    if(f.action==Action::Special){
      if(!f.variant)return;
      if(f.variant==1){
        if(f.power<=0 && beat && (beat!=5 || f.power<0))return;
        if(f.power==1 && beat && beat!=7)return;
        if(f.power==2 && beat && beat!=6 && beat!=11 && beat!=16 && beat!=22)return;
        f.touched=0;
      }
      if(f.variant==2){
        int end=f.power==2?25:f.power==1?15:0;
        if(f.power<0 || beat>end || beat%5)return;
        f.touched=0;
        data=beat==end?Impact{f.power?4.f:7.f,7,9,72}:Impact{3,0,0,0};
      }
      if(f.variant==3){
        if(f.spell<0 || f.spell>13)return;
        if(f.spell<=3 || f.spell==12){if(beat && beat!=6)return;f.touched=0;}
        else if(f.spell==13){if(beat%4 || beat>32)return;f.touched=0;}
        else if(beat && f.spell!=11)return;
      }
    }
    if(f.action==Action::Signature){
      if(beat && beat!=61)return;
      f.touched=0;
      data=beat?Impact{33,17,18,50}:Impact{7,0,0,0};
    }
  }
  const bool mask=p.id=="f71";
  float echo=0;
  if(mask){
    auto pair=[&](float n,float bonus,bool last=true){
      data.damage=n;echo=f.spirit_ticks?bonus:0;
      if(!last)data.base=data.growth=0;
    };
    if(f.action==Action::Jab)pair(!f.variant?2:f.variant==1?1.5f:4,f.variant==2?3:.7f);
    if(f.action==Action::Dash || (f.action==Action::Tilt && !f.variant) || (f.action==Action::Air && f.variant==1)){
      if(beat && beat!=7)return;
      f.touched=0;
      if(!beat)pair(f.action==Action::Tilt?3:2,0,false);
      else if(f.action==Action::Dash)pair(6,6);
      else pair(5,f.action==Action::Tilt?5:8);
    }
    if(f.action==Action::Tilt){
      if(f.variant==1){
        if(beat%3)return;
        f.touched=0;pair(!beat?4:1,!beat?0:beat==12?3.9f:.7f,beat==12);
      }else if(f.variant==2)pair(6,7);
    }
    if(f.action==Action::Air){
      if(!f.variant)pair(7,4);
      if(f.variant==2)pair(9,7);
      if(f.variant==3){
        if(beat%3)return;f.touched=0;
        pair(beat<12?.75f:3,beat<12?0:7,beat==12);
      }
      if(f.variant==4){pair(8,8);data.angle=echo?-67:49;}
    }
    if(f.action==Action::Heavy)pair(f.variant?12:14,!f.variant?8:f.variant==1?5:6);
    if(f.action==Action::Special){
      if(f.variant==1 || f.variant==3 || (f.variant==2 && (f.levin || f.power || beat>6)))return;
      if(!f.variant){
        if(!f.option && (beat>8 || beat%4 || (!f.spirit_ticks && beat)))return;
        if(f.option==1 && (beat>6 || beat%6 || (!f.spirit_ticks && beat)))return;
        if(f.option==2 && beat)return;
        if(f.option==3 && (beat>4 || beat%4 || (!f.spirit_ticks && beat)))return;
        f.touched=0;
      }
    }
    if(f.action==Action::Signature){
      if(beat && beat!=92 && (beat<24 || beat>60 || (beat-24)%6))return;
      if(beat && !f.power)return;
      f.touched=0;
      data=beat==92?Impact{13,18,26,46}:Impact{beat?4.8f:3.f,0,0,0};
    }
  }
  const bool plant=p.id=="f70";
  if(plant){
    if(f.action==Action::Jab && f.variant==3){
      if(beat%4)return;
      f.touched=0;
      if(beat==16)data={3.4f,6,7,47};
    }
    if(f.action==Action::Dash)data.damage=beat<5?10:7;
    if(f.action==Action::Tilt && !f.variant){
      if(beat && beat!=7)return;
      if(beat)f.touched=0;
      data=beat?Impact{6,6,9,41}:Impact{5.5f,0,0,0};
    }
    if(f.action==Action::Heavy && f.variant==1){
      if(beat && beat!=7)return;
      if(beat)f.touched=0;
      data=beat?Impact{12,7,12,86}:Impact{3,0,0,0};
    }
    if(f.action==Action::Air){
      if(!f.variant){
        if(beat%4)return;
        f.touched=0;data=beat==16?Impact{3,5,9,52}:Impact{2,0,0,0};
      }else if(f.variant!=1)data.damage=f.variant==2?14.5f:f.variant==3?10:beat<5?11:9;
    }
    if(f.action==Action::Special){
      if(f.variant<2)return;
      if(f.variant==2){
        if(f.slope || beat%6)return;
        f.touched=0;data=beat==48?Impact{4,5,10,72}:Impact{1.2f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat && beat!=40 && beat!=61 && beat!=80)return;
      f.touched=0;
      data=beat==80?Impact{20,16,19,56}:Impact{beat?5.f:4.f,0,0,0};
    }
  }
  const bool tiger=p.id=="f69";
  if(tiger){
    if(f.action==Action::Dash)data.damage=beat<5?13:9;
    if(f.action==Action::Special){
      if(f.variant==1 || f.variant==3)return;
      if(!f.variant){
        if(beat%9>=5)return;
        if(!(beat%9))f.touched=0;
      }
      if(f.variant==2){
        if(f.slope){
          if(f.frame!=f.slope)return;
          f.touched=0;
        }else{
          if(beat!=0 && beat!=5 && beat!=10 && beat!=15 && beat!=25 && beat!=32)return;
          f.touched=0;
          data=beat==32?Impact{13,9,13,-66}:Impact{beat==0?2.5f:beat==5?3.f:beat==10?4.f:beat==15?5.f:3.5f,0,0,0};
        }
      }
    }
    if(f.action==Action::Signature){
      if(beat!=0 && beat!=5 && beat!=20 && beat!=38 && beat!=56 && beat!=86)return;
      if(beat && !f.power)return;
      f.touched=0;
      data=beat==86?Impact{7,19,27,48}:Impact{!beat?3.f:beat==5?2.f:7.f,0,0,0};
    }
  }
  const bool town=p.id=="f68";
  if(town){
    if(f.action==Action::Special || f.action==Action::Dash)return;
    if(f.action==Action::Air){
      if(f.variant==1 || f.variant==2)return;
      data.damage=beat<5?10:!f.variant?6:5;
    }
    if(f.action==Action::Heavy){
      if(!f.variant)data.damage=beat<5?17:8;
      if(f.variant==1){
        if(beat && beat<6)return;
        if(beat==6)f.touched=0;
        data=beat?Impact{beat<10?12.f:10.f,7,11,80}:Impact{2,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat && beat!=24 && beat!=47 && beat!=71)return;
      f.touched=0;
      data=beat==71?Impact{15,12,14,50}:Impact{!beat?5.f:beat==24?10.f:20.5f,0,0,0};
    }
  }
  const bool regal=p.id=="f67";
  if(regal){
    if(f.action==Action::Dash)data.damage=beat<6?15:11;
    if(f.action==Action::Special){
      if(f.variant!=2 || beat%12)return;
      f.touched=0;
    }
    if(f.action==Action::Signature){
      if(beat && beat!=14 && beat!=39 && beat!=64)return;
      f.touched=0;data=beat==64?Impact{10,12,13,47}:Impact{beat==39?25.f:beat==14?10.f:3.f,0,0,0};
    }
  }
  const bool relic=p.relic();
  if(relic){
    if(f.action==Action::Jab && f.variant==2){
      if(beat%4)return;
      f.touched=0;data=beat==16?Impact{2.5f,5,9,42}:Impact{.5f,0,0,0};
    }
    if(f.action==Action::Jab && f.variant==3){
      if(beat%6)return;f.touched=0;
      if(f.slope)direction=f.slope;
    }
    if(f.action==Action::Dash || (f.action==Action::Special && f.variant==2)){
      if(beat%4)return;
      f.touched=0;
      if(f.action==Action::Dash)data=beat==20?Impact{3.5f,6,9,50}:Impact{1.7f,0,0,0};
      else data=beat==20?Impact{6,7,10,78}:Impact{beat?1.5f:2.f,0,0,0};
    }
    if(f.action==Action::Tilt && f.variant==2){
      if(beat>=4 && (!f.option || beat<12))return;
      if(beat==12)f.touched=0;
      if(beat>=12)data={beat<16?7.f:3.5f,6,9,47};
    }
    if(f.action==Action::Air && !f.variant){
      if(beat%3)return;
      f.touched=0;data=beat==18?Impact{4,5,8,47}:Impact{1,0,0,0};
    }
    if(f.action==Action::Special && f.variant!=2)return;
    if(f.action==Action::Signature){
      if(beat && beat!=31 && beat!=58)return;
      f.touched=0;data=beat==58?Impact{10,11,14,64}:Impact{beat?35.f:3.f,0,0,0};
    }
  }
  const bool wyrm=p.id=="f65";
  if(wyrm){
    if(f.action==Action::Jab && f.variant==3){
      if(beat%3)return;
      f.touched=0;data=beat==12?Impact{2,6,9,43}:Impact{.7f,0,0,0};
    }
    if(f.action==Action::Air && f.variant==1){
      if(beat%6)return;
      f.touched=0;if(beat<12)data={3,0,0,0};
    }
    if(f.action==Action::Special){
      if(!f.variant || (f.variant==1 && (f.levin || f.caught>=0)))return;
      if(f.variant==2)data.damage=f.option==3?15:f.option?16:18;
      if(f.variant==3){if(beat && beat!=8)return;f.touched=0;}
    }
    if(f.action==Action::Signature){
      if(beat>7 && beat!=28 && beat!=60)return;
      if(beat>=28){f.touched=0;data=beat==28?Impact{40,0,0,0}:Impact{15,9,12,-78};}
    }
  }
  const bool ink=p.id=="f64";
  if(ink){
    if(f.action==Action::Jab && f.variant==3){
      if(beat%3)return;
      if(beat<12 && f.uses[0])--f.uses[0];
      else if(beat<12)return;
      f.touched=0;data=beat==12?Impact{2.5f,6,9,43}:Impact{.4f,0,0,0};
    }
    if(f.action==Action::Dash && beat>=4)data.damage=6;
    if((f.action==Action::Tilt && f.variant==2) || (f.action==Action::Air && f.variant==3)){
      if(beat && beat!=8)return;
      f.touched=0;
      bool air=f.action==Action::Air;
      data=beat?Impact{air?6.5f:6.f,7,11,76}:Impact{air?4.5f:3.f,0,0,0};
    }
    if(f.action==Action::Heavy && f.variant){
      if(beat && beat!=(f.variant==1?8:12))return;
      f.touched=0;
      if(f.variant==1 && !beat)data={4,0,0,0};
      if(f.variant==2 && beat)direction=-f.facing;
    }
    if(f.action==Action::Special && (!f.variant || f.variant==3))return;
    if(f.action==Action::Signature){
      if(beat%3)return;
      f.touched=0;data=beat==96?Impact{8,11,17,42}:Impact{1,0,0,0};
    }
  }
  const bool witch=p.id=="f63";
  if(witch){
    if(f.action==Action::Dash)data.damage=beat<5?10:8;
    if(f.action==Action::Jab && f.variant==3){
      if(beat%3 && beat!=16)return;
      f.touched=0;data=beat==16?Impact{5,6,10,44}:Impact{beat>=12?.5f:.2f,0,0,0};
      if(beat==15)return;
    }
    if(f.action==Action::Tilt && f.variant<2){
      if(!f.variant){
        if(beat%10 || beat/10>f.option)return;
        f.touched=0;data=beat==20?Impact{7,6,10,68}:Impact{3,0,0,0};
      }else{
        if(beat==8)f.touched=0;
        data=beat>=8?Impact{6,6,10,84}:Impact{beat>=4?2.f:1.5f,0,0,0};
      }
    }
    if(f.action==Action::Heavy && f.variant==2){
      if(beat==8)f.touched=0;
      if(beat>=4 && beat<8)return;
      data=beat<4?Impact{5,0,0,0}:Impact{beat<11?16.f:15.f,8,14,35};
    }
    if(f.action==Action::Air){
      if(f.variant==1){
        if(beat%9 || beat/9>f.option)return;
        f.touched=0;data=beat==18?Impact{7,6,10,51}:Impact{beat?3.3f:4.f,0,0,0};
      }else if(!f.variant || f.variant==3){
        if(beat>=8){
          if(beat!=10 || !f.option)return;
          f.touched=0;data={3,6,9,59};
        }else data.damage=f.variant==3?7.5f:beat>=4?6:8;
      }
      if(f.variant==4)data={7,0,0,0};
    }
    if(f.action==Action::Special){
      if(!f.variant || f.variant==3)return;
      if(f.variant==1){
        if(f.started_air){
          if(beat>11)return;
          data=f.reverse?Impact{6.5f,0,0,0}:Impact{beat<2 || beat>=8?6.f:7.f,5,9,48};
        }else if(beat<14)data={beat<4?8.f:beat<9?7.5f:7.f,0,0,0};
        else{
          if(!f.option || beat!=17)return;
          f.touched=0;data={5,6,8,75};
        }
      }else{
        if(beat && beat!=21 && (beat<5 || beat>17 || (beat-5)%3))return;
        f.touched=0;
        data=beat==21?Impact{3,5,8,69}:Impact{beat?.2f:f.started_air?2.f:3.f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(f.chain_target<0 || (beat!=0 && beat!=10 && beat!=20 && beat!=30 && beat!=42 && beat!=55))return;
      if(beat==42 && f.power<8)return;
      f.touched=0;data=beat==55?Impact{10,10,12,49}:Impact{beat==42?13.f:7.f,0,0,0};
    }
  }
  const bool tide=p.id=="f62";
  if(tide){
    if(f.action==Action::Jab && f.variant==3){
      if(beat%3)return;
      f.touched=0;data=beat==12?Impact{3,6,9,43}:Impact{.5f,0,0,0};
    }
    if(f.action==Action::Dash){
      if(beat%4)return;
      f.touched=0;data=beat==20?Impact{3,7,10,53}:Impact{2,0,0,0};
    }
    if(f.action==Action::Air && f.variant==4){
      if(beat%4)return;
      f.touched=0;data={2,0,0,0};
    }
    if(f.action==Action::Special){
      if(f.variant==3)return;
      if(!f.variant){
        if(!f.option || f.frame!=f.slope)return;
        data.damage=10+.5f*f.power;
      }
      if(f.variant==1){
        if(beat){
          int t=f.frame-f.slope;
          if(f.option<2 || t>10)return;
          if(!t || (f.option==3 && t==3))f.touched=0;
          if(f.option==3 && t<3)data={5,0,0,0};
          else {
            if(f.option==3)direction=-f.facing;
            data={t<6?12.f:7.f,7,11,42};
          }
        }
      }
      if(f.variant==2){
        if(beat%4)return;
        f.touched=0;
        data=beat==24?Impact{3,7,13,82}:Impact{beat?1.2f:4.5f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat%4 || (beat && f.chain_target<0))return;
      f.touched=0;data=beat==60?Impact{13,13,18,71}:Impact{beat?1.5f:7.f,0,0,0};
    }
  }
  const bool cloud=p.id=="f61";
  if(cloud){
    if(f.action==Action::Dash && beat>=5)data.damage=8;
    if(f.action==Action::Heavy && f.variant!=1){
      if(beat%8)return;
      f.touched=0;
      if(f.variant==2)data=beat?Impact{11,8,12,37}:Impact{3,0,0,0};
      else data=beat==16?Impact{13,8,14,41}:Impact{3,0,0,0};
    }
    if(f.action==Action::Special){
      if(!f.variant || (f.variant==3 && !f.levin))return;
      if(f.variant==1){
        if(beat!=0 && beat!=9 && beat!=18 && beat!=23 && beat!=28)return;
        if((beat==9 && f.option<1) || (beat>=18 && f.option<2))return;
        f.touched=0;
        data=beat==28?Impact{f.levin?10.f:6.f,8,13,43}:Impact{beat?3.f:f.levin?5.f:4.f,0,0,0};
      }
      if(f.variant==2){
        if(beat!=0 && beat!=5 && !(f.option && f.frame==f.slope))return;
        f.touched=0;
        data=f.levin?(beat?Impact{7,7,12,77}:Impact{6,0,0,0}):Impact{beat?4.f:3.f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat%4 || (beat && f.chain_target<0))return;
      f.touched=0;
      data=beat==72?Impact{10,12,19,42}:Impact{!beat?1.f:beat==4?3.f:beat==64?5.f:beat==68?4.f:2.2f,0,0,0};
    }
  }
  const bool arts=p.id=="f57";
  if(arts) {
    if(f.action==Action::Jab && f.variant==2 && beat>=2)data.damage=4.2f;
    if(f.action==Action::Heavy) {
      if(f.variant==2) {
        if(beat%5)return;
        f.touched=0;
      }else{
        if(beat!=0 && beat!=8)return;
        f.touched=0;
        data=beat?Impact{13.5f,8,12,f.variant?80.f:40.f}:Impact{f.variant?4.5f:5.5f,0,0,0};
      }
    }
    if(f.action==Action::Air && f.variant>=3) {
      if(beat!=0 && beat!=8)return;
      f.touched=0;data=beat?Impact{10.5f,7,10,f.variant==3?79.f:-52.f}:Impact{5.5f,0,0,0};
    }
    if(f.action==Action::Special) {
      if(!f.variant || f.variant==3)return;
      if(f.variant==2){
        if(beat==10)f.touched=0;
        if(beat>=10)data={5.5f,7,11,68};
        else data={beat<4?6.f:5.f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat%4)return;
      f.touched=0;data=beat==52?Impact{5,12,15,44}:Impact{beat==0?3.f:2.f,0,0,0};
    }
  }
  const bool tome=p.id=="f56";
  if(tome) {
    if(f.action==Action::Dash && beat>=3)data.damage=6;
    if(f.action==Action::Jab && f.variant==3) {
      if(beat%3)return;
      f.touched=0;data=beat==12?Impact{2,5,8,38}:Impact{.9f,0,0,0};
    }
    if(f.action==Action::Air) {
      const float bronze[]={6.9f,7.5f,9,7.8f,7.2f},lightning[]={11.5f,12.5f,15,13,11};
      data.damage=!f.levin?bronze[f.variant]:beat<4 || !f.variant?lightning[f.variant]:f.variant==4?8:5;
    }
    if(f.action==Action::Heavy) {
      const float bronze[]={9.6f,9,8},lightning[]={16,15,15};
      data.damage=!f.levin?bronze[f.variant]:beat>=5?(f.variant==2?12:10):
        f.variant==1 && beat<2?10:lightning[f.variant];
    }
    if(f.action==Action::Special) {
      if(f.variant<2)return;
      if(f.variant==2){
        if(beat && beat!=10)return;
        f.touched=0;data=beat?Impact{7,7,9,78}:Impact{5,0,0,0};
      }else{
        if(beat%5)return;
        f.touched=0;data={2,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat%3)return;
      f.touched=0;data=beat==66?Impact{18,12,15,44}:Impact{beat==0?2.f:beat==3?3.f:1.3f,0,0,0};
    }
  }
  const bool orchard=p.id=="f55";
  if(orchard) {
    if(f.action==Action::Dash || (f.action==Action::Air && f.variant==4)) {
      if(beat%4)return;
      f.touched=0;data=beat==12?Impact{f.action==Action::Dash?4.f:7.f,6,8,48}:Impact{2,0,0,0};
    }
    if(f.action==Action::Air && f.variant==0)data.damage=beat<3?10:beat<6?8.5f:6;
    if(f.action==Action::Air && f.variant==2 && beat>=4)data.damage=7;
    if(f.action==Action::Heavy) {
      if(f.variant==1) {
        if(beat==0) data={3,0,0,0};
        else if(beat<5)return;
        else {if(beat==5)f.touched=0;data.damage=beat<8?14:8;}
      }
      if(f.variant==2)data.damage=beat<5?13:7;
    }
    if(f.action==Action::Special) {
      if(f.variant==0 || f.variant==3)return;
      if(f.variant==1) {
        if(beat<Fighter::pellet_step)data={4,0,0,0};
        else {if(beat==Fighter::pellet_step)f.touched=0;data.damage=6+6*f.charge/48.f;}
      }
      if(f.variant==2) {
        int phase=std::clamp(f.slope,1,3);
        data.damage=beat<5?4.f+phase:phase==1?7.f:phase==2?8.42f:10.f;
      }
    }
    if(f.action==Action::Signature) {
      data=beat<32?Impact{20,0,0,0}:Impact{28,13,16,39};
      if(beat>=32)direction=-f.facing;
    }
  }
  const bool halo=p.id=="f54";
  if(halo) {
    if(f.action==Action::Special) return;
    auto cycle=[&](int n,int last,float light,float finish,float angle) {
      if(beat% n || beat>last) return false;
      f.touched=0;data=beat==last?Impact{finish,7,10,angle}:Impact{light,0,0,0};return true;
    };
    if(f.action==Action::Jab && f.variant==3 && !cycle(3,12,.6f,3.5f,34)) return;
    if(f.action==Action::Dash && beat>=3)data.damage=7;
    if(f.action==Action::Tilt) {
      if(!f.variant && !cycle(8,8,6,7,40))return;
      if(f.variant==1 && !cycle(3,15,1.4f,2.5f,73))return;
    }
    if(f.action==Action::Air) {
      if(!f.variant && !cycle(3,18,1.4f,5.1f,58))return;
      if(f.variant==3 && !cycle(3,15,1,5,82))return;
    }
    if(f.action==Action::Signature && !cycle(3,36,2.4f,12,42))return;
  }
  const bool prism=p.id=="f53";
  if(prism) {
    auto combo=[&](int step,int end,float open,float loop,float finish,float angle){
      if(beat>end || beat%step) return false;
      f.touched=0;
      data=beat==end?Impact{finish,7,10,angle}:Impact{beat?loop:open,0,0,0};return true;
    };
    if(f.action==Action::Jab && f.variant==2 && !combo(3,3,1,1,4.5f,36)) return;
    if(f.action==Action::Tilt && f.variant==1 && beat>=2) data.damage=8;
    if(f.action==Action::Heavy) {
      if(!f.variant && !combo(3,18,1.7f,1.7f,7.5f,40)) return;
      if(f.variant==1 && !combo(4,16,3,2.5f,7,82)) return;
      if(f.variant==2) {
        if(beat && beat!=10) return;
        f.touched=0;direction=beat?-f.facing:f.facing;data.damage=beat?14:11.5f;
      }
    }
    if(f.action==Action::Air) {
      if(f.variant==1) return;
      if(f.variant==2 && beat>=3) data.damage=11;
      if(f.variant==3 && !combo(3,18,1.7f,1.7f,4,80)) return;
    }
    if(f.action==Action::Special) {
      if(f.variant<2 || (f.variant==2 && f.option==2) || (f.variant==3 && f.option==1)) return;
      if(f.variant==2 && f.option==1) data.damage=beat<3?9:beat<8?8:6;
      if(f.variant==3 && beat>=4) return;
    }
    if(f.action==Action::Signature) {
      if(beat%2) return;
      f.touched=0;data=beat==40?Impact{5,11,13,40}:Impact{beat%4?1.8f:1.3f,0,0,0};
    }
  }
  const bool gale=p.id=="f52";
  if(gale) {
    auto chain=[&](int step,int last,float first,float middle,float end) {
      if(beat>last || beat%step) return false;
      f.touched=0;data=beat==last?Impact{end,7,11,51}:Impact{beat?middle:first,0,0,0};
      return true;
    };
    if(f.action==Action::Signature) return;
    if(f.action==Action::Heavy) {
      if(f.variant==1 && !chain(6,12,4,3,7)) return;
      if(f.variant==2) {
        if(beat!=0 && beat!=9) return;
        f.touched=0;direction=beat?-f.facing:f.facing;data.damage=beat?15:12;
      }
    }
    if(f.action==Action::Air) {
      if(f.variant==1 && !chain(4,8,3,3,5)) return;
      if(f.variant==4 && !chain(2,10,1.5f,1.5f,5)) return;
      if(f.variant==3 && beat>=3) data.damage=10;
    }
    if(f.action==Action::Special) {
      const float c=f.charge/48.f;
      if(!f.variant && (f.option!=2 || !chain(3,15,.8f+1.1f*c,.8f+1.1f*c,8+11.2f*c))) return;
      if(f.variant==1 && f.option==2) return;
      if(f.variant==1 && f.option==1) data.damage=8+10.5f*c;
      if(f.variant==2) {
        if(!f.option) {
          if(f.slope==-f.frame) data={3,0,0,0};
          else if(f.slope==f.frame) data={8,7,11,54};
          else if(beat==0 || beat==12) {f.touched=0;data={beat?3.f:4.f,0,0,0};}
          else return;
        }
        if(f.option==1 && !chain(3,18,2.2f,3,4)) return;
        if(f.option==2 && f.started_air && !chain(5,20,3,2,5)) return;
      }
      if(f.variant==3 && !f.option) return;
    }
  }
  if (brawler) {
    if (f.action==Action::Dash && beat>=3) data.damage=6;
    if (f.action==Action::Heavy && f.variant==1 && beat>=3) data.damage=10;
    if (f.action==Action::Air && f.variant==0 && beat>=3) data.damage=5;
    if (f.action==Action::Air && f.variant==4 && beat>=3) data.damage=12;
    auto sequence=[&](int stride,int last,float early,float end) {
      if (beat%stride || beat>last) return false;
      f.touched=0;
      data=beat==last?Impact{end,7,10,47}:Impact{early,0,0,0};
      return true;
    };
    if (f.action==Action::Air && f.variant==1 && !sequence(6,6,5,6)) return;
    if (f.action==Action::Jab && f.variant==3 && !sequence(3,12,.5f,2)) return;
    if (f.action==Action::Signature && !sequence(4,32,5.8f,10)) return;
    if (f.action==Action::Special) {
      if (f.variant==0 && !f.option) return;
      if (f.variant==0 && f.option==1 && !sequence(1,21,.4f,9.5f)) return;
      if (f.variant==1 && !f.option && !sequence(3,21,beat==18?1.5f:2.f,7)) return;
      if (f.variant==1 && f.option==2 && beat!=0 && beat!=10 && beat!=18) return;
      if (f.variant==2 && f.option==1 && !sequence(4,20,beat?1.5f:f.started_air?1.5f:3.f,6)) return;
      if (f.variant==2 && f.option==2 && !sequence(3,15,.8f,9)) return;
      if (f.variant==2 && !f.option) {
        if (!beat) data={4,0,0,0};
        else if (f.charge==1) data={6,0,0,0};
        else if (f.charge==3) data={4,7,8,62};
        else if (beat==13 && !f.grounded) data={3,0,0,0};
        else return;
        // Air and landing are alternatives for the same stroke. Preserve
        // the air-contact mask on landing, then reset for the shockwave.
        if(f.charge!=1 || beat<=13) f.touched=0;
      }
      if (f.variant==3) {
        if(f.option==2) return;
        if(f.option==1) {
          if (beat<9) return;
          data={f.started_air?7.f:10.f,6,10,f.started_air?-68.f:39.f};
        } else {
          if(f.charge==1) data={14,8,11,67};
          else if(!f.charge && beat%4==0) data={beat?1.f:6.f,0,0,0};
          else return;
          f.touched=0;
        }
      }
    }
  }
  if (frog) {
    if (f.action==Action::Special && f.variant!=1) return;
    if (f.action==Action::Jab && f.variant==3) {
      if (beat%3) return;
      f.touched=0;
      data=beat==12?Impact{2,4,6,44}:Impact{.5f,0,0,0};
    }
    if (f.action==Action::Signature) {
      if (beat%4 || (beat && !f.touched)) return;
      f.touched=0;
      data=beat==32?Impact{15,12,14,52}:Impact{beat?5.f:6.f,0,0,0};
    }
    if (f.action==Action::Heavy && f.variant==1) {
      if (beat!=0 && beat<7) return;
      if (beat==7) f.touched=0;
      data=beat==0?Impact{5,0,0,0}:Impact{beat>8?10.f:14.f,8,12,87};
    }
    if (f.action==Action::Air && f.variant==0 && beat>=3) data.damage=6;
    if (f.action==Action::Air && f.variant==2) {
      if (beat%3 || beat>6) return;
      f.touched=0;data=beat==6?Impact{6,7,9,33}:Impact{beat?2.5f:3.f,0,0,0};
    }
    if (f.action==Action::Air && f.variant==3) {
      if (beat%2) return;
      f.touched=0;data=beat==10?Impact{3,7,10,81}:Impact{1.3f,0,0,0};
    }
  }
  if (young) {
    if (f.action==Action::Jab && f.variant==3) {
      if (beat%3) return;
      f.touched=0;
      if (beat==12) data={2.5f,4,6,40};
    } else if (f.action==Action::Special) {
      if (f.variant!=2) return;
      const bool ground=f.move.active==31;
      if (beat%(ground?3:5)) return;
      f.touched=0;
      const bool end=beat==(ground?30:20);
      data=end?Impact{3,6,10,69}:Impact{ground?1.f:beat?2.f:3.f,0,0,0};
      if (ground) data.damage*=1.f+.6f*f.charge/48.f;
    } else if (f.action==Action::Signature) {
      if (beat%2 || (beat && !f.touched)) return;
      if (beat) f.touched=0;
      data=beat==32?Impact{15,11,15,37}:Impact{beat==0?1.f:beat==30?2.f:3.f,0,0,0};
    } else if (f.action==Action::Heavy) {
      if (beat%(f.variant==1?6:9)) return;
      f.touched=0;
      if (f.variant==0) data=beat?Impact{12,8,12,38}:Impact{6,0,0,0};
      if (f.variant==1) data=beat==12?Impact{8,8,12,80}:Impact{3,0,0,0};
      if (f.variant==2) {direction=beat?-f.facing:f.facing; data.damage=beat?12:13;}
    } else if (f.action==Action::Air) {
      if (f.variant==1 || f.variant==2) {
        if (beat%6) return;
        f.touched=0;
        data=beat?Impact{f.variant==1?8.f:7.f,7,9,40}:Impact{f.variant==1?6.f:5.f,0,0,0};
      } else if (f.variant==4 && f.charge) {
        if (f.v.y>0) return;
        if (f.charge==1) {f.charge=2;f.touched=0;}
        data={9,5,8,56};
      } else if (f.variant!=5) data.damage=f.variant==0?(beat<3?10:5):f.variant==3?(beat<3?15:12):(beat<3?18:15);
    }
  }
  const bool slap=p.kong && f.action==Action::Special && f.variant==3 && f.grounded;
  if(p.id=="f23"){
    int v=f.variant;
    if(f.action==Action::Dash)data.damage=beat<3?15:11;
    if(f.action==Action::Tilt && v!=1)data.damage=14;
    if(f.action==Action::Heavy && v==2){
      if(beat && beat!=12)return;
      f.touched=0;data=beat?Impact{15,8,11,43}:Impact{5,0,0,0};
    }
    if(f.action==Action::Air && !v){
      if(beat>3 && beat<11)return;
      if(beat==11)f.touched=0;
      data=beat>=11?Impact{beat<13?12.f:9.f,6,10,48}:Impact{beat<2?7.f:5.25f,0,0,0};
    }
    if(f.action==Action::Special){
      if(!v)data.damage=f.started_air?(f.option?40:38):f.option?37:30;
      if(v==1 && (f.option || f.caught>=0))return;
      if(v==2){
        if(f.option || f.caught>=0 || (beat>5 && beat<27))return;
        if(beat>=27)data={7,6,8,75};
      }
      if(v==3){if(f.option==23)return;data.damage=f.started_air?(beat<5?15:14):16;}
    }
    if(f.action==Action::Signature){
      if(beat>=4 && beat<21)return;
      if(beat==21)f.touched=0;
      data=beat<4?Impact{10,0,0,0}:Impact{beat<30?45.f:35.f,14,16,40};
    }
  }
  if(p.id=="f45"){
    int v=f.variant;
    if(f.action==Action::Signature || f.action==Action::Dash || f.action==Action::Air && (v==1 || v==2))return;
    if(f.action==Action::Special){
      if(v!=3 || f.option!=2)return;
      data={14,6,9,45};
    }
    if(f.action==Action::Tilt){
      if(v==1){if(beat && beat!=6)return;f.touched=0;data=beat?Impact{6,6,9,78}:Impact{5,0,0,0};}
      else data.damage=v?12:9;
    }
    if(f.action==Action::Heavy){
      if(v==1){if(beat%4)return;f.touched=0;data=beat==20?Impact{4.6f,8,12,82}:Impact{beat?1.5f:3.f,0,0,0};}
      else data.damage=v?6:beat<3?15:17;
    }
    if(f.action==Action::Air){
      constexpr float roots[][3]={{8,10,13},{4,5,6}};
      data.damage=v?roots[beat>=3][std::clamp(f.option-1,0,2)]:beat<3?9:5;
    }
  }
  if(p.id=="f43"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Tilt)data.damage=v==2?7:v?5:9;
    if(f.action==Action::Heavy){
      if(v==2 && beat==8)f.touched=0;
      data.damage=v==2?(beat<8?12:13):v?13:14;
    }
    if(f.action==Action::Air){
      if(!v && beat==6)f.touched=0;
      data.damage=v==5?4:v==4?(beat<3?16:14):v==3?(beat<3?14:11):v==2?8:v==1?13:beat<6?8.5f:7;
    }
    if(f.action==Action::Special){
      if(v!=2 || beat%(f.started_air?6:3))return;
      f.touched=0;
      float c=f.charge/48.f;
      data=f.started_air?(beat==24?Impact{4,7,9,76}:Impact{beat?2.f:4.f,0,0,0}):(beat==30?Impact{3+c,7,9,49}:Impact{1+.6f*c,0,0,0});
    }
  }
  if(p.id=="f40"){
    int v=f.variant;
    if(f.action==Action::Signature || f.action==Action::Special)return;
    if(!f.sprouts && (f.action==Action::Heavy || f.action==Action::Air && v || f.action==Action::Grab))return;
    if(f.action==Action::Dash){
      if(beat && beat!=6)return;
      f.touched=0;data=beat?Impact{4,7,9,46}:Impact{7,0,0,0};
    }
    if(f.action==Action::Tilt){
      if(v==1){if(beat%3)return;f.touched=0;data=beat==15?Impact{4,6,9,78}:Impact{.6f,0,0,0};}
      else data.damage=v?6:11;
    }
    if(f.action==Action::Air && !v){if(beat%3)return;f.touched=0;data=beat==12?Impact{2,6,9,55}:Impact{1.5f,0,0,0};}
  }
  if(p.id=="f38"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Dash)data.damage=beat<3?8:6;
    if(f.action==Action::Tilt){
      if(v==2)data.damage=6;
      else {if(beat && beat!=6)return;f.touched=0;data=beat?Impact{v?6.f:7.f,6,8,v?81.f:42.f}:Impact{v?2.f:4.f,0,0,0};}
    }
    if(f.action==Action::Heavy){
      if(v==1){if(beat%3)return;f.touched=0;data=beat==21?Impact{3,8,12,82}:Impact{beat?1.f:5.f,0,0,0};}
      else data.damage=v?12:14;
    }
    if(f.action==Action::Air){
      if(v==1 || v==3){
        if(beat%(v==1?3:6))return;
        f.touched=0;data=beat==(v==1?15:6)?Impact{v==1?3.f:8.f,6,8,v==1?40.f:81.f}:Impact{v==1?.8f:3.f,0,0,0};
      }else data.damage=v==4?(beat<3?8:beat<7?7:5):v==2?(beat<3?14:10):(beat<3?12:beat<7?8:5);
    }
    if(f.action==Action::Special){
      if(v==2)return;
      if(!v)data.damage=7+13*f.charge/48.f;
      else if(f.option)data={v==1?3.f:6.f,6,8,70};
      else if(v==1){if(beat==6)f.touched=0;data.damage=beat<6?5:7+3.9f*f.charge/48.f;}
      else{
        if(beat%4 || beat>16)return;
        f.touched=0;data=beat==16?Impact{4,7,9,53}:Impact{1.5f+.9f*f.charge/48.f,0,0,0};
      }
    }
  }
  if(p.id=="f35"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Dash)data.damage=beat<3?13:10;
    if(f.action==Action::Tilt)data.damage=v==2?10:v?8:11;
    if(f.action==Action::Heavy){
      if(!v)data.damage=19;
      if(v==1){
        if(beat && beat!=8)return;
        f.touched=0;data=!beat?Impact{5,0,0,0}:Impact{11,8,12,82};
      }
      if(v==2)data.damage=16;
    }
    if(f.action==Action::Air)data.damage=v==4?(beat<3?14:8):v==3?13:v==2?16:v?(beat<2?12:13):12;
    if(f.action==Action::Special){
      if(v==3 || !v && f.trainer==1)return;
      if(!f.trainer && !v){
        if(beat%6 || f.option && f.frame>f.option)return;
        f.touched=0;data={beat<30?2.f:1.f,0,0,0};
      }
      if(!f.trainer && v==1){
        if(f.option && f.frame!=f.option+5 || !f.option && f.frame>32)return;
        if(f.option)f.touched=0;
        data=f.option?Impact{18,9,12,43}:Impact{6,0,0,0};
      }
      if(!f.trainer && v==2){
        if(beat%4)return;
        f.touched=0;data=beat==20?Impact{4,6,9,74}:Impact{beat?2.f:5.f,0,0,0};
      }
    }
  }
  if(p.id=="f33"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Dash)data.damage=beat<3?8:7;
    if(f.action==Action::Tilt)data.damage=v==2?9:5;
    if(f.action==Action::Heavy){
      if(!v)data.damage=15;
      if(v==1){
        if(beat==1)return;
        if(beat==2)f.touched=0;
        data=!beat?Impact{3,0,0,0}:Impact{beat<4?12.f:beat<6?13.f:beat<9?10.f:beat<12?9.f:8.f,8,12,82};
      }
      if(v==2)data.damage=13;
    }
    if(f.action==Action::Air){
      if(v==2 || v==4){
        if(beat%3)return;
        f.touched=0;data=beat==15?Impact{v==2?6.f:4.f,6,9,v==2?42.f:-64.f}:Impact{v==2?1.f:1.5f,0,0,0};
      }else data.damage=v==3?7:v?(beat<3?7:6):(beat<3?10:7);
    }
    if(f.action==Action::Special){
      if(v==3 || !v && !f.trainer)return;
      if(!f.trainer && v==1)data.damage=8+5.9f*f.charge/48.f;
      if(!f.trainer && v==2){
        if(beat%3)return;
        f.touched=0;data=beat==21?Impact{3,6,9,74}:Impact{1.4f,0,0,0};
      }
    }
  }
  if(p.id=="f31"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Dash)data.damage=beat<3?11:8;
    if(f.action==Action::Tilt){
      if(!v){
        if(beat && beat!=8)return;
        f.touched=0;data=beat?Impact{11,7,10,49}:Impact{4,0,0,0};
      }else data.damage=v==1?(beat<3?14.5f:13.5f):12;
    }
    if(f.action==Action::Heavy){
      if(!v)data.damage=22;
      if(v==1){if(beat && beat!=24)return;f.touched=0;data=beat?Impact{14,9,12,79}:Impact{4,0,0,0};}
      if(v==2){if(beat==8)f.touched=0;data.damage=beat<8?12:14;}
    }
    if(f.action==Action::Air){
      if(!v || v==4){
        if(beat%4)return;
        f.touched=0;data=beat==12?Impact{v?10.f:12.f,6,10,v?-58.f:41.f}:Impact{v && !beat?4.f:3.f,0,0,0};
      }
      if(v==3)data.damage=beat<4?14:10;
    }
    if(f.action==Action::Special && v!=2)return;
  }
  if(p.id=="f29"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Dash)data.damage=beat<3?8:5;
    if(f.action==Action::Air && v!=1)data.damage=v==0?8:v==3?6.5f:v==4?6:v==5?5:12;
    if(f.action==Action::Tilt && v==1 || f.action==Action::Air && v==1 || f.action==Action::Heavy && !v){
      bool heavy=f.action==Action::Heavy;
      if(beat && beat!=(heavy?9:7))return;
      f.touched=0;data=beat?Impact{heavy?11.f:7.f,7,10,50}:Impact{5,0,0,0};
    }
    if(f.action==Action::Heavy && v==1 || f.action==Action::Special && v==2){
      if(beat%3)return;
      bool boot=f.action==Action::Special;
      f.touched=0;data=beat==18?Impact{boot?4.f:3.f,7,10,75}:Impact{beat?(boot?1.2f:.8f):boot?5.f:4.f,0,0,0};
    }
    if(f.action==Action::Special){
      if(!v)return;
      if(v==3)data=f.option?Impact{14,7,10,38}:Impact{8,6,8,-71};
    }
  }
  if(p.id=="f27"){
    int v=f.variant;
    if(f.action==Action::Jab){
      if(beat!=19 && (beat>15 || beat%3))return;
      f.touched=0;data=beat==19?Impact{2,5,8,69}:Impact{1,0,0,0};
    }
    if(f.action==Action::Tilt){
      if(!v){if(beat%6)return;f.touched=0;data=beat==12?Impact{4,5,9,61}:Impact{2,0,0,0};}
      if(v==2)data.damage=5;
    }
    if(f.action==Action::Heavy){
      if(!v)data.damage=16;
      if(v==1){if(beat%5)return;f.touched=0;data=beat==10?Impact{5,7,12,79}:Impact{beat?3.f:4.f,0,0,0};}
      if(v==2){if(beat==8)f.touched=0;data.damage=beat<8?10:13;}
    }
    if(f.action==Action::Air){
      if(v==1 || v==2){if(beat%4)return;f.touched=0;data=beat==8?Impact{v==1?3.f:4.f,6,9,42}:Impact{2,0,0,0};}
      else data.damage=!v?(beat<4?10:7.5f):v==3?4:6;
    }
    if(f.action==Action::Special){
      if(!v)data.damage=beat<5?12:8;
      if(v==1){if(beat%3)return;f.touched=0;data=beat==33?Impact{3,7,10,42}:Impact{1.1f,0,0,0};}
      if(v==2){
        if(beat>4 && beat!=17)return;
        if(beat==17)f.touched=0;
        data=beat==17?Impact{6,7,10,73}:Impact{beat>=3 || f.started_air?6.f:9.f,0,0,0};
      }
      if(v==3){if(!f.option)return;data.damage=f.slope*f.facing<0?(f.started_air?14:13):16;}
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || (beat!=50 && (beat<7 || beat>40 || (beat-7)%3))))return;
      f.touched=0;data=beat==50?Impact{10,10,15,44}:Impact{beat?2.3f:3.f,0,0,0};
    }
  }
  if(p.id=="f25e"){
    int v=f.variant;
    if(f.action==Action::Heavy){
      if(!v)data.damage=18;
      if(v==1){
        if(beat%3)return;
        f.touched=0;data=beat==12?Impact{10,8,13,83}:Impact{2,0,0,0};
      }
      if(v==2){if(beat==8)f.touched=0;data.damage=beat>=8?14.25f:12.35f;}
    }
    if(f.action==Action::Air){
      if(!v){
        if(beat && beat!=8)return;
        f.touched=0;data=beat?Impact{6.65f,6,9,46}:Impact{4.75f,0,0,0};
      }else data.damage=v==1?9.025f:v==2?10.925f:v==3?7.6f:11.85f;
    }
    if(f.action==Action::Special){
      if(!v)data.damage=f.charge==48?50.f:8.f+39.83f*f.charge/47.f;
      if(v==1){
        if(f.option<3)data={f.option<2?2.85f:3.75f,0,0,f.slope>0?79.f:f.slope<0?20.f:40.f};
        else if(f.slope<0){
          if(beat%3)return;
          f.touched=0;data=beat==12?Impact{4.2f,7,11,27}:Impact{2,0,0,0};
        }else data=f.slope?Impact{6.4f,7,11,82}:Impact{5.2f,8,11,38};
      }
      if(v==2){
        if(beat && beat!=5 && beat!=10 && beat!=18 && beat!=28)return;
        f.touched=0;data=beat==28?Impact{6,7,11,62}:Impact{beat==5 || beat==10?1.5f:6.f,0,0,0};
      }
      if(v==3 && !f.option)return;
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || beat!=14 && beat!=33))return;
      f.touched=0;data=beat==33?Impact{36,14,16,42}:Impact{beat?10.f:1.f,0,0,0};
    }
  }
  if(p.id=="f21e"){
    int v=f.variant;
    if(f.action==Action::Tilt && v==1)data.damage=beat<3?7.6f:8.075f;
    if(f.action==Action::Heavy){
      if(!v)data.damage=15;
      if(v==1){
        if(beat && beat!=3)return;
        f.touched=0;data=beat?Impact{14.25f,8,13,83}:Impact{3,0,0,0};
      }
      if(v==2){if(beat==8)f.touched=0;data.damage=beat>=8?14:9.5f;}
    }
    if(f.action==Action::Air){
      if(!v){
        if(beat && beat!=8)return;
        f.touched=0;data=beat?Impact{8.55f,6,9,46}:Impact{4.275f,0,0,0};
      }else data.damage=v==1?10.5f:v==2?11.875f:v==3?11.4f:12.35f;
    }
    if(f.action==Action::Special){
      if(!v)data.damage=8.575f+(23.f-8.575f)*f.charge/48;
      if(v==1){
        if(f.option<3)data={f.option<2?2.85f:3.325f,0,0,f.slope>0?79.f:f.slope<0?20.f:40.f};
        else if(f.slope<0){
          if(beat%3)return;
          f.touched=0;data=beat==12?Impact{4.275f,7,11,27}:Impact{2,0,0,0};
        }else data=f.slope?Impact{5.7f,7,11,82}:Impact{4.75f,8,11,38};
      }
      if(v==3 && !f.option)return;
    }
  }
  if(p.id=="f20"){
    int v=f.variant;
    if(f.action==Action::Jab && v==2){
      if(beat!=19 && (beat>15 || beat%3))return;
      f.touched=0;if(beat==19)data={3,6,7,43};
    }
    if(f.action==Action::Dash)data.damage=beat<3?10.5f:7.5f;
    if(f.action==Action::Tilt || f.action==Action::Heavy){
      if(v==1){
        if(beat && beat!=7)return;
        f.touched=0;
        data=f.action==Action::Tilt?(beat?Impact{4,5,8,81}:Impact{3.5f,0,0,0}):(beat?Impact{13,8,13,82}:Impact{4,0,0,0});
      }else if(!v)data.damage=f.action==Action::Tilt?6:beat<4?16:12;
    }
    if(f.action==Action::Air){
      if(v<2){
        if(beat%(v?3:4))return;
        f.touched=0;data=beat==(v?15:12)?Impact{4,5,8,51}:Impact{v?1.f:beat?2.f:3.f,0,0,0};
      }else data.damage=v==3?9:beat<4?13:v==2?7:8;
    }
    if(f.action==Action::Special){
      if(!v)return;
      if(v==1)data.damage=f.started_air?6:7;
      if(v==2){
        if(beat<20?(beat>12 || beat%6):((beat-20)%3))return;
        f.touched=0;data=beat==32?Impact{2,7,10,68}:Impact{beat==20?3.f:2.f,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || beat!=30 && beat!=54))return;
      f.touched=0;data=beat==54?Impact{10,11,14,41}:Impact{beat?30.f:3.f,0,0,0};
    }
  }
  if(p.id=="f18"){
    if(f.action==Action::Signature)return;
    if(f.action==Action::Dash)data.damage=beat<3?11.5248f:7.056f;
    if(f.action==Action::Tilt)data.damage=f.variant==1?7.4088f:10.584f;
    if(f.action==Action::Heavy){
      if(f.variant==1)data.damage=16.464f;
      if(f.variant==2){if(beat==7)f.touched=0;data.damage=beat<7?11.76f:14.112f;}
    }
    if(f.action==Action::Air){
      data.damage=!f.variant?(beat<4?5.88f:11.75f):f.variant==1?(beat<3?11.76f:beat<7?17.64f:10.584f):
        f.variant==2?(beat<4?14.112f:8.232f):f.variant==3?11.9952f:14.112f;
    }
    if(f.action==Action::Special){
      if(!f.variant)return;
      if(f.variant==2)data.damage=beat<3?14.112f:7.056f;
      if(f.variant==3){
        if(beat!=26 && beat%4)return;
        f.touched=0;data=beat==26?Impact{3.528f,7,11,66}:Impact{1.8816f,0,0,0};
        if(beat==24)return;
      }
    }
  }
  if(p.id=="f16"){
    int v=f.variant;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Special){
      if(v!=3)return;
      data={f.option?13.f:11.f,6,8,38};
    }
    if(f.action==Action::Jab && v==2){
      if(beat!=19 && (beat>15 || beat%3))return;
      f.touched=0;if(beat==19)data={2,6,7,43};
    }
    if(f.action==Action::Dash)data.damage=beat<3?7:5;
    if(f.action==Action::Tilt && v==1 || f.action==Action::Heavy || f.action==Action::Air && v==3){
      bool drill=f.action==Action::Air;
      int last=drill?10:f.action==Action::Tilt?8:v==0?9:v==1?4:7;
      if(beat && beat!=last && !(drill && (beat==3 || beat==6)))return;
      f.touched=0;
      if(beat!=last)data={drill?1.f:f.action==Action::Tilt?3.f:!v?5.f:v==1?15.f:4.f,0,0,0};
      else data.damage=drill || f.action==Action::Tilt?4:!v?8:v==1?11:6;
    }
  }
  if(p.id=="f15"){
    bool aid=!f.duo.lost && !f.duo.stagger;
    bool spin=f.action==Action::Tilt && f.variant==1;
    if(f.action==Action::Signature)return;
    if(f.action==Action::Special){
      if(!f.variant){
        if(beat!=0 && (beat!=2 || !aid))return;
        f.touched=0;data={3.5f,3,5,39};
      }else if(f.variant==1){
        if(beat%4)return;
        f.touched=0;
        if(beat==20)data={f.option?2.f:4.f,7,10,52};
        else data={f.option?1.3f:2.2f,0,0,0};
      }else if(f.variant==2){
        if(f.option)return;
        data={16,8,12,74};
      }else{
        if(beat%4)return;
        f.touched=0;data={1.8f,0,0,0};
      }
    }else if(f.action!=Action::Grab){
      bool second=spin?beat%3==2:beat==2;
      if((second && !aid) || (!second && (spin?beat%3!=0:beat!=0)))return;
      f.touched=0;
      if(f.action==Action::Dash)data.damage=6;
      if(f.action==Action::Tilt){
        if(spin)data=beat>=18?Impact{4,6,9,76}:Impact{.8f,0,0,0};
        else data.damage=f.variant?6:9;
      }
      if(f.action==Action::Heavy)data.damage=!f.variant?12:f.variant==1?11:13;
      if(f.action==Action::Air)data.damage=!f.variant?7:f.variant==1?12:f.variant==2?10:f.variant==3?9:8;
      if(second)data.damage*=.75f;
      else if(aid)data.base=data.growth=0;
    }
  }
  if(p.id=="f14"){
    if(f.action==Action::Dash)data.damage=beat<5?12:10;
    if(f.action==Action::Tilt){
      data.damage=f.variant==1?11:13;
      if(f.variant==2){
        if(beat && beat!=6)return;
        f.touched=0;data=beat?Impact{8,6,9,37}:Impact{7,0,0,0};
      }
    }
    if(f.action==Action::Heavy){
      if(!f.variant)data.damage=beat<5?23:17;
      if(f.variant==1){
        if(beat>5 && beat!=15)return;
        if(beat==15)f.touched=0;
        data.damage=beat==15?12:22;
      }
      if(f.variant==2){
        if(beat && beat!=9)return;
        f.touched=0;data.damage=beat?15:16;
      }
    }
    if(f.action==Action::Air){
      if(!f.variant){
        if(beat%4 || beat>12)return;
        f.touched=0;data=beat==12?Impact{6,7,9,48}:Impact{6,0,0,0};
      }else data.damage=f.variant==1?13:f.variant==2?19:f.variant==3?15:16;
    }
    if(f.action==Action::Special){
      if(!f.variant){
        if(beat%4)return;
        f.touched=0;data={1.8f,0,0,0};
      }
      if(f.variant==1 && (f.caught>=0 || f.option))return;
      if(f.variant==2){
        if(beat%3)return;
        f.touched=0;
        bool last=beat==(f.started_air?33:21);
        data=last?Impact{f.started_air?2.f:6.f,7,9,57}:Impact{!beat && f.started_air?7.f:1.f,0,0,0};
      }
      if(f.variant==3){
        if(f.option || (beat!=15 && (beat || f.started_air)))return;
        f.touched=0;data=beat?Impact{20,9,13,68}:Impact{4,0,0,0};
      }
    }
    if(f.action==Action::Signature)return;
  }
  if(p.id=="f13"){
    if(f.action==Action::Dash){
      if(beat && beat!=6)return;
      f.touched=0;data=beat?Impact{6,6,9,51}:Impact{4,0,0,0};
    }
    if(f.action==Action::Tilt)data.damage=f.variant==1?10:f.variant==2?7:beat<2?7:beat<6?8:6;
    if(f.action==Action::Heavy){
      if(!f.variant)data.damage=f.slope>0?18:f.slope<0?13.5f:15;
      if(f.variant==1)data.damage=beat<6?17:12;
      if(f.variant==2){
        if(beat%3)return;
        f.touched=0;data=beat==18?Impact{3,8,11,55}:Impact{2,0,0,0};
      }
    }
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<5?13:6;
      if(f.variant==1)data.damage=15;
      if(f.variant==2)data.damage=beat<5?12:7;
      if(f.variant==3){
        if(beat && beat!=6)return;
        f.touched=0;data=beat?Impact{6,6,9,77}:Impact{4,0,0,0};
      }
      if(f.variant==4){
        if(beat%4)return;
        f.touched=0;data=beat==12?Impact{5,6,9,53}:Impact{2,0,0,0};
      }
    }
    if(f.action==Action::Special){
      if(!f.variant){
        if(!f.option || beat%3 || beat>15)return;
        f.touched=0;data=beat==15?Impact{3.5f,6,9,54}:Impact{3.5f,0,0,0};
      }
      if(f.variant==2){
        if(beat!=22 && (beat%3 || beat>15))return;
        f.touched=0;data=beat>=15?Impact{2,4,6,71}:Impact{beat?1.f:3.f,0,0,0};
      }
      if(f.variant==3)return;
    }
    if(f.action==Action::Signature)return;
  }
  if(p.id=="f11"){
    if(f.action==Action::Jab){
      if(f.variant==2 && f.option)data={5,0,0,0};
      if(f.variant==3){if(beat%3)return;f.touched=0;}
    }
    if(f.action==Action::Dash)data.damage=beat<5?10:6;
    if(f.action==Action::Tilt)data.damage=f.variant==1?11:f.variant==2?10:f.slope?10:9;
    if(f.action==Action::Heavy){
      if(!f.variant)data.damage=f.slope?20:19;
      if(f.variant==1){
        if(beat && beat!=7)return;
        f.touched=0;data=beat?Impact{f.option?13.f:14.f,8,13,81}:Impact{7,0,0,0};
      }
      if(f.variant==2){
        if(beat && beat!=9)return;
        f.touched=0;data.damage=beat?18:14;
      }
    }
    if(f.action==Action::Air){
      if(!f.variant){
        if(beat && beat!=7)return;
        f.touched=0;data=beat?Impact{6,6,9,48}:Impact{4,0,0,0};
      }
      if(f.variant==1)data.damage=beat<3?22:3;
      if(f.variant==2)data.damage=beat<5?13:8;
      if(f.variant==3)data.damage=beat<5?10:9;
      if(f.variant==4)data.damage=14;
    }
    if(f.action==Action::Special){
      if(!f.variant)data.damage=(f.started_air?22:25)+(f.reverse?3:0);
      if(f.variant==2 && (f.caught>=0 || f.option || f.frame>=18))return;
      if(f.variant==3){
        if(f.option)return;
        data.damage=beat<4?15:beat<9?(f.started_air?12:11):f.started_air?9:7;
      }
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || (beat!=24 && beat!=38)))return;
      f.touched=0;data=beat==38?Impact{10,12,15,42}:Impact{beat?20.f:10.f,0,0,0};
    }
  }
  if(p.id=="f10"){
    if(f.action==Action::Dash){
      if(beat%4 || beat>8)return;
      f.touched=0;data=beat==8?Impact{4,6,9,51}:Impact{beat?2.f:4.f,0,0,0};
    }
    if(f.action==Action::Tilt)data.damage=f.variant==1?9:f.variant==2?4.5f:10;
    if(f.action==Action::Heavy)data.damage=f.variant==1?13:f.variant==2?10:18;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<5?11:7;
      if(f.variant==1 || f.variant==3){
        if(beat%(f.variant==1?4:3))return;
        f.touched=0;data=beat==12?Impact{f.variant==1?5.5f:5.f,7,9,f.variant==1?45.f:77.f}:Impact{f.variant==1?1.5f:2.5f,0,0,0};
      }
      if(f.variant==2)data.damage=beat<5?15:8;
      if(f.variant==4)data.damage=beat<5?14:12;
    }
    if(f.action==Action::Special){
      if(f.variant<=1)return;
      if(f.variant==2){
        if(f.option!=1 || f.frame>=34)return;
        data={f.frame<23?25.f:21.f,10,14,61};
      }
      if(f.variant==3){
        if(beat%10)return;
        f.touched=0;data={4,1,1,37};
      }
    }
    if(f.action==Action::Signature)return;
  }
  if(p.id=="f08"){
    if(f.action==Action::Dash)data.damage=beat<4?11:6;
    if(f.action==Action::Tilt)data.damage=f.variant==1?5:f.variant==2?6:9+f.slope;
    if(f.action==Action::Heavy){
      if(!f.variant)data.damage=beat<3?15:beat<8?18:12;
      if(f.variant==1)data.damage=beat<3?14:beat<8?11:7;
      if(f.variant==2){
        if(beat%3)return;
        f.touched=0;data=beat==15?Impact{3,8,13,70}:Impact{2,0,0,0};
      }
    }
    if(f.action==Action::Air){
      if(!f.variant){
        if(beat%4)return;
        f.touched=0;data=beat==12?Impact{3.5f,6,9,64}:Impact{1.8f,0,0,0};
      }
      if(f.variant==1 || f.variant==2){
        if(beat%3)return;
        f.touched=0;data=beat==15?Impact{f.variant==1?4.8f:3.6f,7,10,36}:Impact{f.variant==1?1.4f:1.f,0,0,0};
      }
      if(f.variant==3)data.damage=beat<5?6:4;
      if(f.variant==4)data.damage=beat<5?13:12;
    }
    if(f.action==Action::Special){
      if(!f.variant)return;
      if(f.variant==2){
        if((beat>4 && beat<12) || (beat>=12 && !f.power))return;
        if(beat==12)f.touched=0;
        data=beat>=12?Impact{3,5,8,55}:Impact{2,2,3,72};
      }
      if(f.variant==3){
        if(beat<6){
          for(int j=0;j<int(s.fighters.size());++j)if(enemy(f,s.fighters[j]) && !(f.touched&(1<<j))){
            auto gap=s.fighters[j].p-f.p;
            if(std::abs(gap.x)>.52f || gap.y<.65f || gap.y>3.32f || gap.y<2.74f-.47f*beat)continue;
            if(hit(s,i,j,gap.y>2.31f?Impact{6,6,7,-85}:Impact{8,6,7,75},f.facing,Action::Special))f.touched|=1<<j;
          }
          return;
        }
        if(beat==6)f.touched=0;
        data={15,8,12,67};
      }
    }
    if(f.action==Action::Signature){
      if(beat<12){if(beat%2)return;}
      else if(beat!=14 && (!f.power || (beat!=62 && (beat<18 || (beat-18)%4 || beat>54))))return;
      f.touched=0;data=beat==62?Impact{20,12,16,45}:Impact{beat<12?.3f:beat==14?1.f:1.5f,0,0,0};
    }
  }
  if(p.id=="f07"){
    if(f.action==Action::Jab && f.variant==2){if(beat%3)return;f.touched=0;}
    if(f.action==Action::Dash)data.damage=beat<4?6:4;
    if(f.action==Action::Tilt)data.damage=f.variant?8:f.slope?7:6;
    if(f.action==Action::Heavy)data.damage=f.variant==2?14:beat>=5?11:f.variant?16:14;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<4?9:6;
      if(f.variant==1){
        if(beat%4)return;
        constexpr float tornado[]={1.7f,1.2f,1.7f,2.7f,4.8f};
        f.touched=0;data=beat==16?Impact{4.8f,7,9,42}:Impact{tornado[beat/4],0,0,0};
      }
      if(f.variant==2)data.damage=13;
      if(f.variant==3){
        if(beat && beat!=6)return;
        f.touched=0;data=beat?Impact{10,7,10,77}:Impact{5,0,0,0};
      }
      if(f.variant==4){
        if(beat%3)return;
        f.touched=0;data=beat==18?Impact{3,4,6,-78}:Impact{1.3f,0,0,0};
      }
    }
    if(f.action==Action::Special){
      if(!f.variant)return;
      if(f.variant==1)data.damage=f.started_air?5:8;
      if(f.variant==2){
        if(beat<16 && beat%4)return;
        if(beat<=16)f.touched=0;
        data=beat<16?Impact{1.8f,0,0,0}:Impact{beat<21?16.f:10.f,7,11,68};
      }
      if(f.variant==3 && beat>2)return;
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || (beat!=54 && (beat<9 || (beat-9)%4 || beat>45))))return;
      f.touched=0;data=beat==54?Impact{10,11,14,41}:Impact{3,0,0,0};
    }
  }
  if(p.starfloat){
    if(f.action==Action::Jab && f.variant==2){if(beat%3)return;f.touched=0;}
    if(f.action==Action::Dash)data.damage=beat<4?12:beat<9?9:6;
    if(f.action==Action::Tilt)data.damage=f.variant==1?(beat<5?5:4):f.variant==2?6:8;
    if(f.action==Action::Heavy)data.damage=(f.variant==2?beat<5?14:10:beat<5?15:11);
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<4?10:beat<8?8:beat<11?6:4;
      if(f.variant==1){
        if(beat%5)return;
        f.touched=0;data=beat==10?Impact{6,7,9,42}:Impact{4,0,0,0};
      }
      if(f.variant==2)data.damage=beat<5?13:8;
      if(f.variant==3)data.damage=10;
      if(f.variant==4){
        if(beat%3)return;
        f.touched=0;data=beat==15?Impact{2,4,6,-78}:Impact{1.3f,0,0,0};
      }
    }
    if(f.action==Action::Special){
      if(!f.variant && (f.option || f.caught>=0))return;
      if(f.variant==2){
        if(beat!=0 && beat!=18)return;
        f.touched=0;data={beat?2.f:5.f,0,0,0};
      }
      if(f.variant==3)return;
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || (beat!=62 && (beat%6 || beat>54))))return;
      f.touched=0;data=beat==62?Impact{16,11,14,41}:Impact{beat==0?3.f:beat==6?5.f:2.5f,0,0,0};
    }
  }
  if(p.flutter){
    if(f.action==Action::Dash)data.damage=beat<5?11:8;
    if(f.action==Action::Tilt)data.damage=f.variant==1?7:8;
    if(f.action==Action::Heavy){
      if(f.variant==1)data.damage=beat<5?14:12;
      if(f.variant==2){if(beat && beat!=6)return;direction=beat?-f.facing:f.facing;f.touched=0;}
    }
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<4?10:beat<9?7:5;
      if(f.variant==3)data.damage=12;
      if(f.variant==2){
        if(beat%5)return;
        f.touched=0;data=beat==10?Impact{5.5f,7,10,38}:Impact{3.5f,0,0,0};
      }
      if(f.variant==4){
        if(beat%2)return;
        f.touched=0;data=beat==24?Impact{2.8f,5,9,62}:Impact{beat<12?2.3f:1.9f,0,0,0};
      }
    }
    if(f.action==Action::Special){
      if(f.variant>=2)return;
      if(f.variant==1)data.damage=10+3.8f*std::clamp((std::abs(f.v.x)-2.f)/7.f,0.f,1.f);
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || (beat!=6 && beat!=59 && (beat<15 || beat>51 || (beat-15)%6))))return;
      f.touched=0;data=beat==59?Impact{13,10,15,41}:Impact{!beat?1.f:beat==6?4.f:30.428571f/7,0,0,0};
    }
  }
  if(p.id=="f04"){
    if(f.action==Action::Dash)data.damage=beat<5?10:6;
    if(f.action==Action::Tilt && f.variant==2)data.damage=12;
    if(f.action==Action::Heavy){
      if(f.variant==1){if(beat%4)return;f.touched=0;data=beat==16?Impact{6,8,12,81}:Impact{3,0,0,0};}
      if(f.variant==2){if(beat!=0 && beat!=6)return;f.touched=0;direction=beat?-f.facing:f.facing;data.damage=beat?12:10;}
    }
    if(f.action==Action::Air){
      if(!f.variant){if(beat==8)f.touched=0;data=beat<8?Impact{10,0,0,0}:Impact{beat<11?9.f:8.f,6,9,43};}
      if(f.variant==1){if(beat%4)return;f.touched=0;data=beat==16?Impact{5,7,10,47}:Impact{beat?1.6f:3.f,0,0,0};}
      if(f.variant==3){if(beat%3)return;f.touched=0;data=beat==12?Impact{4,6,11,78}:Impact{beat?1.3f:3.f,0,0,0};}
      if(f.variant==4)data={beat<3 || beat>=7?10.f:14.f,7,11,beat<3 || beat>=7?35.f:-78.f};
      if(f.variant==5)data.damage=beat<8?2.5f:4;
    }
    if(f.action==Action::Special){
      if(beat%3)return;
      f.touched=0;data=beat==f.move.active-1?Impact{f.started_air?1.f:2.f,7,10,78}:Impact{!beat && !f.started_air?3.f:1.f,0,0,0};
    }
    if(f.action==Action::Signature){if(beat%4)return;f.touched=0;}
  }
  if(p.kong){
    if(f.action==Action::Dash)data.damage=beat<5?12:9;
    if(f.action==Action::Tilt)data.damage=f.variant==2?6:f.variant==1?10:f.slope?9:8;
    if(f.action==Action::Air){
      if(!f.variant)data.damage=beat<5?12:9;
      if(f.variant==1)data={16,8,11,beat<5?41.f:-74.f};
      if(f.variant==2)data.damage=beat<5?13:8;
      if(f.variant==3)data.damage=13;
    }
    if(f.action==Action::Heavy && f.variant==1)data.damage=19;
    if(f.action==Action::Special){
      if(f.variant==2){
        if(beat%(f.started_air?3:4))return;
        f.touched=0;
        data=beat==f.move.active-1?Impact{f.started_air?2.f:4.f,7,11,62}:Impact{beat?(f.started_air?1.f:1.4f):5.f,0,0,0};
      }
      if(f.variant==3 && f.started_air){
        if(beat && beat!=8)return;
        f.touched=0;data=beat?Impact{6,6,9,-72}:Impact{5,0,0,0};
      }
    }
    if(f.action==Action::Signature){
      if(beat && (!f.power || (beat!=71 && (beat<4 || beat>64 || beat%2))))return;
      f.touched=0;
      data=beat==71?Impact{14,11,14,41}:Impact{!beat?12.f:beat<=38?1.2f:1.1f,0,0,0};
    }
  }
  if (f.action == Action::Heavy) {
    float size = 1 + .30f * f.charge / 48.f;
    data.damage *= size; data.base *= size;
  }
  const float reach = f.move.reach * (1.f + (f.action == Action::Heavy ? .30f * f.charge / 48.f : 0));
  const auto original=data;
  for (int j = 0; j < int(s.fighters.size()); j++) {
    data=original;
    auto& b = s.fighters[j];
    if (!enemy(f, b) || f.touched & uint8_t(1 << j)) continue;
    const auto& q = s.profiles[b.profile];
    glm::vec2 gap = b.p - f.p;
    if(q.lean_window()&&!(f.variant==2&&(f.action==Action::Tilt||f.action==Action::Heavy)))gap.x+=b.facing*teq_shift(b.teq);
    if(q.id=="f70" && b.action==Action::Special && b.variant==3 && b.frame>=b.move.start && b.frame<b.move.start+9){
      float ex=b.facing*b.move.reach;
      gap.x+=std::clamp(-gap.x,std::min(0.f,ex),std::max(0.f,ex));
    }
    if(p.id=="f23"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant)data.damage=x<.66f?13:14;
      if(f.action==Action::Tilt && f.variant==1 && x>1.29f)data.damage=13;
      if(f.action==Action::Heavy && f.variant==1 && x<.6f)data.damage=21*(1+.3f*f.charge/48);
      if(f.action==Action::Air){
        if(f.variant==1 || f.variant==2)data.damage=x<.59f?17:f.variant==1?18:18.5f;
        if(f.variant==3)data.damage=x<.58f?(beat<3?12:beat<6?10:6):(beat<3?13:beat<6?12:8);
        if(f.variant==4)data.damage=x<.58f?17:19;
      }
      if(f.action==Action::Special && f.variant==3 && !f.started_air && x<.67f)data.damage=14;
    }
    if(p.id=="f45"){
      if(f.action==Action::Tilt && f.variant==2)data.damage=std::abs(gap.x)<1?12:10;
      if(f.action==Action::Heavy && f.variant==2){
        if(!b.grounded)continue;
        data.damage=std::abs(gap.x)<1?6:3;
      }
    }
    if(p.id=="f43"){
      if(f.action==Action::Heavy && f.variant==2 && (gap.x*f.facing<0)!=(beat>=8))continue;
      if(f.action==Action::Air && !f.variant && (gap.x*f.facing<0)!=(beat>=6))continue;
      if(f.action==Action::Dash)data.damage=std::abs(gap.x)<.65f?6:8;
    }
    if(p.id=="f40"){
      float x=std::abs(gap.x);
      if(f.action==Action::Jab)data.damage=x<.64f?3:4;
      constexpr float mult[]={1.4f,1,1,.8f,1.6f};
      int lead=f.buds[0],v=f.variant;
      if(f.action==Action::Air && v)data.damage=mult[lead]*(v==1?8.5f:v==2?10.8f:9.f);
      if(f.action==Action::Heavy){
        if(v==2 && gap.x*f.facing<0){if(f.sprouts<2)continue;lead=f.buds[1];}
        data.damage=mult[lead]*(!v?(beat<3?14.5f:beat<7?10.f:6.f):v==1?(beat>=4?11.f:x>1.09f?10.f:13.f):beat<4?11.f:9.f);
      }
    }
    if(p.id=="f38" && f.action==Action::Tilt && !f.variant && beat==6)data.damage=std::abs(gap.x)<.81f?5:7;
    if(p.id=="f35"){
      float x=std::abs(gap.x);
      if(f.action==Action::Heavy && !f.variant)data.damage=beat>=3 && x>.93f?16.4f:19;
      if(f.action==Action::Tilt && !f.variant)data.damage=x<.92f?7:11;
      if(f.action==Action::Air && !f.variant)data.damage=x<.92f?9:12;
      if(f.action==Action::Air && f.variant==2)data.damage=x<.66f?11:x<1.13f?14:16;
    }
    if(p.id=="f33" && f.action==Action::Heavy && f.variant==1){
      if(!beat && !b.grounded || beat<4 && (f.power&(1<<j)))continue;
    }
    if(p.id=="f31"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant){
        if(!beat && !b.grounded)f.slope|=1<<j;
        if(beat==8)data.damage=x<.6f?9:f.slope&(1<<j)?10:11;
      }
      if(f.action==Action::Heavy && f.variant==2 && (gap.x*f.facing<0)!=(beat>=8))continue;
      if(f.action==Action::Air && f.variant==1)data.damage=x<.59f?14:15;
      if(f.action==Action::Air && f.variant==2)data.damage=beat<4?(x<.59f?14:16):(x<.59f?9:10);
    }
    if(p.id=="f29"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant)data.damage=x<.6f?(f.slope?6.5f:6):f.slope?8:7;
      if(f.action==Action::Tilt && f.variant==2)data.damage=x<.89f?8:6;
      if(f.action==Action::Heavy && f.variant==2)data.damage=(x<1.13f?8:6)*(1+.3f*f.charge/48);
      if(f.action==Action::Air && f.variant==2)data.damage=x<.58f?10:12;
      if(f.action==Action::Special && f.variant==1)data.damage=x<.52f?2:x<1.15f?3.2f:x<2.05f?1.2f:f.option?4:8;
    }
    if(p.id=="f27"){
      float x=std::abs(gap.x);
      if(f.action==Action::Dash)data.damage=x>1.09f?6:7;
      if(f.action==Action::Tilt && f.variant==1)data.damage=x<.85f?7:beat<3?6:5;
      if(f.action==Action::Heavy && f.variant==2 && (gap.x*f.facing<0)!=(beat>=8))continue;
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.id=="f25e"){
      float x=std::abs(gap.x);
      if(f.action==Action::Heavy && f.variant==2 && (gap.x*f.facing<0)!=(beat>=8))continue;
      if(f.action==Action::Heavy && f.variant==1 && !beat && x>1.04f)data.damage=1;
      if(f.action==Action::Air && f.variant==4 && gap.y<-.35f)data.damage=14.25f;
      if(f.action==Action::Special && !f.variant && f.charge==48 && x>1.28f)data.damage=36;
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.id=="f21e"){
      float x=std::abs(gap.x);
      if(f.action==Action::Heavy && f.variant==2 && (gap.x*f.facing<0)!=(beat>=8))continue;
      if(f.action==Action::Heavy && f.variant==1 && !beat && !b.grounded)continue;
      if(f.action==Action::Air && f.variant==4){
        if(gap.y<-.35f && beat<=2)data={14.25f,7,11,-74};
        else data.angle=43;
      }
      if(f.action==Action::Special && f.variant==2 && beat>=3)data.damage=x<.56f?6:7;
    }
    if(p.id=="f20"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && f.variant==1 && !beat && x>.85f)data.damage=2.7f;
      if(f.action==Action::Tilt && f.variant==2)data.damage=x<.58f?13:x<.95f?12:10.5f;
      if(f.action==Action::Heavy && f.variant==2)data.damage=(x<.62f?12:15)*(1+.3f*f.charge/48);
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
      if(f.action==Action::Special && f.variant==3 && std::abs(gap.x*f.facing-(.63f+.154f*beat))>.51f)continue;
    }
    if(p.id=="f18"){
      if(f.action==Action::Tilt && f.variant==2)data.damage=std::abs(gap.x)<.66f?8.232f:5.88f;
      if(f.action==Action::Heavy && !f.variant)data.damage=(std::abs(gap.x)<.87f?20.9328f:17.2872f)*(1+.3f*f.charge/48);
      if(f.action==Action::Heavy && f.variant==2 && (gap.x*f.facing<0)!=(beat>=7))continue;
    }
    if(p.id=="f16" && f.action==Action::Air){
      bool tip=std::abs(gap.x)>=.6f;
      if(!f.variant)data.damage=(tip?6:5)-(beat>=4?2:0);
      if(f.variant==1)data.damage=tip?4.5f:3.8f;
      if(f.variant==2)data.damage=beat>=4?6:tip?9.5f:7.5f;
    }
    if(p.id=="f15"){
      float x=std::abs(gap.x);
      if(f.action==Action::Heavy && f.variant==1 && x<.58f)data.damage=(beat==2?6.25f:9.f)*(1+.3f*f.charge/48);
      if(f.action==Action::Air && f.variant==1 && beat==2 && x>=.66f && x<1.13f)data.damage=12;
      if(f.action==Action::Special && f.variant==3 && x>1.04f)data.damage=1;
      if(f.action==Action::Special && f.variant==1 && !f.duo.lost && !f.duo.stagger && gap.x*f.facing<-.99f)
        data.damage=beat==20?1.5f:.975f;
    }
    if(p.id=="f14"){
      float x=std::abs(gap.x);
      if(f.action==Action::Air && f.variant==1)data.damage=x<.56f?11:x<.69f?12:13;
      if(f.action==Action::Heavy){
        if(!f.variant && x<.62f)data.damage=(beat<5?20:14)*(1+.30f*f.charge/48);
        if(f.variant==1 && beat!=15 && x>1.f)data.damage=16*(1+.30f*f.charge/48);
        if(f.variant==2 && ((gap.x*f.facing<0)!=(beat!=0)))continue;
      }
    }
    if(p.id=="f13"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant && beat<6 && x<.62f)data.damage=7;
      if(f.action==Action::Tilt && f.variant==1 && x<.62f)data.damage=8;
      if(f.action==Action::Heavy && f.variant==1)data.damage=(beat<6?(x<.62f?15:x>1.f?12:17):x<.62f?10:12)*(1+.30f*f.charge/48);
      if(f.action==Action::Air && !f.variant && beat>=5 && x<.62f)data.damage=5;
      if(f.action==Action::Air && f.variant==1 && x<.62f)data.damage=14;
    }
    if(p.id=="f11"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant && x<.61f)--data.damage;
      if(f.action==Action::Heavy && f.variant==1 && !beat && x>.94f){f.option=1;data.damage=12*(1+.3f*f.charge/48);}
      if(f.action==Action::Heavy && f.variant==2 && ((gap.x*f.facing<0)!=(beat!=0)))continue;
      if(f.action==Action::Air && f.variant==1){
        if(beat<3 && (x<.63f || x>1.14f))data.damage=6;
        if(data.damage==22)data.base=10,data.growth=14;
        else data.base=3,data.growth=5;
      }
      if(f.action==Action::Air && f.variant==3 && x<.61f)--data.damage;
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.id=="f10"){
      float x=std::abs(gap.x);
      if(f.action==Action::Dash && !beat && !b.grounded)data.damage=7;
      if(f.action==Action::Tilt && f.variant==1 && x<.55f)data.damage=7;
      if(f.action==Action::Tilt && f.variant==2 && x>.85f)data.damage=3;
      if(f.action==Action::Heavy && !f.variant)data.damage=(x<.8f?18:x<1.22f?20:22)*(1+.3f*f.charge/48);
    }
    if(p.id=="f08"){
      float x=std::abs(gap.x);
      if(f.action==Action::Jab)data.damage=x<.78f?1.4f:x<1.03f?1.2f:1;
      if(f.action==Action::Heavy && f.variant==1 && beat<3 && x>.83f)data.damage=13*(1+.3f*f.charge/48);
      if(f.action==Action::Air && f.variant==3 && beat<5 && x>.85f)data.damage=5;
      if(f.action==Action::Signature && ((beat<12 && x>.94f) || (beat>14 && !(f.power&(1<<j)))))continue;
    }
    if(p.id=="f07"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && f.variant==1)data.damage=beat>=5?(b.grounded?6:5):x<.62f?6:b.grounded?8:7;
      if(f.action==Action::Tilt && f.variant==2)data.damage=x>.86f?7:8;
      if(f.action==Action::Heavy && f.variant==2)data.damage=(x<.62f?12:14)*(1+.3f*f.charge/48);
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.starfloat){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant && x>=.79f)data.damage=7;
      if(f.action==Action::Heavy && f.variant==1)data.damage=((beat<4?15:beat<9?14:13)-(x<.62f?1:0))*(1+.30f*f.charge/48);
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.flutter){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && f.variant==2)data.damage=x<.54f?5:x<.87f?4.5f:4;
      if(f.action==Action::Air && f.variant==1)data={x<.9f?15.f:14.f,7,11,-75};
      if(f.action==Action::Heavy){
        if(!f.variant)data.damage=(x<.91f?14.f:15.5f)*(1+.30f*f.charge/48);
        if(f.variant==2){if(gap.x*direction<=0)continue;data.damage=(x<.96f?12:10)*(1+.30f*f.charge/48);}
      }
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.id=="f04"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant)data.damage=(x<.5f?8:x<.98f?9:10)+(f.slope?1:0);
      if(f.action==Action::Tilt && f.variant==1)data.damage=b.grounded?13:12;
      if(f.action==Action::Heavy && !f.variant)data.damage=(x<1.f?12.f+f.slope:f.slope>0?15.f:f.slope<0?13.5f:14.f)*(1+.30f*f.charge/48);
      if(f.action==Action::Heavy && f.variant==2 && gap.x*direction<=0)continue;
      if(f.action==Action::Air && f.variant==2)data.damage=beat>=5?9:x<.88f?12:14;
      if(f.action==Action::Air && f.variant==5 && (gap.x*direction<0 || x>std::min(3.15f,1.08f+.25f*beat)))continue;
      if(f.action==Action::Signature){
        bool rear=gap.x*f.facing<0;
        if(beat<12 && x>1.34f || rear && x>1.28f || std::abs(gap.y)>.99f && beat<12)continue;
        bool fringe=std::abs(gap.y)>.9f;
        float n=beat<12?1.f:rear?1.5f:fringe?.5f:x<1.16f || x>6.2f?2.f:1.5f;
        data=beat==52?Impact{rear?2.5f:fringe?8.f:10.5f,10,15,41}:Impact{n,0,0,0};
        if(rear)direction=-f.facing;else direction=f.facing;
      }
    }
    if(p.kong){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt && f.variant==1)data.damage=x<.56f?8:x<1.02f?9:10;
      if(f.action==Action::Heavy && f.variant!=1)
        data.damage=(f.variant==2?(x<.95f?14:beat<4?17:18):x<1.15f?21:22)*(1+.30f*f.charge/48.f);
      if(f.action==Action::Air && f.variant==1 && beat>=5)data.damage=x<.93f?13:15;
      if(f.action==Action::Air && f.variant==4)data.damage=x<.59f && gap.y>-.55f?13:16;
      if(f.action==Action::Special && f.variant==1){
        data.damage=f.started_air && x<.65f?8:10;
        if(!b.grounded)data.angle=-72;
      }
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(p.mario){
      if(f.action==Action::Tilt && f.variant==2 && std::abs(gap.x)>=.96f)data.damage=5;
      if(f.action==Action::Heavy && !f.variant)data.damage=(std::abs(gap.x)<1.03f?14.7f:17.8f)*(1+.3f*f.charge/48);
      if(f.action==Action::Heavy && f.variant==2 && gap.x*direction<=0)continue;
      if(f.action==Action::Signature && (gap.x*direction<-.13f || gap.x*direction>std::min(6.28f,1.78f+beat*.142f)))continue;
    }
    if(nova){
      float dx=std::abs(gap.x),dy=gap.y;
      float r=glm::length(gap);
      auto zone=[](float d,float h,float m,float t){return d<1.22f?h:d<2.53f?m:t;};
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
      if(f.action==Action::Tilt){
        if(!f.variant){if(std::abs(dy-.25f*f.slope*dx)>1.15f)continue;data.damage=zone(dx,7.5f,12,9);}
        if(f.variant==1){
          if(dx>1.07f || dy<-.45f || dy>(beat?3.36f:.42f))continue;
          if(beat)data.damage=zone(std::max(0.f,dy)+.62f,11,12.5f,14)-(beat>=8?4:0);
        }
        if(f.variant==2 && dx>1.78f)continue;
      }
      if(f.action==Action::Heavy){
        float mult=1+.3f*f.charge/48;
        if(!f.variant)data.damage=zone(dx,13.5f,20,15)*mult;
        if(f.variant==1){
          if(dy<-.53f || r>3.73f || beat<4 && (gap.x*f.facing<-.1f || dy>1.35f))continue;
          data.damage=(zone(r,12,17,13)-(beat<4?1.5f:0))*mult;
        }
        if(f.variant==2){
          bool pierce=ground_at(s.arenas[s.arena],f.p.x+f.facing*2.69f)>f.p.y-.2f;
          data.damage=(dx<1.22f?10.5f:dx<2.42f?11.5f:!pierce?13.f:dx<3.12f?16.5f:13.5f)*mult;
        }
      }
      if(f.action==Action::Air){
        if(f.variant==1)data.damage=zone(dx,8.5f,10,11)-(beat>=6?3:0);
        if(f.variant==2)data.damage=zone(dx,9.5f,14.5f,11.5f);
        if(f.variant==3){if(r>3.68f || dy<-.53f)continue;data.damage=zone(r,7,11,8);}
        if(f.variant==4){
          if(dx>1.14f || dy>.58f || dy< -3.03f)continue;
          data.damage=beat>=6 || dy>-.6f?10:15;
        }
      }
      if(f.action==Action::Special && f.variant==2){
        if(r>2.24f || glm::dot(gap,f.sky.axis)<-.67f)continue;
        // The rush can connect on any strike, including a late entry.
      }
    }
    if(builder && f.action==Action::Heavy && f.variant==1 && (std::abs(gap.x-.24f*f.facing)>1.07f || gap.y<-.31f || gap.y>2.72f))continue;
    if(builder && f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    if(springs){
      bool foot=std::abs(gap.x)>=1.16f;
      if(f.action==Action::Dash)data.damage=(foot?10:8)-(beat>=5?2:0);
      if(f.action==Action::Tilt)data.damage=(foot?7.f:5.f)-(beat>=5?(f.variant==1?1.f:1.5f):0);
      if(f.action==Action::Air && f.variant==3)data.damage=foot?6.5f:4.5f;
      if(f.action==Action::Heavy)data.damage=((f.variant==1?(foot?16:14)-std::min(2,beat/4)*2:(foot?15:13))*(1+.3f*f.charge/48));
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
      if(f.action==Action::Special && f.variant==2 && (gap.y<-.43f || gap.y>4.11f || gap.x*f.facing<-.37f || std::abs(gap.x)>3.32f))continue;
    }
    if(crest){
      float dx=std::abs(gap.x);bool tip=dx>=1.52f;
      if(f.action==Action::Dash)data.damage=dx>=1.17f?13:9;
      if(f.action==Action::Heavy){
        if(!f.variant){
          float base=f.slope>0?13.f:f.slope<0?11.5f:12.f;
          data.damage=base*(tip?1.5f:1.f)*(1+.3f*f.charge/48);
          data.angle=30+13*f.slope;
          if(std::abs(gap.y-f.slope*dx*.29f)>1.22f)continue;
        }
        if(f.variant==2 && (gap.x*f.facing<0)!=(beat==12))continue;
      }
      if(f.action==Action::Air && (f.variant==1 || f.variant==2))data.damage=(f.variant==1?8.5f:10.f)*(tip?1.5f:1.f);
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
      if(f.action==Action::Special){
        if(f.variant==1)data.damage=(f.started_air?9.5f:11.5f)*(tip?1.5f:1.f);
        if(f.variant==2){
          if(!beat){
            if(f.power || f.option==1 || b.shield || gap.x*f.facing<-.23f || gap.y<-.55f || glm::length(gap)>4.38f)continue;
            data={1,0,0,0};
          }else{
            if(f.power!=j+1)continue;
            float boost=std::clamp((glm::length(f.halo_target)-1.f)/3.f,0.f,1.f);
            data=beat==6?Impact{3,0,0,0}:Impact{6.5f*(1+boost),9,11,b.percent>=50?-67.f:111.f};
          }
        }
        if(f.variant==3){
          if(!beat && dx>1.82f)continue;
          if(beat && (!b.grounded || dx>3.44f))continue;
          data=beat?Impact{8,6,8,56}:Impact{f.started_air?25.f:30.f,13,17,52};
        }
      }
    }
    if(terry){
      float dx=std::abs(gap.x);
      if(f.action==Action::Tilt && !f.variant)data.damage=dx>=1.24f?13:12;
      if(f.action==Action::Air && f.variant==4 && dx<=1.f && beat<4){data.damage=17;data.angle=-74;}
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
      if(f.action==Action::Special){
        if(f.command==5){
          if(dx>4.73f || gap.x*f.facing<-.28f || gap.y< -1.12f || gap.y>3.46f)continue;
          data.damage=dx<1.53f?(beat<6?26:19):dx<3.16f?(beat<6?23:17):(beat<6?20:15);
        }
        if(f.command==6 && beat==19 && !(f.power&(1<<j))){
          if(std::abs(gap.x-1.17f*f.facing)>1.54f || std::abs(gap.y)>.99f)continue;
          data={15,9,12,45};
        }
        if(f.command==2 || f.command==8){
          bool tip=dx>=1.26f;
          float q=tip?(f.strong_input?5.f:4.f):3.f;
          float m=f.command==2?1.2f:1.f;
          data=beat==10?Impact{2*q*m,8,10,48}:Impact{(beat?q:3.f)*m,0,0,0};
        }
      }
    }
    if(pair){
      if(f.action==Action::Tilt){
        bool tip=std::abs(gap.x)>=1.24f;
        data.damage=!f.variant?(tip?9:7):f.variant==1?10:beat>=5?3:tip?6:5;
      }
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(hero){
      float dx=std::abs(gap.x);bool tip=dx>=1.26f;
      if(f.action==Action::Dash)data.damage=tip?15:13;
      if(f.action==Action::Tilt && f.variant)data.damage=f.variant==1?(tip?11:9):7;
      if(f.action==Action::Air)data.damage=!f.variant?9:f.variant==1?(tip?12:10):f.variant==2?(tip?14:12):f.variant==3?7:beat<5?16:10;
      if(f.action==Action::Heavy){
        data.damage=((f.variant==0?16:f.variant==1?14:11)+(tip?2:0))*(f.critical?2:1)*(1+.3f*f.charge/48);
        if(f.critical)data.base*=1.36f;
      }
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
      if(f.action==Action::Special && f.variant==1){
        bool high=gap.y>1.19f,back=gap.x*f.facing<0;
        if(dx>reach || (back && f.power!=2) || gap.y>3.58f || gap.y< -1.f)continue;
        if(f.power<0){if(dx>1.75f || high)continue;data={2,3,5,33};}
        else if(!f.power){
          if(!beat){
            if(high)continue;
            f.option|=1<<j;data={dx<1.7f?5.f:3.f,0,0,0};
          }else{
            if(!high && !(f.option&(1<<j)))continue;
            data={high?2.5f:dx<2.7f?12.f:5.f,6,10,55};
          }
        }else if(f.power==1)data=beat?Impact{high?5.f:dx<2.63f?14.f:10.f,8,11,47}:Impact{6,0,0,0};
        else{
          if(dx>3.19f)continue;
          if(!beat && dx>1.8f)continue;
          if(high && beat && beat!=22)continue;
          if(beat==6 && back)continue;
          data=beat==22?Impact{high?6.f:tip?12.f:16.f,10,12,54}:Impact{!beat?(high?12.f:10.f):beat==6?4.f:beat==11?6.f:dx>2.41f?8.f:back?10.f:12.f,0,0,0};
        }
      }
      if(f.action==Action::Special && f.variant==3){
        bool distant=dx>1.66f;
        switch(f.spell){
          case 0:case 1:
            data=beat?Impact{f.spell?(distant?21.f:26.f):(distant?12.f:14.f),8,12,48}:Impact{f.spell?2.f:1.5f,0,0,0};break;
          case 2:case 3:
            data=beat?Impact{f.spell==3?22.f:12.f,7,11,44}:Impact{f.spell==3?3.f:1.5f,0,0,0};break;
          case 4:case 5:
            if(dx>2.73f)continue;
            data={f.spell==4?(distant?17.f:22.f):(distant?13.f:17.f),9,13,44};break;
          case 6:if(dx>1.9f)continue;data={35,11,16,43};break;
          case 7:
            if(active(b) && !b.shield && !b.iron && !b.stand && !b.protection && b.held_by<0 &&
               gap.x*f.facing>=0 && dx<=reach && std::abs(gap.y)<=1.16f){
              b.stun=108;b.hurt_pose=4;f.touched|=1<<j;
            }
            continue;
          case 8:case 9:data={f.spell==8?1.f:3.f,4,5,58};break;
          case 10:if(dx>1.78f)continue;data={1,3,4,60};break;
          case 11:if(f.grounded || f.v.y>=0 || dx>1.02f)continue;data={15,8,13,64};break;
          case 12:data=beat?Impact{distant?35.f:50.f,17,17,59}:Impact{.1f,0,0,0};break;
          case 13:
            if(dx>1.12f+f.move.impact.damage*.034f)continue;
            data=beat==32?Impact{11.f*f.move.impact.damage/100,9,13,50}:Impact{4.2f*f.move.impact.damage/100,0,0,0};break;
          default:continue;
        }
      }
    }
    if(mask){
      if(f.action==Action::Special){
        float dx=std::abs(gap.x);bool close=dx<2.1f,mid=dx<4.6f;
        if(f.variant==2){
          if(gap.x*f.facing<-.28f || dx>3.84f || gap.y<-.82f || gap.y>3.35f)continue;
          data=f.started_air?Impact{5,4,5,69}:Impact{11,7,10,76};
          f.halo_target={gap.x*f.facing,gap.y+.83f};
        }else{
          if(f.option<=1 && dx>reach)continue;
          bool boosted=f.spirit_ticks>0;
          if(!f.option){
            if(std::abs(gap.y)>.97f || gap.x*f.facing<-.22f)continue;
            data.damage=beat?(close?2.f:mid?1.5f:1.f):close?(boosted?6:5):mid?3:1;
          }else if(f.option==1){
            if(std::abs(gap.y)>2.81f || gap.x*f.facing<-.64f)continue;
            data.damage=beat?(close?1.f:mid?.8f:.5f):close?3:.8f;
          }else if(f.option==2){
            if(glm::length(gap)>3.71f)continue;
            data.damage=boosted?4.5f:3.f;
          }else{
            if(dx>1.53f || gap.y>.25f || gap.y< -5.6f)continue;
            data.damage=beat?(gap.y> -2.1f?1.6f:.8f):gap.y> -2.1f?4:1.2f;
            data.angle=-66;
          }
          if(boosted && ((!f.option && beat<8) || ((f.option==1 || f.option==3) && !beat)))data.base=data.growth=0;
        }
      }
      if(f.action==Action::Signature && (beat?f.power!=j+1:f.power!=0))continue;
    }
    if(plant){
      bool tip=std::abs(gap.x)>1.21f;
      if(f.action==Action::Tilt && f.variant)data.damage=f.variant==1?(tip?9:7):(tip?7:6);
      if(f.action==Action::Heavy && f.variant!=1){
        if(f.variant==2 && (gap.x*f.facing<0)!=(beat>=5))continue;
        direction=f.variant==2 && beat>=5?-f.facing:f.facing;
        data.damage=(!f.variant?(tip?19:15):beat>=5?14:12)*(1+.30f*f.charge/48);
      }
      if(f.action==Action::Air && f.variant==1)data.damage=tip?11:9;
      if(f.action==Action::Special && f.variant==3)data.damage=(12+14*f.charge/48.f)*(std::abs(gap.x)<reach*.59f?.7f:1.f);
      if(f.action==Action::Signature && beat && !(f.power&(1<<j))){
        if(beat!=61 || !f.power)continue;
        data={3,4,6,52};
      }
    }
    if(tiger){
      float dist=std::abs(gap.x);
      bool tip=dist>=1.31f,early=beat<5;
      if(f.action==Action::Tilt)data.damage=f.variant?9:tip?13:12;
      if(f.action==Action::Heavy && !f.variant)data.damage=(tip?20:16)*(1+.30f*f.charge/48);
      if(f.action==Action::Air){
        if(!f.variant)data.damage=early?13:7;
        if(f.variant==1)data.damage=early?(tip?13:12):(tip?9.6f:9);
        if(f.variant==2)data.damage=tip?13:11;
        if(f.variant==3)data.damage=9;
        if(f.variant==4){
          data.damage=early?(tip?15:14):(tip?9:8);
          data.angle=early && tip?-67.f:54.f;
        }
      }
      if(f.action==Action::Special && !f.variant){
        int swing=beat/9;
        bool front=gap.x*f.facing>=0;
        data.damage=beat<3?(front?17:13):swing<2?(front?12:10):swing<4?(front?11:9):swing<6?(front?10:8):(front?8:6);
        direction=front?f.facing:-f.facing;
      }
      if(f.action==Action::Special && f.variant==2){
        if(f.slope)data={dist<1.29f?10.8f:5.5f,6,11,55};
        else if(dist>1.28f)continue;
      }
      if(f.action==Action::Signature){
        if(!beat && (f.power || gap.x*f.facing<-.1f || dist>2.48f))continue;
        if(beat && beat!=86 && f.power!=j+1)continue;
      }
    }
    if(regal){
      float dist=std::abs(gap.x);bool outer=dist>1.31f;
      if(f.action==Action::Tilt){
        if(!f.variant)data.damage=outer?13:11;
        if(f.variant==1)data.damage=beat<4?12.5f:outer?8.9f:7.4f;
        if(f.variant==2)data.damage=beat<4?13:dist>1.84f?7:b.grounded?8:10;
      }
      if(f.action==Action::Heavy){
        float n=0;
        if(!f.variant)n=(outer?19:16.5f)*(f.option==1?1.05f:f.option==2?1.03f:1);
        else if(f.variant==1)n=beat<4?17:beat<8?8:b.grounded?10:3;
        else n=dist>1.66f?4:18;
        data.damage=n*(1+.3f*f.charge/48.f);
        if(f.variant==1 && n==3)data.angle=-83;
      }
      if(f.action==Action::Air){
        bool late=beat>=5;
        data.damage=!f.variant?(late?8:12):f.variant==1?(outer?late?10:15.5f:late?8:13.5f):f.variant==2?(outer?19:14.5f):f.variant==3?(late?10:14):late?9:12;
      }
      if(f.action==Action::Special && f.variant==2 && gap.y<-.43f)continue;
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(town){
      if(f.action==Action::Tilt)data.damage=!f.variant?9:f.variant==1?8:std::abs(gap.x)<1.16f?13:8;
      if(f.action==Action::Heavy && f.variant==2){
        bool behind=f.facing*gap.x<0;
        if(behind!=(beat>=5))continue;
        direction=behind?-f.facing:f.facing;data.damage=(behind?8:10)*(1+.3f*f.charge/48);
      }
      if(f.action==Action::Signature){
        if(!beat && f.power)continue;
        if(beat && !(f.power&(1<<j))){
          if(!f.power || beat==47 || std::abs(gap.x-1.54f*f.facing)>1.93f)continue;
          data=beat==24?Impact{10,0,0,0}:Impact{15,10,13,48};
        }
      }
    }
    const bool overhead=(nova && ((f.action==Action::Heavy || f.action==Action::Tilt) && f.variant==1 || f.action==Action::Air && f.variant>=3 || f.action==Action::Special && f.variant==2)) || (builder && f.action==Action::Heavy && f.variant==1) || (springs && f.action==Action::Special && f.variant==2) || (crest && f.action==Action::Special && f.variant==2) || (terry && f.action==Action::Special && (f.command==5 || (f.command==6 && beat==19))) || (hero && f.action==Action::Special && f.variant==1) || (mask && f.action==Action::Special) || (tiger && f.action==Action::Signature && beat>0 && f.power==j+1) || relic && (((f.action==Action::Tilt || f.action==Action::Heavy) && f.variant==1) || (f.action==Action::Air && f.variant==3));
    const bool looseChain=relic && f.action==Action::Jab && f.variant==3;
    if(relic){
      float dist=std::abs(gap.x);
      if(overhead){
        if(dist>.84f || gap.y<-.35f || gap.y>reach+.23f)continue;
        dist=std::max(0.f,gap.y);
      }
      if(looseChain){
        glm::vec2 axis(f.slope,f.option);
        if(!f.slope && !f.option)axis.x=f.facing;
        axis=glm::normalize(axis);
        float projection=glm::dot(axis,gap);
        if(projection<-.1f || projection>reach+.18f || glm::length(gap-axis*projection)>.61f)continue;
      }
      bool atTip=dist>=2.43f,atBody=dist<.88f;
      if(f.action==Action::Jab && f.variant==2 && !beat)data.damage=dist>=1.42f?1.5f:1;
      if(f.action==Action::Tilt && f.variant!=2)data.damage=atBody && (p.id!="f66e" || f.variant!=0)?2:f.variant==0 && atTip?12:10;
      if(f.action==Action::Heavy){
        float n=f.variant==0?(atTip?18:dist<1.56f?14:16):f.variant==1?(atTip?16:14):(atTip?16:dist<1.56f?12:14);
        data.damage=n*(1+.3f*f.charge/48.f);
      }
      if(f.action==Action::Air && f.variant)data.damage=f.variant==4?(beat<5?12:7):atBody?2:atTip?12:10;
      if(f.action==Action::Signature && beat && !(f.power&(1<<j)))continue;
    }
    if(wyrm){
      const float dist=std::abs(gap.x);
      const bool tip=dist>1.3f;
      if(f.action==Action::Tilt)data.damage=(f.variant==0?10:f.variant==1?7:6)+(tip?(f.variant==1?2:3):0);
      if(f.action==Action::Air){
        if(!f.variant)data.damage=beat>=5?5:tip?12:9;
        if(f.variant==1)data.damage=(beat<12?3:5)+(tip?2:0);
        if(f.variant==2)data.damage=16;
        if(f.variant==3)data.damage=tip?14:12;
        if(f.variant==4)data.damage=beat<5 && gap.y<-.27f?14:12;
      }
      if(f.action==Action::Special && f.variant==3){
        if(beat && !(f.power&(1<<j)))continue;
        if(beat)data={10,3,3,54};
        else if(dist>=2.1f && dist<=2.65f)data={45,0,0,0};
      }
      if(f.action==Action::Signature){
        if(beat<8 && f.option>=2)continue;
        if(beat>=28 && !(f.power&(1<<j)))continue;
      }
    }
    if(ink){
      const float range=std::abs(gap.x);
      const bool outer=range>1.f;
      if(f.action==Action::Air){
        if(!f.variant)data.damage=7;
        if(f.variant==1)data.damage=beat>=5?7:outer?12:10;
        if(f.variant==2)data.damage=outer?10:7.5f;
        if(f.variant==4){data.damage=outer?12:10;if(outer && !b.grounded)data.angle=-72;}
      }
      if(f.action==Action::Heavy){
        if(!f.variant)data.damage=f.levin?(outer?16:14):12;
        if(f.variant==1 && beat)data.damage=f.levin?(outer?10:15):(outer?6:10);
        if(f.variant==2)data.damage=f.levin?(beat?(outer?6:11):(outer?7:12.5f)):(beat?(outer?4:9):(outer?5:10));
        data.damage*=1+.30f*f.charge/48;
      }
      if(f.action==Action::Special){
        if(f.variant==1)data=f.levin?Impact{11,0,0,0}:Impact{std::abs(f.v.x)>4?3.f:2.f,4,6,35};
        if(f.variant==2)data.damage=outer?6:8;
      }
    }
    if(witch){
      float dist=std::abs(gap.x);
      if(f.action==Action::Tilt && f.variant==2)data.damage=dist>.94f?6:5;
      if(f.action==Action::Air && f.variant==2)data.damage=dist>1?13:10;
      if(f.action==Action::Air && f.variant==4)data.damage=dist>1.06f?9:dist>.64f?8:7;
      if(f.action==Action::Heavy){
        if(!f.variant)data.damage=dist>1.09f?16:14;
        if(f.variant==1)data.damage=beat<3?17:beat<6?16:15;
        data.damage*=1+.30f*f.charge/48;
      }
      if(f.action==Action::Signature && j!=f.chain_target)continue;
    }
    if(tide){
      const float range=std::abs(gap.x);
      if(f.action==Action::Jab && range>1.05f && f.variant<3)data.damage=f.variant==0?2.5f:f.variant==1?2:4;
      if(f.action==Action::Tilt && f.variant==1 && beat>=4 && range<.9f)data.damage=6;
      if(f.action==Action::Air){
        if(!f.variant)data.damage=beat<5?7:5.5f;
        if(f.variant==1)data.damage=9;
        if(f.variant==2)data.damage=beat<5?12:9;
        if(f.variant==3)data.damage=10;
      }
      if(f.action==Action::Heavy){
        if(f.variant==0)data.damage=range>1.76f?16.7f:range>.93f?12:11;
        if(f.variant==1)data.damage=range>1.03f?10:gap.y>.83f?15:13;
        if(f.variant==2){
          direction=gap.x<0?-1:1;
          data.damage=direction==f.facing?11:range>1.33f?14:9;
        }
        data.damage*=1+.30f*f.charge/48;
      }
      if(f.action==Action::Special && f.variant==1 && !beat)
        data=range>1.46f?Impact{15,8,12,39}:Impact{f.started_air?8.f:7.f,0,0,0};
      if(f.action==Action::Signature && !beat)data.damage=range<1.1f?7:range<2.25f?4:2;
    }
    if(cloud){
      const float range=std::abs(gap.x);
      const bool tip=range>1.28f;
      if(f.action==Action::Signature && beat && beat<72 && j!=f.chain_target)continue;
      if(f.action==Action::Tilt && f.variant==2)data.damage=range<.9f?6:7;
      if(f.action==Action::Air){
        switch(f.variant){
        case 0:data.damage=8;break;
        case 1:data.damage=beat>=5?11:tip?14:13;if(!b.grounded && tip && beat<5)data.angle=-70;break;
        case 2:data.damage=13;break;
        case 3:data.damage=beat>=5?8:11;break;
        case 4:data.damage=beat>=6?8:b.grounded || range>.92f?13:15;if(data.damage==15)data.angle=-79;break;
        }
      }
      if(f.action==Action::Heavy){
        if(!f.variant && beat==8)data.damage=tip?4:range<.86f?3:2;
        if(!f.variant && beat==16 && tip)data.damage=12;
        if(f.variant==1)data.damage=beat>=7?8:beat<3 || tip?13:12;
        if(f.variant==2)direction=gap.x<0?-1:1;
        data.damage*=1+.30f*f.charge/48;
      }
    }
    if(duel){
      const bool outer=std::abs(gap.x)>.92f;
      if(ken && f.action==Action::Heavy && !f.variant)data.damage=(outer?16:12)*(1+.3f*f.charge/48.f);
      if(ken && f.action==Action::Tilt && !f.variant && f.strong_input)data.damage=outer?10:5;
      if(!ken && f.action==Action::Heavy && !f.variant && outer)data.damage=17.5f*(1+.3f*f.charge/48.f);
      if(f.action==Action::Tilt && f.variant==2 && f.strong_input)data.damage=outer?5.5f:7;
      if(f.action==Action::Air){
        if(ken && !f.variant)data.damage=outer?(beat<4?6.5f:4.f):(beat<4?8.f:6.5f);
        if(f.variant==1)data.damage=outer?(beat<4?9:8):(beat<4?15:13)-(ken?1:0);
        if(f.variant==2)data.damage=outer?13:16;
        if(f.variant==4)data.damage=b.grounded?12:outer?11:15;
      }
      if(f.action==Action::Special && f.variant==1){
        bool back=gap.x*f.facing<0;
        if(!ken)data.damage=((back?10.f+1.5f*f.power:11.f+f.power)-(f.started_air?1:0))*(f.command?1.16f:1);
        direction=back?-f.facing:f.facing;
      }
    }
    if(flock){
      bool beak=std::abs(gap.x)>.92f;
      if(f.action==Action::Air && f.variant==1)data.damage=beak?(beat<4?10:7.5f):6.5f;
      if(f.action==Action::Air && f.variant==2)data.damage=beak?12.5f:10;
      if(f.action==Action::Heavy && f.variant==2)direction=gap.x<0?-1:1;
    }
    if(buggy) {
      bool tip=std::abs(gap.x)>.89f;
      if(f.action==Action::Tilt && !f.variant)data.damage=tip?8:6;
      if(f.action==Action::Heavy && f.variant==2)direction=gap.x>=0?1:-1;
      if(f.action==Action::Air && f.variant==1)data.damage=beat<3?(tip?11:9):beat<6?(tip?8:6.5f):(tip?5:4);
      if(f.action==Action::Air && f.variant==2)data.damage=tip && beat<4?14:8;
      if(f.action==Action::Special && f.variant==2)data={tip?10.f:15.f,7,12,46};
    }
    if(arts) {
      bool outer=std::abs(gap.x)>1.04f;
      if(f.action==Action::Dash)data.damage=outer?11:12.5f;
      if(f.action==Action::Tilt)data.damage=f.variant==0?(outer?12:13.5f):f.variant==1?(outer && beat>=3?9:10):(outer?7.5f:9.5f);
      if(f.action==Action::Air) {
        if(!f.variant)data.damage=outer?7.5f:8.5f;
        if(f.variant==1)data.damage=outer?6.5f:8;
        if(f.variant==2)data.damage=beat>=3 && outer?8.5f:12.5f;
        if(f.variant==3 && beat)data.damage=outer?8:10.5f;
        if(f.variant==4)data.damage=beat?(outer?10.5f:11.5f):b.grounded?7.5f:6;
      }
      if(f.action==Action::Heavy) {
        const float multiplier=1+.3f*f.charge/48.f;
        if(f.variant==0 && beat)data.damage=(outer?11.5f:13)*multiplier;
        if(f.variant==2) {
          float points=14-beat/5*2-(outer?(beat?2:3):0);
          data=beat<20?Impact{points*multiplier,0,0,0}:Impact{points*multiplier,8,12,42};
          direction=gap.x<0?-1:1;
        }
      }
      if(f.action==Action::Special && f.variant==1)data.damage=b.facing==f.facing?
        (f.slope?(outer?13:15):(outer?14:16)):(outer?9:10);
      if(f.action==Action::Signature && beat==48)data.damage=f.chain_target==j?12:2;
    }
    if(orchard) {
      if(f.action==Action::Heavy && f.variant==0)data.damage=(beat>=6?9:std::abs(gap.x)<.89f?15:16)*(1+.30f*f.charge/48);
      if(f.action==Action::Heavy && f.variant==2)direction=gap.x<0?-1:1;
    }
    if(halo) {
      if(f.action==Action::Tilt && f.variant==2)data.damage=b.grounded?8.5f:5;
      if(f.action==Action::Heavy) {
        float zone=std::abs(gap.x);
        data.damage=(f.variant==0?(zone<1.33f?16:13):f.variant==1?
          (beat<4?(gap.y<1?16:gap.y<2.5f?12:9):(gap.y<1?13:gap.y<2.5f?9:7)):
          beat<4?15:13)*(1+.3f*f.charge/48.f);
        if(f.variant==2)direction=gap.x<0?-1:1;
      }
      if(f.action==Action::Signature && beat<36 && gap.x*f.facing>=0 && gap.x*f.facing<reach && std::abs(gap.y)<1.25f)
        b.p.x+=(f.p.x+f.facing*2.37f-b.p.x)*.41f;
    }
    if(prism) {
      if(f.action==Action::Tilt && !f.variant) data.damage=std::abs(gap.x)<.9f?13.f:std::abs(gap.x)<1.38f?10.5f:8.f;
      if(f.action==Action::Air && f.variant==4) data.damage=beat>=3?12:std::abs(gap.x)<.54f?10:15;
    }
    if (gale) {
      float gapx=std::abs(gap.x);
      if(f.action==Action::Heavy && !f.variant) data.damage*=(gapx<.6f?14:gapx<1.1f?15:16)/15.f;
      if(f.action==Action::Special && f.variant==2 && f.option==2 && !f.started_air) {
        constexpr float spin[4][5]={{14,13,10,7,5},{12,11,8,7,5},{19.6f,18.2f,14,12.5f,9.8f},{16.8f,15.4f,12.6f,11.2f,9.8f}};
        int flank=gap.x*f.facing<0?1:0,phase=std::min(4,beat/4);
        data.damage=glm::mix(spin[flank][phase],spin[flank+2][phase],f.charge/48.f);
      }
      if(f.action==Action::Special && f.variant==3 && f.option==2)
        data.damage=f.slope==f.frame?7.f:15.f-(gapx<.84f?3.f:0.f)-(f.started_air?2.f:0.f)-(beat>=4?2.f:0.f);
    }
    if (brawler && f.action==Action::Special) {
      if (f.variant==0 && f.option==2) {
        const bool tip=std::abs(gap.x)>1;
        data.damage=f.started_air?(f.reverse?(tip?23.75f:22.1f):(tip?21.25f:19.5f)):
          (f.reverse?(tip?28.f:26.f):(tip?25.f:23.f));
      }
      if (f.variant==1 && f.option==2) {
        if (beat==0 && !f.touched) {
          if (std::abs(gap.x)>reach || gap.x*direction<0 || std::abs(gap.y)>1.1f) continue;
          if(hit(s,i,j,{},direction,Action::Grab)) f.touched|=uint8_t(1<<j);
          continue;
        }
        data={beat==0?3.f:beat==10?4.5f:15.f,6,9,51};
      }
      if (f.variant==3 && !f.option && f.started_air && beat==0 && b.grounded) data={16,6,10,63};
    }
    if (frog) {
      if (f.action==Action::Special && f.variant==1) {
        direction=gap.x*f.facing<0?-f.facing:f.facing;
        data.damage=direction==f.facing?10:12;
      }
      if (f.action==Action::Heavy && f.variant==1 && beat>=7 && beat<=8 && std::abs(gap.x)>.95f) data.damage*=11.f/14;
      if (f.action==Action::Heavy && f.variant==2 && std::abs(gap.x)<.55f) data.damage*=11.f/13;
    }
    if (young && gap.x*direction>reach*.76f) {
      if (f.action==Action::Dash) data.damage=10;
      if (f.action==Action::Tilt && f.variant==0) data.damage=11;
      if (f.action==Action::Tilt && f.variant==2) data.damage=gap.x*direction>reach*.94f?7:9;
      if (f.action==Action::Heavy && f.variant==0 && beat) data.damage*=10.f/12;
      if (f.action==Action::Heavy && f.variant==1 && beat==12) data.damage*=7.f/8;
      if (f.action==Action::Heavy && f.variant==2) data.damage*=beat?9.f/12:10.f/13;
      if (f.action==Action::Air && f.variant==1 && beat) data.damage=7;
    }
    if(p.id=="f03"){
      data=common;float x=std::abs(gap.x);int t=f.frame,v=f.variant;
      float charge=1+.30f*f.charge/48;
      if(f.action==Action::Dash)data.damage=x<.8f?12:x<1.61f?13:14;
      if(f.action==Action::Heavy){
        if(v==0&&!f.f03.second&&x>1.64f)data={14,9,12,43};
        if(v==0&&f.f03.second&&x<.78f)data.damage=12;
        if(v==1&&t>=41)data.damage=x<.65f?9:x<1.12f?10:11;
        if(v==2)data.damage=t>=24?(x<.8f?10:x<1.36f?11:12):(x<.8f?14:x<1.6f?16:17);
        data.damage*=charge;
      }
      if(f.action==Action::Air&&!v&&t<=8&&x<.81f)data.damage=9;
      if(f.action==Action::Special&&v==2&&f.startedAir&&t<47&&gap.x*direction<-.12f)continue;
      if(f.action==Action::Special&&v==2&&!f.startedAir){
        if(t==7&&gap.x*f.facing<0)continue;
        if(x>1.49f)data.damage*=.8f;
      }
      if(f.action==Action::Signature&&std::abs(gap.y)>.98f)continue;
    }
    if(p.id=="f04e"){
      data=common;float x=std::abs(gap.x);int v=f.variant,t=f.frame;
      if(f.action==Action::Tilt&&v==0)data.damage=(x<.79f?8:x<1.18f?9:10)+std::abs(f.f04e.angle);
      if(f.action==Action::Tilt&&v==1&&!b.grounded)data={12,6,8,-75};
      if(f.action==Action::Heavy&&v==0)data.damage=(x<1.1f?12+f.f04e.angle:14+(f.f04e.angle<0?-.5f:float(f.f04e.angle)))*(1+.30f*f.charge/48);
      if(f.action==Action::Air&&v==2)data.damage=t>10?9:x<1.06f?12:14;
      if(f.action==Action::Air&&!v&&gap.x*direction<-.18f)continue;
      if(f.action==Action::Grab&&(x>1.25f+.32f*(t-f.move.start)||(x<.75f&&t>=f.move.start+3)))continue;
      if(f.action==Action::Air&&v==5&&x>1.38f+.24f*(t-8))continue;
      if(f.action==Action::Signature){
        float offset=std::abs(gap.y-f.f04e.aim*x/8);
        if(offset>1.13f||t<20&&x>1.15f)continue;
        bool fringe=offset>.77f;
        if(t==80)data={x<.94f?2.5f:fringe?8.f:10.5f,13,18,40};
        else data.damage=t<20?1.f:fringe?.5f:x<1.62f||x>6?2.f:1.5f;
      }
    }
    if(p.id=="f09"){
      data=common;float x=std::abs(gap.x);int t=f.frame,v=f.variant;
      if(f.action==Action::Heavy&&v)data.damage=(v==1?(x<.79f?12:14):(x<.86f?15:14))*(1+.30f*f.charge/48);
      if(f.action==Action::Air&&v==2&&(t>7||x<1.04f))data.damage=8;
      if(f.action==Action::Grab&&t>=f.move.start+2&&x<.75f)continue;
      if(f.action==Action::Grab&&x>1.32f+.29f*(t-f.move.start))continue;
      if(f.action==Action::Special&&v==3&&t!=40&&t-f.f09.cyclones[j]<6)continue;if(f.action==Action::Special&&v==2)data=t==f.move.start&&x<=1.05f?Impact{f.startedAir?20.f:25.f,10,13,86}:Impact{1,3,3,70};
      if(f.action==Action::Taunt&&gap.y>.42f)continue;
    }
    if(p.id=="f12"&&f.action==Action::Special&&f.variant==3&&glm::length(gap)>.67f)continue;
    if(p.id=="f13e"){
      data=common;float x=std::abs(gap.x);int t=f.frame,v=f.variant;
      if(f.action==Action::Tilt){if(!v)data.damage=t>=10?6:t>=8&&x>=1.07f?8:7;if(v==1)data.damage=x<.82f?8:10;}
      if(f.action==Action::Heavy&&v==1)data.damage=(t<=16?(x<.72f?17:x<1.06f?15:12):(x<.72f?12:10))*(1+.30f*f.charge/48);
      if(f.action==Action::Air){
        if(!v&&t>=9)data.damage=x<.72f?5:6;
        if(v==1&&x<1)data.damage=14;
        if(v==2&&t>=8)data.damage=t<=9?10.2f:7;
      }
      if(f.action==Action::Special&&v==2&&t>=34&&gap.y<.68f)continue;
    }
    if(p.id=="f17"){
      data=common;float x=std::abs(gap.x);int t=f.frame,v=f.variant;
      if(f.action==Action::Tilt&&!v&&x>=1.15f)data.damage=15;
      if(f.action==Action::Dash)data.damage=t>7?6:x<1.1f?12:9;
      if(f.action==Action::Air){
        if(!v&&t<22&&gap.x*f.facing<0)data.damage=1.5f;
        if((v==1||v==2)&&t==6&&x>1.12f)data.damage=20;
        if(v==3&&t>16)data.damage=12;
        if(v==4&&t>14)data.damage=x<.8f?5:4;
      }
      if(f.action==Action::Special&&!v){
        if(t<26&&t-f.f17.spinTicks[j]<4)continue;
        if(x>1.12f)data.damage--;
      }
      if(f.action==Action::Special&&v==2&&t>=35&&x>1.12f)data.damage=f.startedAir?8:7;
    }
    bool tip=false,launcher=false;
    if(p.id=="f21")data=f.action==Action::Heavy?Impact{data.damage,f.move.impact.base*(1+.3f*f.charge/48),f.move.impact.growth,f.move.impact.angle}:data;
    if(p.id=="f21"){
      float x=std::abs(gap.x);bool inner=x<=1.13f;int v=f.variant,t=f.frame;
      if(f.action==Action::Jab)data.damage=(v?4:3)+(inner?0:2);
      if(f.action==Action::Dash)data.damage=x<.65f?9:inner?10:13;
      if(f.action==Action::Tilt)data.damage=v==0?(inner?9:12):v==1?(x<.58f?5:inner?6:10):(inner?7:10);
      if(f.action==Action::Heavy){
        float c=1+.3f*f.charge/48;
        if(!v)data.damage=(inner?13:18)*c;if(v==1){launcher=b.grounded&&x<.5f&&t<15;data.damage=(launcher?3:inner?13:17)*c;if(launcher)data={3*c,4,0,90};}
        if(v==2)data.damage=(t<8?(inner?8:12):(inner?12:17))*c;
      }
      if(f.action==Action::Air){
        float nearHits[]={t<8?3.5f:7.f,8,9,9.5f,12},farHits[]={t<8?5.f:9.5f,11.5f,12.5f,13,14};
        data.damage=inner?nearHits[v]:farHits[v];if(v==4&&t==11&&!b.grounded){data.angle=-85;data.damage=15;}
      }
      if(f.action==Action::Special){
        if(!v){data.damage=(inner?8:9)+(inner?14:15)*f.charge/60.f;data.angle=36+12*f.f21.sweep;if(f.f21.sweep>0&&gap.y>.37f)data.damage*=1.15f;}
        if(v==1){int n=f.f21.chainStep;data.damage=n<3?(inner?2.5f:3):n==3?(inner?3:4):f.f21.branch==2?(t<19?2:inner?4:5):f.f21.branch?(inner?5:7):(inner?4:6);}if(v==2)data.damage=t<=6?11:inner?6:7;
      }
    }
    if(p.id=="f21"&&std::abs(gap.x)>1.13f&&(f.action==Action::Jab||f.action==Action::Tilt||f.action==Action::Dash||f.action==Action::Heavy||f.action==Action::Air||f.action==Action::Special&&f.variant<=1)){
      tip=true;if(data.base>0){data.base*=1.13f;data.growth*=1.19f;}
    }
    if(p.id=="f24"){
      float x=std::abs(gap.x);int n=x<1.12f?0:x<1.61f?1:2,v=f.variant,t=f.frame;
      if(f.action==Action::Tilt){
        float up[]={7,6,5.5f},late[]={6,5,4};
        data.damage=!v?12-n:v==2?5-.5f*n:x<.59f?5.5f:t<11?up[n]:late[n];
      }
      if(f.action==Action::Dash)data.damage=t<=11?(n?12:9):(n?6:4);
      if(f.action==Action::Heavy&&!v)data.damage=(n?20:16)*(1+.3f*f.charge/48);
      if(f.action==Action::Air){
        if(v==2||v==3)data.damage=(v==2?13:12)-n;
        if(v==4&&!b.grounded&&!n)data={15,7,11,-83};
      }
      if(f.action==Action::Special){
        if(v==1){
          if(f.caught<0&&gap.x*f.facing>=0&&x<=1.57f&&std::abs(gap.y)<1.38f&&hit(s,i,j,{},f.facing,Action::Grab))f.move.total=f.startedAir?42:40;
          continue;
        }
        if(v!=3||b.facing==f.facing||gap.x*f.facing<0)continue;
      }
    }
    if(p.id=="f25"){
      float x=std::abs(gap.x);bool inner=x<=1.13f;int v=f.variant,t=f.frame;
      if(f.action==Action::Special&&v==2&&t>=11&&t<=19&&f.f25.lastFire[j]&&t-f.f25.lastFire[j]<3)continue;
      if(f.action==Action::Jab)data.damage=inner?7.5f:4.8f;
      if(f.action==Action::Dash)data.damage=inner?13:9;
      if(f.action==Action::Tilt)data.damage=v==0?(inner?12.5f:x<1.46f?9:8):v==1?(inner?12:7):(inner?11:6.5f);
      if(f.action==Action::Heavy){
        float c=1+.3f*f.charge/48;
        if(!v)data.damage=(inner?20:x<1.56f?17:12)*c;
        if(v==2)data.damage=(t<8?(inner?15:10):(inner?17:11))*c;
      }
      if(f.action==Action::Air){
        float nearHits[]={t<8?6.f:8.5f,11,12,9,15},farHits[]={t<8?4.f:5.f,7,9,6,10};
        data.damage=inner?nearHits[v]:farHits[v];if(v==4&&!inner)data.angle=48;
      }
      if(f.action==Action::Special){
        if(!v){bool full=f.charge==239;data.damage=full?(x<1.42f?50:36):8+39.83f*f.charge/238.f;data.base=full?16:6+f.charge*.03f;data.growth=full?19:11;}
        if(v==1){int n=f.f25.chainStep;data.damage=n<3?(inner?3:2):n==3?(inner?4:3):f.f25.branch==2?(t<19?2:inner?5:3):f.f25.branch?(inner?7:5):(inner?6:4);}
      }
    }
    bool bury=false,soft=false;
    if(p.id=="f26"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt&&!f.variant)data.damage=f.frame>=10?6:x>1?12:10;
      if(f.action==Action::Tilt&&f.variant==2&&!b.grounded)continue;
      if(f.action==Action::Heavy){
        float scale=1+.30f*f.charge/48.f;
        if(!f.variant)data.damage=(x>1.09f?18:14)*scale;
        if(f.variant==2){direction=gap.x<0?-1:1;bury=x>1.13f&&b.grounded;data.damage=(x>1.13f?15:13)*scale;}
      }
      if(f.action==Action::Special&&f.variant==1){
        soft=f.f26.digit==1;
        if(f.f26.digit==3&&b.shield&&x<=reach+.12f&&gap.x*direction>=0&&std::abs(gap.y)<1)b.shield_hp-=25;
      }
    }
    if(p.id=="f28"){
      if(f.action==Action::Signature){
        if(std::abs(b.p.x-f.f28.mark.x)>1.46f||std::abs(b.p.y-f.f28.mark.y)>1.23f)continue;
      }
      if(f.action==Action::Tilt&&!f.variant)data.damage=std::abs(gap.x)>1.16f?10:7;
      if(f.action==Action::Air&&f.variant==2)data.damage=std::abs(gap.x)>1.13f?12:8;
      if(f.action==Action::Heavy&&f.variant==2)data.damage=(std::abs(gap.x)>1.23f?10:12)*(1+.30f*f.charge/48.f);
    }
    if(p.id=="f28e"){
      if(f.action==Action::Signature&&(std::abs(gap.y)>.92f||(f.frame==12&&std::abs(gap.x)>1.28f)))continue;
      if(f.action==Action::Tilt&&!f.variant)data.damage=std::abs(gap.x)>1.16f?10:7;
      if(f.action==Action::Air&&f.variant==2)data.damage=std::abs(gap.x)>1.13f?12:8;
      if(f.action==Action::Heavy&&f.variant==2)data.damage=(std::abs(gap.x)>1.23f?10:12)*(1+.30f*f.charge/48.f);
    }
    if(p.id=="f30"&&f.action==Action::Air&&!f.variant&&f.frame>=13&&f.frame<18)data.damage=std::abs(gap.x)>.76f?3:6;
    if(p.id=="f30"&&f.action==Action::Dash)data.damage=f.frame>=9||std::abs(gap.x)<.44f?5:11;
    if(q.id=="f30"&&b.action==Action::Heavy&&b.variant==1&&b.frame>=8&&b.frame<=14&&gap.y<-.83f)continue;
    if(p.id=="f32"){
      if(f.action==Action::Dash)data.damage=f.frame>=17?9:std::abs(gap.x)>1.14f?11:14;
      if(f.action==Action::Heavy&&!f.variant){
        if(f.frame<=32&&std::abs(gap.x)>.82f)continue;
        data.damage=(f.frame<=32||std::abs(gap.x)>1.82f?19.f:22.f)*(1+.30f*f.charge/48.f);
      }
    }
    if(p.id=="f34"){
      if(f.action==Action::Heavy&&f.variant==2)data.damage=(std::abs(gap.x)<.83f?8.f:std::abs(gap.x)<1.45f?10.f:12.f)*(1+.30f*f.charge/48.f);
      if(f.action==Action::Special&&f.variant==2&&!f.f34.partner){
        float angle=f.f34.angle*f.facing>0?.59f:1.02f;
        float dx=gap.x*f.facing,dy=gap.y+.83f;
        float along=dx*std::cos(angle)+dy*std::sin(angle),side=dx*std::sin(angle)-dy*std::cos(angle);
        if(dx<-.25f||gap.y<-.35f||std::abs(side)>.91f||along>2.96f)continue;
        data.damage=along>1.86f?13:11;
      }
    }
    if(p.id=="f36"&&f.action==Action::Heavy&&!f.variant&&f.frame>=21)data.damage=(std::abs(gap.x)>1.32f?9:11)*(1+.3f*f.charge/48);
    if(p.id=="f36"&&f.action==Action::Air&&f.variant==4&&std::abs(gap.x)>1.05f)data={10,7,9,48};
    if(p.id=="f36"&&f.action==Action::Special&&f.variant==1&&!f.f36.branch){
      if(std::abs(gap.x)<1.24f&&std::abs(gap.y)<1.38f&&hit(s,i,j,{},f.facing,Action::Grab)){f.v={};f.f36.holdTick=0;return;}
      continue;
    }
    if(q.id=="f37"&&b.action==Action::Heavy&&b.variant==1&&b.frame>=15&&b.frame<=29&&f.action!=Action::Grab&&p.height*.5f-gap.y>1.06f)continue;
    if(p.id=="f37"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt&&!f.variant)data.damage=x>.94f?11:7.5f;
      if(f.action==Action::Dash)data.damage=x>1?13:9;
      if(f.action==Action::Heavy&&!f.variant)data.damage=(x>1.12f?15:14)*(1+.3f*f.charge/48);
      if(f.action==Action::Air&&f.variant==1)data.damage=x>.91f?12.5f:9;
      if(f.action==Action::Air&&f.variant==2)data=f.frame>=19||x>1.3f?Impact{7,5,8,45}:x>.74f?Impact{12,7,10,-80}:Impact{9,6,9,42};
      if((f.action==Action::Air&&f.variant==5||f.action==Action::Special&&f.variant==3)&&gap.x*f.facing<0)continue;
    }
    if(p.id=="f39"){
      float x=std::abs(gap.x);int v=f.variant,t=f.frame;
      if(f.action==Action::Tilt&&v==1)data.damage=x>1.2f?8:10;
      if(f.action==Action::Heavy&&!v){
        if(t<42&&(gap.y<.55f||x>1.1f))continue;
        if(t<44&&x>2.0f)continue;
        data.damage=(t<42?16.f:t==44?11.f:x<1.12f?18.5f:25.f)*(1+.3f*f.charge/48);}
      if(f.action==Action::Air&&v==4&&t>22)data={8,5,8,55};
    }
    if(p.id=="f41"){
      float x=std::abs(gap.x);int v=f.variant,t=f.frame;
      if(f.action==Action::Dash)data.damage=t<11?(x<.75f?8.5f:10):(x<.75f?7:6);
      if(f.action==Action::Tilt&&v==1&&x<.76f)data.damage=5;
      if(f.action==Action::Heavy&&((!v&&(t>20||x>1.31f))||(v==1&&t>=19&&x<.8f)))data.damage=(!v?13:12)*(1+.3f*f.charge/48);
      if(f.action==Action::Air&&v==2&&t>=15)data.damage=13;
      if(f.action==Action::Air&&v==3&&x<.6f)data.damage=6;
      if(f.action==Action::Special&&v==1&&f.caught<0&&x>1.54f)data.damage=5.4f;
    }
    if(p.id=="f42"){
      float x=std::abs(gap.x);int v=f.variant,t=f.frame;
      if(f.action==Action::Tilt&&!v)data.damage=x<.61f?7:x<1?8:10;
      if(f.action==Action::Tilt&&v==1&&t>=6)data.damage=x<.82f?6:5;
      if(f.action==Action::Heavy){
        float mult=1+.3f*f.charge/48.f;
        if(!v)data.damage=(x<1.18f?15:x<1.8f?11.5f:6)*mult;
        if(v==1&&t>=14)data.damage=(x<1.25f?14:13)*mult;
        if(v==2&&t<16)data.damage=(x<1?3.5f:3)*mult;
      }
      if(f.action==Action::Air){
        if(!v)data.damage=x<.7f?7.5f:9.5f;
        if(v==2)data.damage=t<=23?(x<1?15:13):(x<1?9:7.5f);
        if(v==4){data.damage=x<.55f?(t<=21?12:8):x<1.1f?(t<=21||!b.grounded?11:8):6;
          data.angle=!b.grounded&&x<1.1f?-84:58;}
      }
    }
    bool trail=false;
    if(p.id=="f44"){
      float x=std::abs(gap.x);
      if(f.action==Action::Tilt&&f.variant==1)data.damage=x<.55f?8:x<.95f?9:10;
      if(f.action==Action::Heavy&&f.variant==2)data.damage=(f.frame<21?14:12)+(x>1?2:0);
      if(f.action==Action::Air&&f.variant==2)data.damage=x<.55f?11:x<1.05f?13:15;
      if(f.action==Action::Air&&f.variant==4)data.damage=x<.55f?13:15;
      if(f.action==Action::Special&&f.variant==1){
        if(f.frame<20){if(gap.x*direction>0)continue;trail=true;}
        else data=!b.grounded&&gap.y<.45f&&x<.65f?Impact{20,10,14,-82}:Impact{15,9,12,24};
      }
    }
    if(p.id=="f46"&&f.action==Action::Air&&f.variant==1)data.damage=f.frame>=12?5:std::abs(gap.x)>1?8.5f:8;
    if(q.id=="f46"&&b.action==Action::Tilt&&b.variant==2&&b.frame>=3&&b.frame<=12&&gap.y>.66f)continue;
    const bool rear=(p.id=="f47" && gap.x*direction<0 && ((f.action==Action::Jab && f.variant==0)||(f.action==Action::Tilt && f.variant==0)||
     (f.action==Action::Heavy && f.variant!=1)||(f.action==Action::Air && f.variant==1)))||(p.id=="c_orehagora" && f.action==Action::Heavy && f.variant==2 && gap.x*direction<0)||(p.id=="c_ctho"&&cth_behind(f,gap,direction))||(p.id=="c_ladylimee"&&lim_behind(f,gap,direction))||(p.lean_window()&&teq_behind(f,gap,direction))||(p.scarf_pin()&&boni_behind(f,gap,direction))||(p.companion()&&pvs_behind(f,gap,direction))||(p.tiger&&f.action==Action::Heavy&&f.variant==2&&f.frame>=22)||(p.bee&&f.action==Action::Heavy&&f.variant==2&&f.frame>=20)||(p.fortune&&kei_behind(f,gap,direction));
    if(p.id=="f47"){
      int age=f.frame-f.move.start;
      auto x=std::abs(gap.x);
      if(f.action==Action::Special && f.variant==1 && age>=2)data.damage=10;
      if(f.action==Action::Special && f.variant==2 && gap.y>1.05f)continue;
      if(f.action==Action::Dash && age>=4)data.damage=6;
      if(f.action==Action::Heavy && !f.charge)data.damage=f.variant==0?(x<.6f?14.f:15.5f):f.variant==1?(age<3?(x<.5f?15.f:18.f):(x<.5f?8.f:11.f)):(x<.6f?10.f:12.f);
      if(f.action==Action::Air && f.variant==1){data.damage=age<3?(rear?10:12):(rear?6:7.5f);data.angle=rear?-80.f:37.f;}
      if(f.action==Action::Air && f.variant==2)data.damage=age>=3?6:x<.55f?9:x<.99f?11:13.5f;
      if(f.action==Action::Air && f.variant==4)data.damage=age>=2?10:b.grounded?13:14;
    }
    if(q.id=="f47" && b.action==Action::Tilt && b.variant==1 && b.frame>=3 && b.frame<=12 && gap.y<-.95f)continue;
    if(p.id=="f49"){
      if(f.action==Action::Signature && f.f49.rushTarget>=0 && f.f49.rushTarget!=j)continue;
      if(f.action==Action::Air && f.variant){
        data=f.move.impact;
        if(f.variant==4){
          const float extent=std::abs(gap.x);
          data.damage=extent<.38f || extent>.96f?4.f:5.f;
          data.angle=extent>.96f?-90.f:27.f;
        }else if(std::abs(gap.x)<.44f && std::abs(gap.y)<.5f)data.damage=4;
      }
      if(q.id=="f49" && b.action==Action::Special && b.variant==1 && b.frame>=4 && b.frame<=17 && b.frame<b.move.start &&
         ((f.action==Action::Tilt && f.variant==2)||(f.action==Action::Heavy && f.variant==2)))continue;
      if(f.action==Action::Heavy && !f.variant && f.f49.angle>=0 && std::abs(gap.x)<.62f)data.damage*=.9f;
    }
    if((p.id=="f79"||p.id=="f80")){
      float x=std::abs(gap.x);int t=f.frame,v=f.variant;
      if(f.action==Action::Dash&&x<.97f)data.damage=f80sun?7:10.5f;
      if(f.action==Action::Tilt&&v==2&&x<.93f)data.damage=f80sun?3:6;
      if(f.action==Action::Heavy&&v==2){
        float d=t>=f.move.start+6?(x<.95f?(f80sun?6.f:8.f):(f80sun?7.5f:10.f)):(x<.95f?(f80sun?9.f:11.f):(f80sun?10.5f:13.5f));
        data.damage=d*(1+.30f*f.charge/48.f);
      }
      if(f.action==Action::Signature&&t>20){
        if(!(f.f79.locked&(1<<j))){
          if(!f80sun&&t==98&&f.f79.locked&&x<2.5f&&std::abs(gap.y)<2)hit(s,i,j,{12,9,13,55},direction,Action::Signature);
          continue;
        }
        data=t==98?Impact{f80sun?(gap.y>1?6.f:10.f):14.f,14,18,39}:Impact{f80sun?(t==30?7.f:x<1.2f?2.5f:x<2.15f?1.8f:1.4f):.4f,0,0,0};
      }
    }
    if(p.id=="f81"){
      data=common;float x=std::abs(gap.x);int t=f.frame,v=f.variant,c=f.f81.code;
      if(f.action==Action::Dash&&x<1.12f)data.damage=14;
      if(f.action==Action::Air){
        if(!v)data.damage=t>9?6:x<.54f?8:x<1.02f?9:11;
        if(v==2&&t<14&&x<1.04f)data.damage=14;
      }
      if(f.action==Action::Heavy){
        if(!v&&x<1.15f)data.damage=23;
        if(v==1&&t>=14)data.damage=15;
        if(v==2)data.damage=(x<1.f?15.f:17.f)-(t==19&&!b.grounded?4:0);
        float size=1+.3f*f.charge/48.f;data.damage*=size;data.base*=size;
      }
      if(f.action==Action::Tilt&&(c==12||c==13)&&!b.grounded)data.damage-=.5f;
      if(f.action==Action::Special&&!v){
        float dy=gap.y-.49f-f.f81.aim*x*.24f+(f.startedAir?x*.25f:0);
        if(std::abs(dy)>1.02f||gap.x*direction<0||x>reach)continue;
        if(hit(s,i,j,data,direction,Action::Special))f.touched|=1<<j;continue;
      }
      if(f.action==Action::Special&&v==2&&t<=13&&gap.y>1.05f)data.damage=16;
      if(f.action==Action::Special&&v==3&&f.f81.phase==3)data.damage=x<.8f?8:10;
      if(f.action==Action::Special&&v==3&&!f.f81.phase){
        if(gap.x*direction<-.1f||x>reach||std::abs(gap.y)>1.15f)continue;
        if(hit(s,i,j,{},direction,Action::Grab)){begin(f,Action::Special,{0,0,98,0,{}},3);f.f81.phase=1;break;}
        continue;
      }
      if(f.action==Action::Signature&&t>20){
        if(!(f.f81.locked&(1<<j))){
          if(!f.f81.locked||t<43||t>79||gap.x*direction<0||x>reach)continue;
          float opening=.18f+.09f*std::sin(t*.32f);
          bool fan=false;for(int k:{-2,-1,1,2})if(std::abs(gap.y-.49f-x*std::tan(k*opening))<.55f)fan=true;
          if(fan&&hit(s,i,j,{.8f,1,1,46},direction,Action::Signature))f.touched|=1<<j;
          continue;
        }
        int zone=x<3?0:x<6?1:x<9?2:3;
        data=t==39?Impact{2,0,0,0}:t==82?Impact{10.f-1.5f*zone,15,17,42}:Impact{(t-43)%8?.8f:1.2f-.2f*zone,0,0,0};
      }
    }
    if(p.id=="f82"){
      if(f.action==Action::Heavy&&f.variant==2&&std::abs(gap.x)>1.22f)data.damage=14.2f*(1+.3f*f.charge/48.f);
      else if(f.action==Action::Heavy&&f.variant==2)data.damage=15.2f*(1+.3f*f.charge/48.f);
      if(f.action==Action::Signature&&f.frame>=48&&!(f.f82.locked&(1<<j)))continue;
    }
    if(p.id=="c_orehagora"&&!ore_target(f,j,gap,data))continue;
    if(p.id=="c_ctho"&&!cth_target(s,f,j,gap,data))continue;
    if(p.id=="c_ladylimee"&&!lim_target(s,f,j,gap,data))continue;
    if(p.lean_window()&&!teq_target(s,f,j,gap,data))continue;
    if(p.scarf_pin()&&!boni_target(s,f,j,gap,data))continue;
    if(p.companion()&&!pvs_target(s,f,j,gap,data))continue;
    if(p.tiger&&!tiger_target(f,gap,data))continue;
    if(p.bee&&!bee_target(s,f,j,gap,data))continue;
    if(p.fortune&&!kei_target(s,f,j,gap,data))continue;
    if(q.id=="f82"&&((b.action==Action::Heavy&&b.variant==2&&b.frame>=7&&b.frame<=10)||(b.action==Action::Dash&&b.frame>=7&&b.frame<=18))&&f.action==Action::Tilt&&f.variant==2)continue;
    if (slap && (!b.grounded || std::abs(gap.y)>.46f)) continue;
    const bool tucked=q.armored() && b.action==Action::Special && b.variant==3 && b.frame>=6 && b.frame<30;
    const float body = (q.lean_window()?teq_tall(b.teq):q.scarf_pin()?boni_tall(b.boni):1.f)*( tucked?q.height*.57f:b.action==Action::Special && !q.articulated() && b.profile==2 && b.variant==1 && b.frame>=b.move.start ? q.height*.85f : q.height);
    const bool radial=p.custom() && (f.action==Action::Special || f.action==Action::Signature) && p.technique[f.action==Action::Signature?4:f.variant].radius;
    const bool circular = (f.action==Action::Heavy&&f.variant==2&&(p.id=="f12"||p.id=="f13e"||p.id=="f19"||p.id=="f26"||p.id=="f30"||p.id=="f34"||p.id=="f39"||p.id=="f41"||p.id=="f42"||p.id=="f46"||p.id=="f82")) || (f.action==Action::Special&&((p.id=="f17"&&!f.variant)||((p.id=="f36"||p.id=="f37")&&f.variant==2)||(p.id=="f42"&&f.variant==1)||(p.id=="f79"&&!f.variant)||(p.pulse&&f.variant==3))) || (p.id=="f27" && f.action==Action::Special && (!f.variant || f.variant==3)) || (p.id=="f25e" && f.action==Action::Signature && beat>0) || (p.id=="f18" && f.action==Action::Special && f.variant==3) || ((p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f25e" || p.id=="f23" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f14" || p.id=="f13" || p.id=="f11" || p.id=="f10" || p.id=="f08" || p.id=="f07" || p.starfloat) && f.action==Action::Heavy && f.variant==2) || (p.id=="f04" && f.action==Action::Signature) || (p.kong && f.action==Action::Heavy && f.variant==2) || (p.mario && f.action==Action::Heavy && f.variant>0) || (builder && f.action==Action::Heavy && f.variant==2) || (springs && (f.action==Action::Heavy && f.variant==2 || f.action==Action::Special && !f.variant)) || (crest && ((f.action==Action::Heavy && f.variant==2) || (f.action==Action::Special && f.variant==3 && beat==4))) || (pair && f.action==Action::Heavy && f.variant==2) || (hero && ((f.action==Action::Heavy && f.variant==2) || (f.action==Action::Special && f.variant>=2 && (f.variant==2 || f.spell>=11 || f.spell==9)))) || (plant && ((f.action==Action::Heavy && f.variant==2) || (f.action==Action::Jab && f.variant==4))) || (tiger && (f.action==Action::Special || (f.action==Action::Signature && beat==86) || (f.action==Action::Heavy && f.variant==2))) || (town && f.action==Action::Heavy && f.variant==2) || (regal && f.action==Action::Heavy && f.variant==2) || (relic && f.action==Action::Heavy && f.variant==2) || (wyrm && f.action==Action::Heavy && f.variant==2) || (tide && ((f.action==Action::Heavy && f.variant>0) || (f.action==Action::Special && f.variant==1 && f.option==3 && f.frame-f.slope<3))) || (cloud && f.action==Action::Heavy && f.variant==2) || (ken && f.action==Action::Signature && f.finisher_kind==2) || (duel && f.action==Action::Special && f.variant==1) || (buggy && (f.skid || f.action==Action::Dash)) || (orchard && f.action==Action::Dash && std::abs(gap.x)<.6f) || ((halo || orchard || arts || buggy || flock || duel) && f.action==Action::Heavy && f.variant==2) || radial || (frog && (f.action==Action::Taunt || (f.action==Action::Heavy && f.variant==2))) || ((p.kong || p.armored() || p.flutter || p.starfloat) && f.action==Action::Special && f.variant==3) || f.action == Action::Air && f.variant != 1 && f.variant != 2 && f.variant!=5 ||
                          f.action == Action::Special && f.variant == 2 || f.variant == 1 && (f.action == Action::Tilt || f.action == Action::Heavy);
    if((q.id=="f68" || q.id=="f45") && b.action==Action::Special && b.variant==2 && b.power && data.damage>0 && f.action!=Action::Grab){
      bool popped=false;
      for(int side=0;side<2;++side){
        if(b.option&(1<<side))continue;
        float dx=gap.x+(side?.42f:-.42f)*b.facing;
        float dy=gap.y+(side?1.99f:1.9f)-p.height*.56f;
        if((!circular && dx*direction<-.25f) || std::abs(dx)>reach+.29f || std::abs(dy)>.57f)continue;
        b.option|=1<<side;
        if(!--b.power){b.move.total=b.frame+7;b.v.y=0;}
        popped=true;f.touched|=1<<j;cue(s,"hit_light");break;
      }
      if(popped)continue;
    }
    const bool flower=q.id=="f13e"&&b.action==Action::Special&&!b.variant&&b.frame>=9&&b.frame<=34&&gap.x*b.facing<0;
    const bool shell=q.id=="f24"&&gap.x*b.facing*(b.action==Action::Tilt&&b.variant!=1?-1:1)>0&&std::abs(gap.y)<.84f;
    if (!overhead && !looseChain && ((!circular && !trail && !rear && !(brawler && f.action==Action::Heavy && f.variant==2) && gap.x * direction < -.18f) || std::abs(gap.x) > reach + q.width * .35f + (flower?.52f:0.f) + (shell?.86f:0.f) ||
        gap.y > (halo && f.action==Action::Heavy && f.variant==1?4.6f:p.height * (circular ? 1.f : .72f)) || gap.y < -body * .70f)) continue;
    if(q.id=="f39"&&f.action!=Action::Grab&&regal_guard(b,p.height*.5f-gap.y))continue;
    int launch_dir = rear?-direction:!p.articulated() && f.action == Action::Special && f.profile == 5 && f.variant == 3 ? (b.p.x > 0 ? -1 : 1) : direction;
    if ((p.kong || p.armored() || p.pulse || p.flutter || p.starfloat) && f.action==Action::Special && f.variant>=2) launch_dir=gap.x<0?-1:1;
    if (radial) launch_dir=gap.x<0?-1:1;
    const bool onFloor=b.grounded;
    if(p.id=="f39")bury=f.action==Action::Special&&f.variant==2&&!f.f39.slam&&b.grounded&&!b.shield;
    if(wyrm && f.action==Action::Special && f.variant==1){
      if(hit(s,i,j,{},f.facing,Action::Grab)){
        if(s.on("percent"))b.percent+=4;
        f.dealt+=4;++f.hits;f.slope=beat;return;
      }
      continue;
    }
    const bool groundedBeforeContact=b.grounded;
    if(p.starfloat && f.action==Action::Special && !f.variant){
      if(hit(s,i,j,{},f.facing,Action::Grab)){f.touched|=1<<j;break;}
      continue;
    }
    if(p.id=="f23" && f.action==Action::Special && (f.variant==1 || f.variant==2 && beat<6)){
      if(hit(s,i,j,{},f.facing,Action::Grab)){
        f.option=1;f.touched|=1<<j;f.v.x=0;break;
      }
      continue;
    }
    if(p.id=="f14" && f.action==Action::Special && f.variant==1){
      if(hit(s,i,j,{},f.facing,Action::Grab)){
        f.halo_target=f.p;f.option=1;f.grounded=false;f.v={0,8.65f};f.coyote=0;f.touched|=1<<j;break;
      }
      continue;
    }
    if(p.id=="f11" && f.action==Action::Special && f.variant==2){
      if(hit(s,i,j,{},f.facing,Action::Grab)){
        if(s.on("percent"))b.percent+=5;
        ++f.hits;f.dealt+=5;f.touched|=1<<j;break;
      }
      continue;
    }
    bool absorbed=flutter_armor(q,b,data.damage,f.action);
    if (hit(s, i, j, data, launch_dir, f.action, b.shield_release == 1)) {
      if(p.id=="f29" && !b.shield){
        if(f.action==Action::Heavy && f.variant==2)b.stun=31,b.launch=b.v={};
        if(f.action==Action::Special && f.variant==3 && !f.option){f.v.y=6.3f;f.grounded=false;b.stun=24;}
      }
      if(p.id=="f23" && f.action==Action::Signature && beat>=21)f.option=1;
      if(p.id=="f16" && f.action==Action::Special && f.variant==3){
        f.slope=1;f.v={-3.1f*f.facing,6.1f};f.grounded=false;f.coyote=0;
      }
      if(p.id=="f15" && f.action==Action::Special && !f.variant){
        for(auto& o:s.objects)if(o.kind==Object::Kind::Wave && o.owner==i && o.source_profile==f.profile && !o.age)
          o.touched|=uint8_t(1<<j);
      }
      if(p.id=="f15" && f.action==Action::Special && f.variant==3 && beat==20 && !b.shield){
        b.stun=60;b.slow=60;b.hurt_pose=6;b.v=b.launch={};
      }
      if(p.id=="f38" && b.shield && f.action==Action::Special && (f.variant==1 || f.variant==3)){
        f.v.x=-3.5f*f.facing;f.option=-1;f.move.active=0;f.power=0;
      }
      if(p.id=="f13" && f.action==Action::Special && f.variant==1 && !b.shield){
        f.grounded=false;f.v={-4.1f*f.facing,5.3f};f.coyote=0;f.option=1;
      }
      if(p.id=="f11" && f.action==Action::Special && f.variant==1 && !b.shield){
        f.option=1;f.v.x=f.facing*1.2f;f.v.y=3.8f;f.grounded=false;
      }
      if(absorbed){f.touched|=uint8_t(1<<j);continue;}
      if(ken && f.action==Action::Special && f.variant==1 && !data.base && !b.shield){
        b.launch.x=f.facing*(5.5f+1.35f*f.power);b.v.x=0;
      }
      if(duel && f.action==Action::Special && f.variant==3 && f.power && !b.shield){
        b.stun=std::max(b.stun,f.power==2?60:39);b.launch={0,0};
      }
      if((p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f25e" || p.id=="f23" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f14" || p.id=="f13" || p.id=="f11" || p.id=="f10" || p.id=="f08" || p.id=="f07" || p.starfloat) && !data.base && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(p.flutter && !data.base && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(p.id=="f04" && data.base==0 && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        f.power|=1<<j;
        if(f.action==Action::Signature && std::abs(gap.y)>.9f)f.power|=1<<(8+j);
      }
      if(p.kong && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Signature || f.action==Action::Special && f.variant>=2)f.power|=1<<j;
        if(f.action==Action::Special && f.variant==1 && !f.started_air && groundedBeforeContact && std::abs(gap.y)<.12f){
          b.stun=65;b.hurt_pose=4;b.grounded=true;b.v=b.launch={};b.p.y=f.p.y;
        }
      }
      if(p.mario && (f.action==Action::Signature || f.action==Action::Air && f.variant==4 || f.action==Action::Special && f.variant==2) && !b.shield && b.attacker==i && b.damage_at==s.ticks)
        f.power|=1<<j;
      if(nova && (!beat && f.action==Action::Signature || f.action==Action::Special && f.variant==2 && f.sky.octa) && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(builder && f.action==Action::Signature && !beat && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(springs && f.action==Action::Signature && !beat && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(crest && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Signature && !beat)f.power|=1<<j;
        if(f.action==Action::Special && f.variant==2 && !beat){f.power=j+1;f.halo_target=gap;}
      }
      if(terry && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Signature && !beat || f.action==Action::Special && f.command==6 && beat<19)f.power|=1<<j;
        if(f.action==Action::Special && !data.base && f.variant>=2)f.option|=1<<j;
      }
      if(pair && f.action==Action::Signature && !beat && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(hero && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Signature && !beat)f.power|=1<<j;
        if(f.action==Action::Special && f.variant==2 && data.damage==3)f.option|=1<<j;
        if(f.action==Action::Special && f.variant==3){
          if(f.spell==5){b.stun=78;b.launch={};b.hurt_pose=4;}
          if((f.spell==8 || f.spell==9) && random(s)%100<std::min(98.f,1.f+.57f*b.percent+.15f*f.percent))b.banished=true;
        }
      }
      if(mask && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Dash && !beat){
          f.v.x=2.85f*f.facing;
          b.launch.x=4.8f*f.facing;
        }
        if(f.action==Action::Signature && !beat)f.power=j+1;
        if(f.action==Action::Special && f.variant==2){
          f.power=1;
          if(f.started_air)b.launch.x=-f.facing*4.25f;
        }
        if(echo>0){
          float extra=echo*(f.action==Action::Heavy?1+.30f*f.charge/48:1);
          if(s.on("percent"))b.percent+=extra;f.dealt+=extra;++f.hits;
        }
      }
      if(plant && f.action==Action::Signature && !beat && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(tiger && f.action==Action::Signature && !beat && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power=j+1;
      if(town && f.action==Action::Signature && !beat && !b.shield && b.attacker==i && b.damage_at==s.ticks)f.power|=1<<j;
      if(regal && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Signature && !beat)f.power|=1<<j;
        if(f.action==Action::Special && f.variant==2 && data.damage==3)f.option|=1<<j;
        if(groundedBeforeContact && f.action==Action::Tilt && f.variant==2 && (data.damage==13 || data.damage==8) && std::abs(gap.y)<.23f){
          b.stun=44;b.hurt_pose=4;b.grounded=true;b.launch=b.v={};
        }
      }
      if(relic && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Signature && !beat)f.power|=1<<j;
        if(f.action==Action::Special && f.variant==2 && data.damage==3)f.option|=1<<j;
        if(f.action==Action::Tilt && f.variant==2 && beat<4)b.launch.x=f.facing*6.3f;
        if(f.action==Action::Dash && beat<20)b.launch.x=f.facing*1.85f;
        if(f.action==Action::Air && f.variant==4)f.v.y=7;
      }
      if(wyrm && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        if(f.action==Action::Special && f.variant==3 && data.damage==45)f.power|=1<<j;
        if(f.action==Action::Signature && beat<60){
          if(beat<8){++f.option;f.power|=1<<j;}
          b.stun=beat<8?31:34;b.v=b.launch={};
        }
      }
      if(ink && !b.shield){
        int coat=0;
        if(f.action==Action::Heavy && f.levin && (!f.variant || f.variant==2 || beat))coat=30;
        if(f.action==Action::Special && f.variant==1 && f.levin){
          coat=24;if(b.grounded){b.stun=55;b.v=b.launch={};}
        }
        if(f.action==Action::Signature && beat==96)coat=65;
        if(f.action==Action::Jab && f.variant==3 && beat==12)coat=16;
        b.ink_coat=std::min(100,int(b.ink_coat)+coat);
        if(f.action==Action::Air && !data.base){b.v.y=f.v.y;b.grounded=false;}
      }
      if(witch && !b.shield){
        if(f.action==Action::Special && f.variant==1){
          if(f.started_air)f.ejected=true;
          else if(!data.base)b.launch.x=f.facing*7.2f;
        }
        if(f.action==Action::Air && !data.base){b.v.y=f.v.y;b.grounded=false;}
      }
      if(tide && !b.shield){
        if(f.action==Action::Signature && !beat)f.chain_target=j;
        if(f.action==Action::Special && f.variant==1 && !beat && f.option==1 && !data.base)b.stun=std::max(34,b.stun);
        if(f.action==Action::Dash && beat!=20)b.launch.x=f.facing*5.6f;
      }
      if(cloud && f.action==Action::Signature && !beat && !b.shield && f.chain_target<0){
        f.chain_target=j;f.halo_target.y=f.p.y;
      }
      if(arts && f.action==Action::Signature && !b.shield &&
          (f.chain_target<0 || (!beat && std::abs(gap.x)<std::abs(s.fighters[f.chain_target].p.x-f.p.x))))f.chain_target=j;
      if (young && f.action==Action::Air && f.variant==4 && !b.shield && !f.charge) {
        f.v.y=6.4f;f.charge=1;f.move.active=29;
      }
      if ((young || frog || brawler || gale || prism || halo || orchard || tome || arts || buggy || flock || duel || cloud || tide || witch || ink || wyrm || relic || regal || town || tiger || plant || mask || hero || pair || terry || crest || springs || builder || nova || p.mario || p.kong || p.flutter || p.starfloat || p.id=="f07" || p.id=="f08" || p.id=="f10" || p.id=="f11" || p.id=="f13" || p.id=="f14" || p.id=="f48" || p.id=="f45" || p.id=="f43" || p.id=="f40" || p.id=="f38" || p.id=="f35" || p.id=="f33" || p.id=="f31" || p.id=="f29" || p.id=="f27" || p.id=="f25e" || p.id=="f23" || p.id=="f21e" || p.id=="f20" || p.id=="f18" || p.id=="f16" || p.id=="f15" || p.id=="f04") && data.base==0 && !b.shield) {
        if(builder && f.action==Action::Heavy && f.variant==1){
          b.grounded=false;b.p=glm::mix(b.p,f.p+glm::vec2(.28f*f.facing,1.53f),.53f);
          b.v=b.launch={};
        }
          if(tome && f.action==Action::Special && f.variant==3 && s.on("percent")) f.percent=std::max(0.f,f.percent-data.damage);
      if((orchard || buggy) && f.action==Action::Dash) b.launch.x=f.facing*5.3f;
        b.stun=std::max(b.stun,12);
        if (brawler && f.action==Action::Signature) {
          f.grounded=b.grounded=false;f.v.y=b.v.y=4.9f;
        } else if (f.action==Action::Special && !f.grounded) {
          b.v.y=f.v.y; b.grounded=false;
        }
      }
      f.touched |= uint8_t(1 << j);
      if(p.id=="c_orehagora")ore_landed(s,i,j);
      if(p.id=="c_ctho")cth_landed(s,i,j);
      if(p.id=="c_ladylimee")lim_landed(s,i,j);
      if(p.lean_window())teq_landed(s,i,j);
      if(p.scarf_pin())boni_landed(s,i,j);
      if(p.id=="f03"&&!b.shield&&!b.parry_pose){
        if(f.action==Action::Air&&f.variant==4){f.f03.bounce=f.frame;f.v.y=8.65f;f.grounded=false;}
        if(f.action!=Action::Grab&&data.base==0){
          b.launch={};b.v=f.v;b.stun=std::max(9,b.stun);
          if(f.action==Action::Special){b.p.x=f.p.x+.73f*f.facing;b.p.y=f.p.y;b.grounded=false;}
        }
        if(f.action==Action::Heavy&&!f.variant&&!f.f03.second)
          for(auto& o:s.objects)if(o.owner==i&&o.source_profile==f.profile&&o.prop==4&&o.age<=2)o.touched|=1<<j;
      }
      if(p.id=="f04e"&&!b.shield&&!b.parry_pose&&data.base==0&&f.action!=Action::Grab){
        b.v=f.v;b.launch={};b.stun=std::max(b.stun,8);
        if(f.action==Action::Special||f.action==Action::Air||f.action==Action::Heavy){
          b.grounded=f.grounded;b.p.y=f.p.y;b.v.y=f.v.y;
        }
        if(f.action==Action::Signature){b.grounded=false;b.p.y+=.16f*(f.p.y+f.f04e.aim*std::abs(gap.x)/8-b.p.y);b.v.y=0;}
      }
      if(p.id=="f09"){
        if(f.action==Action::Dash&&f.frame<25){f.v.x=1.45f*f.facing;if(!b.shield)b.v.x=.77f*f.facing;}
        if(f.action==Action::Special&&f.variant==1){f.f09.impactHit=true;f.v={-f.facing*2.1f,4.66f};f.move.total=f.frame+18;}
        if(f.action==Action::Special&&f.variant==2)f.f09.impactHit=data.damage>=20;
        if(f.action==Action::Special&&f.variant==3&&f.frame<40)f.f09.cyclones[j]=f.frame;
        if(f.action==Action::Special&&f.variant==3&&f.frame<40&&!b.shield){b.p+=(f.p-b.p)*.23f;b.grounded=f.grounded;b.v.y=f.v.y;
        }
      }
      if(p.id=="f12"&&f.action==Action::Special){
        if(!f.variant&&!b.shield&&!b.parry_pose){f.f12.bounced=true;f.grounded=false;f.helpless=true;f.v={-f.facing*4.2f,6.1f};f.move.total=f.frame+25;}
        if(f.variant==1&&b.shield)b.shield_hp-=10;
        if(f.variant==3&&!b.shield&&!b.parry_pose){b.f12.bloom=210;b.f12.artist=i;f.move.total=186;}
      }
      if(p.id=="f13e"&&f.action==Action::Dash&&f.frame<=9&&!b.shield){f.v.x*=.24f;b.v.x=f.facing*1.24f;}
      if(p.id=="f13e"&&f.action==Action::Special&&f.variant==2&&f.frame<31&&!b.shield){b.p.y=f.p.y+.58f;b.grounded=false;b.v.y=10.55f;}
      if(p.id=="f17"&&f.action==Action::Special&&!f.variant)f.f17.spinTicks[j]=f.frame;if(p.id=="f17"&&f.action==Action::Air&&data.damage==20)f.f17.light=5;
      if(p.id=="f19"&&f.action==Action::Special&&f.variant==1){f.v={-2.7f*f.facing,4.1f};f.move.total=f.frame+25;f.move.active=f.frame-16;}
      if(tip&&!b.shield)f.f21.bright=5;
      if(launcher&&!b.shield)f.f21.liftMask|=(1<<j);
      if(p.id=="f24"&&f.action==Action::Special&&f.variant==3&&!b.shield&&!b.parry_pose){
        if(onFloor){b.grounded=true;b.stun=int(62+b.percent*.93f);b.launch={};b.v={};}
        else {b.stun=16;b.launch.y=3.6f;}
      }
      if(p.id=="f25"&&f.action==Action::Special&&f.variant==2&&f.frame<20&&!b.shield){
        if(f.frame>=11)f.f25.lastFire[j]=f.frame;b.grounded=false;b.v={f.v.x,f.v.y+.3f};
      }
      if(p.id=="f26"){
        if(bury&&!b.shield){b.f26.buried=46;b.v=b.launch={};b.grounded=true;}
        if(f.action==Action::Special&&f.variant==1){
          if(f.f26.digit==8&&!b.shield){b.f26.ice=58;b.v=b.launch={};}
          if(f.f26.digit==7)for(int z=-1;z<=1;z++){
            Object fruit{};fruit.kind=Object::Kind::Pulse;fruit.source_profile=f.profile;fruit.prop=7;fruit.owner=i;fruit.radius=.26f;fruit.life=250;
            fruit.p=b.p+glm::vec2(z*.68f,1.46f);fruit.v={z*1.45f,2.75f};s.objects.push_back(fruit);
          }
        }
      }
      if(p.id=="f36"&&f.action==Action::Dash&&f.frame<22&&!b.shield&&!b.parry_pose){
        b.p.x=f.p.x+.59f*f.facing;b.v.x=f.v.x;b.stun=10;}
      if(p.id=="f37"&&f.action==Action::Air&&f.variant==4&&f.frame<34&&!b.shield){b.p.y=f.p.y-.32f;b.v=f.v;b.grounded=false;}
      if(p.id=="f37"&&f.action==Action::Special&&f.variant==2&&f.frame-f.f37.mirror<28&&!b.shield){b.p=f.p;b.v=f.v;b.grounded=false;}
      if(p.id=="f39"&&bury){b.launch=b.v={};b.grounded=true;b.f39.buried=b.stun=42;}
      if(p.id=="f42"&&!b.shield&&f.action==Action::Special&&f.variant==1&&f.frame<44+f.f42.extend){
        b.p=f.p+glm::vec2(.6f*f.facing,0);b.v=f.v;b.launch={};b.grounded=f.grounded;
      }
      if(p.id=="f44"&&!b.shield&&f.action==Action::Special&&f.variant==2&&f.frame<37){
        b.p=f.p+glm::vec2(.57f*f.facing,0);b.v=f.v;b.grounded=f.grounded;
      }
      if(p.id=="f46"&&!b.shield&&((f.action==Action::Dash&&f.frame<35)||(f.action==Action::Heavy&&f.variant==1&&f.frame<31)||(f.action==Action::Air&&f.variant==2&&f.frame<10))){
        b.p=f.p+glm::vec2(.71f*direction,0);b.v=f.v;b.grounded=f.grounded;
      }
      if(p.id=="f47" && !b.shield && b.damage_at==s.ticks){
        if(f.action==Action::Jab && f.variant==2 && gap.y<.12f){b.f47.buried=26;b.v=b.launch={};b.grounded=true;}
        if(f.action==Action::Special && f.variant==2 && f.frame<40){b.p=f.p+glm::vec2(.63f*f.facing,0);b.v=f.v;b.grounded=false;}
      }
      if(p.id=="f49" && !b.shield && b.damage_at==s.ticks){
        if(f.action==Action::Signature)f.f49.rushTarget=j;
        if(f.action==Action::Signature || (f.action==Action::Special && f.variant==0 && !f.f49.uppercut))f.v.x=0;
        if(data.base==0 && (f.action==Action::Signature || (f.action==Action::Special && f.variant==2))){
          b.v=f.v;b.grounded=f.grounded;b.p=f.p+glm::vec2((f.action==Action::Signature?1.08f:.62f)*f.facing,0);
        }
      }
      if((p.id=="f79"||p.id=="f80")&&!b.f79.flash&&!b.shield&&!b.parry_pose&&f.action!=Action::Grab&&!data.base){
        b.stun=std::max(16,b.stun);b.launch={};b.v=f.v;
        if(f.action==Action::Signature){f.f79.locked|=1<<j;s.freeze=1;}
        else if(f.action==Action::Special&&f.variant==2&&!f80sun&&f.frame<41){f.f79.locked|=1<<j;b.stun=32;b.grounded=false;}
        else if(f.action==Action::Special&&f.variant==2&&f80sun){b.v={2.6f*f.facing,6.7f};b.grounded=false;}
        else{b.p=f.p+glm::vec2(.73f*f.facing,0);b.grounded=f.grounded;}
      }
      if(p.id=="f81"){
        if(f.action==Action::Special&&f.variant==1&&b.shield){f.f81.blocked=true;f.v.x=0;f.move.total=f.frame+39;}
        if(!b.shield&&!b.parry_pose&&f.action!=Action::Grab){
          if(f.action==Action::Signature){f.f81.locked|=1<<j;b.stun=24;}
          if(f.action==Action::Special&&f.variant==1&&f.frame==16){b.stun=47;b.launch={};b.v={};}
          if(f.action==Action::Tilt&&(f.f81.code==13||f.f81.code==10))b.stun=34;
          if(!data.base&&f.action!=Action::Signature){b.launch={};b.v=f.v;b.stun=std::max(22,b.stun);b.p=f.p+glm::vec2(.79f*f.facing,0);b.grounded=f.grounded;}
        }
      }
      if(p.id=="f82"&&!b.shield&&!b.parry_pose&&f.action!=Action::Grab){
        if(f.action==Action::Air&&f.variant<2&&f.f82.stage<2){
          b.stun=23;b.launch={};f.v.y=std::max(f.v.y,1.28f);
          b.v=f.v;b.v.y+=1.32f;b.p=f.p+glm::vec2(.76f*f.facing,.06f);b.grounded=false;
        }
        if(f.action==Action::Special&&f.variant==1&&f.f82.stage<2){
          b.stun=18;b.launch={};b.v={};b.grounded=f.grounded;
        }
        if(f.action==Action::Special&&f.variant==0&&f.f82.magic==2)b.f82.frozen=b.stun=33;
        if(f.action==Action::Signature){f.f82.locked|=1<<j;b.stun=38;}
        if(!data.base){b.launch={};b.v=f.v;b.stun=std::max(12,b.stun);
          if(f.action!=Action::Special||f.variant==2){b.p=f.p+glm::vec2(.73f*f.facing,0);b.grounded=f.grounded;}}
      }
      if(p.flutter && f.action==Action::Special && !f.variant && !b.shield && !b.parry_pose && b.attacker==i && b.damage_at==s.ticks){
        b.v=b.launch={};b.p=f.p+glm::vec2(-.9f*f.facing,.18f);b.grounded=false;b.stun=76;b.hurt_pose=5;
      }
      if ((p.mario || p.id=="f18") && f.action==Action::Special && f.variant==1 && !b.shield && !b.parry_pose)
        b.facing = -b.facing;
    }
    if (f.action == Action::Grab && f.caught >= 0) break;
  }
}
void celestial_step(State& s,int i){
  auto& a=s.fighters[i];auto& z=a.sky;
  if(!active(a))return;
  if(z.flash)--z.flash;
  int best=-1;
  for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j]) && (best<0 || s.fighters[j].stock>s.fighters[best].stock))best=j;
  if(!z.wing && !z.spent && best>=0){
    auto& rival=s.fighters[best];int lead=a.stock-rival.stock;
    float threshold=lead<=-2?30.f:lead<0?std::clamp(40.f+.23f*rival.percent,40.f,90.f):
      !lead?std::clamp(80.f+.167f*(rival.percent-130.f),80.f,100.f):lead==1?std::clamp(85.f+.25f*(rival.percent-50.f),85.f,105.f):110.f;
    if(a.percent>=threshold){
      z.wing=true;z.grant=a.dealt+(lead<0?113.f:90.f);z.ko=a.ko;
      ++a.air_jumps;cue(s,"cell_pick");
    }
  }
  if(z.wing && (a.ko>z.ko || a.dealt>=z.grant)){
    z.wing=false;z.spent=true;a.air_jumps=std::min(1,a.air_jumps);
  }
  if(z.flight){
    z.flare.x+=z.dir*(z.tier==2?.114f:z.tier==1?.169f:.25f);
    bool contact=!--z.flight;
    for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j])){
      auto& b=s.fighters[j];
      if(glm::length(z.flare-b.p-glm::vec2(0,.95f))>.72f+.12f*z.tier)continue;
      if(hit(s,i,j,{z.tier==2?6.f:z.tier?3.5f:3.f,0,0,0},z.dir,Action::Special) && !b.shield && b.attacker==i && b.damage_at==s.ticks){b.stun=14;b.launch=b.v={};}
      contact=true;
    }
    if(contact){z.flight=0;z.burst=1;z.fire_age=0;}
  }else if(z.burst){
    int t=++z.fire_age;
    int delay=z.tier==2?7:z.tier?10:3;
    int n=z.tier==2?6:z.tier?3:0;
    int step=t-delay;
    if(step>=0 && step<=n*3 && !(step%3)){
      bool end=step==3*n;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j])){
        auto& b=s.fighters[j];float dist=glm::length(z.flare-b.p-glm::vec2(0,.94f));
        if(dist>(z.tier==2?3.24f:z.tier?1.92f:1.31f))continue;
        float value=!z.tier?10.5f:z.tier==1?(end?9:3.7f):dist<1.18f?(end?11:3.7f):dist<2.18f?(end?8:2.7f):(end?4:2.f);
        if(hit(s,i,j,{value,end?8.f:0.f,end?11.f:0.f,54},z.dir,Action::Special) && !b.shield && b.attacker==i && b.damage_at==s.ticks && !end){
          b.v=b.launch={};b.stun=8;
        }
      }
    }
    if(step>n*3+6)z.burst=0;
  }
  if(z.surge){
    --z.surge;z.shadow.x+=z.side*.32f;
    for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j])){
      auto& b=s.fighters[j];
      if(glm::length(z.shadow-b.p-glm::vec2(0,1))>1.09f)continue;
      if(hit(s,i,j,{1.5f+3.f*z.charge/32.f,3,4,42},z.side,Action::Special) && !b.shield && b.attacker==i && b.damage_at==s.ticks){
        z.orbs=std::min(5,(z.host==j?z.orbs:0)+1+z.charge/16);
        z.host=j;z.timer=134;z.collided=0;
      }
      z.surge=0;break;
    }
  }
  if(z.orbs && z.host>=0){
    auto& b=s.fighters[z.host];if(!active(b)){z.orbs=0;z.host=-1;return;}
    for(int j=0;j<int(s.fighters.size());++j)if(j!=z.host && enemy(a,s.fighters[j]) && !(z.collided&(1<<j))){
      auto& other=s.fighters[j];
      for(int k=0;k<z.orbs;++k){
        float phi=.098f*s.ticks+6.283185f*k/z.orbs;
        if(glm::length(other.p-b.p-glm::vec2(1.1f*std::cos(phi),.63f*std::sin(phi)))>.64f)continue;
        if(hit(s,i,j,{7,6,8,51},other.p.x>b.p.x?1:-1,Action::Special))z.collided|=1<<j;
        break;
      }
    }
    if(!--z.timer){
      --z.orbs;z.timer=6;
      if(hit(s,i,z.host,{6.5f,z.orbs?0.f:7.f,z.orbs?0.f:9.f,60},b.p.x>a.p.x?1:-1,Action::Special) && !b.shield && b.attacker==i && b.damage_at==s.ticks && z.orbs)b.stun=10;
      if(!z.orbs)z.host=-1;
    }
  }
}
void workshop_step(State& s,int i,const std::vector<Surface>& floors,const std::array<Input,8>& inputs){
  auto& a=s.fighters[i];auto& w=a.bench;
  if(w.missing && !--w.missing){
    auto& arena=s.arenas[s.arena];
    float x=std::clamp(a.p.x-a.facing*1.14f,arena.ground.front().left+.5f,arena.ground.back().right-.5f);
    if(ground_at(arena,x)<-100.f)x=arena.ground.front().left+.5f;
    w.table={x,ground_at(arena,x)};w.bench_hp=16;
  }
  if(w.spark)--w.spark;
  for(int j=0;j<int(s.fighters.size());++j){
    auto& b=s.fighters[j];
    if(!enemy(a,b) || b.frame!=b.move.start || b.action<Action::Jab || b.action>Action::Air)continue;
    auto hits=[&](glm::vec2 pos){float x=(pos.x-b.p.x)*b.facing;return x>=-.39f && x<b.move.reach+.37f && std::abs(pos.y-b.p.y)<1.21f;};
    if(w.bench_hp>0 && hits(w.table)){
      w.bench_hp-=int(std::ceil(b.move.impact.damage));
      if(w.bench_hp<=0)w.missing=218;
    }
    for(auto& t:w.tiles)if(t.life && hits(t.pos))t.life=std::max(0,t.life-int(17*b.move.impact.damage));
    if(w.fuse && hits(w.box))w.fuse=1;
  }
  if(w.fuse && w.wired)for(const auto& b:s.fighters)
    if(active(b) && b.grounded && glm::length(b.p-w.pad)<.47f)w.fuse=std::min(w.fuse,20);
  if(w.fuse && !--w.fuse){
    w.spark=12;cue(s,"hit_heavy");
    for(int j=0;j<int(s.fighters.size());++j){
      auto& b=s.fighters[j];if(!enemy(a,b))continue;
      float d=glm::length(b.p-w.box);if(d>2.83f)continue;
      hit(s,i,j,{(w.wired?28.f:20.f)*(d>1.52f?.5f:1.f),10,12,62},b.p.x>w.box.x?1:-1,Action::Special);
    }
  }
  if(w.cart_ticks){
    if(a.action!=Action::Special || a.variant!=1 || a.stun)w.riding=false;
    int t=69-w.cart_ticks;
    if(w.riding)w.cart=a.p;
    else{
      w.cart.x+=w.cart_dir*(w.powered?11.8f:8.67f)*dt;
      float y=ground_at(s.arenas[s.arena],w.cart.x);
      w.cart.y=std::max(y,w.cart.y-.13f);
    }
    if(t%15==0){
      w.rail=0;
      for(int k=0;k<4;++k)if(w.stock[k]){--w.stock[k];w.rail=15;break;}
    }else if(w.rail)--w.rail;
    for(int j=0;j<int(s.fighters.size());++j){
      auto& b=s.fighters[j];
      if(!enemy(a,b) || w.cart_hits&(1<<j) || glm::length(b.p-w.cart)>1.25f || b.protection)continue;
      if(!w.riding && b.grounded && w.prisoner<0 && b.held_by<0 && !b.stun){
        w.prisoner=j;w.cart_hits|=1<<j;w.cart_ticks=std::min(39,w.cart_ticks);
      }else if(hit(s,i,j,{w.powered && t<21?19.f:std::max(7.5f,15.6f-.14f*t),8,10,39},w.cart_dir,Action::Special))w.cart_hits|=1<<j;
    }
    if(w.prisoner>=0){
      auto& b=s.fighters[w.prisoner];auto& in=inputs[w.prisoner];
      if(in.jump || in.attack || in.special)w.cart_ticks=std::max(1,w.cart_ticks-2);
      b.p=w.cart;b.stun=3;b.v=b.launch={};b.grounded=false;
      if(w.cart_ticks<=1 || !active(b)){b.v.y=6;w.prisoner=-1;}
    }
    if(!--w.cart_ticks)w.riding=false;
  }
  if(w.anvil){
    if(a.stun && !w.rebound)w.cancelled=true;
    float old=w.weight.y;w.drop=std::max(-17.f,w.drop-.28f);w.weight.y+=dt*w.drop;
    bool landed=false;
    for(const auto& floor:floors)if(over(floor,w.weight.x) && w.drop<0){
      float y=floor_at(floor,w.weight.x);
      if(old>=y && w.weight.y<=y){landed=true;w.weight.y=y;}
    }
    if(w.drop<0)for(int j=0;j<int(s.fighters.size());++j){
      auto& b=s.fighters[j];auto diff=w.weight-b.p;
      if(!enemy(a,b) || w.fall_hits&(1<<j) || std::abs(diff.x)>1.15f || diff.y<-.94f || diff.y>1.42f)continue;
      if(hit(s,i,j,{w.rebound?8.f:w.cancelled?10.f:18.f,7,12,55},a.facing,Action::Air))w.fall_hits|=1<<j;
    }
    --w.anvil;
    if(landed){
      if(w.rebound)w.anvil=0;
      else{w.rebound=true;w.drop=3.2f;w.fall_hits=0;}
    }
  }
}
void objects_step(State& s, const std::vector<Surface>& floors) {
  for(int j=0;j<int(s.fighters.size());j++){
    auto& b=s.fighters[j];
    if(b.f24.mindLock&&!--b.f24.mindLock){
      int owner=b.f24.psychic;b.f24.psychic=-1;
      if(owner<0||owner>=int(s.fighters.size()))continue;
      for(int k=0;k<int(s.fighters.size());k++){
        auto& q=s.fighters[k];
        if(!enemy(s.fighters[owner],q)||glm::length(q.p-b.p)>1.31f||q.stand)continue;
        q.shield=false;q.protection=0;q.shield_release=90;q.f24.flashTime=11;
        hit(s,owner,k,{40,15,18,49},b.f24.psyDir,Action::Signature);
      }
    }
  }
  for (auto& o : s.objects) {
    if(o.pulse_tick<=-680){
      int keeper=-680-o.pulse_tick;
      if(keeper>=int(s.fighters.size()) || !active(s.fighters[keeper]))o.life=0;
      continue;
    }
    bool pack=o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f73";
    if(pack && o.pressure==3 && o.life==1){
      for(int k=0;k<int(s.fighters.size());++k){
        auto& b=s.fighters[k];if(k==o.pulse_tick)b.carrying_egg=false;
        if(active(b) && glm::length(o.p-b.p-glm::vec2(0,.8f))<=1.37f)
          hit(s,k==o.owner?-1:o.owner,k,o.impact,b.p.x<o.p.x?-1:1,Action::Neutral);
      }
      cue(s,"hit_heavy");
    }
    --o.life;
    if (o.life <= 0) continue;
    const auto before = o.p;
    ++o.age;
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f48"){
      o.p+=o.v/60.f;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(s.fighters[o.owner],s.fighters[j])){
        auto g=o.p-s.fighters[j].p;
        if(std::abs(g.x)<.57f && g.y>-.08f && g.y<1.86f){
          hit(s,o.owner,j,o.impact,o.v.x<0?-1:1,Action::Special);o.life=0;break;
        }
      }
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f45" && o.pressure>=5){
      auto& a=s.fighters[o.owner];
      if(o.pressure==5 || o.pressure==10)continue;
      if(o.pressure==8 || o.pressure==9)o.p+=o.v/60.f;
      if(o.pressure==9 && o.mark && a.action==Action::Special && a.variant==1){
        if(a.prev.jump){o.mark=false;a.v.y=8;a.grounded=false;a.coyote=0;}
        else {a.p.x=o.p.x;a.v.x=0;}
      }
      bool burst=o.pressure==9 && o.age==46;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j]) && !(o.touched&(1<<j))){
        auto& b=s.fighters[j];auto g=b.p-o.p;
        float x=std::abs(g.x);float n=0;
        if(o.pressure==6 && o.age<12 && x<.74f && g.y>=-.35f && g.y<2.58f)n=g.y>1.23f?13:18;
        if(o.pressure==7 && o.age>=4 && std::abs(g.y)<1.5f && g.x*o.v.x>-.26f && g.x*o.v.x<std::min(2.84f,o.age*.18f))n=o.age<12?25:15;
        if(o.pressure==8 && x<.37f && std::abs(g.y)<1)n=3;
        if(o.pressure==9 && std::abs(g.y)<1.28f && x<(burst?1.51f:.66f))n=burst?(o.mark?18:12):(o.mark?2.2f:1.f)*(o.age<13?7.f:5.f);
        if(n){
          hit(s,o.owner,j,{n,6,9,46},g.x<0?-1:1,Action::Special);o.touched|=1<<j;
          if(o.pressure==8)o.life=0;
        }
      }
      if(burst){o.pressure=10;o.life=9;cue(s,"hit_heavy");}
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f43"){
      if(o.pressure==4)continue;
      auto& a=s.fighters[o.owner];
      if(o.pressure==1 && o.age>=25){
        auto d=a.p+glm::vec2(0,.86f)-o.p;
        if(glm::length(d)<.29f){o.life=0;continue;}
        if(o.age==25)o.touched=0;
        o.v=glm::normalize(d)*11.6f;
      }else o.v.y-=o.pressure==3?.27f:o.pressure==1?.17f:.096f;
      o.p+=o.v/60.f;
      if(o.pressure==3 && o.p.y<.2f){o.p.y=.2f;o.v={};}
      if(o.pressure==3 && o.age<42)continue;
      for(int j=0;j<int(s.fighters.size());++j)if(!(o.touched&(1<<j)) && enemy(a,s.fighters[j])){
        auto g=o.p-s.fighters[j].p;
        if(o.pressure==3){
          if(std::abs(g.x)<1.49f && std::abs(g.y)<1.38f)hit(s,o.owner,j,{7.f-1.6f*std::min(1.f,std::abs(g.x)/1.16f),6,7,62},g.x>0?-1:1,Action::Special);
        }else if(std::abs(g.x)<.57f && g.y>=-.07f && g.y<1.69f){
          if(o.pressure==1)o.impact={o.age>=25?3.f:o.age>10?5.f:o.mark?9.6f:8.f,4,6,41};
          hit(s,o.owner,j,o.impact,o.v.x>0?1:-1,Action::Special);
          o.touched|=1<<j;
          if(!o.pressure){o.life=0;break;}
        }
      }
      if(o.pressure==3){o.pressure=4;o.life=10;cue(s,"hit_heavy");}
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f40"){
      auto& a=s.fighters[o.owner];int color=int(o.pressure);
      if(color==4 && !o.overdrive && !o.mark){
        for(int j=0;j<int(s.fighters.size());++j){
          auto& b=s.fighters[j];
          if(s.profiles[b.profile].id=="f45" && enemy(a,b) && b.action==Action::Special && !b.variant && !b.power && !b.stored_light && b.frame>=8 && b.frame<22 && glm::length(o.p-b.p-glm::vec2(0,.73f))<1.4f){
            o.pulse_tick=-680-j;b.stored_light=1;b.power=2;cue(s,"cell_pick");break;
          }
        }
        if(o.pulse_tick<=-680)continue;
      }
      if(o.pulse_tick>=0){
        auto& b=s.fighters[o.pulse_tick];
        int elapsed=o.age-o.reflections;
        o.p=b.p+glm::vec2(o.v.x>0?-.46f:.46f,1.11f+.065f*std::sin(elapsed*.72f));
        if(active(b) && elapsed%10==0 && elapsed<=30)hit(s,o.owner,o.pulse_tick,{color==3?4.7f:2.f,0,0,0},1,Action::Special);
        if(!active(b) || elapsed>=30)o.pulse_tick=-1,o.mark=true;
      }else if(o.mark || o.age>45){
        auto diff=a.p+glm::vec2(0,.46f)-o.p;
        if(glm::length(diff)<.39f || o.life<=2){
          if(a.sprouts<3)a.buds[a.sprouts++]=color;
          o.life=0;
        }else o.p+=glm::normalize(diff)*.31f;
      }else{
        o.v.y-=.19f;o.p+=o.v/60.f;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j])){
          auto& b=s.fighters[j];auto g=o.p-b.p;
          if(std::abs(g.x)<.67f && g.y>-.18f && g.y<1.63f){
            constexpr float power[]={9.1f,6.5f,6.5f,5.2f,6.f};
            bool guard=b.shield;
            hit(s,o.owner,j,color==4?Impact{o.overdrive?10.4f:6.f,6,9,51}:Impact{power[color],0,0,0},o.v.x>0?1:-1,Action::Special);
            if(color==4 || guard)o.mark=true;else o.pulse_tick=j,o.reflections=o.age;
            break;
          }
        }
      }
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f38"){
      if(o.mark){
        o.v.y-=.27f;o.p+=o.v/60.f;
        for(int j=0;j<int(s.fighters.size());++j)if(enemy(s.fighters[o.owner],s.fighters[j])){
          auto& b=s.fighters[j];auto g=o.p-b.p;
          if(std::abs(g.x)<.79f && g.y>-.18f && g.y<1.45f && !o.touched){
            hit(s,o.owner,j,{4,5,7,-63},1,Action::Special);o.touched=1;
          }
        }
        if(o.p.y<=0){o.p.y=0;o.mark=false;}
      }else if(o.age>9)for(auto& b:s.fighters){
        auto g=b.p-o.p;
        if(active(b) && !b.grounded && b.v.y<0 && std::abs(g.x)<.52f && g.y>=-.04f && g.y<.4f){
          b.v.y=13.6f;b.coyote=0;cue(s,"jump");
        }
      }
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f31"){
      auto& a=s.fighters[o.owner];
      if(o.pressure==4)continue;
      if(!active(a)){o.life=0;continue;}
      if(o.pressure==1){
        if(a.action==Action::Special && a.variant==1 && !o.mark){
          o.v.y=a.prev.y*6.f;
          if(a.prev.x)o.v.x=a.prev.x*9.76f;
          if(a.prev.shield)o.mark=true;
        }else o.mark=true;
        if(o.mark)o.v={o.v.x*.82f,-6.f};
      }
      if(!o.pressure && !o.touched){
        float y=ground_at(s.arenas[s.arena],o.p.x)+.17f;
        o.v.y-=.4f;
        if(o.p.y>=y-.27f && o.p.y+o.v.y*dt<y){o.p.y=y;o.v={};}
      }
      o.p+=o.v*dt;
      bool flash=o.pressure==3?o.mark || o.life==1:!o.pressure && o.age==43;
      for(int j=0;j<int(s.fighters.size());++j)if(enemy(a,s.fighters[j])){
        auto& b=s.fighters[j];auto g=b.p+glm::vec2(0,.61f)-o.p;
        float r=glm::length(g);
        if(flash && r<1.65f)hit(s,o.owner,j,{o.pressure==3?17.f:r<.88f?10.75f:8.6f,7,10,59},g.x<0?-1:1,Action::Special);
        if(!flash && o.pressure!=3 && !o.touched && std::abs(g.x)<.4f && std::abs(g.y)<.79f){
          if(o.pressure==1){
            hit(s,o.owner,j,{o.mark || o.age<=9?7.f:14.f,6,8,47},o.v.x<0?-1:1,Action::Special);
            o.pressure=4;o.life=9;break;
          }
          hit(s,o.owner,j,o.impact,o.v.x<0?-1:1,Action::Special);o.touched=1;o.v={};
        }
      }
      if(flash){o.pressure=4;o.life=9;cue(s,"hit_heavy");}
      continue;
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f18"){
      if(!o.overdrive){
        o.impact.damage=o.age<18?5.88f:4.704f;
        float y=ground_at(s.arenas[s.arena],o.p.x)+.14f;
        o.v.y-=.4f;
        if(o.p.y>=y-.2f && o.v.y<0 && o.p.y+o.v.y*dt<=y){o.p.y=y;o.v.y=5.1f;}
      }else o.v.y=(o.pressure==1?1.f:-1.f)*1.14f*std::cos(.19f*o.age);
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f16")o.impact.damage=o.age>9?.8f:1.5f;
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f15"){
      float y=ground_at(s.arenas[s.arena],o.p.x)+.16f;
      o.v.y=std::max(-8.f,o.v.y-.48f);
      if(o.p.y>=y-.21f && o.p.y+o.v.y*dt<=y+.065f){o.v.y=0;o.p.y=y;}
      o.impact.damage=std::max(2.2f,3.5f-.05f*std::max(0,o.age-10));
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f13"){
      if(o.pressure<0){
        o.p.y=std::max(ground_at(s.arenas[s.arena],o.p.x)+.24f,o.p.y-.066f);
        for(auto& b:s.fighters)if(o.age>=68 && active(b) && !b.stun && b.percent>0 && glm::length(b.p-o.p)<.83f){
          b.percent=std::max(0.f,b.percent-20);o.life=0;cue(s,"cell_pick");break;
        }
        continue;
      }
      o.v.y-=12.f*dt;
      if(o.p.y<ground_at(s.arenas[s.arena],o.p.x)){o.life=0;continue;}
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f10"){
      auto& caster=s.fighters[o.owner];int type=int(o.pressure);
      auto control=glm::vec2(caster.prev.x,caster.prev.y);
      if(type==1 && !o.overdrive){
        if(caster.action!=Action::Special || caster.variant){o.life=0;continue;}
        if(caster.frame<14){
          o.p+=control*.073f;
          o.p.y=std::max(o.p.y,ground_at(s.arenas[s.arena],o.p.x)+.27f);
          continue;
        }
        o.overdrive=true;o.life=7;o.impact={11+16.f*caster.charge/48,7,10,59};
      }
      if(type==3){
        if(caster.action!=Action::Special || caster.variant!=2){o.life=0;continue;}
        if(glm::length(control)>.1f)o.v=glm::normalize(control)*7.8f;
        o.p+=o.v*dt;
        if(o.age>=7 && glm::length(o.p-caster.p-glm::vec2(0,.72f))<.54f){
          caster.option=1;caster.v=glm::normalize(o.v)*18.f;
          if(caster.v.x)caster.facing=caster.v.x>0?1:-1;
          caster.frame=17;caster.move.total=42;caster.recovered=true;caster.grounded=false;caster.coyote=0;
          caster.touched=0;o.life=0;cue(s,"launch");continue;
        }
      }else o.p+=o.v*dt;
      if(type==2 && o.overdrive){
        if(o.age%4 || o.age>20)continue;
        o.touched=0;
      }
      for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];if(!enemy(caster,b) || (o.touched&(1<<j)))continue;
        auto rel=b.p+glm::vec2(0,s.profiles[b.profile].height*.45f)-o.p;
        Impact data=o.impact;
        if(type==1 && glm::length(rel)>1.24f)continue;
        if(type==2){
          if(std::abs(rel.x)>(o.overdrive?.81f:.39f) || std::abs(rel.y)>.92f)continue;
          data=o.overdrive?(o.age==20?Impact{1,5,7,71}:Impact{1,0,0,0}):Impact{6,0,0,0};
        }
        if(type==3){
          bool head=glm::length(rel)<.51f;
          if(!head && (o.age<4 || glm::length(rel+glm::normalize(o.v)*.75f)>.48f))continue;
          data=head?Impact{11,6,9,57}:Impact{1,1,2,54};
          if(!head && o.pulse_tick==j)continue;
          if(!head)o.pulse_tick=j;
        }
        if(type==4){
          if(std::abs(rel.x)>.65f || std::abs(rel.y)>.76f)continue;
          data={8,6,11,56};
        }
        if(!hit(s,o.owner,j,data,o.v.x<0?-1:1,type==4?Action::Signature:Action::Neutral))continue;
        if(type!=3 || data.damage==11)o.touched|=uint8_t(1<<j);
        if(type==3 && data.damage==11){o.life=0;break;}
        if(type==2 && !o.overdrive){
          if(b.shield){o.life=0;break;}
          o.v={};o.p=b.p+glm::vec2(0,.71f);o.overdrive=true;o.age=0;o.life=23;break;
        }
      }
      continue;
    }
    if(o.kind==Object::Kind::LobEgg){
      if(o.pulse_tick>=0)continue;
      o.v.y-=19.2f*dt;
      for(auto& floor:floors)if(over(floor,o.p.x)){
        float y=floor_at(floor,o.p.x)+.19f;
        if(o.v.y<0 && o.p.y>=y && o.p.y+o.v.y*dt<y){o.life=8;o.pulse_tick=1;o.v={};o.radius=.94f;break;}
      }
    }
    if(o.kind==Object::Kind::SolarSeed){
      if(o.age<36){
        o.v.y-=18*dt;
        for(auto& floor:floors)if(over(floor,o.p.x)){
          float y=floor_at(floor,o.p.x)+.22f;
          if(o.p.y>=y-.02f && o.p.y+o.v.y*dt<y){o.p.y=y;o.v.y=0;}
        }
      }else if(o.age==36){o.v={};o.touched=0;o.radius=1.31f;o.impact={5,6,9,65};cue(s,"hit_heavy");}
    }
    if(o.kind==Object::Kind::SolarComet && !o.pressure){
      float best=20;
      for(auto& foe:s.fighters)if(enemy(s.fighters[o.owner],foe)){
        float dx=foe.p.x-o.p.x;
        if(dx*o.v.x>0 && std::abs(dx)<best){
          best=std::abs(dx);o.v.y=std::clamp((foe.p.y+.95f-o.p.y)*3.5f,-4.f,4.f);
        }
      }
    }
    const bool ground_wave=o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f74";
    if(ground_wave && o.pressure==1){
      float y=-1000.f;
      for(const auto& surface:floors)if(over(surface,o.p.x)){
        float top=floor_at(surface,o.p.x);
        if(std::abs(top+.38f-o.p.y)<.43f)y=std::max(top,y);
      }
      if(y< -900.f){o.life=0;continue;}
      o.p.y=y+.38f;
    }
    if(pack){
      if(o.pressure==3 && o.pulse_tick>=0){
        auto& held=s.fighters[o.pulse_tick];
        if(!active(held) || !held.carrying_egg){o.life=0;continue;}
        o.p=held.p+glm::vec2(held.facing*.434f,1.004f);
        continue;
      }
      if(o.pressure==4 && o.mark)continue;
      if(o.pressure==1)o.impact.damage=5.4f-1.6f*std::clamp((o.age-10)/36.f,0.f,1.f);
      if(o.pressure!=2){
        o.v.y-=17.f*dt;
        for(auto& surface:floors){
          if(!over(surface,o.p.x))continue;
          float y=floor_at(surface,o.p.x)+.18f;
          if(o.v.y<0 && o.p.y>=y-.02f && o.p.y+o.v.y*dt<=y){
            if(o.pressure==4){o.life=0;break;}
            ++o.reflections;o.p.y=y;
            o.v.y=std::max(1.55f,-o.v.y*(o.pressure==1?.67f:o.reflections%2?.82f:.58f));
            o.v.x*=o.pressure==1?.87f:.68f;
          }
        }
        if(!o.life)continue;
      }
    }
    const bool emberSpell=o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f72";
    if(emberSpell){
      if(o.pressure==1)o.impact.damage=o.age>18?6:9;
      if(o.pressure==2)o.impact=o.pulse_tick<0?Impact{9,0,0,0}:Impact{9,7,11,42};
      if(o.pressure==3)o.impact=o.pulse_tick<0?Impact{19,0,0,0}:o.pulse_tick>=16?Impact{3,9,14,45}:Impact{3,0,0,0};
      if(o.pulse_tick>=0){
        ++o.pulse_tick;
        if(o.pulse_tick%4)continue;
        o.touched=0;
        if(o.pulse_tick==16)o.impact={3,9,14,45};
      }
    }
    const bool flora=o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f70";
    if(flora && o.pressure==1){
      auto& host=s.fighters[o.owner];
      if(!o.pulse_tick){
        if(host.action==Action::Special && !host.variant && host.power && !host.slope){
          o.p=host.p+glm::vec2(.04f,2.18f+.45f*std::sin(.105f*o.age));o.v={};
          for(auto& b:s.fighters)if(enemy(host,b) && b.frame>=b.move.start && b.frame<b.move.start+b.move.active &&
            b.move.impact.damage>=10 && glm::length(b.p+glm::vec2(0,1)-o.p)<b.move.reach){
            host.power=0;o.life=0;break;
          }
          if(!o.life)continue;
        }else{o.pulse_tick=2;o.life=69;o.v={0,-2};}
      }
      if(o.pulse_tick){
        o.v.y-=17.f*dt;
        if(o.pulse_tick==1)o.impact.damage=o.age<14?18:13;
        if(o.p.y<ground_at(s.arenas[s.arena],o.p.x)){o.life=0;continue;}
      }
    }
    if(flora && o.pressure==2){
      o.p+=o.v*dt;
      if((o.age-1)%6)continue;
      float u=o.reflections/48.f;
      for(int j=0;j<int(s.fighters.size());++j){
        auto& b=s.fighters[j];if(!enemy(s.fighters[o.owner],b) || b.protection || b.shield)continue;
        auto dist=glm::length(b.p+glm::vec2(0,.8f)-o.p);
        if(dist>o.radius)continue;
        float n=(dist<o.radius*.61f?1.2f+1.5f*u:.6f+u)*o.pocket_multiplier;
        if(s.on("percent"))b.percent+=n;
        b.attacker=o.owner;b.damage_at=s.ticks;
        s.fighters[o.owner].dealt+=n;++s.fighters[o.owner].hits;
        if(o.age==1)cue(s,"hit_light");
      }
      continue;
    }
    const bool townShot=o.kind==Object::Kind::Wave && (s.profiles[o.source_profile].id=="f68" || s.profiles[o.source_profile].id=="f45");
    if(townShot){
      if(o.pressure==4){
        if(o.pulse_tick<0){
          for(auto& foe:s.fighters)if(o.age>=10 && enemy(s.fighters[o.owner],foe) && glm::length(foe.p-o.p)<.93f)o.pulse_tick=0;
          if(o.pulse_tick<0)continue;
        }
        int t=o.pulse_tick++;
        o.p.y+=.052f;
        if(t%4)continue;
        o.touched=0;o.impact=t==20?Impact{12,7,12,79}:Impact{t<8?1.6f:.9f,0,0,0};
        if(t==20)o.life=1;
      }else if(o.pressure==3){
        o.v.y-=16*dt;o.impact.damage=o.age<=6?10:6;
        if(o.p.y<ground_at(s.arenas[s.arena],o.p.x)){o.life=0;continue;}
      }else o.impact.damage=o.pressure==1?(o.age<6?7:o.age<13?4:2.5f):(o.age<6?9:o.age<13?5:3);
    }
    const bool royal=o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f67";
    if(royal){
      auto& caster=s.fighters[o.owner];
      if(o.pressure==0){
        if(o.age>=19 && o.age<36 && caster.action==Action::Special && !caster.variant && caster.levin && !caster.power && caster.caught<0){
          o.v.x=-caster.facing*12.5f;
          if(std::abs(o.p.x-caster.p.x)<1.06f){
            caster.power=2;o.p=caster.p+glm::vec2(.78f*caster.facing,1.1f);
            o.impact={17,9,11,41};o.v={14.f*caster.facing,1.1f};o.pressure=3;o.touched=0;
          }
        }
      }else if(o.pressure==1){
        if(o.age==21){o.v.x*=-1;o.touched=0;o.impact={7,5,8,44};}
        if(o.age>21 && o.pulse_tick<0 && glm::length(o.p-caster.p-glm::vec2(0,1.08f))<.65f){
          caster.ejected=false;o.life=0;continue;
        }
        if(o.age>=46 && o.pulse_tick<0){o.v={};o.pulse_tick=0;o.p.y=ground_at(s.arenas[s.arena],o.p.x)+.18f;}
        if(o.pulse_tick==0){
          for(int j=0;j<int(s.fighters.size());++j){
            auto& picker=s.fighters[j];
            if(!active(picker) || glm::length(picker.p-o.p)>.98f)continue;
            if(j==o.owner){caster.ejected=false;o.life=0;break;}
            if(picker.prev.grab){o.pulse_tick=j+1;break;}
          }
          continue;
        }
        if(o.pulse_tick>0){
          int j=o.pulse_tick-1;auto& picker=s.fighters[j];
          o.p=picker.p+glm::vec2(.54f*picker.facing,1.05f);
          if(picker.stun){o.pulse_tick=0;o.p.y=picker.p.y+.18f;continue;}
          if(!picker.prev.attack)continue;
          // Preserve the original seat during the stolen item's flight.
          o.pulse_tick=-2-o.owner;o.owner=j;o.pressure=2;o.impact={6,5,9,43};
          o.touched=0;o.v.x=10*picker.facing;o.life=48;
        }
      }
    }
    const bool relicShot=o.kind==Object::Kind::Wave && s.profiles[o.source_profile].relic();
    if(relicShot){
      if(o.pressure==0)o.v.y-=18*dt;
      if(o.pressure==1 && o.age>=24){
        if(o.age==24){o.touched=0;o.impact={5,5,8,54};}
        glm::vec2 path=s.fighters[o.owner].p+glm::vec2(0,.85f)-o.p;
        if(glm::length(path)<.28f){o.life=0;continue;}
        o.v=glm::normalize(path)*10.5f;
      }
      if(o.pressure==3){
        if(o.pulse_tick<0){
          o.v.y-=17*dt;
          for(const auto& floor:floors)if(over(floor,o.p.x) && o.p.y>=floor_at(floor,o.p.x) &&
              o.p.y+o.v.y*dt<=floor_at(floor,o.p.x)+.15f){
            o.p.y=floor_at(floor,o.p.x)+.42f;o.v={};o.pulse_tick=0;o.life=34;break;
          }
        }
        if(trap_attribute(o,s.profiles[o.source_profile])!=TrapAttribute::None){
          ++o.pulse_tick;if(o.pulse_tick%4 || o.pulse_tick>32)continue;
          o.touched=0;o.radius=.81f;o.impact=o.pulse_tick==32?Impact{1.3f,5,8,80}:Impact{1.3f,0,0,0};
        }
      }
    }
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f65"){
      o.v.y-=21*dt;
      if(o.age>28)o.impact.damage=3.5f+.9086542f*o.pressure;
      for(const auto& floor:floors)if(over(floor,o.p.x) && o.v.y<0){
        const float y=floor_at(floor,o.p.x)+.22f;
        if(o.p.y>=y && o.p.y+o.v.y*dt<=y){o.p.y=y;o.v.y=4.4f;break;}
      }
    }
    if(o.kind==Object::Kind::GrandWave || o.kind==Object::Kind::FlareWave){
      const bool grand=o.kind==Object::Kind::GrandWave;
      const bool limit=s.profiles[o.source_profile].id=="f61";
      const int finish=grand?36:limit?24:16;
      if(o.pulse_tick>=0){
        if(++o.pulse_tick>finish || o.pulse_tick%4)continue;
        o.touched=0;
      }
      o.impact=o.pulse_tick==finish?Impact{grand?10.f:9.3f,8,12,37}:Impact{grand?1.5f:1.1f,0,0,0};
      if(limit)o.impact=o.pulse_tick==finish?Impact{3*o.pressure,8,12,37}:Impact{(o.pulse_tick<0?6.f:2.f)*o.pressure,0,0,0};
    }else if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f61" && o.age>=18){
      o.impact.damage=6*o.pressure;
    }
    if(o.kind==Object::Kind::Guest){
      const int style=int(o.pressure);
      const float values[]={8,9,10,11,8.5f};
      const int delays[]={17,21,25,31,19};
      if(o.age==delays[style]){
        for(int j=0;j<int(s.fighters.size());++j){
          auto& b=s.fighters[j];auto gap=b.p-o.p;
          if(enemy(s.fighters[o.owner],b) && gap.x*o.reflections>-.25f &&
             gap.x*o.reflections<6.8f && std::abs(gap.y+.54f)<.86f)
            hit(s,o.owner,j,{values[style],6,9,34},o.reflections,Action::Special,false,o.p.y-.1f);
        }
      }
      continue;
    }
    if(o.kind==Object::Kind::TrickCan){
      if(o.age>=187 && o.pulse_tick<0)o.pulse_tick=0;
      if(o.pulse_tick<0)for(int j=0;j<int(s.fighters.size());++j){
        const auto& hitter=s.fighters[j];
        if(!active(hitter) || hitter.frame<hitter.move.start || hitter.frame>=hitter.move.start+hitter.move.active)continue;
        if(hitter.action!=Action::Jab && hitter.action!=Action::Tilt && hitter.action!=Action::Heavy &&
           hitter.action!=Action::Dash && hitter.action!=Action::Air)continue;
        int dir=hitter.action==Action::Air && hitter.variant==2?-hitter.facing:hitter.facing;
        float along=(o.p.x-hitter.p.x)*dir;
        if(along<-.08f || along>hitter.move.reach+.16f || std::abs(o.p.y-hitter.p.y-.66f)>.89f)continue;
        if(o.reflections>o.age)continue;
        o.reflections=o.age+hitter.move.active+1;
        o.owner=j;o.touched=0;o.pressure=std::min(5.f,o.pressure+1);
        o.v={dir*(6.4f+.21f*hitter.move.impact.damage),2.1f};cue(s,"hit_light");break;
      }
      if(o.pulse_tick>=0){
        if(++o.pulse_tick!=7)continue;
        o.touched=0;o.radius=1.28f;o.impact={10,7,10,53};o.life=9;
      }else{
        o.impact={1.8f+std::min(2.6f,.52f*o.pressure),0,0,0};
        o.v.y-=11.f*dt;
        for(const auto& floor:floors)if(over(floor,o.p.x)){
          float y=floor_at(floor,o.p.x)+.19f;
          if(o.v.y<=0 && o.p.y>=y-.01f && o.p.y+o.v.y*dt<=y){
            o.p.y=y;o.v.y=std::abs(o.v.y)*.57f;o.v.x*=.63f;break;
          }
        }
      }
    }
    if(o.kind==Object::Kind::Clay && o.pulse_tick>=0){
      int tick=++o.pulse_tick;
      if(tick>17 || (tick-1)%4)continue;
      o.touched=0;o.radius=.93f;
      o.impact=tick==17?Impact{3,7,10,44}:Impact{tick==1?1.8f:2.5f,0,0,0};
    }
    if(o.kind==Object::Kind::ClownOrb)o.impact.damage=(10+10*o.pressure)*(o.age<=19?1.f:.7f);
    if(o.kind==Object::Kind::Walker || o.kind==Object::Kind::Buggy) {
      const bool car=o.kind==Object::Kind::Buggy;
      if(o.pulse_tick>=0) {
        if(++o.pulse_tick<8)continue;
        if(o.pulse_tick==8){o.touched=0;o.radius=car?1.39f:1.08f;o.impact={car?13.f:7.f,7,10,51};o.life=7;}
      } else {
        o.v.y-=18.f*dt;
        for(const auto& floor:floors) {
          if(!over(floor,o.p.x))continue;
          float y=floor_at(floor,o.p.x)+.24f;
          if(o.v.y<=0 && o.p.y>=y-.005f && o.p.y+o.v.y*dt<=y+.005f){
            o.p.y=y;o.v.y=0;
            if(car){o.pulse_tick=0;o.v.x=0;}
            else if(!over(floor,o.p.x+o.v.x*.05f))o.v.x=-o.v.x;
            break;
          }
        }
        if(!car && o.age>=210) {o.pulse_tick=0;o.v={};}
      }
    }
    if(o.kind==Object::Kind::Ruin) {
      if(o.pulse_tick>=0){
        const auto& holder=s.fighters[o.pulse_tick];
        if(!active(holder) || holder.stun){o.pulse_tick=-1;o.v={};}
        else o.p=holder.p+glm::vec2(.52f*holder.facing,.81f);
        continue;
      }
      if(o.pulse_tick==-1) {
        o.v.y-=18*dt;
        for(const auto& floor:floors) if(over(floor,o.p.x) && o.v.y<0 && o.p.y>=floor_at(floor,o.p.x)+.08f &&
              o.p.y+o.v.y*dt<=floor_at(floor,o.p.x)+.08f) {
          o.v={};o.p.y=floor_at(floor,o.p.x)+.08f;break;
        }
        o.p+=o.v*dt;continue;
      }
    }
    if(o.kind==Object::Kind::Kindle && o.pulse_tick<0 && o.age>14) {
      o.v={};o.pulse_tick=0;o.radius=.86f;o.life=25;
    }
    if((o.kind==Object::Kind::Volt || o.kind==Object::Kind::Kindle) && o.pulse_tick>=0) {
      int t=++o.pulse_tick;
      if(t%3)continue;
      o.touched=0;
      if(o.kind==Object::Kind::Kindle)o.impact=t==24?Impact{4,7,11,72}:Impact{1.2f,0,0,0};
      else if(o.pressure==2)o.impact=t==15?Impact{8,7,10,45}:Impact{2.4f,0,0,0};
      else o.impact=t==18?Impact{2.6f,9,14,37}:Impact{2.6f,0,0,0};
    } else
    if(o.kind==Object::Kind::Pad) {
      for(auto& guest:s.fighters) {
        if(!active(guest) || guest.v.y>0 || o.age<12 || std::abs(guest.p.x-o.p.x)>.76f ||
           guest.p.y>o.p.y+.19f || guest.p.y<o.p.y-.26f)continue;
        if(o.pressure>=3){o.life=0;break;}
        ++o.pressure;guest.v.y=9+1.8f*o.pressure;guest.grounded=false;guest.coyote=0;
        if(&guest==&s.fighters[o.owner]){
          const auto& pr=s.profiles[guest.profile];
          begin(guest,Action::Special,pr.specials[2],2);guest.slope=int(o.pressure);
          guest.recovered=true;
          // Skip item creation on the automatic rebound.
          guest.frame=guest.move.start;
        }
        cue(s,"jump");break;
      }
      continue;
    }
    if(o.kind==Object::Kind::Hydrant) {
      if(o.pulse_tick>=0) {
        ++o.pulse_tick;
        if(o.pulse_tick==45 || o.pulse_tick==103)
          for(auto& other:s.fighters) if(active(other) && std::abs(other.p.x-o.p.x)<3.1f && std::abs(other.p.y-o.p.y)<1.1f)
            other.launch.x+=(other.p.x<o.p.x?-1:1)*4.8f;
        for(int k=0;k<int(s.fighters.size());++k) {
          auto& a=s.fighters[k];
          if(!active(a) || (a.action!=Action::Heavy && a.action!=Action::Tilt && a.action!=Action::Dash) ||
             a.frame!=a.move.start || glm::length(a.p-o.p)>a.move.reach+.45f)continue;
          o.owner=k;o.v={10.f*a.facing,3.1f};o.touched=0;o.impact={13,7,10,35};o.pulse_tick=-2;o.life=56;break;
        }
        if(o.pulse_tick>=0)continue;
      } else if(o.pulse_tick==-1) {
        o.v.y-=19*dt;
        for(const auto& floor:floors) if(over(floor,o.p.x) && o.p.y>=floor_at(floor,o.p.x)+.27f && o.p.y+o.v.y*dt<=floor_at(floor,o.p.x)+.27f) {
          o.p.y=floor_at(floor,o.p.x)+.27f;o.v={};o.pulse_tick=0;break;
        }
      } else o.v.y-=10*dt;
    }
    if(o.kind==Object::Kind::Fruit) {
      int item=int(o.pressure);
      if(item==0 || item==1 || item==3 || item==6) {
        o.v.y-=12*dt;
        for(const auto& floor:floors) {
          float y=floor_at(floor,o.p.x)+.23f;
          if(over(floor,o.p.x) && o.v.y<0 && o.p.y>=y && o.p.y+o.v.y*dt<=y) {
            o.v.y=item==0?3.1f:item==1?2.46f:item==3?4.15f:1.7f;
            break;
          }
        }
      } else if(item==5)o.v.y=3.f*std::cos(o.age*.21f);
    }
    if(o.kind==Object::Kind::Corona) {
      if((o.age-1)%3)continue;
      o.touched=0;
      if(o.age==19)o.impact={5.5f,8,10,72};
    }
    if(o.kind==Object::Kind::Spark) o.impact.damage=o.age<=5?8:6;
    if(o.kind==Object::Kind::Comet && !o.pressure) {
      for(const auto& target:s.fighters) if(active(target) && target.team!=s.fighters[o.owner].team) {
        o.v.y=std::clamp((target.p.y+.75f-o.p.y)*4.f,-5.f,5.f);break;
      }
    }
    if((o.kind==Object::Kind::Pillar || o.kind==Object::Kind::Petal || o.kind==Object::Kind::Drop) && o.pulse_tick>=0) {
      int t=++o.pulse_tick;
      bool dropped=o.kind==Object::Kind::Drop;
      if(t%(dropped?9:3)) continue;
      o.touched=0;
      o.impact=dropped?Impact{9,7,9,50}:t==15?Impact{o.kind==Object::Kind::Pillar?2.7f:6.5f,7,10,72}:
        Impact{o.kind==Object::Kind::Pillar?2.2f:1.3f,0,0,0};
    }
    if(o.kind==Object::Kind::Gale) o.impact.damage=o.age<=12?13:o.age<=25?11:10;
    if(o.kind==Object::Kind::LightDisc) o.impact.damage=o.age<=7?2.f:o.age<=15?3.5f:o.age<=23?5.f:6.5f;
    if(o.kind==Object::Kind::EdgeWave) o.impact.damage=o.age<=7?1.8f:o.age<=18?2.4f:3.f;
    if(o.kind==Object::Kind::Chakram) {
      if(o.age%4==0 && !o.pressure) o.touched=0;
      o.impact=o.pressure?Impact{8,5,8,43}:Impact{1.1f,0,0,0};
    }
    if (o.kind==Object::Kind::ShotPut) {
      o.v.y-=25.f*dt;
      for(const auto& floor:floors) if(o.v.y<0 && over(floor,o.p.x) &&
         o.p.y>=floor_at(floor,o.p.x)+.12f && o.p.y+o.v.y*dt<=floor_at(floor,o.p.x)+.12f) {
        if (++o.reflections>2) o.life=0;
        else {o.v.y=5.4f-o.reflections*.9f;o.v.x*=.83f;o.impact.damage=o.reflections==1?11.25f:8.4f;}
        break;
      }
      if (!o.life) continue;
    }
    if (o.kind==Object::Kind::WaterStar && o.pressure>=1 && o.touched && !o.overdrive) {
      o.overdrive=true;o.age=0;o.v.x*=.05f;o.life=17;
    }
    if (o.kind==Object::Kind::WaterStar && o.pressure>=1) {
      if (o.overdrive && o.age%3) continue;
      if (o.overdrive) o.touched=0;
      o.impact=o.overdrive && o.age>=12?Impact{9,7,10,46}:Impact{1,0,0,0};
    }
    if (o.kind==Object::Kind::ReturningArc) {
      if (o.age>=23) {
        auto delta=s.fighters[o.owner].p+glm::vec2(0,.86f)-o.p;
        if (glm::length(delta)<.31f) {o.life=0;continue;}
        o.v=glm::normalize(delta)*10.8f;
        if (o.age==23) o.touched=0;
        o.impact={2,2,4,41};
      } else {
        o.v.y-=.16f;
        if (o.age>6) o.impact.damage=7;
      }
    }
    if (o.kind==Object::Kind::Bomb) {
      o.v.y-=.28f;
      bool pop=o.age>=30;
      for (auto& b:s.fighters)
        if (active(b) && b.team!=s.fighters[o.owner].team &&
            glm::length(b.p+glm::vec2(0,.72f)-o.p)<.46f) pop=true;
      for (const auto& floor:floors)
        if (over(floor,o.p.x) && o.v.y<0 && o.p.y>=floor_at(floor,o.p.x) &&
            o.p.y+o.v.y*dt<=floor_at(floor,o.p.x)+.16f) pop=true;
      if (pop) {o.kind=Object::Kind::Bloom;o.v={};o.life=10;o.age=0;o.radius=.93f;}
    }
    if(from_kit(s,o,"f03")){
      if(o.prop&&o.owner>=0){
        auto& owner=s.fighters[o.owner];
        if(o.prop==1&&o.wait){--o.wait;--o.age;continue;}
        if(o.prop==1||o.prop==6){
          o.v.y-=(13.f-8*o.pressure)*dt;
          for(const auto& fl:floors)if(over(fl,o.p.x)&&o.p.y>=floor_at(fl,o.p.x)&&o.p.y+o.v.y*dt<=floor_at(fl,o.p.x)+.09f&&o.v.y<0){
            o.p.y=floor_at(fl,o.p.x)+.09f;o.prop=5;o.age=0;o.v={};o.life=181;break;
          }
        }
        if(o.prop==5){
          if(o.age>=3)for(auto& f:s.fighters)if(s.profiles[f.profile].id=="f03"&&!f.f03.extra&&glm::length(f.p-o.p)<.78f&&f.prev.grab){f.f03.extra=true;o.life=0;break;}
          continue;
        }
        if(o.prop==2){
          if(o.age>=10&&o.age<38)o.impact.damage=6*o.pressure;
          if(o.age==38)o.touched=0;
          if(o.age>=38){
            glm::vec2 gap=owner.p+glm::vec2(0,1)-o.p;
            if(glm::length(gap)<.38f){
              if(owner.action==Action::Neutral){owner.f03.arcCatch=9;owner.stun=9;}
              o.life=0;continue;
            }
            o.v=glm::normalize(gap)*10.2f;o.impact={3,3,4,70};
          }else if(o.age>=30)o.v*=.86f;
        }
        if(o.prop==3){
          if(!active(owner)){o.life=0;owner.f03.carry=false;continue;}
          if(o.wait!=3)for(auto& flame:s.objects)if(flame.kind==Object::Kind::Ember&&flame.life>0&&glm::length(flame.p-o.p)<.56f){o.life=3;flame.life=0;break;}
          if(o.life<=3&&o.wait!=3){o.wait=3;owner.f03.carry=false;o.touched=0;o.owner=o.target;}
          if(o.wait==1){
            o.p=owner.p+glm::vec2(.44f*owner.facing,1.25f);
            if(owner.stun){o.wait=2;owner.f03.carry=false;}else continue;
          }
          if(o.wait==3){
            o.v={};o.radius=1.9f;o.impact={7,8,10,72};
            auto& caster=s.fighters[o.target];
            if(o.life==3&&glm::length(caster.p+glm::vec2(0,.7f)-o.p)<1.91f){
              if(hit(s,-1,o.target,o.impact,o.p.x>caster.p.x?-1:1,Action::Neutral)&&!caster.shield){
                caster.helpless=caster.recovered=false;caster.launch.y=std::max(caster.launch.y,9.3f);
              }
            }
          }else{
            o.v.y-=19*dt;
            for(auto& fl:floors)if(over(fl,o.p.x)&&o.p.y>=floor_at(fl,o.p.x)&&o.p.y+o.v.y*dt<=floor_at(fl,o.p.x)+.17f&&o.v.y<0){
              o.p.y=floor_at(fl,o.p.x)+.17f;o.v.y=std::abs(o.v.y)<1?0:-.43f*o.v.y;o.v.x*=.6f;
            }
            if(glm::length(o.v)<1.2f){
              if(glm::length(owner.p-o.p)<.94f&&owner.prev.grab){o.wait=1;owner.f03.carry=true;}
              continue;
            }
          }
        }
      }
    }
    if(from_kit(s,o,"f04e")){
      if(o.prop==2&&o.age<=75){
        float dist=30;
        for(auto& b:s.fighters)if(enemy(s.fighters[o.owner],b)){
          auto dx=b.p.x-o.p.x;
          if(dx*o.v.x<=0||std::abs(dx)>=dist)continue;
          dist=std::abs(dx);o.v.y=approach(o.v.y,std::clamp((b.p.y+.88f-o.p.y)*6,-5.f,5.f),.37f);
        }
      }
      if(o.prop==3&&o.age==29)o.v.x=sign(o.v.x)*19.f;
      if(o.prop==4){
        if(o.age<73){o.v.y-=20*dt;for(auto& fl:floors)if(over(fl,o.p.x)&&o.p.y>=floor_at(fl,o.p.x)&&o.p.y+o.v.y*dt<floor_at(fl,o.p.x)+.21f){o.p.y=floor_at(fl,o.p.x)+.21f;o.v.y=0;}}
        if(o.age==73){
          o.touched=0;o.radius=1.32f;o.v={};o.impact={5,6,7,72};auto& a=s.fighters[o.owner];
          if(glm::length(a.p-o.p)<1.36f&&!a.stun){a.grounded=false;a.v.y=8.2f;}
        }
        if(o.age<23){o.p+=o.v*dt;continue;}
      }
    }
    if(from_kit(s,o,"f79")||from_kit(s,o,"f80")){
      if(o.prop==1){
        auto& owner=s.fighters[o.target];
        if(!active(owner)||!owner.f79.away){owner.f79.away=false;o.life=0;continue;}
        if(o.age>=86){
          auto delta=owner.p+glm::vec2(0,.96f)-o.p;
          if(glm::length(delta)<.45f||o.age>168){owner.f79.away=false;owner.f79.returning=owner.action==Action::Neutral&&!owner.shield?14:0;o.life=0;continue;}
          o.v=glm::normalize(delta)*16.f;o.p+=o.v*dt;continue;
        }
        if(o.age>22)o.v={};
        bool final=o.age==59;
        if(o.age>59||(!final&&(o.age-1)%5)){o.p+=o.v*dt;continue;}
        o.touched=0;o.impact=final?Impact{10,8,10,51}:Impact{o.age<22?1.5f:o.age==26?(o.wait?10.3f:8.3f):.8f,0,0,0};
      }
      if(o.prop==4&&o.age>=7)o.impact.damage=o.age<9?5.f:4.f;
      if(o.prop==5){o.v={};o.touched=0;o.radius=.99f;o.impact={o.age<10?4.5f:3.f,6,8,41};}
    }
    if(from_kit(s,o,"f82")){
      if(o.prop==1&&!o.reflections)o.impact.damage=o.age<=10?5.6f:o.age<=20?5.2f:4.8f;
    }
    o.p += o.v * dt;
    if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f08"){
      float y=-1000.f;
      for(const auto& floor:floors)if(over(floor,o.p.x)){
        float h=floor_at(floor,o.p.x)+.23f;
        if(h<=o.p.y+.16f && h>=o.p.y-.16f)y=std::max(y,h);
      }
      if(y>-999){o.p.y=y;o.v.y=0;o.pressure=0;}
      else o.v.y=std::max(-8.f,o.v.y-.55f);
      o.impact.damage=o.pressure?4.8f:o.age<16?6:o.age<34?5:4;
    }
    if (o.kind==Object::Kind::Bomb) continue;
    if (o.kind==Object::Kind::Bloom && s.profiles[o.source_profile].id!="f64") {
      if (o.age%3) continue;
      o.touched=0;
      const float damage=2.f+.4f*o.pressure;
      o.impact=o.age==9?Impact{damage,6,9,61}:Impact{damage,0,0,0};
    }
    const bool skip_f09=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f09";
    if(skip_f09&&o.prop==1&&o.age>=30)o.impact.damage=5;
    if(skip_f09&&o.prop==2){if(o.age>=14)o.v.x*=.86f;if(o.age>=16)o.v.y-=15*dt;}
    if(o.source_profile>=0&&s.profiles[o.source_profile].id=="f13e"&&o.prop&&o.prop!=8){
      if(o.prop==9)continue;
      if(o.prop==7){
        o.p.y=std::max(ground_at(s.arenas[s.arena],o.p.x)+.29f,o.p.y-.065f);
        for(auto& b:s.fighters)if(o.age>78&&active(b)&&!b.stun&&b.percent>0&&glm::length(b.p-o.p)<.87f){b.percent=std::max(0.f,b.percent-20);o.life=0;break;}
        continue;
      }
      o.v.y-=15*dt;
      for(int j=0;j<int(s.fighters.size());j++){
        auto& b=s.fighters[j];if(!active(b)||j==o.owner&&o.age<12)continue;
        if(glm::length(o.p-b.p-glm::vec2(0,.93f))>.85f)continue;
        if(o.age>=8&&!b.f13e.root&&b.action==Action::Grab){b.f13e.root=o.prop;o.life=0;clear_move(b);break;}
        if(o.wait||j==o.owner)continue;
        float base[]={0,5,10,16,24,20,3};float d=base[o.prop]+(o.mark?std::min(6.f,o.age*.25f):std::max(0.f,7.5f-o.age*.18f));
        if(o.prop==6&&b.shield)b.shield_hp=0;
        if(hit(s,o.owner,j,{d,6,8,45},o.target,Action::Special)){
          if(o.prop==5){
            for(int k=0;k<int(s.fighters.size());k++)if(k!=j&&glm::length(s.fighters[k].p+glm::vec2(0,.9f)-o.p)<1.29f)hit(s,o.owner,k,{12,6,7,64},o.target,Action::Special);
            o.prop=9;o.life=9;o.v={};break;
          }
          o.wait=1;o.v={-o.target*3.4f,6.2f};break;
        }
      }
      if(o.p.y<ground_at(s.arenas[s.arena],o.p.x)+.1f&&o.v.y<0){
        if(o.slow++)o.life=0;else{o.v.y=3.45f;o.v.x*=.62f;}
      }
      continue;
    }
    if(o.source_profile>=0&&s.profiles[o.source_profile].id=="f17"&&o.prop){
      if(o.prop==1){
        if(!o.wait&&o.age>=56)o.wait=1;
        if(!o.wait){o.p+=glm::vec2(.096f*o.target,.064f*o.pressure);continue;}
        if(++o.wait<16)continue;if(o.wait>21){o.life=0;continue;}
      }else{
        if(o.mark)continue;
        auto& caster=s.fighters[o.owner];
        if(!o.wait&&o.age<66&&caster.stun){o.mark=true;o.life=120;continue;}
        bool shield=o.age>=45&&(!o.wait||o.pressure>=4);
        for(auto& z:s.objects){
          if(z.owner==o.owner||z.life<=0||z.prop||glm::length(z.p-o.p-glm::vec2(0,.92f))>.76f)continue;
          bool covered=shield&&(z.p.x-o.p.x)*o.target>0;
          if(!covered)o.slow+=int(10*z.impact.damage);
          z.life=0;
        }
        for(auto& u:s.fighters){
          if(!enemy(caster,u))continue;
          float dx=u.p.x-o.p.x;
          if(std::abs(u.p.y-o.p.y)>1.54f)continue;
          if(!o.wait&&std::abs(dx)<.56f)u.p.x=o.p.x+(dx<0?-.56f:.56f);
          if(u.action!=Action::Neutral&&u.action!=Action::Grab&&u.action!=Action::Throw&&u.frame==u.move.start&&u.move.active&&std::abs(dx)<u.move.reach+.33f&&dx*u.facing<=0&&!(shield&&dx*o.target>0))o.slow+=int(u.move.impact.damage*10);
        }
        if(o.slow>=130){o.mark=true;o.life=120;continue;}
        if(!o.wait&&o.age>=121)o.wait=1;
        if(!o.wait)continue;
        if(o.wait==1)o.pressure=o.age<20?1:o.age<28?2:o.age<38?3:o.age<50?4:5;
        ++o.wait;int delay[]={0,11,12,10,8,9};int n=int(o.pressure);
        if(o.wait>delay[n]+9){o.life=0;continue;}
        o.p.x+=o.target*(n*.032f+(o.wait<=delay[n]?1.64f/(delay[n]-1):0));
        if(o.wait<delay[n])continue;
      }
      for(int j=0;j<int(s.fighters.size());j++){
        auto& b=s.fighters[j];if(!enemy(s.fighters[o.owner],b)||(o.touched&(1<<j)))continue;
        auto g=b.p-o.p;float damage=0;
        if(o.prop==1){
          float distance=glm::length(g+glm::vec2(0,.9f));if(distance>1.62f)continue;
          damage=(7+7*std::clamp((o.age-o.wait-28)/26.f,0.f,1.f))*(distance<.86f?1.f:.5f);
        }else{
          float x=g.x*o.target;if(x<-.8f||x>1.12f+o.pressure*.2f||std::abs(g.y)>1.52f)continue;
          float d[]={0,5.9f,8.2f,x>1?11.8f:10.5f,x>1?15.4f:14.1f,17.7f};damage=d[int(o.pressure)];
        }
        if(hit(s,o.owner,j,{damage,6,8,55},o.target,Action::Special))o.touched|=1<<j;
      }
      continue;
    }
    if(o.kind==Object::Kind::Pulse&&o.source_profile>=0&&s.profiles[o.source_profile].id=="f19"){
      if(o.prop==2){o.impact.damage=10;o.v.y=-6.5f;}
      else if(o.prop==3){o.impact.damage=o.age<=30?7:o.age<=60?6:5;o.v={0,-6.4f};}
      else if(o.prop==4){o.impact.damage=o.age<=30?7:o.age<=60?6:5;o.v.y=0;}
      else {o.impact.damage=o.age<=30?7:o.age<=60?6:5;o.v.y-=17.f*dt;}
      if(o.prop==4){
        bool under=false;
        for(auto& floor:floors)if(over(floor,o.p.x)&&std::abs(o.p.y-floor_at(floor,o.p.x)+.43f)<.24f){under=true;o.p.y=floor_at(floor,o.p.x)-.43f;o.target=int(100*(o.p.y+.6f));break;}
        if(!under&&std::abs(o.v.x)>0&&o.wait*o.v.x<0){o.prop=5;o.v={0,6.4f};}
      }else if(o.prop==5&&o.p.y>=o.target*.01f){o.prop=1;o.v={6.35f*o.wait,3.35f};}
      for(const auto& floor:floors){
        if(o.prop==1&&over(floor,before.x)&&!over(floor,o.p.x)&&std::abs(before.y-floor_at(floor,before.x))<.82f){
          o.wait=o.v.x<0?-1:1;o.prop=3;o.p.x=(o.wait<0?floor.left:floor.right)+.07f*o.wait;
          o.target=int(100*(floor_at(floor,before.x)-.43f));o.v={0,-6.4f};break;
        }
        if(o.prop==3&&o.p.y<=o.target*.01f){o.prop=4;o.v={-6.35f*o.wait,0};o.p.x-=.1f*o.wait;break;}
        if(o.prop>=3||!over(floor,o.p.x)||o.v.y>0)continue;float top=floor_at(floor,o.p.x)+.17f;
        if(before.y>=top-.04f&&o.p.y<=top){
          if(o.prop==2){o.age=0;o.life=85;o.prop=1;o.impact.damage=7;}
          o.p.y=top;o.v.y=3.35f;
        }
      }
    }
    const bool skip_f21=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f21";
    if (skip_f21) {
      // The crest rises then fans outward as it falls.
      if (o.age==7) {o.v.x*=1.41f; o.v.y=1.45f;}
      if (o.age==16) {o.v.y=-.9f; o.v.x*=.82f; o.radius*=1.41f;}
    }
    if(o.kind==Object::Kind::Pulse&&o.source_profile>=0&&s.profiles[o.source_profile].id=="f24"&&!o.prop)
      o.v.y=.82f*std::sin(o.age*.32f);
    const bool skip_f25=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f25";
    if (skip_f25) {
      // The ember runs low then blooms upward.
      if (o.age==7) {o.v.x*=1.52f; o.v.y=.25f; o.radius*=.75f;}
      if (o.age==16) {o.v.y=1.8f; o.v.x*=.32f; o.radius*=2.4f;}
    }
    if(from_kit(s,o,"f26")){
      if(o.prop==1||o.prop==2||o.prop==7){
        o.v.y-=16.f*dt;
        bool floorHit=false;
        for(auto& surface:floors)if(over(surface,o.p.x)&&o.v.y<=0&&o.p.y<=floor_at(surface,o.p.x)+.1f&&before.y>=floor_at(surface,o.p.x)-.03f){
          o.p.y=floor_at(surface,o.p.x)+.1f;floorHit=true;break;
        }
        if(o.prop==7){
          if(floorHit)o.v={};
          for(auto& eater:s.fighters)if(o.age>22&&active(eater)&&eater.percent>0&&glm::distance(eater.p,o.p)<.6f){eater.percent=std::max(0.f,eater.percent-4);o.life=0;break;}
          continue;
        }
        if(o.prop==1&&floorHit){o.life=0;continue;}
        if(o.prop==2){
          for(auto& b:s.fighters)if(enemy(s.fighters[o.owner],b)&&b.move.impact.damage>0&&b.frame>=b.move.start&&b.frame<b.move.start+b.move.active&&b.action!=Action::Neutral&&glm::distance(b.p+glm::vec2(0,.8f),o.p)<1.5f)o.life=0;
          if(!o.life||(!floorHit&&o.age<31))continue;
          o.prop=4;o.radius=1.16f;o.life=5;o.v={};o.overdrive=true;
        }
      }
      if(o.prop==3){
        if(o.age>29){o.impact={3,6,9,84};}
        else if(o.age==29){o.impact={3,6,9,84};o.touched=0;}
        else if((o.age-1)%6)continue;else o.touched=0;
      }
    }
    if(from_kit(s,o,"f28")){
      if(o.prop==1&&o.owner>=0&&!o.reflections){
        auto k=s.fighters[o.owner].prev;
        if(k.x||k.y){
          float heading=std::atan2(o.v.y,o.v.x),goal=std::atan2(float(k.y),float(k.x));
          float delta=std::remainder(goal-heading,6.2831853f);
          heading+=std::clamp(delta,-.095f,.095f);
          o.v=glm::length(o.v)*glm::vec2(std::cos(heading),std::sin(heading));
        }
      }
    }
    if(from_kit(s,o,"f28e")){
      if(o.prop==1&&o.owner>=0&&!o.reflections){
        auto k=s.fighters[o.owner].prev;
        if(std::abs(o.v.x)>std::abs(o.v.y))o.v.y=std::clamp(o.v.y+k.y*.24f,-3.4f,3.4f);
        else o.v.x=std::clamp(o.v.x+k.x*.24f,-3.4f,3.4f);
      }
    }
    const bool skip_f30=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f30";
    if (skip_f30) {
      // The puff dips and expands as it speeds up.
      if (o.age==7) {o.v.x*=1.57f; o.v.y=-1.1f;}
      if (o.age==16) {o.v.y=0.f; o.v.x*=1.21f; o.radius*=1.54f;}
    }
    const bool skip_f32=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f32";
    if (skip_f32) {
      // The pulse drops then surges up.
      if (o.age==7) {o.v.x*=1.53f; o.v.y=-1.3f;}
      if (o.age==16) {o.v.y=4.2f; o.v.x*=.41f; o.radius*=1.8f;}
    }
    const bool skip_f34=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f34";
    if(skip_f34){
      if(o.prop==1&&o.age>8&&o.impact.damage<3)o.impact.damage=1.2f;
      if(o.prop==2){o.impact.damage=o.age<=11?8:o.age<=30?6:4;o.v.y-=.056f;}
    }
    if(from_kit(s,o,"f36")){
      if(o.prop){
        if(o.target>=0){
          auto& h=s.fighters[o.target];
          o.p=h.p+glm::vec2(.5f*h.facing,.88f);
          if(!active(h)||h.stun){o.target=-1;o.v={0,2};}else{++o.life;continue;}
        }
        if(o.prop==4)continue;
        if(o.prop==3)o.impact.damage=3.75f+.58f*std::clamp(glm::length(o.v)/10.f,0.f,1.f);
        o.v.y-=(o.prop==1?14.f:18.f)*dt;
        bool resting=false;
        for(auto& floor:floors)if(over(floor,o.p.x)&&o.v.y<=0){
          float y=floor_at(floor,o.p.x)+.14f;
          if(before.y<y-.02f||o.p.y>y)continue;
          o.p.y=y;
          if(o.prop==3){o.prop=4;o.v={};o.life=9;
            for(int j=0;j<int(s.fighters.size());j++)if(glm::distance(s.fighters[j].p,o.p)<1.4f)
              hit(s,o.owner,j,{18,9,12,60},1,Action::Special);
            break;}
          if(o.prop==1){if(++o.wait>1)o.life=0;else o.v.y=3.8f;}
          else {o.v={};resting=true;}
          break;
        }
        if(o.life<=0||o.prop==4)continue;
        if(o.prop==2){
          if(o.reflections>=2&&resting){o.life=0;continue;}
          for(int j=0;j<int(s.fighters.size());j++){
            auto& h=s.fighters[j];if(j==o.owner||!active(h)||h.stand||h.f36.slip||h.held_by>=0)continue;
            if(std::abs(h.p.x-o.p.x)>.47f||std::abs(h.p.y+.66f-o.p.y)>.81f||(!resting&&o.age<7&&!o.reflections))continue;
            if(hit(s,o.owner,j,o.impact,o.v.x<0?-1:1,Action::Special)){
              if(!h.shield&&!h.parry_pose){
                if(h.grounded){h.stun=h.f36.slip=32;h.launch=h.v={};}
                else{h.stun=11;h.launch={float(o.v.x<0?-2:2),3.6f};}
                if(++o.wait>=2)o.life=0;}
              o.p.y+=.32f;o.v={-h.facing*1.6f,6.6f};o.age=0;break;
            }
          }
          continue;
        }
      }
    }
    if(from_kit(s,o,"f37")){
      if(o.prop==3&&o.owner>=0){
        auto& u=s.fighters[o.owner];
        if(u.action!=Action::Special||u.variant!=2||u.stun){o.life=0;continue;}
        auto k=u.prev;glm::vec2 steer(k.x,k.y);
        if(k.x||k.y){
          float rot=std::atan2(o.v.y,o.v.x);
          rot+=std::clamp(std::remainder(std::atan2(steer.y,steer.x)-rot,6.2831853f),-.19f,.19f);
          o.v=glm::vec2(std::cos(rot),std::sin(rot))*9.f;
        }
        if(o.age%6==0)o.touched=0;
        if(o.age>11&&glm::distance(o.p,u.p+glm::vec2(0,.8f))<.65f){
          o.life=0;u.f37.mirror=u.frame+1;u.f37.rushX=int(o.v.x*168);u.f37.rushY=int(o.v.y*168);
          u.grounded=false;u.move={u.f37.mirror,30,u.f37.mirror+60,1.04f,{5,0,0,0}};u.protection=2;continue;
        }
      }
      if(o.prop==2)for(auto& floor:floors)if(over(floor,o.p.x)&&o.p.y<=floor_at(floor,o.p.x)&&before.y>=floor_at(floor,before.x)){
        o.prop=4;o.v={};o.radius=1.15f;o.life=21;o.impact={7,7,9,39};break;
      }
      if(o.owner>=0)for(int j=0;j<int(s.fighters.size());j++){
        auto& h=s.fighters[j];if(o.owner==j||s.profiles[h.profile].id!="f37"||!active(h))continue;
        float x=(o.p.x-h.p.x)*h.facing,y=o.p.y-h.p.y;
        if(h.action==Action::Heavy&&!h.variant&&h.frame>=11&&h.frame<=19&&x>0&&x<1.8f&&y>0&&y<1.54f){
          o.owner=j;o.touched=0;o.v.x=h.facing*std::max(9.f,std::abs(o.v.x)*1.5f);
          o.impact.damage*=1.5f;o.life=52;++o.reflections;if(o.prop==3)o.prop=0;break;
        }
        if(h.action==Action::Special&&h.variant==3&&h.frame>=7&&h.frame<=18&&((x>-.12f&&x<1.74f)||(x<-.11f&&x>-.64f&&std::abs(y-.82f)<.55f&&h.team!=s.fighters[o.owner].team))&&std::abs(y-.82f)<1.02f&&
           (o.kind==Object::Kind::Pulse||o.kind==Object::Kind::Ember||o.kind==Object::Kind::Bloom)){
          h.percent=std::max(0.f,h.percent-std::min(30.f,o.impact.damage*(h.team==s.fighters[o.owner].team?1:2)));
          o.life=0;if(x<-.11f)h.facing*=-1;h.f37.mirror=7;cue(s,"parry");break;
        }
      }
      if(!o.life)continue;
    }
    if(from_kit(s,o,"f39")){
      if(o.prop==1){
        for(int j=0;j<8;j++)if(o.lock[j]&&!--o.lock[j])o.touched&=~(1<<j);
        if(++o.decay<=90&&o.decay%30==0)o.impact.damage*= (14.f-1.5f*(o.decay/30))/(15.5f-1.5f*(o.decay/30));
        if(!o.pinned)for(auto& wall:floors){
          if(wall.right-wall.left<8)continue;
          float side=o.v.x>0?wall.left:wall.right,top=floor_at(wall,side);
          if((before.x-side)*o.v.x<0&&(o.p.x-side)*o.v.x>=0&&o.p.y<top&&o.p.y>top-2){
            o.p.x=side;o.v={};o.pinned=true;o.life=90;o.impact.damage=10;break;}
        }
        if(!o.pinned)o.v.y-=17*dt;
        for(auto& floor:floors)if(o.v.y<=0&&over(floor,o.p.x)){
          float y=floor_at(floor,o.p.x)+.28f;
          if(before.y>=y-.03f&&o.p.y<=y){
            if(++o.wait>3){o.life=0;break;}
            o.p.y=y;o.v.y=6.65f-.83f*o.wait;o.v.x*=.83f;break;}
        }
        if(o.life<=0)continue;
      }
      if(o.owner>=0&&!o.overdrive)for(int k=0;k<int(s.fighters.size());k++){
        auto& h=s.fighters[k];if(!active(h))continue;
        glm::vec2 delta=o.p-h.p-glm::vec2(0,.96f);
        bool king=s.profiles[h.profile].id=="f39",oral=king&&h.action==Action::Special&&!h.variant&&h.frame>=14&&!h.f39.spit&&h.caught<0;
        if(oral&&delta.x*h.facing>0&&delta.x*h.facing<1.93f&&std::abs(delta.y)<.91f&&o.target!=k){
          o.pinned=false;o.v={h.facing*14.f,0};o.p=h.p+glm::vec2(.7f*h.facing,1.f);o.owner=o.target=k;o.pressure=0;o.life=68;o.touched=0;o.impact.damage*=1.5f;
          h.f39.spit=h.frame+1;h.move.total=h.frame+29;++o.reflections;break;
        }
        if(o.prop!=1||h.frame<h.move.start||h.frame>=h.move.start+h.move.active||glm::length(delta)>h.move.reach+.21f)continue;
        bool strike=h.action==Action::Jab||h.action==Action::Tilt||h.action==Action::Heavy||h.action==Action::Air||h.action==Action::Dash;
        float power=h.move.impact.damage;
        if(king&&h.action==Action::Tilt&&!h.variant&&h.frame!=12&&h.frame!=16&&h.frame!=20&&h.frame!=23)strike=false;
        if(king&&h.action==Action::Air&&h.variant==3){if(h.frame>=24)power=5;else strike=false;}
        if(king&&h.action==Action::Jab&&h.variant==2&&h.f39.fin&&h.frame==h.f39.fin)power=3;
        if(strike&&power>=2&&o.owner!=k){
          o.pinned=false;o.decay=0;o.impact.damage=14;
          o.owner=k;o.target=-1;o.v={h.facing*10.f,3.f};o.touched=0;o.wait=0;o.life=146;++o.reflections;break;
        }
      }
    }
    if(from_kit(s,o,"f42")){
      if(o.prop==4){
        auto& pilot=s.fighters[o.owner];
        int t=o.age;float slope=pilot.f42.aim/65.f;
        o.p=pilot.p+glm::vec2(.55f*pilot.facing,1.16f);o.v={};
        for(int k=0;k<int(s.fighters.size());k++){
          auto& b=s.fighters[k];if(!enemy(pilot,b))continue;
          float x=(b.p.x-pilot.p.x)*pilot.facing;
          if(x<-.64f||x>10.f)continue;
          if(t<=36&&t%6==0&&glm::length(b.p-pilot.p)<6.8f){
            if(hit(s,o.owner,k,{1.2f,0,0,0},pilot.facing,Action::Signature)&&!b.shield){
              b.p=glm::mix(b.p,pilot.p+glm::vec2(pilot.facing*2.2f,.28f),.64f);b.stun=12;b.launch=b.v={};}
          }
          if(t>=42&&t<=102&&t%5==2&&std::abs(b.p.y+.88f-o.p.y-slope*x)<(t>=82?1.6f:.87f)){
            if(hit(s,o.owner,k,{t>=82?3.f:1.f,t==102?14.f:0.f,t==102?17.f:0.f,28},pilot.facing,Action::Signature)&&t<102&&!b.shield){
              b.stun=8;b.launch=b.v={};b.p.y=o.p.y+slope*x-.88f;}
          }
        }
        continue;
      }
      if(o.prop==3){
        if(o.target>=0){o.life=std::max(o.life,60);auto& h=s.fighters[o.target];o.p=h.p+glm::vec2(.61f*h.facing,.92f);if(!active(h)||h.stun)o.target=-1;continue;}
        o.v.y-=19*dt;
        for(auto& floor:floors)if(over(floor,o.p.x)&&o.v.y<=0){
          float y=floor_at(floor,o.p.x)+.16f;
          if(before.y>=y-.01f&&o.p.y<=y){o.p.y=y;o.v.y=0;o.v.x*=.88f;if(!o.wait++){o.touched=0;o.impact.damage=5;}break;}
        }
        if(o.wait>0&&o.wait%28==0)o.touched=0;
        if(!o.wait)o.impact.damage=std::clamp(3.6f+(std::abs(o.v.x)-7)*.8875f,3.6f,10.7f);
      }
      if((o.prop==1||o.prop==2)&&o.v.y<0)for(auto& floor:floors)if(over(floor,o.p.x)&&o.p.y<=floor_at(floor,o.p.x)+.1f&&before.y>=floor_at(floor,o.p.x))o.v.y*=-1;
      if(o.owner>=0&&!o.overdrive)for(int k=0;k<int(s.fighters.size());++k){
        auto& h=s.fighters[k];
        if(!enemy(h,s.fighters[o.owner])||s.profiles[h.profile].id!="f42"||h.action!=Action::Special||h.variant!=1||h.frame<13||h.frame>35+h.f42.extend+(h.f42.extend==22?3:0))continue;
        if(glm::length(o.p-h.p-glm::vec2(0,.92f))>1.45f+o.radius)continue;
        o.owner=k;o.v=-o.v;o.impact.damage*=1.5f;o.life=std::max(o.life,38);o.touched=0;++o.reflections;break;
      }
    }
    if(from_kit(s,o,"f44")){
      if(o.prop==1&&!o.reflections)o.impact.damage=o.age<=4?6:o.age<=18?8:7;
      if(o.prop==2){
        auto& pilot=s.fighters[o.owner];if(o.target<0){
          for(int k=0;k<int(s.fighters.size());k++){
            auto& b=s.fighters[k];
            if(!enemy(pilot,b)||glm::length(b.p+glm::vec2(0,.89f)-o.p)>.93f)continue;
            if(b.shield||b.protection)continue;
            o.v={};o.target=k;o.life=58;
            for(int j=0;j<int(s.fighters.size());j++)if(enemy(pilot,s.fighters[j])&&glm::length(s.fighters[j].p-b.p)<1.52f&&
              hit(s,o.owner,j,{3,0,0,0},pilot.facing,Action::Signature)&&!s.fighters[j].shield)o.touched|=uint8_t(1<<j);
            break;
          }
        }else{
          ++o.wait;
          for(int k=0;k<int(s.fighters.size());k++)if(o.touched&(1<<k)){
            auto& rival=s.fighters[k];if(!active(rival))continue;
            rival.p=o.p-glm::vec2(0,.89f);rival.v=rival.launch={};rival.stun=6;
            if(o.wait>=6&&o.wait<=36&&o.wait%5==1)hit(s,o.owner,k,{5,0,0,0},pilot.facing,Action::Signature);
            if(o.wait==43)hit(s,o.owner,k,{10,14,17,10},pilot.facing,Action::Signature);
          }
          if(o.wait>=43)o.life=0;
        }
        continue;
      }
      if(o.owner>=0&&!o.overdrive){
        for(int k=0;k<int(s.fighters.size());k++){
          auto& h=s.fighters[k];
          if(!active(h)||h.team==s.fighters[o.owner].team||s.profiles[h.profile].id!="f44"||h.action!=Action::Special||h.variant!=3||h.frame<9||h.frame>h.move.total-11)continue;
          if(glm::length(o.p-h.p-glm::vec2(0,.94f))>1.07f+o.radius)continue;
          o.owner=k;o.v*=-1.8f;o.impact.damage*=1.5f;o.life=std::max(o.life,36);o.touched=0;++o.reflections;h.f44.mirror=11;
          for(int j=0;j<int(s.fighters.size());j++)if(enemy(h,s.fighters[j])&&glm::length(s.fighters[j].p-h.p)<1.2f)
            hit(s,k,j,{5,4,7,55},h.facing,Action::Special);
          break;
        }
      }
    }
    if(from_kit(s,o,"f46")){
      if(o.prop){
        auto& owner=s.fighters[o.owner];
        if(o.prop==1){
          if(o.attached>=0){
            if(!active(owner)||owner.stun){o.attached=-1;o.v={0,-4};o.life=70;o.parked=false;o.impact.damage=3;o.touched=0;o.age=0;o.nextHit={};}
            else{o.p=owner.p+glm::vec2(.62f*owner.facing,1.1f);continue;}
          }
          if(o.parked)continue;
          for(auto& floor:floors)if(over(floor,o.p.x)&&o.v.y<0&&before.y>=floor_at(floor,o.p.x)&&o.p.y<=floor_at(floor,o.p.x)+.07f){
            o.p.y=floor_at(floor,o.p.x)+.08f;o.parked=true;o.v={};o.life=155;break;
          }
          if(o.parked)continue;
          o.touched=0;
        }
        if(o.prop==2&&o.attached<0&&!o.parked){
          for(const auto& floor:floors){
            float x=o.v.x>0?floor.left:floor.right,y=floor_at(floor,x);
            if((before.x-x)*(o.p.x-x)<=0&&o.p.y<=y&&o.p.y>=y-.9f){
              o.p.x=x;o.parked=true;o.life=180;o.v={};break;
            }
          }
        }
        if(o.prop==2 && (o.attached>=0||o.parked)){
          auto& attached=s.fighters[o.parked?o.owner:o.attached];if(!o.parked&&!active(attached)){o.life=0;continue;}
          if(!o.parked)o.p=attached.p+glm::vec2(.12f,.93f);
          ++o.wait;
          if(o.wait<150){
            if(!o.parked&&o.wait>=15)for(int k=0;k<int(s.fighters.size());k++){
              auto& other=s.fighters[k];
              if(k!=o.attached&&active(other)&&glm::length(other.p-attached.p)<.71f&&o.count==0){o.attached=k;o.count=1;break;}
            }
            continue;
          }
          if((o.wait-150)%5)continue;
          o.radius=1.35f;
          for(int k=0;k<int(s.fighters.size());k++)if(active(s.fighters[k])&&glm::length(s.fighters[k].p+glm::vec2(0,.93f)-o.p)<1.35f){
            hit(s,o.owner,k,o.wait>=170?Impact{4,6,10,66}:Impact{1.5f,0,0,0},owner.facing,Action::Special);
          }
          if(o.wait>=170)o.life=0;
          continue;
        }
        if(o.prop==3){
          for(auto& h:s.fighters)if(active(h)&&h.v.y<=0&&std::abs(h.p.x-o.p.x)<.67f&&h.p.y>=o.p.y-.05f&&h.p.y<=o.p.y+.32f){
            h.grounded=false;h.v.y=o.parked?16.8f:12.f;h.coyote=0;
          }
          continue;
        }
        if(o.prop==4){
          for(auto& incoming:s.objects)if(incoming.owner!=o.owner && incoming.life>0 && !incoming.overdrive &&
             incoming.prop!=3 && incoming.prop!=4 && incoming.attached<0 && !incoming.parked &&
             glm::length(incoming.p-o.p)<1.08f+incoming.radius){
             incoming.life=0;++o.count;
          }
          if(!o.parked){
            if(owner.action!=Action::Special||owner.variant!=3){o.life=0;continue;}
            o.p=owner.p+glm::vec2(0,.83f);
          }
          o.touched=0;
        }
        if(o.prop==7){
          if((o.age-1)%4 || o.age>45)continue;
          int n=(o.age-1)/4;o.touched=0;
          o.impact=n==11?Impact{2,7,9,90}:Impact{n<3?3.f:n<6?2.f:1.f,0,0,0};
        }
        if(o.prop==8 && o.age>3)o.impact={12,7,10,-84};
        if(o.prop==9){
          bool trigger=o.age>=23 || (o.age>1&&(owner.prev.special||owner.prev.signature));
          for(auto& rival:s.fighters)if(enemy(owner,rival)&&glm::length(rival.p+glm::vec2(0,.8f)-o.p)<.81f)trigger=true;
          if(!o.parked&&trigger){o.parked=true;o.life=42;o.v={};o.wait=0;}
          if(!o.parked)continue;
          ++o.wait;
          for(int k=0;k<int(s.fighters.size());k++){
            auto& rival=s.fighters[k];if(!enemy(owner,rival))continue;
            auto delta=o.p-rival.p-glm::vec2(0,.8f);
            if(!(o.touched&(1<<k))&&o.wait<=12&&glm::length(delta)<2.35f){
              rival.v+=delta*2.6f;rival.p+=delta*.29f;
              if(glm::length(delta)<.87f&&hit(s,o.owner,k,{3,0,0,0},owner.facing,Action::Signature)&&!rival.shield&&!rival.parry_pose)o.touched|=uint8_t(1<<k);
            }
            if(o.touched&(1<<k)){
              rival.p=o.p-glm::vec2(0,.8f);rival.v=rival.launch={};rival.stun=4;
              if(o.wait>=32)hit(s,o.owner,k,{41.2f,12,16,38},owner.facing,Action::Signature);
            }
          }
          if(o.wait>=32)o.life=0;
          continue;
        }
      }
    }
    if(from_kit(s,o,"f47")){
      if(o.prop==2){
        o.v.y-=17.f*dt;
        for(auto& floor:floors)if(over(floor,o.p.x) && o.v.y<0){
          float y=floor_at(floor,o.p.x)+.24f;
          if(before.y>=y && o.p.y<=y){o.p.y=y;o.v.y=-o.v.y*.72f;o.v.x*=.84f;++o.bounces;}
        }
        if(o.bounces>=(o.loose?3:4))o.life=0;
        if(o.bounces)o.impact.damage=8.8f;
        if(o.loose){
          for(int k=0;k<int(s.fighters.size());k++){
            auto& h=s.fighters[k];if(!active(h)||h.frame<h.move.start||h.frame>=h.move.start+h.move.active)continue;
            if(h.action!=Action::Jab&&h.action!=Action::Tilt&&h.action!=Action::Heavy&&h.action!=Action::Dash&&h.action!=Action::Air)continue;
            auto delta=o.p-h.p;if(std::abs(delta.x)>h.move.reach+.35f||delta.y<-.25f||delta.y>2.1f)continue;
            o.loose=false;o.owner=k;o.bounces=0;o.life=120;o.touched=0;
            o.v={h.facing*(7+.32f*h.move.impact.damage),h.move.impact.angle>65?8.f:h.move.impact.angle<0?-4.f:3.f};
            o.impact.damage=std::min(12.3f,8.8f+.25f*h.move.impact.damage);break;
          }
          if(o.loose)continue;
        }
      }
    }
    const bool skip_f49=o.kind==Object::Kind::Pulse && !o.overdrive && o.source_profile>=0 && s.profiles[o.source_profile].id=="f49";
    if (skip_f49) {
      // The pressure wave speeds up then drops slightly.
      if (o.age==7) {o.v.x*=1.92f; o.v.y=.0f;}
      if (o.age==16) {o.v.y=-.45f; o.v.x*=.78f; o.radius*=1.38f;}
    }
    if (o.kind == Object::Kind::Ember) {
      o.v.y -= 22.f * dt;
      float surface = -1000.f;
      for (const auto& floor : floors) {
        if (!over(floor,o.p.x)) continue;
        const float y = floor_at(floor,o.p.x) + .14f;
        const auto& arena=s.arenas[s.arena];
        if (arena.id=="crucible") {
          // Both samples must use their own height, including steps across segment joins.
          const float prior=ground_at(arena,before.x)+.14f;
          if(prior>-900.f && before.y>=prior-.002f && o.p.y<=y && o.p.y-before.y<y-prior)
            surface=std::max(surface,y);
        } else if (o.v.y<0 && before.y >= y - .02f && o.p.y <= y) surface = std::max(surface,y);
      }
      if (surface > -900.f) { o.p.y = surface; o.v.y = skip_f09?5.25f: 4.65f; }
    } else if (o.kind == Object::Kind::Spray) {
      o.v.y -= 3.2f * dt;
    } else if (!pack && !(o.prop&&(from_kit(s,o,"f03")||from_kit(s,o,"f04e")||from_kit(s,o,"f26")||from_kit(s,o,"f28")||from_kit(s,o,"f28e"))) && o.v.y != 0 && o.owner >= 0 && o.kind!=Object::Kind::ShotPut) o.v.y -= 4.f * dt;
    for (int i = 0; i < int(s.fighters.size()); i++) {
      auto& f = s.fighters[i];
      if((o.prop==1||o.prop==4)&&o.age<o.nextHit[i]&&from_kit(s,o,"f46"))continue;
      if (!active(f) || o.touched & uint8_t(1 << i) || (o.owner >= 0 && f.team == s.fighters[o.owner].team)) continue;
      if(s.profiles[f.profile].companion()&&s.on("fighter_companion")&&f.pvs.placed&&o.impact.damage>0&&
         (f.pvs.mode<5||f.pvs.mode==8)&&f.action!=Action::Signature&&
         glm::length(o.p-f.pvs.at-glm::vec2(0,.31f))<=.31f+o.radius*.5f){
        pvs_damage(s,i,o.impact.damage,o.v.x<0?-1:1);
        o.touched|=uint8_t(1<<i);o.life=0;break;
      }
      if(s.profiles[f.profile].tiger&&o.impact.damage>0&&!f.shield){
        auto h=tiger_heart(f);
        if(glm::length(o.p-glm::vec2(h))<=h.z+o.radius*.5f){
          f.tiger.weak=true;
          bool landed=hit(s,o.owner,i,o.impact,o.v.x<0?-1:1,Action::Special);
          f.tiger.weak=false;
          if(landed){o.touched|=uint8_t(1<<i);o.life=0;break;}
        }
      }
      if(s.profiles[f.profile].id=="f39"&&regal_guard(f,o.p.y-f.p.y))continue;
      glm::vec2 gap = f.p + glm::vec2(0, s.profiles[f.profile].height * .45f) - o.p;
      if(s.profiles[f.profile].lean_window()&&teq_shown(f.teq)){
        if(o.p.y>f.p.y+.8f)gap.x+=f.facing*teq_shift(f.teq);
        if(o.p.y>f.p.y+s.profiles[f.profile].height*teq_tall(f.teq))continue;
      }
      if(s.profiles[f.profile].id=="f13e"&&f.action==Action::Special&&!f.variant&&f.frame>=9&&f.frame<=34&&std::abs(gap.x-.0f)<1.15f&&gap.x*f.facing<0&&std::abs(gap.y)<1.13f){
        hit(s,o.owner,i,o.impact,o.target,Action::Special);o.life=0;break;
      }
      if(s.profiles[f.profile].id=="f17"&&f.action==Action::Special&&!f.variant&&f.frame>=4&&f.frame<=40&&glm::length(gap)<1.68f&&o.reflections<3){
        o.owner=i;o.touched=0;o.v*=-1.25f;o.impact.damage*=1.25f;o.reflections++;break;
      }
      if(s.profiles[f.profile].id=="f24"&&f.action==Action::Special&&f.variant==1&&f.frame>=10&&f.frame<=33&&!o.overdrive&&o.v.x*f.facing<0&&
         -gap.x*f.facing>=-.1f&&-gap.x*f.facing<=1.55f&&std::abs(gap.y)<.95f){
        o.owner=i;o.v.x*=-1.2f;o.impact.damage*=1.4f;o.life=std::max(36,o.life);o.reflections++;o.touched=0;break;
      }
      if(s.profiles[f.profile].id=="f26"&&f.action==Action::Special&&f.variant==3&&!f.f26.spill&&!f.f26.absorb&&f.frame>=6&&f.frame<=f.move.total-13&&!o.overdrive&&-gap.x*f.facing>=-.10f&&std::abs(gap.x)<1.25f&&std::abs(gap.y)<1.05f){
        if((o.kind==Object::Kind::Pulse&&!o.prop)||o.kind==Object::Kind::Ember||(o.prop==3&&from_kit(s,o,"f26"))){
          int slots=std::min(3-f.f26.oil,o.impact.damage>=20?3:o.impact.damage>10?2:1);
          f.f26.liquid+=std::min(16.f*slots,o.impact.damage*2);f.f26.oil+=slots;f.f26.absorb=24;f.protection=24;o.life=0;break;
        }
        o.v=-o.v;o.owner=i;o.touched=0;++o.reflections;cue(s,"parry");break;
      }
      if(s.profiles[f.profile].id=="f28"&&f.action==Action::Special&&!o.overdrive&&std::abs(gap.y)<1.08f&&std::abs(gap.x)<1.44f&&glm::dot(o.v,gap)>0){
        bool both=f.variant==3&&!f.f28.mirror&&f.frame>=7&&f.frame<=f.move.total-18;
        bool arm=f.variant==1&&f.frame>=f.move.start&&f.frame<=35&&gap.x*f.facing<0;
        both=both&&std::abs(gap.y)<1.08f*orbsize(f.frame)&&std::abs(gap.x)>.31f&&o.impact.damage<=50;
        if(both||arm){o.owner=i;
          if(both){o.v*=-1.7f;o.life=std::max(1,int(o.life*.7f));}
          else{o.v=glm::length(o.v)*glm::vec2(f.facing*.34202f,.93969f);}
          o.impact.damage*=both?1.5f:1.f;o.touched=0;++o.reflections;cue(s,"parry");break;}
      }
      if(s.profiles[f.profile].id=="f28e"&&f.action==Action::Special&&!o.overdrive&&std::abs(gap.y)<1.08f&&std::abs(gap.x)<1.44f&&glm::dot(o.v,gap)>0){
        bool both=f.variant==3&&!f.f28e.mirror&&f.frame>=7&&f.frame<=f.move.total-18;
        bool arm=f.variant==1&&f.frame>=f.move.start&&f.frame<=35&&gap.x*f.facing<0;
        both=both&&std::abs(gap.y)<1.08f*orbsize(f.frame)&&std::abs(gap.x)>.31f&&o.impact.damage<=50;
        if(both||arm){o.owner=i;
          if(both){o.v*=-1.7f;o.life=std::max(1,int(o.life*.7f));}
          else{o.v=glm::length(o.v)*glm::vec2(f.facing*.34202f,.93969f);}
          o.impact.damage*=both?1.5f:1.f;o.touched=0;++o.reflections;cue(s,"parry");break;}
      }
      const auto& body=s.profiles[f.profile];
      if(body.id=="f10" && !o.overdrive && (o.kind==Object::Kind::Ember || o.kind==Object::Kind::Pulse || o.kind==Object::Kind::FireArrow || o.kind==Object::Kind::Wave)){
        if(f.action==Action::Special && f.variant==3 && f.frame>=6 && f.frame<=28 && glm::length(gap)<1.23f){
          f.percent=std::max(0.f,f.percent-1.6f*o.impact.damage*o.pocket_multiplier);
          ++f.power;o.life=0;cue(s,"parry");break;
        }
        if(f.action==Action::Heavy && !f.variant && f.frame>=17 && f.frame<30 && o.v.x*f.facing<0 && glm::length(gap)<1.53f){
          o.owner=i;o.v.x=-o.v.x;o.touched=0;o.pocket_multiplier*=2;++o.reflections;cue(s,"parry");break;
        }
      }
      if(body.id=="f76" && f.action==Action::Heavy && f.variant==1 && f.frame>=9 && f.frame<25 &&
         glm::length(gap)<1.4f && !o.overdrive && glm::length(o.v)>.5f){
        o.owner=i;o.v.x=-o.v.x;o.touched=0;o.pocket_multiplier*=1.8f;cue(s,"parry");break;
      }
      if(body.id=="f72" && f.bounce && o.owner!=i && glm::length(gap)<1.24f && glm::length(o.v)>.5f && !o.overdrive){
        o.owner=i;o.v.x=-o.v.x;o.touched=0;cue(s,"parry");break;
      }
      if(body.id=="f71" && f.spirit_ticks && f.action==Action::Special && f.variant==3 && !f.option && f.frame>=3 && f.frame<43 &&
         !o.overdrive && o.owner!=i && glm::length(gap)<1.39f && glm::length(o.v)>0){
        o.owner=i;o.v.x=-o.v.x;o.pocket_multiplier*=1.6f;o.touched=0;f.option=2;f.frame=18;f.protection=15;cue(s,"parry");break;
      }
      if(body.id=="f70" && f.action==Action::Special && f.variant==3 && f.frame>=f.move.start && f.frame<f.move.start+9){
        float ex=f.move.reach*f.facing;
        gap.x+=std::clamp(-gap.x,std::min(0.f,ex),std::max(0.f,ex));
      }
      if((body.id=="f68" || body.id=="f45") && f.action==Action::Special && f.variant==2 && f.power && o.impact.damage>0){
        for(int side=0;side<2;++side){
          if(f.option&(1<<side))continue;
          auto point=f.p+glm::vec2((side?.42f:-.42f)*f.facing,side?1.99f:1.9f);
          if(glm::length(o.p-point)>.29f+o.radius)continue;
          f.option|=1<<side;
          if(!--f.power){f.move.total=f.frame+7;f.v.y=0;}
          o.life=0;cue(s,"hit_light");break;
        }
        if(!o.life)break;
      }
      if((body.id=="f68" || body.id=="f45") && f.action==Action::Special && !f.variant && !f.power && !f.stored_light &&
         f.frame>=f.move.start && f.frame<f.move.start+f.move.active && o.owner!=i && !o.overdrive &&
         std::abs(gap.x)<1.38f && std::abs(gap.y)<1.15f && glm::length(o.v)>.1f){
        o.pulse_tick=-680-i;f.stored_light=1;f.power=2;cue(s,"cell_pick");break;
      }
      if(body.id=="f67" && f.action==Action::Special && f.frame>=f.move.start && f.frame<f.move.start+f.move.active &&
          o.v.x*f.facing<0 && -gap.x*f.facing>=-.08f && -gap.x*f.facing<=1.61f && std::abs(gap.y)<1 && !o.overdrive && o.owner!=i){
        if(f.variant==3){
          o.owner=i;o.v.x=-o.v.x;o.touched=0;o.impact.damage=std::clamp(o.impact.damage*1.5f,12.f,50.f);
          ++o.reflections;f.charge=1;cue(s,"parry");break;
        }
        if(!f.variant && f.levin && !f.power && !royal){
          o.owner=i;o.v.x=14*f.facing;o.touched=0;o.impact={17,9,11,41};f.power=2;break;
        }
      }
      if((body.id=="f53" || body.id=="f54") && f.action==Action::Special && f.variant==3 && f.option!=1 &&
         f.frame>=f.move.start && f.frame<f.move.start+f.move.active && o.v.x*f.facing<0 &&
         -gap.x*f.facing>=-.08f && -gap.x*f.facing<=f.move.reach && std::abs(gap.y)<1 && !o.overdrive) {
        if(f.option==2) {
          f.percent=std::max(0.f,f.percent-o.impact.damage);o.life=0;
        } else {
          o.owner=i;o.v.x=-o.v.x;o.v.y=0;o.touched=0;o.impact.damage*=body.id=="f54"?1.4f:1.5f;++o.reflections;
        }
        cue(s,"parry");break;
      }
      if (((o.kind==Object::Kind::Wave && !o.overdrive && (s.profiles[o.source_profile].id=="f07" || s.profiles[o.source_profile].id=="f18" || s.profiles[o.source_profile].id=="f16" || s.profiles[o.source_profile].id=="f20" || s.profiles[o.source_profile].id=="f29")) || o.kind==Object::Kind::Ember || o.kind==Object::Kind::FireArrow || (o.kind==Object::Kind::Pulse && !o.overdrive)) &&
          f.action==Action::Special && ((body.id=="f20" && f.variant==3 && std::abs(-gap.x*f.facing-(.63f+.154f*(f.frame-5)))<.83f) || ((body.mario || body.id=="f18") && f.variant==1) || (body.custom() && (body.technique[f.variant].reflect ||
          (body.id=="f52" && f.variant==3 && f.option==1)))) && f.frame>=f.move.start &&
          f.frame<f.move.start+f.move.active && o.v.x*f.facing<0 &&
          -gap.x*f.facing >= -.08f && -gap.x*f.facing <= f.move.reach && std::abs(gap.y)<.93f) {
        o.owner=i;
        if(body.id=="f20")o.pocket_multiplier*=1.2f;
        if(body.id=="f07")o.pocket_multiplier*=1.4f;
        if(body.mario)o.pocket_multiplier*=1.5f;
        if(body.id=="f18")o.pocket_multiplier*=1.6f;
        if(body.id=="f52") o.impact.damage*=1.8f;
        o.v.x=-o.v.x;
        o.v.y=o.kind==Object::Kind::Ember?1.1f:0.f;
        o.life=std::max(o.life,28);
        o.touched=0;
        ++o.reflections;
        s.impact_point=o.p; s.impact_time=6;
        cue(s,"parry");
        break;
      }
      if(s.profiles[f.profile].id=="f37"&&f.action==Action::Heavy&&f.variant==1&&f.frame>=15&&f.frame<=29&&o.p.y-f.p.y>1.06f)continue;
      if(o.prop==3&&from_kit(s,o,"f37")){
        float d=glm::length(gap),tail=glm::length(gap+glm::normalize(o.v)*.64f);
        if(d>.7f&&tail>.53f)continue;
        o.impact.damage=d<=.7f?2.5f:.7f;
      }else if(o.prop==3&&from_kit(s,o,"f26")){if(std::abs(gap.x)>o.radius||std::abs(gap.y)>1.24f)continue;}
      else if (std::abs(gap.x) > o.radius+(s.profiles[f.profile].id=="f24"&&gap.x*f.facing*(f.action==Action::Tilt&&f.variant!=1?-1:1)>0?.78f:0)+(o.prop&&from_kit(s,o,"f46")?.18f:0.f) || std::abs(gap.y) >(o.prop==7&&from_kit(s,o,"f46")?1.28f: 1.f)) continue;
      if(o.overdrive&&o.prop==2&&o.source_profile>=0&&s.profiles[o.source_profile].id=="f24"&&!f.stand){
        release_grab(s,i);clear_move(f);f.hang=0;f.f24.mindLock=std::max(12,44-o.age);f.f24.psychic=o.owner;f.f24.psyDir=o.v.x<0?-1:1;
        f.shield=false;f.v=f.launch={};o.touched|=uint8_t(1<<i);continue;
      }
      if(o.prop==4&&from_kit(s,o,"f37"))o.impact.damage=std::abs(gap.x)<.75f?7:4;
      if(o.prop==2&&from_kit(s,o,"f46")){
        if(f.shield){o.life=0;break;}
        if(f.protection)continue;
        o.attached=i;o.life=180;o.v={};o.wait=0;break;
      }
      if(s.profiles[f.profile].id=="f03"&&f.grounded&&!f.shield&&!f.stun&&f.action==Action::Neutral&&
         (f.prev.y<0||std::abs(f.v.x)<.12f||f.prev.walk)&&o.v.x*f.facing<0&&gap.x*f.facing<0&&std::abs(gap.y)<.75f&&o.prop!=3){
        o.life=0;cue(s,"shield");break;
      }




      if(s.profiles[f.profile].id=="f81"&&f.action==Action::Tilt&&f.f81.code==11&&f.frame>=7&&f.frame<=17&&o.owner>=0){
        o.owner=i;o.v.x=-o.v.x;o.impact.damage*=2.4f;o.touched=0;++o.reflections;cue(s,"parry");break;
      }



      if(s.profiles[f.profile].id=="f82"&&f.action==Action::Special&&f.variant==3&&!f.f82.riposte&&f.frame>=8&&f.frame<=25&&gap.x*f.facing<=0&&o.owner>=0){
        o.owner=i;o.impact.damage*=1.4f;o.touched=0;++o.reflections;
        begin(f,Action::Special,{25,5,49,2.2f,{9,8,9,57}},3);f.f82.riposte=true;f.frame=22;f.protection=8;cue(s,"parry");break;
      }



      if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f07"){
        if(f.protection || f.hang || f.stand || f.held_by>=0)continue;
        if(!f.shield){
          auto& owner=s.fighters[o.owner];
          float amount=(o.age<=4?3.f:o.age<=13?2.f:1.3f)*o.pocket_multiplier;
          if(s.on("percent"))f.percent+=amount;
          ++owner.hits;owner.dealt+=amount;cue(s,"hit_light");
        }
        o.life=0;break;
      }
      if (o.kind==Object::Kind::Spray) {
        if (f.protection || f.stand || f.held_by>=0 || f.hang) continue;
        const float force=(4.2f + o.pressure * 6.6f) * (f.shield ? .30f : 1.f);
        f.v.x = sign(o.v.x)*force;
        if (!f.shield) f.v.y=std::max(f.v.y,1.2f+o.pressure);
        o.touched |= uint8_t(1 << i);
        continue;
      }
      if (o.mark) {
        const auto& owner=s.fighters[o.owner];
        const auto gap=glm::abs(owner.p-o.p);
        if (owner.action==Action::Neutral || owner.frame<owner.move.start || owner.frame>=owner.move.start+owner.move.active ||
            owner.action==Action::Special && owner.variant==3 || gap.x>owner.move.reach || gap.y>1.2f) continue;
      }
      if(o.kind==Object::Kind::GrandWave && !o.impact.base)o.impact.damage=std::abs(gap.y)>.5f?1:1.5f;
      bool rimSpell=emberSpell && o.pressure==3 && o.pulse_tick<0 && std::abs(gap.y)>.67f;
      auto contact=o.impact;if(o.kind==Object::Kind::Ember && o.age>=18)contact.damage=4;contact.damage*=o.pocket_multiplier;
      if(rimSpell)contact={o.age>18?8.f:10.f,6,10,55};
      const bool simultaneousHeader=o.prop==2 && o.age==1 && f.damage_at==s.ticks && f.attacker==o.owner && f.launch.y<0;
      const auto headLaunch=f.launch;
      if (o.slow) {
        if (f.protection || f.shield) continue;
        f.slow = o.slow;
      } else if (!hit(s, o.owner, i, contact, o.v.x < 0 ? -1 : 1,o.overdrive?Action::Signature:Action::Neutral,false,o.p.y-o.radius)) continue;
      if(simultaneousHeader&&from_kit(s,o,"f47"))f.launch=headLaunch;
      if(from_kit(s,o,"f26")&&o.prop==3&&o.age<29&&!f.shield&&!f.parry_pose){f.grounded=false;f.v.y=3.38f;}
      o.touched |= uint8_t(1 << i);
      if(from_kit(s,o,"f36")&&o.prop==3)continue;
      if(from_kit(s,o,"f37")){
        if(o.prop==1&&!f.shield&&!f.parry_pose)f.f37.mirror=-int(17+o.impact.damage*1.5f);
        if(o.prop==2&&!f.shield&&!f.parry_pose){o.prop=4;o.touched=0;o.v={};o.radius=1.15f;o.life=21;o.impact={7,7,9,39};break;}
        if(o.prop==3||o.prop==4||o.prop==5||o.prop==1)continue;
      }
      if(from_kit(s,o,"f46")){
        if(o.prop==7&&o.age<45&&!f.shield){f.p=o.p-glm::vec2(0,.78f);f.v=o.v;f.grounded=false;}
        if(o.prop==1||o.prop==4)o.nextHit[i]=o.age+(o.prop==1?6:11);
        if(o.prop==1||o.prop==4||o.prop==7)continue;
      }
      if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f29" && !f.shield && !f.parry_pose){
        f.stun=24+int(o.pressure/2);f.v=f.launch={};
      }
      if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f75"){o.life=0;break;}
      if(ground_wave){o.life=0;break;}
      if(pack){
        o.life=0;
        if(o.pressure==2 && !f.shield){f.stun=9;f.v=f.launch={};}
        break;
      }
      if(emberSpell){
        if(o.pressure==1 || rimSpell || f.shield || (o.pressure==2 && o.pulse_tick>=4) || o.pulse_tick>=16){o.life=0;break;}
        if(o.pulse_tick<0){o.pulse_tick=0;o.v={};o.life=24;}
        break;
      }
      if(o.kind==Object::Kind::Wave && s.profiles[o.source_profile].id=="f71"){
        if(!f.shield && f.attacker==o.owner && f.damage_at==s.ticks){
          f.hex_source=o.owner;f.greater_hex=o.pressure==2;f.hex_age=0;
        }
        o.life=0;break;
      }
      if(flora && o.pressure==1 && !o.pulse_tick){
        s.fighters[o.owner].power=0;o.life=0;break;
      }
      if(townShot && o.pressure==4){
        if(!f.shield && o.pulse_tick<21){f.stun=12;f.grounded=false;f.v.y=3.12f;}
        continue;
      }
      if(royal && o.pressure==1)continue;
      if(relicShot && o.pressure!=0){
        if(o.pressure==3 && o.pulse_tick<0){o.pulse_tick=0;o.v={};o.life=34;o.p.y=f.p.y+.52f;}
        continue;
      }
      if((o.kind==Object::Kind::Wave || o.kind==Object::Kind::Bloom) && s.profiles[o.source_profile].id=="f64" && !f.shield){
        f.ink_coat=std::min(100,int(f.ink_coat)+(o.kind==Object::Kind::Bloom?36:6));
        if(o.kind==Object::Kind::Bloom)o.touched|=uint8_t(1<<i);
      }
      if(o.kind==Object::Kind::Wave){
        if(s.profiles[o.source_profile].id=="f62" && !f.shield)f.stun=std::max(f.stun,17+int(o.pressure*24));
        o.life=0;break;
      }
      if(o.kind==Object::Kind::GrandWave || o.kind==Object::Kind::FlareWave){
        if(o.pulse_tick<0){
          o.pulse_tick=0;o.life=o.kind==Object::Kind::GrandWave?45:s.profiles[o.source_profile].id=="f61"?25:23;
          o.v={};f.stun=std::max(f.stun,10);
        }
        continue;
      }
      if(o.kind==Object::Kind::TrickCan || o.kind==Object::Kind::Clay){
        if(o.pulse_tick<0){
          o.v={};
          if(o.kind==Object::Kind::TrickCan)o.pulse_tick=0;
          else o.life=std::min(o.life,31);
        }
        continue;
      }
      if(o.kind==Object::Kind::Walker || o.kind==Object::Kind::Buggy){
        if(o.pulse_tick<0 && o.kind==Object::Kind::Walker){o.pulse_tick=0;o.v={};}
        continue;
      }
      if(o.kind==Object::Kind::Kindle || (o.kind==Object::Kind::Volt && o.pressure>=2)) {
        if(o.pulse_tick<0) {
          o.v={};o.pulse_tick=0;o.radius=.86f;
          o.life=o.kind==Object::Kind::Kindle?25:o.pressure==2?16:19;
        }
        continue;
      }
      if(o.kind==Object::Kind::Fruit && int(o.pressure)==6) f.stun=std::max(f.stun,40);
      if(o.kind==Object::Kind::Corona || o.kind==Object::Kind::Hydrant)continue;
      if(o.kind==Object::Kind::CutWave){o.life=0;break;}
      if(o.kind==Object::Kind::LobEgg){o.life=8;o.pulse_tick=1;o.v={};break;}
      if(o.kind==Object::Kind::PoundStar){o.life=0;break;}
      if(o.kind==Object::Kind::SolarComet){o.life=0;break;}
      if(o.kind==Object::Kind::SolarSeed)continue;
      if(o.kind>=Object::Kind::Prism) {
        if(o.kind==Object::Kind::Petal || o.kind==Object::Kind::Pillar || o.kind==Object::Kind::Drop) {
          if(o.pulse_tick<0) {
            o.pulse_tick=0;o.life=o.kind==Object::Kind::Drop?10:16;o.v={};o.radius=.83f;
          }
          continue;
        }
        o.life=0;break;
      }
      if(o.kind==Object::Kind::Chakram && !o.pressure) continue;
      if(o.kind==Object::Kind::EdgeWave || o.kind==Object::Kind::Gale || o.kind==Object::Kind::LightDisc || o.kind==Object::Kind::Chakram) {
        o.life=0;break;
      }
      if (o.kind==Object::Kind::ShotPut) {o.life=0;break;}
      if (o.kind==Object::Kind::WaterStar) {
        if (o.impact.damage>1 || f.shield) {o.life=0;break;}
        continue;
      }
      if (o.kind==Object::Kind::Jet) continue;
      if (o.kind==Object::Kind::Ember || o.kind==Object::Kind::FireArrow) { o.life=0; break; }
      if (o.kind==Object::Kind::ReturningArc || o.kind==Object::Kind::Bloom) continue;
      if (o.kind==Object::Kind::Pulse) {
        if(from_kit(s,o,"f03")){
          if(o.prop==3&&o.wait==2)o.v={-o.v.x*.55f,4.63f};
          if(o.prop==2||o.prop==3)continue;
        }
        if(from_kit(s,o,"f04e")&&o.prop==4){if(o.age<73){o.age=72;o.life=19;}continue;}
        if(o.prop==2&&skip_f34&&!f.shield&&!f.parry_pose)continue;
        if(from_kit(s,o,"f79")||from_kit(s,o,"f80")){
          if(o.prop==1){
            if(o.age<59&&!f.f79.flash&&!f.shield&&!f.parry_pose){f.v=o.v;f.p.x=o.p.x;f.stun=9;}
            continue;
          }
          if(o.prop==2){o.prop=5;o.life=2;break;}
          if(o.prop==4)continue;
        }
        if(from_kit(s,o,"f82")){
          if(o.prop==2&&o.wait<3&&!f.shield&&!f.parry_pose){f.stun=17;f.v={};f.launch={};f.v.x=s.fighters[o.owner].facing*6.6f;}
          if(o.prop==3&&!f.shield&&!f.parry_pose){f.f82.frozen=f.stun=33;f.v={};f.launch={};}
          if(o.prop==2)continue;
        }
        if(from_kit(s,o,"f39")&&o.prop==1){o.lock[i]=30;if(o.pinned)break;o.v.x*=-.51f;o.v.y=3.6f;break;}
        if(from_kit(s,o,"f42")){
          if((o.prop==1||o.prop==2)&&!f.shield&&!f.parry_pose)continue;
          if(o.prop==3){o.v={o.v.x*-.17f,2.6f};break;}
        }
        if((!o.overdrive&&!(o.prop==3&&from_kit(s,o,"f26"))) || f.shield || f.parry_pose) { o.life=0; break; }
        continue;
      }
      if (o.owner >= 0 && s.fighters[o.owner].profile == 1)
        for (auto& spark : s.objects) if (spark.owner == o.owner) spark.touched |= uint8_t(1 << i);
      if (o.slow || o.mark || o.owner < 0) o.life = 0;
    }
  }
  std::erase_if(s.objects, [](const Object& o) { return o.life <= 0; });
}
void hazards(State& s) {
  const auto& a = s.arenas[s.arena];
  const int phase = s.ticks % (a.hazard == 5 ? 600 : 720);
  if (phase == 1) cue(s, "hazard_warn");
  if (phase == 73) cue(s, "hazard_active");
  if (phase <= 72 || phase >= (a.hazard == 5 ? 163 : 109)) return;
  for (int i = 0; i < int(s.fighters.size()); i++) {
    auto& f = s.fighters[i];
    if (!active(f) || f.protection) continue;
    if (a.hazard == 9 && f.grounded && std::abs(f.p.x - (float(phase - 73) / 35 * 20 - 10)) < .75f &&
        !f.stun && hit(s, -1, i, a.hazard_impact, 1)) f.hazard_hit = true;
  }
}
}

void State::step(const std::array<Input, 8>& inputs) {
  if (screen == Screen::Loading) {
    if (--loading <= 0) screen = Screen::Match;
    return;
  }
  if (screen == Screen::Results) { if (results) --results; return; }
  if (screen != Screen::Match) return;
  if (countdown > 0) {
    if (countdown % 60 == 0) cue(*this, "count_tick");
    if (--countdown == 0) cue(*this, "live");
    return;
  }
  if (impact_time) --impact_time;
  if (shake) --shake;
  if (freeze > 0) {
    --freeze;

    for (int i = 0; i < int(fighters.size()); i++) {
      const auto& in = inputs[i];
      const auto& prev = fighters[i].prev;
      auto& hold = buffered[i];
      hold.jump |= fresh(in.jump,prev.jump);
      hold.attack |= fresh(in.attack,prev.attack);
      hold.special |= fresh(in.special,prev.special);
      hold.heavy |= fresh(in.heavy,prev.heavy);
      hold.grab |= fresh(in.grab,prev.grab);
      hold.signature |= fresh(in.signature,prev.signature);
    }
    return;
  }
  ++ticks;
  for (auto& f : fighters) f.ore.stun_was = f.stun;
  if (sudden >= 0) ++sudden; else ++elapsed;
  const auto& a = arenas[arena];
  auto floors = a.ground;
  if (on("soft_floors")) floors.insert(floors.end(), a.shelves.begin(), a.shelves.end());
  for(auto& f:fighters)if(profiles[f.profile].id=="f77")for(auto& t:f.bench.tiles)if(t.life && --t.life)
    floors.push_back({t.pos.x-.4f,t.pos.x+.4f,t.pos.y+.8f,t.pos.y+.8f});
  auto previous = floors;
  if (rules.hazards && on("hazards")) moving(a, ticks, floors), moving(a, ticks - 1, previous);
  for (int i = 0; i < int(fighters.size()); i++) {
    auto& f = fighters[i];
    if (f.stock <= 0) continue;
    if (f.revival > 0) {
      if (!--f.revival) spawn(*this, i, on("revival"));
      continue;
    }
    if(f.slow>0 && (ticks%3) && std::any_of(fighters.begin(),fighters.end(),[&](const Fighter& other){
      return profiles[other.profile].id=="f63" && enemy(other,f);
    })){
      --f.slow;continue;
    }
    Input action = inputs[i];
    const auto hold = buffered[i];
    action.jump |= hold.jump;
    action.attack |= hold.attack;
    action.special |= hold.special;
    action.heavy |= hold.heavy;
    action.grab |= hold.grab;
    action.signature |= hold.signature;
    buffered[i] = {};
    auto resources=f.uses;
    bool slowIntro=false;
    for(auto& actor:fighters)if(&actor!=&f&&profiles[actor.profile].id=="f41"&&actor.action==Action::Signature&&actor.frame<30)slowIntro=true;
    if(!slowIntro||ticks%3==0)    move_fighter(*this, i, action, floors, previous);
    if(profiles[f.profile].id=="f76")spring_inputs(f,action);
    if(profiles[f.profile].id=="f56")for(int slot=0;slot<5;++slot)if(resources[slot]>0 && !f.uses[slot]) {
      Object o{};o.kind=Object::Kind::Ruin;o.owner=i;o.source_profile=f.profile;
      o.p=f.p+glm::vec2(-.24f*f.facing,1.17f);o.v={-.7f*f.facing,2.48f};o.life=230;
      o.radius=.49f;o.pressure=float(slot);o.impact={slot?5.f:8.f,5,7,40};objects.push_back(o);
    }
    f.prev = action;
  }
  for (int i = 0; i < int(fighters.size()); i++) {
    auto& f = fighters[i];
    if (!active(f)) continue;
    if (f.caught >= 0) {
      glm::vec2 offset(.67f*f.facing,0);
      if(profiles[f.profile].starfloat && f.action==Action::Special && !f.variant)offset={.11f*f.facing,0};
      if(profiles[f.profile].id=="f27" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
        if(f.variant==1)offset={f.facing*(.69f-1.6f*u),.44f*std::sin(3.14159f*u)};
        if(f.variant==2)offset={f.facing*.44f,1.52f*std::sin(3.14159f*u)};
        if(f.variant==3)offset={f.facing*.3f,-.28f};
      }
      if(profiles[f.profile].id=="f23" && f.action==Action::Special)
        offset={f.facing*.74f,f.variant==2?.73f:.79f-.85f*std::clamp((f.frame-22)/8.f,0.f,1.f)};
      if(profiles[f.profile].id=="f15" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
        if(f.variant==1)offset={f.facing*(.69f-1.62f*u),.76f*std::sin(u*3.14159f)};
        if(f.variant==2)offset={f.facing*.38f,.97f*u};
      }
      if(profiles[f.profile].id=="f14"){
        if(f.action==Action::Special && f.variant==1)offset={f.facing*.73f,.91f-.82f*std::clamp((f.frame-26)/9.f,0.f,1.f)};
        if(f.action==Action::Throw){
          float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
          if(f.variant==1)offset={f.facing*(.69f-1.72f*u),1.24f*std::sin(u*3.14159f)};
          if(f.variant==2)offset={f.facing*.28f,1.49f+.12f*std::sin(f.frame*1.72f)};
          if(f.variant==3)offset={f.facing*.89f,-.17f*u};
        }
      }
      if(profiles[f.profile].id=="f13" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
        if(f.variant==1)offset={f.facing*(.69f-1.72f*u),.98f*std::sin(u*3.14159f)};
        if(f.variant==2)offset={f.facing*(.67f-.39f*u),1.38f*u};
        if(f.variant==3)offset={f.facing*.89f,-.17f*u};
      }
      if(profiles[f.profile].id=="f11"){
        if(f.action==Action::Special && f.variant==2)offset={f.facing*.61f,.58f};
        if(f.action==Action::Throw){
          float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
          if(f.variant==1)offset={f.facing*(.69f-1.72f*u),.98f*std::sin(u*3.14159f)};
          if(f.variant==2)offset={f.facing*(.67f-.39f*u),1.38f*u};
          if(f.variant==3)offset={f.facing*.89f,-.17f*u};
        }
      }
      if(profiles[f.profile].id=="f10" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
        if(f.variant==1)offset={f.facing*(.69f-1.72f*u),.98f*std::sin(u*3.14159f)};
        if(f.variant==2)offset={f.facing*(.67f-.39f*u),1.38f*u};
        if(f.variant==3)offset={f.facing*.89f,-.17f*u};
      }
      if(profiles[f.profile].id=="f08" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
        if(f.variant==1)offset={f.facing*(.69f-1.61f*u),.86f*std::sin(u*3.14159f)};
        if(f.variant==2)offset={f.facing*(.67f-.39f*u),1.02f*u};
        if(f.variant==3)offset={f.facing*.62f,-.21f*u};
      }
      if((profiles[f.profile].id=="f20" || profiles[f.profile].id=="f07") && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start-1),0.f,1.f);
        if(f.variant==1)offset={f.facing*(.69f-1.84f*u),1.12f*std::sin(u*3.14159f)};
        if(f.variant==2)offset={f.facing*(.67f-.42f*u),1.64f*u};
        if(f.variant==3)offset={f.facing*.56f,-.34f*std::min(1.f,u*3)};
      }
      if(profiles[f.profile].starfloat && f.action==Action::Throw && f.variant==2)offset={.49f*f.facing,.64f};
      if(profiles[f.profile].kong && f.option && (f.action==Action::Grab || f.action==Action::Throw)){
        float u=f.action==Action::Grab?0.f:std::min(1.f,f.frame/float(f.move.start));
        offset={f.facing*(.1f+u*(f.variant==1?-1.12f:f.variant==2?0.f:.91f)),1.55f+u*(f.variant==2?.55f:f.variant==3?-1.48f:-.61f)};
      }
      if(profiles[f.profile].mario && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        if(!f.variant)offset={f.facing*(.68f+.44f*u),.42f*std::sin(u*3.14f)};
        if(f.variant==1)offset={f.facing*1.07f*std::cos(u*9.425f),.47f+.32f*std::sin(u*3.14f)};
        if(f.variant==2)offset={f.facing*.4f,1.36f*u};
        if(f.variant==3)offset={f.facing*.83f,.72f*std::sin(u*3.14f)-.31f*u};
      }
      if(profiles[f.profile].id=="f78" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        if(!f.variant)offset={f.facing*(.72f+.46f*u),.21f*u};
        if(f.variant==1)offset={f.facing*(u<.57f?.94f:-1.02f),.65f*std::sin(3.14159f*u)};
        if(f.variant==2)offset={f.facing*.53f,1.44f*u};
        if(f.variant==3)offset={f.facing*.96f,.86f*std::sin(3.14f*u)-.26f*u};
      }
      if(profiles[f.profile].id=="f77" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        float y=std::sin(3.14159f*u);
        if(!f.variant)offset={f.facing*(.74f+.64f*u),.15f*y};
        if(f.variant==1)offset={f.facing*1.15f*std::cos(3.14159f*u),1.31f*y};
        if(f.variant==2)offset={f.facing*.72f,1.24f*u};
        if(f.variant==3)offset={f.facing*.95f,.31f*y-.18f*u};
      }
      if(profiles[f.profile].id=="f76" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        float y=std::sin(3.14159f*u);
        if(f.variant==0)offset={f.facing*(.67f+.42f*u),.36f*y};
        if(f.variant==1)offset={f.facing*.87f*std::cos(3.14159f*u),1.16f*y};
        if(f.variant==2)offset={f.facing*.64f,1.22f*u};
        if(f.variant==3)offset={f.facing*.81f,.68f*y-.24f*u};
      }
      if(profiles[f.profile].id=="f75" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        float y=std::sin(3.14159f*u);
        if(!f.variant)offset={f.facing*(.67f+.45f*u),.73f*u};
        if(f.variant==1)offset={f.facing*.92f*std::cos(3.14159f*u),.94f*y};
        if(f.variant==2)offset={f.facing*.52f,1.26f*u};
        if(f.variant==3)offset={f.facing*.84f,.67f*y-.24f*u};
      }
      if(profiles[f.profile].id=="f74" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        float y=std::sin(3.14159f*u);
        if(f.variant<2)offset={f.facing*.83f*std::cos((f.variant?1.f:2.f)*3.14159f*u),1.23f*y};
        if(f.variant==2)offset={f.facing*.68f,1.32f*u};
        if(f.variant==3)offset={f.facing*.75f,.74f*y-.33f*u};
      }
      if(profiles[f.profile].id=="f73" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        if(f.variant==0)offset={f.facing*(.67f+.51f*u),.53f*std::sin(2.2f*u)};
        if(f.variant==1)offset={f.facing*(.67f+.51f*u)*std::cos(9.425f*u),.38f*std::abs(std::sin(9.425f*u))};
        if(f.variant==2)offset={f.facing*(.67f-.25f*u),1.29f*u};
        if(f.variant==3)offset={f.facing*.82f,1.4f*std::sin(3.14159f*u)-.26f*u};
      }
      if(profiles[f.profile].id=="f72" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(std::max(1,f.move.start-1)),0.f,1.f);
        float lift=std::sin(u*3.14159f);
        if(!f.variant)offset={f.facing*(.67f-.42f*lift+.28f*u),.57f*lift+.2f*u};
        if(f.variant==1)offset={f.facing*(.67f+.26f*u)*std::cos(3.14159f*u),1.19f*lift+.31f*u};
        if(f.variant==2)offset={f.facing*(.67f-.43f*u),1.47f*u*u};
        if(f.variant==3)offset={f.facing*(.67f+.26f*u),.91f*lift-.35f*u*u};
      }
      if((profiles[f.profile].id=="f60" || profiles[f.profile].id=="f60e") && f.action==Action::Throw && f.variant<2){
        float u=std::clamp(f.frame/float(f.move.start),0.f,1.f);
        float reach=f.variant?.67f-1.36f*u:.67f-.78f*std::sin(3.14159f*u)+.12f*u;
        offset={reach*f.facing,.79f*std::sin(2.2f*u)};
        if(profiles[f.profile].id=="f60e" && f.variant){
          offset={.68f*f.facing*std::cos(3*std::numbers::pi_v<float>*u),.72f*std::abs(std::sin(3*std::numbers::pi_v<float>*u))};
        }
      }
      if(profiles[f.profile].id=="f63" && f.action==Action::Throw && f.variant==2){
        float u=std::clamp(f.frame/15.f,0.f,1.f);
        offset={f.facing*(.67f+.24f*u),1.43f*u*u};
      }
      if(profiles[f.profile].id=="f64" && f.action==Action::Throw){
        if(f.variant==2){
          float u=std::clamp((f.frame-6)/9.f,0.f,1.f);
          offset={f.facing*(.67f-.59f*u),u*1.03f};
        }
        if(f.variant==3)offset={f.facing*(.67f-.019f*std::min(18,f.frame)),0};
        if(f.variant==1)offset={.67f*f.facing*std::cos(f.frame*.193f),.62f*std::sin(f.frame*.193f)};
      }
      if(profiles[f.profile].id=="f71" && f.action==Action::Throw){
        float u=f.frame/float(f.move.start);
        offset={f.facing*(f.variant==1?.65f-1.52f*u:.76f),f.variant==2?u*1.25f:f.variant==3?-.21f*u:.37f*std::sin(3.14159f*u)};
      }
      if(profiles[f.profile].id=="f70" && f.action==Action::Throw){
        float u=f.frame/float(f.move.start);
        offset={f.facing*(f.variant==1?.65f-1.53f*u:.75f),f.variant==2?u*1.37f:f.variant==3?-.22f*u:.48f*std::sin(3.14159f*u)};
      }
      if(profiles[f.profile].id=="f69"){
        if(f.action==Action::Special && f.variant==1){
          float t=std::clamp((f.frame-f.slope)/34.f,0.f,1.f);
          offset={f.facing*(.7f-3.26f*std::sin(3.14159f*t)),.21f*std::sin(6.28318f*t)};
        }
        if(f.action==Action::Throw){
          float t=std::clamp(f.frame/float(f.move.start),0.f,1.f);
          if(f.variant==0)offset={f.facing*1.22f*std::cos(6.28318f*t),.45f};
          if(f.variant==1)offset={f.facing*.93f*std::cos(3.14159f*t),1.52f*std::sin(3.14159f*t)};
          if(f.variant==2)offset={f.facing*.56f,1.31f*t};
          if(f.variant==3)offset={f.facing*.83f,1.11f*std::sin(3.14159f*t)};
        }
      }
      if(profiles[f.profile].id=="f68"){
        if(f.action==Action::Special && f.variant==1)offset={f.facing*std::max(.66f,f.halo_target.x),.2f};
        if(f.action==Action::Throw){
          float u=std::clamp(f.frame/float(f.move.start),0.f,1.f);
          if(f.variant==2)offset={.55f*f.facing,1.29f*u};
          if(f.variant==1)offset={.77f*f.facing*std::cos(u*3.14f),.59f*std::sin(u*3.14f)};
          if(f.variant==3)offset={.8f*f.facing,-.24f*u};
        }
      }
      if(profiles[f.profile].id=="f67"){
        if(f.action==Action::Special)offset={.88f*f.facing,.41f};
        if(f.action==Action::Throw){
          float u=std::clamp(f.frame/float(f.move.start),0.f,1.f);
          if(f.variant==1)offset={f.facing*.98f*std::cos(3.14f*u),.66f*std::sin(3.14f*u)};
          if(f.variant==2)offset={f.facing*(.7f-.87f*u),u*1.52f};
          if(f.variant==3)offset={f.facing*.98f,1.22f*std::sin(3.14f*u)-.36f*u};
        }
      }
      if(profiles[f.profile].relic() && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start),0.f,1.f);
        if(f.variant==2)offset={f.facing*(.7f-.42f*u),1.68f*u};
        if(f.variant==3)offset={f.facing*(.7f+.23f*u),.63f*std::sin(u*3.14f)-.26f*u};
        if(f.variant==1)offset={f.facing*.79f*std::cos(u*3.14f),.71f*std::sin(u*3.14f)};
      }
      if(profiles[f.profile].id=="f65" && f.action==Action::Throw){
        float u=std::clamp(f.frame/float(f.move.start),0.f,1.f);
        if(f.variant==2)offset={f.facing*(.71f-.96f*std::min(1.f,u*1.4f)),1.49f*std::min(1.f,u*1.4f)+.42f*std::max(0.f,4*u-3)};
        if(f.variant==3)offset={f.facing*(.69f+.38f*u),.92f*std::sin(3.14159f*u)-.26f*u};
        if(f.variant==1)offset={f.facing*.75f*std::cos(3.14159f*u),.9f*std::sin(3.14159f*u)};
      }
      if(profiles[f.profile].id=="f65" && f.action==Action::Special)offset={f.facing*.78f,.03f};
      const auto& holder=profiles[f.profile].id;
      if(holder=="f09"&&f.action==Action::Throw){
        float phase=std::clamp(float(f.frame)/f.move.start,0.f,1.f);
        if(f.variant==0||f.variant==1)offset={(f.variant?1.f-2*phase:1.f)*f.facing*.87f,1.64f*std::sin(phase*3.14159f)};
        else if(f.variant==2)offset={.5f*f.facing,phase*1.57f};
        else offset={.68f*f.facing,std::max(0.f,1.35f*std::sin(f.frame*3.14159f/18))};
      }
      if(holder=="f24"&&f.action==Action::Special)offset.y+=.94f*std::sin(3.14159f*(f.frame-10)/29.f);
      if(holder=="f26"&&f.action==Action::Throw){
        float t=float(f.frame)/f.move.start;
        offset={f.facing*.61f*std::cos(t*12.56637f),std::abs(std::sin(t*6.283185f))*1.23f};
      }
      if(holder=="f39"&&f.action==Action::Special)offset.x=.05f*f.facing;
      if((holder=="f79"||holder=="f80")&&f.action==Action::Throw&&f.variant==2)offset.y=.15f*f.frame;
      if(holder=="f81"&&f.action==Action::Special&&f.f81.phase==1)offset={.46f*f.facing,.88f*std::sin(f.frame*.12f)};
      fighters[f.caught].p=f.p+offset;
    }
    if(profiles[f.profile].id=="f76")spring_contacts(*this,i);
    melee(*this, i);
  }
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].id=="f78")celestial_step(*this,i);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].id=="f77")workshop_step(*this,i,floors,inputs);
  fx.source = FxFrom::Projectile;
  objects_step(*this, floors);
  fx.source = FxFrom::Melee;
  swing_cues(*this);
  cth_tick(*this);
  lim_tick(*this);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].id=="c_orehagora")ore_after(*this,i,floors,previous);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].id=="c_ctho")cth_after(*this,i,floors,previous);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].id=="c_ladylimee")lim_after(*this,i,floors,previous);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].lean_window())teq_after(*this,i);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].scarf_pin())boni_after(*this,i);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].companion())pvs_after(*this,i);
  for(int i=0;i<int(fighters.size());++i)if(profiles[fighters[i].profile].fortune)kei_after(*this,i);else if(profiles[fighters[i].profile].bee)bee_after(*this,i);else if(profiles[fighters[i].profile].tiger)tiger_after(*this,i);
  if (rules.hazards && on("hazards") && (a.hazard == 5 || a.hazard == 9) && sudden < 0) hazards(*this);
  if (rules.items && on("pickups") && sudden < 0) {
    if (ticks % 1800 == 0) {
      cell = {0, (a.id=="sunbell"?a.shelves.front().y:ground_at(a,0)) + .65f};
      cell_live = true; cue(*this, "cell");
    }
    if (cell_live) for (auto& f : fighters) {
      if (!active(f) || glm::distance(f.p + glm::vec2(0,.65f), cell) > .83f) continue;
      cell_live = false; f.meter = 100; cue(*this, "cell_pick"); break;
    }
  }
  fx_tick(*this);
  float side = a.horizontal, top = a.ceiling, bottom = a.bottom;
  if (sudden >= 0) {
    const float progress = std::clamp((sudden - 120) / 1680.f, 0.f, 1.f);
    side = glm::mix(side, 1.1f, progress);
    top = glm::mix(top, 2.8f, progress);
    bottom = glm::mix(bottom, -1.f, progress);
    if (sudden >= 840 && sudden % 25 == 0) {
      Object scrap{};
      scrap.owner = -1; scrap.p = {float(int(random(*this) % 1001) - 500) * side / 550, top - .1f};
      scrap.v = {0, -13}; scrap.life = 110; scrap.impact = scrap_impact; scrap.radius = .9f;
      objects.push_back(scrap);
      cue(*this, "tie_scrap");
    }
  }
  tie_width = side;
  std::vector<int> eliminated;
  if (on("blast")) for (int i = 0; i < int(fighters.size()); i++) {
    auto& f = fighters[i];
    if(f.banished){f.banished=false;f.p.y=bottom-2;}
    bool climax=false;
    if(f.attacker>=0 && f.damage_at==ticks && f.percent>=100){
      const auto& caster=fighters[f.attacker];
      climax=profiles[caster.profile].id=="f63" && caster.action==Action::Signature &&
          caster.chain_target==i && caster.frame==caster.move.start+55;
    }
    if(f.attacker>=0 && f.damage_at==ticks && f.percent>=100){
      const auto& caster=fighters[f.attacker];
      if(profiles[caster.profile].id=="f65" && caster.action==Action::Signature &&
         caster.frame==caster.move.start+60 && (caster.power&(1<<i)))climax=true;
    }
    if (!active(f) || (!climax && f.p.x < side && f.p.x > -side && f.p.y < top && f.p.y > bottom)) continue;
    if (sudden >= 0 && f.protection > 0 && sudden < 120) continue;
    release_grab(*this, i);
    if(profiles[f.profile].id=="c_ladylimee")lim_reset(*this,i);
    if(profiles[f.profile].lean_window())teq_reset(*this,i);
    if(profiles[f.profile].scarf_pin())boni_reset(*this,i);
    if(profiles[f.profile].companion())pvs_reset(*this,i);
    if(profiles[f.profile].tiger){f.tiger={};f.pvs={};f.kei={};}
    if(profiles[f.profile].bee){f.bee={};f.kei={};}
    if(profiles[f.profile].fortune)kei_reset(*this,i);
    if (!on("stock")) {
      spawn(*this,i,false);
      continue;
    }
    --f.stock;
    eliminated.push_back(f.team);
    const bool credited = f.attacker >= 0 && ticks-f.damage_at < 360 && fighters[f.attacker].team != f.team;
    const int boundary = f.p.x <= -side ? -1 : f.p.x >= side ? 1 : f.p.y >= top ? 2 : -2;
    losses.push_back({ticks,i,credited ? f.attacker : -1,boundary,f.percent});
    if (credited) ++fighters[f.attacker].ko;
    else ++f.falls;
    if(profiles[f.profile].starfloat || profiles[f.profile].kong || profiles[f.profile].id=="f04")f.stored_light=0;
    if(profiles[f.profile].id=="f70")f.stored_light=0;
    if(profiles[f.profile].id=="f69"){f.revenge_ticks=0;f.revenge=1;}
    if(profiles[f.profile].id=="f45" || profiles[f.profile].id=="f68")f.stored_light=0;
    if(profiles[f.profile].id=="f16")f.stored_light=0;
    if(profiles[f.profile].id=="f63"){f.art_time=f.skid=f.stored_light=0;f.chain_target=-1;}
    if(profiles[f.profile].id=="f61"){f.halo_target.x=0;f.art_time=0;}
    f.helpless=false;if(profiles[f.profile].id=="f44")f.recovered=false;f.revival = 61; f.stand = f.hang = 0; f.meter = 0; f.f47.sun=f.f47.breathing=f.f47.fatigue=f.f47.buried=f.f47.headerWait=0;f.f47.headerLift=false; f.f49.power=0;f.f49.power_age=f.f49.techWindow=f.f49.prone=0; f.fall = 36;
    cue(*this, "ko");
    voice(*this, profiles[f.profile].id + "_ko");
    if (f.stock == 1) cue(*this, "final_stock");
  }
  std::vector<int> living;
  for (const auto& f : fighters) if (f.stock && std::find(living.begin(), living.end(), f.team) == living.end()) living.push_back(f.team);
  if (on("stock") && !eliminated.empty() && living.size() <= 1) {
    if (living.size() == 1) finish(*this, living.front());
    else {
      std::sort(eliminated.begin(), eliminated.end());
      eliminated.erase(std::unique(eliminated.begin(), eliminated.end()), eliminated.end());
      if (on("tiebreak") && eliminated.size() > 1) tiebreak(*this, eliminated);
      else finish(*this, -1);
    }
  } else if (on("time_limit") && sudden < 0 && elapsed >= rules.minutes * 3600) {
    cue(*this, "time_end");
    auto timed = leaders(*this);
    if (timed.size() == 1) finish(*this, timed.front());
    else if (on("tiebreak") && timed.size() > 1) tiebreak(*this, timed);
    else finish(*this, -1);
  }
  if(screen==Screen::Results||screen==Screen::Title)cth_end(*this);
  if(screen==Screen::Results||screen==Screen::Title)lim_end(*this);
  if(screen==Screen::Results||screen==Screen::Title)teq_end(*this);
  if(screen==Screen::Results||screen==Screen::Title)boni_end(*this);
  if(screen==Screen::Results||screen==Screen::Title)pvs_end(*this);
  if(screen==Screen::Results||screen==Screen::Title)kei_end(*this);
}

Input State::bot(int seat) {
  const auto& f = fighters[seat];
  if (!active(f)) return {};
  const auto& arena_def = arenas[arena];
  const auto& profile = profiles[f.profile];
  if (f.action==Action::Special && ((profile.custom() && profile.windup==f.variant) || ((profile.kong || profile.armored()) && f.variant==0)) && f.charge<4*f.level) {
    Input hold{};
    hold.special=true;
    return hold;
  }
  const float edge = arena_def.ground.back().right;
  const bool near_edge = std::abs(f.p.x) > edge-.35f || f.grounded && std::abs(f.p.x+f.v.x*.13f)>edge-.25f;
  if(profile.id=="c_orehagora"){Input back;if(ore_recover(*this,seat,back))return back;}
  if(profile.id=="c_ctho"){Input back;if(cth_recover(*this,seat,back))return back;}
  if(profile.id=="c_ladylimee"){Input back;if(lim_recover(*this,seat,back))return back;}
  if(profile.lean_window()){Input back;if(teq_recover(*this,seat,back))return back;}
  if(profile.scarf_pin()){Input back;if(boni_recover(*this,seat,back))return back;}
  if(profile.companion()){Input back;if(pvs_recover(*this,seat,back))return back;}
  if(profile.fortune||profile.bee||profile.tiger){Input back;if(kei_recover(*this,seat,back))return back;}
  if (near_edge || f.p.y < -.65f || f.hang) {
    Input in;
    // Two grounded opponents can both enter the lip guard and dash against
    // one another forever. Contest that space without steering offstage.
    // Leave aerial recovery and empty-ledged returns alone.
    if (near_edge && f.grounded && !f.hang && f.action==Action::Neutral &&
        !f.stun && f.held_by<0 && f.p.y>=-.65f) {
      for (const auto& other : fighters) {
        if (!enemy(f,other) || other.stand || !other.grounded ||
            std::abs(other.p.y-f.p.y)>.6f || std::abs(other.p.x-f.p.x)>1.35f) continue;
        const float dx=other.p.x-f.p.x;
        if (dx*f.facing<-.08f) {
          in.x=dx<0?-1:1;
          in.walk=true;
        } else if (other.shield && std::abs(dx)<1.f) {
          in.grab=!f.prev.grab;
        } else if (other.percent>=75 || std::abs(dx)>1.f) {
          in.heavy=!f.prev.heavy;
        } else {
          in.attack=!f.prev.attack;
        }
        return in;
      }
    }
    in.x = f.p.x > 0 ? -1 : 1;
    if (arena_def.id=="sunbell" && std::abs(f.p.x)<edge*.5f)
      in.x=f.hang?-f.hang:(f.p.x>=0?1:-1);
    const float lip=arena_def.id=="crucible" ? (f.p.x<0 ? arena_def.ground.front().y : arena_def.ground.back().end_y) : 0.f;
    const bool low = f.p.y < lip-.58f;
    const int react = f.level <= 3 ? 31-4*f.level : f.level <= 6 ? 21-2*f.level : 14-f.level;
    const bool willing = f.offstage>=react || f.hang;
    in.jump = !f.prev.jump && (f.hang || willing && low && f.v.y < -.9f && f.air_jumps);
    if (!in.jump && willing && !f.hang && low && f.v.y < -.4f && !f.recovered) in.y = 1, in.special = !f.prev.special;
    return in;
  }
  float best = std::numeric_limits<float>::max();
  int target = -1;
  for (int i = 0; i < int(fighters.size()); ++i) {
    const auto& b = fighters[i];
    if (!enemy(f, b) || b.stand) continue;
    float score = glm::distance(f.p, b.p);
    if (score < best) best = score, target = i;
  }
  if (target < 0) return {};
  auto& decision = decisions[seat];
  if (profile.mario && f.level>=5 && f.action==Action::Neutral && !f.stun && !f.prev.special) {
    for (const auto& object:objects) {
      if (object.kind!=Object::Kind::Ember || object.owner<0 || fighters[object.owner].team==f.team) continue;
      const auto dx=object.p.x-f.p.x;
      if (dx*object.v.x>=0 || std::abs(dx)<1.6f || std::abs(dx)>2.4f ||
          std::abs(object.p.y-f.p.y-.8f)>.87f) continue;
      Input reflect;
      reflect.x=dx<0?-1:1; reflect.special=true;
      return reflect;
    }
  }
  decision.jump = decision.attack = decision.special = decision.grab = decision.signature = false;
  const auto& b = fighters[target];
  if (arena_def.id=="sunbell" && f.grounded && f.p.y<.1f &&
      std::abs(f.p.x)<1.92f && f.p.x*b.p.x<=0 && !f.prev.jump) {
    decision={};
    decision.x=f.p.x<0?1:-1;
    decision.jump=true;
    return decision;
  }
  int wait = f.level <= 3 ? 32 - 3 * f.level : f.level <= 6 ? 22 - 2 * f.level : 17 - f.level;
  if ((ticks + seat * 7) % wait) return decision;
  const glm::vec2 gap = b.p - f.p;
  const int side = gap.x < 0 ? -1 : 1;
  decision = {};
  decision.x = side;
  if (std::abs(gap.x) < .20f) decision.x = f.facing;
  decision.y = gap.y > 1.35f ? 1 : gap.y < -1.65f ? -1 : 0;
  const int roll = int(random(*this) % 100u);
  if(profile.id=="c_orehagora"&&ore_bot(*this,seat,target,roll,decision))return decision;
  if(profile.id=="c_ctho"&&cth_bot(*this,seat,target,roll,decision))return decision;
  if(profile.id=="c_ladylimee"&&lim_bot(*this,seat,target,roll,decision))return decision;
  if(profile.lean_window()&&teq_bot(*this,seat,target,roll,decision))return decision;
  if(profile.scarf_pin()&&boni_bot(*this,seat,target,roll,decision))return decision;
  if(profile.companion()&&pvs_bot(*this,seat,target,roll,decision))return decision;
  if(profile.tiger&&tiger_bot(*this,seat,target,roll,decision))return decision;
  if(profile.bee&&bee_bot(*this,seat,target,roll,decision))return decision;
  if(profile.fortune&&kei_bot(*this,seat,target,roll,decision))return decision;
  if (decision.y > 0 && !f.prev.jump && (f.grounded || f.air_jumps && f.v.y < .5f)) decision.jump = true;
  if (decision.y < 0 && f.grounded && f.p.y > .7f) decision.jump = true;
  if (b.action != Action::Neutral && b.frame > 0 && b.frame < b.move.start + b.move.active &&
      best < 2.25f && roll < 18 + 6 * f.level && f.grounded) {
    decision.shield = true; decision.x = 0; return decision;
  }
  if (best < 1.26f && b.shield && f.level >= 4) decision.grab = !f.prev.grab;
  else if (f.meter >= 100 && best < (profile.kong?1.26f:profile.specials[0].reach * 1.4f)) decision.signature = !f.prev.signature;
  else if (profile.custom() && best<profile.specials[3].reach && roll<21) {
    decision.x=0; decision.y=-1; decision.special=!f.prev.special;
  } else if (profile.custom() && best<profile.specials[0].reach+.15f && roll<41) {
    decision.x=decision.y=0; decision.special=!f.prev.special;
  } else if (profile.custom() && best>1.47f && best<2.55f && roll<27 && std::abs(f.p.x)<edge*.66f) {
    decision.x=side; decision.y=0; decision.special=!f.prev.special;
  } else if (profile.starfloat && best<1.22f && roll<21) {
    decision.x=0; decision.y=-1; decision.special=!f.prev.special;
  } else if (profile.starfloat && best>1.22f && best<2.05f && roll<39) {
    decision.x=decision.y=0; decision.special=!f.prev.special;
  } else if (profile.starfloat && best>=2.05f && best<3.2f && roll<20 && std::abs(f.p.x)<edge*.62f) {
    decision.x=side; decision.y=0; decision.special=!f.prev.special;
  } else if (profile.flutter && best<1.4f && roll<19) {
    decision.x=0; decision.y=-1; decision.special=!f.prev.special;
  } else if (profile.flutter && best>1.4f && best<2.15f && roll<38) {
    decision.x=decision.y=0; decision.special=!f.prev.special;
  } else if (profile.flutter && best>2.15f && best<3.5f && roll<21 && std::abs(f.p.x)<edge*.62f) {
    decision.x=side; decision.y=0; decision.special=!f.prev.special;
  } else if (profile.armored() && best<1.15f && roll<15 && std::abs(f.p.x)<edge*.69f) {
    decision.x=0; decision.y=-1; decision.special=!f.prev.special;
  } else if (profile.pulse_kit() && best>1.1f && best<2.2f && roll<28) {
    decision.x=side; decision.y=0; decision.special=!f.prev.special;
  } else if (profile.kong && best<2.05f && b.grounded && f.grounded && roll<17) {
    decision.x=0; decision.y=-1; decision.special=!f.prev.special;
  } else if (profile.kong && best<2.4f && roll<29) {
    decision.x=side; decision.y=0; decision.special=!f.prev.special;
  } else if (profile.kong && best<1.6f && roll<42) {
    decision.x=decision.y=0; decision.special=!f.prev.special;
  } else if (profile.mario && best<1.65f && roll<16) {
    decision.x=side; decision.y=0; decision.special=!f.prev.special;
  } else if (profile.mario && best>1.75f && best<3.2f && roll<22 && std::abs(b.p.x)>edge*.65f) {
    decision.x=0; decision.y=-1; decision.special=!f.prev.special;
  } else if (best < 1.75f) {
    decision.heavy = f.grounded && roll < (b.percent >= 75 ? 76 : 40) + f.level * 2;
    decision.attack = !decision.heavy && !f.prev.attack;
    if (!decision.heavy && std::abs(gap.x) < .6f && b.percent < 50) decision.x = 0;
  } else if (best < profile.specials[0].reach + .16f && roll < 20 + f.level * 4) {
    decision.x = decision.y = 0;
    decision.special = !f.prev.special;
  }
  return decision;
}
}

namespace PlatformFight {
void pvs_hurt(State& s,int k,float dmg,int dir){pvs_damage(s,k,dmg,dir);}
namespace {
#include "platform_fight_check_timing.inc"
#include "platform_fight_check_state.inc"
#include "platform_fight_check_effect.inc"
}
int checks(const Json& rec) {
  int failures=0;
  auto check=[&](bool yes,const char* name){
    std::printf("%s %s\n",yes?"PASS":"FAIL",name);
    failures+=!yes;
  };
  auto s=make(rec);
  check(bool(s),"staged record opens");
  if (!s) return failures;
  check(!make({{"versus",{{"foe","legacy"}}}}),"legacy branches leave platform fighter absent");
  const bool solo = s->profiles.size()==1 && s->profiles.front().id=="f01" && s->profiles.front().name=="Mario";
  std::vector<std::string> base_ids;
  try {
    const Json data=read_json(res_path(rec.at("versus").at("platform").at("data").get<std::string>()));
    for (const auto& v : data.at("fighters")) base_ids.push_back(v.at("id").get<std::string>());
  } catch (const Json::exception&) {
    base_ids.clear();
  }
  auto roster_count=[&](const std::string& id){
    return std::count_if(s->profiles.begin(),s->profiles.end(),[&](const Profile& p){return p.id==id;});
  };
  const size_t customs=s->profiles.size()>base_ids.size()?s->profiles.size()-base_ids.size():0;
  size_t carded=0;
  for (size_t i=base_ids.size();i<s->profiles.size();++i)
    carded+=std::any_of(s->custom_roster.begin(),s->custom_roster.end(),[&](const auto& e){return e.profile==int(i);});
  const bool full_roster = base_ids.size()==89 && carded==customs &&
    std::all_of(s->custom_roster.begin(),s->custom_roster.end(),[&](const auto& e){return e.profile>=0 && e.profile<int(s->profiles.size());}) &&
    std::all_of(s->profiles.begin(),s->profiles.end(),[&](const Profile& p){return roster_count(p.id)==1;}) &&
    std::all_of(base_ids.begin(),base_ids.end(),[&](const std::string& id){return roster_count(id)==1;});
  std::printf("ROSTER base=%zu profiles=%zu custom=%zu carded=%zu\n",base_ids.size(),s->profiles.size(),customs,carded);
  check((solo || full_roster) && (s->arenas.size()==10 || s->arenas.size()==8),"active fighters and arena data");
  s->start();
  for(int frame=0;frame<252;frame++) s->step({});
  check(s->screen==Screen::Match && !s->countdown && s->fighters.size()==2,"native setup enters live two-seat match");
  const auto y=s->fighters[0].p.y;
  std::array<Input,8> in{};
  in[0].jump=true;
  for(int f=0;f<27;f++) s->step(in);
  check(s->fighters[0].p.y-y>=2.2f,"ground jump reach");
  in[0].jump=false; s->step(in); in[0].jump=true; s->step(in);
  check(s->fighters[0].v.y>9.f && !s->fighters[0].air_jumps,"air jump clears downward speed and spends quota");
  s->freeze=7;
  const auto position=s->fighters[0].p;
  s->screen=Screen::Paused;
  for (int i=0;i<60;i++) s->step({});
  check(s->freeze==7 && position==s->fighters[0].p, "pausing preserves hitstop and position");
  s->screen=Screen::Match;
  s->freeze=0;
  const char* bound_checks[]{"right blast takes exactly one stock","left blast takes exactly one stock",
                            "ceiling blast takes exactly one stock","bottom blast takes exactly one stock"};
  for (int side=0;side<4;side++) {
    auto& f=s->fighters[0];
    f.stock=3; f.revival=0;
    const auto& a=s->arenas[0];
    f.p=side==0?glm::vec2(a.horizontal+.5f,0):side==1?glm::vec2(-a.horizontal-.5f,0):side==2?glm::vec2(0,a.ceiling+.5f):glm::vec2(0,a.bottom-.5f);
    s->step({});
    check(f.stock==2 && f.revival>0,bound_checks[side]);
  }
  for (int i=0;i<62;i++) s->step({});
  check(s->fighters[0].stock==2 && s->fighters[0].stand>0 && s->fighters[0].percent==0,"revival returns at zero percent");
  s->elapsed=s->rules.minutes*3600-1;
  s->step({});
  check(s->screen==Screen::Results && s->winner==1,"sole time leader wins");
  s->start(); for(int i=0;i<252;i++) s->step({});
  s->elapsed=s->rules.minutes*3600-1;
  s->step({});
  check(s->sudden==0 && s->fighters[0].stock==1 && s->fighters[1].percent==300,"tied time leaders enter a one-stock tiebreak");
  s->flags["launch"]=false;
  s->flags["stock"]=false;
  s->flags["shield"]=false;
  check(!s->on("percent") && !s->on("revival") && !s->on("tiebreak") && !s->on("parry"),"parent switches remove dependent features");
  s->flags=rec["versus"]["platform"]["features"];
  auto prime=[&] {
    s->start();
    s->screen=Screen::Match;
    s->countdown=0;
  };
  if (s->profiles.front().mario) {
    const int opponent_choice=s->choices[1];
    auto reset_pair=[&] {
      s->choices[0]=s->choices[1]=0;
      prime();
      s->fighters[0].p={-1.5f,0};
      s->fighters[1].p={1.5f,0};
    };
    reset_pair();
    auto& jump=s->fighters[0];
    jump.grounded=false;
    Input back; back.attack=true; back.x=-1;
    move_fighter(*s,0,back,{}, {});
    check(jump.action==Action::Air && jump.variant==2 && jump.facing==1,"Mario backward aerial preserves facing");
    reset_pair();
    auto& recovery=s->fighters[0];
    Input up; up.special=true; up.y=1;
    start_attack(*s,recovery,s->profiles[0],up);
    special(*s,recovery,0);
    clear_move(recovery);
    start_attack(*s,recovery,s->profiles[0],up);
    check(recovery.action==Action::Neutral && recovery.recovered,"Mario cannot repeat recovery in mid-air");
    reset_pair();
    auto& caster=s->fighters[0];
    Input neutral; neutral.special=true;
    start_attack(*s,caster,s->profiles[0],neutral);
    special(*s,caster,0);
    const std::vector<Surface> flat={{-9,9,0,0}};
    for(int frame=0;frame<14;frame++) objects_step(*s,flat);
    check(s->objects.size()==1 && s->objects.front().v.y>0 && s->objects.front().p.y>=.13f,
          "Mario ember bounces on a playing surface");
    auto& defender=s->fighters[1];
    Input side; side.special=true; side.x=-1;
    start_attack(*s,defender,s->profiles[0],side);
    defender.frame=defender.move.start;
    objects_step(*s,flat);
    check(s->objects.size()==1 && s->objects.front().owner==1 && s->objects.front().v.x<0,
          "Mario cape reverses the ember and changes ownership");
    for(int frame=0;frame<26;frame++) objects_step(*s,flat);
    check(caster.percent>0 && defender.percent==0 && s->objects.empty(),"Mario reflected ember hits original caster once");
    reset_pair();
    std::array<Input,8> stream{};
    stream[0].y=-1;stream[0].special=true;
    for(int frame=0;frame<46;++frame) s->step(stream);
    check(s->objects.empty() && s->fighters[0].charge==32,"Mario pump remains primed during hold");
    s->step({});
    check(s->objects.size()==1 && s->objects[0].kind==Object::Kind::Spray && s->objects[0].pressure>.65f,
          "Mario pump emits charged water on release");
    for(int frame=0;frame<20;++frame) s->step({});
    check(s->fighters[1].p.x>1.7f && s->fighters[1].percent==0,"Mario spray pushes without damage");
    reset_pair();
    s->fighters[1].p={.5f,0};
    stream[0].y=0;
    const Move ember=s->profiles[0].specials[0];
    const int hold=ember.start+2*ember.total+10;
    int casts=0;
    for(int frame=0;frame<hold;++frame) {
      const auto before=s->objects.size();
      s->step(stream);
      casts+=s->objects.size()>before;
    }
    std::printf("MARIO neutral hold casts=%d percent=%.2f data_damage=%.2f\n",casts,s->fighters[1].percent,ember.impact.damage);
    check(ember.total>0 && casts==1 && s->fighters[1].percent==5.f,
          "Mario held neutral special does not fire multiple times (one ember, authored 5 damage override)");
    s->choices[1]=opponent_choice;
  }
  const int case_opponent=s->choices[1];
  const auto case_rules=s->rules;
  const auto case_flags=s->flags;
  const auto case_arena=s->arena;
  int case_types[5]{};
  for (int fighter=0;fighter<int(s->profiles.size());fighter++) {
    for (int direction=0;direction<4;direction++) {
      const auto& kit=s->profiles[fighter];
      auto me=[&]()->Fighter&{return s->fighters[0];};
      const SpecialTimingRow* row=special_timing_row(kit.id,direction);
      Move expected{};
      auto setup=[&] {
        s->choices[0]=fighter;
        s->choices[1]=case_opponent;
        prime();
        Input command;
        command.special=true;
        if(direction==1) command.x=1;
        if(direction==2) command.y=1;
        if(direction==3) command.y=-1;
        expected=kit.specials[direction];
        if(kit.customizable && s->fighters[0].selection[direction]) expected=kit.options[direction][s->fighters[0].selection[direction]-1];
        if(row) {
          expected.start=row->start;
          expected.active=row->active;
          expected.total=row->total;
        }
        start_attack(*s,s->fighters[0],kit,command);
        auto& foe=s->fighters[1];
        foe.p=s->fighters[0].p+glm::vec2(s->fighters[0].facing*std::clamp(expected.reach*.7f,.6f,1.4f),0.f);
        foe.v={};
        foe.facing=-s->fighters[0].facing;
      };
      setup();
      const bool timing=me().action==Action::Special && me().variant==direction && expected.total>0 &&
                        me().move.start==expected.start && me().move.active==expected.active && me().move.total==expected.total;
      const int window_end=expected.start+std::max(expected.active,1)+1;
      const glm::vec2 home=me().p;
      int spawn_at=-1,hit_at=-1,move_at=-1,spawned=0;
      bool foreign=false,backward=false,recovered=false;
      float rise=0;
      for(int tick=0;tick<expected.total+120 && me().action==Action::Special && me().variant==direction;tick++) {
        const int frame=me().frame;
        const auto count=s->objects.size();
        s->step({});
        const auto& f=me();
        const int at=f.action==Action::Special?f.frame:frame+1;
        const auto& foe=s->fighters[1];
        if(s->objects.size()>count) {
          if(spawn_at<0) spawn_at=at;
          for(size_t k=count;k<s->objects.size();k++) {
            ++spawned;
            foreign=foreign || s->objects[k].owner!=0;
            backward=backward || s->objects[k].v.x*f.facing<-.1f;
          }
        }
        if(hit_at<0 && (foe.percent>0 || foe.stun>0 || glm::length(foe.launch)>0)) hit_at=at;
        if(move_at<0 && (glm::length(f.v)>1.f || glm::length(f.p-home)>.25f)) move_at=at;
        rise=std::max(rise,f.v.y);
        recovered=recovered || f.recovered;
      }
      int type=spawn_at>=0?0:hit_at>=0?1:move_at>=0?2:4;
      bool effect=false;
      if(type==0) effect=!foreign && !backward && spawn_at>=expected.start && spawn_at<=window_end;
      if(type==1) effect=hit_at>=expected.start && hit_at<=window_end;
      if(type==2) effect=move_at>=expected.start-1 && move_at<=expected.total+1;
      if(type==4) {
        setup();
        const int probe_frame=expected.start+std::max(expected.active,1)/2;
        for(int tick=0;tick<expected.total+120 && me().action==Action::Special && me().frame<probe_frame;tick++) s->step({});
        const bool inside=me().action==Action::Special && me().variant==direction && me().frame>=expected.start;
        const float taken=me().percent;
        hit(*s,1,0,{8,6,10,40},me().p.x<s->fighters[1].p.x?-1:1,Action::Jab);
        const bool guarded=inside && me().percent==taken;
        for(int tick=0;tick<30;tick++) s->step({});
        if(guarded) {
          type=3;
          effect=true;
          const bool retaliated=s->fighters[1].percent>0 || s->fighters[1].stun>0;
          std::printf("SPECIAL %s %d %s\n",kit.id.c_str(),direction,retaliated?"counter retaliates":"guard holds");
        }
      }
      ++case_types[type];
      const char* type_names[]{"projectile","melee","mobility","guard","NO EFFECT"};
      std::printf("SPECIAL %s %d type=%s timing=%d start=%d active=%d total=%d spawn=%d hit=%d move=%d\n",kit.id.c_str(),direction,
                  type_names[type],int(timing),expected.start,expected.active,expected.total,spawn_at,hit_at,move_at);
      std::string note;
      const char* explicit_kind="state";
      int explicit_result=special_state_check(*s,fighter,direction,setup,note);
      if(explicit_result<0) {
        note.clear();
        explicit_kind="effect";
        explicit_result=special_effect_check(*s,fighter,direction,setup,note);
      }
      s->rules=case_rules;
      s->flags=case_flags;
      s->arena=case_arena;
      if(explicit_result>=0) {
        effect=explicit_result==1;
        std::printf("SPECIAL %s %d explicit=%s result=%d %s\n",kit.id.c_str(),direction,explicit_kind,explicit_result,note.c_str());
      }
      if(kit.mario && direction==0) effect=effect && type==0 && spawned==1;
      if(kit.mario && direction==2) effect=effect && move_at>=expected.start-1 && move_at<=expected.total+1 &&
                                           hit_at>=expected.start && hit_at<=window_end && rise>=12.f && recovered;
      if(kit.mario && direction==3) effect=effect && type==0 && spawned==1;
      const std::string name=kit.id+" special "+std::to_string(direction)+" input, authored windows and distinct effect dispatch";
      check(timing && effect && (explicit_result>=0 || type!=4),name.c_str());
    }
  }
  std::printf("SPECIAL types projectile=%d melee=%d mobility=%d guard=%d none=%d\n",case_types[0],case_types[1],case_types[2],case_types[3],case_types[4]);
  s->choices[1]=case_opponent;
  s->choices[0]=0;
  prime();
  s->fighters[1].shield=true;
  hit(*s,0,1,{9,6,10,40},1);
  check(s->fighters[1].percent==0 && s->fighters[1].shield_hp<45 && s->freeze==2,"shield drains and blocks damage");
  s->fighters[1].shield=false;
  s->fighters[1].shield_release=2;
  hit(*s,0,1,{9,6,10,40},1);
  check(s->fighters[1].parries==1 && s->fighters[1].percent==0,"perfect release preserves shield and damage");
  s->fighters[1].shield=true;
  hit(*s,0,1,{0,0,0,0},1,Action::Grab);
  check(s->fighters[0].caught==1 && !s->fighters[1].shield,"grab bypasses guarding");
  release_grab(*s,0);
  hit(*s,0,1,{9,7,11,37},1,Action::Throw);
  check(s->fighters[1].percent==9 && s->fighters[0].meter>0 && s->fighters[1].meter>0,"throws launch and fill meter");
  s->fighters[0].meter=100;
  Input signature_input; signature_input.signature=true;
  start_attack(*s,s->fighters[0],s->profiles[0],signature_input);
  check(s->fighters[0].action==Action::Signature && s->fighters[0].meter==0,"signature spends full meter in startup");
  prime();
  s->rules.items=true;
  s->ticks=1799;
  s->step({});
  check(s->cell_live,"enabled pickup spawns at first eligible interval");
  s->flags["pickups"]=false;
  s->cell_live=false; s->ticks=3599;
  s->step({});
  check(!s->cell_live,"disabled pickup never spawns");
  s->flags["pickups"]=true;
  s->rules.items=false;
  for (int exit=0;exit<5;exit++) {
    prime();
    auto& f=s->fighters[0];
    f.hang=-1;
    Input command;
    if(exit==0) command.x=1;
    if(exit==1) command.attack=true;
    if(exit==2) command.shield=true;
    if(exit==3) command.jump=true;
    if(exit==4) command.y=-1;
    ledge_input(*s,f,command);
    const int protection[]{27,23,23,11,0};
    check(!f.hang && f.protection==protection[exit],"authored ledge exit grants expected protection");
  }
  constexpr float damage[]{0,75,125};
  float previous=0;
  for (float amount:damage) {
    prime();
    s->flags["blast"]=false;
    auto& f=s->fighters[1];
    f.p={0,6}; f.grounded=false; f.percent=amount;
    hit(*s,0,1,{10,8,14,30},1);
    const float speed=glm::length(f.launch);
    for(int n=0;n<36;n++) s->step({});
    std::printf("LAUNCH %.0f%% speed=%.3f x=%.3f y=%.3f\n",amount,speed,f.p.x,f.p.y);
    check(f.p.x>previous,"launch displacement scales with starting percent");
    previous=f.p.x;
  }
  s->flags=rec["versus"]["platform"]["features"];
  s->arena=4; s->rules.hazards=true; prime(); s->fighters[0].p.x=0; s->ticks=73; s->step({});
  if(s->arenas.size()==8)
    check(!s->fighters[0].hazard_hit && std::all_of(s->arenas.begin(),s->arenas.end(),[](const auto& arena){return arena.hazard==0;}),"competitive stages stay hazard-free");
  else check(s->fighters[0].hazard_hit && s->fighters[0].v.x>0,"enabled A05 wind changes velocity");
  s->flags["hazards"]=false; prime(); s->fighters[0].p.x=0; s->ticks=73; s->step({});
  check(!s->fighters[0].hazard_hit && s->fighters[0].v.x==0,"disabled A05 wind has no effect");
  s->flags=rec["versus"]["platform"]["features"];
  s->rules.cpus=3; s->rules.teams=true; prime();
  s->fighters[0].stock=1; s->fighters[1].stock=2; s->fighters[2].stock=3; s->fighters[3].stock=1;
  s->elapsed=s->rules.minutes*3600-1;
  s->step({});
  check(s->screen==Screen::Results && s->winner==0,"team timeout sums stock across seats");
  s->rules.teams=false;
  s->arena=0;
  s->rules.cpus=7; s->rules.stocks=1;
  s->start();
  check(s->fighters.size()==8 && std::all_of(s->fighters.begin(),s->fighters.end(),[](const Fighter& f){return f.grounded;}),"eight seats spawn on legal ground");
  for (int a=0;a<int(s->arenas.size());a++) {
    s->arena=a;
    s->rules.cpus=1; s->rules.stocks=1; s->rules.minutes=3;
    s->rules.hazards=true;
    s->start();
    for(int i=0;i<13000 && s->screen!=Screen::Results;i++) {
      std::array<Input,8> ai{};
      for (int j=0;j<2;j++) ai[j]=s->bot(j);
      s->step(ai);
    }
    std::printf("AI %s ticks=%d percent=%.1f/%.1f stocks=%d/%d winner=%d\n",s->arenas[a].id.c_str(),s->ticks,
       s->fighters[0].percent,s->fighters[1].percent,s->fighters[0].stock,s->fighters[1].stock,s->winner);
    for (const auto& lost:s->losses)
      std::printf("STOCK %s frame=%d seat=%d percent=%.1f boundary=%d cause=%s attacker=%d\n",
        s->arenas[a].id.c_str(),lost.frame,lost.seat,lost.percent,lost.side,lost.attacker<0?"self-or-environment":"opponent",lost.attacker);
    check(s->screen==Screen::Results,"AI match reaches results");
  }
  std::printf("RESULT %s\n",failures?"FAIL":"PASS");
  return failures?1:0;
}
}
