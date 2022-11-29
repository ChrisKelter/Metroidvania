//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace MathUtil {
float square(float x)
{
    return x * x;
}

float distance(const sf::Vector2f &a, const sf::Vector2f &b)
{
    return std::sqrtf(square(a.x - b.x) + square(a.y - b.y));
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

    auto distanceSquared = square(distanceX) + square(distanceY);
    return distanceSquared < square(circle.getRadius());
}

} // namespace MathUtil
