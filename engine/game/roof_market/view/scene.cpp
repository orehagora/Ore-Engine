#include "view.h"

#include "log.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cctype>
#include <initializer_list>
#include <map>
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image.h>
#include <string_view>

namespace roof_market {
namespace {
using V = glm::vec3;
using M = glm::mat4;
constexpr float pi = 3.14159265f;
const M identity(1.f);
const V ivory{.84f,.89f,.72f}, ink{.025f,.032f,.065f}, gold{.91f,.62f,.19f};
const V blue{.17f,.29f,.66f}, copper{.65f,.31f,.14f}, red{.62f,.09f,.08f};

struct Palette { const char *sky, *distant, *stone, *roof, *lip, *metal; };
constexpr Palette palettes[] = {
  {"#0b3034","#112e34","#526d68","#255795","#acd9c3","#bb8141"},
  {"#66515c","#233640","#4e5541","#3c654f","#a9ac61","#c99439"},
  {"#3f3881","#262254","#444294","#205e80","#8da8cb","#a56ec2"},
  {"#3b6f78","#1d4351","#3a555e","#1d4f60","#79a6ac","#bc7b43"},
  {"#5b568b","#252b48","#55485d","#3c304d","#9690be","#a0473b"},
  {"#759dac","#365568","#608093","#376179","#c6e1e0","#ce9f9e"},
  {"#348e91","#153f41","#315450","#1c6566","#7cb09f","#857649"},
  {"#204c57","#0e2a34","#4a5552","#15577b","#709fa2","#cf8041"}
};

bool has(std::string_view text, std::string_view part) { return text.find(part) != text.npos; }
bool tagged(const CollisionShape& shape, std::string_view part) {
  return has(shape.kind,part) || has(shape.mask,part) || has(shape.id,part);
}
std::string field(const Json& row, const char* key) {
  const auto it = row.find(key);
  return it != row.end() && it->is_string() ? it->get<std::string>() : std::string{};
}
const Json& source_record(const Source& source) {
  for (const char* key : {"record","event","authored"}) {
    const auto it=source.data.find(key);
    if (it!=source.data.end() && it->is_object()) return *it;
  }
  return source.data;
}
std::optional<Bounds> stage_box(const Json& row, const char* key) {
  const auto it=row.find(key);
  if (it==row.end() || !it->is_array() || it->size()!=3) return {};
  Bounds bounds;
  for (int i=0;i<3;++i) {
    const auto& span=(*it)[i];
    if (!span.is_array() || span.size()!=2 || !span[0].is_number() || !span[1].is_number()) return {};
    bounds.min[i]=span[0].get<double>();
    bounds.max[i]=span[1].get<double>();
  }
  return bounds;
}
V camera_point(const Json& data,const char* name,V fallback,float origin) {
  const auto p=data.find(name);
  if (p==data.end() || !p->is_array() || p->size()!=3) return fallback;
  for (const auto& coordinate : *p) if (!coordinate.is_number()) return fallback;
  return {(*p)[0].get<float>()+origin,(*p)[1].get<float>(),(*p)[2].get<float>()};
}
M at(const M& parent, V xyz) { return glm::translate(parent,xyz); }
M turn(const M& parent, float angle, V axis) { return glm::rotate(parent,angle,axis); }

// A continuously differentiable knee for the frame limits and vertical dead zone.
float ease_above(float value, float edge, float width) {
  const float t=std::clamp((value-edge)/width,0.f,1.f);
  return edge+width*t*t*(2.f-t)+std::max(0.f,value-edge-width);
}

void triangle(std::vector<Vertex>& v, std::vector<uint32_t>& indices, V a, V b, V c,
              glm::vec2 uv_a={0,0}, glm::vec2 uv_b={0,0}, glm::vec2 uv_c={0,0}) {
  const V n = glm::cross(b-a,c-a);
  if (glm::dot(n,n) < 1e-10f) return;
  const V normal = glm::normalize(n);
  const auto first=static_cast<uint32_t>(v.size());
  indices.insert(indices.end(),{first,first+1,first+2});
  v.insert(v.end(),{{a,normal,uv_a},{b,normal,uv_b},{c,normal,uv_c}});
}
template<typename FaceUv>
Mesh cube_mesh(FaceUv uv) {
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  constexpr V p[] = {{-.5f,-.5f,-.5f},{.5f,-.5f,-.5f},{.5f,.5f,-.5f},{-.5f,.5f,-.5f},
                     {-.5f,-.5f,.5f},{.5f,-.5f,.5f},{.5f,.5f,.5f},{-.5f,.5f,.5f}};
  constexpr int faces[][4] = {{1,0,3,2},{4,5,6,7},{0,1,5,4},{7,6,2,3},{0,4,7,3},{5,1,2,6}};
  for (int face=0;face<6;++face) {
    const auto& f=faces[face];
    const auto a=uv(face,0,p[f[0]]), b=uv(face,1,p[f[1]]);
    const auto c=uv(face,2,p[f[2]]), d=uv(face,3,p[f[3]]);
    triangle(v,idx,p[f[0]],p[f[1]],p[f[2]],a,b,c);
    triangle(v,idx,p[f[0]],p[f[2]],p[f[3]],a,c,d);
  }
  return mesh_create(v,idx);
}
Mesh cube_mesh() {
  return cube_mesh([](int,int corner,V) {
    constexpr glm::vec2 uv[]={{0,1},{1,1},{1,0},{0,0}};
    return uv[corner];
  });
}
Mesh turned_mesh(const std::vector<glm::vec2>& rings, int sides, bool smooth=false) {
  std::vector<Vertex> v;
  std::vector<uint32_t> idx;
  const auto point = [&](size_t row, int col) {
    const float angle = 2*pi*col/sides;
    return V{rings[row].x*std::cos(angle),rings[row].y,rings[row].x*std::sin(angle)};
  };
  // Smooth the rounded parts at shared ring positions without changing their triangles.
  const auto normal = [&](size_t row, int col) {
    if (row==0) return V{0,-1,0};
    if (row+1==rings.size()) return V{0,1,0};
    const auto before=glm::normalize(rings[row]-rings[row-1]);
    const auto after=glm::normalize(rings[row+1]-rings[row]);
    const auto tangent=glm::normalize(before+after);
    const float angle=2*pi*(col%sides)/sides;
    return V{tangent.y*std::cos(angle),-tangent.x,tangent.y*std::sin(angle)};
  };
  const auto face = [&](V a,V b,V c,V na,V nb,V nc) {
    const auto first=v.size();
    triangle(v,idx,a,b,c);
    if (v.size()!=first) {
      v[first].nrm=na;
      v[first+1].nrm=nb;
      v[first+2].nrm=nc;
    }
  };
  for (size_t row=1; row<rings.size(); ++row) {
    for (int i=0; i<sides; ++i) {
      const V a=point(row-1,i), b=point(row,i), c=point(row,i+1), d=point(row-1,i+1);
      if (smooth) {
        const V na=normal(row-1,i), nb=normal(row,i);
        const V nc=normal(row,i+1), nd=normal(row-1,i+1);
        face(a,b,c,na,nb,nc);
        face(a,c,d,na,nc,nd);
      } else {
        triangle(v,idx,a,b,c);
        triangle(v,idx,a,c,d);
      }
    }
  }
  return mesh_create(v,idx);
}

struct MasonryCourse { float y, center, half_width, half_depth; };

// Trace the stepped elevation and chamfered returns as one closed shell.
Mesh masonry_shell(std::initializer_list<MasonryCourse> courses) {
  std::vector<Vertex> vertices;
  std::vector<uint32_t> indices;
  const auto outline=[](const MasonryCourse& c) {
    const float x=c.half_width, z=c.half_depth;
    return std::array<V,8>{{
      {c.center-.77f*x,c.y,z},{c.center+.77f*x,c.y,z},
      {c.center+x,c.y,.70f*z},{c.center+x,c.y,-.70f*z},
      {c.center+.77f*x,c.y,-z},{c.center-.77f*x,c.y,-z},
      {c.center-x,c.y,-.70f*z},{c.center-x,c.y,.70f*z}
    }};
  };
  auto lower=outline(*courses.begin());
  for (std::size_t i=1;i+1<lower.size();++i)
    triangle(vertices,indices,lower[0],lower[i+1],lower[i]);
  for (auto course=courses.begin()+1;course!=courses.end();++course) {
    const auto upper=outline(*course);
    for (std::size_t i=0;i<lower.size();++i) {
      const auto j=(i+1)%lower.size();
      triangle(vertices,indices,lower[i],lower[j],upper[j],{0,1},{1,1},{1,0});
      triangle(vertices,indices,lower[i],upper[j],upper[i],{0,1},{1,0},{0,0});
    }
    lower=upper;
  }
  for (std::size_t i=1;i+1<lower.size();++i)
    triangle(vertices,indices,lower[0],lower[i],lower[i+1],{0,1},{1,1},{1,0});
  return mesh_create(vertices,indices);
}

// These top-left-origin interior crops are recorded in lock/assets/surfaces.json.
// The source sheets stay on disk. Only their selected pixels are uploaded.
using ImagePixels=std::unique_ptr<stbi_uc,decltype(&stbi_image_free)>;
GLuint surface_crop(const char* path,int x,int y,int width,int height) {
  int source_width=0,source_height=0;
  ImagePixels source(stbi_load(res_path(path).c_str(),&source_width,&source_height,nullptr,4),
                     stbi_image_free);
  if (!source || x+width>source_width || y+height>source_height) return 0;
  std::vector<uint8_t> rgba(size_t(width)*height*4);
  for (int row=0;row<height;++row) {
    const auto count=size_t(width)*4;
    const auto offset=(size_t(y+row)*source_width+x)*4;
    std::copy_n(source.get()+offset,count,rgba.data()+row*count);
  }
  return texture_create(rgba.data(),width,height);
}

// The measured 1-1-B fit maps each full shelf independently to the original
// Picture Maker front. Keeping the source between the measured interiors retains the
// original seams and transitions between the glaze, graphite joint and body.
struct JadeShelf {
  static constexpr int width=256, height=64, pad=8;
  static constexpr int top=278, bottom=316;
  int left, right;
  GLuint texture=0;
  std::map<std::array<float,6>,Mesh> boxes;

  void load() {
    if (texture) return;
    int w=0,h=0;
    ImagePixels source(stbi_load(res_path("res://work/ore-build-170802/art/room-1-1-B.png").c_str(),
                                &w,&h,nullptr,4),stbi_image_free);
    if (!source || w!=640 || h!=480) return;
    std::vector<uint8_t> rgba(width*height*4);
    for (int y=0;y<height;++y) {
      // Extend the measured outer guard using adjoining pixels. This keeps
      // the skyline and the snail above the east lip out of the shelf paint.
      const int sy=std::clamp(top+y-pad,281,313);
      for (int x=0;x<width;++x) {
        const int sx=std::clamp(left+x-pad,left+3,right-4);
        std::copy_n(source.get()+(sy*w+sx)*4,4,rgba.data()+(y*width+x)*4);
      }
    }
    texture=texture_create(rgba.data(),width,height);
  }

