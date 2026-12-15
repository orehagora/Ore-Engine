#include "climb_parts.h"
#include "../game.h"
#include "../pieces.h"
#include "../platformer.h"
#include "../progress.h"
#include "ps1.h"
#include <SDL3/SDL_timer.h>
#include <algorithm>
#include <climits>
#include <cmath>

Mesh godot_mesh(bool quad, uint8_t alpha);

namespace {
constexpr float R = 0.3f, H = 1.7f;

glm::vec3 v3(const nlohmann::json& j, glm::vec3 d) {
  return j.is_array() && j.size() == 3 ? glm::vec3(j[0].get<float>(), j[1].get<float>(), j[2].get<float>()) : d;
}

bool live(const Plat& pl, const std::string& is) {
  if (is == "refill_crystal") return pl.on("refills") && pl.on("dash");
  if (is == "bumper") return pl.on("bumpers");
  if (is == "wind_zone") return pl.on("wind");
  if (is == "crush_block") return pl.on("crush");
  if (is == "feather") return pl.on("feather");
  if (is == "state_switch") return pl.on("room_state");
  if (is == "dream_block") return pl.on("dream_blocks") && pl.on("dash");
  return false;
}

float deep(glm::vec3 c, glm::vec3 s, glm::vec3 feet, float h) {
  glm::vec3 lo = c - s * 0.5f, hi = c + s * 0.5f;
  return std::min({std::min(hi.x, feet.x + R) - std::max(lo.x, feet.x - R), std::min(hi.y, feet.y + h) - std::max(lo.y, feet.y),
                   std::min(hi.z, feet.z + R) - std::max(lo.z, feet.z - R)});
}

glm::vec3 mid(const Pieces::Piece& pc) { return pc.at + glm::vec3(0, pc.solid_size.y * 0.5f, 0); }

int wind_count(const Pieces::Piece& pc) {
  glm::vec3 s = v3(pc.d.value("size", nlohmann::json()), glm::vec3(4)), push = v3(pc.d.value("push", nlohmann::json()), glm::vec3(0));
  return std::clamp((int)(s.x * s.y * pc.d.value("streaks", 0.1f) * glm::length(push) * 0.25f + 0.5f), 3, 60);
}

const nlohmann::json* room_list(const Plat& pl) {
  auto rs = pl.p.find("rooms");
  return rs != pl.p.end() && rs->is_array() ? &*rs : nullptr;
}

void show(Game& g, const Pieces::Piece& pc, bool on) {
  if (pc.item >= 0 && pc.item < (int)g.level.items.size()) g.level.items[pc.item].visible = on;
}

bool touching(const Pieces::Piece& pc, glm::vec3 feet, float r) {
  return glm::length(glm::vec2(pc.p.x - feet.x, pc.p.z - feet.z)) < r + R && pc.p.y > feet.y - r && pc.p.y < feet.y + H + r;
}

}

glm::vec3 ClimbParts::wind(Game& g, Plat& pl, glm::vec3 at) {
  glm::vec3 w(0);
  if (!g.pieces || !pl.on("wind")) return w;
  for (auto& pc : g.pieces->list) {
    if (pc.is != "wind_zone") continue;
    glm::vec3 h = v3(pc.d.value("size", nlohmann::json()), glm::vec3(4)) * 0.5f, d = at + glm::vec3(0, H * 0.5f, 0) - pc.p;
    bool in = fabsf(d.x) < h.x && fabsf(d.y) < h.y && fabsf(d.z) < h.z;
    if (in) w += v3(pc.d.value("push", nlohmann::json()), glm::vec3(0));
    if (in && !pc.told) g.happened("wind", pc.id);
    pc.told = in;
  }
  return w;
}

void ClimbParts::unwind(glm::vec3& v, glm::vec3 w) {
  for (int i = 0; i < 3; i++)
    if (w[i] > 0) v[i] = v[i] > 0 ? std::max(0.0f, v[i] - w[i]) : v[i];
    else if (w[i] < 0) v[i] = v[i] < 0 ? std::min(0.0f, v[i] - w[i]) : v[i];
}

