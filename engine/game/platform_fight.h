#pragma once
#include <cmath>

#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

struct Game;
struct View;
struct ShmInput;

namespace PlatformFight {
using Json = nlohmann::json;
struct Impact { float damage, base, growth, angle; };
struct Move { int start, active, total; float reach; Impact impact; };
struct Profile {
  std::string id, name;
  float width, height, weight, run, tempo;
  int jumps;
  std::array<float, 7> reach;
  std::array<Move, 4> specials;
  bool mario = false;
  bool kong = false;
  std::string preview_dir;
  std::string moveset;
  enum class Suit { None, Solar, Eclipse } suit = Suit::None;
  bool armored() const { return suit!=Suit::None; }
  bool flutter = false;
  bool starfloat = false;
  struct Technique {
    float dx=0,dy=0;
    bool radius=false,reflect=false;
  };
  std::array<Technique,5> technique{};
  Move finisher{};
  int windup=-1;
  bool customizable=false;
  std::array<std::array<Move,2>,4> options{};
  bool pulse=false, rigged=false, fx_behind=false, fortune=false, bee=false, tiger=false;
  bool lean_window() const { return id=="c_teqy"; }
  bool scarf_pin() const { return id=="c_bonimonmon"; }
  bool companion() const { return id=="c_pvstel_blu"; }
  bool relic() const { return id=="f66" || id=="f66e"; }
  bool custom() const { return finisher.total>0; }
  bool pulse_kit() const { return pulse || armored(); }
  bool articulated() const { return mario || kong || armored() || flutter || starfloat || custom() || pulse || rigged; }
};
struct RosterEntry {
  std::string id, name, short_name;
  int profile = -1;
};
struct Surface { float left, right, y, end_y; };
struct Arena {
  std::string id, name;
  std::vector<Surface> ground, shelves;
  float horizontal, ceiling, bottom;
  Impact hazard_impact{};
  float gust = 0;
  int hazard;
};
struct Rules { int cpus = 1, stocks = 3, minutes = 7; bool teams = false, hazards = false, items = false; };
struct Input {
  int x = 0, y = 0;
  bool jump = false, attack = false, heavy = false, special = false, shield = false, grab = false, signature = false;
  bool walk = false;
  int taunt = 0;
  int cycle = 0;
  bool stick = false;
  int lx = 0, ly = 0;
  int move_x() const { return stick ? lx : x; }
  int move_y() const { return stick ? ly : y; }
};
enum class Screen { Title, Rules, Arena, Roster, Loading, Match, Paused, Keys, Camera, Controller, Results, Creator };
enum class Action { Neutral, Jab, Tilt, Dash, Heavy, Air, Grab, Throw, Special, Signature, Dodge, Climb, LedgeAttack, LedgeJump, Taunt, FloorBlow, TechRoll };
inline constexpr const char* spells[]={"Bang","Kaboom","Sizz","Sizzle","Flame Slash","Kacrackle Slash","Hatchet Man","Snooze","Whack","Thwack","Metal Slash","Kaclang","Kamikazee","Magic Burst","Oomph","Psyche Up","Acceleratle","Bounce","Heal","Zoom","Hocus Pocus"};
inline constexpr int costs[]={9,37,8,20,12,11,15,16,10,30,6,6,1,-1,16,14,13,14,7,8,4};
struct SpringPunch {
  int tick=0, start=0, style=0, direction=1, aim=0, struck=0, extra=0, hold=0;
  bool smash=false, charged=false, beam=false;
  float length=0;
};
struct BuiltTile {glm::vec2 pos{};int life=0,kind=0;};
struct Workshop {
  std::array<int,7> stock{3,3,0,3,0,0,2};
  std::array<int,3> durability{12,12,12};
  std::array<BuiltTile,12> tiles{};
  int level=0,used=0,cycle=0,action_tool=-1,bench_hp=16,missing=0;
  int cart_ticks=0,prisoner=-1,rail=0,cart_dir=1,cart_hits=0;
  int fuse=0,spark=0,anvil=0,fall_hits=0;
  bool powered=false,riding=false,wired=false,cancelled=false,rebound=false;
  float drop=0;
  glm::vec2 table{},cart{},box{},pad{},weight{};
};
struct Celestial {
  bool wing=false,spent=false,octa=false;
  float guard=0,grant=0;
  int ko=0,wall=0,flash=0;
  glm::vec2 axis{0,1},flare{},shadow{};
  int tier=0,flight=0,dir=1,burst=0,fire_age=0;
  int surge=0,charge=0,side=1,host=-1,orbs=0,timer=0,collided=0;
};
struct ClimbingTeam {
  glm::vec2 prior{},lag{};
  float damage=0;
  int stagger=0;
  bool history=false,lost=false;
};
struct F03State {
  int tilt=0;int bounce=0;int arcCatch=0;bool fast=false;bool second=false;bool extra=false;bool carry=false;bool trigger=false;
};
struct F04EState {
  int energy=0;int angle=0;bool fast=false;bool tether=false;float aim=0;
};
struct F09State {
  int cyclones[8]{};int taps=0;int lastSpin=0;int suction=-1;bool rare=false;bool impactHit=false;bool airGrab=false;bool liftSpent=false;
};
struct F12State {
  int nap=0;int bloom=0;int artist=-1;int reversal=0;int aim=0;float rollSpeed=0;bool bounced=false;
};
struct F13EState {
  int tool=0;int root=0;int hover=0;int waitHit=0;int nap=0;bool floated=false;bool open=false;
};
struct F17State {
  int spinTicks[8]{};int warpX=0;int warpY=1;int prey=-1;int light=0;glm::vec2 center{};
};
struct F19State {
  int prey=-1;int leg=0;int floorSpark=0;glm::vec2 bolt{};glm::vec2 vector{};glm::vec2 origin{};bool smashB=false;bool struck=false;
};
struct F21State {
  int bright=0;int liftMask=0;int chainStep=0;int branch=0;int queue=-1;int lockMask=0;int sweep=0;bool counter=false;glm::vec2 origin{};
};
struct F24State {
  int mindLock=0;int psychic=-1;int psyDir=1;int flashTime=0;int energy=0;int warpX=0;int warpY=1;int prey=-1;int hover=0;int jumpDelay=0;bool storing=false;
};
struct F25State {
  int lastFire[8]={};int chainStep=0;int branch=0;int queue=-1;int lockMask=0;int sweep=0;bool counter=false;glm::vec2 origin{};
};
struct F26State {
  int digit=0;int previous=0;int oil=0;int absorb=0;int turn=0;int pan=0;int repeat=0;int chute=0;int buried=0;int ice=0;int stretch=0;int load=0;float liquid=0;float pour=0;bool rapid=false;bool spill=false;glm::vec2 home{};
};
struct F28State {
  glm::vec2 mark{};glm::vec2 home{};int aimHold=0;int aimPause=0;int turnPause=0;int rushX=0;int rushY=1;int mirror=0;int swing=0;int broken=0;float barrier=15;bool rapid=false;
};
struct F28EState {
  int aimPause=0;int turnPause=0;int rushX=0;int rushY=1;int mirror=0;int swing=0;int broken=0;float barrier=15;bool rapid=false;
};
struct F30State {
  int openTicks=0;int carrier=-1;int driver=-1;int trip=0;int throwing=0;float bikeHP=18;float tiltBike=0;bool bikeGround=false;int gas=0;int reserve=0;int stage=0;int bite=0;int ride=0;int turn=0;int wheel=0;int lockMask=0;int bikeLife=0;int bikeWait=0;int chew=0;float speedBike=0;float rollBike=0;glm::vec2 bikeAt{};glm::vec2 origin{};uint8_t bikeTouch=0;
};
struct F32State {
  int slash=0;int plunge=0;int lockMask=0;glm::vec2 origin{};bool counter=false;
};
struct F34State {
  bool lifted=false;bool quick=false;int partner=0;int cool=0;int burst=0;int angle=0;
};
struct F36State {
  int branch=0;int anchor=0;int boost=0;int cool=0;int holdTick=0;int locked=-1;int pack=0;int slip=0;glm::vec2 startAt{};glm::vec2 aimAt{};glm::vec2 copies[2]{};int firstHit[8]={};float drift=0;
};
struct F37State {
  int rushX=0;int rushY=1;int mirror=0;
};
struct F39State {
  int jet=0;int aim=0;int spit=0;int buried=0;int fin=0;int slam=0;bool jumped=false;bool released=false;bool cancelled=false;bool helmet=false;
};
struct F41State {
  int auraCharge=0;int counter=0;int aim=0;int charging=0;float power=1;glm::vec2 steer{0,1};bool airPalm=false;
};
struct F42State {
  int refill=0;int fuel=143;int beam=1200;int windup=0;int aim=0;int extend=0;int buried=0;
};
struct F44State {
  int rushX=0;int rushY=1;int mirror=0;
};
struct F46State {
  int shot=0;int aimX=0;int aimY=0;bool fireAgain=false;
};
struct F47State {
  float freshness=1;int headerWait=0;bool headerLift=false;int sun=0;int breathing=0;int fatigue=0;int window=39;int hoops=0;int buried=0;bool solarFire=false;bool exhaled=false;bool mistimed=false;bool early=false;
};
struct F49State {
  int rushTarget=-1;int angle=0;int techWindow=0;int prone=0;bool fromAir=false;bool wallUsed=false;bool reversed=false;bool early=false;float power=0;int power_age=0;bool uppercut=false;bool side_spent=false;bool counter=false;
};
struct F79State {
  int tier=0;int locked=0;int returning=0;int landingCost=0;int flash=0;int timeSlow=0;int stage=0;bool dust=false;bool away=false;bool extended=false;
};
struct F81State {
  bool shortHop=false;int squat=0;int code=0;int stage=0;int command=0;int clock=0;int crouch=0;int rise=0;int aim=0;int locked=0;int phase=0;int rageMiss=0;float rageAt=0;bool spent=false;bool rage=false;bool blocked=false;
};
struct F82State {
  int frozen=0;int floatJump=0;int thrown=-1;int stage=0;int spell=0;int magic=0;int locked=0;bool autoAim=false;bool riposte=false;glm::vec2 dashDir{};
};
struct OrehagoraState {
  std::array<glm::vec2,96> path{};
  glm::vec2 at{},dest{},last{},gone_at{},strike_at{};
  float travel=0,slip_run=0;
  int shadow=-1,stored=-1,stored_facing=1,cooldown=0,path_len=0,step=-1,cast=0,flash=0,arrive=0;
  int gone=0,gone_kind=0,strike=0,strike_pose=-1,strike_facing=1,palm=0,locked=0,pulse=0,stun_was=0;
  glm::vec2 night_at{};
  int night=-1,night_facing=1,turn=0;
  bool returning=false,slip=false,flipped=false,again=false;
};
#include "platform_fight_ctho_state.inc"
#include "platform_fight_ladylimee_state.inc"
#include "platform_fight_teqy_state.inc"
#include "platform_fight_boni_state.inc"
#include "platform_fight_pvs_state.inc"
#include "platform_fight_kei_state.inc"
struct Fighter {
  OrehagoraState ore{};
  CthoState cth{};
  LimState lim{};
  TeqState teq{};
  BoniState boni{};
  PvsState pvs{};
  KeiState kei{};
  struct TigerState {
    float strain=0;
    int crack=0,decay=0,mend=0,hold=0,mask=0,carried=0,exposed=0;
    bool air=false,weak=false;
  } tiger{};
  struct BeeState {
    int aim=0,pips=2,mask=0,repeat[8]={};
    bool lift=false,used=false,body=false;
    glm::vec2 goal{},origin{};
  } bee{};
  F03State f03{}; F04EState f04e{}; F09State f09{}; F12State f12{}; F13EState f13e{}; F17State f17{}; F19State f19{}; F21State f21{}; F24State f24{}; F25State f25{}; F26State f26{}; F28State f28{}; F28EState f28e{}; F30State f30{}; F32State f32{}; F34State f34{}; F36State f36{}; F37State f37{}; F39State f39{}; F41State f41{}; F42State f42{}; F44State f44{}; F46State f46{}; F47State f47{}; F49State f49{}; F79State f79{}; F81State f81{}; F82State f82{};
  bool helpless=false, startedAir=false;
  ClimbingTeam duo{};
  Celestial sky{};

