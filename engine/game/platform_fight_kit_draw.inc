if(profile.id=="f12"&&!winner&&f.action==Action::Special&&f.variant==3&&f.frame>=3&&f.frame<f.move.total-10){
  for(int j=0;j<int(model->nodes.size());j++){
    auto n=model->nodes[j].name;
    if(n.find("mesh_eye")==0||n.find("mesh_pupil")==0||n.find("mesh_gleam")==0)
      local[j]=glm::scale(glm::translate(glm::mat4(1),glm::vec3(.009f,-.052f,0)),glm::vec3(1,.083f,1));
  }
}
if(profile.id=="f12"&&!winner){
  int v=f.variant,t=f.frame;
  bool heavy=f.action==Action::Heavy,tilt=f.action==Action::Tilt,air=f.action==Action::Air,taunt=f.action==Action::Taunt;
  float weight=taunt?std::sin(t*.04363f):std::clamp(std::min((t-f.move.start+4)/4.f,(f.move.start+f.move.active+4-t)/4.f),0.f,1.f);
  if((heavy||tilt||air||taunt)&&weight>0)for(int j=0;j<int(model->nodes.size());j++){
    auto& node=model->nodes[j];bool nearSide=node.name=="near_leg";
    if(!nearSide&&node.name!="far_leg")continue;
    float sign=nearSide?1.f:-1.f;
    glm::vec3 delta{};
    if(heavy&&v==2)delta={sign*.34f,.115f,-.14f*sign};
    if(heavy&&!v&&nearSide)delta={.33f,.19f,-.08f};
    if(tilt&&nearSide)delta=v==1?glm::vec3(-.36f,.54f,0):glm::vec3(.33f,v?.02f:.23f,0);
    if(air&&v==4)delta={sign*.08f,-.07f-.035f*sign*std::cos(t*1.047f),0};
    if(air&&v==2)delta={-.39f,.19f,-.08f*sign};
    if(air&&!v)delta={sign*.32f,.23f,-sign*.11f};
    if(air&&v==1&&nearSide)delta={.38f,.14f,0};
    if(taunt&&v==1)delta={sign*.31f*std::sin(t*.24f),.12f,.15f*sign*std::cos(t*.24f)};
    auto it=local.find(j);auto base=it==local.end()?node_local(node):it->second;
    local[j]=glm::translate(glm::mat4(1),weight*delta)*base;
  }
}
if(profile.id=="f13e"&&f.action==Action::Air&&f.variant==1&&!winner){
  for(int j=0;j<int(model->nodes.size());j++)if(model->nodes[j].name=="mesh_crown"||model->nodes[j].name=="mesh_jewel")local[j]=glm::scale(glm::mat4(1),glm::vec3(.0001f));
}
if(profile.id=="f36"&&f.action==Action::Taunt&&f.variant==1&&f.frame>=12&&f.frame<=54){
  float jump=std::sin((f.frame-12)*.0748f);
  for(int j=0;j<int(model->nodes.size());++j)if(model->nodes[j].name=="mesh_cap"||model->nodes[j].name=="mesh_brim"){
    auto pos=local.count(j)?local[j]:node_local(model->nodes[j]);
    local[j]=glm::translate(glm::mat4(1),glm::vec3(0,.54f*jump,0))*pos;}
}
if(f.held_by>=0&&f.held_by<int(s.fighters.size())&&s.profiles[s.fighters[f.held_by].profile].id=="f24"&&s.fighters[f.held_by].action==Action::Special){
  auto pivot=glm::translate(transform,glm::vec3(0,.84f,0));float phase=std::clamp((s.fighters[f.held_by].frame-10)/29.f,0.f,1.f);
  model_draw(*model,glm::translate(glm::rotate(pivot,phase*6.283f,{0,0,1}),glm::vec3(0,-.84f,0)),&local);
}else if(profile.id!="f26"||winner||f.action!=Action::Signature)
  draw_fighter_smear(s,f,*model,transform,local,!winner && pose_frame<0);
