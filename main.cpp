#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode(640, 480), "Hello SFML");
    sf::RectangleShape rectangle(sf::Vector2f(64, 48));
    rectangle.setPosition(40, 20);
    rectangle.setFillColor(sf::Color::Green);
    window.draw(rectangle);
    window.display();

    while (window.isOpen()) {
        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed) {
                std::cout << "Mouse button pressed" << std::endl;

                bool inside =
                    rectangle.getGlobalBounds().contains((float)event.mouseButton.x, (float)event.mouseButton.y);
                std::cout << "Inside: " << inside << std::endl;
            }
        }
    }
    return EXIT_SUCCESS;
}
