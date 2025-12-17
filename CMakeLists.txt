cmake_minimum_required(VERSION 3.14)
project(battle_simulation)
set(CMAKE_CXX_STANDARD 17)
if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
endif()

add_library(npc_lib src/npc.cpp)
target_include_directories(npc_lib PUBLIC src)

find_package(Threads REQUIRED)
add_executable(simulation src/main.cpp)
target_link_libraries(simulation PRIVATE npc_lib Threads::Threads)

enable_testing()
include(FetchContent)
set(gtest_force_shared_crt ON)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
)
FetchContent_MakeAvailable(googletest)
add_executable(tests tests/test_editor.cpp src/editor.cpp)
target_link_libraries(tests PRIVATE npc_lib GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(tests)