#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <iostream>

int main()
{
    sf::RenderWindow window(sf::VideoMode(640, 480), "Hello SFML");
    
    
    // Loading texture from file 
    sf::Texture texture;
    if (!texture.loadFromFile("../resources/graphics/cat_small.png")) {
        std::cout << "Error loading image" << std::endl;
        return EXIT_FAILURE;
    } else {
        std::cout << "Image was loaded successfully" << std::endl;
    }

    // Creating a sprite 
    sf::Sprite sprite;
    sprite.setTexture(texture);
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
    }
    return EXIT_SUCCESS;
}
