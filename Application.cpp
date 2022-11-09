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
    ecs.registerComponent<Gravity>();
    ecs.registerComponent<Action>();

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity, Gravity>();
    bounceSystem = ecs.createSystem<BounceSystem, Position, Velocity, Collider>();
    spriteSystem = ecs.createSystem<SpriteSystem, AnimatedSprite>();
    bounceSystem->Init();
    bounceSystem->SetBounds(sf::FloatRect(0, 0, (float)window.getSize().x, (float)window.getSize().y));

    renderSystem = ecs.createSystem<RenderSystem, Drawable>();

    inputSystem = ecs.createSystem<InputSystem, Velocity, Gravity, Action>();
    inputSystem->setPositionSystem(positionSystem);
    inputSystem->setBounceSystem(bounceSystem);
    //createBall();
    createWalker();
}
void Application::createWalker()
{
    unsigned long walker = ecs.createEntity();
    auto animatedSprite = AnimatedSprite("../resources/graphics/Walk.png", 6, sf::seconds(1.0/8), sf::Vector2i{20,34}, sf::Vector2i{4, 0});

    animatedSprite.sprite->setPosition(500, 200);
    animatedSprite.sprite->setScale(8, 8);
    animatedSprite.sprite->setOutlineThickness(0.1);

    ecs.addComponent(walker, Position{animatedSprite.sprite});
    ecs.addComponent(walker, Drawable{animatedSprite.sprite});
    ecs.addComponent(walker, std::forward<Collider>(Collider{animatedSprite.sprite}));
    ecs.addComponent(walker, std::move(animatedSprite));
    ecs.addComponent(walker, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(walker, Gravity{sf::Vector2f{0,10}});
    ecs.addComponent(walker, Action{Action::none});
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
    while (window.isOpen()) {
        auto dt = clock.restart();
//        std::cout << "FPS " << 1.0f / dt.asSeconds() << std::endl;
        inputSystem->update(window);
        bounceSystem->Update();
        positionSystem->update(dt);
        spriteSystem->update(dt);
        renderSystem->update(window);
    }
}
