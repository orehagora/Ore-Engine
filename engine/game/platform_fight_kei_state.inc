struct KeiCard {
  glm::vec2 p{},v{},home{};
  int kind=-1,age=0,life=0,mask=0,dir=1,hits=0,stage=0,shots=0;
  bool lit=false,last=false;
};
struct KeiState {
  static constexpr int refill_frames=105;
  uint32_t rng=0;
  int q[16]={},qn=0,closed=-1,ready=3,recharge=0,lock=0,full=0,card=-1,down=0,aim=0,sig_mask=0;
  KeiCard cards[8]{};
  glm::vec2 orb{},orb_v{};
  int orb_life=0,orb_cool=0,orb_flare=0,orb_glide=0,ring=0,pulse=0,ups=0,thrown=-1;
  bool dealt=false,has_orb=false,shoved=false,air_orb=false,air_up=false,dry=false,lit=false,air_used=false;
  int draws=0,lits=0,burns=0,cuts=0,swaps=0,pops=0,shoves=0,sets=0,expired=0,dries=0,card_hits=0,pulls=0,eaten=0,readings=0;
  int kind_hits[6]={};
};
inline bool kei_fresh(const KeiState& c){
  int live=0;
  for(const auto& k:c.cards)live+=k.kind>=0;
  return !c.has_orb&&c.ready==3&&c.lock==0&&c.orb_cool==0&&live==0&&c.recharge==0&&c.down==0;
}
inline uint32_t kei_next(KeiState& c){c.rng^=c.rng<<13;c.rng^=c.rng>>17;c.rng^=c.rng<<5;return c.rng;}
inline void kei_fill(KeiState& c){
  while(c.qn<3){
    int r[6]={0,1,2,3,4,5};
    for(int k=5;k>0;--k)std::swap(r[k],r[kei_next(c)%uint32_t(k+1)]);
    if(r[0]==c.closed)std::swap(r[0],r[1]);
    for(int k:r)c.q[c.qn++]=k;
    c.closed=r[5];++c.readings;
  }
}
inline void kei_deal(KeiState& c,int slot){
  if(c.dealt)return;
  if(!c.rng)c.rng=0x6B3A9D17u^(0x9E3779B9u*uint32_t(slot+1));
  if(!c.rng)c.rng=1;
  c.dealt=true;c.qn=0;c.closed=-1;kei_fill(c);
}
inline int kei_pop(KeiState& c){
  const int top=c.q[0];
  for(int k=1;k<c.qn;++k)c.q[k-1]=c.q[k];
  --c.qn;kei_fill(c);
  return top;
}
