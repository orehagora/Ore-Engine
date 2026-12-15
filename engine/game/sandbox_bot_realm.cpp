// The auto-player's realm jobs (not in sandbox_bot.gd): the four realm achievements as goal jobs in _for_goal's style.
// Copper Arch: gear up, copper blocks into an arch, a kiln lamp on it, through the veil. Cinder Picker: tunnel to
// ember ore in the Kilnlands. Dim Plains: ember for a plate and a sigil, home, the plate laid and lit, through it.
// Ashfall: ring the bell stones and hit the ashwing while it rests. Then home. Each call does one job and returns
// 1/0 (done or failed) or -1 when no realm job is due (always at home with achievements off: Godot's bot unchanged).
#include "achievements.h"
#include "game.h"
#include "gdmath.h"
#include "sandbox.h"
using nlohmann::json;
using namespace gd;

static const glm::ivec3 UPI{0, 1, 0}, DOWNI{0, -1, 0};
static glm::vec3 mid(glm::ivec3 c) { return glm::vec3(c) + glm::vec3(0.5f, 0, 0.5f); }
static float flat(glm::vec3 a, glm::vec3 b) { return glm::length(glm::vec2(a.x - b.x, a.z - b.z)); }
static const std::map<std::string, std::string> MINED = {{"copper_ore", "copper_ore"}, {"iron_ore", "iron_ore"}, {"crystal", "crystal_ore"}, {"ember_shard", "ember_ore"}};

// A gateway's frame cells in building order: an arch's posts from the ground up, then its lintel; a plate's ring, then its middle.
static std::vector<glm::ivec3> frame_cells(const json& gate, glm::ivec3 o, glm::ivec3 a) {
  std::vector<glm::ivec3> out;
  if (gate["shape"] == "arch") {
    for (int k : {-1, 1})
      for (int y = 0; y < 4; y++) out.push_back(o + a * k + UPI * y); // one post with its end of the lintel, the other, the middle
    out.push_back(o + UPI * 3);
  } else {
    for (int z = -1; z < 2; z++)
      for (int x = -1; x < 2; x++)
        if (x || z) out.push_back(o + glm::ivec3(x, -1, z));
    out.push_back(o + DOWNI);
  }
  return out;
}

void Bot::_say(const std::string& t, const std::string& how) { task = t, note = why + how, note_for = t; }

std::string Bot::_kit_lacks(int food) const {
  if (_tier("pick") < 4) return "iron_pick"; // crystal for the lamp and the sigil needs it
  if (_tier("sword") < 4) return "iron_sword";
  if (_armour() < 12 && box->count("iron_armour") == 0) return "iron_armour"; // _plan puts it on
  if (_food_count() < food) return "cooked_meat";
  return "";
}

// Ember shards still to find for the plate (9 ember blocks, less those laid or carried) and the sigil.
static int shards_needed(const Bot& bot) {
  const Sandbox& b = *bot.box;
  const json& gate = b.realm.realms()["steppe"]["gate"];
  int frame = b.vox.ids.at(gate["frame"].get<std::string>()), left = 9;
  if (auto g = bot.gates.find("steppe"); g != bot.gates.end()) {
    if (b.vox.get_block(g->second.first) == b.vox.ids.at(gate["veil"].get<std::string>())) return 0;
    for (auto& c : frame_cells(gate, g->second.first, g->second.second)) left -= b.vox.get_block(c) == frame;
  }
  return std::max(0, left - b.count("ember_block")) * 4 + (b.count("steppe_sigil") ? 0 : 3);
}

