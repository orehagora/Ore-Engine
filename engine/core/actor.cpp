#include "actor.h"
#include "log.h"
#include <algorithm>
#include <array>
#include <filesystem>
#include <glm/gtc/matrix_transform.hpp>
using nlohmann::json;

static const char* kBody[] = {"hips", "torso", "neck", "head", "uparm_L", "forearm_L", "hand_L", "uparm_R",
                              "forearm_R", "hand_R", "thigh_L", "shin_L", "foot_L", "thigh_R", "shin_R", "foot_R"};
static const std::map<std::string, std::pair<const char*, const char*>> kLimbs = {
    {"hand_L", {"uparm_L", "forearm_L"}}, {"hand_R", {"uparm_R", "forearm_R"}},
    {"foot_L", {"thigh_L", "shin_L"}}, {"foot_R", {"thigh_R", "shin_R"}}};

struct Clip {
  bool loop;
  int frames;
  float fps;
  std::map<std::string, std::vector<glm::quat>> rot;
  std::vector<glm::vec3> pos; // hips offset in hip heights
};
static std::map<std::string, Clip> g_clips;

static void load_clip_file(const std::string& path) {
  json d = read_json(path);
  for (auto& [name, c] : d["clips"].items()) {
    Clip k{c["loop"].get<bool>(), (int)c["frames"].get<float>(), d["fps"].get<float>()};
    for (auto& [part, qs] : c["rot"].items())
      for (auto& q : qs) k.rot[part].push_back(glm::quat(q[3], q[0], q[1], q[2])); // stored x, y, z, w
    for (auto& p : c["hips_pos"]) k.pos.push_back(v3(p));
    g_clips[name] = std::move(k);
  }
}

static void load_clips() {
  if (!g_clips.empty()) return;
  std::vector<std::filesystem::path> files;
  for (auto& e : std::filesystem::directory_iterator(res_path("res://assets/anims")))
    if (e.path().extension() == ".json") files.push_back(e.path());
  std::sort(files.begin(), files.end(), [](auto& a, auto& b) { // base.json first: the Mixamo clips replace its ones
    bool ba = a.filename() == "base.json", bb = b.filename() == "base.json";
    return ba != bb ? ba : a < b;
  });
  for (auto& f : files) load_clip_file(f.string());
}

// The full Mixamo library (tools/mixamo_all.py) sits in assets/anims/mixamo/<name>.json: read on first play, not at start.
static bool has_clip(const std::string& name) {
  if (g_clips.count(name)) return true;
  if (name.empty() || name.find_first_of("/\\.") != std::string::npos) return false;
  std::string path = res_path("res://assets/anims/mixamo/" + name + ".json");
  if (std::filesystem::exists(path)) load_clip_file(path);
  return g_clips.count(name) > 0;
}

bool clip_ready(const std::string& name) { load_clips(); return has_clip(name); } // at loading: a library clip read before play needs it

// Enumerate the bundled clips and only the filenames of the lazy-loaded library.
std::vector<std::string> actor_clip_names() {
  load_clips();
  std::vector<std::string> names;
  for (const auto& [name, clip] : g_clips) names.push_back(name);
  std::error_code ec;
  for (const auto& e : std::filesystem::directory_iterator(res_path("res://assets/anims/mixamo"), ec))
    if (e.path().extension() == ".json" && e.path().filename() != "index.json")
      names.push_back(e.path().stem().string());
  std::sort(names.begin(), names.end());
  names.erase(std::unique(names.begin(), names.end()), names.end());
  return names;
}

float actor_clip_seconds(const std::string& name) {
  if (!clip_ready(name)) return 0;
  const auto& clip = g_clips.at(name);
  return clip.frames / clip.fps;
}

