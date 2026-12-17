// World-aligned tiles keep paint, relief and placements fixed as the camera moves.
struct FrontierScene {
    static constexpr int tileSize=40, cellSize=8;
    static constexpr float diagonal=.70710678118f;
    using Key=std::pair<int,int>;
    enum class Tread { Lane, Trail, Flank, Exit };
    enum class RouteFinish { Original, Approach, Flank, Link, Exit, PloughApron };
    struct Segment { V a,b; float width; Tread kind; RouteFinish finish; };
    struct CutVertex { Vertex v; float edge, water; };
    struct Polygon {
        std::array<CutVertex,24> points{};
        int count=0;
    };
    struct Object {
        const char* name;
        V point, forward;
        float scale, halfLength=0, halfDepth=0;
        bool deck=false, capital=false, openDeck=false;
        P tint{1.f};
        float heightScale=1.f;
    };
    struct Item { Mesh mesh; M transform; Material material; Bounds bounds; };
    struct Clearing { V center; float radius; };
    struct Bed { V center,forward; float length,width,rise; };
    struct Tile {
        std::map<int,Surface> surfaces;
        std::vector<Item> items;
        std::vector<int> edges;
        int seen=0;
        void release(){for(auto& entry:surfaces)if(entry.second.mesh.count)mesh_free(entry.second.mesh);}
    };

    enum Layer { Court=25, LanePaint=26, TrailPaint=31, Bank=36, Pool, Stream, CapitalTrim, Paving, Shore, Footing, Cliff=Footing+5 };
    static constexpr const char* soil[]={"snow","regions/soil-2","regions/soil-2","paving","basalt"};
    static constexpr float soilExposure[]={1.31f,1.53f,1.46f,1.49f,1.94f};
    static constexpr float soilGain=soilExposure[4];
    static constexpr const char* road[]={"regions/road-1","regions/road-2","regions/road-3","regions/road-4","regions/road-5"};
    static constexpr const char* trailSurface[]={"regions/road-1","trail","paving","regions/road-4","paving"};
    static constexpr const char* landmark[]={"falls","arch","mill","seaGate","kiln"};
    static constexpr const char* decks[]={"spanIce","spanWood","spanStone","spanJade","spanIron"};
    static constexpr const char* plants[]={"frost","fern","wheat","lotus","cinders"};

