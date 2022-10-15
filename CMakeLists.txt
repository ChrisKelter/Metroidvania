cmake_minimum_required(VERSION 3.18)
project(cpp_metroidvania)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_BUILD_TYPE Release)
add_compile_options(-Wall -Wextra -Werror)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

add_executable(cpp_metroidvania main.cpp)

target_link_libraries(cpp_metroidvania ${SDL2_LIBRARIES})