void ClimbParts::touch(Game& g, Plat& pl, float dt) {
  if (!g.pieces) return;
  Body& b = g.player;
  bool said = false, dreamt = false;
  std::string dream_id;
  for (auto& pc : g.pieces->list) {
    if (pc.kind == "dream_block") {
      if (live(pl, "dream_block") && deep(mid(pc), pc.solid_size, b.position, pl.height) > 0.02f) dreamt = true, dream_id = pc.id;
      continue;
    }
    if (pc.is == "state_block") {
      bool active = !pl.on("room_state") || Pieces::flag(g, pc.d.value("flag", "room_hot")) == pc.d.value("when", true);
      if (!pc.told) pc.told = true, pc.was = active;
      if (pl.on("room_state") && pc.was != active && !said) said = true, g.happened("room_state", pc.id);
      pc.was = active, show(g, pc, active);
      if (pc.solid >= 0) g.level.solids[pc.solid].centre.y = active ? pc.at.y + pc.solid_size.y * 0.5f : -1000.0f;
      continue;
    }
    if (pc.is != "refill_crystal" && pc.is != "bumper" && pc.is != "wind_zone" && pc.is != "feather") continue;
    if (!live(pl, pc.is)) { show(g, pc, false); continue; }
    if (pc.is == "wind_zone") { show(g, pc, false); continue; }
    pc.t -= dt;
    if (pc.is == "feather") {
      if (pc.on && pc.t <= 0) pc.on = false, show(g, pc, true);
      if (!pc.on && touching(pc, b.position, pc.d.value("r", 0.6f))) {
        pl.move = "feather", pl.move_t = pc.d.value("time", 2.0f), pl.p["feather_speed"] = pc.d.value("speed", 7.0f);
        b.on_floor = false, b.velocity.y = std::max(b.velocity.y, 3.0f), pc.on = true, pc.t = pc.d.value("wait", 3.0f);
        show(g, pc, false), g.sfx("pickup"), g.happened("feather", pc.id);
      }
    } else if (pc.is == "refill_crystal") {
      if (pc.on && pc.t <= 0) pc.on = false, show(g, pc, true);
      if (!pc.on && pl.air_dashes > 0 && touching(pc, b.position, pc.d.value("r", 0.5f))) {
        pl.air_dashes = 0, pc.on = true, pc.t = pc.d.value("wait", 2.5f);
        show(g, pc, false), g.sfx("pickup"), g.happened("refill", pc.id);
      }
    } else if (pc.t <= 0 && touching(pc, b.position, pc.d.value("r", 0.5f))) {
      glm::vec3 d = b.position + glm::vec3(0, H * 0.5f, 0) - pc.p;
      d = glm::length(d) > 0.01f ? glm::normalize(d) : glm::vec3(0, 1, 0);
      b.velocity = d * pc.d.value("launch", 12.0f), b.on_floor = false, pc.t = 0.25f;
      if (pl.move == "dash") pl.move = "";
      if (pl.on("dash")) pl.air_dashes = 0;
      g.sfx("jump"), g.happened("bumper", pc.id);
    }
  }
  if (pl.move == "dash" && dreamt) pl.move = "dream", g.sfx("dash"), g.happened("dream", dream_id);
  else if (pl.move == "dream" && glm::dot(b.velocity, pl.dash_dir) < pl.num("dash_speed") * 0.9f) die(g, pl, "dream block wall");
  else if (pl.move == "dream" && !dreamt) pl.move = "", pl.air_dashes = 0, g.happened("dream_out", "");
  else if (dreamt && pl.move != "dream") die(g, pl, "dream block");
}

bool ClimbParts::needs_plat(const std::string& kind) {
  return kind == "refill_crystal" || kind == "bumper" || kind == "feather" || kind == "dream_block" || kind == "wind_zone" || kind == "crush_block";
}

void ClimbParts::before_move(Game& g, Plat& pl) {
  if (!g.pieces) return;
  bool open = !live(pl, "dream_block") || pl.move == "dash" || pl.move == "dream";
  const glm::vec3 me = g.player.position;
  std::string hit;
  for (auto& pc : g.pieces->list)
    if (pc.kind == "dream_block" && pc.solid >= 0) {
      g.level.solids[pc.solid].centre.y = open ? -1000.0f : mid(pc).y;
      if (!open && deep(mid(pc), pc.solid_size, me, pl.height) > 0.02f) hit = pc.name;
    } else if (pc.kind == "crush_block" && pl.on("crush") && pc.solid >= 0 && pc.goal == 1 && glm::length(pc.to) > 0.01f && deep(mid(pc), pc.solid_size, me, pl.height) > 0.01f) {
      const glm::vec3 ahead = me + glm::normalize(pc.to) * 0.15f;
      for (size_t i = 0; i < g.level.solids.size() && hit.empty(); i++)
        if ((int)i != pc.solid && g.level.solids[i].centre.y > -100 && deep(g.level.solids[i].centre, g.level.solids[i].size, ahead, pl.height) > 0.01f) hit = pc.name;
    }
  if (!hit.empty()) die(g, pl, hit);
}

