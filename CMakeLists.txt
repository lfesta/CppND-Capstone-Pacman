cmake_minimum_required(VERSION 3.7)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-std=c++17)

set(CXX_FLAGS "-Wall")
set(CMAKE_CXX_FLAGS "${CXX_FLAGS}")

project(PacmanGame)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/")

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS} src)

add_executable(PacmanGame src/main.cpp src/game.cpp src/controller.cpp src/renderer.cpp src/pacman.cpp src/ghost.cpp src/astar.cpp src/route_planner.cpp src/route_model.cpp src/model.cpp src/threadpool.h src/text_renderer.cpp src/text_renderer.h)
string(STRIP ${SDL2_LIBRARIES} SDL2_LIBRARIES)
target_link_libraries(PacmanGame ${SDL2_LIBRARIES})
