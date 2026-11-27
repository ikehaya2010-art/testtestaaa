cmake_minimum_required(VERSION 3.20)
project(GrandTerrainLeviLamina VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(grand_terrain_core
    src/noise.cpp
    src/terrain.cpp
)
target_include_directories(grand_terrain_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(grand_terrain_preview src/main.cpp)
target_link_libraries(grand_terrain_preview PRIVATE grand_terrain_core)

enable_testing()
add_executable(core_tests tests/core_tests.cpp)
target_link_libraries(core_tests PRIVATE grand_terrain_core)
add_test(NAME core_tests COMMAND core_tests)

