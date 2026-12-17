#include "sources.h"
#include "../../units/ground_move.h"
#include <tuple>

namespace roof_market {
namespace runtime {
namespace {

enum class Contact {
  Lethal, Expire, Wall, BodyWall, Attack, Actor, Shell, Item, Pickup,
  Wet, Walk, Checkpoint, Goal, Release, Transfer, LeaveSupport, Wake, Limit
};

struct Candidate {
  Contact kind;
  double t;
  std::string id, other;
  Vec3 normal{};
};

bool valid_prefix(const Edge&,int prefix);

std::string contact_key(Contact kind,const std::string& id,const std::string& component) {
  return kind==Contact::Wall && !component.empty() ? id+"/"+component : id;
}

struct Step {
  const CampaignSpec& spec;
  AttemptState& state;
  InputFrame input;
  AttemptTransaction transaction;
  Sources sources;
  std::vector<Candidate> contacts;
  std::set<std::pair<Contact,std::string>> handled;
  double elapsed{}, limit{dt};
  bool locked{}, ended{}, consent{};
  double x_wall{}, y_wall{};
  const Solid* supporting{};
  explicit Step(const CampaignSpec& campaign, AttemptState& attempt, const InputFrame& frame)
      : spec(campaign),state(attempt),input(frame),transaction{attempt.tick,attempt.visit,{}},sources(spec,state) {}