int Bot::_for_realm(const std::string& aim) {
  Sandbox& b = *box;
  const std::string here = b.realm.here;
  bool to_kiln = aim == "/ev/biome/the Kilnlands" || aim == "/mined/ember_ore";
  bool to_steppe = aim == "/ev/biome/the Hollow Steppe" || aim == "/ev/boss_down/the ashwing";
  if ((to_kiln || to_steppe || !here.empty()) && b.life.pile) { // it died in a realm: back through the gateway and along its tunnel for its things
    std::string at = vox->realm_at(b.life.pile->at.x);
    if (!at.empty() && here.empty() && gates.count(at) && vox->get_block(gates[at].first) == vox->ids.at(b.realm.realms()[at]["gate"]["veil"].get<std::string>())) {
      why = "back for the things it dropped: ";
      int r = _tier("sword") < 2 ? _gain("stone_sword", 1) : b.life.hp < 18 ? -1 : _gateway(at); // something to fight with, and healed, first
      if (r < 0 && b.life.hp < 18) _say("rest", "heal first"), r = b.life.hunger >= 18.0f ? (int)_wait_s(2.0) : _food() != "" ? (int)_eat(_food()) : -1; // no food: the usual jobs find some
      why.clear();
      return r;
    }
    if (!at.empty() && at == here && trail_in == here && !trail.empty()) {
      _say("fetch", "along its tunnel to the things it dropped");
      for (glm::ivec3 c : std::vector<glm::ivec3>(trail))
        if (!b.life.pile || b.life.pile_near(3.0f) || !_walk_to(mid(c), 0.35f, 10.0)) break;
      if (b.life.pile) _walk_to(b.life.pile->at, 0.5f, 10.0);
      return 1;
    }
  }
  if (!to_kiln && !to_steppe) return here.empty() ? -1 : _go_home() ? 1 : 0; // nothing (more) for a realm: home
  if (b.life.hp < 20 && b.life.hunger < 18.0f && _food() != "") { // healing needs a full stomach (and no food grows in a realm)
    task = "eat";
    return _eat(_food()) ? 1 : 0;
  }
  if (here == "kiln" && (b.life.hp <= 8 || (b.life.hunger <= 8.0f && _food() == ""))) { // too hurt or hungry to stay among its creatures: home, then back
    why = "too hurt to stay, home to heal: ";
    bool ok = _go_home();
    why.clear();
    return ok;
  }
  if (here.empty() && !trail.empty() && trail_in.empty() && b.day > 0.36) {
    _say("climb", "back up its tunnel before dark");
    return _back_up() ? 1 : 0;
  }
  if (here == "kiln") {
    if (aim == "/ev/biome/the Kilnlands") {
      _say("look round", "it has come through into the Kilnlands");
      return _wait_s(1.0) ? 1 : 0;
    }
    int want = aim == "/mined/ember_ore" ? b.count("ember_shard") + 1 : shards_needed(*this);
    if (b.count("ember_shard") < want) return _gain("ember_shard", want);
    return _go_home() ? 1 : 0; // enough ember for the plate and the sigil: home to build it
  }
  if (here == "steppe") {
    for (auto& c : std::vector<MobP>(b.mobs.live))
      if (json_get(c->k(), "behaviour", "") == "dragon" && c->mode != "dead") return _dragon_fight(c) ? 1 : 0;
    _say("look round", aim == "/ev/biome/the Hollow Steppe" ? "it has come through into the Hollow Steppe" : "wait for the ashwing to come");
    return _wait_s(1.0) ? 1 : 0;
  }
  bool for_ember = !to_kiln && shards_needed(*this) > b.count("ember_shard"); // the plate's ember is in the Kilnlands
  std::string realm = to_kiln || for_ember ? "kiln" : "steppe";
  std::string called = b.realm.realms()[realm].value("called", realm);
  int food = 6;
  if (int f = _farm(); f >= 0) return f; // its wheat field looked after while it is home
  if (std::string lack = _kit_lacks(food); !lack.empty()) { // the owner's standard allows gearing up first
    why = "gear up for " + called + " first (an iron pick, sword and armour, " + std::to_string(food) + " food): ";
    int iron = (_tier("pick") < 4 ? 3 : 0) + (_tier("sword") < 4 ? 2 : 0) + (_armour() < 12 && !b.count("iron_armour") ? 5 : 0); // all the kit's iron in one trip
    int r = lack != "cooked_meat" && _tier("pick") >= 3 && b.count("iron_ingot") + b.count("iron_ore") < iron ? _gain("iron_ore", iron - b.count("iron_ingot"))
            : _gain(lack, lack == "cooked_meat" ? food - _food_count() + b.count("cooked_meat") : 1);
    why.clear();
    if (r >= 0) return r;
  }
  if (_armour() < 12 && b.count("iron_armour") > 0) { // carried, not worn: on before going through
    _say("armour", "put the iron armour on before going through to " + called);
    _to_hand("iron_armour");
    game->pitch = 1.2f; // looking up: the button puts it on
    _wait();
    return b.use_press();
  }
  if (b.life.hp < 16) { // healed up first
    _say("rest", "heal before going through to " + called + " (health " + std::to_string(b.life.hp) + ")");
    if (b.life.hunger >= 18.0f || _food() != "") return b.life.hunger >= 18.0f ? _wait_s(2.0) : _eat(_food());
    return -1; // no food: the usual jobs find some
  }
  return _gateway(realm);
}