    std::weak_ptr<State> world;
    int seed=0,frame=0;
    float side=0;
    std::map<Key,Tile> tiles;
    std::map<int,Material> materials;
    std::map<Key,std::vector<Segment>> treads;
    std::map<Key,std::vector<Object>> objects;
    std::map<Key,std::vector<Clearing>> clearings;
    std::map<Key,std::vector<Bed>> beds;
    std::vector<Frontier::Route> routes;
    std::vector<Frontier::Solid> solids;
    std::vector<size_t> pools;
    std::vector<int> campRegions;
    float solidStationReach=0.f;
    std::map<std::string,const Node*> kit;
    struct CrossingMesh { Mesh cap{}, rails{}; };
    std::map<std::string,CrossingMesh> deckMeshes;
    static Key key(V p,int size){return {int(std::floor(p.x/size)),int(std::floor(p.y/size))};}
    static V perpendicular(V p){return {-p.y,p.x};}
    static V point(const Vertex& v){return {v.pos.x,-v.pos.z};}
    static float phase(float t){return t-64.f*std::floor(t/64.f);}
    static float noise(V p){
        const V cell=glm::floor(p),f=p-cell;
        const V w=f*f*(V(3)-2.f*f);
        auto corner=[](V v){
            uint32_t n=uint32_t(int(v.x))*0x9e3779b9u ^ uint32_t(int(v.y))*0x85ebca6bu;
            n=(n^(n>>16))*0x7feb352du;
            return float((n^(n>>15))&65535u)/65535.f;
        };
        return glm::mix(glm::mix(corner(cell),corner(cell+V(1,0)),w.x),
                        glm::mix(corner(cell+V(0,1)),corner(cell+V(1)),w.x),w.y);
    }
    static V landUV(V p){
        const V rotated(.81f*p.x+.59f*p.y,-.59f*p.x+.81f*p.y);
        const V drift(noise(rotated*.045f),noise(rotated*.051f+V(17,43)));
        return rotated*V(.146f,.173f)+drift*.63f;
    }
    static float segmentDistance(V p,V a,V b){
        V d=b-a;
        return glm::distance(p,a+d*std::clamp(glm::dot(p-a,d)/std::max(1e-6f,glm::dot(d,d)),0.f,1.f));
    }
    static int station(const Match& m,float sum){
        const int end=int(m.lanes.front().path.size())-1;
        return std::clamp(int(std::round(end*(sum-2*m.base[0].x)/(2*(m.base[1].x-m.base[0].x)))),0,end);
    }
    static V direction(const Lane& l,int i){
        return glm::normalize(l.path[std::min(int(l.path.size())-1,i+1)]-l.path[std::max(0,i-1)]);
    }
    static int closestLane(const Match& m,V p,int s){
        const float lat=p.y-p.x;
        int lo=0,hi=int(m.lanes.size())-1;
        while(hi-lo>1){
            const int mid=(lo+hi)/2;
            V at=m.lanes[mid].path[s];
            if(lat>at.y-at.x)hi=mid;
            else lo=mid;
        }
        return glm::distance(p,m.lanes[lo].path[s])<=glm::distance(p,m.lanes[hi].path[s])?lo:hi;
    }
    static float soilBand(const Match& m,V p,int s,float& ashVerge){
        // Interpolate the lane stations so the paint boundaries do not stair-step with the lane lookup.
        const int end=int(m.lanes.front().path.size())-1;
        const float along=std::clamp(end*(p.x+p.y-2*m.base[0].x)/(2*(m.base[1].x-m.base[0].x)),0.f,float(end));
        const float offset=along-float(s);
        const int next=std::clamp(s+(offset<0?-1:1),0,end);
        const float lateral=(p.y-p.x)*diagonal;
        const float drift=4.f*(noise(p*.068f)-.5f);
        float band=0.f;
        for(int i=7;i<35;i+=7){
            const auto& a=m.lanes[i-1].path;
            const auto& b=m.lanes[i].path;
            const V mid=glm::mix(a[s]+b[s],a[next]+b[next],std::abs(offset))*(.5f*diagonal);
            const float distance=(mid.y-mid.x)-lateral+drift;
            if(i==28){
                // Continue the same road paint onto both sides of the ash blend.
                band+=glm::smoothstep(-23.f,8.f,distance);
                ashVerge=glm::smoothstep(-34.f,-23.f,distance)*(1.f-glm::smoothstep(8.f,20.f,distance));
            }else band+=glm::smoothstep(-8.f,8.f,distance);
        }
        return band;
    }
    void index(V a,V b,float width,Tread kind,RouteFinish finish=RouteFinish::Original){
        if(glm::distance(a,b)<.001f)return;
        const auto lo=key(glm::min(a,b)-V(width+4),cellSize);
        const auto hi=key(glm::max(a,b)+V(width+4),cellSize);
        for(int x=lo.first;x<=hi.first;++x)for(int y=lo.second;y<=hi.second;++y)
            treads[{x,y}].push_back({a,b,width,kind,finish});
    }
    float clearance(V p,float* branchClear=nullptr)const{
        auto found=treads.find(key(p,cellSize));
        if(found==treads.end())return 4;
        float d=4.f;
        for(const auto& s:found->second){
            const float gap=segmentDistance(p,s.a,s.b)-s.width;
            d=std::min(d,gap);
            if(branchClear&&(s.kind==Tread::Flank||s.kind==Tread::Exit))
                *branchClear=std::min(*branchClear,gap);
        }
        return d;
    }
    void object(Object o){objects[key(o.point,tileSize)].push_back(o);}
    void clearing(V p,float radius){
        const auto low=key(p-V(radius),tileSize),high=key(p+V(radius),tileSize);
        for(int x=low.first;x<=high.first;++x)for(int y=low.second;y<=high.second;++y)
            clearings[{x,y}].push_back({p,radius});
    }
    bool deckNeedsOpenSides(const Frontier::Route& r)const{
        // The approved deck rails occupy four short corner clusters.
        for(float side:{-1.f,1.f})for(float end:{-1.f,1.f})
            for(float along:{2.8f,4.f,5.2f})for(float across:{2.f,2.8f}){
                float branchClear=4.f;
                clearance(r.center+r.forward*(end*along)+r.side*(side*across),&branchClear);
                if(branchClear<.65f)return true;
            }
        return false;
    }
    void setup(const Match& m){
        if(m.sim&&world.lock()==m.sim&&seed==m.seed&&side==m.side)return;
        world=m.sim;seed=m.seed;side=m.side;
        for(auto& entry:tiles)entry.second.release();
        tiles.clear();treads.clear();objects.clear();clearings.clear();beds.clear();pools.clear();
        routes=Frontier::routes(m);
        solids=Frontier::solids(m);
        solidStationReach=0.f;
        for(const auto& o:solids){
            solidStationReach=std::max(solidStationReach,2.f*diagonal*(o.halfLength+o.halfDepth));
            object({o.kind==1?landmark[o.region]:Districts::strata(o.region),o.center,o.forward,
                    o.kind==1?.85f:o.kind==0?.80f:.68f,o.halfLength,o.halfDepth});
            bed(o.center,o.forward,o.halfLength+1.8f,o.halfDepth+1.45f,o.kind==1?.25f:.18f);
        }
        const auto& model=model_cached(res_path(root+"regions/districts.glb"));
        for(const auto& n:model.nodes)if(n.mesh.count)kit[n.name]=&n;

        for(const auto& l:m.lanes)
            for(size_t i=1;i<l.path.size();++i)index(l.path[i-1],l.path[i],2.f,Tread::Lane);
        for(size_t i=0;i<m.trails.size();++i){
            const auto& t=m.trails[i];
            const auto finish=!routes.empty()&&needsRouteFinish(t.lane,int(i))
                ?RouteFinish::Approach:RouteFinish::Original;
            index(t.a,t.center,1.6f,Tread::Trail,finish);
            index(t.center,t.b,1.6f,Tread::Trail,finish);
            clearing(t.center,23.f);
        }
        campRegions.assign(m.trails.size(),0);
        for(size_t i=0;i<routes.size();++i){
            const auto& r=routes[i];
            const Tread kind=r.exit?Tread::Exit:Tread::Flank;
            RouteFinish finish=RouteFinish::Original;
            if(needsRouteFinish(r.lane,r.trail))
                finish=r.exit?RouteFinish::Exit:r.branch==0?RouteFinish::Flank:RouteFinish::Link;
            if(finish==RouteFinish::Link&&r.region==2&&r.trail==33&&r.branch==2)
                finish=RouteFinish::PloughApron;
            for(size_t j=1;j<r.path.size();++j)index(r.path[j-1],r.path[j],1.6f,kind,finish);
            if(r.exit||r.branch!=0)continue;
            if(r.trail>=0)campRegions[r.trail]=r.region;
            else{
                clearing(r.center,28.f);
                if(r.region==3)pools.push_back(i);
            }
        }
        for(const auto& l:m.lanes){
            int region=int(&l-m.lanes.data())/7;
            for(int team:{0,1})for(int id:{l.inner[team],l.outer[team]}){
                if(id<0||id>=int(m.units.size()))continue;
                V p=m.units[id].pos;
                clearing(p,26.f);
                int s=station(m,p.x+p.y);
                V f=direction(l,s);
                V n=perpendicular(f);
                V back=f*(team?1.f:-1.f);
                if(glm::dot(p-l.path[s],n)<0)n=-n;
                for(float d:{-1.05f,1.05f}){
                    V at=p+back*11.6f+n*(1.45f+d);
                    if(clearance(at)>3.f&&Frontier::margin(m,at)>1.5f)
                        object({Districts::lamp(region),at,f,.59f});
                }
                towerBanks(m,p,f,n,back,region,l.path[s]);
            }
        }
        if(m.n==120&&m.lanes.size()==35&&m.trails.size()==68&&!routes.empty()){
            priority_ice(m);
            priority_hay(m);
            priority_lava(m);
        }
        for(const auto& route:routes)if(route.exit)markMouths(m,route);
        for(size_t i=0;i<routes.size();++i){
            const auto& r=routes[i];
            if(r.exit||r.branch!=0)continue;
            if(r.trail<0)
                object({decks[r.region],r.center,r.forward,1.f,0,0,true,false,deckNeedsOpenSides(r)});
            dressEncounter(m,i);
        }
        for(const auto& route:routes)if(!route.exit)markMouths(m,route);
        dressFinish(m);
        dressCrops(m);
        for(int t:{0,1}){
            Districts capital;
            capital.capital(m.base[t],t);
            for(auto& p:capital.pieces)
                object({p.id,p.p,V(std::cos(p.yaw),std::sin(p.yaw)),p.scale,0,0,false,true});
        }
        plantRanks(m);
        dressRim(m);
    }

    void dressRim(const Match& m){
        const auto& boundary=Frontier::boundary(m);
        float next=4.f;
        for(size_t i=0;i<boundary.size();++i){
            const V start=boundary[i],end=boundary[(i+1)%boundary.size()];
            const float length=glm::distance(start,end);
            if(length<.001f)continue;
            const V axis=(end-start)/length,inward=-perpendicular(axis);
            for(;next<length;){
                const V lip=start+axis*next;
                const float erosion=noise(lip*.076f);
                next+=6.f+8.f*erosion;
                const V p=lip+inward*(1.6f+1.7f*erosion);
                const float home=homeDistance(m,p);
                if(home<25.f||clearance(p)<1.25f)continue;
                const int region=home<37.f?2:closestLane(m,p,station(m,p.x+p.y))/7;
                const auto clearing=clearings.find(key(p,tileSize));
                if(home>=37.f&&clearing!=clearings.end()&&std::any_of(clearing->second.begin(),clearing->second.end(),
                    [&](const Clearing& c){return glm::distance(p,c.center)<c.radius;}))continue;
                rankPiece(m,Districts::strata(region),p,glm::normalize(axis+inward*(erosion-.5f)),
                          .42f+.22f*erosion,region,2.5f);
                rankPiece(m,Districts::herbs(region),p+axis*2.3f+inward*.65f,axis,
                          .39f+.20f*erosion,region,1.45f);
            }
            next-=length;
        }
    }

