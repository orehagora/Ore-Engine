// game/survival.gd: health, hunger, eating, damage with a knock back, death and waking up again, sleep, experience
// (its marks on the TV, hud() and _show(), are the screens': they draw hp, hunger, xp, flash, dark, dead, _dead_t).
#include "sandbox.h"
#include "game.h"
#include "units/failure_policy.h"
#include "combat.h"
#include "ui_kit.h"
#include "melee.h"
#include "squad.h"
#include "extras_i.h"
#include <cmath>

void Survival::tick(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f; // Godot's physics step is the double 1/60
  flash = std::max(0.0f, flash - delta_f * 1.5f);
  if (sleep_t > 0) {
    sleep_t -= delta;
    dark = std::min(1.0f, dark + delta_f * 2.0f);
    if (sleep_t <= 0) {
      box->day = 0.02; // morning
      dark = 0;
      box->tell("MORNING");
    }
    return;
  }
  if (dead) {
    _dead_t -= delta; // the death screen reads "BACK HOME IN ceil(_dead_t)"
    if (_dead_t <= 0) Squad::bled(*game) ? _die() : _wake(); // downed (squad.h) and no one came: knocked out now
    return;
  }
  if (!box) return Fx::life_tick(*this, delta); // the arena: no hunger, eating or healing (combat.cpp); effects still pulse
  tire(delta / 60.0);
  const Item* it = box->item(box->held());
  int food = it ? it->food : 0;
  if (box->using_ && food > 0 && (hunger < MAX || Fx::eats_full(*box, box->held()))) { // a cure or tonic food any time (effects.h)
    eat_t += delta;
    _chew -= delta;
    if (_chew <= 0) _chew = 0.3, game->sfx("hit_light");
    if (eat_t >= EAT_TIME) {
      eat_t = 0;
      std::string eaten = box->held();
      box->take(box->held(), 1);
      hunger = std::min((double)MAX, hunger + food);
      box->stats["eaten"] = box->stats["eaten"].get<int>() + 1;
      game->sfx("pickup_heart");
      Fx::ate(*box, eaten);
    }
  } else {
    eat_t = 0;
  }
  _heal_t += delta;
  if (hunger >= 18.0f && hp < MAX && _heal_t >= 3.0f) {
    _heal_t = 0;
    hp += 1;
    tire(0.5);
  } else if (hp >= MAX) {
    _heal_t = 0;
  }
  if (hunger <= 0) {
    _starve_t += delta;
    if (_starve_t >= 5.0f) {
      _starve_t = 0;
      if (hp > 1) hurt(1);
    }
  }
  Fx::player_tick(*box, delta); // status effects: pulses, levels, cures (nothing without effect data)
  if (dead) return;
  if (pile) {
    pile->yaw += delta_f * 2.0f;
    if (glm::distance(game->player.position, pile->at) < 1.6f) _take_pile();
  }
}

// Hunger spent by doing things (points; 20 is a full stomach).
void Survival::tire(double points) { hunger = std::max(0.0, hunger - points); }

// Damage from something at `from` (INF = no direction: a fall, hunger): a red flash, a knock back away from it, and
// death at 0.
void Survival::hurt(int dmg, glm::vec3 from, const std::string& type) {
  if (dead || dmg <= 0 || (game && !Failure::damage(game->rec))) return;
  if (arena && arena->melee && !arena->melee->take(*arena, dmg, from)) return; // dodged, blocked or parried (melee.h)
  if (!type.empty() && (dmg = (int)std::lround(dmg * fx.mul("taken_" + type))) <= 0) return; // damage types: immune (effects.h)
  if (!fx.empty() || !fx.base.empty()) dmg = std::max(1, (int)std::lround(dmg * fx.mul("taken"))); // a guard or weakness effect, a build's toughness
  if (game && game->xi && (dmg = game->xi->absorb(dmg)) <= 0) return; // extras_i energy_shield
  bool aimed = from.x < INF;
  if (aimed && box && !box->armour.empty()) { // a creature's hit: the suit takes some and wears
    dmg = std::max(1, (int)std::lround(dmg * (1.0 - box->items.at(box->armour.item).armour * 0.04)));
    *box->armour.wear -= 1;
    if (*box->armour.wear <= 0) {
      box->armour = {};
      game->sfx("hit_heavy");
    }
  }
  hp -= dmg;
  Json& stats = box ? box->stats : arena->stats;
  stats["hurt"] = stats["hurt"].get<int>() + dmg;
  game->sfx("hurt");
  if (hp > 0) game->happened("hurt", ""); // the streamer flinches
  flash = 0.45f;
  if (aimed) {
    glm::vec3 away = game->player.position - from;
    away.y = 0;
    float l = glm::length(away);
    (box ? box->vel : game->player.velocity) += (l > 0 ? away / l : away) * 6.0f + glm::vec3(0, 5, 0);
  }
  if (hp <= 0 && !Squad::down(*game)) _die(); // with a squad: downed first, an ally may revive (squad.h)
}

