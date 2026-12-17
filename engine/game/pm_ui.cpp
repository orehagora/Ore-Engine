#include "pm_ui.h"
#include "hud.h"
#include "../core/log.h"
#include <SDL3/SDL_keycode.h>
#include <stb_image.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <unordered_map>

namespace PM {
namespace {
using std::string;
using std::to_string;
using json=nlohmann::json;
using Color=glm::vec4;
const Color cream{1,.94f,.79f,1},cyan{.48f,.96f,.93f,1},orange{1,.67f,.44f,1};
const string names[]={"Guardian","Ember","Scout","Grove","Frost","Bruiser"};
const string zones[]={"Northern Highlands","Ancient Forest","Central Valley","Sunken Kingdom","Southern Wasteland"};
const Color tints[]={{.71f,.9f,1,1},{.67f,1,.57f,1},{1,.9f,.54f,1},{.35f,.96f,.93f,1},{1,.58f,.38f,1}};
const string actions="qwer123456asbp m";
const string commands[]={"defend","push","assist","retreat"};
int countLanes(int n){return std::max(3,(2*n+9)/7);}
string two(int i){return (i<10?"0":"")+to_string(i);}
string timeLabel(int t){return two(t/60)+":"+two(t%60);}
string laneLabel(int lane){return "L"+two(lane+1);}
string keyLabel(int k){return k==' '?"Space":string(1,char(k>='a' && k<='z'?k-32:k));}
int bound(const Interface& ui,int action){
    for(const auto& pair:ui.bindings)if(pair.second==action)return pair.first;
    return action;
}
struct Image {
    int w=0,h=0;
    std::vector<uint32_t> pixels;
};
const Image& texture(const string& id){
    static std::unordered_map<string,Image> cache;
    auto [it,fresh]=cache.try_emplace(id);
    Image& img=it->second;
    if(fresh){
        auto path=res_path("res://assets/games/procedural_moba/ui/"+id+".png");
        if(auto* buf=stbi_load(path.c_str(),&img.w,&img.h,nullptr,4)){
            img.pixels.resize(size_t(img.w)*img.h);
            std::memcpy(img.pixels.data(),buf,img.pixels.size()*4);
            stbi_image_free(buf);
        }
    }
    return img;
}
// The approved 640x480 composition sits inside a 90% inset.
struct Painter {
    uint32_t* dst; int w,h;
    int sx(float x)const{return int(std::round((32+.9f*x)*w/640));}
    int sy(float y)const{return int(std::round((24+.9f*y)*h/480));}
    void image(const string& id,int x,int y,int width,int height,bool margin=false){
        blit(texture(id),x,y,width,height,margin);
    }
    void blit(const Image& im,int x,int y,int width,int height,bool margin=false){
        if(im.pixels.empty())return;
        int l=margin?0:sx(x),t=margin?0:sy(y),r=margin?w:sx(x+width),b=margin?h:sy(y+height);
        for(int j=std::max(0,t);j<std::min(b,h);++j){
            auto src=im.pixels.data()+((2*(j-t)+1)*im.h/(2*(b-t)))*im.w;
            auto out=dst+(h-1-j)*w;
            for(int i=std::max(0,l);i<std::min(w,r);++i){
                uint32_t p=src[(2*(i-l)+1)*im.w/(2*(r-l))];
                if(p>>24)out[i]=p;
            }
        }
    }
    void text(int x,int y,const string& value,int size=17,Color col=cream,int limit=570){
        if(value.empty())return;
        const string face="system_arial_bold";
        int pt=std::max(1,int(std::round(size*.9f*h/480)));
        float room=.9f*limit*w/640-2;
        while(pt>1 && hud_named_text_w(face,pt,value)>room)--pt;
        float left=sx(x)-hud_named_text_w(face,pt,value)*.5f;
        float top=sy(y)-hud_named_text_h(face,pt)*.5f;
        hud_put_named_text(reinterpret_cast<uint8_t*>(dst),w,h,face,pt,std::round(left),std::round(top),col,value,1);
    }
    void nav(string left,string right){
        text(157,431,left,20,cream,229);text(467,431,right,20,cream,248);
    }
    void note(const string& s,int y){
        if(s.empty())return;
        image("slate",65,y-14,510,28);text(320,y,s,16,cream,500);
    }
    void skills(int hero,int x,int y,int width,int height){
        string id="skills"+to_string(hero);
        image(!hero||texture(id).pixels.empty()?"skills":id,x,y,width,height);
    }
    void item(int id,int x,int y,int w0,int h0){
        if(id<0)return;
        string file="item"+to_string(id);
        if(texture(file).pixels.empty())return;
        image(file,x,y,w0,h0);
    }
};
// Compose once per seed/size. Stamps are literal Picture Maker texture crops. All writes
// stay inside the cached picture, including the two corner city footprints.
const Image& fieldMap(const Match& live,const json& ledger,int n,int seed,bool lobby,bool mini=false){
    struct Cached {int n=0,seed=-1; bool lobby=false; Image image,small;};
    static thread_local Cached cache;
    if(cache.n==n&&cache.seed==seed&&cache.lobby==lobby)return mini?cache.small:cache.image;
    cache.n=n;
    cache.seed=seed;
    cache.lobby=lobby;
    cache.small={};
    auto& field=cache.image;
    field=texture("map-field");
    Match preview;
    if(lobby&&!preview.setup(n,seed,0,ledger))return field;
    const Match& m=lobby?preview:live;
    if(m.side<=0||field.pixels.empty())return field;
    auto stamp=[&](const Image& patch,V pos,int size){
        if(patch.pixels.empty())return;
        int x=int(pos.x*field.w/m.side)-size/2;
        int y=int((1-pos.y/m.side)*field.h)-size/2;
        for(int j=std::max(0,-y);j<std::min(size,field.h-y);++j){
            const auto* row=patch.pixels.data()+(j*patch.h/size)*patch.w;
            for(int i=std::max(0,-x);i<std::min(size,field.w-x);++i)
                field.pixels[(y+j)*field.w+x+i]=row[i*patch.w/size];
        }
    };
    for(const Lane& road:m.lanes){
        const Image& edge=texture("map-mark5");
        const Image& ink=texture("map-mark"+to_string(road.region));
        // Match the approved double-width dark backing. At very high density
        // leave at least one pixel of terrain between central lane markers.
        int size=m.lanes.size()>40?2:3;
        auto follow=[&](const Image& patch,int diameter){
            int lastX=-1,lastY=-1;
            for(size_t i=1;i<road.path.size();++i){
                V from=road.path[i-1],delta=road.path[i]-from;
                int steps=std::max(1,int(std::ceil(glm::length(delta)*field.w/m.side)));
                for(int j=1;j<=steps;++j){
                    V pos=from+delta*(float(j)/steps);
                    int x=int(pos.x*field.w/m.side),y=int((1-pos.y/m.side)*field.h);
                    if(x==lastX&&y==lastY)continue;
                    stamp(patch,pos,diameter);
                    lastX=x;lastY=y;
                }
            }
        };
        follow(edge,size+2);
        follow(ink,size);
    }
    for(int team=0;team<2;++team)stamp(texture("map-"+to_string(team)),m.base[team],76);
    // Average each 6x6 tile once instead of dropping thin lanes at 108x107.
    auto& small=cache.small;
    small.w=field.w/6;
    small.h=field.h/6;
    small.pixels.resize(small.w*small.h);
    for(int y=0;y<small.h;++y)for(int x=0;x<small.w;++x){
        int r=0,g=0,b=0;
        for(int j=0;j<6;++j)for(int i=0;i<6;++i){
            auto c=field.pixels[(6*y+j)*field.w+6*x+i];
            r+=c&255;g+=(c>>8)&255;b+=(c>>16)&255;
        }
        small.pixels[y*small.w+x]=0xff000000u|(b/36<<16)|(g/36<<8)|(r/36);
    }
    return mini?small:field;
}
std::array<int,2> flank(const Match& m){
    std::array<int,2> pair{-1,-1};
    for(int i=0;i<int(m.lanes.size());++i)if(m.lanes[i].alert[0]){
        if(pair[0]<0)pair[0]=i;else pair[1]=i;
    }
    return pair;
}
void marker(Painter& p,const Match& m,int x,int y,int w,int h){
    if(m.units.empty()||m.side<=0)return;
    auto pos=m.units[m.player].pos;
    int sx=x+std::clamp(int(pos.x*w/m.side),6,w-6);
    int sy=y+h-std::clamp(int(pos.y*h/m.side),6,h-6);
    p.text(sx,sy,"+",18,cream,16);
}
}
int Interface::remap(int key)const{
    auto found=bindings.find(key);
    return found==bindings.end()?key:found->second;
}
void Interface::draw(Match& m,const json& ledger,uint32_t* px,int w,int h,const string& title){
    if(!px||w<1||h<1)return;
    screenW=w;screenH=h;
    Painter p{px,w,h};
    if(screen!=3)p.image("slate",0,0,640,480,true);
    p.image("plate"+to_string(screen),0,0,640,480);
    if(screen==1&&(n!=100||seed!=742)){
        p.blit(fieldMap(m,ledger,n,seed,true),32,66,336,336);
    }else if((screen==3||screen==4)&&!m.lanes.empty()&&(m.n!=100||m.seed!=742)){
        const auto& map=fieldMap(m,ledger,m.n,m.seed,false,screen==3);
        if(screen==3)p.blit(map,5,367,108,107);
        else p.blit(map,24,70,320,320);
    }
    const Unit none{};
    const auto& u=m.units.empty()?none:m.units[m.player];
    int l=countLanes(n);
    string teams=to_string(n)+" vs "+to_string(n);
    auto line=[&](int i,const string& txt,Color c=cream){p.text(320,100+49*i,txt,19,c);};
    auto key=[&](int action){return keyLabel(bound(*this,action));};
    auto alert=[&](int i){
        if(i<0)return string();
        return laneLabel(i)+(i*2<l?" NW":" SE")+" / "+to_string(std::max(0,m.tick-alertStart[i])/60)+"s";
    };
    for(int i=0;i<int(m.lanes.size())&&i<58;++i){
        if(!m.lanes[i].alert[0])alertStart[i]=0;
        else if(alertStart[i]<=0||alertStart[i]>m.tick)alertStart[i]=m.tick;
    }
    if(screen==1){
        if(title!="Procedural Moba"&&!title.empty()){
            p.image("slate",60,7,520,45);p.text(320,28,title,36,cream,510);
        }
        p.text(499,84,"Match setup",22,cream,215);
        p.text(501,138,!setupFocus&&editing&&typedValue<5?to_string(typedValue)+"_":teams,21,setupFocus?cream:cyan,139);
        p.text(500,202,to_string(l)+" lanes",18,cyan,222);
        p.text(500,243,to_string(l-1)+" jungle sections",18,cyan,222);
        p.text(500,284,"Seed "+to_string(seed)+(setupFocus&&editing?"_":""),18,setupFocus?cyan:cream,222);
        p.text(500,325,"One base per team",18,cream,222);
        p.text(500,358,"You + "+to_string(2*n-1)+" bots",17,cream,222);
        p.text(500,389,hints?"< Hints   On >":"< Hints   Off >",15,hints?cyan:cream,216);
    }else if(screen==2){
        p.text(320,34,"Choose Hero",26);
        for(int i=0;i<6;++i){
            int x=30+i%3*102,y=79+i/3*151;
            p.image(i==hero?"focus":"normal",x,y,96,120);
            p.image("head"+to_string(i),x+5,y+5,86,110);
            p.text(x+48,y+132,names[i],15,i==hero?cyan:cream,95);
        }
        p.image("hero"+to_string(hero),394,70,159,220);
        p.text(473,305,names[hero],20);
        p.skills(hero,366,321,216,47);
        int extra=n-std::min(n-l,3*(l-1)/2)-l;
        p.text(476,383,"<  Lane "+to_string(lane+1)+"   1 / "+(lane<extra?"2":"1")+"  >",16,cyan,220);
        p.nav("Back","Lock In");
    }else if(screen==3){
        marker(p,m,5,367,108,107);
        p.image("head"+to_string(hero),128,375,73,91);
        p.text(260,19,to_string(m.kills[0]),16,cream,24);
        p.text(320,19,timeLabel(int(m.time)),16,cream,57);
        p.text(381,19,to_string(m.kills[1]),16,cream,23);
        p.text(79,18,laneLabel(u.lane)+"  /  Level "+to_string(u.level),15,cyan,145);
        p.text(562,18,key('p')+"   "+to_string(int(u.gold))+" gold",15,cream,140);
        p.text(162,344,"HP "+to_string(int(std::max(0.f,u.hp)))+"/"+to_string(int(u.maxHp))+"  MP "+to_string(int(u.mana))+"/"+to_string(int(u.maxMana))+"  XP "+(u.level==18?"MAX":to_string(int(u.xp))+"/"+to_string(220+20*u.level)),14,cream,310);
        auto alerts=flank(m);
        for(int a=0;a<2;++a)if(alerts[a]>=0){
            p.image("slate",3,35+a*30,123,25);
            p.text(64,47+a*30,alert(alerts[a]),15,orange,119);
        }
        p.skills(hero,215,373,284,66);
        for(int k=0;k<4;++k){
            int x=249+70*k;
            if(u.cd[k]>0)p.text(x,403,to_string(int(std::ceil(u.cd[k])))+"s",18,cream,54);
            p.text(x,452,key("qwer"[k])+(u.points?" +":""),15,pendingCast==k?cyan:cream,60);
        }
        for(int k=0;k<6;++k){
            int x=518+k%3*39,y=384+k/3*43;
            p.item(u.items[k],x,y,34,34);
            p.text(x+15,y+19,u.itemCd[k]>0?to_string(int(std::ceil(u.itemCd[k])))+"s":key('1'+k),14,pendingItem==k?cyan:cream,30);
        }
        if(showStats){
            p.note("K / D / A   "+to_string(u.kills)+" / "+to_string(u.deaths)+" / "+to_string(u.assists)+"     Farm "+to_string(u.farm)+"     Towers "+to_string(u.towers),115);
            p.note("Camps "+to_string(u.camps)+"     Core damage "+to_string(int(u.coreDamage)),144);
        }
        if(commandChoice>=0)p.note("<  "+commands[commandChoice]+"   "+laneLabel(selectedLane)+"  >",300);
        else if(!u.alive())p.note("Return in "+to_string(int(std::ceil(u.respawn)))+" s",300);
        else if(u.recall>0||u.dispatch>0)p.note((u.recall>0?"Recall ":"Dispatch ")+to_string(int(std::ceil(std::max(u.recall,u.dispatch))))+" s",300);
        else if(!m.message.empty()&&hints)p.note(m.message,300);
    }else if(screen==4){
        p.text(320,34,teams+"   /   Field map",26);
        marker(p,m,24,70,320,320);
        int sel=std::clamp(selectedLane<0?lane:selectedLane,0,l-1);
        for(int region=0;region<5;++region){
            int first=-1,last=-1;
            for(int i=0;i<int(m.lanes.size());++i)if(m.lanes[i].region==region){
                if(first<0)first=i;
                last=i;
            }
            if(first>=0)p.text(484,129+region*40,two(first+1)+"-"+two(last+1)+"    "+zones[region],16,tints[region],258);
        }
        auto alerts=flank(m);
        for(int i=0;i<2;++i)if(alerts[i]>=0)p.text(484,89+240*i,alert(alerts[i])+(m.safe(alerts[i])?"  Safe":"  Unsafe"),16,orange,258);
        if(sel<int(m.lanes.size())){
            p.text(484,369,"< "+string(sel==u.lane?"Your lane ":"Lane ")+laneLabel(sel)+(m.safe(sel)?"  Safe":"  Unsafe")+" >",16,cyan,258);
            auto pos=m.lanes[sel].at(m.lanes[sel].length*.5f);
            if(m.side>0)p.text(24+int(320*pos.x/m.side),390-int(320*pos.y/m.side),laneLabel(sel),14,cyan,40);
        }
        p.nav("Back","Dispatch   4s");
    }else if(screen==5&&ledger.contains("items")&&!ledger.at("items").empty()){
        const auto& items=ledger.at("items");
        int count=int(items.size());
        shopItem=std::clamp(shopItem,0,count-1);
        const auto& item=items.at(shopItem);
        p.text(455,28,to_string(int(u.gold))+" gold    < "+to_string(shopItem/12+1)+" / "+to_string((count+11)/12)+" >",17,cream,252);
        for(int i=0;i<12;++i){
            int x=17+i%4*88,y=70+i/4*86,id=shopItem/12*12+i;
            p.image("itemNormal",x-2,y-2,80,79);
            if(id==shopItem)p.image("itemFocus",x-2,y-2,80,79);
            if(id<count)p.item(id,x+4,y+4,68,67);
        }
        p.item(shopItem,468,77,76,72);
        p.text(505,168,item.value("name",""),21,cream,231);
        string stats;
        for(const auto& el:item.at("stats").items()){
            if(!stats.empty())stats+="  ";
            stats+="+"+el.value().dump()+" "+el.key();
        }
        if(stats.size()>29){
            auto mid=stats.find("  ",stats.size()/2-6);
            if(mid!=string::npos){
                p.text(505,190,stats.substr(0,mid),14,cyan,234);
                stats=stats.substr(mid+2);
            }
        }
        p.text(505,206,stats,16,cyan,234);
        p.text(505,231,to_string(m.price(shopItem))+" gold",17);
        p.text(506,326,to_string(shopItem+1)+" of "+to_string(count),13);
        for(int i=0;i<6;++i)p.item(u.items[i],19+i*103,358,81,73);
        string detail=item.value("effect","");
        if(!detail.empty()){
            auto split=detail.size()>76?detail.rfind(' ',detail.size()/2):string::npos;
            p.text(320,split==string::npos?462:455,detail.substr(0,split),13,cream,600);
            if(split!=string::npos)p.text(320,470,detail.substr(split+1),13,cream,600);
        }
    }else if(screen==6){
        p.text(320,107,"F2   Settings",17,cyan);
        if(pauseChoice!=0||confirmExit){
            for(int i=0;i<3;++i){
                int y=178+i*111;
                p.image("slate",119,y-29,402,57);
                p.text(320,y,(i==pauseChoice?">  ":"")+string(i==0?"Resume":i==1?"Keys":confirmExit?"Confirm Menu":"Menu"),30,i==pauseChoice?cyan:cream,390);
            }
        }
    }else if(screen==7){
        p.text(320,34,"Keys",26);
        line(0,"Right click   Move or attack    /    "+key('a')+"   Attack move",cyan);
        line(1,key('q')+" "+key('w')+" "+key('e')+" "+key('r')+"   Abilities    /    "+key('1')+" - "+key('6')+"   Items");
        line(2,key('s')+"   Stop    /    "+key('b')+"   Recall    /    "+key('p')+"   Shop");
        line(3,key('m')+"   Map    /    "+key(' ')+"   Follow    /    Wheel   Zoom");
        line(4,"Alt + click   Ping    /    Enter   Team command");
        line(5,"Esc   Cancel or pause");
        p.nav("Back","Resume");
    }else if(screen==8){
        p.text(320,34,title,26);
        line(0,teams+"    /    Seed "+to_string(seed),cyan);
        line(1,names[hero]+"    /    "+laneLabel(lane)+"    /    Southwest");
        line(2,"Destroy the enemy core in the northeast.");
        line(3,"Follow your wave to bring down both towers.");
        line(4,m.n==n&&!m.lanes.empty()?"Loading jungle paths    /    Ready":"Loading jungle paths ...");
        p.text(320,434,"Esc   Cancel",18);
    }else if(screen==9){
        p.text(320,34,"Death recap",26);
        line(0,names[hero]+"    /    Return in "+to_string(int(std::ceil(u.respawn)))+" s",cyan);
        auto d=m.damageTaken;
        line(1,"Physical   "+to_string(int(d[0]))+"     Arcane   "+to_string(int(d[1]))+"     Pure   "+to_string(int(d[2])));
        line(2,"Shield absorbed "+to_string(int(m.absorbed))+"    /    Lost "+to_string(int(d[0]+d[1]+d[2]))+" HP");
        if(m.killer>=0&&m.killer<int(m.units.size())){
            const Unit& killer=m.units[m.killer];
            string source=killer.kind==Hero?names[killer.hero]:killer.kind==Camp?"Camp":killer.kind>=Outer?"Tower":"Minion";
            line(3,source+"    /    Final hit");
        }
        line(4,key('p')+"   Plan purchases    /    "+key('m')+"   Choose return lane");
        if(offer||hints)p.text(320,361,hints?"< Hints   On >":"< Hints   Off >",17,cyan);
        p.nav("Back","Spectate");
    }else if(screen==10||screen==11){
        p.text(320,259,"Match time    "+timeLabel(int(m.time)),21,cream,247);
        p.text(319,308,teams,19);
        if(!showStats&&(offer||hints))p.text(320,356,hints?"< Hints   On >":"< Hints   Off >",17,cyan);
        if(showStats){
            p.note("K / D / A   "+to_string(u.kills)+" / "+to_string(u.deaths)+" / "+to_string(u.assists)+"   Gold "+to_string(int(u.gold)),202);
            if(!m.awards.empty())p.note(m.awards[size_t(elapsed/2)%m.awards.size()],359);
        }
    }else if(screen==12){
        p.text(320,34,"Settings",26);
        auto on=[](bool x){return x?"On":"Off";};
        auto fmt=[&](int i,string s){return setting==i?"< "+s+" >":s;};
        line(0,fmt(0,"Master volume   "+to_string(master)+"%"),setting==0?cyan:cream);
        line(1,fmt(1,"Music   "+to_string(music)+"%")+"    "+fmt(2,"Effects   "+to_string(effects)+"%"),setting==1||setting==2?cyan:cream);
        line(2,fmt(3,string("Reduced motion    ")+on(reduced)),setting==3?cyan:cream);
        line(3,fmt(4,string("Team symbols    ")+on(symbols)),setting==4?cyan:cream);
        line(4,fmt(5,string("Hints    ")+on(hints))+"    /    "+fmt(6,"Remap controls"),setting>=5?cyan:cream);
        line(5,capture<0?"Select a row and use the arrows to adjust":"Press new key for "+keyLabel(actions[capture])+"    /    Arrows select    /    Esc ends");
        p.nav("Back","Apply");
    }
    if(!feedback.empty()&&m.time<feedbackUntil)p.note(feedback,screen==5?333:310);
}

bool Interface::input(Match& m,const json& ledger,int key,int x,int y){
    bool click=key==-1,right=key==-2,enter=key==SDLK_RETURN||key==SDLK_KP_ENTER,esc=key==SDLK_ESCAPE;
    int action=remap(key);
    int dir=key==SDLK_LEFT?-1:key==SDLK_RIGHT?1:0;
    int vertical=key==SDLK_UP?-1:key==SDLK_DOWN?1:0;
    x=int(std::floor((x*640.f/screenW-32)/.9f));
    y=int(std::floor((y*480.f/screenH-24)/.9f));
    auto box=[&](int a,int b,int w,int h){return x>=a&&x<a+w&&y>=b&&y<b+h;};
    auto change=[&](int s){
        screen=s;elapsed=0;feedback.clear();showStats=false;confirmExit=false;editing=false;commandChoice=-1;
        pendingCast=pendingItem=-1;
    };
    auto info=[&](string msg){feedback=msg;feedbackUntil=m.time+2;};
    auto back=esc||(click&&box(12,399,300,70));
    auto next=enter||(click&&box(313,399,315,70));
    bool alive=m.units.empty()||m.units[m.player].alive();
    int l=countLanes(n);
    if((screen==1&&(key==SDLK_H||(click&&box(389,373,222,30))))||
       ((screen==9||screen==10||screen==11)&&!showStats&&(offer||hints)&&(key==SDLK_H||(click&&box(210,338,220,39))))){
        hints=!hints;
        if(screen==9){m.coaching=hints;m.assisted|=hints;}
        if(hints&&screen!=9)hero=0;
        return true;
    }
    if(screen==1){
        if(esc&&editing){editing=false;return true;}
        if(esc||(click&&box(18,416,242,50))){exitRequested=true;return true;}
        if(enter||(click&&box(405,416,216,50))){change(2);return true;}
        if(vertical||key==SDLK_TAB){setupFocus=1-setupFocus;editing=false;}
        if(click&&box(394,112,211,58)){
            setupFocus=0;editing=false;
            dir=x<429?-1:x>=572?1:0;
        }
        if(click&&box(389,264,222,41)){setupFocus=1;editing=false;}
        int& val=setupFocus?seed:n;
        if(dir){val+=dir;editing=false;}
        if(key>='0'&&key<='9'){
            typedValue=(editing?std::min(typedValue,999999)*10:0)+key-'0';
            typedValue=std::min(typedValue,setupFocus?9999999:200);
            val=typedValue;editing=true;
        }
        if(key==SDLK_BACKSPACE){typedValue=(editing?typedValue:val)/10;val=typedValue;editing=true;}
        if(setupFocus)seed=std::clamp(seed,0,9999999);
        else {n=std::clamp(n,5,200);lane=countLanes(n)/2;}
        return true;
    }
    if(screen==2){
        if(back){change(1);return true;}
        if(next){selectedLane=lane;spectate=-1;alertStart.fill(0);change(8);return true;}
        if(click&&box(360,367,230,31))lane=(lane+l+(x<476?-1:1))%l;
        else if(key==SDLK_TAB)lane=(lane+1)%l;
        else if(click&&box(30,79,306,302))hero=(y-79)/151*3+(x-30)/102;
        else hero=(hero+6+dir+vertical*3)%6;
        return true;
    }
    if(screen==8){
        if(esc||(click&&box(230,408,180,50)))change(2);
        return true;
    }
    if(screen==3||screen==9){
        if(screen==3&&alive&&(commandChoice>=0||enter)){
            if(commandChoice<0){commandChoice=0;selectedLane=lane;}
            else if(esc||right)commandChoice=-1;
            else if(enter||(click&&box(65,286,510,28))){
                m.command(commands[commandChoice],selectedLane);
                commandChoice=-1;
            }else{
                commandChoice=(commandChoice+4+vertical)%4;
                selectedLane=(selectedLane+l+dir)%l;
            }
            return true;
        }
        if(esc&&screen==3&&(pendingCast>=0||pendingItem>=0)){
            pendingCast=pendingItem=-1;return true;
        }
        if(esc){pauseChoice=0;previous=screen;change(6);return true;}
        if(action=='p'||(click&&(screen==3?box(489,5,146,28):box(40,274,280,46)))){
            change(5);return true;
        }
        if(action=='m'||(click&&screen==9&&box(320,274,280,46))){
            selectedLane=lane;change(4);return true;
        }
        if(screen==9){
            if(next||back){
                spectate=0;
                for(int i=1;i<m.n&&i<int(m.units.size());++i)if(m.units[i].alive()){spectate=i;break;}
                change(3);
            }
            return true;
        }
        if(key==SDLK_TAB){showStats=!showStats;return true;}
        if(click||right){
            if(box(5,367,108,107)){
                auto pos=V((x-5)/108.f,1-(y-367)/107.f)*m.side;
                if(right&&alive)m.move(pos);
                else inspect=pos;
                return true;
            }
            for(int i=0;i<2;++i)if(box(3,35+i*30,123,25)){
                int target=flank(m)[i];
                if(target>=0){selectedLane=target;change(4);return true;}
            }
            if(box(215,373,284,98)){
                int k=std::clamp((x-215)/71,0,3);
                if(alive&&!m.units.empty()){
                    if(right||(y>=438&&m.units[m.player].points))m.learn(k);
                    else{pendingCast=k;pendingItem=-1;}
                }
                return true;
            }
            if(box(516,380,120,85)){
                pendingItem=(y-380)/43*3+(x-516)/40;
                pendingCast=-1;
                return true;
            }
            if(box(119,365,90,115)){if(!m.units.empty())inspect=m.units[m.player].pos;return true;}
            if(box(5,331,314,28)||box(5,5,149,28)||box(246,6,148,30))return true;
        }
        return false;
    }
    if(screen==4){
        if(back||action=='m'){change(alive?3:9);return true;}
        if(m.lanes.empty())return true;
        l=int(m.lanes.size());
        selectedLane=std::clamp(selectedLane,0,l-1);
        if(next){
            if(!alive){change(9);return true;}
            if(m.dispatch(selectedLane))change(3);
            else info(m.safe(selectedLane)?"Dispatch from home":"Unsafe destination");
            return true;
        }
        if(click&&box(24,70,320,320)){
            inspect=V((x-24)/320.f,1-(y-70)/320.f)*m.side;
            float nearest=1.e20f;
            for(int i=0;i<l;++i)for(const auto& point:m.lanes[i].path){
                float dist=glm::distance(point,inspect);
                if(dist<nearest){nearest=dist;selectedLane=i;}
            }
            return true;
        }
        if(click&&box(355,69,258,320)){
            int row=(y-69)/40;
            if(row==7)dir=x<484?-1:1;
            else if(row==0||row==6){
                int target=flank(m)[row==6?1:0];
                if(target>=0)selectedLane=target;
            }else{
                for(int i=0;i<l;++i)if(m.lanes[i].region==row-1){selectedLane=i;break;}
            }
        }
        if(dir||vertical)selectedLane=(selectedLane+dir+vertical+l)%l;
        if(click||dir||vertical)inspect=m.lanes[selectedLane].at(m.lanes[selectedLane].length*.5f);
        return true;
    }
    if(screen==5){
        if(esc||action=='p'||(click&&box(590,4,45,46))){change(alive?3:9);return true;}
        if(!ledger.contains("items")||ledger.at("items").empty())return true;
        int count=int(ledger.at("items").size());
        if(enter||(click&&box(419,247,174,65))){
            if(!alive||!m.atShop())info("Buy at home");
            else info(m.buy(shopItem)?"Purchased":"Check gold, recipe and slots");
        }else if(right&&box(14,353,612,84)){
            int slot=(x-14)/103;
            info(alive&&m.atShop()&&m.sell(slot)?"Sold":"Sell at home");
        }else if(click&&box(16,68,352,258)){
            int idx=shopItem/12*12+(y-68)/86*4+(x-16)/88;
            if(idx<count)shopItem=idx;
        }else{
            int page=key==SDLK_PAGEUP?-1:key==SDLK_PAGEDOWN?1:click&&box(323,11,268,38)?(x<455?-1:1):0;
            shopItem=(shopItem+dir+vertical*4+page*12+count*12)%count;
        }
        return true;
    }
    if(screen==6){
        if(esc){change(previous==9&&!alive?9:3);return true;}
        if(key==SDLK_F2||(click&&box(187,91,266,34))){setting=0;capture=-1;change(12);return true;}
        if(vertical){pauseChoice=(pauseChoice+3+vertical)%3;confirmExit=false;}
        if(click&&box(61,137,515,307)){
            int row=(y-137)/110;
            if((y-137)%110>=89)return true;
            pauseChoice=row;
        }else if(!enter)return true;
        if(pauseChoice==0)change(previous==9&&!alive?9:3);
        else if(pauseChoice==1)change(7);
        else if(confirmExit)change(1);
        else confirmExit=true;
        return true;
    }
    if(screen==7){
        if(back)change(6);
        else if(next)change(previous==9&&!alive?9:3);
        return true;
    }
    if(screen==12){
        if(capture>=0){
            if(esc||enter||click)capture=-1;
            else if(dir||vertical)capture=(capture+dir+vertical+int(actions.size()))%int(actions.size());
            else if(key==' '||(key>='a'&&key<='z')||(key>='0'&&key<='9')){
                int old=bound(*this,actions[capture]);
                int prior=remap(key);
                bindings[old]=prior;
                bindings[key]=actions[capture];
                capture=-1;
            }
            return true;
        }
        if(back||(click&&box(313,399,315,70))){change(6);return true;}
        if(vertical)setting=(setting+vertical+7)%7;
        if(click&&box(40,76,560,245)){
            int row=(y-76)/49;
            setting=row==0?0:row==1?(x<320?1:2):row==2?3:row==3?4:x<320?5:6;
            dir=x<(setting==1?205:setting==2?435:320)?-1:1;
        }
        if(enter&&setting!=6){change(6);return true;}
        if(dir||enter){
            if(setting<3){
                int& volume=setting==0?master:setting==1?music:effects;
                volume=std::clamp(volume+dir*5,0,100);
            }else if(setting==3)reduced=!reduced;
            else if(setting==4)symbols=!symbols;
            else if(setting==5){hints=!hints;m.coaching=hints;m.assisted|=hints;}
            else capture=0;
        }
        return true;
    }
    if(screen==10||screen==11){
        if(key==SDLK_TAB)showStats=!showStats;
        if(esc||(click&&box(18,382,287,55)))change(1);
        else if(enter||(click&&box(340,382,278,55)))change(2);
        return true;
    }
    return false;
}
}

