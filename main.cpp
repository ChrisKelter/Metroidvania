#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode(640, 480), "Hello SFML");

    // Loading texture from file
    sf::Texture texture;
    if (!texture.loadFromFile("../resources/graphics/Walk.png")) {
        std::cout << "Error loading image" << std::endl;
        return EXIT_FAILURE;
    } else {
        std::cout << "Image was loaded successfully" << std::endl;
    }

    // Creating a sprite
    sf::IntRect rectSprite(0, 0, 48, 48);
    sf::Sprite sprite(texture, rectSprite);
    sf::Clock clock;

    window.draw(sprite);

    window.display();

    while (window.isOpen()) {
        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed) {
                std::cout << "Mouse button pressed" << std::endl;
            }
        }
        if (clock.getElapsedTime().asSeconds() > 0.8f) {
            if (rectSprite.left == 240) {
                rectSprite.left = 0;
            } else
                rectSprite.left += 48;

            sprite.setTextureRect(rectSprite);
            clock.restart();
        }

        window.clear();
        window.draw(sprite); 
        window.display(); 
    }

    return EXIT_SUCCESS;
}
