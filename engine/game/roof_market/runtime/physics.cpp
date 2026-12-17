#include "detail.h"

namespace roof_market::runtime {
namespace {
struct Face { Vec3 n; double d; };

void roots(double c, double b, double a, double limit, std::vector<double>& marks) {
  auto add = [&](double t) { if (t > eps && t < limit-eps) marks.push_back(t); };
  if (std::abs(a) < eps) {
    if (std::abs(b) > eps) add(-c/b);
    return;
  }
  const double disc = b*b - 4*a*c;
  if (disc < 0) return;
  const double q = -.5*(b + std::copysign(std::sqrt(disc), b));
  if (std::abs(q) > eps) { add(q/a); add(c/q); }
  else add(-b/(2*a));
}
double minimum(Bounds b, Vec3 n) {
  return n.x*(n.x < 0 ? b.max.x : b.min.x)
       + n.y*(n.y < 0 ? b.max.y : b.min.y)
       + n.z*(n.z < 0 ? b.max.z : b.min.z);
}
bool is_solid(const CollisionShape& s) {
  return has(s.mask,"terrain") || has(s.mask,"support") || s.mask == "shelf" ||
         s.mask == "catch" || has(s.mask,"solid") || s.mask == "optional_branch" ||
         has(s.kind,"wall") || has(s.kind,"ceiling") || has(s.mask,"seal");
}
}

double plane(double p, double v, double a, double x, double limit, int direction) {
  if (std::abs(p-x) <= eps && (direction*v > eps || (std::abs(v)<eps && direction*a>eps))) return 0;
  std::vector<double> cuts{limit};
  roots(p-x,v,a*.5,limit,cuts);
  std::sort(cuts.begin(),cuts.end());
  for (double t : cuts) {
    if (std::abs(p+v*t+a*t*t*.5-x) < eps && direction*(v+a*t) > eps) return t;
  }
  return never;
}

Hit sweep(const Path& world, Bounds moving, const Solid& s, double limit, bool includes_overlap) {
  const auto p = world.relative(s.velocity);
  const auto end=p.at(limit);
  for (int axis=0;axis<3;++axis) {
    double lo=std::min(p.p[axis],end[axis]), hi=std::max(p.p[axis],end[axis]);
    if (std::abs(p.a[axis])>eps) {
      const double turn=-p.v[axis]/p.a[axis];
      if (turn>0 && turn<limit) {
        const double value=p.at(turn)[axis];
        lo=std::min(lo,value); hi=std::max(hi,value);
      }
    }
    if (lo+moving.min[axis]>s.bounds.max[axis]+eps ||
        hi+moving.max[axis]<s.bounds.min[axis]-eps) return {};
  }
  std::array<Face,8> faces{{
    {{-1,0,0}, -s.bounds.min.x}, {{1,0,0}, s.bounds.max.x},
    {{0,-1,0}, -s.bounds.min.y}, {{0,1,0}, s.bounds.max.y},
    {{0,0,-1}, -s.bounds.min.z}, {{0,0,1}, s.bounds.max.z},
    {{-s.slope,1,0}, s.intercept}, {{s.slope,-1,0}, s.thickness-s.intercept}
  }};
  const std::size_t count = s.profiled && std::abs(s.slope)>eps ? 8 : 6;
  std::vector<double> marks{0,limit};
  for (std::size_t i=0;i<count;++i) {
    auto& f = faces[i];
    f.d -= minimum(moving,f.n);
    roots(glm::dot(f.n,p.p)-f.d,glm::dot(f.n,p.v),.5*glm::dot(f.n,p.a),limit,marks);
  }
  std::sort(marks.begin(),marks.end());
  auto inside = [&](double t, double tolerance) {
    for (std::size_t i=0;i<count;++i)
      if (glm::dot(faces[i].n,p.at(t))-faces[i].d >= tolerance) return false;
    return true;
  };
  if (includes_overlap && inside(0,-eps)) return {0,{}};
  for (std::size_t i=0;i<marks.size();++i) {
    const double at = marks[i];
    const double after = i+1 < marks.size() ? marks[i+1] : at+1e-6;
    if (after-at < eps || !inside((at+after)*.5,-1e-11)) continue;
    if (i && inside((marks[i-1]+at)*.5,-1e-11)) continue;
    Vec3 normal{};
    int entries = 0;
    for (std::size_t j=0;j<count;++j) {
      const auto& f=faces[j];
      if (std::abs(glm::dot(f.n,p.at(at))-f.d)>2e-7) continue;
      const auto speed = glm::dot(f.n,p.velocity(at));
      if (speed < -eps || (std::abs(speed)<=eps && glm::dot(f.n,p.a)<-eps)) {
        // At an exact corner, entry had no positive overlap on the top.
        if (++entries == 1 || (normal.y>0 && f.n.y<=0)) normal = f.n;
      }
    }
    if (entries) return {at,normal};
  }
  return {};
}

bool clear(const std::vector<Solid>& solids, Bounds body, Vec3 root) {
  const auto b=translated(body,root);
  for (const auto& s:solids) {
    if (s.hidden || !overlap(b,s.bounds)) continue;
    if (!s.profiled) return false;
    const double x0=std::max(b.min.x,s.bounds.min.x);
    const double x1=std::min(b.max.x,s.bounds.max.x);
    const double y0=s.top(x0),y1=s.top(x1);
    if (b.min.y < std::max(y0,y1)-eps && b.max.y > std::min(y0,y1)-s.thickness+eps) return false;
  }
  return true;
}

const Json& source_data(const Source& source) {
  for (const auto key : {"record","event","authored"}) {
    const auto& value = field(source.data,key);
    if (value.is_object()) return value;
  }
  return source.data;
}

const Json& kiln(const CampaignSpec& spec, const std::string& cell) {
  static const Json missing;
  for (const auto* root : {&spec.tables,&spec.cases}) {
    const auto& records=field(*root,"kilns");
    const auto entry=records.is_object() ? records.find(cell) : records.end();
    if (entry!=records.end()) return *entry;
  }
  return missing;
}

std::vector<Solid> terrain(const CampaignSpec& spec, const AttemptState& state,
                           const std::set<std::string>& cells, const std::vector<glm::dvec2>& windows) {
  std::vector<Solid> result;
  for (const auto& [id, shape]:spec.shapes) {
    if (!cells.count(shape.cell) || !is_solid(shape) || has(shape.mask,"moving")) continue;
    if (field(field(state.runtime,"blocks"),id.c_str()) == "broken") continue;
    if (string(state.runtime,"result")=="bridge" && (has(id,"BRIDGE") || has(shape.mask,"releasable"))) continue;
    const auto reward = spec.rewards.find(id);
    const bool hidden=reward!=spec.rewards.end() && has(reward->second.kind,"Hidden") &&
                      field(field(state.runtime,"used"),id.c_str()).is_null();
    if (shape.profile.size()<2) {
      result.push_back({id,shape.cell,shape.mask,shape.bounds,{},0,0,0,false,hidden});
      continue;
    }
    const double thickness=number(shape.data,"thickness",.5);
    for (std::size_t i=1;i<shape.profile.size();++i) {
      auto a=shape.profile[i-1], b=shape.profile[i];
      if (a.x>b.x) std::swap(a,b);
      if (b.x-a.x<eps) continue;
      if (shape.profile.size()>32 && !windows.empty() &&
          std::none_of(windows.begin(),windows.end(),[&](const glm::dvec2& window) {
            return a.x<=window.y && b.x>=window.x;
          })) continue;
      const double slope=(b.y-a.y)/(b.x-a.x);
      Bounds bounds{{a.x,std::min(a.y,b.y)-thickness,shape.bounds.min.z},
                    {b.x,std::max(a.y,b.y),shape.bounds.max.z}};
      result.push_back({id,shape.cell,shape.mask,bounds,{},slope,a.y-slope*a.x,thickness,true,hidden});
    }
  }
  for (const auto& [id, r]:spec.rewards) {
    if (!cells.count(r.cell) || field(field(state.runtime,"blocks"),id.c_str())=="broken") continue;
    const Bounds b=box(field(source_data(r),"source_box_xyz"));
    if (!overlap(b,b)) continue;
    if (std::any_of(result.begin(),result.end(),[&](const Solid& s){return s.id==id;})) continue;
    const bool hidden=has(r.kind,"Hidden") && field(field(state.runtime,"used"),id.c_str()).is_null();
    result.push_back({id,r.cell,"bump_solid",b,{},0,0,0,false,hidden});
  }
  return result;
}

} // namespace roof_market::runtime
