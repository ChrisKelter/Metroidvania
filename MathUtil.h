//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace MathUtil {
float distance(const sf::Vector2f &a, const sf::Vector2f &b)
{
    return std::sqrtf(std::powf(a.x - b.x, 2) + std::powf(a.y - b.y, 2));
}

sf::Vector2f center(const sf::FloatRect &rect)
{
    return {rect.left + rect.width / 2, rect.top + rect.height / 2};
}
sf::Vector2f center(const sf::CircleShape &circle)
{
    return {circle.getPosition().x + circle.getRadius(), circle.getPosition().y + circle.getRadius()};
}

float distance(sf::FloatRect a, sf::FloatRect b)
{
    if (a.intersects(b))
        return 0;
    return distance(center(a), center(b));
}

// https://stackoverflow.com/a/1879223
bool intersects(const sf::CircleShape &circle, const sf::FloatRect &rect)
{
    auto circleCenter = center(circle);

    auto closestX = std::clamp(circleCenter.x, rect.left, rect.left + rect.width);
    auto closestY = std::clamp(circleCenter.y, rect.top, rect.top + rect.height);

    auto distanceX = circleCenter.x - closestX;
    auto distanceY = circleCenter.y - closestY;

    auto distanceSquared = std::powf(distanceX,2) + std::powf(distanceY,2);
    return distanceSquared < std::powf(circle.getRadius(), 2);
}

} // namespace MathUtil
