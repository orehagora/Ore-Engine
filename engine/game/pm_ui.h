#pragma once
#include "procedural_moba.h"
#include <map>
namespace PM {
struct Interface {
    int screen=1,n=120,hero=0,lane=17,seed=742;
    float elapsed=0;
    bool exitRequested=false;
    int pendingCast=-1,pendingItem=-1,spectate=-1;
    V inspect{-1,-1};
    int master=80,music=60,effects=90;
    bool reduced=true,symbols=true,hints=false,offer=false;
    float lastDeath=-200.f;
    int remap(int key) const;
    void draw(Match&,const nlohmann::json& ledger,uint32_t* px,int w,int h,const std::string& title);
    bool input(Match&,const nlohmann::json& ledger,int key,int x,int y);

    int setupFocus=0,shopItem=0,setting=0,pauseChoice=0,typedValue=0,commandChoice=-1;
    int selectedLane=-1,capture=-1,previous=3;
    bool confirmExit=false,editing=false,showStats=false;
    std::map<int,int> bindings;
    int screenW=640,screenH=480;
    std::array<int,58> alertStart{};
    std::string feedback;
    float feedbackUntil=0;
};
}

