// game/sandbox_world.gd: the world rules that act after an edit (falling sand and gravel, leaf decay, growth, flowing
// water, the pail), chests, and saving: one JSON file per record, md5(prompt lower-cased and stripped).json, in
// SAVE_DIR (user:// is Godot's app_userdata folder in a real play, beside the scratch library in an automated run),
// written every 60 s of play and when the sandbox goes away. The same file opens in Godot and in Ore.
#include "charbuild.h"
#include "economy.h"
#include "pack.h"
#include <windows.h>
#include <bcrypt.h>
#include "sandbox.h"
#include "units/autosave.h"
#include "game.h"
#include "clock.h"
#include "map.h"
#include "library.h"
#include <filesystem>

static const glm::ivec3 UP{0, 1, 0}, DOWN{0, -1, 0};
static const glm::ivec3 SIDES[4] = {{1, 0, 0}, {-1, 0, 0}, {0, 0, 1}, {0, 0, -1}};
static bool has(const nlohmann::json& d, const char* k) { return d.is_object() && d.contains(k); }

void SandboxWorld::init(Sandbox* b) {
  box = b;
  vox = &b->vox;
  rng = GodotRng((uint64_t)(int64_t)(b->game->rec["sandbox"].value("seed", 1.0) + 29));
  for (size_t id = 0; id < vox->defs.size(); id++)
    if (vox->_level[id] >= 1 && vox->_level[id] <= 3) _rill[vox->_level[id]] = (int)id;
}

// Called after the player (or the auto-player) changed a block: what may follow from it.
void SandboxWorld::changed(glm::ivec3 cell, int was, int now) {
  _falls.push_back(cell + UP);
  if (now > 0 && vox->defs[now].value("falls", 0.0) != 0) _falls.push_back(cell);
  wake(cell);
  const auto& ids = vox->ids;
  if (was == ids.at("log"))
    for (int dy = -2; dy <= 5; dy++)
      for (int dz = -4; dz <= 4; dz++)
        for (int dx = -4; dx <= 4; dx++) {
          glm::ivec3 c = cell + glm::ivec3(dx, dy, dz);
          int id = vox->get_block(c);
          if (id == ids.at("leaves") || id == ids.at("needles")) _decay.push_back(c);
        }
  growing.erase(cell);
  if (now > 0 && has(vox->defs[now], "grows")) growing.insert(cell);
  if ((was == ids.at("chest") || was == ids.at("furnace")) && chests.count(cell)) { // a broken chest or furnace gives back what it held
    for (Slot& s : chests[cell])
      if (!s.empty()) box->put(s);
    chests.erase(cell);
  }
}

void SandboxWorld::tick(float delta_f) {
  double delta = fabsf(delta_f - 1.0f / 60) < 1e-7f ? 1.0 / 60 : delta_f; // Godot's physics step is the double 1/60
  _fall_t += delta;
  if (_fall_t >= FALL_EVERY && !_falls.empty()) _fall_t = 0, _fall_step();
  _decay_t += delta;
  if (_decay_t >= 0.25 && !_decay.empty()) _decay_t = 0, _decay_one();
  _flow_t += delta;
  if (_flow_t >= FLOW_EVERY && !flow.empty()) _flow_t = 0, _flow_step();
  _grow_t += delta;
  if (_grow_t >= 1.0) _grow_t = 0, _grow();
  const float interval = AutoSave::interval(box->game->rec, 60);
  if (interval > 0 && (_save_t += delta) >= interval) _save_t = 0, save();
}

void SandboxWorld::_fall_step() {
  std::vector<glm::ivec3> now = _falls;
  _falls.clear();
  for (glm::ivec3 c : now) {
    int id = vox->get_block(c);
    glm::ivec3 below = c + DOWN;
    if (id <= 0 || vox->defs[id].value("falls", 0.0) == 0 || vox->get_block(below) != 0 || box->_inside(below)) continue;
    vox->set_block(c, 0);
    vox->set_block(below, id);
    _falls.push_back(below);
    _falls.push_back(c + UP);
  }
}

int SandboxWorld::_lv(glm::ivec3 c) const {
  int id = vox->get_block(c);
  return id > 0 ? vox->_level[id] : 0;
}

