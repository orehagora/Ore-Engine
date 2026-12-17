#pragma once
#include "procedural_moba.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <limits>
#include <iterator>
#include <utility>

namespace PM { bool frontierDrySweep(const Match&, V, V); }

namespace PM::Frontier {
struct Route {
    std::vector<V> path;
    V center, forward, side;
    int region, lane, trail;
    bool exit=false;
    int branch=0;
};
struct Solid {
    V center, forward;
    float halfLength, halfDepth;
    int region, kind;
};

namespace Detail {
using P = glm::dvec2;
constexpr double buffer = 10.5, capital = 26., sagitta = .025;

struct MetricPoint { float x, y; };
struct PathData { int first, count; };
struct SolidData { float x, y, halfLength, halfDepth; int kind; };
struct SiteData { int firstPath, endPath, firstSolid, endSolid; };
struct ExitData { int lane, trail, offset; };
#include "pm_frontier_individual.inl"
static_assert(std::size(individualSites)==35+68 && std::size(individualPaths)==238 &&
              std::size(individualExits)==111);

template<class T> inline T left(T v) { return T(-v.y, v.x); }
template<class T> inline auto cross(T a, T b) { return a.x*b.y-a.y*b.x; }
template<class T> inline auto norm2(T v) { return glm::dot(v, v); }
template<class T> inline T nearest(T p, T a, T b) {
    const T d = b-a;
    auto length2 = norm2(d);
    return length2 > 0 ? a+d*std::clamp(glm::dot(p-a,d)/length2, decltype(length2)(0), decltype(length2)(1)) : a;
}
inline void append(std::vector<P>& points, P p) {
    if (points.empty() || norm2(p-points.back()) > 1e-16) points.push_back(p);
}
inline void arc(std::vector<P>& points, P center, P a, P b, double radius) {
    const double begin = std::atan2(a.y-center.y,a.x-center.x);
    const double end = std::atan2(b.y-center.y,b.x-center.x);
    const double sweep = std::fmod(begin-end+2.*std::acos(-1.),2.*std::acos(-1.));
    const int count = std::max(1,int(std::ceil(sweep/(2.*std::acos(1.-sagitta/radius)))));
    append(points,a);
    for (int i=1; i<count; ++i) {
        const double angle = begin-sweep*i/count;
        append(points,center+radius*P(std::cos(angle),std::sin(angle)));
    }
    append(points,b);
}
inline P circleExit(P a, P b, P center) {
    const P d=b-a, offset=a-center;
    const double aa=norm2(d), bb=glm::dot(offset,d);
    return a+d*((-bb+std::sqrt(std::max(0.,bb*bb-aa*(norm2(offset)-capital*capital))))/aa);
}
inline std::vector<P> shoulder(const Lane& lane, bool reverse, P start, P finish) {
    const auto at = [&](size_t i) { return P(lane.path[reverse ? lane.path.size()-1-i : i]); };
    const size_t last=lane.path.size()-1;
    std::vector<P> out;
    out.reserve(last+1);
    append(out,at(0)+buffer*left(glm::normalize(at(1)-at(0))));
    for (size_t i=1; i<last; ++i) {
        const P p=at(i), before=left(glm::normalize(p-at(i-1))), after=left(glm::normalize(at(i+1)-p));
        if (cross(before,after)<-1e-10) arc(out,p,p+buffer*before,p+buffer*after,buffer);
        else append(out,p+buffer*(before+after)/(1.+glm::dot(before,after)));
    }
    append(out,at(last)+buffer*left(glm::normalize(at(last)-at(last-1))));
    // Both offset endpoints are inside their capital. Keep the circle intersections as shared vertices.
    size_t first=0, end=out.size()-1;
    while (first<end && norm2(out[first+1]-start)<=capital*capital) ++first;
    while (end>first+1 && norm2(out[end-1]-finish)<=capital*capital) --end;
    out[first]=circleExit(out[first],out[first+1],start);
    out[end]=circleExit(out[end],out[end-1],finish);
    return {out.begin()+first,out.begin()+end+1};
}

struct Bounds {
    P low, high;
    double distance2(P p) const { return norm2(p-glm::clamp(p,low,high)); }
};
struct Node {
    Bounds bounds;
    int begin, end, right=0;
};
struct Hit {
    P point{};
    double distance2=std::numeric_limits<double>::infinity();
    int edge=-1;
};
struct Geometry {
    std::vector<V> polygon;
    std::vector<Node> tree;
    std::vector<Route> routes;
    std::vector<Solid> solids;
    std::vector<std::pair<float,int>> solidStations;
    float solidReach=0.f;

