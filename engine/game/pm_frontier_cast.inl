    // Each line selects a branch, percent along it, two regional kit pieces,
    // a silhouette, signed yaw in tenths of a radian and scale in percent.
    struct Composition {
        int branch,station,hero,shoulder,shape,turn,scale;
        bool inward=false;
    };
    static constexpr const char* encounterKit[5][5]={
        {"escarpment","fir","falls","slate","beacon"},
        {"oak","arch","ruin","moss","jade"},
        {"orchard","mill","parapet","wheat","wall"},
        {"ruin","seaGate","weir","parapet","reef"},
        {"vent","kiln","crag","brazer","parapet"}
    };
    struct EncounterShape { float setback,span,depth,toe,shoulderScale,rise; };
    static constexpr EncounterShape encounterShapes[]={
        {4.8f,3.9f,1.1f,3.4f,.83f,.55f},  // Offset pair
        {5.4f,5.8f,-.5f,4.2f,1.04f,.42f}, // Long shoulder
        {4.5f,2.8f,3.5f,2.8f,.70f,.64f},  // Deep crest
        {4.3f,4.7f,2.1f,4.8f,.69f,.32f},  // Low terrace
        {5.6f,3.5f,4.2f,3.1f,.91f,.70f},  // Stepped ridge
        {4.6f,6.6f,1.5f,2.6f,.77f,.48f}   // Wide backdrop
    };
    static constexpr Composition laneCompositions[]={
        {0,42,0,3,1,-2,135}, // L01 Ice Balcony
        {0,26,0,1,2, 9,128}, // L02 Slate Switchback
        {1,61,1,3,0,-6,143}, // L03 Frost Pincer
        {1,39,4,0,4, 5,141}, // L04 Beacon Fork
        {1,56,0,0,5,-4,117}, // L05 Split Ridge
        {0,57,2,0,4, 4,129}, // L06 Falls Turn
        {0,69,1,1,1,-8,156}, // L07 Cold Saddle
        {1,46,0,3,4, 6,141,true}, // L08 Root Ladder
        {1,43,0,0,1,-7,146}, // L09 Twin Canopies
        {1,64,2,3,3, 2,151}, // L10 Moss Drawbridge
        {1,49,1,2,0,-5,108}, // L11 Arch Backtrack
        {1,29,0,2,5, 4,146}, // L12 Fern Scissors
        {0,57,0,0,2, 8,162}, // L13 Oak Double Bend
        {1,39,2,0,4,-9,159}, // L14 Hollow Braid
        {0,65,1,3,1, 3,110}, // L15 Mill Slip
        {1,45,0,0,5,-4,131}, // L16 Orchard Relay
        {0,29,2,4,0, 9,143}, // L17 Stone Overlap
        {1,53,3,3,1, 1,162}, // L18 Wheat Reservoir
        {0,36,1,2,4,-8,116}, // L19 Finial Chicane
        {1,57,2,3,3,-4,140}, // L20 Granary Cut
        {0,58,0,3,5, 2,146}, // L21 Long Acre
        {0,32,0,4,0, 9,154}, // L22 Reef Elbow
        {0,53,3,0,1,-3,151}, // L23 Jade Breakwater
        {1,48,2,4,3, 6,147}, // L24 Lotus Split
        {1,62,3,2,5,-7,130}, // L25 Silt Causeway
        {0,48,1,0,4, 4,115}, // L26 Sea Gate Shelf
        {1,32,2,0,2,-8,134}, // L27 Tide Hook
        {2,52,0,3,0, 7,170}, // L28 Reef Gatehouse
        {0,66,1,0,4,-7,123}, // L29 Kiln Hairpin
        {0,31,0,3,5, 4,169}, // L30 Cinder Cross
        {0,55,4,2,1,-5,137}, // L31 Iron Fork
        {1,54,2,2,2, 8,155}, // L32 Basalt Rooms
        {0,68,0,0,0, 6,146}, // L33 Ember Dogleg
        {1,49,2,4,3,-8,157}, // L34 Crag Causeways
        {1,37,1,3,5, 4,133}  // L35 Kiln Ring
    };
    static constexpr Composition campCompositions[]={
        {0,27,0,3,1, 6,115},{2,62,1,4,2,-5,137}, // J01 Slate Relay
        {0,52,1,1,4,-4,140},{1,63,0,3,3, 3,110}, // J02 Snowblind Return
        {1,45,0,0,0, 9,124},{2,38,2,1,1,-7,100}, // J03 Ice Tongs
        {1,73,0,4,2,-8,139},{2,48,4,1,4, 5,129}, // J04 Frost Needle
        {0,42,3,0,5, 3,143},{1,63,1,0,1,-6,139}, // J05 Split Scree
        {2,31,4,3,0,-5,120},{1,52,1,4,5, 7,149}, // J06 Beacon Reversal
        {2,59,0,3,3, 6,111},{1,32,1,0,4,-7,147}, // J07 Thaw Gate
        {0,55,1,0,2,-6,113},{0,31,0,3,4, 9,148}, // J08 Root Lock
        {2,57,2,0,5, 5,146},{0,56,0,1,0,-9,156}, // J09 Bramble Handshake
        {1,63,2,3,3,-4,155},{0,51,1,2,1, 6,126}, // J10 Fern Drawbridge
        {0,29,0,0,0, 5,140},{2,44,0,2,2,-7,135}, // J11 Oak Pincer
        {1,48,2,2,1,-3,149},{2,68,3,1,5, 8,138}, // J12 Hollow Thread
        {0,67,1,3,3, 7,106},{2,39,0,4,0,-5,150}, // J13 Grove Detour
        {0,59,3,0,1,-6,145},{1,49,0,0,4, 4,126}, // J14 Orchard Shutter
        {2,67,1,4,2, 5,102},{0,41,1,3,3,-4,113}, // J15 Mill Chase
        {0,63,4,3,1,-3,127},{0,32,3,3,5, 3,151}, // J16 Haywall Exchange
        {1,47,0,4,2, 8,139},{2,56,2,0,0,-9,116}, // J17 Plough Turn
        {0,53,2,4,5, 2,137},{1,48,4,2,3,-8,138}, // J18 Stone Apron
        {0,48,3,0,4,-3,156},{2,57,0,3,1, 6,129}, // J19 Wheat Switch
        {0,36,0,3,0, 5,150},{1,57,2,4,5,-6,126}, // J20 Valley Seams
        {2,44,4,0,2,-8,140},{0,57,2,3,1, 8,130}, // J21 Sluice Step
        {1,68,3,4,3,-9,124},{2,44,0,2,2, 6,154}, // J22 Reef Needle
        {0,52,2,3,1, 4,147},{2,57,1,0,4,-7,112}, // J23 Tide Hinge
        {1,35,4,3,0, 8,158},{0,59,2,4,3,-6,130}, // J24 Causeway Tax
        {2,33,0,3,4,-3,151},{1,55,1,2,5, 7,106}, // J25 Lagoon Ladder
        {0,64,0,4,2, 9,159},{1,49,3,0,0,-5,146}, // J26 Lotus Bluff
        {2,51,2,0,3,-6,143},{0,58,0,1,1, 5,151}, // J27 Ebb Scissor
        {0,62,1,4,0, 8,120},{2,55,3,2,4,-9,144}, // J28 Jade Turnstile
        {2,57,0,4,5,-4,151},{0,34,2,3,3, 8,159}, // J29 Ashglass Crossing
        {0,56,2,0,1, 6,147},{1,53,0,2,4,-6,163}, // J30 Clinker Veer
        {1,66,3,4,0,-4,150},{2,58,1,3,4, 5,114}, // J31 Cinder Queue
        {0,43,2,2,5,-9,151},{1,52,4,2,1, 7,143}, // J32 Basalt Fold
        {0,53,1,0,3, 4,128},{1,69,0,3,2,-7,159}, // J33 Kiln Draft
        {0,29,0,2,0, 8,145},{1,56,1,4,5,-5,125}  // J34 Ember Retreat
    };
    static_assert(std::size(laneCompositions)==35&&std::size(campCompositions)==68);