    void bed(V center,V forward,float length,float width,float rise){
        const V span=glm::abs(forward)*length+glm::abs(perpendicular(forward))*width;
        const auto low=key(center-span,tileSize),high=key(center+span,tileSize);
        for(int x=low.first;x<=high.first;++x)for(int y=low.second;y<=high.second;++y)
            beds[{x,y}].push_back({center,forward,length,width,rise});
    }
    float bedProfile(V p)const{
        auto found=beds.find(key(p,tileSize));
        if(found==beds.end())return 0.f;
        float height=0.f;
        for(const auto& b:found->second){
            const V d=p-b.center;
            const V local(glm::dot(d,b.forward)/b.length,glm::dot(d,perpendicular(b.forward))/b.width);
            height=std::max(height,b.rise*(1.f-glm::smoothstep(.08f,1.f,glm::dot(local,local))));
        }
        return height;
    }
#include "pm_frontier_encounters.inl"

#include "pm_frontier_ranks.inl"

    // Positive inside a water ribbon or a chamfered basin. The separate tread
    // field trims both the water and the bank at the same dry crossing.
    float water(const Match& m,V p,int region,float tread)const{
        float wet=-10;
        const V delta=p-V(m.side*.5f);
        const float s=(delta.x+delta.y)*diagonal,t=(delta.x-delta.y)*diagonal;
        if(std::abs(s)<7.f&&(region==0||region==2)){
            const float bend=.61f*std::sin(t*.43f)+.33f*std::cos(t*.86f);
            const float width=3.81f+.35f*std::sin(t*.57f);
            wet=width-std::abs(s-bend);
        }
        if(region==3&&std::abs(s)<33.f)for(auto i:pools){
            const auto& a=routes[i];
            V d=p-a.center;
            if(glm::dot(d,d)>28.f*28.f)continue;
            const float x=std::abs(glm::dot(d,a.forward)),y=glm::dot(d,a.side);
            for(V limits:{V(-11,-5),V(18,23)}){
                const float chamfer=std::min(y-limits.x,limits.y-y);
                wet=std::max(wet,std::min({6-x,chamfer,(5-x+chamfer)*diagonal}));
            }
        }
        return wet<=-2.75f?wet:std::min(wet,tread-.75f);
    }
    float grade(V p,int r,float clear,float wet)const{
        const float x=(p.x+p.y)*diagonal,y=(p.x-p.y)*diagonal;
        const float band=phase(x+3.f*std::sin(y*.024f));
        const float terrace=glm::smoothstep(0.f,6.f,std::min(band,48.f-band));
        const float slope=.12f+.09f*std::sin(y*.21f+x*.062f)+.10f*std::cos(y*.37f-x*.093f);
        const float crest=.5f+.5f*std::sin(y*.30f+x*.053f+1.2f*std::sin(x*.037f));
        const float stand=bedProfile(p);
        const float ground=(slope+terrace*crest*(r==0||r==4?.42f:r==3?.26f:.34f)+stand)
                            *glm::smoothstep(1.f,3.8f,clear);
        if(wet<=-.75f)return ground;
        return glm::mix(wet>0?-.39f:-.25f,ground,glm::smoothstep(0.f,.75f,-wet));
    }
    static float homeDistance(const Match& m,V p){
        return std::min(glm::distance(p,m.base[0]),glm::distance(p,m.base[1]));
    }
    float groundHeight(V p,int region,float clear,float wet,float home)const{
        return glm::mix(-.045f,grade(p,region,clear,wet),glm::smoothstep(24.f,30.f,home));
    }

