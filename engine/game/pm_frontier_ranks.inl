    // Keep neighboring pieces close enough to read as one silhouette, with room for their bases.
    void rankPiece(const Match& m,const char* name,V p,V forward,float scale,int region,float spacing){
        dress(m,name,p,forward,scale,region,spacing);
    }

    void towerBanks(const Match& m,V tower,V forward,V side,V back,int region,V laneCenter){
        if(std::min(glm::distance(tower,m.base[0]),glm::distance(tower,m.base[1]))<160.f)return;
        const char* stone=Districts::strata(region);
        const char* crown=Districts::mainProp(region);
        const char* low=Districts::herbs(region);
        const char* gate=region==2||region==3?"parapet":stone;
        const auto site=uint32_t(m.seed)*977u+uint32_t(std::floor(tower.x))*131071u
                        +uint32_t(std::floor(tower.y))*65537u;
        const float sweep=2.8f*(rankNoise(site)-.5f);
        const float height=rankNoise(site+1u)<.5f?1.f:-1.f;
        auto put=[&](const char* name,float along,float across,float scale,float turn){
            const float wing=across>0.f?1.f:-1.f;
            const bool tall=name==crown;
            const auto found=kit.find(name);
            if(found==kit.end()||!found->second->mesh.bounds.valid)return;
            const auto& bounds=found->second->mesh.bounds;
            const V reach=glm::max(glm::abs(V(bounds.low.x,bounds.low.z)),
                                  glm::abs(V(bounds.high.x,bounds.high.z)));
            scale*=tall?1.f+.15f*height*wing:1.f;
            V p=laneCenter+back*(along+sweep*wing)+side*across;
            // On the perimeter bend the wing back onto the available shoulder.
            if(std::abs(across)>8.f&&Frontier::margin(m,p)<2.8f)
                p-=side*(across-7.8f*wing);
            // Keep the full footprints beyond the 11 m firing disc.
            const float gateRadius=11.1f+glm::length(reach)*scale;
            const V delta=p-tower;
            const float lateral=glm::dot(delta,side),rear=glm::dot(delta,back);
            const float setback=std::sqrt(std::max(0.f,gateRadius*gateRadius-lateral*lateral));
            p+=back*(std::max(0.f,setback-std::abs(rear))*(rear<0.f?-1.f:1.f));
            const V aim=glm::normalize(back*std::cos(turn)+side*std::sin(turn));
            rankPiece(m,name,p,aim,scale,region,1.55f);
        };
        put(gate,-7.3f,7.0f,1.10f,.44f);
        put(stone,-10.8f,9.3f,.94f,.72f);
        put(crown,-13.5f,11.2f,1.40f,.32f);
        put(crown,-16.3f,8.8f,.96f,-.23f);
        put(low,-10.4f,5.2f,1.20f,.45f);
        put(stone,8.3f,9.0f,1.17f,-.42f);
        put(crown,13.8f,9.3f,1.25f,.85f);
        put(low,12.1f,5.9f,1.16f,-.39f);

        put(gate,-6.2f,-6.5f,1.07f,-.44f);
        put(stone,-9.5f,-8.4f,.89f,-.74f);
        put(crown,-11.3f,-11.4f,1.36f,-.65f);
        put(low,-10.3f,-5.8f,1.28f,.40f);
        put(gate,5.4f,-6.1f,.88f,.59f);
        put(stone,8.5f,-7.7f,1.08f,.32f);
        put(crown,9.2f,-11.0f,1.40f,.91f);
        put(crown,14.3f,-9.3f,1.09f,.41f);
        put(low,12.4f,-6.2f,1.16f,.52f);

        // Keep the existing relief and its path-side grade exactly as authored.
        const V acrossTower=side*10.2f,opposite=side*7.6f;
        for(V shoulder:{laneCenter+acrossTower,laneCenter-opposite}){
            bed(shoulder+back*16.f,forward,6.2f,4.4f,.47f);
            bed(shoulder-back*16.f,forward,5.5f,3.7f,.38f);
        }
    }

    static float rankNoise(uint32_t value){
        value^=value>>16;
        value*=0x7feb352du;
        value^=value>>15;
        value*=0x846ca68bu;
        value^=value>>16;
        return float(value>>8)*(1.f/16777216.f);
    }

    void plantRanks(const Match& m){
        // Each profile has a low toe, a broken middle slope and an uneven crest.
        // Width and orientation vary together so neighboring clumps form larger landforms.
        static constexpr Accent ridge[5][9]={
            {{"fir",-.9f,1.8f,1.61f,.0f},{"escarpment",3.1f,3.7f,1.05f,.25f},
             {"fir",-4.3f,.8f,1.25f,-.42f},{"fir",4.4f,1.6f,1.05f,.4f},
             {"fir",1.4f,5.1f,1.31f,-.3f},{"slate",2.0f,-1.1f,1.18f,.38f},
             {"slate",-3.0f,-2.6f,.91f,-.35f},{"frost",-6.f,-1.8f,1.2f,.2f},
             {"frost",5.8f,-.6f,1.22f,.52f}},
            {{"oak",-.8f,2.7f,1.48f,.3f},{"oak",-4.6f,1.1f,1.23f,-.6f},
             {"oak",4.6f,3.4f,1.39f,.82f},{"oak",2.0f,6.3f,1.20f,-.25f},
             {"arch",1.2f,.1f,1.0f,-.34f},{"moss",-2.3f,-1.2f,1.26f,.45f},
             {"moss",5.2f,-.2f,1.10f,-.29f},{"fern",-6.4f,-1.4f,1.26f,.39f},
             {"fern",2.1f,-2.8f,1.42f,-.62f}},
            {{"orchard",-5.8f,2.1f,1.27f,.37f},{"orchard",5.8f,2.9f,1.40f,-.6f},
             {"wheat",-3.6f,4.7f,1.24f,.28f},{"wheat",-.1f,4.2f,1.39f,-.15f},
             {"wheat",3.4f,4.7f,1.26f,.34f},{"wheat",-.4f,1.5f,1.51f,.09f},
             {"wall",-3.1f,-.2f,1.08f,-.36f},{"wall",1.2f,-1.1f,1.13f,.22f},
             {"roses",4.1f,-.9f,1.41f,.50f}},
            {{"ruin",.4f,2.7f,1.62f,.66f},{"seaGate",-3.4f,1.8f,1.11f,-.28f},
             {"ruin",4.1f,4.7f,1.31f,-.33f},{"ruin",-5.9f,4.2f,.89f,.26f},
             {"reef",3.5f,1.1f,1.30f,.51f},{"reef",5.8f,1.8f,1.08f,.62f},
             {"reef",-2.4f,-1.1f,1.03f,-.54f},{"lotus",.9f,-1.2f,1.37f,.43f},
             {"lotus",-5.4f,-.6f,1.25f,-.39f}},
            {{"vent",.9f,3.7f,1.58f,.43f},{"vent",-2.9f,3.2f,1.14f,-.5f},
             {"crag",-5.9f,1.6f,1.30f,.53f},{"crag",-2.5f,.2f,1.34f,-.42f},
             {"crag",4.4f,4.7f,1.41f,.37f},{"crag",4.4f,.9f,1.28f,.24f},
             {"cinders",1.5f,-1.3f,1.48f,-.31f},{"cinders",-5.2f,-1.4f,1.29f,.51f},
             {"brazer",6.2f,-.2f,.96f,-.28f}}
        };
        for(int k=0;k<int(m.lanes.size());++k){
            const auto& l=m.lanes[k];
            const int r=k/7;
            for(int sign:{-1,1}){
                const int adjacent=k+sign;
                const bool outside=adjacent<0||adjacent>=int(m.lanes.size());
                const uint32_t stream=uint32_t(m.seed)*977u+uint32_t(k)*131071u+uint32_t(sign>0)*65537u;
                float distance=154.f+36.f*rankNoise(stream);
                for(uint32_t segment=0;distance<l.length-154.f;++segment){
                    const uint32_t id=stream+segment*16777619u;
                    const int i=int(std::lower_bound(l.dist.begin(),l.dist.end(),distance)-l.dist.begin());
                    const V p=l.at(distance),forward=direction(l,i),normal=perpendicular(forward);
                    // Lanes are ordered from north to south. The outside verge is opposite
                    // the sole neighbor, which also fixes its orientation through bends.
                    const V toward=m.lanes[outside?k-sign:adjacent].path[i]-l.path[i];
                    const float lateral=glm::dot(toward,normal);
                    const V bank=normal*((lateral<0.f)!=outside?-1.f:1.f);
                    const float halfGap=.5f*std::abs(lateral);
                    const float stride=29.f+18.f*rankNoise(id+1u);
                    const float mirror=rankNoise(id+2u)<.5f?-1.f:1.f;
                    const float turn=(rankNoise(id+3u)-.5f)*1.42f;
                    const float stretch=.83f+.60f*rankNoise(id+4u);
                    const float size=.85f+.35f*rankNoise(id+5u);
                    const bool narrow=outside||halfGap<16.f;
                    const float edgeDepth=(outside?5.8f:6.6f)+2.f*rankNoise(id+6u);
                    const float deepDepth=glm::mix(11.f,std::max(11.f,halfGap-4.f),.51f+.49f*rankNoise(id+7u));

                    auto place=[&](const Accent& a,V center,V axis,V uphill,float depth,float width,float gain,int slot){
                        const float wobble=rankNoise(id+uint32_t(19+slot))-.5f;
                        const V at=center+axis*(mirror*a.along*stretch+wobble)
                                         +uphill*(a.across*width+wobble*.8f);
                        const float offset=glm::dot(at-p,bank);
                        if(offset<4.8f||offset>depth)return;
                        // Give encounter silhouettes and exit signals a quiet verge.
                        float branchClear=4.f;
                        clearance(at,&branchClear);
                        if(branchClear<3.6f)return;
                        const auto found=clearings.find(key(at,tileSize));
                        if(found!=clearings.end()&&std::any_of(found->second.begin(),found->second.end(),
                            [&](const Clearing& q){
                                const V delta=at-q.center;
                                return glm::dot(delta,delta)<q.radius*q.radius;
                            }))return;
                        const float yaw=a.turn*mirror+wobble*.6f;
                        const V aim=glm::normalize(axis*std::cos(yaw)+uphill*std::sin(yaw));
                        rankPiece(m,a.name,at,aim,a.scale*size*gain*(1.f+wobble*.24f),r,1.8f);
                    };

                    const V axis=forward*std::cos(turn)+bank*std::sin(turn);
                    const V uphill=bank*std::cos(turn)-forward*std::sin(turn);
                    // Leave openings along the lane and bring the grove forward at the next bend.
                    const float edgeLimit=outside?9.2f:std::max(7.f,halfGap-1.f);
                    const V brow=p+bank*edgeDepth;
                    if(narrow){
                        for(int j:{0,2,5,7,8})place(ridge[r][j],brow,forward,bank,edgeLimit,.38f,.93f,j);
                    }else{
                        for(int j:{0,3,6,8})place(ridge[r][j],brow,axis,uphill,edgeLimit,.56f,.88f,j);

                        // Alternate shoulder crests with broad interior clusters on the same side.
                        const float shift=(rankNoise(id+8u)-.5f)*stride*.69f;
                        const V crest=p+forward*shift+bank*deepDepth;
                        const float reach=std::min(halfGap+1.3f,deepDepth+12.f);
                        const float width=.82f+.43f*rankNoise(id+9u);
                        for(int j=0;j<9;++j){
                            // Reserve the largest landmark pieces for occasional groves.
                            if(j==1&&(r==0||r==3)&&rankNoise(id+10u)>.36f){
                                const Accent replacement{Districts::strata(r),ridge[r][j].along,
                                                         ridge[r][j].across,1.18f,ridge[r][j].turn};
                                place(replacement,crest,axis,uphill,reach,width,1.f,9+j);
                            }else if(j==4&&r==1&&rankNoise(id+10u)>.36f){
                                const Accent replacement{"moss",1.2f,.1f,1.13f,-.34f};
                                place(replacement,crest,axis,uphill,reach,width,1.f,9+j);
                            }else place(ridge[r][j],crest,axis,uphill,reach,width,1.f,9+j);
                        }
                    }
                    distance+=stride;
                }
            }
        }
    }
