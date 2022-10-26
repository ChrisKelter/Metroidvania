//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "components/components.h"
#include "ecs/ECS.h"
#include "systems/BounceSystem.h"
#include "systems/PositionSystem.h"
#include "systems/RenderSystem.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>
#include <random>
#include <memory>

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
    void createBall();
    void createBall(sf::Vector2f vector2);
};

