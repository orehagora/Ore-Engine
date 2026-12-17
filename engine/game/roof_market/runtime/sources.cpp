#include "sources.h"

namespace roof_market::runtime {
namespace {

std::string family(const Source& s) { return string(source_data(s),"family",s.kind); }

Vec3 periodic(const Json& path, double age, const Source& s, double origin) {
  const auto& points = field(path,"points");
  const auto& spans = field(path,"segment_ticks");
  if (!points.is_array() || points.size() != spans.size()+1 || points.empty()) return s.pivot;
  auto point = [&](std::size_t i) -> Vec3 {
    return {origin+points[i][0].get<double>(), points[i][1].get<double>()-.12, s.pivot.z};
  };
  double t = wrap(age, number(path,"period"));
  // The saved idle time is shared between the boarding and receiving stops.
  double moving = 0;
  for (const auto& span:spans) moving += span.get<double>();
  const double waiting = std::max(0.,number(path,"period")-moving);
  const double near = number(path,"period")==1203 ? 96 : 158;
  t -= near;
  if (t <= 0) return point(0);
  for (std::size_t i=0;i<spans.size();++i) {
    if (i==2) {
      t-=std::max(0.,waiting-near);
      if (t<=0) return point(i);
    }
    const double duration = spans[i].get<double>();
    if (t < duration) {
      const double u=t/duration;
      return glm::mix(point(i),point(i+1),u*u*(3-2*u));
    }
    t-=duration;
  }
  return point(spans.size());
}

Vec3 authored_pose(const Source& s, const Json& tr, double age, double origin, double dir) {
  const auto f=family(s);
  const auto& raw=source_data(s);
  Vec3 p=s.pivot;
  if (tr.is_array() && !tr.empty() && has(f,"lift")) return periodic(tr[0],age,s,origin);
  if (!tr.is_object()) return p;
  if (f=="straight flier") return p+Vec3(3*wrap(age,360)*dt,0,0);
  if (has(f,"vertical")) {
    const auto& limits=field(tr,"y_minmax");
    if (limits.is_array() && limits.size()==2) {
      const double lo=limits[0],hi=limits[1];
      p.y=(lo+hi)*.5+(hi-lo)*.5*std::sin(gd::TAU*age/192.);
    }
    return p;
  }
  if (has(f,".hop")) {
    const double cycle=wrap(age,384);
    const double t=std::clamp(wrap(age,192)-36.,0.,48.)*dt;
    p.x+=dir*(cycle<192 ? 1.25*t : .5-1.25*t);
    p.y+=4.8*t-12*t*t;
    return p;
  }
  if (f=="emerging_swimmer" || f=="lava_jumper") {
    const double cycle=wrap(age,number(raw,"period_ticks"));
    const double t=(cycle-number(tr,"emit_tick"))*dt;
    if (t>=0) p+=vec(field(tr,"v_xyz"))*t+vec(field(tr,"a_xyz"))*(.5*t*t);
    if (f=="lava_jumper" && p.y < s.pivot.y) p.y=s.pivot.y;
    return p;
  }
  const auto& offsets=field(tr,"pose_offsets_y");
  if (offsets.is_array() && !offsets.empty()) {
    const double cycle=wrap(age,number(raw,"period_ticks"));
    for (std::size_t i=1;i<offsets.size();++i) {
      const double a=offsets[i-1][0], b=offsets[i][0];
      if (cycle<=b) {
        p.y+=std::lerp(offsets[i-1][1].get<double>(),offsets[i][1].get<double>(),(cycle-a)/(b-a));
        break;
      }
    }
    return p;
  }
  const auto hold=number(tr,"hold_ticks");
  if (age<hold) return p;
  const auto& path=hold>0 ? field(tr,"thereafter") : tr;
  const double lo=origin+number(path,"lo",p.x-origin), hi=origin+number(path,"hi",p.x-origin);
  const double width=hi-lo;
  if (width>eps) {
    const double phase0=dir>0 ? p.x-lo : 2*width-(p.x-lo);
    p.x=hi-std::abs(width-wrap(phase0+number(path,"speed_mps")*(age-hold)*dt,2*width));
  }
  if (has(f,"arc_thrower")) {
    const auto& arc=field(tr,"throw");
    const double t=std::max(0.,wrap(age,number(arc,"period_ticks"))-number(arc,"hop_tick"))*dt;
    p.y+=std::max(0.,number(arc,"hop_vy")*t-12*t*t);
  }
  return p;
}

bool active_actor(const std::string& f, const Json& raw, const Json& tr, double age) {
  if (age<0 || f=="straight dart corridor") return false;
  if (f=="straight flier") return wrap(age,360)<240;
  if (f=="emerging_swimmer" || f=="lava_jumper") {
    const double phase=wrap(age,number(raw,"period_ticks"))-number(tr,"emit_tick");
    const auto& window=field(tr,"active_age_ticks");
    return phase>=0 && window.is_array() && phase<window[1].get<double>();
  }
  return true;
}

std::string phase_at(const std::string& f, const Json& raw, const Json& tr, double age) {
  if (f=="emerging_swimmer" || f=="lava_jumper" || f=="launcher" || f=="dropper") {
    const double phase=wrap(age,number(raw,"period_ticks"));
    if (phase>=number(tr,"tell_tick") && phase<number(tr,"emit_tick")) return "tell";
    if (phase>=number(tr,"emit_tick")) return "active";
  }
  return "upright";
}

} // namespace

Sources::Sources(const CampaignSpec& campaign, AttemptState& attempt) : spec(campaign), state(attempt) {}

void Sources::enter(const std::string& cell, double time) {
  auto& admission=state.runtime["admission"];
  if (!admission.contains(cell)) admission[cell]=time;
}

double Sources::next_knot(double elapsed) const {
  const double now=state.tick+elapsed/dt;
  double next=never;
  auto offer=[&](double time) { if (time>now+eps) next=std::min(next,(time-now)*dt); };
  for (const auto& body:field(state.runtime,"bodies")) {
    offer(number(body,"born",now));
    offer(number(body,"until",now));
  }
  for (const auto& [id,s]:spec.encounters) {
    if (!cells.count(s.cell)) continue;
    const auto arrival=number(field(state.runtime,"admission"),s.cell.c_str(),-1);
    if (arrival<0) continue;
    const auto f=family(s);
    const auto& tr=field(source_data(s),"trajectory");
    const double age=std::max(0.,now-arrival);
    if (f=="straight flier") {
      const double base=arrival+std::floor(age/360)*360;
      offer(base+240); offer(base+360);
    } else if (has(f,"chase") || has(f,"pursuit")) {
      const double glide=number(tr,"entry_glide_ticks");
      const double period=number(source_data(s),"period_ticks",192);
      const double base=arrival+glide+std::floor(std::max(0.,age-glide)/period)*period;
      for (const auto phase:{0.,16.,40.,64.,period}) offer(base+phase);
    }
    const auto& per=field(field(state.runtime,"actors"),id.c_str());
    if (field(per,"phase")=="slide") offer(number(per,"kicked_at",now)+18);
  }
  return next;
}

void Sources::spawn(const std::string& id, std::string cell, std::string kind,
                    Vec3 p, Vec3 v, Vec3 a, Vec3 size, double born, double ttl) {
  state.runtime["bodies"][id]={{"cell",std::move(cell)},{"kind",std::move(kind)},
    {"p",pack(p)},{"v",pack(v)},{"a",pack(a)},{"whd",pack(size)},{"born",born},{"until",born+ttl}};
}

void Sources::fire(double time) {
  const double radius=.004;
  const double y=state.motion==Motion::Crouch ? .45 : .8;
  const std::string id="fire/"+std::to_string(state.tick);
  spawn(id,state.cell,"fire",state.position+Vec3(0,y,0),{state.facing*11,0,0},
        {0,-24,0},Vec3(radius*2),time,240);
  state.runtime["bodies"][id]["wet"]=state.motion==Motion::Wet;
  state.runtime["last_fire"]=time;
}

void Sources::retire(const Entity& actor) {
  if (actor.projectile || actor.kind=="item" || actor.kind=="child") {
    state.runtime["bodies"].erase(actor.id);
  } else if (actor.family=="emerging_swimmer" || actor.family=="lava_jumper" ||
             actor.family=="straight flier") {
    state.runtime["actors"][actor.source]["retired_cycle"]=number(field(state.runtime,"actors").at(actor.source),"cycle");
  } else if (actor.family=="dropper") {
    const auto& tr=field(source_data(spec.encounters.at(actor.source)),"trajectory");
    state.runtime["actors"][actor.source]["absent_until"]=number(state.runtime,"time",state.tick)+
      number(tr,"reentry_ticks_after_eligible_defeat",300);
  } else {
    state.runtime["actors"][actor.source]["dead"]=true;
  }
}

void Sources::refresh(double elapsed, bool for_snapshot) {
  cells={state.cell};
  for (const auto& [id,e]:spec.edges) {
    if (!e.walk || !e.has_aperture) continue;
    if (state.cell!=e.from && state.cell!=e.to) continue;
    if (state.position.x<e.aperture.min.x-1.5 || state.position.x>e.aperture.max.x+1.5) continue;
    cells.insert(e.from); cells.insert(e.to);
  }
  std::vector<glm::dvec2> windows;
  windows.emplace_back(state.position.x-1.5,state.position.x+1.5);
  for (const auto& b:field(state.runtime,"bodies")) {
    const double x=vec(field(b,"p")).x;
    windows.emplace_back(x-1.5,x+1.5);
  }
  solids=terrain(spec,state,cells,windows);
  actors.clear();
  const double now=state.tick+elapsed/dt;
  const bool kiln_latched=field(state.runtime,"result").is_string();
  if (!for_snapshot) state.runtime["time"]=now;
  for (const auto& [id,s]:spec.encounters) {
    const auto c=spec.cells.find(s.cell);
    if (c==spec.cells.end() || c->second.stage!=state.stage || !s.has_pivot) continue;
    const auto& raw=source_data(s);
    const auto& tr=field(raw,"trajectory");
    auto f=family(s);
    if (!s.feature.empty() && !spec.enabled(s.feature)) continue;
    if (f=="spring" && !spec.enabled("platformer.spring")) continue;
    if (f=="straight dart corridor") continue;
    if (!cells.count(s.cell) && f!="kiln_guardian") continue;
    auto& per=state.runtime["actors"][id];
    if (field(per,"dead")==true || number(per,"absent_until",-1)>now+eps) continue;
    const double arrival=number(field(state.runtime,"admission"),s.cell.c_str(),-1);
    const bool local=has(f,"swimmer") || has(f,"vine") || f=="dropper" ||
      f=="straight flier" || !field(tr,"hold_ticks").is_null();
    if (local && arrival<0) continue;
    const double age=std::max(0.,now-(local ? arrival : 0));
    const double period=number(tr,"cycle_ticks",number(raw,"period_ticks",f=="straight flier" ? 360 : 1));
    const double cycle=std::floor(age/std::max(1.,period));
    per["cycle"]=cycle;
    if (!active_actor(f,raw,tr,age) || number(per,"retired_cycle",-1)==cycle) continue;
    const double dir=number(raw,"dir_initial_x",1);
    const double origin=c->second.origin_x;
    const auto p=authored_pose(s,tr,age,origin,dir);
    const auto q=authored_pose(s,tr,age+1,origin,dir);
    Entity a;
    a.id=id; a.cell=s.cell; a.kind="actor"; a.family=f; a.source=id;
    a.body=translated(s.bounds,-s.pivot);
    a.path={p,(q-p)/dt,{}};
    a.phase=phase_at(f,raw,tr,age);
    if (f=="straight flier") a.expires=(240-wrap(age,360))*dt;
    auto masks=string(raw,"contact_masks");
    if (masks.empty() && field(raw,"contact_masks").is_array()) {
      for (const auto& mask:field(raw,"contact_masks")) if (mask.is_string())
        masks+=" "+mask.get<std::string>();
    }
    const bool immune=has(f,"immune") || (state.harder && spec.enabled("repeat") &&
                        (id=="3-1-B-E02" || id=="3-1-B-E03" || id=="3-1-B-E04"));
    if (immune) a.family="immune_carrier";
    a.top=has(masks,"top") && !has(masks,"unsafe") && !has(masks,"no stomp");
    a.shot=has(masks,"shot") && !has(masks,"immune") && !immune;
    a.star=has(masks,"star"); a.shell=has(masks,"shell") || immune;
    a.wet=field(tr,"wet_only")==true;
    if (a.wet) a.top=false;
    a.hurt=!has(masks,"trigger only") && !has(masks,"support only") && f!="spring" && f!="launcher";
    const bool mover=has(f,"lift");
    a.solid=mover || f=="spring" || f=="launcher";
    if (f=="arc_thrower") {
      const auto& arc=field(tr,"throw");
      if (age>=number(arc,"pursuit_after_ticks",576) && !field(tr,"lo").is_null()) {
        a.path.p.x=number(per,"pursuit_x",p.x);
        const double destination=std::clamp(state.position.x,origin+number(tr,"lo"),origin+number(tr,"hi"));
        const double speed=number(arc,"pursuit_speed_cap",1.8);
        a.path.v.x=std::clamp((destination-a.path.p.x)/dt,-speed,speed);
      }
    }
    if (f=="kiln_guardian") {
      if (kiln_latched) continue;
      const auto& schedule=kiln(spec,s.cell);
      a.body=translated(box(field(schedule,"warden_stage_hurt_xyz"),
                            box(field(schedule,"guardian_hurt_xyz"),s.bounds)),-s.pivot);
      a.top=a.star=a.shell=false;
      a.shot=true;
      const auto attacks=field(schedule,"attacks");
      const double kPeriod=number(schedule,"period_ticks",600);
      for (const auto& attack:attacks) {
        const double active=wrap(now,kPeriod);
        const double tel=number(attack,"T"), emit=number(attack,"E"), recover=number(attack,"R");
        if (active>=tel && active<recover) a.phase=active<emit ? "tell" : string(attack,"attack","attack");
        const auto instance=string(attack,"instance");
        if (!for_snapshot && std::abs(active-emit)<eps &&
            number(field(per,"emissions"),instance.c_str(),-1)!=now) {
          const double radius=number(attack,"radius",.18);
          per["emissions"][instance]=now;
          spawn(id+"/"+instance+"/"+std::to_string(state.tick),s.cell,
            "hostile",vec(field(attack,"socket_xyz")),vec(field(attack,"v_xyz")),
            vec(field(attack,"a_xyz")),Vec3(2*radius),now,number(attack,"max_age_ticks"));
        }
      }
      if (!cells.count(s.cell)) continue;
    }
    if (mover && (has(f,"weight") || has(f,"balance"))) {
      const double y=number(per,"loaded_y",s.pivot.y);
      const bool balance=has(f,"balance");
      const bool own=string(state.runtime,"load_owner")==id;
      const bool peer=balance && has(string(state.runtime,"load_owner"),s.cell+"-E") && !own;
      const double bottom=balance ? -.12 : s.pivot.y-(id=="7-4-B-E01" ? 1 : number(tr.is_array() && !tr.empty()?tr[0]:Json{},"lower_after",241)*dt-dt);
      const double top=balance ? 3.88 : s.pivot.y;
      a.path.p.y=y;
      a.path.v.y=(std::clamp(y+((peer?1:0)-(own?1:0))*(balance?.06:1.)*dt,bottom,top)-y)/dt;
      a.phase="deck";
    }
    if (f=="spring") {
      const double contact=number(state.runtime,"spring_land",-1000);
      const double release=number(state.runtime,"spring_release",-1000);
      const double press=std::clamp((now-contact)/24.,0.,1.);
      const double restore=std::clamp((now-release)/12.,0.,1.);
      const bool owned=string(state.runtime,"load_owner")==id;
      const double depth=number(tr,"compression_m",.12);
      if (owned && release<contact) {
        a.path.p.y-=depth*press;
        a.path.v.y=press<1 ? -depth/(24*dt) : 0;
        a.phase="compressed";
      } else if (release>=contact && restore<1) {
        a.path.p.y-=depth*number(state.runtime,"spring_press")*(1-restore);
        a.path.v.y=depth*number(state.runtime,"spring_press")/(12*dt);
        a.phase="release";
      }
    }
    if (has(f,"chase") || has(f,"pursuit")) {
      const double glide=number(tr,"entry_glide_ticks");
      const double cphase=wrap(std::max(0.,age-glide),number(raw,"period_ticks",192));
      const auto xr=field(tr,"horizontal_clamp"), yr=field(tr,"vertical_clamp");
      a.path.p=vec(field(per,"p"),s.pivot);
      if (age<glide) a.path.v={number(tr,"entry_glide_mps"),0,0};
      else {
        const auto scan=field(tr,"scan_ticks");
        const double scan_end=scan.is_array() ? scan[1].get<double>() : 16;
        if (!for_snapshot && std::abs(cphase-scan_end)<eps &&
            std::abs(number(per,"scanned_at",-1000)-now)>eps) {
          Vec3 target=state.position+Vec3(0,(state.form==Form::Base?.525:.775),0);
          Vec3 delta=target-a.path.p;
          if (f=="pursuit swimmer") delta.y=0;
          const auto len=glm::length(delta);
          per["aim"]=pack(len>eps && std::abs(delta.x)<=number(tr,"acquisition_radius_x_m") ?
            delta/len : Vec3{});
          per["scanned_at"]=now;
        }
        const double speed=cphase<scan_end || cphase>=64 ? 0. :
          number(tr,"speed_burst_mps")*std::min(1.,(64-cphase)/24.);
        a.path.v=vec(field(per,"aim"))*speed;
        auto bound = [&](int axis,const Json& r,double shift) {
          if (!r.is_array() || r.size()!=2) return;
          const double x=a.path.p[axis];
          a.path.v[axis]=(std::clamp(x+a.path.v[axis]*dt,r[0].get<double>()+shift,r[1].get<double>()+shift)-x)/dt;
        };
        bound(0,xr,origin); bound(1,yr,0);
        a.phase=cphase<scan_end ? "scan" : cphase<40 ? "burst" : cphase<64 ? "glide" : "rest";
      }
    }
    if (f=="jar_threat") {
      const double phase=wrap(age,period);
      if (!for_snapshot && elapsed<eps && std::abs(phase-108)<eps) per["suppressed"]=
        std::abs(state.position.x-s.pivot.x)<=number(tr,"suppress_at_108_abs_root_dx_le");
      if (field(per,"suppressed")==true || a.path.p.y+a.body.max.y<=number(tr,"hurt_clip_min_y")) continue;
      a.body.min.y=std::max(a.body.min.y,number(tr,"hurt_clip_min_y")-a.path.p.y);
    }
    if (f=="launcher" || has(f,"arc_thrower") || f=="dropper") {
      const bool arc=has(f,"arc_thrower"), pod=f=="dropper";
      const auto& config=arc ? field(tr,"throw") : tr;
      const double phase=wrap(age,number(config,"period_ticks",period));
      const double emit=number(config,arc ? "release_tick" : "emit_tick");
      if (pod) {
        a.path.p=vec(field(per,"p"),s.pivot);
        const auto& range=field(config,"tracks_x_bounds");
        if (range.is_array()) {
          double target=std::clamp(state.position.x,origin+range[0].get<double>(),origin+range[1].get<double>());
          a.path.v.x=std::clamp((target-a.path.p.x)/dt,-2.,2.);
        }
      }
      if (!for_snapshot && elapsed<eps && std::abs(phase-number(config,"tell_tick"))<eps) {
        per["aim_x"]=state.position.x<a.path.p.x ? -1 : 1;
        if (f=="launcher") per["suppressed"]=std::abs(state.position.x-a.path.p.x)<=
          number(config,"suppression_root_dx_le");
      }
      if (!kiln_latched && !for_snapshot && elapsed<eps && std::abs(phase-emit)<eps &&
          number(per,"last_emit",-1)!=double(state.tick) &&
          (f!="launcher" || field(per,"suppressed")!=true)) {
        per["last_emit"]=state.tick;
        Vec3 socket=vec(field(config,f=="launcher" ? "muzzle_offset_xyz" : "socket_offset_xyz"));
        Vec3 v=vec(field(config,pod ? "pod_v_xyz" : "v_xyz"));
        if (arc) { const double aim=number(per,"aim_x",dir); v.x*=aim; socket.x*=aim; }
        const auto radius=number(config,pod ? "pod_radius" : "radius",.13);
        const std::string shot=id+"/"+std::to_string(state.tick);
        const auto& live=field(state.runtime,"bodies");
        bool busy=false;
        if (!arc && live.is_object()) for (auto it=live.begin();it!=live.end();++it)
          if (it.key().rfind(id+"/",0)==0 && number(*it,"until")>now) busy=true;
        if (!busy) spawn(shot,s.cell,f=="launcher" ? "dart" : pod ? "pod" : "hostile",
          a.path.p+socket,v,vec(field(config,pod ? "pod_a_xyz" : "a_xyz")),
          vec(field(config,"projectile_whd"),Vec3(2*radius)),now,
          number(config,pod ? "pod_ttl_ticks" : "ttl_ticks",240));
      }
    }
    if (f=="rotating_bar") {
      a.hurt=false;
      const auto& radii=field(tr,"bead_radii_from_pivot");
      unsigned bead=0;
      for (const auto& radius:radii) {
        Entity b=a;
        b.id+="/bead"+std::to_string(++bead); b.kind="bead"; b.hurt=true;
        const double r=radius.get<double>(), angle=gd::TAU*dir*age/period;
        const double d=gd::TAU*dir/period;
        const auto offset=[&](double w) { return Vec3(r*std::cos(w),r*std::sin(w),0); };
        b.path.p=s.pivot+offset(angle); b.path.v=(offset(angle+d)-offset(angle))/dt;
        b.body=centered(Vec3(2*number(tr,"bead_radius",.18)));
        actors.push_back(std::move(b));
      }
    }
    const bool walk_off=has(f,"walk_off") || has(f,"walk-off");
    if (!for_snapshot && (walk_off || field(tr,"missing_anchor_support")==true) &&
        field(per,"phase").is_null()) {
      per["phase"]=walk_off ? "walker" : "arrival";
      per["p"]=pack(s.pivot);
      per["v"]=pack(vec(field(tr,"initial_v_xyz"),{dir*number(tr,"speed_mps",1.2),0,0}));
    }
    const auto special=string(per,"phase");
    if (!special.empty()) {
      a.phase=special;
      a.path.p=vec(field(per,"p"),a.path.p);
      a.path.v=vec(field(per,"v"));
      if (special=="inert" || special=="slide") {
        const Vec3 whd{.85,.55,.70};
        a.body={{-whd.x/2,0,-whd.z/2},{whd.x/2,whd.y,whd.z/2}};
        a.top=true; a.hurt=special=="slide";
      }
      if (special=="carrier") {
        a.body={{-.5,0,-.35},{.5,.85,.35}};
      }
      if (special!="inert") {
        const auto world=translated(a.body,a.path.p);
        const Solid* floor=nullptr;
        for (const auto& solid:solids) {
          if (solid.hidden || !overlap(world,solid.bounds,0) || !overlap(world,solid.bounds,2)) continue;
          if (std::abs(solid.top(a.path.p.x)-world.min.y)<=support_tolerance) { floor=&solid; break; }
        }
        if (floor && a.path.v.y<=eps) {
          a.path.p.y=floor->top(a.path.p.x)-a.body.min.y;
          a.path.v.y=floor->slope*a.path.v.x;
        } else {
          a.path.a.y=a.path.v.y<=-16 ? 0 : -24;
          a.path.v.y=std::max(-16.,a.path.v.y);
        }
      }
    }
    if (a.solid && s.has_bounds) {
      if (mover && state.grounded && state.support==id && glm::dot(a.path.v,a.path.v)>eps) {
        const auto duration=std::max(dt-elapsed,eps);
        const Path carry{state.position,a.path.v,{}};
        double stop=duration;
        for (const auto& obstacle:solids) {
          if (obstacle.hidden) continue;
          stop=std::min(stop,sweep(carry,hull(state.form,state.motion==Motion::Crouch),
                                  obstacle,duration).time);
        }
        a.path.v*=stop/duration;
      }
      solids.push_back({id,s.cell,"piece",translated(a.body,a.path.p),a.path.v});
    }
    actors.push_back(std::move(a));
  }
  const auto& bodies=field(state.runtime,"bodies");
  for (auto it=bodies.begin(); bodies.is_object() && it!=bodies.end(); ++it) {
    const auto kind=string(*it,"kind");
    auto cell=string(*it,"cell");
    if (now+eps<number(*it,"born") || now>=number(*it,"until",never)-eps) continue;
    Entity a;
    a.id=it.key(); a.source=a.id.substr(0,a.id.find('/')); a.kind=kind; a.cell=cell;
    a.body=centered(vec(field(*it,"whd")));
    a.path={vec(field(*it,"p")),vec(field(*it,"v")),vec(field(*it,"a"))};
    if (a.source=="5-1-B-E02" && a.path.p.x>=64-eps) a.cell="5-1-C";
    a.expires=(number(*it,"until",never)-now)*dt;
    a.projectile=kind!="item" && kind!="child";
    a.friendly=kind=="fire";
    a.wet=field(*it,"wet")==true;
    a.hurt=a.projectile && !a.friendly;
    a.star=kind=="dart" || kind=="child";
    a.top=kind=="dart";
    if (kind=="child") { a.hurt=a.shot=a.shell=true; a.family="spiked_walker"; }
    a.phase=kind=="item" ? string(*it,"power") : kind;
    if (!cells.count(cell) && !cells.count(a.cell)) {
      if (!field(state.runtime,"result").is_string()) {
        auto offscreen=terrain(spec,state,{cell},windows);
        for (auto& solid:offscreen) if (std::none_of(solids.begin(),solids.end(),[&](const Solid& old){
          return old.id==solid.id && old.bounds.min==solid.bounds.min;
        })) solids.push_back(std::move(solid));
      }
    }
    if ((kind=="item" || kind=="child") && field(*it,"park")==true) {
      const auto bottom=a.path.p.y+a.body.min.y;
      const auto b=translated(a.body,a.path.p);
      bool supported=false;
      for (const auto& solid:solids) if (overlap(b,solid.bounds,0) && overlap(b,solid.bounds,2) &&
        std::abs(bottom-solid.top(a.path.p.x))<=support_tolerance) supported=true;
      if (!supported) {
        if (!for_snapshot) state.runtime["bodies"][a.id]["park"]=false;
        a.path.a.y=-24;
      }
    }
    actors.push_back(std::move(a));
  }
}

void Sources::advance(double elapsed, double duration) {
  const double now=state.tick+(elapsed+duration)/dt;
  state.runtime["time"]=now;
  for (const auto& a:actors) {
    if (a.kind=="bead") continue;
    const auto p=a.path.at(duration);
    const auto v=a.path.velocity(duration);
    const auto old=state.poses.find(a.id);
    const double facing=std::abs(v.x)>eps ? sign(v.x) : old!=state.poses.end() ? old->second.facing :
      spec.encounters.count(a.source) ? number(source_data(spec.encounters.at(a.source)),"dir_initial_x",1) : 1;
    state.poses[a.id]={a.id,a.cell,a.phase,p,v,facing,true};
    if (a.projectile || a.kind=="item" || a.kind=="child") {
      auto& b=state.runtime["bodies"][a.id];
      b["p"]=pack(p); b["v"]=pack(v); b["a"]=pack(a.path.a);
      if (a.source=="5-1-B-E02" && p.x>=64-eps) b["cell"]="5-1-C";
    } else {
      auto& per=state.runtime["actors"][a.id];
      if (has(a.family,"weight") || has(a.family,"balance")) per["loaded_y"]=p.y;
      if (has(a.family,"pursuit") || has(a.family,"chase") || a.family=="dropper") per["p"]=pack(p);
      if (a.family=="arc_thrower") per["pursuit_x"]=p.x;
      if (field(per,"phase").is_string()) { per["p"]=pack(p); per["v"]=pack(v); }
    }
  }
  auto& bodies=state.runtime["bodies"];
  if (bodies.is_object()) for (auto it=bodies.begin();it!=bodies.end();) {
    if (number(*it,"until",never)<=now+eps) it=bodies.erase(it);
    else ++it;
  }
}

void Sources::publish() {
  for (auto& [id,pose]:state.poses) pose.visible=false;
  for (const auto& a:actors) if (a.kind!="bead" && a.cell==state.cell) {
    auto old=state.poses.find(a.id);
    const auto v=a.path.v;
    const auto f=std::abs(v.x)>eps ? sign(v.x) : old==state.poses.end() ? 1 : old->second.facing;
    state.poses[a.id]={a.id,a.cell,a.phase,a.path.p,v,f,true};
  }
}

} // namespace roof_market::runtime
