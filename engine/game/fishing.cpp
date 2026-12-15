#include "fishing.h"
#include "game.h"
#include "gd.h"
#include "ui_kit.h"
#include <SDL3/SDL_scancode.h>
#include <algorithm>
#include <bit>
using nlohmann::json;

// ---------- rules ----------
static double rnd(FishingState& s) {
  s.rng ^= s.rng << 13, s.rng ^= s.rng >> 17, s.rng ^= s.rng << 5; // xorshift32: the same seed, the same fish
  return (s.rng % 10000) / 10000.0;
}

void Fishing::make(FishingState& s, const json& spec) {
  json sp = spec.is_object() ? spec : json::object();
  s = FishingState();
  s.spec = sp;
  s.rng = (uint32_t)sp.value("seed", 1) * 2654435761u + 3;
  s.cast_max = sp.value("cast_max", 100.0), s.charge_s = sp.value("charge_s", 1.2), s.window = sp.value("hook_window", 0.8), s.reel = sp.value("reel", 10.0);
  s.reel_up = sp.value("reel_up", 0.5), s.relax = sp.value("relax", 0.8), s.snap = sp.value("snap", 1.0), s.slack_s = sp.value("slack_s", 3.0), s.min_cast = sp.value("min_cast", 8.0);
  if (sp.contains("bite_wait") && sp["bite_wait"].size() == 2) s.wait[0] = sp["bite_wait"][0].get<double>(), s.wait[1] = sp["bite_wait"][1].get<double>();
  json b = sp.value("bot", json::object());
  s.reaction = b.value("reaction", 0.25), s.ease = b.value("ease", 0.72), s.resume = b.value("resume", 0.5);
  json fish = sp.value("fish", json::parse(R"({
    "minnow": {"called": "MINNOW", "pull": 0.2, "stamina": 2, "weight": 0.3, "rarity": 6, "range": [0, 60]},
    "perch":  {"called": "PERCH",  "pull": 0.3, "stamina": 3, "weight": 1.2, "rarity": 4, "range": [10, 90]},
    "pike":   {"called": "PIKE",   "pull": 0.5, "stamina": 5, "weight": 4.5, "rarity": 2, "range": [40, 100]}})"));
  for (auto& [id, k] : fish.items()) {
    FishKind f;
    f.id = id, f.called = k.value("called", to_upper(id)), f.item = k.value("item", id);
    f.pull = k.value("pull", 0.3), f.stamina = k.value("stamina", 3.0), f.weight = k.value("weight", 1.0), f.rarity = k.value("rarity", 1.0);
    if (k.contains("range") && k["range"].size() == 2) f.rmin = k["range"][0].get<double>(), f.rmax = k["range"][1].get<double>();
    s.kinds.push_back(f);
  }
}

std::string Fishing::update(FishingState& s, double dt, bool button) {
  bool edge = button && !s.prev;
  s.prev = button, s.time += dt;
  if (s.msg_t > 0) s.msg_t -= dt;
  std::string ev;
  auto end = [&](const std::string& e, const std::string& m) { s.phase = "idle", s.msg = m, s.msg_t = 1.5, s.running = false, ev = e; };
  if (s.phase == "idle") {
    if (edge) s.phase = "charge", s.charge = 0;
  } else if (s.phase == "charge") {
    s.charge = std::min(1.0, s.charge + dt / s.charge_s);
    if (!button) {
      s.cast_d = s.charge * s.cast_max;
      if (s.cast_d < s.min_cast) end("", "TOO SHORT");
      else s.phase = "wait", s.timer = s.wait[0] + (s.wait[1] - s.wait[0]) * rnd(s), s.casts++, ev = "cast";
    }
  } else if (s.phase == "wait") {
    if ((s.timer -= dt) <= 0) {
      double sum = 0;
      for (auto& k : s.kinds) sum += s.cast_d >= k.rmin && s.cast_d <= k.rmax ? k.rarity : 0;
      if (sum <= 0) end("nothing", "NOTHING BITES HERE");
      else {
        double pick = rnd(s) * sum;
        for (int i = 0; i < (int)s.kinds.size(); i++) {
          const FishKind& k = s.kinds[i];
          if (s.cast_d < k.rmin || s.cast_d > k.rmax) continue;
          s.fish = i;
          if ((pick -= k.rarity) <= 0) break;
        }
        s.phase = "bite", s.timer = s.window, ev = "bite";
      }
    }
  } else if (s.phase == "bite") {
    if (edge) {
      s.phase = "fight", s.dist = s.cast_d, s.tension = 0.35, s.stamina = s.kinds[s.fish].stamina, s.slack = 0, s.running = false, s.run_t = 1.0, s.reeling = true, ev = "hooked";
    } else if ((s.timer -= dt) <= 0) s.escaped++, end("escaped", "IT GOT AWAY");
  } else if (s.phase == "fight") {
    const FishKind& k = s.kinds[s.fish];
    s.reeling = button;
    if ((s.run_t -= dt) <= 0) { // the fish runs for a while, then rests, until it tires
      if (s.stamina > 0) s.running = !s.running, s.run_t = s.running ? 0.8 + rnd(s) * 0.8 : 1.2 + rnd(s) * 1.2;
      else s.running = false, s.run_t = 1;
    }
    if (s.running) s.stamina -= dt;
    s.tension = std::clamp(s.tension + ((button ? s.reel_up : -s.relax) + (s.running ? k.pull * 1.2 : 0)) * dt, 0.0, 1.2);
    if (button) s.dist -= s.reel * (s.running ? 0.2 : 1.0) * (s.stamina <= 0 ? 1.3 : 1.0) * dt;
    if (s.running) s.dist += 6 * k.pull * dt;
    s.slack = s.tension <= 0.02 ? s.slack + dt : 0;
    if (s.tension >= s.snap) s.snapped++, end("snapped", "LINE SNAPPED");
    else if (s.slack >= s.slack_s) s.escaped++, end("escaped", "THE LINE WENT SLACK");
    else if (s.dist <= 0) {
      double w = k.weight * (0.8 + rnd(s) * 0.4);
      s.caught++, s.last_caught = s.fish, s.species |= 1u << s.fish, s.best = std::max(s.best, w), s.total += w;
      char t[64];
      snprintf(t, sizeof t, "CAUGHT A %s  %.1f KG", k.called.c_str(), w);
      end("caught", t);
    }
  }
  return ev;
}