// A cell next to a change (or a change itself) is looked at again by the water, when water is near it.
void SandboxWorld::wake(glm::ivec3 cell) {
  std::vector<glm::ivec3> cs{cell, cell + UP, cell + DOWN};
  for (auto d : SIDES) cs.push_back(cell + d);
  for (auto d : SIDES) cs.push_back(cell + UP + d);
  for (glm::ivec3 c : cs) {
    bool side = false;
    for (auto d : SIDES) side = side || _lv(c + d) > 0;
    if ((int)flow.size() < FLOW_CAP && (_lv(c) > 0 || _lv(c + UP) > 0 || side)) flow.insert(c);
  }
}

// The strength water at an open cell would have now: the cell above's (falls keep it, a spring's is 3), or one less
// than a side neighbour that rests on something solid or on a spring (a falling column does not spread).
int SandboxWorld::_fed(glm::ivec3 c) const {
  int best = std::min(_lv(c + UP), 3);
  for (auto d : SIDES) {
    int n = _lv(c + d), under = vox->get_block(c + d + DOWN);
    if (n - 1 > best && under > 0 && (vox->_solid[under] == 1 || vox->_level[under] == 4)) best = n - 1;
  }
  return best;
}

void SandboxWorld::_flow_step() {
  int done = 0;
  for (glm::ivec3 c : flow.keys()) {
    if (done >= FLOW_CELLS) return;
    flow.erase(c);
    done++;
    int id = vox->get_block(c);
    if (id < 0 || (id > 0 && vox->_level[id] == 0) || (id > 0 && vox->_level[id] == 4)) {
      if (id > 0 && vox->_level[id] == 4) { // a spring: its neighbours may fill
        if ((int)flow.size() < FLOW_CAP) flow.insert(c + DOWN);
        for (auto d : SIDES)
          if ((int)flow.size() < FLOW_CAP) flow.insert(c + d);
      }
      continue;
    }
    int want = _fed(c);
    if (want == vox->_level[id]) continue;
    vox->set_block(c, _rill[want]);
    std::vector<glm::ivec3> ns{c + DOWN};
    for (auto d : SIDES) ns.push_back(c + d);
    for (auto d : SIDES) ns.push_back(c + UP + d);
    for (glm::ivec3 n : ns)
      if ((int)flow.size() < FLOW_CAP) flow.insert(n);
  }
}

// The pail: an empty one scoops the spring (or sea water) under the crosshair, a full one pours a spring onto the face
// looked at (into air or a rill). False when there is nothing to do.
bool SandboxWorld::pail(bool empty) {
  Voxel::Hit hit = vox->ray(box->eye(), box->aim(), Sandbox::REACH, empty);
  if (hit.id < 0) return false;
  glm::ivec3 cell = empty ? hit.cell : hit.cell + hit.normal;
  int here = vox->get_block(cell), spring = vox->ids.at("spring"), water = vox->ids.at("water");
  if ((empty && here != spring && here != water) || (!empty && !(here == 0 || (here > 0 && vox->_level[here] >= 1 && vox->_level[here] <= 3)))) {
    box->game->sfx("ui_denied");
    return false;
  }
  if (here != water) { // the sea stays as it is
    vox->set_block(cell, empty ? 0 : spring);
    changed(cell, here, empty ? 0 : spring);
  }
  box->inv[box->sel] = {empty ? "pail_water" : "pail", 1};
  box->_ui_dirty = true;
  box->game->sfx("footstep_grass");
  return true;
}

// One queued leaf that has no log within 4 blocks goes (cells that are no longer leaves, or still held by a log, are
// dropped from the queue on the way; breaking the next log queues them again).
void SandboxWorld::_decay_one() {
  while (!_decay.empty()) {
    glm::ivec3 c = _decay.back();
    _decay.pop_back();
    int id = vox->get_block(c);
    if ((id == vox->ids.at("leaves") || id == vox->ids.at("needles")) && !_log_near(c)) {
      _fall_leaf(c, id);
      return;
    }
  }
}

bool SandboxWorld::_log_near(glm::ivec3 c) const {
  int log = vox->ids.at("log");
  for (int dy = -4; dy <= 4; dy++)
    for (int dz = -4; dz <= 4; dz++)
      for (int dx = -4; dx <= 4; dx++)
        if (vox->get_block(c + glm::ivec3(dx, dy, dz)) == log) return true;
  return false;
}

void SandboxWorld::_fall_leaf(glm::ivec3 c, int id) {
  vox->set_block(c, 0);
  for (auto& e : vox->defs[id].value("extra", nlohmann::json::array()))
    if (rng.randf() < e[1].get<float>()) box->drop(e[0].get<std::string>(), 1, glm::vec3(c) + glm::vec3(0.5f));
}