static const char* kHeadOwn[] = {"ears", "mouth", "jaw", "nose", "teeth_up", "teeth_low", "beard", "moustache", "brows", "glow_eye_L", "glow_eye_R"};
static const char* kGone = "\x01"; // a dropped piece's name: hidden, never found again
bool head_own(const std::string& n) {
  for (const char* h : kHeadOwn)
    if (n == h) return true;
  return false;
}
static json sidecar(const std::string& glb) {
  std::string path = res_path(glb);
  json j = read_json(path.substr(0, path.size() - 4) + ".json");
  if (j.is_object() && !j.contains("size_px")) j.erase("mouth");
  return j.is_object() ? j : json::object();
}
static int find(const Model& m, const std::string& name) { // Node.find_child(name, true): the first in tree order
  for (size_t i = 0; i < m.nodes.size(); i++)
    if (m.nodes[i].name == name) return (int)i;
  return -1;
}
static bool under(const Model& m, int node, int root) {
  for (int p = m.nodes[node].parent; p >= 0; p = m.nodes[p].parent)
    if (p == root) return true;
  return false;
}
struct Box {
  glm::vec3 lo{0}, hi{0};
  glm::vec3 size() const { return hi - lo; }
  glm::vec3 centre() const { return (lo + hi) * 0.5f; }
};
static Box aabb(const Node& n) { // MeshInstance3D.get_aabb
  Box b;
  for (size_t i = 0; i < n.verts.size(); i++) {
    glm::vec3 p = n.verts[i].pos;
    b.lo = i ? glm::min(b.lo, p) : p, b.hi = i ? glm::max(b.hi, p) : p;
  }
  return b;
}
// The head with its hair, in the head's space: the hair counts only above eye level, the chin stays the head's own.
static Box crown(const Model& m, int head) {
  Box box = aabb(m.nodes[head]);
  int hair = -1;
  for (size_t i = head + 1; i < m.nodes.size() && hair < 0; i++)
    if (m.nodes[i].parent == head && m.nodes[i].name == "hair") hair = (int)i;
  if (hair < 0) return box;
  float mid = box.centre().y;
  const Node& h = m.nodes[hair];
  for (size_t i = 0; i < h.surface0; i++) {
    glm::vec3 p = glm::vec3(node_local(h) * glm::vec4(h.verts[i].pos, 1));
    if (p.y > mid) box.lo = glm::min(box.lo, p), box.hi = glm::max(box.hi, p);
  }
  return box;
}

std::vector<int> Actor::children(int node) const {
  std::vector<int> out;
  for (size_t i = 0; i < model.nodes.size(); i++)
    if (model.nodes[i].parent == node && model.nodes[i].name != kGone) out.push_back((int)i);
  return out;
}

// _adopt: a model's parts (or a grafted piece's) registered with this actor: names, rest positions, materials.
void Actor::adopt(int root, const json& side, bool with_root) {
  // Kit characters have a colour-neutral sheet beside them; creatures built grey carry their texture in the .glb.
  GLuint sheet = side.contains("texture") ? texture_file(res_path(side["texture"])) : 0;
  json own = side.value("parts", json::object());
  std::vector<int> list;
  for (size_t i = 0; i < model.nodes.size(); i++)
    if (root < 0 || under(model, (int)i, root)) list.push_back((int)i);
  if (with_root && model.nodes[root].mesh.count) list.push_back(root);
  for (int i : list) {
    Node& n = model.nodes[i];
    parts[n.name] = i, rest_[n.name] = n.pos;
    colours_[n.name] = own.value(n.name, std::string("#808080"));
    if (!n.mesh.count) continue;
    Material& m = n.mat;
    bool glow = n.name.rfind("glow", 0) == 0;
    m.tex = sheet ? sheet : m.tex;
    m.gain = sheet ? 4.0f : 2.0f; // kit sheets: 1 / make_actors.py SCALE; grey glb paint: 2
    m.self_lit = 0.55f;
    m.glow = glow ? 1.0f : 0.0f;
    m.glass = n.name == "glass" || n.name.rfind("glass_", 0) == 0; // a visor pane: see-through
    m.outline = 0;
    if (side.contains("outline") && !glow) { // a glowing line round the figure (Ore)
      m.outline_colour = hex_colour(side["outline"]["colour"]);
      m.outline = side["outline"]["width"];
    }
    mats_[n.name] = i;
  }
}

void Actor::drop(int node) {
  for (size_t i = 0; i < model.nodes.size(); i++) {
    if ((int)i != node && !under(model, (int)i, node)) continue;
    parts.erase(model.nodes[i].name), mats_.erase(model.nodes[i].name);
    model.nodes[i].name = kGone, model.nodes[i].visible = false;
  }
}