bool Fishing::bot_button(FishingState& s, double dt) {
  if (s.phase == "idle") {
    if (s.prev || s.msg_t > 0.5) return false; // let the message be read, and let go so the next press is a press
    s.react = 0, s.want = 0.35 + rnd(s) * 0.5;
    return true;
  }
  if (s.phase == "charge") return s.charge < s.want;
  if (s.phase == "bite") return (s.react += dt) >= s.reaction;
  if (s.phase == "fight") {
    if (s.tension >= s.ease) s.reeling = false;
    else if (s.tension <= s.resume) s.reeling = true;
    return s.reeling;
  }
  return false;
}

std::string Fishing::bot_says(const FishingState& s) {
  char t[160];
  if (s.phase == "idle") return "hold Space to start a cast";
  if (s.phase == "charge") return snprintf(t, sizeof t, "charge the cast to %d%% and let go", (int)(s.want * 100)), t;
  if (s.phase == "wait") return snprintf(t, sizeof t, "wait for a bite, the lure is %d m out", (int)s.cast_d), t;
  if (s.phase == "bite") return "the float dipped: press Space to hook it";
  snprintf(t, sizeof t, "%s the %s: tension %d%%, %s", s.reeling ? "reel in" : "let the line rest, then reel in", s.kinds[s.fish].called.c_str(), (int)(s.tension * 100), s.reeling ? "keep reeling" : "easing off");
  return t;
}

