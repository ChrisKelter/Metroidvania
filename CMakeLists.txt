cmake_minimum_required(VERSION 3.18)
project(cpp_metroidvania)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_BUILD_TYPE Release)
add_compile_options(-Wall -Wextra -Werror)

find_package(SFML 2.5
        COMPONENTS
        system window graphics audio
        REQUIRED)

add_executable(cpp_metroidvania main.cpp)

target_link_libraries(cpp_metroidvania sfml-graphics sfml-window sfml-system sfml-audio)