  Workshop bench{};

  std::array<SpringPunch,2> arms{};
  int glove=0, dragon_time=0;

  static constexpr int pellet_step=11;
  std::array<int,4> selection{};
  std::array<int,3> buds{{0,1,2}};
  int sprouts=2, next_bud=2;
  int star_mode=0,star_wait=0,star_age=0,star_hits=0,star_dir=1;
  float star_health=10,star_force=0;
  glm::vec2 star_pos{};
  int harvest=0;
  int trainer=0, change_wait=0;
  int option=0, slope=0, stored_light=0;
  std::array<int,5> uses{8,20,6,18,3}, restore{};
  bool levin=false, ejected=false;
  int guest_cycle=0;
  float revenge=1, revenge_loss=0;
  int revenge_ticks=0;
  int held_down=0, tackle_window=0;
  int feathers=5, wing_ticks=0;
  bool carrying_egg=false;
  float mp=100;
  int spell=-1, cursor=0, oomph=0, psyche=0, bounce=0, haste=0, iron=0, heals=2, bank=0;
  bool critical=false, banished=false;
  float rebellion=0;
  int spirit_ticks=0, hex_source=-1, hex_age=0, apparition=0;
  bool greater_hex=false;
  int motion_code=0, motion_age=0, command=0, power=0, focus_hits=0, finisher_kind=0;
  bool strong_input=false,close_input=false;
  int mallet=0, skid=0;
  int art=-1, art_time=0, chain_target=-1;
  std::array<int,5> cooldown{};
  glm::vec2 halo_target{};
  std::array<glm::vec2,19> trail{};
  bool reverse=false, started_air=false;
  Input prev;
  Action action = Action::Neutral;
  Move move{};
  glm::vec2 p{}, v{}, launch{};
  float percent = 0, shield_hp = 55, meter = 0, dealt = 0;
  int profile = 0, team = 0, level = 3, stock = 0, facing = 1, frame = 0, charge = 0, variant = 0, jab = 0, chain = 0;
  int stun = 0, protection = 0, shield_release = 100, air_jumps = 0, coyote = 0, buffer = 0, jump_age = 100;
  int hang = 0, regrabs = 0, revival = 0, stand = 0, attacker = -1, caught = -1, held_by = -1, fall = 0;
  int damage_at = -1000, run_direction = 0, run_input_age = 100, dash_frames = 0, offstage = 0;
  int hits = 0, ko = 0, falls = 0, parries = 0, returns = 0, slow = 0;
  int landing = 0, pummel = 0, parry_pose = 0, hurt_pose = 0;
  int motion_ticks = 0;
  int flutter_left = 0;
  uint8_t touched = 0;
  bool grounded = false, shield = false, dodge_spent = false, recovered = false, below = false, hazard_hit = false;
  uint8_t ink_coat=0;
};
inline float cage_height(int age){
  if(age<0)return 0;
  if(age<=40)return 2.07f*std::sin(age*.078539816f);
  if(age<63 || age>=80)return 0;
  float u=(age-63)/11.f;
  if(age<=74)return 1.21f*u*(2-u);
  float v=(age-74)/6.f;
  return 1.21f*(1-v*v);
}
inline int tiger_plate(const Fighter& f){
  int t=f.frame,v=f.variant;
  if(f.tiger.crack||f.stun||f.held_by>=0)return 0;
  auto w=[&](int a,int b,int r){return t>=a&&t<b?r:0;};
  if(f.action==Action::Dash)return w(5,17,10);
  if(f.action==Action::Tilt&&!v)return w(6,12,8);
  if(f.action==Action::Air)return v==1?w(8,14,8):v==4?w(10,20,10):0;
  if(f.action==Action::Heavy)return f.prev.heavy&&t<f.move.start?0:v==0?w(6,24,14):v==1?w(8,22,12):w(9,17,10);
  if(f.action==Action::Signature)return w(20,68,18);
  if(f.action==Action::Special)return !v?w(10,14,12):v==1?w(6,22,10):v==2?w(4,12,8):0;
  return 0;
}
inline glm::vec3 tiger_heart(const Fighter& f){
  auto a=f.action;int v=f.variant,t=f.frame;
  glm::vec3 h(.62f,1.45f,.30f);
  if(!f.grounded||f.stun)h={.6f,1.4f,.30f};
  else if(std::abs(f.v.x)>3||a==Action::Dash)h={.8f,1.4f,.30f};
  else if((a==Action::Neutral&&f.prev.y<0)||(a==Action::Tilt&&v==2)||(a==Action::Taunt&&v==2))h={.55f,.95f,.28f};
  if(f.tiger.exposed||(a==Action::Dash&&t>=17)||(a==Action::Air&&v==4&&t>=20)||(a==Action::Special&&(v==3||(v==1&&t>=22)||(v==2&&t>=12)||(!v&&t>=23)))||(a==Action::Heavy&&t>=f.move.start+f.move.active)||(a==Action::Signature&&t>=68))h={.85f,1.45f,.34f};
  if((a==Action::Heavy&&f.prev.heavy&&t<f.move.start)||(a==Action::Signature&&t<20))h={.7f,1.45f,.36f};
  if(tiger_plate(f)||(a==Action::Special&&!v&&t>=6&&t<23))h={.30f,1.40f,.18f};
  if(a==Action::Signature&&t<68)h={.7f,1.45f,.36f};
  if(f.tiger.crack)h.z=.34f;
  if(f.shield)h.x=.2f;
  return {f.p.x+h.x*f.facing,f.p.y+h.y,h.z};
}
struct Object {
  glm::vec2 p{}, v{};
  Impact impact{};
  int owner, life, slow = 0;
  uint8_t touched = 0;
  float radius = 0.6f;
  bool mark = false;
  enum class Kind { Generic, Ember, Spray, Pulse, FireArrow, ReturningArc, Bomb, Bloom, WaterStar, Jet, ShotPut,
                    Gale, LightDisc, Chakram, EdgeWave, Prism, Flash, Petal, Pillar, Veil, Comet, Drop, Spark, Gleam, Corona, Fruit, Pad, Hydrant, Volt, Kindle, Ruin, ClownOrb, Buggy, Walker, TrickCan, Clay, Guest, Wave, FlareWave, GrandWave, SolarComet, SolarSeed, LobEgg, PoundStar, CutWave } kind = Kind::Generic;
  int source_profile = -1;
  bool overdrive = false;
  int age = 0, reflections = 0, pulse_tick = -1;
  int prop=0, target=-1, wait=0, maker=-1, decay=0, attached=-1, count=0, pose=0, bounces=0;
  std::array<int,8> lock{}, nextHit{};
  bool pinned=false, parked=false, loose=false;
  float pressure = 0, pocket_multiplier = 1;
};
enum class TrapAttribute { None, Fire, Aura };
inline TrapAttribute trap_attribute(const Object& o,const Profile& source){
  if(o.kind!=Object::Kind::Wave || !source.relic() || o.pressure!=3 || o.pulse_tick<0)return TrapAttribute::None;
  return source.id=="f66e"?TrapAttribute::Aura:TrapAttribute::Fire;
}
inline bool trap_affects(TrapAttribute attribute,bool fire_immune){
  return attribute!=TrapAttribute::Fire || !fire_immune;
}
struct StockLoss { int frame, seat, attacker, side; float percent; };
#include "platform_fight_feedback_state.inc"
struct CreatorTask;
struct State {
  std::vector<Profile> profiles;
  std::vector<RosterEntry> roster;
  std::vector<RosterEntry> custom_roster;
  bool base_pending = false;
  std::string base_message = "Fighters are still being prepared";
  std::string creator_name, creator_prompt, creator_actor, creator_photo;
  std::string creator_status, creator_note, creator_request;
  std::vector<std::string> creator_actors;
  std::shared_ptr<CreatorTask> creator_task, creator_dialog;
  int creator_page = 0, creator_count = 0;
  bool creator_busy = false, creator_ctrl = false, creator_shift = false;
  std::vector<std::string> name_pool;
  std::array<std::string,8> names;
  std::vector<Arena> arenas;
  std::vector<Fighter> fighters;
  std::vector<Object> objects;
  std::vector<StockLoss> losses;
  Feedback fx;
  Impact scrap_impact{};
  float walk_scale = .65f;
  Json flags, cues, save;
  Rules rules;
  Screen screen = Screen::Title, keys_from = Screen::Title;
  int selected = 0, arena = 0, edit_seat = 0, ticks = 0, countdown = 0, loading = 0, freeze = 0, elapsed = 0;
  int roster_page = 0;
  bool camera_shake = true, camera_marker = true, camera_wide = false;
  bool roster_starters = false;
  int winner = -1, sudden = -1, results = 0, shake = 0, hover = -1, toast_time = 0;
  std::vector<int> tie;
  std::array<int, 8> choices{}, levels{3,3,3,3,3,3,3,3};
  std::array<Input, 8> decisions{}, buffered{};
  glm::vec2 camera{0, 3}, impact_point{}, cell{};
  float view_width = 25, tie_width = 0;
  int capture_key = -1;
  Json pending_keys;
  bool ach_saved = false;
  glm::vec2 mouse_position{-1,-1};
  bool cell_live = false, reduce_motion = false, show_hints = false, auto_done = false;
  int impact_time = 0;
  uint32_t seed = 0x77997432, mouse = 0, buttons = 0, pad_buttons = 0, key_block = 0;
  int pad_scheme = 0;
  bool stick_tilt = false, tap_jump = true, pad_smash = false, pad_charge = false;
  uint32_t pad_prev = 0, pad_block = 0;
  int pad_lx_age = 0, pad_flick = 0;
  std::string toast;
  std::function<void(const std::string&)> sound;
  struct CueGate { std::array<int,8> swing{}, strike{}, dash{}, rapid{}, frame{}; int tick = -1, count = 0; } cue_gate;
  mutable int ground_zones = 0;
  bool on(const char* feature) const;
  void start();
  void step(const std::array<Input, 8>& inputs);
  Input bot(int seat);
};

std::shared_ptr<State> make(const Json& record);
bool owns(const Game& game);
void attach(Game& game);
bool key_event(Game& game, int key);
void tick(Game& game);
bool escape(Game& game);
void pvs_hurt(State& s,int k,float dmg,int dir);
void pointer(Game& game, const ShmInput& in, bool focused);
bool creator_text(Game& game, const std::string& text);
bool scene(const Game& game, View& view, bool inspection = false);
bool draw(const Game& game, uint8_t* pixels, int w, int h, glm::vec2 pointer);
void render(const Game& game, bool inspection = false);
void render_move_pose(const State& state, const std::string& clip, int frame);
std::string plan(const Game& game);
int checks(const Json& record);
}
