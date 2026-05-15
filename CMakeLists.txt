cmake_minimum_required(VERSION 4.0)
project(OOP_L6_URL)

set(CMAKE_CXX_STANDARD 20)

find_package(Catch2 3 REQUIRED)

file(GLOB_RECURSE SOURCES "./src/*.cpp" "./src/*.h")
list(FILTER SOURCES EXCLUDE REGEX ".*/test/.*")
add_library(lib_utils ${SOURCES})

add_executable(OOP_L6_URL main.cpp)
target_link_libraries(OOP_L6_URL PRIVATE lib_utils)

add_executable(ParserTest src/CHttpUrl/test/Test.cpp)
target_link_libraries(ParserTest PRIVATE lib_utils)
target_link_libraries(ParserTest PRIVATE Catch2::Catch2WithMain)