// One step towards carrying n of an item: mine it (a tunnel to the nearest), chop, hunt, or make it from its recipe
// (its ingredients first, a station put down where none is in reach).
int Bot::_gain(const std::string& item, int n, int depth) {
  Sandbox& b = *box;
  if (b.count(item) >= n || depth > 10) return -1;
  std::string left = Sandbox::nice(item) + " " + std::to_string(b.count(item)) + " of " + std::to_string(n);
  if (auto m = MINED.find(item); m != MINED.end()) {
    if (item == "ember_shard" && b.realm.here != "kiln") return -1;
    if (item == "crystal") n = std::max(n, 2); // the kiln lamp's and the sigil's in one trip down
    int need = (int)vox->defs[vox->ids.at(m->second)].value("tier", 0.0);
    static const char* PICK[] = {"", "wood_pick", "stone_pick", "copper_pick", "iron_pick"};
    if (_tier("pick") < need) return _gain(PICK[std::min(need, 4)], 1, depth + 1);
    _say("seek", "tunnel to the nearest " + Sandbox::nice(m->second) + " (" + left + ")");
    return _seek(m->second) ? 1 : 0;
  }
  bool down = !trail.empty() && b.realm.here.empty() && trail_in.empty(); // in its tunnel: up first for what is done up top
  auto up = [&] {
    _say("climb", "back up its tunnel to make " + Sandbox::nice(item));
    return _back_up() ? 1 : 0;
  };
  if (down && (item == "log" || item == "raw_meat")) return up();
  if (item == "log") {
    _say("chop", "chop a tree for wood (" + left + ")");
    return _chop() ? 1 : 0;
  }
  if (item == "cobble") {
    if (_tier("pick") < 1) return _gain("wood_pick", 1, depth + 1); // stone gives nothing to a bare hand
    _say("dig", "dig for stone (" + left + ")");
    return _dig() ? 1 : 0;
  }
  if (item == "raw_meat") {
    MobP m = _prey(true);
    if (!m) return -1; // none in sight: food is taken along when there is some, never waited for
    _say("hunt", "hunt the " + m->name + " for meat to take along");
    return _hunt(m) ? 1 : 0;
  }
  const Json* r = nullptr;
  for (auto& x : b.recipes)
    if (x["make"] == item && (!r || (b.lacks(*r) == "missing" && b.lacks(x) != "missing"))) r = &x;
  if (!r) return -1;
  int per = (*r)["n"].get<int>(), crafts = (n - b.count(item) + per - 1) / per;
  for (auto& [k, v] : (*r)["from"].items())
    if (int need = v.get<int>() * crafts; b.count(k) < v.get<int>() || (MINED.count(k) && b.count(k) < need)) return _gain(k, need, depth + 1); // ore: all of it first
  if (down) return up();
  std::string at = r->value("at", "");
  if (!at.empty() && !b.near(at) && b.clock < make_after) // the one it last tried to walk to could not be reached: forgotten
    stations.erase(std::remove_if(stations.begin(), stations.end(), [&](auto& s) { return s.second == at; }), stations.end());
  if (!at.empty() && !b.near(at) && _station(at) == NOWHERE) { // none it can walk to: one here
    if (b.count(at) == 0) return _gain(at, 1, depth + 1);
    _say("place " + at, "put a " + Sandbox::nice(at) + " down here to make " + Sandbox::nice(item));
    return _place_station(at) ? 1 : 0;
  }
  if (at == "furnace" && !b.bench.has_fuel()) return _gain("log", b.count("log") + 1, depth + 1);
  _say("craft " + item, "make " + left);
  return _make(*r) ? 1 : 0;
}

