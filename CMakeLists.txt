cmake_minimum_required(VERSION 3.16)
project(cpp_metroidvania)
include(ExternalProject)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# copy resources to build dir
file(COPY resources DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")

# release as default release mode if unspecified otherwise
if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif ()

#set(EXT ${CMAKE_BINARY_DIR}/ext)
#ExternalProject_Add(LDtkLoader
#        GIT_REPOSITORY https://github.com/Madour/LDtkLoader
#        CMAKE_ARGS -DCMAKE_INSTALL_PREFIX=${EXT}
#        BUILD_BYPRODUCTS ${EXT}/lib/libLDtkLoader.a
#        )
#add_library(LDtkLoader_lib INTERFACE)
#target_link_libraries(LDtkLoader_lib INTERFACE ${EXT}/lib/libLDtkLoader.a)
#target_include_directories(LDtkLoader_lib INTERFACE ${EXT}/include)


include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.x)
FetchContent_MakeAvailable(SFML)

FetchContent_Declare(LDtkLoader
        GIT_REPOSITORY https://github.com/Madour/LDtkLoader.git
        GIT_TAG 1.2.1
)

FetchContent_Declare(toml11
        GIT_REPOSITORY https://github.com/ToruNiina/toml11.git
        GIT_TAG v3.7.1
)

FetchContent_MakeAvailable(SFML LDtkLoader toml11)


# include toml11 from submodule
#add_subdirectory(include/toml11)

set(SOURCE_FILES main.cpp
        ecs/ECS.h ecs/ECS.ipp ecs/ECS.cpp
        components/components.h
        components/AnimatedSprite.cpp components/AnimatedSprite.h
        components/MenuComponent.cpp components/MenuComponent.h
        components/InventoryWindow.cpp components/InventoryWindow.h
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

add_executable(cpp_metroidvania ${SOURCE_FILES})


# needed for dlls on windows
if (WIN32 AND BUILD_SHARED_LIBS)
  add_custom_command(TARGET cpp_metroidvania POST_BUILD
          COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_RUNTIME_DLLS:cpp_metroidvania> $<TARGET_FILE_DIR:cpp_metroidvania> COMMAND_EXPAND_LISTS)
endif ()


add_dependencies(cpp_metroidvania LDtkLoader)

target_link_libraries(cpp_metroidvania PRIVATE
        sfml-graphics sfml-window sfml-system sfml-audio
        LDtkLoader
        toml11::toml11)

#set compiler flags generically
set_property(TARGET cpp_metroidvania PROPERTY COMPILE_WARNING_AS_ERROR ON)

if (MSVC)
  add_compile_options(/W4)
else ()
  add_compile_options(-Wall -Wextra -pedantic)
endif ()

