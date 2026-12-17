    void priority_lava(const Match& m){
        constexpr int ashglassEast=2*(29-1)+1;
        constexpr int cinderWest=2*(31-1);
        constexpr int draftEast=2*(33-1)+1;
        const auto local=[&](int site,int branch)->const Frontier::Route&{
            return routes[Frontier::Detail::individualSites[site].firstPath+branch];
        };

        // Search along and out from the requested verge before reducing the size.
        // Keep each bank independent so an occupied spot cannot turn a pair into
        // two plants on the same side. Dress checks the full mesh footprint.
        const auto plant=[&](const Frontier::Route& route,float at,float bank,
                             const char* name,float size,float yaw,
                             bool fixedSize=false,float setback=0.f){
            const float length=encounterPathLength(route);
            for(float scale:{size,size*.85f,size*.70f}){
                if(fixedSize&&scale<size)break;
                for(float shift:{0.f,-1.25f,1.25f,-2.5f,2.5f,-3.75f,3.75f})
                    for(float offset:{3.55f,3.05f,4.1f,4.7f,5.4f,6.2f}){
                        const float s=std::clamp(at+shift,.5f,length-.5f);
                        const auto frame=alongPath(route,s);
                        const V normal=perpendicular(frame.forward)*bank;
                        const V aim=frame.forward*std::cos(yaw)+normal*std::sin(yaw);
                        if(dress(m,name,frame.p+normal*(offset+setback),aim,scale,route.region,1.5f,true))
                            return true;
                    }
            }
            return false;
        };

        const auto stationAt=[&](const Frontier::Route& route,float x,float y){
            const V target=route.center+route.forward*x+route.side*y;
            float walked=0.f, nearest=0.f;
            float best=std::numeric_limits<float>::max();
            for(size_t i=1;i<route.path.size();++i){
                const V start=route.path[i-1], delta=route.path[i]-start;
                const float span=glm::length(delta);
                if(span<.001f)continue;
                const V axis=delta/span;
                const float step=std::clamp(glm::dot(target-start,axis),0.f,span);
                const float gap=glm::distance(target,start+axis*step);
                if(gap<best){
                    best=gap;
                    nearest=walked+step;
                }
                walked+=span;
            }
            return nearest;
        };

        const auto pair=[&](const Frontier::Route& route,float at,float size){
            int count=0;
            count+=plant(route,at,-1.f,"cinders",size,-.21f);
            count+=plant(route,at+1.15f,1.f,"cinders",size,.31f);
            return count;
        };
        const auto exitPair=[&](int trail,int offset,float size){
            const auto& exits=Frontier::Detail::individualExits;
            const size_t firstExit=routes.size()-std::size(exits);
            for(size_t i=0;i<std::size(exits);++i){
                if(exits[i].trail!=trail||exits[i].offset!=offset)continue;
                const auto& route=routes[firstExit+i];
                // The survey camera uses the arclength midpoint. Stagger the
                // two banks around that point, away from the merged road tread.
                return pair(route,encounterPathLength(route)*.5f-.55f,size);
            }
            return 0;
        };

        const auto& dogleg=local(33-1,0);
        const float landing=encounterPathLength(dogleg);
        int doglegCount=pair(dogleg,landing-3.6f,1.62f);
        doglegCount+=pair(dogleg,landing-7.2f,1.29f);

        // Match the outer kiln silhouettes and keep the taller braziers on the
        // inner bank, where they mark the clear space between the fork and road.
        const auto frameHook=[&](const Frontier::Route& route,float outer,
                                 float firstBend,float lastBend,float firstPost,float lastPost){
            int count=plant(route,firstBend,outer,"kiln",1.60f,.18f,true,1.6f);
            count+=plant(route,lastBend,outer,"kiln",1.60f,-.18f,true,1.6f);
            count+=plant(route,firstPost,-outer,"brazer",1.60f,-.16f);
            count+=plant(route,lastPost,-outer,"brazer",1.60f,.16f);
            return count;
        };

        const auto& hook=local(35+ashglassEast,0);
        const float oppositeBend=stationAt(hook,-7.2f,7.5f);
        const float farBend=stationAt(hook,11.f,11.f);
        int hookCount=frameHook(hook,1.f,oppositeBend,farBend,oppositeBend+1.f,farBend-1.f);
        hookCount+=pair(hook,oppositeBend+2.f,1.24f);
        const int hookExit=exitPair(ashglassEast,27,1.34f);

        const auto& approach=local(35+cinderWest,1);
        const float reveal=stationAt(approach,-10.f,-4.7f);
        // Start on the outer shoulder of junction A and lead into the reveal.
        int vergeCount=plant(approach,.75f,-1.f,"brazer",1.18f,-.12f);
        vergeCount+=plant(approach,3.f,-1.f,"cinders",1.17f,-.12f);
        vergeCount+=plant(approach,5.4f,-1.f,"brazer",1.23f,.12f);
        vergeCount+=plant(approach,reveal-1.f,-1.f,"cinders",1.30f,.12f);
        vergeCount+=pair(approach,reveal-1.5f,1.51f);
        vergeCount+=pair(approach,reveal+2.f,1.27f);
        const float returnBend=stationAt(approach,9.f,-5.9f);
        vergeCount+=frameHook(approach,-1.f,reveal,returnBend,reveal+3.5f,returnBend-3.f);
        const int vergeExit=exitPair(cinderWest,68,1.46f);

        const auto& elbow=local(35+draftEast,1);
        const float towardB=stationAt(elbow,12.5f,-9.5f);
        int elbowCount=pair(elbow,towardB,1.6f);
        elbowCount+=pair(elbow,towardB+3.6f,1.33f);
        const int elbowExit=exitPair(draftEast,-51,1.46f);

        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_lava L33 placed=%d/4\n",doglegCount);
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_lava J29E placed=%d/8 (exit=%d/2)\n",hookCount+hookExit,hookExit);
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_lava J31W placed=%d/14 (exit=%d/2)\n",vergeCount+vergeExit,vergeExit);
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_lava J33E placed=%d/6 (exit=%d/2)\n",elbowCount+elbowExit,elbowExit);
    }