  const Mesh& mesh(V position,V dimensions,V shelf_size) {
    const std::array<float,6> key{
      position.x,position.y,position.z,dimensions.x,dimensions.y,dimensions.z
    };
    auto [entry,created]=boxes.try_emplace(key);
    if (created) entry->second=cube_mesh([&](int face,int,V corner) {
      const V point=position+corner*dimensions;
      const float across=std::clamp(point.x/shelf_size.x+.5f,0.f,1.f);
      const float depth=std::clamp(.5f-point.z/shelf_size.z,0.f,1.f);
      const float down=std::clamp(-point.y/shelf_size.y,0.f,1.f);
      float x=across*(right-left);
      float y=top+down*(bottom-top);
      // The back stays in shelf coordinates. Returns sample inward into
      // the same ceramic bands without wrapping past the crop boundaries.
      if (face==4 || face==5)
        x=std::clamp(x+(face==4?1.f:-1.f)*depth*8.f,0.f,float(right-left));
      // Continue glaze across the contact surface and body across the foot.
      // Recessed horizontal faces carry the adjoining course at their height.
      if (face==3 && down==0.f) y=291.5f-depth*10.f;
      if (face==2 && down==1.f) y=313.5f-depth*12.f;
      // stb rows are uploaded in memory order. V increases down the PNG.
      return glm::vec2{(pad+x)/width,(pad+y-top)/height};
    });
    return entry->second;
  }
};
} // namespace

JointPose animate_pose(const ViewSnapshot& snap, const Pose& pose) {
  const float t = static_cast<float>(snap.tick % 7200) / ticks_per_second;
  const float speed = static_cast<float>(std::abs(pose.velocity.x));
  const float motion = std::clamp(speed/3.f,0.f,1.f);
  JointPose p;
  p.stride = .75f*motion*std::sin(16*t);
  p.wing = .32f+.55f*std::sin(18*t);
  p.tail = .36f*std::sin(12*t);
  p.lean = motion*.15f;
  p.attack = has(pose.phase,"tell") ? -.27f :
    has(pose.phase,"emit") || has(pose.phase,"burst") || has(pose.phase,"flame") || pose.phase=="arc" ? .28f : 0.f;
  if (has(pose.phase,"recover")) p.attack = .09f;
  return p;
}

::View view_camera(const CampaignSpec& spec, const ViewSnapshot& snap, CameraMode mode) {
  const auto cell = spec.cells.find(snap.cell);
  const auto stage = std::find_if(spec.stages.begin(),spec.stages.end(),[&](const Stage& s){return s.id==snap.stage;});
  const int world = stage==spec.stages.end() ? 1 : std::clamp(stage->world,1,8);
  V target(snap.camera.target), eye(snap.camera.eye);
  if (glm::length(eye-target)<.01f) {
    target=V(snap.courier.position)+V{0,2,0};
    eye=target+V{0,0,30};
  }
  float span=snap.camera.span.x>0 ? float(snap.camera.span.x*.5) : 12.f;
  float vertical=snap.camera.span.y>0 ? float(snap.camera.span.y*.5) : span*.75f;
  if (mode==CameraMode::Gameplay) {
    span=7.f;
    vertical=span*float(viewport_height)/float(viewport_width);
    const V feet(snap.courier.position);
    const float speed=std::clamp(float(snap.courier.velocity.x)/7.5f,-1.f,1.f);
    const float lead=.80f*speed*std::abs(speed);
    float follow=feet.x;
    if (cell!=spec.cells.end()) {
      float low=float(cell->second.bounds.min.x), high=float(cell->second.bounds.max.x);
      for (const auto& [id, peer] : spec.cells) {
        if (peer.stage!=snap.stage || peer.chart!=cell->second.chart) continue;
        low=std::min(low,float(peer.bounds.min.x));
        high=std::max(high,float(peer.bounds.max.x));
      }
      if (spec.enabled("side.cam.no_back")) {
        // The legacy snapshot holds its high-water reading inside a 24 m frame.
        // Below its left clamp, current feet are the only usable position sample.
        const float t=std::clamp(target.x-(low+12.f),0.f,1.f);
        follow+=t*t*(3.f-2.f*t)*std::clamp(target.x-feet.x,0.f,2.f);
      }
      // Preserve scenery beyond the chart ends to give entry and exit breathing room.
      const float left=low+1.35f, right=std::max(left,high-4.65f);
      follow=-ease_above(-ease_above(follow+2.2f+lead,left,.75f),-right,.75f);
    } else {
      follow+=2.2f+lead;
    }
    const float delta=feet.y+1.05f-target.y;
    const float lift=std::copysign(ease_above(std::abs(delta),.65f,.90f)-.65f,delta);
    target={follow,target.y+.2f+.8f*lift,0};
    eye=target+V{0,0,30};
  } else if (cell!=spec.cells.end()) {
    const auto& b=cell->second.bounds;
    target={static_cast<float>((b.min.x+b.max.x)*.5),1,0};
    span=std::max(18.f,static_cast<float>((b.max.x-b.min.x+4)*.5));
    eye=target+(mode==CameraMode::InspectCell ? V{12,9,30} : V{0,0,30});
    vertical=span*.75f;
    const auto record=cell->second.data.find("cameras");
    if (record!=cell->second.data.end()) {
      const bool oblique=mode==CameraMode::InspectCell;
      const float origin=float(cell->second.origin_x);
      target=camera_point(*record,oblique?"proposed_inspection_target_xyz":"match_target_xyz",target,origin);
      eye=camera_point(*record,oblique?"proposed_inspection_eye_xyz":"match_eye_xyz",eye,origin);
      const auto wh=record->find("span_wh");
      if (wh!=record->end() && wh->is_array() && wh->size()==2 && (*wh)[0].is_number() && (*wh)[1].is_number()) {
        span=(*wh)[0].get<float>()*.5f;
        vertical=(*wh)[1].get<float>()*.5f;
      }
    }
  }
  ::View view;
  view.w=viewport_width;
  view.h=viewport_height;
  view.sky=hex_colour(palettes[world-1].sky);
  view.ambient={.66f,.69f,.73f};
  view.sun=glm::normalize(V{-.35f,.75f,.54f});
  const V forward=glm::normalize(target-eye);
  const V up=std::abs(forward.y)>.995f ? V{0,0,1} : V{0,1,0};
  view.view=glm::lookAt(eye,target,up);
  view.proj=glm::ortho(-span,span,-vertical,vertical,.05f,200.f);
  view.snap_off=true;
  return view;
}

struct NativeScene::Geometry {
  Mesh box=cube_mesh();
  Mesh round=turned_mesh({{0,-.5f},{.29f,-.41f},{.45f,-.22f},{.5f,0},{.45f,.22f},{.29f,.41f},{0,.5f}},12,true);
  Mesh rim=turned_mesh({{0,-.5f},{.46f,-.5f},{.5f,-.28f},{.5f,.28f},{.46f,.5f},{0,.5f}},12);
  Mesh spike=turned_mesh({{0,-.5f},{.5f,-.5f},{.33f,-.16f},{0,.5f}},8);
  Mesh bell=turned_mesh({{0,-.5f},{.5f,-.5f},{.49f,-.35f},{.31f,-.2f},{.25f,.24f},{.1f,.5f},{0,.5f}},12);
  Mesh quarry_pier=masonry_shell({
    {-.5f,-.06f,.48f,.47f},{-.23f,-.10f,.49f,.46f},{-.16f,-.08f,.41f,.42f},
    {.15f,.01f,.38f,.34f},{.20f,.05f,.28f,.30f},{.39f,.07f,.28f,.28f},
    {.45f,.05f,.35f,.34f},{.50f,.05f,.35f,.34f}
  });
  Mesh frost_keep=masonry_shell({
    {-.50f,.08f,.49f,.48f},{-.34f,.06f,.46f,.43f},{-.29f,.04f,.37f,.35f},
    {.20f,.01f,.36f,.35f},{.25f,0,.43f,.44f},{.30f,0,.43f,.44f},
    {.34f,-.03f,.30f,.32f},{.42f,-.04f,.28f,.31f},{.50f,-.08f,.19f,.23f}
  });
  Mesh duct_tower=masonry_shell({
    {-.50f,0,.50f,.48f},{-.42f,0,.50f,.48f},{-.36f,0,.37f,.34f},
    {.15f,-.025f,.31f,.32f},{.35f,-.03f,.29f,.31f},{.37f,-.03f,.47f,.47f},
    {.43f,-.03f,.47f,.47f},{.50f,-.03f,.34f,.36f}
  });
  GLuint white=[] {const uint8_t pixel[]{255,255,255,255};return texture_create(pixel,1,1);}();
  GLuint indigo=surface_crop("res://work/ore-build-170802/ledge.png",277,212,45,14);
  GLuint timber=surface_crop("res://work/ore-build-170802/lift.png",121,196,45,22);
  GLuint roof_glaze=surface_crop("res://work/ore-build-170802/kiln.png",201,98,27,27);
  mutable std::array<JadeShelf,2> jade{{{36,229},{418,602}}};
  mutable std::map<std::array<float,4>,Mesh> surface_boxes;
  ~Geometry() {
    for (Mesh* mesh : {&box,&round,&rim,&spike,&bell,&quarry_pier,&frost_keep,&duct_tower}) mesh_free(*mesh);
    for (auto& entry : surface_boxes) mesh_free(entry.second);
    for (GLuint tex : {white,indigo,timber,roof_glaze}) if (tex) texture_free(tex);
    for (auto& shelf : jade) {
      for (auto& entry : shelf.boxes) mesh_free(entry.second);
      if (shelf.texture) texture_free(shelf.texture);
    }
  }
  void model(const Mesh& mesh, const M& matrix, V tint, float light, GLuint tex) const {
    if (!ps1_visible(mesh.bounds,matrix)) return;
    Material material;
    material.tex=tex ? tex : white;
    material.tint=tint;
    material.self_lit=light;
    material.unsnapped=true;
    ps1_draw(mesh,material,matrix);
  }
  void part(const Mesh& mesh,const M& parent,V position,V dimensions,V tint,float light=.16f,
            GLuint tex=0) const {
    const M matrix=glm::scale(at(parent,position),dimensions);
    if (&mesh!=&box || !tex) {
      model(mesh,matrix,tint,light,tex);
      return;
    }
    if (!ps1_visible(box.bounds,matrix)) return;
    // Fit the existing interior crop to the face's aspect. Thin returns sample
    // a narrow band of the same crop instead of squeezing the entire image.
    const glm::vec2 pixels=tex==indigo ? glm::vec2{45,14} :
                           tex==timber ? glm::vec2{45,22} : glm::vec2{27,27};
    const float aspect=pixels.x/pixels.y;
    const std::array<float,4> key{
      dimensions.x/dimensions.y,dimensions.x/dimensions.z,dimensions.z/dimensions.y,aspect
    };
    auto [entry,created]=surface_boxes.try_emplace(key);
    if (created) entry->second=cube_mesh([&](int face,int corner,V) {
      constexpr glm::vec2 uv[]={{0,1},{1,1},{1,0},{0,0}};
      const float ratio=key[face<2?0:face<4?1:2]/aspect;
      const glm::vec2 half_pixel=.5f/pixels;
      const glm::vec2 span=glm::min(glm::vec2{ratio,1.f/ratio},glm::vec2(1.f)-2.f*half_pixel);
      return glm::vec2(.5f)+(uv[corner]-glm::vec2(.5f))*span;
    });
    model(entry->second,matrix,tint,light,tex);
  }
  void link(const Mesh& mesh, const M& parent, V start, V end, float width, V color) const {
    const V d=end-start;
    const float length=glm::length(d);
    if (length<.0001f) return;
    const V y=d/length;
    const V x=glm::normalize(glm::cross(y,std::abs(y.z)>.95f ? V{1,0,0} : V{0,0,1}));
    const V z=glm::cross(x,y);
    M local(1);
    local[0]=glm::vec4(x,0);
    local[1]=glm::vec4(y,0);
    local[2]=glm::vec4(z,0);
    local[3]=glm::vec4((start+end)*.5f,1);
    part(mesh,parent*local,{0,0,0},{width,length,width},color);
  }
  static constexpr V market_lantern(float side) { return {side*1.36f,-.50f,1.01f}; }
  void lantern(const M& root,float size) const {
    const M m=glm::scale(root,V(size));
    part(rim,m,{0,0,0},{.20f,.25f,.20f},{1,.79f,.30f},.98f);
    for (float y : {-.14f,.14f}) part(rim,m,{0,y,0},{.24f,.044f,.24f},{.92f,.64f,.24f},.25f);
    for (int i=0;i<6;++i) {
      const float a=i*pi/3;
      part(box,m,{.102f*std::cos(a),0,.102f*std::sin(a)},{.018f,.28f,.018f},copper);
    }
  }
  void courier(const ViewSnapshot& snap) const {
    const Pose& pose=snap.courier;
    if (!pose.visible) return;
    auto a=animate_pose(snap,pose);
    M root=at(identity,V(pose.position));
    if (pose.facing<0) root=turn(root,pi,{0,1,0});
    const bool grown=snap.form!=Form::Base;
    if (has(snap.presentation_phase,"death")) {
      const float t=std::min(80.f,float(snap.screen_ticks))/120.f;
      root=at(root,{0,5.3f*t-11.f*t*t,0});
      root=turn(root,std::min(pi*.5f,t*3.f),{0,0,1});
    }
    root=glm::scale(root,{grown?1.26f:1.f,snap.motion==Motion::Crouch?.86f:grown?1.475f:1.f,grown?1.1f:1.f});
    const bool wet=snap.motion==Motion::Wet, climb=snap.motion==Motion::Climb;
    if (wet || climb) a.stride=std::sin(static_cast<float>(snap.tick%120)*pi/30)*.50f;
    if (snap.motion==Motion::Air) a.stride=.24f;
    const M body=turn(at(root,{0,.42f,0}),wet?-.32f:-a.lean,{0,0,1});
    // Highlight the porcelain and let the lower body retain its warmer shadow.
    const V porcelain{.91f,.95f,.79f};
    // The session publishes the star cue while the existing invincibility timer is active.
    const bool invincible=snap.music=="star";
    const float pulse=invincible
      ? .5f-.5f*std::cos(2.f*pi*float(snap.tick%96)/96.f) : 0.f;
    const float warmth=invincible ? .24f+.20f*pulse : 0.f;
    const float glow=invincible ? .24f+.38f*pulse : 0.f;
    const V glaze=glm::mix(porcelain,V{1.f,.76f,.36f},warmth);
    part(round,body,{0,0,0},{.38f,.46f,.39f},glaze*V{.82f,.85f,.74f},.03f+glow);
    part(round,body,{.045f,.29f,0},{.40f,.34f,.41f},glaze,.025f+glow);
    part(rim,body,{.025f,.15f,0},{.43f,.09f,.43f},{.80f,.16f,.105f},.035f);
    part(round,turn(at(body,{-.18f,.15f,0}),a.tail,{0,0,1}),{-.12f,0,0},{.28f,.063f,.10f},red*1.22f,.04f);
    for (float side : {-1.f,1.f}) {
      const M hip=turn(at(root,{0,.26f,side*.122f}),side*a.stride,{0,0,1});
      link(rim,hip,{0,0,0},{0,-.16f,0},.055f,copper);
      part(round,hip,{.04f,-.177f,0},{.23f,.16f,.15f},V{.21f,.37f,.83f},.035f);
      part(rim,body,{.190f,.30f,side*.152f},{.077f,.093f,.072f},ink);
      const V stem{.01f,.42f,side*.09f}, knee{0,.53f,side*.13f}, tip{-.06f,.59f,side*.19f};
      link(rim,body,stem,knee,.037f,gold);
      link(rim,body,knee,tip,.037f,gold);
      part(round,body,tip,{.075f,.061f,.065f},V{.98f,.74f,.31f},.04f);
      const M wing=turn(at(body,{-.11f,.03f,side*.105f}),side*(a.wing*.55f+.4f),{0,1,0});
      part(round,turn(wing,.46f,{0,0,1}),{-.17f,-.071f,side*.045f},{.355f,.18f,.044f},V{.70f,.82f,.66f},.03f);
    }
    part(round,body,{.231f,.246f,0},{.078f,.068f,.079f},V{.96f,.69f,.24f},.035f);
    part(round,body,{-.20f,-.076f,0},{.15f,.32f,.16f},gold,.035f);
    const M mount=turn(at(body,{.233f,.22f,0}),-.2f*a.stride,{0,0,1});
    link(rim,mount,{0,0,0},{0,-.215f,0},.012f,gold);
    lantern(at(mount,{0,-.26f,0}),snap.form==Form::Ranged?.88f:.68f);
  }
  void snail(const M& root, const JointPose& a, bool wings, bool immune, bool shell_only, bool flier) const {
    const M m=flier ? glm::scale(at(root,{0,-.15f,0}),{.65f,.44f,.58f}) : root;
    const V carapace=immune ? V{.17f,.23f,.38f} : V{.25f,.39f,.84f};
    const V ridge=immune ? V{.70f,.51f,.28f} : V{.42f,.53f,.97f};
    const V mantle=immune ? V{.12f,.18f,.31f} : V{.20f,.34f,.70f};
    part(round,m,{-.08f,shell_only?.28f:.39f,0},{.74f,.62f,.61f},carapace,.035f);
    for (float side : {-1.f,1.f}) {
      const M shell=at(m,{-.13f,shell_only?.28f:.39f,side*.19f});
      V prev{.014f,0,side*.126f};
      for (int i=1;i<=26;++i) {
        const float theta=i*.43f,r=.008f+i*.0074f;
        const V p{r*std::cos(theta),r*std::sin(theta),side*(.129f-r*.39f)};
        link(rim,shell,prev,p,.027f,ridge);
        part(round,shell,p,{.026f,.026f,.026f},ridge*.91f,.045f);
        prev=p;
      }
    }
    if (shell_only) return;
    part(round,m,{.015f,.105f,0},{.92f,.19f,.54f},mantle*.83f,.05f);
    part(round,m,{.29f,.20f,0},{.35f,.29f,.36f},mantle,.065f);
    for (float side : {-1.f,1.f}) {
      const V tip{.42f,.55f,side*.15f};
      link(rim,m,{.28f,.22f,side*.10f},tip,.052f,mantle*1.33f);
      part(round,m,tip,{.123f,.125f,.123f},immune?gold:V{.94f,.94f,.83f},.085f);
      part(round,m,tip+V{.048f,.01f,side*.031f},{.045f,.058f,.060f},immune?V{1.f,.64f,.20f}:ink,.13f);
      if (!wings) continue;
      const M hinge=turn(at(m,{-.08f,.22f,side*.23f}),side*a.wing,{1,0,0});
      for (int rib=0;rib<7;++rib) {
        const float angle=.12f+rib*.19f;
        const M fan=turn(hinge,angle,{0,0,1});
        const float length=.65f+rib*.045f;
        const V feather=glm::mix(V{.79f,.77f,.64f},V{.96f,.94f,.81f},float(rib)/6.f);
        part(round,fan,{-length*.41f,length*.37f,side*.037f},{length,.16f,.065f},feather,.045f);
        link(rim,fan,{0,0,0},{-length*.72f,length*.37f,side*.039f},.020f,V{.71f,.67f,.53f});
      }
    }
  }
  void swimmer(const M& m,const JointPose& a,const std::string& kind) const {
    const bool line=has(kind,"line"), emerging=has(kind,"emerg");
    const V body=line?V{.77f,.16f,.13f}:emerging?V{.30f,.68f,.38f}:V{.22f,.37f,.75f};
    const V fins=emerging?V{.95f,.77f,.30f}:V{.81f,.48f,.27f};
    const V eye_rim=emerging?ink:line?V{.84f,.69f,.44f}:ivory;
    const V eye_center=line?V{.94f,.89f,.72f}:emerging?ivory:ink;
    part(round,m,{0,0,0},{.88f,.55f,.57f},body,.045f);
    part(round,m,{.27f,-.083f,0},{.40f,.34f,.45f},line?V{.94f,.30f,.23f}:ivory,.055f);
    const M tail=turn(at(m,{-.39f,0,0}),a.tail,{0,1,0});
    part(round,tail,{-.18f,0,0},{.34f,.52f,.085f},line?V{.60f,.44f,.21f}:fins*.86f,.04f);
    for (float s : {-1.f,1.f}) {
      part(round,m,{.30f,.081f,s*.213f},{.095f,.095f,.062f},eye_rim,.11f);
      part(round,m,{.317f,.088f,s*.242f},{.051f,.055f,.033f},eye_center,.16f);
      const M fin=turn(at(m,{-.03f,-.04f,s*.21f}),s*a.tail,{1,0,0});
      part(round,fin,{-.13f,-.05f,s*.094f},{.40f,.065f,.26f},fins,.04f);
      if (line) for (int i=0;i<4;++i)
        part(round,m,{-.24f+i*.13f,.04f,s*.263f},{.13f,.17f,.045f},V{.97f,.28f,.21f}*(1.f-i*.045f),.03f);
    }
  }
  void walker(const M& m,const JointPose& a,const std::string& kind) const {
    const bool spiked=has(kind,"spik"), arc=has(kind,"arc");
    const V shell=spiked?V{.79f,.11f,.13f}:arc?V{.23f,.31f,.73f}:V{.94f,.70f,.25f};
    const V navy{.14f,.19f,.37f};
    part(round,m,{-.08f,.34f,0},{.64f,.46f,.53f},shell,.035f);
    part(round,m,{.18f,.37f,0},{.40f,.38f,.45f},arc?ivory:spiked?shell*.86f:navy,.045f);
    for (float side : {-1.f,1.f}) {
      const M leg=turn(at(m,{0,.18f,side*.18f}),side*a.stride,{0,0,1});
      part(round,leg,{.06f,-.11f,0},{.25f,.14f,.15f},arc||spiked?V{.24f,.36f,.76f}:navy*.87f,.05f);
      part(round,m,{.32f,.43f,side*.174f},{.066f,.083f,.058f},arc||spiked?ink:ivory);
      if (arc || spiked) part(round,m,{.339f,.445f,side*.192f},{.028f,.038f,.036f},ivory);
      else {
        const V tip{.22f,.66f,side*.23f}, kink{.18f,.623f,side*.13f};
        link(rim,m,{.17f,.51f,side*.05f},kink,.027f,gold);
        link(rim,m,kink,tip,.021f,gold);
        for (int j=0;j<3;++j) {
          const M leg_joint=turn(at(m,{.10f-j*.19f,.23f,side*.18f}),side*a.stride*(j==1?-1.f:1.f),{0,0,1});
          link(rim,leg_joint,{0,0,0},{-.03f,-.07f,side*.12f},.082f,navy*1.33f);
          link(rim,leg_joint,{-.03f,-.07f,side*.12f},{.04f,-.219f,side*.16f},.049f,navy);
        }
      }
      if (arc) part(round,turn(at(m,{.01f,.32f,side*.2f}),a.attack,{0,0,1}),{.16f,.03f,0},{.32f,.105f,.13f},V{.36f,.46f,.91f},.07f);
      if (spiked) for (int i=0;i<3;++i) part(spike,m,{-.21f+.15f*i,.62f,side*.14f},{.14f,.22f,.14f},V{.96f,.88f,.72f},.065f);
    }
    if (arc) {
      part(rim,m,{.14f,.62f,0},{.37f,.08f,.39f},V{.90f,.67f,.30f},.04f);
      link(rim,m,{.14f,.63f,0},{.07f,.81f,0},.045f,copper);
      part(round,m,{.05f,.82f,0},{.095f,.076f,.085f},V{1.f,.78f,.36f},.045f);
    }
  }
  void guardian(const M& m,const JointPose& a, V metal) const {
    const V glaze{.28f,.39f,.82f};
    const V mane=glm::mix(metal,V{.78f,.42f,.29f},.55f);
    part(round,m,{-.31f,.71f,0},{1.34f,1.19f,.94f},glaze,.035f);
    for (float s : {-1.f,1.f}) {
      part(round,m,{-.45f,.23f,s*.31f},{.52f,.44f,.34f},glaze*.78f,.035f);
      part(round,m,{.36f,.23f,s*.31f},{.53f,.44f,.34f},glaze*1.12f,.045f);
      for (int i=0;i<3;++i) part(spike,turn(m,-pi/2,{0,0,1}),{-.12f,.58f,s*.31f+(i-1)*.09f},{.082f,.22f,.082f},ivory);
    }
    const M head=turn(at(m,{.36f,.99f,0}),a.attack,{0,0,1});
    part(round,head,{-.13f,0,0},{.60f,1.02f,.98f},mane*.71f,.025f);
    for (int i=0;i<11;++i) {
      const M curl=turn(head,i*2*pi/11,{1,0,0});
      part(round,turn(curl,.30f,{0,0,1}),{-.25f,.43f,0},{.51f,.21f,.25f},mane*(i%2?.92f:1.21f),.04f);
    }
    link(round,m,{-.83f,.59f,0},{-1.10f,.66f,.09f*std::sin(a.tail*5)},.17f,blue);
    part(round,head,{.19f,.01f,0},{.76f,.74f,.78f},glaze*1.14f,.045f);
    part(round,head,{.45f,-.17f,0},{.43f,.22f,.55f},V{.12f,.16f,.30f},.06f);
    for (float side : {-1.f,1.f}) {
      part(round,head,{.39f,.15f,side*.335f},{.13f,.15f,.11f},V{1.f,.79f,.34f},.20f);
      part(spike,head,{.06f,.45f,side*.35f},{.16f,.36f,.16f},ivory);
    }
    part(bell,turn(head,a.tail*.2f,{0,0,1}),{.29f,-.53f,0},{.29f,.35f,.29f},V{.98f,.73f,.29f},.03f);
  }
  void flying(const M& m,const JointPose& a,bool dart) const {
    part(round,m,{-.14f,0,0},{.62f,.37f,.41f},V{.22f,.32f,.77f},.035f);
    part(round,m,{.22f,.03f,0},{.43f,.29f,.32f},V{.89f,.94f,.81f},.055f);
    part(round,m,{.01f,.22f,0},{.29f,.16f,.14f},dart?red*1.24f:copper*1.22f,.045f);
    if (!dart) part(round,m,{0,-.27f,0},{.28f,.26f,.30f},V{.82f,.19f,.15f},.05f);
    for (float s : {-1.f,1.f}) {
      const M wing=turn(at(m,{-.07f,0,s*.15f}),s*a.wing,{1,0,0});
      part(round,wing,{-.12f,0,s*.23f},{.48f,.08f,.54f},dart?V{.98f,.72f,.30f}:V{.36f,.45f,.96f},.04f);
      if (!dart) part(round,m,{.35f,.09f,s*.133f},{.055f,.075f,.066f},V{1.f,.79f,.36f},.13f);
    }
  }
  enum class DeckFinish { Ordinary, WestStop, JadeJoin };

