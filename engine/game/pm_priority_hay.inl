    void priority_hay(const Match& m){
        using Route=Frontier::Route;
        constexpr int farm=2;

        auto branch=[&](int lane,int trail,int number)->const Route*{
            for(const auto& route:routes){
                if(route.region==farm&&!route.exit&&route.trail==trail&&
                   (trail>=0||route.lane==lane)&&route.branch==number&&route.path.size()>=2)
                    return &route;
            }
            return nullptr;
        };
        auto signedExit=[&](int trail,int lane,int offset)->const Route*{
            const auto& camp=m.trails[trail];
            const auto& road=m.lanes[lane];
            const int mouth=Frontier::Detail::trailStation(road,lane==camp.lane?camp.a:camp.b);
            const V landing=road.at(road.dist[mouth]+offset);
            for(const auto& route:routes){
                if(route.region==farm&&route.exit&&route.trail==trail&&route.lane==lane&&
                   route.path.size()>=2&&glm::distance(route.path.back(),landing)<.01f)
                    return &route;
            }
            return nullptr;
        };
        auto bankToward=[&](const Route& route,float at,bool reverse,V direction){
            const auto frame=alongPath(route,at,reverse);
            return glm::dot(perpendicular(frame.forward),direction)<0.f?-1.f:1.f;
        };
        auto place=[&](const Route& route,bool reverse,float at,float bank,
                       const char* prop,float size,bool otherBank=false,float turn=0.f){
            const float length=encounterPathLength(route);
            for(float side:{bank,-bank}){
                if(side!=bank&&!otherBank)break;
                for(float scale:{size,size*.83f,size*.68f}){
                    for(float slide:{0.f,1.f,-1.f,2.f,-2.f,3.4f,-3.4f,4.8f,-4.8f}){
                        const float distance=at+slide;
                        if(distance<.7f||distance>length-.7f)continue;
                        const auto frame=alongPath(route,distance,reverse);
                        const V normal=perpendicular(frame.forward)*side;
                        const V aim=frame.forward*std::cos(turn)+normal*std::sin(turn);
                        for(float offset:{2.65f,3.05f,2.3f,3.55f,4.15f,4.85f,5.5f}){
                            if(dress(m,prop,frame.p+normal*offset,aim,scale,farm,1.1f,true))
                                return true;
                        }
                    }
                }
            }
            return false;
        };
        auto exitShrubs=[&](const Route* route){
            if(!route)return 0;
            // The exit capture looks at the path's arc-length midpoint.
            const float middle=encounterPathLength(*route)*.5f;
            int placed=0;
            for(float bank:{1.f,-1.f})
                placed+=place(*route,false,middle,bank,"roses",1.24f);
            for(float along:{-4.2f,4.2f})for(float bank:{1.f,-1.f})
                placed+=place(*route,false,middle+along,bank,"roses",1.08f,true);
            return placed;
        };

        int millSlip=0;
        if(const auto* route=branch(14,-1,0)){
            const float outer=bankToward(*route,2.2f,true,route->forward);
            // Start at the +13 road lip and keep the post on the outside of the descent.
            const auto& road=m.lanes[route->lane];
            const float rejoin=road.dist[road.path.size()/2]+13.f;
            const V along=glm::normalize(road.at(rejoin+.5f)-road.at(rejoin-.5f));
            const V bank=perpendicular(along)*(glm::dot(route->side,perpendicular(along))<0.f?-1.f:1.f);
            for(int step=0;step<=14&&!millSlip;++step){
                for(int setback=0;setback<=step&&!millSlip;++setback){
                    const float ahead=.25f*(step-setback);
                    const V foot=road.at(rejoin+ahead)+bank*(2.4f+.25f*setback);
                    for(float size:{1.70f,1.55f,1.40f}){
                        if(dress(m,"finial",foot,along,size,farm,1.1f,true)){
                            ++millSlip;
                            break;
                        }
                    }
                }
            }
            if(!millSlip)millSlip+=place(*route,true,2.2f,outer,"finial",1.55f,true);
            millSlip+=place(*route,true,4.6f,outer,"wheel",1.15f,true,.38f);
            millSlip+=place(*route,true,5.2f,-outer,"roses",1.18f,true);
        }
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_hay L15 placed=%d\n",millSlip);

        int longAcre=0;
        if(const auto* route=branch(20,-1,0)){
            const float outer=bankToward(*route,8.f,true,-route->side);
            for(float at:{2.2f,5.7f,9.2f,12.7f,16.2f,19.7f})
                longAcre+=place(*route,true,at,outer,"wheat",1.12f);
            for(float at:{4.f,8.8f,13.6f})
                longAcre+=place(*route,true,at,-outer,"wheat",.89f,true);
        }
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_hay L21 placed=%d\n",longAcre);

        int millChase=0;
        if(const auto* route=branch(-1,28,2)){
            for(float bank:{1.f,-1.f})
                millChase+=place(*route,true,2.6f,bank,"finial",1.4f);
            for(float bank:{1.f,-1.f})
                millChase+=place(*route,true,4.6f,bank,"roses",1.12f,true);
        }
        const int millExit=exitShrubs(signedExit(28,14,29));
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_hay J15W placed=%d (exit +29=%d)\n",millChase+millExit,millExit);

        int haywall=0;
        if(const auto* route=branch(-1,31,1)){
            const float outer=bankToward(*route,8.f,true,-route->side);
            for(float at:{3.f,6.7f,10.4f,14.1f,17.8f})
                haywall+=place(*route,true,at,outer,"wheat",1.08f,true);
        }
        const Route* escape=signedExit(31,16,-55);
        const int hayA=exitShrubs(signedExit(31,15,-29));
        const int hayB=exitShrubs(escape);
        if(escape){
            const V fields=m.trails[31].a-m.trails[31].b;
            const float outer=bankToward(*escape,7.f,true,fields);
            for(float at:{4.f,8.f,12.f,16.f})
                haywall+=place(*escape,true,at,outer,"wheat",1.03f,true);
        }
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_hay J16E placed=%d (exit -29=%d, exit -55=%d)\n",
                     haywall+hayA+hayB,hayA,hayB);

        int ploughTurn=0;
        if(const auto* route=branch(-1,33,2)){
            // Low stone edging traces the apron without touching its tread.
            for(float at:{2.1f,5.2f})for(float bank:{1.f,-1.f})
                ploughTurn+=place(*route,false,at,bank,"wall",.74f);
            for(float bank:{1.f,-1.f})
                ploughTurn+=place(*route,false,3.4f,bank,"roses",1.05f,true);
        }
        const int ploughA=exitShrubs(signedExit(33,16,31));
        const int ploughB=exitShrubs(signedExit(33,17,56));
        if(std::getenv("ORE_CHECK_LIMIT_S"))std::fprintf(stderr,"priority_hay J17E placed=%d (exit +31=%d, exit +56=%d)\n",
                     ploughTurn+ploughA+ploughB,ploughA,ploughB);
    }
