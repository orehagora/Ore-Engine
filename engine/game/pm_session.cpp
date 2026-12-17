#include "pm_frontier.h"
#include "pm_session.h"
#include "game.h"
#include "shared.h"
#include "world.h"
#include "hud.h"
#include "library.h"
#include <SDL3/SDL_keyboard.h>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <iterator>
#include <stb_image_write.h>
#include <stb_image.h>

void quiet(Game&,GodotRng&);

namespace PM {
void surveyCamera(float,float);
void render(const Game&,int revealUnit);
bool frontierDrySweep(const Match&,V,V);
bool frontierGameplayRoutes(Match&);
namespace {
// Keep the gameplay anchor and shake impulse separate from the center used by the renderer.
struct SessionState : Session {
    V cameraAnchor{};
    float frontierShake=0;
};
SessionState& session(Game& g){return static_cast<SessionState&>(*g.moba);}
bool frontierCamera(const Session& s){return s.match.n==120&&!s.inspection;}
float cameraInset(const Session& s){return s.follow?.45f:4.f;}
void updateCamera(SessionState& s,V center){
    if(!frontierCamera(s)){s.center=center;return;}
    const float inset=cameraInset(s);
    s.cameraAnchor=Frontier::clampPoint(s.match,center,inset);
    const V shake(s.frontierShake*std::sin(s.match.tick*2.f),0.f);
    s.center=shake==V(0)?s.cameraAnchor:Frontier::clampPoint(s.match,s.cameraAnchor+shake,inset);
    // The scene, HUD and walk-plane aim all use this same effective center.
    s.shake=0;
}
float& cameraShake(SessionState& s){return frontierCamera(s)?s.frontierShake:s.shake;}
}
static const char* saveName="procedural_moba.json";
static void persist(Session& s,bool finished){
    auto& m=s.match;
    if(!finished&&s.savedAwards==m.awards.size())return;
    auto& profile=s.profile;
    if(finished){
        const auto& p=m.units[0];
        profile["losses"]=m.winner==1?profile.value("losses",0)+1:0;
        s.ui.offer=profile.value("losses",0)>=2;
        auto n=std::to_string(m.n);
        if(!m.winner){
            profile["seeds"][std::to_string(m.seed)]=true;
            if(profile["seeds"].size()>=3&&!profile["awards"].contains("Across the Valley"))m.awards.push_back("Across the Valley");
            auto& best=profile["records"][n];
            if(!m.assisted&&(!best.is_number()||m.time<best.get<float>())){
                best=m.time;m.awards.push_back("Unaided win");
            }
        }
        profile["matches"][s.matchId]={{"team",m.n},{"bots",2*m.n-1},{"seed",m.seed},{"winner",m.winner},
            {"seconds",m.time},{"assisted",m.assisted},{"hero",p.hero},{"kills",p.kills},{"deaths",p.deaths},
            {"assists",p.assists},{"gold",p.gold},{"waves",m.wave},{"camps",p.camps},{"towers",p.towers},
            {"coreDamage",p.coreDamage},{"items",p.items},{"awards",m.awards}};
    }
    for(auto& a:m.awards)if(a!="Unaided win"&&!profile["awards"].contains(a))profile["awards"][a]=s.matchId;
    if(write_atomic(user_file(saveName),profile.dump(2)))s.savedAwards=m.awards.size();
}
void attach(Game& g){
    if (!g.rec.value("procedural_moba",false)) return;
    auto state=std::make_shared<SessionState>();
    g.moba=state;
    auto& s=*state;
    s.ledger=read_json(res_path(root+"items.json"));
    s.profile=read_json(user_file(saveName));
    if(!s.profile.is_object())s.profile=nlohmann::json::object();
    s.ui.offer=s.profile.value("losses",0)>=2;
    s.title=g.rec.value("display_title",g.rec.value("prompt",g.rec.value("title","Procedural Moba")));
    g.fp=false;g.state="title";g.load_visible=false;g.want={};
}
static void cue(Game& g,const std::string& sound,float pan=0,float gain=1){
    const auto& u=g.moba->ui;
    if(g.sfx&&u.master&&u.effects&&gain>0)g.sfx("pm_"+sound+"#"+std::to_string(20*std::log10(u.master*u.effects*.0001f*gain))+","+std::to_string(std::clamp(pan,-1.f,1.f)));
}
static void page(Game& g,int id){
    auto& s=session(g);
    s.ui.screen=id;s.ui.elapsed=0;s.prior=id;s.held=-1;s.attackMove=false;
    s.ui.pendingItem=s.ui.pendingCast=-1;
    g.state=id<=2?"title":"play";
    if(id==8){
        Match fresh;
        if(!fresh.setup(s.ui.n,s.ui.seed,s.ui.hero,s.ledger,s.ui.lane)){
            page(g,1);cue(g,"deny");return;
        }
        s.match=std::move(fresh);s.follow=true;s.frontierShake=0;
        updateCamera(s,s.match.units.front().pos);
        s.match.coaching=s.match.assisted=s.ui.hints;s.ui.lastDeath=-200;s.ui.offer=false;
        s.ui.spectate=-1;s.ui.alertStart.fill(0);s.revision++;
        s.matchId=std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
        s.savedAwards=0;s.alertAt=0;s.loaded=0;
    }
    if(id==10||id==11)cue(g,id==10?"win":"loss");
    else if(id!=3)cue(g,"select");
}
static V point(const Session& s){
    return s.center+(s.mouse-V(320,240))*V(1,-1.25f)*(s.half/320.f);
}
static int pick(const Session& s,V at,bool friendOnly=false){
    float best=2.25f;
    int id=-1;
    for(auto& u:s.match.units){
        if(!u.alive()||!u.visible||(friendOnly?(u.team!=0||u.kind!=Hero):u.team==0))continue;
        float r=u.kind==Inhibitor?1.f:u.kind>=Outer?3.f:u.kind==Hero?1.f:.7f;
        float d=glm::distance(at,u.pos+V(0,r*.65f))/r;
        if(d<best){best=d;id=u.id;}
    }
    return id;
}
static int abilityTarget(const Session& s,V p,int k){
    return pick(s,p,s.match.units.front().hero==3&&k==1);
}
static void useItem(Session& s,int slot,V p){
    int effect=s.match.units.front().items[slot]-32;
    bool friendly=effect==40||effect==41||effect==45||effect==47||effect==48||effect==49;
    s.match.use(slot,p,pick(s,p,friendly));
}
void wheel(Game& g,int n){
    auto& s=session(g);
    if(s.ui.screen!=3)return;
    s.half=std::clamp(s.half-2*n,10.f,26.f);
    if(frontierCamera(s))updateCamera(s,s.cameraAnchor);
}
static void input(Game& g,int k,int scan,bool ctrl){
    auto& s=session(g);
    auto& u=s.ui;auto& m=s.match;
    bool consumed=u.input(m,s.ledger,k,int(s.mouse.x),int(s.mouse.y));
    if(u.exitRequested){u.exitRequested=false;page(g,1);return;}
    if(u.screen!=s.prior){page(g,u.screen);return;}
    if(consumed||u.screen!=3||m.units.empty())return;
    auto p=point(s);
    k=u.remap(k);
    if(k==-2){
        if(s.held>=0||u.pendingCast>=0||u.pendingItem>=0||s.attackMove){
            s.held=u.pendingCast=u.pendingItem=-1;s.attackMove=false;return;
        }
        int id=pick(s,p);
        if(id!=-1)m.attack(id);else m.move(p);
    }else if(k==-1){
        if(u.pendingItem>=0)useItem(s,u.pendingItem,p);
        else if(u.pendingCast>=0)m.cast(u.pendingCast,p,abilityTarget(s,p,u.pendingCast));
        else if(s.attackMove)m.move(p,true);
        else if(s.keys[SDL_SCANCODE_LALT]||s.keys[SDL_SCANCODE_RALT])m.ping(p);
        s.held=u.pendingCast=u.pendingItem=-1;s.attackMove=false;
    }else if(k==SDLK_A)s.attackMove=true;
    else if(k==SDLK_S)m.stop();
    else if(k==SDLK_B)m.recall();
    else if(k==SDLK_SPACE){
        s.follow=true;
        if(frontierCamera(s)){
            const int watched=u.spectate>=0&&u.spectate<m.n?u.spectate:0;
            updateCamera(s,m.units[watched].pos);
        }
    }
    else if(k>=SDLK_1&&k<=SDLK_6)useItem(s,k-SDLK_1,p);
    else {
        int keys[]={SDLK_Q,SDLK_W,SDLK_E,SDLK_R};
        for(int i=0;i<4;i++)if(keys[i]==k){
            if(ctrl)m.learn(i);
            else {s.held=scan;u.pendingCast=i;}
        }
    }
}
void pointer(Game& g,const ShmInput& in,bool focus,float dt){
    auto& s=session(g);
    auto last=s.mouse;s.mouse={in.mouse_x,in.mouse_y};
    if(!focus||g.ai){
        s.held=s.ui.pendingCast=s.ui.pendingItem=-1;s.button=in.mouse_buttons;
        for(int i=0;i<512;i++)s.keys[i]=in.keys[i]!=0;
        return;
    }
    auto& m=s.match;
    if(s.ui.screen==3){
        V delta{};
        if(in.mouse_buttons&2)delta=(last-s.mouse)*V(1,-1.25f)*s.half/320.f;
        else if(s.mouse.x>=0&&s.mouse.y>=0&&s.mouse.x<640&&s.mouse.y<480)
            delta=V(int(s.mouse.x>634)-int(s.mouse.x<5),int(s.mouse.y<5)-int(s.mouse.y>474))*dt*28.f;
        if(delta!=V(0)){
            s.follow=false;
            if(frontierCamera(s))updateCamera(s,s.cameraAnchor+delta);
            else s.center=glm::clamp(s.center+delta,V(0),V(m.side));
        }
    }
    for(int i=4;i<512;i++){
        if(in.keys[i]&&!s.keys[i])input(g,int(SDL_GetKeyFromScancode(SDL_Scancode(i),SDL_KMOD_NONE,false)),i,in.keys[SDL_SCANCODE_LCTRL]||in.keys[SDL_SCANCODE_RCTRL]);
        if(!in.keys[i]&&s.held==i){
            auto p=point(s);
            if(s.ui.screen==3&&s.ui.pendingCast>=0&&!m.cast(s.ui.pendingCast,p,abilityTarget(s,p,s.ui.pendingCast)))cue(g,"deny");
            s.held=s.ui.pendingCast=-1;
        }
        s.keys[i]=in.keys[i]!=0;
    }
    int pressed=in.mouse_buttons&~s.button;s.button=in.mouse_buttons;
    if(pressed&1)input(g,-1,0,false);
    if(pressed&4)input(g,-2,0,false);
    if(s.ui.inspect.x>=0){
        s.follow=false;updateCamera(s,s.ui.inspect);s.ui.inspect=V(-1);
    }
}
void tick(Game& g){
    auto& s=session(g);auto& u=s.ui;auto& m=s.match;
    g.accept=false;u.elapsed+=1.f/60;
    if(s.prior!=u.screen)page(g,u.screen);
    if(u.screen==8){
        static const char* names[]={"H1","H2","H3","H4","H5","H6","M1","M2","M3","C1","T1","T2","K1","tree","rock","shop","spawn","gate","bridge","arrow","bolt","shard","thorn"};
        const auto* model=load_glb(root+"models/"+names[s.loaded]+".glb",nlohmann::json::object());
        if(!model||model->nodes.empty()){page(g,1);cue(g,"deny");return;}
        if(++s.loaded==int(std::size(names)))page(g,3);
    }
    if(g.ai&&u.elapsed>1.8f){
        if(u.screen==1)page(g,2);
        else if(u.screen==2)page(g,8);
        else if(u.screen==10||u.screen==11)page(g,1);
        else if(u.screen!=3&&u.screen!=9)page(g,3);
    }
    if((u.screen!=3&&u.screen!=4&&u.screen!=5&&u.screen!=9)||m.units.empty())return;
    auto& shake=cameraShake(s);
    if(m.winner>=0){
        auto& core=m.units[m.core[1-m.winner]];
        shake*=.63f;
        if(frontierCamera(s))updateCamera(s,s.cameraAnchor);
        if(++core.actionFrame>=30)page(g,m.winner==0?10:11);
        return;
    }
    m.autoplay=g.ai;m.assisted|=g.ai;
    auto hp=m.units[0].hp;
    int wave=m.wave;
    m.step();
    const Unit& p=m.units[0];
    if(p.alive()&&p.moving&&!p.transit&&p.hero!=1&&m.tick%17==0)
        cue(g,"step"+std::to_string((m.tick/17+m.seed)%4),(p.pos.x-s.center.x)/s.half,.45f-glm::distance(p.pos,s.center)/36);
    if(p.hp<hp){shake=u.reduced?0.f:((hp-p.hp)>.09f*p.maxHp?.125f:.052f);cue(g,p.alive()?"hit":"kill");}
    for(auto i=m.events.rbegin();i!=m.events.rend()&&i->tick==m.tick;++i){
        if(i->type=="cast"&&i->source>=0&&i->source<int(m.units.size())&&m.units[i->source].visible)
            cue(g,"hero"+std::to_string(m.units[i->source].hero),(i->pos.x-s.center.x)/s.half,1-glm::distance(i->pos,s.center)/30);
        if(!i->source&&i->amount>0&&(i->type=="physical"||i->type=="arcane"||i->type=="pure"))
            cue(g,"hit",(i->pos.x-s.center.x)/s.half,.6f);
        if(i->type=="alert"&&i->tick>=s.alertAt){cue(g,"alert");s.alertAt=i->tick+120;}
        if(i->source==0&&(i->type=="level"||i->type=="buy"))cue(g,i->type);
    }
    if(wave!=m.wave)cue(g,"wave");
    shake*=.65f;
    if(u.reduced||shake<.012f)shake=0;
    if(!s.testing&&!g.ai)persist(s,m.winner>=0);
    if(m.winner>=0){
        s.follow=false;page(g,3);shake=u.reduced?0.f:.15f;
        updateCamera(s,m.base[1-m.winner]);
        m.units[m.core[1-m.winner]].actionFrame=0;return;
    }
    if(!p.alive()&&hp>0){u.offer=m.time-u.lastDeath<=180;u.lastDeath=m.time;}
    if(!p.alive()&&u.spectate<0&&(u.screen==3||hp>0))page(g,9);
    if(p.alive()&&(u.screen==9||u.spectate>=0)){u.spectate=-1;s.follow=true;page(g,3);}
    if(s.follow)updateCamera(s,m.units[u.spectate>=0&&u.spectate<m.n?u.spectate:0].pos);
    else if(frontierCamera(s))updateCamera(s,s.cameraAnchor);
    g.player.position={p.pos.x,0,-p.pos.y};
}
void hud(const Game& g,uint8_t* px,int w,int h){
    auto& s=*g.moba;
    if(s.ui.screen==3&&!s.inspection){
        static int tw,th;
        static auto bar=stbi_load(res_path(root+"ui/health.png").c_str(),&tw,&th,nullptr,4);
        if(bar)for(auto& a:s.match.units){
            if(a.id&&a.team==0&&a.hp>=a.maxHp)continue;
            if(!a.alive()||!a.visible||glm::distance(a.pos,s.center)>2*s.half)continue;
            int span=a.kind==Hero?32:a.kind>=Outer?48:18;
            int x=int(w*(.5f+(a.pos.x-s.center.x)/s.half*.5f))-span/2;
            int y=int(h*.5f-(a.pos.y-s.center.y)*w*.4f/s.half-(a.kind>=Outer?3.4f:a.kind==Hero?1.65f:1.2f)*w*.5f/s.half);
            if(x<0||y<1||x+span>=w||y+4>=h)continue;
            for(int i=0;i<span;i++)for(int j=0;j<4;j++){
                auto src=bar+4*((j*th/4)*tw+i*tw/span);
                auto dst=px+4*((h-y-j-1)*w+x+i);
                float k=i*a.maxHp<span*a.hp?1.f:.18f;
                for(int b=0;b<3;b++)dst[b]=uint8_t(src[b]*k);
                dst[3]=255;
            }
        }
    }
    s.ui.draw(s.match,s.ledger,reinterpret_cast<uint32_t*>(px),w,h,s.title);
}
}