void ClimbParts::die(Game& g, Plat& pl, const std::string& why) {
  if (pl.dead_t > 0) return;
  pl.deaths++, pl.move = "", g.player.velocity = glm::vec3(0);
  g.sfx("hurt"), g.happened("died", why);
  if (pl.on("room_respawn") && pl.room >= 0) return void(pl.dead_t = std::max(1.0f / 60, pl.num("respawn_wait")));
  if (g.prog) return Progress::died(g, "the " + why);
  g.player.position = v3(g.rec.value("start", nlohmann::json()), glm::vec3(0));
  Progress::bot_again(g);
}

void ClimbParts::respawn(Game& g, Plat& pl) {
  const nlohmann::json* rs = room_list(pl);
  Body& b = g.player;
  std::string id;
  if (rs && pl.room >= 0 && pl.room < (int)rs->size()) b.position = v3((*rs)[pl.room].value("entry", nlohmann::json()), b.position), id = (*rs)[pl.room].value("id", "");
  b.velocity = glm::vec3(0), b.on_floor = false;
  pl.move = "", pl.air_dashes = 0, pl.grip = pl.num("grip_max"), pl.leg = pl.stage = pl.bot_jump = 0, pl.last_end = glm::vec3(1e30f), pl.dead_t = 0;
  if (g.pieces && pl.snap.is_object()) {
    Pieces::undump(g, pl.snap);
    for (auto& pc : g.pieces->list)
      if (pc.is == "refill_crystal" || pc.is == "feather") show(g, pc, !pc.on && live(pl, pc.is));
  }
  g.flags = pl.snap_flags;
  Progress::bot_again(g);
  g.happened("room_respawn", id);
}

void ClimbParts::rooms(Game& g, Plat& pl) {
  const nlohmann::json* rs = room_list(pl);
  if (!rs || !pl.on("room_respawn") || pl.dead_t > 0) return;
  glm::vec3 c = g.player.position + glm::vec3(0, 0.85f, 0);
  int r = -1;
  for (int i = 0; i < (int)rs->size() && r < 0; i++) {
    const nlohmann::json& bx = (*rs)[i]["box"];
    if (c.x >= bx[0].get<float>() && c.x <= bx[2].get<float>() && c.y >= bx[1].get<float>() && c.y <= bx[3].get<float>()) r = i;
  }
  if (r >= 0 && r != pl.room) {
    pl.room = r, pl.leg = pl.stage = 0, pl.air_dashes = 0, pl.grip = pl.num("grip_max");
    pl.snap = g.pieces ? Pieces::dump(g) : nlohmann::json(), pl.snap_flags = g.flags;
    g.happened("room_enter", (*rs)[r].value("id", std::to_string(r)));
  } else if (r < 0 && pl.room >= 0 && g.player.position.y < (*rs)[pl.room]["box"][1].get<float>() - 1.0f) die(g, pl, "fall");
}

