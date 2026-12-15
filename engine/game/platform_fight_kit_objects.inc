if(p.id=="c_ladylimee")continue;
if(p.id=="f03"&&o.prop){
  if(o.prop==1&&o.wait)continue;
  if(o.v.x<0)at=glm::rotate(at,glm::pi<float>(),{0,1,0});
  if(o.prop==2||o.prop==5)at=glm::rotate(at,o.prop==5?-.58f:o.age*.41f,{0,0,1});
  suit_effect(p,o.prop==2?"arc":o.prop==3?"orb":o.prop==4?"trail":"spark",at,o.prop==3?(o.wait==3?5.6f:1.21f):1.39f);
  continue;
}
if(p.id=="f04e"&&o.prop){
  if(o.v.x<0)at=glm::rotate(at,glm::pi<float>(),{0,1,0});
  suit_effect(p,o.prop==1?"orb":o.prop==4?"shell":"comet",at,o.prop==1?.84f+o.pressure*1.44f:o.prop==4?(o.age>=73?3.35f:.79f):o.prop==3?1.55f:1);continue;
}
if(p.id=="f09"&&o.prop){
  suit_effect(p,o.prop==1?"fire":"cup",at,1.22f);continue;
}
if(p.id=="f13e"&&o.prop==8){suit_effect(p,"spore",at,1.22f);continue;}
if(p.id=="f13e"&&o.prop==9){for(int i=0;i<8;i++)suit_effect(p,"ribbon",glm::rotate(at,.7854f*i,{0,0,1}),1.44f);continue;}
if(p.id=="f13e"&&o.prop){
  if(o.prop==7){
    for(int j=0;j<8;j++)suit_effect(p,"petal",glm::rotate(at,j*.7854f+o.age*.03f,{0,0,1}),1.6f);
    suit_effect(p,"spore",at,1.85f);
  }else{
    suit_effect(p,"root",at,1.15f);
    for(int j=0;j<o.prop;j++)suit_effect(p,"petal",glm::rotate(glm::translate(at,{0,.16f,0}),-.56f+j*.33f,{0,0,1}),.6f);
  }
  continue;
}
if(p.id=="f17"&&o.prop){
  if(o.target<0)at=glm::rotate(at,glm::pi<float>(),{0,1,0});
  if(o.prop==1){
    int count=o.wait>=16?9:3;
    for(int j=0;j<count;j++)suit_effect(p,"flame",glm::rotate(at,j*6.283f/count+o.age*.17f,{0,0,1}),o.wait>=16?1.3f:.41f);
  }else{
    auto place=[&](const char* part,float x,float y,float a,float scale){suit_effect(p,part,glm::rotate(glm::translate(at,glm::vec3(x,y,.16f)),a,{0,0,1}),scale);};
    if(o.mark){place("chest",0,.06f,-1.5f,.68f);place("helm",-.34f,.12f,1.32f,.74f);continue;}
    int stage=o.wait?int(o.pressure):o.age<20?1:o.age<28?2:o.age<38?3:o.age<50?4:5;
    place("chest",0,.27f,0,1.58f);
    place("arc",0,.28f,-1.5f,.27f);
    if(stage>=2)place("arm",.13f,1.09f,o.wait?-.25f:-.92f,1.62f);
    if(stage>=3)place("shoulder",-.21f,1.04f,0,1.6f);
    if(stage>=4)place("helm",0,1.3f,0,1.53f);
    if(o.age>=45)place("shoulder",.52f,.81f,-.79f,1.74f);
    if(stage==5)place("shoulder",.28f,1.05f,0,1.45f);
    if(o.wait)place("arc",.42f,1.05f,1.2f-o.wait*.11f,.6f+stage*.24f);
  }continue;
}
if(p.id=="f19"){suit_effect(p,"spark",glm::rotate(at,o.age*.4f,{0,0,1}),.64f);continue;}
if(p.id=="f24"){suit_effect(p,o.overdrive?"wave":"orb",glm::rotate(at,o.age*.28f,{0,0,1}),o.radius*1.84f);continue;}
if(p.id=="f26"&&o.prop){
  if(o.prop==4){for(int j=0;j<7;j++)suit_effect(p,"torch",glm::rotate(at,j*.8976f,{0,0,1}),1.26f);}
  else suit_effect(p,o.prop==3?"mark":o.prop==2?"drop":o.prop==7?"apple":"food",glm::rotate(at,o.age*.19f,{0,0,1}),o.prop==3?2.4f:1.18f);
  continue;
}
if(p.id=="f28"&&o.prop==1){suit_effect(p,"spark",glm::rotate(at,std::atan2(o.v.y,o.v.x),{0,0,1}),1.6f+o.pressure);continue;}
if(p.id=="f28e"&&o.prop==1){suit_effect(p,"spark",glm::rotate(at,std::atan2(o.v.y,o.v.x),{0,0,1}),1.6f+o.pressure);continue;}
if(p.id=="f34"&&o.prop){
  if(o.prop==2)at=glm::rotate(at,o.age*.41f,{0,0,1});
  suit_effect(p,o.prop==1?"seed":o.prop==2?"leaf":o.prop==3?"flame":"water",at,o.prop==1?1.22f:o.prop==2?1.23f:.66f);continue;
}
if(p.id=="f36"&&o.prop){
  suit_effect(p,o.prop==1?"nut":o.prop==2?"peel":o.prop==3?"pack":"flash",glm::rotate(at,glm::length(o.v)>.2f?o.age*.24f:0.f,{0,0,1}),o.prop==4?2.3f:1.f);
  continue;}
