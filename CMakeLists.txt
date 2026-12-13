cmake_minimum_required(VERSION 3.14)
project(mp2_lab_list LANGUAGES CXX)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Принудительно включаем UTF-8 для MSVC (чтобы не было кракозябр)
if(MSVC)
    add_compile_options(/utf-8)
endif()

# --- 1. Подключение GoogleTest ---
include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
FetchContent_MakeAvailable(googletest)

# --- 2. Основное приложение (Console App) ---
add_executable(list_app src/main.cpp)
target_include_directories(list_app PRIVATE include)

# --- 3. Тесты (GTest) ---
enable_testing()
include(GoogleTest)

add_executable(unit_tests test/test_list.cpp)
target_include_directories(unit_tests PRIVATE include)
target_link_libraries(unit_tests PRIVATE GTest::gtest_main)

gtest_discover_tests(unit_tests)