// The bag full (no empty slot: nothing new fits, so crafting and smelting fail): spare things (loose ground blocks,
// saplings, wool, hide, tools it carries a better one of) into a chest of its own (put down here, made when it has the
// planks); no chest to be had, its smallest stack of loose blocks put down round it. False when there is room.
bool Bot::_dump() {
  Sandbox& b = *box;
  static const std::set<std::string> loose = {"dirt", "sand", "gravel", "slag", "ash_soil", "dust", "slate"}; // never saplings: put down they grow into trees round it
  auto spare = [&](const Slot& s) {
    static const std::set<std::string> kept = {"wool", "hide", "seeds", "gun_powder", "rotten_meat", "stone_bricks", "glass", "sapling", "fibre"};
    const Item& it = b.items.at(s.item);
    return loose.count(s.item) || kept.count(s.item) || (!it.tool.empty() && it.tool != "bow" && _tier(it.tool) > it.tier);
  };
  int pick = -1;
  for (int i = 0; i < Sandbox::SLOTS; i++) {
    const Slot& s = b.inv[i];
    if (s.empty()) return false;
    if (loose.count(s.item) && (pick < 0 || s.n < b.inv[pick].n)) pick = i;
  }
  if (glm::ivec3 ch = _station("chest"); ch != NOWHERE) {
    _say("tidy", "the bag is full: spare things into its chest");
    int stored = 0;
    if (_walk_to(mid(ch), 2.0f, 20.0)) {
      _look(glm::vec3(ch) + glm::vec3(0.5f, 0.9f, 0.5f), 0.8);
      if (b.use_press() && b.chest_at == ch)
        for (int i = 0; i < Sandbox::SLOTS; i++)
          if (!b.inv[i].empty() && spare(b.inv[i]) && _wait_s(0.2)) stored += b.store(i);
      _wait_s(0.3);
      b.set_open(false);
    }
    if (stored == 0) // full or out of reach: forgotten (a new one next time)
      stations.erase(std::remove_if(stations.begin(), stations.end(), [&](auto& s) { return s.second == "chest"; }), stations.end());
    return true;
  }
  if (b.count("chest") > 0) {
    _say("place chest", "the bag is full: a chest put down for spare things");
    _place_station("chest");
    return true;
  }
  if (pick < 0) return false;
  std::string it = b.inv[pick].item;
  int before = b.count(it), left = b.inv[pick].n;
  _say("tidy", "the bag is full: put " + std::to_string(left) + " " + Sandbox::nice(it) + " down to make room");
  glm::ivec3 f = b.feet();
  for (int y = 0; y < 3 && before - b.count(it) < left; y++)
    for (int dz = -2; dz <= 2 && before - b.count(it) < left; dz++)
      for (int dx = -2; dx <= 2 && before - b.count(it) < left; dx++) {
        glm::ivec3 c = f + glm::ivec3(dx, y, dz);
        if ((dx || dz) && vox->get_block(c) == 0 && vox->solid(c + DOWNI) && !keep.count(c + DOWNI) && !_place(c, it) && !_wait()) return true;
      }
  if (before - b.count(it) < left) _walk_to(game->player.position + glm::vec3(heading) * 4.0f, 1.0f, 4.0); // no more room here: the rest from a few steps on
  else if (b.count("planks") >= 8) _gain("chest", 1); // the slot it freed: a chest for the rest next time
  return true;
}

// Bread for the journeys: a field of eight turned cells round a middle it stands on, near where it is (a wooden hoe,
// the seeds grass gives), ripe wheat cut (the seeds come back with it) and sown again, three wheat baked into bread.
int Bot::_farm() {
  Sandbox& b = *box;
  const auto& ids = vox->ids;
  int ripe = ids.at("wheat_3"), land = ids.at("farmland"), grass = ids.at("grass"), dirt = ids.at("dirt");
  if (farm == NOWHERE) {
    if (b.count("seeds") < 4) return -1;
    glm::ivec3 f = b.feet();
    for (int dist = 3; dist <= 10 && farm == NOWHERE; dist++)
      for (int k = 0; k < 16 && farm == NOWHERE; k++) {
        float an = (float)(k * TAU / 16.0);
        glm::ivec3 o = f + glm::ivec3(roundi(cosf(an) * dist), 0, roundi(sinf(an) * dist));
        int h = vox->surface(o.x, o.z);
        bool ok = h > 0 && abs(h + 1 - f.y) <= 3;
        for (int dz = -1; dz < 2; dz++)
          for (int dx = -1; dx < 2; dx++) {
            glm::ivec3 c(o.x + dx, h, o.z + dz);
            int top = vox->get_block(c);
            ok = ok && vox->surface(c.x, c.z) == h && (top == grass || top == dirt) && vox->get_block(c + UPI) == 0 && vox->get_block(c + UPI * 2) == 0 && !keep.count(c);
          }
        if (ok) farm = glm::ivec3(o.x, h, o.z);
      }
    if (farm == NOWHERE) return -1;
  }
  if (glm::distance(glm::vec3(farm), game->player.position) > 60.0f || b.clock < farm_after) return -1;
  farm_after = b.clock + 60.0; // unless a job below gets something done (then at once again)
  std::vector<glm::ivec3> ring, cut, bare;
  for (int dz = -1; dz < 2; dz++)
    for (int dx = -1; dx < 2; dx++)
      if (dx || dz) ring.push_back(farm + glm::ivec3(dx, 0, dz));
  for (auto& c : ring) {
    int top = vox->get_block(c), on = vox->get_block(c + UPI);
    if (on == ripe) cut.push_back(c + UPI);
    else if (on == 0 && (top == grass || top == dirt || top == land)) bare.push_back(c);
  }
  if (!cut.empty()) {
    _say("farm", "cut the ripe wheat (" + std::to_string(cut.size()) + ")");
    if (!_walk_to(mid(farm), 0.3f, 30.0)) return 0;
    int got = 0;
    for (auto& c : cut) { // the crosshair on the stalks' middle (their top is lower than a block's)
      _look(glm::vec3(c) + glm::vec3(0.5f, 0.4f, 0.5f), 1.0); // (a creature near cuts the turn short; the crosshair decides)
      if (b.look().cell != c) continue;
      b.mining = true;
      for (int t = 0; t < 60 && vox->get_block(c) == ripe; t++) _wait();
      b.mining = false;
      got += vox->get_block(c) != ripe;
    }
    _wait_s(0.6); // wheat and seeds fly in
    if (got) farm_after = 0;
    return got > 0;
  }
  if (b.count("wheat") >= 3) {
    why = "bread from the field for the journey: ";
    int r = _gain("bread", b.count("bread") + 1);
    why.clear();
    if (r == 1) farm_after = 0;
    if (r >= 0) return r;
  }
  if (bare.empty() || b.count("seeds") == 0) return -1;
  std::string hoe = b.count("stone_hoe") ? "stone_hoe" : "wood_hoe";
  if (b.count(hoe) == 0) {
    why = "a hoe for a wheat field: ";
    int r = _gain(hoe, 1);
    why.clear();
    if (r == 1) farm_after = 0;
    return r;
  }
  _say("farm", "turn and sow the wheat field (" + std::to_string(bare.size()) + " to sow)");
  if (!_walk_to(mid(farm), 0.3f, 30.0)) return 0;
  for (auto& c : bare) {
    if (vox->get_block(c) != land) {
      _to_hand(hoe);
      _look(glm::vec3(c) + glm::vec3(0.5f, 0.98f, 0.5f), 1.0);
      b.use_press();
      if (!_wait()) return 0;
    }
    if (vox->get_block(c) == land && _place(c + UPI, "seeds")) keep.insert(c), farm_after = 0;
  }
  return farm_after == 0;
}

