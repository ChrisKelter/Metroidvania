//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
#include "systems/ProjectileSystem.h"
Application::Application()
{
    window.create(sf::VideoMode(1000, 600), "SFML Game!");
    window.setFramerateLimit(90);

    window.setActive(true);

    ecs.createSystem<PhysicsSystem, Velocity, Physics, Action, CollisionState>();
    ecs.createSystem<CameraSystem, Collider>();
    ecs.createSystem<PositionSystem, Position, Velocity, Action, Collider, CollisionState>();
    ecs.createSystem<ProjectileSystem, Collider>();
    ecs.createSystem<SpriteSystem, AnimatedSprite, Action>();
    ecs.createSystem<RenderSystem, Drawable, Position>();
    ecs.createSystem<DebugRenderSystem, Collider>();
    ecs.createSystem<InputSystem, Velocity, Action, Physics, CollisionState, AnimatedSprite, CurrentState,
                     MenuGraphical>();
    ecs.createSystem<HudSystem, std::unique_ptr<HudElement>>();
    ecs.createSystem<RespawnSystem, Health, RespawnPoint, Position>();
    ecs.createSystem<BoundsSystem, Position, Health>();
    ecs.createSystem<AttackSystem, Collider, Health>();

    ecs.registerComponent<Patrol>();
    ecs.registerComponent<MeleeAttack>();
    ecs.registerComponent<RangedAttack>();
    ecs.registerComponent<Chase>();
    ecs.registerComponent<Flee>();
    ecs.registerComponent<BulletGenerator>();
    ecs.registerComponent<FiredProjectile>();
    ecs.createSystem<StateSystem, StateMachine>();
    
    /*
    ecs.registerComponent<MenuWindow>();
    ecs.registerComponent<MenuButton>();
    ecs.registerComponent<InventoryWindow>();
    ecs.registerComponent<InventoryMenuButton>();
    ecs.registerComponent<StatsWindow>();
    ecs.registerComponent<StatsButton>();
    ecs.registerComponent<MainMenuWindow>();
    ecs.registerComponent<MainMenuButton>();
    */
    ecs.registerComponent<MenuGraphical>();
    ecs.registerComponent<MenuComponent>(); 
    ecs.registerComponent<GameOverElement>(); 

     // TODO If we add MenuGraphical as a requirement here, all of the MenuELements are gone. Why?
    ecs.createSystem<MenuSystem, std::unique_ptr<MenuElement>>();

    game = std::make_unique<Game>(ecs);
}

void Application::Run()
{
    auto &inputSystem = ecs.getSystem<InputSystem>();
    auto &physicsSystem = ecs.getSystem<PhysicsSystem>();
    auto &stateSystem = ecs.getSystem<StateSystem>();
    auto &attackSystem = ecs.getSystem<AttackSystem>();
    auto &respawnSystem = ecs.getSystem<RespawnSystem>();
    auto &positionSystem = ecs.getSystem<PositionSystem>();
    auto &projectileSystem = ecs.getSystem<ProjectileSystem>();
    auto &boundsSystem = ecs.getSystem<BoundsSystem>();
    auto &cameraSystem = ecs.getSystem<CameraSystem>();
    auto &spriteSystem = ecs.getSystem<SpriteSystem>();
    auto &hudSystem = ecs.getSystem<HudSystem>();
    auto &renderSystem = ecs.getSystem<RenderSystem>();
    auto &debugRenderSystem = ecs.getSystem<DebugRenderSystem>();
    auto &menuSystem = ecs.getSystem<MenuSystem>();

    sf::Clock clock;
    while (window.isOpen()) {
        auto dt = clock.restart();

        const auto currentState = ecs.getComponent<CurrentState>(game->getMenu());

        if (currentState == CurrentState::playing) {
            inputSystem.update(window, game->getPlayer(), game->getMenu(), game->debug);
            physicsSystem.update(dt);
            stateSystem.update(dt, ecs);
            attackSystem.update(game->getPlayer(), ecs, dt);
            respawnSystem.update(ecs);
            projectileSystem.update(ecs);
            positionSystem.update(dt, game->getColliders());
            boundsSystem.update(static_cast<sf::Vector2f>(game->getLevelSize()));
            cameraSystem.update(game->getPlayer(), game->getLevelSize(), window);
            spriteSystem.update(dt);
            hudSystem.update(ecs);
            menuSystem.update(ecs);

            window.clear();
            renderSystem.update(window);
            debugRenderSystem.update(window, game->debug);
            hudSystem.render(window);
            window.display();
        } else {
            inputSystem.update(window, game->getPlayer(), game->getMenu(), game->debug);
            menuSystem.update(ecs);

            window.clear();
            renderSystem.update(window);
            debugRenderSystem.update(window, game->debug);
            menuSystem.render(window, game->getMenu());
            window.display();
        }
    }
}