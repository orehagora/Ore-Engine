#include "sources.h"

namespace roof_market {
namespace {

constexpr double seconds_per_tick=1.0/ticks_per_second;

CampaignSpec fixture() {
  CampaignSpec spec;
  spec.cells.emplace("A",Cell{"A","test","test",0,{{-4,-8,-1},{4,8,1}},Json::object()});
  spec.shapes.emplace("floor",CollisionShape{"floor","A","surface","terrain",{{-4,-.5,-1},{4,0,1}}});
  spec.features={{"platformer",true},{"platformer.run",true},{"platformer.stomp",true},
                 {"platformer.crouch",true},{"swim",true},{"visit_credit",true},
                 {"transfer_consent",true},{"checkpoint",true}};
  return spec;
}

AttemptState player(Vec3 p={}) {
  AttemptState s;
  s.stage="test"; s.cell="A"; s.position=p; s.visit=1;
  return s;
}

InputFrame input(ActionMask held=0,ActionMask pressed=0) {
  InputFrame f;
  f.owner=ActionOwner::Attempt; f.held=held; f.pressed=pressed;
  return f;
}

bool contains(const AttemptTransaction& t,EventKind kind) {
  return std::any_of(t.events.begin(),t.events.end(),[&](const auto& e){return e.kind==kind;});
}

Edge walk_edge(std::string id,std::string from,std::string to,double x,double bottom,double top) {
  Edge e;
  e.id=std::move(id); e.from=std::move(from); e.to=std::move(to); e.kind="Walk"; e.walk=true;
  e.has_aperture=true; e.aperture={{x-.77,bottom,-.44},{x+.77,top,.44}};
  e.data={{"source_stage_xyz",runtime::pack({x,0,0})}};
  return e;
}

Source disc(std::string id,double x) {
  Source d;
  d.id=std::move(id); d.cell="A"; d.kind="Exposed disc";
  d.has_bounds=true; d.bounds={{x,.3,-.18},{x+.28,1.3,.18}};
  d.data={{"dependency","P01"}};
  return d;
}

} // namespace

std::vector<std::string> runtime_checks() {
  std::vector<std::string> errors;
  auto check=[&](bool condition,const char* message) { if (!condition) errors.emplace_back(message); };
  auto near=[](double a,double b,double tolerance=1e-6) { return std::abs(a-b)<tolerance; };

  {
    const auto spec=fixture();
    for (const bool held:{false,true}) {
      auto s=player();
      double peak=0;
      for (int i=0;i<95;++i) {
        step_attempt(spec,s,input(held?bit(Action::Jump):0,i?0:bit(Action::Jump)));
        peak=std::max(peak,s.position.y);
      }
      check(near(peak,held?2.53125:1.125,.0002),held?"held jump apex":"released jump apex");
    }
  }
  {
    auto spec=fixture();
    spec.cells.at("A").bounds.max.x=1;
    spec.shapes.at("floor").bounds.max.x=1;
    spec.cells.emplace("B",Cell{"B","test","test",1,{{1,-8,-1},{5,8,1}},Json::object()});
    spec.shapes.emplace("floorB",CollisionShape{"floorB","B","surface","terrain",{{1,-.5,-1},{5,0,1}}});
    const auto e=walk_edge("AB","A","B",1,0,3);
    spec.edges.emplace(e.id,e);
    for (const double direction:{-1.,1.}) {
      auto s=player({1-direction*.015,.25,0});
      if (direction<0) s.cell="B";
      s.velocity={direction*3.6,0,0};
      const auto t=step_attempt(spec,s,input());
      check(s.cell==(direction>0?"B":"A") && contains(t,EventKind::Transfer) &&
            near(s.position.x,1+direction*.015) && near(s.velocity.x,direction*3.6) &&
            near(s.position.y,.25-12*seconds_per_tick*seconds_per_tick),
            "Walk retains the signed velocity and the fractional remainder");
    }
  }
  {
    auto spec=fixture();
    spec.shapes.clear();
    spec.cells.at("A").bounds.max.x=1;
    spec.cells.emplace("B",Cell{"B","test","test",1,{{1,-8,-1},{5,8,1}},Json::object()});
    const auto dc=walk_edge("8-4-DC","A","B",1,-1.937593,1.295001);
    spec.edges.emplace(dc.id,dc);
    for (const auto form:{Form::Base,Form::Grown}) {
      auto s=player({.985,-1.1,0});
      s.form=form; s.motion=Motion::Wet; s.prefix=2; s.velocity.x=3.6;
      const auto east=step_attempt(spec,s,input(bit(Action::Right)|bit(Action::Jump),bit(Action::Jump)));
      check(s.cell=="B" && contains(east,EventKind::Transfer) && s.prefix==2 &&
            s.motion==Motion::Wet && near(s.position.x,1.015) && near(s.velocity.x,3.6) &&
            near(s.velocity.y,4.45) && runtime::number(s.runtime,"stroke",-1)==0,
            "DC carries eastward wet movement, stroke and prefix in both forms");

      const double half=runtime::hull(form).max.x;
      for (const double x:{1.015,1+half+.015}) {
        s=player({x,-1.1,0});
        s.cell="B"; s.form=form; s.motion=Motion::Wet; s.prefix=2; s.velocity.x=-3.6;
        const auto west=step_attempt(spec,s,input(bit(Action::Left)));
        check(s.cell=="B" && !contains(west,EventKind::Transfer) && s.position.x>=1 &&
              near(s.velocity.x,0),"DC blocks westbound movement before and after trailing hull clearance");
      }
      for (const auto mode:{Motion::Wet,Motion::Air}) {
        s=player({1-half-.015,-1.1,0});
        s.form=form; s.motion=mode; s.prefix=mode==Motion::Wet?1:2; s.velocity.x=3.6;
        const auto blocked=step_attempt(spec,s,input(bit(Action::Right)));
        check(s.cell=="A" && !contains(blocked,EventKind::Transfer) && near(s.velocity.x,0),
              "DC closes its east boundary to a wrong prefix or a dry courier");
      }
      s=player({1-half-.015,.7,0});
      s.form=form; s.motion=Motion::Wet; s.prefix=2; s.velocity.x=3.6;
      const auto above=step_attempt(spec,s,input(bit(Action::Right)));
      check(s.cell=="A" && !contains(above,EventKind::Transfer) && near(s.velocity.x,0),
            "DC retains its finite vertical aperture for an eligible eastbound swimmer");
    }
  }
  {
    auto spec=fixture();
    auto s=player({0,.5,0});
    s.velocity.x=24;
    const auto d=disc("disc",.45);
    spec.rewards.emplace(d.id,d);
    spec.shapes.emplace("heat",CollisionShape{"heat","A","hazard","lethal_terrain",d.bounds});
    const auto t=step_attempt(spec,s,input());
    check(t.events.size()==1 && t.events.front().kind==EventKind::Lethal &&
          t.events.front().lives==-1 && !contains(t,EventKind::Credit),
          "same-time terrain veto emits exactly one debit");
    check(step_attempt(spec,s,input()).events.empty(),"a finished attempt cannot debit again");
    auto early=disc("earlier",.39);
    spec.rewards.emplace(early.id,early);
    s=player({0,.5,0}); s.velocity.x=24;
    const auto split=step_attempt(spec,s,input());
    check(contains(split,EventKind::Credit) && contains(split,EventKind::Lethal) &&
          split.events.front().source=="earlier" && split.events.back().source=="heat",
          "earlier credit survives a later lethal contact in the same active step");
  }
  {
    auto spec=fixture();
    spec.features["clock"]=true;
    auto s=player({0,.5,0});
    s.clock_ticks=1; s.velocity.x=12;
    auto goal=disc("goal",.425); goal.kind="Delivery marker";
    spec.rewards.emplace(goal.id,goal);
    const auto at_one=step_attempt(spec,s,input());
    check(contains(at_one,EventKind::Clear) && !contains(at_one,EventKind::Timeout),
          "last displayed unit accepts a legal terminal contact at the boundary");
    s=player({0,.5,0}); s.clock_ticks=1; s.velocity.x=12;
    spec.rewards.at("goal").kind="Exposed disc";
    const auto timeout=step_attempt(spec,s,input());
    check(contains(timeout,EventKind::Timeout) && !contains(timeout,EventKind::Credit),
          "timeout vetoes nonterminal credit at the same boundary");
  }
  {
    auto spec=fixture();
    Edge edge;
    edge.id="mouth"; edge.kind="Ordered transfer"; edge.from="A"; edge.to="A";
    edge.has_arrival=edge.has_aperture=true;
    edge.arrival={-2,0,0}; edge.aperture={{-.77,-.1,-.44},{.77,1.8,.44}};
    edge.data={{"source_stage_xyz",Json::array({0,0,0})}};
    edge.prefix_required=0; edge.prefix_after=1; edge.lock_ticks=48;
    spec.edges.emplace(edge.id,edge);
    auto s=player();
    step_attempt(spec,s,input(bit(Action::Consent)));
    check(s.prefix==0,"held contact cannot authorize a consent mouth");
    step_attempt(spec,s,input(bit(Action::Consent),bit(Action::Consent)));
    check(s.prefix==1 && s.lock_ticks==48 && near(s.position.x,-2),
          "fresh supported consent transfers and leaves all 48 active lock ticks");
    for (int i=0;i<48;++i) step_attempt(spec,s,input(bit(Action::Right),bit(Action::Right)));
    check(s.lock_ticks==0 && near(s.position.x,-2),"locked input cannot move the courier");
  }
  {
    auto spec=fixture();
    spec.shapes.at("floor").bounds={{-4,-5.5,-1},{4,-5,1}};
    auto s=player({0,-1,0});
    s.motion=Motion::Wet;
    for (int i=0;i<60;++i) step_attempt(spec,s,input(bit(Action::Jump)));
    check(near(s.position.y,-1.75) && near(s.velocity.y,-3),"wet reset sinks for 60 neutral ticks without a free stroke");
    const auto t=step_attempt(spec,s,input(bit(Action::Jump),bit(Action::Jump)));
    check(contains(t,EventKind::Sound) && near(s.velocity.y,4.45),"fresh wet stroke launches, then applies wet gravity");
  }
  {
    auto spec=fixture();
    spec.cells.at("A").origin_x=32;
    spec.cells.at("A").bounds={{32,-8,-1},{64,10,1}};
    spec.shapes.at("floor").bounds={{45,-.5,-1},{56,0,1}};
    Source deck;
    deck.id="7-4-B-E01"; deck.cell="A"; deck.kind="lift.weight";
    deck.has_pivot=deck.has_bounds=true;
    deck.pivot={44,.88,0}; deck.bounds={{43,.76,-1},{45,1,1}};
    deck.data={{"family","lift.weight"},{"contact_masks","+Y support only"}};
    spec.encounters.emplace(deck.id,deck);
    auto s=player({44,1,0});
    s.form=Form::Grown;
    step_attempt(spec,s,input());
    check(s.grounded && s.support==deck.id && near(s.position.y,1-1./120),
          "loaded deck carries its actual supported rider with one delta");
    for (int i=1;i<=120;++i) step_attempt(spec,s,input());
    check(s.grounded && s.support==deck.id && near(s.position.y,0),"loaded descent clamps on its signed lower datum");
  }
  {
    auto spec=fixture();
    const auto d=disc("disc",-.1);
    spec.rewards.emplace(d.id,d);
    auto s=player();
    s.paid.insert("disc|disc|0");
    check(!contains(step_attempt(spec,s,input()),EventKind::Credit),"paid disc stays paid after retry");
  }
  {
    auto spec=fixture();
    spec.features["kiln_result"]=spec.features["kiln_ranged"]=spec.features["ranged"]=true;
    spec.cells.at("A").bounds.max.x=32;
    spec.shapes.at("floor").bounds.max.x=32;
    spec.cells.emplace("B",Cell{"B","test","test",-8,{{-8,-8,-1},{-4,8,1}},Json::object()});
    const auto approach=walk_edge("approach","B","A",-4,0,3);
    spec.edges.emplace(approach.id,approach);
    Edge outgoing;
    outgoing.id="dispatch"; outgoing.from="A"; outgoing.kind="Terminal";
    spec.edges.emplace(outgoing.id,outgoing);
    Source warden;
    warden.id="warden"; warden.cell="A"; warden.kind="kiln_guardian";
    warden.has_pivot=warden.has_bounds=true; warden.pivot={2,0,0};
    warden.bounds={{1.6,0,-.55},{2.4,1.8,.55}};
    warden.data={{"family","kiln_guardian"},{"contact_masks","body hurt; west face only"}};
    spec.encounters.emplace(warden.id,warden);
    spec.cases["kilns"]["A"]={{"period_ticks",600},{"candidate_vulnerability",Json::array({0,600})},
      {"warden","warden"},{"prefix",2},{"outgoing",outgoing.id},
      {"release_stage_trigger_xyz",{{24.85,25.15},{0,1},{-.5,.5}}},
      {"attacks",Json::array({{{"instance","flame"},{"T",8},{"E",12},{"R",20},
                              {"socket_xyz",{2,5,0}},{"max_age_ticks",120}}})},
      {"ranged",{{"west_vulnerable_face_xyz",{{1.6,1.6},{0,1.8},{-.4,.4}}}}}};
    for (const std::string family:{"launcher","arc_thrower","dropper"}) {
      Source emitter;
      emitter.id=family; emitter.cell="A"; emitter.kind=family;
      emitter.has_pivot=emitter.has_bounds=true;
      emitter.pivot={3,5,0}; emitter.bounds={{2.8,4.8,-.2},{3.2,5.2,.2}};
      const Json trajectory={{"period_ticks",120},{"tell_tick",8},{"emit_tick",12},
        {"throw",{{"period_ticks",120},{"tell_tick",8},{"release_tick",12}}}};
      emitter.data={{"family",family},{"trajectory",trajectory}};
      spec.encounters.emplace(emitter.id,emitter);
    }
    auto fifth=[] {
      auto s=player({0,.5,0});
      s.velocity.x=12;
      s.kiln_hits=4; s.prefix=2;
      s.runtime["bodies"]["fire/recorded"]={{"cell","B"},{"kind","fire"},
        {"p",runtime::pack({1.55,1,0})},{"v",runtime::pack({12,0,0})},{"a",runtime::pack({})},
        {"whd",runtime::pack(Vec3(.008))},{"born",0},{"until",240}};
      return s;
    };
    auto s=fifth();
    for (const bool prior_admission:{false,true}) {
      s=fifth(); s.cell="B"; s.position={-4.1,.5,0}; s.velocity.x=0;
      if (prior_admission) s.runtime["admission"]["A"]=0;
      const auto adjacent=step_attempt(spec,s,input());
      const auto& traveling=runtime::field(runtime::field(s.runtime,"bodies"),"fire/recorded");
      check(s.kiln_hits==4 && !contains(adjacent,EventKind::ShotHit) &&
            !contains(adjacent,EventKind::KilnRanged) && runtime::field(s.runtime,"result").is_null() &&
            near(runtime::vec(runtime::field(traveling,"p")).x,1.65),
            "adjacent-cell overlap before or after admission leaves hit count and shot travel intact");
    }
    for (const char* disabled:{"ranged","kiln_ranged","kiln_result","warden_feature"}) {
      auto off=spec;
      off.encounters.at(warden.id).feature="warden_feature";
      off.features["warden_feature"]=true;
      off.features[disabled]=false;
      s=fifth();
      check(!contains(step_attempt(off,s,input()),EventKind::ShotHit) && s.kiln_hits==4,
            "disabled ranged, kiln or encounter eligibility prevents guardian hits");
    }
    s=fifth(); s.prefix=1;
    check(!contains(step_attempt(spec,s,input()),EventKind::ShotHit) && s.kiln_hits==4,
          "wrong kiln prefix prevents accumulating guardian hits");
    s=fifth(); s.runtime["started"]=true;
    check(!contains(step_attempt(spec,s,input()),EventKind::ShotHit) && s.kiln_hits==4,
          "kiln ownership without recorded live admission prevents guardian hits");
    s=fifth(); s.kiln_hits=3;
    check(contains(step_attempt(spec,s,input()),EventKind::ShotHit) && s.kiln_hits==4 &&
          runtime::field(s.runtime,"result").is_null(),"an admitted fourth shot counts without latching");
    s=fifth();
    const auto success=step_attempt(spec,s,input());
    check(s.kiln_hits==5 && contains(success,EventKind::KilnRanged) && !contains(success,EventKind::Clear),
          "fifth hit latches the admitted kiln even when the shot originated in B");
    const auto at_release=[&](bool shoot) {
      auto ready=fifth();
      ready.position={25,0,0}; ready.velocity.x=3.6;
      auto& bodies=ready.runtime["bodies"];
      if (shoot) bodies["fire/recorded"]["p"]=runtime::pack({1.599,1,0});
      else bodies.erase("fire/recorded");
      runtime::Sources sources(spec,ready);
      sources.spawn("existing-hostile","A","hostile",{6,5,0},{},{},Vec3(.2),0,240);
      sources.spawn("permitted-item","A","item",{7,5,0},{},{},Vec3(.2),0,240);
      return ready;
    };
    auto bridge_only=spec;
    bridge_only.features["kiln_ranged"]=false;
    s=at_release(true);
    const auto bridge_without_ranged=step_attempt(bridge_only,s,input());
    check(contains(bridge_without_ranged,EventKind::KilnBridge) &&
          !contains(bridge_without_ranged,EventKind::ShotHit) && s.kiln_hits==4,
          "ranged-off keeps the supported bridge outcome and rejects the simultaneous shot");
    bridge_only.features["kiln_result"]=false;
    s=at_release(false);
    check(!contains(step_attempt(bridge_only,s,input()),EventKind::KilnBridge),
          "kiln-result-off disables the supported release");
    for (const bool shoot:{false,true}) {
      s=at_release(shoot);
      const auto latch=step_attempt(spec,s,input());
      const auto branch=shoot?EventKind::KilnRanged:EventKind::KilnBridge;
      const auto other=shoot?EventKind::KilnBridge:EventKind::KilnRanged;
      check(contains(latch,branch) && !contains(latch,other) && !contains(latch,EventKind::Clear) &&
            s.kiln_hits==(shoot?5:4),"x25 bridge control and tied fifth-hit precedence latch one result");
      check(s.runtime["bodies"].size()==1 && s.runtime["bodies"].contains("permitted-item"),
            "both result branches clear live hostile bodies and preserve items");
      s.tick=12;
      runtime::Sources(spec,s).refresh(0);
      check(s.runtime["bodies"].size()==1 && s.runtime["bodies"].contains("permitted-item"),
            "warden, launcher, arc thrower and dropper emissions are suppressed after either latch");
      auto returning=s;
      returning.position={-3.985,.25,0}; returning.velocity={-3.6,0,0}; returning.grounded=false;
      const auto retreat=step_attempt(spec,returning,input());
      check(returning.cell=="B" && contains(retreat,EventKind::Transfer) &&
            !contains(retreat,EventKind::Clear),"a held result can retreat through an ordinary Walk");
      returning.position={-4.015,.25,0}; returning.velocity={3.6,0,0};
      const auto reentry=step_attempt(spec,returning,input());
      check(returning.cell=="A" && contains(reentry,EventKind::Transfer) &&
            runtime::string(returning.runtime,"result")== (shoot?"ranged":"bridge") &&
            !contains(reentry,branch) && !contains(reentry,EventKind::Clear),
            "ordinary Walk re-entry retains the original result without redispatch");
      auto heat_spec=spec;
      heat_spec.shapes.emplace("heat",CollisionShape{"heat","A","hazard","lethal_terrain",
                                                     {{24.96,0,-.3},{25.1,2,.3}}});
      auto burned=s;
      check(contains(step_attempt(heat_spec,burned,input()),EventKind::Lethal) &&
            step_attempt(heat_spec,burned,input()).events.empty(),
            "lethal heat remains active and can debit once after either latch");
      s.position={28.99,0,0}; s.velocity.x=3.6;
      const auto cue=step_attempt(spec,s,input());
      check(std::any_of(cue.events.begin(),cue.events.end(),[](const auto& e) {
        return e.kind==EventKind::Contact && e.source=="A" && e.phase=="presentation";
      }) && !contains(cue,EventKind::Clear),"x29 emits the owning kiln presentation before dispatch");
      s.position={31.99,0,0}; s.velocity.x=3.6;
      const auto clear=step_attempt(spec,s,input());
      check(clear.events.size()==1 && clear.events.front().kind==EventKind::Clear &&
            clear.events.front().edge==outgoing.id && clear.events.front().source=="A" &&
            step_attempt(spec,s,input()).events.empty(),"x32 dispatches the owning kiln exactly once");
    }
    s=player({25,0,0}); s.tick=12;
    runtime::Sources emitting(spec,s);
    emitting.enter("A",0);
    emitting.refresh(0);
    const auto& live=s.runtime["bodies"];
    check(live.contains("warden/flame/12") && live.contains("launcher/12") &&
          live.contains("arc_thrower/12") && live.contains("dropper/12"),
          "all emitter families retain the corresponding unlatched emission");

    spec.shapes.emplace("heat",CollisionShape{"heat","A","hazard","lethal_terrain",{{.371,0,-.3},{.75,2,.3}}});
    s=fifth();
    const auto veto=step_attempt(spec,s,input());
    check(s.kiln_hits==4 && contains(veto,EventKind::Lethal) && !contains(veto,EventKind::KilnRanged) &&
          veto.events.front().data.value("fifth_candidate",false),
          "independent lethal at the fifth-hit TOI leaves four committed hits");
    spec.shapes.at("heat").bounds={{24.96,0,-.3},{25.1,2,.3}};
    s=at_release(true);
    const auto triple=step_attempt(spec,s,input());
    check(triple.events.size()==1 && triple.events.front().kind==EventKind::Lethal &&
          triple.events.front().lives==-1 && triple.events.front().data.value("fifth_candidate",false) &&
          s.kiln_hits==4 && runtime::field(s.runtime,"result").is_null(),
          "lethal terrain at the exact fifth-hit and bridge-release tie vetoes both outcomes");
  }
  {
    using namespace runtime;
    const Solid target{"hazard","A","solid",{{-.1,0,-.1},{.1,1,.1}}};
    const auto hit=sweep({{0,1.02,0},{0,-12,0},{}},hull(Form::Base),target,dt);
    check(near(hit.time,.02/12) && hit.normal.y>0,"first descending crossing can own the top");
    const auto tangent=sweep({{.425,1.02,0},{0,-12,0},{}},hull(Form::Base),target,dt);
    check(!std::isfinite(tangent.time),"zero horizontal overlap cannot own a top");
  }
  return errors;
}
} // namespace roof_market

#ifdef ORE_ROOF_MARKET_RUNTIME_TEST_MAIN
#include <iostream>
int main() {
  const auto errors=roof_market::runtime_checks();
  for (const auto& error:errors) std::cerr << error << '\n';
  return errors.empty() ? 0 : 1;
}
#endif
