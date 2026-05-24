cmake_minimum_required(VERSION 3.16)

project(StringSortHomework)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(sort_results
  src/main.cpp
  src/StringGenerator.cpp
  src/StringSorts.cpp
  src/StringSortTester.cpp
)

target_include_directories(sort_results PRIVATE
  src
)

if (MSVC)
  target_compile_options(sort_results PRIVATE /W4)
else()
  target_compile_options(sort_results PRIVATE -Wall -Wextra -pedantic)
endif()
