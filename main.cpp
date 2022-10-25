#include "ecs/ECS.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <random>

struct Position : public sf::Vector2f {};

struct Velocity : public sf::Vector2f {};

struct Drawable {
    std::shared_ptr<sf::Shape> sfShape;
};

struct Collider {
    std::shared_ptr<sf::Shape> sfShape;
};

class PositionSystem : public ecs::System {
  public:
    void update(sf::Time dt)
    {
        for (auto entity : entities) {
            auto &velocity = getComponent<Velocity>(entity);
            auto &position = getComponent<Position>(entity);
            position += velocity * dt.asSeconds() * 10.0f;
        }
    }
};

class BounceSystem : public ecs::System {
  private:
    float damping = .95f;
    sf::FloatRect bounds;
    sf::SoundBuffer buffer;

  public:
    void SetBounds(sf::FloatRect const &BouncingBounds) { bounds = BouncingBounds; }
    void Init()
    {
        buffer.loadFromFile("../resources/sound/bounce.wav");
    }
    void Update()
    {
        for (auto const &entity : entities) {
            auto &position = getComponent<Position>(entity);
            auto &velocity = getComponent<Velocity>(entity);
            auto collider = getComponent<Collider>(entity).sfShape;

            const sf::FloatRect &entityBounds = collider->getGlobalBounds();

            bool bounced = false;
            if (entityBounds.top + entityBounds.height > bounds.top + bounds.height) {
                velocity.y = -velocity.y * damping;
                position.y = bounds.top + bounds.height - entityBounds.height;
                bounced = true;
            }

            if (entityBounds.top < bounds.top) {
                velocity.y = -velocity.y * damping;
                position.y = bounds.top;
                bounced = true;
            }

            if (entityBounds.left < bounds.left) {
                velocity.x = -velocity.x * damping;
                position.x = bounds.left;
                bounced = true;
            }

            if (entityBounds.left + entityBounds.width > bounds.left + bounds.width) {
                velocity.x = -velocity.x * damping;
                position.x = bounds.left + bounds.width - entityBounds.width;
                bounced = true;
            }

            if (bounced) {
                sf::Sound sound;
                sound.setMinDistance(5000);
                sound.setBuffer(buffer);
                sound.setPosition(position.x, position.y, 0);
                sound.play();
            }
        }
    }
};

class RenderSystem : public ecs::System {
  public:
    void update(sf::RenderWindow &window)
    {
        window.clear();
        for (auto entity : entities) {
            auto &drawable = getComponent<Drawable>(entity);
            auto &position = getComponent<Position>(entity);

            drawable.sfShape->setPosition(position);
            window.draw(*drawable.sfShape);
        }
        window.display();
    }
};

int main()
{
    sf::RenderWindow window(sf::VideoMode(640, 480), "Hello SFML");
    window.setFramerateLimit(90);
    window.setVerticalSyncEnabled(true);

    sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);

    ecs::ECS ecs;
    ecs.registerComponent<Position>();
    ecs.registerComponent<Velocity>();
    ecs.registerComponent<Drawable>();
    ecs.registerComponent<Collider>();

    auto positionSystem = ecs.createSystem<PositionSystem, Position, Velocity>();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> velocityDist(10, 100);
    std::uniform_real_distribution<> positionXDist(0, window.getSize().x);
    std::uniform_real_distribution<> positionYDist(0, window.getSize().y);
    std::uniform_real_distribution<> sizeDist(5, 50);
    std::uniform_int_distribution<> colorDist(0, 255);

    for (int i = 0; i < 1; ++i) {
        auto entity = ecs.createEntity();

        ecs.addComponent(entity, Position{sf::Vector2f{(float)positionXDist(gen), (float)positionYDist(gen)}});
        ecs.addComponent(entity, Velocity{sf::Vector2f{(float)velocityDist(gen), (float)velocityDist(gen)}});
        auto circle = std::make_shared<sf::CircleShape>((float)sizeDist(gen));
        circle->setFillColor(sf::Color(colorDist(gen), colorDist(gen), colorDist(gen)));
        ecs.addComponent(entity, std::forward<Drawable>(Drawable{circle}));
        ecs.addComponent(entity, std::forward<Collider>(Collider{circle}));
    }

    auto bounceSystem = ecs.createSystem<BounceSystem, Position, Velocity, Collider>();
    bounceSystem->Init();
    auto renderSystem = ecs.createSystem<RenderSystem, Position, Drawable>();

    bounceSystem->SetBounds(sf::FloatRect(0, 0, 640, 480));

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

            default:
                break;
            }
        }
        bounceSystem->Update();
        positionSystem->update(dt);
        renderSystem->update(window);
    }
    return EXIT_SUCCESS;
}
