    static float branchWear(float clear,float scuff){
        return 1.f-glm::smoothstep(-.50f,.66f,clear+scuff);
    }

    // Paint the packed tread and its banks on the same lattice as the terrain.
    static P flankPaint(V p,P color,float band,float clear){
        if(clear>1.4f)return color;
        static const P tread[]={{.46f,.52f,.58f},{.78f,.71f,.49f},{.94f,.81f,.54f},
                               {.87f,.91f,.70f},{.92f,.63f,.42f}};
        const float wear=noise(p*.46f);
        const float scuff=.24f*(wear-.5f)+.20f*(noise(p*.17f)-.5f);
        const float core=branchWear(clear,scuff);
        const float shoulder=1.f-glm::smoothstep(-.18f,1.25f,clear+scuff);
        const int a=int(band),b=std::min(a+1,4);
        const P stone=glm::mix(tread[a],tread[b],band-a)*(.91f+.13f*wear);
        const P floor=glm::mix(color,stone,core*.88f);
        return floor*(1.f-.30f*shoulder*(1.f-core)*(.82f+.18f*wear));
    }

    static bool needsRouteFinish(int lane,int trail){
        // One-based site IDs from individual/pass2/attention.json. Exits follow
        // their owning camp even when the receiving lane has passed review.
        static constexpr int lanes[]={1,2,5,7,9,13,15,16,18,19,21,22,23,26,29,32,33,34};
        static constexpr int west[]={1,3,4,6,11,15,16,17,18,19,20,22,24,26,28,30,31,32};
        static constexpr int east[]={1,2,3,8,9,10,11,12,14,15,16,17,18,19,20,22,23,24,26,27,28,29,33};
        if(trail<0)return std::binary_search(std::begin(lanes),std::end(lanes),lane+1);
        const int gap=trail/2+1;
        return trail%2?std::binary_search(std::begin(east),std::end(east),gap)
                      :std::binary_search(std::begin(west),std::end(west),gap);
    }

    using RouteTexture=std::array<float,(tileSize+1)*(tileSize+1)>;

    // Finish the existing terrain, using distance to the entire route network
    // so the banks wrap bends and open up where two treads meet.
    float finishRoute(V p,float band,P& color)const{
        const auto nearby=treads.find(key(p,cellSize));
        if(nearby==treads.end())return 0.f;
        float approach=4.f,flank=4.f,link=4.f,exit=4.f;
        float lane=4.f,approved=4.f;
        const Segment* plough=nullptr;
        for(const auto& segment:nearby->second){
            const float gap=segmentDistance(p,segment.a,segment.b)-segment.width;
            switch(segment.finish){
            case RouteFinish::PloughApron:
                plough=&segment;
                [[fallthrough]];
            case RouteFinish::Approach: approach=std::min(approach,gap); break;
            case RouteFinish::Flank: flank=std::min(flank,gap); break;
            case RouteFinish::Link: link=std::min(link,gap); break;
            case RouteFinish::Exit: exit=std::min(exit,gap); break;
            case RouteFinish::Original:
                if(segment.kind==Tread::Lane)lane=std::min(lane,gap);
                else approved=std::min(approved,gap);
                break;
            }
        }
        const float branch=std::min({flank,link,exit});
        const float clear=std::min(approach,branch);
        if(clear>=2.45f||lane<=-.95f||approved<=.90f)return 0.f;

        struct FinishPalette { P tread,link,bank,lip; };
        static const FinishPalette finish[]={
            {{.31f,.42f,.56f},{.43f,.56f,.68f},{.28f,.39f,.56f},{.88f,.97f,1.f}},
            {{.88f,.71f,.42f},{.64f,.45f,.28f},{.25f,.31f,.17f},{.68f,.72f,.35f}},
            {{1.f,.94f,.75f},{.87f,.77f,.59f},{.37f,.25f,.13f},{.77f,.56f,.29f}},
            {{.88f,.94f,.78f},{.64f,.86f,.78f},{.21f,.39f,.37f},{.55f,.78f,.71f}},
            {{.96f,.78f,.61f},{.77f,.64f,.58f},{.31f,.21f,.24f},{.73f,.43f,.28f}}
        };
        const int a=int(band),b=std::min(a+1,4);
        const float blend=band-a;
        const float grain=noise(p*.72f),patch=noise(p*.23f);
        const float edge=clear+.29f*(patch-.5f)+.20f*(grain-.5f);
        const float otherRoutes=glm::smoothstep(.90f,2.35f,approved);
        const float fromLane=glm::smoothstep(-.95f,.78f,lane)*otherRoutes;
        const float bankFromLane=glm::smoothstep(-.18f,1.62f,lane)*otherRoutes;
        const float onApproach=glm::smoothstep(-.45f,1.15f,branch-approach);
        const float onLink=1.f-glm::smoothstep(.10f,1.16f,link-clear);
        const float onExit=1.f-glm::smoothstep(.10f,1.30f,exit-clear);
        const float core=1.f-glm::smoothstep(-.72f,.48f,edge);
        const float shoulder=(1.f-core)*(1.f-glm::smoothstep(.63f,2.22f,edge));
        const float rim=(1.f-core)*(1.f-glm::smoothstep(.32f,1.04f,std::abs(edge-.53f)));

        const P bank=glm::mix(finish[a].bank,finish[b].bank,blend)*(.82f+.27f*patch);
        const P lip=glm::mix(finish[a].lip,finish[b].lip,blend);
        P worn=glm::mix(finish[a].tread,finish[b].tread,blend);
        worn=glm::mix(worn,glm::mix(finish[a].link,finish[b].link,blend),onLink*.82f);
        worn*=.89f+.13f*grain+.10f*patch+.07f*onExit;
        color=glm::mix(color,bank,shoulder*bankFromLane*glm::mix(.91f,.65f,onApproach));
        color=glm::mix(color,lip,rim*bankFromLane*(.15f+.31f*grain));
        color=glm::mix(color,worn,core*fromLane*glm::mix(1.f,.76f,onApproach));
        float texture=core*fromLane*glm::mix(.66f,.44f,onApproach);
        if(plough){
            // Shade a raised-looking lip into the existing terrain at the A merge.
            const V axis=glm::normalize(plough->b-plough->a);
            const V offset=p-plough->a;
            const float along=glm::dot(offset,axis);
            const float across=std::abs(glm::dot(offset,perpendicular(axis)))+.18f*(grain-.5f);
            const float apron=glm::smoothstep(-.65f,.8f,along)*(1.f-glm::smoothstep(4.25f,6.15f,along));
            const float edge=across-plough->width-.48f*(1.f-glm::smoothstep(.1f,4.25f,along));
            const float border=1.f-glm::smoothstep(.62f,1.16f,edge);
            const float top=1.f-glm::smoothstep(-.60f,-.15f,edge);
            const float rim=glm::smoothstep(-1.26f,-.72f,edge)*top;
            const P earth=P(.25f,.15f,.077f)*(.88f+.20f*grain);
            const P ochre=P(.94f,.57f,.26f)*(.90f+.16f*grain);
            color=glm::mix(color,earth,apron*border*.96f*otherRoutes);
            color=glm::mix(color,glm::mix(ochre,P(1.f,.75f,.42f),rim*.85f),apron*top*otherRoutes);
            texture=std::max(texture,.80f*apron*top*otherRoutes);
        }
        return texture;
    }

    struct PathWear {
        float lane=0.f, ground=0.f, branch=0.f;
    };

    void paths(const Match& m,Tile& tile,V origin,const RouteTexture& routeTexture){
        constexpr int grid=tileSize+1;
        static const float laneStrength[]={.90f,.64f,.90f,.93f,.60f};
        static const float campStrength[]={.32f,.39f,.43f,.36f,.31f};
        static const V campRadii[]={{8.7f,5.4f},{7.4f,7.1f},{10.2f,5.9f},{8.2f,7.5f},{9.3f,6.2f}};
        static const P wearTint[]={{.88f,.93f,1.f},{.99f,.91f,.77f},{1.f,.94f,.82f},
                                  {.87f,.97f,.93f},{.93f,.85f,.78f}};
        struct CampPaint { V center, forward; int region; float bias, sweep; };
        std::vector<CampPaint> camps;
        for(size_t i=0;i<m.trails.size();++i){
            const auto& t=m.trails[i];
            const V outside=glm::abs(t.center-origin-V(tileSize*.5f));
            if(outside.x>tileSize*.5f+19.f||outside.y>tileSize*.5f+19.f)continue;
            const auto& composition=campCompositions[i];
            camps.push_back({t.center,glm::normalize(t.b-t.a),campRegions[i],
                             composition.turn<0?-1.f:1.f,(composition.station-50)*.12f});
        }

        // Sample in world space on the terrain lattice. Clipped vertices receive
        // the same interpolated wear from either side of a tile or shoreline.
        std::array<PathWear,grid*grid> samples{};
        for(int y=0;y<grid;++y)for(int x=0;x<grid;++x){
            const V p=origin+V(x,y);
            const float broad=std::sin(p.x*.19f+p.y*.11f);
            const float erosion=std::sin(p.x*.81f-p.y*.54f)*std::cos(p.x*.28f+p.y*.67f);
            const V scuff=p+V(.29f*broad+.16f*erosion,.27f*erosion-.19f*broad);
            float cut=0.f,flank=0.f,camp=0.f,interrupt=0.f,branchClear=4.f;
            const auto nearby=treads.find(key(p,cellSize));
            if(nearby!=treads.end())for(const auto& segment:nearby->second){
                if(segment.kind==Tread::Flank||segment.kind==Tread::Exit){
                    branchClear=std::min(branchClear,segmentDistance(p,segment.a,segment.b)-segment.width);
                    continue;
                }
                const float distance=segmentDistance(scuff,segment.a,segment.b);
                if(segment.kind==Tread::Lane){
                    const float edge=.30f*broad+.24f*erosion;
                    cut=std::max(cut,1.f-glm::smoothstep(1.12f+edge,3.05f+edge,distance));
                }else if(segment.kind==Tread::Trail){
                    const float edge=.27f*broad+.32f*erosion;
                    flank=std::max(flank,1.f-glm::smoothstep(.76f+edge*.35f,2.48f+edge,distance));
                }
            }
            for(const auto& c:camps){
                const V offset=p-c.center;
                if(glm::dot(offset,offset)>19.f*19.f)continue;
                const float along=glm::dot(offset,c.forward);
                const float across=glm::dot(offset,perpendicular(c.forward));
                const float junction=std::max(std::abs(along),std::abs(across)*1.47f);
                interrupt=std::max(interrupt,1.f-glm::smoothstep(11.8f,17.4f,junction));

                const V radius=campRadii[c.region]+V(.6f*erosion,.8f*broad);
                const float offsetAcross=c.bias*(1.12f-.11f*along+.024f*along*along);
                const V patch=V(along-c.sweep,across-offsetAcross)/radius;
                const float edge=glm::dot(patch,patch)+.19f*erosion+.12f*broad;
                const float wear=1.f-glm::smoothstep(.13f,1.34f,edge);
                camp=std::max(camp,wear*campStrength[c.region]*(.89f+.11f*broad));
            }
            const float capital=std::min(glm::distance(p,m.base[0]),glm::distance(p,m.base[1]));
            const float approach=glm::smoothstep(23.f,45.f,capital);
            const float wornFlank=flank*(1.f-.32f*interrupt)*(.60f+.045f*broad+.033f*erosion);
            const float branch=branchWear(branchClear,.11f*broad+.09f*erosion);
            samples[y*grid+x]={cut*approach*(.92f+.054f*broad+.026f*erosion),
                               std::max(camp,wornFlank)*approach,
                               branch*approach*(1.f-cut)*(1.f-camp)};
        }

        // The wear lives on the existing land triangles. Using their soil UV,
        // heights and shading keeps the verge continuous with the hillside.
        // Biome seams already use the second texture slot, so tint alone there.
        // Cache the wear variants apart from the scene's regular layer IDs.
        constexpr int wornSoil=-5;
        for(int id=0;id<25;++id){
            auto found=tile.surfaces.find(id);
            if(found==tile.surfaces.end()||found->second.faces.empty())continue;
            const int region=id/5;
            const bool seam=region!=id%5;
            auto& surface=found->second;
            bool worn=false;
            for(auto& v:surface.vertices){
                // Unworn land carries a biome number, not a path blend factor.
                if(!seam)v.uv2.x=0.f;
                const V local=glm::clamp(point(v)-origin,V(0.f),V(float(tileSize)));
                const int x=std::min(tileSize-1,int(local.x)),y=std::min(tileSize-1,int(local.y));
                const float fx=local.x-x,fy=local.y-y;
                const bool lower=fx+fy<=1.f;
                const int cornerIndex=lower?y*grid+x:(y+1)*grid+x+1;
                const int eastIndex=y*grid+x+1,northIndex=(y+1)*grid+x;
                const auto& corner=samples[cornerIndex];
                const auto& east=samples[eastIndex];
                const auto& north=samples[northIndex];
                const float eastWeight=lower?fx:1.f-fy;
                const float northWeight=lower?fy:1.f-fx;
                const float cornerWeight=std::max(0.f,1.f-eastWeight-northWeight);
                const float lane=corner.lane*cornerWeight+east.lane*eastWeight+north.lane*northWeight;
                const float ground=corner.ground*cornerWeight+east.ground*eastWeight+north.ground*northWeight;
                const float weight=std::max(lane*laneStrength[region],ground*(region==1||region==4?.71f:1.f));
                const float branch=corner.branch*cornerWeight+east.branch*eastWeight+north.branch*northWeight;
                // Let the existing road texture break up snow and swamp soil on the bypass,
                // at a lower blend than the main lane. Biome seams keep their existing tint.
                const float branchWeight=branch*(region==0?.34f:region==3?.28f:0.f);
                const float finish=routeTexture[cornerIndex]*cornerWeight+routeTexture[eastIndex]*eastWeight
                                  +routeTexture[northIndex]*northWeight;
                const float textureWeight=seam?weight:std::max({weight,branchWeight,finish});
                if(textureWeight<=0.f)continue;
                worn=true;
                if(!seam)v.uv2.x=textureWeight;
                if(weight<=0.f)continue;
                const P tint=region==4?P(1.f,.66f,.41f):region==1?P(.94f,.91f,.63f):wearTint[region];
                const P tone=glm::mix(P(1.f),tint,std::max(lane,ground))*(1.f+(.32f+(seam?.31f:0.f))*weight);
                for(int channel=0;channel<3;++channel)
                    v.col[channel]=uint8_t(std::min(255.f,std::round(v.col[channel]*tone[channel])));
            }
            if(seam||!worn)continue;
            const int layer=wornSoil+region;
            if(materials.find(layer)==materials.end()){
                Material blend=material(id);
                blend.blend_tex=material(LanePaint+((region==1||region==4)?2:region)).tex;
                blend.blend_strength=1.f;
                blend.blend_tile_ratio=1.73f;
                materials.emplace(layer,blend);
            }
            auto entry=tile.surfaces.extract(found);
            entry.key()=layer;
            tile.surfaces.insert(std::move(entry));
        }
    }
