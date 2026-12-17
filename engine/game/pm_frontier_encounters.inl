    bool dress(const Match& m,const char* name,V p,V forward,float scale,int region,
               float spacing=0.f,bool fullFootprint=false,P tint=P(1.f),float heightScale=1.f){
        const auto found=kit.find(name);
        if(found==kit.end())return false;
        const Bounds& b=found->second->mesh.bounds;
        if(!b.valid)return false;
        const float clear=clearance(p);
        const float edge=Frontier::margin(m,p);
        auto wet=[&](V q,float qClear){
            return water(m,q,closestLane(m,q,station(m,q.x+q.y))/7,qClear);
        };
        if(clear<.40f||edge<.50f||wet(p,clear)>-.55f)return false;
        if(spacing>0.f){
            const auto lo=key(p-V(spacing),tileSize),hi=key(p+V(spacing),tileSize);
            for(int y=lo.second;y<=hi.second;++y)for(int x=lo.first;x<=hi.first;++x){
                const auto nearby=objects.find({x,y});
                if(nearby==objects.end())continue;
                for(const auto& item:nearby->second)
                    if(glm::distance(p,item.point)<spacing)return false;
            }
        }

        // GLB +Z points to the right of +X in match coordinates.
        const V right=-perpendicular(forward);
        const V low(b.low.x,b.low.z),high(b.high.x,b.high.z);
        const V offset=(low+high)*.5f, extent=(high-low)*.5f;
        const auto& geometry=Frontier::Detail::geometry(m);
        auto fits=[&](float size){
            const V center=p+size*(forward*offset.x+right*offset.y);
            const V half=extent*size;
            const Frontier::Solid footprint{center,forward,half.x,half.y,region,0};
            for(float x:{-1.f,1.f})for(float y:{-1.f,1.f}){
                const V corner=center+forward*(x*half.x)+right*(y*half.y);
                if(Frontier::margin(m,corner)<.18f)return false;
                if(wet(corner,clearance(corner))>-.15f)return false;
            }

            const V reach=glm::abs(forward)*half.x+glm::abs(right)*half.y;
            auto overlaps=[&](V other,V axis,V otherHalf,float padding){
                const V side=perpendicular(axis);
                auto separated=[&](V test){
                    const float span=half.x*std::abs(glm::dot(forward,test))
                        +half.y*std::abs(glm::dot(right,test))
                        +otherHalf.x*std::abs(glm::dot(axis,test))
                        +otherHalf.y*std::abs(glm::dot(side,test));
                    return std::abs(glm::dot(other-center,test))>=span+padding;
                };
                return !separated(forward)&&!separated(right)&&!separated(axis)&&!separated(side);
            };
            const auto lo=key(center-reach,cellSize),hi=key(center+reach,cellSize);
            for(int x=lo.first;x<=hi.first;++x)for(int y=lo.second;y<=hi.second;++y){
                const auto cell=treads.find({x,y});
                if(cell==treads.end())continue;
                for(const auto& tread:cell->second){
                    const double gap=tread.width+.20f;
                    if(Frontier::Detail::solidDistance2(footprint,tread.a,tread.b)<gap*gap)return false;
                }
            }

            // Keep the existing interactive cover and landmarks distinct from their surrounds.
            const float station=center.x+center.y;
            const float reachSum=reach.x+reach.y+solidStationReach+.18f;
            auto it=std::lower_bound(geometry.solidStations.begin(),geometry.solidStations.end(),
                                     std::pair{station-reachSum,-1});
            for(;it!=geometry.solidStations.end()&&it->first<=station+reachSum;++it){
                const auto& solid=geometry.solids[it->second];
                if(overlaps(solid.center,solid.forward,V(solid.halfLength,solid.halfDepth),.12f))return false;
            }

            if(fullFootprint){
                // Sample edges and the interior too: a ribbon can cross a dry-cornered box.
                const int stepsX=std::max(1,int(std::ceil(2.f*half.x)));
                const int stepsY=std::max(1,int(std::ceil(2.f*half.y)));
                for(int x=0;x<=stepsX;++x)for(int y=0;y<=stepsY;++y){
                    const V q=center+forward*(half.x*(2.f*x/stepsX-1.f))
                                    +right*(half.y*(2.f*y/stepsY-1.f));
                    if(Frontier::margin(m,q)<.18f||wet(q,clearance(q))>-.15f)return false;
                }
                const auto lowTile=key(center-reach-V(12.f),tileSize);
                const auto highTile=key(center+reach+V(12.f),tileSize);
                for(int x=lowTile.first;x<=highTile.first;++x)for(int y=lowTile.second;y<=highTile.second;++y){
                    const auto tile=objects.find({x,y});
                    if(tile==objects.end())continue;
                    for(const auto& item:tile->second){
                        if(item.halfLength>0.f)continue; // Already tested as gameplay solids.
                        const auto model=kit.find(item.name);
                        if(model==kit.end()||!model->second->mesh.bounds.valid)continue;
                        const auto& box=model->second->mesh.bounds;
                        const V min(box.low.x,box.low.z),max(box.high.x,box.high.z);
                        const V local=(max+min)*(.5f*item.scale);
                        const V other=item.point+item.forward*local.x-perpendicular(item.forward)*local.y;
                        if(overlaps(other,item.forward,(max-min)*(.5f*item.scale),.16f))return false;
                    }
                }
            }
            return true;
        };
        for(float fraction:{1.f,.86f,.72f,.58f,.44f,.32f}){
            const float size=scale*fraction;
            if(size<.30f)break;
            if(fits(size)){
                Object prop{name,p,forward,size};
                prop.tint=tint;
                prop.heightScale=heightScale;
                object(prop);
                return true;
            }
            if(fullFootprint)break; // Search other poses at this scale before reducing it.
        }
        return false;
    }

    struct Accent { const char* name; float along,across,scale,turn; };
