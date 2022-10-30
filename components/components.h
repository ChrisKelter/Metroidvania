//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>

struct Position {
    std::shared_ptr<sf::Transformable> transformable;
};

struct Velocity : public sf::Vector2f {};

struct Drawable {
    std::shared_ptr<sf::Drawable> drawable;
};

struct Collider {
    std::shared_ptr<sf::Shape> sfShape;
};

struct AnimatedSprite {
    sf::Texture texture;
    sf::Time totalTime = sf::Time::Zero;
    sf::Time switchTime = sf::seconds(1.0 / 8);
    std::shared_ptr<sf::Sprite> sprite = std::make_shared<sf::Sprite>();
    int frame = 0;
    int frames;
    int width;
    int height;
};
