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

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity>();
    bounceSystem = ecs.createSystem<BounceSystem, Position, Velocity, Collider>();
    bounceSystem->Init();
    bounceSystem->SetBounds(sf::FloatRect(0, 0, (float)window.getSize().x, (float)window.getSize().y));

    renderSystem = ecs.createSystem<RenderSystem, Position, Drawable>();
    createBall();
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
    std::uniform_real_distribution<> velocityDist(10, 100);
    std::uniform_real_distribution<> sizeDist(5, 50);
    std::uniform_int_distribution<> colorDist(0, 255);

    auto entity = ecs.createEntity();

    ecs.addComponent(entity, Position{position});
    ecs.addComponent(entity, Velocity{sf::Vector2f{(float)velocityDist(gen), (float)velocityDist(gen)}});
    auto circle = std::__1::make_shared<sf::CircleShape>((float)sizeDist(gen));
    circle->setFillColor(sf::Color(colorDist(gen), colorDist(gen), colorDist(gen)));
    ecs.addComponent(entity, std::__1::forward<Drawable>(Drawable{circle}));
    ecs.addComponent(entity, std::__1::forward<Collider>(Collider{circle}));
}
void Application::Run()
{
    sf::Clock clock;
    while (window.isOpen()) {
        auto dt = clock.restart();
        std::cout << "FPS " << 1.0f / dt.asSeconds() << std::endl;
        sf::Event event{};
        while (window.pollEvent(event)) {
            switch (event.type) {
            case sf::Event::Closed: {
                window.close();
                break;
            }
            case sf::Event::Resized: {
                sf::FloatRect visibleArea(0, 0, (float)event.size.width, (float)event.size.height);
                window.setView(sf::View(visibleArea));
                bounceSystem->SetBounds(visibleArea);
                sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);
                break;
            }
            case sf::Event::MouseButtonPressed: {
                switch (event.mouseButton.button) {
                case sf::Mouse::Left:
                    createBall(sf::Vector2f{(float)event.mouseButton.x,(float) event.mouseButton.y});
                    break;
                default:
                    break;
                }
            }

            default:
                break;
            }
        }
        bounceSystem->Update();
        positionSystem->update(dt);
        renderSystem->update(window);
    }
}