if(!winner&&(profile.pulse||profile.suit==Profile::Suit::Eclipse)){
  if(f.shield||f.parry_pose>0){
    const float width=f.parry_pose>0?1.12f:1.f;
    if(profile.id=="f12")suit_effect(profile,f.parry_pose>0?"parry":"guard",glm::translate(transform,{.06f,.48f,0}),width*.68f);
    else suit_effect(profile,f.parry_pose>0?"parry":"guard",glm::translate(transform,{.12f,.91f,0}),width);
  }else if(name=="dodge"&&!s.reduce_motion)
    suit_effect(profile,"wake",glm::translate(transform,{0,.86f,0}),.53f);
}
if(profile.id=="f04e"&&!winner){
  glm::vec2 wrist(.59f,1.09f);
  std::vector<glm::mat4> joints(model->nodes.size());
  for(int i=0;i<int(model->nodes.size());i++){
    const auto& n=model->nodes[i];auto m=local.find(i);
    joints[i]=(n.parent<0?transform:joints[n.parent])*(m==local.end()?node_local(n):m->second);
    if(n.name=="near_hand"||n.name=="far_hand"){
      glm::vec2 delta=glm::vec2(joints[i][3])-f.p;delta.x*=f.facing;
      if(n.name=="near_hand"||delta.x>wrist.x)wrist=delta;
    }
  }
  wrist.x+=.1f;
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  if(f.action==Action::Grab||f.action==Action::Air&&v==5){
    int delay=f.action==Action::Grab?f.move.start:8;
    float len=f.caught>=0?.92f:std::clamp(std::min(t-delay+4,delay+16-t)*.31f,.38f,3.17f);
    float slope=std::atan2(1.1f-wrist.y,std::max(.2f,len-wrist.x));
    for(float x=wrist.x;x<len;x+=.23f)show("cord",x,glm::mix(wrist.y,1.1f,(x-wrist.x)/(len-wrist.x))+.025f*std::sin(7*x+t*.4f),slope,1.13f);
    show("orb",len,1.1f,t*.18f,.62f);
  }
  if(f.action==Action::Signature||f.action==Action::Grab||f.action==Action::Throw||f.action==Action::Jab&&v||f.action==Action::Special&&v<2||f.action==Action::Heavy&&v==0||f.action==Action::Air&&(v==5||v==1))
    show("cuff",wrist.x,wrist.y,f.action==Action::Heavy?.38f*f.f04e.angle:0,1.43f);
  if(f.action==Action::Heavy&&!v&&t>=10&&t<=13)show("orb",1.11f,1.09f+.4f*f.f04e.angle,0,1.32f);
  if(f.action==Action::Tilt&&!v&&f.f04e.angle&&t>=8&&t<=10)show("comet",.99f,.79f+.33f*f.f04e.angle,.34f*f.f04e.angle,1.47f);
  if(f.action==Action::Signature&&t>=8&&t<20)show("orb",wrist.x+.32f,wrist.y,t*.24f,.28f+t*.094f);
  if(f.action==Action::Signature&&t>=20&&t<=80){
    for(int j=0;j<13;j++)show("ray",1.4f+j*1.91f,1.1f+f.f04e.aim*(1.4f+j*1.91f)/8,std::atan(f.f04e.aim/8),2.41f);
    show("orb",wrist.x+.27f,wrist.y,.25f*t,2.55f);
  }
  if(f.action==Action::Special){
    if(!v&&t<16)show("orb",wrist.x+.31f,wrist.y,t*.2f,.47f+f.f04e.energy*.009f);
    if(v==2&&t>=4&&t<=28)for(int j=0;j<6;j++)show("comet",.93f*std::cos(t*.52f+j),.9f+.9f*std::sin(t*.52f+j),t*.52f+j+1.57f,1.25f);
    if(v==3&&t>7&&t<38)show("shell",0,.55f,t*.39f,1.9f);
  }
  if(f.action==Action::Taunt)for(int j=0;j<5;j++)show("orb",.69f*std::sin(t*.15f+j),.12f+((t+j*14)%39)*.044f,0,.23f);
  if(f.action==Action::Heavy&&v==1&&t>=11&&t<=28)show("orb",.91f*std::cos(.17f*(t-11)),1.73f+.51f*std::sin(.17f*(t-11)),t*.2f,1.74f);
  if(f.action==Action::Air&&v==1&&t>=6&&t<32)show("orb",1.1f,1.17f+.03f*(t-15),0,1.36f);
  if(f.action==Action::Tilt&&v==2&&t>=6&&t<12)show("orb",.97f,.36f,0,1.61f);
}
if(profile.id=="f09"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  if(f.action==Action::Grab||f.action==Action::Throw||f.action==Action::Signature){
    bool final=f.action==Action::Signature;int d=final&&t>=26&&t<43?-1:1;
    show("pack",-.24f,.95f,.09f,1);
    for(int j=0;j<3;j++)show("hose",-.23f+.26f*j,.81f+.08f*(j-1)*(j-1),j*.3f-.25f,.92f);
    glm::vec2 grip(.46f,1);float best=-9;
    std::vector<glm::mat4> pose(model->nodes.size());
    for(int j=0;j<int(pose.size());j++){
      auto& node=model->nodes[j];auto it=local.find(j);
      pose[j]=(node.parent<0?transform:pose[node.parent])*(it==local.end()?node_local(node):it->second);
      if(node.name=="near_hand"||node.name=="far_hand"){
        glm::vec2 g=glm::vec2(pose[j][3])-f.p;g.x*=f.facing;
        if(g.x*d>best){grip=g;best=g.x*d;}
      }
    }
    show("handle",grip.x,grip.y,0,1);
    show("hose",.31f,.85f,std::atan2(grip.y-.85f,grip.x-.31f),glm::length(grip-glm::vec2(.31f,.85f))/.33f);
    show("bell",grip.x,grip.y,d==1?0:3.14f,1.05f);
    if(f.action==Action::Grab&&!f.f09.airGrab&&f.caught<0){
      float end=std::clamp(1.32f+.29f*(t-f.move.start),.81f,2.72f);
      if(t>f.move.start+f.move.active)end=std::max(.81f,end-.15f*(t-f.move.start-f.move.active));
      for(float x=grip.x+.32f;x<end-.13f;x+=.29f)show("hose",x,grip.y,0,.91f);
      show("cup",end,grip.y,0,1.08f);
    }
    if(final&&t<71)for(int j=0;j<9;j++)show("gust",d*(.91f+((j*11+90-t)%31)*.105f),1+.7f*std::sin(t*.37f+j*1.26f),.21f*std::sin(t*.19f+j),.81f);
    if(f.pummel)show("coin",.74f,1.35f,t*.5f,1.22f);
  }
  if(f.action==Action::Special){
    if(v==1&&t>=22&&t<57)show("fire",-.48f,.89f,0,f.f09.rare?2.65f:.81f+f.charge*.009f);
    if(v==2&&t>=6&&t<25)show(f.f09.impactHit?"fire":"coin",.49f,1.76f,1.51f,1.29f);
    if(v==3&&t<=42)for(int j=0;j<6;j++)show("gust",1.05f*std::cos(t*.42f+j),.31f+j*.24f,.1f*j- .28f,1.54f);
  }
}
if(profile.id=="f12"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  if(f.action==Action::Heavy&&!v&&t>=15&&t<=24)for(int j=0;j<3;j++)show("streak",-.49f,.27f+.14f*j,-.13f,.88f);
  if(f.action==Action::Special){
    if(v==2)for(int j=0;j<5;j++){float a=j*1.257f+t*.047f;show("note",1.05f*std::cos(a),.96f+.73f*std::sin(a),-.22f,1.07f);}
    if(v==3&&t<=4)for(int j=0;j<7;j++)show("petal",.48f+.29f*std::sin(-j*.898f),.59f+.29f*std::cos(j*.898f),j*.898f,1.12f);
    if(v==3&&t>4)for(int j=0;j<3;j++)show("wisp",.22f*j-.39f,.94f+((t+j*9)%30)*.021f,-.44f,.59f);
    if(!v&&t>=14)for(int j=0;j<3;j++)show("streak",-.59f,.24f+.23f*j,.04f,.8f+.013f*f.charge);
    if(v==1&&t>=12&&t<=28)show("streak",.91f,.54f,.1f,1.3f);
  }
}
if(profile.id=="f13e"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  auto flower=[&](float x,float y,float size){
    for(int j=0;j<8;j++)show("petal",x,y,j*.7854f+t*.031f,size);
    show("spore",x,y,0,size*1.2f);
  };
  glm::vec2 grip(.48f,1.06f);
  if(f.f13e.root||f.action==Action::Heavy||f.action==Action::Special&&v==2||f.action==Action::Air&&v==1){
    std::vector<glm::mat4> pose(model->nodes.size());
    float best=-10;
    for(int j=0;j<int(pose.size());j++){
      auto& node=model->nodes[j];auto it=local.find(j);
      pose[j]=(node.parent<0?transform:pose[node.parent])*(it==local.end()?node_local(node):it->second);
      if(node.name=="near_hand"||node.name=="far_hand"){
        glm::vec2 g=glm::vec2(pose[j][3])-f.p;g.x*=f.facing;
        float score=f.action==Action::Special?g.y:g.x;
        if(score>best){grip=g;best=score;}
      }
    }
  }
  if(f.f13e.root){show("root",grip.x+.09f,grip.y+.11f,0,1);for(int i=0;i<f.f13e.root;i++)show(f.f13e.root==5?"ribbon":f.f13e.root==6?"spore":"petal",grip.x+.09f,grip.y+.24f,-.65f+i*.45f,f.f13e.root==5?.27f:.72f);}
  if(f.f13e.hover)for(int j=0;j<3;j++)show("petal",.51f*std::cos(j*2.094f+t*.11f),.1f,j*2.09f,.34f);
  if((f.action==Action::Special&&(!v||v==4))||f.action==Action::Grab||f.action==Action::Throw){
    float x=f.action==Action::Special?.54f:-.51f;
    flower(x,.72f,1.02f);show("bud",x,.49f,0,.73f);
    if(f.action==Action::Special&&v==4&&t<=18)show("spore",x+.22f,.81f,t*.14f,1);
  }
  if(f.action==Action::Special&&v==2&&t>=5){
    show("handle",grip.x,grip.y,.06f,1);
    if(f.f13e.open||t<=34)show("canopy",grip.x-.05f,grip.y+.84f,.06f,1);
    else show("ribbon",grip.x-.05f,grip.y+.84f,3.1f,.92f);
  }
  if(f.action==Action::Special&&v==1&&t>10)flower(.52f,.81f,f.f13e.waitHit?2.14f:.84f);
  if(f.action==Action::Heavy&&!v)show(f.f13e.tool>0?"pan":f.f13e.tool<0?"racket":"club",grip.x,grip.y,.68f-2.03f*std::clamp((t-7)/8.f,0.f,1.f),1.09f);
  if(f.action==Action::Heavy&&v==1){flower(.21f,1.91f,1.19f);show("ribbon",.5f,1.17f,.2f,1);}
  if(f.action==Action::Heavy&&v==2)for(int j=0;j<5;j++)show("petal",1.18f*std::cos(j*1.26f+t*.31f),.36f,j,.8f);
  if(f.action==Action::Tilt&&v==1)flower(.41f,1.77f,1.24f);
  if(f.action==Action::Air&&v==1)show("crown",grip.x+.09f,grip.y,-1.15f,1);
  if(f.action==Action::Air&&v==3)for(int j=0;j<4;j++)show("ribbon",.77f-j*.28f,1.61f,-.7f+j*.4f,.83f);
  if(f.action==Action::Signature)for(int j=0;j<8;j++)flower(1.98f*std::cos(t*.11f+j*.7854f),1.28f+1.24f*std::sin(t*.11f+j*.7854f),.84f);
}
if(profile.id=="f17"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame;
  int v=f.variant;
  if(f.action==Action::Signature&&t>=8&&t<=83){
    for(int j=0;j<3;j++){
      float r=j*2.094395f;
      show("seal",1.65f+.573f*std::sin(r),1.3f-.573f*std::cos(r),r,1.92f);
      show("arc",1.65f,1.3f,j*2.094f+t*.12f,t>=74?.95f:.51f);
    }
  }
  if(f.action==Action::Special&&(!v||v==2)&&t>=4&&t<42)
    for(int j=0;j<6;j++)show("arc",0,1,j*1.0472f+t*.21f,v?1.22f:1.46f);
  if(f.f17.light)for(int j=0;j<7;j++)show("seal",v==2?-1.12f:1.12f,.76f,j*.8976f,.61f);
  if((f.action==Action::Heavy||f.action==Action::Air||f.action==Action::Jab||f.action==Action::Tilt||f.action==Action::Dash)&&t>=f.move.start-2&&t<=f.move.start+f.move.active){
    bool air=f.action==Action::Air;float x=air&&v==2?-1.06f:1.02f,y=1;
    if(air?v==3:v==1&&f.action!=Action::Jab)x=0,y=1.91f;
    if(air?v==4:v==2&&f.action!=Action::Jab)y=.22f;if(air&&v==4)x=.11f;if(f.action==Action::Heavy&&v==2&&t>=13)x=-1;
    if(air&&!v)x=std::sin(t*.55f);
    for(int j=0;j<4;j++)show("arc",x,y,t*.21f+j*1.571f,f.action==Action::Heavy?.79f:.47f);
  }
}
if(profile.id=="f19"&&!winner){
  int v=f.variant,t=f.frame;
  auto fx=[&](const char* name,float x,float y,float r,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,.12f));
    suit_effect(profile,name,glm::rotate(at,r,{0,0,1}),size);
  };
  if(f.f19.floorSpark)for(int j:{-1,1})fx("flash",j*.64f,.13f,.13f*j,.58f);
  if(f.action==Action::Special){
    if(v==1&&t>=9&&t<53)fx("spark",t<17?.52f:-.57f,.55f,t*.23f,.28f+.006f*f.charge);
    if(v==2&&t>=8&&t<=34)for(int j=1;j<4;j++)fx("arc",-j*f.f19.vector.x*.41f*f.facing,.61f-j*f.f19.vector.y*.41f,std::atan2(f.f19.vector.y,f.f19.vector.x*f.facing),1.24f-j*.21f);
    if(v==3&&t>=2&&f.f19.bolt.y>-50&&(!f.f19.struck||t<f.move.start+10)){
      float x=(f.f19.bolt.x-f.p.x)*f.facing,y=f.f19.bolt.y-f.p.y;
      fx("cloud",x,f.f19.origin.y+5.81f-f.p.y,0,1.52f);
      if(t>=9)fx("bolt",x,y,0,std::max(.31f,(f.f19.origin.y+5.9f-f.f19.bolt.y)*.96f));
      if(f.f19.struck)for(int j:{-1,1})fx("spark",j*.72f,.54f,t*.31f,.87f);
    }
  }
  if(f.action==Action::Signature){
    for(int j=0;j<3;j++)fx("arc",.81f*std::cos(t*.27f+2.09f*j),.56f+.7f*std::sin(t*.27f+2.09f*j),t*.27f+2.09f*j,1.22f);
    if(t>=24)fx("flash",-.84f,.52f,-.38f,1.08f);
  }
  if((f.action==Action::Tilt&&!v||f.action==Action::Heavy&&v!=1||f.action==Action::Air&&(v==1||v==2||v==4))&&t>=f.move.start&&t<f.move.start+f.move.active){
    fx("spark",f.action==Action::Air&&v==2?-.74f:v==4?.02f:.75f,v==4?.02f:.46f,t*.5f,.7f);
    if(f.action==Action::Heavy&&v==2)fx("spark",-.77f,.34f,t*.46f,.65f);
  }
  if(f.pummel||f.action==Action::Throw&&!v&&t>9&&t<27)fx("spark",.58f,.62f,t*.34f,.57f);
}
if(profile.id=="f21"&&!winner){
  std::vector<glm::mat4> world(model->nodes.size());auto hand=transform;
  for(int j=0;j<int(world.size());j++){
    auto& n=model->nodes[j];auto it=local.find(j);
    world[j]=(n.parent<0?transform:world[n.parent])*(it==local.end()?node_local(n):it->second);
    if(n.name=="near_hand")hand[3]=world[j][3];
  }
  int t=f.frame,v=f.variant;float angle=.63f;bool spark=false;
  auto fx=[&](const char* name,float x,float y,float tilt,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,.29f));
    suit_effect(profile,name,glm::rotate(at,tilt,{0,0,1}),size);
  };
  if(f.action==Action::Special){
    if(!v){
      angle=t<16?2.27f:f.f21.sweep*.28f;spark=t>=17&&t<=23;
    }
    if(v==1){
      int phase=t-f.move.start;
      angle=f.f21.branch==1?1.38f:f.f21.branch==2?-.79f+.38f*std::sin(t*1.96f):.22f-.27f*std::clamp(phase,-4,4);
      spark=phase>=-2&&phase<=f.move.active+2;
    }
    if(v==2){angle=t<5?.04f:t<17?1.44f:2.62f;spark=t>=5&&t<=13;}
    if(v==3){angle=f.f21.counter?std::max(-.42f,1.8f-t*.48f):1.46f;spark=f.f21.counter&&t<=8;}
  }
  if(f.action==Action::Jab)angle=.19f+.86f*std::sin((t-6)*.32f);
  if(f.action==Action::Dash)angle=std::clamp(.25f*(t-13),-.84f,1.4f);
  if(f.action==Action::Tilt)angle=v==2?-.24f:v==1?1.54f:0;
  if(f.action==Action::Heavy){
    angle=!v?std::clamp(.15f-(t-10)*.63f,-.41f,1.77f):v==1?1.54f:t<15?-.23f:3.38f;
    spark=t>=f.move.start&&t<=f.move.start+3;
  }
  if(f.action==Action::Air)angle=!v?1.71f-(t-6)*.49f:v==1?std::clamp(1.2f-(t-6)*.41f,-.59f,1.45f):v==2?.13f:v==3?1.46f:-1.52f;
  if(f.action==Action::Taunt)angle=v==0?2.95f:v==1?1.35f:t*.39f;
  if(f.action==Action::Signature){
    angle=f.f21.lockMask?-.54f:.08f;spark=t>=12;
    if(t>=12&&f.f21.lockMask>=0)for(int j=0;j<3;j++)fx("high",-.48f-.37f*j,.74f+.19f*j,1.51f,1.41f);
  }
  if(f.action==Action::Taunt&&!v&&t>=12&&t<58){angle=2.98f;hand=glm::translate(transform,glm::vec3(.06f,.88f,-.05f));}
  if(f.action!=Action::Grab&&f.action!=Action::Throw&&!f.hang){
    if(f.action==Action::Taunt&&!v&&t>20&&t<52)hand=glm::scale(hand,glm::vec3(.22f,.81f,1));
    hand=glm::rotate(hand,angle,{0,0,1});suit_effect(profile,"crest",hand,1.12f);
    if(f.f21.bright){auto end=glm::translate(hand,glm::vec3(1.29f,0,0));for(int k=0;k<3;k++)suit_effect(profile,"high",glm::rotate(end,k*1.047f,{0,0,1}),.76f);}
    if(spark)suit_effect(profile,f.action==Action::Special&&v==1&&f.f21.branch?(f.f21.branch==2?"low":"high"):"trail",glm::translate(hand,glm::vec3(1.14f,0,0)),1.4f);
  }
}
if(profile.id=="f24"&&!winner){
  int t=f.frame,v=f.variant;
  auto fx=[&](const char* name,float x,float y,float tilt,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,.12f));
    suit_effect(profile,name,glm::rotate(at,tilt,{0,0,1}),size);
  };
  if(f.action==Action::Special){
    if(!v&&t<f.move.start)fx("orb",.81f,1.02f,t*.34f,.39f+f.f24.energy*.0061f);
    if(v==1&&t>=8&&t<=38)fx("arc",.88f,1.14f,t*.22f,1.82f);
    if(v==2&&t<24)fx("ripple",0,1.f,t*.5f,1.85f);
    if(v==3&&t>=10&&t<=23){fx("star",.38f,1.69f,.55f,.69f);if(t>=16)fx("streak",1.34f,1.55f,1.52f,1.92f);}
  }
  if((f.action==Action::Tilt||f.action==Action::Air&&(v==2||v==3))&&t>=f.move.start-1&&t<f.move.start+f.move.active){
    bool high=f.action==Action::Tilt?v==1:v==3;
    if(high)fx("arc",.02f,2.01f,1.57f,1.42f);
    else fx("arc",f.action==Action::Air?-1.51f:1.49f,f.action==Action::Tilt&&v==2?.32f:.87f,-1.41f,1.48f);
  }
  if(f.action==Action::Jab&&t>=4&&t<=10)fx("orb",1.08f,1.12f,t*.35f,v==2?.8f:.41f);
  if(f.action==Action::Dash&&t>=9&&t<=20)fx("wave",1.18f,1.11f,t*.4f,.84f);
  if(f.action==Action::Air&&!v&&t>=6&&t<=28)for(int j=0;j<5;j++)fx("star",.97f*std::cos(j*1.26f+t*.2f),1+.87f*std::sin(j*1.26f+t*.2f),t*.4f,.51f);
  if(f.action==Action::Heavy&&t>=f.move.start-2&&t<f.move.start+f.move.active+5)fx("wave",v==1?0:1.24f,v==1?2.12f:v==2?.21f:1.02f,t*.5f,1.28f);
  if(f.action==Action::Signature||f.action==Action::Taunt){
    if(f.action==Action::Signature||!v)for(int j:{-1,1})fx("arc",j*.82f,1.17f,j*(.37f+.29f*std::sin(t*.21f)),2.24f);
  }
}
if(profile.id=="f25"&&!winner){
  std::vector<glm::mat4> world(model->nodes.size());auto hand=transform;
  for(int j=0;j<int(world.size());j++){
    auto& n=model->nodes[j];auto it=local.find(j);
    world[j]=(n.parent<0?transform:world[n.parent])*(it==local.end()?node_local(n):it->second);
    if(n.name=="near_hand")hand[3]=world[j][3];
  }
  int t=f.frame,v=f.variant;float angle=.63f;bool spark=false;
  auto fx=[&](const char* name,float x,float y,float tilt,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,-.58f));
    suit_effect(profile,name,glm::rotate(at,tilt,{0,0,1}),size);
  };
  if(f.action==Action::Special){
    if(!v){
      angle=t<18?1.99f:-1.02f;
      if(t>=21&&t<=34)for(int j=0;j<3;j++)fx("flame",.73f+j*.52f,0,.05f*(j-1),(.97f+f.charge*.0054f)*std::min(1.f,(35-t)/7.f));
      if(t<21&&f.charge)fx("flame",.73f,.94f,.12f,.24f+f.charge*.0023f);
    }
    if(v==1){
      int phase=t-f.move.start;
      angle=f.f25.branch==1?1.38f:f.f25.branch==2?-.79f+.38f*std::sin(t*1.96f):.22f-.27f*std::clamp(phase,-4,4);
      spark=phase>=-2&&phase<=f.move.active+2;
    }
    if(v==2){angle=t<9?.04f:t<22?.81f+.82f*std::sin(t*.37f):2.62f;spark=t>=8&&t<=23;if(spark)fx("flame",.35f,-.61f,.2f,1.38f);}
    if(v==3){angle=f.f25.counter?std::max(-.42f,1.8f-t*.48f):1.46f;spark=f.f25.counter&&t<=8;}
  }
  if(f.action==Action::Jab)angle=.19f+.86f*std::sin((t-6)*.32f);
  if(f.action==Action::Dash)angle=std::clamp(.25f*(t-13),-.84f,1.4f);
  if(f.action==Action::Tilt)angle=v==2?-.24f:v==1?1.54f:0;
  if(f.action==Action::Heavy){
    angle=!v?std::clamp(.15f-(t-13)*.63f,-.41f,1.77f):v==1?1.54f:t<15?-.23f:3.38f;
    if(v==1&&t>=12&&t<26)fx("flame",.68f,.68f,0,1.33f);
  }
  if(f.action==Action::Air)angle=!v?1.71f-(t-6)*.49f:v==1?std::clamp(1.2f-(t-10)*.41f,-.59f,1.45f):v==2?.13f:v==3?1.46f:-1.52f;
  if(f.action==Action::Taunt)angle=v==0?2.95f:v==1?1.35f:t*.39f;
  if(f.action==Action::Signature){
    angle=t<51?.45f*t:t<62?1.46f:-.63f;spark=t<17||f.f25.lockMask;
    if(f.f25.lockMask&&t>=12&&t<74)for(int j=0;j<3;j++)fx("flame",-.45f+1.14f*j,0,.26f*(1-j),t<63?.82f+.29f*std::sin(t*.5f+j):1.71f);
  }
  if(f.action!=Action::Grab&&f.action!=Action::Throw&&!f.hang){
    hand=glm::rotate(hand,angle,{0,0,1});suit_effect(profile,"crest",hand,1.12f);
    if(spark)suit_effect(profile,f.action==Action::Special&&v==1&&f.f25.branch?(f.f25.branch==2?"low":"high"):"trail",glm::translate(hand,glm::vec3(1.14f,0,0)),1.4f);
  }
}
if(profile.id=="f26"&&!winner){
  int t=f.frame,v=f.variant;float pi=glm::pi<float>();
  auto fx=[&](const char* key,float x,float y,float rot,float size,float z=.34f){
    suit_effect(profile,key,glm::rotate(glm::translate(transform,{x,y,z}),rot,{0,0,1}),size);
  };
  if(f.action==Action::Signature){
    float size=std::min(1.f,t/10.f);
    fx("octo",0,1.26f,0,1.94f*size);
    for(int j=0;j<8;j++){
      int k=j%4;float sign=j<4?1.f:-1.f;
      float d=f.f26.stretch?1.26f:.82f;float xx=.11f+.14f*k,yy=.94f+.074f*k;
      for(int i=0;i<5;i++){
        float rot=-.91f+.31f*k+.285f*i+.136f*std::sin(.22f*t+k*2+i);
        if(f.f26.stretch)rot*=.63f;
        fx("curl",sign*xx*size,yy,sign>0?rot:pi-rot,d*size,.18f+.025f*k);
        xx+=d*(.48f*std::cos(rot)+.044f*std::sin(rot));
        yy+=d*size*(.48f*std::sin(rot)-.044f*std::cos(rot));
      }
    }
  }
  if(f.action==Action::Special){
    if(!v){fx("pan",.42f,.82f,t<18?-.36f:.16f,1.2f);fx("hat",0,1.63f,.09f,1.08f);}
    if(v==1){
      fx("hammer",.48f,.93f,t<12?.45f:t<16?-.54f:-1.36f,1.39f);
      auto key="digit"+std::to_string(std::clamp(f.f26.digit,1,9));
      auto sign=glm::translate(transform,{-.58f,1.92f,.28f});
      if(f.facing<0)sign=glm::rotate(sign,pi,{0,1,0});
      suit_effect(profile,key.c_str(),sign,1.16f);
    }
    if(v==2){
      if(t<15){
        for(int j:{-1,1})model_draw(*model,glm::scale(glm::translate(transform,{j*.95f,-f.p.y,.12f}),glm::vec3(.54f)),&local);
        fx("spring",0,.16f-f.p.y,0,1.06f);
      }
      if(t>=37)fx("chute",0,2.12f,0,1.36f);
    }
    if(v==3){
      fx("bucket",.69f,.89f,f.f26.spill?-1.21f:0,1.39f);
      for(int j=0;j<f.f26.oil;j++)fx("mark",.68f,.75f+.129f*j,0,.83f,.77f);
      if(f.f26.spill&&t<16)for(int j=0;j<5;j++)fx("curl",.93f+j*.17f,.54f+j*.2f,.21f*j-.41f,1.54f);
    }
  }
  if(f.action==Action::Jab){fx("pump",.49f,.91f,0,.96f);for(int j=0;j<3;j++)fx("food",.88f+.19f*j,.87f+.14f*std::sin(j+t),0,.41f);}
  if(f.action==Action::Dash)fx("hat",.44f,1.14f,-.91f,1.26f);
  if(f.action==Action::Tilt){
    if(!v)fx("chair",.82f,.88f,-1.22f,1.39f);
    if(v==1)for(int j:{-1,1})fx("flag",j*.51f,1.26f,j==1?-.41f:.41f,1.42f);
    if(v==2)fx("cover",.91f,.28f,-.06f,1.26f);
  }
  if(f.action==Action::Heavy){
    if(!v)fx("torch",.51f,.97f,t<15?.31f:-1.38f,1.42f);
    if(v==1)fx("octo",0,1.51f,0,1.17f);
    if(v==2)for(int j:{-1,1})fx("hammer",j*.42f,.79f,j*-2.04f,1.55f);
  }
  if(f.action==Action::Air){
    if(!v)for(int j=0;j<3;j++){float theta=t*.16f+j*2.094f;fx("fish",.91f*std::cos(theta),.89f+.9f*std::sin(theta),theta+1.57f,1.21f);}
    if(v==1&&t<14)fx("drop",.92f,.91f,.13f,1.02f);
    if(v==2)fx("turtle",-.84f,.94f,.09f*std::sin(t*.54f),1.3f);
    if(v==3)fx("pump",.21f,1.18f,1.44f,1.21f);
    if(v==4)fx("key",.22f,.51f,3.14f,1.38f);
  }
  if(f.action==Action::Taunt&&v<2)fx("bell",.63f,v?1.84f:.62f,.32f*std::sin(.34f*t),1.54f);
  if(f.pummel)fx("bell",.46f,1.22f,.31f,.9f);
}
if(profile.id=="f28"&&!winner){
  auto left=transform,right=transform;
  std::vector<glm::mat4> world(model->nodes.size());
  for(int j=0;j<int(world.size());j++){
    auto& n=model->nodes[j];auto it=local.find(j);
    world[j]=(n.parent<0?transform:world[n.parent])*(it==local.end()?node_local(n):it->second);
    if(n.name=="near_hand")left[3]=world[j][3];
    if(n.name=="far_hand")right[3]=world[j][3];
  }
  auto fx=[&](const char* key,float x,float y,float tilt,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,.32f));
    suit_effect(profile,key,glm::rotate(at,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  if(f.action==Action::Signature){
    if(t>=5&&t<=38){
      for(int j=0;j<4;j++){
        float theta=j*1.570796f+t*.023f,r=1.12f-std::max(0,t-16)*.026f;
        fx("spark",(f.f28.mark.x-f.p.x)*f.facing+std::cos(theta)*r,f.f28.mark.y-f.p.y+.9f+std::sin(theta)*r,theta+3.14159f,1.1f);
      }
    }
    if(t>=8&&t<=45){
      fx("car",.1f,-.04f,t>16?-.19f:0.f,1.32f);
      for(int j:{-1,1}){
        fx("wing",j*.78f,.52f,j*-.79f,2.34f);
        fx("spark",-.95f,.25f+j*.26f,-.22f,2.6f);
      }
    }
  }else if(f.action==Action::Special){
    if(!v){
      float ang=f.f28.rushY==2?1.57f:0;
      for(int k:{-1,1})fx("moon",ang?0.f:.65f,ang?1.8f:1.03f,ang+k*1.57f,.89f);
      if(t<16)fx("spark",ang?0:.6f,ang?1.82f:1.05f,ang,.8f+f.charge*.018f);
    }
    if(v==1)suit_effect(profile,"bolt",glm::rotate(left,f.f28.swing&&t>=f.f28.swing?.9f:-.2f,{0,0,1}),1.75f);
    if(v==2)for(int k:{-1,1})fx("wing",-.1f+k*.43f,1.27f,k*-.9f,2.2f);
    if(v==3&&!f.f28.mirror&&t>=4&&t<f.move.total-12)for(int k:{-1,1})fx("shield",k*.95f,.94f,k==1?0:3.14159f,1.38f*std::clamp(1.f-(t-7)*.005f,.5f,1.f));
  }else if(!f.hang&&!f.shield&&!f.stun&&f.action!=Action::Grab&&f.action!=Action::Throw){
    float angle=-.93f;
    if(f.action==Action::Jab)angle=f.f28.rapid?t*.89f:v==2?1.f:.18f;
    if(f.action==Action::Dash)angle=.08f;
    if(f.action==Action::Air)angle=v==2?3.1f:v==4?-1.55f:v==3?1.57f+t*.35f:t*.45f;
    if(f.action==Action::Heavy||f.action==Action::Tilt)angle=v==1?1.5f:v==2&&t>=18?-2.8f:v==2?-.63f:.13f;
    if(f.action==Action::Heavy&&!v)angle=t>=18?.47f:-.56f;
    if(f.action==Action::Taunt){
      angle=v==0?t*.54f:v==1?-.39f:.86f;
      if(v==2)for(int j:{-1,1})fx("wing",j*.65f,1.19f,-j*std::sin(t*.045f),2.6f);
    }
    suit_effect(profile,"moon",glm::rotate(left,angle,{0,0,1}),1.08f);
    suit_effect(profile,"moon",glm::rotate(right,angle+(f.action==Action::Air||!v&&f.action==Action::Taunt?3.14f:.67f),{0,0,1}),.99f);
  }
}
if(profile.id=="f28e"&&!winner){
  auto left=transform,right=transform;
  std::vector<glm::mat4> world(model->nodes.size());
  for(int j=0;j<int(world.size());j++){
    auto& n=model->nodes[j];auto it=local.find(j);
    world[j]=(n.parent<0?transform:world[n.parent])*(it==local.end()?node_local(n):it->second);
    if(n.name=="near_hand")left[3]=world[j][3];
    if(n.name=="far_hand")right[3]=world[j][3];
  }
  auto fx=[&](const char* key,float x,float y,float tilt,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,.32f));
    suit_effect(profile,key,glm::rotate(at,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  if(f.action==Action::Signature){
    fx("wand",.58f,1.01f,0,1.48f);
    if(t>=5&&t<24){
      fx("spark",1.39f,1.01f,.1f,1.f);
      for(auto& b:s.fighters)if(f.team!=b.team&&(b.p.x-f.p.x)*f.facing>0&&std::abs(b.p.y-f.p.y)<.92f){
        for(int j=0;j<4;j++){
          float theta=j*1.570796f+t*.045f,r=.78f-t*.018f;
          fx("spark",(b.p.x-f.p.x)*f.facing+std::cos(theta)*r,b.p.y-f.p.y+.94f+std::sin(theta)*r,theta+3.14159f,.72f);
        }
      }
    }
    if(t>=24&&t<41)for(int j=0;j<18;j++)fx("ray",1.23f+j*1.3f,1.01f,0,1.38f);
  }else if(f.action==Action::Special){
    if(!v){
      float ang=f.f28e.rushY==2?1.57f:0;
      for(int k:{-1,1})fx("moon",ang?0.f:.65f,ang?1.8f:1.03f,ang+k*1.57f,.89f);
      if(t<16)fx("spark",ang?0:.6f,ang?1.82f:1.05f,ang,.8f+f.charge*.018f);
    }
    if(v==1)suit_effect(profile,"bolt",glm::rotate(left,f.f28e.swing&&t>=f.f28e.swing?.9f:-.2f,{0,0,1}),1.75f);
    if(v==2)for(int k:{-1,1})fx("wing",-.1f+k*.43f,1.27f,k*-.9f,2.2f);
    if(v==3&&!f.f28e.mirror&&t>=4&&t<f.move.total-12)for(int k:{-1,1})fx("shield",k*.95f,.94f,k==1?0:3.14159f,1.38f*std::clamp(1.f-(t-7)*.005f,.5f,1.f));
  }else if(!f.hang&&!f.shield&&!f.stun&&f.action!=Action::Grab&&f.action!=Action::Throw){
    float angle=-.93f;
    if(f.action==Action::Jab)angle=f.f28e.rapid?t*.89f:v==2?1.f:.18f;
    if(f.action==Action::Dash)angle=.08f;
    if(f.action==Action::Air)angle=v==2?3.1f:v==4?-1.55f:v==3?1.57f+t*.35f:t*.45f;
    if(f.action==Action::Heavy||f.action==Action::Tilt)angle=v==1?1.5f:v==2&&t>=18?-2.8f:v==2?-.63f:.13f;
    if(f.action==Action::Heavy&&!v)angle=t>=18?.47f:-.56f;
    if(f.action==Action::Taunt)angle=v==0?t*.38f:v==1?1.74f:0;
    suit_effect(profile,"moon",glm::rotate(left,angle,{0,0,1}),1.08f);
    suit_effect(profile,"moon",glm::rotate(right,angle+(f.action==Action::Air||!v&&f.action==Action::Taunt?3.14f:.67f),{0,0,1}),.99f);
  }
}
if(profile.id=="f30"&&!winner){
  int t=f.frame,v=f.variant;
  auto show=[&](const char* name,float x,float y,float angle,float scale,float z){
    auto at=glm::translate(transform,glm::vec3(x,y,z));
    suit_effect(profile,name,glm::rotate(at,angle,{0,0,1}),scale);
  };
  if(f.f30.bikeLife){
    auto at=glm::translate(glm::mat4(1),glm::vec3(f.f30.bikeAt.x,f.f30.bikeAt.y,f.f30.carrier>=0?-.16f:.30f));
    if(std::abs(f.f30.rollBike)>6)at=glm::rotate(at,-.31f,{0,0,1});suit_effect(profile,"bike",at,1.09f);
  }
  if(f.action==Action::Special&&v==1&&f.f30.ride>=0){
    float angle=f.f30.wheel?.53f*std::min({1.f,f.f30.wheel*.1f,std::max(0.f,(54-f.f30.wheel)*.12f)}):0;
    show("bike",.24f,.72f*std::sin(angle),angle+f.f30.tiltBike,1.1f,-.055f);
  }
  if(f.action==Action::Special&&v==3&&t>=f.move.start&&t<f.move.start+17)
    show("waft",-.39f,-.15f+.08f*f.f30.stage,.41f*(t-f.move.start),(.4f+.71f*f.f30.stage)*(1-(t-f.move.start)*.035f),-.21f);
  if(f.action==Action::Signature&&t<=103){
    for(int j=0;j<7;j++){float a=t*.23f+j*.898f;show("glow",std::cos(a)*.83f,.98f+.97f*std::sin(a),a,1.08f,.03f);}
    if(t>=88)show("waft",.73f,.56f,.7f,2.86f,-.26f);
  }
  if(f.f30.gas>=6600&&s.ticks%24<14)for(int j:{-1,1})show("glow",j*.61f,1.04f,j*.16f,1.82f,.24f);
}
if(profile.id=="f32"&&!winner){
  std::vector<glm::mat4> world(model->nodes.size());auto hand=transform;
  for(int j=0;j<int(world.size());j++){
    auto& n=model->nodes[j];auto it=local.find(j);
    world[j]=(n.parent<0?transform:world[n.parent])*(it==local.end()?node_local(n):it->second);
    if(n.name=="near_hand")hand[3]=world[j][3];
  }
  int t=f.frame,v=f.variant;float angle=.63f;bool spark=false;
  auto fx=[&](const char* name,float x,float y,float tilt,float size){
    auto at=glm::translate(transform,glm::vec3(x,y,std::string(name)=="flame"?-.71f:.29f));
    suit_effect(profile,name,glm::rotate(at,tilt,{0,0,1}),size);
  };
  if(f.action==Action::Special){
    if(!v){
      angle=t<25?1.83f:-1.15f;
      if(t>=30&&t<=48){
        float c=f.charge/209.f;
        for(int j=0;j<=int(c*2.01f);j++)fx("flame",.91f+j*1.65f,0,.03f*std::sin(t+j),(1.67f+c*1.14f-j*.23f)*std::min(1.f,(49-t)/9.f));
      }
      if(t<30&&f.charge)fx("flame",.63f,.34f,.06f,.45f+f.charge*.003f);
    }
    if(v==1){angle=f.f32.slash?std::max(-.3f,1.48f-.46f*(t-f.f32.slash)):2.79f;spark=t>=16&&(!f.f32.slash||t<f.f32.slash+6);}
    if(v==2){
      angle=t<15?1.1f:t<44?t*.54f:t<61?1.57f-.37f*(t-44):-1.2f;
      if(t>=15&&t<44){hand=glm::translate(transform,glm::vec3(.63f,1.94f+1.38f*std::sin((t-15)*.108f),.18f));hand=glm::translate(glm::rotate(hand,angle,{0,0,1}),glm::vec3(-.55f,0,0));angle=0;}
      if(f.f32.plunge&&t-f.f32.plunge<10)fx("flame",.63f,0,0,1.2f);spark=t>=15&&t<=63;
    }
    if(v==3){angle=f.f32.counter?std::max(-.42f,1.8f-t*.48f):1.46f;spark=f.f32.counter&&t<=8;}
  }
  if(f.action==Action::Jab)angle=v==2?std::max(-.21f,1.9f-.3f*t):2.73f;
  if(f.action==Action::Dash)angle=std::clamp(.25f*(t-15),-.84f,1.4f);
  if(f.action==Action::Tilt)angle=v==2?-.24f:v==1?1.54f:0;
  if(f.action==Action::Heavy)angle=!v?std::clamp(1.67f-(t-31)*.63f,-.41f,1.77f):v==1?std::clamp(1.52f+(t-25)*.29f,-.3f,3.48f):t<24?-.23f:3.38f;
  if(f.action==Action::Air)angle=!v?1.71f-(t-10)*.49f:v==1?std::clamp(1.2f-(t-10)*.41f,-.59f,1.45f):v==2?3.11f:v==3?1.46f:-1.52f;
  if(f.action==Action::Taunt)angle=v==0?2.95f:v==1?1.35f:-1.56f;
  if(f.action==Action::Signature){
    angle=t<21?.61f:t<91?.63f*t:t<98?1.46f:-1.38f;spark=t<17||f.f32.lockMask;
    if(f.f32.lockMask&&t>=17&&t<26)hand=glm::translate(transform,glm::vec3(.58f,2.39f,.23f));
    if(f.f32.lockMask&&t>=108&&t<121)fx("flame",.69f,0,0,2.4f);
  }
  hand=glm::rotate(hand,angle,{0,0,1});
  suit_effect(profile,"crest",hand,1.13f);
  if(spark)suit_effect(profile,"trail",glm::translate(hand,glm::vec3(1.24f,0,0)),1.4f);
}
if(profile.id=="f34"&&!winner){
  if(f.action==Action::Special&&f.variant==3&&f.frame>=9&&f.frame<=27){
    for(int j=0;j<9;j++){
      float a=j*.698f+f.frame*.24f;
      auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+.85f*std::cos(a),f.p.y+.91f+.89f*std::sin(a),.44f));
      suit_effect(s.profiles[f.profile],"petal",glm::rotate(base,a,{0,0,1}),.73f);
    }
  }
  int t=f.frame,v=f.variant;
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.38f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(s.profiles[f.profile],part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  auto whip=[&](float theta,float extent,float bend){
    float x=.03f,y=.71f;
    for(int j=0;j<7;j++){
      float a=theta+bend*std::sin(t*.31f+j*.71f),dx=std::cos(a)*extent/7,dy=std::sin(a)*extent/7;
      show("tendril",x+.5f*dx,y+.5f*dy,a,extent*.32f);x+=dx;y+=dy;
    }
    show("leaf",x,y,theta,.46f);
  };
  if(f.action==Action::Signature&&t>=15&&t<=75){
    for(int j=0;j<10;j++){
      show("water",1.92f+j,.38f+.12f*std::sin(t*.32f+j),.04f,1.18f);
      show("solar",.42f+j,1.16f,0,1.15f);
    }
    for(int j=0;j<5;j++){int age=t-15-j*10;if(age>=0&&age<21)show("flame",-.7f+.54f*age,1.73f-.033f*age,.1f*age,1.7f);}
  }else if(!f.f34.partner){
    if(f.action==Action::Special&&v==2&&t>=8&&t<=28)whip(f.f34.angle*f.facing>0?.59f:1.02f,2.84f*std::min({1.f,(t-7)*.15f,(29-t)*.1f}),.11f);
    if(f.action==Action::Jab||f.action==Action::Grab||f.action==Action::Throw||f.action==Action::Tilt&&v==2)
      whip(f.action==Action::Throw?(v==2?1.4f:v==1?2.83f:-.37f):v==2?-.36f:-.08f,1.14f+.35f*std::sin(t*.44f),.29f);
    if(f.action==Action::Taunt&&v==2||f.action==Action::Tilt&&v==1)for(int j:{-1,1})whip(1.57f+j*.62f,1.21f,.29f);
    if(f.action==Action::Heavy&&v==2||f.action==Action::Air&&(v==1||v==2))for(int j:{-1,1})if(f.action==Action::Heavy||j==(v==1?1:-1))whip(j>0?-.24f:3.4f,1.85f,.24f);
    if(f.action==Action::Air&&!v||f.action==Action::Tilt&&!v)for(int j=0;j<5;j++){float a=j*1.257f+t*.31f;show("leaf",std::cos(a)*.91f+(f.action==Action::Tilt?.5f:0),.71f+std::sin(a)*.61f,a+.3f,.89f);}
    if((f.action==Action::Heavy&&v==1||f.action==Action::Air&&v>=3)&&std::abs(t-f.move.start)<7)
      for(int j=0;j<7;j++){float a=j*.9f;show("petal",.58f*std::cos(a),(v==4?.04f:1.13f)+.54f*std::sin(a),a,1.21f);}
  }
}
if(profile.id=="f36"&&!winner&&f.action==Action::Signature&&f.frame>=17&&f.frame<105){
  for(auto pos:f.f36.copies){
    auto clone=glm::translate(glm::mat4(1),glm::vec3(pos,-.45f));
    if(pos.x>f.f36.startAt.x)clone=glm::rotate(clone,glm::pi<float>(),{0,1,0});
    model_draw(*model,clone,&local);
    suit_effect(profile,"pack",glm::translate(clone,{-.41f,.86f,.22f}),1.f);
  }
}
if(profile.id=="f36"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.27f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame,v=f.variant;
  if(f.action==Action::Special){
    if(!v){if(f.f36.branch==9)show("flash",.7f,.8f,t*.18f,std::max(.1f,2.6f-(t-16)*.1f));
      else {show("pod",.58f,.79f,.04f,1.18f);if(t<16)show("nut",.88f,.85f,0,.88f+f.charge*.005f);}}
    if(v==1&&f.f36.branch==1)show("flash",1,.55f,t*.24f,.56f);
    if(v==3&&t<20)show("peel",.32f,1.15f,t*.08f,.87f);
  }
  if(f.action==Action::Signature||f.action==Action::Special&&v==2){
    float a=f.action==Action::Signature?.66f*std::sin(t*.215f):-f.f36.drift*f.facing;
    show("pack",-.42f,.86f,a,1.04f);
    if(f.action==Action::Signature&&t>=138)show("flash",0,.5f,t*.6f,2.6f);else if(t>=8||f.charge)show("flash",-.43f,.38f,t*.27f,f.f36.boost==2?2.4f:.69f+f.charge*.009f);
  }
}
if(profile.id=="f37"&&!winner){
  int t=f.frame,v=f.variant;
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.23f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  if(f.action==Action::Taunt&&v==2&&t>=18&&t<58)
    for(int j=0;j<4;j++){float a=std::max(0.f,(t-j*2-29)*.04f);show("bolt",.25f+.64f*std::sin(a),1.35f-.89f*std::min(1.f,a),t*.27f,.67f-j*.13f);}
  if(f.action==Action::Heavy&&!v)show("twig",.39f,.83f,t<9?.84f:t<19?.84f-std::min(2.33f,(t-9)*.49f):-.93f,1.36f);
  if(f.action==Action::Grab||f.action==Action::Air&&v==5||f.action==Action::Taunt&&!v){
    float length=std::clamp(std::min(t/10.f,(f.move.total-t)/16.f),.12f,1.f);
    for(int j=0;j<14;j++)show("rope",.35f+j*.133f*length,.79f+.065f*std::sin(t*.24f+j*.68f),0,.95f);
    show("tip",.36f+1.82f*length,.8f,0,1);
  }
  if(f.action==Action::Special){
    if(!v&&t<40)show("ice",std::min(1.f,t/30.f)*(1.65f+f.facing*f.f37.rushX*.16f),.92f+.89f*std::sin(t*.07854f),t*.09f,.45f+f.charge*.018f);
    if(v==3&&t>=6&&t<21)show("field",.89f,.81f,t*.16f,1.12f);
    if(v==2&&f.f37.mirror>0&&t-f.f37.mirror<30)show("field",0,.78f,t*.31f,1.38f);
  }
  if(f.action==Action::Signature){
    show("bolt",-.73f,1.31f+.19f*std::sin(t*.12f),-t*.13f,1.2f);
    show("flame",.73f,1.31f-.19f*std::sin(t*.12f),t*.13f,1.1f);
    auto& stage=s.arenas[s.arena].ground;
    show("field",((stage.front().left+stage.back().right)*.5f-f.p.x+f.f37.rushX*.1f)*f.facing,.78f-f.p.y+.12f*f.f37.rushY,t*.07f,.49f);
  }
  if((f.action==Action::Heavy&&v||f.action==Action::Air&&v<3||f.action==Action::Tilt&&v!=2||f.action==Action::Dash)&&t>=f.move.start-3&&t<=f.move.start+f.move.active)
    show("field",f.action==Action::Heavy&&v==1?0:f.action==Action::Air&&v==2?-.98f:.92f,f.action==Action::Heavy&&v==1?1.59f:.73f,t*.23f,f.action==Action::Heavy?1.22f:.62f);
}
if(profile.id=="f39"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame;
  glm::vec3 grip(f.p.x+.37f*f.facing,f.p.y+.82f,.33f);
  std::vector<glm::mat4> world(model->nodes.size());
  for(int k=0;k<int(model->nodes.size());k++){
    auto& n=model->nodes[k];auto it=local.find(k);
    world[k]=(n.parent<0?transform:world[n.parent])*(it==local.end()?node_local(n):it->second);
    if(n.name=="near_hand"){grip=glm::vec3(world[k][3]);break;}
  }
  float tilt=.89f;
  if(f.action==Action::Taunt){
    if(!f.variant)tilt=.89f-t*.2617994f;
    if(f.variant==1)tilt=.1f+.4f*std::cos(t*.349066f)-6.283185f*std::min(1.f,t/18.f);
    if(f.variant==2)tilt=1.22f+.32f*std::sin(t*.52f);
  }
  if(f.action==Action::Jab||f.action==Action::Tilt||f.action==Action::Heavy||f.action==Action::Throw||f.action==Action::Air){
    float a=std::clamp((t-f.move.start+9)/10.f,0.f,1.f);
    tilt=f.variant==1&&f.action!=Action::Jab&&f.action!=Action::Air?-.08f:-.35f-a*1.21f;
    if(f.action==Action::Air)tilt=f.variant==4?-2.83f:f.variant==3?-.11f:f.variant==2?1.55f:-1.42f;
    if(f.action==Action::Heavy&&f.variant==2)tilt=t>17?1.94f:-1.94f;
    if(f.action==Action::Jab&&f.variant==2||f.action==Action::Tilt&&!f.variant)tilt=-1.43f;
  }
  if(f.action==Action::Special){
    if(f.variant==3)tilt=t<18?.87f:std::max(-1.65f,.87f-(t-17)*.25f);
    if(f.variant==1){tilt=t<22?.68f:-1.51f;if(t<29)show("bounce",.81f,1.13f,t*.19f,1.02f);}
    if(!f.variant&&t>=14&&!f.f39.spit)for(int j=0;j<3;j++)show("gust",1.1f+((t+6*j)%18)*.058f,1.03f+.18f*(j-1),0,1);
    if(f.variant==3&&f.f39.jet>0)show("spark",-.68f,1.57f,t*.43f,.32f+std::min(1.f,f.f39.jet/136.f));
  }
  if(f.action==Action::Signature){
    tilt=t<15?.3f:t<86?-1.51f:-1.77f;
    if(f.f39.helmet){if(t<=105)show("cage",.91f,1.08f,0,1);
      if(t>=65&&t<=89)tilt+=.524f*(t-65);
      show("visor",.33f,1.28f,-.09f,1.13f);
      if(t>24&&t<=82)for(int j=-1;j<=1;j++)show("bounce",.64f+((t+2*j)%6)*.23f,1.f+j*.35f,t*.29f,.53f);}
  }
  auto handle=glm::translate(glm::mat4(1),grip);
  if(f.facing<0)handle=glm::rotate(handle,glm::pi<float>(),{0,1,0});
  handle=glm::rotate(handle,tilt,{0,0,1});
  if(f.action==Action::Jab&&f.variant==2||f.action==Action::Tilt&&!f.variant)handle=glm::rotate(handle,t*.78f,{0,1,0});
  suit_effect(profile,"mallet",handle,1);
}
if(profile.id=="f41"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame;
  float scale=f.f41.power;
  if(f.action==Action::Special){
    if(!f.variant&&t<17)show("aura",t<=8?-.46f:.61f,.97f,t*.15f,(.64f+f.f41.auraCharge*.012f)*scale);
    if(f.variant==1&&t>=20&&t<=30)show("wave",f.caught>=0?.7f:1.45f,1.f,0,f.caught>=0?1.6f:3.f*(1+1.12f*(scale-1)));
    if(f.variant==2&&t>=22&&t<=47)show("storm",-f.f41.steer.x*f.facing*.86f,.84f-f.f41.steer.y*.86f,-std::atan2(f.f41.steer.x*f.facing,f.f41.steer.y),2.34f);
    if(f.variant==3&&f.f41.counter&&t>=7&&t<=11)show("wave",.86f,.94f,.16f,1.87f);if(f.variant==3&&t<=24)for(int j=-1;j<=1;j+=2)show("storm",j*.43f,1.f,j*.24f,f.f41.counter?1.78f:1.03f);
  }else if(f.action==Action::Signature&&t>=30&&t<=110){
    auto m=glm::translate(glm::mat4(1),glm::vec3(f.p.x,f.p.y+.64f,-.56f));
    m=glm::rotate(m,std::atan2(float(f.f41.aim),57.f),{0,0,1});
    suit_effect(profile,"storm",glm::scale(glm::translate(m,{0,-3.f,0}),{4.f,7.8f,3.f}),1);
  }else{
    if(f.action==Action::Air&&t>=f.move.start&&t<f.move.start+f.move.active){
      float x=f.variant==2?-.99f:f.variant==1?.92f:.22f;
      show("aura",x,f.variant==3?1.84f:f.variant==4?.19f:.92f,t*.3f,.68f*scale);}
    bool strike=f.action==Action::Heavy||f.action==Action::Tilt||f.action==Action::Jab;
    if(strike&&t>=f.move.start-1&&t<f.move.start+f.move.active+1){
      show("aura",f.variant==1&&f.action!=Action::Jab?0:1.f,f.variant==1&&f.action!=Action::Jab?1.81f:.98f,t*.35f,.88f*scale);
    }else if(f.action==Action::Neutral)show("aura",.36f,.89f,s.ticks*.18f,.39f*scale);
  }
}
if(profile.id=="f42"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame;
  if(f.action==Action::Special&&f.variant==3&&t<9)show("gyro",.67f,.86f,0,.86f);
  if(f.action==Action::Special&&f.variant==2&&f.f42.fuel)for(int j=-1;j<=1;j++)show("thrust",j*.21f,-.16f,j*.16f,1.22f);
  if(f.action==Action::Heavy&&!f.variant&&t>=16&&t<19)show("ray",1.25f,1.14f,0,3.1f);
  if(f.action==Action::Air&&f.variant!=1&&t>=f.move.start&&t<f.move.start+f.move.active)show("thrust",f.variant==2?-.83f:0,f.variant==3?1.67f:.14f,f.variant==2?-1.57f:f.variant==3?3.14f:0,1.45f);
  if(f.f42.beam>=60&&(f.f42.beam==1200||s.ticks%16<7))show("ray",.02f,1.56f,0,.19f);
  if(f.f42.fuel<143)for(int j=0;j<5;j++)if(f.f42.fuel>j*29)show("ray",.235f,.73f+.04f*j,0,.135f);
}
if(profile.id=="f44"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.32f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame;
  if(f.action==Action::Special){
    if(!f.variant&&t>=5&&t<46)show("emitter",.76f,1.04f,t>15&&t<22?.17f:0.f,1.12f);
    if(f.variant==1&&t>=15&&t<=23){
      for(int j=-1;j<=1;j++)show("claw",-.65f,.84f+.18f*j,.34f+f.f44.rushY*.19f,2.25f);
    }
    if(f.variant==2&&t>=9&&t<41){
      for(int j=-1;j<=1;j++)show("comet",-.25f+.21f*j,.63f,1.57f+.2f*j,1.92f);
    }
    if(f.variant==3&&t>=4&&t<=f.move.total-8)show("mirror",0,.94f,.025f*t,f.f44.mirror?1.27f:1);
  }
  if(t>=f.move.start&&t<f.move.start+f.move.active+2&&
     (f.action==Action::Jab||(f.action==Action::Tilt&&!f.variant)||(f.action==Action::Air&&(f.variant==1||f.variant>=3))||(f.action==Action::Heavy&&f.variant==2))){
    bool up=f.action==Action::Air&&f.variant==3,low=f.action==Action::Heavy||f.action==Action::Air&&f.variant==4;
    for(int j=-1;j<=1;j++)show("claw",up?.17f:low&&f.variant==4?.19f:low&&t>=21?-.97f:.96f,(up?1.97f:low?.23f:1.09f)+j*.105f,low?-.2f:.7f,1.16f);
  }
}
if(profile.id=="f46"&&!winner){
  auto show=[&](const char* part,float x,float y,float tilt,float size){
    auto base=glm::translate(glm::mat4(1),glm::vec3(f.p.x+x*f.facing,f.p.y+y,.28f));
    if(f.facing<0)base=glm::rotate(base,glm::pi<float>(),{0,1,0});
    suit_effect(profile,part,glm::rotate(base,tilt,{0,0,1}),size);
  };
  int t=f.frame;
  if(f.action==Action::Heavy){
    if(!f.variant&&t<19)show("mote",.73f,.94f,0,.8f+f.charge*.05f);
    if(f.variant==1&&t>=7&&t<=33)for(float x:{-.31f,.29f})show("spark",x,1.67f,x*std::sin(t),1.6f);
    if(f.variant==2&&t>=16&&t<=35)for(float x:{-.92f,.92f})show("spark",x,.72f,-x*.27f,2.2f);
  }
  if(f.action==Action::Air&&f.variant==1&&t>=6&&t<=19)show("trail",.92f,1.24f-.065f*(t-6),1.2f-.15f*(t-6),1.62f);
  if(f.action==Action::Air&&f.variant==2&&t>=3&&t<=13)for(int j=-1;j<=1;j++)show("trail",-.86f,.92f+.2f*j,.5f*std::sin(t),1.f);
  if(f.action==Action::Special&&f.variant==0&&t>5&&t<f.move.start)show("disc",.45f,1.24f,.31f*t,.91f);
  if(f.action==Action::Signature&&t>=12&&t<=72)show("mote",.81f,.96f,.4f*t,1.34f);
}
if(profile.id=="f47" && !winner){
  auto place=[&](float x,float y,float z){return glm::translate(glm::mat4(1),glm::vec3(f.p.x+x,f.p.y+y,z));};
  if(f.action==Action::Special){
    int t=f.frame;
    if(f.variant==0 && t<21)suit_effect(profile,"sun",place(.48f*f.facing,1.27f,.28f),.55f+f.f47.sun/72.f);
    if(f.variant==1 && t<f.move.start)suit_effect(profile,"ball",place(.56f*f.facing,1.83f+.4f*std::sin(t*3.14f/f.move.start),.21f),1);
    if(f.variant==2 && t>=4 && t<=49){
      for(int j=0;j<3;j++){
        auto ring=place(.08f*std::sin(t*.4f+j),.63f+.21f*j,.05f);
        ring=glm::rotate(ring,.24f*std::sin(t*.34f+j),{0,0,1});
        ring=glm::rotate(ring,1.22f+.22f*std::cos(t*.51f+j),{1,0,0});
        suit_effect(profile,j==1?"target":"hoop",ring,1.26f);
      }
    }
    if(f.variant==3 && !f.f47.mistimed && !f.f47.exhaled){
      suit_effect(profile,"target",place(0,1.03f,.48f),.98f);
      suit_effect(profile,"hoop",place(0,1.03f,.49f),std::max(.32f,2.42f-1.44f*t/(f.f47.window+4)));
    }
  }
  if(f.f47.breathing)suit_effect(profile,"hoop",glm::rotate(place(0,.1f,.1f),1.34f,{1,0,0}),.94f);
  if(f.f47.sun==90 && f.action!=Action::Special)suit_effect(profile,"sun",place(0,2.06f,0),.38f);
}
