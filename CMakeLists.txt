cmake_minimum_required(VERSION 3.14)
project(dungeon_editor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Sources
add_subdirectory(src)

# Enable tests and fetch GTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# For Windows: prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Tests
add_executable(tests
  testcases/test_npc.cpp
  testcases/test_factory.cpp
  testcases/test_battle.cpp
  testcases/test_editor.cpp
)

target_include_directories(tests PRIVATE include)
target_link_libraries(tests PRIVATE gtest_main dungeon_core)

# Register tests
include(GoogleTest)
gtest_discover_tests(tests)
