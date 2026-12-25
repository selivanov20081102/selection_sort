cmake_minimum_required(VERSION 3.14)
project(selection_sort LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Флаг -O0 нужен намеренно: с оптимизацией компилятор может заменить хвостовую рекурсию
# в sort_from циклом, и замеры перестали бы показывать рекурсивное решение.
set(WARNINGS -Wall -Wextra -Wpedantic -Werror -O0)

add_library(sorting_lib STATIC
    src/selection_sort.cpp
    src/array_io.cpp
    src/benchmark.cpp)
target_include_directories(sorting_lib PUBLIC include)
target_compile_options(sorting_lib PRIVATE ${WARNINGS})

add_executable(selection_sort src/main.cpp)
target_link_libraries(selection_sort PRIVATE sorting_lib)
target_compile_options(selection_sort PRIVATE ${WARNINGS})

enable_testing()
add_executable(selection_sort_tests tests/manual_tests.cpp)
target_link_libraries(selection_sort_tests PRIVATE sorting_lib)
target_compile_options(selection_sort_tests PRIVATE ${WARNINGS})
add_test(NAME selection_sort_tests COMMAND selection_sort_tests)