void SandboxWorld::_grow() {
  for (glm::ivec3 c : growing.keys()) {
    int id = vox->get_block(c);
    if (id < 0) continue; // not loaded: it waits
    if (id == 0 || !has(vox->defs[id], "grows")) {
      growing.erase(c);
      continue;
    }
    if (rng.randf() >= grow_chance) continue;
    std::string next = vox->defs[id]["grows"];
    if (next == "tree") {
      if (_tree(c)) growing.erase(c);
    } else {
      vox->set_block(c, vox->ids.at(next));
      if (!has(vox->defs[vox->ids.at(next)], "grows")) growing.erase(c);
    }
  }
}

// A broadleaf tree from a sapling: trunk 4-5, a crown of leaves where there is air; false when there is no room.
bool SandboxWorld::_tree(glm::ivec3 c) {
  int tall = rng.range(4, 5);
  for (int y = 1; y < tall + 2; y++)
    if (vox->solid(c + UP * y)) return false;
  for (int y = 0; y < tall; y++) vox->set_block(c + UP * y, vox->ids.at("log"));
  for (int y = tall - 2; y < tall + 1; y++) {
    int r = y < tall ? 2 : 1;
    for (int dz = -r; dz <= r; dz++)
      for (int dx = -r; dx <= r; dx++) {
        glm::ivec3 l = c + glm::ivec3(dx, y, dz);
        if (abs(dx) + abs(dz) <= r + 1 && vox->get_block(l) == 0) vox->set_block(l, vox->ids.at("leaves"));
      }
  }
  Chunk k{c.x >> 4, c.z >> 4};
  if (vox->trees.count(k)) vox->trees[k].push_back(c);
  return true;
}

std::vector<Slot>& SandboxWorld::chest(glm::ivec3 cell) {
  if (!chests.count(cell)) chests[cell] = std::vector<Slot>(27);
  return chests[cell];
}

// ---------- saving ----------
static std::string md5_text(const std::string& s) { // String.md5_text() of the UTF-8 text
  BCRYPT_ALG_HANDLE alg = nullptr;
  uint8_t h[16] = {};
  if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_MD5_ALGORITHM, nullptr, 0) == 0) {
    BCryptHash(alg, nullptr, 0, (PUCHAR)s.data(), (ULONG)s.size(), h, 16);
    BCryptCloseAlgorithmProvider(alg, 0);
  }
  std::string out;
  for (uint8_t b : h) out += "0123456789abcdef"[b >> 4], out += "0123456789abcdef"[b & 15];
  return out;
}

static std::string dir_of(const std::string& d) { return begins_with(d, "user://") ? user_file(d.substr(7)) : Lib::path_of(d); }

std::string SandboxWorld::path_for(const nlohmann::json& rec) {
  std::string name = rec.contains("prompt") && rec["prompt"].is_string() ? rec["prompt"].get<std::string>() : rec.value("title", "game");
  return dir_of(SAVE_DIR) + "/" + md5_text(strip_edges(to_lower(name))) + ".json";
}

glm::vec3 SandboxWorld::_v(const Json& a) { return {a[0].get<float>(), a[1].get<float>(), a[2].get<float>()}; }
glm::ivec3 SandboxWorld::_vi(const Json& a) { return {(int)a[0].get<double>(), (int)a[1].get<double>(), (int)a[2].get<double>()}; }
glm::ivec3 SandboxWorld::_vi(const std::string& key) {
  auto p = split(key, ",");
  return {std::stoi(p[0]), std::stoi(p[1]), std::stoi(p[2])};
}
std::string SandboxWorld::_key(glm::ivec3 c) { return std::to_string(c.x) + "," + std::to_string(c.y) + "," + std::to_string(c.z); }

// The saved game for this record ({} = none): read before the world is made, so the edits go into the first chunks.
Json SandboxWorld::read(const nlohmann::json& rec) {
  if (SAVE_DIR.empty()) return Json::object();
  std::string p = path_for(rec);
  if (!std::filesystem::exists(p)) return Json::object();
  Json d = json_parse(read_text(p));
  double seed = rec["sandbox"].value("seed", 1.0);
  bool ok = d.is_object() && d.contains("v") && d["v"].is_number() && d["v"].get<double>() == 1 && (int)json_get(d, "seed", -1.0).get<double>() == (int)seed;
  return ok ? d : Json::object();
}

