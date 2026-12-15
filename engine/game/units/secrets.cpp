#include "secrets.h"
#include "../game.h"
#include "../ui_kit.h"

#include <algorithm>
#include <set>
#include <string_view>

using nlohmann::json;

namespace {
bool secret_id(const json& id) {
  return id.is_string() && !id.get_ref<const std::string&>().empty();
}
}

Secrets::Count Secrets::count(const Game& g, const json& flags) {
  Count c;
  if (!flags.is_array()) return c;
  std::set<std::string_view> unique;
  for (const auto& id : flags) {
    if (!secret_id(id)) continue;
    const auto& flag = id.get_ref<const std::string&>();
    if (!unique.insert(flag).second) continue;
    ++c.total;
    c.found += g.flag(flag);
  }
  return c;
}

Secrets::Count Secrets::count(const Game& g) {
  auto flags = g.rec.find("secrets");
  return flags == g.rec.end() ? Count{} : count(g, *flags);
}

namespace {
// Share the game's discovery flags with the HUD and screen results.
const bool registered = [] {
  Ui::source([](const Game& g, const std::string& name, double& value) {
    if (name != "secrets_found" && name != "secrets_total") return false;
    const auto c = Secrets::count(g);
    if (!c.total) return false;
    value = name == "secrets_found" ? c.found : c.total;
    return true;
  });
  Ui::verb("discover_secret", [](Game& g, const auto& words) {
    if (words.size() != 2 || g.flag(words[1])) return;
    auto flags = g.rec.find("secrets");
    if (flags == g.rec.end() || !flags->is_array()) return;
    if (std::find(flags->begin(), flags->end(), json(words[1])) == flags->end()) return;
    g.set_flag(words[1]);
    g.happened("secret", words[1]);
  });
  Ui::on_restart([](Game& g) {
    auto flags = g.rec.find("secrets");
    if (flags == g.rec.end() || !flags->is_array()) return;
    for (const auto& id : *flags)
      if (secret_id(id)) g.set_flag(id.get_ref<const std::string&>(), false);
  });
  return true;
}();
}
