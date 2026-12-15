#pragma once

#include "game.h"

namespace SoundFeedback {
inline std::string cue(const nlohmann::json& record, const std::string& id) {
  const auto spec = record.find("sound_feedback");
  if (spec == record.end() || !spec->is_object()) return id;
  const auto remap = spec->find("remap");
  if (remap == spec->end() || !remap->is_object()) return id;
  const auto found = remap->find(id);
  if (found == remap->end()) return id;
  if (*found == false) return {};
  return found->is_string() ? found->get<std::string>() : id;
}

inline void hear(Game& game) {
  const auto spec = game.rec.find("sound_feedback");
  if (spec == game.rec.end() || !spec->is_object()) return;
  const auto events = spec->find("events");
  if (events == spec->end() || !events->is_object() || events->empty()) return;
  game.happened.add("sound_feedback", [&game, cues = *events](const std::string& event, const std::string& detail) {
    if (!game.sfx || game.state != "play") return;
    const auto cue = cues.find(event);
    if (cue == cues.end()) return;
    if (cue->is_string()) {
      game.sfx(cue->get<std::string>());
    } else if (cue->is_object()) {
      const auto specific = cue->find(detail);
      const auto selected = specific == cue->end() ? cue->find("*") : specific;
      if (selected != cue->end() && selected->is_string()) { // "...@n": n is the event's detail (a combo's step: a semitone each)
        std::string id = selected->get<std::string>();
        game.sfx(id.ends_with("@n") ? id.substr(0, id.size() - 1) + detail : id);
      }
    }
  });
}
}
