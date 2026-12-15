#include "floodworks.h"
#include "ps1.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

namespace Floodworks {
namespace {

using V = glm::vec3;
using C = glm::vec3;

struct Sculpt {
  std::vector<Vertex> vertices;
  std::vector<uint32_t> indices;

  void face(V a, V b, V c, C color, bool light = false) {
    const V cross = glm::cross(b - a, c - a);
    if (glm::dot(cross, cross) < 1e-10f) return;
    const V normal = glm::normalize(cross);
    color = glm::clamp(color, C(0), C(1));
    for (const V p : {a, b, c}) {
      indices.push_back(uint32_t(vertices.size()));
      vertices.push_back({p, normal, {p.x, p.y}, {
        uint8_t(color.r * 255), uint8_t(color.g * 255), uint8_t(color.b * 255), uint8_t(light ? 0 : 255)}});
    }
  }

  void quad(V a, V b, V c, V d, C color, bool light = false) {
    face(a, b, c, color, light);
    face(a, c, d, color, light);
  }

  Mesh upload() const { return indices.empty() ? Mesh{} : mesh_create(vertices, indices); }
};

// Artist-defined, asymmetric cross sections. Keeping the keel, shoulder, lip and crown
// explicit lets the same loft describe a root, a chamber rib or a spun silk cable.
struct Joint { V point; float width, depth; };
void seam(Sculpt& mesh, std::initializer_list<Joint> joints, C color) {
  constexpr std::array<glm::vec2, 7> section{{
    {-.91f,-.27f}, {-.58f,-.85f}, {.43f,-1.f}, {.97f,-.49f},
    {.84f,.35f}, {.03f,1.f}, {-.64f,.67f}
  }};
  std::array<V, section.size()> prev{}, next{};
  const auto begin = joints.begin(), end = joints.end();
  for (auto joint = begin; joint != end; ++joint) {
    const V tangent = (joint+1 == end ? joint->point : (joint+1)->point)
                    - (joint == begin ? joint->point : (joint-1)->point);
    V lateral = glm::cross(tangent, V(0,0,1));
    if (glm::dot(lateral, lateral) < 1e-9f)
      lateral = glm::cross(tangent, V(0,1,0));
    lateral = glm::normalize(lateral);
    const V cross = glm::normalize(glm::cross(lateral, tangent));
    for (size_t j = 0; j < section.size(); ++j)
      next[j] = joint->point + lateral * (section[j].x * joint->width)
                            + cross * (section[j].y * joint->depth);
    for (size_t j = 0; j < section.size(); ++j) {
      const size_t k = (j+1) % section.size();
      const C facet = color * (.76f + .045f*float(j));
      if (joint != begin)
        mesh.quad(prev[j], prev[k], next[k], next[j], facet);
      if (joint == begin || joint+1 == end)
        mesh.face(joint->point, next[j], next[k], facet * .8f);
    }
    prev = next;
  }
}

struct Palette { C bed, shell, vein, lamp; };
constexpr std::array<Palette,17> districts{{
  {{.21f,.29f,.28f},{.52f,.57f,.45f},{.36f,.51f,.38f},{.93f,.67f,.30f}}, // receiving galleries
  {{.23f,.24f,.32f},{.44f,.48f,.59f},{.47f,.42f,.59f},{.92f,.62f,.39f}}, // silk carriage
  {{.28f,.21f,.24f},{.64f,.43f,.30f},{.69f,.50f,.37f},{.99f,.67f,.22f}}, // molts and sorting drums
  {{.24f,.29f,.35f},{.47f,.57f,.69f},{.53f,.67f,.68f},{.64f,.92f,.82f}}, // tension terraces
  {{.17f,.29f,.37f},{.33f,.62f,.67f},{.43f,.66f,.77f},{.46f,.91f,.94f}}, // wing fan nests
  {{.21f,.30f,.43f},{.39f,.57f,.73f},{.37f,.66f,.72f},{.62f,.95f,.90f}}, // ledger ceramics
  {{.21f,.31f,.30f},{.45f,.65f,.52f},{.59f,.72f,.55f},{.83f,.92f,.52f}}, // intake teeth
  {{.34f,.20f,.21f},{.65f,.39f,.28f},{.74f,.42f,.26f},{1.f,.50f,.22f}},   // thermal comb
  {{.29f,.32f,.20f},{.50f,.60f,.28f},{.58f,.70f,.34f},{.89f,.80f,.30f}}, // aphid orchard
  {{.18f,.29f,.36f},{.36f,.68f,.72f},{.50f,.77f,.74f},{.56f,.92f,.91f}}, // transparent-looking cuticle
  {{.19f,.25f,.31f},{.38f,.49f,.58f},{.41f,.58f,.64f},{.51f,.81f,.76f}}, // lower siphon
  {{.19f,.31f,.29f},{.37f,.58f,.52f},{.39f,.73f,.65f},{.60f,.98f,.78f}}, // bell basin
  {{.25f,.22f,.34f},{.55f,.47f,.67f},{.62f,.58f,.78f},{.92f,.68f,.86f}}, // service loom
  {{.26f,.25f,.38f},{.49f,.51f,.69f},{.68f,.59f,.72f},{.78f,.86f,.94f}}, // split nectar reserve
  {{.27f,.24f,.29f},{.60f,.47f,.53f},{.76f,.60f,.57f},{.97f,.69f,.48f}}, // pivot crown
  {{.30f,.20f,.25f},{.66f,.40f,.47f},{.76f,.47f,.52f},{1.f,.59f,.36f}},   // dropwork court
  {{.26f,.33f,.30f},{.59f,.71f,.58f},{.66f,.75f,.51f},{.99f,.87f,.51f}}  // field of flags
}};

struct Profile { float spread, arch, bend; int motif; };
constexpr std::array<Profile,17> forms{{
  {3.3f,4.9f,.55f,0}, {3.8f,4.3f,-.7f,1}, {3.2f,3.8f,.30f,2}, {4.1f,5.4f,1.1f,1},
  {2.5f,5.8f,-.9f,3}, {3.5f,4.8f,-.1f,0}, {2.7f,4.2f,1.1f,3}, {3.0f,3.6f,-.4f,2},
  {4.0f,5.2f,.9f,4}, {3.4f,6.1f,-.7f,3}, {2.6f,4.9f,.4f,0}, {4.3f,5.5f,-1.1f,5},
  {4.9f,4.8f,.5f,1}, {3.9f,5.6f,-.8f,5}, {2.9f,6.0f,.9f,2}, {4.2f,5.1f,-1.15f,3},
  {4.4f,5.8f,.6f,4}
}};

uint32_t room_seed(const Room& room) {
  uint32_t seed = 2166136261u;
  for (const unsigned char character : room.id) seed = (seed ^ character) * 16777619u;
  return seed;
}

float grain(uint32_t seed, unsigned index) {
  seed ^= (index+1u)*0x9e3779b9u;
  seed ^= seed >> 16;
  seed *= 0x7feb352du;
  seed ^= seed >> 15;
  return float(seed & 1023u)/1023.f;
}

// Rough underside contours. The edge of every walkable surface at z = 0 is the
// exact authored collision segment. Tapered bed crossings stop at the same gap.
void deck(Sculpt& mesh, const Deck& d, const Palette& p, uint32_t seed) {
  const float span = d.end.x - d.start.x;
  const int courses = std::max(2, int(std::ceil(span/.68f)));
  const float front = .61f;
  const float back = d.depth > 1.f ? -1.83f : -1.04f;
  constexpr size_t corners = 8;
  std::array<V,corners> prev{}, ring{};
  for (int i = 0; i <= courses; ++i) {
    const float t = float(i)/float(courses);
    const glm::vec2 contact = glm::mix(d.start, d.end, t);
    const float chip = grain(seed, i);
    const float edge = i == 0 || i == courses ? 0 : (chip-.5f)*.18f;
    const float d0 = d.depth * (.80f + chip*.28f);
    const float x = contact.x, y = contact.y;
    ring = {{{x,y,0}, {x,y,back+.19f}, {x,y-.16f,back},
      {x,y-d0*.72f,back+.14f}, {x,y-d0,-.23f}, {x,y-d0*.72f,front+edge},
      {x,y-.17f,front+edge}, {x,y,front-.12f}}};
    const V core{x,y-d0*.37f,(back+front)*.5f};
    for (size_t k = 0; k < corners; ++k) {
      const size_t l = (k+1)%corners;
      constexpr std::array<float,corners> strata{{1.f,.73f,.58f,.48f,.49f,.68f,.93f,1.f}};
      const C stone = glm::mix(p.bed, p.shell, strata[k]) * (.84f+.14f*chip);
      if (i > 0) mesh.quad(prev[k], prev[l], ring[l], ring[k], stone);
      if (i == 0 || i == courses) mesh.face(core, ring[k], ring[l], stone * .84f);
    }
    prev = ring;
  }

  if (d.depth < .50f) return;
  // Chitin tiles are relief on the retaining face, below the walking lip.
  for (int i = 0; i < courses; ++i) {
    const float t = (float(i)+.5f)/float(courses);
    const glm::vec2 v = glm::mix(d.start, d.end, t);
    const float x = v.x, y = v.y-.23f;
    const float w = span/float(courses)*.46f;
    const float drop = std::min(.73f, d.depth*.56f);
    const float z = front+.10f;
    const V apex{x+w*.08f,y-drop*.38f,z+.09f};
    const C shell = p.shell * (.68f + .25f*grain(seed, i+30));
    const V shoulder{x-w,y,z}, top{x+w*.67f,y-.025f,z},
      flange{x+w,y-drop*.25f,z-.01f}, tip{x+w*.19f,y-drop,z-.11f},
      keel{x-w*.67f,y-drop*.74f,z-.09f};
    mesh.face(shoulder, top, apex, shell);
    mesh.face(top, flange, apex, shell * 1.08f);
    mesh.face(flange, tip, apex, shell * .81f);
    mesh.face(tip, keel, apex, shell * .62f);
    mesh.face(keel, shoulder, apex, shell * .79f);
  }
}

void bud(Sculpt& mesh, V at, V scale, C color, bool lit = false) {
  // Ridged eyes/nectar bulbs swell toward the viewer and taper into a pointed clasp.
  constexpr std::array<V,8> shape{{
    {-.35f,.31f,.02f}, {-.12f,.80f,.09f}, {.31f,.61f,-.12f}, {.48f,.32f,-.08f},
    {.37f,-.16f,-.09f}, {.08f,-.60f,.06f}, {-.33f,-.23f,.12f}, {-.53f,.03f,-.15f}
  }};
  const V ridge = at + scale*V(.03f,.13f,.53f);
  const V keel = at + scale*V(-.05f,.02f,-.38f);
  for (size_t i = 0; i < shape.size(); ++i) {
    const V one = at + scale*shape[i], two = at + scale*shape[(i+1)%shape.size()];
    mesh.face(one, two, ridge, color*(i < 3 ? 1.f : .76f), lit);
    mesh.face(two, one, keel, color*.56f, lit);
  }
}

void shell_hall(Sculpt& mesh, float x, float y, float z, const Profile& form,
                const Palette& p, float size, bool lit) {
  const float w = form.spread*size, h = form.arch*size, k = form.bend*size;
  const C bone = p.shell*(lit ? .66f : .44f);
  const C rib = glm::mix(p.vein,p.bed,.44f)*(lit ? 1.f : .67f);
  for (int course = 0; course < 3; ++course) {
    const float zz = z - float(course)*.84f;
    const float rim = 1.f-float(course)*.085f;
    seam(mesh, {{{x-w*rim,y-.68f,zz}, .58f*size,.48f*size},
                {{x-w*.92f*rim,y+h*.23f,zz-.08f},.40f*size,.42f*size},
                {{x-w*.66f*rim,y+h*.66f,zz-.24f},.33f*size,.35f*size},
                {{x+k,y+h,zz-.62f},.26f*size,.31f*size},
                {{x+w*.63f*rim+k*.3f,y+h*.82f,zz-.33f},.36f*size,.35f*size},
                {{x+w*.9f*rim,y+h*.48f,zz-.1f},.41f*size,.41f*size},
                {{x+w*rim,y-.39f,zz},.57f*size,.42f*size}}, course ? rib : bone);
  }
  if (lit) {
    for (const float side : {-1.f, 1.f}) {
      const V at{x+side*w*.88f,y+h*.36f,z+.08f};
      bud(mesh, at, V(.46f,.86f,.38f)*size, bone*1.34f);
      bud(mesh, at+V(.02f,.08f,.21f)*size, V(.17f,.43f,.18f)*size, p.lamp*.70f, true);
    }
  }
}

void strata(Sculpt& mesh, const Room& room, const Palette& p, uint32_t seed) {
  // Three receding cavern shelves with separate overhead and abyss silhouettes.
  for (int layer=0; layer<3; ++layer) {
    const float z = -10.f - 7.5f*float(layer);
    const float tint = .93f - float(layer)*.14f;
    for (int side=0; side<2; ++side) {
      const float sign = side ? 1.f : -1.f;
      V tip{-14.f,sign*7.f,z}, outer{-14.f,sign*38.f,z-4.f};
      for (unsigned i=1; i<=17; ++i) {
        const float x = -14.f+(room.width+28.f)*float(i)/17.f;
        const float n = grain(seed+layer*85+side*17, i);
        const V next{x,sign*(4.2f+2.1f*layer+n*(2.7f+.6f*layer)) + (side ? room.height*.22f : -1.8f),
                     z+n*1.6f};
        const V shoulder{x, sign*38.f,z-4.f+n};
        const V breakline=glm::mix(next,shoulder,.12f)+V(0,0,1.2f);
        const V previousBreak=glm::mix(tip,outer,.12f)+V(0,0,1.2f);
        mesh.quad(tip,next,breakline,previousBreak,p.bed*(tint*(.65f+.22f*n)));
        mesh.quad(previousBreak,breakline,shoulder,outer,p.bed*(tint*.49f));
        tip=next;
        outer=shoulder;
      }
    }
  }
}

void district_landmark(Sculpt& mesh, const Room& room, const Palette& p,
                       const Profile& form, uint32_t seed) {
  const float x = room.width*(.44f + .15f*grain(seed,9)), z = -5.2f;
  const C dark = p.bed*.86f, bone = p.shell*.80f, braid = p.vein*.61f;
  switch (form.motif) {
    case 0: // Nest walls with hand-cut brood cells set into masonry.
      for (int row=0; row<3; ++row) for (int i=0; i<6; ++i) {
        const V at{x+(float(i)-2.5f)*1.43f + float(row%2)*.68f, float(row)*1.29f+.45f,
                   z-.33f*std::abs(i-3)};
        bud(mesh, at, {1.80f,1.45f,1.05f}, glm::mix(dark,bone,grain(seed,row*6+i)*.71f));
        bud(mesh, at+V(.11f,.07f,.53f), {.95f,.90f,.33f}, dark*.59f);
        if ((i+row)%3==0) bud(mesh,at+V(.1f,.04f,.72f),{.17f,.24f,.11f},p.lamp*.5f,true);
      }
      break;
    case 1: // Silk span or loom. Cables are swept, tapered silk, with seed weights.
      for (int i=0; i<9; ++i) {
        const float offset = float(i)*.26f, zz = z-.48f*(i%3);
        seam(mesh, {{{x-7.0f,4.9f+offset,zz},.048f,.05f},{{x-3.7f,2.9f+offset,zz+.61f},.070f,.06f},
                    {{x+.7f,2.33f+offset,zz+.73f},.062f,.068f},{{x+5.9f,4.4f+offset*.58f,zz},.045f,.052f}},braid);
        if (i%2==1) bud(mesh,{x-3.f+float(i)*.72f,1.73f+offset,zz+.67f}, {.46f,.57f,.39f},bone);
      }
      break;
    case 2: // Molted protective shells salvaged as heat or sorting chambers.
      for (int i=0; i<5; ++i) {
        const V at{x+(float(i)-2.f)*1.79f,1.27f+.37f*(i%3),z-.27f*i};
        bud(mesh,at,{2.35f,3.32f,1.83f},bone*(1.f-.056f*i));
        for (int joint=0; joint<3; ++joint) {
          const float y = at.y+.63f-joint*.56f;
          seam(mesh, {{{at.x-.94f,y-.19f,at.z+.11f},.09f,.06f},
                      {{at.x+.08f,y+.19f,at.z+.84f},.12f,.08f},
                      {{at.x+.92f,y-.05f,at.z+.30f},.05f,.05f}},dark);
        }
      }
      break;
    case 3: // Stacked, backed cuticle fins, clear air channels between them.
      for (int i=0; i<8; ++i) {
        const V at{x+(float(i)-4.f)*.96f,.49f*float(i%3),z-.22f*i};
        const float height = form.arch*(.56f+grain(seed,i+9)*.37f);
        seam(mesh, {{at+V(-.12f,-2.f,0),.42f,.47f},{at+V(.16f,.43f,.33f),.49f,.45f},
                    {at+V(-.32f,height*.61f,.1f),.52f,.36f},
                    {at+V(.22f,height,-.56f),.08f,.09f}},bone);
        bud(mesh,at+V(.03f,height*.55f,.48f),{.28f,.63f,.22f},p.lamp*.62f,true);
      }
      break;
    case 4: // Root orchard with jointed, grape-sized nectar bladders.
      for (int i=-2; i<=2; ++i) {
        const float xx=x+i*2.51f, zz=z-.5f*std::abs(i);
        const float bend = .63f+grain(seed,i+4)*1.27f;
        seam(mesh, {{{xx,-2.7f,zz+.72f},.78f,.64f},{{xx-.47f,.32f,zz},.51f,.56f},
                    {{xx+bend,2.58f,zz+.29f},.34f,.26f},{{xx-bend*.32f,4.46f,zz-.7f},.12f,.24f},
                    {{xx-.76f,5.65f,zz-1.18f},.028f,.042f}},braid);
        for (int j=0; j<3; ++j) {
          const float yy=1.03f+float(j)*1.06f, dx=(j%2==0 ? -.96f : 1.56f);
          seam(mesh, {{{xx+.16f,yy-.35f,zz},.19f,.18f},{{xx+dx*.52f,yy+.18f,zz+.6f},.13f,.10f},
                      {{xx+dx,yy+.55f,zz+.32f},.026f,.046f}},braid);
          bud(mesh,{xx+dx,yy+.24f,zz+.53f},{.57f,.89f,.55f},p.lamp*.56f,true);
        }
      }
      break;
    case 5: // Suspended nectar bladders with separable keepers and anchors.
      for (int i=0; i<4; ++i) {
        const float xx = x+(float(i)-1.5f)*2.78f;
        const float yy = 1.24f+.63f*(i%2), zz = z-.66f*(i%2);
        for (const float dir : {-1.f,1.f})
          seam(mesh, {{{xx+dir*.92f,yy+.08f,zz+.1f},.22f,.39f},{{xx+dir*1.24f,yy+.80f,zz+.11f},.24f,.34f},
                      {{xx+dir*.81f,yy+1.54f,zz-.11f},.22f,.24f},{{xx+dir*.56f,yy+3.45f,zz-.18f},.10f,.18f}},braid);
        bud(mesh,{xx,yy,zz}, {2.6f,2.8f,1.2f},bone*.92f);
        bud(mesh,{xx,yy+.14f,zz+.57f}, {1.77f,1.95f,.81f},p.lamp*.58f,true);
      }
      break;
  }
}

void doorway(Sculpt& mesh, float x, float y, float dir, const Palette& p) {
  const float z = -1.53f;
  seam(mesh, {{{x-1.1f,y-.19f,z},.29f,.35f},{{x-1.03f,y+1.42f,z},.23f,.35f},
              {{x-.67f,y+2.44f,z-.12f},.17f,.28f},{{x+.18f,y+2.89f,z-.28f},.19f,.32f},
              {{x+.96f,y+2.28f,z-.09f},.21f,.35f},{{x+1.08f,y+.98f,z},.26f,.36f},
              {{x+1.16f,y-.19f,z},.31f,.42f}},p.shell);
  const V at{x+dir*.73f,y+1.44f,z+.40f};
  bud(mesh,at,{.37f,.65f,.29f},p.bed);
  bud(mesh,at+V(0,.09f,.15f),{.19f,.36f,.17f},p.lamp,true);
}

void pedestal(Sculpt& mesh, const Fixture& f, const Palette& p) {
  const float x = f.at.x, y = f.at.y;
  const float z = -.48f;
  if (f.action==Action::PressurePlate) {
    bud(mesh,{x,y+.02f,z+.23f},{.91f,.17f,.9f},p.shell);
    return;
  }
  const float width = f.action == Action::Ride ? .49f : .31f;
  seam(mesh, {{{x,y-.06f,z},width+.12f,.37f},{{x-.13f,y+.26f,z-.02f},width,.33f},
              {{x+.04f,y+.73f,z-.12f},width*.83f,.24f},
              {{x+.09f,y+.92f,z-.21f},width*.44f,.19f}},p.shell);
  if (f.action==Action::Crank || f.action==Action::Breaker || f.action==Action::Tune || f.action==Action::Fork)
    seam(mesh, {{{x+.08f,y+.45f,z+.10f},.085f,.091f},{{x+.39f,y+.48f,z+.12f},.11f,.09f},
                {{x+.47f,y+.73f,z+.16f},.088f,.098f},{{x+.36f,y+.89f,z+.24f},.09f,.11f}},p.vein);
  if (f.action==Action::Read || f.action==Action::Place || f.action==Action::Take)
    bud(mesh,{x-.20f,y+.70f,z+.16f},{.34f,.55f,.27f},p.vein);
  bud(mesh,{x-.04f,y+.59f,z+.22f},{.32f,.40f,.25f},p.bed);
  if (f.action==Action::Socket)
    seam(mesh, {{{x-.34f,y+.42f,z-.02f},.14f,.14f},{{x-.30f,y+1.08f,z+.02f},.11f,.16f},
                {{x+.12f,y+1.32f,z+.07f},.13f,.13f},{{x+.45f,y+.93f,z+.01f},.14f,.13f}},p.vein);
}

struct MovingDeck { Deck deck; Mesh mesh; };
struct LevelGeometry {
  std::string room_id, route;
  Mesh cave, devices, bulb, ripple, thread, teeth, floor_marker;
  std::vector<MovingDeck> moving;

