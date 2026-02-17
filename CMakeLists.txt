cmake_minimum_required(VERSION 3.20)
project(
  FrameWeaver
  VERSION 0.1.0
  LANGUAGES CXX)

# --- Options ---
option(FW_ENABLE_TESTS "Build tests" ON)
option(FW_ENABLE_BENCH "Build benchmarks" OFF)
option(FW_ENABLE_TSAN "Enable Thread Sanitizer" ON)
option(FW_ENABLE_ASAN "Enable Address Sanitizer" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /WX)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# --- Sanitizers ---
if(FW_ENABLE_TSAN)
  add_compile_options(-fsanitize=thread)
  add_link_options(-fsanitize=thread)
  message(STATUS "ThreadSanitizer ENABLED")
elseif(FW_ENABLE_ASAN)
  add_compile_options(-fsanitize=address -fsanitize=undefined)
  add_link_options(-fsanitize=address -fsanitize=undefined)
  message(STATUS "AddressSanitizer ENABLED")
endif()

# --- Dependencies (FetchContent) ---
include(FetchContent)

if(FW_ENABLE_TESTS)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/heads/main.zip)
  set(gtest_force_shared_crt
      ON
      CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()

if(FW_ENABLE_BENCH)
  FetchContent_Declare(
    googlebenchmark
    URL https://github.com/google/benchmark/archive/refs/heads/main.zip)
  FetchContent_MakeAvailable(googlebenchmark)
endif()

# --- Subdirectories ---
add_subdirectory(libs/threadpool)
add_subdirectory(examples)

if(FW_ENABLE_TESTS)
  add_subdirectory(tests)
endif()

if(FW_ENABLE_BENCH)
  add_subdirectory(bench)
endif()