#include "pm_frontier_cast.inl"

    struct PathFrame { V p,forward; };
    static float encounterPathLength(const Frontier::Route& route){
        float length=0.f;
        for(size_t i=1;i<route.path.size();++i)
            length+=glm::distance(route.path[i-1],route.path[i]);
        return length;
    }

    static PathFrame alongPath(const Frontier::Route& route,float distance,bool reverse=false){
        const auto& path=route.path;
        const size_t end=path.size()-1;
        auto at=[&](size_t i){return path[reverse?end-i:i];};
        for(size_t i=1;i<path.size();++i){
            const V a=at(i-1),delta=at(i)-a;
            const float length=glm::length(delta);
            if(length<.001f)continue;
            if(distance<=length||i==end)
                return {a+delta*std::min(1.f,distance/length),delta/length};
            distance-=length;
        }
        return {at(0),route.forward};
    }

    size_t encounterBranch(size_t first,const Composition& plan)const{
        const auto& site=routes[first];
        const size_t selected=first+plan.branch;
        if(selected>=routes.size()||routes[selected].exit||routes[selected].branch!=plan.branch||
            routes[selected].lane!=site.lane||routes[selected].trail!=site.trail)return first;
        return selected;
    }

    void dressEncounterFocus(const Match& m,size_t first){
        const auto& site=routes[first];
        const bool lane=site.trail<0;
        const Composition& plan=lane?laneCompositions[site.lane]:campCompositions[site.trail];
        const auto& branch=routes[encounterBranch(first,plan)];
        const float focus=plan.station*.01f*encounterPathLength(branch);
        const PathFrame frame=alongPath(branch,focus);
        V back=perpendicular(frame.forward);
        if(glm::dot(back,frame.p-site.center)<0.f)back=-back;
        if(plan.inward)back=-back;
        const int r=site.region;

        // Retain the existing focus and its terrain relief.
        const auto& regionalKit=encounterKit[r];
        const auto& shape=encounterShapes[plan.shape];
        const float turn=plan.turn*.1f;
        const V forward=frame.forward*std::cos(turn)+back*std::sin(turn);
        const float scale=plan.scale*.01f;
        for(float setback:{0.f,2.2f,4.4f})for(float lead:{0.f,-2.4f,2.4f}){
            const V crown=frame.p+back*(shape.setback+setback)+frame.forward*lead;
            if(!dress(m,regionalKit[plan.hero],crown,forward,scale,r,2.8f))continue;
            const float sign=plan.turn<0?-1.f:1.f;
            const V shoulder=crown+frame.forward*(sign*shape.span)+back*shape.depth;
            dress(m,regionalKit[plan.shoulder],shoulder,frame.forward,scale*shape.shoulderScale,r,2.4f);
            const V toe=crown-frame.forward*(sign*shape.toe)-back*1.3f;
            dress(m,Districts::strata(r),toe,forward,.82f,r,1.9f);
            dress(m,plants[r],shoulder-back*2.15f,frame.forward,.77f,r,1.45f);
            bed(crown,frame.forward,shape.span+2.4f,4.2f,shape.rise);
            return;
        }
    }

    PathFrame encounterApproach(const Match& m,const Frontier::Route& site,float along)const{
        if(site.trail>=0){
            const auto& trail=m.trails[site.trail];
            const V delta=along<0.f?trail.center-trail.a:trail.b-trail.center;
            const float length=glm::length(delta);
            const V forward=length>.001f?delta/length:site.forward;
            return {site.center+forward*std::clamp(along,-length,length),forward};
        }
        const auto& lane=m.lanes[site.lane];
        const float s=lane.dist[lane.path.size()/2]+along;
        return {lane.at(s),glm::normalize(lane.at(s+.7f)-lane.at(s-.7f))};
    }

    void dressEncounterBanks(const Match& m,size_t first){
        const auto& site=routes[first];
        const int r=site.region;
        const auto& plan=site.trail<0?laneCompositions[site.lane]:campCompositions[site.trail];
        const auto& shape=encounterShapes[plan.shape];
        const auto& branch=routes[encounterBranch(first,plan)];
        const auto& kitPieces=encounterKit[r];
        const char* nature=Districts::mainProp(r);
        const char* toe=Districts::strata(r);
        static constexpr const char* architecture[]={"beacon","arch","mill","seaGate","kiln"};
        static constexpr const char* narrow[]={"beacon","ruin","finial","ruin","vent"};
        static constexpr int tallPieces[]={0b10011,0b10111,0b00011,0b00011,0b01011};
        const auto tall=[&](int piece){return (tallPieces[r]&(1<<piece))!=0;};
        const char* skyline=tall(plan.hero)?kitPieces[plan.hero]:nature;
        const char* counter=tall(plan.shoulder)&&plan.shoulder!=plan.hero?kitPieces[plan.shoulder]:architecture[r];
        const float front=plan.turn>0?1.f:-1.f;
        const auto focus=alongPath(branch,plan.station*.01f*encounterPathLength(branch));
        const float branchBank=glm::dot(focus.p-site.center,site.side)<0.f?-1.f:1.f;
        const float dominant=plan.inward?-branchBank:branchBank;
        const float yaw=plan.turn*.071f;
        const float bendLead=std::clamp(glm::dot(focus.p-site.center,site.forward),-8.f,8.f);

        // A bent branch supplies a second edge to follow when the main shoulder
        // is pinched by a fork. The chosen axis stays oriented with the approach.
        auto bendFrame=[&](PathFrame approach,float side){
            PathFrame result=approach;
            float best=9.f*9.f;
            const V toward=approach.p+side*perpendicular(approach.forward)*4.5f;
            for(size_t j=1;j<branch.path.size();++j){
                const V a=branch.path[j-1],d=branch.path[j]-a;
                const float length2=glm::dot(d,d);
                if(length2<.001f)continue;
                const V p=a+d*std::clamp(glm::dot(toward-a,d)/length2,0.f,1.f);
                const float distance=glm::dot(toward-p,toward-p);
                if(distance>=best)continue;
                best=distance;
                const float orient=glm::dot(d,approach.forward)<0.f?-1.f:1.f;
                result={p,d*(orient/std::sqrt(length2))};
            }
            return result;
        };

        for(bool principal:{true,false})for(float bank:{dominant,-dominant}){
            const bool leadBank=bank==dominant;
            const float sign=front*(leadBank==principal?1.f:-1.f);
            // Stagger both silhouettes and both approach groups. Long, shallow
            // shoulders read lengthwise, while deeper crests sit behind the bend.
            const float shift=(plan.station-50)*.055f+bendLead*(leadBank?.27f:-.13f);
            const float along=sign*(principal?6.f+shape.toe*.60f:
                leadBank?8.f+shape.span*.55f:7.f+shape.depth*.58f)+shift;
            const auto approach=encounterApproach(m,site,along);
            const float side=bank*(glm::dot(perpendicular(approach.forward),site.side)<0.f?-1.f:1.f);
            const auto bend=bendFrame(approach,side);
            const std::array<PathFrame,2> frames=leadBank&&principal?
                std::array<PathFrame,2>{bend,approach}:std::array<PathFrame,2>{approach,bend};
            const char* anchor=principal?(leadBank?skyline:counter):(leadBank?architecture[r]:nature);
            const float height=principal?std::max(1.16f,plan.scale*.0104f):.83f+shape.shoulderScale*.19f;
            const float setback=principal?shape.setback+(leadBank?.25f:1.45f):4.35f+shape.depth*.32f;
            V crown=site.center,axis=approach.forward,normal=side*perpendicular(axis);
            auto tryAnchor=[&](const char* piece,float size,const PathFrame& f){
                const V n=side*perpendicular(f.forward);
                const V aim=f.forward*std::cos(yaw)+n*std::sin(yaw);
                for(float depth:{0.f,2.3f,4.8f,7.4f,10.f,-1.6f})
                    for(float slide:{0.f,2.6f,-2.6f,5.f,-5.f}){
                    const V p=f.p+n*(setback+depth)+f.forward*(sign*slide);
                    const V delta=p-site.center;
                    const float distance2=glm::dot(delta,delta);
                    if(distance2<16.f||distance2>324.f||bank*glm::dot(delta,site.side)<2.6f)continue;
                    if(!dress(m,piece,p,aim,size,r,1.75f,true))continue;
                    crown=p;
                    axis=f.forward;
                    normal=n;
                    return true;
                }
                return false;
            };
            auto placeAnchor=[&](const char* piece){
                // Wheat Reservoir's near mill must stay below the bridge sightline.
                const float roof=site.trail<0&&site.lane==17&&std::string_view(piece)=="mill"
                    ?std::min(height,.86f):height;
                for(float fraction:{1.f,.82f,.68f})for(const auto& frame:frames)
                    if(tryAnchor(piece,roof*fraction,frame))return true;
                return false;
            };
            const char* placedAnchor=anchor;
            if(!placeAnchor(anchor)){
                placedAnchor=narrow[r];
                const bool fitsApproach=std::string_view(placedAnchor)!=anchor&&placeAnchor(placedAnchor);
                if(!fitsApproach){
                    // At a shallow fork, continue along the same bank past
                    // the junction rather than crowding the two treads.
                    if(!principal)continue;
                    const auto middle=encounterApproach(m,site,0.f);
                    const auto otherEnd=encounterApproach(m,site,-sign*6.f);
                    if(!tryAnchor(placedAnchor,height*.84f,middle)&&
                       !tryAnchor(placedAnchor,height*.84f,otherEnd)){
                        placedAnchor=Districts::lamp(r);
                        if(!tryAnchor(placedAnchor,height,middle)&&
                           !tryAnchor(placedAnchor,height,otherEnd))continue;
                    }
                }
            }

            // The anchor's shoulder steps down to the route. Try its other end
            // if the preferred end is occupied by a branch, a pool, or a solid.
            auto accent=[&](const char* piece,float advance,float depth,float scale,float turn){
                const V aim=axis*std::cos(turn)+normal*std::sin(turn);
                for(float end:{1.f,-1.f})for(float drift:{0.f,1.6f,-1.3f}){
                    const V p=crown+axis*(sign*advance*end)+normal*(depth+drift);
                    const V delta=p-site.center;
                    if(glm::dot(delta,delta)>18.5f*18.5f||bank*glm::dot(delta,site.side)<2.6f)continue;
                    if(dress(m,piece,p,aim,scale,r,1.45f,true))return;
                }
            };
            if(principal){
                accent(std::string_view(placedAnchor)==nature?counter:nature,shape.span+.75f,
                       1.15f+shape.depth*.45f,.84f+shape.shoulderScale*.21f,-yaw*.75f);
            }else if(r>=2){
                const char* flank=r==2?"wheat":r==3?"weir":"parapet";
                accent(flank,shape.span*.62f,1.6f,.84f+shape.shoulderScale*.22f,-yaw*.65f);
            }
            accent(toe,-shape.toe,principal?-1.9f:-1.15f,.76f+shape.rise*.46f,yaw*.45f);
            accent(Districts::herbs(r),2.35f+shape.depth*.35f,-2.3f,.86f+shape.rise*.48f,-yaw);
        }
    }

    void dressEncounter(const Match& m,size_t first){
        dressEncounterFocus(m,first);
        // Place the new dressing after all existing beds and focal pieces have
        // been decided. These props cast shade without changing terrain relief.
        if(routes[first].trail!=int(m.trails.size())-1)return;
        for(size_t i=0;i<=first;++i)
            if(!routes[i].exit&&routes[i].branch==0)dressEncounterBanks(m,i);
        dressBends(m);
    }

    // Pass 2 review IDs. Exit ownership follows the originating W/E camp,
    // even when the landing is on the next lane or across a district seam.
    static bool pass2MouthSite(const Frontier::Route& route){
        static constexpr int lanes[]={1,2,5,7,9,13,15,16,18,19,21,22,23,26,29,32,33,34};
        static constexpr int west[]={1,3,4,6,11,15,16,17,18,19,20,22,24,26,28,30,31,32};
        static constexpr int east[]={1,2,3,8,9,10,11,12,14,15,16,17,18,19,20,22,23,24,26,27,28,29,33};
        if(route.trail<0)return std::binary_search(std::begin(lanes),std::end(lanes),route.lane+1);
        const int gap=route.trail/2+1;
        return route.trail%2==0 ? std::binary_search(std::begin(west),std::end(west),gap)
                               : std::binary_search(std::begin(east),std::end(east),gap);
    }

    struct MouthPieces { const char* anchor; const char* verge; const char* accent; };
    static MouthPieces mouthPieces(const Frontier::Route& route,bool reverse){
        const int r=route.region;
        if(r==2){
            const int gap=route.trail/2+1;
            if(route.trail<0&&route.lane==15)return {"orchard","roses","finial"}; // L16 orchard relay
            if(route.trail>=0&&gap==18)return {"wall","wheat","finial"}; // J18 stone apron
            if(route.trail>=0&&gap==20&&route.trail%2==0)
                return route.lane==gap-1 ? MouthPieces{"orchard","roses","finial"}
                                         : MouthPieces{"wheat","roses","finial"};
            if(route.trail>=0&&gap==16&&route.trail%2==0)return {"wheat","wheat","roses"};
            if(route.trail<0&&route.lane==20)return {"wheat","wheat","finial"}; // L21 crop border
            if(route.branch>0||reverse)return {"wheat","roses","finial"};
            return {"finial","wheat","roses"};
        }
        static constexpr MouthPieces palette[]={
            {"frost","frost","beacon"},
            {"fern","fern","jade"},
            {"wheat","roses","finial"},
            {"lotus","reef","jade"},
            {"cinders","cinders","brazer"}
        };
        return palette[r];
    }

    void dressReviewedMouth(const Match& m,const Frontier::Route& route,bool reverse,float length){
        const auto pieces=mouthPieces(route,reverse);
        const int r=route.region;
        const V mouth=reverse?route.path.back():route.path.front();
        // Rank planting starts at 3.6 m of branch clearance and uses 1.8 m
        // spacing. Also reserve the rim's maximum inset, plant offset and spacing.
        auto plant=[&](const char* piece,float side,float at,float size,float turn){
            for(float scale:{size,size*.76f,size*.58f})
                for(float stagger:{0.f,1.4f,-1.4f,2.8f})
                    for(float offset:{2.6f,3.1f,2.25f,3.4f}){
                        const auto frame=alongPath(route,std::clamp(at+stagger,1.f,length*.46f),reverse);
                        const V normal=perpendicular(frame.forward)*side;
                        const V p=frame.p+normal*offset;
                        float branchClear=4.f;
                        clearance(p,&branchClear);
                        if(branchClear>1.78f||glm::distance(p,mouth)>9.f||Frontier::margin(m,p)<7.2f)
                            continue;
                        const V aim=frame.forward*std::cos(turn)+normal*std::sin(turn);
                        if(dress(m,piece,p,aim,scale,r,1.4f,true))return true;
                    }
            return false;
        };

        const bool paired=route.exit||r==0||r==2;
        const float lead=(reverse||route.branch%2==0)?1.f:-1.f;
        for(float side:{lead,-lead}){
            const bool first=side==lead;
            const float start=first?3.1f:paired?3.8f:5.7f;
            if(!plant(first||paired?pieces.anchor:pieces.verge,side,start,1.12f,first?.11f:-.19f))
                plant(pieces.accent,side,start,.94f,.16f);
            if(first||r==2)
                plant(pieces.verge,side,start+3.0f,r==2?1.0f:.86f,first?-.14f:.22f);
        }
        if(!route.exit&&route.branch>0)
            plant(pieces.accent,lead,2.15f,1.02f,.28f);
    }