// The edits of a save in the form voxel.gd keeps them (chunk -> {index: id}).
std::map<Chunk, Cells> SandboxWorld::edits_of(const Json& d) {
  std::map<Chunk, Cells> out;
  Json all = json_get(d, "edits", Json::object()); // kept: items() of a temporary would dangle
  for (auto& [k, flat] : all.items()) {
    auto xz = split(k, ",");
    Cells e;
    for (size_t i = 0; i + 1 < flat.size(); i += 2) e[(int)flat[i].get<double>()] = (int)flat[i + 1].get<double>();
    out[{std::stoi(xz[0]), std::stoi(xz[1])}] = e;
  }
  return out;
}

// Puts the rest of a save back once the world and the bag exist.
void SandboxWorld::restore(const Json& d) {
  Game& g = *box->game;
  Json inv = json_get(d, "inv", Json::array());
  for (int i = 0; i < std::min<int>(Sandbox::SLOTS, (int)inv.size()); i++) box->inv[i] = _slot(inv[i]);
  box->armour = _slot(json_get(d, "armour", Json::object()));
  box->day = (float)json_get(d, "day", box->day).get<double>();
  box->life.hp = (int)json_get(d, "hp", box->life.hp).get<double>();
  box->life.hunger = json_get(d, "hunger", box->life.hunger).get<double>();
  box->life.xp = std::max(0, (int)json_get(d, "xp", 0).get<double>());
  if (d.contains("home")) box->life.home = _v(d["home"]);
  if (d.contains("bed")) box->life.bed = _vi(d["bed"]);
  if (d.contains("effects")) box->life.fx.load(d["effects"]); // status effects carry on
  if (d.contains("character") && g.cb) g.cb->restore(g, d["character"]); // a character build's points, skills and class
  if (d.contains("economy") && g.econ) { // management_economy: stores, producers, debts, the wallet; then the time away
    const Json& e = d["economy"];
    Econ::restore(g, e);
    if (g.pack && e.contains("wallet") && e["wallet"].is_number()) g.pack->set_money(e["wallet"].get<double>());
    if (e.contains("wall") && e["wall"].is_number()) Econ::away(g, Clock::now() - e["wall"].get<double>());
  }
  Json chest_list = json_get(d, "chests", Json::object()), burns = json_get(d, "burn", Json::object()), edit_list = json_get(d, "edits", Json::object());
  for (auto& [k, list] : chest_list.items()) {
    std::vector<Slot> slots;
    for (auto& s : list) slots.push_back(_slot(s));
    chests[_vi(k)] = slots;
  }
  for (auto& [k, b] : burns.items())
    box->bench.burn[_vi(k)] = {std::clamp(b[0].get<float>(), 0.0f, Crafting::SMELT_TIME), std::max(0.0f, b[1].get<float>())};
  for (auto& c : json_get(d, "grow", Json::array())) growing.insert(_vi(c));
  for (auto& [k, flat] : edit_list.items()) { // flowing water carries on from where it was
    auto xz = split(k, ",");
    Chunk ck{std::stoi(xz[0]), std::stoi(xz[1])};
    for (size_t i = 0; i + 1 < flat.size(); i += 2) {
      int idx = (int)flat[i].get<double>(), id = vox->edits[ck].count(idx) ? vox->edits[ck][idx] : 0;
      if (id > 0 && vox->_level[id] > 0 && (int)flow.size() < FLOW_CAP)
        flow.insert({ck.first * Voxel::W + idx % Voxel::W, idx / Voxel::AREA, ck.second * Voxel::W + idx / Voxel::W % Voxel::W});
    }
  }
  for (auto& it : json_get(d, "seen", Json::array()))
    if (box->items.count(it.get<std::string>())) box->bench.seen.insert(it.get<std::string>());
  if (d.contains("player")) {
    g.player.position = _v(d["player"]);
    g.yaw = (float)json_get(d, "yaw", 0.0).get<double>();
    g.pitch = (float)json_get(d, "pitch", 0.0).get<double>();
  }
  box->_ui_dirty = true;
}

