cmake_minimum_required(VERSION 4.0)
project(systemd-bot CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(DPP_BUILD_TEST OFF CACHE BOOL "" FORCE)

add_subdirectory(lib/dpp)
add_executable(systemd-bot src/main.cpp)

target_link_libraries(systemd-bot PRIVATE dpp)
target_include_directories(systemd-bot PRIVATE lib/dpp/include)
