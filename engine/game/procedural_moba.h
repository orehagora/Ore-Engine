#pragma once
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace PM {
using V = glm::vec2;
enum Kind { Hero, Melee, Ranged, Heavy, Camp, Outer, Inner, Core, Inhibitor };
struct Unit {
    int id=-1, team=0, lane=0, jungle=-1, hero=0; // 0 SW, 1 NE, 2 neutral. Hero and lane zero-based.
    Kind kind=Hero;
    V pos{}, face{1,0}, goal{};
    float hp=0, maxHp=0, mana=0, maxMana=0, shield=0, respawn=0, gold=600, xp=0;
    int level=1, points=1, kills=0, deaths=0, assists=0, farm=0, towers=0, camps=0;
    float coreDamage=0, progress=0, stun=0, root=0, slow=0, recall=0, dispatch=0;
    int target=-1, action=-1, actionFrame=0; // -1 idle, 0 attack, 1..4 QWER, 5 hit, 6 death
    bool moving=false, visible=true, transit=false, marked=false;
    bool superMinion=false;
    std::array<int,4> rank{};
    std::array<float,4> cd{};
    std::array<int,6> items{{-1,-1,-1,-1,-1,-1}}; // indices in root["items"]
    std::array<float,6> itemCd{};
    bool alive() const {return hp>0;}
};
struct Lane {
    std::vector<V> path;
    std::vector<float> dist;
    float length=0;
    int region=0, assigned=0; // 0..4
    int outer[2]{},inner[2]{};
    int inhibitor[2]{-1,-1};
    bool alert[2]{};
    V at(float distance) const;
};
struct Trail { V a{},center{},b{}; int lane=0, camp=-1; };
struct Cover { V pos{}; float radius=0; };
struct Effect { V from{},to{}; int source=-1,target=-1,skill=0; float remaining=0,duration=0,radius=0; };
struct Event { int tick=0,source=-1,target=-1; std::string type; float amount=0; V pos{}; };
struct State;
struct Match {
    int n=0,seed=742,tick=0,winner=-1,player=0,wave=0,kills[2]{},core[2]{};
    float side=0,time=0;
    V base[2]{};
    bool autoplay=false,coaching=false,assisted=false;
    std::array<float,3> damageTaken{}; float absorbed=0; int killer=-1;
    std::string message;
    std::vector<Unit> units; // heroes 0..2*n-1, player always index 0
    std::vector<Lane> lanes;
    std::vector<Trail> trails;
    std::vector<Cover> cover;
    std::vector<Effect> effects;
    std::vector<Event> events; // recent events, oldest first
    std::vector<std::string> awards;
    bool setup(int teamSize,int mapSeed,int hero,const nlohmann::json& ledger,int lane=-1);
    void update(float seconds); // fixed 60 Hz
    void step();
    void move(V p,bool attackMove=false);
    void attack(int id);
    void stop();
    bool cast(int slot,V p,int target=-1); // slots zero-based
    bool learn(int slot);
    bool buy(int item);
    int price(int item) const;
    bool sell(int slot);
    bool use(int slot,V p,int target=-1);
    bool recall();
    bool dispatch(int lane);
    bool safe(int lane) const;
    bool command(const std::string& verb,int lane);
    void ping(V p);
    bool atShop() const;
    bool visible(int id,int team=0) const;
    int nearest(V p,float radius,int team=-1) const;
    std::shared_ptr<State> sim;
};
bool inhibitorFixture(Match& m,int team); // team is the defending side
}