// A tunnel cell behind it shut (up to three high): what lives in a realm's dark cannot follow it in.
static void seal(Bot& bot, glm::ivec3 c) {
  std::string m = bot.box->count("slag") > 0 ? "slag" : bot._material();
  for (int y = 0; y < 3; y++)
    if (!m.empty() && bot.vox->get_block(c + UPI * y) == 0 && !bot.box->_inside(c + UPI * y)) bot._place(c + UPI * y, m);
}

// A tunnel to the nearest block of a kind within 20 m (stairs down or up, never into lava or water, the floor
// bridged), the block mined and any ore beside the way; with none in range, 16 m on along its heading.
bool Bot::_seek(const std::string& name) {
  Sandbox& b = *box;
  int id = vox->ids.at(name);
  glm::ivec3 f = b.feet(), best = NOWHERE;
  float cost = INF;
  for (int dy = -30; dy <= 12; dy++)
    for (int dz = -20; dz <= 20; dz++)
      for (int dx = -20; dx <= 20; dx++) {
        glm::ivec3 c = f + glm::ivec3(dx, dy, dz);
        float k = (float)(abs(dx) + abs(dz)) + abs(dy) * 1.5f;
        if (c.y > 0 && k < cost && vox->get_block(c) == id && !no_go.count(c)) cost = k, best = c;
      }
  bool roam = best == NOWHERE;
  if (roam) best = f + heading * 16 + (b.realm.here.empty() && f.y > 16 ? DOWNI * 6 : glm::ivec3(0));
  auto bad = [&](glm::ivec3 c) { int i = vox->get_block(c); return i == vox->ids.at("water") || (i > 0 && vox->defs[i].value("harms", 0.0) > 0); };
  auto give_up = [&](glm::ivec3 step) {
    bool cut = b.mobs.threat(game->player.position, 3.0f, true) || _evening(); // cut short, not unreachable
    if (cut) return false;
    if (step != NOWHERE) no_go.insert(step); // that step is barred: another way next time
    else if (roam) heading = glm::ivec3(heading.z, 0, -heading.x);
    else no_go.insert(best);
    return false;
  };
  for (int k = 0; k < 64; k++) {
    if (!roam && vox->get_block(best) != id) return true; // mined on the way
    if (!roam && _face(best).x < INF) break;
    glm::ivec3 c = b.feet(), d = best - c;
    if (roam && abs(d.x) + abs(d.z) <= 1) return true;
    int up = d.y > 1 ? 1 : d.y < 0 ? -1 : 0;
    glm::ivec3 along(signi(d.x), 0, 0), across(0, 0, signi(d.z)), dir(0);
    if (abs(d.z) > abs(d.x)) std::swap(along, across);
    for (glm::ivec3 o : {along, across, heading, glm::ivec3(heading.z, 0, -heading.x), glm::ivec3(-heading.z, 0, heading.x)}) // straight there first; stairs to the side when right over or under it
      if (o != glm::ivec3(0) && !no_go.count(c + o + UPI * up)) {
        dir = o;
        break;
      }
    if (dir == glm::ivec3(0)) return give_up(NOWHERE);
    glm::ivec3 next = c + dir + UPI * up;
    std::vector<glm::ivec3> cut = up > 0 ? std::vector{next, next + UPI, c + UPI * 2} : up < 0 ? std::vector{next, next + UPI, next + UPI * 2} : std::vector{next, next + UPI};
    for (auto& x : cut)
      if (bad(x) || keep.count(x)) return _dbg("seek: bad or kept " + std::to_string(x.x) + "," + std::to_string(x.y) + "," + std::to_string(x.z)), give_up(next);
    if (bad(next + DOWNI)) return _dbg("seek: bad floor"), give_up(next);
    for (auto& x : cut)
      if (!_mine(x) && vox->solid(x)) return _dbg("seek: cannot mine " + std::to_string(x.x) + "," + std::to_string(x.y) + "," + std::to_string(x.z) + " id " + std::to_string(vox->get_block(x))), give_up(next);
    if (!vox->solid(next + DOWNI) && (bad(next + DOWNI * 2) || !_place(next + DOWNI, _material()))) return _dbg("seek: no bridge"), give_up(next); // a gap: bridged
    if (trail_in != b.realm.here) trail.clear(), trail_in = b.realm.here; // a trail is in one realm
    if (trail.empty() || trail.back() != c) trail.push_back(c);
    if (!_walk_to(mid(next), 0.25f, 6.0)) return _dbg("seek: walk failed"), give_up(next);
    if (trail.size() >= 2 && (!b.realm.here.empty() || trail.size() % 3 == 0)) seal(*this, trail[trail.size() - 2]); // in a realm every step
    _ores();
  }
  if (roam) return true;
  bool ok = _mine(best, false);
  _ores();
  _wait_s(0.4); // what it gave flies in
  return ok || give_up(NOWHERE);
}

