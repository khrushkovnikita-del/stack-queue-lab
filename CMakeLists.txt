cmake_minimum_required(VERSION 3.14)
project(StackQueueLab)

set(CMAKE_CXX_STANDARD 17)

# Подключаем папку gtest как подпроект (там есть свой CMakeLists.txt)
add_subdirectory(gtest)

# Говорим компилятору искать заголовки прямо в папке gtest
include_directories(gtest) 

# Создаем исполняемый файл
add_executable(test_runner test_main.cpp test_tasks.cpp)

# Линкуем только gtest (без gtest_main)
target_link_libraries(test_runner gtest)

enable_testing()
add_test(NAME AllTests COMMAND test_runner)