bool ClimbParts::route(Game& g, Plat& pl, Plat::In& in, bool& jump) {
  const nlohmann::json* rs = room_list(pl);
  if (!rs || !pl.on("room_respawn") || pl.room < 0 || pl.room >= (int)rs->size()) return false;
  const nlohmann::json& rm = (*rs)[pl.room];
  auto it = rm.find("route");
  if (it == rm.end() || !it->is_array() || it->empty()) return false;
  const nlohmann::json& legs = *it;
  const std::string id = rm.value("id", std::to_string(pl.room));
  in = Plat::In();
  if (pl.dead_t > 0) return pl.doing = "died: back to the start of room " + id, true;
  const Body& b = g.player;
  glm::vec3 me = b.position;
  const int n = (int)legs.size();
  pl.leg = std::clamp(pl.leg, 0, n - 1);
  for (glm::vec3 d; pl.leg < n - 1; pl.leg++, pl.stage = 0) {
    d = v3(legs[pl.leg].value("to", nlohmann::json()), me) - me;
    if (glm::length(glm::vec2(d.x, d.z)) >= legs[pl.leg].value("near", 0.6f) || d.y < -0.8f || d.y > 1.2f) break;
  }
  const nlohmann::json& L = legs[pl.leg];
  const std::string verb = L.value("do", "walk");
  glm::vec3 to = v3(L.value("to", nlohmann::json()), me), d = to - me, flat(d.x, 0, d.z);
  const bool floor = b.on_floor, hop = L.value("jump", true);
  in.dir = glm::length(flat) > 0.15f ? glm::normalize(flat) : glm::vec3(0);
  if (pl.stage == 1 && !floor && verb != "dash") pl.stage = 2;
  if (pl.stage == 2 && floor && pl.move != "dash" && pl.move != "dream" && pl.bot_jump == 0) pl.stage = 3;
  if (verb == "walk" || pl.stage == 3) jump = floor && d.y > 0.6f;
  else if (verb == "jump") jump = floor && pl.bot_jump == 0 && pl.stage == 0, pl.stage = jump ? 1 : pl.stage;
  else if (verb == "climb") in.grab = true, in.up = me.y < to.y - 0.05f ? 1.0f : 0.0f;
  else if (verb == "dash") {
    const bool ready = pl.air_dashes < pl.num("air_dashes") && pl.dash_wait <= 0 && !pl.was_dash && pl.move != "dash" && pl.move != "dream";
    if (pl.stage == 0 && (!hop || (floor && pl.bot_jump == 0))) jump = hop, pl.stage = 1;
    else if (pl.stage == 1 && ready && (!hop || (!floor && b.velocity.y < L.value("at_vy", 1.0f)))) {
      glm::vec2 aim = L.contains("dir") && L["dir"].is_array() && L["dir"].size() == 2 ? glm::vec2(L["dir"][0].get<float>(), L["dir"][1].get<float>()) : glm::vec2(d.x, d.y);
      in.dir = fabsf(aim.x) > 0.1f ? glm::vec3(aim.x > 0 ? 1.0f : -1.0f, 0, 0) : glm::vec3(0);
      in.up = aim.y > 0.1f ? 1.0f : aim.y < -0.1f ? -1.0f : 0.0f;
      in.dash = true, pl.stage = 2;
    }
  }
  char t[160];
  snprintf(t, sizeof t, "room %s, step %d of %d: %s to (%.0f, %.0f)%s%s", id.c_str(), pl.leg + 1, n, verb.c_str(), to.x, to.y,
           L.contains("say") ? ", " : "", L.value("say", "").c_str());
  pl.doing = t;
  return true;
}

