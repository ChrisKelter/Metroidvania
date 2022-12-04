//
// Created by Oskar Neuhuber on 04.12.22.
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window.hpp>

/**
 * Kills all entities that are out of bounds by setting their health to 0.
 */
class BoundsSystem : public ecs::System {
public:
    void update(const sf::RenderWindow &window);
};
