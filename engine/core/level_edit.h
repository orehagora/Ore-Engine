#pragma once
// Stage 5c, new in Ore Engine (no Godot counterpart): the level editor. The record side (what a room or level record
// lists as editable things, and each change to them) is shared by the shell, which owns the edited record, its undo
// and its save, and the workers, which draw the edit view (EdView) inside their own process: a crash while editing
// takes down only that worker.
#include "shared.h"
#include "world.h"
#include <string>
#include <vector>

// One editable thing: rec["items"][item], or a point (a top-level [x, y, z] such as "seat" or "start", or "cam.p" /
// "cam.look"). ed_objects lists the items first (object i = item i), then the points.
struct EdObj {
  int item = -1;
  std::string key, label;
  glm::vec3 p{0};
};
std::vector<EdObj> ed_objects(const nlohmann::json& rec);
// Each change returns whether the record changed. Numbers are kept to 1 mm, 0.1 degree and 0.001 of scale.
bool ed_set_pos(nlohmann::json& rec, int i, glm::vec3 p);
bool ed_move(nlohmann::json& rec, int i, glm::vec3 d);
bool ed_turn(nlohmann::json& rec, int i, float deg);  // a model's yaw; a box (no yaw) turns a quarter: x and z sizes swap
bool ed_scale(nlohmann::json& rec, int i, float f);   // a model's scale, a box's size
int ed_delete(nlohmann::json& rec, int i);            // items only; the selection after (-1 = none)
int ed_duplicate(nlohmann::json& rec, int i);         // the copy's object index, 30 cm aside (-1: not an item)
int ed_add(nlohmann::json& rec, const std::string& glb, glm::vec3 p); // a model from the palette: its object index
nlohmann::json ed_pieces();                                                   // game/level_parts.json "kinds" (pieces.h)
int ed_add_piece(nlohmann::json& rec, const std::string& kind, glm::vec3 p); // a level piece from the palette (-1: no such kind)
// The save: what the editor changed (edited against orig) put into the record as the file holds it now, so anything
// the editor never touched (or a worker's load-time change, such as a walking sim's enemies left out) stays as stored.
nlohmann::json ed_merge(nlohmann::json fresh, const nlohmann::json& orig, const nlohmann::json& edited);

struct EdHistory { // whole-record snapshots (a room is a few kB): at least the last 50 changes, here 100
  static constexpr size_t KEEP = 100;
  std::vector<nlohmann::json> past, future;
  void push(const nlohmann::json& before);
  bool undo(nlohmann::json& rec);
  bool redo(nlohmann::json& rec);
  // A drag handle's message (EdView::drag): the whole change since the press, put on the record as it was then; one
  // drag (its id) is one undo step, however many messages it sends. True when the record changed.
  bool drag(nlohmann::json& rec, const std::string& msg);
  int drag_id = -1;
  bool drag_pushed = false;
  nlohmann::json drag_base;
};
// kind 0: move by v, 1: turn by v.x degrees (a box: the nearest odd quarter turns it once), 2: scale by v.x
bool ed_drag_apply(nlohmann::json& rec, int i, int kind, glm::vec3 v);

// ---------- the worker's edit view ----------
// A thing's box for picking and the outline: local corners lo..hi under `at`. Workers only (it loads the models).
bool ed_bounds(const nlohmann::json& rec, int i, glm::mat4& at, glm::vec3& lo, glm::vec3& hi);
std::pair<glm::vec3, glm::vec3> model_box(const Model& m); // a model's local box, every vertex under its nodes (cached per model; the game's cursor picks with it)
struct EdBox { glm::mat4 at{1}; glm::vec3 lo{0}, hi{0}, colour{1}; bool solid = false; };
struct EdSurface {
  int object;
  float distance;
  glm::vec3 normal;
};
enum class EdProjection { Perspective, Top, Front, Side };
glm::vec3 ed_surface_position(const nlohmann::json& item, glm::vec3 point, glm::vec3 normal);
struct EdView {
  bool on = false;
  glm::vec3 cam{0};
  float yaw = 0, pitch = 0; // game.gd's camera angles: yaw 0 looks down -z
  float fov = 60;
  int sel = -1;
  std::vector<EdBox> extra; // a worker's own outlines (the block world's fill box)
  int version = 0;          // bumped on every change to what draw() shows
  float grid_y = 0;
  EdProjection projection = EdProjection::Perspective;
  glm::vec3 plan_size{24, 8, 24};
  void set_projection(EdProjection next);
  void look_at(glm::vec3 eye, glm::vec3 at);
  bool fly(float dt, const ShmInput& in, int w, int h); // WASD / QE (Shift fast), right button held: look; true when it moved; never while a handle is dragged
  glm::vec3 forward() const;
  glm::mat4 view() const;
  glm::mat4 proj(int w, int h) const;
  glm::vec3 ray(float px, float py, int w, int h) const; // through a pixel (top-left origin), world direction
  glm::vec3 ray_origin(float px, float py, int w, int h) const;
  int pick(const nlohmann::json& rec, glm::vec3 from, glm::vec3 dir, float* t = nullptr) const; // nearest thing in front (-1)
  EdSurface surface(const nlohmann::json& rec, glm::vec3 from, glm::vec3 dir, int ignore, bool points = false) const;
  void frame(const nlohmann::json& rec, int i); // the camera looks at thing i from just far enough to see all of it
  void draw(const nlohmann::json& rec);         // after ps1_end, over everything: each point as a small box, the selection's outline
  // The drag handle on the selection: arrows move along x (red), y (green), z (blue); the ring turns (yaw); the white
  // cube in the middle scales (drag up: bigger, 100 px doubles). Ctrl held snaps: 0.25 m grid, 15 degrees, 0.1 of scale.
  // A point (seat, camera...) has the arrows only. Same size on screen at any distance.
  enum { G_X, G_Y, G_Z, G_RING, G_SCALE };
  int gizmo_hit(const nlohmann::json& rec, float px, float py, int w, int h); // the handle under a pixel (-1 none)
  bool grab(const nlohmann::json& rec, float px, float py, int w, int h);      // a left press: true when it took a handle (then no pick)
  std::string drag(const nlohmann::json& rec, const ShmInput& in, int w, int h); // every frame: hover, and while held the ed_drag message ("" none new)
  glm::vec2 screen(glm::vec3 p, int w, int h) const; // a world point's pixel (top-left origin)
private: // its mesh is never freed: one per worker, gone with the process
  Mesh _mesh, _solid;
  int _built = -1;
  glm::vec2 _mouse{-1};
  int _hot = -1, _held = -1, _drags = 0, _gsel = -1;
  glm::vec3 _o{0}, _moved{0}; // the origin at the press, the move so far (drawn until the record catches up)
  float _s0 = 0, _ang = 0, _acc = 0;
  glm::vec2 _px0{0};
  std::string _last;
  bool gizmo_at(const nlohmann::json& rec, glm::vec3& o, float& len, bool& item);
};