  double now() const { return state.tick+elapsed/dt; }
  bool wet() const { return state.motion==Motion::Wet; }
  bool walk_direction(const Edge& edge,int direction) const {
    return edge.id!="8-4-DC" || (direction==1 && state.cell==edge.from && wet() &&
      state.prefix==2 && valid_prefix(edge,state.prefix) &&
      (edge.feature.empty() || spec.enabled(edge.feature)));
  }
  bool kiln_eligible(const std::string& owner) const;
  bool guardian_hit_eligible(const Entity& guardian) const;
  bool crouch() const { return state.motion==Motion::Crouch; }
  double axis() const { return double(input.down(Action::Right))-double(input.down(Action::Left)); }
  Bounds body() const {
    return hull(state.form,crouch() || field(state.runtime,"low_hull")==true);
  }
  const Cell& cell() const { return spec.cells.at(state.cell); }
  const Entity* actor(const std::string& id) const {
    for (const auto& a:sources.actors) if (a.id==id) return &a;
    return nullptr;
  }
  AttemptEvent& event(EventKind kind,const std::string& id,std::string phase={},std::string cue={}) {
    auto& e=transaction.events.emplace_back();
    e.toi=elapsed>=dt-eps?1.:std::clamp(elapsed/dt,eps,1.);
    e.kind=kind; e.source=id; e.phase=std::move(phase); e.cue=std::move(cue);
    return e;
  }
  bool credit(const std::string& source,const std::string& phase,int ordinal,int points,int discs=0,int lives=0);
  void die(const std::string&, bool timeout=false, bool fifth=false);
  void start();
  void controls();
  void add(Contact,double,const std::string&, Vec3 = {}, const std::string& = {});
  Path movement();
  void gather(const Path&);
  void gather_terrain(const Path&);
  void gather_sources(const Path&);
  void gather_progress(const Path&);
  void resolve(std::vector<Candidate>&);
  void land(const Candidate&);
  void bump(const std::string&);
  void pickup(const Candidate&);
  void defeat(const Entity&,const std::string&);
  void shell(const Candidate&);
  bool wake(const Entity&);
  void body_wall(const Candidate&);
  bool traverse(const Edge&);
  void result(const std::string&,const std::string&);
  void clear_goal(const Source&);
  AttemptTransaction run();
};

bool Step::kiln_eligible(const std::string& owner) const {
  if (owner!=state.cell || !spec.enabled("kiln_result") ||
      field(state.runtime,"result").is_string()) return false;
  const auto& schedule=kiln(spec,owner);
  const double admission=number(field(state.runtime,"admission"),owner.c_str(),-1);
  const double prefix=number(schedule,"prefix",-1);
  return schedule.is_object() && admission>=0 && admission<=now()+eps &&
    (prefix<0 || prefix==state.prefix);
}

bool Step::guardian_hit_eligible(const Entity& guardian) const {
  return spec.enabled("kiln_ranged") && spec.enabled("ranged") && kiln_eligible(guardian.cell) &&
    string(kiln(spec,guardian.cell),"warden")==guardian.source;
}

bool Step::credit(const std::string& id,const std::string& phase,int ordinal,int points,int discs,int lives) {
  if (!spec.enabled("visit_credit")) return false;
  const auto stamp=id+"|"+phase+"|"+std::to_string(ordinal);
  if (state.paid.count(stamp) || field(field(state.runtime,"drafts"),stamp.c_str())==true) return false;
  state.runtime["drafts"][stamp]=true;
  auto& e=event(EventKind::Credit,id,phase);
  e.ordinal=ordinal; e.score=points; e.discs=discs; e.lives=lives;
  e.data={{"receipt",stamp}};
  return true;
}

void Step::die(const std::string& id,bool timeout,bool fifth) {
  if (ended) return;
  auto& e=event(timeout ? EventKind::Timeout : EventKind::Lethal,id,{},timeout?"timeout":"death");
  e.lives=-1;
  e.data={{"kiln_hits",state.kiln_hits},{"fifth_candidate",fifth}};
  state.runtime["finished"]=true;
  ended=true;
}

double support_sample(const Solid& s, Bounds body, double x) {
  return x+(s.slope>eps ? body.max.x : s.slope<-eps ? body.min.x : 0);
}

const Solid* support_at(const std::vector<Solid>& solids, Vec3 feet, Bounds b,
                        const std::string& previous, double direction=0) {
  const Bounds world=translated(b,feet);
  const Solid* support=nullptr;
  double best_top=-never, best_grade=0;
  for (const auto& s:solids) {
    if (s.hidden || !overlap(world,s.bounds,2)) continue;
    const double x=support_sample(s,b,feet.x);
    const double top=s.top(x);
    const double grade=(s.top(x+direction*1e-5)-top)/1e-5;
    // At an uphill joint the leading edge first meets the adjoining ramp
    // exactly at its lip. Flat decks still need positive footprint overlap.
    const bool enters_ramp=grade>eps && (direction>0 ?
      std::abs(world.max.x-s.bounds.min.x)<=eps : std::abs(world.min.x-s.bounds.max.x)<=eps);
    if (!overlap(world,s.bounds,0) && !enters_ramp) continue;
    const double tolerance=s.id==previous ? support_tolerance : eps;
    if (std::abs(top-feet.y)>tolerance+eps) continue;
    const bool tied=std::abs(top-best_top)<=eps;
    const bool retains=s.id==previous && support && support->id!=previous;
    const bool static_first=support && support->id!=previous && has(support->mask,"piece") &&
                            !has(s.mask,"piece");
    if (!support || top>best_top+eps ||
        (tied && (grade>best_grade+eps || (std::abs(grade-best_grade)<=eps && (retains || static_first))))) {
      support=&s;
      best_top=top;
      best_grade=grade;
    }
  }
  return support;
}

bool enabled_key(const CampaignSpec& s,const char* key,const char* alternate) {
  return s.enabled(key) || s.enabled(alternate);
}

int priority(EventKind kind) {
  switch (kind) {
    case EventKind::Lethal: case EventKind::Timeout: return 0;
    case EventKind::ShotHit: return 1;
    case EventKind::Stomp: case EventKind::ShellHit: return 2;
    case EventKind::Hurt: return 3;
    case EventKind::Pickup: case EventKind::Credit: case EventKind::Life: return 4;
    case EventKind::KilnRanged: return 5;
    case EventKind::KilnBridge: return 6;
    case EventKind::Clear: return 7;
    case EventKind::Transfer: return 8;
    case EventKind::Checkpoint: return 9;
    default: return 10;
  }
}

double running_speed(bool run) {
  static const Json settings={{"ground_run",{{"speed",9.375},{"hold",true}}}};
  return GroundMove::run(settings,5.625f,run).speed;
}

void Step::start() {
  if (!field(state.runtime,"started").is_boolean()) {
    state.runtime["started"]=true;
    sources.enter(state.cell,now());
    if (state.motion==Motion::Wet ||
        (field(cell().data,"wet").is_object() && state.position.y<-.05)) {
      state.motion=Motion::Wet;
      state.grounded=false;
    } else if (std::abs(state.velocity.y)<eps) {
      sources.refresh(elapsed);
      if (const auto* support=support_at(sources.solids,state.position,body(),state.support)) {
        state.grounded=true; state.support=support->id; state.motion=Motion::Ground;
      }
    }
  }
  state.runtime["drafts"]=Json::object();
  if (!field(state.runtime,"load_owner").is_string()) state.runtime["load_owner"]=state.support;
  locked=state.lock_ticks>0;
  const ActionMask blocked=static_cast<ActionMask>(number(state.runtime,"blocked"));
  state.runtime["blocked"]=locked ? input.held : (input.held & blocked);
  input.pressed &= ~blocked;
  if (locked || input.owner!=ActionOwner::Attempt) {
    input.pressed=0; input.held=0;
  }
  consent=input.fresh(Action::Consent);

  sources.refresh(elapsed);
}

void Step::controls() {
  if (axis()!=0) state.facing=axis();
  if (field(state.runtime,"low_hull")==true && clear(sources.solids,hull(state.form),state.position))
    state.runtime["low_hull"]=false;
  if (state.grounded && state.form!=Form::Base && enabled_key(spec,"platformer.crouch","crouch")) {
    if (input.down(Action::Crouch) && !locked) state.motion=Motion::Crouch;
    else if (!locked && crouch() && clear(sources.solids,hull(state.form),state.position)) state.motion=Motion::Ground;
  }
  const auto b=body();
  if (spec.enabled("vine") && input.fresh(Action::Climb) && !wet() &&
      b.max.y==hull(state.form).max.y && state.motion!=Motion::Climb) {
    for (const auto& [id,s]:spec.encounters) {
      if (s.cell!=state.cell || string(source_data(s),"family",s.kind)!="vine") continue;
      if (std::abs(state.position.x-s.pivot.x)>.28 ||
          state.position.y<s.pivot.y-support_tolerance || state.position.y>s.pivot.y+6.3125) continue;
      const Vec3 g{s.pivot.x,state.position.y,0};
      const Path grip{state.position,(g-state.position)/dt,{}};
      bool blocked=false;
      for (const auto& solid:sources.solids) if (sweep(grip,b,solid,dt).time<dt-eps) blocked=true;
      if (blocked || !clear(sources.solids,b,g)) continue;
      state.position=g; state.velocity={}; state.grounded=false; state.support.clear();
      state.motion=Motion::Climb; state.runtime["vine"]=id;
      state.runtime["stomp_chain"]=0;
      event(EventKind::Contact,id,"grip","climb");
      break;
    }
  }
  if (input.fresh(Action::Jump)) {
    if (wet() && now()-number(state.runtime,"stroke",-1000)>=30-eps) {
      state.velocity.y=4.5;
      state.runtime["stroke"]=now();
      event(EventKind::Sound,state.cell,"stroke","stroke");
    } else if (state.grounded && !crouch()) {
      double launch=9+2*std::min(std::abs(state.velocity.x),9.375)/9.375;
      const auto spring_land=number(state.runtime,"spring_land",-1000);
      const auto spring_release=number(state.runtime,"spring_release",-1000);
      const auto* mount=actor(state.support);
      const bool spring=mount && mount->family=="spring" && spring_land>spring_release;
      if (spring) {
        const auto age=now()-spring_land;
        launch=age>=18-eps && age<=24+eps ? 12 : 7;
        state.runtime["spring_release"]=now();
        state.runtime["spring_press"]=std::clamp(age/24.,0.,1.);
        event(EventKind::Sound,mount->id,"spring","spring");
      } else {
        event(EventKind::Sound,state.cell,"jump","jump");
      }
      state.velocity.y=launch;
      for (const auto& s:sources.solids) if (s.id==state.support) {
        state.velocity.x+=s.velocity.x;
        if (!spring) state.velocity.y+=s.velocity.y;
        break;
      }
      state.grounded=false; state.support.clear(); state.motion=Motion::Air;
      state.runtime["jumping"]=true;
      state.runtime["released"]=!input.down(Action::Jump);
    } else if (state.motion==Motion::Climb) {
      state.motion=Motion::Air; state.velocity={};
    }
  }
  if (!input.down(Action::Jump) && field(state.runtime,"jumping")==true &&
      state.velocity.y>0) state.runtime["released"]=true;
  if (input.fresh(Action::Fire) && state.form==Form::Ranged && spec.enabled("ranged") &&
      now()-number(state.runtime,"last_fire",-1000)>=24-eps) {
    std::size_t count=0;
    const auto& bodies=field(state.runtime,"bodies");
    for (const auto& p:bodies) if (string(p,"kind")=="fire" && number(p,"until")>now()) ++count;
    if (count<2 && clear(sources.solids,centered(Vec3(.008)),
                          state.position+Vec3(0,crouch()?.45:.8,0))) {
      sources.fire(now());
      event(EventKind::Sound,state.cell,"fire","fire");
    }
  }
}

void Step::add(Contact kind,double time,const std::string& id,Vec3 n,const std::string& other) {
  if (time>=-eps && time<=limit+eps && !handled.count({kind,contact_key(kind,id,other)}))
    contacts.push_back({kind,std::clamp(time,0.,limit),id,other,n});
}

Path Step::movement() {
  Path p{state.position,state.velocity,{}};
  supporting=nullptr;
  if (state.motion==Motion::Climb) {
    p.v={0,input.down(Action::Climb)?2.5:input.down(Action::Consent)?-2.5:0,0};
    const auto id=string(state.runtime,"vine");
    const auto& vine=spec.encounters.at(id);
    const double end=p.v.y>=0 ? vine.pivot.y+6.3125 : vine.pivot.y;
    const auto t=plane(p.p.y,p.v.y,0,end,limit,p.v.y>=0?1:-1);
    add(Contact::LeaveSupport,t,"vine");
    return p;
  }

  const double direction=std::abs(p.v.x)>eps ? sign(p.v.x) : axis();
  supporting=state.grounded ? support_at(sources.solids,p.p,body(),state.support,direction) : nullptr;
  if (state.grounded && !supporting) {
    state.runtime["low_hull"]=crouch() && !clear(sources.solids,hull(state.form),state.position);
    state.grounded=false; state.support.clear();
    if (!wet()) state.motion=Motion::Air;
  }
  const bool run=spec.enabled("platformer.run") && input.down(Action::Run);
  const double max_speed=wet()?3.6:running_speed(run);
  const double dir=axis();
  double speed=dir*max_speed;
  if (crouch()) speed*=.45; // Shared platformer crouch_speed.
  if (!state.grounded && !wet() && dir==0) speed=p.v.x;
  const double accel=wet()?(dir==0?6:9):
    state.grounded?(dir==0?20:sign(p.v.x)==-dir?30:15):8;
  if (!state.grounded && !wet() && dir!=0 && sign(p.v.x)==dir && std::abs(p.v.x)>max_speed) speed=p.v.x;
  // Same movement target as the shared platformer; keep a distinct time knot for
  // integration at the limit so braking integrates the triangular travel.
  p.a.x=sign(speed-p.v.x)*accel;
  if (std::abs(p.a.x)>eps) add(Contact::Limit,(speed-p.v.x)/p.a.x,"horizontal");
  if (supporting) {
    const auto& s=*supporting;
    state.support=s.id;
    const auto sample=support_sample(s,body(),p.p.x);
    p.p.y=s.top(sample);
    state.position.y=p.p.y;
    p.v.x+=s.velocity.x;
    const bool follows_slope=(sample>s.bounds.min.x+eps ||
        (direction>0 && std::abs(sample-s.bounds.min.x)<=eps)) &&
        (sample<s.bounds.max.x-eps || (direction<0 && std::abs(sample-s.bounds.max.x)<=eps));
    const double slope=follows_slope ? s.slope : 0.;
    p.v.y=s.velocity.y+slope*(p.v.x-s.velocity.x);
    p.a.y=slope*p.a.x;
    const auto edge_body=body();
    add(Contact::LeaveSupport,plane(p.p.x,p.v.x-s.velocity.x,p.a.x,s.bounds.max.x-edge_body.min.x,limit,1),s.id);
    add(Contact::LeaveSupport,plane(p.p.x,p.v.x-s.velocity.x,p.a.x,s.bounds.min.x-edge_body.max.x,limit,-1),s.id);
    // Split a supported sweep when its relevant foot reaches a profile knot.
    for (const auto& segment:sources.solids) {
      if (!segment.profiled || std::abs(segment.slope)<=eps) continue;
      if (!overlap(translated(edge_body,p.p),segment.bounds,2)) continue;
      const double foot=support_sample(segment,edge_body,0);
      for (const double x:{segment.bounds.min.x,segment.bounds.max.x}) {
        for (const int dir:{-1,1}) {
          const auto t=plane(p.p.x,p.v.x,p.a.x,x-foot,limit,dir);
          if (t>eps) add(Contact::Limit,t,"profile/"+segment.id+"/"+std::to_string(x));
        }
      }
    }
    state.runtime["carry_x"]=s.velocity.x;
  } else {
    state.runtime["carry_x"]=0;
    const bool live_jump=field(state.runtime,"jumping")==true;
    p.a.y=wet()?-6:p.v.y>eps && live_jump?(field(state.runtime,"released")==true?-36:-16):-24;
    const double cap=wet()?-3:-16;
    if (p.v.y>eps) add(Contact::Limit,-p.v.y/p.a.y,"apex");
    if (p.v.y>cap+eps) add(Contact::Limit,(cap-p.v.y)/p.a.y,"fall");
    else { p.v.y=cap; p.a.y=0; }
  }
  if (x_wall*p.v.x<=eps && x_wall*p.a.x<0) { p.v.x=0; p.a.x=0; }
  if (y_wall*p.v.y<=eps && y_wall*p.a.y<0) { p.v.y=0; p.a.y=0; }
  return p;
}

void Step::gather_terrain(const Path& p) {
  for (const auto& s:sources.solids) {
    if (&s==supporting && state.grounded) continue;
    const auto hit=sweep(p,body(),s,limit);
    if (s.hidden && hit.normal.y>=0) continue;
    if (state.grounded && hit.normal.x!=0 && hit.normal.y==0) {
      const auto pose=p.at(hit.time);
      const auto feet=body();
      const auto top=s.top(pose.x+(hit.normal.x<0?feet.max.x:feet.min.x),hit.time);
      if (std::abs(pose.y-top)<=eps) continue;
    }
    if (hit.time<=limit)
      add(Contact::Wall,hit.time,s.id,hit.normal,s.profiled ? std::to_string(s.bounds.min.x) : "");
  }
  for (const auto& [id, s]:spec.shapes) {
    if (!sources.cells.count(s.cell)) continue;
    if (has(s.mask,"lethal") || has(s.mask,"kill")) {
      add(Contact::Lethal,sweep(p,body(),{id,s.cell,s.mask,s.bounds},limit,true).time,id);
    }
  }
  if (state.position.y<=-6) add(Contact::Lethal,0,state.cell+"/fall");
  else add(Contact::Lethal,plane(p.p.y,p.v.y,p.a.y,-6,limit,-1),state.cell+"/fall");
  // Only incident physical Walk apertures cut the cell's end faces.
  // Local consent sockets and scene art carry no open-boundary authority.
  for (const int direction:{-1,1}) {
    const double face=direction>0?cell().bounds.max.x:cell().bounds.min.x;
    const double reach=direction>0?body().max.x:body().min.x;
    double t=plane(p.p.x,p.v.x,p.a.x,face-reach,limit,direction);
    // A swimmer may turn back before their trailing hull clears DC. Close the
    // west face at the root in that case, without snapping the arrival forward.
    const auto dc=spec.edges.find("8-4-DC");
    if (direction<0 && dc!=spec.edges.end() && state.cell==dc->second.to &&
        p.p.x+reach<face-eps)
      t=plane(p.p.x,p.v.x,p.a.x,face,limit,direction);
    if (t>limit) continue;
    bool passage=false;
    for (const auto& [id,e]:spec.edges) {
      if (!e.walk || !e.has_aperture || (e.from!=state.cell && e.to!=state.cell)) continue;
      if (std::abs(face-vec(field(e.data,"source_stage_xyz"),(e.aperture.min+e.aperture.max)*.5).x)>eps) continue;
      if (!walk_direction(e,direction)) continue;
      Bounds envelope=e.aperture;
      envelope.min.x=-never; envelope.max.x=never;
      if (fit(translated(body(),p.at(t)),envelope)) passage=true;
    }
    if (direction>0 && field(state.runtime,"result").is_string() &&
        kiln(spec,state.cell).is_object()) passage=true;
    const bool has_wall=std::any_of(sources.solids.begin(),sources.solids.end(),[&](const Solid& s) {
      return s.cell==state.cell && s.mask=="seal" && face>=s.bounds.min.x-eps && face<=s.bounds.max.x+eps;
    });
    if (!passage && !has_wall)
      add(Contact::Wall,t,state.cell+(direction>0?"/east-wall":"/west-wall"),Vec3(-direction,0,0));
  }

  if (spec.enabled("swim") && !wet() && state.motion!=Motion::Climb && field(cell().data,"wet").is_object()) {
    const auto& water=field(cell().data,"wet");
    auto bounds=box(field(water,"xyz"));
    bounds.min.x+=cell().origin_x; bounds.max.x+=cell().origin_x;
    bounds.max.y-=number(water,"hysteresis",.05);
    // Water ownership begins at root entry. The swimmer keeps its incoming signed motion.
    const auto skip=field(state.runtime,"emerged")==state.cell;
    if (!skip || p.v.x<0) {
      const Bounds point{{-eps,0,-eps},{eps,.001,eps}};
      add(Contact::Wet,sweep(p,point,{"",state.cell,"",bounds},limit,true).time,state.cell);
    }
  }
}

void Step::gather_sources(const Path& p) {
  for (const auto& a:sources.actors) {
    if (a.solid || a.family=="vine" || (!a.hurt && !a.top && a.phase!="inert" && a.kind!="item")) continue;
    if (a.wet && !wet()) continue;
    if (!sources.cells.count(a.cell) && !(a.source=="5-1-B-E02" && state.cell=="5-1-C")) continue;
    const auto relative=Path{p.p-a.path.p,p.v-a.path.v,p.a-a.path.a};
    if (a.kind=="item") {
      const bool blocked=field(field(state.runtime,"pickup_hold"),a.id.c_str())==true;
      if (blocked && overlap(translated(body(),relative.p),a.body)) continue;
      if (blocked) state.runtime["pickup_hold"].erase(a.id);
      add(Contact::Item,sweep(relative,body(),{a.id,a.cell,"",a.body},limit,true).time,a.id);
      continue;
    }
    if (a.phase=="inert") {
      const double delay=number(field(field(state.runtime,"actors"),a.id.c_str()),"inert_at",now())+600-now();
      add(Contact::Wake,std::max(0.,delay)*dt,a.id);
    }
    const auto hit=sweep(relative,body(),{a.id,a.cell,"",a.body},std::min(limit,a.expires),true);
    if (hit.time>=a.expires-eps) continue;
    if (a.phase=="inert" && hit.normal.x!=0 && state.grounded && axis()==-sign(hit.normal.x)) {
      add(Contact::Actor,hit.time,a.id,hit.normal,"kick");
    } else if (a.hurt || (a.top && hit.normal.y>0)) {
      add(Contact::Actor,hit.time,a.id,hit.normal);
    }
  }
  for (const auto& [id,r]:spec.rewards) {
    if (r.cell!=state.cell || !r.has_bounds || (!r.feature.empty() && !spec.enabled(r.feature))) continue;
    if (has(r.kind,"block") || has(r.kind,"bump")) continue;
    const auto& raw=source_data(r);
    const bool goal=r.kind=="Delivery marker" || string(raw,"kind")=="Delivery marker";
    if (goal && !spec.stages.empty() &&
        std::none_of(spec.edges.begin(),spec.edges.end(),[&](const auto& row) {
          const auto& edge=row.second;
          return edge.from==state.cell && edge.kind=="Ordinary one-way" &&
                 (edge.feature.empty() || spec.enabled(edge.feature));
        })) continue;
    if (!goal && string(raw,"dependency")!="P01") continue;
    if (!goal && (state.paid.count(id+"|disc|0") || field(field(state.runtime,"used"),id.c_str())==true)) continue;
    const auto hit=sweep(p,body(),{id,r.cell,"",r.bounds},limit,!goal);
    if (goal && hit.time<=limit) {
      const double feet=p.at(hit.time).y;
      const auto vx=p.velocity(hit.time).x;
      if ((vx<=eps && (std::abs(vx)>eps || p.a.x<=eps)) ||
          feet<r.bounds.min.y-eps || feet>r.bounds.max.y+eps) continue;
    }
    add(goal?Contact::Goal:Contact::Pickup,hit.time,id);
  }
  for (const auto& a:sources.actors) {
    if (!(a.projectile || a.kind=="item" || a.kind=="child" || a.phase=="slide" ||
          a.phase=="carrier" || a.phase=="walker" || a.phase=="arrival" || a.family=="straight flier")) continue;
    if (a.expires<=limit) add(Contact::Expire,a.expires,a.id);
    if (a.kind=="item" || a.kind=="child" || a.phase=="slide" || a.phase=="carrier" ||
        a.phase=="walker" || a.phase=="arrival") {
      const double floor=-6-a.body.min.y;
      add(Contact::Expire,a.path.p.y<=floor ? 0 :
          plane(a.path.p.y,a.path.v.y,a.path.a.y,floor,limit,-1),a.id);
    }
    for (const auto& s:sources.solids) {
      if (s.hidden) continue;
      const auto hit=sweep(a.path,a.body,s,std::min(limit,a.expires));
      add(Contact::BodyWall,hit.time,a.id,hit.normal,s.id);
    }
    if (a.friendly || a.phase=="slide") {
      for (const auto& victim:sources.actors) {
        if (victim.id==a.id || (a.friendly ? !victim.shot : !victim.shell)) continue;
        if (a.friendly && a.wet!=victim.wet) continue;
        if (a.phase=="slide" && victim.phase=="slide") continue;
        const auto& schedule=kiln(spec,victim.cell);
        Bounds target=victim.body;
        if (victim.family=="kiln_guardian") {
          if (!a.friendly || a.path.v.x<=eps || !guardian_hit_eligible(victim)) continue;
          target=translated(box(field(field(schedule,"ranged"),"west_vulnerable_face_xyz")),-victim.path.p);
          target.max.x=target.min.x+.0001;
        }
        const Path relative{a.path.p-victim.path.p,a.path.v-victim.path.v,a.path.a-victim.path.a};
        const auto hit=sweep(relative,a.body,{victim.id,victim.cell,"",target},std::min(limit,a.expires),true);
        if (victim.family=="kiln_guardian" && hit.time<=limit) {
          const auto& open=field(schedule,"candidate_vulnerability");
          if (!open.is_array() || open.size()!=2) continue;
          auto phase=wrap(now()+hit.time/dt,number(schedule,"period_ticks"));
          if (phase<open[0].get<double>() && now()>=number(schedule,"period_ticks")) phase+=number(schedule,"period_ticks");
          if (phase<open[0].get<double>() || phase>=open[1].get<double>()) continue;
        }
        if (hit.time<a.expires-eps) add(a.friendly?Contact::Attack:Contact::Shell,hit.time,a.id,hit.normal,victim.id);
      }
    }
  }
}

bool valid_prefix(const Edge& e,int prefix) {
  if (e.prefix_forbidden>=0 && prefix==e.prefix_forbidden) return false;
  if (e.prefix_required>=0) return prefix==e.prefix_required;
  if (e.id=="7-4-wrong-1") return prefix!=1;
  if (e.id=="7-4-wrong-2") return prefix!=0;
  if (e.id=="8-4-wrong-1") return prefix!=0;
  if (e.id=="8-4-wrong-2") return prefix!=1;
  if (e.id=="4-4-wrong-2") return true;
  return e.id!="8-4-DC" || prefix==2;
}
bool clear_edge(const Edge& e) { return e.kind=="Ordinary one-way" || e.kind=="Terminal"; }

void Step::gather_progress(const Path& p) {
  for (const auto& [id,e]:spec.edges) {
    if (e.from!=state.cell && !(e.walk && e.to==state.cell)) continue;
    if (!e.feature.empty() && !spec.enabled(e.feature)) continue;
    if (!valid_prefix(e,state.prefix) || !e.has_aperture || clear_edge(e) || id=="2-1-vine" ||
        id=="4-4-wrong-1") continue;
    const auto base=vec(field(e.data,"source_stage_xyz"),(e.aperture.min+e.aperture.max)*.5);
    if (e.walk) {
      const int dir=e.from==state.cell?1:-1;
      if (!walk_direction(e,dir)) continue;
      const double x=number(e.data,"trigger_plane_stage_x",base.x);
      const auto t=plane(p.p.x,p.v.x,p.a.x,x,limit,dir);
      if (t>limit) continue;
      if (fit(translated(body(),p.at(t)),e.aperture))
        add(Contact::Walk,t,id,{},dir==1?e.to:e.from);
      else add(Contact::Wall,t,id,Vec3(-dir,0,0));
      continue;
    }
    if (!consent || !state.grounded || !spec.enabled("transfer_consent")) continue;
    if (has(e.kind,"one-way") && !spec.enabled("shortcut")) continue;
    if (string(state.runtime,"consent_episode")==id) continue;
    const double tolerance=number(field(e.data,"signed_event"),"consent_root_center_tolerance_x",.25);
    if (std::abs(state.position.x-base.x)>tolerance+eps ||
        std::abs(state.position.y-base.y)>support_tolerance+eps) continue;
    if (fit(translated(body(),state.position),e.aperture))
      add(Contact::Transfer,0,id);
  }
  if (spec.enabled("checkpoint") && field(state.runtime,"checkpoint").is_null()) {
    const auto id="CP-"+state.stage;
    const auto& c=field(field(spec.cases,"checkpoint_bindings"),id.c_str());
    if (c.is_object() && (state.cell==state.stage+"-B")) {
      const auto at=vec(field(c,"stage_xyz"),{cell().origin_x+3,0,0});
      const auto t=plane(p.p.x,p.v.x,p.a.x,at.x,limit,1);
      const auto fit_box=box(field(c,"fit_envelope_xyz"));
      const bool landing=t<=limit && std::any_of(contacts.begin(),contacts.end(),[&](const Candidate& hit) {
        return hit.kind==Contact::Wall && hit.normal.y>eps && std::abs(hit.t-t)<=eps;
      });
      if (t<=limit && (id=="CP-2-2" ? wet() : !wet() && (state.grounded || landing))) {
        const auto feet=p.at(t);
        const auto& band=field(c,"clear_foot_zone_y");
        const bool in_band=!band.is_array() || band.size()!=2 ||
          (feet.y>=band[0].get<double>()-eps && feet.y<=band[1].get<double>()+eps);
        if (in_band && fit(translated(body(),feet),fit_box)) add(Contact::Checkpoint,t,id);
      }
    }
  }
  const auto& schedule=kiln(spec,state.cell);
  if (!wet() && state.grounded && kiln_eligible(state.cell)) {
    const auto release=box(field(schedule,"release_stage_trigger_xyz"),
                           box(field(schedule,"release_trigger_xyz")));
    const auto hit=sweep(p,body(),{"",state.cell,"",release},limit,true);
    const auto& anchors=field(schedule,"release_root_full_padded_flat_min_x");
    const double supported_x=cell().origin_x+(anchors.is_array() && anchors.size()==2 ?
      anchors[state.form==Form::Base?0:1].get<double>() : 24.6);
    const auto crossing=plane(p.p.x,p.v.x,p.a.x,supported_x,limit,1);
    const double time=p.p.x<supported_x-eps ? std::max(hit.time,crossing) : hit.time;
    if (time<=limit && p.velocity(time).x>eps && std::abs(p.at(time).y)<=support_tolerance &&
        overlap(translated(body(),p.at(time)),release,0)) {
      add(Contact::Release,time,string(schedule,"release",state.cell+"-RELEASE"));
    }
  }
  if (field(state.runtime,"result").is_string() && schedule.is_object()) {
    const double x=cell().bounds.max.x;
    const double t=plane(p.p.x,p.v.x,p.a.x,x,limit,1);
    add(Contact::Goal,t,string(schedule,"outgoing"));
    const double presentation=cell().origin_x+number(schedule,"presentation_x",29);
    if (p.p.x<presentation-eps)
      add(Contact::Limit,plane(p.p.x,p.v.x,p.a.x,presentation,limit,1),"kiln-presentation");
  }
}

void Step::gather(const Path& p) {
  gather_terrain(p);
  gather_sources(p);
  gather_progress(p);
}


void Step::land(const Candidate& contact) {
  if (contact.normal.y<=0) return;
  const bool from_water=wet();
  bool drying=false;
  if (from_water && (state.cell=="2-2-C" || state.cell=="7-2-C" || state.cell=="8-4-C")) {
    const double x=state.position.x-cell().origin_x;
    drying=state.cell=="8-4-C" ?
      contact.id=="8-4-C/surface/2" && x>=2.6 && x<=3.75 :
      contact.id==state.cell+"/surface/5" && x>=24.32 && x<25 &&
      std::abs(state.position.y)<=support_tolerance;
  }
  if (drying || !from_water) {
    state.grounded=true; state.support=contact.id;
    state.motion=crouch() || field(state.runtime,"low_hull")==true ? Motion::Crouch : Motion::Ground;
    state.runtime["low_hull"]=false;
    state.runtime["jumping"]=false;
    state.runtime["stomp_chain"]=0;
    if (const auto* a=actor(contact.id); a && a->family=="spring" &&
        now()-number(state.runtime,"spring_release",-1000)>=12-eps)
      state.runtime["spring_land"]=now();
    if (drying) {
      state.runtime["emerged"]=state.cell;
      event(EventKind::Contact,contact.id,"emergence","emerge");
    }
  } else y_wall=1;
  state.velocity.y=0;
}

void Step::bump(const std::string& id) {
  const auto found=spec.rewards.find(id);
  if (found==spec.rewards.end()) {
    const auto shape=spec.shapes.find(id);
    const bool brick=shape!=spec.shapes.end() && (has(shape->second.mask,"breakable") || has(shape->second.kind,"brick"));
    if (brick && state.form!=Form::Base) {
      state.runtime["blocks"][id]="broken";
      event(EventKind::Contact,id,"break","break");
    } else if (brick) {
      event(EventKind::Contact,id,"bump","bump");
    }
    return;
  }
  const auto& reward=found->second;
  const auto& raw=source_data(reward);
  const auto kind=string(raw,"kind",reward.kind);
  const bool timed=has(kind,"Timed");
  if (timed && !spec.enabled("timed_block")) return;
  if (!reward.feature.empty() && !spec.enabled(reward.feature)) return;
  if (!timed && field(field(state.runtime,"used"),id.c_str())==true) return;
  const auto dependency=string(raw,"dependency");
  if (timed || kind=="Disc block") {
    auto& timers=state.runtime["timed"][id];
    const double first=number(timers,"first",now()), last=number(timers,"last",-1000);
    if (timed && (now()-first>=960-eps || now()-last<42-eps)) return;
    const int count=int(number(raw,"declared_count",1));
    for (int ordinal=0;ordinal<count;++ordinal) {
      if (credit(id,"disc",ordinal,200,1)) {
        timers={{"first",first},{"last",now()}};
        if (!timed) state.runtime["used"][id]=true;
        state.runtime["bump_time"][id]=now();
        event(EventKind::Contact,id,"bump","bump");
        break;
      }
    }
    return;
  }
  if (!spec.enabled("power_ejection")) return;
  std::string phase;
  if (has(kind,"Hidden")) phase="life";
  else if (has(kind,"Invincibility") && spec.enabled("star")) phase="star";
  else if (dependency=="P02/P03" || has(kind,"Upgrade")) phase=state.form==Form::Base?"growth":"ranged";
  else if (has(kind,"Growth")) phase="growth";
  else return;
  if (phase=="ranged" && !spec.enabled("ranged")) return;
  if (phase=="life" && state.paid.count(id+"|life|0")) return;
  const auto& socket=field(raw,"socket_xyz");
  if (!socket.is_array()) return;
  const std::string item=id+"/item";
  sources.spawn(item,state.cell,"item",vec(socket),vec(field(raw,"ejection_v_xyz")),
    vec(field(raw,"ejection_a_xyz")),vec(field(raw,"item_whd"),Vec3(.2)),
    now()+number(raw,"release_after_bump_ticks",30),1e12);
  state.runtime["bodies"][item]["power"]=phase;
  state.runtime["used"][id]=true;
  state.runtime["bump_time"][id]=now();
  event(EventKind::Contact,id,"bump","bump");
}

void Step::pickup(const Candidate& contact) {
  if (contact.kind==Contact::Pickup) {
    state.runtime["used"][contact.id]=true;
    if (credit(contact.id,"disc",0,200,1)) event(EventKind::Pickup,contact.id,"disc","disc");
    return;
  }
  const auto* item=actor(contact.id);
  if (!item) return;
  const auto& id=item->source;
  const auto& phase=item->phase;
  const double prior_star=number(state.runtime,"star_until",-1);
  if (phase=="growth" || phase=="ranged") {
    if ((phase=="growth" && state.form!=Form::Base) || (phase=="ranged" && state.form==Form::Ranged)) {
      sources.retire(*item);
      return;
    }
    const Form new_form=phase=="growth"?Form::Grown:Form::Ranged;
    const auto enlarged=hull(new_form,crouch() || field(state.runtime,"low_hull")==true);
    bool free=clear(sources.solids,enlarged,state.position);
    for (const auto& a:sources.actors) {
      if (!a.hurt || a.id==item->id || a.wet!=wet()) continue;
      if (overlap(translated(enlarged,state.position),translated(a.body,a.path.p))) free=false;
    }
    if (!free) {
      state.runtime["pickup_hold"][item->id]=true;
      return;
    }
    state.form=new_form;
  }
  if (phase=="star") {
    if (now()+1200<=prior_star+eps) {
      sources.retire(*item);
      return;
    }
    state.runtime["star_until"]=std::max(prior_star,now()+1200);
    if (now()>=prior_star-eps) {
      state.runtime["star_chain"]=0;
      state.runtime["star_victims"]=Json::object();
    }
  }
  const bool fresh=credit(id,phase,0,1000,0,phase=="life"?1:0);
  event(EventKind::Pickup,id,phase,phase=="life"?"life":"power").data={{"fresh_credit",fresh}};
  sources.retire(*item);
}

void Step::defeat(const Entity& a,const std::string& cause) {
  const auto source=spec.encounters.find(a.source);
  const auto& raw=source!=spec.encounters.end() ? source_data(source->second) : Json{};
  int points=int(number(raw,"default_credit",a.kind=="dart"?200:100));
  std::string phase="defeat";
  const bool top=cause=="stomp";
  if (top && (a.phase=="slide" || a.phase=="inert")) {
    auto& per=state.runtime["actors"][a.source];
    per["phase"]="inert"; per["p"]=pack(a.path.p); per["v"]=pack({});
    per["inert_at"]=now(); per["kick_chain"]=0;
    return;
  }
  if (top && has(a.family,"wing_carrier") && a.phase!="carrier") {
    phase="wing-strip"; points=400;
    auto& per=state.runtime["actors"][a.source];
    per["phase"]="carrier"; per["p"]=pack(a.path.p); per["v"]=pack(a.path.v);
  } else if (top && spec.enabled("shell") && (has(a.family,"carrier") || a.phase=="carrier")) {
    phase="retract";
    auto& per=state.runtime["actors"][a.source];
    per["phase"]="inert"; per["p"]=pack(a.path.p); per["v"]=pack({});
    per["inert_at"]=now(); per["kick_chain"]=0;
  } else if (a.family=="straight flier") {
    state.runtime["actors"][a.source]["dead"]=true;
  } else {
    if (a.kind=="child") phase="child";
    sources.retire(a);
  }

  int rung=0;
  int life=0;
  if (top && spec.enabled("stomp_award_chain")) {
    const int chain=int(number(state.runtime,"stomp_chain"));
    static const std::array<int,9> ladder{100,200,400,500,800,1000,2000,4000,5000};
    auto& targets=state.runtime["stomp_victims"];
    if (chain==0) targets=Json::object();
    const auto stamp=a.source+"|"+phase;
    if (!targets.contains(stamp)) {
      targets[stamp]=true;
      if (phase!="wing-strip" && a.family!="straight flier") points=chain<9 ? ladder[chain] : 0;
      rung=chain+1;
      life=chain>=9;
      state.runtime["stomp_chain"]=rung;
    }
  }
  if (has(cause,"shell/") && spec.enabled("shell_award_chain")) {
    auto& owner=state.runtime["actors"][cause.substr(6)];
    static const std::array<int,7> ladder{500,800,1000,2000,4000,5000,8000};
    const int chain=int(number(owner,"kick_chain"));
    auto& targets=owner["kick_victims"];
    if (!targets.contains(a.source)) {
      targets[a.source]=true;
      points=chain<7?ladder[chain]:0;
      rung=chain+1;
      life=chain>=7;
      owner["kick_chain"]=rung;
    }
  }
  if (credit(a.source,phase,0,points)) {
    if (rung) transaction.events.back().data["rung"]=rung;
    if (life) credit(a.source,top?"stomp-life/"+phase:"shell-life/"+phase,0,0,0,1);
    if (top && rung==5) event(EventKind::Achievement,a.source,phase,"stomp_five");
    if (has(cause,"shell/") && rung==3) event(EventKind::Achievement,a.source,phase,"shell_three");
  }
  if (cause=="star") {
    auto& touched=state.runtime["star_victims"];
    if (!touched.contains(a.source)) {
      touched[a.source]=true;
      const int count=int(number(state.runtime,"star_chain"))+1;
      state.runtime["star_chain"]=count;
      if (count==3) event(EventKind::Achievement,a.source,phase,"invincible_three");
    }
  }
}

void Step::shell(const Candidate& c) {
  const auto* a=actor(c.id);
  if (!a) return;
  auto& per=state.runtime["actors"][a->source];
  per["phase"]="slide"; per["kicked_at"]=now(); per["kick_chain"]=0;
  per["kick_victims"]=Json::object();
  per["sequence"]=number(per,"sequence")+1;
  per["kick_dir"]=-sign(c.normal.x);
  per["p"]=pack(a->path.p); per["v"]=pack({-sign(c.normal.x)*8,0,0});
  event(EventKind::Contact,a->source,"kick","kick");
}

bool Step::wake(const Entity& a) {
  const Bounds upright{{-.5,0,-.35},{.5,.85,.35}};
  if (!clear(sources.solids,upright,a.path.p)) return false;
  const auto world=translated(upright,a.path.p);
  if (overlap(world,translated(body(),state.position))) return false;
  for (const auto& other:sources.actors)
    if (a.id!=other.id && (other.hurt || other.phase=="inert") &&
        overlap(world,translated(other.body,other.path.p))) return false;
  auto& per=state.runtime["actors"][a.id];
  per["phase"]="carrier"; per["kick_chain"]=0;
  per["v"]=pack({number(per,"kick_dir",state.facing)*1.2,0,0});
  event(EventKind::Contact,a.id,"wake");
  return true;
}

void Step::body_wall(const Candidate& c) {
  const auto* a=actor(c.id);
  if (!a) return;
  auto v=a->path.v;
  if (a->kind=="item" || a->phase=="slide" || a->phase=="carrier" || a->phase=="walker" ||
      a->phase=="arrival" || a->kind=="child") {
    if (c.normal.y>0) {
      v.y=0;
      if (a->kind=="item") {
        v={};
        auto& b=state.runtime["bodies"][a->id];
        b["park"]=true; b["a"]=pack({});
      }
      if (a->kind=="child") {
        auto& b=state.runtime["bodies"][a->id];
        b["park"]=true; b["a"]=pack({});
      }
    }
    if (c.normal.x!=0) {
      v.x=a->phase=="slide" || a->phase=="walker" || a->phase=="carrier" || a->kind=="child" ? -v.x : 0;
      if (a->phase=="slide") event(EventKind::Contact,a->source,"rebound","rebound");
    }
    if (c.normal.y<0) v.y=0;
    auto& b=a->kind=="item" || a->kind=="child" ? state.runtime["bodies"][a->id] :
                                                   state.runtime["actors"][a->source];
    b["v"]=pack(v);
  } else if (a->friendly && c.normal.y>0) {
    state.runtime["bodies"][a->id]["v"]=pack({v.x,4,0});
  } else if (a->kind=="pod" && c.normal.y>0) {
    const auto root=a->path.p+Vec3(0,a->body.min.y+.35,0);
    sources.retire(*a);
    sources.spawn(a->id+"/child",a->cell,"child",root,{1.2,0,0},{0,-24,0},{.75,.7,.6},now()+18,1e12);
  } else {
    sources.retire(*a);
  }
}

bool Step::traverse(const Edge& edge) {
  const auto from=state.cell;
  if (edge.walk && !walk_direction(edge,from==edge.from?1:-1)) return false;
  const auto dest=from==edge.from ? edge.to : edge.from;
  const bool same=spec.cells.count(dest) && spec.cells.at(dest).stage==state.stage;
  const bool velocity=edge.walk || edge.carry_velocity || edge.id=="8-4-correct-2";
  if (!same && !edge.walk) {
    auto& e=event(EventKind::Transfer,edge.id,"shortcut","transfer");
    e.edge=edge.id; e.data={{"destination",dest},{"shortcut",true}};
    state.runtime["finished"]=true;
    ended=true;
    return true;
  }
  if (!spec.cells.count(dest)) return false;
  if (!edge.walk) {
    if (!edge.has_arrival || !state.grounded ||
        !fit(translated(body(),state.position),edge.aperture)) return false;
    const auto next=terrain(spec,state,{dest});
    const bool arriving_wet=edge.id=="8-4-correct-2";
    const auto* floor=arriving_wet ? nullptr : support_at(next,edge.arrival,body(),{});
    const bool arriving_crouched=crouch() && floor;
    if (!clear(next,hull(state.form,arriving_crouched),edge.arrival)) return false;
    state.position=edge.arrival;
    state.runtime["camera_x"]=edge.arrival.x;
    state.runtime["camera_cell"]=dest;
    state.runtime["emerged"]=nullptr;
    if (!velocity) state.velocity={};
    state.grounded=false; state.support.clear();
    state.motion=arriving_wet ? Motion::Wet : Motion::Air;
    state.runtime["jumping"]=false;
    if (floor) {
      state.grounded=true;
      state.support=floor->id;
      state.motion=arriving_crouched ? Motion::Crouch : Motion::Ground;
    }
    if (edge.lock_ticks>0) {
      state.lock_ticks=edge.lock_ticks+1;
      state.runtime["blocked"]=input.held|bit(Action::Consent);
      input.held=0; input.pressed=0;
      locked=true;
    }
    state.runtime["consent_episode"]=edge.id;
    consent=false;
    x_wall=y_wall=0;
  }
  if (edge.walk && !fit(translated(body(),state.position),edge.aperture)) return false;
  if (edge.prefix_after>=0) state.prefix=edge.prefix_after;
  state.cell=dest;
  sources.enter(dest,now());
  state.runtime["stomp_chain"]=0;
  for (auto& a:state.runtime["actors"]) if (a.is_object()) a["kick_chain"]=0;
  auto& e=event(EventKind::Transfer,edge.id,edge.walk?"walk":"local",edge.walk?"":"transfer");
  e.edge=edge.id;
  e.data={{"from",from},{"destination",dest},{"prefix",state.prefix},{"position",pack(state.position)},
          {"velocity",pack(state.velocity)},{"lock_ticks",edge.lock_ticks}};
  return true;
}

void Step::result(const std::string& id,const std::string& branch) {
  if (!kiln_eligible(state.cell)) return;
  state.runtime["result"]=branch;
  const auto& schedule=kiln(spec,state.cell);
  auto& e=event(branch=="ranged"?EventKind::KilnRanged:EventKind::KilnBridge,state.cell,branch,"release");
  e.data={{"kiln_hits",state.kiln_hits},{"clock",state.clock_ticks},
          {"contact",id},
          {"ending",state.stage=="8-4"},{"presentation",field(schedule,"presentation_xyz")},
          {"dispatch",field(schedule,"dispatch_xyz")}};
  auto& bodies=state.runtime["bodies"];
  if (bodies.is_object()) for (auto it=bodies.begin();it!=bodies.end();) {
    if (string(*it,"kind")!="item") it=bodies.erase(it);
    else ++it;
  }
}

void Step::clear_goal(const Source& goal) {
  const auto& raw=source_data(goal);
  const double height=goal.bounds.max.y-goal.bounds.min.y;
  const double fraction=height>0 ? (state.position.y-goal.bounds.min.y)/height : 0;
  const int band=std::clamp(int(fraction*5),0,4);
  static const std::array<int,5> points{100,400,800,2000,5000};
  const int units=(std::max(0,state.clock_ticks)+47)/48;
  const int digit=units%10;
  const int burst=digit==1 || digit==3 || digit==6 ? digit : 0;
  credit(goal.id,"goal",0,points[band]+int(number(raw,"timer_multiplier",50))*units+burst*500);
  auto& e=event(EventKind::Clear,goal.id,"delivery","goal");
  for (const auto& [id,edge]:spec.edges) if (edge.from==state.cell && clear_edge(edge)) {
    e.edge=id; break;
  }
  e.data={{"band",band},{"clock",units},{"bursts",burst},{"marker_fraction",std::clamp(fraction,0.,1.)}};
  state.runtime["finished"]=true;
  ended=true;
}
void Step::resolve(std::vector<Candidate>& group) {
  std::sort(group.begin(),group.end(),[](const Candidate& a,const Candidate& b) {
    return std::tie(a.kind,a.id,a.other)<std::tie(b.kind,b.id,b.other);
  });
  const auto star=now()+eps<number(state.runtime,"star_until",-1);
  const bool protected_now=now()+eps<number(state.runtime,"hurt_until",-1);
  const bool cutoff=state.clock_ticks==1 && elapsed>=dt-eps && spec.enabled("clock") &&
    !field(state.runtime,"result").is_string();
  const auto lethal=std::find_if(group.begin(),group.end(),[](const auto& c){return c.kind==Contact::Lethal;});
  std::set<std::string> stopped, victims, shots, obstructed, expired;
  std::vector<const Candidate*> attacks, tops, stars, threats, kicks;
  const Candidate* goal=nullptr;
  const Candidate* release=nullptr;
  std::vector<const Candidate*> transfers;
  const Candidate* checkpoint=nullptr;
  int fifth=0;

  for (const auto& c:group) {
    if (c.kind==Contact::BodyWall || c.kind==Contact::Expire) obstructed.insert(c.id);
    if (c.kind==Contact::Expire) expired.insert(c.id);
    if (c.kind==Contact::Goal && !goal) goal=&c;
    if (c.kind==Contact::Release && !release) release=&c;
    if (c.kind==Contact::Transfer || c.kind==Contact::Walk) transfers.push_back(&c);
    if (c.kind==Contact::Checkpoint && !checkpoint) checkpoint=&c;
  }
  for (const auto& c:group) {
    if (c.kind!=Contact::Attack && c.kind!=Contact::Shell) continue;
    if (obstructed.count(c.id) || shots.count(c.id) || victims.count(c.other)) continue;
    const auto* victim=actor(c.other);
    if (!victim) continue;
    if (victim->family=="kiln_guardian" && (c.kind!=Contact::Attack ||
        !guardian_hit_eligible(*victim) || state.kiln_hits+fifth>=5)) continue;
    if (c.kind==Contact::Attack) shots.insert(c.id);
    if (victim->family=="kiln_guardian") ++fifth;
    else victims.insert(c.other);
    attacks.push_back(&c);
  }
  const bool fifth_result=fifth>0 && state.kiln_hits+fifth>=5;
  if (fifth_result) for (const auto* attack:attacks) {
    const auto* target=actor(attack->other);
    if (target && target->family=="kiln_guardian") victims.insert(target->id);
  }
  for (const auto& c:group) {
    if (c.kind!=Contact::Actor || victims.count(c.id)) continue;
    const auto* a=actor(c.id);
    if (!a) continue;
    if (a->projectile && obstructed.count(c.id)) continue;
    if (c.other=="kick") { kicks.push_back(&c); continue; }
    const bool kick_grace=a->phase=="slide" &&
      now()+eps<number(field(field(state.runtime,"actors"),a->source.c_str()),"kicked_at")+18;
    if (star && a->star) { stars.push_back(&c); victims.insert(c.id); }
    else if (!wet() && a->top && c.normal.y>eps && state.velocity.y-a->path.v.y<-eps &&
             !state.grounded && enabled_key(spec,"platformer.stomp","stomp")) {
      tops.push_back(&c); victims.insert(c.id);
    } else if (a->hurt && !protected_now && !star && !kick_grace) threats.push_back(&c);
  }
  if (lethal!=group.end()) { die(lethal->id,false,fifth_result); return; }
  if (!threats.empty() && state.form==Form::Base) { die(threats.front()->id,false,fifth_result); return; }
  if (cutoff && !goal && !release && !fifth_result) { die(state.stage,true); return; }

  if (!threats.empty()) {
    state.form=Form::Base;
    if (crouch()) state.motion=Motion::Ground;
    state.runtime["low_hull"]=false;
    state.runtime["hurt_until"]=now()+240;
    state.runtime["stomp_chain"]=0;
    event(EventKind::Hurt,threats.front()->id,"shrink","hurt");
  }
  for (const auto* c:attacks) {
    const auto* victim=actor(c->other);
    if (!victim) continue;
    if (c->kind==Contact::Attack) {
      sources.retire(*actor(c->id));
      auto& e=event(EventKind::ShotHit,victim->source,"hit","hit");
      if (victim->family=="kiln_guardian") {
        state.kiln_hits=std::min(5,state.kiln_hits+1);
        e.ordinal=state.kiln_hits;
      } else defeat(*victim,"shot");
    } else {
      event(EventKind::ShellHit,victim->source,"defeat","hit").data={{"carrier",c->id}};
      defeat(*victim,"shell/"+c->id);
    }
  }
  for (const auto* c:stars) defeat(*actor(c->id),"star");
  for (const auto& c:group) if (c.kind==Contact::Actor && !victims.count(c.id)) {
    const auto* a=actor(c.id);
    if (a && a->projectile && a->hurt) sources.retire(*a);
  }
  for (const auto* c:tops) {
    const auto* a=actor(c->id);
    event(EventKind::Stomp,a->source,a->phase,"stomp");
    defeat(*a,"stomp");
  }
  if (!tops.empty()) {
    state.velocity.y=3.5;
    state.motion=Motion::Air; state.grounded=false; state.support.clear();
    state.runtime["jumping"]=false;
    y_wall=0;
  }
  std::set<std::string> woken;
  for (const auto& c:group) if (c.kind==Contact::Wake && !victims.count(c.id))
    if (const auto* a=actor(c.id); a && wake(*a)) woken.insert(c.id);
  if (kicks.size()==1 && !woken.count(kicks.front()->id)) shell(*kicks.front());

  for (const auto& c:group) {
    switch (c.kind) {
      case Contact::Expire:
        if (const auto* a=actor(c.id)) sources.retire(*a);
        break;
      case Contact::Wall:
        if (c.normal.y>0) {
          if (tops.empty()) land(c);
        } else if (c.normal.y<0) {
          if (state.velocity.y>0) bump(c.id);
          state.velocity.y=std::min(0.,state.velocity.y);
          y_wall=-1;
          state.position.y-=skin;
          state.runtime["jumping"]=false;
        }
        if (c.normal.x!=0 && std::abs(c.normal.y)<eps) {
          state.velocity.x=0;
          x_wall=sign(c.normal.x);
          state.position.x+=x_wall*skin;
        }
        break;
      case Contact::BodyWall:
        if (!expired.count(c.id) && !shots.count(c.id) && !victims.count(c.id) &&
            stopped.insert(c.id).second) body_wall(c);
        break;
      case Contact::Wet:
        state.motion=Motion::Wet; state.grounded=false; state.support.clear();
        state.runtime["emerged"]=nullptr; state.runtime["jumping"]=false;
        state.runtime["stomp_chain"]=0;
        event(EventKind::Contact,c.id,"wet-entry");
        break;
      case Contact::LeaveSupport: {
        if (const auto* a=actor(c.id); a && a->family=="spring" &&
            number(state.runtime,"spring_land",-1000)>number(state.runtime,"spring_release",-1000)) {
          state.runtime["spring_release"]=now();
          state.runtime["spring_press"]=std::clamp((now()-number(state.runtime,"spring_land",now()))/24.,0.,1.);
        }
        const auto* next=support_at(sources.solids,state.position,body(),{},sign(state.velocity.x));
        if (next && next->id!=c.id && c.id!="vine") {
          state.support=next->id;
          state.grounded=true;
          break;
        }
        state.runtime["low_hull"]=crouch() && !clear(sources.solids,hull(state.form),state.position);
        state.grounded=false; state.support.clear();
        state.motion=wet()?Motion::Wet:Motion::Air;
        if (c.id=="vine") state.velocity={};
        else state.velocity.x+=number(state.runtime,"carry_x");
        break;
      }
      case Contact::Item:
      case Contact::Pickup:
        pickup(c);
        break;
      case Contact::Limit:
        if (c.id=="kiln-presentation" && field(state.runtime,"kiln_presentation").is_null()) {
          state.runtime["kiln_presentation"]=true;
          event(EventKind::Contact,state.cell,"presentation");
        }
        break;
      default: break;
    }
  }
  if (fifth_result) result(string(kiln(spec,state.cell),"warden"),"ranged");
  else if (release) result(release->id,"bridge");
  else if (goal && spec.rewards.count(goal->id)) clear_goal(spec.rewards.at(goal->id));
  else if (goal && field(state.runtime,"result").is_string() && spec.edges.count(goal->id)) {
    auto& e=event(EventKind::Clear,state.cell,string(state.runtime,"result"));
    e.edge=goal->id;
    state.runtime["finished"]=true;
    ended=true;
  }
  else {
    std::sort(transfers.begin(),transfers.end(),[](const auto* a,const auto* b){return a->id<b->id;});
    for (const auto* transfer:transfers) {
      const auto& edge=spec.edges.at(transfer->id);
      if (traverse(edge)) return;
      if (edge.walk) {
        x_wall=edge.from==state.cell ? -1 : 1;
        state.position.x+=x_wall*skin;
        state.velocity.x=0;
      }
    }
    if (checkpoint && (checkpoint->id=="CP-2-2" ? wet() : state.grounded)) {
      const auto& binding=field(field(spec.cases,"checkpoint_bindings"),checkpoint->id.c_str());
      if (fit(translated(body(),state.position),box(field(binding,"fit_envelope_xyz")))) {
        state.runtime["checkpoint"]=checkpoint->id;
        event(EventKind::Checkpoint,checkpoint->id,"latched","checkpoint");
      }
    }
  }
}

AttemptTransaction Step::run() {
  if (!spec.cells.count(state.cell) || field(state.runtime,"finished")==true ||
      (input.owner==ActionOwner::Menu && state.lock_ticks<=0)) return std::move(transaction);
  if (spec.enabled("clock") && state.clock_ticks<=0 && !field(state.runtime,"result").is_string()) {
    die(state.stage,true);
    return std::move(transaction);
  }
  start();
  controls();
  while (elapsed<dt-eps && !ended) {
    sources.refresh(elapsed);
    limit=dt-elapsed;
    const auto knot=sources.next_knot(elapsed);
    if (knot<=limit) limit=knot;
    contacts.clear();
    const auto path=movement();
    gather(path);
    if (knot<=limit) add(Contact::Limit,knot,"source/"+std::to_string(now()+knot/dt));
    const auto first=std::min_element(contacts.begin(),contacts.end(),[](const auto& a,const auto& b) {
      return a.t<b.t;
    });
    const double spent=first==contacts.end()?limit:first->t;
    const double carry=state.grounded?number(state.runtime,"carry_x"):0;
    state.position=path.at(spent);
    state.position.z=0;
    state.velocity=path.velocity(spent);
    state.velocity.x-=carry;
    sources.advance(elapsed,spent);
    for (auto& a:sources.actors) {
      a.path.p=a.path.at(spent);
      a.path.v=a.path.velocity(spent);
    }
    elapsed+=spent;
    if (first==contacts.end()) break;
    std::vector<Candidate> group;
    for (const auto& contact:contacts) if (std::abs(contact.t-spent)<=eps) {
      group.push_back(contact);
      handled.insert({contact.kind,contact_key(contact.kind,contact.id,contact.other)});
    }
    resolve(group);
  }
  state.runtime["load_owner"]=state.support;
  ++state.tick;
  if (state.lock_ticks>0) --state.lock_ticks;
  if (spec.enabled("clock") && state.clock_ticks==1 && !ended && !field(state.runtime,"result").is_string())
    die(state.stage,true);
  const auto episode=string(state.runtime,"consent_episode");
  if (spec.edges.count(episode)) {
    const auto& e=spec.edges.at(episode);
    if (e.from!=state.cell || !overlap(e.aperture,translated(body(),state.position)))
      state.runtime.erase("consent_episode");
  }
  sources.refresh(elapsed-dt,true);
  sources.publish();
  for (const auto& [id,r]:spec.rewards) {
    if (r.cell!=state.cell || !r.has_pivot) continue;
    const auto& raw=source_data(r);
    const auto kind=string(raw,"kind",r.kind);
    const bool block=field(raw,"source_box_xyz").is_array();
    const bool disc=string(raw,"dependency")=="P01" && r.has_bounds;
    if (!block && !disc && kind!="Delivery marker") continue;
    const bool used=field(field(state.runtime,"used"),id.c_str())==true;
    const bool hidden=has(kind,"Hidden") && !used;
    Vec3 where=r.pivot+r.visual_offset;
    const double age=state.tick-number(field(state.runtime,"bump_time"),id.c_str(),-100);
    if (block && age>=0 && age<24) where.y+=.08*std::sin(gd::PI*age/24.);
    state.poses[id]={id,r.cell,block?(used?"spent":"ready"):disc?"disc":"goal",where,{},1,
      !hidden && (block || !used) && field(field(state.runtime,"blocks"),id.c_str())!="broken"};
  }
  const double prior=number(state.runtime,"camera_x",state.position.x);
  const bool same_camera=field(state.runtime,"camera_cell")==state.cell;
  state.runtime["camera_x"]=same_camera && spec.enabled("side.cam.no_back") ?
    std::max(state.position.x,prior) : state.position.x;
  state.runtime["camera_cell"]=state.cell;
  std::stable_sort(transaction.events.begin(),transaction.events.end(),[](const auto& a,const auto& b) {
    return std::make_tuple(a.toi,priority(a.kind),a.edge.empty()?a.source:a.edge,a.ordinal) <
           std::make_tuple(b.toi,priority(b.kind),b.edge.empty()?b.source:b.edge,b.ordinal);
  });
  return std::move(transaction);
}

} // namespace
} // namespace runtime

AttemptTransaction step_attempt(const CampaignSpec& spec,AttemptState& state,const InputFrame& input) {
  return runtime::Step(spec,state,input).run();
}

ViewSnapshot attempt_view(const CampaignSpec& spec,const AttemptState& s) {
  ViewSnapshot view;
  view.screen=Screen::Play;
  view.cell=s.cell; view.stage=s.stage; view.form=s.form; view.motion=s.motion; view.tick=s.tick;
  view.visit=s.visit;
  view.harder=s.harder;
  view.counters.stage=s.stage;
  view.counters.time=(std::max(0,s.clock_ticks)+47)/48;
  const double age=double(s.tick);
  auto phase=s.motion==Motion::Wet?"swim":s.motion==Motion::Climb?"climb":
    (s.motion==Motion::Crouch || runtime::field(s.runtime,"low_hull")==true)?"crouch":
    !s.grounded?(s.velocity.y>=0?"jump":"fall"):
    std::abs(s.velocity.x)>5.625?"run":std::abs(s.velocity.x)>.01?"walk":"idle";
  view.courier={"courier",s.cell,phase,s.position,s.velocity,s.facing,true};
  const double hurt=runtime::number(s.runtime,"hurt_until",-1)-age;
  view.courier.visible=!(hurt>0 && int(std::ceil(hurt/12))%2);
  for (const auto& [id,p]:s.poses) if (p.cell==s.cell && p.visible) view.poses.push_back(p);
  double x=runtime::number(s.runtime,"camera_x",s.position.x);
  double y=s.position.y+1;
  const auto cell=spec.cells.find(s.cell);
  if (cell!=spec.cells.end()) {
    const auto& b=cell->second.bounds;
    const auto& camera=runtime::field(cell->second.data,"cameras");
    const auto& limits=runtime::field(camera,"proposed_local_follow_center_x_limits");
    const auto& span=runtime::field(camera,"proposed_follow_span_wh");
    if (limits.is_array() && limits.size()==2) {
      const double left=cell->second.origin_x+limits[0].get<double>();
      const double right=cell->second.origin_x+limits[1].get<double>();
      x=std::clamp(x,std::min(left,right),std::max(left,right));
    } else x=b.max.x-b.min.x>24 ? std::clamp(x,b.min.x+12,b.max.x-12) : (b.min.x+b.max.x)*.5;
    if (span.is_array() && span.size()==2) view.camera.span={span[0].get<double>(),span[1].get<double>()};
    y=runtime::vec(runtime::field(camera,"proposed_entry_follow_target_xyz"),{0,y,0}).y;
  }
  view.camera.target={x,y,0};
  view.camera.eye=view.camera.target+Vec3(0,0,30);
  return view;
}

} // namespace roof_market
