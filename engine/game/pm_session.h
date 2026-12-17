#pragma once
#include "pm_ui.h"
struct Game;
struct View;
struct ShmInput;
namespace PM {
inline const std::string root="res://assets/games/procedural_moba/";
struct Session {
    Match match;
    Interface ui;
    nlohmann::json ledger;
    V center{},mouse{320,240};
    float half=16,shake=0;
    int held=-1,button=0,prior=0;
    std::array<bool,512> keys{};
    bool follow=true,attackMove=false,inspection=false;
    std::string title;
    int revision=0;
    int alertAt=0;
    int loaded=0;
    bool testing=false;
    std::string matchId;
    nlohmann::json profile;
    size_t savedAwards=0;
};
void attach(Game&);
void pointer(Game&,const ShmInput&,bool,float);
void wheel(Game&,int);
void tick(Game&);
bool scene(const Game&,View&);
void render(const Game&);
void hud(const Game&,uint8_t*,int,int);
int checks(const std::string&,int);
}