  static Mesh pickup_disc_mesh() {
    // Reuse the rim profile and 12-sided silhouette with object-space face UVs.
    constexpr glm::vec2 profile[]={{0,-.5f},{.46f,-.5f},{.5f,-.28f},
                                  {.5f,.28f},{.46f,.5f},{0,.5f}};
    constexpr int sides=12;
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    const auto point=[](glm::vec2 ring,int facet) {
      const float angle=2*pi*facet/sides;
      return V{ring.x*std::cos(angle),ring.y,ring.x*std::sin(angle)};
    };
    const auto uv=[](V p) { return glm::vec2{.5f+p.x,.5f+p.z}; };
    for (int row=1;row<6;++row) {
      for (int i=0;i<sides;++i) {
        const V a=point(profile[row-1],i), b=point(profile[row],i);
        const V c=point(profile[row],i+1), d=point(profile[row-1],i+1);
        const auto first=vertices.size();
        triangle(vertices,indices,a,b,c,uv(a),uv(b),uv(c));
        triangle(vertices,indices,a,c,d,uv(a),uv(c),uv(d));
        if (row==1 || row==5) continue;
        // Keep the copper shoulder brightest at the upper-left glancing facets.
        const float angle=2*pi*(i+.5f)/sides;
        const float glint=std::max(0.f,-.46f*std::cos(angle)-.88f*std::sin(angle));
        const auto shade=static_cast<uint8_t>(179.f+76.f*glint*glint);
        for (size_t v=first;v<vertices.size();++v) {
          vertices[v].col[0]=shade;
          vertices[v].col[1]=shade;
          vertices[v].col[2]=shade;
        }
      }
    }
    return mesh_create(vertices,indices);
  }

