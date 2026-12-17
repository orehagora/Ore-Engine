#include "pm_frontier.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <map>
#include <queue>
#include <random>
#include <unordered_map>
#include <utility>
#include <unordered_set>

namespace PM {
namespace {
constexpr float dt=1.f/60;
constexpr int heavyEveryWaveTick=30*60*60;
float sq(V p){return glm::dot(p,p);}
float len(V p){return std::sqrt(sq(p));}
V dir(V p){return p/std::max(.0001f,len(p));}
float dotRange(V p,V a,V b){return std::clamp(glm::dot(p-a,b-a)/std::max(.0001f,sq(b-a)),0.f,1.f);}
V project(V p,V a,V b){return a+(b-a)*dotRange(p,a,b);}
int key(int x,int y){return (x+512)*65536+y+512;}
int cell(float x){return int(std::floor(x/16));}
#include "pm_flanking.inl"
bool waveUnit(const Unit& u){return u.kind>=Melee&&u.kind<=Heavy;}
float radius(const Unit& u){return u.kind==Core?4.f:u.kind==Inhibitor?1.f:u.kind>=Outer?1.55f:u.kind==Hero?.45f:u.kind==Camp?.7f:.35f;}
int itemId(const std::string& id){
    if(id.size()!=3||id[1]<'0'||id[1]>'9'||id[2]<'0'||id[2]>'9')return -1;
    int k=(id[1]-'0')*10+id[2]-'0';
    return id[0]=='b'&&k<16?k:id[0]=='m'&&k<16?16+k:id[0]=='f'&&k<64?32+k:-1;
}
struct Stats {
    float hp=0,mana=0,armor=0,res=0,atk=0,reach=0,period=60,power=0,regen=0,flow=0,
          speed=0,move=0,crit=0,care=0,pierce=0,breach=0,haste=0,resolve=0;
};
constexpr Stats heroes[]={{940,330,42,32,60,2,72},{650,510,20,30,48,8,66},{690,370,24,24,58,8,54},
                          {720,490,26,32,46,7,66},{730,460,25,31,50,7,66},{870,320,36,26,68,2,63}};
struct Ability {int mana,cool,tell;float range;};
constexpr Ability kits[6][4]={
    {{35,6,14,3},{50,12,10,5},{45,10,12,5},{90,75,42,5}},
    {{40,5,12,12},{60,10,32,10},{45,12,10,4},{100,70,60,10}},
    {{30,5,10,13},{35,12,8,10},{45,11,6,5},{80,65,36,12}},
    {{45,6,14,11},{55,9,12,8},{55,13,30,10},{110,80,24,10}},
    {{40,6,15,12},{55,11,30,10},{50,12,12,0},{100,75,48,10}},
    {{30,5,15,3},{40,12,9,0},{45,10,12,4},{90,70,36,4}}
};
using Bag=std::array<int,6>;
struct Item {int cost=0,cd=0;std::vector<int> parts; Stats stats;};
struct HeroData {
    int shelterUntil=0;
    std::array<int,64> ready{};
    std::array<int,3> procs{};
    int guard=0,armor=0,resist=0,haste=0,chill=0,boost=0,shieldEnd=0,arcEnd=0,
        dashHit=0,spellHit=0,magicHit=0,lastCrit=0,anti=0,silence=0,itemCC=0,
        count=0,hits=0,lastHit=0,received=0,lastReceived=0,casts=0,lastCast=0,lastVictim=-1,
        reveal=0,lastHidden=0,trail=0,zone=-1,order=-1,orderEnd=0,normalLane=-1,healWindow=0;
    float walked=0,arc=0,bonusMove=0,itemHeal=0,itemShield=0;
    std::vector<std::pair<int,int>> helpers;
    std::vector<int> build;
    FlankTravel flank;
    std::vector<V> approach;
    int approachTarget=-1,previousEnemy=-1,observedAt=-10000;
    V observed{};
    bool approachByRoad=false;
};
struct Brain {
    Stats stats;
    int next=0,release=0,slot=-1,victim=-1,manual=-1,gate=-1,controlEnd=0,ccCount=0,
        immune=0,slowEnd=0,safeUntil=0,lastCombat=-10000,lastDamaged=-10000,dashEnd=0,focus=-1,aggro=0,blockedUntil=0,
        generation=0,decide=0,route=-1,trail=-1,spawnTick=0;
    V aim{},home{},dash{};
    bool ordered=false,attackMove=false,seen[2]{},reset=false,advance=true;
    float slow=0,progressGoal=0;
};
struct Pulse {
    int source,target,at,left,code,channel;
    float amount,r;
    V p;
    int generation=0;
};
struct Shot {
    int source,target,generation,code;
    V p,end;
    float speed,damage;
};
struct Eye {V pos;int team,until;float r;};
}
struct State {
    FrontierCache frontier;
    std::unordered_map<int,std::vector<std::pair<int,int>>> credits;
    std::unordered_set<int> cleared;
    std::vector<Brain> ai;
    std::vector<HeroData> hero;
    std::array<Item,96> data{};
    std::vector<Shot> shots;
    std::vector<Pulse> pulses;
    std::vector<Eye> eyes;
    std::unordered_map<int,std::vector<int>> grid;
    std::mt19937 rng;
    int extent=0;
    double carry=0;
    int lastPing=-1000;
    std::vector<std::array<float,2>> fronts;
    std::vector<int> recycle;
    int add(Match& m,Unit u,Stats st){
        int i=int(m.units.size());
        if(!recycle.empty()){i=recycle.back();recycle.pop_back();}
        u.id=i;u.maxHp=u.hp=st.hp;u.maxMana=u.mana=st.mana;
        u.goal=u.pos;u.face=dir(m.base[u.team==0?1:0]-u.pos);
        Brain b;b.stats=st;b.home=u.pos;b.spawnTick=m.tick;
        if(i==int(m.units.size())){m.units.push_back(u);ai.push_back(b);}
        else{b.generation=ai[i].generation+1;ai[i]=b;m.units[i]=u;}
        return i;
    }
    void index(const Match& m){
        for(auto& pair:grid)pair.second.clear();
        for(auto& u:m.units)if(u.alive())grid[key(cell(u.pos.x),cell(u.pos.y))].push_back(u.id);
    }
    template<class F> void nearby(const Match& m,V p,float r,F fn) const {
        for(int x=cell(p.x-r);x<=cell(p.x+r);++x)for(int y=cell(p.y-r);y<=cell(p.y+r);++y){
            auto it=grid.find(key(x,y));if(it==grid.end())continue;
            for(int i:it->second)if(m.units[i].alive()&&sq(m.units[i].pos-p)<=r*r)fn(i);
        }
    }
};
V Lane::at(float d)const{
    if(path.empty())return V{};
    if(d<=0)return path.front();
    if(d>=length)return path.back();
    auto i=std::lower_bound(dist.begin(),dist.end(),d)-dist.begin();
    return glm::mix(path[i-1],path[i],(d-dist[i-1])/(dist[i]-dist[i-1]));
}
namespace {
using Json=nlohmann::json;
struct Game {
    Match& m;State& s;
    explicit Game(Match& world):m(world),s(*world.sim){}
    bool valid(int i)const{return i>=0&&i<int(m.units.size())&&m.units[i].alive();}
    int nextStructure(const Lane& lane,int team)const{
        for(int id:{lane.outer[team],lane.inner[team],lane.inhibitor[team]})if(valid(id))return id;
        return m.core[team];
    }
    bool siegeAdvance(const Unit& u)const{
        return m.n==120&&u.kind==Heavy&&(u.superMinion||m.tick>=heavyEveryWaveTick);
    }
    bool pastInhibitor(const Unit& u,const Unit& v)const{
        if(m.n!=120||!waveUnit(u))return false;
        int id=m.lanes[u.lane].inhibitor[1-u.team];
        if(!valid(id))return false;
        const V delta=v.pos-m.units[id].pos;
        return (delta.x+delta.y)*(u.team?-1.f:1.f)>0;
    }
    void emit(const std::string& type,int a,int b=-1,float value=0){
        if(m.events.size()>=160)m.events.erase(m.events.begin(),m.events.begin()+64);
        m.events.push_back({m.tick,a,b,type,value,m.units[b>=0?b:a].pos});
    }
    void award(const std::string& name){
        if(std::find(m.awards.begin(),m.awards.end(),name)==m.awards.end())m.awards.push_back(name);
    }
    bool routes(const Json& ledger){
        int L=std::max(3,(2*m.n+9)/7),r=s.extent=std::max(200,76*(L-1)),cut=int(std::nearbyint(.38*r));
        int junglers=std::min(m.n-L,3*(L-1)/2);
        double side=r*(std::sqrt(2.)+.178);
        m.lanes.resize(L);s.fronts.resize(L);
        std::vector<std::vector<glm::dvec2>> raw(L);
        std::mt19937 gen(m.seed);
        double gap2=1600;
        for(int k=0;k<L;k++){
            auto& lane=m.lanes[k];lane.assigned=1+(k<m.n-junglers-L);
            int ref=1+29*(2*k+1)/(2*L);
            lane.region=(ref>6)+(ref>12)+(ref>17)+(ref>23);
            double bends[3];
            for(int j=0;j<3;j++)bends[j]=ledger.contains("bends")&&ledger["bends"].size()>size_t(k)?
                ledger.at("bends").at(k).at(j).get<double>():gen()/2147483648.-1.;
            double q=1.-2.*k/(L-1);
            auto& road=raw[k];road.reserve(2*r+1);
            for(int i=-r;i<=r;i++){
                double t=1.-std::abs(i)/double(r),w=std::max(t-.9,0.);
                double curve=.056*std::sin(12*t+q*3.7+m.seed*.11)+.025*std::sin(23*t-q*4.1);
                double detail=(bends[0]*std::sin(9*t)+bends[1]*std::cos(20*t)+bends[2]*std::sin(27*t))*.095/(L-1);
                double v=r*(t-5*w*w)*(std::tan(.76*q)+16*t*t*(1-t)*(1-t)*((1-q*q)*(curve+detail)-.044*std::pow(q,5)*std::pow(std::sin(7*t),2)));
                road.push_back({side/2+(i-v)/std::sqrt(2.),side/2+(i+v)/std::sqrt(2.)});
                if(k&&i>-r&&i<r&&raw[k-1][i+r].y<=road.back().y)return false;
            }
            if(k)for(int i=cut;i<=2*r-cut;i++)for(int j=std::max(cut+((i-cut)&1),i-80);j<=std::min(2*r-cut,i+80);j+=2){
                auto delta=road[i]-raw[k-1][j];
                gap2=std::min(gap2,glm::dot(delta,delta));
            }
        }
        if(gap2<1)return false;
        double scale=40/std::sqrt(gap2);m.side=float(side*scale);
        m.base[0]=V(float(.089*r*scale));m.base[1]=V(m.side)-m.base[0];
        for(int k=0;k<L;k++){
            auto& l=m.lanes[k];double d=0;
            for(auto p:raw[k]){
                V v(p*scale);
                if(!std::isfinite(v.x+v.y)||std::min(v.x,v.y)<0||std::max(v.x,v.y)>m.side)return false;
                if(!l.path.empty())d+=len(v-l.path.back());
                l.path.push_back(v);l.dist.push_back(float(d));
            }
            l.length=float(d);
            if(len(l.path.front()-m.base[0])>.02f||len(l.path.back()-m.base[1])>.02f)return false;
            if(k)for(int sign:{-1,1}){
                int j=r+sign*int(std::nearbyint(r*(.17+.39*(((k-1)*13LL+m.seed)%19)/18)));
                V a=m.lanes[k-1].path[j],b=l.path[j],c=(a+b)*.5f;
                if(len(b-a)<36)return false;
                m.trails.push_back({a,c,b,k-1,-1});
                V u=dir(b-a),v(-u.y,u.x);
                if(m.n!=120){m.cover.push_back({c+12.f*v,1.2f});m.cover.push_back({c-12.f*v,1.2f});}
            }
        }
        return true;
    }
    float along(int k,V p)const{
        auto& l=m.lanes[k];
        float index=(p.x+p.y-2*m.base[0].x)/(m.side-2*m.base[0].x)*s.extent;
        int a=std::clamp(int(index),0,2*s.extent-1);
        return glm::mix(l.dist[a],l.dist[a+1],std::clamp(index-a,0.f,1.f));
    }
    V gate(int team,int k)const{
        auto& l=m.lanes[k];return l.at(team?l.length-12:12);
    }
    bool shop(const Unit& u)const{
        if(!u.alive()||u.kind!=Hero)return false;
        const V p=(u.pos-m.base[u.team])*(u.team?-1.f:1.f);
        return sq(p-V(-10,-10))<=25.1f||sq(p-V(-9,3))<=4.01f||sq(p-V(2,-11))<=9.01f;
    }
    void stats(Unit& u){
        Stats a=heroes[u.hero];int n=u.level-1;
        a.hp+=80*n;a.mana+=24*n;a.armor+=3*n;a.res+=2*n;a.atk+=4*n;a.regen=3;a.flow=4;
        for(int id:u.items)if(id>=0){
            auto& x=s.data[id].stats;
            a.hp+=x.hp;a.mana+=x.mana;a.armor+=x.armor;a.res+=x.res;a.atk+=x.atk;a.power+=x.power;
            a.regen+=x.regen;a.flow+=x.flow;a.speed+=x.speed;a.move+=x.move;a.crit+=x.crit;a.care+=x.care;
            a.pierce+=x.pierce;a.breach+=x.breach;a.haste+=x.haste;a.resolve+=x.resolve;
        }
        a.speed=std::min(a.speed,80.f);a.move=std::min(a.move,25.f);a.crit=std::min(a.crit,75.f);
        a.care=std::min(a.care,30.f);a.haste=std::min(a.haste,60.f);a.resolve=std::min(a.resolve,35.f);
        s.ai[u.id].stats=a;u.maxHp=a.hp;u.maxMana=a.mana;u.hp=std::min(u.hp,a.hp);u.mana=std::min(u.mana,a.mana);
    }
    int consume(Bag& bag,int id){
        auto it=std::find(bag.begin(),bag.end(),id);
        if(it!=bag.end()){*it=-1;return s.data[id].cost;}
        int value=0;for(int part:s.data[id].parts)value+=consume(bag,part);return value;
    }
    int price(Bag& bag,int id){
        if(id<0||id>=96||!s.data[id].cost||(id>=32&&std::find(bag.begin(),bag.end(),id)!=bag.end()))return -1;
        int cost=s.data[id].cost;for(int part:s.data[id].parts)cost-=consume(bag,part);
        auto slot=std::find(bag.begin(),bag.end(),-1);if(slot==bag.end())return -1;
        *slot=id;return cost;
    }
    bool buy(Unit& u,int id){
        Bag bag=u.items;int cost=price(bag,id);
        if(cost<0||u.gold<cost||!shop(u))return false;
        u.gold-=cost;u.items=bag;stats(u);if(u.id==0)emit("buy",0,-1,float(id));return true;
    }
    bool learn(Unit& u,int slot){
        if(slot<0||slot>=4||!u.points)return false;
        int rank=u.rank[slot];if(slot==3?(rank>=3||u.level<6+rank*5):(rank>=5||u.level<1+rank*2))return false;
        u.points--;u.rank[slot]++;return true;
    }
    void equip(Unit& u){
        while(u.points>0){bool spent=false;for(int k:{3,0,2,1})if(learn(u,k)){spent=true;break;}if(!spent)break;}
        if(!shop(u))return;
        for(int id:s.hero[u.id].build)if(std::find(u.items.begin(),u.items.end(),id)==u.items.end()){
            if(buy(u,id))continue;
            for(int part:s.data[id].parts)if(std::find(u.items.begin(),u.items.end(),part)==u.items.end()){
                if(!buy(u,part))for(int leaf:s.data[part].parts)if(std::find(u.items.begin(),u.items.end(),leaf)==u.items.end())buy(u,leaf);
                break;
            }
            break;
        }
    }
    void actors(int pick,int selected,const Json& ledger){
        const char* roles[]={"Vanguard","Caster","Marksman","Support","Controller","Skirmisher"};
        std::vector<std::pair<int,int>> seats;
        int L=int(m.lanes.size()),r=s.extent;
        for(int k=0;k<L;k++)for(int j=0;j<m.lanes[k].assigned;j++)seats.emplace_back(k,-1);
        for(int j=0;int(seats.size())<m.n;j++)seats.emplace_back(j<L-1?j:2*(j-L+1)+1,j<L-1?j:2*(j-L+1)+1);
        if(selected<0||selected>=L)selected=L/2;
        std::iter_swap(seats.begin(),std::find(seats.begin(),seats.end(),std::pair<int,int>{selected,-1}));
        s.hero.resize(2*m.n);
        for(int t=0;t<2;t++)for(int i=0;i<m.n;i++){
            Unit u;u.team=t;u.lane=seats[i].first;u.jungle=seats[i].second;
            u.hero=i==0&&!t?pick:int(s.rng()%6);
            // Keep a clear center for the local hero. Phyllotaxis avoids identical spawn points.
            float theta=2.399963f*i;
            float spread=i?1.7f+3.15f*std::sqrt(float(i)/m.n):0;
            u.pos=m.base[t]+(V(-10.f)+V(std::cos(theta),std::sin(theta))*spread)*(t?-1.f:1.f);
            u.progress=t?m.lanes[u.lane].length:0;
            if(m.n==120)u.pos=legalPoint(u.pos,u.pos);
            int id=s.add(m,u,heroes[u.hero]);s.ai[id].safeUntil=180;
            auto& h=s.hero[id];h.normalLane=u.lane;
            if(ledger.contains("builds")){
                for(const auto& p:ledger.at("builds").at(u.jungle>=0?"Jungler":roles[u.hero]).at("order")){
                    int k=itemId(p.get<std::string>());if(k>=32)h.build.push_back(k);
                }
            }
            stats(m.units[id]);if(id)equip(m.units[id]);
        }
        for(int t=0;t<2;t++){
            Unit u;u.team=t;u.kind=Core;u.pos=m.base[t];
            // The final courtyard is shared. Adding lanes also adds defenders
            // there, so core durability grows less than the number of fronts.
            m.core[t]=s.add(m,u,{9000.f+150*(L-3),0,80});
            for(int k=0;k<L;k++){
                auto& l=m.lanes[k];u.lane=k;
                for(int j=0;j<2;j++){
                    int a=int(r*(j?.69:.39));if(t)a=2*r-a;
                    V d=dir(l.path[a+1]-l.path[a-1])*(t?-1.f:1.f);
                    u.kind=j?Outer:Inner;u.pos=l.path[a]+V(-d.y,d.x)*4.5f;u.progress=l.dist[a];
                    (j?l.outer[t]:l.inner[t])=s.add(m,u,{j?3800.f:5200.f,0,60,0,165,11,60});
                }
                if(m.n==120){
                    float offset=14.f+6.f*(k%4);
                    u.kind=Inhibitor;u.progress=t?l.length-offset:offset;u.pos=l.at(u.progress);
                    l.inhibitor[t]=s.add(m,u,{3500,0,60});
                }
            }
        }
        for(auto& tr:m.trails){
            Unit u;u.team=2;u.kind=Camp;u.pos=tr.center;u.lane=u.jungle=tr.lane;
            if(m.n==120)u.pos=legalPoint(u.pos,u.pos);
            tr.camp=s.add(m,u,{1100,0,15,15,55,2,90});auto& b=m.units[tr.camp];b.hp=0;b.respawn=20;
        }
        s.index(m);
    }
    void spawn(){
        ++m.wave;
        float f=1+.08f*(m.tick/10800);
        bool heavy=m.tick>=heavyEveryWaveTick||(m.tick>=72000?m.wave%2==0:m.wave%5==0);
        // Larger shared courtyards concentrate fire from several adjacent lanes.
        // Late heavy waves provide a durable escort, with the same scaling on both sides.
        float pressure=std::sqrt((m.n-5)/95.f)*std::clamp((m.time-1080.f)/600.f,0.f,1.f);
        if(m.coaching&&m.n==5)pressure=std::max(.08f,pressure);
        for(int t=0;t<2;t++)for(int k=0;k<int(m.lanes.size());k++){
            const auto& lane=m.lanes[k];
            int inhibitor=lane.inhibitor[1-t];
            bool super=inhibitor>=0&&!valid(inhibitor);
            for(int j=0;j<4+heavy+super;j++){
                Unit u;u.team=t;u.lane=k;u.kind=j<3?Melee:j==3?Ranged:Heavy;
                u.superMinion=j>=4+heavy;
                u.progress=t?lane.length-12:12;u.pos=gate(t,k);
                Stats st{(j<3?390.f:j==3?260.f:850.f)*f,0,0,0,(j<3?32.f:j==3?42.f:70.f)*f,
                         j<3?1.5f:j==3?6.f:5.f,j<3?75.f:j==3?90.f:105.f};
                if(u.kind==Heavy)st.hp*=1+4*pressure;
                if(u.superMinion){st.hp*=1.75f;st.atk*=1.5f;}
                int id=s.add(m,u,st);s.ai[id].route=j;
            }
        }
        emit("wave",0,-1,float(m.wave));
    }
    bool los(V a,V b)const{
        if(m.n==120)return !s.frontier.trace(a,b,0).hit;
        for(auto& c:m.cover)if(sq(c.pos-a)<=sq(b-a)+5&&sq(project(c.pos,a,b)-c.pos)<c.radius*c.radius)return false;
        return true;
    }
    bool sight(int id,int team)const{
        auto& u=m.units[id];if(u.team==team||u.kind>=Outer)return true;
        if(u.kind==Hero&&s.hero[id].reveal>m.tick)return true;
        for(auto& e:s.eyes)if(e.team==team&&e.until>m.tick&&sq(e.pos-u.pos)<e.r*e.r&&
            (m.n!=120||los(e.pos,u.pos)))return true;
        bool seen=false;
        s.nearby(m,u.pos,15,[&](int j){
            auto& v=m.units[j];if(seen||v.team!=team)return;
            float r=v.kind==Hero?15.f:v.kind>=Outer?14.f:9.f;
            if(sq(u.pos-v.pos)<=r*r&&los(u.pos,v.pos))seen=true;
        });return seen;
    }
    std::vector<int> area(Unit& a,V p,float r,bool ally=false,int cap=4,bool includeWaves=true){
        std::vector<int> ids;
        s.nearby(m,p,r,[&](int j){
            auto& v=m.units[j];
            if(v.kind>=Outer||ally!=(v.team==a.team)||(ally&&v.kind!=Hero)||(!includeWaves&&waveUnit(v))||!los(p,v.pos))return;
            ids.push_back(j);
        });
        auto weight=[&](int i){auto& v=m.units[i];return ally?v.hp/v.maxHp:sq(v.pos-p);};
        std::sort(ids.begin(),ids.end(),[&](int i,int j){float x=weight(i),y=weight(j);return x==y?i<j:x<y;});
        if(int(ids.size())>cap)ids.resize(cap);return ids;
    }
    bool escort(const Unit& v,int team,int lane=-1)const{
        bool yes=false;
        s.nearby(m,v.pos,v.kind==Core?15:12,[&](int i){
            const auto& a=m.units[i];
            if(!waveUnit(a)||a.team!=team||(lane>=0&&a.lane!=lane)||(v.kind!=Core&&a.lane!=v.lane))return;
            if(nextStructure(m.lanes[a.lane],v.team)==v.id)yes=true;
        });return yes;
    }
    bool siegeEscort(const Unit& a,const Unit& v)const{
        return escort(v,a.team,m.n==120&&waveUnit(a)?a.lane:-1);
    }
    void reward(Unit& u,int gold,int xp){
        u.gold+=gold;u.xp+=xp;
        while(u.level<18&&u.xp>=240+20*(u.level-1)){
            u.xp-=240+20*(u.level-1);u.level++;u.points++;stats(u);
            if(u.alive()){u.hp+=80;u.mana+=24;}
            if(!u.id)emit("level",0,-1,float(u.level));
            if(u.id||m.autoplay)equip(u);
        }
    }
    void assist(Unit& v,int id){
        if(v.kind!=Hero&&v.kind!=Camp&&v.kind<Outer)return;
        auto& list=s.credits[v.id];for(auto& p:list)if(p.first==id){p.second=m.tick;return;}list.emplace_back(id,m.tick);
    }
    bool ready(Unit& u,int f)const{
        return u.kind==Hero&&s.hero[u.id].ready[f]<=m.tick&&std::find(u.items.begin(),u.items.end(),32+f)!=u.items.end();
    }
    void spend(Unit& u,int f){s.hero[u.id].ready[f]=m.tick+60*s.data[32+f].cd;}
    void heal(Unit& a,Unit& v,float x,bool item=false){
        if(v.kind!=Hero||!v.alive())return;
        auto& h=s.hero[v.id];x*=1+s.ai[a.id].stats.care/100;
        if(h.anti>m.tick)x*=.65f;
        if(item){
            if(h.healWindow<=m.tick){h.itemHeal=0;h.healWindow=m.tick+180;}
            x=std::clamp(x,0.f,std::max(0.f,.15f*v.maxHp-h.itemHeal));h.itemHeal+=x;
        }
        v.hp=std::min(v.maxHp,v.hp+x);
        if(a.id!=v.id&&ready(a,50)){h.haste=m.tick+240;spend(a,50);}
    }
    void shield(Unit& a,Unit& v,float x,int seconds,bool item=false){
        if(v.kind!=Hero)return;
        auto& h=s.hero[v.id];x*=1+s.ai[a.id].stats.care/100;
        if(item)x=std::min(x,.15f*v.maxHp);
        if(x>=v.shield){
            v.shield=x;h.shieldEnd=m.tick+seconds*60;
            h.shelterUntil=(!item&&a.id==0&&a.hero==0&&v.id!=0)?h.shieldEnd:0;
        }
        if(a.id!=v.id&&ready(a,51)){spend(a,51);pulse(a,v.pos,3,65,1);}
    }
    void boost(Unit& a,float amount,int ticks){
        auto& h=s.hero[a.id];h.boost=m.tick+ticks;h.bonusMove=amount;
    }
    void slow(Unit& a,float amount,int ticks){
        auto& b=s.ai[a.id];a.slow=std::max(a.slow,amount);b.slowEnd=std::max(b.slowEnd,m.tick+ticks);
    }
    bool control(Unit& a,Unit& v,float duration,int type,bool item=false){
        auto& b=s.ai[v.id];if(!v.alive()||v.kind>=Outer||b.immune>m.tick)return false;
        if(item){
            if(v.kind!=Hero||s.hero[v.id].itemCC>m.tick)return false;
            s.hero[v.id].itemCC=m.tick+240;
        }
        if(m.tick>=b.controlEnd){b.ccCount=0;b.controlEnd=m.tick+240;}
        duration*=(1-b.stats.resolve*.01f)/(1<<std::min(2,b.ccCount));
        if(++b.ccCount>=3)b.immune=m.tick+int(60*duration)+120;
        v.recall=v.dispatch=0;
        if(type==0){v.stun=duration;b.release=0;}
        if(type==1)v.root=duration;
        if(type==2&&v.kind==Hero){s.hero[v.id].silence=m.tick+int(60*duration);if(b.slot>=0)b.release=0;}
        if(type==1&&ready(a,29)){spend(a,29);pulse(a,v.pos,3,65,1);}
        if(type==1&&ready(v,36)){spend(v,36);boost(v,25,180+int(60*duration));}
        if(!type&&ready(v,39)){spend(v,39);for(int j:area(v,v.pos,4,false,4,false))if(m.units[j].kind==Hero)s.hero[j].chill=m.tick+180;}
        if(ready(a,44)){auto ids=area(a,a.pos,6,true,1);if(!ids.empty()){spend(a,44);heal(a,m.units[ids[0]],95,true);}}
        return true;
    }
    void death(Unit& a,Unit& v){
        v.hp=0;v.action=6;v.actionFrame=0;v.moving=v.transit=false;
        auto& b=s.ai[v.id];b.release=0;b.ordered=false;v.target=-1;v.recall=v.dispatch=0;
        if(v.kind==Core){
            if(m.winner<0){
                m.winner=a.team;
                emit("victory",a.id,v.id);
                if(a.team==0&&m.units[0].coreDamage>0)award("Breakthrough");
            }
            return;
        }
        if(v.kind==Hero){
            if(m.n==120)releaseFlank(v);
            v.deaths++;v.respawn=float(6+2*v.level);v.shield=v.stun=v.root=v.slow=0;
            if(a.team<2)m.kills[a.team]++;
            if(a.kind==Hero){a.kills++;reward(a,180,160);}
            int n=0;for(auto [i,t]:s.credits[v.id])if(i!=a.id&&m.tick-t<=480&&n++<3){m.units[i].assists++;reward(m.units[i],70,80);}
            bool helped=a.id==0;
            for(auto [i,t]:s.credits[v.id])if(!i&&m.tick-t<=480)helped=true;
            if(helped&&v.team==1)for(auto& l:m.lanes){auto& tower=m.units[l.inner[0]];if(tower.alive()&&tower.hp<tower.maxHp&&sq(tower.pos-v.pos)<=225&&m.tick-s.ai[tower.id].lastDamaged<=600)award("Hold the Gate");}
            emit("kill",a.id,v.id);
        }else{
            int gold=0,xp=0;
            if(v.kind==Camp){
                v.respawn=35;gold=220+(v.marked?150:0);xp=190+(v.marked?120:0);
                if(a.kind==Hero){
                    a.camps++;if(ready(a,57)){spend(a,57);heal(a,a,100,true);boost(a,15,300);}
                    if(a.id==0){s.cleared.insert(v.id);if(s.cleared.count(m.trails[2*v.lane].camp)&&s.cleared.count(m.trails[2*v.lane+1].camp))award("Trail Keeper");}
                }
                v.marked=false;
            }else if(v.kind>=Outer){gold=xp=120;emit(v.kind==Inhibitor?"inhibitor":"tower",a.id,v.id);}
            else{
                gold=v.kind==Heavy?60:v.kind==Ranged?40:30;xp=v.kind==Heavy?75:v.kind==Ranged?44:32;
                if(a.kind==Hero){a.farm++;a.gold+=10;if(a.id==0)award("First Harvest");}
            }
            std::vector<std::pair<float,int>> ids;
            s.nearby(m,v.pos,v.kind>=Outer?15:14,[&](int i){
                auto& h=m.units[i];if(h.kind!=Hero||h.team!=a.team)return;
                if(!waveUnit(v)&&!std::any_of(s.credits[v.id].begin(),s.credits[v.id].end(),[&](auto q){return q.first==i&&m.tick-q.second<=(v.kind>=Outer?900:480);}))return;
                ids.emplace_back(i==a.id?-1.f:sq(v.pos-h.pos),i);
            });
            std::sort(ids.begin(),ids.end());int limit=v.kind>=Outer?4:2;
            for(auto [d,i]:ids){if(limit--<=0)break;reward(m.units[i],gold,xp);if(v.kind==Outer||v.kind==Inner)m.units[i].towers++;}
        }
        s.credits.erase(v.id);
    }