std::vector<int> Actor::head_extras() const { // the headwear: everything fixed to the head that is not the face, hair or ears
  std::vector<int> out;
  if (!parts.count("head")) return out;
  for (int c : children(parts.at("head")))
    if (!head_own(model.nodes[c].name) && model.nodes[c].name != "hair") out.push_back(c);
  return out;
}

// add_child: a donor's piece and everything under it, appended (parents stay before children).
int Actor::graft(const Model& donor, int piece, int at) {
  std::map<int, int> to;
  for (size_t i = piece; i < donor.nodes.size(); i++) {
    if ((int)i != piece && !under(donor, (int)i, piece)) break; // tree order: the subtree is one run
    Node n = donor.nodes[i];
    n.parent = (int)i == piece ? at : to[n.parent];
    if ((int)i == piece) // a name its new siblings already have: Godot gives the newcomer an unreadable one
      for (int c : children(at))
        if (model.nodes[c].name == n.name) { n.name = "@" + n.name + "@" + std::to_string(model.nodes.size()); break; }
    to[(int)i] = (int)model.nodes.size();
    model.nodes.push_back(std::move(n));
  }
  return to[piece];
}

void Actor::graft_head(const std::string& donor_path) {
  json side = sidecar(donor_path);
  if (side.empty() || !parts.count("head")) return;
  const Model& donor = model_cached(res_path(donor_path));
  int theirs = find(donor, "head");
  if (theirs < 0) return;
  int at = model.nodes[parts["head"]].parent;
  glm::vec3 place = model.nodes[parts["head"]].pos;
  drop(parts["head"]);
  int head = graft(donor, theirs, at);
  model.nodes[head].pos = place;
  adopt(head, side, true);
  rest_["head"] = place;
  face_ = side;
}

// Pieces from another character's head fitted to this head: stretched by how the two heads differ in size and moved
// to sit the same way. on_hair (headwear): measured by head AND hair, so a hat sits on this hair.
void Actor::graft_onto_head(const std::string& donor_path, const std::function<bool(const std::string&)>& wanted, bool on_hair,
                            const char* at) {
  json side = sidecar(donor_path);
  if (side.empty() || !parts.count(at)) return;
  const Model& donor = model_cached(res_path(donor_path));
  int theirs = find(donor, at), mine = parts[at];
  if (theirs < 0) return;
  Box their_box = on_hair ? crown(donor, theirs) : aabb(donor.nodes[theirs]);
  Box my_box = on_hair ? crown(model, mine) : aabb(model.nodes[mine]);
  glm::vec3 fit = my_box.size() / their_box.size(), shift = my_box.centre() - their_box.centre() * fit;
  for (size_t i = theirs + 1; i < donor.nodes.size(); i++) {
    if (donor.nodes[i].parent != theirs || !wanted(donor.nodes[i].name)) continue;
    int piece = graft(donor, (int)i, mine);
    Node& n = model.nodes[piece];
    n.pos = n.pos * fit + shift;
    n.scale *= fit;
    adopt(piece, side, true);
  }
}

// An accessory's knot and tails moved back to sit outside this head's hair; at most 8 cm.
void Actor::clear_hair(const std::vector<std::string>& names) {
  if (!parts.count("hair") || !parts.count("head")) return;
  int head = parts["head"], hair = parts["hair"];
  float skull = aabb(model.nodes[head]).lo.z, back = skull;
  for (size_t i = 0; i < model.nodes.size(); i++) {
    const Node& n = model.nodes[i];
    if (((int)i != hair && !under(model, (int)i, hair)) || !n.mesh.count || !n.visible) continue;
    glm::mat4 t = node_local(n);
    for (int p = n.parent; p >= 0 && p != head; p = model.nodes[p].parent) t = node_local(model.nodes[p]) * t;
    Box b = aabb(n);
    for (int c = 0; c < 8; c++) // Transform3D * AABB: the box round the moved corners
      back = std::min(back, (t * glm::vec4(c & 1 ? b.hi.x : b.lo.x, c & 2 ? b.hi.y : b.lo.y, c & 4 ? b.hi.z : b.lo.z, 1)).z);
  }
  float shift = std::clamp(back - skull + 0.016f, -0.08f, 0.0f);
  for (auto& p : names) model.nodes[parts[p]].pos.z += shift;
}

