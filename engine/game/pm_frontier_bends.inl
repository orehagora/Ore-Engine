    void dressBends(const Match& m){
        if(m.n!=120||m.lanes.size()!=35||m.trails.size()!=68)return;

        enum Pattern { Rib, Fan, Step, Rows };
        struct Bank {
            int branch, percent, side;
            float setback, yaw, scale;
            Pattern pattern;
            const char* crest;
            const char* edge;
        };
        struct SiteBends { int site; Bank banks[2]; };
        constexpr auto lane=[](int number){return number-1;};
        constexpr auto west=[](int number){return 35+2*(number-1);};
        constexpr auto east=[](int number){return 36+2*(number-1);};
        // Distances are fractions of the approved, rounded branch. Positive side
        // is the branch's left in the site's handedness, even on a crosscut.
        static constexpr SiteBends plans[]={
            {lane(1),  {{0,36, 1,5.f, .35f,1.48f,Rib,"escarpment","slate"},
                        {0,67,-1,3.f,-.24f, .84f,Fan,"frost","slate"}}}, // L01 · Break up the long icy shelf.
            {lane(2),  {{0,76, 1,5.f, .75f,1.32f,Step,"fir","slate"},
                        {0,33,-1,3.5f,.12f,1.02f,Rib,"slate","frost"}}}, // L02 · High outside shoulder on the tight return.
            {lane(5),  {{0,42, 1,5.f,-.40f,1.32f,Fan,"fir","frost"},
                        {1,59, 1,4.f, .54f,1.14f,Step,"beacon","slate"}}}, // L05 · Conifer pocket against a stone pocket.
            {lane(7),  {{0,49, 1,4.f, .12f,1.08f,Fan,"slate","frost"},
                        {0,72,-1,3.2f,-.55f,.94f,Step,"frost","slate"}}}, // L07 · Low center notch, diagonal third screen.
            {west(1),  {{1,38,-1,4.6f,-.67f,1.38f,Rib,"fir","frost"},
                        {0,67, 1,4.3f, .50f,1.18f,Fan,"slate","frost"}}}, // J01W · Heavy negative diagonal.
            {east(1),  {{2,27,-1,3.1f, .48f,1.28f,Rib,"slate","frost"},
                        {1,54,-1,5.f,-.20f,1.41f,Step,"escarpment","slate"}}}, // J01E · Thin stone spine beside the crosscut.
            {east(2),  {{1,69,-1,5.f, .60f,1.48f,Step,"fir","frost"},
                        {0,40, 1,4.f,-.54f,1.05f,Fan,"slate","frost"}}}, // J02E · Mass the dark needles at the late bend.
            {west(3),  {{0,32, 1,4.8f,-.30f,1.36f,Fan,"escarpment","slate"},
                        {1,36,-1,4.2f, .64f,1.16f,Rib,"fir","frost"}}}, // J03W · Two early elbows with unequal banks.
            {east(3),  {{2,43, 1,3.4f, .38f,1.18f,Rib,"slate","frost"},
                        {0,71, 1,4.9f,-.72f,1.23f,Step,"fir","slate"}}}, // J03E · Pale stone flank beside the short cut.
            {west(4),  {{0,36, 1,3.8f, .56f,1.23f,Rib,"frost","slate"},
                        {1,50,-1,5.2f,-.27f,1.48f,Fan,"escarpment","frost"}}}, // J04W · A short pale diagonal and a heavy bowl.
            {west(6),  {{2,60, 1,3.6f,-.19f,1.11f,Step,"slate","frost"},
                        {0,26, 1,4.9f, .49f,1.34f,Rib,"fir","frost"}}}, // J06W · Stepped stones under the early reversal.

            {lane(9),  {{0,29, 1,5.1f,-.68f,1.48f,Step,"oak","fern"},
                        {1,67,-1,5.f, .18f,1.34f,Rib,"arch","moss"}}}, // L09 · Early canopy, late arch.
            {lane(13), {{0,42, 1,3.8f,-.36f,1.22f,Fan,"moss","fern"},
                        {0,65, 1,5.2f, .79f,1.63f,Step,"oak","moss"}}}, // L13 · Low first turn, deep second crest.
            {east(8),  {{1,68,-1,4.3f, .77f,1.47f,Step,"ruin","moss"},
                        {0,32, 1,5.2f,-.47f,1.16f,Fan,"fern","moss"}}}, // J08E · Ruined buttress on the exposed shallow elbow.
            {east(9),  {{0,72, 1,5.7f, .54f,1.61f,Fan,"oak","fern"},
                        {1,48,-1,3.9f,-.52f,1.09f,Rib,"moss","fern"}}}, // J09E · Dense crown above the B hook.
            {east(10), {{0,59, 1,5.1f,-.85f,1.56f,Rib,"arch","moss"},
                        {2,29,-1,3.3f, .35f,1.29f,Step,"jade","fern"}}}, // J10E · Right-shifted lintel, left-hand low chord.
            {west(11), {{0,34, 1,5.5f, .54f,1.55f,Step,"ruin","moss"},
                        {0,66,-1,3.4f,-.66f,1.19f,Fan,"fern","moss"}}}, // J11W · Broken masonry beyond the long dogleg.
            {east(11), {{2,56,-1,3.4f,-.20f,1.12f,Fan,"fern","moss"},
                        {1,68,-1,5.1f, .60f,1.40f,Step,"oak","fern"}}}, // J11E · Low ramp bank opposite a late canopy.
            {east(12), {{2,31, 1,3.3f, .12f,1.20f,Rib,"moss","fern"},
                        {2,73,-1,4.4f,-.67f,1.22f,Step,"jade","moss"}}}, // J12E · Offset shoulders on the diagonal switch.
            {east(14), {{2,32, 1,3.6f,-.26f,1.26f,Rib,"moss","fern"},
                        {1,62,-1,5.4f, .78f,1.45f,Step,"ruin","moss"}}}, // J14E · Low inner chord against an offset outer crest.

            {lane(15), {{0,73, 1,5.1f, .68f,1.50f,Step,"orchard","wall"},
                        {0,38,-1,3.6f,-.31f,1.08f,Fan,"roses","wall"}}}, // L15 · Orchard crown on the steep shoulder.
            {lane(16), {{0,43, 1,5.f,-.60f,1.48f,Fan,"orchard","roses"},
                        {1,66,-1,4.3f, .20f,1.24f,Rib,"orchard","wheat"}}}, // L16 · Orchard relay, broad then narrow.
            {lane(18), {{0,62,-1,3.3f,-.38f,1.04f,Rib,"wall","roses"},
                        {1,58, 1,4.5f, .09f,1.12f,Rows,"wheat","wall"}}}, // L18 · Pale inside stones, gold outer rail.
            {lane(19), {{0,46, 1,3.9f, .50f,1.15f,Fan,"roses","wall"},
                        {0,69, 1,4.6f,-.64f,1.43f,Step,"finial","wheat"}}}, // L19 · Low center, tall third screen.
            {lane(21), {{0,59,-1,4.1f, .20f,1.23f,Rows,"wheat","wheat"},
                        {0,28,-1,5.5f,-.72f,1.49f,Rib,"parapet","roses"}}}, // L21 · Long wheat comb across the shallow return.
            {west(15), {{2,46,-1,3.8f, .18f,1.12f,Rib,"wall","roses"},
                        {0,67, 1,4.7f,-.47f,1.25f,Rows,"wheat","wall"}}}, // J15W · Tight stone shelf followed by slash-cut rows.
            {east(15), {{1,49,-1,3.7f, .77f,1.25f,Fan,"roses","wheat"},
                        {1,70, 1,3.1f,-.27f, .98f,Step,"wall","roses"}}}, // J15E · Low fan picks out the inward apex.
            {west(16), {{2,26,-1,4.3f,-.50f,1.37f,Rows,"wheat","wheat"},
                        {2,70, 1,4.1f, .53f,1.20f,Rows,"wheat","wall"}}}, // J16W · Staggered gold bars flanking the cut.
            {east(16), {{1,40,-1,3.9f, .22f,1.17f,Rows,"wheat","roses"},
                        {0,63, 1,5.f,-.51f,1.49f,Step,"orchard","wall"}}}, // J16E · Crop border on the negative bow, open firing gap.
            {west(17), {{2,48, 1,3.2f,-.12f, .90f,Rows,"wheat","wheat"},
                        {1,61,-1,4.4f, .28f,1.17f,Rows,"wheat","wall"}}}, // J17W · Two parallel runs with staggered ends.
            {east(17), {{2,54,-1,3.3f, .61f,1.12f,Rib,"wall","wheat"},
                        {1,65,-1,5.1f,-.59f,1.40f,Fan,"orchard","roses"}}}, // J17E · Short pale wedge against a loose orchard pocket.
            {west(18), {{1,46,-1,4.f, .32f,1.26f,Rib,"wall","roses"},
                        {0,67, 1,5.2f,-.66f,1.32f,Step,"parapet","wall"}}}, // J18W · Stagger the shoulders of the twin slabs.
            {east(18), {{2,50,-1,3.7f, .46f,1.15f,Rib,"wall","wheat"},
                        {1,56,-1,4.8f,-.25f,1.38f,Fan,"finial","wall"}}}, // J18E · White-stone fan pulls toward the B ramp.
            {west(19), {{2,43,-1,3.4f, .09f,1.15f,Rows,"wheat","roses"},
                        {0,61, 1,4.8f,-.18f,1.23f,Rows,"wheat","wheat"}}}, // J19W · Tail back the crops near the flower landmark.
            {east(19), {{2,29, 1,3.8f, .70f,1.26f,Rows,"wheat","wall"},
                        {2,74,-1,3.8f,-.58f,1.20f,Fan,"roses","wheat"}}}, // J19E · Oblique gold rows terminate in a red wedge.
            {west(20), {{0,55, 1,5.1f,-.50f,1.40f,Fan,"orchard","roses"},
                        {1,60,-1,4.7f, .26f,1.14f,Rows,"wheat","wheat"}}}, // J20W · Orchard ridge opposite stubble.
            {east(20), {{2,49, 1,3.4f, .02f,1.22f,Rib,"wall","roses"},
                        {1,52,-1,4.9f, .55f,1.29f,Fan,"wheat","wheat"}}}, // J20E · Straight pale seam against the outer fan.

            {lane(22), {{0,23, 1,5.2f,-.68f,1.57f,Fan,"ruin","reef"},
                        {0,47,-1,3.5f, .74f,1.17f,Step,"reef","lotus"}}}, // L22 · Deep reef hook before the shelf.
            {lane(23), {{0,32,-1,3.3f, .44f,1.22f,Rib,"reef","lotus"},
                        {0,69, 1,4.5f,-.62f,1.45f,Step,"parapet","reef"}}}, // L23 · Opposite ends stepped away from the parallel screens.
            {lane(26), {{0,78, 1,5.5f, .92f,1.49f,Step,"seaGate","reef"},
                        {0,39,-1,3.4f, .14f,1.12f,Rib,"reef","lotus"}}}, // L26 · Square high gate, low straight shelf.
            {west(22), {{1,40,-1,5.1f,-.49f,1.45f,Rib,"weir","reef"},
                        {0,55, 1,3.9f, .63f,1.06f,Fan,"lotus","reef"}}}, // J22W · Sheltered weir opposite an open waist.
            {east(22), {{2,53, 1,3.2f,-.28f,1.19f,Rib,"reef","lotus"},
                        {0,59, 1,5.f, .46f,1.37f,Step,"ruin","reef"}}}, // J22E · Bright short reef against a taller crest.
            {east(23), {{2,36,-1,3.2f, .48f,1.22f,Fan,"weir","reef"},
                        {1,38,-1,4.5f,-.35f,1.12f,Rib,"lotus","reef"}}}, // J23E · Dark low wedge in the B-switch island.
            {west(24), {{1,69,-1,5.3f, .74f,1.52f,Step,"seaGate","reef"},
                        {1,43, 1,3.4f,-.40f,1.23f,Rib,"reef","lotus"}}}, // J24W · Sharp late gate offset from the screen.
            {east(24), {{2,55, 1,3.3f, .27f,1.19f,Fan,"lotus","reef"},
                        {0,57, 1,4.9f,-.44f,1.40f,Rib,"weir","reef"}}}, // J24E · Small green fan under the levee.
            {west(26), {{0,45,-1,3.2f, .48f,1.17f,Step,"reef","lotus"},
                        {0,61, 1,5.2f,-.64f,1.50f,Step,"ruin","reef"}}}, // J26W · Opposed slabs emphasize the middle step.
            {east(26), {{2,73,-1,3.2f, .58f,1.16f,Step,"reef","lotus"},
                        {1,34,-1,5.f,-.73f,1.43f,Rib,"weir","reef"}}}, // J26E · Late chord shoulder opposite early outer bulk.
            {east(27), {{0,47, 1,5.5f, .81f,1.58f,Fan,"ruin","reef"},
                        {0,68,-1,3.4f,-.33f,1.18f,Rib,"reef","lotus"}}}, // J27E · Deep horseshoe crest with an open waist.
            {west(28), {{0,61, 1,5.0f,-.63f,1.40f,Step,"vent","reef"},
                        {2,50,-1,3.4f, .23f,1.17f,Rib,"reef","lotus"}}}, // J28W · Basalt crest fades into pale reef ribs.
            {east(28), {{1,57,-1,5.f, .49f,1.47f,Rib,"crag","reef"},
                        {2,45,-1,3.8f,-.27f,1.25f,Fan,"reef","lotus"}}}, // J28E · Dark long bank with a short turquoise cross-grain.

            {lane(29), {{0,33, 1,4.7f,-.82f,1.38f,Step,"vent","crag"},
                        {0,63,-1,3.5f, .54f,1.13f,Fan,"cinders","crag"}}}, // L29 · Tall back to the hairpin, low ember fan inside.
            {lane(32), {{0,28, 1,5.0f, .67f,1.48f,Step,"vent","crag"},
                        {1,45,-1,3.4f,-.37f,1.14f,Rib,"crag","cinders"}}}, // L32 · Distinguish the shared shelf and short wing.
            {lane(33), {{0,65,-1,5.2f,-.65f,1.51f,Fan,"crag","cinders"},
                        {0,38, 1,3.4f, .35f,1.23f,Step,"brazer","crag"}}}, // L33 · Basalt crown beyond the outer dogleg.
            {lane(34), {{0,69,-1,3.6f, .48f,1.18f,Rib,"parapet","cinders"},
                        {1,53, 1,5.5f,-.65f,1.48f,Step,"vent","crag"}}}, // L34 · Iron rail against the high vent fork.
            {east(29), {{0,64, 1,5.3f, .70f,1.55f,Step,"kiln","crag"},
                        {0,42,-1,3.4f,-.35f,1.16f,Rib,"cinders","crag"}}}, // J29E · High kiln bank set late in the positive hook.
            {west(30), {{2,48,-1,3.5f,-.33f,1.20f,Rib,"crag","cinders"},
                        {0,64, 1,5.5f, .63f,1.48f,Fan,"vent","crag"}}}, // J30W · Bare ash framed by a vent fan above the ramp.
            {west(31), {{1,39,-1,4.2f, .72f,1.28f,Rib,"brazer","cinders"},
                        {0,63, 1,5.f,-.40f,1.43f,Step,"crag","crag"}}}, // J31W · Low ember approach against staggered basalt.
            {west(32), {{0,44, 1,3.7f,-.37f,1.28f,Fan,"cinders","crag"},
                        {0,62,-1,3.4f, .54f,1.21f,Step,"crag","cinders"}}}, // J32W · Expose the pale valley between successive banks.
            {east(33), {{1,72,-1,4.8f,-.71f,1.48f,Step,"vent","crag"},
                        {1,58, 1,3.5f, .53f,1.18f,Rib,"brazer","cinders"}}}, // J33E · Offset vent and glow around the late elbow.
        };
        static_assert(std::size(plans)==59);

        // Use each site's approved branch span directly and cap the reach of
        // each bank at the boundary with any neighbouring encounter.
        const auto& siteData=Frontier::Detail::individualSites;
        for(const auto& plan:plans){
            const auto& data=siteData[plan.site];
            const auto& site=routes[data.firstPath];
            const int region=site.region;
            const float radius=site.trail<0?25.f:22.f;
            std::vector<V> neighbors;
            for(const auto& other:siteData){
                if(other.firstPath==data.firstPath)continue;
                const V center=routes[other.firstPath].center;
                if(glm::distance(site.center,center)<2.f*radius+1.f)neighbors.push_back(center);
            }
            const auto onBank=[&](V p){
                const float distance=glm::distance(p,site.center);
                if(distance>radius)return false;
                for(V center:neighbors)
                    if(glm::distance(p,center)<distance+1.f)return false;
                return true;
            };

            if(plan.site==lane(18)){
                // The largest decorative mill silhouettes the near crossing
                // in the review. Leave the mill on the solid landmark socket.
                Object* roof=nullptr;
                const auto low=key(site.center-V(18.f),tileSize);
                const auto high=key(site.center+V(18.f),tileSize);
                for(int x=low.first;x<=high.first;++x)for(int y=low.second;y<=high.second;++y){
                    const auto tile=objects.find({x,y});
                    if(tile==objects.end())continue;
                    for(auto& item:tile->second){
                        if(item.halfLength>0.f||item.deck||item.capital||
                           std::string_view(item.name)!="mill"||
                           glm::distance(item.point,site.center)>18.f||!onBank(item.point))continue;
                        if(!roof||item.scale>roof->scale)roof=&item;
                    }
                }
                if(roof)roof->scale*=.72f;
            }

            for(const auto& bank:plan.banks){
                const int index=data.firstPath+bank.branch;
                if(index>=data.endPath)continue;
                const auto& route=routes[index];
                const float length=encounterPathLength(route);
                const float distance=length*bank.percent*.01f;
                const PathFrame center=alongPath(route,distance);
                // Bisect the rounded turn, so a crest reads from both legs.
                const V incoming=alongPath(route,std::max(0.f,distance-2.2f)).p;
                const V outgoing=alongPath(route,std::min(length,distance+2.2f)).p;
                const V turn=outgoing-incoming;
                const V axis=glm::dot(turn,turn)>.01f?glm::normalize(turn):center.forward;
                const float handedness=glm::dot(perpendicular(site.forward),site.side)<0.f?-1.f:1.f;
                const V normal=perpendicular(axis)*(handedness*bank.side);
                const V crestAxis=axis*std::cos(bank.yaw)+normal*std::sin(bank.yaw);
                const V edgeAxis=bank.pattern==Rows?crestAxis:axis;
                const V target=center.p+normal*bank.setback;
                V crown=target;
                const auto placeCrest=[&](float scale){
                    for(float depth:{0.f,1.8f,3.6f,-.9f})
                        for(float lead:{0.f,1.9f,-1.9f,3.5f,-3.5f}){
                            const V at=target+normal*depth+axis*lead;
                            if(onBank(at)&&dress(m,bank.crest,at,crestAxis,scale,region,1.55f,true)){
                                crown=at;
                                return true;
                            }
                        }
                    return false;
                };
                if(!placeCrest(bank.scale))placeCrest(bank.scale*.76f);

                // Short, distinct profiles keep the route open through the
                // bend. Crop combs use whole wheat clumps in parallel ranks.
                struct Offset { float along, depth; };
                static constexpr Offset profiles[][4]={
                    {{-4.8f,-.7f},{-2.4f,-1.2f},{ 2.6f,-.8f},{ 5.0f,.1f}}, // Rib
                    {{-3.6f,-1.1f},{-1.9f,2.0f},{ 2.5f,2.2f},{ 4.2f,-.5f}}, // Fan
                    {{-4.3f,-1.4f},{-2.4f,-.7f},{ 2.9f,1.9f},{ 5.1f,2.8f}}, // Step
                    {{-3.5f, .0f},{-2.1f,2.6f},{ 1.8f,2.8f},{ 4.0f,.2f}},  // Rows
                };
                for(const auto& offset:profiles[bank.pattern]){
                    const float scale=bank.pattern==Rows?.93f:.82f;
                    const float lead=bank.pattern==Step&&bank.yaw<0.f?-offset.along:offset.along;
                    const V at=crown+axis*lead+normal*offset.depth;
                    for(float drift:{0.f,1.25f,2.35f,-.70f}){
                        const V p=at+normal*drift;
                        if(onBank(p)&&dress(m,bank.edge,p,edgeAxis,scale,region,1.12f,true))break;
                    }
                }
            }
        }
    }
