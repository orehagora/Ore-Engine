#pragma once
#include "detail.h"

namespace roof_market::runtime {

struct Sources {
  const CampaignSpec& spec;
  AttemptState& state;
  std::set<std::string> cells;
  std::vector<Entity> actors;
  std::vector<Solid> solids;

  Sources(const CampaignSpec&, AttemptState&);
  void refresh(double elapsed, bool for_snapshot=false);
  void advance(double elapsed, double duration);
  double next_knot(double elapsed) const;
  void publish();
  void fire(double time);
  void spawn(const std::string& id, std::string cell, std::string kind,
             Vec3 p, Vec3 v, Vec3 a, Vec3 whd, double born, double ttl);
  void retire(const Entity&);
  void enter(const std::string& cell, double time);
};

} // namespace roof_market::runtime
