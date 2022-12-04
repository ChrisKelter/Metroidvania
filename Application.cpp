//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
Application::Application()
{
    window.create(sf::VideoMode(1000, 600), "SFML Game!");
    window.setFramerateLimit(90);
    //window.setVerticalSyncEnabled(true);
    window.setActive(true);

    sf::View gameView{{0,0}, {static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)}};
    window.setView(gameView);

    // TODO: remove? sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);

    ecs.registerComponent<Position>();
    ecs.registerComponent<Velocity>();
    ecs.registerComponent<Drawable>();
    ecs.registerComponent<Collider>();
    ecs.registerComponent<AnimatedSprite>();
    ecs.registerComponent<Action>();
    ecs.registerComponent<Physics>();
    ecs.registerComponent<CollisionState>();
    ecs.registerComponent<StateMachine>();
    ecs.registerComponent<Patrol>();
    ecs.registerComponent<Attack>();
    ecs.registerComponent<Chase>();
    ecs.registerComponent<Health>();
    ecs.registerComponent<RespawnPoint>();
    ecs.registerComponent<std::shared_ptr<HudElement>>();

    physicsSystem = ecs.createSystem<PhysicsSystem, Velocity, Physics, Action, CollisionState>();
    cameraSystem = ecs.createSystem<CameraSystem, Collider>();

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity, Action, Collider, CollisionState>();
    spriteSystem = ecs.createSystem<SpriteSystem, AnimatedSprite, Action>();
    renderSystem = ecs.createSystem<RenderSystem, Drawable, Position>();

    inputSystem = ecs.createSystem<InputSystem, Velocity, Action, Physics, CollisionState, AnimatedSprite>();

    stateSystem = ecs.createSystem<StateSystem, StateMachine>();
    stateSystem->setEcs(&ecs);
    hudSystem = ecs.createSystem<HudSystem, std::shared_ptr<HudElement>>();
    hudSystem->setEcs(&ecs);

    respawnSystem = ecs.createSystem<RespawnSystem, Health, RespawnPoint, Position>();
    boundsSystem = ecs.createSystem<BoundsSystem, Position, Health>();
    game = std::make_unique<Game>(ecs);
}

void Application::Run()
{

    // create a view
    //sf::View view({0, 0, 500, 300});

    sf::Clock clock;
    sf::Time lastUpdate{};
    while (window.isOpen()) {
        auto dt = clock.restart();
        // std::cout << "FPS " << 1.0f / dt.asSeconds() << std::endl;
        inputSystem->update(window, game->getPlayer());
        physicsSystem->update(dt);
        stateSystem->update(dt);
        respawnSystem->update();
        positionSystem->update(dt, game->getColliders());
        boundsSystem->update(window);
        cameraSystem->update(game->getPlayer(), game->getLevelSize(), window);
        spriteSystem->update(dt);
        hudSystem->update();

        window.clear();
        renderSystem->update(window);
        hudSystem->render(window);
        window.display();
    }
}
