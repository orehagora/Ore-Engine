// Included after the simulation's vector and spatial grid helpers.
constexpr float frontierInset=.45f;
constexpr float contactGap=.004f;

struct FrontierHit {
    float t=1.f;
    V normal{};
    bool hit=false;
    void record(float at,V outward){
        if(!hit||at<t){t=at;normal=outward;hit=true;}
    }
};

// Intersect a segment with a convex footprint defined by outward half-planes.
template<class Plane>
void frontierClip(V a,V b,int count,Plane plane,FrontierHit& hit){
    float enter=0.f,exit=1.f,closest=-1e30f;
    V normal{},nearest{};
    for(int i=0;i<count;++i){
        auto [n,edge]=plane(i);
        float start=glm::dot(a,n)-edge,delta=glm::dot(b-a,n);
        if(start>closest){closest=start;nearest=n;}
        if(std::abs(delta)<.00001f){if(start>=0)return;continue;}
        float t=-start/delta;
        if(delta<0&&t>=enter){enter=t;normal=n;}
        if(delta>0)exit=std::min(exit,t);
        if(enter>=exit)return;
    }
    if(closest<0){
        if(sq(b-a)<.000001f||glm::dot(b-a,nearest)<=0)hit.record(0,nearest);
    }else if(sq(normal)>0)hit.record(enter,normal);
}

struct FrontierFixture {
    V center{},forward{};
    float halfLength=0,halfDepth=0;
};

// The encounter routes supply exact shared vertices. Original roads and trails
// are split at their mouths so each connection has two directed graph arcs.
struct FrontierPaths {
    static constexpr float mouthTolerance=.008f;
    struct Node { V pos; int lane=-1, trail=-1; std::vector<int> edges; };
    struct Edge { int a,b,route; float length; };
    std::vector<Node> nodes;
    std::vector<Edge> edges;
    std::vector<std::vector<int>> branches;
    std::unordered_map<int,std::vector<int>> cells;
    mutable std::vector<signed char> clearance;

    void setup(const Match& m,const std::vector<Frontier::Route>& routes){
        std::map<std::pair<float,float>,int> vertices;
        auto vertex=[&](V p){
            auto [it,added]=vertices.emplace(std::pair{p.x,p.y},int(nodes.size()));
            if(added)nodes.push_back({p});
            return it->second;
        };
        auto link=[&](int a,int b,int route){
            if(a==b)return;
            int id=int(edges.size());
            V p=nodes[a].pos,q=nodes[b].pos;
            edges.push_back({a,b,route,len(q-p)});
            nodes[a].edges.push_back(id);nodes[b].edges.push_back(id);
            for(int x=cell(std::min(p.x,q.x));x<=cell(std::max(p.x,q.x));++x)
                for(int y=cell(std::min(p.y,q.y));y<=cell(std::max(p.y,q.y));++y)
                    cells[key(x,y)].push_back(id);
        };
        using Anchor=std::pair<float,int>;
        std::vector<std::vector<Anchor>> roads(m.lanes.size()),trails(m.trails.size());
        auto laneMouth=[&](int lane,int node){
            const auto& l=m.lanes[lane];
            V p=nodes[node].pos;
            auto found=std::lower_bound(l.path.begin(),l.path.end(),p.x+p.y,
                                      [](V v,float station){return v.x+v.y<station;});
            int j=int(found-l.path.begin());
            float best=mouthTolerance*mouthTolerance, at=0;
            bool attached=false;
            for(int k=std::max(1,j-2);k<=std::min(int(l.path.size())-1,j+2);++k){
                const float t=dotRange(p,l.path[k-1],l.path[k]);
                if(float d=sq(p-glm::mix(l.path[k-1],l.path[k],t));d<=best){
                    best=d;at=glm::mix(l.dist[k-1],l.dist[k],t);attached=true;
                }
            }
            if(attached){roads[lane].emplace_back(at,node);nodes[node].lane=lane;}
        };
        auto trailMouth=[&](int trail,int node){
            const auto& t=m.trails[trail];
            V p=nodes[node].pos;
            float u=dotRange(p,t.a,t.b);
            if(sq(p-glm::mix(t.a,t.b,u))<=mouthTolerance*mouthTolerance){
                trails[trail].emplace_back(u,node);nodes[node].trail=trail;
            }
        };
        for(int i=0;i<int(routes.size());++i){
            const auto& r=routes[i];
            auto& branch=branches.emplace_back();
            for(V p:r.path){
                int id=vertex(p);
                if(!branch.empty())link(branch.back(),id,i);
                branch.push_back(id);
            }
            if(branch.size()<2)continue;
            if(r.exit){
                trailMouth(r.trail,branch.front());
                laneMouth(r.lane,branch.back());
            }else for(int id:{branch.front(),branch.back()}){
                if(r.trail<0)laneMouth(r.lane,id);else trailMouth(r.trail,id);
            }
        }
        auto connect=[&](std::vector<Anchor>& points){
            std::sort(points.begin(),points.end());
            points.erase(std::unique(points.begin(),points.end()),points.end());
            for(size_t i=1;i<points.size();++i)link(points[i-1].second,points[i].second,-1);
        };
        for(int i=0;i<int(m.trails.size());++i){
            const auto& t=m.trails[i];
            const int a=vertex(t.a), center=vertex(t.center), b=vertex(t.b);
            laneMouth(t.lane,a);laneMouth(t.lane+1,b);
            trailMouth(i,a);trailMouth(i,center);trailMouth(i,b);
            connect(trails[i]);
        }
        for(int i=0;i<int(m.lanes.size());++i){
            const auto& lane=m.lanes[i];
            auto& mouths=roads[i];
            std::sort(mouths.begin(),mouths.end());
            // Keep just the encounter stretches. Long trips use the existing lane follower.
            for(size_t first=0;first<mouths.size();){
                size_t last=first+1;
                while(last<mouths.size()&&mouths[last].first-mouths[last-1].first<=48.f)++last;
                auto lo=std::lower_bound(lane.dist.begin(),lane.dist.end(),mouths[first].first-24.f);
                auto hi=std::upper_bound(lo,lane.dist.end(),mouths[last-1].first+24.f);
                std::vector<Anchor> stretch(mouths.begin()+first,mouths.begin()+last);
                for(auto it=lo;it!=hi;++it){
                    int id=vertex(lane.path[it-lane.dist.begin()]);
                    nodes[id].lane=i;
                    stretch.emplace_back(*it,id);
                }
                connect(stretch);
                first=last;
            }
        }
        clearance.resize(edges.size());
    }

