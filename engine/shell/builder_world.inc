// Studio world authoring. Layouts are compact game records shared by preview and play.
namespace BuilderWorld {
using J = nlohmann::json;

static constexpr const char* modes[] = {"puzzle", "open", "levels", "procedural"};
static constexpr const char* structures[] = {"infinite", "rooms", "floors"};
static constexpr const char* floorModel = "kit_floor_stone";
static constexpr const char* rampModel = "kit_ramp_stone";
static constexpr const char* wallModel = "kit_wall_stone";
static constexpr const char* archModel = "stone_arch_gate";
static constexpr const char* pillarModel = "broken_pillar";
static constexpr const char* torchModel = "torch_wall";

static std::string model_path(const char* model) {
  return std::string("res://assets/level/") + model + "/" + model + ".glb";
}

template<typename T>
static T read(const J& settings, const char* key, T fallback) {
  if (!settings.is_object()) return fallback;
  const auto it = settings.find(key);
  if (it == settings.end() || it->type() != J(fallback).type()) {
    if constexpr (std::is_same_v<T, int>) {
      if (it != settings.end() && it->is_number() && *it >= 0 && *it <= 2147483647 && std::floor(it->get<double>())==it->get<double>())
        return it->get<int>();
    }
    return fallback;
  }
  return it->get<T>();
}

template <size_t N>
static int choice(const J& settings, const char* key, const char* const (&keys)[N], int fallback) {
  const auto value = read(settings, key, std::string(keys[fallback]));
  for (size_t i = 0; i < N; ++i)
    if (value == keys[i]) return static_cast<int>(i);
  return fallback;
}

struct Settings {
  int mode, structure, seed, count, density;
  bool live;
  explicit Settings(const J& settings)
      : mode(choice(settings, "mode", modes, 3)),
        structure(choice(settings, "structure", structures, 1)),
        seed(std::clamp(read(settings, "seed", 4827), 0, 999999999)),
        count(std::clamp(read(settings, "count", 8), 1, 24)),
        density(std::clamp(read(settings, "density", 60), 0, 100)),
        live(read(settings, "live", true)) {}
  bool infinite() const { return mode == 1 || (mode == 3 && structure == 0); }
  bool floors() const { return mode == 3 && structure == 2; }
  bool rooms() const { return mode == 3 && structure == 1; }
};

static unsigned roll(unsigned seed, unsigned unit, unsigned slot) {
  // Independent slots keep other placements stable when density adds or removes one.
  unsigned value = seed + 0x9e3779b9u * (unit + 1) + 0x85ebca6bu * (slot + 1);
  value = (value ^ (value >> 16)) * 0x7feb352du;
  value = (value ^ (value >> 15)) * 0x846ca68bu;
  return value ^ (value >> 16);
}

static J pin_value(const J& settings, int unit) {
  if (!settings.is_object()) return {};
  const auto pins = settings.find("pinned");
  if (pins == settings.end() || !pins->is_object()) return {};
  const auto pin = pins->find(std::to_string(unit));
  return pin == pins->end() ? J{} : *pin;
}

static bool pinned(const J& settings, int unit) {
  return !pin_value(settings, unit).is_null();
}

static void toggle_pin(J& settings, int unit) {
  if (unit < 0) return;
  if (!settings.is_object()) settings = J::object();
  auto& pins = settings["pinned"];
  if (!pins.is_object()) pins = J::object();
  const auto key = std::to_string(unit);
  if (pins.contains(key)) {
    pins.erase(key);
  } else {
    const Settings current(settings);
    pins[key] = {{"seed", current.seed}, {"density", current.density}};
  }
}

static void reseed(J& settings) {
  settings["seed"] = roll(Settings(settings).seed, 1, 0) % 999999999u + 1u;
}

static bool draw(J& settings) {
  static constexpr const char* labels[] = {"Puzzle grid", "Open world", "Levels", "Procedural"};
  static constexpr const char* structureLabels[] = {"Infinite", "Rooms", "Floors"};
  const Settings current(settings);
  bool changed = false;
  const auto set = [&](const char* key, J value) {
    if (!settings.is_object()) settings = J::object();
    settings[key] = std::move(value);
    changed = true;
  };
  int count=current.count,density=current.density;
  const Settings worldType(settings);
  const char* countLabel = worldType.mode == 1 ? "Starter areas" :
                           worldType.infinite() ? "Starter units" :
                           worldType.floors() ? "Floor count" :
                           worldType.mode == 2 ? "Level count" : "Room count";
  ImGui::TextUnformatted(countLabel);
  ImGui::SetNextItemWidth(-1);
  if (ImGui::SliderInt("##WorldCount", &count, 1, 24, "%d", ImGuiSliderFlags_AlwaysClamp))
    set("count", count);
  ImGui::TextUnformatted("Density");
  ImGui::SetNextItemWidth(-1);
  if (ImGui::SliderInt("##WorldDensity", &density, 0, 100, "%d%%", ImGuiSliderFlags_AlwaysClamp))
    set("density", density);

  return changed;
}

static void add(J& items, int unit, const std::string& slot, const char* model,
                glm::vec3 at, float scale = 1.0f, float yaw = 0.0f, J colours = J::object()) {
  items.push_back({{"builder_id", "world/" + std::to_string(unit) + "/" + slot},
                   {"builder_unit", unit}, {"glb", model_path(model)}, {"p", {at.x, at.y, at.z}},
                   {"scale", scale}, {"yaw", yaw}, {"c", std::move(colours)}});
}

static glm::vec3 center(const Settings& settings, int unit) {
  const float base = settings.infinite() ? 2.2f : 0.0f;
  if (settings.floors()) return {0, unit * 2.0f, -unit * 10.0f};
  if (settings.mode == 2 || (settings.mode == 3 && settings.infinite()))
    return {0, base, -unit * 8.0f};
  // A fixed-width serpentine grid keeps the coordinates of retained rooms stable as count changes.
  const int row = unit / 3;
  const int column = row % 2 ? 2 - unit % 3 : unit % 3;
  return {column * 8.0f, base, -row * 8.0f};
}

static void apply(const J& settings, J& record) {
  const Settings config(settings);
  auto& items = record["items"];
  items = J::array();
  const bool open = config.mode == 1;
  const bool floors = config.floors();
  const bool infinite = config.infinite();
  const glm::vec3 sides[] = {{0, 0, -1}, {1, 0, 0}, {0, 0, 1}, {-1, 0, 0}};
  const char* floorShades[] = {"#777b63", "#646e57", "#74765e", "#667767"};
  const char* wallShades[] = {"#777d68", "#5d6957", "#766e5d", "#6e745f"};
  for (int unit = 0; unit < config.count; ++unit) {
    const auto pin = pin_value(settings, unit);
    const int seed = read(pin, "seed", pin.is_number_integer() ? pin.get<int>() : config.seed);
    const int density = read(pin, "density", config.density);
    const glm::vec3 at = center(config, unit);
    const float floorScale = open && !floors ? 4.0f : 3.0f;
    const auto rand = [&](int slot) { return roll(seed, unit, slot); };
    J floorTint = {{"body", floorShades[rand(0) % 4]}};
    J wallTint = {{"body", wallShades[rand(1) % 4]}};
    add(items, unit, "floor", floorModel, at - glm::vec3(0, floorScale * 0.2f, 0),
        floorScale, 90.0f * (rand(2) % 4), floorTint);

    glm::vec3 incoming(0), outgoing(0);
    if (unit > 0) {
      const glm::vec3 delta = center(config, unit - 1) - at;
      incoming = glm::normalize(glm::vec3(delta.x, 0, delta.z));
    }
    if (unit + 1 < config.count) {
      const glm::vec3 delta = center(config, unit + 1) - at;
      outgoing = glm::normalize(glm::vec3(delta.x, 0, delta.z));
      if (floors)
        add(items, unit, "link", rampModel, at + outgoing * 5.0f, 2.0f);
      else if (!open)
        add(items, unit, "link", floorModel, at + outgoing * 4.0f - glm::vec3(0, 0.2f, 0), 1.0f, 0, floorTint);
      if (!open && config.mode != 0 && (config.mode != 3 || rand(3) % 4 != 0))
        add(items, unit, "arch", archModel, at + outgoing * 2.8f, 0.85f,
            outgoing.x == 0 ? 0.0f : 90.0f);
    }

    int annexSide = -1;
    if (config.rooms()) {
      for (int offset = 0; offset < 4; ++offset) {
        const int side = (rand(36) + offset) % 4;
        const glm::vec3 direction = sides[side];
        bool occupied = false;
        // Reserve grid positions even when the preview has fewer rooms, keeping retained annexes stable.
        for (int other = 0; other < 24; ++other)
          if (center(config, other) == at + direction * 8.0f) occupied = true;
        if (occupied) continue;
        annexSide = side;
        const float reach = 3.5f + 0.25f * (rand(37) % 3);
        add(items, unit, "annex", floorModel, at + direction * reach - glm::vec3(0, 0.2f, 0),
            1.0f, 0.0f, floorTint);
        add(items, unit, "annex/wall", wallModel, at + direction * (reach + 0.85f),
            0.75f, direction.x == 0 ? 0.0f : 90.0f, wallTint);
        break;
      }
    }

    for (int side = 0; side < 4; ++side) {
      const auto direction = sides[side];
      const glm::vec3 tangent(direction.z, 0, -direction.x);
      const auto sideName = std::to_string(side);
      const bool door = direction == incoming || direction == outgoing || side == annexSide;
      if (!open) {
        for (int bay = -1; bay <= 1; ++bay) {
          if (bay == 0 && (door || (unit == 0 && side == 2 && infinite))) continue;
          if (config.mode != 0 && rand(4 + side * 3 + bay + 1) % 100 >= 30 + density / 2)
            continue;
          add(items, unit, "wall/" + sideName + "/" + std::to_string(bay), wallModel,
              at + direction * 2.85f + tangent * static_cast<float>(bay * 2),
              config.mode == 0 ? 1.0f : 0.75f, direction.x == 0 ? 0.0f : 90.0f, wallTint);
        }
        if (door && rand(20 + side) % 100 < density)
          add(items, unit, "torch/" + sideName, torchModel,
              at + direction * 2.45f + tangent * 1.55f + glm::vec3(0, 0.9f, 0),
              0.9f, 90.0f * side);
      }
      if (rand(24 + side) % 100 < density / 2)
        add(items, unit, "pillar/" + sideName, pillarModel,
            at + direction * 2.15f + tangent * 2.15f, 0.6f + 0.1f * (rand(28 + side) % 3),
            static_cast<float>(rand(32 + side) % 360));
    }
  }
  const auto start = center(config, 0);
  record["start"] = {start.x, start.y + 0.12f, start.z};
  if (infinite) {
    record.erase("goal");
    J props = J::array({{{"glb", model_path(pillarModel)}, {"scale", {0.8, 1.4}}}});
    J biome = {{"ground", "#535d4e"}, {"density", config.density / 100.0},
               {"props", std::move(props)}};
    record["world"] = {{"seed", config.seed}, {"chunk", 16}, {"radius", 2},
                       {"trail", "#726d55"}, {"biomes", J::array({std::move(biome)})}};
  } else {
    record.erase("world");
    const auto goal = center(config, config.count - 1);
    record["goal"] = {goal.x, goal.y, goal.z - (config.count == 1 ? 2.0f : 0.0f)};
  }
}

static bool check(std::string& error) {
  const auto fail = [&](const char* what) {
    error = what;
    return false;
  };
  for (const auto* mode : modes) {
    for (const auto* structure : structures) {
      J settings = {{"mode", mode}, {"structure", structure}, {"count", 24}};
      J record, duplicate;
      BuilderWorld::apply(settings, record);
      BuilderWorld::apply(settings, duplicate);
      if (record != duplicate) return fail("World settings yielded different records on regeneration.");
      const bool infinite = Settings(settings).infinite();
      if (record.contains("world") != infinite || record.contains("goal") == infinite)
        return fail("World settings produced the wrong runtime world type.");
      std::set<std::string> ids;
      int floors = 0;
      for (const auto& item : record["items"]) {
        if (!ids.insert(item["builder_id"].get<std::string>()).second)
          return fail("World items have duplicate IDs.");
        if (item["builder_id"].get<std::string>().ends_with("/floor")) ++floors;
        if (!fs::is_regular_file(res_path(item["glb"].get<std::string>())))
          return fail("A world kit model is missing.");
      }
      if (floors != 24 || !record["start"].is_array())
        return fail("World settings did not produce every starter unit and a spawn.");
      toggle_pin(settings, 0);
      reseed(settings);
      settings["density"] = 100;
      BuilderWorld::apply(settings, duplicate);
      auto first = [](const J& generated) {
        J unit = J::array();
        for (const auto& item : generated["items"])
          if (item["builder_unit"] == 0) unit.push_back(item);
        return unit;
      };
      if (first(record) != first(duplicate))
        return fail("Regeneration changed a pinned starter unit.");
    }
  }
  J rooms, reseeded, settings = {{"mode", "procedural"}, {"structure", "rooms"}};
  BuilderWorld::apply(settings, rooms);
  reseed(settings);
  BuilderWorld::apply(settings, reseeded);
  auto annexes = [](const J& generated) {
    J positions = J::array();
    for (const auto& item : generated["items"])
      if (item["builder_id"].get<std::string>().ends_with("/annex")) positions.push_back(item["p"]);
    return positions;
  };
  if (annexes(rooms).empty() || annexes(rooms) == annexes(reseeded))
    return fail("Room regeneration did not change the floor plan.");
  return true;
}
} // namespace BuilderWorld
