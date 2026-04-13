cmake_minimum_required(VERSION 3.14)
project(CanPidSimulator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Define the Main Executable ---
add_executable(can_sim_app src/main.cpp)
target_include_directories(can_sim_app PRIVATE src)

# --- Fetch GTest (No shipping dependencies) ---
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.12.1
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- Define the Unit Tests ---
enable_testing()
add_executable(unit_tests tests/test_controller.cpp)
target_include_directories(unit_tests PRIVATE src)
# Statically link GTest
target_link_libraries(unit_tests PRIVATE gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)