// Back along its tunnel (the trail, newest first) to where it went in.
bool Bot::_back_up() {
  std::vector<glm::ivec3> been;
  while (!trail.empty()) {
    glm::ivec3 c = trail.back();
    if (!_walk_to(mid(c), 0.35f, 10.0)) {
      if (box->mobs.threat(game->player.position, 3.0f, true) || _evening()) return false; // a fight or the night first; the trail stays
      trail.clear(); // that way is lost: the usual walking (it digs) from here
      return false;
    }
    trail.pop_back();
    been.push_back(c);
    if (!box->realm.here.empty() && been.size() >= 3) seal(*this, been[been.size() - 3]); // shut behind it in a realm
  }
  return true;
}

// The realm's gateway at home: a spot chosen, its frame blocks made and built, the key used on it, through the veil.
int Bot::_gateway(const std::string& realm) {
  Sandbox& b = *box;
  const json& r = b.realm.realms()[realm];
  const json& gate = r["gate"];
  std::string frame = gate["frame"], key = gate["key"], called = r.value("called", realm);
  int fid = vox->ids.at(frame), vid = vox->ids.at(gate["veil"].get<std::string>());
  bool arch = gate["shape"] == "arch";
  std::string what = arch ? "the arch" : "the plate";
  if (!gates.count(realm)) { // a level clear spot near: an arch's three posts and the ground before it, or the plate's 3 x 3
    glm::ivec3 f = b.feet();
    auto clear = [&](glm::ivec3 col, int h, int high) {
      int top = vox->get_block({col.x, h, col.z});
      if (vox->surface(col.x, col.z) != h || top == vox->ids.at("water") || top == vox->ids.at("leaves") || top == vox->ids.at("needles") || top == vox->ids.at("log")) return false;
      for (int y = 1; y <= high; y++)
        if (vox->get_block({col.x, h + y, col.z}) != 0 || keep.count({col.x, h + y, col.z})) return false;
      return !keep.count({col.x, h, col.z});
    };
    for (int dist = 3; dist <= 12 && !gates.count(realm); dist++)
      for (int k = 0; k < 16 && !gates.count(realm); k++) {
        float an = (float)(k * TAU / 16.0);
        glm::ivec3 o = f + glm::ivec3(roundi(cosf(an) * dist), 0, roundi(sinf(an) * dist));
        int h = vox->surface(o.x, o.z);
        if (h < 1 || abs(h + 1 - f.y) > 3) continue;
        for (glm::ivec3 a : {glm::ivec3(1, 0, 0), glm::ivec3(0, 0, 1)}) {
          glm::ivec3 fw(a.z, 0, a.x);
          bool ok = true;
          if (arch)
            for (auto& [col, high] : std::vector<std::pair<glm::ivec3, int>>{{o - a, 4}, {o, 4}, {o + a, 4}, {o - fw, 5}, {o - fw - a, 5}, {o - fw + a, 5}, {o - fw * 2, 3}, {o + fw, 2}}) ok = ok && clear(col, h, high);
          else
            for (int z = -1; z < 2; z++)
              for (int x = -1; x < 2; x++) ok = ok && clear(o + glm::ivec3(x, 0, z), h, 4);
          if (ok) {
            gates[realm] = {glm::ivec3(o.x, h + (arch ? 1 : 2), o.z), a};
            break;
          }
        }
      }
    if (!gates.count(realm)) {
      _say("wander", "walk on to find level ground for " + what);
      return _walk_to(game->player.position + glm::vec3(heading) * 8.0f, 1.0f, 8.0) ? 1 : 0;
    }
  }
  auto [o, a] = gates[realm];
  glm::ivec3 fw(a.z, 0, a.x);
  std::vector<glm::ivec3> cells = frame_cells(gate, o, a), missing;
  for (auto& c : cells)
    if (vox->get_block(c) != fid) missing.push_back(c);
  if (vox->get_block(o) == vid) { // lit: through it
    _say("travel", "step through the veil into " + called);
    if (!(b.life.pile && vox->realm_at(b.life.pile->at.x) == realm)) trail.clear(); // kept when it leads to its dropped things
    _walk_to(arch ? mid(o - fw * 2) : mid(o + fw), 0.4f, 20.0);
    for (int i = 0; i < 40 && b.realm.here.empty(); i++) _walk_to(mid(o), 0.15f, 0.15); // in short steps: none goes on after the veil has taken it
    return _wait_s(0.5) ? 1 : 0;
  }
  if (missing.empty()) { // whole: the key on it
    if (b.count(key) == 0) {
      why = "the " + Sandbox::nice(key) + " to light " + what + ": ";
      int got = _gain(key, 1);
      why.clear();
      return std::max(got, 0);
    }
    _say("light gateway", "use the " + Sandbox::nice(key) + " on " + what + " to wake it");
    _walk_to(arch ? mid(o - fw * 2) : mid(o + fw), 0.4f, 20.0);
    _to_hand(key);
    glm::ivec3 aim_at = arch ? o - a + UPI : o + DOWNI - fw;
    _look(_face(aim_at).x < INF ? _face(aim_at) : glm::vec3(aim_at) + glm::vec3(0.5f), 1.0);
    b.use_press();
    return _wait_s(0.5) ? 1 : 0;
  }
  if (b.count(frame) < (int)missing.size()) {
    why = std::to_string(missing.size()) + " " + Sandbox::nice(frame) + " for " + what + " to " + called + ": ";
    int got = _gain(frame, (int)missing.size());
    why.clear();
    return std::max(got, 0);
  }
  _say("build gateway", "build " + what + " of " + Sandbox::nice(frame) + " (" + std::to_string(cells.size() - missing.size()) + " of " + std::to_string(cells.size()) + " laid)");
  int up = 0; // blocks of pillar under it
  auto down = [&] { // off the pillar it stood on, back to the ground
    for (; up > 0 && _mine(b.feet() + DOWNI, false); up--) _wait_s(0.4);
    up = 0;
  };
  if (!arch && !_walk_to(mid(o + DOWNI), 0.12f, 20.0)) return 0;
  for (auto& c : missing) {
    if (!arch && c == o + DOWNI) { // the plate's middle, from on top of the ring beside it
      _walk_to(mid(o + fw), 0.3f, 4.0);
      _wait_s(0.3);
    }
    if (arch) { // right in front of the cell, a pillar up until its support's top is below the eyes
      glm::ivec3 st = glm::ivec3(c.x, o.y, c.z) - fw;
      if (flat(mid(st), game->player.position) > 0.3f) down(), _walk_to(mid(st), 0.15f, 10.0);
      while (b.feet().y < c.y - 1 && up < 3 && _pillar()) up++;
    }
    _place(c, frame);
    if (vox->get_block(c) == fid) keep.insert(c);
  }
  if (arch) down();
  return 1;
}

