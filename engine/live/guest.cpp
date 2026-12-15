#include "worker.h"
int ore_guest_scene(int, char**, const WorkerScene& s);
#define main ore_game_main
#define worker_main ore_guest_scene
#include "../game/main.cpp"
#undef main
#undef worker_main
#include "cr.h"
#include <memory>

static WorkerScene g_handed;
int ore_guest_scene(int, char**, const WorkerScene& s) {
  g_handed = s;
  return 0;
}

static const char* state_path() { return ORE_ROOT "/run/hot_reload_state.json"; }

static void drop_game() {
  std::destroy_at(&g_game);
  std::construct_at(&g_game);
  std::destroy_at(&g_sfx);
  std::construct_at(&g_sfx);
  std::destroy_at(&npc_voice);
  std::construct_at(&npc_voice);
}

extern "C" __declspec(dllexport) void ore_guest_abandon(WorkerRun* r) {
  log_line("hot reload: stopping the failed version: its game objects, threads, audio and log");
  drop_game();
  worker_stop(*r);
}

CR_EXPORT int cr_main(cr_plugin* ctx, cr_op op) {
  WorkerRun& r = *(WorkerRun*)ctx->userdata;
  switch (op) {
  case CR_LOAD: {
    char name[] = "ore_game_guest";
    char* argv[] = {name, nullptr};
    ore_game_main(1, argv);
    if (r.standalone) g_handed.section = "game_live";
    const bool resumed = r.window;
    if (resumed) {
      std::error_code ec;
      strcpy_s(r.restore, std::filesystem::exists(state_path(), ec) ? state_path() : "");
    }
    if (int e = worker_start(r, g_handed)) return r.exit = e, -1;
    if (resumed)
      log_line("hot reload: version %u live in pid %lu, %s", ctx->version, GetCurrentProcessId(),
               !r.restore[0] ? "state NOT carried (no saved state)"
               : ctx->failure && ctx->failure != CR_BAD_IMAGE ? "state from before the failed version restored (play since that reload is lost)"
                                                               : "state carried");
    else
      log_line("hot reload: guest version %u running in pid %lu", ctx->version, GetCurrentProcessId());
    return 0;
  }
  case CR_STEP:
    return worker_step(r, g_handed) ? 0 : 1;
  case CR_UNLOAD: {
    std::error_code ec;
    std::filesystem::remove(state_path(), ec);
    try {
      worker_save(g_handed, state_path());
      log_line("hot reload: version %u unloading, state saved", ctx->version);
    } catch (const std::exception& e) {
      std::filesystem::remove(state_path(), ec);
      log_line("hot reload: version %u unloading, state NOT saved: %s", ctx->version, e.what());
    }
    drop_game();
    worker_stop(r);
    return 0;
  }
  case CR_CLOSE:
    return 0;
  }
  return 0;
}