// ---------- on the ui screen ----------
namespace {
FishingState* st(const Game& g) {
  if (!g.ui) return nullptr;
  auto it = g.ui->mods.find("fishing");
  return it == g.ui->mods.end() ? nullptr : static_cast<FishingState*>(it->second.get());
}

void sync(Game& g, const FishingState& s) {
  auto put = [&](const char* k, double v) { if (Ui::value(g, k) != v) Ui::set(g, k, v); };
  put("caught", s.caught), put("snapped", s.snapped), put("escaped", s.escaped), put("casts", s.casts), put("species", std::popcount(s.species));
  put("best", floor(s.best * 10)), put("weight", floor(s.total * 10)), put("tension", floor(s.tension * 100)), put("charge", floor(s.charge * 100));
}

void step(Game& g, float dt) {
  FishingState* s = st(g);
  if (!s) return;
  bool button = g.ai ? Fishing::bot_button(*s, dt) : g.keys && !g.typing && (g.keys[SDL_SCANCODE_SPACE]);
  std::string ev = Fishing::update(*s, dt, button);
  if (g.ai) g.ui->why = Fishing::bot_says(*s);
  if (ev == "caught") {
    const FishKind& k = s->kinds[s->last_caught];
    if (g.pack) Ui::act(g, "give " + k.item);
    if (g.happened) g.happened("caught", k.id);
    if (g.sfx) g.sfx("level_clear");
    Ui::pop(g, {120, 60, 0}, "CAUGHT!", glm::vec4(1, 0.9f, 0.3f, 1), false);
  } else if (ev == "snapped" || ev == "escaped") {
    if (g.happened) g.happened(ev, "");
    if (g.sfx) g.sfx("ui_denied");
  }
  sync(g, *s);
}

const glm::vec4 PAL[4] = {{0.75f, 0.8f, 0.85f, 1}, {0.85f, 0.7f, 0.3f, 1}, {0.45f, 0.7f, 0.4f, 1}, {0.75f, 0.45f, 0.8f, 1}};

void draw(const Game& g, UiCanvas& cv) {
  const FishingState* sp = st(g);
  if (!sp) return;
  const FishingState& s = *sp;
  float w = (float)cv.w, h = (float)cv.h, wy = floorf(h * 0.42f), shore = 34, span = w - 62;
  Ui::fill(cv, 0, 0, w, wy, {0.45f, 0.65f, 0.85f, 1});
  Ui::fill(cv, 0, wy, w, h - wy, {0.12f, 0.3f, 0.5f, 1});
  Ui::fill(cv, 0, wy - 4, shore, h - wy + 4, {0.35f, 0.28f, 0.18f, 1});
  Ui::fill(cv, 18, wy - 22, 4, 18, {0.9f, 0.8f, 0.6f, 1}); // the angler
  Ui::fill(cv, 20, wy - 26, 12, 2, {0.3f, 0.2f, 0.1f, 1});  // the rod
  float tx = 32, ty = wy - 27, lx = shore + (float)(s.phase == "fight" ? s.dist : s.cast_d) / (float)s.cast_max * span, ly = wy + 1 + (s.phase == "bite" ? 3 : 0);
  if (s.phase == "charge") lx = shore + (float)s.charge * span * 0.15f, ly = wy - 12; // the lure hangs from the rod
  if (s.phase != "idle")
    for (int i = 0; i <= 28; i++) Ui::fill(cv, tx + (lx - tx) * i / 28, ty + (ly - ty) * i / 28, 1, 1, {1, 1, 1, 0.8f});
  if (s.phase != "idle") Ui::fill(cv, lx - 2, ly - 2, 4, 4, s.phase == "bite" ? glm::vec4(1, 0.9f, 0.2f, 1) : glm::vec4(0.95f, 0.25f, 0.2f, 1));
  if ((s.phase == "bite" || s.phase == "fight") && s.fish >= 0) {
    float fy = wy + 14 + (s.phase == "fight" ? 6 * sinf((float)s.time * (s.running ? 14 : 4)) : 0);
    Ui::fill(cv, lx - 6, fy, 12, 5, PAL[s.fish % 4]), Ui::fill(cv, lx + 6, fy - 1, 3, 7, PAL[s.fish % 4]);
  }
  std::string prompt = s.phase == "idle" ? "HOLD SPACE TO CAST" : s.phase == "charge" ? "LET GO TO CAST" : s.phase == "wait" ? "WAIT FOR A BITE" : s.phase == "bite" ? "BITE! PRESS SPACE" : "HOLD TO REEL, LET GO TO EASE";
  if (s.msg_t > 0) prompt = s.msg;
  Ui::text(cv, 0, 8, prompt, s.phase == "bite" ? glm::vec4(1, 0.9f, 0.3f, 1) : glm::vec4(1), 8, 1, w);
  Ui::text(cv, 6, 20, "CAUGHT " + std::to_string(s.caught));
  if (s.phase == "charge") Ui::bar(cv, 40, h - 14, 90, 6, (float)s.charge, {0.9f, 0.7f, 0.2f, 1}, "CAST");
  if (s.phase == "fight") { // the tension gauge: green under the bot's ease line, yellow above, red at the snap
    float gx = w - 16, gy = wy + 8, gh = h - wy - 22;
    Ui::fill(cv, gx - 1, gy - 1, 12, gh + 2, {0, 0, 0, 0.8f});
    float tp = std::clamp((float)(s.tension / s.snap), 0.0f, 1.0f);
    Ui::fill(cv, gx, gy + gh * (1 - tp), 10, gh * tp, tp < 0.7f ? glm::vec4(0.35f, 0.8f, 0.4f, 1) : tp < 0.9f ? glm::vec4(0.95f, 0.8f, 0.25f, 1) : glm::vec4(0.9f, 0.25f, 0.2f, 1));
    Ui::text(cv, gx - 6, gy + gh + 2, "TENSION");
  }
}

void load(Game& g) {
  if (!g.rec.contains("fishing") || !g.rec["fishing"].is_object() || !g.ui) return;
  auto s = std::make_shared<FishingState>();
  Fishing::make(*s, g.rec["fishing"]);
  g.ui->goal = "Goal: catch fish";
  g.ui->mods["fishing"] = s;
  sync(g, *s);
}

struct Reg {
  Reg() { Ui::mod({load, step, draw}); }
} reg;
} // namespace
