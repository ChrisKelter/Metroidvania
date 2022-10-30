cmake_minimum_required(VERSION 3.18)
project(cpp_metroidvania)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# release as default release mode if unspecified otherwise
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif ()

add_compile_options(-Wall -Wextra -Werror -O3)
find_package(SFML 2.5
        COMPONENTS
        system window graphics audio
        REQUIRED)

add_executable(cpp_metroidvania main.cpp
        ecs/ECS.h ecs/ECS.ipp
        components/components.h
        systems/PositionSystem.cpp systems/PositionSystem.h ecs/ECS.cpp systems/BounceSystem.cpp systems/BounceSystem.h systems/RenderSystem.cpp systems/RenderSystem.h Application.cpp Application.h systems/SpriteSystem.cpp systems/SpriteSystem.h)

target_link_libraries(cpp_metroidvania sfml-graphics sfml-window sfml-system sfml-audio)
