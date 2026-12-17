struct PvsState {
  glm::vec2 at{},from{},to{},bp{},bv{};
  int call_lock=0,wake_delay=0,uncurl=0;
  int mode=0,dir=1,timer=0,age=0,len=0,cool=0,quiet=0,flinch=0,snack=0,lock=0;
  float stamina=16;
  int nsp=0,hold=0,down=0,relay=0,relay_t=0,ball=0,ball_t=0,ball_life=0,thrown=-1,pulse=0,sig_mask=0;
  int roll_mask=0,relay_mask=0,ball_mask=0;
  int struck[8]={};
  bool placed=false,hum_used=false,air_used=false,boost=false,broke=false,point=false,solo=false,lost=false,ball_home=false;
  int sends=0,posts=0,relays=0,passes=0,bumps=0,calls=0,snacks=0,hums=0,naps=0,bonks=0,flinches=0,roll_hits=0,relay_hits=0,ball_hits=0,call_hits=0,expired=0,homes=0;
};
inline bool grove_guard(int frame,int delay){return frame-delay>=8&&frame-delay<=90;}
inline bool pvs_ready(const PvsState& c){return c.mode==2&&c.age>=8&&c.cool==0&&c.relay==0;}
inline bool pvs_fresh(const PvsState& c){return c.mode==0&&c.stamina==16&&c.cool==0&&c.ball==0&&c.relay==0&&c.snack==0&&c.nsp==0&&c.down==0&&!c.hum_used;}