// Under swapped-in hair the head's own skull must not show: everything above the brows is pulled in towards the
// head's middle, up to 14% at the crown. The face below the brows is untouched.
void Actor::tuck_skull(int head) {
  static std::map<GLuint, std::pair<Mesh, std::vector<Vertex>>> done; // one reshaped mesh per head mesh
  Node& n = model.nodes[head];
  if (!done.count(n.mesh.vao)) {
    Box box = aabb(n);
    glm::vec3 mid = box.centre();
    std::vector<Vertex> v = n.verts;
    for (Vertex& x : v) {
      float t = (x.pos.y - box.lo.y) / box.size().y;
      x.pos += (mid - x.pos) * std::clamp((t - 0.62f) / 0.3f, 0.0f, 1.0f) * 0.14f;
    }
    done[n.mesh.vao] = {mesh_create(v, n.idx), v};
  }
  auto& d = done[n.mesh.vao];
  n.mesh = d.first, n.verts = d.second;
}

void Actor::set_tints(const json& tints) {
  for (auto& [part, i] : mats_) {
    Node& n = model.nodes[i];
    // pieces of the hair (buns, tails, a braid) take the hair's colour
    std::string hair = parts.count("hair") && under(model, i, parts["hair"]) ? tints.value("hair", std::string()) : "";
    std::string c = tints.value(part, hair);
    n.mat.tint = hex_colour(c != "" ? c : colours_.count(part) ? colours_[part] : "#808080");
    n.mat.plain = c != "" && part != "head" && part != "mouth"; // a colour word recolours the whole garment
    // a printed garment (the sidecar's "print": camo) loses its print under a colour word, or the print shows through the tint;
    // the print comes back when a later set_tints gives that garment no colour
    bool print = false;
    for (auto& p : info.value("print", json::array())) print |= p.is_string() && part.rfind(p.get<std::string>(), 0) == 0;
    if (print && c != "") {
      static GLuint flat = 0;
      if (!flat) { const uint8_t g[4] = {120, 120, 120, 255}; flat = texture_create(g, 1, 1); }
      print_tex_.emplace(i, n.mat.tex); // the print, kept the first time it is covered
      n.mat.tex = flat;
    } else if (auto o = print_tex_.find(i); print && o != print_tex_.end())
      n.mat.tex = o->second, print_tex_.erase(o);
  }
  // compose's "<colour> mask": the head sheet's blue-dark mask paint (the sidecar's "mask": [x, y, w, h] px) takes the colour
  if (mats_.count("head") && face_.value("mask", json()).is_array() && face_.value("size_px", json()).is_array()) {
    Material& m = model.nodes[mats_["head"]].mat;
    const json &r = face_["mask"], &s = face_["size_px"];
    m.mask_rect = {r[0].get<float>() / s[0].get<float>(), r[1].get<float>() / s[1].get<float>(),
                   r[2].get<float>() / s[0].get<float>(), r[3].get<float>() / s[1].get<float>()};
    const std::string mk = tints.is_object() && tints.value("mask", json()).is_string() ? tints["mask"].get<std::string>() : "";
    m.mask_tint = mk != "" ? hex_colour(mk) : glm::vec3(-1);
  }
}

json Actor::visible_part_colours() const {
  json result = json::object();
  for (const auto& [part, i] : mats_) {
    int node = i;
    while (node >= 0 && model.nodes[node].visible) node = model.nodes[node].parent;
    if (node < 0) result[part] = colours_.at(part);
  }
  return result;
}

