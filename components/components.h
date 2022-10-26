//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include <SFML/Graphics/Shape.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>

struct Position : public sf::Vector2f {};

struct Velocity : public sf::Vector2f {};

struct Drawable {
    std::shared_ptr<sf::Shape> sfShape;
};

struct Collider {
    std::shared_ptr<sf::Shape> sfShape;
};