  void clear() {
    for (auto* shape : {&cave, &devices, &bulb, &ripple, &thread, &teeth, &floor_marker})
      if (shape->vao) mesh_free(*shape);
    for (auto& part : moving) if (part.mesh.vao) mesh_free(part.mesh);
    moving.clear();
  }
};

void populate(LevelGeometry& level, const State& s, const Palette& p, const Profile& form) {
  const Room& room = s.current();
  const uint32_t seed = room_seed(room);
  level.clear();
  level.room_id = room.id;
  level.route = s.route;
  Sculpt cave, devices;
  strata(cave, room, p, seed);
  for (int i=-1; i<=5; ++i) {
    const float x = (room.width+4.f)*float(i)/5.f;
    const float ys = -.4f + grain(seed,i+8)*1.18f;
    shell_hall(cave,x,ys,-9.f-float(i%2)*1.6f,form,p,.89f+grain(seed,i+15)*.24f,false);
  }
  shell_hall(cave,room.width*.35f, -.20f,-3.9f,form,p,1.06f,true);
  shell_hall(cave,room.width*.82f, .19f,-4.2f,form,p,1.06f,true);
  district_landmark(cave,room,p,form,seed);
  for (size_t i=0; i<room.decks.size(); ++i) {
    const auto& authored = room.decks[i];
    if (authored.interval > 0) {
      Sculpt platform;
      deck(platform, authored, p, seed+uint32_t(i));
      level.moving.push_back({authored, platform.upload()});
    } else {
      deck(cave, authored, p, seed+uint32_t(i));
    }
  }
  const auto exit_y = room.decks.empty() ? 0.f : [&, end=room.width]{
    for (const auto& platform : room.decks)
      if (platform.end.x >= end-.05f && platform.interval==0) return platform.end.y;
    return 0.f;
  }();
  for (const float dir : {-1.f, 1.f})
    if (std::any_of(room.doors.begin(),room.doors.end(),[dir](const Door& d){return d.forward == (dir>0);}))
      doorway(cave,dir<0 ? .32f : room.width-.29f,dir<0 ? 0.f : exit_y,dir,p);

  for (const auto& f : room.fixtures) pedestal(devices,f,p);

  if (room.clamp_x > 0) {
    const float x = room.clamp_x, y = room.socket_y;
    seam(cave, {{{x,-1.62f,-.88f},.17f,.20f},{{x,-.75f,-.76f},.13f,.19f},
                {{x,.65f,-.76f},.13f,.19f},{{x,y+1.91f,-.76f},.16f,.25f}},p.vein);
    for (int i=0; i<9; ++i)
      bud(cave,{x,-1.49f+i*(y+3.23f)/8.f,-.55f},{.29f,.16f,.22f},p.lamp*.61f,true);
  }
  if (room.plate && s.on("checkpoints")) {
    bud(cave,{1.1f,.01f,-.27f},{1.23f,.15f,.85f},p.shell);
    bud(cave,{1.1f,.08f,-.25f},{.77f,.092f,.46f},p.lamp*.67f,true);
  }

  level.cave = cave.upload();
  level.devices = devices.upload();
  Sculpt light, ripple, thread, teeth, marker;
  bud(light,{0,0,0},{1,1,1},{1,1,1},true);
  bud(marker,{0,0,0},{1,.19f,.76f},{1,1,1},true);
  // A section of corrugated nectar with sloped ribs and closed front and back banks.
  for (int i=0; i<15; ++i) {
    const float u=float(i)/15.f, v=float(i+1)/15.f;
    const float a=grain(371,i)*.075f,b=grain(371,i+1)*.075f;
    ripple.quad({u,a,-.55f},{v,b,-.55f},{v,b+.02f,-.93f},{u,a+.02f,-.93f},{.85f,.91f,.94f});
    ripple.quad({u,a,-.55f},{u,a-.11f,-.27f},{v,b-.11f,-.27f},{v,b,-.55f},{.63f,.78f,.84f});
    ripple.quad({u,a-.11f,-.27f},{u,-3.f,-.31f},{v,-3.f,-.31f},{v,b-.11f,-.27f},{.31f,.48f,.57f});
    ripple.quad({u,a+.02f,-.93f},{v,b+.02f,-.93f},{v,-3.f,-1.13f},{u,-3.f,-1.13f},{.22f,.36f,.42f});
  }
  for (int i=0; i<7; ++i) {
    const float x = (i+.5f)/7.f;
    bud(teeth,{x,.35f,0},{.14f,.77f,.38f},{1,1,1},true);
  }
  seam(thread, {{{0,0,0},.013f,.029f},{{0,.17f,.30f},.034f,.042f},
                {{0,.62f,.68f},.030f,.040f},{{0,1,1},.012f,.019f}},C(1));
  level.bulb = light.upload();
  level.floor_marker = marker.upload();
  level.ripple = ripple.upload();
  level.thread = thread.upload();
  level.teeth = teeth.upload();
}

void instance(const Mesh& mesh, V at, V size, C color) {
  if (!mesh.vao) return;
  Material mat;
  mat.tint=color;
  mat.self_lit=.24f;
  const auto model = glm::scale(glm::translate(glm::mat4(1),at),size);
  ps1_draw(mesh,mat,model);
}

void strand(const Mesh& mesh, V start, V end, C color) {
  const V along = end-start;
  if (!mesh.vao || glm::dot(along,along) < 1e-6f) return;
  const V across=glm::normalize(glm::cross(along, V(0,0,1)));
  const glm::mat4 model(glm::vec4(across,0),glm::vec4(along,0),
                        glm::vec4(0,0,.10f,0),glm::vec4(start,1));
  Material mat;
  mat.tint=color;
  mat.self_lit=.73f;
  ps1_draw(mesh,mat,model);
}
} // namespace

void draw_level(const State& s) {
  static LevelGeometry level;
  const Room& room=s.current();
  const auto district=std::clamp(room.district-1,0,int(districts.size())-1);
  const auto& p=districts[district];
  if (room.id != level.room_id || s.route != level.route)
    populate(level,s,p,forms[district]);
  instance(level.cave,V(0),V(1),C(1));
  if (s.on("melee") || s.on("repair")) instance(level.devices,V(0),V(1),C(1));
  for (const auto& moving : level.moving)
    instance(moving.mesh,V(moving.deck.motion*travel(moving.deck,s.phase),0),V(1),C(1));

  constexpr C cool(.40f,.80f,.89f), danger(.99f,.33f,.17f);
  if (room.water_left < room.water_right && s.phase%180 < 124)
    instance(level.ripple,{room.water_left,room.socket_y+.85f,0},
             {room.water_right-room.water_left,1,1},glm::mix(p.lamp,cool,.71f));

  if (room.wind_left < room.wind_right && s.on("sail"))
    for (int i=0; i<6; ++i) {
      const float t = s.reduced_motion ? i/6.f : std::fmod(s.phase*.007f + i/6.f,1.f);
      const float x=glm::mix(room.wind_left,room.wind_right,t);
      strand(level.thread,{x,-.64f+i*.63f,-.47f},{x+.72f,-.16f+i*.63f,-.57f},cool*.70f);
    }

  if (s.on("enemies")) for (const auto& h : room.hazards) {
    const auto shift=hazard_shift(h,s.phase);
    const int state=s.phase%h.repeat;
    const auto a=h.low+shift, b=h.high+shift;
    const bool live=state>=h.tell && state<h.active;
    const C signal=live ? danger : state>=h.active ? cool*.58f : p.lamp*.89f;
    instance(level.teeth,{a.x,a.y,.12f},{b.x-a.x,(b.y-a.y)*(live ? 1.f : .38f),1},signal);
  }

  if (s.on("repair") || s.on("melee")) for (int i=0; i<int(room.fixtures.size()); ++i) {
    const auto& f=room.fixtures[i];
    const int phase=s.phase%162;
    const bool ready=!f.timed || (phase>=50 && phase<123);
    const bool active=i==s.objective;
    const C lamp=i<s.objective ? cool : active ? (ready ? p.lamp : danger) : p.vein*.51f;
    if (f.action==Action::PressurePlate)
      instance(level.floor_marker,{f.at.x,f.at.y+.09f,-.26f},{.64f,.27f,.62f},lamp);
    else
      instance(level.bulb,{f.at.x-.04f,f.at.y+.61f,-.14f},{.18f,.21f,.15f},lamp);
    if (active) {
      for (size_t point=0; point<f.surveys.size(); ++point) {
        const auto& at=f.surveys[point];
        instance(level.floor_marker,{at.x,at.y+.10f,.08f},{.68f,.75f,.68f},
                 point < 32 && (s.observations & (1u<<point)) ? cool : lamp);
      }
      for (const auto& at : f.alternative)
        instance(level.bulb,{at.x,at.y+.29f,-.18f},{.22f,.41f,.32f},lamp);
    }
  }

  if (s.enemy_health && room.threat>=Threat::Drum && s.enemy_cycle>=28 && s.enemy_cycle<80)
    instance(level.floor_marker,{s.lure_x,room.socket_y+.11f,.08f},
             {.91f,.60f,.81f},s.enemy_cycle>=55 ? danger : p.lamp);

  if (s.pull)
    strand(level.thread,{s.p.x,s.p.y+.52f,.07f},{room.socket_x,room.socket_y+.66f,-.18f},p.lamp);
}
} // namespace Floodworks
