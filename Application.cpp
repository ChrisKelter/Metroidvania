//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
Application::Application()
{
    window.create(sf::VideoMode(1280, 720), "Hello SFML!");
    window.setFramerateLimit(90);
    window.setVerticalSyncEnabled(true);
    window.setActive(true);

    sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);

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

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity, Action, Collider, CollisionState>();
    bounceSystem = ecs.createSystem<BounceSystem, Position, Velocity, Collider>();
    spriteSystem = ecs.createSystem<SpriteSystem, AnimatedSprite, Action>();
    bounceSystem->Init();
    bounceSystem->SetBounds(sf::FloatRect(0, 0, (float)window.getSize().x, (float)window.getSize().y));

    renderSystem = ecs.createSystem<RenderSystem, Drawable>();

    inputSystem = ecs.createSystem<InputSystem, Velocity, Action, Physics, CollisionState, AnimatedSprite>();
    inputSystem->setPositionSystem(positionSystem);
    inputSystem->setBounceSystem(bounceSystem);

    stateSystem = ecs.createSystem<StateSystem, StateMachine>();
    stateSystem->setEcs(&ecs);

    playerId = playerBuilder.build();
    EnemyBuilder enemyBuilder{ecs, textureManager};
    enemyBuilder.build(playerId, sf::Vector2f(100, 100));
    enemyBuilder.build(playerId, sf::Vector2f(900, 20));

    createFloor();
}

void Application::createBall()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> positionXDist(0, window.getSize().x);
    std::uniform_real_distribution<> positionYDist(0, window.getSize().y);
    createBall(sf::Vector2f((float)positionXDist(gen), (float)positionYDist(gen)));
}

void Application::createBall(sf::Vector2f position)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> velocityDist(-100, 100);
    std::uniform_real_distribution<> sizeDist(5, 50);
    std::uniform_int_distribution<> colorDist(0, 255);

    auto entity = ecs.createEntity();

    ecs.addComponent(entity, Velocity{sf::Vector2f{(float)velocityDist(gen), (float)velocityDist(gen)}});
    auto circle = std::make_shared<sf::CircleShape>((float)sizeDist(gen));
    circle->setFillColor(sf::Color(colorDist(gen), colorDist(gen), colorDist(gen)));
    circle->setPosition(position);
    ecs.addComponent(entity, Position{circle});
    ecs.addComponent(entity, std::forward<Drawable>(Drawable{circle}));
    ecs.addComponent(entity, std::forward<Collider>(Collider{circle}));
}
void Application::Run()
{
    sf::Clock clock;
    sf::Time lastUpdate{};
    while (window.isOpen()) {
        auto dt = clock.restart();
        // std::cout << "FPS " << 1.0f / dt.asSeconds() << std::endl;
        inputSystem->update(window, playerId);
        physicsSystem->update(dt);
        stateSystem->update(dt);
        bounceSystem->Update();
        positionSystem->update2(dt, floorTiles);
        spriteSystem->update(dt);
        renderSystem->update(window);
    }
}

void Application::createFloor()
{
    createFloor(sf::Vector2f{50*13, 450});

    for (int i = 0; i < 21; i++) {
        createFloor(sf::Vector2f{50*(float)i, 500});
    }

    for (int i = 17; i < 30; i++) {
        createFloor(sf::Vector2f{50*(float)i, 300});
    }

    for (int i = 0; i < 5; i++) {
        createFloor(sf::Vector2f{50*(float)i, 300});
    }

}

void Application::createFloor(sf::Vector2f position)
{
    auto groundTile = std::make_shared<sf::RectangleShape>(sf::RectangleShape{sf::Vector2f{50,50}});
    groundTile->setPosition(position);

    auto entity = ecs.createEntity();
    ecs.addComponent(entity, Position{groundTile});
    ecs.addComponent(entity, std::forward<Drawable>(Drawable{groundTile}));
    ecs.addComponent(entity, std::forward<Collider>(Collider{groundTile, ColliderType::ground}));
    ecs.addComponent(entity, std::forward<Velocity>(Velocity{sf::Vector2f {0,0}}));
    ecs.addComponent(entity, CollisionState{});
    floorTiles.push_back(entity);
}

