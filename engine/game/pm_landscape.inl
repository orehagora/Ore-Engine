// Local detail follows the registered world coordinates. All sections share
// the existing FLUX surface maps. Nothing here changes simulation collision.
struct Landscape {
    Surface detail[3]; // stone, cool highlights, molten seams
    std::vector<unsigned char> source;
    int width=0,height=0;
    void prepare(){
        if(!source.empty())return;
        int channels=0;
        auto pixels=stbi_load(res_path(root+"region-source.png").c_str(),&width,&height,&channels,3);
        if(pixels){source.assign(pixels,pixels+width*height*3);stbi_image_free(pixels);}
    }
    P sample(V p,float size)const{
        if(source.empty())return P(.75f);
        int x=std::clamp(int(p.x*width/size),0,width-1);
        int y=std::clamp(int((1-p.y/size)*height),0,height-1);
        auto s=source.data()+3*(y*width+x);
        return P(s[0],s[1],s[2])/255.f;
    }
    static float noise(int x,int y){
        uint32_t z=uint32_t(x)*0x9e3779b1u+uint32_t(y)*0x85ebca77u;
        z^=z>>16;z*=0x7feb352du;z^=z>>15;
        return (z&65535)/32767.5f-1.f;
    }
    static P accent(int r){
        const P a[]={{.51f,.84f,1},{.54f,.87f,.28f},{1,.77f,.22f},{.19f,.98f,.88f},{1,.42f,.085f}};
        return a[r];
    }
    // Irregular stepped profiles. Each successive pair follows one contour.
    void ridge(V p,V axis,float w,float depth,float z,float rise,P color,int tex=0,float lean=0){
        const V edge[]={{-.87f,-.46f},{-.34f,-.86f},{.41f,-.69f},{.91f,-.33f},{.75f,.41f},{.24f,.79f},{-.52f,.66f},{-.94f,.22f},{-.87f,-.46f}};
        const float rim[]={.66f,.85f,.74f,.52f,.68f,.78f,.63f,.53f,.66f};
        V across(-axis.y,axis.x);
        auto& a=detail[tex];
        for(int stage=0;stage<2;stage++)for(int i=0;i<9;i++){
            V off=axis*edge[i].x*w+across*edge[i].y*depth;
            V mid=p+off*.83f+axis*(w*lean*.43f);
            float h=z+rise*rim[i];
            P paint=color*(stage?.94f:.57f)*(.91f+.09f*std::cos(2.f*i));
            a.pair(stage?mid:p+off,stage?p+axis*(w*lean):mid,stage?h:z,-2.75f,paint,i>0);
            auto& v=a.vertices.back();
            v.pos.y=stage?z+rise:h;
            for(int c=0;c<3;c++)v.col[c]=uint8_t(std::clamp(color[c]*(stage?1.12f:.75f),0.f,1.f)*255);
        }
    }
    void tuft(V p,int id,float s){
        P hue=id==0?P(.26f,.55f,.66f):id==1?P(.3f,.66f,.19f):id==2?P(.91f,.74f,.26f):id==3?P(.41f,.8f,.29f):P(.59f,.25f,.16f);
        auto& a=detail[1];
        float t=p.x*.31f+p.y*.7f;
        for(int k=0;k<6;k++){
            float theta=t+k*2.4f;
            V dir(std::sin(theta),std::cos(theta)),n(-dir.y,dir.x);
            float h=s*(.69f+.31f*std::sin(theta*.76f)+.32f);
            V b=p+dir*s*.22f;
            a.pair(b-n*s*.18f,b+n*s*.18f,-.27f,-1.6f,hue*.33f,false);
            b+=dir*(s*.34f);
            a.pair(b-n*s*.125f,b+n*s*.125f,h*.44f,-1.6f,hue*.82f,true);
            b+=dir*(s*.49f);
            a.pair(b-n*.012f,b+n*.012f,h,-1.6f,glm::mix(hue,accent(id),.53f),true);
        }
    }
    void grove(V p,int id,float s,bool high){
        float a=p.x*.72f+p.y*.68f;
        V u(std::sin(a),std::cos(a)),v(-u.y,u.x);
        P stone=id==0?P(.48f,.61f,.74f):id==1?P(.38f,.51f,.29f):id==2?P(.7f,.62f,.39f):id==3?P(.32f,.66f,.58f):P(.32f,.27f,.32f);
        float h=high?1.7f:.76f;
        if(id!=3 || std::cos(a)>.1f){
            ridge(p,u,1.84f*s,1.17f*s,-.38f,h*s+.37f,stone,0,.26f);
            ridge(p-u*s*1.24f+v*.31f,u,.94f*s,1.04f*s,-.33f,h*s*.62f+.35f,stone*.83f,0,-.26f);
            if(id==0)ridge(p+u*.16f,u,1.39f*s,.93f*s,h*s*.61f,s*h*.55f,P(.93f,.99f,1),1);
            if(id==4)ridge(p-u*s*.85f,u,.19f*s,.86f*s,-.2f,h*s*.96f+.3f,P(1,.72f,.33f),2,-.24f);
        }
        tuft(p+v*s,id,s*.86f);
        tuft(p+u*s*1.2f-v*.54f,id,s*.53f);
        if(!high)return;
        if(id==1||id==0){
            V foot=p+v*s*.75f;
            ridge(foot,u,.46f*s,.48f*s,-.32f,2.3f*s,P(.47f,.32f,.19f),0,.28f);
            for(int k=0;k<3;k++){
                float w=(2.04f-.39f*k)*s;
                P tint=id?P(.12f+.07f*k,.41f+.085f*k,.21f):P(.12f+.09f*k,.41f+.11f*k,.49f+.11f*k);
                ridge(foot+u*(.21f*s*k),v,w,w*.91f,(.7f+.84f*k)*s,(id?1.5f:1.94f)*s,tint,1,.16f);
            }
        }else if(id==2){
            for(int j=0;j<4;j++){
                V at=p+v*(1.23f*s)+u*(s*(.58f*j-.7f));
                ridge(at,v,.23f*s,.32f*s,.06f,.49f*s,j%2?P(1,.24f,.18f):P(1,.85f,.33f),1);
            }
        }else if(id==3){
            ridge(p,u,.55f*s,.76f*s,-.32f,2.55f*s,P(.64f,.76f,.53f),0,-.14f);
            ridge(p,u,.68f*s,.84f*s,1.98f*s,.38f*s,accent(id),1);
        }else ridge(p+v*s*.28f,u,.71f*s,.84f*s,-.32f,2.88f*s,stone*.78f,0,.45f);
    }
    void clearing(V p,V axis,int id){
        V n(-axis.y,axis.x);
        // Paired open banks leave the existing entrances and centre clear.
        const V edge[]={{-5.1f,2.03f},{-3.7f,3.6f},{-1.65f,4.28f},{1.21f,4.35f},{3.36f,3.55f},{5.6f,2.03f}};
        for(float sign:{-1.f,1.f}){
            auto& a=detail[0];
            for(int j=0;j<6;j++){
                V q=p+axis*edge[j].x*sign;
                a.pair(q,q+n*(edge[j].y*sign),-.025f,-4,glm::mix(P(.76f,.68f,.58f),accent(id),.17f),j!=0);
            }
            for(int j=1;j<5;j++){
                V q=p+axis*edge[j].x*sign;
                V at=q+n*(edge[j].y+.28f)*sign;
                ridge(at,axis,1.12f,.48f,-.28f,.61f,P(.59f,.56f,.47f));
                tuft(at+n*sign*.52f,id,.72f);
                if(j==2||j==4)ridge(at,axis,.22f,.31f,.19f,.52f,accent(id),1);
            }
        }
    }
    void court(V p,int teamId){
        const V wall[]={{-18,-9},{-10,-18},{7,-18},{15,-13},{18,-6},{18,9},{10,18},{-8,18},{-16,12},{-18,8},{-18,-9}};
        const P trim=team(teamId);
        for(float scale:{.29f,.82f,.97f}){
            auto& a=detail[1];
            for(int j=0;j<11;j++){
                V v=wall[j]*(teamId?-1.f:1.f);
                a.pair(p+v*scale,p+v*(scale-.026f),.045f,-3,trim*.76f,j>0);
            }
            for(int j=0;j<11;j++){
                V v=wall[j]*(teamId?-1.f:1.f);
                a.pair(p+v*(scale+.008f),p+v*scale,.047f,-3,P(.98f,.75f,.36f),j>0);
            }
        }
        for(int j:{0,1,2,7,8,9}){
            V q=p+wall[j]*(teamId?-1.f:1.f);
            V dir=glm::normalize(p-q);
            ridge(q,dir,1.4f,1.9f,-.31f,2.1f,P(.64f,.62f,.51f));
            ridge(q,dir,1.17f,1.5f,1.21f,1.38f,trim,1);
            ridge(q,dir,.33f,.46f,2.12f,1.22f,P(1,.77f,.36f),1);
        }
    }
    void finish(){
        detail[0].upload("paving");detail[1].upload("snow");detail[2].upload("ember");
        detail[0].mat.self_lit=.36f;detail[1].mat.self_lit=.48f;detail[2].mat.self_lit=.92f;
        detail[0].mat.gain=1.24f;detail[1].mat.gain=1.32f;
    }
};