    static Vertex vertex(V p,float h,V uv,P color){
        Vertex v{};
        v.pos=xyz(p,h);v.nrm=P(0,1,0);v.uv=uv;
        for(int j=0;j<3;++j)v.col[j]=uint8_t(std::clamp(color[j],0.f,1.f)*255);
        return v;
    }
    static CutVertex interpolate(const CutVertex& a,const CutVertex& b,float t){
        CutVertex out=a;
        out.v.pos=glm::mix(a.v.pos,b.v.pos,t);
        out.v.nrm=glm::mix(a.v.nrm,b.v.nrm,t);
        out.v.uv=glm::mix(a.v.uv,b.v.uv,t);
        out.v.uv2=glm::mix(a.v.uv2,b.v.uv2,t);
        for(int j=0;j<4;++j)out.v.col[j]=uint8_t(std::round(glm::mix(float(a.v.col[j]),float(b.v.col[j]),t)));
        out.edge=glm::mix(a.edge,b.edge,t);
        out.water=glm::mix(a.water,b.water,t);
        return out;
    }
    template<class Distance> static Polygon clip(const Polygon& in,Distance distance){
        Polygon out;
        if(in.count<3)return out;
        auto a=in.points[in.count-1];
        float da=distance(a);
        for(int i=0;i<in.count;++i){
            const auto& b=in.points[i];
            float db=distance(b);
            if((da<0&&db>0)||(da>0&&db<0))out.points[out.count++]=interpolate(a,b,da/(da-db));
            if(db>=0)out.points[out.count++]=b;
            a=b;da=db;
        }
        return out;
    }
    static void emit(Surface& target,const Polygon& poly,bool bevel=false){
        if(poly.count<3)return;
        uint32_t start=uint32_t(target.vertices.size());
        for(int i=0;i<poly.count;++i){
            auto v=poly.points[i].v;
            if(bevel)v.pos.y-=.45f*(1.f-std::clamp(poly.points[i].edge/.75f,0.f,1.f));
            target.vertices.push_back(v);
        }
        if(bevel){
            for(int i=1;i+1<poly.count;++i){
                const P a=target.vertices[start].pos;
                P normal=glm::cross(target.vertices[start+i].pos-a,target.vertices[start+i+1].pos-a);
                if(glm::dot(normal,normal)<1e-10f)continue;
                normal=glm::normalize(normal);
                if(normal.y<0)normal=-normal;
                for(int j=0;j<poly.count;++j)target.vertices[start+j].nrm=normal;
                break;
            }
        }
        for(int i=1;i+1<poly.count;++i)
            target.faces.insert(target.faces.end(),{start,start+uint32_t(i),start+uint32_t(i+1)});
    }
    static void soilSurface(Tile& tile,const Polygon& land){
        if(land.count<3)return;
        float low=4.f,high=0.f;
        for(int i=0;i<land.count;++i){
            low=std::min(low,land.points[i].v.uv2.x);
            high=std::max(high,land.points[i].v.uv2.x);
        }
        if(low==high&&low==std::floor(low)){
            emit(tile.surfaces[int(low)*6],land);
            return;
        }
        // Split only the paint on the clipped top plane when a triangle spans two blend pairs.
        for(int j=int(low);j<std::min(4,int(std::ceil(high)));++j){
            auto blend=j>low?clip(land,[&](auto& v){return v.v.uv2.x-j;}):land;
            if(j+1<high)blend=clip(blend,[&](auto& v){return j+1-v.v.uv2.x;});
            for(int i=0;i<blend.count;++i)blend.points[i].v.uv2.x-=float(j);
            emit(tile.surfaces[j*6+1],blend);
        }
    }
    static void bevelSurface(Tile& tile,int layer,const Polygon& poly,bool bank){
        if(poly.count<3)return;
        Polygon inside=clip(poly,[](auto& v){return v.edge-.75f;});
        if(bank)soilSurface(tile,inside);
        else emit(tile.surfaces[layer],inside);
        auto bevel=clip(poly,[](auto& v){return .75f-v.edge;});
        bevel=clip(bevel,[](auto& v){return v.edge;});
        if(bank)for(int i=0;i<bevel.count;++i){
            auto& v=bevel.points[i].v;
            v.uv=landUV(point(v));
            for(int j=0;j<3;++j)v.col[j]=uint8_t(v.col[j]*.8f);
        }
        emit(tile.surfaces[bank?Bank:layer],bevel,true);
    }
    static void cliffFace(const Match& m,Tile& tile,const Polygon& poly){
        const auto& boundary=Frontier::boundary(m);
        const int count=int(boundary.size());
        for(int i=0;i<poly.count;++i){
            const auto& a=poly.points[i];
            const auto& b=poly.points[(i+1)%poly.count];
            if(a.edge>.001f||b.edge>.001f)continue;
            const V p=point(a.v),q=point(b.v),span=q-p;
            const float length2=glm::dot(span,span);
            if(length2<1e-8f)continue;
            for(int id:tile.edges){
                const V start=boundary[id],finish=boundary[(id+1)%count];
                const float length=glm::distance(start,finish);
                const V axis=(finish-start)/length,out=perpendicular(axis);
                if(std::abs(glm::dot(p-start,out))>.001f||std::abs(glm::dot(q-start,out))>.001f)continue;
                const float first=glm::dot(start-p,span)/length2,last=glm::dot(finish-p,span)/length2;
                const float lo=std::max(0.f,std::min(first,last)),hi=std::min(1.f,std::max(first,last));
                if((hi-lo)*std::sqrt(length2)<.0001f)continue;
                const V outA=perpendicular(glm::normalize(glm::normalize(start-boundary[(id+count-1)%count])+axis));
                const V outB=perpendicular(glm::normalize(axis+glm::normalize(boundary[(id+2)%count]-finish)));
                Vertex strip[2][6];
                for(int k=0;k<2;++k){
                    const float t=k?hi:lo;
                    const V at=p+t*span;
                    const float along=std::clamp(glm::dot(at-start,axis)/length,0.f,1.f);
                    const V outward=glm::normalize(glm::mix(outA,outB,along));
                    const float crown=glm::mix(a.v.pos.y,b.v.pos.y,t)-.45f;
                    const float nearHome=homeDistance(m,at);
                    const float capital=1.f-glm::smoothstep(26.f,49.f,nearHome);
                    const float ice=glm::smoothstep(-12.f,12.f,(at.y-at.x)*diagonal);
                    const float buttress=noise(at*.27f),shelf=noise(at*.115f+V(7,13));
                    const float fracture=noise(at*.65f+V(4,21));
                    const float crest=glm::smoothstep(.36f,.72f,noise(at*.19f+V(11,5)));
                    const float ledge=1.2f+2.4f*crest+1.25f*capital*shelf;
                    const P rock=glm::mix(glm::mix(P(.46f,.34f,.39f),P(.66f,.87f,1.f),ice),P(.76f,.69f,.61f),capital);
                    const float ledges[]={0.f,.18f+.85f*buttress,ledge,ledge+.42f+1.40f*buttress,
                                          1.4f+2.8f*shelf,5.3f+5.4f*shelf};
                    const float heights[]={crown,crown-.57f-.75f*fracture,crown-1.15f-.98f*shelf,
                                           -3.8f-2.1f*fracture,-7.5f-2.6f*buttress,-13.f-3.5f*shelf};
                    const float tones[]={.89f+.23f*crest,.65f+.26f*fracture,.87f+.28f*crest,
                                         .63f+.19f*fracture,.49f+.16f*buttress,.33f};
                    for(int j=0;j<6;++j){
                        const V uv((at.x+at.y)*.24f+(at.x-at.y)*.075f+shelf*.44f,heights[j]*.25f+fracture*.30f);
                        const float seam=j==3?(1.f-ice)*(1.f-capital)*glm::smoothstep(.69f,.90f,fracture)*.36f:0.f;
                        strip[k][j]=vertex(at+outward*ledges[j],heights[j],uv,rock*tones[j]+P(seam,.24f*seam,0));
                    }
                }
                auto& mesh=tile.surfaces[Cliff];
                for(int j=0;j<5;++j){
                    const uint32_t base=uint32_t(mesh.vertices.size());
                    Vertex face[]={strip[0][j],strip[1][j],strip[1][j+1],strip[0][j+1]};
                    P normal=glm::cross(face[1].pos-face[0].pos,face[3].pos-face[0].pos);
                    const float normal2=glm::dot(normal,normal);
                    if(normal2<1e-10f)continue;
                    normal/=std::sqrt(normal2);
                    const bool reverse=glm::dot(normal,xyz(out))<0.f;
                    if(reverse)normal=-normal;
                    for(auto& v:face){v.nrm=normal;mesh.vertices.push_back(v);}
                    if(reverse)mesh.faces.insert(mesh.faces.end(),{base,base+2,base+1,base,base+3,base+2});
                    else mesh.faces.insert(mesh.faces.end(),{base,base+1,base+2,base,base+2,base+3});
                }
            }
        }
    }
    static void edgeSurface(const Match& m,Tile& tile,int layer,Polygon poly,bool bank=false,bool cliff=false){
        if(poly.count<3)return;
        V low=point(poly.points[0].v),high=low;
        for(int i=1;i<poly.count;++i){
            low=glm::min(low,point(poly.points[i].v));
            high=glm::max(high,point(poly.points[i].v));
        }
        const float halfDiagonal=.5f*glm::length(high-low);
        const float middle=tile.edges.empty()?poly.points[0].edge:Frontier::margin(m,(low+high)*.5f);
        if(tile.edges.empty()||middle>halfDiagonal+.75f){
            if(middle>=0)bevelSurface(tile,layer,poly,bank);
            return;
        }
        if(middle < -halfDiagonal)return;

        // Partition only triangles that reach the perimeter. Classifying both
        // sides of each cut also handles concave joins between native edges.
        const auto& boundary=Frontier::boundary(m);
        std::vector<Polygon> pieces{poly};
        for(int id:tile.edges){
            V a=boundary[id],b=boundary[(id+1)%boundary.size()];
            V edgeLow=glm::min(a,b),edgeHigh=glm::max(a,b);
            if(edgeLow.x>high.x||edgeLow.y>high.y||edgeHigh.x<low.x||edgeHigh.y<low.y)continue;
            const V n=perpendicular(glm::normalize(b-a));
            auto distance=[&](const CutVertex& v){return glm::dot(point(v.v)-a,n);};
            const size_t count=pieces.size();
            for(size_t i=0;i<count;++i){
                bool pos=false,neg=false;
                for(int j=0;j<pieces[i].count;++j){
                    const float d=distance(pieces[i].points[j]);
                    pos|=d>1e-5f;neg|=d< -1e-5f;
                }
                if(!pos||!neg)continue;
                auto opposite=clip(pieces[i],[&](auto& v){return -distance(v);});
                pieces[i]=clip(pieces[i],distance);
                if(opposite.count>=3)pieces.push_back(opposite);
            }
        }
        for(auto& piece:pieces){
            if(piece.count<3)continue;
            V center(0);
            for(int i=0;i<piece.count;++i)center+=point(piece.points[i].v);
            if(Frontier::margin(m,center/float(piece.count))<0)continue;
            for(int i=0;i<piece.count;++i)
                piece.points[i].edge=std::max(0.f,Frontier::margin(m,point(piece.points[i].v)));
            bevelSurface(tile,layer,piece,bank);
            if(cliff)cliffFace(m,tile,piece);
        }
    }