nlohmann::json ClimbParts::chapter(nlohmann::json rec) {
  using nlohmann::json;
  auto ch = rec.find("chapter");
  if (ch == rec.end() || !ch->is_object() || !(*ch)["rooms"].is_array() || (*ch)["rooms"].empty()) return rec;
  if (!rec["items"].is_array()) rec["items"] = json::array();
  for (auto& it : rec["items"])
    if (it.is_object() && (it.value("from", "") == "side" || it.value("from", "") == "chapter")) return rec;
  const json c = *ch;
  const json size = c.value("room_size", json{32, 24});
  const int W = size[0], H = size[1];
  const float depth = c.value("depth", 2.0f), plane = rec["side"].is_object() ? rec["side"].value("plane", 0.0f) : 0.0f;
  int x0 = INT_MAX, y0 = INT_MAX, x1 = INT_MIN, y1 = INT_MIN;
  for (auto& r : c["rooms"]) {
    int ax = r["at"][0], ay = r["at"][1];
    x0 = std::min(x0, ax), y0 = std::min(y0, ay), x1 = std::max(x1, ax + W), y1 = std::max(y1, ay + H);
  }
  std::vector<std::string> canvas(y1 - y0, std::string(x1 - x0, ' '));
  json key = {{"o", {{"kind", "refill_crystal"}}}, {"B", {{"kind", "bumper"}}}, {"F", {{"kind", "feather"}}}, {"J", {{"kind", "spring"}}}, {"k", {{"kind", "key"}}}};
  for (auto& [k, v] : c.value("key", json::object()).items()) key[k] = v;
  json rooms = json::array(), boxes = json::array();
  auto cell = [&](const json& r, float col, float row) { return json{r["at"][0].get<float>() + col + 0.5f, r["at"][1].get<float>() + H - 1 - row, plane}; };
  auto at2 = [&](const json& r, const json& a) { return a.is_array() && a.size() == 2 ? cell(r, a[0].get<float>(), a[1].get<float>()) : json(); };
  const json& all = c["rooms"];
  for (size_t i = 0; i < all.size(); i++) {
    const json& r = all[i];
    const std::string id = r.value("id", "room" + std::to_string(i));
    const int ax = r["at"][0], ay = r["at"][1];
    const json rows = r.value("rows", json::array());
    for (int row = 0; row < (int)rows.size() && row < H; row++) {
      const std::string& line = rows[row].get_ref<const std::string&>();
      for (int col = 0; col < (int)line.size() && col < W; col++)
        if (line[col] != ' ' && line[col] != '.') canvas[(y1 - 1) - (ay + H - 1 - row)][ax + col - x0] = line[col];
    }
    int n = 0;
    for (const json& pc : r.value("pieces", json::array())) {
      json it = pc;
      const std::string kind = pc.value("kind", "");
      const json a = pc.value("at", json{0, 0}), s = pc.value("size", json{1, 1});
      const float w = s[0], h = s[1], left = ax + a[0].get<float>(), top = ay + H - a[1].get<float>(), bottom = top - h;
      it.erase("at"), it.erase("size"), it["from"] = "chapter", it["room"] = id;
      if (!it.contains("id")) it["id"] = id + "_" + kind + std::to_string(n);
      n++;
      for (const char* k : {"to", "push"})
        if (it.contains(k) && it[k].is_array() && it[k].size() == 2) it[k] = {it[k][0], it[k][1], 0};
      if (it.contains("path") && it["path"].is_array())
        for (auto& q : it["path"]) if (q.is_array() && q.size() == 2) q = {q[0], q[1], 0};
      if (kind == "berry") {
        rec["collectibles"]["set"].push_back({{"at", {left + w * 0.5f, bottom, plane}}, {"room", id}});
        continue;
      }
      if (kind == "crumble") {
        rec["falling_platforms"]["platforms"].push_back({{"id", it["id"]}, {"at", {left + w * 0.5f, top, plane}}, {"size", {w, depth}}, {"room", id}});
        continue;
      }
      it["p"] = {left + w * 0.5f, kind == "wind_zone" ? bottom + h * 0.5f : bottom, plane};
      if (kind == "wind_zone") it["size"] = {w, h, depth};
      else if (pc.contains("size")) it["solid"] = {w, h, depth};
      rec["items"].push_back(it);
    }
    if (r.contains("flag")) rec["items"].push_back({{"kind", "exit"}, {"p", at2(r, r["flag"])}, {"from", "chapter"}, {"room", id}});
    const json box = {ax, ay, ax + W, ay + H};
    json room = {{"id", id}, {"box", box}, {"entry", at2(r, r.value("entry", json::object()).value("at", json()))}, {"route", json::array()}};
    for (const json& leg : r.value("route", json::array())) {
      json l = leg;
      l["to"] = at2(r, leg.value("to", json()));
      room["route"].push_back(l);
    }
    json last = i + 1 < all.size() ? at2(all[i + 1], all[i + 1].value("entry", json::object()).value("at", json())) : r.contains("flag") ? at2(r, r["flag"]) : json();
    if (!last.is_null() && !room["route"].empty()) room["route"].push_back({{"to", last}, {"do", "walk"}, {"say", i + 1 < all.size() ? "on into the next room" : "to the flag"}});
    rooms.push_back(room), boxes.push_back(box);
  }
  json rows = json::array();
  for (auto& line : canvas) rows.push_back(line);
  if (!rec["side"].is_object()) rec["side"] = json::object();
  rec["side"]["tiles"] = {{"rows", rows}, {"at", {x0, y0}}, {"size", 1}, {"depth", depth}, {"key", key}};
  rec["side"]["plane"] = plane;
  if (!rooms[0]["entry"].is_null()) rec["start"] = rooms[0]["entry"];
  if (!rec["platformer"].is_object()) return rec;
  rec["platformer"]["rooms"] = rooms;
  if (rec["platformer"].value("room_camera", false)) {
    rec["side"]["rooms"] = boxes;
    if (!rec["side"]["cam"].is_object()) rec["side"]["cam"] = json::object();
    if (!rec["side"]["cam"].contains("slide")) rec["side"]["cam"]["slide"] = c.value("cut_speed", 140.0f);
  }
  return rec;
}