// Home from a realm: back along its tunnel, then through the realm's way home beside the middle.
bool Bot::_go_home() {
  Sandbox& b = *box;
  std::string here = b.realm.here;
  if (!trail.empty() && trail_in == here) {
    _say("climb", "back along its tunnel to where it came in");
    return _back_up();
  }
  glm::ivec3 g = b.realm.middle(here) + glm::ivec3(0, 0, -3);
  if (vox->get_block(g) != vox->ids.at(b.realm.realms()[here]["gate"]["veil"].get<std::string>())) {
    _say("look round", "no way home here yet");
    return _wait_s(1.0);
  }
  _say("go home", "walk through the way home beside the middle");
  _walk_to(mid(g) + glm::vec3(0, 0, 2), 0.4f, 30.0);
  for (int i = 0; i < 40 && b.realm.here == here; i++) _walk_to(mid(g), 0.15f, 0.15); // in short steps: none goes on after the veil has taken it
  return _wait_s(0.5);
}

// The ashwing: a rung bell stone brings it down to rest beside the bell for a while (no breath or dives then; a
// bell then hums 20 s). The bot hits it while it rests, and as the rest runs out it is already on the move to the next
// quiet bell (a moving target: the breath and dives aimed where it stood miss) to call it down again; hurt, it eats
// while the ashwing rests and keeps it resting with the bells instead of hitting it until it has healed. Leaving its
// circle would end the fight (it is gone past 56 m and comes back whole), so it never runs.
bool Bot::_dragon_fight(MobP c) {
  Sandbox& b = *box;
  glm::ivec3 m = b.realm.middle(b.realm.here);
  std::vector<glm::ivec3> bells;
  int bell_id = vox->ids.at("bell_stone");
  for (int dy = -8; dy <= 8; dy++)
    for (int dz = -14; dz <= 14; dz++)
      for (int dx = -14; dx <= 14; dx++)
        if (vox->get_block(m + glm::ivec3(dx, dy, dz)) == bell_id) bells.push_back(m + glm::ivec3(dx, dy, dz));
  if (bells.empty()) return false;
  std::string weapon = _best("dmg");
  double until = b.clock + 40.0;
  int e = epoch;
  while (c->mode != "dead" && b.clock < until && e == epoch) {
    glm::vec3 me = game->player.position;
    std::string hp = " (health " + std::to_string(b.life.hp) + ", the ashwing " + std::to_string((int)c->hp) + ")";
    b.mining = false;
    bool resting = c->land_t > 1.2, low = b.life.hp <= 10;
    if (c->land_t > 2.5 && b.life.hp < 18 && b.life.hunger < 18.0f && _food() != "") { // healing needs a full stomach
      _say("fight", "eat while the ashwing rests, to heal" + hp);
      _eat(_food());
      continue;
    }
    if (resting && !low) { // in close with the weapon
      _say("fight", "the ashwing rests by the bell: hit it with the " + Sandbox::nice(weapon) + hp);
      if (flat(c->p, me) > 2.4f || fabsf(c->p.y - me.y) > 2.0f) {
        _walk_to(c->p, 2.2f, 0.5);
        if (!_wait()) break;
        continue;
      }
      game->want = glm::vec3(0);
      if (weapon != "") _to_hand(weapon);
      _look(c->p + glm::vec3(0, 1.2f, 0), 0.25);
      b.mining = true;
      if (!_wait()) break;
      continue;
    }
    auto hum = [&](glm::ivec3 x) { return b.realm.bells.count(x) ? b.realm.bells[x] : 0.0; };
    glm::ivec3 bell = bells[0]; // the nearest quiet bell (else the one quiet soonest)
    for (auto& x : bells)
      if (std::make_pair(hum(x) > 0 ? hum(x) : 0.0, flat(mid(x), me)) < std::make_pair(hum(bell) > 0 ? hum(bell) : 0.0, flat(mid(bell), me))) bell = x;
    _say("fight", std::string(low ? "hurt: keep the ashwing resting with the bells while it heals; " : "") + "ring the bell stone " +
                      std::to_string((int)flat(mid(bell), me)) + " m away to call the ashwing down" + hp);
    if (flat(mid(bell), me) > 2.8f || hum(bell) > 0) { // on the move
      glm::vec3 to = flat(mid(bell), me) > 2.8f ? mid(bell) : me + glm::vec3(me.z - c->p.z, 0, c->p.x - me.x) * (4.0f / std::max(1.0f, flat(c->p, me))); // there, or sideways
      _walk_to(to, 1.0f, 1.0);
      if (!_wait()) break;
      continue;
    }
    _look(glm::vec3(bell) + glm::vec3(0.5f), 0.6);
    b.use_press();
    if (!_wait_s(0.3)) break;
  }
  b.mining = false;
  if (c->mode == "dead") _wait_s(0.6); // its drops fly in
  return c->mode == "dead";
}