    Material material(int id){
        auto found=materials.find(id);
        if(found!=materials.end())return found->second;
        if(id<25&&id/5!=id%5){
            Material blend=material((id/5)*6);
            blend.blend_tex=material((id%5)*6).tex;
            blend.blend_strength=1;
            materials.emplace(id,blend);
            return blend;
        }
        Surface s;
        static constexpr const char* footing[]={"regions/road-1","regions/soil-1","paving","regions/road-4","basalt"};
        const char* name=id<25?soil[id/5]:id==Court?"regions/soil-5":
                         id<TrailPaint?road[id-LanePaint]:id<Bank?trailSurface[id-TrailPaint]:
                         id==Bank?"bank":id==Pool?"regions/soil-6":id==Stream?"regions/soil-7":
                         id==Cliff?"bank":id==Paving||id==Shore?"paving":id>=Footing?footing[id-Footing]:"snow";
        s.upload(name);
        s.mat.unsnapped=true;
        if(id<25){
            s.mat.gain=soilGain;s.mat.self_lit=.49f;
        }else if(id==Bank){
            s.mat.gain=1.13f;s.mat.self_lit=.38f;s.mat.plain=true;
        }else if(id==Cliff){
            s.mat.gain=1.85f;s.mat.self_lit=.41f;s.mat.plain=true;
        }else if(id==Shore||id>=Footing){
            s.mat.gain=1.46f;s.mat.self_lit=.41f;
        }else if(id==Pool||id==Stream){
            s.mat.gain=id==Pool?1.34f:1.29f;s.mat.self_lit=.66f;
        }else if(id==CapitalTrim){
            s.mat.gain=1.32f;s.mat.self_lit=.48f;
        }else if(id==Paving){
            s.mat.gain=1.24f;s.mat.self_lit=.36f;
        }else if(id>=TrailPaint){
            static constexpr float exposure[]={1.90f,1.25f,1.05f,1.04f,1.18f};
            static const P tint[]={{.81f,.90f,1.f},{.69f,.73f,.56f},{.95f,.86f,.70f},{.85f,.94f,.89f},{.73f,.67f,.66f}};
            const int r=id-TrailPaint;
            s.mat.gain=exposure[r];s.mat.self_lit=.56f;
            s.mat.tint=tint[r];s.mat.plain=r==1||r==4;
        }else if(id>=LanePaint){
            static constexpr float exposure[]={2.54f,1.37f,1.12f,1.08f,1.82f};
            s.mat.gain=exposure[id-LanePaint];s.mat.self_lit=.68f;
        }else{
            s.mat.gain=1.31f;s.mat.self_lit=.94f;
        }
        materials.emplace(id,s.mat);
        return s.mat;
    }
    static P paint(V p,float band,float clear,float bed,float wet,float rim,float capital){
        const V across(glm::dot(p,V(diagonal,diagonal)),glm::dot(p,V(-diagonal,diagonal)));
        const float broad=noise(across*V(.072f,.11f));
        const float patch=glm::smoothstep(.28f,.73f,.68f*broad+.32f*noise(p*.24f));
        const float bank=1.f-glm::smoothstep(.75f,3.f,-wet);
        const float verge=1.f-glm::smoothstep(.1f,2.8f,clear);
        static const P light[]={{.79f,.86f,.93f},{.65f,.88f,.60f},{1.f,.88f,.62f},{.62f,.79f,.73f},{.99f,.89f,.88f}};
        static const P dark[]={{.63f,.73f,.79f},{.40f,.63f,.40f},{.63f,.58f,.35f},{.35f,.56f,.52f},{.65f,.53f,.62f}};
        static const P worn[]={{.66f,.77f,.86f},{.72f,.68f,.47f},{.87f,.75f,.56f},{.50f,.64f,.58f},{.79f,.65f,.62f}};
        const int a=int(band),b=std::min(a+1,4);
        const float w=band-float(a);
        const float cover=std::max(patch,glm::smoothstep(.02f,.55f,bed)*.79f);
        P ground=glm::mix(glm::mix(light[a],light[b],w),glm::mix(dark[a],dark[b],w),cover);
        const float exposed=glm::smoothstep(.45f,.74f,broad)*std::max(.58f*verge,.66f*bed);
        ground=glm::mix(ground,P(.66f,.71f,.63f),exposed*(1.f-glm::smoothstep(0.f,1.f,band)));
        ground=glm::mix(ground,glm::mix(worn[a],worn[b],w),verge*(.42f+.36f*broad));
        ground=glm::mix(ground,P(.76f,.70f,.63f)*(.78f+.22f*broad),capital);
        const P edge=glm::mix(glm::mix(P(.68f,.57f,.60f),P(.82f,.92f,1.f),1.f-band*.25f),P(.77f,.71f,.64f),capital);
        const float crown=glm::smoothstep(.30f,.72f,noise(p*.18f+V(19,7)));
        const float rimWidth=glm::mix(1.15f,4.4f,crown);
        return glm::mix(ground*(1.f-.34f*bank),edge*(.74f+.26f*crown),
                        (1.f-glm::smoothstep(0.f,rimWidth,rim))*.74f);
    }
    struct GroundLight { float shadow=0, heat=0; };
    std::array<GroundLight,(tileSize+1)*(tileSize+1)> contactShade(V origin)const{
        constexpr int grid=tileSize+1;
        std::array<GroundLight,grid*grid> shade{};
        const auto low=key(origin-V(10),tileSize),high=key(origin+V(tileSize+10),tileSize);
        for(int y=low.second;y<=high.second;++y)for(int x=low.first;x<=high.first;++x){
            auto found=objects.find({x,y});
            if(found==objects.end())continue;
            for(const auto& obj:found->second){
                if(obj.deck)continue;
                auto node=kit.find(obj.name);
                if(node==kit.end())continue;
                const Bounds& b=node->second->mesh.bounds;
                if(!b.valid)continue;
                const V size(b.high.x-b.low.x,b.high.z-b.low.z);
                const P scale=objectScale(obj,b);
                const float height=(b.high.y-b.low.y)*scale.y;
                const V reach=glm::clamp(size*V(scale.x,scale.z)*.68f+V(.85f),V(1.1f),V(6.5f));
                const V shadowOffset=V(.60f,.48f)*std::min(height*.20f,1.4f);
                const float radius=std::max(reach.x,reach.y)*1.25f+glm::length(shadowOffset);
                const V p=obj.point-origin;
                const V sideways=perpendicular(obj.forward);
                const std::string_view name(obj.name);
                const float warmth=name=="kiln"||name=="vent"?.88f:name=="cinders"||name=="brazer"?.72f:0.f;
                for(int yy=std::max(0,int(std::floor(p.y-radius)));yy<grid&&yy<=p.y+radius;++yy)
                    for(int xx=std::max(0,int(std::floor(p.x-radius)));xx<grid&&xx<=p.x+radius;++xx){
                        const V delta=V(xx,yy)-p;
                        const V local=V(glm::dot(delta,obj.forward),glm::dot(delta,sideways))/reach;
                        const V cast=V(glm::dot(shadowOffset,obj.forward),glm::dot(shadowOffset,sideways))/reach;
                        const float core=1.f-glm::smoothstep(.02f,1.f,glm::dot(local,local));
                        const V offset=(local-cast)/1.25f;
                        const float penumbra=1.f-glm::smoothstep(.05f,1.f,glm::dot(offset,offset));
                        auto& value=shade[yy*grid+xx];
                        const float contact=core*.42f+penumbra*std::min(.27f,.07f+height*.036f);
                        value.shadow=std::min(.73f,1.f-(1.f-value.shadow)*(1.f-contact));
                        value.heat=std::max(value.heat,warmth*core);
                    }
            }
        }
        return shade;
    }
#include "pm_frontier_paths.inl"

