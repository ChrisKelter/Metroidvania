cmake_minimum_required(VERSION 3.16)
project(cpp_metroidvania)
include(ExternalProject)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(EXTERNAL_INSTALL_LOCATION ${CMAKE_BINARY_DIR}/external)
# copy resources to build dir
file(COPY resources DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

# release as default release mode if unspecified otherwise
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif ()

ExternalProject_Add(LDtkLoader
    GIT_REPOSITORY https://github.com/Madour/LDtkLoader
    CMAKE_ARGS -DCMAKE_INSTALL_PREFIX=${EXTERNAL_INSTALL_LOCATION}
    BUILD_BYPRODUCTS ${EXTERNAL_INSTALL_LOCATION}/lib/libLDtkLoader.a
)
add_library(LDtkLoader_lib INTERFACE)
target_link_libraries(LDtkLoader_lib INTERFACE ${EXTERNAL_INSTALL_LOCATION}/lib/libLDtkLoader.a)
target_include_directories(LDtkLoader_lib INTERFACE ${EXTERNAL_INSTALL_LOCATION}/include)

add_compile_options(-Wall -Wextra -Werror -O3)


# add SFML for windows
IF (WIN32)
  set(SFML_STATIC_LIBRARIES TRUE)
  set(SFML_DIR "${CMAKE_SOURCE_DIR}/include/SFML-2.5.1/lib/cmake/SFML")
  set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake_modules")
  add_compile_options(-static -static-libstdc++)
  find_package(SFML 2.5.1
          COMPONENTS
          system window graphics audio
          REQUIRED)
# include SFML for mac and linux
else()
  find_package(SFML 2.5
          COMPONENTS
          system window graphics audio
          REQUIRED)
endif()

# include toml11 from submodule
add_subdirectory(include/toml11)

add_executable(cpp_metroidvania main.cpp
        ecs/ECS.h ecs/ECS.ipp ecs/ECS.cpp
        components/components.h
        components/AnimatedSprite.cpp components/AnimatedSprite.h
        components/MenuComponent.cpp components/MenuComponent.h
        components/InventoryWindow.cpp components/InventoryWindow.h
        components/Minimap.h components/Minimap.cpp
        systems/PositionSystem.cpp systems/PositionSystem.h
        systems/RenderSystem.cpp systems/RenderSystem.h
        Application.cpp Application.h
        systems/InputSystem.cpp systems/InputSystem.h
        systems/SpriteSystem.cpp systems/SpriteSystem.h
        systems/PhysicsSystem.cpp systems/PhysicsSystem.h
        systems/MenuSystem.cpp systems/MenuSystem.h
        TextureManager.cpp TextureManager.h
        builder/Builder.cpp builder/Builder.h
        builder/PlayerBuilder.cpp builder/PlayerBuilder.h
        builder/MenuBuilder.cpp builder/MenuBuilder.h
        statemachine/StateMachine.h
        systems/StateSystem.cpp systems/StateSystem.h
        systems/MinimapSystem.h systems/MinimapSystem.cpp
        builder/MinimapBuilder.h builder/MinimapBuilder.cpp
        statemachine/EnemyStates.h statemachine/MeleeEnemy.cpp statemachine/RangedEnemy.cpp
        MathUtil.h
        builder/EnemyBuilder.cpp builder/EnemyBuilder.h
        Tilemap.cpp Tilemap.h
        builder/TileBuilder.cpp builder/TileBuilder.h
        Game.cpp Game.h
        systems/CameraSystem.h systems/CameraSystem.cpp
        systems/HudSystem.cpp systems/HudSystem.h
        components/HealthBar.cpp components/HealthBar.h
        builder/HudBuilder.cpp builder/HudBuilder.h
        systems/RespawnSystem.cpp systems/RespawnSystem.h
        systems/BoundsSystem.cpp systems/BoundsSystem.h
        systems/AttackSystem.cpp systems/AttackSystem.h
        systems/DebugRenderSystem.cpp systems/DebugRenderSystem.h
        builder/ProjectileBuilder.cpp builder/ProjectileBuilder.h
        systems/ProjectileSystem.cpp systems/ProjectileSystem.h
        SerializationUtil.h serializable.h
        systems/PersistenceSystem.cpp systems/PersistenceSystem.h
        components/Persistable.h
        builder/EntityBuilder.cpp builder/EntityBuilder.h
        systems/EntityCollisionSystem.cpp systems/EntityCollisionSystem.h
        components/ActionState.cpp components/ActionState.h)


add_dependencies(cpp_metroidvania LDtkLoader)

target_link_libraries(cpp_metroidvania PRIVATE sfml-graphics sfml-window sfml-system sfml-audio LDtkLoader_lib toml11::toml11)

# right now not needed
#if(SFML_FOUND)
#  include_directories(${SFML_INCLUDE_DIR})
#  target_link_libraries(${PROJECT_NAME} ${SFML_LIBRARIES} ${SFML_DEPENDENCIES})
#endif()
