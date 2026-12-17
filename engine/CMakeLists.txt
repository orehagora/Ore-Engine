cmake_minimum_required(VERSION 3.24)
project(OreEngine CXX C RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
include(cmake/hot_reload.cmake)
FetchContent_Declare(SDL3 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-3.2.30 GIT_SHALLOW TRUE)
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG v1.92.9b-docking GIT_SHALLOW TRUE)
FetchContent_Declare(json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.12.0 GIT_SHALLOW TRUE)
FetchContent_Declare(stb GIT_REPOSITORY https://github.com/nothings/stb.git GIT_TAG 6b5799bae8a1fe3792691ef4b72ae26434c3e799)
FetchContent_Declare(cgltf GIT_REPOSITORY https://github.com/jkuhlmann/cgltf.git GIT_TAG v1.15 GIT_SHALLOW TRUE)
FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.1 GIT_SHALLOW TRUE)
# Godot's FastNoiseLite is this library: the endless world's noise matches it value for value.
FetchContent_Declare(fastnoise GIT_REPOSITORY https://github.com/Auburn/FastNoiseLite.git GIT_TAG v1.1.1 GIT_SHALLOW TRUE SOURCE_SUBDIR none)
# The shell's text: FreeType, rasterising as Godot's text server does (monochrome, light hinting, nominal size).
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
FetchContent_Declare(freetype GIT_REPOSITORY https://github.com/freetype/freetype.git GIT_TAG VER-2-14-1 GIT_SHALLOW TRUE)
# ... and HarfBuzz, shaping each line as Godot does (the fonts' GPOS kerning); only its one-file build is used.
FetchContent_Declare(harfbuzz GIT_REPOSITORY https://github.com/harfbuzz/harfbuzz.git GIT_TAG 11.2.1 GIT_SHALLOW TRUE SOURCE_SUBDIR none)
FetchContent_MakeAvailable(SDL3 imgui json stb cgltf glm fastnoise freetype harfbuzz)
add_library(ore_harfbuzz STATIC ${harfbuzz_SOURCE_DIR}/src/harfbuzz.cc)
target_include_directories(ore_harfbuzz PUBLIC ${harfbuzz_SOURCE_DIR}/src)

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
  ${imgui_SOURCE_DIR}/misc/freetype/imgui_freetype.cpp ${imgui_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends ${imgui_SOURCE_DIR}/misc/freetype ${imgui_SOURCE_DIR}/misc/cpp)
target_compile_definitions(imgui PUBLIC IMGUI_ENABLE_FREETYPE)
target_link_libraries(imgui PUBLIC SDL3::SDL3-static freetype)

add_library(ore_core STATIC core/shared.h core/log.h core/log.cpp core/crash.h core/crash.cpp
  core/gl.h core/gl.cpp core/worker.h core/worker.cpp core/ps1.h core/ps1.cpp core/world.h core/world.cpp
  core/actor.h core/actor.cpp core/gd.h core/gd.cpp core/godot_case.h core/library.h core/library.cpp core/mechanics.cpp core/explain.cpp
  core/boxes.h core/boxes.cpp core/sfx.h core/sfx.cpp core/stream.h core/stream.cpp core/level_edit.h core/level_edit.cpp)
target_include_directories(ore_core PUBLIC core ${stb_SOURCE_DIR} ${cgltf_SOURCE_DIR} ${fastnoise_SOURCE_DIR}/Cpp)
target_sources(ore_core PRIVATE core/grid_level.h core/grid_level.cpp core/tip.h core/tip.cpp core/speech_voice.cpp)
target_link_libraries(ore_core PUBLIC SDL3::SDL3-static nlohmann_json::nlohmann_json glm::glm opengl32 dbghelp bcrypt)
target_compile_definitions(ore_core PUBLIC ORE_ROOT="${CMAKE_CURRENT_SOURCE_DIR}" NOMINMAX WIN32_LEAN_AND_MEAN)

add_executable(ore_game game/main.cpp game/worldgen.h game/worldgen.cpp game/voxel.h game/voxel.cpp game/sandbox.h game/sandbox.cpp game/sandbox_world.cpp game/crafting.cpp game/survival.cpp game/hand.cpp game/game.h game/game.cpp game/hud.h game/hud.cpp game/sim.cpp game/sandbox_checks.cpp game/gdmath.h game/motion.h game/motion.cpp game/creatures.cpp game/village.cpp game/realms.cpp game/bow.cpp game/sandbox_bot.cpp game/sandbox_bot_realm.cpp game/sim_box.cpp game/achievements.h game/achievements.cpp game/progress.h game/progress.cpp game/combat.h game/combat.cpp game/effects.h game/effects.cpp game/effects_checks.cpp game/ui_kit.h game/ui_kit.cpp game/pack.h game/pack.cpp game/ui_pack_checks.cpp game/vehicle.h game/vehicle.cpp game/vehicle_checks.cpp game/pieces.h game/pieces.cpp game/pieces_checks.cpp game/physics.h game/physics.cpp game/physics_checks.cpp game/join_checks.cpp game/boss.h game/boss.cpp game/boss_checks.cpp game/guns.h game/guns.cpp game/guns_checks.cpp game/clock.h game/clock.cpp game/clock_checks.cpp game/triggers.h game/triggers.cpp game/trig_checks.cpp game/cursor.h game/cursor.cpp game/cursor_checks.cpp game/paths.h game/paths.cpp game/paths_checks.cpp game/waves.h game/waves.cpp game/waves_checks.cpp game/platformer.h game/platformer.cpp game/platformer_checks.cpp game/talk.h game/talk.cpp game/talk_checks.cpp game/charbuild.h game/charbuild.cpp game/charbuild_checks.cpp game/flight.h game/flight.cpp game/flight_checks.cpp game/abilities.h game/abilities.cpp game/abilities_checks.cpp game/quest.h game/quest.cpp game/quest_checks.cpp game/map.h game/map.cpp game/map_checks.cpp game/loot.h game/loot.cpp game/loot_checks.cpp game/run.h game/run.cpp game/run_checks.cpp game/match.h game/match.cpp game/match_checks.cpp game/squad.h game/squad.cpp game/squad_checks.cpp game/scroll.h game/scroll.cpp game/scroll_checks.cpp game/stealth.h game/stealth.cpp game/stealth_checks.cpp game/adventure.h game/adventure.cpp game/adventure_checks.cpp game/stalker.h game/stalker.cpp game/stalker_checks.cpp game/life.h game/life.cpp game/life_checks.cpp game/battle.h game/battle.cpp game/battle_checks.cpp game/cards.h game/cards.cpp game/tactics.h game/tactics.cpp game/party.h game/party.cpp game/towers.h game/towers.cpp game/towers_checks.cpp game/rts.h game/rts.cpp game/rts_checks.cpp game/shot.h game/shot.cpp game/shot_checks.cpp game/sport.h game/sport.cpp game/sport_checks.cpp game/board.h game/board.cpp game/board_checks.cpp game/tactical.h game/tactical.cpp game/tactical_checks.cpp)
add_executable(ore_room room/main.cpp room/judge.cpp game/motion.cpp) # judge.cpp: the judging shot (blocky_human from motion.cpp)
add_executable(OreEngine shell/main.cpp shell/selftest.cpp shell/editor.cpp shell/tip_feed.cpp shell/commentary.cpp shell/usage_display.cpp shell/agent_court.cpp shell/ore.rc)
add_executable(ore_tests tests/ore_tests.cpp) # the library checks and the Godot parity dump (no window)
target_link_libraries(ore_game PRIVATE ore_core freetype ore_harfbuzz windowsapp ole32) # its HUD's text, as the shell's
target_link_libraries(ore_room PRIVATE ore_core)
target_link_libraries(OreEngine PRIVATE ore_core imgui ore_harfbuzz windowsapp ole32)
target_link_libraries(ore_tests PRIVATE ore_core)
target_sources(ore_game PRIVATE game/orbit.h game/orbit.cpp) # third_person_camera_and_aim
target_sources(ore_game PRIVATE game/side.h game/side.cpp) # side_view_mode
target_sources(ore_game PRIVATE game/kit_checks.cpp game/traverse.h game/traverse.cpp game/traverse_checks.cpp) # the level kit's sidecar colliders
target_sources(ore_game PRIVATE game/pace.h game/pace.cpp game/expect.cpp) # the auto-player's human pace (TRIALS_PLAN)
target_sources(ore_game PRIVATE game/spoils_checks.cpp) # drops, breakables, creature looks, vendor stock, weapon levels
target_sources(ore_game PRIVATE game/top_down.h game/top_down.cpp game/top_down_checks.cpp) # top_down_mode
target_sources(ore_game PRIVATE game/stance.h game/stance.cpp game/stance_checks.cpp) # movement_stances_stamina
target_sources(ore_game PRIVATE game/swim.h game/swim.cpp game/swim_checks.cpp) # swimming_deep_water
target_sources(ore_game PRIVATE game/melee.h game/melee.cpp game/melee_checks.cpp) # third_person_melee_combat
target_sources(ore_game PRIVATE game/economy.h game/economy.cpp game/economy_checks.cpp) # management_economy
target_sources(ore_game PRIVATE game/platform_fight.h game/platform_fight.cpp game/platform_fight_view.cpp)
target_sources(ore_game PRIVATE game/procedural_moba.cpp game/pm_ui.cpp game/pm_session.cpp game/pm_scene.cpp)
target_sources(ore_game PRIVATE game/floodworks.h game/floodworks.cpp game/floodworks_view.cpp game/floodworks_scene.cpp game/floodworks_world.cpp)
target_sources(ore_game PRIVATE game/gridboard.h game/gridboard.cpp game/gridboard_checks.cpp) # grid_board_puzzle
target_sources(ore_game PRIVATE game/deckrun.h game/deckrun.cpp game/deckrun_checks.cpp) # deck_run
target_sources(ore_game PRIVATE game/rhythm.h game/rhythm.cpp game/rhythm_checks.cpp game/fishing.h game/fishing.cpp game/fishing_checks.cpp game/screen_check.h) # rhythm_chart_engine, fishing_minigame
target_sources(ore_game PRIVATE game/extras_b.h game/extras_b.cpp game/extras_b_checks.cpp) # extras_b
target_sources(ore_game PRIVATE game/extras_c.h game/extras_c.cpp game/extras_c_game.cpp game/extras_c_checks.cpp) # extras_c
target_sources(ore_game PRIVATE game/extras_k.h game/extras_k.cpp game/extras_k_checks.cpp) # extras_k
target_sources(ore_game PRIVATE game/extras_g.h game/extras_g.cpp game/extras_g_checks.cpp) # extras_g
target_sources(ore_game PRIVATE game/standin.h game/standin.cpp game/standin_checks.cpp) # standin: mechanics on stand-in models
target_sources(ore_game PRIVATE game/extras_f.h game/extras_f.cpp game/extras_f_checks.cpp) # extras_f
target_sources(ore_game PRIVATE game/extras_h.h game/extras_h.cpp game/extras_h_checks.cpp) # extras_h
target_sources(ore_game PRIVATE game/extras_i.h game/extras_i.cpp game/extras_i_checks.cpp) # extras_i
target_sources(ore_game PRIVATE game/extras_j.h game/extras_j.cpp game/extras_j_checks.cpp) # extras_j
target_sources(ore_game PRIVATE game/seats.h game/seats.cpp game/seats_checks.cpp) # local_multiplayer_split_screen
target_sources(ore_game PRIVATE game/cams.h game/cams.cpp game/cams_checks.cpp) # fixed_and_bank_cameras
target_sources(ore_game PRIVATE game/bots.h game/bots.cpp game/bots_checks.cpp) # shooter_bot_brain
target_sources(ore_game PRIVATE game/cover.h game/cover.cpp game/cover_checks.cpp) # cover_shooting
target_sources(ore_game PRIVATE game/roads.h game/roads.cpp game/road_checks.cpp) # road_network_traffic
target_sources(ore_game PRIVATE game/race.h game/race.cpp game/race_checks.cpp) # race_manager_ai
target_sources(ore_game PRIVATE game/versus.h game/versus.cpp game/versus_checks.cpp) # versus_fighting_core
target_sources(ore_game PRIVATE game/build.h game/build.cpp game/build_checks.cpp) # grid_build_mode
target_sources(ore_game PRIVATE game/snap.h game/snap.cpp game/snap_checks.cpp) # snap_piece_building
target_sources(ore_game PRIVATE game/factory.h game/factory.cpp game/factory_checks.cpp) # factory_logistics
target_sources(ore_game PRIVATE game/extras_a.h game/extras_a.cpp game/extras_a_game.cpp game/extras_a_checks.cpp) # extras_a mechanics
target_sources(ore_game PRIVATE game/extras_d.h game/extras_d.cpp game/extras_d_checks.cpp) # extras_d: mechanics 46 to 60
target_sources(ore_game PRIVATE game/extras_e.h game/extras_e.cpp game/extras_e_checks.cpp) # MECHANICS_TO_CODE 61-75
target_sources(ore_game PRIVATE game/sections.h game/sections.cpp game/sections_checks.cpp) # vehicle_sections: level stretches on a ride, a ship or a helper body
target_sources(ore_game PRIVATE game/relay.h game/relay.cpp game/relay_early_checks.cpp)
target_sources(ore_game PRIVATE game/trace.h game/trace.cpp)
target_sources(ore_game PRIVATE game/units/air_jump.h game/units/air_jump.cpp game/units/air_jump_checks.cpp game/units/secrets.h game/units/secrets.cpp game/units/secrets_checks.cpp game/units/climb_parts.h game/units/climb_parts.cpp game/units/climb_parts_checks.cpp)
option(ORE_UNITY "Compile ore_game in batches grouped by tools/unity_groups.py" ON)
if(ORE_UNITY)
  get_target_property(ore_unity_src ore_game SOURCES)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ore_unity_src})
  list(JOIN ore_unity_src "\n" ore_unity_src)
  file(WRITE ${CMAKE_BINARY_DIR}/ore_unity_sources.txt "${ore_unity_src}\n")
  set(ore_unity_out ${CMAKE_BINARY_DIR}/ore_unity_groups.cmake)
  file(REMOVE ${ore_unity_out})
  find_package(Python3 COMPONENTS Interpreter QUIET)
  if(Python3_FOUND)
    execute_process(COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../tools/unity_groups.py ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_BINARY_DIR}/ore_unity_sources.txt ${ore_unity_out}
      RESULT_VARIABLE ore_unity_rc OUTPUT_QUIET ERROR_VARIABLE ore_unity_err ERROR_STRIP_TRAILING_WHITESPACE)
  else()
    set(ore_unity_rc "no Python 3 found")
  endif()
  if(ore_unity_rc EQUAL 0 AND EXISTS ${ore_unity_out})
    include(${ore_unity_out})
    set_target_properties(ore_game PROPERTIES UNITY_BUILD ON UNITY_BUILD_MODE GROUP)
    message(STATUS "ore_game batched build ON: ${ORE_UNITY_SUMMARY}")
  else()
    message(WARNING "ore_game batched build OFF, building unbatched: tools/unity_groups.py failed (${ore_unity_rc}) ${ore_unity_err}")
  endif()
endif()
foreach(t ore_core ore_game)
  target_precompile_headers(${t} PRIVATE <algorithm> <array> <chrono> <cmath> <filesystem> <functional> <map> <memory> <set> <string> <vector>
    <nlohmann/json.hpp> <glm/glm.hpp> <glm/gtc/matrix_transform.hpp>)
endforeach()

option(ORE_ROOF_MARKET_VERIFY "Build the isolated provisional Roof Market worker" OFF)
if(ORE_ROOF_MARKET_VERIFY)
  set(roof_verify "${CMAKE_CURRENT_SOURCE_DIR}/../work/ore-build-170802/native-verification")
  cmake_path(NORMAL_PATH roof_verify)
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  get_target_property(roof_shared_sources ore_game SOURCES)
  list(REMOVE_ITEM roof_shared_sources game/main.cpp)
  file(GLOB roof_worker_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/game/roof_market/runtime/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/game/roof_market/view/*.cpp")
  add_executable(ore_roof_market_verify EXCLUDE_FROM_ALL
    ${roof_shared_sources} ${roof_worker_sources}
    game/roof_market/contracts.h
    game/roof_market/integration/campaign.cpp
    game/roof_market/integration/session.cpp
    game/roof_market/integration/autoplay.cpp
    game/roof_market/integration/native.cpp
    game/roof_market/integration/main.cpp)
  target_include_directories(ore_roof_market_verify PRIVATE game)
  target_compile_definitions(ore_roof_market_verify PRIVATE
    ORE_ROOF_MARKET_VERIFY ORE_ROOF_MARKET_ARTIFACTS="${roof_verify}")
  target_link_libraries(ore_roof_market_verify PRIVATE ore_core freetype ore_harfbuzz windowsapp ole32)
  target_compile_options(ore_roof_market_verify PRIVATE /W3 /Z7 /MP6 /bigobj)
  target_link_options(ore_roof_market_verify PRIVATE /DEBUG /INCREMENTAL:NO /STACK:8388608)
  target_precompile_headers(ore_roof_market_verify PRIVATE game/game.h game/combat.h game/achievements.h
    game/gdmath.h game/ui_kit.h game/pack.h)
  set_target_properties(ore_roof_market_verify PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${roof_verify}/bin")

  file(GLOB_RECURSE roof_binding_inputs CONFIGURE_DEPENDS
    "${roof_verify}/../verification-plan/*.json"
    "${roof_verify}/../lock/*.json"
    "${roof_verify}/../final-prep/*.json"
    "${roof_verify}/../final-prep/physical/edge-ledger.csv"
    "${roof_verify}/../route-effective-170938-171226/*.csv"
    "${roof_verify}/../route-effective-170938-171226/*.json")
  set(roof_campaign "${roof_verify}/campaign/campaign.json")
  add_custom_command(OUTPUT "${roof_campaign}"
    COMMAND "${Python3_EXECUTABLE}" "${roof_verify}/campaign/bind_campaign.py" "${roof_campaign}"
    DEPENDS "${roof_verify}/campaign/bind_campaign.py"
            "${roof_verify}/../rules-approved-171226.json"
            "${roof_verify}/../loading-batch.json"
            "${roof_verify}/../jump-targets.csv" ${roof_binding_inputs}
    VERBATIM)
  add_custom_target(roof_market_campaign_data DEPENDS "${roof_campaign}")
  add_dependencies(ore_roof_market_verify roof_market_campaign_data)
endif()
target_compile_options(ore_game PRIVATE /bigobj)
target_link_options(ore_game PRIVATE /STACK:8388608)
target_precompile_headers(ore_game PRIVATE game/game.h game/combat.h game/achievements.h game/gdmath.h game/ui_kit.h game/pack.h)
foreach(t ore_game ore_room OreEngine ore_tests ore_core)
  target_compile_options(${t} PRIVATE /W3 /Z7 /MP6)
  if(NOT t STREQUAL ore_core)
    target_link_options(${t} PRIVATE /DEBUG /INCREMENTAL:NO)
  endif()
endforeach()
