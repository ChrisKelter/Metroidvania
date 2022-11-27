//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "TextureManager.h"
#include "builder/PlayerBuilder.h"
#include "components/components.h"
#include "ecs/ECS.h"
#include "systems/BounceSystem.h"
#include "systems/CollisionSystem.h"
#include "systems/InputSystem.h"
#include "systems/PhysicsSystem.h"
#include "systems/PositionSystem.h"
#include "systems/RenderSystem.h"
#include "systems/SpriteSystem.h"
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
    std::shared_ptr<BounceSystem> bounceSystem;
    std::shared_ptr<RenderSystem> renderSystem;
    std::shared_ptr<SpriteSystem> spriteSystem;
    std::shared_ptr<InputSystem> inputSystem;
    std::shared_ptr<CollisionSystem> collisionSystem;
    std::shared_ptr<PhysicsSystem> physicsSystem;
    TextureManager textureManager{"../resources/graphics"};
    PlayerBuilder playerBuilder{ecs, textureManager};
    void createBall();
    void createBall(sf::Vector2f vector2);
    void createFloor();
    void createFloor(sf::Vector2f position);

    unsigned long playerId;
    std::vector<ecs::EntityId> floorTiles{};

};