bool Actor::setup(const std::string& glb_res, const json& tints, const json& swap) {
  load_clips();
  parts.clear(), mats_.clear(), rest_.clear(), colours_.clear(), ik.clear(), from_.clear(), print_tex_.clear(), tween_from_.clear();
  size_ = glm::vec3(1), inner_ = glm::mat4(1), clip = "", mouth_y_ = 0;
  info = sidecar(glb_res);
  model = info.empty() ? Model{} : model_cached(res_path(glb_res));
  if (model.nodes.empty()) {
    log_line("actor: cannot load %s", glb_res.c_str());
    return false;
  }
  adopt(-1, info, false);
  face_ = info;
  if (swap.contains("head")) graft_head(swap["head"]);
  if (swap.contains("hat") || swap.contains("hair")) // new hair or headwear: the old headwear comes off first
    for (int old : head_extras()) drop(old);
  if (swap.contains("hair")) {
    if (parts.count("hair")) drop(parts["hair"]);
    graft_onto_head(swap["hair"], [](const std::string& n) { return n == "hair"; });
    if (parts.count("head") && parts.count("hair")) tuck_skull(parts["head"]);
  }
  if (swap.value("hat", "none") != "none")
    graft_onto_head(swap["hat"], [](const std::string& n) { return !head_own(n) && n != "hair"; }, true);
  if (swap.contains("glasses")) // glasses are their own slot (worn with any hat), fitted by the bare head, not the hair
    graft_onto_head(swap["glasses"], [](const std::string& n) { return n.rfind("glasses", 0) == 0; });
  if (swap.contains("acc")) { // an accessory: its acc_* parts, the band fitted by the bare head
    auto acc = [](const std::string& n) { return n.rfind("acc_", 0) == 0; };
    graft_onto_head(swap["acc"], acc);
    graft_onto_head(swap["acc"], acc, false, "torso"); // acc_* parts on the donor's torso go onto this torso
    for (const char* arm : {"uparm_L", "uparm_R", "forearm_L", "forearm_R", "hand_L", "hand_R"}) // a bracer or brace on the arm joints
      graft_onto_head(swap["acc"], [](const std::string& n) { return n.rfind("acc_", 0) == 0 || n.rfind("glow_", 0) == 0; }, false, arm);
    std::vector<std::string> ends;
    for (auto& [p, i] : parts)
      if (p.rfind("acc_", 0) == 0 && (p.find("knot") != std::string::npos || p.find("tail") != std::string::npos)) ends.push_back(p);
    clear_hair(ends);
  }
  if (parts.count("hair")) { // a hood is headwear worn over the hair: no hair ever shows through it
    bool hood = false;
    for (int e : head_extras()) hood |= model.nodes[e].name.rfind("hood", 0) == 0;
    model.nodes[parts["hair"]].visible = !hood;
  }
  set_tints(tints);
  for (auto& h : swap.value("hide", json::array())) // compose's "no <part>": a built-in prop (sword, staff, clipboard) and its pieces (sword_hilt)
    if (h.is_string())
      for (auto& n : model.nodes)
        if (n.name == h.get<std::string>() || n.name.rfind(h.get<std::string>() + "_", 0) == 0) n.visible = false;
  if (swap.value("glow", false)) // a glowing or ghostly look (keyword materials): every part lit by itself
    for (auto& [p, i] : mats_) model.nodes[i].mat.glow = 1.0f;
  json grow = swap.value("scale", json());
  if (grow.is_array() && grow.size() == 3 && parts.count("hips")) { // a size word: stretched round the hips, so it still sits on the chair
    glm::vec3 hips = model.nodes[parts["hips"]].pos;
    for (int p = model.nodes[parts["hips"]].parent; p >= 0; p = model.nodes[p].parent)
      hips = glm::vec3(node_local(model.nodes[p]) * glm::vec4(hips, 1));
    size_ = {grow[0].get<float>(), grow[1].get<float>(), grow[2].get<float>()};
    inner_ = glm::scale(glm::translate(glm::mat4(1), {0, hips.y * (1.0f - grow[1].get<float>()), 0}), size_);
  }
  if (face_.value("mouth", json()).is_object() && mats_.count("head")) {
    json t = face_["mouth"]["target"], s = face_["size_px"];
    model.nodes[mats_["head"]].mat.mouth_rect = {t[0].get<float>() / s[0].get<float>(), t[1].get<float>() / s[1].get<float>(),
                                                 t[2].get<float>() / s[0].get<float>(), t[3].get<float>() / s[1].get<float>()};
  }
  play("idle", 0.0f);
  return true;
}

static glm::quat rot_of(const Node& n) { // Node3D.quaternion: the rotation of a basis IK left with scale in it
  return n.has_basis ? glm::quat_cast(glm::mat3(glm::normalize(n.basis[0]), glm::normalize(n.basis[1]), glm::normalize(n.basis[2]))) : n.rot;
}

