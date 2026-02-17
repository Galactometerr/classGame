project(world)

add_library(world
    world.cpp world.h
        tileMap.cpp
        tileMap.h
        camera.cpp
        camera.h
        game_object.cpp
        game_object.h
        action.cpp
        action.h
        fsm.cpp
        fsm.h
)

target_include_directories(world PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(world PUBLIC SDL3::SDL3 graphics utilities)