void follow_camera(State& s) {
  if (s.fighters.empty() || s.screen != Screen::Match) return;
  const auto& stage = s.arenas[s.arena];
  const float stage_left = stage.ground.front().left;
  const float stage_right = stage.ground.back().right;
  const float stage_span = stage_right - stage_left;
  float stage_y = stage.ground.front().y;
  for (const auto& surface : stage.ground) stage_y=std::min({stage_y,surface.y,surface.end_y});
  if (s.countdown || (s.freeze>0 && !s.reduce_motion)) return;
  const bool koi = stage.id=="koi_hollow";
  const bool racing = stage.id=="redline";
  const bool ovation = stage.id=="ovation";
  const bool canopy = stage.id=="canopy";
  const bool polar = ovation || canopy || stage.id=="crucible" || stage.id=="sunbell" || stage.id=="frostbreak";
  const bool tilted = polar || racing || koi || stage.id=="observatory" || stage.id=="sunken_halo";
  const float scale = polar || racing ? (s.camera_wide ? 1.11f : .94f) :
      koi ? (s.camera_wide ? 1.09f : .87f) : tilted ? (s.camera_wide ? 1.12f : .9f) :
      s.camera_wide ? 1.18f : 1.f;
  const float offset_y = ovation ? -1.22f : canopy ? -.91f : polar ? .29f :
      racing ? 1.36f : koi ? 2.24f : tilted ? .8f : 0.f;
  const float pitch = tilted ? 28.f / std::sqrt(28.f*28.f + (polar || racing ? 36.f : koi ? 14.44f : 25.f)) : 1.f;
  // Work in projected world units. Keep the stage framing goal separate from
  // the live bounds so touching a ledge never turns into an instant wide shot.
  float left=1e6f, right=-1e6f, bottom=1e6f, top=-1e6f;
  bool returning=false;
  for (int i=0;i<int(s.fighters.size());++i) {
    const auto& f=s.fighters[i];
    if (f.stock<=0) continue;
    glm::vec2 pos=f.p;
    if (f.revival) {
      // Pan towards the next spawn during the KO pause instead of chasing
      // the survivor and snapping back when the other player drops in.
      returning=true;
      pos={(i%2 ? 1.f : -1.f)*stage_right*.22f*(i/2+1),stage_y+4.6f};
    }
    const float h=std::max(1.7f,s.profiles[f.profile].height);
    const float x=std::clamp(pos.x,-stage.horizontal,stage.horizontal);
    const float y=std::clamp(pos.y,stage.bottom,stage.ceiling);
    left=std::min(left,x);
    right=std::max(right,x);
    bottom=std::min(bottom,y);
    top=std::max(top,y+h);
  }
  if (left>right) return;
  const float edge=std::max({stage_left-left,right-stage_right,stage_y-bottom});
  const float spread=(right-left)/std::max(1.f,stage_span);
  const float wide=s.camera_wide || s.reduce_motion ? 1.f :
      std::max(glm::smoothstep(.30f,.76f,spread),.55f*glm::smoothstep(.3f,5.f,edge));
  const float lo=glm::mix(left,std::min(left,stage_left),wide);
  const float hi=glm::mix(right,std::max(right,stage_right),wide);
  const float width=s.view_width*scale;
  // Bias the view toward the landing surface through jumps. A small dead
  // zone absorbs animation bob and repeated micro-adjustments by the AI.
  const float base=std::min(bottom,stage_y);
  const float target_width=std::max({16.2f,hi-lo+5.8f,(top-base+2.6f)*pitch*2.46f});
  const float target_x=(lo+hi)*.45f+(stage_left+stage_right)*.05f;
  const float target_y=(top+base)*.5f+offset_y-40.f*target_width/(640.f*pitch);
  auto ease=[](float distance,float dead,float gain,float cap) {
    const float excess=distance-std::clamp(distance,-dead,dead);
    return std::clamp(excess*gain,-cap,cap);
  };
  const float rate=s.reduce_motion ? .55f : 1.f;
  s.camera.x+=ease(target_x-s.camera.x,.24f,.068f*rate,width*.0075f);
  s.camera.y+=ease(target_y-s.camera.y,.21f,.048f*rate,width*.0055f);
  // Pull out faster than we push in. No hard clamp of centre or width on
  // respawn, hit launch or teleport. The outside envelope has a faster but
  // still bounded lens response to leave room for arrows above and HUD below.
  const float cy=s.camera.y-offset_y;
  const float envelope=std::max({(std::max(right-s.camera.x,s.camera.x-left)+1.f)*2.22f,
      (top-cy)*pitch*640.f/169.f,(cy-bottom)*pitch*640.f/91.f});
  const float goal=std::max(target_width,envelope);
  const float step=ease(goal-width,.26f,goal>width?.092f:.027f,width*.012f);
  const float safety=std::clamp((envelope-width)*.34f,0.f,width*(returning?.014f:.027f));
  s.view_width=(width+(safety>0.f ? std::max(step,safety) : step))/scale;
}
