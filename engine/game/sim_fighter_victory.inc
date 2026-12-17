static int record_victory_clip(const std::shared_ptr<State>& state,int profile,const fs::path& requested,
                               const fs::path& ffmpeg) {
  constexpr int width=640,height=480,fps=30,frames=225;
  const auto output=fs::absolute(requested);
  if (output.extension()!=".mp4" || fs::exists(output)) throw std::runtime_error("victory output must be a new MP4");
  fs::create_directories(output.parent_path());
  auto pending=output;
  pending.replace_extension(".pending.mp4");
  auto log=output;
  log.replace_extension(".encoder.log");
  MatchEncoder encoder(ffmpeg,pending,log);
  GodotRng rng(22);
  Game game;
  quiet(game,rng);
  game.ready();
  game.rec=record("smash bros ultimate");
  game.state="play";
  game.platform_fight=state;
  state->screen=Screen::Results;
  state->winner=0;
  state->fighters.assign(1,{});
  state->fighters.front().profile=profile;
  state->fighters.front().team=0;
  state->fighters.front().stock=1;

  const Target target=target_create(width,height);
  std::vector<uint8_t> pixels(width*height*4);
  for (int frame=0;frame<frames;++frame) {
    state->results=900-frame*2;
    glBindFramebuffer(GL_FRAMEBUFFER,target.fbo);
    glViewport(0,0,width,height);
    View view;
    view.w=width;
    view.h=height;
    if (!PlatformFight::scene(game,view)) throw std::runtime_error("victory scene unavailable");
    ps1_begin(view);
    PlatformFight::render(game);
    ps1_end();
    glReadPixels(0,0,width,height,GL_RGBA,GL_UNSIGNED_BYTE,pixels.data());
    for (size_t i=3;i<pixels.size();i+=4) pixels[i]=255;
    hud_draw(game,pixels.data(),width,height,{-1,-1});
    encoder.frame(pixels);
  }
  encoder.finish();
  if (!MoveFileExW(pending.c_str(),output.c_str(),MOVEFILE_WRITE_THROUGH)) record_error("publish victory video");
  auto meta=output;
  meta.replace_extension(".json");
  const json summary{{"profile",state->profiles[profile].id},{"frames",frames},{"fps",fps},
                     {"width",width},{"height",height},{"reaction_frames",60},{"duration_seconds",7.5}};
  atomic_json(meta,summary);
  std::printf("%s\n",summary.dump().c_str());
  return 0;
}