  struct SurfacePaint {
    GLuint timber_course=surface_crop("res://work/ore-build-170802/lift.png",103,178,231,55);
    GLuint jade_course=surface_crop("res://work/ore-build-170802/lift.png",150,86,65,53);
    GLuint stone_course=surface_crop("res://work/ore-build-170802/ledge.png",268,193,84,55);
    GLuint brass=surface_crop("res://work/ore-build-170802/disc.png",139,59,218,218);
    Mesh disc=pickup_disc_mesh();

    ~SurfacePaint() {
      mesh_free(disc);
      for (GLuint tex : {timber_course,jade_course,stone_course,brass})
        if (tex) texture_free(tex);
    }
  };
  SurfacePaint surface_paint;

  void painted_box(const M& m,V position,V dimensions,V tint,float light,GLuint tex,V fallback) const {
    model(box,glm::scale(at(m,position),dimensions),tex?tint:fallback,light,tex);
  }

  void deck(const M& m,V size,V stone,V lip,V metal,bool glazed,bool framed=false,int world=1,
            JadeShelf* shelf=nullptr,DeckFinish finish=DeckFinish::Ordinary) const {
    if (shelf) shelf->load();
    if (finish==DeckFinish::WestStop) {
      // Finish the existing short deck end with warm metal facing at the solid stop.
      stone=glm::mix(stone,metal,.62f);
      lip=glm::mix(lip,metal,.80f);
    }
    const bool jade_join=finish==DeckFinish::JadeJoin;
    const auto skin_part=[&](V position,V dimensions,V tint,float light=.16f,GLuint tex=0) {
      if (shelf && shelf->texture)
        part(shelf->mesh(position,dimensions,size),m,position,dimensions,V(1.f),light,shelf->texture);
      else
        part(box,m,position,dimensions,tint,light,tex);
    };
    const bool dressed=world>=2 && world<=8;
    const float edge=std::min((glazed || framed) ? .10f : .066f,size.y*.36f);
    const float trim=std::min(.025f,size.z*.1f);
    const float body=size.y-edge;
    const float center_y=-(size.y+edge)*.5f;
    // The fitted shelves and their approach finishes keep their original bindings.
    const bool locked=shelf || jade_join || finish==DeckFinish::WestStop;
    skin_part({0,center_y,0},{size.x,body,size.z-2*trim},stone*(locked?.79f:.88f),shelf?.16f:.065f);
    const V coping=jade_join?lip*V{.84f,.94f,.96f}:glm::mix(lip,lip*1.20f,.72f);
    skin_part({0,-edge*.5f,0},{size.x,edge,size.z},coping,shelf?.12f:.065f);
    const V skin=glazed && !framed ? glm::mix(stone,lip,.39f) : glm::mix(stone,metal,framed?.42f:.16f);
    const float face_z=(size.z-trim)*.5f;
    skin_part({0,center_y,-face_z},{size.x,body,trim},skin*.89f,shelf?.16f:.07f);
    if (!glazed && !framed && !dressed) {
      part(box,m,{0,center_y,face_z},{size.x,body,trim},skin*1.12f,.075f);
      return;
    }
    // Panel joints and rails occupy the front skin of the existing collision slab.
    const V joint=skin*(locked ? ((shelf || jade_join) ? .53f : .56f) : .81f)
                  *(jade_join?V{.66f,.76f,.80f}:V{1.f});
    skin_part({0,center_y,face_z-trim*.25f},{size.x,body,trim*.50f},joint,shelf?.16f:.055f);
    const bool wood=framed || world==2 || world==5 || world==7;
    const GLuint paint=wood?timber:indigo;
    const V colour=paint ? (wood?V{1.10f,1.02f,.89f}:V{1.07f,1.13f,1.17f}) : skin*1.29f;
    const V panel=glazed && !framed ? glm::mix(skin,lip,.24f)*1.26f :
                  dressed && paint ? glm::mix(colour,skin,.22f) : colour;
    const GLuint course=glazed && !framed?surface_paint.jade_course:
                        wood?surface_paint.timber_course:surface_paint.stone_course;
    const V course_tint=glazed && !framed?glm::mix(V(1.f),lip,.35f):
                       glm::mix(V(1.12f),wood?metal:lip,.28f);
    const int count=std::max(1,int(std::ceil(size.x/(framed?1.36f:1.10f))));
    const float pitch=size.x/count;
    for (int i=0;i<count;++i) {
      const float x=pitch*(i+.5f)-size.x*.5f;
      if (!locked)
        painted_box(m,{x,center_y,face_z+trim*.25f},{pitch*.975f,body*.79f,trim*.50f},
                    course_tint*(i%2?.96f:1.f),.115f,course,panel);
      else
        skin_part({x,center_y,face_z+trim*.25f},{pitch*.91f,body*.66f,trim*.50f},
                  panel*(i%2 ? .93f : 1.f)*(jade_join?V{.80f,.86f,.88f}:V{1.f}),
                  shelf?.11f:.085f,glazed && !framed?0:paint);
    }
    if (framed) {
      for (float side : {-1.f,1.f})
        part(box,m,{0,center_y+side*body*.415f,face_z+trim*.25f},
             {size.x,body*.17f,trim*.50f},metal*(side>0.f?1.08f:locked?.60f:.82f),.06f);
    }
    if (dressed && !framed)
      part(box,m,{0,center_y-body*.43f,face_z+trim*.25f},
           {size.x,body*.12f,trim*.50f},skin*.83f,.065f);
  }