    void terrain(const Match& m,Tile& tile,V origin,RouteTexture& routeTexture){
        constexpr int grid=tileSize+1;
        std::array<CutVertex,grid*grid> samples;
        std::array<int,grid*grid> regions;
        const auto shade=contactShade(origin);
        for(int y=0;y<grid;++y)for(int x=0;x<grid;++x){
            const V p=origin+V(x,y);
            const int s=station(m,p.x+p.y);
            const int r=closestLane(m,p,s)/7;
            float branchClear=4.f;
            const float clear=clearance(p,&branchClear);
            const float wet=water(m,p,r,clear);
            const float capitalDistance=homeDistance(m,p);
            const float height=groundHeight(p,r,clear,wet,capitalDistance);
            const float e=Frontier::margin(m,p);
            const int i=y*grid+x;
            float ashVerge=0.f;
            const float band=glm::mix(2.f,soilBand(m,p,s,ashVerge),glm::smoothstep(26.f,52.f,capitalDistance));
            const float capital=1.f-glm::smoothstep(23.f,34.f,capitalDistance);
            ashVerge*=glm::smoothstep(30.f,52.f,capitalDistance);
            P color=paint(p,band,clear,bedProfile(p),wet,e,capital);
            const float roadEdge=1.f-glm::smoothstep(.25f,1.60f,std::abs(clear-.72f));
            const float roadCenter=1.f-glm::smoothstep(-1.10f,.48f,clear);
            const float ash=glm::smoothstep(3.f,4.f,band);
            color*=1.f-roadEdge*ash*(.19f+.13f*ashVerge);
            const P roadTone=glm::mix(P(.84f,1.f,.93f),P(1.f,.68f,.43f),ash);
            color=glm::mix(color,color*roadTone*1.48f,roadCenter*ashVerge);
            color=flankPaint(p,color,band,branchClear);
            routeTexture[i]=finishRoute(p,band,color);
            const float shadow=shade[i].shadow*glm::mix(.71f,1.f,glm::smoothstep(-.9f,1.2f,branchClear));
            color=color*(1.f-shadow)+P(.53f,.20f,.045f)*shade[i].heat;
            const int a=int(band),b=std::min(a+1,4);
            color*=glm::mix(soilExposure[a],soilExposure[b],band-a)/soilGain;
            samples[i]={vertex(p,height,landUV(p),color),e,wet};
            samples[i].v.uv2=V(band,ashVerge);
            regions[i]=r;
        }
        for(int y=0;y<tileSize;++y)for(int x=0;x<tileSize;++x){
            const int a=y*grid+x;
            for(const auto& ids:{std::array<int,3>{a,a+1,a+grid},std::array<int,3>{a+1,a+grid+1,a+grid}}){
                Polygon triangle;
                triangle.count=3;
                const int r=std::min({regions[ids[0]],regions[ids[1]],regions[ids[2]]});
                for(int i=0;i<3;++i){
                    triangle.points[i]=samples[ids[i]];
                }
                const P normal=glm::normalize(glm::cross(triangle.points[1].v.pos-triangle.points[0].v.pos,
                                                        triangle.points[2].v.pos-triangle.points[0].v.pos));
                for(int i=0;i<3;++i)triangle.points[i].v.nrm=normal;
                auto land=clip(triangle,[](auto& v){return -.75f-v.water;});
                edgeSurface(m,tile,Bank,land,true,true);
                auto bank=clip(triangle,[](auto& v){return v.water+.75f;});
                bank=clip(bank,[](auto& v){return -v.water;});
                for(int i=0;i<bank.count;++i){
                    auto& v=bank.points[i];
                    v.v.uv=landUV(point(v.v));
                    if(v.water>-.001f)v.v.pos.y=-.25f;
                    const P tint=r==0?P(.74f,.87f,1.f):r==3?P(.48f,.76f,.67f):P(.79f,.72f,.56f);
                    for(int j=0;j<3;++j)
                        v.v.col[j]=uint8_t(255.f*tint[j]*glm::mix(.65f,1.f,glm::smoothstep(0.f,.75f,-v.water)));
                }
                edgeSurface(m,tile,r==0?Footing:r==3?Shore:Bank,bank,false,true);
                auto wet=clip(triangle,[](auto& v){return v.water;});
                for(int i=0;i<wet.count;++i){
                    auto& v=wet.points[i].v;
                    const float depth=glm::smoothstep(0.f,2.8f,wet.points[i].water);
                    const float ripple=.88f+.12f*noise(point(v)*.28f);
                    const P waterTint=glm::mix(r==0?P(.80f,.96f,1.f):P(.67f,.88f,.82f),
                                               r==3?P(.37f,.64f,.68f):P(.56f,.78f,.90f),depth)*ripple;
                    v.pos.y=-.25f;v.uv=landUV(point(v))*.69f;v.nrm=P(0,1,0);
                    for(int j=0;j<3;++j)v.col[j]=uint8_t(255.f*waterTint[j]);
                }
                edgeSurface(m,tile,r==3?Pool:Stream,wet,false,true);
            }
        }
    }
    void tileSurface(const Match& m,Tile& tile,int layer,Polygon poly,V origin){
        poly=clip(poly,[&](auto& v){return v.v.pos.x-origin.x;});
        poly=clip(poly,[&](auto& v){return origin.x+tileSize-v.v.pos.x;});
        poly=clip(poly,[&](auto& v){return -v.v.pos.z-origin.y;});
        poly=clip(poly,[&](auto& v){return origin.y+tileSize+v.v.pos.z;});
        for(int i=0;i<poly.count;++i)poly.points[i].edge=Frontier::margin(m,point(poly.points[i].v));
        edgeSurface(m,tile,layer,poly);
    }
    void paintPaths(const Match& m,Tile& tile,V origin,const RouteTexture& routeTexture){
        // The blend pair uses both texture slots, while pure soil can also
        // sample a road texture. Feather both back to the shared road paint.
        struct AshLayer {
            int soil, worn;
            std::vector<std::array<uint8_t,3>> ground;
        };
        AshLayer ash[]={{18,-2,{}},{19,19,{}},{24,-1,{}}};
        for(auto& layer:ash){
            const auto found=tile.surfaces.find(layer.soil);
            if(found==tile.surfaces.end())continue;
            const auto& vertices=found->second.vertices;
            if(std::none_of(vertices.begin(),vertices.end(),[](const Vertex& v){return v.uv2.y>0.f;}))continue;
            layer.ground.reserve(vertices.size());
            for(const auto& v:vertices)layer.ground.push_back({v.col[0],v.col[1],v.col[2]});
        }
        paths(m,tile,origin,routeTexture);
        for(const auto& layer:ash){
            if(layer.ground.empty())continue;
            auto found=tile.surfaces.find(layer.worn);
            if(found==tile.surfaces.end())found=tile.surfaces.find(layer.soil);
            auto& vertices=found->second.vertices;
            for(size_t i=0;i<vertices.size();++i){
                auto& v=vertices[i];
                const float fade=v.uv2.y;
                if(layer.soil!=layer.worn)v.uv2.x*=1.f-fade;
                for(int c=0;c<3;++c)
                    v.col[c]=uint8_t(std::lround(glm::mix(float(v.col[c]),float(layer.ground[i][c]),fade)));
            }
        }
    }

