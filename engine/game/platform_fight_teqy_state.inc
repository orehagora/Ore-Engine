struct TeqState {
  int lean=0, clock=0, set=0, wend=0, eend=0, feints=0, centre=0, rock=0;
  int use=0, hold=0, sig_mask=0, pulse=0;
  int keep_clock=-1, keep_tick=0, keep_set=0, keep_wend=0, keep_eend=0;
  int sets=0, spends=0, feinted=0, kept=0;
  float carry=0;
  bool air_used=false, side_used=false, held=false, sig_miss=false;
};
inline int teq_window(const TeqState& c){return c.lean&&c.rock==0&&c.clock>=c.set&&c.clock<c.wend?c.lean:0;}
inline int teq_shown(const TeqState& c){return c.lean&&c.clock<c.eend?c.lean:0;}
inline float teq_shift(const TeqState& c){
  if(!teq_shown(c)||(c.rock==1&&c.clock<6))return 0.f;
  const float k=c.clock<c.wend?1.f:float(c.eend-c.clock)/float(std::max(1,c.eend-c.wend));
  return k*(c.lean==1?-.18f:.14f);
}
inline float teq_tall(const TeqState& c){
  if(c.lean!=1||c.clock>=c.eend)return 1.f;
  if(c.rock==1&&c.clock<6)return 1.f;
  const float k=c.clock<c.wend?1.f:float(c.eend-c.clock)/float(std::max(1,c.eend-c.wend));
  return 1.f-k*(1.f-1.58f/1.8f);
}