#include "pm_priority_ice.inl"
#include "pm_priority_hay.inl"
#include "pm_priority_lava.inl"
#include "pm_frontier_crops.inl"
#include "pm_frontier_finish.inl"
#include "pm_frontier_bends.inl"
    void markMouths(const Match& m,const Frontier::Route& route){
        if(route.path.size()<2)return;
        const int r=route.region;
        for(bool reverse:{false,true}){
            const char* signal=route.exit?plants[r]:Districts::lamp(r);
            // A few metres in, the parent road and the branch have separated.
            // Test both banks so each marker fits even at a welded or shallow fork.
            for(float side:{1.f,-1.f}){
                bool placed=false;
                for(float distance:{3.2f,5.f,7.2f,9.5f}){
                    const auto f=alongPath(route,distance,reverse);
                    const V normal=perpendicular(f.forward)*side;
                    for(float offset:{2.55f,3.25f,4.15f}){
                        const float size=route.exit?.67f:.63f;
                        if(dress(m,signal,f.p+normal*offset,f.forward,size,r,1.5f)){
                            placed=true;
                            break;
                        }
                    }
                    if(placed)break;
                }
                if(placed&&!route.exit)break;
            }
        }

        // The scene visits exits first, then local branches in route order.
        // Finish all original markers before adding anything that uses spacing.
        if(route.exit)return;
        const auto* next=&route+1;
        if(next!=routes.data()+routes.size()&&!next->exit)return;
        for(const auto& reviewed:routes){
            if(!pass2MouthSite(reviewed)||reviewed.path.size()<2)continue;
            const float length=encounterPathLength(reviewed);
            if(length<3.f)continue;
            dressReviewedMouth(m,reviewed,true,length);
            dressReviewedMouth(m,reviewed,false,length);
        }
    }
