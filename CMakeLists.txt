cmake_minimum_required(VERSION 3.16)
project(cpp_metroidvania)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# release as default release mode if unspecified otherwise
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif ()

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.x)

FetchContent_Declare(LDtkLoader
        GIT_REPOSITORY https://github.com/Madour/LDtkLoader.git
        GIT_TAG 1.2.1)

FetchContent_Declare(toml11
        GIT_REPOSITORY https://github.com/ToruNiina/toml11.git
        GIT_TAG v3.7.1)

FetchContent_MakeAvailable(SFML LDtkLoader toml11)

set(SOURCE_FILES main.cpp
        ecs/ECS.h ecs/ECS.ipp ecs/ECS.cpp

        components/components.h
        components/Persistable.h
        components/AnimatedSprite.cpp components/AnimatedSprite.h
        components/MenuComponent.cpp components/MenuComponent.h
        components/HealthBar.cpp components/HealthBar.h
        components/ActionState.cpp components/ActionState.h
        components/AnimatedSprite.cpp components/AnimatedSprite.h
        components/InventoryWindow.cpp components/InventoryWindow.h
        components/Minimap.h components/Minimap.cpp
        components/Worldmap.h components/Worldmap.cpp
        components/HealthBar.cpp components/HealthBar.h
        components/Item.cpp components/Item.h
        components/MenuComponent.cpp components/MenuComponent.h

        systems/AttackSystem.cpp systems/AttackSystem.h
        systems/BoundsSystem.cpp systems/BoundsSystem.h
        systems/CameraSystem.h systems/CameraSystem.cpp
        systems/DebugRenderSystem.cpp systems/DebugRenderSystem.h
        systems/EntityInteractionSystem.cpp systems/EntityInteractionSystem.h
        systems/HudSystem.cpp systems/HudSystem.h
        systems/InputSystem.cpp systems/InputSystem.h
        systems/MenuSystem.cpp systems/MenuSystem.h
        systems/PhysicsSystem.cpp systems/PhysicsSystem.h
        systems/PersistenceSystem.cpp systems/PersistenceSystem.h
        systems/PositionSystem.cpp systems/PositionSystem.h
        systems/ProjectileSystem.cpp systems/ProjectileSystem.h
        systems/RenderSystem.cpp systems/RenderSystem.h
        systems/RespawnSystem.cpp systems/RespawnSystem.h
        systems/SoundSystem.cpp systems/SoundSystem.h
        systems/SpriteSystem.cpp systems/SpriteSystem.h
        systems/StateSystem.cpp systems/StateSystem.h
        systems/MinimapSystem.h systems/MinimapSystem.cpp
        builder/MinimapBuilder.h builder/MinimapBuilder.cpp
        systems/WorldmapSystem.h systems/WorldmapSystem.cpp
        builder/WorldmapBuilder.h builder/WorldmapBuilder.cpp
        statemachine/EnemyStates.h statemachine/MeleeEnemy.cpp statemachine/RangedEnemy.cpp

        builder/Builder.cpp builder/Builder.h
        builder/EnemyBuilder.cpp builder/EnemyBuilder.h
        builder/EntityBuilder.cpp builder/EntityBuilder.h
        builder/HudBuilder.cpp builder/HudBuilder.h
        builder/MenuBuilder.cpp builder/MenuBuilder.h
        builder/PlayerBuilder.cpp builder/PlayerBuilder.h
        builder/ProjectileBuilder.cpp builder/ProjectileBuilder.h
        builder/TileBuilder.cpp builder/TileBuilder.h

        manager/MusicManager.cpp manager/MusicManager.h
        manager/SoundManager.cpp manager/SoundManager.h
        manager/TextureManager.cpp manager/TextureManager.h

        statemachine/StateMachine.h
        statemachine/EnemyStates.h
        statemachine/MeleeEnemy.cpp
        statemachine/RangedEnemy.cpp
        statemachine/BossEnemy.cpp

        MathUtil.h
        SerializationUtil.h serializable.h

        Application.cpp Application.h
        Tilemap.cpp Tilemap.h
        Game.cpp Game.h)

add_executable(cpp_metroidvania ${SOURCE_FILES})

target_link_libraries(cpp_metroidvania PRIVATE
        sfml-graphics sfml-window sfml-system sfml-audio
        LDtkLoader
        toml11::toml11)


# needed for dlls on windows
if (WIN32 AND BUILD_SHARED_LIBS)
  add_custom_command(TARGET cpp_metroidvania POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_RUNTIME_DLLS:cpp_metroidvania> $<TARGET_FILE_DIR:cpp_metroidvania> COMMAND_EXPAND_LISTS)
endif ()


# copy resources to build directory every time
add_custom_target(copy_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${PROJECT_SOURCE_DIR}/resources
        ${PROJECT_BINARY_DIR}/resources
        COMMENT "Copying resources into binary directory")

add_dependencies(cpp_metroidvania copy_resources)

set_property(TARGET cpp_metroidvania PROPERTY COMPILE_WARNING_AS_ERROR ON)

if (MSVC)
  add_compile_options(/W4)
else ()
  add_compile_options(-Wall -Wextra -pedantic)
endif ()