void Survival::_die() {
  hp = 0;
  dead = true;
  fx.clear(); // death ends every effect
  deaths++;
  _dead_t = WAKE_TIME;
  eat_t = 0;
  if (!box) return game->sfx("game_over"), game->happened("died", ""); // the arena: nothing carried to leave behind
  box->mining = false;
  box->using_ = false;
  box->set_open(false);
  std::vector<Slot> slots; // only the newest bundle waits
  for (int i = 0; i < Sandbox::SLOTS; i++)
    if (!box->inv[i].empty()) slots.push_back(box->inv[i]), box->inv[i] = {};
  if (!box->armour.empty()) slots.push_back(box->armour), box->armour = {};
  pile.reset();
  xp /= 2; // half the experience is lost
  if (!slots.empty()) pile = Pile{game->player.position, slots};
  box->_ui_dirty = true;
  game->sfx("game_over");
  game->happened("died", "");
}

void Survival::_wake() {
  dead = false;
  hp = max_hp;
  hunger = MAX;
  if (!box) return arena->respawn();
  box->spawn(bed != NOWHERE && box->vox.get_block(bed) == box->vox.ids.at("bed") ? glm::vec3(bed) : home);
  box->bot.epoch++; // whatever the auto-player was doing is stale
}

// Everything in the bundle comes back (what does not fit stays in it).
void Survival::_take_pile() {
  std::vector<Slot> left;
  for (Slot& s : pile->slots)
    if (!box->put(s)) left.push_back(s);
  game->sfx("pickup_gem");
  if (left.empty()) pile.reset();
  else pile->slots = left;
}

// The use button on a bed: home from now on; at night (nothing hostile within 8 m) sleep until morning.
bool Survival::sleep(glm::ivec3 cell) {
  bed = cell;
  if (box->daylight() > 0.35f) {
    box->tell("HOME SET: YOU WAKE HERE");
    return true;
  }
  if (box->mobs.threat(game->player.position, 8.0f)) { // 4b-2 seam (creature_ai.gd)
    box->tell("YOU CANNOT SLEEP: SOMETHING IS NEAR");
    return false;
  }
  sleep_t = SLEEP_TIME;
  slept++;
  box->mining = false;
  box->using_ = false;
  box->tell("SLEEPING...");
  game->happened("night", "");
  return true;
}

bool Survival::pile_near(float radius) const { return pile && glm::distance(game->player.position, pile->at) < radius; }

// Experience gained (orbs, smelting): the bar fills, a new level is said.
void Survival::add_xp(int n) {
  int was = level();
  xp += std::max(0, n);
  if (level() > was) {
    game->sfx("powerup");
    if (box) box->tell("LEVEL " + std::to_string(level()));
    else Ui::pop(*game, game->player.position + glm::vec3(0, 1.6f, 0), "LEVEL " + std::to_string(level())); // the arena, or a character build's own (charbuild.h)
    game->happened("level_up", std::to_string(level()));
  }
}

// The level the points reach: level L takes 10 + 5 L points more than L - 1 (a character build's curve may differ).
int Survival::need(int l) const {
  if (xp_table.empty()) return std::max(1, xp_base + xp_per * l);
  return std::max(1, l < (int)xp_table.size() ? xp_table[l] : xp_table.back() + xp_per * (l - (int)xp_table.size() + 1));
}

int Survival::level() const {
  int l = 0, left = xp;
  while (left >= need(l)) left -= need(l), l++;
  return l;
}

// How far into the current level (0..1).
float Survival::level_part() const {
  int l = 0, left = xp;
  while (left >= need(l)) left -= need(l), l++;
  return (float)left / need(l);
}

// Spends whole levels (repairs): back to the start of the level that many below.
void Survival::spend_levels(int n) {
  int target = std::max(0, level() - n), total = 0;
  for (int l = 0; l < target; l++) total += need(l);
  xp = total;
}
