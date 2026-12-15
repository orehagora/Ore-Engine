#pragma once
// Base flight_mover: flying kinds of the vehicle mover's rides (vehicle.h), not a second system. A kind with "fly" in
// game/vehicles.json (or a record's "vehicles" entry) is stepped here instead of on wheels:
//   "plane"   throttle setting, pitch, bank-to-turn, rudder, lift by airspeed (stall: the nose drops and it sinks),
//             take-off run and landing on the floor; "assist" 1 levels the wings when the stick is let go (arcade), 0 not
//   "hover"   helicopter or drone: lift holds its height, tilting moves it, yaw turns it
//   "space"   no gravity: thrust along the nose, drift, optional "damping", Shift boost, lift strafes up and down
//   "glide"   no engine: Space launches ("launch" m/s), diving trades height for speed; "updrafts" [[x, z, r, up m/s]] lift it
//   "jetpack" the walking body: walk, turn, Space thrusts while "fuel" lasts, falls, refuels on the floor
// Crash rules from speed: touching the floor faster than "crash_vy" (or nose down past "crash_pitch", banked past
// "crash_roll" degrees), or a wall faster than "crash_speed": event "crashed", back at the start after "crash_reset" s.
// Events took_off, touched_down (after 1 s up), crashed, ring (achievements /ev/took_off, /ev/ring, /ev/touched_down).
// A record's "rings": [{"at": [x, z], "up": 25, "r": 8, "yaw": deg}] are flown through in order (facing: from the last).
// Keys while flying: W/S throttle, A/D yaw (taxi on the floor), Up/Down arrows nose down/up, Left/Right arrows roll,
// Space lift (launch, jetpack thrust), Ctrl down, Shift boost, C chase / cockpit camera. "guns": true mounts the
// record's guns (guns.h) on the nose.
#include "vehicle.h"

void fly_step(Ride& v, float dt, const RideIn& in, const RideEnv& env);
RideIn fly_human(const Game& g, const Ride& v);
RideIn fly_bot(const Ride& v, glm::vec3 to, const RideEnv& env); // to.x >= INF: land (or settle) and stop
glm::vec3 fly_target(const Rides& R, const Ride& v);               // the next ring; none left: land (a circuit first if never up)
void fly_rings_setup(Rides& R, const RideEnv& e);
bool fly_pass(Rides& R, const Ride& v);                            // flew through the next ring this step
bool fly_aim(const std::string& aim);                              // an achievement only a flying kind earns
std::string fly_hint(const Ride& v);
std::string fly_plan(const Game& g, const Rides& R, const std::string& how);
glm::mat4 fly_camera(const Game& g, const Rides& R, float share);
void fly_draw(const Rides& R);                                     // the rings
bool fly_gun(const Game& g, glm::vec3& from, glm::vec3& dir);      // a craft with "guns": shots go from its nose
void flight_checks();                                              // --sim checks
int flight_pic(const std::string& dir);                            // --sim flight_pic <dir>
