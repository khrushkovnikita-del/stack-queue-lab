cmake_minimum_required(VERSION 3.14)
project(mp2_lab3_translator LANGUAGES CXX)
# Принудительно включаем UTF-8 для MSVC (Visual Studio)
if(MSVC)
    add_compile_options(/utf-8)
endif()

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- 1. Подключение GoogleTest ---
include(FetchContent)

# Важно для Windows, чтобы GTest использовал ту же среду выполнения (CRT), что и твой проект
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0 # Стабильная версия
)
FetchContent_MakeAvailable(googletest)
# --------------------------------

# --- 2. Основное приложение (Console App) ---
add_executable(translator_app src/Main.cpp)

# Указываем, где искать заголовочные файлы (Stack.h и Translator.h)
target_include_directories(translator_app PRIVATE include)

# --- 3. Тесты (GTest) ---
# Включаем тестирование в проекте
enable_testing()
include(GoogleTest)

# Собираем тестовый файл
add_executable(unit_tests test/test_translator.cpp)

# Тестам тоже нужен доступ к заголовкам
target_include_directories(unit_tests PRIVATE include)

# Привязываем GTest к нашим тестам
target_link_libraries(unit_tests PRIVATE GTest::gtest_main)

# Автоматически регистрируем тесты, чтобы их можно было запускать через ctest
gtest_discover_tests(unit_tests)