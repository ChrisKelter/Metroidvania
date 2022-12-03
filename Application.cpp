//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
Application::Application()
{
    window.create(sf::VideoMode(500, 800), "SFML Game!");
    window.setFramerateLimit(90);
    window.setVerticalSyncEnabled(true);
    window.setActive(true);

    //sf::View gameView{{0,0}, {static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)}};
    //window.setView(gameView);

    //sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);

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

    physicsSystem = ecs.createSystem<PhysicsSystem, Velocity, Physics, Action, CollisionState>();
    cameraSystem = ecs.createSystem<CameraSystem, Collider>();

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity, Action, Collider, CollisionState>();
    bounceSystem = ecs.createSystem<BounceSystem, Position, Velocity, Collider>();
    spriteSystem = ecs.createSystem<SpriteSystem, AnimatedSprite, Action>();
    bounceSystem->Init();
    bounceSystem->SetBounds(sf::FloatRect(0, 0, (float)window.getSize().x, (float)window.getSize().y));

    renderSystem = ecs.createSystem<RenderSystem, Drawable, Position>();

    inputSystem = ecs.createSystem<InputSystem, Velocity, Action, Physics, CollisionState, AnimatedSprite>();
    inputSystem->setPositionSystem(positionSystem);
    inputSystem->setBounceSystem(bounceSystem);

    stateSystem = ecs.createSystem<StateSystem, StateMachine>();
    stateSystem->setEcs(&ecs);

    game = std::make_unique<Game>(ecs);
}

void Application::Run()
{

    // create a view
    //sf::View view({0, 0, 500, 300});
    std::cout << "game size: " << game->getLevelSize().x << " : " << game->getLevelSize().y << std::endl;

    sf::Clock clock;
    sf::Time lastUpdate{};
    while (window.isOpen()) {
        auto dt = clock.restart();
        // std::cout << "FPS " << 1.0f / dt.asSeconds() << std::endl;
        inputSystem->update(window, game->getPlayer());
        physicsSystem->update(dt);
        stateSystem->update(dt);
        bounceSystem->Update();
        positionSystem->update2(dt, game->getColliders());
        cameraSystem->update(game->getPlayer(), game->getLevelSize(), window);
        spriteSystem->update(dt);
        renderSystem->update(window);
    }
}