  void masonry_face(const M& m,V size,V stone,V lip,V metal,int world) const {
    if (size.x<=0.f || size.y<=0.f || size.z<=0.f) return;
    if (!ps1_visible(box.bounds,glm::scale(m,size))) return;
    const float skin=std::min(.075f,size.z*.24f);
    const float front=size.z*.5f;
    part(box,m,{0,0,-skin*.25f},{size.x,size.y,size.z-skin*.50f},stone*.91f,.075f);
    const int columns=std::clamp(int(std::ceil(size.x/1.60f)),1,24);
    const int rows=std::clamp(int(std::ceil(size.y/1.30f)),1,10);
    const float pitch=size.x/columns, rise=size.y/rows;
    const bool industrial=world==2 || world==5 || world==7;
    const GLuint paint=industrial?surface_paint.timber_course:surface_paint.stone_course;
    const V tile=glm::mix(V(1.10f),stone,.22f);
    const float cap=std::min(.10f,size.y*.17f);
    for (int row=0;row<rows;++row) {
      const float y=rise*(row+.5f)-size.y*.5f;
      const float bottom=y-rise*.483f;
      const float top=std::min(y+rise*.483f,size.y*.5f-cap);
      const bool offset=columns>1 && row%2!=0;
      for (int column=0;column<columns+int(offset);++column) {
        const float start=pitch*(column-(offset?.5f:0.f))-size.x*.5f;
        const float left=std::max(start,-size.x*.5f);
        const float right=std::min(start+pitch,size.x*.5f);
        const float warmth=(column+row)%4==0?.19f:.04f;
        painted_box(m,{(left+right)*.5f,(bottom+top)*.5f,front-skin*.25f},
                    {(right-left)*.98f,top-bottom,skin*.50f},
                    glm::mix(tile,metal,warmth),.09f,paint,stone*1.18f);
      }
    }
    part(box,m,{0,size.y*.5f-cap*.5f,front-skin*.25f},{size.x,cap,skin*.50f},
         glm::mix(stone,lip,.55f),.07f);
  }
  void block(const Bounds& bounds,V frame,bool spent,bool bump) const {
    const V size(bounds.max-bounds.min);
    const M m=at(identity,V((bounds.max+bounds.min)*.5));
    const float face=std::min(.055f,size.z*.12f);
    const float front=size.z*.5f;
    const V trim=bump?glm::mix(frame,gold,.64f):frame;
    const float light=bump?.19f:.055f;
    part(box,m,{0,0,-face*.5f},{size.x,size.y,size.z-face},trim*.75f,light);
    // The frame reaches the existing front plane while the panels sit behind it.
    for (float side : {-1.f,1.f}) {
      part(box,m,{side*size.x*.4625f,0,front-face*.5f},{size.x*.075f,size.y,face},trim*(side<0.f?1.13f:.88f),light);
      part(box,m,{0,side*size.y*.441f,front-face*.5f},{size.x*.85f,size.y*.118f,face},trim*(side>0.f?1.30f:.73f),light);
    }
    part(box,m,{0,0,front-face*.76f},{size.x*.83f,size.y*.66f,face*.48f},frame*.66f,.06f);
    const V panel=spent?frame*.82f:trim*1.19f;
    const GLuint paint=spent?surface_paint.stone_course:surface_paint.timber_course;
    painted_box(m,{0,0,front-face*.30f},{size.x*.69f,size.y*.45f,face*.44f},
                spent?glm::mix(V(.73f),frame,.45f):glm::mix(V(1.20f),trim,.25f),
                bump?.22f:.095f,paint,panel);
    for (float side : {-1.f,1.f})
      part(rim,turn(at(m,{side*size.x*.43f,0,front-face*.50f}),pi/2,{1,0,0}),
           {0,0,0},{size.x*.077f,face,size.y*.21f},trim*1.12f,.04f);
  }
  void roof(const M& m,float width,float depth,V tile,V metal) const {
    for (float s : {-1.f,1.f}) {
      const M pitch=turn(at(m,{0,.21f,s*depth*.25f}),s*.42f,{1,0,0});
      part(box,pitch,{0,0,0},{width,.13f,.57f*depth},tile);
      const int count=std::max(3,static_cast<int>(width/.26f));
      for (int i=0;i<count;++i) {
        const float x=width*((i+.5f)/count-.5f);
        part(round,pitch,{x,.063f,0},{.13f,.10f,.57f*depth},tile*(i%3==0?1.28f:1.f));
      }
    }
    part(rim,turn(m,-pi/2,{0,0,1}),{-.44f,0,0},{.17f,width,.17f},metal);
    for (float s : {-1.f,1.f}) part(spike,m,{s*width*.47f,.65f,0},{.18f,.46f,.18f},metal);
  }
  void tower(const M& m,float height,V stone,V tile,V metal,bool lit) const {
    part(box,m,{0,-height*.5f,0},{2.18f,height,1.48f},stone);
    for (float s : {-1.f,1.f}) {
      part(box,m,{.93f*s,-height*.5f,.741f},{.18f,height,.08f},metal*.67f);
      if (lit) lantern(at(m,{1.13f*s,-.82f,.89f}),1.3f);
    }
    part(box,m,{0,-1.34f,.747f},{.57f,.68f,.06f},lit?metal*.67f:tile);
    roof(m,2.92f,2.30f,tile,metal);
    part(rim,m,{0,.65f,0},{.37f,.40f,.36f},stone);
    roof(at(m,{0,.92f,0}),1.65f,1.55f,tile,metal);
  }
  void market_roof(const M& m,float width,float depth,V tile,V trim,bool storm_glaze=false) const {
    for (float side : {-1.f,1.f}) {
      const M slope=turn(at(m,{0,.18f,side*depth*.25f}),side*.48f,{1,0,0});
      const float run=depth*.56f;
      part(box,slope,{0,0,0},{width,.14f,run},tile*.63f);
      const int columns=int(std::ceil(width/.30f));
      const float pitch=width/columns;
      for (int column=0;column<columns;++column) {
        const float x=pitch*(column+.5f)-width*.5f;
        const V glaze=roof_glaze?glm::mix(tile,V{.82f,.88f,.97f},storm_glaze?.50f:.32f):tile;
        const float highlight=column%3==0?1.08f:.96f;
        part(box,slope,{x,.09f,0},{pitch*.84f,.065f,run*.94f},
             glaze*highlight,storm_glaze?.09f:.18f,roof_glaze);
      }
      const float z=side*run*.48f;
      link(rim,slope,{-width*.49f,.06f,z},{width*.49f,.06f,z},.09f,trim);
      for (float end : {-1.f,1.f})
        link(rim,slope,{end*width*.43f,.06f,z},{end*width*.55f,.34f,z},.11f,tile);
    }
    link(rim,m,{-width*.46f,.41f,0},{width*.46f,.41f,0},.16f,trim);
    for (float end : {-1.f,1.f})
      part(spike,m,{end*width*.46f,.58f,0},{.16f,.42f,.16f},trim);
  }
  void market_pavilion(const M& m,V masonry,V tile,V metal,bool near_layer) const {
    if (!ps1_visible(box.bounds,glm::scale(at(m,{0,-2.50f,0}),V{3.9f,9.f,3.4f}))) return;
    part(box,m,{0,-1.46f,0},{2.63f,2.92f,1.60f},masonry);
    part(box,m,{0,.33f,0},{1.58f,.88f,1.29f},masonry);
    for (float x : {-1.16f,0.f,1.16f})
      part(box,m,{x,-1.46f,.80f},{.13f,2.92f,.10f},metal*.57f);
    for (float x : {-.57f,.57f}) {
      part(box,m,{x,-.96f,.81f},{.54f,.87f,.04f},masonry*.62f);
      for (float dx : {-.15f,0.f,.15f})
        part(box,m,{x+dx,-.96f,.838f},{.045f,.80f,.035f},tile*.69f);
    }
    // Carry the facade down through the braced bays into the existing tapered footings.
    part(quarry_pier,m,{0,-3.96f,-.16f},{2.55f,3.68f,1.86f},masonry*.85f,.23f);
    if (!near_layer) {
      roof(m,3.28f,2.36f,tile,metal*.67f);
      roof(at(m,{0,.81f,0}),2.18f,1.68f,tile,metal*.67f);
      part(spike,turn(m,pi,{0,0,1}),{0,3.62f,0},{2.40f,1.58f,1.50f},masonry*.79f);
      return;
    }
    for (float side : {-1.f,1.f}) {
      const float z=side*.76f;
      part(box,m,{0,-1.57f,z},{2.48f,.18f,.18f},metal*.72f);
      part(box,m,{0,-2.78f,z},{2.59f,.22f,.20f},metal*.62f);
      for (float x : {-1.11f,1.11f})
        link(box,m,{x,-2.61f,z},{x*.63f,-1.62f,z},.13f,metal*.58f);
      part(quarry_pier,m,{side*.82f,-3.15f,-.12f},{.90f,2.23f,1.38f},masonry*.92f);
    }
    for (int i=0;i<4;++i) {
      const float x=(i-1.5f)*.69f;
      const float height=i%2==0?1.69f:2.17f;
      part(spike,turn(at(m,{x,-2.85f,0}),pi,{0,0,1}),{0,height*.46f,0},
           {.92f,height,1.68f},masonry*(i%2==0?.93f:1.11f));
    }
    market_roof(m,3.28f,2.36f,tile,metal*.77f,true);
    market_roof(at(m,{0,.81f,0}),2.18f,1.68f,tile,metal*.77f,true);
    for (float side : {-1.f,1.f}) {
      const V b=market_lantern(side);
      const V a{b.x,-.08f,b.z};
      link(rim,m,a,b,.035f,metal);
      lantern(at(m,b),1.05f);
    }
  }
  void storm_sky(float x,int first,int last,int world,V sky,V haze,V light) const {
    const bool open_sky=world==1 || world==3 || world==8;
    const V underside=glm::mix(sky*.73f,haze,.23f);
    const V body=glm::mix(sky,haze,world==6?.29f:.49f);
    const V rim_light=glm::mix(haze,light,open_sky?.13f:.07f);
    for (int i=first;i<last;++i) {
      const float center=x+.45f+i*5.34f;
      if (!ps1_visible(box.bounds,glm::scale(at(identity,{center,4.5f,-39.f}),V{9.f,14.f,18.f})))
        continue;

      // Sample the sweep in world space so the cloud contour continues across cell joins.
      for (int layer=0;layer<2;++layer) {
        const bool upper=layer==1;
        if (upper && std::sin(center*.28f+world)<(world==6?.18f:-.72f)) continue;
        const float depth=upper?-32.f:-46.f;
        const float base=upper?6.25f:2.f;
        const float y_scale=upper && open_sky?1.18f:.85f;
        for (int lobe=0;lobe<5;++lobe) {
          const float sample=center+(lobe-2)*1.01f+(upper?.55f:-.25f);
          const float phase=sample*1.81f+world*.53f+layer*1.4f;
          const float px=sample+.17f*std::sin(phase*1.41f);
          const float swell=.5f+.5f*std::sin(phase);
          const float sweep=std::sin(px*.36f+layer)*.92f+std::sin(px*.13f+world)*.74f;
          const float y=base+sweep;
          const float z=depth+.57f*std::sin(phase*.67f);
          const float width=1.42f+.64f*swell;
          const float height=(.77f+.71f*swell)*y_scale;
          const M cloud=turn(at(identity,{px,y,z}),.29f*std::cos(px*.36f+layer),{0,0,1});
          part(round,cloud,{0,-.16f,.19f},{width,height,1.63f},
               glm::mix(underside,body,upper?.25f:.63f),.21f);
          part(round,cloud,{-.23f,.28f+swell*.19f,-.23f},
               {width*.79f,height*.92f,1.48f},glm::mix(body,rim_light,upper?.50f:.29f),.29f);
          if (swell>.73f)
            part(round,cloud,{.38f,.42f,-.06f},{.81f,height*.59f,.99f},
                 glm::mix(body,rim_light,.37f),.27f);
        }
      }
    }
  }
  void escarpment(const M& m,bool frost,int ordinal,V stone,V tile,V metal,bool distant) const {
    const float height=7.2f+.83f*float(ordinal%3);
    const float width=(frost?3.25f:4.25f)+.46f*float(ordinal%2);
    const V crown=frost?glm::mix(tile,V{.85f,.87f,.93f},.64f):glm::mix(tile,V{.35f,.61f,.66f},.50f);
    if (distant)
      part(quarry_pier,m,{0,-6.30f,-1.1f},{8.1f,4.9f,2.7f},stone*.91f,.31f);
    part(frost?frost_keep:quarry_pier,m,{0,-1.6f,0},{width,height,2.90f},stone,.26f);
    const float top=height*.5f-1.6f;
    const float span=width*(frost?.60f:.73f);
    part(frost?frost_keep:quarry_pier,m,{.20f,top-.31f,.16f},{span,1.07f,2.82f},crown,.29f);
    if (distant) return;

    // A recessed gallery and front buttresses give each shelf a visible load path.
    const float gallery=top-1.37f;
    const float face=1.45f;
    part(quarry_pier,m,{.12f,-4.83f,-.36f},{width*.84f,4.70f,2.41f},stone*.84f,.22f);
    part(box,m,{.12f,gallery,face-.27f},{span,.94f,.72f},stone*.53f);
    const V cladding=glm::mix(crown,V{.89f,.95f,1.f},frost?.66f:.35f);
    for (int bay=-1;bay<=1;++bay) {
      const float x=.12f+float(bay)*span*.30f;
      part(box,m,{x,gallery+.29f,face+.13f},{span*.27f,.20f,.18f},cladding,.27f,indigo);
      part(quarry_pier,m,{x-span*.12f,gallery-1.04f,face-.22f},{.34f,2.66f,1.20f},stone*1.27f);
      if (!frost && (ordinal+bay+1)%3!=0) {
        const V lamp=glm::mix(crown,V{.78f,.43f,.21f},.38f);
        for (float pane : {-.095f,.095f})
          part(box,m,{x+pane,gallery-.10f,face+.11f},{.11f,.21f,.05f},lamp,.64f);
      }
      if (frost)
        part(box,m,{x-span*.12f,gallery-.84f,face+.17f},
             {.12f,.94f,.045f},glm::mix(crown,stone,.37f),.47f);
    }
    part(box,m,{.12f,gallery-.46f,face+.08f},{span,.17f,.46f},crown,.32f);
    if (frost) {
      // Pale coping, blue recessed glaze and a small roof above the frost line.
      part(box,m,{.17f,top+.15f,.44f},{span*.86f,.15f,1.71f},crown*1.22f,.35f);
      if (ordinal%2==0)
        part(frost_keep,m,{-.48f,top+.49f,-.14f},{.95f,1.25f,1.12f},tile*1.18f,.25f,indigo);
    } else if (ordinal%2==0) {
      for (float side : {-1.f,1.f}) {
        const float x=side*span*.37f;
        link(box,m,{x,gallery+1.15f,face},{x,gallery+.31f,face+.64f},.098f,metal*.77f);
        link(rim,m,{x,gallery+.31f,face+.64f},{x,gallery-.29f,face+.64f},.045f,metal*.67f);
      }
      for (float side : {-1.f,1.f}) {
        const float x=side*span*.37f;
        part(bell,m,{x,gallery-.38f,face+.64f},{.26f,.32f,.23f},metal,.37f);
        part(round,m,{x,gallery-.48f,face+.71f},{.14f,.15f,.10f},V{.78f,.43f,.21f},.82f);
      }
    }
  }
  void ductwork(const M& m,int world,int ordinal,V stone,V tile,V metal,bool distant) const {
    const bool flooded=world==2, foundry=world==5;
    const float height=(foundry?10.2f:6.4f)+float(ordinal%3)*.93f;
    const float width=(foundry?1.37f:1.66f)+float(ordinal%2)*.23f;
    const float foot=-4.f, head=foot+height;
    const V band=glm::mix(tile,metal,flooded?.65f:.30f);
    const V aperture=flooded?V{.67f,.48f,.23f}:foundry?V{.66f,.31f,.23f}:V{.20f,.47f,.43f};
    if (distant)
      part(quarry_pier,m,{0,foot-1.74f,-.94f},{8.4f,4.5f,2.55f},stone*.89f,.30f);
    part(duct_tower,m,{0,(foot+head)*.5f,0},{width,height,1.66f},stone,.25f);
    part(quarry_pier,m,{0,foot+.94f,0},{width*1.49f,2.16f,2.2f},tile*.88f);
    if (flooded) {
      // Set the rear piers into the plinth and tie the bell arms back into the head.
      part(quarry_pier,m,{0,foot-.66f,-.31f},{width*1.68f,2.80f,2.06f},stone*.91f,.21f);
      for (float side : {-1.f,1.f}) {
        part(duct_tower,m,{side*width*.38f,foot+height*.43f,-.27f},
             {width*.30f,height*.74f,1.15f},stone*.95f,.23f);
        if (!distant)
          link(box,m,{side*width*.20f,head-1.62f,.22f},
               {side*width*.71f,head-.75f,.22f},.16f,band*.84f);
      }
    }
    if (foundry)
      part(duct_tower,m,{0,head-.14f,0},{width*1.19f,.61f,1.82f},band,.25f);
    else
      part(frost_keep,m,{0,head+.18f,0},{width*1.18f,1.22f,1.94f},band,.25f);
    if (distant) {
      part(duct_tower,m,{0,head-1.47f,0},{width*.87f,.33f,1.71f},band,.33f);
      return;
    }
    const int levels=flooded?4:3;
    for (int row=0;row<levels;++row) {
      const float y=foot+height*(.22f+.57f*(row+.5f)/levels);
      part(box,m,{0,y,.57f},{width*.79f,.54f,.18f},stone*.47f);
      part(box,m,{0,y-.30f,.31f},{width*.99f,.12f,1.04f},band,.25f);
      for (float side : {-1.f,1.f})
        part(box,m,{side*width*.26f,y,.68f},{.08f,.51f,.13f},band,.20f);
      if ((ordinal+row)%3!=1) {
        for (float pane : {-.12f,0.f,.12f})
          part(box,m,{pane*width,y-.02f,.67f},{width*.079f,.20f,.07f},
               aperture*(pane==0.f?1.f:.84f),.69f);
      }
      if (row%2==0)
        part(box,m,{0,y+.21f,.68f},{width*.46f,.14f,.12f},band*1.13f,.25f,flooded?0:timber);
    }
    if (flooded) {
      for (float side : {-1.f,1.f}) {
        link(box,m,{0,head-.75f,.22f},{side*width*.79f,head-.75f,.22f},.13f,band);
        part(bell,m,{side*width*.77f,head-1.06f,.22f},{.41f,.50f,.37f},metal,.37f);
        part(rim,m,{side*width*.77f,head-1.26f,.23f},{.27f,.09f,.24f},aperture,.76f);
      }
    } else {
      // Side return and crosshead connect the stack to a lower fabrication roof or flood pier.
      const float side=ordinal%2?1.f:-1.f;
      const float x=side*width*.94f;
      link(rim,m,{x,foot+.71f,.02f},{x,head-1.66f,.02f},.27f,glm::mix(band,metal,.33f));
      link(rim,m,{x,head-1.66f,.02f},{side*width*.25f,head-1.66f,.02f},.28f,band);
      part(quarry_pier,m,{x,foot+1.42f,.01f},{width*1.47f,2.89f,1.93f},stone*.94f);
      part(box,m,{x,foot+2.83f,.07f},{width*1.75f,.18f,2.04f},band,.23f,foundry?timber:indigo);
    }
  }
  void skyline(const M& m,int world,int ordinal,V stone,V tile,V metal,bool distant) const {
    // Include the footings and side returns in the compound bounds.
    if (!ps1_visible(box.bounds,glm::scale(at(m,{0,-.80f,0}),V{9.2f,20.7f,5.7f}))) return;
    if (world==4 || world==6) {
      escarpment(m,world==6,ordinal,stone,tile,metal,distant);
    } else if (world==2 || world==5 || world==7) {
      ductwork(m,world,ordinal,stone,tile,metal,distant);
    } else if (world==3) {
      // Overlap the hillside bases behind the existing orchard terraces.
      part(quarry_pier,m,{0,-6.65f,-1.08f},{8.8f,4.8f,2.65f},
           distant?stone*.91f:stone*.84f,.30f);
      part(quarry_pier,m,{0,-4.70f,0},{3.63f,4.4f,2.1f},stone,.22f);
      part(quarry_pier,m,{-.45f,-3.43f,-.40f},{2.71f,4.12f,2.15f},stone,.24f);
      const V eaves=glm::mix(tile,V{.26f,.64f,.70f},distant?.16f:.47f);
      tower(at(m,{-.45f,-1.58f,.08f}),3.6f,stone,eaves,metal,false);
      const V blossom=glm::mix(metal,V{.72f,.34f,.73f},distant?.16f:.64f);
      const V fork{.76f,-.65f,.70f};
      link(rim,m,{.95f,-3.f,.70f},fork,.23f,stone);
      part(quarry_pier,m,{.90f,-3.65f,.39f},{1.03f,3.62f,1.57f},stone*.92f,.23f);
      const int bloom_step=distant?2:1;
      for (int i=0;i<6;i+=bloom_step) {
        const float angle=i*2*pi/6;
        const V bloom{.67f+1.05f*std::cos(angle),.51f+.36f*std::sin(angle),.73f+.41f*std::sin(angle)};
        link(rim,m,fork,bloom,.11f,stone);
        part(round,m,bloom,{.87f,.56f,.73f},blossom*(i%2?.76f:1.06f),.23f);
        if (!distant)
          part(round,m,bloom+V{.22f,.24f,-.12f},{.52f,.36f,.44f},blossom*1.22f,.36f);
      }
      if (!distant) {
        part(box,m,{.50f,-2.53f,1.08f},{3.22f,.17f,.37f},eaves,.34f,indigo);
        for (float bay : {-.96f,.07f})
          for (float dx : {-.10f,.10f})
            part(box,m,{bay+dx,-2.93f,.86f},{.12f,.31f,.062f},
                 glm::mix(blossom,V{.79f,.48f,.34f},.47f),.70f);
      }
    } else if (world==8) {
      part(quarry_pier,m,{0,-7.12f,-1.22f},{8.7f,5.1f,2.7f},
           distant?stone*.93f:stone*.83f,.28f);
      part(quarry_pier,m,{0,-4.91f,0},{3.76f,5.6f,2.72f},stone,.25f);
      part(frost_keep,m,{0,-1.48f,0},{2.64f,3.63f,1.92f},stone,.22f);
      part(box,m,{0,.30f,0},{1.51f,.75f,1.26f},stone);
      for (float side : {-1.f,1.f}) {
        part(quarry_pier,m,{side*.83f,-3.21f,-.24f},{1.12f,4.45f,1.85f},stone*.91f,.23f);
        if (!distant)
          link(box,m,{side*.84f,-1.38f,.57f},{side*1.34f,-.14f,.91f},.16f,metal*.69f);
      }
      if (distant) {
        roof(m,3.28f,2.36f,tile,metal*.67f);
        roof(at(m,{0,.81f,0}),2.18f,1.68f,tile,metal*.67f);
        return;
      }
      const V glaze=glm::mix(tile,V{.20f,.50f,.67f},.41f);
      market_roof(m,3.28f,2.36f,glaze,metal*.83f);
      market_roof(at(m,{0,.81f,0}),2.18f,1.68f,glaze,metal*.83f);
      const V ember{.83f,.42f,.20f};
      part(box,m,{0,-.74f,.76f},{.72f,1.12f,.16f},stone*.54f);
      for (float pane : {-.18f,0.f,.18f})
        part(box,m,{pane,-.79f,.86f},{.135f,.65f,.071f},ember*(pane==0.f?1.f:.76f),.76f);
      part(box,m,{0,-.48f,.88f},{.51f,.09f,.045f},ember,.83f);
      const M crown=at(m,{.16f,.37f,-.28f});
      part(bell,crown,{0,1.10f,0},{.46f,.61f,.46f},metal,.43f);
      for (float side : {-1.f,1.f}) {
        const float x=side*1.24f;
        link(rim,m,{x,-.07f,1.05f},{x,-.36f,1.27f},.05f,metal*.81f);
        part(bell,m,{x,-.53f,1.27f},{.25f,.36f,.25f},metal,.41f);
        part(round,m,{x,-.62f,1.34f},{.14f,.16f,.14f},ember,.83f);
      }
    }
  }
  void arch(const M& m,float width,float height,V stone,V tile,V metal) const {
    for (float s : {-1.f,1.f}) {
      part(box,m,{s*width*.47f,height*.33f,0},{width*.21f,height*.66f,1.05f},stone*.88f,.05f);
      part(box,m,{s*width*.47f,height*.33f,.55f},{width*.085f,height*.64f,.09f},glm::mix(stone,tile,.52f)*1.24f,.06f);
      for (int row=1;row<=4;++row) part(box,m,{s*width*.47f,row*height*.131f,.53f},{width*.22f,.026f,.037f},metal*1.18f,.05f);
    }
    for (int i=0;i<=8;++i) {
      const float theta=pi*i/8;
      const M segment=turn(at(m,{width*.47f*std::cos(theta),height*.64f+height*.30f*std::sin(theta),0}),theta-pi/2,{0,0,1});
      part(box,segment,{0,0,0},{width*.135f,height*.14f,1.05f},stone*(1.f+.15f*std::sin(theta)),.07f);
    }
    market_roof(at(m,{0,height*1.055f,0}),width*1.37f,1.74f,tile,metal);
    part(box,m,{0,height*1.19f,0},{width*.81f,height*.22f,.96f},stone*.72f);
    market_roof(at(m,{0,height*1.31f,0}),width*.96f,1.34f,tile,metal);
    part(bell,m,{0,height*1.60f,0},{.48f,.59f,.48f},glm::mix(metal,copper,.24f)*1.19f,.04f);
  }
  void jar(const M& m,V glaze,V metal) const {
    const V ceramic=glaze*1.40f;
    const V mouth=glm::mix(metal,V{.92f,.52f,.34f},.42f);
    for (int i=0;i<14;++i) {
      const float a=i*2*pi/14;
      const M section=turn(m,a,{0,1,0});
      const float shoulder=std::max(0.f,std::cos(a+.58f));
      part(round,section,{0,.58f,.56f},{.34f,1.18f,.27f},
           ceramic*(.88f+.20f*shoulder),.045f+.042f*shoulder);
      part(box,section,{0,1.15f,.60f},{.31f,.12f,.13f},
           mouth*(.84f+.32f*shoulder),.065f);
    }
    part(rim,m,{0,.055f,0},{1.17f,.11f,1.17f},glm::mix(glaze*.76f,mouth,.47f),.055f);
  }
  void pickup(const M& root,const JointPose& a,std::string_view kind,float spin) const {
    const M m=turn(root,spin,{0,1,0});
    if (has(kind,"disc") || has(kind,"coin")) {
      const M face=turn(turn(root,.62f*std::sin(spin),{0,1,0}),pi/2,{1,0,0});
      part(surface_paint.disc,face,{0,0,0},{.44f,.102f,.44f},V{1.f,.60f,.29f},.075f);
      const GLuint brass=surface_paint.brass;
      for (float s : {-1.f,1.f})
        part(surface_paint.disc,face,{0,s*.055f,0},{.30f,.017f,.30f},
             brass?V{1.25f,1.16f,.99f}:V{.99f,.75f,.36f},brass?.38f:.045f,brass);
    } else if (has(kind,"star")) {
      for (int i=0;i<5;++i) part(spike,turn(m,i*2*pi/5,{0,0,1}),{0,.14f,0},{.16f,.24f,.13f},V{1.f,.83f,.43f},.34f);
      part(round,m,{0,0,0},{.24f,.23f,.16f},V{1.f,.94f,.67f},.52f);
    } else {
      const V tint=has(kind,"ranged")?V{.23f,.43f,.88f}:has(kind,"life")?ivory:V{.36f,.74f,.42f};
      part(rim,m,{0,-.10f,0},{.29f,.14f,.29f},V{.78f,.48f,.21f},.10f);
      part(round,m,{0,.066f,0},{.33f,.30f,.32f},tint*1.20f,.16f);
      part(spike,turn(m,a.tail*.3f,{0,0,1}),{0,.23f,0},{.13f,.15f,.13f},V{1.f,.84f,.48f},.18f);
    }
  }
  void seal(const Bounds& bounds,V tile,V lip,V metal) const {
    const V size(bounds.max-bounds.min);
    const M root=at(identity,V((bounds.max+bounds.min)*.5));
    const float face=std::min(.075f,size.z*.25f);
    part(box,root,{0,0,-face*.5f},{size.x,size.y,size.z-face},tile*.54f,.06f);
    part(box,root,{0,0,size.z*.5f-face*.65f},{size.x,size.y,face*.70f},tile*.64f,.065f);
    const int courses=std::max(1,int(std::ceil(size.y/.62f)));
    const float course=size.y/courses;
    for (int i=0;i<courses;++i) {
      const float y=course*(i+.5f)-size.y*.5f;
      const float front=size.z*.5f;
      part(box,root,{0,y,front-face*.19f},{size.x*.85f,course*.90f,face*.22f},
           glm::mix(tile,lip,.20f)*(i%3==0?1.18f:1.f),.075f);
      part(box,root,{0,y+course*.35f,front-face*.055f},{size.x*.85f,course*.14f,face*.05f},lip*.79f,.10f);
      if (i%5==2)
        part(box,root,{size.x*.22f,y+course*.21f,front-face*.04f},{size.x*.13f,course*.061f,face*.08f},
             glm::mix(metal,gold,.51f),.13f);
    }
  }
  void vane(const M& root,V metal) const {
    part(rim,root,{0,.64f,0},{.069f,1.28f,.069f},metal*1.21f,.07f);
    part(spike,root,{0,1.28f,0},{.18f,.24f,.18f},V{.98f,.75f,.33f},.08f);
    part(box,turn(root,.16f,{0,1,0}),{.28f,1.03f,0},{.51f,.31f,.078f},V{.82f,.16f,.13f},.075f);
  }
  void vine(const M& root,float height) const {
    V prev{};
    for (float y=.24f;y<=height;y+=.24f) {
      const V p{.056f*std::sin(y*4),y,0};
      link(rim,root,prev,p,.075f,{.28f,.56f,.25f});
      if (int(y/.24f)%2==0)
        part(round,turn(at(root,p),y,{0,1,0}),{.12f,0,0},{.28f,.096f,.13f},{.47f,.72f,.34f},.04f);
      prev=p;
    }
  }
  void device(const Source& source,V position,bool spring,V stone,V lip,V metal) const {
    const V size(source.bounds.max-source.bounds.min);
    const V center=position+V((source.bounds.min+source.bounds.max)*.5-source.pivot);
    const M root=at(identity,center);
    if (!spring) {
      const auto& data=source_record(source);
      const auto trajectory=data.find("trajectory");
      const V socket=trajectory==data.end()?V{-1,0,0}:
                     camera_point(*trajectory,"muzzle_offset_xyz",V{-1,0,0},0);
      const float side=socket.x<0?-1.f:1.f;
      // Keep the launcher body aligned to the full collider, with the mouth on the firing side.
      const float rim_width=size.x*.14f;
      part(box,root,{-side*rim_width*.5f,0,0},{size.x-rim_width,size.y,size.z},glm::mix(stone,metal,.32f),.045f);
      part(box,root,{side*(size.x-rim_width)*.5f,0,0},{rim_width,size.y,size.z},metal*1.30f,.045f);
      part(rim,turn(at(root,{side*size.x*.5f,size.y*.24f,0}),pi/2,{0,0,1}),
           {0,0,0},{size.z*.54f,.012f,size.y*.42f},ink);
      return;
    }
    const float cap=size.y*.27f;
    part(box,root,{0,-cap*.5f,0},{size.x,size.y-cap,size.z},glm::mix(metal,copper,.46f),.045f);
    part(box,root,{0,(size.y-cap)*.5f,0},{size.x,cap,size.z},lip*1.15f,.055f);
  }
  void rotating_bar(const Pose& pose,const Source& source,std::uint64_t tick,V metal) const {
    const auto& data=source_record(source);
    const auto trajectory=data.find("trajectory");
    part(rim,turn(at(identity,V(pose.position)),pi/2,{1,0,0}),
         {0,0,0},{.25f,.28f,.25f},metal*1.23f,.045f);
    if (trajectory==data.end() || !trajectory->is_object()) return;
    const auto radii=trajectory->find("bead_radii_from_pivot");
    if (radii==trajectory->end() || !radii->is_array()) return;
    const double period=std::max(1.,trajectory->value("cycle_ticks",data.value("period_ticks",1.)));
    const double angle=2.*pi*data.value("dir_initial_x",1.)*std::fmod(double(tick),period)/period;
    const float diameter=2.f*trajectory->value("bead_radius",.18f);
    for (const auto& radius : *radii) {
      if (!radius.is_number()) continue;
      const auto r=radius.get<double>();
      part(round,identity,V(source.pivot+Vec3{r*std::cos(angle),r*std::sin(angle),0}),
           V(diameter),V{1.f,.59f,.19f},.18f);
    }
  }
  void surface(const CollisionShape& shape,V stone,V lip,V metal,bool glazed,int world=1) const {
    const V low(shape.bounds.min), high(shape.bounds.max);
    const bool bridge=tagged(shape,"bridge") || tagged(shape,"BRIDGE");
    if (shape.profile.size()<2) {
      const V size=high-low;
      const M m=at(identity,(high+low)*.5f);
      if (bridge || tagged(shape,"shelf"))
        deck(at(m,{0,size.y*.5f,0}),size,stone,lip,metal,glazed,bridge,world);
      else if ((world>=2 && world<=8 && !tagged(shape,"block")) ||
               (world==1 && shape.kind=="roof" &&
                (shape.cell.rfind("1-2-",0)==0 || shape.cell.rfind("1-4-",0)==0)))
        masonry_face(m,size,stone,lip,metal,world);
      else part(box,m,{0,0,0},size,tagged(shape,"block")?metal*1.15f:stone*1.09f,.065f);
      return;
    }
    float thickness=.5f;
    const auto value=shape.data.find("thickness");
    if (value!=shape.data.end() && value->is_number()) thickness=value->get<float>();
    for (size_t i=1;i<shape.profile.size();++i) {
      auto left=shape.profile[i-1], right=shape.profile[i];
      if (right.x<left.x) std::swap(left,right);
      const float dx=static_cast<float>(right.x-left.x), dy=static_cast<float>(right.y-left.y);
      if (dx<.0001f) continue;
      M shear(1);
      shear[0][1]=dy/dx;
      const M m=at(identity,{float((left.x+right.x)*.5),float((left.y+right.y)*.5),(high.z+low.z)*.5f})*shear;
      const float depth=high.z-low.z;
      JadeShelf* shelf=nullptr;
      if (world==1 && glazed && !bridge && shape.cell=="1-1-B" && shape.profile.size()==2 &&
          left.y==1. && right.y==1. && thickness==.5f && low.z==-1.f && high.z==1.f) {
        if (shape.id=="1-1-B/surface/0" && left.x==32. && right.x==44.) shelf=&jade[0];
        if (shape.id=="1-1-B/surface/1" && left.x==49. && right.x==64.) shelf=&jade[1];
      }
      DeckFinish finish=DeckFinish::Ordinary;
      if (!shelf && world==1 && glazed && !bridge && shape.kind=="surface" &&
          shape.mask=="terrain" && shape.profile.size()==2 &&
          thickness==.5f && low.z==-1.f && high.z==1.f) {
        if (shape.cell=="1-1-A" && shape.id=="1-1-A/surface/0" &&
            left.x==-.77 && right.x==0. && left.y==0. && right.y==0.)
          finish=DeckFinish::WestStop;
        if (left.y==1. && right.y==1. &&
            ((shape.cell=="1-1-A" && shape.id=="1-1-A/surface/4" && left.x==26. && right.x==32.) ||
             (shape.cell=="1-1-C" && shape.id=="1-1-C/surface/0" && left.x==64. && right.x==69.)))
          finish=DeckFinish::JadeJoin;
      }
      deck(m,{dx,thickness,depth},stone,lip,metal,glazed,bridge,world,shelf,finish);
    }
  }
  void volume(const CollisionShape& shape,float seconds,bool water,int world=1) const {
    const V low(shape.bounds.min),high(shape.bounds.max);
    const V center=(low+high)*.5f, size=high-low;
    if (size.x<=0 || size.z<=0) return;
    const V water_tint{.10f,.46f,.55f};
    if (water) {
      part(box,identity,{center.x,high.y-.04f,low.z-.13f},{size.x,.08f,.22f},water_tint*1.30f,.24f);
      // Attenuate the crest colour into the existing backing behind the swim lane.
      const float shallows=std::min(size.y*.36f,1.35f);
      part(box,identity,{center.x,center.y-shallows*.5f,low.z-.24f},
           {size.x,size.y-shallows,.09f},water_tint*.49f,.15f);
      const float course=shallows/3.f;
      for (int i=0;i<3;++i) {
        const float light=1.f-i*.5f;
        part(box,identity,{center.x,high.y-(i+.5f)*course,low.z-.24f},
             {size.x,course,.09f},water_tint*(.54f+.21f*light),.15f+.055f*light);
      }
      if ((world==2 || world==7 || world==8) && size.y>1.2f) {
        // Submerged masonry sits ahead of the water backing and behind the entire swim lane.
        const int bays=std::max(1,int(std::ceil(size.x/2.8f)));
        const float pitch=size.x/bays, height=size.y-.72f;
        const float y=low.y+.22f+height*.5f;
        const float z=low.z-.17f;
        for (int i=0;i<bays;++i) {
          const float x=low.x+(i+.5f)*pitch;
          part(duct_tower,identity,{x,y,z},{pitch*.33f,height,.032f},water_tint*.56f,.18f);
        }
        part(box,identity,{center.x,y-height*.30f,z-.017f},
             {size.x,.13f,.026f},water_tint*.54f,.18f);
      }
    } else {
      const float layer=std::min(.30f,size.y);
      part(box,identity,{center.x,high.y-layer*.5f,center.z},{size.x,layer,size.z},V{.78f,.23f,.062f},.24f);
    }
    const int count=std::max(1,int(size.x*1.5f));
    for (int i=0;i<count;++i) {
      const float phase=i*2.23f+seconds*5;
      const float scale=std::min(size.x/count,.5f+.20f*std::sin(phase));
      const float x=low.x+(i+.5f)*size.x/count;
      const float crest_z=water?low.z-.06f:low.z+.16f;
      part(round,identity,{x,high.y-(water?.016f:.033f),crest_z},
           {scale,water?.028f:.05f,water?.12f:.23f},
           water?glm::mix(water_tint*1.20f,V{.30f,.80f,.82f},.5f+.5f*std::sin(phase)):
                 V{1.f,.53f,.14f},water?.31f:.32f);
    }
  }
};

NativeScene::NativeScene() : geometry_(std::make_unique<Geometry>()) {}
NativeScene::~NativeScene() = default;

void NativeScene::draw(const CampaignSpec& spec,const ViewSnapshot& snap,CameraMode camera) const {
  const auto& g=*geometry_;
  const auto stage=std::find_if(spec.stages.begin(),spec.stages.end(),[&](const Stage& s){ return s.id==snap.stage; });
  auto view=view_camera(spec,snap,camera);
  const int world=stage==spec.stages.end()?1:std::clamp(stage->world,1,8);
  const bool market=stage!=spec.stages.end() && stage->world==1;
  const auto& palette=palettes[world-1];
  struct Atmosphere { const char* mist; const char* light; V fill; float fog; };
  const Atmosphere weather[]={
    {"#376d71","#ba8062",{.29f,.38f,.41f},.66f},
    {"#686a66","#c17b5e",{.66f,.60f,.57f},.61f},
    {"#605da0","#9984bd",{.62f,.61f,.76f},.63f},
    {"#56939d","#9e9c81",{.60f,.69f,.72f},.62f},
    {"#676891","#a58cc0",{.65f,.61f,.73f},.59f},
    {"#81adb9","#b9c8db",{.63f,.71f,.81f},.63f},
    {"#4d9290","#75b0a3",{.56f,.67f,.66f},.62f},
    {"#407683","#b88874",{.64f,.65f,.70f},.61f},
  };
  const auto& air=weather[world-1];
  const V mist=hex_colour(air.mist), sky_light=hex_colour(air.light);
  view.ambient=air.fill;
  view.sun=glm::normalize(V{-.47f,.69f,.55f});
  if (market) {
    view.fog={36.f,79.f,air.fog};
  } else {
    // The lane is at roughly 30 m. Start haze behind it and retain the far silhouettes.
    view.fog={34.f,70.f,air.fog};
    view.sky*=world==6?.76f:.89f;
  }
  if (snap.presentation_phase=="dawn") {
    const float t=std::clamp((float(snap.screen_ticks)-360.f)/360.f,0.f,1.f);
    view.sky=glm::mix(view.sky,V{.91f,.69f,.47f},t);
    view.ambient=glm::mix(view.ambient,V{.93f,.79f,.63f},t);
    view.fog.z*=1.f-.80f*t;
  }
  const auto active=spec.cells.find(snap.cell);
  const auto included=[&](const std::string& id) {
    const auto cell=spec.cells.find(id);
    return cell!=spec.cells.end() && cell->second.stage==snap.stage &&
      (id==snap.cell || (camera==CameraMode::Gameplay && active!=spec.cells.end() && cell->second.chart==active->second.chart));
  };
  double scenery_left=0., scenery_right=0.;
  if (active!=spec.cells.end()) {
    scenery_left=active->second.bounds.min.x;
    scenery_right=active->second.bounds.max.x;
    for (const auto& [id,cell] : spec.cells) {
      if (!included(id)) continue;
      scenery_left=std::min(scenery_left,cell.bounds.min.x);
      scenery_right=std::max(scenery_right,cell.bounds.max.x);
    }
  }
  // Continue decorative slots only at the exposed sides of the included chart.
  const auto scenery_slots=[&](const Cell& cell) {
    return std::array<int,2>{cell.bounds.min.x==scenery_left?-2:0,
                             cell.bounds.max.x==scenery_right?8:6};
  };
  const auto market_site=[](float origin,int slot) {
    const float x=origin-2.35f+slot*5.35f;
    const float y=-1.75f+.56f*std::sin(slot*2.4f);
    return V{x,y,-7.f};
  };

  // Use the exact fixture positions for compact warm pools; cap the per-pixel light loop.
  if (market) {
    constexpr std::size_t light_budget=4;
    // The strongest excluded candidate sets the cutoff and never reaches the shader.
    struct Candidate { float priority; View::Omni light; };
    std::array<Candidate,light_budget+1> candidates{};
    std::size_t count=0;
    const M clip=view.proj*view.view;
    constexpr float reach=2.65f;
    const float margin_x=reach*view.proj[0][0], margin_y=reach*view.proj[1][1];
    const auto edge_weight=[](float coordinate,float margin) {
      const float t=std::clamp((1.f+margin-coordinate)/margin,0.f,1.f);
      return t*t*(3.f-2.f*t);
    };
    for (const auto& [id,cell] : spec.cells) {
      if (!included(id)) continue;
      const auto [first,last]=scenery_slots(cell);
      for (int i=first;i<last;++i) {
        const V site=market_site(float(cell.origin_x),i);
        for (float side : {-1.f,1.f}) {
          const V lamp=site+g.market_lantern(side);
          // Bias the source forward of its housing so the adjacent facade receives the light.
          const V source=lamp+V{0,-.14f,.44f};
          const V screen=V(clip*glm::vec4(source,1));
          const float x=std::abs(screen.x), y=std::abs(screen.y);
          // Start the fade outside the frame using the fixture's actual projected reach.
          const float edge=edge_weight(x,margin_x)*edge_weight(y,margin_y);
          if (edge<=0.f) continue;
          // Fade priority at the frustum too, so a culled candidate cannot move the cutoff abruptly.
          const float priority=edge/(1.f+x*x+.55f*y*y);
          std::size_t index=0;
          while (index<count && candidates[index].priority>=priority) ++index;
          if (index==candidates.size()) continue;
          count=std::min(count+1,candidates.size());
          for (std::size_t j=count-1;j>index;--j)
            candidates[j]=candidates[j-1];
          candidates[index]={priority,{source,V{1.45f,.68f,.22f}*edge,reach}};
        }
      }
    }
    const float cutoff=count>light_budget?candidates[light_budget].priority:0.f;
    constexpr float transition_width=.04f;
    view.lights.clear();
    for (std::size_t i=0;i<std::min(count,light_budget);++i) {
      auto light=candidates[i].light;
      // At a rank crossover both contenders reach zero at their own fixture positions.
      const float t=std::clamp((candidates[i].priority-cutoff)/transition_width,0.f,1.f);
      light.colour*=t*t*(3.f-2.f*t);
      view.lights.push_back(light);
    }
  }

  glViewport(0,0,viewport_width,viewport_height);
  ps1_begin(view);
  if (stage==spec.stages.end()) { ps1_end(); return; }
  const V stone=hex_colour(palette.stone), tile=hex_colour(palette.roof), distant=hex_colour(palette.distant);
  const V lip=hex_colour(palette.lip), metal=hex_colour(palette.metal);
  // Both 5 rad/s crests and 2.5 rad/s pickup spins complete whole turns at this wrap.
  constexpr double visual_period=4.0*3.14159265358979323846/5.0;
  const float seconds=static_cast<float>(std::fmod(double(snap.tick)/ticks_per_second,visual_period));
  std::map<std::string,const Pose*> poses;
  for (const auto& p : snap.poses) poses[p.id]=&p;
  const bool bridge_released=std::any_of(snap.poses.begin(),snap.poses.end(),[](const Pose& p) {
    return !p.visible && p.phase=="released" && has(p.id,"-BRIDGE");
  });
  for (const auto& [id,cell] : spec.cells) {
    if (!included(id)) continue;
    if (const auto wet=stage_box(cell.data,"wet_stage_xyz")) {
      CollisionShape wet_volume;
      wet_volume.bounds=*wet;
      g.volume(wet_volume,seconds,true,world);
    }
    const float origin=float(cell.origin_x);
    const auto [first,last]=scenery_slots(cell);
    g.storm_sky(origin,first,last,world,view.sky,mist,sky_light);
    if (market) {
      const V rear=glm::mix(distant,glm::mix(view.sky,mist,.42f),.49f);
      for (int i=first;i<last;++i) {
        const V site=market_site(origin,i);
        const int variation=(i+6)%3;
        g.market_pavilion(at(identity,{site.x+2.4f,site.y+1.57f+float(variation)*.78f,-18.f}),
                          rear,glm::mix(rear,tile,.24f),glm::mix(rear,metal,.17f),false);
        const M pavilion=at(identity,site);
        g.market_pavilion(pavilion,distant*1.25f,tile*.99f,metal*.91f,true);
        if (variation!=1) {
          const V amber=glm::mix(metal,V{.74f,.42f,.20f},.50f);
          for (float bay : {-.57f,.57f})
            for (float gap : {-.075f,.075f})
              g.part(g.box,pavilion,{bay+gap,-.96f,.86f},{.083f,.60f,.035f},amber,.65f);
        }
      }
      continue;
    }
    const V haze=glm::mix(distant,glm::mix(view.sky,mist,.61f),.64f);
    const V far_eaves=glm::mix(haze,tile,.34f);
    const V far_trim=glm::mix(haze,metal,world==2?.24f:.15f);
    for (int i=first;i<last;++i) {
      const int ordinal=i<0?i+6:i;
      const float x=origin+.45f+i*5.34f;
      const float y=-1.05f+.83f*std::sin(i*2.4f+world);
      const float rise=1.74f+float((ordinal*3+world)%5)*.49f;
      g.skyline(at(identity,{x+2.31f,y+rise,-19.f-float(ordinal%3)*2.1f}),
                world,ordinal+1,haze,far_eaves,far_trim,true);
      g.skyline(at(identity,{x,y,-6.8f-float(ordinal%3)*1.5f}),
                world,ordinal,glm::mix(distant,stone,.13f),tile*.97f,metal*.89f,false);
    }
  }
  for (const auto& [id,shape] : spec.shapes) {
    if (!included(shape.cell)) continue;
    if (bridge_released && (has(id,"-BRIDGE") || has(shape.mask,"releasable"))) continue;
    const auto pose=poses.find(id);
    if (pose!=poses.end() && ((!pose->second->visible && pose->second->cell==snap.cell) ||
        has(pose->second->phase,"broken") ||
        pose->second->phase=="released" || pose->second->phase=="hidden")) continue;
    // Chart seals and fall kill planes are collision records. Drawing them as
    // architecture projects bars across seams and closes the view under gaps.
    if ((shape.kind=="wall" && shape.mask=="seal") ||
        (shape.kind=="hazard" && shape.mask=="lethal_terrain" &&
         std::string_view{id}.ends_with("/fall"))) continue;
    if (shape.mask=="seal") {
      if (market && camera==CameraMode::Gameplay) g.seal(shape.bounds,tile,lip,metal);
      else g.surface(shape,stone,lip,metal,false,world);
      continue;
    }
    if (tagged(shape,"wet") || tagged(shape,"water")) {
      if (!stage_box(spec.cells.at(shape.cell).data,"wet_stage_xyz")) g.volume(shape,seconds,true,world);
      continue;
    }
    if (tagged(shape,"HEAT") || tagged(shape,"heat")) { g.volume(shape,seconds,false); continue; }
    if (tagged(shape,"moving")) continue;
    const auto reward=spec.rewards.find(id);
    if (reward!=spec.rewards.end() &&
        (reward->second.feature.empty() || spec.enabled(reward->second.feature)) &&
        stage_box(source_record(reward->second),"source_box_xyz")) continue;
    if (tagged(shape,"terrain") || tagged(shape,"support") || tagged(shape,"shelf") ||
        tagged(shape,"solid") || tagged(shape,"ceiling") || tagged(shape,"wall") ||
        tagged(shape,"bridge") || tagged(shape,"BRIDGE") || tagged(shape,"optional_branch") ||
        tagged(shape,"catch") || tagged(shape,"seal")) {
      const bool spent=pose!=poses.end() && pose->second->phase=="spent";
      g.surface(shape,stone,lip,spent?stone:metal,market,world);
    }
  }
  for (const auto& [id,edge] : spec.edges) {
    if (edge.walk || !edge.has_aperture || !included(edge.from)) continue;
    if (!edge.feature.empty() && !spec.enabled(edge.feature)) continue;
    const auto center=(edge.aperture.min+edge.aperture.max)*.5;
    if (edge.kind=="Ordinary one-way" || edge.kind=="Terminal" || edge.kind=="Optional in-room" ||
        has(edge.kind,"Stage") || has(edge.kind,"stage") || has(edge.kind,"goal")) continue;
    g.jar(at(identity,{float(center.x),float(edge.aperture.min.y)+.10f,-.44f}),tile,metal);
  }
  const auto checkpoints=spec.cases.find("checkpoint_bindings");
  if (spec.enabled("checkpoint") && checkpoints!=spec.cases.end()) {
    const auto cp=checkpoints->find("CP-"+snap.stage);
    if (cp!=checkpoints->end() && included(field(*cp,"second_retry"))) {
      const V site=camera_point(*cp,"stage_xyz",V{0,0,0},0);
      const M root=at(identity,site+V{0,0,-.62f});
      g.link(g.rim,root,{0,0,0},{0,.73f,0},.061f,lip);
      g.lantern(at(root,{0,.82f,0}),.82f);
    }
  }
  for (const auto& [id,source] : spec.rewards) {
    if (!included(source.cell) || !source.has_pivot) continue;
    const auto current=poses.find(id);
    const Pose* pose=current==poses.end()?nullptr:current->second;
    const auto& data=source_record(source);
    if (!source.feature.empty() && !spec.enabled(source.feature)) continue;
    if (const auto block=stage_box(data,"source_box_xyz")) {
      if (has(source.kind,"Hidden") && (!pose || pose->phase!="spent")) continue;
      if (pose && (has(pose->phase,"broken") || (!pose->visible && source.cell==snap.cell))) continue;
      const auto shape=spec.shapes.find(id);
      const Bounds& solid=shape==spec.shapes.end()?*block:shape->second.bounds;
      const bool spent=pose && pose->phase=="spent";
      const bool bump=pose && pose->visible && pose->position.y>source.pivot.y+1e-4;
      const V tint=spent?stone:metal;
      // The bump signal changes glaze while the collision box stays at its authored height.
      g.block(solid,tint,spent,bump);
      continue;
    }
    if (!source.has_bounds) continue;
    const M root=at(identity,V(source.pivot+source.visual_offset));
    if (source.kind=="Delivery marker" || field(data,"kind")=="Delivery marker") {
      const bool has_exit=std::any_of(spec.edges.begin(),spec.edges.end(),[&](const auto& row) {
        const auto& edge=row.second;
        return edge.from==source.cell && edge.kind=="Ordinary one-way" &&
               (edge.feature.empty() || spec.enabled(edge.feature));
      });
      if (has_exit) g.vane(root,metal);
    } else if (field(data,"dependency")=="P01") {
      // Runtime marks unloaded poses invisible too. Avoid reconstructing a collectible
      // from a placement once the source's live state is unavailable.
      if (pose ? (!pose->visible || pose->phase!="disc") : (source.cell!=snap.cell || snap.tick!=0)) continue;
      if (has(source.kind,"Stem ledge")) {
        const M face=turn(root,pi/2,{1,0,0});
        g.part(g.rim,face,{0,0,0},{.24f,.10f,.10f},gold,.42f);
        g.part(g.rim,face,{0,.052f,0},{.17f,.014f,.073f},V{1,.76f,.31f},.49f);
      } else {
        g.pickup(root,{},"disc",seconds*2.5f);
      }
    }
  }
  for (const auto& [id,source] : spec.encounters) {
    if (!included(source.cell) || !source.has_pivot || poses.count(id)) continue;
    if (!source.feature.empty() && !spec.enabled(source.feature)) continue;
    const M root=at(identity,V(source.pivot));
    const std::string role=source.kind+" "+field(source_record(source),"role");
    if (id=="2-1-C-E01" || has(role,"vine")) g.vine(root,id=="2-1-C-E01"?6.3125f:3.4f);
    else if (source.has_bounds && has(role,"spring") && spec.enabled("platformer.spring") &&
             source.cell==snap.cell && snap.tick==0) g.device(source,V(source.pivot),true,stone,lip,metal);
    else if (source.has_bounds && has(role,"launcher")) g.device(source,V(source.pivot),false,stone,lip,metal);
  }
  for (const auto& [id,p] : poses) {
    if (!p->visible || !included(p->cell) || id==snap.courier.id || spec.rewards.count(id)) continue;
    auto source=spec.encounters.find(id);
    const Source* s=source==spec.encounters.end()?nullptr:&source->second;
    if (s && !s->feature.empty() && !spec.enabled(s->feature)) continue;
    const auto anim=animate_pose(snap,*p);
    const M m=turn(at(identity,V(p->position)),p->facing<0?pi:0,{0,1,0});
    std::string role=(s?s->kind+" "+field(source_record(*s),"role")+" ":"")+p->phase;
    std::transform(role.begin(),role.end(),role.begin(),[](unsigned char c){return char(std::tolower(c));});
    if (id=="2-1-C-E01" || has(role,"vine")) g.vine(m,id=="2-1-C-E01"?6.3125f:3.4f);
    else if (has(role,"lift") || has(role,"mover") || has(role,"support") || has(role,"platform") || has(role,"deck")) {
      if (s && s->has_bounds) {
        const V size(s->bounds.max-s->bounds.min);
        const Vec3 center=(s->bounds.min+s->bounds.max)*.5;
        const V offset{float(center.x-s->pivot.x),float(s->bounds.max.y-s->pivot.y),
                       float(center.z-s->pivot.z)};
        g.deck(at(identity,V(p->position)+offset),size,stone,lip,metal,market,true,world);
      }
    } else if (id=="5-1-C-E01" || has(role,"wing_carrier") || has(role,"shell") || has(role,"immune")) {
      const bool flier=id=="5-1-C-E01";
      const bool immune=has(role,"immune") || (snap.harder && s && field(s->data,"harder_family")=="immune_carrier");
      g.snail(m,anim,flier||(has(role,"wing")&&p->phase!="carrier"),immune,
              has(role,"inert")||p->phase=="slide",flier);
    } else if (has(id,"WARDEN") || has(role,"guardian")) g.guardian(m,anim,metal);
    else if (has(role,"swim")) g.swimmer(m,anim,role);
    else if (p->phase=="bead" || has(id,"/bead"))
      g.part(g.round,m,{0,0,0},{.36f,.36f,.36f},V{1,.46f,.096f},.71f);
    else if (has(role,"flame") || has(role,"projectile") || has(role,"shot") || has(role,"fireball") ||
             has(role,"hostile") || has(role,"friendly") || has(role,"lava_jumper") || id.rfind("fire/",0)==0)
      g.part(g.round,m,{0,0,0},{.37f,.23f,.23f},V{1,.38f,.085f},.85f);
    else if (has(role,"growth") || has(role,"ranged") || has(role,"star") || has(role,"life"))
      g.pickup(m,anim,role,seconds*2.5f);
    else if (id=="5-1-C-E02" || has(role,"dart") || has(role,"dropper"))
      g.flying(m,anim,id=="5-1-C-E02"||has(role,"dart"));
    else if (s && s->has_bounds && (has(role,"launcher") || has(role,"spring"))) {
      const bool spring=has(role,"spring");
      if (!spring || spec.enabled("platformer.spring")) g.device(*s,V(p->position),spring,stone,lip,metal);
    } else if (s && has(role,"rotating_bar")) {
      g.rotating_bar(*p,*s,snap.tick,metal);
    } else if (has(role,"jar")) {
      g.part(g.round,m,{0,.28f,0},{.57f,.61f,.47f},{.23f,.72f,.63f},.09f);
      g.part(g.round,m,{.21f,.25f,0},{.29f,.21f,.33f},ink,.035f);
      g.part(g.rim,m,{.21f,.16f,0},{.31f,.07f,.34f},V{.94f,.66f,.29f},.21f);
      for (float side : {-1.f,1.f}) {
        g.part(g.round,m,{.19f,.409f,side*.164f},{.074f,.105f,.068f},ink,.10f);
        g.part(g.round,m,{.203f,.412f,side*.192f},{.043f,.072f,.035f},V{.98f,.79f,.28f},.23f);
      }
    } else if (has(role,"pod")) {
      g.part(g.round,m,{0,0,0},{.40f,.42f,.40f},red);
      for (float x : {-.13f,0.f,.13f}) g.part(g.spike,m,{x,.24f,0},{.083f,.15f,.083f},ivory);
    } else if (p->phase=="child") g.walker(m,anim,"spiked_walker");
    else if (has(role,"walker") || has(role,"arc") || has(role,"spik") || has(role,"hatch")) g.walker(m,anim,role);
  }
  if (stage->number==4 && spec.enabled("kiln_result")) {
    const auto kilns=spec.cases.find("kilns");
    for (const auto& [id,cell] : spec.cells) {
      if (!included(id) || kilns==spec.cases.end() || !kilns->contains(id)) continue;
      const auto& data=kilns->at(id);
      const V release=camera_point(data,"release_coordinate_local",{float(cell.origin_x+25),0,0},float(cell.origin_x));
      const M lever=at(identity,release+V{0,0,-.62f});
      g.part(g.box,lever,{0,.20f,0},{.44f,.40f,.43f},stone);
      const float handle=bridge_released?.18f:-.14f;
      g.link(g.rim,lever,{0,.39f,0},{handle,.73f,0},.084f,metal);
      g.part(g.round,lever,{handle,.73f,0},{.14f,.14f,.14f},gold);
      const M kiln=at(identity,{static_cast<float>(cell.origin_x+29),0,-1.52f});
      g.arch(kiln,2.3f,2.6f,stone,tile,metal);
      if (snap.presentation_phase=="relight" || snap.presentation_phase=="dawn" || snap.presentation_phase=="outbound")
        g.lantern(at(kiln,{0,.87f,-.18f}),1.65f);
    }
  }
  g.courier(snap);
  ps1_end();
}
} // namespace roof_market