int ClimbParts::streaks(const Game& g) {
  if (!g.plat || !g.pieces || !g.plat->on("wind")) return 0;
  int n = 0;
  for (auto& pc : g.pieces->list) if (pc.is == "wind_zone") n += wind_count(pc);
  return n;
}

void ClimbParts::draw(const Game& g) {
  if (!g.plat || !g.pieces) return;
  static GLuint white = 0;
  if (!white) { uint8_t px[4] = {255, 255, 255, 255}; white = texture_create(px, 1, 1); }
  Material m;
  m.tex = white, m.unsnapped = true;
  auto box = [&](glm::vec3 c, glm::vec3 s, glm::vec3 col) { m.tint = col; ps1_draw(godot_mesh(false, 0), m, glm::scale(glm::translate(glm::mat4(1), c), s)); };
  auto hash = [](int i, float k) { float x = sinf(i * k) * 43758.547f; return x - floorf(x); };
  const float t = SDL_GetTicks() * 0.001f;
  const Plat& pl = *g.plat;
  for (auto& pc : g.pieces->list) {
    if (pc.kind == "dream_block" && live(pl, "dream_block")) {
      glm::vec3 c = mid(pc), s = pc.solid_size;
      box(c, s, hex_colour(pc.d.value("colour", "#1b1233")));
      int n = std::clamp((int)(s.x * s.y), 4, 40);
      for (int i = 0; i < n; i++) {
        glm::vec3 q = c + glm::vec3((hash(i, 12.9898f) - 0.5f) * (s.x - 0.3f), (hash(i, 78.233f) - 0.5f) * (s.y - 0.3f), s.z * 0.5f + 0.02f);
        box(q, glm::vec3(0.12f), glm::mix(glm::vec3(0.45f, 0.35f, 0.95f), glm::vec3(1), 0.5f + 0.5f * sinf(t * 3 + i)));
      }
    } else if (pc.kind == "crush_block" && pc.item < 0 && pc.solid >= 0) box(mid(pc), pc.solid_size, hex_colour(pc.d.value("colour", "#5b6476")));
    else if (pc.is == "wind_zone" && pl.on("wind")) {
      glm::vec3 s = v3(pc.d.value("size", nlohmann::json()), glm::vec3(4)), push = v3(pc.d.value("push", nlohmann::json()), glm::vec3(0));
      float speed = glm::length(push);
      if (speed < 0.01f) continue;
      glm::vec3 dir = push / speed;
      int axis = fabsf(dir.x) >= fabsf(dir.y) && fabsf(dir.x) >= fabsf(dir.z) ? 0 : fabsf(dir.y) >= fabsf(dir.z) ? 1 : 2;
      float len = std::min(0.3f + speed * 0.12f, s[axis] * 0.5f), span = s[axis];
      for (int i = 0, n = wind_count(pc); i < n; i++) {
        glm::vec3 q = pc.p + (glm::vec3(hash(i, 12.9898f), hash(i, 78.233f), hash(i, 37.719f)) - 0.5f) * s;
        q[axis] = pc.p[axis] - span * 0.5f + fmodf(hash(i, 91.31f) * span + t * speed * 1.5f, span) * (dir[axis] > 0 ? 1.0f : -1.0f);
        if (dir[axis] < 0) q[axis] += span;
        glm::vec3 sz(0.05f);
        sz[axis] = len;
        box(q, sz, glm::vec3(0.85f, 0.92f, 1.0f));
      }
    }
  }
}

