#include "pm_frontier.h"
#include "pm_session.h"
#include "game.h"
#include "world.h"
#include <glm/gtc/matrix_transform.hpp>
#include <stb_image.h>
#include <algorithm>
#include <cmath>
#include <iterator>
#include <string_view>


namespace PM {
using P=glm::vec3;
using M=glm::mat4;
static P xyz(V p,float h=0){return {p.x,h,-p.y};}
static P team(int k){return k==0?P(.14f,.96f,.9f):k==1?P(1,.45f,.09f):P(.7f,.85f,.39f);}
static float surveyYaw=0,surveyPitch=.72f;
void surveyCamera(float yaw,float pitch){surveyYaw=yaw;surveyPitch=pitch;}
bool scene(const Game& g,View& v){
    if(!g.moba)return false;
    auto& s=*g.moba;
    v.sky={.045f,.09f,.12f};v.ambient={.55f,.55f,.62f};v.sun=glm::normalize(P(-.5f,1,.4f));v.fog={};
    auto c=xyz(s.center);c.x+=s.shake*std::sin(s.match.tick*2.f);
    v.view=glm::lookAt(c+(s.inspection?52.f*P(std::sin(surveyYaw)*std::cos(surveyPitch),std::sin(surveyPitch),std::cos(surveyYaw)*std::cos(surveyPitch)):P(0,40,30)),c,P(0,1,0));
    v.proj=glm::ortho(-s.half,s.half,-.75f*s.half,.75f*s.half,.1f,115.f);
    for(auto& e:s.match.effects){
        if(v.lights.size()>=8||glm::distance(e.to,s.center)>35||e.source<0||
           e.source>=int(s.match.units.size())||!s.match.units[e.source].visible)continue;
        float t=1-e.remaining/std::max(.01f,e.duration);
        auto p=e.skill?e.to:glm::mix(e.from,e.to,t);
        v.lights.push_back({xyz(p,1.3f),team(s.match.units[e.source].team)*3.f,3.f+std::min(e.radius,6.f)});
    }
    if(s.ui.pendingCast>=0&&s.ui.screen==3){
        auto aim=s.center+(s.mouse-V(320,240))*V(1,-1.25f)*(s.half/320.f);
        v.lights.insert(v.lights.begin(),{xyz(aim,.8f),team(0)*3.f,4.f});
        if(v.lights.size()>8)v.lights.resize(8);
    }
    return true;
}
struct Surface {
    Mesh mesh{};
    Material mat{};
    std::vector<Vertex> vertices;
    std::vector<uint32_t> faces;
    void pair(V a,V b,float height,float dist,P tint,bool connect){
        uint32_t i=uint32_t(vertices.size());
        for(auto p:{a,b}){
            Vertex v{};v.pos=xyz(p,height);v.nrm={0,1,0};
            v.uv=dist<0?p/(-dist):V(p==a?0.f:1.f,dist*.25f);
            for(int j=0;j<3;j++)v.col[j]=uint8_t(255*std::min(1.f,tint[j]));
            vertices.push_back(v);
        }
        if(connect)faces.insert(faces.end(),{i-2,i-1,i,i,i-1,i+1});
    }
    void upload(const char* name){
        if(mesh.count)mesh_free(mesh);
        mesh={};
        if(!mat.tex){
            int w,h,c;
            auto data=stbi_load(res_path(root+name+".png").c_str(),&w,&h,&c,4);
            if(data){
                mat.tex=texture_create(data,w,h);stbi_image_free(data);
                glBindTexture(GL_TEXTURE_2D,mat.tex);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,0x8370);
                glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,0x8370);
            }
            mat.self_lit=.27f;
        }
        if(!faces.empty())mesh=mesh_create(vertices,faces);
        vertices.clear();faces.clear();
    }
};
#include "pm_landscape.inl"
#include "pm_districts.inl"
#include "pm_frontier_scene.inl"
struct Ground : Landscape, Districts {
    Surface land[7],roads,trails[5],pond,brook;
    Surface laneStone[5];
    Surface borders[5][5];
    int size=0,seed=0;
    V anchor{-999,-999};
    void rebuild(const Match& m,V center){
        if(size==m.n&&seed==m.seed&&glm::distance(center,anchor)<12)return;
        anchor=center;size=m.n;seed=m.seed;
        int r=int(m.lanes.front().path.size()/2);
        float stride=(m.base[1].x-m.base[0].x)*.70710678f/r;
        int mid=r+int((center.x+center.y-m.side)*.70710678f/stride);
        int span=int(70/stride)+3;
        int lo=std::max(0,mid-span),hi=std::min(2*r,mid+span);
        P tint[]={{.75f,.9f,1},{.47f,.83f,.47f},{1,.87f,.52f},{.38f,.86f,.96f},{.88f,.46f,.34f}};
        auto boundary=[&](V p){
            int j=std::clamp(r+int(std::round((p.x+p.y-m.side)*.70710678f/stride)),0,2*r);
            float d[5]={1e8f,1e8f,1e8f,1e8f,1e8f};
            for(auto& l:m.lanes){
                d[l.region]=std::min(d[l.region],glm::distance(l.path[j],p));
            }
            int a=0,b=1;
            if(d[b]<d[a])std::swap(a,b);
            for(int k=2;k<5;k++){
                if(d[k]<d[a])b=a,a=k;
                else if(d[k]<d[b])b=k;
            }
            return P(float(a),float(b),std::max(0.f,.5f-(d[b]-d[a])/32.f));
        };
        auto region=[&](V p){return int(boundary(p).x);};
        prepare();
        pieces.clear();
        // Runtime landmarks are fixed to the actual crossing of every lane.
        // Keep the approach clear of the smaller procedural verge clusters.
        auto atCrossing=[&](V p){
            if(std::abs(p.x+p.y-m.side)>43.f)return false;
            for(auto& l:m.lanes){
                V d=glm::abs(l.path[r]-p);
                if(glm::dot(d,d)<219.f)return true;
            }
            return false;
        };
        int x0=int(center.x/4)*4,y0=int(center.y/4)*4;
        for(int y=y0-64;y<y0+64;y+=4)for(int x=x0-64;x<x0+64;x+=4){
            V a(x,y),b(x,y+4);
            P area=boundary(a+V(2));
            int id=int(area.x),other=int(area.y);
            auto edge=[&](V p){return (p.x+p.y-m.side)*.7071f+1.25f*std::sin((p.x-p.y)*.34f);};
            auto height=[&](V p){return -.18f+.11f*std::sin(p.x*.33f)*std::sin(p.y*.62f)-.28f*std::max(0.f,1.f-std::abs(edge(p))*.12f);};
            P colour=glm::mix(tint[id],P(1),.76f);
            auto& strip=area.z>0?borders[id][other]:land[id];
            strip.pair(a,b,height(a),-13,colour,false);
            strip.vertices.back().pos.y=height(b);
            a.x+=4;b.x+=4;
            strip.pair(a,b,height(a),-13,colour,true);
            strip.vertices.back().pos.y=height(b);
            for(size_t k=strip.vertices.size()-4;k<strip.vertices.size();++k){
                auto& v=strip.vertices[k];
                V point(v.pos.x,-v.pos.z);
                P shade=sample(point,m.side);
                if(area.z>0){
                    auto mix=boundary(point);
                    v.uv2.x=int(mix.x)==id?mix.z:1.f-mix.z;
                    colour=glm::mix(glm::mix(tint[id],tint[other],v.uv2.x),P(1),.76f);
                }
                for(int c=0;c<3;c++)v.col[c]=uint8_t(255*colour[c]*(.74f+.26f*shade[c]));
            }
            V p=V(x+2,y+2)+V(noise(x,y),noise(y,x+12)) * 1.45f;
            if(std::abs(edge(p))>4.15f&&!atCrossing(p)&&glm::distance(p,m.base[0])>21&&glm::distance(p,m.base[1])>21){
                int j=std::clamp(r+int(std::round((p.x+p.y-m.side)*.70710678f/stride)),0,2*r);
                float dist=100;
                for(auto& l:m.lanes)dist=std::min(dist,glm::distance(l.path[j],p));
                for(auto& tr:m.trails)if(std::abs(p.x+p.y-tr.a.x-tr.a.y)<10){
                    V d=tr.b-tr.a;
                    dist=std::min({dist,glm::distance(p,tr.a+d*std::clamp(glm::dot(p-tr.a,d)/glm::dot(d,d),0.f,1.f)),glm::distance(p,tr.center)-6.f});
                }
                float pick=noise(y+17,x-3);
                float spin=noise(x+33,y+7)*3.14f;
                float size=.77f+.33f*noise(y+91,x-13);
                if(dist>6.4f&&pick>(id==1?-.9f:-.63f)){
                    float roll=noise(y+52,x+11);
                    stand(p,id,size,spin,roll,dist>8);
                    if(roll>.4f)stand(p+V(-1.65f,.96f),id,size*.69f,-spin,roll-.34f,false);
                }else if(dist>4.3f&&pick>-.6f)
                    put(herbs(id),p,spin,size*.94f);
            }
        }
        int bend=int((center.x-center.y)*.70710678f);
        if(std::abs(center.x+center.y-m.side)<105){
            auto bank=[&](float t,float sign){
                float swing=.61f*std::sin(t*.43f)+.33f*std::cos(t*.86f);
                float width=3.81f+.35f*std::sin(t*.57f);
                return V(.5f*m.side)+.70710678f*(V(t,-t)+V(swing+sign*width));
            };
            for(int j=bend-68;j<bend+68;j++){
                V a=bank(j,-1),b=bank(j,1),c=bank(j+1,-1),d=bank(j+1,1);
                int id=region(a);
                // Surveyed stream runs below the valley bridge and the highland
                // falls. The woodland and forge cross on natural ground.
                if(id!=2){
                    bool pool=false;
                    for(auto& lane:m.lanes)if(id==0&&lane.region==0){
                        V delta=a-lane.path[r];
                        float bankDist=(delta.x-delta.y)*.70710678f;
                        if(bankDist< -3.01f&&bankDist> -10.75f){pool=true;break;}
                    }
                    if(!pool)continue;
                }
                Surface& stream=id==0?pond:brook;
                stream.pair(a,b,-.092f,-8,P(1),false);
                stream.pair(c,d,-.092f,-8,P(1),true);
                for(int sign:{-1,1}){
                    V e=bank(j,sign),f=bank(j+1,sign);
                    auto rim=[&](V p,int sample,bool next){
                        land[6].pair(p,p+V(sign*(.44f+.18f*std::sin(sample*.84f))),-.094f,-6,P(.5f,.63f,.49f),next);
                        land[6].vertices.back().pos.y=.015f;
                    };
                    rim(e,j,false);rim(f,j+1,true);
                    bool clear=true;
                    for(auto& l:m.lanes)if(glm::distance(e,l.path[r])<8){clear=false;break;}
                    if(clear&&j%3==0&&!atCrossing(e))put(herbs(id),e+V(sign*.7f),j*.3f,.79f);
                }
            }
        }
        for(auto home:m.base)if(glm::distance(home,center)<72){
            court(home,home==m.base[0]?0:1);capital(home,home==m.base[0]?0:1);
            for(int j=-19;j<=19;j++){
                float extent=18.5f-std::max(0,std::abs(j)-10)*.92f+.4f*std::cos(j*1.4f);
                roads.pair(home+V(j,-extent),home+V(j,extent),.006f,-6,P(.91f,.96f,.96f),j!=-19);
            }
        }
        for(auto& l:m.lanes){
            int lane=int(&l-m.lanes.data());
            if(glm::distance(center,l.path[r])<74)
                site(l.path[r],glm::normalize(l.path[r+1]-l.path[r-1]),l.region,lane);
            bool prev=false,priorFan=false;
            for(int i=lo;i<=hi;i++){
                V a=l.path[i];
                if(glm::distance(a,center)>65){prev=false;continue;}
                V dir=glm::normalize(l.path[std::min(2*r,i+1)]-l.path[std::max(0,i-1)]);
                V edge=V(-dir.y,dir.x)*2.f;
                bool fan=std::min(l.dist[i],l.length-l.dist[i])<std::max(22.f,m.lanes.size()*4.f);
                // All routes share the city paving until the approach splits.
                auto tread=[&](bool shared,bool connect){
                    auto& target=shared?roads:laneStone[l.region];
                    const float apron[]={1.36f,1.78f,1.18f,1.34f,2.04f};
                    // Keep pathfinding on the 4 m playable core. The painted
                    // shoulder extends to the adjoining grass or masonry.
                    V border=edge*(shared?1.f:apron[l.region]);
                    target.pair(a+border,a-border,.026f+.0002f*lane,shared?-6.f:l.dist[i],shared?P(.91f,.96f,.96f):P(1),connect);
                };
                if(prev&&fan!=priorFan)tread(priorFan,true);
                tread(fan,prev&&priorFan==fan);
                priorFan=fan;
                if(!fan&&std::abs(i-r)>5){
                    float shoulder=(l.region==4?2.06f:l.region==1?1.93f:1.56f)+.11f*std::sin(i*.74f)+.075f*std::sin(i*.27f);
                    const P edgeTint[]={{.46f,.62f,.49f},{.36f,.61f,.34f},{.72f,.76f,.46f},{.44f,.75f,.73f},{.29f,.21f,.29f}};
                    if(l.region!=3)land[6].pair(a+edge*shoulder,a-edge*shoulder,-.012f,-6,edgeTint[l.region],prev&&std::abs(i-1-r)>5&&land[6].vertices.size()>=2&&glm::distance(land[6].vertices.back().pos,xyz(a-edge*shoulder))<4.f);
                    if(!atCrossing(a)&&!atCrossing(a+edge*3.f)&&!atCrossing(a-edge*3.f)){
                        float yaw=std::atan2(dir.y,dir.x);
                        int offset=i+13*lane;
                        float sign=offset%2?1.f:-1.f;
                        bool junction=false;
                        for(const auto& t:m.trails)if((t.lane==lane||t.lane+1==lane)&&std::abs(t.center.x+t.center.y-a.x-a.y)<13){junction=true;break;}
                        if(!junction){
                            if(offset%3==0)put(herbs(l.region),a+edge*(sign*1.94f),yaw+.44f*noise(i,43),.58f+.14f*noise(i,72));
                            if(offset%31==5||offset%31==6)put(lamp(l.region),a+edge*(sign*1.63f),yaw,.75f);
                            if(offset%53==8)waystation(a+edge*(sign*4.f),dir*sign,l.region,offset);
                            if(offset%11==3&&l.region==2)put("wheat",a+edge*(sign*2.7f),yaw,1.f);
                            if(offset%11==3&&l.region==0)put("escarpment",a+edge*(sign*3.54f),yaw,.68f);
                            if(offset%7==2)put(strata(l.region),a+edge*(sign*2.66f),yaw,.63f);
                        }
                    }
                }
                prev=true;
            }
        }
        for(auto& t:m.trails){
            V e=glm::normalize(t.b-t.a);V off=2.f*V(-e.y,e.x);
            if(glm::distance(t.center,center)<70){
                int id=region(t.center);
                clearing(t.center,e,id);camp(t.center,e,id,t.lane);
            }
            int trailRegion=region(t.center);
            int n=int(std::ceil(glm::distance(t.a,t.b)/2.f));
            bool prev=false;
            for(int i=0;i<=n;i++){
                auto p=glm::mix(t.a,t.b,i/float(n));
                if(glm::distance(center,p)>65){prev=false;continue;}
                if(i>2&&i<n-2&&glm::distance(p,t.center)>12&&i%3==1){
                    float sign=i%2?1.f:-1.f;
                    put(herbs(region(p)),p+off*(1.82f*sign),i*.13f,.9f);
                    if(i%4==0)put(lamp(region(p)),p-off*1.57f,i*.11f,.7f);
                }
                float w=.72f+.07f*std::sin(.72f*i+t.lane)+.05f*std::cos(i*.37f);
                V verge=off*w;
                trails[trailRegion].pair(p+verge,p-verge,0,glm::distance(t.a,p),P(.84f,.88f,.86f),prev);
                if(i%4==1&&i>2&&i<n-2&&glm::distance(p,t.center)>7){
                    put(herbs(trailRegion),p+off*(i%8==1?-1.f:1.f),i*.73f,.77f);
                }
                prev=true;
            }
        }
        for(size_t i=0;i<m.cover.size();i++){
            V p=m.cover[i].pos;
            if(glm::distance(p,center)<72){
                int id=region(p);
                put(i%2?strata(id):mainProp(id),p,.69f*i,i%2?.74f:.93f);
            }
        }
        shadeLand(x0,y0);
        pond.upload("regions/soil-6");brook.upload("regions/soil-7");
        pond.mat.gain=1.46f;brook.mat.gain=1.35f;
        const char* tile[]={"regions/soil-0","regions/soil-1","regions/soil-2","regions/soil-3","regions/soil-4","ember","bank"};
        for(int i=0;i<7;i++){land[i].upload(tile[i]);land[i].mat.self_lit=i==5?.92f:.35f;}
        const float exposure[]={1.43f,1.42f,1.34f,1.56f,1.41f};
        for(int i=0;i<5;i++)land[i].mat.gain=exposure[i];
        for(int i=0;i<5;i++)for(int j=0;j<5;j++){
            auto& a=borders[i][j];
            if(a.vertices.empty()&&!a.mesh.count)continue;
            a.mat=land[i].mat;a.mat.blend_tex=land[j].mat.tex;a.mat.blend_strength=1;
            a.upload(tile[i]);
        }
        roads.upload("regions/soil-5");roads.mat.gain=1.31f;finish();
        for(int i=0;i<5;++i){
            auto name="regions/road-"+std::to_string(i+1);
            laneStone[i].upload(name.c_str());
            trails[i].upload(i==2?"regions/soil-2":name.c_str());
            trails[i].mat.self_lit=.73f;
            laneStone[i].mat.self_lit=.94f;
            const float light[]={1.08f,.89f,.94f,.98f,1.29f};
            laneStone[i].mat.gain=light[i];
        }
    }
    // Sample soft contact lighting at shared world vertices so neighbouring
    // terrain batches meet at the same shade regardless of camera location.
    void shadeLand(int x0,int y0){
        const int side=129;
        std::vector<float> occlusion(side*side);
        for(auto& obj:pieces){
            std::string_view name(obj.id);
            bool high=name=="oak"||name=="fir"||name=="orchard"||name=="kiln"||name=="mill"||name=="falls";
            if(name.substr(0,4)=="span")continue;
            float radius=(high?3.9f:2.15f)*obj.scale;
            V at=obj.p-V(x0-64,y0-64)+V(.46f,.34f)*radius*.5f;
            for(int y=std::max(0,int(at.y-radius));y<side&&y<at.y+radius;y++)
                for(int x=std::max(0,int(at.x-radius));x<side&&x<at.x+radius;x++){
                    V offset=at-V(x,y);
                    float amount=std::max(0.f,1.f-glm::dot(offset,offset)/(radius*radius));
                    float& v=occlusion[y*side+x];
                    v=std::max(v,amount*amount*(high?.61f:.52f));
                }
        }
        auto subdivide=[&](Surface& s){
            if(s.vertices.empty())return;
            std::vector<Vertex> original;
            original.swap(s.vertices);
            s.faces.clear();
            s.vertices.reserve(original.size()*25/4);
            s.faces.reserve(original.size()*24);
            for(size_t i=0;i<original.size();i+=4){
                for(int x=0;x<=4;x++)for(int y=0;y<=4;y++){
                    auto& a=original[i];auto& b=original[i+1];auto& c=original[i+2];auto& d=original[i+3];
                    float u=x*.25f,v=y*.25f;
                    Vertex t=a;
                    t.pos=glm::mix(glm::mix(a.pos,b.pos,v),glm::mix(c.pos,d.pos,v),u);
                    t.uv=glm::mix(a.uv,d.uv,V(u,v));
                    t.uv2=glm::mix(glm::mix(a.uv2,b.uv2,v),glm::mix(c.uv2,d.uv2,v),u);
                    int ix=int(t.pos.x)-x0+64,iy=int(-t.pos.z)-y0+64;
                    float shade=1.f-.68f*occlusion[iy*side+ix];
                    for(int j=0;j<3;j++){
                        float f=(a.col[j]*(1-v)+b.col[j]*v)*(1-u)+(c.col[j]*(1-v)+d.col[j]*v)*u;
                        t.col[j]=uint8_t(f*shade);
                    }
                    uint32_t k=uint32_t(s.vertices.size());
                    s.vertices.push_back(t);
                    if(x&&y)s.faces.insert(s.faces.end(),{k-6,k-5,k-1,k-1,k-5,k});
                }
            }
        };
        // The water layer also stores river ribbons and uses a different grid.
        for(int i:{0,1,2,4})subdivide(land[i]);
        for(auto& row:borders)for(auto& s:row)subdivide(s);
    }
};
static void pose(const std::string& name,V p,float angle,float scale,const Match& m,const Unit* u=nullptr,float z=0,bool reduced=false){
    const auto* model=load_glb(root+(name=="K1"?"regions/sanctum.glb":"models/"+name+".glb"),nlohmann::json::object());
    if(!model)return;
    float flash=0,recoil=0;
    int hold=0;
    if(u)for(auto i=m.events.rbegin();i!=m.events.rend()&&m.tick-i->tick<=16;++i){
        if(i->type!="physical"&&i->type!="arcane"&&i->type!="pure")continue;
        int age=m.tick-i->tick;
        float weight=std::clamp(i->amount/std::max(1.f,u->maxHp)*7.f,.22f,1.f);
        if(i->target==u->id){
            flash=(.36f+.58f*weight)*std::max(0.f,1-age/6.f);
            recoil=weight*(reduced?.05f:.33f)*std::sin((age+1)*.38f)*std::exp(-.14f*age);
        }else if(i->source!=u->id)continue;
        if(!reduced)hold=std::min(age,weight>.52f?2:1);
        break;
    }
    float t=m.time-hold/60.f+(u?u->id*.13f:0);
    float walk=u&&u->moving?std::sin(t*11):0;
    static constexpr int contact[][4]={{14,10,12,42},{12,32,10,60},{10,8,6,36},{14,12,30,24},{15,30,12,48},{15,9,12,36}};
    int frame=u&&u->kind==Hero&&u->hero>=0&&u->hero<int(std::size(contact))&&
              u->action>0&&u->action<=4?contact[u->hero][u->action-1]:15;
    float cast=0;
    if(u&&u->action>=0&&u->action<=4){
        float delta=float(u->actionFrame-hold-frame);
        float recovery=u->action==4?20.f:u->kind==Heavy?18.f:u->action==3?9.f:13.f;
        float phase=std::min(1.f,std::abs(delta)/(delta<=0?float(frame):recovery));
        cast=delta<=0?(1-phase)*(1-phase):std::cos(phase*4.3f)*(1-phase)*(1-phase);
    }
    float lift=u&&u->kind<=Camp?std::abs(walk)*.074f+.016f*std::sin(t*4):0;
    M at=glm::scale(glm::rotate(glm::translate(M(1),xyz(p,lift+z)),angle,P(0,1,0)),P(scale));
    if(u&&!u->alive()){
        float fall=std::clamp(u->actionFrame/30.f,0.f,1.f);
        if(u->kind>=Outer){
            at=glm::rotate(at,fall*fall*.28f,P(0,0,1));
            at=glm::scale(at,P(1,1-.96f*fall*fall,1));
        }else at=glm::rotate(at,-std::min(1.f,fall*1.5f)*1.48f,P(1,0,0));
    }
    std::vector<M> world(model->nodes.size());
    for(int i=0;i<int(world.size());i++){
        auto& n=model->nodes[i];
        auto local=node_local(n);
        if(u&&u->kind<=Camp){
            auto& id=n.name;
            float swing=id=="ArmL"?walk*.54f-cast*.75f:id=="ArmR"?-walk*.54f-cast*1.65f:id=="LegL"?-walk*.6f:id=="LegR"?walk*.6f:id=="Body"?cast*.18f+(u->action==5?-.24f:0):0;
            local=glm::rotate(local,swing,P(1,0,0));
            if(id=="Body"){
                local=glm::rotate(local,-recoil,P(1,0,0));
                float impact=std::abs(recoil)*.41f;
                local=glm::scale(local,P(1+impact*.55f,1-impact,1+impact*.55f));
            }
            if(u->kind==Hero&&id=="ArmL"&&u->hero!=0)local=glm::rotate(local,cast*(u->hero==2?.28f:u->hero==5?.6f:1.15f),P(0,0,1));
            if(u->kind==Hero&&id=="Body"&&u->action==3)local=glm::rotate(local,cast*(u->hero==2?.53f:.2f),P(0,0,1));
            if(id=="Body"&&u->action==1)local=glm::rotate(local,cast*.73f,P(0,1,0));
            if(id=="Head")local=glm::rotate(local,.1f*std::sin(t*2),P(0,1,0));
        }
        world[i]=(n.parent<0?at:world[n.parent])*local;
        if(!n.visible||!n.mesh.count)continue;
        auto mat=n.mat;
        if(!u&&(name=="tree"||name=="rock"))mat.gain=.93f;
        if(u){
            mat.outline=u->id==0?.06f:u->kind==Hero?.012f:.007f;mat.outline_colour=u->id==0?P(1,.87f,.44f):team(u->team);
            mat.self_lit=.10f+flash*(reduced?.52f:.85f);
            mat.gain=1.55f+flash;
            if(u->kind==Inhibitor||(u->kind==Heavy&&u->superMinion)){
                mat.tint*=glm::mix(P(1),team(u->team),.76f);
                mat.self_lit+=.24f;
                mat.outline=.016f;
            }else if(u->kind>=Outer||u->kind==Melee||u->kind==Ranged||u->kind==Heavy){
                mat.tint*=glm::mix(P(1),team(u->team),.37f);
            }
            if(u->kind==Core){
                if(n.name=="Aether"){
                    mat.tint=P(1);mat.gain=1.41f+flash;mat.self_lit=.56f+flash;
                }else{
                    mat.tint=glm::mix(P(1),team(u->team),.5f);
                    mat.gain=1.23f+flash;
                }
            }
        }
        ps1_draw(n.mesh,mat,world[i]);
    }
}
void render(const Game& g,int revealUnit){
    auto& s=*g.moba;auto& m=s.match;
    if(m.lanes.empty()||s.ui.screen<3)return;
    if(m.n==120&&m.lanes.size()==35){
        static FrontierScene frontier;
        frontier.draw(s);
    }else{
        static Ground terrain;
        terrain.rebuild(m,s.center);
        for(auto& a:terrain.land)if(a.mesh.count)ps1_draw(a.mesh,a.mat,M(1));
        for(auto& row:terrain.borders)for(auto& a:row)if(a.mesh.count)ps1_draw(a.mesh,a.mat,M(1));
        for(auto a:{&terrain.pond,&terrain.brook,&terrain.roads})if(a->mesh.count)ps1_draw(a->mesh,a->mat,M(1));
        for(auto& a:terrain.trails)if(a.mesh.count)ps1_draw(a.mesh,a.mat,M(1));
        for(auto& a:terrain.laneStone)if(a.mesh.count)ps1_draw(a.mesh,a.mat,M(1));
        for(auto& a:terrain.detail)if(a.mesh.count)ps1_draw(a.mesh,a.mat,M(1));
        terrain.draw(s);
    }
    auto nearView=[&](V p){return glm::distance(s.center,p)<s.half*1.55f+6;};
    for(auto& e:m.effects){
        if(e.source<0||e.source>=int(m.units.size())||!m.units[e.source].visible)continue;
        auto& a=m.units[e.source];
        V d=e.to-e.from;float t=1-e.remaining/std::max(.01f,e.duration);
        V p=glm::mix(e.from,e.to,t);
        if(!nearView(p))continue;
        const char* id=a.kind==Ranged||a.hero==4?"shard":a.hero==3?"thorn":a.hero==2?"arrow":"bolt";
        if(!e.skill||e.radius<1){
            pose(id,p,std::atan2(d.x,-d.y),1,m,nullptr,1.1f+.3f*std::sin(t*3.14159f));
        }else if(a.kind==Hero){
            bool meteor=a.hero==1&&e.skill==4;
            if(meteor)pose("bolt",e.to,2.1f*t,2.2f,m,nullptr,8.f*(1-t*t)+.2f);
            V focus=e.to;
            float reach=0;
            switch(e.skill==5?-1:4*a.hero+e.skill-1){
            case -1:reach=1+t;break;
            case 0:case 20:focus=a.pos;reach=3;break;
            case 1:case 3:focus=a.pos;reach=5;break;
            case 6:case 23:focus=a.pos;reach=4;break;
            case 5:case 14:case 17:reach=3;break;
            case 7:case 19:reach=4;break;
            case 15:reach=5;break;
            case 11:
                for(int side:{-1,1})for(int j=0;j<=6;j++){
                    V at=a.pos+a.face*(2.f*j)+V(-a.face.y,a.face.x)*float(side);
                    pose(id,at,std::atan2(a.face.x,-a.face.y),.4f,m,nullptr,.16f);
                }
                continue;
            case 9:reach=7;break;
            default:continue;
            }
            for(int j=0;j<12;j++){
                if(a.team&&j%3==0)continue;
                float theta=j*.523599f;
                if(((e.skill==1&&a.hero==0)||(e.skill==4&&a.hero==5))&&glm::dot(V(std::sin(theta),-std::cos(theta)),a.face)<0)continue;
                pose(id,focus+V(std::sin(theta),-std::cos(theta))*reach,theta,.28f+.31f*t,m,nullptr,.18f);
            }
        }
    }
    for(auto it=m.events.rbegin();it!=m.events.rend()&&m.tick-it->tick<12;++it){
        if(it->type!="physical"&&it->type!="arcane"&&it->type!="pure")continue;
        if(!nearView(it->pos))continue;
        for(int j=0;j<6;j++){
            float t=(m.tick-it->tick-j%3)/10.f;
            if(t<0||t>=1)continue;
            float a=j*2.4f+it->tick*.65f;
            auto p=it->pos+V(std::sin(a),std::cos(a))*(.24f+t*(j%2?.85f:1.4f));
            pose(it->type=="arcane"?"shard":"bolt",p,-a,.46f*(1-t),m,nullptr,.68f+3*t-3.5f*t*t);
        }
    }
    for(int i:{0,1}){
        V home=m.base[i];if(!nearView(home))continue;
        float d=i?-1.f:1.f;
        pose("shop",home+V(-13,3)*d,1.57f*d,1,m);
        pose("spawn",home-V(10)*d,i?3.14f:0,1,m);
        pose("gate",home+V(2,-11)*d,i?0:3.14f,1,m);
    }
    for(auto& u:m.units){
        if((!u.alive()&&(u.action!=6||u.actionFrame>=30))||(!u.visible&&u.id!=revealUnit)||!nearView(u.pos))continue;
        if(u.action==0&&u.kind<Outer&&u.actionFrame>=12&&u.actionFrame<22){
            for(int j=0;j<4;j++){
                float f=(u.actionFrame-12-j)*.18f;
                if(f<0||f>1.4f)continue;
                float a=std::atan2(u.face.x,-u.face.y)+f-.7f;
                V p=u.pos+V(std::sin(a),-std::cos(a))*.86f;
                pose(u.hero==4?"shard":u.hero==3?"thorn":"bolt",p,a+1.57f,.48f-.1f*j,m,nullptr,1.18f-.35f*f);
            }
        }
        static const char* ids[]={"","M1","M2","M3","C1","T1","T2","K1","T2"};
        if(u.kind<Hero||u.kind>=int(std::size(ids)))continue;
        float scale=u.kind==Inhibitor?.62f:u.kind==Heavy&&u.superMinion?1.35f:1.f;
        pose(u.kind==Hero?"H"+std::to_string(u.hero+1):std::string(ids[u.kind]),u.pos,std::atan2(u.face.x,-u.face.y),scale,m,&u,0,s.ui.reduced);
    }
}
void render(const Game& g){render(g,-1);}
}
