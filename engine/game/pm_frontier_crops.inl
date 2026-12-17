    void dressCrops(const Match& m){
        // Review district 3 is zero-based region 2 in Frontier.
        constexpr int farm=2;
        using Route=Frontier::Route;
        auto branch=[&](int lane,int trail,int number)->const Route*{
            for(const auto& route:routes){
                if(route.region!=farm||route.exit||route.path.size()<2)continue;
                if(route.trail==trail&&(trail>=0||route.lane==lane)&&route.branch==number)
                    return &route;
            }
            return nullptr;
        };
        auto signedExit=[&](int trail,int lane,int offset)->const Route*{
            if(trail>=int(m.trails.size())||lane>=int(m.lanes.size()))return nullptr;
            const auto& road=m.lanes[lane];
            const auto& camp=m.trails[trail];
            const V mouth=lane==camp.lane?camp.a:camp.b;
            const int mouthStation=Frontier::Detail::trailStation(road,mouth);
            const V landing=road.at(road.dist[mouthStation]+offset);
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
        auto place=[&](const Route& route,bool reverse,float at,float bank,const char* prop,
                       float scale,float turn,float setback){
            const float length=encounterPathLength(route);
            for(float size:{scale,scale*.80f,scale*.64f}){
                for(float slide:{0.f,.70f,-.70f,1.40f,-1.40f,2.15f,-2.15f}){
                    const float distance=at+slide;
                    if(distance<.6f||distance>length-.6f)continue;
                    const auto frame=alongPath(route,distance,reverse);
                    const V normal=bank*perpendicular(frame.forward);
                    const V aim=frame.forward*std::cos(turn)+normal*std::sin(turn);
                    for(float shift:{0.f,.42f,-.38f,.86f,-.72f,1.35f}){
                        const V p=frame.p+normal*(setback+shift);
                        float branchClear=4.f;
                        clearance(p,&branchClear);
                        // Leave the outer rank-planting band alone.
                        if(branchClear>1.77f||closestLane(m,p,station(m,p.x+p.y))/7!=farm)continue;
                        if(dress(m,prop,p,aim,size,farm,1.f,true))return true;
                    }
                }
            }
            return false;
        };
        auto row=[&](const Route& route,bool reverse,float at,float end,float step,
                     float bank,const char* prop,float scale,float setback){
            for(float s=at;s<=end;s+=step)
                place(route,reverse,s,bank,prop,scale,0.f,setback);
        };

        // L15 Mill Slip. Cant the wheel toward traffic at the steep +13 rejoin.
        if(const auto* route=branch(14,-1,0)){
            const float outer=bankToward(*route,5.f,true,route->forward);
            if(!place(*route,true,5.f,outer,"wheel",1.24f,.52f,2.95f)&&
               !place(*route,true,5.f,-outer,"wheel",1.12f,.52f,2.95f))
                place(*route,true,7.f,outer,"finial",1.46f,0.f,2.8f);
            place(*route,true,9.f,outer,"wall",.70f,0.f,2.8f);
        }

        // L19 Finial Chicane. Gold picks out the escape past the central screen.
        if(const auto* route=branch(18,-1,0)){
            const float outer=bankToward(*route,25.f,true,route->side);
            row(*route,true,19.f,30.f,3.45f,outer,"wheat",1.02f,3.05f);
            place(*route,true,24.f,-outer,"wheat",.83f,0.f,2.65f);
        }

        // L21 Long Acre. Carry the crop edge around the shallow +19 return.
        if(const auto* route=branch(20,-1,0)){
            const float outer=bankToward(*route,9.f,true,-route->side);
            row(*route,true,4.1f,23.f,3.5f,outer,"wheat",1.09f,3.13f);
            row(*route,true,9.2f,19.f,4.45f,-outer,"wheat",.84f,2.68f);
        }

        // J15W Mill Chase. Pair the gold-capped posts across the B drop.
        if(const auto* route=branch(-1,28,2)){
            for(float bank:{1.f,-1.f}){
                if(!place(*route,true,3.4f,bank,"finial",1.42f,0.f,2.45f))
                    place(*route,true,5.f,bank,"finial",1.05f,0.f,2.65f);
            }
        }

        // J15E Mill Chase. Follow the negative bow through its inward firing apex.
        if(const auto* route=branch(-1,29,1)){
            const float inner=bankToward(*route,24.f,false,route->side);
            row(*route,false,19.5f,29.f,2.3f,inner,"roses",1.04f,2.58f);
            place(*route,false,24.f,-inner,"roses",1.18f,0.f,2.8f);
        }

        // J16E Haywall Exchange. Follow the negative escape into B and
        // continue the field edge on the separate L17 -55 landing.
        if(const auto* route=branch(-1,31,1)){
            const float outer=bankToward(*route,9.f,true,-route->side);
            row(*route,true,4.f,21.f,3.6f,outer,"wheat",1.04f,3.08f);
        }
        if(const auto* route=signedExit(31,16,-55)){
            const V towardFields=m.trails[31].a-m.trails[31].b;
            const float outer=bankToward(*route,7.f,true,towardFields);
            row(*route,true,4.2f,21.f,3.55f,outer,"wheat",1.02f,3.05f);
        }

        // J17E Plough Turn. Keep the low stone edging at the A foot of the ramp.
        if(const auto* route=branch(-1,33,2)){
            for(float bank:{1.f,-1.f})
                place(*route,false,2.8f,bank,"wall",.48f,0.f,2.45f);
        }

        // J20W Valley Seams. The green hedge follows only L21 +28.
        if(const auto* route=signedExit(38,20,28)){
            const V towardFields=m.trails[38].a-m.trails[38].b;
            const float outer=bankToward(*route,8.f,true,towardFields);
            row(*route,true,3.3f,24.f,2.3f,outer,"fern",1.03f,2.55f);
        }

        // J20E Valley Seams. A low limestone border leads out of the chord
        // at its B merge, on the screened side of the junction.
        if(const auto* route=branch(-1,39,2)){
            const float screened=bankToward(*route,6.f,true,-route->side);
            for(float at:{3.7f,6.4f,9.1f}){
                if(!place(*route,true,at,screened,"wall",.62f,0.f,2.65f))
                    place(*route,true,at,-screened,"wall",.51f,0.f,2.55f);
            }
        }
    }
