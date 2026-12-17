    void dressFinish(const Match& m){
        if(m.n!=120||m.lanes.size()!=35||m.trails.size()!=68||routes.empty())return;

        // Finish pieces stay inside existing encounter clearings or the reserved
        // tread verge, so they cannot displace the later background ranks.
        const auto reserved=[&](V p){
            float branchClear=4.f;
            clearance(p,&branchClear);
            if(Frontier::margin(m,p)<7.2f)return false;
            if(branchClear<1.78f)return true;
            const auto tile=clearings.find(key(p,tileSize));
            if(tile==clearings.end())return false;
            for(const auto& clearing:tile->second)
                if(glm::distance(p,clearing.center)<clearing.radius-1.85f)return true;
            return false;
        };

        struct Piece {
            const char* name;
            float lead, bank, scale, yaw, alternateLead, alternateDepth;
        };
        const auto place=[&](const Frontier::Route& route,float length,float at,float hand,
                             bool reverse,const Piece& piece){
            const float side=(piece.bank<0.f?-1.f:1.f)*hand;
            for(float scale:{piece.scale,piece.scale*.84f,piece.scale*.68f}){
                // Each alternate follows the same bank around the same turn.
                for(float lead:{0.f,piece.alternateLead,-piece.alternateLead*.6f}){
                    const float s=std::clamp(at+piece.lead+lead,0.f,length);
                    const auto frame=alongPath(route,s,reverse);
                    const V chord=alongPath(route,std::min(length,s+1.4f),reverse).p-
                                  alongPath(route,std::max(0.f,s-1.4f),reverse).p;
                    const V axis=glm::dot(chord,chord)>.001f?glm::normalize(chord):frame.forward;
                    const V normal=perpendicular(axis)*side;
                    const V forward=axis*std::cos(piece.yaw)+normal*std::sin(piece.yaw);
                    for(float depth:{0.f,piece.alternateDepth,-.45f}){
                        const V p=frame.p+normal*(std::abs(piece.bank)+depth);
                        if(reserved(p)&&dress(m,piece.name,p,forward,scale,route.region,1.35f,true))
                            return true;
                    }
                }
            }
            return false;
        };

        constexpr auto west=[](int gap){return 35+2*(gap-1);};
        constexpr auto east=[](int gap){return 36+2*(gap-1);};
        struct Turn {
            int site, branch;
            float along, across;
            Piece pieces[3];
        };
        // Anchors are metres in the reviewed site plans. Project onto the live
        // rounded path to keep each group on its intended elbow or landing.
        static constexpr Turn turns[]={
            {6,0,8.f,13.f, { // L07: snow-capped fan at the second crest.
                {"frost",0.f,4.1f,1.66f,.18f,1.8f,1.4f},
                {"frost",-3.0f,3.5f,1.23f,-.35f,-1.4f,1.0f},
                {"frost",2.6f,4.8f,1.36f,.59f,1.6f,1.2f}}},
            {west(1),1,-3.f,-7.2f, { // J01W: frost follows the negative diagonal toward B.
                {"frost",-3.4f,-3.55f,1.25f,.09f,-1.7f,1.0f},
                {"frost",0.f,-3.7f,1.48f,-.24f,1.6f,1.4f},
                {"frost",3.4f,-4.0f,1.61f,.20f,1.9f,1.2f}}},
            {east(9),0,11.f,12.f, { // J09E: bright fern fan where the high hook drops to B.
                {"fern",0.f,4.15f,1.76f,.60f,1.8f,1.5f},
                {"fern",-2.9f,3.45f,1.35f,-.40f,-1.45f,1.1f},
                {"fern",2.9f,3.55f,1.46f,.34f,1.65f,1.2f}}},
            {25,0,8.f,10.f, { // L26: tall sea-gate lintel on the outside of the +8 return.
                {"seaGate",0.f,5.6f,1.76f,-.48f,-2.1f,1.6f},
                {"reef",-3.25f,3.6f,.76f,-.24f,-1.4f,1.2f},
                {"lotus",2.4f,3.15f,1.02f,.28f,1.4f,1.1f}}},
            {east(22),2,-11.f,0.f, { // J22E: low turquoise edging from the A landing into the ramp.
                {"reef",1.25f,3.7f,.84f,.08f,1.4f,1.15f},
                {"reef",3.9f,3.7f,.83f,-.10f,1.65f,1.15f},
                {"reef",6.6f,3.7f,.79f,.06f,-1.25f,1.1f}}},
            {32,0,12.f,0.f, { // L33: pair of glowing shrubs where the +12 return meets the lane.
                {"cinders",-3.6f,-3.3f,1.42f,-.20f,-1.7f,1.25f},
                {"cinders",-4.3f,3.25f,1.48f,.19f,-1.8f,1.25f},
                {nullptr,0.f,0.f,0.f,0.f,0.f,0.f}}},
            {east(29),0,9.9f,11.9f, { // J29E: copper-banded kiln stacks bracket the elevated hook.
                {"vent",-2.4f,4.3f,1.57f,.18f,-2.0f,1.4f},
                {"vent",1.8f,4.0f,1.31f,-.31f,2.0f,1.4f},
                {nullptr,0.f,0.f,0.f,0.f,0.f,0.f}}},
            {west(31),1,-10.f,-4.7f, { // J31W: low ember verge on the short negative approach.
                {"cinders",-2.8f,-3.15f,1.17f,-.12f,-1.3f,1.0f},
                {"cinders",0.f,-3.3f,1.36f,.18f,1.3f,1.15f},
                {"cinders",3.15f,-3.55f,1.29f,.29f,1.55f,1.25f}}},
            {east(33),1,9.9f,-11.7f, { // J33E: staggered ember shrubs beyond the kiln at the late elbow.
                {"cinders",-1.2f,-3.5f,1.55f,-.23f,-1.7f,1.2f},
                {"cinders",1.2f,3.4f,1.39f,.30f,1.7f,1.1f},
                {nullptr,0.f,0.f,0.f,0.f,0.f,0.f}}},
        };
        for(const auto& turn:turns){
            const auto& data=Frontier::Detail::individualSites[turn.site];
            const auto& site=routes[data.firstPath];
            const auto& route=routes[data.firstPath+turn.branch];
            const float hand=glm::dot(perpendicular(site.forward),site.side)<0.f?-1.f:1.f;
            const auto approach=encounterApproach(m,site,turn.along);
            const V target=(site.trail<0?approach.p:site.center+site.forward*turn.along)+
                perpendicular(site.trail<0?approach.forward:site.forward)*(turn.across*hand);
            float best=std::numeric_limits<float>::max(),at=0.f,length=0.f;
            for(size_t i=1;i<route.path.size();++i){
                const V start=route.path[i-1],delta=route.path[i]-start;
                const float span=glm::length(delta);
                if(span<.001f)continue;
                const V axis=delta/span;
                const float step=std::clamp(glm::dot(target-start,axis),0.f,span);
                const float gap=glm::distance(target,start+axis*step);
                if(gap<best){
                    best=gap;
                    at=length+step;
                }
                length+=span;
            }
            for(const auto& piece:turn.pieces)
                if(piece.name)place(route,length,at,hand,false,piece);
        }

        struct Landing {
            int site, offset;
            const char* shrub;
            float outer, inner, innerFallback, scale;
        };
        static constexpr Landing landings[]={
            {east(2),-46,"frost",4.8f,8.3f,6.5f,1.49f},  // J02E -> L02
            {west(22),-63,"lotus",4.5f,8.8f,9.2f,1.63f}, // J22W -> L22
            {west(26),66,"lotus",5.1f,9.1f,9.5f,1.68f},  // J26W -> L27
        };
        const auto& exits=Frontier::Detail::individualExits;
        const size_t firstExit=routes.size()-std::size(exits);
        for(const auto& landing:landings){
            for(size_t i=0;i<std::size(exits);++i){
                if(exits[i].trail!=landing.site-35||exits[i].offset!=landing.offset)continue;
                const auto& route=routes[firstExit+i];
                const float length=encounterPathLength(route);
                // The signed endpoint is path.back(), away from the camp socket.
                // The lane-facing bank needs a longer fallback into the taper.
                const auto frame=alongPath(route,landing.outer,true);
                const int opposite=m.trails[route.trail].lane+(route.lane==m.trails[route.trail].lane);
                const int s=station(m,frame.p.x+frame.p.y);
                const V across=m.lanes[opposite].path[s]-m.lanes[route.lane].path[s];
                const float inward=glm::dot(perpendicular(frame.forward),across)<0.f?-1.f:1.f;
                place(route,length,landing.outer,inward,true,
                      {landing.shrub,0.f,2.9f,landing.scale,.17f,2.1f,.36f});
                place(route,length,landing.inner,inward,true,
                      {landing.shrub,0.f,-2.75f,landing.scale*.94f,-.24f,landing.innerFallback,.40f});
                break;
            }
        }
    }
