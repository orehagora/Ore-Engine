static int export_markers(State& state, int profile, const Trial& trial, const Policy* first,
                          const Policy* second, const fs::path& out) {
  if (!out.parent_path().empty()) fs::create_directories(out.parent_path());
  if (!fs::create_directory(out)) throw std::runtime_error("marker export directory already exists");
  std::ofstream rows(out / "markers.tsv",std::ios::binary);
  rows.exceptions(std::ios::badbit | std::ios::failbit);
  rows << "frame\ttick\tseat\thead_x\thead_y\tvisible\n";
  int frames=0, visible_rows=0;
  const auto on_step=[&](int step) {
    if (step) PlatformFight::follow_camera(state);
    if (step%2!=0 || state.screen==Screen::Results) return;
    for (int seat=0; seat<2; ++seat) {
      const auto marker=PlatformFight::fighter_marker(state,seat);
      if (marker.visible) ++visible_rows;
      rows << frames << '\t' << step << '\t' << seat << '\t' << marker.x << '\t'
           << marker.y << '\t' << int(marker.visible) << '\n';
    }
    ++frames;
  };
  const Result result=match(state,profile,trial,first,second,Clock::time_point::max(),&state,on_step);
  rows.close();
  json summary=match_row(state,profile,trial,result);
  summary["winner_profile"]=result.winner<0 ? json(nullptr) : json(state.profiles[state.choices[result.winner]].id);
  summary["fps"]=30;
  summary["width"]=640;
  summary["height"]=480;
  summary["gameplay_frames"]=frames;
  summary["visible_rows"]=visible_rows;
  atomic_json(out / "result.json",summary);
  std::printf("%s\n",summary.dump().c_str());
  return 0;
}
