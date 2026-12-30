cmake_minimum_required(VERSION 3.25...4.3)
project(Grainfall LANGUAGES C CXX)

option(GRAINFALL_ASAN "Build with AddressSanitizer" OFF)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)  # dự án không dùng C++ modules
if(GRAINFALL_ASAN)
    # MSVC không cho dùng ASan cùng với kiểm tra runtime /RTC1 của bản Debug.
    set(CMAKE_MSVC_RUNTIME_CHECKS "")
endif()

# --- Thư viện ngoài, ghim phiên bản cụ thể ------------------------------------
include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        6.2
    GIT_SHALLOW    TRUE
    SYSTEM)
FetchContent_Declare(doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG        v2.5.3
    GIT_SHALLOW    TRUE
    SYSTEM)
FetchContent_MakeAvailable(raylib doctest)

# --- Cờ biên dịch chung cho code của dự án (không áp dụng cho thư viện ngoài) --
add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_20)
if(MSVC)
    target_compile_options(project_options INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(project_options INTERFACE -Wall -Wextra)
endif()

if(GRAINFALL_ASAN)
    if(MSVC)
        target_compile_options(project_options INTERFACE /fsanitize=address)
        target_link_options(project_options INTERFACE /INCREMENTAL:NO)
    else()
        target_compile_options(project_options INTERFACE
            -fsanitize=address -fno-omit-frame-pointer)
        target_link_options(project_options INTERFACE -fsanitize=address)
    endif()
endif()

# --- Phần mô phỏng: không phụ thuộc raylib ------------------------------------
add_library(sim STATIC
    src/sim/World.cpp)
target_include_directories(sim PUBLIC src)
target_link_libraries(sim PUBLIC project_options)

# --- Game ---------------------------------------------------------------------
add_executable(grainfall
    src/app/Input.cpp
    src/app/Renderer.cpp
    src/app/main.cpp)
target_link_libraries(grainfall PRIVATE sim raylib)

# --- Test ---------------------------------------------------------------------
enable_testing()
add_executable(sim_tests
    tests/main.cpp
    tests/ActivityMapTests.cpp
    tests/RngTests.cpp
    tests/StepTimerTests.cpp
    tests/WorldTests.cpp)
target_link_libraries(sim_tests PRIVATE sim doctest::doctest)
add_test(NAME sim_tests COMMAND sim_tests)

# --- Đo hiệu năng --------------------------------------------------------------
add_executable(sim_bench bench/main.cpp)
target_link_libraries(sim_bench PRIVATE sim)

# --- DLL runtime của ASan (chỉ cần với MSVC) ----------------------------------
if(GRAINFALL_ASAN AND MSVC)
    # Windows chỉ tìm thấy DLL này nếu nó nằm cạnh file exe hoặc trong PATH.
    cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH compiler_dir)
    add_custom_target(asan_runtime
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:sim_tests>
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${compiler_dir}/clang_rt.asan_dynamic-x86_64.dll
            $<TARGET_FILE_DIR:sim_tests>
        VERBATIM)
    add_dependencies(sim_tests asan_runtime)
    add_dependencies(grainfall asan_runtime)
    add_dependencies(sim_bench asan_runtime)
endif()