    void capital(const Match& m,Tile& tile,V origin){
        for(int id:{0,1}){
            const V home=m.base[id];
            if(glm::distance(home,origin+V(tileSize/2))>55)continue;
            Surface pavement;
            for(int j=-19;j<=19;++j){
                const float w=18.5f-std::max(0,std::abs(j)-10)*.92f+.4f*std::cos(j*1.4f);
                pavement.pair(home+V(j,-w),home+V(j,w),.006f,-6,P(.91f,.96f,.96f),j!=-19);
            }
            Landscape detail;
            detail.court(home,id);
            auto copy=[&](const Surface& s,int layer){
                for(size_t i=0;i<s.faces.size();i+=3){
                    Polygon p;p.count=3;
                    for(int j=0;j<3;++j)p.points[j].v=s.vertices[s.faces[i+j]];
                    tileSurface(m,tile,layer,p,origin);
                }
            };
            copy(pavement,Court);
            copy(detail.detail[0],Paving);
            copy(detail.detail[1],CapitalTrim);
        }
    }
    void solidBases(const Match& m,Tile& tile,V origin){
        // Keep the legible solid threshold, with chipped regional stone that
        // sinks into the surrounding relief and follows the existing footprint.
        static const P stone[]={{.72f,.85f,1.f},{.66f,.83f,.58f},{.94f,.83f,.65f},{.50f,.77f,.65f},{.89f,.76f,.80f}};
        static const std::array<V,8> outline={V(-.78f,-1),V(.69f,-.94f),V(1,-.62f),V(.94f,.61f),
                                              V(.74f,1),V(-.65f,.96f),V(-1,.67f),V(-.96f,-.56f)};
        for(const auto& o:solids){
            if(glm::distance(o.center,origin+V(tileSize/2))>tileSize*diagonal+o.halfLength+o.halfDepth)continue;
            const V side=perpendicular(o.forward);
            const int r=closestLane(m,o.center,station(m,o.center.x+o.center.y))/7;
            const float heights[]={-.12f,.09f,o.kind==1?.43f:.23f};
            const float reach[]={1.f,1.f,.83f};
            std::array<std::array<Vertex,8>,3> ring;
            const float clear=clearance(o.center);
            const float floor=grade(o.center,r,clear,water(m,o.center,r,clear));
            for(int j=0;j<3;++j)for(int i=0;i<8;++i){
                const V p=o.center+reach[j]*(outline[i].x*o.halfLength*o.forward+outline[i].y*o.halfDepth*side);
                const float edgeClear=clearance(p);
                const float gradeAtEdge=grade(p,r,edgeClear,water(m,p,r,edgeClear));
                const float h=(j==0?std::min(gradeAtEdge,floor):floor)+heights[j];
                const float tone=j==0?.53f:j==1?.72f+.09f*std::sin(i*1.7f):.88f+.06f*std::cos(i*2.4f);
                ring[j][i]=vertex(p,h,p/3.8f,stone[o.region]*tone);
            }
            auto face=[&](Vertex a,Vertex b,Vertex c,bool cap=false){
                P normal=glm::normalize(glm::cross(b.pos-a.pos,c.pos-a.pos));
                if(cap&&normal.y<0)normal=-normal;
                a.nrm=b.nrm=c.nrm=normal;
                Polygon polygon;polygon.count=3;
                polygon.points[0].v=a;polygon.points[1].v=b;polygon.points[2].v=c;
                tileSurface(m,tile,Footing+o.region,polygon,origin);
            };
            for(int j=1;j<3;++j)for(int i=0;i<8;++i){
                const int k=(i+1)%8;
                face(ring[j-1][i],ring[j-1][k],ring[j][k]);
                face(ring[j-1][i],ring[j][k],ring[j][i]);
            }
            const Vertex top=vertex(o.center,floor+heights[2],o.center/3.8f,stone[o.region]*.87f);
            for(int i=0;i<8;++i)face(top,ring[2][i],ring[2][(i+1)%8],true);
        }
    }
    CrossingMesh deckMesh(const Node& n,int region){
        auto found=deckMeshes.find(n.name);
        if(found!=deckMeshes.end())return found->second;
        Surface cap,rails;
        for(size_t i=0;i<n.idx.size();i+=3){
            Polygon p;p.count=3;
            bool walkingSurface=true;
            for(int j=0;j<3;++j){
                auto& v=p.points[j].v;
                v=n.verts[n.idx[i+j]];
                walkingSurface &= std::abs(v.pos.y-.115f)<.001f;
            }
            if(walkingSurface){
                p=clip(p,[](auto& v){return 2.f-v.v.pos.z;});
                p=clip(p,[](auto& v){return 2.f+v.v.pos.z;});
                if(region==2||region==3)for(int j=0;j<p.count;++j){
                    auto& v=p.points[j].v;
                    v.uv=V(v.pos.x,v.pos.z)*.38f;
                    const float tone=.89f+.11f*noise(V(v.pos.x,v.pos.z)*1.25f);
                    for(int c=0;c<3;++c)v.col[c]=uint8_t(255.f*tone);
                }
                emit(cap,p);
                continue;
            }
            // Keep paired pieces of the authored rail and its posts, with
            // gaps beside the lane and at both ends. The cap stays at y=.115.
            for(float side:{-1.f,1.f})for(float end:{-1.f,1.f}){
                auto cluster=clip(p,[&](const auto& v){return side*v.v.pos.z-2.f;});
                cluster=clip(cluster,[&](const auto& v){return end*v.v.pos.x-2.78f;});
                cluster=clip(cluster,[&](const auto& v){return 5.22f-end*v.v.pos.x;});
                cluster=clip(cluster,[](const auto& v){return v.v.pos.y-.07f;});
                for(int j=0;j<cluster.count;++j){
                    auto& v=cluster.points[j].v;
                    v.pos.y=.115f+(v.pos.y-.115f)*.54f;
                    v.nrm=glm::normalize(v.nrm*P(1.f,1.f/.54f,1.f));
                }
                emit(rails,cluster);
            }
        }
        CrossingMesh crossing;
        if(!cap.faces.empty())crossing.cap=mesh_create(cap.vertices,cap.faces);
        if(!rails.faces.empty())crossing.rails=mesh_create(rails.vertices,rails.faces);
        deckMeshes.emplace(n.name,crossing);
        return crossing;
    }
    static P objectScale(const Object& obj,const Bounds& b){
        if(obj.halfLength<=0.f)return P(obj.scale,obj.scale*obj.heightScale,obj.scale);
        // Match the whole sight-blocking length, even on shallow cover.
        const float x=1.93f*obj.halfLength/std::max(.01f,b.high.x-b.low.x);
        const float z=1.87f*obj.halfDepth/std::max(.01f,b.high.z-b.low.z);
        return P(x,std::min(obj.scale,std::max(x,z)),z);
    }
    void populate(const Match& m,Tile& tile,Key k){
        auto found=objects.find(k);
        if(found==objects.end())return;
        for(const auto& obj:found->second){
            auto it=kit.find(obj.name);
            if(it==kit.end())continue;
            const Node& n=*it->second;
            const std::string_view name(obj.name);
            const int deckRegion=obj.deck?int(std::find(std::begin(decks),std::end(decks),name)-std::begin(decks)):0;
            if(deckRegion>=5)continue;
            const CrossingMesh crossing=obj.deck?deckMesh(n,deckRegion):CrossingMesh{};
            const Mesh mesh=obj.deck?crossing.cap:n.mesh;
            const auto& b=mesh.bounds;
            if(!b.valid)continue;
            const bool solid=obj.halfLength>0.f;
            const P scale=objectScale(obj,b);
            const V p=obj.point;
            const int r=closestLane(m,p,station(m,p.x+p.y))/7;
            const float clear=clearance(p);
            const float wet=water(m,p,r,clear);
            const float h=obj.capital?0.f:groundHeight(p,r,clear,wet,homeDistance(m,p));
            const float yaw=std::atan2(obj.forward.y,obj.forward.x);
            const float lift=obj.deck?-.075f:obj.capital?0.f:h-b.low.y*scale.y+(solid?.12f:0.f);
            M at=glm::rotate(glm::translate(M(1),xyz(p,lift)),yaw,P(0,1,0));
            at=glm::scale(at,scale);
            if(solid)
                at=glm::translate(at,P(-.5f*(b.high.x+b.low.x),0,-.5f*(b.high.z+b.low.z)));
            auto mat=n.mat;
            mat.unsnapped=true;mat.gain=obj.halfLength>0?1.54f:1.35f;mat.self_lit=.30f;
            if(name=="oak")mat.gain=1.23f;
            if(name=="cinders"||name=="brazer"){mat.gain=2.12f;mat.self_lit=.87f;}
            if(name=="crag"||name=="vent"){mat.gain=1.66f;mat.self_lit=.43f;}
            if(name=="kiln"){mat.gain=1.76f;mat.self_lit=.51f;}
            if(obj.capital){mat.gain=name=="oak"?1.06f:1.22f;mat.self_lit=.24f;}
            if(obj.tint!=P(1.f)){
                mat.plain=true;
                mat.tint*=obj.tint;
                mat.self_lit=.88f;
            }
            auto place=[&](const Mesh& part,const Material& paint){
                const auto& box=part.bounds;
                if(!box.valid)return false;
                Bounds bounds;
                for(float x:{box.low.x,box.high.x})for(float z:{box.low.z,box.high.z}){
                    const P foot(at*glm::vec4(x,0,z,1));
                    if(!obj.capital&&Frontier::margin(m,V(foot.x,-foot.z))<0)return false;
                    for(float y:{box.low.y,box.high.y})bounds.include(P(at*glm::vec4(x,y,z,1)));
                }
                tile.items.push_back({part,at,paint,bounds});
                return true;
            };
            if(obj.deck){
                static const P stone[]={{.77f,.90f,.96f},{.89f,.84f,.65f},{.92f,.81f,.66f},
                                        {.54f,.82f,.74f},{.98f,.88f,.77f}};
                Material cap=deckRegion==2||deckRegion==3?material(Paving):mat;
                cap.tint=stone[deckRegion];
                cap.gain=deckRegion==3?1.13f:1.21f;
                cap.self_lit=.42f;
                mat.gain=1.14f;
                mat.tint=glm::mix(P(1.f),stone[deckRegion],.43f);
                if(place(mesh,cap)&&!obj.openDeck)place(crossing.rails,mat);
            }else{
                place(mesh,mat);
            }
        }
    }
    void draw(const Session& s){
        const auto& m=s.match;
        setup(m);++frame;
        const float viewRadius=(s.inspection?1.65f:1.39f)*s.half+19.f;
        const auto low=key(s.center-V(viewRadius),tileSize), high=key(s.center+V(viewRadius),tileSize);
        for(int y=low.second;y<=high.second;++y)for(int x=low.first;x<=high.first;++x){
            const Key k{x,y};
            const V origin(x*tileSize,y*tileSize);
            if(Frontier::margin(m,origin+V(tileSize/2)) < -tileSize*diagonal-8.f)continue;
            auto [it,newTile]=tiles.try_emplace(k);
            auto& tile=it->second;
            tile.seen=frame;
            if(newTile){
                const auto& boundary=Frontier::boundary(m);
                for(size_t i=0;i<boundary.size();++i){
                    const V a=boundary[i],b=boundary[(i+1)%boundary.size()];
                    const V min=glm::min(a,b),max=glm::max(a,b);
                    if(min.x<=origin.x+tileSize+1&&min.y<=origin.y+tileSize+1&&max.x>=origin.x-1&&max.y>=origin.y-1)
                        tile.edges.push_back(int(i));
                }
                RouteTexture routeTexture;
                terrain(m,tile,origin,routeTexture);
                paintPaths(m,tile,origin,routeTexture);
                capital(m,tile,origin);
                solidBases(m,tile,origin);
                populate(m,tile,k);
                for(auto& [id,surface]:tile.surfaces){
                    if(surface.faces.empty())continue;
                    surface.mat=material(id);
                    surface.upload("");
                }
            }
            for(const auto& [id,surface]:tile.surfaces)
                if(surface.mesh.count&&ps1_visible(surface.mesh.bounds,M(1)))ps1_draw(surface.mesh,surface.mat,M(1));
            for(const auto& item:tile.items)
                if(ps1_visible(item.bounds,M(1)))ps1_draw(item.mesh,item.material,item.transform);
        }
        if(tiles.size()>48)for(auto it=tiles.begin();it!=tiles.end();){
            if(frame-it->second.seen>15){it->second.release();it=tiles.erase(it);}
            else ++it;
        }
    }
};
