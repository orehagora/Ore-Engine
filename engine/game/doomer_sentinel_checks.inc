// Shared by the native sim and the isolated source check. Inputs are the
// sealed registration and the production layout, with no model loaded.
#include <algorithm>
#include <cctype>
#include <string_view>
#include <utility>

static void doomer_sentinel_checks(Doomer::Runtime& r, Game& game,
    const nlohmann::json& layout, const nlohmann::json& registration,
    const nlohmann::json& spec, const auto& check) {
  using namespace Doomer;
  using glm::mat4;
  using glm::vec3;
  using glm::vec4;
  const auto point = [](const auto& j) {
    return vec3(j.at(0),j.at(1),j.at(2));
  };
  const auto matrix = [](const auto& j) {
    mat4 m(1);
    for (int row = 0; row < 4; ++row)
      for (int col = 0; col < 4; ++col) m[col][row] = j.at(row).at(col);
    return m;
  };
  const auto& placements = registration.at("placements");
  std::vector<Sentinel> fixtures;
  for (const auto* stage : {"L2","L1"}) { // Leave the B1 survey collision loaded.
    const auto& survey = layout.at(stage);
    nlohmann::json boxes = nlohmann::json::array();
    for (const auto& cell : survey.at("cells"))
      for (const auto& box : cell) boxes.push_back(box);
    const bool first = std::string_view(stage) == "L1";
    const nlohmann::json record{{"start",survey.at("start")},{"goal",survey.at("goal")},
      {"next",first ? "doomer shooter l2" : ""},{"doomer_shooter",
        {{"version",4},{"stage",stage},{"start_yaw_deg",0},{"goal_normal",{1,0,0}},
         {"boxes",boxes},{"sentinels",survey.at("sentinels")}}}};
    if (!r.configure(record,false)) {
      check(false,"registered Sentinel stage fixture loads");
      return;
    }
    fixtures.insert(fixtures.end(),r.stage.sentinels.begin(),r.stage.sentinels.end());
  }
  float placement_mm = 0, muzzle_mm = 0, rear_mm = 0, bind_mm = 0, aim_mm = 0, b1_peak_mm = 0;
  const auto distance_mm = [](vec3 a, vec3 b) { return 1000.f*glm::distance(a,b); };
  int pairs = 0;
  for (auto e : fixtures) {
    const auto& registered = placements.at(e.id);
    const auto feet = point(registered.at("feet_xyz"));
    const auto& n = registered.at("normal_xz");
    const vec3 normal(n.at(0),0,n.at(1));
    const auto registered_world = [&](vec3 tyn) {
      return feet+vec3(-normal.z,0,normal.x)*tyn.x+vec3(0,tyn.y,0)+normal*tyn.z;
    };
    placement_mm = std::max({placement_mm,distance_mm(e.p,feet),distance_mm(e.normal,normal)});
    check(e.windup+15 == registered.at("schedule").at("release").get<int>(),
          "encounter uses its registered release clock");
    for (const auto& plate : registration.at("poses")) {
      const std::string id = plate.at("id");
      const auto& states = plate.at("rig");
      const auto& locals = spec.at("local_pose_ore").at(id);
      const bool firing = !plate.at("firing").is_null();
      const bool recoiling = plate.at("recoil_m").get<float>() > 0;
      e.target_locked = firing;
      e.released = firing;
      e.locked_barrel = plate.at("firing") == "+T" ? 1 : -1;
      const int release = e.windup+15;
      int tick = 0;
      if (firing) {
        tick = release+(recoiling ? 2 : 0);
        // Port each branch's shared target in blind space to every fixture.
        std::string source = id.substr(0,5);
        for (auto& c : source) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        const auto& src = placements.at(source);
        const auto target = point(src.at("lock_axis_witnesses").at(e.locked_barrel > 0 ? 0 : 1)
                                  .at("locked_target_xyz"));
        const auto& sn = src.at("normal_xz");
        const vec3 source_normal(sn.at(0),0,sn.at(1));
        const vec3 d = target-point(src.at("feet_xyz"));
        e.locked = registered_world({glm::dot(d,vec3(-source_normal.z,0,source_normal.x)),
                                     d.y,glm::dot(d,source_normal)});
      } else if (id == "retracted") tick = 20;
      else if (id == "lifted-tucked" || id == "collision-lift") tick = 31;
      else if (id == "extended" || id == "collision-raised") tick = 38;
      for (int side : {-1,1}) {
        const auto& bore = states.at(side < 0 ? "-T" : "+T");
        const auto actual = sentinel_barrel(e,side,tick,release);
        const auto lip = registered_world(point(bore.at("lip_tyn_m")));
        muzzle_mm = std::max(muzzle_mm,distance_mm(actual.lip,lip));
        if (e.id == "L1-B1" && id == "l1-b1-plus-recoil" && side > 0)
          b1_peak_mm = distance_mm(actual.lip,lip);
        // Earlier plates retain some per-barrel targets. The fixed transform
        // spec supplies the corrected rear station under the shared target.
        const auto rear = firing ?
            point(bore.at("lip_tyn_m"))-.155f*point(spec.at("shared_target_axis_corrections")
                .at(id).at(side < 0 ? "-T" : "+T").at("shared_axis_tyn")) :
            point(bore.at("rear_tyn_m"));
        rear_mm = std::max(rear_mm,distance_mm(actual.lip-.155f*actual.axis,registered_world(rear)));
        if (firing)
          aim_mm = std::max(aim_mm,1000.f*glm::length(glm::cross(e.locked-actual.lip,actual.axis)));
        const char* carriage = side < 0 ? "carriage_left" : "carriage_right";
        const char* barrel = side < 0 ? "barrel_left" : "barrel_right";
        const auto& inverse = spec.at("inverse_global_bind_ore");
        const auto expected_carriage = matrix(locals.at(carriage));
        const auto expected_barrel = expected_carriage*matrix(locals.at(barrel));
        for (vec4 sample : {vec4(0,0,0,1),vec4(.043f,0,0,1),vec4(0,.043f,0,1),vec4(0,0,.155f,1)}) {
          const auto verify = [&](const mat4& actual_joint, const mat4& expected_joint, const char* name) {
            const auto rest = matrix(inverse.at(name))*sample;
            const vec3 expected(expected_joint*rest);
            const vec3 measured(sentinel_instance(e)*actual_joint*rest);
            bind_mm = std::max(bind_mm,distance_mm(measured,registered_world({-expected.x,expected.y,expected.z})));
          };
          verify(actual.carriage,expected_carriage,carriage);
          verify(actual.carriage*actual.barrel,expected_barrel,barrel);
        }
      }
      ++pairs;
    }
  }
  printf("Sentinel %d pose/placement pairs, maximum residuals in mm: placement %.6f, lip %.6f, rear %.6f, bind %.6f, aim %.6f\n",
         pairs,placement_mm,muzzle_mm,rear_mm,bind_mm,aim_mm);
  printf("Sentinel L1 B1 +T peak recoil muzzle residual: %.6f mm\n",b1_peak_mm);
  check(pairs == 192 && std::max({placement_mm,muzzle_mm,rear_mm,bind_mm,aim_mm}) < 10.f,
        "registered placement, two bores, joint/inverse-bind products and shared aim");

  const auto b1_placement = std::find_if(fixtures.begin(),fixtures.end(),
                                         [](const Sentinel& e) { return e.id == "L1-B1"; });
  if (b1_placement == fixtures.end()) {
    check(false,"L1 B1 placement is available");
    return;
  }
  const auto& b1 = *b1_placement;
  const int release = b1.windup+15;
  bool selects = true, fires = true, cancels = true, holds = true, collision = true;
  bool registered_aim = true, live_aim = true, returning_armour = true;
  float registered_y = 0, live_y = 0, registered_b1_aim_mm = 0, live_b1_aim_mm = 0;
  int armour_samples = 0;
  float flash_mm = 0, selected_mm = 0, other_mm = 0, hold_mm = 0, settle_mm = 0, rising_settle_mm = 0;
  r.hud.assisted = false;
  for (int side : {-1,1}) {
    auto e = b1;
    e.target_locked = true;
    e.locked = point(placements.at(b1.id).at("lock_axis_witnesses").at(side > 0 ? 0 : 1)
                         .at("locked_target_xyz"));
    registered_y = e.locked.y;
    registered_aim &= std::abs(registered_y-.890f) < 1e-6f;
    for (int barrel : {-1,1}) {
      const auto posed = sentinel_barrel(e,barrel,release,release);
      registered_b1_aim_mm = std::max(registered_b1_aim_mm,
          1000.f*glm::length(glm::cross(e.locked-posed.lip,posed.axis)));
    }
  }
  for (int side : {-1,1}) for (int preference : {-1,1}) {
    for (bool block : {false,true}) {
      r.rounds.clear();
      r.enemies = {b1};
      auto& e = r.enemies.front();
      game.player.position = {24,0,side > 0 ? 12.055f : 7.f};
      e.barrel = preference;
      e.attack = e.windup-12;
      r.sentinels(game);
      selects &= e.lock_valid && e.locked_barrel == side;
      const vec3 live_target = game.player.position+vec3(0,.875f,0);
      live_y = e.locked.y;
      live_aim &= distance_mm(e.locked,live_target) < .001f &&
                  std::abs(registered_y-live_y-.015f) < 1e-6f;
      const auto nominal = sentinel_barrel(e,side,release,release);
      game.player.position.z += 1.f; // Lock is frozen before the player moves.
      if (block) r.stage.boxes.push_back(Box{nominal.lip+nominal.axis*.05f,vec3(.015f)});
      for (int i = 0; i < 12; ++i) r.sentinels(game);
      if (block) {
        r.stage.boxes.pop_back(); // Opening after release must not retry the shot.
        const int end = e.windup+5+e.recovery;
        for (int expected_age = e.windup+1; expected_age <= end; ++expected_age) {
          const auto posed = sentinel_barrel(e,side,sentinel_pose_tick(e,release),release);
          if (e.attack <= e.windup+6) cancels &= distance_mm(posed.lip,nominal.lip) < .01f;
          cancels &= !e.flash && !e.released && r.rounds.empty() &&
                     e.barrel == preference && e.locked_barrel == side;
          cancels &= e.attack == expected_age;
          r.sentinels(game);
          cancels &= e.attack == (expected_age == end ? 0 : expected_age+1);
        }
        continue;
      }
      fires &= e.flash && e.released && e.barrel == -side && r.rounds.size() == 1;
      if (!r.rounds.empty()) {
        flash_mm = std::max({flash_mm,distance_mm(e.flash_at,nominal.lip),
                            distance_mm(r.rounds.front().p,nominal.lip)});
        fires &= glm::distance(r.rounds.front().dir,nominal.axis) < 1e-5f;
        live_aim &= distance_mm(e.locked,live_target) < .001f;
        for (int barrel : {-1,1}) {
          const auto posed = sentinel_barrel(e,barrel,release,release);
          live_b1_aim_mm = std::max(live_b1_aim_mm,
              1000.f*glm::length(glm::cross(live_target-posed.lip,posed.axis)));
        }
      }
      const auto other = sentinel_barrel(e,-side,release,release).lip;
      r.sentinels(game);
      fires &= !e.flash;
      r.sentinels(game);
      const auto peak = sentinel_barrel(e,side,sentinel_pose_tick(e,release),release);
      selected_mm = std::max(selected_mm,distance_mm(peak.lip,nominal.lip));
      other_mm = std::max(other_mm,distance_mm(other,sentinel_barrel(e,-side,release+2,release).lip));
      // Force a lethal real nail sweep from the side of the planted capsule.
      auto boxes = std::move(r.stage.boxes);
      r.stage.boxes.clear();
      for (int killed_tick : {release-1,release+1,release+2,release+12}) {
        e = b1;
        e.attack = killed_tick-14;
        e.target_locked = e.lock_valid = true;
        e.locked_barrel = side;
        e.locked = nominal.lip+nominal.axis*5.f;
        e.released = killed_tick >= release;
        e.hp = 24;
        const auto held = sentinel_barrel(e,side,killed_tick,release);
        const auto held_other = sentinel_barrel(e,-side,killed_tick,release);
        const vec3 from = e.at({-1.2f,.90f,0}), travel = e.at({0,.90f,0})-from;
        const float live = r.world_cast(from,travel,.30f,true).t;
        r.rounds = {{from,glm::normalize(travel),0,0}};
        r.projectiles(game,game.player.position,NoHit);
        r.sentinels(game);
        holds &= !e.hp && !e.flash && e.attack == 0 && r.rounds.empty();
        const auto inert = r.nail_cast(from,travel,.01f);
        collision &= std::isfinite(live) && live == r.world_cast(from,travel,.30f,true).t &&
                     inert.armour && inert.target == -1;
        const auto armour_at = [&](float t, float y, float end_n) {
          return r.nail_cast(e.at({side*t,y,.8f}),e.normal*(end_n-.8f),.01f);
        };
        const auto check_armour = [&](bool raised, bool lowered) {
          const auto high = armour_at(.45f,1.84f,.28f);
          const auto low = armour_at(.775f,.71f,.45f);
          returning_armour &= high.armour == raised && low.armour == lowered &&
                              high.target == -1 && low.target == -1;
          collision &= live == r.world_cast(from,travel,.30f,true).t &&
                       r.nail_cast(from,travel,.01f).target == -1;
          ++armour_samples;
        };
        for (int i = 0; i < 6; ++i) {
          const int tick = sentinel_pose_tick(e,release);
          holds &= tick == killed_tick;
          check_armour(true,false);
          const auto a = sentinel_barrel(e,side,tick,release);
          const auto b = sentinel_barrel(e,-side,tick,release);
          hold_mm = std::max({hold_mm,distance_mm(held.lip,a.lip),distance_mm(held_other.lip,b.lip),
              distance_mm(held.lip-.155f*held.axis,a.lip-.155f*a.axis),
              distance_mm(held_other.lip-.155f*held_other.axis,b.lip-.155f*b.axis)});
          r.sentinels(game);
        }
        const int next = sentinel_pose_tick(e,release);
        holds &= next == killed_tick+(killed_tick < release ? -1 : 1);
        check_armour(true,false);
        const auto resumed = sentinel_barrel(e,side,next,release);
        if (killed_tick == release+2) settle_mm = std::max(settle_mm,distance_mm(held.lip,resumed.lip));
        if (killed_tick == release+1) {
          const float toward_target = 1000.f*glm::dot(resumed.lip-held.lip,held.axis);
          holds &= toward_target > 0.f;
          rising_settle_mm = std::max(rising_settle_mm,toward_target);
        }
        if (killed_tick == release+1 || killed_tick == release+2) {
          for (int i = 0; i <= killed_tick-release; ++i) r.sentinels(game);
          returning_armour &= sentinel_pose_tick(e,release) == release-1;
          check_armour(true,false);
        } else if (killed_tick == release+12) {
          for (int i = 0; i < 3; ++i) r.sentinels(game);
          returning_armour &= sentinel_pose_tick(e,release) == release+16;
          check_armour(true,true); // Lowering uses the swept lift/tuck envelope.
          for (int i = 0; i < 9; ++i) r.sentinels(game);
          returning_armour &= sentinel_pose_tick(e,release) == release+25;
          check_armour(false,true); // Carriage down, slide still retracted.
          const vec3 behind = e.at({side*.82f,.71f,.32f});
          const auto retracted = r.nail_cast(behind,e.normal*.05f,.01f);
          for (int i = 0; i < 4; ++i) r.sentinels(game);
          const auto neutral = r.nail_cast(behind,e.normal*.05f,.01f);
          returning_armour &= sentinel_pose_tick(e,release) == release+29 &&
                              retracted.armour && !neutral.armour && neutral.target == -1;
        }
        for (int i = 0; i < 75; ++i) r.sentinels(game);
        check_armour(false,true);
        holds &= distance_mm(sentinel_barrel(e,side,sentinel_pose_tick(e,release),release).lip,
                             sentinel_barrel(e,side,0,release).lip) < .01f;
      }
      r.stage.boxes = std::move(boxes);
    }
  }
  printf("Sentinel events in mm: flash %.6f, selected recoil %.6f, other recoil %.6f, shutdown hold %.6f, first settle step from rising recoil %.6f and peak recoil %.6f\n",
         flash_mm,selected_mm,other_mm,hold_mm,rising_settle_mm,settle_mm);
  check(selects,"both B1 witnesses select the only clear barrel for both initial preferences");
  check(fires && flash_mm < .01f && std::abs(selected_mm-25.f) < .01f && other_mm < .01f,
        "B1 pre-recoil flash and emission share one lip, with selected-only recoil");
  check(cancels,"late obstruction cancels the committed shot through full recovery");
  check(holds && hold_mm < .01f && std::abs(settle_mm-25.f/3) < .01f &&
        std::abs(rising_settle_mm-25.f/3) < .01f,
        "same-step shutdown suppresses release, holds for six ticks and settles or reverses");
  check(collision,"shutdown retains planted movement contact and removes damage eligibility");
  printf("Sentinel B1 target heights: registered %.3f m (max lateral residual %.6f mm), live %.3f m (%.6f mm)\n",
         registered_y,registered_b1_aim_mm,live_y,live_b1_aim_mm);
  check(registered_aim && registered_b1_aim_mm < .01f,
        "registered B1 0.890 m target aligns both bores");
  check(live_aim && live_b1_aim_mm < .01f,
        "live B1 locks and fires toward the separate 0.875 m capsule midpoint");
  printf("Sentinel returning armour: %d paired high/low sweeps\n",armour_samples);
  check(returning_armour && armour_samples == 144,
        "shutdown limb armour follows held, settling, reversing and neutral visual poses");

  Runtime control;
  r.stage.boxes.clear();
  r.enemies = {b1};
  auto& e = r.enemies.front();
  e.attack = e.windup-2;
  e.target_locked = e.lock_valid = true;
  e.locked = {24,.875f,12.055f};
  e.locked_barrel = 1;
  control.enemies = {e};
  const auto& unhit = control.enemies.front();
  const vec3 from = e.at({-1.2f,.90f,0});
  r.rounds = {{from,glm::normalize(e.p+vec3(0,.90f,0)-from),0,0}};
  r.projectiles(game,game.player.position,NoHit);
  bool blend_matches = e.hp == 72 && r.rounds.empty();
  bool clock_matches = true;
  int fire_tick = -1, recovery_tick = -1;
  float pose_mm = 0;
  constexpr float weights[] = {.5f,1,1,1,1,0};
  printf("Sentinel nonlethal blend:");
  for (int tick = 0; tick <= b1.recovery+7; ++tick) {
    r.sentinels(game);
    control.sentinels(game);
    const float strength = sentinel_hit_blend(e);
    if (tick < 6) printf(" %.1f",strength);
    blend_matches &= strength == (tick < 6 ? weights[tick] : 0.f);
    if (e.flash) fire_tick = tick;
    if (!e.attack && recovery_tick < 0) recovery_tick = tick;
    clock_matches &= e.attack == unhit.attack && e.flash == unhit.flash &&
                     e.barrel == unhit.barrel && r.rounds.size() == control.rounds.size();
    for (int barrel : {-1,1}) {
      const auto a = sentinel_barrel(e,barrel,sentinel_pose_tick(e,release),release);
      const auto b = sentinel_barrel(unhit,barrel,sentinel_pose_tick(unhit,release),release);
      pose_mm = std::max({pose_mm,distance_mm(a.lip,b.lip),
                          distance_mm(a.lip-.155f*a.axis,b.lip-.155f*b.axis)});
    }
  }
  printf("; release +%d, recovery complete +%d ticks, maximum rig drift %.6f mm\n",
         fire_tick,recovery_tick,pose_mm);
  check(blend_matches,"nonlethal lens and vent response blends two ticks and holds three");
  check(clock_matches && fire_tick == 2 && recovery_tick == b1.recovery+7 && pose_mm < .01f,
        "nonlethal response preserves release, recoil, preference and recovery");
}
