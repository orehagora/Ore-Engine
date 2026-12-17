#include "campaign.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

namespace roof_market {
#ifdef ORE_GENERATED_LEVELS
void populate_levels(Json&, const std::filesystem::path&);
#endif
namespace {

Vec3 xyz(const Json& value) {
  return {value.at(0).get<double>(), value.at(1).get<double>(), value.at(2).get<double>()};
}

Bounds bounds(const Json& value) {
  return {{value[0][0].get<double>(), value[1][0].get<double>(), value[2][0].get<double>()},
          {value[0][1].get<double>(), value[1][1].get<double>(), value[2][1].get<double>()}};
}

void load_sources(const Json& rows, std::map<std::string, Source>& out) {
  for (const auto& [key, row] : rows.items()) {
    Source source;
    source.id = key;
    source.cell = row.at("cell");
    source.kind = row.at("kind");
    source.feature = row.at("feature");
    source.has_pivot = !row.at("pivot").is_null();
    if (source.has_pivot) source.pivot = xyz(row.at("pivot"));
    source.has_bounds = !row.at("bounds").is_null();
    if (source.has_bounds) source.bounds = bounds(row.at("bounds"));
    source.visual_offset = xyz(row.at("visual_offset"));
    source.data = row.at("data");
    out.emplace(key, std::move(source));
  }
}

} // namespace

CampaignSpec load_campaign(const std::filesystem::path& path) {
  std::ifstream input(path, std::ios::binary);
  if (!input) throw std::runtime_error("cannot open campaign data " + path.string());
  Json root;
  input >> root;
  if (root.at("title") != title)
    throw std::runtime_error("campaign title does not match the approved record");
#ifdef ORE_GENERATED_LEVELS
  populate_levels(root,path.parent_path());
#endif
  CampaignSpec spec;
  for (const auto& row : root.at("stages")) {
    Stage stage;
    stage.id = row.at("id");
    stage.entry_cell = row.at("entry_cell");
    stage.next = row.at("next");
    stage.world = row.at("world");
    stage.number = row.at("number");
    stage.clock_seconds = row.at("clock_seconds");
    stage.spawn = xyz(row.at("spawn"));
    stage.data = row.at("data");
    spec.stages.push_back(std::move(stage));
  }
  for (const auto& [key, row] : root.at("cells").items()) {
    spec.cells.emplace(key, Cell{key, row.at("stage"), row.at("chart"), row.at("origin_x"),
                                 bounds(row.at("bounds")), row.at("data")});
  }
  for (const auto& [key, row] : root.at("edges").items()) {
    Edge edge;
    edge.id = key;
    edge.from = row.at("from_cell");
    edge.to = row.at("to_cell");
    edge.kind = row.at("kind");
    edge.feature = row.at("feature");
    edge.walk = row.at("walk");
    edge.carry_velocity = row.at("carry_velocity");
    edge.has_aperture = !row.at("aperture").is_null();
    if (edge.has_aperture) edge.aperture = bounds(row.at("aperture"));
    edge.has_arrival = !row.at("arrival").is_null();
    if (edge.has_arrival) edge.arrival = xyz(row.at("arrival"));
    edge.prefix_required = row.at("prefix_required");
    edge.prefix_forbidden = row.at("prefix_forbidden");
    edge.prefix_after = row.at("prefix_after");
    edge.lock_ticks = row.at("lock_ticks");
    edge.data = row.at("data");
    if ((edge.from != "Title" && !spec.cells.count(edge.from)) ||
        (edge.to != "Ending" && !spec.cells.count(edge.to)))
      throw std::runtime_error("campaign edge has a missing cell: " + key);
    spec.edges.emplace(key, std::move(edge));
  }
  for (const auto& [key, row] : root.at("shapes").items()) {
    CollisionShape shape;
    shape.id = key;
    shape.cell = row.at("cell");
    shape.kind = row.at("kind");
    shape.mask = row.at("mask");
    shape.bounds = bounds(row.at("bounds"));
    shape.data = row.value("data", Json::object());
    if (row.contains("profile"))
      for (const auto& p : row.at("profile"))
        shape.profile.emplace_back(p.at(0).get<double>(), p.at(1).get<double>());
    spec.shapes.emplace(key, std::move(shape));
  }
  load_sources(root.at("encounters"), spec.encounters);
  load_sources(root.at("rewards"), spec.rewards);
  spec.features = root.at("features").get<decltype(spec.features)>();
  spec.cases = root.at("cases");
  spec.tables = root.at("tables");
  spec.screens = root.at("screens");
  for (const auto& [feature, needs] : spec.tables.at("feature_needs").items()) {
    if (!spec.enabled(feature)) continue;
    for (const auto& dependency : needs)
      if (!spec.enabled(dependency.get<std::string>()))
        throw std::runtime_error("campaign feature dependency disabled: " + feature + " needs " + dependency.dump());
  }
  for (const auto* feature : {"side", "platformer", "swim", "traverse", "route_prefix", "kiln_result"})
    if (!spec.enabled(feature))
      throw std::runtime_error(std::string("required campaign route feature disabled: ") + feature);
  const auto walks = std::count_if(spec.edges.begin(), spec.edges.end(), [](const auto& row) {
    return row.second.walk;
  });
  if (spec.stages.size() != 32 || spec.cells.size() != 101 || spec.edges.size() != 122 || walks != 62 ||
      spec.encounters.size() != 109 || spec.rewards.size() != 191 || spec.cases.at("kilns").size() != 8 ||
      spec.edges.count("4-4-wrong-1"))
    throw std::runtime_error("campaign data does not match the approved coverage");
  return spec;
}

} // namespace roof_market
