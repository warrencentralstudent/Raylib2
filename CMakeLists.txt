cmake_minimum_required(VERSION 3.26)
project(DungeonScreen)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG master
)
FetchContent_MakeAvailable(raylib)

add_executable(DungeonScreen main.cpp)
target_link_libraries(DungeonScreen raylib)