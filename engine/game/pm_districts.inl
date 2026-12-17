// All positions are in match metres. Geometry is streamed by Ground, never
// switched by camera direction. A site is just a group of the same pieces used
// on its banks, at the lane shoulders and between camps.
struct Districts {
    struct Piece { const char* id; V p; float yaw,scale,y; };
    std::vector<Piece> pieces;
    static constexpr float quarter=1.57079633f;
    void put(const char* id,V p,float yaw,float s=1,float h=0){
        pieces.push_back({id,p,yaw,s,h});
    }
    static const char* mainProp(int r){
        static const char* list[]={"fir","oak","orchard","ruin","vent"};
        return list[r];
    }
    static const char* strata(int r){
        static const char* list[]={"slate","moss","wall","reef","crag"};
        return list[r];
    }
    static const char* herbs(int r){
        static const char* list[]={"frost","fern","roses","lotus","cinders"};
        return list[r];
    }
    static const char* lamp(int r){
        static const char* list[]={"beacon","jade","finial","jade","brazer"};
        return list[r];
    }
    void stand(V p,int r,float size,float a,float roll,bool deep){
        V u(std::cos(a),std::sin(a)),v(-u.y,u.x);
        if(deep&&roll>.08f){
            put(mainProp(r),p,a,size);
            if(roll>.58f)put(mainProp(r),p+u*1.55f,a+2.4f,size*.64f);
            put(herbs(r),p-v*.91f,a+.6f,size*.92f);
        }else if(roll>-.53f){
            put(strata(r),p,a,size*(deep?1.04f:.67f));
            put(herbs(r),p+v*.94f,-a,size*.87f);
        }else put(herbs(r),p,a,size*1.25f);
    }
    void site(V p,V f,int r,int lane){
        V bank(f.y,-f.x);
        float yaw=std::atan2(f.y,f.x);
        auto place=[&](const char* name,float x,float z,float scale=1,float turn=0,float h=0){
            put(name,p+x*f+z*bank,yaw+turn,scale,h);
        };
        // Measured local offsets along and across the tread. Align each
        // crossing with its route, independent of the viewer or player.
        if(r==0){
            place("falls",2.65f,-8.25f,1.17f);
            place("escarpment",-5.43f,-8.47f,1.19f);
            place("escarpment",7.24f,-9.32f,1.11f);
            place("escarpment",1.32f,11.26f,.8f,3.14f);
            for(int j=-4;j<=4;j++){
                float x=3.45f*j;
                place("fir",x,13.5f+std::sin(x),1.16f+.14f*std::cos(x),x);
                place("fir",x+1.37f,-13.2f,.98f+.19f*std::sin(x),x);
                if(std::abs(j)>1)place("fir",x,-7.5f,.73f,-x);
                if(j%2)place("fir",x,8.61f,.72f,x);
                if(j!=1)place("frost",x,-4.68f+std::sin(x),.82f,x);
                if(j%2)place("frost",x+1.54f,4.19f,.87f,x);
                if(j%3)place("slate",x,6.24f+std::sin(x),.91f,x*.38f);
                if(j<0||j>2)place("slate",x,-6.4f,.67f,x*.28f);
            }
            for(float x:{-7.f,-3.3f,7.7f})place("beacon",x,-4.75f,.98f);
            for(float x:{-6.1f,-1.f,7.f})place("beacon",x,5.22f,1.02f);
        }else if(r==1){
            for(int j=-3;j<=3;j++){
                float x=j*4.13f;
                place("oak",x,-12.6f,1.57f,x);
                place("oak",x,12.7f,1.31f,-x);
                if(j!=0)place("oak",x,-8.62f,1.13f,x);
                if(j%3)place("moss",x,7.52f+1.74f*std::sin(x),1.14f+.3f*std::cos(x),x);
                else place("oak",x,9.01f,1.19f,x);
                place("fern",x+1.69f,5.33f+std::cos(x),1.09f,x);
                place("fern",x,5.88f,1.42f,x*.34f);
                place("fern",x+1.2f,-5.16f,.94f,-x);
                place("fern",x,-5.34f,1.12f,-x);
            }
            place("arch",-.68f,-8.81f,1.58f);
            place("jade",-4.86f,-5.17f,.94f);
            place("jade",3.28f,-6.47f,1.12f);
            place("moss",-.19f,-5.88f,.83f);
            place("arch",-3.23f,9.2f,1.04f,3.14f);
        }else if(r==2){
            place("spanStone",1.15f,0,1.15f);
            place("wheel",-3.16f,-10.66f,1.34f,-.29f,2.55f);
            place("weir",.17f,-7.72f,1.36f);
            place("weir",.8f,6.74f,1.36f);
            place("weir",.6f,11.47f,1.34f);
            for(int j=0;j<4;j++){
                place("wheat",-6.15f-j*2.4f,-9.5f,1.08f,quarter);
                place("wheat",4.92f+j*2.38f,-10.63f,1.14f,quarter);
            }
            for(float sign:{-1.f,1.f})for(int j=0;j<4;j++){
                float x=sign*(5.92f+j*2.58f);
                place("wall",x,-4.42f+.57f*std::cos(x),.91f,x*.23f);
                place("wall",x,5.63f+.89f*std::sin(x),1.14f,x);
                place("roses",x,3.55f,1.24f,x);
                place("roses",x,-3.17f,.91f,x);
                if(j%2)place("wall",x,8.52f,1.16f,quarter);
                place("fern",x+1.1f,5.71f,1.41f,x);
                place("fern",x+1.f,-5.09f,.91f,x);
                place("roses",x-.79f,4.16f,1.84f,x);
            }
        }else if(r==3){
            for(float x:{-6.f,6.f})place("spanJade",x,0);
            // Both arms stop at solid landmarks outside the playable tread.
            for(float sign:{-1.f,1.f}){
                place("spanJade",0,sign*7.18f,.96f,quarter);
                place("dais",0,sign*11.24f,.93f);
                for(float t:{-1.f,1.f}){
                    place("ruin",t*3.75f,sign*10.86f,.92f);
                    place("lotus",t*3.44f,sign*8.4f,1.35f);
                    place("jade",t*2.78f,sign*7.4f,.79f);
                }
                for(int j=0;j<6;j++){
                    float x=j*4.27f-10.51f;
                    if(std::abs(x)<3)continue;
                    place("lotus",x,sign*(5.1f+std::sin(x)),1.59f,x);
                    place("lotus",x+.83f,sign*3.34f,1.07f,x*.56f);
                    place("lotus",x+1.31f,sign*8.1f,1.32f,-x);
                    place("reef",x,sign*12.2f,.74f,x);
                }
            }
            place("seaGate",0,-11.98f,1.24f,quarter);
            place("parapet",0,14.27f,.99f);
        }else{
            for(int j=-3;j<=3;j++){
                float x=4.18f*j;
                place("crag",x,-9.81f,2.89f+.48f*std::sin(x));
                place("crag",x,-13.68f,3.24f);
                place("cinders",x+1.14f,5.49f,.87f,x);
                place("cinders",x,-4.16f,.74f,x);
                place("vent",x+1.81f,10.89f,.84f);
            }
            place("kiln",.34f,-6.45f,1.46f);
            place("kiln",-6.64f,-6.73f,.81f);
            place("kiln",-.2f,9.65f,1.15f,3.14f);
            place("kiln",7.32f,11.04f,.84f,3.14f);
        }
    }
    void waystation(V p,V f,int r,int variant){
        float a=std::atan2(f.y,f.x);
        const char* group[]={"escarpment","arch","mill","seaGate","kiln"};
        V e(f.y,-f.x);
        put(group[r],p,a,.79f);
        put(lamp(r),p-e*2.11f,a,.72f);
        put(herbs(r),p+f*2.56f,a,.94f);
        put(mainProp(r),p+e*2.3f-f*1.59f,a+.57f,.83f+.1f*(variant%3));
        if(r==0)put("fir",p-e*1.3f,a,.87f);
        if(r==2)put("wheat",p-e*2.17f,a,1.16f);
        if(r==2)put("wheel",p+f*1.34f+e*1.99f,a,.79f,1.75f);
    }
    void camp(V p,V axis,int r,int variant){
        V v(axis.y,-axis.x);
        for(float sign:{-1.f,1.f}){
            waystation(p+v*sign*7.9f,axis*(-sign),r,variant);
            for(float k:{-1.f,1.f}){
                put(lamp(r),p+v*sign*3.2f+axis*k*4.65f,sign,.83f);
                put(herbs(r),p+v*sign*3.85f+axis*k*6.38f,sign*k,1.2f);
            }
        }
    }
    void capital(V p,int teamId){
        float s=teamId?-1.f:1.f;
        auto add=[&](const char* name,float x,float y,float scale,float turn=0){
            put(name,p+V(x,y)*s,turn+teamId*quarter*2,scale);
        };
        for(int k=-3;k<=3;k++){
            add("parapet",-18,k*4.45f,.98f,quarter);
            add("parapet",k*4.45f,-18,.98f);
            if(k%2==0){
                add(teamId?"sunTower":"tideTower",-17.9f,k*4.45f,1.1f);
                add(teamId?"sunTower":"tideTower",k*4.45f,-17.9f,1.1f);
            }
        }
        for(float t:{-12.f,-7.f,-2.f,3.f,8.f}){
            add("roses",t,-15,1);
            add("orchard",-15.2f,t,.75f);
        }
        add(teamId?"sunTower":"tideTower",-15,-15,1.48f);
        for(int i=0;i<8;i++){
            float a=i*.78539816f+.392699f;
            add(teamId?"brazer":"jade",std::cos(a)*4.04f,std::sin(a)*4.04f,.81f);
        }
        add("hall",-7.39f,-.83f,1.27f,.08f);
        add("hall",8.6f,-13.8f,.87f,.73f);
        add(teamId?"sunTower":"tideTower",-4.75f,11.41f,.92f);
        add("spireCourt",6.37f,-6.42f,1.08f,.74f);
        add("spireCourt",-7.31f,10.42f,.74f,.34f);
        for(float sign:{-1.f,1.f}){
            for(int j=0;j<6;j++){
                add("roses",6.4f+(j-2.45f)*1.18f,-6.42f+sign*3.2f,1.31f);
                add("finial",6.4f+sign*3.51f,-6.42f+(j-2.45f)*1.18f,.61f);
            }
        }
        for(int i=0;i<5;i++){
            add("roses",-10.4f+i*1.86f,-5.71f,.98f);
            add("roses",-4.69f,5.84f+i*1.89f,.87f);
        }
    }
    void draw(const Session& s)const{
        static const auto catalog=[]{
            std::map<std::string,const Node*> out;
            auto& kit=model_cached(res_path(root+"regions/districts.glb"));
            for(auto& n:kit.nodes)if(n.mesh.count)out[n.name]=&n;
            return out;
        }();
        auto& m=s.match;
        for(auto& obj:pieces){
            if(glm::distance(obj.p,s.center)>s.half*1.58f+10)continue;
            auto it=catalog.find(obj.id); if(it==catalog.end())continue;
            const auto& n=*it->second;
            M at=glm::rotate(glm::translate(M(1),xyz(obj.p,obj.y)),obj.yaw,P(0,1,0));
            float scale=obj.scale;
            if(n.name=="wheel")at=glm::rotate(at,m.time*.46f,P(0,0,1));
            if(!s.inspection&&!m.units.empty()&&n.mesh.bounds.high.y*scale>1.65f){
                V d=m.units[m.player].pos-obj.p;
                float margin=std::min({2.9f-std::abs(d.x),d.y+1.15f,scale*n.mesh.bounds.high.y*.75f+1.65f-d.y});
                scale*=1.f-.64f*glm::smoothstep(0.f,1.28f,margin);
            }
            auto mat=n.mat;mat.unsnapped=true;mat.gain=1.19f;mat.self_lit=.2f;
            if(n.name=="spanJade"||n.name=="spanStone")mat.gain=.91f;
            if(n.name=="spanJade")at=glm::scale(at,P(1,1,1.18f));
            if(n.name=="fir"||n.name=="crag"||n.name=="escarpment")mat.gain=1.48f;
            if(n.name=="oak")mat.gain=.88f;
            if(n.name=="roses")mat.gain=1.54f;
            if(n.name=="hall"||n.name=="spireCourt")mat.gain=1.38f;
            if(n.name=="wall"||n.name=="finial")mat.gain=.98f;
            ps1_draw(n.mesh,mat,glm::scale(at,P(scale)));
        }
    }
};
