cmake_minimum_required(VERSION 3.10)
project(InterfaceLabProject)

# Стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Підключення Google Test ---
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# Налаштування для Windows (MSVC)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# --- Спільна бібліотека (ваші класи) ---
# Створюємо інтерфейсну бібліотеку, щоб підключити classes.h до обох додатків
add_library(ProjectClasses INTERFACE)
target_include_directories(ProjectClasses INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# --- 1. ОСНОВНИЙ ДОДАТОК (Запуск програми) ---
add_executable(main_app main.cpp)
target_link_libraries(main_app ProjectClasses)

# --- 2. ТЕСТОВИЙ ДОДАТОК (Запуск тестів) ---
add_executable(UnitTest UnitTest.cpp)
# Підключаємо GTest::gtest_main, щоб не писати main() у файлі тестів
target_link_libraries(UnitTest ProjectClasses GTest::gtest_main)

# --- Налаштування CTest ---
enable_testing()
include(GoogleTest)
gtest_discover_tests(UnitTest)