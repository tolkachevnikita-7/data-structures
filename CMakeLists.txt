cmake_minimum_required(VERSION 3.14)
project(mp2_List)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GTEST_URL "https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip")
include(FetchContent)
FetchContent_Declare(
  googletest
  URL ${GTEST_URL}
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(include)

set(HEADERS
    include/List.h)

add_executable(list
    main_test/main.cpp
    ${HEADERS}
)

# 4. Исполняемый файл с тестами
add_executable(list_tests
    main_test/list_test.cpp
    ${HEADERS}
)

# 5. Линкуем тесты с Google Test
target_link_libraries(list_tests PRIVATE gtest gtest_main)

# 6. Включаем CTest для запуска тестов
enable_testing()
add_test(NAME AllTranslatorTests COMMAND list_tests)