void Actor::play(const std::string& name, float b) {
  if (name == clip || !has_clip(name)) return;
  for (auto& [p, i] : parts) from_[p] = rot_of(model.nodes[i]);
  clip = name, time = 0, blend = b;
}

void Actor::pose_change() {
  if (tween <= 0) return;
  tween_from_.clear();
  for (const char* p : kBody)
    if (parts.count(p)) tween_from_[parts[p]] = rot_of(model.nodes[parts[p]]);
  tween_hips_ = parts.count("hips") ? model.nodes[parts["hips"]].pos : glm::vec3(0);
  tween_t_ = 0;
}

glm::mat4 Actor::global(int i) const {
  glm::mat4 g = node_local(model.nodes[i]);
  for (int p = model.nodes[i].parent; p >= 0; p = model.nodes[p].parent) g = node_local(model.nodes[p]) * g;
  return at * inner_ * g;
}

void Actor::set_global_basis(int i, const glm::mat3& b) {
  int p = model.nodes[i].parent;
  glm::mat3 local = glm::inverse(glm::mat3(p >= 0 ? global(p) : at * inner_)) * b;
  if (size_ == glm::vec3(1)) model.nodes[i].rot = glm::quat_cast(local);
  else model.nodes[i].basis = local, model.nodes[i].has_basis = true; // a scaled streamer's limbs: shear and all, as Godot keeps them
}

static glm::quat arc(glm::vec3 a, glm::vec3 b) { // Godot's Quaternion(from, to): the shortest arc
  float d = glm::dot(a, b);
  if (d < -1.0f + 1e-6f) return glm::quat(0, 0, 1, 0);
  float s = sqrtf((1 + d) * 2);
  glm::vec3 c = glm::cross(a, b) / s;
  return glm::quat(s * 0.5f, c.x, c.y, c.z);
}

static glm::vec3 normalized(glm::vec3 v) { float l = glm::length(v); return l > 0 ? v / l : v; } // Godot: zero stays zero

// Turns node so its local point `bone` aims at the global point `to`, with its front kept away from `back`.
void Actor::aim(int i, glm::vec3 bone, glm::vec3 to, glm::vec3 back) {
  glm::vec3 want = normalized(to - glm::vec3(global(i)[3]));
  glm::vec3 front = normalized(-back - want * glm::dot(-back, want));
  if (glm::length(front) < 0.5f) front = normalized(glm::vec3(at[2]));
  // Rest pose: the bone points down (-y) with its front to +z. Build that frame (Godot's orthonormalized), then take
  // out the small difference between "straight down" and where this bone really points.
  glm::vec3 x = normalized(-normalized(glm::cross(front, -want)));
  glm::vec3 y = normalized(-want - x * glm::dot(x, -want));
  glm::vec3 z = normalized(front - x * glm::dot(x, front) - y * glm::dot(y, front));
  glm::mat3 frame(x, y, z);
  glm::vec3 now = normalized(frame * bone);
  set_global_basis(i, (glm::dot(now, want) < 0.9999f ? glm::mat3_cast(arc(now, want)) * frame : frame) * glm::mat3(glm::scale(glm::mat4(1), size_)));
}

// Two-bone IK on rigid parts, set outright from the target and the pole every frame (never nudged).
void Actor::reach(const char* upper, const char* lower, const char* end, glm::vec3 target, glm::vec3 pole) {
  if (!parts.count(upper) || !parts.count(lower) || !parts.count(end)) return;
  float k = (size_.x + size_.y + size_.z) / 3.0f; // in world size: a scaled streamer has longer arms
  float l1 = glm::length(rest_[lower]) * k, l2 = glm::length(rest_[end]) * k;
  glm::vec3 a = glm::vec3(global(parts[upper])[3]);
  float d = std::clamp(glm::distance(a, target), fabsf(l1 - l2) + 0.001f, l1 + l2 - 0.001f);
  glm::vec3 dir = normalized(target - a), side = normalized(pole - dir * glm::dot(pole, dir));
  float c = std::clamp((l1 * l1 + d * d - l2 * l2) / (2 * l1 * d), -1.0f, 1.0f);
  aim(parts[upper], rest_[lower], a + dir * l1 * c + side * l1 * sqrtf(1 - c * c), side);
  aim(parts[lower], rest_[end], a + dir * d, side);
  model.nodes[parts[end]].rot = glm::quat(1, 0, 0, 0); // the hand or foot follows the limb
}