    P vertex(int index) const { return P(polygon[index % int(polygon.size())]); }
    int index(int first, int last) {
        Bounds bounds{vertex(first),vertex(first)};
        for (int i=first+1; i<=last; ++i) {
            bounds.low=glm::min(bounds.low,vertex(i));
            bounds.high=glm::max(bounds.high,vertex(i));
        }
        const int id=int(tree.size());
        tree.push_back({bounds,first,last});
        if (last-first>8) {
            const int mid=(first+last)/2;
            index(first,mid);
            const int right=index(mid,last);
            tree[id].right=right;
        }
        return id;
    }
    void find(P p, int id, Hit& hit) const {
        const auto& node=tree[id];
        if (node.bounds.distance2(p)>hit.distance2) return;
        if (node.right) {
            int first=id+1, second=node.right;
            if (tree[first].bounds.distance2(p)>tree[second].bounds.distance2(p)) std::swap(first,second);
            find(p,first,hit);
            find(p,second,hit);
            return;
        }
        for (int i=node.begin; i<node.end; ++i) {
            const P q=nearest(p,vertex(i),vertex(i+1));
            const double d2=norm2(q-p);
            if (d2<hit.distance2 || (d2==hit.distance2 && i<hit.edge)) hit={q,d2,i};
        }
    }
    P inward(const Hit& h) const {
        const int count=int(polygon.size());
        const P a=vertex(h.edge), b=vertex(h.edge+1);
        P direction=glm::normalize(b-a);
        if (norm2(h.point-a)<1e-16) direction+=glm::normalize(a-vertex(h.edge+count-1));
        if (norm2(h.point-b)<1e-16) direction+=glm::normalize(vertex(h.edge+2)-b);
        return -glm::normalize(left(direction));
    }
    Hit closest(P p) const {
        Hit hit;
        find(p,0,hit);
        return hit;
    }
    float margin(V p) const {
        const auto hit=closest(P(p));
        const double sign=glm::dot(P(p)-hit.point,inward(hit))>=0 ? 1. : -1.;
        return float(sign*std::sqrt(hit.distance2));
    }
};

inline int trailStation(const Lane& lane, V mouth) {
    // Native lanes share their longitudinal sample indices with the trail mouths.
    const float diagonal=mouth.x+mouth.y;
    const auto it=std::lower_bound(lane.path.begin(),lane.path.end(),diagonal,
        [](V p,float along) { return p.x+p.y<along; });
    return int(it-lane.path.begin());
}

inline bool clearSpan(const Geometry&, V, V, float);
inline bool within(const Geometry&, V, V, float, float, float);

inline std::vector<V> exitPath(const Lane& lane, const Lane& opposite, int mouth,
                               int offset, float insetFraction) {
    const float origin=lane.dist[mouth], end=origin+offset;
    const float bend=origin+float(offset)/3.f;
    std::vector<float> stations{bend};
    for (auto it=std::upper_bound(lane.dist.begin(),lane.dist.end(),std::min(origin,end));
         it!=lane.dist.end() && *it<std::max(origin,end); ++it) stations.push_back(*it);
    std::sort(stations.begin(),stations.end());
    if (offset<0) std::reverse(stations.begin(),stations.end());

    std::vector<V> path{glm::mix(lane.path[mouth],opposite.path[mouth],insetFraction)};
    const float inset=glm::distance(path.front(),lane.path[mouth]);
    for (float s:stations) {
        const int i=int(std::lower_bound(lane.dist.begin(),lane.dist.end(),s)-lane.dist.begin());
        const float t=(s-lane.dist[i-1])/(lane.dist[i]-lane.dist[i-1]);
        const V target=lane.at(s), other=glm::mix(opposite.path[i-1],opposite.path[i],t);
        const float progress=std::clamp((s-bend)/(end-bend),0.f,1.f);
        const float taper=1.f-progress*progress*(3.f-2.f*progress);
        // Keep the bend at the specified inset, bounded by the live gap width.
        const float fraction=std::min(inset/glm::distance(target,other),.49f)*taper;
        const V point=glm::mix(target,other,fraction);
        if (point!=path.back()) path.push_back(point);
    }
    path.push_back(lane.at(end));
    // Every crossed native vertex splits the path. Between stations the gap is
    // a convex strip bounded by the two lane segments, so the chords stay inside.
    return path;
}

inline V pathMiddle(const std::vector<V>& path) {
    float length=0.f;
    for (size_t i=1; i<path.size(); ++i) length+=glm::distance(path[i-1],path[i]);
    float remaining=length*.5f;
    for (size_t i=1; i<path.size(); ++i) {
        const float span=glm::distance(path[i-1],path[i]);
        if (remaining<=span && span>0.f) return glm::mix(path[i-1],path[i],remaining/span);
        remaining-=span;
    }
    return path.back();
}
inline double laneDistance2(const Lane& lane, V point) {
    const P p(point);
    double best=std::numeric_limits<double>::infinity();
    for (size_t i=1; i<lane.path.size(); ++i)
        best=std::min(best,norm2(nearest(p,P(lane.path[i-1]),P(lane.path[i]))-p));
    return best;
}
inline Geometry make(const Match& m) {
    Geometry g;
    auto first=shoulder(m.lanes.front(),false,P(m.base[0]),P(m.base[1]));
    const auto last=shoulder(m.lanes.back(),true,P(m.base[1]),P(m.base[0]));
    arc(first,P(m.base[1]),first.back(),last.front(),capital);
    for (P p:last) append(first,p);
    arc(first,P(m.base[0]),first.back(),first.front(),capital);
    first.pop_back(); // closing edge is implicit
    for (P p:first) {
        if (g.polygon.empty() || g.polygon.back()!=V(p)) g.polygon.push_back(V(p));
    }
    if (g.polygon.back()==g.polygon.front()) g.polygon.pop_back();
    g.index(0,int(g.polygon.size()));
    const auto addSite=[&](int index, int region, int lane, int trail, V center, V forward,
                           V side, const auto& socket) {
        const auto& site=individualSites[index];
        for (int i=site.firstPath; i<site.endPath; ++i) {
            const auto& source=individualPaths[i];
            Route route{{},center,forward,side,region,lane,trail,false,i-site.firstPath};
            route.path.reserve(source.count);
            for (int j=source.first; j<source.first+source.count; ++j) {
                const auto& p=individualPoints[individualPointIds[j]];
                route.path.push_back(socket(p.x,p.y));
            }
            g.routes.push_back(std::move(route));
        }
        for (int i=site.firstSolid; i<site.endSolid; ++i) {
            const auto& solid=individualSolids[i];
            g.solids.push_back({socket(solid.x,solid.y),forward,solid.halfLength,
                                solid.halfDepth,region,solid.kind});
        }
    };
    for (int i=0; i<int(m.lanes.size()); ++i) {
        const Lane& lane=m.lanes[i];
        const size_t mid=lane.path.size()/2;
        const int adjacent=(i==0 || (i%2==0 && i+1<int(m.lanes.size()))) ? i+1 : i-1;
        const float station=lane.dist[mid];
        const auto forwardAt=[&](float s) { return glm::normalize(lane.at(s+.5f)-lane.at(s-.5f)); };
        const V center=lane.path[mid], forward=forwardAt(station);
        const V toward=m.lanes[adjacent].path[mid]-center;
        const float sign=glm::dot(left(forward),toward)>=0 ? 1.f : -1.f;
        const V side=sign*left(forward);
        const auto socket=[&](float s,float across) {
            return lane.at(station+s)+across*sign*left(forwardAt(station+s));
        };
        addSite(i,i/7,i,-1,center,forward,side,socket);
    }
    for (int i=0; i<int(m.trails.size()); ++i) {
        const Trail& trail=m.trails[i];
        const V center=trail.center, forward=glm::normalize(trail.b-trail.a);
        const double lower=laneDistance2(m.lanes[trail.lane],center);
        const double upper=laneDistance2(m.lanes[trail.lane+1],center);
        const int region=(trail.lane+(upper<lower))/7;
        const V side=left(forward);
        const auto socket=[&](float s,float across) { return center+s*forward+across*side; };
        addSite(35+i,region,trail.lane,i,center,forward,side,socket);
    }
    for (int i=0; i<int(g.solids.size()); ++i) {
        const V p=g.solids[i].center;
        g.solidReach=std::max(g.solidReach,g.solids[i].halfLength+g.solids[i].halfDepth);
        g.solidStations.emplace_back(p.x+p.y,i);
    }
    std::sort(g.solidStations.begin(),g.solidStations.end());
    for (const auto& exit:individualExits) {
        const auto& trail=m.trails[exit.trail];
        const bool upper=exit.lane!=trail.lane;
        const Lane& lane=m.lanes[exit.lane], &opposite=m.lanes[trail.lane+!upper];
        const V mouth=upper ? trail.b : trail.a;
        const int station=trailStation(lane,mouth);
        const float fraction=std::min(.18f,23.f/glm::distance(trail.a,trail.b));
        std::vector<V> path;
        for (float scale:{1.f,.9f,.8f,.7f,.6f,.5f}) {
            path=exitPath(lane,opposite,station,exit.offset,fraction*scale);
            bool safe=true;
            float margin=g.margin(path.front());
            for (size_t i=1; safe && i<path.size(); ++i) {
                const float next=g.margin(path[i]);
                safe=within(g,path[i-1],path[i],1.6f,margin,next) &&
                     clearSpan(g,path[i-1],path[i],2.35f);
                margin=next;
            }
            if (safe) break;
        }
        const int region=g.routes[individualSites[35+exit.trail].firstPath].region;
        const V center=pathMiddle(path), forward=glm::normalize(path.back()-path.front());
        g.routes.push_back({std::move(path),center,forward,left(forward),
                            region,exit.lane,exit.trail,true});
    }
    return g;
}
inline const Geometry& geometry(const Match& m) {
    static const Geometry empty;
    if (m.n!=120 || m.lanes.size()!=35 || m.trails.size()!=68 || m.lanes.front().path.size()<2 ||
        m.lanes.back().path.size()!=m.lanes.front().path.size()) return empty;
    struct Cache {
        std::weak_ptr<State> sim;
        const Match* match=nullptr;
        const V* lane=nullptr;
        size_t trails=0;
        int seed=-1;
        Geometry data;
    };
    // Setup replaces State and the native paths. Simulation leaves both sets of route coordinates fixed.
    thread_local Cache cache;
    if (cache.match!=&m || cache.lane!=m.lanes.front().path.data() || cache.seed!=m.seed ||
        cache.trails!=m.trails.size() || cache.sim.owner_before(m.sim) || m.sim.owner_before(cache.sim)) {
        cache.data=make(m);
        cache.sim=m.sim;
        cache.match=&m;
        cache.lane=m.lanes.front().path.data();
        cache.trails=m.trails.size();
        cache.seed=m.seed;
    }
    return cache.data;
}
} // namespace Detail

// Clockwise in match coordinates. Edge i runs from vertex i to (i+1) modulo vertex count.
inline const std::vector<V>& boundary(const Match& m) { return Detail::geometry(m).polygon; }
inline std::vector<Route> routes(const Match& m) { return Detail::geometry(m).routes; }
inline std::vector<Solid> solids(const Match& m) { return Detail::geometry(m).solids; }

inline float margin(const Match& m, V point) {
    const auto& g=Detail::geometry(m);
    if (g.tree.empty()) return std::numeric_limits<float>::infinity();
    return g.margin(point);
}
inline V clampPoint(const Match& m, V point, float inset=0.f) {
    const auto& g=Detail::geometry(m);
    if (g.tree.empty()) return point;
    Detail::P p(point);
    const double target=std::max(0.f,inset);
    for (int i=0; i<32; ++i) {
        const auto hit=g.closest(p);
        const Detail::P normal=g.inward(hit), delta=p-hit.point;
        const double sign=glm::dot(delta,normal)>=0 ? 1. : -1.;
        const double distance=std::sqrt(hit.distance2);
        if (sign*distance>=target) break;
        if (target==0.) return V(hit.point);
        const Detail::P direction=distance>1e-8 ? (sign/distance)*delta : normal;
        p=hit.point+(target+.001)*direction;
    }
    return V(p);
}

namespace Detail {
inline bool boxHit(P a, P b, P half, double* entry=nullptr) {
    const P d=b-a;
    double enter=0., exit=1.;
    for (int axis=0; axis<2; ++axis) {
        if (std::abs(d[axis])<1e-10) {
            if (std::abs(a[axis])>half[axis]) return false;
            continue;
        }
        double first=(-half[axis]-a[axis])/d[axis], last=(half[axis]-a[axis])/d[axis];
        if (first>last) std::swap(first,last);
        enter=std::max(enter,first);
        exit=std::min(exit,last);
        if (enter>exit) return false;
    }
    if (entry) *entry=enter;
    return true;
}
inline P local(const Solid& solid, V point) {
    const P offset=P(point)-P(solid.center), forward(solid.forward);
    return {glm::dot(offset,forward),cross(forward,offset)};
}
inline double solidDistance2(const Solid& solid, V a, V b) {
    const P start=local(solid,a), end=local(solid,b), half(solid.halfLength,solid.halfDepth);
    if (boxHit(start,end,half)) return 0.;
    double best=std::min(norm2(start-glm::clamp(start,-half,half)),
                         norm2(end-glm::clamp(end,-half,half)));
    for (double x:{-half.x,half.x}) for (double y:{-half.y,half.y}) {
        const P corner(x,y);
        best=std::min(best,norm2(corner-nearest(corner,start,end)));
    }
    return best;
}
inline bool within(const Geometry& g, V a, V b, float width, float ma, float mb) {
    if (std::min(ma,mb)<width) return false;
    const float length=glm::length(b-a);
    // Signed distance is 1-Lipschitz. Use both endpoint bounds before subdividing.
    if (ma+mb>=2*width+length) return true;
    if (length<.002f) return false;
    const V mid=(a+b)*.5f;
    const float mm=g.margin(mid);
    return within(g,a,mid,width,ma,mm) && within(g,mid,b,width,mm,mb);
}
inline bool clearSpan(const Geometry& g, V a, V b, float clearance) {
    const V low=glm::min(a,b), high=glm::max(a,b);
    // The greatest x+y reach is at most sqrt(2) times the radial reach of a landmark.
    const float stationReach=1.415f*(g.solidReach+clearance);
    auto candidate=std::lower_bound(g.solidStations.begin(),g.solidStations.end(),
                                    std::pair{low.x+low.y-stationReach,-1});
    for (; candidate!=g.solidStations.end() && candidate->first<=high.x+high.y+stationReach; ++candidate) {
        const auto& solid=g.solids[candidate->second];
        const float reach=solid.halfLength+solid.halfDepth+clearance;
        const V delta=solid.center-glm::clamp(solid.center,low,high);
        if (norm2(delta)>reach*reach) continue;
        if (solidDistance2(solid,a,b)<double(clearance)*clearance) return false;
    }
    return true;
}
inline bool clearPath(const Geometry& g, const std::vector<V>& path, float halfWidth) {
    if (path.size()<2) return false;
    float ma=g.margin(path.front());
    for (size_t i=1; i<path.size(); ++i) {
        const float mb=g.margin(path[i]);
        if (!within(g,path[i-1],path[i],halfWidth,ma,mb) ||
            !clearSpan(g,path[i-1],path[i],halfWidth+.75f)) return false;
        ma=mb;
    }
    return true;
}
inline bool traverse(const Match& m, const Geometry& g, const std::vector<V>& path, V side) {
    constexpr float displacement=10.f, actor=.45f;
    for (float jitter:{-.5f,0.f,.5f}) for (bool reverse:{false,true}) {
        const auto point=[&](size_t i) {
            const size_t j=reverse ? path.size()-1-i : i;
            return path[j]+jitter*side;
        };
        V a=point(0);
        for (size_t i=1; i<path.size(); ++i) {
            const V end=point(i);
            // Continuous sweeps also cover arbitrarily short walking steps on this segment.
            const int steps=std::max(1,int(std::ceil(glm::length(end-a)/displacement)));
            const V start=a;
            for (int step=1; step<=steps; ++step) {
                const V b=glm::mix(start,end,float(step)/steps);
                if (!within(g,a,b,actor,g.margin(a),g.margin(b)) ||
                    !clearSpan(g,a,b,actor) || !frontierDrySweep(m,a,b)) return false;
                a=b;
            }
        }
    }
    return true;
}

inline bool verifySite(const Match& m, const Geometry& g, int index, V side,
                       const std::vector<V>& direct) {
    const auto& site=individualSites[index];
    const int count=site.endPath-site.firstPath;
    std::vector<bool> connected(count);
    const auto contains=[](const std::vector<V>& path,V point) {
        return std::find(path.begin(),path.end(),point)!=path.end();
    };
    for (int j=0; j<count; ++j) {
        const auto& route=g.routes[site.firstPath+j];
        if (route.exit || route.branch!=j || route.trail!=(index<35 ? -1 : index-35) ||
            route.lane!=(index<35 ? index : m.trails[index-35].lane) ||
            !clearPath(g,route.path,1.6f) || !traverse(m,g,route.path,side)) return false;
        for (const V endpoint:{route.path.front(),route.path.back()}) {
            if (contains(direct,endpoint)) {
                connected[j]=true;
                continue;
            }
            bool shared=false;
            for (int k=0; k<count; ++k)
                if (k!=j && contains(g.routes[site.firstPath+k].path,endpoint)) shared=true;
            if (!shared) return false;
        }
    }
    // Each branch was swept forward and backward. Follow only exact shared
    // vertices, including interior vertices of parent branches.
    for (int pass=0; pass<count; ++pass) {
        for (int j=0; j<count; ++j) {
            if (connected[j]) continue;
            const auto& path=g.routes[site.firstPath+j].path;
            for (int k=0; k<count; ++k) {
                if (!connected[k]) continue;
                const auto& parent=g.routes[site.firstPath+k].path;
                if (std::any_of(path.begin(),path.end(),[&](V p) { return contains(parent,p); })) {
                    connected[j]=true;
                    break;
                }
            }
        }
    }
    return std::all_of(connected.begin(),connected.end(),[](bool linked) { return linked; }) &&
           traverse(m,g,direct,side);
}

inline void addDirectMouths(const Geometry& g, int index, std::vector<V>& direct) {
    const auto& site=individualSites[index];
    for (int i=site.firstPath; i<site.endPath; ++i) {
        const auto& source=individualPaths[i];
        for (int j=0; j<source.count; ++j)
            if (individualPoints[individualPointIds[source.first+j]].y==0.f)
                direct.push_back(g.routes[i].path[j]);
    }
}

inline void orderDirect(std::vector<V>& direct, V axis) {
    std::sort(direct.begin(),direct.end(),[&](V a,V b) { return glm::dot(a,axis)<glm::dot(b,axis); });
    direct.erase(std::unique(direct.begin(),direct.end()),direct.end());
}

inline bool verifyExitJunctions(const Match& m, const Geometry& g, const Route& route,
                               const Trail& trail, const Lane& lane, float mouth) {
    const V start=route.path.front(), end=route.path.back();
    for (bool forward:{false,true}) {
        const V approach=forward ? trail.a : trail.b;
        const float distance=glm::distance(start,approach);
        const V trailPoint=glm::mix(start,approach,std::min(3.f/distance,1.f));
        const std::vector<V> camp{trailPoint,start,route.path[1]};
        std::vector<V> join{route.path[route.path.size()-2],end};
        const float finish=mouth+(forward ? 3.f : -3.f);
        const size_t first=std::upper_bound(lane.dist.begin(),lane.dist.end(),
                                          std::min(mouth,finish))-lane.dist.begin();
        for (size_t i=first; i<lane.dist.size() && lane.dist[i]<std::max(mouth,finish); ++i)
            join.push_back(lane.path[i]);
        if (!forward) std::reverse(join.begin()+2,join.end());
        // Sweep only real connectors. There is no chord between the two mouths.
        join.push_back(lane.at(finish));
        if (!traverse(m,g,camp,route.side) || !traverse(m,g,join,route.side)) return false;
    }
    return true;
}

inline V atDiagonal(const Lane& lane, float diagonal) {
    const auto it=std::lower_bound(lane.path.begin(),lane.path.end(),diagonal,
        [](V p,float along) { return p.x+p.y<along; });
    if (it==lane.path.begin()) return *it;
    if (it==lane.path.end()) return lane.path.back();
    const V a=*(it-1), b=*it;
    return glm::mix(a,b,std::clamp((diagonal-a.x-a.y)/(b.x+b.y-a.x-a.y),0.f,1.f));
}
} // namespace Detail

inline bool verify(const Match& m) {
    if (m.n!=120) return true;
    const auto& g=Detail::geometry(m);
    const auto fail=[&](const char* check,int id) {
        std::printf("frontier seed %d: FAIL %s %d\n",m.seed,check,id);
        return false;
    };
    if (g.polygon.empty() || g.routes.size()!=std::size(Detail::individualPaths)+
         std::size(Detail::individualExits) || g.solids.size()!=std::size(Detail::individualSolids))
        return fail("geometry counts",0);
    for (int outer:{0,34}) {
        const auto& lane=m.lanes[outer];
        for (float s=0; s<lane.length; s+=4.f) {
            const V p=lane.at(s);
            if (glm::distance(p,m.base[0])<37.f || glm::distance(p,m.base[1])<37.f) continue;
            const auto tangent=glm::normalize(lane.at(s+.5f)-lane.at(s-.5f));
            const V outward=(outer==0 ? 1.f : -1.f)*Detail::left(tangent);
            const float shoulderGap=margin(m,p+4.49f*outward);
            if (shoulderGap<5.f || shoulderGap>9.f)
                return fail("outer shoulder clearance",outer+1);
        }
    }
    for (int i=0; i<int(m.lanes.size()); ++i) {
        const auto& lane=m.lanes[i];
        if (!Detail::clearPath(g,lane.path,2.f)) return fail("lane tread clearance",i+1);
        if (lane.path.front()!=m.lanes.front().path.front() ||
            lane.path.back()!=m.lanes.front().path.back()) return fail("lane capital connection",i+1);
        const auto& site=Detail::individualSites[i];
        const auto& route=g.routes[site.firstPath];
        std::vector<V> direct;
        Detail::addDirectMouths(g,i,direct);
        if (direct.empty()) return fail("lane mouths",i+1);
        Detail::orderDirect(direct,V(1.f));
        const float start=direct.front().x+direct.front().y, end=direct.back().x+direct.back().y;
        const int first=Detail::trailStation(lane,direct.front());
        for (size_t j=first; j<lane.path.size(); ++j) {
            const V p=lane.path[j];
            const float along=p.x+p.y;
            if (along>=end) break;
            if (along>start) direct.push_back(p);
        }
        Detail::orderDirect(direct,V(1.f));
        if (!Detail::verifySite(m,g,i,route.side,direct)) return fail("lane graph or traversal",i+1);
    }
    for (int i=0; i<int(m.trails.size()); ++i) {
        const auto& trail=m.trails[i];
        const auto& entry=g.routes[Detail::individualSites[35+i].firstPath];
        std::vector<V> direct{trail.a,trail.center,trail.b};
        Detail::addDirectMouths(g,35+i,direct);
        for (size_t j=std::size(Detail::individualPaths); j<g.routes.size(); ++j) {
            const auto& exit=g.routes[j];
            if (exit.trail==i) direct.push_back(exit.path.front());
        }
        Detail::orderDirect(direct,entry.forward);
        if (direct.front()!=trail.a || direct.back()!=trail.b ||
            Detail::laneDistance2(m.lanes[trail.lane],trail.a)>.000001 ||
            Detail::laneDistance2(m.lanes[trail.lane+1],trail.b)>.000001 ||
            !Detail::clearPath(g,direct,1.6f) || !Detail::verifySite(m,g,35+i,entry.side,direct))
            return fail(i==37 ? "J19E graph or traversal" : "camp graph or traversal",i+1);
        for (const auto& solid:g.solids)
            if (Detail::solidDistance2(solid,trail.center,trail.center)<9.)
                return fail("camp fight pad",i+1);
    }
    for (size_t i=0; i<std::size(Detail::individualExits); ++i) {
        const auto& spec=Detail::individualExits[i];
        const auto& route=g.routes[std::size(Detail::individualPaths)+i];
        const auto& trail=m.trails[spec.trail];
        const auto& lane=m.lanes[spec.lane];
        const V mouth=spec.lane==trail.lane ? trail.a : trail.b;
        const int station=Detail::trailStation(lane,mouth);
        const V start=route.path.front();
        if (!route.exit || route.trail!=spec.trail || route.lane!=spec.lane ||
            route.path.back()!=lane.at(lane.dist[station]+spec.offset) ||
            glm::distance(start,Detail::nearest(start,trail.a,trail.b))>.002f ||
            !Detail::clearPath(g,route.path,1.6f) || !Detail::traverse(m,g,route.path,route.side) ||
            !Detail::verifyExitJunctions(m,g,route,trail,lane,lane.dist[station]+spec.offset))
            return fail("exit graph or traversal",int(i)+1);
        for (V p:route.path) {
            const float diagonal=p.x+p.y;
            const V a=Detail::atDiagonal(m.lanes[trail.lane],diagonal);
            const V b=Detail::atDiagonal(m.lanes[trail.lane+1],diagonal);
            if (glm::distance(p,Detail::nearest(p,a,b))>.004f)
                return fail("exit crossed gap edge",int(i)+1);
        }
    }
    for (int i=0; i<int(g.solids.size()); ++i) {
        const auto& solid=g.solids[i];
        const V side=Detail::left(solid.forward);
        V corners[4];
        for (int j=0; j<4; ++j) {
            corners[j]=solid.center+(j<2 ? -1.f : 1.f)*solid.halfLength*solid.forward+
                       (j==0 || j==3 ? -1.f : 1.f)*solid.halfDepth*side;
        }
        for (int j=0; j<4; ++j) {
            const V a=corners[j], b=corners[(j+1)%4];
            if (!Detail::within(g,a,b,0.f,margin(m,a),margin(m,b))) return fail("solid outside perimeter",i+1);
        }
        for (const auto& unit:m.units) {
            if ((unit.kind==Inner || unit.kind==Outer) &&
                Detail::solidDistance2(solid,unit.pos,unit.pos)<121.)
                return fail("solid in turret threat disc",i+1);
        }
        // A full dash across a thin obstacle can have two clear endpoints.
        double contact=0.;
        const V a=solid.center-5.f*side,b=solid.center+5.f*side;
        if (!Detail::boxHit(Detail::local(solid,a),Detail::local(solid,b),
                            Detail::P(solid.halfLength+.45f,solid.halfDepth+.45f),&contact) ||
            contact<=0. || contact>=1.) return fail("solid sweep",i+1);
    }
    for (int i=0; i<int(g.polygon.size()); ++i) {
        const V a=g.polygon[i], b=g.polygon[(i+1)%g.polygon.size()];
        const V edge=b-a;
        if (Detail::norm2(edge)<1e-6f) continue;
        const V outward=Detail::left(glm::normalize(edge)), middle=(a+b)*.5f;
        const V outside=middle+5.f*outward;
        const V inside=middle-5.f*outward;
        if (margin(m,inside)<.45f || margin(m,outside)>=0.f ||
            margin(m,clampPoint(m,outside,.45f))<.449f ||
            Detail::within(g,inside,outside,.45f,margin(m,inside),margin(m,outside)))
            return fail("perimeter sweep or projection",i+1);
    }
    std::printf("frontier seed %d: PASS 35 lanes, 68 camp trails, 238 local branches, 111 exits, %zu solids, %zu edges\n",
                m.seed,g.solids.size(),g.polygon.size());
    return true;
}
} // namespace PM::Frontier
