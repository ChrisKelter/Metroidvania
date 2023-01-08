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
    ecs.createSystem<InputSystem, Velocity, Action, Physics, CollisionState, AnimatedSprite>();

    ecs.registerComponent<Patrol>();
    ecs.registerComponent<MeleeAttack>();
    ecs.registerComponent<RangedAttack>();
    ecs.registerComponent<Chase>();
    ecs.registerComponent<Flee>();
    ecs.registerComponent<BulletGenerator>();
    ecs.registerComponent<FiredProjectile>();
    ecs.createSystem<StateSystem, StateMachine>();

    ecs.createSystem<HudSystem, std::unique_ptr<HudElement>>();
    ecs.createSystem<RespawnSystem, Health, RespawnPoint, Position>();
    ecs.createSystem<BoundsSystem, Position, Health>();
    ecs.createSystem<AttackSystem, Collider, Health>();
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

    sf::Clock clock;
    while (window.isOpen()) {
        auto dt = clock.restart();
        // window.setTitle("FPS: " + std::to_string(static_cast<int>((1.f / dt.asSeconds()))));
        ecs::EntityId player = game->getPlayer();
        inputSystem.update(window, player, game->debug);
        physicsSystem.update(dt);
        stateSystem.update(dt, ecs);
        attackSystem.update(player, ecs, dt);
        respawnSystem.update(ecs);
        projectileSystem.update(ecs);
        positionSystem.update(dt, game->getColliders());
        boundsSystem.update(static_cast<sf::Vector2f>(game->getLevelSize()));
        cameraSystem.update(player, game->getLevelSize(), window);
        spriteSystem.update(dt);
        hudSystem.update(ecs);

        window.clear();
        renderSystem.update(window);
        debugRenderSystem.update(window, game->debug);
        hudSystem.render(window);
        window.display();
    }
}
