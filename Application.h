//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "TextureManager.h"
#include "builder/EnemyBuilder.h"
#include "builder/PlayerBuilder.h"
#include "components/components.h"
#include "ecs/ECS.h"
#include "statemachine/StateMachine.h"
#include "systems/BounceSystem.h"
#include "systems/InputSystem.h"
#include "systems/PhysicsSystem.h"
#include "systems/PositionSystem.h"
#include "systems/RenderSystem.h"
#include "systems/SpriteSystem.h"
#include "systems/StateSystem.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include "Tilemap.h"
#include <iostream>
#include <memory>
#include <random>
#include "Tilemap2.h"
#include "builder/TileBuilder.h"

class Application {
  public:
    void Run();
    Application();
  private:
    sf::RenderWindow window{};
    ecs::ECS ecs;
    std::shared_ptr<PositionSystem> positionSystem;
    std::shared_ptr<BounceSystem> bounceSystem;
    std::shared_ptr<RenderSystem> renderSystem;
    std::shared_ptr<SpriteSystem> spriteSystem;
    std::shared_ptr<InputSystem> inputSystem;
    std::shared_ptr<PhysicsSystem> physicsSystem;
    std::shared_ptr<StateSystem> stateSystem;
    TextureManager textureManager{"../resources"};
    PlayerBuilder playerBuilder{ecs, textureManager};
    std::shared_ptr<Tilemap> tilemap;
    void createBall();
    void createBall(sf::Vector2f vector2);
    void createFloor();
    void createFloor(sf::Vector2f position);
    void createTilemap(int level);

    ecs::EntityId playerId;
    std::vector<ecs::EntityId> floorTiles{};
};
