project(gameObjects)

add_library(gameObjects
    player.cpp player.h
)

target_include_directories(gameObjects PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(gameObjects PUBLIC graphics utilities)