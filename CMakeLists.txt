cmake_minimum_required(VERSION 3.25)
project(LOST_The_Island LANGUAGES CXX)
set(LAB "C:/Users/HP/Downloads/Lab 4 Template - 3D models (1)/Template" CACHE PATH "Original OpenGL lab dependency directory")
enable_language(C)
add_executable(LostIsland
    src/01_Core/main.cpp
    src/01_Core/game_setup.cpp
    src/01_Core/character.cpp
    src/01_Core/controls.cpp
    src/01_Core/beach_camera.cpp
    src/01_Core/swan_collision.cpp
    src/01_Core/model_resources.cpp
    src/01_Core/model_import.cpp
    src/01_Core/audio_engine.cpp
    src/01_Core/menu.cpp
    src/01_Core/menu_background.cpp
    src/01_Core/menu_main_page.cpp
    src/01_Core/menu_subpages.cpp
    src/01_Core/text_rendering.cpp
    src/01_Core/lighting.cpp
    src/01_Core/gameplay_helpers.cpp
    src/01_Core/plane_collision.cpp
    src/01_Core/beach_collision.cpp
    src/01_Core/beach_ui.cpp
    src/01_Core/swan_ui.cpp
    src/02_Beach/beach_scene.cpp
    src/02_Beach/beach_audio.cpp
    src/02_Beach/beach_environment.cpp
    src/02_Beach/beach_horror.cpp
    src/02_Beach/beach_interactions.cpp
    src/02_Beach/beer_animation.cpp
    src/02_Beach/butterflies.cpp
    src/02_Beach/camp_supplies.cpp
    src/02_Beach/campfire.cpp
    src/02_Beach/crate_contents.cpp
    src/02_Beach/beach_horror_events.cpp
    src/02_Beach/jungle.cpp
    src/02_Beach/resting_tent.cpp
    src/02_Beach/shore_details.cpp
    src/02_Beach/sleeping_tent.cpp
    src/02_Beach/suitcase_contents.cpp
    src/02_Beach/supply_tent.cpp
    src/02_Beach/undergrowth.cpp
    src/02_Beach/wildlife.cpp
    src/02_Beach/wreckage.cpp
    src/03_Swan/clock_animation.cpp
    src/03_Swan/projector.cpp
    src/03_Swan/projector_audio.cpp
    src/03_Swan/projector_beam.cpp
    src/03_Swan/bunker_door.cpp
    src/03_Swan/desk_decor.cpp
    src/03_Swan/swan_display_setup.cpp
    src/03_Swan/industrial_decor.cpp
    src/03_Swan/living_quarters.cpp
    src/03_Swan/medical_cupboard.cpp
    src/03_Swan/prop_mesh_setup.cpp
    src/03_Swan/record_player.cpp
    src/03_Swan/security_panel.cpp
    src/03_Swan/swan_scene.cpp
    src/03_Swan/swan_assets.cpp
    src/03_Swan/swan_audio.cpp
    src/03_Swan/swan_camera.cpp
    src/03_Swan/swan_environment.cpp
    src/03_Swan/swan_horror.cpp
    src/03_Swan/swan_horror_render.cpp
    src/03_Swan/swan_interactions.cpp
    src/03_Swan/swan_particles.cpp
    src/03_Swan/vaccine_animation.cpp
    "${LAB}/src/glad.c")
target_compile_features(LostIsland PRIVATE cxx_std_17)
target_include_directories(LostIsland PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${LAB}/include" "${LAB}/External/include")
target_link_libraries(LostIsland PRIVATE "${LAB}/lib/assimp-vc143-mt.lib" "${LAB}/lib/glfw3.lib" opengl32)
set_property(TARGET LostIsland PROPERTY MSVC_RUNTIME_LIBRARY MultiThreadedDLL)
add_custom_command(TARGET LostIsland POST_BUILD
 COMMAND ${CMAKE_COMMAND} -E copy_if_different "${LAB}/x64/Debug/assimp-vc143-mt.dll" "$<TARGET_FILE_DIR:LostIsland>")
add_custom_target(run_game COMMAND "$<TARGET_FILE:LostIsland>" DEPENDS LostIsland WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")

