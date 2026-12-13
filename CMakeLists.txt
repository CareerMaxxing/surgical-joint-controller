# CMakeLists.txt - tells CMake how to build the project.
# CMake turns this into build instructions for the compiler (gcc).
# You add to it each time you create a new .c file or test file.

cmake_minimum_required(VERSION 3.16)
project(surgical_joint_controller C)

# Use the C11 version of the C language, and insist on it.
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Strict warnings, and any warning stops the build (-Werror).
# The compiler acts as a first reviewer: many C bugs show up as warnings.
add_compile_options(-Wall -Wextra -Werror -pedantic)

# Unity, the C unit-test framework. CMake downloads it into build/_deps
# on the first build, pinned to a released version so every build is the same.
include(FetchContent)
FetchContent_Declare(
  unity
  GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
  GIT_TAG        v2.6.1
)
FetchContent_MakeAvailable(unity)
# Unity leaves out double-precision asserts by default; the controller uses
# double, so switch them on (PUBLIC passes the setting on to every test).
target_compile_definitions(unity PUBLIC UNITY_INCLUDE_DOUBLE)

# The controller code, built as a library so the tests (and, in stage 4,
# Python) can use it. Add each new src/*.c file to this list.
add_library(controller src/clamp.c)
target_include_directories(controller PUBLIC src)

enable_testing()

# One test program per test file: build it, link it to the controller
# and Unity, and register it so `ctest` runs it.
add_executable(test_clamp test/test_clamp.c)
target_link_libraries(test_clamp controller unity)
add_test(NAME clamp COMMAND test_clamp)
