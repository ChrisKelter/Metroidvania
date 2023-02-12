//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
#include "components/ActionState.h"
#include "components/Item.h"
#include "systems/EntityInteractionSystem.h"
#include "systems/PersistenceSystem.h"
#include "systems/ProjectileSystem.h"
#include "systems/SoundSystem.h"
Application::Application()
{
    window.create(sf::VideoMode(1000, 600), "SFML Game!");
    window.setFramerateLimit(90);

    window.setActive(true);

    ecs.createSystem<PhysicsSystem, Velocity, Physics, CollisionState, ActionState>();
    ecs.createSystem<CameraSystem, Collider, CameraPosition>();
    ecs.createSystem<PositionSystem, Position, Velocity, Collider, CollisionState, ActionState>();
    ecs.createSystem<ProjectileSystem, Collider>();
    ecs.createSystem<SpriteSystem, AnimatedSprite, ActionState>();
    ecs.createSystem<RenderSystem, Drawable, Position>();
    ecs.createSystem<DebugRenderSystem, Collider>();
    ecs.createSystem<InputSystem, Velocity, Physics, CollisionState, Health, AnimatedSprite, CurrentState, WorldmapState,
                     MenuGraphical, ActionState, DoubleJump, Inventory>();
    ecs.createSystem<HudSystem, std::unique_ptr<HudElement>>();
    ecs.createSystem<RespawnSystem, Health, RespawnPoint, Position>();
    ecs.createSystem<BoundsSystem, Position, Health>();
    ecs.createSystem<AttackSystem, Collider, Health>();
    ecs.createSystem<MenuSystem, DoubleJump, MenuGraphical, Inventory, std::vector<std::unique_ptr<MenuElement>>>();
    ecs.createSystem<MenuSystem, MenuGraphical, std::vector<std::unique_ptr<MenuElement>>>();
    ecs.createSystem<MinimapSystem, std::unique_ptr<MinimapElement>>();
    ecs.createSystem<WorldmapSystem, Submaps, std::unique_ptr<WorldmapElement>>();

    ecs.registerComponent<Patrol>();
    ecs.registerComponent<MeleeAttack>();
    ecs.registerComponent<RangedAttack>();
    ecs.registerComponent<Chase>();
    ecs.registerComponent<Flee>();
    ecs.registerComponent<ProjectileGenerator>();
    ecs.registerComponent<FiredProjectile>();
    ecs.registerComponent<Door>();
    ecs.createSystem<StateSystem, StateMachine>();
    ecs.registerComponent<MenuComponent>();
    ecs.registerComponent<Minimap>();
    ecs.registerComponent<Worldmap>();
    ecs.registerComponent<MenuGraphical>();
    ecs.registerComponent<Inventory>();
    ecs.registerComponent<Key>();
    ecs.registerComponent<JumpItem>();
    ecs.registerComponent<Heart>(); 


    ecs.createSystem<EntityInteractionSystem, Collider, Position>();
    ecs.createSystem<SoundSystem, SoundComponent, ActionState>();
    ecs.createSystem<PersistenceSystem, Persistable>();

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
    auto &entityCollisionSystem = ecs.getSystem<EntityInteractionSystem>();
    auto &minimapSystem = ecs.getSystem<MinimapSystem>();
    auto &worldmapSystem = ecs.getSystem<WorldmapSystem>();
    auto &soundSystem = ecs.getSystem<SoundSystem>();

    sf::Clock clock;
    while (window.isOpen()) {
        auto dt = clock.restart();

        const auto currentState = ecs.getComponent<CurrentState>(game->getMenu());

        if (currentState == CurrentState::playing) {
            inputSystem.update(window, *game);
            physicsSystem.update(dt);
            stateSystem.update(dt, ecs);
            attackSystem.update(game->getPlayer(), ecs, dt);
            respawnSystem.update(ecs, *game);
            projectileSystem.update(ecs);
            positionSystem.update(ecs, dt, game->getColliders(), game->getPlayer());
            boundsSystem.update(static_cast<sf::Vector2f>(game->getLevelSize()));
            cameraSystem.update(game->getPlayer(), game->getLevelSize(), window);
            spriteSystem.update(dt, ecs, game->getColliders());
            soundSystem.update();
            hudSystem.update(ecs);
            menuSystem.update(ecs);
            minimapSystem.update(ecs);
            worldmapSystem.update(ecs);

            window.clear();
            renderSystem.update(window, game->getPlayer());
            debugRenderSystem.update(window, game->debug);
            hudSystem.render(window);
            minimapSystem.render(window);
            worldmapSystem.render(window);
            window.display();

            entityCollisionSystem.update(dt, *game, ecs);

        } else {
            inputSystem.update(window, *game);
            menuSystem.update(ecs);

            window.clear();
            renderSystem.update(window, game->getPlayer());
            debugRenderSystem.update(window, game->debug);
            menuSystem.render(window, game->getMenu());
            window.display();
        }
    }
}