    template<class F>
    void nearby(V p,float radius,F visit)const{
        std::unordered_set<int> visited;
        for(int x=cell(p.x-radius);x<=cell(p.x+radius);++x)
            for(int y=cell(p.y-radius);y<=cell(p.y+radius);++y){
                auto it=cells.find(key(x,y));
                if(it==cells.end())continue;
                for(int id:it->second)if(visited.insert(id).second){
                    const auto& e=edges[id];
                    V q=project(p,nodes[e.a].pos,nodes[e.b].pos);
                    if(sq(p-q)<=radius*radius)visit(id,q);
                }
            }
    }
};

struct FrontierCache {
    struct Tread {V a,b;float halfWidth;};
    static constexpr float diagonal=.70710678118f;
    std::vector<Frontier::Route> routes;
    FrontierPaths navigation;
    std::vector<FrontierFixture> fixtures;
    std::unordered_map<int,std::vector<int>> solidCells,routeCells,turretCells;
    std::unordered_map<int,std::vector<Tread>> wetTreads;
    mutable std::unordered_map<int,float> waterSamples;
    mutable std::unordered_map<int,float> cellMargins;
    std::vector<std::array<int,2>> owners;
    std::vector<std::array<int,2>> retry;

    template<class F>
    static void cells(V a,V b,F fn){
        for(int x=cell(std::min(a.x,b.x));x<=cell(std::max(a.x,b.x));++x)
            for(int y=cell(std::min(a.y,b.y));y<=cell(std::max(a.y,b.y));++y)fn(key(x,y));
    }
    void add(FrontierFixture f){
        int id=int(fixtures.size());
        fixtures.push_back(f);
        V side(-f.forward.y,f.forward.x);
        V span=glm::abs(f.forward)*f.halfLength+glm::abs(side)*f.halfDepth+V(2*frontierInset);
        cells(f.center-span,f.center+span,[&](int k){solidCells[k].push_back(id);});
    }
    void setup(const Match& m){
        routes=Frontier::routes(m);
        owners.resize(routes.size(),{-1,-1});
        retry.resize(m.lanes.size()+m.trails.size());
        navigation.setup(m,routes);
        for(const auto& solid:Frontier::solids(m))
            add({solid.center,solid.forward,solid.halfLength,solid.halfDepth});
        auto tread=[&](V a,V b,float half){
            if(sq(b-a)<.000001f)return;
            float first=station(m,a),last=station(m,b);
            if(std::min(first,last)>40||std::max(first,last)<-40)return;
            cells(glm::min(a,b)-V(half+4.f),glm::max(a,b)+V(half+4.f),
                  [&](int k){wetTreads[k].push_back({a,b,half});});
        };
        for(const auto& lane:m.lanes)
            for(size_t j=1;j<lane.path.size();++j)tread(lane.path[j-1],lane.path[j],2.f);
        for(const auto& trail:m.trails){
            tread(trail.a,trail.center,1.6f);tread(trail.center,trail.b,1.6f);
        }
        for(int i=0;i<int(routes.size());++i){
            const auto& r=routes[i];
            // Local lookup covers both mouths and the approach used for bot decisions.
            cells(r.center-V(36.f),r.center+V(36.f),[&](int k){routeCells[k].push_back(i);});
            for(size_t j=1;j<r.path.size();++j)tread(r.path[j-1],r.path[j],1.6f);
        }
    }
    static float station(const Match& m,V p){
        V d=p-V(m.side*.5f);
        return (d.x+d.y)*diagonal;
    }
    void indexTurrets(const Match& m){
        for(const auto& u:m.units){
            if(u.kind!=Inner&&u.kind!=Outer)continue;
            cells(u.pos-V(2.f),u.pos+V(2.f),[&](int k){turretCells[k].push_back(u.id);});
        }
    }
    const std::vector<int>& local(V p)const{
        static const std::vector<int> empty;
        auto it=routeCells.find(key(cell(p.x),cell(p.y)));
        return it==routeCells.end()?empty:it->second;
    }
    bool interior(const Match& m,V a,V b,float inset)const{
        int x=cell(a.x),y=cell(a.y);
        V center(x*16.f+8.f,y*16.f+8.f);
        auto [it,inserted]=cellMargins.try_emplace(key(x,y),0.f);
        if(inserted)it->second=Frontier::margin(m,center);
        float clear=it->second-inset-contactGap;
        return clear>0&&std::max(sq(a-center),sq(b-center))<clear*clear;
    }
    int crossing(int i)const{
        const auto& r=routes[i];
        return r.trail<0?r.lane:35+r.trail;
    }
    FrontierHit trace(V a,V b,float inset)const{
        FrontierHit hit;
        cells(a,b,[&](int k){
            auto found=solidCells.find(k);
            if(found==solidCells.end())return;
            for(int id:found->second){
                const auto& f=fixtures[id];
                V side(-f.forward.y,f.forward.x);
                frontierClip(a-f.center,b-f.center,4,[&](int edge){
                    V n=edge<2?f.forward:side;
                    return std::pair{edge%2?-n:n,(edge<2?f.halfLength:f.halfDepth)+inset};
                },hit);
            }
        });
        return hit;
    }
    int region(const Match& m,V p)const{
        int end=int(m.lanes.front().path.size())-1;
        int j=std::clamp(int(std::round(end*(p.x+p.y-2*m.base[0].x)/
                                        (2*(m.base[1].x-m.base[0].x)))),0,end);
        int low=0,high=int(m.lanes.size())-1;
        while(high-low>1){
            int mid=(low+high)/2;V q=m.lanes[mid].path[j];
            if(p.y-p.x>q.y-q.x)high=mid;else low=mid;
        }
        return (sq(p-m.lanes[low].path[j])<=sq(p-m.lanes[high].path[j])?low:high)/7;
    }
    float waterVertex(const Match& m,V p)const{
        float s=station(m,p);
        if(std::abs(s)>=33.f)return -10.f;
        int r=region(m,p);
        float wet=-10.f;
        if((r==0||r==2)&&std::abs(s)<7.f){
            const V d=p-V(m.side*.5f);
            float t=(d.x-d.y)*diagonal;
            float bend=.61f*std::sin(t*.43f)+.33f*std::cos(t*.86f);
            wet=3.81f+.35f*std::sin(t*.57f)-std::abs(s-bend);
        }
        if(r==3&&std::abs(s)<33.f){
            for(int id:local(p)){
                const auto& a=routes[id];
                V d=p-a.center;
                if(a.exit||a.branch!=0||a.trail>=0||a.region!=3||sq(d)>784.f)continue;
                float x=std::abs(glm::dot(d,a.forward)),y=glm::dot(d,a.side);
                for(V bounds:{V(-11,-5),V(18,23)}){
                    float edge=std::min(y-bounds.x,bounds.y-y);
                    wet=std::max(wet,std::min({6-x,edge,(5-x+edge)*diagonal}));
                }
            }
        }
        if(wet<=-2.75f)return wet;
        float clear=4.f;
        auto found=wetTreads.find(key(cell(p.x),cell(p.y)));
        if(found!=wetTreads.end())
            for(const auto& tread:found->second)
                clear=std::min(clear,len(p-project(p,tread.a,tread.b))-tread.halfWidth);
        return std::min(wet,clear-.75f);
    }
    // The renderer clips water and banks on these 1 m triangles. Sampling the
    // analytic field between vertices would produce a different shoreline.
    float water(const Match& m,V p)const{
        if(std::abs(station(m,p))>=35.f)return -10.f;
        int x=int(std::floor(p.x)),y=int(std::floor(p.y));
        auto vertex=[&](int i,int j){
            auto [it,inserted]=waterSamples.try_emplace(key(i,j),0.f);
            if(inserted)it->second=waterVertex(m,V(i,j));
            return it->second;
        };
        float u=p.x-x,v=p.y-y;
        if(u+v<=1.f)return (1.f-u-v)*vertex(x,y)+u*vertex(x+1,y)+v*vertex(x,y+1);
        return (u+v-1.f)*vertex(x+1,y+1)+(1.f-v)*vertex(x+1,y)+(1.f-u)*vertex(x,y+1);
    }
    FrontierHit waterTrace(const Match& m,V a,V b,float inset)const{
        FrontierHit hit;
        float start=station(m,a),end=station(m,b);
        if(std::min(start,end)>35.f||std::max(start,end)<-35.f)return hit;
        double first=0,last=1;
        if(end!=start){
            double l=(-35.-start)/(end-start),r=(35.-start)/(end-start);
            first=std::max(0.,std::min(l,r));last=std::min(1.,std::max(l,r));
        }
        V d=b-a;
        if(sq(d)<.00000001f)return hit;
        auto sample=[&](double t){return water(m,a+d*float(t))+inset;};
        // The field is linear between crossings of x, y and x+y grid lines.
        const double origin[]={a.x,a.y,double(a.x)+a.y};
        const double delta[]={double(b.x)-a.x,double(b.y)-a.y,double(b.x)+b.y-origin[2]};
        double crossing[3],stride[3];
        for(int i=0;i<3;++i){
            double c=origin[i]+first*delta[i];
            stride[i]=delta[i]==0?1e30:1./std::abs(delta[i]);
            crossing[i]=delta[i]==0?1e30:first+stride[i]*(delta[i]>0?
                std::floor(c)+1.-c:c-(std::ceil(c)-1.));
        }
        double at=first;
        float wet=sample(at);
        while(at<last){
            double next=std::min({last,crossing[0],crossing[1],crossing[2]});
            float depth=sample(next);
            if(depth>0&&depth>=wet){
                const float touch=wet>=0?float(at):float(at+(next-at)*(-wet)/(depth-wet));
                V p=a+d*touch,x(.03f,0),y(0,.03f);
                V normal=dir(V(water(m,p-x)-water(m,p+x),water(m,p-y)-water(m,p+y)));
                if(sq(normal)<.1f)normal=-dir(d);
                hit.record(touch,normal);
                break;
            }
            for(int i=0;i<3;++i)if(crossing[i]<=next)crossing[i]+=stride[i];
            at=next;wet=depth;
        }
        return hit;
    }
};

struct FlankTravel {
    std::vector<V> points;
    size_t next=0;
    int route=-1,lane=-1,target=-1,until=0,checked=0;
    float remaining=0;
    bool aborting=false,usedExit=false;
};

float pathDistance(V start,const std::vector<V>& points,size_t from=0){
    float distance=0;
    for(size_t i=from;i<points.size();++i){
        distance+=len(points[i]-start);
        start=points[i];
    }
    return distance;
}
