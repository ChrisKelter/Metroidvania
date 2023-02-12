//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "Game.h"
#include "Tilemap.h"
#include "builder/EnemyBuilder.h"
#include "builder/MenuBuilder.h"
#include "builder/PlayerBuilder.h"
#include "builder/TileBuilder.h"
#include "builder/MinimapBuilder.h"
#include "components/Persistable.h"
#include "components/components.h"
#include "ecs/ECS.h"
#include "manager/TextureManager.h"
#include "statemachine/StateMachine.h"
#include "systems/AttackSystem.h"
#include "systems/BoundsSystem.h"
#include "systems/CameraSystem.h"
#include "systems/DebugRenderSystem.h"
#include "systems/HudSystem.h"
#include "systems/InputSystem.h"
#include "systems/MenuSystem.h"
#include "systems/PhysicsSystem.h"
#include "systems/PositionSystem.h"
#include "systems/RenderSystem.h"
#include "systems/RespawnSystem.h"
#include "systems/SpriteSystem.h"
#include "systems/StateSystem.h"
#include "systems/MinimapSystem.h"
#include "systems/WorldmapSystem.h"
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
    std::unique_ptr<Game> game;
};
