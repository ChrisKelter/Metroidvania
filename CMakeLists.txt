cmake_minimum_required(VERSION 3.16)
project(cpp_metroidvania)
include(ExternalProject)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(EXTERNAL_INSTALL_LOCATION ${CMAKE_BINARY_DIR}/external)

# release as default release mode if unspecified otherwise
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif ()

ExternalProject_Add(LDtkLoader
    GIT_REPOSITORY https://github.com/Madour/LDtkLoader
    CMAKE_ARGS -DCMAKE_INSTALL_PREFIX=${EXTERNAL_INSTALL_LOCATION}
)

include_directories(${EXTERNAL_INSTALL_LOCATION}/include)
link_directories(${EXTERNAL_INSTALL_LOCATION}/lib)


add_compile_options(-Wall -Wextra -Werror -O3)
find_package(SFML 2.5
        COMPONENTS
        system window graphics audio
        REQUIRED)


add_executable(cpp_metroidvania main.cpp
        ecs/ECS.h ecs/ECS.ipp ecs/ECS.cpp
        components/components.h
        components/AnimatedSprite.cpp components/AnimatedSprite.h
        systems/PositionSystem.cpp systems/PositionSystem.h
        systems/BounceSystem.cpp systems/BounceSystem.h
        systems/RenderSystem.cpp systems/RenderSystem.h
        Application.cpp Application.h
        systems/InputSystem.cpp systems/InputSystem.h
        Util.cpp Util.h
        systems/SpriteSystem.cpp systems/SpriteSystem.h
        systems/PhysicsSystem.cpp systems/PhysicsSystem.h
        TextureManager.cpp TextureManager.h
        builder/Builder.cpp builder/Builder.h
        builder/PlayerBuilder.cpp builder/PlayerBuilder.h
        statemachine/StateMachine.h
        systems/StateSystem.cpp systems/StateSystem.h
        statemachine/EnemyStates.cpp statemachine/EnemyStates.h MathUtil.h
        builder/EnemyBuilder.cpp builder/EnemyBuilder.h
        Tilemap.cpp Tilemap.h
        Tilemap2.cpp Tilemap2.h
        builder/TileBuilder.cpp builder/TileBuilder.h)

add_dependencies(cpp_metroidvania LDtkLoader)

target_link_libraries(cpp_metroidvania sfml-graphics sfml-window sfml-system sfml-audio
        ${EXTERNAL_INSTALL_LOCATION}/lib/libLDtkLoader.a)