if(p.id=="f37"&&o.prop){
  const char* effect[]={"pulse","ice","flame","bolt","field","star"};
  suit_effect(p,effect[o.prop],glm::rotate(at,o.age*.23f,{0,0,1}),o.prop==1?2.37f:o.prop==4?1.51f:1.11f);
  if(o.prop==3)for(int j=1;j<=5;j++)suit_effect(p,"bolt",glm::translate(at,glm::vec3(-o.v*(.018f*j),0)),1-.14f*j);
  continue;
}
if(p.id=="f39"){
  suit_effect(p,o.prop==1?"bounce":"spark",glm::rotate(at,o.age*.26f,{0,0,1}),1.05f);
  continue;
}
if(p.id=="f41"){suit_effect(p,"aura",glm::rotate(at,o.age*.28f,{0,0,1}),o.radius*3.43f);continue;}
if(p.id=="f42"){
  auto center=glm::translate(glm::mat4(1),glm::vec3(o.p,.31f));
  if(o.prop==3)suit_effect(p,"gyro",glm::rotate(center,o.age*.43f,{0,1,0}),1);
  else if(o.prop==4){
    auto& pilot=s.fighters[o.owner];
    for(auto& rival:s.fighters)if(rival.team!=pilot.team&&o.age<42){
      auto dest=rival.p+glm::vec2(0,.88f)-o.p;
      for(int i=0;i<3;i++)suit_effect(p,"ray",glm::rotate(glm::translate(center,glm::vec3(dest*((o.age%6+2*i)%6/6.f),0)),std::atan2(dest.y,dest.x),{0,0,1}),.74f);
    }
    if(o.age>=42){
      auto m=glm::rotate(center,std::atan2(pilot.f42.aim/65.f,float(pilot.facing)),{0,0,1});
      suit_effect(p,"ray",glm::scale(glm::translate(m,{4.8f,0,0}),{18.f,o.age>=82?20.f:9.f,3.f}),1);
    }
  }else suit_effect(p,"ray",glm::rotate(center,std::atan2(o.v.y,o.v.x),{0,0,1}),o.prop==2?2.6f:1.3f);
  continue;
}
if(p.id=="f44"){
  if(o.prop==1)suit_effect(p,"comet",at,1);
  if(o.prop==2){
    const auto center=glm::translate(glm::mat4(1),glm::vec3(o.p,.28f));
    if(o.wait<6)suit_effect(p,"lock",center,.86f);
    else if(o.wait<=37){
      for(int j=-1;j<=1;j++){
        float x=(o.wait-21)*.17f+j*.68f;
        auto model=glm::translate(center,{x,1.34f+j*.31f,-.24f});
        suit_effect(p,"craft",model,.69f);
        auto beam=glm::translate(center,{x*.5f,.67f+j*.155f,0});
        beam=glm::rotate(beam,std::atan2(1.34f+j*.31f,x),{0,0,1});
        suit_effect(p,"comet",glm::scale(beam,{glm::length(glm::vec2(x,1.34f+j*.31f))/.62f,.65f,1.f}),1);
      }
    }else for(int j=0;j<7;j++)suit_effect(p,"claw",glm::rotate(center,j*.899f,{0,0,1}),2.8f);
  }
  continue;
}
if(p.id=="f46"){
  auto center=glm::translate(glm::mat4(1),glm::vec3(o.p,.18f));
  if(o.prop==1)suit_effect(p,"disc",glm::rotate(center,o.parked?0.f:.28f*o.age,{0,0,1}),1);
  if(o.prop==2){
    suit_effect(p,"mote",center,o.wait>=150?3.8f:o.attached>=0?1.15f+.32f*std::sin(.3f*o.wait):1.14f);
    if(o.wait>=150)for(int j=0;j<5;j++)suit_effect(p,"spark",glm::rotate(center,j*1.25f+o.wait*.3f,{0,0,1}),1.7f);
  }
  if(o.prop==3)suit_effect(p,"spring",center,1.4f);
  if(o.prop==4)for(int j=0;j<4;j++){
    auto orbit=glm::rotate(center,j*1.5708f+.13f*o.age,{0,0,1});
    suit_effect(p,"leaf",glm::translate(orbit,{.92f,0,0}),1.12f);
  }
  if(o.prop==5||o.prop==6)suit_effect(p,"mote",at,o.prop==5?1.f:o.radius*11.f);
  if(o.prop==7)suit_effect(p,"gust",glm::rotate(center,.4f*o.age,{0,1,0}),1.6f);
  if(o.prop==8)suit_effect(p,"knuckle",center,1.23f);
  if(o.prop==9){
    suit_effect(p,"gust",glm::rotate(center,o.age*.25f,{0,0,1}),2);
    if(o.wait>=5&&o.touched){
      const auto& h=s.fighters[o.owner];
      for(int j=0;j<5;j++){
        auto from=h.p+glm::vec2(0,.19f+j*.45f);
        auto v=o.p-from;
        auto beam=glm::translate(glm::mat4(1),glm::vec3((o.p+from)*.5f,.2f));
        beam=glm::rotate(beam,std::atan2(v.y,v.x),{0,0,1});
        suit_effect(p,"trail",glm::scale(beam,{glm::length(v)/.65f,1.f+.3f*std::sin(o.age+j),1.f}),1);
      }
    }
  }
  continue;
}
if(p.id=="f47"){
  if(o.prop==3){
    Fighter ghost{};ghost.profile=o.source_profile;ghost.facing=o.v.x<0?-1:1;
    ghost.p=o.p-glm::vec2(0,.86f);ghost.action=Action::Heavy;ghost.variant=o.pose%3;
    ghost.move.total=46;ghost.frame=ghost.variant==1?11:17;
    if(o.pose==3){ghost.action=Action::Air;ghost.variant=0;ghost.move.total=34;ghost.frame=9;}
    if(o.pose==4){ghost.action=Action::Jab;ghost.variant=1;ghost.move.total=29;ghost.frame=3;}
    if(o.pose==5){ghost.action=Action::Tilt;ghost.variant=0;ghost.move.total=32;ghost.frame=6;}
    ghost.motion_ticks=o.pose==5?-200:-100;
    actor_draw(s,ghost,false);
  }else{
    if(o.prop==2)at=glm::rotate(at,-o.age*.16f,{0,0,1});
    suit_effect(p,o.prop==2?"ball":"sun",at,o.prop==2?1.f:.64f+o.pressure*1.32f);
  }
  continue;
}
if((p.id=="f79"||p.id=="f80")&&o.prop){
  if(o.prop==1)at=glm::rotate(at,o.age*.49f,{0,0,1});
  else if(o.prop!=4)at=glm::rotate(at,.59f*(o.v.x>0?1:-1),{0,0,1});
  suit_effect(p,o.prop==1?"edge":"light",at,o.prop==4?2.6f:o.prop==1?1.1f:.62f);
  continue;
}
if(p.id=="f82"&&o.prop){
  if(o.v.x<0)at=glm::rotate(at,glm::pi<float>(),{0,1,0});
  suit_effect(p,o.prop==2?"bolt":o.prop==3?"ice":"flame",at,o.prop==2?1.84f:1.46f);
  continue;
}