void Actor::update(float dt) {
  auto it = g_clips.find(clip);
  if (it == g_clips.end()) return;
  const Clip& c = it->second;
  time += dt;
  int n = c.frames;
  float f = time * c.fps;
  f = c.loop ? fmodf(fmodf(f, (float)n) + n, (float)n) : std::min(f, n - 1.0f);
  int i0 = (int)f, i1 = c.loop ? (i0 + 1) % n : std::min(i0 + 1, n - 1);
  float w = blend > 0 ? std::clamp(time / blend, 0.0f, 1.0f) : 1.0f;
  for (const char* p : kBody) {
    if (!parts.count(p)) continue;
    glm::quat q(1, 0, 0, 0);
    if (auto r = c.rot.find(p); r != c.rot.end()) q = glm::slerp(r->second[i0], r->second[i1], f - i0);
    Node& node = model.nodes[parts[p]];
    node.rot = w < 1 ? glm::slerp(from_[p], q, w) : q, node.scale = glm::vec3(1), node.has_basis = false;
  }
  if (parts.count("hips"))
    model.nodes[parts["hips"]].pos = rest_["hips"] + glm::mix(c.pos[i0], c.pos[i1], f - i0) * rest_["hips"].y * w;
  for (auto& [end, r] : ik) {
    auto limb = kLimbs.find(end);
    if (limb != kLimbs.end()) reach(limb->second.first, limb->second.second, end.c_str(), r.to, r.pole);
  }
  if (looking && parts.count("head")) {
    Node& head = model.nodes[parts["head"]];
    glm::vec3 local = glm::vec3(glm::inverse(head.parent >= 0 ? global(head.parent) : at) * glm::vec4(look_target, 1)) - head.pos;
    float pitch = std::clamp(-atan2f(local.y, glm::length(glm::vec2(local.x, local.z))), -0.5f, 0.5f);
    float yaw = std::clamp(atan2f(local.x, local.z), -1.1f, 1.1f);
    look = glm::slerp(look, glm::angleAxis(yaw, glm::vec3(0, 1, 0)) * glm::angleAxis(pitch, glm::vec3(1, 0, 0)), std::min(1.0f, 8 * dt));
    head.rot = look;
  }
  if (!tween_from_.empty()) {
    tween_t_ += dt;
    float e = tween > 0 ? std::min(tween_t_ / tween, 1.0f) : 1.0f, w = e * e * (3 - 2 * e);
    for (auto& [i, q] : tween_from_) {
      Node& n = model.nodes[i];
      if (!n.has_basis) n.rot = glm::slerp(q, n.rot, w);
      else {
        glm::mat3 r = glm::mat3_cast(glm::slerp(q, rot_of(n), w));
        n.basis = glm::mat3(r[0] * glm::length(n.basis[0]), r[1] * glm::length(n.basis[1]), r[2] * glm::length(n.basis[2]));
      }
    }
    if (parts.count("hips")) model.nodes[parts["hips"]].pos = glm::mix(tween_hips_, model.nodes[parts["hips"]].pos, w);
    if (e >= 1) tween_from_.clear();
  }
  const float open = talk_mouth ? mouth : 0.0f;
  if (face_.value("mouth", json()).is_object() && mats_.count("head")) {
    json t = face_["mouth"]["target"], s = face_["size_px"];
    json fr = face_["mouth"]["frames"][std::array{"closed", "half", "open"}[std::clamp(int(open * 2.99f), 0, 2)]];
    model.nodes[mats_["head"]].mat.mouth_shift = {(fr[0].get<float>() - t[0].get<float>()) / s[0].get<float>(),
                                                  (fr[1].get<float>() - t[1].get<float>()) / s[1].get<float>()};
  } else if (parts.count("mouth")) {
    Node& m = model.nodes[parts["mouth"]];
    if (!mouth_y_) mouth_y_ = m.scale.y;
    m.scale.y = mouth_y_ * (1 + 1.5f * open);
  }
}
