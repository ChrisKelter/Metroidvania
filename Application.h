//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "Game.h"
#include "TextureManager.h"
#include "Tilemap.h"
#include "builder/EnemyBuilder.h"
#include "builder/PlayerBuilder.h"
#include "builder/TileBuilder.h"
#include "builder/MenuBuilder.h"
#include "components/components.h"
#include "ecs/ECS.h"
#include "statemachine/StateMachine.h"
#include "systems/AttackSystem.h"
#include "systems/BoundsSystem.h"
#include "systems/CameraSystem.h"
#include "systems/DebugRenderSystem.h"
#include "systems/HudSystem.h"
#include "systems/InputSystem.h"
#include "systems/PhysicsSystem.h"
#include "systems/PositionSystem.h"
#include "systems/RenderSystem.h"
#include "systems/RespawnSystem.h"
#include "systems/SpriteSystem.h"
#include "systems/StateSystem.h"
#include "systems/MenuSystem.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <memory>
#include <random>

class Application {
  public:
    void Run();
    Application();
  private:
    sf::RenderWindow window{};
    ecs::ECS ecs;
    std::shared_ptr<PositionSystem> positionSystem;
    std::shared_ptr<RenderSystem> renderSystem;
    std::shared_ptr<DebugRenderSystem> debugRenderSystem;
    std::shared_ptr<SpriteSystem> spriteSystem;
    std::shared_ptr<InputSystem> inputSystem;
    std::shared_ptr<PhysicsSystem> physicsSystem;
    std::shared_ptr<StateSystem> stateSystem;
    std::shared_ptr<CameraSystem> cameraSystem;
    std::shared_ptr<MenuSystem> menuSystem;
    std::shared_ptr<HudSystem> hudSystem;
    std::shared_ptr<RespawnSystem> respawnSystem;
    std::shared_ptr<BoundsSystem> boundsSystem;
    std::shared_ptr<AttackSystem> attackSystem;
    std::unique_ptr<Game> game;

};
