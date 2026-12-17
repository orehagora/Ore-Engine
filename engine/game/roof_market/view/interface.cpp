#include "view.h"

#include "hud.h"
#include "log.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <stb_image.h>

namespace roof_market {
namespace {
struct Rect { int x,y,w,h; };
constexpr Rect frame{0,0,640,480}, strip{0,0,640,43};
constexpr Rect first{208,362,98,96}, second{342,362,97,96};
constexpr Rect resume{126,146,179,182}, pause_keys{325,146,181,182}, back{262,273,143,142};
constexpr Rect life_text{40,1,61,39}, disc_text{145,1,71,39}, score_text{220,1,157,39};
constexpr Rect stage_text{415,1,69,39}, time_text{535,1,96,39};

struct Image {
  int w{},h{};
  std::vector<uint8_t> pixels;
};
Image load(const std::string& path) {
  Image result;
  if (auto* raw=stbi_load(res_path(path).c_str(),&result.w,&result.h,nullptr,4)) {
    result.pixels.assign(raw,raw+size_t(result.w)*result.h*4);
    stbi_image_free(raw);
  }
  return result;
}
Image icon(const Image& source, Rect crop, int backing_x, int pad_left, int pad_right) {
  Image result;
  if (crop.x<0 || crop.y<0 || crop.w<=0 || crop.h<=0 || backing_x<0 || backing_x>=source.w ||
      source.w<crop.x+crop.w || source.h<crop.y+crop.h || source.pixels.empty()) return result;
  // Keep the original placement and sampling grid around the verified crop.
  result.w=pad_left+crop.w+pad_right;
  result.h=crop.h;
  result.pixels.resize(size_t(result.w)*result.h*4);
  for (int y=0;y<crop.h;++y) {
    const auto* row=source.pixels.data()+size_t(crop.y+y)*source.w*4;
    const auto* backing=row+backing_x*4;
    for (int x=0;x<crop.w;++x) {
      const auto* src=row+(crop.x+x)*4;
      auto* dst=result.pixels.data()+(size_t(y)*result.w+pad_left+x)*4;
      // Cream, red and brass are all red-rich against the sampled teal strip.
      // Remove the backing contribution before compositing their soft edges.
      const int lift=int(src[0])-backing[0];
      if (lift>8) {
        const int alpha=std::clamp((lift-8)*255/144,1,255);
        for (int i=0;i<3;++i)
          dst[i]=uint8_t(std::clamp(int(backing[i])+(int(src[i])-backing[i])*255/alpha,0,255));
        dst[3]=uint8_t(alpha);
      } else {
        // Keep the contour next to painted pixels and discard the diffuse baked shadow.
        const int shade=int(backing[2])-src[2];
        if (shade<=8) continue;
        bool touches_paint=false;
        for (int sy=std::max(0,y-1);sy<=std::min(crop.h-1,y+1);++sy) {
          const auto* neighbour=source.pixels.data()+size_t(crop.y+sy)*source.w*4;
          for (int sx=std::max(0,x-1);sx<=std::min(crop.w-1,x+1);++sx)
            touches_paint |= int(neighbour[(crop.x+sx)*4])-neighbour[backing_x*4]>44;
        }
        if (!touches_paint) continue;
        std::copy_n(src,3,dst);
        dst[3]=uint8_t(std::min(190,(shade-8)*7));
      }
    }
  }
  // Both approved icons have one contiguous silhouette. Exclude isolated
  // backing flecks left behind by the colour key before scaling the crop.
  std::vector<unsigned char> seen(result.w*result.h);
  std::vector<int> largest;
  for (int i=0;i<result.w*result.h;++i) {
    if (seen[i] || result.pixels[i*4+3]<24) continue;
    std::vector<int> region{i};
    seen[i]=1;
    for (size_t j=0;j<region.size();++j) {
      const int x=region[j]%result.w,y=region[j]/result.w;
      for (int r=std::max(0,y-1);r<=std::min(result.h-1,y+1);++r)
        for (int c=std::max(0,x-1);c<=std::min(result.w-1,x+1);++c) {
          const int p=r*result.w+c;
          if (!seen[p] && result.pixels[p*4+3]>=24) {
            seen[p]=1;
            region.push_back(p);
          }
        }
    }
    if (region.size()>largest.size()) largest.swap(region);
  }
  for (int i:largest) seen[i]=2;
  for (int i=0;i<result.w*result.h;++i)
    if (seen[i]!=2) result.pixels[i*4+3]=0;
  return result;
}

void restore_backing(Image& hud,int left,int right) {
  // Both sampled columns are clean. Interpolate within the same row to retain
  // the strip's top edge, shading and the divider below the counter field.
  for (int y=0;y<41;++y) {
    auto* row=hud.pixels.data()+size_t(y)*hud.w*4;
    for (int x=left+1;x<right;++x)
      for (int c=0;c<3;++c)
        row[x*4+c]=uint8_t((row[left*4+c]*(right-x)+row[right*4+c]*(x-left)+(right-left)/2)/(right-left));
  }
}

void blit(uint8_t* dest,const Image& image,Rect from,Rect to) {
  if (!dest || image.pixels.empty() || from.x<0 || from.y<0 || from.x+from.w>image.w ||
      from.y+from.h>image.h || from.w<=0 || from.h<=0 || to.w<=0 || to.h<=0) return;
  for (int y=std::max(0,to.y);y<std::min(480,to.y+to.h);++y) {
    const int sy=from.y+((y-to.y)*2+1)*from.h/(to.h*2);
    for (int x=std::max(0,to.x);x<std::min(640,to.x+to.w);++x) {
      const int sx=from.x+((x-to.x)*2+1)*from.w/(to.w*2);
      const auto* s=image.pixels.data()+(size_t(sy)*image.w+sx)*4;
      auto* p=dest+(size_t(479-y)*640+x)*4;
      const int alpha=s[3];
      if (!alpha) continue;
      for (int i=0;i<3;++i) p[i]=uint8_t((int(s[i])*alpha+int(p[i])*(255-alpha)+127)/255);
      p[3]=255;
    }
  }
}
void full(uint8_t* dest,const Image& image,Rect r=frame) { blit(dest,image,{0,0,image.w,image.h},r); }

void feedback(uint8_t* pixels,Screen screen,const UiTarget& target,float gain) {
  glm::dvec2 center=(target.min+target.max)*.5;
  glm::dvec2 radius{41,41};
  if (screen==Screen::Pause) {
    center.y+=5;
    radius={76,76};
  } else if (screen==Screen::Keys) {
    radius={54,54};
  }
  for (int y=std::max(0,int(target.min.y));y<std::min(480,int(target.max.y));++y) {
    for (int x=std::max(0,int(target.min.x));x<std::min(640,int(target.max.x));++x) {
      const glm::dvec2 p=(glm::dvec2{x+.5,y+.5}-center)/radius;
      const double distance=glm::dot(p,p);
      if (distance>=1) continue;
      const float amount=1.f+(gain-1.f)*float(std::min(1.0,(1.0-distance)*3.0));
      auto* pixel=pixels+(size_t(479-y)*640+x)*4;
      for (int i=0;i<3;++i) pixel[i]=uint8_t(std::clamp(std::round(pixel[i]*amount),0.f,255.f));
    }
  }
}
std::string digits(std::int64_t value,size_t count) {
  std::string result=std::to_string(std::max<std::int64_t>(0,value));
  if (result.size()<count) result.insert(0,count-result.size(),'0');
  return result;
}

void label_run(uint8_t* pixels,int w,int h,const std::string& font,int size,int x,int y,
               glm::vec4 color,const std::string& value,int outline) {
  if (size<=62) {
    hud_put_named_text(pixels,w,h,font,size,float(x),float(y),color,value,outline);
    return;
  }
  // Large runs here only contain digits and hyphens. The shared shaper
  // aliases sizes above 63, so position these glyphs with an unaliased advance.
  float advance=0;
  for (char ch : value) {
    const std::string glyph(1,ch);
    hud_put_named_text(pixels,w,h,font,size,float(x)+std::round(advance),float(y),color,glyph,outline);
    advance+=hud_named_text_w(font,48,glyph)*size/48.f;
  }
}

void label(uint8_t* pixels,PictureSize output,Rect r,const std::string& value,int max_em,
           const std::string& font,glm::vec4 color) {
  if (value.empty()) return;
  const PictureSize fit=fit_picture(game_resolution,output);
  const float sx=float(fit.w)/frame.w, scale=float(fit.h)/frame.h;
  const int outline=2*std::max(1,int(std::round(scale)));
  const int left=(output.w-fit.w)/2, top=output.h-fit.h-(output.h-fit.h)/2;
  const int x=left+int(std::ceil((r.x+1)*sx)), y=top+int(std::ceil((r.y+1)*scale));
  const int w=left+int(std::floor((r.x+r.w-1)*sx))-x;
  const int h=top+int(std::floor((r.y+r.h-1)*scale))-y;
  static thread_local std::vector<uint8_t> probe;
  for (int size=std::max(1,int(max_em*scale));size>0;--size) {
    const int metric_size=size<=62?size:48;
    const float advance=hud_named_text_w(font,metric_size,value)*size/metric_size;
    const int guard=outline+4;
    if (advance>w+guard) continue;
    const int probe_w=int(std::ceil(advance))+2*guard;
    const int probe_h=hud_named_text_h(font,size)+2*guard;
    probe.assign(size_t(probe_w)*probe_h*4,0);
    label_run(probe.data(),probe_w,probe_h,font,size,guard,guard,color,value,outline);
    int min_x=probe_w,max_x=-1,min_y=probe_h,max_y=-1;
    for (int py=0;py<probe_h;++py) {
      const auto* row=probe.data()+size_t(probe_h-1-py)*probe_w*4;
      for (int px=0;px<probe_w;++px) {
        if (!row[px*4+3]) continue;
        min_x=std::min(min_x,px);
        max_x=std::max(max_x,px);
        min_y=std::min(min_y,py);
        max_y=std::max(max_y,py);
      }
    }
    if (max_x<0) return;
    const int ink_w=max_x-min_x+1, ink_h=max_y-min_y+1;
    if (ink_w>w || ink_h>h || min_x==0 || min_y==0 || max_x==probe_w-1 || max_y==probe_h-1) continue;
    label_run(pixels,output.w,output.h,font,size,x+(w-ink_w)/2+guard-min_x,
              y+(h-ink_h)/2+guard-min_y,color,value,outline);
    return;
  }
}

void counter(uint8_t* pixels,PictureSize output,Rect slot,std::int64_t value,size_t minimum,
             int max_em,glm::vec4 color,const std::string& font="silkscreen") {
  const std::string number=digits(value,minimum);
  if (slot.w<110 && number.size()>10) {
    const size_t split=(number.size()+1)/2;
    const int row=slot.h/2;
    label(pixels,output,{slot.x,slot.y,slot.w,row},number.substr(0,split),max_em,font,color);
    label(pixels,output,{slot.x,slot.y+row,slot.w,slot.h-row},number.substr(split),max_em,font,color);
  } else {
    label(pixels,output,slot,number,max_em,font,color);
  }
}

void text_layer(const CampaignSpec& spec,const ViewSnapshot& snap,uint8_t* pixels,PictureSize output) {
  if (!pixels) return;
  const auto& c=snap.counters;
  const std::string& stage=c.stage.empty()?snap.stage:c.stage;
  const glm::vec4 white{1,.96f,.82f,1}, amber{1,.81f,.47f,1};
  if ((snap.screen==Screen::Play || snap.screen==Screen::Pause) && spec.enabled("hud_strip")) {
    if (c.lives>3 || c.lives<=0) counter(pixels,output,life_text,c.lives,1,33,white);
    counter(pixels,output,disc_text,c.discs,2,33,white);
    counter(pixels,output,score_text,c.score,6,33,white);
    label(pixels,output,stage_text,stage,32,"silkscreen",white);
    if (spec.enabled("clock")) counter(pixels,output,time_text,c.time,3,33,white);
  } else if (snap.screen==Screen::Loading) {
    // The approved loading card uses solid numerals. Size for the widest stage
    // so the opening and finale retain the same scale at both resolutions.
    label(pixels,output,{435,168,133,71},stage,68,"russo",white);
    if (c.lives>3 || c.lives<=0) counter(pixels,output,{451,253,107,50},c.lives,1,48,white,"russo");
  } else if (snap.screen==Screen::Keys) {
    const std::string font="system_arial_bold";
    label(pixels,output,{165,65,150,41},"A / D   Move",23,font,amber);
    label(pixels,output,{338,65,136,41},"Shift   Run",23,font,amber);
    label(pixels,output,{149,134,238,38},spec.enabled("swim")?"Space   Jump / Swim":"Space   Jump",19,font,white);
    if (spec.enabled("ranged")) label(pixels,output,{390,134,84,38},"Q   Fire",19,font,white);
    if (spec.enabled("power_ejection")) label(pixels,output,{156,176,159,38},"Ctrl   Crouch",19,font,white);
    if (spec.enabled("pause")) label(pixels,output,{341,176,136,38},"Esc   Pause",19,font,white);
    if (spec.enabled("transfer_consent")) label(pixels,output,{183,235,123,34},"S   Enter",19,font,amber);
    if (spec.enabled("vine")) label(pixels,output,{331,235,117,34},"W   Climb",19,font,amber);
  }
}
} // namespace

std::vector<UiTarget> view_targets(const CampaignSpec& spec,const ViewSnapshot& snap) {
  std::vector<UiTarget> result;
  auto add=[&](UiAction action, Rect r) { result.push_back({action,{r.x,r.y},{r.x+r.w,r.y+r.h}}); };
  switch (snap.screen) {
    case Screen::Title:
      add(UiAction::Play,first);
      if (spec.enabled("keys")) add(UiAction::Keys,second);
      break;
    case Screen::Pause:
      add(UiAction::Resume,resume);
      if (spec.enabled("keys")) add(UiAction::Keys,pause_keys);
      break;
    case Screen::Keys:
      add(UiAction::Back,back);
      break;
    case Screen::GameOver:
      if (snap.continue_available && spec.enabled("continue")) add(UiAction::Continue,first);
      add(UiAction::Home,second);
      break;
    case Screen::Ending:
      if (snap.harder) break;
      if (snap.replay_available && spec.enabled("repeat")) add(UiAction::Replay,first);
      if (spec.enabled("keys")) add(UiAction::Keys,second);
      break;
    case Screen::Loading:
    case Screen::Play:
      break;
  }
  return result;
}
std::optional<UiAction> view_hit_target(const std::vector<UiTarget>& targets,glm::dvec2 p) {
  for (const auto& t : targets)
    if (p.x>=t.min.x && p.y>=t.min.y && p.x<t.max.x && p.y<t.max.y) return t.action;
  return std::nullopt;
}
std::optional<glm::dvec2> view_pointer(glm::dvec2 p,PictureSize output) {
  if (output.w<=0 || output.h<=0) return std::nullopt;
  const auto fit=fit_picture(game_resolution,output);
  if (fit.w==0 || fit.h==0) return std::nullopt;
  p-=glm::dvec2{(output.w-fit.w)/2,output.h-fit.h-(output.h-fit.h)/2};
  if (!(p.x>=0 && p.y>=0 && p.x<fit.w && p.y<fit.h)) return std::nullopt;
  return p*glm::dvec2{640.0/fit.w,480.0/fit.h};
}

struct NativeInterface::Art {
  std::map<std::string,Image> screens;
  mutable std::map<std::string,Image> states;
  Image hud_strip,hud_without_clock,heart,flag;
  explicit Art(const std::string& root) {
    for (const char* name : {"title","hud","pause","continue","ending","keys","loading"})
      screens.emplace(name,load(root+name+".png"));
    const auto& hud=screens.at("hud");
    if (hud.w!=frame.w || hud.h!=frame.h || hud.pixels.empty()) return;
    heart=icon(hud,{7,5,31,31},4,0,2);
    flag=icon(hud,{386,5,29,33},382,1,0);
    hud_strip.w=hud.w;
    hud_strip.h=strip.h;
    hud_strip.pixels.assign(hud.pixels.begin(),hud.pixels.begin()+size_t(hud.w)*strip.h*4);
    restore_backing(hud_strip,4,103);
    restore_backing(hud_strip,145,211);
    restore_backing(hud_strip,220,376);
    // Start just beyond the flag crop, on the clean backing at x=414.
    restore_backing(hud_strip,414,483);
    restore_backing(hud_strip,535,626);
    hud_without_clock=hud_strip;
    restore_backing(hud_without_clock,483,626);
  }
  const Image& state(const std::string& path) const {
    auto it=states.find(path);
    if (it==states.end()) it=states.emplace(path,load(path)).first;
    return it->second;
  }
};

NativeInterface::NativeInterface(std::string asset_root) : art_(std::make_unique<Art>(asset_root)) {}
NativeInterface::~NativeInterface() = default;
std::vector<std::string> NativeInterface::missing_resources() const {
  std::vector<std::string> missing;
  for (const auto& [name,image] : art_->screens)
    if (image.w!=640 || image.h!=480 || image.pixels.empty()) missing.push_back(name+".png");
  return missing;
}

void NativeInterface::draw(const CampaignSpec& spec,const ViewSnapshot& snap,const UiPresentation& input,
                           uint8_t* native,bool hd_text) const {
  if (!native) return;
  const auto image=[&](const char* name)->const Image&{return art_->screens.at(name);};
  switch (snap.screen) {
    case Screen::Title: full(native,image("title")); break;
    case Screen::Pause: full(native,image("pause")); break;
    case Screen::Keys: full(native,image("keys")); break;
    case Screen::GameOver: full(native,image("continue")); break;
    case Screen::Ending: full(native,image("ending")); break;
    case Screen::Loading: full(native,image("loading")); break;
    case Screen::Play: break;
  }
  const auto lives=snap.counters.lives;
  const int hearts=lives>=1 && lives<=3?int(lives):1;
  if ((snap.screen==Screen::Play || snap.screen==Screen::Pause) && spec.enabled("hud_strip")) {
    const auto& hud=spec.enabled("clock")?art_->hud_strip:art_->hud_without_clock;
    full(native,hud,strip);
    if (hearts==3) {
      constexpr Rect original_hearts{5,0,98,41};
      blit(native,image("hud"),original_hearts,original_hearts);
    } else {
      for (int i=0;i<hearts;++i) full(native,art_->heart,{7+30*i,5,33,31});
    }
  }
  if (snap.screen==Screen::Loading) {
    full(native,art_->flag,{383,176,53,58});
    for (int i=0;i<hearts;++i) full(native,art_->heart,{405+45*i,255,46,43});
  }
  const auto focus=input.focus.value_or(snap.focus);
  const auto targets=view_targets(spec,snap);
  for (const auto& target : targets) {
    const bool pressed=input.pressed==target.action, focused=focus==target.action;
    const bool baked_selected=target.action!=UiAction::Keys && target.action!=UiAction::Home;
    if (!pressed && !focused) {
      if (baked_selected) feedback(native,snap.screen,target,.86f);
      continue;
    }
    const auto& approved=pressed?input.approved_pressed_art:input.approved_focus_art;
    const auto it=approved.find(target.action);
    if (it!=approved.end()) {
      const Image& state=art_->state(it->second);
      if (!state.pixels.empty()) {
        const auto size=target.max-target.min;
        const auto fit=fit_picture({state.w,state.h},{int(size.x),int(size.y)});
        if (fit.w>0 && fit.h>0) {
          full(native,state,{int(target.min.x)+(int(size.x)-fit.w)/2,
                             int(target.min.y)+(int(size.y)-fit.h)/2,fit.w,fit.h});
          continue;
        }
      }
    }
    if (pressed || !baked_selected) feedback(native,snap.screen,target,pressed?.78f:1.20f);
  }
  if (!hd_text) text_layer(spec,snap,native,game_resolution);
}

void NativeInterface::draw_hd_text(const CampaignSpec& spec,const ViewSnapshot& snap,uint8_t* frame) const {
  text_layer(spec,snap,frame,full_hd);
}

void present_sound(const CampaignSpec& spec,const ViewSnapshot& snap,const std::function<void(const std::string&)>& request,
                   const std::function<void(const std::string&,bool)>& music) {
  if (!spec.enabled("event_audio")) return;
  if (music) music(snap.music,snap.music_paused);
  if (request) for (const auto& cue : snap.cues) if (!cue.empty()) request(cue);
}

} // namespace roof_market