namespace PM {
bool objectiveFixture(Match&,float);
bool towerProtectionFixture(Match&,int);
namespace {
bool nativeSetup(const Match& m){
    const int lanes=std::max(3,(2*m.n+9)/7), extent=std::max(200,76*(lanes-1));
    const int junglers=std::min(m.n-lanes,3*(lanes-1)/2);
    const bool frontier=m.n==120;
    if(int(m.lanes.size())!=lanes||int(m.trails.size())!=2*(lanes-1)||
       int(m.units.size())!=2*m.n+2+(frontier?6:4)*lanes+2*(lanes-1))return false;
    auto actorAt=[&](int id,Kind kind,int team,V position){
        return id>=0&&id<int(m.units.size())&&m.units[id].kind==kind&&m.units[id].team==team&&
               glm::distance(m.units[id].pos,position)<.05f;
    };
    for(int team:{0,1}){
        if(!actorAt(m.core[team],Core,team,m.base[team]))return false;
        int jungleSeats=0;
        for(int seat=0;seat<m.n;++seat){
            const int id=team*m.n+seat;
            const float theta=2.399963f*seat;
            const float spread=seat?1.7f+3.15f*std::sqrt(float(seat)/m.n):0.f;
            const V home=m.base[team]+(V(-10.f)+V(std::cos(theta),std::sin(theta))*spread)*(team?-1.f:1.f);
            if(!actorAt(id,Hero,team,home))return false;
            jungleSeats+=m.units[id].jungle>=0;
        }
        if(jungleSeats!=junglers)return false;
    }
    for(int i=0;i<lanes;++i){
        const auto& lane=m.lanes[i];
        if(int(lane.path.size())!=2*extent+1||lane.dist.size()!=lane.path.size()||
           glm::distance(lane.path.front(),m.base[0])>=.025f||
           glm::distance(lane.path.back(),m.base[1])>=.025f||
           lane.assigned!=1+(i<m.n-junglers-lanes))return false;
        for(int team:{0,1}){
            for(bool outer:{false,true}){
                int station=int(extent*(outer?.69:.39));
                if(team)station=2*extent-station;
                const V forward=glm::normalize(lane.path[station+1]-lane.path[station-1])*(team?-1.f:1.f);
                const V position=lane.path[station]+4.5f*V(-forward.y,forward.x);
                const int tower=outer?lane.outer[team]:lane.inner[team];
                if(!actorAt(tower,outer?Outer:Inner,team,position)||m.units[tower].lane!=i||
                   m.units[tower].progress!=lane.dist[station])return false;
            }
            const float station=14.f+6.f*(i%4);
            if(frontier){
                if(!actorAt(lane.inhibitor[team],Inhibitor,team,lane.at(team?lane.length-station:station)))return false;
            }else if(lane.inhibitor[team]!=-1)return false;
        }
    }
    for(int i=0;i<int(m.trails.size());++i){
        const auto& trail=m.trails[i];
        const int gap=i/2;
        const int station=extent+(i%2?1:-1)*int(std::nearbyint(extent*(.17+.39*((gap*13LL+m.seed)%19)/18)));
        if(trail.lane!=gap||trail.a!=m.lanes[gap].path[station]||
           trail.b!=m.lanes[gap+1].path[station]||trail.center!=(trail.a+trail.b)*.5f||
           !actorAt(trail.camp,Camp,2,trail.center))return false;
    }
    return true;
}
bool nativeFirstWave(Match& m){
    m.tick=1799;
    m.step();
    std::vector<std::array<int,2>> melee(m.lanes.size()),ranged(m.lanes.size());
    for(const auto& unit:m.units){
        if(unit.kind!=Melee&&unit.kind!=Ranged&&unit.kind!=Heavy)continue;
        if(unit.lane<0||unit.lane>=int(m.lanes.size())||unit.team<0||unit.team>1||
           unit.kind==Heavy||unit.superMinion)return false;
        const auto& lane=m.lanes[unit.lane];
        const float station=unit.team?lane.length-12.f:12.f;
        if(std::abs(unit.progress-station)>.2f||glm::distance(unit.pos,lane.at(station))>.2f)return false;
        ++(unit.kind==Melee?melee:ranged)[unit.lane][unit.team];
    }
    for(size_t i=0;i<m.lanes.size();++i)
        if(melee[i]!=std::array<int,2>{3,3}||ranged[i]!=std::array<int,2>{1,1})return false;
    return m.wave==1;
}
}
int checks(const std::string& dir,int requested){
    const bool individualInspect=requested==10003;
    const bool inspect=requested==10001||individualInspect;
    const bool frontierInspect=requested==10002;
    const bool battle120=requested==120;
    if(inspect||frontierInspect)requested=120;
    std::filesystem::create_directories(dir);
    Game g;GodotRng rng(742);quiet(g,rng);g.ready();g.ai=false;
    ShmInput in{};g.keys=in.keys;
    auto rec=read_json(res_path(root+"record.json"));
    if(Lib::ROOT==Lib::HOME)return 2;
    if(!inspect&&!frontierInspect){
        auto library=Lib::read(Lib::PROMPTS,Json::object());
        library["game"]["procedural moba"]=Json::parse(rec.dump());
        Lib::write(Lib::PROMPTS,library);
        for(auto title:{"Mega moba","procedural dota","super LoL","Procedural Moba"}){
            auto selected=Lib::resolve("game",title,true);
            rec=nlohmann::json::parse(selected["rec"].dump());
            if(!rec.is_object()||!rec.value("procedural_moba",false)||rec.value("display_title",rec.value("prompt",""))!=title){
                std::printf("FAIL lookup %s\n",title);return 2;
            }
            std::printf("Loaded %s from scratch game prompts\n",title);
        }
    }
    g.load_record(Game::prepare(rec));
    if(!g.moba)return 2;
    auto& s=session(g);auto& u=s.ui;auto& m=s.match;
    s.testing=true;
    int fails=0;
    auto check=[&](bool ok,const std::string& why){if(!ok){++fails;std::printf("FAIL %s\n",why.c_str());}};
    constexpr int w=640,h=480;
    auto target=target_create(w,h);
    auto finishSurvey=[&](int result){
        glBindFramebuffer(GL_FRAMEBUFFER,0);
        glDeleteFramebuffers(1,&target.fbo);
        glDeleteRenderbuffers(1,&target.depth);
        glDeleteTextures(1,&target.tex);
        std::printf("RESULT %s\n",result?"FAIL":"PASS");
        return result;
    };
    std::vector<uint8_t> px(w*h*4);
    auto readFrame=[&](int revealUnit=-1){
        glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);glViewport(0,0,w,h);
        View v;v.w=w;v.h=h;scene(g,v);ps1_begin(v);render(g,revealUnit);ps1_end();
        glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
    };
    auto shot=[&](std::string name,bool clean=false,int revealUnit=-1){
        readFrame(revealUnit);
        for(size_t i=3;i<px.size();i+=4)px[i]=255;
        if(!requested&&!clean){
            auto raw=px;
            std::vector<uint8_t> hd;
            hud_present(g,raw.data(),game_resolution,full_hd,hd,V(-1));
            std::filesystem::create_directories(dir+"/hd");
            stbi_flip_vertically_on_write(1);
            check(stbi_write_png((dir+"/hd/"+name+".png").c_str(),1920,1080,4,hd.data(),1920*4)!=0,name+" HD");
        }
        if(!clean)hud_draw(g,px.data(),w,h);
        stbi_flip_vertically_on_write(1);
        const bool written=stbi_write_png((dir+"/"+name+".png").c_str(),w,h,4,px.data(),w*4)!=0;
        check(written,name);
        return written;
    };
    auto key=[&](int k){input(g,k,0,false);};
    if(!requested){
        for(int team:{5,33,200}){
            u.n=team;u.lane=std::max(3,(2*team+9)/7)/2;shot("lobby-"+std::to_string(team));
        }
        u.n=120;u.lane=17;
        for(int n:{5,10,33,100,101,120,200}){
            Match test;
            check(test.setup(n,742,0,s.ledger),std::to_string(n)+" "+test.message);
            if(test.units.empty())return 2;
            int count=std::max(3,(2*n+9)/7);
            check(test.lanes.size()==size_t(count)&&int(test.trails.size())==2*(count-1),"scale");
            for(auto& l:test.lanes)check(glm::distance(l.path.front(),test.base[0])<.025f&&glm::distance(l.path.back(),test.base[1])<.025f&&l.assigned<=2,"route");
            std::printf("team=%d seed=742 lanes=%d jungle=%d side=%.1f\n",n,count,count-1,test.side);
            for(float jitter:{-.42f,.0f,.42f}){
                auto pos=test.base[0]-V(10);
                test.units[0].pos=pos+V(jitter,-jitter);
                check(test.atShop()&&test.buy(0)&&test.sell(0),"spawn shop jitter");
                check(test.dispatch(count-1),"dispatch");
                test.move(pos+V(3,1));check(test.units[0].dispatch==0,"cancel dispatch");
            }
        }
        for(int hero=0;hero<6;hero++)for(int k=0;k<4;k++){
            Match probe;
            if(!probe.setup(5,742,hero,s.ledger,1))return 2;
            auto& actor=probe.units.front();actor.level=18;
            check(probe.learn(k),"learn");
            check(probe.cast(k,actor.pos+V(1),-1),"cast "+std::to_string(hero)+" / "+std::to_string(k));
            probe.update(1.25f);
            check(actor.cd[k]>0,"cooldown");
        }
    }else {
        bool guided=requested<0;
        requested=std::abs(requested);
        u.n=requested;u.lane=std::max(3,(2*requested+9)/7)/2;
        if(guided){key(SDLK_H);check(u.hints,"guided selection");}
    }
    if(inspect||frontierInspect)u.seed=742;
    if(!inspect)shot("01-setup");
    key(SDLK_RETURN);
    check(u.screen==2,"hero selection");
    if(!inspect)shot("02-heroes");
    key(SDLK_RETURN);
    if(u.screen!=8||m.units.empty())return 2;
    if(!inspect)shot("08-loading");
    for(int i=0;i<95;i++)g.physics(1.f/60);
    auto countKind=[&](Kind kind){
        return std::count_if(m.units.begin(),m.units.end(),[&](const Unit& unit){return unit.kind==kind;});
    };
    auto validUnit=[&](int id,Kind kind){
        return id>=0&&id<int(m.units.size())&&m.units[id].kind==kind;
    };
    if(m.n==120||battle120){
        const auto heroes=countKind(Hero),outer=countKind(Outer),inner=countKind(Inner);
        const auto inhibitors=countKind(Inhibitor),camps=countKind(Camp),bases=countKind(Core);
        std::printf("120v120 setup heroes=%d towers=%d inhibitors=%d camps=%d bases=%d lanes=%zu\n",
                    int(heroes),int(outer+inner),int(inhibitors),int(camps),int(bases),m.lanes.size());
        check(heroes==240&&outer==70&&inner==70&&inhibitors==70&&camps==68&&bases==2&&
              m.lanes.size()==35&&m.trails.size()==68,"120v120 actor and route counts");
        for(size_t i=0;i<m.lanes.size();++i){
            const auto& lane=m.lanes[i];
            check(!lane.path.empty()&&glm::distance(lane.path.front(),m.base[0])<.025f&&
                  glm::distance(lane.path.back(),m.base[1])<.025f,"120v120 shared lane endpoints");
            for(int team:{0,1}){
                auto onLane=[&](int id,Kind kind){
                    return validUnit(id,kind)&&m.units[id].team==team&&m.units[id].lane==int(i);
                };
                check(onLane(lane.outer[team],Outer)&&onLane(lane.inner[team],Inner)&&
                      onLane(lane.inhibitor[team],Inhibitor),"120v120 lane structures");
            }
        }
        if(!validUnit(m.core[0],Core)||!validUnit(m.core[1],Core))return 2;
    }
    if(battle120){
        for(int team:{0,1}){
            Match probe;
            const bool ready=probe.setup(120,742,0,s.ledger,17);
            check(ready&&inhibitorFixture(probe,team),"inhibitor protection, destruction and wave isolation for team "+std::to_string(team));
        }
    }
    if(inspect){
        auto capture=[&]{
            if(u.screen!=3||m.n!=120||m.seed!=742||fails){
                std::printf("FAIL inspection match entry\n");return 2;
            }
            s.follow=false;
            s.shake=0;
            s.frontierShake=0;

            auto sites=nlohmann::json::array();
            auto site=[&](const char* kind,int lane,int team,V pos){
                const int id=int(sites.size());
                sites.push_back({{"id",id},{"kind",kind},{"lane",lane},{"team",team},{"x",pos.x},{"y",pos.y}});
            };
            int towers=0,inhibitors=0,bridges=0,camps=0,bases=0;
            for(const auto& unit:m.units){
                if(unit.kind==Outer||unit.kind==Inner){
                    site("tower",unit.lane+1,unit.team,unit.pos);++towers;
                }else if(unit.kind==Inhibitor){
                    site("inhibitor",unit.lane+1,unit.team,unit.pos);++inhibitors;
                }
            }
            for(const auto& lane:m.lanes){
                if(lane.path.empty())return 2;
                site("bridge",++bridges,2,lane.path[lane.path.size()/2]);
            }
            for(const auto& trail:m.trails)if(validUnit(trail.camp,Camp)){
                site("camp",trail.lane+1,m.units[trail.camp].team,trail.center);++camps;
            }
            for(int team:{0,1})if(validUnit(m.core[team],Core)){
                site("base",0,team,m.base[team]);++bases;
            }
            if(towers!=140||inhibitors!=70||bridges!=35||camps!=68||bases!=2)return 2;

            const int firstLane=towers+inhibitors, firstCamp=firstLane+bridges, endCamp=firstCamp+camps;
            auto locationOf=[&](int id){
                const auto& location=sites[id];
                return V(location.at("x").get<float>(),location.at("y").get<float>());
            };
            auto writeJson=[&](const char* filename,const nlohmann::json& data){
                const auto path=dir+"/"+filename;
                std::ofstream file(path,std::ios::binary|std::ios::trunc);
                file<<data.dump(2)<<'\n';
                file.close();
                check(bool(file),path);
            };
            using Json = nlohmann::json;
            auto worldPoint=[](V p){return Json::array({p.x,p.y});};
            const auto routes=individualInspect?Frontier::routes(m):std::vector<Frontier::Route>{};
            Json localRoutes=Json::array(), exits=Json::array();
            if(individualInspect){
                std::vector<int> branches(sites.size(),0);
                int lastSite=-1;
                for(const auto& route:routes){
                    const bool laneValid=route.lane>=0&&route.lane<bridges;
                    const bool trailValid=route.trail>=0&&route.trail<camps;
                    if(!laneValid||(route.trail!=-1&&!trailValid)||(route.exit&&!trailValid)||route.path.size()<2){
                        check(false,"invalid individual route indices or path");
                        continue;
                    }
                    const int laneId=firstLane+route.lane;
                    const int id=trailValid?firstCamp+route.trail:laneId;
                    Json path=Json::array();
                    for(V p:route.path)path.push_back(worldPoint(p));
                    Json entry={{"site_id",id},{"lane_index",route.lane},{"trail_index",route.trail},
                                {"branch",route.branch},{"exit",route.exit},{"region",route.region},
                                {"center",worldPoint(route.center)},
                                {"forward",worldPoint(route.forward)},{"side",worldPoint(route.side)},
                                {"path",std::move(path)}};
                    if(route.exit){
                        const int exitId=int(exits.size());
                        entry["id"]=exitId;
                        entry["lane_site_id"]=laneId;
                        entry["camp_site_id"]=id;
                        entry["image"]="exit-"+std::to_string(exitId)+".png";
                        exits.push_back(std::move(entry));
                    }else{
                        check(exits.empty()&&id>=lastSite&&route.branch==branches[id]++,
                              "individual route order at site "+std::to_string(id));
                        lastSite=id;
                        localRoutes.push_back(std::move(entry));
                    }
                }
                check(localRoutes.size()==238&&exits.size()==111,"238 local routes and 111 exits");
                for(int id=firstLane;id<endCamp;++id)
                    check(branches[id]>0,"local routes at site "+std::to_string(id));
                if(fails)return 1;
            }
            std::vector<std::uint8_t> visibility;
            auto revealed=[&](auto draw){
                visibility.clear();
                for(auto& unit:m.units){
                    visibility.push_back(unit.visible);
                    unit.visible=true;
                }
                draw();
                for(size_t i=0;i<visibility.size();++i)m.units[i].visible=visibility[i]!=0;
            };
            constexpr int snapshotTick=54*60;
            int fightsRemaining=bridges+camps;
            std::vector<int> fightTick(sites.size(),-1), fightUnit(sites.size(),-1);
            std::vector<int> fightQuality(sites.size(),0);
            auto fightFrames=[&]{
                s.inspection=false;
                s.half=16;
                auto inFrame=[&](V pos,int id){
                    const V offset=pos-locationOf(id);
                    return std::abs(offset.x)<14.f&&std::abs(offset.y)<12.5f;
                };
                auto fight=[&](int id,const Unit& unit,int quality){
                    if(quality<=fightQuality[id])return;
                    s.center=locationOf(id);
                    bool written=false;
                    revealed([&]{written=shot("fight-"+std::to_string(id),true);});
                    if(written){
                        if(fightTick[id]<0)--fightsRemaining;
                        fightQuality[id]=quality;
                        fightTick[id]=m.tick;
                        fightUnit[id]=unit.id;
                    }
                };
                for(int i=0;i<camps;++i){
                    const int id=firstCamp+i;
                    if(fightQuality[id]>=2)continue;
                    const auto& camp=m.units[m.trails[i].camp];
                    if(camp.alive()&&inFrame(camp.pos,id))fight(id,camp,camp.hp<camp.maxHp?2:1);
                }
                // Prefer a real contested crossing over the first scout at the screen edge.
                std::array<int,35> teams{},crowd{};
                for(const auto& unit:m.units){
                    if(unit.kind>Heavy||!unit.alive()||unit.lane<0||unit.lane>=bridges)continue;
                    const int id=firstLane+unit.lane;
                    if(fightQuality[id]>=4||!inFrame(unit.pos,id))continue;
                    int& mask=teams[unit.lane];
                    mask|=1<<unit.team;
                    int count=++crowd[unit.lane];
                    const float dist=glm::distance(unit.pos,locationOf(id));
                    int quality=mask==3?(count>=5&&dist<10.f?4:3):(dist<7.f?2:1);
                    fight(id,unit,quality);
                }
            };
            m.autoplay=true;
            if(individualInspect)fightFrames();
            while(m.tick<snapshotTick&&m.winner<0){
                m.step();
                if(individualInspect&&fightsRemaining&&m.tick%6==0)fightFrames();
            }
            if(m.tick!=snapshotTick||m.wave==0||m.winner>=0){
                std::printf("FAIL inspection snapshot at tick %d, waves=%d\n",m.tick,m.wave);return 2;
            }
            std::printf("Inspection seed=%d time=%.2f waves=%d towers=%d inhibitors=%d bridges=%d camps=%d bases=%d total=%zu\n",
                        m.seed,m.time,m.wave,towers,inhibitors,bridges,camps,bases,sites.size());
            std::fflush(stdout);

            surveyCamera(2.20f,.59f);
            revealed([&]{
                for(int id=0;id<int(sites.size());++id){
                    s.half=individualInspect&&id>=firstLane&&id<endCamp?26.f:16.f;
                    s.center=locationOf(id);
                    s.inspection=false;
                    shot("site-"+std::to_string(id),true);
                    s.inspection=true;
                    shot("back-"+std::to_string(id),true);
                }
            });
            writeJson("sites.json",sites);
            if(fails)return 1;

            if(individualInspect){
                s.inspection=false;
                s.half=16;
                revealed([&]{
                    for(const auto& exit:exits){
                        const auto& center=exit.at("center");
                        s.center=V(center[0].get<float>(),center[1].get<float>());
                        shot("exit-"+std::to_string(exit.at("id").get<int>()),true);
                    }
                });
                constexpr int fightDeadline=5*60*60;
                while((fightsRemaining||m.tick<120*60)&&m.tick<fightDeadline&&m.winner<0&&!fails){
                    m.step();
                    if(m.tick%6==0)fightFrames();
                }
                m.autoplay=false;

                Json auditSites=sites, cover=Json::array();
                for(int id=0;id<int(sites.size());++id){
                    auto& entry=auditSites[id];
                    entry["site_image"]="site-"+std::to_string(id)+".png";
                    entry["back_image"]="back-"+std::to_string(id)+".png";
                    entry["half_width"]=id>=firstLane&&id<endCamp?26:16;
                    if(id<firstLane||id>=endCamp)continue;
                    if(id<firstCamp){
                        const auto& lane=m.lanes[id-firstLane];
                        const float station=lane.dist[lane.path.size()/2];
                        const float start=station-26.f, end=station+26.f;
                        Json tread=Json::array({worldPoint(lane.at(start))});
                        for(auto it=std::upper_bound(lane.dist.begin(),lane.dist.end(),start);
                            it!=lane.dist.end()&&*it<end;++it)
                            tread.push_back(worldPoint(lane.path[it-lane.dist.begin()]));
                        tread.push_back(worldPoint(lane.at(end)));
                        entry["direct_path"]=std::move(tread);
                    }else{
                        const auto& trail=m.trails[id-firstCamp];
                        entry["direct_path"]=Json::array({worldPoint(trail.a),worldPoint(trail.center),worldPoint(trail.b)});
                    }
                    if(fightTick[id]>=0){
                        entry["fight"]={{"image","fight-"+std::to_string(id)+".png"},
                                        {"tick",fightTick[id]},{"unit_id",fightUnit[id]},{"half_width",16},
                                        {"quality",fightQuality[id]}};
                    }else{
                        entry["fight"]=nullptr;
                        check(false,"missing live fight at site "+std::to_string(id));
                    }
                }
                for(const auto& solid:Frontier::solids(m)){
                    // Solids have no owner field. Match to the nearest crossing or camp of their kind.
                    const int begin=solid.kind==2?firstCamp:firstLane;
                    const int end=solid.kind==2?endCamp:firstCamp;
                    int id=begin;
                    float closest=glm::distance(solid.center,locationOf(id));
                    for(int siteId=begin+1;siteId<end;++siteId){
                        const float distance=glm::distance(solid.center,locationOf(siteId));
                        if(distance<closest){id=siteId;closest=distance;}
                    }
                    const V side(-solid.forward.y,solid.forward.x);
                    Json corners=Json::array();
                    for(V sign:{V(-1,-1),V(1,-1),V(1,1),V(-1,1)})
                        corners.push_back(worldPoint(solid.center+sign.x*solid.halfLength*solid.forward+
                                                     sign.y*solid.halfDepth*side));
                    cover.push_back({{"site_id",id},{"kind",solid.kind},{"region",solid.region},
                                     {"center",worldPoint(solid.center)},{"forward",worldPoint(solid.forward)},
                                     {"half_length",solid.halfLength},{"half_depth",solid.halfDepth},
                                     {"corners",std::move(corners)}});
                }
                writeJson("audit.json",{{"seed",m.seed},{"team_size",m.n},{"snapshot_tick",snapshotTick},
                                        {"width",w},{"height",h},{"exit_half_width",16},
                                        {"back_yaw",2.20f},{"back_pitch",.59f},
                                        {"sites",std::move(auditSites)},{"routes",std::move(localRoutes)},
                                        {"cover",std::move(cover)},{"exits",std::move(exits)}});
                std::printf("Individual atlas sites=%zu fights=%d exits=111\n",sites.size(),bridges+camps-fightsRemaining);
                return fails?1:0;
            }

            m.autoplay=false;
            for(auto& unit:m.units)unit.visible=true;
            s.inspection=false;
            s.half=40;
            constexpr int columns=83,rows=89;
            const auto rowBytes=columns*px.size();
            for(int y=0;y<rows;++y){
                const auto path=dir+"/row-"+std::to_string(y)+".rgba";
                std::error_code ec;
                const bool complete=std::filesystem::file_size(path,ec)==rowBytes&&!ec;
                if(!complete){
                    std::ofstream row(path,std::ios::binary|std::ios::trunc);
                    for(int x=0;x<columns&&row;++x){
                        s.center=V(x*64+32,5340-y*60-30);
                        readFrame();
                        row.write(reinterpret_cast<const char*>(px.data()),std::streamsize(px.size()));
                    }
                    row.close();
                    check(bool(row),path);
                    if(fails)return 1;
                }
                std::printf("row %d %s\n",y,complete?"already complete":"written");
                std::fflush(stdout);
            }
            return 0;
        };
        return finishSurvey(capture());
    }
    if(frontierInspect){
        check(u.screen==3&&m.n==120&&m.seed==742&&m.units.front().lane==17,"frontier normal match entry");
        if(fails)return finishSurvey(1);
        shot("03-hud");
        for(int seed:{0,1,13,42,120,742,999,2026,65535,9999999}){
            Match probe;
            const auto label="frontier seed "+std::to_string(seed);
            const bool ready=probe.setup(120,seed,0,s.ledger,17);
            check(ready,label+" setup: "+probe.message);
            if(!ready)continue;
            check(nativeSetup(probe),label+" native placement and seats");
            check(Frontier::verify(probe),label+" geometry");
            check(frontierGameplayRoutes(probe),label+" gameplay treads and bypasses");
            check(nativeFirstWave(probe),label+" first wave");
            std::fflush(stdout);
        }
        for(int size:{5,33,100,119,121,200}){
            Match probe;
            const auto label="legacy size "+std::to_string(size);
            const int before=fails;
            const bool ready=probe.setup(size,742,0,s.ledger);
            check(ready,label+" setup: "+probe.message);
            if(!ready)continue;
            check(nativeSetup(probe),label+" native placement and seats");
            const V outside(-10.f,probe.side+10.f);
            check(Frontier::routes(probe).empty()&&Frontier::solids(probe).empty()&&
                  Frontier::clampPoint(probe,outside,4.f)==outside,label+" frontier inactive");
            auto& hero=probe.units.front();
            const V destination=hero.pos+V(2,1);
            probe.move(destination);
            check(hero.goal==destination,label+" local move order");
            for(int i=0;i<30;++i)probe.step();
            check(glm::distance(hero.pos,destination)<.25f,label+" local movement");
            check(nativeFirstWave(probe),label+" first wave");
            check(towerProtectionFixture(probe,0),label+" outer protection");
            if(fails==before)std::printf("%s PASS\n",label.c_str());
            std::fflush(stdout);
        }

        const auto routes=Frontier::routes(m);
        const auto solids=Frontier::solids(m);
        const V diagonal=glm::normalize(m.base[1]-m.base[0]);
        const V lateral(diagonal.y,-diagonal.x);
        const auto sideName=[](int team){return team?"ne":"sw";};
        s.follow=false;
        s.frontierShake=0;
        while(m.tick<21*60&&m.winner<0)m.step();
        auto views=[&](const std::string& name,V center,int revealUnit=-1){
            s.center=center;
            s.inspection=false;
            shot(name+"-gameplay",true,revealUnit);
            s.inspection=true;
            surveyCamera(2.0943951f,.55850536f); // 120 degrees yaw, 32 degrees pitch.
            shot(name+"-inspection",true,revealUnit);
            s.inspection=false;
        };
        for(int region=0;region<5;++region)for(int team:{0,1}){
            const std::string name="frontier-region-"+std::to_string(region+1)+"-"+sideName(team);
            const auto lane=std::find_if(routes.begin(),routes.end(),[&](const Frontier::Route& route){
                return !route.exit&&route.trail==-1&&route.region==region&&route.lane%7==3;
            });
            const auto camp=std::find_if(routes.begin(),routes.end(),[&](const Frontier::Route& route){
                return !route.exit&&route.trail>=0&&route.trail%2==team&&route.region==region;
            });
            check(lane!=routes.end(),name+" crossing");
            check(camp!=routes.end()&&camp->trail<int(m.trails.size()),name+" camp");
            for(int half:{10,26}){
                s.half=float(half);
                const std::string zoom="-h"+std::to_string(half);
                if(lane!=routes.end())
                    views(name+"-crossing"+zoom,lane->center+(team?4.f:-4.f)*lane->forward+3.f*lane->side);
                if(camp!=routes.end()&&camp->trail<int(m.trails.size())){
                    const auto& trail=m.trails[camp->trail];
                    const int id=trail.camp;
                    if(validUnit(id,Camp)&&m.units[id].alive()&&glm::distance(m.units[id].pos,trail.center)<.05f)
                        views(name+"-camp"+zoom,camp->center,id);
                    else check(false,name+" live camp");
                }
            }
        }

        auto cameraCheck=[&](const std::string& name,float inset){
            check(Frontier::margin(m,s.center)>=inset-.01f,name+" camera inset");
            const V mouse=s.mouse;
            s.mouse=V(443,171);
            const int pending=u.pendingCast;
            u.pendingCast=0;
            View v;v.w=w;v.h=h;scene(g,v);
            const V aim=point(s);
            const auto clip=v.proj*v.view*glm::vec4(aim.x,0,-aim.y,1);
            const V pixel((clip.x/clip.w+1.f)*w*.5f,(1.f-clip.y/clip.w)*h*.5f);
            check(glm::distance(pixel,s.mouse)<2.f,name+" walk-plane ray");
            check(!v.lights.empty()&&glm::distance(V(v.lights.front().at.x,-v.lights.front().at.z),aim)<.05f,
                  name+" cast preview");
            u.pendingCast=pending;
            s.mouse=mouse;
        };
        ShmInput pan{};
        for(int half:{10,26}){
            wheel(g,half==10?20:-20);
            check(s.half==float(half),"frontier wheel stop");
            const std::string zoom="-h"+std::to_string(half);
            auto panToEdge=[&](const std::string& name,V outside){
                const V boundary=Frontier::clampPoint(m,outside);
                const V normal=glm::normalize(outside-boundary);
                updateCamera(s,Frontier::clampPoint(m,outside,6.f));
                s.mouse=V(320,240);
                const V drag=normal*10.f*(320.f/s.half)*V(1,-.8f);
                const V mouse=s.mouse-drag;
                pan.mouse_x=mouse.x;pan.mouse_y=mouse.y;pan.mouse_buttons=2;
                pointer(g,pan,true,1.f/60);
                const V anchor=s.cameraAnchor;
                check(std::abs(Frontier::margin(m,anchor)-4.f)<.03f,name+" pan reaches edge");
                cameraCheck(name,4.f);
                s.frontierShake=.15f;
                updateCamera(s,anchor);
                cameraCheck(name+" shake",4.f);
                s.frontierShake=0;
                updateCamera(s,anchor);
                views(name,s.center);
            };
            for(int side:{0,1}){
                const auto& lane=side?m.lanes.back():m.lanes.front();
                const V normal=lateral*(side?1.f:-1.f);
                for(int station:{1,2,3}){
                    const auto center=lane.at(lane.length*(station*.25f));
                    panToEdge(std::string("frontier-edge-")+(side?"south":"north")+"-"+std::to_string(station)+zoom,
                              center+30.f*normal);
                }
            }
            for(int team:{0,1}){
                const std::string name=std::string("frontier-base-")+sideName(team);
                panToEdge(name+"-cap"+zoom,m.base[team]+40.f*(team?diagonal:-diagonal));
                updateCamera(s,m.base[team]);
                views(name+"-center"+zoom,s.center);
            }
        }
        auto minimapInspect=[&](int x,int y,bool edge){
            key(SDLK_SPACE);
            // Interface::input reverses the HUD safe-area transform before hit testing.
            pan.mouse_x=std::ceil((32.f+.9f*x)*u.screenW/640.f);
            pan.mouse_y=std::ceil((24.f+.9f*y)*u.screenH/480.f);
            pan.mouse_buttons=1;
            pointer(g,pan,true,0.f);
            pan.mouse_buttons=0;
            pointer(g,pan,true,0.f);
            const int hitX=int(std::floor((int(pan.mouse_x)*640.f/u.screenW-32.f)/.9f));
            const int hitY=int(std::floor((int(pan.mouse_y)*480.f/u.screenH-24.f)/.9f));
            const V pos=V((hitX-5)/108.f,1-(hitY-367)/107.f)*m.side;
            const V expected=Frontier::clampPoint(m,pos,4.f);
            check(!s.follow&&glm::distance(s.cameraAnchor,expected)<.03f&&
                  (!edge||std::abs(Frontier::margin(m,s.cameraAnchor)-4.f)<.03f),
                  edge?"frontier minimap inspect edge":"frontier minimap inspect interior");
        };
        minimapInspect(59,420,false);
        minimapInspect(6,472,true);
        key(SDLK_SPACE);
        check(s.follow&&glm::distance(s.center,m.units.front().pos)<.05f,"frontier follow resumes");
        cameraCheck("frontier follow",.45f);

        auto contact=[&](const std::string& name,V start,V direction,auto clearance){
            Match probe;
            const bool ready=probe.setup(120,742,0,s.ledger,17);
            check(ready,name+" fixture setup");
            if(!ready)return;
            probe.units.front().pos=probe.units.front().goal=start;
            const bool cast=probe.learn(2)&&probe.cast(2,start+5.f*direction);
            check(cast,name+" dash order");
            if(!cast)return;
            std::swap(m,probe);
            const float startGap=clearance(start);
            float closest=startGap;
            bool legal=startGap>.55f&&Frontier::margin(m,start)>=.45f&&frontierDrySweep(m,start,start);
            bool captured=false;
            int contactTick=0;
            V previous=start;
            for(int i=0;i<32;++i){
                m.step();
                const V pos=m.units.front().pos;
                const float gap=clearance(pos);
                legal&=gap>=.44f&&Frontier::margin(m,pos)>=.44f&&frontierDrySweep(m,previous,pos);
                previous=pos;
                closest=std::min(closest,gap);
                if(!captured&&m.units.front().cd[2]>0.f&&gap<=.55f&&glm::distance(start,pos)>.5f){
                    contactTick=m.tick;
                    s.half=10;
                    s.follow=true;
                    updateCamera(s,pos);
                    cameraCheck(name+" follow",.45f);
                    views(name,s.center);
                    captured=true;
                }
            }
            std::printf("%s dash clearance %.3f to %.3f m, first contact tick %d\n",
                        name.c_str(),startGap,closest,contactTick);
            check(legal&&captured,name+" actual swept contact");
            std::swap(m,probe);
        };
        auto edgeContact=[&]{
            const auto& lane=m.lanes.front();
            for(float fraction:{.5f,.45f,.55f,.25f,.75f}){
                V outside=lane.at(lane.length*fraction)-30.f*lateral;
                V boundary=Frontier::clampPoint(m,outside);
                V direction=glm::normalize(outside-boundary);
                V start=Frontier::clampPoint(m,outside,1.7f);
                if(!frontierDrySweep(m,start,start+1.3f*direction))continue;
                contact("frontier-contact-edge",start,direction,[&](V p){return Frontier::margin(m,p);});
                return true;
            }
            return false;
        };
        check(edgeContact(),"frontier-contact-edge dry approach");
        const char* solidName[]={"lane-cover","landmark","camp-cover"};
        for(int kind:{0,1,2}){
            const std::string name=std::string("frontier-contact-")+solidName[kind];
            auto solidContact=[&]{
                for(int region:{2,0,1,3,4})for(const auto& solid:solids){
                    if(solid.kind!=kind||solid.region!=region)continue;
                    const V normal(-solid.forward.y,solid.forward.x);
                    for(int axis:{0,1})for(float sign:{1.f,-1.f})for(float offset:{0.f,-.6f,.6f}){
                        const V outward=sign*(axis?solid.forward:normal);
                        const float depth=axis?solid.halfLength:solid.halfDepth;
                        const V tangent=axis?normal:solid.forward;
                        const float width=axis?solid.halfDepth:solid.halfLength;
                        const V start=solid.center+outward*(depth+1.7f)+tangent*(offset*width);
                        if(Frontier::margin(m,start)<.45f||!frontierDrySweep(m,start,start-outward*1.3f))
                            continue;
                        std::printf("%s dry fixture in region %d\n",name.c_str(),region+1);
                        contact(name,start,-outward,[&](V p){
                            const V d=p-solid.center;
                            const V gap(std::abs(glm::dot(d,solid.forward))-solid.halfLength,
                                        std::abs(glm::dot(d,normal))-solid.halfDepth);
                            return glm::length(glm::max(gap,V(0)))+std::min(0.f,std::max(gap.x,gap.y));
                        });
                        return true;
                    }
                }
                return false;
            };
            check(solidContact(),name+" dry approach");
        }
        return finishSurvey(fails?1:0);
    }
    check(u.screen==3,"loading");shot("03-hud");
    if(battle120)check(m.n==120&&m.seed==742&&m.units.front().lane==17,"120v120 match entry");
    check(m.coaching==u.hints,"guided match state");
    std::printf("Guided=%d\n",int(m.coaching));
    key(SDLK_M);check(u.screen==4,"map");shot("04-map");key(SDLK_M);
    key(SDLK_P);check(u.screen==5,"shop");shot("05-shop");key(SDLK_P);
    key(SDLK_ESCAPE);check(u.screen==6,"pause");shot("06-pause");
    key(SDLK_F2);check(u.screen==12,"settings");shot("12-settings");key(SDLK_ESCAPE);
    key(SDLK_DOWN);key(SDLK_RETURN);check(u.screen==7,"controls");shot("07-keys");
    key(SDLK_ESCAPE);key(SDLK_ESCAPE);
    check(u.screen==3,"resume");
    for(int id:{9,10,11}){u.screen=id;shot(std::to_string(id)+"-fixture");}
    u.screen=3;
    for(int i=0;i<int(m.lanes.size());i++)if(!i||m.lanes[i-1].region!=m.lanes[i].region){
        auto& lane=m.lanes[i];s.center=lane.path[lane.path.size()/2];
        shot("region-"+std::to_string(lane.region+1),true);
        if(!requested){
            s.inspection=true;
            for(int j=0;j<16;j++){
                surveyCamera(j*.392699082f,.67f);
                shot("orbit-"+std::to_string(lane.region+1)+"-"+std::to_string(100+j),true);
            }
            surveyCamera(2.1f,.56f);
            shot("angle-"+std::to_string(lane.region+1),true);
            s.inspection=false;
            s.center=lane.at(lane.length*.5f-17.f);
            shot("approach-"+std::to_string(lane.region+1),true);
            s.center=lane.at(lane.length*.36f);
            shot("field-"+std::to_string(lane.region+1),true);
        }
    }
    if(!requested){
        if(m.n==120){
            for(size_t k=0;k<m.lanes.size();k++){
                auto& l=m.lanes[k];
                for(int j=0;j<5;j++){
                    s.center=l.at(l.length*(.1f+.2f*j));
                    shot("lane-"+std::to_string(k+1)+"-"+std::to_string(j+1),true);
                }
            }
            for(int y=0;y<8;y++)for(int x=0;x<8;x++){
                s.center=V((x+.5f)*m.side/8,(7.5f-y)*m.side/8);
                shot("grid-"+std::string(1,char('A'+x))+std::to_string(y+1),true);
            }
        }
        for(int i=0;i<int(m.trails.size());i++){
            if(i%2){s.center=m.trails[i].center;shot("far-"+std::to_string(i/2+1),true);continue;}
            s.center=m.trails[i].center;
            shot("jungle-"+std::to_string(i/2+1),true);
        }
        for(int team:{0,1}){s.center=m.base[team];shot(team?"northeast":"southwest",true);
            s.inspection=true;surveyCamera(team?3.83f:.69f,.66f);shot(team?"ne-reverse":"sw-reverse",true);s.inspection=false;}
    }
    s.center=m.base[0];s.inspection=true;surveyCamera(2.1f,.56f);shot("home-inspection",true);s.inspection=false;
    {
        Match survey;
        if(!survey.setup(5,742,0,s.ledger,0))return 2;
        for(int team:{0,1}){
            Match probe;
            if(!probe.setup(5,742,0,s.ledger,0))return 2;
            check(towerProtectionFixture(probe,team),
                  "single outer protection, siege and lane isolation for team "+std::to_string(team));
        }
        const V savedCenter=s.center;
        auto evidence=[&](const char* name,V center){
            std::swap(m,survey);
            s.center=center;
            shot(name,true);
            s.center=savedCenter;
            std::swap(m,survey);
        };
        survey.autoplay=true;
        bool campShot=false,waveShot=false,towerShot=false;
        for(int i=0;i<60*300&&!(campShot&&waveShot&&towerShot);++i){
            survey.step();
            if(!campShot){
                auto& trail=survey.trails.front();
                auto& camp=survey.units[trail.camp];
                if(camp.kind==Camp&&camp.alive()&&glm::distance(camp.pos,trail.center)<.05f){
                    // Reveal the neutral monster only for the isolated survey frame.
                    bool visible=camp.visible;
                    camp.visible=true;
                    evidence("survey-camp-monster",trail.center);
                    survey.units[survey.trails.front().camp].visible=visible;
                    campShot=true;
                }
            }
            if(!waveShot&&survey.wave>0){
                for(const auto& creep:survey.units){
                    if(creep.kind!=Melee||creep.team!=0||!creep.alive()||!creep.moving||
                       !creep.visible||creep.progress<=14)continue;
                    int ranged=0,melee=0;
                    for(const auto& ally:survey.units){
                        if(!ally.alive()||ally.team!=creep.team||ally.lane!=creep.lane||
                           glm::distance(ally.pos,creep.pos)>12)continue;
                        melee+=ally.kind==Melee;
                        ranged+=ally.kind==Ranged;
                    }
                    if(melee<3||ranged<1)continue;
                    evidence("survey-moving-wave",creep.pos);
                    waveShot=true;
                    break;
                }
            }
            if(!towerShot){
                for(const auto& effect:survey.effects){
                    if(effect.source<0||effect.source>=int(survey.units.size())||
                       effect.target<0||effect.target>=int(survey.units.size())||effect.skill!=0)continue;
                    const auto& tower=survey.units[effect.source];
                    const auto& target=survey.units[effect.target];
                    if(tower.kind!=Outer||!tower.alive()||!target.alive()||!target.visible)continue;
                    evidence("survey-defending-tower",(tower.pos+target.pos)*.5f);
                    towerShot=true;
                    break;
                }
            }
        }
        check(campShot,"camp monster respawns at its camp");
        check(waveShot,"melee and ranged wave advances");
        check(towerShot,"outer tower fires at an enemy");
    }
    if(!requested){
        auto originals=m.units;
        s.center=m.lanes[u.lane].at(m.lanes[u.lane].length*.5f-30);
        for(auto& actor:m.units)actor.visible=false;
        for(int i=0;i<12;i++){
            auto& a=m.units[i];a.visible=true;a.hp=a.maxHp=100;a.action=-1;a.hero=i%6;
            a.kind=i<6?Hero:Kind(i-5);a.face=V(.2f,-1);
            a.pos=s.center+V((i%6-2.5f)*3.4f,i<6?2.5f:-3.2f);
        }
        s.half=11;shot("model-fixture",true);s.inspection=true;shot("model-inspection",true);
        for(int i=0;i<6;i++){m.units[i].action=1;m.units[i].actionFrame=12;}
        s.inspection=false;shot("pose-fixture",true);s.half=16;m.units=std::move(originals);
        auto snapshot=m.units;
        for(auto& actor:m.units)actor.visible=false;
        s.half=8;
        for(int i=0;i<3;i++){
            auto& a=m.units[i];a.visible=true;a.hero=i==0?5:1;a.pos=s.center+V((i-1)*3.f,0);
            a.action=i==0?0:i==1?5:4;a.actionFrame=i==2?49:16;
        }
        auto events=m.events;auto effects=m.effects;
        m.effects.push_back({m.units[2].pos,s.center,2,-1,4,.2f,1,10});
        m.events.push_back({m.tick-4,0,1,"arcane",200,s.center});
        auto aim=point(s);s.shake=.12f;shot("impact-fixture",true);
        s.shake=0;check(aim==point(s),"shake preserves aim");
        m.events=std::move(events);m.effects=std::move(effects);m.units=std::move(snapshot);s.half=16;
        s.center=m.units[0].pos;
        m.lanes.front().alert[0]=m.lanes.back().alert[0]=true;
        shot("outer-alerts-fixture");
        s.mouse={70,66};input(g,-1,0,false);check(u.screen==4&&u.selectedLane==0,"outer left");key(SDLK_M);
        s.mouse={70,93};input(g,-1,0,false);check(u.screen==4&&u.selectedLane==int(m.lanes.size())-1,"outer right");key(SDLK_M);
        m.lanes.front().alert[0]=m.lanes.back().alert[0]=false;
        auto start=m.units[0].pos;
        in.mouse_x=438;in.mouse_y=200;in.mouse_buttons=4;pointer(g,in,true,.016f);
        in.mouse_buttons=0;pointer(g,in,true,.016f);
        for(int i=0;i<80;i++)g.physics(1.f/60);
        check(glm::distance(m.units[0].pos,start)>.5f,"movement");
        shot("move");
        for(int run=0;run<4;run++){
            int seed=742+std::max(0,run-1);
            float offset=run==0?-.5f:run==1?.5f:run==2?0.f:.25f;
            if(!m.setup(5,seed,0,s.ledger,0)||!objectiveFixture(m,offset)){
                std::printf("FAIL objectives seed %d jitter %.2f\n",seed,offset);return 1;
            }
            u.n=5;u.seed=seed;u.lane=0;s.center=m.units.front().pos;
            s.matchId="fixture-"+std::to_string(run);s.savedAwards=0;
            s.profile=run?read_json(user_file(saveName)):nlohmann::json::object();
            in.mouse_x=420;in.mouse_y=200;in.mouse_buttons=4;pointer(g,in,true,.016f);
            in.mouse_buttons=0;pointer(g,in,true,.016f);
            for(int i=0;i<120&&m.winner<0;i++)g.physics(1.f/60);
            check(m.winner==0&&m.units.front().coreDamage>0,"player core finish");
            persist(s,true);persist(s,true);
            auto disk=read_json(user_file(saveName));
            check(disk.is_object()&&disk["matches"].size()==size_t(run+1),"save once");
            check(disk["awards"].size()==(run==3?6u:5u),"distinct win seeds");
            std::printf("Objective fixture seed %d jitter %.2f saved %s\n",seed,offset,disk["awards"].dump().c_str());
            for(int j=0;j<30;j++)g.physics(1.f/60);
            if(run==3){key(SDLK_TAB);shot("award-fixture");}
            page(g,3);
        }
    }else{
        g.ai=true;
        auto started=std::chrono::steady_clock::now();
        int captured=0;
        bool joined[5]{};
        bool superShot=false;
        for(int i=0;i<60*60*45&&m.winner<0;i++){
            const int wave=m.wave;
            g.physics(1.f/60);
            if(battle120&&!superShot&&m.wave!=wave){
                const auto first=std::find_if(m.units.begin(),m.units.end(),[](const Unit& unit){
                    return unit.kind==Heavy&&unit.superMinion&&unit.alive();
                });
                if(first!=m.units.end()){
                    std::printf("First super spawn tick=%d time=%.2f wave=%d team=%d lane=%d unit=%d visible=%d x=%.2f y=%.2f\n",
                                m.tick,m.time,m.wave,first->team,first->lane+1,first->id,int(first->visible),
                                first->pos.x,first->pos.y);
                    const V saved=s.center;
                    s.center=first->pos;
                    // Reveal only this unit in the evidence frame if it spawned behind fog.
                    shot("super-spawn",true,first->id);
                    s.center=saved;
                    superShot=true;
                }
            }
            // Sample a live wave on each crossing, without moving a unit or
            // revealing a hidden opponent. Restore follow position before stepping.
            if(requested==100&&i%15==0&&u.screen==3){
                for(auto& lane:m.lanes){
                    int id=lane.region;
                    if(id<0||id>=int(std::size(joined))||joined[id]||lane.path.empty())continue;
                    V cross=lane.path[lane.path.size()/2];
                    int count=0;
                    for(auto& actor:m.units)if(actor.visible&&actor.alive()&&actor.kind<Camp&&glm::distance(actor.pos,cross)<9)count++;
                    if(count<4)continue;
                    V saved=s.center;
                    s.center=cross;
                    shot("wave-"+std::to_string(id+1),true);
                    shot("live-"+std::to_string(id+1));
                    std::printf("Crossing %d, lane %d, time %.2f, visible units %d\n",id+1,int(&lane-m.lanes.data())+1,m.time,count);
                    s.center=saved;
                    joined[id]=true;
                }
            }
            if(i%1800==0){
                double elapsed=std::chrono::duration<double>(std::chrono::steady_clock::now()-started).count();
                std::printf("clock=%.1f wall=%.3f kills=%d/%d waves=%d cores=%.0f/%.0f units=%zu\n",m.time,elapsed,m.kills[0],m.kills[1],m.wave,m.units[m.core[0]].hp,m.units[m.core[1]].hp,m.units.size());
            }
            if(i==4800||i==36000||i==90000)shot("battle-"+std::to_string(i));
            if(i==4800){
                auto start=std::chrono::steady_clock::now();
                for(int rep=0;rep<30;rep++){
                    View v;v.w=w;v.h=h;scene(g,v);ps1_begin(v);render(g);ps1_end();
                    glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,px.data());
                    hud_draw(g,px.data(),w,h);
                }
                double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count()/30.;
                std::printf("30 repeated battle frames, native render + readback + HUD mean %.3f ms\n",ms);
            }
            if(requested==100&&i>=4800&&i<5040&&i%4==0)shot("clip-"+std::to_string(1000+captured++));
        }
        if(battle120)check(superShot,"actual first super spawn");
        check(m.winner>=0,"core unresolved at 45min");
        if(m.winner>=0){
            for(int j=0;j<30;j++){
                if(requested==100&&j%2==0)shot("collapse-"+std::to_string(1000+j/2));
                g.physics(1.f/60);
            }
            check(u.screen==(m.winner?11:10),"actual results");
        }
        shot("finish");
        std::printf("winner=%d elapsed=%.1f\n",m.winner,m.time);
    }
    std::printf("RESULT %s\n",fails?"FAIL":"PASS");
    return fails?1:0;
}
}
