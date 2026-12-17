struct BoniState {
  glm::vec2 at{},target{},lash_at{};
  int tidy=0,cut_pose=0;
  int pin=0,foe=-1,age=0,life=0,cool=0,aim=0;
  int mode=0,arrive=-1,sig_mask=0,pulse=0;
  int pins=0,reels=0,snaps=0,hoists=0,cuts=0,releases=0,tacks=0,misses=0,bounces=0,lashes=0;
  bool air_used=false,hoist=false,snap=false,hush=false,lash=false,low=false,sig_miss=false,hit_rival=false;
};
inline float boni_tall(const BoniState& c){return c.low?.55f:1.f;}
inline bool boni_fresh(const BoniState& c){return c.pin==0&&c.cool==0&&c.age==0&&c.mode==0&&!c.hoist&&!c.snap;}