bool ClimbParts::bot_target(Game& g, const Plat& pl, const std::string& ev, glm::vec3& to, std::string& doing) {
  static const std::pair<const char*, const char*> errands[] = {
    {"refill", "refill_crystal"}, {"bumper", "bumper"}, {"wind", "wind_zone"}, {"crush", "crush_block"}, {"feather", "feather"}, {"room_state", "state_switch"}, {"dream", "dream_block"}};
  if (ev == "grip_hop" && pl.on("grip")) {
    float best = 40;
    for (const Solid& s : g.level.solids) {
      glm::vec3 me = g.player.position, l = me - s.centre;
      float top = s.centre.y + s.size.y * 0.5f, dx = fabsf(l.x) - s.size.x * 0.5f;
      if (top - me.y < (pl.move == "grip" ? 0.0f : 2.5f) || top - me.y > 6.5f || s.centre.y - s.size.y * 0.5f > me.y + 0.5f || fabsf(l.z) > s.size.z * 0.5f || dx < 0 || dx >= best) continue;
      best = dx, to = glm::vec3(s.centre.x + (l.x > 0 ? 1.0f : -1.0f) * (s.size.x * 0.5f + 0.2f), top, me.z);
    }
    if (best >= 40) return false;
    doing = "walk to the wall, grab it and climb over the top";
    return true;
  }
  const char* kind = nullptr;
  for (auto& [e, k] : errands) if (ev == e) kind = k;
  if (!kind || !g.pieces || !live(pl, kind)) return false;
  float best = 60;
  for (auto& pc : g.pieces->list) {
    if ((pc.is != kind && pc.kind != kind) || glm::distance(pc.p, g.player.position) >= best) continue;
    best = glm::distance(pc.p, g.player.position), to = pc.p;
    if (pc.kind == "crush_block" && glm::length(pc.to) > 0.01f) to = pc.p + pc.to + glm::normalize(pc.to) * (pc.solid_size.x * 0.5f + 1.5f), to.y = pc.p.y;
    if (pc.kind == "dream_block") to = pc.p;
  }
  if (best >= 60) return false;
  doing = ev == "refill" ? "jump, spend the dash, then touch the refill crystal to dash again"
        : ev == "bumper" ? "touch the bumper and get thrown off it"
        : ev == "feather" ? "touch the feather and fly with it"
        : ev == "room_state" ? "walk into the switch to flip the room"
        : ev == "crush" ? "stand in the crush block's line so it slams toward me"
        : ev == "dream" ? "dash into the dream block and through it"
                         : "walk into the wind zone and ride it";
  return true;
}

bool ClimbParts::bot_moves(Game& g, const Plat& pl, const std::string& ev, glm::vec3 to, bool floor, float vy, bool& jump, bool& dash, float& up, bool& grab) {
  if (ev != "refill" && ev != "bumper" && ev != "wind" && ev != "crush" && ev != "feather" && ev != "room_state" && ev != "dream" && ev != "grip_hop") return false;
  if (pl.move == "feather") up = 1.0f;
  if (to.x > 1e29f) return true;
  glm::vec3 me = g.player.position;
  float flat = glm::length(glm::vec2(to.x - me.x, to.z - me.z));
  if (ev == "refill") {
    jump |= floor && flat < 3.5f;
    dash = !floor && pl.air_dashes == 0 && !pl.was_dash && pl.dash_wait <= 0 && vy < 2.0f;
    up = to.y > me.y + H * 0.5f ? 1.0f : 0.0f;
  } else if (ev == "bumper") jump |= floor && flat < 2.0f && to.y > me.y + H;
  else if (ev == "dream") {
    float half = 0;
    if (g.pieces) for (auto& pc : g.pieces->list) if (pc.kind == "dream_block" && glm::distance(pc.p, to) < 0.01f) half = std::min(pc.solid_size.x, pc.solid_size.z) * 0.5f;
    dash = floor && flat < half + pl.num("dash_speed") * pl.num("dash_time") * 0.6f && !pl.was_dash && pl.dash_wait <= 0, up = 0;
  } else if (ev == "grip_hop") grab = flat < 0.8f, up = 1;
  return true;
}

bool ClimbParts::crush_lined(const Game& g, const Pieces::Piece& pc) {
  if (!g.plat || !g.plat->on("crush") || pc.s != 0 || pc.goal != 0 || glm::length(pc.to) < 0.01f) return false;
  glm::vec3 dir = glm::normalize(pc.to), rel = g.player.position + glm::vec3(0, H * 0.5f, 0) - (pc.at + glm::vec3(0, pc.solid_size.y * 0.5f, 0));
  float t = glm::dot(rel, dir), half = std::max({pc.solid_size.x, pc.solid_size.y, pc.solid_size.z}) * 0.5f;
  return t > 0 && t < glm::length(pc.to) + half + 6 && glm::length(rel - dir * t) < half + R;
}

glm::vec3 ClimbParts::fly(glm::vec3 v, glm::vec3 aim, float speed, float dt) {
  glm::vec3 to = glm::length(aim) > 0.1f ? glm::normalize(aim) * speed : glm::length(v) > 0.1f ? glm::normalize(v) * speed : glm::vec3(0, speed, 0);
  glm::vec3 d = to - v;
  float most = 30.0f * dt;
  return glm::length(d) > most ? v + glm::normalize(d) * most : to;
}
