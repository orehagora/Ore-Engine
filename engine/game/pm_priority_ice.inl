    void priority_ice(const Match& m){
        using namespace Frontier::Detail;
        const size_t exitCount=std::size(individualExits);
        if(m.n!=120||m.lanes.size()!=35||m.trails.size()!=68||
           routes.size()!=std::size(individualPaths)+exitCount)return;

        struct Piece {
            const char* name;
            float lead, bank, scale, yaw;
            PM::P tint{1.f};
            float heightScale=1.f;
        };
        const auto place=[&](const Frontier::Route& route,float length,float anchor,
                             float hand,const Piece& piece){
            const float side=(piece.bank<0.f?-1.f:1.f)*hand;
            // Keep the largest silhouette that fits. Search out along this bank
            // and around the bend before trying a smaller footprint.
            for(float size:{1.f,.88f,.76f}){
                for(float lead:{0.f,-1.1f,1.1f,-2.4f,2.4f,-4.2f,4.2f,-6.f,6.f}){
                    const float at=anchor+piece.lead+lead;
                    if(at<0.f||at>length)continue;
                    const auto frame=alongPath(route,at);
                    const V chord=alongPath(route,std::min(length,at+1.f)).p-
                                  alongPath(route,std::max(0.f,at-1.f)).p;
                    const V axis=glm::dot(chord,chord)>.001f?glm::normalize(chord):frame.forward;
                    const V bank=perpendicular(axis)*side;
                    const V forward=axis*std::cos(piece.yaw)+bank*std::sin(piece.yaw);
                    for(float depth:{0.f,.65f,-.45f,1.35f,2.35f,3.55f,5.f}){
                        const V p=frame.p+bank*(std::abs(piece.bank)+depth);
                        if(route.exit&&glm::distance(p,route.center)>11.f)continue;
                        if(dress(m,piece.name,p,forward,piece.scale*size,route.region,1.15f,true,
                                 piece.tint,piece.heightScale))
                            return true;
                    }
                }
            }
            return false;
        };

        const auto group=[&](const char* site,const Frontier::Route& route,float length,
                             float anchor,float hand,const auto& pieces){
            int negative=0,positive=0;
            for(const auto& piece:pieces){
                if(place(route,length,anchor,hand,piece))
                    ++(piece.bank<0.f?negative:positive);
            }
            if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_ice %s placed=%d/%zu banks=%d,%d\n",
                         site,negative+positive,std::size(pieces),negative,positive);
        };

        constexpr auto westTrail=[](int gap){return 2*(gap-1);};
        constexpr auto eastTrail=[](int gap){return 2*(gap-1)+1;};
        const auto turn=[&](const char* name,int index,int branch,float along,float across,
                            const auto& pieces){
            const auto& site=routes[individualSites[index].firstPath];
            const auto& route=routes[individualSites[index].firstPath+branch];
            const float hand=glm::dot(perpendicular(site.forward),site.side)<0.f?-1.f:1.f;
            const auto approach=encounterApproach(m,site,along);
            const V target=approach.p+perpendicular(approach.forward)*(across*hand);
            float closest=std::numeric_limits<float>::max(),anchor=0.f,length=0.f;
            for(size_t i=1;i<route.path.size();++i){
                const V start=route.path[i-1],delta=route.path[i]-start;
                const float span=glm::length(delta);
                if(span<.001f)continue;
                const V axis=delta/span;
                const float step=std::clamp(glm::dot(target-start,axis),0.f,span);
                const float gap=glm::distance(target,start+axis*step);
                if(gap<closest){
                    closest=gap;
                    anchor=length+step;
                }
                length+=span;
            }
            group(name,route,length,anchor,hand,pieces);
        };

        static constexpr Piece saddle[]={
            {"frost",0.f,3.65f,2.16f,.27f}, {"frost",-.6f,-3.25f,1.47f,-.22f},
            {"frost",-3.2f,4.6f,1.53f,-.36f}, {"frost",3.2f,3.4f,1.66f,.54f},
            {"frost",3.4f,-4.25f,1.22f,.46f},
        };
        // Catch the light on the outside of the B hook, fading into the verge.
        static constexpr Piece elbow[]={
            {"fern",0.f,3.7f,2.25f,.45f,PM::P(3.6f,4.7f,5.4f)}, {"fern",.5f,-3.2f,1.61f,-.35f},
            {"fern",-3.2f,4.15f,1.83f,-.5f,PM::P(2.8f,3.8f,4.6f)},
            {"fern",3.35f,3.25f,1.91f,.31f,PM::P(3.3f,4.4f,5.1f)},
            {"fern",-2.1f,-4.15f,1.51f,.24f}, {"fern",-.3f,6.55f,1.55f,-.18f,PM::P(2.5f,3.5f,4.3f)},
        };
        static constexpr Piece shelf[]={
            {"seaGate",2.8f,-3.8f,2.18f,-.15f,PM::P(1.f),.72f},
            {"reef",-4.4f,3.6f,1.02f,.19f}, {"reef",4.6f,3.6f,.94f,-.12f},
            {"lotus",-2.6f,-3.3f,1.5f,.31f}, {"lotus",2.8f,-3.15f,1.33f,-.41f},
        };
        static constexpr Piece ramp[]={
            {"reef",1.15f,3.12f,.96f,.08f}, {"reef",1.5f,-3.12f,.93f,-.08f},
            {"reef",4.0f,3.15f,.88f,-.14f}, {"reef",4.35f,-3.25f,.85f,.14f},
            {"reef",6.55f,3.45f,.80f,.17f}, {"reef",6.9f,-3.35f,.78f,-.17f},
        };
        turn("L07",6,0,8.f,13.f,saddle);
        turn("J09E",35+eastTrail(9),0,11.f,12.f,elbow);
        turn("L26",25,0,8.f,10.f,shelf);
        turn("J22E",35+eastTrail(22),2,-11.f,0.f,ramp);

        const auto exitGroup=[&](const char* name,int trail,int offset,const auto& pieces){
            for(size_t i=0;i<exitCount;++i){
                if(individualExits[i].trail!=trail||individualExits[i].offset!=offset)continue;
                const auto& route=routes[routes.size()-exitCount+i];
                const float length=encounterPathLength(route);
                // The exit review camera is at the route's arc midpoint.
                // Place the first pair there, then echo it toward the landing.
                group(name,route,length,length*.5f,1.f,pieces);
                return;
            }
        };
        static constexpr Piece snowExit[]={
            {"frost",-.6f,3.25f,1.80f,.28f}, {"frost",.25f,-3.25f,1.85f,-.25f},
            {"frost",4.35f,3.15f,1.53f,-.46f}, {"frost",4.7f,-3.1f,1.50f,.44f},
            {"frost",-4.5f,-3.75f,1.35f,-.48f},
        };
        static constexpr Piece reefExit[]={
            {"lotus",-.5f,3.0f,2.0f,.24f}, {"lotus",.5f,-3.0f,2.0f,-.26f},
            {"lotus",4.15f,3.0f,1.72f,-.31f}, {"lotus",4.8f,-3.15f,1.68f,.37f},
            {"reef",-4.25f,3.55f,.85f,.2f}, {"reef",-3.95f,-3.55f,.85f,-.22f},
        };
        exitGroup("J02E",eastTrail(2),-46,snowExit);
        exitGroup("J22W",westTrail(22),-63,reefExit);
    }