    void pulse(Unit& a,V p,float r,float amount,int channel){
        for(int i:area(a,p,r,false,4,false))if(m.units[i].kind==Hero)hit(a,m.units[i],amount,channel,2);
    }
    void timed(Unit& a,Unit& v,int code,float amount,int count,int channel){
        for(auto& p:s.pulses)if(p.code==code&&p.target==v.id){p.left=count;return;}
        s.pulses.push_back({a.id,v.id,m.tick+60,count,code,channel,amount,0,v.pos,s.ai[v.id].generation});
    }
    void triggered(Unit& a,Unit& v,bool spell,bool crit,float before){
        auto& h=s.hero[a.id];auto& b=s.hero[v.id];
        if(!spell){
            h.count++;
            h.hits=h.lastVictim==v.id&&m.tick-h.lastHit<=240?h.hits+1:1;h.lastVictim=v.id;h.lastHit=m.tick;
        }
        for(int id:a.items){
            int f=id-32;if(f<0||!ready(a,f)||!v.alive())continue;
            bool used=true;
            if(!spell)switch(f){
                case 0:if(h.count%4==0){hit(a,v,70,1,2);int n=0;for(int i:area(a,v.pos,3,false,4,false))if(i!=v.id&&m.units[i].kind==Hero&&n++<2)hit(a,m.units[i],70,1,2);}else used=false;break;
                case 1:if(m.tick<h.lastHidden)hit(a,v,105,0,2);else used=false;break;
                case 2:if(crit)boost(a,18,120);else used=false;break;
                case 3:timed(a,v,f,30,3,1);break;
                case 4:if(h.walked>=18){slow(v,.25f,120);h.walked=0;}else used=false;break;
                case 5:hit(a,v,std::min(115.f,v.maxHp*.04f),0,2);break;
                case 8:if(before>.75f*v.maxHp)shield(a,a,140,3,true);else used=false;break;
                case 9:if(h.hits>=3){heal(a,a,85,true);h.hits=0;}else used=false;break;
                case 10:if(h.dashHit>m.tick)hit(a,v,95,0,2);else used=false;break;
                case 11:if(before<.3f*v.maxHp)timed(a,v,f,55,2,0);else used=false;break;
                case 13:if(h.spellHit>m.tick){a.mana=std::min(a.maxMana,a.mana+70);hit(a,v,70,0,2);}else used=false;break;
                case 14:if(v.hp<65)hit(a,v,65,2,2);else used=false;break;
                case 15:used=crit&&v.slow>0&&control(a,v,.7f,1,true);break;
                case 37:if(h.lastCrit>m.tick)heal(a,a,110,true);else used=false;break;
                case 56:hit(a,v,45,0,2);break;
                case 60:if(h.trail>m.tick)timed(a,v,f,40,2,1);else used=false;break;
                default:used=false;
            }else switch(f){
                case 16:if(a.mana>=a.maxMana*.6f)hit(a,v,95,1,2);else used=false;break;
                case 17:timed(a,v,f,35,3,1);break;
                case 18:if(v.moving){a.mana=std::min(a.maxMana,a.mana+90);slow(v,.2f,120);}else used=false;break;
                case 19:{int n=0;for(int i:area(a,v.pos,4,false,4,false))if(i!=v.id&&m.units[i].kind==Hero&&n++<3)hit(a,m.units[i],80,1,2);used=n>0;break;}
                case 21:if(h.magicHit>m.tick)hit(a,v,90,1,2);else used=false;break;
                case 22:timed(a,v,f,std::min(35.f,v.maxHp*.0125f),4,1);break;
                case 23:if(sq(v.pos-a.pos)>81)hit(a,v,110,1,2);else used=false;break;
                case 24:s.pulses.push_back({a.id,-1,m.tick,15,24,0,0,3,v.pos});break;
                case 25:used=s.ai[v.id].dashEnd>m.tick&&control(a,v,.8f,0,true);break;
                case 28:if(h.lastHidden>m.tick&&m.tick-s.ai[a.id].lastCombat<=180)b.reveal=m.tick+240;else used=false;break;
                case 31:if(v.slow>0){hit(a,v,75,1,2);control(a,v,.6f,1,true);}else used=false;break;
                default:used=false;
            }
            if(used)spend(a,f);
        }
        if(h.zone>=0&&ready(a,62)){spend(a,62);b.reveal=m.tick+240;a.mana=std::min(a.maxMana,a.mana+50);}
    }
    float hit(Unit& a,Unit& v,float amount,int channel,int source){
        // source 0 basic, 1 direct spell, 2 secondary item, 3 periodic spell
        if(!v.alive()||a.team==v.team||m.winner>=0)return 0;
        auto& b=s.ai[v.id];auto& c=s.ai[a.id];
        if(b.safeUntil>m.tick||b.reset)return 0;
        if(v.kind>=Outer){
            if(source||a.kind>=Camp||!siegeEscort(a,v)||!los(a.pos,v.pos))return 0;
            if(a.kind==Heavy)amount*=2;
            if(v.kind==Outer&&valid(m.lanes[v.lane].inner[v.team]))amount*=0.75f;
        }
        if(source==2&&waveUnit(v))return 0;
        bool proc=a.kind==Hero&&v.kind==Hero&&source<2;
        bool crit=false;
        float before=v.hp,absorbed=0;
        if(a.kind==Hero&&v.kind<Outer&&!source){
            auto& h=s.hero[a.id];
            if(v.kind==Hero&&(a.hero==0||a.hero==5)&&h.lastVictim==v.id&&m.tick-h.lastHit<=120&&sq(a.pos-v.pos)<=4.01f)amount*=1.2f;
            crit=int(s.rng()%100)<c.stats.crit;if(crit)amount*=1.5f;
            if(crit&&v.shield>0&&ready(a,7)){spend(a,7);v.shield=std::max(0.f,v.shield-180);}
        }
        if(proc&&source==1&&v.shield>0&&ready(a,20)){spend(a,20);v.shield=std::max(0.f,v.shield-150);amount+=50;}
        float defense=channel==0?b.stats.armor:b.stats.res;
        if(v.kind==Hero){
            auto& h=s.hero[v.id];
            if(source==2){
                if(h.procs[0]>m.tick)return 0;
                h.procs={h.procs[1],h.procs[2],m.tick+60};
            }
            if(h.guard>m.tick)defense+=40;
            if(channel==0&&h.armor>m.tick)defense+=35;
            if(channel==1&&h.resist>m.tick)defense+=25;
        }
        defense=std::max(0.f,defense-(channel==0?c.stats.pierce:c.stats.breach));
        if(channel!=2)amount*=100/(100+defense);
        if(v.kind==Hero&&channel==1){
            auto& h=s.hero[v.id];float x=std::min(h.arc,amount);amount-=x;absorbed+=x;h.arc-=x;
        }
        float x=std::min(v.shield,amount);
        if(v.kind==Hero&&x>0&&amount>=before&&amount-x<before&&v.team==0&&v.id&&s.hero[v.id].shelterUntil>m.tick)award("Timely Shelter");
        amount=std::min(v.hp,amount-x);v.shield-=x;absorbed+=x;v.hp-=amount;
        b.lastCombat=m.tick;c.lastCombat=m.tick;v.recall=v.dispatch=0;
        if(amount>0)b.lastDamaged=m.tick;
        if(a.kind==Hero){assist(v,a.id);if(v.kind==Core)a.coreDamage+=amount;}
        if(!v.id){m.damageTaken[channel]+=amount;m.absorbed+=absorbed;if(!v.alive())m.killer=a.id;}
        if(a.id==0||v.id==0)emit(channel==0?"physical":channel==1?"arcane":"pure",a.id,v.id,amount);
        if(!v.alive()){death(a,v);return amount;}
        if(v.kind==Camp){v.target=a.id;b.aggro=m.tick+240;}
        if(v.kind==Hero&&source<2){
            auto& h=s.hero[v.id];
            if(crit)h.lastCrit=m.tick+240;
            if(source==1)h.spellHit=m.tick+240;
            if(channel==1){
                h.magicHit=m.tick+240;
                if(ready(v,33)){spend(v,33);h.arc=180;h.arcEnd=m.tick+240;}
            }
            if(!source){
                h.received=m.tick-h.lastReceived<=240?h.received+1:1;h.lastReceived=m.tick;
                if(h.received>=3&&ready(v,32)){spend(v,32);h.armor=m.tick+240;h.received=0;}
            }
            if(before>=v.maxHp*.4f&&v.hp<v.maxHp*.4f&&ready(v,34)){spend(v,34);timed(v,v,34,45,4,0);}
            if(v.hp<.35f*v.maxHp)for(int i:area(v,v.pos,5,true,3))if(i!=v.id&&ready(m.units[i],42)){spend(m.units[i],42);h.resist=m.tick+240;break;}
            if(c.stats.reach<=2&&!source){
                if(ready(v,6)){spend(v,6);slow(a,.3f,120);shield(v,v,90,2,true);}
                if(ready(v,35)){spend(v,35);pulse(v,v.pos,3,85,1);}
            }
            if(sq(a.pos-v.pos)>81&&ready(v,46)){
                spend(v,46);boost(v,20,180);
                for(int i:area(v,v.pos,5,true,3))if(i!=v.id){boost(m.units[i],20,180);break;}
            }
            if(a.kind==Hero)s.nearby(m,v.pos,11,[&](int i){
                auto& tower=m.units[i];if(tower.team==v.team&&(tower.kind==Outer||tower.kind==Inner)){
                    s.ai[i].focus=a.id;s.ai[i].aggro=m.tick+180;
                }
            });
        }
        if(proc&&a.alive())triggered(a,v,source==1,crit,before);
        if(!source&&v.kind==Camp&&ready(a,56)){spend(a,56);hit(a,v,155,0,2);}
        return amount;
    }
    void dash(Unit& a,V p,float d){
        auto& b=s.ai[a.id];b.dash=a.pos+dir(p-a.pos)*std::min(d,len(p-a.pos));b.dashEnd=m.tick+int(std::ceil(len(b.dash-a.pos)*3));
        if(a.kind==Hero)s.hero[a.id].dashHit=m.tick+180;
    }
    bool use(Unit& a,int slot,V p,int target){
        if(slot<0||slot>=6||!a.alive()||a.stun>0||s.hero[a.id].silence>m.tick)return false;
        int f=a.items[slot]-32;if(f<0||!ready(a,f))return false;
        Unit& v=valid(target)?m.units[target]:a;
        auto targetOk=[&](int r,bool ally){return v.id!=a.id&&v.kind==Hero&&(a.team==v.team)==ally&&sq(v.pos-a.pos)<=r*r&&s.ai[v.id].seen[a.team];};
        switch(f){
            case 12:if(a.root>0)return false;dash(a,p,4);s.hero[a.id].haste=m.tick+180;break;
            case 26:if(!targetOk(7,false))return false;s.hero[v.id].anti=m.tick+240;break;
            case 27:if(!targetOk(4,false)||!control(a,v,.15f,3,true))return false;dash(v,v.pos+(v.pos-a.pos),3);break;
            case 30:if(!targetOk(5,false)||!control(a,v,1,2,true))return false;break;
            case 38:shield(a,a,250,3,true);slow(a,.2f,180);break;
            case 40:if(!targetOk(7,true))return false;shield(a,v,160,3,true);break;
            case 41:if(!targetOk(6,true))return false;v.root=v.slow=0;break;
            case 43:for(int i:area(a,a.pos,5,true,3))if(i!=a.id)shield(a,m.units[i],75,3,true);break;
            case 45:if(!targetOk(6,true)||a.root>0||!los(a.pos,v.pos))return false;dash(a,v.pos,6);shield(a,a,90,2,true);shield(a,v,90,2,true);break;
            case 47:if(!targetOk(6,true))return false;s.hero[v.id].armor=m.tick+300;break;
            case 48:if(!targetOk(7,true))return false;heal(a,v,135,true);break;
            case 49:if(!targetOk(6,true)||a.mana<80)return false;a.mana-=80;v.mana=std::min(v.maxMana,v.mana+120);break;
            case 52:for(int i:area(a,a.pos,6,true,3))if(i!=a.id)boost(m.units[i],22,180);break;
            case 53:if(!targetOk(6,true))return false;for(auto& q:s.pulses)if(q.target==v.id&&q.code>=0&&q.code<34)q.left=0;heal(a,v,60,true);break;
            case 55:if(sq(a.pos-p)>81)return false;s.eyes.push_back({p,a.team,m.tick+300,5});break;
            case 59:if(v.kind!=Camp||sq(a.pos-v.pos)>25)return false;hit(a,v,260,2,2);break;
            case 63:if(v.kind!=Camp||sq(a.pos-v.pos)>49)return false;s.eyes.push_back({v.pos,a.team,m.tick+360,5});break;
            default:return false;
        }
        spend(a,f);return true;
    }
    bool cast(Unit& a,int slot,V p,int id){
        if(!a.alive()||slot<0||slot>3||!a.rank[slot]||a.cd[slot]>0||a.stun>0||s.hero[a.id].silence>m.tick)return false;
        auto& b=s.ai[a.id];auto k=kits[a.hero][slot];
        if(b.release||b.dashEnd>m.tick||a.mana<k.mana||b.decide>m.tick)return false;
        if(slot==2&&(a.hero==0||a.hero==2||a.hero==5)&&a.root>0)return false;
        if(a.hero==3&&slot==1){
            if(!valid(id))id=a.id;
            if(m.units[id].team!=a.team||m.units[id].kind!=Hero||sq(m.units[id].pos-a.pos)>64)return false;
            p=m.units[id].pos;
        }
        b.aim=a.pos+dir(p-a.pos)*std::min(k.range,len(p-a.pos));b.victim=id;b.slot=slot;
        if(len(p-a.pos)>.01f)a.face=dir(p-a.pos);
        a.recall=a.dispatch=0;a.action=slot+1;a.actionFrame=0;b.release=m.tick+k.tell;b.safeUntil=0;
        m.effects.push_back({a.pos,b.aim,a.id,id,slot+1,k.tell*dt,k.tell*dt,k.range});
        return true;
    }
    void spell(Unit& a,int slot,V p,int id,bool landing=false){
        auto& b=s.ai[a.id];auto k=kits[a.hero][slot];int rank=a.rank[slot]-1;
        float F=1+(slot==3?.25f:.15f)*rank,P=b.stats.power,A=b.stats.atk-heroes[a.hero].atk;
        int code=4*a.hero+slot;
        if(!landing){
            if(code==13&&(!valid(id)||sq(m.units[id].pos-a.pos)>64))return;
            a.mana-=k.mana;a.cd[slot]=(k.cool-((code==9||code==10||code==21)?rank:0))*100.f/(100+b.stats.haste);
            b.decide=m.tick+10;b.next=std::max(b.next,b.decide);b.lastCombat=m.tick;
            auto& h=s.hero[a.id];h.casts=m.tick-h.lastCast<=480?h.casts+1:1;h.lastCast=m.tick;
            if(h.casts>=3&&ready(a,54)){
                int n=0;for(int i:area(a,a.pos,5,true,3))if(i!=a.id&&n++<2){auto& v=m.units[i];v.mana=std::min(v.maxMana,v.mana+65);}
                spend(a,54);h.casts=0;
            }
            if(ready(a,58))for(int i:area(a,p,3,false,4,false)){auto& v=m.units[i];hit(a,v,v.kind==Camp?100.f:50.f,1,2);spend(a,58);}
            emit("cast",a.id,-1,float(slot));
        }
        auto aoe=[&](V center,float r,float value,int channel,int effect=0,float duration=0.f){
            for(int i:area(a,center,r)){
                auto& v=m.units[i];
                if((code==0||code==23)&&glm::dot(a.face,v.pos-a.pos)<0)continue;
                if(code==11&&sq(project(v.pos,a.pos,p)-v.pos)>1)continue;
                float lost=hit(a,v,value,channel,1);
                if(v.alive()){
                    if(effect==1)control(a,v,duration,0);
                    if(effect==2)control(a,v,duration,1);
                    if(effect==3)timed(a,v,-5,20*F,3,1);
                    if(effect==4&&control(a,v,.1f,3))dash(v,v.pos+2.f*dir(v.pos-a.pos),2);
                }
                if(code==23&&v.kind==Hero)heal(a,a,lost*.2f);
            }
        };
        switch(code){
            case 0:aoe(a.pos,3,85*F+.6f*A,0);break;
            case 1:for(int i:area(a,a.pos,5,true,3))shield(a,m.units[i],105*F+.4f*P,3);break;
            case 2:case 10:case 22:dash(a,p,k.range);break;
            case 3:aoe(a.pos,5,190*F+A,0,1,1);break;
            case 4:case 8:case 12:case 16:{
                float damage=code==4?95*F+.6f*P:code==8?80*F+.9f*A:code==12?75*F+.5f*P:85*F+.5f*P;
                V end=a.pos+a.face*k.range;
                s.shots.push_back({a.id,-1,0,code,a.pos,end,20,damage});
                m.effects.push_back({a.pos,end,a.id,-1,1,k.range/20,k.range/20,.5f});break;
            }
            case 5:aoe(p,3,60*F+.4f*P,1,3);break;
            case 6:aoe(a.pos,4,65*F+.3f*P,1,4);break;
            case 7:aoe(p,4,260*F+.9f*P,1);break;
            case 9:s.eyes.push_back({p,a.team,m.tick+300,7});break;
            case 11:p=a.pos+a.face*12.f;aoe((p+a.pos)*.5f,6.1f,205*F+1.4f*A,0);break;
            case 13:heal(a,m.units[id],105*F+.55f*P);break;
            case 14:aoe(p,3,55*F+.3f*P,1,2,1);break;
            case 15:case 19:s.pulses.push_back({a.id,-1,m.tick,4,code,1,55*F+.2f*P,code==15?5.f:4.f,p});break;
            case 17:aoe(p,3,80*F+.4f*P,1,2,.9f);break;
            case 18:shield(a,a,130*F+.5f*P,3);break;
            case 20:aoe(a.pos,3,90*F+.8f*A,0);break;
            case 21:s.hero[a.id].guard=m.tick+180;break;
            case 23:aoe(a.pos,4,230*F+1.3f*A,0);break;
        }
    }
    void resolve(){
        for(size_t i=0;i<s.shots.size();){
            auto& z=s.shots[i];auto& a=m.units[z.source];bool done=false;
            if(z.target>=0){
                if(!valid(z.target)||s.ai[z.target].generation!=z.generation)done=true;
                else z.end=m.units[z.target].pos;
            }
            V next=z.p+dir(z.end-z.p)*std::min(len(z.end-z.p),z.speed*dt);
            if(m.n==120&&!los(z.p,next))done=true;
            if(!done&&z.target<0){
                int j=-1;float best=10;
                s.nearby(m,next,1.5f,[&](int k){
                    auto& v=m.units[k];if(v.team==a.team||v.kind>=Outer)return;
                    float d=sq(v.pos-z.p);if(d<best&&sq(v.pos-project(v.pos,z.p,next))<=.25f){best=d;j=k;}
                });
                if(j>=0){hit(a,m.units[j],z.damage,z.code==8?0:1,1);if(z.code==16)slow(m.units[j],.2f,120);done=true;}
            }
            if(!done&&sq(next-z.end)<.001f){if(z.target>=0)hit(a,m.units[z.target],z.damage,0,0);done=true;}
            if(done){z=s.shots.back();s.shots.pop_back();}else{z.p=next;i++;}
        }
        for(size_t i=0;i<s.pulses.size();){
            auto z=s.pulses[i];
            if(z.at<=m.tick&&z.left>0){
                auto& a=m.units[z.source];z.at+=z.code==24?12:60;z.left--;
                if(z.target>=0){
                    if(!valid(z.target)||s.ai[z.target].generation!=z.generation)z.left=0;
                    else if(z.code==34)heal(a,m.units[z.target],z.amount,true);
                    else hit(a,m.units[z.target],z.amount,z.channel,z.code<0?3:2);
                }else for(int j:area(a,z.p,z.r,z.code==15,z.code==15?3:4)){
                    auto& v=m.units[j];if(z.code==15)heal(a,v,z.amount);
                    else if(z.code==24){if(v.kind==Hero)slow(v,.25f,15);}
                    else{hit(a,v,z.amount,1,3);slow(v,.3f,60);}
                }
            }
            if(!z.left){s.pulses[i]=s.pulses.back();s.pulses.pop_back();}else{s.pulses[i]=z;i++;}
        }
        for(auto& e:m.effects)e.remaining-=dt;
        std::erase_if(m.effects,[](auto& e){return e.remaining<=0;});
        std::erase_if(s.eyes,[&](auto& e){return e.until<=m.tick;});
    }
    void fire(Unit& u){
        auto& b=s.ai[u.id];b.release=0;
        if(b.slot>=0){spell(u,b.slot,b.aim,b.victim);return;}
        if(!valid(b.victim))return;
        auto& v=m.units[b.victim];
        if(m.n==120&&v.kind>=Outer&&!siegeEscort(u,v))return;
        if(len(v.pos-u.pos)>b.stats.reach+radius(v)+.2f||!los(v.pos,u.pos))return;
        if(b.stats.reach<=2)hit(u,v,b.stats.atk,0,0);
        else{
            float speed=u.kind==Hero?24.f:u.kind>=Outer?25.f:18.f;
            s.shots.push_back({u.id,v.id,s.ai[v.id].generation,-1,u.pos,v.pos,speed,b.stats.atk});
            float d=len(u.pos-v.pos)/speed;
            m.effects.push_back({u.pos,v.pos,u.id,v.id,0,d,d,.15f});
        }
    }
    void basic(Unit& u,Unit& v){
        auto& b=s.ai[u.id];if(b.next>m.tick||b.release)return;
        float speed=1+b.stats.speed*.01f;
        if(u.kind==Hero){
            auto& h=s.hero[u.id];if(h.haste>m.tick)speed+=.2f;if(h.chill>m.tick)speed*=.75f;
        }
        int period=int(b.stats.period/speed);
        b.slot=-1;b.victim=v.id;b.release=m.tick+(u.kind>=Outer?24:period/4);
        b.next=m.tick+period;b.safeUntil=0;u.action=0;u.actionFrame=0;u.face=dir(v.pos-u.pos);
    }
    float moveSpeed(const Unit& u)const{
        if(u.kind!=Hero)return (u.kind==Camp?4.f:5.f)*(1-u.slow);
        const auto& h=s.hero[u.id];
        return 6*(1+.01f*(s.ai[u.id].stats.move+(h.boost>m.tick?h.bonusMove:0)))*(1-u.slow);
    }
    FrontierHit edgeTrace(V a,V b,float inset)const{
        FrontierHit hit;
        V d=b-a;float distance=len(d);
        if(distance<.0001f||s.frontier.interior(m,a,b,inset))return hit;
        float at=0,clear=Frontier::margin(m,a)-inset;
        while(at<1.f){
            float next=std::min(1.f,at+std::max(.002f,clear)/distance);
            V p=a+next*d;
            clear=Frontier::margin(m,p)-inset;
            if(clear<-.001f){
                V clipped=Frontier::clampPoint(m,p,inset);
                for(int i=0;i<12&&next-at>.000001f;++i){
                    float mid=(at+next)*.5f;
                    if(Frontier::margin(m,a+mid*d)>=inset)at=mid;
                    else next=mid;
                }
                hit.record(at,dir(clipped-p));
                break;
            }
            at=next;
        }
        return hit;
    }
    V legalPoint(V p,V from)const{
        if(Frontier::margin(m,p)<frontierInset)p=Frontier::clampPoint(m,p,frontierInset+contactGap);
        bool wet=s.frontier.water(m,p)>-frontierInset;
        if(!wet&&!s.frontier.trace(p,p,frontierInset).hit)return p;
        auto hit=s.frontier.trace(from,p,frontierInset);
        if(wet){
            auto bank=s.frontier.waterTrace(m,from,p,frontierInset);
            if(bank.hit)hit.record(bank.t,bank.normal);
        }
        if(hit.hit&&hit.t>0){
            V q=glm::mix(from,p,hit.t)+hit.normal*contactGap;
            if(sq(q-p)<64.f&&Frontier::margin(m,q)>=frontierInset-.001f&&
               s.frontier.water(m,q)<=-frontierInset+.001f&&!s.frontier.trace(q,q,frontierInset).hit)return q;
        }
        // A fixture can contain the input point. Select its nearest free side.
        for(int i=0;i<32;++i){
            auto inside=s.frontier.trace(p,p,frontierInset);
            if(!inside.hit)break;
            p+=inside.normal*.5f;
        }
        if(s.frontier.water(m,p)>-frontierInset){
            V best=p;float distance=1e30f;
            for(int i=0;i<16;++i){
                V direction(std::cos(i*.39269908f),std::sin(i*.39269908f));
                for(float d=.15f;d<7.f&&d<distance;d+=.15f){
                    V q=p+d*direction;
                    if(s.frontier.water(m,q)>-frontierInset||Frontier::margin(m,q)<frontierInset||
                       s.frontier.trace(q,q,frontierInset).hit)continue;
                    best=q;distance=d;break;
                }
            }
            p=best;
        }
        return Frontier::clampPoint(m,p,frontierInset);
    }
    FrontierHit bodyTrace(V a,V b)const{
        auto hit=s.frontier.trace(a,b,frontierInset);
        auto edge=edgeTrace(a,b,frontierInset);
        if(edge.hit)hit.record(edge.t,edge.normal);
        auto bank=s.frontier.waterTrace(m,a,b,frontierInset);
        if(bank.hit)hit.record(bank.t,bank.normal);
        auto circle=[&](V center,float r){
            V p=a-center,d=b-a;
            float c=sq(p)-r*r,dx=glm::dot(p,d);
            if(dx>=0||sq(d)<.000001f)return;
            float disc=dx*dx-sq(d)*c;
            if(disc<=0)return;
            float t=c<=0?0.f:(-dx-std::sqrt(disc))/sq(d);
            if(t<1)hit.record(t,dir(p+t*d));
        };
        for(int t=0;t<2;++t){
            circle(m.base[t],std::sqrt(20.f));
            circle(m.base[t]+V(-13,3)*(t?-1.f:1.f),std::sqrt(6.f));
        }
        FrontierCache::cells(a,b,[&](int k){
            auto it=s.frontier.turretCells.find(k);
            if(it==s.frontier.turretCells.end())return;
            for(int id:it->second)if(valid(id))circle(m.units[id].pos,2.f);
        });
        return hit;
    }
    V slide(V start,V end)const{
        for(int i=0;i<3;++i){
            auto hit=bodyTrace(start,end);
            if(!hit.hit)return end;
            V d=end-start;
            start+=d*std::max(0.f,hit.t-contactGap/std::max(.0001f,len(d)));
            V remainder=d*(1-hit.t);
            end=start+remainder-hit.normal*std::min(0.f,glm::dot(remainder,hit.normal));
            if(sq(end-start)<.000001f)break;
        }
        return start;
    }
    bool walk(Unit& u,V p,float speed){
        V d=p-u.pos;if(sq(d)<.0001f)return true;
        V move=dir(d)*std::min(len(d),speed*dt);
        V q=u.pos+move;
        if(m.n==120){
            q=u.kind==Hero||u.kind==Camp?slide(u.pos,q):waveStep(u.pos,q);
            V travelled=q-u.pos;
            u.moving=sq(travelled)>.000001f;
            if(u.moving)u.face=dir(travelled);
            u.pos=q;
            if(u.kind==Hero&&s.ai[u.id].dashEnd<=m.tick)s.hero[u.id].walked+=len(travelled);
            return sq(p-u.pos)<.0001f;
        }
        if(u.kind==Hero||u.kind==Camp){
            for(auto& c:m.cover)if(sq(q-c.pos)<(c.radius+.45f)*(c.radius+.45f))q=c.pos+dir(q-c.pos)*(c.radius+.45f);
            for(int t=0;t<2;t++){
                V base=m.base[t],shopPos=base+V(-13,3)*(t?-1.f:1.f);
                if(sq(q-base)<20)q=base+dir(q-base)*4.5f;
                if(sq(q-shopPos)<6)q=shopPos+dir(q-shopPos)*2.5f;
            }
            auto& lane=m.lanes[u.lane];
            for(int id:{lane.inner[0],lane.outer[0],lane.inner[1],lane.outer[1]}){
                V p0=m.units[id].pos;if(valid(id)&&sq(q-p0)<4)q=p0+dir(q-p0)*2.f;
            }
        }
        u.face=dir(d);u.moving=true;u.pos=glm::clamp(q,V(0),V(m.side));
        if(u.kind==Hero&&s.ai[u.id].dashEnd<=m.tick)s.hero[u.id].walked+=len(move);
        return sq(p-u.pos)<.0001f;
    }
    V waveStep(V a,V b,bool nativeTread=false)const{
        auto edge=edgeTrace(a,b,0);
        auto solid=s.frontier.trace(a,b,0);
        if(solid.hit)edge.record(solid.t,solid.normal);
        if(!nativeTread){
            auto bank=s.frontier.waterTrace(m,a,b,0);
            if(bank.hit)edge.record(bank.t,bank.normal);
        }
        return edge.hit?glm::mix(a,b,std::max(0.f,edge.t-.001f)):b;
    }
    bool waveCanEngage(const Unit& u,const Unit& v)const{
        V delta=v.pos-u.pos;
        float reach=s.ai[u.id].stats.reach+(v.kind>=Outer?radius(v):0.f);
        if(sq(delta)<=reach*reach)return los(u.pos,v.pos);
        // Test the approach only as far as attack range. A target can stand
        // across water or behind cover that a minion cannot walk through.
        V stop=v.pos-dir(delta)*(reach-.05f);
        V tread=m.lanes[u.lane].at(u.progress);
        return sq(stop-tread)<=64.f&&sq(waveStep(u.pos,stop)-stop)<.000001f&&
               sq(waveStep(stop,tread)-tread)<.000001f&&los(stop,v.pos);
    }
    void road(Unit& u,float goal,float speed){
        auto& b=s.ai[u.id];auto& l=m.lanes[u.lane];
        // Leave the shared spawn on a clear arc around the solid core.
        if(u.kind==Hero&&sq(u.pos-m.base[u.team])<400.f&&
           (u.team?l.length-u.progress:u.progress)<11.99f){
            V destination=gate(u.team,u.lane);
            V center=m.base[u.team];
            V p=u.pos-center,d=destination-center;
            if(sq(project(center,u.pos,destination)-center)<22.f){
                float side=(p.x*d.y-p.y*d.x)>=0?1.f:-1.f;
                walk(u,center+dir(p+V(-p.y,p.x)*(.5f*side))*8.f,speed);
            }else if(walk(u,destination,speed))u.progress=u.team?l.length-12:12;
            return;
        }
        if(m.n==120&&waveUnit(u)&&!u.transit){
            // Return along the same clear approach used to leave the road.
            // Keep the native station until the minion is back on the tread.
            V tread=l.at(u.progress);
            if(sq(tread-u.pos)>.0001f){walk(u,tread,speed);return;}
        }else if(u.kind==Hero||!u.transit){
            float pos=along(u.lane,u.pos);
            if(sq(l.at(u.progress)-u.pos)>1){
                u.progress=pos;
                V tread=l.at(pos);
                if(sq(tread-u.pos)>.25f){
                    if(m.n==120&&u.kind==Hero&&!b.ordered&&(m.tick+u.id)%30==0&&
                       s.hero[u.id].approach.empty()&&!frontierClear(u.pos,tread)){
                        auto detour=localDetour(u.pos,tread);
                        if(!detour.empty()){
                            auto& h=s.hero[u.id];
                            h.approach=std::move(detour);h.approachTarget=-1;h.approachByRoad=false;
                            followApproach(u,speed);
                            return;
                        }
                    }
                    walk(u,tread,speed);
                    return;
                }
            }
        }
        int inhibitor=l.inhibitor[1-u.team];
        if(waveUnit(u)&&valid(inhibitor)){
            float stop=m.units[inhibitor].progress;
            goal=u.team?std::max(goal,stop):std::min(goal,stop);
            if(std::abs(goal-u.progress)<.01f){u.transit=false;return;}
        }
        float mid=l.length*.5f;
        float sign=goal>u.progress?1.f:-1.f;
        float travel=(mid-40.5f)/45;
        float local=u.team?l.length-u.progress:u.progress;
        if(m.tick>=b.blockedUntil&&((m.tick+u.id)%3==0||!u.transit)){
            s.nearby(m,u.pos,25,[&](int i){
                const auto& v=m.units[i];
                if(v.team!=1-u.team||!s.ai[i].seen[u.team]||v.kind>=Camp)return;
                if(waveUnit(v)&&v.lane!=u.lane)return;
                if(glm::dot(v.pos-u.pos,u.face)>0)b.blockedUntil=m.tick+20;
            });
        }
        bool free=m.tick-b.lastCombat>=300&&!valid(u.target)&&m.tick>=b.blockedUntil;
        if(!free&&waveUnit(u))b.spawnTick=-10000;
        bool opening=waveUnit(u)&&free&&m.tick-b.spawnTick<=3000&&local<=mid-3.5f;
        float previous=u.progress;
        if(opening){
            int frame=m.tick-b.spawnTick;
            float offset=b.route<3?b.route*.7f:b.route==3?2.8f:4;
            float d=frame<=2700?std::max(12.f,mid-28.5f-(2700-frame)*std::max(5.f,travel)/60.f):mid-28.5f+(frame-2700)/12.f;
            d=std::max(12.f,d-offset);
            u.progress=u.team?l.length-d:d;u.transit=frame<2700;
        }else{
            int enemy=1-u.team;float limit=mid-28.5f;
            if(local>mid-28.6f){
                auto& tower=m.units[nextStructure(l,enemy)];
                limit=tower.kind==Core?l.length-25:(u.team?l.length-tower.progress:tower.progress)-25;
            }
            if(u.kind==Hero)limit=std::min(limit,std::max(mid-28.5f,s.fronts[u.lane][u.team]));
            u.transit=free&&(local<limit-.1f||sign*(u.team?-1.f:1.f)<0);
            if(u.transit)speed=std::max(speed,travel);
            float dx=std::min(speed*dt,std::abs(goal-u.progress));
            u.progress=std::clamp(u.progress+sign*dx,0.f,l.length);
        }
        V next=l.at(u.progress);
        if(m.n==120){
            if(waveUnit(u)){
                // Fast travel follows each native segment it crosses, including bends.
                auto first=std::upper_bound(l.dist.begin(),l.dist.end(),previous);
                auto last=std::lower_bound(l.dist.begin(),l.dist.end(),previous);
                V p=u.pos;
                bool onTread=sq(p-l.at(previous))<=.0001f;
                auto step=[&](V q){
                    p=waveStep(p,q,onTread);
                    onTread=sq(p-q)<.000001f;
                    return onTread;
                };
                bool clear=true;
                if(u.progress>=previous){
                    for(auto it=first;clear&&it!=l.dist.end()&&*it<u.progress;++it)
                        clear=step(l.path[it-l.dist.begin()]);
                }else{
                    for(auto it=last;clear&&it!=l.dist.begin()&&*(it-1)>u.progress;){
                        --it;clear=step(l.path[it-l.dist.begin()]);
                    }
                }
                if(clear)clear=step(next);
                if(!clear){u.progress=along(u.lane,p);u.transit=false;}
                next=p;
            }else{
                next=slide(u.pos,next);
                if(sq(next-l.at(u.progress))>.000001f){u.progress=along(u.lane,next);u.transit=false;}
            }
        }
        if(len(next-u.pos)>.0001f)u.face=dir(next-u.pos);
        u.pos=next;u.moving=true;
    }
    bool frontierClear(V a,V b)const{
        return !s.frontier.trace(a,b,frontierInset).hit&&!edgeTrace(a,b,frontierInset).hit&&
               s.frontier.water(m,b)<=-frontierInset&&!s.frontier.waterTrace(m,a,b,frontierInset).hit;
    }
    void releaseFlank(Unit& u){
        auto& f=s.hero[u.id].flank;
        if(f.route<0)return;
        if(!f.aborting){
            auto& cache=s.frontier;
            auto& owner=cache.owners[f.route][u.team];
            if(owner==u.id)owner=-1;
            cache.retry[cache.crossing(f.route)][u.team]=m.tick+180;
        }
        f=FlankTravel{};
    }
    int exitRisk(const Unit& u,V exit)const{
        int enemies=0,allies=0;
        s.nearby(m,exit,8,[&](int id){
            const auto& v=m.units[id];
            if(v.kind!=Hero||v.id==u.id)return;
            if(v.team==u.team)++allies;
            else if(s.ai[id].seen[u.team])++enemies;
        });
        return allies?0:enemies;
    }
    bool turretThreat(const Unit& u,const std::vector<V>& points)const{
        V a=u.pos;
        for(V b:points){
            bool threat=false;
            s.nearby(m,(a+b)*.5f,13+len(b-a)*.5f,[&](int id){
                const auto& v=m.units[id];
                if(v.team!=u.team&&(v.kind==Inner||v.kind==Outer)&&sq(v.pos-project(v.pos,a,b))<169)
                    threat=true;
            });
            if(threat)return true;
            a=b;
        }
        return false;
    }
    bool navigationEdge(int id)const{
        const auto& nav=s.frontier.navigation;
        auto& clear=nav.clearance[id];
        if(!clear){
            const auto& e=nav.edges[id];
            V a=nav.nodes[e.a].pos,b=nav.nodes[e.b].pos;
            clear=frontierClear(a,b)&&frontierClear(b,a)?1:-1;
        }
        return clear>0;
    }
    struct NavStep {
        float cost;
        int previous,edge;
        V entry;
    };
    using NavSearch=std::unordered_map<int,NavStep>;
    template<class Weight>
    NavSearch searchTreads(V start,float radius,float limit,Weight weight)const{
        const auto& nav=s.frontier.navigation;
        using Visit=std::pair<float,int>;
        std::priority_queue<Visit,std::vector<Visit>,std::greater<Visit>> queue;
        NavSearch reached;
        auto offer=[&](int id,NavStep step){
            if(step.cost>limit)return;
            auto it=reached.find(id);
            if(it!=reached.end()&&it->second.cost<=step.cost)return;
            reached.insert_or_assign(id,step);
            queue.emplace(step.cost,id);
        };
        nav.nearby(start,radius,[&](int id,V at){
            const auto& edge=nav.edges[id];
            float factor=weight(edge);
            if(!std::isfinite(factor)||!navigationEdge(id)||!frontierClear(start,at))return;
            for(int node:{edge.a,edge.b})
                offer(node,{len(start-at)+len(at-nav.nodes[node].pos)*factor,-1,id,at});
        });
        while(!queue.empty()){
            auto [cost,node]=queue.top();
            queue.pop();
            const NavStep current=reached.at(node);
            if(cost!=current.cost)continue;
            for(int id:nav.nodes[node].edges){
                const auto& edge=nav.edges[id];
                float nextCost=cost+edge.length*weight(edge);
                if(nextCost>limit||!navigationEdge(id))continue;
                offer(node==edge.a?edge.b:edge.a,{nextCost,node,id,current.entry});
            }
        }
        return reached;
    }
    std::vector<V> treadPath(const NavSearch& reached,int node)const{
        std::vector<V> path;
        for(int at=node;at>=0;at=reached.at(at).previous)
            path.push_back(s.frontier.navigation.nodes[at].pos);
        path.push_back(reached.at(node).entry);
        return path;
    }
    std::vector<V> navigateTreads(V from,V goal,int currentLane=-1,bool* byRoad=nullptr)const{
        const auto& nav=s.frontier.navigation;
        auto reached=searchTreads(goal,3.f,150.f,[](const auto&){return 1.f;});
        int best=-1;
        float cost=std::numeric_limits<float>::infinity();
        V start{};
        nav.nearby(from,4.f,[&](int edge,V p){
            if(!navigationEdge(edge)||!frontierClear(from,p))return;
            const auto& e=nav.edges[edge];
            for(int node:{e.a,e.b}){
                auto it=reached.find(node);
                if(it==reached.end())continue;
                float distance=it->second.cost+len(p-nav.nodes[node].pos)+len(from-p);
                if(distance<cost){cost=distance;best=node;start=p;}
            }
        });
        if(best<0&&currentLane>=0&&byRoad){
            const float progress=along(currentLane,from);
            for(const auto& [node,step]:reached){
                const auto& anchor=nav.nodes[node];
                if(anchor.lane<0)continue;
                float approach=anchor.lane==currentLane?std::abs(along(currentLane,anchor.pos)-progress)
                    :len(anchor.pos-from)+35.f*std::abs(anchor.lane-currentLane);
                float distance=approach+step.cost;
                if(distance<cost||(distance==cost&&node<best)){cost=distance;best=node;}
            }
            if(best>=0)*byRoad=true;
        }
        if(best<0)return {};
        auto points=treadPath(reached,best);
        if(!byRoad||!*byRoad)points.insert(points.begin(),start);
        points.push_back(goal);
        return points;
    }
    std::vector<V> localDetour(V from,V goal)const{
        return navigateTreads(from,goal);
    }
    void reconsiderFlank(Unit& u,float speed){
        auto& h=s.hero[u.id];auto& b=s.ai[u.id];
        if((b.ordered&&!(b.attackMove&&b.trail>=0&&u.jungle>=0))||
           b.manual>=0||u.recall>0||u.dispatch>0||h.orderEnd||h.flank.route>=0||
           u.root>0||u.hp<.45f*u.maxHp||s.frontier.local(u.pos).empty())return;
        if(valid(u.target)&&m.units[u.target].kind>=Outer&&siegeEscort(u,m.units[u.target]))return;
        int seen=-1;
        float nearest=u.jungle>=0?65.f*65.f:20.f*20.f;
        // Ally vision is shared. A hidden enemy contributes only its last sighting.
        s.nearby(m,u.pos,std::sqrt(nearest),[&](int id){
            const auto& v=m.units[id];
            float d=sq(v.pos-u.pos);
            if(v.kind==Hero&&v.team!=u.team&&s.ai[id].seen[u.team]&&d<nearest){
                nearest=d;seen=id;
            }
        });
        if(seen>=0){h.previousEnemy=seen;h.observed=m.units[seen].pos;h.observedAt=m.tick;}
        if(!valid(h.previousEnemy)||m.tick-h.observedAt>120)return;
        V target=h.observed;
        const bool directClear=frontierClear(u.pos,target);
        if(directClear&&len(target-u.pos)<=b.stats.reach+2.f)return;

        auto& cache=s.frontier;
        const auto& nav=cache.navigation;
        auto reached=searchTreads(u.pos,4.f,u.jungle>=0?150.f:85.f,[&](const auto& edge){
            if(edge.route<0)return 1.65f;
            const auto& r=cache.routes[edge.route];
            if(cache.owners[edge.route][u.team]>=0||
               cache.retry[cache.crossing(edge.route)][u.team]>m.tick||
               (u.jungle<0&&(r.trail>=0||r.lane!=u.lane)))
                return std::numeric_limits<float>::infinity();
            return 1.f;
        });
        float bestScore=std::numeric_limits<float>::infinity();
        int bestNode=-1,bestRoute=-1;
        bool bestUsesExit=false;
        std::vector<V> bestPath;
        for(const auto& [node,step]:reached){
            const auto& mouth=nav.nodes[node];
            const auto& last=nav.edges[step.edge];
            if(last.route<0||(mouth.lane<0&&mouth.trail<0)||step.previous<0||
               sq(target-mouth.pos)>225.f||!los(mouth.pos,target)||exitRisk(u,mouth.pos)>=2)continue;
            if(u.jungle<0&&mouth.lane!=u.lane)continue;
            float bypass=0;
            bool usesExit=false;
            int exitRoute=-1;
            for(int at=node;at>=0;at=reached.at(at).previous){
                const auto& hop=reached.at(at);
                const auto& edge=nav.edges[hop.edge];
                if(edge.route<0)continue;
                float distance=hop.previous>=0?edge.length:len(nav.nodes[at].pos-hop.entry);
                bypass+=distance;
                if(!cache.routes[edge.route].exit)continue;
                const auto& branch=nav.branches[edge.route];
                if(at==branch.back())exitRoute=edge.route;
                if(edge.route==exitRoute&&(hop.previous==branch.front()||
                   (hop.previous<0&&sq(hop.entry-nav.nodes[branch.front()].pos)<.0001f)))usesExit=true;
            }
            if(bypass<6.f)continue;
            if(mouth.lane>=0&&std::abs(mouth.lane-u.lane)>1)continue;
            auto points=treadPath(reached,node);
            std::reverse(points.begin(),points.end());
            const float distance=pathDistance(u.pos,points)+len(target-mouth.pos);
            const float direct=len(target-u.pos);
            // Use longer bypasses when the direct line is blocked or the exit
            // delivers a meaningful attack angle. Avoid racing a nearby target.
            const V attackLine=dir(target-mouth.pos);
            const bool angle=glm::dot(attackLine,dir(target-u.pos))<.65f;
            if(directClear&&(!angle||distance>direct+3.5f*speed))continue;
            if(distance>direct+(usesExit?7.f:5.f)*speed||distance>90.f||turretThreat(u,points))continue;
            float exposure=0;
            V a=u.pos;
            for(V end:points){
                int samples=std::max(1,int(std::ceil(len(end-a)/3.f)));
                for(int i=0;i<samples;++i){
                    V p=glm::mix(a,end,(i+.5f)/samples);
                    if(sq(p-target)<=225.f&&los(p,target))exposure+=len(end-a)/samples;
                }
                a=end;
            }
            float score=distance+1.3f*exposure;
            if(score>bestScore||(score==bestScore&&node>=bestNode))continue;
            bestScore=score;bestNode=node;bestRoute=last.route;bestUsesExit=usesExit;bestPath=std::move(points);
        }
        if(bestNode<0)return;
        cache.owners[bestRoute][u.team]=u.id;
        auto& f=h.flank;
        f.route=bestRoute;f.lane=nav.nodes[bestNode].lane;f.target=h.previousEnemy;f.usedExit=bestUsesExit;
        h.approach.clear();h.approachTarget=-1;h.approachByRoad=false;
        f.points=std::move(bestPath);
        f.checked=m.tick;f.remaining=pathDistance(u.pos,f.points);
        f.until=m.tick+int(60.f*(3.f+f.remaining/std::max(1.f,speed)));
        u.target=-1;u.transit=false;
    }
    void abortFlank(Unit& u){
        auto& f=s.hero[u.id].flank;
        auto& cache=s.frontier;
        const auto& nav=cache.navigation;
        auto reached=searchTreads(u.pos,3.f,90.f,[](const auto&){return 1.f;});
        int refuge=-1;
        float best=std::numeric_limits<float>::infinity();
        std::vector<V> escape;
        for(const auto& [node,step]:reached){
            const auto& end=nav.nodes[node];
            if(end.lane<0&&end.trail<0)continue;
            float cost=step.cost+100.f*(exitRisk(u,end.pos)>=2);
            if(cost>best||(cost==best&&node>=refuge))continue;
            auto path=treadPath(reached,node);
            std::reverse(path.begin(),path.end());
            if(turretThreat(u,path))cost+=100.f;
            if(cost>best||(cost==best&&node>=refuge))continue;
            best=cost;refuge=node;escape=std::move(path);
        }
        const int route=f.route;
        releaseFlank(u);
        if(refuge<0)return;
        f.route=route;f.lane=nav.nodes[refuge].lane;f.aborting=true;f.points=std::move(escape);
        f.checked=m.tick;f.remaining=pathDistance(u.pos,f.points);
    }
    bool followFlank(Unit& u,float speed){
        auto& f=s.hero[u.id].flank;
        if(f.route<0)return false;
        bool stalled=false;
        if(u.root>0){f.checked=m.tick;f.remaining=pathDistance(u.pos,f.points,f.next);}
        else if(m.tick-f.checked>=60){
            float remaining=pathDistance(u.pos,f.points,f.next);
            stalled=f.remaining-remaining<.5f;
            f.checked=m.tick;f.remaining=remaining;
        }
        if(f.aborting&&stalled){f=FlankTravel{};return false;}
        if(!f.aborting&&(m.tick>=f.until||u.hp<.35f*u.maxHp||stalled||
           ((m.tick+u.id)%30==0&&exitRisk(u,f.points.back())>=2)))abortFlank(u);
        if(f.route<0)return false;
        u.transit=false;
        if(u.root<=0&&walk(u,f.points[f.next],speed)&&++f.next==f.points.size()){
            if(f.lane>=0)u.lane=f.lane;
            u.progress=along(u.lane,u.pos);
            auto& b=s.ai[u.id];
            b.trail=-1;b.ordered=false;b.advance=true;
            int target=f.target;
            if(f.aborting){f=FlankTravel{};return true;}
            const bool usedExit=f.usedExit;
            releaseFlank(u);
            emit("flank",u.id,valid(target)?target:-1,usedExit?1.f:0.f);
            m.events.back().pos=u.pos;
            if(valid(target)&&s.ai[target].seen[u.team]&&los(u.pos,m.units[target].pos)&&sq(m.units[target].pos-u.pos)<=225.f){
                auto& victim=m.units[target];
                u.target=target;
                if(sq(victim.pos-u.pos)<=b.stats.reach*b.stats.reach)basic(u,victim);
            }
        }
        return true;
    }
    bool followApproach(Unit& u,float speed){
        auto& h=s.hero[u.id];auto& b=s.ai[u.id];
        if(h.approach.empty()||h.approachTarget>=0)return false;
        V next=h.approach.front();
        if(h.approachByRoad){
            if(sq(u.pos-next)>16.f||!frontierClear(u.pos,next)){
                pathOrder(u,speed);
                return true;
            }
            h.approachByRoad=false;
        }
        if(h.approach.size()==1&&b.ordered&&sq(u.pos-next)>625.f){
            pathOrder(u,speed);
            return true;
        }
        if(!frontierClear(u.pos,next)){
            auto detour=localDetour(u.pos,h.approach.back());
            h.approach=std::move(detour);
            return false;
        }
        if(walk(u,next,speed)){
            if(b.ordered&&u.id==0&&!m.autoplay){
                // Adopt the actual road at a lateral junction before the next order.
                s.frontier.navigation.nearby(next,.025f,[&](int id,V){
                    const auto& nav=s.frontier.navigation;
                    const auto& e=nav.edges[id];
                    for(int node:{e.a,e.b}){
                        const auto& at=nav.nodes[node];
                        if(at.lane>=0&&sq(at.pos-next)<.025f*.025f)u.lane=at.lane;
                    }
                });
            }
            h.approach.erase(h.approach.begin());
            if(h.approach.empty()){b.ordered=false;u.progress=along(u.lane,u.pos);}
        }
        return true;
    }
    bool chase(Unit& u,const Unit& target,float speed,bool human){
        auto& h=s.hero[u.id];
        if(frontierClear(u.pos,target.pos)){
            if(h.approachTarget>=0)h.approach.clear();
            h.approachTarget=-1;
            walk(u,target.pos,speed);
            return true;
        }
        if(s.ai[u.id].ordered)return false;
        if(!human){
            // Unreserved bots remain on the direct tread when cover breaks the chase.
            V tread=m.lanes[u.lane].at(along(u.lane,u.pos));
            float best=sq(tread-u.pos);
            for(int id:s.frontier.local(u.pos)){
                const auto& route=s.frontier.routes[id];
                if(route.trail<0)continue;
                const auto& trail=m.trails[route.trail];
                for(V p:{project(u.pos,trail.a,trail.center),project(u.pos,trail.center,trail.b)})
                    if(sq(p-u.pos)<best&&frontierClear(u.pos,p)){tread=p;best=sq(p-u.pos);}
            }
            if(best>.25f&&frontierClear(u.pos,tread)){walk(u,tread,speed);return true;}
            u.target=-1;
            return false;
        }
        if(h.approachTarget!=target.id||((m.tick+u.id)%30==0&&h.approach.empty())){
            h.approach=localDetour(u.pos,target.pos);h.approachTarget=target.id;
        }
        if(h.approach.empty())walk(u,target.pos,speed);
        else if(walk(u,h.approach.front(),speed))h.approach.erase(h.approach.begin());
        return true;
    }
    void pathOrder(Unit& u,float speed){
        auto& b=s.ai[u.id];auto& lane=m.lanes[u.lane];
        if(sq(u.goal-u.pos)<.04f){b.ordered=false;return;}
        if(sq(u.goal-u.pos)<36||(sq(u.goal-m.base[u.team])<400&&sq(u.pos-m.base[u.team])<400)){
            if(walk(u,u.goal,speed))b.ordered=false;return;
        }
        if(b.trail>=0){
            auto& tr=m.trails[b.trail];
            V entry=u.lane==tr.lane?tr.a:tr.b,exit=u.lane==tr.lane?tr.b:tr.a;
            if(b.advance&&sq(u.pos-entry)>1){road(u,along(u.lane,entry),speed);return;}
            b.advance=false;
            V p=project(u.goal,entry,exit);
            bool finish=sq(p-u.goal)<4;
            if(walk(u,finish?p:exit,speed)){
                if(finish)b.ordered=false;else u.lane=u.lane==tr.lane?tr.lane+1:tr.lane;
                b.trail=-1;b.advance=true;
            }
            return;
        }
        if(b.route>=0&&b.route!=u.lane){
            if(sq(u.pos-m.base[u.team])<=400){u.lane=b.route;u.progress=u.team?m.lanes[u.lane].length:0;return;}
            int j=2*std::min(u.lane,u.lane+(b.route>u.lane?1:-1));
            auto cost=[&](int i){return len((m.trails[i].lane==u.lane?m.trails[i].a:m.trails[i].b)-u.pos)+len(m.trails[i].center-u.goal);};
            b.trail=cost(j)<cost(j+1)?j:j+1;return;
        }
        float end=along(u.lane,u.goal);
        if(sq(lane.at(end)-u.pos)<2){b.ordered=false;return;}
        road(u,end,speed);
    }
    void order(Unit& u,V p,bool attackMove){
        auto& b=s.ai[u.id];b.ordered=true;b.attackMove=attackMove;b.manual=u.target=-1;
        b.release=0;u.recall=u.dispatch=0;b.advance=true;b.trail=-1;u.action=-1;u.transit=false;
        if(m.n==120){
            auto& h=s.hero[u.id];
            if(h.flank.aborting)h.flank=FlankTravel{};else releaseFlank(u);
            p=legalPoint(p,u.pos);
            h.approachTarget=-1;
            h.approach.clear();
            h.approachByRoad=false;
            if(u.id==0&&!m.autoplay){
                bool branch=false;
                s.frontier.navigation.nearby(p,1.6f,[&](int edge,V){
                    branch|=s.frontier.navigation.edges[edge].route>=0;
                });
                bool blocked=sq(u.pos-p)<=150.f*150.f&&!frontierClear(u.pos,p);
                if((branch||blocked)&&!(sq(u.pos-p)<=16.f&&frontierClear(u.pos,p)))
                    h.approach=navigateTreads(u.pos,p,branch?u.lane:-1,&h.approachByRoad);
            }
            if(!h.approach.empty())p=h.approach.front();
        }
        float best=1e30f;
        for(int k=0;k<int(m.lanes.size());k++){
            auto& l=m.lanes[k];V q=l.at(along(k,p));float d=sq(q-p);
            if(d<best){b.route=k;best=d;u.goal=q;}
        }
        for(int j=0;j<int(m.trails.size());j++){
            auto& tr=m.trails[j];V q=project(p,tr.a,tr.b);float d=sq(q-p);
            if(d<best){best=d;b.route=std::clamp(u.lane,tr.lane,tr.lane+1);u.goal=q;if(b.route==u.lane)b.trail=j;}
        }
        if(best<4||sq(p-m.base[0])<400||sq(p-m.base[1])<400)u.goal=p;
        if(m.n==120&&u.id==0&&!m.autoplay&&s.hero[u.id].approach.empty()){
            if((sq(u.pos-p)<1600&&frontierClear(u.pos,p))||best<196.f)
                s.hero[u.id].approach.push_back(p);
        }
    }
    int acquire(Unit& u){
        auto& b=s.ai[u.id];
        if(u.kind==Camp)return valid(u.target)&&sq(m.units[u.target].pos-b.home)<=100?u.target:-1;
        if(u.kind==Hero&&valid(b.manual)&&s.ai[b.manual].seen[u.team]){
            auto& v=m.units[b.manual];
            if(m.n!=120||v.kind<Outer||siegeEscort(u,v))return b.manual;
        }
        if(u.kind<Camp){
            auto& core=m.units[m.core[1-u.team]];
            auto& lane=m.lanes[u.lane];
            int objective=nextStructure(lane,core.team);
            if(objective==core.id&&sq(u.pos-core.pos)<=225&&siegeEscort(u,core)&&los(u.pos,core.pos))return core.id;
            if(m.n==120&&u.kind==Heavy){
                auto& structure=m.units[objective];
                float reach=siegeAdvance(u)?b.stats.reach+radius(structure):8.f;
                if((siegeAdvance(u)||structure.kind==Inhibitor)&&sq(u.pos-structure.pos)<=reach*reach&&
                   siegeEscort(u,structure)&&waveCanEngage(u,structure))return objective;
                // Late siege units follow their road to the first standing
                // structure while the rest of the wave fights for the lane.
                if(siegeAdvance(u))return -1;
            }
            // After a breach siege units stay on the objective instead of
            // chasing each other back out of the shared courtyard.
            if(u.kind==Heavy&&m.time>=1200&&(m.n==120?objective==core.id:!valid(lane.inner[core.team])))return -1;
        }
        float score=1e8f;int pick=-1;
        bool hero=u.kind==Hero,tower=u.kind>=Outer;
        float reach=tower?11:hero?15:8;
        s.nearby(m,u.pos,reach,[&](int i){
            auto& v=m.units[i];if(v.team==u.team||v.kind==Camp||s.ai[i].safeUntil>m.tick)return;
            if(v.kind!=Core&&v.kind!=Hero&&v.lane!=u.lane&&!hero)return;
            if(tower&&v.kind>=Outer)return;
            float d=len(u.pos-v.pos);
            if(v.kind>=Outer){
                if(v.kind!=Core&&v.lane!=u.lane)return;
                if(!siegeEscort(u,v))return;
            }
            if(v.kind<Outer&&pastInhibitor(u,v))return;
            if(!hero&&!tower&&v.kind<Outer&&d>(m.tick-b.spawnTick==3000?7.2f:7.01f))return;
            if(!hero&&!tower&&waveUnit(v)&&v.lane!=u.lane)return;
            if(hero&&!s.ai[i].seen[u.team])return;
            if(m.n==120&&waveUnit(u)&&!waveCanEngage(u,v))return;
            if(m.coaching&&hero&&u.team==1&&v.id==0){
                for(auto& l:m.lanes)if((valid(l.inner[0])&&sq(v.pos-m.units[l.inner[0]].pos)<121)||
                                         (valid(l.outer[0])&&sq(v.pos-m.units[l.outer[0]].pos)<121))return;
                for(int j=m.n;j<2*m.n;j++)if(j!=u.id&&m.units[j].alive()&&m.units[j].target==0)return;
            }
            float cost=d+(waveUnit(v)?0:v.kind==Hero?15.f:30.f);
            if(hero&&v.kind==Hero)cost-=20;
            if(hero&&waveUnit(v)&&v.hp<b.stats.atk)cost-=30;
            if(hero&&v.kind>=Outer)cost-=25;
            if(m.n==120&&hero&&m.tick>=heavyEveryWaveTick&&v.kind>=Outer&&d<=b.stats.reach+radius(v))cost-=25;
            if(i==b.focus&&m.tick<b.aggro)cost=-100;
            if(cost<score&&los(u.pos,v.pos)){score=cost;pick=i;}
        });
        return pick;
    }
    void bot(Unit& u){
        auto& b=s.ai[u.id];auto& h=s.hero[u.id];auto& l=m.lanes[u.lane];
        if(shop(u))equip(u);
        if(h.orderEnd&&h.orderEnd<=m.tick){h.orderEnd=0;h.order=-1;order(u,m.lanes[h.normalLane].at(m.lanes[h.normalLane].length*.5f),true);}
        if(u.hp<u.maxHp*(m.coaching&&u.team?.4f:.28f)){
            if(shop(u))return;
            u.target=-1;
            if(m.tick-b.lastCombat>180){u.recall=6;b.ordered=false;return;}
            b.route=u.lane;b.trail=-1;b.ordered=true;b.attackMove=false;u.goal=l.at(u.team?l.length-12:12);return;
        }
        if(!h.orderEnd&&u.jungle>=0&&m.time<900){
            int j=2*u.jungle+u.team;
            auto& tr=m.trails[j];auto& camp=m.units[tr.camp];
            if(camp.alive()&&u.lane==u.jungle&&sq(camp.pos-u.pos)<225)u.target=camp.id;
            else if(camp.alive()&&!b.ordered&&!valid(u.target)&&u.lane==u.jungle&&sq(tr.a-u.pos)<625){
                b.ordered=true;b.attackMove=true;b.trail=j;b.advance=true;u.goal=tr.center;return;
            }
        }
        if(!valid(u.target))return;
        auto& v=m.units[u.target];
        if(v.kind>=Outer)return;
        float d=len(v.pos-u.pos);
        for(int j=0;j<6;j++)if(u.items[j]>=32&&ready(u,u.items[j]-32))use(u,j,v.pos,v.id);
        for(int k:{3,0,1,2}){
            int code=u.hero*4+k;
            if(code==13){
                auto allies=area(u,u.pos,8,true,1);if(!allies.empty()){
                    auto& ally=m.units[allies[0]];if(ally.hp<.7f*ally.maxHp&&cast(u,k,ally.pos,ally.id))return;
                }
            }else if(code==10){if(d<3&&cast(u,k,u.pos+(u.pos-v.pos)*5.f,v.id))return;}
            else if(d<=std::max(kits[u.hero][k].range,code==18?7.f:0.f)&&cast(u,k,v.pos,v.id))return;
        }
    }
    void heroTick(Unit& u){
        auto& h=s.hero[u.id];auto& b=s.ai[u.id];
        for(auto& cd:u.cd)cd=std::max(0.f,cd-dt);
        for(int j=0;j<6;j++)u.itemCd[j]=u.items[j]<32?0:std::max(0,h.ready[u.items[j]-32]-m.tick)*dt;
        if(h.arcEnd<=m.tick)h.arc=0;
        if(h.shieldEnd<=m.tick)u.shield=0;
        if(m.tick%60==0)reward(u,3,2);
        if(!u.alive())return;
        float regen=b.stats.regen;
        if(m.tick%12==0){
            int zone=-1;
            for(int j=std::max(0,u.lane*2-2);j<std::min(int(m.trails.size()),u.lane*2+2);j++){
                auto& t=m.trails[j];if(sq(project(u.pos,t.a,t.b)-u.pos)<6&&sq(u.pos-t.a)>9&&sq(u.pos-t.b)>9){zone=j;break;}
            }
            if(zone<0&&h.zone>=0)h.trail=m.tick+300;
            if(zone>=0&&zone%2!=u.team&&zone!=h.zone&&ready(u,61)){spend(u,61);shield(u,u,150,4,true);}
            h.zone=zone;
        }
        bool home=shop(u);
        u.hp=std::min(u.maxHp,u.hp+dt*(regen+(home?u.maxHp*.12f:0)));
        u.mana=std::min(u.maxMana,u.mana+dt*(b.stats.flow+(home?u.maxMana*.12f:0)));
        if(u.dispatch>0&&(u.dispatch-=dt)<.0001f){
            u.dispatch=0;if(m.safe(b.gate)){
                u.lane=b.gate;u.pos=gate(u.team,u.lane);u.progress=along(u.lane,u.pos);b.ordered=false;b.manual=u.target=-1;
                if(m.n==120)u.pos=legalPoint(u.pos,u.pos);
                emit("dispatch",u.id);
            }else m.message="Unsafe entrance";
        }
        if(u.recall>0&&(u.recall-=dt)<.0001f){
            u.recall=0;u.pos=b.home;u.progress=u.team?m.lanes[u.lane].length:0;b.ordered=false;b.manual=u.target=-1;
            if(m.n==120)u.pos=legalPoint(u.pos,u.pos);
            emit("recall",u.id);
        }
    }
    void updateUnit(Unit& u){
        auto& b=s.ai[u.id];u.moving=false;
        if(u.kind==Hero)heroTick(u);
        if(!u.alive()){
            if(m.n==120&&u.kind==Hero){
                releaseFlank(u);
                s.hero[u.id].approach.clear();s.hero[u.id].approachTarget=-1;
                s.hero[u.id].previousEnemy=-1;
            }
            if(u.actionFrame<120)u.actionFrame++;
            if(waveUnit(u)&&u.actionFrame==120){s.recycle.push_back(u.id);u.actionFrame++;}
            if(u.respawn>0&&(u.respawn-=dt)<.001f){
                u.respawn=0;u.hp=u.maxHp;u.pos=b.home;u.goal=u.pos;u.mana=u.maxMana;u.action=-1;
                if(m.n==120&&(u.kind==Hero||u.kind==Camp))u.goal=u.pos=legalPoint(u.pos,u.pos);
                b.generation++;b.manual=u.target=-1;b.lastCombat=-10000;b.ordered=false;b.reset=false;
                if(u.kind==Hero){
                    b.safeUntil=m.tick+180;u.lane=s.hero[u.id].normalLane;
                    u.progress=u.team?m.lanes[u.lane].length:0;
                    if(!u.id){m.damageTaken={};m.killer=-1;m.absorbed=0;}
                }
            }
            return;
        }
        if(u.kind==Core||u.kind==Inhibitor)return;
        if(u.action>=0){
            u.actionFrame++;if(!b.release&&m.tick>=b.next)u.action=-1;
        }
        u.root=std::max(0.f,u.root-dt);u.stun=std::max(0.f,u.stun-dt);
        if(m.tick>=b.slowEnd)u.slow=0;
        bool frontierHero=m.n==120&&u.kind==Hero;
        bool human=u.id==0&&!m.autoplay;
        if(frontierHero){
            auto& f=s.hero[u.id].flank;
            if(human||u.dispatch>0||u.recall>0)releaseFlank(u);
            else if(f.route>=0){
                if(!f.aborting&&m.tick>=f.until)abortFlank(u);
                if(f.route>=0&&(u.stun>0||b.dashEnd>=m.tick||b.release)){
                    f.checked=m.tick;f.remaining=pathDistance(u.pos,f.points,f.next);
                }
            }
        }
        if(u.stun>0||u.dispatch>0||u.recall>0)return;
        if(b.dashEnd>=m.tick){
            if(walk(u,b.dash,20)||b.dashEnd==m.tick){
                b.dashEnd=0;
                if(u.kind==Hero&&u.action==3&&(u.hero==0||u.hero==5)){
                    auto ids=area(u,u.pos,u.hero==0?1.6f:2.f,false,u.hero==0?1:4);
                    for(int i:ids){
                        auto& v=m.units[i];hit(u,v,(u.hero==0?65:70)*(1+.15f*(u.rank[2]-1))+.5f*(b.stats.atk-heroes[u.hero].atk),0,1);
                        if(!u.hero)control(u,v,.6f,0);
                    }
                }
            }return;
        }
        if(b.release){if(m.tick>=b.release)fire(u);return;}
        if(valid(u.target)){
            auto& v=m.units[u.target];
            if((u.kind!=Hero&&sq(v.pos-u.pos)>144)||(v.kind>=Outer&&!siegeEscort(u,v))||
                (v.kind<Outer&&pastInhibitor(u,v))||
                (m.n==120&&waveUnit(u)&&((siegeAdvance(u)&&v.kind<Outer)||
                    ((m.tick+u.id)%12==0&&!waveCanEngage(u,v))))||
                (u.kind==Hero&&!s.ai[v.id].seen[u.team]))u.target=-1;
        }else u.target=-1;
        if(u.kind==Camp){
            if(u.marked&&u.hp<u.maxHp*.5f){
                if(!b.focus||b.focus<0)b.focus=m.tick;
                auto& tr=m.trails[2*u.lane+(b.home.x+b.home.y>m.side)];
                if(m.tick-b.focus>525||sq(u.pos-tr.b)<.5f){u.marked=false;b.reset=true;}
                else if(m.tick-b.focus>=45&&u.root<=0)walk(u,tr.b,7);
                return;
            }
            if(sq(u.pos-b.home)>100||!valid(u.target))b.reset=sq(u.pos-b.home)>.05f||u.hp<u.maxHp;
            if(b.reset){if(walk(u,b.home,4)){b.reset=false;u.hp=u.maxHp;u.target=-1;}return;}
        }
        if(frontierHero&&!human){
            float speed=moveSpeed(u);
            if((m.tick+u.id)%30==0)reconsiderFlank(u,speed);
            if(followFlank(u,speed))return;
        }
        int interval=u.kind==Hero?(m.coaching&&u.team?48:18):12;
        if((m.tick+u.id)%interval==0||(!valid(u.target)&&waveUnit(u)&&m.tick-b.spawnTick==3000)){
            if((!b.ordered||b.attackMove)&&(!human||b.attackMove||b.manual>=0))u.target=acquire(u);
            if(u.kind==Hero&&!human)bot(u);
        }
        if(b.release||u.recall>0)return;
        if(u.kind==Hero&&!human&&shop(u)&&u.hp<u.maxHp*.85f)return;
        float speed=moveSpeed(u);
        if(valid(u.target)){
            auto& v=m.units[u.target];float d=len(v.pos-u.pos);
            u.transit=false;
            if(d<=b.stats.reach+(v.kind>=Outer?radius(v):0)&&
               (m.n!=120||(!frontierHero&&!waveUnit(u))||los(u.pos,v.pos))){basic(u,v);return;}
            if(u.kind>=Outer||u.root>0)return;
            if(u.kind==Hero&&d>16&&(!frontierHero||human)){order(u,v.pos,true);b.manual=v.id;return;}
            if(frontierHero){
                if((human||d<=16)&&chase(u,v,speed,human))return;
                u.target=-1;
            }else if(m.n==120&&waveUnit(u)){
                if(!siegeAdvance(u)&&waveCanEngage(u,v)){
                    V step=u.pos+dir(v.pos-u.pos)*std::min(d,speed*dt);
                    V tread=m.lanes[u.lane].at(u.progress);
                    if(sq(waveStep(step,tread)-tread)<.000001f){walk(u,v.pos,speed);return;}
                }
                u.target=-1;
            }else{walk(u,v.pos,speed);return;}
        }
        if(u.kind>=Camp||u.root>0)return;
        if(frontierHero&&followApproach(u,speed))return;
        if(b.ordered){pathOrder(u,speed);return;}
        if(human)return;
        auto& l=m.lanes[u.lane];
        float end=u.team?5.f:l.length-5;
        if(u.kind==Hero){
            auto& h=s.hero[u.id];
            if(h.orderEnd&&h.order>=0&&u.lane!=h.order){order(u,m.lanes[h.order].at(m.lanes[h.order].length*.5f),true);return;}
            int enemy=1-u.team;
            int guard=nextStructure(l,enemy);
            if(guard!=m.core[enemy]&&!escort(m.units[guard],u.team)){
                float d=m.units[guard].progress+(u.team?14.f:-14.f);
                end=d;
            }
        }
        if(std::abs(u.progress-end)>.2f)road(u,end,speed);
    }
    void run(){
        m.tick++;m.time=m.tick/60.f;m.assisted|=m.coaching;
        if(m.tick%1800==0)spawn();
        if(m.tick%6==0||m.tick==1){
            s.index(m);
            for(auto& front:s.fronts)front={0.f,0.f};
            for(auto& u:m.units)if(u.alive()){
                if(waveUnit(u)){
                    float& front=s.fronts[u.lane][u.team];
                    front=std::max(front,u.team?m.lanes[u.lane].length-u.progress:u.progress);
                }
                auto& b=s.ai[u.id];
                for(int team=0;team<2;team++)b.seen[team]=sight(u.id,team);
                u.visible=b.seen[0];if(u.kind==Hero&&!b.seen[1-u.team])s.hero[u.id].lastHidden=m.tick+24;
            }
        }
        if(m.tick%60==0){
            for(int k=0;k<int(m.lanes.size());k++)for(int t=0;t<2;t++){
                auto& l=m.lanes[k];bool alert=false;
                for(V point:{m.units[l.inner[t]].pos,gate(t,k)})s.nearby(m,point,20,[&](int i){
                    if(m.units[i].team==1-t&&s.ai[i].seen[t]&&m.units[i].lane==k)alert=true;
                });
                if(alert&&!l.alert[t]&&!t)emit("alert",l.inner[t],-1,float(k));
                l.alert[t]=alert;
            }
            int now=m.tick/60;
            if(now%360==340)emit("camp warning",0);
            if(now%360==0||now%360==30){
                int j=(m.seed+now/360)%(int(m.lanes.size())-1);
                for(int p:{2*j,2*j+1}){
                    int id=m.trails[p].camp;m.units[id].marked=now%360==0;s.ai[id].focus=-1;
                }
            }
        }
        for(auto& u:m.units){if(m.winner>=0)break;updateUnit(u);}
        resolve();
    }
};
}
bool frontierDrySweep(const Match& m,V a,V b){
    const auto& cache=m.sim->frontier;
    return cache.water(m,a)<=-frontierInset&&cache.water(m,b)<=-frontierInset&&
           !cache.waterTrace(m,a,b,frontierInset).hit;
}

bool frontierGameplayRoutes(Match& m){
    if(m.n!=120)return true;
    Game game(m);
    const auto& cache=m.sim->frontier;
    const auto& routes=cache.routes;
    const auto& nav=cache.navigation;
    auto fail=[&](const char* issue,int id){
        std::printf("frontier seed %d %s %d\n",m.seed,issue,id+1);
        return false;
    };
    const int locals=238, exits=111;
    if(routes.size()!=locals+exits)return fail("incorrect route count",int(routes.size())-1);
    for(int i=0;i<int(nav.edges.size());++i){
        const auto& edge=nav.edges[i];
        if(!game.navigationEdge(i))
            return fail(edge.route<0?"blocked direct tread edge":"blocked encounter route",
                        edge.route<0?i:edge.route);
    }
    std::vector<bool> connected(nav.nodes.size());
    std::vector<int> open;
    for(int i=0;i<int(nav.nodes.size());++i){
        if(nav.nodes[i].lane<0&&nav.nodes[i].trail<0)continue;
        connected[i]=true;
        open.push_back(i);
    }
    for(size_t i=0;i<open.size();++i){
        int node=open[i];
        for(int id:nav.nodes[node].edges){
            const auto& edge=nav.edges[id];
            int next=edge.a==node?edge.b:edge.a;
            if(!connected[next]){connected[next]=true;open.push_back(next);}
        }
    }
    int previousSite=-1,previousBranch=-1;
    for(int i=0;i<int(routes.size());++i){
        const auto& r=routes[i];
        const auto& branch=nav.branches[i];
        if(branch.size()<2||r.exit!=(i>=locals))return fail("invalid encounter route",i);
        if(!r.exit){
            const int site=cache.crossing(i);
            if(site<previousSite||site>previousSite+1||r.branch!=(site==previousSite?previousBranch+1:0))
                return fail("invalid encounter route order",i);
            previousSite=site;previousBranch=r.branch;
        }
        for(size_t end:{size_t(0),branch.size()-1}){
            const int id=branch[end];
            const auto& mouth=nav.nodes[id];
            bool attached=false;
            if(r.exit)attached=end==0?mouth.trail==r.trail:mouth.lane==r.lane;
            else{
                attached=r.trail<0?mouth.lane==r.lane:mouth.trail==r.trail;
                for(int link:mouth.edges){
                    int other=nav.edges[link].route;
                    if(other>=0&&other!=i&&!routes[other].exit&&cache.crossing(other)==cache.crossing(i))
                        attached=true;
                }
            }
            if(!attached||!connected[id])return fail("unjoined encounter mouth",i);
            const int neighbor=branch[end==0?1:end-1];
            V into=nav.nodes[neighbor].pos-mouth.pos;
            V jitter=dir(V(-into.y,into.x))*.5f;
            for(V start:{mouth.pos-jitter,mouth.pos+jitter}){
                if(!game.frontierClear(start,mouth.pos)||!game.frontierClear(mouth.pos,start)||
                   !game.frontierClear(start,nav.nodes[neighbor].pos)||
                   !game.frontierClear(nav.nodes[neighbor].pos,start))
                    return fail("blocked mouth offset",i);
            }
        }
        if(r.exit||r.branch!=0||r.trail>=0||r.region!=3)continue;
        // Changed treads carve dry channels through the nominal pool footprints.
        // Find real open water and test the bank against the live triangle field.
        for(V bounds:{V(-11,-5),V(18,23)}){
            bool bankFound=false;
            for(float y=bounds.x+.25f;y<bounds.y&&!bankFound;y+=.5f){
                for(float x=-5.75f;x<6.f&&!bankFound;x+=.5f){
                    V pool=r.center+x*r.forward+y*r.side;
                    if(cache.water(m,pool)<=0.f)continue;
                    for(float dry:{-8.f,8.f}){
                        V bank=r.center+dry*r.forward+y*r.side;
                        if(cache.water(m,bank)>-frontierInset)continue;
                        auto hit=cache.waterTrace(m,bank,pool,frontierInset);
                        if(hit.hit&&hit.t>0.f&&hit.t<1.f&&glm::dot(hit.normal,pool-bank)<0.f)
                            bankFound=true;
                    }
                }
            }
            if(!bankFound)return fail("missing open pool or bank",i);
        }
    }
    if(previousSite+1!=int(m.lanes.size()+m.trails.size()))return fail("missing encounter site",previousSite+1);
    return true;
}

bool Match::setup(int teamSize,int mapSeed,int pick,const Json& ledger,int lane){
    *this=Match{};
    if(teamSize<5||teamSize>200||mapSeed<0||pick<0||pick>5){message="Invalid team size, seed or hero";return false;}
    n=teamSize;seed=mapSeed;sim=std::make_shared<State>();sim->rng.seed(seed);
    try{
        if(ledger.contains("items")){
            for(auto& x:ledger.at("items")){
                int k=itemId(x.at("id").get<std::string>());if(k<0){message="Invalid item ID";return false;}
                auto& item=sim->data[k];item.cost=x.at("gold").get<int>();item.cd=x.at("cooldown_s").get<int>();
                for(auto& p:x.at("components")){
                    int id=itemId(p.get<std::string>());if(id<0||id>=k){message="Invalid recipe";return false;}
                    item.parts.push_back(id);
                }
                auto& a=item.stats;auto& v=x.at("stats");
                a.hp=v.value("health",0.f);a.mana=v.value("mana",0.f);a.armor=v.value("armor",0.f);a.res=v.value("resistance",0.f);
                a.atk=v.value("attack",0.f);a.speed=v.value("attack_speed",0.f);a.power=v.value("power",0.f);a.regen=v.value("regen",0.f);
                a.flow=v.value("flow",0.f);a.move=v.value("move",0.f);a.crit=v.value("crit",0.f);a.care=v.value("care",0.f);
                a.pierce=v.value("pierce",0.f);a.breach=v.value("breach",0.f);a.haste=v.value("haste",0.f);a.resolve=v.value("resolve",0.f);
            }
        }
        Game g(*this);if(!g.routes(ledger)){message="Invalid route clearance. Choose another seed.";return false;}
        if(n==120)sim->frontier.setup(*this);
        g.actors(pick,lane,ledger);
        if(n==120)sim->frontier.indexTurrets(*this);
        for(auto& u:units){for(int t=0;t<2;t++)sim->ai[u.id].seen[t]=g.sight(u.id,t);u.visible=sim->ai[u.id].seen[0];}
        return true;
    }catch(const std::exception& e){message=e.what();return false;}
}
void Match::step(){if(sim&&winner<0&&!units.empty())Game(*this).run();}
void Match::update(float seconds){
    if(!sim||units.empty()||!std::isfinite(seconds)||seconds<=0)return;
    sim->carry+=seconds*60.;while(sim->carry>=.999999&&winner<0){sim->carry-=1;step();}
}
void Match::move(V p,bool aggressive){if(sim&&units[0].alive())Game(*this).order(units[0],p,aggressive);}
void Match::attack(int id){
    if(!sim||!visible(id)||!units[id].alive()||units[id].team==0||!units[0].alive())return;
    stop();sim->ai[0].manual=units[0].target=id;
}
void Match::stop(){
    if(!sim)return;
    auto& u=units[0];auto& b=sim->ai[0];u.goal=u.pos;u.target=b.manual=-1;u.recall=u.dispatch=0;
    if(n==120){
        Game(*this).releaseFlank(u);
        sim->hero[0].approach.clear();sim->hero[0].approachTarget=-1;
    }
    b.ordered=b.attackMove=false;b.release=0;u.action=-1;u.transit=false;
}
bool Match::learn(int k){return sim&&Game(*this).learn(units[0],k);}
bool Match::cast(int k,V p,int target){return sim&&Game(*this).cast(units[0],k,p,target);}
bool Match::buy(int id){return sim&&Game(*this).buy(units[0],id);}
int Match::price(int id)const{if(!sim)return -1;Bag bag=units[0].items;return Game(const_cast<Match&>(*this)).price(bag,id);}
bool Match::atShop()const{return sim&&!units.empty()&&Game(const_cast<Match&>(*this)).shop(units[0]);}
bool Match::sell(int slot){
    if(!atShop()||slot<0||slot>=6)return false;
    auto& u=units[0];int id=u.items[slot];if(id<0)return false;
    u.gold+=sim->data[id].cost*3/5;u.items[slot]=-1;Game(*this).stats(u);return true;
}
bool Match::use(int slot,V p,int target){return sim&&Game(*this).use(units[0],slot,p,target);}
bool Match::recall(){if(!sim||!units[0].alive()||units[0].stun>0)return false;stop();units[0].recall=6;return true;}
bool Match::safe(int k) const{
    if(k<0||k>=int(lanes.size()))return false;V p=lanes[k].at(12);
    for(auto& u:units)if(u.team==1&&u.alive()&&u.kind<Camp&&sq(p-u.pos)<225)return false;
    return true;
}
bool Match::dispatch(int k){
    if(!atShop()||!safe(k)||units[0].stun>0)return false;
    stop();units[0].dispatch=4;sim->ai[0].gate=k;return true;
}
bool Match::command(const std::string& verb,int k){
    if(!sim||k<0||k>=int(lanes.size())||(verb!="defend"&&verb!="push"&&verb!="retreat"&&verb!="assist"))return false;
    std::vector<std::pair<float,int>> candidates;
    V p=lanes[k].at(verb=="retreat"?12:verb=="defend"?units[lanes[k].inner[0]].progress:lanes[k].length*.5f);
    for(int i=1;i<n;i++)if(units[i].alive()&&units[i].hp>.28f*units[i].maxHp)candidates.emplace_back(sq(units[i].pos-p),i);
    std::sort(candidates.begin(),candidates.end());int count=0;
    for(auto [d,i]:candidates){
        if(count++>=2)break;
        sim->hero[i].order=k;sim->hero[i].orderEnd=tick+720;
        Game(*this).order(units[i],p,verb!="retreat");
    }
    message=candidates.empty()?"No safe responder":"On my way";Game(*this).emit("command",0,-1,float(k));return !candidates.empty();
}
void Match::ping(V p){
    if(!sim||tick-sim->lastPing<100)return;sim->lastPing=tick;
    effects.push_back({p,p,0,-1,5,6,6,2});Game(*this).emit("ping",0);events.back().pos=p;
}
bool Match::visible(int id,int t)const{return sim&&id>=0&&id<int(units.size())&&t>=0&&t<2&&sim->ai[id].seen[t];}
int Match::nearest(V p,float r,int t)const{
    int id=-1;float best=r*r;for(auto& u:units)if(u.alive()&&u.visible&&(t<0||u.team==t)){
        float d=sq(u.pos-p);if(d<best){best=d;id=u.id;}
    }
    return id;
}
bool towerProtectionFixture(Match& m,int team){
    Game engine(m);
    // The fixture isolates damage from terrain and uses the fifth wave for Heavy escorts.
    m.cover.clear();
    m.tick=601;
    m.wave=4;
    engine.spawn();
    auto heavy=std::find_if(m.units.begin(),m.units.end(),[&](const Unit& u){
        return u.kind==Heavy&&u.team==1-team&&u.lane==0;
    });
    if(heavy==m.units.end())return false;
    auto& attacker=*heavy;
    auto& lane=m.lanes[0];
    auto& outer=m.units[lane.outer[team]];
    auto& inner=m.units[lane.inner[team]];
    auto& other=m.units[m.lanes[1].outer[team]];
    auto damage=[&](Unit& tower){
        attacker.lane=tower.lane;
        attacker.pos=tower.pos+V(2,0);
        m.sim->index(m);
        return engine.hit(attacker,tower,100,2,0);
    };
    if(damage(outer)!=150||damage(inner)!=0)return false;
    // Normal progression forbids this order. Change only this inner in the fixture.
    inner.hp=0;
    return damage(outer)==200&&damage(other)==150;
}
bool objectiveFixture(Match& m,float jitter){
    Game engine(m);
    auto& state=*m.sim;
    m.tick=601;m.time=m.tick/60.f;
    int start=int(m.units.size());
    engine.spawn();
    auto& hero=m.units[0];
    auto& ally=m.units[1];
    auto& enemy=m.units[m.n];
    auto earned=[&](const std::string& key){return std::count(m.awards.begin(),m.awards.end(),key)==1;};
    auto& first=m.units[start+int(m.lanes.size())*4];
    engine.hit(hero,first,10000,0,0);
    if(!earned("First Harvest"))return false;
    for(int j=0;j<2;j++){
        auto& camp=m.units[m.trails[j].camp];
        camp.hp=camp.maxHp;
        if(engine.hit(hero,camp,100,0,0)<=0||camp.target!=hero.id)return false;
        engine.hit(hero,camp,10000,0,0);
        if(camp.alive()||camp.respawn!=35)return false;
        if(earned("Trail Keeper")!=bool(j))return false;
    }
    ally.hp=50;
    engine.shield(ally,ally,100,3,true);engine.hit(enemy,ally,70,2,1);
    if(earned("Timely Shelter"))return false;
    engine.shield(hero,ally,105,3);engine.hit(enemy,ally,70,2,1);
    if(!earned("Timely Shelter"))return false;
    auto& lane=m.lanes[0];
    auto& home=m.units[lane.inner[0]];
    home.hp-=1;
    for(int i=0;i<2;i++){
        auto& foe=m.units[m.n+i];foe.pos=home.pos+V(12,jitter);
        state.ai[home.id].lastDamaged=m.tick-601+i;
        state.ai[home.id].lastCombat=m.tick;
        engine.hit(hero,foe,5,0,0);engine.hit(ally,foe,10000,0,0);
        if(earned("Hold the Gate")!=bool(i))return false;
    }
    auto& escort=m.units[start];
    auto& target=m.units[m.core[1]];
    for(int id:{lane.outer[1],lane.inner[1],lane.inhibitor[1],target.id}){
        if(id<0)continue;
        auto& tower=m.units[id];
        float limit=id==target.id?15.f:12.f;
        escort.pos=tower.pos+V(limit+.1f,0);state.index(m);
        if(engine.escort(tower,0))return false;
        escort.pos=tower.pos+V(limit-.55f+jitter,0);state.index(m);
        if(!engine.escort(tower,0))return false;
        hero.pos=tower.pos-V(id==target.id?5.f:2.5f,jitter);
        if(engine.hit(hero,tower,50000,0,1)!=0)return false;
        if(id!=target.id)engine.hit(hero,tower,50000,0,0);
    }
    target.hp=1;
    hero.lane=0;hero.target=-1;hero.stun=0;
    escort.stun=3;
    state.ai[target.id].seen[0]=true;target.visible=true;
    return m.winner<0&&m.awards.size()==4;
}
bool inhibitorFixture(Match& m,int team){
    if(!m.sim||m.n!=120||m.seed!=742||m.lanes.size()!=35||team<0||team>1||m.winner>=0)return false;
    Match probe=m;
    probe.sim=std::make_shared<State>(*m.sim);
    auto& state=*probe.sim;
    Game engine(probe);
    const int attacker=1-team;
    const auto& lane=probe.lanes[0];
    const auto& other=probe.lanes[1];
    if(!engine.valid(lane.inhibitor[team])||!engine.valid(other.inhibitor[team]))return false;
    probe.cover.clear();
    probe.tick=72000;probe.time=1200;probe.wave=5;
    for(auto& u:probe.units)if(waveUnit(u))u.hp=0;
    engine.spawn(); // wave six includes ordinary Heavy units
    int heavy=-1,otherEscort=-1;
    for(const auto& u:probe.units)if(u.alive()&&waveUnit(u)){
        if(u.superMinion)return false;
        if(u.team!=attacker)continue;
        if(u.lane==0&&u.kind==Heavy)heavy=u.id;
        if(u.lane==1&&u.kind==Heavy)otherEscort=u.id;
    }
    if(heavy<0||otherEscort<0)return false;
    auto& inhibitor=probe.units[lane.inhibitor[team]];
    auto& core=probe.units[probe.core[team]];
    auto& siege=probe.units[heavy];
    auto& escort=probe.units[otherEscort];
    auto& hero=probe.units[attacker*probe.n];
    hero.pos=inhibitor.pos;
    state.index(probe);
    if(engine.hit(hero,inhibitor,100,0,0)!=0)return false;
    siege.pos=inhibitor.pos;siege.progress=inhibitor.progress;
    state.index(probe);
    if(engine.hit(hero,inhibitor,100,0,0)!=0)return false;
    probe.units[lane.outer[team]].hp=0;probe.units[lane.inner[team]].hp=0;
    if(engine.hit(hero,inhibitor,100,0,0)<=0||!inhibitor.alive())return false;

    // A different broken lane may escort its own wave, but cannot unlock this siege unit.
    auto& otherOuter=probe.units[other.outer[team]];
    auto& otherInner=probe.units[other.inner[team]];
    auto& otherInhibitor=probe.units[other.inhibitor[team]];
    const float outerHp=otherOuter.hp,innerHp=otherInner.hp,inhibitorHp=otherInhibitor.hp;
    otherOuter.hp=otherInner.hp=otherInhibitor.hp=0;
    escort.pos=core.pos;
    state.index(probe);
    if(!engine.siegeEscort(escort,core)||engine.acquire(siege)!=inhibitor.id||
       engine.hit(siege,core,100,0,0)!=0)return false;
    engine.road(siege,team?lane.length:0.f,5.f);
    if(siege.progress!=inhibitor.progress)return false;
    otherOuter.hp=outerHp;otherInner.hp=innerHp;otherInhibitor.hp=inhibitorHp;
    if(engine.hit(hero,inhibitor,10000,0,0)<=0||inhibitor.alive()||inhibitor.respawn!=0)return false;
    if(engine.acquire(siege)!=core.id||engine.hit(siege,core,100,0,0)<=0)return false;

    const float heavyHp=siege.maxHp,heavyAttack=state.ai[heavy].stats.atk;
    for(auto& u:probe.units)if(waveUnit(u))u.hp=0;
    probe.tick+=1800;
    probe.time=probe.tick/60.f;
    engine.spawn(); // wave seven has no ordinary Heavy; the super must still spawn
    int supers=0;
    for(const auto& u:probe.units)if(u.alive()&&u.superMinion){
        if(u.kind!=Heavy||u.team!=attacker||u.lane!=0||u.maxHp<=heavyHp||state.ai[u.id].stats.atk<=heavyAttack)return false;
        ++supers;
    }
    return supers==1;
}
} // namespace PM