// A slot from a save, checked: a known item, a count within its stack, wear within its uses.
Slot SandboxWorld::_slot(const Json& s) const {
  if (!s.is_object() || !s.contains("item") || !s["item"].is_string() || !box->items.count(s["item"].get<std::string>())) return {};
  const Item& it = box->items.at(s["item"].get<std::string>());
  Slot out{s["item"].get<std::string>(), std::clamp((int)json_get(s, "n", 1).get<double>(), 1, it.stack)};
  if (it.uses > 0) out.wear = std::clamp((int)json_get(s, "wear", it.uses).get<double>(), 1, it.uses);
  return out;
}

Json SandboxWorld::state(bool capped) const {
  const Game& g = *box->game;
  glm::vec3 me = box->last_pos;
  Json inv = Json::array(), grow = Json::array(), seen = Json::array(), down = Json::array();
  for (auto& s : box->inv) inv.push_back(slot_json(s));
  for (auto& c : growing.keys()) grow.push_back({c.x, c.y, c.z});
  for (auto& s : box->bench.seen) seen.push_back(s);
  for (auto& r : box->realm.down) down.push_back(r);
  glm::vec3 ra = box->realm.return_at;
  glm::vec3 home = box->life.home;
  glm::ivec3 bed = box->life.bed;
  Json d = {{"v", 1}, {"seed", (int)g.rec["sandbox"].value("seed", 1.0)}, {"inv", inv}, {"armour", slot_json(box->armour)}, {"player", {me.x, me.y, me.z}},
            {"yaw", g.yaw}, {"pitch", g.pitch}, {"day", box->day}, {"hp", box->life.hp}, {"hunger", box->life.hunger}, {"xp", box->life.xp},
            {"return_at", ra.x < INF ? Json{ra.x, ra.y, ra.z} : Json{0, -999, 0}}, {"down", down}, {"home", {home.x, home.y, home.z}},
            {"bed", {bed.x, bed.y, bed.z}}, {"chests", Json::object()}, {"grow", grow}, {"seen", seen}};
  for (auto& [c, slots] : chests) {
    Json a = Json::array();
    for (auto& s : slots) a.push_back(slot_json(s));
    d["chests"][_key(c)] = a;
  }
  if (!box->life.fx.empty()) d["effects"] = box->life.fx.save(); // only while one is on: old saves stay as they were
  if (g.clk) d["clock"] = Json::parse(Clock::save(g).dump()); // a record's clock (clock.h; read back by Clock::setup)
  if (g.cb) d["character"] = g.cb->save(); // only with a record's character build
  if (g.econ) { // only with a record's economy (economy.h)
    d["economy"] = Json::parse(Econ::save(g).dump()), d["economy"]["wall"] = Clock::now();
    if (g.pack) d["economy"]["wallet"] = g.pack->money;
  }
  if (g.map) d["map"] = Json::parse(Map::save(g).dump());     // explored cells and the waypoint (map.h; read back by Map::setup)
  d["facing"] = Json::object(); // how each placed bed was turned (voxel.gd facing)
  for (auto& [c, f] : vox->facing) d["facing"][_key(c)] = f;
  d["burn"] = Json::object(); // each furnace's smelt so far and the smelts left of the fuel burning
  for (auto& [c, b] : box->bench.burn) d["burn"][_key(c)] = {b.t, b.left};
  std::vector<Chunk> keys;
  for (auto& [k, e] : vox->edits) keys.push_back(k);
  Chunk here{(int)floorf(me.x / 16.0f), (int)floorf(me.z / 16.0f)};
  auto d2 = [&](Chunk a) { int x = a.first - here.first, z = a.second - here.second; return x * x + z * z; };
  godot_sort(keys, [&](const Chunk& a, const Chunk& b) { return d2(a) < d2(b); });
  Json edits = Json::object();
  size_t size = 0;
  for (Chunk k : keys) {
    Json flat = Json::array();
    for (auto& [idx, id] : vox->edits.at(k)) flat.push_back(idx), flat.push_back(id);
    size += flat.size() * 6 + 16;
    if (capped && size > CAP) break; // shortcut: the farthest chunks' changes are lost past the cap (as Godot's)
    edits[std::to_string(k.first) + "," + std::to_string(k.second)] = flat;
  }
  d["edits"] = edits;
  return d;
}

bool SandboxWorld::save() const {
  if (SAVE_DIR.empty() || box->hold_save) return false; // the editor's unsaved blocks reach the save only through its confirmed Save
  std::error_code ec;
  std::filesystem::create_directories(dir_of(SAVE_DIR), ec);
  return write_atomic(path_for(box->game->rec), json_text(state()));
}
