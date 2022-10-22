#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode(640, 480), "Hello SFML");
    sf::RectangleShape rectangle(sf::Vector2f(64, 48));
    rectangle.setPosition(40, 20);
    rectangle.setFillColor(sf::Color::Green);

    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);

    while (window.isOpen()) {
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
                break;
            }
            case sf::Event::MouseMoved: {
                rectangle.setPosition((float)event.mouseMove.x - rectangle.getSize().x / 2,
                                      (float)event.mouseMove.y - rectangle.getSize().y / 2);
                break;
            }
            default:
                break;
            }
        }

        window.clear();

        window.draw(rectangle);

        window.display();
    }
    return EXIT_SUCCESS;
}
