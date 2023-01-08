//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
Application::Application()
{
    window.create(sf::VideoMode(1000, 600), "SFML Game!");
    window.setFramerateLimit(90);

    window.setActive(true);

    sf::View gameView{{0, 0}, {static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y)}};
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
    ecs.registerComponent<CurrentState>();
    ecs.registerComponent<MenuWindow>();
    ecs.registerComponent<MenuButton>();
    ecs.registerComponent<MenuGraphical>();
    ecs.registerComponent<RespawnPoint>();
    ecs.registerComponent<std::unique_ptr<HudElement>>();
    ecs.registerComponent<std::unique_ptr<MenuElement>>();

    physicsSystem = ecs.createSystem<PhysicsSystem, Velocity, Physics, Action, CollisionState>();
    cameraSystem = ecs.createSystem<CameraSystem, Collider>();

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity, Action, Collider, CollisionState>();
    spriteSystem = ecs.createSystem<SpriteSystem, AnimatedSprite, Action>();
    renderSystem = ecs.createSystem<RenderSystem, Drawable, Position>();
    debugRenderSystem = ecs.createSystem<DebugRenderSystem, Collider>();

    inputSystem =
        ecs.createSystem<InputSystem, Velocity, Action, Physics, MenuGraphical, CollisionState, AnimatedSprite, CurrentState>();

    stateSystem = ecs.createSystem<StateSystem, StateMachine>();
    menuSystem = ecs.createSystem<MenuSystem, std::unique_ptr<MenuElement>>();
    hudSystem = ecs.createSystem<HudSystem, std::unique_ptr<HudElement>>();

    respawnSystem = ecs.createSystem<RespawnSystem, Health, RespawnPoint, Position>();
    boundsSystem = ecs.createSystem<BoundsSystem, Position, Health>();
    attackSystem = ecs.createSystem<AttackSystem, Collider, Health>();
    game = std::make_unique<Game>(ecs);
}

void Application::Run()
{

    // create a view
    // sf::View view({0, 0, 500, 300});

    sf::Clock clock;
    sf::Time lastUpdate{};
    while (window.isOpen()) {
        auto dt = clock.restart();
        // window.setTitle("FPS: " + std::to_string(static_cast<int>((1.f / dt.asSeconds()))));
        const auto isPaused = ecs.getComponent<CurrentState>(game->getMenu()) == CurrentState::paused;
        ecs::EntityId player = game->getPlayer();
        if (isPaused) {
            inputSystem->update(window, player, game->getMenu(), game->debug);
            stateSystem->update(dt, ecs);
            renderSystem->update(window);
            menuSystem->render(window);
            window.display();
        } else {
            inputSystem->update(window, player, game->getMenu(), game->debug);
            physicsSystem->update(dt);
            stateSystem->update(dt, ecs);
            attackSystem->update(player, ecs, dt);
            respawnSystem->update();
            positionSystem->update(dt, game->getColliders());
            boundsSystem->update(static_cast<sf::Vector2f>(game->getLevelSize()));
            cameraSystem->update(player, game->getLevelSize(), window);
            spriteSystem->update(dt);
            hudSystem->update(ecs);
            menuSystem->update(ecs);

            window.clear();
            renderSystem->update(window);
            debugRenderSystem->update(window, game->debug);
            hudSystem->render(window);
            window.display();
        }
    }
}
